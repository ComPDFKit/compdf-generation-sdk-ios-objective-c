//  Copyright © 2014-2026 PDF Technologies, Inc. All Rights Reserved.
//
//  THIS SOURCE CODE AND ANY ACCOMPANYING DOCUMENTATION ARE PROTECTED BY INTERNATIONAL COPYRIGHT LAW
//  AND MAY NOT BE RESOLD OR REDISTRIBUTED. USAGE IS BOUND TO THE ComPDFKit LICENSE AGREEMENT.
//  UNAUTHORIZED REPRODUCTION OR DISTRIBUTION IS SUBJECT TO CIVIL AND CRIMINAL PENALTIES.
//  This notice may not be removed from this file.

// Canvas sample: coordinate drawing with the ComPDFKit Canvas API (ComPDFKit 3.4.0).
//
// Canvas is part of ComPDFKit.framework; it does not need CPDFGeneration. Coordinates are PDF points with a
// bottom-left origin. Every call returns NO / nil on failure; CPDFCanvasDocument.lastError() describes the last
// failure on the calling thread.
//
// Add this file to an app that has authorized ComPDFKit as usual, then call for example:
//
//     let url = FileManager.default.temporaryDirectory.appendingPathComponent("canvas.pdf")
//     try CanvasSample.createPDF(at: url)
//     try CanvasSample.addFooters(to: url, savingTo: url.deletingPathExtension().appendingPathExtension("footer.pdf"))
//     let document = try CanvasSample.createDocument()
//
// The sample does not initialize a license.

import Foundation
import ComPDFKit

enum CanvasSample {
    struct Failure: Error, CustomStringConvertible {
        let step: String
        let detail: String
        var description: String { "\(step) failed: \(detail)" }
    }

    static func check(_ ok: Bool, _ step: String) throws {
        if !ok { throw Failure(step: step, detail: CPDFCanvasDocument.lastError()) }
    }

    static func unwrap<T>(_ value: T?, _ step: String) throws -> T {
        guard let value else { throw Failure(step: step, detail: CPDFCanvasDocument.lastError()) }
        return value
    }

    static func rgb(_ r: Float, _ g: Float, _ b: Float, _ a: Float = 1) -> CPDFCanvasColor {
        CPDFCanvasColor(r: r, g: g, b: b, a: a)
    }

    /// Draws one A4 page: a title, a rounded panel, a gradient bar and a dashed rule.
    static func drawPage(_ page: CPDFCanvas, in document: CPDFCanvasDocument) throws {
        let regular = try unwrap(document.standardFont("Helvetica"), "standardFont")
        let bold = try unwrap(document.standardFont("Helvetica-Bold"), "standardFont")

        // Text: one line at a baseline origin.
        try check(page.drawTextLine("Canvas sample", bold, 28, CPDFCanvasPoint(x: 56, y: 770), rgb(0.12, 0.23, 0.37)),
                  "drawTextLine")
        let note = "Drawn with CPDFCanvasDocument at PDF coordinates."
        let width = document.measureText(regular, 11, note)
        try check(page.drawTextLine(note, regular, 11, CPDFCanvasPoint(x: 595 - 56 - width, y: 744), rgb(0.42, 0.45, 0.5)),
                  "drawTextLine")

        // Path built with CPDFCanvasPathBuilder, filled and stroked.
        let panel = CPDFCanvasPathBuilder().addRoundRect(CPDFCanvasBox(left: 56, bottom: 560, right: 539, top: 720), 12)
        let panelPaint = CPDFCanvasPaint.default(rgb(0.97, 0.98, 0.99))
        panelPaint.hasStroke = true
        panelPaint.stroke = rgb(0.8, 0.84, 0.88)
        panelPaint.line.width = 1
        panelPaint.line.miterLimit = 10
        try check(page.drawPath(panel, panelPaint), "drawPath")

        // Clip + transform stacks: every push needs a matching pop before commit or save.
        try check(page.pushTransform(CPDFCanvasMatrix(a: 1, b: 0, c: 0, d: 1, e: 76, f: 600)), "pushTransform")
        for (index, value) in [40, 90, 65, 110].enumerated() {
            let x = Float(index) * 40
            let bar = CPDFCanvasPathBuilder().addRect(CPDFCanvasBox(left: x, bottom: 0, right: x + 28, top: Float(value)))
            try check(page.drawPath(bar, CPDFCanvasPaint.default(rgb(0.16, 0.62, 0.56))), "drawPath")
        }
        try check(page.popTransform(), "popTransform")

        // Axial gradient clipped to a rectangle (kind 0).
        let gradient = CPDFCanvasGradient.default()
        gradient.kind = 0
        gradient.p0 = CPDFCanvasPoint(x: 300, y: 0)
        gradient.p1 = CPDFCanvasPoint(x: 519, y: 0)
        gradient.stops = [CPDFCanvasGradientStop(offset: 0, color: rgb(0.16, 0.62, 0.56)),
                          CPDFCanvasGradientStop(offset: 1, color: rgb(0.91, 0.77, 0.42))]
        gradient.path = CPDFCanvasPathBuilder().addRect(CPDFCanvasBox(left: 300, bottom: 600, right: 519, top: 700)).toSegments()
        try check(page.drawGradient(gradient), "drawGradient")

        // Dashed rule.
        let rule = CPDFCanvasPaint.default()
        rule.hasFill = false
        rule.hasStroke = true
        rule.stroke = rgb(0.42, 0.45, 0.5)
        rule.line.width = 0.8
        rule.line.dashCount = 2
        rule.line.dash0 = 4
        rule.line.dash1 = 3
        try check(page.drawPath(CPDFCanvasPathBuilder().moveTo(56, 540).lineTo(539, 540), rule), "drawPath")

        // A link on the title.
        let link = CPDFCanvasLink()
        link.area = CPDFCanvasBox(left: 56, bottom: 764, right: 260, top: 798)
        link.action = .uri
        link.target = "https://www.compdf.com"
        link.highlight = .none
        try check(page.addLink(link), "addLink")
    }

