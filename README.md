# ComPDF Generation SDK for iOS

[ComPDF Generation SDK for iOS](https://www.compdf.com/ios) lets you generate PDF documents directly on iOS devices and Mac Catalyst from HTML, HTML templates with JSON data, email files (EML / MSG), and programmatic document layouts.

This repository includes the SDK frameworks, the API reference, and a runnable Swift sample project, all under [`ComPDF Generation for iOS/`](./ComPDF%20Generation%20for%20iOS).

## Requirements

- Xcode 16 or later
- iOS 15.0+ / Mac Catalyst
- Architectures: `arm64` devices; `arm64` and `x86_64` for Simulator and Mac Catalyst

## Installation

1. Copy both frameworks from `ComPDF Generation for iOS/Lib/` into your project:
   - `CPDFGeneration.xcframework` (2.0.0)
   - `ComPDFKit.xcframework` (3.4.0)
2. In your target's **General → Frameworks, Libraries, and Embedded Content**, add both and choose **Embed & Sign**.

If your app already integrates the same version of ComPDFKit, keep only one copy and do not embed it again.

## Initialization

PDF Generation reuses the ComPDFKit license, so verify ComPDFKit once before calling any generation API:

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

The license must match your app's Bundle ID. Apply for a **30-day free trial** at [ComPDF Pricing / Free Trial](https://www.compdf.com/pricing).

## Basic Usage

### 1. HTML to PDF

```swift
let html = "<html><body><h1>Hello ComPDF</h1><p>Generated from HTML.</p></body></html>"
let output = FileManager.default.temporaryDirectory.appendingPathComponent("hello.pdf")

let properties = HTMLConverterProperties()!
properties.pageSize = CGSize(width: 595, height: 842) // A4 in points
properties.setPageMargins(top: 32, right: 32, bottom: 32, left: 32)
properties.mediaType = .print

HTMLConverter.writePDF(html: html, to: output, properties: properties) { error in
    if let error { print(error) }
}
```

Use `HTMLConverter.pdf(html:properties:completion:)` to get the PDF as `Data`, or `convertToDocument(html:properties:completion:)` to get a `CPDFDocument`.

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

let options = EmailConverterOptions()
options.format = .EML // .MSG for Outlook files
options.includeHeaders = true
options.includeAttachmentList = true

EmailConverter.writePDF(file: emailFile, to: output, options: options) { error in
    if let error { print(error) }
}
```

### 4. Programmatic Layout to PDF

```swift
let output = FileManager.default.temporaryDirectory.appendingPathComponent("report.pdf")

let document = try Document(writer: PdfWriter(file: output), pageSize: PageSize.A4)
try document.setMargins(36, 36, 36, 36)

if let title = Paragraph("Quarterly Report"), let table = CPDFGeneration.Table(2) {
    _ = title.setFontSize(18).simulateBold().setMarginBottom(12)
    try document.add(title)

    _ = table.addHeaderCell("Item").addHeaderCell("Status")
    _ = table.addCell("HTML / Email / Layout").addCell("Ready")
    try document.add(table)
}

try document.close()
```

## Run the Sample App

1. Clone this repository:
   ```bash
   git clone https://github.com/ComPDFKit/compdf-generation-sdk-ios-objective-c.git
   ```
2. Open `ComPDF Generation for iOS/Samples/iOS/GenerationDemo.xcodeproj` in Xcode and run the `GenerationDemo` scheme.
3. Import your ComPDF license in **Settings → SDK Information → Import iOS license**.

See the [sample guide](./ComPDF%20Generation%20for%20iOS/Samples/README.md) for details.

## License & Support

- Commercial SDK License: [`LICENSE`](./LICENSE)
- Third-Party Notices: [`legal.txt`](./legal.txt)
- Changelog: [`release_notes.txt`](./release_notes.txt)
- API Reference: [`api_reference_generation_ios`](./ComPDF%20Generation%20for%20iOS/api_reference_generation_ios)
- Documentation & Support: [ComPDF Guides](https://www.compdf.com/guides/pdf-sdk/ios/overview) | [Technical Support](https://www.compdf.com/support) | `support@compdf.com`
