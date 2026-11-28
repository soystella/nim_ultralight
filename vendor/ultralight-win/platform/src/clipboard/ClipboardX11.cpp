#include <Platform/clipboard/ClipboardX11.h>
#include <Ultralight/Buffer.h>
#include <Ultralight/String.h>
#include <Ultralight/platform/Logger.h>
#include "../Log.h"
#include <Ultralight/platform/Platform.h>

#include <X11/Xatom.h>
#include <X11/Xlib.h>
#include <poll.h>
#include <sys/eventfd.h>
#include <unistd.h>

#include <algorithm>
#include <cerrno>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstring>
#include <mutex>
#include <string>
#include <thread>
#include <utility>
#include <vector>

namespace ultralight::platform {

namespace {

// A selection payload as X sees it: target name -> bytes, in TARGETS order.
using Payload = std::vector<std::pair<std::string, std::string>>;

// The text targets, richest first: every one is written, the first available
// one is read (all UTF-8; STRING is Latin-1 by ICCCM and is converted on read).
const char* const kTextTargets[] = { "UTF8_STRING", "text/plain;charset=utf-8", "text/plain",
                                     "TEXT", "STRING" };
const char kHtmlTarget[] = "text/html";
// The payload's source URL has no standard X target; other Ultralight apps read it back.
const char kSourceUrlTarget[] = "com.ultralight.source-url";
const char kUriListTarget[] = "text/uri-list";
// The file-manager target GNOME (Nautilus) and KDE (Dolphin) paste files from.
const char kGnomeFilesTarget[] = "x-special/gnome-copied-files";

// A requestor that has not replied within this window is treated as gone.
constexpr int kReplyTimeoutMs = 1000;
// One Read() or one incremental transfer never takes longer than this.
constexpr int kTransferBudgetMs = 10000;
constexpr size_t kIncrChunkCap = 1 << 20;

using Clock = std::chrono::steady_clock;

int MsUntil(Clock::time_point deadline) {
  auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(deadline - Clock::now()).count();
  return ms < 0 ? 0 : static_cast<int>(ms);
}

std::string ToUTF8(const String& str) {
  const String8& utf8 = str.utf8();
  return std::string(utf8.data(), utf8.size());
}

bool IsMimeShaped(const std::string& name) {
  return name.find('/') != std::string::npos && name.find(' ') == std::string::npos;
}

bool IsTextTarget(const std::string& name) {
  for (const char* target : kTextTargets)
    if (name == target)
      return true;
  return false;
}

// Targets the reader maps onto a specific ClipboardData entry; everything else
// MIME-shaped rides through as raw bytes under its own name.
bool IsMappedTarget(const std::string& name) {
  return IsTextTarget(name) || name == kHtmlTarget || name == kUriListTarget
         || name == kGnomeFilesTarget;
}

std::string Latin1ToUTF8(const std::string& in) {
  std::string out;
  out.reserve(in.size());
  for (unsigned char c : in) {
    if (c < 0x80) {
      out += static_cast<char>(c);
    } else {
      out += static_cast<char>(0xC0 | (c >> 6));
      out += static_cast<char>(0x80 | (c & 0x3F));
    }
  }
  return out;
}

void DropTrailingNuls(std::string& s) {
  while (!s.empty() && s.back() == '\0')
    s.pop_back();
}

// Firefox and GTK put UTF-16 with a byte-order mark on text/html; Chromium and
// this clipboard write UTF-8.
std::string DecodeHtmlBytes(const std::string& bytes) {
  if (bytes.size() >= 2 && (unsigned char)bytes[0] == 0xFF && (unsigned char)bytes[1] == 0xFE) {
    String16 utf16(reinterpret_cast<const Char16*>(bytes.data() + 2), (bytes.size() - 2) / 2);
    std::string out = ToUTF8(String(utf16));
    DropTrailingNuls(out);
    return out;
  }
  if (bytes.size() >= 2 && (unsigned char)bytes[0] == 0xFE && (unsigned char)bytes[1] == 0xFF) {
    std::string swapped(bytes.begin() + 2, bytes.end());
    for (size_t i = 0; i + 1 < swapped.size(); i += 2)
      std::swap(swapped[i], swapped[i + 1]);
    String16 utf16(reinterpret_cast<const Char16*>(swapped.data()), swapped.size() / 2);
    std::string out = ToUTF8(String(utf16));
    DropTrailingNuls(out);
    return out;
  }
  std::string out = bytes;
  if (out.size() >= 3 && (unsigned char)out[0] == 0xEF && (unsigned char)out[1] == 0xBB
      && (unsigned char)out[2] == 0xBF)
    out.erase(0, 3);
  DropTrailingNuls(out);
  return out;
}

void PayloadSet(Payload& payload, const std::string& name, std::string bytes) {
  for (auto& entry : payload)
    if (entry.first == name)
      return;
  payload.emplace_back(name, std::move(bytes));
}

const std::string* PayloadFind(const Payload& payload, const std::string& name) {
  for (const auto& entry : payload)
    if (entry.first == name)
      return &entry.second;
  return nullptr;
}

Payload Encode(ClipboardData& data) {
  Payload payload;
  for (size_t i = 0; i < data.size(); i++) {
    String type = data.type_at(i);
    ClipboardValue value = data.Get(type);
    std::string name = ToUTF8(type);
    if (name == "text/plain" && value.is_text()) {
      std::string text = ToUTF8(value.text());
      for (const char* target : kTextTargets)
        PayloadSet(payload, target, text);
      continue;
    }
    if (name == kHtmlTarget && value.is_text()) {
      PayloadSet(payload, kHtmlTarget, ToUTF8(value.text()));
      std::string source_url = ToUTF8(data.source_url());
      if (!source_url.empty() && source_url != "about:blank")
        PayloadSet(payload, kSourceUrlTarget, source_url);
      continue;
    }
    if (name == kUriListTarget && value.is_text()) {
      std::string list = ToUTF8(value.text());
      PayloadSet(payload, kUriListTarget, list);
      std::string files = "copy";
      size_t start = 0;
      while (start < list.size()) {
        size_t end = list.find_first_of("\r\n", start);
        if (end == std::string::npos)
          end = list.size();
        std::string line = list.substr(start, end - start);
        if (!line.empty() && line[0] != '#' && line.compare(0, 5, "file:") == 0)
          files += "\n" + line;
        start = end + 1;
      }
      if (files.size() > 4)
        PayloadSet(payload, kGnomeFilesTarget, files);
      continue;
    }
    if (!IsMimeShaped(name))
      continue;
    if (value.is_text()) {
      PayloadSet(payload, name, ToUTF8(value.text()));
    } else if (auto bytes = value.bytes()) {
      PayloadSet(payload, name,
                 std::string(static_cast<const char*>(bytes->data()), bytes->size()));
    }
  }
  return payload;
}

RefPtr<ClipboardData> Decode(const Payload& payload) {
  RefPtr<ClipboardData> data = ClipboardData::Create();
  if (const std::string* html = PayloadFind(payload, kHtmlTarget)) {
    std::string markup = DecodeHtmlBytes(*html);
    if (!markup.empty())
      data->Set(String(kHtmlTarget), String(markup.c_str(), markup.size()));
    if (const std::string* url = PayloadFind(payload, kSourceUrlTarget))
      data->set_source_url(String(url->c_str(), url->size()));
  }
  for (const char* target : kTextTargets) {
    const std::string* bytes = PayloadFind(payload, target);
    if (!bytes)
      continue;
    std::string text = std::strcmp(target, "STRING") == 0 ? Latin1ToUTF8(*bytes) : *bytes;
    DropTrailingNuls(text);
    if (!text.empty())
      data->Set(String("text/plain"), String(text.c_str(), text.size()));
    break;
  }
  if (const std::string* list = PayloadFind(payload, kUriListTarget)) {
    if (!list->empty())
      data->Set(String(kUriListTarget), String(list->c_str(), list->size()));
  } else if (const std::string* files = PayloadFind(payload, kGnomeFilesTarget)) {
    // "copy\nfile:///a\nfile:///b" (or "cut\n..."): the URLs after the verb.
    std::string list;
    size_t start = files->find('\n');
    while (start != std::string::npos && start + 1 < files->size()) {
      size_t end = files->find('\n', start + 1);
      std::string line = files->substr(start + 1, end == std::string::npos ? std::string::npos
                                                                            : end - start - 1);
      if (!line.empty())
        list += line + "\r\n";
      start = end;
    }
    if (!list.empty())
      data->Set(String(kUriListTarget), String(list.c_str(), list.size()));
  }
  for (const auto& entry : payload) {
    if (!IsMimeShaped(entry.first) || IsMappedTarget(entry.first) || entry.second.empty())
      continue;
    String name(entry.first.c_str(), entry.first.size());
    if (!data->Has(name))
      data->Set(name, Buffer::CreateFromCopy(entry.second.data(), entry.second.size()));
  }
  return data;
}

// ----- Xlib error handling ---------------------------------------------------

// Xlib's error handler is process-global and its default exits the process; a
// requestor that dies mid-transfer raises BadWindow on the owner's replies. The
// handler ignores errors on this clipboard's own connections and forwards
// everything else to whatever was installed before it (GLFW saves and restores
// the installed handler around its own, so this one survives).
std::mutex g_displays_mutex;
std::vector<Display*> g_displays;
XErrorHandler g_previous_handler = nullptr;

int ErrorHandler(Display* display, XErrorEvent* error) {
  {
    std::lock_guard<std::mutex> lk(g_displays_mutex);
    if (std::find(g_displays.begin(), g_displays.end(), display) != g_displays.end())
      return 0;
  }
  return g_previous_handler ? g_previous_handler(display, error) : 0;
}

void RegisterDisplay(Display* display) {
  static std::once_flag once;
  std::call_once(once, [] { g_previous_handler = XSetErrorHandler(ErrorHandler); });
  std::lock_guard<std::mutex> lk(g_displays_mutex);
  g_displays.push_back(display);
}

void UnregisterDisplay(Display* display) {
  std::lock_guard<std::mutex> lk(g_displays_mutex);
  g_displays.erase(std::remove(g_displays.begin(), g_displays.end(), display), g_displays.end());
}

void LogWarning(const char* message) {
  detail::Log(LogLevel::Warning, "platform", message);
}

struct Atoms {
  Atom clipboard, targets, timestamp, multiple, save_targets, atom_pair, incr, null, utf8_string,
      stamp, data;
  void Intern(Display* dpy) {
    clipboard = XInternAtom(dpy, "CLIPBOARD", False);
    targets = XInternAtom(dpy, "TARGETS", False);
    timestamp = XInternAtom(dpy, "TIMESTAMP", False);
    multiple = XInternAtom(dpy, "MULTIPLE", False);
    save_targets = XInternAtom(dpy, "SAVE_TARGETS", False);
    atom_pair = XInternAtom(dpy, "ATOM_PAIR", False);
    incr = XInternAtom(dpy, "INCR", False);
    null = XInternAtom(dpy, "NULL", False);
    utf8_string = XInternAtom(dpy, "UTF8_STRING", False);
    stamp = XInternAtom(dpy, "_ULTRALIGHT_STAMP", False);
    data = XInternAtom(dpy, "_ULTRALIGHT_SELECTION", False);
  }
};

std::string AtomName(Display* dpy, Atom atom) {
  char* name = XGetAtomName(dpy, atom);
  if (!name)
    return std::string();
  std::string result(name);
  XFree(name);
  return result;
}

// A property read as bytes (format 8). Returns false on any other format.
bool GetBytesProperty(Display* dpy, Window window, Atom property, bool remove, Atom* type_out,
                      std::string* out) {
  Atom type = None;
  int format = 0;
  unsigned long items = 0, after = 0;
  unsigned char* data = nullptr;
  if (XGetWindowProperty(dpy, window, property, 0, 0x7FFFFFFF / 4, remove ? True : False,
                         AnyPropertyType, &type, &format, &items, &after, &data)
      != Success)
    return false;
  *type_out = type;
  bool ok = type != None;
  if (data) {
    if (format == 8) {
      out->assign(reinterpret_cast<const char*>(data), items);
    } else if (format == 32) {
      // The INCR announcement and atom lists arrive as longs.
      const long* words = reinterpret_cast<const long*>(data);
      out->assign(reinterpret_cast<const char*>(words), items * sizeof(long));
    } else {
      out->clear();
    }
    XFree(data);
  } else {
    out->clear();
  }
  return ok;
}

}  // namespace

// ----- Owner (the selection-owner thread) --------------------------------------

struct ClipboardX11::Owner {
  Display* dpy = nullptr;
  Window win = None;
  Atoms atoms;
  int wake_fd = -1;
  size_t max_chunk = kIncrChunkCap;
  std::thread thread;

