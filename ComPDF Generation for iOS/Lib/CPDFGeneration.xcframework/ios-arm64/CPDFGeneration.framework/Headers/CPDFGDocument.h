//  Copyright © 2014-2026 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.

#import <CPDFGeneration/CPDFGLayoutAdditionalElements.h>
#import <CoreGraphics/CoreGraphics.h>
#import <ComPDFKit/CPDFDocument.h>
@class CPDFGFontProvider;

NS_ASSUME_NONNULL_BEGIN
/// A file or memory destination leased exclusively to one document until it is released.
/// Only an explicit successful close publishes output; releasing a document does not close it.
NS_SWIFT_NAME(PdfWriter)
@interface CPDFGPdfWriter : NSObject
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;
/// Creates a memory writer. Results are limited to 64 MiB and are never published partially; larger
/// output makes close fail with CPDFGErrorOutputLimit after layout has finished.
+ (instancetype)writerForData NS_SWIFT_NAME(forData());
/// Creates a writer whose output is handed directly to a ComPDFKit CPDFDocument after an explicit
/// successful close: the generated PDF Core document is adopted without saving, reparsing or a file.
/// Read it with -document or use -[CPDFGDocument closeAndGetDocument:].
+ (instancetype)writerForDocument NS_SWIFT_NAME(forDocument());
/**
 * @brief Creates a writer for a local file URL.
 * @param url Destination file URL. The document stages data next to the destination. The PDF is copied
 * through memory before it is written, so the 64 MiB limit of writerForData also applies
 * (CPDFGErrorOutputLimit); use writerForDocument for larger output.
 * @param error Receives a CPDFGErrorDomain error when the URL is rejected.
 * @return A file writer or nil. Opening the staging destination occurs when a document attaches.
 */
- (nullable instancetype)initWithURL:(NSURL *)url error:(NSError **)error NS_SWIFT_NAME(init(file:));
/// Creates a writer for an absolute local file path (iText PdfWriter(String filename)). Subject to the
/// same 64 MiB limit as initWithURL:error:.
- (nullable instancetype)initWithFilename:(NSString *)filename error:(NSError **)error NS_SWIFT_NAME(init(_:));
/// Memory output only, after an explicit successful close.
/// A writer may be reused after its document is released; successful attachment clears previous data.
- (nullable NSData *)data NS_SWIFT_NAME(data());
/// Document output only (writerForDocument), after an explicit successful close. The writer keeps a
/// strong reference until it is attached to a new document. The document has no documentURL; save it with
/// -writeToURL:isSaveFontSubset: (a full save to an explicit path).
- (nullable CPDFDocument *)document NS_SWIFT_NAME(document());
@end

/// iText PdfDocument, reduced to what Layout needs: it binds one CPDFGPdfWriter for a Document.
/// There is no page-level API; the writer is leased when a Document is created from it.
NS_SWIFT_NAME(PdfDocument)
@interface CPDFGPdfDocument : NSObject
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;
/// Wraps the writer.
- (instancetype)initWithWriter:(CPDFGPdfWriter *)writer NS_SWIFT_NAME(init(_:));
/// Returns the wrapped writer.
- (CPDFGPdfWriter *)getWriter NS_SWIFT_NAME(getWriter());
@end

