import CPDFGeneration
import Foundation
import PDFKit
import UIKit

enum Scenario: String, CaseIterable, Identifiable {
    case html, template, email, layout, canvas
    var id: String { rawValue }
    var title: String {
        switch self {
        case .html: return "HTML to PDF"
        case .template: return "Template + JSON"
        case .email: return "Email to PDF"
        case .layout: return "Programmatic Layout"
        case .canvas: return "Canvas Drawing"
        }
    }
    var preset: String {
        switch self {
        case .html: return "Tech Article"
        case .template: return "Invoice JSON"
        case .email: return "Business EML"
        case .layout: return "Delivery Report"
        case .canvas: return "Canvas Sample"
        }
    }
    var api: String {
        switch self {
        case .html: return "HTMLConverter.pdf"
        case .template: return "HTMLConverter.render"
        case .email: return "EmailConverter.pdf"
        case .layout: return "Document"
        case .canvas: return "CPDFCanvasDocument"
        }
    }
    var subtitle: String {
        switch self {
        case .html: return "Webpages, CSS @media\n& Headers"
        case .template: return "Dynamic invoices\n& reports"
        case .email: return "EML & MSG with\nattachments"
        case .layout: return "Paragraphs &\ntables"
        case .canvas: return "Coordinate drawing"
        }
    }
    var presets: [String] {
        switch self {
        case .html: return [preset, "Product page", "Custom"]
        case .email: return [preset, "Newsletter", "Plain text"]
        default: return [preset]
        }
    }
}

enum Paper: String, CaseIterable {
    case a4 = "A4", letter = "US Letter", legal = "US Legal"
    var size: CGSize {
        switch self {
        case .a4: return CGSize(width: 595, height: 842)
        case .letter: return CGSize(width: 612, height: 792)
        case .legal: return CGSize(width: 612, height: 1008)
        }
    }
}

struct SampleOptions {
    static let article = """
    <article>
      <h1>CSS for print</h1>
      <p>Print styles turn a web page
         into a readable document.</p>
      <section class="example">
        <pre>@media print {
      nav, footer { display: none; }
      body { font-size: 11pt; }
      figure { break-inside: avoid; }
    }</pre>
        <h2>Choose what to print</h2>
        <p>Hide navigation and interactive controls. Keep captions with their figures so the reader can follow the example without turning the page.</p>
        <h2>Set the page size</h2>
        <p>Use the @page rule to choose a paper size. Leave room for the header and page number in the margins.</p>
      </section>
      <h1>Page breaks</h1>
      <p>Keep a heading and its first paragraph together.</p>
      <p>Use break-after: avoid on section headings.</p>
    </article>
    """
    static let businessEmail = """
    From: Taylor Chen <taylor@example.com>
    To: Alex Lee <alex@example.com>
    Subject: Project handoff
    MIME-Version: 1.0
    Content-Type: multipart/mixed; boundary="sample-boundary"

    --sample-boundary
    Content-Type: text/plain; charset=UTF-8

    Hi Alex,

    Your delivery is scheduled for Thursday, 10:00–12:00. Please use the north entrance.

    Thanks,
    Taylor
    --sample-boundary
    Content-Type: text/plain; name="handoff.txt"
    Content-Disposition: attachment; filename="handoff.txt"

    Leave a copy with reception.
    --sample-boundary--
    """
    var author = ""
    var presetIndex = 0
    var html = article
    var template = "Invoice {{number}}\n\nBill to: {{customer}}\nService: {{service}}\nTotal: {{total}}\n\nThank you for your business."
    var json = "{\n  \"number\": \"INV-1042\",\n  \"customer\": \"Northwind Studio\",\n  \"service\": \"Document design\",\n  \"total\": \"$480.00\"\n}"
    var media = "PRINT"
    var paper = Paper.a4
    var margin = 42.0
    var htmlMarginCSSPixels = 32.0
    var emailMarginCSSPixels = 24.0
    var landscape = false
    var headerFooter = false
    var outline = false
    var emailType = "EML"
    var email = businessEmail
    var emailBytes: Data?
    var emailHeaders = true
    var emailAttachments = true
    var emailRecovery = false
    var diagnostics = true
    var importedName: String?
    var layoutRows = 16
    var layoutTitle = "Delivery Report"
}

struct PDFResult: Identifiable {
    let url: URL
    let pageCount: Int
    let fileSize: Int
    let paper: String
    let scenario: Scenario
    let author: String?
    let elapsedMS: Int
    let extractedText: String
    let attachmentNames: [String]
    let diagnostics: [String]
    let emailWarnings: Bool?
    let attachmentNote: String?
    var id: URL { url }
}

struct DemoError: LocalizedError {
    let errorDescription: String?
    init(_ message: String) { errorDescription = message }
}

enum SamplePDF {
    private static func convert<T>(_ start: (@escaping (T?, Error?) -> Void) -> Void) async throws -> T {
        try await withCheckedThrowingContinuation { continuation in
            start { value, error in
                if let error = error { continuation.resume(throwing: error) }
                else if let value = value { continuation.resume(returning: value) }
                else { continuation.resume(throwing: DemoError("No SDK output.")) }
            }
        }
    }

