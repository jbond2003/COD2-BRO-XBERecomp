// Small engine helpers (messages, parsing, keys, client, script, animation and text) in 0x2A0000-0x2F3FFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small6.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
#include "decomp/regs.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// FS_FileOpens (002A2290): whether a file opens (0x29CDE0 for reading, the flag at 0x940280 set); it is closed again
// (FS_FCloseFile)
void FS_FileOpens(X86Context& c) {
    Push(c, c.ecx);
    Push(c, 0x0u);
    Push(c, 0x0u);
    c.eax = c.esp + 0x8u;
    Push(c, c.eax);
    Push(c, c.ecx);
    W32(0x940280u, 0x1u);
    CallAt(c, 0x0029CDE0, 0x002A22AA);
    c.eax = R32(c.esp + 0x10u);
    c.esp = c.esp + 0x10u;
    if (c.eax == 0) {
        c.ecx = Pop(c);
        return Ret(c);
    }
    Push(c, c.eax);
    CallAt(c, 0x00297D70, 0x002A22BD);
    c.esp = c.esp + 0x4u;
    c.eax = 0x1u;
    c.ecx = Pop(c);
    return Ret(c);
}

// Cvar_InitWithExtra (002A2420): the cvar 0x8340D0 made (Cvar_Get, flags 0x48) and kept at 0x940358, then on to
// Cvar_Init
void Cvar_InitWithExtra(X86Context& c) {
    Push(c, 0x48u);
    Push(c, 0x82E098u);
    Push(c, 0x8340D0u);
    CallAt(c, 0x0029C2D0, 0x002A2431);
    c.esp = c.esp + 0xCu;
    W32(0x940358u, c.eax);
    return Jump(c, 0x002A23B0);
}

// AngleVectors2D (002A2940): the sine and cosine of the angle argument (scaled by 0x83EDD8, FastSinCos) stored as
// forward (esi) and right (edi) vectors in the plane when each is set (in: ESI, EDI)
void AngleVectors2D(X86Context& c) {
    Push(c, c.ecx);
    x87_push(c, double(F(c.esp + 0x8u)));
    c.ecx = c.esp + 0x8u;
    { uint32_t ea = (uint32_t)(0x83EDD8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    FstpF(c, c.esp + 0x8u);
    c.eax = R32(c.esp + 0x8u);
    Push(c, c.eax);
    c.eax = c.esp + 0x4u;
    CallAt(c, 0x000110F0, 0x002A2961);
    LoadSS(c, 1, R32(c.esp + 0xCu));
    LoadSS(c, 2, R32(c.esp + 0x4u));
    c.xmm[0] = X86Xmm{};
    c.esp = c.esp + 0x4u;
    if (c.esi != 0) {
        W32(c.esi, c.xmm[1].u[0]);
        W32(c.esi + 0x4u, c.xmm[2].u[0]);
        W32(c.esi + 0x8u, c.xmm[0].u[0]);
    }
    if (c.edi != 0) {
        W32(c.edi, c.xmm[2].u[0]);
        c.xmm[2] = c.xmm[0];
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];
        W32(c.edi + 0x4u, c.xmm[2].u[0]);
        W32(c.edi + 0x8u, c.xmm[0].u[0]);
    }
    c.ecx = Pop(c);
    return Ret(c);
}

// FX_InitEmitter (002A4660): an emitter (edi, vtable 0x8376FC) filled from eax, ecx, xmm0 and the argument and given
// a tag origin record (FX_GetEntityTagOrigin) pushed on the list at 0x988714 (in: EDI, XMM0, EAX, ECX)
void FX_InitEmitter(X86Context& c) {
    Push(c, c.ebx);
    c.ebx = 0u;
    W32(c.edi + 0xCu, c.ebx);
    W16(c.edi + 0x2Au, uint16_t((c.ebx & 0xFFFF)));
    Push(c, c.esi);
    c.esi = R32(c.esp + 0xCu);
    W32(c.edi + 0x20u, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    Push(c, 0x10u);
    W32(c.edi + 0x8u, c.eax);
    W32(c.edi + 0xCu, c.esi);
    W32(c.edi + 0x10u, c.ecx);
    W32(c.edi + 0x14u, c.ebx);
    W32(c.edi + 0x24u, c.xmm[0].u[0]);
    W16(c.edi + 0x28u, uint16_t((c.ebx & 0xFFFF)));
    W32(c.edi + 0x4u, c.ebx);
    W16(c.edi + 0x2Au, uint16_t((c.ebx & 0xFFFF)));
    W32(c.edi, 0x8376FCu);
    CallAt(c, 0x00042C10, 0x002A46A0);
    c.esp = c.esp + 0x4u;
    if (c.eax != c.ebx) {
        W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));
        c.ebx = c.eax;
    }
    Push(c, c.esi);
    Push(c, c.ebx);
    W32(c.esp + 0x14u, c.ebx);
    CallAt(c, 0x002462B0, 0x002A46B7);
    c.edx = c.esp + 0xCu;
    Push(c, c.edx);
    c.esi = 0x988714u;
    CallAt(c, 0x000138C0, 0x002A46C6);
    c.esi = Pop(c);
    W32(c.edi + 0x2Cu, c.ebx);
    c.eax = c.edi;
    c.ebx = Pop(c);
    return Ret(c, 0x4);
}

// FXCmd_SetName (002A6D30): when eax is set, a command allocated (FXCmd_Alloc), flagged, its kind set to 3, the name
// argument copied (0x1EED80, at most 0x7F) to its +0x134 and committed (FXCmd_Commit) (ret 4) (in: EAX, EBX)
void FXCmd_SetName(X86Context& c) {
    c.esp = c.esp - 0x80u;
    if (c.eax == 0) {
        c.esp = c.esp + 0x80u;
        return Ret(c, 0x4);
    }
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, c.ecx);
    Push(c, c.eax);
    c.esi = c.ebx;
    CallAt(c, 0x002A5A40, 0x002A6D4E);
    c.eax = R32(c.ebx + 0x8D20u);
    W32(c.eax, R32(c.eax) | 0x1u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFEu);
    c.edx = R32(c.esp + 0x8Cu);
    Push(c, 0x7Fu);
    W32(c.eax + 0x1B4u, 0x3u);
    Push(c, c.edx);
    c.eax = c.esp + 0x10u;
    Push(c, c.eax);
    CallAt(c, 0x001EED80, 0x002A6D79);
    c.eax = R32(c.ebx + 0x8D20u);
    W8(c.esp + 0x93u, uint8_t(0x0u));
    W32(c.eax, R32(c.eax) | 0x40u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFBFu);
    c.edi = c.eax + 0x134u;
    c.ecx = 0x20u;
    c.esi = c.esp + 0x14u;
    x86_rep_movs(c, kernel::g_base, 4);
    c.esp = c.esp + 0xCu;
    c.esi = c.ebx;
    CallAt(c, 0x00298E90, 0x002A6DA9);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0x80u;
    return Ret(c, 0x4);
}

// FX_SetField30 (002A7F30): xmm0 stored at eax+0x30 (in: EAX, XMM0)
void FX_SetField30(X86Context& c) {
    W32(c.eax + 0x30u, c.xmm[0].u[0]);
    return Ret(c);
}

// FX_ClearField3C (002A7F60): the word at eax+0x3C cleared (in: EAX)
void FX_ClearField3C(X86Context& c) {
    W32(c.eax + 0x3Cu, 0x0u);
    return Ret(c);
}

// Res_ClearBody (002A8170): the 0x63 words at eax+4 cleared (in: EAX)
void Res_ClearBody(X86Context& c) {
    Push(c, c.edi);
    c.edi = c.eax;
    c.edi = c.edi + 0x4u;
    c.ecx = 0x63u;
    c.eax = 0u;
    x86_rep_stos(c, kernel::g_base, 4);
    c.edi = Pop(c);
    return Ret(c);
}

// Com_GetField04_2A81A0 (002A81A0): the word at eax+4 (in: EAX)
void Com_GetField04_2A81A0(X86Context& c) {
    c.eax = R32(c.eax + 0x4u);
    return Ret(c);
}

// Com_SetSlot04 (002A81B0): ecx stored at eax+4 + edx*4 (in: EAX, EDX, ECX)
void Com_SetSlot04(X86Context& c) {
    W32(c.eax + c.edx * 4 + 0x4u, c.ecx);
    return Ret(c);
}

// Com_CopyRecord30 (002A81E0): 12 words copied from eax to edx (in: EAX, EDX)
void Com_CopyRecord30(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.ecx = 0xCu;
    c.esi = c.eax;
    c.edi = c.edx;
    x86_rep_movs(c, kernel::g_base, 4);
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// Snd_IsAliasDefault (002A8290): whether the alias of slot eax in ecx is missing or has default values (volume range
// at 0x965D00 + 0x30 each, volume 1, distance range) (in: EAX, ECX, EDX)
void Snd_IsAliasDefault(X86Context& c) {
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.eax * 2 + 0x18u)));
    if ((c.eax & 0xFFFF) == 0) goto loc_002A82D1;
    c.eax = (c.eax & 0xFFFF);
    c.ecx = c.eax + c.eax * 2;
    c.ecx = c.ecx << 4u;
    c.ecx = c.ecx + 0x965D00u;
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    if (c.xmm[0].f[0] > F(c.ecx)) goto loc_002A82D1;
    LoadSS(c, 0, R32(c.ecx));
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002A82D1;
    SetLow16(c.edx, uint32_t(R16(c.ecx + 0x8u)));
    if (int16_t((c.edx & 0xFFFF)) > int16_t(uint32_t(R16(c.ecx + 0xAu)))) goto loc_002A82D1;
    c.eax = 0u;
    return Ret(c);
loc_002A82D1:
    c.eax = 0x1u;
    return Ret(c);
}

// Com_ReturnOneFloat (002A8320): returns 1.0 (0x83EB20) in xmm0
void Com_ReturnOneFloat(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB20u));
    return Ret(c);
}

// Com_GetField08_2A8390 (002A8390): the word at eax+8 (in: EAX)
void Com_GetField08_2A8390(X86Context& c) {
    c.eax = R32(c.eax + 0x8u);
    return Ret(c);
}

// Com_ReturnZero_2A83A0 (002A83A0): returns 0
void Com_ReturnZero_2A83A0(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// Com_IncGlobal8D508C (002A83E0): the word at 0x8D508C raised by one
void Com_IncGlobal8D508C(X86Context& c) {
    W32(0x8D508Cu, R32(0x8D508Cu) + 1u);
    return Ret(c);
}

// Com_SetGlobal964CD0 (002A86D0): eax stored at 0x964CD0 (in: EAX)
void Com_SetGlobal964CD0(X86Context& c) {
    W32(0x964CD0u, c.eax);
    return Ret(c);
}

// CG_VMCallIfActive (002A8730): when the client game is active (0x964CD4 2) its VM called (VM_Call, 0x0C); else 0
void CG_VMCallIfActive(X86Context& c) {
    if (R32(0x964CD4u) != 0x2u) {
        c.eax = 0u;
        return Ret(c);
    }
    c.edx = R32(0x95F50Cu);
    Push(c, 0xCu);
    CallAt(c, 0x002A84E0, 0x002A8749);
    c.esp = c.esp + 0x4u;
    return Ret(c);
}

// CG_ReturnZero_2A8770 (002A8770): returns 0
void CG_ReturnZero_2A8770(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// CG_ReturnZero_2A8780 (002A8780): returns 0
void CG_ReturnZero_2A8780(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// SV_GetClientView (002A8790): a client's (eax, 0 or 1 after a warning) 11-word view copied from the server's client
// table (0x927E8C, 0xEC0 each) to edx (in: EAX)
void SV_GetClientView(X86Context& c) {
    if (int32_t(c.eax) >= 0) {
        if (int32_t(c.eax) < int32_t(0x1u)) goto loc_002A87A9;
    }
    Push(c, c.eax);
    Push(c, 0x832E34u);
    Push(c, 0x1u);
    CallAt(c, 0x002938F0, 0x002A87A6);
    c.esp = c.esp + 0xCu;
loc_002A87A9:
    c.ecx = R32(0x927E8Cu);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0xEC0u));
    Push(c, c.esi);
    Push(c, c.edi);
    c.esi = c.eax + c.ecx * 1 + 0x30u;
    c.ecx = 0xBu;
    c.edi = c.edx;
    x86_rep_movs(c, kernel::g_base, 4);
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// CG_ReturnOne_2A87E0 (002A87E0): returns 1
void CG_ReturnOne_2A87E0(X86Context& c) {
    c.eax = 0x1u;
    return Ret(c);
}

// CG_ReturnOne_2A87F0 (002A87F0): returns 1
void CG_ReturnOne_2A87F0(X86Context& c) {
    c.eax = 0x1u;
    return Ret(c);
}

// SV_SendClientView (002A8800): a client's view (11 words at edx) copied into eax+0x30 and its game told (VM_Call 6)
// (in: EAX, EDX)
void SV_SendClientView(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax + 0x30u;
    c.eax = R32(c.eax + 0x164u);
    c.esi = c.edx;
    c.edx = R32(0x95F50Cu);
    Push(c, c.eax);
    c.ecx = 0xBu;
    Push(c, 0x6u);
    x86_rep_movs(c, kernel::g_base, 4);
    CallAt(c, 0x002A84E0, 0x002A8822);
    c.esp = c.esp + 0x8u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// Com_IsAsianLanguage (002A8B30): whether the language is an Asian one (0x93E750)
void Com_IsAsianLanguage(X86Context& c) {
    c.eax = R32(0x93E750u);
    return Ret(c);
}

// Com_ClearField0C (002A8CB0): the word at eax+0xC cleared (in: EAX)
void Com_ClearField0C(X86Context& c) {
    W32(c.eax + 0xCu, 0x0u);
    return Ret(c);
}

// Com_GetSlot10 (002A8CC0): the word at eax+0x10 + ecx*4 (in: EAX, ECX)
void Com_GetSlot10(X86Context& c) {
    c.eax = R32(c.eax + c.ecx * 4 + 0x10u);
    return Ret(c);
}

// Com_GetSlot04_2A8D00 (002A8D00): the word at eax+4 + ecx*4 (in: EAX, ECX)
void Com_GetSlot04_2A8D00(X86Context& c) {
    c.eax = R32(c.eax + c.ecx * 4 + 0x4u);
    return Ret(c);
}

// Com_GetSlot04_2A8D20 (002A8D20): the word at eax+4 + ecx*4 (in: EAX, ECX)
void Com_GetSlot04_2A8D20(X86Context& c) {
    c.eax = R32(c.eax + c.ecx * 4 + 0x4u);
    return Ret(c);
}

// Snd_SetFadeTarget (002A8DF0): the fade target at ecx+0x1A0 set from xmm0: 0 kept when 0x83EB34 is given and it is
// already 0, 0x83EBEC when 1 is given, else 0 (in: XMM0, ECX)
void Snd_SetFadeTarget(X86Context& c) {
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB34u)));
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {
        LoadSS(c, 1, R32(c.ecx + 0x1A0u));
        c.xmm[0] = X86Xmm{};
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002A8E27;
        W32(c.ecx + 0x1A0u, c.xmm[0].u[0]);
        return Ret(c);
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002A8E2F;
loc_002A8E27:
    LoadSS(c, 0, R32(0x83EBECu));
loc_002A8E2F:
    W32(c.ecx + 0x1A0u, c.xmm[0].u[0]);
    return Ret(c);
}

// Com_GetGlobal9355D4 (002A9B20): the word at 0x9355D4
void Com_GetGlobal9355D4(X86Context& c) {
    c.eax = R32(0x9355D4u);
    return Ret(c);
}

// Com_ClearShort46 (002A9F80): the short at eax+0x46 cleared (in: EAX)
void Com_ClearShort46(X86Context& c) {
    W16(c.eax + 0x46u, uint16_t(0x0u));
    return Ret(c);
}

// Com_ClearSlot08 (002AA070): the word at ecx+8 + eax*4 cleared (in: EAX, ECX)
void Com_ClearSlot08(X86Context& c) {
    W32(c.ecx + c.eax * 4 + 0x8u, 0x0u);
    return Ret(c);
}

// BadPlace_ClearAll (002AA0D0): every bad place cleared (32 of 0x28 bytes at 0x98A570) and their count (0x929C34)
void BadPlace_ClearAll(X86Context& c) {
    Push(c, c.edi);
    c.ecx = 0x140u;
    c.eax = 0u;
    c.edi = 0x98A570u;
    x86_rep_stos(c, kernel::g_base, 4);
    W32(0x929C34u, 0x0u);
    c.edi = Pop(c);
    return Ret(c);
}

// Com_Thunk_1FB470 (002AA130): a jump to 0x1FB470
void Com_Thunk_1FB470(X86Context& c) {
    return Jump(c, 0x001FB470);
}

// Com_ReturnZero_2AA140 (002AA140): returns 0
void Com_ReturnZero_2AA140(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// Net_StoreLoopbackPacket (002AA180): a packet (the argument, edx bytes) copied into the other side's loopback
// buffer (0x928590, 0x93C each), its count raised and its size kept (in: EAX, EDX)
void Net_StoreLoopbackPacket(X86Context& c) {
    c.eax = c.eax ^ 0x1u;
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x93Cu));
    c.eax = c.eax + 0x928590u;
    W32(c.eax + 0x938u, R32(c.eax + 0x938u) + 1u);
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0xCu);
    Push(c, c.edi);
    c.ecx = c.edx;
    c.ebx = c.ecx;
    c.ecx = c.ecx >> 2u;
    c.edi = c.eax;
    x86_rep_movs(c, kernel::g_base, 4);
    c.ecx = c.ebx;
    c.ecx = c.ecx & 0x3u;
    x86_rep_movs(c, kernel::g_base, 1);
    c.edi = Pop(c);
    c.esi = Pop(c);
    W32(c.eax + 0x930u, c.edx);
    c.ebx = Pop(c);
    return Ret(c);
}

// Netchan_Setup (002AA430): a channel (edx) cleared (0x20C words), its socket, address (five words) and port set,
// +0x20 0 and +0x24 1 (in: EDX)
void Netchan_Setup(X86Context& c) {
    c.eax = 0u;
    Push(c, c.edi);
    c.ecx = 0x20Cu;
    c.edi = c.edx;
    x86_rep_stos(c, kernel::g_base, 4);
    c.eax = R32(c.esp + 0x8u);
    W32(c.edx, c.eax);
    c.eax = R32(c.esp + 0xCu);
    c.ecx = c.edx + 0x8u;
    W32(c.ecx, c.eax);
    c.eax = R32(c.esp + 0x10u);
    W32(c.ecx + 0x4u, c.eax);
    c.eax = R32(c.esp + 0x14u);
    W32(c.ecx + 0x8u, c.eax);
    c.eax = R32(c.esp + 0x18u);
    W32(c.ecx + 0xCu, c.eax);
    c.eax = R32(c.esp + 0x1Cu);
    W32(c.ecx + 0x10u, c.eax);
    c.ecx = R32(c.esp + 0x20u);
    W32(c.edx + 0x1Cu, c.ecx);
    W32(c.edx + 0x20u, 0x0u);
    W32(c.edx + 0x24u, 0x1u);
    c.edi = Pop(c);
    return Ret(c);
}

// Msg_WriteData (002AA750): edx bytes from the argument appended to the message (eax) at its cursor (+0xC), which
// moves on (in: EAX, EDX)
void Msg_WriteData(X86Context& c) {
    Push(c, c.ebx);
    c.ebx = R32(c.eax + 0xCu);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0xCu);
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x4u);
    c.edi = c.edi + c.ebx;
    c.ecx = c.edx;
    c.ebx = c.ecx;
    c.ecx = c.ecx >> 2u;
    x86_rep_movs(c, kernel::g_base, 4);
    c.ecx = c.ebx;
    c.ecx = c.ecx & 0x3u;
    x86_rep_movs(c, kernel::g_base, 1);
    c.ecx = R32(c.eax + 0xCu);
    c.edi = Pop(c);
    c.ecx = c.ecx + c.edx;
    c.esi = Pop(c);
    W32(c.eax + 0xCu, c.ecx);
    c.ebx = Pop(c);
    return Ret(c);
}

