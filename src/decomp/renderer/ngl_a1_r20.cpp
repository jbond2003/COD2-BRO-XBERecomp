// renderer / ngl, agent 1 round 20: the sky vertex iterator, the screenshot sequence step, the frame end and present, the file test, the gamma ramp and the vertex and mesh buffer copies, drafted by tools/decomp/draft.py and reviewed line by line against the
// game's listing (each line keeps the instruction it comes from): the same registers, pushes and return addresses
// as the game. Named from their callees and data.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// cdSkyVertexList_NewIter (000553D0): (ecx the list; out, ret 4) an iterator record on the stack (the vtable 0x7B7A6C, the list, index 0) cloned through that vtable's +4 (cdSkyVertexIter_Clone, called from 0x7B7A70); the clone written to out; returns out
void cdSkyVertexList_NewIter(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 000553D0 sub esp, 0x0C
    W32(c.esp + 0x4u, c.ecx);  // 000553D3 mov [esp+0x04], ecx
    c.ecx = c.esp;  // 000553D7 lea ecx, [esp]
    W32(c.esp + 0x8u, 0x0u);  // 000553DA mov dword ptr [esp+0x08], 0x00
    W32(c.esp, 0x7B7A6Cu);  // 000553E2 mov dword ptr [esp], 0x7B7A6C
    CallAt(c, R32(0x7B7A70u), 0x000553EF);  // 000553E9 call [0x007B7A70]
    c.ecx = R32(c.esp + 0x10u);  // 000553EF mov ecx, [esp+0x10]
    W32(c.ecx, c.eax);  // 000553F3 mov [ecx], eax
    c.eax = c.ecx;  // 000553F5 mov eax, ecx
    c.esp = c.esp + 0xCu;  // 000553F7 add esp, 0x0C
    return Ret(c, 0x4);  // 000553FA ret 0x04
}

// nglScreenshotSeq_Step (0005E960): one frame of a screenshot sequence: the file name made from the sequence counters (0x9025E4, 0x9025D8, 0x9025DC, the frame 0x9025D4 split by 0x9025D8; sprintf with 0x7BC674) and the screen saved (nglSaveScreenshot); when the frame reaches the count (0x9025D0) the sequence number is raised, the four buffers (0x902598, 0x90258C, 0x902594, 0x902590) freed (Mem_AlignedFree) and 0 returned; otherwise the running flag 0x9025E0
void nglScreenshotSeq_Step(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x9025D8u);  // 0005E960 mov ecx, [0x009025D8]
    c.eax = R32(0x9025D4u);  // 0005E966 mov eax, [0x009025D4]
    c.edx = 0u;  // 0005E96B xor edx, edx
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.ecx; if (!d) x86_trap(c, 0x5E96D, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0x5E96D, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0005E96D div ecx
    c.esp = c.esp - 0x40u;  // 0005E96F sub esp, 0x40
    Push(c, c.edx);  // 0005E972 push edx
    Push(c, c.eax);  // 0005E973 push eax
    c.eax = R32(0x9025DCu);  // 0005E974 mov eax, [0x009025DC]
    Push(c, c.eax);  // 0005E979 push eax
    Push(c, c.ecx);  // 0005E97A push ecx
    c.ecx = R32(0x9025E4u);  // 0005E97B mov ecx, [0x009025E4]
    Push(c, c.ecx);  // 0005E981 push ecx
    c.edx = c.esp + 0x14u;  // 0005E982 lea edx, [esp+0x14]
    Push(c, 0x7BC674u);  // 0005E986 push 0x7BC674
    Push(c, c.edx);  // 0005E98B push edx
    CallAt(c, 0x001EE901, 0x0005E991);  // 0005E98C call 0x001EE901
    c.eax = c.esp + 0x1Cu;  // 0005E991 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0005E995 push eax
    CallAt(c, 0x000634D0, 0x0005E99B);  // 0005E996 call 0x000634D0
    c.eax = R32(0x9025D4u);  // 0005E99B mov eax, [0x009025D4]
    c.ecx = R32(0x9025D0u);  // 0005E9A0 mov ecx, [0x009025D0]
    c.esp = c.esp + 0x20u;  // 0005E9A6 add esp, 0x20
    c.eax = c.eax + 1u;  // 0005E9A9 inc eax
    ua = c.eax; ub = c.ecx;
    W32(0x9025D4u, c.eax);  // 0005E9AC mov [0x009025D4], eax
    if (ua == ub) {  // 0005E9B1 jnz 0x0005E9FB
        c.eax = R32(0x9025E4u);  // 0005E9B3 mov eax, [0x009025E4]
        c.ecx = R32(0x902598u);  // 0005E9B8 mov ecx, [0x00902598]
        c.eax = c.eax + 1u;  // 0005E9BE inc eax
        Push(c, c.ecx);  // 0005E9BF push ecx
        W32(0x9025E4u, c.eax);  // 0005E9C0 mov [0x009025E4], eax
        CallAt(c, 0x000939B0, 0x0005E9CA);  // 0005E9C5 call 0x000939B0
        c.edx = R32(0x90258Cu);  // 0005E9CA mov edx, [0x0090258C]
        Push(c, c.edx);  // 0005E9D0 push edx
        CallAt(c, 0x000939B0, 0x0005E9D6);  // 0005E9D1 call 0x000939B0
        c.eax = R32(0x902594u);  // 0005E9D6 mov eax, [0x00902594]
        Push(c, c.eax);  // 0005E9DB push eax
        CallAt(c, 0x000939B0, 0x0005E9E1);  // 0005E9DC call 0x000939B0
        c.ecx = R32(0x902590u);  // 0005E9E1 mov ecx, [0x00902590]
        Push(c, c.ecx);  // 0005E9E7 push ecx
        CallAt(c, 0x000939B0, 0x0005E9ED);  // 0005E9E8 call 0x000939B0
        c.esp = c.esp + 0x10u;  // 0005E9ED add esp, 0x10
        SetLow8(c.eax, 0u);  // 0005E9F0 xor al, al
        W8(0x9025E0u, uint8_t((c.eax & 0xFF)));  // 0005E9F2 mov byte ptr [0x009025E0], al
        c.esp = c.esp + 0x40u;  // 0005E9F7 add esp, 0x40
        return Ret(c);  // 0005E9FA ret
    }
    SetLow8(c.eax, uint32_t(R8(0x9025E0u)));  // 0005E9FB mov al, byte ptr [0x009025E0]
    c.esp = c.esp + 0x40u;  // 0005EA00 add esp, 0x40
    return Ret(c);  // 0005EA03 ret
}

