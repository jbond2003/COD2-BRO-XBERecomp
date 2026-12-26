// ui/movie: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Movie_Dtor (000CE1C0)
// a movie destroyed: its vtable back, its block freed, its audio stream stopped if it still plays (status bit 1),
// then the base destroyed. The status goes into the game's own stack word (the ecx it pushed)
void Movie_Dtor(X86Context& c) {
    Push(c, c.ecx);  // 000CE1C0 push ecx
    Push(c, c.esi);  // 000CE1C1 push esi
    c.esi = c.ecx;  // 000CE1C2 mov esi, ecx
    c.eax = R32(c.esi + 0x154u);  // 000CE1C4 mov eax, [esi+0x154]
    Push(c, c.eax);  // 000CE1CA push eax
    W32(c.esi, 0x7CF390u);  // 000CE1CB mov dword ptr [esi], 0x7CF390
    CallAt(c, 0x000939B0, 0x000CE1D6);  // 000CE1D1 call 0x000939B0
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x148u)));  // 000CE1D6 mov al, byte ptr [esi+0x148]
    c.esp = c.esp + 0x4u;  // 000CE1DC add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_000CE206;  // 000CE1E1 jz 0x000CE206
    c.edx = R32(0x920850u);  // 000CE1E3 mov edx, [0x00920850]
    c.ecx = c.esp + 0x4u;  // 000CE1E9 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 000CE1ED push ecx
    Push(c, c.edx);  // 000CE1EE push edx
    CallAt(c, 0x003C77EF, 0x000CE1F4);  // 000CE1EF call 0x003C77EF
    if ((uint32_t(R8(c.esp + 0x4u)) & 0x1u) == 0) goto loc_000CE206;  // 000CE1F9 jz 0x000CE206
    c.eax = R32(0x920850u);  // 000CE1FB mov eax, [0x00920850]
    Push(c, c.eax);  // 000CE200 push eax
    CallAt(c, 0x003C7777, 0x000CE206);  // 000CE201 call 0x003C7777
loc_000CE206:
    c.ecx = c.esi;  // 000CE206 mov ecx, esi
    CallAt(c, 0x000CF360, 0x000CE20D);  // 000CE208 call 0x000CF360
    c.esi = Pop(c);  // 000CE20D pop esi
    c.ecx = Pop(c);  // 000CE20E pop ecx
    return Ret(c);  // 000CE20F ret
}

