//  Copyright © 2014-2026 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.

#import <CPDFGeneration/CPDFGLayout.h>

NS_ASSUME_NONNULL_BEGIN

@class CPDFGImage;
@class CPDFGListItem;
@class CPDFGText;

/// An image source for CPDFGImage (iText ImageData). Create instances with CPDFGImageDataFactory.
NS_SWIFT_NAME(ImageData)
@interface CPDFGImageData : NSObject
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;
/// The source string passed to the native image: a file path, a URL string or a data URI.
- (NSString *)getSource NS_SWIFT_NAME(getSource());
@end

/// Creates CPDFGImageData values (iText ImageDataFactory). Contents are not decoded here; an
/// unreadable source fails when the image is measured or laid out.
NS_SWIFT_NAME(ImageDataFactory)
@interface CPDFGImageDataFactory : NSObject
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;
/// Creates image data from a file path, or returns nil for an empty or invalid string.
+ (nullable CPDFGImageData *)createWithPath:(NSString *)path NS_SWIFT_NAME(create(_:));
/// Creates image data from a URL; file URLs become paths. Returns nil for an invalid URL.
+ (nullable CPDFGImageData *)createWithURL:(NSURL *)url NS_SWIFT_NAME(create(_:));
/// Creates image data from encoded PNG, JPEG, GIF, BMP, TIFF or WebP bytes, carried as a data URI.
/// Returns nil for empty data or an unrecognized format.
+ (nullable CPDFGImageData *)createWithData:(NSData *)data NS_SWIFT_NAME(create(_:));
@end

/// A block containing list items, with configurable markers and numbering.
NS_SWIFT_NAME(List)
@interface CPDFGList : CPDFGBlockElement
/// Creates an empty list with the default marker, or returns nil on failure.
- (nullable instancetype)init;
/// Creates an empty list using the specified numbering scheme, or returns nil on failure.
- (nullable instancetype)initWithListNumberingType:(CPDFGListNumberingType)type NS_SWIFT_NAME(init(_:));
- (nullable instancetype)initWithNumberingType:(CPDFGListNumberingType)type NS_SWIFT_NAME(init(numberingType:)) CPDFG_DEPRECATED("Use initWithListNumberingType: / List(_:)");
/// Appends a detached item and transfers its native ownership on success.
- (instancetype)addItem:(CPDFGListItem *)item NS_SWIFT_NAME(add(_:));
/// Creates and appends an item containing the supplied text.
- (instancetype)addString:(NSString *)text NS_SWIFT_NAME(add(_:));
/// Sets a literal text marker.
- (instancetype)setListSymbolString:(NSString *)symbol NS_SWIFT_NAME(setListSymbol(_:));
/// Generates markers using the specified numbering scheme.
- (instancetype)setListSymbolNumberingType:(CPDFGListNumberingType)type NS_SWIFT_NAME(setListSymbol(_:));
/// Clones the text element for use as a marker without adopting the original.
- (instancetype)setListSymbolText:(CPDFGText *)symbol NS_SWIFT_NAME(setListSymbol(_:));
/// Clones the image for use as a marker without adopting the original.
- (instancetype)setListSymbolImage:(CPDFGImage *)symbol NS_SWIFT_NAME(setListSymbol(_:));
/// Sets the marker indent in PDF points.
- (instancetype)setSymbolIndent:(float)indent NS_SWIFT_NAME(setSymbolIndent(_:));
/// Sets the first numbering value, not the position of an item in the list.
- (instancetype)setItemStartIndex:(NSInteger)index NS_SWIFT_NAME(setItemStartIndex(_:));
/// Sets text before a generated number.
- (instancetype)setPreSymbolText:(NSString *)text NS_SWIFT_NAME(setPreSymbolText(_:));
/// Sets text after a generated number.
- (instancetype)setPostSymbolText:(NSString *)text NS_SWIFT_NAME(setPostSymbolText(_:));
/// Returns the own marker indent in points, or -1 (automatic) if unset or on error.
- (float)getSymbolIndent NS_SWIFT_NAME(getSymbolIndent());
/// Returns the own pre-symbol text, "" if unset, or nil on error.
- (nullable NSString *)getPreSymbolText NS_SWIFT_NAME(getPreSymbolText());
/// Returns the own post-symbol text, "." if unset, or nil on error.
- (nullable NSString *)getPostSymbolText NS_SWIFT_NAME(getPostSymbolText());
@end

