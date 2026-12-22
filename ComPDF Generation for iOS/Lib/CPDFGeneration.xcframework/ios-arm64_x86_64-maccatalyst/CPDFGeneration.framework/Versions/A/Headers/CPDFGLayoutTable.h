//  Copyright © 2014-2026 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.

#import <CPDFGeneration/CPDFGLayoutAdditionalElements.h>

NS_ASSUME_NONNULL_BEGIN
/// A block occupying one or more positions in a table section's grid.
NS_SWIFT_NAME(Cell)
@interface CPDFGCell : CPDFGBlockElement
/// Creates a one-row, one-column cell, or returns nil on failure.
- (nullable instancetype)init;
/// Creates a cell with positive row and column spans, or returns nil on failure.
- (nullable instancetype)initWithRowspanCount:(NSInteger)rowspan colspanCount:(NSInteger)colspan NS_SWIFT_NAME(init(_:_:));
- (nullable instancetype)initWithRowspan:(NSInteger)rows colspan:(NSInteger)columns NS_SWIFT_NAME(init(rowspan:colspan:)) CPDFG_DEPRECATED("Use initWithRowspanCount:colspanCount: / Cell(_:_:)");
/// Appends a detached block and transfers its native ownership on success.
- (instancetype)addBlock:(id<CPDFGIBlockElement>)block NS_SWIFT_NAME(add(_:));
/// Appends a detached image and transfers its native ownership on success.
- (instancetype)addImage:(CPDFGImage *)image NS_SWIFT_NAME(add(_:));
/// Returns the zero-based starting row, or -1 before insertion or on error.
- (NSInteger)getRow NS_SWIFT_NAME(getRow());
/// Returns the zero-based starting column, or -1 before insertion or on error.
- (NSInteger)getCol NS_SWIFT_NAME(getCol());
/// Returns the number of rows spanned, or -1 on error.
- (NSInteger)getRowspan NS_SWIFT_NAME(getRowspan());
/// Returns the number of columns spanned, or -1 on error.
- (NSInteger)getColspan NS_SWIFT_NAME(getColspan());
- (NSInteger)row NS_SWIFT_NAME(row()) CPDFG_DEPRECATED("Use getRow");
- (NSInteger)column NS_SWIFT_NAME(column()) CPDFG_DEPRECATED("Use getCol");
- (NSInteger)rowspan NS_SWIFT_NAME(rowspan()) CPDFG_DEPRECATED("Use getRowspan");
- (NSInteger)colspan NS_SWIFT_NAME(colspan()) CPDFG_DEPRECATED("Use getColspan");
@end

