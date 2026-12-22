//  Copyright © 2014-2026 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/// Marks a pre-iText-9.8 spelling kept only as a source-compatible alias.
#ifndef CPDFG_DEPRECATED
#define CPDFG_DEPRECATED(message) __attribute__((deprecated(message)))
#endif

typedef NS_ENUM(NSInteger, CPDFGTextAlignment) {
    CPDFGTextAlignmentLeft,
    CPDFGTextAlignmentCenter,
    CPDFGTextAlignmentRight,
    CPDFGTextAlignmentJustified,
    CPDFGTextAlignmentJustifiedAll,
} NS_SWIFT_NAME(TextAlignment);

typedef NS_ENUM(NSInteger, CPDFGHorizontalAlignment) {
    CPDFGHorizontalAlignmentLeft,
    CPDFGHorizontalAlignmentCenter,
    CPDFGHorizontalAlignmentRight,
} NS_SWIFT_NAME(HorizontalAlignment);

typedef NS_ENUM(NSInteger, CPDFGVerticalAlignment) {
    CPDFGVerticalAlignmentTop,
    CPDFGVerticalAlignmentMiddle,
    CPDFGVerticalAlignmentBottom,
} NS_SWIFT_NAME(VerticalAlignment);

typedef NS_ENUM(NSInteger, CPDFGListNumberingType) {
    CPDFGListNumberingTypeDecimal,
    CPDFGListNumberingTypeDecimalLeadingZero,
    CPDFGListNumberingTypeRomanLower,
    CPDFGListNumberingTypeRomanUpper,
    CPDFGListNumberingTypeEnglishLower,
    CPDFGListNumberingTypeEnglishUpper,
    CPDFGListNumberingTypeGreekLower,
    CPDFGListNumberingTypeGreekUpper,
    CPDFGListNumberingTypeZapfDingbats1,
    CPDFGListNumberingTypeZapfDingbats2,
    CPDFGListNumberingTypeZapfDingbats3,
    CPDFGListNumberingTypeZapfDingbats4,
} NS_SWIFT_NAME(ListNumberingType);

typedef NS_ENUM(NSInteger, CPDFGAreaBreakType) {
    CPDFGAreaBreakTypeNextArea,
    CPDFGAreaBreakTypeNextPage,
    CPDFGAreaBreakTypeLastPage,
} NS_SWIFT_NAME(AreaBreakType);

typedef NS_ENUM(NSInteger, CPDFGObjectFit) {
    CPDFGObjectFitFill,
    CPDFGObjectFitContain,
    CPDFGObjectFitCover,
    CPDFGObjectFitScaleDown,
    CPDFGObjectFitNone,
} NS_SWIFT_NAME(ObjectFit);

typedef NS_ENUM(NSInteger, CPDFGCaptionSide) {
    CPDFGCaptionSideTop,
    CPDFGCaptionSideBottom,
} NS_SWIFT_NAME(CaptionSide);

typedef NS_ENUM(NSInteger, CPDFGTabAlignment) {
    CPDFGTabAlignmentLeft,
    CPDFGTabAlignmentRight,
    CPDFGTabAlignmentCenter,
    CPDFGTabAlignmentAnchor,
} NS_SWIFT_NAME(TabAlignment);

typedef NS_ENUM(NSInteger, CPDFGBorderCollapsePropertyValue) {
    CPDFGBorderCollapsePropertyValueCollapse,
    CPDFGBorderCollapsePropertyValueSeparate,
} NS_SWIFT_NAME(BorderCollapsePropertyValue);

/// iText FloatPropertyValue, for CPDFGPropertyFloat.
typedef NS_ENUM(NSInteger, CPDFGFloatPropertyValue) {
    CPDFGFloatPropertyValueLeft NS_SWIFT_NAME(LEFT),
    CPDFGFloatPropertyValueRight NS_SWIFT_NAME(RIGHT),
    CPDFGFloatPropertyValueNone NS_SWIFT_NAME(NONE),
} NS_SWIFT_NAME(FloatPropertyValue);

/// iText ClearPropertyValue, for CPDFGPropertyClear.
typedef NS_ENUM(NSInteger, CPDFGClearPropertyValue) {
    CPDFGClearPropertyValueLeft NS_SWIFT_NAME(LEFT),
    CPDFGClearPropertyValueRight NS_SWIFT_NAME(RIGHT),
    CPDFGClearPropertyValueBoth NS_SWIFT_NAME(BOTH),
    CPDFGClearPropertyValueNone NS_SWIFT_NAME(NONE),
} NS_SWIFT_NAME(ClearPropertyValue);

/// iText OverflowPropertyValue, for CPDFGPropertyOverflowX / CPDFGPropertyOverflowY.
/// FIT fits content to the area (native default), VISIBLE keeps content at its own size and lets it
/// overflow, HIDDEN clips.
typedef NS_ENUM(NSInteger, CPDFGOverflowPropertyValue) {
    CPDFGOverflowPropertyValueFit NS_SWIFT_NAME(FIT),
    CPDFGOverflowPropertyValueVisible NS_SWIFT_NAME(VISIBLE),
    CPDFGOverflowPropertyValueHidden NS_SWIFT_NAME(HIDDEN),
} NS_SWIFT_NAME(OverflowPropertyValue);

