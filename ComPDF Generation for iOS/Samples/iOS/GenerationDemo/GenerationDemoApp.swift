import SwiftUI
import UniformTypeIdentifiers

import class ComPDFKit.CPDFKit
import class CPDFGeneration.GenerationLicense

final class DemoLicense: ObservableObject {
    static let shared = DemoLicense()
    @Published private(set) var status = "Import an iOS license in Settings."
    @Published private(set) var checking = false
    private var verified = false
    private let file = FileManager.default.urls(for: .applicationSupportDirectory, in: .userDomainMask)[0]
        .appendingPathComponent("GenerationLicense.xml")
    // Bundled from Samples/license_key_ios.xml; replace that file to build with your own license.
    private let bundled = Bundle.main.url(forResource: "license_key_ios", withExtension: "xml")

    func restore() {
        // A license imported in Settings takes precedence over the bundled one.
        if FileManager.default.fileExists(atPath: file.path) { verify(file) } else if let bundled { verify(bundled) }
    }

    func load(_ result: Result<URL, Error>) {
        guard !checking, case let .success(url) = result else { return }
        let scoped = url.startAccessingSecurityScopedResource()
        defer { if scoped { url.stopAccessingSecurityScopedResource() } }
        do {
            let data = try Data(contentsOf: url)
            try FileManager.default.createDirectory(at: file.deletingLastPathComponent(), withIntermediateDirectories: true)
            try data.write(to: file, options: [.atomic, .completeFileProtection])
            var local = file
            var values = URLResourceValues()
            values.isExcludedFromBackup = true
            try local.setResourceValues(values)
            verify(file)
        } catch { verified = false; status = "Cannot import license. Choose an iOS XML file." }
    }

    private func verify(_ license: URL) {
        verified = false
        checking = true
        status = "Checking license…"
        CPDFKit.verify(withPath: license.path) { code, _ in
            DispatchQueue.main.async {
                self.checking = false
                guard code.rawValue == 200 else { self.status = "License verification failed (\(code.rawValue))."; return }
                self.verified = true
                self.status = [Scenario.html, .email, .layout].map {
                    "\($0.rawValue.uppercased()): \(self.allowed($0) ? "Yes" : "No")"
                }.joined(separator: " · ")
            }
        }
    }

    private func allowed(_ scenario: Scenario) -> Bool {
        switch scenario {
        case .html, .template: return GenerationLicense.hasHTMLPermission()
        case .email: return GenerationLicense.hasEmailPermission()
        case .layout: return GenerationLicense.hasLayoutPermission()
        case .canvas: return verified
        }
    }

    func denial(_ scenario: Scenario) -> String? {
        guard verified else { return status }
        return allowed(scenario) ? nil : "License does not permit \(scenario.title)."
    }
}

@main
struct GenerationDemoApp: App {
    init() { DemoFont.register(); DemoLicense.shared.restore() }
    var body: some Scene { WindowGroup { DemoCanvas() } }
}

