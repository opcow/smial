#include "keycodes.h"
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <stdexcept>
#include <unordered_map>

static std::unordered_map<std::string, uint16_t> KC;
static std::vector<std::pair<std::string, uint16_t>> ENTRIES;
static std::unordered_map<uint16_t, std::string> DESC;

static void buildTables() {
    if (!KC.empty()) return;

    KC["NO"] = 0x00; KC["TRNS"] = 0x01;

    const char* alpha = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    for (int i = 0; alpha[i]; i++) KC[std::string(1, alpha[i])] = (uint16_t)(0x04 + i);

    const char* digits = "123456789";
    for (int i = 0; digits[i]; i++) KC[std::string(1, digits[i])] = (uint16_t)(0x1E + i);

    KC["0"]=0x27; KC["ENT"]=0x28; KC["ESC"]=0x29; KC["BSPC"]=0x2A; KC["TAB"]=0x2B;
    KC["SPC"]=0x2C; KC["MINS"]=0x2D; KC["EQL"]=0x2E; KC["LBRC"]=0x2F; KC["RBRC"]=0x30;
    KC["BSLS"]=0x31; KC["SCLN"]=0x33; KC["QUOT"]=0x34; KC["GRV"]=0x35; KC["COMM"]=0x36;
    KC["DOT"]=0x37; KC["SLSH"]=0x38; KC["CAPS"]=0x39; KC["PSCR"]=0x46; KC["SCRL"]=0x47;
    KC["PAUS"]=0x48; KC["INS"]=0x49; KC["HOME"]=0x4A; KC["PGUP"]=0x4B; KC["DEL"]=0x4C;
    KC["END"]=0x4D; KC["PGDN"]=0x4E; KC["RGHT"]=0x4F; KC["LEFT"]=0x50; KC["DOWN"]=0x51;
    KC["UP"]=0x52; KC["NUM"]=0x53;

    for (int i = 1; i <= 12; i++)  KC["F" + std::to_string(i)] = (uint16_t)(0x3A + (i - 1));
    for (int i = 13; i <= 24; i++) KC["F" + std::to_string(i)] = (uint16_t)(0x68 + (i - 13));

    KC["COLN"]=0x0233; KC["EXLM"]=0x021E; KC["AT"]=0x021F;   KC["HASH"]=0x0220;
    KC["DLR"]=0x0221;  KC["PERC"]=0x0222; KC["CIRC"]=0x0223; KC["AMPR"]=0x0224;
    KC["ASTR"]=0x0225; KC["LPRN"]=0x0226; KC["RPRN"]=0x0227; KC["UNDS"]=0x022D;
    KC["PLUS"]=0x022E; KC["LCBR"]=0x022F; KC["RCBR"]=0x0230; KC["PIPE"]=0x0231;
    KC["DQUO"]=0x0234; KC["TILD"]=0x0235; KC["LT"]=0x0236;   KC["GT"]=0x0237;
    KC["QUES"]=0x0238;

    KC["CW_TOGG"]=0x7C73; KC["QK_LOCK"]=0x7C59;
    KC["AS_DOWN"]=0x7C10; KC["AS_UP"]=0x7C11; KC["AS_RPT"]=0x7C12;
    KC["AS_ON"]=0x7C13;   KC["AS_OFF"]=0x7C14; KC["AS_TOGG"]=0x7C15;
    KC["QK_BOOT"]=0x7C00;  // enter DFU bootloader (e.g. as a combo output)

    // Modifiers
    KC["LCTL"]=0xE0; KC["LSFT"]=0xE1; KC["LALT"]=0xE2; KC["LGUI"]=0xE3;
    KC["RCTL"]=0xE4; KC["RSFT"]=0xE5; KC["RALT"]=0xE6; KC["RGUI"]=0xE7;
    // Multi-mod keys (QMK KC_HYPR = HYPR(KC_NO), KC_MEH = MEH(KC_NO)): modded keycodes
    // with no base key, so they work on any QMK firmware. Hyper is LCtl+LSft+LAlt+LGui;
    // Meh is LCtl+LSft+LAlt. Handy as shortcut prefixes nothing else uses.
    KC["HYPR"]=0x0F00; KC["MEH"]=0x0700;

    // Media / consumer / system (knob press defaults to MUTE = 0xA8)
    KC["PWR"]=0xA5;  KC["SLEP"]=0xA6; KC["WAKE"]=0xA7;
    KC["MUTE"]=0xA8; KC["VOLU"]=0xA9; KC["VOLD"]=0xAA;
    KC["MNXT"]=0xAB; KC["MPRV"]=0xAC; KC["MSTP"]=0xAD; KC["MPLY"]=0xAE; KC["MSEL"]=0xAF;
    KC["EJCT"]=0xB0; KC["MAIL"]=0xB1; KC["CALC"]=0xB2; KC["MYCM"]=0xB3;
    KC["WSCH"]=0xB4; KC["WHOM"]=0xB5; KC["WBAK"]=0xB6; KC["WFWD"]=0xB7;
    KC["WSTP"]=0xB8; KC["WREF"]=0xB9; KC["WFAV"]=0xBA;
    KC["MFFD"]=0xBB; KC["MRWD"]=0xBC; KC["BRIU"]=0xBD; KC["BRID"]=0xBE;
    KC["CPNL"]=0xBF; KC["ASST"]=0xC0; KC["MCTL"]=0xC1; KC["LPAD"]=0xC2;

    // RGB matrix controls (QK_RGB range, 0x7820)
    KC["RGB_TOG"]=0x7820;  KC["RGB_MOD"]=0x7821; KC["RGB_RMOD"]=0x7822;
    KC["RGB_HUI"]=0x7823;  KC["RGB_HUD"]=0x7824; KC["RGB_SAI"]=0x7825;
    KC["RGB_SAD"]=0x7826;  KC["RGB_VAI"]=0x7827; KC["RGB_VAD"]=0x7828;
    KC["RGB_SPI"]=0x7829;  KC["RGB_SPD"]=0x782A;

    // Magic: toggle N-key rollover (Keychron Fn+N)
    KC["NK_TOGG"]=0x7013;

    // International / JIS keys (plain HID usages; work on any board)
    KC["NUHS"]=0x32; KC["NUBS"]=0x64;
    KC["RO"]=0x87;   KC["KANA"]=0x88; KC["JYEN"]=0x89;
    KC["HENK"]=0x8A; KC["MHEN"]=0x8B; KC["HAEN"]=0x90; KC["HANJ"]=0x91;

    // Editing / application keys (plain HID usages; work on any board).
    // POWER (0x66) is the keyboard HID power usage, distinct from consumer PWR (0xA5).
    KC["APP"]=0x65;  KC["POWER"]=0x66; KC["EXEC"]=0x74; KC["HELP"]=0x75;
    KC["MENU"]=0x76; KC["SLCT"]=0x77;  KC["STOP"]=0x78; KC["AGIN"]=0x79;
    KC["UNDO"]=0x7A; KC["CUT"]=0x7B;   KC["COPY"]=0x7C; KC["PSTE"]=0x7D;
    KC["FIND"]=0x7E; KC["ERAS"]=0x99;

    // Mouse keys (QK_MOUSE range 0xCD-0xDF; need MOUSEKEY_ENABLE in firmware)
    KC["MS_UP"]=0xCD;   KC["MS_DOWN"]=0xCE; KC["MS_LEFT"]=0xCF; KC["MS_RGHT"]=0xD0;
    KC["MS_BTN1"]=0xD1; KC["MS_BTN2"]=0xD2; KC["MS_BTN3"]=0xD3; KC["MS_BTN4"]=0xD4;
    KC["MS_BTN5"]=0xD5; KC["MS_BTN6"]=0xD6; KC["MS_BTN7"]=0xD7; KC["MS_BTN8"]=0xD8;
    KC["MS_WHLU"]=0xD9; KC["MS_WHLD"]=0xDA; KC["MS_WHLL"]=0xDB; KC["MS_WHLR"]=0xDC;
    KC["MS_ACL0"]=0xDD; KC["MS_ACL1"]=0xDE; KC["MS_ACL2"]=0xDF;

    // Magic / Bootmagic GUI/Alt/Ctrl swaps (QK_MAGIC range; need Bootmagic in firmware).
    // Names match the firmware's canonical short aliases (keycodes.h).
    KC["GU_ON"]=0x7009;  KC["GU_OFF"]=0x700A; KC["GU_TOGG"]=0x700B;
    KC["AG_SWAP"]=0x7014; KC["AG_NORM"]=0x7015; KC["AG_TOGG"]=0x7016;
    KC["CG_SWAP"]=0x701B; KC["CG_NORM"]=0x701C; KC["CG_TOGG"]=0x701D;

    // Keychron vendor custom keycodes (QK_KB range, 0x7E00) — names match VIA
    const char* kc_custom[] = {
        "LOpt", "ROpt", "LCmd", "RCmd", "MCtrl", "LPad", "Task", "File",
        "SShot", "Cortana", "Siri", "BT1", "BT2", "BT3", "Batt"
    };
    for (int i = 0; i < (int)(sizeof(kc_custom)/sizeof(*kc_custom)); i++)
        KC[kc_custom[i]] = (uint16_t)(0x7E00 + i);

    // Layer-switch keycodes (stride 0x20, layer in low bits). Register the
    // first 8 layers for the picker; nameOf() decodes the full range.
    for (int l = 0; l < 8; l++) {
        std::string n = "(" + std::to_string(l) + ")";
        KC["TO" + n] = (uint16_t)(0x5200 | l);
        KC["MO" + n] = (uint16_t)(0x5220 | l);
        KC["DF" + n] = (uint16_t)(0x5240 | l);
        KC["TG" + n] = (uint16_t)(0x5260 | l);
    }

    // One-shot keycodes for the picker (the GUI builder also constructs these,
    // and nameOf() decodes the full ranges). OSM for the four left-hand mods;
    // OSL for the first 8 layers.
    const char* osm[] = {"LCTL","LSFT","LALT","LGUI"};
    for (int i = 0; i < 4; i++)
        KC["OSM(" + std::string(osm[i]) + ")"] = (uint16_t)(0x52A0 | (1 << i));
    for (int l = 0; l < 8; l++)
        KC["OSL(" + std::to_string(l) + ")"] = (uint16_t)(0x5280 | l);

    // One TDn per tap-dance slot (TD_SLOT_COUNT = 32 in the firmware keymap).
    for (int i = 0; i < 32; i++) KC["TD" + std::to_string(i)] = (uint16_t)(0x5700 | i);

    std::unordered_map<uint16_t, bool> seen;
    for (auto& [n, c] : KC) {
        if (seen[c]) continue;
        seen[c] = true;
        ENTRIES.push_back({n, c});
    }
    std::sort(ENTRIES.begin(), ENTRIES.end(),
              [](const auto& a, const auto& b) { return a.first < b.first; });
}

