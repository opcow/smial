// Draws the Smial icon (a round hobbit-hole door on a keycap) and writes
// smial.icns (macOS) and smial.ico (Windows) next to this file. Run on macOS:
//   swiftc icon/make_icon.swift -o /tmp/make_icon && /tmp/make_icon icon
import AppKit

let outDir = URL(fileURLWithPath: CommandLine.arguments.count > 1 ? CommandLine.arguments[1] : ".")
let space = CGColorSpace(name: CGColorSpace.sRGB)!

func rgb(_ hex: Int, _ a: CGFloat = 1) -> CGColor {
    CGColor(colorSpace: space, components: [CGFloat(hex >> 16 & 255) / 255,
        CGFloat(hex >> 8 & 255) / 255, CGFloat(hex & 255) / 255, a])!
}
func gradient(_ colors: [CGColor]) -> CGGradient {
    CGGradient(colorsSpace: space, colors: colors as CFArray, locations: nil)!
}
func rounded(_ r: CGRect, _ radius: CGFloat) -> CGPath {
    CGPath(roundedRect: r, cornerWidth: radius, cornerHeight: radius, transform: nil)
}
func circle(_ c: CGPoint, _ r: CGFloat) -> CGPath {
    CGPath(ellipseIn: CGRect(x: c.x - r, y: c.y - r, width: 2 * r, height: 2 * r), transform: nil)
}