// Msg_ClearField10 (002AA7F0): the word at eax+0x10 cleared (in: EAX)
void Msg_ClearField10(X86Context& c) {
    W32(c.eax + 0x10u, 0x0u);
    return Ret(c);
}

// Msg_Init (002AA810): a message (eax) cleared, given the buffer edi and the size ecx, and the buffer zeroed (in:
// EDX, EAX, ECX)
void Msg_Init(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.edx;
    c.edx = 0u;
    c.esi = c.eax;
    W32(c.esi, c.edx);
    W32(c.esi + 0x4u, c.edx);
    W32(c.esi + 0x8u, c.edx);
    W32(c.esi + 0xCu, c.edx);
    W32(c.esi + 0x10u, c.edx);
    W32(c.eax + 0x8u, c.ecx);
    c.edx = c.ecx;
    W32(c.eax + 0x4u, c.edi);
    c.ecx = c.ecx >> 2u;
    c.eax = 0u;
    x86_rep_stos(c, kernel::g_base, 4);
    c.ecx = c.edx;
    c.ecx = c.ecx & 0x3u;
    x86_rep_stos(c, kernel::g_base, 1);
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// CL_SetGlobal92BDF4 (002AB350): eax stored at 0x92BDF4 (in: EAX)
void CL_SetGlobal92BDF4(X86Context& c) {
    W32(0x92BDF4u, c.eax);
    return Ret(c);
}

// CL_GetGlobal92BDF4 (002AB360): the word at 0x92BDF4
void CL_GetGlobal92BDF4(X86Context& c) {
    c.eax = R32(0x92BDF4u);
    return Ret(c);
}

// Com_ClearFirstByte (002AB370): the byte at eax cleared (in: EAX)
void Com_ClearFirstByte(X86Context& c) {
    W8(c.eax, uint8_t(0x0u));
    return Ret(c);
}

// CL_CopyGameState28_2AB380 (002AB380): the 0x28 words at 0x92BEB8 copied to eax (in: EAX)
void CL_CopyGameState28_2AB380(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.ecx = 0x28u;
    c.esi = 0x92BEB8u;
    c.edi = c.eax;
    x86_rep_movs(c, kernel::g_base, 4);
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// CL_SetUIStarted (002AB3C0): the UI started flag (0x933EE4) set
void CL_SetUIStarted(X86Context& c) {
    W32(0x933EE4u, 0x1u);
    return Ret(c);
}

// CL_SetGlobal92BDF8 (002AB900): 0x92BDF8 set to 1
void CL_SetGlobal92BDF8(X86Context& c) {
    W32(0x92BDF8u, 0x1u);
    return Ret(c);
}

// CL_SetGlobal92BDFC (002AB910): 0x92BDFC set to 1
void CL_SetGlobal92BDFC(X86Context& c) {
    W32(0x92BDFCu, 0x1u);
    return Ret(c);
}

// UI_VMGetString (002AB920): the UI VM (0x93F7F8) asked (VM_Call 0x0C) with eax, ecx and the argument; without it
// ecx and eax get the strings 0x8344D0 and empty, and 0
void UI_VMGetString(X86Context& c) {
    c.edx = R32(0x93F7F8u);
    if (c.edx != 0) {
        Push(c, c.eax);
        c.eax = R32(c.esp + 0x8u);
        Push(c, c.ecx);
        Push(c, c.eax);
        Push(c, 0xCu);
        CallAt(c, 0x002A84E0, 0x002AB938);
        c.esp = c.esp + 0x10u;
        return Ret(c);
    }
    W32(c.ecx, 0x8344D0u);
    W32(c.eax, 0x82DFEBu);
    c.eax = 0u;
    return Ret(c);
}

// Key_SetOverstrikeMode (002ABAA0): the key overstrike mode (0x92858C) set from eax (in: EAX)
void Key_SetOverstrikeMode(X86Context& c) {
    W32(0x92858Cu, c.eax);
    return Ret(c);
}

// Key_GetOverstrikeMode (002ABAB0): the key overstrike mode (0x92858C)
void Key_GetOverstrikeMode(X86Context& c) {
    c.eax = R32(0x92858Cu);
    return Ret(c);
}

// CL_ReturnZero_2ABAC0 (002ABAC0): returns 0
void CL_ReturnZero_2ABAC0(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// IN_ClearKeyButtons (002ABAF0): the key buttons (0xB4 words at 0x933EE8) cleared
void IN_ClearKeyButtons(X86Context& c) {
    Push(c, c.edi);
    c.ecx = 0xB4u;
    c.eax = 0u;
    c.edi = 0x933EE8u;
    x86_rep_stos(c, kernel::g_base, 4);
    c.edi = Pop(c);
    return Ret(c);
}

// UI_VMCall13 (002AC120): the UI VM (0x93F7F8) called (VM_Call 0x13) with eax
void UI_VMCall13(X86Context& c) {
    c.edx = R32(0x93F7F8u);
    Push(c, c.eax);
    Push(c, 0x13u);
    CallAt(c, 0x002A84E0, 0x002AC12E);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// UI_VMCall10 (002AC140): the UI VM (0x93F7F8) called (VM_Call 0x10)
void UI_VMCall10(X86Context& c) {
    c.edx = R32(0x93F7F8u);
    Push(c, 0x10u);
    CallAt(c, 0x002A84E0, 0x002AC14D);
    c.ecx = Pop(c);
    return Ret(c);
}

// UI_VMCall0F (002AC150): the UI VM (0x93F7F8) called (VM_Call 0x0F)
void UI_VMCall0F(X86Context& c) {
    c.edx = R32(0x93F7F8u);
    Push(c, 0xFu);
    CallAt(c, 0x002A84E0, 0x002AC15D);
    c.ecx = Pop(c);
    return Ret(c);
}

// UI_VMCall0E (002AC160): the UI VM (0x93F7F8) called (VM_Call 0x0E)
void UI_VMCall0E(X86Context& c) {
    c.edx = R32(0x93F7F8u);
    Push(c, 0xEu);
    CallAt(c, 0x002A84E0, 0x002AC16D);
    c.ecx = Pop(c);
    return Ret(c);
}

// UI_VMCall0D (002AC170): the UI VM (0x93F7F8) called (VM_Call 0x0D)
void UI_VMCall0D(X86Context& c) {
    c.edx = R32(0x93F7F8u);
    Push(c, 0xDu);
    CallAt(c, 0x002A84E0, 0x002AC17D);
    c.ecx = Pop(c);
    return Ret(c);
}

// UI_VMCall02IfLoaded (002AC1E0): when the UI VM (0x93F7F8) is loaded it is called (VM_Call 2); else 0
void UI_VMCall02IfLoaded(X86Context& c) {
    c.edx = R32(0x93F7F8u);
    if (c.edx == 0) {
        c.eax = 0u;
        return Ret(c);
    }
    Push(c, 0x2u);
    CallAt(c, 0x002A84E0, 0x002AC1F4);
    c.esp = c.esp + 0x4u;
    return Ret(c);
}

// CL_SetGlobal961770 (002AC490): eax stored at 0x961770 (in: EAX)
void CL_SetGlobal961770(X86Context& c) {
    W32(0x961770u, c.eax);
    return Ret(c);
}

// CG_VMCall14 (002AC5B0): the client game VM (0x95F50C) called (VM_Call 0x14) with ecx and eax
void CG_VMCall14(X86Context& c) {
    c.edx = R32(0x95F50Cu);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, 0x14u);
    CallAt(c, 0x002A84E0, 0x002AC5BF);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// CL_GetGlobal9622AC (002AC620): the word at 0x9622AC
void CL_GetGlobal9622AC(X86Context& c) {
    c.eax = R32(0x9622ACu);
    return Ret(c);
}

// CL_CopyGameState28_2AC680 (002AC680): the 0x28 words at 0x92BEB8 copied to eax (in: EAX)
void CL_CopyGameState28_2AC680(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.ecx = 0x28u;
    c.esi = 0x92BEB8u;
    c.edi = c.eax;
    x86_rep_movs(c, kernel::g_base, 4);
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// CL_ReturnOne_2AC7D0 (002AC7D0): returns 1
void CL_ReturnOne_2AC7D0(X86Context& c) {
    c.eax = 0x1u;
    return Ret(c);
}

// CG_GetWeaponSlotName (002ACB30): the name of weapon slot eax (0x8D23A8) (in: EAX)
void CG_GetWeaponSlotName(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x8D23A8u);
    return Ret(c);
}

// CL_GetTable928368 (002ACB70): the word at 0x928368 + eax*4 (in: EAX)
void CL_GetTable928368(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x928368u);
    return Ret(c);
}

// CL_GetTable935128 (002ACB80): the word at 0x935128 + eax*4 (in: EAX)
void CL_GetTable935128(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x935128u);
    return Ret(c);
}

// BG_GetSharedAmmoCap (002ACB90): the shared ammo cap of group eax (0x934A68) (in: EAX)
void BG_GetSharedAmmoCap(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x934A68u);
    return Ret(c);
}

// CL_GetTable935338 (002ACBA0): the word at 0x935338 + eax*4 (in: EAX)
void CL_GetTable935338(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x935338u);
    return Ret(c);
}

// CL_GetGlobal929B14 (002ACBB0): the word at 0x929B14
void CL_GetGlobal929B14(X86Context& c) {
    c.eax = R32(0x929B14u);
    return Ret(c);
}

// BG_GetMaxAmmo (002ACBC0): the most ammo of weapon eax (0x929818) (in: EAX)
void BG_GetMaxAmmo(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x929818u);
    return Ret(c);
}

// CL_GetGlobal92F5EC (002ACBD0): the word at 0x92F5EC
void CL_GetGlobal92F5EC(X86Context& c) {
    c.eax = R32(0x92F5ECu);
    return Ret(c);
}

// CL_GetGlobal95F4D4 (002ACBE0): the word at 0x95F4D4
void CL_GetGlobal95F4D4(X86Context& c) {
    c.eax = R32(0x95F4D4u);
    return Ret(c);
}

// CL_GetFirstWord_2ACBF0 (002ACBF0): the word at eax (in: EAX)
void CL_GetFirstWord_2ACBF0(X86Context& c) {
    c.eax = R32(c.eax);
    return Ret(c);
}

// CL_GetTable8D237C (002AD420): the word at 0x8D237C + eax*4 (in: EAX)
void CL_GetTable8D237C(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x8D237Cu);
    return Ret(c);
}

// S_ClearVoiceAttenuationThunk (002ADC10): a jump to S_ClearVoiceAttenuation
void S_ClearVoiceAttenuationThunk(X86Context& c) {
    return Jump(c, 0x000C53B0);
}

// Snd_SetVoiceVolumeScaleThunk (002ADC20): Snd_SetVoiceVolumeScale of the argument (ret 4)
void Snd_SetVoiceVolumeScaleThunk(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.eax);
    CallAt(c, 0x000C5390, 0x002ADC2A);
    c.ecx = Pop(c);
    return Ret(c, 0x4);
}

// Snd_IsReady (002ADC30): whether the sound system is up (0xC5B10) and its state (0xC5B40) is at least 2
void Snd_IsReady(X86Context& c) {
    CallAt(c, 0x000C5B10, 0x002ADC35);
    if (c.eax == 0) {
        SetLow8(c.eax, 0u);
        return Ret(c);
    }
    CallAt(c, 0x000C5B40, 0x002ADC41);
    SetLow8(c.eax, (int32_t(c.eax) >= int32_t(0x2u)) ? 1u : 0u);
    return Ret(c);
}

// Snd_SetMasterVolumeClamped (002ADC70): the master volume (xmm0) clamped to 0..1 at eax+0x6018 and set
// (S_SetMasterVolume) as 1 - (1 - v)^2 (in: XMM0, EAX)
void Snd_SetMasterVolumeClamped(X86Context& c) {
    float fa = 0, fb = 0;
    c.xmm[1] = X86Xmm{};
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.eax + 0x6018u, c.xmm[0].u[0]);
    if (fa >= fb) {
        W32(c.eax + 0x6018u, c.xmm[1].u[0]);
    }
    LoadSS(c, 0, R32(c.eax + 0x6018u));
    LoadSS(c, 1, R32(0x83EB20u));
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) {
        W32(c.eax + 0x6018u, c.xmm[1].u[0]);
    }
    c.xmm[0] = c.xmm[1];
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x6018u);
    c.xmm[2] = c.xmm[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
    Push(c, c.ecx);
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];
    W32(c.esp, c.xmm[1].u[0]);
    CallAt(c, 0x000C6490, 0x002ADCC6);
    c.ecx = Pop(c);
    return Ret(c);
}

// SndVoice_GetPosition (002ADCD0): a voice's (the handle at eax) position as an unsigned number on the x87 stack
// (0xC43C0), or 0 without a voice (in: EAX)
void SndVoice_GetPosition(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);
    c.eax = R32(c.eax);
    if (c.eax == 0xFFFFFFFFu) {
        x87_push(c, double(F(0x83EAFCu)));
        c.ecx = Pop(c);
        return Ret(c);
    }
    Push(c, c.eax);
    CallAt(c, 0x000C43C0, 0x002ADCE6);
    c.esp = c.esp + 0x4u;
    ua = c.eax;
    W32(c.esp, c.eax);
    { uint32_t ea = (uint32_t)(c.esp); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }
    if (int32_t(ua) < 0) {
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }
    }
    c.ecx = Pop(c);
    return Ret(c);
}

// SndVoice_GetPaused (002ADD00): the byte at eax+8 (in: EAX)
void SndVoice_GetPaused(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x8u)));
    return Ret(c);
}

// SndVoice_IsPlaying (002ADD10): whether a voice (the handle at eax) is in state 2, 3, 4 or 5 (SndVoice_GetState)
// (in: EAX)
void SndVoice_IsPlaying(X86Context& c) {
    c.eax = R32(c.eax);
    if (c.eax == 0xFFFFFFFFu) {
        SetLow8(c.eax, 0u);
        return Ret(c);
    }
    Push(c, c.eax);
    CallAt(c, 0x000C4400, 0x002ADD20);
    c.esp = c.esp + 0x4u;
    if (c.eax == 0x4u) goto loc_002ADD3A;
    if (c.eax == 0x2u) goto loc_002ADD3A;
    if (c.eax == 0x3u) goto loc_002ADD3A;
    if (c.eax == 0x5u) goto loc_002ADD3A;
    c.eax = 0u;
    return Ret(c);
loc_002ADD3A:
    c.eax = 0x1u;
    return Ret(c);
}

// SndVoice_StopHandle (002ADD80): a voice (the handle at eax) stopped (0xC52F0) when set (in: EAX)
void SndVoice_StopHandle(X86Context& c) {
    c.eax = R32(c.eax);
    if (c.eax != 0xFFFFFFFFu) {
        Push(c, c.eax);
        CallAt(c, 0x000C52F0, 0x002ADD8D);
        c.ecx = Pop(c);
    }
    return Ret(c);
}

// SndVoice_ResumeHandle (002ADD90): a voice (the handle at esi) resumed (SndVoice_Resume) when set, its paused flag
// (+8) cleared (in: ESI)
void SndVoice_ResumeHandle(X86Context& c) {
    c.eax = R32(c.esi);
    if (c.eax != 0xFFFFFFFFu) {
        Push(c, c.eax);
        CallAt(c, 0x000C4220, 0x002ADD9D);
        c.esp = c.esp + 0x4u;
        W8(c.esi + 0x8u, uint8_t(0x0u));
    }
    return Ret(c);
}

// SndVoice_PauseHandle (002ADDB0): a voice (the handle at esi) paused (SndVoice_Pause) when set, its paused flag
// (+8) set (in: ESI)
void SndVoice_PauseHandle(X86Context& c) {
    c.eax = R32(c.esi);
    if (c.eax != 0xFFFFFFFFu) {
        Push(c, c.eax);
        CallAt(c, 0x000C41B0, 0x002ADDBD);
        c.esp = c.esp + 0x4u;
        W8(c.esi + 0x8u, uint8_t(0x1u));
    }
    return Ret(c);
}

// SndVoice_PlayHandle (002ADDD0): a voice (the handle at eax) played (SndVoice_Play) when set (in: EAX)
void SndVoice_PlayHandle(X86Context& c) {
    c.eax = R32(c.eax);
    if (c.eax != 0xFFFFFFFFu) {
        Push(c, c.eax);
        CallAt(c, 0x000C3FF0, 0x002ADDDD);
        c.ecx = Pop(c);
    }
    return Ret(c);
}

// SndVoice_SetDistances (002ADDE0): a voice's (the handle at esi) parameters 0x19, 0x1A and 0x1C (4.0) set
// (SndVoice_SetParam) and the two distances kept at +0x14/+0x18 (ret 8) (in: ESI)
void SndVoice_SetDistances(X86Context& c) {
    c.eax = R32(c.esi);
    if (c.eax != 0xFFFFFFFFu) {
        c.ecx = R32(c.esp + 0x4u);
        Push(c, c.ecx);
        Push(c, 0x19u);
        Push(c, c.eax);
        CallAt(c, 0x000C44F0, 0x002ADDF4);
        c.edx = R32(c.esp + 0x14u);
        c.eax = R32(c.esi);
        Push(c, c.edx);
        Push(c, 0x1Au);
        Push(c, c.eax);
        CallAt(c, 0x000C44F0, 0x002ADE03);
        c.ecx = R32(c.esi);
        Push(c, 0x40800000u);
        Push(c, 0x1Cu);
        Push(c, c.ecx);
        CallAt(c, 0x000C44F0, 0x002ADE12);
        LoadSS(c, 0, R32(c.esp + 0x28u));
        W32(c.esi + 0x14u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x2Cu));
        c.esp = c.esp + 0x24u;
        W32(c.esi + 0x18u, c.xmm[0].u[0]);
    }
    return Ret(c, 0x8);
}

// SndVoice_SetVolume (002ADE30): a voice's (the handle at esi) parameter 1 set (SndVoice_SetParam) and kept at +0xC
// (ret 4) (in: ESI)
void SndVoice_SetVolume(X86Context& c) {
    c.eax = R32(c.esi);
    if (c.eax != 0xFFFFFFFFu) {
        c.ecx = R32(c.esp + 0x4u);
        Push(c, c.ecx);
        Push(c, 0x1u);
        Push(c, c.eax);
        CallAt(c, 0x000C44F0, 0x002ADE44);
        LoadSS(c, 0, R32(c.esp + 0x10u));
        c.esp = c.esp + 0xCu;
        W32(c.esi + 0xCu, c.xmm[0].u[0]);
    }
    return Ret(c, 0x4);
}

// SndVoice_GetLength (002ADE60): a voice's (the handle at eax) length (0xC4320), or 0 (in: EAX)
void SndVoice_GetLength(X86Context& c) {
    c.eax = R32(c.eax);
    if (c.eax == 0xFFFFFFFFu) {
        c.eax = 0u;
        return Ret(c);
    }
    Push(c, c.eax);
    CallAt(c, 0x000C4320, 0x002ADE70);
    c.esp = c.esp + 0x4u;
    return Ret(c);
}

// SndVoice_GetParamFloat (002ADE80): a voice's (the handle at eax) parameter 0 (0xC45D0 with -1.0), or 0x83EC5C on
// the x87 stack without a voice (in: EAX)
void SndVoice_GetParamFloat(X86Context& c) {
    c.eax = R32(c.eax);
    if (c.eax == 0xFFFFFFFFu) {
        x87_push(c, double(F(0x83EC5Cu)));
        return Ret(c);
    }
    Push(c, 0xBF800000u);
    Push(c, 0x0u);
    Push(c, c.eax);
    CallAt(c, 0x000C45D0, 0x002ADE9B);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// SndVoice_GetSoundHandle (002ADEE0): a voice's (the handle at eax) sound (SndVoice_GetSound, or 0xC5440 when cl is
// 0) when set (in: EAX, ECX)
void SndVoice_GetSoundHandle(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.eax);
    if (c.eax != 0xFFFFFFFFu) {
        ua = (c.ecx & 0xFF);
        Push(c, c.eax);
        if (ua != 0) {
            CallAt(c, 0x000C5400, 0x002ADEF1);
            c.esp = c.esp + 0x4u;
            return Ret(c);
        }
        CallAt(c, 0x000C5440, 0x002ADEFA);
        c.ecx = Pop(c);
    }
    return Ret(c);
}

