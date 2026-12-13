// qcommon / qcommon_fs, agent 3 round 17: small functions (0x2AAAE0, 0x30C390, 0x30C3A0, 0x30C3B0, 0x30C3D0, 0x30C3E0,
// 0x30C3F0, 0x30C400, 0x30C410, 0x30C420, 0x30C430, 0x30C440, 0x30C450, 0x30C460, 0x30C470, 0x30C4C0).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// Cbuf_AppendLine (002AAAE0): the text at 0x927F50 appended to the command buffer (0x929C10, size 0x929C14, used
// 0x929C18) when it fits
void Cbuf_AppendLine(X86Context& c) {
    Push(c, c.ebx);  // 002AAAE0 push ebx
    Push(c, c.esi);  // 002AAAE1 push esi
    c.esi = R32(0x927F50u);  // 002AAAE2 mov esi, [0x00927F50]
    c.eax = c.esi;  // 002AAAE8 mov eax, esi
    Push(c, c.edi);  // 002AAAEA push edi
    c.edx = c.eax + 0x1u;  // 002AAAEB lea edx, [eax+0x01]
    c.edi = c.edi;  // 002AAAEE mov edi, edi
loc_002AAAF0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002AAAF0 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002AAAF2 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002AAAF0;  // 002AAAF5 jnz 0x002AAAF0
    c.edi = R32(0x929C18u);  // 002AAAF7 mov edi, [0x00929C18]
    c.ebx = R32(0x929C14u);  // 002AAAFD mov ebx, [0x00929C14]
    c.eax = c.eax - c.edx;  // 002AAB03 sub eax, edx
    c.ecx = c.eax;  // 002AAB05 mov ecx, eax
    c.eax = c.edi + c.ecx * 1;  // 002AAB07 lea eax, [edi+ecx*1]
    c.edx = c.eax + 0x1u;  // 002AAB0A lea edx, [eax+0x01]
    if (int32_t(c.edx) < int32_t(c.ebx)) {  // 002AAB0F jnl 0x002AAB31
        c.edx = R32(0x929C10u);  // 002AAB11 mov edx, [0x00929C10]
        c.ebx = c.ecx;  // 002AAB17 mov ebx, ecx
        c.ecx = c.ecx >> 2u;  // 002AAB19 shr ecx, 0x02
        c.edi = c.edi + c.edx;  // 002AAB1C add edi, edx
        x86_rep_movs(c, kernel::g_base, 4);  // 002AAB1E rep movsd
        c.ecx = c.ebx;  // 002AAB20 mov ecx, ebx
        c.ecx = c.ecx & 0x3u;  // 002AAB22 and ecx, 0x03
        x86_rep_movs(c, kernel::g_base, 1);  // 002AAB25 rep movsb
        W8(c.edx + c.eax * 1, uint8_t(0xAu));  // 002AAB27 mov byte ptr [edx+eax*1], 0x0A
        c.eax = c.eax + 1u;  // 002AAB2B inc eax
        W32(0x929C18u, c.eax);  // 002AAB2C mov [0x00929C18], eax
    }
    c.edi = Pop(c);  // 002AAB31 pop edi
    c.esi = Pop(c);  // 002AAB32 pop esi
    c.ebx = Pop(c);  // 002AAB33 pop ebx
    return Ret(c);  // 002AAB34 ret
}

// FS_GetMaxPathLen (0030C390): returns 0x400
void FS_GetMaxPathLen(X86Context& c) {
    c.eax = 0x400u;  // 0030C390 mov eax, 0x400
    return Ret(c);  // 0030C395 ret
}

// FS_ReturnTrue_30C3A0 (0030C3A0): returns true
void FS_ReturnTrue_30C3A0(X86Context& c) {
    SetLow8(c.eax, 0x1u);  // 0030C3A0 mov al, 0x01
    return Ret(c);  // 0030C3A2 ret
}

// FS_GetSaveSlot (0030C3B0): (eax the slot, ecx the table) the slot's 0x3CC-byte record when it is used (+0x11E7), else
// 0
void FS_GetSaveSlot(X86Context& c) {
    SetLow8(c.edx, uint32_t(R8(c.eax + c.ecx * 1 + 0x11E7u)));  // 0030C3B0 mov dl, byte ptr [eax+ecx*1+0x11E7]
    if ((c.edx & 0xFF) != 0) {  // 0030C3B9 jz 0x0030C3C9
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x3CCu));  // 0030C3BB imul eax, eax, 0x3CC
        c.eax = c.eax + c.ecx * 1 + 0x28Cu;  // 0030C3C1 lea eax, [eax+ecx*1+0x28C]
        return Ret(c);  // 0030C3C8 ret
    }
    c.eax = 0u;  // 0030C3C9 xor eax, eax
    return Ret(c);  // 0030C3CB ret
}

