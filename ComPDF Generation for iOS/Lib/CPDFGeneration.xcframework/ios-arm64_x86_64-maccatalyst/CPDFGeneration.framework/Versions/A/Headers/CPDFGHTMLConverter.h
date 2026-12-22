//  Copyright © 2014-2026 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.

#import <Foundation/Foundation.h>
#import <CPDFGeneration/CPDFGHTMLConverterProperties.h>
#import <CPDFGeneration/CPDFGLayout.h>
#import <ComPDFKit/CPDFDocument.h>

NS_ASSUME_NONNULL_BEGIN

/// Error domain for the asynchronous conversion and template methods.
FOUNDATION_EXPORT NSErrorDomain const CPDFGHTMLConverterErrorDomain;

/// Codes defined by this framework in CPDFGHTMLConverterErrorDomain. All other codes in the domain are
/// the native converter codes (-1 to -14, HTML_CONVERTER_ERROR_CODE); framework codes start at -100 so
/// they cannot collide with them.
typedef NS_ERROR_ENUM(CPDFGHTMLConverterErrorDomain, CPDFGHTMLConverterError) {
    /// The in-memory result exceeds the 64 MiB output limit: PDF data from pdfFromHTML / pdfFromFile, or
    /// rendered UTF-8 HTML from renderTemplate:json:completion:. The limit is checked after PDF
    /// conversion or as rendered HTML blocks arrive. File output and
    /// convertToDocument are not subject to it.
    CPDFGHTMLConverterErrorOutputLimit = -100,
} NS_SWIFT_NAME(HTMLConverterError);

/// HTML conversion and template rendering require an authorized ComPDFKit host.
/// Work is serialized in the background. Each request captures its configuration
/// at submission; nil uses native defaults.
/// Completion normally runs on a background concurrent queue. A call reentered
/// from a native resource callback completes synchronously on that callback thread
/// with the native busy code rather than queueing another conversion.
/// The native conversion runs on an internal thread with a large stack (deeply nested markup would
/// overflow a 512 KiB GCD worker stack), so resource-loader callbacks arrive on that thread.
NS_SWIFT_NAME(HTMLConverter)
@interface CPDFGHTMLConverter : NSObject
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

/**
 * @brief Converts a nonempty HTML string using UTF-8; embedded NUL is rejected.
 * @param html Source markup.
 * @param properties Optional conversion settings.
 * @param completion Receives PDF data (up to 64 MiB) or nil data and an error. Larger output fails with
 * CPDFGHTMLConverterErrorOutputLimit after the conversion has finished; use writePDF or convertToDocument instead.
 */
+ (void)pdfFromHTML:(NSString *)html properties:(nullable CPDFGHTMLConverterProperties *)properties
          completion:(void (^)(NSData * _Nullable, NSError * _Nullable))completion
    NS_SWIFT_NAME(pdf(html:properties:completion:));
/**
 * @brief Converts a local HTML file using native encoding detection.
 * @param file Source file URL. Relative resources default to its containing directory.
 * @param properties Optional settings; a base URI overrides the default resource root.
 * @param completion Receives PDF data (up to 64 MiB) or nil data and an error. Larger output fails with
 * CPDFGHTMLConverterErrorOutputLimit after the conversion has finished; use writePDF or convertToDocument instead.
 */
+ (void)pdfFromFile:(NSURL *)file properties:(nullable CPDFGHTMLConverterProperties *)properties
          completion:(void (^)(NSData * _Nullable, NSError * _Nullable))completion
    NS_SWIFT_NAME(pdf(file:properties:completion:));
/**
 * @brief Converts a nonempty HTML string using UTF-8; embedded NUL is rejected.
 * @param html Source markup.
 * @param output Local PDF destination. An existing file is replaced only on success.
 * @param properties Optional conversion settings.
 * @param completion Receives nil on success or an error on failure.
 */
+ (void)writePDFFromHTML:(NSString *)html to:(NSURL *)output properties:(nullable CPDFGHTMLConverterProperties *)properties
          completion:(void (^)(NSError * _Nullable))completion
    NS_SWIFT_NAME(writePDF(html:to:properties:completion:));
/**
 * @brief Converts a local HTML file using native encoding and relative resource rules.
 * @param file Source file URL.
 * @param output Local PDF destination. An existing file is replaced only on success.
 * @param properties Optional conversion settings.
 * @param completion Receives nil on success or an error on failure.
 */
