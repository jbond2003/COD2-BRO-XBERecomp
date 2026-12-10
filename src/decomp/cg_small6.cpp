// Small client game (HUD, view, local entities, events) and stream helpers in 0x270000-0x28BFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/cg_small6.h, autotest.py) and in play.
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

// CG_PlayerRespawned (002726B0): the player of a handle (checked against its serial): its view copied back, the
// camera from 0x927E8C, the time kept, the client reset (0x271C30), and the head entity updated or the held entity
// freed
void CG_PlayerRespawned(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);
    c.eax = c.ecx;
    Push(c, c.ebx);
    c.eax = c.eax & 0xFFFu;
    c.ebx = 0u;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002726DA;
    c.edx = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_002726DA;
    c.ebx = R32(c.eax * 8 + 0x97A968u);
loc_002726DA:
    c.eax = R32(c.ebx + 0x23Cu);
    Push(c, c.esi);
    Push(c, c.edi);
    c.esi = c.eax + 0x524u;
    c.edi = c.eax + 0x550u;
    c.ecx = 0xBu;
    x86_rep_movs(c, kernel::g_base, 4);
    c.esi = R32(0x927E8Cu);
    c.edi = R32(c.ebx + 0x23Cu);
    c.esi = c.esi + 0x30u;
    c.edi = c.edi + 0x524u;
    c.ecx = 0xBu;
    x86_rep_movs(c, kernel::g_base, 4);
    c.eax = R32(c.ebx + 0x23Cu);
    c.ecx = R32(0x98540Cu);
    Push(c, c.ebx);
    W32(c.eax + 0x590u, c.ecx);
    CallAt(c, 0x00271C30, 0x00272729);
    c.edx = R32(c.ebx + 0x23Cu);
    LoadSS(c, 0, R32(c.edx + 0x4Cu));
    c.esp = c.esp + 0x4u;
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    if (EvenParity(ua & ub)) {
        c.eax = c.ebx;
        c.ebx = Pop(c);
        return Jump(c, 0x0025B530);
    }
    c.edx = c.ebx;
    c.ebx = Pop(c);
    return Jump(c, 0x0024D320);
}

// CG_ReturnOne_275790 (00275790): returns 1
void CG_ReturnOne_275790(X86Context& c) {
    c.eax = 0x1u;
    return Ret(c);
}

// CG_SetGlobal8DA6D0 (00275870): eax stored at 0x8DA6D0 (in: EAX)
void CG_SetGlobal8DA6D0(X86Context& c) {
    W32(0x8DA6D0u, c.eax);
    return Ret(c);
}

// CG_ReturnOne_275970 (00275970): returns 1
void CG_ReturnOne_275970(X86Context& c) {
    c.eax = 0x1u;
    return Ret(c);
}

// CG_ReturnZero_2759A0 (002759A0): returns 0
void CG_ReturnZero_2759A0(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// CG_ReturnZero_2759C0 (002759C0): returns 0
void CG_ReturnZero_2759C0(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// CG_ReturnZero_2759D0 (002759D0): returns 0
void CG_ReturnZero_2759D0(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// CG_ReturnZero_275A10 (00275A10): returns 0
void CG_ReturnZero_275A10(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// CG_ReturnZero_275A20 (00275A20): returns 0
void CG_ReturnZero_275A20(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// CG_CompareByDistance (00275AB0): a sort compare of two entries by their float +0x6C (0x83EBB4 read as 0): -1, 1 or
// 0
void CG_CompareByDistance(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    c.ecx = R32(c.eax);
    c.edx = R32(c.esp + 0x8u);
    c.eax = R32(c.edx);
    LoadSS(c, 0, R32(c.ecx + 0x6Cu));
    LoadSS(c, 3, R32(0x83EBB4u));
    LoadSS(c, 1, R32(c.eax + 0x6Cu));
    c.xmm[2] = X86Xmm{};
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {
        c.xmm[0] = c.xmm[2];
    }
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[3].f[0]));
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {
        c.xmm[1] = c.xmm[2];
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {
        c.eax = 0xFFFFFFFFu;
        return Ret(c);
    }
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {
        c.eax = 0x1u;
        return Ret(c);
    }
    c.eax = 0u;
    return Ret(c);
}

// CG_ScaleTowards (00276AB0): a value moved from xmm3 towards xmm0 by the frame time (0x972534 times 0x83EB4C) and
// the argument, kept when the step overshoots the gap (x87 compare against 0x83EB88) (in: XMM0, XMM3)
void CG_ScaleTowards(X86Context& c) {
    double da = 0, db = 0;
    Push(c, c.ecx);
    c.xmm[1].f[0] = float(int32_t(R32(0x972534u)));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EB4Cu);
    c.xmm[2] = c.xmm[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];
    W32(c.esp, c.xmm[2].u[0]);
    x87_push(c, double(F(c.esp)));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x8u);
    { ST(c, 0) = std::fabs(ST(c, 0)); }
    x87_push(c, double(F(0x83EB88u)));
    W32(c.esp + 0x8u, c.xmm[1].u[0]);
    { double v = ST(c, 1); x87_push(c, v); }
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);
    { ST(c, 0) = ST(c, 0); x87_pop(c); }
    if (da > db) {
        x87_push(c, double(F(c.esp + 0x8u)));
        { ST(c, 0) = std::fabs(ST(c, 0)); }
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);
        { ST(c, 0) = ST(c, 0); x87_pop(c); }
        if (da > db) goto loc_00276B07;
        c.xmm[0] = c.xmm[1];
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];
        c.ecx = Pop(c);
        return Ret(c);
    }
    { ST(c, 0) = ST(c, 0); x87_pop(c); }
