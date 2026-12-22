//  Copyright © 2014-2026 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.

#import <Foundation/Foundation.h>
#import <CPDFGeneration/CPDFGEmailConverterOptions.h>
#import <ComPDFKit/CPDFDocument.h>

NS_ASSUME_NONNULL_BEGIN

/// The selected primary body (not every displayed multipart segment).
NS_SWIFT_NAME(EmailBodySource)
@interface CPDFGEmailBodySource : NSObject
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;
@property (nonatomic, readonly, copy) NSString *bodyID;
/// Opaque within one result.
@property (nonatomic, readonly, copy) NSString *sourceID;
/// text/plain or text/html.
@property (nonatomic, readonly, copy) NSString *mediaType;
/// original, recovered, fallback or generated.
@property (nonatomic, readonly, copy) NSString *origin;
@end

/// A resource referenced by the body, such as a cid: image.
NS_SWIFT_NAME(EmailResource)
@interface CPDFGEmailResource : NSObject
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;
@property (nonatomic, readonly, copy) NSString *sourceID;
/// Path used by the HTML, relative to the exported index.html.
@property (nonatomic, readonly, copy) NSString *relativePath;
@property (nonatomic, readonly, copy) NSString *mediaType;
@property (nonatomic, readonly, copy) NSData *data;
@end

/// An attachment of the message.
NS_SWIFT_NAME(EmailAttachment)
@interface CPDFGEmailAttachment : NSObject
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;
@property (nonatomic, readonly, copy) NSString *identifier;
@property (nonatomic, readonly, copy) NSString *originalName;
@property (nonatomic, readonly, copy) NSString *displayName;
@property (nonatomic, readonly, copy) NSString *mediaType;
/// Relative export path; empty when the attachment is not exported.
@property (nonatomic, readonly, copy) NSString *relativePath;
/// Nil for metadata-only attachments (for example when exportAttachments is NO).
@property (nullable, nonatomic, readonly, copy) NSData *data;
/// Size in bytes reported by the parser.
@property (nonatomic, readonly) uint64_t size;
@property (nonatomic, readonly, getter=isHidden) BOOL hidden;
@property (nonatomic, readonly, getter=isReferencedByBody) BOOL referencedByBody;
@property (nonatomic, readonly, getter=isNestedMessage) BOOL nestedMessage;
@end

/// A parser warning or error with the fallback that was applied.
NS_SWIFT_NAME(EmailDiagnostic)
@interface CPDFGEmailDiagnostic : NSObject
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;
@property (nonatomic, readonly) BOOL isError;
@property (nonatomic, readonly, copy) NSString *code;
@property (nonatomic, readonly, copy) NSString *sourceID;
@property (nonatomic, readonly, copy) NSString *detail;
@property (nonatomic, readonly, copy) NSString *fallbackAction;
@end

/// Result of an email to HTML conversion. Immutable; safe to read from any thread.
NS_SWIFT_NAME(EmailConversionResult)
@interface CPDFGEmailConversionResult : NSObject
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;
/// The format actually parsed (never Auto).
@property (nonatomic, readonly) CPDFGEmailFormat format;
/// YES when the conversion succeeded with warnings; see diagnostics.
@property (nonatomic, readonly) BOOL hasWarnings;
/// UTF-8 HTML preview. Resources are referenced by relative path unless inlineResources was set.
@property (nonatomic, readonly, copy) NSString *html;
@property (nullable, nonatomic, readonly) CPDFGEmailBodySource *selectedBodySource;
@property (nonatomic, readonly, copy) NSArray<CPDFGEmailResource *> *resources;
@property (nonatomic, readonly, copy) NSArray<CPDFGEmailAttachment *> *attachments;
@property (nonatomic, readonly, copy) NSArray<CPDFGEmailDiagnostic *> *diagnostics;

/**
 * @brief Writes index.html with its resources and, when allowed by the options, the attachments.
 * @discussion Existing files are never overwritten; on failure only files created by this call are removed.
 * Runs synchronously on the calling thread; calls on one result are serialized.
 * @param directory Local directory URL. It is created if missing.
 * @param error Set on failure; domain CPDFGEmailConverterErrorDomain.
 */
- (BOOL)exportHTMLToDirectory:(NSURL *)directory error:(NSError **)error
    NS_SWIFT_NAME(exportHTML(to:));

/// @name PDF output from this result
///
/// These methods draw the already parsed message as PDF without parsing it again. They behave like the PDF
/// entry points of CPDFGEmailConverter: they require a usable host ComPDFKit license (otherwise
/// CPDFGEmailConverterErrorLicense), draw through the host PDF Core, are serialized with the other email PDF
/// conversions, and call completion on a background queue. The message content is the one selected when the
/// result was parsed (headers, Bcc, attachment list); the cancellation handler of those parse options is
/// still consulted. A result can produce any number of outputs, also of different kinds; outputs and
/// -exportHTMLToDirectory:error: on one result are serialized. Calling them from the cancellation handler
/// fails synchronously with CPDFGEmailConverterErrorBusy.
///
/// On failure the error is in CPDFGEmailConverterErrorDomain. For CPDFGEmailConverterErrorPDF the userInfo
/// contains CPDFGEmailConverterPDFErrorKey (the HTML-to-PDF code); CPDFGEmailConverterDiagnosticsKey holds the
/// diagnostics reported by that operation, when there are any. The diagnostics property is not changed.

/**
 * @brief Writes the message as a PDF file.
 * @param output Local PDF destination. An existing file is replaced only on success.
 * @param properties PDF page settings; nil uses the defaults described for CPDFGEmailConverterOptions.pdfProperties.
 * @param completion Receives nil on success or an error on failure.
 */
- (void)writePDFToURL:(NSURL *)output properties:(nullable CPDFGHTMLConverterProperties *)properties
           completion:(void (^)(NSError * _Nullable))completion
    NS_SWIFT_NAME(writePDF(to:properties:completion:));
/**
 * @brief Returns the message as PDF data (up to 64 MiB).
 */
- (void)pdfDataWithProperties:(nullable CPDFGHTMLConverterProperties *)properties
                   completion:(void (^)(NSData * _Nullable, NSError * _Nullable))completion
    NS_SWIFT_NAME(pdfData(properties:completion:));
/**
 * @brief Returns the message as a ComPDFKit document without saving or reparsing it.
 * @discussion The document has no documentURL: save it with -writeToURL:isSaveFontSubset:.
 */
- (void)convertToDocumentWithProperties:(nullable CPDFGHTMLConverterProperties *)properties
                             completion:(void (^)(CPDFDocument * _Nullable, NSError * _Nullable))completion
    NS_SWIFT_NAME(convertToDocument(properties:completion:));
@end

NS_ASSUME_NONNULL_END