/// iText BoxSizingPropertyValue, for CPDFGPropertyBoxSizing.
typedef NS_ENUM(NSInteger, CPDFGBoxSizingPropertyValue) {
    CPDFGBoxSizingPropertyValueContentBox NS_SWIFT_NAME(CONTENT_BOX),
    CPDFGBoxSizingPropertyValueBorderBox NS_SWIFT_NAME(BORDER_BOX),
} NS_SWIFT_NAME(BoxSizingPropertyValue);

/// iText BaseDirection, for CPDFGPropertyBaseDirection. NO_BIDI has no native equivalent and is
/// rejected with CPDFGErrorInvalidArgument.
typedef NS_ENUM(NSInteger, CPDFGBaseDirection) {
    CPDFGBaseDirectionNoBidi NS_SWIFT_NAME(NO_BIDI),
    CPDFGBaseDirectionDefaultBidi NS_SWIFT_NAME(DEFAULT_BIDI),
    CPDFGBaseDirectionLeftToRight NS_SWIFT_NAME(LEFT_TO_RIGHT),
    CPDFGBaseDirectionRightToLeft NS_SWIFT_NAME(RIGHT_TO_LEFT),
} NS_SWIFT_NAME(BaseDirection);

/// iText ListSymbolAlignment, for CPDFGPropertyListSymbolAlignment.
typedef NS_ENUM(NSInteger, CPDFGListSymbolAlignment) {
    CPDFGListSymbolAlignmentRight NS_SWIFT_NAME(RIGHT),
    CPDFGListSymbolAlignmentLeft NS_SWIFT_NAME(LEFT),
} NS_SWIFT_NAME(ListSymbolAlignment);

/// iText TextRenderingMode values (PdfCanvasConstants.TextRenderingMode) for setTextRenderingMode.
typedef NS_ENUM(NSInteger, CPDFGTextRenderingMode) {
    CPDFGTextRenderingModeFill NS_SWIFT_NAME(FILL) = 0,
    CPDFGTextRenderingModeStroke NS_SWIFT_NAME(STROKE) = 1,
    CPDFGTextRenderingModeFillStroke NS_SWIFT_NAME(FILL_STROKE) = 2,
    CPDFGTextRenderingModeInvisible NS_SWIFT_NAME(INVISIBLE) = 3,
    CPDFGTextRenderingModeFillClip NS_SWIFT_NAME(FILL_CLIP) = 4,
    CPDFGTextRenderingModeStrokeClip NS_SWIFT_NAME(STROKE_CLIP) = 5,
    CPDFGTextRenderingModeFillStrokeClip NS_SWIFT_NAME(FILL_STROKE_CLIP) = 6,
    CPDFGTextRenderingModeClip NS_SWIFT_NAME(CLIP) = 7,
} NS_SWIFT_NAME(TextRenderingMode);