private struct DemoCanvas: View {
    @Environment(\.colorScheme) private var systemTheme
    @AppStorage("generation.appearance") private var appearance = "System"
    @State private var settings = false
    private var theme: ColorScheme? {
        appearance == "System" ? nil : (appearance == "Dark" ? .dark : .light)
    }
    @State private var scenario: Scenario?
    @State private var preview: PDFResult?
    var body: some View {
        GeometryReader { geo in
            let pad = UIDevice.current.userInterfaceIdiom == .pad
            let width = pad ? geo.size.width : min(432, geo.size.width)
            let height = pad ? geo.size.height : min(912, geo.size.height)
            let isDark = (theme ?? systemTheme) == .dark
            let centerY = (geo.size.height + geo.safeAreaInsets.bottom - geo.safeAreaInsets.top) / 2
            ZStack {
                if let scenario = scenario {
                    ScenarioView(scenario: scenario, result: $preview) { self.scenario = nil }
                        .accessibilityHidden(preview != nil)
                } else {
                    HomeView(size: CGSize(width: width, height: height), dark: isDark, toggle: {
                        appearance = isDark ? "Light" : "Dark"
                    }, settings: { settings = true }) { scenario = $0 }
                }
                if let preview = preview {
                    PreviewView(result: preview) { self.preview = nil }
                }
            }
            .frame(width: width, height: height)
            .clipped()
            .background {
                (preview == nil ? Color.surface : Color.lowest)
                    .accessibilityElement(children: .ignore)
                    .accessibilityLabel("PDF Generation")
                    .accessibilityIdentifier("design-canvas")
                    .allowsHitTesting(false)
            }
            .accessibilityElement(children: .contain)
            .position(x: geo.size.width / 2, y: min(max(centerY, height / 2), geo.size.height - height / 2))
        }
        .buttonStyle(.plain).font(.demo(16, 400)).foregroundColor(.ink).tint(.demoPrimary)
        .background((preview == nil ? Color.surface : Color.lowest).ignoresSafeArea())
        .preferredColorScheme(theme)
        .sheet(isPresented: Binding(get: { settings && UIDevice.current.userInterfaceIdiom == .pad }, set: { settings = $0 })) {
            SettingsPage(appearance: $appearance)
                .frame(maxWidth: .infinity)
                .preferredColorScheme(theme)
        }
        .fullScreenCover(isPresented: Binding(get: { settings && UIDevice.current.userInterfaceIdiom != .pad }, set: { settings = $0 })) {
            SettingsPage(appearance: $appearance).preferredColorScheme(theme)
        }
    }
}

private extension Scenario {
    var symbols: (card: Symbol, chip: Symbol, color: Color, fill: Color) {
        switch self {
        case .html: return (.code, .article, .demoPrimary, .primaryContainer)
        case .template: return (.data, .receipt, .purpleInk, .lavender)
        case .email: return (.mail, .mail, .tealInk, .mintPanel)
        case .layout: return (.layout, .truck, .rust, .peach)
        case .canvas: return (.code, .article, .demoPrimary, .primaryContainer)
        }
    }
}

private struct HomeView: View {
    let size: CGSize
    private var wide: Bool { size.width >= 600 }
    private var columns: Int {
        if size.width < 370 && UIDevice.current.userInterfaceIdiom == .pad { return 1 }
        return size.width >= 990 && size.width > size.height ? 4 : 2
    }
    let dark: Bool
    let toggle: () -> Void
    let settings: () -> Void
    let open: (Scenario) -> Void

    var body: some View {
        ScrollView(showsIndicators: false) {
            VStack(alignment: .leading, spacing: 0) {
                HStack(spacing: 0) {
                    Text("ComPDFKit Generation").font(.demo(30)).lineLimit(1).minimumScaleFactor(0.55)
                        .accessibilityAddTraits(.isHeader).padding(.leading, 2)
                    Spacer(minLength: 0)
                    iconButton(dark ? "Light mode" : "Dark mode", dark ? .light : .dark, size: 26, action: toggle)
                    Button(action: settings) {
                        Image(systemName: "gearshape").font(.system(size: 23)).frame(width: 44, height: 44)
                    }.accessibilityLabel("Settings")
                }.frame(height: 44).padding(.top, wide ? 20 : 57)
                demoBadge("v2.0.0", .onPrimaryContainer, .primaryContainer).padding(.leading, 3).padding(.top, 3)
                HStack(spacing: 0) {
                    Text("HTML, Templates,\nEmail & Programmatic\nLayout to PDF")
                        .font(.demo(wide ? 32 : 22)).lineSpacing(wide ? 6 : 3).lineLimit(3).minimumScaleFactor(0.55)
                        .foregroundColor(.onPrimaryContainer).padding(.leading, wide ? 34 : 20).layoutPriority(1)
                    Spacer(minLength: 0)
                    Image("DocumentFlow").resizable().scaledToFit().frame(width: wide ? min(280, size.width * 0.33) : min(152, size.width * 0.34))
                        .padding(.trailing, wide ? 32 : 6).accessibilityHidden(true)
                }
                .frame(maxWidth: .infinity).frame(height: wide ? (columns == 4 ? 190 : 232) : 148).background(Color.primaryContainer, in: RoundedRectangle(cornerRadius: 16))
                .padding(.top, 22)
                heading("Scenarios").padding(.top, 23)
                VStack(spacing: wide ? 18 : 12) {
                    ForEach(0..<((Scenario.allCases.count + columns - 1) / columns), id: \.self) { row in
                        HStack(spacing: wide ? 18 : 12) {
                            ForEach(0..<columns, id: \.self) { column in
                                let index = row * columns + column
                                if index < Scenario.allCases.count {
                                    card(Scenario.allCases[index])
                                } else {
                                    Color.clear.frame(maxWidth: .infinity).accessibilityHidden(true)
                                }
                            }
                        }
                    }
                }.padding(.top, 14)
                heading("Quick presets").padding(.top, 28)
                ScrollView(.horizontal, showsIndicators: false) {
                    HStack(spacing: 8) {
                        ForEach(Scenario.allCases) { scenario in
                            chip(scenario.preset, symbol: scenario.symbols.chip) { open(scenario) }
                                .accessibilityIdentifier("preset-\(scenario.id)")
                        }
                    }
                }.accessibilityIdentifier("quick-presets").padding(.top, 12)
            }
            .padding(.horizontal, wide ? 32 : 16).padding(.bottom, 44)
        }.accessibilityIdentifier("home")
    }