// Snd_ReturnZeroFloat (002ADF00): returns 0.0 in xmm0
void Snd_ReturnZeroFloat(X86Context& c) {
    c.xmm[0] = X86Xmm{};
    return Ret(c);
}

// Snd_GetCountFloat (002ADF10): 0xC5A30 of eax as a float in xmm0
void Snd_GetCountFloat(X86Context& c) {
    Push(c, c.eax);
    CallAt(c, 0x000C5A30, 0x002ADF16);
    c.esp = c.esp + 0x4u;
    c.xmm[0].f[0] = float(int32_t(c.eax));
    return Ret(c);
}

// S_FindSoundByHashThunk (002ADF20): S_FindSoundByHash of eax
void S_FindSoundByHashThunk(X86Context& c) {
    Push(c, c.eax);
    CallAt(c, 0x000C5810, 0x002ADF26);
    c.esp = c.esp + 0x4u;
    return Ret(c);
}

// Snd_FindAliasByName (002AE160): the name (edx) hashed (Com_HashKeyNoCase) and looked up (0x2AE080) with the
// argument (ret 4)
void Snd_FindAliasByName(X86Context& c) {
    CallAt(c, 0x00292FE0, 0x002AE165);
    c.edx = R32(c.esp + 0x4u);
    Push(c, c.eax);
    CallAt(c, 0x002AE080, 0x002AE16F);
    return Ret(c, 0x4);
}

// Vec3_NormalizeX87 (002AE1E0): the vector at eax divided by its length (x87 sqrt, 1.0 over it in SSE) (in: EAX)
void Vec3_NormalizeX87(X86Context& c) {
    Push(c, c.ecx);
    x87_push(c, double(F(c.eax + 0x8u)));
    LoadSS(c, 0, R32(0x83EB20u));
    x87_push(c, double(F(c.eax + 0x4u)));
    LoadSS(c, 1, R32(c.eax));
    x87_push(c, double(F(c.eax)));
    { double v = ST(c, 0); x87_push(c, v); }
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double v = ST(c, 2); x87_push(c, v); }
    { double s = ST(c, 3); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    { double v = ST(c, 3); x87_push(c, v); }
    { double s = ST(c, 4); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }
    { ST(c, 3) = ST(c, 0); x87_pop(c); }
    { ST(c, 0) = ST(c, 0); x87_pop(c); }
    { ST(c, 0) = ST(c, 0); x87_pop(c); }
    FstpF(c, c.esp);
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp);
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(c.eax, c.xmm[1].u[0]);
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x8u);
    W32(c.eax + 0x4u, c.xmm[1].u[0]);
    W32(c.eax + 0x8u, c.xmm[0].u[0]);
    c.ecx = Pop(c);
    return Ret(c);
}

// Vec2_NormalizeX87 (002AE240): the 2D vector at eax divided by its length (x87 sqrt, 1.0 over it in SSE) (in: EAX)
void Vec2_NormalizeX87(X86Context& c) {
    Push(c, c.ecx);
    x87_push(c, double(F(c.eax + 0x4u)));
    LoadSS(c, 0, R32(0x83EB20u));
    x87_push(c, double(F(c.eax)));
    LoadSS(c, 1, R32(c.eax));
    { double v = ST(c, 0); x87_push(c, v); }
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double v = ST(c, 2); x87_push(c, v); }
    { double s = ST(c, 3); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }
    { ST(c, 2) = ST(c, 0); x87_pop(c); }
    { ST(c, 0) = ST(c, 0); x87_pop(c); }
    FstpF(c, c.esp);
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp);
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x4u);
    W32(c.eax, c.xmm[1].u[0]);
    W32(c.eax + 0x4u, c.xmm[0].u[0]);
    c.ecx = Pop(c);
    return Ret(c);
}

// Noise_Perlin1D (002AE280): 1D gradient noise of the argument (the tables at 0x93E758 and 0x93EFF0, set up first
// when 0x95F560 is 0)
void Noise_Perlin1D(X86Context& c) {
    c.eax = R32(0x95F560u);
    if (c.eax == 0) {
        CallAt(c, 0x002A7DA0, 0x002AE28E);
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83ED4Cu);
    LoadSS(c, 4, R32(0x83EC9Cu));
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFu;
    c.xmm[1].f[0] = float(int32_t(c.ecx));
    c.ecx = R32(c.eax * 4 + 0x93E758u);
    LoadSS(c, 2, R32(c.ecx * 4 + 0x93EFF0u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    c.xmm[1] = c.xmm[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);
    c.eax = c.eax + 1u;
    c.eax = c.eax & 0xFFu;
    c.edx = R32(c.eax * 4 + 0x93E758u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.edx * 4 + 0x93EFF0u);
    c.xmm[3] = c.xmm[1];
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(0x83EBA8u);
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    return Ret(c, 0x8);
}

// Vec4_LengthX87 (002AE320): the length of the 4D vector at eax on the x87 stack (in: EAX)
void Vec4_LengthX87(X86Context& c) {
    x87_push(c, double(F(c.eax + 0xCu)));
    x87_push(c, double(F(c.eax + 0x8u)));
    x87_push(c, double(F(c.eax + 0x4u)));
    x87_push(c, double(F(c.eax)));
    { double v = ST(c, 0); x87_push(c, v); }
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double v = ST(c, 2); x87_push(c, v); }
    { double s = ST(c, 3); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    { double v = ST(c, 3); x87_push(c, v); }
    { double s = ST(c, 4); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    { double v = ST(c, 4); x87_push(c, v); }
    { double s = ST(c, 5); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }
    { ST(c, 4) = ST(c, 0); x87_pop(c); }
    { ST(c, 0) = ST(c, 0); x87_pop(c); }
    { ST(c, 0) = ST(c, 0); x87_pop(c); }
    { ST(c, 0) = ST(c, 0); x87_pop(c); }
    return Ret(c);
}

// Vec4_NormalizeX87 (002AE5A0): the 4D vector at eax divided by its length (x87 sqrt, 1.0 over it in SSE) (in: EAX)
void Vec4_NormalizeX87(X86Context& c) {
    Push(c, c.ecx);
    x87_push(c, double(F(c.eax + 0xCu)));
    LoadSS(c, 0, R32(0x83EB20u));
    x87_push(c, double(F(c.eax + 0x8u)));
    x87_push(c, double(F(c.eax + 0x4u)));
    x87_push(c, double(F(c.eax)));
    { double v = ST(c, 0); x87_push(c, v); }
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double v = ST(c, 2); x87_push(c, v); }
    { double s = ST(c, 3); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    { double v = ST(c, 3); x87_push(c, v); }
    { double s = ST(c, 4); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    { double v = ST(c, 4); x87_push(c, v); }
    { double s = ST(c, 5); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }
    { ST(c, 4) = ST(c, 0); x87_pop(c); }
    { ST(c, 0) = ST(c, 0); x87_pop(c); }
    { ST(c, 0) = ST(c, 0); x87_pop(c); }
    { ST(c, 0) = ST(c, 0); x87_pop(c); }
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<float>(ea) = (float)ST(c, 0); }
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp);
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    W32(c.eax, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.eax + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(c.eax + 0x4u, c.xmm[1].u[0]);
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0xCu);
    W32(c.eax + 0x8u, c.xmm[1].u[0]);
    W32(c.eax + 0xCu, c.xmm[0].u[0]);
    c.ecx = Pop(c);
    return Ret(c);
}

// Res_Destruct_2AE8B0 (002AE8B0): the vtable set to 0x832614, then on to ResourceManager_Destruct (in: ECX)
void Res_Destruct_2AE8B0(X86Context& c) {
    W32(c.ecx, 0x832614u);
    return Jump(c, 0x0028D7D0);
}

// Scr_ReadStringTable (002AEA60): with a 0x4004-byte frame (_chkstk), when bx is set a table read (0x28FB0 of
// 0x264); returns 0
void Scr_ReadStringTable(X86Context& c) {
    c.eax = 0x4004u;
    CallAt(c, 0x001F0FB0, 0x002AEA6A);
    Push(c, c.ebx);
    c.ebx = c.ecx;
    if ((c.ebx & 0xFFFF) != 0) {
        Push(c, c.esi);
        Push(c, 0x264u);
        c.esi = c.esp + 0xCu;
        W32(c.esp + 0xCu, 0x0u);
        CallAt(c, 0x00028FB0, 0x002AEA89);
        c.esp = c.esp + 0x4u;
        c.esi = Pop(c);
    }
    c.eax = 0u;
    c.ebx = Pop(c);
    c.esp = c.esp + 0x4004u;
    return Ret(c);
}

// Com_GetField224 (002AEAA0): the word at eax+0x224 (in: EAX)
void Com_GetField224(X86Context& c) {
    c.eax = R32(c.eax + 0x224u);
    return Ret(c);
}

// Res_Destruct_2AEB20 (002AEB20): the vtable set to 0x83261C, then on to ResourceManager_Destruct (in: ECX)
void Res_Destruct_2AEB20(X86Context& c) {
    W32(c.ecx, 0x83261Cu);
    return Jump(c, 0x0028D7D0);
}

// Res_Construct_2AEB30 (002AEB30): a resource (edx) registered in the list at 0x9719F8 when it has room (20), its
// vtable set to 0x83261C and its 0x63 words cleared; returned (in: EDX)
void Res_Construct_2AEB30(X86Context& c) {
    W32(c.edx, 0x838220u);
    c.eax = R32(0x9719F8u);
    if (int32_t(c.eax) < int32_t(0x14u)) {
        W32(c.eax * 4 + 0x9719FCu, c.edx);
        W32(0x9719F8u, R32(0x9719F8u) + 1u);
    }
    Push(c, c.edi);
    c.eax = 0u;
    c.edi = c.edx + 0x4u;
    c.ecx = 0x63u;
    W32(c.edx, 0x83261Cu);
    x86_rep_stos(c, kernel::g_base, 4);
    c.eax = c.edx;
    c.edi = Pop(c);
    return Ret(c);
}

// Com_GetFirstWord_2AEF90 (002AEF90): the word at eax (in: EAX)
void Com_GetFirstWord_2AEF90(X86Context& c) {
    c.eax = R32(c.eax);
    return Ret(c);
}

// Com_DupBlock_2AF6A0 (002AF6A0): eax bytes of the argument copied into a new block (Z_MallocDebug, line 0x26A);
// returned (in: EAX)
void Com_DupBlock_2AF6A0(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, 0x26Au);
    Push(c, 0x832E14u);
    c.esi = c.eax;
    Push(c, 0x83534Cu);
    Push(c, c.esi);
    CallAt(c, 0x00042C20, 0x002AF6B9);
    c.ecx = c.esi;
    c.esi = R32(c.esp + 0x1Cu);
    c.edx = c.ecx;
    c.ecx = c.ecx >> 2u;
    c.edi = c.eax;
    x86_rep_movs(c, kernel::g_base, 4);
    c.ecx = c.edx;
    c.esp = c.esp + 0x10u;
    c.ecx = c.ecx & 0x3u;
    x86_rep_movs(c, kernel::g_base, 1);
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// Com_ReplaceBuffer (002AF710): when the buffer at 0x965CE0 is set, ebx bytes of it copied to the argument, freed,
// and the argument and ebx kept in its place (in: EBX)
void Com_ReplaceBuffer(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x8u);
    Push(c, c.esi);
    c.esi = R32(0x965CE0u);
    if (c.esi != 0) {
        Push(c, c.edi);
        c.ecx = c.ebx;
        c.eax = c.ecx;
        c.ecx = c.ecx >> 2u;
        c.edi = c.ebp;
        x86_rep_movs(c, kernel::g_base, 4);
        c.ecx = c.eax;
        c.ecx = c.ecx & 0x3u;
        x86_rep_movs(c, kernel::g_base, 1);
        c.ecx = R32(0x965CE0u);
        Push(c, c.ecx);
        CallAt(c, 0x000428D0, 0x002AF73F);
        c.esp = c.esp + 0x4u;
        c.edi = Pop(c);
    }
    c.esi = Pop(c);
    W32(0x965CE0u, c.ebp);
    W32(0x965CE4u, c.ebx);
    c.ebp = Pop(c);
    return Ret(c);
}

// FS_FreeCounted (002AF7F0): eax freed (Z_Free) when set, the count at 0x940A0C lowered (in: EAX)
void FS_FreeCounted(X86Context& c) {
    if (c.eax != 0) {
        c.edx = R32(0x940A0Cu);
        c.edx = c.edx - 1u;
        Push(c, c.eax);
        W32(0x940A0Cu, c.edx);
        CallAt(c, 0x000428D0, 0x002AF807);
        c.ecx = Pop(c);
    }
    return Ret(c);
}

// CM_ResDestruct (002AFB70): the brush array (+0x190) freed (CM_BrushArray_Free) and the resource (edi) destructed
// (vtable 0x832734, ResourceManager_Destruct) (in: EDI)
void CM_ResDestruct(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.edi + 0x190u;
    W32(c.edi, 0x832734u);
    CallAt(c, 0x0001FDA0, 0x002AFB82);
    c.ecx = c.edi;
    c.esi = Pop(c);
    return Jump(c, 0x0028D7D0);
}

// Res_Destruct_2AFC80 (002AFC80): the vtable set to 0x832634, then on to ResourceManager_Destruct (in: ECX)
void Res_Destruct_2AFC80(X86Context& c) {
    W32(c.ecx, 0x832634u);
    return Jump(c, 0x0028D7D0);
}

// Math_OneMinusSqrtOneMinus (002AFD60): 1 - sqrt(1 - x) of the argument on the x87 stack
void Math_OneMinusSqrtOneMinus(X86Context& c) {
    x87_push(c, double(F(0x83EB20u)));
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }
    return Ret(c);
}

// Path_ResetFlags (002B1140): the path state's +0x194 and 0x63 words at +8 cleared, the flags at 0x986015/0x986016
// cleared and 0x986014 set (in: EAX)
void Path_ResetFlags(X86Context& c) {
    c.ecx = 0u;
    W32(c.eax + 0x194u, c.ecx);
    Push(c, c.edi);
    W8(0x986015u, uint8_t((c.ecx & 0xFF)));
    W8(0x986016u, uint8_t((c.ecx & 0xFF)));
    c.edi = c.eax + 0x8u;
    c.ecx = 0x63u;
    c.eax = 0u;
    W8(0x986014u, uint8_t(0x1u));
    x86_rep_stos(c, kernel::g_base, 4);
    c.edi = Pop(c);
    return Ret(c);
}

// Com_FreeTable929C34 (002B12E0): 0x1FB470 called and the buffer at 0x929C34 freed and cleared
void Com_FreeTable929C34(X86Context& c) {
    CallAt(c, 0x001FB470, 0x002B12E5);
    c.eax = R32(0x929C34u);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002B12F4);
        c.esp = c.esp + 0x4u;
        W32(0x929C34u, 0x0u);
    }
    return Ret(c);
}

// Net_StoreLoopbackPacket2 (002B1330): a packet (the argument, edx bytes) copied into the other side's loopback
// buffer (0x928590, 0x93C each), its count raised and its size kept (in: EAX, EDX)
void Net_StoreLoopbackPacket2(X86Context& c) {
    c.eax = c.eax ^ 0x1u;
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x93Cu));
    c.eax = c.eax + 0x928590u;
    W32(c.eax + 0x938u, R32(c.eax + 0x938u) + 1u);
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0xCu);
    Push(c, c.edi);
    c.ecx = c.edx;
    c.ebx = c.ecx;
    c.ecx = c.ecx >> 2u;
    c.edi = c.eax;
    x86_rep_movs(c, kernel::g_base, 4);
    c.ecx = c.ebx;
    c.ecx = c.ecx & 0x3u;
    x86_rep_movs(c, kernel::g_base, 1);
    c.edi = Pop(c);
    c.esi = Pop(c);
    W32(c.eax + 0x930u, c.edx);
    c.ebx = Pop(c);
    return Ret(c);
}

// FreeWinding (002B2700): a winding freed (Z_Free) and marked 0xDEADDEAD, with the warning "freed a freed winding"
// when it already was; the active count (0x927B28) lowered (in: EAX)
void FreeWinding(X86Context& c) {
    if (R32(c.eax) == 0xDEADDEADu) {
        Push(c, 0x833ED0u);
        Push(c, 0x0u);
        CallAt(c, 0x002938F0, 0x002B2714);
        c.esp = c.esp + 0x8u;
    }
    c.edx = R32(0x927B28u);
    c.edx = c.edx - 1u;
    Push(c, c.eax);
    W32(c.eax, 0xDEADDEADu);
    W32(0x927B28u, c.edx);
    CallAt(c, 0x000428D0, 0x002B2730);
    c.ecx = Pop(c);
    return Ret(c);
}

// Com_AllocCounted (002B2740): a block of eax*12+4 bytes allocated (0x42C10) and zeroed, the count at 0x927B28
// raised and its peak at 0x929B00 kept (in: EAX)
void Com_AllocCounted(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x927B28u);
    c.edx = R32(0x929B00u);
    c.ecx = c.ecx + 1u;
    ua = c.ecx; ub = c.edx;
    W32(0x927B28u, c.ecx);
    if (int32_t(ua) > int32_t(ub)) {
        W32(0x929B00u, c.ecx);
    }
    Push(c, c.esi);
    c.esi = c.eax + c.eax * 2;
    Push(c, c.edi);
    c.esi = c.esi * 4 + 0x4u;
    Push(c, c.esi);
    CallAt(c, 0x00042C10, 0x002B276F);
    Push(c, c.esi);
    c.edi = c.eax;
    Push(c, 0x0u);
    Push(c, c.edi);
    CallAt(c, 0x002971A0, 0x002B277A);
    c.esp = c.esp + 0x10u;
    c.eax = c.edi;
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// CM_FreeHunk (002B2820): the map loading hunk (0x93E6B0) freed (Z_Free)
void CM_FreeHunk(X86Context& c) {
    c.eax = R32(0x93E6B0u);
    Push(c, c.eax);
    CallAt(c, 0x000428D0, 0x002B282B);
    c.ecx = Pop(c);
    return Ret(c);
}

// Netchan_ProcessThunk (002B2E40): a jump to Netchan_Process
void Netchan_ProcessThunk(X86Context& c) {
    return Jump(c, 0x002B13B0);
}

// Netchan_SendByte3 (002B2E50): the byte 3 appended to the message (eax) and the message sent (Netchan_Transmit) on
// the argument's channel (in: EAX)
void Netchan_SendByte3(X86Context& c) {
    c.ecx = R32(c.eax + 0x4u);
    c.edx = R32(c.eax + 0xCu);
    W8(c.ecx + c.edx * 1, uint8_t(0x3u));
    c.ecx = R32(c.eax + 0xCu);
    c.ecx = c.ecx + 1u;
    W32(c.eax + 0xCu, c.ecx);
    c.eax = R32(c.eax + 0x4u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x8u);
    Push(c, c.ecx);
    CallAt(c, 0x002B1480, 0x002B2E6F);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// Com_DupBlock_2B4960 (002B4960): eax bytes of the argument copied into a new block (Z_MallocDebug, line 0x88);
// returned (in: EAX)
void Com_DupBlock_2B4960(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, 0x88u);
    Push(c, 0x835354u);
    c.esi = c.eax;
    Push(c, 0x83534Cu);
    Push(c, c.esi);
    CallAt(c, 0x00042C20, 0x002B4979);
    c.ecx = c.esi;
    c.esi = R32(c.esp + 0x1Cu);
    c.edi = c.eax;
    c.eax = c.ecx;
    c.ecx = c.ecx >> 2u;
    x86_rep_movs(c, kernel::g_base, 4);
    c.ecx = c.eax;
    c.esp = c.esp + 0x10u;
    c.ecx = c.ecx & 0x3u;
    x86_rep_movs(c, kernel::g_base, 1);
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// G_AddNotifyByName (002B6F60): a name (edx) hashed (Com_HashKeyNoCase) and a notify callback added for it
// (G_EntityAddNotifyCallback) with the arguments (ret 8)
void G_AddNotifyByName(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.ecx);
    c.esi = c.esp;
    CallAt(c, 0x00292FE0, 0x002B6F69);
    W32(c.esi, c.eax);
    c.eax = R32(c.esp + 0x10u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x10u);
    CallAt(c, 0x002B6EA0, 0x002B6F79);
    c.esi = Pop(c);
    return Ret(c, 0x8);
}