/// The subset of iText Property keys supported by setProperty / getOwnProperty / hasOwnProperty /
/// deleteOwnProperty. Raw values equal iText 9.8 Property IDs; values of 1000 and above are
/// CPDFGeneration extensions with no iText 9.8 Property constant.
/// Value types: Boolean and numeric keys take NSNumber; FONT_SCRIPT, LIST_SYMBOL_PRE_TEXT and
/// LIST_SYMBOL_POST_TEXT take NSString; enum keys take an NSNumber holding the enum named in the
/// comment; ORPHANS_CONTROL / WIDOWS_CONTROL take the minimum line count as NSNumber (iText takes a
/// ParagraphOrphansControl / ParagraphWidowsControl object); FONT_SCRIPT takes an ISO 15924 code such
/// as "Arab" (iText takes Character.UnicodeScript).
typedef NS_ENUM(NSInteger, CPDFGProperty) {
    CPDFGPropertyBaseDirection NS_SWIFT_NAME(BASE_DIRECTION) = 7,          // CPDFGBaseDirection
    CPDFGPropertyCharacterSpacing NS_SWIFT_NAME(CHARACTER_SPACING) = 15,   // float points
    CPDFGPropertyFontScript NS_SWIFT_NAME(FONT_SCRIPT) = 23,               // NSString
    CPDFGPropertyFontSize NS_SWIFT_NAME(FONT_SIZE) = 24,                   // float points
    CPDFGPropertyHorizontalScaling NS_SWIFT_NAME(HORIZONTAL_SCALING) = 29, // float
    CPDFGPropertyKeepTogether NS_SWIFT_NAME(KEEP_TOGETHER) = 32,           // BOOL
    CPDFGPropertyListSymbolAlignment NS_SWIFT_NAME(LIST_SYMBOL_ALIGNMENT) = 38, // CPDFGListSymbolAlignment
    CPDFGPropertyListSymbolIndent NS_SWIFT_NAME(LIST_SYMBOL_INDENT) = 39,  // float points
    CPDFGPropertyListSymbolPreText NS_SWIFT_NAME(LIST_SYMBOL_PRE_TEXT) = 41,   // NSString
    CPDFGPropertyListSymbolPostText NS_SWIFT_NAME(LIST_SYMBOL_POST_TEXT) = 42, // NSString
    CPDFGPropertySpacingRatio NS_SWIFT_NAME(SPACING_RATIO) = 61,           // float
    CPDFGPropertyTextRenderingMode NS_SWIFT_NAME(TEXT_RENDERING_MODE) = 71, // CPDFGTextRenderingMode
    CPDFGPropertyTextRise NS_SWIFT_NAME(TEXT_RISE) = 72,                   // float points
    CPDFGPropertyWordSpacing NS_SWIFT_NAME(WORD_SPACING) = 78,             // float points
    CPDFGPropertyKeepWithNext NS_SWIFT_NAME(KEEP_WITH_NEXT) = 81,          // BOOL
    CPDFGPropertyFillAvailableArea NS_SWIFT_NAME(FILL_AVAILABLE_AREA) = 86, // BOOL
    CPDFGPropertyFillAvailableAreaOnSplit NS_SWIFT_NAME(FILL_AVAILABLE_AREA_ON_SPLIT) = 87, // BOOL
    CPDFGPropertyCollapsingMargins NS_SWIFT_NAME(COLLAPSING_MARGINS) = 89, // BOOL
    CPDFGPropertyOpacity NS_SWIFT_NAME(OPACITY) = 92,                      // float 0...1
    CPDFGPropertyFloat NS_SWIFT_NAME(FLOAT) = 99,                          // CPDFGFloatPropertyValue
    CPDFGPropertyClear NS_SWIFT_NAME(CLEAR) = 100,                         // CPDFGClearPropertyValue
    CPDFGPropertyOverflowX NS_SWIFT_NAME(OVERFLOW_X) = 103,                // CPDFGOverflowPropertyValue
    CPDFGPropertyOverflowY NS_SWIFT_NAME(OVERFLOW_Y) = 104,                // CPDFGOverflowPropertyValue
    CPDFGPropertyBoxSizing NS_SWIFT_NAME(BOX_SIZING) = 105,                // CPDFGBoxSizingPropertyValue
    CPDFGPropertyOrphansControl NS_SWIFT_NAME(ORPHANS_CONTROL) = 121,      // int minimum lines
    CPDFGPropertyWidowsControl NS_SWIFT_NAME(WIDOWS_CONTROL) = 122,        // int minimum lines
    CPDFGPropertyExtendBottomRow NS_SWIFT_NAME(EXTEND_BOTTOM_ROW) = 1000,  // BOOL (extension)
    CPDFGPropertyExtendBottomRowOnSplit NS_SWIFT_NAME(EXTEND_BOTTOM_ROW_ON_SPLIT) = 1001, // BOOL (extension)
} NS_SWIFT_NAME(Property);

/// A mutable length in PDF points (1/72 inch) or percent (100 means the full extent).
NS_SWIFT_NAME(UnitValue)
@interface CPDFGUnitValue : NSObject
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;
/// iText UnitValue.POINT (1).
@property (class, readonly) NSInteger POINT NS_SWIFT_NAME(POINT);
/// iText UnitValue.PERCENT (2).
@property (class, readonly) NSInteger PERCENT NS_SWIFT_NAME(PERCENT);
/**
 Creates a value with an explicit unit, or returns nil for an unknown unit or nonfinite value.
 @param unitType POINT or PERCENT.
 @param value Magnitude in that unit.
 */
- (nullable instancetype)initWithUnitType:(NSInteger)unitType value:(float)value NS_SWIFT_NAME(init(_:_:));
/// Creates a length in points, or returns nil for a nonfinite value.
+ (nullable instancetype)createPointValue:(float)value NS_SWIFT_NAME(createPointValue(_:));
/// Creates a percentage length, or returns nil for a nonfinite value.
+ (nullable instancetype)createPercentValue:(float)value NS_SWIFT_NAME(createPercentValue(_:));
/// Converts each finite number to a point length, or returns nil on failure.
+ (nullable NSArray<CPDFGUnitValue *> *)createPointArray:(NSArray<NSNumber *> *)values NS_SWIFT_NAME(createPointArray(_:));
/// Converts finite weights to percentages. A positive sum is normalized to 100; returns nil on
/// failure.
+ (nullable NSArray<CPDFGUnitValue *> *)createPercentArray:(NSArray<NSNumber *> *)values NS_SWIFT_NAME(createPercentArray(_:));
/// Creates equal shares of 100 percent. Returns nil for an invalid count or on failure.
+ (nullable NSArray<CPDFGUnitValue *> *)createPercentArrayWithCount:(NSInteger)count NS_SWIFT_NAME(createPercentArray(_:));
/// Returns POINT or PERCENT.
- (NSInteger)getUnitType NS_SWIFT_NAME(getUnitType());
/// Returns the numeric magnitude in the current unit.
- (float)getValue NS_SWIFT_NAME(getValue());
/// Updates the magnitude without changing the unit. Returns NO for a nonfinite value.
- (BOOL)setValue:(float)value NS_SWIFT_NAME(setValue(_:));
/// Returns whether the magnitude is expressed in PDF points.
- (BOOL)isPointValue NS_SWIFT_NAME(isPointValue());
/// Returns whether the magnitude is expressed in percent.
- (BOOL)isPercentValue NS_SWIFT_NAME(isPercentValue());