    private func heading(_ title: String) -> some View {
        Text(title).font(.demo(20)).frame(height: 24).padding(.leading, 2).accessibilityAddTraits(.isHeader)
    }

    private func card(_ scenario: Scenario) -> some View {
        let symbols = scenario.symbols
        return Button { open(scenario) } label: {
            VStack(alignment: .leading, spacing: 0) {
                HStack {
                    icon(symbols.card, 26, symbols.color, weight: 500).frame(width: 44, height: 44)
                        .background(symbols.fill, in: Circle())
                    Spacer()
                    icon(.forward, 22, .secondaryInk)
                }
                Text(scenario.title).font(.demo(wide ? 19 : 16)).lineLimit(1).minimumScaleFactor(0.65)
                    .frame(height: 20).padding(.top, 13)
                Text(scenario.subtitle).font(.demo(wide ? 16 : 14, 400)).foregroundColor(.secondaryInk)
                    .lineSpacing(3).lineLimit(2).minimumScaleFactor(0.7)
                    .frame(height: 40, alignment: .top).padding(.top, 7)
                demoBadge(scenario.api).padding(.top, 17)
            }
            .padding(.horizontal, wide ? 22 : 14).padding(.top, wide ? 22 : 14)
            .frame(maxWidth: .infinity, minHeight: wide ? 214 : 194, maxHeight: wide ? 214 : 194, alignment: .topLeading)
            .background(Color.layoutPanel, in: RoundedRectangle(cornerRadius: 16))
        }.accessibilityLabel(scenario.title).accessibilityIdentifier("scenario-\(scenario.id)")
    }
}

private struct ScenarioView: View {
    let scenario: Scenario
    @Binding var result: PDFResult?
    let back: () -> Void
    @State private var options: SampleOptions
    @State private var picking = false
    @State private var editing = false
    @State private var generating = false
    @State private var error: String?

    init(scenario: Scenario, result: Binding<PDFResult?>, back: @escaping () -> Void) {
        self.scenario = scenario
        _result = result
        self.back = back
        _options = State(initialValue: SampleOptions.defaults(for: scenario))
    }

    var body: some View {
        GeometryReader { geo in
            if geo.size.width >= 760 && (scenario == .html || scenario == .email) {
                VStack(spacing: 18) {
                    header.padding(.horizontal, 24)
                    HStack(alignment: .top, spacing: 24) {
                        sourcePanel
                        controls(split: true).frame(width: min(480, max(364, geo.size.width * 0.44)))
                    }.padding(.horizontal, 24)
                }
            } else {
                controls(split: false)
            }
        }
        .disabled(generating).accessibilityHidden(generating)
        .overlay { if generating { progress } }
        .fileImporter(isPresented: $picking, allowedContentTypes: importTypes, onCompletion: importFile)
        .sheet(isPresented: $editing) { sourceEditor }
        .alert("Could not complete the action", isPresented: Binding(get: { error != nil }, set: { if !$0 { error = nil } })) {
            Button("OK", role: .cancel) { error = nil }
        } message: { Text(error ?? "") }
    }