// 5-bit packed mod field <-> "+"-joined token form (LCTL/LSFT/.../RGUI).
std::string mods5ToStr(uint8_t mods) {
    static const char* L[4] = {"LCTL","LSFT","LALT","LGUI"};
    static const char* R[4] = {"RCTL","RSFT","RALT","RGUI"};
    bool right = mods & 0x10;
    std::string s;
    for (int i = 0; i < 4; i++)
        if (mods & (1 << i)) { if (!s.empty()) s += "+"; s += right ? R[i] : L[i]; }
    return s.empty() ? "0" : s;
}
uint8_t mods5FromStr(const std::string& s) {
    if (s == "0" || s.empty()) return 0;
    std::string up = s;
    std::transform(up.begin(), up.end(), up.begin(), [](unsigned char c){ return (char)toupper(c); });
    uint8_t m = 0;
    size_t start = 0;
    while (start <= up.size()) {
        size_t plus = up.find('+', start);
        std::string tok = up.substr(start, plus == std::string::npos ? std::string::npos : plus - start);
        if (!tok.empty()) {
            bool right = tok[0] == 'R';
            uint8_t bit;
            std::string t = tok.substr(1);
            if (t == "CTL") bit = 0; else if (t == "SFT") bit = 1;
            else if (t == "ALT") bit = 2; else if (t == "GUI") bit = 3;
            else throw std::runtime_error("Unknown modifier: " + tok);
            m |= (1 << bit) | (right ? 0x10 : 0);
        }
        if (plus == std::string::npos) break;
        start = plus + 1;
    }
    return m;
}

