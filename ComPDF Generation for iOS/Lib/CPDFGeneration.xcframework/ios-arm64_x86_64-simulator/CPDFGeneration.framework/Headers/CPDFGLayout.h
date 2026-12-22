//  Copyright © 2014-2026 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.

#import <Foundation/Foundation.h>
#import <CPDFGeneration/CPDFGLayoutValues.h>

NS_ASSUME_NONNULL_BEGIN
@class CPDFGImage, CPDFGAreaBreak, CPDFGTabStop, CPDFGText;
FOUNDATION_EXPORT NSErrorDomain const CPDFGErrorDomain;
typedef NS_ERROR_ENUM(CPDFGErrorDomain, CPDFGErrorCode) {
    CPDFGErrorLicense = 1, CPDFGErrorLayout, CPDFGErrorOutput, CPDFGErrorResource,
    CPDFGErrorInvalidArgument, CPDFGErrorInvalidHandle,
    /// The generated PDF exceeds the 64 MiB output limit of memory and file writers (file output is also
    /// copied through memory). Checked when the document is closed, after layout has finished. Document
    /// writers (writerForDocument) are not subject to it.
    CPDFGErrorOutputLimit,
};

/// A handle to a native node in a layout tree.
/// On successful insertion, the native parent owns the child. A retained child
/// wrapper does not keep the tree alive. Duplicate insertion, self-insertion
/// and ancestor cycles are rejected before ownership transfers.
NS_SWIFT_NAME(IElement)
@protocol CPDFGIElement <NSObject>
/// Returns whether the native node is still alive.
- (BOOL)isValid NS_SWIFT_NAME(isValid());
/// Returns whether the node has been adopted by a native parent or document.
- (BOOL)isAdded NS_SWIFT_NAME(isAdded());
@end
/// An element accepted by block containers.
NS_SWIFT_NAME(IBlockElement)
@protocol CPDFGIBlockElement <CPDFGIElement>
@end
/// An inline element accepted by paragraphs.
NS_SWIFT_NAME(ILeafElement)
@protocol CPDFGILeafElement <CPDFGIElement>
@end