+ (nullable instancetype)point:(float)value NS_SWIFT_NAME(point(_:)) CPDFG_DEPRECATED("Use createPointValue: / createPointValue(_:)");
+ (nullable instancetype)percent:(float)value NS_SWIFT_NAME(percent(_:)) CPDFG_DEPRECATED("Use createPercentValue: / createPercentValue(_:)");
+ (nullable NSArray<CPDFGUnitValue *> *)pointArray:(NSArray<NSNumber *> *)values NS_SWIFT_NAME(pointArray(_:)) CPDFG_DEPRECATED("Use createPointArray: / createPointArray(_:)");
+ (nullable NSArray<CPDFGUnitValue *> *)percentArray:(NSArray<NSNumber *> *)values NS_SWIFT_NAME(percentArray(_:)) CPDFG_DEPRECATED("Use createPercentArray: / createPercentArray(_:)");
+ (nullable NSArray<CPDFGUnitValue *> *)percentArrayWithCount:(NSInteger)count NS_SWIFT_NAME(percentArray(count:)) CPDFG_DEPRECATED("Use createPercentArrayWithCount: / createPercentArray(_:)");
@end

/// Horizontal and vertical corner radii; each axis can use points or percent.
NS_SWIFT_NAME(BorderRadius)
@interface CPDFGBorderRadius : NSObject
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;
/// Creates equal radii in points, or returns nil for a negative or nonfinite radius.
- (nullable instancetype)initWithPointRadius:(float)radius NS_SWIFT_NAME(init(_:));
/// Creates equal radii from one unit value, or returns nil on failure.
- (nullable instancetype)initWithUnitRadius:(CPDFGUnitValue *)radius NS_SWIFT_NAME(init(_:));
/**
 Creates elliptical radii, or returns nil on failure.
 @param horizontal Horizontal radius in points.
 @param vertical Vertical radius in points.
 */
- (nullable instancetype)initWithHorizontalPointRadius:(float)horizontal verticalPointRadius:(float)vertical NS_SWIFT_NAME(init(_:_:));
/**
 Creates elliptical radii with independently specified units, or returns nil on failure.
 @param horizontal Horizontal radius in points or percent.
 @param vertical Vertical radius in points or percent.
 */
- (nullable instancetype)initWithHorizontalRadius:(CPDFGUnitValue *)horizontal verticalRadius:(CPDFGUnitValue *)vertical NS_SWIFT_NAME(init(_:_:));
/// Returns the horizontal radius with its unit.
- (CPDFGUnitValue *)getHorizontalRadius NS_SWIFT_NAME(getHorizontalRadius());
/// Returns the vertical radius with its unit.
- (CPDFGUnitValue *)getVerticalRadius NS_SWIFT_NAME(getVerticalRadius());

- (nullable instancetype)initWithPoints:(float)radius NS_SWIFT_NAME(init(points:)) CPDFG_DEPRECATED("Use initWithPointRadius: / BorderRadius(_:)");
- (nullable instancetype)initWithRadius:(CPDFGUnitValue *)radius NS_SWIFT_NAME(init(radius:)) CPDFG_DEPRECATED("Use initWithUnitRadius: / BorderRadius(_:)");
- (nullable instancetype)initWithHorizontalPoints:(float)horizontal verticalPoints:(float)vertical NS_SWIFT_NAME(init(horizontalPoints:verticalPoints:)) CPDFG_DEPRECATED("Use initWithHorizontalPointRadius:verticalPointRadius: / BorderRadius(_:_:)");
- (nullable instancetype)initWithHorizontal:(CPDFGUnitValue *)horizontal vertical:(CPDFGUnitValue *)vertical NS_SWIFT_NAME(init(horizontal:vertical:)) CPDFG_DEPRECATED("Use initWithHorizontalRadius:verticalRadius: / BorderRadius(_:_:)");
@end

/// An RGBA color with byte-valued channels (0 through 255).
NS_SWIFT_NAME(Color)
@interface CPDFGColor : NSObject
- (uint8_t)getRed NS_SWIFT_NAME(getRed());
- (uint8_t)getGreen NS_SWIFT_NAME(getGreen());
- (uint8_t)getBlue NS_SWIFT_NAME(getBlue());
- (uint8_t)getAlpha NS_SWIFT_NAME(getAlpha());
/// Returns a new color with the specified opacity (0 transparent, 1 opaque), or nil on failure.
- (nullable CPDFGColor *)withOpacity:(float)opacity NS_SWIFT_NAME(withOpacity(_:));
@end

/// A device RGB color constructed from byte-range or normalized components.
NS_SWIFT_NAME(DeviceRgb)
@interface CPDFGDeviceRgb : CPDFGColor
/**
 Creates an RGB color, clamping each component to the byte range.
 @param red Red component, from 0 to 255.
 @param green Green component, from 0 to 255.
 @param blue Blue component, from 0 to 255.
 */
