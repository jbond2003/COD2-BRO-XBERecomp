// Small script functions with C++ exception frames: script strings got through the script imports, call records,
// key tables and key array maps, entity script fields and spawns. Each keeps the game's SEH frame (fs:[0]).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// ScrString_EqualsInt: whether a script string (second argument) equals the text of an integer (0x11ded0, 0x11d820), under its SEH frame
void ScrString_EqualsInt(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00119A20 push 0xFFFFFFFF
    Push(c, 0x33AFD8u);  // 00119A22 push 0x33AFD8
    c.eax = R32(c.fs_base);  // 00119A27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00119A2D push eax
    W32(c.fs_base, c.esp);  // 00119A2E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00119A35 push ecx
    c.eax = R32(c.esp + 0x18u);  // 00119A36 mov eax, [esp+0x18]
    Push(c, c.ebx);  // 00119A3A push ebx
    Push(c, c.eax);  // 00119A3B push eax
    c.ecx = c.esp + 0x8u;  // 00119A3C lea ecx, [esp+0x08]
    CallAt(c, 0x0011DED0, 0x00119A45);  // 00119A40 call 0x0011DED0
    c.ecx = R32(c.esp + 0x18u);  // 00119A45 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 00119A49 push eax
    Push(c, c.ecx);  // 00119A4A push ecx
    W32(c.esp + 0x18u, 0x0u);  // 00119A4B mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D820, 0x00119A58);  // 00119A53 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 00119A58 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00119A5B lea ecx, [esp+0x04]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00119A5F mov bl, al
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00119A61 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00119A6E);  // 00119A69 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00119A6E mov ecx, [esp+0x08]
    SetLow8(c.eax, (c.ebx & 0xFF));  // 00119A72 mov al, bl
    c.ebx = Pop(c);  // 00119A74 pop ebx
    W32(c.fs_base, c.ecx);  // 00119A75 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00119A7C add esp, 0x10
    return Ret(c);  // 00119A7F ret
}

// ScrHandle_GetString2AA0: the script string the import 0x0922aa0 gives for the handle at ecx, copied into the result (first argument) and the temporary released; the result returned (ret 4)
void ScrHandle_GetString2AA0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00119A80 push 0xFFFFFFFF
    Push(c, 0x33B011u);  // 00119A82 push 0x33B011
    c.eax = R32(c.fs_base);  // 00119A87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00119A8D push eax
    W32(c.fs_base, c.esp);  // 00119A8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00119A95 sub esp, 0x08
    W32(c.esp, 0x0u);  // 00119A98 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 00119A9F mov eax, [ecx]
    Push(c, c.esi);  // 00119AA1 push esi
    Push(c, c.eax);  // 00119AA2 push eax
    c.ecx = c.esp + 0xCu;  // 00119AA3 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00119AA7 push ecx
    CallAt(c, R32(0x922AA0u), 0x00119AAE);  // 00119AA8 call [0x00922AA0]
    c.esp = c.esp + 0x8u;  // 00119AAE add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 00119AB1 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 00119AB5 push eax
    c.ecx = c.esi;  // 00119AB6 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 00119AB8 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x00119AC5);  // 00119AC0 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 00119AC5 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 00119AC9 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00119AD1 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x00119ADB);  // 00119AD6 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00119ADB mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 00119ADF mov eax, esi
    c.esi = Pop(c);  // 00119AE1 pop esi
    W32(c.fs_base, c.ecx);  // 00119AE2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00119AE9 add esp, 0x14
    return Ret(c, 0x4);  // 00119AEC ret 0x04
}

// ScrHandle_GetString2AE0: the script string the import 0x0922ae0 gives for the handle at ecx, copied into the result (first argument) and the temporary released; the result returned (ret 4)
void ScrHandle_GetString2AE0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00119B70 push 0xFFFFFFFF
    Push(c, 0x33B011u);  // 00119B72 push 0x33B011
    c.eax = R32(c.fs_base);  // 00119B77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00119B7D push eax
    W32(c.fs_base, c.esp);  // 00119B7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00119B85 sub esp, 0x08
    W32(c.esp, 0x0u);  // 00119B88 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 00119B8F mov eax, [ecx]
    Push(c, c.esi);  // 00119B91 push esi
    Push(c, c.eax);  // 00119B92 push eax
    c.ecx = c.esp + 0xCu;  // 00119B93 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00119B97 push ecx
    CallAt(c, R32(0x922AE0u), 0x00119B9E);  // 00119B98 call [0x00922AE0]
    c.esp = c.esp + 0x8u;  // 00119B9E add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 00119BA1 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 00119BA5 push eax
    c.ecx = c.esi;  // 00119BA6 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 00119BA8 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x00119BB5);  // 00119BB0 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 00119BB5 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 00119BB9 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00119BC1 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x00119BCB);  // 00119BC6 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00119BCB mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 00119BCF mov eax, esi
    c.esi = Pop(c);  // 00119BD1 pop esi
    W32(c.fs_base, c.ecx);  // 00119BD2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00119BD9 add esp, 0x14
    return Ret(c, 0x4);  // 00119BDC ret 0x04
}

// ScrHandle_GetString2AE8: the script string the import 0x0922ae8 gives for the handle at ecx, copied into the result (first argument) and the temporary released; the result returned (ret 4)
void ScrHandle_GetString2AE8(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00119BE0 push 0xFFFFFFFF
    Push(c, 0x33B011u);  // 00119BE2 push 0x33B011
    c.eax = R32(c.fs_base);  // 00119BE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00119BED push eax
    W32(c.fs_base, c.esp);  // 00119BEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00119BF5 sub esp, 0x08
    W32(c.esp, 0x0u);  // 00119BF8 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 00119BFF mov eax, [ecx]
    Push(c, c.esi);  // 00119C01 push esi
    Push(c, c.eax);  // 00119C02 push eax
    c.ecx = c.esp + 0xCu;  // 00119C03 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00119C07 push ecx
    CallAt(c, R32(0x922AE8u), 0x00119C0E);  // 00119C08 call [0x00922AE8]
    c.esp = c.esp + 0x8u;  // 00119C0E add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 00119C11 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 00119C15 push eax
    c.ecx = c.esi;  // 00119C16 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 00119C18 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x00119C25);  // 00119C20 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 00119C25 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 00119C29 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00119C31 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x00119C3B);  // 00119C36 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00119C3B mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 00119C3F mov eax, esi
    c.esi = Pop(c);  // 00119C41 pop esi
    W32(c.fs_base, c.ecx);  // 00119C42 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00119C49 add esp, 0x14
    return Ret(c, 0x4);  // 00119C4C ret 0x04
}

// ScrHandle_GetString2B10: the script string the import 0x0922b10 gives for the handle at ecx, copied into the result (first argument) and the temporary released; the result returned (ret 4)
void ScrHandle_GetString2B10(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00119C90 push 0xFFFFFFFF
    Push(c, 0x33B011u);  // 00119C92 push 0x33B011
    c.eax = R32(c.fs_base);  // 00119C97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00119C9D push eax
    W32(c.fs_base, c.esp);  // 00119C9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00119CA5 sub esp, 0x08
    W32(c.esp, 0x0u);  // 00119CA8 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 00119CAF mov eax, [ecx]
    Push(c, c.esi);  // 00119CB1 push esi
    Push(c, c.eax);  // 00119CB2 push eax
    c.ecx = c.esp + 0xCu;  // 00119CB3 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00119CB7 push ecx
    CallAt(c, R32(0x922B10u), 0x00119CBE);  // 00119CB8 call [0x00922B10]
    c.esp = c.esp + 0x8u;  // 00119CBE add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 00119CC1 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 00119CC5 push eax
    c.ecx = c.esi;  // 00119CC6 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 00119CC8 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x00119CD5);  // 00119CD0 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 00119CD5 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 00119CD9 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00119CE1 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x00119CEB);  // 00119CE6 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00119CEB mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 00119CEF mov eax, esi
    c.esi = Pop(c);  // 00119CF1 pop esi
    W32(c.fs_base, c.ecx);  // 00119CF2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00119CF9 add esp, 0x14
    return Ret(c, 0x4);  // 00119CFC ret 0x04
}

// ScrHandle_GetString2B28: the script string the import 0x0922b28 gives for the handle at ecx, copied into the result (first argument) and the temporary released; the result returned (ret 4)
void ScrHandle_GetString2B28(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00119DE0 push 0xFFFFFFFF
    Push(c, 0x33B011u);  // 00119DE2 push 0x33B011
    c.eax = R32(c.fs_base);  // 00119DE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00119DED push eax
    W32(c.fs_base, c.esp);  // 00119DEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00119DF5 sub esp, 0x08
    W32(c.esp, 0x0u);  // 00119DF8 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 00119DFF mov eax, [ecx]
    Push(c, c.esi);  // 00119E01 push esi
    Push(c, c.eax);  // 00119E02 push eax
    c.ecx = c.esp + 0xCu;  // 00119E03 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00119E07 push ecx
    CallAt(c, R32(0x922B28u), 0x00119E0E);  // 00119E08 call [0x00922B28]
    c.esp = c.esp + 0x8u;  // 00119E0E add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 00119E11 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 00119E15 push eax
    c.ecx = c.esi;  // 00119E16 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 00119E18 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x00119E25);  // 00119E20 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 00119E25 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 00119E29 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00119E31 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x00119E3B);  // 00119E36 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00119E3B mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 00119E3F mov eax, esi
    c.esi = Pop(c);  // 00119E41 pop esi
    W32(c.fs_base, c.ecx);  // 00119E42 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00119E49 add esp, 0x14
    return Ret(c, 0x4);  // 00119E4C ret 0x04
}

// ScrHandle_GetString2B48: the script string the import 0x0922b48 gives for the handle at ecx, copied into the result (first argument) and the temporary released; the result returned (ret 4)
void ScrHandle_GetString2B48(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00119E50 push 0xFFFFFFFF
    Push(c, 0x33B011u);  // 00119E52 push 0x33B011
    c.eax = R32(c.fs_base);  // 00119E57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00119E5D push eax
    W32(c.fs_base, c.esp);  // 00119E5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00119E65 sub esp, 0x08
    W32(c.esp, 0x0u);  // 00119E68 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 00119E6F mov eax, [ecx]
    Push(c, c.esi);  // 00119E71 push esi
    Push(c, c.eax);  // 00119E72 push eax
    c.ecx = c.esp + 0xCu;  // 00119E73 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00119E77 push ecx
    CallAt(c, R32(0x922B48u), 0x00119E7E);  // 00119E78 call [0x00922B48]
    c.esp = c.esp + 0x8u;  // 00119E7E add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 00119E81 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 00119E85 push eax
    c.ecx = c.esi;  // 00119E86 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 00119E88 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x00119E95);  // 00119E90 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 00119E95 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 00119E99 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00119EA1 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x00119EAB);  // 00119EA6 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00119EAB mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 00119EAF mov eax, esi
    c.esi = Pop(c);  // 00119EB1 pop esi
    W32(c.fs_base, c.ecx);  // 00119EB2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00119EB9 add esp, 0x14
    return Ret(c, 0x4);  // 00119EBC ret 0x04
}

// ScrHandle_GetString2B50: the script string the import 0x0922b50 gives for the handle at ecx, copied into the result (first argument) and the temporary released; the result returned (ret 4)
void ScrHandle_GetString2B50(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00119EF0 push 0xFFFFFFFF
    Push(c, 0x33B011u);  // 00119EF2 push 0x33B011
    c.eax = R32(c.fs_base);  // 00119EF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00119EFD push eax
    W32(c.fs_base, c.esp);  // 00119EFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00119F05 sub esp, 0x08
    W32(c.esp, 0x0u);  // 00119F08 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 00119F0F mov eax, [ecx]
    Push(c, c.esi);  // 00119F11 push esi
    Push(c, c.eax);  // 00119F12 push eax
    c.ecx = c.esp + 0xCu;  // 00119F13 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00119F17 push ecx
    CallAt(c, R32(0x922B50u), 0x00119F1E);  // 00119F18 call [0x00922B50]
    c.esp = c.esp + 0x8u;  // 00119F1E add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 00119F21 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 00119F25 push eax
    c.ecx = c.esi;  // 00119F26 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 00119F28 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x00119F35);  // 00119F30 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 00119F35 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 00119F39 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00119F41 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x00119F4B);  // 00119F46 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00119F4B mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 00119F4F mov eax, esi
    c.esi = Pop(c);  // 00119F51 pop esi
    W32(c.fs_base, c.ecx);  // 00119F52 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00119F59 add esp, 0x14
    return Ret(c, 0x4);  // 00119F5C ret 0x04
}

// ScrHandle_GetString2C18: the script string the import 0x0922c18 gives for the handle at ecx, copied into the result (first argument) and the temporary released; the result returned (ret 4)
void ScrHandle_GetString2C18(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011A030 push 0xFFFFFFFF
    Push(c, 0x33B011u);  // 0011A032 push 0x33B011
    c.eax = R32(c.fs_base);  // 0011A037 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011A03D push eax
    W32(c.fs_base, c.esp);  // 0011A03E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011A045 sub esp, 0x08
    W32(c.esp, 0x0u);  // 0011A048 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 0011A04F mov eax, [ecx]
    Push(c, c.esi);  // 0011A051 push esi
    Push(c, c.eax);  // 0011A052 push eax
    c.ecx = c.esp + 0xCu;  // 0011A053 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011A057 push ecx
    CallAt(c, R32(0x922C18u), 0x0011A05E);  // 0011A058 call [0x00922C18]
    c.esp = c.esp + 0x8u;  // 0011A05E add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 0011A061 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 0011A065 push eax
    c.ecx = c.esi;  // 0011A066 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 0011A068 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x0011A075);  // 0011A070 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 0011A075 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 0011A079 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011A081 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011A08B);  // 0011A086 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011A08B mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011A08F mov eax, esi
    c.esi = Pop(c);  // 0011A091 pop esi
    W32(c.fs_base, c.ecx);  // 0011A092 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011A099 add esp, 0x14
    return Ret(c, 0x4);  // 0011A09C ret 0x04
}

// ScrHandle_GetString2C28: the script string the import 0x0922c28 gives for the handle at ecx, copied into the result (first argument) and the temporary released; the result returned (ret 4)
void ScrHandle_GetString2C28(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011A0D0 push 0xFFFFFFFF
    Push(c, 0x33B011u);  // 0011A0D2 push 0x33B011
    c.eax = R32(c.fs_base);  // 0011A0D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011A0DD push eax
    W32(c.fs_base, c.esp);  // 0011A0DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011A0E5 sub esp, 0x08
    W32(c.esp, 0x0u);  // 0011A0E8 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 0011A0EF mov eax, [ecx]
    Push(c, c.esi);  // 0011A0F1 push esi
    Push(c, c.eax);  // 0011A0F2 push eax
    c.ecx = c.esp + 0xCu;  // 0011A0F3 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011A0F7 push ecx
    CallAt(c, R32(0x922C28u), 0x0011A0FE);  // 0011A0F8 call [0x00922C28]
    c.esp = c.esp + 0x8u;  // 0011A0FE add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 0011A101 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 0011A105 push eax
    c.ecx = c.esi;  // 0011A106 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 0011A108 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x0011A115);  // 0011A110 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 0011A115 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 0011A119 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011A121 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011A12B);  // 0011A126 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011A12B mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011A12F mov eax, esi
    c.esi = Pop(c);  // 0011A131 pop esi
    W32(c.fs_base, c.ecx);  // 0011A132 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011A139 add esp, 0x14
    return Ret(c, 0x4);  // 0011A13C ret 0x04
}

// ScrHandle_GetString2C40: the script string the import 0x0922c40 gives for the handle at ecx, copied into the result (first argument) and the temporary released; the result returned (ret 4)
void ScrHandle_GetString2C40(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011A170 push 0xFFFFFFFF
    Push(c, 0x33B011u);  // 0011A172 push 0x33B011
    c.eax = R32(c.fs_base);  // 0011A177 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011A17D push eax
    W32(c.fs_base, c.esp);  // 0011A17E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011A185 sub esp, 0x08
    W32(c.esp, 0x0u);  // 0011A188 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 0011A18F mov eax, [ecx]
    Push(c, c.esi);  // 0011A191 push esi
    Push(c, c.eax);  // 0011A192 push eax
    c.ecx = c.esp + 0xCu;  // 0011A193 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011A197 push ecx
    CallAt(c, R32(0x922C40u), 0x0011A19E);  // 0011A198 call [0x00922C40]
    c.esp = c.esp + 0x8u;  // 0011A19E add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 0011A1A1 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 0011A1A5 push eax
    c.ecx = c.esi;  // 0011A1A6 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 0011A1A8 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x0011A1B5);  // 0011A1B0 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 0011A1B5 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 0011A1B9 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011A1C1 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011A1CB);  // 0011A1C6 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011A1CB mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011A1CF mov eax, esi
    c.esi = Pop(c);  // 0011A1D1 pop esi
    W32(c.fs_base, c.ecx);  // 0011A1D2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011A1D9 add esp, 0x14
    return Ret(c, 0x4);  // 0011A1DC ret 0x04
}

// ScrValue_GetString267C: the script string the import 0x92267c gives for the second argument, copied into the result (first argument); the result returned
void ScrValue_GetString267C(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011A560 push 0xFFFFFFFF
    Push(c, 0x33B011u);  // 0011A562 push 0x33B011
    c.eax = R32(c.fs_base);  // 0011A567 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011A56D push eax
    W32(c.fs_base, c.esp);  // 0011A56E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011A575 sub esp, 0x08
    c.eax = R32(c.esp + 0x1Cu);  // 0011A578 mov eax, [esp+0x1C]
    Push(c, c.esi);  // 0011A57C push esi
    Push(c, c.eax);  // 0011A57D push eax
    c.ecx = c.esp + 0xCu;  // 0011A57E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011A582 push ecx
    W32(c.esp + 0xCu, 0x0u);  // 0011A583 mov dword ptr [esp+0x0C], 0x00
    CallAt(c, R32(0x92267Cu), 0x0011A591);  // 0011A58B call [0x0092267C]
    c.esp = c.esp + 0x8u;  // 0011A591 add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 0011A594 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 0011A598 push eax
    c.ecx = c.esi;  // 0011A599 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 0011A59B mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x0011A5A8);  // 0011A5A3 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 0011A5A8 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 0011A5AC mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011A5B4 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011A5BE);  // 0011A5B9 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011A5BE mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011A5C2 mov eax, esi
    c.esi = Pop(c);  // 0011A5C4 pop esi
    W32(c.fs_base, c.ecx);  // 0011A5C5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011A5CC add esp, 0x14
    return Ret(c);  // 0011A5CF ret
}