std::string nameOf(uint16_t code) {
    buildTables();
    if (code >= 0x5700 && code <= 0x57FF)
        return "TD" + std::to_string(code & 0xFF);
    if (code >= QK_MACRO && code <= QK_MACRO + 0xFF)
        return "MACRO" + std::to_string(code - QK_MACRO);
    // Layer-switch + one-shot-mod keycodes: <prefix>(arg), 0x20 stride
    switch (code & 0xFFE0) {
        case 0x5200: return "TO("  + std::to_string(code & 0x1F) + ")";
        case 0x5220: return "MO("  + std::to_string(code & 0x1F) + ")";
        case 0x5240: return "DF("  + std::to_string(code & 0x1F) + ")";
        case 0x5260: return "TG("  + std::to_string(code & 0x1F) + ")";
        case 0x5280: return "OSL(" + std::to_string(code & 0x1F) + ")";
        case 0x52A0: return "OSM(" + mods5ToStr(code & 0x1F) + ")";
        case 0x52C0: return "TT("  + std::to_string(code & 0x1F) + ")";
    }
    // Named entries first (catches modded aliases like DQUO = S(QUOT)).
    for (auto& [n, c] : ENTRIES)
        if (c == code) return n;
    // Mod-tap / layer-tap / modded keycodes (decoded as builder forms).
    if (code >= QK_MOD_TAP && code <= 0x3FFF)
        return "MT(" + mods5ToStr((code >> 8) & 0x1F) + "," + nameOf(code & 0xFF) + ")";
    if (code >= QK_LAYER_TAP && code <= 0x4FFF)
        return "LT(" + std::to_string((code >> 8) & 0xF) + "," + nameOf(code & 0xFF) + ")";
    if (code >= QK_MODS && code <= 0x1FFF)
        return "MOD(" + mods5ToStr((code >> 8) & 0x1F) + "," + nameOf(code & 0xFF) + ")";
    char buf[12];
    snprintf(buf, sizeof(buf), "0x%04X", code);
    return buf;
}