  // Commands from the main thread (under mutex): one pending payload swap or
  // clear, acknowledged by serial so Write / Clear return only once the server
  // has recorded the new ownership.
  std::mutex mutex;
  std::condition_variable cv;
  bool pending = false;
  bool pending_clear = false;
  Payload pending_payload;
  uint64_t submitted_serial = 0;
  uint64_t acked_serial = 0;
  bool quit = false;

  // Read by Read() on the main thread for the own-selection short circuit;
  // cleared by the thread on SelectionClear.
  std::atomic<bool> owns{ false };

  // The thread's state; `payload` is written under `mutex` because Read()
  // decodes it from the main thread while we own the selection.
  Payload payload;
  Time own_time = CurrentTime;

  // An incremental send in flight: one chunk per requestor property deletion.
  struct Transfer {
    Window requestor;
    Atom property;
    Atom type;
    std::string data;
    size_t offset = 0;
    bool terminated = false;
    Clock::time_point deadline;
  };
  std::vector<Transfer> transfers;

  ~Owner() {
    if (thread.joinable()) {
      {
        std::lock_guard<std::mutex> lk(mutex);
        quit = true;
      }
      Wake();
      thread.join();
    }
    if (wake_fd >= 0)
      close(wake_fd);
  }

  void Wake() {
    const uint64_t one = 1;
    if (wake_fd >= 0)
      (void)!write(wake_fd, &one, sizeof(one));
  }