// nglWaitVBlankFlag (00064320): spins while the flag 0x90288C is set
void nglWaitVBlankFlag(X86Context& c) {
loc_00064320:
    SetLow8(c.eax, uint32_t(R8(0x90288Cu)));  // 00064320 mov al, byte ptr [0x0090288C]
    if ((c.eax & 0xFF) != 0) goto loc_00064320;  // 00064327 jnz 0x00064320
    return Ret(c);  // 00064329 ret
}

// nglPresent (00064450): D3DDevice_Swap with 0; returns 0
void nglPresent(X86Context& c) {
    Push(c, 0x0u);  // 00064450 push 0x00
    CallAt(c, 0x003EABE0, 0x00064457);  // 00064452 call 0x003EABE0
    c.eax = 0u;  // 00064457 xor eax, eax
    return Ret(c);  // 00064459 ret
}

// nglFileExists (00064510): (the path) opened for reading (CreateFileA: GENERIC_READ, share read, OPEN_EXISTING, 0x8000080): when that works the handle is closed (CloseHandle) and al 1, else al 0
void nglFileExists(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00064510 mov eax, [esp+0x04]
    Push(c, 0x0u);  // 00064514 push 0x00
    Push(c, 0x8000080u);  // 00064516 push 0x8000080
    Push(c, 0x3u);  // 0006451B push 0x03
    Push(c, 0x0u);  // 0006451D push 0x00
    Push(c, 0x1u);  // 0006451F push 0x01
    Push(c, 0x80000000u);  // 00064521 push 0x80000000
    Push(c, c.eax);  // 00064526 push eax
    CallAt(c, 0x001E7D56, 0x0006452C);  // 00064527 call 0x001E7D56
    if (c.eax == 0xFFFFFFFFu) {  // 0006452F jnz 0x00064534
        SetLow8(c.eax, 0u);  // 00064531 xor al, al
        return Ret(c);  // 00064533 ret
    }
    Push(c, c.eax);  // 00064534 push eax
    CallAt(c, 0x001E7B0B, 0x0006453A);  // 00064535 call 0x001E7B0B
    SetLow8(c.eax, 0x1u);  // 0006453A mov al, 0x01
    return Ret(c);  // 0006453C ret
}

// nglSetGammaRamp (00064540): (the ramp) D3DDevice_SetGammaRamp with 0 and the ramp when it is not 0
void nglSetGammaRamp(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00064540 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 00064546 jz 0x00064550
        Push(c, c.eax);  // 00064548 push eax
        Push(c, 0x0u);  // 00064549 push 0x00
        CallAt(c, 0x003E5770, 0x00064550);  // 0006454B call 0x003E5770
    }
    return Ret(c);  // 00064550 ret
}