    private var sourcePanel: some View {
        let html = scenario == .html
        let title = html ? "HTML source" : "Email source"
        let body = html ? options.html : (options.emailBytes != nil || options.emailType == "MSG" ? fixture : options.email)
        return VStack(alignment: .leading, spacing: 16) {
            HStack {
                Text(title).font(.demo(18))
                Spacer()
                iconButton(title, .expand, size: 22, color: .demoPrimary) { editing = true }
                    .disabled(!html && (options.emailBytes != nil || options.emailType == "MSG"))
            }
            ScrollView {
                Text(verbatim: body).font(.demo(15, 400, mono: true)).lineSpacing(6)
                    .frame(maxWidth: .infinity, alignment: .leading).textSelection(.enabled)
            }
        }.padding(20).background(Color.layoutPanel, in: RoundedRectangle(cornerRadius: 16)).padding(.bottom, 20)
    }

    private func controls(split: Bool) -> some View {
        VStack(spacing: 0) {
            ScrollView(showsIndicators: false) {
                VStack(alignment: .leading, spacing: 0) {
                    if !split { header }
                    if scenario == .canvas {
                        Text("Draw text, vector shapes, a gradient and a link using PDF coordinates.")
                            .font(.demo(16, 400)).padding(.vertical, 24)
                    } else if scenario == .email && options.emailType == "MSG" {
                        Button("Choose MSG file…") { picking = true }
                    } else { presets.padding(.top, split ? -20 : 0) }
                    if scenario == .html || scenario == .email {
                        format
                        paperAndFixture.padding(.top, 27)
                        if !split && scenario == .html { source.padding(.top, 29) }
                        CSSMarginSlider(value: scenario == .html ? $options.htmlMarginCSSPixels : $options.emailMarginCSSPixels)
                            .padding(.top, scenario == .html ? 21 : 24)
                    } else if scenario != .canvas {
                        advancedSource.padding(.top, 24)
                    }
                    if scenario != .canvas { switches.padding(.top, 9) }
                }.padding(.horizontal, 16).padding(.bottom, 16)
            }.accessibilityIdentifier("configuration")
            generateAction
        }
    }

    private var generateAction: some View {
        Button(action: generate) {
            HStack(spacing: 8) {
                icon(.pdf, 20, .onPrimary)
                Text("Generate PDF").font(.demo(14)).foregroundColor(.onPrimary)
            }.frame(maxWidth: .infinity).frame(height: 52).background(Color.demoPrimary, in: Capsule())
        }
        .padding(.horizontal, 16).padding(.top, 12).padding(.bottom, 32).background(Color.low)
    }

    private var header: some View {
        VStack(alignment: .leading, spacing: 1) {
            HStack(spacing: 0) {
                iconButton("Back to scenarios", .back, action: back).offset(x: -8)
                Text(scenario.title).font(.demo(22)).lineLimit(1).minimumScaleFactor(0.6).padding(.leading, 1)
                Spacer(minLength: 4)
                Button("Reset Defaults") { options = SampleOptions.defaults(for: scenario) }
                    .font(.demo(14)).foregroundColor(.demoPrimary).fixedSize().padding(.trailing, 6)
            }.frame(height: 44)
            demoBadge(scenario.api).padding(.leading, 45)
        }.padding(.top, UIDevice.current.userInterfaceIdiom == .pad ? 18 : 54)
    }

    private var presets: some View {
        VStack(alignment: .leading, spacing: 7) {
            sectionTitle("Preset")
            ScrollView(.horizontal, showsIndicators: false) {
                HStack(spacing: 8) {
                    ForEach(scenario.presets.indices, id: \.self) { index in
                        chip(scenario.presets[index], selected: index == options.presetIndex && options.importedName == nil) {
                            selectPreset(index)
                            if scenario == .html && index == 2 { editing = true }
                        }
                    }
                }
            }.frame(height: 44)
        }.padding(.top, 27)
    }