// Netchan_ProcessClient (002B81C0): Netchan_Process of the client's channel (eax+0x690) (in: EAX)
void Netchan_ProcessClient(X86Context& c) {
    c.eax = c.eax + 0x690u;
    return Jump(c, 0x002B13B0);
}

// Netchan_SendClientByte8 (002B81D0): the byte 8 appended to the message (eax) and sent (Netchan_Transmit) on the
// client's channel (the argument +0x690) (in: EAX)
void Netchan_SendClientByte8(X86Context& c) {
    c.ecx = R32(c.eax + 0x4u);
    c.edx = R32(c.eax + 0xCu);
    W8(c.ecx + c.edx * 1, uint8_t(0x8u));
    c.ecx = R32(c.eax + 0xCu);
    c.ecx = c.ecx + 1u;
    W32(c.eax + 0xCu, c.ecx);
    c.eax = R32(c.eax + 0x4u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x8u);
    Push(c, c.ecx);
    c.eax = c.eax + 0x690u;
    CallAt(c, 0x002B1480, 0x002B81F4);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// CG_VMConsoleCommand (002B8670): when the client game is active, the command tokenized (Cmd_TokenizeString) and its
// VM called (VM_Call 5) with the client's number
void CG_VMConsoleCommand(X86Context& c) {
    if (R32(0x964CD4u) == 0x2u) {
        c.eax = R32(c.esp + 0x8u);
        Push(c, 0x0u);
        CallAt(c, 0x002AA8B0, 0x002B8684);
        c.eax = R32(c.esp + 0x8u);
        c.ecx = R32(c.eax + 0x164u);
        c.edx = R32(0x95F50Cu);
        c.esp = c.esp + 0x4u;
        W32(c.esp + 0x8u, c.ecx);
        W32(c.esp + 0x4u, 0x5u);
        return Jump(c, 0x002A84E0);
    }
    return Ret(c);
}

// Zone_FindAssetByNameThunk (002B8980): a jump to Zone_FindAssetByName
void Zone_FindAssetByNameThunk(X86Context& c) {
    return Jump(c, 0x00298490);
}

// Res_DestructWithCommand_2B89D0 (002B89D0): the command 0x833520 removed (Cmd_RemoveCommand) and the resource (esi)
// destructed (ResourceManager_Destruct) (in: ESI)
void Res_DestructWithCommand_2B89D0(X86Context& c) {
    Push(c, 0x833520u);
    W32(c.esi, 0x832788u);
    CallAt(c, 0x002B1DC0, 0x002B89E0);
    c.esp = c.esp + 0x4u;
    c.ecx = c.esi;
    return Jump(c, 0x0028D7D0);
}

// Q_stricmpFull (002B9030): Q_stricmpn2 with the length 99999
void Q_stricmpFull(X86Context& c) {
    c.eax = 0x1869Fu;
    return Jump(c, 0x002B0050);
}

// Cvar_SetStringSlot (002BB7F0): a cvar slot's (esi, unless -1) string at 0x93425C + 8 each freed and replaced
// (CopyString), the modified flag (0x9403EC) set (in: ESI)
void Cvar_SetStringSlot(X86Context& c) {
    if (c.esi != 0xFFFFFFFFu) {
        c.eax = R32(c.esi * 8 + 0x93425Cu);
        if (c.eax != 0) {
            Push(c, c.eax);
            CallAt(c, 0x000428D0, 0x002BB806);
            c.esp = c.esp + 0x4u;
        }
        CallAt(c, 0x00299C80, 0x002BB80E);
        W32(c.esi * 8 + 0x93425Cu, c.eax);
        W32(0x9403ECu, R32(0x9403ECu) | 0x1u);
    }
    return Ret(c);
}

// Cmd_AddCommandNull (002BB930): Cmd_AddCommand of the name eax with no function
void Cmd_AddCommandNull(X86Context& c) {
    Push(c, 0x0u);
    Push(c, c.eax);
    CallAt(c, 0x002BA5C0, 0x002BB938);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// SV_SendPlayerHealthPart (002BB940): the run-on part of a server frame: the player's health as percentages (x87,
// _ftol) compared with the last sent and sent on change (in: EBX)
void SV_SendPlayerHealthPart(X86Context& c) {
    c.eax = R32(0x95F534u);
    c.esp = c.esp - 0xCu;
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x4u);
    if (c.edi == 0) goto loc_002BB9DB;
    Push(c, c.esi);
    c.esi = R32(c.edi + 0x23Cu);
    if (c.esi == 0) goto loc_002BB9DA;
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x390u)));
    if ((c.eax & 0xFF) == 0) goto loc_002BB9C8;
    if (uint32_t(R8(c.ebx)) == 0x0u) goto loc_002BB9C8;
    { uint32_t ea = (uint32_t)(c.esi + 0x108u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }
    { uint32_t ea = (uint32_t)(0x83EE70u); x87_push(c, kernel::G<double>(ea)); }
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    CallAt(c, 0x001F0BF4, 0x002BB981);
    { uint32_t ea = (uint32_t)(0x83ECB0u); x87_push(c, kernel::G<double>(ea)); }
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    W32(c.esp + 0x8u, c.eax);
    CallAt(c, 0x001F0BF4, 0x002BB992);
    { uint32_t ea = (uint32_t)(0x83EE68u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    W32(c.esp + 0xCu, c.eax);
    CallAt(c, 0x001F0BF4, 0x002BB9A1);
    c.ecx = R32(0x950B3Cu);
    W32(c.esp + 0x10u, c.eax);
    c.eax = R32(c.ebx + 0x4u);
    c.ecx = R32(c.esp + c.ecx * 4 + 0x8u);
    if (int32_t(c.eax) >= int32_t(c.ecx)) goto loc_002BB9CE;
    W32(c.esi + 0x100u, c.ecx);
    c.esi = Pop(c);
    W32(c.edi + 0x350u, c.ecx);
    c.edi = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
loc_002BB9C8:
    c.eax = R32(c.esi + 0x108u);
loc_002BB9CE:
    W32(c.esi + 0x100u, c.eax);
    W32(c.edi + 0x350u, c.eax);
loc_002BB9DA:
    c.esi = Pop(c);
loc_002BB9DB:
    c.edi = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// G_GetWeaponAmmoSum (002BC720): the sum of a client's ammo in the two slots of its weapon (edx's entry at 0x95F4D8:
// +0x5A0 and +0x598 into ecx's +0x280 and +0x110 tables) (in: EDX, ECX)
void G_GetWeaponAmmoSum(X86Context& c) {
    c.eax = R32(0x95F4D8u);
    c.eax = R32(c.eax + c.edx * 4);
    c.edx = R32(c.eax + 0x5A0u);
    Push(c, c.esi);
    c.esi = R32(c.eax + 0x598u);
    c.eax = R32(c.ecx + c.edx * 4 + 0x280u);
    c.eax = c.eax + R32(c.ecx + c.esi * 4 + 0x110u);
    c.esi = Pop(c);
    return Ret(c);
}

// SV_ClearGlobals (002BC970): the server's (0x92EFF4) +0x60 and the words at 0x95FFB0 and 0x95FFAC cleared
void SV_ClearGlobals(X86Context& c) {
    c.eax = R32(0x92EFF4u);
    c.ecx = R32(c.eax);
    c.eax = 0u;
    W32(c.ecx + 0x60u, c.eax);
    W32(0x95FFB0u, c.eax);
    W32(0x95FFACu, c.eax);
    return Ret(c);
}

// Vec3_ProjectPlaneScaled (002BCD10): the vector at the argument less the normal (eax) times their dot product
// scaled (by the second argument, multiplied when negative and divided otherwise), into edx (in: EAX, EDX)
void Vec3_ProjectPlaneScaled(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x4u);
    LoadSS(c, 1, R32(c.eax + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[1] = X86Xmm{};
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x8u);
        goto loc_002BCD4E;
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x8u);
loc_002BCD4E:
    LoadSS(c, 1, R32(c.eax));
    LoadSS(c, 2, R32(c.ecx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];
    W32(c.edx, c.xmm[2].u[0]);
    LoadSS(c, 1, R32(c.eax + 0x4u));
    LoadSS(c, 2, R32(c.ecx + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];
    W32(c.edx + 0x4u, c.xmm[2].u[0]);
    LoadSS(c, 1, R32(c.eax + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    LoadSS(c, 0, R32(c.ecx + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// SndVoice_HandleValid (002BD110): whether a handle (at eax) names a live entry of the table at 0x962860 (index
// below 0x200, serial matching) (in: EAX)
void SndVoice_HandleValid(X86Context& c) {
    c.ecx = R32(c.eax);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002BD13C;
    c.edx = R32(c.eax * 8 + 0x962864u);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_002BD13C;
    c.ecx = R32(c.eax * 8 + 0x962860u);
    if (c.ecx == 0) goto loc_002BD13C;
    SetLow8(c.eax, 0x1u);
    return Ret(c);
loc_002BD13C:
    SetLow8(c.eax, 0u);
    return Ret(c);
}

// Snd_InitParams (002BD2F0): a parameter record (eax) set to its defaults: 0, 0, 1, 1, 1, 1, 0, 0 (in: EAX)
void Snd_InitParams(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB20u));
    c.ecx = 0u;
    W32(c.eax, c.ecx);
    W32(c.eax + 0x4u, c.ecx);
    W32(c.eax + 0x8u, c.xmm[0].u[0]);
    W32(c.eax + 0x10u, c.xmm[0].u[0]);
    W32(c.eax + 0xCu, c.xmm[0].u[0]);
    W32(c.eax + 0x14u, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    W32(c.eax + 0x18u, c.xmm[0].u[0]);
    W32(c.eax + 0x1Cu, c.ecx);
    return Ret(c);
}

// Vec3_PlaneFromPoints (002BD320): three points copied to the stack and a plane made from them (the run-on part
// follows) (in: ECX, EAX)
void Vec3_PlaneFromPoints(X86Context& c) {
    c.esp = c.esp - 0x24u;
    c.edx = R32(c.esp + 0x28u);
    LoadSS(c, 0, R32(c.edx));
    W32(c.esp, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edx + 0x4u));
    W32(c.esp + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edx + 0x8u));
    W32(c.esp + 0x8u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx));
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x8u));
    W32(c.esp + 0x20u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax));
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x4u));
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x8u));
    c.eax = c.esp;
    Push(c, c.eax);
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    CallAt(c, 0x000C65C0, 0x002BD38F);
    c.ecx = c.esp + 0x10u;
    Push(c, c.ecx);
    c.edx = c.esp + 0x20u;
    Push(c, c.edx);
    CallAt(c, 0x000C6640, 0x002BD39E);
    c.esp = c.esp + 0x30u;
    return Ret(c, 0x4);
}

// SndVoice_SetVelocityHandle (002BD460): a voice's (the handle at eax) velocity set from the vector at ecx
// (SndVoice_SetVelocity) (in: EAX, ECX)
void SndVoice_SetVelocityHandle(X86Context& c) {
    c.eax = R32(c.eax);
    c.esp = c.esp - 0xCu;
    if (c.eax != 0xFFFFFFFFu) {
        LoadSS(c, 0, R32(c.ecx));
        W32(c.esp, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.ecx + 0x4u));
        W32(c.esp + 0x4u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.ecx + 0x8u));
        c.ecx = c.esp;
        Push(c, c.ecx);
        Push(c, c.eax);
        W32(c.esp + 0x10u, c.xmm[0].u[0]);
        CallAt(c, 0x000C47D0, 0x002BD493);
        c.esp = c.esp + 0x8u;
    }
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// SndVoice_SetOriginHandle (002BD4A0): a voice's (the handle at eax) origin set from the vector at ecx
// (SndVoice_SetOrigin) (in: EAX, ECX)
void SndVoice_SetOriginHandle(X86Context& c) {
    c.eax = R32(c.eax);
    c.esp = c.esp - 0xCu;
    if (c.eax != 0xFFFFFFFFu) {
        LoadSS(c, 0, R32(c.ecx));
        W32(c.esp, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.ecx + 0x4u));
        W32(c.esp + 0x4u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.ecx + 0x8u));
        c.ecx = c.esp;
        Push(c, c.ecx);
        Push(c, c.eax);
        W32(c.esp + 0x10u, c.xmm[0].u[0]);
        CallAt(c, 0x000C4690, 0x002BD4D3);
        c.esp = c.esp + 0x8u;
    }
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// Scr_NotifyEntityOfSound (002BD9C0): when a sound's (ecx) entity handle (+0x20, serial checked) is live and it has
// a notify (+0x2C), the entity notified (Scr_Notify) (in: ECX)
void Scr_NotifyEntityOfSound(X86Context& c) {
    c.edx = R32(c.ecx + 0x20u);
    c.eax = c.edx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002BD9FD;
    Push(c, c.esi);
    c.esi = R32(c.eax * 8 + 0x97A96Cu);
    c.edx = c.edx >> 12u;
    if (c.edx != c.esi) goto loc_002BD9FC;
    c.eax = R32(c.eax * 8 + 0x97A968u);
    if (c.eax == 0) goto loc_002BD9FC;
    c.edx = R32(c.ecx + 0x2Cu);
    if (c.edx == 0) goto loc_002BD9FC;
    c.ecx = c.edx;
    Push(c, c.ecx);
    c.esi = c.eax;
    CallAt(c, 0x002B75C0, 0x002BD9FC);
loc_002BD9FC:
    c.esi = Pop(c);
loc_002BD9FD:
    return Ret(c);
}

// Snd_InitVoiceRecord (002BDA00): a voice record (ecx) set to its defaults: handles -1, flags, volumes 1, ranges
// 0x83EC30 and 0x83EDB0 (in: ECX)
void Snd_InitVoiceRecord(X86Context& c) {
    LoadSS(c, 1, R32(0x83EC30u));
    LoadSS(c, 0, R32(0x83EB20u));
    c.eax = c.ecx;
    c.ecx = 0u;
    W32(c.eax + 0x20u, c.ecx);
    W32(c.eax + 0x24u, c.ecx);
    W32(c.eax + 0x2Cu, c.ecx);
    W32(c.eax + 0x14u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x83EDB0u));
    W32(c.eax, 0xFFFFFFFFu);
    W32(c.eax + 0x4u, 0xFFFFFFFFu);
    W8(c.eax + 0x8u, uint8_t((c.ecx & 0xFF)));
    W8(c.eax + 0x9u, uint8_t(0x1u));
    W32(c.eax + 0xCu, c.xmm[0].u[0]);
    W32(c.eax + 0x10u, c.xmm[0].u[0]);
    W32(c.eax + 0x18u, c.xmm[1].u[0]);
    W32(c.eax + 0x1Cu, c.xmm[0].u[0]);
    W32(c.eax + 0x2Cu, c.ecx);
    W32(c.eax + 0x28u, c.ecx);
    return Ret(c);
}

// CG_StampEntityTime_2BE270 (002BE270): the client entity's (CG_GetEntityRefEntity) +0xFC set to the time (0x985414)
void CG_StampEntityTime_2BE270(X86Context& c) {
    CallAt(c, 0x002BE200, 0x002BE275);
    c.ecx = R32(0x985414u);
    W32(c.eax + 0xFCu, c.ecx);
    return Ret(c);
}

// Scr_LinkWaitNode (002BE290): the entity's (edi) wait list made when missing (SmallHeap_Alloc,
// Scr_LinkEntityWaitList) and the node esi linked at its tail, its count raised (in: EDI, ESI)
void Scr_LinkWaitNode(X86Context& c) {
    c.eax = R32(c.edi + 0x230u);
    if (c.eax != 0) goto loc_002BE2BE;
    c.ecx = R32(0x95F570u);
    Push(c, 0x0u);
    Push(c, 0x2Cu);
    CallAt(c, 0x00044850, 0x002BE2A9);
    if (c.eax != 0) {
        c.ecx = c.edi;
        CallAt(c, 0x002980F0, 0x002BE2B4);
        goto loc_002BE2B8;
    }
    c.eax = 0u;
loc_002BE2B8:
    W32(c.edi + 0x230u, c.eax);
loc_002BE2BE:
    c.eax = R32(c.edi + 0x230u);
    c.eax = c.eax + 0xCu;
    c.ecx = c.eax + 0x8u;
    W32(c.esi, c.ecx);
    c.ecx = R32(c.eax + 0xCu);
    W32(c.esi + 0x4u, c.ecx);
    W32(c.ecx, c.esi);
    c.ecx = R32(c.eax);
    c.ecx = c.ecx + 1u;
    W32(c.eax + 0xCu, c.esi);
    W32(c.eax, c.ecx);
    return Ret(c);
}

// G_FreeEntityExtra (002BE4D0): the entity's (esi) +0x3D4 block freed and cleared, then on to G_EntUnlink (in: ESI)
void G_FreeEntityExtra(X86Context& c) {
    c.eax = R32(c.esi + 0x3D4u);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002BE4E0);
        c.esp = c.esp + 0x4u;
        W32(c.esi + 0x3D4u, 0x0u);
    }
    c.eax = c.esi;
    return Jump(c, 0x002B7900);
}

// G_UpdateEntityLODThunk (002BE500): a jump to G_UpdateEntityLOD
void G_UpdateEntityLODThunk(X86Context& c) {
    return Jump(c, 0x002B8450);
}

// CG_SetEntityByteEE (002BE590): the client entity's (CG_GetEntityRefEntity) +0xEE set to the argument byte
void CG_SetEntityByteEE(X86Context& c) {
    CallAt(c, 0x002BE200, 0x002BE595);
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));
    W8(c.eax + 0xEEu, uint8_t((c.ecx & 0xFF)));
    return Ret(c);
}

// AnimTree_MarkSyncAll (002BE710): AnimTree_MarkSync_r of eax from 0
void AnimTree_MarkSyncAll(X86Context& c) {
    Push(c, 0x0u);
    Push(c, c.eax);
    CallAt(c, 0x002B7AD0, 0x002BE718);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// Netchan_SendClientByte8Time (002BFCB0): the time (0x947B0C) kept at 0x93E6B8, the byte 8 appended to the message
// (eax) and sent on the client's channel (the argument +0x690) (in: EAX)
void Netchan_SendClientByte8Time(X86Context& c) {
    c.ecx = R32(0x947B0Cu);
    c.edx = R32(c.eax + 0x4u);
    W32(0x93E6B8u, c.ecx);
    c.ecx = R32(c.eax + 0xCu);
    W8(c.edx + c.ecx * 1, uint8_t(0x8u));
    c.ecx = R32(c.eax + 0xCu);
    c.edx = R32(c.eax + 0x4u);
    c.ecx = c.ecx + 1u;
    W32(c.eax + 0xCu, c.ecx);
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.edx);
    Push(c, c.ecx);
    c.eax = c.eax + 0x690u;
    CallAt(c, 0x002B1480, 0x002BFCE0);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// CG_StampEntityTime_2BFCF0 (002BFCF0): the client entity's (CG_GetEntityRefEntity) +0xFC set to the time (0x985414)
void CG_StampEntityTime_2BFCF0(X86Context& c) {
    CallAt(c, 0x002BE200, 0x002BFCF5);
    c.ecx = R32(0x985414u);
    W32(c.eax + 0xFCu, c.ecx);
    return Ret(c);
}

// CG_VMDrawFrame (002BFF00): the client game VM called (VM_Call 0) with the time (Com_Milliseconds), edx, ecx and
// 0x964CD0, and the client's +0x164 cleared
void CG_VMDrawFrame(X86Context& c) {
    c.eax = R32(0x964CD0u);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x0029C6B0, 0x002BFF0D);
    c.edx = R32(0x95F50Cu);
    Push(c, c.eax);
    Push(c, 0x0u);
    CallAt(c, 0x002A84E0, 0x002BFF1B);
    c.ecx = R32(0x927E8Cu);
    c.esp = c.esp + 0x14u;
    W32(c.ecx + 0x164u, 0x0u);
    return Ret(c);
}