// Parse FUNC(args) builder forms. Returns true and sets out on match.
static bool parseFunc(const std::string& s, uint16_t& out) {
    auto inner = [&](const char* fn) -> std::string {
        std::string pfx = std::string(fn) + "(";
        if (s.rfind(pfx, 0) == 0 && s.back() == ')')
            return s.substr(pfx.size(), s.size() - pfx.size() - 1);
        return std::string("\x01");  // sentinel = no match
    };
    std::string a;
    if ((a = inner("MT")) != "\x01") {
        size_t c = a.find(',');
        out = (uint16_t)(QK_MOD_TAP | (mods5FromStr(a.substr(0, c)) << 8) | (kcParse(a.substr(c + 1)) & 0xFF));
        return true;
    }
    if ((a = inner("LT")) != "\x01") {
        size_t c = a.find(',');
        out = (uint16_t)(QK_LAYER_TAP | ((std::stoi(a.substr(0, c)) & 0xF) << 8) | (kcParse(a.substr(c + 1)) & 0xFF));
        return true;
    }
    if ((a = inner("OSM")) != "\x01") {
        out = (uint16_t)(QK_OSM | (mods5FromStr(a) & 0x1F));
        return true;
    }
    if ((a = inner("MOD")) != "\x01") {
        size_t c = a.find(',');
        // No base offset: QK_MODS (0x0100) is only the range start and equals the LCtl bit.
        out = (uint16_t)((mods5FromStr(a.substr(0, c)) << 8) | (kcParse(a.substr(c + 1)) & 0xFF));
        return true;
    }
    if ((a = inner("OSL")) != "\x01") { out = (uint16_t)(0x5280 | (std::stoi(a) & 0x1F)); return true; }
    return false;
}

