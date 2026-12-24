![ComPDF Solutions](Images/ComPDF-Comprehensive%20PDF%20Solutions.png)

[English](README.md) | [繁體中文](README_TW.md) | [简体中文](README_CN.md)

# ComPDF Generation SDK for iOS

作为 KDAN 生态的一部分，[ComPDF Generation SDK for iOS](https://www.compdf.com/zh-cn/ios?utm_source=github_generation-sdk-ios&utm_medium=referral&utm_campaign=github_generation-sdk-ios&ref_platform_id=github_compdf_cn) 让你可以直接在 iOS 设备和 Mac Catalyst 上生成 PDF 文档，支持 HTML、带 JSON 数据的 HTML 模板、邮件文件（EML / MSG）以及程序化文档布局。

> - 如果你觉得 ComPDF Generation SDK for iOS 有帮助，欢迎在 GitHub 上给我们一个 ⭐ **Star**——这能帮助我们成长和改进！
> - 有问题或想法？欢迎加入我们的 [Discussions](https://github.com/ComPDFKit/compdf-generation-sdk-ios-objective-c/discussions) 参与讨论。

本仓库包含 SDK 框架、API 参考文档和一个可直接运行的 Swift 示例项目，均位于 [`ComPDF Generation for iOS/`](./ComPDF%20Generation%20for%20iOS) 目录下。

<p align="center">
  <a href="#为什么选择-compdf-generation-sdk-for-ios">为什么选择 ComPDF Generation SDK for iOS</a> •
  <a href="#功能特性">功能特性</a> •
  <a href="#环境要求">环境要求</a> •
  <a href="#安装xcframework">安装</a> •
  <a href="#初始化">初始化</a> •
  <a href="#基本用法">基本用法</a> •
  <a href="#运行示例项目">运行示例项目</a> •
  <a href="#免费试用与授权">免费试用与授权</a> •
  <a href="#支持">支持</a> •
  <a href="#更新日志">更新日志</a> •
  <a href="#授权">授权</a>
</p>

## 为什么选择 ComPDF Generation SDK for iOS

- **商业授权，无 AGPL 合规负担**：构建闭源 iOS 应用和企业解决方案，无需承担 AGPL 源码披露义务。
- **HTML 模板与 JSON 数据生成**：使用结构化 JSON 数据填充 HTML 模板，生成个性化发票、报告等业务文档，无需在应用中自行拼接 HTML。
- **一个 SDK 完成生成与处理**：将 PDF 生成与 ComPDFKit 的合并、页面组织、水印、加密、压缩和文档信息管理等功能结合，生成后无需再引入其他供应商。
- **适用于不同工作流的生成方式**：支持从 HTML、带 JSON 数据的 HTML 模板、邮件文件（EML / MSG）生成 PDF，也可通过程序化布局 API 创建文档，并灵活设置页面尺寸、页边距、字体、页眉、页脚和页码。
- **支持设备端生成，提供 30 天免费试用**：在 iOS 应用中评估真实的 PDF 生成效果后，再选择合适的商业授权。

## 功能特性

### HTML 与模板生成

- 将 HTML 字符串或本地 HTML 文件转换为 PDF 文档。
- 使用 JSON 数据动态填充 HTML 模板，并渲染为 PDF。
- 配置页面尺寸、页边距、基础 URI 和字体。
- 添加独立的 HTML 页眉和页脚，支持页码、标题和日期，并可选择跳过封面页。
- 从文件、内存数据或目录加载自定义字体。
- 根据 HTML 标题（H1–H6）生成 PDF 书签。

### 邮件转 PDF

- 将 EML 和 Outlook MSG 邮件文件转换为 PDF。
- 在生成的文档中包含邮件头信息、正文内容和附件列表。
- 为邮件输出自定义页面尺寸、页边距、页眉和页脚。

### 布局生成

- 通过代码构建包含文本、段落、表格、列表、图片、链接等元素的 PDF 文档。
- 控制块级和行内布局、区域与页面分隔，以及绝对定位。
- 应用可复用样式、外边距、内边距、边框、圆角、背景和字体。
- 自动分页并重新排版内容，包括跨页重复的表头和表脚。
- 将 HTML 片段与通过代码创建的元素一起排版。
- 直接保存到文件、返回内存数据，或导出为 `CPDFDocument` 以便进一步处理。

### 坐标绘制

- 在 PDF 页面的指定坐标位置绘制文本、图片、路径、渐变和链接。

## 环境要求

- Xcode 16 或更高版本
- iOS 15.0 或更高版本 / Mac Catalyst
- Swift 或 Objective-C
- 支持的架构：真机 `arm64`；模拟器和 Mac Catalyst `arm64`、`x86_64`

## 安装（XCFramework）

1. 将 `ComPDF Generation for iOS/Lib/` 中的两个框架复制到你的项目：

   - `CPDFGeneration.xcframework`（2.0.0）
   - `ComPDFKit.xcframework`（3.4.0）

2. 在 Target 的 **General → Frameworks, Libraries, and Embedded Content** 中添加这两个框架，并选择 **Embed & Sign**。

> 如果你的应用已集成相同版本的 ComPDFKit，只需保留一份，不要重复嵌入。

## 初始化

PDF 生成功能使用 ComPDFKit 的 License。在调用任何生成接口前，先完成一次验证（例如将 License XML 以 `license_key_ios.xml` 为名添加到应用 Target）：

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

License 必须与应用的 Bundle ID 匹配。前往 [ComPDF Portal](https://www.compdf.com/zh-cn/compdf-portal/signin?utm_source=github_generation-sdk-ios&utm_medium=referral&utm_campaign=github_generation-sdk-ios&ref_platform_id=github_compdf_cn) 注册账号并生成 30 天试用 License。

## 基本用法

> **注意：** HTML 和邮件转换在后台执行，完成回调也在后台队列触发，更新界面前请切换到主队列。布局接口为同步执行，请在后台线程中调用，并确保每个 `Document` 只在同一线程中使用，完成后务必关闭。

### 1. HTML 转 PDF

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

如需直接在内存中获取结果，可使用 `HTMLConverter.pdf(html:properties:completion:)` 得到 `Data`，或使用 `HTMLConverter.convertToDocument(html:properties:completion:)` 得到 `CPDFDocument`。

### 2. HTML 模板 + JSON 转 PDF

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

### 3. 邮件文件（EML / MSG）转 PDF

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

### 4. 程序化文档布局转 PDF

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

### 5. 坐标定位生成 PDF

PDF 坐标系以点（point，`1 pt = 1/72 英寸`）为单位，原点 `(0, 0)` 位于页面左下角。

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

## 运行示例项目

1. 克隆本仓库：

   ```bash
   git clone https://github.com/ComPDFKit/compdf-generation-sdk-ios-objective-c.git
   cd compdf-generation-sdk-ios-objective-c
   ```

2. 使用 **Xcode** 打开 `ComPDF Generation for iOS/Samples/iOS/GenerationDemo.xcodeproj`，运行 `GenerationDemo` Scheme。

3. 在应用的 **Settings → SDK Information → Import iOS license** 中导入 ComPDF License。

详细说明请参阅[示例指南](./ComPDF%20Generation%20for%20iOS/Samples/README.md)。

## 免费试用与授权

ComPDF Generation SDK for iOS 提供 **30 天免费试用**，方便你在自己的应用中评估其 PDF 生成能力。

开始使用：

1. [注册账号](https://www.compdf.com/zh-cn/compdf-portal/signin?utm_source=github_generation-sdk-ios&utm_medium=referral&utm_campaign=github_generation-sdk-ios&ref_platform_id=github_compdf_cn)，获取免费 License 并完成配置。
   ![ComPDF 获取试用 License](Images/ComPDF-Get-Trial-License.png)
2. 适合个人试用、功能验证和工作流测试。
3. 如需更多 API 调用额度、企业部署或商业合作，请联系[销售团队](https://www.compdf.com/zh-cn/contact-sales?utm_source=github_generation-sdk-ios&utm_medium=referral&utm_campaign=github_generation-sdk-ios&ref_platform_id=github_compdf_cn)。

这降低了使用门槛，让你更容易在决定是否深入业务使用之前，测试真实的 PDF 生成效果。

## 支持

ComPDF 拥有专业的研发团队，提供完善的技术文档和开发指南，并在你反馈问题时快速响应。

- 详细文档请访问[开发文档](https://www.compdf.com/zh-cn/guides/pdf-sdk/ios/overview?utm_source=github_generation-sdk-ios&utm_medium=referral&utm_campaign=github_generation-sdk-ios&ref_platform_id=github_compdf_cn)页面。
- 接口详情请查看本仓库附带的 [API 参考文档](./ComPDF%20Generation%20for%20iOS/api_reference_generation_ios)。
- 如需技术支持，请联系[技术支持](https://www.compdf.com/zh-cn/support?utm_source=github_generation-sdk-ios&utm_medium=referral&utm_campaign=github_generation-sdk-ios&ref_platform_id=github_compdf_cn)。
- 如需定制部署或获取准确报价，请联系我们的[销售团队](https://www.compdf.com/zh-cn/contact-sales?utm_source=github_generation-sdk-ios&utm_medium=referral&utm_campaign=github_generation-sdk-ios&ref_platform_id=github_compdf_cn)。

## 更新日志

通过[更新日志](./release_notes.txt)了解最新改进。

## 授权

- 商业 SDK 授权：[`LICENSE`](./LICENSE)
- 第三方声明：[`legal.txt`](./legal.txt)