- (instancetype)initWithRed:(int)red green:(int)green blue:(int)blue NS_SWIFT_NAME(init(red:green:blue:));
/**
 Creates an RGB color, or returns nil for nonfinite components. Finite values are clamped.
 @param red Normalized red component (0 to 1).
 @param green Normalized green component (0 to 1).
 @param blue Normalized blue component (0 to 1).
 */
- (nullable instancetype)initWithUnitRed:(float)red green:(float)green blue:(float)blue NS_SWIFT_NAME(init(unitRed:green:blue:));
@end

/// Named colors for text, fills, borders and line drawers.
/// Swift: `ColorConstants.BLACK` (iText 9.8 static field). `ColorConstants.BLACK()` is a deprecated alias.
NS_SWIFT_NAME(ColorConstants)
@interface CPDFGColorConstants : NSObject
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;
@property (class, readonly) CPDFGColor *BLACK NS_SWIFT_NAME(BLACK);
@property (class, readonly) CPDFGColor *BLUE NS_SWIFT_NAME(BLUE);
@property (class, readonly) CPDFGColor *CYAN NS_SWIFT_NAME(CYAN);
@property (class, readonly) CPDFGColor *DARK_GRAY NS_SWIFT_NAME(DARK_GRAY);
@property (class, readonly) CPDFGColor *GRAY NS_SWIFT_NAME(GRAY);
@property (class, readonly) CPDFGColor *GREEN NS_SWIFT_NAME(GREEN);
@property (class, readonly) CPDFGColor *LIGHT_GRAY NS_SWIFT_NAME(LIGHT_GRAY);
@property (class, readonly) CPDFGColor *MAGENTA NS_SWIFT_NAME(MAGENTA);
@property (class, readonly) CPDFGColor *ORANGE NS_SWIFT_NAME(ORANGE);
@property (class, readonly) CPDFGColor *PINK NS_SWIFT_NAME(PINK);
@property (class, readonly) CPDFGColor *RED NS_SWIFT_NAME(RED);
@property (class, readonly) CPDFGColor *WHITE NS_SWIFT_NAME(WHITE);
@property (class, readonly) CPDFGColor *YELLOW NS_SWIFT_NAME(YELLOW);

+ (CPDFGColor *)legacyBLACK NS_SWIFT_NAME(BLACK()) CPDFG_DEPRECATED("Use the BLACK class property");
+ (CPDFGColor *)legacyBLUE NS_SWIFT_NAME(BLUE()) CPDFG_DEPRECATED("Use the BLUE class property");
+ (CPDFGColor *)legacyCYAN NS_SWIFT_NAME(CYAN()) CPDFG_DEPRECATED("Use the CYAN class property");
+ (CPDFGColor *)legacyDARK_GRAY NS_SWIFT_NAME(DARK_GRAY()) CPDFG_DEPRECATED("Use the DARK_GRAY class property");
+ (CPDFGColor *)legacyGRAY NS_SWIFT_NAME(GRAY()) CPDFG_DEPRECATED("Use the GRAY class property");
+ (CPDFGColor *)legacyGREEN NS_SWIFT_NAME(GREEN()) CPDFG_DEPRECATED("Use the GREEN class property");
+ (CPDFGColor *)legacyLIGHT_GRAY NS_SWIFT_NAME(LIGHT_GRAY()) CPDFG_DEPRECATED("Use the LIGHT_GRAY class property");
+ (CPDFGColor *)legacyMAGENTA NS_SWIFT_NAME(MAGENTA()) CPDFG_DEPRECATED("Use the MAGENTA class property");
+ (CPDFGColor *)legacyORANGE NS_SWIFT_NAME(ORANGE()) CPDFG_DEPRECATED("Use the ORANGE class property");
+ (CPDFGColor *)legacyPINK NS_SWIFT_NAME(PINK()) CPDFG_DEPRECATED("Use the PINK class property");
+ (CPDFGColor *)legacyRED NS_SWIFT_NAME(RED()) CPDFG_DEPRECATED("Use the RED class property");
+ (CPDFGColor *)legacyWHITE NS_SWIFT_NAME(WHITE()) CPDFG_DEPRECATED("Use the WHITE class property");
+ (CPDFGColor *)legacyYELLOW NS_SWIFT_NAME(YELLOW()) CPDFG_DEPRECATED("Use the YELLOW class property");
@end

/// A page width and height in PDF points. Class properties provide standard paper sizes.
/// Swift: `PageSize.A4` (iText 9.8 static field). `PageSize.A4()` is a deprecated alias.
NS_SWIFT_NAME(PageSize)
@interface CPDFGPageSize : NSObject
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;
/**
 Creates a page size, or returns nil for nonpositive or nonfinite dimensions.
 @param width Page width in points.
 @param height Page height in points.
 */