// G_GetEntityBounds (002BFF30): the entity's model bounds (+0x22C, +0x38: six floats) stored at edx, or the defaults
// from the frame when it has none (the run-on part follows) (in: EDX, ECX)
void G_GetEntityBounds(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    c.eax = R32(c.eax + 0x22Cu);
    c.eax = R32(c.eax + 0x38u);
    c.esp = c.esp - 0xCu;
    if (c.eax != 0) {
        LoadSS(c, 5, R32(c.eax));
        LoadSS(c, 4, R32(c.eax + 0x4u));
        LoadSS(c, 3, R32(c.eax + 0x8u));
        LoadSS(c, 2, R32(c.eax + 0x10u));
        LoadSS(c, 1, R32(c.eax + 0x14u));
        LoadSS(c, 0, R32(c.eax + 0x18u));
        goto loc_002BFF85;
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));
    LoadSS(c, 1, R32(c.esp + 0x4u));
    LoadSS(c, 2, R32(c.esp));
    LoadSS(c, 3, R32(c.esp + 0x8u));
    LoadSS(c, 4, R32(c.esp + 0x4u));
    LoadSS(c, 5, R32(c.esp));
loc_002BFF85:
    W32(c.edx, c.xmm[5].u[0]);
    W32(c.edx + 0x4u, c.xmm[4].u[0]);
    W32(c.edx + 0x8u, c.xmm[3].u[0]);
    W32(c.ecx, c.xmm[2].u[0]);
    W32(c.ecx + 0x4u, c.xmm[1].u[0]);
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// Zone_FindHashValue (002C02A0): the value of a zone entry by its hash (Zone_FindByHash): its +8, or +0xC when that
// is 0; 0 when missing
void Zone_FindHashValue(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.eax);
    c.eax = R32(0x95F5D8u);
    c.esi = 0u;
    CallAt(c, 0x002984F0, 0x002C02AE);
    if (c.eax != 0) {
        c.ecx = R32(c.eax + 0x8u);
        if (c.ecx == 0) {
            c.eax = R32(c.eax + 0xCu);
            c.esi = Pop(c);
            return Ret(c);
        }
        c.eax = c.ecx;
        c.esi = Pop(c);
        return Ret(c);
    }
    c.eax = c.esi;
    c.esi = Pop(c);
    return Ret(c);
}

// Com_UpdateAsianLanguage (002C02D0): the cl_language cvar made (Cvar_Get) and the Asian language flag (0x93E750)
// set when the language is 8..12, else cleared
void Com_UpdateAsianLanguage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x21u);
    Push(c, 0x82E098u);
    Push(c, 0x83349Cu);
    CallAt(c, 0x0029C2D0, 0x002C02E1);
    c.eax = R32(0x93F7FCu);
    c.eax = R32(c.eax + 0x20u);
    c.esp = c.esp + 0xCu;
    if (int32_t(c.eax) >= int32_t(0x8u)) {
        ua = c.eax; ub = 0xCu;
        W32(0x93E750u, 0x1u);
        if (int32_t(ua) <= int32_t(ub)) goto loc_002C030A;
    }
    W32(0x93E750u, 0x0u);
loc_002C030A:
    return Ret(c);
}

// SceneFX_Init (002C03E0): the scene effects resource (esi) registered, cleared and given its vtable (0x832634), its
// shutdown added (0x988780) and its commands added (Cmd_AddCommand) (in: ESI)
void SceneFX_Init(X86Context& c) {
    W32(c.esi, 0x838220u);
    c.eax = R32(0x9719F8u);
    if (int32_t(c.eax) < int32_t(0x14u)) {
        W32(c.eax * 4 + 0x9719FCu, c.esi);
        W32(0x9719F8u, R32(0x9719F8u) + 1u);
    }
    c.xmm[0] = X86Xmm{};
    c.eax = 0u;
    W32(c.esi, 0x832634u);
    W32(c.esi + 0x190u, c.eax);
    W32(c.esi + 0x194u, c.eax);
    W32(c.esi + 0x198u, c.eax);
    W32(c.esi + 0x19Cu, c.eax);
    W32(c.esi + 0x1A0u, c.xmm[0].u[0]);
    W8(c.esi + 0x1A4u, uint8_t((c.eax & 0xFF)));
    c.eax = R32(0x988780u);
    if (int32_t(c.eax) < int32_t(0x20u)) {
        W32(c.eax * 4 + 0x988784u, 0x1B9A0u);
        W32(0x988780u, R32(0x988780u) + 1u);
    }
    Push(c, c.edi);
    Push(c, 0x2AFCB0u);
    Push(c, 0x833680u);
    CallAt(c, 0x002BA5C0, 0x002C0459);
    Push(c, 0x2AFC90u);
    Push(c, 0x833674u);
    CallAt(c, 0x002BA5C0, 0x002C0468);
    c.eax = 0u;
    c.edi = c.esi + 0x4u;
    c.ecx = 0x63u;
    c.esp = c.esp + 0x10u;
    x86_rep_stos(c, kernel::g_base, 4);
    c.eax = c.esi;
    c.edi = Pop(c);
    return Ret(c);
}

// Model_RelocatePointers (002C0C10): a model's (eax) offsets at +0x10, +0x14, +0x18 and +0x1C made pointers by
// adding its base; a kind 9 kept at esi+0x194 and set up (0x2C0B80) (in: EAX, ECX)
void Model_RelocatePointers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.eax + 0x10u);
    Push(c, c.esi);
    c.esi = c.ecx;
    W32(c.eax + 0x14u, R32(c.eax + 0x14u) + c.eax);
    c.ecx = R32(c.eax + 0x18u);
    c.edx = c.edx + c.eax;
    c.ecx = c.ecx + c.eax;
    W32(c.eax + 0x10u, c.edx);
    c.edx = R32(c.eax + 0x1Cu);
    W32(c.eax + 0x18u, c.ecx);
    c.ecx = R32(c.eax);
    c.edx = c.edx + c.eax;
    ua = c.ecx; ub = 0x9u;
    W32(c.eax + 0x1Cu, c.edx);
    if (ua == ub) {
        W32(c.esi + 0x194u, c.eax);
        CallAt(c, 0x002C0B80, 0x002C0C40);
    }
    c.esi = Pop(c);
    return Ret(c);
}

// Scr_NotifyPlayer_837560 (002C3690): the player (0x95F534 +8) notified (Scr_Notify) of the name 0x837560
void Scr_NotifyPlayer_837560(X86Context& c) {
    c.eax = R32(0x95F534u);
    Push(c, c.esi);
    c.esi = R32(c.eax + 0x8u);
    if (c.esi != 0) {
        c.edx = 0x837560u;
        CallAt(c, 0x00292FE0, 0x002C36A7);
        Push(c, c.eax);
        CallAt(c, 0x002B75C0, 0x002C36AD);
    }
    c.esi = Pop(c);
    return Ret(c);
}

// Scr_NotifyPlayer_837570 (002C36B0): the player (0x95F534 +8) notified (Scr_Notify) of the name 0x837570
void Scr_NotifyPlayer_837570(X86Context& c) {
    c.eax = R32(0x95F534u);
    Push(c, c.esi);
    c.esi = R32(c.eax + 0x8u);
    if (c.esi != 0) {
        c.edx = 0x837570u;
        CallAt(c, 0x00292FE0, 0x002C36C7);
        Push(c, c.eax);
        CallAt(c, 0x002B75C0, 0x002C36CD);
    }
    c.esi = Pop(c);
    return Ret(c);
}

// SoundBank_Construct (002C36D0): a sound bank resource (esi) registered, its two flags cleared, its vtable set to
// 0x8327A8 and its table set up (SoundBankTable_Init); returned (in: ESI)
void SoundBank_Construct(X86Context& c) {
    W32(c.esi, 0x838220u);
    c.eax = R32(0x9719F8u);
    if (int32_t(c.eax) < int32_t(0x14u)) {
        W32(c.eax * 4 + 0x9719FCu, c.esi);
        W32(0x9719F8u, R32(0x9719F8u) + 1u);
    }
    SetLow8(c.eax, 0u);
    W8(c.esi + 0x4u, uint8_t((c.eax & 0xFF)));
    W8(c.esi + 0x5u, uint8_t((c.eax & 0xFF)));
    c.eax = c.esi + 0x8u;
    W32(c.esi, 0x8327A8u);
    CallAt(c, 0x0001ED50, 0x002C3703);
    c.eax = c.esi;
    return Ret(c);
}

// CG_GetEntityLerp (002C3920): the client entity's (CG_GetEntityRefEntity) +0x80
void CG_GetEntityLerp(X86Context& c) {
    CallAt(c, 0x002BE200, 0x002C3925);
    c.eax = c.eax + 0x80u;
    return Ret(c);
}

// AnimData_GetLooping (002C3A90): an animation's (eax in the list ecx, 0x38 each) loop bit (+0x34 bit 0), loaded
// first when needed (AnimData_EnsureLoaded) (in: EAX, ECX)
void AnimData_GetLooping(X86Context& c) {
    if (c.eax >= R32(c.ecx + 0x4u)) {
        c.eax = 0u;
    }
    c.edx = R32(c.ecx + 0x8u);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x38u));
    c.eax = c.eax + c.edx;
    Push(c, c.edi);
    c.edi = c.eax;
    if (uint32_t(R16(c.edi + 0x20u)) != 0x0u) {
        c.eax = 0u;
        SetLow8(c.eax, uint32_t(R8(c.edi + 0x34u)));
        c.edi = Pop(c);
        c.eax = c.eax & 0x1u;
        return Ret(c);
    }
    c.eax = R32(c.edi + 0x24u);
    if (c.eax == 0) {
        CallAt(c, 0x002BFB90, 0x002C3ABF);
    }
    c.edi = R32(c.edi + 0x24u);
    if (c.edi != 0) {
        SetLow8(c.eax, uint32_t(R8(c.edi + 0x34u)));
        SetLow8(c.eax, (c.eax & 0xFF) & 0x1u);
        c.eax = (c.eax & 0xFF);
        c.edi = Pop(c);
        return Ret(c);
    }
    SetLow8(c.eax, 0u);
    c.eax = (c.eax & 0xFF);
    c.edi = Pop(c);
    return Ret(c);
}

// AnimData_GetName (002C4290): an animation's (eax in the list ecx) name (+0xC of its data, loaded first when
// needed), or the defaults 0x832A60 and 0x832AEC (in: EAX, ECX)
void AnimData_GetName(X86Context& c) {
    uint32_t ua = 0;
    if (c.eax >= R32(c.ecx + 0x4u)) {
        c.eax = 0u;
    }
    c.edx = R32(c.ecx + 0x8u);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x38u));
    c.eax = c.eax + c.edx;
    Push(c, c.edi);
    c.edi = c.eax;
    if (uint32_t(R16(c.edi + 0x20u)) != 0x0u) {
        c.eax = 0x832A60u;
        c.edi = Pop(c);
        return Ret(c);
    }
    c.eax = R32(c.edi + 0x24u);
    if (c.eax == 0) {
        CallAt(c, 0x002BFB90, 0x002C42BC);
    }
    c.edi = R32(c.edi + 0x24u);
    ua = c.edi;
    c.eax = c.edi + 0xCu;
    if (ua == 0) {
        c.eax = 0x832AECu;
    }
    c.edi = Pop(c);
    return Ret(c);
}

// AnimData_GetRate (002C42D0): an animation's (eax in the list ecx) rate (+0x38 of its data, loaded first when
// needed), or 1.0 (in: EAX, ECX)
void AnimData_GetRate(X86Context& c) {
    if (c.eax >= R32(c.ecx + 0x4u)) {
        c.eax = 0u;
    }
    c.edx = R32(c.ecx + 0x8u);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x38u));
    c.eax = c.eax + c.edx;
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(c.edi + 0x24u);
    if (c.eax == 0) {
        CallAt(c, 0x002BFB90, 0x002C42EE);
    }
    c.edi = R32(c.edi + 0x24u);
    if (c.edi != 0) {
        LoadSS(c, 0, R32(c.edi + 0x38u));
        c.edi = Pop(c);
        return Ret(c);
    }
    LoadSS(c, 0, R32(0x83EB20u));
    c.edi = Pop(c);
    return Ret(c);
}

// Com_Thunk_2C00B0 (002C5130): a jump to 0x2C00B0
void Com_Thunk_2C00B0(X86Context& c) {
    return Jump(c, 0x002C00B0);
}

// Loc_GetStringIfSet (002C5B80): a localized string of eax (Loc_GetString) when localization is on (0x929B4C +0x20)
// and the string has at least two characters (in: EAX)
void Loc_GetStringIfSet(X86Context& c) {
    c.ecx = R32(0x929B4Cu);
    if (c.ecx == 0) goto loc_002C5BA6;
    c.edx = R32(c.ecx + 0x20u);
    if (c.edx == 0) goto loc_002C5BA6;
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002C5BA6;
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));
    if ((c.ecx & 0xFF) == 0) goto loc_002C5BA6;
    Push(c, c.esi);
    c.esi = c.eax;
    CallAt(c, 0x0029D5F0, 0x002C5BA5);
    c.esi = Pop(c);
loc_002C5BA6:
    return Ret(c);
}

// Actor_RevokeOtherNodeClaim (002C6110): when the claim (ecx) has a node (+4) other than edx and no time (+8
// 0x7FFFFFFF), its actor told the claim was revoked (Actor_NodeClaimRevoked) (in: ECX, EDX)
void Actor_RevokeOtherNodeClaim(X86Context& c) {
    c.eax = R32(c.ecx + 0x4u);
    if (c.eax == 0) goto loc_002C6131;
    if (c.eax == c.edx) goto loc_002C6131;
    if (R32(c.ecx + 0x8u) != 0x7FFFFFFFu) goto loc_002C6131;
    c.eax = R32(c.eax);
    c.eax = R32(c.eax + 0x240u);
    return Jump(c, 0x002027D0);
loc_002C6131:
    return Ret(c);
}

// CM_PointLeafnumFromRoot (002C7540): CM_PointLeafnum_r from node 0
void CM_PointLeafnumFromRoot(X86Context& c) {
    c.eax = 0u;
    return Jump(c, 0x002C1060);
}

// Cmd_AddMapCommands (002C7790): four commands added (Cmd_AddCommand: 0x83453C, 0x834534, 0x834528, 0x83451C)
void Cmd_AddMapCommands(X86Context& c) {
    Push(c, 0x2C1C20u);
    Push(c, 0x83453Cu);
    CallAt(c, 0x002BA5C0, 0x002C779F);
    Push(c, 0x2C1DB0u);
    Push(c, 0x834534u);
    CallAt(c, 0x002BA5C0, 0x002C77AE);
    Push(c, 0x2C1D60u);
    Push(c, 0x834528u);
    CallAt(c, 0x002BA5C0, 0x002C77BD);
    Push(c, 0x2B3370u);
    Push(c, 0x83451Cu);
    CallAt(c, 0x002BA5C0, 0x002C77CC);
    c.esp = c.esp + 0x20u;
    return Ret(c);
}

// Cvar_SetLoadingState (002C7E50): the cvar 0x8351CC set to 0x82E098 or 0x82E058 by the flags at 0x934180 and
// 0x934000
void Cvar_SetLoadingState(X86Context& c) {
    c.eax = R32(0x934180u);
    if (c.eax != 0) goto loc_002C7E77;
    c.eax = R32(0x934000u);
    if (c.eax != 0) goto loc_002C7E77;
    Push(c, 0x1u);
    Push(c, 0x82E098u);
    Push(c, 0x8351CCu);
    CallAt(c, 0x0029C030, 0x002C7E73);
    c.esp = c.esp + 0xCu;
    return Ret(c);
loc_002C7E77:
    Push(c, 0x1u);
    Push(c, 0x82E058u);
    Push(c, 0x8351CCu);
    CallAt(c, 0x0029C030, 0x002C7E88);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// Com_PrintLocalized (002C7E90): a localized message (Loc_GetString when on) printed on channel 7 or as an error
// (the run-on part follows) (in: EAX)
void Com_PrintLocalized(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(0x929B4Cu);
    if (c.eax == 0) goto loc_002C7EB6;
    c.ecx = R32(c.eax + 0x20u);
    if (c.ecx == 0) goto loc_002C7EB6;
    if (uint32_t(R8(c.esi)) == 0x0u) goto loc_002C7EB6;
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));
    if ((c.eax & 0xFF) == 0) goto loc_002C7EB6;
    CallAt(c, 0x0029D5F0, 0x002C7EB4);
    goto loc_002C7EB8;
loc_002C7EB6:
    c.eax = c.esi;
loc_002C7EB8:
    if (c.eax != 0) goto loc_002C7EF3;
    c.eax = R32(0x93F804u);
    c.ecx = R32(c.eax + 0x20u);
    if (c.ecx == 0) goto loc_002C7EF3;
    c.ecx = R32(0x927B2Cu);
    c.eax = R32(c.ecx + 0x20u);
    if (c.eax != 0) {
        Push(c, c.esi);
        Push(c, 0x83527Cu);
        Push(c, 0x7u);
        CallAt(c, 0x002938F0, 0x002C7EE2);
        c.esp = c.esp + 0xCu;
    }
    Push(c, c.esi);
    Push(c, 0x835264u);
    CallAt(c, 0x002A93D0, 0x002C7EF0);
    c.esp = c.esp + 0x8u;
loc_002C7EF3:
    c.esi = Pop(c);
    return Ret(c);
}

// S_StopChannelByHandle (002C8E10): the channel of a sound handle (the argument, serial checked against 0x962860)
// stopped (S_StopChannel) (ret 4)
void S_StopChannelByHandle(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002C8E5B;
    c.edx = R32(c.eax * 8 + 0x962864u);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_002C8E5B;
    c.edx = R32(c.eax * 8 + 0x962860u);
    if (c.edx == 0) goto loc_002C8E5B;
    Push(c, c.edi);
    c.edi = 0u;
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002C8E55;
    if (c.ecx != R32(c.eax * 8 + 0x962864u)) goto loc_002C8E55;
    c.edi = R32(c.eax * 8 + 0x962860u);
loc_002C8E55:
    CallAt(c, 0x002C3400, 0x002C8E5A);
    c.edi = Pop(c);
loc_002C8E5B:
    return Ret(c, 0x4);
}

// S_StopChannelThunk (002C8E60): a jump to S_StopChannel
void S_StopChannelThunk(X86Context& c) {
    return Jump(c, 0x002C3400);
}

// S_PlaySoundByHash (002C8E70): a sound by its hash (S_FindSoundByHash) played (S_PlaySoundAlias) with the ten
// arguments into esi, or esi's handle cleared when it is not found (ret 0x28) (in: EAX, ESI)
void S_PlaySoundByHash(X86Context& c) {
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x000C5810, 0x002C8E7A);
        c.esp = c.esp + 0x4u;
        if (c.eax != 0xFFFFFFFFu) goto loc_002C8E8D;
    }
    W32(c.esi, 0x0u);
    c.eax = c.esi;
    return Ret(c, 0x28);
