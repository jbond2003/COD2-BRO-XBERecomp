// anim/nal_anim: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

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

// NAL_GenericAnim_DestroyState (0007BD20)
// NAL_GenericAnim_DestroyState: a state (if any) destroyed (NAL_AnimState_Destroy) and freed; eax is the free's
// result then, untouched otherwise
void NAL_GenericAnim_DestroyState(X86Context& c) {
    Push(c, c.esi);  // 0007BD20 push esi
    c.esi = R32(c.esp + 0x8u);  // 0007BD21 mov esi, [esp+0x08]
    if (c.esi != 0) {  // 0007BD27 jz 0x0007BD39
        c.ecx = c.esi;  // 0007BD29 mov ecx, esi
        CallAt(c, 0x00086DA0, 0x0007BD30);  // 0007BD2B call 0x00086DA0
        Push(c, c.esi);  // 0007BD30 push esi
        CallAt(c, 0x000939B0, 0x0007BD36);  // 0007BD31 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0007BD36 add esp, 0x04
    }
    c.esi = Pop(c);  // 0007BD39 pop esi
    return Ret(c, 0x4);  // 0007BD3A ret 0x04
}

// NAL_GenericAnim_DeletingDtor (0007BD40)
// NAL_GenericAnim_DeletingDtor: its state (+0xc8) destroyed, the base vtable set, freed when flags bit 0 is set
void NAL_GenericAnim_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0007BD40 push esi
    c.esi = c.ecx;  // 0007BD41 mov esi, ecx
    c.ecx = c.esi + 0xC8u;  // 0007BD43 lea ecx, [esi+0xC8]
    CallAt(c, 0x00086DA0, 0x0007BD4E);  // 0007BD49 call 0x00086DA0
    ua = uint32_t(R8(c.esp + 0x8u)); ub = 0x1u;
    W32(c.esi, 0x7C2370u);  // 0007BD53 mov dword ptr [esi], 0x7C2370
    if ((ua & ub) != 0) {  // 0007BD59 jz 0x0007BD64
        Push(c, c.esi);  // 0007BD5B push esi
        CallAt(c, 0x000939B0, 0x0007BD61);  // 0007BD5C call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0007BD61 add esp, 0x04
    }
    c.eax = c.esi;  // 0007BD64 mov eax, esi
    c.esi = Pop(c);  // 0007BD66 pop esi
    return Ret(c, 0x4);  // 0007BD67 ret 0x04
}

// NAL_GenericAnim_GetRootTransform (00086D30)
// NAL_GenericAnim_GetRootTransform: the anim's (ecx) root transform (+0xd8, an offset into the state's data at +8;
// the identity at 0x00909850 when negative), 8 dwords copied to out; eax ends as the offset
void NAL_GenericAnim_GetRootTransform(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.ecx + 0xD8u);  // 00086D30 mov eax, [ecx+0xD8]
    ua = c.eax;
    Push(c, c.esi);  // 00086D38 push esi
    Push(c, c.edi);  // 00086D39 push edi
    c.edi = R32(c.esp + 0x10u);  // 00086D3A mov edi, [esp+0x10]
    if (int32_t(ua) >= 0) {  // 00086D3E jl 0x00086D56
        c.ecx = R32(c.esp + 0xCu);  // 00086D40 mov ecx, [esp+0x0C]
        c.ecx = R32(c.ecx + 0x8u);  // 00086D44 mov ecx, [ecx+0x08]
        c.esi = c.eax + c.ecx * 1;  // 00086D47 lea esi, [eax+ecx*1]
        c.ecx = 0x8u;  // 00086D4A mov ecx, 0x08
        x86_rep_movs(c, kernel::g_base, 4);  // 00086D4F rep movsd
        c.edi = Pop(c);  // 00086D51 pop edi
        c.esi = Pop(c);  // 00086D52 pop esi
        return Ret(c, 0x8);  // 00086D53 ret 0x08
    }
    c.esi = 0x909850u;  // 00086D56 mov esi, 0x909850
    c.ecx = 0x8u;  // 00086D5B mov ecx, 0x08
    x86_rep_movs(c, kernel::g_base, 4);  // 00086D60 rep movsd
    c.edi = Pop(c);  // 00086D62 pop edi
    c.esi = Pop(c);  // 00086D63 pop esi
    return Ret(c, 0x8);  // 00086D64 ret 0x08
}

// NAL_AnimState_Destroy (00086DA0)
// NAL_AnimState_Destroy: each channel of the state's (ecx) type (as many as +0x84) given its free virtual (+0x34 of
// its class) with a cursor over the state's data (+8); the data then freed when the state owns it (+0xc), or put
// back to the pool when it is one of the pool's blocks (0x00904010..0x00906810). eax as the game leaves it
void NAL_AnimState_Destroy(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00086DA0 push ecx
    Push(c, c.ebp);  // 00086DA1 push ebp
    c.ebp = c.ecx;  // 00086DA2 mov ebp, ecx
    Push(c, c.edi);  // 00086DA4 push edi
    c.edi = R32(c.ebp);  // 00086DA5 mov edi, [ebp]
    if (c.edi == 0) goto loc_00086E20;  // 00086DAA jz 0x00086E20
    c.eax = R32(c.ebp + 0x8u);  // 00086DAC mov eax, [ebp+0x08]
    W32(c.esp + 0x8u, c.eax);  // 00086DAF mov [esp+0x08], eax
    c.eax = R32(c.edi + 0x84u);  // 00086DB3 mov eax, [edi+0x84]
    Push(c, c.ebx);  // 00086DB9 push ebx
    c.ebx = 0u;  // 00086DBA xor ebx, ebx
    ua = c.eax;
    Push(c, c.esi);  // 00086DBE push esi
    c.esi = R32(c.edi + 0x88u);  // 00086DBF mov esi, [edi+0x88]
    if (int32_t(ua) <= 0) goto loc_00086DE3;  // 00086DC5 jle 0x00086DE3
loc_00086DC7:
    c.ecx = R32(c.esi + 0x20u);  // 00086DC7 mov ecx, [esi+0x20]
    c.edx = R32(c.ecx);  // 00086DCA mov edx, [ecx]
    c.eax = c.esp + 0x10u;  // 00086DCC lea eax, [esp+0x10]
    Push(c, c.eax);  // 00086DD0 push eax
    Push(c, c.esi);  // 00086DD1 push esi
    CallAt(c, R32(c.edx + 0x34u), 0x00086DD5);  // 00086DD2 call [edx+0x34]
    c.eax = R32(c.edi + 0x84u);  // 00086DD5 mov eax, [edi+0x84]
    c.ebx = c.ebx + 1u;  // 00086DDB inc ebx
    c.esi = c.esi + 0x30u;  // 00086DDC add esi, 0x30
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_00086DC7;  // 00086DE1 jl 0x00086DC7
loc_00086DE3:
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0xCu)));  // 00086DE3 mov al, byte ptr [ebp+0x0C]
    ua = (c.eax & 0xFF);
    c.esi = Pop(c);  // 00086DE8 pop esi
    c.ebx = Pop(c);  // 00086DE9 pop ebx
    if (ua != 0) {  // 00086DEA jz 0x00086DFC
        c.ecx = R32(c.ebp + 0x8u);  // 00086DEC mov ecx, [ebp+0x08]
        Push(c, c.ecx);  // 00086DEF push ecx
        CallAt(c, 0x000939B0, 0x00086DF5);  // 00086DF0 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00086DF5 add esp, 0x04
        c.edi = Pop(c);  // 00086DF8 pop edi
        c.ebp = Pop(c);  // 00086DF9 pop ebp
        c.ecx = Pop(c);  // 00086DFA pop ecx
        return Ret(c);  // 00086DFB ret
    }
    c.ebp = R32(c.ebp + 0x8u);  // 00086DFC mov ebp, [ebp+0x08]
    if (c.ebp < 0x904010u) goto loc_00086E20;  // 00086E05 jb 0x00086E20
    if (c.ebp >= 0x906810u) goto loc_00086E20;  // 00086E0D jnb 0x00086E20
    c.edx = R32(0x906814u);  // 00086E0F mov edx, [0x00906814]
    c.eax = R32(c.edx + 0x90400Cu);  // 00086E15 mov eax, [edx+0x90400C]
    W32(0x906814u, c.eax);  // 00086E1B mov [0x00906814], eax
loc_00086E20:
    c.edi = Pop(c);  // 00086E20 pop edi
    c.ebp = Pop(c);  // 00086E21 pop ebp
    c.ecx = Pop(c);  // 00086E22 pop ecx
    return Ret(c);  // 00086E23 ret
}

// NAL_AnimState_Copy (00086E50)
// NAL_AnimState_Copy: the state (ecx) made a copy of src at its frame (+4); dst_slot (the game's local) and the
// argument slot hold the cursors; eax as the game leaves it (src's data without channels)
void NAL_AnimState_Copy(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00086E50 push ecx
    c.edx = R32(c.ecx);  // 00086E51 mov edx, [ecx]
    Push(c, c.esi);  // 00086E53 push esi
    c.esi = R32(c.esp + 0xCu);  // 00086E54 mov esi, [esp+0x0C]
    c.eax = R32(c.esi + 0x4u);  // 00086E58 mov eax, [esi+0x04]
    Push(c, c.edi);  // 00086E5B push edi
    c.edi = c.eax - 0x1u;  // 00086E5C lea edi, [eax-0x01]
    if (int32_t(c.edi) >= 0) {  // 00086E61 jl 0x00086E71
        Push(c, c.ebx);  // 00086E63 push ebx
        c.ebx = R32(c.edx + 0x64u);  // 00086E64 mov ebx, [edx+0x64]
        c.edi = c.eax + c.eax * 4;  // 00086E67 lea edi, [eax+eax*4]
        c.edi = R32(c.ebx + c.edi * 4 - 0x8u);  // 00086E6A mov edi, [ebx+edi*4-0x08]
        c.ebx = Pop(c);  // 00086E6E pop ebx
        goto loc_00086E77;  // 00086E6F jmp 0x00086E77
    }
    c.edi = R32(c.edx + 0x84u);  // 00086E71 mov edi, [edx+0x84]
loc_00086E77:
    ua = c.edi;
    W32(c.ecx + 0x4u, c.eax);  // 00086E79 mov [ecx+0x04], eax
    c.eax = R32(c.esi + 0x8u);  // 00086E7C mov eax, [esi+0x08]
    c.ecx = R32(c.ecx + 0x8u);  // 00086E7F mov ecx, [ecx+0x08]
    W32(c.esp + 0x10u, c.eax);  // 00086E82 mov [esp+0x10], eax
    W32(c.esp + 0x8u, c.ecx);  // 00086E86 mov [esp+0x08], ecx
    c.esi = R32(c.edx + 0x88u);  // 00086E8A mov esi, [edx+0x88]
    if (int32_t(ua) <= 0) goto loc_00086EAB;  // 00086E90 jle 0x00086EAB
loc_00086E92:
    c.ecx = R32(c.esi + 0x20u);  // 00086E92 mov ecx, [esi+0x20]
    c.edx = R32(c.ecx);  // 00086E95 mov edx, [ecx]
    c.eax = c.esp + 0x10u;  // 00086E97 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00086E9B push eax
    c.eax = c.esp + 0xCu;  // 00086E9C lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00086EA0 push eax
    Push(c, c.esi);  // 00086EA1 push esi
    CallAt(c, R32(c.edx + 0x38u), 0x00086EA5);  // 00086EA2 call [edx+0x38]
    c.esi = c.esi + 0x30u;  // 00086EA5 add esi, 0x30
    c.edi = c.edi - 1u;  // 00086EA8 dec edi
    if (c.edi != 0) goto loc_00086E92;  // 00086EA9 jnz 0x00086E92
loc_00086EAB:
    c.edi = Pop(c);  // 00086EAB pop edi
    c.esi = Pop(c);  // 00086EAC pop esi
    c.ecx = Pop(c);  // 00086EAD pop ecx
    return Ret(c, 0x4);  // 00086EAE ret 0x04
}

// NAL_AnimState_CopyRange (00086EC0)
// NAL_AnimState_CopyRange: the state (ecx) made a copy of src at the given frame; the two argument slots hold the
// cursors (dst, src); eax as the game leaves it (the state's type without channels)
void NAL_AnimState_CopyRange(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0x8u);  // 00086EC0 mov edx, [esp+0x08]
    c.eax = R32(c.ecx);  // 00086EC4 mov eax, [ecx]
    Push(c, c.esi);  // 00086EC6 push esi
    c.esi = c.edx - 0x1u;  // 00086EC7 lea esi, [edx-0x01]
    ua = c.esi;
    Push(c, c.edi);  // 00086ECC push edi
    if (int32_t(ua) >= 0) {  // 00086ECD jl 0x00086EDB
        c.edi = R32(c.eax + 0x64u);  // 00086ECF mov edi, [eax+0x64]
        c.esi = c.edx + c.edx * 4;  // 00086ED2 lea esi, [edx+edx*4]
        c.edi = R32(c.edi + c.esi * 4 - 0x8u);  // 00086ED5 mov edi, [edi+esi*4-0x08]
        goto loc_00086EE1;  // 00086ED9 jmp 0x00086EE1
    }
    c.edi = R32(c.eax + 0x84u);  // 00086EDB mov edi, [eax+0x84]
loc_00086EE1:
    ua = c.edi;
    W32(c.ecx + 0x4u, c.edx);  // 00086EE3 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0xCu);  // 00086EE6 mov edx, [esp+0x0C]
    c.edx = R32(c.edx + 0x8u);  // 00086EEA mov edx, [edx+0x08]
    c.ecx = R32(c.ecx + 0x8u);  // 00086EED mov ecx, [ecx+0x08]
    W32(c.esp + 0x10u, c.edx);  // 00086EF0 mov [esp+0x10], edx
    W32(c.esp + 0xCu, c.ecx);  // 00086EF4 mov [esp+0x0C], ecx
    c.esi = R32(c.eax + 0x88u);  // 00086EF8 mov esi, [eax+0x88]
    if (int32_t(ua) <= 0) goto loc_00086F19;  // 00086EFE jle 0x00086F19
loc_00086F00:
    c.ecx = R32(c.esi + 0x20u);  // 00086F00 mov ecx, [esi+0x20]
    c.edx = R32(c.ecx);  // 00086F03 mov edx, [ecx]
    c.eax = c.esp + 0x10u;  // 00086F05 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00086F09 push eax
    c.eax = c.esp + 0x10u;  // 00086F0A lea eax, [esp+0x10]
    Push(c, c.eax);  // 00086F0E push eax
    Push(c, c.esi);  // 00086F0F push esi
    CallAt(c, R32(c.edx + 0x38u), 0x00086F13);  // 00086F10 call [edx+0x38]
    c.esi = c.esi + 0x30u;  // 00086F13 add esi, 0x30
    c.edi = c.edi - 1u;  // 00086F16 dec edi
    if (c.edi != 0) goto loc_00086F00;  // 00086F17 jnz 0x00086F00
loc_00086F19:
    c.edi = Pop(c);  // 00086F19 pop edi
    c.esi = Pop(c);  // 00086F1A pop esi
    return Ret(c, 0x8);  // 00086F1B ret 0x08
}

// NAL_GenericAnim_Init (00087030)
// NAL_GenericAnim_Init: the anim's (ecx) tables laid out after its header (from +0xe4, 4-aligned: frame table of
// +0x60 entries of 0x14 bytes, two blobs sized by the table's +4 and +8, +0x70 channels of 0x30, +0x78 entries of
// 0x28, +0x84 channels of 0x30, data blocks of +0x8c, +0x98, +0xa0 channels of 0x30, +0xa8 and +0xb4 bytes, three of
// them aligned to +0x90, +0xac and +0xc0); each channel of the two channel sets given its class (0x00093f10 of the
// registry 0x00903ff4 by the channel's name: its +0x20) and its init virtual (+0x10) with the two cursors over its
// data, kept in the game's locals (frame: its esp past the locals). eax as the game leaves it
void NAL_GenericAnim_Init(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 00087030 sub esp, 0x08
    Push(c, c.ebx);  // 00087033 push ebx
    Push(c, c.esi);  // 00087034 push esi
    c.esi = c.ecx;  // 00087035 mov esi, ecx
    c.ecx = R32(c.esi + 0x60u);  // 00087037 mov ecx, [esi+0x60]
    c.ecx = c.ecx + c.ecx * 4;  // 0008703A lea ecx, [ecx+ecx*4]
    c.eax = c.esi + 0xE3u;  // 0008703D lea eax, [esi+0xE3]
    c.eax = c.eax & 0xFFFFFFFCu;  // 00087043 and eax, 0xFFFFFFFC
    c.ecx = c.eax + c.ecx * 4;  // 00087046 lea ecx, [eax+ecx*4]
    W32(c.esi + 0x64u, c.eax);  // 00087049 mov [esi+0x64], eax
    W32(c.esi + 0x68u, c.ecx);  // 0008704C mov [esi+0x68], ecx
    c.edx = R32(c.eax + 0x4u);  // 0008704F mov edx, [eax+0x04]
    c.ecx = c.ecx + c.edx;  // 00087052 add ecx, edx
    W32(c.esi + 0x6Cu, c.ecx);  // 00087054 mov [esi+0x6C], ecx
    c.eax = R32(c.eax + 0x8u);  // 00087057 mov eax, [eax+0x08]
    c.eax = c.eax + c.ecx * 1 + 0x3u;  // 0008705A lea eax, [eax+ecx*1+0x03]
    c.ecx = R32(c.esi + 0x70u);  // 0008705E mov ecx, [esi+0x70]
    c.eax = c.eax & 0xFFFFFFFCu;  // 00087061 and eax, 0xFFFFFFFC
    W32(c.esi + 0x74u, c.eax);  // 00087064 mov [esi+0x74], eax
    c.ecx = c.ecx + c.ecx * 2;  // 00087067 lea ecx, [ecx+ecx*2]
    c.ecx = c.ecx << 4u;  // 0008706A shl ecx, 0x04
    c.eax = c.ecx + c.eax * 1 + 0x3u;  // 0008706D lea eax, [ecx+eax*1+0x03]
    c.ecx = R32(c.esi + 0x78u);  // 00087071 mov ecx, [esi+0x78]
    c.eax = c.eax & 0xFFFFFFFCu;  // 00087074 and eax, 0xFFFFFFFC
    W32(c.esi + 0x80u, c.eax);  // 00087077 mov [esi+0x80], eax
    c.edx = c.ecx + c.ecx * 4;  // 0008707D lea edx, [ecx+ecx*4]
    c.ecx = R32(c.esi + 0x90u);  // 00087080 mov ecx, [esi+0x90]
    c.eax = c.eax + c.edx * 8 + 0x3u;  // 00087086 lea eax, [eax+edx*8+0x03]
    c.edx = R32(c.esi + 0x84u);  // 0008708A mov edx, [esi+0x84]
    c.eax = c.eax & 0xFFFFFFFCu;  // 00087090 and eax, 0xFFFFFFFC
    W32(c.esi + 0x88u, c.eax);  // 00087093 mov [esi+0x88], eax
    c.edx = c.edx + c.edx * 2;  // 00087099 lea edx, [edx+edx*2]
    c.edx = c.edx << 4u;  // 0008709C shl edx, 0x04
    c.edx = c.edx + c.eax;  // 0008709F add edx, eax
    c.eax = c.edx + c.ecx * 1 - 0x1u;  // 000870A1 lea eax, [edx+ecx*1-0x01]
    c.edx = R32(c.esi + 0x98u);  // 000870A5 mov edx, [esi+0x98]
    c.ecx = c.ecx - 1u;  // 000870AB dec ecx
    c.ecx = ~c.ecx;  // 000870AC not ecx
    c.eax = c.eax & c.ecx;  // 000870AE and eax, ecx
    c.ecx = R32(c.esi + 0x8Cu);  // 000870B0 mov ecx, [esi+0x8C]
    W32(c.esi + 0x94u, c.eax);  // 000870B6 mov [esi+0x94], eax
    c.eax = c.ecx + c.eax * 1 + 0x3u;  // 000870BC lea eax, [ecx+eax*1+0x03]
    c.ecx = R32(c.esi + 0xACu);  // 000870C0 mov ecx, [esi+0xAC]
    c.eax = c.eax & 0xFFFFFFFCu;  // 000870C6 and eax, 0xFFFFFFFC
    W32(c.esi + 0x9Cu, c.eax);  // 000870C9 mov [esi+0x9C], eax
    c.eax = c.edx + c.eax * 1 + 0x3u;  // 000870CF lea eax, [edx+eax*1+0x03]
    c.edx = R32(c.esi + 0xA0u);  // 000870D3 mov edx, [esi+0xA0]
    c.eax = c.eax & 0xFFFFFFFCu;  // 000870D9 and eax, 0xFFFFFFFC
    W32(c.esi + 0xA4u, c.eax);  // 000870DC mov [esi+0xA4], eax
    c.edx = c.edx + c.edx * 2;  // 000870E2 lea edx, [edx+edx*2]
    c.edx = c.edx << 4u;  // 000870E5 shl edx, 0x04
    c.edx = c.edx + c.eax;  // 000870E8 add edx, eax
    c.eax = c.edx + c.ecx * 1 - 0x1u;  // 000870EA lea eax, [edx+ecx*1-0x01]
    c.edx = R32(c.esi + 0xB4u);  // 000870EE mov edx, [esi+0xB4]
    c.ecx = c.ecx - 1u;  // 000870F4 dec ecx
    c.ecx = ~c.ecx;  // 000870F5 not ecx
    c.eax = c.eax & c.ecx;  // 000870F7 and eax, ecx
    c.ecx = R32(c.esi + 0xA8u);  // 000870F9 mov ecx, [esi+0xA8]
    W32(c.esi + 0xB0u, c.eax);  // 000870FF mov [esi+0xB0], eax
    c.eax = c.ecx + c.eax * 1 + 0x3u;  // 00087105 lea eax, [ecx+eax*1+0x03]
    c.ecx = R32(c.esi + 0xC0u);  // 00087109 mov ecx, [esi+0xC0]
    c.eax = c.eax & 0xFFFFFFFCu;  // 0008710F and eax, 0xFFFFFFFC
    c.edx = c.edx + c.eax;  // 00087112 add edx, eax
    W32(c.esi + 0xB8u, c.eax);  // 00087114 mov [esi+0xB8], eax
    c.eax = c.edx + c.ecx * 1 - 0x1u;  // 0008711A lea eax, [edx+ecx*1-0x01]
    c.ecx = c.ecx - 1u;  // 0008711E dec ecx
    c.ecx = ~c.ecx;  // 0008711F not ecx
    c.eax = c.eax & c.ecx;  // 00087121 and eax, ecx
    W32(c.esi + 0xC4u, c.eax);  // 00087123 mov [esi+0xC4], eax
    c.eax = R32(c.esi + 0x94u);  // 00087129 mov eax, [esi+0x94]
    W32(c.esi + 0xC8u, c.esi);  // 0008712F mov [esi+0xC8], esi
    W32(c.esi + 0xD0u, c.eax);  // 00087135 mov [esi+0xD0], eax
    c.eax = R32(c.esi + 0x84u);  // 0008713B mov eax, [esi+0x84]
    Push(c, c.edi);  // 00087141 push edi
    c.edi = 0u;  // 00087142 xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_0008717E;  // 00087146 jle 0x0008717E
    c.ebx = 0u;  // 00087148 xor ebx, ebx
    // 0008714A lea ebx, [ebx] (filler)
loc_00087150:
    c.ecx = R32(c.esi + 0x88u);  // 00087150 mov ecx, [esi+0x88]
    c.ecx = c.ecx + c.ebx;  // 00087156 add ecx, ebx
    Push(c, c.ecx);  // 00087158 push ecx
    c.ecx = 0x903FF4u;  // 00087159 mov ecx, 0x903FF4
    CallAt(c, 0x00093F10, 0x00087163);  // 0008715E call 0x00093F10
    c.eax = R32(c.eax + 0x20u);  // 00087163 mov eax, [eax+0x20]
    c.edx = R32(c.esi + 0x88u);  // 00087166 mov edx, [esi+0x88]
    W32(c.ebx + c.edx * 1 + 0x20u, c.eax);  // 0008716C mov [ebx+edx*1+0x20], eax
    c.eax = R32(c.esi + 0x84u);  // 00087170 mov eax, [esi+0x84]
    c.edi = c.edi + 1u;  // 00087176 inc edi
    c.ebx = c.ebx + 0x30u;  // 00087177 add ebx, 0x30
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_00087150;  // 0008717C jl 0x00087150
loc_0008717E:
    c.eax = R32(c.esi + 0xA0u);  // 0008717E mov eax, [esi+0xA0]
    c.ebx = 0u;  // 00087184 xor ebx, ebx
    if (int32_t(c.eax) <= 0) goto loc_000871BE;  // 00087188 jle 0x000871BE
    c.edi = 0u;  // 0008718A xor edi, edi
    // 0008718C lea esp, [esp] (filler)
loc_00087190:
    c.ecx = R32(c.esi + 0xA4u);  // 00087190 mov ecx, [esi+0xA4]
    c.ecx = c.ecx + c.edi;  // 00087196 add ecx, edi
    Push(c, c.ecx);  // 00087198 push ecx
    c.ecx = 0x903FF4u;  // 00087199 mov ecx, 0x903FF4
    CallAt(c, 0x00093F10, 0x000871A3);  // 0008719E call 0x00093F10
    c.eax = R32(c.eax + 0x20u);  // 000871A3 mov eax, [eax+0x20]
    c.edx = R32(c.esi + 0xA4u);  // 000871A6 mov edx, [esi+0xA4]
    W32(c.edi + c.edx * 1 + 0x20u, c.eax);  // 000871AC mov [edi+edx*1+0x20], eax
    c.eax = R32(c.esi + 0xA0u);  // 000871B0 mov eax, [esi+0xA0]
    c.ebx = c.ebx + 1u;  // 000871B6 inc ebx
    c.edi = c.edi + 0x30u;  // 000871B7 add edi, 0x30
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_00087190;  // 000871BC jl 0x00087190
loc_000871BE:
    c.eax = R32(c.esi + 0x84u);  // 000871BE mov eax, [esi+0x84]
    c.ecx = R32(c.esi + 0x94u);  // 000871C4 mov ecx, [esi+0x94]
    c.edx = R32(c.esi + 0x9Cu);  // 000871CA mov edx, [esi+0x9C]
    c.edi = R32(c.esi + 0x88u);  // 000871D0 mov edi, [esi+0x88]
    c.ebx = 0u;  // 000871D6 xor ebx, ebx
    ua = c.eax;
    W32(c.esp + 0x10u, c.ecx);  // 000871DA mov [esp+0x10], ecx
    W32(c.esp + 0xCu, c.edx);  // 000871DE mov [esp+0x0C], edx
    if (int32_t(ua) <= 0) goto loc_00087205;  // 000871E2 jle 0x00087205
loc_000871E4:
    c.ecx = R32(c.edi + 0x20u);  // 000871E4 mov ecx, [edi+0x20]
    c.eax = R32(c.ecx);  // 000871E7 mov eax, [ecx]
    c.edx = c.esp + 0xCu;  // 000871E9 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 000871ED push edx
    c.edx = c.esp + 0x14u;  // 000871EE lea edx, [esp+0x14]
    Push(c, c.edx);  // 000871F2 push edx
    Push(c, c.edi);  // 000871F3 push edi
    CallAt(c, R32(c.eax + 0x10u), 0x000871F7);  // 000871F4 call [eax+0x10]
    c.eax = R32(c.esi + 0x84u);  // 000871F7 mov eax, [esi+0x84]
    c.ebx = c.ebx + 1u;  // 000871FD inc ebx
    c.edi = c.edi + 0x30u;  // 000871FE add edi, 0x30
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_000871E4;  // 00087203 jl 0x000871E4
loc_00087205:
    c.eax = R32(c.esi + 0xB0u);  // 00087205 mov eax, [esi+0xB0]
    c.ecx = R32(c.esi + 0xB8u);  // 0008720B mov ecx, [esi+0xB8]
    c.edi = R32(c.esi + 0xA4u);  // 00087211 mov edi, [esi+0xA4]
    W32(c.esp + 0x10u, c.eax);  // 00087217 mov [esp+0x10], eax
    c.eax = R32(c.esi + 0xA0u);  // 0008721B mov eax, [esi+0xA0]
    c.ebx = 0u;  // 00087221 xor ebx, ebx
    ua = c.eax;
    W32(c.esp + 0xCu, c.ecx);  // 00087225 mov [esp+0x0C], ecx
    if (int32_t(ua) <= 0) goto loc_00087251;  // 00087229 jle 0x00087251
    goto loc_00087230;  // 0008722B jmp 0x00087230
loc_00087230:
    c.ecx = R32(c.edi + 0x20u);  // 00087230 mov ecx, [edi+0x20]
    c.edx = R32(c.ecx);  // 00087233 mov edx, [ecx]
    c.eax = c.esp + 0xCu;  // 00087235 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00087239 push eax
    c.eax = c.esp + 0x14u;  // 0008723A lea eax, [esp+0x14]
    Push(c, c.eax);  // 0008723E push eax
    Push(c, c.edi);  // 0008723F push edi
    CallAt(c, R32(c.edx + 0x10u), 0x00087243);  // 00087240 call [edx+0x10]
    c.eax = R32(c.esi + 0xA0u);  // 00087243 mov eax, [esi+0xA0]
    c.ebx = c.ebx + 1u;  // 00087249 inc ebx
    c.edi = c.edi + 0x30u;  // 0008724A add edi, 0x30
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_00087230;  // 0008724F jl 0x00087230
loc_00087251:
    c.edi = Pop(c);  // 00087251 pop edi
    c.esi = Pop(c);  // 00087252 pop esi
    c.ebx = Pop(c);  // 00087253 pop ebx
    c.esp = c.esp + 0x8u;  // 00087254 add esp, 0x08
    return Ret(c);  // 00087257 ret
}