- (nullable instancetype)initWithPageWidth:(float)width pageHeight:(float)height NS_SWIFT_NAME(init(_:_:));
- (nullable instancetype)initWithWidth:(float)width height:(float)height NS_SWIFT_NAME(init(width:height:)) CPDFG_DEPRECATED("Use initWithPageWidth:pageHeight: / PageSize(_:_:)");
/// Returns the width in PDF points.
- (float)getWidth NS_SWIFT_NAME(getWidth());
/// Returns the height in PDF points.
- (float)getHeight NS_SWIFT_NAME(getHeight());
/// Returns a new page size with width and height exchanged.
- (CPDFGPageSize *)rotate NS_SWIFT_NAME(rotate());
@property (class, readonly) CPDFGPageSize *A0 NS_SWIFT_NAME(A0);
@property (class, readonly) CPDFGPageSize *A1 NS_SWIFT_NAME(A1);
@property (class, readonly) CPDFGPageSize *A2 NS_SWIFT_NAME(A2);
@property (class, readonly) CPDFGPageSize *A3 NS_SWIFT_NAME(A3);
@property (class, readonly) CPDFGPageSize *A4 NS_SWIFT_NAME(A4);
@property (class, readonly) CPDFGPageSize *A5 NS_SWIFT_NAME(A5);
@property (class, readonly) CPDFGPageSize *A6 NS_SWIFT_NAME(A6);
@property (class, readonly) CPDFGPageSize *A7 NS_SWIFT_NAME(A7);
@property (class, readonly) CPDFGPageSize *A8 NS_SWIFT_NAME(A8);
@property (class, readonly) CPDFGPageSize *A9 NS_SWIFT_NAME(A9);
@property (class, readonly) CPDFGPageSize *A10 NS_SWIFT_NAME(A10);
@property (class, readonly) CPDFGPageSize *B0 NS_SWIFT_NAME(B0);
@property (class, readonly) CPDFGPageSize *B1 NS_SWIFT_NAME(B1);
@property (class, readonly) CPDFGPageSize *B2 NS_SWIFT_NAME(B2);
@property (class, readonly) CPDFGPageSize *B3 NS_SWIFT_NAME(B3);
@property (class, readonly) CPDFGPageSize *B4 NS_SWIFT_NAME(B4);
@property (class, readonly) CPDFGPageSize *B5 NS_SWIFT_NAME(B5);
@property (class, readonly) CPDFGPageSize *B6 NS_SWIFT_NAME(B6);
@property (class, readonly) CPDFGPageSize *B7 NS_SWIFT_NAME(B7);
@property (class, readonly) CPDFGPageSize *B8 NS_SWIFT_NAME(B8);
@property (class, readonly) CPDFGPageSize *B9 NS_SWIFT_NAME(B9);
@property (class, readonly) CPDFGPageSize *B10 NS_SWIFT_NAME(B10);
@property (class, readonly) CPDFGPageSize *LETTER NS_SWIFT_NAME(LETTER);
@property (class, readonly) CPDFGPageSize *LEGAL NS_SWIFT_NAME(LEGAL);
@property (class, readonly) CPDFGPageSize *TABLOID NS_SWIFT_NAME(TABLOID);
@property (class, readonly) CPDFGPageSize *LEDGER NS_SWIFT_NAME(LEDGER);
@property (class, readonly) CPDFGPageSize *EXECUTIVE NS_SWIFT_NAME(EXECUTIVE);

+ (CPDFGPageSize *)legacyA0 NS_SWIFT_NAME(A0()) CPDFG_DEPRECATED("Use the A0 class property");
+ (CPDFGPageSize *)legacyA1 NS_SWIFT_NAME(A1()) CPDFG_DEPRECATED("Use the A1 class property");
+ (CPDFGPageSize *)legacyA2 NS_SWIFT_NAME(A2()) CPDFG_DEPRECATED("Use the A2 class property");
+ (CPDFGPageSize *)legacyA3 NS_SWIFT_NAME(A3()) CPDFG_DEPRECATED("Use the A3 class property");
+ (CPDFGPageSize *)legacyA4 NS_SWIFT_NAME(A4()) CPDFG_DEPRECATED("Use the A4 class property");
+ (CPDFGPageSize *)legacyA5 NS_SWIFT_NAME(A5()) CPDFG_DEPRECATED("Use the A5 class property");
+ (CPDFGPageSize *)legacyA6 NS_SWIFT_NAME(A6()) CPDFG_DEPRECATED("Use the A6 class property");
+ (CPDFGPageSize *)legacyA7 NS_SWIFT_NAME(A7()) CPDFG_DEPRECATED("Use the A7 class property");
+ (CPDFGPageSize *)legacyA8 NS_SWIFT_NAME(A8()) CPDFG_DEPRECATED("Use the A8 class property");
+ (CPDFGPageSize *)legacyA9 NS_SWIFT_NAME(A9()) CPDFG_DEPRECATED("Use the A9 class property");
+ (CPDFGPageSize *)legacyA10 NS_SWIFT_NAME(A10()) CPDFG_DEPRECATED("Use the A10 class property");
+ (CPDFGPageSize *)legacyB0 NS_SWIFT_NAME(B0()) CPDFG_DEPRECATED("Use the B0 class property");
+ (CPDFGPageSize *)legacyB1 NS_SWIFT_NAME(B1()) CPDFG_DEPRECATED("Use the B1 class property");
+ (CPDFGPageSize *)legacyB2 NS_SWIFT_NAME(B2()) CPDFG_DEPRECATED("Use the B2 class property");
+ (CPDFGPageSize *)legacyB3 NS_SWIFT_NAME(B3()) CPDFG_DEPRECATED("Use the B3 class property");
+ (CPDFGPageSize *)legacyB4 NS_SWIFT_NAME(B4()) CPDFG_DEPRECATED("Use the B4 class property");
+ (CPDFGPageSize *)legacyB5 NS_SWIFT_NAME(B5()) CPDFG_DEPRECATED("Use the B5 class property");
+ (CPDFGPageSize *)legacyB6 NS_SWIFT_NAME(B6()) CPDFG_DEPRECATED("Use the B6 class property");
+ (CPDFGPageSize *)legacyB7 NS_SWIFT_NAME(B7()) CPDFG_DEPRECATED("Use the B7 class property");
+ (CPDFGPageSize *)legacyB8 NS_SWIFT_NAME(B8()) CPDFG_DEPRECATED("Use the B8 class property");
+ (CPDFGPageSize *)legacyB9 NS_SWIFT_NAME(B9()) CPDFG_DEPRECATED("Use the B9 class property");
+ (CPDFGPageSize *)legacyB10 NS_SWIFT_NAME(B10()) CPDFG_DEPRECATED("Use the B10 class property");
+ (CPDFGPageSize *)legacyLETTER NS_SWIFT_NAME(LETTER()) CPDFG_DEPRECATED("Use the LETTER class property");
+ (CPDFGPageSize *)legacyLEGAL NS_SWIFT_NAME(LEGAL()) CPDFG_DEPRECATED("Use the LEGAL class property");
+ (CPDFGPageSize *)legacyTABLOID NS_SWIFT_NAME(TABLOID()) CPDFG_DEPRECATED("Use the TABLOID class property");
+ (CPDFGPageSize *)legacyLEDGER NS_SWIFT_NAME(LEDGER()) CPDFG_DEPRECATED("Use the LEDGER class property");
+ (CPDFGPageSize *)legacyEXECUTIVE NS_SWIFT_NAME(EXECUTIVE()) CPDFG_DEPRECATED("Use the EXECUTIVE class property");
@end