/// Base for element and style properties. Confine each document, element tree
/// and its shared styles to one thread.
/// Chainable operations return the receiver even on failure. Check lastError
/// immediately after each fallible operation; a later successful native call,
/// including a getter, clears it. A nil initializer leaves no error to query.
/// Own-property getters do not report inherited values or layout defaults.
NS_SWIFT_NAME(ElementPropertyContainer)
@interface CPDFGElementPropertyContainer : NSObject
- (null_unspecified instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;
/// Returns the current CPDFGErrorDomain error, or nil. Reading it does not clear it.
- (nullable NSError *)lastError NS_SWIFT_NAME(lastError());
/// Sets the font size in PDF points.
- (instancetype)setFontSize:(float)value;
/// Sets opacity as a fraction from 0 (transparent) to 1 (opaque).
- (instancetype)setOpacity:(float)value;
/// Sets additional character spacing in points.
- (instancetype)setCharacterSpacing:(float)value;
/// Sets additional word spacing in points.
- (instancetype)setWordSpacing:(float)value;
/// Sets text stroke width in points.
- (instancetype)setStrokeWidth:(float)value;
/// Sets the text fill color.
- (instancetype)setFontColor:(CPDFGColor *)value;
/// Sets the text stroke color.
- (instancetype)setStrokeColor:(CPDFGColor *)value;
/// Sets the layout background color.
- (instancetype)setBackgroundColor:(CPDFGColor *)value;
/// Sets the border on all four sides.
- (instancetype)setBorder:(CPDFGBorder *)value;
/// Sets the border on the top edge.
- (instancetype)setBorderTop:(CPDFGBorder *)value;
/// Sets the border on the bottom edge.
- (instancetype)setBorderBottom:(CPDFGBorder *)value;
/// Sets the border on the left edge.
- (instancetype)setBorderLeft:(CPDFGBorder *)value;
/// Sets the border on the right edge.
- (instancetype)setBorderRight:(CPDFGBorder *)value;
/// Sets the corner radius.
- (instancetype)setBorderRadius:(CPDFGBorderRadius *)value;
/// Sets alignment of text within its lines.
- (instancetype)setTextAlignment:(CPDFGTextAlignment)value;
/// Sets alignment of the element in the available width.
- (instancetype)setHorizontalAlignment:(CPDFGHorizontalAlignment)value;
/// Enables simulated bold text.
- (instancetype)simulateBold;
/// Enables simulated italic text.
- (instancetype)simulateItalic;
/// Adds underlining to text.
- (instancetype)setUnderline;
/// Adds strikethrough to text.
- (instancetype)setLineThrough;
/// Sets the preferred font family name, or several separated by commas in order of preference.
- (instancetype)setFontFamily:(NSString *)family;
/// iText setFontFamily(String...): font family names in order of preference. Names must not contain commas.
- (instancetype)setFontFamilies:(NSArray<NSString *> *)families NS_SWIFT_NAME(setFontFamily(_:));
/// Sets the text fill color with a separate opacity (0 transparent, 1 opaque).
- (instancetype)setFontColor:(CPDFGColor *)value opacity:(float)opacity NS_SWIFT_NAME(setFontColor(_:_:));
/// Sets the layout background color with a separate opacity (0 transparent, 1 opaque).
- (instancetype)setBackgroundColor:(CPDFGColor *)value opacity:(float)opacity NS_SWIFT_NAME(setBackgroundColor(_:_:));
/// Sets the text stroke color with an opacity applied through CPDFGColor withOpacity:. iText has only
/// setStrokeColor(Color); this is a convenience for `setStrokeColor(color.withOpacity(opacity))`.
- (instancetype)setStrokeColor:(CPDFGColor *)value opacity:(float)opacity NS_SWIFT_NAME(setStrokeColor(_:_:));
/**
 Adds underlining with an explicit stroke.
 @param thickness Line thickness in points.
 @param yPosition Offset from the baseline in points; negative values are below it.
 */
- (instancetype)setUnderlineWithThickness:(float)thickness yPosition:(float)yPosition NS_SWIFT_NAME(setUnderline(_:_:));
/// Sets the top-left corner radius.
- (instancetype)setBorderTopLeftRadius:(CPDFGBorderRadius *)value;
/// Sets the top-right corner radius.
- (instancetype)setBorderTopRightRadius:(CPDFGBorderRadius *)value;
/// Sets the bottom-right corner radius.
- (instancetype)setBorderBottomRightRadius:(CPDFGBorderRadius *)value;
/// Sets the bottom-left corner radius.
- (instancetype)setBorderBottomLeftRadius:(CPDFGBorderRadius *)value;
/// Sets the base text direction (iText BASE_DIRECTION). NO_BIDI is rejected.
- (instancetype)setBaseDirection:(CPDFGBaseDirection)value;
/// Sets the text rendering mode (iText TEXT_RENDERING_MODE).
- (instancetype)setTextRenderingMode:(CPDFGTextRenderingMode)value;
/**
 Positions the element at fixed page coordinates, outside the flow, on the page where it occurs.
 @param left Left coordinate in points, from the page's bottom-left corner.
 @param bottom Bottom coordinate in points.
 @param width Layout width in points.
 */
- (instancetype)setFixedPosition:(float)left bottom:(float)bottom width:(float)width NS_SWIFT_NAME(setFixedPosition(_:_:_:));
/// Like setFixedPosition:bottom:width:, with the width in points or percent.
- (instancetype)setFixedPosition:(float)left bottom:(float)bottom unitWidth:(CPDFGUnitValue *)width NS_SWIFT_NAME(setFixedPosition(_:_:_:));
/**
 Positions the element at fixed coordinates on a specific page.
 @param pageNumber One-based page number.
 @param left Left coordinate in points.
 @param bottom Bottom coordinate in points.
 @param width Layout width in points.
 */
- (instancetype)setFixedPositionOnPage:(NSInteger)pageNumber left:(float)left bottom:(float)bottom width:(float)width NS_SWIFT_NAME(setFixedPosition(_:_:_:_:));
/**
 Offsets the element relative to its normal layout position.
 @param left Left-side offset in points.
 @param top Top-side offset in points.
 @param right Right-side offset in points.
 @param bottom Bottom-side offset in points.
 */
- (instancetype)setRelativePosition:(float)left top:(float)top right:(float)right bottom:(float)bottom NS_SWIFT_NAME(setRelativePosition(_:_:_:_:));
- (instancetype)setFixedPositionLeft:(float)left bottom:(float)bottom width:(float)width CPDFG_DEPRECATED("Use setFixedPosition:bottom:width: / setFixedPosition(_:_:_:)");
- (instancetype)setRelativePositionLeft:(float)left top:(float)top right:(float)right bottom:(float)bottom CPDFG_DEPRECATED("Use setRelativePosition:top:right:bottom: / setRelativePosition(_:_:_:_:)");
/// Sets an own property from the supported iText Property subset. See CPDFGProperty for value types.
/// An unsupported key or a value of the wrong type sets CPDFGErrorInvalidArgument.
- (instancetype)setProperty:(CPDFGProperty)property value:(id)value NS_SWIFT_NAME(setProperty(_:_:));
/// Returns an own property as NSNumber or NSString, or nil if absent, unsupported or on error.
- (nullable id)getOwnProperty:(CPDFGProperty)property NS_SWIFT_NAME(getOwnProperty(_:));
/// Returns whether the property is set on this object itself.
- (BOOL)hasOwnProperty:(CPDFGProperty)property NS_SWIFT_NAME(hasOwnProperty(_:));
/// Removes an own property; inherited and default values are unaffected.
- (void)deleteOwnProperty:(CPDFGProperty)property NS_SWIFT_NAME(deleteOwnProperty(_:));
/// Returns the explicitly set font size in points, or nil if absent or on error.
- (nullable NSNumber *)ownFontSize NS_SWIFT_NAME(ownFontSize());
/// Returns the explicit point width, or nil if absent or on error.
- (nullable NSNumber *)ownWidthPoints NS_SWIFT_NAME(ownWidthPoints());
/// Returns the explicit percentage width, or nil if absent or on error.
- (nullable NSNumber *)ownWidthPercent NS_SWIFT_NAME(ownWidthPercent());
/// Returns the explicit opacity, or nil if absent or on error.
- (nullable NSNumber *)ownOpacity NS_SWIFT_NAME(ownOpacity());
/// Returns the explicit Boolean keep-together setting, or nil if absent or on error.
- (nullable NSNumber *)ownKeepTogether NS_SWIFT_NAME(ownKeepTogether());
/// Removes the explicit font size without removing inherited style values.
- (BOOL)removeOwnFontSize NS_SWIFT_NAME(removeOwnFontSize());
@end

/// Box operations supported by styles, block elements and images.
/// Point lengths are PDF points (1/72 inch); ratio values are unitless.
NS_SWIFT_NAME(LayoutBoxProperties)
@protocol CPDFGLayoutBoxProperties <NSObject>
/// Sets the width in PDF points.
- (instancetype)setWidth:(float)value NS_SWIFT_NAME(setWidth(_:));
/// Sets the height in PDF points.
- (instancetype)setHeight:(float)value NS_SWIFT_NAME(setHeight(_:));
/// Sets the minimum width in PDF points.
- (instancetype)setMinWidth:(float)value NS_SWIFT_NAME(setMinWidth(_:));
/// Sets the maximum width in PDF points.
- (instancetype)setMaxWidth:(float)value NS_SWIFT_NAME(setMaxWidth(_:));
/// Sets the minimum height in PDF points.
- (instancetype)setMinHeight:(float)value NS_SWIFT_NAME(setMinHeight(_:));
/// Sets the maximum height in PDF points.
- (instancetype)setMaxHeight:(float)value NS_SWIFT_NAME(setMaxHeight(_:));
/// Sets all four margins in points.
- (instancetype)setMargin:(float)value;
/// Sets all four paddings in points.
- (instancetype)setPadding:(float)value;
/// Sets the top margin in points.
- (instancetype)setMarginTop:(float)value;
/// Sets the right margin in points.
- (instancetype)setMarginRight:(float)value;
/// Sets the bottom margin in points.
- (instancetype)setMarginBottom:(float)value;
/// Sets the left margin in points.
- (instancetype)setMarginLeft:(float)value;
/// Sets the top padding in points.
- (instancetype)setPaddingTop:(float)value;
/// Sets the right padding in points.
- (instancetype)setPaddingRight:(float)value;
/// Sets the bottom padding in points.
- (instancetype)setPaddingBottom:(float)value;
/// Sets the left padding in points.
- (instancetype)setPaddingLeft:(float)value;
/// Sets the ratio used to distribute extra space between words and characters.
- (instancetype)setSpacingRatio:(float)value;
/// Sets the layout rotation angle in radians, counterclockwise (as iText).
- (instancetype)setRotationAngle:(float)value;
/// Sets the width in points or percent, as specified by the unit value.
- (instancetype)setWidthValue:(CPDFGUnitValue *)value NS_SWIFT_NAME(setWidth(_:));
/// Sets the height in points or percent, as specified by the unit value.
- (instancetype)setHeightValue:(CPDFGUnitValue *)value NS_SWIFT_NAME(setHeight(_:));
/// Sets the minimum width in points or percent, as specified by the unit value.
- (instancetype)setMinWidthValue:(CPDFGUnitValue *)value NS_SWIFT_NAME(setMinWidth(_:));
/// Sets the maximum width in points or percent, as specified by the unit value.
- (instancetype)setMaxWidthValue:(CPDFGUnitValue *)value NS_SWIFT_NAME(setMaxWidth(_:));
/// Sets the minimum height in points or percent, as specified by the unit value.
- (instancetype)setMinHeightValue:(CPDFGUnitValue *)value NS_SWIFT_NAME(setMinHeight(_:));
/// Sets the maximum height in points or percent, as specified by the unit value.
- (instancetype)setMaxHeightValue:(CPDFGUnitValue *)value NS_SWIFT_NAME(setMaxHeight(_:));
/// Requests that the element stay in one layout area when possible.
- (instancetype)setKeepTogether:(BOOL)value;
/// Requests that the element stay with the next element when possible.
- (instancetype)setKeepWithNext:(BOOL)value;
/// Sets vertical alignment within the layout box.
- (instancetype)setVerticalAlignment:(CPDFGVerticalAlignment)value;
/**
 Sets each margin independently.
 @param top Top margin in points.
 @param right Right margin in points.
 @param bottom Bottom margin in points.
 @param left Left margin in points.
 */
- (instancetype)setMargins:(float)top right:(float)right bottom:(float)bottom left:(float)left NS_SWIFT_NAME(setMargins(_:_:_:_:));
/**
 Sets each padding independently.
 @param top Top padding in points.
 @param right Right padding in points.
 @param bottom Bottom padding in points.
 @param left Left padding in points.
 */
- (instancetype)setPaddings:(float)top right:(float)right bottom:(float)bottom left:(float)left NS_SWIFT_NAME(setPaddings(_:_:_:_:));
/// Returns the effective top margin in points. iText returns a UnitValue; this returns points.
- (float)getMarginTop NS_SWIFT_NAME(getMarginTop());
/// Returns the effective right margin in points. iText returns a UnitValue; this returns points.
- (float)getMarginRight NS_SWIFT_NAME(getMarginRight());
/// Returns the effective bottom margin in points. iText returns a UnitValue; this returns points.
- (float)getMarginBottom NS_SWIFT_NAME(getMarginBottom());
/// Returns the effective left margin in points. iText returns a UnitValue; this returns points.
- (float)getMarginLeft NS_SWIFT_NAME(getMarginLeft());
/// Returns the effective top padding in points. iText returns a UnitValue; this returns points.
- (float)getPaddingTop NS_SWIFT_NAME(getPaddingTop());
/// Returns the effective right padding in points. iText returns a UnitValue; this returns points.
- (float)getPaddingRight NS_SWIFT_NAME(getPaddingRight());
/// Returns the effective bottom padding in points. iText returns a UnitValue; this returns points.
- (float)getPaddingBottom NS_SWIFT_NAME(getPaddingBottom());
/// Returns the effective left padding in points. iText returns a UnitValue; this returns points.
- (float)getPaddingLeft NS_SWIFT_NAME(getPaddingLeft());
/// Returns the own keep-together setting, or NO if unset or on error.
- (BOOL)isKeepTogether NS_SWIFT_NAME(isKeepTogether());
/// Returns the own keep-with-next setting, or NO if unset or on error.
- (BOOL)isKeepWithNext NS_SWIFT_NAME(isKeepWithNext());

- (instancetype)setMarginsTop:(float)top right:(float)right bottom:(float)bottom left:(float)left CPDFG_DEPRECATED("Use setMargins:right:bottom:left: / setMargins(_:_:_:_:)");
- (instancetype)setPaddingsTop:(float)top right:(float)right bottom:(float)bottom left:(float)left CPDFG_DEPRECATED("Use setPaddings:right:bottom:left: / setPaddings(_:_:_:_:)");
- (float)paddingTop NS_SWIFT_NAME(paddingTop()) CPDFG_DEPRECATED("Use getPaddingTop");
- (float)marginTop NS_SWIFT_NAME(marginTop()) CPDFG_DEPRECATED("Use getMarginTop");
- (float)paddingRight NS_SWIFT_NAME(paddingRight()) CPDFG_DEPRECATED("Use getPaddingRight");
- (float)marginRight NS_SWIFT_NAME(marginRight()) CPDFG_DEPRECATED("Use getMarginRight");
- (float)paddingBottom NS_SWIFT_NAME(paddingBottom()) CPDFG_DEPRECATED("Use getPaddingBottom");
- (float)marginBottom NS_SWIFT_NAME(marginBottom()) CPDFG_DEPRECATED("Use getMarginBottom");
- (float)paddingLeft NS_SWIFT_NAME(paddingLeft()) CPDFG_DEPRECATED("Use getPaddingLeft");
- (float)marginLeft NS_SWIFT_NAME(marginLeft()) CPDFG_DEPRECATED("Use getMarginLeft");
@end

/// iText RootElement: the base of Document. It carries the full ElementPropertyContainer setter set;
/// values set on the root are inherited by content. It cannot be constructed directly.
NS_SWIFT_NAME(RootElement)
@interface CPDFGRootElement : CPDFGElementPropertyContainer
@end

/// A reusable, mutable style, not a tree node. Single-edge padding or border operations can
/// reset other edges.
NS_SWIFT_NAME(Style)
@interface CPDFGStyle : CPDFGElementPropertyContainer <CPDFGLayoutBoxProperties>
/// Creates a style, or returns nil on failure.
- (nullable instancetype)init;
@end
@class CPDFGImportedElement;
typedef NS_ENUM(NSInteger, CPDFGHTMLAttribute) {
    CPDFGHTMLAttributeID, CPDFGHTMLAttributeClass, CPDFGHTMLAttributeTitle, CPDFGHTMLAttributeLang,
    CPDFGHTMLAttributeAlt, CPDFGHTMLAttributeHref, CPDFGHTMLAttributeName,
} NS_SWIFT_NAME(HTMLAttribute);

/// The native semantic type, independent of the Objective-C wrapper class.
typedef NS_ENUM(NSInteger, CPDFGLayoutElementType) {
    CPDFGLayoutElementTypeDocument, CPDFGLayoutElementTypeHTMLDocument, CPDFGLayoutElementTypeDiv,
    CPDFGLayoutElementTypeParagraph, CPDFGLayoutElementTypeBlock, CPDFGLayoutElementTypeInline,
    CPDFGLayoutElementTypeText, CPDFGLayoutElementTypeLink, CPDFGLayoutElementTypeImage,
    CPDFGLayoutElementTypeList, CPDFGLayoutElementTypeListItem, CPDFGLayoutElementTypeTable,
    CPDFGLayoutElementTypeTableHeader, CPDFGLayoutElementTypeTableFooter, CPDFGLayoutElementTypeCell,
    CPDFGLayoutElementTypeLineSeparator, CPDFGLayoutElementTypeAreaBreak, CPDFGLayoutElementTypeSectionBreak,
    CPDFGLayoutElementTypeTab, CPDFGLayoutElementTypeDynamicField, CPDFGLayoutElementTypeFootnoteAnchor,
    CPDFGLayoutElementTypeOther,
} NS_SWIFT_NAME(LayoutElementType);

typedef NS_ENUM(NSInteger, CPDFGLayoutDiagnosticCode) {
    CPDFGLayoutDiagnosticCodeInvalidProperty, CPDFGLayoutDiagnosticCodeUnsupportedProperty,
} NS_SWIFT_NAME(LayoutDiagnosticCode);

/// Immutable snapshot. Clearing diagnostics or destroying the tree does not invalidate it.
NS_SWIFT_NAME(LayoutDiagnostic)
@interface CPDFGLayoutDiagnostic : NSObject
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;
@property (nonatomic, readonly) CPDFGLayoutDiagnosticCode code;
@property (nonatomic, readonly) uint64_t sourceID;
@property (nonatomic, copy, readonly) NSString *property;
@property (nonatomic, copy, readonly) NSString *message;
@end

/// The base for stylable layout nodes; it cannot be constructed directly.
NS_SWIFT_NAME(AbstractElement)
@interface CPDFGAbstractElement : CPDFGElementPropertyContainer <CPDFGIElement>
/// Attaches a shared native style without copying it. Document layout reads the latest values;
/// standalone computed margins may not refresh until a tree edit.
- (instancetype)addStyle:(CPDFGStyle *)style NS_SWIFT_NAME(addStyle(_:));
/// Returns the number of immediate native children.
- (NSUInteger)childCount NS_SWIFT_NAME(childCount());
/**
 Returns the immediate children as element objects of their own class (CPDFGParagraph, CPDFGDiv, CPDFGText,
 CPDFGLink, CPDFGImage, CPDFGList, CPDFGListItem, CPDFGTable, CPDFGCell, CPDFGLineSeparator, CPDFGTab or
 CPDFGAreaBreak), in order. For a table, or a table header/footer view, these are its cells in row order; the
 header, footer and caption are reached through getHeader, getFooter and getCaption. Imported trees and nodes without a
 concrete wrapper use CPDFGImportedElement. Returns an empty array on failure.

 The returned objects refer to nodes owned by this element's tree; they do not own them. They are already
 added (isAdded is YES), so they cannot be added elsewhere; add a clone instead. Edits through them change
 this tree. Once the tree is destroyed (its unadded root element is released, or the CPDFGDocument it was
 added to is released; closing alone keeps it), they report isValid NO and their operations fail with
 CPDFGErrorInvalidHandle. A child of a large table is a regular table view.
 */
- (NSArray<id<CPDFGIElement>> *)children NS_SWIFT_NAME(children());
/**
 Returns a deep copy of the element and all of its content, of the same class. The copy is not added
 anywhere and owns its native content like a newly created element, independently of this element, which
 may itself be detached or added. A copy of a large table is a regular table. Returns nil on failure (see
 lastError), for example for a table header or footer view.
 */
- (nullable instancetype)clone NS_SWIFT_NAME(clone());
/// Parses nonblank UTF-8 markup without embedded NUL. Returns borrowed views of the inserted nodes.
- (nullable NSArray<CPDFGImportedElement *> *)appendHTML:(NSString *)html error:(NSError **)error
    NS_SWIFT_NAME(appendHTML(_:));
/// Like appendHTML:error:, at a zero-based native child index from 0 through childCount inclusive.
- (nullable NSArray<CPDFGImportedElement *> *)insertHTML:(NSString *)html atIndex:(NSInteger)index error:(NSError **)error
    NS_SWIFT_NAME(insertHTML(_:at:));
/// Inserts a detached node. Native indices refer to immediate children, not flattened table cells.
- (BOOL)insertChild:(id<CPDFGIElement>)child atIndex:(NSInteger)index error:(NSError **)error
    NS_SWIFT_NAME(insertChild(_:at:));
/// Transfers ownership of a direct child to the returned handle. Use that handle to reinsert it.
- (nullable CPDFGImportedElement *)detachChild:(id<CPDFGIElement>)child error:(NSError **)error
    NS_SWIFT_NAME(detachChild(_:));
/// Destroys the child and invalidates all views of its subtree. A non-child is an error.
- (BOOL)removeChild:(id<CPDFGIElement>)child error:(NSError **)error NS_SWIFT_NAME(removeChild(_:));
/// The following views are borrowed and do not retain their tree.
- (nullable CPDFGImportedElement *)parent NS_SWIFT_NAME(parent());
- (NSArray<CPDFGImportedElement *> *)childElements NS_SWIFT_NAME(childElements());
/// An identifier within this tree, not an HTML id or a persistent PDF identifier.
- (uint64_t)sourceID NS_SWIFT_NAME(sourceID());
- (uint64_t)revision NS_SWIFT_NAME(revision());
- (nullable CPDFGImportedElement *)findBySourceID:(uint64_t)sourceID NS_SWIFT_NAME(findBySourceID(_:));
- (BOOL)refersToSameNode:(id<CPDFGIElement>)other NS_SWIFT_NAME(refersToSameNode(_:));
/// Returns Other on failure. Check lastError to distinguish a failed read from a valid Other node.
- (CPDFGLayoutElementType)elementType NS_SWIFT_NAME(elementType());
/// Returns an empty string if unset, or nil on error.
- (nullable NSString *)linkTarget NS_SWIFT_NAME(linkTarget());
/// Returns an empty string if unset, or nil on error.
- (nullable NSString *)anchorName NS_SWIFT_NAME(anchorName());
/// Snapshots the current node's property diagnostics. Returns an empty array on error.
- (NSArray<CPDFGLayoutDiagnostic *> *)diagnostics NS_SWIFT_NAME(diagnostics());
/// Clears diagnostics on this node only. Check lastError if the node is not editable.
- (void)clearDiagnostics NS_SWIFT_NAME(clearDiagnostics());
/// Absent tags and attributes return nil without an error. Check lastError for failures.
- (nullable NSString *)tagName NS_SWIFT_NAME(tagName());
- (nullable NSString *)attribute:(CPDFGHTMLAttribute)attribute NS_SWIFT_NAME(attribute(_:));
- (BOOL)hasAttribute:(CPDFGHTMLAttribute)attribute NS_SWIFT_NAME(hasAttribute(_:));
- (instancetype)setAttribute:(CPDFGHTMLAttribute)attribute value:(NSString *)value NS_SWIFT_NAME(setAttribute(_:_:));
- (BOOL)removeAttribute:(CPDFGHTMLAttribute)attribute NS_SWIFT_NAME(removeAttribute(_:));
/// Assigns a named PDF destination to this element.
- (instancetype)setDestination:(NSString *)destination;
/// Returns whether the native element reports itself empty.
- (BOOL)isEmpty NS_SWIFT_NAME(isEmpty());
@end
/// The base for block nodes with layout box properties; it cannot be constructed directly.
NS_SWIFT_NAME(BlockElement)
@interface CPDFGBlockElement : CPDFGAbstractElement <CPDFGIBlockElement, CPDFGLayoutBoxProperties>
@end
/// Imports, clones and detached nodes own their content until inserted. Queries and fragment
/// insertion return borrowed views. Block containers validate the underlying native node type.
/// Convenience setters attach styles; own-property getters do not include style values.
NS_SWIFT_NAME(ImportedElement)
@interface CPDFGImportedElement : CPDFGBlockElement
@end

/// A native container for block elements, images and area breaks.
NS_SWIFT_NAME(Div)
@interface CPDFGDiv : CPDFGBlockElement
/// Creates an empty div, or returns nil on failure.
- (nullable instancetype)init;
/// Appends a detached block and transfers native ownership on success.
- (instancetype)addBlock:(id<CPDFGIBlockElement>)element NS_SWIFT_NAME(add(_:));
/// Appends a detached image and transfers native ownership on success.
- (instancetype)addImage:(CPDFGImage *)image NS_SWIFT_NAME(add(_:));
/// Appends a detached area break and transfers native ownership on success.
/// Not supported by CPDFGListItem.
- (instancetype)addAreaBreak:(CPDFGAreaBreak *)areaBreak NS_SWIFT_NAME(add(_:));
/// Controls whether the container fills the available layout area.
- (instancetype)setFillAvailableArea:(BOOL)fill;
@end

/// A block of inline content with line spacing, indentation and tab stops.
NS_SWIFT_NAME(Paragraph)
@interface CPDFGParagraph : CPDFGBlockElement
/// Creates an empty paragraph, or returns nil on failure.
- (nullable instancetype)init;
/// Creates a paragraph containing the string, or returns nil on failure.
- (nullable instancetype)initWithString:(NSString *)text NS_SWIFT_NAME(init(_:));
/// Creates a paragraph from a detached text node, or returns nil on failure.
- (nullable instancetype)initWithText:(CPDFGText *)text NS_SWIFT_NAME(init(_:));
/// Appends a detached inline node and transfers native ownership on success.
- (instancetype)addLeaf:(id<CPDFGILeafElement>)element NS_SWIFT_NAME(add(_:));
/// Creates and appends an inline text node from the string.
- (instancetype)addString:(NSString *)text NS_SWIFT_NAME(add(_:));
/// Sets the baseline spacing in points.
- (instancetype)setFixedLeading:(float)leading;
/// Sets the line-height multiplier.
- (instancetype)setMultipliedLeading:(float)leading;
/// Sets the first-line indent in points.
- (instancetype)setFirstLineIndent:(float)indent;
/// Appends detached inline nodes in order, stopping at the first failure (iText addAll).
- (instancetype)addAll:(NSArray<id<CPDFGILeafElement>> *)elements NS_SWIFT_NAME(addAll(_:));
/// Adds a tab stop by position in points, replacing an existing stop at the same position.
- (instancetype)addTabStopValue:(CPDFGTabStop *)stop NS_SWIFT_NAME(addTabStops(_:));
- (instancetype)addTabStop:(CPDFGTabStop *)stop NS_SWIFT_NAME(addTabStop(_:)) CPDFG_DEPRECATED("Use addTabStopValue: / addTabStops(_:)");
/// Adds tab stops by position in points, replacing stops at matching positions.
- (instancetype)addTabStops:(NSArray<CPDFGTabStop *> *)stops NS_SWIFT_NAME(addTabStops(_:));
/// Removes the tab stop at the given position in points.
- (instancetype)removeTabStop:(float)position NS_SWIFT_NAME(removeTabStop(_:));
/// Returns explicit tab-stop positions in points, or nil if absent or on error.
- (nullable NSArray<NSNumber *> *)ownTabStopPositions NS_SWIFT_NAME(ownTabStopPositions());
@end

/// A leaf containing a run of text.
NS_SWIFT_NAME(Text)
@interface CPDFGText : CPDFGAbstractElement <CPDFGILeafElement>
/// Creates a text run from the string, or returns nil on failure.
- (nullable instancetype)initWithString:(NSString *)text NS_SWIFT_NAME(init(_:));
/// Returns the current display text, or nil on failure.
- (nullable NSString *)getText NS_SWIFT_NAME(getText());
/// Replaces the display text.
- (instancetype)setText:(NSString *)text;
/// Shifts the text baseline by the specified number of points.
- (instancetype)setTextRise:(float)rise;
/// Sets the horizontal scale factor; 1 leaves the width unchanged.
- (instancetype)setHorizontalScaling:(float)scale;
/// Sets the two text skew angles in degrees.
- (instancetype)setSkew:(float)alpha beta:(float)beta;
/// Returns the own text rise in points, or 0 if unset or on error.
- (float)getTextRise NS_SWIFT_NAME(getTextRise());
/// Returns the own horizontal scale factor, or 1 if unset or on error.
- (float)getHorizontalScaling NS_SWIFT_NAME(getHorizontalScaling());
@end

/// A leaf displaying text linked to a URI.
NS_SWIFT_NAME(Link)
@interface CPDFGLink : CPDFGText
/// Unavailable: a link needs a target URI.
- (nullable instancetype)initWithString:(NSString *)text NS_UNAVAILABLE;
/**
 Creates a URI link, or returns nil on failure. iText takes a PdfAction; only URI targets are supported.
 @param text The visible link text.
 @param uri The target URI.
 */
- (nullable instancetype)initWithText:(NSString *)text uri:(NSString *)uri NS_SWIFT_NAME(init(_:uri:));
@end
NS_ASSUME_NONNULL_END