// NAL_GenericAnim_Unload (000872E0)
// NAL_GenericAnim_Unload: each decoded block of the anim (ecx; table +0x60 of +0x64 blocks of +0x68 frames, the
// last one short of the frame count +0x44) given, frame by frame (frame size from +0x5c's +0, past a 0x20 header)
// and channel by channel (its type +0x30: +0x84 channels of 0x30 bytes from +0x88), its class's +0x3c virtual with
// a request on the stack {anim, channel, &type's +0xc4, &anim's +0x50} and the frame cursor; then freed from the
// block cache (0x00903f9c) and cleared. Finally the offsets table (+0x6c, +0x64 entries) made relative to its end.
// frame is the game's stack frame (its esp before the locals), where the cursor and request live. eax the count
void NAL_GenericAnim_Unload(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x28u;  // 000872E0 sub esp, 0x28
    Push(c, c.ebx);  // 000872E3 push ebx
    Push(c, c.ebp);  // 000872E4 push ebp
    Push(c, c.esi);  // 000872E5 push esi
    c.esi = c.ecx;  // 000872E6 mov esi, ecx
    c.eax = R32(c.esi + 0x64u);  // 000872E8 mov eax, [esi+0x64]
    c.ebp = R32(c.esi + 0x30u);  // 000872EB mov ebp, [esi+0x30]
    Push(c, c.edi);  // 000872EE push edi
    c.edi = 0u;  // 000872EF xor edi, edi
    ua = c.eax;
    W32(c.esp + 0x14u, c.edi);  // 000872F3 mov [esp+0x14], edi
    if (int32_t(ua) <= 0) goto loc_000873EB;  // 000872F7 jle 0x000873EB
    // 000872FD lea ecx, [ecx] (filler)
loc_00087300:
    c.eax = R32(c.esi + 0x60u);  // 00087300 mov eax, [esi+0x60]
    if (R32(c.eax + c.edi * 4) == 0x0u) goto loc_000873DB;  // 00087307 jz 0x000873DB
    c.edx = R32(c.esi + 0x68u);  // 0008730D mov edx, [esi+0x68]
    c.eax = R32(c.esi + 0x44u);  // 00087310 mov eax, [esi+0x44]
    c.ecx = c.edi + 0x1u;  // 00087313 lea ecx, [edi+0x01]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(c.edx));  // 00087316 imul ecx, edx
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x10u, c.edx);  // 0008731B mov [esp+0x10], edx
    if (int32_t(ua) > int32_t(ub)) {  // 0008731F jle 0x0008732C
        c.edx = uint32_t(uint32_t(c.edx) * uint32_t(c.edi));  // 00087321 imul edx, edi
        c.eax = c.eax - c.edx;  // 00087324 sub eax, edx
        W32(c.esp + 0x10u, c.eax);  // 00087326 mov [esp+0x10], eax
        c.edx = c.eax;  // 0008732A mov edx, eax
    }
    c.ecx = 0u;  // 0008732C xor ecx, ecx
    ua = c.edx;
    W32(c.esp + 0x18u, c.ecx);  // 00087330 mov [esp+0x18], ecx
    if (int32_t(ua) <= 0) goto loc_000873C0;  // 00087334 jle 0x000873C0
    c.eax = R32(c.ebp + 0x84u);  // 0008733A mov eax, [ebp+0x84]
loc_00087340:
    c.edx = R32(c.esi + 0x5Cu);  // 00087340 mov edx, [esi+0x5C]
    c.edx = R32(c.edx);  // 00087343 mov edx, [edx]
    c.ebx = R32(c.esi + 0x60u);  // 00087345 mov ebx, [esi+0x60]
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(c.ecx));  // 00087348 imul edx, ecx
    c.edi = R32(c.ebx + c.edi * 4);  // 0008734B mov edi, [ebx+edi*4]
    c.edx = c.edx + c.edi * 1 + 0x20u;  // 0008734E lea edx, [edx+edi*1+0x20]
    c.edi = R32(c.ebp + 0x88u);  // 00087352 mov edi, [ebp+0x88]
    W32(c.esp + 0x24u, c.edx);  // 00087358 mov [esp+0x24], edx
    c.edx = R32(c.ebp + 0xC4u);  // 0008735C mov edx, [ebp+0xC4]
    W32(c.esp + 0x1Cu, c.edx);  // 00087362 mov [esp+0x1C], edx
    c.edx = R32(c.esi + 0x50u);  // 00087366 mov edx, [esi+0x50]
    c.ebx = 0u;  // 00087369 xor ebx, ebx
    ua = c.eax;
    W32(c.esp + 0x20u, c.edx);  // 0008736D mov [esp+0x20], edx
    if (int32_t(ua) <= 0) goto loc_000873AF;  // 00087371 jle 0x000873AF
loc_00087373:
    c.eax = c.esp + 0x1Cu;  // 00087373 lea eax, [esp+0x1C]
    W32(c.esp + 0x30u, c.eax);  // 00087377 mov [esp+0x30], eax
    c.ecx = c.esp + 0x20u;  // 0008737B lea ecx, [esp+0x20]
    c.eax = c.esp + 0x24u;  // 0008737F lea eax, [esp+0x24]
    W32(c.esp + 0x34u, c.ecx);  // 00087383 mov [esp+0x34], ecx
    c.ecx = R32(c.edi + 0x20u);  // 00087387 mov ecx, [edi+0x20]
    Push(c, c.eax);  // 0008738A push eax
    c.eax = c.esp + 0x2Cu;  // 0008738B lea eax, [esp+0x2C]
    W32(c.esp + 0x2Cu, c.esi);  // 0008738F mov [esp+0x2C], esi
    W32(c.esp + 0x30u, c.edi);  // 00087393 mov [esp+0x30], edi
    c.edx = R32(c.ecx);  // 00087397 mov edx, [ecx]
    Push(c, c.eax);  // 00087399 push eax
    CallAt(c, R32(c.edx + 0x3Cu), 0x0008739D);  // 0008739A call [edx+0x3C]
    c.eax = R32(c.ebp + 0x84u);  // 0008739D mov eax, [ebp+0x84]
    c.ebx = c.ebx + 1u;  // 000873A3 inc ebx
    c.edi = c.edi + 0x30u;  // 000873A4 add edi, 0x30
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_00087373;  // 000873A9 jl 0x00087373
    c.ecx = R32(c.esp + 0x18u);  // 000873AB mov ecx, [esp+0x18]
loc_000873AF:
    c.edx = R32(c.esp + 0x10u);  // 000873AF mov edx, [esp+0x10]
    c.edi = R32(c.esp + 0x14u);  // 000873B3 mov edi, [esp+0x14]
    c.ecx = c.ecx + 1u;  // 000873B7 inc ecx
    ua = c.ecx; ub = c.edx;
    W32(c.esp + 0x18u, c.ecx);  // 000873BA mov [esp+0x18], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_00087340;  // 000873BE jl 0x00087340
loc_000873C0:
    c.ecx = R32(c.esi + 0x60u);  // 000873C0 mov ecx, [esi+0x60]
    c.edx = R32(c.ecx + c.edi * 4);  // 000873C3 mov edx, [ecx+edi*4]
    Push(c, c.edx);  // 000873C6 push edx
    c.ecx = 0x903F9Cu;  // 000873C7 mov ecx, 0x903F9C
    CallAt(c, 0x0008F1A0, 0x000873D1);  // 000873CC call 0x0008F1A0
    c.eax = R32(c.esi + 0x60u);  // 000873D1 mov eax, [esi+0x60]
    W32(c.eax + c.edi * 4, 0x0u);  // 000873D4 mov dword ptr [eax+edi*4], 0x00
loc_000873DB:
    c.eax = R32(c.esi + 0x64u);  // 000873DB mov eax, [esi+0x64]
    c.edi = c.edi + 1u;  // 000873DE inc edi
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x14u, c.edi);  // 000873E1 mov [esp+0x14], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_00087300;  // 000873E5 jl 0x00087300
loc_000873EB:
    c.ecx = R32(c.esi + 0x64u);  // 000873EB mov ecx, [esi+0x64]
    c.edx = R32(c.esi + 0x6Cu);  // 000873EE mov edx, [esi+0x6C]
    c.eax = 0u;  // 000873F1 xor eax, eax
    ua = c.ecx;
    c.edx = c.edx + c.ecx * 4;  // 000873F5 lea edx, [edx+ecx*4]
    if (int32_t(ua) <= 0) goto loc_00087415;  // 000873F8 jle 0x00087415
    // 000873FA lea ebx, [ebx] (filler)
loc_00087400:
    c.ecx = R32(c.esi + 0x6Cu);  // 00087400 mov ecx, [esi+0x6C]
    c.ebx = R32(c.ecx + c.eax * 4);  // 00087403 mov ebx, [ecx+eax*4]
    c.ecx = c.ecx + c.eax * 4;  // 00087406 lea ecx, [ecx+eax*4]
    c.ebx = c.ebx - c.edx;  // 00087409 sub ebx, edx
    W32(c.ecx, c.ebx);  // 0008740B mov [ecx], ebx
    c.ecx = R32(c.esi + 0x64u);  // 0008740D mov ecx, [esi+0x64]
    c.eax = c.eax + 1u;  // 00087410 inc eax
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_00087400;  // 00087413 jl 0x00087400
loc_00087415:
    c.edi = Pop(c);  // 00087415 pop edi
    c.esi = Pop(c);  // 00087416 pop esi
    c.ebp = Pop(c);  // 00087417 pop ebp
    c.ebx = Pop(c);  // 00087418 pop ebx
    c.esp = c.esp + 0x28u;  // 00087419 add esp, 0x28
    return Ret(c);  // 0008741C ret
}

// NAL_AnimTrack_Dtor (00087420)
// NAL_AnimTrack_Dtor: the track's (ecx) entry in the shared table (0x00906810, 0x43 chains by its +0xc and its
// clip's +0x30) released, freed with its last user; its state (+0x14) destroyed, the base vtable set and the clip's
// (+0x10) user count (+0x3c) dropped
void NAL_AnimTrack_Dtor(X86Context& c) {
    Push(c, c.esi);  // 00087420 push esi
    c.esi = c.ecx;  // 00087421 mov esi, ecx
    c.ecx = R32(c.esi + 0x10u);  // 00087423 mov ecx, [esi+0x10]
    c.eax = R32(c.esi + 0xCu);  // 00087426 mov eax, [esi+0x0C]
    c.eax = c.eax >> 3u;  // 00087429 shr eax, 0x03
    W32(c.esi, 0x7C3258u);  // 0008742C mov dword ptr [esi], 0x7C3258
    c.eax = c.eax ^ R32(c.ecx + 0x30u);  // 00087432 xor eax, [ecx+0x30]
    c.eax = c.eax >> 3u;  // 00087435 shr eax, 0x03
    c.edx = 0u;  // 00087438 xor edx, edx
    c.ecx = 0x43u;  // 0008743A mov ecx, 0x43
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.ecx; if (!d) x86_trap(c, 0x8743F, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0x8743F, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0008743F div ecx
    c.eax = R32(0x906810u);  // 00087441 mov eax, [0x00906810]
    c.ecx = 0u;  // 00087446 xor ecx, ecx
    c.eax = R32(c.eax + c.edx * 4);  // 00087448 mov eax, [eax+edx*4]
    if (c.eax == 0) goto loc_00087491;  // 0008744D jz 0x00087491
    Push(c, c.edi);  // 0008744F push edi
    c.edi = R32(c.esi + 0x2Cu);  // 00087450 mov edi, [esi+0x2C]
loc_00087453:
    if (c.edi != c.eax) {  // 00087455 jz 0x00087462
        c.ecx = c.eax;  // 00087457 mov ecx, eax
        c.eax = R32(c.eax + 0x4u);  // 00087459 mov eax, [eax+0x04]
        if (c.eax != 0) goto loc_00087453;  // 0008745E jnz 0x00087453
        goto loc_00087490;  // 00087460 jmp 0x00087490
    }
    W32(c.edi, R32(c.edi) - 1u);  // 00087462 dec [edi]
    c.edi = R32(c.esi + 0x2Cu);  // 00087464 mov edi, [esi+0x2C]
    if (R32(c.edi) != 0x0u) goto loc_00087490;  // 0008746A jnz 0x00087490
    if (c.ecx != 0) {  // 0008746E jz 0x00087478
        c.edx = R32(c.eax + 0x4u);  // 00087470 mov edx, [eax+0x04]
        W32(c.ecx + 0x4u, c.edx);  // 00087473 mov [ecx+0x04], edx
        goto loc_00087484;  // 00087476 jmp 0x00087484
    }
    c.eax = R32(c.eax + 0x4u);  // 00087478 mov eax, [eax+0x04]
    c.ecx = R32(0x906810u);  // 0008747B mov ecx, [0x00906810]
    W32(c.ecx + c.edx * 4, c.eax);  // 00087481 mov [ecx+edx*4], eax
loc_00087484:
    c.edx = R32(c.esi + 0x2Cu);  // 00087484 mov edx, [esi+0x2C]
    Push(c, c.edx);  // 00087487 push edx
    CallAt(c, 0x000939B0, 0x0008748D);  // 00087488 call 0x000939B0
    c.esp = c.esp + 0x4u;  // 0008748D add esp, 0x04
loc_00087490:
    c.edi = Pop(c);  // 00087490 pop edi
loc_00087491:
    c.ecx = c.esi + 0x14u;  // 00087491 lea ecx, [esi+0x14]
    CallAt(c, 0x00086DA0, 0x00087499);  // 00087494 call 0x00086DA0
    W32(c.esi, 0x7C3250u);  // 00087499 mov dword ptr [esi], 0x7C3250
    c.esi = R32(c.esi + 0x10u);  // 0008749F mov esi, [esi+0x10]
    W32(c.esi + 0x3Cu, R32(c.esi + 0x3Cu) - 1u);  // 000874A2 dec [esi+0x3C]
    c.esi = Pop(c);  // 000874A5 pop esi
    return Ret(c);  // 000874A6 ret
}

// NAL_AnimTrack_DecodeBlock (000874B0)
// NAL_AnimTrack_DecodeBlock: block i (the first argument) of the track's (ecx) anim (+0x10; its +0x60 table of
// blocks of +0x68 frames, the last one short of the frame count +0x44) decoded from the first frame wanted (second
// argument): the cached block extended down to it (NAL_BlockCache_Extend) or a new one allocated
// (NAL_BlockCache_Alloc, the table's entry its owner) in the block cache 0x00903f9c, then frame by frame from the
// last (the type's +0x64 table as NAL_AnimTrack_EvaluateFrame) each channel given to its class: frames the block
// already held (from its +0x10) to the +0x20 virtual {request, cursor, &offset, frames}, the others to the +0x1c
// virtual {request, cursor, &offset, frames, the frame's size}; the cursor walks the block (past 0x20) and its pieces
// (+0x14, linked at +0, past 0x10) until they run out. The request {anim, channel, &type's +0xc4, &anim's +0x50}
// and the cursors live in the game's frame (its esp past the locals); the first argument's slot keeps the block,
// whose +0x10 becomes the first frame. eax that frame
void NAL_AnimTrack_DecodeBlock(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x40u;  // 000874B0 sub esp, 0x40
    Push(c, c.ebx);  // 000874B3 push ebx
    c.ebx = R32(c.esp + 0x48u);  // 000874B4 mov ebx, [esp+0x48]
    Push(c, c.ebp);  // 000874B8 push ebp
    Push(c, c.esi);  // 000874B9 push esi
    Push(c, c.edi);  // 000874BA push edi
    c.edi = R32(c.ecx + 0x10u);  // 000874BB mov edi, [ecx+0x10]
    c.ecx = R32(c.edi + 0x68u);  // 000874BE mov ecx, [edi+0x68]
    c.eax = R32(c.edi + 0x44u);  // 000874C1 mov eax, [edi+0x44]
    c.ebp = R32(c.edi + 0x30u);  // 000874C4 mov ebp, [edi+0x30]
    c.edx = c.ebx + 0x1u;  // 000874C7 lea edx, [ebx+0x01]
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(c.ecx));  // 000874CA imul edx, ecx
    ua = c.edx; ub = c.eax;
    W32(c.esp + 0x2Cu, c.ebp);  // 000874CF mov [esp+0x2C], ebp
    W32(c.esp + 0x10u, c.ecx);  // 000874D3 mov [esp+0x10], ecx
    if (int32_t(ua) > int32_t(ub)) {  // 000874D7 jle 0x000874E4
        c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(c.ebx));  // 000874D9 imul ecx, ebx
        c.eax = c.eax - c.ecx;  // 000874DC sub eax, ecx
        W32(c.esp + 0x10u, c.eax);  // 000874DE mov [esp+0x10], eax
        c.ecx = c.eax;  // 000874E2 mov ecx, eax
    }
    c.edx = R32(c.edi + 0x60u);  // 000874E4 mov edx, [edi+0x60]
    c.esi = R32(c.edx + c.ebx * 4);  // 000874E7 mov esi, [edx+ebx*4]
    ua = c.esi;
    c.eax = c.edx + c.ebx * 4;  // 000874EC lea eax, [edx+ebx*4]
    c.edx = R32(c.esp + 0x58u);  // 000874EF mov edx, [esp+0x58]
    W32(c.esp + 0x54u, c.esi);  // 000874F3 mov [esp+0x54], esi
    if (ua == 0) goto loc_00087511;  // 000874F7 jz 0x00087511
    if (int32_t(c.edx) >= int32_t(R32(c.esi + 0x10u))) goto loc_00087511;  // 000874FC jnl 0x00087511
    Push(c, c.ecx);  // 000874FE push ecx
    Push(c, c.edx);  // 000874FF push edx
    c.eax = c.edi + 0x58u;  // 00087500 lea eax, [edi+0x58]
    Push(c, c.eax);  // 00087503 push eax
    Push(c, c.esi);  // 00087504 push esi
    c.ecx = 0x903F9Cu;  // 00087505 mov ecx, 0x903F9C
    CallAt(c, 0x0008F380, 0x0008750F);  // 0008750A call 0x0008F380
    goto loc_00087528;  // 0008750F jmp 0x00087528