uint16_t kcParse(const std::string& raw) {
    buildTables();
    std::string s = raw;
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c){ return (char)toupper(c); });
    if (s.rfind("KC_", 0) == 0) s = s.substr(3);
    uint16_t fn;
    if (parseFunc(s, fn)) return fn;
    if (s.rfind("TD", 0) == 0 && s.size() > 2 && std::isdigit((unsigned char)s[2]))
        return (uint16_t)(0x5700 | std::stoi(s.substr(2)));
    if (s.rfind("0X", 0) == 0)
        return (uint16_t)std::stoul(s, nullptr, 16);
    auto it = KC.find(s);
    if (it != KC.end()) return it->second;
    // Mixed-case names (Keychron LOpt/LCmd/MCtrl/...) never match the uppercased
    // input above; fall back to a case-insensitive scan.
    for (auto& [n, c] : KC) {
        if (n.size() != s.size()) continue;
        bool eq = true;
        for (size_t i = 0; i < n.size() && eq; i++)
            eq = toupper((unsigned char)n[i]) == (unsigned char)s[i];
        if (eq) return c;
    }
    throw std::runtime_error("Unknown keycode: " + raw);
}

const std::vector<std::pair<std::string, uint16_t>>& allKeycodes() {
    buildTables();
    return ENTRIES;
}

// VIA-style category derived from a keycode's value range. First match wins.
static const char* categoryOf(uint16_t c) {
    if (c == 0x00 || c == 0x01 || c == 0x7C73 || c == 0x7C59 ||
        (c >= 0x7C10 && c <= 0x7C15) || c == 0x7C00 || c == 0x7013) return "Special";
    if (c >= 0xCD && c <= 0xDF) return "Mouse";                            // mouse keys
    if (c == 0x32) return "Special";                                       // NUHS (groups w/ Intl)
    if (c >= 0x04 && c <= 0x1D) return "Alpha";                            // A-Z
    if (c >= 0xE0 && c <= 0xE7) return "Mods";                             // LCTL..RGUI
    if (c >= 0x7E00 && c <= 0x7E03) return "Mods";                         // Keychron Mac LOpt/ROpt/LCmd/RCmd
    if (c == 0x0F00 || c == 0x0700) return "Mods";                         // HYPR, MEH
    if ((c >= 0x3A && c <= 0x45) || (c >= 0x68 && c <= 0x73)) return "Fn"; // F1-F24
    if ((c >= 0x1E && c <= 0x27) || (c >= 0x2D && c <= 0x38) ||
        (c >= 0x0200 && c <= 0x02FF)) return "Symbols";                    // digits, punct, shifted
    if (c <= 0x53) return "Nav";                                            // ENT/ESC/TAB/SPC/CAPS/arrows/…
    if (c >= 0xA5 && c <= 0xC2) return "Media";
    if (c >= 0x5200 && c <= 0x52FF) return "Layers";
    if (c >= 0x7820 && c <= 0x782A) return "Lighting";
    if ((c >= 0x5700 && c <= 0x57FF) || (c >= 0x7E00 && c <= 0x7E0E)) return "Custom";
    return "Special";
}

// Natural order: embedded digit runs compare numerically (TD2 < TD10, F2 < F12).
static bool naturalLess(const std::string& a, const std::string& b) {
    size_t i = 0, j = 0;
    while (i < a.size() && j < b.size()) {
        bool da = isdigit((unsigned char)a[i]), db = isdigit((unsigned char)b[j]);
        if (da && db) {
            size_t ia = i, jb = j;
            while (ia < a.size() && isdigit((unsigned char)a[ia])) ia++;
            while (jb < b.size() && isdigit((unsigned char)b[jb])) jb++;
            long va = std::stol(a.substr(i, ia - i));
            long vb = std::stol(b.substr(j, jb - j));
            if (va != vb) return va < vb;
            i = ia; j = jb;
        } else {
            if (a[i] != b[j]) return a[i] < b[j];
            i++; j++;
        }
    }
    return (a.size() - i) < (b.size() - j);
}