// ScrValue_GetString22D8: the script string filled by the import 0x9222d8 for the second argument, copied into the result (first argument); the result returned
void ScrValue_GetString22D8(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011A6B0 push 0xFFFFFFFF
    Push(c, 0x33DD41u);  // 0011A6B2 push 0x33DD41
    c.eax = R32(c.fs_base);  // 0011A6B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011A6BD push eax
    W32(c.fs_base, c.esp);  // 0011A6BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011A6C5 sub esp, 0x08
    Push(c, c.esi);  // 0011A6C8 push esi
    Push(c, 0x0u);  // 0011A6C9 push 0x00
    c.ecx = c.esp + 0x8u;  // 0011A6CB lea ecx, [esp+0x08]
    W32(c.esp + 0xCu, 0x0u);  // 0011A6CF mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D5D0, 0x0011A6DC);  // 0011A6D7 call 0x0011D5D0
    c.eax = R32(c.esp + 0x20u);  // 0011A6DC mov eax, [esp+0x20]
    Push(c, c.eax);  // 0011A6E0 push eax
    c.ecx = c.esp + 0x8u;  // 0011A6E1 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0011A6E5 push ecx
    W32(c.esp + 0x1Cu, 0x1u);  // 0011A6E6 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, R32(0x9222D8u), 0x0011A6F4);  // 0011A6EE call [0x009222D8]
    c.esi = R32(c.esp + 0x24u);  // 0011A6F4 mov esi, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 0011A6F8 add esp, 0x08
    c.edx = c.esp + 0x4u;  // 0011A6FB lea edx, [esp+0x04]
    Push(c, c.edx);  // 0011A6FF push edx
    c.ecx = c.esi;  // 0011A700 mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x0011A707);  // 0011A702 call 0x0011D5E0
    c.ecx = c.esp + 0x4u;  // 0011A707 lea ecx, [esp+0x04]
    W32(c.esp + 0x8u, 0x1u);  // 0011A70B mov dword ptr [esp+0x08], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011A713 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011A71D);  // 0011A718 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011A71D mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011A721 mov eax, esi
    c.esi = Pop(c);  // 0011A723 pop esi
    W32(c.fs_base, c.ecx);  // 0011A724 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011A72B add esp, 0x14
    return Ret(c);  // 0011A72E ret
}

// ScrString_AppendInt: the result (first argument) made from a text and an integer appended to it (0x11eb50, 0x11ec30); the result returned
void ScrString_AppendInt(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011A7D0 push 0xFFFFFFFF
    Push(c, 0x33DD41u);  // 0011A7D2 push 0x33DD41
    c.eax = R32(c.fs_base);  // 0011A7D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011A7DD push eax
    W32(c.fs_base, c.esp);  // 0011A7DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011A7E5 sub esp, 0x08
    c.eax = R32(c.esp + 0x1Cu);  // 0011A7E8 mov eax, [esp+0x1C]
    Push(c, c.esi);  // 0011A7EC push esi
    Push(c, c.eax);  // 0011A7ED push eax
    c.ecx = c.esp + 0x8u;  // 0011A7EE lea ecx, [esp+0x08]
    W32(c.esp + 0xCu, 0x0u);  // 0011A7F2 mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011EB50, 0x0011A7FF);  // 0011A7FA call 0x0011EB50
    c.ecx = R32(c.esp + 0x24u);  // 0011A7FF mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 0011A803 push ecx
    c.ecx = c.esp + 0x8u;  // 0011A804 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0x1u);  // 0011A808 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011EC30, 0x0011A815);  // 0011A810 call 0x0011EC30
    c.esi = R32(c.esp + 0x1Cu);  // 0011A815 mov esi, [esp+0x1C]
    c.edx = c.esp + 0x4u;  // 0011A819 lea edx, [esp+0x04]
    Push(c, c.edx);  // 0011A81D push edx
    c.ecx = c.esi;  // 0011A81E mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x0011A825);  // 0011A820 call 0x0011D5E0
    c.ecx = c.esp + 0x4u;  // 0011A825 lea ecx, [esp+0x04]
    W32(c.esp + 0x8u, 0x1u);  // 0011A829 mov dword ptr [esp+0x08], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011A831 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011A83B);  // 0011A836 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011A83B mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011A83F mov eax, esi
    c.esi = Pop(c);  // 0011A841 pop esi
    W32(c.fs_base, c.ecx);  // 0011A842 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011A849 add esp, 0x14
    return Ret(c);  // 0011A84C ret
}

// ScrLevel_Dtor: the script level object (vtable 0x7f5f4c) destroyed: its script strings (+0x194, +0x160, +0x114, +0xa4, +0x98, +0x64, +0x10) released and its block +0x130 freed, under its SEH frame
void ScrLevel_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0011A9B0 push 0xFFFFFFFF
    Push(c, 0x33DFDCu);  // 0011A9B2 push 0x33DFDC
    c.eax = R32(c.fs_base);  // 0011A9B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011A9BD push eax
    W32(c.fs_base, c.esp);  // 0011A9BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011A9C5 push ecx
    Push(c, c.esi);  // 0011A9C6 push esi
    c.esi = c.ecx;  // 0011A9C7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0011A9C9 mov [esp+0x04], esi
    W32(c.esi, 0x7F5F4Cu);  // 0011A9CD mov dword ptr [esi], 0x7F5F4C
    c.ecx = c.esi + 0x194u;  // 0011A9D3 lea ecx, [esi+0x194]
    W32(c.esp + 0x10u, 0x6u);  // 0011A9D9 mov dword ptr [esp+0x10], 0x06
    CallAt(c, 0x0011D640, 0x0011A9E6);  // 0011A9E1 call 0x0011D640
    c.ecx = c.esi + 0x160u;  // 0011A9E6 lea ecx, [esi+0x160]
    W8(c.esp + 0x10u, uint8_t(0x5u));  // 0011A9EC mov byte ptr [esp+0x10], 0x05
    CallAt(c, 0x0011D640, 0x0011A9F6);  // 0011A9F1 call 0x0011D640
    c.eax = R32(c.esi + 0x130u);  // 0011A9F6 mov eax, [esi+0x130]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x4u));  // 0011A9FE mov byte ptr [esp+0x10], 0x04
    if (ua != 0) {  // 0011AA03 jz 0x0011AA0E
        Push(c, c.eax);  // 0011AA05 push eax
        CallAt(c, 0x002F5E10, 0x0011AA0B);  // 0011AA06 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011AA0B add esp, 0x04
    }
    c.ecx = c.esi + 0x114u;  // 0011AA0E lea ecx, [esi+0x114]
    W8(c.esp + 0x10u, uint8_t(0x3u));  // 0011AA14 mov byte ptr [esp+0x10], 0x03
    CallAt(c, 0x0011D640, 0x0011AA1E);  // 0011AA19 call 0x0011D640
    c.ecx = c.esi + 0xA4u;  // 0011AA1E lea ecx, [esi+0xA4]
    W8(c.esp + 0x10u, uint8_t(0x2u));  // 0011AA24 mov byte ptr [esp+0x10], 0x02
    CallAt(c, 0x0011D640, 0x0011AA2E);  // 0011AA29 call 0x0011D640
    c.ecx = c.esi + 0x98u;  // 0011AA2E lea ecx, [esi+0x98]
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 0011AA34 mov byte ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x0011AA3E);  // 0011AA39 call 0x0011D640
    c.ecx = c.esi + 0x64u;  // 0011AA3E lea ecx, [esi+0x64]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0011AA41 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0011AA4B);  // 0011AA46 call 0x0011D640
    c.ecx = c.esi + 0x10u;  // 0011AA4B lea ecx, [esi+0x10]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0011AA4E mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0011AA5B);  // 0011AA56 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0011AA5B mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0011AA5F pop esi
    W32(c.fs_base, c.ecx);  // 0011AA60 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011AA67 add esp, 0x10
    return Ret(c);  // 0011AA6A ret
}

// ScrSystem_Dtor: the script system object (vtable 0x7f8b08) destroyed: its member +0x898 (0x45ec50) and blocks +0x880, +0x874 freed, then the base (0x11ad40), under its SEH frame
void ScrSystem_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0011B130 push 0xFFFFFFFF
    Push(c, 0x33F1C4u);  // 0011B132 push 0x33F1C4
    c.eax = R32(c.fs_base);  // 0011B137 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011B13D push eax
    W32(c.fs_base, c.esp);  // 0011B13E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011B145 push ecx
    Push(c, c.esi);  // 0011B146 push esi
    c.esi = c.ecx;  // 0011B147 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0011B149 mov [esp+0x04], esi
    W32(c.esi, 0x7F8B08u);  // 0011B14D mov dword ptr [esi], 0x7F8B08
    c.ecx = c.esi + 0x898u;  // 0011B153 lea ecx, [esi+0x898]
    W32(c.esp + 0x10u, 0x2u);  // 0011B159 mov dword ptr [esp+0x10], 0x02
    CallAt(c, 0x0045EC50, 0x0011B166);  // 0011B161 call 0x0045EC50
    c.eax = R32(c.esi + 0x880u);  // 0011B166 mov eax, [esi+0x880]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 0011B16E mov byte ptr [esp+0x10], 0x01
    if (ua != 0) {  // 0011B173 jz 0x0011B17E
        Push(c, c.eax);  // 0011B175 push eax
        CallAt(c, 0x002F5E10, 0x0011B17B);  // 0011B176 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011B17B add esp, 0x04
    }
    c.eax = R32(c.esi + 0x874u);  // 0011B17E mov eax, [esi+0x874]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0011B186 mov byte ptr [esp+0x10], 0x00
    if (ua != 0) {  // 0011B18B jz 0x0011B196
        Push(c, c.eax);  // 0011B18D push eax
        CallAt(c, 0x002F5E10, 0x0011B193);  // 0011B18E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011B193 add esp, 0x04
    }
    c.ecx = c.esi;  // 0011B196 mov ecx, esi
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0011B198 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011AD40, 0x0011B1A5);  // 0011B1A0 call 0x0011AD40
    c.ecx = R32(c.esp + 0x8u);  // 0011B1A5 mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0011B1A9 pop esi
    W32(c.fs_base, c.ecx);  // 0011B1AA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011B1B1 add esp, 0x10
    return Ret(c);  // 0011B1B4 ret
}

// ScrHandle_GetString2DC8: the script string the import 0x0922dc8 gives for the handle at ecx, copied into the result (first argument) and the temporary released; the result returned (ret 4)
void ScrHandle_GetString2DC8(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011B2D0 push 0xFFFFFFFF
    Push(c, 0x343101u);  // 0011B2D2 push 0x343101
    c.eax = R32(c.fs_base);  // 0011B2D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011B2DD push eax
    W32(c.fs_base, c.esp);  // 0011B2DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011B2E5 sub esp, 0x08
    W32(c.esp, 0x0u);  // 0011B2E8 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 0011B2EF mov eax, [ecx]
    Push(c, c.esi);  // 0011B2F1 push esi
    Push(c, c.eax);  // 0011B2F2 push eax
    c.ecx = c.esp + 0xCu;  // 0011B2F3 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011B2F7 push ecx
    CallAt(c, R32(0x922DC8u), 0x0011B2FE);  // 0011B2F8 call [0x00922DC8]
    c.esp = c.esp + 0x8u;  // 0011B2FE add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 0011B301 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 0011B305 push eax
    c.ecx = c.esi;  // 0011B306 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 0011B308 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x0011B315);  // 0011B310 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 0011B315 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 0011B319 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011B321 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011B32B);  // 0011B326 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011B32B mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011B32F mov eax, esi
    c.esi = Pop(c);  // 0011B331 pop esi
    W32(c.fs_base, c.ecx);  // 0011B332 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011B339 add esp, 0x14
    return Ret(c, 0x4);  // 0011B33C ret 0x04
}

// ScrHandle_GetString2D28: the script string the import 0x0922d28 gives for the handle at ecx, copied into the result (first argument) and the temporary released; the result returned (ret 4)
void ScrHandle_GetString2D28(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011CAE0 push 0xFFFFFFFF
    Push(c, 0x3586C1u);  // 0011CAE2 push 0x3586C1
    c.eax = R32(c.fs_base);  // 0011CAE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011CAED push eax
    W32(c.fs_base, c.esp);  // 0011CAEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011CAF5 sub esp, 0x08
    W32(c.esp, 0x0u);  // 0011CAF8 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 0011CAFF mov eax, [ecx]
    Push(c, c.esi);  // 0011CB01 push esi
    Push(c, c.eax);  // 0011CB02 push eax
    c.ecx = c.esp + 0xCu;  // 0011CB03 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011CB07 push ecx
    CallAt(c, R32(0x922D28u), 0x0011CB0E);  // 0011CB08 call [0x00922D28]
    c.esp = c.esp + 0x8u;  // 0011CB0E add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 0011CB11 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 0011CB15 push eax
    c.ecx = c.esi;  // 0011CB16 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 0011CB18 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x0011CB25);  // 0011CB20 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 0011CB25 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 0011CB29 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011CB31 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011CB3B);  // 0011CB36 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011CB3B mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011CB3F mov eax, esi
    c.esi = Pop(c);  // 0011CB41 pop esi
    W32(c.fs_base, c.ecx);  // 0011CB42 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011CB49 add esp, 0x14
    return Ret(c, 0x4);  // 0011CB4C ret 0x04
}

// ScriptStringRep_New: a script string representation made for a C text: its length counted, a block of the length plus the header rounded to 32 bytes (0x2fb3d0) set up (0x11d540); 0 for an empty or null text
void ScriptStringRep_New(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0011EFC0 push 0xFFFFFFFF
    Push(c, 0x36B008u);  // 0011EFC2 push 0x36B008
    c.eax = R32(c.fs_base);  // 0011EFC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011EFCD push eax
    W32(c.fs_base, c.esp);  // 0011EFCE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011EFD5 push ecx
    Push(c, c.ebx);  // 0011EFD6 push ebx
    c.eax = c.esp + 0x4u;  // 0011EFD7 lea eax, [esp+0x04]
    Push(c, c.edi);  // 0011EFDB push edi
    W32(c.esp + 0x8u, c.eax);  // 0011EFDC mov [esp+0x08], eax
    c.ebx = R32(c.esp + 0x1Cu);  // 0011EFE0 mov ebx, [esp+0x1C]
    c.edi = 0u;  // 0011EFE4 xor edi, edi
    ua = c.ebx;
    W32(c.esp + 0x14u, 0x0u);  // 0011EFE8 mov dword ptr [esp+0x14], 0x00
    if (ua == 0) goto loc_0011F009;  // 0011EFF0 jz 0x0011F009
    ua = uint32_t(R8(c.ebx)); ub = 0x0u;
    c.eax = c.ebx;  // 0011EFF5 mov eax, ebx
    if (ua == ub) goto loc_0011F009;  // 0011EFF7 jz 0x0011F009
    c.esp = c.esp;  // 0011EFF9 lea esp, [esp]
loc_0011F000:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 0011F000 mov cl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 0011F003 inc eax
    c.edi = c.edi + 1u;  // 0011F004 inc edi
    if ((c.ecx & 0xFF) != 0) goto loc_0011F000;  // 0011F007 jnz 0x0011F000
loc_0011F009:
    Push(c, c.esi);  // 0011F009 push esi
    c.esi = c.edi + 0x27u;  // 0011F00A lea esi, [edi+0x27]
    c.esi = c.esi & 0xFFFFFFE0u;  // 0011F00D and esi, 0xFFFFFFE0
    Push(c, 0x4u);  // 0011F010 push 0x04
    Push(c, c.esi);  // 0011F012 push esi
    CallAt(c, 0x002FB3D0, 0x0011F018);  // 0011F013 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 0011F018 add esp, 0x08
    ua = c.eax;
    c.ecx = c.esi - 0x6u;  // 0011F01D lea ecx, [esi-0x06]
    c.esi = Pop(c);  // 0011F020 pop esi
    if (ua != 0) {  // 0011F021 jz 0x0011F03E
        Push(c, c.ebx);  // 0011F023 push ebx
        Push(c, c.edi);  // 0011F024 push edi
        Push(c, c.ecx);  // 0011F025 push ecx
        c.ecx = c.eax;  // 0011F026 mov ecx, eax
        CallAt(c, 0x0011D540, 0x0011F02D);  // 0011F028 call 0x0011D540
        c.edi = Pop(c);  // 0011F02D pop edi
        c.ebx = Pop(c);  // 0011F02E pop ebx
        c.ecx = R32(c.esp + 0x4u);  // 0011F02F mov ecx, [esp+0x04]
        W32(c.fs_base, c.ecx);  // 0011F033 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x10u;  // 0011F03A add esp, 0x10
        return Ret(c);  // 0011F03D ret
    }
    c.ecx = R32(c.esp + 0xCu);  // 0011F03E mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 0011F042 pop edi
    c.eax = 0u;  // 0011F043 xor eax, eax
    c.ebx = Pop(c);  // 0011F045 pop ebx
    W32(c.fs_base, c.ecx);  // 0011F046 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011F04D add esp, 0x10
    return Ret(c);  // 0011F050 ret
}

// ScrHandle_GetString2DB8: the script string the import 0x0922db8 gives for the handle at ecx, copied into the result (first argument) and the temporary released; the result returned (ret 4)
void ScrHandle_GetString2DB8(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011F7B0 push 0xFFFFFFFF
    Push(c, 0x36B0A1u);  // 0011F7B2 push 0x36B0A1
    c.eax = R32(c.fs_base);  // 0011F7B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011F7BD push eax
    W32(c.fs_base, c.esp);  // 0011F7BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011F7C5 sub esp, 0x08
    W32(c.esp, 0x0u);  // 0011F7C8 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 0011F7CF mov eax, [ecx]
    Push(c, c.esi);  // 0011F7D1 push esi
    Push(c, c.eax);  // 0011F7D2 push eax
    c.ecx = c.esp + 0xCu;  // 0011F7D3 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011F7D7 push ecx
    CallAt(c, R32(0x922DB8u), 0x0011F7DE);  // 0011F7D8 call [0x00922DB8]
    c.esp = c.esp + 0x8u;  // 0011F7DE add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 0011F7E1 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 0011F7E5 push eax
    c.ecx = c.esi;  // 0011F7E6 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 0011F7E8 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x0011F7F5);  // 0011F7F0 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 0011F7F5 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 0011F7F9 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011F801 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011F80B);  // 0011F806 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011F80B mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011F80F mov eax, esi
    c.esi = Pop(c);  // 0011F811 pop esi
    W32(c.fs_base, c.ecx);  // 0011F812 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011F819 add esp, 0x14
    return Ret(c, 0x4);  // 0011F81C ret 0x04
}