loc_00087511:
    Push(c, c.eax);  // 00087511 push eax
    Push(c, c.ecx);  // 00087512 push ecx
    Push(c, c.edx);  // 00087513 push edx
    c.ecx = c.edi + 0x58u;  // 00087514 lea ecx, [edi+0x58]
    Push(c, c.ecx);  // 00087517 push ecx
    c.ecx = 0x903F9Cu;  // 00087518 mov ecx, 0x903F9C
    CallAt(c, 0x0008F280, 0x00087522);  // 0008751D call 0x0008F280
    W32(c.esp + 0x54u, c.eax);  // 00087522 mov [esp+0x54], eax
    c.esi = c.eax;  // 00087526 mov esi, eax
loc_00087528:
    c.edx = R32(c.edi + 0x6Cu);  // 00087528 mov edx, [edi+0x6C]
    c.eax = R32(c.edx + c.ebx * 4);  // 0008752B mov eax, [edx+ebx*4]
    W32(c.esp + 0x28u, c.eax);  // 0008752E mov [esp+0x28], eax
    c.esi = c.esi + 0x20u;  // 00087532 add esi, 0x20
    W32(c.esp + 0x1Cu, c.esi);  // 00087535 mov [esp+0x1C], esi
    c.ecx = R32(c.ebp + 0xC4u);  // 00087539 mov ecx, [ebp+0xC4]
    W32(c.esp + 0x20u, c.ecx);  // 0008753F mov [esp+0x20], ecx
    c.edx = R32(c.edi + 0x50u);  // 00087543 mov edx, [edi+0x50]
    W32(c.esp + 0x24u, c.edx);  // 00087546 mov [esp+0x24], edx
    c.ebx = R32(c.ebp + 0x60u);  // 0008754A mov ebx, [ebp+0x60]
    c.ebx = c.ebx - 1u;  // 0008754D dec ebx
    c.eax = c.ebx + c.ebx * 4;  // 0008754E lea eax, [ebx+ebx*4]
    c.eax = c.eax << 2u;  // 00087551 shl eax, 0x02
    W32(c.esp + 0x14u, 0x0u);  // 00087554 mov dword ptr [esp+0x14], 0x00
    W32(c.esp + 0x18u, c.eax);  // 0008755C mov [esp+0x18], eax
    goto loc_00087566;  // 00087560 jmp 0x00087566
loc_00087562:
    c.eax = R32(c.esp + 0x18u);  // 00087562 mov eax, [esp+0x18]
loc_00087566:
    c.ecx = R32(c.ebp + 0x64u);  // 00087566 mov ecx, [ebp+0x64]
    c.ecx = c.ecx + c.eax;  // 00087569 add ecx, eax
    ua = c.ebx; ub = 0x1u;
    c.eax = R32(c.ecx + 0xCu);  // 0008756E mov eax, [ecx+0x0C]
    if (int32_t(ua) >= int32_t(ub)) {  // 00087571 jl 0x00087578
        c.ecx = R32(c.ecx - 0x8u);  // 00087573 mov ecx, [ecx-0x08]
        goto loc_0008757E;  // 00087576 jmp 0x0008757E
    }
    c.ecx = R32(c.ebp + 0x84u);  // 00087578 mov ecx, [ebp+0x84]
loc_0008757E:
    c.edx = R32(c.ebp + 0x88u);  // 0008757E mov edx, [ebp+0x88]
    c.esi = c.eax + c.eax * 2;  // 00087584 lea esi, [eax+eax*2]
    c.esi = c.esi << 4u;  // 00087587 shl esi, 0x04
    c.esi = c.esi + c.edx;  // 0008758A add esi, edx
    c.edx = R32(c.esp + 0x54u);  // 0008758C mov edx, [esp+0x54]
    c.edx = R32(c.edx + 0x10u);  // 00087590 mov edx, [edx+0x10]
    if (int32_t(c.edx) < 0) goto loc_000875EC;  // 00087595 jl 0x000875EC
    if (int32_t(c.ebx) < int32_t(c.edx)) goto loc_000875EC;  // 00087599 jl 0x000875EC
    if (int32_t(c.eax) >= int32_t(c.ecx)) goto loc_00087639;  // 0008759D jnl 0x00087639
    c.ecx = c.ecx - c.eax;  // 000875A3 sub ecx, eax
    c.ebp = c.ecx;  // 000875A5 mov ebp, ecx
    goto loc_000875B0;  // 000875A7 jmp 0x000875B0
loc_000875B0:
    c.eax = c.esp + 0x20u;  // 000875B0 lea eax, [esp+0x20]
    W32(c.esp + 0x38u, c.eax);  // 000875B4 mov [esp+0x38], eax
    c.eax = R32(c.esp + 0x10u);  // 000875B8 mov eax, [esp+0x10]
    Push(c, c.eax);  // 000875BC push eax
    c.eax = c.esp + 0x2Cu;  // 000875BD lea eax, [esp+0x2C]
    Push(c, c.eax);  // 000875C1 push eax
    c.ecx = c.esp + 0x2Cu;  // 000875C2 lea ecx, [esp+0x2C]
    c.eax = c.esp + 0x24u;  // 000875C6 lea eax, [esp+0x24]
    W32(c.esp + 0x44u, c.ecx);  // 000875CA mov [esp+0x44], ecx
    c.ecx = R32(c.esi + 0x20u);  // 000875CE mov ecx, [esi+0x20]
    Push(c, c.eax);  // 000875D1 push eax
    c.eax = c.esp + 0x3Cu;  // 000875D2 lea eax, [esp+0x3C]
    W32(c.esp + 0x3Cu, c.edi);  // 000875D6 mov [esp+0x3C], edi
    W32(c.esp + 0x40u, c.esi);  // 000875DA mov [esp+0x40], esi
    c.edx = R32(c.ecx);  // 000875DE mov edx, [ecx]
    Push(c, c.eax);  // 000875E0 push eax
    CallAt(c, R32(c.edx + 0x20u), 0x000875E4);  // 000875E1 call [edx+0x20]
    c.esi = c.esi + 0x30u;  // 000875E4 add esi, 0x30
    c.ebp = c.ebp - 1u;  // 000875E7 dec ebp
    if (c.ebp != 0) goto loc_000875B0;  // 000875E8 jnz 0x000875B0
    goto loc_00087635;  // 000875EA jmp 0x00087635
loc_000875EC:
    if (int32_t(c.eax) >= int32_t(c.ecx)) goto loc_00087639;  // 000875EE jnl 0x00087639
    c.ecx = c.ecx - c.eax;  // 000875F0 sub ecx, eax
    c.ebp = c.ecx;  // 000875F2 mov ebp, ecx
loc_000875F4:
    c.edx = c.esp + 0x24u;  // 000875F4 lea edx, [esp+0x24]
    W32(c.esp + 0x4Cu, c.edx);  // 000875F8 mov [esp+0x4C], edx
    c.edx = R32(c.edi + 0x5Cu);  // 000875FC mov edx, [edi+0x5C]
    c.ecx = c.esp + 0x20u;  // 000875FF lea ecx, [esp+0x20]
    W32(c.esp + 0x48u, c.ecx);  // 00087603 mov [esp+0x48], ecx
    c.ecx = R32(c.esi + 0x20u);  // 00087607 mov ecx, [esi+0x20]
    W32(c.esp + 0x40u, c.edi);  // 0008760A mov [esp+0x40], edi
    W32(c.esp + 0x44u, c.esi);  // 0008760E mov [esp+0x44], esi
    c.edx = R32(c.edx + c.ebx * 4);  // 00087612 mov edx, [edx+ebx*4]
    c.eax = R32(c.ecx);  // 00087615 mov eax, [ecx]
    Push(c, c.edx);  // 00087617 push edx
    c.edx = R32(c.esp + 0x14u);  // 00087618 mov edx, [esp+0x14]
    Push(c, c.edx);  // 0008761C push edx
    c.edx = c.esp + 0x30u;  // 0008761D lea edx, [esp+0x30]
    Push(c, c.edx);  // 00087621 push edx
    c.edx = c.esp + 0x28u;  // 00087622 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00087626 push edx
    c.edx = c.esp + 0x50u;  // 00087627 lea edx, [esp+0x50]
    Push(c, c.edx);  // 0008762B push edx
    CallAt(c, R32(c.eax + 0x1Cu), 0x0008762F);  // 0008762C call [eax+0x1C]
    c.esi = c.esi + 0x30u;  // 0008762F add esi, 0x30
    c.ebp = c.ebp - 1u;  // 00087632 dec ebp
    if (c.ebp != 0) goto loc_000875F4;  // 00087633 jnz 0x000875F4
loc_00087635:
    c.ebp = R32(c.esp + 0x2Cu);  // 00087635 mov ebp, [esp+0x2C]
loc_00087639:
    c.edx = R32(c.esp + 0x18u);  // 00087639 mov edx, [esp+0x18]
    c.eax = R32(c.esp + 0x14u);  // 0008763D mov eax, [esp+0x14]
    c.edx = c.edx - 0x14u;  // 00087641 sub edx, 0x14
    c.ebx = c.ebx - 1u;  // 00087644 dec ebx
    ua = c.eax;
    W32(c.esp + 0x18u, c.edx);  // 00087647 mov [esp+0x18], edx
    if (ua != 0) {  // 0008764B jz 0x00087655
        c.eax = R32(c.eax);  // 0008764D mov eax, [eax]
        W32(c.esp + 0x14u, c.eax);  // 0008764F mov [esp+0x14], eax
        goto loc_00087662;  // 00087653 jmp 0x00087662
    }
    c.eax = R32(c.esp + 0x54u);  // 00087655 mov eax, [esp+0x54]
    c.ecx = R32(c.eax + 0x14u);  // 00087659 mov ecx, [eax+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 0008765C mov [esp+0x14], ecx
    c.eax = c.ecx;  // 00087660 mov eax, ecx
loc_00087662:
    ua = c.eax;
    c.edx = c.eax + 0x10u;  // 00087664 lea edx, [eax+0x10]
    W32(c.esp + 0x1Cu, c.edx);  // 00087667 mov [esp+0x1C], edx
    if (ua != 0) goto loc_00087562;  // 0008766B jnz 0x00087562
    c.eax = R32(c.esp + 0x58u);  // 00087671 mov eax, [esp+0x58]
    c.ecx = R32(c.esp + 0x54u);  // 00087675 mov ecx, [esp+0x54]
    c.edi = Pop(c);  // 00087679 pop edi
    c.esi = Pop(c);  // 0008767A pop esi
    c.ebp = Pop(c);  // 0008767B pop ebp
    W32(c.ecx + 0x10u, c.eax);  // 0008767C mov [ecx+0x10], eax
    c.ebx = Pop(c);  // 0008767F pop ebx
    c.esp = c.esp + 0x40u;  // 00087680 add esp, 0x40
    return Ret(c, 0x8);  // 00087683 ret 0x08
}

// NAL_AnimTrack_EvaluateFrame (00087690)
// NAL_AnimTrack_EvaluateFrame: the track's (ecx) clip (+0x10) frames from the last down to the first wanted (sixth
// argument), through its type (the clip's +0x30): first, when the track's state type (+0xc) differs, each of that
// type's channels converted by its class's copy virtual (+0x38) with cursors from the first and fourth arguments;
// then for each frame, its channels (the frame table +0x64: from its +0xc to the previous entry's, +0x84 below frame
// 1) given to their class's +0x24 virtual with a request {clip, channel, &type's +0xc4, &clip's +0x50}, the first
// argument, the frame cursor (a frame's size from the clip's +0x5c table times the stride, third argument, into the
// block: the second argument past 0x20 for the last frame, then its pieces (+0x14, linked at +0) past 0x10), the
// fourth and fifth. The cursors and the request live in the game's frame (its esp past the locals). eax the last
// piece (the first frame's cursor when no frame is wanted)
void NAL_AnimTrack_EvaluateFrame(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x28u;  // 00087690 sub esp, 0x28
    Push(c, c.ebx);  // 00087693 push ebx
    c.ebx = R32(c.ecx + 0x10u);  // 00087694 mov ebx, [ecx+0x10]
    c.edx = R32(c.ebx + 0x30u);  // 00087697 mov edx, [ebx+0x30]
    c.eax = R32(c.edx + 0xC4u);  // 0008769A mov eax, [edx+0xC4]
    Push(c, c.ebp);  // 000876A0 push ebp
    Push(c, c.esi);  // 000876A1 push esi
    c.esi = R32(c.ecx + 0xCu);  // 000876A2 mov esi, [ecx+0x0C]
    ua = c.esi; ub = c.edx;
    W32(c.esp + 0x1Cu, c.eax);  // 000876A7 mov [esp+0x1C], eax
    c.eax = R32(c.ebx + 0x50u);  // 000876AB mov eax, [ebx+0x50]
    Push(c, c.edi);  // 000876AE push edi
    W32(c.esp + 0x14u, c.edx);  // 000876AF mov [esp+0x14], edx
    W32(c.esp + 0x24u, c.eax);  // 000876B3 mov [esp+0x24], eax
    if (ua == ub) goto loc_00087705;  // 000876B7 jz 0x00087705
    c.eax = R32(c.esp + 0x3Cu);  // 000876B9 mov eax, [esp+0x3C]
    c.ecx = R32(c.esp + 0x48u);  // 000876BD mov ecx, [esp+0x48]
    c.edi = R32(c.esi + 0x88u);  // 000876C1 mov edi, [esi+0x88]
    W32(c.esp + 0x10u, c.eax);  // 000876C7 mov [esp+0x10], eax
    c.eax = R32(c.esi + 0x84u);  // 000876CB mov eax, [esi+0x84]
    c.ebp = 0u;  // 000876D1 xor ebp, ebp
    ua = c.eax;
    W32(c.esp + 0x18u, c.ecx);  // 000876D5 mov [esp+0x18], ecx
    if (int32_t(ua) <= 0) goto loc_00087705;  // 000876D9 jle 0x00087705
    goto loc_000876E0;  // 000876DB jmp 0x000876E0
loc_000876E0:
    c.ecx = R32(c.edi + 0x20u);  // 000876E0 mov ecx, [edi+0x20]
    c.edx = R32(c.ecx);  // 000876E3 mov edx, [ecx]
    c.eax = c.esp + 0x18u;  // 000876E5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 000876E9 push eax
    c.eax = c.esp + 0x14u;  // 000876EA lea eax, [esp+0x14]
    Push(c, c.eax);  // 000876EE push eax
    Push(c, c.edi);  // 000876EF push edi
    CallAt(c, R32(c.edx + 0x38u), 0x000876F3);  // 000876F0 call [edx+0x38]
    c.eax = R32(c.esi + 0x84u);  // 000876F3 mov eax, [esi+0x84]
    c.ebp = c.ebp + 1u;  // 000876F9 inc ebp
    c.edi = c.edi + 0x30u;  // 000876FA add edi, 0x30
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_000876E0;  // 000876FF jl 0x000876E0
    c.edx = R32(c.esp + 0x14u);  // 00087701 mov edx, [esp+0x14]
loc_00087705:
    c.edi = R32(c.edx + 0x60u);  // 00087705 mov edi, [edx+0x60]
    c.ecx = R32(c.ebx + 0x5Cu);  // 00087708 mov ecx, [ebx+0x5C]
    c.eax = R32(c.ecx + c.edi * 4 - 0x4u);  // 0008770B mov eax, [ecx+edi*4-0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.esp + 0x44u)));  // 0008770F imul eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x40u);  // 00087714 mov ecx, [esp+0x40]
    c.edi = c.edi - 1u;  // 00087718 dec edi
    c.eax = c.eax + c.ecx * 1 + 0x20u;  // 00087719 lea eax, [eax+ecx*1+0x20]
    W32(c.esp + 0x1Cu, c.eax);  // 0008771D mov [esp+0x1C], eax
    ua = c.edi; ub = R32(c.esp + 0x50u);
    W32(c.esp + 0x10u, 0x0u);  // 00087725 mov dword ptr [esp+0x10], 0x00
    if (int32_t(ua) < int32_t(ub)) goto loc_000877F7;  // 0008772D jl 0x000877F7
    c.ebp = c.edi + c.edi * 4;  // 00087733 lea ebp, [edi+edi*4]
    c.ebp = c.ebp << 2u;  // 00087736 shl ebp, 0x02
    W32(c.esp + 0x18u, c.ebp);  // 00087739 mov [esp+0x18], ebp
    // 0008773D lea ecx, [ecx] (filler)
loc_00087740:
    c.ecx = R32(c.edx + 0x64u);  // 00087740 mov ecx, [edx+0x64]
    c.eax = R32(c.ecx + c.ebp * 1 + 0xCu);  // 00087743 mov eax, [ecx+ebp*1+0x0C]
    c.ecx = c.ecx + c.ebp;  // 00087747 add ecx, ebp
    if (int32_t(c.edi) >= int32_t(0x1u)) {  // 0008774C jl 0x00087753
        c.ecx = R32(c.ecx - 0x8u);  // 0008774E mov ecx, [ecx-0x08]
        goto loc_00087759;  // 00087751 jmp 0x00087759
    }
    c.ecx = R32(c.edx + 0x84u);  // 00087753 mov ecx, [edx+0x84]
loc_00087759:
    c.esi = c.eax + c.eax * 2;  // 00087759 lea esi, [eax+eax*2]
    c.esi = c.esi << 4u;  // 0008775C shl esi, 0x04
    c.esi = c.esi + R32(c.edx + 0x88u);  // 0008775F add esi, [edx+0x88]
    if (int32_t(c.eax) >= int32_t(c.ecx)) goto loc_000877B7;  // 00087767 jnl 0x000877B7
    c.ecx = c.ecx - c.eax;  // 00087769 sub ecx, eax
    c.ebp = c.ecx;  // 0008776B mov ebp, ecx
    // 0008776D lea ecx, [ecx] (filler)
loc_00087770:
    c.ecx = R32(c.esi + 0x20u);  // 00087770 mov ecx, [esi+0x20]
    c.eax = c.esp + 0x24u;  // 00087773 lea eax, [esp+0x24]
    W32(c.esp + 0x34u, c.eax);  // 00087777 mov [esp+0x34], eax
    c.eax = R32(c.esp + 0x4Cu);  // 0008777B mov eax, [esp+0x4C]
    Push(c, c.eax);  // 0008777F push eax
    c.eax = R32(c.esp + 0x4Cu);  // 00087780 mov eax, [esp+0x4C]
    Push(c, c.eax);  // 00087784 push eax
    c.eax = c.esp + 0x24u;  // 00087785 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00087789 push eax
    c.eax = R32(c.esp + 0x48u);  // 0008778A mov eax, [esp+0x48]
    Push(c, c.eax);  // 0008778E push eax
    c.edx = c.esp + 0x30u;  // 0008778F lea edx, [esp+0x30]
    c.eax = c.esp + 0x38u;  // 00087793 lea eax, [esp+0x38]
    W32(c.esp + 0x38u, c.ebx);  // 00087797 mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.esi);  // 0008779B mov [esp+0x3C], esi
    W32(c.esp + 0x40u, c.edx);  // 0008779F mov [esp+0x40], edx
    c.edx = R32(c.ecx);  // 000877A3 mov edx, [ecx]
    Push(c, c.eax);  // 000877A5 push eax
    CallAt(c, R32(c.edx + 0x24u), 0x000877A9);  // 000877A6 call [edx+0x24]
    c.esi = c.esi + 0x30u;  // 000877A9 add esi, 0x30
    c.ebp = c.ebp - 1u;  // 000877AC dec ebp
    if (c.ebp != 0) goto loc_00087770;  // 000877AD jnz 0x00087770
    c.ebp = R32(c.esp + 0x18u);  // 000877AF mov ebp, [esp+0x18]
    c.edx = R32(c.esp + 0x14u);  // 000877B3 mov edx, [esp+0x14]
loc_000877B7:
    c.eax = R32(c.esp + 0x10u);  // 000877B7 mov eax, [esp+0x10]
    c.ebp = c.ebp - 0x14u;  // 000877BB sub ebp, 0x14
    c.edi = c.edi - 1u;  // 000877BE dec edi
    ua = c.eax;
    W32(c.esp + 0x18u, c.ebp);  // 000877C1 mov [esp+0x18], ebp
    if (ua != 0) {  // 000877C5 jz 0x000877CB
        c.ecx = R32(c.eax);  // 000877C7 mov ecx, [eax]
        goto loc_000877D2;  // 000877C9 jmp 0x000877D2
    }
    c.eax = R32(c.esp + 0x40u);  // 000877CB mov eax, [esp+0x40]
    c.ecx = R32(c.eax + 0x14u);  // 000877CF mov ecx, [eax+0x14]
loc_000877D2:
    c.eax = R32(c.ebx + 0x5Cu);  // 000877D2 mov eax, [ebx+0x5C]
    W32(c.esp + 0x10u, c.ecx);  // 000877D5 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + c.edi * 4);  // 000877D9 mov ecx, [eax+edi*4]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(R32(c.esp + 0x44u)));  // 000877DC imul ecx, [esp+0x44]
    c.eax = R32(c.esp + 0x10u);  // 000877E1 mov eax, [esp+0x10]
    c.ecx = c.ecx + c.eax * 1 + 0x10u;  // 000877E5 lea ecx, [ecx+eax*1+0x10]
    ua = c.edi; ub = R32(c.esp + 0x50u);
    W32(c.esp + 0x1Cu, c.ecx);  // 000877ED mov [esp+0x1C], ecx
    if (int32_t(ua) >= int32_t(ub)) goto loc_00087740;  // 000877F1 jnl 0x00087740
loc_000877F7:
    c.edi = Pop(c);  // 000877F7 pop edi
    c.esi = Pop(c);  // 000877F8 pop esi
    c.ebp = Pop(c);  // 000877F9 pop ebp
    c.ebx = Pop(c);  // 000877FA pop ebx
    c.esp = c.esp + 0x28u;  // 000877FB add esp, 0x28
    return Ret(c, 0x18);  // 000877FE ret 0x18
}