const std::vector<KcCategory>& keycodeCategories() {
    static std::vector<KcCategory> CATS;
    if (!CATS.empty()) return CATS;
    buildTables();
    const char* order[] = {"Alpha","Fn","Symbols","Nav","Mods","Media","Mouse","Layers","Lighting","Special","Custom"};
    for (const char* name : order) {
        KcCategory cat{name, {}};
        for (auto& e : ENTRIES)
            if (std::string(categoryOf(e.second)) == name) cat.entries.push_back(e);
        std::string catName = name;
        if (catName == "Mods") {
            // Fixed left-then-right, Ctl→Sft→Alt→Gui order
            std::sort(cat.entries.begin(), cat.entries.end(), [](const auto& a, const auto& b) {
                // PC mods, then the Keychron Mac Option/Command keys (stock Mac layer).
                static const char* ord[] = {"LCTL","LSFT","LALT","LGUI","RCTL","RSFT","RALT","RGUI",
                                            "LOpt","LCmd","ROpt","RCmd","HYPR","MEH"};
                constexpr int N = (int)(sizeof(ord) / sizeof(*ord));
                int ai = N, bi = N;
                for (int i = 0; i < N; i++) {
                    if (a.first == ord[i]) ai = i;
                    if (b.first == ord[i]) bi = i;
                }
                return ai < bi;
            });
        } else if (catName == "Fn" || catName == "Nav") {
            // By code value → natural keyboard order (F1 before F2, ENT/ESC/… before arrows)
            std::sort(cat.entries.begin(), cat.entries.end(),
                      [](const auto& a, const auto& b) { return a.second < b.second; });
        } else {
            std::sort(cat.entries.begin(), cat.entries.end(),
                      [](const auto& a, const auto& b) { return naturalLess(a.first, b.first); });
        }
        if (!cat.entries.empty()) CATS.push_back(std::move(cat));
    }
    return CATS;
}

// Expand 5-bit mod field to full modifier names for use in descriptions.
static std::string mods5ToDesc(uint8_t mods) {
    static const char* L[4] = {"Left Control","Left Shift","Left Alt","Left GUI"};
    static const char* R[4] = {"Right Control","Right Shift","Right Alt","Right GUI"};
    bool right = mods & 0x10;
    std::string s;
    for (int i = 0; i < 4; i++)
        if (mods & (1 << i)) { if (!s.empty()) s += "+"; s += right ? R[i] : L[i]; }
    return s.empty() ? "none" : s;
}