  // Returns false when the thread did not acknowledge in time (the server is
  // wedged); the payload is still queued.
  bool Submit(Payload payload_in, bool clear) {
    uint64_t serial;
    {
      std::lock_guard<std::mutex> lk(mutex);
      pending = true;
      pending_clear = clear;
      pending_payload = std::move(payload_in);
      serial = ++submitted_serial;
    }
    Wake();
    std::unique_lock<std::mutex> lk(mutex);
    return cv.wait_for(lk, std::chrono::milliseconds(kTransferBudgetMs),
                       [&] { return acked_serial >= serial; });
  }

  static Bool IsStampNotify(Display*, XEvent* event, XPointer arg) {
    auto* owner = reinterpret_cast<Owner*>(arg);
    return event->type == PropertyNotify && event->xproperty.window == owner->win
           && event->xproperty.atom == owner->atoms.stamp;
  }

  // ICCCM: a property change on our own window yields a server timestamp for
  // XSetSelectionOwner (CurrentTime is discouraged there).
  Time ServerTime() {
    XChangeProperty(dpy, win, atoms.stamp, XA_INTEGER, 32, PropModeAppend, nullptr, 0);
    XEvent event;
    XIfEvent(dpy, &event, IsStampNotify, reinterpret_cast<XPointer>(this));
    return event.xproperty.time;
  }