/// A list entry that can contain block elements and images (iText ListItem extends Div).
/// Area breaks are not supported inside list items.
NS_SWIFT_NAME(ListItem)
@interface CPDFGListItem : CPDFGDiv
/// Creates an empty item, or returns nil on failure.
- (nullable instancetype)init;
/// Creates an item containing the supplied text, or returns nil on failure.
- (nullable instancetype)initWithString:(NSString *)text NS_SWIFT_NAME(init(_:));
/// Creates an item containing the detached image, or returns nil on failure.
- (nullable instancetype)initWithImage:(CPDFGImage *)image NS_SWIFT_NAME(init(_:));
/// Appends a detached image and transfers its native ownership on success.
- (instancetype)addImage:(CPDFGImage *)image NS_SWIFT_NAME(add(_:));
/// Unavailable: the native list item has no area-break overload. A call through a CPDFGDiv
/// reference fails with CPDFGErrorInvalidArgument and leaves the break detached.
- (instancetype)addAreaBreak:(CPDFGAreaBreak *)areaBreak NS_UNAVAILABLE;
/// Sets a literal marker for this item.
- (instancetype)setListSymbolString:(NSString *)symbol NS_SWIFT_NAME(setListSymbol(_:));
/// Selects the numbering scheme for this item's marker.
- (instancetype)setListSymbolNumberingType:(CPDFGListNumberingType)type NS_SWIFT_NAME(setListSymbol(_:));
- (instancetype)addBlockElement:(id<CPDFGIBlockElement>)element NS_SWIFT_UNAVAILABLE("Use add(_:)") CPDFG_DEPRECATED("Use addBlock:");
@end

/// An inline leaf element; block containers can insert it through their image overloads.
NS_SWIFT_NAME(Image)
@interface CPDFGImage : CPDFGAbstractElement <CPDFGILeafElement, CPDFGLayoutBoxProperties>
- (instancetype)init NS_UNAVAILABLE;
/// Creates an image from its source string, or returns nil on failure. Construction does not
/// guarantee the dimensions can be read.
- (nullable instancetype)initWithSource:(NSString *)source NS_SWIFT_NAME(init(source:));
/// Creates an image from image data, or returns nil on failure.
- (nullable instancetype)initWithImageData:(CPDFGImageData *)data NS_SWIFT_NAME(init(_:));
/// Places the image at fixed page coordinates with its own width (iText Image.setFixedPosition).
- (instancetype)setFixedPosition:(float)left bottom:(float)bottom NS_SWIFT_NAME(setFixedPosition(_:_:));
/// Places the image at fixed coordinates on a one-based page with its own width.
- (instancetype)setFixedPositionOnPage:(NSInteger)pageNumber left:(float)left bottom:(float)bottom NS_SWIFT_NAME(setFixedPosition(_:_:_:));
/// Returns the image source string, or nil on failure.
- (nullable NSString *)getSource NS_SWIFT_NAME(getSource());
/// Returns the natural width in pixels, or nil on failure; check lastError immediately.
- (nullable NSNumber *)getImageWidth NS_SWIFT_NAME(getImageWidth());
/// Returns the natural height in pixels, or nil on failure; check lastError immediately.
- (nullable NSNumber *)getImageHeight NS_SWIFT_NAME(getImageHeight());
/**
 Fits the image within a box while preserving its aspect ratio.
 @param width Positive bounding width in points.
 @param height Positive bounding height in points.
 */
- (instancetype)scaleToFitWidth:(float)width height:(float)height NS_SWIFT_NAME(scaleToFit(width:height:));
/**
 Sets absolute layout dimensions rather than scale factors.
 @param width Width in points; -1 is also accepted.
 @param height Height in points; -1 is also accepted.
 */
- (instancetype)scaleAbsoluteWidth:(float)width height:(float)height NS_SWIFT_NAME(scaleAbsolute(width:height:));
/**
 Scales the image independently on each axis.
 @param horizontal Positive horizontal multiplier.
 @param vertical Positive vertical multiplier.
 */
- (instancetype)scaleHorizontal:(float)horizontal vertical:(float)vertical NS_SWIFT_NAME(scale(horizontal:vertical:));
/// Enables or disables automatic image scaling.
- (instancetype)setAutoScale:(BOOL)enabled NS_SWIFT_NAME(setAutoScale(_:));
/// Enables or disables automatic width scaling.
- (instancetype)setAutoScaleWidth:(BOOL)enabled NS_SWIFT_NAME(setAutoScaleWidth(_:));
/// Enables or disables automatic height scaling.
- (instancetype)setAutoScaleHeight:(BOOL)enabled NS_SWIFT_NAME(setAutoScaleHeight(_:));
/// Selects how image content fits the layout box.
- (instancetype)setObjectFit:(CPDFGObjectFit)fit NS_SWIFT_NAME(setObjectFit(_:));
@end

