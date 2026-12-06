// The client's key binding command, decompiled: "bind key command..." sets a key's binding.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kEmpty = 0x0082DFEB;     // ""
constexpr uint32_t kSpace = 0x0082D6E4;     // " "
constexpr uint32_t kArgc = 0x00934248;      // the command's argument count
constexpr uint32_t kArgv = 0x0092DF90;      // its arguments
constexpr uint32_t kBindings = 0x0093425C;  // the keys' binding strings (8 bytes a key)

uint32_t Argv(uint32_t i) { return i < title_global<uint32_t>(kArgc) ? title_global<uint32_t>(kArgv + i * 4) : kEmpty; }

uint32_t StrEnd(uint32_t s) {
    while (kernel::G<uint8_t>(s) != 0) s++;
    return s;
}

// strcat as the game inlines it (the terminator copied too)
void StrCat(uint32_t to, uint32_t from) {
    uint32_t end = StrEnd(to);
    for (;;) {
        const uint8_t ch = kernel::G<uint8_t>(from++);
        kernel::G<uint8_t>(end++) = ch;
        if (ch == 0) return;
    }
}

}  // namespace

// Key_Bind_f: "bind key command...": nothing with fewer than two arguments, nor for an unknown key
// (Key_StringToKeynum 0x2B3490), nor with no command; else the rest of the arguments joined with spaces (the
// command's own buffer) become the key's binding (its number lower-cased first; the old one freed, the bindings
// marked changed). With 0x8DCE70 set, a command holding 0x82DFA8 is replaced by 0x82DFB0 (via "%s" 0x82DDD4)
void Key_Bind_f() {
    const uint32_t argc = title_global<uint32_t>(kArgc);
    if (int32_t(argc) < 2) return;
    const uint32_t name = argc > 1 ? title_global<uint32_t>(kArgv + 4) : kEmpty;
    const uint32_t key = CallReg(&X86Context::edi, name, 0x002B3490, {});
    if (key == 0xFFFFFFFF) return;
    const uint32_t keynum = Call(0x001EED48, {key});  // tolower
    if (argc == 2) return;
    // the game's 0x400-byte buffer, in its frame (esp+0x18 under its four pushes)
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    const uint32_t buffer = entry - 0x400;
    c.esp = entry - 0x418;
    kernel::G<uint8_t>(buffer) = 0;
    for (uint32_t i = 2; int32_t(i) < int32_t(argc); i++) {
        StrCat(buffer, Argv(i));
        if (i != argc - 1) StrCat(buffer, kSpace);
    }
    if (title_global<uint8_t>(0x008DCE70) != 0 && Call(0x001EFB10, {buffer, 0x0082DFA8}) != 0)
        Call(0x001EE901, {buffer, 0x0082DDD4, 0x0082DFB0});
    if (keynum != 0xFFFFFFFF) {
        const uint32_t old = title_global<uint32_t>(kBindings + keynum * 8);
        if (old != 0) Call(0x000428D0, {old});
        title_global<uint32_t>(kBindings + keynum * 8) = CallReg(&X86Context::ebx, buffer, 0x00299C80, {});
        title_global<uint32_t>(0x009403EC) |= 1;
    }
    c.esp = entry;
}

}  // namespace decomp

DECOMP_FUNC(002C1C20) {
    decomp::Key_Bind_f();
    decomp::ReturnCdecl(ctx);
}