    /// Builds a new one-page PDF and saves it to a file (PDF 1.7, subset fonts).
    static func createPDF(at url: URL) throws {
        let document = try unwrap(CPDFCanvasDocument.create(), "create")
        defer { document.release() }
        let page = try unwrap(document.addPage(595, 842), "addPage")
        defer { page.release() }

        try drawPage(page, in: document)

        let info = CPDFCanvasDocumentInfo()
        info.title = "Canvas sample"
        info.creator = "CanvasSample.swift"
        try check(document.setDocumentInfo(info), "setDocumentInfo")
        try check(document.commit(), "commit")
        try check(document.save(url.path, 17, true), "save")
    }

    /// Builds the same page and hands it over to a CPDFDocument without saving or reparsing.
    /// Every CPDFCanvas page must be released first; the canvas document is consumed on success.
    static func createDocument() throws -> CPDFDocument {
        let canvasDocument = try unwrap(CPDFCanvasDocument.create(), "create")
        defer { canvasDocument.release() } // no-op after a successful hand-over
        let page = try unwrap(canvasDocument.addPage(595, 842), "addPage")
        try drawPage(page, in: canvasDocument)
        page.release()
        // The returned document has no documentURL: save it the first time with write(to:isSaveFontSubset:).
        return try unwrap(canvasDocument.toDocument(), "toDocument")
    }

    /// Opens an existing PDF with CPDFDocument and draws a footer on every page with a page canvas.
    static func addFooters(to source: URL, savingTo destination: URL) throws {
        let document = try unwrap(CPDFDocument(url: source), "CPDFDocument(url:)")
        let count = document.pageCount
        for index in 0..<count {
            let canvas = try unwrap(document.createCanvas(index, .foreground), "createCanvas")
            let font = try unwrap(canvas.standardFont("Helvetica"), "standardFont")

            // Scoped stroke style for strokePath(_:).
            try check(canvas.beginScope(), "beginScope")
            try check(canvas.setStrokeColor(rgb(0.8, 0.84, 0.88)), "setStrokeColor")
            try check(canvas.setLineWidth(0.6), "setLineWidth")
            try check(canvas.strokePath(CPDFCanvasPathBuilder().moveTo(40, 40).lineTo(555, 40)), "strokePath")
            try check(canvas.endScope(), "endScope")

            try check(canvas.drawTextLine("Page \(index + 1) of \(count)", font, 8, CPDFCanvasPoint(x: 40, y: 26),
                                          rgb(0.42, 0.45, 0.5)), "drawTextLine")

            // Commit the drawing into the page, then close the canvas. While a canvas is open, page
            // insertion, removal and moving fail, and saving fails while drawing is uncommitted.
            try check(canvas.commit(), "commit")
            canvas.release()
            try check(document.closeCanvas(index), "closeCanvas")
        }
        try check(document.write(to: destination, isSaveFontSubset: true), "write(to:isSaveFontSubset:)")
    }
}