// Movie_FreeResources (000CF010)
// what a movie owns freed (each by its bit of +0x6c, the bits shifted down as it goes): the end-of-frame callback
// cleared, the textures +0x34 and +0x30 released, the blocks +0x1c, the four frame buffers and +0x18 freed; nothing
// owned after. Returns +0x54
void Movie_FreeResources(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 000CF010 push esi
    Push(c, 0x0u);  // 000CF011 push 0x00
    Push(c, 0x0u);  // 000CF013 push 0x00
    c.esi = c.ecx;  // 000CF015 mov esi, ecx
    CallAt(c, 0x0005E670, 0x000CF01C);  // 000CF017 call 0x0005E670
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x6Cu)));  // 000CF01C mov al, byte ptr [esi+0x6C]
    c.esp = c.esp + 0x8u;  // 000CF01F add esp, 0x08
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 000CF024 jz 0x000CF032
        c.eax = R32(c.esi + 0x34u);  // 000CF026 mov eax, [esi+0x34]
        Push(c, c.eax);  // 000CF029 push eax
        CallAt(c, 0x00063630, 0x000CF02F);  // 000CF02A call 0x00063630
        c.esp = c.esp + 0x4u;  // 000CF02F add esp, 0x04
    }
    c.ecx = R32(c.esi + 0x6Cu);  // 000CF032 mov ecx, [esi+0x6C]
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 000CF035 sar ecx, 0x01
    SetLow8(c.eax, (c.ecx & 0xFF));  // 000CF037 mov al, cl
    ua = (c.eax & 0xFF); ub = 0x1u;
    W32(c.esi + 0x6Cu, c.ecx);  // 000CF03B mov [esi+0x6C], ecx
    if ((ua & ub) != 0) {  // 000CF03E jz 0x000CF04C
        c.ecx = R32(c.esi + 0x30u);  // 000CF040 mov ecx, [esi+0x30]
        Push(c, c.ecx);  // 000CF043 push ecx
        CallAt(c, 0x00063630, 0x000CF049);  // 000CF044 call 0x00063630
        c.esp = c.esp + 0x4u;  // 000CF049 add esp, 0x04
    }
    c.ecx = R32(c.esi + 0x6Cu);  // 000CF04C mov ecx, [esi+0x6C]
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 000CF04F sar ecx, 0x01
    SetLow8(c.eax, (c.ecx & 0xFF));  // 000CF051 mov al, cl
    ua = (c.eax & 0xFF); ub = 0x1u;
    W32(c.esi + 0x6Cu, c.ecx);  // 000CF055 mov [esi+0x6C], ecx
    if ((ua & ub) != 0) {  // 000CF058 jz 0x000CF066
        c.edx = R32(c.esi + 0x1Cu);  // 000CF05A mov edx, [esi+0x1C]
        Push(c, c.edx);  // 000CF05D push edx
        CallAt(c, 0x000939B0, 0x000CF063);  // 000CF05E call 0x000939B0
        c.esp = c.esp + 0x4u;  // 000CF063 add esp, 0x04
    }
    c.ecx = R32(c.esi + 0x6Cu);  // 000CF066 mov ecx, [esi+0x6C]
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 000CF069 sar ecx, 0x01
    SetLow8(c.eax, (c.ecx & 0xFF));  // 000CF06B mov al, cl
    ua = (c.eax & 0xFF); ub = 0x1u;
    W32(c.esi + 0x6Cu, c.ecx);  // 000CF06F mov [esi+0x6C], ecx
    if ((ua & ub) == 0) goto loc_000CF093;  // 000CF072 jz 0x000CF093
    Push(c, c.ebx);  // 000CF074 push ebx
    Push(c, c.edi);  // 000CF075 push edi
    c.edi = c.esi + 0x20u;  // 000CF076 lea edi, [esi+0x20]
    c.ebx = 0x4u;  // 000CF079 mov ebx, 0x04
    // 000CF07E mov edi, edi (filler)
loc_000CF080:
    c.eax = R32(c.edi);  // 000CF080 mov eax, [edi]
    Push(c, c.eax);  // 000CF082 push eax
    CallAt(c, 0x000939B0, 0x000CF088);  // 000CF083 call 0x000939B0
    c.esp = c.esp + 0x4u;  // 000CF088 add esp, 0x04
    c.edi = c.edi + 0x4u;  // 000CF08B add edi, 0x04
    c.ebx = c.ebx - 1u;  // 000CF08E dec ebx
    if (c.ebx != 0) goto loc_000CF080;  // 000CF08F jnz 0x000CF080
    c.edi = Pop(c);  // 000CF091 pop edi
    c.ebx = Pop(c);  // 000CF092 pop ebx
loc_000CF093:
    c.ecx = R32(c.esi + 0x6Cu);  // 000CF093 mov ecx, [esi+0x6C]
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 000CF096 sar ecx, 0x01
    SetLow8(c.eax, (c.ecx & 0xFF));  // 000CF098 mov al, cl
    ua = (c.eax & 0xFF); ub = 0x1u;
    W32(c.esi + 0x6Cu, c.ecx);  // 000CF09C mov [esi+0x6C], ecx
    if ((ua & ub) != 0) {  // 000CF09F jz 0x000CF0AD
        c.ecx = R32(c.esi + 0x18u);  // 000CF0A1 mov ecx, [esi+0x18]
        Push(c, c.ecx);  // 000CF0A4 push ecx
        CallAt(c, 0x000939B0, 0x000CF0AA);  // 000CF0A5 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 000CF0AA add esp, 0x04
    }
    c.eax = R32(c.esi + 0x54u);  // 000CF0AD mov eax, [esi+0x54]
    W32(c.esi + 0x6Cu, 0x0u);  // 000CF0B0 mov dword ptr [esi+0x6C], 0x00
    c.esi = Pop(c);  // 000CF0B7 pop esi
    return Ret(c);  // 000CF0B8 ret
}

