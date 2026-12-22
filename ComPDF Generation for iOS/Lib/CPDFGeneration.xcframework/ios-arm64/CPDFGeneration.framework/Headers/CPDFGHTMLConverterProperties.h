//  Copyright © 2014-2026 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.

#import <CoreGraphics/CoreGraphics.h>
#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class CPDFGFontProvider;

/// CSS media mode used to select matching rules.
typedef NS_ENUM(NSInteger, CPDFGHTMLMediaType) {
    CPDFGHTMLMediaTypePrint,
    CPDFGHTMLMediaTypeScreen,
} NS_SWIFT_NAME(HTMLMediaType);

/// Resource category supplied to the custom loader.
typedef NS_ENUM(NSInteger, CPDFGHTMLResourceType) {
    CPDFGHTMLResourceTypeStylesheet,
    CPDFGHTMLResourceTypeImage,
    CPDFGHTMLResourceTypeFont,
} NS_SWIFT_NAME(HTMLResourceType);

/// A synchronous loader called on the conversion thread with an already resolved URL string.
/// Return nil if a resource is missing. The converter continues without it.
/// Do not mutate the returned data or recursively invoke conversion from the loader.
/// Captured state must be safe to use on the conversion thread.
/// The loader runs while the SDK's engine lock (the ComPDFKit task queue) is held: do not call
/// ComPDFKit APIs from it, and do not synchronously wait on the main thread (for example
/// dispatch_sync to the main queue), which may be blocked on that lock or on this conversion.
/// Consume the resource URL as input, not as authorization to access that file or network location.
typedef NSData * _Nullable (^CPDFGHTMLResourceLoader)(NSString *url, CPDFGHTMLResourceType type)
    NS_SWIFT_NAME(HTMLResourceLoader);

/// HTML converter configuration. In-flight conversions do not observe subsequent edits.
NS_SWIFT_NAME(HTMLConverterProperties)
@interface CPDFGHTMLConverterProperties : NSObject
/// Returns nil if the native configuration could not be allocated.
- (nullable instancetype)init;

/// Resource root for the default loader. Nil clears it. The default loader reads only local
/// files within the root (the working directory if unspecified) and does not fetch remote URLs.
/// When unset, conversion from a file uses the input file directory.
@property (nullable, nonatomic, copy) NSString *baseURI;

/// Output size in whole PDF points. Defaults to A4 (595 x 842).
/// Nonpositive, fractional, nonfinite or out-of-range dimensions invalidate the configuration
/// for conversion; assigning a valid size restores it.
@property (nonatomic) CGSize pageSize;

/// Sets nonnegative margins in whole CSS pixels. Explicit CSS @page margins take precedence.
/// Returns NO and keeps the previous margins if a value is invalid.
- (BOOL)setPageMarginsWithTop:(NSInteger)top right:(NSInteger)right
                       bottom:(NSInteger)bottom left:(NSInteger)left
    NS_SWIFT_NAME(setPageMargins(top:right:bottom:left:));
/// Margins from the last successful setPageMargins call, in CSS pixels. Default 0 (the native default).
/// These report the configuration only; CSS @page margins in the document still take precedence.
@property (nonatomic, readonly) NSInteger pageMarginTop;
@property (nonatomic, readonly) NSInteger pageMarginRight;
@property (nonatomic, readonly) NSInteger pageMarginBottom;
@property (nonatomic, readonly) NSInteger pageMarginLeft;

/// Configures the template bands and optional template variables. Empty templates use the native
/// defaults; use <div></div> to suppress a band. The skip counts must be nonnegative.
/// Returns NO and keeps the previous options if a value is invalid.
/// The base URI applies to template resources; title, URL, and date are template values.
/// skipLeadingTemplatePages omits bands on initial pages; skipLeadingNumberedPages controls
/// how many initial pages are excluded from page numbering.
- (BOOL)setHeaderFooterDisplayed:(BOOL)display
                  headerTemplate:(nullable NSString *)headerTemplate
                  footerTemplate:(nullable NSString *)footerTemplate
                          baseURI:(nullable NSString *)baseURI
                            title:(nullable NSString *)title
                              url:(nullable NSString *)url
                             date:(nullable NSString *)date
         skipLeadingTemplatePages:(NSInteger)skipLeadingTemplatePages
         skipLeadingNumberedPages:(NSInteger)skipLeadingNumberedPages
    NS_SWIFT_NAME(setHeaderFooter(display:headerTemplate:footerTemplate:baseURI:title:url:date:skipLeadingTemplatePages:skipLeadingNumberedPages:));
/// Values from the last successful setHeaderFooter call (the native defaults before one: not displayed,
/// nil strings, zero skip counts). Nil and empty strings are equivalent and read back as nil.
@property (nonatomic, readonly) BOOL displayHeaderFooter;
@property (nullable, nonatomic, readonly, copy) NSString *headerTemplate;
@property (nullable, nonatomic, readonly, copy) NSString *footerTemplate;
@property (nullable, nonatomic, readonly, copy) NSString *headerFooterBaseURI;
@property (nullable, nonatomic, readonly, copy) NSString *headerFooterTitle;
@property (nullable, nonatomic, readonly, copy) NSString *headerFooterURL;
@property (nullable, nonatomic, readonly, copy) NSString *headerFooterDate;
@property (nonatomic, readonly) NSInteger skipLeadingTemplatePages;
@property (nonatomic, readonly) NSInteger skipLeadingNumberedPages;

/// Generates nested bookmarks from H1–H6 headings. Defaults to NO.
@property (nonatomic) BOOL generateDocumentOutline;
/// Selects CSS media rules. Defaults to print; unknown values are ignored.
@property (nonatomic) CPDFGHTMLMediaType mediaType;

/// Overrides the HTML charset label; a byte-order mark still takes precedence.
/// Nil or empty restores detection. An invalid label returns NO and leaves the previous value.
- (BOOL)setCharset:(nullable NSString *)charset;
/// The charset label from the last successful setCharset call as passed (case preserved), or nil when
/// detection is in effect (the default).
@property (nullable, nonatomic, readonly, copy) NSString *charset;

/// Additional reusable fonts, captured when a conversion is submitted. Legacy addFont methods
/// append local fonts without modifying this provider. Its default family is Layout-only.
/// Assigning nil detaches the provider; removeAllFonts clears both sources on this configuration.
@property (nullable, nonatomic, strong) CPDFGFontProvider *fontProvider;

/// Loads a TTF, OTF or TTC font. Its bytes are captured now, not at conversion time.
/// Returns NO if the path is invalid, the file cannot be read, or registration fails.
- (BOOL)addFontFromFile:(NSString *)path NS_SWIFT_NAME(addFont(file:));
/// Registers TTF, OTF or TTC bytes with the native provider. Returns NO for empty data or
/// if the provider rejects the input. Registration does not guarantee a renderable font.
- (BOOL)addFontFromData:(NSData *)data NS_SWIFT_NAME(addFont(data:));
/// Number of fonts reported by the native provider (not the number of input files).
@property (nonatomic, readonly) NSUInteger fontCount;
/// Clears local registrations and detaches the shared provider without modifying it.
- (void)removeAllFonts;

/// Replaces default resource access entirely for stylesheets, images and fonts. The loader is
/// responsible for enforcing any file/network policy. Data URIs bypass it. Nil restores defaults.
@property (nullable, nonatomic, copy) CPDFGHTMLResourceLoader resourceLoader;
@end

NS_ASSUME_NONNULL_END