/// A block that draws a separator using a line drawer.
NS_SWIFT_NAME(LineSeparator)
@interface CPDFGLineSeparator : CPDFGBlockElement
- (instancetype)init NS_UNAVAILABLE;
/// Creates a separator using the supplied stroke settings, or returns nil on failure.
- (nullable instancetype)initWithLineDrawer:(CPDFGLineDrawer *)drawer NS_SWIFT_NAME(init(_:));
- (nullable instancetype)initWithDrawer:(CPDFGLineDrawer *)drawer NS_SWIFT_NAME(init(drawer:)) CPDFG_DEPRECATED("Use initWithLineDrawer: / LineSeparator(_:)");
@end

/// A layout break, neither a block nor a leaf. Insert it with an area-break overload.
/// The native break has no styling, so the inherited styling setters are unavailable; generic
/// property access (setProperty:value: and friends) and lastError remain.
NS_SWIFT_NAME(AreaBreak)
@interface CPDFGAreaBreak : CPDFGElementPropertyContainer <CPDFGIElement>
/// Creates a default layout break, or returns nil on failure.
- (nullable instancetype)init;
/// Creates a break targeting the specified layout area or page, or returns nil on failure.
- (nullable instancetype)initWithAreaBreakType:(CPDFGAreaBreakType)type NS_SWIFT_NAME(init(_:));
/// Creates a page break whose next page has the specified size, or returns nil on failure.
- (nullable instancetype)initWithAreaPageSize:(CPDFGPageSize *)size NS_SWIFT_NAME(init(_:));
- (nullable instancetype)initWithType:(CPDFGAreaBreakType)type NS_SWIFT_NAME(init(type:)) CPDFG_DEPRECATED("Use initWithAreaBreakType: / AreaBreak(_:)");
- (nullable instancetype)initWithPageSize:(CPDFGPageSize *)size NS_SWIFT_NAME(init(pageSize:)) CPDFG_DEPRECATED("Use initWithAreaPageSize: / AreaBreak(_:)");
- (instancetype)setFontSize:(float)value NS_UNAVAILABLE;
- (instancetype)setOpacity:(float)value NS_UNAVAILABLE;
- (instancetype)setCharacterSpacing:(float)value NS_UNAVAILABLE;
- (instancetype)setWordSpacing:(float)value NS_UNAVAILABLE;
- (instancetype)setStrokeWidth:(float)value NS_UNAVAILABLE;
- (instancetype)setFontColor:(CPDFGColor *)value NS_UNAVAILABLE;
- (instancetype)setStrokeColor:(CPDFGColor *)value NS_UNAVAILABLE;
- (instancetype)setBackgroundColor:(CPDFGColor *)value NS_UNAVAILABLE;
- (instancetype)setBorder:(CPDFGBorder *)value NS_UNAVAILABLE;
- (instancetype)setBorderTop:(CPDFGBorder *)value NS_UNAVAILABLE;
- (instancetype)setBorderBottom:(CPDFGBorder *)value NS_UNAVAILABLE;
- (instancetype)setBorderLeft:(CPDFGBorder *)value NS_UNAVAILABLE;
- (instancetype)setBorderRight:(CPDFGBorder *)value NS_UNAVAILABLE;
- (instancetype)setBorderRadius:(CPDFGBorderRadius *)value NS_UNAVAILABLE;
- (instancetype)setTextAlignment:(CPDFGTextAlignment)value NS_UNAVAILABLE;
- (instancetype)setHorizontalAlignment:(CPDFGHorizontalAlignment)value NS_UNAVAILABLE;
- (instancetype)simulateBold NS_UNAVAILABLE;
- (instancetype)simulateItalic NS_UNAVAILABLE;
- (instancetype)setUnderline NS_UNAVAILABLE;
- (instancetype)setLineThrough NS_UNAVAILABLE;
- (instancetype)setFontFamily:(NSString *)family NS_UNAVAILABLE;
- (instancetype)setFontFamilies:(NSArray<NSString *> *)families NS_UNAVAILABLE;
- (instancetype)setFontColor:(CPDFGColor *)value opacity:(float)opacity NS_UNAVAILABLE;
- (instancetype)setBackgroundColor:(CPDFGColor *)value opacity:(float)opacity NS_UNAVAILABLE;
- (instancetype)setStrokeColor:(CPDFGColor *)value opacity:(float)opacity NS_UNAVAILABLE;
- (instancetype)setUnderlineWithThickness:(float)thickness yPosition:(float)yPosition NS_UNAVAILABLE;
- (instancetype)setBorderTopLeftRadius:(CPDFGBorderRadius *)value NS_UNAVAILABLE;
- (instancetype)setBorderTopRightRadius:(CPDFGBorderRadius *)value NS_UNAVAILABLE;
- (instancetype)setBorderBottomRightRadius:(CPDFGBorderRadius *)value NS_UNAVAILABLE;
- (instancetype)setBorderBottomLeftRadius:(CPDFGBorderRadius *)value NS_UNAVAILABLE;
- (instancetype)setBaseDirection:(CPDFGBaseDirection)value NS_UNAVAILABLE;
- (instancetype)setTextRenderingMode:(CPDFGTextRenderingMode)value NS_UNAVAILABLE;
- (instancetype)setFixedPosition:(float)left bottom:(float)bottom width:(float)width NS_UNAVAILABLE;
- (instancetype)setFixedPosition:(float)left bottom:(float)bottom unitWidth:(CPDFGUnitValue *)width NS_UNAVAILABLE;
- (instancetype)setFixedPositionOnPage:(NSInteger)pageNumber left:(float)left bottom:(float)bottom width:(float)width NS_UNAVAILABLE;
- (instancetype)setRelativePosition:(float)left top:(float)top right:(float)right bottom:(float)bottom NS_UNAVAILABLE;
- (instancetype)setFixedPositionLeft:(float)left bottom:(float)bottom width:(float)width NS_UNAVAILABLE;
- (instancetype)setRelativePositionLeft:(float)left top:(float)top right:(float)right bottom:(float)bottom NS_UNAVAILABLE;
@end