// Scr_RegisterLevelVars: three level variables registered (import 0x9222e4) and the level's name set (import 0x922818) from the string 0x83b300
void Scr_RegisterLevelVars(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00121270 push 0xFFFFFFFF
    Push(c, 0x36B298u);  // 00121272 push 0x36B298
    c.eax = R32(c.fs_base);  // 00121277 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0012127D push eax
    W32(c.fs_base, c.esp);  // 0012127E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00121285 push ecx
    Push(c, 0x8236F4u);  // 00121286 push 0x8236F4
    Push(c, 0x838E68u);  // 0012128B push 0x838E68
    CallAt(c, R32(0x9222E4u), 0x00121296);  // 00121290 call [0x009222E4]
    Push(c, 0x8236C4u);  // 00121296 push 0x8236C4
    Push(c, 0x838E34u);  // 0012129B push 0x838E34
    CallAt(c, R32(0x9222E4u), 0x001212A6);  // 001212A0 call [0x009222E4]
    Push(c, 0x8236B8u);  // 001212A6 push 0x8236B8
    Push(c, 0x832FB4u);  // 001212AB push 0x832FB4
    CallAt(c, R32(0x9222E4u), 0x001212B6);  // 001212B0 call [0x009222E4]
    c.esp = c.esp + 0x18u;  // 001212B6 add esp, 0x18
    Push(c, 0x83B300u);  // 001212B9 push 0x83B300
    c.ecx = c.esp + 0x4u;  // 001212BE lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x001212C7);  // 001212C2 call 0x0011EB50
    c.ecx = R32(0x922EECu);  // 001212C7 mov ecx, [0x00922EEC]
    c.eax = c.esp;  // 001212CD lea eax, [esp]
    Push(c, c.eax);  // 001212D0 push eax
    Push(c, c.ecx);  // 001212D1 push ecx
    W32(c.esp + 0x14u, 0x0u);  // 001212D2 mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x922818u), 0x001212E0);  // 001212DA call [0x00922818]
    c.esp = c.esp + 0x8u;  // 001212E0 add esp, 0x08
    c.ecx = c.esp;  // 001212E3 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 001212E6 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001212F3);  // 001212EE call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 001212F3 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 001212F7 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001212FE add esp, 0x10
    return Ret(c);  // 00121301 ret
}

// Scr_TraceDown: a trace from the point given straight down (the z offset from 0x83eeac and 0x83ec28) through the import 0x922414; the hit position written to the first argument
void Scr_TraceDown(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00121420 push 0xFFFFFFFF
    Push(c, 0x36B2AAu);  // 00121422 push 0x36B2AA
    c.eax = R32(c.fs_base);  // 00121427 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0012142D push eax
    W32(c.fs_base, c.esp);  // 0012142E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 00121435 sub esp, 0x3C
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 00121438 movss xmm0, dword ptr [esp+0x5C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EEACu);  // 0012143E addss xmm0, [0x0083EEAC]
    LoadSS(c, 1, R32(c.esp + 0x58u));  // 00121446 movss xmm1, dword ptr [esp+0x58]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EC28u);  // 0012144C subss xmm0, [0x0083EC28]
    LoadSS(c, 2, R32(c.esp + 0x54u));  // 00121454 movss xmm2, dword ptr [esp+0x54]
    Push(c, c.esi);  // 0012145A push esi
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 0012145B movss [esp+0x08], xmm1
    c.ecx = R32(c.esp + 0x8u);  // 00121461 mov ecx, [esp+0x08]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00121465 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0012146B movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0xCu);  // 00121473 mov edx, [esp+0x0C]
    W32(c.esp + 0x4u, c.xmm[2].u[0]);  // 00121477 movss [esp+0x04], xmm2
    c.eax = R32(c.esp + 0x4u);  // 0012147D mov eax, [esp+0x04]
    c.esi = 0u;  // 00121481 xor esi, esi
    W32(c.esp + 0x14u, c.ecx);  // 00121483 mov [esp+0x14], ecx
    Push(c, c.esi);  // 00121487 push esi
    c.ecx = c.esp + 0x40u;  // 00121488 lea ecx, [esp+0x40]
    W32(c.esp + 0x14u, c.eax);  // 0012148C mov [esp+0x14], eax
    W32(c.esp + 0x1Cu, c.edx);  // 00121490 mov [esp+0x1C], edx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00121494 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0012149A movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 001214A0 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.esi);  // 001214A6 mov [esp+0x30], esi
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 001214AA movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 001214B0 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 001214B6 movss [esp+0x3C], xmm0
    CallAt(c, 0x0011D5D0, 0x001214C1);  // 001214BC call 0x0011D5D0
    Push(c, c.esi);  // 001214C1 push esi
    Push(c, c.esi);  // 001214C2 push esi
    c.eax = c.esp + 0x18u;  // 001214C3 lea eax, [esp+0x18]
    Push(c, c.eax);  // 001214C7 push eax
    c.ecx = c.esp + 0x64u;  // 001214C8 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 001214CC push ecx
    c.edx = c.esp + 0x2Cu;  // 001214CD lea edx, [esp+0x2C]
    Push(c, c.edx);  // 001214D1 push edx
    W32(c.esp + 0x5Cu, c.esi);  // 001214D2 mov [esp+0x5C], esi
    CallAt(c, R32(0x922414u), 0x001214DC);  // 001214D6 call [0x00922414]
    c.esi = R32(c.esp + 0x64u);  // 001214DC mov esi, [esp+0x64]
    c.ecx = R32(c.esp + 0x34u);  // 001214E0 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 001214E4 mov edx, [esp+0x38]
    c.eax = c.esi;  // 001214E8 mov eax, esi
    W32(c.eax, c.ecx);  // 001214EA mov [eax], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 001214EC mov ecx, [esp+0x3C]
    W32(c.eax + 0x4u, c.edx);  // 001214F0 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 001214F3 mov [eax+0x08], ecx
    c.esp = c.esp + 0x14u;  // 001214F6 add esp, 0x14
    c.ecx = c.esp + 0x3Cu;  // 001214F9 lea ecx, [esp+0x3C]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 001214FD mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0012150A);  // 00121505 call 0x0011D640
    c.ecx = R32(c.esp + 0x40u);  // 0012150A mov ecx, [esp+0x40]
    c.eax = c.esi;  // 0012150E mov eax, esi
    c.esi = Pop(c);  // 00121510 pop esi
    W32(c.fs_base, c.ecx);  // 00121511 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x48u;  // 00121518 add esp, 0x48
    return Ret(c);  // 0012151B ret
}

// Scr_SetArgFlags: the strings of the argument key 0xd786b4c gathered (0x11f5d0) and each entity among them given the flag 0x78b19de2 (import 0x9221a4)
void Scr_SetArgFlags(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00135ED0 push 0xFFFFFFFF
    Push(c, 0x36BB78u);  // 00135ED2 push 0x36BB78
    c.eax = R32(c.fs_base);  // 00135ED7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00135EDD push eax
    W32(c.fs_base, c.esp);  // 00135EDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00135EE5 sub esp, 0x0C
    Push(c, c.ebx);  // 00135EE8 push ebx
    Push(c, c.esi);  // 00135EE9 push esi
    c.ebx = 0u;  // 00135EEA xor ebx, ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00135EEC mov [esp+0x1C], ebx
    W32(c.esp + 0x8u, c.ebx);  // 00135EF0 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 00135EF4 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00135EF8 mov [esp+0x10], ebx
    Push(c, c.ebx);  // 00135EFC push ebx
    c.ecx = c.esp + 0xCu;  // 00135EFD lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00135F01 push ecx
    c.eax = 0xD786B4Cu;  // 00135F02 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00135F07 push eax
    c.edx = c.esp + 0x34u;  // 00135F08 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00135F0C push edx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 00135F0D mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011F5D0, 0x00135F17);  // 00135F12 call 0x0011F5D0
    c.ecx = R32(c.esp + 0x20u);  // 00135F17 mov ecx, [esp+0x20]
    c.eax = 0u;  // 00135F1B xor eax, eax
    c.esp = c.esp + 0x10u;  // 00135F1D add esp, 0x10
    c.esi = 0u;  // 00135F20 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00135F24 setnle al
    if (c.eax == c.ebx) goto loc_00135F76;  // 00135F29 jz 0x00135F76
    goto loc_00135F30;  // 00135F2B jmp 0x00135F30
loc_00135F30:
    if (c.esi < c.ecx) {  // 00135F32 jnb 0x00135F3D
        c.eax = R32(c.esp + 0x8u);  // 00135F34 mov eax, [esp+0x08]
        c.eax = c.eax + c.esi * 4;  // 00135F38 lea eax, [eax+esi*4]
        goto loc_00135F55;  // 00135F3B jmp 0x00135F55
    }
    c.eax = c.esi + 0x1u;  // 00135F3D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00135F40 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00135F43 push ecx
    Push(c, c.eax);  // 00135F44 push eax
    c.ecx = c.esp + 0x10u;  // 00135F45 lea ecx, [esp+0x10]
    CallAt(c, 0x00015A90, 0x00135F4E);  // 00135F49 call 0x00015A90
    c.edx = R32(c.esp + 0x8u);  // 00135F4E mov edx, [esp+0x08]
    c.eax = c.edx + c.esi * 4;  // 00135F52 lea eax, [edx+esi*4]
loc_00135F55:
    c.eax = R32(c.eax);  // 00135F55 mov eax, [eax]
    Push(c, 0x78B19DE2u);  // 00135F57 push 0x78B19DE2
    Push(c, c.eax);  // 00135F5C push eax
    CallAt(c, R32(0x9221A4u), 0x00135F63);  // 00135F5D call [0x009221A4]
    c.ecx = R32(c.esp + 0x18u);  // 00135F63 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x8u;  // 00135F67 add esp, 0x08
    c.esi = c.esi + 1u;  // 00135F6A inc esi
    c.eax = 0u;  // 00135F6B xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00135F6F setl al
    if (c.eax != c.ebx) goto loc_00135F30;  // 00135F74 jnz 0x00135F30
loc_00135F76:
    c.eax = R32(c.esp + 0x8u);  // 00135F76 mov eax, [esp+0x08]
    c.esi = Pop(c);  // 00135F7A pop esi
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 00135F7B mov byte ptr [esp+0x18], bl
    ua = c.eax; ub = c.ebx;
    c.ebx = Pop(c);  // 00135F81 pop ebx
    if (ua != ub) {  // 00135F82 jz 0x00135F8D
        Push(c, c.eax);  // 00135F84 push eax
        CallAt(c, 0x002F5E10, 0x00135F8A);  // 00135F85 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00135F8A add esp, 0x04
    }
    c.ecx = c.esp + 0x20u;  // 00135F8D lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00135F91 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00135F9E);  // 00135F99 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00135F9E mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 00135FA2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 00135FA9 add esp, 0x18
    return Ret(c);  // 00135FAC ret
}

// Scr_CountArgMatches: the strings of the argument key 0xa106e9bd gathered (0x11f5d0) and each compared (0x119ef0, 0x11d7c0) with 0x824734
void Scr_CountArgMatches(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00138A40 push 0xFFFFFFFF
    Push(c, 0x36BE94u);  // 00138A42 push 0x36BE94
    c.eax = R32(c.fs_base);  // 00138A47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00138A4D push eax
    W32(c.fs_base, c.esp);  // 00138A4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00138A55 sub esp, 0x14
    Push(c, c.ebx);  // 00138A58 push ebx
    Push(c, c.ebp);  // 00138A59 push ebp
    Push(c, c.esi);  // 00138A5A push esi
    Push(c, c.edi);  // 00138A5B push edi
    c.edi = 0u;  // 00138A5C xor edi, edi
    W32(c.esp + 0x18u, c.edi);  // 00138A5E mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 00138A62 mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 00138A66 mov [esp+0x20], edi
    Push(c, 0x82473Cu);  // 00138A6A push 0x82473C
    c.ecx = c.esp + 0x14u;  // 00138A6F lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.edi);  // 00138A73 mov [esp+0x30], edi
    CallAt(c, 0x0011EB50, 0x00138A7C);  // 00138A77 call 0x0011EB50
    Push(c, c.edi);  // 00138A7C push edi
    c.ecx = c.esp + 0x1Cu;  // 00138A7D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00138A81 push ecx
    c.eax = 0xA106E9BDu;  // 00138A82 mov eax, 0xA106E9BD
    Push(c, c.eax);  // 00138A87 push eax
    c.edx = c.esp + 0x1Cu;  // 00138A88 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00138A8C push edx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 00138A8D mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011F5D0, 0x00138A97);  // 00138A92 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00138A97 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00138A9A lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 00138A9E mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x00138AA8);  // 00138AA3 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 00138AA8 mov ecx, [esp+0x20]
    c.eax = 0u;  // 00138AAC xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 00138AB0 setnle al
    if (c.eax == c.edi) goto loc_00138B6D;  // 00138AB5 jz 0x00138B6D
    c.esi = 0x1u;  // 00138ABB mov esi, 0x01
loc_00138AC0:
    c.ebp = c.esi - 0x1u;  // 00138AC0 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 00138AC5 jnb 0x00138AD0
        c.eax = R32(c.esp + 0x18u);  // 00138AC7 mov eax, [esp+0x18]
        c.ecx = c.edi + c.eax * 1;  // 00138ACB lea ecx, [edi+eax*1]
        goto loc_00138AE5;  // 00138ACE jmp 0x00138AE5
    }
    c.ecx = c.esi + 0x3u;  // 00138AD0 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00138AD3 push ecx
    Push(c, c.esi);  // 00138AD4 push esi
    c.ecx = c.esp + 0x20u;  // 00138AD5 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00138ADE);  // 00138AD9 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00138ADE mov edx, [esp+0x18]
    c.ecx = c.edi + c.edx * 1;  // 00138AE2 lea ecx, [edi+edx*1]
loc_00138AE5:
    c.eax = c.esp + 0x10u;  // 00138AE5 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00138AE9 push eax
    CallAt(c, 0x00119EF0, 0x00138AEF);  // 00138AEA call 0x00119EF0
    Push(c, 0x824734u);  // 00138AEF push 0x824734
    Push(c, c.eax);  // 00138AF4 push eax
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 00138AF5 mov byte ptr [esp+0x34], 0x02
    CallAt(c, 0x0011D7C0, 0x00138AFF);  // 00138AFA call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00138AFF add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00138B02 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00138B06 mov bl, al
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 00138B08 mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x00138B12);  // 00138B0D call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00138B51;  // 00138B14 jz 0x00138B51
    if (c.ebp < R32(c.esp + 0x20u)) {  // 00138B1A jnb 0x00138B25
        c.ecx = R32(c.esp + 0x18u);  // 00138B1C mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 00138B20 lea eax, [edi+ecx*1]
        goto loc_00138B39;  // 00138B23 jmp 0x00138B39
    }
    c.edx = c.esi + 0x3u;  // 00138B25 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00138B28 push edx
    Push(c, c.esi);  // 00138B29 push esi
    c.ecx = c.esp + 0x20u;  // 00138B2A lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00138B33);  // 00138B2E call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 00138B33 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 00138B37 add eax, edi
loc_00138B39:
    c.edx = R32(c.eax);  // 00138B39 mov edx, [eax]
    c.eax = R32(c.esp + 0x34u);  // 00138B3B mov eax, [esp+0x34]
    Push(c, c.ecx);  // 00138B3F push ecx
    c.ecx = c.esp;  // 00138B40 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00138B42 mov [esp+0x18], esp
    Push(c, c.eax);  // 00138B46 push eax
    W32(c.ecx, c.edx);  // 00138B47 mov [ecx], edx
    CallAt(c, 0x001A8840, 0x00138B4E);  // 00138B49 call 0x001A8840
    c.esp = c.esp + 0x8u;  // 00138B4E add esp, 0x08
loc_00138B51:
    c.ecx = R32(c.esp + 0x20u);  // 00138B51 mov ecx, [esp+0x20]
    c.esi = c.esi + 1u;  // 00138B55 inc esi
    c.eax = 0u;  // 00138B56 xor eax, eax
    c.edi = c.edi + 0x4u;  // 00138B58 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00138B5B lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00138B60 setl al
    if (c.eax != 0) goto loc_00138AC0;  // 00138B65 jnz 0x00138AC0
    c.edi = 0u;  // 00138B6B xor edi, edi
loc_00138B6D:
    c.eax = R32(c.esp + 0x18u);  // 00138B6D mov eax, [esp+0x18]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00138B73 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != ub) {  // 00138B7B jz 0x00138B86
        Push(c, c.eax);  // 00138B7D push eax
        CallAt(c, 0x002F5E10, 0x00138B83);  // 00138B7E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00138B83 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 00138B86 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 00138B8A pop edi
    c.esi = Pop(c);  // 00138B8B pop esi
    c.ebp = Pop(c);  // 00138B8C pop ebp
    W32(c.fs_base, c.ecx);  // 00138B8D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00138B94 pop ebx
    c.esp = c.esp + 0x20u;  // 00138B95 add esp, 0x20
    return Ret(c);  // 00138B98 ret
}