static void buildDesc() {
    if (!DESC.empty()) return;
    buildTables();
    auto d = [](const char* name, const char* desc) {
        auto it = KC.find(name);
        if (it != KC.end()) DESC[it->second] = desc;
    };
    // Navigation / editing
    d("TRNS","Transparent (pass-through)"); d("NO","No key (blocked)");
    d("ENT","Enter");    d("ESC","Escape");    d("BSPC","Backspace");
    d("TAB","Tab");      d("SPC","Space");      d("CAPS","Caps Lock");
    d("PSCR","Print Screen"); d("SCRL","Scroll Lock"); d("PAUS","Pause/Break");
    d("INS","Insert");   d("HOME","Home");      d("PGUP","Page Up");
    d("DEL","Delete");   d("END","End");        d("PGDN","Page Down");
    d("RGHT","Right Arrow"); d("LEFT","Left Arrow"); d("DOWN","Down Arrow");
    d("UP","Up Arrow");  d("NUM","Num Lock");
    // Symbols — basic
    d("MINS","- (Minus)");    d("EQL","= (Equals)");     d("LBRC","[ (Left Bracket)");
    d("RBRC","] (Right Bracket)"); d("BSLS","\\ (Backslash)"); d("SCLN","; (Semicolon)");
    d("QUOT","' (Single Quote)"); d("GRV","` (Grave/Backtick)"); d("COMM",", (Comma)");
    d("DOT",". (Period)"); d("SLSH","/ (Slash)");
    // Symbols — shifted
    d("COLN",": (Colon)");    d("EXLM","! (Exclamation)"); d("AT","@ (At)");
    d("HASH","# (Hash)");     d("DLR","$ (Dollar)");     d("PERC","% (Percent)");
    d("CIRC","^ (Caret)");    d("AMPR","& (Ampersand)"); d("ASTR","* (Asterisk)");
    d("LPRN","( (Left Paren)"); d("RPRN",") (Right Paren)"); d("UNDS","_ (Underscore)");
    d("PLUS","+ (Plus)");     d("LCBR","{ (Left Brace)"); d("RCBR","} (Right Brace)");
    d("PIPE","| (Pipe)");     d("DQUO","\" (Double Quote)"); d("TILD","~ (Tilde)");
    d("LT","< (Less Than)");  d("GT","> (Greater Than)"); d("QUES","? (Question Mark)");
    // Modifiers
    d("LCTL","Left Control"); d("LSFT","Left Shift");  d("LALT","Left Alt / Option");
    d("LGUI","Left GUI (Win / Command)"); d("RCTL","Right Control"); d("RSFT","Right Shift");
    d("RALT","Right Alt / AltGr / Option");  d("RGUI","Right GUI (Win / Command)");
    d("HYPR","Hyper (Ctrl+Shift+Alt+GUI)");  d("MEH","Meh (Ctrl+Shift+Alt)");
    // Media / consumer
    d("PWR","Power");   d("SLEP","Sleep");  d("WAKE","Wake");
    d("MUTE","Mute");   d("VOLU","Volume Up"); d("VOLD","Volume Down");
    d("MNXT","Next Track"); d("MPRV","Previous Track"); d("MSTP","Stop Media");
    d("MPLY","Play/Pause"); d("MSEL","Media Select");   d("EJCT","Eject");
    d("MAIL","Open Mail");  d("CALC","Calculator");     d("MYCM","My Computer");
    d("WSCH","Web Search"); d("WHOM","Web Home");       d("WBAK","Web Back");
    d("WFWD","Web Forward"); d("WSTP","Web Stop");      d("WREF","Web Refresh");
    d("WFAV","Web Favorites"); d("MFFD","Fast Forward"); d("MRWD","Rewind");
    d("BRIU","Brightness Up"); d("BRID","Brightness Down");
    d("CPNL","Control Panel"); d("ASST","Assistant");
    d("MCTL","Mission Control"); d("LPAD","Launchpad");
    // RGB lighting
    d("RGB_TOG","RGB Toggle");       d("RGB_MOD","RGB Mode +");    d("RGB_RMOD","RGB Mode -");
    d("RGB_HUI","RGB Hue +");        d("RGB_HUD","RGB Hue -");
    d("RGB_SAI","RGB Saturation +"); d("RGB_SAD","RGB Saturation -");
    d("RGB_VAI","RGB Brightness +"); d("RGB_VAD","RGB Brightness -");
    d("RGB_SPI","RGB Speed +");      d("RGB_SPD","RGB Speed -");
    // Special / QMK
    d("CW_TOGG","Caps Word Toggle"); d("QK_LOCK","Key Lock (hold until re-pressed)");
    d("QK_BOOT","Enter Bootloader (DFU)"); d("NK_TOGG","N-Key Rollover Toggle");
    d("AS_ON","Auto-Shift On");    d("AS_OFF","Auto-Shift Off"); d("AS_TOGG","Auto-Shift Toggle");
    d("AS_UP","Auto-Shift Timeout +"); d("AS_DOWN","Auto-Shift Timeout -"); d("AS_RPT","Auto-Shift Repeat");
    // Keychron custom
    d("LOpt","Left Option (Mac)");   d("ROpt","Right Option (Mac)");
    d("LCmd","Left Command (Mac)");  d("RCmd","Right Command (Mac)");
    d("MCtrl","Mission Control");    d("LPad","Launchpad");
    d("Task","Task View (Windows)"); d("File","File Explorer");
    d("SShot","Screenshot");  d("Cortana","Cortana"); d("Siri","Siri");
    d("BT1","Bluetooth 1");   d("BT2","Bluetooth 2"); d("BT3","Bluetooth 3");
    d("Batt","Battery Level");
    // International / JIS
    d("NUHS","Non-US # and ~"); d("NUBS","Non-US \\ and |"); d("RO","JIS \\ and _ (Ro)");
    d("KANA","JIS Katakana/Hiragana"); d("JYEN","JPN Yen"); d("HENK","JIS Henkan");
    d("MHEN","JIS Muhenkan"); d("HAEN","HanYeong (Korean)"); d("HANJ","Hanja (Korean)");
    // Editing / application
    d("APP","Application/Menu key"); d("POWER","Power (keyboard)"); d("EXEC","Execute");
    d("HELP","Help"); d("MENU","Menu"); d("SLCT","Select"); d("STOP","Stop");
    d("AGIN","Again"); d("UNDO","Undo"); d("CUT","Cut"); d("COPY","Copy");
    d("PSTE","Paste"); d("FIND","Find"); d("ERAS","Alternate Erase");
    // Mouse
    d("MS_UP","Mouse Cursor Up"); d("MS_DOWN","Mouse Cursor Down");
    d("MS_LEFT","Mouse Cursor Left"); d("MS_RGHT","Mouse Cursor Right");
    d("MS_BTN1","Mouse Button 1"); d("MS_BTN2","Mouse Button 2");
    d("MS_BTN3","Mouse Button 3"); d("MS_BTN4","Mouse Button 4");
    d("MS_BTN5","Mouse Button 5"); d("MS_BTN6","Mouse Button 6");
    d("MS_BTN7","Mouse Button 7"); d("MS_BTN8","Mouse Button 8");
    d("MS_WHLU","Mouse Wheel Up"); d("MS_WHLD","Mouse Wheel Down");
    d("MS_WHLL","Mouse Wheel Left"); d("MS_WHLR","Mouse Wheel Right");
    d("MS_ACL0","Mouse Acceleration 0"); d("MS_ACL1","Mouse Acceleration 1");
    d("MS_ACL2","Mouse Acceleration 2");
    // Magic / Bootmagic
    d("GU_ON","Enable GUI"); d("GU_OFF","Disable GUI"); d("GU_TOGG","Toggle GUI");
    d("AG_SWAP","Swap Alt/GUI"); d("AG_NORM","Unswap Alt/GUI"); d("AG_TOGG","Toggle Alt/GUI");
    d("CG_SWAP","Swap Ctrl/GUI"); d("CG_NORM","Unswap Ctrl/GUI"); d("CG_TOGG","Toggle Ctrl/GUI");
}