    static func generate(_ scenario: Scenario, _ options: SampleOptions) async throws -> PDFResult {
        let start = ProcessInfo.processInfo.systemUptime
        let paper = options.paper.size
        let size = options.landscape ? CGSize(width: paper.height, height: paper.width) : paper
        var bytes: Data
        var attachments = [String]()
        var diagnostics = [String]()
        var warnings: Bool?
        if scenario == .canvas {
            let drawing = FileManager.default.temporaryDirectory.appendingPathComponent("canvas-drawing-\(UUID().uuidString).pdf")
            defer { try? FileManager.default.removeItem(at: drawing) }
            try CanvasSample.createPDF(at: drawing)
            bytes = try Data(contentsOf: drawing)
        } else if scenario == .layout {
            bytes = try layout(options, size: size)
        } else {
            guard let properties = HTMLConverterProperties() else { throw DemoError("Cannot create PDF settings.") }
            properties.pageSize = size
            properties.mediaType = options.media == "SCREEN" ? .screen : .print
            properties.generateDocumentOutline = options.outline
            let margin = Int(scenario == .email ? options.emailMarginCSSPixels :
                             scenario == .template ? options.margin / 0.75 : options.htmlMarginCSSPixels)
            guard properties.setPageMargins(top: margin, right: margin, bottom: margin, left: margin),
                  properties.setHeaderFooter(display: options.headerFooter, headerTemplate: "<div>Generation</div>",
                                             footerTemplate: "<div class='pageNumber'></div>", baseURI: nil,
                                             title: nil, url: nil, date: nil, skipLeadingTemplatePages: 0,
                                             skipLeadingNumberedPages: 0) else { throw DemoError("Invalid page settings.") }
            if scenario == .email {
                let msg = options.emailType == "MSG"
                guard !msg || options.emailBytes != nil else { throw DemoError("Choose a binary MSG file first.") }
                let source = options.emailBytes ?? Data(options.email.utf8)
                let settings = EmailConverterOptions()
                settings.format = msg ? .MSG : .EML
                settings.includeHeaders = options.emailHeaders
                settings.includeAttachmentList = options.emailAttachments
                settings.recoverMalformedEML = !msg && options.emailRecovery
                settings.pdfProperties = properties
                if options.diagnostics {
                    let parsed: EmailConversionResult = try await convert {
                        EmailConverter.convertToHTML(data: source, options: settings, completion: $0)
                    }
                    warnings = parsed.hasWarnings
                    attachments = parsed.attachments.map(\.displayName)
                    diagnostics = parsed.diagnostics.map { "\($0.code): \($0.detail)" }
                    bytes = try await convert { parsed.pdfData(properties: properties, completion: $0) }
                } else {
                    bytes = try await convert { EmailConverter.pdf(data: source, options: settings, completion: $0) }
                }
            } else {
                var html = options.html
                if scenario == .template {
                    html = try await convert { HTMLConverter.render(template: options.template, json: options.json, completion: $0) }
                }
                bytes = try await convert { HTMLConverter.pdf(html: html, properties: properties, completion: $0) }
            }
        }
        if !options.author.isEmpty {
            guard let document = PDFDocument(data: bytes) else { throw DemoError("Cannot open SDK output.") }
            var attributes = document.documentAttributes ?? [:]
            attributes[PDFDocumentAttribute.authorAttribute] = options.author
            document.documentAttributes = attributes
            guard let updated = document.dataRepresentation() else { throw DemoError("Cannot save PDF author.") }
            bytes = updated
        }
        let url = FileManager.default.temporaryDirectory.appendingPathComponent("\(scenario.id)-\(UUID().uuidString).pdf")
        try bytes.write(to: url, options: .atomic)
        guard let pdf = PDFDocument(url: url), let first = pdf.page(at: 0), pdf.pageCount > 0 else {
            throw DemoError("Cannot reopen generated PDF.")
        }
        let actual = first.bounds(for: .mediaBox).size
        let author = pdf.documentAttributes?[PDFDocumentAttribute.authorAttribute] as? String
        guard options.author.isEmpty || author == options.author else { throw DemoError("PDF author did not persist.") }
        let name = Paper.allCases.first { abs($0.size.width - min(actual.width, actual.height)) < 1 &&
            abs($0.size.height - max(actual.width, actual.height)) < 1 }?.rawValue ?? "\(Int(actual.width)) × \(Int(actual.height)) pt"
        let text = pdf.string ?? ""
        return PDFResult(url: url, pageCount: pdf.pageCount, fileSize: bytes.count,
                         paper: name + (actual.width > actual.height ? " ↔" : ""), scenario: scenario, author: author,
                         elapsedMS: Int((ProcessInfo.processInfo.systemUptime - start) * 1000), extractedText: text,
                         attachmentNames: attachments, diagnostics: diagnostics, emailWarnings: warnings,
                         attachmentNote: attachments.isEmpty ? nil : "Attachments are not embedded in the PDF.")
    }

    private static func layout(_ options: SampleOptions, size: CGSize) throws -> Data {
        guard let page = PageSize(Float(size.width), Float(size.height)), let title = Paragraph(options.layoutTitle),
              let table = CPDFGeneration.Table(2) else { throw DemoError("Invalid layout input.") }
        let writer = PdfWriter.forData()
        let document = try Document(writer: writer, pageSize: page)
        defer { if !document.isClosed() { try? document.close() } }
        let margin = Float(options.margin)
        try document.setMargins(margin, margin, margin, margin)
        try document.add(title)
        _ = table.addHeaderCell("Delivery").addHeaderCell("Packages")
        for row in 1...options.layoutRows { _ = table.addCell("Shipment \(row)").addCell(String(row)) }
        try document.add(table)
        try document.close()
        guard let data = writer.data() else { throw DemoError("No layout PDF returned.") }
        return data
    }
}
