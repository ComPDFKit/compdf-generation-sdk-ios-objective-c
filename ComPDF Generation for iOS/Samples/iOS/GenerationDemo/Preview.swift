import PDFKit
import SwiftUI

struct PreviewView: View {
    let result: PDFResult
    let back: () -> Void
    @State private var details = false
    @State private var sharing = false

    var body: some View {
        GeometryReader { geo in
            let wide = geo.size.width >= 760
            let sidebar = wide && details ? min(416, geo.size.width * 0.46) : 0
            let contentWidth = geo.size.width - sidebar
            HStack(spacing: 0) {
                VStack(spacing: 0) {
                    HStack(spacing: 4) {
                        iconButton("Back to settings", .back, action: back)
                        Text(result.url.lastPathComponent).font(.demo(22)).lineLimit(1).truncationMode(.middle).padding(.leading, 4)
                        Spacer(minLength: 0)
                        iconButton("PDF details", .inspect, size: 28) { details = true }
                        iconButton("Share PDF", .share, size: 25) { sharing = true }
                    }.padding(.horizontal, 9).padding(.top, 54).padding(.bottom, 10).background(Color.low)
                    Text("\(result.scenario.api) · \(result.pageCount) \(result.pageCount == 1 ? "page" : "pages") · \(result.elapsedMS) ms")
                        .font(.demo(13, mono: true)).lineLimit(1).minimumScaleFactor(0.7).foregroundColor(.purpleInk)
                        .padding(.horizontal, 10).frame(minWidth: 268, minHeight: 34).background(Color.lavender, in: Capsule())
                        .padding(.top, 15)
                    PDFPreview(url: result.url, viewport: CGSize(width: contentWidth, height: geo.size.height),
                               alignTop: result.scenario == .email && result.pageCount == 1).padding(.top, 4)
                }
                .frame(width: contentWidth, height: geo.size.height).background(Color.lowest)
                .accessibilityHidden(details && !wide)
                if wide && details {
                    Inspector(result: result) { details = false }
                        .frame(width: sidebar, height: geo.size.height)
                }
            }
            .overlay(alignment: .bottom) {
                if details && !wide {
                    ZStack(alignment: .bottom) {
                        Color.scrim.opacity(82 / 255).onTapGesture { details = false }
                        Inspector(result: result) { details = false }
                            .frame(height: min(geo.size.height, result.scenario == .email ? 588 : 477))
                    }
                }
            }
        }.sheet(isPresented: $sharing) { SharePDF(url: result.url) }
    }
}

private struct Inspector: View {
    let result: PDFResult
    let dismiss: () -> Void
    private var email: Bool { result.scenario == .email }
    private var warning: Bool {
        result.emailWarnings == true
    }

    var body: some View {
        VStack(spacing: 0) {
            Capsule().fill(Color.outline).frame(width: 32, height: 4).padding(.top, 13)
            HStack {
                Text("PDF inspector").font(.demo(24)).padding(.leading, 22)
                Spacer()
                iconButton("Close inspector", .close, action: dismiss).padding(.trailing, 11)
            }.padding(.top, 16)
            .gesture(DragGesture().onEnded { if $0.translation.height > 40 { dismiss() } })
            ScrollView(showsIndicators: false) {
                VStack(alignment: .leading, spacing: 0) {
                    Text("Document metadata").padding(.leading, 2).frame(height: 20).padding(.top, 21)
                    HStack(spacing: 0) {
                        metric("Pages", "\(result.pageCount)", "page-count")
                        metric("Paper size", result.paper, "paper-size")
                        metric("File size", ByteCountFormatter.string(fromByteCount: Int64(result.fileSize), countStyle: .file), "file-size")
                    }
                    .padding(.leading, 18).frame(height: 84).background(Color.panel, in: RoundedRectangle(cornerRadius: 16))
                    .padding(.top, 12)
                    if let author = result.author, !author.isEmpty {
                        HStack {
                            Text("PDF author").foregroundColor(.secondaryInk)
                            Spacer()
                            Text(author).accessibilityIdentifier("pdf-author")
                        }.font(.demo(14)).padding(.top, 12)
                    }
                    HStack {
                        Text("Extracted text · Page 1").padding(.leading, 2)
                        Spacer()
                        iconButton("Copy text", .copy, size: 21, color: .demoPrimary) { UIPasteboard.general.string = result.extractedText }
                    }.padding(.top, 16)
                    ScrollView(showsIndicators: false) {
                        Text(result.extractedText).accessibilityIdentifier("pdf-text").textSelection(.enabled).font(.demo(14, 400, mono: true)).lineSpacing(5)
                            .frame(maxWidth: .infinity, alignment: .leading).padding(.horizontal, 15).padding(.vertical, 14)
                    }.frame(height: email ? 95 : 143).background(Color.lowest, in: RoundedRectangle(cornerRadius: 12))
                        .clipShape(RoundedRectangle(cornerRadius: 12)).padding(.top, 2)
                    if email { emailSection }
                }.font(.demo(16)).padding(.horizontal, 20).padding(.bottom, 16)
            }
        }
        .background(Color.low).clipShape(TopCorners()).accessibilityAddTraits(.isModal)
    }