loc_00276B07:
    c.ecx = Pop(c);
    return Ret(c);
}

// Z_FreeThunk_278EA0 (00278EA0): Z_Free of eax
void Z_FreeThunk_278EA0(X86Context& c) {
    Push(c, c.eax);
    CallAt(c, 0x000428D0, 0x00278EA6);
    c.ecx = Pop(c);
    return Ret(c);
}

// Mem_AllocZeroed_278EB0 (00278EB0): edi bytes allocated (0x42C10) and zeroed (Com_Memset); returned
void Mem_AllocZeroed_278EB0(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    CallAt(c, 0x00042C10, 0x00278EB7);
    Push(c, c.edi);
    c.esi = c.eax;
    Push(c, 0x0u);
    Push(c, c.esi);
    CallAt(c, 0x002971A0, 0x00278EC2);
    c.esp = c.esp + 0x10u;
    c.eax = c.esi;
    c.esi = Pop(c);
    return Ret(c);
}

// CG_ClearFirstWord_2794F0 (002794F0): the word at eax cleared (in: EAX)
void CG_ClearFirstWord_2794F0(X86Context& c) {
    W32(c.eax, 0x0u);
    return Ret(c);
}

// CG_SelectWeaponSlot (0027C0F0): when allowed (0x971AA8, no blocking flags, the switch delay past), the time set in
// a cvar and the weapon of slot esi (1..6) selected when the player has it (CG_HasWeapon, CG_SelectWeapon) (in: EAX)
void CG_SelectWeaponSlot(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(0x971AA8u);
    if (c.eax == 0) goto loc_0027C16C;
    c.eax = R32(0x97257Cu);
    if ((((c.eax >> 8) & 0xFF) & 0x40u) != 0) goto loc_0027C16C;
    if ((R32(0x972610u) & 0x106000u) != 0) goto loc_0027C16C;
    c.eax = R32(0x97253Cu);
    c.edx = R32(0x94C23Cu);
    c.ecx = c.eax;
    c.ecx = c.ecx - c.edx;
    if (int32_t(c.ecx) < int32_t(R32(0x94ABB4u))) goto loc_0027C16C;
    Push(c, c.eax);
    Push(c, 0x82DED4u);
    CallAt(c, 0x002A93D0, 0x0027C134);
    Push(c, 0x94C230u);
    CallAt(c, 0x0029FE40, 0x0027C13E);
    c.esp = c.esp + 0xCu;
    if (int32_t(c.esi) <= 0) goto loc_0027C16C;
    if (int32_t(c.esi) >= int32_t(0x7u)) goto loc_0027C16C;
    c.esi = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi + 0x972948u)))));
    if (c.esi == 0) goto loc_0027C16C;
    c.edx = c.esi;
    CallAt(c, 0x00276900, 0x0027C15C);
    if (c.eax == 0) goto loc_0027C16C;
    CallAt(c, 0x002CDE20, 0x0027C165);
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);
    c.esi = Pop(c);
    return Ret(c);
loc_0027C16C:
    SetLow8(c.eax, 0u);
    c.esi = Pop(c);
    return Ret(c);
}

// CG_TextWidth (0027CCE0): a text's width: its character count times its fixed width (+0x2C), or measured
// (RE_TextWidth) when that is 0 (in: ESI)
void CG_TextWidth(X86Context& c) {
    LoadSS(c, 0, R32(c.esi + 0x2Cu));
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {
        CallAt(c, 0x002C0120, 0x0027CCF7);
        c.xmm[0].f[0] = float(int32_t(c.eax));
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x2Cu);
        return Ret(c);
    }
    c.eax = R32(c.esi + 0x24u);
    c.ecx = R32(c.esi + 0x20u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x0023FC70, 0x0027CD13);
    c.esp = c.esp + 0x14u;
    c.xmm[0].f[0] = float(int32_t(c.eax));
    return Ret(c);
}