// NAL_AnimTrack_SampleFrame (00087810)
// NAL_AnimTrack_SampleFrame: the track's (ecx) frame (first argument) sampled: its block (the frame over the clip's
// block length +0x68, from the clip's block table +0x60) touched in the block cache (0x00903f9c) when it is decoded
// up to the last frame (fourth argument), decoded otherwise (0x000874b0); then NAL_AnimTrack_EvaluateFrame on the
// output (second argument's data) with the remainder, the third argument's data and the track's shared entry; the
// output's +4 set to the last frame. The remainder is left in the first argument's slot; eax is the evaluation's
void NAL_AnimTrack_SampleFrame(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 00087810 mov eax, [esp+0x04]
    Push(c, c.ebx);  // 00087814 push ebx
    Push(c, c.ebp);  // 00087815 push ebp
    Push(c, c.esi);  // 00087816 push esi
    c.esi = c.ecx;  // 00087817 mov esi, ecx
    Push(c, c.edi);  // 00087819 push edi
    c.edi = R32(c.esi + 0x10u);  // 0008781A mov edi, [esi+0x10]
    c.ecx = R32(c.edi + 0x68u);  // 0008781D mov ecx, [edi+0x68]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00087820 cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x87821, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x87821, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x87821, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 00087821 idiv ecx
    c.ebp = R32(c.esp + 0x20u);  // 00087823 mov ebp, [esp+0x20]
    c.ebx = c.eax;  // 00087827 mov ebx, eax
    c.eax = R32(c.edi + 0x60u);  // 00087829 mov eax, [edi+0x60]
    c.eax = R32(c.eax + c.ebx * 4);  // 0008782C mov eax, [eax+ebx*4]
    ua = c.eax;
    W32(c.esp + 0x14u, c.edx);  // 00087831 mov [esp+0x14], edx
    if (ua == 0) goto loc_00087849;  // 00087835 jz 0x00087849
    if (int32_t(R32(c.eax + 0x10u)) > int32_t(c.ebp)) goto loc_00087849;  // 0008783A jnle 0x00087849
    Push(c, c.eax);  // 0008783C push eax
    c.ecx = 0x903F9Cu;  // 0008783D mov ecx, 0x903F9C
    CallAt(c, 0x0008F220, 0x00087847);  // 00087842 call 0x0008F220
    goto loc_00087852;  // 00087847 jmp 0x00087852
loc_00087849:
    Push(c, c.ebp);  // 00087849 push ebp
    Push(c, c.ebx);  // 0008784A push ebx
    c.ecx = c.esi;  // 0008784B mov ecx, esi
    CallAt(c, 0x000874B0, 0x00087852);  // 0008784D call 0x000874B0
loc_00087852:
    c.ecx = R32(c.esi + 0x2Cu);  // 00087852 mov ecx, [esi+0x2C]
    c.edx = R32(c.ecx + 0x10u);  // 00087855 mov edx, [ecx+0x10]
    c.eax = R32(c.esp + 0x1Cu);  // 00087858 mov eax, [esp+0x1C]
    c.ecx = R32(c.eax + 0x8u);  // 0008785C mov ecx, [eax+0x08]
    c.eax = R32(c.edi + 0x60u);  // 0008785F mov eax, [edi+0x60]
    c.edi = R32(c.esp + 0x18u);  // 00087862 mov edi, [esp+0x18]
    Push(c, c.ebp);  // 00087866 push ebp
    Push(c, c.edx);  // 00087867 push edx
    c.edx = R32(c.esp + 0x1Cu);  // 00087868 mov edx, [esp+0x1C]
    Push(c, c.ecx);  // 0008786C push ecx
    c.ecx = R32(c.eax + c.ebx * 4);  // 0008786D mov ecx, [eax+ebx*4]
    Push(c, c.edx);  // 00087870 push edx
    c.edx = R32(c.edi + 0x8u);  // 00087871 mov edx, [edi+0x08]
    Push(c, c.ecx);  // 00087874 push ecx
    Push(c, c.edx);  // 00087875 push edx
    c.ecx = c.esi;  // 00087876 mov ecx, esi
    CallAt(c, 0x00087690, 0x0008787D);  // 00087878 call 0x00087690
    W32(c.edi + 0x4u, c.ebp);  // 0008787D mov [edi+0x04], ebp
    c.edi = Pop(c);  // 00087880 pop edi
    c.esi = Pop(c);  // 00087881 pop esi
    c.ebp = Pop(c);  // 00087882 pop ebp
    c.ebx = Pop(c);  // 00087883 pop ebx
    return Ret(c, 0x10);  // 00087884 ret 0x10
}

// NAL_AnimState_Blend (00087890)
// NAL_AnimState_Blend: out (first argument) the blend of states a and b (third and fourth) by a weight (second): at
// the earlier of their frames, each channel both have blended by its class's +8 virtual (id +0x28, data offsets
// +0x2c), the rest copied from the earlier state. The argument slots of a and b end as cursors (a's first holds
// the blended count). eax as the game leaves it
void NAL_AnimState_Blend(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00087890 push ecx
    c.eax = R32(c.esp + 0x14u);  // 00087891 mov eax, [esp+0x14]
    c.eax = R32(c.eax + 0x4u);  // 00087895 mov eax, [eax+0x04]
    Push(c, c.ebx);  // 00087898 push ebx
    Push(c, c.ebp);  // 00087899 push ebp
    Push(c, c.esi);  // 0008789A push esi
    Push(c, c.edi);  // 0008789B push edi
    c.edi = R32(c.esp + 0x20u);  // 0008789C mov edi, [esp+0x20]
    c.ecx = R32(c.edi + 0x4u);  // 000878A0 mov ecx, [edi+0x04]
    ua = c.ecx; ub = c.eax;
    c.edx = c.ecx;  // 000878A5 mov edx, ecx
    if (int32_t(ua) <= int32_t(ub)) c.edx = c.eax;  // 000878A7 cmovle edx, eax
    if (int32_t(c.ecx) < int32_t(c.eax)) c.eax = c.ecx;  // 000878AC cmovl eax, ecx
    c.ecx = R32(c.esp + 0x18u);  // 000878AF mov ecx, [esp+0x18]
    W32(c.ecx + 0x4u, c.eax);  // 000878B3 mov [ecx+0x04], eax
    c.eax = R32(c.edi);  // 000878B6 mov eax, [edi]
    c.ecx = c.edx - 0x1u;  // 000878B8 lea ecx, [edx-0x01]
    ua = c.ecx;
    W32(c.esp + 0x10u, c.eax);  // 000878BD mov [esp+0x10], eax
    if (int32_t(ua) >= 0) {  // 000878C1 jl 0x000878CF
        c.ecx = R32(c.eax + 0x64u);  // 000878C3 mov ecx, [eax+0x64]
        c.edx = c.edx + c.edx * 4;  // 000878C6 lea edx, [edx+edx*4]
        c.ebx = R32(c.ecx + c.edx * 4 - 0x8u);  // 000878C9 mov ebx, [ecx+edx*4-0x08]
        goto loc_000878D5;  // 000878CD jmp 0x000878D5
    }
    c.ebx = R32(c.eax + 0x84u);  // 000878CF mov ebx, [eax+0x84]
loc_000878D5:
    c.esi = R32(c.eax + 0x88u);  // 000878D5 mov esi, [eax+0x88]
    c.ebp = 0u;  // 000878DB xor ebp, ebp
    if (int32_t(c.ebx) <= 0) goto loc_00087921;  // 000878DF jle 0x00087921
    W32(c.esp + 0x20u, c.ebx);  // 000878E1 mov [esp+0x20], ebx
loc_000878E5:
    c.ebp = R32(c.esp + 0x1Cu);  // 000878E5 mov ebp, [esp+0x1C]
    c.eax = R32(c.esi + 0x2Cu);  // 000878E9 mov eax, [esi+0x2C]
    c.ecx = R32(c.esi + 0x20u);  // 000878EC mov ecx, [esi+0x20]
    Push(c, c.ebp);  // 000878EF push ebp
    c.ebp = R32(c.esp + 0x28u);  // 000878F0 mov ebp, [esp+0x28]
    c.ebp = R32(c.ebp + 0x8u);  // 000878F4 mov ebp, [ebp+0x08]
    c.edx = R32(c.ecx);  // 000878F7 mov edx, [ecx]
    c.ebp = c.ebp + c.eax;  // 000878F9 add ebp, eax
    Push(c, c.ebp);  // 000878FB push ebp
    c.ebp = R32(c.edi + 0x8u);  // 000878FC mov ebp, [edi+0x08]
    c.ebp = c.ebp + c.eax;  // 000878FF add ebp, eax
    Push(c, c.ebp);  // 00087901 push ebp
    c.ebp = R32(c.esp + 0x24u);  // 00087902 mov ebp, [esp+0x24]
    c.ebp = R32(c.ebp + 0x8u);  // 00087906 mov ebp, [ebp+0x08]
    c.ebp = c.ebp + c.eax;  // 00087909 add ebp, eax
    c.eax = R32(c.esi + 0x28u);  // 0008790B mov eax, [esi+0x28]
    Push(c, c.ebp);  // 0008790E push ebp
    Push(c, c.eax);  // 0008790F push eax
    CallAt(c, R32(c.edx + 0x8u), 0x00087913);  // 00087910 call [edx+0x08]
    c.esi = c.esi + 0x30u;  // 00087913 add esi, 0x30
    c.ebx = c.ebx - 1u;  // 00087916 dec ebx
    if (c.ebx != 0) goto loc_000878E5;  // 00087917 jnz 0x000878E5
    c.ebp = R32(c.esp + 0x20u);  // 00087919 mov ebp, [esp+0x20]
    c.eax = R32(c.esp + 0x10u);  // 0008791D mov eax, [esp+0x10]
loc_00087921:
    c.ebx = R32(c.esp + 0x24u);  // 00087921 mov ebx, [esp+0x24]
    c.ecx = R32(c.edi + 0x4u);  // 00087925 mov ecx, [edi+0x04]
    c.edx = R32(c.ebx + 0x4u);  // 00087928 mov edx, [ebx+0x04]
    if (int32_t(c.ecx) <= int32_t(c.edx)) {  // 0008792D jnle 0x00087942
        c.edx = c.ecx - 0x1u;  // 0008792F lea edx, [ecx-0x01]
        if (int32_t(c.edx) < 0) goto loc_00087957;  // 00087934 jl 0x00087957
        c.edx = R32(c.eax + 0x64u);  // 00087936 mov edx, [eax+0x64]
        c.ecx = c.ecx + c.ecx * 4;  // 00087939 lea ecx, [ecx+ecx*4]
        c.eax = R32(c.edx + c.ecx * 4 - 0x8u);  // 0008793C mov eax, [edx+ecx*4-0x08]
        goto loc_0008795D;  // 00087940 jmp 0x0008795D
    }
    c.ecx = c.edx - 0x1u;  // 00087942 lea ecx, [edx-0x01]
    ua = c.ecx;
    c.edi = c.ebx;  // 00087947 mov edi, ebx
    if (int32_t(ua) < 0) goto loc_00087957;  // 00087949 jl 0x00087957
    c.eax = R32(c.eax + 0x64u);  // 0008794B mov eax, [eax+0x64]
    c.edx = c.edx + c.edx * 4;  // 0008794E lea edx, [edx+edx*4]
    c.eax = R32(c.eax + c.edx * 4 - 0x8u);  // 00087951 mov eax, [eax+edx*4-0x08]
    goto loc_0008795D;  // 00087955 jmp 0x0008795D
loc_00087957:
    c.eax = R32(c.eax + 0x84u);  // 00087957 mov eax, [eax+0x84]
loc_0008795D:
    if (int32_t(c.ebp) >= int32_t(c.eax)) goto loc_00087997;  // 0008795F jnl 0x00087997
    c.eax = c.eax - c.ebp;  // 00087961 sub eax, ebp
    c.ebx = c.eax;  // 00087963 mov ebx, eax
loc_00087965:
    c.eax = R32(c.esi + 0x2Cu);  // 00087965 mov eax, [esi+0x2C]
    c.ecx = R32(c.edi + 0x8u);  // 00087968 mov ecx, [edi+0x08]
    c.edx = R32(c.esp + 0x18u);  // 0008796B mov edx, [esp+0x18]
    c.ecx = c.ecx + c.eax;  // 0008796F add ecx, eax
    W32(c.esp + 0x24u, c.ecx);  // 00087971 mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0x8u);  // 00087975 mov ecx, [edx+0x08]
    c.ecx = c.ecx + c.eax;  // 00087978 add ecx, eax
    c.eax = c.esp + 0x24u;  // 0008797A lea eax, [esp+0x24]
    Push(c, c.eax);  // 0008797E push eax
    W32(c.esp + 0x24u, c.ecx);  // 0008797F mov [esp+0x24], ecx
    c.ecx = R32(c.esi + 0x20u);  // 00087983 mov ecx, [esi+0x20]
    c.edx = R32(c.ecx);  // 00087986 mov edx, [ecx]
    c.eax = c.esp + 0x24u;  // 00087988 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0008798C push eax
    Push(c, c.esi);  // 0008798D push esi
    CallAt(c, R32(c.edx + 0x38u), 0x00087991);  // 0008798E call [edx+0x38]
    c.esi = c.esi + 0x30u;  // 00087991 add esi, 0x30
    c.ebx = c.ebx - 1u;  // 00087994 dec ebx
    if (c.ebx != 0) goto loc_00087965;  // 00087995 jnz 0x00087965
loc_00087997:
    c.edi = Pop(c);  // 00087997 pop edi
    c.esi = Pop(c);  // 00087998 pop esi
    c.ebp = Pop(c);  // 00087999 pop ebp
    c.ebx = Pop(c);  // 0008799A pop ebx
    c.ecx = Pop(c);  // 0008799B pop ecx
    return Ret(c);  // 0008799C ret
}

// NAL_AnimState_BlendWeighted (000879A0)
// NAL_AnimState_BlendWeighted: out (first argument) the blend of states a and b (second and third) with the
// per-channel weights of the blender (ecx: its +8, a cursor the channels' +0xc virtual advances): at the later of
// their frames each channel blended, the rest copied as in NAL_AnimState_Blend. The argument slots end as cursors
// (a's first holds the blended count). eax as the game leaves it
void NAL_AnimState_BlendWeighted(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 000879A0 sub esp, 0x08
    c.eax = R32(c.esp + 0x14u);  // 000879A3 mov eax, [esp+0x14]
    c.eax = R32(c.eax + 0x4u);  // 000879A7 mov eax, [eax+0x04]
    Push(c, c.ebx);  // 000879AA push ebx
    Push(c, c.ebp);  // 000879AB push ebp
    c.ebp = R32(c.esp + 0x14u);  // 000879AC mov ebp, [esp+0x14]
    Push(c, c.esi);  // 000879B0 push esi
    Push(c, c.edi);  // 000879B1 push edi
    c.edi = R32(c.esp + 0x20u);  // 000879B2 mov edi, [esp+0x20]
    c.edx = R32(c.edi + 0x4u);  // 000879B6 mov edx, [edi+0x04]
    ua = c.edx; ub = c.eax;
    c.esi = c.edx;  // 000879BB mov esi, edx
    if (int32_t(ua) <= int32_t(ub)) c.esi = c.eax;  // 000879BD cmovle esi, eax
    if (int32_t(c.edx) > int32_t(c.eax)) c.eax = c.edx;  // 000879C2 cmovnle eax, edx
    W32(c.ebp + 0x4u, c.eax);  // 000879C5 mov [ebp+0x04], eax
    c.eax = R32(c.edi);  // 000879C8 mov eax, [edi]
    c.ecx = R32(c.ecx + 0x8u);  // 000879CA mov ecx, [ecx+0x08]
    c.edx = c.esi - 0x1u;  // 000879CD lea edx, [esi-0x01]
    ua = c.edx;
    W32(c.esp + 0x14u, c.eax);  // 000879D2 mov [esp+0x14], eax
    W32(c.esp + 0x10u, c.ecx);  // 000879D6 mov [esp+0x10], ecx
    if (int32_t(ua) >= 0) {  // 000879DA jl 0x000879E8
        c.edx = R32(c.eax + 0x64u);  // 000879DC mov edx, [eax+0x64]
        c.ecx = c.esi + c.esi * 4;  // 000879DF lea ecx, [esi+esi*4]
        c.ebx = R32(c.edx + c.ecx * 4 - 0x8u);  // 000879E2 mov ebx, [edx+ecx*4-0x08]
        goto loc_000879EE;  // 000879E6 jmp 0x000879EE
    }
    c.ebx = R32(c.eax + 0x84u);  // 000879E8 mov ebx, [eax+0x84]
loc_000879EE:
    ua = c.ebx;
    c.esi = R32(c.eax + 0x88u);  // 000879F0 mov esi, [eax+0x88]
    W32(c.esp + 0x20u, 0x0u);  // 000879F6 mov dword ptr [esp+0x20], 0x00
    if (int32_t(ua) <= 0) goto loc_00087A40;  // 000879FE jle 0x00087A40
    W32(c.esp + 0x20u, c.ebx);  // 00087A00 mov [esp+0x20], ebx
loc_00087A04:
    c.eax = R32(c.esi + 0x2Cu);  // 00087A04 mov eax, [esi+0x2C]
    c.ecx = R32(c.esi + 0x20u);  // 00087A07 mov ecx, [esi+0x20]
    c.edx = R32(c.ecx);  // 00087A0A mov edx, [ecx]
    c.ebp = c.esp + 0x10u;  // 00087A0C lea ebp, [esp+0x10]
    Push(c, c.ebp);  // 00087A10 push ebp
    c.ebp = R32(c.esp + 0x28u);  // 00087A11 mov ebp, [esp+0x28]
    c.ebp = R32(c.ebp + 0x8u);  // 00087A15 mov ebp, [ebp+0x08]
    c.ebp = c.ebp + c.eax;  // 00087A18 add ebp, eax
    Push(c, c.ebp);  // 00087A1A push ebp
    c.ebp = R32(c.edi + 0x8u);  // 00087A1B mov ebp, [edi+0x08]
    c.ebp = c.ebp + c.eax;  // 00087A1E add ebp, eax
    Push(c, c.ebp);  // 00087A20 push ebp
    c.ebp = R32(c.esp + 0x28u);  // 00087A21 mov ebp, [esp+0x28]
    c.ebp = R32(c.ebp + 0x8u);  // 00087A25 mov ebp, [ebp+0x08]
    c.ebp = c.ebp + c.eax;  // 00087A28 add ebp, eax
    c.eax = R32(c.esi + 0x28u);  // 00087A2A mov eax, [esi+0x28]
    Push(c, c.ebp);  // 00087A2D push ebp
    Push(c, c.eax);  // 00087A2E push eax
    CallAt(c, R32(c.edx + 0xCu), 0x00087A32);  // 00087A2F call [edx+0x0C]
    c.esi = c.esi + 0x30u;  // 00087A32 add esi, 0x30
    c.ebx = c.ebx - 1u;  // 00087A35 dec ebx
    if (c.ebx != 0) goto loc_00087A04;  // 00087A36 jnz 0x00087A04
    c.eax = R32(c.esp + 0x14u);  // 00087A38 mov eax, [esp+0x14]
    c.ebp = R32(c.esp + 0x1Cu);  // 00087A3C mov ebp, [esp+0x1C]
loc_00087A40:
    c.ebx = R32(c.esp + 0x24u);  // 00087A40 mov ebx, [esp+0x24]
    c.ecx = R32(c.edi + 0x4u);  // 00087A44 mov ecx, [edi+0x04]
    c.edx = R32(c.ebx + 0x4u);  // 00087A47 mov edx, [ebx+0x04]
    if (int32_t(c.ecx) <= int32_t(c.edx)) {  // 00087A4C jnle 0x00087A61
        c.edx = c.ecx - 0x1u;  // 00087A4E lea edx, [ecx-0x01]
        if (int32_t(c.edx) < 0) goto loc_00087A76;  // 00087A53 jl 0x00087A76
        c.edx = R32(c.eax + 0x64u);  // 00087A55 mov edx, [eax+0x64]
        c.ecx = c.ecx + c.ecx * 4;  // 00087A58 lea ecx, [ecx+ecx*4]
        c.eax = R32(c.edx + c.ecx * 4 - 0x8u);  // 00087A5B mov eax, [edx+ecx*4-0x08]
        goto loc_00087A7C;  // 00087A5F jmp 0x00087A7C
    }
    c.ecx = c.edx - 0x1u;  // 00087A61 lea ecx, [edx-0x01]
    ua = c.ecx;
    c.edi = c.ebx;  // 00087A66 mov edi, ebx
    if (int32_t(ua) < 0) goto loc_00087A76;  // 00087A68 jl 0x00087A76
    c.eax = R32(c.eax + 0x64u);  // 00087A6A mov eax, [eax+0x64]
    c.edx = c.edx + c.edx * 4;  // 00087A6D lea edx, [edx+edx*4]
    c.eax = R32(c.eax + c.edx * 4 - 0x8u);  // 00087A70 mov eax, [eax+edx*4-0x08]
    goto loc_00087A7C;  // 00087A74 jmp 0x00087A7C
loc_00087A76:
    c.eax = R32(c.eax + 0x84u);  // 00087A76 mov eax, [eax+0x84]
loc_00087A7C:
    c.ecx = R32(c.esp + 0x20u);  // 00087A7C mov ecx, [esp+0x20]
    if (int32_t(c.ecx) >= int32_t(c.eax)) goto loc_00087ABE;  // 00087A82 jnl 0x00087ABE
    c.eax = c.eax - c.ecx;  // 00087A84 sub eax, ecx
    c.ebx = c.eax;  // 00087A86 mov ebx, eax
    goto loc_00087A90;  // 00087A88 jmp 0x00087A90
loc_00087A90:
    c.eax = R32(c.esi + 0x2Cu);  // 00087A90 mov eax, [esi+0x2C]
    c.edx = R32(c.ebp + 0x8u);  // 00087A93 mov edx, [ebp+0x08]
    c.ecx = R32(c.edi + 0x8u);  // 00087A96 mov ecx, [edi+0x08]
    c.edx = c.edx + c.eax;  // 00087A99 add edx, eax
    W32(c.esp + 0x24u, c.edx);  // 00087A9B mov [esp+0x24], edx
    c.ecx = c.ecx + c.eax;  // 00087A9F add ecx, eax
    c.edx = c.esp + 0x1Cu;  // 00087AA1 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00087AA5 push edx
    W32(c.esp + 0x20u, c.ecx);  // 00087AA6 mov [esp+0x20], ecx
    c.ecx = R32(c.esi + 0x20u);  // 00087AAA mov ecx, [esi+0x20]
    c.eax = R32(c.ecx);  // 00087AAD mov eax, [ecx]
    c.edx = c.esp + 0x28u;  // 00087AAF lea edx, [esp+0x28]
    Push(c, c.edx);  // 00087AB3 push edx
    Push(c, c.esi);  // 00087AB4 push esi
    CallAt(c, R32(c.eax + 0x38u), 0x00087AB8);  // 00087AB5 call [eax+0x38]
    c.esi = c.esi + 0x30u;  // 00087AB8 add esi, 0x30
    c.ebx = c.ebx - 1u;  // 00087ABB dec ebx
    if (c.ebx != 0) goto loc_00087A90;  // 00087ABC jnz 0x00087A90
loc_00087ABE:
    c.edi = Pop(c);  // 00087ABE pop edi
    c.esi = Pop(c);  // 00087ABF pop esi
    c.ebp = Pop(c);  // 00087AC0 pop ebp
    c.ebx = Pop(c);  // 00087AC1 pop ebx
    c.esp = c.esp + 0x8u;  // 00087AC2 add esp, 0x08
    return Ret(c, 0xC);  // 00087AC5 ret 0x0C
}