  void Run() {
    for (;;) {
      bool have_command = false, do_clear = false, do_quit = false;
      Payload new_payload;
      uint64_t serial = 0;
      {
        std::lock_guard<std::mutex> lk(mutex);
        do_quit = quit;
        if (pending) {
          have_command = true;
          do_clear = pending_clear;
          new_payload = std::move(pending_payload);
          pending = false;
          serial = submitted_serial;
        }
      }
      if (do_quit)
        break;
      if (have_command) {
        if (do_clear) {
          if (owns.load())
            XSetSelectionOwner(dpy, atoms.clipboard, None, CurrentTime);
          {
            std::lock_guard<std::mutex> lk(mutex);
            payload.clear();
          }
          owns.store(false);
        } else {
          {
            std::lock_guard<std::mutex> lk(mutex);
            payload = std::move(new_payload);
          }
          own_time = ServerTime();
          XSetSelectionOwner(dpy, atoms.clipboard, win, own_time);
          owns.store(XGetSelectionOwner(dpy, atoms.clipboard) == win);
        }
        XFlush(dpy);
        {
          std::lock_guard<std::mutex> lk(mutex);
          acked_serial = serial;
        }
        cv.notify_all();
      }

      while (XPending(dpy)) {
        XEvent event;
        XNextEvent(dpy, &event);
        Dispatch(event);
      }
      XFlush(dpy);

      int timeout = kReplyTimeoutMs;
      Clock::time_point now = Clock::now();
      for (auto it = transfers.begin(); it != transfers.end();) {
        if (it->deadline <= now) {
          XSelectInput(dpy, it->requestor, NoEventMask);
          it = transfers.erase(it);
        } else {
          timeout = std::min(timeout, MsUntil(it->deadline));
          ++it;
        }
      }

      pollfd fds[2] = { { ConnectionNumber(dpy), POLLIN, 0 }, { wake_fd, POLLIN, 0 } };
      poll(fds, 2, timeout);
      if (fds[1].revents & POLLIN) {
        uint64_t count;
        (void)!read(wake_fd, &count, sizeof(count));
      }
    }
    if (owns.load())
      XSetSelectionOwner(dpy, atoms.clipboard, None, CurrentTime);
    XFlush(dpy);
  }