/// An inline leaf that advances text to a tab stop.
NS_SWIFT_NAME(Tab)
@interface CPDFGTab : CPDFGAbstractElement <CPDFGILeafElement>
/// Creates an inline tab, or returns nil on failure.
- (nullable instancetype)init;
@end

/// A paragraph tab-stop value, not an element in the layout tree.
NS_SWIFT_NAME(TabStop)
@interface CPDFGTabStop : NSObject
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;
/// Creates a left-aligned tab stop at the position in points, or returns nil on failure.
- (nullable instancetype)initWithTabPosition:(float)position NS_SWIFT_NAME(init(_:));
/**
 Creates an aligned tab stop, or returns nil on failure.
 @param position Tab position in points.
 @param alignment Alignment of text at this position.
 */
- (nullable instancetype)initWithTabPosition:(float)position tabAlignment:(CPDFGTabAlignment)alignment NS_SWIFT_NAME(init(_:_:));
/**
 Creates an aligned tab stop, or returns nil on failure.
 @param position Tab position in points.
 @param alignment Alignment of text at this position.
 @param leader Line drawer for the space before the tab stop.
 */
- (nullable instancetype)initWithTabPosition:(float)position tabAlignment:(CPDFGTabAlignment)alignment
                                   tabLeader:(CPDFGLineDrawer *)leader NS_SWIFT_NAME(init(_:_:_:));
- (nullable instancetype)initWithPosition:(float)position NS_SWIFT_NAME(init(position:)) CPDFG_DEPRECATED("Use initWithTabPosition: / TabStop(_:)");
- (nullable instancetype)initWithPosition:(float)position alignment:(CPDFGTabAlignment)alignment NS_SWIFT_NAME(init(position:alignment:)) CPDFG_DEPRECATED("Use initWithTabPosition:tabAlignment: / TabStop(_:_:)");
- (nullable instancetype)initWithPosition:(float)position alignment:(CPDFGTabAlignment)alignment
                                  leader:(CPDFGLineDrawer *)leader NS_SWIFT_NAME(init(position:alignment:leader:)) CPDFG_DEPRECATED("Use initWithTabPosition:tabAlignment:tabLeader: / TabStop(_:_:_:)");
/// Returns the tab position in PDF points.
- (float)getTabPosition NS_SWIFT_NAME(getTabPosition());
/// Returns how text aligns at this tab stop.
- (CPDFGTabAlignment)getTabAlignment NS_SWIFT_NAME(getTabAlignment());
/// A Unicode scalar value. Returns nil for surrogates or values outside Unicode.
- (nullable instancetype)setTabAnchor:(uint32_t)anchor NS_SWIFT_NAME(setTabAnchor(_:));
/// Returns the Unicode scalar used for anchor alignment.
- (uint32_t)getTabAnchor NS_SWIFT_NAME(getTabAnchor());
@end

NS_ASSUME_NONNULL_END