// NAL_AnimState_Init (00087AD0)
// NAL_AnimState_Init: the state (ecx) for a type (first argument) and owner (second): its data (the type's +0x8c
// bytes, aligned to +0x90) from the pool (0x00904010, its top at 0x00906814, each block followed by the old top)
// when the state itself lies in the pool range (0x009098f0..0x009098f4) and it fits, allocated and owned
// otherwise; then each channel of the type given its init virtual (+0x30 of its class) with a cursor over the data
// (kept in the type argument's slot). The state
void NAL_AnimState_Init(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);  // 00087AD0 mov eax, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 00087AD4 mov edx, [esp+0x04]
    Push(c, c.ebx);  // 00087AD8 push ebx
    Push(c, c.ebp);  // 00087AD9 push ebp
    Push(c, c.esi);  // 00087ADA push esi
    c.esi = c.ecx;  // 00087ADB mov esi, ecx
    c.ebx = 0u;  // 00087ADD xor ebx, ebx
    W32(c.esi, c.edx);  // 00087ADF mov [esi], edx
    W32(c.esi + 0x4u, c.eax);  // 00087AE1 mov [esi+0x04], eax
    W32(c.esi + 0x8u, c.ebx);  // 00087AE4 mov [esi+0x08], ebx
    W8(c.esi + 0xCu, uint8_t((c.ebx & 0xFF)));  // 00087AE7 mov byte ptr [esi+0x0C], bl
    ua = c.esi; ub = R32(0x9098F0u);
    Push(c, c.edi);  // 00087AF0 push edi
    if (ua < ub) goto loc_00087B47;  // 00087AF1 jb 0x00087B47
    if (c.esi >= R32(0x9098F4u)) goto loc_00087B47;  // 00087AF9 jnb 0x00087B47
    c.ecx = R32(c.edx + 0x90u);  // 00087AFB mov ecx, [edx+0x90]
    c.eax = R32(0x906814u);  // 00087B01 mov eax, [0x00906814]
    c.eax = c.eax + c.ecx * 1 - 0x1u;  // 00087B06 lea eax, [eax+ecx*1-0x01]
    c.ecx = c.ecx - 1u;  // 00087B0A dec ecx
    c.ecx = ~c.ecx;  // 00087B0B not ecx
    c.eax = c.eax & c.ecx;  // 00087B0D and eax, ecx
    c.ecx = c.eax + 0x904010u;  // 00087B0F lea ecx, [eax+0x904010]
    W32(c.esi + 0x8u, c.ecx);  // 00087B15 mov [esi+0x08], ecx
    c.edx = R32(c.edx + 0x8Cu);  // 00087B18 mov edx, [edx+0x8C]
    c.eax = c.edx + c.eax * 1 + 0x3u;  // 00087B1E lea eax, [edx+eax*1+0x03]
    c.eax = c.eax & 0xFFFFFFFCu;  // 00087B22 and eax, 0xFFFFFFFC
    c.ecx = c.eax + 0x904010u;  // 00087B25 lea ecx, [eax+0x904010]
    c.eax = c.eax + 0x4u;  // 00087B2B add eax, 0x04
    if (c.eax > 0x2800u) {  // 00087B33 jbe 0x00087B3A
        W32(c.esi + 0x8u, c.ebx);  // 00087B35 mov [esi+0x08], ebx
        goto loc_00087B47;  // 00087B38 jmp 0x00087B47
    }
    c.edx = R32(0x906814u);  // 00087B3A mov edx, [0x00906814]
    W32(c.ecx, c.edx);  // 00087B40 mov [ecx], edx
    W32(0x906814u, c.eax);  // 00087B42 mov [0x00906814], eax
loc_00087B47:
    if (R32(c.esi + 0x8u) == c.ebx) {  // 00087B4A jnz 0x00087B6C
        c.eax = R32(c.esi);  // 00087B4C mov eax, [esi]
        c.ecx = R32(c.eax + 0x90u);  // 00087B4E mov ecx, [eax+0x90]
        c.eax = R32(c.eax + 0x8Cu);  // 00087B54 mov eax, [eax+0x8C]
        Push(c, c.ebx);  // 00087B5A push ebx
        Push(c, c.ecx);  // 00087B5B push ecx
        Push(c, c.eax);  // 00087B5C push eax
        CallAt(c, 0x00093950, 0x00087B62);  // 00087B5D call 0x00093950
        c.esp = c.esp + 0xCu;  // 00087B62 add esp, 0x0C
        W32(c.esi + 0x8u, c.eax);  // 00087B65 mov [esi+0x08], eax
        W8(c.esi + 0xCu, uint8_t(0x1u));  // 00087B68 mov byte ptr [esi+0x0C], 0x01
    }
    c.eax = R32(c.esi + 0x8u);  // 00087B6C mov eax, [esi+0x08]
    c.ebp = R32(c.esi);  // 00087B6F mov ebp, [esi]
    W32(c.esp + 0x14u, c.eax);  // 00087B71 mov [esp+0x14], eax
    ua = R32(c.ebp + 0x84u); ub = c.ebx;
    c.edi = R32(c.ebp + 0x88u);  // 00087B7B mov edi, [ebp+0x88]
    if (int32_t(ua) <= int32_t(ub)) goto loc_00087B9F;  // 00087B81 jle 0x00087B9F
loc_00087B83:
    c.ecx = R32(c.edi + 0x20u);  // 00087B83 mov ecx, [edi+0x20]
    c.edx = R32(c.ecx);  // 00087B86 mov edx, [ecx]
    c.eax = c.esp + 0x14u;  // 00087B88 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00087B8C push eax
    Push(c, c.edi);  // 00087B8D push edi
    CallAt(c, R32(c.edx + 0x30u), 0x00087B91);  // 00087B8E call [edx+0x30]
    c.eax = R32(c.ebp + 0x84u);  // 00087B91 mov eax, [ebp+0x84]
    c.ebx = c.ebx + 1u;  // 00087B97 inc ebx
    c.edi = c.edi + 0x30u;  // 00087B98 add edi, 0x30
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_00087B83;  // 00087B9D jl 0x00087B83
loc_00087B9F:
    c.edi = Pop(c);  // 00087B9F pop edi
    c.eax = c.esi;  // 00087BA0 mov eax, esi
    c.esi = Pop(c);  // 00087BA2 pop esi
    c.ebp = Pop(c);  // 00087BA3 pop ebp
    c.ebx = Pop(c);  // 00087BA4 pop ebx
    return Ret(c, 0x8);  // 00087BA5 ret 0x08
}

// NAL_AnimState_InitFrom (00087BB0)
// NAL_AnimState_InitFrom: the state (ecx) for src's type and owner, its data as NAL_AnimState_Init; with copy set
// (second argument's low byte) a copy of src at its frame (NAL_AnimState_CopyRange). The state
void NAL_AnimState_InitFrom(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00087BB0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00087BB1 mov eax, [esp+0x08]
    Push(c, c.ebx);  // 00087BB5 push ebx
    Push(c, c.ebp);  // 00087BB6 push ebp
    Push(c, c.esi);  // 00087BB7 push esi
    c.esi = c.ecx;  // 00087BB8 mov esi, ecx
    c.ecx = R32(c.eax + 0x4u);  // 00087BBA mov ecx, [eax+0x04]
    c.eax = R32(c.eax);  // 00087BBD mov eax, [eax]
    c.ebp = 0u;  // 00087BBF xor ebp, ebp
    W32(c.esi, c.eax);  // 00087BC1 mov [esi], eax
    W32(c.esi + 0x4u, c.ecx);  // 00087BC3 mov [esi+0x04], ecx
    W32(c.esi + 0x8u, c.ebp);  // 00087BC6 mov [esi+0x08], ebp
    W8(c.esi + 0xCu, uint8_t(0x0u));  // 00087BC9 mov byte ptr [esi+0x0C], 0x00
    ua = c.esi; ub = R32(0x9098F0u);
    Push(c, c.edi);  // 00087BD3 push edi
    if (ua < ub) goto loc_00087C2C;  // 00087BD4 jb 0x00087C2C
    if (c.esi >= R32(0x9098F4u)) goto loc_00087C2C;  // 00087BDC jnb 0x00087C2C
    c.ecx = R32(c.esi);  // 00087BDE mov ecx, [esi]
    c.edx = R32(c.ecx + 0x90u);  // 00087BE0 mov edx, [ecx+0x90]
    c.eax = R32(0x906814u);  // 00087BE6 mov eax, [0x00906814]
    c.eax = c.eax + c.edx * 1 - 0x1u;  // 00087BEB lea eax, [eax+edx*1-0x01]
    c.edx = c.edx - 1u;  // 00087BEF dec edx
    c.edx = ~c.edx;  // 00087BF0 not edx
    c.eax = c.eax & c.edx;  // 00087BF2 and eax, edx
    c.edx = c.eax + 0x904010u;  // 00087BF4 lea edx, [eax+0x904010]
    W32(c.esi + 0x8u, c.edx);  // 00087BFA mov [esi+0x08], edx
    c.ecx = R32(c.ecx + 0x8Cu);  // 00087BFD mov ecx, [ecx+0x8C]
    c.eax = c.ecx + c.eax * 1 + 0x3u;  // 00087C03 lea eax, [ecx+eax*1+0x03]
    c.eax = c.eax & 0xFFFFFFFCu;  // 00087C07 and eax, 0xFFFFFFFC
    c.ecx = c.eax + 0x904010u;  // 00087C0A lea ecx, [eax+0x904010]
    c.eax = c.eax + 0x4u;  // 00087C10 add eax, 0x04
    if (c.eax > 0x2800u) {  // 00087C18 jbe 0x00087C1F
        W32(c.esi + 0x8u, c.ebp);  // 00087C1A mov [esi+0x08], ebp
        goto loc_00087C2C;  // 00087C1D jmp 0x00087C2C
    }
    c.edx = R32(0x906814u);  // 00087C1F mov edx, [0x00906814]
    W32(c.ecx, c.edx);  // 00087C25 mov [ecx], edx
    W32(0x906814u, c.eax);  // 00087C27 mov [0x00906814], eax
loc_00087C2C:
    if (R32(c.esi + 0x8u) == c.ebp) {  // 00087C2F jnz 0x00087C51
        c.eax = R32(c.esi);  // 00087C31 mov eax, [esi]
        c.ecx = R32(c.eax + 0x90u);  // 00087C33 mov ecx, [eax+0x90]
        c.eax = R32(c.eax + 0x8Cu);  // 00087C39 mov eax, [eax+0x8C]
        Push(c, c.ebp);  // 00087C3F push ebp
        Push(c, c.ecx);  // 00087C40 push ecx
        Push(c, c.eax);  // 00087C41 push eax
        CallAt(c, 0x00093950, 0x00087C47);  // 00087C42 call 0x00093950
        c.esp = c.esp + 0xCu;  // 00087C47 add esp, 0x0C
        W32(c.esi + 0x8u, c.eax);  // 00087C4A mov [esi+0x08], eax
        W8(c.esi + 0xCu, uint8_t(0x1u));  // 00087C4D mov byte ptr [esi+0x0C], 0x01
    }
    c.eax = R32(c.esi + 0x8u);  // 00087C51 mov eax, [esi+0x08]
    c.ebx = R32(c.esi);  // 00087C54 mov ebx, [esi]
    W32(c.esp + 0x10u, c.eax);  // 00087C56 mov [esp+0x10], eax
    c.eax = R32(c.ebx + 0x84u);  // 00087C5A mov eax, [ebx+0x84]
    ua = c.eax;
    c.edi = R32(c.ebx + 0x88u);  // 00087C62 mov edi, [ebx+0x88]
    if (int32_t(ua) <= 0) goto loc_00087C8C;  // 00087C68 jle 0x00087C8C
    // 00087C6A lea ebx, [ebx] (filler)
loc_00087C70:
    c.ecx = R32(c.edi + 0x20u);  // 00087C70 mov ecx, [edi+0x20]
    c.edx = R32(c.ecx);  // 00087C73 mov edx, [ecx]
    c.eax = c.esp + 0x10u;  // 00087C75 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00087C79 push eax
    Push(c, c.edi);  // 00087C7A push edi
    CallAt(c, R32(c.edx + 0x30u), 0x00087C7E);  // 00087C7B call [edx+0x30]
    c.eax = R32(c.ebx + 0x84u);  // 00087C7E mov eax, [ebx+0x84]
    c.ebp = c.ebp + 1u;  // 00087C84 inc ebp
    c.edi = c.edi + 0x30u;  // 00087C85 add edi, 0x30
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_00087C70;  // 00087C8A jl 0x00087C70
loc_00087C8C:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Cu)));  // 00087C8C mov al, byte ptr [esp+0x1C]
    if ((c.eax & 0xFF) != 0) {  // 00087C92 jz 0x00087CA4
        c.eax = R32(c.esp + 0x18u);  // 00087C94 mov eax, [esp+0x18]
        c.ecx = R32(c.eax + 0x4u);  // 00087C98 mov ecx, [eax+0x04]
        Push(c, c.ecx);  // 00087C9B push ecx
        Push(c, c.eax);  // 00087C9C push eax
        c.ecx = c.esi;  // 00087C9D mov ecx, esi
        CallAt(c, 0x00086EC0, 0x00087CA4);  // 00087C9F call 0x00086EC0
    }
    c.edi = Pop(c);  // 00087CA4 pop edi
    c.eax = c.esi;  // 00087CA5 mov eax, esi
    c.esi = Pop(c);  // 00087CA7 pop esi
    c.ebp = Pop(c);  // 00087CA8 pop ebp
    c.ebx = Pop(c);  // 00087CA9 pop ebx
    c.ecx = Pop(c);  // 00087CAA pop ecx
    return Ret(c, 0x8);  // 00087CAB ret 0x08
}