  void Dispatch(const XEvent& event) {
    switch (event.type) {
      case SelectionRequest:
        HandleRequest(event.xselectionrequest);
        break;
      case SelectionClear:
        if (event.xselectionclear.selection == atoms.clipboard) {
          owns.store(false);
          std::lock_guard<std::mutex> lk(mutex);
          payload.clear();
        }
        break;
      case PropertyNotify:
        if (event.xproperty.state == PropertyDelete)
          ContinueTransfer(event.xproperty.window, event.xproperty.atom);
        break;
      default:
        break;
    }
  }

  void HandleRequest(const XSelectionRequestEvent& request) {
    XEvent reply;
    std::memset(&reply, 0, sizeof(reply));
    reply.xselection.type = SelectionNotify;
    reply.xselection.display = dpy;
    reply.xselection.requestor = request.requestor;
    reply.xselection.selection = request.selection;
    reply.xselection.target = request.target;
    reply.xselection.time = request.time;
    reply.xselection.property = None;

    if (request.selection == atoms.clipboard) {
      if (request.target == atoms.multiple) {
        reply.xselection.property = ConvertMultiple(request);
      } else {
        // ICCCM allows a legacy requestor to pass no property; the target
        // atom then names it.
        Atom property = request.property != None ? request.property : request.target;
        reply.xselection.property =
            Convert(request.requestor, request.target, property) ? property : None;
      }
    }
    XSendEvent(dpy, request.requestor, False, NoEventMask, &reply);
    XFlush(dpy);
  }

  Atom ConvertMultiple(const XSelectionRequestEvent& request) {
    if (request.property == None)
      return None;
    Atom type = None;
    std::string bytes;
    if (!GetBytesProperty(dpy, request.requestor, request.property, false, &type, &bytes)
        || type != atoms.atom_pair)
      return None;
    std::vector<long> pairs(bytes.size() / sizeof(long));
    std::memcpy(pairs.data(), bytes.data(), pairs.size() * sizeof(long));
    for (size_t i = 0; i + 1 < pairs.size(); i += 2) {
      Atom target = static_cast<Atom>(pairs[i]);
      Atom property = static_cast<Atom>(pairs[i + 1]);
      if (property == None || !Convert(request.requestor, target, property))
        pairs[i + 1] = None;
    }
    XChangeProperty(dpy, request.requestor, request.property, atoms.atom_pair, 32,
                    PropModeReplace, reinterpret_cast<unsigned char*>(pairs.data()),
                    static_cast<int>(pairs.size()));
    return request.property;
  }