/// A border value for an element edge; distinct from a line drawer.
NS_SWIFT_NAME(Border)
@interface CPDFGBorder : NSObject
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;
/// A border value that draws no border. Swift: `Border.NO_BORDER`.
@property (class, readonly) CPDFGBorder *NO_BORDER NS_SWIFT_NAME(NO_BORDER);
+ (CPDFGBorder *)legacyNO_BORDER NS_SWIFT_NAME(NO_BORDER()) CPDFG_DEPRECATED("Use the NO_BORDER class property");
/// Returns the width in PDF points.
- (float)getWidth NS_SWIFT_NAME(getWidth());
/// Returns the stroke color.
- (CPDFGColor *)getColor NS_SWIFT_NAME(getColor());
@end

/// A border that draws a solid stroke.
NS_SWIFT_NAME(SolidBorder)
@interface CPDFGSolidBorder : CPDFGBorder
/// Creates a solid border with the specified width in points, or returns nil on failure.
- (nullable instancetype)initWithWidth:(float)width NS_SWIFT_NAME(init(width:));
/**
 Creates a colored solid border, or returns nil on failure.
 @param color Border stroke color.
 @param width Border width in points.
 */
- (nullable instancetype)initWithColor:(CPDFGColor *)color width:(float)width NS_SWIFT_NAME(init(color:width:));
/**
 Creates a colored solid border, or returns nil on failure.
 @param color Border stroke color.
 @param width Border width in points.
 @param opacity Border opacity (0 transparent, 1 opaque).
 */
- (nullable instancetype)initWithColor:(CPDFGColor *)color width:(float)width opacity:(float)opacity NS_SWIFT_NAME(init(color:width:opacity:));
@end

/// A border that draws a dashed stroke.
NS_SWIFT_NAME(DashedBorder)
@interface CPDFGDashedBorder : CPDFGBorder
/// Creates a dashed border with the specified width in points, or returns nil on failure.
- (nullable instancetype)initWithWidth:(float)width NS_SWIFT_NAME(init(width:));
/**
 Creates a colored dashed border, or returns nil on failure.
 @param color Border stroke color.
 @param width Border width in points.
 */
- (nullable instancetype)initWithColor:(CPDFGColor *)color width:(float)width NS_SWIFT_NAME(init(color:width:));
/**
 Creates a colored dashed border, or returns nil on failure.
 @param color Border stroke color.
 @param width Border width in points.
 @param opacity Border opacity (0 transparent, 1 opaque).
 */
- (nullable instancetype)initWithColor:(CPDFGColor *)color width:(float)width opacity:(float)opacity NS_SWIFT_NAME(init(color:width:opacity:));
@end

/// A border that draws a dotted stroke.
NS_SWIFT_NAME(DottedBorder)
@interface CPDFGDottedBorder : CPDFGBorder
/// Creates a dotted border with the specified width in points, or returns nil on failure.
- (nullable instancetype)initWithWidth:(float)width NS_SWIFT_NAME(init(width:));
/**
 Creates a colored dotted border, or returns nil on failure.
 @param color Border stroke color.
 @param width Border width in points.
 */