loc_002C8E8D:
    c.ecx = R32(c.esp + 0x28u);
    c.edx = R32(c.esp + 0x24u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x24u);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x24u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x24u);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x24u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x24u);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x24u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x24u);
    Push(c, c.edx);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x28u);
    Push(c, c.esi);
    CallAt(c, 0x002C30A0, 0x002C8EC4);
    c.eax = c.esi;
    return Ret(c, 0x28);
}

// G_ModelIndex (002C97C0): the configstring index of the name eax in the model range (G_FindConfigstringIndex 0xA0,
// 0x40)
void G_ModelIndex(X86Context& c) {
    Push(c, c.ebx);
    Push(c, 0x0u);
    Push(c, 0x1u);
    Push(c, 0xA0u);
    Push(c, c.eax);
    c.ebx = 0x40u;
    CallAt(c, 0x002C39A0, 0x002C97D5);
    c.esp = c.esp + 0x10u;
    c.ebx = Pop(c);
    return Ret(c);
}

// G_SoundIndex (002C97E0): the configstring index of the name eax in the sound range (G_FindConfigstringIndex 0x230,
// 2)
void G_SoundIndex(X86Context& c) {
    Push(c, c.ebx);
    Push(c, 0x0u);
    Push(c, 0x1u);
    Push(c, 0x230u);
    Push(c, c.eax);
    c.ebx = 0x2u;
    CallAt(c, 0x002C39A0, 0x002C97F5);
    c.esp = c.esp + 0x10u;
    c.ebx = Pop(c);
    return Ret(c);
}

// G_ShaderIndex (002C9800): the configstring index of the name ecx in the shader range (G_FindConfigstringIndex
// 0xE0, 0x50)
void G_ShaderIndex(X86Context& c) {
    c.eax = R32(0x986018u);
    Push(c, c.ebx);
    Push(c, 0x832878u);
    Push(c, c.eax);
    Push(c, 0xE0u);
    Push(c, c.ecx);
    c.ebx = 0x50u;
    CallAt(c, 0x002C39A0, 0x002C981C);
    c.esp = c.esp + 0x10u;
    c.ebx = Pop(c);
    return Ret(c);
}

// G_EffectIndex (002C9830): the configstring index of the name ecx in the effect range (G_FindConfigstringIndex
// 0x2D3, 0x100)
void G_EffectIndex(X86Context& c) {
    c.eax = R32(0x986018u);
    Push(c, c.ebx);
    Push(c, 0x832880u);
    Push(c, c.eax);
    Push(c, 0x2D3u);
    Push(c, c.ecx);
    c.ebx = 0x100u;
    CallAt(c, 0x002C39A0, 0x002C984C);
    c.esp = c.esp + 0x10u;
    c.ebx = Pop(c);
    return Ret(c);
}

// G_LocStringIndex (002C9860): the configstring index of the name eax in the localized string range
// (G_FindConfigstringIndex 0x293, 0x40), 0 for an empty name (in: EAX)
void G_LocStringIndex(X86Context& c) {
    if (uint32_t(R8(c.eax)) == 0x0u) {
        c.eax = 0u;
        return Ret(c);
    }
    Push(c, c.ebx);
    Push(c, 0x832888u);
    Push(c, 0x1u);
    Push(c, 0x293u);
    Push(c, c.eax);
    c.ebx = 0x40u;
    CallAt(c, 0x002C39A0, 0x002C9880);
    c.esp = c.esp + 0x10u;
    c.ebx = Pop(c);
    return Ret(c);
}

// AnimTree_ClearNode (002C9A80): AnimTree_ClearNode_r of eax from 0
void AnimTree_ClearNode(X86Context& c) {
    Push(c, 0x0u);
    Push(c, c.eax);
    CallAt(c, 0x002C3AE0, 0x002C9A88);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// AnimTree_ClearGoalWeightAt (002C9B00): the time (the argument, 0 when below 0x83EB4C) passed to
// AnimTree_ClearGoalWeight_r with edx and ecx
void AnimTree_ClearGoalWeightAt(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB4Cu));
    if (c.xmm[0].f[0] > F(c.esp + 0x4u)) {
        c.xmm[0] = X86Xmm{};
        W32(c.esp + 0x4u, c.xmm[0].u[0]);
    }
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x002C3E60, 0x002C9B24);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// Cbuf_AddText_832B98 (002C9DC0): the command text 0x832B98 added (Cbuf_AddText)
void Cbuf_AddText_832B98(X86Context& c) {
    c.eax = 0x832B98u;
    return Jump(c, 0x002AABB0);
}

// Cbuf_AddText_832BB8 (002C9DD0): the command text 0x832BB8 added (Cbuf_AddText)
void Cbuf_AddText_832BB8(X86Context& c) {
    c.eax = 0x832BB8u;
    return Jump(c, 0x002AABB0);
}

// DObj_DebugDrawIfModel (002CA180): the model's (eax +0x22C) animation trees drawn (DObj_DebugDrawAnimTrees) when it
// has one (in: EAX)
void DObj_DebugDrawIfModel(X86Context& c) {
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x22Cu);
    if (c.edi != 0) {
        CallAt(c, 0x002C9B30, 0x002CA190);
    }
    c.edi = Pop(c);
    return Ret(c);
}

// SV_ClientEnterWorld (002CA2E0): a client (ebx) given its player entity (added to the list 0x97A8C0 and connected
// when new) and its game told (VM_Call 3); the run-on part follows (in: EBX, EDX)
void SV_ClientEnterWorld(X86Context& c) {
    c.eax = R32(0x927E8Cu);
    c.ecx = c.ebx;
    c.ecx = c.ecx - c.eax;
    c.eax = 0x22B63CBFu;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.ecx = R32(0x95F534u);
    c.edx = uint32_t(int32_t(c.edx) >> 9u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    Push(c, c.esi);
    c.esi = R32(c.ecx + c.eax * 4 + 0x4u);
    c.eax = R32(c.esi + 0x224u);
    W32(c.ebx + 0x164u, c.eax);
    c.eax = R32(c.esi + 0x224u);
    if (c.eax == 0) {
        Push(c, c.edi);
        c.edi = 0x97A8C0u;
        CallAt(c, 0x0024F060, 0x002CA326);
        c.edi = Pop(c);
    }
    W32(c.ebx + 0x168u, 0xFFFFFFFFu);
    c.eax = R32(c.esi + 0x224u);
    Push(c, c.eax);
    CallAt(c, 0x00251730, 0x002CA33D);
    c.esi = R32(c.esi + 0x224u);
    c.edx = R32(0x95F50Cu);
    Push(c, c.esi);
    Push(c, 0x3u);
    CallAt(c, 0x002A84E0, 0x002CA351);
    c.esp = c.esp + 0xCu;
    c.esi = Pop(c);
    return Ret(c);
}

// Loc_ClearStringsThunk (002CA9B0): a jump to Loc_ClearStrings
void Loc_ClearStringsThunk(X86Context& c) {
    return Jump(c, 0x002CA5E0);
}

// Scr_ClearStringSets_CA9C0 (002CA9C0): Scr_ClearStringSets of 0x95FE70 from 0
void Scr_ClearStringSets_CA9C0(X86Context& c) {
    Push(c, c.ebx);
    Push(c, 0x0u);
    c.ebx = 0x95FE70u;
    CallAt(c, 0x002C5AC0, 0x002CA9CD);
    c.ebx = Pop(c);
    return Ret(c);
}

// Scr_ClearStringSets_CA9D0 (002CA9D0): Scr_ClearStringSets of 0x95FE70 from 0
void Scr_ClearStringSets_CA9D0(X86Context& c) {
    Push(c, c.ebx);
    Push(c, 0x0u);
    c.ebx = 0x95FE70u;
    CallAt(c, 0x002C5AC0, 0x002CA9DD);
    c.ebx = Pop(c);
    return Ret(c);
}

// Path_FinishLoad (002CABC0): the path nodes' script keys and anim scripts resolved and, when 0x95BF0C is set, the
// link list reset; the flags at 0x986015 and 0x986016 set (in: EAX)
void Path_FinishLoad(X86Context& c) {
    Push(c, c.edi);
    c.edi = c.eax;
    CallAt(c, 0x002B99F0, 0x002CABC8);
    CallAt(c, 0x002C5FF0, 0x002CABCD);
    c.eax = R32(0x95BF0Cu);
    if (c.eax != 0) {
        c.ecx = c.edi;
        CallAt(c, 0x002B9870, 0x002CABDD);
    }
    SetLow8(c.eax, 0x1u);
    W8(0x986015u, uint8_t((c.eax & 0xFF)));
    W8(0x986016u, uint8_t((c.eax & 0xFF)));
    c.edi = Pop(c);
    return Ret(c);
}

// CM_QuadTreeTraceLeafs (002CC3C0): the leaf list at 0x960030 cleared, its buffer set to 0x9638C0 and filled
// (CM_QuadTreeTraceLeafs_r); returned (in: EAX)
void CM_QuadTreeTraceLeafs(X86Context& c) {
    W32(0x960030u, 0x0u);
    W32(0x960034u, 0x9638C0u);
    c.ecx = R32(c.eax + 0x20u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0xCu);
    c.edx = c.eax + 0x10u;
    Push(c, c.edx);
    c.edx = R32(c.esp + 0xCu);
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, 0x0u);
    Push(c, c.eax);
    CallAt(c, 0x002C6BF0, 0x002CC3EE);
    c.esp = c.esp + 0x18u;
    c.eax = 0x960030u;
    return Ret(c);
}

// AnimTree_QueueClear987874 (002CEDA0): ecx added to the clear list at 0x987874, then on to AnimTree_FlushClearLists
// (in: ECX)
void AnimTree_QueueClear987874(X86Context& c) {
    c.eax = R32(0x987874u);
    W32(c.eax * 4 + 0x987878u, c.ecx);
    W32(0x987874u, R32(0x987874u) + 1u);
    return Jump(c, 0x002CED30);
}

// AnimTree_QueueClear987070 (002CEDC0): ecx added to the clear list at 0x987070, then on to AnimTree_FlushClearLists
// (in: ECX)
void AnimTree_QueueClear987070(X86Context& c) {
    c.eax = R32(0x987070u);
    W32(c.eax * 4 + 0x987074u, c.ecx);
    W32(0x987070u, R32(0x987070u) + 1u);
    return Jump(c, 0x002CED30);
}

// AnimTree_SetGoalWeightAlone (002CF4E0): the time (0 when below 0x83EB4C), the node's siblings' goal weights
// cleared (AnimTree_ClearSiblingGoalWeights) and its own set (AnimTree_SetGoalWeight) (in: EDI)
void AnimTree_SetGoalWeightAlone(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB4Cu));
    LoadSS(c, 2, R32(c.esp + 0x4u));
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {
        c.xmm[2] = X86Xmm{};
        W32(c.esp + 0x4u, c.xmm[2].u[0]);
    }
    Push(c, c.esi);
    c.esi = R32(c.esp + 0xCu);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, c.ebx);
    CallAt(c, 0x002C3BD0, 0x002CF509);
    c.eax = R32(c.esp + 0x28u);
    c.ecx = R32(c.esp + 0x24u);
    c.edx = R32(c.esp + 0x20u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x20u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x1Cu);
    Push(c, c.edx);
    Push(c, c.eax);
    Push(c, c.esi);
    Push(c, c.ecx);
    Push(c, c.ebx);
    c.eax = c.edi;
    CallAt(c, 0x002CF090, 0x002CF52B);
    c.esp = c.esp + 0x28u;
    c.esi = Pop(c);
    return Ret(c);
}

// AnimTree_BlendIfModel (002CF880): the model's (eax +0x22C) weights blended (AnimTree_BlendWeightsForModel) when it
// has one (in: EAX)
void AnimTree_BlendIfModel(X86Context& c) {
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x22Cu);
    if (c.edi != 0) {
        CallAt(c, 0x002CF530, 0x002CF890);
    }
    c.edi = Pop(c);
    return Ret(c);
}

// DObj_EnsureSkeleton_2CF8A0 (002CF8A0): true when the entity's model has a skeleton; else one allocated and made
// (DObj_CreateSkeleton, line 0x2C7) and false (in: EAX)
void DObj_EnsureSkeleton_2CF8A0(X86Context& c) {
    Push(c, c.esi);
    c.esi = R32(c.eax + 0x22Cu);
    c.eax = R32(c.esi + 0x20u);
    if (c.eax != 0) {
        SetLow8(c.eax, 0x1u);
        c.esi = Pop(c);
        return Ret(c);
    }
    c.eax = uint32_t(R8(c.esi + 0x2Fu));
    Push(c, 0x2C7u);
    c.eax = c.eax << 6u;
    Push(c, 0x832E14u);
    c.eax = c.eax + 0x30u;
    Push(c, 0x83534Cu);
    Push(c, c.eax);
    CallAt(c, 0x00042C20, 0x002CF8D1);
    Push(c, c.eax);
    Push(c, c.esi);
    CallAt(c, 0x00240C00, 0x002CF8D8);
    c.esp = c.esp + 0x18u;
    SetLow8(c.eax, 0u);
    c.esi = Pop(c);
    return Ret(c);
}

// DObj_EnsureSkeleton_2CF8E0 (002CF8E0): true when the entity's model has a skeleton; else one allocated and made
// (DObj_CreateSkeleton, line 0x2AD) and false (in: EAX)
void DObj_EnsureSkeleton_2CF8E0(X86Context& c) {
    Push(c, c.esi);
    c.esi = R32(c.eax + 0x22Cu);
    c.eax = R32(c.esi + 0x20u);
    if (c.eax != 0) {
        SetLow8(c.eax, 0x1u);
        c.esi = Pop(c);
        return Ret(c);
    }
    c.eax = uint32_t(R8(c.esi + 0x2Fu));
    Push(c, 0x2ADu);
    c.eax = c.eax << 6u;
    Push(c, 0x832E14u);
    c.eax = c.eax + 0x30u;
    Push(c, 0x83534Cu);
    Push(c, c.eax);
    CallAt(c, 0x00042C20, 0x002CF911);
    Push(c, c.eax);
    Push(c, c.esi);
    CallAt(c, 0x00240C00, 0x002CF918);
    c.esp = c.esp + 0x18u;
    SetLow8(c.eax, 0u);
    c.esi = Pop(c);
    return Ret(c);
}

// CL_Disconnected (002D5780): when 0x947704 is on, the cvar 0x835238 set to 0x82E058, the client state cleared
// (CL_ClearState) and 0x92BDF0 cleared
void CL_Disconnected(X86Context& c) {
    c.eax = R32(0x947704u);
    if (c.eax == 0) goto loc_002D57B3;
    c.ecx = R32(c.eax + 0x20u);
    if (c.ecx == 0) goto loc_002D57B3;
    Push(c, 0x1u);
    Push(c, 0x82E058u);
    Push(c, 0x835238u);
    CallAt(c, 0x0029C030, 0x002D57A1);
    c.esp = c.esp + 0xCu;
    CallAt(c, 0x002CD020, 0x002D57A9);
    W32(0x92BDF0u, 0x0u);
loc_002D57B3:
    return Ret(c);
}

// CL_SendCommands (002D5870): when connected (0x92BDF0 2) and not paused, new commands made (CL_CreateNewCommands)
// and, unless the state became 3 or 4, a packet written (CL_WritePacket)
void CL_SendCommands(X86Context& c) {
    if (R32(0x92BDF0u) != 0x2u) goto loc_002D58AA;
    c.eax = R32(0x93FCF0u);
    c.ecx = R32(c.eax + 0x20u);
    if (c.ecx != 0) {
        c.ecx = R32(0x93FCD8u);
        if (R32(c.ecx + 0x20u) == 0x1u) goto loc_002D58AA;
    }
    CallAt(c, 0x002CD450, 0x002D5896);
    c.eax = R32(0x92BDF0u);
    if (c.eax == 0x3u) goto loc_002D58AA;
    if (c.eax == 0x4u) goto loc_002D58AA;
    return Jump(c, 0x002B37E0);
loc_002D58AA:
    return Ret(c);
}

// DObj_EnsureSkeleton_2D5970 (002D5970): 1 when the model (esi) has a skeleton; else one allocated and made
// (DObj_CreateSkeleton, line 0x236) and 0 (in: ESI)
void DObj_EnsureSkeleton_2D5970(X86Context& c) {
    c.eax = R32(c.esi + 0x20u);
    if (c.eax != 0) {
        c.eax = 0x1u;
        return Ret(c);
    }
    c.eax = uint32_t(R8(c.esi + 0x2Fu));
    Push(c, 0x236u);
    c.eax = c.eax << 6u;
    Push(c, 0x835354u);
    c.eax = c.eax + 0x30u;
    Push(c, 0x83534Cu);
    Push(c, c.eax);
    CallAt(c, 0x00042C20, 0x002D599C);
    Push(c, c.eax);
    Push(c, c.esi);
    CallAt(c, 0x00240C00, 0x002D59A3);
    c.esp = c.esp + 0x18u;
    c.eax = 0u;
    return Ret(c);
}

// DObj_EnsureSkeleton_2D59B0 (002D59B0): 1 when the model (esi) has a skeleton; else one allocated and made
// (DObj_CreateSkeleton, line 0x21C) and 0 (in: ESI)
void DObj_EnsureSkeleton_2D59B0(X86Context& c) {
    c.eax = R32(c.esi + 0x20u);
    if (c.eax != 0) {
        c.eax = 0x1u;
        return Ret(c);
    }
    c.eax = uint32_t(R8(c.esi + 0x2Fu));
    Push(c, 0x21Cu);
    c.eax = c.eax << 6u;
    Push(c, 0x835354u);
    c.eax = c.eax + 0x30u;
    Push(c, 0x83534Cu);
    Push(c, c.eax);
    CallAt(c, 0x00042C20, 0x002D59DC);
    Push(c, c.eax);
    Push(c, c.esi);
    CallAt(c, 0x00240C00, 0x002D59E3);
    c.esp = c.esp + 0x18u;
    c.eax = 0u;
    return Ret(c);
}

// CL_CopyPlayerState (002D5AA0): when active, the player's state (eax+0x350) copied by 0x1FDF0 unless it is the same
// record (in: EAX, ECX)
void CL_CopyPlayerState(X86Context& c) {
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002D5AC4;
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x390u)));
    if ((c.ecx & 0xFF) == 0) goto loc_002D5AC4;
    c.ecx = c.eax + 0x56Cu;
    c.eax = c.eax + 0x350u;
    if (c.eax == c.ecx) goto loc_002D5AC4;
    Push(c, c.eax);
    CallAt(c, 0x0001FDF0, 0x002D5AC4);
loc_002D5AC4:
    return Ret(c);
}

// CL_ApplyPredictedState (002D5AD0): the predicted state (ebx) copied into the player's client (two 0x5C-word blocks
// and six words) when active (the run-on part follows) (in: EAX)
void CL_ApplyPredictedState(X86Context& c) {
    Push(c, c.ebx);
    c.ebx = c.eax;
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x390u)));
    if ((c.eax & 0xFF) == 0) goto loc_002D5B8F;
    if (uint32_t(R8(c.ebx)) == 0x0u) goto loc_002D5B8F;
    c.eax = R32(0x95F534u);
    c.eax = R32(c.eax + 0x4u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x23Cu);
    c.edi = c.edi + 0x110u;
    c.esi = c.ebx + 0x50u;
    c.ecx = 0x5Cu;
    x86_rep_movs(c, kernel::g_base, 4);
    c.edi = R32(c.eax + 0x23Cu);
    c.esi = c.ebx + 0x1C0u;
    c.edi = c.edi + 0x280u;
    c.ecx = 0x5Cu;
    x86_rep_movs(c, kernel::g_base, 4);
    c.ecx = R32(c.eax + 0x23Cu);
    c.edx = R32(c.ebx + 0x330u);
    W32(c.ecx + 0x3F0u, c.edx);
    c.edx = R32(c.ebx + 0x334u);
    W32(c.ecx + 0x3F4u, c.edx);
    c.ecx = R32(c.eax + 0x23Cu);
    c.edx = R32(c.ebx + 0x338u);
    W32(c.ecx + 0x3F8u, c.edx);
    c.edx = R32(c.ebx + 0x33Cu);
    W32(c.ecx + 0x3FCu, c.edx);
    c.eax = R32(c.eax + 0x23Cu);
    c.ecx = R32(c.ebx + 0x340u);
    W32(c.eax + 0x400u, c.ecx);
    c.edx = R32(c.ebx + 0x344u);
    W32(c.eax + 0x404u, c.edx);
    c.esi = R32(c.ebx + 0x348u);
    CallAt(c, 0x002CDE20, 0x002D5B88);
    CallAt(c, 0x002BB940, 0x002D5B8D);
    c.edi = Pop(c);
    c.esi = Pop(c);