// Movie_SetState (000CF0C0)
// the state on the stack (ret 4)
void Movie_SetState(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000CF0C0 mov eax, [esp+0x04]
    W32(c.ecx + 0x44u, c.eax);  // 000CF0C4 mov [ecx+0x44], eax
    return Ret(c, 0x4);  // 000CF0C7 ret 0x04
}

// Movie_GetState (000CF0D0)
// the movie's state, frame count and frame index
void Movie_GetState(X86Context& c) {
    c.eax = R32(c.ecx + 0x44u);  // 000CF0D0 mov eax, [ecx+0x44]
    return Ret(c);  // 000CF0D3 ret
}

// Movie_GetFrameCount (000CF0E0)
void Movie_GetFrameCount(X86Context& c) {
    c.eax = R32(c.ecx + 0x3Cu);  // 000CF0E0 mov eax, [ecx+0x3C]
    return Ret(c);  // 000CF0E3 ret
}

// Movie_GetFrameIndex (000CF0F0)
void Movie_GetFrameIndex(X86Context& c) {
    c.eax = R32(c.ecx + 0x40u);  // 000CF0F0 mov eax, [ecx+0x40]
    return Ret(c);  // 000CF0F3 ret
}

// Func_000CF110 (000CF110)
// a base movie decodes no frame: -1
void Func_000CF110(X86Context& c) {
    c.eax = c.eax | 0xFFFFFFFFu;  // 000CF110 or eax, 0xFFFFFFFF
    return Ret(c);  // 000CF113 ret
}

// Movie_SetDropLateFrames (000CF120)
// whether late frames are dropped (one byte for every movie)
void Movie_SetDropLateFrames(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 000CF120 mov al, byte ptr [esp+0x04]
    W8(0x920859u, uint8_t((c.eax & 0xFF)));  // 000CF124 mov byte ptr [0x00920859], al
    return Ret(c);  // 000CF129 ret
}

// Movie_SetAudioTrack (000CF130)
// the audio track; 0
void Movie_SetAudioTrack(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000CF130 mov eax, [esp+0x04]
    W32(c.ecx + 0x48u, c.eax);  // 000CF134 mov [ecx+0x48], eax
    c.eax = 0u;  // 000CF137 xor eax, eax
    return Ret(c, 0x4);  // 000CF139 ret 0x04
}

// Movie_HasPendingReads (000CF140)
// whether any of the four reads is still in flight; al 1 if so, eax's upper bytes as given
void Movie_HasPendingReads(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 000CF140 push esi
    c.esi = R32(c.ecx + 0x58u);  // 000CF141 mov esi, [ecx+0x58]
    c.edx = c.edx | 0xFFFFFFFFu;  // 000CF144 or edx, 0xFFFFFFFF
    SetLow8(c.eax, 0u);  // 000CF147 xor al, al
    if (c.esi != c.edx) {  // 000CF14B jz 0x000CF14F
        SetLow8(c.eax, 0x1u);  // 000CF14D mov al, 0x01
    }
    if (R32(c.ecx + 0x5Cu) != c.edx) {  // 000CF152 jz 0x000CF156
        SetLow8(c.eax, 0x1u);  // 000CF154 mov al, 0x01
    }
    if (R32(c.ecx + 0x60u) != c.edx) {  // 000CF159 jz 0x000CF15D
        SetLow8(c.eax, 0x1u);  // 000CF15B mov al, 0x01
    }
    ua = R32(c.ecx + 0x64u); ub = c.edx;
    c.esi = Pop(c);  // 000CF160 pop esi
    if (ua != ub) {  // 000CF161 jz 0x000CF165
        SetLow8(c.eax, 0x1u);  // 000CF163 mov al, 0x01
    }
    return Ret(c);  // 000CF165 ret
}

