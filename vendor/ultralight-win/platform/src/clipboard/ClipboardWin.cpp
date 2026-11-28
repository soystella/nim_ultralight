#include <Platform/clipboard/ClipboardWin.h>
#include <Windows.h>
#include <string>

namespace ultralight::platform {

// The registered "HTML Format" (CF_HTML) clipboard format: a UTF-8 payload whose header
// reports byte offsets into itself. Header mechanics follow WebKit's ClipboardUtilitiesWin.
static UINT HTMLClipboardFormat() {
  static UINT format = RegisterClipboardFormatW(L"HTML Format");
  return format;
}

static size_t FindIgnoringCase(const std::string& haystack, const char* needle, size_t from) {
  size_t needle_len = strlen(needle);
  if (needle_len == 0 || haystack.size() < needle_len)
    return std::string::npos;
  for (size_t i = from; i + needle_len <= haystack.size(); i++) {
    size_t j = 0;
    for (; j < needle_len; j++) {
      if (tolower((unsigned char)haystack[i + j]) != tolower((unsigned char)needle[j]))
        break;
    }
    if (j == needle_len)
      return i;
  }
  return std::string::npos;
}

// Windows consumers of CF_HTML expect CRLF line endings in the markup.
static std::string ToWindowsNewlines(const std::string& in) {
  std::string out;
  out.reserve(in.size());
  for (size_t i = 0; i < in.size(); i++) {
    if (in[i] == '\n' && (i == 0 || in[i - 1] != '\r'))
      out += "\r\n";
    else
      out += in[i];
  }
  return out;
}

static std::string BuildCFHTML(const std::string& markup_utf8, const std::string& source_url_utf8) {
  static const char kHeaderFormat[] =
      "Version:0.9\nStartHTML:%010u\nEndHTML:%010u\nStartFragment:%010u\nEndFragment:%010u\n";
  static const char kSourceURLPrefix[] = "SourceURL:";
  static const char kStartMarkup[] = "<HTML>\n<BODY>\n<!--StartFragment-->\n";
  static const char kEndMarkup[] = "\n<!--EndFragment-->\n</BODY>\n</HTML>";

  // Each %010u formats to exactly 10 digits, so the header's length (and with it every
  // offset it reports) is known before the numbers are filled in.
  unsigned start_html = (unsigned)(sizeof(kHeaderFormat) - 1 - 4 * 5 + 4 * 10);
  if (!source_url_utf8.empty())
    start_html += (unsigned)(sizeof(kSourceURLPrefix) - 1 + source_url_utf8.size() + 1);
  unsigned start_fragment = start_html + (unsigned)(sizeof(kStartMarkup) - 1);
  unsigned end_fragment = start_fragment + (unsigned)markup_utf8.size();
  unsigned end_html = end_fragment + (unsigned)(sizeof(kEndMarkup) - 1);

  char header[128];
  snprintf(header, sizeof(header), kHeaderFormat, start_html, end_html, start_fragment,
           end_fragment);

  std::string result;
  result.reserve(end_html);
  result += header;
  if (!source_url_utf8.empty()) {
    result += kSourceURLPrefix;
    result += source_url_utf8;
    result += '\n';
  }
  result += kStartMarkup;
  result += markup_utf8;
  result += kEndMarkup;
  return result;
}

// Deliberately tolerant: browsers disagree on the header's offsets, so locate the fragment
// comments case-insensitively instead of trusting StartFragment/EndFragment.
static bool ExtractCFHTML(const std::string& cfhtml, std::string* out_markup,
                          std::string* out_source_url) {
  size_t markup_start = FindIgnoringCase(cfhtml, "<html", 0);
  if (markup_start == std::string::npos)
    markup_start = 0;

  size_t fragment_start = markup_start;
  size_t tag_start = FindIgnoringCase(cfhtml, "startfragment", markup_start);
  if (tag_start != std::string::npos) {
    size_t close = cfhtml.find('>', tag_start);
    fragment_start = (close == std::string::npos) ? tag_start : close + 1;
  }

  size_t fragment_end = cfhtml.size();
  size_t tag_end = FindIgnoringCase(cfhtml, "endfragment", fragment_start);
  if (tag_end != std::string::npos) {
    size_t open = cfhtml.rfind('<', tag_end);
    if (open != std::string::npos && open >= fragment_start)
      fragment_end = open;
  }

  std::string markup = cfhtml.substr(fragment_start, fragment_end - fragment_start);
  while (!markup.empty() && isspace((unsigned char)markup.front()))
    markup.erase(markup.begin());
  while (!markup.empty() && isspace((unsigned char)markup.back()))
    markup.pop_back();
  if (markup.empty())
    return false;
  *out_markup = markup;

  std::string header = cfhtml.substr(0, markup_start);
  size_t src = FindIgnoringCase(header, "sourceurl:", 0);
  if (src != std::string::npos) {
    size_t value = src + strlen("SourceURL:");
    size_t eol = header.find_first_of("\r\n", value);
    *out_source_url = header.substr(value, (eol == std::string::npos ? header.size() : eol) - value);
  }
  return true;
}

static std::string ToUTF8(const String& str) {
  const String8& utf8 = str.utf8();
  return std::string(utf8.data(), utf8.size());
}

void ClipboardWin::Clear() {
  if (!OpenClipboard(0))
    return;
  EmptyClipboard();
  CloseClipboard();
}

// `trim_trailing_nuls` is for text formats only (CF_HTML writers commonly append a
// terminator). Binary formats must keep every byte: a serialized payload can end in
// legitimate zero bytes, and trimming those corrupts it.
static std::string ReadBytesAsString(UINT format, bool trim_trailing_nuls) {
  HGLOBAL globalMem = GetClipboardData(format);
  if (!globalMem)
    return std::string();
  const char* mem = (const char*)GlobalLock(globalMem);
  if (!mem)
    return std::string();
  size_t size = GlobalSize(globalMem);
  if (trim_trailing_nuls) {
    while (size && mem[size - 1] == '\0')
      size--;
  }
  std::string bytes(mem, size);
  GlobalUnlock(globalMem);
  return bytes;
}

RefPtr<ClipboardData> ClipboardWin::Read() {
  RefPtr<ClipboardData> data = ClipboardData::Create();

  if (!OpenClipboard(0))
    return data;

  // Richest format first, matching the order writers are told to use.
  UINT html_format = HTMLClipboardFormat();
  if (IsClipboardFormatAvailable(html_format)) {
    std::string cfhtml = ReadBytesAsString(html_format, true);
    std::string markup, source_url;
    if (!cfhtml.empty() && ExtractCFHTML(cfhtml, &markup, &source_url)) {
      data->Set(String("text/html"), String(markup.c_str(), markup.size()));
      if (!source_url.empty())
        data->set_source_url(String(source_url.c_str(), source_url.size()));
    }
  }

  if (IsClipboardFormatAvailable(CF_UNICODETEXT)) {
    HGLOBAL globalMem = GetClipboardData(CF_UNICODETEXT);
    if (globalMem) {
      LPWSTR strMem = (LPWSTR)GlobalLock(globalMem);
      if (strMem) {
        data->Set(String("text/plain"), String(String16(strMem, lstrlenW(strMem))));
        GlobalUnlock(globalMem);
      }
    }
  }

  // Registered formats with a MIME-shaped name (application-defined types) round-trip as
  // raw bytes.
  for (UINT format = EnumClipboardFormats(0); format; format = EnumClipboardFormats(format)) {
    if (format < 0xC000 || format == html_format)
      continue;
    wchar_t name_buf[256];
    int name_len = GetClipboardFormatNameW(format, name_buf, 256);
    // A name that fills the buffer was truncated; skip it rather than register a wrong
    // type string.
    if (name_len <= 0 || name_len >= 255)
      continue;
    String name = String(String16((const Char16*)name_buf, (size_t)name_len));
    std::string name_utf8 = ToUTF8(name);
    if (name_utf8.find('/') == std::string::npos ||
        name_utf8.find(' ') != std::string::npos)
      continue;
    std::string bytes = ReadBytesAsString(format, false);
    if (!bytes.empty() && !data->Has(name))
      data->Set(name, Buffer::CreateFromCopy(bytes.data(), bytes.size()));
  }

  CloseClipboard();

  return data;
}

static void SetBytesData(UINT format, const void* bytes, size_t size) {
  HGLOBAL globalMem = GlobalAlloc(GMEM_MOVEABLE, size);
  if (!globalMem)
    return;
  void* mem = GlobalLock(globalMem);
  if (!mem) {
    GlobalFree(globalMem);
    return;
  }
  memcpy(mem, bytes, size);
  GlobalUnlock(globalMem);
  if (!SetClipboardData(format, globalMem))
    GlobalFree(globalMem);
}

static void SetUnicodeTextData(const String& text) {
  String16 text16 = text.utf16();

  HGLOBAL globalMem = GlobalAlloc(GMEM_MOVEABLE, (text16.size() + 1) * sizeof(Char16));
  if (globalMem) {
    LPWSTR strMem = (LPWSTR)GlobalLock(globalMem);
    if (strMem) {
      memcpy(strMem, text16.data(), text16.size() * sizeof(Char16));
      strMem[text16.size()] = 0; // null character
      GlobalUnlock(globalMem);
      if (!SetClipboardData(CF_UNICODETEXT, globalMem))
        GlobalFree(globalMem);
    } else {
      GlobalFree(globalMem);
    }
  }
}

static void SetHTMLData(const String& markup, const String& source_url) {
  std::string markup_utf8 = ToWindowsNewlines(ToUTF8(markup));
  std::string source_url_utf8 = ToUTF8(source_url);
  if (source_url_utf8 == "about:blank")
    source_url_utf8.clear();
  std::string cfhtml = BuildCFHTML(markup_utf8, source_url_utf8);
  // Include the terminator; some consumers expect null-terminated CF_HTML.
  SetBytesData(HTMLClipboardFormat(), cfhtml.c_str(), cfhtml.size() + 1);
}

void ClipboardWin::Write(RefPtr<ClipboardData> data) {
  if (!data)
    return;

  // One open/empty/set/close cycle for the whole payload: every entry lands in the same
  // clipboard transaction, so a multi-format copy can never partially replace itself.
  if (!OpenClipboard(0))
    return;

  EmptyClipboard();

  for (size_t i = 0; i < data->size(); i++) {
    String type = data->type_at(i);
    ClipboardValue value = data->Get(type);
    if (type == String("text/plain") && value.is_text()) {
      SetUnicodeTextData(value.text());
      continue;
    }
    if (type == String("text/html") && value.is_text()) {
      SetHTMLData(value.text(), data->source_url());
      continue;
    }
    // Any other MIME-shaped type goes on as a registered format holding raw bytes (text
    // entries as UTF-8), so application-defined types survive a round trip.
    std::string type_utf8 = ToUTF8(type);
    if (type_utf8.find('/') == std::string::npos || type_utf8.find(' ') != std::string::npos)
      continue;
    String16 type16 = type.utf16();
    std::wstring format_name((const wchar_t*)type16.data(), type16.size());
    UINT format = RegisterClipboardFormatW(format_name.c_str());
    if (!format)
      continue;
    if (value.is_text()) {
      std::string bytes = ToUTF8(value.text());
      SetBytesData(format, bytes.data(), bytes.size());
    } else if (auto bytes = value.bytes()) {
      SetBytesData(format, bytes->data(), bytes->size());
    }
  }

  CloseClipboard();
}

}  // namespace ultralight::platform