    private func sectionTitle(_ title: String) -> some View {
        Text(title).font(.demo(16)).frame(height: 20).padding(.leading, 2)
    }

    private var format: some View {
        let html = scenario == .html
        let values = html ? ["PRINT", "SCREEN"] : ["EML", "MSG"]
        return VStack(alignment: .leading, spacing: 12) {
            sectionTitle(html ? "CSS media" : "Email format")
            HStack(spacing: 0) {
                ForEach(values, id: \.self) { value in
                    let selected = (html ? options.media : options.emailType) == value
                    Button {
                        if html { options.media = value }
                        else if !selected { options.emailType = value; selectPreset(options.presetIndex) }
                    } label: {
                        HStack(spacing: 9) {
                            if selected { icon(.check, 20, .onPrimaryContainer) }
                            Text(value).font(.demo(14)).foregroundColor(selected ? .onPrimaryContainer : .ink)
                        }.frame(maxWidth: .infinity).frame(height: 42)
                            .background(selected ? Color.primaryContainer : Color.clear).contentShape(Rectangle())
                    }.accessibilityAddTraits(selected ? .isSelected : [])
                }
            }.clipShape(Capsule()).overlay(Capsule().strokeBorder(Color.outline))
                .overlay(Color.outline.frame(width: 1))
        }.padding(.top, 20)
    }

    private var fixture: String {
        if let name = options.importedName { return name }
        if options.emailType == "MSG" { return "Choose MSG…" }
        if scenario == .html { return ["tech-article.html", "product-page.html", "custom.html"][options.presetIndex] }
        return ["business", "newsletter", "plain-text"][options.presetIndex] + "." + options.emailType.lowercased()
    }

    private var paperAndFixture: some View {
        GeometryReader { geo in
            HStack(spacing: 12) {
                paperMenu.frame(width: geo.size.width * 0.3925)
                Menu {
                    ForEach(scenario.presets.indices, id: \.self) { i in
                        if options.emailType != "MSG" { Button(scenario.presets[i]) { selectPreset(i) } }
                    }
                    Button("Choose file…") { picking = true }
                    if scenario == .email && options.emailType == "EML" && options.emailBytes == nil { Button("View source") { editing = true } }
                } label: { fieldLabel("Fixture", fixture) }
            }
        }.frame(height: 56)
    }

    private var paperMenu: some View {
        Menu {
            ForEach(Paper.allCases, id: \.self) { paper in Button(paper.rawValue) { options.paper = paper } }
            Toggle("Landscape", isOn: $options.landscape)
        } label: { fieldLabel("Paper size", options.paper.rawValue + (options.landscape ? " ↔" : "")) }
    }

    private func fieldLabel(_ label: String, _ value: String) -> some View {
        HStack(spacing: 4) {
            Text(value).font(.demo(16, 400)).foregroundColor(.ink).lineLimit(1).minimumScaleFactor(0.75)
            Spacer(minLength: 0)
            icon(.down, 24)
        }.padding(.leading, 16).padding(.trailing, 13).frame(height: 56).field(label)
            .accessibilityLabel("\(label): \(value)")
    }

    private var source: some View {
        let lines = options.html.prefix(1024).components(separatedBy: .newlines).prefix(5)
        return Button { editing = true } label: {
            VStack(alignment: .leading, spacing: 0) {
                ForEach(Array(lines.enumerated()), id: \.offset) { index, line in
                    Text(verbatim: line).font(.demo(14, 400, mono: true)).lineLimit(1).minimumScaleFactor(0.74)
                        .foregroundColor(line.contains("<p>") || line.contains("</p>") ? .ink : .demoPrimary)
                        .frame(height: 24).padding(.trailing, index == 0 ? 27 : 0)
                }
            }
            .padding(.horizontal, 15).padding(.top, 15)
            .frame(maxWidth: .infinity, minHeight: 151, maxHeight: 151, alignment: .topLeading)
            .overlay(alignment: .topTrailing) { icon(.expand, 19, .demoPrimary).padding(.top, 15).padding(.trailing, 18) }
            .field("HTML source").contentShape(Rectangle())
        }.accessibilityLabel("HTML source")
    }