loc_002D5B8F:
    c.ebx = Pop(c);
    return Ret(c);
}

// G_GetTagMatrix (002D67A0): a tag's 4x4 matrix (16 words of the skeleton, ecx) copied to the argument, or the
// identity (Matrix_Identity) without a model (ret 4) (in: EAX)
void G_GetTagMatrix(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x44u;
    c.eax = R32(c.eax + 0x22Cu);
    ua = c.eax;
    Push(c, c.ebx);
    c.ebx = R32(c.ebp + 0x8u);
    Push(c, c.esi);
    Push(c, c.edi);
    if (ua == 0) {
        c.ecx = c.esp + 0x10u;
        Push(c, c.ecx);
        CallAt(c, 0x0001C140, 0x002D67C3);
        c.esi = c.esp + 0x14u;
        c.edi = c.ebx;
        c.ecx = 0x10u;
        c.esp = c.esp + 0x4u;
        x86_rep_movs(c, kernel::g_base, 4);
        c.eax = c.ebx;
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebx = Pop(c);
        c.esp = c.ebp;
        c.ebp = Pop(c);
        return Ret(c, 0x4);
    }
    c.edx = R32(c.eax + 0x20u);
    c.ecx = c.ecx << 6u;
    c.esi = c.edx + c.ecx * 1 + 0x30u;
    c.edi = c.ebx;
    c.ecx = 0x10u;
    x86_rep_movs(c, kernel::g_base, 4);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = c.ebx;
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c, 0x4);
}

// SV_ShutdownServer (002D86B0): when the server is up, its game shut down, the server cleared and freed, the cvar
// 0x832CB8 cleared and the client told (the run-on part follows)
void SV_ShutdownServer(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x93FCF0u);
    if (c.eax == 0) goto loc_002D8741;
    c.ecx = R32(c.eax + 0x20u);
    if (c.ecx == 0) goto loc_002D8741;
    CallAt(c, 0x002AF5E0, 0x002D86C9);
    CallAt(c, 0x002B82D0, 0x002D86CE);
    c.eax = R32(0x927E8Cu);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002D86DD);
        c.esp = c.esp + 0x4u;
    }
    Push(c, c.edi);
    Push(c, 0x1u);
    c.eax = 0u;
    Push(c, 0x82E098u);
    c.ecx = 0xFu;
    c.edi = 0x927E84u;
    Push(c, 0x832CB8u);
    x86_rep_stos(c, kernel::g_base, 4);
    CallAt(c, 0x0029C030, 0x002D8700);
    c.eax = R32(0x947704u);
    c.esp = c.esp + 0xCu;
    ua = c.eax;
    W32(0x927E84u, 0x0u);
    c.edi = Pop(c);
    if (ua == 0) goto loc_002D8741;
    c.ecx = R32(c.eax + 0x20u);
    if (c.ecx == 0) goto loc_002D8741;
    Push(c, 0x1u);
    Push(c, 0x82E058u);
    Push(c, 0x835238u);
    CallAt(c, 0x0029C030, 0x002D872F);
    c.esp = c.esp + 0xCu;
    CallAt(c, 0x002CD020, 0x002D8737);
    W32(0x92BDF0u, 0x0u);
loc_002D8741:
    return Ret(c);
}

// AnimTree_AdvanceTimeIfModel (002D8750): when the entity has a model, its animation time advanced
// (AnimTree_AdvanceTimeForModel) by the argument; else false (in: EAX)
void AnimTree_AdvanceTimeIfModel(X86Context& c) {
    c.eax = R32(c.eax + 0x22Cu);
    if (c.eax == 0) {
        SetLow8(c.eax, 0u);
        return Ret(c);
    }
    c.edx = R32(c.esp + 0x4u);
    Push(c, c.esi);
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.eax);
    c.esi = 0u;
    CallAt(c, 0x002D7F20, 0x002D876C);
    c.esp = c.esp + 0xCu;
    c.esi = Pop(c);
    return Ret(c);
}

// R_RegisterModelFromZone (002D8780): a model registered (R_RegisterModel) from the argument with the zone (0x95F638
// +0x34) and 0x95F6AC into esi; returned (in: ESI)
void R_RegisterModelFromZone(X86Context& c) {
    c.eax = R32(0x95F638u);
    c.ecx = R32(c.eax + 0x34u);
    c.edx = R32(0x95F6ACu);
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.ecx);
    Push(c, c.esi);
    Push(c, c.edx);
    CallAt(c, 0x00241F40, 0x002D879A);
    c.eax = c.esi;
    return Ret(c);
}

// CL_RefreshConfigstringsFor (002D8830): the gamestate's +0x6B4 kept at +0x2C and the config strings refreshed
// (CL_RefreshConfigstrings of 0x964CE0) (in: EAX)
void CL_RefreshConfigstringsFor(X86Context& c) {
    c.ecx = R32(c.eax + 0x6B4u);
    Push(c, 0x964CE0u);
    W32(c.eax + 0x2Cu, c.ecx);
    CallAt(c, 0x002D55D0, 0x002D8843);
    c.ecx = Pop(c);
    return Ret(c);
}

// AnimTree_AdvanceTimeMs (002DF3B0): when the entity has a model, its animation time advanced by the argument in ms
// times 0x83EB4C; else false (in: EAX)
void AnimTree_AdvanceTimeMs(X86Context& c) {
    c.eax = R32(c.eax + 0x22Cu);
    if (c.eax == 0) {
        SetLow8(c.eax, 0u);
        return Ret(c);
    }
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x4u)));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);
    Push(c, c.esi);
    Push(c, c.ecx);
    Push(c, c.ecx);
    W32(c.esp, c.xmm[0].u[0]);
    Push(c, c.eax);
    c.esi = 0u;
    CallAt(c, 0x002D7F20, 0x002DF3DB);
    c.esp = c.esp + 0xCu;
    c.esi = Pop(c);
    return Ret(c);
}

// SV_ConnectLocalClient (002E03A0): the local client's records cleared, its entity set, its channel set up from the
// five address words and its state set (the run-on part follows)
void SV_ConnectLocalClient(X86Context& c) {
    Push(c, c.esi);
    c.esi = R32(0x927E8Cu);
    Push(c, c.edi);
    c.eax = 0u;
    c.ecx = 0x3B0u;
    c.edi = c.esi;
    x86_rep_stos(c, kernel::g_base, 4);
    c.edi = R32(0x95F534u);
    CallAt(c, 0x002DDF10, 0x002E03BE);
    c.eax = R32(0x95F534u);
    c.ecx = R32(c.eax + 0x4u);
    c.eax = R32(c.ecx + 0x224u);
    W32(c.esi + 0x164u, c.eax);
    c.edx = c.esi + 0x690u;
    c.eax = 0u;
    c.edi = c.edx;
    c.ecx = 0x20Cu;
    x86_rep_stos(c, kernel::g_base, 4);
    c.ecx = R32(c.esp + 0xCu);
    c.eax = c.edx + 0x8u;
    W32(c.eax, c.ecx);
    c.ecx = R32(c.esp + 0x10u);
    W32(c.eax + 0x4u, c.ecx);
    c.ecx = R32(c.esp + 0x14u);
    W32(c.eax + 0x8u, c.ecx);
    c.ecx = R32(c.esp + 0x18u);
    W32(c.eax + 0xCu, c.ecx);
    c.ecx = R32(c.esp + 0x1Cu);
    W32(c.eax + 0x10u, c.ecx);
    c.eax = 0u;
    W32(c.edx + 0x1Cu, c.eax);
    W32(c.edx + 0x20u, c.eax);
    c.eax = 0x40u;
    W32(c.edx, 0x1u);
    W32(c.edx + 0x24u, 0x1u);
    CallAt(c, 0x002AF580, 0x002E0427);
    c.edi = Pop(c);
    W32(c.esi, 0x1u);
    W32(c.esi + 0x2Cu, 0xFFFFFFFFu);
    c.esi = Pop(c);
    return Ret(c);
}

// G_SetBoneRotationByTag (002E3840): when the entity (edi) has a model and the tag eax exists (DObj_GetTagIndex),
// its rotation set (G_DObjSetBoneRotation) to the argument; 1, else 0 (in: EDI)
void G_SetBoneRotationByTag(X86Context& c) {
    c.eax = R32(c.edi + 0x22Cu);
    if (c.eax != 0) {
        CallAt(c, 0x0023AEA0, 0x002E384F);
        if (int32_t(c.eax) >= 0) goto loc_002E3856;
    }
    c.eax = 0u;
    return Ret(c);
loc_002E3856:
    Push(c, 0x0u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0xCu);
    Push(c, c.eax);
    Push(c, 0x82EEC0u);
    Push(c, c.edi);
    CallAt(c, 0x002DE420, 0x002E3869);
    c.esp = c.esp + 0x14u;
    c.eax = 0x1u;
    return Ret(c);
}

// G_SetBoneRotationThunk (002E3880): G_DObjSetBoneRotation with eax, ecx, edx and two arguments; returns 1
void G_SetBoneRotationThunk(X86Context& c) {
    Push(c, c.eax);
    c.eax = R32(c.esp + 0xCu);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0xCu);
    Push(c, c.edx);
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x002DE420, 0x002E3892);
    c.esp = c.esp + 0x14u;
    c.eax = 0x1u;
    return Ret(c);
}

// G_SpawnAndLink (002E4540): 0x2DF740 of esi with eax and the argument; when that works 0x2E3F10 of esi and 1
void G_SpawnAndLink(X86Context& c) {
    Push(c, 0x0u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0xCu);
    Push(c, c.esi);
    CallAt(c, 0x002DF740, 0x002E454D);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) {
        return Ret(c);
    }
    Push(c, 0x0u);
    Push(c, c.esi);
    CallAt(c, 0x002E3F10, 0x002E455D);
    c.esp = c.esp + 0x8u;
    c.eax = 0x1u;
    return Ret(c);
}

// G_SetBoneRotationByTag2 (002E6450): when the entity (edi) has a model and the tag eax exists, its rotation set
// (G_DObjSetBoneRotation) from two arguments; 1, else 0 (in: EDI)
void G_SetBoneRotationByTag2(X86Context& c) {
    c.eax = R32(c.edi + 0x22Cu);
    if (c.eax == 0) goto loc_002E6482;
    CallAt(c, 0x0023AEA0, 0x002E645F);
    if (int32_t(c.eax) < 0) goto loc_002E6482;
    c.ecx = R32(c.esp + 0xCu);
    c.edx = R32(c.esp + 0x8u);
    Push(c, c.ecx);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0xCu);
    Push(c, c.edx);
    Push(c, c.eax);
    Push(c, c.edi);
    CallAt(c, 0x002DE420, 0x002E6479);
    c.esp = c.esp + 0x14u;
    c.eax = 0x1u;
    return Ret(c);
loc_002E6482:
    c.eax = 0u;
    return Ret(c);
}

// SV_SightTraceSector (002E9170): SV_SectorSightTrace_r of the trace (eax) from the root sector (0x935664) at
// fraction 0..1 (in: EAX)
void SV_SightTraceSector(X86Context& c) {
    c.ecx = c.eax + 0x10u;
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, 0x3F800000u);
    Push(c, 0x0u);
    Push(c, 0x935664u);
    Push(c, c.eax);
    CallAt(c, 0x002E8350, 0x002E9187);
    c.esp = c.esp + 0x18u;
    return Ret(c);
}

// SV_PointTraceToEntities (002E9190): SV_PointTraceToEntities_r of the trace (eax) from the root sector (0x935664)
// (in: EAX)
void SV_PointTraceToEntities(X86Context& c) {
    c.edx = R32(c.eax + 0x40u);
    c.ecx = c.eax + 0x10u;
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, c.edx);
    Push(c, 0x0u);
    Push(c, 0x935664u);
    Push(c, c.eax);
    CallAt(c, 0x002E84D0, 0x002E91A6);
    c.esp = c.esp + 0x18u;
    return Ret(c);
}

// SV_BoxSightTraceSector (002E91B0): SV_SectorBoxSightTrace_r of the trace (eax) from the root sector (0x935664) at
// fraction 0..1 (in: EAX)
void SV_BoxSightTraceSector(X86Context& c) {
    c.ecx = c.eax + 0x40u;
    Push(c, c.ecx);
    c.edx = c.eax + 0x30u;
    Push(c, c.edx);
    Push(c, 0x3F800000u);
    Push(c, 0x0u);
    Push(c, 0x935664u);
    Push(c, c.eax);
    CallAt(c, 0x002E8650, 0x002E91CA);
    c.esp = c.esp + 0x18u;
    return Ret(c);
}

// SV_ClipMoveToEntities (002E91D0): SV_ClipMoveToEntities_r of the trace (eax) from the root sector (0x935664) (in:
// EAX)
void SV_ClipMoveToEntities(X86Context& c) {
    c.ecx = c.eax + 0x40u;
    Push(c, c.ecx);
    c.ecx = R32(c.eax + 0x70u);
    c.edx = c.eax + 0x30u;
    Push(c, c.edx);
    Push(c, c.ecx);
    Push(c, 0x0u);
    Push(c, 0x935664u);
    Push(c, c.eax);
    CallAt(c, 0x002E88D0, 0x002E91E9);
    c.esp = c.esp + 0x18u;
    return Ret(c);
}