  // Writes `target`'s conversion into `property` on the requestor; false when
  // the target is not offered.
  bool Convert(Window requestor, Atom target, Atom property) {
    if (target == atoms.targets) {
      std::vector<Atom> list = { atoms.targets, atoms.timestamp, atoms.multiple,
                                 atoms.save_targets };
      for (const auto& entry : payload)
        list.push_back(XInternAtom(dpy, entry.first.c_str(), False));
      XChangeProperty(dpy, requestor, property, XA_ATOM, 32, PropModeReplace,
                      reinterpret_cast<unsigned char*>(list.data()),
                      static_cast<int>(list.size()));
      return true;
    }
    if (target == atoms.timestamp) {
      long time = static_cast<long>(own_time);
      XChangeProperty(dpy, requestor, property, XA_INTEGER, 32, PropModeReplace,
                      reinterpret_cast<unsigned char*>(&time), 1);
      return true;
    }
    if (target == atoms.save_targets) {
      // A clipboard manager asks us to hand over our data; the request's
      // side effect is the conversions it issues next.
      XChangeProperty(dpy, requestor, property, atoms.null, 32, PropModeReplace, nullptr, 0);
      return true;
    }
    std::string name = AtomName(dpy, target);
    const std::string* bytes = PayloadFind(payload, name);
    if (!bytes)
      return false;
    Atom type = name == "TEXT" ? atoms.utf8_string : target;
    if (bytes->size() <= max_chunk) {
      XChangeProperty(dpy, requestor, property, type, 8, PropModeReplace,
                      reinterpret_cast<const unsigned char*>(bytes->data()),
                      static_cast<int>(bytes->size()));
      return true;
    }
    // Too large for one request: announce an incremental transfer and feed a
    // chunk each time the requestor deletes the property.
    XSelectInput(dpy, requestor, PropertyChangeMask);
    long size = static_cast<long>(bytes->size());
    XChangeProperty(dpy, requestor, property, atoms.incr, 32, PropModeReplace,
                    reinterpret_cast<unsigned char*>(&size), 1);
    transfers.push_back({ requestor, property, type, *bytes, 0, false,
                          Clock::now() + std::chrono::milliseconds(kTransferBudgetMs) });
    return true;
  }

  void ContinueTransfer(Window requestor, Atom property) {
    for (auto it = transfers.begin(); it != transfers.end(); ++it) {
      if (it->requestor != requestor || it->property != property)
        continue;
      if (it->terminated) {
        XSelectInput(dpy, requestor, NoEventMask);
        transfers.erase(it);
        return;
      }
      size_t chunk = std::min(max_chunk, it->data.size() - it->offset);
      XChangeProperty(dpy, requestor, property, it->type, 8, PropModeReplace,
                      reinterpret_cast<const unsigned char*>(it->data.data() + it->offset),
                      static_cast<int>(chunk));
      it->offset += chunk;
      it->terminated = chunk == 0;
      it->deadline = Clock::now() + std::chrono::milliseconds(kTransferBudgetMs);
      XFlush(dpy);
      return;
    }
  }
};

// ----- Requestor (reads on the calling thread) ---------------------------------

struct ClipboardX11::Requestor {
  Display* dpy = nullptr;
  Window win = None;
  Atoms atoms;

  struct Match {
    Window window;
    Atom selection;
    Atom target;
    Atom property;
    int type;
    int state;
  };

  static Bool MatchEvent(Display*, XEvent* event, XPointer arg) {
    const Match& m = *reinterpret_cast<const Match*>(arg);
    if (event->type != m.type)
      return False;
    if (m.type == SelectionNotify)
      return event->xselection.requestor == m.window && event->xselection.selection == m.selection
             && event->xselection.target == m.target;
    return event->xproperty.window == m.window && event->xproperty.atom == m.property
           && event->xproperty.state == m.state;
  }