// Scr_GetArgIntPair: the strings of the argument key 0xd786b4c gathered (0x11f5d0) and the first two read as integers (0x1292b0, 0x12df40) into the import 0x9221f4
void Scr_GetArgIntPair(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0013DDF0 push 0xFFFFFFFF
    Push(c, 0x36C36Cu);  // 0013DDF2 push 0x36C36C
    c.eax = R32(c.fs_base);  // 0013DDF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0013DDFD push eax
    W32(c.fs_base, c.esp);  // 0013DDFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0013DE05 sub esp, 0x10
    Push(c, c.ebx);  // 0013DE08 push ebx
    c.ebx = 0u;  // 0013DE09 xor ebx, ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 0013DE0B mov [esp+0x1C], ebx
    W32(c.esp + 0x8u, c.ebx);  // 0013DE0F mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 0013DE13 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0013DE17 mov [esp+0x10], ebx
    Push(c, c.ebx);  // 0013DE1B push ebx
    c.ecx = c.esp + 0xCu;  // 0013DE1C lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0013DE20 push ecx
    c.eax = 0xD786B4Cu;  // 0013DE21 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0013DE26 push eax
    c.edx = c.esp + 0x34u;  // 0013DE27 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0013DE2B push edx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0013DE2C mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011F5D0, 0x0013DE36);  // 0013DE31 call 0x0011F5D0
    c.eax = R32(c.esp + 0x1Cu);  // 0013DE36 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 0013DE3A add esp, 0x10
    if (c.eax == c.ebx) goto loc_0013DEE6;  // 0013DE3F jz 0x0013DEE6
    c.eax = R32(c.esp + 0x10u);  // 0013DE45 mov eax, [esp+0x10]
    if (int32_t(c.eax) < int32_t(0x1u)) goto loc_0013DEE6;  // 0013DE4C jl 0x0013DEE6
    if (c.eax <= c.ebx) {  // 0013DE54 jnbe 0x0013DE63
        Push(c, 0x4u);  // 0013DE56 push 0x04
        Push(c, 0x1u);  // 0013DE58 push 0x01
        c.ecx = c.esp + 0x10u;  // 0013DE5A lea ecx, [esp+0x10]
        CallAt(c, 0x00015A90, 0x0013DE63);  // 0013DE5E call 0x00015A90
    }
    Push(c, c.ecx);  // 0013DE63 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 0013DE64 mov ecx, [esp+0x0C]
    c.edx = R32(c.ecx);  // 0013DE68 mov edx, [ecx]
    c.eax = c.esp;  // 0013DE6A mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0013DE6C mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 0013DE70 mov [eax], edx
    CallAt(c, 0x001292B0, 0x0013DE77);  // 0013DE72 call 0x001292B0
    c.ecx = R32(c.eax);  // 0013DE77 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 0013DE79 add esp, 0x04
    if (c.ecx != c.ebx) {  // 0013DE7E jz 0x0013DEB5
        if (R32(c.esp + 0x10u) <= c.ebx) {  // 0013DE84 jnbe 0x0013DE93
            Push(c, 0x4u);  // 0013DE86 push 0x04
            Push(c, 0x1u);  // 0013DE88 push 0x01
            c.ecx = c.esp + 0x10u;  // 0013DE8A lea ecx, [esp+0x10]
            CallAt(c, 0x00015A90, 0x0013DE93);  // 0013DE8E call 0x00015A90
        }
        Push(c, c.ecx);  // 0013DE93 push ecx
        c.ecx = R32(c.esp + 0xCu);  // 0013DE94 mov ecx, [esp+0x0C]
        c.edx = R32(c.ecx);  // 0013DE98 mov edx, [ecx]
        c.eax = c.esp;  // 0013DE9A mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 0013DE9C mov [esp+0x08], esp
        W32(c.eax, c.edx);  // 0013DEA0 mov [eax], edx
        CallAt(c, 0x0012DF40, 0x0013DEA7);  // 0013DEA2 call 0x0012DF40
        c.eax = R32(c.eax);  // 0013DEA7 mov eax, [eax]
        Push(c, c.eax);  // 0013DEA9 push eax
        CallAt(c, R32(0x9221F4u), 0x0013DEB0);  // 0013DEAA call [0x009221F4]
        c.esp = c.esp + 0x8u;  // 0013DEB0 add esp, 0x08
        goto loc_0013DEE6;  // 0013DEB3 jmp 0x0013DEE6
    }
    c.eax = R32(0x922EE0u);  // 0013DEB5 mov eax, [0x00922EE0]
    if (c.eax != c.ebx) {  // 0013DEBC jz 0x0013DEC3
        c.eax = c.eax + 0x4u;  // 0013DEBE add eax, 0x04
        goto loc_0013DEC5;  // 0013DEC1 jmp 0x0013DEC5
    }
    c.eax = 0u;  // 0013DEC3 xor eax, eax
loc_0013DEC5:
    c.edx = R32(c.eax);  // 0013DEC5 mov edx, [eax]
    c.ecx = c.esp + 0x28u;  // 0013DEC7 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0013DECB push ecx
    Push(c, c.ecx);  // 0013DECC push ecx
    c.ecx = c.esp;  // 0013DECD mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0013DECF mov [esp+0x0C], esp
    Push(c, 0x135ED0u);  // 0013DED3 push 0x135ED0
    Push(c, c.ebx);  // 0013DED8 push ebx
    Push(c, c.ebx);  // 0013DED9 push ebx
    Push(c, c.ebx);  // 0013DEDA push ebx
    Push(c, c.ebx);  // 0013DEDB push ebx
    W32(c.ecx, c.edx);  // 0013DEDC mov [ecx], edx
    CallAt(c, 0x0045A7C0, 0x0013DEE3);  // 0013DEDE call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0013DEE3 add esp, 0x1C
loc_0013DEE6:
    c.eax = R32(c.esp + 0x8u);  // 0013DEE6 mov eax, [esp+0x08]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 0013DEEC mov byte ptr [esp+0x1C], bl
    if (ua != ub) {  // 0013DEF0 jz 0x0013DEFB
        Push(c, c.eax);  // 0013DEF2 push eax
        CallAt(c, 0x002F5E10, 0x0013DEF8);  // 0013DEF3 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0013DEF8 add esp, 0x04
    }
    c.ecx = c.esp + 0x28u;  // 0013DEFB lea ecx, [esp+0x28]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0013DEFF mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0013DF0C);  // 0013DF07 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0013DF0C mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 0013DF10 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0013DF17 pop ebx
    c.esp = c.esp + 0x1Cu;  // 0013DF18 add esp, 0x1C
    return Ret(c);  // 0013DF1B ret
}

// ScrEnt_TrackPlayer: an entity's player-tracking field (0x146b30) checked against the player (0x922ee0 +0x6ec): its key table entry 0x4ced49f6 read, grown and updated
void ScrEnt_TrackPlayer(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0014E8C0 push 0xFFFFFFFF
    Push(c, 0x36CE85u);  // 0014E8C2 push 0x36CE85
    c.eax = R32(c.fs_base);  // 0014E8C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0014E8CD push eax
    W32(c.fs_base, c.esp);  // 0014E8CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0014E8D5 push ecx
    Push(c, c.esi);  // 0014E8D6 push esi
    Push(c, c.edi);  // 0014E8D7 push edi
    c.edi = R32(c.esp + 0x20u);  // 0014E8D8 mov edi, [esp+0x20]
    Push(c, c.ecx);  // 0014E8DC push ecx
    c.eax = c.esp;  // 0014E8DD mov eax, esp
    W32(c.eax, c.edi);  // 0014E8DF mov [eax], edi
    c.eax = c.esp + 0x24u;  // 0014E8E1 lea eax, [esp+0x24]
    W32(c.esp + 0xCu, c.esp);  // 0014E8E5 mov [esp+0x0C], esp
    Push(c, c.eax);  // 0014E8E9 push eax
    CallAt(c, 0x00146B30, 0x0014E8EF);  // 0014E8EA call 0x00146B30
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0014E8EF mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0014E8F1 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0014EA30;  // 0014E8F6 jz 0x0014EA30
    c.ecx = R32(0x922EE0u);  // 0014E8FC mov ecx, [0x00922EE0]
    c.edx = R32(c.ecx + 0x6ECu);  // 0014E902 mov edx, [ecx+0x6EC]
    Push(c, c.edx);  // 0014E908 push edx
    CallAt(c, R32(0x922214u), 0x0014E90F);  // 0014E909 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0014E90F add esp, 0x04
    if (c.eax == 0) goto loc_0014EA18;  // 0014E914 jz 0x0014EA18
    Push(c, c.edi);  // 0014E91A push edi
    CallAt(c, 0x0011DB20, 0x0014E920);  // 0014E91B call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014E920 add esp, 0x04
    if (c.eax == 0) {  // 0014E925 jnz 0x0014E92C
        c.eax = 0x922E94u;  // 0014E927 mov eax, 0x922E94
    }
    Push(c, 0x4CED49F6u);  // 0014E92C push 0x4CED49F6
    c.ecx = c.eax;  // 0014E931 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014E938);  // 0014E933 call 0x0045CD50
    c.esi = c.eax;  // 0014E938 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0014E93A mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0014E93F jnbe 0x0014E94C
        Push(c, 0x4u);  // 0014E941 push 0x04
        Push(c, 0x1u);  // 0014E943 push 0x01
        c.ecx = c.esi;  // 0014E945 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0014E94C);  // 0014E947 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0014E94C mov esi, [esi]
    c.eax = R32(0x922EE0u);  // 0014E94E mov eax, [0x00922EE0]
    c.esi = R32(c.esi);  // 0014E953 mov esi, [esi]
    if (c.esi != R32(c.eax + 0x6ECu)) goto loc_0014EA18;  // 0014E95B jnz 0x0014EA18
    Push(c, c.edi);  // 0014E961 push edi
    CallAt(c, 0x0011DB20, 0x0014E967);  // 0014E962 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014E967 add esp, 0x04
    if (c.eax == 0) {  // 0014E96C jnz 0x0014E973
        c.eax = 0x922E94u;  // 0014E96E mov eax, 0x922E94
    }
    Push(c, 0x4CED49F6u);  // 0014E973 push 0x4CED49F6
    c.ecx = c.eax;  // 0014E978 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014E97F);  // 0014E97A call 0x0045CD50
    c.esp = c.esp - 0xCu;  // 0014E97F sub esp, 0x0C
    c.ecx = c.esp;  // 0014E982 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0014E984 mov [esp+0x2C], esp
    Push(c, c.eax);  // 0014E988 push eax
    W32(c.ecx, 0x0u);  // 0014E989 mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 0014E98F mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 0014E996 mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x0014E9A2);  // 0014E99D call 0x0045C270
    Push(c, c.edi);  // 0014E9A2 push edi
    W32(c.esp + 0x24u, 0x0u);  // 0014E9A3 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011DB20, 0x0014E9B0);  // 0014E9AB call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014E9B0 add esp, 0x04
    if (c.eax == 0) {  // 0014E9B5 jnz 0x0014E9BC
        c.eax = 0x922E94u;  // 0014E9B7 mov eax, 0x922E94
    }
    Push(c, 0x4CED49F6u);  // 0014E9BC push 0x4CED49F6
    c.ecx = c.eax;  // 0014E9C1 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014E9C8);  // 0014E9C3 call 0x0045CD50
    c.esi = c.eax;  // 0014E9C8 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0014E9CA mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0014E9CF jnbe 0x0014E9DC
        Push(c, 0x4u);  // 0014E9D1 push 0x04
        Push(c, 0x1u);  // 0014E9D3 push 0x01
        c.ecx = c.esi;  // 0014E9D5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0014E9DC);  // 0014E9D7 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0014E9DC mov esi, [esi]
    Push(c, c.ecx);  // 0014E9DE push ecx
    c.ecx = R32(c.esi);  // 0014E9DF mov ecx, [esi]
    c.eax = c.esp;  // 0014E9E1 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0014E9E3 mov [esp+0x18], esp
    Push(c, c.edi);  // 0014E9E7 push edi
    W32(c.eax, c.ecx);  // 0014E9E8 mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x0014E9EF);  // 0014E9EA call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014E9EF add esp, 0x04
    if (c.eax == 0) {  // 0014E9F4 jnz 0x0014E9FB
        c.eax = 0x922E94u;  // 0014E9F6 mov eax, 0x922E94
    }
    Push(c, 0x4CED49F6u);  // 0014E9FB push 0x4CED49F6
    c.ecx = c.eax;  // 0014EA00 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014EA07);  // 0014EA02 call 0x0045CD50
    Push(c, c.eax);  // 0014EA07 push eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0014EA08 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0013EF90, 0x0014EA15);  // 0014EA10 call 0x0013EF90
    c.esp = c.esp + 0x14u;  // 0014EA15 add esp, 0x14
loc_0014EA18:
    c.eax = R32(c.esp + 0x1Cu);  // 0014EA18 mov eax, [esp+0x1C]
    W8(c.eax, uint8_t(0x1u));  // 0014EA1C mov byte ptr [eax], 0x01
    c.ecx = R32(c.esp + 0xCu);  // 0014EA1F mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0014EA23 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0014EA2A pop edi
    c.esi = Pop(c);  // 0014EA2B pop esi
    c.esp = c.esp + 0x10u;  // 0014EA2C add esp, 0x10
    return Ret(c);  // 0014EA2F ret
loc_0014EA30:
    c.eax = R32(c.esp + 0x1Cu);  // 0014EA30 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0xCu);  // 0014EA34 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 0014EA38 pop edi
    W8(c.eax, uint8_t(0x0u));  // 0014EA39 mov byte ptr [eax], 0x00
    W32(c.fs_base, c.ecx);  // 0014EA3C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0014EA43 pop esi
    c.esp = c.esp + 0x10u;  // 0014EA44 add esp, 0x10
    return Ret(c);  // 0014EA47 ret
}

// Scr_SetMenuStrings: the level's menu strings (0x922ee0+0x57c) set by key (0x461120) to 0x824f9c, after a check of the argument's name against 0x7ff364
void Scr_SetMenuStrings(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0015D170 push 0xFFFFFFFF
    Push(c, 0x36DB5Fu);  // 0015D172 push 0x36DB5F
    c.eax = R32(c.fs_base);  // 0015D177 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0015D17D push eax
    W32(c.fs_base, c.esp);  // 0015D17E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0015D185 push ecx
    c.eax = R32(c.esp + 0x18u);  // 0015D186 mov eax, [esp+0x18]
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0015D18C mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0015D194 jz 0x0015D1A8
        c.eax = c.esp + 0x18u;  // 0015D196 lea eax, [esp+0x18]
        Push(c, 0x7FF364u);  // 0015D19A push 0x7FF364
        Push(c, c.eax);  // 0015D19F push eax
        CallAt(c, 0x0011D7C0, 0x0015D1A5);  // 0015D1A0 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 0015D1A5 add esp, 0x08
    }
    c.ecx = c.esp;  // 0015D1A8 lea ecx, [esp]
    Push(c, 0x824F9Cu);  // 0015D1AB push 0x824F9C
    Push(c, c.ecx);  // 0015D1B0 push ecx
    c.ecx = R32(0x922EE0u);  // 0015D1B1 mov ecx, [0x00922EE0]
    c.ecx = c.ecx + 0x57Cu;  // 0015D1B7 add ecx, 0x57C
    W32(c.esp + 0x8u, 0xE2162FB5u);  // 0015D1BD mov dword ptr [esp+0x08], 0xE2162FB5
    CallAt(c, 0x00461120, 0x0015D1CA);  // 0015D1C5 call 0x00461120
    c.ecx = c.eax;  // 0015D1CA mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0015D1D1);  // 0015D1CC call 0x0011DD20
    c.ecx = R32(0x922EE0u);  // 0015D1D1 mov ecx, [0x00922EE0]
    c.edx = c.esp;  // 0015D1D7 lea edx, [esp]
    Push(c, 0x824F9Cu);  // 0015D1DA push 0x824F9C
    c.ecx = c.ecx + 0x57Cu;  // 0015D1DF add ecx, 0x57C
    Push(c, c.edx);  // 0015D1E5 push edx
    W32(c.esp + 0x8u, 0x438C482Fu);  // 0015D1E6 mov dword ptr [esp+0x08], 0x438C482F
    CallAt(c, 0x00461120, 0x0015D1F3);  // 0015D1EE call 0x00461120
    c.ecx = c.eax;  // 0015D1F3 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0015D1FA);  // 0015D1F5 call 0x0011DD20
    c.ecx = R32(0x922EE0u);  // 0015D1FA mov ecx, [0x00922EE0]
    c.eax = c.esp;  // 0015D200 lea eax, [esp]
    Push(c, 0x824F9Cu);  // 0015D203 push 0x824F9C
    Push(c, c.eax);  // 0015D208 push eax
    c.ecx = c.ecx + 0x57Cu;  // 0015D209 add ecx, 0x57C
    W32(c.esp + 0x8u, 0xE21D8C25u);  // 0015D20F mov dword ptr [esp+0x08], 0xE21D8C25
    CallAt(c, 0x00461120, 0x0015D21C);  // 0015D217 call 0x00461120
    c.ecx = c.eax;  // 0015D21C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0015D223);  // 0015D21E call 0x0011DD20
    c.ecx = c.esp;  // 0015D223 lea ecx, [esp]
    Push(c, 0x824F9Cu);  // 0015D226 push 0x824F9C
    Push(c, c.ecx);  // 0015D22B push ecx
    c.ecx = R32(0x922EE0u);  // 0015D22C mov ecx, [0x00922EE0]
    c.ecx = c.ecx + 0x57Cu;  // 0015D232 add ecx, 0x57C
    W32(c.esp + 0x8u, 0xE216961Au);  // 0015D238 mov dword ptr [esp+0x08], 0xE216961A
    CallAt(c, 0x00461120, 0x0015D245);  // 0015D240 call 0x00461120
    c.ecx = c.eax;  // 0015D245 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0015D24C);  // 0015D247 call 0x0011DD20
    c.ecx = R32(0x922EE0u);  // 0015D24C mov ecx, [0x00922EE0]
    c.edx = c.esp;  // 0015D252 lea edx, [esp]
    Push(c, 0x824F9Cu);  // 0015D255 push 0x824F9C
    c.ecx = c.ecx + 0x57Cu;  // 0015D25A add ecx, 0x57C
    Push(c, c.edx);  // 0015D260 push edx
    W32(c.esp + 0x8u, 0xE2161386u);  // 0015D261 mov dword ptr [esp+0x08], 0xE2161386
    CallAt(c, 0x00461120, 0x0015D26E);  // 0015D269 call 0x00461120
    c.ecx = c.eax;  // 0015D26E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0015D275);  // 0015D270 call 0x0011DD20
    c.ecx = R32(0x922EE0u);  // 0015D275 mov ecx, [0x00922EE0]
    c.eax = c.esp;  // 0015D27B lea eax, [esp]
    Push(c, 0x824F9Cu);  // 0015D27E push 0x824F9C
    c.ecx = c.ecx + 0x57Cu;  // 0015D283 add ecx, 0x57C
    Push(c, c.eax);  // 0015D289 push eax
    W32(c.esp + 0x8u, 0x8F10D935u);  // 0015D28A mov dword ptr [esp+0x08], 0x8F10D935
    CallAt(c, 0x00461120, 0x0015D297);  // 0015D292 call 0x00461120
    c.ecx = c.eax;  // 0015D297 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0015D29E);  // 0015D299 call 0x0011DD20
    c.ecx = c.esp + 0x18u;  // 0015D29E lea ecx, [esp+0x18]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0015D2A2 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0015D2AF);  // 0015D2AA call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0015D2AF mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0015D2B3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0015D2BA add esp, 0x10
    return Ret(c);  // 0015D2BD ret
}