// MovieBase_Reset (000CF170)
// a base movie reset: buffers 0xf, both frame pointers at the first buffer, index, time and counters 0, the next read
// buffer 3, no reads in flight and no buffer filled (xmm0 left zero, as the game's code leaves it)
void MovieBase_Reset(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 000CF170 xorps xmm0, xmm0
    c.eax = 0xFu;  // 000CF173 mov eax, 0x0F
    W32(c.ecx + 0x8Cu, c.eax);  // 000CF178 mov [ecx+0x8C], eax
    W32(c.ecx + 0x90u, c.eax);  // 000CF17E mov [ecx+0x90], eax
    c.eax = R32(c.ecx + 0x20u);  // 000CF184 mov eax, [ecx+0x20]
    Push(c, c.ebx);  // 000CF187 push ebx
    c.ebx = 0u;  // 000CF188 xor ebx, ebx
    W32(c.ecx + 0x140u, c.eax);  // 000CF18A mov [ecx+0x140], eax
    W32(c.ecx + 0x144u, c.eax);  // 000CF190 mov [ecx+0x144], eax
    W32(c.ecx + 0x40u, c.ebx);  // 000CF196 mov [ecx+0x40], ebx
    W32(c.ecx + 0x4Cu, c.xmm[0].u[0]);  // 000CF199 movss [ecx+0x4C], xmm0
    W32(c.ecx + 0x38u, c.ebx);  // 000CF19E mov [ecx+0x38], ebx
    W32(c.ecx + 0x80u, c.ebx);  // 000CF1A1 mov [ecx+0x80], ebx
    W32(c.ecx + 0x84u, 0x3u);  // 000CF1A7 mov dword ptr [ecx+0x84], 0x03
    W32(c.ecx + 0x88u, c.ebx);  // 000CF1B1 mov [ecx+0x88], ebx
    W32(c.ecx + 0x94u, c.ebx);  // 000CF1B7 mov [ecx+0x94], ebx
    W32(c.ecx + 0x7Cu, c.ebx);  // 000CF1BD mov [ecx+0x7C], ebx
    c.eax = 0u;  // 000CF1C0 xor eax, eax
    c.edx = c.ecx + 0x58u;  // 000CF1C2 lea edx, [ecx+0x58]
loc_000CF1C5:
    W32(c.edx, 0xFFFFFFFFu);  // 000CF1C5 mov dword ptr [edx], 0xFFFFFFFF
    W8(c.ecx + c.eax * 1 + 0x68u, uint8_t((c.ebx & 0xFF)));  // 000CF1CB mov byte ptr [ecx+eax*1+0x68], bl
    c.eax = c.eax + 1u;  // 000CF1CF inc eax
    c.edx = c.edx + 0x4u;  // 000CF1D0 add edx, 0x04
    if (int32_t(c.eax) < int32_t(0x4u)) goto loc_000CF1C5;  // 000CF1D6 jl 0x000CF1C5
    c.ebx = Pop(c);  // 000CF1D8 pop ebx
    return Ret(c);  // 000CF1D9 ret
}