/// Confine this document, its added elements and shared styles to one thread.
/// Document operations with an error output report failures in CPDFGErrorDomain and throw in Swift.
/// The inherited ElementPropertyContainer setters (font, color, alignment, ...) set values inherited
/// by content, are serialized with the host engine and report failures through lastError, as on
/// elements. They are rejected once the document is closed.
/// Native work (adding content, layout, close) runs synchronously on an internal thread with a large stack,
/// because deeply nested content would overflow a 512 KiB secondary-thread stack; the calling thread waits.
/// When the calling thread already holds the host engine lock (for example inside a ComPDFKit callback), the
/// work stays on the calling thread to avoid a deadlock and is then limited by that thread's stack.
NS_SWIFT_NAME(Document)
@interface CPDFGDocument : CPDFGRootElement
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;
/// Creates a document with an exclusive writer and the native A4 page size.
- (nullable instancetype)initWithWriter:(CPDFGPdfWriter *)writer error:(NSError **)error NS_SWIFT_NAME(init(writer:));
/// Creates a document with the given paper size.
/// Returns nil on an unavailable writer or initialization failure.
- (nullable instancetype)initWithWriter:(CPDFGPdfWriter *)writer pageSize:(CPDFGPageSize *)size error:(NSError **)error NS_SWIFT_NAME(init(writer:pageSize:));
/// iText Document(PdfDocument): A4 pages on the PDF document's writer.
- (nullable instancetype)initWithPdfDocument:(CPDFGPdfDocument *)pdfDocument error:(NSError **)error NS_SWIFT_NAME(init(_:));
/// iText Document(PdfDocument, PageSize).
- (nullable instancetype)initWithPdfDocument:(CPDFGPdfDocument *)pdfDocument pageSize:(CPDFGPageSize *)size error:(NSError **)error NS_SWIFT_NAME(init(_:_:));
/// Adds a native block, transferring ownership to the document if accepted, and returns the
/// receiver for chaining, or nil with an error.
/// A block already in a tree is rejected. Adding a large table can start streaming and fail
/// with a licensing error; streamed elements may subsequently become invalid.
- (nullable instancetype)addBlockElement:(id<CPDFGIBlockElement>)block error:(NSError **)error NS_SWIFT_NAME(add(_:));
/// Adds a native image directly and returns the receiver, or nil with an error.
- (nullable instancetype)addImageElement:(CPDFGImage *)image error:(NSError **)error NS_SWIFT_NAME(add(_:));
/// Adds a native area break directly and returns the receiver, or nil with an error.
- (nullable instancetype)addAreaBreakElement:(CPDFGAreaBreak *)areaBreak error:(NSError **)error NS_SWIFT_NAME(add(_:));
/// Sets the four page margins in PDF points, in top, right, bottom, left order.
/// The defaults are 36 points. A closed document or active streaming may reject changes.
- (BOOL)setMargins:(float)top right:(float)right bottom:(float)bottom left:(float)left error:(NSError **)error NS_SWIFT_NAME(setMargins(_:_:_:_:));
/// Sets the top page margin in PDF points.
- (BOOL)setTopMargin:(float)margin error:(NSError **)error NS_SWIFT_NAME(setTopMargin(_:));
/// Sets the right page margin in PDF points.
- (BOOL)setRightMargin:(float)margin error:(NSError **)error NS_SWIFT_NAME(setRightMargin(_:));
/// Sets the bottom page margin in PDF points.
- (BOOL)setBottomMargin:(float)margin error:(NSError **)error NS_SWIFT_NAME(setBottomMargin(_:));
/// Sets the left page margin in PDF points.
- (BOOL)setLeftMargin:(float)margin error:(NSError **)error NS_SWIFT_NAME(setLeftMargin(_:));
/// Returns the top margin in PDF points, or NaN if unavailable.
- (float)getTopMargin NS_SWIFT_NAME(getTopMargin());
/// Returns the right margin in PDF points, or NaN if unavailable.
- (float)getRightMargin NS_SWIFT_NAME(getRightMargin());
/// Returns the bottom margin in PDF points, or NaN if unavailable.
- (float)getBottomMargin NS_SWIFT_NAME(getBottomMargin());
/// Returns the left margin in PDF points, or NaN if unavailable.
- (float)getLeftMargin NS_SWIFT_NAME(getLeftMargin());
/// Installs a retained native snapshot.
/// Later edits or release of the provider do not affect the document.
- (BOOL)setFontProvider:(CPDFGFontProvider *)provider error:(NSError **)error NS_SWIFT_NAME(setFontProvider(_:));
/// Returns the provider most recently installed with setFontProvider:error:, or nil. The document
/// does not retain it (nil once released) and uses the snapshot taken at installation, not later
/// edits of this object.
- (nullable CPDFGFontProvider *)getFontProvider NS_SWIFT_NAME(getFontProvider());
/// Returns the area inside the margins for size. Coordinates and dimensions are in PDF points,
/// with the origin at the bottom-left of the page. On failure returns CGRectNull and sets error.
- (CGRect)getPageEffectiveArea:(CPDFGPageSize *)size error:(NSError **)error NS_SWIFT_NAME(getPageEffectiveArea(_:)) __attribute__((swift_error(nonnull_error)));
/// YES only when explicit close has successfully published the output.
- (BOOL)isClosed NS_SWIFT_NAME(isClosed());
/**
 * @brief Lays out the document and publishes its PDF. Calling again after success is a no-op.
 * @param error Receives a CPDFGErrorDomain error, distinguishing native license, layout,
 * and detected output failures. If the output cannot continue, later calls report the same failure.
 * Data and file writers fail with CPDFGErrorOutputLimit when the PDF exceeds 64 MiB; this is only known
 * once layout has finished.
 * @return YES only when output was published. Failure does not publish partial memory data or
 * replace an existing destination file. Destroying the document does not implicitly close it.
 */
