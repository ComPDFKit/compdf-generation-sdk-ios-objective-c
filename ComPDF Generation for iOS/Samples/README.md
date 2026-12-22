# CPDFGeneration 2.0.0: Swift Samples for iOS / Mac Catalyst

## Run the Sample

1. Keep `Samples/` and `Lib/` at the same directory level. Open `Samples/iOS/GenerationDemo.xcodeproj` with Xcode 16 or later, and select the shared scheme `GenerationDemo`.
2. Select an iOS 15.0 or later simulator, iPhone, iPad, or **My Mac (Mac Catalyst)**. To debug on a physical device, choose your own signing team in Signing & Capabilities.
3. Both iOS and Mac Catalyst use `com.compdfkit.pdfviewer`, the same as PDFViewer-Swift. Installing apps with the same Bundle ID on one device may overwrite the existing app or cause the installation to fail. If you use a different identifier, use a license that matches it.
4. This repository does not include a license file. After launching the app, go to **Settings → SDK Information → Import iOS license** and import an iOS license XML that matches the Bundle ID (if you already have a license for PDFViewer-Swift, you can import the same file). The app saves the imported license and verifies it again on the next launch. The selected scenario still requires the corresponding Generation permission.

## Generate and Preview

Select a scenario or a quick preset, then tap **Generate PDF**. After generation, open **PDF details** to view the page count, file size, and extracted text.

| Scenario | Built-in Sample | License Requirement |
| --- | --- | --- |
| HTML to PDF | Tech Article; you can also import HTML | HTML |
| Template + JSON | Invoice JSON | HTML |
| Email to PDF | Business EML; for MSG, import a binary email file | EMAIL |
| Programmatic Layout | Delivery Report | LAYOUT |
| Canvas Drawing | Canvas Sample, which draws text, shapes, gradients, and links | Successful SDK license verification |

## Frameworks and Build

The project links and embeds `Lib/CPDFGeneration.xcframework` (2.0.0) and `Lib/ComPDFKit.xcframework` (3.4.0) using relative paths. If your app already integrates the same ComPDFKit, keep only one copy of the framework in the host app and do not embed it again. The sample does not depend on ComPDFKit_Tools. Fonts, font licenses, and artwork are included with the project.

To verify a Release simulator build, run the following from the top level of the release directory:

```sh
xcodebuild -project Samples/iOS/GenerationDemo.xcodeproj \
  -scheme GenerationDemo -configuration Release \
  -destination 'generic/platform=iOS Simulator' \
  -derivedDataPath /tmp/cpdfgeneration-ios-samples-dd \
  CODE_SIGNING_ALLOWED=NO build
```

To build for a physical device or Mac Catalyst, change the value of `-destination` to `'generic/platform=iOS'` or `'generic/platform=macOS,variant=Mac Catalyst'` respectively. This command only verifies compilation and linking. To run the app, import a license first (see step 4 above).