// MovieBase_Construct (000CF310)
// a base movie made: its vtable, no blocks, buffers or textures, nothing owned, then reset. Returns the movie
void MovieBase_Construct(X86Context& c) {
    c.eax = 0u;  // 000CF310 xor eax, eax
    Push(c, c.esi);  // 000CF312 push esi
    W32(c.ecx, 0x7CF600u);  // 000CF313 mov dword ptr [ecx], 0x7CF600
    W32(c.ecx + 0x18u, c.eax);  // 000CF319 mov [ecx+0x18], eax
    c.edx = 0u;  // 000CF31C xor edx, edx
    c.esi = c.ecx + 0x20u;  // 000CF31E lea esi, [ecx+0x20]
    W32(c.esi, c.edx);  // 000CF321 mov [esi], edx
    W32(c.esi + 0x4u, c.edx);  // 000CF323 mov [esi+0x04], edx
    W32(c.esi + 0x8u, c.edx);  // 000CF326 mov [esi+0x08], edx
    W32(c.esi + 0xCu, c.edx);  // 000CF329 mov [esi+0x0C], edx
    W32(c.ecx + 0x34u, c.eax);  // 000CF32C mov [ecx+0x34], eax
    W32(c.ecx + 0x30u, c.eax);  // 000CF32F mov [ecx+0x30], eax
    W8(c.ecx + 0x74u, uint8_t((c.eax & 0xFF)));  // 000CF332 mov byte ptr [ecx+0x74], al
    W32(c.ecx + 0x6Cu, c.eax);  // 000CF335 mov [ecx+0x6C], eax
    W32(c.ecx + 0x8u, c.eax);  // 000CF338 mov [ecx+0x08], eax
    W32(c.ecx + 0x4u, c.eax);  // 000CF33B mov [ecx+0x04], eax
    W32(c.ecx + 0x10u, c.eax);  // 000CF33E mov [ecx+0x10], eax
    W32(c.ecx + 0x14u, c.eax);  // 000CF341 mov [ecx+0x14], eax
    W32(c.ecx + 0xCu, c.eax);  // 000CF344 mov [ecx+0x0C], eax
    W32(c.ecx + 0x48u, c.eax);  // 000CF347 mov [ecx+0x48], eax
    CallAt(c, 0x000CF170, 0x000CF34F);  // 000CF34A call 0x000CF170
    c.eax = c.ecx;  // 000CF34F mov eax, ecx
    c.esi = Pop(c);  // 000CF351 pop esi
    return Ret(c);  // 000CF352 ret
}

// MovieBase_Dtor (000CF360)
// a base movie destroyed: its vtable back, what it owns freed
void MovieBase_Dtor(X86Context& c) {
    W32(c.ecx, 0x7CF600u);  // 000CF360 mov dword ptr [ecx], 0x7CF600
    return Jump(c, 0x000CF010);  // 000CF366 jmp 0x000CF010
}

// Movie_IsReady (000CF750)
// whether the movie can show its next frame: a stopped movie always can; otherwise each of the four buffers must be
// filled unless it is the next one to read (+0x84). When not, more reads are queued. al the answer, eax's upper
// bytes the queue's when it ran
void Movie_IsReady(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = R32(c.ecx + 0x44u); ub = 0xFFFFFFFFu;
    c.eax = 0x1u;  // 000CF754 mov eax, 0x01
    Push(c, c.ebx);  // 000CF759 push ebx
    SetLow8(c.ebx, (c.eax & 0xFF));  // 000CF75A mov bl, al
    if (ua == ub) goto loc_000CF7BA;  // 000CF75C jz 0x000CF7BA
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x68u)));  // 000CF75E mov dl, byte ptr [ecx+0x68]
    if ((c.edx & 0xFF) != 0) goto loc_000CF771;  // 000CF763 jnz 0x000CF771
    c.edx = R32(c.ecx + 0x84u);  // 000CF765 mov edx, [ecx+0x84]
    if (c.edx == 0) goto loc_000CF771;  // 000CF76D jz 0x000CF771
    SetLow8(c.ebx, 0u);  // 000CF76F xor bl, bl
loc_000CF771:
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x69u)));  // 000CF771 mov dl, byte ptr [ecx+0x69]
    if ((c.edx & 0xFF) != 0) goto loc_000CF782;  // 000CF776 jnz 0x000CF782
    if (R32(c.ecx + 0x84u) == c.eax) goto loc_000CF782;  // 000CF77E jz 0x000CF782
    SetLow8(c.ebx, 0u);  // 000CF780 xor bl, bl