// All coordinates are on a 1024 canvas, y up. inset=false fills the canvas
// (Windows icons have no margin convention; macOS wants an 824 body).
func draw(size: Int, inset: Bool) -> CGImage {
    let ctx = CGContext(data: nil, width: size, height: size, bitsPerComponent: 8, bytesPerRow: 0,
                        space: space, bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
    ctx.interpolationQuality = .high
    let px = CGFloat(size) / 1024
    ctx.scaleBy(x: px, y: px)
    if !inset {
        ctx.translateBy(x: 512, y: 512); ctx.scaleBy(x: 1.2, y: 1.2); ctx.translateBy(x: -512, y: -512)
    }
    let small = size <= 32

    func fill(_ p: CGPath, _ colors: [CGColor], from: CGPoint, to: CGPoint) {
        ctx.saveGState(); ctx.addPath(p); ctx.clip()
        ctx.drawLinearGradient(gradient(colors), start: from, end: to,
                               options: [.drawsBeforeStartLocation, .drawsAfterEndLocation])
        ctx.restoreGState()
    }
    func shadowed(_ p: CGPath, _ color: CGColor, dy: CGFloat, blur: CGFloat, _ shadow: CGColor) {
        ctx.saveGState()
        ctx.setShadow(offset: CGSize(width: 0, height: dy * px), blur: blur * px, color: shadow)
        ctx.addPath(p); ctx.setFillColor(color); ctx.fillPath()
        ctx.restoreGState()
    }

    // keycap: skirt, then the raised top face
    let body = CGRect(x: 100, y: 100, width: 824, height: 824)
    let skirt = rounded(body, 186)
    if inset { shadowed(skirt, rgb(0xB9A27C), dy: -10, blur: 22, rgb(0x000000, 0.35)) }
    fill(skirt, [rgb(0xDCC9A3), rgb(0xA98F66)], from: CGPoint(x: 0, y: 924), to: CGPoint(x: 0, y: 100))
    let face = rounded(CGRect(x: 158, y: 188, width: 708, height: 704), 150)
    shadowed(face, rgb(0xF3E8CF), dy: -8, blur: 26, rgb(0x5B4320, 0.45))
    fill(face, [rgb(0xFFF9EA), rgb(0xEBDCBB)], from: CGPoint(x: 0, y: 892), to: CGPoint(x: 0, y: 188))

    // door frame
    let c = CGPoint(x: 512, y: 540)
    shadowed(circle(c, 292), rgb(0x6B4224), dy: -10, blur: 24, rgb(0x3A2410, 0.5))
    fill(circle(c, 292), [rgb(0xA66B3C), rgb(0x643A1C)], from: CGPoint(x: 0, y: 832), to: CGPoint(x: 0, y: 248))
    ctx.addPath(circle(c, 240)); ctx.setFillColor(rgb(0x2E1B0C)); ctx.fillPath()

    // door
    let door = circle(c, 228)
    fill(door, [rgb(0x5DB04F), rgb(0x23682F)], from: CGPoint(x: 0, y: 768), to: CGPoint(x: 0, y: 312))
    ctx.saveGState(); ctx.addPath(door); ctx.clip()
    if !small {
        for x in stride(from: CGFloat(-152), through: 152, by: 76) where size >= 64 {
            ctx.setFillColor(rgb(0x123F1C, 0.55)); ctx.fill(CGRect(x: c.x + x - 4, y: 300, width: 8, height: 480))
            ctx.setFillColor(rgb(0xB6EFA0, 0.22)); ctx.fill(CGRect(x: c.x + x + 4, y: 300, width: 5, height: 480))
        }
        // inner edge shading, so the door sits inside its frame
        ctx.setShadow(offset: CGSize(width: 0, height: -10 * px), blur: 26 * px, color: rgb(0x000000, 0.55))
        ctx.addPath(circle(c, 400)); ctx.addPath(circle(c, 229))
        ctx.setFillColor(rgb(0x2E1B0C)); ctx.fillPath(using: .evenOdd)
    }
    ctx.restoreGState()

    // brass knob, dead center as in the book; larger at small sizes
    let k: CGFloat = small ? 74 : 50
    shadowed(circle(c, k), rgb(0xC98A1B), dy: -10, blur: 18, rgb(0x000000, 0.6))
    ctx.saveGState(); ctx.addPath(circle(c, k)); ctx.clip()
    ctx.drawRadialGradient(gradient([rgb(0xFFF3B8), rgb(0xF5C243), rgb(0xB87412)]),
        startCenter: CGPoint(x: c.x - k * 0.3, y: c.y + k * 0.35), startRadius: 0,
        endCenter: c, endRadius: k * 1.1, options: [.drawsAfterEndLocation])
    ctx.restoreGState()
    return ctx.makeImage()!
}

func png(_ size: Int, inset: Bool) -> Data {
    NSBitmapImageRep(cgImage: draw(size: size, inset: inset)).representation(using: .png, properties: [:])!
}

// .icns via iconutil
let set = FileManager.default.temporaryDirectory.appendingPathComponent("smial-\(getpid()).iconset")
try FileManager.default.createDirectory(at: set, withIntermediateDirectories: true)
for s in [16, 32, 128, 256, 512] {
    try png(s, inset: true).write(to: set.appendingPathComponent("icon_\(s)x\(s).png"))
    try png(s * 2, inset: true).write(to: set.appendingPathComponent("icon_\(s)x\(s)@2x.png"))
}
let p = Process()
p.executableURL = URL(fileURLWithPath: "/usr/bin/iconutil")
p.arguments = ["-c", "icns", set.path, "-o", outDir.appendingPathComponent("smial.icns").path]
try p.run(); p.waitUntilExit()
try FileManager.default.removeItem(at: set)
guard p.terminationStatus == 0 else { fatalError("iconutil failed") }

// .ico: header, directory, then PNG-encoded images
let sizes = [16, 24, 32, 48, 64, 128, 256]
let images = sizes.map { png($0, inset: false) }
var ico = Data()
func le16(_ v: Int) { ico.append(contentsOf: [UInt8(v & 255), UInt8(v >> 8 & 255)]) }
func le32(_ v: Int) { le16(v & 0xFFFF); le16(v >> 16) }
le16(0); le16(1); le16(sizes.count)
var offset = 6 + 16 * sizes.count
for (s, d) in zip(sizes, images) {
    ico.append(contentsOf: [UInt8(s & 255), UInt8(s & 255), 0, 0])  // 256 is stored as 0
    le16(1); le16(32); le32(d.count); le32(offset)
    offset += d.count
}
images.forEach { ico.append($0) }
try ico.write(to: outDir.appendingPathComponent("smial.ico"))