// Scr_SpawnFromArgs: an entity spawned (import 0x9222f0) of the class 0x83ab88 with the arguments shifted down for the next call
void Scr_SpawnFromArgs(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001653B0 push 0xFFFFFFFF
    Push(c, 0x36E34Eu);  // 001653B2 push 0x36E34E
    c.eax = R32(c.fs_base);  // 001653B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001653BD push eax
    W32(c.fs_base, c.esp);  // 001653BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001653C5 push ecx
    Push(c, c.esi);  // 001653C6 push esi
    Push(c, 0x83AB88u);  // 001653C7 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 001653CC lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x001653D5);  // 001653D0 call 0x0011EB50
    Push(c, 0x0u);  // 001653D5 push 0x00
    c.eax = c.esp + 0x24u;  // 001653D7 lea eax, [esp+0x24]
    Push(c, c.eax);  // 001653DB push eax
    c.ecx = c.esp + 0xCu;  // 001653DC lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 001653E0 push ecx
    W32(c.esp + 0x1Cu, 0x0u);  // 001653E1 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x9222F0u), 0x001653EF);  // 001653E9 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 001653EF add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 001653F2 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 001653F6 mov esi, eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 001653F8 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00165405);  // 00165400 call 0x0011D640
    c.edx = R32(c.esp + 0x44u);  // 00165405 mov edx, [esp+0x44]
    c.ecx = R32(c.esp + 0x3Cu);  // 00165409 mov ecx, [esp+0x3C]
    c.eax = R32(c.esp + 0x40u);  // 0016540D mov eax, [esp+0x40]
    W32(c.esp + 0x44u, c.edx);  // 00165411 mov [esp+0x44], edx
    c.edx = R32(c.esp + 0x38u);  // 00165415 mov edx, [esp+0x38]
    W32(c.esp + 0x40u, c.eax);  // 00165419 mov [esp+0x40], eax
    c.eax = R32(c.esp + 0x34u);  // 0016541D mov eax, [esp+0x34]
    W32(c.esp + 0x3Cu, c.ecx);  // 00165421 mov [esp+0x3C], ecx
    c.ecx = R32(c.esp + 0x30u);  // 00165425 mov ecx, [esp+0x30]
    W32(c.esp + 0x38u, c.edx);  // 00165429 mov [esp+0x38], edx
    c.edx = R32(c.esp + 0x2Cu);  // 0016542D mov edx, [esp+0x2C]
    W32(c.esp + 0x34u, c.eax);  // 00165431 mov [esp+0x34], eax
    c.eax = R32(c.esp + 0x1Cu);  // 00165435 mov eax, [esp+0x1C]
    W32(c.esp + 0x30u, c.ecx);  // 00165439 mov [esp+0x30], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 0016543D mov [esp+0x2C], edx
    c.ecx = c.esp + 0x44u;  // 00165441 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00165445 push ecx
    W32(c.esp + 0x20u, c.eax);  // 00165446 mov [esp+0x20], eax
    c.edx = c.esp + 0x44u;  // 0016544A lea edx, [esp+0x44]
    Push(c, c.edx);  // 0016544E push edx
    c.eax = c.esp + 0x44u;  // 0016544F lea eax, [esp+0x44]
    Push(c, c.eax);  // 00165453 push eax
    c.ecx = c.esp + 0x44u;  // 00165454 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00165458 push ecx
    c.edx = c.esp + 0x44u;  // 00165459 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0016545D push edx
    c.eax = c.esp + 0x44u;  // 0016545E lea eax, [esp+0x44]
    Push(c, c.eax);  // 00165462 push eax
    c.ecx = c.esp + 0x44u;  // 00165463 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00165467 push ecx
    c.edx = c.esp + 0x38u;  // 00165468 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0016546C push edx
    Push(c, c.ecx);  // 0016546D push ecx
    c.eax = c.esp;  // 0016546E mov eax, esp
    Push(c, 0x15BDE0u);  // 00165470 push 0x15BDE0
    Push(c, 0x0u);  // 00165475 push 0x00
    Push(c, 0x0u);  // 00165477 push 0x00
    Push(c, 0x0u);  // 00165479 push 0x00
    Push(c, 0x0u);  // 0016547B push 0x00
    W32(c.eax, c.esi);  // 0016547D mov [eax], esi
    CallAt(c, 0x0017B0C0, 0x00165484);  // 0016547F call 0x0017B0C0
    c.ecx = R32(c.esp + 0x40u);  // 00165484 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x38u;  // 00165488 add esp, 0x38
    W32(c.fs_base, c.ecx);  // 0016548B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00165492 pop esi
    c.esp = c.esp + 0x10u;  // 00165493 add esp, 0x10
    return Ret(c);  // 00165496 ret
}

// ScrCallRecord_Init: a script call record (vtable 0x82447c) set up from the four arguments: function, a word, a script string copy and a vector (ret 0x10)
void ScrCallRecord_Init(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017A650 push 0xFFFFFFFF
    Push(c, 0x36F4F8u);  // 0017A652 push 0x36F4F8
    c.eax = R32(c.fs_base);  // 0017A657 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017A65D push eax
    W32(c.fs_base, c.esp);  // 0017A65E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017A665 push ecx
    Push(c, c.esi);  // 0017A666 push esi
    c.esi = c.ecx;  // 0017A667 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017A669 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0017A66D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017A671 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0017A675 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0017A678 mov eax, [esp+0x20]
    W32(c.esi, 0x82447Cu);  // 0017A67C mov dword ptr [esi], 0x82447C
    c.edx = R32(c.ecx);  // 0017A682 mov edx, [ecx]
    Push(c, c.eax);  // 0017A684 push eax
    c.ecx = c.esi + 0xCu;  // 0017A685 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 0017A688 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 0017A690 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x0017A698);  // 0017A693 call 0x0011D5E0
    c.edx = R32(c.esp + 0x24u);  // 0017A698 mov edx, [esp+0x24]
    c.eax = R32(c.edx);  // 0017A69C mov eax, [edx]
    c.ecx = c.esi + 0x10u;  // 0017A69E lea ecx, [esi+0x10]
    W32(c.ecx, c.eax);  // 0017A6A1 mov [ecx], eax
    c.eax = R32(c.edx + 0x4u);  // 0017A6A3 mov eax, [edx+0x04]
    W32(c.ecx + 0x4u, c.eax);  // 0017A6A6 mov [ecx+0x04], eax
    c.edx = R32(c.edx + 0x8u);  // 0017A6A9 mov edx, [edx+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 0017A6AC mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x8u);  // 0017A6AF mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0017A6B3 mov eax, esi
    c.esi = Pop(c);  // 0017A6B5 pop esi
    W32(c.fs_base, c.ecx);  // 0017A6B6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017A6BD add esp, 0x10
    return Ret(c, 0x10);  // 0017A6C0 ret 0x10
}

// ScrCallRecord_Dtor: a call record's script string (+0xc) released and the base vtable 0x7f48d4 set, under its SEH frame
void ScrCallRecord_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017B780 push 0xFFFFFFFF
    Push(c, 0x36F4F8u);  // 0017B782 push 0x36F4F8
    c.eax = R32(c.fs_base);  // 0017B787 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017B78D push eax
    W32(c.fs_base, c.esp);  // 0017B78E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017B795 push ecx
    Push(c, c.esi);  // 0017B796 push esi
    c.esi = c.ecx;  // 0017B797 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017B799 mov [esp+0x04], esi
    c.ecx = c.esi + 0xCu;  // 0017B79D lea ecx, [esi+0x0C]
    W32(c.esp + 0x10u, 0x0u);  // 0017B7A0 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0017B7AD);  // 0017B7A8 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0017B7AD mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0017B7B1 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0017B7B7 pop esi
    W32(c.fs_base, c.ecx);  // 0017B7B8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017B7BF add esp, 0x10
    return Ret(c);  // 0017B7C2 ret
}