// CL_DrawActiveFrame (002F1D70): CG_DrawActiveFrame with the argument, 0x9606B0 and 0x92BE94
void CL_DrawActiveFrame(X86Context& c) {
    c.eax = R32(0x92BE94u);
    c.ecx = R32(0x9606B0u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x8u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    CallAt(c, 0x0028B340, 0x002F1D89);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// CL_MapLoading (002F2890): the map loading state set: cvars set, the client state cleared, the server name copied
// and the screen updated (the run-on part follows)
void CL_MapLoading(X86Context& c) {
    Push(c, c.ebx);
    Push(c, 0x1u);
    Push(c, 0x82DFEBu);
    c.ebx = 0u;
    Push(c, 0x8344C8u);
    W8(0x95F916u, uint8_t(0x1u));
    W32(0x92BDF4u, c.ebx);
    CallAt(c, 0x0029C030, 0x002F28B1);
    c.eax = R32(0x947704u);
    c.esp = c.esp + 0xCu;
    if (c.eax == c.ebx) goto loc_002F28E1;
    if (R32(c.eax + 0x20u) == c.ebx) goto loc_002F28E1;
    Push(c, 0x1u);
    Push(c, 0x82E058u);
    Push(c, 0x835238u);
    CallAt(c, 0x0029C030, 0x002F28D3);
    c.esp = c.esp + 0xCu;
    CallAt(c, 0x002CD020, 0x002F28DB);
    W32(0x92BDF0u, c.ebx);
loc_002F28E1:
    Push(c, 0x7Fu);
    Push(c, 0x8344BCu);
    Push(c, 0x92BE00u);
    CallAt(c, 0x001EED80, 0x002F28F2);
    c.esp = c.esp + 0xCu;
    W8(0x92BE7Fu, uint8_t((c.ebx & 0xFF)));
    W32(0x92BDF0u, 0x1u);
    CallAt(c, 0x002F1E60, 0x002F290A);
    c.ebx = R32(0x95F4C4u);
    CallAt(c, 0x002C8D60, 0x002F2915);
    c.eax = R32(0x95F4C4u);
    Push(c, c.eax);
    CallAt(c, 0x002C8C20, 0x002F2920);
    c.ebx = Pop(c);
    return Ret(c);
}

// CL_FinishLoading (002F2AD0): the hunk users started (CL_StartHunkUsers), the cvar 0x835238 set to 0x82E098, the
// screen updated (SCR_UpdateScreen) and the cvar 0x82CA00 set
void CL_FinishLoading(X86Context& c) {
    CallAt(c, 0x002F0A50, 0x002F2AD5);
    Push(c, 0x1u);
    Push(c, 0x82E098u);
    Push(c, 0x835238u);
    CallAt(c, 0x0029C030, 0x002F2AE6);
    CallAt(c, 0x002F1E60, 0x002F2AEB);
    Push(c, 0x1u);
    Push(c, 0x82E058u);
    Push(c, 0x82CA00u);
    CallAt(c, 0x0029C030, 0x002F2AFC);
    c.esp = c.esp + 0x18u;
    return Ret(c);
}

// CL_ConnectFromInfo (002F2CE0): a server info record (esi): its name copied (0x1EED80), the record cleared
// (Com_Memset), 0x95F514 cleared and the connect started (0x2F2B80) (in: ESI)
void CL_ConnectFromInfo(X86Context& c) {
    c.esp = c.esp - 0x80u;
    Push(c, c.edi);
    c.edi = R32(c.esi);
    Push(c, 0x7Fu);
    c.eax = c.esi + 0x4u;
    Push(c, c.eax);
    c.ecx = c.esp + 0xCu;
    Push(c, c.ecx);
    CallAt(c, 0x001EED80, 0x002F2CF9);
    Push(c, 0x8Cu);
    Push(c, 0x0u);
    Push(c, c.esi);
    W8(c.esp + 0x9Bu, uint8_t(0x0u));
    CallAt(c, 0x002971A0, 0x002F2D0E);
    c.edx = c.esp + 0x1Cu;
    Push(c, c.edi);
    Push(c, c.edx);
    W32(0x95F514u, 0x0u);
    CallAt(c, 0x002F2B80, 0x002F2D23);
    c.esp = c.esp + 0x20u;
    c.edi = Pop(c);
    c.esp = c.esp + 0x80u;
    return Ret(c);
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002A2290) { decomp::FS_FileOpens(ctx); }
DECOMP_FUNC(002A2420) { decomp::Cvar_InitWithExtra(ctx); }
DECOMP_FUNC(002A2940) { decomp::AngleVectors2D(ctx); }
DECOMP_FUNC(002A4660) { decomp::FX_InitEmitter(ctx); }
DECOMP_FUNC(002A6D30) { decomp::FXCmd_SetName(ctx); }
DECOMP_FUNC(002A7F30) { decomp::FX_SetField30(ctx); }
DECOMP_FUNC(002A7F60) { decomp::FX_ClearField3C(ctx); }
DECOMP_FUNC(002A8170) { decomp::Res_ClearBody(ctx); }
DECOMP_FUNC(002A81A0) { decomp::Com_GetField04_2A81A0(ctx); }
DECOMP_FUNC(002A81B0) { decomp::Com_SetSlot04(ctx); }
DECOMP_FUNC(002A81E0) { decomp::Com_CopyRecord30(ctx); }
DECOMP_FUNC(002A8290) { decomp::Snd_IsAliasDefault(ctx); }
DECOMP_FUNC(002A8320) { decomp::Com_ReturnOneFloat(ctx); }
DECOMP_FUNC(002A8390) { decomp::Com_GetField08_2A8390(ctx); }
DECOMP_FUNC(002A83A0) { decomp::Com_ReturnZero_2A83A0(ctx); }
DECOMP_FUNC(002A83E0) { decomp::Com_IncGlobal8D508C(ctx); }
DECOMP_FUNC(002A86D0) { decomp::Com_SetGlobal964CD0(ctx); }
DECOMP_FUNC(002A8730) { decomp::CG_VMCallIfActive(ctx); }
DECOMP_FUNC(002A8770) { decomp::CG_ReturnZero_2A8770(ctx); }
DECOMP_FUNC(002A8780) { decomp::CG_ReturnZero_2A8780(ctx); }
DECOMP_FUNC(002A8790) { decomp::SV_GetClientView(ctx); }
DECOMP_FUNC(002A87E0) { decomp::CG_ReturnOne_2A87E0(ctx); }
DECOMP_FUNC(002A87F0) { decomp::CG_ReturnOne_2A87F0(ctx); }
DECOMP_FUNC(002A8800) { decomp::SV_SendClientView(ctx); }
DECOMP_FUNC(002A8B30) { decomp::Com_IsAsianLanguage(ctx); }
DECOMP_FUNC(002A8CB0) { decomp::Com_ClearField0C(ctx); }
DECOMP_FUNC(002A8CC0) { decomp::Com_GetSlot10(ctx); }
DECOMP_FUNC(002A8D00) { decomp::Com_GetSlot04_2A8D00(ctx); }
DECOMP_FUNC(002A8D20) { decomp::Com_GetSlot04_2A8D20(ctx); }
DECOMP_FUNC(002A8DF0) { decomp::Snd_SetFadeTarget(ctx); }
DECOMP_FUNC(002A9B20) { decomp::Com_GetGlobal9355D4(ctx); }
DECOMP_FUNC(002A9F80) { decomp::Com_ClearShort46(ctx); }
DECOMP_FUNC(002AA070) { decomp::Com_ClearSlot08(ctx); }
DECOMP_FUNC(002AA0D0) { decomp::BadPlace_ClearAll(ctx); }
DECOMP_FUNC(002AA130) { decomp::Com_Thunk_1FB470(ctx); }
DECOMP_FUNC(002AA140) { decomp::Com_ReturnZero_2AA140(ctx); }
DECOMP_FUNC(002AA180) { decomp::Net_StoreLoopbackPacket(ctx); }
DECOMP_FUNC(002AA430) { decomp::Netchan_Setup(ctx); }
DECOMP_FUNC(002AA750) { decomp::Msg_WriteData(ctx); }
DECOMP_FUNC(002AA7F0) { decomp::Msg_ClearField10(ctx); }
DECOMP_FUNC(002AA810) { decomp::Msg_Init(ctx); }
DECOMP_FUNC(002AB350) { decomp::CL_SetGlobal92BDF4(ctx); }
DECOMP_FUNC(002AB360) { decomp::CL_GetGlobal92BDF4(ctx); }
DECOMP_FUNC(002AB370) { decomp::Com_ClearFirstByte(ctx); }
DECOMP_FUNC(002AB380) { decomp::CL_CopyGameState28_2AB380(ctx); }
DECOMP_FUNC(002AB3C0) { decomp::CL_SetUIStarted(ctx); }
DECOMP_FUNC(002AB900) { decomp::CL_SetGlobal92BDF8(ctx); }
DECOMP_FUNC(002AB910) { decomp::CL_SetGlobal92BDFC(ctx); }
DECOMP_FUNC(002AB920) { decomp::UI_VMGetString(ctx); }
DECOMP_FUNC(002ABAA0) { decomp::Key_SetOverstrikeMode(ctx); }
DECOMP_FUNC(002ABAB0) { decomp::Key_GetOverstrikeMode(ctx); }
DECOMP_FUNC(002ABAC0) { decomp::CL_ReturnZero_2ABAC0(ctx); }
DECOMP_FUNC(002ABAF0) { decomp::IN_ClearKeyButtons(ctx); }
DECOMP_FUNC(002AC120) { decomp::UI_VMCall13(ctx); }
DECOMP_FUNC(002AC140) { decomp::UI_VMCall10(ctx); }
DECOMP_FUNC(002AC150) { decomp::UI_VMCall0F(ctx); }
DECOMP_FUNC(002AC160) { decomp::UI_VMCall0E(ctx); }
DECOMP_FUNC(002AC170) { decomp::UI_VMCall0D(ctx); }
DECOMP_FUNC(002AC1E0) { decomp::UI_VMCall02IfLoaded(ctx); }
DECOMP_FUNC(002AC490) { decomp::CL_SetGlobal961770(ctx); }
DECOMP_FUNC(002AC5B0) { decomp::CG_VMCall14(ctx); }
DECOMP_FUNC(002AC620) { decomp::CL_GetGlobal9622AC(ctx); }
DECOMP_FUNC(002AC680) { decomp::CL_CopyGameState28_2AC680(ctx); }
DECOMP_FUNC(002AC7D0) { decomp::CL_ReturnOne_2AC7D0(ctx); }
DECOMP_FUNC(002ACB30) { decomp::CG_GetWeaponSlotName(ctx); }
DECOMP_FUNC(002ACB70) { decomp::CL_GetTable928368(ctx); }
DECOMP_FUNC(002ACB80) { decomp::CL_GetTable935128(ctx); }
DECOMP_FUNC(002ACB90) { decomp::BG_GetSharedAmmoCap(ctx); }
DECOMP_FUNC(002ACBA0) { decomp::CL_GetTable935338(ctx); }
DECOMP_FUNC(002ACBB0) { decomp::CL_GetGlobal929B14(ctx); }
DECOMP_FUNC(002ACBC0) { decomp::BG_GetMaxAmmo(ctx); }
DECOMP_FUNC(002ACBD0) { decomp::CL_GetGlobal92F5EC(ctx); }
DECOMP_FUNC(002ACBE0) { decomp::CL_GetGlobal95F4D4(ctx); }
DECOMP_FUNC(002ACBF0) { decomp::CL_GetFirstWord_2ACBF0(ctx); }
DECOMP_FUNC(002AD420) { decomp::CL_GetTable8D237C(ctx); }
DECOMP_FUNC(002ADC10) { decomp::S_ClearVoiceAttenuationThunk(ctx); }
DECOMP_FUNC(002ADC20) { decomp::Snd_SetVoiceVolumeScaleThunk(ctx); }
DECOMP_FUNC(002ADC30) { decomp::Snd_IsReady(ctx); }
DECOMP_FUNC(002ADC70) { decomp::Snd_SetMasterVolumeClamped(ctx); }
DECOMP_FUNC(002ADCD0) { decomp::SndVoice_GetPosition(ctx); }
DECOMP_FUNC(002ADD00) { decomp::SndVoice_GetPaused(ctx); }
DECOMP_FUNC(002ADD10) { decomp::SndVoice_IsPlaying(ctx); }
DECOMP_FUNC(002ADD80) { decomp::SndVoice_StopHandle(ctx); }
DECOMP_FUNC(002ADD90) { decomp::SndVoice_ResumeHandle(ctx); }
DECOMP_FUNC(002ADDB0) { decomp::SndVoice_PauseHandle(ctx); }
DECOMP_FUNC(002ADDD0) { decomp::SndVoice_PlayHandle(ctx); }
DECOMP_FUNC(002ADDE0) { decomp::SndVoice_SetDistances(ctx); }
DECOMP_FUNC(002ADE30) { decomp::SndVoice_SetVolume(ctx); }
DECOMP_FUNC(002ADE60) { decomp::SndVoice_GetLength(ctx); }
DECOMP_FUNC(002ADE80) { decomp::SndVoice_GetParamFloat(ctx); }
DECOMP_FUNC(002ADEE0) { decomp::SndVoice_GetSoundHandle(ctx); }
DECOMP_FUNC(002ADF00) { decomp::Snd_ReturnZeroFloat(ctx); }
DECOMP_FUNC(002ADF10) { decomp::Snd_GetCountFloat(ctx); }
DECOMP_FUNC(002ADF20) { decomp::S_FindSoundByHashThunk(ctx); }
DECOMP_FUNC(002AE160) { decomp::Snd_FindAliasByName(ctx); }
DECOMP_FUNC(002AE1E0) { decomp::Vec3_NormalizeX87(ctx); }
DECOMP_FUNC(002AE240) { decomp::Vec2_NormalizeX87(ctx); }
DECOMP_FUNC(002AE280) { decomp::Noise_Perlin1D(ctx); }
DECOMP_FUNC(002AE320) { decomp::Vec4_LengthX87(ctx); }
DECOMP_FUNC(002AE5A0) { decomp::Vec4_NormalizeX87(ctx); }
DECOMP_FUNC(002AE8B0) { decomp::Res_Destruct_2AE8B0(ctx); }
DECOMP_FUNC(002AEA60) { decomp::Scr_ReadStringTable(ctx); }
DECOMP_FUNC(002AEAA0) { decomp::Com_GetField224(ctx); }
DECOMP_FUNC(002AEB20) { decomp::Res_Destruct_2AEB20(ctx); }
DECOMP_FUNC(002AEB30) { decomp::Res_Construct_2AEB30(ctx); }
DECOMP_FUNC(002AEF90) { decomp::Com_GetFirstWord_2AEF90(ctx); }
DECOMP_FUNC(002AF6A0) { decomp::Com_DupBlock_2AF6A0(ctx); }
DECOMP_FUNC(002AF710) { decomp::Com_ReplaceBuffer(ctx); }
DECOMP_FUNC(002AF7F0) { decomp::FS_FreeCounted(ctx); }
DECOMP_FUNC(002AFB70) { decomp::CM_ResDestruct(ctx); }
DECOMP_FUNC(002AFC80) { decomp::Res_Destruct_2AFC80(ctx); }
DECOMP_FUNC(002AFD60) { decomp::Math_OneMinusSqrtOneMinus(ctx); }
DECOMP_FUNC(002B1140) { decomp::Path_ResetFlags(ctx); }
DECOMP_FUNC(002B12E0) { decomp::Com_FreeTable929C34(ctx); }
DECOMP_FUNC(002B1330) { decomp::Net_StoreLoopbackPacket2(ctx); }
DECOMP_FUNC(002B2700) { decomp::FreeWinding(ctx); }
DECOMP_FUNC(002B2740) { decomp::Com_AllocCounted(ctx); }
DECOMP_FUNC(002B2820) { decomp::CM_FreeHunk(ctx); }
DECOMP_FUNC(002B2E40) { decomp::Netchan_ProcessThunk(ctx); }
DECOMP_FUNC(002B2E50) { decomp::Netchan_SendByte3(ctx); }
DECOMP_FUNC(002B4960) { decomp::Com_DupBlock_2B4960(ctx); }
DECOMP_FUNC(002B6F60) { decomp::G_AddNotifyByName(ctx); }
DECOMP_FUNC(002B81C0) { decomp::Netchan_ProcessClient(ctx); }
DECOMP_FUNC(002B81D0) { decomp::Netchan_SendClientByte8(ctx); }
DECOMP_FUNC(002B8670) { decomp::CG_VMConsoleCommand(ctx); }
DECOMP_FUNC(002B8980) { decomp::Zone_FindAssetByNameThunk(ctx); }
DECOMP_FUNC(002B89D0) { decomp::Res_DestructWithCommand_2B89D0(ctx); }
DECOMP_FUNC(002B9030) { decomp::Q_stricmpFull(ctx); }
DECOMP_FUNC(002BB7F0) { decomp::Cvar_SetStringSlot(ctx); }
DECOMP_FUNC(002BB930) { decomp::Cmd_AddCommandNull(ctx); }
DECOMP_FUNC(002BB940) { decomp::SV_SendPlayerHealthPart(ctx); }
DECOMP_FUNC(002BC720) { decomp::G_GetWeaponAmmoSum(ctx); }
DECOMP_FUNC(002BC970) { decomp::SV_ClearGlobals(ctx); }
DECOMP_FUNC(002BCD10) { decomp::Vec3_ProjectPlaneScaled(ctx); }
DECOMP_FUNC(002BD110) { decomp::SndVoice_HandleValid(ctx); }
DECOMP_FUNC(002BD2F0) { decomp::Snd_InitParams(ctx); }
DECOMP_FUNC(002BD320) { decomp::Vec3_PlaneFromPoints(ctx); }
DECOMP_FUNC(002BD460) { decomp::SndVoice_SetVelocityHandle(ctx); }
DECOMP_FUNC(002BD4A0) { decomp::SndVoice_SetOriginHandle(ctx); }
DECOMP_FUNC(002BD9C0) { decomp::Scr_NotifyEntityOfSound(ctx); }
DECOMP_FUNC(002BDA00) { decomp::Snd_InitVoiceRecord(ctx); }
DECOMP_FUNC(002BE270) { decomp::CG_StampEntityTime_2BE270(ctx); }
DECOMP_FUNC(002BE290) { decomp::Scr_LinkWaitNode(ctx); }
DECOMP_FUNC(002BE4D0) { decomp::G_FreeEntityExtra(ctx); }
DECOMP_FUNC(002BE500) { decomp::G_UpdateEntityLODThunk(ctx); }
DECOMP_FUNC(002BE590) { decomp::CG_SetEntityByteEE(ctx); }
DECOMP_FUNC(002BE710) { decomp::AnimTree_MarkSyncAll(ctx); }
DECOMP_FUNC(002BFCB0) { decomp::Netchan_SendClientByte8Time(ctx); }
DECOMP_FUNC(002BFCF0) { decomp::CG_StampEntityTime_2BFCF0(ctx); }
DECOMP_FUNC(002BFF00) { decomp::CG_VMDrawFrame(ctx); }
DECOMP_FUNC(002BFF30) { decomp::G_GetEntityBounds(ctx); }
DECOMP_FUNC(002C02A0) { decomp::Zone_FindHashValue(ctx); }
DECOMP_FUNC(002C02D0) { decomp::Com_UpdateAsianLanguage(ctx); }
DECOMP_FUNC(002C03E0) { decomp::SceneFX_Init(ctx); }
DECOMP_FUNC(002C0C10) { decomp::Model_RelocatePointers(ctx); }
DECOMP_FUNC(002C3690) { decomp::Scr_NotifyPlayer_837560(ctx); }
DECOMP_FUNC(002C36B0) { decomp::Scr_NotifyPlayer_837570(ctx); }
DECOMP_FUNC(002C36D0) { decomp::SoundBank_Construct(ctx); }
DECOMP_FUNC(002C3920) { decomp::CG_GetEntityLerp(ctx); }
DECOMP_FUNC(002C3A90) { decomp::AnimData_GetLooping(ctx); }
DECOMP_FUNC(002C4290) { decomp::AnimData_GetName(ctx); }
DECOMP_FUNC(002C42D0) { decomp::AnimData_GetRate(ctx); }
DECOMP_FUNC(002C5130) { decomp::Com_Thunk_2C00B0(ctx); }
DECOMP_FUNC(002C5B80) { decomp::Loc_GetStringIfSet(ctx); }
DECOMP_FUNC(002C6110) { decomp::Actor_RevokeOtherNodeClaim(ctx); }
DECOMP_FUNC(002C7540) { decomp::CM_PointLeafnumFromRoot(ctx); }
DECOMP_FUNC(002C7790) { decomp::Cmd_AddMapCommands(ctx); }
DECOMP_FUNC(002C7E50) { decomp::Cvar_SetLoadingState(ctx); }
DECOMP_FUNC(002C7E90) { decomp::Com_PrintLocalized(ctx); }
DECOMP_FUNC(002C8E10) { decomp::S_StopChannelByHandle(ctx); }
DECOMP_FUNC(002C8E60) { decomp::S_StopChannelThunk(ctx); }
DECOMP_FUNC(002C8E70) { decomp::S_PlaySoundByHash(ctx); }
DECOMP_FUNC(002C97C0) { decomp::G_ModelIndex(ctx); }
DECOMP_FUNC(002C97E0) { decomp::G_SoundIndex(ctx); }
DECOMP_FUNC(002C9800) { decomp::G_ShaderIndex(ctx); }
DECOMP_FUNC(002C9830) { decomp::G_EffectIndex(ctx); }
DECOMP_FUNC(002C9860) { decomp::G_LocStringIndex(ctx); }
DECOMP_FUNC(002C9A80) { decomp::AnimTree_ClearNode(ctx); }
DECOMP_FUNC(002C9B00) { decomp::AnimTree_ClearGoalWeightAt(ctx); }
DECOMP_FUNC(002C9DC0) { decomp::Cbuf_AddText_832B98(ctx); }
DECOMP_FUNC(002C9DD0) { decomp::Cbuf_AddText_832BB8(ctx); }
DECOMP_FUNC(002CA180) { decomp::DObj_DebugDrawIfModel(ctx); }
DECOMP_FUNC(002CA2E0) { decomp::SV_ClientEnterWorld(ctx); }
DECOMP_FUNC(002CA9B0) { decomp::Loc_ClearStringsThunk(ctx); }
DECOMP_FUNC(002CA9C0) { decomp::Scr_ClearStringSets_CA9C0(ctx); }
DECOMP_FUNC(002CA9D0) { decomp::Scr_ClearStringSets_CA9D0(ctx); }
DECOMP_FUNC(002CABC0) { decomp::Path_FinishLoad(ctx); }
DECOMP_FUNC(002CC3C0) { decomp::CM_QuadTreeTraceLeafs(ctx); }
DECOMP_FUNC(002CEDA0) { decomp::AnimTree_QueueClear987874(ctx); }
DECOMP_FUNC(002CEDC0) { decomp::AnimTree_QueueClear987070(ctx); }
DECOMP_FUNC(002CF4E0) { decomp::AnimTree_SetGoalWeightAlone(ctx); }
DECOMP_FUNC(002CF880) { decomp::AnimTree_BlendIfModel(ctx); }
DECOMP_FUNC(002CF8A0) { decomp::DObj_EnsureSkeleton_2CF8A0(ctx); }
DECOMP_FUNC(002CF8E0) { decomp::DObj_EnsureSkeleton_2CF8E0(ctx); }
DECOMP_FUNC(002D5780) { decomp::CL_Disconnected(ctx); }
DECOMP_FUNC(002D5870) { decomp::CL_SendCommands(ctx); }
DECOMP_FUNC(002D5970) { decomp::DObj_EnsureSkeleton_2D5970(ctx); }
DECOMP_FUNC(002D59B0) { decomp::DObj_EnsureSkeleton_2D59B0(ctx); }
DECOMP_FUNC(002D5AA0) { decomp::CL_CopyPlayerState(ctx); }
DECOMP_FUNC(002D5AD0) { decomp::CL_ApplyPredictedState(ctx); }
DECOMP_FUNC(002D67A0) { decomp::G_GetTagMatrix(ctx); }
DECOMP_FUNC(002D86B0) { decomp::SV_ShutdownServer(ctx); }
DECOMP_FUNC(002D8750) { decomp::AnimTree_AdvanceTimeIfModel(ctx); }
DECOMP_FUNC(002D8780) { decomp::R_RegisterModelFromZone(ctx); }
DECOMP_FUNC(002D8830) { decomp::CL_RefreshConfigstringsFor(ctx); }
DECOMP_FUNC(002DF3B0) { decomp::AnimTree_AdvanceTimeMs(ctx); }
DECOMP_FUNC(002E03A0) { decomp::SV_ConnectLocalClient(ctx); }
DECOMP_FUNC(002E3840) { decomp::G_SetBoneRotationByTag(ctx); }
DECOMP_FUNC(002E3880) { decomp::G_SetBoneRotationThunk(ctx); }
DECOMP_FUNC(002E4540) { decomp::G_SpawnAndLink(ctx); }
DECOMP_FUNC(002E6450) { decomp::G_SetBoneRotationByTag2(ctx); }
DECOMP_FUNC(002E9170) { decomp::SV_SightTraceSector(ctx); }
DECOMP_FUNC(002E9190) { decomp::SV_PointTraceToEntities(ctx); }
DECOMP_FUNC(002E91B0) { decomp::SV_BoxSightTraceSector(ctx); }
DECOMP_FUNC(002E91D0) { decomp::SV_ClipMoveToEntities(ctx); }
DECOMP_FUNC(002F1D70) { decomp::CL_DrawActiveFrame(ctx); }
DECOMP_FUNC(002F2890) { decomp::CL_MapLoading(ctx); }
DECOMP_FUNC(002F2AD0) { decomp::CL_FinishLoading(ctx); }
DECOMP_FUNC(002F2CE0) { decomp::CL_ConnectFromInfo(ctx); }