// NAL_AnimTrack_Construct (00087DD0)
// NAL_AnimTrack_Construct: the track (ecx) of the clip (first argument) for the skeleton type (second; 0: the
// clip's +0x30): its length (+0x38) and inverse (0 for a zero length), the clip's user count (+0x3c) up, the state
// (+0x14, NAL_AnimState_Init) and the speed [0x007c3260]; then its channel map (+0x2c) shared through the table
// 0x00906810 (0x43 chains by the two types; {users, next, clip type, type, map, then the map}) or made: for the
// clip's own type each channel's entries numbered by their offsets (the channel class's size, +4 virtual), for
// another type -1 for every entry, then each entry of a type channel whose class id (+0 virtual) matches a clip
// channel's and whose bone and entry names (0x20 bytes) match, the clip channel's data offset for it. The argument
// slots end as the type and the last counter. The track
void NAL_AnimTrack_Construct(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x30u;  // 00087DD0 sub esp, 0x30
    c.xmm[0] = X86Xmm{};  // 00087DD3 xorps xmm0, xmm0
    Push(c, c.ebx);  // 00087DD6 push ebx
    c.ebx = c.ecx;  // 00087DD7 mov ebx, ecx
    c.ecx = R32(c.esp + 0x38u);  // 00087DD9 mov ecx, [esp+0x38]
    W32(c.ebx, 0x7C3250u);  // 00087DDD mov dword ptr [ebx], 0x7C3250
    LoadSS(c, 1, R32(c.ecx + 0x38u));  // 00087DE3 movss xmm1, dword ptr [ecx+0x38]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    Push(c, c.ebp);  // 00087DEB push ebp
    SetHigh8(c.eax, LahfOf(fa, fb));  // 00087DEC lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    Push(c, c.esi);  // 00087DF0 push esi
    Push(c, c.edi);  // 00087DF1 push edi
    W32(c.esp + 0x10u, c.ebx);  // 00087DF2 mov [esp+0x10], ebx
    W32(c.ebx + 0x4u, c.xmm[1].u[0]);  // 00087DF6 movss [ebx+0x04], xmm1
    if (EvenParity(ua & ub)) {  // 00087DFB jnp 0x00087E09
        LoadSS(c, 0, R32(0x83EB20u));  // 00087DFD movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 00087E05 divss xmm0, xmm1
    }
    c.edx = R32(c.esp + 0x48u);  // 00087E09 mov edx, [esp+0x48]
    ua = c.edx;
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 00087E0F movss [ebx+0x08], xmm0
    c.eax = c.edx;  // 00087E14 mov eax, edx
    if (ua == 0) {  // 00087E16 jnz 0x00087E1B
        c.eax = R32(c.ecx + 0x30u);  // 00087E18 mov eax, [ecx+0x30]
    }
    W32(c.ebx + 0x10u, c.ecx);  // 00087E1B mov [ebx+0x10], ecx
    W32(c.ebx + 0xCu, c.eax);  // 00087E1E mov [ebx+0x0C], eax
    W32(c.ecx + 0x3Cu, R32(c.ecx + 0x3Cu) + 1u);  // 00087E21 inc [ecx+0x3C]
    Push(c, 0x0u);  // 00087E24 push 0x00
    Push(c, c.edx);  // 00087E26 push edx
    c.ecx = c.ebx + 0x14u;  // 00087E27 lea ecx, [ebx+0x14]
    W32(c.ebx, 0x7C3258u);  // 00087E2A mov dword ptr [ebx], 0x7C3258
    CallAt(c, 0x00087AD0, 0x00087E35);  // 00087E30 call 0x00087AD0
    c.eax = R32(c.ebx + 0x10u);  // 00087E35 mov eax, [ebx+0x10]
    LoadSS(c, 0, R32(0x7C3260u));  // 00087E38 movss xmm0, dword ptr [0x007C3260]
    c.esi = R32(c.ebx + 0xCu);  // 00087E40 mov esi, [ebx+0x0C]
    W32(c.ebx + 0x24u, c.xmm[0].u[0]);  // 00087E43 movss [ebx+0x24], xmm0
    c.ebp = R32(c.eax + 0x30u);  // 00087E48 mov ebp, [eax+0x30]
    c.eax = R32(0x906810u);  // 00087E4B mov eax, [0x00906810]
    ua = c.eax;
    W32(c.esp + 0x2Cu, c.ebp);  // 00087E52 mov [esp+0x2C], ebp
    W32(c.esp + 0x44u, c.esi);  // 00087E56 mov [esp+0x44], esi
    if (ua == 0) {  // 00087E5A jnz 0x00087E7E
        Push(c, 0x0u);  // 00087E5C push 0x00
        Push(c, 0x4u);  // 00087E5E push 0x04
        Push(c, 0x10Cu);  // 00087E60 push 0x10C
        CallAt(c, 0x00093950, 0x00087E6A);  // 00087E65 call 0x00093950
        c.edi = c.eax;  // 00087E6A mov edi, eax
        c.esp = c.esp + 0xCu;  // 00087E6C add esp, 0x0C
        c.ecx = 0x43u;  // 00087E6F mov ecx, 0x43
        c.eax = 0u;  // 00087E74 xor eax, eax
        W32(0x906810u, c.edi);  // 00087E76 mov [0x00906810], edi
        x86_rep_stos(c, kernel::g_base, 4);  // 00087E7C rep stosd
    }
    c.eax = c.esi;  // 00087E7E mov eax, esi
    c.eax = c.eax >> 3u;  // 00087E80 shr eax, 0x03
    c.eax = c.eax ^ c.ebp;  // 00087E83 xor eax, ebp
    c.eax = c.eax >> 3u;  // 00087E85 shr eax, 0x03
    c.edx = 0u;  // 00087E88 xor edx, edx
    c.ecx = 0x43u;  // 00087E8A mov ecx, 0x43
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.ecx; if (!d) x86_trap(c, 0x87E8F, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0x87E8F, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 00087E8F div ecx
    c.esi = c.edx;  // 00087E91 mov esi, edx
    c.edx = R32(0x906810u);  // 00087E93 mov edx, [0x00906810]
    c.eax = R32(c.edx + c.esi * 4);  // 00087E99 mov eax, [edx+esi*4]
    if (c.eax == 0) goto loc_00087EB9;  // 00087E9E jz 0x00087EB9
loc_00087EA0:
    if (R32(c.eax + 0x8u) == c.ebp) {  // 00087EA3 jnz 0x00087EB2
        c.ecx = R32(c.esp + 0x44u);  // 00087EA5 mov ecx, [esp+0x44]
        if (R32(c.eax + 0xCu) == c.ecx) goto loc_00087F87;  // 00087EAC jz 0x00087F87
    }
    c.eax = R32(c.eax + 0x4u);  // 00087EB2 mov eax, [eax+0x04]
    if (c.eax != 0) goto loc_00087EA0;  // 00087EB7 jnz 0x00087EA0
loc_00087EB9:
    c.edx = R32(c.ebp + 0x7Cu);  // 00087EB9 mov edx, [ebp+0x7C]
    Push(c, 0x0u);  // 00087EBC push 0x00
    c.eax = c.edx * 4 + 0x14u;  // 00087EBE lea eax, [edx*4+0x14]
    Push(c, 0x4u);  // 00087EC5 push 0x04
    Push(c, c.eax);  // 00087EC7 push eax
    CallAt(c, 0x00093950, 0x00087ECD);  // 00087EC8 call 0x00093950
    W32(c.ebx + 0x2Cu, c.eax);  // 00087ECD mov [ebx+0x2C], eax
    W32(c.eax, 0x1u);  // 00087ED0 mov dword ptr [eax], 0x01
    c.ecx = R32(c.ebx + 0x2Cu);  // 00087ED6 mov ecx, [ebx+0x2C]
    W32(c.ecx + 0x8u, c.ebp);  // 00087ED9 mov [ecx+0x08], ebp
    c.edx = R32(c.ebx + 0x2Cu);  // 00087EDC mov edx, [ebx+0x2C]
    c.ecx = R32(c.esp + 0x50u);  // 00087EDF mov ecx, [esp+0x50]
    W32(c.edx + 0xCu, c.ecx);  // 00087EE3 mov [edx+0x0C], ecx
    c.edx = R32(0x906810u);  // 00087EE6 mov edx, [0x00906810]
    c.edx = R32(c.edx + c.esi * 4);  // 00087EEC mov edx, [edx+esi*4]
    c.eax = R32(c.ebx + 0x2Cu);  // 00087EEF mov eax, [ebx+0x2C]
    W32(c.eax + 0x4u, c.edx);  // 00087EF2 mov [eax+0x04], edx
    c.eax = R32(c.ebx + 0x2Cu);  // 00087EF5 mov eax, [ebx+0x2C]
    c.edx = c.eax + 0x14u;  // 00087EF8 lea edx, [eax+0x14]
    W32(c.eax + 0x10u, c.edx);  // 00087EFB mov [eax+0x10], edx
    c.eax = R32(c.ebx + 0x2Cu);  // 00087EFE mov eax, [ebx+0x2C]
    c.edx = R32(0x906810u);  // 00087F01 mov edx, [0x00906810]
    c.esp = c.esp + 0xCu;  // 00087F07 add esp, 0x0C
    ua = c.ecx; ub = c.ebp;
    W32(c.edx + c.esi * 4, c.eax);  // 00087F0C mov [edx+esi*4], eax
    if (ua != ub) goto loc_00087F9B;  // 00087F0F jnz 0x00087F9B
    c.eax = c.ecx;  // 00087F15 mov eax, ecx
    c.ecx = R32(c.eax + 0x84u);  // 00087F17 mov ecx, [eax+0x84]
    c.esi = R32(c.eax + 0x88u);  // 00087F1D mov esi, [eax+0x88]
    c.ebp = 0u;  // 00087F23 xor ebp, ebp
    ua = c.ecx;
    W32(c.esp + 0x48u, c.ebp);  // 00087F27 mov [esp+0x48], ebp
    if (int32_t(ua) <= 0) goto loc_000881B2;  // 00087F2B jle 0x000881B2
    c.esi = c.esi + 0x28u;  // 00087F31 add esi, 0x28
loc_00087F34:
    c.eax = R32(c.esi);  // 00087F34 mov eax, [esi]
    c.edi = R32(c.esi + 0x4u);  // 00087F36 mov edi, [esi+0x04]
    c.ebx = 0u;  // 00087F39 xor ebx, ebx
    if (int32_t(c.eax) <= 0) goto loc_00087F5F;  // 00087F3D jle 0x00087F5F
loc_00087F40:
    c.eax = R32(c.esp + 0x10u);  // 00087F40 mov eax, [esp+0x10]
    c.ecx = R32(c.eax + 0x2Cu);  // 00087F44 mov ecx, [eax+0x2C]
    c.edx = R32(c.ecx + 0x10u);  // 00087F47 mov edx, [ecx+0x10]
    W32(c.edx + c.ebp * 4, c.edi);  // 00087F4A mov [edx+ebp*4], edi
    c.ecx = R32(c.esi - 0x8u);  // 00087F4D mov ecx, [esi-0x08]
    c.eax = R32(c.ecx);  // 00087F50 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x4u), 0x00087F55);  // 00087F52 call [eax+0x04]
    c.edi = c.edi + c.eax;  // 00087F55 add edi, eax
    c.eax = R32(c.esi);  // 00087F57 mov eax, [esi]
    c.ebx = c.ebx + 1u;  // 00087F59 inc ebx
    c.ebp = c.ebp + 1u;  // 00087F5A inc ebp
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_00087F40;  // 00087F5D jl 0x00087F40
loc_00087F5F:
    c.eax = R32(c.esp + 0x48u);  // 00087F5F mov eax, [esp+0x48]
    c.ecx = R32(c.esp + 0x44u);  // 00087F63 mov ecx, [esp+0x44]
    c.edx = R32(c.ecx + 0x84u);  // 00087F67 mov edx, [ecx+0x84]
    c.eax = c.eax + 1u;  // 00087F6D inc eax
    c.esi = c.esi + 0x30u;  // 00087F6E add esi, 0x30
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x48u, c.eax);  // 00087F73 mov [esp+0x48], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_00087F34;  // 00087F77 jl 0x00087F34
    c.eax = R32(c.esp + 0x10u);  // 00087F79 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 00087F7D pop edi
    c.esi = Pop(c);  // 00087F7E pop esi
    c.ebp = Pop(c);  // 00087F7F pop ebp
    c.ebx = Pop(c);  // 00087F80 pop ebx
    c.esp = c.esp + 0x30u;  // 00087F81 add esp, 0x30
    return Ret(c, 0x8);  // 00087F84 ret 0x08
loc_00087F87:
    W32(c.ebx + 0x2Cu, c.eax);  // 00087F87 mov [ebx+0x2C], eax
    c.ecx = R32(c.eax);  // 00087F8A mov ecx, [eax]
    c.edi = Pop(c);  // 00087F8C pop edi
    c.esi = Pop(c);  // 00087F8D pop esi
    c.ecx = c.ecx + 1u;  // 00087F8E inc ecx
    W32(c.eax, c.ecx);  // 00087F8F mov [eax], ecx
    c.ebp = Pop(c);  // 00087F91 pop ebp
    c.eax = c.ebx;  // 00087F92 mov eax, ebx
    c.ebx = Pop(c);  // 00087F94 pop ebx
    c.esp = c.esp + 0x30u;  // 00087F95 add esp, 0x30
    return Ret(c, 0x8);  // 00087F98 ret 0x08
loc_00087F9B:
    c.edx = R32(c.ebp + 0x7Cu);  // 00087F9B mov edx, [ebp+0x7C]
    c.eax = 0u;  // 00087F9E xor eax, eax
    if (int32_t(c.edx) <= 0) goto loc_00087FC5;  // 00087FA2 jle 0x00087FC5
    goto loc_00087FB0;  // 00087FA4 jmp 0x00087FB0
loc_00087FB0:
    c.edx = R32(c.ebx + 0x2Cu);  // 00087FB0 mov edx, [ebx+0x2C]
    c.edx = R32(c.edx + 0x10u);  // 00087FB3 mov edx, [edx+0x10]
    W32(c.edx + c.eax * 4, 0xFFFFFFFFu);  // 00087FB6 mov dword ptr [edx+eax*4], 0xFFFFFFFF
    c.edx = R32(c.ebp + 0x7Cu);  // 00087FBD mov edx, [ebp+0x7C]
    c.eax = c.eax + 1u;  // 00087FC0 inc eax
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_00087FB0;  // 00087FC3 jl 0x00087FB0
loc_00087FC5:
    c.edx = R32(c.ebp + 0x84u);  // 00087FC5 mov edx, [ebp+0x84]
    ua = c.edx;
    c.eax = R32(c.ebp + 0x88u);  // 00087FCD mov eax, [ebp+0x88]
    W32(c.esp + 0x30u, 0x0u);  // 00087FD3 mov dword ptr [esp+0x30], 0x00
    if (int32_t(ua) <= 0) goto loc_000881B2;  // 00087FDB jle 0x000881B2
    c.edi = c.eax + 0x28u;  // 00087FE1 lea edi, [eax+0x28]
    W32(c.esp + 0x18u, c.edi);  // 00087FE4 mov [esp+0x18], edi
    goto loc_00087FF0;  // 00087FE8 jmp 0x00087FF0
loc_00087FF0:
    c.edx = R32(c.ecx + 0x84u);  // 00087FF0 mov edx, [ecx+0x84]
    ua = c.edx;
    c.eax = R32(c.ecx + 0x88u);  // 00087FF8 mov eax, [ecx+0x88]
    W32(c.esp + 0x28u, 0x0u);  // 00087FFE mov dword ptr [esp+0x28], 0x00
    if (int32_t(ua) <= 0) goto loc_00088194;  // 00088006 jle 0x00088194
    c.ebp = c.eax + 0x20u;  // 0008800C lea ebp, [eax+0x20]
    W32(c.esp + 0x14u, c.ebp);  // 0008800F mov [esp+0x14], ebp
loc_00088013:
    c.ecx = R32(c.edi - 0x8u);  // 00088013 mov ecx, [edi-0x08]
    c.eax = R32(c.ecx);  // 00088016 mov eax, [ecx]
    c.esi = R32(c.ebp);  // 00088018 mov esi, [ebp]
    CallAt(c, R32(c.eax), 0x0008801D);  // 0008801B call [eax]
    c.edx = R32(c.esi);  // 0008801D mov edx, [esi]
    c.ecx = c.esi;  // 0008801F mov ecx, esi
    W32(c.esp + 0x48u, c.eax);  // 00088021 mov [esp+0x48], eax
    CallAt(c, R32(c.edx), 0x00088027);  // 00088025 call [edx]
    c.ecx = R32(c.esp + 0x48u);  // 00088027 mov ecx, [esp+0x48]
    if (c.eax != c.ecx) goto loc_0008816E;  // 0008802D jnz 0x0008816E
    ua = R32(c.edi); ub = 0x0u;
    c.eax = R32(c.edi - 0x4u);  // 00088036 mov eax, [edi-0x04]
    W32(c.esp + 0x20u, 0x0u);  // 00088039 mov dword ptr [esp+0x20], 0x00
    if (int32_t(ua) <= int32_t(ub)) goto loc_0008816E;  // 00088041 jle 0x0008816E
    c.esi = c.eax + c.eax * 4;  // 00088047 lea esi, [eax+eax*4]
    c.ecx = c.eax * 4;  // 0008804A lea ecx, [eax*4]
    c.esi = c.esi << 3u;  // 00088051 shl esi, 0x03
    W32(c.esp + 0x48u, c.ecx);  // 00088054 mov [esp+0x48], ecx
    W32(c.esp + 0x24u, c.esi);  // 00088058 mov [esp+0x24], esi
    // 0008805C lea esp, [esp] (filler)
loc_00088060:
    c.eax = R32(c.ebp + 0x8u);  // 00088060 mov eax, [ebp+0x08]
    ua = c.eax;
    c.edi = R32(c.ebp + 0x4u);  // 00088065 mov edi, [ebp+0x04]
    W32(c.esp + 0x1Cu, 0x0u);  // 00088068 mov dword ptr [esp+0x1C], 0x00
    W32(c.esp + 0x3Cu, c.eax);  // 00088070 mov [esp+0x3C], eax
    if (int32_t(ua) <= 0) goto loc_0008813F;  // 00088074 jle 0x0008813F
    c.edx = R32(c.esp + 0x44u);  // 0008807A mov edx, [esp+0x44]
    c.eax = R32(c.edx + 0x74u);  // 0008807E mov eax, [edx+0x74]
    c.ecx = R32(c.esp + 0x2Cu);  // 00088081 mov ecx, [esp+0x2C]
    W32(c.esp + 0x38u, c.eax);  // 00088085 mov [esp+0x38], eax
    c.eax = R32(c.ecx + 0x80u);  // 00088089 mov eax, [ecx+0x80]
    c.ecx = R32(c.ecx + 0x74u);  // 0008808F mov ecx, [ecx+0x74]
    c.ebp = c.eax + c.esi * 1;  // 00088092 lea ebp, [eax+esi*1]
    c.eax = R32(c.ebp + 0x20u);  // 00088095 mov eax, [ebp+0x20]
    c.eax = c.eax + c.eax * 2;  // 00088098 lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 0008809B shl eax, 0x04
    c.eax = c.eax + c.ecx;  // 0008809E add eax, ecx
    c.ecx = R32(c.edx + 0x80u);  // 000880A0 mov ecx, [edx+0x80]
    W32(c.esp + 0x34u, c.eax);  // 000880A6 mov [esp+0x34], eax
    c.eax = c.edi + c.edi * 4;  // 000880AA lea eax, [edi+edi*4]
    c.esi = c.ecx + c.eax * 8;  // 000880AD lea esi, [ecx+eax*8]
loc_000880B0:
    c.eax = R32(c.esi + 0x20u);  // 000880B0 mov eax, [esi+0x20]
    c.ebx = R32(c.esp + 0x38u);  // 000880B3 mov ebx, [esp+0x38]
    c.edx = R32(c.esp + 0x34u);  // 000880B7 mov edx, [esp+0x34]
    c.eax = c.eax + c.eax * 2;  // 000880BB lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 000880BE shl eax, 0x04
    c.ecx = 0u;  // 000880C1 xor ecx, ecx
    c.eax = c.eax + c.ebx;  // 000880C3 add eax, ebx
loc_000880C5:
    c.ebx = R32(c.eax);  // 000880C5 mov ebx, [eax]
    if (c.ebx != R32(c.edx)) goto loc_0008811E;  // 000880C9 jnz 0x0008811E
    c.ecx = c.ecx + 1u;  // 000880CB inc ecx
    c.eax = c.eax + 0x4u;  // 000880CC add eax, 0x04
    c.edx = c.edx + 0x4u;  // 000880CF add edx, 0x04
    if (int32_t(c.ecx) < int32_t(0x8u)) goto loc_000880C5;  // 000880D5 jl 0x000880C5
    c.eax = 0u;  // 000880D7 xor eax, eax
    c.edx = c.ebp;  // 000880D9 mov edx, ebp
    c.ecx = c.esi;  // 000880DB mov ecx, esi
    // 000880DD lea ecx, [ecx] (filler)
loc_000880E0:
    c.ebx = R32(c.ecx);  // 000880E0 mov ebx, [ecx]
    if (c.ebx != R32(c.edx)) goto loc_0008811E;  // 000880E4 jnz 0x0008811E
    c.eax = c.eax + 1u;  // 000880E6 inc eax
    c.ecx = c.ecx + 0x4u;  // 000880E7 add ecx, 0x04
    c.edx = c.edx + 0x4u;  // 000880EA add edx, 0x04
    if (int32_t(c.eax) < int32_t(0x8u)) goto loc_000880E0;  // 000880F0 jl 0x000880E0
    c.ebp = R32(c.esp + 0x14u);  // 000880F2 mov ebp, [esp+0x14]
    c.ecx = R32(c.ebp);  // 000880F6 mov ecx, [ebp]
    c.edx = R32(c.ecx);  // 000880F9 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x4u), 0x000880FE);  // 000880FB call [edx+0x04]
    c.edx = R32(c.ebp + 0x4u);  // 000880FE mov edx, [ebp+0x04]
    c.ecx = R32(c.ebp + 0xCu);  // 00088101 mov ecx, [ebp+0x0C]
    c.ebx = R32(c.esp + 0x10u);  // 00088104 mov ebx, [esp+0x10]
    c.edi = c.edi - c.edx;  // 00088108 sub edi, edx
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.edi));  // 0008810A imul eax, edi
    c.eax = c.eax + c.ecx;  // 0008810D add eax, ecx
    c.ecx = R32(c.ebx + 0x2Cu);  // 0008810F mov ecx, [ebx+0x2C]
    c.edx = R32(c.ecx + 0x10u);  // 00088112 mov edx, [ecx+0x10]
    c.ecx = R32(c.esp + 0x48u);  // 00088115 mov ecx, [esp+0x48]
    W32(c.ecx + c.edx * 1, c.eax);  // 00088119 mov [ecx+edx*1], eax
    goto loc_0008813F;  // 0008811C jmp 0x0008813F
loc_0008811E:
    c.eax = R32(c.esp + 0x1Cu);  // 0008811E mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x3Cu);  // 00088122 mov ecx, [esp+0x3C]
    c.eax = c.eax + 1u;  // 00088126 inc eax
    c.edi = c.edi + 1u;  // 00088127 inc edi
    c.esi = c.esi + 0x28u;  // 00088128 add esi, 0x28
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x1Cu, c.eax);  // 0008812D mov [esp+0x1C], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_000880B0;  // 00088131 jl 0x000880B0
    c.ebx = R32(c.esp + 0x10u);  // 00088137 mov ebx, [esp+0x10]
    c.ebp = R32(c.esp + 0x14u);  // 0008813B mov ebp, [esp+0x14]
loc_0008813F:
    c.edx = R32(c.esp + 0x48u);  // 0008813F mov edx, [esp+0x48]
    c.eax = R32(c.esp + 0x20u);  // 00088143 mov eax, [esp+0x20]
    c.esi = R32(c.esp + 0x24u);  // 00088147 mov esi, [esp+0x24]
    c.edx = c.edx + 0x4u;  // 0008814B add edx, 0x04
    W32(c.esp + 0x48u, c.edx);  // 0008814E mov [esp+0x48], edx
    c.edx = R32(c.esp + 0x18u);  // 00088152 mov edx, [esp+0x18]
    c.ecx = R32(c.edx);  // 00088156 mov ecx, [edx]
    c.eax = c.eax + 1u;  // 00088158 inc eax
    c.esi = c.esi + 0x28u;  // 00088159 add esi, 0x28
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x20u, c.eax);  // 0008815E mov [esp+0x20], eax
    W32(c.esp + 0x24u, c.esi);  // 00088162 mov [esp+0x24], esi
    if (int32_t(ua) < int32_t(ub)) goto loc_00088060;  // 00088166 jl 0x00088060
    c.edi = c.edx;  // 0008816C mov edi, edx
loc_0008816E:
    c.eax = R32(c.esp + 0x28u);  // 0008816E mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x44u);  // 00088172 mov ecx, [esp+0x44]
    c.edx = R32(c.ecx + 0x84u);  // 00088176 mov edx, [ecx+0x84]
    c.eax = c.eax + 1u;  // 0008817C inc eax
    c.ebp = c.ebp + 0x30u;  // 0008817D add ebp, 0x30
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x28u, c.eax);  // 00088182 mov [esp+0x28], eax
    W32(c.esp + 0x14u, c.ebp);  // 00088186 mov [esp+0x14], ebp
    if (int32_t(ua) < int32_t(ub)) goto loc_00088013;  // 0008818A jl 0x00088013
    c.ebp = R32(c.esp + 0x2Cu);  // 00088190 mov ebp, [esp+0x2C]
loc_00088194:
    c.eax = R32(c.esp + 0x30u);  // 00088194 mov eax, [esp+0x30]
    c.edx = R32(c.ebp + 0x84u);  // 00088198 mov edx, [ebp+0x84]
    c.eax = c.eax + 1u;  // 0008819E inc eax
    c.edi = c.edi + 0x30u;  // 0008819F add edi, 0x30
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x30u, c.eax);  // 000881A4 mov [esp+0x30], eax
    W32(c.esp + 0x18u, c.edi);  // 000881A8 mov [esp+0x18], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_00087FF0;  // 000881AC jl 0x00087FF0
loc_000881B2:
    c.edi = Pop(c);  // 000881B2 pop edi
    c.esi = Pop(c);  // 000881B3 pop esi
    c.ebp = Pop(c);  // 000881B4 pop ebp
    c.eax = c.ebx;  // 000881B5 mov eax, ebx
    c.ebx = Pop(c);  // 000881B7 pop ebx
    c.esp = c.esp + 0x30u;  // 000881B8 add esp, 0x30
    return Ret(c, 0x8);  // 000881BB ret 0x08
}

// NAL_AnimTrack_Sample (000881C0)
// NAL_AnimTrack_Sample: the track's (ecx) pose for times t0 and t1 (first and second arguments, fractions of the
// clip; wrapped when the clip (+0x10) loops (+0x34 bit 0, the frame delta counted), else clamped to [0, 1]) into
// out (third), with the fourth and fifth arguments for the frame sampling (NAL_AnimTrack_SampleFrame) and flags
// (sixth; bit 0: the nearest frame, else the two frames around blended): when t1 moved from the last one (+0x24)
// the track's state (+0x14) is sampled at t1; out is sampled at t0; a wrap (the later frame before the earlier)
// gives each channel to its class's +0x28 virtual {clip, channel, &type's +0xc4, &clip's +0x50}; then a copy of out
// at the type's last frame goes through each channel's +0x2c virtual and into the track's state, t0 kept in +0x24.
// The states and requests live in the game's frame (frame: its esp past the locals); the argument slots are reused
// as the game does. eax as the game leaves it
void NAL_AnimTrack_Sample(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x58u;  // 000881C0 sub esp, 0x58
    c.xmm[2] = X86Xmm{};  // 000881C3 xorps xmm2, xmm2
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 000881C6 movss xmm0, dword ptr [esp+0x5C]
    Push(c, c.ebx);  // 000881CC push ebx
    Push(c, c.ebp);  // 000881CD push ebp
    Push(c, c.esi);  // 000881CE push esi
    Push(c, c.edi);  // 000881CF push edi
    c.edi = c.ecx;  // 000881D0 mov edi, ecx
    c.esi = R32(c.edi + 0x10u);  // 000881D2 mov esi, [edi+0x10]
    SetLow8(c.ebx, uint32_t(R8(c.esi + 0x34u)));  // 000881D5 mov bl, byte ptr [esi+0x34]
    SetLow8(c.ebx, (c.ebx & 0xFF) & 0x1u);  // 000881D8 and bl, 0x01
    ua = (c.ebx & 0xFF);
    c.eax = R32(c.esi + 0x30u);  // 000881DB mov eax, [esi+0x30]
    c.edx = R32(c.edi + 0xCu);  // 000881DE mov edx, [edi+0x0C]
    W32(c.esp + 0x18u, c.eax);  // 000881E1 mov [esp+0x18], eax
    W32(c.esp + 0x10u, c.edx);  // 000881E5 mov [esp+0x10], edx
    W32(c.esp + 0x20u, 0x0u);  // 000881E9 mov dword ptr [esp+0x20], 0x00
    if (ua == 0) goto loc_0008826E;  // 000881F1 jz 0x0008826E
    if (c.xmm[0].f[0] >= c.xmm[2].f[0]) {  // 000881F6 jb 0x0008820C
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 000881F8 cvttss2si eax, xmm0
        c.xmm[1].f[0] = float(int32_t(c.eax));  // 000881FC cvtsi2ss xmm1, eax
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00088200 subss xmm0, xmm1
        W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00088204 movss [esp+0x6C], xmm0
        goto loc_00088225;  // 0008820A jmp 0x00088225
    }
    c.eax = 0x1u;  // 0008820C mov eax, 0x01
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00088211 cvttss2si ecx, xmm0
    c.eax = c.eax - c.ecx;  // 00088215 sub eax, ecx
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00088217 cvtsi2ss xmm1, eax
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0008821B addss xmm1, xmm0
    W32(c.esp + 0x6Cu, c.xmm[1].u[0]);  // 0008821F movss [esp+0x6C], xmm1
loc_00088225:
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 00088225 movss xmm0, dword ptr [esp+0x70]
    if (c.xmm[0].f[0] >= c.xmm[2].f[0]) {  // 0008822E jb 0x0008824D
        c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00088230 cvttss2si ecx, xmm0
        c.xmm[1].f[0] = float(int32_t(c.ecx));  // 00088234 cvtsi2ss xmm1, ecx
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00088238 subss xmm0, xmm1
        c.eax = c.eax - c.ecx;  // 0008823C sub eax, ecx
        c.xmm[1] = c.xmm[0];  // 0008823E movaps xmm1, xmm0
        W32(c.esp + 0x70u, c.xmm[1].u[0]);  // 00088241 movss [esp+0x70], xmm1
        W32(c.esp + 0x20u, c.eax);  // 00088247 mov [esp+0x20], eax
        goto loc_000882B8;  // 0008824B jmp 0x000882B8
    }
    c.ecx = 0x1u;  // 0008824D mov ecx, 0x01
    c.ebp = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00088252 cvttss2si ebp, xmm0
    c.ecx = c.ecx - c.ebp;  // 00088256 sub ecx, ebp
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 00088258 cvtsi2ss xmm1, ecx
    c.eax = c.eax - c.ecx;  // 0008825C sub eax, ecx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0008825E addss xmm1, xmm0
    W32(c.esp + 0x70u, c.xmm[1].u[0]);  // 00088262 movss [esp+0x70], xmm1
    W32(c.esp + 0x20u, c.eax);  // 00088268 mov [esp+0x20], eax
    goto loc_000882B8;  // 0008826C jmp 0x000882B8
loc_0008826E:
    LoadSS(c, 1, R32(0x83EB20u));  // 0008826E movss xmm1, dword ptr [0x0083EB20]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) {  // 00088279 jnbe 0x00088280
        c.xmm[0] = c.xmm[1];  // 0008827B movaps xmm0, xmm1
        goto loc_0008828B;  // 0008827E jmp 0x0008828B
    }
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x6Cu, c.xmm[2].u[0]);  // 00088283 movss [esp+0x6C], xmm2
    if (fa > fb) goto loc_00088291;  // 00088289 jnbe 0x00088291