    private var sourceEditor: some View {
        NavigationView {
            VStack(alignment: .leading, spacing: 16) {
                Text(scenario == .html ? "Edit the HTML to generate a PDF with PRINT or SCREEN media." : "Edit the UTF-8 EML below or import a binary MSG file in MSG mode. Attachments are not embedded.")
                    .font(.demo(14, 400))
                TextEditor(text: scenario == .html ? $options.html : $options.email)
                    .font(.demo(14, 400, mono: true)).autocorrectionDisabled(true).textInputAutocapitalization(.never)
            }.padding().navigationTitle(scenario == .html ? "HTML source" : "Email source")
                .navigationBarTitleDisplayMode(.inline)
                .toolbar { Button("Done") { editing = false } }
        }.navigationViewStyle(.stack)
    }

    private var advancedSource: some View {
        VStack(alignment: .leading, spacing: 22) {
            if scenario == .template {
                editor("Template", text: $options.template)
                editor("JSON data", text: $options.json)
            } else {
                TextField("Report title", text: $options.layoutTitle).padding().field("Report title")
                Stepper("Report rows: \(options.layoutRows)", value: $options.layoutRows, in: 1...200)
            }
            paperMenu
            Stepper("Margins: \(Int(options.margin)) pt", value: $options.margin, in: 18...96, step: 6)
        }
    }

    private func editor(_ title: String, text: Binding<String>) -> some View {
        TextEditor(text: text).font(.demo(14, 400, mono: true)).autocorrectionDisabled(true)
            .textInputAutocapitalization(.never).frame(height: 116).padding(10).field(title).accessibilityLabel(title)
    }

    private var switches: some View {
        VStack(spacing: 0) {
            if scenario == .email {
                Toggle("Include Headers", isOn: $options.emailHeaders)
                Toggle("Attachments", isOn: $options.emailAttachments)
                Toggle("Recover EML", isOn: $options.emailRecovery).disabled(options.emailType == "MSG")
                Toggle("Parse Diagnostics", isOn: $options.diagnostics)
            }
            if scenario == .layout {
                Text("Header/Footer unavailable for layout.").font(.footnote).padding()
            } else { Toggle("Header/Footer", isOn: $options.headerFooter) }
            if scenario == .html { Toggle("Document outline", isOn: $options.outline) }
        }.toggleStyle(DemoSwitch()).padding(.vertical, 3)
            .background(Color.layoutPanel, in: RoundedRectangle(cornerRadius: 16))
    }

    private func selectPreset(_ index: Int) {
        let defaults = SampleOptions()
        options.presetIndex = index
        options.importedName = nil
        options.emailBytes = nil
        switch scenario {
        case .html:
            if index == 0 { options.html = defaults.html }
            if index == 1 { options.html = "<article>\n  <h1>Field notebook</h1>\n  <p>Recycled paper · 96 pages</p>\n  <p>$12.00</p>\n</article>" }
        case .email:
            options.email = [defaults.email, "Subject: Newsletter\nFrom: Studio\n\nWelcome to our December issue.", "Subject: Plain text\n\nA short plain-text message."][index]
        case .template: options.template = defaults.template; options.json = defaults.json
        case .layout: options.layoutTitle = defaults.layoutTitle; options.layoutRows = defaults.layoutRows
        case .canvas: break
        }
    }

    private var importTypes: [UTType] {
        if scenario == .html { return [.html] }
        return [UTType(filenameExtension: options.emailType.lowercased()) ?? .data]
    }

    private func importFile(_ input: Result<URL, Error>) {
        do {
            let url = try input.get()
            let granted = url.startAccessingSecurityScopedResource()
            defer { if granted { url.stopAccessingSecurityScopedResource() } }
            let handle = try FileHandle(forReadingFrom: url)
            defer { try? handle.close() }
            let limit = scenario == .html ? 256 * 1024 : 32 * 1024 * 1024
            guard try handle.seekToEnd() <= UInt64(limit) else { throw DemoError("File exceeds the sample size limit.") }
            try handle.seek(toOffset: 0)
            let data = try handle.readToEnd() ?? Data()
            if scenario == .email {
                options.emailBytes = data
            } else {
                guard let source = String(data: data, encoding: .utf8) else { throw DemoError("Choose a UTF-8 text file.") }
                options.html = source
            }
            options.importedName = url.lastPathComponent
        } catch { self.error = error.localizedDescription }
    }