  // Pulls the matching event, leaving the rest queued; false at the deadline.
  bool WaitFor(const Match& match, Clock::time_point deadline, XEvent* out) {
    for (;;) {
      if (XCheckIfEvent(dpy, out, MatchEvent, reinterpret_cast<XPointer>(const_cast<Match*>(&match))))
        return true;
      int timeout = MsUntil(deadline);
      if (timeout == 0)
        return false;
      pollfd fd = { ConnectionNumber(dpy), POLLIN, 0 };
      int ready = poll(&fd, 1, timeout);
      if (ready < 0 && errno == EINTR)
        continue;
      if (ready <= 0 && !XPending(dpy))
        return false;
    }
  }

  // Converts one target, following an incremental transfer to its end.
  bool Convert(Atom target, Clock::time_point deadline, std::string* out, Atom* type_out) {
    // Events queued by the previous conversion (its property writes and
    // deletions on our window) would otherwise satisfy this one's waits.
    XDeleteProperty(dpy, win, atoms.data);
    XSync(dpy, True);
    XConvertSelection(dpy, atoms.clipboard, target, atoms.data, win, CurrentTime);
    XFlush(dpy);
    XEvent event;
    Match notify = { win, atoms.clipboard, target, None, SelectionNotify, 0 };
    Clock::time_point reply_deadline =
        std::min(deadline, Clock::now() + std::chrono::milliseconds(kReplyTimeoutMs));
    if (!WaitFor(notify, reply_deadline, &event) || event.xselection.property == None)
      return false;
    Atom type = None;
    if (!GetBytesProperty(dpy, win, atoms.data, true, &type, out))
      return false;
    if (type != atoms.incr) {
      *type_out = type;
      return true;
    }
    // The owner sends the data in chunks, one per deletion of the property;
    // an empty chunk ends the transfer. The announcement's own NewValue event
    // is still queued, so a wait that finds no property yet is repeated.
    std::string bytes;
    Match new_value = { win, None, None, atoms.data, PropertyNotify, PropertyNewValue };
    for (;;) {
      if (!WaitFor(new_value, deadline, &event))
        return false;
      std::string chunk;
      if (!GetBytesProperty(dpy, win, atoms.data, true, &type, &chunk))
        continue;
      if (chunk.empty())
        break;
      bytes += chunk;
    }
    *out = std::move(bytes);
    *type_out = type;
    return true;
  }

  std::vector<std::string> Targets(Clock::time_point deadline) {
    std::vector<std::string> names;
    std::string bytes;
    Atom type = None;
    if (!Convert(atoms.targets, deadline, &bytes, &type) || type != XA_ATOM)
      return names;
    std::vector<long> atoms_list(bytes.size() / sizeof(long));
    std::memcpy(atoms_list.data(), bytes.data(), atoms_list.size() * sizeof(long));
    for (long atom : atoms_list) {
      std::string name = AtomName(dpy, static_cast<Atom>(atom));
      if (!name.empty())
        names.push_back(name);
    }
    return names;
  }

