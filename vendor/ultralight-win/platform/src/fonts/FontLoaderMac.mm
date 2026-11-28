#import <Platform/fonts/FontLoaderMac.h>
#import <Foundation/Foundation.h>
#import <CoreFoundation/CoreFoundation.h>
#import <CoreText/CoreText.h>
#include "FallbackFont.h"
#include <Ultralight/View.h>
#include <vector>

namespace ultralight::platform {

FontLoaderMac::FontLoaderMac() {}

FontLoaderMac::~FontLoaderMac() {}
    
String FontLoaderMac::fallback_font() const {
    return "Fallback-Font-Roboto";
}
    
static String16 ToString16(CFStringRef str) {
    if (!str)
        return String16();
    CFIndex size = CFStringGetLength(str);
    std::vector<Char16> buffer(size);
    CFStringGetCharacters(str, CFRangeMake(0, size), (UniChar*)buffer.data());
    return String16(buffer.data(), size);
}

String FontLoaderMac::fallback_font_for_characters(const String& characters, int weight, bool italic) const {
    String16 characters16 = characters.utf16();
    CFStringRef str = CFStringCreateWithCharacters(kCFAllocatorDefault, reinterpret_cast<const UniChar*>(characters16.data()), characters16.length());
    // Use Helvetica as our base font, go through its cascade list to find a system fallback that can display the given charachters
    CTFontRef base_font = CTFontCreateWithName(CFSTR("Helvetica"), 12.0, NULL);
    CTFontRef font = CTFontCreateForString(base_font, str, {0, (CFIndex)characters16.length()});
    CFStringRef family = CTFontCopyFamilyName(font);
    String16 result = ToString16(family);
    if (family)
        CFRelease(family);
    if (font)
        CFRelease(font);
    if (base_font)
        CFRelease(base_font);
    if (str)
        CFRelease(str);
    if (result.empty())
        return fallback_font();
    return result;
}

static NSString* ToNSString(const String16& str) {
    auto pathData = [[NSData alloc] initWithBytesNoCopy:const_cast<void*>(reinterpret_cast<const void*>(str.data()))
                                                 length:str.length() * sizeof(Char16)
                                           freeWhenDone:NO];
    return [[NSString alloc] initWithData:pathData
                                 encoding:NSUTF16LittleEndianStringEncoding];
}
    
static bool Equals(const String16& a, const String16& b) {
    if (a.length() != b.length())
        return false;

    for (size_t i = 0; i < a.length(); ++i)
        if (a.data()[i] != b.data()[i])
            return false;

    return true;
}

// CSS family names match case-insensitively; the system-font alias tokens
// arrive as the author typed them (only the parser keywords are canonical).
static bool EqualsIgnoringASCIICase(const String16& a, const String16& b) {
    if (a.length() != b.length())
        return false;

    for (size_t i = 0; i < a.length(); ++i) {
        Char16 ca = a.data()[i];
        Char16 cb = b.data()[i];
        if (ca >= 'A' && ca <= 'Z')
            ca += 'a' - 'A';
        if (cb >= 'A' && cb <= 'Z')
            cb += 'a' - 'A';
        if (ca != cb)
            return false;
    }

    return true;
}
    
#define kCTFontWeightUltraLight -0.8
#define kCTFontWeightThin -0.6
#define kCTFontWeightLight -0.4
#define kCTFontWeightRegular 0
#define kCTFontWeightMedium 0.23
#define kCTFontWeightSemibold 0.3
#define kCTFontWeightBold 0.4
#define kCTFontWeightHeavy 0.56
#define kCTFontWeightBlack 0.62

static NSDictionary* createFontAttributes(NSString* family, int weight, bool italic, float size)
{
    NSMutableDictionary* traitsDictionary = [[NSMutableDictionary alloc] init];
    
    float ctWeight = kCTFontWeightRegular;
    if (weight < 150)
        ctWeight = kCTFontWeightUltraLight;
    else if (weight < 250)
        ctWeight = kCTFontWeightThin;
    else if (weight < 350)
        ctWeight = kCTFontWeightLight;
    else if (weight < 450)
        ctWeight = kCTFontWeightRegular;
    else if (weight < 550)
        ctWeight = kCTFontWeightMedium;
    else if (weight < 650)
        ctWeight = kCTFontWeightSemibold;
    else if (weight < 750)
        ctWeight = kCTFontWeightBold;
    else if (weight < 850)
        ctWeight = kCTFontWeightHeavy;
    else
        ctWeight = kCTFontWeightBlack;
    
    [traitsDictionary setObject:[NSNumber numberWithFloat:ctWeight] forKey:static_cast<NSString *>(kCTFontWeightTrait)];
    
    if (italic)
        [traitsDictionary setObject:[NSNumber numberWithInt:kCTFontItalicTrait] forKey:static_cast<NSString *>(kCTFontSymbolicTrait)];
    
    return @{
             (NSString *)kCTFontFamilyNameAttribute : family,
             (NSString *)kCTFontSizeAttribute : [NSNumber numberWithFloat:size],
             (NSString*)kCTFontTraitsAttribute : traitsDictionary };
}

// The descriptors CoreText enumerates for a file come in the collection's face
// order, so the position of the face with the matched PostScript name is its
// index (the convention Skia relies on for its ttc index).
static int FaceIndexInCollection(CFURLRef url, CFStringRef postscript_name) {
    if (!postscript_name)
        return -1;
    CFArrayRef faces = CTFontManagerCreateFontDescriptorsFromURL(url);
    if (!faces)
        return -1;
    int result = -1;
    CFIndex count = CFArrayGetCount(faces);
    if (count > 1) {
        for (CFIndex i = 0; i < count; ++i) {
            CTFontDescriptorRef face = (CTFontDescriptorRef)CFArrayGetValueAtIndex(faces, i);
            CFStringRef name = (CFStringRef)CTFontDescriptorCopyAttribute(face, kCTFontNameAttribute);
            bool match = name && CFStringCompare(name, postscript_name, 0) == kCFCompareEqualTo;
            if (name)
                CFRelease(name);
            if (match) {
                result = (int)i;
                break;
            }
        }
    }
    CFRelease(faces);
    return result;
}

RefPtr<FontFile> FontLoaderMac::Load(const String& family, int weight, bool italic) {
    String16 family_name = family.utf16();
    // The CSS system-font tokens all resolve to the hidden system UI family
    // (matching Safari's -apple-system and Chrome's system-ui handling).
    if (EqualsIgnoringASCIICase(family_name, String("-apple-system").utf16())
        || EqualsIgnoringASCIICase(family_name, String("system-ui").utf16())
        || EqualsIgnoringASCIICase(family_name, String("BlinkMacSystemFont").utf16()))
        family_name = String(".AppleSystemUIFont").utf16();

    if (Equals(family_name, fallback_font().utf16())) {
        // Use embedded font file as the last resort fallback
        // We don't specify a destruction callback since the bytes are embedded in the binary.
        auto buffer = Buffer::Create((void*)const_cast<unsigned char*>(&Roboto_Regular_ttf[0]), 
            sizeof(Roboto_Regular_ttf), nullptr, nullptr);
        return FontFile::Create(buffer);
    }
    
    CTFontDescriptorRef descriptor = CTFontDescriptorCreateWithAttributes(
      (CFDictionaryRef)createFontAttributes(ToNSString(family_name), weight, italic, 12.0));
    NSURL* url = (__bridge_transfer NSURL*)CTFontDescriptorCopyAttribute(descriptor, kCTFontURLAttribute);
    CFStringRef postscript_name = (CFStringRef)CTFontDescriptorCopyAttribute(descriptor, kCTFontNameAttribute);
    CFRelease(descriptor);

    if (!url) {
        if (postscript_name)
            CFRelease(postscript_name);
        return nullptr;
    }

    int face_index = FaceIndexInCollection((__bridge CFURLRef)url, postscript_name);
    if (postscript_name)
        CFRelease(postscript_name);

    NSString* fontPath = [NSString stringWithString:[url path]];

    ultralight::String8 filepath([fontPath UTF8String]);
    return FontFile::Create(filepath, face_index);
}

// The families Safari and Chrome resolve the generic CSS families to on macOS (WebKit's own
// Cocoa defaults, except monospace: both browsers use Menlo over WebKit's Courier).
void ApplyDefaultFontFamilies(ViewConfig& config) {
    config.font_family_standard = "Times";
    config.font_family_serif = "Times";
    config.font_family_sans_serif = "Helvetica";
    config.font_family_fixed = "Menlo";
    config.font_family_cursive = "Apple Chancery";
    config.font_family_fantasy = "Papyrus";
    config.font_family_pictograph = "Apple Color Emoji";
}

}  // namespace ultralight::platform

