//  Copyright © 2014-2026 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/// Process-wide permission queries for Generation output.
/// Generation reuses the host ComPDFKit license: authorize ComPDFKit through its normal flow;
/// this class does not initialize a license.
NS_SWIFT_NAME(GenerationLicense)
@interface CPDFGLicense : NSObject
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

/// Returns YES only when the host ComPDFKit PDF Core is initialized and has an available license,
/// the same condition the HTML and Layout PDF outputs require.
+ (BOOL)hasHTMLPermission NS_SWIFT_NAME(hasHTMLPermission());
/// Returns YES only when the host ComPDFKit PDF Core is initialized and has an available license:
/// the condition every Layout output path checks when a Document (CPDFGDocument) is created, whether from a
/// PdfWriter (initWithWriter:, initWithWriter:pageSize:) or a PdfDocument (initWithPdfDocument:,
/// initWithPdfDocument:pageSize:), for data, file and CPDFDocument writers alike. When this returns NO, those
/// initializers fail with CPDFGErrorDomain code 1 (CPDFGErrorLicense), the writer stays without output and an
/// existing target file is left unchanged. A nil argument or a writer already in use is reported before the
/// license check.
/// The host reports one license flag, so hasHTMLPermission, hasLayoutPermission and hasEmailPermission
/// currently always return the same value.
+ (BOOL)hasLayoutPermission NS_SWIFT_NAME(hasLayoutPermission());
/// Returns YES only when the host ComPDFKit PDF Core is initialized and has an available license:
/// the condition every EmailConverter entry checks, including the HTML-only ones (convertToHTML from a file or
/// Data) as well as writePDF, pdf and convertToDocument. When this returns NO, those entries complete with
/// CPDFGEmailConverterErrorDomain code -7 (CPDFGEmailConverterErrorLicense) and produce no output; invalid
/// arguments (-1) and reentrant calls (-14) are reported before the license check.
/// The host reports one license flag, so hasHTMLPermission, hasLayoutPermission and hasEmailPermission
/// currently always return the same value.
+ (BOOL)hasEmailPermission NS_SWIFT_NAME(hasEmailPermission());
/// Returns YES only when the host ComPDFKit PDF Core is initialized and has an available license.
/// The host reports a single license availability flag, so every permission identifier is
/// answered by that flag rather than by a per-module check.
+ (BOOL)hasPermission:(uint32_t)permission NS_SWIFT_NAME(hasPermission(_:));
/// Kept for source compatibility. Generation no longer initializes a license, so this does nothing.
+ (void)destroyAfterStoppingAllClients;
@end

NS_ASSUME_NONNULL_END
