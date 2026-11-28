#include <Platform/clipboard/ClipboardMac.h>
#import <AppKit/AppKit.h>
#include <string>
#include <vector>

namespace ultralight::platform {

// Private pasteboard types for payload fields with no standard mac flavor: the engine's
// custom-data bundle (application/x-ultralight-custom-data) and the payload's source URL
// (which rides inside the CF_HTML header on Windows).
static NSString* const kCustomDataPasteboardType = @"com.ultralight.custom-pasteboard-data";
static NSString* const kSourceURLPasteboardType = @"com.ultralight.source-url";

static NSString* ToNSString(const String16& str) {
  auto pathData = [[NSData alloc] initWithBytesNoCopy:const_cast<void*>(reinterpret_cast<const void*>(str.data()))
                                               length:str.length() * sizeof(Char16)
                                         freeWhenDone:NO];
  return [[NSString alloc] initWithData:pathData
                               encoding:NSUTF16LittleEndianStringEncoding];
}

static String16 ToString16(CFStringRef str) {
  if (!str)
    return String16();
  CFIndex size = CFStringGetLength(str);
  std::vector<Char16> buffer(size);
  CFStringGetCharacters(str, CFRangeMake(0, size), (UniChar*)buffer.data());
  return String16(buffer.data(), size);
}

static String ToString(NSString* str) {
  return String(ToString16((__bridge CFStringRef)str));
}

// Mirrors the Windows arm's guard for application-defined types: a name with a '/' and no
// spaces round-trips as raw bytes under its own name; anything else has no mac flavor here.
static bool IsMIMEShapedType(const String& type) {
  const String8& utf8 = type.utf8();
  std::string name(utf8.data(), utf8.size());
  return name.find('/') != std::string::npos && name.find(' ') == std::string::npos;
}

static NSData* ToNSData(const ClipboardValue& value) {
  if (auto bytes = value.bytes())
    return [NSData dataWithBytes:bytes->data() length:bytes->size()];
  if (value.is_text()) {
    const String8& utf8 = value.text().utf8();
    return [NSData dataWithBytes:utf8.data() length:utf8.size()];
  }
  return nil;
}

void ClipboardMac::Clear() {
  NSPasteboard *pasteboard = [NSPasteboard generalPasteboard];
  [pasteboard clearContents];
}

RefPtr<ClipboardData> ClipboardMac::Read() {
  RefPtr<ClipboardData> data = ClipboardData::Create();
  NSPasteboard *pasteboard = [NSPasteboard generalPasteboard];

  // Richest format first, matching the order writers are told to use.
  NSString* html = [pasteboard stringForType:NSPasteboardTypeHTML];
  if (html) {
    data->Set(String("text/html"), ToString(html));
    NSString* source_url = [pasteboard stringForType:kSourceURLPasteboardType];
    if (source_url)
      data->set_source_url(ToString(source_url));
  }

  NSString* text = [pasteboard stringForType:NSPasteboardTypeString];
  if (text)
    data->Set(String("text/plain"), ToString(text));

  // Prefer the verbatim uri-list our own Write stores (it keeps non-file URIs); otherwise
  // synthesize one from any file URLs on the pasteboard (eg, a Finder copy).
  NSString* uri_list = [pasteboard stringForType:@"text/uri-list"];
  if (uri_list) {
    data->Set(String("text/uri-list"), ToString(uri_list));
  } else {
    NSArray* urls = [pasteboard
        readObjectsForClasses:@[ [NSURL class] ]
                      options:@{NSPasteboardURLReadingFileURLsOnlyKey : @YES}];
    if (urls.count > 0) {
      NSMutableArray* strings = [NSMutableArray arrayWithCapacity:urls.count];
      for (NSURL* url in urls)
        [strings addObject:url.absoluteString];
      data->Set(String("text/uri-list"), ToString([strings componentsJoinedByString:@"\r\n"]));
    }
  }

  NSData* custom = [pasteboard dataForType:kCustomDataPasteboardType];
  if (custom.length > 0)
    data->Set(String("application/x-ultralight-custom-data"),
              Buffer::CreateFromCopy(custom.bytes, custom.length));

  // Flavors stored under a literal MIME-shaped name (the Write path below) round-trip as
  // raw bytes. UTIs never contain '/', so this matches only MIME-named flavors.
  for (NSPasteboardItem* item in [pasteboard pasteboardItems]) {
    for (NSString* item_type in item.types) {
      String type = ToString(item_type);
      if (!IsMIMEShapedType(type) || data->Has(type))
        continue;
      NSData* bytes = [item dataForType:item_type];
      if (bytes.length > 0)
        data->Set(type, Buffer::CreateFromCopy(bytes.bytes, bytes.length));
    }
  }

  return data;
}

void ClipboardMac::Write(RefPtr<ClipboardData> data) {
  if (!data)
    return;

  NSPasteboardItem* item = [[NSPasteboardItem alloc] init];
  bool item_used = false;
  NSMutableArray* objects = [NSMutableArray array];

  for (size_t i = 0; i < data->size(); i++) {
    String type = data->type_at(i);
    ClipboardValue value = data->Get(type);
    if (type == String("text/plain") && value.is_text()) {
      [item setString:ToNSString(value.text().utf16()) forType:NSPasteboardTypeString];
      item_used = true;
      continue;
    }
    if (type == String("text/html") && value.is_text()) {
      [item setString:ToNSString(value.text().utf16()) forType:NSPasteboardTypeHTML];
      String source_url = data->source_url();
      if (!source_url.empty() && !(source_url == String("about:blank")))
        [item setString:ToNSString(source_url.utf16()) forType:kSourceURLPasteboardType];
      item_used = true;
      continue;
    }
    if (type == String("text/uri-list") && value.is_text()) {
      // The verbatim list rides under its MIME name (see Read); file URLs additionally get
      // their own pasteboard items, the flavor Finder and other mac apps read.
      NSString* uri_list = ToNSString(value.text().utf16());
      [item setString:uri_list forType:@"text/uri-list"];
      item_used = true;
      for (NSString* line in [uri_list
               componentsSeparatedByCharactersInSet:[NSCharacterSet newlineCharacterSet]]) {
        if (line.length == 0 || [line hasPrefix:@"#"])  // '#' lines are uri-list comments
          continue;
        NSURL* url = [NSURL URLWithString:line];
        if (url && url.fileURL)
          [objects addObject:url];
      }
      continue;
    }
    if (type == String("application/x-ultralight-custom-data")) {
      if (NSData* bytes = ToNSData(value)) {
        [item setData:bytes forType:kCustomDataPasteboardType];
        item_used = true;
      }
      continue;
    }
    // Any other MIME-shaped type goes on under its own name holding raw bytes (text
    // entries as UTF-8), so application-defined types survive a round trip.
    if (!IsMIMEShapedType(type))
      continue;
    if (NSData* bytes = ToNSData(value)) {
      [item setData:bytes forType:ToNSString(type.utf16())];
      item_used = true;
    }
  }

  if (item_used)
    [objects insertObject:item atIndex:0];

  // clearContents followed by one writeObjects is a single pasteboard generation, so the
  // whole payload lands atomically.
  NSPasteboard *pasteboard = [NSPasteboard generalPasteboard];
  [pasteboard clearContents];
  if (objects.count > 0)
    [pasteboard writeObjects:objects];
}

}  // namespace ultralight::platform