// CG_EnsureSkeleton (0027F8A0): when the model (esi) has no skeleton (+0x20) one is allocated and made
// (Z_MallocDebug, DObj_CreateSkeleton) (in: ESI)
void CG_EnsureSkeleton(X86Context& c) {
    c.eax = R32(c.esi + 0x20u);
    if (c.eax == 0) {
        c.eax = uint32_t(R8(c.esi + 0x2Fu));
        Push(c, 0x21Cu);
        c.eax = c.eax << 6u;
        Push(c, 0x835354u);
        c.eax = c.eax + 0x30u;
        Push(c, 0x83534Cu);
        Push(c, c.eax);
        CallAt(c, 0x00042C20, 0x0027F8C6);
        Push(c, c.eax);
        Push(c, c.esi);
        CallAt(c, 0x00240C00, 0x0027F8CD);
        c.esp = c.esp + 0x18u;
    }
    return Ret(c);
}

// CG_ShakeCameraPart (0028A6B0): the run-on part of an explosion event: the camera shaken (CG_StartShakeCamera) with
// the event's values, then its frame popped (in: ESI)
void CG_ShakeCameraPart(X86Context& c) {
    c.eax = R32(c.esi + 0x94u);
    c.ecx = R32(c.esi + 0xA0u);
    LoadSS(c, 0, R32(c.esi + 0x90u));
    Push(c, c.eax);
    c.eax = c.esi + 0x140u;
    Push(c, c.ecx);
    CallAt(c, 0x0027FE10, 0x0028A6D1);
    c.esp = c.esp + 0x8u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// CG_PredictPlayerStateThunk (0028B330): a jump to CG_PredictPlayerState
void CG_PredictPlayerStateThunk(X86Context& c) {
    return Jump(c, 0x0028ACC0);
}

// Stream_SetField1C0 (0028BBF0): ecx stored at eax+0x1C0 (in: EAX, ECX)
void Stream_SetField1C0(X86Context& c) {
    W32(c.eax + 0x1C0u, c.ecx);
    return Ret(c);
}

// Stream_Thunk_CA690 (0028BC00): a jump to 0xCA690
void Stream_Thunk_CA690(X86Context& c) {
    return Jump(c, 0x000CA690);
}

// Stream_ClearField18 (0028BDA0): the word at eax+0x18 cleared (in: EAX)
void Stream_ClearField18(X86Context& c) {
    W32(c.eax + 0x18u, 0x0u);
    return Ret(c);
}

// Stream_ClearSlot5C (0028BDF0): the word at eax+0x5C + ecx*4 cleared (in: EAX, ECX)
void Stream_ClearSlot5C(X86Context& c) {
    W32(c.eax + c.ecx * 4 + 0x5Cu, 0x0u);
    return Ret(c);
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002726B0) { decomp::CG_PlayerRespawned(ctx); }
DECOMP_FUNC(00275790) { decomp::CG_ReturnOne_275790(ctx); }
DECOMP_FUNC(00275870) { decomp::CG_SetGlobal8DA6D0(ctx); }
DECOMP_FUNC(00275970) { decomp::CG_ReturnOne_275970(ctx); }
DECOMP_FUNC(002759A0) { decomp::CG_ReturnZero_2759A0(ctx); }
DECOMP_FUNC(002759C0) { decomp::CG_ReturnZero_2759C0(ctx); }
DECOMP_FUNC(002759D0) { decomp::CG_ReturnZero_2759D0(ctx); }
DECOMP_FUNC(00275A10) { decomp::CG_ReturnZero_275A10(ctx); }
DECOMP_FUNC(00275A20) { decomp::CG_ReturnZero_275A20(ctx); }
DECOMP_FUNC(00275AB0) { decomp::CG_CompareByDistance(ctx); }
DECOMP_FUNC(00276AB0) { decomp::CG_ScaleTowards(ctx); }
DECOMP_FUNC(00278EA0) { decomp::Z_FreeThunk_278EA0(ctx); }
DECOMP_FUNC(00278EB0) { decomp::Mem_AllocZeroed_278EB0(ctx); }
DECOMP_FUNC(002794F0) { decomp::CG_ClearFirstWord_2794F0(ctx); }
DECOMP_FUNC(0027C0F0) { decomp::CG_SelectWeaponSlot(ctx); }
DECOMP_FUNC(0027CCE0) { decomp::CG_TextWidth(ctx); }
DECOMP_FUNC(0027F8A0) { decomp::CG_EnsureSkeleton(ctx); }
DECOMP_FUNC(0028A6B0) { decomp::CG_ShakeCameraPart(ctx); }
DECOMP_FUNC(0028B330) { decomp::CG_PredictPlayerStateThunk(ctx); }
DECOMP_FUNC(0028BBF0) { decomp::Stream_SetField1C0(ctx); }
DECOMP_FUNC(0028BC00) { decomp::Stream_Thunk_CA690(ctx); }
DECOMP_FUNC(0028BDA0) { decomp::Stream_ClearField18(ctx); }
DECOMP_FUNC(0028BDF0) { decomp::Stream_ClearSlot5C(ctx); }