// FS_GetSlotWord (0030C3D0): (eax the slot, ecx the table) the word at +0x11C0
void FS_GetSlotWord(X86Context& c) {
    c.eax = R32(c.eax + c.ecx * 4 + 0x11C0u);  // 0030C3D0 mov eax, [eax+ecx*4+0x11C0]
    return Ret(c);  // 0030C3D7 ret
}

// FS_NoOp_30C3E0 (0030C3E0): an empty function (ret)
void FS_NoOp_30C3E0(X86Context& c) {
    return Ret(c);  // 0030C3E0 ret
}

// FS_NoOp_30C3F0 (0030C3F0): an empty function (ret)
void FS_NoOp_30C3F0(X86Context& c) {
    return Ret(c);  // 0030C3F0 ret
}

// FS_ClearPending (0030C400): (eax) the flag +0x11E4 cleared
void FS_ClearPending(X86Context& c) {
    W8(c.eax + 0x11E4u, uint8_t(0x0u));  // 0030C400 mov byte ptr [eax+0x11E4], 0x00
    return Ret(c);  // 0030C407 ret
}

// FS_JumpTo30C1A0 (0030C410): a tail call of 0x30C1A0
void FS_JumpTo30C1A0(X86Context& c) {
    return Jump(c, 0x0030C1A0);  // 0030C410 jmp 0x0030C1A0
}

// FS_NoOp_30C420 (0030C420): an empty function (ret)
void FS_NoOp_30C420(X86Context& c) {
    return Ret(c);  // 0030C420 ret
}

// FS_ReturnTrue_30C430 (0030C430): returns true
void FS_ReturnTrue_30C430(X86Context& c) {
    SetLow8(c.eax, 0x1u);  // 0030C430 mov al, 0x01
    return Ret(c);  // 0030C432 ret
}

// FS_ReturnZero_30C440 (0030C440): returns 0
void FS_ReturnZero_30C440(X86Context& c) {
    c.eax = 0u;  // 0030C440 xor eax, eax
    return Ret(c);  // 0030C442 ret
}

// FS_ReturnFalse_30C450 (0030C450): returns false
void FS_ReturnFalse_30C450(X86Context& c) {
    SetLow8(c.eax, 0u);  // 0030C450 xor al, al
    return Ret(c);  // 0030C452 ret
}

// FS_ReturnFalse_30C460 (0030C460): returns false
void FS_ReturnFalse_30C460(X86Context& c) {
    SetLow8(c.eax, 0u);  // 0030C460 xor al, al
    return Ret(c);  // 0030C462 ret
}

// FS_ReturnFalse_30C470 (0030C470): returns false
void FS_ReturnFalse_30C470(X86Context& c) {
    SetLow8(c.eax, 0u);  // 0030C470 xor al, al
    return Ret(c);  // 0030C472 ret
}

// FS_ReturnZero_30C4C0 (0030C4C0): returns 0
void FS_ReturnZero_30C4C0(X86Context& c) {
    c.eax = 0u;  // 0030C4C0 xor eax, eax
    return Ret(c);  // 0030C4C2 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002AAAE0) { decomp::Cbuf_AppendLine(ctx); }
DECOMP_FUNC(0030C390) { decomp::FS_GetMaxPathLen(ctx); }
DECOMP_FUNC(0030C3A0) { decomp::FS_ReturnTrue_30C3A0(ctx); }
DECOMP_FUNC(0030C3B0) { decomp::FS_GetSaveSlot(ctx); }
DECOMP_FUNC(0030C3D0) { decomp::FS_GetSlotWord(ctx); }
DECOMP_FUNC(0030C3E0) { decomp::FS_NoOp_30C3E0(ctx); }
DECOMP_FUNC(0030C3F0) { decomp::FS_NoOp_30C3F0(ctx); }
DECOMP_FUNC(0030C400) { decomp::FS_ClearPending(ctx); }
DECOMP_FUNC(0030C410) { decomp::FS_JumpTo30C1A0(ctx); }
DECOMP_FUNC(0030C420) { decomp::FS_NoOp_30C420(ctx); }
DECOMP_FUNC(0030C430) { decomp::FS_ReturnTrue_30C430(ctx); }
DECOMP_FUNC(0030C440) { decomp::FS_ReturnZero_30C440(ctx); }
DECOMP_FUNC(0030C450) { decomp::FS_ReturnFalse_30C450(ctx); }
DECOMP_FUNC(0030C460) { decomp::FS_ReturnFalse_30C460(ctx); }
DECOMP_FUNC(0030C470) { decomp::FS_ReturnFalse_30C470(ctx); }
DECOMP_FUNC(0030C4C0) { decomp::FS_ReturnZero_30C4C0(ctx); }
