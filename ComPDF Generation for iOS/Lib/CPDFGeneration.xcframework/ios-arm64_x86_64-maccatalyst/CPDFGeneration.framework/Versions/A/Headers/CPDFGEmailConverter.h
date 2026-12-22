//  Copyright © 2014-2026 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.

#import <Foundation/Foundation.h>
#import <CPDFGeneration/CPDFGEmailConverterOptions.h>
#import <CPDFGeneration/CPDFGEmailConversionResult.h>
#import <ComPDFKit/CPDFDocument.h>

NS_ASSUME_NONNULL_BEGIN

/// Converts EML or Outlook MSG messages to HTML or PDF.
///
/// Every entry point requires the host ComPDFKit to be initialized with a usable license (checked through
/// PSO_Core_RuntimeState) and otherwise fails with CPDFGEmailConverterErrorLicense without producing output.
/// PDF output is drawn by the host PDF Core (no standalone backend); Core calls are serialized through the
/// host CTaskQueueManager and the trial watermark, if any, is Core's.
///
/// The PDF contains the message and optionally its attachment list; attachments are not embedded or
/// converted to pages, and attachment download links are omitted.
///
/// Completion runs on a background concurrent queue. HTML conversions may run concurrently; PDF conversions
/// are serialized. Calling an entry point from the cancellation handler fails synchronously with
/// CPDFGEmailConverterErrorBusy. Native parsing and PDF output run on internal threads with a large stack,
/// so the cancellation handler is called on such a thread.
NS_SWIFT_NAME(EmailConverter)
@interface CPDFGEmailConverter : NSObject
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

/**
 * @brief Parses a local EML/MSG file into HTML, resources, attachments and diagnostics.
 * @param file Local file URL.
 * @param options Optional settings; nil uses the defaults.
 * @param completion Receives the result or nil and an error.
 */
+ (void)convertToHTMLFromFile:(NSURL *)file options:(nullable CPDFGEmailConverterOptions *)options
                   completion:(void (^)(CPDFGEmailConversionResult * _Nullable, NSError * _Nullable))completion
    NS_SWIFT_NAME(convertToHTML(file:options:completion:));
/**
 * @brief Parses EML/MSG bytes into HTML; see convertToHTMLFromFile.
 */
+ (void)convertToHTMLFromData:(NSData *)data options:(nullable CPDFGEmailConverterOptions *)options
                   completion:(void (^)(CPDFGEmailConversionResult * _Nullable, NSError * _Nullable))completion
    NS_SWIFT_NAME(convertToHTML(data:options:completion:));

/**
 * @brief Converts a local EML/MSG file to a PDF file.
 * @param file Local file URL.
 * @param output Local PDF destination. An existing file is replaced only on success.
 * @param options Optional settings, including pdfProperties.
 * @param completion Receives nil on success or an error on failure.
 */
+ (void)writePDFFromFile:(NSURL *)file to:(NSURL *)output options:(nullable CPDFGEmailConverterOptions *)options
              completion:(void (^)(NSError * _Nullable))completion
    NS_SWIFT_NAME(writePDF(file:to:options:completion:));
/**
 * @brief Converts EML/MSG bytes to a PDF file; see writePDFFromFile.
 */
+ (void)writePDFFromData:(NSData *)data to:(NSURL *)output options:(nullable CPDFGEmailConverterOptions *)options
              completion:(void (^)(NSError * _Nullable))completion
    NS_SWIFT_NAME(writePDF(data:to:options:completion:));

/**
 * @brief Converts a local EML/MSG file to PDF data (up to 64 MiB).
 */
+ (void)pdfFromFile:(NSURL *)file options:(nullable CPDFGEmailConverterOptions *)options
         completion:(void (^)(NSData * _Nullable, NSError * _Nullable))completion
    NS_SWIFT_NAME(pdf(file:options:completion:));
/**
 * @brief Converts EML/MSG bytes to PDF data (up to 64 MiB).
 */
+ (void)pdfFromData:(NSData *)data options:(nullable CPDFGEmailConverterOptions *)options
         completion:(void (^)(NSData * _Nullable, NSError * _Nullable))completion
    NS_SWIFT_NAME(pdf(data:options:completion:));

/**
 * @brief Converts a local EML/MSG file directly into a ComPDFKit document.
 * @discussion The PDF Core document is handed over to the returned CPDFDocument; nothing is saved or reparsed.
 * The document has no documentURL: save it with -writeToURL:isSaveFontSubset:.
 */
+ (void)convertToDocumentFromFile:(NSURL *)file options:(nullable CPDFGEmailConverterOptions *)options
                       completion:(void (^)(CPDFDocument * _Nullable, NSError * _Nullable))completion
    NS_SWIFT_NAME(convertToDocument(file:options:completion:));
/**
 * @brief Converts EML/MSG bytes directly into a ComPDFKit document; see convertToDocumentFromFile.
 */
+ (void)convertToDocumentFromData:(NSData *)data options:(nullable CPDFGEmailConverterOptions *)options
                       completion:(void (^)(CPDFDocument * _Nullable, NSError * _Nullable))completion
    NS_SWIFT_NAME(convertToDocument(data:options:completion:));
@end

NS_ASSUME_NONNULL_END