    private func metric(_ title: String, _ value: String, _ id: String) -> some View {
        VStack(alignment: .leading, spacing: 10) {
            Text(title).font(.demo(13, 400)).foregroundColor(.secondaryInk)
            Text(value).font(.demo(17)).lineLimit(1).minimumScaleFactor(0.6).accessibilityIdentifier(id)
        }.frame(maxWidth: .infinity, alignment: .leading)
    }

    private var emailSection: some View {
        VStack(alignment: .leading, spacing: 0) {
            if result.emailWarnings != nil {
                HStack {
                    Text("Email diagnostics").padding(.leading, 2)
                    Spacer()
                    demoBadge(warning ? "Warnings" : "No warnings", warning ? .rust : .tealInk, warning ? .peach : .mintPanel)
                }.padding(.top, 25)
            }
            if result.emailWarnings != nil {
                Text("Attachments (\(result.attachmentNames.count))").frame(height: 20).padding(.leading, 2).padding(.top, 25)
            }
            ForEach(Array(result.attachmentNames.enumerated()), id: \.offset) { _, name in
                HStack(spacing: 15) {
                    icon(.attachment, 24, .demoPrimary)
                    Text(name).font(.demo(15)).lineLimit(1).truncationMode(.middle)
                    Spacer()
                }.padding(.horizontal, 14).frame(height: 58).background(Color.panel, in: RoundedRectangle(cornerRadius: 14))
                    .padding(.top, 14)
            }
            if let note = result.attachmentNote {
                Text(note).font(.demo(12, 400)).foregroundColor(.secondaryInk).padding(.top, 8).accessibilityIdentifier("attachment-note")
            }
            ForEach(Array(result.diagnostics.enumerated()), id: \.offset) { _, message in Text(message).font(.demo(12, 400)).padding(.top, 4) }
        }
    }
}

private struct TopCorners: Shape {
    func path(in rect: CGRect) -> Path {
        Path(UIBezierPath(roundedRect: rect, byRoundingCorners: [.topLeft, .topRight], cornerRadii: CGSize(width: 28, height: 28)).cgPath)
    }
}

private struct PDFPreview: UIViewRepresentable {
    let url: URL
    let viewport: CGSize
    let alignTop: Bool
    final class Coordinator {
        var lastViewport: CGSize = .zero
    }
    func makeCoordinator() -> Coordinator { Coordinator() }
    func makeUIView(context: Context) -> PDFView {
        let view = PDFView()
        view.backgroundColor = .clear
        view.pageShadowsEnabled = true
        view.displayMode = .singlePageContinuous
        view.document = PDFDocument(url: url)
        return view
    }
    func updateUIView(_ view: PDFView, context: Context) {
        guard viewport.width > 0, viewport.height > 0, context.coordinator.lastViewport != viewport else { return }
        context.coordinator.lastViewport = viewport
        let document = view.document
        // PDFKit scales page margins along with the document, in PDF points.
        let page = document?.page(at: 0)?.bounds(for: .mediaBox).size ?? Paper.a4.size
        let units = page.width / 386
        // A short, single-page document is vertically centered by PDFKit. Put the unused
        // viewport space below it without changing the view's zoom scale or intercepting gestures.
        let availableHeight = max(0, viewport.height - 161)
        let fittedScale = max(1, viewport.width) / (page.width + 46 * units)
        let bottom = alignTop ? max(0, availableHeight / fittedScale - page.height - 16 * units) : 0
        view.pageBreakMargins = UIEdgeInsets(top: 16 * units, left: 23 * units, bottom: bottom, right: 23 * units)
        view.autoScales = true
        view.setNeedsLayout()
    }
}

private struct SharePDF: UIViewControllerRepresentable {
    let url: URL
    func makeUIViewController(context: Context) -> UIActivityViewController {
        UIActivityViewController(activityItems: [url], applicationActivities: nil)
    }
    func updateUIViewController(_ uiViewController: UIActivityViewController, context: Context) {}
}