    private var progress: some View {
        ZStack {
            Color.scrim.opacity(85 / 255)
            ProgressDialog()
        }.accessibilityAddTraits(.isModal)
    }

    private func generate() {
        guard !generating else { return }
        if let denial = DemoLicense.shared.denial(scenario) { error = denial; return }
        generating = true
        render()
    }

    private func render() {
        let options = self.options
        let scenario = self.scenario
        Task { @MainActor in
            do { result = try await Task.detached(priority: .userInitiated) { try await SamplePDF.generate(scenario, options) }.value }
            catch { self.error = error.localizedDescription }
            generating = false
        }
    }
}

private struct ProgressDialog: View {
    @State private var spinning = false
    var body: some View {
        VStack(spacing: 22) {
            Circle().trim(from: 0, to: 0.725).stroke(Color.demoPrimary, lineWidth: 4.2).frame(width: 38, height: 38)
                .rotationEffect(.degrees(spinning ? 360 : 0)).frame(width: 42, height: 42)
                .onAppear { withAnimation(.linear(duration: 1).repeatForever(autoreverses: false)) { spinning = true } }
            Text("Generating PDF…").font(.demo(16))
        }.frame(width: 250, height: 152).background(Color.panel, in: RoundedRectangle(cornerRadius: 28))
    }
}

private struct CSSMarginSlider: View {
    @Binding var value: Double
    @Environment(\.layoutDirection) private var layoutDirection
    private let bounds = 0.0...96.0
    private let thumbWidth: CGFloat = 5
    private let trackGap: CGFloat = 5
    private var label: String { "\(Int(value)) CSS px" }

    var body: some View {
        VStack(alignment: .leading, spacing: 5) {
            HStack {
                Text("Margins").font(.demo(16)).accessibilityHidden(true)
                Spacer()
                demoBadge(label, .onPrimaryContainer, .primaryContainer).accessibilityIdentifier("margin-badge")
            }.padding(.horizontal, 2)
            GeometryReader { proxy in
                let width = proxy.size.width
                let halfThumb = thumbWidth / 2
                let travel = max(1, width - thumbWidth)
                let center = halfThumb + travel * CGFloat(value / bounds.upperBound)
                let activeWidth = max(0, center - halfThumb - trackGap)
                let remainingStart = min(width, center + halfThumb + trackGap)
                ZStack(alignment: .leading) {
                    Capsule().fill(Color.demoPrimary).frame(width: activeWidth, height: 12)
                    Capsule().fill(Color.panel).frame(width: width - remainingStart, height: 12)
                        .overlay(alignment: .trailing) {
                            if width - remainingStart >= 12 {
                                Circle().fill(Color.demoPrimary).frame(width: 4, height: 4).padding(.trailing, 7)
                            }
                        }.padding(.leading, remainingStart)
                    Capsule().fill(Color.demoPrimary).frame(width: thumbWidth, height: 38)
                        .padding(.leading, center - halfThumb)
                }
                .frame(width: width, height: proxy.size.height, alignment: .leading)
                .contentShape(Rectangle())
                .gesture(DragGesture(minimumDistance: 0).onChanged { drag in
                    let x = layoutDirection == .rightToLeft ? width - drag.location.x : drag.location.x
                    let fraction = min(1, max(0, (x - halfThumb) / travel))
                    value = (Double(fraction) * bounds.upperBound).rounded()
                })
            }
            .frame(height: 44).padding(.horizontal, 4)
            .accessibilityRepresentation {
                Slider(value: $value, in: bounds, step: 1) { Text("Margins") }
                    .accessibilityValue(label).accessibilityIdentifier("margin-slider")
            }
        }
    }
}