loc_000CF782:
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x6Au)));  // 000CF782 mov al, byte ptr [ecx+0x6A]
    if ((c.eax & 0xFF) != 0) goto loc_000CF794;  // 000CF787 jnz 0x000CF794
    if (R32(c.ecx + 0x84u) == 0x2u) goto loc_000CF794;  // 000CF790 jz 0x000CF794
    SetLow8(c.ebx, 0u);  // 000CF792 xor bl, bl
loc_000CF794:
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x6Bu)));  // 000CF794 mov al, byte ptr [ecx+0x6B]
    if ((c.eax & 0xFF) != 0) goto loc_000CF7AF;  // 000CF799 jnz 0x000CF7AF
    if (R32(c.ecx + 0x84u) == 0x3u) goto loc_000CF7AF;  // 000CF7A2 jz 0x000CF7AF
    SetLow8(c.ebx, 0u);  // 000CF7A4 xor bl, bl
    CallAt(c, 0x000CF1E0, 0x000CF7AB);  // 000CF7A6 call 0x000CF1E0
    SetLow8(c.eax, (c.ebx & 0xFF));  // 000CF7AB mov al, bl
    c.ebx = Pop(c);  // 000CF7AD pop ebx
    return Ret(c);  // 000CF7AE ret
loc_000CF7AF:
    if ((c.ebx & 0xFF) == 0) {  // 000CF7B1 jnz 0x000CF7B8
        CallAt(c, 0x000CF1E0, 0x000CF7B8);  // 000CF7B3 call 0x000CF1E0
    }
    SetLow8(c.eax, (c.ebx & 0xFF));  // 000CF7B8 mov al, bl
loc_000CF7BA:
    c.ebx = Pop(c);  // 000CF7BA pop ebx
    return Ret(c);  // 000CF7BB ret
}

// Movie_OnReadComplete (000CF7C0)
// a read finished (id, status): the read's slot found among the four (4: none); when it succeeded its slot is free,
// its buffer marked filled and the next reads queued; when it failed the movie stops (state -1). eax the slot, or
// the queue's
void Movie_OnReadComplete(X86Context& c) {
    Push(c, c.esi);  // 000CF7C0 push esi
    c.esi = R32(c.esp + 0xCu);  // 000CF7C1 mov esi, [esp+0x0C]
    c.edx = c.ecx + 0x58u;  // 000CF7C5 lea edx, [ecx+0x58]
    Push(c, c.edi);  // 000CF7C8 push edi
    c.edi = R32(c.edx);  // 000CF7C9 mov edi, [edx]
    c.eax = 0u;  // 000CF7CB xor eax, eax
    if (c.edi == c.esi) goto loc_000CF7E6;  // 000CF7CF jz 0x000CF7E6
loc_000CF7D1:
    if (int32_t(c.eax) < int32_t(0x4u)) {  // 000CF7D4 jnl 0x000CF7E4
        c.edi = R32(c.edx + 0x4u);  // 000CF7D6 mov edi, [edx+0x04]
        c.edx = c.edx + 0x4u;  // 000CF7D9 add edx, 0x04
        c.eax = c.eax + 1u;  // 000CF7DC inc eax
        if (c.edi != c.esi) goto loc_000CF7D1;  // 000CF7DF jnz 0x000CF7D1
    }
    if (c.eax == 0x4u) goto loc_000CF80C;  // 000CF7E4 jz 0x000CF80C
loc_000CF7E6:
    c.edx = R32(c.esp + 0xCu);  // 000CF7E6 mov edx, [esp+0x0C]
    if (c.edx == 0) {  // 000CF7EC jnz 0x000CF805
        W32(c.ecx + c.eax * 4 + 0x58u, 0xFFFFFFFFu);  // 000CF7EE mov dword ptr [ecx+eax*4+0x58], 0xFFFFFFFF
        W8(c.eax + c.ecx * 1 + 0x68u, uint8_t(0x1u));  // 000CF7F6 mov byte ptr [eax+ecx*1+0x68], 0x01
        CallAt(c, 0x000CF1E0, 0x000CF800);  // 000CF7FB call 0x000CF1E0
        c.edi = Pop(c);  // 000CF800 pop edi
        c.esi = Pop(c);  // 000CF801 pop esi
        return Ret(c, 0x8);  // 000CF802 ret 0x08
    }
    W32(c.ecx + 0x44u, 0xFFFFFFFFu);  // 000CF805 mov dword ptr [ecx+0x44], 0xFFFFFFFF
loc_000CF80C:
    c.edi = Pop(c);  // 000CF80C pop edi
    c.esi = Pop(c);  // 000CF80D pop esi
    return Ret(c, 0x8);  // 000CF80E ret 0x08
}