+ (void)writePDFFromFile:(NSURL *)file to:(NSURL *)output properties:(nullable CPDFGHTMLConverterProperties *)properties
          completion:(void (^)(NSError * _Nullable))completion
    NS_SWIFT_NAME(writePDF(file:to:properties:completion:));
/**
 * @brief Converts a nonempty HTML string (UTF-8, embedded NUL rejected) directly into a ComPDFKit document.
 * @discussion The PDF Core document produced by the conversion is handed over to the returned CPDFDocument;
 * nothing is saved or reparsed and no file is written. The document has no documentURL: save it with
 * -writeToURL:isSaveFontSubset: (a full save to an explicit path). Requires the same host ComPDFKit authorization as the PDF
 * outputs and fails with -9 when the host is not licensed. The 64 MiB in-memory limit of pdfFromHTML does not apply.
 * @param html Source markup.
 * @param properties Optional conversion settings.
 * @param completion Receives the document or nil and an error.
 */
+ (void)convertToDocumentFromHTML:(NSString *)html properties:(nullable CPDFGHTMLConverterProperties *)properties
                       completion:(void (^)(CPDFDocument * _Nullable, NSError * _Nullable))completion
    NS_SWIFT_NAME(convertToDocument(html:properties:completion:));
/**
 * @brief Converts a local HTML file directly into a ComPDFKit document; see convertToDocumentFromHTML.
 * @param file Source file URL. Relative resources default to its containing directory.
 * @param properties Optional settings; a base URI overrides the default resource root.
 * @param completion Receives the document or nil and an error.
 */
+ (void)convertToDocumentFromFile:(NSURL *)file properties:(nullable CPDFGHTMLConverterProperties *)properties
                       completion:(void (^)(CPDFDocument * _Nullable, NSError * _Nullable))completion
    NS_SWIFT_NAME(convertToDocument(file:properties:completion:));
/**
 * @brief Renders an HTML template with JSON and returns HTML, not PDF.
 * @param html Nonempty template text; embedded NUL is rejected.
 * @param json Nonempty JSON text; embedded NUL is rejected.
 * @param completion Receives rendered HTML or nil and an error. The native UTF-8 output buffer
 * is limited to 64 MiB; larger output fails with CPDFGHTMLConverterErrorOutputLimit
 * during rendering. Use renderTemplateFile:jsonFile:to:completion: for larger output.
 * The Core host renderer reports malformed JSON as a template rendering failure (-8).
 */
+ (void)renderTemplate:(NSString *)html json:(NSString *)json
          completion:(void (^)(NSString * _Nullable, NSError * _Nullable))completion
    NS_SWIFT_NAME(render(template:json:completion:));
/**
 * @brief Renders an HTML template file with a JSON data file and writes the rendered HTML (not PDF) to a file.
 * @discussion Uses the engine's path-based renderer, so neither input nor output passes through memory and
 * the 64 MiB limit of the string variant does not apply. Template syntax and authorization are the same as for
 * renderTemplate:json:completion:. An unlicensed host returns -9.
 * @param templateFile Local template file URL.
 * @param jsonFile Local JSON data file URL.
 * @param output Local HTML destination; its directory must exist. An existing file is replaced only on success.
 * @param completion Receives nil on success or an error in CPDFGHTMLConverterErrorDomain. Non-local URLs
 * return -5. The native renderer reports -1 for input or output I/O failures and -8 for rendering failures,
 * including malformed JSON. The wrapper returns -4 if it cannot create the staging directory or move the
 * rendered HTML into place. Authorization failures return a license code (-9 to -12).
 */
+ (void)renderTemplateFile:(NSURL *)templateFile jsonFile:(NSURL *)jsonFile to:(NSURL *)output
                completion:(void (^)(NSError * _Nullable))completion
    NS_SWIFT_NAME(renderTemplate(file:jsonFile:to:completion:));
@end

@interface CPDFGHTMLConverter (Layout)
/// Synchronously parses nonblank UTF-8 HTML without embedded NUL into a detached, editable tree.
/// No PDF is rendered. Failures use CPDFGErrorDomain. Confine the tree to one thread.
+ (nullable CPDFGImportedElement *)convertToElement:(NSString *)html error:(NSError **)error
    NS_SWIFT_NAME(convertToElement(_:));
@end

NS_ASSUME_NONNULL_END