- (nullable instancetype)initWithColor:(CPDFGColor *)color width:(float)width NS_SWIFT_NAME(init(color:width:));
/**
 Creates a colored dotted border, or returns nil on failure.
 @param color Border stroke color.
 @param width Border width in points.
 @param opacity Border opacity (0 transparent, 1 opaque).
 */
- (nullable instancetype)initWithColor:(CPDFGColor *)color width:(float)width opacity:(float)opacity NS_SWIFT_NAME(init(color:width:opacity:));
@end

/// A border that draws a double stroke.
NS_SWIFT_NAME(DoubleBorder)
@interface CPDFGDoubleBorder : CPDFGBorder
/// Creates a double border with the specified width in points, or returns nil on failure.
- (nullable instancetype)initWithWidth:(float)width NS_SWIFT_NAME(init(width:));
/**
 Creates a colored double border, or returns nil on failure.
 @param color Border stroke color.
 @param width Border width in points.
 */
- (nullable instancetype)initWithColor:(CPDFGColor *)color width:(float)width NS_SWIFT_NAME(init(color:width:));
/**
 Creates a colored double border, or returns nil on failure.
 @param color Border stroke color.
 @param width Border width in points.
 @param opacity Border opacity (0 transparent, 1 opaque).
 */
- (nullable instancetype)initWithColor:(CPDFGColor *)color width:(float)width opacity:(float)opacity NS_SWIFT_NAME(init(color:width:opacity:));
@end

/// A border that draws round dots (iText RoundDotsBorder).
NS_SWIFT_NAME(RoundDotsBorder)
@interface CPDFGRoundDotsBorder : CPDFGBorder
/// Creates a black round-dots border with the specified width in points, or returns nil on failure.
- (nullable instancetype)initWithWidth:(float)width NS_SWIFT_NAME(init(_:));
/**
 Creates a colored round-dots border, or returns nil on failure.
 @param color Border stroke color.
 @param width Border width in points.
 */
- (nullable instancetype)initWithColor:(CPDFGColor *)color width:(float)width NS_SWIFT_NAME(init(_:_:));
/**
 Creates a colored round-dots border, or returns nil on failure.
 @param color Border stroke color.
 @param width Border width in points.
 @param opacity Border opacity (0 transparent, 1 opaque).
 */
- (nullable instancetype)initWithColor:(CPDFGColor *)color width:(float)width opacity:(float)opacity NS_SWIFT_NAME(init(_:_:_:));
@end

/// Stroke settings for line separators and tab leaders, not for box borders.
/// Swift name follows iText's ILineDrawer interface; `LineDrawer` remains a deprecated typealias.
NS_SWIFT_NAME(ILineDrawer)
@interface CPDFGLineDrawer : NSObject
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;
/// Returns the stroke width in points.
- (float)getLineWidth NS_SWIFT_NAME(getLineWidth());
/// Sets the stroke width in points. Returns the receiver on success or nil on failure.
- (nullable instancetype)setLineWidth:(float)width NS_SWIFT_NAME(setLineWidth(_:));
/// Returns the stroke color.
- (CPDFGColor *)getColor NS_SWIFT_NAME(getColor());
/// Sets the stroke color and returns the receiver.
- (instancetype)setColor:(CPDFGColor *)color NS_SWIFT_NAME(setColor(_:));
@end

/// A line drawer that produces a solid stroke.
NS_SWIFT_NAME(SolidLine)
@interface CPDFGSolidLine : CPDFGLineDrawer
/// Creates a line drawer with the default stroke width.
- (instancetype)init;
/// Creates a solid line with the specified width in points, or returns nil on failure.
- (nullable instancetype)initWithWidth:(float)width NS_SWIFT_NAME(init(width:));
@end

/// A line drawer that produces a dashed stroke.
NS_SWIFT_NAME(DashedLine)
@interface CPDFGDashedLine : CPDFGLineDrawer
/// Creates a line drawer with the default stroke width.
- (instancetype)init;
/// Creates a dashed line with the specified width in points, or returns nil on failure.
- (nullable instancetype)initWithWidth:(float)width NS_SWIFT_NAME(init(width:));
@end

/// A line drawer that produces a dotted stroke.
NS_SWIFT_NAME(DottedLine)
@interface CPDFGDottedLine : CPDFGLineDrawer
/// Creates a line drawer with the default stroke width.
- (instancetype)init;
/// Creates a dotted line with the specified width in points, or returns nil on failure.
- (nullable instancetype)initWithWidth:(float)width NS_SWIFT_NAME(init(width:));
/**
 Creates a dotted line drawer, or returns nil on failure.
 @param width Stroke width in points.
 @param gap Spacing between dots in points.
 */
- (nullable instancetype)initWithWidth:(float)width gap:(float)gap NS_SWIFT_NAME(init(width:gap:));
@end

/// Deprecated Swift alias for the pre-9.8 name of ILineDrawer.
typedef CPDFGLineDrawer *CPDFGLegacyLineDrawer NS_SWIFT_NAME(LineDrawer) CPDFG_DEPRECATED("Use CPDFGLineDrawer / ILineDrawer");

NS_ASSUME_NONNULL_END
