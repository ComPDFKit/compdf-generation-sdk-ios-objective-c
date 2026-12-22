//  Copyright © 2014-2026 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/// An immutable snapshot of a provider's Layout fonts (iText FontSet, minimal subset).
NS_SWIFT_NAME(FontSet)
@interface CPDFGFontSet : NSObject
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;
/// Returns the number of font faces in the set, including standard PDF fonts if added.
- (NSInteger)size NS_SWIFT_NAME(size());
/// Returns whether a face with this font name (family, full or PostScript name) is present.
- (BOOL)contains:(NSString *)fontName NS_SWIFT_NAME(contains(_:));
@end

/// A reusable, thread-safe font collection for Layout documents and HTML conversion.
/// Consumers take independent snapshots. File contents are captured at registration time.
NS_SWIFT_NAME(FontProvider)
@interface CPDFGFontProvider : NSObject
/// Creates an empty provider without a default family override.
- (instancetype)init;
/// Creates an empty provider whose Layout default family is the given name (iText
/// FontProvider(String defaultFontFamily)). Returns nil for invalid UTF-8.
- (nullable instancetype)initWithDefaultFontFamily:(NSString *)family NS_SWIFT_NAME(init(_:));
/// Registers the default face of the local font at path.
/// Returns NO on read or registration failure.
- (BOOL)addFont:(NSString *)path NS_SWIFT_NAME(addFont(_:));
/// Registers a font's default face. Returns NO for invalid, duplicate or rejected input.
- (BOOL)addFontData:(NSData *)data NS_SWIFT_NAME(addFont(_:));
/// Registers every font file (.ttf, .otf, .ttc, .otc) directly in the directory and returns how many
/// were added. Each file is read once and also feeds HTML conversion snapshots.
- (NSInteger)addDirectory:(NSString *)path NS_SWIFT_NAME(addDirectory(_:));
/// Adds the 14 standard PDF fonts to Layout documents and returns how many faces were added.
/// HTML conversion does not use them (the HTML C API takes font data only).
- (NSInteger)addStandardPdfFonts NS_SWIFT_NAME(addStandardPdfFonts());
/// Returns a snapshot of the Layout font set.
- (CPDFGFontSet *)getFontSet NS_SWIFT_NAME(getFontSet());
/// Returns the number of successfully registered font sources (files or data, not standard fonts).
- (NSUInteger)fontCount NS_SWIFT_NAME(fontCount());
/// Clears registered fonts without changing the default family or any existing consumer snapshots.
- (void)removeAllFonts NS_SWIFT_NAME(removeAllFonts());
/// Optional Layout document family override. The HTML C API does not support this setting.
/// Use nil or an empty string to remove the override. Bad UTF-8 or embedded NUL is rejected.
/// Returns YES if the override was updated or cleared; invalid input leaves it unchanged.
- (BOOL)setDefaultFontFamily:(nullable NSString *)family NS_SWIFT_NAME(setDefaultFontFamily(_:));
/// Returns the current Layout default family override, or nil if none is set.
- (nullable NSString *)getDefaultFontFamily NS_SWIFT_NAME(getDefaultFontFamily());

- (BOOL)addFontFromFile:(NSString *)path NS_SWIFT_NAME(addFont(file:)) __attribute__((deprecated("Use addFont: / addFont(_:)")));
- (BOOL)addFontFromData:(NSData *)data NS_SWIFT_NAME(addFont(data:)) __attribute__((deprecated("Use addFontData: / addFont(_:)")));
- (nullable NSString *)defaultFontFamily NS_SWIFT_NAME(defaultFontFamily()) __attribute__((deprecated("Use getDefaultFontFamily")));
@end

NS_ASSUME_NONNULL_END