loc_0008828B:
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0008828B movss [esp+0x6C], xmm0
loc_00088291:
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 00088291 movss xmm0, dword ptr [esp+0x70]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) {  // 0008829A jnbe 0x000882A1
        c.xmm[0] = c.xmm[1];  // 0008829C movaps xmm0, xmm1
        goto loc_000882AC;  // 0008829F jmp 0x000882AC
    }
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x70u, c.xmm[2].u[0]);  // 000882A4 movss [esp+0x70], xmm2
    if (fa > fb) goto loc_000882B2;  // 000882AA jnbe 0x000882B2
loc_000882AC:
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 000882AC movss [esp+0x70], xmm0
loc_000882B2:
    LoadSS(c, 1, R32(c.esp + 0x70u));  // 000882B2 movss xmm1, dword ptr [esp+0x70]
loc_000882B8:
    c.eax = R32(c.esi + 0x34u);  // 000882B8 mov eax, [esi+0x34]
    c.eax = c.eax >> 1u;  // 000882BB shr eax, 0x01
    SetLow8(c.eax, (c.eax & 0xFF) & 0x1u);  // 000882BD and al, 0x01
    W8(c.esp + 0x1Cu, uint8_t((c.eax & 0xFF)));  // 000882BF mov byte ptr [esp+0x1C], al
    c.eax = R32(c.edx + 0x60u);  // 000882C3 mov eax, [edx+0x60]
    c.ecx = c.eax - 0x2u;  // 000882C6 lea ecx, [eax-0x02]
    if (int32_t(c.ecx) >= 0) {  // 000882CB jl 0x000882DD
        c.ecx = R32(c.edx + 0x64u);  // 000882CD mov ecx, [edx+0x64]
        c.eax = c.eax + c.eax * 4;  // 000882D0 lea eax, [eax+eax*4]
        c.eax = R32(c.ecx + c.eax * 4 - 0x1Cu);  // 000882D3 mov eax, [ecx+eax*4-0x1C]
        W32(c.esp + 0x14u, c.eax);  // 000882D7 mov [esp+0x14], eax
        goto loc_000882E7;  // 000882DB jmp 0x000882E7
    }
    c.ecx = R32(c.edx + 0x84u);  // 000882DD mov ecx, [edx+0x84]
    W32(c.esp + 0x14u, c.ecx);  // 000882E3 mov [esp+0x14], ecx
loc_000882E7:
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], F(c.edi + 0x24u)));  // 000882EB lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00088488;  // 000882EF jnp 0x00088488
    if ((uint32_t(R8(c.esp + 0x80u)) & 0x1u) == 0) goto loc_0008834C;  // 000882FD jz 0x0008834C
    ua = (c.ebx & 0xFF);
    c.ecx = R32(c.esi + 0x44u);  // 00088301 mov ecx, [esi+0x44]
    if (ua != 0) {  // 00088304 jz 0x0008831A
        c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00088306 cvtsi2ss xmm0, ecx
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0008830A mulss xmm0, xmm1
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0008830E cvttss2si eax, xmm0
        if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_00088331;  // 00088314 jl 0x00088331
        c.eax = 0u;  // 00088316 xor eax, eax
        goto loc_00088331;  // 00088318 jmp 0x00088331
    }
    c.edx = c.ecx - 0x1u;  // 0008831A lea edx, [ecx-0x01]
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 0008831D cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00088321 mulss xmm0, xmm1
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00088325 cvttss2si eax, xmm0
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_00088331;  // 0008832B jl 0x00088331
    c.eax = R32(c.esi + 0x44u);  // 0008832D mov eax, [esi+0x44]
    c.eax = c.eax - 1u;  // 00088330 dec eax
loc_00088331:
    c.ecx = R32(c.esp + 0x7Cu);  // 00088331 mov ecx, [esp+0x7C]
    c.edx = R32(c.esp + 0x78u);  // 00088335 mov edx, [esp+0x78]
    Push(c, c.ecx);  // 00088339 push ecx
    Push(c, c.edx);  // 0008833A push edx
    c.ecx = c.edi + 0x14u;  // 0008833B lea ecx, [edi+0x14]
    Push(c, c.ecx);  // 0008833E push ecx
    Push(c, c.eax);  // 0008833F push eax
    c.ecx = c.edi;  // 00088340 mov ecx, edi
    CallAt(c, 0x00087810, 0x00088347);  // 00088342 call 0x00087810
    goto loc_00088479;  // 00088347 jmp 0x00088479
loc_0008834C:
    ua = (c.ebx & 0xFF);
    c.eax = R32(c.esi + 0x44u);  // 0008834E mov eax, [esi+0x44]
    if (ua != 0) {  // 00088351 jz 0x0008836A
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 00088353 cvtsi2ss xmm0, eax
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00088357 mulss xmm0, xmm1
        c.ebx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0008835B cvttss2si ebx, xmm0
        c.ebp = c.ebx + 0x1u;  // 0008835F lea ebp, [ebx+0x01]
        if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_0008838E;  // 00088364 jl 0x0008838E
        c.ebp = 0u;  // 00088366 xor ebp, ebp
        goto loc_0008838E;  // 00088368 jmp 0x0008838E
    }
    c.ecx = c.eax - 0x1u;  // 0008836A lea ecx, [eax-0x01]
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0008836D cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00088371 mulss xmm0, xmm1
    c.ebx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00088375 cvttss2si ebx, xmm0
    if (int32_t(c.ebx) >= int32_t(c.eax)) {  // 0008837B jl 0x00088381
        c.ebx = R32(c.esi + 0x44u);  // 0008837D mov ebx, [esi+0x44]
        c.ebx = c.ebx - 1u;  // 00088380 dec ebx
    }
    c.eax = R32(c.esi + 0x44u);  // 00088381 mov eax, [esi+0x44]
    c.ebp = c.ebx + 0x1u;  // 00088384 lea ebp, [ebx+0x01]
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_0008838E;  // 00088389 jl 0x0008838E
    c.ebp = c.eax - 0x1u;  // 0008838B lea ebp, [eax-0x01]
loc_0008838E:
    Push(c, 0x0u);  // 0008838E push 0x00
    c.xmm[1].f[0] = float(int32_t(c.ebx));  // 00088390 cvtsi2ss xmm1, ebx
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00088394 subss xmm0, xmm1
    Push(c, c.edx);  // 00088398 push edx
    c.ecx = c.esp + 0x60u;  // 00088399 lea ecx, [esp+0x60]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0008839D movss [esp+0x34], xmm0
    CallAt(c, 0x00087AD0, 0x000883A8);  // 000883A3 call 0x00087AD0
    c.edx = R32(c.esp + 0x10u);  // 000883A8 mov edx, [esp+0x10]
    Push(c, 0x0u);  // 000883AC push 0x00
    Push(c, c.edx);  // 000883AE push edx
    c.ecx = c.esp + 0x50u;  // 000883AF lea ecx, [esp+0x50]
    CallAt(c, 0x00087AD0, 0x000883B8);  // 000883B3 call 0x00087AD0
    c.eax = R32(c.esp + 0x7Cu);  // 000883B8 mov eax, [esp+0x7C]
    c.ecx = R32(c.esp + 0x78u);  // 000883BC mov ecx, [esp+0x78]
    Push(c, c.eax);  // 000883C0 push eax
    Push(c, c.ecx);  // 000883C1 push ecx
    c.edx = c.esp + 0x60u;  // 000883C2 lea edx, [esp+0x60]
    Push(c, c.edx);  // 000883C6 push edx
    Push(c, c.ebx);  // 000883C7 push ebx
    c.ecx = c.edi;  // 000883C8 mov ecx, edi
    CallAt(c, 0x00087810, 0x000883CF);  // 000883CA call 0x00087810
    c.eax = R32(c.esp + 0x7Cu);  // 000883CF mov eax, [esp+0x7C]
    c.ecx = R32(c.esp + 0x78u);  // 000883D3 mov ecx, [esp+0x78]
    Push(c, c.eax);  // 000883D7 push eax
    Push(c, c.ecx);  // 000883D8 push ecx
    c.edx = c.esp + 0x50u;  // 000883D9 lea edx, [esp+0x50]
    Push(c, c.edx);  // 000883DD push edx
    Push(c, c.ebp);  // 000883DE push ebp
    c.ecx = c.edi;  // 000883DF mov ecx, edi
    CallAt(c, 0x00087810, 0x000883E6);  // 000883E1 call 0x00087810
    if (int32_t(c.ebx) <= int32_t(c.ebp)) goto loc_0008844C;  // 000883E8 jle 0x0008844C
    c.eax = R32(c.esp + 0x18u);  // 000883EA mov eax, [esp+0x18]
    c.ebp = R32(c.esp + 0x14u);  // 000883EE mov ebp, [esp+0x14]
    ua = c.ebp;
    c.ecx = R32(c.eax + 0xC4u);  // 000883F4 mov ecx, [eax+0xC4]
    c.edx = R32(c.esi + 0x50u);  // 000883FA mov edx, [esi+0x50]
    c.ebx = R32(c.eax + 0x88u);  // 000883FD mov ebx, [eax+0x88]
    W32(c.esp + 0x24u, c.ecx);  // 00088403 mov [esp+0x24], ecx
    W32(c.esp + 0x28u, c.edx);  // 00088407 mov [esp+0x28], edx
    if (int32_t(ua) <= 0) goto loc_0008844C;  // 0008840B jle 0x0008844C
    // 0008840D lea ecx, [ecx] (filler)
loc_00088410:
    c.eax = c.esp + 0x24u;  // 00088410 lea eax, [esp+0x24]
    W32(c.esp + 0x40u, c.eax);  // 00088414 mov [esp+0x40], eax
    c.eax = R32(c.edi + 0x2Cu);  // 00088418 mov eax, [edi+0x2C]
    c.ecx = c.esp + 0x28u;  // 0008841B lea ecx, [esp+0x28]
    W32(c.esp + 0x44u, c.ecx);  // 0008841F mov [esp+0x44], ecx
    c.ecx = R32(c.ebx + 0x20u);  // 00088423 mov ecx, [ebx+0x20]
    W32(c.esp + 0x38u, c.esi);  // 00088426 mov [esp+0x38], esi
    W32(c.esp + 0x3Cu, c.ebx);  // 0008842A mov [esp+0x3C], ebx
    c.eax = R32(c.eax + 0x10u);  // 0008842E mov eax, [eax+0x10]
    c.edx = R32(c.ecx);  // 00088431 mov edx, [ecx]
    Push(c, c.eax);  // 00088433 push eax
    c.eax = R32(c.esp + 0x20u);  // 00088434 mov eax, [esp+0x20]
    Push(c, c.eax);  // 00088438 push eax
    c.eax = R32(c.esp + 0x58u);  // 00088439 mov eax, [esp+0x58]
    Push(c, c.eax);  // 0008843D push eax
    c.eax = c.esp + 0x44u;  // 0008843E lea eax, [esp+0x44]
    Push(c, c.eax);  // 00088442 push eax
    CallAt(c, R32(c.edx + 0x28u), 0x00088446);  // 00088443 call [edx+0x28]
    c.ebx = c.ebx + 0x30u;  // 00088446 add ebx, 0x30
    c.ebp = c.ebp - 1u;  // 00088449 dec ebp
    if (c.ebp != 0) goto loc_00088410;  // 0008844A jnz 0x00088410
loc_0008844C:
    c.eax = R32(c.esp + 0x2Cu);  // 0008844C mov eax, [esp+0x2C]
    c.ecx = c.esp + 0x48u;  // 00088450 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00088454 push ecx
    c.edx = c.esp + 0x5Cu;  // 00088455 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00088459 push edx
    Push(c, c.eax);  // 0008845A push eax
    c.ecx = c.edi + 0x14u;  // 0008845B lea ecx, [edi+0x14]
    Push(c, c.ecx);  // 0008845E push ecx
    CallAt(c, 0x00087890, 0x00088464);  // 0008845F call 0x00087890
    c.esp = c.esp + 0x10u;  // 00088464 add esp, 0x10
    c.ecx = c.esp + 0x48u;  // 00088467 lea ecx, [esp+0x48]
    CallAt(c, 0x00086DA0, 0x00088470);  // 0008846B call 0x00086DA0
    c.ecx = c.esp + 0x58u;  // 00088470 lea ecx, [esp+0x58]
    CallAt(c, 0x00086DA0, 0x00088479);  // 00088474 call 0x00086DA0
loc_00088479:
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 00088479 movss xmm0, dword ptr [esp+0x70]
    c.edx = R32(c.esp + 0x10u);  // 0008847F mov edx, [esp+0x10]
    W32(c.edi + 0x24u, c.xmm[0].u[0]);  // 00088483 movss [edi+0x24], xmm0
loc_00088488:
    ua = uint32_t(R8(c.esp + 0x80u)); ub = 0x1u;
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x34u)));  // 00088490 mov al, byte ptr [esi+0x34]
    if ((ua & ub) == 0) goto loc_000884E7;  // 00088493 jz 0x000884E7
    ua = (c.eax & 0xFF); ub = 0x1u;
    c.ecx = R32(c.esi + 0x44u);  // 00088497 mov ecx, [esi+0x44]
    if ((ua & ub) != 0) {  // 0008849A jz 0x000884B2
        c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0008849C cvtsi2ss xmm0, ecx
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x6Cu));  // 000884A0 mulss xmm0, [esp+0x6C]
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 000884A6 cvttss2si eax, xmm0
        if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_000884CB;  // 000884AC jl 0x000884CB
        c.eax = 0u;  // 000884AE xor eax, eax
        goto loc_000884CB;  // 000884B0 jmp 0x000884CB
    }
    c.edx = c.ecx - 0x1u;  // 000884B2 lea edx, [ecx-0x01]
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 000884B5 cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x6Cu));  // 000884B9 mulss xmm0, [esp+0x6C]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 000884BF cvttss2si eax, xmm0
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_000884CB;  // 000884C5 jl 0x000884CB
    c.eax = R32(c.esi + 0x44u);  // 000884C7 mov eax, [esi+0x44]
    c.eax = c.eax - 1u;  // 000884CA dec eax
loc_000884CB:
    c.ecx = R32(c.esp + 0x7Cu);  // 000884CB mov ecx, [esp+0x7C]
    c.edx = R32(c.esp + 0x78u);  // 000884CF mov edx, [esp+0x78]
    c.ebp = R32(c.esp + 0x74u);  // 000884D3 mov ebp, [esp+0x74]
    Push(c, c.ecx);  // 000884D7 push ecx
    Push(c, c.edx);  // 000884D8 push edx
    Push(c, c.ebp);  // 000884D9 push ebp
    Push(c, c.eax);  // 000884DA push eax
    c.ecx = c.edi;  // 000884DB mov ecx, edi
    CallAt(c, 0x00087810, 0x000884E2);  // 000884DD call 0x00087810
    goto loc_0008862D;  // 000884E2 jmp 0x0008862D
loc_000884E7:
    ua = (c.eax & 0xFF); ub = 0x1u;
    c.eax = R32(c.esi + 0x44u);  // 000884E9 mov eax, [esi+0x44]
    if ((ua & ub) != 0) {  // 000884EC jz 0x00088510
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 000884EE cvtsi2ss xmm0, eax
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x6Cu));  // 000884F2 mulss xmm0, [esp+0x6C]
        c.ebx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 000884F8 cvttss2si ebx, xmm0
        if (int32_t(c.ebx) >= int32_t(c.eax)) {  // 000884FE jl 0x00088502
            c.ebx = 0u;  // 00088500 xor ebx, ebx
        }
        c.eax = R32(c.esi + 0x44u);  // 00088502 mov eax, [esi+0x44]
        c.ebp = c.ebx + 0x1u;  // 00088505 lea ebp, [ebx+0x01]
        if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_00088536;  // 0008850A jl 0x00088536
        c.ebp = 0u;  // 0008850C xor ebp, ebp
        goto loc_00088536;  // 0008850E jmp 0x00088536
    }
    c.ecx = c.eax - 0x1u;  // 00088510 lea ecx, [eax-0x01]
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00088513 cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x6Cu));  // 00088517 mulss xmm0, [esp+0x6C]
    c.ebx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0008851D cvttss2si ebx, xmm0
    if (int32_t(c.ebx) >= int32_t(c.eax)) {  // 00088523 jl 0x00088529
        c.ebx = R32(c.esi + 0x44u);  // 00088525 mov ebx, [esi+0x44]
        c.ebx = c.ebx - 1u;  // 00088528 dec ebx
    }
    c.eax = R32(c.esi + 0x44u);  // 00088529 mov eax, [esi+0x44]
    c.ebp = c.ebx + 0x1u;  // 0008852C lea ebp, [ebx+0x01]
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_00088536;  // 00088531 jl 0x00088536
    c.ebp = c.eax - 0x1u;  // 00088533 lea ebp, [eax-0x01]
loc_00088536:
    Push(c, 0x0u);  // 00088536 push 0x00
    c.xmm[1].f[0] = float(int32_t(c.ebx));  // 00088538 cvtsi2ss xmm1, ebx
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0008853C subss xmm0, xmm1
    Push(c, c.edx);  // 00088540 push edx
    c.ecx = c.esp + 0x60u;  // 00088541 lea ecx, [esp+0x60]
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 00088545 movss [esp+0x88], xmm0
    CallAt(c, 0x00087AD0, 0x00088553);  // 0008854E call 0x00087AD0
    c.edx = R32(c.esp + 0x10u);  // 00088553 mov edx, [esp+0x10]
    Push(c, 0x0u);  // 00088557 push 0x00
    Push(c, c.edx);  // 00088559 push edx
    c.ecx = c.esp + 0x40u;  // 0008855A lea ecx, [esp+0x40]
    CallAt(c, 0x00087AD0, 0x00088563);  // 0008855E call 0x00087AD0
    c.eax = R32(c.esp + 0x7Cu);  // 00088563 mov eax, [esp+0x7C]
    c.ecx = R32(c.esp + 0x78u);  // 00088567 mov ecx, [esp+0x78]
    Push(c, c.eax);  // 0008856B push eax
    Push(c, c.ecx);  // 0008856C push ecx
    c.edx = c.esp + 0x60u;  // 0008856D lea edx, [esp+0x60]
    Push(c, c.edx);  // 00088571 push edx
    Push(c, c.ebx);  // 00088572 push ebx
    c.ecx = c.edi;  // 00088573 mov ecx, edi
    CallAt(c, 0x00087810, 0x0008857A);  // 00088575 call 0x00087810
    c.eax = R32(c.esp + 0x7Cu);  // 0008857A mov eax, [esp+0x7C]
    c.ecx = R32(c.esp + 0x78u);  // 0008857E mov ecx, [esp+0x78]
    Push(c, c.eax);  // 00088582 push eax
    Push(c, c.ecx);  // 00088583 push ecx
    c.edx = c.esp + 0x40u;  // 00088584 lea edx, [esp+0x40]
    Push(c, c.edx);  // 00088588 push edx
    Push(c, c.ebp);  // 00088589 push ebp
    c.ecx = c.edi;  // 0008858A mov ecx, edi
    CallAt(c, 0x00087810, 0x00088591);  // 0008858C call 0x00087810
    if (int32_t(c.ebx) <= int32_t(c.ebp)) goto loc_000885FC;  // 00088593 jle 0x000885FC
    c.eax = R32(c.esp + 0x18u);  // 00088595 mov eax, [esp+0x18]
    c.ebp = R32(c.esp + 0x14u);  // 00088599 mov ebp, [esp+0x14]
    ua = c.ebp;
    c.ecx = R32(c.eax + 0xC4u);  // 0008859F mov ecx, [eax+0xC4]
    c.edx = R32(c.esi + 0x50u);  // 000885A5 mov edx, [esi+0x50]
    c.ebx = R32(c.eax + 0x88u);  // 000885A8 mov ebx, [eax+0x88]
    W32(c.esp + 0x70u, c.ecx);  // 000885AE mov [esp+0x70], ecx
    W32(c.esp + 0x7Cu, c.edx);  // 000885B2 mov [esp+0x7C], edx
    if (int32_t(ua) <= 0) goto loc_000885FC;  // 000885B6 jle 0x000885FC
    goto loc_000885C0;  // 000885B8 jmp 0x000885C0
loc_000885C0:
    c.eax = c.esp + 0x70u;  // 000885C0 lea eax, [esp+0x70]
    W32(c.esp + 0x50u, c.eax);  // 000885C4 mov [esp+0x50], eax
    c.eax = R32(c.edi + 0x2Cu);  // 000885C8 mov eax, [edi+0x2C]
    c.ecx = c.esp + 0x7Cu;  // 000885CB lea ecx, [esp+0x7C]
    W32(c.esp + 0x54u, c.ecx);  // 000885CF mov [esp+0x54], ecx
    c.ecx = R32(c.ebx + 0x20u);  // 000885D3 mov ecx, [ebx+0x20]
    W32(c.esp + 0x48u, c.esi);  // 000885D6 mov [esp+0x48], esi
    W32(c.esp + 0x4Cu, c.ebx);  // 000885DA mov [esp+0x4C], ebx
    c.eax = R32(c.eax + 0x10u);  // 000885DE mov eax, [eax+0x10]
    c.edx = R32(c.ecx);  // 000885E1 mov edx, [ecx]
    Push(c, c.eax);  // 000885E3 push eax
    c.eax = R32(c.esp + 0x20u);  // 000885E4 mov eax, [esp+0x20]
    Push(c, c.eax);  // 000885E8 push eax
    c.eax = R32(c.esp + 0x48u);  // 000885E9 mov eax, [esp+0x48]
    Push(c, c.eax);  // 000885ED push eax
    c.eax = c.esp + 0x54u;  // 000885EE lea eax, [esp+0x54]
    Push(c, c.eax);  // 000885F2 push eax
    CallAt(c, R32(c.edx + 0x28u), 0x000885F6);  // 000885F3 call [edx+0x28]
    c.ebx = c.ebx + 0x30u;  // 000885F6 add ebx, 0x30
    c.ebp = c.ebp - 1u;  // 000885F9 dec ebp
    if (c.ebp != 0) goto loc_000885C0;  // 000885FA jnz 0x000885C0
loc_000885FC:
    c.eax = R32(c.esp + 0x80u);  // 000885FC mov eax, [esp+0x80]
    c.ebp = R32(c.esp + 0x74u);  // 00088603 mov ebp, [esp+0x74]
    c.ecx = c.esp + 0x38u;  // 00088607 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0008860B push ecx
    c.edx = c.esp + 0x5Cu;  // 0008860C lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00088610 push edx
    Push(c, c.eax);  // 00088611 push eax
    Push(c, c.ebp);  // 00088612 push ebp
    CallAt(c, 0x00087890, 0x00088618);  // 00088613 call 0x00087890
    c.esp = c.esp + 0x10u;  // 00088618 add esp, 0x10
    c.ecx = c.esp + 0x38u;  // 0008861B lea ecx, [esp+0x38]
    CallAt(c, 0x00086DA0, 0x00088624);  // 0008861F call 0x00086DA0
    c.ecx = c.esp + 0x58u;  // 00088624 lea ecx, [esp+0x58]
    CallAt(c, 0x00086DA0, 0x0008862D);  // 00088628 call 0x00086DA0