// PtrVector_FillConstruct: a pointer vector reserved (0x17dd80) for the count given and filled with a value (0x17c180), under its SEH frame (ret 8)
void PtrVector_FillConstruct(X86Context& c) {
    Push(c, c.ebp);  // 0017E090 push ebp
    c.ebp = c.esp;  // 0017E091 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0017E093 push 0xFFFFFFFF
    Push(c, 0x36F5F0u);  // 0017E095 push 0x36F5F0
    c.eax = R32(c.fs_base);  // 0017E09A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017E0A0 push eax
    W32(c.fs_base, c.esp);  // 0017E0A1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0017E0A8 sub esp, 0x08
    Push(c, c.ebx);  // 0017E0AB push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0017E0AC mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0017E0AF push esi
    Push(c, c.edi);  // 0017E0B0 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0017E0B1 mov [ebp-0x10], esp
    c.esi = c.ecx;  // 0017E0B4 mov esi, ecx
    Push(c, c.ebx);  // 0017E0B6 push ebx
    W32(c.ebp - 0x14u, c.esi);  // 0017E0B7 mov [ebp-0x14], esi
    CallAt(c, 0x0017DD80, 0x0017E0BF);  // 0017E0BA call 0x0017DD80
    if ((c.eax & 0xFF) != 0) {  // 0017E0C1 jz 0x0017E0E6
        c.eax = R32(c.ebp + 0x8u);  // 0017E0C3 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 0017E0C6 mov ecx, [ebp+0x0C]
        c.edi = R32(c.esi + 0x4u);  // 0017E0C9 mov edi, [esi+0x04]
        Push(c, c.eax);  // 0017E0CC push eax
        Push(c, c.esi);  // 0017E0CD push esi
        Push(c, c.ecx);  // 0017E0CE push ecx
        Push(c, c.ebx);  // 0017E0CF push ebx
        Push(c, c.edi);  // 0017E0D0 push edi
        W32(c.ebp - 0x4u, 0x0u);  // 0017E0D1 mov dword ptr [ebp-0x04], 0x00
        CallAt(c, 0x0017C180, 0x0017E0DD);  // 0017E0D8 call 0x0017C180
        c.edx = c.edi + c.ebx * 4;  // 0017E0DD lea edx, [edi+ebx*4]
        c.esp = c.esp + 0x14u;  // 0017E0E0 add esp, 0x14
        W32(c.esi + 0x8u, c.edx);  // 0017E0E3 mov [esi+0x08], edx
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0017E0E6 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017E0E9 pop edi
    c.esi = Pop(c);  // 0017E0EA pop esi
    W32(c.fs_base, c.ecx);  // 0017E0EB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017E0F2 pop ebx
    c.esp = c.ebp;  // 0017E0F3 mov esp, ebp
    c.ebp = Pop(c);  // 0017E0F5 pop ebp
    return Ret(c, 0x8);  // 0017E0F6 ret 0x08
}

// KeyArrayList_InsertRange: the nodes of a list range inserted in turn before a position: each a new node (0x78aec0) linked in and the size grown (0x78bd30) (ret 0x10)
void KeyArrayList_InsertRange(X86Context& c) {
    Push(c, c.ebp);  // 0017E2C0 push ebp
    c.ebp = c.esp;  // 0017E2C1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0017E2C3 push 0xFFFFFFFF
    Push(c, 0x36F630u);  // 0017E2C5 push 0x36F630
    c.eax = R32(c.fs_base);  // 0017E2CA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017E2D0 push eax
    W32(c.fs_base, c.esp);  // 0017E2D1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0017E2D8 sub esp, 0x0C
    Push(c, c.ebx);  // 0017E2DB push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0017E2DC mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0017E2DF push esi
    c.esi = R32(c.ebp + 0xCu);  // 0017E2E0 mov esi, [ebp+0x0C]
    Push(c, c.edi);  // 0017E2E3 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0017E2E4 mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.ecx);  // 0017E2E7 mov [ebp-0x14], ecx
    W32(c.ebp - 0x18u, c.esi);  // 0017E2EA mov [ebp-0x18], esi
    W32(c.ebp - 0x4u, 0x0u);  // 0017E2ED mov dword ptr [ebp-0x04], 0x00
loc_0017E2F4:
    if (c.esi != R32(c.ebp + 0x10u)) {  // 0017E2F7 jz 0x0017E353
        c.ecx = R32(c.ebp - 0x14u);  // 0017E2F9 mov ecx, [ebp-0x14]
        c.eax = c.esi + 0x8u;  // 0017E2FC lea eax, [esi+0x08]
        Push(c, c.eax);  // 0017E2FF push eax
        c.eax = R32(c.ebx + 0x4u);  // 0017E300 mov eax, [ebx+0x04]
        Push(c, c.eax);  // 0017E303 push eax
        Push(c, c.ebx);  // 0017E304 push ebx
        CallAt(c, 0x0078AEC0, 0x0017E30A);  // 0017E305 call 0x0078AEC0
        c.ecx = R32(c.ebp - 0x14u);  // 0017E30A mov ecx, [ebp-0x14]
        Push(c, 0x1u);  // 0017E30D push 0x01
        c.edi = c.eax;  // 0017E30F mov edi, eax
        CallAt(c, 0x0078BD30, 0x0017E316);  // 0017E311 call 0x0078BD30
        W32(c.ebx + 0x4u, c.edi);  // 0017E316 mov [ebx+0x04], edi
        c.ecx = R32(c.edi + 0x4u);  // 0017E319 mov ecx, [edi+0x04]
        W32(c.ecx, c.edi);  // 0017E31C mov [ecx], edi
        c.esi = R32(c.esi);  // 0017E31E mov esi, [esi]
        W32(c.ebp + 0xCu, c.esi);  // 0017E320 mov [ebp+0x0C], esi
        goto loc_0017E2F4;  // 0017E323 jmp 0x0017E2F4
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0017E353 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017E356 pop edi
    c.esi = Pop(c);  // 0017E357 pop esi
    W32(c.fs_base, c.ecx);  // 0017E358 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017E35F pop ebx
    c.esp = c.ebp;  // 0017E360 mov esp, ebp
    c.ebp = Pop(c);  // 0017E362 pop ebp
    return Ret(c, 0x10);  // 0017E363 ret 0x10
}

// KeyArrayList_InsertRange2: the same as KeyArrayList_InsertRange with nodes from 0x17f320 and the size grown by 0x17d5e0 (ret 0x10)
void KeyArrayList_InsertRange2(X86Context& c) {
    Push(c, c.ebp);  // 0017F4E0 push ebp
    c.ebp = c.esp;  // 0017F4E1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0017F4E3 push 0xFFFFFFFF
    Push(c, 0x36F760u);  // 0017F4E5 push 0x36F760
    c.eax = R32(c.fs_base);  // 0017F4EA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017F4F0 push eax
    W32(c.fs_base, c.esp);  // 0017F4F1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0017F4F8 sub esp, 0x0C
    Push(c, c.ebx);  // 0017F4FB push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0017F4FC mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0017F4FF push esi
    c.esi = R32(c.ebp + 0xCu);  // 0017F500 mov esi, [ebp+0x0C]
    Push(c, c.edi);  // 0017F503 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0017F504 mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.ecx);  // 0017F507 mov [ebp-0x14], ecx
    W32(c.ebp - 0x18u, c.esi);  // 0017F50A mov [ebp-0x18], esi
    W32(c.ebp - 0x4u, 0x0u);  // 0017F50D mov dword ptr [ebp-0x04], 0x00
loc_0017F514:
    if (c.esi != R32(c.ebp + 0x10u)) {  // 0017F517 jz 0x0017F573
        c.ecx = R32(c.ebp - 0x14u);  // 0017F519 mov ecx, [ebp-0x14]
        c.eax = c.esi + 0x8u;  // 0017F51C lea eax, [esi+0x08]
        Push(c, c.eax);  // 0017F51F push eax
        c.eax = R32(c.ebx + 0x4u);  // 0017F520 mov eax, [ebx+0x04]
        Push(c, c.eax);  // 0017F523 push eax
        Push(c, c.ebx);  // 0017F524 push ebx
        CallAt(c, 0x0017F320, 0x0017F52A);  // 0017F525 call 0x0017F320
        c.ecx = R32(c.ebp - 0x14u);  // 0017F52A mov ecx, [ebp-0x14]
        Push(c, 0x1u);  // 0017F52D push 0x01
        c.edi = c.eax;  // 0017F52F mov edi, eax
        CallAt(c, 0x0017D5E0, 0x0017F536);  // 0017F531 call 0x0017D5E0
        W32(c.ebx + 0x4u, c.edi);  // 0017F536 mov [ebx+0x04], edi
        c.ecx = R32(c.edi + 0x4u);  // 0017F539 mov ecx, [edi+0x04]
        W32(c.ecx, c.edi);  // 0017F53C mov [ecx], edi
        c.esi = R32(c.esi);  // 0017F53E mov esi, [esi]
        W32(c.ebp + 0xCu, c.esi);  // 0017F540 mov [ebp+0x0C], esi
        goto loc_0017F514;  // 0017F543 jmp 0x0017F514
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0017F573 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017F576 pop edi
    c.esi = Pop(c);  // 0017F577 pop esi
    W32(c.fs_base, c.ecx);  // 0017F578 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017F57F pop ebx
    c.esp = c.ebp;  // 0017F580 mov esp, ebp
    c.ebp = Pop(c);  // 0017F582 pop ebp
    return Ret(c, 0x10);  // 0017F583 ret 0x10
}

// KeyArrayMap_Construct: a key array map (ecx): its flag, a new list head (0x17bc80), an index vector of 9 entries filled with the value given (0x17e090) and both counts 1 (ret 8)
void KeyArrayMap_Construct(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017F590 push 0xFFFFFFFF
    Push(c, 0x36F77Bu);  // 0017F592 push 0x36F77B
    c.eax = R32(c.fs_base);  // 0017F597 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017F59D push eax
    W32(c.fs_base, c.esp);  // 0017F59E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017F5A5 push ecx
    c.eax = R32(c.esp + 0x14u);  // 0017F5A6 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0017F5AA push esi
    c.esi = c.ecx;  // 0017F5AB mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0017F5AD mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0017F5AF push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 0017F5B0 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 0017F5B2 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0017F5B5 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 0017F5B7 mov [esp+0x08], esi
    CallAt(c, 0x0017BC80, 0x0017F5C0);  // 0017F5BB call 0x0017BC80
    W32(c.edi + 0x4u, c.eax);  // 0017F5C0 mov [edi+0x04], eax
    c.eax = 0u;  // 0017F5C3 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0017F5C5 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 0017F5C8 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0017F5CB mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0017F5CF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0017F5D3 push eax
    Push(c, 0x9u);  // 0017F5D4 push 0x09
    c.ecx = c.esi + 0x10u;  // 0017F5D6 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 0017F5D9 mov [esp+0x24], edx
    CallAt(c, 0x0017E090, 0x0017F5E2);  // 0017F5DD call 0x0017E090
    c.ecx = R32(c.esp + 0xCu);  // 0017F5E2 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 0017F5E6 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 0017F5EB mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 0017F5EE mov [esi+0x24], eax
    c.edi = Pop(c);  // 0017F5F1 pop edi
    c.eax = c.esi;  // 0017F5F2 mov eax, esi
    c.esi = Pop(c);  // 0017F5F4 pop esi
    W32(c.fs_base, c.ecx);  // 0017F5F5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017F5FC add esp, 0x10
    return Ret(c, 0x8);  // 0017F5FF ret 0x08
}

// KeyArrayList_InsertRange3: the same as KeyArrayList_InsertRange with nodes from 0x17f610 and the size grown by 0x17d8d0 (ret 0x10)
void KeyArrayList_InsertRange3(X86Context& c) {
    Push(c, c.ebp);  // 0017F860 push ebp
    c.ebp = c.esp;  // 0017F861 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0017F863 push 0xFFFFFFFF
    Push(c, 0x36F7E0u);  // 0017F865 push 0x36F7E0
    c.eax = R32(c.fs_base);  // 0017F86A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017F870 push eax
    W32(c.fs_base, c.esp);  // 0017F871 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0017F878 sub esp, 0x0C
    Push(c, c.ebx);  // 0017F87B push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0017F87C mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0017F87F push esi
    c.esi = R32(c.ebp + 0xCu);  // 0017F880 mov esi, [ebp+0x0C]
    Push(c, c.edi);  // 0017F883 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0017F884 mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.ecx);  // 0017F887 mov [ebp-0x14], ecx
    W32(c.ebp - 0x18u, c.esi);  // 0017F88A mov [ebp-0x18], esi
    W32(c.ebp - 0x4u, 0x0u);  // 0017F88D mov dword ptr [ebp-0x04], 0x00
loc_0017F894:
    if (c.esi != R32(c.ebp + 0x10u)) {  // 0017F897 jz 0x0017F8F3
        c.ecx = R32(c.ebp - 0x14u);  // 0017F899 mov ecx, [ebp-0x14]
        c.eax = c.esi + 0x8u;  // 0017F89C lea eax, [esi+0x08]
        Push(c, c.eax);  // 0017F89F push eax
        c.eax = R32(c.ebx + 0x4u);  // 0017F8A0 mov eax, [ebx+0x04]
        Push(c, c.eax);  // 0017F8A3 push eax
        Push(c, c.ebx);  // 0017F8A4 push ebx
        CallAt(c, 0x0017F610, 0x0017F8AA);  // 0017F8A5 call 0x0017F610
        c.ecx = R32(c.ebp - 0x14u);  // 0017F8AA mov ecx, [ebp-0x14]
        Push(c, 0x1u);  // 0017F8AD push 0x01
        c.edi = c.eax;  // 0017F8AF mov edi, eax
        CallAt(c, 0x0017D8D0, 0x0017F8B6);  // 0017F8B1 call 0x0017D8D0
        W32(c.ebx + 0x4u, c.edi);  // 0017F8B6 mov [ebx+0x04], edi
        c.ecx = R32(c.edi + 0x4u);  // 0017F8B9 mov ecx, [edi+0x04]
        W32(c.ecx, c.edi);  // 0017F8BC mov [ecx], edi
        c.esi = R32(c.esi);  // 0017F8BE mov esi, [esi]
        W32(c.ebp + 0xCu, c.esi);  // 0017F8C0 mov [ebp+0x0C], esi
        goto loc_0017F894;  // 0017F8C3 jmp 0x0017F894
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0017F8F3 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017F8F6 pop edi
    c.esi = Pop(c);  // 0017F8F7 pop esi
    W32(c.fs_base, c.ecx);  // 0017F8F8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017F8FF pop ebx
    c.esp = c.ebp;  // 0017F900 mov esp, ebp
    c.ebp = Pop(c);  // 0017F902 pop ebp
    return Ret(c, 0x10);  // 0017F903 ret 0x10
}

// KeyArrayMap_Insert: a key looked up in a map (0x17cb40) and, when missing, a new entry (0x78c930, 0x17eb90) inserted (0x17fa30); the entry's value returned (ret 4)
void KeyArrayMap_Insert(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0017FF50 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0017FF56 push 0xFFFFFFFF
    Push(c, 0x36F850u);  // 0017FF58 push 0x36F850
    Push(c, c.eax);  // 0017FF5D push eax
    W32(c.fs_base, c.esp);  // 0017FF5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 0017FF65 sub esp, 0x5C
    Push(c, c.esi);  // 0017FF68 push esi
    Push(c, c.edi);  // 0017FF69 push edi
    c.edi = R32(c.esp + 0x74u);  // 0017FF6A mov edi, [esp+0x74]
    Push(c, c.edi);  // 0017FF6E push edi
    c.eax = c.esp + 0x78u;  // 0017FF6F lea eax, [esp+0x78]
    Push(c, c.eax);  // 0017FF73 push eax
    c.esi = c.ecx;  // 0017FF74 mov esi, ecx
    CallAt(c, 0x0017CB40, 0x0017FF7B);  // 0017FF76 call 0x0017CB40
    c.eax = R32(c.esi + 0x8u);  // 0017FF7B mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x74u);  // 0017FF7E mov ecx, [esp+0x74]
    if (c.ecx == c.eax) {  // 0017FF84 jnz 0x00180002
        c.ecx = c.esp + 0x74u;  // 0017FF86 lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 0017FF8A push ecx
        c.edx = c.esp + 0x78u;  // 0017FF8B lea edx, [esp+0x78]
        Push(c, c.edx);  // 0017FF8F push edx
        c.ecx = c.esp + 0x18u;  // 0017FF90 lea ecx, [esp+0x18]
        CallAt(c, 0x0078C930, 0x0017FF99);  // 0017FF94 call 0x0078C930
        c.eax = R32(c.edi);  // 0017FF99 mov eax, [edi]
        c.ecx = c.esp + 0x10u;  // 0017FF9B lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0017FF9F push ecx
        c.ecx = c.esp + 0x40u;  // 0017FFA0 lea ecx, [esp+0x40]
        W32(c.esp + 0x70u, 0x0u);  // 0017FFA4 mov dword ptr [esp+0x70], 0x00
        W32(c.esp + 0x3Cu, c.eax);  // 0017FFAC mov [esp+0x3C], eax
        CallAt(c, 0x0017EB90, 0x0017FFB5);  // 0017FFB0 call 0x0017EB90
        c.edx = c.esp + 0x38u;  // 0017FFB5 lea edx, [esp+0x38]
        Push(c, c.edx);  // 0017FFB9 push edx
        c.eax = c.esp + 0xCu;  // 0017FFBA lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0017FFBE push eax
        c.ecx = c.esi;  // 0017FFBF mov ecx, esi
        W8(c.esp + 0x74u, uint8_t(0x1u));  // 0017FFC1 mov byte ptr [esp+0x74], 0x01
        CallAt(c, 0x0017FA30, 0x0017FFCB);  // 0017FFC6 call 0x0017FA30
        c.esi = R32(c.eax);  // 0017FFCB mov esi, [eax]
        c.ecx = c.esp + 0x3Cu;  // 0017FFCD lea ecx, [esp+0x3C]
        W8(c.esp + 0x6Cu, uint8_t(0x0u));  // 0017FFD1 mov byte ptr [esp+0x6C], 0x00
        CallAt(c, 0x0045F1A0, 0x0017FFDB);  // 0017FFD6 call 0x0045F1A0
        c.ecx = c.esp + 0x10u;  // 0017FFDB lea ecx, [esp+0x10]
        W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 0017FFDF mov dword ptr [esp+0x6C], 0xFFFFFFFF
        CallAt(c, 0x0045F1A0, 0x0017FFEC);  // 0017FFE7 call 0x0045F1A0
        c.edi = Pop(c);  // 0017FFEC pop edi
        c.eax = c.esi + 0xCu;  // 0017FFED lea eax, [esi+0x0C]
        c.esi = Pop(c);  // 0017FFF0 pop esi
        c.ecx = R32(c.esp + 0x5Cu);  // 0017FFF1 mov ecx, [esp+0x5C]
        W32(c.fs_base, c.ecx);  // 0017FFF5 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x68u;  // 0017FFFC add esp, 0x68
        return Ret(c, 0x4);  // 0017FFFF ret 0x04
    }
    c.eax = c.ecx + 0xCu;  // 00180002 lea eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x64u);  // 00180005 mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 00180009 pop edi
    c.esi = Pop(c);  // 0018000A pop esi
    W32(c.fs_base, c.ecx);  // 0018000B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x68u;  // 00180012 add esp, 0x68
    return Ret(c, 0x4);  // 00180015 ret 0x04
}

// KeyArrayMap_Insert3: the same as KeyArrayMap_Insert for the third map kind (0x17f590, 0x180310, 0x180b30) (ret 4)
void KeyArrayMap_Insert3(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00180FD0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00180FD6 push 0xFFFFFFFF
    Push(c, 0x36F970u);  // 00180FD8 push 0x36F970
    Push(c, c.eax);  // 00180FDD push eax
    W32(c.fs_base, c.esp);  // 00180FDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 00180FE5 sub esp, 0x5C
    Push(c, c.esi);  // 00180FE8 push esi
    Push(c, c.edi);  // 00180FE9 push edi
    c.edi = R32(c.esp + 0x74u);  // 00180FEA mov edi, [esp+0x74]
    Push(c, c.edi);  // 00180FEE push edi
    c.eax = c.esp + 0x78u;  // 00180FEF lea eax, [esp+0x78]
    Push(c, c.eax);  // 00180FF3 push eax
    c.esi = c.ecx;  // 00180FF4 mov esi, ecx
    CallAt(c, 0x0017CB40, 0x00180FFB);  // 00180FF6 call 0x0017CB40
    c.eax = R32(c.esi + 0x8u);  // 00180FFB mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x74u);  // 00180FFE mov ecx, [esp+0x74]
    if (c.ecx == c.eax) {  // 00181004 jnz 0x00181082
        c.ecx = c.esp + 0x74u;  // 00181006 lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 0018100A push ecx
        c.edx = c.esp + 0x78u;  // 0018100B lea edx, [esp+0x78]
        Push(c, c.edx);  // 0018100F push edx
        c.ecx = c.esp + 0x18u;  // 00181010 lea ecx, [esp+0x18]
        CallAt(c, 0x0017F590, 0x00181019);  // 00181014 call 0x0017F590
        c.eax = R32(c.edi);  // 00181019 mov eax, [edi]
        c.ecx = c.esp + 0x10u;  // 0018101B lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0018101F push ecx
        c.ecx = c.esp + 0x40u;  // 00181020 lea ecx, [esp+0x40]
        W32(c.esp + 0x70u, 0x0u);  // 00181024 mov dword ptr [esp+0x70], 0x00
        W32(c.esp + 0x3Cu, c.eax);  // 0018102C mov [esp+0x3C], eax
        CallAt(c, 0x00180310, 0x00181035);  // 00181030 call 0x00180310
        c.edx = c.esp + 0x38u;  // 00181035 lea edx, [esp+0x38]
        Push(c, c.edx);  // 00181039 push edx
        c.eax = c.esp + 0xCu;  // 0018103A lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0018103E push eax
        c.ecx = c.esi;  // 0018103F mov ecx, esi
        W8(c.esp + 0x74u, uint8_t(0x1u));  // 00181041 mov byte ptr [esp+0x74], 0x01
        CallAt(c, 0x00180B30, 0x0018104B);  // 00181046 call 0x00180B30
        c.esi = R32(c.eax);  // 0018104B mov esi, [eax]
        c.ecx = c.esp + 0x3Cu;  // 0018104D lea ecx, [esp+0x3C]
        W8(c.esp + 0x6Cu, uint8_t(0x0u));  // 00181051 mov byte ptr [esp+0x6C], 0x00
        CallAt(c, 0x00463C70, 0x0018105B);  // 00181056 call 0x00463C70
        c.ecx = c.esp + 0x10u;  // 0018105B lea ecx, [esp+0x10]
        W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 0018105F mov dword ptr [esp+0x6C], 0xFFFFFFFF
        CallAt(c, 0x00463C70, 0x0018106C);  // 00181067 call 0x00463C70
        c.edi = Pop(c);  // 0018106C pop edi
        c.eax = c.esi + 0xCu;  // 0018106D lea eax, [esi+0x0C]
        c.esi = Pop(c);  // 00181070 pop esi
        c.ecx = R32(c.esp + 0x5Cu);  // 00181071 mov ecx, [esp+0x5C]
        W32(c.fs_base, c.ecx);  // 00181075 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x68u;  // 0018107C add esp, 0x68
        return Ret(c, 0x4);  // 0018107F ret 0x04
    }
    c.eax = c.ecx + 0xCu;  // 00181082 lea eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x64u);  // 00181085 mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 00181089 pop edi
    c.esi = Pop(c);  // 0018108A pop esi
    W32(c.fs_base, c.ecx);  // 0018108B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x68u;  // 00181092 add esp, 0x68
    return Ret(c, 0x4);  // 00181095 ret 0x04
}

// ScrHandle_GetString2AD8: the script string the import 0x0922ad8 gives for the handle at ecx, copied into the result (first argument) and the temporary released; the result returned (ret 4)
void ScrHandle_GetString2AD8(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001811E0 push 0xFFFFFFFF
    Push(c, 0x36F9C1u);  // 001811E2 push 0x36F9C1
    c.eax = R32(c.fs_base);  // 001811E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001811ED push eax
    W32(c.fs_base, c.esp);  // 001811EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 001811F5 sub esp, 0x08
    W32(c.esp, 0x0u);  // 001811F8 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 001811FF mov eax, [ecx]
    Push(c, c.esi);  // 00181201 push esi
    Push(c, c.eax);  // 00181202 push eax
    c.ecx = c.esp + 0xCu;  // 00181203 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00181207 push ecx
    CallAt(c, R32(0x922AD8u), 0x0018120E);  // 00181208 call [0x00922AD8]
    c.esp = c.esp + 0x8u;  // 0018120E add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 00181211 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 00181215 push eax
    c.ecx = c.esi;  // 00181216 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 00181218 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x00181225);  // 00181220 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 00181225 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 00181229 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00181231 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0018123B);  // 00181236 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0018123B mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0018123F mov eax, esi
    c.esi = Pop(c);  // 00181241 pop esi
    W32(c.fs_base, c.ecx);  // 00181242 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00181249 add esp, 0x14
    return Ret(c, 0x4);  // 0018124C ret 0x04
}

// ScrHandle_GetField976440: the script string the import 0x922978 gives for the handle at ecx and the key 0x976440c4, copied into the result (first argument) (ret 4)
void ScrHandle_GetField976440(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001813D0 push 0xFFFFFFFF
    Push(c, 0x36F9C1u);  // 001813D2 push 0x36F9C1
    c.eax = R32(c.fs_base);  // 001813D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001813DD push eax
    W32(c.fs_base, c.esp);  // 001813DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 001813E5 sub esp, 0x08
    Push(c, c.esi);  // 001813E8 push esi
    W32(c.esp + 0x4u, 0x0u);  // 001813E9 mov dword ptr [esp+0x04], 0x00
    c.eax = R32(c.ecx);  // 001813F1 mov eax, [ecx]
    Push(c, 0x976440C4u);  // 001813F3 push 0x976440C4
    Push(c, c.eax);  // 001813F8 push eax
    c.ecx = c.esp + 0x10u;  // 001813F9 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 001813FD push ecx
    CallAt(c, R32(0x922978u), 0x00181404);  // 001813FE call [0x00922978]
    c.esp = c.esp + 0xCu;  // 00181404 add esp, 0x0C
    c.esi = R32(c.esp + 0x1Cu);  // 00181407 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 0018140B push eax
    c.ecx = c.esi;  // 0018140C mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 0018140E mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x0018141B);  // 00181416 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 0018141B lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 0018141F mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00181427 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x00181431);  // 0018142C call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00181431 mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 00181435 mov eax, esi
    c.esi = Pop(c);  // 00181437 pop esi
    W32(c.fs_base, c.ecx);  // 00181438 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0018143F add esp, 0x14
    return Ret(c, 0x4);  // 00181442 ret 0x04
}

// ScrHandle_GetString2D40: the script string the import 0x0922d40 gives for the handle at ecx, copied into the result (first argument) and the temporary released; the result returned (ret 4)
void ScrHandle_GetString2D40(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00181450 push 0xFFFFFFFF
    Push(c, 0x36F9C1u);  // 00181452 push 0x36F9C1
    c.eax = R32(c.fs_base);  // 00181457 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0018145D push eax
    W32(c.fs_base, c.esp);  // 0018145E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00181465 sub esp, 0x08
    W32(c.esp, 0x0u);  // 00181468 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 0018146F mov eax, [ecx]
    Push(c, c.esi);  // 00181471 push esi
    Push(c, c.eax);  // 00181472 push eax
    c.ecx = c.esp + 0xCu;  // 00181473 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00181477 push ecx
    CallAt(c, R32(0x922D40u), 0x0018147E);  // 00181478 call [0x00922D40]
    c.esp = c.esp + 0x8u;  // 0018147E add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 00181481 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 00181485 push eax
    c.ecx = c.esi;  // 00181486 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 00181488 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x00181495);  // 00181490 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 00181495 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 00181499 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 001814A1 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x001814AB);  // 001814A6 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 001814AB mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 001814AF mov eax, esi
    c.esi = Pop(c);  // 001814B1 pop esi
    W32(c.fs_base, c.ecx);  // 001814B2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 001814B9 add esp, 0x14
    return Ret(c, 0x4);  // 001814BC ret 0x04
}

// ScrValue_GetString23E4: the script string the import 0x9223e4 gives for the second argument, copied into the result (first argument); the result returned
void ScrValue_GetString23E4(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001815A0 push 0xFFFFFFFF
    Push(c, 0x36F9C1u);  // 001815A2 push 0x36F9C1
    c.eax = R32(c.fs_base);  // 001815A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001815AD push eax
    W32(c.fs_base, c.esp);  // 001815AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 001815B5 sub esp, 0x08
    c.eax = R32(c.esp + 0x1Cu);  // 001815B8 mov eax, [esp+0x1C]
    Push(c, c.esi);  // 001815BC push esi
    Push(c, c.eax);  // 001815BD push eax
    c.ecx = c.esp + 0xCu;  // 001815BE lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 001815C2 push ecx
    W32(c.esp + 0xCu, 0x0u);  // 001815C3 mov dword ptr [esp+0x0C], 0x00
    CallAt(c, R32(0x9223E4u), 0x001815D1);  // 001815CB call [0x009223E4]
    c.esp = c.esp + 0x8u;  // 001815D1 add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 001815D4 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 001815D8 push eax
    c.ecx = c.esi;  // 001815D9 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 001815DB mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x001815E8);  // 001815E3 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 001815E8 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 001815EC mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 001815F4 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x001815FE);  // 001815F9 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 001815FE mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 00181602 mov eax, esi
    c.esi = Pop(c);  // 00181604 pop esi
    W32(c.fs_base, c.ecx);  // 00181605 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0018160C add esp, 0x14
    return Ret(c);  // 0018160F ret
}

// ScrEnt_SetStringIfValid: for a valid entity with a string field set (0x18ecb0), the field set (import 0x9221dc) to the string 0x825d80
void ScrEnt_SetStringIfValid(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0019B390 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0019B396 push 0xFFFFFFFF
    Push(c, 0x36FDDDu);  // 0019B398 push 0x36FDDD
    Push(c, c.eax);  // 0019B39D push eax
    W32(c.fs_base, c.esp);  // 0019B39E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0019B3A5 sub esp, 0x0C
    Push(c, c.esi);  // 0019B3A8 push esi
    Push(c, c.edi);  // 0019B3A9 push edi
    c.edi = R32(c.esp + 0x24u);  // 0019B3AA mov edi, [esp+0x24]
    Push(c, c.edi);  // 0019B3AE push edi
    CallAt(c, R32(0x922210u), 0x0019B3B5);  // 0019B3AF call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0019B3B5 add esp, 0x04
    if (c.eax != 0) goto loc_0019B426;  // 0019B3BA jnz 0x0019B426
    c.esi = R32(c.esp + 0x2Cu);  // 0019B3BC mov esi, [esp+0x2C]
    Push(c, c.esi);  // 0019B3C0 push esi
    CallAt(c, R32(0x922214u), 0x0019B3C7);  // 0019B3C1 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019B3C7 add esp, 0x04
    if (c.eax == 0) goto loc_0019B426;  // 0019B3CC jz 0x0019B426
    Push(c, c.ecx);  // 0019B3CE push ecx
    c.eax = c.esp;  // 0019B3CF mov eax, esp
    W32(c.eax, c.esi);  // 0019B3D1 mov [eax], esi
    c.eax = c.esp + 0xFu;  // 0019B3D3 lea eax, [esp+0x0F]
    W32(c.esp + 0x14u, c.esp);  // 0019B3D7 mov [esp+0x14], esp
    Push(c, c.eax);  // 0019B3DB push eax
    CallAt(c, 0x0018ECB0, 0x0019B3E1);  // 0019B3DC call 0x0018ECB0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0019B3E1 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0019B3E3 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0019B426;  // 0019B3E8 jz 0x0019B426
    Push(c, 0x825D80u);  // 0019B3EA push 0x825D80
    c.ecx = c.esp + 0x10u;  // 0019B3EF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0019B3F8);  // 0019B3F3 call 0x0011EB50
    Push(c, 0x0u);  // 0019B3F8 push 0x00
    Push(c, 0x0u);  // 0019B3FA push 0x00
    Push(c, 0x0u);  // 0019B3FC push 0x00
    c.ecx = c.esp + 0x18u;  // 0019B3FE lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0019B402 push ecx
    Push(c, c.edi);  // 0019B403 push edi
    W32(c.esp + 0x30u, 0x0u);  // 0019B404 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221DCu), 0x0019B412);  // 0019B40C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0019B412 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0019B415 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0019B419 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0019B426);  // 0019B421 call 0x0011D640
loc_0019B426:
    c.ecx = R32(c.esp + 0x14u);  // 0019B426 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 0019B42A pop edi
    W32(c.fs_base, c.ecx);  // 0019B42B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0019B432 pop esi
    c.esp = c.esp + 0x18u;  // 0019B433 add esp, 0x18
    return Ret(c);  // 0019B436 ret
}

// EntTable_AddEntry: an entry of three script strings (0x11d8b0) and two words pushed on the entity table at 0x922efc+0x130 (0x1e48f0)
void EntTable_AddEntry(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001A0EA0 push 0xFFFFFFFF
    Push(c, 0x36FFF0u);  // 001A0EA2 push 0x36FFF0
    c.eax = R32(c.fs_base);  // 001A0EA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001A0EAD push eax
    W32(c.fs_base, c.esp);  // 001A0EAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 001A0EB5 sub esp, 0x1C
    c.eax = c.esp + 0x30u;  // 001A0EB8 lea eax, [esp+0x30]
    Push(c, c.eax);  // 001A0EBC push eax
    c.ecx = c.esp + 0x4u;  // 001A0EBD lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 001A0EC1 push ecx
    W32(c.esp + 0x2Cu, 0x2u);  // 001A0EC2 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011D8B0, 0x001A0ECF);  // 001A0ECA call 0x0011D8B0
    c.edx = R32(c.eax);  // 001A0ECF mov edx, [eax]
    c.eax = c.esp + 0x3Cu;  // 001A0ED1 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 001A0ED5 push eax
    c.ecx = c.esp + 0xCu;  // 001A0ED6 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 001A0EDA push ecx
    W32(c.esp + 0x14u, c.edx);  // 001A0EDB mov [esp+0x14], edx
    CallAt(c, 0x0011D8B0, 0x001A0EE4);  // 001A0EDF call 0x0011D8B0
    c.edx = R32(c.eax);  // 001A0EE4 mov edx, [eax]
    c.eax = c.esp + 0x48u;  // 001A0EE6 lea eax, [esp+0x48]
    Push(c, c.eax);  // 001A0EEA push eax
    c.ecx = c.esp + 0x14u;  // 001A0EEB lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 001A0EEF push ecx
    W32(c.esp + 0x20u, c.edx);  // 001A0EF0 mov [esp+0x20], edx
    CallAt(c, 0x0011D8B0, 0x001A0EF9);  // 001A0EF4 call 0x0011D8B0
    c.edx = R32(c.eax);  // 001A0EF9 mov edx, [eax]
    c.eax = R32(c.esp + 0x54u);  // 001A0EFB mov eax, [esp+0x54]
    c.ecx = R32(c.esp + 0x58u);  // 001A0EFF mov ecx, [esp+0x58]
    W32(c.esp + 0x2Cu, c.ecx);  // 001A0F03 mov [esp+0x2C], ecx
    c.ecx = R32(0x922EFCu);  // 001A0F07 mov ecx, [0x00922EFC]
    W32(c.esp + 0x28u, c.eax);  // 001A0F0D mov [esp+0x28], eax
    c.esp = c.esp + 0x18u;  // 001A0F11 add esp, 0x18
    W32(c.esp + 0xCu, c.edx);  // 001A0F14 mov [esp+0x0C], edx
    c.edx = R32(c.esp + 0x44u);  // 001A0F18 mov edx, [esp+0x44]
    c.eax = c.esp + 0x4u;  // 001A0F1C lea eax, [esp+0x04]
    Push(c, c.eax);  // 001A0F20 push eax
    c.ecx = c.ecx + 0x130u;  // 001A0F21 add ecx, 0x130
    W32(c.esp + 0x1Cu, c.edx);  // 001A0F27 mov [esp+0x1C], edx
    CallAt(c, 0x001E48F0, 0x001A0F30);  // 001A0F2B call 0x001E48F0
    c.ecx = c.esp + 0x30u;  // 001A0F30 lea ecx, [esp+0x30]
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 001A0F34 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x0011D640, 0x001A0F3E);  // 001A0F39 call 0x0011D640
    c.ecx = c.esp + 0x34u;  // 001A0F3E lea ecx, [esp+0x34]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 001A0F42 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x001A0F4C);  // 001A0F47 call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 001A0F4C lea ecx, [esp+0x38]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 001A0F50 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001A0F5D);  // 001A0F58 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 001A0F5D mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 001A0F61 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 001A0F68 add esp, 0x28
    return Ret(c);  // 001A0F6B ret
}

// ScrEnt_InitFields: an entity's fields set up in turn from the strings 0x825f5c, 0x825f38, 0x825f1c, 0x825f08 and its table entry (0x1a11c0), under its SEH frame
void ScrEnt_InitFields(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001A2CD0 push 0xFFFFFFFF
    Push(c, 0x370044u);  // 001A2CD2 push 0x370044
    c.eax = R32(c.fs_base);  // 001A2CD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001A2CDD push eax
    W32(c.fs_base, c.esp);  // 001A2CDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 001A2CE5 sub esp, 0x20
    Push(c, c.ebx);  // 001A2CE8 push ebx
    Push(c, c.ebp);  // 001A2CE9 push ebp
    Push(c, c.esi);  // 001A2CEA push esi
    Push(c, c.edi);  // 001A2CEB push edi
    Push(c, 0x825F5Cu);  // 001A2CEC push 0x825F5C
    c.ecx = c.esp + 0x28u;  // 001A2CF1 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x001A2CFA);  // 001A2CF5 call 0x0011EB50
    c.esi = R32(c.esp + 0x40u);  // 001A2CFA mov esi, [esp+0x40]
    Push(c, c.esi);  // 001A2CFE push esi
    W32(c.esp + 0x3Cu, 0x0u);  // 001A2CFF mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x922D30u), 0x001A2D0D);  // 001A2D07 call [0x00922D30]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 001A2D0D or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 001A2D10 add esp, 0x04
    c.ecx = c.esp + 0x24u;  // 001A2D13 lea ecx, [esp+0x24]
    W32(c.esp + 0x38u, c.ebx);  // 001A2D17 mov [esp+0x38], ebx
    CallAt(c, 0x0011D640, 0x001A2D20);  // 001A2D1B call 0x0011D640
    Push(c, 0x825F38u);  // 001A2D20 push 0x825F38
    c.ecx = c.esp + 0x28u;  // 001A2D25 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x001A2D2E);  // 001A2D29 call 0x0011EB50
    Push(c, c.ecx);  // 001A2D2E push ecx
    c.eax = c.esp;  // 001A2D2F mov eax, esp
    W32(c.eax, c.esi);  // 001A2D31 mov [eax], esi
    c.eax = c.esp + 0x44u;  // 001A2D33 lea eax, [esp+0x44]
    W32(c.esp + 0x30u, c.esp);  // 001A2D37 mov [esp+0x30], esp
    Push(c, c.eax);  // 001A2D3B push eax
    W32(c.esp + 0x40u, 0x1u);  // 001A2D3C mov dword ptr [esp+0x40], 0x01
    CallAt(c, 0x0018E090, 0x001A2D49);  // 001A2D44 call 0x0018E090
    c.esp = c.esp + 0x8u;  // 001A2D49 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 001A2D4C lea ecx, [esp+0x24]
    W32(c.esp + 0x38u, c.ebx);  // 001A2D50 mov [esp+0x38], ebx
    CallAt(c, 0x0011D640, 0x001A2D59);  // 001A2D54 call 0x0011D640
    Push(c, 0x825F1Cu);  // 001A2D59 push 0x825F1C
    c.ecx = c.esp + 0x44u;  // 001A2D5E lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x001A2D67);  // 001A2D62 call 0x0011EB50
    Push(c, c.ecx);  // 001A2D67 push ecx
    c.eax = c.esp;  // 001A2D68 mov eax, esp
    c.ecx = c.esp + 0x28u;  // 001A2D6A lea ecx, [esp+0x28]
    W32(c.esp + 0x30u, c.esp);  // 001A2D6E mov [esp+0x30], esp
    Push(c, c.ecx);  // 001A2D72 push ecx
    W32(c.esp + 0x40u, 0x2u);  // 001A2D73 mov dword ptr [esp+0x40], 0x02
    W32(c.eax, c.esi);  // 001A2D7B mov [eax], esi
    CallAt(c, 0x001A11C0, 0x001A2D82);  // 001A2D7D call 0x001A11C0
    c.esp = c.esp + 0x8u;  // 001A2D82 add esp, 0x08
    c.ecx = c.esp + 0x40u;  // 001A2D85 lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, c.ebx);  // 001A2D89 mov [esp+0x38], ebx
    CallAt(c, 0x0011D640, 0x001A2D92);  // 001A2D8D call 0x0011D640
    Push(c, c.ecx);  // 001A2D92 push ecx
    W32(c.esp + 0x44u, c.esp);  // 001A2D93 mov [esp+0x44], esp
    c.eax = c.esp;  // 001A2D97 mov eax, esp
    c.edx = c.esp + 0x44u;  // 001A2D99 lea edx, [esp+0x44]
    Push(c, c.edx);  // 001A2D9D push edx
    W32(c.eax, c.esi);  // 001A2D9E mov [eax], esi
    CallAt(c, 0x001A11C0, 0x001A2DA5);  // 001A2DA0 call 0x001A11C0
    Push(c, c.esi);  // 001A2DA5 push esi
    c.ebp = c.eax;  // 001A2DA6 mov ebp, eax
    CallAt(c, 0x0011DB20, 0x001A2DAD);  // 001A2DA8 call 0x0011DB20
    c.edi = c.eax;  // 001A2DAD mov edi, eax
    c.esp = c.esp + 0xCu;  // 001A2DAF add esp, 0x0C
    if (c.edi == 0) {  // 001A2DB4 jnz 0x001A2DBB
        c.edi = 0x922E94u;  // 001A2DB6 mov edi, 0x922E94
    }
    Push(c, 0xFEDDBEAu);  // 001A2DBB push 0xFEDDBEA
    c.ecx = c.edi;  // 001A2DC0 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001A2DC7);  // 001A2DC2 call 0x0011DB70
    if (c.eax == 0) {  // 001A2DC9 jnz 0x001A2DDD
        c.eax = R32(0x922EC0u);  // 001A2DCB mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001A2DD0 push eax
        Push(c, 0xFEDDBEAu);  // 001A2DD1 push 0xFEDDBEA
        c.ecx = c.edi;  // 001A2DD6 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001A2DDD);  // 001A2DD8 call 0x0011EA10
    }
    c.ecx = R32(c.ebp);  // 001A2DDD mov ecx, [ebp]
    W32(c.eax, c.ecx);  // 001A2DE0 mov [eax], ecx
    Push(c, 0x825F08u);  // 001A2DE2 push 0x825F08
    c.ecx = c.esp + 0x2Cu;  // 001A2DE7 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x001A2DF0);  // 001A2DEB call 0x0011EB50
    Push(c, c.ecx);  // 001A2DF0 push ecx
    c.eax = c.esp;  // 001A2DF1 mov eax, esp
    c.edx = c.esp + 0x27u;  // 001A2DF3 lea edx, [esp+0x27]
    W32(c.esp + 0x44u, c.esp);  // 001A2DF7 mov [esp+0x44], esp
    Push(c, c.edx);  // 001A2DFB push edx
    W32(c.esp + 0x40u, 0x3u);  // 001A2DFC mov dword ptr [esp+0x40], 0x03
    W32(c.eax, c.esi);  // 001A2E04 mov [eax], esi
    CallAt(c, 0x00190610, 0x001A2E0B);  // 001A2E06 call 0x00190610
    c.esp = c.esp + 0x8u;  // 001A2E0B add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 001A2E0E lea ecx, [esp+0x28]
    W32(c.esp + 0x38u, c.ebx);  // 001A2E12 mov [esp+0x38], ebx
    CallAt(c, 0x0011D640, 0x001A2E1B);  // 001A2E16 call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 001A2E1B mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 001A2E1F pop edi
    c.esi = Pop(c);  // 001A2E20 pop esi
    c.ebp = Pop(c);  // 001A2E21 pop ebp
    W32(c.fs_base, c.ecx);  // 001A2E22 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001A2E29 pop ebx
    c.esp = c.esp + 0x2Cu;  // 001A2E2A add esp, 0x2C
    return Ret(c);  // 001A2E2D ret
}

// ScrCallRecord5_Init: a call record (vtable 0x825c14) set from its arguments: function, three words, two script string copies and more words (ret 0x24)
void ScrCallRecord5_Init(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001E4150 push 0xFFFFFFFF
    Push(c, 0x372223u);  // 001E4152 push 0x372223
    c.eax = R32(c.fs_base);  // 001E4157 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E415D push eax
    W32(c.fs_base, c.esp);  // 001E415E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001E4165 push ecx
    Push(c, c.esi);  // 001E4166 push esi
    c.esi = c.ecx;  // 001E4167 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 001E4169 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 001E416D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 001E4171 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 001E4175 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 001E4178 mov eax, [esp+0x20]
    W32(c.esi, 0x825C14u);  // 001E417C mov dword ptr [esi], 0x825C14
    c.edx = R32(c.ecx);  // 001E4182 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 001E4184 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 001E4187 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 001E4189 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 001E418D mov [esi+0x0C], ecx
    Push(c, c.edx);  // 001E4190 push edx
    c.ecx = c.esi + 0x10u;  // 001E4191 lea ecx, [esi+0x10]
    W32(c.esp + 0x14u, 0x0u);  // 001E4194 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x001E41A1);  // 001E419C call 0x0011D5E0
    c.eax = R32(c.esp + 0x28u);  // 001E41A1 mov eax, [esp+0x28]
    c.ecx = R32(c.eax);  // 001E41A5 mov ecx, [eax]
    c.edx = R32(c.esp + 0x2Cu);  // 001E41A7 mov edx, [esp+0x2C]
    W32(c.esi + 0x14u, c.ecx);  // 001E41AB mov [esi+0x14], ecx
    c.ecx = R32(c.esp + 0x30u);  // 001E41AE mov ecx, [esp+0x30]
    c.eax = R32(c.edx);  // 001E41B2 mov eax, [edx]
    Push(c, c.ecx);  // 001E41B4 push ecx
    c.ecx = c.esi + 0x1Cu;  // 001E41B5 lea ecx, [esi+0x1C]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 001E41B8 mov byte ptr [esp+0x14], 0x01
    W32(c.esi + 0x18u, c.eax);  // 001E41BD mov [esi+0x18], eax
    CallAt(c, 0x0011D5E0, 0x001E41C5);  // 001E41C0 call 0x0011D5E0
    c.edx = R32(c.esp + 0x34u);  // 001E41C5 mov edx, [esp+0x34]
    c.eax = R32(c.edx);  // 001E41C9 mov eax, [edx]
    c.ecx = R32(c.esp + 0x38u);  // 001E41CB mov ecx, [esp+0x38]
    W32(c.esi + 0x20u, c.eax);  // 001E41CF mov [esi+0x20], eax
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 001E41D2 mov dl, byte ptr [ecx]
    c.ecx = R32(c.esp + 0x8u);  // 001E41D4 mov ecx, [esp+0x08]
    W8(c.esi + 0x24u, uint8_t((c.edx & 0xFF)));  // 001E41D8 mov byte ptr [esi+0x24], dl
    c.eax = c.esi;  // 001E41DB mov eax, esi
    c.esi = Pop(c);  // 001E41DD pop esi
    W32(c.fs_base, c.ecx);  // 001E41DE mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001E41E5 add esp, 0x10
    return Ret(c, 0x24);  // 001E41E8 ret 0x24
}

// ScrCallRecord5_Invoke: a call record's function (+4) called with its words and copies of its two script strings
void ScrCallRecord5_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001E41F0 push 0xFFFFFFFF
    Push(c, 0x372198u);  // 001E41F2 push 0x372198
    c.eax = R32(c.fs_base);  // 001E41F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E41FD push eax
    W32(c.fs_base, c.esp);  // 001E41FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 001E4205 sub esp, 0x08
    Push(c, c.esi);  // 001E4208 push esi
    c.esi = c.ecx;  // 001E4209 mov esi, ecx
    c.ecx = R32(c.esi + 0x20u);  // 001E420B mov ecx, [esi+0x20]
    c.eax = 0u;  // 001E420E xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x24u)));  // 001E4210 mov al, byte ptr [esi+0x24]
    c.edx = c.esi + 0x1Cu;  // 001E4213 lea edx, [esi+0x1C]
    Push(c, c.eax);  // 001E4216 push eax
    Push(c, c.ecx);  // 001E4217 push ecx
    Push(c, c.ecx);  // 001E4218 push ecx
    c.ecx = c.esp;  // 001E4219 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 001E421B mov [esp+0x10], esp
    Push(c, c.edx);  // 001E421F push edx
    CallAt(c, 0x0011D5E0, 0x001E4225);  // 001E4220 call 0x0011D5E0
    c.eax = R32(c.esi + 0x18u);  // 001E4225 mov eax, [esi+0x18]
    c.ecx = R32(c.esi + 0x14u);  // 001E4228 mov ecx, [esi+0x14]
    Push(c, c.eax);  // 001E422B push eax
    Push(c, c.ecx);  // 001E422C push ecx
    Push(c, c.ecx);  // 001E422D push ecx
    c.edx = c.esi + 0x10u;  // 001E422E lea edx, [esi+0x10]
    c.ecx = c.esp;  // 001E4231 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 001E4233 mov [esp+0x20], esp
    Push(c, c.edx);  // 001E4237 push edx
    W32(c.esp + 0x30u, 0x0u);  // 001E4238 mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D5E0, 0x001E4245);  // 001E4240 call 0x0011D5E0
    c.eax = R32(c.esi + 0xCu);  // 001E4245 mov eax, [esi+0x0C]
    Push(c, c.eax);  // 001E4248 push eax
    Push(c, c.ecx);  // 001E4249 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 001E424A mov ecx, [esi+0x08]
    c.eax = c.esp;  // 001E424D mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001E424F mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 001E4253 mov [eax], ecx
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 001E4255 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x001E4260);  // 001E425D call [esi+0x04]
    c.ecx = R32(c.esp + 0x2Cu);  // 001E4260 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x20u;  // 001E4264 add esp, 0x20
    W32(c.fs_base, c.ecx);  // 001E4267 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 001E426E pop esi
    c.esp = c.esp + 0x14u;  // 001E426F add esp, 0x14
    return Ret(c);  // 001E4272 ret
}

// ScrCallRecord6_Init: a call record (vtable 0x825c50) set from its arguments: function, five words and a script string copy (ret 0x18)
void ScrCallRecord6_Init(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001E4430 push 0xFFFFFFFF
    Push(c, 0x372178u);  // 001E4432 push 0x372178
    c.eax = R32(c.fs_base);  // 001E4437 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E443D push eax
    W32(c.fs_base, c.esp);  // 001E443E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001E4445 push ecx
    Push(c, c.esi);  // 001E4446 push esi
    c.esi = c.ecx;  // 001E4447 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 001E4449 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 001E444D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 001E4451 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 001E4455 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 001E4458 mov eax, [esp+0x20]
    W32(c.esi, 0x825C50u);  // 001E445C mov dword ptr [esi], 0x825C50
    c.edx = R32(c.ecx);  // 001E4462 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 001E4464 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 001E4467 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 001E4469 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 001E446D mov [esi+0x0C], ecx
    c.eax = R32(c.edx);  // 001E4470 mov eax, [edx]
    c.ecx = R32(c.esp + 0x28u);  // 001E4472 mov ecx, [esp+0x28]
    W32(c.esi + 0x10u, c.eax);  // 001E4476 mov [esi+0x10], eax
    c.edx = R32(c.ecx);  // 001E4479 mov edx, [ecx]
    c.eax = R32(c.esp + 0x2Cu);  // 001E447B mov eax, [esp+0x2C]
    Push(c, c.eax);  // 001E447F push eax
    c.ecx = c.esi + 0x18u;  // 001E4480 lea ecx, [esi+0x18]
    W32(c.esp + 0x14u, 0x0u);  // 001E4483 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x14u, c.edx);  // 001E448B mov [esi+0x14], edx
    CallAt(c, 0x0011D5E0, 0x001E4493);  // 001E448E call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 001E4493 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 001E4497 mov eax, esi
    c.esi = Pop(c);  // 001E4499 pop esi
    W32(c.fs_base, c.ecx);  // 001E449A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001E44A1 add esp, 0x10
    return Ret(c, 0x18);  // 001E44A4 ret 0x18
}

// ScrKeyTable_SetNew: a key table entry (0x28 bytes from 0x2fb3d0, made by 0x458f60) set under the key given (0x11ea10) (ret 8)
void ScrKeyTable_SetNew(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 001E49B0 push 0xFFFFFFFF
    Push(c, 0x3721BBu);  // 001E49B2 push 0x3721BB
    c.eax = R32(c.fs_base);  // 001E49B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E49BD push eax
    W32(c.fs_base, c.esp);  // 001E49BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001E49C5 push ecx
    Push(c, c.esi);  // 001E49C6 push esi
    Push(c, 0x4u);  // 001E49C7 push 0x04
    Push(c, 0x28u);  // 001E49C9 push 0x28
    c.esi = c.ecx;  // 001E49CB mov esi, ecx
    CallAt(c, 0x002FB3D0, 0x001E49D2);  // 001E49CD call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 001E49D2 add esp, 0x08
    W32(c.esp + 0x4u, c.eax);  // 001E49D5 mov [esp+0x04], eax
    ua = c.eax;
    W32(c.esp + 0x10u, 0x1u);  // 001E49DB mov dword ptr [esp+0x10], 0x01
    if (ua != 0) {  // 001E49E3 jz 0x001E49F3
        c.ecx = R32(c.esp + 0x1Cu);  // 001E49E5 mov ecx, [esp+0x1C]
        Push(c, c.ecx);  // 001E49E9 push ecx
        c.ecx = c.eax;  // 001E49EA mov ecx, eax
        CallAt(c, 0x00458F60, 0x001E49F1);  // 001E49EC call 0x00458F60
        goto loc_001E49F5;  // 001E49F1 jmp 0x001E49F5
    }
    c.eax = 0u;  // 001E49F3 xor eax, eax
loc_001E49F5:
    c.edx = R32(c.esp + 0x18u);  // 001E49F5 mov edx, [esp+0x18]
    Push(c, c.eax);  // 001E49F9 push eax
    Push(c, c.edx);  // 001E49FA push edx
    c.ecx = c.esi;  // 001E49FB mov ecx, esi
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 001E49FD mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011EA10, 0x001E4A0A);  // 001E4A05 call 0x0011EA10
    c.ecx = R32(c.esp + 0x8u);  // 001E4A0A mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 001E4A0E pop esi
    W32(c.fs_base, c.ecx);  // 001E4A0F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001E4A16 add esp, 0x10
    return Ret(c, 0x8);  // 001E4A19 ret 0x08
}