std::string descOf(uint16_t code) {
    buildDesc();
    if (code >= 0x5700 && code <= 0x57FF)
        return "Tap-Dance slot " + std::to_string(code & 0xFF);
    if (code >= QK_MACRO && code <= QK_MACRO + 0xFF)
        return "Macro slot " + std::to_string(code - QK_MACRO);
    switch (code & 0xFFE0) {
        case 0x5200: return "Activate Layer "   + std::to_string(code & 0x1F);
        case 0x5220: return "Momentary Layer "  + std::to_string(code & 0x1F);
        case 0x5240: return "Set Default Layer "+ std::to_string(code & 0x1F);
        case 0x5260: return "Toggle Layer "     + std::to_string(code & 0x1F);
        case 0x5280: return "One-Shot Layer "   + std::to_string(code & 0x1F);
        case 0x52A0: return "One-Shot Mod: "    + mods5ToDesc(code & 0x1F);
        case 0x52C0: return "Tap-Toggle Layer " + std::to_string(code & 0x1F);
    }
    auto it = DESC.find(code);
    if (it != DESC.end()) return it->second;
    if (code >= QK_MOD_TAP && code <= 0x3FFF)
        return "Mod-Tap: " + mods5ToDesc((code >> 8) & 0x1F) + " / " + descOf(code & 0xFF);
    if (code >= QK_LAYER_TAP && code <= 0x4FFF)
        return "Layer-Tap: Layer " + std::to_string((code >> 8) & 0xF) + " / " + descOf(code & 0xFF);
    if (code >= QK_MODS && code <= 0x1FFF)
        return mods5ToDesc((code >> 8) & 0x1F) + " + " + descOf(code & 0xFF);
    return nameOf(code);
}