loc_0008862D:
    Push(c, 0x1u);  // 0008862D push 0x01
    Push(c, c.ebp);  // 0008862F push ebp
    c.ecx = c.esp + 0x60u;  // 00088630 lea ecx, [esp+0x60]
    CallAt(c, 0x00087BB0, 0x00088639);  // 00088634 call 0x00087BB0
    c.ecx = R32(c.esp + 0x10u);  // 00088639 mov ecx, [esp+0x10]
    c.edx = R32(c.ecx + 0x60u);  // 0008863D mov edx, [ecx+0x60]
    c.eax = R32(c.esp + 0x18u);  // 00088640 mov eax, [esp+0x18]
    c.ecx = R32(c.eax + 0xC4u);  // 00088644 mov ecx, [eax+0xC4]
    c.edx = c.edx - 1u;  // 0008864A dec edx
    W32(c.esp + 0x30u, c.ecx);  // 0008864B mov [esp+0x30], ecx
    W32(c.esp + 0x5Cu, c.edx);  // 0008864F mov [esp+0x5C], edx
    c.edx = R32(c.esi + 0x50u);  // 00088653 mov edx, [esi+0x50]
    W32(c.esp + 0x34u, c.edx);  // 00088656 mov [esp+0x34], edx
    c.ebx = R32(c.eax + 0x88u);  // 0008865A mov ebx, [eax+0x88]
    c.eax = R32(c.esp + 0x14u);  // 00088660 mov eax, [esp+0x14]
    if (int32_t(c.eax) <= 0) goto loc_000886BC;  // 00088666 jle 0x000886BC
    W32(c.esp + 0x70u, c.eax);  // 00088668 mov [esp+0x70], eax
    // 0008866C lea esp, [esp] (filler)
loc_00088670:
    c.eax = c.esp + 0x30u;  // 00088670 lea eax, [esp+0x30]
    W32(c.esp + 0x50u, c.eax);  // 00088674 mov [esp+0x50], eax
    c.eax = R32(c.edi + 0x2Cu);  // 00088678 mov eax, [edi+0x2C]
    c.ecx = c.esp + 0x34u;  // 0008867B lea ecx, [esp+0x34]
    W32(c.esp + 0x54u, c.ecx);  // 0008867F mov [esp+0x54], ecx
    c.ecx = R32(c.ebx + 0x20u);  // 00088683 mov ecx, [ebx+0x20]
    W32(c.esp + 0x48u, c.esi);  // 00088686 mov [esp+0x48], esi
    W32(c.esp + 0x4Cu, c.ebx);  // 0008868A mov [esp+0x4C], ebx
    c.eax = R32(c.eax + 0x10u);  // 0008868E mov eax, [eax+0x10]
    c.edx = R32(c.ecx);  // 00088691 mov edx, [ecx]
    Push(c, c.eax);  // 00088693 push eax
    c.eax = R32(c.esp + 0x20u);  // 00088694 mov eax, [esp+0x20]
    Push(c, c.eax);  // 00088698 push eax
    c.eax = R32(c.esp + 0x28u);  // 00088699 mov eax, [esp+0x28]
    Push(c, c.eax);  // 0008869D push eax
    c.eax = R32(c.edi + 0x1Cu);  // 0008869E mov eax, [edi+0x1C]
    Push(c, c.eax);  // 000886A1 push eax
    c.eax = R32(c.ebp + 0x8u);  // 000886A2 mov eax, [ebp+0x08]
    Push(c, c.eax);  // 000886A5 push eax
    c.eax = c.esp + 0x5Cu;  // 000886A6 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 000886AA push eax
    CallAt(c, R32(c.edx + 0x2Cu), 0x000886AE);  // 000886AB call [edx+0x2C]
    c.eax = R32(c.esp + 0x70u);  // 000886AE mov eax, [esp+0x70]
    c.ebx = c.ebx + 0x30u;  // 000886B2 add ebx, 0x30
    c.eax = c.eax - 1u;  // 000886B5 dec eax
    ua = c.eax;
    W32(c.esp + 0x70u, c.eax);  // 000886B6 mov [esp+0x70], eax
    if (ua != 0) goto loc_00088670;  // 000886BA jnz 0x00088670
loc_000886BC:
    c.ecx = c.esp + 0x58u;  // 000886BC lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 000886C0 push ecx
    c.ecx = c.edi + 0x14u;  // 000886C1 lea ecx, [edi+0x14]
    CallAt(c, 0x00086E50, 0x000886C9);  // 000886C4 call 0x00086E50
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 000886C9 movss xmm0, dword ptr [esp+0x6C]
    c.ecx = c.esp + 0x58u;  // 000886CF lea ecx, [esp+0x58]
    W32(c.edi + 0x24u, c.xmm[0].u[0]);  // 000886D3 movss [edi+0x24], xmm0
    CallAt(c, 0x00086DA0, 0x000886DD);  // 000886D8 call 0x00086DA0
    c.edi = Pop(c);  // 000886DD pop edi
    c.esi = Pop(c);  // 000886DE pop esi
    c.ebp = Pop(c);  // 000886DF pop ebp
    c.ebx = Pop(c);  // 000886E0 pop ebx
    c.esp = c.esp + 0x58u;  // 000886E1 add esp, 0x58
    return Ret(c, 0x18);  // 000886E4 ret 0x18
}

// NAL_DeletingDtor (0008B480)
// the deleting destructors of NAL_AnimTrack (0x87420), NAL_AnimPlayer (0x8ED50) and NAL_StreamedAnim (0x8E370):
// the destructor, then the free when flags bit 0 is set; self
void NAL_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0008B480 push esi
    c.esi = c.ecx;  // 0008B481 mov esi, ecx
    CallAt(c, 0x00087420, 0x0008B488);  // 0008B483 call 0x00087420
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0008B48D jz 0x0008B498
        Push(c, c.esi);  // 0008B48F push esi
        CallAt(c, 0x000939B0, 0x0008B495);  // 0008B490 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0008B495 add esp, 0x04
    }
    c.eax = c.esi;  // 0008B498 mov eax, esi
    c.esi = Pop(c);  // 0008B49A pop esi
    return Ret(c, 0x4);  // 0008B49B ret 0x04
}

// Func_0008B4A0 (0008B4A0)
// NAL_AnimTrack_Sample (0x881c0, track in ecx) with flags 0 (stdcall: time, previous, dst, src, min level)
void Func_0008B4A0(X86Context& c) {
    c.eax = R32(c.esp + 0x14u);  // 0008B4A0 mov eax, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 0008B4A4 mov edx, [esp+0x10]
    Push(c, 0x0u);  // 0008B4A8 push 0x00
    Push(c, c.eax);  // 0008B4AA push eax
    c.eax = R32(c.esp + 0x14u);  // 0008B4AB mov eax, [esp+0x14]
    Push(c, c.edx);  // 0008B4AF push edx
    c.edx = R32(c.esp + 0x14u);  // 0008B4B0 mov edx, [esp+0x14]
    Push(c, c.eax);  // 0008B4B4 push eax
    c.eax = R32(c.esp + 0x14u);  // 0008B4B5 mov eax, [esp+0x14]
    Push(c, c.edx);  // 0008B4B9 push edx
    Push(c, c.eax);  // 0008B4BA push eax
    CallAt(c, 0x000881C0, 0x0008B4C0);  // 0008B4BB call 0x000881C0
    return Ret(c, 0x14);  // 0008B4C0 ret 0x14
}

// NAL_FindClip (0008D950)
// NAL_FindClip: the clip manager's (0x00909830) lookup of name
void NAL_FindClip(X86Context& c) {
    c.ecx = R32(0x909830u);  // 0008D950 mov ecx, [0x00909830]
    c.edx = R32(c.esp + 0x4u);  // 0008D956 mov edx, [esp+0x04]
    c.eax = R32(c.ecx);  // 0008D95A mov eax, [ecx]
    Push(c, c.edx);  // 0008D95C push edx
    CallAt(c, R32(c.eax + 0x8u), 0x0008D960);  // 0008D95D call [eax+0x08]
    return Ret(c);  // 0008D960 ret
}

// NAL_PtrField4 (0008D9A0)
// NAL_PtrField4: p's +4, or 0 without p
void NAL_PtrField4(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0008D9A0 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 0008D9A6 jz 0x0008D9AC
        c.eax = R32(c.eax + 0x4u);  // 0008D9A8 mov eax, [eax+0x04]
        return Ret(c);  // 0008D9AB ret
    }
    c.eax = 0u;  // 0008D9AC xor eax, eax
    return Ret(c);  // 0008D9AE ret
}

// NAL_AnimFile_Fixup (0008D9B0)
// NAL_AnimFile_Fixup: the file's skeletons (+0xc of them, names of 0x20 bytes from +0x48) looked up in the
// skeleton manager (0x00909838) into a temporary table; then each clip (+0x34, offsets from the file, linked at +4)
// made a pointer, given its skeleton (+0x30 from its index +0x28) and the vtable of the skeleton's type (0x00093f10
// of the registry 0x00903fe0: its +0x20's +0x28), set up (its +0xc and +4 virtuals, +0x3c cleared) and added to
// the clip manager (0x00909830); the file flagged 8. Always 1 in al
void NAL_AnimFile_Fixup(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 0008D9B0 push ebx
    Push(c, c.ebp);  // 0008D9B1 push ebp
    Push(c, c.esi);  // 0008D9B2 push esi
    Push(c, c.edi);  // 0008D9B3 push edi
    c.edi = R32(c.esp + 0x14u);  // 0008D9B4 mov edi, [esp+0x14]
    c.eax = R32(c.edi + 0xCu);  // 0008D9B8 mov eax, [edi+0x0C]
    Push(c, 0x0u);  // 0008D9BB push 0x00
    c.eax = c.eax << 2u;  // 0008D9BD shl eax, 0x02
    Push(c, 0x4u);  // 0008D9C0 push 0x04
    Push(c, c.eax);  // 0008D9C2 push eax
    c.ebx = c.edi + 0x48u;  // 0008D9C3 lea ebx, [edi+0x48]
    CallAt(c, 0x00093950, 0x0008D9CB);  // 0008D9C6 call 0x00093950
    c.ebp = c.eax;  // 0008D9CB mov ebp, eax
    c.eax = R32(c.edi + 0xCu);  // 0008D9CD mov eax, [edi+0x0C]
    c.esp = c.esp + 0xCu;  // 0008D9D0 add esp, 0x0C
    c.esi = 0u;  // 0008D9D3 xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_0008D9FB;  // 0008D9D7 jle 0x0008D9FB
    // 0008D9D9 lea esp, [esp] (filler)
loc_0008D9E0:
    c.ecx = R32(0x909838u);  // 0008D9E0 mov ecx, [0x00909838]
    c.edx = R32(c.ecx);  // 0008D9E6 mov edx, [ecx]
    Push(c, c.ebx);  // 0008D9E8 push ebx
    CallAt(c, R32(c.edx + 0x8u), 0x0008D9EC);  // 0008D9E9 call [edx+0x08]
    W32(c.ebp + c.esi * 4, c.eax);  // 0008D9EC mov [ebp+esi*4], eax
    c.eax = R32(c.edi + 0xCu);  // 0008D9F0 mov eax, [edi+0x0C]
    c.esi = c.esi + 1u;  // 0008D9F3 inc esi
    c.ebx = c.ebx + 0x20u;  // 0008D9F4 add ebx, 0x20
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_0008D9E0;  // 0008D9F9 jl 0x0008D9E0
loc_0008D9FB:
    c.eax = R32(c.edi + 0x34u);  // 0008D9FB mov eax, [edi+0x34]
    if (c.eax == 0) goto loc_0008DA62;  // 0008DA00 jz 0x0008DA62
    c.esi = c.eax + c.edi * 1;  // 0008DA02 lea esi, [eax+edi*1]
    ua = c.esi;
    W32(c.edi + 0x34u, c.esi);  // 0008DA07 mov [edi+0x34], esi
    if (ua == 0) goto loc_0008DA62;  // 0008DA0A jz 0x0008DA62
    // 0008DA0C lea esp, [esp] (filler)
loc_0008DA10:
    c.eax = R32(c.esi + 0x4u);  // 0008DA10 mov eax, [esi+0x04]
    if (c.eax != 0) {  // 0008DA15 jz 0x0008DA1C
        c.eax = c.eax + c.esi;  // 0008DA17 add eax, esi
        W32(c.esi + 0x4u, c.eax);  // 0008DA19 mov [esi+0x04], eax
    }
    c.eax = R32(c.esi + 0x28u);  // 0008DA1C mov eax, [esi+0x28]
    c.eax = R32(c.ebp + c.eax * 4);  // 0008DA1F mov eax, [ebp+eax*4]
    W32(c.esi + 0x30u, c.eax);  // 0008DA23 mov [esi+0x30], eax
    c.eax = c.eax + 0x28u;  // 0008DA26 add eax, 0x28
    Push(c, c.eax);  // 0008DA29 push eax
    c.ecx = 0x903FE0u;  // 0008DA2A mov ecx, 0x903FE0
    CallAt(c, 0x00093F10, 0x0008DA34);  // 0008DA2F call 0x00093F10
    c.ecx = R32(c.eax + 0x20u);  // 0008DA34 mov ecx, [eax+0x20]
    c.eax = R32(c.ecx + 0x28u);  // 0008DA37 mov eax, [ecx+0x28]
    c.ecx = c.esi;  // 0008DA3A mov ecx, esi
    W32(c.esi, c.eax);  // 0008DA3C mov [esi], eax
    CallAt(c, R32(c.eax + 0xCu), 0x0008DA41);  // 0008DA3E call [eax+0x0C]
    c.edx = R32(c.esi);  // 0008DA41 mov edx, [esi]
    c.ecx = c.esi;  // 0008DA43 mov ecx, esi
    W32(c.esi + 0x3Cu, 0x0u);  // 0008DA45 mov dword ptr [esi+0x3C], 0x00
    CallAt(c, R32(c.edx + 0x4u), 0x0008DA4F);  // 0008DA4C call [edx+0x04]
    c.ecx = R32(0x909830u);  // 0008DA4F mov ecx, [0x00909830]
    c.eax = R32(c.ecx);  // 0008DA55 mov eax, [ecx]
    Push(c, c.esi);  // 0008DA57 push esi
    CallAt(c, R32(c.eax + 0xCu), 0x0008DA5B);  // 0008DA58 call [eax+0x0C]
    c.esi = R32(c.esi + 0x4u);  // 0008DA5B mov esi, [esi+0x04]
    if (c.esi != 0) goto loc_0008DA10;  // 0008DA60 jnz 0x0008DA10
loc_0008DA62:
    Push(c, c.ebp);  // 0008DA62 push ebp
    CallAt(c, 0x000939B0, 0x0008DA68);  // 0008DA63 call 0x000939B0
    c.eax = R32(c.edi + 0x4u);  // 0008DA68 mov eax, [edi+0x04]
    c.esp = c.esp + 0x4u;  // 0008DA6B add esp, 0x04
    c.eax = c.eax | 0x8u;  // 0008DA6E or eax, 0x08
    W32(c.edi + 0x4u, c.eax);  // 0008DA71 mov [edi+0x04], eax
    c.edi = Pop(c);  // 0008DA74 pop edi
    c.esi = Pop(c);  // 0008DA75 pop esi
    c.ebp = Pop(c);  // 0008DA76 pop ebp
    SetLow8(c.eax, 0x1u);  // 0008DA77 mov al, 0x01
    c.ebx = Pop(c);  // 0008DA79 pop ebx
    return Ret(c);  // 0008DA7A ret
}

// NAL_AnimFile_Register (0008DBB0)
// NAL_AnimFile_Register: the file by its name (the first argument, 0x20 bytes) from the file manager (0x0090982c)
// with its user count (+0x44) raised; otherwise the loaded file (second argument) given the name, one user and
// flag 4, fixed up (NAL_AnimFile_Fixup) and added to the manager. The file, or 0 when the fixup fails
void NAL_AnimFile_Register(X86Context& c) {
    c.ecx = R32(0x90982Cu);  // 0008DBB0 mov ecx, [0x0090982C]
    c.eax = R32(c.ecx);  // 0008DBB6 mov eax, [ecx]
    Push(c, c.esi);  // 0008DBB8 push esi
    Push(c, c.edi);  // 0008DBB9 push edi
    c.edi = R32(c.esp + 0xCu);  // 0008DBBA mov edi, [esp+0x0C]
    Push(c, c.edi);  // 0008DBBE push edi
    CallAt(c, R32(c.eax + 0x8u), 0x0008DBC2);  // 0008DBBF call [eax+0x08]
    c.esi = c.eax;  // 0008DBC2 mov esi, eax
    if (c.esi != 0) {  // 0008DBC6 jz 0x0008DBD0
        W32(c.esi + 0x44u, R32(c.esi + 0x44u) + 1u);  // 0008DBC8 inc [esi+0x44]
        c.edi = Pop(c);  // 0008DBCB pop edi
        c.eax = c.esi;  // 0008DBCC mov eax, esi
        c.esi = Pop(c);  // 0008DBCE pop esi
        return Ret(c);  // 0008DBCF ret
    }
    c.esi = R32(c.esp + 0x10u);  // 0008DBD0 mov esi, [esp+0x10]
    c.ecx = R32(c.edi);  // 0008DBD4 mov ecx, [edi]
    W32(c.esi + 0x10u, c.ecx);  // 0008DBD6 mov [esi+0x10], ecx
    c.edx = R32(c.edi + 0x4u);  // 0008DBD9 mov edx, [edi+0x04]
    W32(c.esi + 0x14u, c.edx);  // 0008DBDC mov [esi+0x14], edx
    c.eax = R32(c.edi + 0x8u);  // 0008DBDF mov eax, [edi+0x08]
    W32(c.esi + 0x18u, c.eax);  // 0008DBE2 mov [esi+0x18], eax
    c.ecx = R32(c.edi + 0xCu);  // 0008DBE5 mov ecx, [edi+0x0C]
    W32(c.esi + 0x1Cu, c.ecx);  // 0008DBE8 mov [esi+0x1C], ecx
    c.edx = R32(c.edi + 0x10u);  // 0008DBEB mov edx, [edi+0x10]
    W32(c.esi + 0x20u, c.edx);  // 0008DBEE mov [esi+0x20], edx
    c.eax = R32(c.edi + 0x14u);  // 0008DBF1 mov eax, [edi+0x14]
    W32(c.esi + 0x24u, c.eax);  // 0008DBF4 mov [esi+0x24], eax
    c.ecx = R32(c.edi + 0x18u);  // 0008DBF7 mov ecx, [edi+0x18]
    W32(c.esi + 0x28u, c.ecx);  // 0008DBFA mov [esi+0x28], ecx
    c.edx = R32(c.edi + 0x1Cu);  // 0008DBFD mov edx, [edi+0x1C]
    W32(c.esi + 0x2Cu, c.edx);  // 0008DC00 mov [esi+0x2C], edx
    c.eax = R32(c.esi + 0x4u);  // 0008DC03 mov eax, [esi+0x04]
    c.eax = c.eax | 0x4u;  // 0008DC06 or eax, 0x04
    Push(c, c.esi);  // 0008DC09 push esi
    W32(c.esi + 0x44u, 0x1u);  // 0008DC0A mov dword ptr [esi+0x44], 0x01
    W32(c.esi + 0x4u, c.eax);  // 0008DC11 mov [esi+0x04], eax
    CallAt(c, 0x0008D9B0, 0x0008DC19);  // 0008DC14 call 0x0008D9B0
    c.esp = c.esp + 0x4u;  // 0008DC19 add esp, 0x04
    if ((c.eax & 0xFF) == 0) {  // 0008DC1E jnz 0x0008DC25
        c.edi = Pop(c);  // 0008DC20 pop edi
        c.eax = 0u;  // 0008DC21 xor eax, eax
        c.esi = Pop(c);  // 0008DC23 pop esi
        return Ret(c);  // 0008DC24 ret
    }
    c.ecx = R32(0x90982Cu);  // 0008DC25 mov ecx, [0x0090982C]
    c.eax = R32(c.ecx);  // 0008DC2B mov eax, [ecx]
    Push(c, c.esi);  // 0008DC2D push esi
    CallAt(c, R32(c.eax + 0xCu), 0x0008DC31);  // 0008DC2E call [eax+0x0C]
    c.edi = Pop(c);  // 0008DC31 pop edi
    c.eax = c.esi;  // 0008DC32 mov eax, esi
    c.esi = Pop(c);  // 0008DC34 pop esi
    return Ret(c);  // 0008DC35 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0007BD20) { decomp::exact::NAL_GenericAnim_DestroyState(ctx); }
DECOMP_FUNC(0007BD40) { decomp::exact::NAL_GenericAnim_DeletingDtor(ctx); }
DECOMP_FUNC(00086D30) { decomp::exact::NAL_GenericAnim_GetRootTransform(ctx); }
DECOMP_FUNC(00086DA0) { decomp::exact::NAL_AnimState_Destroy(ctx); }
DECOMP_FUNC(00086E50) { decomp::exact::NAL_AnimState_Copy(ctx); }
DECOMP_FUNC(00086EC0) { decomp::exact::NAL_AnimState_CopyRange(ctx); }
DECOMP_FUNC(00087030) { decomp::exact::NAL_GenericAnim_Init(ctx); }
DECOMP_FUNC(000872E0) { decomp::exact::NAL_GenericAnim_Unload(ctx); }
DECOMP_FUNC(00087420) { decomp::exact::NAL_AnimTrack_Dtor(ctx); }
DECOMP_FUNC(000874B0) { decomp::exact::NAL_AnimTrack_DecodeBlock(ctx); }
DECOMP_FUNC(00087690) { decomp::exact::NAL_AnimTrack_EvaluateFrame(ctx); }
DECOMP_FUNC(00087810) { decomp::exact::NAL_AnimTrack_SampleFrame(ctx); }
DECOMP_FUNC(00087890) { decomp::exact::NAL_AnimState_Blend(ctx); }
DECOMP_FUNC(000879A0) { decomp::exact::NAL_AnimState_BlendWeighted(ctx); }
DECOMP_FUNC(00087AD0) { decomp::exact::NAL_AnimState_Init(ctx); }
DECOMP_FUNC(00087BB0) { decomp::exact::NAL_AnimState_InitFrom(ctx); }
DECOMP_FUNC(00087DD0) { decomp::exact::NAL_AnimTrack_Construct(ctx); }
DECOMP_FUNC(000881C0) { decomp::exact::NAL_AnimTrack_Sample(ctx); }
DECOMP_FUNC(0008B480) { decomp::exact::NAL_DeletingDtor(ctx); }
DECOMP_FUNC(0008B4A0) { decomp::exact::Func_0008B4A0(ctx); }
DECOMP_FUNC(0008D950) { decomp::exact::NAL_FindClip(ctx); }
DECOMP_FUNC(0008D9A0) { decomp::exact::NAL_PtrField4(ctx); }
DECOMP_FUNC(0008D9B0) { decomp::exact::NAL_AnimFile_Fixup(ctx); }
DECOMP_FUNC(0008DBB0) { decomp::exact::NAL_AnimFile_Register(ctx); }
