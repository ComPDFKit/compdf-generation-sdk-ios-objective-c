//  Copyright © 2014-2026 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.

import Foundation
import CoreGraphics
import CPDFGeneration

enum LayoutScenarios {
    private enum Failure: Error {
        case paragraph, table, box, image, pageBreak, fixedPosition, list
        case invalidPDF
    }

    /// Write the seven layout scenarios to a local PDF file.
    static func write(to url: URL) throws {
        guard url.isFileURL else { throw CocoaError(.fileWriteUnsupportedScheme) }
        let document = try Document(writer: PdfWriter(file: url), pageSize: PageSize.A4)
        try populate(document)
        try document.close()
        guard document.isClosed(), let pdf = CGPDFDocument(url as CFURL),
              pdf.numberOfPages == 2 else { throw Failure.invalidPDF }
    }

    private static func populate(_ document: Document) throws {
        // Paragraph: compose a heading from an inline text run.
        guard let title = CPDFGeneration.Text("Packing slip"), let paragraph = Paragraph() else {
            throw Failure.paragraph
        }
        _ = paragraph.setFontSize(18).add(title)
        guard paragraph.childCount() == 1, title.isAdded(),
              paragraph.ownFontSize()?.floatValue == 18 else { throw Failure.paragraph }
        try document.add(paragraph)

        // Table: one header row and one body row.
        guard let table = CPDFGeneration.Table(2) else { throw Failure.table }
        _ = table.addHeaderCell("Item").addHeaderCell("Quantity")
        _ = table.addCell("Notebook").addCell("2")
        guard table.getHeader()?.getNumberOfRows() == 1, table.getNumberOfRows() == 1,
              table.getCell(0, 1)?.getCol() == 1 else { throw Failure.table }
        try document.add(table)

        // Box: apply padding from a shared style to a container with a child.
        guard let box = Div(), let style = Style(), let note = Paragraph("Handle with care.") else {
            throw Failure.box
        }
        _ = style.setPadding(8)
        _ = box.addStyle(style).add(note)
        guard box.getPaddingTop() == 8, box.childCount() == 1, note.isAdded() else { throw Failure.box }
        try document.add(box)

        // Image: decode an inline 1 x 1 PNG without loading an external resource. The bytes must be a
        // fully valid PNG (zlib checksum included): only the header is read here, but close() decodes it.
        let png = "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAYAAAAfFcSJ"
            + "AAAADUlEQVR42mNgYGD4DwABBAEAgLvRWwAAAABJRU5ErkJggg=="
        guard let image = CPDFGeneration.Image(source: png), image.getImageWidth()?.intValue == 1,
              image.getImageHeight()?.intValue == 1 else { throw Failure.image }
        _ = image.scaleAbsolute(width: 12, height: 12)
        if let error = image.lastError() { throw error }
        try document.add(image)

        // Page break: subsequent flow content starts on the second page.
        guard let pageBreak = AreaBreak(.nextPage) else { throw Failure.pageBreak }
        try document.add(pageBreak)
        guard pageBreak.isAdded() else { throw Failure.pageBreak }

        // Fixed position: place a footer 36 points from the left and 24 from the bottom.
        guard let footer = Paragraph("Warehouse copy") else { throw Failure.fixedPosition }
        _ = footer.setFixedPosition(36, 24, 160)
        if let error = footer.lastError() { throw error }
        // The public API does not expose the fixed coordinates for readback.
        try document.add(footer)
        guard footer.isAdded(), !footer.isEmpty() else { throw Failure.fixedPosition }

        // List: add a native list item followed by a string item.
        guard let list = CPDFGeneration.List(.decimal),
              let first = ListItem("Count the items.") else { throw Failure.list }
        _ = list.add(first).add("Seal the package.")
        guard list.childCount() == 2, first.isAdded() else { throw Failure.list }
        try document.add(list)
    }
}
