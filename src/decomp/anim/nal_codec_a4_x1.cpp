// anim/nal_codec: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }

inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }

inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// Func_0007BE30 (0007BE30)
// the channel classes' small slots: type tags and value sizes (no arguments)
void Func_0007BE30(X86Context& c) {
    c.eax = 0x909820u;  // 0007BE30 mov eax, 0x909820
    return Ret(c);  // 0007BE35 ret
}

// Func_0007BE60 (0007BE60)
void Func_0007BE60(X86Context& c) {
    c.eax = 0x4u;  // 0007BE60 mov eax, 0x04
    return Ret(c);  // 0007BE65 ret
}

// Func_0007BE70 (0007BE70)
void Func_0007BE70(X86Context& c) {
    c.eax = 0x909826u;  // 0007BE70 mov eax, 0x909826
    return Ret(c);  // 0007BE75 ret
}

// Func_0007BE80 (0007BE80)
// type tag of the position+orientation class
void Func_0007BE80(X86Context& c) {
    c.eax = 0x909824u;  // 0007BE80 mov eax, 0x909824
    return Ret(c);  // 0007BE85 ret
}

// NAL_RleReader_ReadBytes (0007C260)
// NAL_RleReader_ReadBytes: count (third argument) bytes from the RLE reader (ecx: {pointer, run left, value}; the
// stream {count, value} byte pairs) to dst (first), stride (second) apart. eax as the game leaves it
void NAL_RleReader_ReadBytes(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0xCu);  // 0007C260 mov eax, [esp+0x0C]
    if (c.eax == 0) goto loc_0007C2A3;  // 0007C266 jz 0x0007C2A3
    Push(c, c.ebp);  // 0007C268 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0007C269 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 0007C26D push esi
    c.esi = R32(c.esp + 0xCu);  // 0007C26E mov esi, [esp+0x0C]
    Push(c, c.edi);  // 0007C272 push edi
    c.edi = c.eax;  // 0007C273 mov edi, eax
loc_0007C275:
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x4u)));  // 0007C275 mov al, byte ptr [ecx+0x04]
    if ((c.eax & 0xFF) == 0) {  // 0007C27A jnz 0x0007C28E
        c.eax = R32(c.ecx);  // 0007C27C mov eax, [ecx]
        SetLow8(c.edx, uint32_t(R8(c.eax)));  // 0007C27E mov dl, byte ptr [eax]
        c.eax = c.eax + 1u;  // 0007C280 inc eax
        W32(c.ecx, c.eax);  // 0007C281 mov [ecx], eax
        W8(c.ecx + 0x4u, uint8_t((c.edx & 0xFF)));  // 0007C283 mov byte ptr [ecx+0x04], dl
        SetLow8(c.edx, uint32_t(R8(c.eax)));  // 0007C286 mov dl, byte ptr [eax]
        c.eax = c.eax + 1u;  // 0007C288 inc eax
        W8(c.ecx + 0x5u, uint8_t((c.edx & 0xFF)));  // 0007C289 mov byte ptr [ecx+0x05], dl
        W32(c.ecx, c.eax);  // 0007C28C mov [ecx], eax
    }
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x5u)));  // 0007C28E mov al, byte ptr [ecx+0x05]
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0007C291 mov byte ptr [esi], al
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x4u)));  // 0007C293 mov dl, byte ptr [ecx+0x04]
    c.esi = c.esi + c.ebp;  // 0007C296 add esi, ebp
    SetLow8(c.edx, (c.edx & 0xFF) - 1u);  // 0007C298 dec dl
    c.edi = c.edi - 1u;  // 0007C29A dec edi
    ua = c.edi;
    W8(c.ecx + 0x4u, uint8_t((c.edx & 0xFF)));  // 0007C29B mov byte ptr [ecx+0x04], dl
    if (ua != 0) goto loc_0007C275;  // 0007C29E jnz 0x0007C275
    c.edi = Pop(c);  // 0007C2A0 pop edi
    c.esi = Pop(c);  // 0007C2A1 pop esi
    c.ebp = Pop(c);  // 0007C2A2 pop ebp
loc_0007C2A3:
    return Ret(c, 0xC);  // 0007C2A3 ret 0x0C
}

// NAL_SignalCounter_DecodeBlock (0007C2B0)
// NAL_SignalCounter_DecodeBlock: per active channel its RLE run data ({length, bytes}, aligned to 4) read by a
// reader in the game's frame (`reader`, its run cleared) into the dst cursor's byte column (count bytes, stride
// apart), the stream moved past it, dst and stream B (a slot read once) on by one. The channel index in the frame
// (`counter`). The group
void NAL_SignalCounter_DecodeBlock(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 0007C2B0 sub esp, 0x0C
    Push(c, c.ebx);  // 0007C2B3 push ebx
    Push(c, c.ebp);  // 0007C2B4 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 0007C2B5 mov ebp, [esp+0x18]
    c.eax = R32(c.ebp + 0x4u);  // 0007C2B9 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007C2BC mov ecx, [eax+0x28]
    ua = c.ecx;
    c.ebx = R32(c.ebp + 0xCu);  // 0007C2C1 mov ebx, [ebp+0x0C]
    W32(c.esp + 0x8u, 0x0u);  // 0007C2C4 mov dword ptr [esp+0x08], 0x00
    if (int32_t(ua) <= 0) goto loc_0007C358;  // 0007C2CC jle 0x0007C358
    Push(c, c.esi);  // 0007C2D2 push esi
    c.esi = R32(c.esp + 0x24u);  // 0007C2D3 mov esi, [esp+0x24]
    Push(c, c.edi);  // 0007C2D7 push edi
    c.edi = R32(c.esp + 0x24u);  // 0007C2D8 mov edi, [esp+0x24]
    goto loc_0007C2E2;  // 0007C2DC jmp 0x0007C2E2
loc_0007C2DE:
    c.ebp = R32(c.esp + 0x20u);  // 0007C2DE mov ebp, [esp+0x20]
loc_0007C2E2:
    c.ecx = R32(c.eax + 0x24u);  // 0007C2E2 mov ecx, [eax+0x24]
    c.ecx = c.ecx + R32(c.esp + 0x10u);  // 0007C2E5 add ecx, [esp+0x10]
    c.eax = c.ecx;  // 0007C2E9 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007C2EB cdq
    c.edx = c.edx & 0x1Fu;  // 0007C2EC and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007C2EF add eax, edx
    c.edx = R32(c.ebp);  // 0007C2F1 mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 0007C2F4 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007C2F7 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007C2FA mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007C2FF shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007C301 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007C307 jz 0x0007C33F
        c.eax = R32(c.esi);  // 0007C309 mov eax, [esi]
        c.edx = R32(c.esp + 0x30u);  // 0007C30B mov edx, [esp+0x30]
        c.eax = c.eax + 0x3u;  // 0007C30F add eax, 0x03
        c.eax = c.eax & 0xFFFFFFFCu;  // 0007C312 and eax, 0xFFFFFFFC
        W32(c.esi, c.eax);  // 0007C315 mov [esi], eax
        c.ebp = R32(c.eax);  // 0007C317 mov ebp, [eax]
        c.ecx = R32(c.edi);  // 0007C319 mov ecx, [edi]
        c.eax = c.eax + 0x4u;  // 0007C31B add eax, 0x04
        W32(c.esi, c.eax);  // 0007C31E mov [esi], eax
        W32(c.esp + 0x14u, c.eax);  // 0007C320 mov [esp+0x14], eax
        c.eax = R32(c.esp + 0x2Cu);  // 0007C324 mov eax, [esp+0x2C]
        Push(c, c.eax);  // 0007C328 push eax
        Push(c, c.edx);  // 0007C329 push edx
        Push(c, c.ecx);  // 0007C32A push ecx
        c.ecx = c.esp + 0x20u;  // 0007C32B lea ecx, [esp+0x20]
        W8(c.esp + 0x24u, uint8_t(0x0u));  // 0007C32F mov byte ptr [esp+0x24], 0x00
        CallAt(c, 0x0007C260, 0x0007C339);  // 0007C334 call 0x0007C260
        W32(c.esi, R32(c.esi) + c.ebp);  // 0007C339 add [esi], ebp
        W32(c.edi, R32(c.edi) + 1u);  // 0007C33B inc [edi]
        W32(c.ebx, R32(c.ebx) + 1u);  // 0007C33D inc [ebx]
    }
    c.eax = R32(c.esp + 0x20u);  // 0007C33F mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x10u);  // 0007C343 mov ecx, [esp+0x10]
    c.eax = R32(c.eax + 0x4u);  // 0007C347 mov eax, [eax+0x04]
    c.edx = R32(c.eax + 0x28u);  // 0007C34A mov edx, [eax+0x28]
    c.ecx = c.ecx + 1u;  // 0007C34D inc ecx
    ua = c.ecx; ub = c.edx;
    W32(c.esp + 0x10u, c.ecx);  // 0007C350 mov [esp+0x10], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_0007C2DE;  // 0007C354 jl 0x0007C2DE
    c.edi = Pop(c);  // 0007C356 pop edi
    c.esi = Pop(c);  // 0007C357 pop esi
loc_0007C358:
    c.ebp = Pop(c);  // 0007C358 pop ebp
    c.ebx = Pop(c);  // 0007C359 pop ebx
    c.esp = c.esp + 0xCu;  // 0007C35A add esp, 0x0C
    return Ret(c, 0x14);  // 0007C35D ret 0x14
}

// NAL_RunData_SkipBlock (0007C360)
// NAL_RLE8Int1_SkipBlock / NAL_SignalCounter_SkipBlock: per active channel its run data ({length, bytes}, aligned to
// 4) skipped and the dst cursor on by one (and stream B, a slot read once, with it when given). The group
void NAL_RunData_SkipBlock(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 0007C360 push ebx
    Push(c, c.ebp);  // 0007C361 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0007C362 mov ebp, [esp+0x0C]
    c.eax = R32(c.ebp + 0x4u);  // 0007C366 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007C369 mov ecx, [eax+0x28]
    c.ebx = 0u;  // 0007C36C xor ebx, ebx
    ua = c.ecx;
    Push(c, c.edi);  // 0007C370 push edi
    c.edi = R32(c.ebp + 0xCu);  // 0007C371 mov edi, [ebp+0x0C]
    if (int32_t(ua) <= 0) goto loc_0007C3CF;  // 0007C374 jle 0x0007C3CF
    Push(c, c.esi);  // 0007C376 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 0007C377 mov esi, [esp+0x1C]
    goto loc_0007C380;  // 0007C37B jmp 0x0007C380
loc_0007C380:
    c.ecx = R32(c.eax + 0x24u);  // 0007C380 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.ebx;  // 0007C383 add ecx, ebx
    c.eax = c.ecx;  // 0007C385 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007C387 cdq
    c.edx = c.edx & 0x1Fu;  // 0007C388 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007C38B add eax, edx
    c.edx = R32(c.ebp);  // 0007C38D mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 0007C390 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007C393 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007C396 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007C39B shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007C39D sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007C3A3 jz 0x0007C3BF
        c.eax = R32(c.esi);  // 0007C3A5 mov eax, [esi]
        c.eax = c.eax + 0x3u;  // 0007C3A7 add eax, 0x03
        c.eax = c.eax & 0xFFFFFFFCu;  // 0007C3AA and eax, 0xFFFFFFFC
        W32(c.esi, c.eax);  // 0007C3AD mov [esi], eax
        c.ecx = R32(c.eax);  // 0007C3AF mov ecx, [eax]
        c.eax = c.eax + c.ecx * 1 + 0x4u;  // 0007C3B1 lea eax, [eax+ecx*1+0x04]
        W32(c.esi, c.eax);  // 0007C3B5 mov [esi], eax
        c.eax = R32(c.esp + 0x18u);  // 0007C3B7 mov eax, [esp+0x18]
        W32(c.eax, R32(c.eax) + 1u);  // 0007C3BB inc [eax]
        W32(c.edi, R32(c.edi) + 1u);  // 0007C3BD inc [edi]
    }
    c.ebp = R32(c.esp + 0x14u);  // 0007C3BF mov ebp, [esp+0x14]
    c.eax = R32(c.ebp + 0x4u);  // 0007C3C3 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007C3C6 mov ecx, [eax+0x28]
    c.ebx = c.ebx + 1u;  // 0007C3C9 inc ebx
    if (int32_t(c.ebx) < int32_t(c.ecx)) goto loc_0007C380;  // 0007C3CC jl 0x0007C380
    c.esi = Pop(c);  // 0007C3CE pop esi
loc_0007C3CF:
    c.edi = Pop(c);  // 0007C3CF pop edi
    c.ebp = Pop(c);  // 0007C3D0 pop ebp
    c.ebx = Pop(c);  // 0007C3D1 pop ebx
    return Ret(c, 0x10);  // 0007C3D2 ret 0x10
}

// NAL_SignalCounter_SkipStatic (0007C570)
// NAL_SignalCounter_SkipStatic: the context {anim, group, -, &count}: for each channel of the group (+0x28, from
// bit +0x24) whose bit is set in the anim's +0x54 bit table, the count up one. The group
void NAL_SignalCounter_SkipStatic(X86Context& c) {
    Push(c, c.ebx);  // 0007C570 push ebx
    Push(c, c.esi);  // 0007C571 push esi
    Push(c, c.edi);  // 0007C572 push edi
    c.edi = R32(c.esp + 0x10u);  // 0007C573 mov edi, [esp+0x10]
    c.eax = R32(c.edi + 0x4u);  // 0007C577 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007C57A mov ecx, [eax+0x28]
    c.ebx = R32(c.edi + 0xCu);  // 0007C57D mov ebx, [edi+0x0C]
    c.esi = 0u;  // 0007C580 xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_0007C5B9;  // 0007C584 jle 0x0007C5B9
    Push(c, c.ebp);  // 0007C586 push ebp
loc_0007C587:
    c.ecx = R32(c.eax + 0x24u);  // 0007C587 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.esi;  // 0007C58A add ecx, esi
    c.eax = c.ecx;  // 0007C58C mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007C58E cdq
    c.edx = c.edx & 0x1Fu;  // 0007C58F and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007C592 add eax, edx
    c.edx = R32(c.edi);  // 0007C594 mov edx, [edi]
    c.edx = R32(c.edx + 0x54u);  // 0007C596 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007C599 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007C59C mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007C5A1 shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007C5A3 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007C5A9 jz 0x0007C5AD
        W32(c.ebx, R32(c.ebx) + 1u);  // 0007C5AB inc [ebx]
    }
    c.eax = R32(c.edi + 0x4u);  // 0007C5AD mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007C5B0 mov ecx, [eax+0x28]
    c.esi = c.esi + 1u;  // 0007C5B3 inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_0007C587;  // 0007C5B6 jl 0x0007C587
    c.ebp = Pop(c);  // 0007C5B8 pop ebp
loc_0007C5B9:
    c.edi = Pop(c);  // 0007C5B9 pop edi
    c.esi = Pop(c);  // 0007C5BA pop esi
    c.ebx = Pop(c);  // 0007C5BB pop ebx
    return Ret(c);  // 0007C5BC ret
}

// NAL_RLE8Int1_BeginBlock (0007C5F0)
// NAL_RLE8Int1_BeginBlock: the readers' cursor aligned to 4; per active channel the stream's run data ({length,
// bytes}, aligned to 4) given to the reader at the cursor (when not null; its run cleared), the stream moved past
// it and the cursor on by 8. The group
void NAL_RLE8Int1_BeginBlock(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 0007C5F0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0007C5F1 mov ebx, [esp+0x08]
    Push(c, c.ebp);  // 0007C5F5 push ebp
    Push(c, c.edi);  // 0007C5F6 push edi
    c.edi = R32(c.esp + 0x14u);  // 0007C5F7 mov edi, [esp+0x14]
    c.eax = R32(c.edi);  // 0007C5FB mov eax, [edi]
    c.eax = c.eax + 0x3u;  // 0007C5FD add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007C600 and eax, 0xFFFFFFFC
    W32(c.edi, c.eax);  // 0007C603 mov [edi], eax
    c.eax = R32(c.ebx + 0x4u);  // 0007C605 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007C608 mov ecx, [eax+0x28]
    c.ebp = 0u;  // 0007C60B xor ebp, ebp
    if (int32_t(c.ecx) <= 0) goto loc_0007C66C;  // 0007C60F jle 0x0007C66C
    Push(c, c.esi);  // 0007C611 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 0007C612 mov esi, [esp+0x1C]
loc_0007C616:
    c.ecx = R32(c.eax + 0x24u);  // 0007C616 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.ebp;  // 0007C619 add ecx, ebp
    c.eax = c.ecx;  // 0007C61B mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007C61D cdq
    c.edx = c.edx & 0x1Fu;  // 0007C61E and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007C621 add eax, edx
    c.edx = R32(c.ebx);  // 0007C623 mov edx, [ebx]
    c.edx = R32(c.edx + 0x54u);  // 0007C625 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007C628 and ecx, 0x1F
    c.ebx = 0x1u;  // 0007C62B mov ebx, 0x01
    c.ebx = c.ebx << (c.ecx & 31);  // 0007C630 shl ebx, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007C632 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebx) != 0) {  // 0007C638 jz 0x0007C65C
        c.eax = R32(c.esi);  // 0007C63A mov eax, [esi]
        c.eax = c.eax + 0x3u;  // 0007C63C add eax, 0x03
        c.eax = c.eax & 0xFFFFFFFCu;  // 0007C63F and eax, 0xFFFFFFFC
        W32(c.esi, c.eax);  // 0007C642 mov [esi], eax
        c.ecx = R32(c.edi);  // 0007C644 mov ecx, [edi]
        c.edx = R32(c.eax);  // 0007C646 mov edx, [eax]
        c.eax = c.eax + 0x4u;  // 0007C648 add eax, 0x04
        ua = c.ecx;
        W32(c.esi, c.eax);  // 0007C64D mov [esi], eax
        if (ua != 0) {  // 0007C64F jz 0x0007C657
            W32(c.ecx, c.eax);  // 0007C651 mov [ecx], eax
            W8(c.ecx + 0x4u, uint8_t(0x0u));  // 0007C653 mov byte ptr [ecx+0x04], 0x00
        }
        W32(c.esi, R32(c.esi) + c.edx);  // 0007C657 add [esi], edx
        W32(c.edi, R32(c.edi) + 0x8u);  // 0007C659 add dword ptr [edi], 0x08
    }
    c.ebx = R32(c.esp + 0x14u);  // 0007C65C mov ebx, [esp+0x14]
    c.eax = R32(c.ebx + 0x4u);  // 0007C660 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007C663 mov ecx, [eax+0x28]
    c.ebp = c.ebp + 1u;  // 0007C666 inc ebp
    if (int32_t(c.ebp) < int32_t(c.ecx)) goto loc_0007C616;  // 0007C669 jl 0x0007C616
    c.esi = Pop(c);  // 0007C66B pop esi
loc_0007C66C:
    c.edi = Pop(c);  // 0007C66C pop edi
    c.ebp = Pop(c);  // 0007C66D pop ebp
    c.ebx = Pop(c);  // 0007C66E pop ebx
    return Ret(c, 0x10);  // 0007C66F ret 0x10
}

// NAL_RLE8Int1_DecodeFrames (0007C680)
// NAL_RLE8Int1_DecodeFrames: the readers' cursor aligned to 4; per active channel `count` bytes from its reader to
// the dst cursor, `stride` apart, the readers' cursor on by 8 and dst by one. The group
void NAL_RLE8Int1_DecodeFrames(X86Context& c) {
    Push(c, c.ebp);  // 0007C680 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 0007C681 mov ebp, [esp+0x08]
    Push(c, c.esi);  // 0007C685 push esi
    c.esi = R32(c.esp + 0x14u);  // 0007C686 mov esi, [esp+0x14]
    c.eax = R32(c.esi);  // 0007C68A mov eax, [esi]
    c.eax = c.eax + 0x3u;  // 0007C68C add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007C68F and eax, 0xFFFFFFFC
    W32(c.esi, c.eax);  // 0007C692 mov [esi], eax
    c.eax = R32(c.ebp + 0x4u);  // 0007C694 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007C697 mov ecx, [eax+0x28]
    Push(c, c.edi);  // 0007C69A push edi
    c.edi = 0u;  // 0007C69B xor edi, edi
    if (int32_t(c.ecx) <= 0) goto loc_0007C6F4;  // 0007C69F jle 0x0007C6F4
    Push(c, c.ebx);  // 0007C6A1 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 0007C6A2 mov ebx, [esp+0x18]
loc_0007C6A6:
    c.ecx = R32(c.eax + 0x24u);  // 0007C6A6 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edi;  // 0007C6A9 add ecx, edi
    c.eax = c.ecx;  // 0007C6AB mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007C6AD cdq
    c.edx = c.edx & 0x1Fu;  // 0007C6AE and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007C6B1 add eax, edx
    c.edx = R32(c.ebp);  // 0007C6B3 mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 0007C6B6 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007C6B9 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007C6BC mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007C6C1 shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007C6C3 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007C6C9 jz 0x0007C6E4
        c.eax = R32(c.esp + 0x28u);  // 0007C6CB mov eax, [esp+0x28]
        c.ecx = R32(c.esp + 0x2Cu);  // 0007C6CF mov ecx, [esp+0x2C]
        c.edx = R32(c.ebx);  // 0007C6D3 mov edx, [ebx]
        Push(c, c.eax);  // 0007C6D5 push eax
        Push(c, c.ecx);  // 0007C6D6 push ecx
        c.ecx = R32(c.esi);  // 0007C6D7 mov ecx, [esi]
        Push(c, c.edx);  // 0007C6D9 push edx
        CallAt(c, 0x0007C260, 0x0007C6DF);  // 0007C6DA call 0x0007C260
        W32(c.esi, R32(c.esi) + 0x8u);  // 0007C6DF add dword ptr [esi], 0x08
        W32(c.ebx, R32(c.ebx) + 1u);  // 0007C6E2 inc [ebx]
    }
    c.ebp = R32(c.esp + 0x14u);  // 0007C6E4 mov ebp, [esp+0x14]
    c.eax = R32(c.ebp + 0x4u);  // 0007C6E8 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007C6EB mov ecx, [eax+0x28]
    c.edi = c.edi + 1u;  // 0007C6EE inc edi
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_0007C6A6;  // 0007C6F1 jl 0x0007C6A6
    c.ebx = Pop(c);  // 0007C6F3 pop ebx
loc_0007C6F4:
    c.edi = Pop(c);  // 0007C6F4 pop edi
    c.esi = Pop(c);  // 0007C6F5 pop esi
    c.ebp = Pop(c);  // 0007C6F6 pop ebp
    return Ret(c, 0x1C);  // 0007C6F7 ret 0x1C
}

// NAL_RunData_SkipBlock_0007C7A0 (0007C7A0)
// NAL_RLE8Int1_SkipBlock / NAL_SignalCounter_SkipBlock: per active channel its run data ({length, bytes}, aligned to
// 4) skipped and the dst cursor on by one (and stream B, a slot read once, with it when given). The group
void NAL_RunData_SkipBlock_0007C7A0(X86Context& c) {
    Push(c, c.ebp);  // 0007C7A0 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 0007C7A1 mov ebp, [esp+0x08]
    c.eax = R32(c.ebp + 0x4u);  // 0007C7A5 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007C7A8 mov ecx, [eax+0x28]
    Push(c, c.edi);  // 0007C7AB push edi
    c.edi = 0u;  // 0007C7AC xor edi, edi
    if (int32_t(c.ecx) <= 0) goto loc_0007C80A;  // 0007C7B0 jle 0x0007C80A
    Push(c, c.ebx);  // 0007C7B2 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 0007C7B3 mov ebx, [esp+0x14]
    Push(c, c.esi);  // 0007C7B7 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 0007C7B8 mov esi, [esp+0x1C]
    // 0007C7BC lea esp, [esp] (filler)
loc_0007C7C0:
    c.ecx = R32(c.eax + 0x24u);  // 0007C7C0 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edi;  // 0007C7C3 add ecx, edi
    c.eax = c.ecx;  // 0007C7C5 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007C7C7 cdq
    c.edx = c.edx & 0x1Fu;  // 0007C7C8 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007C7CB add eax, edx
    c.edx = R32(c.ebp);  // 0007C7CD mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 0007C7D0 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007C7D3 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007C7D6 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007C7DB shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007C7DD sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007C7E3 jz 0x0007C7F9
        c.eax = R32(c.esi);  // 0007C7E5 mov eax, [esi]
        c.eax = c.eax + 0x3u;  // 0007C7E7 add eax, 0x03
        c.eax = c.eax & 0xFFFFFFFCu;  // 0007C7EA and eax, 0xFFFFFFFC
        W32(c.esi, c.eax);  // 0007C7ED mov [esi], eax
        c.ecx = R32(c.eax);  // 0007C7EF mov ecx, [eax]
        c.eax = c.eax + c.ecx * 1 + 0x4u;  // 0007C7F1 lea eax, [eax+ecx*1+0x04]
        W32(c.esi, c.eax);  // 0007C7F5 mov [esi], eax
        W32(c.ebx, R32(c.ebx) + 1u);  // 0007C7F7 inc [ebx]
    }
    c.ebp = R32(c.esp + 0x14u);  // 0007C7F9 mov ebp, [esp+0x14]
    c.eax = R32(c.ebp + 0x4u);  // 0007C7FD mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007C800 mov ecx, [eax+0x28]
    c.edi = c.edi + 1u;  // 0007C803 inc edi
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_0007C7C0;  // 0007C806 jl 0x0007C7C0
    c.esi = Pop(c);  // 0007C808 pop esi
    c.ebx = Pop(c);  // 0007C809 pop ebx
loc_0007C80A:
    c.edi = Pop(c);  // 0007C80A pop edi
    c.ebp = Pop(c);  // 0007C80B pop ebp
    return Ret(c, 0x10);  // 0007C80C ret 0x10
}

// NAL_CopyChannelState (0007C8E0)
// a channel state copy: the destination cursor (dst_slot) and then the source cursor (src_slot) aligned up to
// `align`, the group's (+0x28) channels times `size` bytes copied (dwords, then the rest), both cursors moved past
// them. The byte count
void NAL_CopyChannelState(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0007C8E0 mov eax, [esp+0x04]
    c.eax = R32(c.eax + 0x28u);  // 0007C8E4 mov eax, [eax+0x28]
    c.edx = R32(c.esp + 0xCu);  // 0007C8E7 mov edx, [esp+0x0C]
    Push(c, c.ebx);  // 0007C8EB push ebx
    c.ebx = R32(c.esp + 0xCu);  // 0007C8EC mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 0007C8F0 push ebp
    Push(c, c.esi);  // 0007C8F1 push esi
    c.esi = R32(c.edx);  // 0007C8F2 mov esi, [edx]
    Push(c, c.edi);  // 0007C8F4 push edi
    c.edi = R32(c.ebx);  // 0007C8F5 mov edi, [ebx]
    c.ecx = c.eax;  // 0007C8F7 mov ecx, eax
    c.ebp = c.ecx;  // 0007C8F9 mov ebp, ecx
    c.ecx = c.ecx >> 2u;  // 0007C8FB shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 0007C8FE rep movsd
    c.ecx = c.ebp;  // 0007C900 mov ecx, ebp
    c.ecx = c.ecx & 0x3u;  // 0007C902 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 0007C905 rep movsb
    W32(c.ebx, R32(c.ebx) + c.eax);  // 0007C907 add [ebx], eax
    c.ecx = R32(c.edx);  // 0007C909 mov ecx, [edx]
    c.edi = Pop(c);  // 0007C90B pop edi
    c.esi = Pop(c);  // 0007C90C pop esi
    c.ecx = c.ecx + c.eax;  // 0007C90D add ecx, eax
    c.ebp = Pop(c);  // 0007C90F pop ebp
    W32(c.edx, c.ecx);  // 0007C910 mov [edx], ecx
    c.ebx = Pop(c);  // 0007C912 pop ebx
    return Ret(c);  // 0007C913 ret
}

// NAL_EntropyFloat1_DecodeFrames (0007CA40)
// NAL_EntropyFloat1_DecodeFrames / NAL_EntropyQuat_DecodeFrames: the readers' and dst cursors aligned to 4 (16), the static streams aligned (B + 4,
// its first float the scale); per active channel `count` floats decoded by the reader at the readers' cursor
// (`decoder`, NAL_EntropyReader_DecodeFloats or NAL_QuatReader_DecodeFloatFrames, scaled by stream A's value times
// B's scale) to dst, `stride` apart, the readers' and dst cursors on; stream A 4 per channel. The channel index in the readers' argument slot. The group
void NAL_EntropyFloat1_DecodeFrames(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0007CA40 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 0007CA41 mov ebx, [esp+0x10]
    c.ecx = R32(c.ebx);  // 0007CA45 mov ecx, [ebx]
    c.ecx = c.ecx + 0x3u;  // 0007CA47 add ecx, 0x03
    Push(c, c.ebp);  // 0007CA4A push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0007CA4B mov ebp, [esp+0x0C]
    c.eax = R32(c.ebp + 0xCu);  // 0007CA4F mov eax, [ebp+0x0C]
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007CA52 and ecx, 0xFFFFFFFC
    Push(c, c.esi);  // 0007CA55 push esi
    c.esi = R32(c.ebp + 0x8u);  // 0007CA56 mov esi, [ebp+0x08]
    W32(c.ebx, c.ecx);  // 0007CA59 mov [ebx], ecx
    c.ecx = R32(c.esp + 0x14u);  // 0007CA5B mov ecx, [esp+0x14]
    c.edx = R32(c.ecx);  // 0007CA5F mov edx, [ecx]
    c.edx = c.edx + 0x3u;  // 0007CA61 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0007CA64 and edx, 0xFFFFFFFC
    W32(c.ecx, c.edx);  // 0007CA67 mov [ecx], edx
    Push(c, c.edi);  // 0007CA69 push edi
    c.edi = R32(c.eax);  // 0007CA6A mov edi, [eax]
    c.edi = c.edi + 0x3u;  // 0007CA6C add edi, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 0007CA6F and edi, 0xFFFFFFFC
    c.ecx = c.edi + 0x4u;  // 0007CA72 lea ecx, [edi+0x04]
    W32(c.eax, c.ecx);  // 0007CA75 mov [eax], ecx
    c.edx = R32(c.esi);  // 0007CA77 mov edx, [esi]
    c.edx = c.edx + 0x3u;  // 0007CA79 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0007CA7C and edx, 0xFFFFFFFC
    W32(c.esi, c.edx);  // 0007CA7F mov [esi], edx
    c.eax = R32(c.ebp + 0x4u);  // 0007CA81 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007CA84 mov ecx, [eax+0x28]
    c.edx = 0u;  // 0007CA87 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x1Cu, c.edx);  // 0007CA8B mov [esp+0x1C], edx
    if (int32_t(ua) <= 0) goto loc_0007CB04;  // 0007CA8F jle 0x0007CB04
loc_0007CA91:
    c.ecx = R32(c.eax + 0x24u);  // 0007CA91 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 0007CA94 add ecx, edx
    c.eax = c.ecx;  // 0007CA96 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007CA98 cdq
    c.edx = c.edx & 0x1Fu;  // 0007CA99 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007CA9C add eax, edx
    c.edx = R32(c.ebp);  // 0007CA9E mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 0007CAA1 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007CAA4 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007CAA7 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007CAAC shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007CAAE sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007CAB4 jz 0x0007CAE6
        c.eax = R32(c.esi);  // 0007CAB6 mov eax, [esi]
        LoadSS(c, 0, R32(c.eax));  // 0007CAB8 movss xmm0, dword ptr [eax]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 0007CABC mulss xmm0, [edi]
        c.edx = R32(c.esp + 0x2Cu);  // 0007CAC0 mov edx, [esp+0x2C]
        c.ebp = R32(c.esp + 0x18u);  // 0007CAC4 mov ebp, [esp+0x18]
        c.eax = R32(c.ebp);  // 0007CAC8 mov eax, [ebp]
        Push(c, c.ecx);  // 0007CACB push ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 0007CACC mov ecx, [esp+0x2C]
        W32(c.esp, c.xmm[0].u[0]);  // 0007CAD0 movss [esp], xmm0
        Push(c, c.ecx);  // 0007CAD5 push ecx
        c.ecx = R32(c.ebx);  // 0007CAD6 mov ecx, [ebx]
        Push(c, c.edx);  // 0007CAD8 push edx
        Push(c, c.eax);  // 0007CAD9 push eax
        CallAt(c, 0x0007CB10, 0x0007CADF);  // 0007CADA call 0x0007CB10
        W32(c.ebx, R32(c.ebx) + 0x10u);  // 0007CADF add dword ptr [ebx], 0x10
        W32(c.ebp, R32(c.ebp) + 0x4u);  // 0007CAE2 add dword ptr [ebp], 0x04
    }
    c.eax = R32(c.esi);  // 0007CAE6 mov eax, [esi]
    c.ebp = R32(c.esp + 0x14u);  // 0007CAE8 mov ebp, [esp+0x14]
    c.edx = R32(c.esp + 0x1Cu);  // 0007CAEC mov edx, [esp+0x1C]
    c.eax = c.eax + 0x4u;  // 0007CAF0 add eax, 0x04
    W32(c.esi, c.eax);  // 0007CAF3 mov [esi], eax
    c.eax = R32(c.ebp + 0x4u);  // 0007CAF5 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007CAF8 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 0007CAFB inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x1Cu, c.edx);  // 0007CAFE mov [esp+0x1C], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0007CA91;  // 0007CB02 jl 0x0007CA91
loc_0007CB04:
    c.edi = Pop(c);  // 0007CB04 pop edi
    c.esi = Pop(c);  // 0007CB05 pop esi
    c.ebp = Pop(c);  // 0007CB06 pop ebp
    c.ebx = Pop(c);  // 0007CB07 pop ebx
    return Ret(c, 0x1C);  // 0007CB08 ret 0x1C
}

// NAL_EntropyFloat1_DecodeBlock (0007CF20)
// NAL_EntropyFloat1_DecodeBlock: the data cursor aligned to 4, the static streams aligned (B + 4, its first float
// the scale, kept in the frame at -0x14); per active channel the prefixed stream read by an entropy reader in the
// game's frame (at -0x10: {data, 0, 0xff, run 0}, its previous values left as they are) through
// NAL_EntropyReader_DecodeFloats (frames floats to the data cursor, stride apart, scaled by stream A's value times
// B's scale), the stream moved past it and the data cursor on by 4; stream A 4 per channel. The channel index in
// &data's argument slot. `frame` is the game's esp at entry. The group
void NAL_EntropyFloat1_DecodeBlock(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x14u;  // 0007CF20 sub esp, 0x14
    Push(c, c.ebx);  // 0007CF23 push ebx
    c.ebx = R32(c.esp + 0x1Cu);  // 0007CF24 mov ebx, [esp+0x1C]
    c.ecx = R32(c.ebx + 0xCu);  // 0007CF28 mov ecx, [ebx+0x0C]
    Push(c, c.ebp);  // 0007CF2B push ebp
    c.ebp = R32(c.ebx + 0x8u);  // 0007CF2C mov ebp, [ebx+0x08]
    Push(c, c.edi);  // 0007CF2F push edi
    c.edi = R32(c.esp + 0x28u);  // 0007CF30 mov edi, [esp+0x28]
    c.eax = R32(c.edi);  // 0007CF34 mov eax, [edi]
    c.eax = c.eax + 0x3u;  // 0007CF36 add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007CF39 and eax, 0xFFFFFFFC
    W32(c.edi, c.eax);  // 0007CF3C mov [edi], eax
    c.eax = R32(c.ecx);  // 0007CF3E mov eax, [ecx]
    c.eax = c.eax + 0x3u;  // 0007CF40 add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007CF43 and eax, 0xFFFFFFFC
    W32(c.esp + 0xCu, c.eax);  // 0007CF46 mov [esp+0x0C], eax
    c.eax = c.eax + 0x4u;  // 0007CF4A add eax, 0x04
    W32(c.ecx, c.eax);  // 0007CF4D mov [ecx], eax
    c.ecx = R32(c.ebp);  // 0007CF4F mov ecx, [ebp]
    c.ecx = c.ecx + 0x3u;  // 0007CF52 add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007CF55 and ecx, 0xFFFFFFFC
    W32(c.ebp, c.ecx);  // 0007CF58 mov [ebp], ecx
    c.eax = R32(c.ebx + 0x4u);  // 0007CF5B mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007CF5E mov ecx, [eax+0x28]
    c.edx = 0u;  // 0007CF61 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x28u, c.edx);  // 0007CF65 mov [esp+0x28], edx
    if (int32_t(ua) <= 0) goto loc_0007D00F;  // 0007CF69 jle 0x0007D00F
    Push(c, c.esi);  // 0007CF6F push esi
    c.esi = R32(c.esp + 0x30u);  // 0007CF70 mov esi, [esp+0x30]
loc_0007CF74:
    c.ecx = R32(c.eax + 0x24u);  // 0007CF74 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 0007CF77 add ecx, edx
    c.eax = c.ecx;  // 0007CF79 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007CF7B cdq
    c.edx = c.edx & 0x1Fu;  // 0007CF7C and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007CF7F add eax, edx
    c.edx = R32(c.ebx);  // 0007CF81 mov edx, [ebx]
    c.edx = R32(c.edx + 0x54u);  // 0007CF83 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007CF86 and ecx, 0x1F
    c.ebx = 0x1u;  // 0007CF89 mov ebx, 0x01
    c.ebx = c.ebx << (c.ecx & 31);  // 0007CF8E shl ebx, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007CF90 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebx) != 0) {  // 0007CF96 jz 0x0007CFEA
        c.eax = R32(c.esi);  // 0007CF98 mov eax, [esi]
        SetLow8(c.ebx, uint32_t(R8(c.eax)));  // 0007CF9A mov bl, byte ptr [eax]
        c.ecx = R32(c.ebp);  // 0007CF9C mov ecx, [ebp]
        c.edx = R32(c.edi);  // 0007CF9F mov edx, [edi]
        c.eax = c.eax + 1u;  // 0007CFA1 inc eax
        W32(c.esi, c.eax);  // 0007CFA2 mov [esi], eax
        LoadSS(c, 0, R32(c.ecx));  // 0007CFA4 movss xmm0, dword ptr [ecx]
        W32(c.esp + 0x14u, c.eax);  // 0007CFA8 mov [esp+0x14], eax
        c.eax = 0u;  // 0007CFAC xor eax, eax
        Push(c, c.ecx);  // 0007CFAE push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0007CFAF mov ecx, [esp+0x38]
        W8(c.esp + 0x1Cu, uint8_t((c.eax & 0xFF)));  // 0007CFB3 mov byte ptr [esp+0x1C], al
        W16(c.esp + 0x1Eu, uint16_t((c.eax & 0xFFFF)));  // 0007CFB7 mov word ptr [esp+0x1E], ax
        c.eax = R32(c.esp + 0x14u);  // 0007CFBC mov eax, [esp+0x14]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax));  // 0007CFC0 mulss xmm0, [eax]
        c.eax = R32(c.esp + 0x3Cu);  // 0007CFC4 mov eax, [esp+0x3C]
        W32(c.esp, c.xmm[0].u[0]);  // 0007CFC8 movss [esp], xmm0
        Push(c, c.ecx);  // 0007CFCD push ecx
        Push(c, c.eax);  // 0007CFCE push eax
        Push(c, c.edx);  // 0007CFCF push edx
        c.ecx = c.esp + 0x24u;  // 0007CFD0 lea ecx, [esp+0x24]
        W8(c.esp + 0x29u, uint8_t(0xFFu));  // 0007CFD4 mov byte ptr [esp+0x29], 0xFF
        CallAt(c, 0x0007CB10, 0x0007CFDE);  // 0007CFD9 call 0x0007CB10
        c.edx = R32(c.esi);  // 0007CFDE mov edx, [esi]
        c.ecx = (c.ebx & 0xFF);  // 0007CFE0 movzx ecx, bl
        c.edx = c.edx + c.ecx;  // 0007CFE3 add edx, ecx
        W32(c.esi, c.edx);  // 0007CFE5 mov [esi], edx
        W32(c.edi, R32(c.edi) + 0x4u);  // 0007CFE7 add dword ptr [edi], 0x04
    }
    c.eax = R32(c.ebp);  // 0007CFEA mov eax, [ebp]
    c.ebx = R32(c.esp + 0x28u);  // 0007CFED mov ebx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 0007CFF1 mov edx, [esp+0x2C]
    c.eax = c.eax + 0x4u;  // 0007CFF5 add eax, 0x04
    W32(c.ebp, c.eax);  // 0007CFF8 mov [ebp], eax
    c.eax = R32(c.ebx + 0x4u);  // 0007CFFB mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007CFFE mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 0007D001 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x2Cu, c.edx);  // 0007D004 mov [esp+0x2C], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0007CF74;  // 0007D008 jl 0x0007CF74
    c.esi = Pop(c);  // 0007D00E pop esi
loc_0007D00F:
    c.edi = Pop(c);  // 0007D00F pop edi
    c.ebp = Pop(c);  // 0007D010 pop ebp
    c.ebx = Pop(c);  // 0007D011 pop ebx
    c.esp = c.esp + 0x14u;  // 0007D012 add esp, 0x14
    return Ret(c, 0x14);  // 0007D015 ret 0x14
}

// NAL_EntropyFloat1_Evaluate (0007D0B0)
// NAL_EntropyFloat1_Evaluate: the cursor aligned to 4, the static streams aligned (B + 4; stream A's slot left in
// the context's argument slot); for each channel with an offset (>= 0) the cached float (active: at the cursor, which
// moves on) or the default at that offset copied to the pose at it; an active channel without one only moves the
// cursor; stream A 4 per channel. The group
void NAL_EntropyFloat1_Evaluate(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0007D0B0 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 0007D0B1 mov ebp, [esp+0x10]
    c.edx = R32(c.ebp);  // 0007D0B5 mov edx, [ebp]
    c.edx = c.edx + 0x3u;  // 0007D0B8 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0007D0BB and edx, 0xFFFFFFFC
    Push(c, c.esi);  // 0007D0BE push esi
    c.esi = R32(c.esp + 0xCu);  // 0007D0BF mov esi, [esp+0x0C]
    c.eax = R32(c.esi + 0x8u);  // 0007D0C3 mov eax, [esi+0x08]
    c.ecx = R32(c.esi + 0xCu);  // 0007D0C6 mov ecx, [esi+0x0C]
    W32(c.ebp, c.edx);  // 0007D0C9 mov [ebp], edx
    c.edx = R32(c.ecx);  // 0007D0CC mov edx, [ecx]
    c.edx = c.edx + 0x3u;  // 0007D0CE add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0007D0D1 and edx, 0xFFFFFFFC
    c.edx = c.edx + 0x4u;  // 0007D0D4 add edx, 0x04
    W32(c.ecx, c.edx);  // 0007D0D7 mov [ecx], edx
    c.ecx = R32(c.eax);  // 0007D0D9 mov ecx, [eax]
    c.ecx = c.ecx + 0x3u;  // 0007D0DB add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007D0DE and ecx, 0xFFFFFFFC
    W32(c.eax, c.ecx);  // 0007D0E1 mov [eax], ecx
    W32(c.esp + 0xCu, c.eax);  // 0007D0E3 mov [esp+0x0C], eax
    c.eax = R32(c.esi + 0x4u);  // 0007D0E7 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007D0EA mov ecx, [eax+0x28]
    Push(c, c.edi);  // 0007D0ED push edi
    c.edi = 0u;  // 0007D0EE xor edi, edi
    if (int32_t(c.ecx) <= 0) goto loc_0007D18E;  // 0007D0F2 jle 0x0007D18E
    Push(c, c.ebx);  // 0007D0F8 push ebx
loc_0007D0F9:
    c.eax = R32(c.eax + 0x24u);  // 0007D0F9 mov eax, [eax+0x24]
    c.edx = R32(c.esp + 0x24u);  // 0007D0FC mov edx, [esp+0x24]
    c.ecx = c.eax + c.edi * 1;  // 0007D100 lea ecx, [eax+edi*1]
    if (int32_t(R32(c.edx + c.ecx * 4)) >= int32_t(0x0u)) {  // 0007D107 jl 0x0007D154
        c.ecx = R32(c.esi + 0x4u);  // 0007D109 mov ecx, [esi+0x04]
        c.eax = R32(c.ecx + 0x24u);  // 0007D10C mov eax, [ecx+0x24]
        c.ecx = c.eax + c.edi * 1;  // 0007D10F lea ecx, [eax+edi*1]
        c.ebx = R32(c.edx + c.ecx * 4);  // 0007D112 mov ebx, [edx+ecx*4]
        c.eax = c.ecx;  // 0007D115 mov eax, ecx
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007D117 cdq
        c.edx = c.edx & 0x1Fu;  // 0007D118 and edx, 0x1F
        c.eax = c.eax + c.edx;  // 0007D11B add eax, edx
        c.edx = R32(c.esi);  // 0007D11D mov edx, [esi]
        c.edx = R32(c.edx + 0x54u);  // 0007D11F mov edx, [edx+0x54]
        c.ecx = c.ecx & 0x1Fu;  // 0007D122 and ecx, 0x1F
        c.ebp = 0x1u;  // 0007D125 mov ebp, 0x01
        c.ebp = c.ebp << (c.ecx & 31);  // 0007D12A shl ebp, cl
        c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007D12C sar eax, 0x05
        c.ecx = R32(c.edx + c.eax * 4);  // 0007D12F mov ecx, [edx+eax*4]
        c.edx = R32(c.esp + 0x18u);  // 0007D132 mov edx, [esp+0x18]
        ua = c.ebp; ub = c.ecx;
        c.ebp = R32(c.esp + 0x1Cu);  // 0007D138 mov ebp, [esp+0x1C]
        if ((ua & ub) != 0) {  // 0007D13C jz 0x0007D148
            c.eax = R32(c.ebp);  // 0007D13E mov eax, [ebp]
            c.ecx = R32(c.eax);  // 0007D141 mov ecx, [eax]
            W32(c.ebx + c.edx * 1, c.ecx);  // 0007D143 mov [ebx+edx*1], ecx
            goto loc_0007D173;  // 0007D146 jmp 0x0007D173
        }
        c.eax = R32(c.esp + 0x20u);  // 0007D148 mov eax, [esp+0x20]
        c.ecx = R32(c.ebx + c.eax * 1);  // 0007D14C mov ecx, [ebx+eax*1]
        W32(c.ebx + c.edx * 1, c.ecx);  // 0007D14F mov [ebx+edx*1], ecx
        goto loc_0007D177;  // 0007D152 jmp 0x0007D177
    }
    c.eax = c.ecx;  // 0007D154 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007D156 cdq
    c.edx = c.edx & 0x1Fu;  // 0007D157 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007D15A add eax, edx
    c.edx = R32(c.esi);  // 0007D15C mov edx, [esi]
    c.edx = R32(c.edx + 0x54u);  // 0007D15E mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007D161 and ecx, 0x1F
    c.ebx = 0x1u;  // 0007D164 mov ebx, 0x01
    c.ebx = c.ebx << (c.ecx & 31);  // 0007D169 shl ebx, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007D16B sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebx) == 0) goto loc_0007D177;  // 0007D171 jz 0x0007D177
loc_0007D173:
    W32(c.ebp, R32(c.ebp) + 0x4u);  // 0007D173 add dword ptr [ebp], 0x04
loc_0007D177:
    c.eax = R32(c.esp + 0x14u);  // 0007D177 mov eax, [esp+0x14]
    W32(c.eax, R32(c.eax) + 0x4u);  // 0007D17B add dword ptr [eax], 0x04
    c.eax = R32(c.esi + 0x4u);  // 0007D17E mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007D181 mov ecx, [eax+0x28]
    c.edi = c.edi + 1u;  // 0007D184 inc edi
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_0007D0F9;  // 0007D187 jl 0x0007D0F9
    c.ebx = Pop(c);  // 0007D18D pop ebx
loc_0007D18E:
    c.edi = Pop(c);  // 0007D18E pop edi
    c.esi = Pop(c);  // 0007D18F pop esi
    c.ebp = Pop(c);  // 0007D190 pop ebp
    return Ret(c, 0x14);  // 0007D191 ret 0x14
}

// NAL_CopyChannelState_0007D1A0 (0007D1A0)
// a channel state copy: the destination cursor (dst_slot) and then the source cursor (src_slot) aligned up to
// `align`, the group's (+0x28) channels times `size` bytes copied (dwords, then the rest), both cursors moved past
// them. The byte count
void NAL_CopyChannelState_0007D1A0(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);  // 0007D1A0 mov edx, [esp+0x08]
    c.eax = R32(c.edx);  // 0007D1A4 mov eax, [edx]
    c.ecx = R32(c.esp + 0x4u);  // 0007D1A6 mov ecx, [esp+0x04]
    Push(c, c.ebx);  // 0007D1AA push ebx
    c.ebx = R32(c.esp + 0x10u);  // 0007D1AB mov ebx, [esp+0x10]
    Push(c, c.ebp);  // 0007D1AF push ebp
    Push(c, c.esi);  // 0007D1B0 push esi
    c.eax = c.eax + 0x3u;  // 0007D1B1 add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007D1B4 and eax, 0xFFFFFFFC
    W32(c.edx, c.eax);  // 0007D1B7 mov [edx], eax
    c.esi = R32(c.ebx);  // 0007D1B9 mov esi, [ebx]
    c.esi = c.esi + 0x3u;  // 0007D1BB add esi, 0x03
    c.esi = c.esi & 0xFFFFFFFCu;  // 0007D1BE and esi, 0xFFFFFFFC
    W32(c.ebx, c.esi);  // 0007D1C1 mov [ebx], esi
    c.eax = R32(c.ecx + 0x28u);  // 0007D1C3 mov eax, [ecx+0x28]
    c.eax = c.eax << 2u;  // 0007D1C6 shl eax, 0x02
    Push(c, c.edi);  // 0007D1C9 push edi
    c.edi = R32(c.edx);  // 0007D1CA mov edi, [edx]
    c.ecx = c.eax;  // 0007D1CC mov ecx, eax
    c.ebp = c.ecx;  // 0007D1CE mov ebp, ecx
    c.ecx = c.ecx >> 2u;  // 0007D1D0 shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 0007D1D3 rep movsd
    c.ecx = c.ebp;  // 0007D1D5 mov ecx, ebp
    c.ecx = c.ecx & 0x3u;  // 0007D1D7 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 0007D1DA rep movsb
    W32(c.edx, R32(c.edx) + c.eax);  // 0007D1DC add [edx], eax
    c.ecx = R32(c.ebx);  // 0007D1DE mov ecx, [ebx]
    c.edi = Pop(c);  // 0007D1E0 pop edi
    c.esi = Pop(c);  // 0007D1E1 pop esi
    c.ecx = c.ecx + c.eax;  // 0007D1E2 add ecx, eax
    c.ebp = Pop(c);  // 0007D1E4 pop ebp
    W32(c.ebx, c.ecx);  // 0007D1E5 mov [ebx], ecx
    c.ebx = Pop(c);  // 0007D1E7 pop ebx
    return Ret(c);  // 0007D1E8 ret
}

// Func_0007D250 (0007D250)
// the cursor helpers (stdcall, the cursor's slot; the slot in eax): moved by 8, 4 or 0x20, or aligned to 16 or 4
void Func_0007D250(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0007D250 mov eax, [esp+0x04]
    W32(c.eax, R32(c.eax) + 0x8u);  // 0007D254 add dword ptr [eax], 0x08
    return Ret(c, 0x4);  // 0007D257 ret 0x04
}

// NAL_Packed8Float1_DecodeBlock (0007D3E0)
// NAL_Packed8Float1_DecodeBlock: stream A aligned to 4 (its slot left in the context's argument slot); per active
// channel `frames` bytes from the stream (aligned to 4 first) to the dst cursor's column, `stride` apart, and dst
// on by one; stream A 8 per channel. The group
void NAL_Packed8Float1_DecodeBlock(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0007D3E0 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 0007D3E1 mov ebp, [esp+0x08]
    c.eax = R32(c.ebp + 0x8u);  // 0007D3E5 mov eax, [ebp+0x08]
    c.ecx = R32(c.eax);  // 0007D3E8 mov ecx, [eax]
    c.ecx = c.ecx + 0x3u;  // 0007D3EA add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007D3ED and ecx, 0xFFFFFFFC
    W32(c.eax, c.ecx);  // 0007D3F0 mov [eax], ecx
    W32(c.esp + 0x8u, c.eax);  // 0007D3F2 mov [esp+0x08], eax
    c.eax = R32(c.ebp + 0x4u);  // 0007D3F6 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007D3F9 mov ecx, [eax+0x28]
    Push(c, c.edi);  // 0007D3FC push edi
    c.edi = 0u;  // 0007D3FD xor edi, edi
    if (int32_t(c.ecx) <= 0) goto loc_0007D47B;  // 0007D401 jle 0x0007D47B
    Push(c, c.ebx);  // 0007D403 push ebx
    Push(c, c.esi);  // 0007D404 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 0007D405 mov esi, [esp+0x1C]
    // 0007D409 lea esp, [esp] (filler)
loc_0007D410:
    c.ecx = R32(c.eax + 0x24u);  // 0007D410 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edi;  // 0007D413 add ecx, edi
    c.eax = c.ecx;  // 0007D415 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007D417 cdq
    c.edx = c.edx & 0x1Fu;  // 0007D418 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007D41B add eax, edx
    c.edx = R32(c.ebp);  // 0007D41D mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 0007D420 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007D423 and ecx, 0x1F
    c.ebx = 0x1u;  // 0007D426 mov ebx, 0x01
    c.ebx = c.ebx << (c.ecx & 31);  // 0007D42B shl ebx, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007D42D sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebx) == 0) goto loc_0007D467;  // 0007D433 jz 0x0007D467
    c.eax = R32(c.esi);  // 0007D435 mov eax, [esi]
    c.ecx = R32(c.esp + 0x20u);  // 0007D437 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x18u);  // 0007D43B mov edx, [esp+0x18]
    c.eax = c.eax + 0x3u;  // 0007D43F add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007D442 and eax, 0xFFFFFFFC
    ua = c.ecx;
    W32(c.esi, c.eax);  // 0007D447 mov [esi], eax
    c.eax = R32(c.edx);  // 0007D449 mov eax, [edx]
    if (int32_t(ua) <= 0) goto loc_0007D465;  // 0007D44B jle 0x0007D465
    c.edx = R32(c.esp + 0x24u);  // 0007D44D mov edx, [esp+0x24]
loc_0007D451:
    c.ebx = R32(c.esi);  // 0007D451 mov ebx, [esi]
    SetLow8(c.ebx, uint32_t(R8(c.ebx)));  // 0007D453 mov bl, byte ptr [ebx]
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 0007D455 mov byte ptr [eax], bl
    c.ebx = R32(c.esi);  // 0007D457 mov ebx, [esi]
    c.ebx = c.ebx + 1u;  // 0007D459 inc ebx
    c.eax = c.eax + c.edx;  // 0007D45A add eax, edx
    c.ecx = c.ecx - 1u;  // 0007D45C dec ecx
    ua = c.ecx;
    W32(c.esi, c.ebx);  // 0007D45D mov [esi], ebx
    if (ua != 0) goto loc_0007D451;  // 0007D45F jnz 0x0007D451
    c.edx = R32(c.esp + 0x18u);  // 0007D461 mov edx, [esp+0x18]
loc_0007D465:
    W32(c.edx, R32(c.edx) + 1u);  // 0007D465 inc [edx]
loc_0007D467:
    c.eax = R32(c.esp + 0x14u);  // 0007D467 mov eax, [esp+0x14]
    W32(c.eax, R32(c.eax) + 0x8u);  // 0007D46B add dword ptr [eax], 0x08
    c.eax = R32(c.ebp + 0x4u);  // 0007D46E mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007D471 mov ecx, [eax+0x28]
    c.edi = c.edi + 1u;  // 0007D474 inc edi
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_0007D410;  // 0007D477 jl 0x0007D410
    c.esi = Pop(c);  // 0007D479 pop esi
    c.ebx = Pop(c);  // 0007D47A pop ebx
loc_0007D47B:
    c.edi = Pop(c);  // 0007D47B pop edi
    c.ebp = Pop(c);  // 0007D47C pop ebp
    return Ret(c, 0x14);  // 0007D47D ret 0x14
}

// NAL_Packed8Float1_SkipBlock (0007D480)
// NAL_Packed8Float1_SkipBlock: stream A aligned to 4; per active channel the stream aligned to 4 plus `bytes`, the
// dst cursor on by one; stream A 8 per channel. The group
void NAL_Packed8Float1_SkipBlock(X86Context& c) {
    Push(c, c.ebx);  // 0007D480 push ebx
    Push(c, c.esi);  // 0007D481 push esi
    Push(c, c.edi);  // 0007D482 push edi
    c.edi = R32(c.esp + 0x10u);  // 0007D483 mov edi, [esp+0x10]
    c.ebx = R32(c.edi + 0x8u);  // 0007D487 mov ebx, [edi+0x08]
    c.eax = R32(c.ebx);  // 0007D48A mov eax, [ebx]
    c.eax = c.eax + 0x3u;  // 0007D48C add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007D48F and eax, 0xFFFFFFFC
    W32(c.ebx, c.eax);  // 0007D492 mov [ebx], eax
    c.eax = R32(c.edi + 0x4u);  // 0007D494 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007D497 mov ecx, [eax+0x28]
    c.esi = 0u;  // 0007D49A xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_0007D4EE;  // 0007D49E jle 0x0007D4EE
    Push(c, c.ebp);  // 0007D4A0 push ebp
loc_0007D4A1:
    c.ecx = R32(c.eax + 0x24u);  // 0007D4A1 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.esi;  // 0007D4A4 add ecx, esi
    c.eax = c.ecx;  // 0007D4A6 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007D4A8 cdq
    c.edx = c.edx & 0x1Fu;  // 0007D4A9 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007D4AC add eax, edx
    c.edx = R32(c.edi);  // 0007D4AE mov edx, [edi]
    c.edx = R32(c.edx + 0x54u);  // 0007D4B0 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007D4B3 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007D4B6 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007D4BB shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007D4BD sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007D4C3 jz 0x0007D4DF
        c.eax = R32(c.esp + 0x1Cu);  // 0007D4C5 mov eax, [esp+0x1C]
        c.ecx = R32(c.eax);  // 0007D4C9 mov ecx, [eax]
        c.edx = R32(c.esp + 0x20u);  // 0007D4CB mov edx, [esp+0x20]
        c.ecx = c.ecx + 0x3u;  // 0007D4CF add ecx, 0x03
        c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007D4D2 and ecx, 0xFFFFFFFC
        c.ecx = c.ecx + c.edx;  // 0007D4D5 add ecx, edx
        W32(c.eax, c.ecx);  // 0007D4D7 mov [eax], ecx
        c.eax = R32(c.esp + 0x18u);  // 0007D4D9 mov eax, [esp+0x18]
        W32(c.eax, R32(c.eax) + 1u);  // 0007D4DD inc [eax]
    }
    W32(c.ebx, R32(c.ebx) + 0x8u);  // 0007D4DF add dword ptr [ebx], 0x08
    c.eax = R32(c.edi + 0x4u);  // 0007D4E2 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007D4E5 mov ecx, [eax+0x28]
    c.esi = c.esi + 1u;  // 0007D4E8 inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_0007D4A1;  // 0007D4EB jl 0x0007D4A1
    c.ebp = Pop(c);  // 0007D4ED pop ebp
loc_0007D4EE:
    c.edi = Pop(c);  // 0007D4EE pop edi
    c.esi = Pop(c);  // 0007D4EF pop esi
    c.ebx = Pop(c);  // 0007D4F0 pop ebx
    return Ret(c, 0x10);  // 0007D4F1 ret 0x10
}

// AlignAndStep (0007D650)
// a cursor (in its slot) aligned up to `align`, then moved by `step` for each of the group's channels (+0x28, read
// again each time). The slot
void AlignAndStep(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 0007D650 mov edx, [esp+0x04]
    c.eax = R32(c.edx + 0x8u);  // 0007D654 mov eax, [edx+0x08]
    c.ecx = R32(c.eax);  // 0007D657 mov ecx, [eax]
    c.ecx = c.ecx + 0x3u;  // 0007D659 add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007D65C and ecx, 0xFFFFFFFC
    W32(c.eax, c.ecx);  // 0007D65F mov [eax], ecx
    Push(c, c.esi);  // 0007D661 push esi
    c.esi = R32(c.edx + 0x4u);  // 0007D662 mov esi, [edx+0x04]
    Push(c, c.edi);  // 0007D665 push edi
    c.edi = R32(c.esi + 0x28u);  // 0007D666 mov edi, [esi+0x28]
    c.ecx = 0u;  // 0007D669 xor ecx, ecx
    if (int32_t(c.edi) <= 0) goto loc_0007D67E;  // 0007D66D jle 0x0007D67E
loc_0007D670:
    W32(c.eax, R32(c.eax) + 0x8u);  // 0007D670 add dword ptr [eax], 0x08
    c.esi = R32(c.edx + 0x4u);  // 0007D673 mov esi, [edx+0x04]
    c.edi = R32(c.esi + 0x28u);  // 0007D676 mov edi, [esi+0x28]
    c.ecx = c.ecx + 1u;  // 0007D679 inc ecx
    if (int32_t(c.ecx) < int32_t(c.edi)) goto loc_0007D670;  // 0007D67C jl 0x0007D670
loc_0007D67E:
    c.edi = Pop(c);  // 0007D67E pop edi
    c.esi = Pop(c);  // 0007D67F pop esi
    return Ret(c);  // 0007D680 ret
}

// NAL_BeginBlock (0007D730)
// the raw BeginBlock slots: the readers' cursor aligned to 4; per active channel the stream aligned to 4, the
// reader at the cursor (when not null) set to it, the stream moved over `frames` values of `size` bytes and the
// cursor on by 4. The group
void NAL_BeginBlock(X86Context& c) {
    Push(c, c.ebx);  // 0007D730 push ebx
    Push(c, c.ebp);  // 0007D731 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0007D732 mov ebp, [esp+0x0C]
    Push(c, c.edi);  // 0007D736 push edi
    c.edi = R32(c.esp + 0x14u);  // 0007D737 mov edi, [esp+0x14]
    c.eax = R32(c.edi);  // 0007D73B mov eax, [edi]
    c.eax = c.eax + 0x3u;  // 0007D73D add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007D740 and eax, 0xFFFFFFFC
    W32(c.edi, c.eax);  // 0007D743 mov [edi], eax
    c.eax = R32(c.ebp + 0x4u);  // 0007D745 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007D748 mov ecx, [eax+0x28]
    c.ebx = 0u;  // 0007D74B xor ebx, ebx
    if (int32_t(c.ecx) <= 0) goto loc_0007D7B0;  // 0007D74F jle 0x0007D7B0
    Push(c, c.esi);  // 0007D751 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 0007D752 mov esi, [esp+0x1C]
loc_0007D756:
    c.ecx = R32(c.eax + 0x24u);  // 0007D756 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.ebx;  // 0007D759 add ecx, ebx
    c.eax = c.ecx;  // 0007D75B mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007D75D cdq
    c.edx = c.edx & 0x1Fu;  // 0007D75E and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007D761 add eax, edx
    c.edx = R32(c.ebp);  // 0007D763 mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 0007D766 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007D769 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007D76C mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007D771 shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007D773 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007D779 jz 0x0007D7A0
        c.eax = R32(c.esi);  // 0007D77B mov eax, [esi]
        c.eax = c.eax + 0x3u;  // 0007D77D add eax, 0x03
        c.eax = c.eax & 0xFFFFFFFCu;  // 0007D780 and eax, 0xFFFFFFFC
        W32(c.esi, c.eax);  // 0007D783 mov [esi], eax
        c.ecx = R32(c.edi);  // 0007D785 mov ecx, [edi]
        if (c.ecx != 0) {  // 0007D789 jz 0x0007D78D
            W32(c.ecx, c.eax);  // 0007D78B mov [ecx], eax
        }
        c.eax = R32(c.esp + 0x20u);  // 0007D78D mov eax, [esp+0x20]
        c.ecx = R32(c.esi);  // 0007D791 mov ecx, [esi]
        c.eax = c.eax + c.eax * 2;  // 0007D793 lea eax, [eax+eax*2]
        c.eax = c.eax << 2u;  // 0007D796 shl eax, 0x02
        c.ecx = c.ecx + c.eax;  // 0007D799 add ecx, eax
        W32(c.esi, c.ecx);  // 0007D79B mov [esi], ecx
        W32(c.edi, R32(c.edi) + 0x4u);  // 0007D79D add dword ptr [edi], 0x04
    }
    c.ebp = R32(c.esp + 0x14u);  // 0007D7A0 mov ebp, [esp+0x14]
    c.eax = R32(c.ebp + 0x4u);  // 0007D7A4 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007D7A7 mov ecx, [eax+0x28]
    c.ebx = c.ebx + 1u;  // 0007D7AA inc ebx
    if (int32_t(c.ebx) < int32_t(c.ecx)) goto loc_0007D756;  // 0007D7AD jl 0x0007D756
    c.esi = Pop(c);  // 0007D7AF pop esi
loc_0007D7B0:
    c.edi = Pop(c);  // 0007D7B0 pop edi
    c.ebp = Pop(c);  // 0007D7B1 pop ebp
    c.ebx = Pop(c);  // 0007D7B2 pop ebx
    return Ret(c, 0x10);  // 0007D7B3 ret 0x10
}

// NAL_Raw_Evaluate (0007D9C0)
// NAL_Float3_Evaluate / NAL_Quat_Evaluate / NAL_PositionOrientation_Evaluate: the cursor aligned to `align`; for each channel with an
// offset (>= 0, from the group's first channel) the cached `size` bytes (active: at the cursor, which moves on) or
// the defaults' at that offset copied to the pose at it (defaults + offset left in the context's argument slot, when
// given); an
// active channel without one only moves the cursor. With `a_step`, the static streams aligned first (B + 4; stream
// A's slot left in `a_slot`, when given) and stream A on by a_step per channel; with `b_step` too, B then aligned
// to 16 and on by b_step per active channel. The channel index (+ 1 after each) at `counter`, when given. The group
void NAL_Raw_Evaluate(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0007D9C0 push ebx
    Push(c, c.ebp);  // 0007D9C1 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0007D9C2 mov ebp, [esp+0x14]
    c.eax = R32(c.ebp);  // 0007D9C6 mov eax, [ebp]
    c.eax = c.eax + 0x3u;  // 0007D9C9 add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007D9CC and eax, 0xFFFFFFFC
    Push(c, c.edi);  // 0007D9CF push edi
    c.edi = R32(c.esp + 0x10u);  // 0007D9D0 mov edi, [esp+0x10]
    W32(c.ebp, c.eax);  // 0007D9D4 mov [ebp], eax
    c.eax = R32(c.edi + 0x4u);  // 0007D9D7 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007D9DA mov ecx, [eax+0x28]
    c.ebx = 0u;  // 0007D9DD xor ebx, ebx
    if (int32_t(c.ecx) <= 0) goto loc_0007DA94;  // 0007D9E1 jle 0x0007DA94
    Push(c, c.esi);  // 0007D9E7 push esi
loc_0007D9E8:
    c.ecx = R32(c.eax + 0x24u);  // 0007D9E8 mov ecx, [eax+0x24]
    c.edx = R32(c.esp + 0x24u);  // 0007D9EB mov edx, [esp+0x24]
    c.ecx = c.ecx + c.ebx;  // 0007D9EF add ecx, ebx
    if (int32_t(R32(c.edx + c.ecx * 4)) >= int32_t(0x0u)) {  // 0007D9F5 jl 0x0007DA61
        c.eax = R32(c.edi + 0x4u);  // 0007D9F7 mov eax, [edi+0x04]
        c.ecx = R32(c.eax + 0x24u);  // 0007D9FA mov ecx, [eax+0x24]
        c.ecx = c.ecx + c.ebx;  // 0007D9FD add ecx, ebx
        c.eax = R32(c.edx + c.ecx * 4);  // 0007D9FF mov eax, [edx+ecx*4]
        c.edx = R32(c.esp + 0x20u);  // 0007DA02 mov edx, [esp+0x20]
        c.edx = c.edx + c.eax;  // 0007DA06 add edx, eax
        W32(c.esp + 0x14u, c.edx);  // 0007DA08 mov [esp+0x14], edx
        c.edx = R32(c.esp + 0x18u);  // 0007DA0C mov edx, [esp+0x18]
        c.esi = c.eax + c.edx * 1;  // 0007DA10 lea esi, [eax+edx*1]
        c.eax = c.ecx;  // 0007DA13 mov eax, ecx
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007DA15 cdq
        c.edx = c.edx & 0x1Fu;  // 0007DA16 and edx, 0x1F
        c.eax = c.eax + c.edx;  // 0007DA19 add eax, edx
        c.edx = R32(c.edi);  // 0007DA1B mov edx, [edi]
        c.edx = R32(c.edx + 0x54u);  // 0007DA1D mov edx, [edx+0x54]
        c.ecx = c.ecx & 0x1Fu;  // 0007DA20 and ecx, 0x1F
        c.ebp = 0x1u;  // 0007DA23 mov ebp, 0x01
        c.ebp = c.ebp << (c.ecx & 31);  // 0007DA28 shl ebp, cl
        c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007DA2A sar eax, 0x05
        ua = R32(c.edx + c.eax * 4); ub = c.ebp;
        c.ebp = R32(c.esp + 0x1Cu);  // 0007DA30 mov ebp, [esp+0x1C]
        if ((ua & ub) != 0) {  // 0007DA34 jz 0x0007DA4B
            c.eax = R32(c.ebp);  // 0007DA36 mov eax, [ebp]
            c.ecx = R32(c.eax);  // 0007DA39 mov ecx, [eax]
            W32(c.esi, c.ecx);  // 0007DA3B mov [esi], ecx
            c.edx = R32(c.eax + 0x4u);  // 0007DA3D mov edx, [eax+0x04]
            W32(c.esi + 0x4u, c.edx);  // 0007DA40 mov [esi+0x04], edx
            c.eax = R32(c.eax + 0x8u);  // 0007DA43 mov eax, [eax+0x08]
            W32(c.esi + 0x8u, c.eax);  // 0007DA46 mov [esi+0x08], eax
            goto loc_0007DA80;  // 0007DA49 jmp 0x0007DA80
        }
        c.eax = R32(c.esp + 0x14u);  // 0007DA4B mov eax, [esp+0x14]
        c.ecx = R32(c.eax);  // 0007DA4F mov ecx, [eax]
        W32(c.esi, c.ecx);  // 0007DA51 mov [esi], ecx
        c.edx = R32(c.eax + 0x4u);  // 0007DA53 mov edx, [eax+0x04]
        W32(c.esi + 0x4u, c.edx);  // 0007DA56 mov [esi+0x04], edx
        c.eax = R32(c.eax + 0x8u);  // 0007DA59 mov eax, [eax+0x08]
        W32(c.esi + 0x8u, c.eax);  // 0007DA5C mov [esi+0x08], eax
        goto loc_0007DA84;  // 0007DA5F jmp 0x0007DA84
    }
    c.eax = c.ecx;  // 0007DA61 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007DA63 cdq
    c.edx = c.edx & 0x1Fu;  // 0007DA64 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007DA67 add eax, edx
    c.edx = R32(c.edi);  // 0007DA69 mov edx, [edi]
    c.edx = R32(c.edx + 0x54u);  // 0007DA6B mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007DA6E and ecx, 0x1F
    c.esi = 0x1u;  // 0007DA71 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0007DA76 shl esi, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007DA78 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.esi) == 0) goto loc_0007DA84;  // 0007DA7E jz 0x0007DA84
loc_0007DA80:
    W32(c.ebp, R32(c.ebp) + 0xCu);  // 0007DA80 add dword ptr [ebp], 0x0C
loc_0007DA84:
    c.eax = R32(c.edi + 0x4u);  // 0007DA84 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007DA87 mov ecx, [eax+0x28]
    c.ebx = c.ebx + 1u;  // 0007DA8A inc ebx
    if (int32_t(c.ebx) < int32_t(c.ecx)) goto loc_0007D9E8;  // 0007DA8D jl 0x0007D9E8
    c.esi = Pop(c);  // 0007DA93 pop esi
loc_0007DA94:
    c.edi = Pop(c);  // 0007DA94 pop edi
    c.ebp = Pop(c);  // 0007DA95 pop ebp
    c.ebx = Pop(c);  // 0007DA96 pop ebx
    return Ret(c, 0x14);  // 0007DA97 ret 0x14
}

// NAL_Entropy_BeginBlock (0007DB70)
// the entropy BeginBlock slots: the readers' cursor aligned to 4, the static streams aligned (B + 4); per active
// channel the reader set at the readers' cursor set up at the stream (NAL_Entropy_InitReaders, `n` readers) and
// the cursor on by n * 0x10; stream A `a_step` per channel. The channel index in the readers' argument slot. The group
void NAL_Entropy_BeginBlock(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 0007DB70 sub esp, 0x08
    Push(c, c.ebx);  // 0007DB73 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 0007DB74 mov ebx, [esp+0x14]
    c.ecx = R32(c.ebx);  // 0007DB78 mov ecx, [ebx]
    c.ecx = c.ecx + 0x3u;  // 0007DB7A add ecx, 0x03
    Push(c, c.ebp);  // 0007DB7D push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0007DB7E mov ebp, [esp+0x14]
    c.eax = R32(c.ebp + 0xCu);  // 0007DB82 mov eax, [ebp+0x0C]
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007DB85 and ecx, 0xFFFFFFFC
    Push(c, c.esi);  // 0007DB88 push esi
    c.esi = R32(c.ebp + 0x8u);  // 0007DB89 mov esi, [ebp+0x08]
    W32(c.ebx, c.ecx);  // 0007DB8C mov [ebx], ecx
    Push(c, c.edi);  // 0007DB8E push edi
    c.edi = R32(c.eax);  // 0007DB8F mov edi, [eax]
    c.edi = c.edi + 0x3u;  // 0007DB91 add edi, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 0007DB94 and edi, 0xFFFFFFFC
    W32(c.eax, c.edi);  // 0007DB97 mov [eax], edi
    c.edx = R32(c.esi);  // 0007DB99 mov edx, [esi]
    W32(c.esp + 0x14u, c.edx);  // 0007DB9B mov [esp+0x14], edx
    c.ecx = c.edi + 0x4u;  // 0007DB9F lea ecx, [edi+0x04]
    W32(c.eax, c.ecx);  // 0007DBA2 mov [eax], ecx
    c.edx = R32(c.esi);  // 0007DBA4 mov edx, [esi]
    c.edx = c.edx + 0x3u;  // 0007DBA6 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0007DBA9 and edx, 0xFFFFFFFC
    W32(c.esi, c.edx);  // 0007DBAC mov [esi], edx
    W32(c.esp + 0x10u, c.eax);  // 0007DBAE mov [esp+0x10], eax
    c.eax = R32(c.ebp + 0x4u);  // 0007DBB2 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007DBB5 mov ecx, [eax+0x28]
    c.edx = 0u;  // 0007DBB8 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x20u, c.edx);  // 0007DBBC mov [esp+0x20], edx
    if (int32_t(ua) <= 0) goto loc_0007DC31;  // 0007DBC0 jle 0x0007DC31
loc_0007DBC2:
    c.ecx = R32(c.eax + 0x24u);  // 0007DBC2 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 0007DBC5 add ecx, edx
    c.eax = c.ecx;  // 0007DBC7 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007DBC9 cdq
    c.edx = c.edx & 0x1Fu;  // 0007DBCA and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007DBCD add eax, edx
    c.edx = R32(c.ebp);  // 0007DBCF mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 0007DBD2 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007DBD5 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007DBD8 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007DBDD shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007DBDF sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007DBE5 jz 0x0007DC13
        c.eax = R32(c.esp + 0x10u);  // 0007DBE7 mov eax, [esp+0x10]
        c.ecx = R32(c.eax);  // 0007DBEB mov ecx, [eax]
        c.edx = R32(c.esi);  // 0007DBED mov edx, [esi]
        c.eax = R32(c.esp + 0x14u);  // 0007DBEF mov eax, [esp+0x14]
        Push(c, c.ecx);  // 0007DBF3 push ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 0007DBF4 mov ecx, [esp+0x2C]
        Push(c, c.edx);  // 0007DBF8 push edx
        c.edx = R32(c.esp + 0x2Cu);  // 0007DBF9 mov edx, [esp+0x2C]
        Push(c, c.edi);  // 0007DBFD push edi
        Push(c, c.eax);  // 0007DBFE push eax
        c.eax = R32(c.ebx);  // 0007DBFF mov eax, [ebx]
        Push(c, c.ecx);  // 0007DC01 push ecx
        Push(c, c.edx);  // 0007DC02 push edx
        Push(c, c.eax);  // 0007DC03 push eax
        CallAt(c, 0x0007EB40, 0x0007DC09);  // 0007DC04 call 0x0007EB40
        c.eax = R32(c.ebx);  // 0007DC09 mov eax, [ebx]
        c.esp = c.esp + 0x1Cu;  // 0007DC0B add esp, 0x1C
        c.eax = c.eax + 0x30u;  // 0007DC0E add eax, 0x30
        W32(c.ebx, c.eax);  // 0007DC11 mov [ebx], eax
    }
    c.eax = R32(c.esi);  // 0007DC13 mov eax, [esi]
    c.ebp = R32(c.esp + 0x1Cu);  // 0007DC15 mov ebp, [esp+0x1C]
    c.edx = R32(c.esp + 0x20u);  // 0007DC19 mov edx, [esp+0x20]
    c.eax = c.eax + 0x4u;  // 0007DC1D add eax, 0x04
    W32(c.esi, c.eax);  // 0007DC20 mov [esi], eax
    c.eax = R32(c.ebp + 0x4u);  // 0007DC22 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007DC25 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 0007DC28 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x20u, c.edx);  // 0007DC2B mov [esp+0x20], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0007DBC2;  // 0007DC2F jl 0x0007DBC2
loc_0007DC31:
    c.edi = Pop(c);  // 0007DC31 pop edi
    c.esi = Pop(c);  // 0007DC32 pop esi
    c.ebp = Pop(c);  // 0007DC33 pop ebp
    c.ebx = Pop(c);  // 0007DC34 pop ebx
    c.esp = c.esp + 0x8u;  // 0007DC35 add esp, 0x08
    return Ret(c, 0x10);  // 0007DC38 ret 0x10
}

// NAL_EntropyFloat3_DecodeFrames (0007DC40)
// NAL_EntropyFloat3_DecodeFrames / NAL_EntropyFloat4_DecodeFrames: the readers' and dst cursors aligned to 4, the
// static streams aligned (B + 4, its first float the block scale); per active channel `n` components (dst + 4k)
// each decoded by its reader (the readers' cursor + 0x10k: NAL_EntropyReader_DecodeFloats, count floats `stride` apart, scaled by B's scale times stream
// A's value), the readers' cursor on by 0x10n and dst by 4n; stream A 4 per channel. The group
void NAL_EntropyFloat3_DecodeFrames(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 0007DC40 sub esp, 0x08
    c.ecx = R32(c.esp + 0x14u);  // 0007DC43 mov ecx, [esp+0x14]
    c.edx = R32(c.ecx);  // 0007DC47 mov edx, [ecx]
    c.edx = c.edx + 0x3u;  // 0007DC49 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0007DC4C and edx, 0xFFFFFFFC
    Push(c, c.ebx);  // 0007DC4F push ebx
    c.ebx = R32(c.esp + 0x10u);  // 0007DC50 mov ebx, [esp+0x10]
    c.eax = R32(c.ebx + 0xCu);  // 0007DC54 mov eax, [ebx+0x0C]
    Push(c, c.esi);  // 0007DC57 push esi
    Push(c, c.edi);  // 0007DC58 push edi
    c.edi = R32(c.ebx + 0x8u);  // 0007DC59 mov edi, [ebx+0x08]
    W32(c.ecx, c.edx);  // 0007DC5C mov [ecx], edx
    c.ecx = R32(c.esp + 0x1Cu);  // 0007DC5E mov ecx, [esp+0x1C]
    c.edx = R32(c.ecx);  // 0007DC62 mov edx, [ecx]
    c.edx = c.edx + 0x3u;  // 0007DC64 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0007DC67 and edx, 0xFFFFFFFC
    W32(c.ecx, c.edx);  // 0007DC6A mov [ecx], edx
    c.esi = R32(c.eax);  // 0007DC6C mov esi, [eax]
    c.esi = c.esi + 0x3u;  // 0007DC6E add esi, 0x03
    c.esi = c.esi & 0xFFFFFFFCu;  // 0007DC71 and esi, 0xFFFFFFFC
    c.ecx = c.esi + 0x4u;  // 0007DC74 lea ecx, [esi+0x04]
    W32(c.eax, c.ecx);  // 0007DC77 mov [eax], ecx
    c.edx = R32(c.edi);  // 0007DC79 mov edx, [edi]
    c.edx = c.edx + 0x3u;  // 0007DC7B add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0007DC7E and edx, 0xFFFFFFFC
    W32(c.edi, c.edx);  // 0007DC81 mov [edi], edx
    c.eax = R32(c.ebx + 0x4u);  // 0007DC83 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007DC86 mov ecx, [eax+0x28]
    c.edx = 0u;  // 0007DC89 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.edi);  // 0007DC8D mov [esp+0x10], edi
    W32(c.esp + 0xCu, c.edx);  // 0007DC91 mov [esp+0x0C], edx
    if (int32_t(ua) <= 0) goto loc_0007DD77;  // 0007DC95 jle 0x0007DD77
    Push(c, c.ebp);  // 0007DC9B push ebp
    // 0007DC9C lea esp, [esp] (filler)
loc_0007DCA0:
    c.ecx = R32(c.eax + 0x24u);  // 0007DCA0 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 0007DCA3 add ecx, edx
    c.eax = c.ecx;  // 0007DCA5 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007DCA7 cdq
    c.edx = c.edx & 0x1Fu;  // 0007DCA8 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007DCAB add eax, edx
    c.edx = R32(c.ebx);  // 0007DCAD mov edx, [ebx]
    c.edx = R32(c.edx + 0x54u);  // 0007DCAF mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007DCB2 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007DCB5 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007DCBA shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007DCBC sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007DCC2 jz 0x0007DD58
        c.ecx = R32(c.esp + 0x24u);  // 0007DCC8 mov ecx, [esp+0x24]
        c.edi = R32(c.edi);  // 0007DCCC mov edi, [edi]
        c.eax = R32(c.esp + 0x20u);  // 0007DCCE mov eax, [esp+0x20]
        LoadSS(c, 0, R32(c.esi));  // 0007DCD2 movss xmm0, dword ptr [esi]
        c.ebx = R32(c.eax);  // 0007DCD6 mov ebx, [eax]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 0007DCD8 mulss xmm0, [edi]
        c.edx = R32(c.esp + 0x30u);  // 0007DCDC mov edx, [esp+0x30]
        c.eax = R32(c.esp + 0x34u);  // 0007DCE0 mov eax, [esp+0x34]
        c.ebp = R32(c.ecx);  // 0007DCE4 mov ebp, [ecx]
        Push(c, c.ecx);  // 0007DCE6 push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 0007DCE7 movss [esp], xmm0
        Push(c, c.edx);  // 0007DCEC push edx
        Push(c, c.eax);  // 0007DCED push eax
        Push(c, c.ebx);  // 0007DCEE push ebx
        c.ecx = c.ebp;  // 0007DCEF mov ecx, ebp
        CallAt(c, 0x0007CB10, 0x0007DCF6);  // 0007DCF1 call 0x0007CB10
        LoadSS(c, 0, R32(c.esi));  // 0007DCF6 movss xmm0, dword ptr [esi]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 0007DCFA mulss xmm0, [edi]
        c.edx = R32(c.esp + 0x34u);  // 0007DCFE mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0007DD02 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 0007DD03 mov ecx, [esp+0x34]
        W32(c.esp, c.xmm[0].u[0]);  // 0007DD07 movss [esp], xmm0
        Push(c, c.ecx);  // 0007DD0C push ecx
        Push(c, c.edx);  // 0007DD0D push edx
        c.eax = c.ebx + 0x4u;  // 0007DD0E lea eax, [ebx+0x04]
        Push(c, c.eax);  // 0007DD11 push eax
        c.ecx = c.ebp + 0x10u;  // 0007DD12 lea ecx, [ebp+0x10]
        CallAt(c, 0x0007CB10, 0x0007DD1A);  // 0007DD15 call 0x0007CB10
        LoadSS(c, 0, R32(c.esi));  // 0007DD1A movss xmm0, dword ptr [esi]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 0007DD1E mulss xmm0, [edi]
        c.edx = R32(c.esp + 0x34u);  // 0007DD22 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0007DD26 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 0007DD27 mov ecx, [esp+0x34]
        W32(c.esp, c.xmm[0].u[0]);  // 0007DD2B movss [esp], xmm0
        Push(c, c.ecx);  // 0007DD30 push ecx
        Push(c, c.edx);  // 0007DD31 push edx
        c.ebx = c.ebx + 0x8u;  // 0007DD32 add ebx, 0x08
        Push(c, c.ebx);  // 0007DD35 push ebx
        c.ecx = c.ebp + 0x20u;  // 0007DD36 lea ecx, [ebp+0x20]
        CallAt(c, 0x0007CB10, 0x0007DD3E);  // 0007DD39 call 0x0007CB10
        c.eax = R32(c.esp + 0x24u);  // 0007DD3E mov eax, [esp+0x24]
        c.edx = R32(c.eax);  // 0007DD42 mov edx, [eax]
        c.edi = R32(c.esp + 0x14u);  // 0007DD44 mov edi, [esp+0x14]
        c.ebx = R32(c.esp + 0x1Cu);  // 0007DD48 mov ebx, [esp+0x1C]
        c.edx = c.edx + 0x30u;  // 0007DD4C add edx, 0x30
        W32(c.eax, c.edx);  // 0007DD4F mov [eax], edx
        c.eax = R32(c.esp + 0x20u);  // 0007DD51 mov eax, [esp+0x20]
        W32(c.eax, R32(c.eax) + 0xCu);  // 0007DD55 add dword ptr [eax], 0x0C
    }
    c.eax = R32(c.edi);  // 0007DD58 mov eax, [edi]
    c.edx = R32(c.esp + 0x10u);  // 0007DD5A mov edx, [esp+0x10]
    c.eax = c.eax + 0x4u;  // 0007DD5E add eax, 0x04
    W32(c.edi, c.eax);  // 0007DD61 mov [edi], eax
    c.eax = R32(c.ebx + 0x4u);  // 0007DD63 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007DD66 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 0007DD69 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 0007DD6C mov [esp+0x10], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0007DCA0;  // 0007DD70 jl 0x0007DCA0
    c.ebp = Pop(c);  // 0007DD76 pop ebp
loc_0007DD77:
    c.edi = Pop(c);  // 0007DD77 pop edi
    c.esi = Pop(c);  // 0007DD78 pop esi
    c.ebx = Pop(c);  // 0007DD79 pop ebx
    c.esp = c.esp + 0x8u;  // 0007DD7A add esp, 0x08
    return Ret(c, 0x1C);  // 0007DD7D ret 0x1C
}

// NAL_PackedEntropyFloat3_DecodeFrames (0007E1A0)
// NAL_Packed8EntropyFloat3_DecodeFrames: the readers' cursor aligned to 4, the static streams aligned (B + 4, its
// first float the block scale; stream A's unaligned start kept); per active channel NAL_Packed8EntropyFloat3_
// DecodeChannelFrames (`channel`: reader, dst, buffer, arg5, count, stride, A's start, block scale, A, B), the readers'
// cursor on by `reader_step` and dst by `dst_step`; stream A 12 per channel. The channel index in the readers' argument slot.
// The int16 ones align dst to `dst_align` first and keep the block scale in dst's argument slot; the IK spin one
// aligns the readers to 16, moves stream B on by `b_step` per active channel and A by `a_step`. The group
void NAL_PackedEntropyFloat3_DecodeFrames(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 0007E1A0 sub esp, 0x08
    Push(c, c.ebx);  // 0007E1A3 push ebx
    Push(c, c.ebp);  // 0007E1A4 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0007E1A5 mov ebp, [esp+0x14]
    c.eax = R32(c.ebp + 0xCu);  // 0007E1A9 mov eax, [ebp+0x0C]
    Push(c, c.esi);  // 0007E1AC push esi
    c.esi = R32(c.esp + 0x20u);  // 0007E1AD mov esi, [esp+0x20]
    c.ecx = R32(c.esi);  // 0007E1B1 mov ecx, [esi]
    c.ecx = c.ecx + 0x3u;  // 0007E1B3 add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007E1B6 and ecx, 0xFFFFFFFC
    Push(c, c.edi);  // 0007E1B9 push edi
    c.edi = R32(c.ebp + 0x8u);  // 0007E1BA mov edi, [ebp+0x08]
    W32(c.esi, c.ecx);  // 0007E1BD mov [esi], ecx
    c.ebx = R32(c.eax);  // 0007E1BF mov ebx, [eax]
    c.ebx = c.ebx + 0x3u;  // 0007E1C1 add ebx, 0x03
    c.ebx = c.ebx & 0xFFFFFFFCu;  // 0007E1C4 and ebx, 0xFFFFFFFC
    W32(c.eax, c.ebx);  // 0007E1C7 mov [eax], ebx
    c.edx = R32(c.edi);  // 0007E1C9 mov edx, [edi]
    W32(c.esp + 0x14u, c.edx);  // 0007E1CB mov [esp+0x14], edx
    c.ecx = c.ebx + 0x4u;  // 0007E1CF lea ecx, [ebx+0x04]
    W32(c.eax, c.ecx);  // 0007E1D2 mov [eax], ecx
    c.edx = R32(c.edi);  // 0007E1D4 mov edx, [edi]
    c.edx = c.edx + 0x3u;  // 0007E1D6 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0007E1D9 and edx, 0xFFFFFFFC
    W32(c.edi, c.edx);  // 0007E1DC mov [edi], edx
    W32(c.esp + 0x10u, c.eax);  // 0007E1DE mov [esp+0x10], eax
    c.eax = R32(c.ebp + 0x4u);  // 0007E1E2 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007E1E5 mov ecx, [eax+0x28]
    c.edx = 0u;  // 0007E1E8 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x24u, c.edx);  // 0007E1EC mov [esp+0x24], edx
    if (int32_t(ua) <= 0) goto loc_0007E280;  // 0007E1F0 jle 0x0007E280
loc_0007E1F6:
    c.ecx = R32(c.eax + 0x24u);  // 0007E1F6 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 0007E1F9 add ecx, edx
    c.eax = c.ecx;  // 0007E1FB mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007E1FD cdq
    c.edx = c.edx & 0x1Fu;  // 0007E1FE and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007E201 add eax, edx
    c.edx = R32(c.ebp);  // 0007E203 mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 0007E206 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007E209 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007E20C mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007E211 shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007E213 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007E219 jz 0x0007E25E
        c.eax = R32(c.esp + 0x10u);  // 0007E21B mov eax, [esp+0x10]
        c.ecx = R32(c.eax);  // 0007E21F mov ecx, [eax]
        c.edx = R32(c.edi);  // 0007E221 mov edx, [edi]
        c.eax = R32(c.esp + 0x14u);  // 0007E223 mov eax, [esp+0x14]
        c.ebp = R32(c.esp + 0x20u);  // 0007E227 mov ebp, [esp+0x20]
        Push(c, c.ecx);  // 0007E22B push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0007E22C mov ecx, [esp+0x38]
        Push(c, c.edx);  // 0007E230 push edx
        c.edx = R32(c.esp + 0x38u);  // 0007E231 mov edx, [esp+0x38]
        Push(c, c.ebx);  // 0007E235 push ebx
        Push(c, c.eax);  // 0007E236 push eax
        c.eax = R32(c.esp + 0x3Cu);  // 0007E237 mov eax, [esp+0x3C]
        Push(c, c.ecx);  // 0007E23B push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 0007E23C mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 0007E240 push edx
        c.edx = R32(c.ebp);  // 0007E241 mov edx, [ebp]
        Push(c, c.eax);  // 0007E244 push eax
        c.eax = R32(c.esi);  // 0007E245 mov eax, [esi]
        Push(c, c.ecx);  // 0007E247 push ecx
        Push(c, c.edx);  // 0007E248 push edx
        Push(c, c.eax);  // 0007E249 push eax
        CallAt(c, 0x0007E290, 0x0007E24F);  // 0007E24A call 0x0007E290
        W32(c.esi, R32(c.esi) + 0x30u);  // 0007E24F add dword ptr [esi], 0x30
        c.eax = R32(c.ebp);  // 0007E252 mov eax, [ebp]
        c.esp = c.esp + 0x28u;  // 0007E255 add esp, 0x28
        c.eax = c.eax + 0x3u;  // 0007E258 add eax, 0x03
        W32(c.ebp, c.eax);  // 0007E25B mov [ebp], eax
    }
    c.eax = R32(c.edi);  // 0007E25E mov eax, [edi]
    c.ebp = R32(c.esp + 0x1Cu);  // 0007E260 mov ebp, [esp+0x1C]
    c.edx = R32(c.esp + 0x24u);  // 0007E264 mov edx, [esp+0x24]
    c.eax = c.eax + 0xCu;  // 0007E268 add eax, 0x0C
    W32(c.edi, c.eax);  // 0007E26B mov [edi], eax
    c.eax = R32(c.ebp + 0x4u);  // 0007E26D mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007E270 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 0007E273 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x24u, c.edx);  // 0007E276 mov [esp+0x24], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0007E1F6;  // 0007E27A jl 0x0007E1F6
loc_0007E280:
    c.edi = Pop(c);  // 0007E280 pop edi
    c.esi = Pop(c);  // 0007E281 pop esi
    c.ebp = Pop(c);  // 0007E282 pop ebp
    c.ebx = Pop(c);  // 0007E283 pop ebx
    c.esp = c.esp + 0x8u;  // 0007E284 add esp, 0x08
    return Ret(c, 0x1C);  // 0007E287 ret 0x1C
}

// NAL_PackedEntropyFloat_DecodeChannelFrames (0007E290)
// NAL_Packed8/16EntropyFloat3/4_DecodeChannelFrames (cdecl: readers, out, buffer, -, count, stride, -, &block scale,
// ranges, -; `esp` the entry esp): per component k (`n` of them) count floats decoded to the buffer by the k-th
// entropy reader (NAL_EntropyReader_DecodeFloats, 4 apart, scale *block scale * ranges[0]), each then
// (v + ranges[1]) * ranges[2] clamped to the `wide` (int16) or int8 range and truncated to out + k (+ 2k), `stride`
// apart. The original keeps ranges[1], ranges[2] and the buffer cursor in its buffer, count and ranges argument
// slots; those writes are reproduced. eax as the game leaves it (the last decoder's)
void NAL_PackedEntropyFloat_DecodeChannelFrames(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 0007E290 sub esp, 0x08
    c.eax = R32(c.esp + 0x28u);  // 0007E293 mov eax, [esp+0x28]
    Push(c, c.ebx);  // 0007E297 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 0007E298 mov ebx, [esp+0x18]
    Push(c, c.ebp);  // 0007E29C push ebp
    c.ebp = R32(c.esp + 0x18u);  // 0007E29D mov ebp, [esp+0x18]
    Push(c, c.esi);  // 0007E2A1 push esi
    c.esi = R32(c.esp + 0x38u);  // 0007E2A2 mov esi, [esp+0x38]
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 0007E2A6 movss xmm0, dword ptr [esi+0x04]
    Push(c, c.edi);  // 0007E2AB push edi
    c.edi = R32(c.esp + 0x2Cu);  // 0007E2AC mov edi, [esp+0x2C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0007E2B0 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 0007E2B6 movss xmm0, dword ptr [esi+0x08]
    Push(c, c.ecx);  // 0007E2BB push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0007E2BC mov ecx, [esp+0x20]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0007E2C0 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.eax));  // 0007E2C6 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi));  // 0007E2CA mulss xmm0, [esi]
    W32(c.esp, c.xmm[0].u[0]);  // 0007E2CE movss [esp], xmm0
    Push(c, c.edi);  // 0007E2D3 push edi
    Push(c, 0x4u);  // 0007E2D4 push 0x04
    Push(c, c.ebx);  // 0007E2D6 push ebx
    W32(c.esp + 0x4Cu, c.ebx);  // 0007E2D7 mov [esp+0x4C], ebx
    CallAt(c, 0x0007CB10, 0x0007E2E0);  // 0007E2DB call 0x0007CB10
    if (c.edi == 0) goto loc_0007E341;  // 0007E2E2 jz 0x0007E341
    c.eax = c.edi;  // 0007E2E4 mov eax, edi
    goto loc_0007E2F0;  // 0007E2E6 jmp 0x0007E2F0
loc_0007E2F0:
    c.ecx = R32(c.esp + 0x3Cu);  // 0007E2F0 mov ecx, [esp+0x3C]
    LoadSS(c, 0, R32(c.ecx));  // 0007E2F4 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 0007E2F8 addss xmm0, [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 0007E2FE mulss xmm0, [esp+0x14]
    LoadSS(c, 1, R32(0x83ED84u));  // 0007E304 movss xmm1, dword ptr [0x0083ED84]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0007E30F jbe 0x0007E317
        W8(c.ebp, uint8_t(0x81u));  // 0007E311 mov byte ptr [ebp], 0x81
        goto loc_0007E32D;  // 0007E315 jmp 0x0007E32D
    }
    if (c.xmm[0].f[0] > F(0x83ED88u)) {  // 0007E31E jbe 0x0007E326
        W8(c.ebp, uint8_t(0x7Fu));  // 0007E320 mov byte ptr [ebp], 0x7F
        goto loc_0007E32D;  // 0007E324 jmp 0x0007E32D
    }
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0007E326 cvttss2si edx, xmm0
    W8(c.ebp, uint8_t((c.edx & 0xFF)));  // 0007E32A mov byte ptr [ebp], dl
loc_0007E32D:
    c.ecx = R32(c.esp + 0x3Cu);  // 0007E32D mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x30u);  // 0007E331 mov edx, [esp+0x30]
    c.ecx = c.ecx + 0x4u;  // 0007E335 add ecx, 0x04
    c.ebp = c.ebp + c.edx;  // 0007E338 add ebp, edx
    c.eax = c.eax - 1u;  // 0007E33A dec eax
    ua = c.eax;
    W32(c.esp + 0x3Cu, c.ecx);  // 0007E33B mov [esp+0x3C], ecx
    if (ua != 0) goto loc_0007E2F0;  // 0007E33F jnz 0x0007E2F0
loc_0007E341:
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 0007E341 movss xmm0, dword ptr [esi+0x04]
    c.eax = R32(c.esp + 0x38u);  // 0007E346 mov eax, [esp+0x38]
    c.ebp = R32(c.esp + 0x20u);  // 0007E34A mov ebp, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0007E34E movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 0007E354 movss xmm0, dword ptr [esi+0x08]
    Push(c, c.ecx);  // 0007E359 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0007E35A mov ecx, [esp+0x20]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0007E35E movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.eax));  // 0007E364 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi));  // 0007E368 mulss xmm0, [esi]
    W32(c.esp, c.xmm[0].u[0]);  // 0007E36C movss [esp], xmm0
    Push(c, c.edi);  // 0007E371 push edi
    Push(c, 0x4u);  // 0007E372 push 0x04
    Push(c, c.ebx);  // 0007E374 push ebx
    c.ecx = c.ecx + 0x10u;  // 0007E375 add ecx, 0x10
    c.ebp = c.ebp + 1u;  // 0007E378 inc ebp
    W32(c.esp + 0x4Cu, c.ebx);  // 0007E379 mov [esp+0x4C], ebx
    CallAt(c, 0x0007CB10, 0x0007E382);  // 0007E37D call 0x0007CB10
    if (c.edi == 0) goto loc_0007E3E1;  // 0007E384 jz 0x0007E3E1
    c.eax = c.edi;  // 0007E386 mov eax, edi
    goto loc_0007E390;  // 0007E388 jmp 0x0007E390
loc_0007E390:
    c.ecx = R32(c.esp + 0x3Cu);  // 0007E390 mov ecx, [esp+0x3C]
    LoadSS(c, 0, R32(c.ecx));  // 0007E394 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 0007E398 addss xmm0, [esp+0x24]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 0007E39E mulss xmm0, [esp+0x2C]
    LoadSS(c, 1, R32(0x83ED84u));  // 0007E3A4 movss xmm1, dword ptr [0x0083ED84]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0007E3AF jbe 0x0007E3B7
        W8(c.ebp, uint8_t(0x81u));  // 0007E3B1 mov byte ptr [ebp], 0x81
        goto loc_0007E3CD;  // 0007E3B5 jmp 0x0007E3CD
    }
    if (c.xmm[0].f[0] > F(0x83ED88u)) {  // 0007E3BE jbe 0x0007E3C6
        W8(c.ebp, uint8_t(0x7Fu));  // 0007E3C0 mov byte ptr [ebp], 0x7F
        goto loc_0007E3CD;  // 0007E3C4 jmp 0x0007E3CD
    }
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0007E3C6 cvttss2si edx, xmm0
    W8(c.ebp, uint8_t((c.edx & 0xFF)));  // 0007E3CA mov byte ptr [ebp], dl
loc_0007E3CD:
    c.ecx = R32(c.esp + 0x3Cu);  // 0007E3CD mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x30u);  // 0007E3D1 mov edx, [esp+0x30]
    c.ecx = c.ecx + 0x4u;  // 0007E3D5 add ecx, 0x04
    c.ebp = c.ebp + c.edx;  // 0007E3D8 add ebp, edx
    c.eax = c.eax - 1u;  // 0007E3DA dec eax
    ua = c.eax;
    W32(c.esp + 0x3Cu, c.ecx);  // 0007E3DB mov [esp+0x3C], ecx
    if (ua != 0) goto loc_0007E390;  // 0007E3DF jnz 0x0007E390
loc_0007E3E1:
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 0007E3E1 movss xmm0, dword ptr [esi+0x04]
    c.eax = R32(c.esp + 0x38u);  // 0007E3E6 mov eax, [esp+0x38]
    c.ebp = R32(c.esp + 0x20u);  // 0007E3EA mov ebp, [esp+0x20]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0007E3EE movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 0007E3F4 movss xmm0, dword ptr [esi+0x08]
    Push(c, c.ecx);  // 0007E3F9 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0007E3FA mov ecx, [esp+0x20]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0007E3FE movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.eax));  // 0007E404 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi));  // 0007E408 mulss xmm0, [esi]
    W32(c.esp, c.xmm[0].u[0]);  // 0007E40C movss [esp], xmm0
    Push(c, c.edi);  // 0007E411 push edi
    Push(c, 0x4u);  // 0007E412 push 0x04
    Push(c, c.ebx);  // 0007E414 push ebx
    c.ecx = c.ecx + 0x20u;  // 0007E415 add ecx, 0x20
    c.ebp = c.ebp + 0x2u;  // 0007E418 add ebp, 0x02
    CallAt(c, 0x0007CB10, 0x0007E420);  // 0007E41B call 0x0007CB10
    if (c.edi == 0) goto loc_0007E475;  // 0007E422 jz 0x0007E475
    goto loc_0007E430;  // 0007E424 jmp 0x0007E430
loc_0007E430:
    LoadSS(c, 0, R32(c.ebx));  // 0007E430 movss xmm0, dword ptr [ebx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 0007E434 addss xmm0, [esp+0x3C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 0007E43A mulss xmm0, [esp+0x24]
    LoadSS(c, 1, R32(0x83ED84u));  // 0007E440 movss xmm1, dword ptr [0x0083ED84]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0007E44B jbe 0x0007E453
        W8(c.ebp, uint8_t(0x81u));  // 0007E44D mov byte ptr [ebp], 0x81
        goto loc_0007E469;  // 0007E451 jmp 0x0007E469
    }
    if (c.xmm[0].f[0] > F(0x83ED88u)) {  // 0007E45A jbe 0x0007E462
        W8(c.ebp, uint8_t(0x7Fu));  // 0007E45C mov byte ptr [ebp], 0x7F
        goto loc_0007E469;  // 0007E460 jmp 0x0007E469
    }
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0007E462 cvttss2si ecx, xmm0
    W8(c.ebp, uint8_t((c.ecx & 0xFF)));  // 0007E466 mov byte ptr [ebp], cl
loc_0007E469:
    c.ecx = R32(c.esp + 0x30u);  // 0007E469 mov ecx, [esp+0x30]
    c.ebx = c.ebx + 0x4u;  // 0007E46D add ebx, 0x04
    c.ebp = c.ebp + c.ecx;  // 0007E470 add ebp, ecx
    c.edi = c.edi - 1u;  // 0007E472 dec edi
    if (c.edi != 0) goto loc_0007E430;  // 0007E473 jnz 0x0007E430
loc_0007E475:
    c.edi = Pop(c);  // 0007E475 pop edi
    c.esi = Pop(c);  // 0007E476 pop esi
    c.ebp = Pop(c);  // 0007E477 pop ebp
    c.ebx = Pop(c);  // 0007E478 pop ebx
    c.esp = c.esp + 0x8u;  // 0007E479 add esp, 0x08
    return Ret(c);  // 0007E47C ret
}

// NAL_PackedEntropyFloat_DecodeChannelBlock (0007E550)
// NAL_Packed8EntropyFloat3/4_DecodeChannelBlock, NAL_Packed16EntropyFloat4_DecodeChannelBlock (cdecl: out, &stream,
// count, stride, -, &scale, ranges; `esp` the entry esp): per component a byte-length-prefixed entropy stream at the
// stream cursor, read by a reader on the game's frame (0x10 each, the last just below the entry esp) with
// NAL_EntropyReader_DecodeFloats (into the buffer at 0x906820, count values, scale times ranges[0]); each value
// (v + ranges[1]) * ranges[2] saturated to a byte or short (`width`) at out + component, stride apart. The game keeps
// the length in the &stream slot's low byte, the buffer cursor in the ranges slot (the out slot for the last
// component) and later components' bias and scale in the count and ranges slots. eax the cursor, or the last length
// for count 0
void NAL_PackedEntropyFloat_DecodeChannelBlock(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x38u;  // 0007E550 sub esp, 0x38
    Push(c, c.ebx);  // 0007E553 push ebx
    c.ebx = R32(c.esp + 0x40u);  // 0007E554 mov ebx, [esp+0x40]
    Push(c, c.ebp);  // 0007E558 push ebp
    c.ebp = R32(c.esp + 0x4Cu);  // 0007E559 mov ebp, [esp+0x4C]
    Push(c, c.esi);  // 0007E55D push esi
    c.esi = R32(c.esp + 0x4Cu);  // 0007E55E mov esi, [esp+0x4C]
    c.eax = R32(c.esi);  // 0007E562 mov eax, [esi]
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0007E564 mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0007E566 push edi
    c.edi = R32(c.esp + 0x64u);  // 0007E567 mov edi, [esp+0x64]
    c.edx = c.eax;  // 0007E56B mov edx, eax
    c.edx = c.edx + 1u;  // 0007E56D inc edx
    W32(c.esi, c.edx);  // 0007E56E mov [esi], edx
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 0007E570 movss xmm0, dword ptr [edi+0x04]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0007E575 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 0007E57B movss xmm0, dword ptr [edi+0x08]
    c.eax = c.edx;  // 0007E580 mov eax, edx
    c.edx = R32(c.esp + 0x60u);  // 0007E582 mov edx, [esp+0x60]
    Push(c, c.ecx);  // 0007E586 push ecx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0007E587 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.edx));  // 0007E58D movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 0007E591 mulss xmm0, [edi]
    W32(c.esp, c.xmm[0].u[0]);  // 0007E595 movss [esp], xmm0
    Push(c, c.ebp);  // 0007E59A push ebp
    Push(c, 0x4u);  // 0007E59B push 0x04
    W8(c.esp + 0x5Cu, uint8_t((c.ecx & 0xFF)));  // 0007E59D mov byte ptr [esp+0x5C], cl
    Push(c, 0x906820u);  // 0007E5A1 push 0x906820
    c.ecx = c.esp + 0x28u;  // 0007E5A6 lea ecx, [esp+0x28]
    W32(c.esp + 0x28u, c.eax);  // 0007E5AA mov [esp+0x28], eax
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 0007E5AE mov byte ptr [esp+0x2C], 0x00
    W8(c.esp + 0x2Du, uint8_t(0xFFu));  // 0007E5B3 mov byte ptr [esp+0x2D], 0xFF
    W16(c.esp + 0x2Eu, uint16_t(0x0u));  // 0007E5B8 mov word ptr [esp+0x2E], 0x00
    W32(c.esp + 0x74u, 0x906820u);  // 0007E5BF mov dword ptr [esp+0x74], 0x906820
    CallAt(c, 0x0007CB10, 0x0007E5CC);  // 0007E5C7 call 0x0007CB10
    if (c.ebp == 0) goto loc_0007E620;  // 0007E5CE jz 0x0007E620
    c.eax = c.ebp;  // 0007E5D0 mov eax, ebp
loc_0007E5D2:
    c.ecx = R32(c.esp + 0x64u);  // 0007E5D2 mov ecx, [esp+0x64]
    LoadSS(c, 0, R32(c.ecx));  // 0007E5D6 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 0007E5DA addss xmm0, [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 0007E5E0 mulss xmm0, [esp+0x14]
    LoadSS(c, 1, R32(0x83ED84u));  // 0007E5E6 movss xmm1, dword ptr [0x0083ED84]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0007E5F1 jbe 0x0007E5F8
        W8(c.ebx, uint8_t(0x81u));  // 0007E5F3 mov byte ptr [ebx], 0x81
        goto loc_0007E60C;  // 0007E5F6 jmp 0x0007E60C
    }
    if (c.xmm[0].f[0] > F(0x83ED88u)) {  // 0007E5FF jbe 0x0007E606
        W8(c.ebx, uint8_t(0x7Fu));  // 0007E601 mov byte ptr [ebx], 0x7F
        goto loc_0007E60C;  // 0007E604 jmp 0x0007E60C
    }
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0007E606 cvttss2si edx, xmm0
    W8(c.ebx, uint8_t((c.edx & 0xFF)));  // 0007E60A mov byte ptr [ebx], dl
loc_0007E60C:
    c.ecx = R32(c.esp + 0x64u);  // 0007E60C mov ecx, [esp+0x64]
    c.edx = R32(c.esp + 0x58u);  // 0007E610 mov edx, [esp+0x58]
    c.ecx = c.ecx + 0x4u;  // 0007E614 add ecx, 0x04
    c.ebx = c.ebx + c.edx;  // 0007E617 add ebx, edx
    c.eax = c.eax - 1u;  // 0007E619 dec eax
    ua = c.eax;
    W32(c.esp + 0x64u, c.ecx);  // 0007E61A mov [esp+0x64], ecx
    if (ua != 0) goto loc_0007E5D2;  // 0007E61E jnz 0x0007E5D2
loc_0007E620:
    c.eax = uint32_t(R8(c.esp + 0x50u));  // 0007E620 movzx eax, byte ptr [esp+0x50]
    c.ebx = R32(c.esi);  // 0007E625 mov ebx, [esi]
    c.ebx = c.ebx + c.eax;  // 0007E627 add ebx, eax
    W32(c.esi, c.ebx);  // 0007E629 mov [esi], ebx
    c.eax = c.ebx;  // 0007E62B mov eax, ebx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0007E62D mov cl, byte ptr [eax]
    c.edx = c.ebx;  // 0007E62F mov edx, ebx
    c.ebx = R32(c.esp + 0x4Cu);  // 0007E631 mov ebx, [esp+0x4C]
    c.edx = c.edx + 1u;  // 0007E635 inc edx
    W32(c.esi, c.edx);  // 0007E636 mov [esi], edx
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 0007E638 movss xmm0, dword ptr [edi+0x04]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0007E63D movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 0007E643 movss xmm0, dword ptr [edi+0x08]
    c.eax = c.edx;  // 0007E648 mov eax, edx
    c.edx = R32(c.esp + 0x60u);  // 0007E64A mov edx, [esp+0x60]
    Push(c, c.ecx);  // 0007E64E push ecx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0007E64F movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.edx));  // 0007E655 movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 0007E659 mulss xmm0, [edi]
    W32(c.esp, c.xmm[0].u[0]);  // 0007E65D movss [esp], xmm0
    Push(c, c.ebp);  // 0007E662 push ebp
    Push(c, 0x4u);  // 0007E663 push 0x04
    W8(c.esp + 0x5Cu, uint8_t((c.ecx & 0xFF)));  // 0007E665 mov byte ptr [esp+0x5C], cl
    Push(c, 0x906820u);  // 0007E669 push 0x906820
    c.ecx = c.esp + 0x38u;  // 0007E66E lea ecx, [esp+0x38]
    W32(c.esp + 0x38u, c.eax);  // 0007E672 mov [esp+0x38], eax
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 0007E676 mov byte ptr [esp+0x3C], 0x00
    W8(c.esp + 0x3Du, uint8_t(0xFFu));  // 0007E67B mov byte ptr [esp+0x3D], 0xFF
    W16(c.esp + 0x3Eu, uint16_t(0x0u));  // 0007E680 mov word ptr [esp+0x3E], 0x00
    c.ebx = c.ebx + 1u;  // 0007E687 inc ebx
    W32(c.esp + 0x74u, 0x906820u);  // 0007E688 mov dword ptr [esp+0x74], 0x906820
    CallAt(c, 0x0007CB10, 0x0007E695);  // 0007E690 call 0x0007CB10
    if (c.ebp == 0) goto loc_0007E6EE;  // 0007E697 jz 0x0007E6EE
    c.eax = c.ebp;  // 0007E699 mov eax, ebp
    goto loc_0007E6A0;  // 0007E69B jmp 0x0007E6A0
loc_0007E6A0:
    c.ecx = R32(c.esp + 0x64u);  // 0007E6A0 mov ecx, [esp+0x64]
    LoadSS(c, 0, R32(c.ecx));  // 0007E6A4 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x54u));  // 0007E6A8 addss xmm0, [esp+0x54]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 0007E6AE mulss xmm0, [esp+0x14]
    LoadSS(c, 1, R32(0x83ED84u));  // 0007E6B4 movss xmm1, dword ptr [0x0083ED84]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0007E6BF jbe 0x0007E6C6
        W8(c.ebx, uint8_t(0x81u));  // 0007E6C1 mov byte ptr [ebx], 0x81
        goto loc_0007E6DA;  // 0007E6C4 jmp 0x0007E6DA
    }
    if (c.xmm[0].f[0] > F(0x83ED88u)) {  // 0007E6CD jbe 0x0007E6D4
        W8(c.ebx, uint8_t(0x7Fu));  // 0007E6CF mov byte ptr [ebx], 0x7F
        goto loc_0007E6DA;  // 0007E6D2 jmp 0x0007E6DA
    }
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0007E6D4 cvttss2si edx, xmm0
    W8(c.ebx, uint8_t((c.edx & 0xFF)));  // 0007E6D8 mov byte ptr [ebx], dl
loc_0007E6DA:
    c.ecx = R32(c.esp + 0x64u);  // 0007E6DA mov ecx, [esp+0x64]
    c.edx = R32(c.esp + 0x58u);  // 0007E6DE mov edx, [esp+0x58]
    c.ecx = c.ecx + 0x4u;  // 0007E6E2 add ecx, 0x04
    c.ebx = c.ebx + c.edx;  // 0007E6E5 add ebx, edx
    c.eax = c.eax - 1u;  // 0007E6E7 dec eax
    ua = c.eax;
    W32(c.esp + 0x64u, c.ecx);  // 0007E6E8 mov [esp+0x64], ecx
    if (ua != 0) goto loc_0007E6A0;  // 0007E6EC jnz 0x0007E6A0
loc_0007E6EE:
    c.eax = uint32_t(R8(c.esp + 0x50u));  // 0007E6EE movzx eax, byte ptr [esp+0x50]
    c.edx = R32(c.esi);  // 0007E6F3 mov edx, [esi]
    c.ebx = R32(c.esp + 0x4Cu);  // 0007E6F5 mov ebx, [esp+0x4C]
    c.edx = c.edx + c.eax;  // 0007E6F9 add edx, eax
    W32(c.esi, c.edx);  // 0007E6FB mov [esi], edx
    c.eax = c.edx;  // 0007E6FD mov eax, edx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0007E6FF mov cl, byte ptr [eax]
    W8(c.esp + 0x50u, uint8_t((c.ecx & 0xFF)));  // 0007E701 mov byte ptr [esp+0x50], cl
    c.ecx = c.edx;  // 0007E705 mov ecx, edx
    c.edx = R32(c.esp + 0x60u);  // 0007E707 mov edx, [esp+0x60]
    c.ecx = c.ecx + 1u;  // 0007E70B inc ecx
    W32(c.esi, c.ecx);  // 0007E70C mov [esi], ecx
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 0007E70E movss xmm0, dword ptr [edi+0x04]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0007E713 movss [esp+0x64], xmm0
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 0007E719 movss xmm0, dword ptr [edi+0x08]
    Push(c, c.ecx);  // 0007E71E push ecx
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0007E71F movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(c.edx));  // 0007E725 movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 0007E729 mulss xmm0, [edi]
    W32(c.esp, c.xmm[0].u[0]);  // 0007E72D movss [esp], xmm0
    Push(c, c.ebp);  // 0007E732 push ebp
    c.edi = 0x4u;  // 0007E733 mov edi, 0x04
    c.eax = c.ecx;  // 0007E738 mov eax, ecx
    Push(c, c.edi);  // 0007E73A push edi
    Push(c, 0x906820u);  // 0007E73B push 0x906820
    c.ecx = c.esp + 0x48u;  // 0007E740 lea ecx, [esp+0x48]
    W32(c.esp + 0x48u, c.eax);  // 0007E744 mov [esp+0x48], eax
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 0007E748 mov byte ptr [esp+0x4C], 0x00
    W8(c.esp + 0x4Du, uint8_t(0xFFu));  // 0007E74D mov byte ptr [esp+0x4D], 0xFF
    W16(c.esp + 0x4Eu, uint16_t(0x0u));  // 0007E752 mov word ptr [esp+0x4E], 0x00
    c.ebx = c.ebx + 0x2u;  // 0007E759 add ebx, 0x02
    W32(c.esp + 0x5Cu, 0x906820u);  // 0007E75C mov dword ptr [esp+0x5C], 0x906820
    CallAt(c, 0x0007CB10, 0x0007E769);  // 0007E764 call 0x0007CB10
    if (c.ebp == 0) goto loc_0007E7D0;  // 0007E76B jz 0x0007E7D0
    // 0007E76D lea ecx, [ecx] (filler)
loc_0007E770:
    c.eax = R32(c.esp + 0x4Cu);  // 0007E770 mov eax, [esp+0x4C]
    LoadSS(c, 0, R32(c.eax));  // 0007E774 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x64u));  // 0007E778 addss xmm0, [esp+0x64]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x54u));  // 0007E77E mulss xmm0, [esp+0x54]
    LoadSS(c, 1, R32(0x83ED84u));  // 0007E784 movss xmm1, dword ptr [0x0083ED84]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0007E78F jbe 0x0007E796
        W8(c.ebx, uint8_t(0x81u));  // 0007E791 mov byte ptr [ebx], 0x81
        goto loc_0007E7AA;  // 0007E794 jmp 0x0007E7AA
    }
    if (c.xmm[0].f[0] > F(0x83ED88u)) {  // 0007E79D jbe 0x0007E7A4
        W8(c.ebx, uint8_t(0x7Fu));  // 0007E79F mov byte ptr [ebx], 0x7F
        goto loc_0007E7AA;  // 0007E7A2 jmp 0x0007E7AA
    }
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0007E7A4 cvttss2si ecx, xmm0
    W8(c.ebx, uint8_t((c.ecx & 0xFF)));  // 0007E7A8 mov byte ptr [ebx], cl
loc_0007E7AA:
    c.edx = R32(c.esp + 0x4Cu);  // 0007E7AA mov edx, [esp+0x4C]
    c.ecx = R32(c.esp + 0x58u);  // 0007E7AE mov ecx, [esp+0x58]
    c.edx = c.edx + c.edi;  // 0007E7B2 add edx, edi
    c.ebx = c.ebx + c.ecx;  // 0007E7B4 add ebx, ecx
    c.ebp = c.ebp - 1u;  // 0007E7B6 dec ebp
    ua = c.ebp;
    W32(c.esp + 0x4Cu, c.edx);  // 0007E7B7 mov [esp+0x4C], edx
    if (ua != 0) goto loc_0007E770;  // 0007E7BB jnz 0x0007E770
    c.edx = uint32_t(R8(c.esp + 0x50u));  // 0007E7BD movzx edx, byte ptr [esp+0x50]
    c.eax = R32(c.esi);  // 0007E7C2 mov eax, [esi]
    c.edi = Pop(c);  // 0007E7C4 pop edi
    c.eax = c.eax + c.edx;  // 0007E7C5 add eax, edx
    W32(c.esi, c.eax);  // 0007E7C7 mov [esi], eax
    c.esi = Pop(c);  // 0007E7C9 pop esi
    c.ebp = Pop(c);  // 0007E7CA pop ebp
    c.ebx = Pop(c);  // 0007E7CB pop ebx
    c.esp = c.esp + 0x38u;  // 0007E7CC add esp, 0x38
    return Ret(c);  // 0007E7CF ret
loc_0007E7D0:
    c.eax = uint32_t(R8(c.esp + 0x50u));  // 0007E7D0 movzx eax, byte ptr [esp+0x50]
    c.ecx = R32(c.esi);  // 0007E7D5 mov ecx, [esi]
    c.edi = Pop(c);  // 0007E7D7 pop edi
    c.ecx = c.ecx + c.eax;  // 0007E7D8 add ecx, eax
    W32(c.esi, c.ecx);  // 0007E7DA mov [esi], ecx
    c.esi = Pop(c);  // 0007E7DC pop esi
    c.ebp = Pop(c);  // 0007E7DD pop ebp
    c.ebx = Pop(c);  // 0007E7DE pop ebx
    c.esp = c.esp + 0x38u;  // 0007E7DF add esp, 0x38
    return Ret(c);  // 0007E7E2 ret
}

// NAL_PackedEntropyFloat_Evaluate (0007E8A0)
// NAL_Packed8/16EntropyFloat3/4_Evaluate (stdcall: context, pose, &cursor, defaults, offsets; `esp` the entry esp):
// the cursor aligned to `align` (1: not at all), the static streams aligned (B + 4, its first float the block
// scale; stream A's start kept); for each channel with an offset (>= 0) the cached value at the cursor (active:
// `decoder` (pose + offset, cursor, A's start, block scale, A, B), the cursor on by `step`) or the `size`-byte
// default at that offset copied to the pose at it; an active channel without one only moves the cursor; stream A 12
// per channel. The channel index (+ 1 after each) in the context's argument slot. The group
void NAL_PackedEntropyFloat_Evaluate(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 0007E8A0 sub esp, 0x10
    Push(c, c.ebx);  // 0007E8A3 push ebx
    Push(c, c.esi);  // 0007E8A4 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 0007E8A5 mov esi, [esp+0x1C]
    c.ecx = R32(c.esi + 0xCu);  // 0007E8A9 mov ecx, [esi+0x0C]
    c.eax = R32(c.ecx);  // 0007E8AC mov eax, [ecx]
    c.ebx = R32(c.esi + 0x8u);  // 0007E8AE mov ebx, [esi+0x08]
    c.eax = c.eax + 0x3u;  // 0007E8B1 add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007E8B4 and eax, 0xFFFFFFFC
    W32(c.ecx, c.eax);  // 0007E8B7 mov [ecx], eax
    c.edx = R32(c.ebx);  // 0007E8B9 mov edx, [ebx]
    W32(c.esp + 0xCu, c.eax);  // 0007E8BB mov [esp+0x0C], eax
    c.eax = c.eax + 0x4u;  // 0007E8BF add eax, 0x04
    W32(c.ecx, c.eax);  // 0007E8C2 mov [ecx], eax
    c.eax = R32(c.ebx);  // 0007E8C4 mov eax, [ebx]
    c.eax = c.eax + 0x3u;  // 0007E8C6 add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007E8C9 and eax, 0xFFFFFFFC
    W32(c.ebx, c.eax);  // 0007E8CC mov [ebx], eax
    c.eax = R32(c.esi + 0x4u);  // 0007E8CE mov eax, [esi+0x04]
    W32(c.esp + 0x8u, c.ecx);  // 0007E8D1 mov [esp+0x08], ecx
    c.ecx = R32(c.eax + 0x28u);  // 0007E8D5 mov ecx, [eax+0x28]
    W32(c.esp + 0x10u, c.edx);  // 0007E8D8 mov [esp+0x10], edx
    c.edx = 0u;  // 0007E8DC xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x1Cu, c.edx);  // 0007E8E0 mov [esp+0x1C], edx
    if (int32_t(ua) <= 0) goto loc_0007E9BA;  // 0007E8E4 jle 0x0007E9BA
    Push(c, c.ebp);  // 0007E8EA push ebp
    c.ebp = R32(c.esp + 0x28u);  // 0007E8EB mov ebp, [esp+0x28]
    Push(c, c.edi);  // 0007E8EF push edi
loc_0007E8F0:
    c.ecx = R32(c.eax + 0x24u);  // 0007E8F0 mov ecx, [eax+0x24]
    c.edi = R32(c.esp + 0x34u);  // 0007E8F3 mov edi, [esp+0x34]
    c.ecx = c.ecx + c.edx;  // 0007E8F7 add ecx, edx
    if (int32_t(R32(c.edi + c.ecx * 4)) >= int32_t(0x0u)) {  // 0007E8FD jl 0x0007E977
        c.eax = R32(c.esi + 0x4u);  // 0007E8FF mov eax, [esi+0x04]
        c.ecx = R32(c.eax + 0x24u);  // 0007E902 mov ecx, [eax+0x24]
        c.ecx = c.ecx + c.edx;  // 0007E905 add ecx, edx
        c.eax = R32(c.edi + c.ecx * 4);  // 0007E907 mov eax, [edi+ecx*4]
        c.edx = R32(c.esp + 0x30u);  // 0007E90A mov edx, [esp+0x30]
        c.edx = c.edx + c.eax;  // 0007E90E add edx, eax
        W32(c.esp + 0x1Cu, c.edx);  // 0007E910 mov [esp+0x1C], edx
        c.edx = R32(c.esp + 0x28u);  // 0007E914 mov edx, [esp+0x28]
        c.edi = c.eax + c.edx * 1;  // 0007E918 lea edi, [eax+edx*1]
        c.eax = c.ecx;  // 0007E91B mov eax, ecx
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007E91D cdq
        c.edx = c.edx & 0x1Fu;  // 0007E91E and edx, 0x1F
        c.eax = c.eax + c.edx;  // 0007E921 add eax, edx
        c.edx = R32(c.esi);  // 0007E923 mov edx, [esi]
        c.edx = R32(c.edx + 0x54u);  // 0007E925 mov edx, [edx+0x54]
        c.ecx = c.ecx & 0x1Fu;  // 0007E928 and ecx, 0x1F
        c.ebp = 0x1u;  // 0007E92B mov ebp, 0x01
        c.ebp = c.ebp << (c.ecx & 31);  // 0007E930 shl ebp, cl
        c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007E932 sar eax, 0x05
        ua = R32(c.edx + c.eax * 4); ub = c.ebp;
        c.ebp = R32(c.esp + 0x2Cu);  // 0007E938 mov ebp, [esp+0x2C]
        if ((ua & ub) != 0) {  // 0007E93C jz 0x0007E961
            c.eax = R32(c.esp + 0x10u);  // 0007E93E mov eax, [esp+0x10]
            c.ecx = R32(c.eax);  // 0007E942 mov ecx, [eax]
            c.edx = R32(c.ebx);  // 0007E944 mov edx, [ebx]
            c.eax = R32(c.esp + 0x14u);  // 0007E946 mov eax, [esp+0x14]
            Push(c, c.ecx);  // 0007E94A push ecx
            c.ecx = R32(c.esp + 0x1Cu);  // 0007E94B mov ecx, [esp+0x1C]
            Push(c, c.edx);  // 0007E94F push edx
            c.edx = R32(c.ebp);  // 0007E950 mov edx, [ebp]
            Push(c, c.eax);  // 0007E953 push eax
            Push(c, c.ecx);  // 0007E954 push ecx
            Push(c, c.edx);  // 0007E955 push edx
            Push(c, c.edi);  // 0007E956 push edi
            CallAt(c, 0x0007E9D0, 0x0007E95C);  // 0007E957 call 0x0007E9D0
            c.esp = c.esp + 0x18u;  // 0007E95C add esp, 0x18
            goto loc_0007E996;  // 0007E95F jmp 0x0007E996
        }
        c.eax = R32(c.esp + 0x1Cu);  // 0007E961 mov eax, [esp+0x1C]
        c.ecx = R32(c.eax);  // 0007E965 mov ecx, [eax]
        W32(c.edi, c.ecx);  // 0007E967 mov [edi], ecx
        c.edx = R32(c.eax + 0x4u);  // 0007E969 mov edx, [eax+0x04]
        W32(c.edi + 0x4u, c.edx);  // 0007E96C mov [edi+0x04], edx
        c.eax = R32(c.eax + 0x8u);  // 0007E96F mov eax, [eax+0x08]
        W32(c.edi + 0x8u, c.eax);  // 0007E972 mov [edi+0x08], eax
        goto loc_0007E99A;  // 0007E975 jmp 0x0007E99A
    }
    c.eax = c.ecx;  // 0007E977 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007E979 cdq
    c.edx = c.edx & 0x1Fu;  // 0007E97A and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007E97D add eax, edx
    c.edx = R32(c.esi);  // 0007E97F mov edx, [esi]
    c.edx = R32(c.edx + 0x54u);  // 0007E981 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007E984 and ecx, 0x1F
    c.edi = 0x1u;  // 0007E987 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 0007E98C shl edi, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007E98E sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.edi) == 0) goto loc_0007E99A;  // 0007E994 jz 0x0007E99A
loc_0007E996:
    W32(c.ebp, R32(c.ebp) + 0x3u);  // 0007E996 add dword ptr [ebp], 0x03
loc_0007E99A:
    c.eax = R32(c.ebx);  // 0007E99A mov eax, [ebx]
    c.edx = R32(c.esp + 0x24u);  // 0007E99C mov edx, [esp+0x24]
    c.eax = c.eax + 0xCu;  // 0007E9A0 add eax, 0x0C
    W32(c.ebx, c.eax);  // 0007E9A3 mov [ebx], eax
    c.eax = R32(c.esi + 0x4u);  // 0007E9A5 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007E9A8 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 0007E9AB inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x24u, c.edx);  // 0007E9AE mov [esp+0x24], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0007E8F0;  // 0007E9B2 jl 0x0007E8F0
    c.edi = Pop(c);  // 0007E9B8 pop edi
    c.ebp = Pop(c);  // 0007E9B9 pop ebp
loc_0007E9BA:
    c.esi = Pop(c);  // 0007E9BA pop esi
    c.ebx = Pop(c);  // 0007E9BB pop ebx
    c.esp = c.esp + 0x10u;  // 0007E9BC add esp, 0x10
    return Ret(c, 0x14);  // 0007E9BF ret 0x14
}

// NAL_Packed8_DequantizeFloat3 (0007E9D0)
// NAL_Packed8_DequantizeFloat3 / NAL_Packed16_DequantizeFloat3: three signed bytes (or shorts) times the scale plus
// the bias (the parameters' +8 and +4) into out; xmm0-xmm7 as the game leaves them
void NAL_Packed8_DequantizeFloat3(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0007E9D0 sub esp, 0x0C
    c.ecx = R32(c.esp + 0x14u);  // 0007E9D3 mov ecx, [esp+0x14]
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx)))));  // 0007E9D7 movsx edx, byte ptr [ecx]
    c.eax = R32(c.esp + 0x20u);  // 0007E9DA mov eax, [esp+0x20]
    LoadSS(c, 3, R32(c.eax + 0x8u));  // 0007E9DE movss xmm3, dword ptr [eax+0x08]
    LoadSS(c, 4, R32(c.eax + 0x4u));  // 0007E9E3 movss xmm4, dword ptr [eax+0x04]
    c.xmm[7].f[0] = float(int32_t(c.edx));  // 0007E9E8 cvtsi2ss xmm7, edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + 0x1u)))));  // 0007E9EC movsx edx, byte ptr [ecx+0x01]
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + 0x2u)))));  // 0007E9F0 movsx ecx, byte ptr [ecx+0x02]
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 0007E9F4 cvtsi2ss xmm1, edx
    c.edx = R32(c.esp + 0x10u);  // 0007E9F8 mov edx, [esp+0x10]
    c.xmm[0] = c.xmm[3];  // 0007E9FC movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 0007E9FF mulss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0007EA03 addss xmm0, xmm4
    c.xmm[5] = c.xmm[4];  // 0007EA07 movaps xmm5, xmm4
    c.xmm[2].f[0] = float(int32_t(c.ecx));  // 0007EA0A cvtsi2ss xmm2, ecx
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0007EA0E mulss xmm1, xmm3
    W32(c.esp, c.xmm[0].u[0]);  // 0007EA12 movss [esp], xmm0
    c.eax = R32(c.esp);  // 0007EA17 mov eax, [esp]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 0007EA1A addss xmm1, xmm5
    W32(c.edx, c.eax);  // 0007EA1E mov [edx], eax
    c.xmm[6] = c.xmm[4];  // 0007EA20 movaps xmm6, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0007EA23 mulss xmm2, xmm3
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 0007EA27 movss [esp+0x04], xmm1
    c.ecx = R32(c.esp + 0x4u);  // 0007EA2D mov ecx, [esp+0x04]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 0007EA31 addss xmm2, xmm6
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 0007EA35 movss [esp+0x08], xmm2
    c.eax = R32(c.esp + 0x8u);  // 0007EA3B mov eax, [esp+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 0007EA3F mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 0007EA42 mov [edx+0x08], eax
    c.esp = c.esp + 0xCu;  // 0007EA45 add esp, 0x0C
    return Ret(c);  // 0007EA48 ret
}

// NAL_Entropy_BeginBlock_0007EA70 (0007EA70)
// the entropy BeginBlock slots: the readers' cursor aligned to 4, the static streams aligned (B + 4); per active
// channel the reader set at the readers' cursor set up at the stream (NAL_Entropy_InitReaders, `n` readers) and
// the cursor on by n * 0x10; stream A `a_step` per channel. The channel index in the readers' argument slot. The group
void NAL_Entropy_BeginBlock_0007EA70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 0007EA70 sub esp, 0x08
    Push(c, c.ebx);  // 0007EA73 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 0007EA74 mov ebx, [esp+0x14]
    c.ecx = R32(c.ebx);  // 0007EA78 mov ecx, [ebx]
    c.ecx = c.ecx + 0x3u;  // 0007EA7A add ecx, 0x03
    Push(c, c.ebp);  // 0007EA7D push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0007EA7E mov ebp, [esp+0x14]
    c.eax = R32(c.ebp + 0xCu);  // 0007EA82 mov eax, [ebp+0x0C]
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007EA85 and ecx, 0xFFFFFFFC
    Push(c, c.esi);  // 0007EA88 push esi
    c.esi = R32(c.ebp + 0x8u);  // 0007EA89 mov esi, [ebp+0x08]
    W32(c.ebx, c.ecx);  // 0007EA8C mov [ebx], ecx
    Push(c, c.edi);  // 0007EA8E push edi
    c.edi = R32(c.eax);  // 0007EA8F mov edi, [eax]
    c.edi = c.edi + 0x3u;  // 0007EA91 add edi, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 0007EA94 and edi, 0xFFFFFFFC
    W32(c.eax, c.edi);  // 0007EA97 mov [eax], edi
    c.edx = R32(c.esi);  // 0007EA99 mov edx, [esi]
    W32(c.esp + 0x14u, c.edx);  // 0007EA9B mov [esp+0x14], edx
    c.ecx = c.edi + 0x4u;  // 0007EA9F lea ecx, [edi+0x04]
    W32(c.eax, c.ecx);  // 0007EAA2 mov [eax], ecx
    c.edx = R32(c.esi);  // 0007EAA4 mov edx, [esi]
    c.edx = c.edx + 0x3u;  // 0007EAA6 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0007EAA9 and edx, 0xFFFFFFFC
    W32(c.esi, c.edx);  // 0007EAAC mov [esi], edx
    W32(c.esp + 0x10u, c.eax);  // 0007EAAE mov [esp+0x10], eax
    c.eax = R32(c.ebp + 0x4u);  // 0007EAB2 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007EAB5 mov ecx, [eax+0x28]
    c.edx = 0u;  // 0007EAB8 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x20u, c.edx);  // 0007EABC mov [esp+0x20], edx
    if (int32_t(ua) <= 0) goto loc_0007EB31;  // 0007EAC0 jle 0x0007EB31
loc_0007EAC2:
    c.ecx = R32(c.eax + 0x24u);  // 0007EAC2 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 0007EAC5 add ecx, edx
    c.eax = c.ecx;  // 0007EAC7 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007EAC9 cdq
    c.edx = c.edx & 0x1Fu;  // 0007EACA and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007EACD add eax, edx
    c.edx = R32(c.ebp);  // 0007EACF mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 0007EAD2 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007EAD5 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007EAD8 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007EADD shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007EADF sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007EAE5 jz 0x0007EB13
        c.eax = R32(c.esp + 0x10u);  // 0007EAE7 mov eax, [esp+0x10]
        c.ecx = R32(c.eax);  // 0007EAEB mov ecx, [eax]
        c.edx = R32(c.esi);  // 0007EAED mov edx, [esi]
        c.eax = R32(c.esp + 0x14u);  // 0007EAEF mov eax, [esp+0x14]
        Push(c, c.ecx);  // 0007EAF3 push ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 0007EAF4 mov ecx, [esp+0x2C]
        Push(c, c.edx);  // 0007EAF8 push edx
        c.edx = R32(c.esp + 0x2Cu);  // 0007EAF9 mov edx, [esp+0x2C]
        Push(c, c.edi);  // 0007EAFD push edi
        Push(c, c.eax);  // 0007EAFE push eax
        c.eax = R32(c.ebx);  // 0007EAFF mov eax, [ebx]
        Push(c, c.ecx);  // 0007EB01 push ecx
        Push(c, c.edx);  // 0007EB02 push edx
        Push(c, c.eax);  // 0007EB03 push eax
        CallAt(c, 0x0007EB40, 0x0007EB09);  // 0007EB04 call 0x0007EB40
        c.eax = R32(c.ebx);  // 0007EB09 mov eax, [ebx]
        c.esp = c.esp + 0x1Cu;  // 0007EB0B add esp, 0x1C
        c.eax = c.eax + 0x30u;  // 0007EB0E add eax, 0x30
        W32(c.ebx, c.eax);  // 0007EB11 mov [ebx], eax
    }
    c.eax = R32(c.esi);  // 0007EB13 mov eax, [esi]
    c.ebp = R32(c.esp + 0x1Cu);  // 0007EB15 mov ebp, [esp+0x1C]
    c.edx = R32(c.esp + 0x20u);  // 0007EB19 mov edx, [esp+0x20]
    c.eax = c.eax + 0xCu;  // 0007EB1D add eax, 0x0C
    W32(c.esi, c.eax);  // 0007EB20 mov [esi], eax
    c.eax = R32(c.ebp + 0x4u);  // 0007EB22 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007EB25 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 0007EB28 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x20u, c.edx);  // 0007EB2B mov [esp+0x20], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0007EAC2;  // 0007EB2F jl 0x0007EAC2
loc_0007EB31:
    c.edi = Pop(c);  // 0007EB31 pop edi
    c.esi = Pop(c);  // 0007EB32 pop esi
    c.ebp = Pop(c);  // 0007EB33 pop ebp
    c.ebx = Pop(c);  // 0007EB34 pop ebx
    c.esp = c.esp + 0x8u;  // 0007EB35 add esp, 0x08
    return Ret(c, 0x10);  // 0007EB38 ret 0x10
}

// NAL_Entropy_InitReaders (0007EB40)
// NAL_EntropyFloat3_InitReaders / NAL_EntropyFloat4_InitReaders: `n` entropy readers (0x10 apart) set up at the
// stream's byte-length-prefixed component streams (each reader {data, 0, 0xff, run 0}; only a null address
// skipped); the four-reader one keeps the second and third lengths in the low byte of `length_slot`. The stream's
// slot
void NAL_Entropy_InitReaders(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x8u);  // 0007EB40 mov eax, [esp+0x08]
    c.ecx = R32(c.eax);  // 0007EB44 mov ecx, [eax]
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 0007EB46 mov dl, byte ptr [ecx]
    c.ecx = c.ecx + 1u;  // 0007EB48 inc ecx
    Push(c, c.esi);  // 0007EB49 push esi
    W32(c.eax, c.ecx);  // 0007EB4A mov [eax], ecx
    c.esi = c.ecx;  // 0007EB4C mov esi, ecx
    c.ecx = R32(c.esp + 0x8u);  // 0007EB4E mov ecx, [esp+0x08]
    if (c.ecx != 0) {  // 0007EB54 jz 0x0007EB66
        W32(c.ecx, c.esi);  // 0007EB56 mov [ecx], esi
        W8(c.ecx + 0x4u, uint8_t(0x0u));  // 0007EB58 mov byte ptr [ecx+0x04], 0x00
        W8(c.ecx + 0x5u, uint8_t(0xFFu));  // 0007EB5C mov byte ptr [ecx+0x05], 0xFF
        W16(c.ecx + 0x6u, uint16_t(0x0u));  // 0007EB60 mov word ptr [ecx+0x06], 0x00
    }
    c.esi = R32(c.eax);  // 0007EB66 mov esi, [eax]
    c.edx = (c.edx & 0xFF);  // 0007EB68 movzx edx, dl
    c.esi = c.esi + c.edx;  // 0007EB6B add esi, edx
    c.edx = c.esi;  // 0007EB6D mov edx, esi
    c.edx = c.edx + 1u;  // 0007EB6F inc edx
    W32(c.eax, c.esi);  // 0007EB70 mov [eax], esi
    Push(c, c.ebx);  // 0007EB72 push ebx
    SetLow8(c.ebx, uint32_t(R8(c.esi)));  // 0007EB73 mov bl, byte ptr [esi]
    W32(c.eax, c.edx);  // 0007EB75 mov [eax], edx
    c.esi = c.edx;  // 0007EB77 mov esi, edx
    c.edx = c.ecx + 0x10u;  // 0007EB79 lea edx, [ecx+0x10]
    if (c.edx != 0) {  // 0007EB7E jz 0x0007EB90
        W32(c.edx, c.esi);  // 0007EB80 mov [edx], esi
        W8(c.edx + 0x4u, uint8_t(0x0u));  // 0007EB82 mov byte ptr [edx+0x04], 0x00
        W8(c.edx + 0x5u, uint8_t(0xFFu));  // 0007EB86 mov byte ptr [edx+0x05], 0xFF
        W16(c.edx + 0x6u, uint16_t(0x0u));  // 0007EB8A mov word ptr [edx+0x06], 0x00
    }
    c.edx = (c.ebx & 0xFF);  // 0007EB90 movzx edx, bl
    c.ebx = R32(c.eax);  // 0007EB93 mov ebx, [eax]
    c.ebx = c.ebx + c.edx;  // 0007EB95 add ebx, edx
    c.esi = c.ebx;  // 0007EB97 mov esi, ebx
    W32(c.eax, c.ebx);  // 0007EB99 mov [eax], ebx
    SetLow8(c.edx, uint32_t(R8(c.esi)));  // 0007EB9B mov dl, byte ptr [esi]
    c.esi = c.esi + 1u;  // 0007EB9D inc esi
    c.ecx = c.ecx + 0x20u;  // 0007EB9E add ecx, 0x20
    ua = c.ecx;
    W32(c.eax, c.esi);  // 0007EBA1 mov [eax], esi
    c.ebx = Pop(c);  // 0007EBA3 pop ebx
    if (ua != 0) {  // 0007EBA4 jz 0x0007EBBD
        W32(c.ecx, c.esi);  // 0007EBA6 mov [ecx], esi
        W8(c.ecx + 0x4u, uint8_t(0x0u));  // 0007EBA8 mov byte ptr [ecx+0x04], 0x00
        W8(c.ecx + 0x5u, uint8_t(0xFFu));  // 0007EBAC mov byte ptr [ecx+0x05], 0xFF
        W16(c.ecx + 0x6u, uint16_t(0x0u));  // 0007EBB0 mov word ptr [ecx+0x06], 0x00
        c.ecx = (c.edx & 0xFF);  // 0007EBB6 movzx ecx, dl
        W32(c.eax, R32(c.eax) + c.ecx);  // 0007EBB9 add [eax], ecx
        c.esi = Pop(c);  // 0007EBBB pop esi
        return Ret(c);  // 0007EBBC ret
    }
    c.ecx = R32(c.eax);  // 0007EBBD mov ecx, [eax]
    c.edx = (c.edx & 0xFF);  // 0007EBBF movzx edx, dl
    c.ecx = c.ecx + c.edx;  // 0007EBC2 add ecx, edx
    W32(c.eax, c.ecx);  // 0007EBC4 mov [eax], ecx
    c.esi = Pop(c);  // 0007EBC6 pop esi
    return Ret(c);  // 0007EBC7 ret
}

// NAL_PackedEntropyFloat_DecodeChannelFrames_0007ECD0 (0007ECD0)
// NAL_Packed8/16EntropyFloat3/4_DecodeChannelFrames (cdecl: readers, out, buffer, -, count, stride, -, &block scale,
// ranges, -; `esp` the entry esp): per component k (`n` of them) count floats decoded to the buffer by the k-th
// entropy reader (NAL_EntropyReader_DecodeFloats, 4 apart, scale *block scale * ranges[0]), each then
// (v + ranges[1]) * ranges[2] clamped to the `wide` (int16) or int8 range and truncated to out + k (+ 2k), `stride`
// apart. The original keeps ranges[1], ranges[2] and the buffer cursor in its buffer, count and ranges argument
// slots; those writes are reproduced. eax as the game leaves it (the last decoder's)
void NAL_PackedEntropyFloat_DecodeChannelFrames_0007ECD0(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 0007ECD0 sub esp, 0x08
    c.eax = R32(c.esp + 0x28u);  // 0007ECD3 mov eax, [esp+0x28]
    Push(c, c.ebx);  // 0007ECD7 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 0007ECD8 mov ebx, [esp+0x18]
    Push(c, c.ebp);  // 0007ECDC push ebp
    c.ebp = R32(c.esp + 0x18u);  // 0007ECDD mov ebp, [esp+0x18]
    Push(c, c.esi);  // 0007ECE1 push esi
    c.esi = R32(c.esp + 0x38u);  // 0007ECE2 mov esi, [esp+0x38]
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 0007ECE6 movss xmm0, dword ptr [esi+0x04]
    Push(c, c.edi);  // 0007ECEB push edi
    c.edi = R32(c.esp + 0x2Cu);  // 0007ECEC mov edi, [esp+0x2C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0007ECF0 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 0007ECF6 movss xmm0, dword ptr [esi+0x08]
    Push(c, c.ecx);  // 0007ECFB push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0007ECFC mov ecx, [esp+0x20]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0007ED00 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.eax));  // 0007ED06 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi));  // 0007ED0A mulss xmm0, [esi]
    W32(c.esp, c.xmm[0].u[0]);  // 0007ED0E movss [esp], xmm0
    Push(c, c.edi);  // 0007ED13 push edi
    Push(c, 0x4u);  // 0007ED14 push 0x04
    Push(c, c.ebx);  // 0007ED16 push ebx
    W32(c.esp + 0x4Cu, c.ebx);  // 0007ED17 mov [esp+0x4C], ebx
    CallAt(c, 0x0007CB10, 0x0007ED20);  // 0007ED1B call 0x0007CB10
    if (c.edi == 0) goto loc_0007ED86;  // 0007ED22 jz 0x0007ED86
    c.eax = c.edi;  // 0007ED24 mov eax, edi
    goto loc_0007ED30;  // 0007ED26 jmp 0x0007ED30
loc_0007ED30:
    c.ecx = R32(c.esp + 0x3Cu);  // 0007ED30 mov ecx, [esp+0x3C]
    LoadSS(c, 0, R32(c.ecx));  // 0007ED34 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 0007ED38 addss xmm0, [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 0007ED3E mulss xmm0, [esp+0x14]
    LoadSS(c, 1, R32(0x7C240Cu));  // 0007ED44 movss xmm1, dword ptr [0x007C240C]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0007ED4F jbe 0x0007ED59
        W16(c.ebp, uint16_t(0x8001u));  // 0007ED51 mov word ptr [ebp], 0x8001
        goto loc_0007ED72;  // 0007ED57 jmp 0x0007ED72
    }
    if (c.xmm[0].f[0] > F(0x83F258u)) {  // 0007ED60 jbe 0x0007ED6A
        W16(c.ebp, uint16_t(0x7FFFu));  // 0007ED62 mov word ptr [ebp], 0x7FFF
        goto loc_0007ED72;  // 0007ED68 jmp 0x0007ED72
    }
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0007ED6A cvttss2si edx, xmm0
    W16(c.ebp, uint16_t((c.edx & 0xFFFF)));  // 0007ED6E mov word ptr [ebp], dx
loc_0007ED72:
    c.ecx = R32(c.esp + 0x3Cu);  // 0007ED72 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x30u);  // 0007ED76 mov edx, [esp+0x30]
    c.ecx = c.ecx + 0x4u;  // 0007ED7A add ecx, 0x04
    c.ebp = c.ebp + c.edx;  // 0007ED7D add ebp, edx
    c.eax = c.eax - 1u;  // 0007ED7F dec eax
    ua = c.eax;
    W32(c.esp + 0x3Cu, c.ecx);  // 0007ED80 mov [esp+0x3C], ecx
    if (ua != 0) goto loc_0007ED30;  // 0007ED84 jnz 0x0007ED30
loc_0007ED86:
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 0007ED86 movss xmm0, dword ptr [esi+0x04]
    c.eax = R32(c.esp + 0x38u);  // 0007ED8B mov eax, [esp+0x38]
    c.ebp = R32(c.esp + 0x20u);  // 0007ED8F mov ebp, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0007ED93 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 0007ED99 movss xmm0, dword ptr [esi+0x08]
    Push(c, c.ecx);  // 0007ED9E push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0007ED9F mov ecx, [esp+0x20]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0007EDA3 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.eax));  // 0007EDA9 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi));  // 0007EDAD mulss xmm0, [esi]
    W32(c.esp, c.xmm[0].u[0]);  // 0007EDB1 movss [esp], xmm0
    Push(c, c.edi);  // 0007EDB6 push edi
    Push(c, 0x4u);  // 0007EDB7 push 0x04
    Push(c, c.ebx);  // 0007EDB9 push ebx
    c.ecx = c.ecx + 0x10u;  // 0007EDBA add ecx, 0x10
    c.ebp = c.ebp + 0x2u;  // 0007EDBD add ebp, 0x02
    W32(c.esp + 0x4Cu, c.ebx);  // 0007EDC0 mov [esp+0x4C], ebx
    CallAt(c, 0x0007CB10, 0x0007EDC9);  // 0007EDC4 call 0x0007CB10
    if (c.edi == 0) goto loc_0007EE26;  // 0007EDCB jz 0x0007EE26
    c.eax = c.edi;  // 0007EDCD mov eax, edi
loc_0007EDD0:
    c.ecx = R32(c.esp + 0x3Cu);  // 0007EDD0 mov ecx, [esp+0x3C]
    LoadSS(c, 0, R32(c.ecx));  // 0007EDD4 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 0007EDD8 addss xmm0, [esp+0x24]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 0007EDDE mulss xmm0, [esp+0x2C]
    LoadSS(c, 1, R32(0x7C240Cu));  // 0007EDE4 movss xmm1, dword ptr [0x007C240C]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0007EDEF jbe 0x0007EDF9
        W16(c.ebp, uint16_t(0x8001u));  // 0007EDF1 mov word ptr [ebp], 0x8001
        goto loc_0007EE12;  // 0007EDF7 jmp 0x0007EE12
    }
    if (c.xmm[0].f[0] > F(0x83F258u)) {  // 0007EE00 jbe 0x0007EE0A
        W16(c.ebp, uint16_t(0x7FFFu));  // 0007EE02 mov word ptr [ebp], 0x7FFF
        goto loc_0007EE12;  // 0007EE08 jmp 0x0007EE12
    }
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0007EE0A cvttss2si edx, xmm0
    W16(c.ebp, uint16_t((c.edx & 0xFFFF)));  // 0007EE0E mov word ptr [ebp], dx
loc_0007EE12:
    c.ecx = R32(c.esp + 0x3Cu);  // 0007EE12 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x30u);  // 0007EE16 mov edx, [esp+0x30]
    c.ecx = c.ecx + 0x4u;  // 0007EE1A add ecx, 0x04
    c.ebp = c.ebp + c.edx;  // 0007EE1D add ebp, edx
    c.eax = c.eax - 1u;  // 0007EE1F dec eax
    ua = c.eax;
    W32(c.esp + 0x3Cu, c.ecx);  // 0007EE20 mov [esp+0x3C], ecx
    if (ua != 0) goto loc_0007EDD0;  // 0007EE24 jnz 0x0007EDD0
loc_0007EE26:
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 0007EE26 movss xmm0, dword ptr [esi+0x04]
    c.eax = R32(c.esp + 0x38u);  // 0007EE2B mov eax, [esp+0x38]
    c.ebp = R32(c.esp + 0x20u);  // 0007EE2F mov ebp, [esp+0x20]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0007EE33 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 0007EE39 movss xmm0, dword ptr [esi+0x08]
    Push(c, c.ecx);  // 0007EE3E push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0007EE3F mov ecx, [esp+0x20]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0007EE43 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.eax));  // 0007EE49 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi));  // 0007EE4D mulss xmm0, [esi]
    W32(c.esp, c.xmm[0].u[0]);  // 0007EE51 movss [esp], xmm0
    Push(c, c.edi);  // 0007EE56 push edi
    Push(c, 0x4u);  // 0007EE57 push 0x04
    Push(c, c.ebx);  // 0007EE59 push ebx
    c.ecx = c.ecx + 0x20u;  // 0007EE5A add ecx, 0x20
    c.ebp = c.ebp + 0x4u;  // 0007EE5D add ebp, 0x04
    CallAt(c, 0x0007CB10, 0x0007EE65);  // 0007EE60 call 0x0007CB10
    if (c.edi == 0) goto loc_0007EEBA;  // 0007EE67 jz 0x0007EEBA
    // 0007EE69 lea esp, [esp] (filler)
loc_0007EE70:
    LoadSS(c, 0, R32(c.ebx));  // 0007EE70 movss xmm0, dword ptr [ebx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 0007EE74 addss xmm0, [esp+0x3C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 0007EE7A mulss xmm0, [esp+0x24]
    LoadSS(c, 1, R32(0x7C240Cu));  // 0007EE80 movss xmm1, dword ptr [0x007C240C]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0007EE8B jbe 0x0007EE95
        W16(c.ebp, uint16_t(0x8001u));  // 0007EE8D mov word ptr [ebp], 0x8001
        goto loc_0007EEAE;  // 0007EE93 jmp 0x0007EEAE
    }
    if (c.xmm[0].f[0] > F(0x83F258u)) {  // 0007EE9C jbe 0x0007EEA6
        W16(c.ebp, uint16_t(0x7FFFu));  // 0007EE9E mov word ptr [ebp], 0x7FFF
        goto loc_0007EEAE;  // 0007EEA4 jmp 0x0007EEAE
    }
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0007EEA6 cvttss2si ecx, xmm0
    W16(c.ebp, uint16_t((c.ecx & 0xFFFF)));  // 0007EEAA mov word ptr [ebp], cx
loc_0007EEAE:
    c.ecx = R32(c.esp + 0x30u);  // 0007EEAE mov ecx, [esp+0x30]
    c.ebx = c.ebx + 0x4u;  // 0007EEB2 add ebx, 0x04
    c.ebp = c.ebp + c.ecx;  // 0007EEB5 add ebp, ecx
    c.edi = c.edi - 1u;  // 0007EEB7 dec edi
    if (c.edi != 0) goto loc_0007EE70;  // 0007EEB8 jnz 0x0007EE70
loc_0007EEBA:
    c.edi = Pop(c);  // 0007EEBA pop edi
    c.esi = Pop(c);  // 0007EEBB pop esi
    c.ebp = Pop(c);  // 0007EEBC pop ebp
    c.ebx = Pop(c);  // 0007EEBD pop ebx
    c.esp = c.esp + 0x8u;  // 0007EEBE add esp, 0x08
    return Ret(c);  // 0007EEC1 ret
}

// NAL_PackedEntropyFloat_Evaluate_0007F310 (0007F310)
// NAL_Packed8/16EntropyFloat3/4_Evaluate (stdcall: context, pose, &cursor, defaults, offsets; `esp` the entry esp):
// the cursor aligned to `align` (1: not at all), the static streams aligned (B + 4, its first float the block
// scale; stream A's start kept); for each channel with an offset (>= 0) the cached value at the cursor (active:
// `decoder` (pose + offset, cursor, A's start, block scale, A, B), the cursor on by `step`) or the `size`-byte
// default at that offset copied to the pose at it; an active channel without one only moves the cursor; stream A 12
// per channel. The channel index (+ 1 after each) in the context's argument slot. The group
void NAL_PackedEntropyFloat_Evaluate_0007F310(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 0007F310 sub esp, 0x10
    Push(c, c.ebp);  // 0007F313 push ebp
    c.ebp = R32(c.esp + 0x20u);  // 0007F314 mov ebp, [esp+0x20]
    c.eax = R32(c.ebp);  // 0007F318 mov eax, [ebp]
    c.eax = c.eax + 1u;  // 0007F31B inc eax
    c.eax = c.eax & 0xFFFFFFFEu;  // 0007F31C and eax, 0xFFFFFFFE
    Push(c, c.esi);  // 0007F31F push esi
    c.esi = R32(c.esp + 0x1Cu);  // 0007F320 mov esi, [esp+0x1C]
    c.ecx = R32(c.esi + 0xCu);  // 0007F324 mov ecx, [esi+0x0C]
    Push(c, c.edi);  // 0007F327 push edi
    c.edi = R32(c.esi + 0x8u);  // 0007F328 mov edi, [esi+0x08]
    W32(c.ebp, c.eax);  // 0007F32B mov [ebp], eax
    c.eax = R32(c.ecx);  // 0007F32E mov eax, [ecx]
    c.eax = c.eax + 0x3u;  // 0007F330 add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007F333 and eax, 0xFFFFFFFC
    W32(c.ecx, c.eax);  // 0007F336 mov [ecx], eax
    c.edx = R32(c.edi);  // 0007F338 mov edx, [edi]
    W32(c.esp + 0x10u, c.eax);  // 0007F33A mov [esp+0x10], eax
    c.eax = c.eax + 0x4u;  // 0007F33E add eax, 0x04
    W32(c.ecx, c.eax);  // 0007F341 mov [ecx], eax
    c.eax = R32(c.edi);  // 0007F343 mov eax, [edi]
    c.eax = c.eax + 0x3u;  // 0007F345 add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007F348 and eax, 0xFFFFFFFC
    W32(c.edi, c.eax);  // 0007F34B mov [edi], eax
    c.eax = R32(c.esi + 0x4u);  // 0007F34D mov eax, [esi+0x04]
    W32(c.esp + 0xCu, c.ecx);  // 0007F350 mov [esp+0x0C], ecx
    c.ecx = R32(c.eax + 0x28u);  // 0007F354 mov ecx, [eax+0x28]
    W32(c.esp + 0x14u, c.edx);  // 0007F357 mov [esp+0x14], edx
    c.edx = 0u;  // 0007F35B xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x20u, c.edx);  // 0007F35F mov [esp+0x20], edx
    if (int32_t(ua) <= 0) goto loc_0007F433;  // 0007F363 jle 0x0007F433
    Push(c, c.ebx);  // 0007F369 push ebx
loc_0007F36A:
    c.ecx = R32(c.eax + 0x24u);  // 0007F36A mov ecx, [eax+0x24]
    c.ebx = R32(c.esp + 0x34u);  // 0007F36D mov ebx, [esp+0x34]
    c.ecx = c.ecx + c.edx;  // 0007F371 add ecx, edx
    if (int32_t(R32(c.ebx + c.ecx * 4)) >= int32_t(0x0u)) {  // 0007F377 jl 0x0007F3F1
        c.eax = R32(c.esi + 0x4u);  // 0007F379 mov eax, [esi+0x04]
        c.ecx = R32(c.eax + 0x24u);  // 0007F37C mov ecx, [eax+0x24]
        c.ecx = c.ecx + c.edx;  // 0007F37F add ecx, edx
        c.eax = R32(c.ebx + c.ecx * 4);  // 0007F381 mov eax, [ebx+ecx*4]
        c.edx = R32(c.esp + 0x30u);  // 0007F384 mov edx, [esp+0x30]
        c.edx = c.edx + c.eax;  // 0007F388 add edx, eax
        W32(c.esp + 0x1Cu, c.edx);  // 0007F38A mov [esp+0x1C], edx
        c.edx = R32(c.esp + 0x28u);  // 0007F38E mov edx, [esp+0x28]
        c.ebx = c.eax + c.edx * 1;  // 0007F392 lea ebx, [eax+edx*1]
        c.eax = c.ecx;  // 0007F395 mov eax, ecx
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007F397 cdq
        c.edx = c.edx & 0x1Fu;  // 0007F398 and edx, 0x1F
        c.eax = c.eax + c.edx;  // 0007F39B add eax, edx
        c.edx = R32(c.esi);  // 0007F39D mov edx, [esi]
        c.edx = R32(c.edx + 0x54u);  // 0007F39F mov edx, [edx+0x54]
        c.ecx = c.ecx & 0x1Fu;  // 0007F3A2 and ecx, 0x1F
        c.ebp = 0x1u;  // 0007F3A5 mov ebp, 0x01
        c.ebp = c.ebp << (c.ecx & 31);  // 0007F3AA shl ebp, cl
        c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007F3AC sar eax, 0x05
        ua = R32(c.edx + c.eax * 4); ub = c.ebp;
        c.ebp = R32(c.esp + 0x2Cu);  // 0007F3B2 mov ebp, [esp+0x2C]
        if ((ua & ub) != 0) {  // 0007F3B6 jz 0x0007F3DB
            c.eax = R32(c.esp + 0x10u);  // 0007F3B8 mov eax, [esp+0x10]
            c.ecx = R32(c.eax);  // 0007F3BC mov ecx, [eax]
            c.edx = R32(c.edi);  // 0007F3BE mov edx, [edi]
            c.eax = R32(c.esp + 0x14u);  // 0007F3C0 mov eax, [esp+0x14]
            Push(c, c.ecx);  // 0007F3C4 push ecx
            c.ecx = R32(c.esp + 0x1Cu);  // 0007F3C5 mov ecx, [esp+0x1C]
            Push(c, c.edx);  // 0007F3C9 push edx
            c.edx = R32(c.ebp);  // 0007F3CA mov edx, [ebp]
            Push(c, c.eax);  // 0007F3CD push eax
            Push(c, c.ecx);  // 0007F3CE push ecx
            Push(c, c.edx);  // 0007F3CF push edx
            Push(c, c.ebx);  // 0007F3D0 push ebx
            CallAt(c, 0x0007F440, 0x0007F3D6);  // 0007F3D1 call 0x0007F440
            c.esp = c.esp + 0x18u;  // 0007F3D6 add esp, 0x18
            goto loc_0007F410;  // 0007F3D9 jmp 0x0007F410
        }
        c.eax = R32(c.esp + 0x1Cu);  // 0007F3DB mov eax, [esp+0x1C]
        c.ecx = R32(c.eax);  // 0007F3DF mov ecx, [eax]
        W32(c.ebx, c.ecx);  // 0007F3E1 mov [ebx], ecx
        c.edx = R32(c.eax + 0x4u);  // 0007F3E3 mov edx, [eax+0x04]
        W32(c.ebx + 0x4u, c.edx);  // 0007F3E6 mov [ebx+0x04], edx
        c.eax = R32(c.eax + 0x8u);  // 0007F3E9 mov eax, [eax+0x08]
        W32(c.ebx + 0x8u, c.eax);  // 0007F3EC mov [ebx+0x08], eax
        goto loc_0007F414;  // 0007F3EF jmp 0x0007F414
    }
    c.eax = c.ecx;  // 0007F3F1 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007F3F3 cdq
    c.edx = c.edx & 0x1Fu;  // 0007F3F4 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007F3F7 add eax, edx
    c.edx = R32(c.esi);  // 0007F3F9 mov edx, [esi]
    c.edx = R32(c.edx + 0x54u);  // 0007F3FB mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007F3FE and ecx, 0x1F
    c.ebx = 0x1u;  // 0007F401 mov ebx, 0x01
    c.ebx = c.ebx << (c.ecx & 31);  // 0007F406 shl ebx, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007F408 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebx) == 0) goto loc_0007F414;  // 0007F40E jz 0x0007F414
loc_0007F410:
    W32(c.ebp, R32(c.ebp) + 0x6u);  // 0007F410 add dword ptr [ebp], 0x06
loc_0007F414:
    c.eax = R32(c.edi);  // 0007F414 mov eax, [edi]
    c.edx = R32(c.esp + 0x24u);  // 0007F416 mov edx, [esp+0x24]
    c.eax = c.eax + 0xCu;  // 0007F41A add eax, 0x0C
    W32(c.edi, c.eax);  // 0007F41D mov [edi], eax
    c.eax = R32(c.esi + 0x4u);  // 0007F41F mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007F422 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 0007F425 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x24u, c.edx);  // 0007F428 mov [esp+0x24], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0007F36A;  // 0007F42C jl 0x0007F36A
    c.ebx = Pop(c);  // 0007F432 pop ebx
loc_0007F433:
    c.edi = Pop(c);  // 0007F433 pop edi
    c.esi = Pop(c);  // 0007F434 pop esi
    c.ebp = Pop(c);  // 0007F435 pop ebp
    c.esp = c.esp + 0x10u;  // 0007F436 add esp, 0x10
    return Ret(c, 0x14);  // 0007F439 ret 0x14
}

// NAL_Packed8_DequantizeFloat3_0007F440 (0007F440)
// NAL_Packed8_DequantizeFloat3 / NAL_Packed16_DequantizeFloat3: three signed bytes (or shorts) times the scale plus
// the bias (the parameters' +8 and +4) into out; xmm0-xmm7 as the game leaves them
void NAL_Packed8_DequantizeFloat3_0007F440(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0007F440 sub esp, 0x0C
    c.ecx = R32(c.esp + 0x14u);  // 0007F443 mov ecx, [esp+0x14]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx)))));  // 0007F447 movsx edx, word ptr [ecx]
    c.eax = R32(c.esp + 0x20u);  // 0007F44A mov eax, [esp+0x20]
    LoadSS(c, 3, R32(c.eax + 0x8u));  // 0007F44E movss xmm3, dword ptr [eax+0x08]
    LoadSS(c, 4, R32(c.eax + 0x4u));  // 0007F453 movss xmm4, dword ptr [eax+0x04]
    c.xmm[7].f[0] = float(int32_t(c.edx));  // 0007F458 cvtsi2ss xmm7, edx
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x2u)))));  // 0007F45C movsx edx, word ptr [ecx+0x02]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x4u)))));  // 0007F460 movsx ecx, word ptr [ecx+0x04]
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 0007F464 cvtsi2ss xmm1, edx
    c.edx = R32(c.esp + 0x10u);  // 0007F468 mov edx, [esp+0x10]
    c.xmm[0] = c.xmm[3];  // 0007F46C movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 0007F46F mulss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0007F473 addss xmm0, xmm4
    c.xmm[5] = c.xmm[4];  // 0007F477 movaps xmm5, xmm4
    c.xmm[2].f[0] = float(int32_t(c.ecx));  // 0007F47A cvtsi2ss xmm2, ecx
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0007F47E mulss xmm1, xmm3
    W32(c.esp, c.xmm[0].u[0]);  // 0007F482 movss [esp], xmm0
    c.eax = R32(c.esp);  // 0007F487 mov eax, [esp]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 0007F48A addss xmm1, xmm5
    W32(c.edx, c.eax);  // 0007F48E mov [edx], eax
    c.xmm[6] = c.xmm[4];  // 0007F490 movaps xmm6, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0007F493 mulss xmm2, xmm3
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 0007F497 movss [esp+0x04], xmm1
    c.ecx = R32(c.esp + 0x4u);  // 0007F49D mov ecx, [esp+0x04]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 0007F4A1 addss xmm2, xmm6
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 0007F4A5 movss [esp+0x08], xmm2
    c.eax = R32(c.esp + 0x8u);  // 0007F4AB mov eax, [esp+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 0007F4AF mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 0007F4B2 mov [edx+0x08], eax
    c.esp = c.esp + 0xCu;  // 0007F4B5 add esp, 0x0C
    return Ret(c);  // 0007F4B8 ret
}

// NAL_BeginBlock_0007F550 (0007F550)
// the raw BeginBlock slots: the readers' cursor aligned to 4; per active channel the stream aligned to 4, the
// reader at the cursor (when not null) set to it, the stream moved over `frames` values of `size` bytes and the
// cursor on by 4. The group
void NAL_BeginBlock_0007F550(X86Context& c) {
    Push(c, c.ebx);  // 0007F550 push ebx
    Push(c, c.ebp);  // 0007F551 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0007F552 mov ebp, [esp+0x0C]
    Push(c, c.edi);  // 0007F556 push edi
    c.edi = R32(c.esp + 0x14u);  // 0007F557 mov edi, [esp+0x14]
    c.eax = R32(c.edi);  // 0007F55B mov eax, [edi]
    c.eax = c.eax + 0x3u;  // 0007F55D add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007F560 and eax, 0xFFFFFFFC
    W32(c.edi, c.eax);  // 0007F563 mov [edi], eax
    c.eax = R32(c.ebp + 0x4u);  // 0007F565 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007F568 mov ecx, [eax+0x28]
    c.ebx = 0u;  // 0007F56B xor ebx, ebx
    if (int32_t(c.ecx) <= 0) goto loc_0007F5CD;  // 0007F56F jle 0x0007F5CD
    Push(c, c.esi);  // 0007F571 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 0007F572 mov esi, [esp+0x1C]
loc_0007F576:
    c.ecx = R32(c.eax + 0x24u);  // 0007F576 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.ebx;  // 0007F579 add ecx, ebx
    c.eax = c.ecx;  // 0007F57B mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007F57D cdq
    c.edx = c.edx & 0x1Fu;  // 0007F57E and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007F581 add eax, edx
    c.edx = R32(c.ebp);  // 0007F583 mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 0007F586 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007F589 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007F58C mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007F591 shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007F593 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007F599 jz 0x0007F5BD
        c.eax = R32(c.esi);  // 0007F59B mov eax, [esi]
        c.eax = c.eax + 0x3u;  // 0007F59D add eax, 0x03
        c.eax = c.eax & 0xFFFFFFFCu;  // 0007F5A0 and eax, 0xFFFFFFFC
        W32(c.esi, c.eax);  // 0007F5A3 mov [esi], eax
        c.ecx = R32(c.edi);  // 0007F5A5 mov ecx, [edi]
        if (c.ecx != 0) {  // 0007F5A9 jz 0x0007F5AD
            W32(c.ecx, c.eax);  // 0007F5AB mov [ecx], eax
        }
        c.eax = R32(c.esp + 0x20u);  // 0007F5AD mov eax, [esp+0x20]
        c.ecx = R32(c.esi);  // 0007F5B1 mov ecx, [esi]
        c.eax = c.eax << 4u;  // 0007F5B3 shl eax, 0x04
        c.ecx = c.ecx + c.eax;  // 0007F5B6 add ecx, eax
        W32(c.esi, c.ecx);  // 0007F5B8 mov [esi], ecx
        W32(c.edi, R32(c.edi) + 0x4u);  // 0007F5BA add dword ptr [edi], 0x04
    }
    c.ebp = R32(c.esp + 0x14u);  // 0007F5BD mov ebp, [esp+0x14]
    c.eax = R32(c.ebp + 0x4u);  // 0007F5C1 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007F5C4 mov ecx, [eax+0x28]
    c.ebx = c.ebx + 1u;  // 0007F5C7 inc ebx
    if (int32_t(c.ebx) < int32_t(c.ecx)) goto loc_0007F576;  // 0007F5CA jl 0x0007F576
    c.esi = Pop(c);  // 0007F5CC pop esi
loc_0007F5CD:
    c.edi = Pop(c);  // 0007F5CD pop edi
    c.ebp = Pop(c);  // 0007F5CE pop ebp
    c.ebx = Pop(c);  // 0007F5CF pop ebx
    return Ret(c, 0x10);  // 0007F5D0 ret 0x10
}

// NAL_Entropy_BeginBlock_0007F9A0 (0007F9A0)
// the entropy BeginBlock slots: the readers' cursor aligned to 4, the static streams aligned (B + 4); per active
// channel the reader set at the readers' cursor set up at the stream (NAL_Entropy_InitReaders, `n` readers) and
// the cursor on by n * 0x10; stream A `a_step` per channel. The channel index in the readers' argument slot. The group
void NAL_Entropy_BeginBlock_0007F9A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 0007F9A0 sub esp, 0x08
    Push(c, c.ebx);  // 0007F9A3 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 0007F9A4 mov ebx, [esp+0x14]
    c.ecx = R32(c.ebx);  // 0007F9A8 mov ecx, [ebx]
    c.ecx = c.ecx + 0x3u;  // 0007F9AA add ecx, 0x03
    Push(c, c.ebp);  // 0007F9AD push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0007F9AE mov ebp, [esp+0x14]
    c.eax = R32(c.ebp + 0xCu);  // 0007F9B2 mov eax, [ebp+0x0C]
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007F9B5 and ecx, 0xFFFFFFFC
    Push(c, c.esi);  // 0007F9B8 push esi
    c.esi = R32(c.ebp + 0x8u);  // 0007F9B9 mov esi, [ebp+0x08]
    W32(c.ebx, c.ecx);  // 0007F9BC mov [ebx], ecx
    Push(c, c.edi);  // 0007F9BE push edi
    c.edi = R32(c.eax);  // 0007F9BF mov edi, [eax]
    c.edi = c.edi + 0x3u;  // 0007F9C1 add edi, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 0007F9C4 and edi, 0xFFFFFFFC
    W32(c.eax, c.edi);  // 0007F9C7 mov [eax], edi
    c.edx = R32(c.esi);  // 0007F9C9 mov edx, [esi]
    W32(c.esp + 0x14u, c.edx);  // 0007F9CB mov [esp+0x14], edx
    c.ecx = c.edi + 0x4u;  // 0007F9CF lea ecx, [edi+0x04]
    W32(c.eax, c.ecx);  // 0007F9D2 mov [eax], ecx
    c.edx = R32(c.esi);  // 0007F9D4 mov edx, [esi]
    c.edx = c.edx + 0x3u;  // 0007F9D6 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0007F9D9 and edx, 0xFFFFFFFC
    W32(c.esi, c.edx);  // 0007F9DC mov [esi], edx
    W32(c.esp + 0x10u, c.eax);  // 0007F9DE mov [esp+0x10], eax
    c.eax = R32(c.ebp + 0x4u);  // 0007F9E2 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007F9E5 mov ecx, [eax+0x28]
    c.edx = 0u;  // 0007F9E8 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x20u, c.edx);  // 0007F9EC mov [esp+0x20], edx
    if (int32_t(ua) <= 0) goto loc_0007FA61;  // 0007F9F0 jle 0x0007FA61
loc_0007F9F2:
    c.ecx = R32(c.eax + 0x24u);  // 0007F9F2 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 0007F9F5 add ecx, edx
    c.eax = c.ecx;  // 0007F9F7 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007F9F9 cdq
    c.edx = c.edx & 0x1Fu;  // 0007F9FA and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007F9FD add eax, edx
    c.edx = R32(c.ebp);  // 0007F9FF mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 0007FA02 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007FA05 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007FA08 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007FA0D shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007FA0F sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007FA15 jz 0x0007FA43
        c.eax = R32(c.esp + 0x10u);  // 0007FA17 mov eax, [esp+0x10]
        c.ecx = R32(c.eax);  // 0007FA1B mov ecx, [eax]
        c.edx = R32(c.esi);  // 0007FA1D mov edx, [esi]
        c.eax = R32(c.esp + 0x14u);  // 0007FA1F mov eax, [esp+0x14]
        Push(c, c.ecx);  // 0007FA23 push ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 0007FA24 mov ecx, [esp+0x2C]
        Push(c, c.edx);  // 0007FA28 push edx
        c.edx = R32(c.esp + 0x2Cu);  // 0007FA29 mov edx, [esp+0x2C]
        Push(c, c.edi);  // 0007FA2D push edi
        Push(c, c.eax);  // 0007FA2E push eax
        c.eax = R32(c.ebx);  // 0007FA2F mov eax, [ebx]
        Push(c, c.ecx);  // 0007FA31 push ecx
        Push(c, c.edx);  // 0007FA32 push edx
        Push(c, c.eax);  // 0007FA33 push eax
        CallAt(c, 0x00080D60, 0x0007FA39);  // 0007FA34 call 0x00080D60
        c.eax = R32(c.ebx);  // 0007FA39 mov eax, [ebx]
        c.esp = c.esp + 0x1Cu;  // 0007FA3B add esp, 0x1C
        c.eax = c.eax + 0x40u;  // 0007FA3E add eax, 0x40
        W32(c.ebx, c.eax);  // 0007FA41 mov [ebx], eax
    }
    c.eax = R32(c.esi);  // 0007FA43 mov eax, [esi]
    c.ebp = R32(c.esp + 0x1Cu);  // 0007FA45 mov ebp, [esp+0x1C]
    c.edx = R32(c.esp + 0x20u);  // 0007FA49 mov edx, [esp+0x20]
    c.eax = c.eax + 0x4u;  // 0007FA4D add eax, 0x04
    W32(c.esi, c.eax);  // 0007FA50 mov [esi], eax
    c.eax = R32(c.ebp + 0x4u);  // 0007FA52 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007FA55 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 0007FA58 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x20u, c.edx);  // 0007FA5B mov [esp+0x20], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0007F9F2;  // 0007FA5F jl 0x0007F9F2
loc_0007FA61:
    c.edi = Pop(c);  // 0007FA61 pop edi
    c.esi = Pop(c);  // 0007FA62 pop esi
    c.ebp = Pop(c);  // 0007FA63 pop ebp
    c.ebx = Pop(c);  // 0007FA64 pop ebx
    c.esp = c.esp + 0x8u;  // 0007FA65 add esp, 0x08
    return Ret(c, 0x10);  // 0007FA68 ret 0x10
}

// NAL_EntropyFloat3_DecodeFrames_0007FA70 (0007FA70)
// NAL_EntropyFloat3_DecodeFrames / NAL_EntropyFloat4_DecodeFrames: the readers' and dst cursors aligned to 4, the
// static streams aligned (B + 4, its first float the block scale); per active channel `n` components (dst + 4k)
// each decoded by its reader (the readers' cursor + 0x10k: NAL_EntropyReader_DecodeFloats, count floats `stride` apart, scaled by B's scale times stream
// A's value), the readers' cursor on by 0x10n and dst by 4n; stream A 4 per channel. The group
void NAL_EntropyFloat3_DecodeFrames_0007FA70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 0007FA70 sub esp, 0x08
    c.ecx = R32(c.esp + 0x14u);  // 0007FA73 mov ecx, [esp+0x14]
    c.edx = R32(c.ecx);  // 0007FA77 mov edx, [ecx]
    c.edx = c.edx + 0x3u;  // 0007FA79 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0007FA7C and edx, 0xFFFFFFFC
    Push(c, c.ebx);  // 0007FA7F push ebx
    c.ebx = R32(c.esp + 0x10u);  // 0007FA80 mov ebx, [esp+0x10]
    c.eax = R32(c.ebx + 0xCu);  // 0007FA84 mov eax, [ebx+0x0C]
    Push(c, c.esi);  // 0007FA87 push esi
    Push(c, c.edi);  // 0007FA88 push edi
    c.edi = R32(c.ebx + 0x8u);  // 0007FA89 mov edi, [ebx+0x08]
    W32(c.ecx, c.edx);  // 0007FA8C mov [ecx], edx
    c.ecx = R32(c.esp + 0x1Cu);  // 0007FA8E mov ecx, [esp+0x1C]
    c.edx = R32(c.ecx);  // 0007FA92 mov edx, [ecx]
    c.edx = c.edx + 0x3u;  // 0007FA94 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0007FA97 and edx, 0xFFFFFFFC
    W32(c.ecx, c.edx);  // 0007FA9A mov [ecx], edx
    c.esi = R32(c.eax);  // 0007FA9C mov esi, [eax]
    c.esi = c.esi + 0x3u;  // 0007FA9E add esi, 0x03
    c.esi = c.esi & 0xFFFFFFFCu;  // 0007FAA1 and esi, 0xFFFFFFFC
    c.ecx = c.esi + 0x4u;  // 0007FAA4 lea ecx, [esi+0x04]
    W32(c.eax, c.ecx);  // 0007FAA7 mov [eax], ecx
    c.edx = R32(c.edi);  // 0007FAA9 mov edx, [edi]
    c.edx = c.edx + 0x3u;  // 0007FAAB add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0007FAAE and edx, 0xFFFFFFFC
    W32(c.edi, c.edx);  // 0007FAB1 mov [edi], edx
    c.eax = R32(c.ebx + 0x4u);  // 0007FAB3 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007FAB6 mov ecx, [eax+0x28]
    c.edx = 0u;  // 0007FAB9 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.edi);  // 0007FABD mov [esp+0x10], edi
    W32(c.esp + 0xCu, c.edx);  // 0007FAC1 mov [esp+0x0C], edx
    if (int32_t(ua) <= 0) goto loc_0007FBCB;  // 0007FAC5 jle 0x0007FBCB
    Push(c, c.ebp);  // 0007FACB push ebp
    // 0007FACC lea esp, [esp] (filler)
loc_0007FAD0:
    c.ecx = R32(c.eax + 0x24u);  // 0007FAD0 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 0007FAD3 add ecx, edx
    c.eax = c.ecx;  // 0007FAD5 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007FAD7 cdq
    c.edx = c.edx & 0x1Fu;  // 0007FAD8 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007FADB add eax, edx
    c.edx = R32(c.ebx);  // 0007FADD mov edx, [ebx]
    c.edx = R32(c.edx + 0x54u);  // 0007FADF mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007FAE2 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007FAE5 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007FAEA shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007FAEC sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007FAF2 jz 0x0007FBAC
        c.ecx = R32(c.esp + 0x24u);  // 0007FAF8 mov ecx, [esp+0x24]
        c.edi = R32(c.edi);  // 0007FAFC mov edi, [edi]
        c.eax = R32(c.esp + 0x20u);  // 0007FAFE mov eax, [esp+0x20]
        LoadSS(c, 0, R32(c.esi));  // 0007FB02 movss xmm0, dword ptr [esi]
        c.ebx = R32(c.eax);  // 0007FB06 mov ebx, [eax]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 0007FB08 mulss xmm0, [edi]
        c.edx = R32(c.esp + 0x30u);  // 0007FB0C mov edx, [esp+0x30]
        c.eax = R32(c.esp + 0x34u);  // 0007FB10 mov eax, [esp+0x34]
        c.ebp = R32(c.ecx);  // 0007FB14 mov ebp, [ecx]
        Push(c, c.ecx);  // 0007FB16 push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 0007FB17 movss [esp], xmm0
        Push(c, c.edx);  // 0007FB1C push edx
        Push(c, c.eax);  // 0007FB1D push eax
        Push(c, c.ebx);  // 0007FB1E push ebx
        c.ecx = c.ebp;  // 0007FB1F mov ecx, ebp
        CallAt(c, 0x0007CB10, 0x0007FB26);  // 0007FB21 call 0x0007CB10
        LoadSS(c, 0, R32(c.esi));  // 0007FB26 movss xmm0, dword ptr [esi]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 0007FB2A mulss xmm0, [edi]
        c.edx = R32(c.esp + 0x34u);  // 0007FB2E mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0007FB32 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 0007FB33 mov ecx, [esp+0x34]
        W32(c.esp, c.xmm[0].u[0]);  // 0007FB37 movss [esp], xmm0
        Push(c, c.ecx);  // 0007FB3C push ecx
        Push(c, c.edx);  // 0007FB3D push edx
        c.eax = c.ebx + 0x4u;  // 0007FB3E lea eax, [ebx+0x04]
        Push(c, c.eax);  // 0007FB41 push eax
        c.ecx = c.ebp + 0x10u;  // 0007FB42 lea ecx, [ebp+0x10]
        CallAt(c, 0x0007CB10, 0x0007FB4A);  // 0007FB45 call 0x0007CB10
        LoadSS(c, 0, R32(c.esi));  // 0007FB4A movss xmm0, dword ptr [esi]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 0007FB4E mulss xmm0, [edi]
        c.edx = R32(c.esp + 0x34u);  // 0007FB52 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0007FB56 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 0007FB57 mov ecx, [esp+0x34]
        W32(c.esp, c.xmm[0].u[0]);  // 0007FB5B movss [esp], xmm0
        Push(c, c.ecx);  // 0007FB60 push ecx
        Push(c, c.edx);  // 0007FB61 push edx
        c.eax = c.ebx + 0x8u;  // 0007FB62 lea eax, [ebx+0x08]
        Push(c, c.eax);  // 0007FB65 push eax
        c.ecx = c.ebp + 0x20u;  // 0007FB66 lea ecx, [ebp+0x20]
        CallAt(c, 0x0007CB10, 0x0007FB6E);  // 0007FB69 call 0x0007CB10
        LoadSS(c, 0, R32(c.esi));  // 0007FB6E movss xmm0, dword ptr [esi]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 0007FB72 mulss xmm0, [edi]
        c.edx = R32(c.esp + 0x34u);  // 0007FB76 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0007FB7A push ecx
        c.ecx = R32(c.esp + 0x34u);  // 0007FB7B mov ecx, [esp+0x34]
        W32(c.esp, c.xmm[0].u[0]);  // 0007FB7F movss [esp], xmm0
        Push(c, c.ecx);  // 0007FB84 push ecx
        Push(c, c.edx);  // 0007FB85 push edx
        c.ebx = c.ebx + 0xCu;  // 0007FB86 add ebx, 0x0C
        Push(c, c.ebx);  // 0007FB89 push ebx
        c.ecx = c.ebp + 0x30u;  // 0007FB8A lea ecx, [ebp+0x30]
        CallAt(c, 0x0007CB10, 0x0007FB92);  // 0007FB8D call 0x0007CB10
        c.eax = R32(c.esp + 0x24u);  // 0007FB92 mov eax, [esp+0x24]
        c.edx = R32(c.eax);  // 0007FB96 mov edx, [eax]
        c.edi = R32(c.esp + 0x14u);  // 0007FB98 mov edi, [esp+0x14]
        c.ebx = R32(c.esp + 0x1Cu);  // 0007FB9C mov ebx, [esp+0x1C]
        c.edx = c.edx + 0x40u;  // 0007FBA0 add edx, 0x40
        W32(c.eax, c.edx);  // 0007FBA3 mov [eax], edx
        c.eax = R32(c.esp + 0x20u);  // 0007FBA5 mov eax, [esp+0x20]
        W32(c.eax, R32(c.eax) + 0x10u);  // 0007FBA9 add dword ptr [eax], 0x10
    }
    c.eax = R32(c.edi);  // 0007FBAC mov eax, [edi]
    c.edx = R32(c.esp + 0x10u);  // 0007FBAE mov edx, [esp+0x10]
    c.eax = c.eax + 0x4u;  // 0007FBB2 add eax, 0x04
    W32(c.edi, c.eax);  // 0007FBB5 mov [edi], eax
    c.eax = R32(c.ebx + 0x4u);  // 0007FBB7 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007FBBA mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 0007FBBD inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 0007FBC0 mov [esp+0x10], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0007FAD0;  // 0007FBC4 jl 0x0007FAD0
    c.ebp = Pop(c);  // 0007FBCA pop ebp
loc_0007FBCB:
    c.edi = Pop(c);  // 0007FBCB pop edi
    c.esi = Pop(c);  // 0007FBCC pop esi
    c.ebx = Pop(c);  // 0007FBCD pop ebx
    c.esp = c.esp + 0x8u;  // 0007FBCE add esp, 0x08
    return Ret(c, 0x1C);  // 0007FBD1 ret 0x1C
}

// NAL_EntropyFloat3_DecodeChannelBlock (0007FCB0)
// NAL_EntropyFloat3_DecodeChannelBlock (cdecl: dst, &stream, count, stride, -, block_scale, channel_scale, -; `esp`
// the entry esp): `n` components (dst + 4k, `stride` apart), each from a length-prefixed stream read by an entropy
// reader in the game's frame (k-th at esp - 0x10 * (n - k): {data, 0, 0xff, run 0}, its other bytes left as they are)
// through NAL_EntropyReader_DecodeFloats scaled by *block_scale * *channel_scale; each length kept in the low byte
// of &stream's argument slot. Returns the last length (the Float4 one: the stream)
void NAL_EntropyFloat3_DecodeChannelBlock(X86Context& c) {
    c.esp = c.esp - 0x40u;  // 0007FCB0 sub esp, 0x40
    c.edx = R32(c.esp + 0x50u);  // 0007FCB3 mov edx, [esp+0x50]
    Push(c, c.ebx);  // 0007FCB7 push ebx
    c.ebx = R32(c.esp + 0x50u);  // 0007FCB8 mov ebx, [esp+0x50]
    Push(c, c.ebp);  // 0007FCBC push ebp
    c.ebp = R32(c.esp + 0x64u);  // 0007FCBD mov ebp, [esp+0x64]
    Push(c, c.esi);  // 0007FCC1 push esi
    c.esi = R32(c.esp + 0x54u);  // 0007FCC2 mov esi, [esp+0x54]
    c.eax = R32(c.esi);  // 0007FCC6 mov eax, [esi]
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0007FCC8 mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0007FCCA push edi
    c.edi = c.eax;  // 0007FCCB mov edi, eax
    c.edi = c.edi + 1u;  // 0007FCCD inc edi
    W32(c.esi, c.edi);  // 0007FCCE mov [esi], edi
    c.eax = c.edi;  // 0007FCD0 mov eax, edi
    c.edi = R32(c.esp + 0x68u);  // 0007FCD2 mov edi, [esp+0x68]
    LoadSS(c, 0, R32(c.edi));  // 0007FCD6 movss xmm0, dword ptr [edi]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebp));  // 0007FCDA mulss xmm0, [ebp]
    Push(c, c.ecx);  // 0007FCDF push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 0007FCE0 movss [esp], xmm0
    Push(c, c.ebx);  // 0007FCE5 push ebx
    W32(c.esp + 0x18u, c.eax);  // 0007FCE6 mov [esp+0x18], eax
    c.eax = R32(c.esp + 0x5Cu);  // 0007FCEA mov eax, [esp+0x5C]
    Push(c, c.edx);  // 0007FCEE push edx
    W8(c.esp + 0x64u, uint8_t((c.ecx & 0xFF)));  // 0007FCEF mov byte ptr [esp+0x64], cl
    Push(c, c.eax);  // 0007FCF3 push eax
    c.ecx = c.esp + 0x20u;  // 0007FCF4 lea ecx, [esp+0x20]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 0007FCF8 mov byte ptr [esp+0x24], 0x00
    W8(c.esp + 0x25u, uint8_t(0xFFu));  // 0007FCFD mov byte ptr [esp+0x25], 0xFF
    W16(c.esp + 0x26u, uint16_t(0x0u));  // 0007FD02 mov word ptr [esp+0x26], 0x00
    CallAt(c, 0x0007CB10, 0x0007FD0E);  // 0007FD09 call 0x0007CB10
    c.ecx = uint32_t(R8(c.esp + 0x58u));  // 0007FD0E movzx ecx, byte ptr [esp+0x58]
    c.edx = R32(c.esi);  // 0007FD13 mov edx, [esi]
    c.edx = c.edx + c.ecx;  // 0007FD15 add edx, ecx
    c.eax = c.edx;  // 0007FD17 mov eax, edx
    c.ecx = c.eax;  // 0007FD19 mov ecx, eax
    c.ecx = c.ecx + 1u;  // 0007FD1B inc ecx
    W32(c.esi, c.edx);  // 0007FD1C mov [esi], edx
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 0007FD1E mov dl, byte ptr [eax]
    Push(c, c.ecx);  // 0007FD20 push ecx
    W32(c.esi, c.ecx);  // 0007FD21 mov [esi], ecx
    LoadSS(c, 0, R32(c.edi));  // 0007FD23 movss xmm0, dword ptr [edi]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebp));  // 0007FD27 mulss xmm0, [ebp]
    c.eax = c.ecx;  // 0007FD2C mov eax, ecx
    c.ecx = R32(c.esp + 0x58u);  // 0007FD2E mov ecx, [esp+0x58]
    W32(c.esp, c.xmm[0].u[0]);  // 0007FD32 movss [esp], xmm0
    W32(c.esp + 0x24u, c.eax);  // 0007FD37 mov [esp+0x24], eax
    c.eax = R32(c.esp + 0x64u);  // 0007FD3B mov eax, [esp+0x64]
    Push(c, c.ebx);  // 0007FD3F push ebx
    c.ecx = c.ecx + 0x4u;  // 0007FD40 add ecx, 0x04
    Push(c, c.eax);  // 0007FD43 push eax
    Push(c, c.ecx);  // 0007FD44 push ecx
    c.ecx = c.esp + 0x30u;  // 0007FD45 lea ecx, [esp+0x30]
    W8(c.esp + 0x68u, uint8_t((c.edx & 0xFF)));  // 0007FD49 mov byte ptr [esp+0x68], dl
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 0007FD4D mov byte ptr [esp+0x34], 0x00
    W8(c.esp + 0x35u, uint8_t(0xFFu));  // 0007FD52 mov byte ptr [esp+0x35], 0xFF
    W16(c.esp + 0x36u, uint16_t(0x0u));  // 0007FD57 mov word ptr [esp+0x36], 0x00
    CallAt(c, 0x0007CB10, 0x0007FD63);  // 0007FD5E call 0x0007CB10
    c.edx = uint32_t(R8(c.esp + 0x58u));  // 0007FD63 movzx edx, byte ptr [esp+0x58]
    c.eax = R32(c.esi);  // 0007FD68 mov eax, [esi]
    c.eax = c.eax + c.edx;  // 0007FD6A add eax, edx
    W32(c.esi, c.eax);  // 0007FD6C mov [esi], eax
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0007FD6E mov al, byte ptr [eax]
    c.edx = R32(c.esi);  // 0007FD70 mov edx, [esi]
    c.edx = c.edx + 1u;  // 0007FD72 inc edx
    W32(c.esi, c.edx);  // 0007FD73 mov [esi], edx
    LoadSS(c, 0, R32(c.edi));  // 0007FD75 movss xmm0, dword ptr [edi]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebp));  // 0007FD79 mulss xmm0, [ebp]
    Push(c, c.ecx);  // 0007FD7E push ecx
    c.ecx = R32(c.esp + 0x64u);  // 0007FD7F mov ecx, [esp+0x64]
    W32(c.esp, c.xmm[0].u[0]);  // 0007FD83 movss [esp], xmm0
    W8(c.esp + 0x5Cu, uint8_t((c.eax & 0xFF)));  // 0007FD88 mov byte ptr [esp+0x5C], al
    c.eax = c.edx;  // 0007FD8C mov eax, edx
    c.edx = R32(c.esp + 0x58u);  // 0007FD8E mov edx, [esp+0x58]
    Push(c, c.ebx);  // 0007FD92 push ebx
    Push(c, c.ecx);  // 0007FD93 push ecx
    c.edx = c.edx + 0x8u;  // 0007FD94 add edx, 0x08
    W32(c.esp + 0x3Cu, c.eax);  // 0007FD97 mov [esp+0x3C], eax
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 0007FD9B mov byte ptr [esp+0x40], 0x00
    W8(c.esp + 0x41u, uint8_t(0xFFu));  // 0007FDA0 mov byte ptr [esp+0x41], 0xFF
    W16(c.esp + 0x42u, uint16_t(0x0u));  // 0007FDA5 mov word ptr [esp+0x42], 0x00
    Push(c, c.edx);  // 0007FDAC push edx
    c.ecx = c.esp + 0x40u;  // 0007FDAD lea ecx, [esp+0x40]
    CallAt(c, 0x0007CB10, 0x0007FDB6);  // 0007FDB1 call 0x0007CB10
    c.eax = uint32_t(R8(c.esp + 0x58u));  // 0007FDB6 movzx eax, byte ptr [esp+0x58]
    c.edx = R32(c.esi);  // 0007FDBB mov edx, [esi]
    c.edx = c.edx + c.eax;  // 0007FDBD add edx, eax
    W32(c.esi, c.edx);  // 0007FDBF mov [esi], edx
    c.eax = c.edx;  // 0007FDC1 mov eax, edx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0007FDC3 mov cl, byte ptr [eax]
    W8(c.esp + 0x58u, uint8_t((c.ecx & 0xFF)));  // 0007FDC5 mov byte ptr [esp+0x58], cl
    c.ecx = c.edx;  // 0007FDC9 mov ecx, edx
    c.edx = R32(c.esp + 0x60u);  // 0007FDCB mov edx, [esp+0x60]
    c.ecx = c.ecx + 1u;  // 0007FDCF inc ecx
    Push(c, c.ecx);  // 0007FDD0 push ecx
    W32(c.esi, c.ecx);  // 0007FDD1 mov [esi], ecx
    LoadSS(c, 0, R32(c.edi));  // 0007FDD3 movss xmm0, dword ptr [edi]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebp));  // 0007FDD7 mulss xmm0, [ebp]
    c.eax = c.ecx;  // 0007FDDC mov eax, ecx
    W32(c.esp, c.xmm[0].u[0]);  // 0007FDDE movss [esp], xmm0
    W32(c.esp + 0x44u, c.eax);  // 0007FDE3 mov [esp+0x44], eax
    c.eax = R32(c.esp + 0x58u);  // 0007FDE7 mov eax, [esp+0x58]
    Push(c, c.ebx);  // 0007FDEB push ebx
    Push(c, c.edx);  // 0007FDEC push edx
    c.eax = c.eax + 0xCu;  // 0007FDED add eax, 0x0C
    Push(c, c.eax);  // 0007FDF0 push eax
    c.ecx = c.esp + 0x50u;  // 0007FDF1 lea ecx, [esp+0x50]
    W8(c.esp + 0x54u, uint8_t(0x0u));  // 0007FDF5 mov byte ptr [esp+0x54], 0x00
    W8(c.esp + 0x55u, uint8_t(0xFFu));  // 0007FDFA mov byte ptr [esp+0x55], 0xFF
    W16(c.esp + 0x56u, uint16_t(0x0u));  // 0007FDFF mov word ptr [esp+0x56], 0x00
    CallAt(c, 0x0007CB10, 0x0007FE0B);  // 0007FE06 call 0x0007CB10
    c.ecx = uint32_t(R8(c.esp + 0x58u));  // 0007FE0B movzx ecx, byte ptr [esp+0x58]
    c.eax = R32(c.esi);  // 0007FE10 mov eax, [esi]
    c.edi = Pop(c);  // 0007FE12 pop edi
    c.eax = c.eax + c.ecx;  // 0007FE13 add eax, ecx
    W32(c.esi, c.eax);  // 0007FE15 mov [esi], eax
    c.esi = Pop(c);  // 0007FE17 pop esi
    c.ebp = Pop(c);  // 0007FE18 pop ebp
    c.ebx = Pop(c);  // 0007FE19 pop ebx
    c.esp = c.esp + 0x40u;  // 0007FE1A add esp, 0x40
    return Ret(c);  // 0007FE1D ret
}

// NAL_EntropyStreams4_SkipBlock (0007FE20)
// NAL_Packed8EntropyFloat4_SkipBlock / NAL_Packed16EntropyFloat4_SkipBlock / NAL_EntropyPosOri_SkipBlock: the
// cursor aligned (align 1: not at all), the static streams aligned (B + 4); per active channel four prefixed streams
// skipped at the stream cursor and the cursor on by `step`; stream A `a_step` per channel. The group
void NAL_EntropyStreams4_SkipBlock(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 0007FE20 sub esp, 0x08
    c.eax = R32(c.esp + 0x10u);  // 0007FE23 mov eax, [esp+0x10]
    c.ecx = R32(c.eax);  // 0007FE27 mov ecx, [eax]
    Push(c, c.ebx);  // 0007FE29 push ebx
    c.ecx = c.ecx + 0x3u;  // 0007FE2A add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007FE2D and ecx, 0xFFFFFFFC
    Push(c, c.ebp);  // 0007FE30 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0007FE31 mov ebp, [esp+0x14]
    c.ebx = R32(c.ebp + 0xCu);  // 0007FE35 mov ebx, [ebp+0x0C]
    Push(c, c.esi);  // 0007FE38 push esi
    c.esi = R32(c.ebp + 0x8u);  // 0007FE39 mov esi, [ebp+0x08]
    W32(c.eax, c.ecx);  // 0007FE3C mov [eax], ecx
    Push(c, c.edi);  // 0007FE3E push edi
    c.edi = R32(c.ebx);  // 0007FE3F mov edi, [ebx]
    c.edi = c.edi + 0x3u;  // 0007FE41 add edi, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 0007FE44 and edi, 0xFFFFFFFC
    W32(c.ebx, c.edi);  // 0007FE47 mov [ebx], edi
    c.edx = R32(c.esi);  // 0007FE49 mov edx, [esi]
    c.eax = c.edi + 0x4u;  // 0007FE4B lea eax, [edi+0x04]
    W32(c.ebx, c.eax);  // 0007FE4E mov [ebx], eax
    c.ecx = R32(c.esi);  // 0007FE50 mov ecx, [esi]
    c.ecx = c.ecx + 0x3u;  // 0007FE52 add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007FE55 and ecx, 0xFFFFFFFC
    W32(c.esi, c.ecx);  // 0007FE58 mov [esi], ecx
    c.eax = R32(c.ebp + 0x4u);  // 0007FE5A mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007FE5D mov ecx, [eax+0x28]
    W32(c.esp + 0x14u, c.edx);  // 0007FE60 mov [esp+0x14], edx
    c.edx = 0u;  // 0007FE64 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 0007FE68 mov [esp+0x10], edx
    if (int32_t(ua) <= 0) goto loc_0007FEDC;  // 0007FE6C jle 0x0007FEDC
    // 0007FE6E mov edi, edi (filler)
loc_0007FE70:
    c.ecx = R32(c.eax + 0x24u);  // 0007FE70 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 0007FE73 add ecx, edx
    c.eax = c.ecx;  // 0007FE75 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007FE77 cdq
    c.edx = c.edx & 0x1Fu;  // 0007FE78 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007FE7B add eax, edx
    c.edx = R32(c.ebp);  // 0007FE7D mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 0007FE80 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007FE83 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007FE86 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007FE8B shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007FE8D sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007FE93 jz 0x0007FEBE
        c.eax = R32(c.ebx);  // 0007FE95 mov eax, [ebx]
        c.ecx = R32(c.esi);  // 0007FE97 mov ecx, [esi]
        c.edx = R32(c.esp + 0x14u);  // 0007FE99 mov edx, [esp+0x14]
        Push(c, c.eax);  // 0007FE9D push eax
        c.eax = R32(c.esp + 0x2Cu);  // 0007FE9E mov eax, [esp+0x2C]
        Push(c, c.ecx);  // 0007FEA2 push ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 0007FEA3 mov ecx, [esp+0x2C]
        Push(c, c.edi);  // 0007FEA7 push edi
        Push(c, c.edx);  // 0007FEA8 push edx
        Push(c, c.eax);  // 0007FEA9 push eax
        Push(c, c.ecx);  // 0007FEAA push ecx
        CallAt(c, 0x000809D0, 0x0007FEB0);  // 0007FEAB call 0x000809D0
        c.eax = R32(c.esp + 0x38u);  // 0007FEB0 mov eax, [esp+0x38]
        c.ecx = R32(c.eax);  // 0007FEB4 mov ecx, [eax]
        c.esp = c.esp + 0x18u;  // 0007FEB6 add esp, 0x18
        c.ecx = c.ecx + 0x10u;  // 0007FEB9 add ecx, 0x10
        W32(c.eax, c.ecx);  // 0007FEBC mov [eax], ecx
    }
    c.eax = R32(c.esi);  // 0007FEBE mov eax, [esi]
    c.ebp = R32(c.esp + 0x1Cu);  // 0007FEC0 mov ebp, [esp+0x1C]
    c.edx = R32(c.esp + 0x10u);  // 0007FEC4 mov edx, [esp+0x10]
    c.eax = c.eax + 0x4u;  // 0007FEC8 add eax, 0x04
    W32(c.esi, c.eax);  // 0007FECB mov [esi], eax
    c.eax = R32(c.ebp + 0x4u);  // 0007FECD mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007FED0 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 0007FED3 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 0007FED6 mov [esp+0x10], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0007FE70;  // 0007FEDA jl 0x0007FE70
loc_0007FEDC:
    c.edi = Pop(c);  // 0007FEDC pop edi
    c.esi = Pop(c);  // 0007FEDD pop esi
    c.ebp = Pop(c);  // 0007FEDE pop ebp
    c.ebx = Pop(c);  // 0007FEDF pop ebx
    c.esp = c.esp + 0x8u;  // 0007FEE0 add esp, 0x08
    return Ret(c, 0x10);  // 0007FEE3 ret 0x10
}

// NAL_PackedEntropyFloat3_DecodeFrames_00080140 (00080140)
// NAL_Packed8EntropyFloat3_DecodeFrames: the readers' cursor aligned to 4, the static streams aligned (B + 4, its
// first float the block scale; stream A's unaligned start kept); per active channel NAL_Packed8EntropyFloat3_
// DecodeChannelFrames (`channel`: reader, dst, buffer, arg5, count, stride, A's start, block scale, A, B), the readers'
// cursor on by `reader_step` and dst by `dst_step`; stream A 12 per channel. The channel index in the readers' argument slot.
// The int16 ones align dst to `dst_align` first and keep the block scale in dst's argument slot; the IK spin one
// aligns the readers to 16, moves stream B on by `b_step` per active channel and A by `a_step`. The group
void NAL_PackedEntropyFloat3_DecodeFrames_00080140(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00080140 sub esp, 0x08
    Push(c, c.ebx);  // 00080143 push ebx
    Push(c, c.ebp);  // 00080144 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 00080145 mov ebp, [esp+0x14]
    c.eax = R32(c.ebp + 0xCu);  // 00080149 mov eax, [ebp+0x0C]
    Push(c, c.esi);  // 0008014C push esi
    c.esi = R32(c.esp + 0x20u);  // 0008014D mov esi, [esp+0x20]
    c.ecx = R32(c.esi);  // 00080151 mov ecx, [esi]
    c.ecx = c.ecx + 0x3u;  // 00080153 add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 00080156 and ecx, 0xFFFFFFFC
    Push(c, c.edi);  // 00080159 push edi
    c.edi = R32(c.ebp + 0x8u);  // 0008015A mov edi, [ebp+0x08]
    W32(c.esi, c.ecx);  // 0008015D mov [esi], ecx
    c.ebx = R32(c.eax);  // 0008015F mov ebx, [eax]
    c.ebx = c.ebx + 0x3u;  // 00080161 add ebx, 0x03
    c.ebx = c.ebx & 0xFFFFFFFCu;  // 00080164 and ebx, 0xFFFFFFFC
    W32(c.eax, c.ebx);  // 00080167 mov [eax], ebx
    c.edx = R32(c.edi);  // 00080169 mov edx, [edi]
    W32(c.esp + 0x14u, c.edx);  // 0008016B mov [esp+0x14], edx
    c.ecx = c.ebx + 0x4u;  // 0008016F lea ecx, [ebx+0x04]
    W32(c.eax, c.ecx);  // 00080172 mov [eax], ecx
    c.edx = R32(c.edi);  // 00080174 mov edx, [edi]
    c.edx = c.edx + 0x3u;  // 00080176 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 00080179 and edx, 0xFFFFFFFC
    W32(c.edi, c.edx);  // 0008017C mov [edi], edx
    W32(c.esp + 0x10u, c.eax);  // 0008017E mov [esp+0x10], eax
    c.eax = R32(c.ebp + 0x4u);  // 00080182 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00080185 mov ecx, [eax+0x28]
    c.edx = 0u;  // 00080188 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x24u, c.edx);  // 0008018C mov [esp+0x24], edx
    if (int32_t(ua) <= 0) goto loc_00080220;  // 00080190 jle 0x00080220
loc_00080196:
    c.ecx = R32(c.eax + 0x24u);  // 00080196 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 00080199 add ecx, edx
    c.eax = c.ecx;  // 0008019B mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0008019D cdq
    c.edx = c.edx & 0x1Fu;  // 0008019E and edx, 0x1F
    c.eax = c.eax + c.edx;  // 000801A1 add eax, edx
    c.edx = R32(c.ebp);  // 000801A3 mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 000801A6 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 000801A9 and ecx, 0x1F
    c.ebp = 0x1u;  // 000801AC mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 000801B1 shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 000801B3 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 000801B9 jz 0x000801FE
        c.eax = R32(c.esp + 0x10u);  // 000801BB mov eax, [esp+0x10]
        c.ecx = R32(c.eax);  // 000801BF mov ecx, [eax]
        c.edx = R32(c.edi);  // 000801C1 mov edx, [edi]
        c.eax = R32(c.esp + 0x14u);  // 000801C3 mov eax, [esp+0x14]
        c.ebp = R32(c.esp + 0x20u);  // 000801C7 mov ebp, [esp+0x20]
        Push(c, c.ecx);  // 000801CB push ecx
        c.ecx = R32(c.esp + 0x38u);  // 000801CC mov ecx, [esp+0x38]
        Push(c, c.edx);  // 000801D0 push edx
        c.edx = R32(c.esp + 0x38u);  // 000801D1 mov edx, [esp+0x38]
        Push(c, c.ebx);  // 000801D5 push ebx
        Push(c, c.eax);  // 000801D6 push eax
        c.eax = R32(c.esp + 0x3Cu);  // 000801D7 mov eax, [esp+0x3C]
        Push(c, c.ecx);  // 000801DB push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 000801DC mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 000801E0 push edx
        c.edx = R32(c.ebp);  // 000801E1 mov edx, [ebp]
        Push(c, c.eax);  // 000801E4 push eax
        c.eax = R32(c.esi);  // 000801E5 mov eax, [esi]
        Push(c, c.ecx);  // 000801E7 push ecx
        Push(c, c.edx);  // 000801E8 push edx
        Push(c, c.eax);  // 000801E9 push eax
        CallAt(c, 0x00080230, 0x000801EF);  // 000801EA call 0x00080230
        W32(c.esi, R32(c.esi) + 0x40u);  // 000801EF add dword ptr [esi], 0x40
        c.eax = R32(c.ebp);  // 000801F2 mov eax, [ebp]
        c.esp = c.esp + 0x28u;  // 000801F5 add esp, 0x28
        c.eax = c.eax + 0x4u;  // 000801F8 add eax, 0x04
        W32(c.ebp, c.eax);  // 000801FB mov [ebp], eax
    }
    c.eax = R32(c.edi);  // 000801FE mov eax, [edi]
    c.ebp = R32(c.esp + 0x1Cu);  // 00080200 mov ebp, [esp+0x1C]
    c.edx = R32(c.esp + 0x24u);  // 00080204 mov edx, [esp+0x24]
    c.eax = c.eax + 0xCu;  // 00080208 add eax, 0x0C
    W32(c.edi, c.eax);  // 0008020B mov [edi], eax
    c.eax = R32(c.ebp + 0x4u);  // 0008020D mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00080210 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 00080213 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x24u, c.edx);  // 00080216 mov [esp+0x24], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_00080196;  // 0008021A jl 0x00080196
loc_00080220:
    c.edi = Pop(c);  // 00080220 pop edi
    c.esi = Pop(c);  // 00080221 pop esi
    c.ebp = Pop(c);  // 00080222 pop ebp
    c.ebx = Pop(c);  // 00080223 pop ebx
    c.esp = c.esp + 0x8u;  // 00080224 add esp, 0x08
    return Ret(c, 0x1C);  // 00080227 ret 0x1C
}

// NAL_PackedEntropyFloat_DecodeChannelFrames_00080230 (00080230)
// NAL_Packed8/16EntropyFloat3/4_DecodeChannelFrames (cdecl: readers, out, buffer, -, count, stride, -, &block scale,
// ranges, -; `esp` the entry esp): per component k (`n` of them) count floats decoded to the buffer by the k-th
// entropy reader (NAL_EntropyReader_DecodeFloats, 4 apart, scale *block scale * ranges[0]), each then
// (v + ranges[1]) * ranges[2] clamped to the `wide` (int16) or int8 range and truncated to out + k (+ 2k), `stride`
// apart. The original keeps ranges[1], ranges[2] and the buffer cursor in its buffer, count and ranges argument
// slots; those writes are reproduced. eax as the game leaves it (the last decoder's)
void NAL_PackedEntropyFloat_DecodeChannelFrames_00080230(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 00080230 sub esp, 0x08
    c.eax = R32(c.esp + 0x28u);  // 00080233 mov eax, [esp+0x28]
    Push(c, c.ebx);  // 00080237 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 00080238 mov ebx, [esp+0x18]
    Push(c, c.ebp);  // 0008023C push ebp
    c.ebp = R32(c.esp + 0x18u);  // 0008023D mov ebp, [esp+0x18]
    Push(c, c.esi);  // 00080241 push esi
    c.esi = R32(c.esp + 0x38u);  // 00080242 mov esi, [esp+0x38]
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 00080246 movss xmm0, dword ptr [esi+0x04]
    Push(c, c.edi);  // 0008024B push edi
    c.edi = R32(c.esp + 0x2Cu);  // 0008024C mov edi, [esp+0x2C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00080250 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 00080256 movss xmm0, dword ptr [esi+0x08]
    Push(c, c.ecx);  // 0008025B push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0008025C mov ecx, [esp+0x20]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00080260 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.eax));  // 00080266 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi));  // 0008026A mulss xmm0, [esi]
    W32(c.esp, c.xmm[0].u[0]);  // 0008026E movss [esp], xmm0
    Push(c, c.edi);  // 00080273 push edi
    Push(c, 0x4u);  // 00080274 push 0x04
    Push(c, c.ebx);  // 00080276 push ebx
    W32(c.esp + 0x4Cu, c.ebx);  // 00080277 mov [esp+0x4C], ebx
    CallAt(c, 0x0007CB10, 0x00080280);  // 0008027B call 0x0007CB10
    if (c.edi == 0) goto loc_000802E1;  // 00080282 jz 0x000802E1
    c.eax = c.edi;  // 00080284 mov eax, edi
    goto loc_00080290;  // 00080286 jmp 0x00080290
loc_00080290:
    c.ecx = R32(c.esp + 0x3Cu);  // 00080290 mov ecx, [esp+0x3C]
    LoadSS(c, 0, R32(c.ecx));  // 00080294 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 00080298 addss xmm0, [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 0008029E mulss xmm0, [esp+0x14]
    LoadSS(c, 1, R32(0x83ED84u));  // 000802A4 movss xmm1, dword ptr [0x0083ED84]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 000802AF jbe 0x000802B7
        W8(c.ebp, uint8_t(0x81u));  // 000802B1 mov byte ptr [ebp], 0x81
        goto loc_000802CD;  // 000802B5 jmp 0x000802CD
    }
    if (c.xmm[0].f[0] > F(0x83ED88u)) {  // 000802BE jbe 0x000802C6
        W8(c.ebp, uint8_t(0x7Fu));  // 000802C0 mov byte ptr [ebp], 0x7F
        goto loc_000802CD;  // 000802C4 jmp 0x000802CD
    }
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 000802C6 cvttss2si edx, xmm0
    W8(c.ebp, uint8_t((c.edx & 0xFF)));  // 000802CA mov byte ptr [ebp], dl
loc_000802CD:
    c.ecx = R32(c.esp + 0x3Cu);  // 000802CD mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x30u);  // 000802D1 mov edx, [esp+0x30]
    c.ecx = c.ecx + 0x4u;  // 000802D5 add ecx, 0x04
    c.ebp = c.ebp + c.edx;  // 000802D8 add ebp, edx
    c.eax = c.eax - 1u;  // 000802DA dec eax
    ua = c.eax;
    W32(c.esp + 0x3Cu, c.ecx);  // 000802DB mov [esp+0x3C], ecx
    if (ua != 0) goto loc_00080290;  // 000802DF jnz 0x00080290
loc_000802E1:
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 000802E1 movss xmm0, dword ptr [esi+0x04]
    c.eax = R32(c.esp + 0x38u);  // 000802E6 mov eax, [esp+0x38]
    c.ebp = R32(c.esp + 0x20u);  // 000802EA mov ebp, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 000802EE movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 000802F4 movss xmm0, dword ptr [esi+0x08]
    Push(c, c.ecx);  // 000802F9 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 000802FA mov ecx, [esp+0x20]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 000802FE movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.eax));  // 00080304 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi));  // 00080308 mulss xmm0, [esi]
    W32(c.esp, c.xmm[0].u[0]);  // 0008030C movss [esp], xmm0
    Push(c, c.edi);  // 00080311 push edi
    Push(c, 0x4u);  // 00080312 push 0x04
    Push(c, c.ebx);  // 00080314 push ebx
    c.ecx = c.ecx + 0x10u;  // 00080315 add ecx, 0x10
    c.ebp = c.ebp + 1u;  // 00080318 inc ebp
    W32(c.esp + 0x4Cu, c.ebx);  // 00080319 mov [esp+0x4C], ebx
    CallAt(c, 0x0007CB10, 0x00080322);  // 0008031D call 0x0007CB10
    if (c.edi == 0) goto loc_00080381;  // 00080324 jz 0x00080381
    c.eax = c.edi;  // 00080326 mov eax, edi
    goto loc_00080330;  // 00080328 jmp 0x00080330
loc_00080330:
    c.ecx = R32(c.esp + 0x3Cu);  // 00080330 mov ecx, [esp+0x3C]
    LoadSS(c, 0, R32(c.ecx));  // 00080334 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 00080338 addss xmm0, [esp+0x24]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 0008033E mulss xmm0, [esp+0x2C]
    LoadSS(c, 1, R32(0x83ED84u));  // 00080344 movss xmm1, dword ptr [0x0083ED84]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0008034F jbe 0x00080357
        W8(c.ebp, uint8_t(0x81u));  // 00080351 mov byte ptr [ebp], 0x81
        goto loc_0008036D;  // 00080355 jmp 0x0008036D
    }
    if (c.xmm[0].f[0] > F(0x83ED88u)) {  // 0008035E jbe 0x00080366
        W8(c.ebp, uint8_t(0x7Fu));  // 00080360 mov byte ptr [ebp], 0x7F
        goto loc_0008036D;  // 00080364 jmp 0x0008036D
    }
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00080366 cvttss2si edx, xmm0
    W8(c.ebp, uint8_t((c.edx & 0xFF)));  // 0008036A mov byte ptr [ebp], dl
loc_0008036D:
    c.ecx = R32(c.esp + 0x3Cu);  // 0008036D mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x30u);  // 00080371 mov edx, [esp+0x30]
    c.ecx = c.ecx + 0x4u;  // 00080375 add ecx, 0x04
    c.ebp = c.ebp + c.edx;  // 00080378 add ebp, edx
    c.eax = c.eax - 1u;  // 0008037A dec eax
    ua = c.eax;
    W32(c.esp + 0x3Cu, c.ecx);  // 0008037B mov [esp+0x3C], ecx
    if (ua != 0) goto loc_00080330;  // 0008037F jnz 0x00080330
loc_00080381:
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 00080381 movss xmm0, dword ptr [esi+0x04]
    c.eax = R32(c.esp + 0x38u);  // 00080386 mov eax, [esp+0x38]
    c.ebp = R32(c.esp + 0x20u);  // 0008038A mov ebp, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0008038E movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 00080394 movss xmm0, dword ptr [esi+0x08]
    Push(c, c.ecx);  // 00080399 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0008039A mov ecx, [esp+0x20]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0008039E movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.eax));  // 000803A4 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi));  // 000803A8 mulss xmm0, [esi]
    W32(c.esp, c.xmm[0].u[0]);  // 000803AC movss [esp], xmm0
    Push(c, c.edi);  // 000803B1 push edi
    Push(c, 0x4u);  // 000803B2 push 0x04
    Push(c, c.ebx);  // 000803B4 push ebx
    c.ecx = c.ecx + 0x20u;  // 000803B5 add ecx, 0x20
    c.ebp = c.ebp + 0x2u;  // 000803B8 add ebp, 0x02
    W32(c.esp + 0x4Cu, c.ebx);  // 000803BB mov [esp+0x4C], ebx
    CallAt(c, 0x0007CB10, 0x000803C4);  // 000803BF call 0x0007CB10
    if (c.edi == 0) goto loc_00080421;  // 000803C6 jz 0x00080421
    c.eax = c.edi;  // 000803C8 mov eax, edi
    // 000803CA lea ebx, [ebx] (filler)
loc_000803D0:
    c.ecx = R32(c.esp + 0x3Cu);  // 000803D0 mov ecx, [esp+0x3C]
    LoadSS(c, 0, R32(c.ecx));  // 000803D4 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 000803D8 addss xmm0, [esp+0x24]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 000803DE mulss xmm0, [esp+0x2C]
    LoadSS(c, 1, R32(0x83ED84u));  // 000803E4 movss xmm1, dword ptr [0x0083ED84]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 000803EF jbe 0x000803F7
        W8(c.ebp, uint8_t(0x81u));  // 000803F1 mov byte ptr [ebp], 0x81
        goto loc_0008040D;  // 000803F5 jmp 0x0008040D
    }
    if (c.xmm[0].f[0] > F(0x83ED88u)) {  // 000803FE jbe 0x00080406
        W8(c.ebp, uint8_t(0x7Fu));  // 00080400 mov byte ptr [ebp], 0x7F
        goto loc_0008040D;  // 00080404 jmp 0x0008040D
    }
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00080406 cvttss2si edx, xmm0
    W8(c.ebp, uint8_t((c.edx & 0xFF)));  // 0008040A mov byte ptr [ebp], dl
loc_0008040D:
    c.ecx = R32(c.esp + 0x3Cu);  // 0008040D mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x30u);  // 00080411 mov edx, [esp+0x30]
    c.ecx = c.ecx + 0x4u;  // 00080415 add ecx, 0x04
    c.ebp = c.ebp + c.edx;  // 00080418 add ebp, edx
    c.eax = c.eax - 1u;  // 0008041A dec eax
    ua = c.eax;
    W32(c.esp + 0x3Cu, c.ecx);  // 0008041B mov [esp+0x3C], ecx
    if (ua != 0) goto loc_000803D0;  // 0008041F jnz 0x000803D0
loc_00080421:
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 00080421 movss xmm0, dword ptr [esi+0x04]
    c.eax = R32(c.esp + 0x38u);  // 00080426 mov eax, [esp+0x38]
    c.ebp = R32(c.esp + 0x20u);  // 0008042A mov ebp, [esp+0x20]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0008042E movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 00080434 movss xmm0, dword ptr [esi+0x08]
    Push(c, c.ecx);  // 00080439 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0008043A mov ecx, [esp+0x20]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0008043E movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.eax));  // 00080444 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi));  // 00080448 mulss xmm0, [esi]
    W32(c.esp, c.xmm[0].u[0]);  // 0008044C movss [esp], xmm0
    Push(c, c.edi);  // 00080451 push edi
    Push(c, 0x4u);  // 00080452 push 0x04
    Push(c, c.ebx);  // 00080454 push ebx
    c.ecx = c.ecx + 0x30u;  // 00080455 add ecx, 0x30
    c.ebp = c.ebp + 0x3u;  // 00080458 add ebp, 0x03
    CallAt(c, 0x0007CB10, 0x00080460);  // 0008045B call 0x0007CB10
    if (c.edi == 0) goto loc_000804B5;  // 00080462 jz 0x000804B5
    goto loc_00080470;  // 00080464 jmp 0x00080470
loc_00080470:
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 00080470 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx));  // 00080476 addss xmm0, [ebx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 0008047A mulss xmm0, [esp+0x24]
    LoadSS(c, 1, R32(0x83ED84u));  // 00080480 movss xmm1, dword ptr [0x0083ED84]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0008048B jbe 0x00080493
        W8(c.ebp, uint8_t(0x81u));  // 0008048D mov byte ptr [ebp], 0x81
        goto loc_000804A9;  // 00080491 jmp 0x000804A9
    }
    if (c.xmm[0].f[0] > F(0x83ED88u)) {  // 0008049A jbe 0x000804A2
        W8(c.ebp, uint8_t(0x7Fu));  // 0008049C mov byte ptr [ebp], 0x7F
        goto loc_000804A9;  // 000804A0 jmp 0x000804A9
    }
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 000804A2 cvttss2si ecx, xmm0
    W8(c.ebp, uint8_t((c.ecx & 0xFF)));  // 000804A6 mov byte ptr [ebp], cl
loc_000804A9:
    c.ecx = R32(c.esp + 0x30u);  // 000804A9 mov ecx, [esp+0x30]
    c.ebx = c.ebx + 0x4u;  // 000804AD add ebx, 0x04
    c.ebp = c.ebp + c.ecx;  // 000804B0 add ebp, ecx
    c.edi = c.edi - 1u;  // 000804B2 dec edi
    if (c.edi != 0) goto loc_00080470;  // 000804B3 jnz 0x00080470
loc_000804B5:
    c.edi = Pop(c);  // 000804B5 pop edi
    c.esi = Pop(c);  // 000804B6 pop esi
    c.ebp = Pop(c);  // 000804B7 pop ebp
    c.ebx = Pop(c);  // 000804B8 pop ebx
    c.esp = c.esp + 0x8u;  // 000804B9 add esp, 0x08
    return Ret(c);  // 000804BC ret
}

// NAL_PackedEntropyFloat_DecodeChannelBlock_00080590 (00080590)
// NAL_Packed8EntropyFloat3/4_DecodeChannelBlock, NAL_Packed16EntropyFloat4_DecodeChannelBlock (cdecl: out, &stream,
// count, stride, -, &scale, ranges; `esp` the entry esp): per component a byte-length-prefixed entropy stream at the
// stream cursor, read by a reader on the game's frame (0x10 each, the last just below the entry esp) with
// NAL_EntropyReader_DecodeFloats (into the buffer at 0x906820, count values, scale times ranges[0]); each value
// (v + ranges[1]) * ranges[2] saturated to a byte or short (`width`) at out + component, stride apart. The game keeps
// the length in the &stream slot's low byte, the buffer cursor in the ranges slot (the out slot for the last
// component) and later components' bias and scale in the count and ranges slots. eax the cursor, or the last length
// for count 0
void NAL_PackedEntropyFloat_DecodeChannelBlock_00080590(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x48u;  // 00080590 sub esp, 0x48
    Push(c, c.ebx);  // 00080593 push ebx
    c.ebx = R32(c.esp + 0x50u);  // 00080594 mov ebx, [esp+0x50]
    Push(c, c.ebp);  // 00080598 push ebp
    c.ebp = R32(c.esp + 0x5Cu);  // 00080599 mov ebp, [esp+0x5C]
    Push(c, c.esi);  // 0008059D push esi
    c.esi = R32(c.esp + 0x5Cu);  // 0008059E mov esi, [esp+0x5C]
    c.eax = R32(c.esi);  // 000805A2 mov eax, [esi]
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 000805A4 mov cl, byte ptr [eax]
    Push(c, c.edi);  // 000805A6 push edi
    c.edi = R32(c.esp + 0x74u);  // 000805A7 mov edi, [esp+0x74]
    c.edx = c.eax;  // 000805AB mov edx, eax
    c.edx = c.edx + 1u;  // 000805AD inc edx
    W32(c.esi, c.edx);  // 000805AE mov [esi], edx
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 000805B0 movss xmm0, dword ptr [edi+0x04]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000805B5 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 000805BB movss xmm0, dword ptr [edi+0x08]
    c.eax = c.edx;  // 000805C0 mov eax, edx
    c.edx = R32(c.esp + 0x70u);  // 000805C2 mov edx, [esp+0x70]
    Push(c, c.ecx);  // 000805C6 push ecx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 000805C7 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.edx));  // 000805CD movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 000805D1 mulss xmm0, [edi]
    W32(c.esp, c.xmm[0].u[0]);  // 000805D5 movss [esp], xmm0
    Push(c, c.ebp);  // 000805DA push ebp
    Push(c, 0x4u);  // 000805DB push 0x04
    W8(c.esp + 0x6Cu, uint8_t((c.ecx & 0xFF)));  // 000805DD mov byte ptr [esp+0x6C], cl
    Push(c, 0x906820u);  // 000805E1 push 0x906820
    c.ecx = c.esp + 0x28u;  // 000805E6 lea ecx, [esp+0x28]
    W32(c.esp + 0x28u, c.eax);  // 000805EA mov [esp+0x28], eax
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 000805EE mov byte ptr [esp+0x2C], 0x00
    W8(c.esp + 0x2Du, uint8_t(0xFFu));  // 000805F3 mov byte ptr [esp+0x2D], 0xFF
    W16(c.esp + 0x2Eu, uint16_t(0x0u));  // 000805F8 mov word ptr [esp+0x2E], 0x00
    W32(c.esp + 0x84u, 0x906820u);  // 000805FF mov dword ptr [esp+0x84], 0x906820
    CallAt(c, 0x0007CB10, 0x0008060F);  // 0008060A call 0x0007CB10
    if (c.ebp == 0) goto loc_0008066E;  // 00080611 jz 0x0008066E
    c.eax = c.ebp;  // 00080613 mov eax, ebp
    goto loc_00080620;  // 00080615 jmp 0x00080620
loc_00080620:
    c.ecx = R32(c.esp + 0x74u);  // 00080620 mov ecx, [esp+0x74]
    LoadSS(c, 0, R32(c.ecx));  // 00080624 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 00080628 addss xmm0, [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 0008062E mulss xmm0, [esp+0x14]
    LoadSS(c, 1, R32(0x83ED84u));  // 00080634 movss xmm1, dword ptr [0x0083ED84]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0008063F jbe 0x00080646
        W8(c.ebx, uint8_t(0x81u));  // 00080641 mov byte ptr [ebx], 0x81
        goto loc_0008065A;  // 00080644 jmp 0x0008065A
    }
    if (c.xmm[0].f[0] > F(0x83ED88u)) {  // 0008064D jbe 0x00080654
        W8(c.ebx, uint8_t(0x7Fu));  // 0008064F mov byte ptr [ebx], 0x7F
        goto loc_0008065A;  // 00080652 jmp 0x0008065A
    }
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00080654 cvttss2si edx, xmm0
    W8(c.ebx, uint8_t((c.edx & 0xFF)));  // 00080658 mov byte ptr [ebx], dl
loc_0008065A:
    c.ecx = R32(c.esp + 0x74u);  // 0008065A mov ecx, [esp+0x74]
    c.edx = R32(c.esp + 0x68u);  // 0008065E mov edx, [esp+0x68]
    c.ecx = c.ecx + 0x4u;  // 00080662 add ecx, 0x04
    c.ebx = c.ebx + c.edx;  // 00080665 add ebx, edx
    c.eax = c.eax - 1u;  // 00080667 dec eax
    ua = c.eax;
    W32(c.esp + 0x74u, c.ecx);  // 00080668 mov [esp+0x74], ecx
    if (ua != 0) goto loc_00080620;  // 0008066C jnz 0x00080620
loc_0008066E:
    c.eax = uint32_t(R8(c.esp + 0x60u));  // 0008066E movzx eax, byte ptr [esp+0x60]
    c.ebx = R32(c.esi);  // 00080673 mov ebx, [esi]
    c.ebx = c.ebx + c.eax;  // 00080675 add ebx, eax
    W32(c.esi, c.ebx);  // 00080677 mov [esi], ebx
    c.eax = c.ebx;  // 00080679 mov eax, ebx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0008067B mov cl, byte ptr [eax]
    c.edx = c.ebx;  // 0008067D mov edx, ebx
    c.ebx = R32(c.esp + 0x5Cu);  // 0008067F mov ebx, [esp+0x5C]
    c.edx = c.edx + 1u;  // 00080683 inc edx
    W32(c.esi, c.edx);  // 00080684 mov [esi], edx
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 00080686 movss xmm0, dword ptr [edi+0x04]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0008068B movss [esp+0x64], xmm0
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 00080691 movss xmm0, dword ptr [edi+0x08]
    c.eax = c.edx;  // 00080696 mov eax, edx
    c.edx = R32(c.esp + 0x70u);  // 00080698 mov edx, [esp+0x70]
    Push(c, c.ecx);  // 0008069C push ecx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0008069D movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.edx));  // 000806A3 movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 000806A7 mulss xmm0, [edi]
    W32(c.esp, c.xmm[0].u[0]);  // 000806AB movss [esp], xmm0
    Push(c, c.ebp);  // 000806B0 push ebp
    Push(c, 0x4u);  // 000806B1 push 0x04
    W8(c.esp + 0x6Cu, uint8_t((c.ecx & 0xFF)));  // 000806B3 mov byte ptr [esp+0x6C], cl
    Push(c, 0x906820u);  // 000806B7 push 0x906820
    c.ecx = c.esp + 0x38u;  // 000806BC lea ecx, [esp+0x38]
    W32(c.esp + 0x38u, c.eax);  // 000806C0 mov [esp+0x38], eax
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 000806C4 mov byte ptr [esp+0x3C], 0x00
    W8(c.esp + 0x3Du, uint8_t(0xFFu));  // 000806C9 mov byte ptr [esp+0x3D], 0xFF
    W16(c.esp + 0x3Eu, uint16_t(0x0u));  // 000806CE mov word ptr [esp+0x3E], 0x00
    c.ebx = c.ebx + 1u;  // 000806D5 inc ebx
    W32(c.esp + 0x84u, 0x906820u);  // 000806D6 mov dword ptr [esp+0x84], 0x906820
    CallAt(c, 0x0007CB10, 0x000806E6);  // 000806E1 call 0x0007CB10
    if (c.ebp == 0) goto loc_0008073E;  // 000806E8 jz 0x0008073E
    c.eax = c.ebp;  // 000806EA mov eax, ebp
    // 000806EC lea esp, [esp] (filler)
loc_000806F0:
    c.ecx = R32(c.esp + 0x74u);  // 000806F0 mov ecx, [esp+0x74]
    LoadSS(c, 0, R32(c.ecx));  // 000806F4 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x64u));  // 000806F8 addss xmm0, [esp+0x64]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 000806FE mulss xmm0, [esp+0x14]
    LoadSS(c, 1, R32(0x83ED84u));  // 00080704 movss xmm1, dword ptr [0x0083ED84]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0008070F jbe 0x00080716
        W8(c.ebx, uint8_t(0x81u));  // 00080711 mov byte ptr [ebx], 0x81
        goto loc_0008072A;  // 00080714 jmp 0x0008072A
    }
    if (c.xmm[0].f[0] > F(0x83ED88u)) {  // 0008071D jbe 0x00080724
        W8(c.ebx, uint8_t(0x7Fu));  // 0008071F mov byte ptr [ebx], 0x7F
        goto loc_0008072A;  // 00080722 jmp 0x0008072A
    }
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00080724 cvttss2si edx, xmm0
    W8(c.ebx, uint8_t((c.edx & 0xFF)));  // 00080728 mov byte ptr [ebx], dl
loc_0008072A:
    c.ecx = R32(c.esp + 0x74u);  // 0008072A mov ecx, [esp+0x74]
    c.edx = R32(c.esp + 0x68u);  // 0008072E mov edx, [esp+0x68]
    c.ecx = c.ecx + 0x4u;  // 00080732 add ecx, 0x04
    c.ebx = c.ebx + c.edx;  // 00080735 add ebx, edx
    c.eax = c.eax - 1u;  // 00080737 dec eax
    ua = c.eax;
    W32(c.esp + 0x74u, c.ecx);  // 00080738 mov [esp+0x74], ecx
    if (ua != 0) goto loc_000806F0;  // 0008073C jnz 0x000806F0
loc_0008073E:
    c.eax = uint32_t(R8(c.esp + 0x60u));  // 0008073E movzx eax, byte ptr [esp+0x60]
    c.ebx = R32(c.esi);  // 00080743 mov ebx, [esi]
    c.ebx = c.ebx + c.eax;  // 00080745 add ebx, eax
    W32(c.esi, c.ebx);  // 00080747 mov [esi], ebx
    c.eax = c.ebx;  // 00080749 mov eax, ebx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0008074B mov cl, byte ptr [eax]
    c.edx = c.ebx;  // 0008074D mov edx, ebx
    c.ebx = R32(c.esp + 0x5Cu);  // 0008074F mov ebx, [esp+0x5C]
    c.edx = c.edx + 1u;  // 00080753 inc edx
    W32(c.esi, c.edx);  // 00080754 mov [esi], edx
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 00080756 movss xmm0, dword ptr [edi+0x04]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0008075B movss [esp+0x64], xmm0
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 00080761 movss xmm0, dword ptr [edi+0x08]
    c.eax = c.edx;  // 00080766 mov eax, edx
    c.edx = R32(c.esp + 0x70u);  // 00080768 mov edx, [esp+0x70]
    Push(c, c.ecx);  // 0008076C push ecx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0008076D movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.edx));  // 00080773 movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 00080777 mulss xmm0, [edi]
    W32(c.esp, c.xmm[0].u[0]);  // 0008077B movss [esp], xmm0
    Push(c, c.ebp);  // 00080780 push ebp
    Push(c, 0x4u);  // 00080781 push 0x04
    W8(c.esp + 0x6Cu, uint8_t((c.ecx & 0xFF)));  // 00080783 mov byte ptr [esp+0x6C], cl
    Push(c, 0x906820u);  // 00080787 push 0x906820
    c.ecx = c.esp + 0x48u;  // 0008078C lea ecx, [esp+0x48]
    W32(c.esp + 0x48u, c.eax);  // 00080790 mov [esp+0x48], eax
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 00080794 mov byte ptr [esp+0x4C], 0x00
    W8(c.esp + 0x4Du, uint8_t(0xFFu));  // 00080799 mov byte ptr [esp+0x4D], 0xFF
    W16(c.esp + 0x4Eu, uint16_t(0x0u));  // 0008079E mov word ptr [esp+0x4E], 0x00
    c.ebx = c.ebx + 0x2u;  // 000807A5 add ebx, 0x02
    W32(c.esp + 0x84u, 0x906820u);  // 000807A8 mov dword ptr [esp+0x84], 0x906820
    CallAt(c, 0x0007CB10, 0x000807B8);  // 000807B3 call 0x0007CB10
    if (c.ebp == 0) goto loc_0008080E;  // 000807BA jz 0x0008080E
    c.eax = c.ebp;  // 000807BC mov eax, ebp
    // 000807BE mov edi, edi (filler)
loc_000807C0:
    c.ecx = R32(c.esp + 0x74u);  // 000807C0 mov ecx, [esp+0x74]
    LoadSS(c, 0, R32(c.ecx));  // 000807C4 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x64u));  // 000807C8 addss xmm0, [esp+0x64]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 000807CE mulss xmm0, [esp+0x14]
    LoadSS(c, 1, R32(0x83ED84u));  // 000807D4 movss xmm1, dword ptr [0x0083ED84]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 000807DF jbe 0x000807E6
        W8(c.ebx, uint8_t(0x81u));  // 000807E1 mov byte ptr [ebx], 0x81
        goto loc_000807FA;  // 000807E4 jmp 0x000807FA
    }
    if (c.xmm[0].f[0] > F(0x83ED88u)) {  // 000807ED jbe 0x000807F4
        W8(c.ebx, uint8_t(0x7Fu));  // 000807EF mov byte ptr [ebx], 0x7F
        goto loc_000807FA;  // 000807F2 jmp 0x000807FA
    }
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 000807F4 cvttss2si edx, xmm0
    W8(c.ebx, uint8_t((c.edx & 0xFF)));  // 000807F8 mov byte ptr [ebx], dl
loc_000807FA:
    c.ecx = R32(c.esp + 0x74u);  // 000807FA mov ecx, [esp+0x74]
    c.edx = R32(c.esp + 0x68u);  // 000807FE mov edx, [esp+0x68]
    c.ecx = c.ecx + 0x4u;  // 00080802 add ecx, 0x04
    c.ebx = c.ebx + c.edx;  // 00080805 add ebx, edx
    c.eax = c.eax - 1u;  // 00080807 dec eax
    ua = c.eax;
    W32(c.esp + 0x74u, c.ecx);  // 00080808 mov [esp+0x74], ecx
    if (ua != 0) goto loc_000807C0;  // 0008080C jnz 0x000807C0
loc_0008080E:
    c.eax = uint32_t(R8(c.esp + 0x60u));  // 0008080E movzx eax, byte ptr [esp+0x60]
    c.edx = R32(c.esi);  // 00080813 mov edx, [esi]
    c.ebx = R32(c.esp + 0x5Cu);  // 00080815 mov ebx, [esp+0x5C]
    c.edx = c.edx + c.eax;  // 00080819 add edx, eax
    W32(c.esi, c.edx);  // 0008081B mov [esi], edx
    c.eax = c.edx;  // 0008081D mov eax, edx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0008081F mov cl, byte ptr [eax]
    W8(c.esp + 0x60u, uint8_t((c.ecx & 0xFF)));  // 00080821 mov byte ptr [esp+0x60], cl
    c.ecx = c.edx;  // 00080825 mov ecx, edx
    c.edx = R32(c.esp + 0x70u);  // 00080827 mov edx, [esp+0x70]
    c.ecx = c.ecx + 1u;  // 0008082B inc ecx
    W32(c.esi, c.ecx);  // 0008082C mov [esi], ecx
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 0008082E movss xmm0, dword ptr [edi+0x04]
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00080833 movss [esp+0x74], xmm0
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 00080839 movss xmm0, dword ptr [edi+0x08]
    Push(c, c.ecx);  // 0008083E push ecx
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0008083F movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(c.edx));  // 00080845 movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 00080849 mulss xmm0, [edi]
    W32(c.esp, c.xmm[0].u[0]);  // 0008084D movss [esp], xmm0
    Push(c, c.ebp);  // 00080852 push ebp
    c.edi = 0x4u;  // 00080853 mov edi, 0x04
    c.eax = c.ecx;  // 00080858 mov eax, ecx
    Push(c, c.edi);  // 0008085A push edi
    Push(c, 0x906820u);  // 0008085B push 0x906820
    c.ecx = c.esp + 0x58u;  // 00080860 lea ecx, [esp+0x58]
    W32(c.esp + 0x58u, c.eax);  // 00080864 mov [esp+0x58], eax
    W8(c.esp + 0x5Cu, uint8_t(0x0u));  // 00080868 mov byte ptr [esp+0x5C], 0x00
    W8(c.esp + 0x5Du, uint8_t(0xFFu));  // 0008086D mov byte ptr [esp+0x5D], 0xFF
    W16(c.esp + 0x5Eu, uint16_t(0x0u));  // 00080872 mov word ptr [esp+0x5E], 0x00
    c.ebx = c.ebx + 0x3u;  // 00080879 add ebx, 0x03
    W32(c.esp + 0x6Cu, 0x906820u);  // 0008087C mov dword ptr [esp+0x6C], 0x906820
    CallAt(c, 0x0007CB10, 0x00080889);  // 00080884 call 0x0007CB10
    if (c.ebp == 0) goto loc_000808F0;  // 0008088B jz 0x000808F0
    // 0008088D lea ecx, [ecx] (filler)
loc_00080890:
    c.eax = R32(c.esp + 0x5Cu);  // 00080890 mov eax, [esp+0x5C]
    LoadSS(c, 0, R32(c.eax));  // 00080894 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x74u));  // 00080898 addss xmm0, [esp+0x74]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x64u));  // 0008089E mulss xmm0, [esp+0x64]
    LoadSS(c, 1, R32(0x83ED84u));  // 000808A4 movss xmm1, dword ptr [0x0083ED84]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 000808AF jbe 0x000808B6
        W8(c.ebx, uint8_t(0x81u));  // 000808B1 mov byte ptr [ebx], 0x81
        goto loc_000808CA;  // 000808B4 jmp 0x000808CA
    }
    if (c.xmm[0].f[0] > F(0x83ED88u)) {  // 000808BD jbe 0x000808C4
        W8(c.ebx, uint8_t(0x7Fu));  // 000808BF mov byte ptr [ebx], 0x7F
        goto loc_000808CA;  // 000808C2 jmp 0x000808CA
    }
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 000808C4 cvttss2si ecx, xmm0
    W8(c.ebx, uint8_t((c.ecx & 0xFF)));  // 000808C8 mov byte ptr [ebx], cl
loc_000808CA:
    c.edx = R32(c.esp + 0x5Cu);  // 000808CA mov edx, [esp+0x5C]
    c.ecx = R32(c.esp + 0x68u);  // 000808CE mov ecx, [esp+0x68]
    c.edx = c.edx + c.edi;  // 000808D2 add edx, edi
    c.ebx = c.ebx + c.ecx;  // 000808D4 add ebx, ecx
    c.ebp = c.ebp - 1u;  // 000808D6 dec ebp
    ua = c.ebp;
    W32(c.esp + 0x5Cu, c.edx);  // 000808D7 mov [esp+0x5C], edx
    if (ua != 0) goto loc_00080890;  // 000808DB jnz 0x00080890
    c.edx = uint32_t(R8(c.esp + 0x60u));  // 000808DD movzx edx, byte ptr [esp+0x60]
    c.eax = R32(c.esi);  // 000808E2 mov eax, [esi]
    c.edi = Pop(c);  // 000808E4 pop edi
    c.eax = c.eax + c.edx;  // 000808E5 add eax, edx
    W32(c.esi, c.eax);  // 000808E7 mov [esi], eax
    c.esi = Pop(c);  // 000808E9 pop esi
    c.ebp = Pop(c);  // 000808EA pop ebp
    c.ebx = Pop(c);  // 000808EB pop ebx
    c.esp = c.esp + 0x48u;  // 000808EC add esp, 0x48
    return Ret(c);  // 000808EF ret
loc_000808F0:
    c.eax = uint32_t(R8(c.esp + 0x60u));  // 000808F0 movzx eax, byte ptr [esp+0x60]
    c.ecx = R32(c.esi);  // 000808F5 mov ecx, [esi]
    c.edi = Pop(c);  // 000808F7 pop edi
    c.ecx = c.ecx + c.eax;  // 000808F8 add ecx, eax
    W32(c.esi, c.ecx);  // 000808FA mov [esi], ecx
    c.esi = Pop(c);  // 000808FC pop esi
    c.ebp = Pop(c);  // 000808FD pop ebp
    c.ebx = Pop(c);  // 000808FE pop ebx
    c.esp = c.esp + 0x48u;  // 000808FF add esp, 0x48
    return Ret(c);  // 00080902 ret
}

// NAL_EntropyStreams4_SkipBlock_00080910 (00080910)
// NAL_Packed8EntropyFloat4_SkipBlock / NAL_Packed16EntropyFloat4_SkipBlock / NAL_EntropyPosOri_SkipBlock: the
// cursor aligned (align 1: not at all), the static streams aligned (B + 4); per active channel four prefixed streams
// skipped at the stream cursor and the cursor on by `step`; stream A `a_step` per channel. The group
void NAL_EntropyStreams4_SkipBlock_00080910(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00080910 sub esp, 0x08
    Push(c, c.ebx);  // 00080913 push ebx
    Push(c, c.ebp);  // 00080914 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 00080915 mov ebp, [esp+0x14]
    c.ebx = R32(c.ebp + 0xCu);  // 00080919 mov ebx, [ebp+0x0C]
    Push(c, c.esi);  // 0008091C push esi
    c.esi = R32(c.ebp + 0x8u);  // 0008091D mov esi, [ebp+0x08]
    Push(c, c.edi);  // 00080920 push edi
    c.edi = R32(c.ebx);  // 00080921 mov edi, [ebx]
    c.edi = c.edi + 0x3u;  // 00080923 add edi, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 00080926 and edi, 0xFFFFFFFC
    W32(c.ebx, c.edi);  // 00080929 mov [ebx], edi
    c.eax = R32(c.esi);  // 0008092B mov eax, [esi]
    c.ecx = c.edi + 0x4u;  // 0008092D lea ecx, [edi+0x04]
    W32(c.ebx, c.ecx);  // 00080930 mov [ebx], ecx
    c.edx = R32(c.esi);  // 00080932 mov edx, [esi]
    c.edx = c.edx + 0x3u;  // 00080934 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 00080937 and edx, 0xFFFFFFFC
    W32(c.esi, c.edx);  // 0008093A mov [esi], edx
    W32(c.esp + 0x14u, c.eax);  // 0008093C mov [esp+0x14], eax
    c.eax = R32(c.ebp + 0x4u);  // 00080940 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00080943 mov ecx, [eax+0x28]
    c.edx = 0u;  // 00080946 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 0008094A mov [esp+0x10], edx
    if (int32_t(ua) <= 0) goto loc_000809BC;  // 0008094E jle 0x000809BC
loc_00080950:
    c.ecx = R32(c.eax + 0x24u);  // 00080950 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 00080953 add ecx, edx
    c.eax = c.ecx;  // 00080955 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00080957 cdq
    c.edx = c.edx & 0x1Fu;  // 00080958 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0008095B add eax, edx
    c.edx = R32(c.ebp);  // 0008095D mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 00080960 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00080963 and ecx, 0x1F
    c.ebp = 0x1u;  // 00080966 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0008096B shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0008096D sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00080973 jz 0x0008099E
        c.eax = R32(c.ebx);  // 00080975 mov eax, [ebx]
        c.ecx = R32(c.esi);  // 00080977 mov ecx, [esi]
        c.edx = R32(c.esp + 0x14u);  // 00080979 mov edx, [esp+0x14]
        Push(c, c.eax);  // 0008097D push eax
        c.eax = R32(c.esp + 0x2Cu);  // 0008097E mov eax, [esp+0x2C]
        Push(c, c.ecx);  // 00080982 push ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 00080983 mov ecx, [esp+0x2C]
        Push(c, c.edi);  // 00080987 push edi
        Push(c, c.edx);  // 00080988 push edx
        Push(c, c.eax);  // 00080989 push eax
        Push(c, c.ecx);  // 0008098A push ecx
        CallAt(c, 0x000809D0, 0x00080990);  // 0008098B call 0x000809D0
        c.eax = R32(c.esp + 0x38u);  // 00080990 mov eax, [esp+0x38]
        c.ecx = R32(c.eax);  // 00080994 mov ecx, [eax]
        c.esp = c.esp + 0x18u;  // 00080996 add esp, 0x18
        c.ecx = c.ecx + 0x4u;  // 00080999 add ecx, 0x04
        W32(c.eax, c.ecx);  // 0008099C mov [eax], ecx
    }
    c.eax = R32(c.esi);  // 0008099E mov eax, [esi]
    c.ebp = R32(c.esp + 0x1Cu);  // 000809A0 mov ebp, [esp+0x1C]
    c.edx = R32(c.esp + 0x10u);  // 000809A4 mov edx, [esp+0x10]
    c.eax = c.eax + 0xCu;  // 000809A8 add eax, 0x0C
    W32(c.esi, c.eax);  // 000809AB mov [esi], eax
    c.eax = R32(c.ebp + 0x4u);  // 000809AD mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 000809B0 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 000809B3 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 000809B6 mov [esp+0x10], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_00080950;  // 000809BA jl 0x00080950
loc_000809BC:
    c.edi = Pop(c);  // 000809BC pop edi
    c.esi = Pop(c);  // 000809BD pop esi
    c.ebp = Pop(c);  // 000809BE pop ebp
    c.ebx = Pop(c);  // 000809BF pop ebx
    c.esp = c.esp + 0x8u;  // 000809C0 add esp, 0x08
    return Ret(c, 0x10);  // 000809C3 ret 0x10
}

// NAL_SkipPrefixedStreams4 (000809D0)
// NAL_SkipPrefixedStreams4: four length-prefixed byte streams skipped at the cursor (the argument's slot)
void NAL_SkipPrefixedStreams4(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000809D0 mov eax, [esp+0x04]
    c.ecx = R32(c.eax);  // 000809D4 mov ecx, [eax]
    c.edx = uint32_t(R8(c.ecx));  // 000809D6 movzx edx, byte ptr [ecx]
    c.edx = c.edx + 1u;  // 000809D9 inc edx
    c.ecx = c.ecx + c.edx;  // 000809DA add ecx, edx
    W32(c.eax, c.ecx);  // 000809DC mov [eax], ecx
    c.ecx = uint32_t(R8(c.ecx));  // 000809DE movzx ecx, byte ptr [ecx]
    c.edx = R32(c.eax);  // 000809E1 mov edx, [eax]
    c.ecx = c.ecx + 1u;  // 000809E3 inc ecx
    c.edx = c.edx + c.ecx;  // 000809E4 add edx, ecx
    W32(c.eax, c.edx);  // 000809E6 mov [eax], edx
    c.ecx = c.edx;  // 000809E8 mov ecx, edx
    c.edx = uint32_t(R8(c.ecx));  // 000809EA movzx edx, byte ptr [ecx]
    c.edx = c.edx + 1u;  // 000809ED inc edx
    c.ecx = c.ecx + c.edx;  // 000809EE add ecx, edx
    W32(c.eax, c.ecx);  // 000809F0 mov [eax], ecx
    c.ecx = uint32_t(R8(c.ecx));  // 000809F2 movzx ecx, byte ptr [ecx]
    c.edx = R32(c.eax);  // 000809F5 mov edx, [eax]
    c.ecx = c.ecx + 1u;  // 000809F7 inc ecx
    c.edx = c.edx + c.ecx;  // 000809F8 add edx, ecx
    W32(c.eax, c.edx);  // 000809FA mov [eax], edx
    return Ret(c);  // 000809FC ret
}

// NAL_PackedEntropyFloat_Evaluate_00080A00 (00080A00)
// NAL_Packed8/16EntropyFloat3/4_Evaluate (stdcall: context, pose, &cursor, defaults, offsets; `esp` the entry esp):
// the cursor aligned to `align` (1: not at all), the static streams aligned (B + 4, its first float the block
// scale; stream A's start kept); for each channel with an offset (>= 0) the cached value at the cursor (active:
// `decoder` (pose + offset, cursor, A's start, block scale, A, B), the cursor on by `step`) or the `size`-byte
// default at that offset copied to the pose at it; an active channel without one only moves the cursor; stream A 12
// per channel. The channel index (+ 1 after each) in the context's argument slot. The group
void NAL_PackedEntropyFloat_Evaluate_00080A00(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 00080A00 sub esp, 0x10
    Push(c, c.ebx);  // 00080A03 push ebx
    Push(c, c.esi);  // 00080A04 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 00080A05 mov esi, [esp+0x1C]
    c.ecx = R32(c.esi + 0xCu);  // 00080A09 mov ecx, [esi+0x0C]
    c.eax = R32(c.ecx);  // 00080A0C mov eax, [ecx]
    c.ebx = R32(c.esi + 0x8u);  // 00080A0E mov ebx, [esi+0x08]
    c.eax = c.eax + 0x3u;  // 00080A11 add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 00080A14 and eax, 0xFFFFFFFC
    W32(c.ecx, c.eax);  // 00080A17 mov [ecx], eax
    c.edx = R32(c.ebx);  // 00080A19 mov edx, [ebx]
    W32(c.esp + 0xCu, c.eax);  // 00080A1B mov [esp+0x0C], eax
    c.eax = c.eax + 0x4u;  // 00080A1F add eax, 0x04
    W32(c.ecx, c.eax);  // 00080A22 mov [ecx], eax
    c.eax = R32(c.ebx);  // 00080A24 mov eax, [ebx]
    c.eax = c.eax + 0x3u;  // 00080A26 add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 00080A29 and eax, 0xFFFFFFFC
    W32(c.ebx, c.eax);  // 00080A2C mov [ebx], eax
    c.eax = R32(c.esi + 0x4u);  // 00080A2E mov eax, [esi+0x04]
    W32(c.esp + 0x8u, c.ecx);  // 00080A31 mov [esp+0x08], ecx
    c.ecx = R32(c.eax + 0x28u);  // 00080A35 mov ecx, [eax+0x28]
    W32(c.esp + 0x10u, c.edx);  // 00080A38 mov [esp+0x10], edx
    c.edx = 0u;  // 00080A3C xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x1Cu, c.edx);  // 00080A40 mov [esp+0x1C], edx
    if (int32_t(ua) <= 0) goto loc_00080B20;  // 00080A44 jle 0x00080B20
    Push(c, c.ebp);  // 00080A4A push ebp
    c.ebp = R32(c.esp + 0x28u);  // 00080A4B mov ebp, [esp+0x28]
    Push(c, c.edi);  // 00080A4F push edi
loc_00080A50:
    c.ecx = R32(c.eax + 0x24u);  // 00080A50 mov ecx, [eax+0x24]
    c.edi = R32(c.esp + 0x34u);  // 00080A53 mov edi, [esp+0x34]
    c.ecx = c.ecx + c.edx;  // 00080A57 add ecx, edx
    if (int32_t(R32(c.edi + c.ecx * 4)) >= int32_t(0x0u)) {  // 00080A5D jl 0x00080ADD
        c.eax = R32(c.esi + 0x4u);  // 00080A5F mov eax, [esi+0x04]
        c.ecx = R32(c.eax + 0x24u);  // 00080A62 mov ecx, [eax+0x24]
        c.ecx = c.ecx + c.edx;  // 00080A65 add ecx, edx
        c.eax = R32(c.edi + c.ecx * 4);  // 00080A67 mov eax, [edi+ecx*4]
        c.edx = R32(c.esp + 0x30u);  // 00080A6A mov edx, [esp+0x30]
        c.edx = c.edx + c.eax;  // 00080A6E add edx, eax
        W32(c.esp + 0x1Cu, c.edx);  // 00080A70 mov [esp+0x1C], edx
        c.edx = R32(c.esp + 0x28u);  // 00080A74 mov edx, [esp+0x28]
        c.edi = c.eax + c.edx * 1;  // 00080A78 lea edi, [eax+edx*1]
        c.eax = c.ecx;  // 00080A7B mov eax, ecx
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00080A7D cdq
        c.edx = c.edx & 0x1Fu;  // 00080A7E and edx, 0x1F
        c.eax = c.eax + c.edx;  // 00080A81 add eax, edx
        c.edx = R32(c.esi);  // 00080A83 mov edx, [esi]
        c.edx = R32(c.edx + 0x54u);  // 00080A85 mov edx, [edx+0x54]
        c.ecx = c.ecx & 0x1Fu;  // 00080A88 and ecx, 0x1F
        c.ebp = 0x1u;  // 00080A8B mov ebp, 0x01
        c.ebp = c.ebp << (c.ecx & 31);  // 00080A90 shl ebp, cl
        c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00080A92 sar eax, 0x05
        ua = R32(c.edx + c.eax * 4); ub = c.ebp;
        c.ebp = R32(c.esp + 0x2Cu);  // 00080A98 mov ebp, [esp+0x2C]
        if ((ua & ub) != 0) {  // 00080A9C jz 0x00080AC1
            c.eax = R32(c.esp + 0x10u);  // 00080A9E mov eax, [esp+0x10]
            c.ecx = R32(c.eax);  // 00080AA2 mov ecx, [eax]
            c.edx = R32(c.ebx);  // 00080AA4 mov edx, [ebx]
            c.eax = R32(c.esp + 0x14u);  // 00080AA6 mov eax, [esp+0x14]
            Push(c, c.ecx);  // 00080AAA push ecx
            c.ecx = R32(c.esp + 0x1Cu);  // 00080AAB mov ecx, [esp+0x1C]
            Push(c, c.edx);  // 00080AAF push edx
            c.edx = R32(c.ebp);  // 00080AB0 mov edx, [ebp]
            Push(c, c.eax);  // 00080AB3 push eax
            Push(c, c.ecx);  // 00080AB4 push ecx
            Push(c, c.edx);  // 00080AB5 push edx
            Push(c, c.edi);  // 00080AB6 push edi
            CallAt(c, 0x00080B30, 0x00080ABC);  // 00080AB7 call 0x00080B30
            c.esp = c.esp + 0x18u;  // 00080ABC add esp, 0x18
            goto loc_00080AFC;  // 00080ABF jmp 0x00080AFC
        }
        c.eax = R32(c.esp + 0x1Cu);  // 00080AC1 mov eax, [esp+0x1C]
        c.ecx = R32(c.eax);  // 00080AC5 mov ecx, [eax]
        W32(c.edi, c.ecx);  // 00080AC7 mov [edi], ecx
        c.edx = R32(c.eax + 0x4u);  // 00080AC9 mov edx, [eax+0x04]
        W32(c.edi + 0x4u, c.edx);  // 00080ACC mov [edi+0x04], edx
        c.ecx = R32(c.eax + 0x8u);  // 00080ACF mov ecx, [eax+0x08]
        W32(c.edi + 0x8u, c.ecx);  // 00080AD2 mov [edi+0x08], ecx
        c.edx = R32(c.eax + 0xCu);  // 00080AD5 mov edx, [eax+0x0C]
        W32(c.edi + 0xCu, c.edx);  // 00080AD8 mov [edi+0x0C], edx
        goto loc_00080B00;  // 00080ADB jmp 0x00080B00
    }
    c.eax = c.ecx;  // 00080ADD mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00080ADF cdq
    c.edx = c.edx & 0x1Fu;  // 00080AE0 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00080AE3 add eax, edx
    c.edx = R32(c.esi);  // 00080AE5 mov edx, [esi]
    c.edx = R32(c.edx + 0x54u);  // 00080AE7 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00080AEA and ecx, 0x1F
    c.edi = 0x1u;  // 00080AED mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 00080AF2 shl edi, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00080AF4 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.edi) == 0) goto loc_00080B00;  // 00080AFA jz 0x00080B00
loc_00080AFC:
    W32(c.ebp, R32(c.ebp) + 0x4u);  // 00080AFC add dword ptr [ebp], 0x04
loc_00080B00:
    c.eax = R32(c.ebx);  // 00080B00 mov eax, [ebx]
    c.edx = R32(c.esp + 0x24u);  // 00080B02 mov edx, [esp+0x24]
    c.eax = c.eax + 0xCu;  // 00080B06 add eax, 0x0C
    W32(c.ebx, c.eax);  // 00080B09 mov [ebx], eax
    c.eax = R32(c.esi + 0x4u);  // 00080B0B mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00080B0E mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 00080B11 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x24u, c.edx);  // 00080B14 mov [esp+0x24], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_00080A50;  // 00080B18 jl 0x00080A50
    c.edi = Pop(c);  // 00080B1E pop edi
    c.ebp = Pop(c);  // 00080B1F pop ebp
loc_00080B20:
    c.esi = Pop(c);  // 00080B20 pop esi
    c.ebx = Pop(c);  // 00080B21 pop ebx
    c.esp = c.esp + 0x10u;  // 00080B22 add esp, 0x10
    return Ret(c, 0x14);  // 00080B25 ret 0x14
}

// NAL_Packed8_DequantizeFloat4 (00080B30)
// NAL_Packed8_DequantizeFloat4: four signed bytes times the scale, plus the bias by NAL_Float4_AddTo, in the game's
// frame (frame: the bias at +0, the products at +0x10, the sum at +0x20) and copied to out
void NAL_Packed8_DequantizeFloat4(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 00080B30 sub esp, 0x30
    c.ecx = R32(c.esp + 0x38u);  // 00080B33 mov ecx, [esp+0x38]
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx)))));  // 00080B37 movsx edx, byte ptr [ecx]
    c.eax = R32(c.esp + 0x44u);  // 00080B3A mov eax, [esp+0x44]
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00080B3E movss xmm0, dword ptr [eax+0x04]
    c.xmm[4].f[0] = float(int32_t(c.edx));  // 00080B43 cvtsi2ss xmm4, edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + 0x1u)))));  // 00080B47 movsx edx, byte ptr [ecx+0x01]
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 00080B4B cvtsi2ss xmm1, edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + 0x2u)))));  // 00080B4F movsx edx, byte ptr [ecx+0x02]
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + 0x3u)))));  // 00080B53 movsx ecx, byte ptr [ecx+0x03]
    c.xmm[2].f[0] = float(int32_t(c.edx));  // 00080B57 cvtsi2ss xmm2, edx
    W32(c.esp, c.xmm[0].u[0]);  // 00080B5B movss [esp], xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00080B60 movss [esp+0x04], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00080B66 movss [esp+0x08], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00080B6C movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00080B72 movss xmm0, dword ptr [eax+0x08]
    c.edx = c.esp;  // 00080B77 lea edx, [esp]
    c.xmm[3].f[0] = float(int32_t(c.ecx));  // 00080B7A cvtsi2ss xmm3, ecx
    Push(c, c.edx);  // 00080B7E push edx
    c.eax = c.esp + 0x24u;  // 00080B7F lea eax, [esp+0x24]
    c.xmm[5] = c.xmm[0];  // 00080B83 movaps xmm5, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 00080B86 mulss xmm5, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00080B8A mulss xmm1, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00080B8E mulss xmm2, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00080B92 mulss xmm3, xmm0
    Push(c, c.eax);  // 00080B96 push eax
    c.ecx = c.esp + 0x18u;  // 00080B97 lea ecx, [esp+0x18]
    W32(c.esp + 0x18u, c.xmm[5].u[0]);  // 00080B9B movss [esp+0x18], xmm5
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00080BA1 movss [esp+0x1C], xmm1
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 00080BA7 movss [esp+0x20], xmm2
    W32(c.esp + 0x24u, c.xmm[3].u[0]);  // 00080BAD movss [esp+0x24], xmm3
    CallAt(c, 0x00080BE0, 0x00080BB8);  // 00080BB3 call 0x00080BE0
    c.edx = R32(c.eax);  // 00080BB8 mov edx, [eax]
    c.ecx = R32(c.esp + 0x34u);  // 00080BBA mov ecx, [esp+0x34]
    W32(c.ecx, c.edx);  // 00080BBE mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00080BC0 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 00080BC3 mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 00080BC6 mov edx, [eax+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 00080BC9 mov [ecx+0x08], edx
    c.eax = R32(c.eax + 0xCu);  // 00080BCC mov eax, [eax+0x0C]
    W32(c.ecx + 0xCu, c.eax);  // 00080BCF mov [ecx+0x0C], eax
    c.esp = c.esp + 0x30u;  // 00080BD2 add esp, 0x30
    return Ret(c);  // 00080BD5 ret
}

// NAL_Float4_AddTo (00080BE0)
// NAL_Float4_AddTo: out (first argument) = in (second) + self (ecx), four floats
void NAL_Float4_AddTo(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00080BE0 mov eax, [esp+0x08]
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 00080BE4 movss xmm0, dword ptr [eax+0x0C]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 00080BE9 movss xmm1, dword ptr [eax+0x08]
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 00080BEE movss xmm2, dword ptr [eax+0x04]
    LoadSS(c, 3, R32(c.eax));  // 00080BF3 movss xmm3, dword ptr [eax]
    c.eax = R32(c.esp + 0x4u);  // 00080BF7 mov eax, [esp+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ecx + 0xCu));  // 00080BFB addss xmm0, [ecx+0x0C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 00080C00 addss xmm1, [ecx+0x08]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.ecx + 0x4u));  // 00080C05 addss xmm2, [ecx+0x04]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.ecx));  // 00080C0A addss xmm3, [ecx]
    W32(c.eax, c.xmm[3].u[0]);  // 00080C0E movss [eax], xmm3
    W32(c.eax + 0x4u, c.xmm[2].u[0]);  // 00080C12 movss [eax+0x04], xmm2
    W32(c.eax + 0x8u, c.xmm[1].u[0]);  // 00080C17 movss [eax+0x08], xmm1
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 00080C1C movss [eax+0x0C], xmm0
    return Ret(c, 0x8);  // 00080C21 ret 0x08
}

// SkipStaticAB (00080C60)
// the static data skip of the context {-, group, &stream A, &stream B}: B aligned to 4 plus 4, then A as
// AlignAndStep. &stream A
void SkipStaticAB(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00080C60 mov ecx, [esp+0x04]
    c.edx = R32(c.ecx + 0xCu);  // 00080C64 mov edx, [ecx+0x0C]
    c.eax = R32(c.ecx + 0x8u);  // 00080C67 mov eax, [ecx+0x08]
    Push(c, c.esi);  // 00080C6A push esi
    c.esi = R32(c.edx);  // 00080C6B mov esi, [edx]
    c.esi = c.esi + 0x3u;  // 00080C6D add esi, 0x03
    c.esi = c.esi & 0xFFFFFFFCu;  // 00080C70 and esi, 0xFFFFFFFC
    c.esi = c.esi + 0x4u;  // 00080C73 add esi, 0x04
    W32(c.edx, c.esi);  // 00080C76 mov [edx], esi
    c.edx = R32(c.eax);  // 00080C78 mov edx, [eax]
    c.edx = c.edx + 0x3u;  // 00080C7A add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 00080C7D and edx, 0xFFFFFFFC
    W32(c.eax, c.edx);  // 00080C80 mov [eax], edx
    c.esi = R32(c.ecx + 0x4u);  // 00080C82 mov esi, [ecx+0x04]
    Push(c, c.edi);  // 00080C85 push edi
    c.edi = R32(c.esi + 0x28u);  // 00080C86 mov edi, [esi+0x28]
    c.edx = 0u;  // 00080C89 xor edx, edx
    if (int32_t(c.edi) <= 0) goto loc_00080C9E;  // 00080C8D jle 0x00080C9E
loc_00080C90:
    W32(c.eax, R32(c.eax) + 0xCu);  // 00080C90 add dword ptr [eax], 0x0C
    c.esi = R32(c.ecx + 0x4u);  // 00080C93 mov esi, [ecx+0x04]
    c.edi = R32(c.esi + 0x28u);  // 00080C96 mov edi, [esi+0x28]
    c.edx = c.edx + 1u;  // 00080C99 inc edx
    if (int32_t(c.edx) < int32_t(c.edi)) goto loc_00080C90;  // 00080C9C jl 0x00080C90
loc_00080C9E:
    c.edi = Pop(c);  // 00080C9E pop edi
    c.esi = Pop(c);  // 00080C9F pop esi
    return Ret(c);  // 00080CA0 ret
}

// NAL_CopyChannelState_00080CB0 (00080CB0)
// a channel state copy: the destination cursor (dst_slot) and then the source cursor (src_slot) aligned up to
// `align`, the group's (+0x28) channels times `size` bytes copied (dwords, then the rest), both cursors moved past
// them. The byte count
void NAL_CopyChannelState_00080CB0(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);  // 00080CB0 mov edx, [esp+0x08]
    c.eax = R32(c.edx);  // 00080CB4 mov eax, [edx]
    c.ecx = R32(c.esp + 0x4u);  // 00080CB6 mov ecx, [esp+0x04]
    Push(c, c.ebx);  // 00080CBA push ebx
    c.ebx = R32(c.esp + 0x10u);  // 00080CBB mov ebx, [esp+0x10]
    Push(c, c.ebp);  // 00080CBF push ebp
    Push(c, c.esi);  // 00080CC0 push esi
    c.eax = c.eax + 0x3u;  // 00080CC1 add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 00080CC4 and eax, 0xFFFFFFFC
    W32(c.edx, c.eax);  // 00080CC7 mov [edx], eax
    c.esi = R32(c.ebx);  // 00080CC9 mov esi, [ebx]
    c.esi = c.esi + 0x3u;  // 00080CCB add esi, 0x03
    c.esi = c.esi & 0xFFFFFFFCu;  // 00080CCE and esi, 0xFFFFFFFC
    W32(c.ebx, c.esi);  // 00080CD1 mov [ebx], esi
    c.eax = R32(c.ecx + 0x28u);  // 00080CD3 mov eax, [ecx+0x28]
    c.eax = c.eax << 4u;  // 00080CD6 shl eax, 0x04
    Push(c, c.edi);  // 00080CD9 push edi
    c.edi = R32(c.edx);  // 00080CDA mov edi, [edx]
    c.ecx = c.eax;  // 00080CDC mov ecx, eax
    c.ebp = c.ecx;  // 00080CDE mov ebp, ecx
    c.ecx = c.ecx >> 2u;  // 00080CE0 shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 00080CE3 rep movsd
    c.ecx = c.ebp;  // 00080CE5 mov ecx, ebp
    c.ecx = c.ecx & 0x3u;  // 00080CE7 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 00080CEA rep movsb
    W32(c.edx, R32(c.edx) + c.eax);  // 00080CEC add [edx], eax
    c.ecx = R32(c.ebx);  // 00080CEE mov ecx, [ebx]
    c.edi = Pop(c);  // 00080CF0 pop edi
    c.esi = Pop(c);  // 00080CF1 pop esi
    c.ecx = c.ecx + c.eax;  // 00080CF2 add ecx, eax
    c.ebp = Pop(c);  // 00080CF4 pop ebp
    W32(c.ebx, c.ecx);  // 00080CF5 mov [ebx], ecx
    c.ebx = Pop(c);  // 00080CF7 pop ebx
    return Ret(c);  // 00080CF8 ret
}

// NAL_Entropy_InitReaders_00080D60 (00080D60)
// NAL_EntropyFloat3_InitReaders / NAL_EntropyFloat4_InitReaders: `n` entropy readers (0x10 apart) set up at the
// stream's byte-length-prefixed component streams (each reader {data, 0, 0xff, run 0}; only a null address
// skipped); the four-reader one keeps the second and third lengths in the low byte of `length_slot`. The stream's
// slot
void NAL_Entropy_InitReaders_00080D60(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);  // 00080D60 mov eax, [esp+0x08]
    c.ecx = R32(c.eax);  // 00080D64 mov ecx, [eax]
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 00080D66 mov dl, byte ptr [ecx]
    Push(c, c.ebx);  // 00080D68 push ebx
    c.ebx = c.ecx;  // 00080D69 mov ebx, ecx
    c.ecx = R32(c.esp + 0x8u);  // 00080D6B mov ecx, [esp+0x08]
    c.ebx = c.ebx + 1u;  // 00080D6F inc ebx
    Push(c, c.esi);  // 00080D70 push esi
    W32(c.eax, c.ebx);  // 00080D71 mov [eax], ebx
    c.esi = c.ebx;  // 00080D73 mov esi, ebx
    c.ebx = 0u;  // 00080D75 xor ebx, ebx
    if (c.ecx != c.ebx) {  // 00080D79 jz 0x00080D88
        W32(c.ecx, c.esi);  // 00080D7B mov [ecx], esi
        W8(c.ecx + 0x4u, uint8_t((c.ebx & 0xFF)));  // 00080D7D mov byte ptr [ecx+0x04], bl
        W8(c.ecx + 0x5u, uint8_t(0xFFu));  // 00080D80 mov byte ptr [ecx+0x05], 0xFF
        W16(c.ecx + 0x6u, uint16_t((c.ebx & 0xFFFF)));  // 00080D84 mov word ptr [ecx+0x06], bx
    }
    c.esi = R32(c.eax);  // 00080D88 mov esi, [eax]
    c.edx = (c.edx & 0xFF);  // 00080D8A movzx edx, dl
    c.esi = c.esi + c.edx;  // 00080D8D add esi, edx
    W32(c.eax, c.esi);  // 00080D8F mov [eax], esi
    SetLow8(c.edx, uint32_t(R8(c.esi)));  // 00080D91 mov dl, byte ptr [esi]
    W8(c.esp + 0x10u, uint8_t((c.edx & 0xFF)));  // 00080D93 mov byte ptr [esp+0x10], dl
    c.edx = c.esi;  // 00080D97 mov edx, esi
    c.edx = c.edx + 1u;  // 00080D99 inc edx
    W32(c.eax, c.edx);  // 00080D9A mov [eax], edx
    c.esi = c.edx;  // 00080D9C mov esi, edx
    c.edx = c.ecx + 0x10u;  // 00080D9E lea edx, [ecx+0x10]
    if (c.edx != c.ebx) {  // 00080DA3 jz 0x00080DB2
        W32(c.edx, c.esi);  // 00080DA5 mov [edx], esi
        W8(c.edx + 0x4u, uint8_t((c.ebx & 0xFF)));  // 00080DA7 mov byte ptr [edx+0x04], bl
        W8(c.edx + 0x5u, uint8_t(0xFFu));  // 00080DAA mov byte ptr [edx+0x05], 0xFF
        W16(c.edx + 0x6u, uint16_t((c.ebx & 0xFFFF)));  // 00080DAE mov word ptr [edx+0x06], bx
    }
    c.edx = uint32_t(R8(c.esp + 0x10u));  // 00080DB2 movzx edx, byte ptr [esp+0x10]
    c.esi = R32(c.eax);  // 00080DB7 mov esi, [eax]
    c.esi = c.esi + c.edx;  // 00080DB9 add esi, edx
    W32(c.eax, c.esi);  // 00080DBB mov [eax], esi
    SetLow8(c.edx, uint32_t(R8(c.esi)));  // 00080DBD mov dl, byte ptr [esi]
    W8(c.esp + 0x10u, uint8_t((c.edx & 0xFF)));  // 00080DBF mov byte ptr [esp+0x10], dl
    c.edx = c.esi;  // 00080DC3 mov edx, esi
    c.edx = c.edx + 1u;  // 00080DC5 inc edx
    W32(c.eax, c.edx);  // 00080DC6 mov [eax], edx
    c.esi = c.edx;  // 00080DC8 mov esi, edx
    c.edx = c.ecx + 0x20u;  // 00080DCA lea edx, [ecx+0x20]
    if (c.edx != c.ebx) {  // 00080DCF jz 0x00080DDE
        W32(c.edx, c.esi);  // 00080DD1 mov [edx], esi
        W8(c.edx + 0x4u, uint8_t((c.ebx & 0xFF)));  // 00080DD3 mov byte ptr [edx+0x04], bl
        W8(c.edx + 0x5u, uint8_t(0xFFu));  // 00080DD6 mov byte ptr [edx+0x05], 0xFF
        W16(c.edx + 0x6u, uint16_t((c.ebx & 0xFFFF)));  // 00080DDA mov word ptr [edx+0x06], bx
    }
    c.edx = uint32_t(R8(c.esp + 0x10u));  // 00080DDE movzx edx, byte ptr [esp+0x10]
    c.esi = R32(c.eax);  // 00080DE3 mov esi, [eax]
    c.esi = c.esi + c.edx;  // 00080DE5 add esi, edx
    W32(c.eax, c.esi);  // 00080DE7 mov [eax], esi
    SetLow8(c.edx, uint32_t(R8(c.esi)));  // 00080DE9 mov dl, byte ptr [esi]
    c.esi = c.esi + 1u;  // 00080DEB inc esi
    c.ecx = c.ecx + 0x30u;  // 00080DEC add ecx, 0x30
    ua = c.ecx; ub = c.ebx;
    W32(c.eax, c.esi);  // 00080DF1 mov [eax], esi
    if (ua != ub) {  // 00080DF3 jz 0x00080E0E
        W32(c.ecx, c.esi);  // 00080DF5 mov [ecx], esi
        W8(c.ecx + 0x4u, uint8_t((c.ebx & 0xFF)));  // 00080DF7 mov byte ptr [ecx+0x04], bl
        W16(c.ecx + 0x6u, uint16_t((c.ebx & 0xFFFF)));  // 00080DFA mov word ptr [ecx+0x06], bx
        W8(c.ecx + 0x5u, uint8_t(0xFFu));  // 00080DFE mov byte ptr [ecx+0x05], 0xFF
        c.ecx = (c.edx & 0xFF);  // 00080E02 movzx ecx, dl
        c.edx = R32(c.eax);  // 00080E05 mov edx, [eax]
        c.edx = c.edx + c.ecx;  // 00080E07 add edx, ecx
        c.esi = Pop(c);  // 00080E09 pop esi
        W32(c.eax, c.edx);  // 00080E0A mov [eax], edx
        c.ebx = Pop(c);  // 00080E0C pop ebx
        return Ret(c);  // 00080E0D ret
    }
    c.ecx = R32(c.eax);  // 00080E0E mov ecx, [eax]
    c.edx = (c.edx & 0xFF);  // 00080E10 movzx edx, dl
    c.ecx = c.ecx + c.edx;  // 00080E13 add ecx, edx
    c.esi = Pop(c);  // 00080E15 pop esi
    W32(c.eax, c.ecx);  // 00080E16 mov [eax], ecx
    c.ebx = Pop(c);  // 00080E18 pop ebx
    return Ret(c);  // 00080E19 ret
}

// EntBits_IterBegin (00014730)
// EntBits_IterBegin: an iterator (esi) over the set eax {set, current word, word index 0, bit -1} stepped to the
// first set bit (EntBits_IterNext). Returns the iterator
void EntBits_IterBegin(X86Context& c) {
    W32(c.esi, c.eax);  // 00014730 mov [esi], eax
    c.eax = R32(c.eax);  // 00014732 mov eax, [eax]
    c.edx = c.esi;  // 00014734 mov edx, esi
    W32(c.esi + 0x4u, c.eax);  // 00014736 mov [esi+0x04], eax
    W32(c.esi + 0x8u, 0x0u);  // 00014739 mov dword ptr [esi+0x08], 0x00
    W32(c.esi + 0xCu, 0xFFFFFFFFu);  // 00014740 mov dword ptr [esi+0x0C], 0xFFFFFFFF
    CallAt(c, 0x00014BD0, 0x0001474C);  // 00014747 call 0x00014BD0
    c.eax = c.esi;  // 0001474C mov eax, esi
    return Ret(c);  // 0001474E ret
}

// EntBits_Complement (00014CA0)
// EntBits_Complement: the 42-word set at edx complemented into eax, through a stack copy (ecx left 0)
void EntBits_Complement(X86Context& c) {
    c.esp = c.esp - 0xA8u;  // 00014CA0 sub esp, 0xA8
    Push(c, c.esi);  // 00014CA6 push esi
    c.ecx = 0x29u;  // 00014CA7 mov ecx, 0x29
    Push(c, c.edi);  // 00014CAC push edi
    // 00014CAD lea ecx, [ecx] (filler)
loc_00014CB0:
    c.ecx = c.ecx - 1u;  // 00014CB0 dec ecx
    c.esi = R32(c.edx + c.ecx * 4 + 0x4u);  // 00014CB1 mov esi, [edx+ecx*4+0x04]
    c.esi = ~c.esi;  // 00014CB5 not esi
    W32(c.esp + c.ecx * 4 + 0xCu, c.esi);  // 00014CB7 mov [esp+ecx*4+0x0C], esi
    if (int32_t(c.ecx) >= 0) goto loc_00014CB0;  // 00014CBB jns 0x00014CB0
    c.ecx = 0x2Au;  // 00014CBD mov ecx, 0x2A
    c.esi = c.esp + 0x8u;  // 00014CC2 lea esi, [esp+0x08]
    c.edi = c.eax;  // 00014CC6 mov edi, eax
    x86_rep_movs(c, kernel::g_base, 4);  // 00014CC8 rep movsd
    c.edi = Pop(c);  // 00014CCA pop edi
    c.esi = Pop(c);  // 00014CCB pop esi
    c.esp = c.esp + 0xA8u;  // 00014CCC add esp, 0xA8
    return Ret(c);  // 00014CD2 ret
}

// NAL_QuatReader_Init (000843C0)
// NAL_QuatReader_Init (reader in ecx; stdcall: frames, scale, data, bit offset; `esp` the entry esp): three 8-byte
// entropy readers at +0x10 (fresh: mode 0xff, no run), the first at the data and bit offset. Per reader a header:
// (the first two) a flag bit and 11 bits + 0x100 of stream length in bits; five bits of mode (+0x20 for a negative
// scale); a width index (2 bits, widths at 0x8bb490) and a sign-folded value, times |scale| and 0x83ec24, the
// quaternion component; then a delta at +0x28 (negative scale: the same form; else a 12-bit prefix code). The reader
// starts after its header; the next starts at the length (none: where frames - 2 values decoded through a scratch
// local end, the reader rewound). The quaternion (x, y, z, sqrt |1 - x^2 - y^2 - z^2| by rsqrtss and one Newton step)
// at +0, the first reader's mode | 0x80. The game's 16-byte aligned frame holds the components, lane 3 never
// written; xmm0..xmm4 as the game leaves them. Returns the reader
void NAL_QuatReader_Init(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000843C0 push ebp
    c.ebp = c.esp;  // 000843C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000843C3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x44u;  // 000843C6 sub esp, 0x44
    Push(c, c.ebx);  // 000843C9 push ebx
    c.edx = c.ecx + 0x10u;  // 000843CA lea edx, [ecx+0x10]
    c.eax = c.edx;  // 000843CD mov eax, edx
    SetLow8(c.ebx, 0xFFu);  // 000843CF mov bl, 0xFF
    W8(c.eax + 0x5u, uint8_t((c.ebx & 0xFF)));  // 000843D1 mov byte ptr [eax+0x05], bl
    Push(c, c.esi);  // 000843D4 push esi
    c.esi = 0u;  // 000843D5 xor esi, esi
    W16(c.eax + 0x6u, uint16_t((c.esi & 0xFFFF)));  // 000843D7 mov word ptr [eax+0x06], si
    c.eax = c.eax + 0x8u;  // 000843DB add eax, 0x08
    W8(c.eax + 0x5u, uint8_t((c.ebx & 0xFF)));  // 000843DE mov byte ptr [eax+0x05], bl
    W16(c.eax + 0x6u, uint16_t((c.esi & 0xFFFF)));  // 000843E1 mov word ptr [eax+0x06], si
    c.eax = c.eax + 0x8u;  // 000843E5 add eax, 0x08
    W8(c.eax + 0x5u, uint8_t((c.ebx & 0xFF)));  // 000843E8 mov byte ptr [eax+0x05], bl
    W16(c.eax + 0x6u, uint16_t((c.esi & 0xFFFF)));  // 000843EB mov word ptr [eax+0x06], si
    c.eax = R32(c.ebp + 0x10u);  // 000843EF mov eax, [ebp+0x10]
    W32(c.edx, c.eax);  // 000843F2 mov [edx], eax
    SetLow8(c.edx, uint32_t(R8(c.ebp + 0x14u)));  // 000843F4 mov dl, byte ptr [ebp+0x14]
    c.ebx = c.ecx + 0x18u;  // 000843F7 lea ebx, [ecx+0x18]
    W32(c.esp + 0x24u, c.ecx);  // 000843FA mov [esp+0x24], ecx
    W8(c.ecx + 0x14u, uint8_t((c.edx & 0xFF)));  // 000843FE mov byte ptr [ecx+0x14], dl
    c.ecx = c.ecx + 0x28u;  // 00084401 add ecx, 0x28
    Push(c, c.edi);  // 00084404 push edi
    W32(c.esp + 0x18u, c.esi);  // 00084405 mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.ebx);  // 00084409 mov [esp+0x1C], ebx
    W32(c.esp + 0x24u, c.ecx);  // 0008440D mov [esp+0x24], ecx
loc_00084411:
    c.edx = R32(c.ebx - 0x8u);  // 00084411 mov edx, [ebx-0x08]
    c.ecx = uint32_t(R8(c.ebx - 0x4u));  // 00084414 movzx ecx, byte ptr [ebx-0x04]
    c.eax = c.edx;  // 00084418 mov eax, edx
    c.eax = c.eax & 0x3u;  // 0008441A and eax, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0008441D and edx, 0xFFFFFFFC
    c.esi = R32(c.edx);  // 00084420 mov esi, [edx]
    c.edi = R32(c.edx + 0x4u);  // 00084422 mov edi, [edx+0x04]
    c.ecx = c.ecx + c.eax * 8;  // 00084425 lea ecx, [ecx+eax*8]
    c.edx = c.edx + 0x4u;  // 00084428 add edx, 0x04
    c.eax = 0x20u;  // 0008442B mov eax, 0x20
    c.esi = c.esi >> (c.ecx & 31);  // 00084430 shr esi, cl
    c.eax = c.eax - c.ecx;  // 00084432 sub eax, ecx
    c.ecx = R32(c.esp + 0x18u);  // 00084434 mov ecx, [esp+0x18]
    c.edx = c.edx + 0x4u;  // 00084438 add edx, 0x04
    ua = c.ecx; ub = 0x2u;
    W32(c.esp + 0x20u, 0x0u);  // 0008443E mov dword ptr [esp+0x20], 0x00
    if (ua >= ub) goto loc_000844E0;  // 00084446 jnb 0x000844E0
    if (c.eax >= 0x1u) {  // 0008444F jb 0x0008445B
        c.ecx = c.esi;  // 00084451 mov ecx, esi
        c.ecx = c.ecx & 0x1u;  // 00084453 and ecx, 0x01
        c.esi = c.esi >> 1u;  // 00084456 shr esi, 0x01
        c.eax = c.eax - 1u;  // 00084458 dec eax
        goto loc_00084485;  // 00084459 jmp 0x00084485
    }
    c.ebx = c.edi;  // 0008445B mov ebx, edi
    c.ecx = c.eax;  // 0008445D mov ecx, eax
    c.ebx = c.ebx << (c.ecx & 31);  // 0008445F shl ebx, cl
    c.ecx = 0x1u;  // 00084461 mov ecx, 0x01
    c.ecx = c.ecx - c.eax;  // 00084466 sub ecx, eax
    c.edi = c.edi >> (c.ecx & 31);  // 00084468 shr edi, cl
    c.ebx = c.ebx | c.esi;  // 0008446A or ebx, esi
    c.ebx = c.ebx & 0x1u;  // 0008446C and ebx, 0x01
    W32(c.esp + 0x14u, c.ebx);  // 0008446F mov [esp+0x14], ebx
    c.ebx = R32(c.esp + 0x1Cu);  // 00084473 mov ebx, [esp+0x1C]
    c.ecx = R32(c.esp + 0x14u);  // 00084477 mov ecx, [esp+0x14]
    c.esi = c.edi;  // 0008447B mov esi, edi
    c.edi = R32(c.edx);  // 0008447D mov edi, [edx]
    c.edx = c.edx + 0x4u;  // 0008447F add edx, 0x04
    c.eax = c.eax + 0x1Fu;  // 00084482 add eax, 0x1F
loc_00084485:
    if (c.ecx == 0) goto loc_000844E0;  // 00084487 jz 0x000844E0
    if (c.eax >= 0xBu) {  // 0008448C jb 0x0008449E
        c.ecx = c.esi;  // 0008448E mov ecx, esi
        c.ecx = c.ecx & 0x7FFu;  // 00084490 and ecx, 0x7FF
        c.esi = c.esi >> 11u;  // 00084496 shr esi, 0x0B
        c.eax = c.eax - 0xBu;  // 00084499 sub eax, 0x0B
        goto loc_000844D6;  // 0008449C jmp 0x000844D6
    }
    c.ecx = c.eax;  // 0008449E mov ecx, eax
    c.ebx = c.edi;  // 000844A0 mov ebx, edi
    c.ebx = c.ebx << (c.ecx & 31);  // 000844A2 shl ebx, cl
    W32(c.esp + 0x20u, c.edi);  // 000844A4 mov [esp+0x20], edi
    c.edx = c.edx + 0x4u;  // 000844A8 add edx, 0x04
    c.ecx = c.ebx;  // 000844AB mov ecx, ebx
    c.ecx = c.ecx | c.esi;  // 000844AD or ecx, esi
    c.ecx = c.ecx & 0x7FFu;  // 000844AF and ecx, 0x7FF
    W32(c.esp + 0x20u, c.ebx);  // 000844B5 mov [esp+0x20], ebx
    c.ebx = R32(c.esp + 0x1Cu);  // 000844B9 mov ebx, [esp+0x1C]
    W32(c.esp + 0x20u, c.ecx);  // 000844BD mov [esp+0x20], ecx
    c.ecx = 0xBu;  // 000844C1 mov ecx, 0x0B
    c.ecx = c.ecx - c.eax;  // 000844C6 sub ecx, eax
    c.edi = c.edi >> (c.ecx & 31);  // 000844C8 shr edi, cl
    c.ecx = R32(c.esp + 0x20u);  // 000844CA mov ecx, [esp+0x20]
    c.eax = c.eax + 0x15u;  // 000844CE add eax, 0x15
    c.esi = c.edi;  // 000844D1 mov esi, edi
    c.edi = R32(c.edx - 0x4u);  // 000844D3 mov edi, [edx-0x04]
loc_000844D6:
    c.ecx = c.ecx + 0x100u;  // 000844D6 add ecx, 0x100
    W32(c.esp + 0x20u, c.ecx);  // 000844DC mov [esp+0x20], ecx
loc_000844E0:
    if (c.eax >= 0x5u) {  // 000844E3 jb 0x000844F2
        c.ecx = c.esi;  // 000844E5 mov ecx, esi
        c.ecx = c.ecx & 0x1Fu;  // 000844E7 and ecx, 0x1F
        c.esi = c.esi >> 5u;  // 000844EA shr esi, 0x05
        c.eax = c.eax - 0x5u;  // 000844ED sub eax, 0x05
        goto loc_00084527;  // 000844F0 jmp 0x00084527
    }
    c.ecx = c.eax;  // 000844F2 mov ecx, eax
    c.ebx = c.edi;  // 000844F4 mov ebx, edi
    c.ebx = c.ebx << (c.ecx & 31);  // 000844F6 shl ebx, cl
    W32(c.esp + 0x14u, c.edi);  // 000844F8 mov [esp+0x14], edi
    c.edx = c.edx + 0x4u;  // 000844FC add edx, 0x04
    c.ecx = c.ebx;  // 000844FF mov ecx, ebx
    c.ecx = c.ecx | c.esi;  // 00084501 or ecx, esi
    c.ecx = c.ecx & 0x1Fu;  // 00084503 and ecx, 0x1F
    W32(c.esp + 0x14u, c.ebx);  // 00084506 mov [esp+0x14], ebx
    c.ebx = R32(c.esp + 0x1Cu);  // 0008450A mov ebx, [esp+0x1C]
    W32(c.esp + 0x14u, c.ecx);  // 0008450E mov [esp+0x14], ecx
    c.ecx = 0x5u;  // 00084512 mov ecx, 0x05
    c.ecx = c.ecx - c.eax;  // 00084517 sub ecx, eax
    c.edi = c.edi >> (c.ecx & 31);  // 00084519 shr edi, cl
    c.ecx = R32(c.esp + 0x14u);  // 0008451B mov ecx, [esp+0x14]
    c.eax = c.eax + 0x1Bu;  // 0008451F add eax, 0x1B
    c.esi = c.edi;  // 00084522 mov esi, edi
    c.edi = R32(c.edx - 0x4u);  // 00084524 mov edi, [edx-0x04]
loc_00084527:
    c.xmm[2] = X86Xmm{};  // 00084527 xorps xmm2, xmm2
    LoadSS(c, 1, R32(c.ebp + 0xCu));  // 0008452A movss xmm1, dword ptr [ebp+0x0C]
    fa = c.xmm[2].f[0]; fb = c.xmm[1].f[0];
    W8(c.ebx - 0x3u, uint8_t((c.ecx & 0xFF)));  // 00084532 mov byte ptr [ebx-0x03], cl
    if (fa > fb) {  // 00084535 jbe 0x00084546
        SetLow8(c.ecx, (c.ecx & 0xFF) + 0x20u);  // 00084537 add cl, 0x20
        c.xmm[0] = c.xmm[2];  // 0008453A movaps xmm0, xmm2
        W8(c.ebx - 0x3u, uint8_t((c.ecx & 0xFF)));  // 0008453D mov byte ptr [ebx-0x03], cl
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00084540 subss xmm0, xmm1
        goto loc_00084549;  // 00084544 jmp 0x00084549
    }
    c.xmm[0] = c.xmm[1];  // 00084546 movaps xmm0, xmm1
loc_00084549:
    if (c.eax >= 0x2u) {  // 0008454C jb 0x0008455B
        c.ebx = c.esi;  // 0008454E mov ebx, esi
        c.ebx = c.ebx & 0x3u;  // 00084550 and ebx, 0x03
        c.esi = c.esi >> 2u;  // 00084553 shr esi, 0x02
        c.eax = c.eax - 0x2u;  // 00084556 sub eax, 0x02
        goto loc_0008457A;  // 00084559 jmp 0x0008457A
    }
    c.ebx = c.edi;  // 0008455B mov ebx, edi
    c.ecx = c.eax;  // 0008455D mov ecx, eax
    c.ebx = c.ebx << (c.ecx & 31);  // 0008455F shl ebx, cl
    c.ecx = 0x2u;  // 00084561 mov ecx, 0x02
    c.ecx = c.ecx - c.eax;  // 00084566 sub ecx, eax
    c.edi = c.edi >> (c.ecx & 31);  // 00084568 shr edi, cl
    c.ebx = c.ebx | c.esi;  // 0008456A or ebx, esi
    c.ebx = c.ebx & 0x3u;  // 0008456C and ebx, 0x03
    c.edx = c.edx + 0x4u;  // 0008456F add edx, 0x04
    c.esi = c.edi;  // 00084572 mov esi, edi
    c.edi = R32(c.edx - 0x4u);  // 00084574 mov edi, [edx-0x04]
    c.eax = c.eax + 0x1Eu;  // 00084577 add eax, 0x1E
loc_0008457A:
    c.ecx = R32(c.ebx * 4 + 0x8BB490u);  // 0008457A mov ecx, [ebx*4+0x8BB490]
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x10u, c.ecx);  // 00084583 mov [esp+0x10], ecx
    if (ua <= ub) {  // 00084587 jnbe 0x00084599
        c.ebx = 0x1u;  // 00084589 mov ebx, 0x01
        c.ebx = c.ebx << (c.ecx & 31);  // 0008458E shl ebx, cl
        c.ebx = c.ebx - 1u;  // 00084590 dec ebx
        c.ebx = c.ebx & c.esi;  // 00084591 and ebx, esi
        c.esi = c.esi >> (c.ecx & 31);  // 00084593 shr esi, cl
        c.eax = c.eax - c.ecx;  // 00084595 sub eax, ecx
        goto loc_000845D6;  // 00084597 jmp 0x000845D6
    }
    c.ecx = c.eax;  // 00084599 mov ecx, eax
    c.ebx = c.edi;  // 0008459B mov ebx, edi
    c.ebx = c.ebx << (c.ecx & 31);  // 0008459D shl ebx, cl
    c.ecx = R32(c.esp + 0x10u);  // 0008459F mov ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.edi);  // 000845A3 mov [esp+0x14], edi
    c.edx = c.edx + 0x4u;  // 000845A7 add edx, 0x04
    W32(c.esp + 0x14u, c.ebx);  // 000845AA mov [esp+0x14], ebx
    c.ebx = c.ebx | c.esi;  // 000845AE or ebx, esi
    c.esi = 0x1u;  // 000845B0 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 000845B5 shl esi, cl
    c.esi = c.esi - 1u;  // 000845B7 dec esi
    c.ebx = c.ebx & c.esi;  // 000845B8 and ebx, esi
    W32(c.esp + 0x14u, c.ebx);  // 000845BA mov [esp+0x14], ebx
    c.ebx = c.ecx;  // 000845BE mov ebx, ecx
    c.ecx = c.ecx - c.eax;  // 000845C0 sub ecx, eax
    c.edi = c.edi >> (c.ecx & 31);  // 000845C2 shr edi, cl
    c.ecx = 0x20u;  // 000845C4 mov ecx, 0x20
    c.ecx = c.ecx - c.ebx;  // 000845C9 sub ecx, ebx
    c.ebx = R32(c.esp + 0x14u);  // 000845CB mov ebx, [esp+0x14]
    c.esi = c.edi;  // 000845CF mov esi, edi
    c.edi = R32(c.edx - 0x4u);  // 000845D1 mov edi, [edx-0x04]
    c.eax = c.eax + c.ecx;  // 000845D4 add eax, ecx
loc_000845D6:
    if (((c.ebx & 0xFF) & 0x1u) != 0) {  // 000845D9 jz 0x000845E1
        c.ebx = uint32_t(int32_t(c.ebx) >> 1u);  // 000845DB sar ebx, 0x01
        c.ebx = 0u - c.ebx;  // 000845DD neg ebx
        goto loc_000845E3;  // 000845DF jmp 0x000845E3
    }
    c.ebx = uint32_t(int32_t(c.ebx) >> 1u);  // 000845E1 sar ebx, 0x01
loc_000845E3:
    fa = c.xmm[2].f[0]; fb = c.xmm[1].f[0];
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC24u));  // 000845E6 mulss xmm0, [0x0083EC24]
    c.ecx = R32(c.esp + 0x18u);  // 000845EE mov ecx, [esp+0x18]
    c.xmm[3].f[0] = float(int32_t(c.ebx));  // 000845F2 cvtsi2ss xmm3, ebx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000845F6 mulss xmm0, xmm3
    W32(c.esp + c.ecx * 4 + 0x40u, c.xmm[0].u[0]);  // 000845FA movss [esp+ecx*4+0x40], xmm0
    if (!(fa > fb)) goto loc_0008468B;  // 00084600 jbe 0x0008468B
    if (c.eax >= 0x2u) {  // 00084609 jb 0x00084618
        c.ebx = c.esi;  // 0008460B mov ebx, esi
        c.ebx = c.ebx & 0x3u;  // 0008460D and ebx, 0x03
        c.esi = c.esi >> 2u;  // 00084610 shr esi, 0x02
        c.eax = c.eax - 0x2u;  // 00084613 sub eax, 0x02
        goto loc_00084637;  // 00084616 jmp 0x00084637
    }
    c.ebx = c.edi;  // 00084618 mov ebx, edi
    c.ecx = c.eax;  // 0008461A mov ecx, eax
    c.ebx = c.ebx << (c.ecx & 31);  // 0008461C shl ebx, cl
    c.ecx = 0x2u;  // 0008461E mov ecx, 0x02
    c.ecx = c.ecx - c.eax;  // 00084623 sub ecx, eax
    c.edi = c.edi >> (c.ecx & 31);  // 00084625 shr edi, cl
    c.ebx = c.ebx | c.esi;  // 00084627 or ebx, esi
    c.ebx = c.ebx & 0x3u;  // 00084629 and ebx, 0x03
    c.edx = c.edx + 0x4u;  // 0008462C add edx, 0x04
    c.esi = c.edi;  // 0008462F mov esi, edi
    c.edi = R32(c.edx - 0x4u);  // 00084631 mov edi, [edx-0x04]
    c.eax = c.eax + 0x1Eu;  // 00084634 add eax, 0x1E
loc_00084637:
    c.ecx = R32(c.ebx * 4 + 0x8BB490u);  // 00084637 mov ecx, [ebx*4+0x8BB490]
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x10u, c.ecx);  // 00084640 mov [esp+0x10], ecx
    if (ua <= ub) {  // 00084644 jnbe 0x00084654
        c.ebx = 0x1u;  // 00084646 mov ebx, 0x01
        c.ebx = c.ebx << (c.ecx & 31);  // 0008464B shl ebx, cl
        c.ebx = c.ebx - 1u;  // 0008464D dec ebx
        c.ebx = c.ebx & c.esi;  // 0008464E and ebx, esi
        c.eax = c.eax - c.ecx;  // 00084650 sub eax, ecx
        goto loc_00084676;  // 00084652 jmp 0x00084676
    }
    c.ecx = c.eax;  // 00084654 mov ecx, eax
    c.edi = c.edi << (c.ecx & 31);  // 00084656 shl edi, cl
    c.ecx = R32(c.esp + 0x10u);  // 00084658 mov ecx, [esp+0x10]
    c.edx = c.edx + 0x4u;  // 0008465C add edx, 0x04
    c.edi = c.edi | c.esi;  // 0008465F or edi, esi
    c.esi = 0x1u;  // 00084661 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 00084666 shl esi, cl
    c.esi = c.esi - 1u;  // 00084668 dec esi
    c.edi = c.edi & c.esi;  // 00084669 and edi, esi
    c.esi = 0x20u;  // 0008466B mov esi, 0x20
    c.esi = c.esi - c.ecx;  // 00084670 sub esi, ecx
    c.ebx = c.edi;  // 00084672 mov ebx, edi
    c.eax = c.eax + c.esi;  // 00084674 add eax, esi
loc_00084676:
    if (((c.ebx & 0xFF) & 0x1u) != 0) {  // 00084679 jz 0x00084684
        c.ebx = uint32_t(int32_t(c.ebx) >> 1u);  // 0008467B sar ebx, 0x01
        c.ebx = 0u - c.ebx;  // 0008467D neg ebx
        goto loc_00084720;  // 0008467F jmp 0x00084720
    }
    c.ebx = uint32_t(int32_t(c.ebx) >> 1u);  // 00084684 sar ebx, 0x01
    goto loc_00084720;  // 00084686 jmp 0x00084720
loc_0008468B:
    if (c.eax >= 0xCu) {  // 0008468E jb 0x0008469A
        c.esi = c.esi & 0xFFFu;  // 00084690 and esi, 0xFFF
        c.ebx = c.esi;  // 00084696 mov ebx, esi
        goto loc_000846A8;  // 00084698 jmp 0x000846A8
    }
    c.ecx = c.eax;  // 0008469A mov ecx, eax
    c.edi = c.edi << (c.ecx & 31);  // 0008469C shl edi, cl
    c.edi = c.edi | c.esi;  // 0008469E or edi, esi
    c.edi = c.edi & 0xFFFu;  // 000846A0 and edi, 0xFFF
    c.ebx = c.edi;  // 000846A6 mov ebx, edi
loc_000846A8:
    if (((c.ebx & 0xFF) & 0x1Fu) == 0) {  // 000846AB jnz 0x000846D7
        c.ecx = c.ebx;  // 000846AD mov ecx, ebx
        c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 000846AF sar ecx, 0x05
        c.ecx = c.ecx & 0xFu;  // 000846B2 and ecx, 0x0F
        c.ebx = uint32_t(int32_t(c.ebx) >> 9u);  // 000846B5 sar ebx, 0x09
        c.ecx = c.ecx + 0x9u;  // 000846B8 add ecx, 0x09
        if (((c.ebx & 0xFF) & 0x4u) == 0) {  // 000846BE jnz 0x000846C3
            c.ebx = c.ebx + 0xFFFFFFF9u;  // 000846C0 add ebx, 0xFFFFFFF9
        }
        c.ebx = c.ebx << (c.ecx & 31);  // 000846C3 shl ebx, cl
        if (c.eax >= 0xCu) {  // 000846C8 jb 0x000846CF
            c.eax = c.eax - 0xCu;  // 000846CA sub eax, 0x0C
            goto loc_00084720;  // 000846CD jmp 0x00084720
        }
        c.edx = c.edx + 0x4u;  // 000846CF add edx, 0x04
        c.eax = c.eax + 0x14u;  // 000846D2 add eax, 0x14
        goto loc_00084720;  // 000846D5 jmp 0x00084720
    }
    if (((c.ebx & 0xFF) & 0x1u) != 0) {  // 000846DA jz 0x00084708
        c.esi = c.ebx;  // 000846DC mov esi, ebx
        c.esi = uint32_t(int32_t(c.esi) >> 1u);  // 000846DE sar esi, 0x01
        c.ebx = uint32_t(int32_t(c.ebx) >> 4u);  // 000846E0 sar ebx, 0x04
        c.esi = c.esi & 0x7u;  // 000846E3 and esi, 0x07
        c.ebx = c.ebx & 0x7u;  // 000846E6 and ebx, 0x07
        c.esi = c.esi + 1u;  // 000846E9 inc esi
        if (((c.ebx & 0xFF) & 0x4u) == 0) {  // 000846ED jnz 0x000846F2
            c.ebx = c.ebx + 0xFFFFFFF9u;  // 000846EF add ebx, 0xFFFFFFF9
        }
        c.ecx = c.esi;  // 000846F2 mov ecx, esi
        c.ebx = c.ebx << (c.ecx & 31);  // 000846F4 shl ebx, cl
        if (c.eax >= 0x7u) {  // 000846F9 jb 0x00084700
            c.eax = c.eax - 0x7u;  // 000846FB sub eax, 0x07
            goto loc_00084720;  // 000846FE jmp 0x00084720
        }
        c.edx = c.edx + 0x4u;  // 00084700 add edx, 0x04
        c.eax = c.eax + 0x19u;  // 00084703 add eax, 0x19
        goto loc_00084720;  // 00084706 jmp 0x00084720
    }
    c.ebx = uint32_t(int32_t(c.ebx) >> 1u);  // 00084708 sar ebx, 0x01
    c.ebx = c.ebx & 0xFu;  // 0008470A and ebx, 0x0F
    c.ebx = c.ebx - 0x8u;  // 0008470D sub ebx, 0x08
    if (c.eax >= 0x5u) {  // 00084713 jb 0x0008471A
        c.eax = c.eax - 0x5u;  // 00084715 sub eax, 0x05
        goto loc_00084720;  // 00084718 jmp 0x00084720
    }
    c.edx = c.edx + 0x4u;  // 0008471A add edx, 0x04
    c.eax = c.eax + 0x1Bu;  // 0008471D add eax, 0x1B
loc_00084720:
    c.ecx = R32(c.esp + 0x24u);  // 00084720 mov ecx, [esp+0x24]
    W32(c.ecx, c.ebx);  // 00084724 mov [ecx], ebx
    c.ebx = R32(c.esp + 0x1Cu);  // 00084726 mov ebx, [esp+0x1C]
    c.esi = 0x20u;  // 0008472A mov esi, 0x20
    c.esi = c.esi - c.eax;  // 0008472F sub esi, eax
    SetLow8(c.ecx, (c.eax & 0xFF));  // 00084731 mov cl, al
    c.eax = R32(c.esp + 0x20u);  // 00084733 mov eax, [esp+0x20]
    c.esi = c.esi >> 3u;  // 00084737 shr esi, 0x03
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 0008473A neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 0008473C and cl, 0x07
    ua = c.eax;
    c.edi = c.esi + c.edx * 1 - 0x8u;  // 00084741 lea edi, [esi+edx*1-0x08]
    c.esi = c.ebx - 0x8u;  // 00084745 lea esi, [ebx-0x08]
    W8(c.esp + 0xFu, uint8_t((c.ecx & 0xFF)));  // 00084748 mov byte ptr [esp+0x0F], cl
    W8(c.ebx - 0x4u, uint8_t((c.ecx & 0xFF)));  // 0008474C mov byte ptr [ebx-0x04], cl
    W32(c.esi, c.edi);  // 0008474F mov [esi], edi
    if (ua != 0) {  // 00084751 jz 0x0008476C
        c.edx = c.eax;  // 00084753 mov edx, eax
        SetLow8(c.eax, (c.eax & 0xFF) & 0x7u);  // 00084755 and al, 0x07
        c.edx = c.edx >> 3u;  // 00084757 shr edx, 0x03
        SetLow8(c.eax, (c.eax & 0xFF) + (c.ecx & 0xFF));  // 0008475A add al, cl
        c.edx = c.edx + c.edi;  // 0008475C add edx, edi
        ua = (c.eax & 0xFF); ub = 0x8u;
        W32(c.ebx, c.edx);  // 00084760 mov [ebx], edx
        W8(c.ebx + 0x4u, uint8_t((c.eax & 0xFF)));  // 00084762 mov byte ptr [ebx+0x04], al
        if (ua < ub) goto loc_000847A6;  // 00084765 jb 0x000847A6
        c.edx = c.edx + 1u;  // 00084767 inc edx
        SetLow8(c.eax, (c.eax & 0xFF) - 0x8u);  // 00084768 sub al, 0x08
        goto loc_000847A1;  // 0008476A jmp 0x000847A1
    }
    if (R32(c.esp + 0x18u) >= 0x2u) goto loc_000847A6;  // 00084771 jnb 0x000847A6
    c.eax = R32(c.ebp + 0x8u);  // 00084773 mov eax, [ebp+0x08]
    if (c.eax > 0x2u) {  // 00084779 jbe 0x00084791
        c.eax = c.eax + 0xFFFFFFFEu;  // 0008477B add eax, 0xFFFFFFFE
        Push(c, c.eax);  // 0008477E push eax
        Push(c, 0x0u);  // 0008477F push 0x00
        c.eax = c.esp + 0x34u;  // 00084781 lea eax, [esp+0x34]
        Push(c, c.eax);  // 00084785 push eax
        c.ecx = c.esi;  // 00084786 mov ecx, esi
        CallAt(c, 0x0007CEA0, 0x0008478D);  // 00084788 call 0x0007CEA0
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0xFu)));  // 0008478D mov cl, byte ptr [esp+0x0F]
    }
    c.edx = R32(c.esi);  // 00084791 mov edx, [esi]
    SetLow8(c.eax, uint32_t(R8(c.ebx - 0x4u)));  // 00084793 mov al, byte ptr [ebx-0x04]
    W32(c.esi, c.edi);  // 00084796 mov [esi], edi
    W8(c.ebx - 0x4u, uint8_t((c.ecx & 0xFF)));  // 00084798 mov byte ptr [ebx-0x04], cl
    W16(c.ebx - 0x2u, uint16_t(0x0u));  // 0008479B mov word ptr [ebx-0x02], 0x00
loc_000847A1:
    W32(c.ebx, c.edx);  // 000847A1 mov [ebx], edx
    W8(c.ebx + 0x4u, uint8_t((c.eax & 0xFF)));  // 000847A3 mov byte ptr [ebx+0x04], al
loc_000847A6:
    c.eax = R32(c.esp + 0x18u);  // 000847A6 mov eax, [esp+0x18]
    c.esi = R32(c.esp + 0x24u);  // 000847AA mov esi, [esp+0x24]
    c.eax = c.eax + 1u;  // 000847AE inc eax
    c.esi = c.esi + 0x4u;  // 000847AF add esi, 0x04
    c.ebx = c.ebx + 0x8u;  // 000847B2 add ebx, 0x08
    ua = c.eax; ub = 0x3u;
    W32(c.esp + 0x18u, c.eax);  // 000847B8 mov [esp+0x18], eax
    W32(c.esp + 0x24u, c.esi);  // 000847BC mov [esp+0x24], esi
    W32(c.esp + 0x1Cu, c.ebx);  // 000847C0 mov [esp+0x1C], ebx
    if (ua < ub) goto loc_00084411;  // 000847C4 jb 0x00084411
    c.xmm[2] = M128(c.esp + 0x40u);  // 000847CA movaps xmm2, [esp+0x40]
    c.xmm[0] = c.xmm[2];  // 000847CF movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[2]);  // 000847D2 mulps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 000847D5 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000847D8 shufps xmm1, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 000847DC movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 000847DF shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000847E3 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000847E7 addss xmm0, xmm1
    c.xmm[1] = M128(0x7C2190u);  // 000847EB movaps xmm1, [0x007C2190]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000847F2 subss xmm1, xmm0
    c.xmm[0] = M128(0x7C2100u);  // 000847F6 movaps xmm0, [0x007C2100]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = ~a & b; } }  // 000847FD andnps xmm0, xmm1
    c.xmm[1] = M128(0x7C2160u);  // 00084800 movaps xmm1, [0x007C2160]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    M128(c.esp + 0x30u) = c.xmm[0];  // 0008480A movaps [esp+0x30], xmm0
    if (!((fa < fb || fa > fb))) {  // 0008480F jnz 0x00084838
        c.ecx = R32(c.esp + 0x30u);  // 00084811 mov ecx, [esp+0x30]
        c.edx = R32(c.esp + 0x34u);  // 00084815 mov edx, [esp+0x34]
        c.eax = R32(c.esp + 0x38u);  // 00084819 mov eax, [esp+0x38]
        W32(c.esp + 0x40u, c.ecx);  // 0008481D mov [esp+0x40], ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 00084821 mov ecx, [esp+0x3C]
        W32(c.esp + 0x44u, c.edx);  // 00084825 mov [esp+0x44], edx
        W32(c.esp + 0x48u, c.eax);  // 00084829 mov [esp+0x48], eax
        W32(c.esp + 0x4Cu, c.ecx);  // 0008482D mov [esp+0x4C], ecx
        c.xmm[0] = M128(c.esp + 0x40u);  // 00084831 movaps xmm0, [esp+0x40]
        goto loc_00084874;  // 00084836 jmp 0x00084874
    }
    c.xmm[3] = M128(0x7C2150u);  // 00084838 movaps xmm3, [0x007C2150]
    M128(c.esp + 0x40u) = c.xmm[0];  // 0008483F movaps [esp+0x40], xmm0
    { float a = c.xmm[1].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[1].f[0] = 1.0f / std::sqrt(b); }  // 00084844 rsqrtss xmm1, xmm0
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 00084848 movss [esp+0x40], xmm1
    c.xmm[1] = M128(c.esp + 0x40u);  // 0008484E movaps xmm1, [esp+0x40]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00084853 mulss xmm0, xmm1
    c.xmm[4] = c.xmm[0];  // 00084857 movaps xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 0008485A mulss xmm4, xmm1
    c.xmm[1] = M128(0x7C2140u);  // 0008485E movaps xmm1, [0x007C2140]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 00084865 subss xmm1, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00084869 mulss xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 0008486D movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00084870 mulss xmm0, xmm3
loc_00084874:
    c.eax = R32(c.esp + 0x28u);  // 00084874 mov eax, [esp+0x28]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x15u)));  // 00084878 mov cl, byte ptr [eax+0x15]
    c.xmm[1] = c.xmm[2];  // 0008487B movaps xmm1, xmm2
    ShufPs(c.xmm[1], c.xmm[0], 0x02u);  // 0008487E shufps xmm1, xmm0, 0x02
    c.edi = Pop(c);  // 00084882 pop edi
    c.xmm[0] = c.xmm[2];  // 00084883 movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[2], 0x10u);  // 00084886 shufps xmm0, xmm2, 0x10
    SetLow8(c.ecx, (c.ecx & 0xFF) | 0x80u);  // 0008488A or cl, 0x80
    c.esi = Pop(c);  // 0008488D pop esi
    ShufPs(c.xmm[0], c.xmm[1], 0x88u);  // 0008488E shufps xmm0, xmm1, 0x88
    M128(c.eax) = c.xmm[0];  // 00084892 movups [eax], xmm0
    W8(c.eax + 0x15u, uint8_t((c.ecx & 0xFF)));  // 00084895 mov byte ptr [eax+0x15], cl
    c.ebx = Pop(c);  // 00084898 pop ebx
    c.esp = c.ebp;  // 00084899 mov esp, ebp
    c.ebp = Pop(c);  // 0008489B pop ebp
    return Ret(c, 0x10);  // 0008489C ret 0x10
}

// NAL_QuatReader_DecodeFloatFrames (00084970)
// NAL_QuatReader_DecodeFloatFrames (reader in ecx; stdcall: dst, stride, count, scale; `esp` the entry esp): count
// quaternions (4 floats) stride apart. The reader's pending frames first (mode bit 7: its quaternion as is; bit 6:
// rotated by its delta at +0x28 first; the mode + 0xc0 per frame); then its three entropy readers decode the frames'
// int deltas into dst itself (NAL_EntropyReader_Decode), each summed into +0x28..+0x30, made a unit quaternion
// (scaled by |scale|), multiplied with the running one and renormalized (rsqrtss and one Newton step), and stored.
// The game's 16-byte aligned locals and xmm0..xmm7 as it leaves them; eax as the game leaves it
void NAL_QuatReader_DecodeFloatFrames(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 00084970 push ebp
    c.ebp = c.esp;  // 00084971 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00084973 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x74u;  // 00084976 sub esp, 0x74
    Push(c, c.ebx);  // 00084979 push ebx
    c.ebx = R32(c.ebp + 0x10u);  // 0008497A mov ebx, [ebp+0x10]
    ua = c.ebx;
    Push(c, c.esi);  // 0008497F push esi
    Push(c, c.edi);  // 00084980 push edi
    c.esi = c.ecx;  // 00084981 mov esi, ecx
    if (ua == 0) goto loc_00084E03;  // 00084983 jz 0x00084E03
    c.xmm[0] = X86Xmm{};  // 00084989 xorps xmm0, xmm0
    LoadSS(c, 4, R32(c.ebp + 0x14u));  // 0008498C movss xmm4, dword ptr [ebp+0x14]
    if (c.xmm[0].f[0] > c.xmm[4].f[0]) {  // 00084994 jbe 0x0008499D
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 00084996 subss xmm0, xmm4
        c.xmm[4] = c.xmm[0];  // 0008499A movaps xmm4, xmm0
    }
    ua = uint32_t(R8(c.esi + 0x15u)); ub = 0xC0u;
    c.edi = R32(c.ebp + 0x8u);  // 000849A1 mov edi, [ebp+0x08]
    c.xmm[4].u[0] = c.xmm[4].u[0];  // 000849A4 movss xmm4, xmm4
    ShufPs(c.xmm[4], c.xmm[4], 0x00u);  // 000849A8 shufps xmm4, xmm4, 0x00
    M128(c.esp + 0x60u) = c.xmm[4];  // 000849AC movaps [esp+0x60], xmm4
    if ((ua & ub) == 0) goto loc_00084B6C;  // 000849B1 jz 0x00084B6C
    goto loc_000849C0;  // 000849B7 jmp 0x000849C0
loc_000849C0:
    if ((uint32_t(R8(c.esi + 0x15u)) & 0x40u) == 0) goto loc_00084B30;  // 000849C4 jz 0x00084B30
    c.xmm[0].f[0] = float(int32_t(R32(c.esi + 0x28u)));  // 000849CA cvtsi2ss xmm0, [esi+0x28]
    c.xmm[1] = c.xmm[4];  // 000849CF movaps xmm1, xmm4
    ShufPs(c.xmm[1], c.xmm[4], 0x00u);  // 000849D2 shufps xmm1, xmm4, 0x00
    c.xmm[2] = c.xmm[1];  // 000849D6 movaps xmm2, xmm1
    c.xmm[1].f[0] = float(int32_t(R32(c.esi + 0x30u)));  // 000849D9 cvtsi2ss xmm1, [esi+0x30]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 000849DE movss [esp+0x3C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 000849E4 movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 000849EA movss [esp+0x38], xmm1
    c.xmm[1].f[0] = float(int32_t(R32(c.esi + 0x2Cu)));  // 000849F0 cvtsi2ss xmm1, [esi+0x2C]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 000849F5 movss [esp+0x34], xmm1
    c.xmm[1] = M128(c.esp + 0x30u);  // 000849FB movaps xmm1, [esp+0x30]
    MulPs(c.xmm[1], c.xmm[2]);  // 00084A00 mulps xmm1, xmm2
    c.xmm[0] = c.xmm[1];  // 00084A03 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 00084A06 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 00084A09 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 00084A0C shufps xmm2, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 00084A10 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 00084A13 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00084A17 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00084A1B addss xmm0, xmm2
    c.xmm[2] = M128(0x7C2190u);  // 00084A1F movaps xmm2, [0x007C2190]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00084A26 subss xmm2, xmm0
    c.xmm[0] = M128(0x7C2100u);  // 00084A2A movaps xmm0, [0x007C2100]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = ~a & b; } }  // 00084A31 andnps xmm0, xmm2
    c.xmm[2] = M128(0x7C2160u);  // 00084A34 movaps xmm2, [0x007C2160]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    M128(c.esp + 0x40u) = c.xmm[0];  // 00084A3E movaps [esp+0x40], xmm0
    if (!((fa < fb || fa > fb))) {  // 00084A43 jnz 0x00084A6C
        c.eax = R32(c.esp + 0x40u);  // 00084A45 mov eax, [esp+0x40]
        c.ecx = R32(c.esp + 0x44u);  // 00084A49 mov ecx, [esp+0x44]
        c.edx = R32(c.esp + 0x48u);  // 00084A4D mov edx, [esp+0x48]
        W32(c.esp + 0x20u, c.eax);  // 00084A51 mov [esp+0x20], eax
        c.eax = R32(c.esp + 0x4Cu);  // 00084A55 mov eax, [esp+0x4C]
        W32(c.esp + 0x24u, c.ecx);  // 00084A59 mov [esp+0x24], ecx
        W32(c.esp + 0x28u, c.edx);  // 00084A5D mov [esp+0x28], edx
        W32(c.esp + 0x2Cu, c.eax);  // 00084A61 mov [esp+0x2C], eax
        c.xmm[0] = M128(c.esp + 0x20u);  // 00084A65 movaps xmm0, [esp+0x20]
        goto loc_00084AAD;  // 00084A6A jmp 0x00084AAD
    }
    c.xmm[3] = M128(0x7C2150u);  // 00084A6C movaps xmm3, [0x007C2150]
    M128(c.esp + 0x50u) = c.xmm[0];  // 00084A73 movaps [esp+0x50], xmm0
    { float a = c.xmm[2].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[2].f[0] = 1.0f / std::sqrt(b); }  // 00084A78 rsqrtss xmm2, xmm0
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 00084A7C movss [esp+0x50], xmm2
    c.xmm[2] = M128(c.esp + 0x50u);  // 00084A82 movaps xmm2, [esp+0x50]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00084A87 mulss xmm0, xmm2
    c.xmm[5] = c.xmm[0];  // 00084A8B movaps xmm5, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[2].f[0]);  // 00084A8E mulss xmm5, xmm2
    c.xmm[2] = M128(0x7C2140u);  // 00084A92 movaps xmm2, [0x007C2140]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[5].f[0];  // 00084A99 subss xmm2, xmm5
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00084A9D mulss xmm2, xmm0
    c.xmm[0] = c.xmm[2];  // 00084AA1 movaps xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00084AA4 mulss xmm0, xmm3
    M128(c.esp + 0x20u) = c.xmm[0];  // 00084AA8 movaps [esp+0x20], xmm0
loc_00084AAD:
    c.xmm[2] = c.xmm[1];  // 00084AAD movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[0], 0x02u);  // 00084AB0 shufps xmm2, xmm0, 0x02
    c.xmm[0] = c.xmm[1];  // 00084AB4 movaps xmm0, xmm1
    ShufPs(c.xmm[0], c.xmm[1], 0x10u);  // 00084AB7 shufps xmm0, xmm1, 0x10
    c.xmm[1] = M128(c.esi);  // 00084ABB movaps xmm1, [esi]
    ShufPs(c.xmm[0], c.xmm[2], 0x88u);  // 00084ABE shufps xmm0, xmm2, 0x88
    c.xmm[2] = c.xmm[0];  // 00084AC2 movaps xmm2, xmm0
    MulPs(c.xmm[2], c.xmm[1]);  // 00084AC5 mulps xmm2, xmm1
    c.xmm[3] = c.xmm[2];  // 00084AC8 movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0x4Eu);  // 00084ACB shufps xmm3, xmm2, 0x4E
    AddPs(c.xmm[3], c.xmm[2]);  // 00084ACF addps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 00084AD2 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xC9u);  // 00084AD5 shufps xmm2, xmm0, 0xC9
    MulPs(c.xmm[2], c.xmm[1]);  // 00084AD9 mulps xmm2, xmm1
    c.xmm[5] = c.xmm[2];  // 00084ADC movaps xmm5, xmm2
    c.xmm[2] = c.xmm[1];  // 00084ADF movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xC9u);  // 00084AE2 shufps xmm2, xmm1, 0xC9
    c.xmm[6] = c.xmm[0];  // 00084AE6 movaps xmm6, xmm0
    MulPs(c.xmm[6], c.xmm[2]);  // 00084AE9 mulps xmm6, xmm2
    c.xmm[2] = c.xmm[6];  // 00084AEC movaps xmm2, xmm6
    SubPs(c.xmm[2], c.xmm[5]);  // 00084AEF subps xmm2, xmm5
    c.xmm[5] = M128(0x8375D0u);  // 00084AF2 movaps xmm5, [0x008375D0]
    c.xmm[6] = c.xmm[3];  // 00084AF9 movaps xmm6, xmm3
    ShufPs(c.xmm[6], c.xmm[3], 0x11u);  // 00084AFC shufps xmm6, xmm3, 0x11
    AddPs(c.xmm[6], c.xmm[3]);  // 00084B00 addps xmm6, xmm3
    c.xmm[3] = c.xmm[2];  // 00084B03 movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0xC9u);  // 00084B06 shufps xmm3, xmm2, 0xC9
    c.xmm[2] = c.xmm[1];  // 00084B0A movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xFFu);  // 00084B0D shufps xmm2, xmm1, 0xFF
    MulPs(c.xmm[6], c.xmm[5]);  // 00084B11 mulps xmm6, xmm5
    c.xmm[5] = c.xmm[0];  // 00084B14 movaps xmm5, xmm0
    MulPs(c.xmm[5], c.xmm[2]);  // 00084B17 mulps xmm5, xmm2
    c.xmm[2] = c.xmm[0];  // 00084B1A movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xFFu);  // 00084B1D shufps xmm2, xmm0, 0xFF
    MulPs(c.xmm[1], c.xmm[2]);  // 00084B21 mulps xmm1, xmm2
    AddPs(c.xmm[1], c.xmm[5]);  // 00084B24 addps xmm1, xmm5
    AddPs(c.xmm[1], c.xmm[3]);  // 00084B27 addps xmm1, xmm3
    SubPs(c.xmm[1], c.xmm[6]);  // 00084B2A subps xmm1, xmm6
    M128(c.esi) = c.xmm[1];  // 00084B2D movups [esi], xmm1
loc_00084B30:
    c.ecx = c.esi;  // 00084B30 mov ecx, esi
    c.eax = R32(c.ecx);  // 00084B32 mov eax, [ecx]
    c.edx = c.edi;  // 00084B34 mov edx, edi
    W32(c.edx, c.eax);  // 00084B36 mov [edx], eax
    c.eax = R32(c.ecx + 0x4u);  // 00084B38 mov eax, [ecx+0x04]
    W32(c.edx + 0x4u, c.eax);  // 00084B3B mov [edx+0x04], eax
    c.eax = R32(c.ecx + 0x8u);  // 00084B3E mov eax, [ecx+0x08]
    W32(c.edx + 0x8u, c.eax);  // 00084B41 mov [edx+0x08], eax
    c.ecx = R32(c.ecx + 0xCu);  // 00084B44 mov ecx, [ecx+0x0C]
    W32(c.edx + 0xCu, c.ecx);  // 00084B47 mov [edx+0x0C], ecx
    c.ecx = R32(c.ebp + 0xCu);  // 00084B4A mov ecx, [ebp+0x0C]
    SetLow8(c.edx, uint32_t(R8(c.esi + 0x15u)));  // 00084B4D mov dl, byte ptr [esi+0x15]
    c.edi = c.edi + c.ecx;  // 00084B50 add edi, ecx
    SetLow8(c.eax, 0xC0u);  // 00084B52 mov al, 0xC0
    c.ebx = c.ebx - 1u;  // 00084B54 dec ebx
    SetLow8(c.edx, (c.edx & 0xFF) + (c.eax & 0xFF));  // 00084B55 add dl, al
    ua = c.ebx;
    W8(c.esi + 0x15u, uint8_t((c.edx & 0xFF)));  // 00084B59 mov byte ptr [esi+0x15], dl
    if (ua == 0) goto loc_00084E03;  // 00084B5C jz 0x00084E03
    SetLow8(c.ecx, (c.edx & 0xFF));  // 00084B62 mov cl, dl
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) != 0) goto loc_000849C0;  // 00084B66 jnz 0x000849C0
loc_00084B6C:
    c.edx = R32(c.ebp + 0xCu);  // 00084B6C mov edx, [ebp+0x0C]
    Push(c, c.ebx);  // 00084B6F push ebx
    Push(c, c.edx);  // 00084B70 push edx
    Push(c, c.edi);  // 00084B71 push edi
    c.ecx = c.esi + 0x10u;  // 00084B72 lea ecx, [esi+0x10]
    CallAt(c, 0x0007CEA0, 0x00084B7A);  // 00084B75 call 0x0007CEA0
    c.eax = R32(c.ebp + 0xCu);  // 00084B7A mov eax, [ebp+0x0C]
    Push(c, c.ebx);  // 00084B7D push ebx
    Push(c, c.eax);  // 00084B7E push eax
    c.ecx = c.edi + 0x4u;  // 00084B7F lea ecx, [edi+0x04]
    Push(c, c.ecx);  // 00084B82 push ecx
    c.ecx = c.esi + 0x18u;  // 00084B83 lea ecx, [esi+0x18]
    CallAt(c, 0x0007CEA0, 0x00084B8B);  // 00084B86 call 0x0007CEA0
    c.edx = R32(c.ebp + 0xCu);  // 00084B8B mov edx, [ebp+0x0C]
    Push(c, c.ebx);  // 00084B8E push ebx
    Push(c, c.edx);  // 00084B8F push edx
    c.eax = c.edi + 0x8u;  // 00084B90 lea eax, [edi+0x08]
    Push(c, c.eax);  // 00084B93 push eax
    c.ecx = c.esi + 0x20u;  // 00084B94 lea ecx, [esi+0x20]
    CallAt(c, 0x0007CEA0, 0x00084B9C);  // 00084B97 call 0x0007CEA0
    c.ecx = R32(c.esi + 0x2Cu);  // 00084B9C mov ecx, [esi+0x2C]
    c.edx = R32(c.esi + 0x30u);  // 00084B9F mov edx, [esi+0x30]
    c.xmm[2] = M128(c.esp + 0x60u);  // 00084BA2 movaps xmm2, [esp+0x60]
    c.eax = R32(c.esi + 0x28u);  // 00084BA7 mov eax, [esi+0x28]
    W32(c.esp + 0x1Cu, c.ecx);  // 00084BAA mov [esp+0x1C], ecx
    W32(c.esp + 0x14u, c.edx);  // 00084BAE mov [esp+0x14], edx
    c.ecx = c.esi;  // 00084BB2 mov ecx, esi
    c.edx = R32(c.ecx);  // 00084BB4 mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 00084BB6 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 00084BBA mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 00084BBD mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 00084BC1 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00084BC4 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x2Cu, c.ecx);  // 00084BC7 mov [esp+0x2C], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00084BCB mov ecx, [esp+0x1C]
    W32(c.esp + 0x28u, c.edx);  // 00084BCF mov [esp+0x28], edx
    c.xmm[1] = M128(c.esp + 0x20u);  // 00084BD3 movaps xmm1, [esp+0x20]
    ShufPs(c.xmm[2], c.xmm[2], 0x00u);  // 00084BD8 shufps xmm2, xmm2, 0x00
    M128(c.esp + 0x70u) = c.xmm[2];  // 00084BDC movaps [esp+0x70], xmm2
    W32(c.esp + 0x18u, c.ebx);  // 00084BE1 mov [esp+0x18], ebx
    goto loc_00084BEC;  // 00084BE5 jmp 0x00084BEC
loc_00084BE7:
    c.xmm[2] = M128(c.esp + 0x70u);  // 00084BE7 movaps xmm2, [esp+0x70]
loc_00084BEC:
    c.ebx = R32(c.edi);  // 00084BEC mov ebx, [edi]
    c.edx = R32(c.esp + 0x14u);  // 00084BEE mov edx, [esp+0x14]
    c.xmm[5] = M128(0x7C2150u);  // 00084BF2 movaps xmm5, [0x007C2150]
    c.eax = c.eax + c.ebx;  // 00084BF9 add eax, ebx
    c.ecx = c.ecx + R32(c.edi + 0x4u);  // 00084BFB add ecx, [edi+0x04]
    c.edx = c.edx + R32(c.edi + 0x8u);  // 00084BFE add edx, [edi+0x08]
    c.xmm[3].f[0] = float(int32_t(c.edx));  // 00084C01 cvtsi2ss xmm3, edx
    W32(c.esp + 0x48u, c.xmm[3].u[0]);  // 00084C05 movss [esp+0x48], xmm3
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00084C0B cvtsi2ss xmm0, eax
    c.xmm[3].f[0] = float(int32_t(c.ecx));  // 00084C0F cvtsi2ss xmm3, ecx
    W32(c.esp + 0x44u, c.xmm[3].u[0]);  // 00084C13 movss [esp+0x44], xmm3
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00084C19 movss [esp+0x4C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00084C1F movss [esp+0x40], xmm0
    c.xmm[0] = M128(c.esp + 0x40u);  // 00084C25 movaps xmm0, [esp+0x40]
    MulPs(c.xmm[0], c.xmm[2]);  // 00084C2A mulps xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 00084C2D movaps xmm2, xmm0
    MulPs(c.xmm[2], c.xmm[0]);  // 00084C30 mulps xmm2, xmm0
    c.xmm[3] = c.xmm[2];  // 00084C33 movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0xAAu);  // 00084C36 shufps xmm3, xmm2, 0xAA
    c.xmm[4] = c.xmm[2];  // 00084C3A movaps xmm4, xmm2
    ShufPs(c.xmm[4], c.xmm[2], 0x55u);  // 00084C3D shufps xmm4, xmm2, 0x55
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 00084C41 addss xmm2, xmm4
    c.xmm[4] = M128(0x7C2140u);  // 00084C45 movaps xmm4, [0x007C2140]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 00084C4C addss xmm2, xmm3
    c.xmm[3] = M128(0x7C2190u);  // 00084C50 movaps xmm3, [0x007C2190]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];  // 00084C57 subss xmm3, xmm2
    c.xmm[2] = M128(0x7C2100u);  // 00084C5B movaps xmm2, [0x007C2100]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = ~a & b; } }  // 00084C62 andnps xmm2, xmm3
    c.xmm[3] = M128(0x7C2160u);  // 00084C65 movaps xmm3, [0x007C2160]
    fa = c.xmm[2].f[0]; fb = c.xmm[3].f[0];
    W32(c.esp + 0x14u, c.edx);  // 00084C6F mov [esp+0x14], edx
    M128(c.esp + 0x50u) = c.xmm[2];  // 00084C73 movaps [esp+0x50], xmm2
    if (!((fa < fb || fa > fb))) {  // 00084C78 jnz 0x00084CA1
        c.edx = R32(c.esp + 0x50u);  // 00084C7A mov edx, [esp+0x50]
        W32(c.esp + 0x30u, c.edx);  // 00084C7E mov [esp+0x30], edx
        c.edx = R32(c.esp + 0x54u);  // 00084C82 mov edx, [esp+0x54]
        W32(c.esp + 0x34u, c.edx);  // 00084C86 mov [esp+0x34], edx
        c.edx = R32(c.esp + 0x58u);  // 00084C8A mov edx, [esp+0x58]
        W32(c.esp + 0x38u, c.edx);  // 00084C8E mov [esp+0x38], edx
        c.edx = R32(c.esp + 0x5Cu);  // 00084C92 mov edx, [esp+0x5C]
        W32(c.esp + 0x3Cu, c.edx);  // 00084C96 mov [esp+0x3C], edx
        c.xmm[2] = M128(c.esp + 0x30u);  // 00084C9A movaps xmm2, [esp+0x30]
        goto loc_00084CD7;  // 00084C9F jmp 0x00084CD7
    }
    M128(c.esp + 0x60u) = c.xmm[2];  // 00084CA1 movaps [esp+0x60], xmm2
    { float a = c.xmm[3].f[0], b = c.xmm[2].f[0]; (void)a; c.xmm[3].f[0] = 1.0f / std::sqrt(b); }  // 00084CA6 rsqrtss xmm3, xmm2
    W32(c.esp + 0x60u, c.xmm[3].u[0]);  // 00084CAA movss [esp+0x60], xmm3
    c.xmm[3] = M128(c.esp + 0x60u);  // 00084CB0 movaps xmm3, [esp+0x60]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 00084CB5 mulss xmm2, xmm3
    c.xmm[6] = c.xmm[2];  // 00084CB9 movaps xmm6, xmm2
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 00084CBC mulss xmm6, xmm3
    c.xmm[3] = c.xmm[4];  // 00084CC0 movaps xmm3, xmm4
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[6].f[0];  // 00084CC3 subss xmm3, xmm6
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00084CC7 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[3];  // 00084CCB movaps xmm2, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 00084CCE mulss xmm2, xmm5
    M128(c.esp + 0x30u) = c.xmm[2];  // 00084CD2 movaps [esp+0x30], xmm2
loc_00084CD7:
    c.xmm[3] = c.xmm[0];  // 00084CD7 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[2], 0x02u);  // 00084CDA shufps xmm3, xmm2, 0x02
    c.xmm[2] = c.xmm[0];  // 00084CDE movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x10u);  // 00084CE1 shufps xmm2, xmm0, 0x10
    c.xmm[0] = c.xmm[2];  // 00084CE5 movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[3], 0x88u);  // 00084CE8 shufps xmm0, xmm3, 0x88
    c.xmm[2] = c.xmm[0];  // 00084CEC movaps xmm2, xmm0
    MulPs(c.xmm[2], c.xmm[1]);  // 00084CEF mulps xmm2, xmm1
    c.xmm[3] = c.xmm[2];  // 00084CF2 movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0x4Eu);  // 00084CF5 shufps xmm3, xmm2, 0x4E
    AddPs(c.xmm[3], c.xmm[2]);  // 00084CF9 addps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 00084CFC movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xC9u);  // 00084CFF shufps xmm2, xmm0, 0xC9
    MulPs(c.xmm[2], c.xmm[1]);  // 00084D03 mulps xmm2, xmm1
    c.xmm[6] = c.xmm[2];  // 00084D06 movaps xmm6, xmm2
    c.xmm[2] = c.xmm[1];  // 00084D09 movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xC9u);  // 00084D0C shufps xmm2, xmm1, 0xC9
    c.xmm[7] = c.xmm[0];  // 00084D10 movaps xmm7, xmm0
    MulPs(c.xmm[7], c.xmm[2]);  // 00084D13 mulps xmm7, xmm2
    c.xmm[2] = c.xmm[7];  // 00084D16 movaps xmm2, xmm7
    SubPs(c.xmm[2], c.xmm[6]);  // 00084D19 subps xmm2, xmm6
    c.xmm[6] = M128(0x8375D0u);  // 00084D1C movaps xmm6, [0x008375D0]
    c.xmm[7] = c.xmm[3];  // 00084D23 movaps xmm7, xmm3
    ShufPs(c.xmm[7], c.xmm[3], 0x11u);  // 00084D26 shufps xmm7, xmm3, 0x11
    AddPs(c.xmm[7], c.xmm[3]);  // 00084D2A addps xmm7, xmm3
    c.xmm[3] = c.xmm[2];  // 00084D2D movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0xC9u);  // 00084D30 shufps xmm3, xmm2, 0xC9
    c.xmm[2] = c.xmm[1];  // 00084D34 movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xFFu);  // 00084D37 shufps xmm2, xmm1, 0xFF
    MulPs(c.xmm[7], c.xmm[6]);  // 00084D3B mulps xmm7, xmm6
    c.xmm[6] = c.xmm[0];  // 00084D3E movaps xmm6, xmm0
    MulPs(c.xmm[6], c.xmm[2]);  // 00084D41 mulps xmm6, xmm2
    c.xmm[2] = c.xmm[0];  // 00084D44 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xFFu);  // 00084D47 shufps xmm2, xmm0, 0xFF
    MulPs(c.xmm[1], c.xmm[2]);  // 00084D4B mulps xmm1, xmm2
    AddPs(c.xmm[1], c.xmm[6]);  // 00084D4E addps xmm1, xmm6
    c.xmm[0] = c.xmm[1];  // 00084D51 movaps xmm0, xmm1
    AddPs(c.xmm[0], c.xmm[3]);  // 00084D54 addps xmm0, xmm3
    SubPs(c.xmm[0], c.xmm[7]);  // 00084D57 subps xmm0, xmm7
    c.xmm[1] = c.xmm[0];  // 00084D5A movaps xmm1, xmm0
    MulPs(c.xmm[1], c.xmm[0]);  // 00084D5D mulps xmm1, xmm0
    c.xmm[2] = c.xmm[1];  // 00084D60 movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0x0Eu);  // 00084D63 shufps xmm2, xmm1, 0x0E
    AddPs(c.xmm[1], c.xmm[2]);  // 00084D67 addps xmm1, xmm2
    c.xmm[2] = c.xmm[1];  // 00084D6A movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0x01u);  // 00084D6D shufps xmm2, xmm1, 0x01
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00084D71 addss xmm1, xmm2
    M128(c.esp + 0x60u) = c.xmm[1];  // 00084D75 movaps [esp+0x60], xmm1
    { float a = c.xmm[2].f[0], b = c.xmm[1].f[0]; (void)a; c.xmm[2].f[0] = 1.0f / std::sqrt(b); }  // 00084D7A rsqrtss xmm2, xmm1
    W32(c.esp + 0x60u, c.xmm[2].u[0]);  // 00084D7E movss [esp+0x60], xmm2
    c.xmm[2] = M128(c.esp + 0x60u);  // 00084D84 movaps xmm2, [esp+0x60]
    c.xmm[3] = c.xmm[2];  // 00084D89 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00084D8C mulss xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 00084D90 mulss xmm3, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[3].f[0];  // 00084D94 subss xmm4, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 00084D98 mulss xmm4, xmm2
    c.xmm[1] = c.xmm[4];  // 00084D9C movaps xmm1, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 00084D9F mulss xmm1, xmm5
    c.xmm[2] = c.xmm[1];  // 00084DA3 movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0x00u);  // 00084DA6 shufps xmm2, xmm1, 0x00
    MulPs(c.xmm[0], c.xmm[2]);  // 00084DAA mulps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 00084DAD movaps xmm1, xmm0
    M128(c.esp + 0x20u) = c.xmm[1];  // 00084DB0 movaps [esp+0x20], xmm1
    c.edx = R32(c.esp + 0x20u);  // 00084DB5 mov edx, [esp+0x20]
    c.ebx = c.edi;  // 00084DB9 mov ebx, edi
    W32(c.ebx, c.edx);  // 00084DBB mov [ebx], edx
    c.edx = R32(c.esp + 0x24u);  // 00084DBD mov edx, [esp+0x24]
    W32(c.ebx + 0x4u, c.edx);  // 00084DC1 mov [ebx+0x04], edx
    c.edx = R32(c.esp + 0x28u);  // 00084DC4 mov edx, [esp+0x28]
    W32(c.ebx + 0x8u, c.edx);  // 00084DC8 mov [ebx+0x08], edx
    c.edx = R32(c.esp + 0x2Cu);  // 00084DCB mov edx, [esp+0x2C]
    W32(c.ebx + 0xCu, c.edx);  // 00084DCF mov [ebx+0x0C], edx
    c.edi = c.edi + R32(c.ebp + 0xCu);  // 00084DD2 add edi, [ebp+0x0C]
    W32(c.esp + 0x18u, R32(c.esp + 0x18u) - 1u);  // 00084DD5 dec [esp+0x18]
    if (R32(c.esp + 0x18u) != 0) goto loc_00084BE7;  // 00084DD9 jnz 0x00084BE7
    W32(c.esi + 0x28u, c.eax);  // 00084DDF mov [esi+0x28], eax
    c.eax = R32(c.esp + 0x14u);  // 00084DE2 mov eax, [esp+0x14]
    W32(c.esi + 0x2Cu, c.ecx);  // 00084DE6 mov [esi+0x2C], ecx
    c.ecx = R32(c.esp + 0x20u);  // 00084DE9 mov ecx, [esp+0x20]
    W32(c.esi, c.ecx);  // 00084DED mov [esi], ecx
    c.ecx = R32(c.esp + 0x28u);  // 00084DEF mov ecx, [esp+0x28]
    W32(c.esi + 0x30u, c.eax);  // 00084DF3 mov [esi+0x30], eax
    c.eax = R32(c.esp + 0x24u);  // 00084DF6 mov eax, [esp+0x24]
    W32(c.esi + 0x4u, c.eax);  // 00084DFA mov [esi+0x04], eax
    W32(c.esi + 0x8u, c.ecx);  // 00084DFD mov [esi+0x08], ecx
    W32(c.esi + 0xCu, c.edx);  // 00084E00 mov [esi+0x0C], edx
loc_00084E03:
    c.edi = Pop(c);  // 00084E03 pop edi
    c.esi = Pop(c);  // 00084E04 pop esi
    c.ebx = Pop(c);  // 00084E05 pop ebx
    c.esp = c.ebp;  // 00084E06 mov esp, ebp
    c.ebp = Pop(c);  // 00084E08 pop ebp
    return Ret(c, 0x10);  // 00084E09 ret 0x10
}

// NAL_PackedQuat_DecodeBlock (00084E10)
// NAL_Packed16Quat_DecodeBlock / NAL_Packed8Quat_DecodeBlock (stdcall: context, &data, &stream, frames, stride; `esp`
// the entry esp): the data cursor aligned to `dst_align` (1: not at all), the static streams aligned (B + 4, its first
// float the scale); per active channel a quaternion reader in the game's frame (16 aligned, 0x40 below the saved
// ebp) set up on the byte-length-prefixed stream (NAL_QuatReader_Init: frames, stream A's value times B's scale, the
// data, 0) and decoded to the data cursor (`decoder`: frames quaternions, stride apart, the same scale, the shared
// deltas at 0x00906820; NAL_EntropyQuat_DecodeBlock's float decoder takes none), the stream moved past it and the data cursor on by `dst_step`; stream A 4 per channel. The
// group
void NAL_PackedQuat_DecodeBlock(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00084E10 push ebp
    c.ebp = c.esp;  // 00084E11 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00084E13 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 00084E16 sub esp, 0x54
    c.edx = R32(c.ebp + 0xCu);  // 00084E19 mov edx, [ebp+0x0C]
    Push(c, c.ebx);  // 00084E1C push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 00084E1D mov ebx, [ebp+0x08]
    c.eax = R32(c.ebx + 0x8u);  // 00084E20 mov eax, [ebx+0x08]
    c.ecx = R32(c.ebx + 0xCu);  // 00084E23 mov ecx, [ebx+0x0C]
    Push(c, c.esi);  // 00084E26 push esi
    c.esi = R32(c.edx);  // 00084E27 mov esi, [edx]
    c.esi = c.esi + 0xFu;  // 00084E29 add esi, 0x0F
    c.esi = c.esi & 0xFFFFFFF0u;  // 00084E2C and esi, 0xFFFFFFF0
    W32(c.edx, c.esi);  // 00084E2F mov [edx], esi
    Push(c, c.edi);  // 00084E31 push edi
    c.edi = R32(c.ecx);  // 00084E32 mov edi, [ecx]
    c.edi = c.edi + 0x3u;  // 00084E34 add edi, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 00084E37 and edi, 0xFFFFFFFC
    c.edx = c.edi + 0x4u;  // 00084E3A lea edx, [edi+0x04]
    W32(c.ecx, c.edx);  // 00084E3D mov [ecx], edx
    c.ecx = R32(c.eax);  // 00084E3F mov ecx, [eax]
    c.ecx = c.ecx + 0x3u;  // 00084E41 add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 00084E44 and ecx, 0xFFFFFFFC
    W32(c.eax, c.ecx);  // 00084E47 mov [eax], ecx
    W32(c.esp + 0x14u, c.eax);  // 00084E49 mov [esp+0x14], eax
    c.eax = R32(c.ebx + 0x4u);  // 00084E4D mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00084E50 mov ecx, [eax+0x28]
    c.edx = 0u;  // 00084E53 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x18u, c.edx);  // 00084E57 mov [esp+0x18], edx
    if (int32_t(ua) <= 0) goto loc_00084F1A;  // 00084E5B jle 0x00084F1A
    c.esi = R32(c.ebp + 0x10u);  // 00084E61 mov esi, [ebp+0x10]
loc_00084E64:
    c.ecx = R32(c.eax + 0x24u);  // 00084E64 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 00084E67 add ecx, edx
    c.eax = c.ecx;  // 00084E69 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00084E6B cdq
    c.edx = c.edx & 0x1Fu;  // 00084E6C and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00084E6F add eax, edx
    c.edx = R32(c.ebx);  // 00084E71 mov edx, [ebx]
    c.edx = R32(c.edx + 0x54u);  // 00084E73 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00084E76 and ecx, 0x1F
    c.ebx = 0x1u;  // 00084E79 mov ebx, 0x01
    c.ebx = c.ebx << (c.ecx & 31);  // 00084E7E shl ebx, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00084E80 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebx) != 0) {  // 00084E86 jz 0x00084EF5
        c.eax = R32(c.esp + 0x14u);  // 00084E88 mov eax, [esp+0x14]
        c.ebx = R32(c.eax);  // 00084E8C mov ebx, [eax]
        c.ecx = R32(c.ebp + 0xCu);  // 00084E8E mov ecx, [ebp+0x0C]
        c.edx = R32(c.ecx);  // 00084E91 mov edx, [ecx]
        c.eax = R32(c.esi);  // 00084E93 mov eax, [esi]
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00084E95 mov cl, byte ptr [eax]
        Push(c, 0x0u);  // 00084E97 push 0x00
        c.eax = c.eax + 1u;  // 00084E99 inc eax
        Push(c, c.eax);  // 00084E9A push eax
        W32(c.esi, c.eax);  // 00084E9B mov [esi], eax
        LoadSS(c, 0, R32(c.ebx));  // 00084E9D movss xmm0, dword ptr [ebx]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 00084EA1 mulss xmm0, [edi]
        Push(c, c.ecx);  // 00084EA5 push ecx
        W32(c.esp + 0x28u, c.edx);  // 00084EA6 mov [esp+0x28], edx
        c.edx = R32(c.ebp + 0x14u);  // 00084EAA mov edx, [ebp+0x14]
        W8(c.esp + 0x1Fu, uint8_t((c.ecx & 0xFF)));  // 00084EAD mov byte ptr [esp+0x1F], cl
        W32(c.esp, c.xmm[0].u[0]);  // 00084EB1 movss [esp], xmm0
        Push(c, c.edx);  // 00084EB6 push edx
        c.ecx = c.esp + 0x30u;  // 00084EB7 lea ecx, [esp+0x30]
        CallAt(c, 0x000843C0, 0x00084EC0);  // 00084EBB call 0x000843C0
        LoadSS(c, 0, R32(c.ebx));  // 00084EC0 movss xmm0, dword ptr [ebx]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 00084EC4 mulss xmm0, [edi]
        c.eax = R32(c.ebp + 0x14u);  // 00084EC8 mov eax, [ebp+0x14]
        c.edx = R32(c.esp + 0x1Cu);  // 00084ECB mov edx, [esp+0x1C]
        Push(c, c.ecx);  // 00084ECF push ecx
        c.ecx = R32(c.ebp + 0x18u);  // 00084ED0 mov ecx, [ebp+0x18]
        W32(c.esp, c.xmm[0].u[0]);  // 00084ED3 movss [esp], xmm0
        Push(c, c.eax);  // 00084ED8 push eax
        Push(c, c.ecx);  // 00084ED9 push ecx
        Push(c, c.edx);  // 00084EDA push edx
        c.ecx = c.esp + 0x30u;  // 00084EDB lea ecx, [esp+0x30]
        CallAt(c, 0x00084970, 0x00084EE4);  // 00084EDF call 0x00084970
        c.eax = uint32_t(R8(c.esp + 0x13u));  // 00084EE4 movzx eax, byte ptr [esp+0x13]
        c.edx = R32(c.esi);  // 00084EE9 mov edx, [esi]
        c.edx = c.edx + c.eax;  // 00084EEB add edx, eax
        c.eax = R32(c.ebp + 0xCu);  // 00084EED mov eax, [ebp+0x0C]
        W32(c.esi, c.edx);  // 00084EF0 mov [esi], edx
        W32(c.eax, R32(c.eax) + 0x10u);  // 00084EF2 add dword ptr [eax], 0x10
    }
    c.eax = R32(c.esp + 0x14u);  // 00084EF5 mov eax, [esp+0x14]
    c.ecx = R32(c.eax);  // 00084EF9 mov ecx, [eax]
    c.ebx = R32(c.ebp + 0x8u);  // 00084EFB mov ebx, [ebp+0x08]
    c.edx = R32(c.esp + 0x18u);  // 00084EFE mov edx, [esp+0x18]
    c.ecx = c.ecx + 0x4u;  // 00084F02 add ecx, 0x04
    W32(c.eax, c.ecx);  // 00084F05 mov [eax], ecx
    c.eax = R32(c.ebx + 0x4u);  // 00084F07 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00084F0A mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 00084F0D inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x18u, c.edx);  // 00084F10 mov [esp+0x18], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_00084E64;  // 00084F14 jl 0x00084E64
loc_00084F1A:
    c.edi = Pop(c);  // 00084F1A pop edi
    c.esi = Pop(c);  // 00084F1B pop esi
    c.ebx = Pop(c);  // 00084F1C pop ebx
    c.esp = c.ebp;  // 00084F1D mov esp, ebp
    c.ebp = Pop(c);  // 00084F1F pop ebp
    return Ret(c, 0x14);  // 00084F20 ret 0x14
}

// NAL_EntropyPosOri_DecodeChannelBlock (00085480)
// NAL_EntropyPosOri_DecodeChannelBlock (cdecl: out, &stream, frames, stride, -, &block scale, ranges, -; `esp` the
// entry esp): the position (out + 0x10/0x14/0x18) from three length-prefixed streams, each read by an entropy
// reader in the game's frame (16 aligned below the saved ebp, 0x70/0x60/0x50 down: {data, 0, 0xff, run 0}, its other
// bytes left as they are) through NAL_EntropyReader_DecodeFloats scaled by *block scale * ranges[0]; then the
// quaternion (out) from the fourth by a quaternion reader there (0x40 down: NAL_QuatReader_Init and
// NAL_QuatReader_DecodeFloatFrames, ranges[1] * *block scale). Each length kept in the frame. Returns the last length
void NAL_EntropyPosOri_DecodeChannelBlock(X86Context& c) {
    Push(c, c.ebp);  // 00085480 push ebp
    c.ebp = c.esp;  // 00085481 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00085483 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x74u;  // 00085486 sub esp, 0x74
    Push(c, c.ebx);  // 00085489 push ebx
    c.ebx = R32(c.ebp + 0x20u);  // 0008548A mov ebx, [ebp+0x20]
    Push(c, c.esi);  // 0008548D push esi
    c.esi = R32(c.ebp + 0xCu);  // 0008548E mov esi, [ebp+0x0C]
    c.eax = R32(c.esi);  // 00085491 mov eax, [esi]
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00085493 mov cl, byte ptr [eax]
    Push(c, c.edi);  // 00085495 push edi
    c.edi = R32(c.ebp + 0x1Cu);  // 00085496 mov edi, [ebp+0x1C]
    c.edx = c.eax;  // 00085499 mov edx, eax
    c.edx = c.edx + 1u;  // 0008549B inc edx
    W32(c.esi, c.edx);  // 0008549C mov [esi], edx
    LoadSS(c, 0, R32(c.edi));  // 0008549E movss xmm0, dword ptr [edi]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebx));  // 000854A2 mulss xmm0, [ebx]
    Push(c, c.ecx);  // 000854A6 push ecx
    c.eax = c.edx;  // 000854A7 mov eax, edx
    c.edx = R32(c.ebp + 0x10u);  // 000854A9 mov edx, [ebp+0x10]
    W8(c.esp + 0x13u, uint8_t((c.ecx & 0xFF)));  // 000854AC mov byte ptr [esp+0x13], cl
    c.ecx = R32(c.ebp + 0x8u);  // 000854B0 mov ecx, [ebp+0x08]
    W32(c.esp, c.xmm[0].u[0]);  // 000854B3 movss [esp], xmm0
    W32(c.esp + 0x14u, c.eax);  // 000854B8 mov [esp+0x14], eax
    c.eax = R32(c.ebp + 0x14u);  // 000854BC mov eax, [ebp+0x14]
    Push(c, c.edx);  // 000854BF push edx
    c.ecx = c.ecx + 0x10u;  // 000854C0 add ecx, 0x10
    Push(c, c.eax);  // 000854C3 push eax
    Push(c, c.ecx);  // 000854C4 push ecx
    c.ecx = c.esp + 0x20u;  // 000854C5 lea ecx, [esp+0x20]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 000854C9 mov byte ptr [esp+0x24], 0x00
    W8(c.esp + 0x25u, uint8_t(0xFFu));  // 000854CE mov byte ptr [esp+0x25], 0xFF
    W16(c.esp + 0x26u, uint16_t(0x0u));  // 000854D3 mov word ptr [esp+0x26], 0x00
    CallAt(c, 0x0007CB10, 0x000854DF);  // 000854DA call 0x0007CB10
    c.edx = uint32_t(R8(c.esp + 0xFu));  // 000854DF movzx edx, byte ptr [esp+0x0F]
    c.eax = R32(c.esi);  // 000854E4 mov eax, [esi]
    c.eax = c.eax + c.edx;  // 000854E6 add eax, edx
    c.edx = R32(c.ebp + 0x14u);  // 000854E8 mov edx, [ebp+0x14]
    W32(c.esi, c.eax);  // 000854EB mov [esi], eax
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 000854ED mov al, byte ptr [eax]
    c.ecx = R32(c.esi);  // 000854EF mov ecx, [esi]
    c.ecx = c.ecx + 1u;  // 000854F1 inc ecx
    Push(c, c.ecx);  // 000854F2 push ecx
    W32(c.esi, c.ecx);  // 000854F3 mov [esi], ecx
    LoadSS(c, 0, R32(c.edi));  // 000854F5 movss xmm0, dword ptr [edi]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebx));  // 000854F9 mulss xmm0, [ebx]
    W8(c.esp + 0x13u, uint8_t((c.eax & 0xFF)));  // 000854FD mov byte ptr [esp+0x13], al
    c.eax = c.ecx;  // 00085501 mov eax, ecx
    c.ecx = R32(c.ebp + 0x10u);  // 00085503 mov ecx, [ebp+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 00085506 movss [esp], xmm0
    W32(c.esp + 0x24u, c.eax);  // 0008550B mov [esp+0x24], eax
    c.eax = R32(c.ebp + 0x8u);  // 0008550F mov eax, [ebp+0x08]
    Push(c, c.ecx);  // 00085512 push ecx
    Push(c, c.edx);  // 00085513 push edx
    c.eax = c.eax + 0x14u;  // 00085514 add eax, 0x14
    Push(c, c.eax);  // 00085517 push eax
    c.ecx = c.esp + 0x30u;  // 00085518 lea ecx, [esp+0x30]
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 0008551C mov byte ptr [esp+0x34], 0x00
    W8(c.esp + 0x35u, uint8_t(0xFFu));  // 00085521 mov byte ptr [esp+0x35], 0xFF
    W16(c.esp + 0x36u, uint16_t(0x0u));  // 00085526 mov word ptr [esp+0x36], 0x00
    CallAt(c, 0x0007CB10, 0x00085532);  // 0008552D call 0x0007CB10
    c.ecx = uint32_t(R8(c.esp + 0xFu));  // 00085532 movzx ecx, byte ptr [esp+0x0F]
    c.edx = R32(c.esi);  // 00085537 mov edx, [esi]
    c.edx = c.edx + c.ecx;  // 00085539 add edx, ecx
    W32(c.esi, c.edx);  // 0008553B mov [esi], edx
    c.eax = c.edx;  // 0008553D mov eax, edx
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 0008553F mov dl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00085541 inc eax
    Push(c, c.ecx);  // 00085542 push ecx
    c.ecx = R32(c.ebp + 0x14u);  // 00085543 mov ecx, [ebp+0x14]
    W32(c.esi, c.eax);  // 00085546 mov [esi], eax
    LoadSS(c, 0, R32(c.edi));  // 00085548 movss xmm0, dword ptr [edi]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebx));  // 0008554C mulss xmm0, [ebx]
    W32(c.esp + 0x34u, c.eax);  // 00085550 mov [esp+0x34], eax
    c.eax = R32(c.ebp + 0x10u);  // 00085554 mov eax, [ebp+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 00085557 movss [esp], xmm0
    W8(c.esp + 0x13u, uint8_t((c.edx & 0xFF)));  // 0008555C mov byte ptr [esp+0x13], dl
    c.edx = R32(c.ebp + 0x8u);  // 00085560 mov edx, [ebp+0x08]
    Push(c, c.eax);  // 00085563 push eax
    Push(c, c.ecx);  // 00085564 push ecx
    c.edx = c.edx + 0x18u;  // 00085565 add edx, 0x18
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 00085568 mov byte ptr [esp+0x40], 0x00
    W8(c.esp + 0x41u, uint8_t(0xFFu));  // 0008556D mov byte ptr [esp+0x41], 0xFF
    W16(c.esp + 0x42u, uint16_t(0x0u));  // 00085572 mov word ptr [esp+0x42], 0x00
    Push(c, c.edx);  // 00085579 push edx
    c.ecx = c.esp + 0x40u;  // 0008557A lea ecx, [esp+0x40]
    CallAt(c, 0x0007CB10, 0x00085583);  // 0008557E call 0x0007CB10
    c.eax = uint32_t(R8(c.esp + 0xFu));  // 00085583 movzx eax, byte ptr [esp+0x0F]
    c.ecx = R32(c.esi);  // 00085588 mov ecx, [esi]
    c.ecx = c.ecx + c.eax;  // 0008558A add ecx, eax
    W32(c.esi, c.ecx);  // 0008558C mov [esi], ecx
    c.eax = c.ecx;  // 0008558E mov eax, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00085590 mov cl, byte ptr [eax]
    c.edx = c.eax;  // 00085592 mov edx, eax
    c.edx = c.edx + 1u;  // 00085594 inc edx
    Push(c, 0x0u);  // 00085595 push 0x00
    c.eax = c.edx;  // 00085597 mov eax, edx
    W32(c.esi, c.edx);  // 00085599 mov [esi], edx
    LoadSS(c, 0, R32(c.ebx + 0x4u));  // 0008559B movss xmm0, dword ptr [ebx+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 000855A0 mulss xmm0, [edi]
    c.edx = R32(c.ebp + 0x10u);  // 000855A4 mov edx, [ebp+0x10]
    Push(c, c.eax);  // 000855A7 push eax
    Push(c, c.ecx);  // 000855A8 push ecx
    W8(c.esp + 0x1Bu, uint8_t((c.ecx & 0xFF)));  // 000855A9 mov byte ptr [esp+0x1B], cl
    W32(c.esp, c.xmm[0].u[0]);  // 000855AD movss [esp], xmm0
    Push(c, c.edx);  // 000855B2 push edx
    c.ecx = c.esp + 0x50u;  // 000855B3 lea ecx, [esp+0x50]
    CallAt(c, 0x000843C0, 0x000855BC);  // 000855B7 call 0x000843C0
    LoadSS(c, 0, R32(c.ebx + 0x4u));  // 000855BC movss xmm0, dword ptr [ebx+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 000855C1 mulss xmm0, [edi]
    c.eax = R32(c.ebp + 0x10u);  // 000855C5 mov eax, [ebp+0x10]
    c.edx = R32(c.ebp + 0x8u);  // 000855C8 mov edx, [ebp+0x08]
    Push(c, c.ecx);  // 000855CB push ecx
    c.ecx = R32(c.ebp + 0x14u);  // 000855CC mov ecx, [ebp+0x14]
    W32(c.esp, c.xmm[0].u[0]);  // 000855CF movss [esp], xmm0
    Push(c, c.eax);  // 000855D4 push eax
    Push(c, c.ecx);  // 000855D5 push ecx
    Push(c, c.edx);  // 000855D6 push edx
    c.ecx = c.esp + 0x50u;  // 000855D7 lea ecx, [esp+0x50]
    CallAt(c, 0x00084970, 0x000855E0);  // 000855DB call 0x00084970
    c.eax = uint32_t(R8(c.esp + 0xFu));  // 000855E0 movzx eax, byte ptr [esp+0x0F]
    c.ecx = R32(c.esi);  // 000855E5 mov ecx, [esi]
    c.ecx = c.ecx + c.eax;  // 000855E7 add ecx, eax
    c.edi = Pop(c);  // 000855E9 pop edi
    W32(c.esi, c.ecx);  // 000855EA mov [esi], ecx
    c.esi = Pop(c);  // 000855EC pop esi
    c.ebx = Pop(c);  // 000855ED pop ebx
    c.esp = c.ebp;  // 000855EE mov esp, ebp
    c.ebp = Pop(c);  // 000855F0 pop ebp
    return Ret(c);  // 000855F1 ret
}

// NAL_Entropy_DecodeBlock (00085930)
// the entropy DecodeBlock slots: the data cursor aligned to `align` (1: not at all), the static streams aligned (B
// + 4; stream A's old cursor kept, then B aligned to `b_align`); per active channel the class's DecodeChannelBlock
// (data cursor, stream, frames, stride, A's old cursor, B's aligned start, A, B), the data cursor on by `data_step`
// and B by `b_step`; stream A `a_step` per
// channel. The channel index at `counter`. The group
void NAL_Entropy_DecodeBlock(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00085930 sub esp, 0x08
    c.eax = R32(c.esp + 0x10u);  // 00085933 mov eax, [esp+0x10]
    c.ecx = R32(c.eax);  // 00085937 mov ecx, [eax]
    Push(c, c.ebx);  // 00085939 push ebx
    c.ecx = c.ecx + 0xFu;  // 0008593A add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 0008593D and ecx, 0xFFFFFFF0
    Push(c, c.ebp);  // 00085940 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 00085941 mov ebp, [esp+0x14]
    c.ebx = R32(c.ebp + 0x8u);  // 00085945 mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 00085948 push esi
    c.esi = R32(c.ebp + 0xCu);  // 00085949 mov esi, [ebp+0x0C]
    W32(c.eax, c.ecx);  // 0008594C mov [eax], ecx
    Push(c, c.edi);  // 0008594E push edi
    c.edi = R32(c.esi);  // 0008594F mov edi, [esi]
    c.edi = c.edi + 0x3u;  // 00085951 add edi, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 00085954 and edi, 0xFFFFFFFC
    W32(c.esi, c.edi);  // 00085957 mov [esi], edi
    c.edx = R32(c.ebx);  // 00085959 mov edx, [ebx]
    c.eax = c.edi + 0x4u;  // 0008595B lea eax, [edi+0x04]
    W32(c.esi, c.eax);  // 0008595E mov [esi], eax
    c.ecx = R32(c.ebx);  // 00085960 mov ecx, [ebx]
    c.ecx = c.ecx + 0x3u;  // 00085962 add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 00085965 and ecx, 0xFFFFFFFC
    W32(c.esp + 0x14u, c.edx);  // 00085968 mov [esp+0x14], edx
    W32(c.ebx, c.ecx);  // 0008596C mov [ebx], ecx
    c.edx = R32(c.esi);  // 0008596E mov edx, [esi]
    c.edx = c.edx + 0xFu;  // 00085970 add edx, 0x0F
    c.edx = c.edx & 0xFFFFFFF0u;  // 00085973 and edx, 0xFFFFFFF0
    W32(c.esi, c.edx);  // 00085976 mov [esi], edx
    c.eax = R32(c.ebp + 0x4u);  // 00085978 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0008597B mov ecx, [eax+0x28]
    c.edx = 0u;  // 0008597E xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 00085982 mov [esp+0x10], edx
    if (int32_t(ua) <= 0) goto loc_00085A01;  // 00085986 jle 0x00085A01
loc_00085988:
    c.ecx = R32(c.eax + 0x24u);  // 00085988 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 0008598B add ecx, edx
    c.eax = c.ecx;  // 0008598D mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0008598F cdq
    c.edx = c.edx & 0x1Fu;  // 00085990 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00085993 add eax, edx
    c.edx = R32(c.ebp);  // 00085995 mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 00085998 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0008599B and ecx, 0x1F
    c.ebp = 0x1u;  // 0008599E mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 000859A3 shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 000859A5 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 000859AB jz 0x000859E3
        c.eax = R32(c.esi);  // 000859AD mov eax, [esi]
        c.ecx = R32(c.ebx);  // 000859AF mov ecx, [ebx]
        c.edx = R32(c.esp + 0x14u);  // 000859B1 mov edx, [esp+0x14]
        c.ebp = R32(c.esp + 0x20u);  // 000859B5 mov ebp, [esp+0x20]
        Push(c, c.eax);  // 000859B9 push eax
        c.eax = R32(c.esp + 0x30u);  // 000859BA mov eax, [esp+0x30]
        Push(c, c.ecx);  // 000859BE push ecx
        c.ecx = R32(c.esp + 0x30u);  // 000859BF mov ecx, [esp+0x30]
        Push(c, c.edi);  // 000859C3 push edi
        Push(c, c.edx);  // 000859C4 push edx
        c.edx = R32(c.esp + 0x34u);  // 000859C5 mov edx, [esp+0x34]
        Push(c, c.eax);  // 000859C9 push eax
        c.eax = R32(c.ebp);  // 000859CA mov eax, [ebp]
        Push(c, c.ecx);  // 000859CD push ecx
        Push(c, c.edx);  // 000859CE push edx
        Push(c, c.eax);  // 000859CF push eax
        CallAt(c, 0x00085480, 0x000859D5);  // 000859D0 call 0x00085480
        W32(c.ebp, R32(c.ebp) + 0x20u);  // 000859D5 add dword ptr [ebp], 0x20
        c.eax = R32(c.esi);  // 000859D9 mov eax, [esi]
        c.esp = c.esp + 0x20u;  // 000859DB add esp, 0x20
        c.eax = c.eax + 0x20u;  // 000859DE add eax, 0x20
        W32(c.esi, c.eax);  // 000859E1 mov [esi], eax
    }
    c.eax = R32(c.ebx);  // 000859E3 mov eax, [ebx]
    c.ebp = R32(c.esp + 0x1Cu);  // 000859E5 mov ebp, [esp+0x1C]
    c.edx = R32(c.esp + 0x10u);  // 000859E9 mov edx, [esp+0x10]
    c.eax = c.eax + 0x8u;  // 000859ED add eax, 0x08
    W32(c.ebx, c.eax);  // 000859F0 mov [ebx], eax
    c.eax = R32(c.ebp + 0x4u);  // 000859F2 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 000859F5 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 000859F8 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 000859FB mov [esp+0x10], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_00085988;  // 000859FF jl 0x00085988
loc_00085A01:
    c.edi = Pop(c);  // 00085A01 pop edi
    c.esi = Pop(c);  // 00085A02 pop esi
    c.ebp = Pop(c);  // 00085A03 pop ebp
    c.ebx = Pop(c);  // 00085A04 pop ebx
    c.esp = c.esp + 0x8u;  // 00085A05 add esp, 0x08
    return Ret(c, 0x14);  // 00085A08 ret 0x14
}

// NAL_QuatReader_DecodeFixedFrames (00086280)
// NAL_QuatReader_DecodeFrames / DecodeByteFrames (reader in ecx; stdcall: dst, stride, count, scale, buffer; `esp` the
// entry esp): count quaternions converted (Quat_ToShort4: 8 bytes, Quat_ToByte3: 3) to dst, stride apart (dst kept
// in its argument slot). The reader's pending frames first (as NAL_QuatReader_DecodeFloatFrames, its quaternion
// rotated in place); then its three entropy readers decode the frames' int deltas into the buffer (12 bytes a frame),
// each summed into +0x28..+0x30, made a unit quaternion (scaled by |scale|) and multiplied with the running one (not
// renormalized), which is converted. The game's locals and xmm0..xmm7 as it leaves them; eax as the game leaves it
void NAL_QuatReader_DecodeFixedFrames(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 00086280 push ebp
    c.ebp = c.esp;  // 00086281 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00086283 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x84u;  // 00086286 sub esp, 0x84
    Push(c, c.ebx);  // 0008628C push ebx
    c.ebx = R32(c.ebp + 0x10u);  // 0008628D mov ebx, [ebp+0x10]
    ua = c.ebx;
    Push(c, c.esi);  // 00086292 push esi
    Push(c, c.edi);  // 00086293 push edi
    c.esi = c.ecx;  // 00086294 mov esi, ecx
    if (ua == 0) goto loc_000866D2;  // 00086296 jz 0x000866D2
    c.xmm[0] = X86Xmm{};  // 0008629C xorps xmm0, xmm0
    LoadSS(c, 1, R32(c.ebp + 0x14u));  // 0008629F movss xmm1, dword ptr [ebp+0x14]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 000862A7 jbe 0x000862B0
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000862A9 subss xmm0, xmm1
        c.xmm[1] = c.xmm[0];  // 000862AD movaps xmm1, xmm0
    }
    ua = uint32_t(R8(c.esi + 0x15u)); ub = 0xC0u;
    c.xmm[1].u[0] = c.xmm[1].u[0];  // 000862B4 movss xmm1, xmm1
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000862B8 shufps xmm1, xmm1, 0x00
    M128(c.esp + 0x70u) = c.xmm[1];  // 000862BC movaps [esp+0x70], xmm1
    if ((ua & ub) == 0) goto loc_00086478;  // 000862C1 jz 0x00086478
    goto loc_000862D0;  // 000862C7 jmp 0x000862D0
loc_000862C9:
    c.xmm[1] = M128(c.esp + 0x70u);  // 000862C9 movaps xmm1, [esp+0x70]
    // 000862CE mov edi, edi (filler)
loc_000862D0:
    if ((uint32_t(R8(c.esi + 0x15u)) & 0x40u) == 0) goto loc_0008643D;  // 000862D4 jz 0x0008643D
    c.xmm[0].f[0] = float(int32_t(R32(c.esi + 0x28u)));  // 000862DA cvtsi2ss xmm0, [esi+0x28]
    c.xmm[2] = c.xmm[1];  // 000862DF movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0x00u);  // 000862E2 shufps xmm2, xmm1, 0x00
    c.xmm[1].f[0] = float(int32_t(R32(c.esi + 0x30u)));  // 000862E6 cvtsi2ss xmm1, [esi+0x30]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 000862EB movss [esp+0x4C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 000862F1 movss [esp+0x40], xmm0
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 000862F7 movss [esp+0x48], xmm1
    c.xmm[1].f[0] = float(int32_t(R32(c.esi + 0x2Cu)));  // 000862FD cvtsi2ss xmm1, [esi+0x2C]
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 00086302 movss [esp+0x44], xmm1
    c.xmm[1] = M128(c.esp + 0x40u);  // 00086308 movaps xmm1, [esp+0x40]
    MulPs(c.xmm[1], c.xmm[2]);  // 0008630D mulps xmm1, xmm2
    c.xmm[0] = c.xmm[1];  // 00086310 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 00086313 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 00086316 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 00086319 shufps xmm2, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 0008631D movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 00086320 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00086324 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00086328 addss xmm0, xmm2
    c.xmm[2] = M128(0x7C2190u);  // 0008632C movaps xmm2, [0x007C2190]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00086333 subss xmm2, xmm0
    c.xmm[0] = M128(0x7C2100u);  // 00086337 movaps xmm0, [0x007C2100]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = ~a & b; } }  // 0008633E andnps xmm0, xmm2
    c.xmm[2] = M128(0x7C2160u);  // 00086341 movaps xmm2, [0x007C2160]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    M128(c.esp + 0x50u) = c.xmm[0];  // 0008634B movaps [esp+0x50], xmm0
    if (!((fa < fb || fa > fb))) {  // 00086350 jnz 0x00086379
        c.eax = R32(c.esp + 0x50u);  // 00086352 mov eax, [esp+0x50]
        c.ecx = R32(c.esp + 0x54u);  // 00086356 mov ecx, [esp+0x54]
        c.edx = R32(c.esp + 0x58u);  // 0008635A mov edx, [esp+0x58]
        W32(c.esp + 0x20u, c.eax);  // 0008635E mov [esp+0x20], eax
        c.eax = R32(c.esp + 0x5Cu);  // 00086362 mov eax, [esp+0x5C]
        W32(c.esp + 0x24u, c.ecx);  // 00086366 mov [esp+0x24], ecx
        W32(c.esp + 0x28u, c.edx);  // 0008636A mov [esp+0x28], edx
        W32(c.esp + 0x2Cu, c.eax);  // 0008636E mov [esp+0x2C], eax
        c.xmm[0] = M128(c.esp + 0x20u);  // 00086372 movaps xmm0, [esp+0x20]
        goto loc_000863BA;  // 00086377 jmp 0x000863BA
    }
    c.xmm[3] = M128(0x7C2150u);  // 00086379 movaps xmm3, [0x007C2150]
    M128(c.esp + 0x60u) = c.xmm[0];  // 00086380 movaps [esp+0x60], xmm0
    { float a = c.xmm[2].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[2].f[0] = 1.0f / std::sqrt(b); }  // 00086385 rsqrtss xmm2, xmm0
    W32(c.esp + 0x60u, c.xmm[2].u[0]);  // 00086389 movss [esp+0x60], xmm2
    c.xmm[2] = M128(c.esp + 0x60u);  // 0008638F movaps xmm2, [esp+0x60]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00086394 mulss xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 00086398 movaps xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 0008639B mulss xmm4, xmm2
    c.xmm[2] = M128(0x7C2140u);  // 0008639F movaps xmm2, [0x007C2140]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 000863A6 subss xmm2, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 000863AA mulss xmm2, xmm0
    c.xmm[0] = c.xmm[2];  // 000863AE movaps xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000863B1 mulss xmm0, xmm3
    M128(c.esp + 0x20u) = c.xmm[0];  // 000863B5 movaps [esp+0x20], xmm0
loc_000863BA:
    c.xmm[2] = c.xmm[1];  // 000863BA movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[0], 0x02u);  // 000863BD shufps xmm2, xmm0, 0x02
    c.xmm[0] = c.xmm[1];  // 000863C1 movaps xmm0, xmm1
    ShufPs(c.xmm[0], c.xmm[1], 0x10u);  // 000863C4 shufps xmm0, xmm1, 0x10
    c.xmm[1] = M128(c.esi);  // 000863C8 movaps xmm1, [esi]
    ShufPs(c.xmm[0], c.xmm[2], 0x88u);  // 000863CB shufps xmm0, xmm2, 0x88
    c.xmm[2] = c.xmm[0];  // 000863CF movaps xmm2, xmm0
    MulPs(c.xmm[2], c.xmm[1]);  // 000863D2 mulps xmm2, xmm1
    c.xmm[3] = c.xmm[2];  // 000863D5 movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0x4Eu);  // 000863D8 shufps xmm3, xmm2, 0x4E
    AddPs(c.xmm[3], c.xmm[2]);  // 000863DC addps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 000863DF movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xC9u);  // 000863E2 shufps xmm2, xmm0, 0xC9
    MulPs(c.xmm[2], c.xmm[1]);  // 000863E6 mulps xmm2, xmm1
    c.xmm[4] = c.xmm[2];  // 000863E9 movaps xmm4, xmm2
    c.xmm[2] = c.xmm[1];  // 000863EC movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xC9u);  // 000863EF shufps xmm2, xmm1, 0xC9
    c.xmm[5] = c.xmm[0];  // 000863F3 movaps xmm5, xmm0
    MulPs(c.xmm[5], c.xmm[2]);  // 000863F6 mulps xmm5, xmm2
    c.xmm[2] = c.xmm[5];  // 000863F9 movaps xmm2, xmm5
    SubPs(c.xmm[2], c.xmm[4]);  // 000863FC subps xmm2, xmm4
    c.xmm[4] = M128(0x8375D0u);  // 000863FF movaps xmm4, [0x008375D0]
    c.xmm[5] = c.xmm[3];  // 00086406 movaps xmm5, xmm3
    ShufPs(c.xmm[5], c.xmm[3], 0x11u);  // 00086409 shufps xmm5, xmm3, 0x11
    AddPs(c.xmm[5], c.xmm[3]);  // 0008640D addps xmm5, xmm3
    c.xmm[3] = c.xmm[2];  // 00086410 movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0xC9u);  // 00086413 shufps xmm3, xmm2, 0xC9
    c.xmm[2] = c.xmm[1];  // 00086417 movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xFFu);  // 0008641A shufps xmm2, xmm1, 0xFF
    MulPs(c.xmm[5], c.xmm[4]);  // 0008641E mulps xmm5, xmm4
    c.xmm[4] = c.xmm[0];  // 00086421 movaps xmm4, xmm0
    MulPs(c.xmm[4], c.xmm[2]);  // 00086424 mulps xmm4, xmm2
    c.xmm[2] = c.xmm[0];  // 00086427 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xFFu);  // 0008642A shufps xmm2, xmm0, 0xFF
    MulPs(c.xmm[1], c.xmm[2]);  // 0008642E mulps xmm1, xmm2
    AddPs(c.xmm[1], c.xmm[4]);  // 00086431 addps xmm1, xmm4
    AddPs(c.xmm[1], c.xmm[3]);  // 00086434 addps xmm1, xmm3
    SubPs(c.xmm[1], c.xmm[5]);  // 00086437 subps xmm1, xmm5
    M128(c.esi) = c.xmm[1];  // 0008643A movups [esi], xmm1
loc_0008643D:
    Push(c, c.esi);  // 0008643D push esi
    c.ecx = c.esp + 0x1Cu;  // 0008643E lea ecx, [esp+0x1C]
    CallAt(c, 0x000866E0, 0x00086447);  // 00086442 call 0x000866E0
    c.edx = R32(c.eax);  // 00086447 mov edx, [eax]
    c.ecx = R32(c.ebp + 0x8u);  // 00086449 mov ecx, [ebp+0x08]
    c.edi = R32(c.ebp + 0xCu);  // 0008644C mov edi, [ebp+0x0C]
    W32(c.ecx, c.edx);  // 0008644F mov [ecx], edx
    c.eax = R32(c.eax + 0x4u);  // 00086451 mov eax, [eax+0x04]
    W32(c.ecx + 0x4u, c.eax);  // 00086454 mov [ecx+0x04], eax
    c.ecx = c.ecx + c.edi;  // 00086457 add ecx, edi
    W32(c.ebp + 0x8u, c.ecx);  // 00086459 mov [ebp+0x08], ecx
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x15u)));  // 0008645C mov cl, byte ptr [esi+0x15]
    c.ebx = c.ebx - 1u;  // 0008645F dec ebx
    SetLow8(c.ecx, (c.ecx & 0xFF) + 0xC0u);  // 00086460 add cl, 0xC0
    ua = c.ebx;
    W8(c.esi + 0x15u, uint8_t((c.ecx & 0xFF)));  // 00086465 mov byte ptr [esi+0x15], cl
    if (ua == 0) goto loc_000866D2;  // 00086468 jz 0x000866D2
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0008646E mov al, cl
    if (((c.eax & 0xFF) & 0xC0u) != 0) goto loc_000862C9;  // 00086472 jnz 0x000862C9
loc_00086478:
    c.edi = R32(c.ebp + 0x18u);  // 00086478 mov edi, [ebp+0x18]
    Push(c, c.ebx);  // 0008647B push ebx
    Push(c, 0xCu);  // 0008647C push 0x0C
    Push(c, c.edi);  // 0008647E push edi
    c.ecx = c.esi + 0x10u;  // 0008647F lea ecx, [esi+0x10]
    CallAt(c, 0x0007CEA0, 0x00086487);  // 00086482 call 0x0007CEA0
    Push(c, c.ebx);  // 00086487 push ebx
    c.ecx = c.edi;  // 00086488 mov ecx, edi
    c.ecx = c.ecx + 0x4u;  // 0008648A add ecx, 0x04
    Push(c, 0xCu);  // 0008648D push 0x0C
    Push(c, c.ecx);  // 0008648F push ecx
    c.ecx = c.esi + 0x18u;  // 00086490 lea ecx, [esi+0x18]
    CallAt(c, 0x0007CEA0, 0x00086498);  // 00086493 call 0x0007CEA0
    Push(c, c.ebx);  // 00086498 push ebx
    c.edx = c.edi;  // 00086499 mov edx, edi
    Push(c, 0xCu);  // 0008649B push 0x0C
    c.edx = c.edx + 0x8u;  // 0008649D add edx, 0x08
    Push(c, c.edx);  // 000864A0 push edx
    c.ecx = c.esi + 0x20u;  // 000864A1 lea ecx, [esi+0x20]
    CallAt(c, 0x0007CEA0, 0x000864A9);  // 000864A4 call 0x0007CEA0
    c.ecx = R32(c.esi + 0x2Cu);  // 000864A9 mov ecx, [esi+0x2C]
    c.edx = R32(c.esi + 0x30u);  // 000864AC mov edx, [esi+0x30]
    c.xmm[2] = M128(c.esp + 0x70u);  // 000864AF movaps xmm2, [esp+0x70]
    c.eax = R32(c.esi + 0x28u);  // 000864B4 mov eax, [esi+0x28]
    W32(c.esp + 0x10u, c.ecx);  // 000864B7 mov [esp+0x10], ecx
    W32(c.esp + 0x14u, c.edx);  // 000864BB mov [esp+0x14], edx
    c.ecx = c.esi;  // 000864BF mov ecx, esi
    c.edx = R32(c.ecx);  // 000864C1 mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 000864C3 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 000864C7 mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 000864CA mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 000864CE mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000864D1 mov ecx, [ecx+0x0C]
    ShufPs(c.xmm[2], c.xmm[2], 0x00u);  // 000864D4 shufps xmm2, xmm2, 0x00
    W32(c.esp + 0x38u, c.edx);  // 000864D8 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.ecx);  // 000864DC mov [esp+0x3C], ecx
    M128(c.esp + 0x80u) = c.xmm[2];  // 000864E0 movaps [esp+0x80], xmm2
    goto loc_000864F6;  // 000864E8 jmp 0x000864F6
loc_000864EA:
    c.xmm[2] = M128(c.esp + 0x80u);  // 000864EA movaps xmm2, [esp+0x80]
    c.eax = R32(c.esp + 0x18u);  // 000864F2 mov eax, [esp+0x18]
loc_000864F6:
    c.eax = c.eax + R32(c.edi);  // 000864F6 add eax, [edi]
    c.ecx = R32(c.esp + 0x10u);  // 000864F8 mov ecx, [esp+0x10]
    c.ecx = c.ecx + R32(c.edi + 0x4u);  // 000864FC add ecx, [edi+0x04]
    c.edx = R32(c.esp + 0x14u);  // 000864FF mov edx, [esp+0x14]
    c.edi = c.edi + 0x4u;  // 00086503 add edi, 0x04
    c.edx = c.edx + R32(c.edi + 0x4u);  // 00086506 add edx, [edi+0x04]
    c.edi = c.edi + 0x4u;  // 00086509 add edi, 0x04
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 0008650C cvtsi2ss xmm1, edx
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 00086510 movss [esp+0x58], xmm1
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00086516 cvtsi2ss xmm0, eax
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0008651A movss [esp+0x5C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00086520 movss [esp+0x50], xmm0
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 00086526 cvtsi2ss xmm1, ecx
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 0008652A movss [esp+0x54], xmm1
    c.xmm[1] = M128(c.esp + 0x50u);  // 00086530 movaps xmm1, [esp+0x50]
    MulPs(c.xmm[1], c.xmm[2]);  // 00086535 mulps xmm1, xmm2
    c.xmm[0] = c.xmm[1];  // 00086538 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 0008653B mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 0008653E movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 00086541 shufps xmm2, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 00086545 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 00086548 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0008654C addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00086550 addss xmm0, xmm2
    c.xmm[2] = M128(0x7C2190u);  // 00086554 movaps xmm2, [0x007C2190]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 0008655B subss xmm2, xmm0
    c.xmm[0] = M128(0x7C2100u);  // 0008655F movaps xmm0, [0x007C2100]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = ~a & b; } }  // 00086566 andnps xmm0, xmm2
    c.xmm[2] = M128(0x7C2160u);  // 00086569 movaps xmm2, [0x007C2160]
    c.edi = c.edi + 0x4u;  // 00086570 add edi, 0x04
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0x18u, c.eax);  // 00086576 mov [esp+0x18], eax
    W32(c.esp + 0x10u, c.ecx);  // 0008657A mov [esp+0x10], ecx
    W32(c.esp + 0x14u, c.edx);  // 0008657E mov [esp+0x14], edx
    M128(c.esp + 0x60u) = c.xmm[0];  // 00086582 movaps [esp+0x60], xmm0
    if (!((fa < fb || fa > fb))) {  // 00086587 jnz 0x000865B0
        c.edx = R32(c.esp + 0x60u);  // 00086589 mov edx, [esp+0x60]
        c.eax = R32(c.esp + 0x64u);  // 0008658D mov eax, [esp+0x64]
        c.ecx = R32(c.esp + 0x68u);  // 00086591 mov ecx, [esp+0x68]
        W32(c.esp + 0x40u, c.edx);  // 00086595 mov [esp+0x40], edx
        c.edx = R32(c.esp + 0x6Cu);  // 00086599 mov edx, [esp+0x6C]
        W32(c.esp + 0x44u, c.eax);  // 0008659D mov [esp+0x44], eax
        W32(c.esp + 0x48u, c.ecx);  // 000865A1 mov [esp+0x48], ecx
        W32(c.esp + 0x4Cu, c.edx);  // 000865A5 mov [esp+0x4C], edx
        c.xmm[0] = M128(c.esp + 0x40u);  // 000865A9 movaps xmm0, [esp+0x40]
        goto loc_000865F1;  // 000865AE jmp 0x000865F1
    }
    c.xmm[3] = M128(0x7C2150u);  // 000865B0 movaps xmm3, [0x007C2150]
    M128(c.esp + 0x70u) = c.xmm[0];  // 000865B7 movaps [esp+0x70], xmm0
    { float a = c.xmm[2].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[2].f[0] = 1.0f / std::sqrt(b); }  // 000865BC rsqrtss xmm2, xmm0
    W32(c.esp + 0x70u, c.xmm[2].u[0]);  // 000865C0 movss [esp+0x70], xmm2
    c.xmm[2] = M128(c.esp + 0x70u);  // 000865C6 movaps xmm2, [esp+0x70]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000865CB mulss xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 000865CF movaps xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 000865D2 mulss xmm4, xmm2
    c.xmm[2] = M128(0x7C2140u);  // 000865D6 movaps xmm2, [0x007C2140]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 000865DD subss xmm2, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 000865E1 mulss xmm2, xmm0
    c.xmm[0] = c.xmm[2];  // 000865E5 movaps xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000865E8 mulss xmm0, xmm3
    M128(c.esp + 0x40u) = c.xmm[0];  // 000865EC movaps [esp+0x40], xmm0
loc_000865F1:
    c.xmm[2] = c.xmm[1];  // 000865F1 movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[0], 0x02u);  // 000865F4 shufps xmm2, xmm0, 0x02
    c.xmm[0] = c.xmm[1];  // 000865F8 movaps xmm0, xmm1
    ShufPs(c.xmm[0], c.xmm[1], 0x10u);  // 000865FB shufps xmm0, xmm1, 0x10
    c.xmm[1] = M128(c.esp + 0x30u);  // 000865FF movaps xmm1, [esp+0x30]
    ShufPs(c.xmm[0], c.xmm[2], 0x88u);  // 00086604 shufps xmm0, xmm2, 0x88
    c.xmm[2] = c.xmm[0];  // 00086608 movaps xmm2, xmm0
    MulPs(c.xmm[2], c.xmm[1]);  // 0008660B mulps xmm2, xmm1
    c.xmm[3] = c.xmm[2];  // 0008660E movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0x4Eu);  // 00086611 shufps xmm3, xmm2, 0x4E
    AddPs(c.xmm[3], c.xmm[2]);  // 00086615 addps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 00086618 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xC9u);  // 0008661B shufps xmm2, xmm0, 0xC9
    MulPs(c.xmm[2], c.xmm[1]);  // 0008661F mulps xmm2, xmm1
    c.xmm[4] = c.xmm[2];  // 00086622 movaps xmm4, xmm2
    c.xmm[2] = c.xmm[1];  // 00086625 movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xC9u);  // 00086628 shufps xmm2, xmm1, 0xC9
    c.xmm[5] = c.xmm[0];  // 0008662C movaps xmm5, xmm0
    MulPs(c.xmm[5], c.xmm[2]);  // 0008662F mulps xmm5, xmm2
    c.xmm[2] = c.xmm[5];  // 00086632 movaps xmm2, xmm5
    SubPs(c.xmm[2], c.xmm[4]);  // 00086635 subps xmm2, xmm4
    c.xmm[4] = M128(0x8375D0u);  // 00086638 movaps xmm4, [0x008375D0]
    c.xmm[5] = c.xmm[3];  // 0008663F movaps xmm5, xmm3
    ShufPs(c.xmm[5], c.xmm[3], 0x11u);  // 00086642 shufps xmm5, xmm3, 0x11
    AddPs(c.xmm[5], c.xmm[3]);  // 00086646 addps xmm5, xmm3
    c.xmm[3] = c.xmm[2];  // 00086649 movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0xC9u);  // 0008664C shufps xmm3, xmm2, 0xC9
    c.xmm[2] = c.xmm[1];  // 00086650 movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xFFu);  // 00086653 shufps xmm2, xmm1, 0xFF
    MulPs(c.xmm[5], c.xmm[4]);  // 00086657 mulps xmm5, xmm4
    c.xmm[4] = c.xmm[0];  // 0008665A movaps xmm4, xmm0
    MulPs(c.xmm[4], c.xmm[2]);  // 0008665D mulps xmm4, xmm2
    c.xmm[2] = c.xmm[0];  // 00086660 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xFFu);  // 00086663 shufps xmm2, xmm0, 0xFF
    MulPs(c.xmm[1], c.xmm[2]);  // 00086667 mulps xmm1, xmm2
    AddPs(c.xmm[1], c.xmm[4]);  // 0008666A addps xmm1, xmm4
    c.eax = c.esp + 0x30u;  // 0008666D lea eax, [esp+0x30]
    AddPs(c.xmm[1], c.xmm[3]);  // 00086671 addps xmm1, xmm3
    SubPs(c.xmm[1], c.xmm[5]);  // 00086674 subps xmm1, xmm5
    Push(c, c.eax);  // 00086677 push eax
    c.ecx = c.esp + 0x24u;  // 00086678 lea ecx, [esp+0x24]
    M128(c.esp + 0x34u) = c.xmm[1];  // 0008667C movaps [esp+0x34], xmm1
    CallAt(c, 0x000866E0, 0x00086686);  // 00086681 call 0x000866E0
    c.edx = R32(c.eax);  // 00086686 mov edx, [eax]
    c.ecx = R32(c.ebp + 0x8u);  // 00086688 mov ecx, [ebp+0x08]
    W32(c.ecx, c.edx);  // 0008668B mov [ecx], edx
    c.eax = R32(c.eax + 0x4u);  // 0008668D mov eax, [eax+0x04]
    c.edx = R32(c.ebp + 0xCu);  // 00086690 mov edx, [ebp+0x0C]
    W32(c.ecx + 0x4u, c.eax);  // 00086693 mov [ecx+0x04], eax
    c.ecx = c.ecx + c.edx;  // 00086696 add ecx, edx
    c.ebx = c.ebx - 1u;  // 00086698 dec ebx
    ua = c.ebx;
    W32(c.ebp + 0x8u, c.ecx);  // 00086699 mov [ebp+0x08], ecx
    if (ua != 0) goto loc_000864EA;  // 0008669C jnz 0x000864EA
    c.ecx = R32(c.esp + 0x18u);  // 000866A2 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x10u);  // 000866A6 mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0x14u);  // 000866AA mov eax, [esp+0x14]
    W32(c.esi + 0x28u, c.ecx);  // 000866AE mov [esi+0x28], ecx
    c.ecx = R32(c.esp + 0x30u);  // 000866B1 mov ecx, [esp+0x30]
    W32(c.esi, c.ecx);  // 000866B5 mov [esi], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 000866B7 mov ecx, [esp+0x3C]
    W32(c.esi + 0x2Cu, c.edx);  // 000866BB mov [esi+0x2C], edx
    c.edx = R32(c.esp + 0x34u);  // 000866BE mov edx, [esp+0x34]
    W32(c.esi + 0x30u, c.eax);  // 000866C2 mov [esi+0x30], eax
    c.eax = R32(c.esp + 0x38u);  // 000866C5 mov eax, [esp+0x38]
    W32(c.esi + 0x4u, c.edx);  // 000866C9 mov [esi+0x04], edx
    W32(c.esi + 0x8u, c.eax);  // 000866CC mov [esi+0x08], eax
    W32(c.esi + 0xCu, c.ecx);  // 000866CF mov [esi+0x0C], ecx
loc_000866D2:
    c.edi = Pop(c);  // 000866D2 pop edi
    c.esi = Pop(c);  // 000866D3 pop esi
    c.ebx = Pop(c);  // 000866D4 pop ebx
    c.esp = c.ebp;  // 000866D5 mov esp, ebp
    c.ebp = Pop(c);  // 000866D7 pop ebp
    return Ret(c, 0x14);  // 000866D8 ret 0x14
}

// Quat_ToShort4 (000866E0)
// Quat_ToShort4: the quaternion (the argument, aligned) times [0x0083f258], truncated to four shorts at out (ecx)
void Quat_ToShort4(X86Context& c) {
    Push(c, c.ebp);  // 000866E0 push ebp
    c.ebp = c.esp;  // 000866E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000866E3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 000866E6 sub esp, 0x10
    LoadSS(c, 0, R32(0x83F258u));  // 000866E9 movss xmm0, dword ptr [0x0083F258]
    c.eax = c.ecx;  // 000866F1 mov eax, ecx
    c.ecx = R32(c.ebp + 0x8u);  // 000866F3 mov ecx, [ebp+0x08]
    c.xmm[1] = M128(c.ecx);  // 000866F6 movaps xmm1, [ecx]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000866F9 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 000866FD mulps xmm1, xmm0
    M128(c.esp) = c.xmm[1];  // 00086700 movaps [esp], xmm1
    c.edx = uint32_t(sse_cvtt(F(c.esp)));  // 00086704 cvttss2si edx, [esp]
    c.ecx = uint32_t(sse_cvtt(F(c.esp + 0x4u)));  // 00086709 cvttss2si ecx, [esp+0x04]
    W16(c.eax, uint16_t((c.edx & 0xFFFF)));  // 0008670F mov word ptr [eax], dx
    c.edx = uint32_t(sse_cvtt(F(c.esp + 0x8u)));  // 00086712 cvttss2si edx, [esp+0x08]
    W16(c.eax + 0x2u, uint16_t((c.ecx & 0xFFFF)));  // 00086718 mov word ptr [eax+0x02], cx
    c.ecx = uint32_t(sse_cvtt(F(c.esp + 0xCu)));  // 0008671C cvttss2si ecx, [esp+0x0C]
    W16(c.eax + 0x4u, uint16_t((c.edx & 0xFFFF)));  // 00086722 mov word ptr [eax+0x04], dx
    W16(c.eax + 0x6u, uint16_t((c.ecx & 0xFFFF)));  // 00086726 mov word ptr [eax+0x06], cx
    c.esp = c.ebp;  // 0008672A mov esp, ebp
    c.ebp = Pop(c);  // 0008672C pop ebp
    return Ret(c, 0x4);  // 0008672D ret 0x04
}

// NAL_PackedQuat_DecodeBlock_00086730 (00086730)
// NAL_Packed16Quat_DecodeBlock / NAL_Packed8Quat_DecodeBlock (stdcall: context, &data, &stream, frames, stride; `esp`
// the entry esp): the data cursor aligned to `dst_align` (1: not at all), the static streams aligned (B + 4, its first
// float the scale); per active channel a quaternion reader in the game's frame (16 aligned, 0x40 below the saved
// ebp) set up on the byte-length-prefixed stream (NAL_QuatReader_Init: frames, stream A's value times B's scale, the
// data, 0) and decoded to the data cursor (`decoder`: frames quaternions, stride apart, the same scale, the shared
// deltas at 0x00906820; NAL_EntropyQuat_DecodeBlock's float decoder takes none), the stream moved past it and the data cursor on by `dst_step`; stream A 4 per channel. The
// group
void NAL_PackedQuat_DecodeBlock_00086730(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00086730 push ebp
    c.ebp = c.esp;  // 00086731 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00086733 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 00086736 sub esp, 0x54
    c.edx = R32(c.ebp + 0xCu);  // 00086739 mov edx, [ebp+0x0C]
    Push(c, c.ebx);  // 0008673C push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0008673D mov ebx, [ebp+0x08]
    c.eax = R32(c.ebx + 0x8u);  // 00086740 mov eax, [ebx+0x08]
    c.ecx = R32(c.ebx + 0xCu);  // 00086743 mov ecx, [ebx+0x0C]
    Push(c, c.esi);  // 00086746 push esi
    c.esi = R32(c.edx);  // 00086747 mov esi, [edx]
    c.esi = c.esi + 1u;  // 00086749 inc esi
    c.esi = c.esi & 0xFFFFFFFEu;  // 0008674A and esi, 0xFFFFFFFE
    W32(c.edx, c.esi);  // 0008674D mov [edx], esi
    Push(c, c.edi);  // 0008674F push edi
    c.edi = R32(c.ecx);  // 00086750 mov edi, [ecx]
    c.edi = c.edi + 0x3u;  // 00086752 add edi, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 00086755 and edi, 0xFFFFFFFC
    c.edx = c.edi + 0x4u;  // 00086758 lea edx, [edi+0x04]
    W32(c.ecx, c.edx);  // 0008675B mov [ecx], edx
    c.ecx = R32(c.eax);  // 0008675D mov ecx, [eax]
    c.ecx = c.ecx + 0x3u;  // 0008675F add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 00086762 and ecx, 0xFFFFFFFC
    W32(c.eax, c.ecx);  // 00086765 mov [eax], ecx
    W32(c.esp + 0x14u, c.eax);  // 00086767 mov [esp+0x14], eax
    c.eax = R32(c.ebx + 0x4u);  // 0008676B mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0008676E mov ecx, [eax+0x28]
    c.edx = 0u;  // 00086771 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x18u, c.edx);  // 00086775 mov [esp+0x18], edx
    if (int32_t(ua) <= 0) goto loc_0008683D;  // 00086779 jle 0x0008683D
    c.esi = R32(c.ebp + 0x10u);  // 0008677F mov esi, [ebp+0x10]
loc_00086782:
    c.ecx = R32(c.eax + 0x24u);  // 00086782 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 00086785 add ecx, edx
    c.eax = c.ecx;  // 00086787 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00086789 cdq
    c.edx = c.edx & 0x1Fu;  // 0008678A and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0008678D add eax, edx
    c.edx = R32(c.ebx);  // 0008678F mov edx, [ebx]
    c.edx = R32(c.edx + 0x54u);  // 00086791 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00086794 and ecx, 0x1F
    c.ebx = 0x1u;  // 00086797 mov ebx, 0x01
    c.ebx = c.ebx << (c.ecx & 31);  // 0008679C shl ebx, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0008679E sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebx) != 0) {  // 000867A4 jz 0x00086818
        c.eax = R32(c.esp + 0x14u);  // 000867A6 mov eax, [esp+0x14]
        c.ebx = R32(c.eax);  // 000867AA mov ebx, [eax]
        c.ecx = R32(c.ebp + 0xCu);  // 000867AC mov ecx, [ebp+0x0C]
        c.edx = R32(c.ecx);  // 000867AF mov edx, [ecx]
        c.eax = R32(c.esi);  // 000867B1 mov eax, [esi]
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 000867B3 mov cl, byte ptr [eax]
        Push(c, 0x0u);  // 000867B5 push 0x00
        c.eax = c.eax + 1u;  // 000867B7 inc eax
        Push(c, c.eax);  // 000867B8 push eax
        W32(c.esi, c.eax);  // 000867B9 mov [esi], eax
        LoadSS(c, 0, R32(c.ebx));  // 000867BB movss xmm0, dword ptr [ebx]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 000867BF mulss xmm0, [edi]
        Push(c, c.ecx);  // 000867C3 push ecx
        W32(c.esp + 0x28u, c.edx);  // 000867C4 mov [esp+0x28], edx
        c.edx = R32(c.ebp + 0x14u);  // 000867C8 mov edx, [ebp+0x14]
        W8(c.esp + 0x1Fu, uint8_t((c.ecx & 0xFF)));  // 000867CB mov byte ptr [esp+0x1F], cl
        W32(c.esp, c.xmm[0].u[0]);  // 000867CF movss [esp], xmm0
        Push(c, c.edx);  // 000867D4 push edx
        c.ecx = c.esp + 0x30u;  // 000867D5 lea ecx, [esp+0x30]
        CallAt(c, 0x000843C0, 0x000867DE);  // 000867D9 call 0x000843C0
        LoadSS(c, 0, R32(c.ebx));  // 000867DE movss xmm0, dword ptr [ebx]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 000867E2 mulss xmm0, [edi]
        c.eax = R32(c.ebp + 0x14u);  // 000867E6 mov eax, [ebp+0x14]
        c.edx = R32(c.esp + 0x1Cu);  // 000867E9 mov edx, [esp+0x1C]
        Push(c, 0x906820u);  // 000867ED push 0x906820
        Push(c, c.ecx);  // 000867F2 push ecx
        c.ecx = R32(c.ebp + 0x18u);  // 000867F3 mov ecx, [ebp+0x18]
        W32(c.esp, c.xmm[0].u[0]);  // 000867F6 movss [esp], xmm0
        Push(c, c.eax);  // 000867FB push eax
        Push(c, c.ecx);  // 000867FC push ecx
        Push(c, c.edx);  // 000867FD push edx
        c.ecx = c.esp + 0x34u;  // 000867FE lea ecx, [esp+0x34]
        CallAt(c, 0x00086280, 0x00086807);  // 00086802 call 0x00086280
        c.eax = uint32_t(R8(c.esp + 0x13u));  // 00086807 movzx eax, byte ptr [esp+0x13]
        c.edx = R32(c.esi);  // 0008680C mov edx, [esi]
        c.edx = c.edx + c.eax;  // 0008680E add edx, eax
        c.eax = R32(c.ebp + 0xCu);  // 00086810 mov eax, [ebp+0x0C]
        W32(c.esi, c.edx);  // 00086813 mov [esi], edx
        W32(c.eax, R32(c.eax) + 0x8u);  // 00086815 add dword ptr [eax], 0x08
    }
    c.eax = R32(c.esp + 0x14u);  // 00086818 mov eax, [esp+0x14]
    c.ecx = R32(c.eax);  // 0008681C mov ecx, [eax]
    c.ebx = R32(c.ebp + 0x8u);  // 0008681E mov ebx, [ebp+0x08]
    c.edx = R32(c.esp + 0x18u);  // 00086821 mov edx, [esp+0x18]
    c.ecx = c.ecx + 0x4u;  // 00086825 add ecx, 0x04
    W32(c.eax, c.ecx);  // 00086828 mov [eax], ecx
    c.eax = R32(c.ebx + 0x4u);  // 0008682A mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0008682D mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 00086830 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x18u, c.edx);  // 00086833 mov [esp+0x18], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_00086782;  // 00086837 jl 0x00086782
loc_0008683D:
    c.edi = Pop(c);  // 0008683D pop edi
    c.esi = Pop(c);  // 0008683E pop esi
    c.ebx = Pop(c);  // 0008683F pop ebx
    c.esp = c.ebp;  // 00086840 mov esp, ebp
    c.ebp = Pop(c);  // 00086842 pop ebp
    return Ret(c, 0x14);  // 00086843 ret 0x14
}

// NAL_Float_Blend (0008BAB0)
// NAL_Float3_Blend / NAL_Float4_Blend (stdcall: count, dst, a, b, t; `esp` the entry esp): count vectors of n floats
// a * (1 - t) + b * t into dst. From four on the game unrolls by four and keeps its loop state in the argument slots
// (dst on by four vectors a pass, the pass count down to 0, a - b, and the vectors done). xmm0 1 - t, xmm1 t, xmm2..
// the last vector's sums, then its b * t terms; eax as the game leaves it
void NAL_Float_Blend(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 0008BAB0 sub esp, 0x0C
    c.edx = R32(c.esp + 0x14u);  // 0008BAB3 mov edx, [esp+0x14]
    c.eax = R32(c.esp + 0x10u);  // 0008BAB7 mov eax, [esp+0x10]
    LoadSS(c, 0, R32(0x83EB20u));  // 0008BABB movss xmm0, dword ptr [0x0083EB20]
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 0008BAC3 movss xmm1, dword ptr [esp+0x20]
    Push(c, c.ebx);  // 0008BAC9 push ebx
    Push(c, c.esi);  // 0008BACA push esi
    c.esi = R32(c.esp + 0x20u);  // 0008BACB mov esi, [esp+0x20]
    c.ebx = c.edx;  // 0008BACF mov ebx, edx
    c.ecx = 0u;  // 0008BAD1 xor ecx, ecx
    ua = c.eax; ub = 0x4u;
    Push(c, c.edi);  // 0008BAD6 push edi
    c.edi = R32(c.esp + 0x28u);  // 0008BAD7 mov edi, [esp+0x28]
    W32(c.esp + 0x20u, c.ebx);  // 0008BADB mov [esp+0x20], ebx
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0008BADF subss xmm0, xmm1
    if (int32_t(ua) < int32_t(ub)) goto loc_0008BCF8;  // 0008BAE3 jl 0x0008BCF8
    c.ebx = c.esi;  // 0008BAE9 mov ebx, esi
    c.ebx = c.ebx - c.edi;  // 0008BAEB sub ebx, edi
    W32(c.esp + 0x28u, c.ebx);  // 0008BAED mov [esp+0x28], ebx
    c.ebx = R32(c.esp + 0x1Cu);  // 0008BAF1 mov ebx, [esp+0x1C]
    c.ebx = c.ebx + 0xFFFFFFFCu;  // 0008BAF5 add ebx, 0xFFFFFFFC
    c.ebx = c.ebx >> 2u;  // 0008BAF8 shr ebx, 0x02
    c.edx = c.edx + 0x18u;  // 0008BAFB add edx, 0x18
    c.ebx = c.ebx + 1u;  // 0008BAFE inc ebx
    W32(c.esp + 0x24u, c.ebx);  // 0008BAFF mov [esp+0x24], ebx
    c.ebx = c.ebx << 2u;  // 0008BB03 shl ebx, 0x02
    W32(c.esp + 0x2Cu, c.ebx);  // 0008BB06 mov [esp+0x2C], ebx
    c.ebx = R32(c.esp + 0x20u);  // 0008BB0A mov ebx, [esp+0x20]
    c.ecx = c.esi + 0x1Cu;  // 0008BB0E lea ecx, [esi+0x1C]
    c.eax = c.edi + 0x14u;  // 0008BB11 lea eax, [edi+0x14]
    Push(c, c.ebp);  // 0008BB14 push ebp
    goto loc_0008BB20;  // 0008BB15 jmp 0x0008BB20
loc_0008BB20:
    LoadSS(c, 5, R32(c.edi));  // 0008BB20 movss xmm5, dword ptr [edi]
    LoadSS(c, 6, R32(c.eax - 0x10u));  // 0008BB24 movss xmm6, dword ptr [eax-0x10]
    LoadSS(c, 3, R32(c.ecx - 0x18u));  // 0008BB29 movss xmm3, dword ptr [ecx-0x18]
    LoadSS(c, 7, R32(c.eax - 0xCu));  // 0008BB2E movss xmm7, dword ptr [eax-0x0C]
    LoadSS(c, 4, R32(c.ecx - 0x14u));  // 0008BB33 movss xmm4, dword ptr [ecx-0x14]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[1].f[0]);  // 0008BB38 mulss xmm5, xmm1
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[1].f[0]);  // 0008BB3C mulss xmm6, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0008BB40 mulss xmm3, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 0008BB44 addss xmm3, xmm6
    W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 0008BB48 movss [esp+0x14], xmm3
    c.xmm[2] = c.xmm[0];  // 0008BB4E movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esi));  // 0008BB51 mulss xmm2, [esi]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 0008BB55 addss xmm2, xmm5
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0008BB59 movss [esp+0x10], xmm2
    c.ebp = R32(c.esp + 0x10u);  // 0008BB5F mov ebp, [esp+0x10]
    W32(c.ebx, c.ebp);  // 0008BB63 mov [ebx], ebp
    c.ebp = R32(c.esp + 0x14u);  // 0008BB65 mov ebp, [esp+0x14]
    W32(c.ebx + 0x4u, c.ebp);  // 0008BB69 mov [ebx+0x04], ebp
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[1].f[0]);  // 0008BB6C mulss xmm7, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0008BB70 mulss xmm4, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[7].f[0]);  // 0008BB74 addss xmm4, xmm7
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 0008BB78 movss [esp+0x18], xmm4
    c.ebp = R32(c.esp + 0x18u);  // 0008BB7E mov ebp, [esp+0x18]
    W32(c.ebx + 0x8u, c.ebp);  // 0008BB82 mov [ebx+0x08], ebp
    LoadSS(c, 5, R32(c.eax - 0x8u));  // 0008BB85 movss xmm5, dword ptr [eax-0x08]
    LoadSS(c, 2, R32(c.ecx - 0x10u));  // 0008BB8A movss xmm2, dword ptr [ecx-0x10]
    LoadSS(c, 6, R32(c.eax - 0x4u));  // 0008BB8F movss xmm6, dword ptr [eax-0x04]
    LoadSS(c, 3, R32(c.ecx - 0xCu));  // 0008BB94 movss xmm3, dword ptr [ecx-0x0C]
    LoadSS(c, 7, R32(c.eax));  // 0008BB99 movss xmm7, dword ptr [eax]
    c.ebx = R32(c.esp + 0x2Cu);  // 0008BB9D mov ebx, [esp+0x2C]
    LoadSS(c, 4, R32(c.ebx + c.eax * 1));  // 0008BBA1 movss xmm4, dword ptr [ebx+eax*1]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[1].f[0]);  // 0008BBA6 mulss xmm5, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0008BBAA mulss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 0008BBAE addss xmm2, xmm5
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0008BBB2 movss [esp+0x10], xmm2
    c.ebp = R32(c.esp + 0x10u);  // 0008BBB8 mov ebp, [esp+0x10]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[1].f[0]);  // 0008BBBC mulss xmm6, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0008BBC0 mulss xmm3, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 0008BBC4 addss xmm3, xmm6
    W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 0008BBC8 movss [esp+0x14], xmm3
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[1].f[0]);  // 0008BBCE mulss xmm7, xmm1
    c.ebx = c.edx - 0xCu;  // 0008BBD2 lea ebx, [edx-0x0C]
    W32(c.ebx, c.ebp);  // 0008BBD5 mov [ebx], ebp
    c.ebp = R32(c.esp + 0x14u);  // 0008BBD7 mov ebp, [esp+0x14]
    W32(c.ebx + 0x4u, c.ebp);  // 0008BBDB mov [ebx+0x04], ebp
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0008BBDE mulss xmm4, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[7].f[0]);  // 0008BBE2 addss xmm4, xmm7
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 0008BBE6 movss [esp+0x18], xmm4
    c.ebp = R32(c.esp + 0x18u);  // 0008BBEC mov ebp, [esp+0x18]
    W32(c.ebx + 0x8u, c.ebp);  // 0008BBF0 mov [ebx+0x08], ebp
    LoadSS(c, 5, R32(c.eax + 0x4u));  // 0008BBF3 movss xmm5, dword ptr [eax+0x04]
    LoadSS(c, 2, R32(c.ecx - 0x4u));  // 0008BBF8 movss xmm2, dword ptr [ecx-0x04]
    LoadSS(c, 6, R32(c.eax + 0x8u));  // 0008BBFD movss xmm6, dword ptr [eax+0x08]
    LoadSS(c, 7, R32(c.eax + 0xCu));  // 0008BC02 movss xmm7, dword ptr [eax+0x0C]
    LoadSS(c, 4, R32(c.ecx + 0x4u));  // 0008BC07 movss xmm4, dword ptr [ecx+0x04]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[1].f[0]);  // 0008BC0C mulss xmm5, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0008BC10 mulss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 0008BC14 addss xmm2, xmm5
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[1].f[0]);  // 0008BC18 mulss xmm6, xmm1
    c.xmm[3] = c.xmm[0];  // 0008BC1C movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.ecx));  // 0008BC1F mulss xmm3, [ecx]
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0008BC23 movss [esp+0x10], xmm2
    c.ebp = R32(c.esp + 0x10u);  // 0008BC29 mov ebp, [esp+0x10]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 0008BC2D addss xmm3, xmm6
    c.ebx = c.edx;  // 0008BC31 mov ebx, edx
    W32(c.ebx, c.ebp);  // 0008BC33 mov [ebx], ebp
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[1].f[0]);  // 0008BC35 mulss xmm7, xmm1
    W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 0008BC39 movss [esp+0x14], xmm3
    c.ebp = R32(c.esp + 0x14u);  // 0008BC3F mov ebp, [esp+0x14]
    W32(c.ebx + 0x4u, c.ebp);  // 0008BC43 mov [ebx+0x04], ebp
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0008BC46 mulss xmm4, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[7].f[0]);  // 0008BC4A addss xmm4, xmm7
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 0008BC4E movss [esp+0x18], xmm4
    c.ebp = R32(c.esp + 0x18u);  // 0008BC54 mov ebp, [esp+0x18]
    W32(c.ebx + 0x8u, c.ebp);  // 0008BC58 mov [ebx+0x08], ebp
    LoadSS(c, 5, R32(c.eax + 0x10u));  // 0008BC5B movss xmm5, dword ptr [eax+0x10]
    LoadSS(c, 6, R32(c.eax + 0x14u));  // 0008BC60 movss xmm6, dword ptr [eax+0x14]
    LoadSS(c, 7, R32(c.eax + 0x18u));  // 0008BC65 movss xmm7, dword ptr [eax+0x18]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[1].f[0]);  // 0008BC6A mulss xmm5, xmm1
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[1].f[0]);  // 0008BC6E mulss xmm6, xmm1
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[1].f[0]);  // 0008BC72 mulss xmm7, xmm1
    LoadSS(c, 2, R32(c.ecx + 0x8u));  // 0008BC76 movss xmm2, dword ptr [ecx+0x08]
    LoadSS(c, 3, R32(c.ecx + 0xCu));  // 0008BC7B movss xmm3, dword ptr [ecx+0x0C]
    LoadSS(c, 4, R32(c.ecx + 0x10u));  // 0008BC80 movss xmm4, dword ptr [ecx+0x10]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0008BC85 mulss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 0008BC89 addss xmm2, xmm5
    c.ebx = c.edx + 0xCu;  // 0008BC8D lea ebx, [edx+0x0C]
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0008BC90 movss [esp+0x10], xmm2
    c.ebp = R32(c.esp + 0x10u);  // 0008BC96 mov ebp, [esp+0x10]
    W32(c.ebx, c.ebp);  // 0008BC9A mov [ebx], ebp
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0008BC9C mulss xmm3, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 0008BCA0 addss xmm3, xmm6
    W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 0008BCA4 movss [esp+0x14], xmm3
    c.ebp = R32(c.esp + 0x14u);  // 0008BCAA mov ebp, [esp+0x14]
    W32(c.ebx + 0x4u, c.ebp);  // 0008BCAE mov [ebx+0x04], ebp
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0008BCB1 mulss xmm4, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[7].f[0]);  // 0008BCB5 addss xmm4, xmm7
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 0008BCB9 movss [esp+0x18], xmm4
    c.ebp = R32(c.esp + 0x18u);  // 0008BCBF mov ebp, [esp+0x18]
    W32(c.ebx + 0x8u, c.ebp);  // 0008BCC3 mov [ebx+0x08], ebp
    c.ebx = R32(c.esp + 0x24u);  // 0008BCC6 mov ebx, [esp+0x24]
    c.ebp = R32(c.esp + 0x28u);  // 0008BCCA mov ebp, [esp+0x28]
    c.ebx = c.ebx + 0x30u;  // 0008BCCE add ebx, 0x30
    c.edx = c.edx + 0x30u;  // 0008BCD1 add edx, 0x30
    c.esi = c.esi + 0x30u;  // 0008BCD4 add esi, 0x30
    c.ecx = c.ecx + 0x30u;  // 0008BCD7 add ecx, 0x30
    c.edi = c.edi + 0x30u;  // 0008BCDA add edi, 0x30
    c.eax = c.eax + 0x30u;  // 0008BCDD add eax, 0x30
    c.ebp = c.ebp - 1u;  // 0008BCE0 dec ebp
    ua = c.ebp;
    W32(c.esp + 0x24u, c.ebx);  // 0008BCE1 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebp);  // 0008BCE5 mov [esp+0x28], ebp
    if (ua != 0) goto loc_0008BB20;  // 0008BCE9 jnz 0x0008BB20
    c.eax = R32(c.esp + 0x20u);  // 0008BCEF mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x30u);  // 0008BCF3 mov ecx, [esp+0x30]
    c.ebp = Pop(c);  // 0008BCF7 pop ebp
loc_0008BCF8:
    if (int32_t(c.ecx) >= int32_t(c.eax)) goto loc_0008BD73;  // 0008BCFA jnl 0x0008BD73
    c.eax = c.eax - c.ecx;  // 0008BCFC sub eax, ecx
    // 0008BCFE mov edi, edi (filler)
loc_0008BD00:
    LoadSS(c, 5, R32(c.edi));  // 0008BD00 movss xmm5, dword ptr [edi]
    LoadSS(c, 6, R32(c.edi + 0x4u));  // 0008BD04 movss xmm6, dword ptr [edi+0x04]
    LoadSS(c, 3, R32(c.esi + 0x4u));  // 0008BD09 movss xmm3, dword ptr [esi+0x04]
    LoadSS(c, 7, R32(c.edi + 0x8u));  // 0008BD0E movss xmm7, dword ptr [edi+0x08]
    LoadSS(c, 4, R32(c.esi + 0x8u));  // 0008BD13 movss xmm4, dword ptr [esi+0x08]
    c.xmm[2] = c.xmm[0];  // 0008BD18 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esi));  // 0008BD1B mulss xmm2, [esi]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[1].f[0]);  // 0008BD1F mulss xmm5, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 0008BD23 addss xmm2, xmm5
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 0008BD27 movss [esp+0x0C], xmm2
    c.edx = R32(c.esp + 0xCu);  // 0008BD2D mov edx, [esp+0x0C]
    c.ecx = c.ebx;  // 0008BD31 mov ecx, ebx
    W32(c.ecx, c.edx);  // 0008BD33 mov [ecx], edx
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[1].f[0]);  // 0008BD35 mulss xmm6, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0008BD39 mulss xmm3, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 0008BD3D addss xmm3, xmm6
    W32(c.esp + 0x10u, c.xmm[3].u[0]);  // 0008BD41 movss [esp+0x10], xmm3
    c.edx = R32(c.esp + 0x10u);  // 0008BD47 mov edx, [esp+0x10]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[1].f[0]);  // 0008BD4B mulss xmm7, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0008BD4F mulss xmm4, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[7].f[0]);  // 0008BD53 addss xmm4, xmm7
    W32(c.ecx + 0x4u, c.edx);  // 0008BD57 mov [ecx+0x04], edx
    W32(c.esp + 0x14u, c.xmm[4].u[0]);  // 0008BD5A movss [esp+0x14], xmm4
    c.edx = R32(c.esp + 0x14u);  // 0008BD60 mov edx, [esp+0x14]
    c.ebx = c.ebx + 0xCu;  // 0008BD64 add ebx, 0x0C
    c.esi = c.esi + 0xCu;  // 0008BD67 add esi, 0x0C
    c.edi = c.edi + 0xCu;  // 0008BD6A add edi, 0x0C
    c.eax = c.eax - 1u;  // 0008BD6D dec eax
    ua = c.eax;
    W32(c.ecx + 0x8u, c.edx);  // 0008BD6E mov [ecx+0x08], edx
    if (ua != 0) goto loc_0008BD00;  // 0008BD71 jnz 0x0008BD00
loc_0008BD73:
    c.edi = Pop(c);  // 0008BD73 pop edi
    c.esi = Pop(c);  // 0008BD74 pop esi
    c.ebx = Pop(c);  // 0008BD75 pop ebx
    c.esp = c.esp + 0xCu;  // 0008BD76 add esp, 0x0C
    return Ret(c, 0x14);  // 0008BD79 ret 0x14
}

// NAL_Float_BlendWeighted (0008BD80)
// NAL_Float3_BlendWeighted / NAL_Float4_BlendWeighted (stdcall: count, dst, a, b, &weights; `esp` the entry esp):
// count vectors of n floats a * (1 - w) + b * w into dst, w the float at the weights' cursor, which moves on by 4 per
// vector. From four on the game unrolls by four with its loop state in the argument slots. xmm0 1 - w, xmm1.. the
// last vector's sums, then its b * w terms (xmm5 1). eax the cursor after a vector outside the unrolled passes, else
// the count
void NAL_Float_BlendWeighted(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 0008BD80 sub esp, 0x10
    c.eax = R32(c.esp + 0x14u);  // 0008BD83 mov eax, [esp+0x14]
    c.edx = R32(c.esp + 0x18u);  // 0008BD87 mov edx, [esp+0x18]
    c.ecx = R32(c.esp + 0x24u);  // 0008BD8B mov ecx, [esp+0x24]
    LoadSS(c, 5, R32(0x83EB20u));  // 0008BD8F movss xmm5, dword ptr [0x0083EB20]
    Push(c, c.ebx);  // 0008BD97 push ebx
    c.ebx = R32(c.esp + 0x24u);  // 0008BD98 mov ebx, [esp+0x24]
    Push(c, c.ebp);  // 0008BD9C push ebp
    Push(c, c.esi);  // 0008BD9D push esi
    Push(c, c.edi);  // 0008BD9E push edi
    c.edi = R32(c.esp + 0x2Cu);  // 0008BD9F mov edi, [esp+0x2C]
    c.esi = 0u;  // 0008BDA3 xor esi, esi
    ua = c.eax; ub = 0x4u;
    W32(c.esp + 0x28u, c.edx);  // 0008BDA8 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.ebx);  // 0008BDAC mov [esp+0x2C], ebx
    if (int32_t(ua) < int32_t(ub)) goto loc_0008C015;  // 0008BDB0 jl 0x0008C015
    c.eax = c.ebx + 0x14u;  // 0008BDB6 lea eax, [ebx+0x14]
    c.ebp = c.edi;  // 0008BDB9 mov ebp, edi
    c.ebp = c.ebp - c.ebx;  // 0008BDBB sub ebp, ebx
    c.ebx = R32(c.esp + 0x24u);  // 0008BDBD mov ebx, [esp+0x24]
    c.ebx = c.ebx + 0xFFFFFFFCu;  // 0008BDC1 add ebx, 0xFFFFFFFC
    c.ebx = c.ebx >> 2u;  // 0008BDC4 shr ebx, 0x02
    c.ebx = c.ebx + 1u;  // 0008BDC7 inc ebx
    W32(c.esp + 0x30u, c.ebx);  // 0008BDC8 mov [esp+0x30], ebx
    c.ebx = c.ebx << 2u;  // 0008BDCC shl ebx, 0x02
    c.esi = c.edx + 0x18u;  // 0008BDCF lea esi, [edx+0x18]
    W32(c.esp + 0x10u, c.ebx);  // 0008BDD2 mov [esp+0x10], ebx
    c.ebx = R32(c.esp + 0x2Cu);  // 0008BDD6 mov ebx, [esp+0x2C]
    c.edx = c.edi + 0x1Cu;  // 0008BDDA lea edx, [edi+0x1C]
    W32(c.esp + 0x34u, c.ebp);  // 0008BDDD mov [esp+0x34], ebp
loc_0008BDE1:
    LoadSS(c, 4, R32(c.ebx));  // 0008BDE1 movss xmm4, dword ptr [ebx]
    c.ebp = R32(c.ecx);  // 0008BDE5 mov ebp, [ecx]
    LoadSS(c, 0, R32(c.ebp));  // 0008BDE7 movss xmm0, dword ptr [ebp]
    LoadSS(c, 6, R32(c.eax - 0x10u));  // 0008BDEC movss xmm6, dword ptr [eax-0x10]
    LoadSS(c, 7, R32(c.eax - 0xCu));  // 0008BDF1 movss xmm7, dword ptr [eax-0x0C]
    LoadSS(c, 2, R32(c.edx - 0x18u));  // 0008BDF6 movss xmm2, dword ptr [edx-0x18]
    LoadSS(c, 3, R32(c.edx - 0x14u));  // 0008BDFB movss xmm3, dword ptr [edx-0x14]
    c.ebx = R32(c.esp + 0x28u);  // 0008BE00 mov ebx, [esp+0x28]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0008BE04 mulss xmm4, xmm0
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 0008BE08 mulss xmm6, xmm0
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 0008BE0C mulss xmm7, xmm0
    c.xmm[0] = c.xmm[5];  // 0008BE10 movaps xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebp);  // 0008BE13 subss xmm0, [ebp]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0008BE18 mulss xmm2, xmm0
    c.xmm[1] = c.xmm[0];  // 0008BE1C movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edi));  // 0008BE1F mulss xmm1, [edi]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 0008BE23 addss xmm1, xmm4
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 0008BE27 addss xmm2, xmm6
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0008BE2B mulss xmm3, xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0008BE2F movss [esp+0x14], xmm1
    c.ebp = R32(c.esp + 0x14u);  // 0008BE35 mov ebp, [esp+0x14]
    W32(c.ebx, c.ebp);  // 0008BE39 mov [ebx], ebp
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[7].f[0]);  // 0008BE3B addss xmm3, xmm7
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 0008BE3F movss [esp+0x18], xmm2
    c.ebp = R32(c.esp + 0x18u);  // 0008BE45 mov ebp, [esp+0x18]
    W32(c.ebx + 0x4u, c.ebp);  // 0008BE49 mov [ebx+0x04], ebp
    W32(c.esp + 0x1Cu, c.xmm[3].u[0]);  // 0008BE4C movss [esp+0x1C], xmm3
    c.ebp = R32(c.esp + 0x1Cu);  // 0008BE52 mov ebp, [esp+0x1C]
    W32(c.ebx + 0x8u, c.ebp);  // 0008BE56 mov [ebx+0x08], ebp
    c.ebp = R32(c.ecx);  // 0008BE59 mov ebp, [ecx]
    c.ebp = c.ebp + 0x4u;  // 0008BE5B add ebp, 0x04
    W32(c.ecx, c.ebp);  // 0008BE5E mov [ecx], ebp
    LoadSS(c, 6, R32(c.eax - 0x8u));  // 0008BE60 movss xmm6, dword ptr [eax-0x08]
    LoadSS(c, 2, R32(c.edx - 0x10u));  // 0008BE65 movss xmm2, dword ptr [edx-0x10]
    LoadSS(c, 7, R32(c.eax - 0x4u));  // 0008BE6A movss xmm7, dword ptr [eax-0x04]
    LoadSS(c, 3, R32(c.edx - 0xCu));  // 0008BE6F movss xmm3, dword ptr [edx-0x0C]
    c.ebx = c.ebp;  // 0008BE74 mov ebx, ebp
    LoadSS(c, 0, R32(c.ebx));  // 0008BE76 movss xmm0, dword ptr [ebx]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 0008BE7A mulss xmm6, xmm0
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 0008BE7E mulss xmm7, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax));  // 0008BE82 mulss xmm0, [eax]
    c.xmm[1] = c.xmm[5];  // 0008BE86 movaps xmm1, xmm5
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ebx);  // 0008BE89 subss xmm1, [ebx]
    c.ebx = R32(c.esp + 0x34u);  // 0008BE8D mov ebx, [esp+0x34]
    LoadSS(c, 4, R32(c.ebx + c.eax * 1));  // 0008BE91 movss xmm4, dword ptr [ebx+eax*1]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0008BE96 mulss xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 0008BE9A addss xmm2, xmm6
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 0008BE9E mulss xmm3, xmm1
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 0008BEA2 movss [esp+0x14], xmm2
    c.ebp = R32(c.esp + 0x14u);  // 0008BEA8 mov ebp, [esp+0x14]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[7].f[0]);  // 0008BEAC addss xmm3, xmm7
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 0008BEB0 mulss xmm4, xmm1
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0008BEB4 addss xmm4, xmm0
    c.ebx = c.esi - 0xCu;  // 0008BEB8 lea ebx, [esi-0x0C]
    W32(c.ebx, c.ebp);  // 0008BEBB mov [ebx], ebp
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 0008BEBD movss [esp+0x18], xmm3
    c.ebp = R32(c.esp + 0x18u);  // 0008BEC3 mov ebp, [esp+0x18]
    W32(c.ebx + 0x4u, c.ebp);  // 0008BEC7 mov [ebx+0x04], ebp
    W32(c.esp + 0x1Cu, c.xmm[4].u[0]);  // 0008BECA movss [esp+0x1C], xmm4
    c.ebp = R32(c.esp + 0x1Cu);  // 0008BED0 mov ebp, [esp+0x1C]
    W32(c.ebx + 0x8u, c.ebp);  // 0008BED4 mov [ebx+0x08], ebp
    c.ebx = R32(c.ecx);  // 0008BED7 mov ebx, [ecx]
    c.ebx = c.ebx + 0x4u;  // 0008BED9 add ebx, 0x04
    W32(c.ecx, c.ebx);  // 0008BEDC mov [ecx], ebx
    LoadSS(c, 0, R32(c.ebx));  // 0008BEDE movss xmm0, dword ptr [ebx]
    LoadSS(c, 4, R32(c.eax + 0x4u));  // 0008BEE2 movss xmm4, dword ptr [eax+0x04]
    LoadSS(c, 6, R32(c.eax + 0x8u));  // 0008BEE7 movss xmm6, dword ptr [eax+0x08]
    LoadSS(c, 7, R32(c.eax + 0xCu));  // 0008BEEC movss xmm7, dword ptr [eax+0x0C]
    LoadSS(c, 1, R32(c.edx - 0x4u));  // 0008BEF1 movss xmm1, dword ptr [edx-0x04]
    LoadSS(c, 2, R32(c.edx));  // 0008BEF6 movss xmm2, dword ptr [edx]
    LoadSS(c, 3, R32(c.edx + 0x4u));  // 0008BEFA movss xmm3, dword ptr [edx+0x04]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0008BEFF mulss xmm4, xmm0
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 0008BF03 mulss xmm6, xmm0
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 0008BF07 mulss xmm7, xmm0
    c.xmm[0] = c.xmm[5];  // 0008BF0B movaps xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx);  // 0008BF0E subss xmm0, [ebx]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0008BF12 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 0008BF16 addss xmm1, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0008BF1A mulss xmm2, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0008BF1E mulss xmm3, xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0008BF22 movss [esp+0x14], xmm1
    c.ebp = R32(c.esp + 0x14u);  // 0008BF28 mov ebp, [esp+0x14]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 0008BF2C addss xmm2, xmm6
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 0008BF30 movss [esp+0x18], xmm2
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[7].f[0]);  // 0008BF36 addss xmm3, xmm7
    c.ebx = c.esi;  // 0008BF3A mov ebx, esi
    W32(c.ebx, c.ebp);  // 0008BF3C mov [ebx], ebp
    c.ebp = R32(c.esp + 0x18u);  // 0008BF3E mov ebp, [esp+0x18]
    W32(c.ebx + 0x4u, c.ebp);  // 0008BF42 mov [ebx+0x04], ebp
    W32(c.esp + 0x1Cu, c.xmm[3].u[0]);  // 0008BF45 movss [esp+0x1C], xmm3
    c.ebp = R32(c.esp + 0x1Cu);  // 0008BF4B mov ebp, [esp+0x1C]
    W32(c.ebx + 0x8u, c.ebp);  // 0008BF4F mov [ebx+0x08], ebp
    c.ebp = R32(c.ecx);  // 0008BF52 mov ebp, [ecx]
    c.ebp = c.ebp + 0x4u;  // 0008BF54 add ebp, 0x04
    W32(c.ecx, c.ebp);  // 0008BF57 mov [ecx], ebp
    LoadSS(c, 4, R32(c.eax + 0x10u));  // 0008BF59 movss xmm4, dword ptr [eax+0x10]
    LoadSS(c, 6, R32(c.eax + 0x14u));  // 0008BF5E movss xmm6, dword ptr [eax+0x14]
    LoadSS(c, 7, R32(c.eax + 0x18u));  // 0008BF63 movss xmm7, dword ptr [eax+0x18]
    LoadSS(c, 1, R32(c.edx + 0x8u));  // 0008BF68 movss xmm1, dword ptr [edx+0x08]
    LoadSS(c, 2, R32(c.edx + 0xCu));  // 0008BF6D movss xmm2, dword ptr [edx+0x0C]
    LoadSS(c, 3, R32(c.edx + 0x10u));  // 0008BF72 movss xmm3, dword ptr [edx+0x10]
    c.ebx = c.ebp;  // 0008BF77 mov ebx, ebp
    LoadSS(c, 0, R32(c.ebx));  // 0008BF79 movss xmm0, dword ptr [ebx]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0008BF7D mulss xmm4, xmm0
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 0008BF81 mulss xmm6, xmm0
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 0008BF85 mulss xmm7, xmm0
    c.xmm[0] = c.xmm[5];  // 0008BF89 movaps xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx);  // 0008BF8C subss xmm0, [ebx]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0008BF90 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 0008BF94 addss xmm1, xmm4
    c.ebx = c.esi + 0xCu;  // 0008BF98 lea ebx, [esi+0x0C]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0008BF9B movss [esp+0x14], xmm1
    c.ebp = R32(c.esp + 0x14u);  // 0008BFA1 mov ebp, [esp+0x14]
    W32(c.ebx, c.ebp);  // 0008BFA5 mov [ebx], ebp
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0008BFA7 mulss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 0008BFAB addss xmm2, xmm6
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 0008BFAF movss [esp+0x18], xmm2
    c.ebp = R32(c.esp + 0x18u);  // 0008BFB5 mov ebp, [esp+0x18]
    W32(c.ebx + 0x4u, c.ebp);  // 0008BFB9 mov [ebx+0x04], ebp
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0008BFBC mulss xmm3, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[7].f[0]);  // 0008BFC0 addss xmm3, xmm7
    W32(c.esp + 0x1Cu, c.xmm[3].u[0]);  // 0008BFC4 movss [esp+0x1C], xmm3
    c.ebp = R32(c.esp + 0x1Cu);  // 0008BFCA mov ebp, [esp+0x1C]
    W32(c.ebx + 0x8u, c.ebp);  // 0008BFCE mov [ebx+0x08], ebp
    c.ebx = R32(c.ecx);  // 0008BFD1 mov ebx, [ecx]
    c.ebp = R32(c.esp + 0x28u);  // 0008BFD3 mov ebp, [esp+0x28]
    c.ebx = c.ebx + 0x4u;  // 0008BFD7 add ebx, 0x04
    c.ebp = c.ebp + 0x30u;  // 0008BFDA add ebp, 0x30
    W32(c.ecx, c.ebx);  // 0008BFDD mov [ecx], ebx
    c.ebx = R32(c.esp + 0x2Cu);  // 0008BFDF mov ebx, [esp+0x2C]
    W32(c.esp + 0x28u, c.ebp);  // 0008BFE3 mov [esp+0x28], ebp
    c.ebp = R32(c.esp + 0x30u);  // 0008BFE7 mov ebp, [esp+0x30]
    c.ebx = c.ebx + 0x30u;  // 0008BFEB add ebx, 0x30
    c.esi = c.esi + 0x30u;  // 0008BFEE add esi, 0x30
    c.edi = c.edi + 0x30u;  // 0008BFF1 add edi, 0x30
    c.edx = c.edx + 0x30u;  // 0008BFF4 add edx, 0x30
    c.eax = c.eax + 0x30u;  // 0008BFF7 add eax, 0x30
    c.ebp = c.ebp - 1u;  // 0008BFFA dec ebp
    ua = c.ebp;
    W32(c.esp + 0x2Cu, c.ebx);  // 0008BFFB mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebp);  // 0008BFFF mov [esp+0x30], ebp
    if (ua != 0) goto loc_0008BDE1;  // 0008C003 jnz 0x0008BDE1
    c.eax = R32(c.esp + 0x24u);  // 0008C009 mov eax, [esp+0x24]
    c.esi = R32(c.esp + 0x10u);  // 0008C00D mov esi, [esp+0x10]
    c.edx = R32(c.esp + 0x28u);  // 0008C011 mov edx, [esp+0x28]
loc_0008C015:
    if (int32_t(c.esi) >= int32_t(c.eax)) goto loc_0008C0AC;  // 0008C017 jnl 0x0008C0AC
    c.eax = c.eax - c.esi;  // 0008C01D sub eax, esi
    c.esi = c.eax;  // 0008C01F mov esi, eax
loc_0008C021:
    c.eax = R32(c.ecx);  // 0008C021 mov eax, [ecx]
    LoadSS(c, 0, R32(c.eax));  // 0008C023 movss xmm0, dword ptr [eax]
    LoadSS(c, 4, R32(c.ebx));  // 0008C027 movss xmm4, dword ptr [ebx]
    LoadSS(c, 6, R32(c.ebx + 0x4u));  // 0008C02B movss xmm6, dword ptr [ebx+0x04]
    LoadSS(c, 7, R32(c.ebx + 0x8u));  // 0008C030 movss xmm7, dword ptr [ebx+0x08]
    LoadSS(c, 2, R32(c.edi + 0x4u));  // 0008C035 movss xmm2, dword ptr [edi+0x04]
    LoadSS(c, 3, R32(c.edi + 0x8u));  // 0008C03A movss xmm3, dword ptr [edi+0x08]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0008C03F mulss xmm4, xmm0
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 0008C043 mulss xmm6, xmm0
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 0008C047 mulss xmm7, xmm0
    c.xmm[0] = c.xmm[5];  // 0008C04B movaps xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax);  // 0008C04E subss xmm0, [eax]
    c.xmm[1] = c.xmm[0];  // 0008C052 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edi));  // 0008C055 mulss xmm1, [edi]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 0008C059 addss xmm1, xmm4
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0008C05D movss [esp+0x14], xmm1
    c.ebp = R32(c.esp + 0x14u);  // 0008C063 mov ebp, [esp+0x14]
    c.eax = c.edx;  // 0008C067 mov eax, edx
    W32(c.eax, c.ebp);  // 0008C069 mov [eax], ebp
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0008C06B mulss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 0008C06F addss xmm2, xmm6
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 0008C073 movss [esp+0x18], xmm2
    c.ebp = R32(c.esp + 0x18u);  // 0008C079 mov ebp, [esp+0x18]
    W32(c.eax + 0x4u, c.ebp);  // 0008C07D mov [eax+0x04], ebp
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0008C080 mulss xmm3, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[7].f[0]);  // 0008C084 addss xmm3, xmm7
    W32(c.esp + 0x1Cu, c.xmm[3].u[0]);  // 0008C088 movss [esp+0x1C], xmm3
    c.ebp = R32(c.esp + 0x1Cu);  // 0008C08E mov ebp, [esp+0x1C]
    W32(c.eax + 0x8u, c.ebp);  // 0008C092 mov [eax+0x08], ebp
    c.eax = R32(c.ecx);  // 0008C095 mov eax, [ecx]
    c.eax = c.eax + 0x4u;  // 0008C097 add eax, 0x04
    c.edx = c.edx + 0xCu;  // 0008C09A add edx, 0x0C
    c.edi = c.edi + 0xCu;  // 0008C09D add edi, 0x0C
    c.ebx = c.ebx + 0xCu;  // 0008C0A0 add ebx, 0x0C
    c.esi = c.esi - 1u;  // 0008C0A3 dec esi
    ua = c.esi;
    W32(c.ecx, c.eax);  // 0008C0A4 mov [ecx], eax
    if (ua != 0) goto loc_0008C021;  // 0008C0A6 jnz 0x0008C021
loc_0008C0AC:
    c.edi = Pop(c);  // 0008C0AC pop edi
    c.esi = Pop(c);  // 0008C0AD pop esi
    c.ebp = Pop(c);  // 0008C0AE pop ebp
    c.ebx = Pop(c);  // 0008C0AF pop ebx
    c.esp = c.esp + 0x10u;  // 0008C0B0 add esp, 0x10
    return Ret(c, 0x14);  // 0008C0B3 ret 0x14
}

// NAL_Quat_Blend (0008C8E0)
// NAL_Quat_Blend / NAL_Quat_BlendWeighted: count quaternions slerped (Quat_Slerp, into the 16-byte local at `tmp`)
// from a to b by t or (weighted) by the next float at the weights' cursor, into dst. The count's local counts
// down; eax as the game leaves it
void NAL_Quat_Blend(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0008C8E0 push ebp
    c.ebp = c.esp;  // 0008C8E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0008C8E3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 0008C8E6 sub esp, 0x14
    c.eax = R32(c.ebp + 0x8u);  // 0008C8E9 mov eax, [ebp+0x08]
    ua = c.eax;
    Push(c, c.ebx);  // 0008C8EE push ebx
    Push(c, c.esi);  // 0008C8EF push esi
    Push(c, c.edi);  // 0008C8F0 push edi
    if (int32_t(ua) <= 0) goto loc_0008C943;  // 0008C8F1 jle 0x0008C943
    c.esi = R32(c.ebp + 0xCu);  // 0008C8F3 mov esi, [ebp+0x0C]
    c.edi = R32(c.ebp + 0x14u);  // 0008C8F6 mov edi, [ebp+0x14]
    c.ebx = R32(c.ebp + 0x10u);  // 0008C8F9 mov ebx, [ebp+0x10]
    c.edi = c.edi - c.esi;  // 0008C8FC sub edi, esi
    c.ebx = c.ebx - c.esi;  // 0008C8FE sub ebx, esi
    W32(c.esp + 0xCu, c.eax);  // 0008C900 mov [esp+0x0C], eax
loc_0008C904:
    c.eax = R32(c.ebp + 0x18u);  // 0008C904 mov eax, [ebp+0x18]
    Push(c, c.eax);  // 0008C907 push eax
    c.ecx = c.edi + c.esi * 1;  // 0008C908 lea ecx, [edi+esi*1]
    Push(c, c.ecx);  // 0008C90B push ecx
    c.edx = c.ebx + c.esi * 1;  // 0008C90C lea edx, [ebx+esi*1]
    Push(c, c.edx);  // 0008C90F push edx
    c.eax = c.esp + 0x1Cu;  // 0008C910 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0008C914 push eax
    CallAt(c, 0x0001C3B0, 0x0008C91A);  // 0008C915 call 0x0001C3B0
    c.edx = R32(c.eax);  // 0008C91A mov edx, [eax]
    c.ecx = c.esi;  // 0008C91C mov ecx, esi
    W32(c.ecx, c.edx);  // 0008C91E mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0008C920 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0008C923 mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 0008C926 mov edx, [eax+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 0008C929 mov [ecx+0x08], edx
    c.eax = R32(c.eax + 0xCu);  // 0008C92C mov eax, [eax+0x0C]
    W32(c.ecx + 0xCu, c.eax);  // 0008C92F mov [ecx+0x0C], eax
    c.eax = R32(c.esp + 0x1Cu);  // 0008C932 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 0008C936 add esp, 0x10
    c.esi = c.esi + 0x10u;  // 0008C939 add esi, 0x10
    c.eax = c.eax - 1u;  // 0008C93C dec eax
    ua = c.eax;
    W32(c.esp + 0xCu, c.eax);  // 0008C93D mov [esp+0x0C], eax
    if (ua != 0) goto loc_0008C904;  // 0008C941 jnz 0x0008C904
loc_0008C943:
    c.edi = Pop(c);  // 0008C943 pop edi
    c.esi = Pop(c);  // 0008C944 pop esi
    c.ebx = Pop(c);  // 0008C945 pop ebx
    c.esp = c.ebp;  // 0008C946 mov esp, ebp
    c.ebp = Pop(c);  // 0008C948 pop ebp
    return Ret(c, 0x14);  // 0008C949 ret 0x14
}

// NAL_Quat_Blend_0008C950 (0008C950)
// NAL_Quat_Blend / NAL_Quat_BlendWeighted: count quaternions slerped (Quat_Slerp, into the 16-byte local at `tmp`)
// from a to b by t or (weighted) by the next float at the weights' cursor, into dst. The count's local counts
// down; eax as the game leaves it
void NAL_Quat_Blend_0008C950(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0008C950 push ebp
    c.ebp = c.esp;  // 0008C951 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0008C953 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 0008C956 sub esp, 0x24
    c.eax = R32(c.ebp + 0x8u);  // 0008C959 mov eax, [ebp+0x08]
    ua = c.eax;
    Push(c, c.ebx);  // 0008C95E push ebx
    Push(c, c.esi);  // 0008C95F push esi
    c.esi = R32(c.ebp + 0x10u);  // 0008C960 mov esi, [ebp+0x10]
    Push(c, c.edi);  // 0008C963 push edi
    c.edi = R32(c.ebp + 0xCu);  // 0008C964 mov edi, [ebp+0x0C]
    if (int32_t(ua) <= 0) goto loc_0008C9CE;  // 0008C967 jle 0x0008C9CE
    c.ecx = R32(c.ebp + 0x14u);  // 0008C969 mov ecx, [ebp+0x14]
    c.ebx = R32(c.ebp + 0x18u);  // 0008C96C mov ebx, [ebp+0x18]
    c.ecx = c.ecx - c.esi;  // 0008C96F sub ecx, esi
    W32(c.esp + 0x18u, c.ecx);  // 0008C971 mov [esp+0x18], ecx
    W32(c.esp + 0x14u, c.eax);  // 0008C975 mov [esp+0x14], eax
    goto loc_0008C980;  // 0008C979 jmp 0x0008C980
loc_0008C97B:
    c.ecx = R32(c.esp + 0x18u);  // 0008C97B mov ecx, [esp+0x18]
loc_0008C980:
    c.eax = R32(c.ebx);  // 0008C980 mov eax, [ebx]
    c.edx = R32(c.eax);  // 0008C982 mov edx, [eax]
    c.eax = c.eax + 0x4u;  // 0008C984 add eax, 0x04
    W32(c.esp + 0x1Cu, c.edx);  // 0008C987 mov [esp+0x1C], edx
    W32(c.ebx, c.eax);  // 0008C98B mov [ebx], eax
    c.eax = R32(c.esp + 0x1Cu);  // 0008C98D mov eax, [esp+0x1C]
    c.ecx = c.ecx + c.esi;  // 0008C991 add ecx, esi
    Push(c, c.eax);  // 0008C993 push eax
    Push(c, c.ecx);  // 0008C994 push ecx
    c.edx = c.esi;  // 0008C995 mov edx, esi
    Push(c, c.edx);  // 0008C997 push edx
    c.ecx = c.esp + 0x2Cu;  // 0008C998 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0008C99C push ecx
    c.esi = c.esi + 0x10u;  // 0008C99D add esi, 0x10
    CallAt(c, 0x0001C3B0, 0x0008C9A5);  // 0008C9A0 call 0x0001C3B0
    c.ecx = R32(c.eax);  // 0008C9A5 mov ecx, [eax]
    c.edx = c.edi;  // 0008C9A7 mov edx, edi
    W32(c.edx, c.ecx);  // 0008C9A9 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0008C9AB mov ecx, [eax+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 0008C9AE mov [edx+0x04], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0008C9B1 mov ecx, [eax+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 0008C9B4 mov [edx+0x08], ecx
    c.eax = R32(c.eax + 0xCu);  // 0008C9B7 mov eax, [eax+0x0C]
    W32(c.edx + 0xCu, c.eax);  // 0008C9BA mov [edx+0x0C], eax
    c.eax = R32(c.esp + 0x24u);  // 0008C9BD mov eax, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 0008C9C1 add esp, 0x10
    c.edi = c.edi + 0x10u;  // 0008C9C4 add edi, 0x10
    c.eax = c.eax - 1u;  // 0008C9C7 dec eax
    ua = c.eax;
    W32(c.esp + 0x14u, c.eax);  // 0008C9C8 mov [esp+0x14], eax
    if (ua != 0) goto loc_0008C97B;  // 0008C9CC jnz 0x0008C97B
loc_0008C9CE:
    c.edi = Pop(c);  // 0008C9CE pop edi
    c.esi = Pop(c);  // 0008C9CF pop esi
    c.ebx = Pop(c);  // 0008C9D0 pop ebx
    c.esp = c.ebp;  // 0008C9D1 mov esp, ebp
    c.ebp = Pop(c);  // 0008C9D3 pop ebp
    return Ret(c, 0x14);  // 0008C9D4 ret 0x14
}

// NAL_PosOri_Blend (0008C9E0)
// NAL_PosOri_Blend / NAL_PosOri_BlendWeighted (stdcall: count, dst, a, b, t or &weights; `esp` the entry esp):
// per 32-byte value the position a * (1 - t) + b * t, the quaternion Quat_Slerp(a, b, t) into the game's frame (16
// aligned) and copied; the a and b argument slots move on by 0x20, the weighted one takes t from *weights (on by 4).
// eax as the game leaves it
void NAL_PosOri_Blend(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0008C9E0 push ebp
    c.ebp = c.esp;  // 0008C9E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0008C9E3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x34u;  // 0008C9E6 sub esp, 0x34
    c.eax = R32(c.ebp + 0x8u);  // 0008C9E9 mov eax, [ebp+0x08]
    ua = c.eax;
    LoadSS(c, 2, R32(0x83EB20u));  // 0008C9EE movss xmm2, dword ptr [0x0083EB20]
    LoadSS(c, 5, R32(c.ebp + 0x18u));  // 0008C9F6 movss xmm5, dword ptr [ebp+0x18]
    Push(c, c.ebx);  // 0008C9FB push ebx
    Push(c, c.esi);  // 0008C9FC push esi
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[5].f[0];  // 0008C9FD subss xmm2, xmm5
    Push(c, c.edi);  // 0008CA01 push edi
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 0008CA02 movss [esp+0x20], xmm2
    if (int32_t(ua) <= 0) goto loc_0008CB07;  // 0008CA08 jle 0x0008CB07
    c.ebx = R32(c.ebp + 0xCu);  // 0008CA0E mov ebx, [ebp+0x0C]
    c.esi = R32(c.ebp + 0x10u);  // 0008CA11 mov esi, [ebp+0x10]
    c.edi = R32(c.ebp + 0x14u);  // 0008CA14 mov edi, [ebp+0x14]
    c.ecx = c.ebx + 0x10u;  // 0008CA17 lea ecx, [ebx+0x10]
    c.esi = c.esi + 0x18u;  // 0008CA1A add esi, 0x18
    W32(c.esp + 0x18u, c.ecx);  // 0008CA1D mov [esp+0x18], ecx
    c.edi = c.edi + 0x18u;  // 0008CA21 add edi, 0x18
    W32(c.esp + 0x1Cu, c.eax);  // 0008CA24 mov [esp+0x1C], eax
    goto loc_0008CA40;  // 0008CA28 jmp 0x0008CA40
loc_0008CA2A:
    LoadSS(c, 5, R32(c.ebp + 0x18u));  // 0008CA2A movss xmm5, dword ptr [ebp+0x18]
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 0008CA2F movss xmm2, dword ptr [esp+0x20]
    goto loc_0008CA40;  // 0008CA35 jmp 0x0008CA40
loc_0008CA40:
    LoadSS(c, 3, R32(c.edi - 0x8u));  // 0008CA40 movss xmm3, dword ptr [edi-0x08]
    LoadSS(c, 0, R32(c.esi - 0x8u));  // 0008CA45 movss xmm0, dword ptr [esi-0x08]
    LoadSS(c, 4, R32(c.edi - 0x4u));  // 0008CA4A movss xmm4, dword ptr [edi-0x04]
    LoadSS(c, 1, R32(c.esi - 0x4u));  // 0008CA4F movss xmm1, dword ptr [esi-0x04]
    c.edx = R32(c.esp + 0x18u);  // 0008CA54 mov edx, [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0008CA58 mulss xmm0, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[5].f[0]);  // 0008CA5C mulss xmm3, xmm5
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0008CA60 mulss xmm1, xmm2
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esi));  // 0008CA64 mulss xmm2, [esi]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 0008CA68 mulss xmm4, xmm5
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.edi));  // 0008CA6C mulss xmm5, [edi]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0008CA70 addss xmm0, xmm3
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0008CA74 movss [esp+0x24], xmm0
    c.eax = R32(c.esp + 0x24u);  // 0008CA7A mov eax, [esp+0x24]
    W32(c.edx, c.eax);  // 0008CA7E mov [edx], eax
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 0008CA80 addss xmm1, xmm4
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0008CA84 movss [esp+0x28], xmm1
    c.ecx = R32(c.esp + 0x28u);  // 0008CA8A mov ecx, [esp+0x28]
    W32(c.edx + 0x4u, c.ecx);  // 0008CA8E mov [edx+0x04], ecx
    c.ecx = R32(c.ebp + 0x18u);  // 0008CA91 mov ecx, [ebp+0x18]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 0008CA94 addss xmm2, xmm5
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 0008CA98 movss [esp+0x2C], xmm2
    c.eax = R32(c.esp + 0x2Cu);  // 0008CA9E mov eax, [esp+0x2C]
    Push(c, c.ecx);  // 0008CAA2 push ecx
    W32(c.edx + 0x8u, c.eax);  // 0008CAA3 mov [edx+0x08], eax
    c.edx = R32(c.ebp + 0x14u);  // 0008CAA6 mov edx, [ebp+0x14]
    c.eax = R32(c.ebp + 0x10u);  // 0008CAA9 mov eax, [ebp+0x10]
    Push(c, c.edx);  // 0008CAAC push edx
    Push(c, c.eax);  // 0008CAAD push eax
    c.ecx = c.esp + 0x3Cu;  // 0008CAAE lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0008CAB2 push ecx
    CallAt(c, 0x0001C3B0, 0x0008CAB8);  // 0008CAB3 call 0x0001C3B0
    c.ecx = R32(c.eax);  // 0008CAB8 mov ecx, [eax]
    c.edx = c.ebx;  // 0008CABA mov edx, ebx
    W32(c.edx, c.ecx);  // 0008CABC mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0008CABE mov ecx, [eax+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 0008CAC1 mov [edx+0x04], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0008CAC4 mov ecx, [eax+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 0008CAC7 mov [edx+0x08], ecx
    c.eax = R32(c.eax + 0xCu);  // 0008CACA mov eax, [eax+0x0C]
    c.ecx = R32(c.esp + 0x28u);  // 0008CACD mov ecx, [esp+0x28]
    W32(c.edx + 0xCu, c.eax);  // 0008CAD1 mov [edx+0x0C], eax
    c.edx = R32(c.ebp + 0x10u);  // 0008CAD4 mov edx, [ebp+0x10]
    c.eax = 0x20u;  // 0008CAD7 mov eax, 0x20
    c.edx = c.edx + c.eax;  // 0008CADC add edx, eax
    W32(c.ebp + 0x10u, c.edx);  // 0008CADE mov [ebp+0x10], edx
    c.edx = R32(c.ebp + 0x14u);  // 0008CAE1 mov edx, [ebp+0x14]
    c.ecx = c.ecx + c.eax;  // 0008CAE4 add ecx, eax
    c.edx = c.edx + c.eax;  // 0008CAE6 add edx, eax
    c.ebx = c.ebx + c.eax;  // 0008CAE8 add ebx, eax
    c.esi = c.esi + c.eax;  // 0008CAEA add esi, eax
    c.edi = c.edi + c.eax;  // 0008CAEC add edi, eax
    c.eax = R32(c.esp + 0x2Cu);  // 0008CAEE mov eax, [esp+0x2C]
    c.esp = c.esp + 0x10u;  // 0008CAF2 add esp, 0x10
    c.eax = c.eax - 1u;  // 0008CAF5 dec eax
    ua = c.eax;
    W32(c.esp + 0x18u, c.ecx);  // 0008CAF6 mov [esp+0x18], ecx
    W32(c.ebp + 0x14u, c.edx);  // 0008CAFA mov [ebp+0x14], edx
    W32(c.esp + 0x1Cu, c.eax);  // 0008CAFD mov [esp+0x1C], eax
    if (ua != 0) goto loc_0008CA2A;  // 0008CB01 jnz 0x0008CA2A
loc_0008CB07:
    c.edi = Pop(c);  // 0008CB07 pop edi
    c.esi = Pop(c);  // 0008CB08 pop esi
    c.ebx = Pop(c);  // 0008CB09 pop ebx
    c.esp = c.ebp;  // 0008CB0A mov esp, ebp
    c.ebp = Pop(c);  // 0008CB0C pop ebp
    return Ret(c, 0x14);  // 0008CB0D ret 0x14
}

// NAL_PosOri_Blend_0008CB10 (0008CB10)
// NAL_PosOri_Blend / NAL_PosOri_BlendWeighted (stdcall: count, dst, a, b, t or &weights; `esp` the entry esp):
// per 32-byte value the position a * (1 - t) + b * t, the quaternion Quat_Slerp(a, b, t) into the game's frame (16
// aligned) and copied; the a and b argument slots move on by 0x20, the weighted one takes t from *weights (on by 4).
// eax as the game leaves it
void NAL_PosOri_Blend_0008CB10(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0008CB10 push ebp
    c.ebp = c.esp;  // 0008CB11 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0008CB13 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x34u;  // 0008CB16 sub esp, 0x34
    c.eax = R32(c.ebp + 0x8u);  // 0008CB19 mov eax, [ebp+0x08]
    ua = c.eax;
    Push(c, c.ebx);  // 0008CB1E push ebx
    Push(c, c.esi);  // 0008CB1F push esi
    Push(c, c.edi);  // 0008CB20 push edi
    if (int32_t(ua) <= 0) goto loc_0008CC29;  // 0008CB21 jle 0x0008CC29
    c.ebx = R32(c.ebp + 0xCu);  // 0008CB27 mov ebx, [ebp+0x0C]
    c.esi = R32(c.ebp + 0x10u);  // 0008CB2A mov esi, [ebp+0x10]
    c.edi = R32(c.ebp + 0x14u);  // 0008CB2D mov edi, [ebp+0x14]
    c.ecx = c.ebx + 0x10u;  // 0008CB30 lea ecx, [ebx+0x10]
    c.esi = c.esi + 0x18u;  // 0008CB33 add esi, 0x18
    W32(c.esp + 0x18u, c.ecx);  // 0008CB36 mov [esp+0x18], ecx
    c.edi = c.edi + 0x18u;  // 0008CB3A add edi, 0x18
    W32(c.esp + 0x1Cu, c.eax);  // 0008CB3D mov [esp+0x1C], eax
loc_0008CB41:
    c.ecx = R32(c.ebp + 0x18u);  // 0008CB41 mov ecx, [ebp+0x18]
    c.eax = R32(c.ecx);  // 0008CB44 mov eax, [ecx]
    LoadSS(c, 1, R32(c.eax));  // 0008CB46 movss xmm1, dword ptr [eax]
    LoadSS(c, 0, R32(0x83EB20u));  // 0008CB4A movss xmm0, dword ptr [0x0083EB20]
    c.edx = R32(c.esp + 0x18u);  // 0008CB52 mov edx, [esp+0x18]
    c.eax = c.eax + 0x4u;  // 0008CB56 add eax, 0x04
    W32(c.ecx, c.eax);  // 0008CB59 mov [ecx], eax
    LoadSS(c, 4, R32(c.edi - 0x8u));  // 0008CB5B movss xmm4, dword ptr [edi-0x08]
    LoadSS(c, 2, R32(c.esi - 0x8u));  // 0008CB60 movss xmm2, dword ptr [esi-0x08]
    LoadSS(c, 5, R32(c.edi - 0x4u));  // 0008CB65 movss xmm5, dword ptr [edi-0x04]
    LoadSS(c, 3, R32(c.esi - 0x4u));  // 0008CB6A movss xmm3, dword ptr [esi-0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0008CB6F subss xmm0, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0008CB73 mulss xmm2, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 0008CB77 mulss xmm4, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0008CB7B mulss xmm3, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi));  // 0008CB7F mulss xmm0, [esi]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[1].f[0]);  // 0008CB83 mulss xmm5, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 0008CB87 addss xmm2, xmm4
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0008CB8B movss [esp+0x20], xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edi));  // 0008CB91 mulss xmm1, [edi]
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 0008CB95 movss [esp+0x24], xmm2
    c.eax = R32(c.esp + 0x24u);  // 0008CB9B mov eax, [esp+0x24]
    W32(c.edx, c.eax);  // 0008CB9F mov [edx], eax
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[5].f[0]);  // 0008CBA1 addss xmm3, xmm5
    W32(c.esp + 0x28u, c.xmm[3].u[0]);  // 0008CBA5 movss [esp+0x28], xmm3
    c.ecx = R32(c.esp + 0x28u);  // 0008CBAB mov ecx, [esp+0x28]
    W32(c.edx + 0x4u, c.ecx);  // 0008CBAF mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x20u);  // 0008CBB2 mov ecx, [esp+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0008CBB6 addss xmm0, xmm1
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0008CBBA movss [esp+0x2C], xmm0
    c.eax = R32(c.esp + 0x2Cu);  // 0008CBC0 mov eax, [esp+0x2C]
    Push(c, c.ecx);  // 0008CBC4 push ecx
    W32(c.edx + 0x8u, c.eax);  // 0008CBC5 mov [edx+0x08], eax
    c.edx = R32(c.ebp + 0x14u);  // 0008CBC8 mov edx, [ebp+0x14]
    c.eax = R32(c.ebp + 0x10u);  // 0008CBCB mov eax, [ebp+0x10]
    Push(c, c.edx);  // 0008CBCE push edx
    Push(c, c.eax);  // 0008CBCF push eax
    c.ecx = c.esp + 0x3Cu;  // 0008CBD0 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0008CBD4 push ecx
    CallAt(c, 0x0001C3B0, 0x0008CBDA);  // 0008CBD5 call 0x0001C3B0
    c.ecx = R32(c.eax);  // 0008CBDA mov ecx, [eax]
    c.edx = c.ebx;  // 0008CBDC mov edx, ebx
    W32(c.edx, c.ecx);  // 0008CBDE mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0008CBE0 mov ecx, [eax+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 0008CBE3 mov [edx+0x04], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0008CBE6 mov ecx, [eax+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 0008CBE9 mov [edx+0x08], ecx
    c.eax = R32(c.eax + 0xCu);  // 0008CBEC mov eax, [eax+0x0C]
    c.ecx = R32(c.esp + 0x28u);  // 0008CBEF mov ecx, [esp+0x28]
    W32(c.edx + 0xCu, c.eax);  // 0008CBF3 mov [edx+0x0C], eax
    c.edx = R32(c.ebp + 0x10u);  // 0008CBF6 mov edx, [ebp+0x10]
    c.eax = 0x20u;  // 0008CBF9 mov eax, 0x20
    c.edx = c.edx + c.eax;  // 0008CBFE add edx, eax
    W32(c.ebp + 0x10u, c.edx);  // 0008CC00 mov [ebp+0x10], edx
    c.edx = R32(c.ebp + 0x14u);  // 0008CC03 mov edx, [ebp+0x14]
    c.ecx = c.ecx + c.eax;  // 0008CC06 add ecx, eax
    c.edx = c.edx + c.eax;  // 0008CC08 add edx, eax
    c.ebx = c.ebx + c.eax;  // 0008CC0A add ebx, eax
    c.esi = c.esi + c.eax;  // 0008CC0C add esi, eax
    c.edi = c.edi + c.eax;  // 0008CC0E add edi, eax
    c.eax = R32(c.esp + 0x2Cu);  // 0008CC10 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x10u;  // 0008CC14 add esp, 0x10
    c.eax = c.eax - 1u;  // 0008CC17 dec eax
    ua = c.eax;
    W32(c.esp + 0x18u, c.ecx);  // 0008CC18 mov [esp+0x18], ecx
    W32(c.ebp + 0x14u, c.edx);  // 0008CC1C mov [ebp+0x14], edx
    W32(c.esp + 0x1Cu, c.eax);  // 0008CC1F mov [esp+0x1C], eax
    if (ua != 0) goto loc_0008CB41;  // 0008CC23 jnz 0x0008CB41
loc_0008CC29:
    c.edi = Pop(c);  // 0008CC29 pop edi
    c.esi = Pop(c);  // 0008CC2A pop esi
    c.ebx = Pop(c);  // 0008CC2B pop ebx
    c.esp = c.ebp;  // 0008CC2C mov esp, ebp
    c.ebp = Pop(c);  // 0008CC2E pop ebp
    return Ret(c, 0x14);  // 0008CC2F ret 0x14
}

// NAL_Trajectory_AccumulateRoot (0008D3F0)
// NAL_Trajectory_AccumulateRoot (and its copy NAL_Trajectory_AccumulateRoot2): unless skipped (the eighth argument's
// byte), the root transform dst (first argument) becomes dst, times the loop transform (seventh) raised to wraps
// (third; its inverse for negative ones), times the inverse of current (second). Done in the game's 16-aligned frame
// (0x1c8 bytes, two saved registers; esp at the return address) with its temporaries where the game has them, and
// the words it leaves on the stack for a later call put there. eax as the game leaves it
void NAL_Trajectory_AccumulateRoot(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0008D3F0 push ebp
    c.ebp = c.esp;  // 0008D3F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0008D3F3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1C8u;  // 0008D3F6 sub esp, 0x1C8
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x24u)));  // 0008D3FC mov al, byte ptr [ebp+0x24]
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 0008D401 push esi
    Push(c, c.edi);  // 0008D402 push edi
    if (ua != 0) goto loc_0008D50A;  // 0008D403 jnz 0x0008D50A
    c.esi = R32(c.ebp + 0x10u);  // 0008D409 mov esi, [ebp+0x10]
    c.ecx = R32(c.ebp + 0xCu);  // 0008D40C mov ecx, [ebp+0x0C]
    c.eax = c.esi;  // 0008D40F mov eax, esi
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 0008D411 sub eax, 0x00
    if (ua != ub) {  // 0008D414 jz 0x0008D4DF
        c.eax = c.eax - 1u;  // 0008D41A dec eax
        if (c.eax != 0) {  // 0008D41B jz 0x0008D4AE
            if (int32_t(c.esi) > 0) {  // 0008D423 jle 0x0008D464
                c.eax = c.esp + 0x150u;  // 0008D425 lea eax, [esp+0x150]
                Push(c, c.eax);  // 0008D42C push eax
                CallAt(c, 0x0008D730, 0x0008D432);  // 0008D42D call 0x0008D730
                c.ecx = R32(c.ebp + 0x20u);  // 0008D432 mov ecx, [ebp+0x20]
                Push(c, c.eax);  // 0008D435 push eax
                Push(c, c.esi);  // 0008D436 push esi
                Push(c, c.ecx);  // 0008D437 push ecx
                c.edx = c.esp + 0x5Cu;  // 0008D438 lea edx, [esp+0x5C]
                Push(c, c.edx);  // 0008D43C push edx
                CallAt(c, 0x0008D7E0, 0x0008D442);  // 0008D43D call 0x0008D7E0
                c.edi = R32(c.ebp + 0x8u);  // 0008D442 mov edi, [ebp+0x08]
                Push(c, c.eax);  // 0008D445 push eax
                c.eax = c.esp + 0x124u;  // 0008D446 lea eax, [esp+0x124]
                Push(c, c.edi);  // 0008D44D push edi
                Push(c, c.eax);  // 0008D44E push eax
                CallAt(c, 0x0001CAE0, 0x0008D454);  // 0008D44F call 0x0001CAE0
                c.esp = c.esp + 0x18u;  // 0008D454 add esp, 0x18
                Push(c, c.eax);  // 0008D457 push eax
                c.ecx = c.esp + 0x98u;  // 0008D458 lea ecx, [esp+0x98]
                goto loc_0008D4F8;  // 0008D45F jmp 0x0008D4F8
            }
            c.edx = c.esp + 0x190u;  // 0008D464 lea edx, [esp+0x190]
            Push(c, c.edx);  // 0008D46B push edx
            CallAt(c, 0x0008D730, 0x0008D471);  // 0008D46C call 0x0008D730
            c.ecx = R32(c.ebp + 0x20u);  // 0008D471 mov ecx, [ebp+0x20]
            Push(c, c.eax);  // 0008D474 push eax
            c.eax = c.esp + 0xD4u;  // 0008D475 lea eax, [esp+0xD4]
            Push(c, c.eax);  // 0008D47C push eax
            c.esi = 0u - c.esi;  // 0008D47D neg esi
            Push(c, c.esi);  // 0008D47F push esi
            Push(c, c.ecx);  // 0008D480 push ecx
            c.edx = c.esp + 0x20u;  // 0008D481 lea edx, [esp+0x20]
            Push(c, c.edx);  // 0008D485 push edx
            CallAt(c, 0x0008D7E0, 0x0008D48B);  // 0008D486 call 0x0008D7E0
            c.esp = c.esp + 0xCu;  // 0008D48B add esp, 0x0C
            c.ecx = c.eax;  // 0008D48E mov ecx, eax
            CallAt(c, 0x0008D730, 0x0008D495);  // 0008D490 call 0x0008D730
            c.edi = R32(c.ebp + 0x8u);  // 0008D495 mov edi, [ebp+0x08]
            Push(c, c.eax);  // 0008D498 push eax
            c.eax = c.esp + 0x38u;  // 0008D499 lea eax, [esp+0x38]
            Push(c, c.edi);  // 0008D49D push edi
            Push(c, c.eax);  // 0008D49E push eax
            CallAt(c, 0x0001CAE0, 0x0008D4A4);  // 0008D49F call 0x0001CAE0
            c.esp = c.esp + 0xCu;  // 0008D4A4 add esp, 0x0C
            Push(c, c.eax);  // 0008D4A7 push eax
            c.ecx = c.esp + 0x78u;  // 0008D4A8 lea ecx, [esp+0x78]
            goto loc_0008D4F8;  // 0008D4AC jmp 0x0008D4F8
        }
        c.edx = c.esp + 0xB0u;  // 0008D4AE lea edx, [esp+0xB0]
        Push(c, c.edx);  // 0008D4B5 push edx
        CallAt(c, 0x0008D730, 0x0008D4BB);  // 0008D4B6 call 0x0008D730
        c.edi = R32(c.ebp + 0x8u);  // 0008D4BB mov edi, [ebp+0x08]
        Push(c, c.eax);  // 0008D4BE push eax
        c.eax = R32(c.ebp + 0x20u);  // 0008D4BF mov eax, [ebp+0x20]
        Push(c, c.eax);  // 0008D4C2 push eax
        c.ecx = c.esp + 0xF8u;  // 0008D4C3 lea ecx, [esp+0xF8]
        Push(c, c.edi);  // 0008D4CA push edi
        Push(c, c.ecx);  // 0008D4CB push ecx
        CallAt(c, 0x0001CAE0, 0x0008D4D1);  // 0008D4CC call 0x0001CAE0
        c.esp = c.esp + 0xCu;  // 0008D4D1 add esp, 0x0C
        Push(c, c.eax);  // 0008D4D4 push eax
        c.edx = c.esp + 0x138u;  // 0008D4D5 lea edx, [esp+0x138]
        Push(c, c.edx);  // 0008D4DC push edx
        goto loc_0008D4F9;  // 0008D4DD jmp 0x0008D4F9
    }
    c.eax = c.esp + 0x170u;  // 0008D4DF lea eax, [esp+0x170]
    Push(c, c.eax);  // 0008D4E6 push eax
    CallAt(c, 0x0008D730, 0x0008D4EC);  // 0008D4E7 call 0x0008D730
    c.edi = R32(c.ebp + 0x8u);  // 0008D4EC mov edi, [ebp+0x08]
    Push(c, c.eax);  // 0008D4EF push eax
    Push(c, c.edi);  // 0008D4F0 push edi
    c.ecx = c.esp + 0x1B8u;  // 0008D4F1 lea ecx, [esp+0x1B8]
loc_0008D4F8:
    Push(c, c.ecx);  // 0008D4F8 push ecx
loc_0008D4F9:
    CallAt(c, 0x0001CAE0, 0x0008D4FE);  // 0008D4F9 call 0x0001CAE0
    c.esi = c.eax;  // 0008D4FE mov esi, eax
    c.ecx = 0x8u;  // 0008D500 mov ecx, 0x08
    c.esp = c.esp + 0xCu;  // 0008D505 add esp, 0x0C
    x86_rep_movs(c, kernel::g_base, 4);  // 0008D508 rep movsd
loc_0008D50A:
    c.edi = Pop(c);  // 0008D50A pop edi
    c.esi = Pop(c);  // 0008D50B pop esi
    c.esp = c.ebp;  // 0008D50C mov esp, ebp
    c.ebp = Pop(c);  // 0008D50E pop ebp
    return Ret(c);  // 0008D50F ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0007BE30) { decomp::exact::Func_0007BE30(ctx); }
DECOMP_FUNC(0007BE60) { decomp::exact::Func_0007BE60(ctx); }
DECOMP_FUNC(0007BE70) { decomp::exact::Func_0007BE70(ctx); }
DECOMP_FUNC(0007BE80) { decomp::exact::Func_0007BE80(ctx); }
DECOMP_FUNC(0007C260) { decomp::exact::NAL_RleReader_ReadBytes(ctx); }
DECOMP_FUNC(0007C2B0) { decomp::exact::NAL_SignalCounter_DecodeBlock(ctx); }
DECOMP_FUNC(0007C360) { decomp::exact::NAL_RunData_SkipBlock(ctx); }
DECOMP_FUNC(0007C570) { decomp::exact::NAL_SignalCounter_SkipStatic(ctx); }
DECOMP_FUNC(0007C5F0) { decomp::exact::NAL_RLE8Int1_BeginBlock(ctx); }
DECOMP_FUNC(0007C680) { decomp::exact::NAL_RLE8Int1_DecodeFrames(ctx); }
DECOMP_FUNC(0007C7A0) { decomp::exact::NAL_RunData_SkipBlock_0007C7A0(ctx); }
DECOMP_FUNC(0007C8E0) { decomp::exact::NAL_CopyChannelState(ctx); }
DECOMP_FUNC(0007CA40) { decomp::exact::NAL_EntropyFloat1_DecodeFrames(ctx); }
DECOMP_FUNC(0007CF20) { decomp::exact::NAL_EntropyFloat1_DecodeBlock(ctx); }
DECOMP_FUNC(0007D0B0) { decomp::exact::NAL_EntropyFloat1_Evaluate(ctx); }
DECOMP_FUNC(0007D1A0) { decomp::exact::NAL_CopyChannelState_0007D1A0(ctx); }
DECOMP_FUNC(0007D250) { decomp::exact::Func_0007D250(ctx); }
DECOMP_FUNC(0007D3E0) { decomp::exact::NAL_Packed8Float1_DecodeBlock(ctx); }
DECOMP_FUNC(0007D480) { decomp::exact::NAL_Packed8Float1_SkipBlock(ctx); }
DECOMP_FUNC(0007D650) { decomp::exact::AlignAndStep(ctx); }
DECOMP_FUNC(0007D730) { decomp::exact::NAL_BeginBlock(ctx); }
DECOMP_FUNC(0007D9C0) { decomp::exact::NAL_Raw_Evaluate(ctx); }
DECOMP_FUNC(0007DB70) { decomp::exact::NAL_Entropy_BeginBlock(ctx); }
DECOMP_FUNC(0007DC40) { decomp::exact::NAL_EntropyFloat3_DecodeFrames(ctx); }
DECOMP_FUNC(0007E1A0) { decomp::exact::NAL_PackedEntropyFloat3_DecodeFrames(ctx); }
DECOMP_FUNC(0007E290) { decomp::exact::NAL_PackedEntropyFloat_DecodeChannelFrames(ctx); }
DECOMP_FUNC(0007E550) { decomp::exact::NAL_PackedEntropyFloat_DecodeChannelBlock(ctx); }
DECOMP_FUNC(0007E8A0) { decomp::exact::NAL_PackedEntropyFloat_Evaluate(ctx); }
DECOMP_FUNC(0007E9D0) { decomp::exact::NAL_Packed8_DequantizeFloat3(ctx); }
DECOMP_FUNC(0007EA70) { decomp::exact::NAL_Entropy_BeginBlock_0007EA70(ctx); }
DECOMP_FUNC(0007EB40) { decomp::exact::NAL_Entropy_InitReaders(ctx); }
DECOMP_FUNC(0007ECD0) { decomp::exact::NAL_PackedEntropyFloat_DecodeChannelFrames_0007ECD0(ctx); }
DECOMP_FUNC(0007F310) { decomp::exact::NAL_PackedEntropyFloat_Evaluate_0007F310(ctx); }
DECOMP_FUNC(0007F440) { decomp::exact::NAL_Packed8_DequantizeFloat3_0007F440(ctx); }
DECOMP_FUNC(0007F550) { decomp::exact::NAL_BeginBlock_0007F550(ctx); }
DECOMP_FUNC(0007F9A0) { decomp::exact::NAL_Entropy_BeginBlock_0007F9A0(ctx); }
DECOMP_FUNC(0007FA70) { decomp::exact::NAL_EntropyFloat3_DecodeFrames_0007FA70(ctx); }
DECOMP_FUNC(0007FCB0) { decomp::exact::NAL_EntropyFloat3_DecodeChannelBlock(ctx); }
DECOMP_FUNC(0007FE20) { decomp::exact::NAL_EntropyStreams4_SkipBlock(ctx); }
DECOMP_FUNC(00080140) { decomp::exact::NAL_PackedEntropyFloat3_DecodeFrames_00080140(ctx); }
DECOMP_FUNC(00080230) { decomp::exact::NAL_PackedEntropyFloat_DecodeChannelFrames_00080230(ctx); }
DECOMP_FUNC(00080590) { decomp::exact::NAL_PackedEntropyFloat_DecodeChannelBlock_00080590(ctx); }
DECOMP_FUNC(00080910) { decomp::exact::NAL_EntropyStreams4_SkipBlock_00080910(ctx); }
DECOMP_FUNC(000809D0) { decomp::exact::NAL_SkipPrefixedStreams4(ctx); }
DECOMP_FUNC(00080A00) { decomp::exact::NAL_PackedEntropyFloat_Evaluate_00080A00(ctx); }
DECOMP_FUNC(00080B30) { decomp::exact::NAL_Packed8_DequantizeFloat4(ctx); }
DECOMP_FUNC(00080BE0) { decomp::exact::NAL_Float4_AddTo(ctx); }
DECOMP_FUNC(00080C60) { decomp::exact::SkipStaticAB(ctx); }
DECOMP_FUNC(00080CB0) { decomp::exact::NAL_CopyChannelState_00080CB0(ctx); }
DECOMP_FUNC(00080D60) { decomp::exact::NAL_Entropy_InitReaders_00080D60(ctx); }
DECOMP_FUNC(00014730) { decomp::exact::EntBits_IterBegin(ctx); }
DECOMP_FUNC(00014CA0) { decomp::exact::EntBits_Complement(ctx); }
DECOMP_FUNC(000843C0) { decomp::exact::NAL_QuatReader_Init(ctx); }
DECOMP_FUNC(00084970) { decomp::exact::NAL_QuatReader_DecodeFloatFrames(ctx); }
DECOMP_FUNC(00084E10) { decomp::exact::NAL_PackedQuat_DecodeBlock(ctx); }
DECOMP_FUNC(00085480) { decomp::exact::NAL_EntropyPosOri_DecodeChannelBlock(ctx); }
DECOMP_FUNC(00085930) { decomp::exact::NAL_Entropy_DecodeBlock(ctx); }
DECOMP_FUNC(00086280) { decomp::exact::NAL_QuatReader_DecodeFixedFrames(ctx); }
DECOMP_FUNC(000866E0) { decomp::exact::Quat_ToShort4(ctx); }
DECOMP_FUNC(00086730) { decomp::exact::NAL_PackedQuat_DecodeBlock_00086730(ctx); }
DECOMP_FUNC(0008BAB0) { decomp::exact::NAL_Float_Blend(ctx); }
DECOMP_FUNC(0008BD80) { decomp::exact::NAL_Float_BlendWeighted(ctx); }
DECOMP_FUNC(0008C8E0) { decomp::exact::NAL_Quat_Blend(ctx); }
DECOMP_FUNC(0008C950) { decomp::exact::NAL_Quat_Blend_0008C950(ctx); }
DECOMP_FUNC(0008C9E0) { decomp::exact::NAL_PosOri_Blend(ctx); }
DECOMP_FUNC(0008CB10) { decomp::exact::NAL_PosOri_Blend_0008CB10(ctx); }
DECOMP_FUNC(0008D3F0) { decomp::exact::NAL_Trajectory_AccumulateRoot(ctx); }
