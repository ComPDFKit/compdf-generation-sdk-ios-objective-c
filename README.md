![ComPDF Solutions](Images/ComPDF-Comprehensive%20PDF%20Solutions.png)

[English](README.md) | [繁體中文](README_TW.md) | [简体中文](README_CN.md)

# ComPDF Generation SDK for iOS

Part of the KDAN ecosystem, [ComPDF Generation SDK for iOS](https://www.compdf.com/ios?utm_source=github_generation-sdk-ios&utm_medium=referral&utm_campaign=github_generation-sdk-ios&ref_platform_id=github_compdf_en) lets you generate PDF documents directly on iOS devices and Mac Catalyst from HTML, HTML templates with JSON data, email files (EML / MSG), and programmatic document layouts.

> - If you find ComPDF Generation SDK for iOS useful, please consider giving us a ⭐ **Star** on GitHub. It helps us grow and improve.
> - Got questions or ideas? Join the conversation in our [Discussions](https://github.com/ComPDFKit/compdf-generation-sdk-ios-objective-c/discussions).

This repository includes the SDK frameworks, the API reference, and a runnable Swift sample project, all under [`ComPDF Generation for iOS/`](./ComPDF%20Generation%20for%20iOS).

<p align="center">
  <a href="#why-choose-compdf-generation-sdk-for-ios">Why Choose ComPDF Generation SDK for iOS</a> •
  <a href="#capabilities">Capabilities</a> •
  <a href="#requirements">Requirements</a> •
  <a href="#installation-xcframework">Installation</a> •
  <a href="#initialization">Initialization</a> •
  <a href="#basic-usage">Basic Usage</a> •
  <a href="#run-the-sample-app">Run the Sample App</a> •
  <a href="#free-trial-and-license">Free Trial and License</a> •
  <a href="#support">Support</a> •
  <a href="#changelog">Changelog</a> •
  <a href="#license-and-third-party">License</a>
</p>

## Why Choose ComPDF Generation SDK for iOS

- **Commercially licensed, without AGPL obligations**: Build closed-source iOS apps and enterprise solutions without AGPL source-disclosure requirements.
- **HTML template and JSON data generation**: Fill HTML templates with structured JSON data to produce personalized invoices, reports, and other business documents without assembling HTML in your application.
- **One SDK for generation and processing**: Combine PDF generation with ComPDFKit capabilities such as merging, page organization, watermarks, encryption, compression, and document information management, without introducing a separate vendor after generation.
- **Generation options for different workflows**: Create PDFs from HTML, HTML templates with JSON, email files (EML / MSG), or a programmatic layout API, with flexible control over page size, margins, fonts, headers, footers, and page numbers.
- **On-device generation and a 30-day free trial**: Evaluate real PDF generation inside your own iOS application before choosing a commercial license.

## Capabilities

### HTML and Template-Based Generation

- Convert HTML strings or local HTML files into PDF documents.
- Dynamically fill HTML templates with JSON data and render them into PDFs.
- Configure page size, page margins, base URI, and fonts.
- Add independent HTML headers and footers with page numbers, titles, and dates, including the option to skip the cover page.
- Load custom fonts from files, in-memory data, or directories.
- Generate PDF bookmarks from HTML headings (H1–H6).

### Email to PDF

- Convert EML and Outlook MSG email files to PDF.
- Include email headers, body content, and attachment lists in the generated document.
- Customize page size, page margins, headers, and footers for email output.

### Layout-Based Generation

- Construct PDF documents programmatically with text, paragraphs, tables, lists, images, links, and other elements.
- Control block and inline layout, area and page breaks, and absolute positioning.
- Apply reusable styles, margins, padding, borders, rounded corners, backgrounds, and fonts.
- Automatically paginate and reflow content, including repeating table headers and footers across pages.
- Lay out HTML fragments together with programmatically created elements.
- Save output directly to a file, return it as in-memory data, or export it as a `CPDFDocument` for further processing.

### Coordinate-Based Generation

- Draw text, images, paths, gradients, and links at specified coordinates on PDF pages.

## Requirements

- Xcode 16 or later
- iOS 15.0 or later / Mac Catalyst
- Swift or Objective-C
- Supported architectures: `arm64` for devices; `arm64` and `x86_64` for Simulator and Mac Catalyst

## Installation (XCFramework)

1. Copy both frameworks from `ComPDF Generation for iOS/Lib/` into your project:

   - `CPDFGeneration.xcframework` (2.0.0)
   - `ComPDFKit.xcframework` (3.4.0)

2. In your target's **General → Frameworks, Libraries, and Embedded Content**, add both frameworks and choose **Embed & Sign**.

> If your app already integrates the same version of ComPDFKit, keep only one copy and do not embed it again.

## Initialization

PDF Generation uses the ComPDFKit license. Verify it once before calling any generation API (e.g. add your license XML to the app target as `license_key_ios.xml`):

```swift
import ComPDFKit
import CPDFGeneration

let licensePath = Bundle.main.path(forResource: "license_key_ios", ofType: "xml")!
CPDFKit.verify(withPath: licensePath) { code, message in
    guard code.rawValue == 200 else {
        print("License verification failed: \(code.rawValue)")
        return
    }
    // SDK is ready to use
    print("HTML: \(GenerationLicense.hasHTMLPermission())")
    print("Email: \(GenerationLicense.hasEmailPermission())")
    print("Layout: \(GenerationLicense.hasLayoutPermission())")
}
```

The license must match your app's Bundle ID. Sign up and generate a 30-day trial license at [ComPDF Portal](https://www.compdf.com/compdf-portal/signin?utm_source=github_generation-sdk-ios&utm_medium=referral&utm_campaign=github_generation-sdk-ios&ref_platform_id=github_compdf_en).

## Basic Usage

> **Note:** HTML and email conversions run in the background, and their completion handlers are called on a background queue. Switch to the main queue before updating UI. Layout APIs run synchronously, so call them on a background thread, keep each `Document` on one thread, and always close it when finished.

### 1. HTML to PDF

```swift
let html = "<html><body><h1>Hello ComPDF</h1><p>Generated from HTML.</p></body></html>"
let output = FileManager.default.temporaryDirectory.appendingPathComponent("hello.pdf")

let properties = HTMLConverterProperties()!
properties.pageSize = CGSize(width: 595, height: 842) // A4 in points
_ = properties.setPageMargins(top: 32, right: 32, bottom: 32, left: 32) // CSS pixels
properties.mediaType = .print

HTMLConverter.writePDF(html: html, to: output, properties: properties) { error in
    if let error { print(error) }
}
```

To get the result in memory instead, use `HTMLConverter.pdf(html:properties:completion:)` for `Data`, or `HTMLConverter.convertToDocument(html:properties:completion:)` for a `CPDFDocument`.

### 2. HTML Template + JSON to PDF

```swift
let template = "<html><body><h1>Invoice #{{ invoice_no }}</h1><p>Customer: {{ customer }}</p></body></html>"
let json = #"{"invoice_no": "INV-2026-001", "customer": "ComPDF Inc."}"#
let output = FileManager.default.temporaryDirectory.appendingPathComponent("invoice.pdf")

HTMLConverter.render(template: template, json: json) { rendered, error in
    guard let rendered else { print(error as Any); return }
    HTMLConverter.writePDF(html: rendered, to: output, properties: nil) { error in
        if let error { print(error) }
    }
}
```

### 3. Email (EML / MSG) to PDF

```swift
let emailFile = Bundle.main.url(forResource: "message", withExtension: "eml")!
let output = FileManager.default.temporaryDirectory.appendingPathComponent("email.pdf")

let pdfProperties = HTMLConverterProperties()!
_ = pdfProperties.setPageMargins(top: 24, right: 24, bottom: 24, left: 24)

let options = EmailConverterOptions()
options.format = .EML // Use .MSG for Outlook files
options.includeHeaders = true
options.includeAttachmentList = true
options.pdfProperties = pdfProperties

EmailConverter.writePDF(file: emailFile, to: output, options: options) { error in
    if let error { print(error) }
}
```

### 4. Programmatic Layout to PDF

```swift
let output = FileManager.default.temporaryDirectory.appendingPathComponent("report.pdf")

let document = try Document(writer: PdfWriter(file: output), pageSize: PageSize.A4)
try document.setMargins(36, 36, 36, 36)

if let title = Paragraph("Quarterly Report") {
    _ = title.setFontSize(18)
        .setFontColor(DeviceRgb(red: 26, green: 86, blue: 219))
        .simulateBold()
        .setMarginBottom(12)
    try document.add(title)
}

if let box = Div(), let note = Paragraph("Built programmatically with ComPDF Layout APIs."),
   let border = SolidBorder(color: DeviceRgb(red: 203, green: 213, blue: 225), width: 0.8),
   let radius = BorderRadius(6) {
    _ = box.setBackgroundColor(DeviceRgb(red: 248, green: 250, blue: 252))
        .setBorder(border)
        .setBorderRadius(radius)
        .setPaddings(10, 12, 10, 12)
        .setMarginBottom(12)
        .add(note)
    try document.add(box)
}

if let table = CPDFGeneration.Table(2) {
    _ = table.useAllAvailableWidth()
    _ = table.addHeaderCell("Item").addHeaderCell("Status")
    _ = table.addCell("HTML / Email / Layout").addCell("Ready")
    try document.add(table)
}

try document.close()
```

### 5. Coordinate-Based Positioning

PDF coordinates use points (`1 pt = 1/72 inch`) with the origin `(0, 0)` at the bottom-left corner of the page.

```swift
let output = FileManager.default.temporaryDirectory.appendingPathComponent("positioned.pdf")
let layout = try Document(writer: PdfWriter.forDocument(), pageSize: PageSize.A4)

// Place a block at fixed coordinates (page 1, left = 72pt, bottom = 700pt, width = 220pt)
if let block = Div(), let number = Paragraph("Invoice #INV-2026-001"), let date = Paragraph("Date: 2026-12-22"),
   let border = SolidBorder(color: DeviceRgb(red: 203, green: 213, blue: 225), width: 0.8) {
    _ = block.setFixedPosition(1, 72, 700, 220).setBorder(border).setPaddings(8, 10, 8, 10)
    _ = block.add(number.simulateBold()).add(date)
    try layout.add(block)
}

// Get a CPDFDocument without saving, then draw text at exact coordinates with the ComPDFKit Canvas API
let document = try layout.closeAndGetDocument()
if let canvas = document.createCanvas(0, .foreground), let font = canvas.standardFont("Helvetica-Bold") {
    let angle = Float.pi * 35 / 180
    _ = canvas.pushTransform(CPDFCanvasMatrix(a: cos(angle), b: sin(angle), c: -sin(angle), d: cos(angle), e: 297.5, f: 421))
    _ = canvas.drawTextLine("CONFIDENTIAL", font, 36, CPDFCanvasPoint(x: -140, y: 0),
                            CPDFCanvasColor(r: 0.8, g: 0.84, b: 0.88, a: 1))
    _ = canvas.popTransform()
    _ = canvas.commit()
    canvas.release()
    _ = document.closeCanvas(0)
}
_ = document.write(to: output, isSaveFontSubset: true)
```

## Run the Sample App

1. Clone this repository:

   ```bash
   git clone https://github.com/ComPDFKit/compdf-generation-sdk-ios-objective-c.git
   cd compdf-generation-sdk-ios-objective-c
   ```

2. Open `ComPDF Generation for iOS/Samples/iOS/GenerationDemo.xcodeproj` in **Xcode** and run the `GenerationDemo` scheme.

3. In the app, import your ComPDF license from **Settings → SDK Information → Import iOS license**.

See the [sample guide](./ComPDF%20Generation%20for%20iOS/Samples/README.md) for details.

## Free Trial and License

ComPDF Generation SDK for iOS offers a **30-day free trial** so you can evaluate its PDF generation capabilities in your own application.

To get started:

1. [Sign up](https://www.compdf.com/compdf-portal/signin?utm_source=github_generation-sdk-ios&utm_medium=referral&utm_campaign=github_generation-sdk-ios&ref_platform_id=github_compdf_en) to get your free License and configure it.
   ![ComPDF Get Trial License](Images/ComPDF-Get-Trial-License.png)
2. Suitable for individual trials, feature validation, and workflow testing.
3. If you need higher API assets, enterprise deployment, or commercial cooperation, please [contact the sales](https://www.compdf.com/contact-sales?utm_source=github_generation-sdk-ios&utm_medium=referral&utm_campaign=github_generation-sdk-ios&ref_platform_id=github_compdf_en).

This lowers the barrier to adoption and makes it easier to test real PDF generation before deciding whether to move into deeper business use.

## Support

ComPDF has a professional R&D team that provides comprehensive technical documentation and guides to help developers. You can also get a quick response from our support team when reporting issues.

- For detailed information, please visit our [Guides](https://www.compdf.com/guides/pdf-sdk/ios/overview?utm_source=github_generation-sdk-ios&utm_medium=referral&utm_campaign=github_generation-sdk-ios&ref_platform_id=github_compdf_en) page.
- For API details, see the [API reference](./ComPDF%20Generation%20for%20iOS/api_reference_generation_ios) included in this repository.
- For technical assistance, please reach out to [Technical Support](https://www.compdf.com/support?utm_source=github_generation-sdk-ios&utm_medium=referral&utm_campaign=github_generation-sdk-ios&ref_platform_id=github_compdf_en).
- For custom deployments or an accurate quote, please contact our [Sales Team](https://www.compdf.com/contact-sales?utm_source=github_generation-sdk-ios&utm_medium=referral&utm_campaign=github_generation-sdk-ios&ref_platform_id=github_compdf_en).

## Changelog

Stay updated with the latest improvements through our [release notes](./release_notes.txt).

## License and Third-Party

- Commercial SDK License: [`LICENSE`](./LICENSE)
- Third-Party Notices: [`legal.txt`](./legal.txt)