  RefPtr<ClipboardData> Read() {
    Clock::time_point deadline = Clock::now() + std::chrono::milliseconds(kTransferBudgetMs);
    Payload payload;
    std::vector<std::string> targets = Targets(deadline);
    if (targets.empty()) {
      // An owner that does not answer TARGETS may still convert plain text.
      targets = { "UTF8_STRING", "STRING" };
    }
    // The owner's list order says nothing about quality: try the text targets
    // richest first, so UTF8_STRING wins over a STRING listed ahead of it.
    auto text_rank = [](const std::string& name) {
      size_t rank = 0;
      for (const char* target : kTextTargets) {
        if (name == target)
          break;
        ++rank;
      }
      return rank;
    };
    std::stable_sort(targets.begin(), targets.end(),
                     [&](const std::string& a, const std::string& b) {
                       return text_rank(a) < text_rank(b);
                     });
    bool have_text = false;
    for (const std::string& name : targets) {
      bool wanted = false;
      if (IsTextTarget(name)) {
        wanted = !have_text;
      } else if (name == kSourceUrlTarget) {
        wanted = true;
      } else {
        wanted = IsMimeShaped(name);
      }
      if (!wanted || PayloadFind(payload, name))
        continue;
      std::string bytes;
      Atom type = None;
      if (!Convert(XInternAtom(dpy, name.c_str(), False), deadline, &bytes, &type))
        continue;
      if (IsTextTarget(name))
        have_text = true;
      PayloadSet(payload, name, std::move(bytes));
    }
    return Decode(payload);
  }
};

// ----- ClipboardX11 ------------------------------------------------------------

ClipboardX11::ClipboardX11() {
  Display* requestor_dpy = XOpenDisplay(nullptr);
  if (!requestor_dpy) {
    LogWarning("ClipboardX11: no X display; the clipboard is unavailable.");
    return;
  }
  Display* owner_dpy = XOpenDisplay(nullptr);
  if (!owner_dpy) {
    XCloseDisplay(requestor_dpy);
    LogWarning("ClipboardX11: no X display; the clipboard is unavailable.");
    return;
  }
  RegisterDisplay(requestor_dpy);
  RegisterDisplay(owner_dpy);

  requestor_ = std::make_unique<Requestor>();
  requestor_->dpy = requestor_dpy;
  requestor_->atoms.Intern(requestor_dpy);
  requestor_->win = XCreateSimpleWindow(requestor_dpy, DefaultRootWindow(requestor_dpy), 0, 0, 1,
                                        1, 0, 0, 0);
  XSelectInput(requestor_dpy, requestor_->win, PropertyChangeMask);
  XFlush(requestor_dpy);

  owner_ = std::make_unique<Owner>();
  owner_->dpy = owner_dpy;
  owner_->atoms = requestor_->atoms;
  owner_->win = XCreateSimpleWindow(owner_dpy, DefaultRootWindow(owner_dpy), 0, 0, 1, 1, 0, 0, 0);
  XSelectInput(owner_dpy, owner_->win, PropertyChangeMask);
  // A chunk must fit one request with room for the request header.
  long max_words = XExtendedMaxRequestSize(owner_dpy);
  if (!max_words)
    max_words = XMaxRequestSize(owner_dpy);
  size_t max_bytes = static_cast<size_t>(max_words) * 4;
  owner_->max_chunk = std::min(max_bytes > 8192 ? max_bytes - 4096 : max_bytes / 2, kIncrChunkCap);
  owner_->wake_fd = eventfd(0, EFD_CLOEXEC | EFD_NONBLOCK);
  XFlush(owner_dpy);
  owner_->thread = std::thread([owner = owner_.get()] { owner->Run(); });
}

ClipboardX11::~ClipboardX11() {
  if (owner_) {
    Display* dpy = owner_->dpy;
    Window win = owner_->win;
    owner_.reset();
    XDestroyWindow(dpy, win);
    XCloseDisplay(dpy);
    UnregisterDisplay(dpy);
  }
  if (requestor_) {
    XDestroyWindow(requestor_->dpy, requestor_->win);
    XCloseDisplay(requestor_->dpy);
    UnregisterDisplay(requestor_->dpy);
    requestor_.reset();
  }
}

bool ClipboardX11::available() const {
  return owner_ != nullptr;
}

void ClipboardX11::Clear() {
  if (owner_)
    owner_->Submit(Payload(), true);
}

RefPtr<ClipboardData> ClipboardX11::Read() {
  if (!owner_)
    return ClipboardData::Create();
  if (owner_->owns.load()) {
    // Our own selection: decode the payload we hold instead of a round trip.
    std::lock_guard<std::mutex> lk(owner_->mutex);
    return Decode(owner_->payload);
  }
  return requestor_->Read();
}

void ClipboardX11::Write(RefPtr<ClipboardData> data) {
  if (!owner_ || !data)
    return;
  owner_->Submit(Encode(*data), false);
}

}  // namespace ultralight::platform