// Movie_ReadCallback (000CF820)
// the stream's read callback (status, id, movie): status 1 (still reading) does nothing, any other goes to the movie
void Movie_ReadCallback(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000CF820 mov eax, [esp+0x04]
    if (c.eax != 0x1u) {  // 000CF827 jz 0x000CF838
        c.ecx = R32(c.esp + 0x8u);  // 000CF829 mov ecx, [esp+0x08]
        Push(c, c.ecx);  // 000CF82D push ecx
        c.ecx = R32(c.esp + 0x10u);  // 000CF82E mov ecx, [esp+0x10]
        Push(c, c.eax);  // 000CF832 push eax
        CallAt(c, 0x000CF7C0, 0x000CF838);  // 000CF833 call 0x000CF7C0
    }
    return Ret(c);  // 000CF838 ret
}

// MovieBase_DeletingDtor (000CF840)
void MovieBase_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 000CF840 push esi
    c.esi = c.ecx;  // 000CF841 mov esi, ecx
    W32(c.esi, 0x7CF600u);  // 000CF843 mov dword ptr [esi], 0x7CF600
    CallAt(c, 0x000CF010, 0x000CF84E);  // 000CF849 call 0x000CF010
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 000CF853 jz 0x000CF85E
        Push(c, c.esi);  // 000CF855 push esi
        CallAt(c, 0x00011050, 0x000CF85B);  // 000CF856 call 0x00011050
        c.esp = c.esp + 0x4u;  // 000CF85B add esp, 0x04
    }
    c.eax = c.esi;  // 000CF85E mov eax, esi
    c.esi = Pop(c);  // 000CF860 pop esi
    return Ret(c, 0x4);  // 000CF861 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000CE1C0) { decomp::exact::Movie_Dtor(ctx); }
DECOMP_FUNC(000CF010) { decomp::exact::Movie_FreeResources(ctx); }
DECOMP_FUNC(000CF0C0) { decomp::exact::Movie_SetState(ctx); }
DECOMP_FUNC(000CF0D0) { decomp::exact::Movie_GetState(ctx); }
DECOMP_FUNC(000CF0E0) { decomp::exact::Movie_GetFrameCount(ctx); }
DECOMP_FUNC(000CF0F0) { decomp::exact::Movie_GetFrameIndex(ctx); }
DECOMP_FUNC(000CF110) { decomp::exact::Func_000CF110(ctx); }
DECOMP_FUNC(000CF120) { decomp::exact::Movie_SetDropLateFrames(ctx); }
DECOMP_FUNC(000CF130) { decomp::exact::Movie_SetAudioTrack(ctx); }
DECOMP_FUNC(000CF140) { decomp::exact::Movie_HasPendingReads(ctx); }
DECOMP_FUNC(000CF170) { decomp::exact::MovieBase_Reset(ctx); }
DECOMP_FUNC(000CF310) { decomp::exact::MovieBase_Construct(ctx); }
DECOMP_FUNC(000CF360) { decomp::exact::MovieBase_Dtor(ctx); }
DECOMP_FUNC(000CF750) { decomp::exact::Movie_IsReady(ctx); }
DECOMP_FUNC(000CF7C0) { decomp::exact::Movie_OnReadComplete(ctx); }
DECOMP_FUNC(000CF820) { decomp::exact::Movie_ReadCallback(ctx); }
DECOMP_FUNC(000CF840) { decomp::exact::MovieBase_DeletingDtor(ctx); }