- (BOOL)close:(NSError **)error NS_SWIFT_NAME(close());
/**
 * @brief Closes like close: and returns the ComPDFKit document. The writer must come from writerForDocument;
 * any other writer is rejected with CPDFGErrorInvalidArgument before closing.
 * @param error Receives a CPDFGErrorDomain error, as for close:.
 * @return The adopted document (the same object on repeated calls), or nil on failure.
 */
- (nullable CPDFDocument *)closeAndGetDocument:(NSError **)error NS_SWIFT_NAME(closeAndGetDocument());

// Deprecated pre-iText-9.8 spellings. The Swift spellings of add, setFontFamily, setFontSize and
// setTextAlignment now resolve to the replacements; existing `try` call sites still compile.
- (BOOL)addBlock:(id<CPDFGIBlockElement>)block error:(NSError **)error NS_SWIFT_UNAVAILABLE("Use add(_:)") CPDFG_DEPRECATED("Use addBlockElement:error:");
- (BOOL)addImage:(CPDFGImage *)image error:(NSError **)error NS_SWIFT_UNAVAILABLE("Use add(_:)") CPDFG_DEPRECATED("Use addImageElement:error:");
- (BOOL)addAreaBreak:(CPDFGAreaBreak *)areaBreak error:(NSError **)error NS_SWIFT_UNAVAILABLE("Use add(_:)") CPDFG_DEPRECATED("Use addAreaBreakElement:error:");
- (BOOL)setMarginsTop:(float)top right:(float)right bottom:(float)bottom left:(float)left error:(NSError **)error NS_SWIFT_NAME(setMargins(top:right:bottom:left:)) CPDFG_DEPRECATED("Use setMargins:right:bottom:left:error: / setMargins(_:_:_:_:)");
- (float)topMargin NS_SWIFT_NAME(topMargin()) CPDFG_DEPRECATED("Use getTopMargin");
- (float)rightMargin NS_SWIFT_NAME(rightMargin()) CPDFG_DEPRECATED("Use getRightMargin");
- (float)bottomMargin NS_SWIFT_NAME(bottomMargin()) CPDFG_DEPRECATED("Use getBottomMargin");
- (float)leftMargin NS_SWIFT_NAME(leftMargin()) CPDFG_DEPRECATED("Use getLeftMargin");
- (BOOL)setFontFamily:(NSString *)family error:(NSError **)error NS_SWIFT_UNAVAILABLE("Use setFontFamily(_:) and lastError()") CPDFG_DEPRECATED("Use setFontFamily: and lastError");
- (BOOL)setFontSize:(float)size error:(NSError **)error NS_SWIFT_UNAVAILABLE("Use setFontSize(_:) and lastError()") CPDFG_DEPRECATED("Use setFontSize: and lastError");
- (BOOL)setTextAlignment:(CPDFGTextAlignment)alignment error:(NSError **)error NS_SWIFT_UNAVAILABLE("Use setTextAlignment(_:) and lastError()") CPDFG_DEPRECATED("Use setTextAlignment: and lastError");
- (BOOL)getEffectiveArea:(CGRect *)area pageSize:(CPDFGPageSize *)size error:(NSError **)error NS_SWIFT_NAME(getEffectiveArea(_:pageSize:)) CPDFG_DEPRECATED("Use getPageEffectiveArea:error: / getPageEffectiveArea(_:)");
@end
NS_ASSUME_NONNULL_END