/// A block with separate body, header and footer grids.
/// Prepare headers and footers before adding a large table to a document.
/// Do not use borrowed section views to bypass the restrictions of an attached table.
NS_SWIFT_NAME(Table)
@interface CPDFGTable : CPDFGBlockElement
/// Creates an ordinary table with a positive column count, or returns nil on failure.
- (nullable instancetype)initWithColumns:(NSInteger)columns NS_SWIFT_NAME(init(_:));
/// Creates a table with a positive column count and optional large-table mode, or returns nil
/// on failure.
- (nullable instancetype)initWithColumns:(NSInteger)columns largeTable:(BOOL)large NS_SWIFT_NAME(init(_:largeTable:));
/// Creates an ordinary table from a nonempty array of finite widths in points, or returns nil
/// on failure.
- (nullable instancetype)initWithPointWidths:(NSArray<NSNumber *> *)widths NS_SWIFT_NAME(init(_:));
/// Creates a table from finite widths in points with optional large-table mode, or returns nil
/// on failure.
- (nullable instancetype)initWithPointWidths:(NSArray<NSNumber *> *)widths largeTable:(BOOL)large NS_SWIFT_NAME(init(_:largeTable:));
/// Creates an ordinary table from a nonempty array of point or percentage widths, or returns
/// nil on failure.
- (nullable instancetype)initWithUnitWidths:(NSArray<CPDFGUnitValue *> *)widths NS_SWIFT_NAME(init(_:));
/// Creates a table from point or percentage widths with optional large-table mode, or returns
/// nil on failure.
- (nullable instancetype)initWithUnitWidths:(NSArray<CPDFGUnitValue *> *)widths largeTable:(BOOL)large NS_SWIFT_NAME(init(_:largeTable:));
/// Adopts a detached cell in the receiving grid.
/// A column span wider than the grid is rejected before ownership transfers.
- (instancetype)addCell:(CPDFGCell *)value NS_SWIFT_NAME(addCell(_:));
/// Adds a new text cell to the receiving grid.
- (instancetype)addCellWithString:(NSString *)value NS_SWIFT_NAME(addCell(_:));
/// Adds a new cell containing the detached block, which the table tree owns on success.
- (instancetype)addCellWithBlock:(id<CPDFGIBlockElement>)value NS_SWIFT_NAME(addCell(_:));
/// Adds a new cell containing the detached image, which the table tree owns on success.
- (instancetype)addCellWithImage:(CPDFGImage *)value NS_SWIFT_NAME(addCell(_:));
/// Adopts a detached cell in the header grid.
- (instancetype)addHeaderCell:(CPDFGCell *)value NS_SWIFT_NAME(addHeaderCell(_:));
/// Adds a new text cell to the header grid.
- (instancetype)addHeaderCellWithString:(NSString *)value NS_SWIFT_NAME(addHeaderCell(_:));
/// Adds a new header cell and transfers ownership of the detached block on success.
- (instancetype)addHeaderCellWithBlock:(id<CPDFGIBlockElement>)value NS_SWIFT_NAME(addHeaderCell(_:));
/// Adds a new header cell and transfers ownership of the detached image on success.
- (instancetype)addHeaderCellWithImage:(CPDFGImage *)value NS_SWIFT_NAME(addHeaderCell(_:));
/// Adopts a detached cell in the footer grid.
- (instancetype)addFooterCell:(CPDFGCell *)value NS_SWIFT_NAME(addFooterCell(_:));
/// Adds a new text cell to the footer grid.
- (instancetype)addFooterCellWithString:(NSString *)value NS_SWIFT_NAME(addFooterCell(_:));
/// Adds a new footer cell and transfers ownership of the detached block on success.
- (instancetype)addFooterCellWithBlock:(id<CPDFGIBlockElement>)value NS_SWIFT_NAME(addFooterCell(_:));
/// Adds a new footer cell and transfers ownership of the detached image on success.
- (instancetype)addFooterCellWithImage:(CPDFGImage *)value NS_SWIFT_NAME(addFooterCell(_:));
/// Starts a row in the receiving grid. Call on a header or footer view to start a row there.
- (instancetype)startNewRow NS_SWIFT_NAME(startNewRow());
/// Returns the receiving grid's column count, or -1 on error.
- (NSInteger)getNumberOfColumns NS_SWIFT_NAME(getNumberOfColumns());
/// Returns the receiving grid's row count, or -1 on error.
- (NSInteger)getNumberOfRows NS_SWIFT_NAME(getNumberOfRows());
/// Returns a copy of the width at a zero-based column.
/// An unspecified width returns nil without error; an invalid column sets lastError.
- (nullable CPDFGUnitValue *)getColumnWidth:(NSInteger)column NS_SWIFT_NAME(getColumnWidth(_:));
/// Borrows the cell covering a zero-based position, or returns nil if none.
/// Several positions can refer to the same spanning cell.
/// The borrowed view does not keep the table alive.
- (nullable CPDFGCell *)getCell:(NSInteger)row column:(NSInteger)column NS_SWIFT_NAME(getCell(_:_:));
/// Borrows the header grid, or returns nil if absent. The view does not keep the table alive.
- (nullable CPDFGTable *)getHeader NS_SWIFT_NAME(getHeader());
/// Borrows the footer grid, or returns nil if absent. The view does not keep the table alive.
- (nullable CPDFGTable *)getFooter NS_SWIFT_NAME(getFooter());
/// Borrows the caption, or returns nil if absent.
/// The view does not keep the table alive and expires if the caption is replaced.
- (nullable CPDFGDiv *)getCaption NS_SWIFT_NAME(getCaption());
/// Returns the own skip-first-header setting, or NO if unset or on error.
- (BOOL)isSkipFirstHeader NS_SWIFT_NAME(isSkipFirstHeader());
/// Returns the own skip-last-footer setting, or NO if unset or on error.
- (BOOL)isSkipLastFooter NS_SWIFT_NAME(isSkipLastFooter());
- (NSInteger)numberOfColumns NS_SWIFT_NAME(numberOfColumns()) CPDFG_DEPRECATED("Use getNumberOfColumns");
- (NSInteger)numberOfRows NS_SWIFT_NAME(numberOfRows()) CPDFG_DEPRECATED("Use getNumberOfRows");
- (nullable CPDFGUnitValue *)columnWidth:(NSInteger)column NS_SWIFT_NAME(columnWidth(_:)) CPDFG_DEPRECATED("Use getColumnWidth:");
- (nullable CPDFGCell *)cellAtRow:(NSInteger)row column:(NSInteger)column NS_SWIFT_NAME(cell(row:column:)) CPDFG_DEPRECATED("Use getCell:column: / getCell(_:_:)");
- (nullable CPDFGTable *)header NS_SWIFT_NAME(header()) CPDFG_DEPRECATED("Use getHeader");
- (nullable CPDFGTable *)footer NS_SWIFT_NAME(footer()) CPDFG_DEPRECATED("Use getFooter");
- (nullable CPDFGDiv *)caption NS_SWIFT_NAME(caption()) CPDFG_DEPRECATED("Use getCaption");
/// Adopts a detached div as the top caption of the body table, replacing any previous caption.
- (instancetype)setCaption:(CPDFGDiv *)caption NS_SWIFT_NAME(setCaption(_:));
/// Adopts a detached div as the body table's caption on the specified side.
/// Successful replacement invalidates the old caption's handles.
/// Native failures are not guaranteed to roll back a replacement.
- (instancetype)setCaption:(CPDFGDiv *)caption side:(CPDFGCaptionSide)side NS_SWIFT_NAME(setCaption(_:side:));
/// Requests the full available layout width.
- (instancetype)useAllAvailableWidth NS_SWIFT_NAME(useAllAvailableWidth());
/// Selects fixed column layout.
- (instancetype)setFixedLayout NS_SWIFT_NAME(setFixedLayout());
/// Requests automatic column layout.
- (instancetype)setAutoLayout NS_SWIFT_NAME(setAutoLayout());
/// Selects collapsed or separate borders between cells.
- (instancetype)setBorderCollapse:(CPDFGBorderCollapsePropertyValue)collapse;
/// Sets horizontal spacing between separate borders in points.
- (instancetype)setHorizontalBorderSpacing:(float)spacing;
/// Sets vertical spacing between separate borders in points.
- (instancetype)setVerticalBorderSpacing:(float)spacing;
/// Controls whether the first occurrence of the header is omitted.
- (instancetype)setSkipFirstHeader:(BOOL)skip;
/// Controls whether the final occurrence of the footer is omitted.
- (instancetype)setSkipLastFooter:(BOOL)skip;
/// Returns YES for an ordinary table; for a large table, reports its native completion state.
- (BOOL)isComplete NS_SWIFT_NAME(isComplete());
/// Requests a native flush. A large table not attached to a document writes no output.
- (instancetype)flush NS_SWIFT_NAME(flush());
/// Marks a large table complete.
/// While detached, this changes its state without writing output and does not by itself prevent
/// further insertion.
/// A completed, attached large table rejects further cell insertion through the body table.
- (instancetype)complete NS_SWIFT_NAME(complete());
@end
NS_ASSUME_NONNULL_END
