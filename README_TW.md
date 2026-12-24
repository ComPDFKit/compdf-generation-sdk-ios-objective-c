![ComPDF Solutions](Images/ComPDF-Comprehensive%20PDF%20Solutions.png)

[English](README.md) | [繁體中文](README_TW.md) | [简体中文](README_CN.md)

# ComPDF Generation SDK for iOS

[ComPDF Generation SDK for iOS](https://www.compdf.com/zh-tw/ios?utm_source=github_generation-sdk-ios&utm_medium=referral&utm_campaign=github_generation-sdk-ios&ref_platform_id=github_compdf_tw) 是 KDAN 生態系的一部分，讓您可以直接在 iOS 裝置與 Mac Catalyst 上產生 PDF 文件，支援 HTML、帶 JSON 資料的 HTML 範本、郵件檔案（EML / MSG）以及程式化文件版面。

> - 如果您覺得 ComPDF Generation SDK for iOS 有幫助，歡迎在 GitHub 上給我們一個 ⭐ **Star**，幫助我們持續成長與改進。
> - 有任何問題或想法？歡迎加入我們的 [Discussions](https://github.com/ComPDFKit/compdf-generation-sdk-ios-objective-c/discussions) 參與討論。

本儲存庫包含 SDK 框架、API 參考文件與一個可直接執行的 Swift 範例專案，均位於 [`ComPDF Generation for iOS/`](./ComPDF%20Generation%20for%20iOS) 目錄下。

<p align="center">
  <a href="#為什麼選擇-compdf-generation-sdk-for-ios">為什麼選擇 ComPDF Generation SDK for iOS</a> •
  <a href="#功能特性">功能特性</a> •
  <a href="#環境需求">環境需求</a> •
  <a href="#安裝xcframework">安裝</a> •
  <a href="#初始化">初始化</a> •
  <a href="#基本用法">基本用法</a> •
  <a href="#執行範例專案">執行範例專案</a> •
  <a href="#免費試用與授權">免費試用與授權</a> •
  <a href="#技術支援">技術支援</a> •
  <a href="#更新日誌">更新日誌</a> •
  <a href="#授權">授權</a>
</p>

## 為什麼選擇 ComPDF Generation SDK for iOS

- **商業授權，無 AGPL 合規負擔**：建置閉源 iOS 應用程式與企業解決方案，無需承擔 AGPL 原始碼揭露義務。
- **HTML 範本與 JSON 資料產生**：使用結構化 JSON 資料填入 HTML 範本，產生個人化發票、報告等業務文件，無需在應用程式中自行拼接 HTML。
- **一個 SDK 完成產生與處理**：將 PDF 產生與 ComPDFKit 的合併、頁面組織、浮水印、加密、壓縮及文件資訊管理等功能結合，產生後無需再引入其他供應商。
- **適用於不同工作流程的產生方式**：支援從 HTML、帶 JSON 資料的 HTML 範本、郵件檔案（EML / MSG）產生 PDF，也可透過程式化版面 API 建立文件，並彈性設定頁面尺寸、頁邊距、字型、頁首、頁尾及頁碼。
- **支援裝置端產生，提供 30 天免費試用**：在 iOS 應用程式中評估真實的 PDF 產生效果後，再選擇合適的商業授權。

## 功能特性

### HTML 與範本產生

- 將 HTML 字串或本機 HTML 檔案轉換為 PDF 文件。
- 使用 JSON 資料動態填入 HTML 範本，並轉譯為 PDF。
- 設定頁面尺寸、頁邊距、基礎 URI 及字型。
- 加入獨立的 HTML 頁首與頁尾，支援頁碼、標題及日期，並可選擇略過封面頁。
- 從檔案、記憶體資料或目錄載入自訂字型。
- 根據 HTML 標題（H1–H6）產生 PDF 書籤。

### 郵件轉 PDF

- 將 EML 與 Outlook MSG 郵件檔案轉換為 PDF。
- 在產生的文件中包含郵件標頭、正文內容及附件清單。
- 為郵件輸出自訂頁面尺寸、頁邊距、頁首與頁尾。

### 版面產生

- 透過程式碼建置包含文字、段落、表格、清單、圖片、連結等元素的 PDF 文件。
- 控制區塊與行內版面、區域與頁面分隔，以及絕對定位。
- 套用可重複使用的樣式、外邊距、內距、框線、圓角、背景及字型。
- 自動分頁並重新排版內容，包括跨頁重複的表頭與表尾。
- 將 HTML 片段與透過程式碼建立的元素一起排版。
- 直接儲存至檔案、傳回記憶體資料，或匯出為 `CPDFDocument` 以便進一步處理。

### 座標繪製

- 在 PDF 頁面的指定座標位置繪製文字、圖片、路徑、漸層及連結。

## 環境需求

- Xcode 16 或更新版本
- iOS 15.0 或更新版本 / Mac Catalyst
- Swift 或 Objective-C
- 支援的架構：實機 `arm64`；模擬器與 Mac Catalyst `arm64`、`x86_64`

## 安裝（XCFramework）

1. 將 `ComPDF Generation for iOS/Lib/` 中的兩個框架複製到您的專案：

   - `CPDFGeneration.xcframework`（2.0.0）
   - `ComPDFKit.xcframework`（3.4.0）

2. 在 Target 的 **General → Frameworks, Libraries, and Embedded Content** 中加入這兩個框架，並選擇 **Embed & Sign**。

> 若您的應用程式已整合相同版本的 ComPDFKit，只需保留一份，請勿重複嵌入。

## 初始化

PDF 產生功能使用 ComPDFKit 的 License。在呼叫任何產生 API 之前，請先完成一次驗證（例如將 License XML 以 `license_key_ios.xml` 為名加入應用程式 Target）：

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

License 必須與應用程式的 Bundle ID 相符。前往 [ComPDF Portal](https://www.compdf.com/zh-tw/compdf-portal/signin?utm_source=github_generation-sdk-ios&utm_medium=referral&utm_campaign=github_generation-sdk-ios&ref_platform_id=github_compdf_tw) 註冊帳號並產生 30 天試用 License。

## 基本用法

> **注意：** HTML 與郵件轉換於背景執行，完成回呼也在背景佇列觸發，更新介面前請切換至主佇列。版面 API 為同步執行，請在背景執行緒中呼叫，並確保每個 `Document` 只在同一執行緒中使用，完成後務必關閉。

### 1. HTML 轉 PDF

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

若要直接在記憶體中取得結果，可使用 `HTMLConverter.pdf(html:properties:completion:)` 取得 `Data`，或使用 `HTMLConverter.convertToDocument(html:properties:completion:)` 取得 `CPDFDocument`。

### 2. HTML 範本 + JSON 轉 PDF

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

### 3. 郵件檔案（EML / MSG）轉 PDF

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

### 4. 程式化文件版面轉 PDF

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

### 5. 座標定位產生 PDF

PDF 座標系以點（point，`1 pt = 1/72 英吋`）為單位，原點 `(0, 0)` 位於頁面左下角。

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

## 執行範例專案

1. 複製本儲存庫：

   ```bash
   git clone https://github.com/ComPDFKit/compdf-generation-sdk-ios-objective-c.git
   cd compdf-generation-sdk-ios-objective-c
   ```

2. 使用 **Xcode** 開啟 `ComPDF Generation for iOS/Samples/iOS/GenerationDemo.xcodeproj`，執行 `GenerationDemo` Scheme。

3. 在應用程式的 **Settings → SDK Information → Import iOS license** 中匯入 ComPDF License。

詳細說明請參閱[範例指南](./ComPDF%20Generation%20for%20iOS/Samples/README.md)。

## 免費試用與授權

ComPDF Generation SDK for iOS 提供 **30 天免費試用**，方便您在自身的應用程式中評估其 PDF 產生能力。

開始使用：

1. [註冊帳號](https://www.compdf.com/zh-tw/compdf-portal/signin?utm_source=github_generation-sdk-ios&utm_medium=referral&utm_campaign=github_generation-sdk-ios&ref_platform_id=github_compdf_tw)，取得免費 License 並完成設定。
   ![ComPDF 取得試用 License](Images/ComPDF-Get-Trial-License.png)
2. 適合個人試用、功能驗證及工作流程測試。
3. 如需更多 API 呼叫額度、企業部署或商業合作，請聯絡[銷售團隊](https://www.compdf.com/zh-tw/contact-sales?utm_source=github_generation-sdk-ios&utm_medium=referral&utm_campaign=github_generation-sdk-ios&ref_platform_id=github_compdf_tw)。

這降低了使用門檻，讓您更容易在決定是否深入業務使用之前，測試真實的 PDF 產生效果。

## 技術支援

ComPDF 擁有專業的研發團隊，提供完善的技術文件與開發指南，並在您回報問題時快速回應。

- 詳細資訊請造訪[開發文件](https://www.compdf.com/guides/pdf-sdk/ios/overview?utm_source=github_generation-sdk-ios&utm_medium=referral&utm_campaign=github_generation-sdk-ios&ref_platform_id=github_compdf_tw)頁面。
- API 詳情請參閱本儲存庫附帶的 [API 參考文件](./ComPDF%20Generation%20for%20iOS/api_reference_generation_ios)。
- 如需技術協助，請聯絡[技術支援](https://www.compdf.com/zh-tw/support?utm_source=github_generation-sdk-ios&utm_medium=referral&utm_campaign=github_generation-sdk-ios&ref_platform_id=github_compdf_tw)。
- 如需客製化部署或取得準確報價，請聯絡我們的[銷售團隊](https://www.compdf.com/zh-tw/contact-sales?utm_source=github_generation-sdk-ios&utm_medium=referral&utm_campaign=github_generation-sdk-ios&ref_platform_id=github_compdf_tw)。

## 更新日誌

透過[更新日誌](./release_notes.txt)掌握最新改進。

## 授權

- 商業 SDK 授權：[`LICENSE`](./LICENSE)
- 第三方聲明：[`legal.txt`](./legal.txt)