// nglEndFrame (000649A0): spins while 0x90288C is set, presents (D3DDevice_Swap with 0), restores the render states (nglRestoreRenderStates on 0x902F08) unless the mode 0x8A3518 is 0x11, raises the frame count 0x9028E0 and, with the argument set, waits for the frame interval (nglWaitFrameInterval, jumped to)
void nglEndFrame(X86Context& c) {
    uint32_t ua = 0;
loc_000649A0:
    SetLow8(c.eax, uint32_t(R8(0x90288Cu)));  // 000649A0 mov al, byte ptr [0x0090288C]
    if ((c.eax & 0xFF) != 0) goto loc_000649A0;  // 000649A7 jnz 0x000649A0
    Push(c, 0x0u);  // 000649A9 push 0x00
    CallAt(c, 0x003EABE0, 0x000649B0);  // 000649AB call 0x003EABE0
    if (R32(0x8A3518u) != 0x11u) {  // 000649B7 jz 0x000649C3
        c.ecx = 0x902F08u;  // 000649B9 mov ecx, 0x902F08
        CallAt(c, 0x00075D90, 0x000649C3);  // 000649BE call 0x00075D90
    }
    c.ecx = R32(0x9028E0u);  // 000649C3 mov ecx, [0x009028E0]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 000649C9 mov al, byte ptr [esp+0x04]
    c.ecx = c.ecx + 1u;  // 000649CD inc ecx
    ua = (c.eax & 0xFF);
    W32(0x9028E0u, c.ecx);  // 000649D0 mov [0x009028E0], ecx
    if (ua != 0) {  // 000649D6 jz 0x000649DD
        return Jump(c, 0x00064370);  // 000649D8 jmp 0x00064370
    }
    return Ret(c);  // 000649DD ret
}

// nglVertexBuffer_Write (00066970): (ecx the buffer object; source, size, offset, ret 0xC) its vertex buffer (+8) locked (D3DVertexBuffer_Lock2 with 0x20) and size bytes copied from the source to the offset
void nglVertexBuffer_Write(X86Context& c) {
    c.ecx = R32(c.ecx + 0x8u);  // 00066970 mov ecx, [ecx+0x08]
    Push(c, c.esi);  // 00066973 push esi
    Push(c, c.edi);  // 00066974 push edi
    Push(c, 0x20u);  // 00066975 push 0x20
    Push(c, c.ecx);  // 00066977 push ecx
    CallAt(c, 0x003EBB30, 0x0006697D);  // 00066978 call 0x003EBB30
    c.esi = R32(c.esp + 0x14u);  // 0006697D mov esi, [esp+0x14]
    c.ecx = R32(c.esp + 0x10u);  // 00066981 mov ecx, [esp+0x10]
    c.eax = c.eax + c.esi;  // 00066985 add eax, esi
    c.esi = R32(c.esp + 0xCu);  // 00066987 mov esi, [esp+0x0C]
    c.edi = c.eax;  // 0006698B mov edi, eax
    c.eax = c.ecx;  // 0006698D mov eax, ecx
    c.ecx = c.ecx >> 2u;  // 0006698F shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 00066992 rep movsd
    c.ecx = c.eax;  // 00066994 mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 00066996 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 00066999 rep movsb
    c.edi = Pop(c);  // 0006699B pop edi
    c.esi = Pop(c);  // 0006699C pop esi
    return Ret(c, 0xC);  // 0006699D ret 0x0C
}

