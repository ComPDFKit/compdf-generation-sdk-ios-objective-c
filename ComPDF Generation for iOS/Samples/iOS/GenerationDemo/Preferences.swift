import SwiftUI
import UniformTypeIdentifiers
import class CPDFGeneration.GenerationLicense
import class ComPDFKit.CPDFKit

extension SampleOptions {
    static func defaults(for scenario: Scenario) -> SampleOptions {
        let store = UserDefaults.standard
        var options = SampleOptions(headerFooter: scenario == .html)
        options.paper = Paper(rawValue: store.string(forKey: "generation.paper") ?? "") ?? .a4
        options.author = store.string(forKey: "generation.author")?.trimmingCharacters(in: .whitespacesAndNewlines) ?? ""
        let margin = store.integer(forKey: "generation.margin")
        if [24, 32, 48].contains(margin) {
            options.htmlMarginCSSPixels = Double(margin)
            options.emailMarginCSSPixels = Double(margin)
            options.margin = Double(margin) * 0.75
        }
        if let mode = store.string(forKey: "generation.headers"), mode != "Auto" {
            options.headerFooter = mode == "On"
        }
        return options
    }
}

struct SettingsPage: View {
    @Environment(\.dismiss) private var dismiss
    @Binding var appearance: String
    @AppStorage("generation.paper") private var paper = Paper.a4.rawValue
    @AppStorage("generation.margin") private var margin = 0
    @AppStorage("generation.headers") private var headers = "Auto"
    @AppStorage("generation.author") private var author = ""
    @ObservedObject private var license = DemoLicense.shared
    @State private var importing = false

    private func version(_ type: AnyClass) -> String {
        Bundle(for: type).object(forInfoDictionaryKey: "CFBundleShortVersionString") as? String ?? "—"
    }

    @FocusState private var editing: Bool

    var body: some View {
        NavigationView {
            ScrollView {
                VStack(alignment: .leading, spacing: 20) {
                    group("Appearance") {
                        choices(["System", "Light", "Dark"], selection: $appearance)
                    }
                    group("PDF defaults") {
                        Text("Paper size")
                        choices(Paper.allCases.map(\.rawValue), selection: $paper)
                        Text("Margins · CSS px")
                        choices(["Auto", "24 px", "32 px", "48 px"], selection: Binding(get: {
                            margin == 0 ? "Auto" : "\(margin) px"
                        }, set: { margin = Int($0.prefix(2)) ?? 0 }))
                        Text("Header/Footer")
                        choices(["Auto", "On", "Off"], selection: $headers)
                        Text("Auto keeps each scenario’s original settings.")
                            .font(.demo(13, 400)).foregroundColor(.secondaryInk)
                        TextField("PDF author", text: $author).focused($editing)
                            .textFieldStyle(.roundedBorder).autocorrectionDisabled(true)
                            .onSubmit { editing = false }.accessibilityLabel("PDF author")
                        Button("Restore defaults") {
                            editing = false
                            appearance = "System"
                            paper = Paper.a4.rawValue
                            margin = 0
                            headers = "Auto"
                            author = ""
                        }.foregroundColor(.demoPrimary).frame(minHeight: 36)
                    }
                    group("SDK Information") {
                        HStack {
                            Text("Version")
                            Spacer()
                            demoBadge("Sample \(Bundle.main.infoDictionary?["CFBundleShortVersionString"] as? String ?? "2.0.0")")
                        }
                        Text("ComPDFKit \(version(CPDFKit.self))")
                        Text("CPDFGeneration \(version(GenerationLicense.self))")
                        Text(license.status).font(.demo(14, 400)).foregroundColor(.secondaryInk)
                        Button("Import iOS license") { importing = true }.disabled(license.checking)
                            .fileImporter(isPresented: $importing, allowedContentTypes: [.xml], onCompletion: license.load)
                    }
                    group("Company Information") {
                        link("Website", "https://www.compdf.com/")
                        link("About ComPDF", "https://www.compdf.com/company/about")
                        link("Contact Sales", "https://www.compdf.com/contact-sales")
                        link("Technical Support", "https://www.compdf.com/support")
                        link("support@compdf.com", "mailto:support@compdf.com")
                    }
                    HStack {
                        Spacer()
                        Link("Privacy Policy", destination: URL(string: "https://www.compdf.com/privacy-policy")!)
                        Text("·")
                        Link("Terms of Service", destination: URL(string: "https://www.compdf.com/terms-of-service")!)
                        Spacer()
                    }.font(.demo(14)).foregroundColor(.demoPrimary).padding(.bottom, 24)
                }.padding(16)
            }
            .accessibilityIdentifier("settings-list")
            .font(.demo(16)).foregroundColor(.ink).background(Color.surface.ignoresSafeArea())
            .navigationTitle("Settings").navigationBarTitleDisplayMode(.inline)
            .toolbar { ToolbarItem(placement: .confirmationAction) { Button("Done") { dismiss() } } }
        }.navigationViewStyle(.stack).tint(.demoPrimary)
    }

    private func choices(_ values: [String], selection: Binding<String>) -> some View {
        HStack(spacing: 2) {
            ForEach(values, id: \.self) { value in
                let active = selection.wrappedValue == value
                Button {
                    editing = false
                    selection.wrappedValue = value
                } label: {
                    Text(value).font(.demo(14)).lineLimit(1).minimumScaleFactor(0.75)
                        .foregroundColor(active ? .onPrimaryContainer : .secondaryInk)
                        .frame(maxWidth: .infinity, minHeight: 40)
                        .background(active ? Color.primaryContainer : .clear, in: Capsule())
                        .contentShape(Rectangle())
                }.buttonStyle(.plain).accessibilityAddTraits(active ? .isSelected : [])
            }
        }.padding(2).background(Color.surface, in: Capsule())
    }

    private func group<Content: View>(_ title: String, @ViewBuilder content: () -> Content) -> some View {
        VStack(alignment: .leading, spacing: 8) {
            Text(title).font(.demo(15)).foregroundColor(.demoPrimary).padding(.leading, 8)
            VStack(alignment: .leading, spacing: 10) { content() }
                .padding(14).frame(maxWidth: .infinity, alignment: .leading)
                .background(Color.layoutPanel, in: RoundedRectangle(cornerRadius: 16))
        }
    }

    private func link(_ title: String, _ url: String) -> some View {
        Link(destination: URL(string: url)!) {
            HStack {
                Text(verbatim: title).foregroundColor(.ink)
                Spacer()
                Image(systemName: "arrow.up.right").foregroundColor(.demoPrimary).accessibilityHidden(true)
            }.frame(minHeight: 36)
        }.accessibilityLabel(title)
    }
}