// ScrCallRecord5_Dtor: a call record's two script strings (+0x1c, +0x10) released and the base vtable 0x7f48d4 set
void ScrCallRecord5_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001E5770 push 0xFFFFFFFF
    Push(c, 0x372223u);  // 001E5772 push 0x372223
    c.eax = R32(c.fs_base);  // 001E5777 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E577D push eax
    W32(c.fs_base, c.esp);  // 001E577E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001E5785 push ecx
    Push(c, c.esi);  // 001E5786 push esi
    c.esi = c.ecx;  // 001E5787 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 001E5789 mov [esp+0x04], esi
    c.ecx = c.esi + 0x1Cu;  // 001E578D lea ecx, [esi+0x1C]
    W32(c.esp + 0x10u, 0x1u);  // 001E5790 mov dword ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x001E579D);  // 001E5798 call 0x0011D640
    c.ecx = c.esi + 0x10u;  // 001E579D lea ecx, [esi+0x10]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 001E57A0 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x001E57AA);  // 001E57A5 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 001E57AA mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 001E57AE mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 001E57B4 pop esi
    W32(c.fs_base, c.ecx);  // 001E57B5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001E57BC add esp, 0x10
    return Ret(c);  // 001E57BF ret
}

// ScrCallRecord6_Dtor: a call record's script string (+0x18) released and the base vtable 0x7f48d4 set
void ScrCallRecord6_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001E5850 push 0xFFFFFFFF
    Push(c, 0x372178u);  // 001E5852 push 0x372178
    c.eax = R32(c.fs_base);  // 001E5857 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E585D push eax
    W32(c.fs_base, c.esp);  // 001E585E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001E5865 push ecx
    Push(c, c.esi);  // 001E5866 push esi
    c.esi = c.ecx;  // 001E5867 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 001E5869 mov [esp+0x04], esi
    c.ecx = c.esi + 0x18u;  // 001E586D lea ecx, [esi+0x18]
    W32(c.esp + 0x10u, 0x0u);  // 001E5870 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x001E587D);  // 001E5878 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 001E587D mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 001E5881 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 001E5887 pop esi
    W32(c.fs_base, c.ecx);  // 001E5888 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001E588F add esp, 0x10
    return Ret(c);  // 001E5892 ret
}

