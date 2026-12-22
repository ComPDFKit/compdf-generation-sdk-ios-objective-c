//  Copyright © 2014-2026 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class CPDFGHTMLConverterProperties;

/// Error domain for email conversion and export.
FOUNDATION_EXPORT NSErrorDomain const CPDFGEmailConverterErrorDomain;
/// NSNumber with the underlying HTML-to-PDF code (CPDFGHTMLConverterErrorDomain values) when the PDF stage failed.
FOUNDATION_EXPORT NSErrorUserInfoKey const CPDFGEmailConverterPDFErrorKey;
/// NSArray<CPDFGEmailDiagnostic *> reported by the parser for a failed conversion, when available.
FOUNDATION_EXPORT NSErrorUserInfoKey const CPDFGEmailConverterDiagnosticsKey;

/// Codes in CPDFGEmailConverterErrorDomain. The negative values match the native CEmailStatus.
typedef NS_ERROR_ENUM(CPDFGEmailConverterErrorDomain, CPDFGEmailConverterError) {
    CPDFGEmailConverterErrorInvalidParameter = -1,
    CPDFGEmailConverterErrorRead = -2,
    CPDFGEmailConverterErrorParse = -3,
    CPDFGEmailConverterErrorHTML = -4,
    CPDFGEmailConverterErrorWrite = -5,
    CPDFGEmailConverterErrorPDF = -6,
    /// The host ComPDFKit is not initialized or has no usable license.
    CPDFGEmailConverterErrorLicense = -7,
    CPDFGEmailConverterErrorLimit = -8,
    CPDFGEmailConverterErrorCancelled = -9,
    CPDFGEmailConverterErrorOutOfMemory = -10,
    CPDFGEmailConverterErrorInternal = -11,
    /// Called again from inside a conversion callback on the same thread.
    CPDFGEmailConverterErrorBusy = -14,
} NS_SWIFT_NAME(EmailConverterError);

/// Input container format.
typedef NS_ENUM(NSInteger, CPDFGEmailFormat) {
    /// An Outlook (CFB) signature selects MSG; anything else is parsed as EML.
    CPDFGEmailFormatAuto = 0,
    CPDFGEmailFormatEML = 1,
    CPDFGEmailFormatMSG = 2,
} NS_SWIFT_NAME(EmailFormat);

/// Returns YES to cancel. It is checked between conversion phases and during native I/O, not inside
/// a parser or layout step, so it is not a hard time limit. Called on the conversion thread; it must
/// not start another email or HTML conversion.
typedef BOOL (^CPDFGEmailCancellationHandler)(void) NS_SWIFT_NAME(EmailCancellationHandler);

/// Email conversion settings. Each conversion captures a copy at submission; later edits do not
/// affect it.
NS_SWIFT_NAME(EmailConverterOptions)
@interface CPDFGEmailConverterOptions : NSObject <NSCopying>
/// Defaults to CPDFGEmailFormatAuto.
@property (nonatomic) CPDFGEmailFormat format;
/// Shows the From/To/Cc/Date/Subject header block. Defaults to YES.
@property (nonatomic) BOOL includeHeaders;
/// Shows Bcc recipients in the header block. Defaults to NO.
@property (nonatomic) BOOL includeBcc;
/// Lists attachments after the body (HTML and PDF). Defaults to YES.
@property (nonatomic) BOOL includeAttachmentList;
/// Lets exportHTML write attachment files under attachments/. Defaults to YES. Attachment bytes remain
/// available in the result either way. PDF output never embeds attachments or converts them to pages.
@property (nonatomic) BOOL exportAttachments;
/// Inlines body resources (for example cid: images) as data URIs in the HTML instead of relative
/// paths. Defaults to NO.
@property (nonatomic) BOOL inlineResources;
/// Opt-in bounded recovery for malformed EML; recovery steps are reported as diagnostics.
/// Defaults to NO (strict).
@property (nonatomic) BOOL recoverMalformedEML;
/// Input size budget in bytes. Defaults to 100 MiB. Zero is a real zero limit.
@property (nonatomic) uint64_t maxInputBytes;
/// Cumulative decoded size budget in bytes. Defaults to 256 MiB. Zero is a real zero limit.
@property (nonatomic) uint64_t maxDecodedBytes;
/// Generated HTML size budget in bytes. Defaults to 64 MiB. Zero is a real zero limit.
@property (nonatomic) uint64_t maxHTMLBytes;
/// PDF page settings (page size, margins, fonts, outline, media type). Nil uses A4 with repeating
/// margins of 32 CSS px top/bottom and 40 CSS px left/right; supplied properties keep their own
/// margins, including zero. The email's private resource directory replaces any base URI.
/// Ignored by HTML-only conversion.
@property (nullable, nonatomic, strong) CPDFGHTMLConverterProperties *pdfProperties;
/// Optional cancellation check; see CPDFGEmailCancellationHandler.
@property (nullable, nonatomic, copy) CPDFGEmailCancellationHandler cancellationHandler;
@end

NS_ASSUME_NONNULL_END