// nglMeshSection_CopyBuffers (000671A0): (the target mesh, a, the source mesh, b) the source section's (+0xC [b] +4) vertex data copied into the target section's (+0xC [a] +4) (nglLockVertexBuffer on +0x44, the size +0x48; unlocked after) and its index data likewise (nglIndexBuffer_Lock on +0x30, twice the count +0x2C bytes; unlocked after, the last jumped to)
void nglMeshSection_CopyBuffers(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 000671A0 mov eax, [esp+0x0C]
    c.ecx = R32(c.eax + 0xCu);  // 000671A4 mov ecx, [eax+0x0C]
    c.edx = R32(c.esp + 0x10u);  // 000671A7 mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0x4u);  // 000671AB mov eax, [esp+0x04]
    Push(c, c.ebx);  // 000671AF push ebx
    c.ebx = R32(c.ecx + c.edx * 8 + 0x4u);  // 000671B0 mov ebx, [ecx+edx*8+0x04]
    c.ecx = R32(c.eax + 0xCu);  // 000671B4 mov ecx, [eax+0x0C]
    c.edx = R32(c.esp + 0xCu);  // 000671B7 mov edx, [esp+0x0C]
    Push(c, c.ebp);  // 000671BB push ebp
    c.ebp = R32(c.ecx + c.edx * 8 + 0x4u);  // 000671BC mov ebp, [ecx+edx*8+0x04]
    Push(c, c.esi);  // 000671C0 push esi
    Push(c, c.edi);  // 000671C1 push edi
    Push(c, 0x0u);  // 000671C2 push 0x00
    c.ecx = c.ebx + 0x44u;  // 000671C4 lea ecx, [ebx+0x44]
    Push(c, 0x0u);  // 000671C7 push 0x00
    CallAt(c, 0x00066940, 0x000671CE);  // 000671C9 call 0x00066940
    Push(c, 0x0u);  // 000671CE push 0x00
    c.ecx = c.ebp + 0x44u;  // 000671D0 lea ecx, [ebp+0x44]
    Push(c, 0x0u);  // 000671D3 push 0x00
    c.esi = c.eax;  // 000671D5 mov esi, eax
    CallAt(c, 0x00066940, 0x000671DC);  // 000671D7 call 0x00066940
    c.ecx = R32(c.ebx + 0x48u);  // 000671DC mov ecx, [ebx+0x48]
    c.edi = c.eax;  // 000671DF mov edi, eax
    c.eax = c.ecx;  // 000671E1 mov eax, ecx
    c.ecx = c.ecx >> 2u;  // 000671E3 shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 000671E6 rep movsd
    c.ecx = c.eax;  // 000671E8 mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 000671EA and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 000671ED rep movsb
    c.ecx = c.ebx + 0x44u;  // 000671EF lea ecx, [ebx+0x44]
    CallAt(c, 0x00066960, 0x000671F7);  // 000671F2 call 0x00066960
    c.ecx = c.ebp + 0x44u;  // 000671F7 lea ecx, [ebp+0x44]
    CallAt(c, 0x00066960, 0x000671FF);  // 000671FA call 0x00066960
    Push(c, 0x0u);  // 000671FF push 0x00
    c.ecx = c.ebx + 0x30u;  // 00067201 lea ecx, [ebx+0x30]
    Push(c, 0x0u);  // 00067204 push 0x00
    W32(c.esp + 0x24u, c.ecx);  // 00067206 mov [esp+0x24], ecx
    CallAt(c, 0x0007A400, 0x0006720F);  // 0006720A call 0x0007A400
    Push(c, 0x0u);  // 0006720F push 0x00
    c.ebp = c.ebp + 0x30u;  // 00067211 add ebp, 0x30
    Push(c, 0x0u);  // 00067214 push 0x00
    c.ecx = c.ebp;  // 00067216 mov ecx, ebp
    c.esi = c.eax;  // 00067218 mov esi, eax
    CallAt(c, 0x0007A400, 0x0006721F);  // 0006721A call 0x0007A400
    c.ecx = R32(c.ebx + 0x2Cu);  // 0006721F mov ecx, [ebx+0x2C]
    c.ecx = c.ecx << 1u;  // 00067222 shl ecx, 0x01
    c.edx = c.ecx;  // 00067224 mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 00067226 shr ecx, 0x02
    c.edi = c.eax;  // 00067229 mov edi, eax
    x86_rep_movs(c, kernel::g_base, 4);  // 0006722B rep movsd
    c.ecx = c.edx;  // 0006722D mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 0006722F and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 00067232 rep movsb
    c.ecx = R32(c.esp + 0x1Cu);  // 00067234 mov ecx, [esp+0x1C]
    CallAt(c, 0x0007A410, 0x0006723D);  // 00067238 call 0x0007A410
    c.edi = Pop(c);  // 0006723D pop edi
    c.esi = Pop(c);  // 0006723E pop esi
    c.ecx = c.ebp;  // 0006723F mov ecx, ebp
    c.ebp = Pop(c);  // 00067241 pop ebp
    c.ebx = Pop(c);  // 00067242 pop ebx
    return Jump(c, 0x0007A410);  // 00067243 jmp 0x0007A410
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(000553D0) { decomp::cdSkyVertexList_NewIter(ctx); }
DECOMP_FUNC(0005E960) { decomp::nglScreenshotSeq_Step(ctx); }
DECOMP_FUNC(00064320) { decomp::nglWaitVBlankFlag(ctx); }
DECOMP_FUNC(00064450) { decomp::nglPresent(ctx); }
DECOMP_FUNC(00064510) { decomp::nglFileExists(ctx); }
DECOMP_FUNC(00064540) { decomp::nglSetGammaRamp(ctx); }
DECOMP_FUNC(000649A0) { decomp::nglEndFrame(ctx); }
DECOMP_FUNC(00066970) { decomp::nglVertexBuffer_Write(ctx); }
DECOMP_FUNC(000671A0) { decomp::nglMeshSection_CopyBuffers(ctx); }