// IntMap_Insert: a key looked up in an int map (0x1e6330) and, when missing, inserted (0x45c270, 0x1e6a00); the entry's value returned (ret 4)
void IntMap_Insert(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 001E6C50 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 001E6C56 push 0xFFFFFFFF
    Push(c, 0x372390u);  // 001E6C58 push 0x372390
    Push(c, c.eax);  // 001E6C5D push eax
    W32(c.fs_base, c.esp);  // 001E6C5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 001E6C65 sub esp, 0x24
    Push(c, c.esi);  // 001E6C68 push esi
    Push(c, c.edi);  // 001E6C69 push edi
    c.edi = R32(c.esp + 0x3Cu);  // 001E6C6A mov edi, [esp+0x3C]
    Push(c, c.edi);  // 001E6C6E push edi
    c.eax = c.esp + 0x40u;  // 001E6C6F lea eax, [esp+0x40]
    Push(c, c.eax);  // 001E6C73 push eax
    c.esi = c.ecx;  // 001E6C74 mov esi, ecx
    CallAt(c, 0x001E6330, 0x001E6C7B);  // 001E6C76 call 0x001E6330
    c.eax = R32(c.esi + 0x8u);  // 001E6C7B mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x3Cu);  // 001E6C7E mov ecx, [esp+0x3C]
    if (c.ecx == c.eax) {  // 001E6C84 jnz 0x001E6CFD
        Push(c, c.ebx);  // 001E6C86 push ebx
        c.ebx = 0u;  // 001E6C87 xor ebx, ebx
        W32(c.esp + 0x14u, c.ebx);  // 001E6C89 mov [esp+0x14], ebx
        W32(c.esp + 0x18u, c.ebx);  // 001E6C8D mov [esp+0x18], ebx
        W32(c.esp + 0x1Cu, c.ebx);  // 001E6C91 mov [esp+0x1C], ebx
        c.ecx = R32(c.edi);  // 001E6C95 mov ecx, [edi]
        c.edx = c.esp + 0x14u;  // 001E6C97 lea edx, [esp+0x14]
        W32(c.esp + 0x20u, c.ecx);  // 001E6C9B mov [esp+0x20], ecx
        Push(c, c.edx);  // 001E6C9F push edx
        c.ecx = c.esp + 0x28u;  // 001E6CA0 lea ecx, [esp+0x28]
        W32(c.esp + 0x3Cu, c.ebx);  // 001E6CA4 mov [esp+0x3C], ebx
        W32(c.esp + 0x28u, c.ebx);  // 001E6CA8 mov [esp+0x28], ebx
        W32(c.esp + 0x2Cu, c.ebx);  // 001E6CAC mov [esp+0x2C], ebx
        W32(c.esp + 0x30u, c.ebx);  // 001E6CB0 mov [esp+0x30], ebx
        CallAt(c, 0x0045C270, 0x001E6CB9);  // 001E6CB4 call 0x0045C270
        c.eax = c.esp + 0x20u;  // 001E6CB9 lea eax, [esp+0x20]
        Push(c, c.eax);  // 001E6CBD push eax
        c.ecx = c.esp + 0x10u;  // 001E6CBE lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 001E6CC2 push ecx
        c.ecx = c.esi;  // 001E6CC3 mov ecx, esi
        W8(c.esp + 0x40u, uint8_t(0x1u));  // 001E6CC5 mov byte ptr [esp+0x40], 0x01
        CallAt(c, 0x001E6A00, 0x001E6CCF);  // 001E6CCA call 0x001E6A00
        c.esi = R32(c.eax);  // 001E6CCF mov esi, [eax]
        c.eax = R32(c.esp + 0x24u);  // 001E6CD1 mov eax, [esp+0x24]
        W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 001E6CD5 mov byte ptr [esp+0x38], bl
        ua = c.eax; ub = c.ebx;
        c.ebx = Pop(c);  // 001E6CDB pop ebx
        if (ua != ub) {  // 001E6CDC jz 0x001E6CE7
            Push(c, c.eax);  // 001E6CDE push eax
            CallAt(c, 0x002F5E10, 0x001E6CE4);  // 001E6CDF call 0x002F5E10
            c.esp = c.esp + 0x4u;  // 001E6CE4 add esp, 0x04
        }
        c.edi = Pop(c);  // 001E6CE7 pop edi
        c.eax = c.esi + 0xCu;  // 001E6CE8 lea eax, [esi+0x0C]
        c.esi = Pop(c);  // 001E6CEB pop esi
        c.ecx = R32(c.esp + 0x24u);  // 001E6CEC mov ecx, [esp+0x24]
        W32(c.fs_base, c.ecx);  // 001E6CF0 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x30u;  // 001E6CF7 add esp, 0x30
        return Ret(c, 0x4);  // 001E6CFA ret 0x04
    }
    c.eax = c.ecx + 0xCu;  // 001E6CFD lea eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x2Cu);  // 001E6D00 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 001E6D04 pop edi
    c.esi = Pop(c);  // 001E6D05 pop esi
    W32(c.fs_base, c.ecx);  // 001E6D06 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x30u;  // 001E6D0D add esp, 0x30
    return Ret(c, 0x4);  // 001E6D10 ret 0x04
}

}  // namespace
}  // namespace decomp

using namespace decomp;

DECOMP_FUNC(00119A20) { ScrString_EqualsInt(ctx); }
DECOMP_FUNC(00119A80) { ScrHandle_GetString2AA0(ctx); }
DECOMP_FUNC(00119B70) { ScrHandle_GetString2AE0(ctx); }
DECOMP_FUNC(00119BE0) { ScrHandle_GetString2AE8(ctx); }
DECOMP_FUNC(00119C90) { ScrHandle_GetString2B10(ctx); }
DECOMP_FUNC(00119DE0) { ScrHandle_GetString2B28(ctx); }
DECOMP_FUNC(00119E50) { ScrHandle_GetString2B48(ctx); }
DECOMP_FUNC(00119EF0) { ScrHandle_GetString2B50(ctx); }
DECOMP_FUNC(0011A030) { ScrHandle_GetString2C18(ctx); }
DECOMP_FUNC(0011A0D0) { ScrHandle_GetString2C28(ctx); }
DECOMP_FUNC(0011A170) { ScrHandle_GetString2C40(ctx); }
DECOMP_FUNC(0011A560) { ScrValue_GetString267C(ctx); }
DECOMP_FUNC(0011A6B0) { ScrValue_GetString22D8(ctx); }
DECOMP_FUNC(0011A7D0) { ScrString_AppendInt(ctx); }
DECOMP_FUNC(0011A9B0) { ScrLevel_Dtor(ctx); }
DECOMP_FUNC(0011B130) { ScrSystem_Dtor(ctx); }
DECOMP_FUNC(0011B2D0) { ScrHandle_GetString2DC8(ctx); }
DECOMP_FUNC(0011CAE0) { ScrHandle_GetString2D28(ctx); }
DECOMP_FUNC(0011EFC0) { ScriptStringRep_New(ctx); }
DECOMP_FUNC(0011F7B0) { ScrHandle_GetString2DB8(ctx); }
DECOMP_FUNC(00121270) { Scr_RegisterLevelVars(ctx); }
DECOMP_FUNC(00121420) { Scr_TraceDown(ctx); }
DECOMP_FUNC(00135ED0) { Scr_SetArgFlags(ctx); }
DECOMP_FUNC(00138A40) { Scr_CountArgMatches(ctx); }
DECOMP_FUNC(0013DDF0) { Scr_GetArgIntPair(ctx); }
DECOMP_FUNC(0014E8C0) { ScrEnt_TrackPlayer(ctx); }
DECOMP_FUNC(0015D170) { Scr_SetMenuStrings(ctx); }
DECOMP_FUNC(001653B0) { Scr_SpawnFromArgs(ctx); }
DECOMP_FUNC(0017A650) { ScrCallRecord_Init(ctx); }
DECOMP_FUNC(0017B780) { ScrCallRecord_Dtor(ctx); }
DECOMP_FUNC(0017E090) { PtrVector_FillConstruct(ctx); }
DECOMP_FUNC(0017E2C0) { KeyArrayList_InsertRange(ctx); }
DECOMP_FUNC(0017F4E0) { KeyArrayList_InsertRange2(ctx); }
DECOMP_FUNC(0017F590) { KeyArrayMap_Construct(ctx); }
DECOMP_FUNC(0017F860) { KeyArrayList_InsertRange3(ctx); }
DECOMP_FUNC(0017FF50) { KeyArrayMap_Insert(ctx); }
DECOMP_FUNC(00180FD0) { KeyArrayMap_Insert3(ctx); }
DECOMP_FUNC(001811E0) { ScrHandle_GetString2AD8(ctx); }
DECOMP_FUNC(001813D0) { ScrHandle_GetField976440(ctx); }
DECOMP_FUNC(00181450) { ScrHandle_GetString2D40(ctx); }
DECOMP_FUNC(001815A0) { ScrValue_GetString23E4(ctx); }
DECOMP_FUNC(0019B390) { ScrEnt_SetStringIfValid(ctx); }
DECOMP_FUNC(001A0EA0) { EntTable_AddEntry(ctx); }
DECOMP_FUNC(001A2CD0) { ScrEnt_InitFields(ctx); }
DECOMP_FUNC(001E4150) { ScrCallRecord5_Init(ctx); }
DECOMP_FUNC(001E41F0) { ScrCallRecord5_Invoke(ctx); }
DECOMP_FUNC(001E4430) { ScrCallRecord6_Init(ctx); }
DECOMP_FUNC(001E49B0) { ScrKeyTable_SetNew(ctx); }
DECOMP_FUNC(001E5770) { ScrCallRecord5_Dtor(ctx); }
DECOMP_FUNC(001E5850) { ScrCallRecord6_Dtor(ctx); }
DECOMP_FUNC(001E6C50) { IntMap_Insert(ctx); }
