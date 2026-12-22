import CoreText
import SwiftUI

extension Color {
    static let demoPrimary = adaptive(0x1A56DB, 0xB1C6FF)
    static let onPrimary = adaptive(0xFFFFFF, 0x002B77)
    static let surface = adaptive(0xFAF9FF, 0x111318)
    static let lowest = adaptive(0xFFFFFF, 0x0C0E13)
    static let low = adaptive(0xF3F5FD, 0x191C22)
    static let panel = adaptive(0xE3E7F3, 0x2C303A)
    static let ink = adaptive(0x171C28, 0xE4E7F2)
    static let secondaryInk = adaptive(0x485064, 0xC4C7D8)
    static let layoutPanel = adaptive(0xEDF0FA, 0x21252D)
    static let outline = adaptive(0x777F91, 0x959CAF)
    static let outlineVariant = adaptive(0xBFC6D6, 0x555D70)
    static let primaryContainer = adaptive(0xDCE7FF, 0x153F94)
    static let onPrimaryContainer = adaptive(0x103579, 0xDDE7FF)
    static let lavender = adaptive(0xE8E2FF, 0x493E71)
    static let purpleInk = adaptive(0x514080, 0xE8DEFF)
    static let mintPanel = adaptive(0xC2F2E5, 0x084F47)
    static let tealInk = adaptive(0x006955, 0x9AEBD6)
    static let peach = adaptive(0xFFE0CE, 0x68391E)
    static let rust = adaptive(0x9B430B, 0xFFBE96)
    static let scrim = adaptive(0x08122A, 0x08122A)

    private static func adaptive(_ light: UInt32, _ dark: UInt32) -> Color {
        Color(uiColor: UIColor { traits in
            let hex = traits.userInterfaceStyle == .dark ? dark : light
            return UIColor(red: CGFloat((hex >> 16) & 255) / 255,
                           green: CGFloat((hex >> 8) & 255) / 255,
                           blue: CGFloat(hex & 255) / 255, alpha: 1)
        })
    }
}

enum DemoFont {
    static func register() {
        for name in ["Roboto", "RobotoMono", "Symbols"] {
            guard let url = Bundle.main.url(forResource: name, withExtension: "ttf", subdirectory: "Fonts/\(name)") else {
                assertionFailure("Missing demo font: \(name)")
                continue
            }
            CTFontManagerRegisterFontsForURL(url as CFURL, .process, nil)
        }
    }

    static func face(_ size: CGFloat, weight: Int = 500, family: String = "Roboto") -> UIFont {
        let descriptor = UIFontDescriptor(name: "\(family)-Regular", size: size)
            .addingAttributes([kCTFontVariationAttribute as UIFontDescriptor.AttributeName: [0x77676874: weight]])
        return UIFont(descriptor: descriptor, size: size)
    }
}

extension Font {
    static func demo(_ size: CGFloat, _ weight: Int = 500, mono: Bool = false) -> Font {
        Font(DemoFont.face(size, weight: weight, family: mono ? "RobotoMono" : "Roboto"))
    }
}

enum Symbol: String {
    case dark = "\u{e51c}", light = "\u{e518}", forward = "\u{e5c8}", back = "\u{e5c4}", down = "\u{e5c5}"
    case code = "\u{e86f}", data = "\u{ead3}", mail = "\u{e159}", layout = "\u{e99b}", receipt = "\u{ef6e}"
    case truck = "\u{e558}", article = "\u{ef42}", check = "\u{e668}", expand = "\u{f1ce}", close = "\u{e5cd}"
    case pdf = "\u{e415}", inspect = "\u{f02f}", share = "\u{e6b8}", copy = "\u{e14d}", attachment = "\u{e226}"
}

func icon(_ symbol: Symbol, _ size: CGFloat, _ color: Color = .ink, weight: Int = 400) -> some View {
    Text(verbatim: symbol.rawValue)
        .font(Font(DemoFont.face(size, weight: weight, family: "MaterialSymbolsRounded")))
        .foregroundColor(color).fixedSize().frame(width: size, height: size).accessibilityHidden(true)
}

func iconButton(_ label: String, _ symbol: Symbol, size: CGFloat = 24, color: Color = .ink,
                action: @escaping () -> Void) -> some View {
    Button(action: action) {
        icon(symbol, size, color).frame(width: 44, height: 44).contentShape(Rectangle())
    }.accessibilityLabel(label)
}

func demoBadge(_ title: String, _ text: Color = .purpleInk, _ background: Color = .lavender) -> some View {
    Text(title).font(.demo(12, mono: true)).lineLimit(1).minimumScaleFactor(0.72)
        .foregroundColor(text).padding(.horizontal, 10).frame(height: 24).background(background, in: Capsule())
}

func chip(_ title: String, symbol: Symbol? = nil, selected: Bool = false, action: @escaping () -> Void) -> some View {
    Button(action: action) {
        HStack(spacing: 8) {
            if selected { icon(.check, 18, .onPrimaryContainer) }
            else if let symbol = symbol { icon(symbol, 18, .demoPrimary) }
            Text(title).font(.demo(14)).foregroundColor(selected ? .onPrimaryContainer : .ink)
        }
        .fixedSize().padding(.horizontal, 14).frame(height: 34)
        .background(selected ? Color.primaryContainer : Color.clear, in: Capsule())
        .overlay(Capsule().strokeBorder(selected ? Color.clear : Color.outlineVariant))
        .frame(height: 44).contentShape(Rectangle())
    }
    .accessibilityLabel(title).accessibilityAddTraits(selected ? .isSelected : [])
}

struct DemoSwitch: ToggleStyle {
    func makeBody(configuration: Configuration) -> some View {
        let on = configuration.isOn
        Button { configuration.isOn.toggle() } label: {
            HStack {
                configuration.label.font(.demo(16, 400))
                Spacer()
                Capsule().fill(on ? Color.demoPrimary : Color.panel)
                    .frame(width: 52, height: 32)
                    .overlay(Capsule().strokeBorder(on ? Color.clear : Color.outline, lineWidth: 2))
                    .overlay(alignment: on ? .trailing : .leading) {
                        Circle().fill(on ? Color.onPrimary : Color.outline)
                            .frame(width: on ? 24 : 20, height: on ? 24 : 20)
                            .overlay(icon(on ? .check : .close, 16, on ? .demoPrimary : .surface, weight: 600))
                            .padding(.horizontal, on ? 4 : 6)
                    }
            }
            .padding(.horizontal, 16).frame(height: 55).contentShape(Rectangle())
        }.accessibilityValue(on ? "On" : "Off")
    }
}

extension View {
    func field(_ label: String) -> some View {
        overlay(RoundedRectangle(cornerRadius: 12).strokeBorder(Color.outline))
            .overlay(alignment: .topLeading) {
                Text(label).font(.demo(12, 400)).foregroundColor(.secondaryInk)
                    .padding(.horizontal, 5).frame(height: 16).background(Color.surface)
                    .offset(x: 12, y: -8).accessibilityHidden(true)
            }
    }
}
