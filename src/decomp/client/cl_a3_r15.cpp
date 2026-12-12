// client / cl_keys, agent 3 round 15: the key event (0x2CD0C0).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with made-up cases (tools/decomp/tests/a3_n15.h) and autotest.py.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// CL_KeyEvent (002CD0C0): a key going down (eax not 0) or up (ecx the key, the argument the time): its state and repeat
// count (0x934258 + key*8) and the down count (0x92EFF0) updated; the console key, escape, the menus (0x29C030,
// 0x29C2D0, 0x32DDE0, 0x2C8D60) by the client state (0x92BDF0) and catchers (0x92BDF4); then the key's binding
// (0x93425C + key*8) run (0x2A9460, 0x2AABB0: a +command with the key and time, on the way up as -command) or, for an
// unbound key, its name put in 0x98B5C8
void CL_KeyEvent(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x400u;  // 002CD0C0 sub esp, 0x400
    Push(c, c.ebx);  // 002CD0C6 push ebx
    Push(c, c.ebp);  // 002CD0C7 push ebp
    c.ebp = R32(c.esp + 0x40Cu);  // 002CD0C8 mov ebp, [esp+0x40C]
    Push(c, c.esi);  // 002CD0CF push esi
    c.esi = c.ecx;  // 002CD0D0 mov esi, ecx
    c.edx = R32(c.esi * 8 + 0x934258u);  // 002CD0D2 mov edx, [esi*8+0x934258]
    Push(c, c.edi);  // 002CD0D9 push edi
    c.edi = c.eax;  // 002CD0DA mov edi, eax
    c.eax = R32(c.esi * 8 + 0x934258u);  // 002CD0DC mov eax, [esi*8+0x934258]
    c.eax = c.eax ^ c.edi;  // 002CD0E3 xor eax, edi
    c.eax = c.eax & 0x3u;  // 002CD0E5 and eax, 0x03
    c.edx = c.edx ^ c.eax;  // 002CD0E8 xor edx, eax
    c.ebx = 0u;  // 002CD0EA xor ebx, ebx
    ua = c.edi; ub = c.ebx;
    W32(c.esi * 8 + 0x934258u, c.edx);  // 002CD0EE mov [esi*8+0x934258], edx
    c.eax = c.edx;  // 002CD0F5 mov eax, edx
    c.edx = R32(0x92BDF4u);  // 002CD0F7 mov edx, [0x0092BDF4]
    if (ua == ub) goto loc_002CD164;  // 002CD0FD jz 0x002CD164
    c.ecx = c.eax;  // 002CD0FF mov ecx, eax
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 002CD101 and ecx, 0xFFFFFFFC
    c.ecx = c.ecx + 0x4u;  // 002CD104 add ecx, 0x04
    c.eax = c.eax & 0x3u;  // 002CD107 and eax, 0x03
    c.ecx = c.ecx ^ c.eax;  // 002CD10A xor ecx, eax
    W32(c.esi * 8 + 0x934258u, c.ecx);  // 002CD10C mov [esi*8+0x934258], ecx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 002CD113 sar ecx, 0x02
    if (c.ecx == 0x1u) {  // 002CD116 cmp ecx, 0x01; 002CD119 jnz 0x002CD123
        W32(0x92EFF0u, R32(0x92EFF0u) + 1u);  // 002CD11B inc [0x0092EFF0]
        goto loc_002CD149;  // 002CD121 cmp ecx, ecx; 002CD123 jle 0x002CD149 (taken)
    }
    if (int32_t(c.ecx) <= 1) goto loc_002CD149;  // 002CD123 jle 0x002CD149 (on the cmp ecx, 0x01)
    if (((c.edx & 0xFF) & 0x1u) == 0) goto loc_002CD43A;  // 002CD128 jz 0x002CD43A
    if (c.esi == 0x60u) goto loc_002CD43A;  // 002CD131 jz 0x002CD43A
    if (c.esi == 0x7Eu) goto loc_002CD43A;  // 002CD13A jz 0x002CD43A
    if (c.esi == 0x1Bu) goto loc_002CD43A;  // 002CD143 jz 0x002CD43A
loc_002CD149:
    if (c.esi != 0xA2u) goto loc_002CD17E;  // 002CD14F jnz 0x002CD17E
    if (c.edi == c.ebx) goto loc_002CD190;  // 002CD153 jz 0x002CD190
    if ((uint32_t(R8(0x934880u)) & 0x3u) != 0) goto loc_002CD43A;  // 002CD15C jnz 0x002CD43A
    goto loc_002CD190;  // 002CD162 jmp 0x002CD190
loc_002CD164:
    c.eax = c.eax & 0x3u;  // 002CD164 and eax, 0x03
    W32(c.esi * 8 + 0x934258u, c.eax);  // 002CD167 mov [esi*8+0x934258], eax
    W32(0x92EFF0u, R32(0x92EFF0u) - 1u);  // 002CD16E dec [0x0092EFF0]
    if (int32_t(R32(0x92EFF0u)) >= 0) goto loc_002CD149;  // 002CD174 jns 0x002CD149
    W32(0x92EFF0u, c.ebx);  // 002CD176 mov [0x0092EFF0], ebx
    goto loc_002CD149;  // 002CD17C jmp 0x002CD149
loc_002CD17E:
    if (c.esi == 0x60u) goto loc_002CD43A;  // 002CD181 jz 0x002CD43A
    if (c.esi == 0x7Eu) goto loc_002CD43A;  // 002CD18A jz 0x002CD43A
loc_002CD190:
    if (R32(0x9617A8u) == c.ebx) goto loc_002CD1DE;  // 002CD196 jz 0x002CD1DE
    if (((c.edx & 0xFF) & 0x3u) != 0) goto loc_002CD1D0;  // 002CD19B jnz 0x002CD1D0
    if (c.esi == 0x1Bu) goto loc_002CD1AC;  // 002CD1A0 jz 0x002CD1AC
    if (c.esi == 0x20u) goto loc_002CD1AC;  // 002CD1A5 jz 0x002CD1AC
    if (c.esi != 0xDu) goto loc_002CD1C8;  // 002CD1AA jnz 0x002CD1C8
loc_002CD1AC:
    if (c.edi == c.ebx) goto loc_002CD1D0;  // 002CD1AE jz 0x002CD1D0
    Push(c, 0x83450Cu);  // 002CD1B0 push 0x83450C
    CallAt(c, 0x002AB8D0, 0x002CD1BA);  // 002CD1B5 call 0x002AB8D0
    c.esp = c.esp + 0x4u;  // 002CD1BA add esp, 0x04
    c.edi = Pop(c);  // 002CD1BD pop edi
    c.esi = Pop(c);  // 002CD1BE pop esi
    c.ebp = Pop(c);  // 002CD1BF pop ebp
    c.ebx = Pop(c);  // 002CD1C0 pop ebx
    c.esp = c.esp + 0x400u;  // 002CD1C1 add esp, 0x400
    return Ret(c);  // 002CD1C7 ret
loc_002CD1C8:
    if (c.edi != c.ebx) goto loc_002CD43A;  // 002CD1CA jnz 0x002CD43A
loc_002CD1D0:
    if (((c.edx & 0xFF) & 0x1u) == 0) goto loc_002CD1DE;  // 002CD1D3 jz 0x002CD1DE
    if (c.esi == 0x1Bu) goto loc_002CD43A;  // 002CD1D8 jz 0x002CD43A
loc_002CD1DE:
    ua = c.edi; ub = c.ebx;
    c.eax = R32(0x92BDF0u);  // 002CD1E0 mov eax, [0x0092BDF0]
    if (ua == ub) goto loc_002CD22B;  // 002CD1E5 jz 0x002CD22B
    if (int32_t(c.esi) >= int32_t(0x80u)) {  // 002CD1ED jl 0x002CD1F7
        if (c.esi != 0xC8u) goto loc_002CD22B;  // 002CD1F5 jnz 0x002CD22B
    }
    if (c.eax != 0x3u) {  // 002CD1FA jz 0x002CD201
        if (c.eax != 0x4u) goto loc_002CD22B;  // 002CD1FF jnz 0x002CD22B
    }
    if (c.edx != c.ebx) goto loc_002CD22B;  // 002CD203 jnz 0x002CD22B
    Push(c, 0x1u);  // 002CD205 push 0x01
    Push(c, 0x82DFEBu);  // 002CD207 push 0x82DFEB
    Push(c, 0x834500u);  // 002CD20C push 0x834500
    CallAt(c, 0x0029C030, 0x002CD216);  // 002CD211 call 0x0029C030
    c.eax = R32(0x92BDF0u);  // 002CD216 mov eax, [0x0092BDF0]
    c.edx = R32(0x92BDF4u);  // 002CD21B mov edx, [0x0092BDF4]
    c.esp = c.esp + 0xCu;  // 002CD221 add esp, 0x0C
    c.esi = 0x1Bu;  // 002CD224 mov esi, 0x1B
    goto loc_002CD234;  // 002CD229 jmp 0x002CD234
loc_002CD22B:
    if (c.esi != 0x1Bu) goto loc_002CD2DB;  // 002CD22E jnz 0x002CD2DB
loc_002CD234:
    if (c.edi == c.ebx) goto loc_002CD2DF;  // 002CD236 jz 0x002CD2DF
    if (((c.edx & 0xFF) & 0x8u) != 0) {  // 002CD23F jz 0x002CD255
        c.edi = Pop(c);  // 002CD241 pop edi
        c.esi = Pop(c);  // 002CD242 pop esi
        c.edx = c.edx & 0xFFFFFFF7u;  // 002CD243 and edx, 0xFFFFFFF7
        c.ebp = Pop(c);  // 002CD246 pop ebp
        W32(0x92BDF4u, c.edx);  // 002CD247 mov [0x0092BDF4], edx
        c.ebx = Pop(c);  // 002CD24D pop ebx
        c.esp = c.esp + 0x400u;  // 002CD24E add esp, 0x400
        return Ret(c);  // 002CD254 ret
    }
    if (((c.edx & 0xFF) & 0x2u) != 0) goto loc_002CD43A;  // 002CD258 jnz 0x002CD43A
    if (c.eax == 0x2u) {  // 002CD261 jnz 0x002CD2B7
        Push(c, c.ebx);  // 002CD263 push ebx
        Push(c, 0x82E058u);  // 002CD264 push 0x82E058
        Push(c, 0x8344F4u);  // 002CD269 push 0x8344F4
        CallAt(c, 0x0029C2D0, 0x002CD273);  // 002CD26E call 0x0029C2D0
        SetLow8(c.ecx, uint32_t(R8(0x95F919u)));  // 002CD273 mov cl, byte ptr [0x0095F919]
        c.esp = c.esp + 0xCu;  // 002CD279 add esp, 0x0C
        if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002CD43A;  // 002CD27E jnz 0x002CD43A
        if (R32(c.eax + 0x20u) != c.ebx) goto loc_002CD43A;  // 002CD287 jnz 0x002CD43A
        c.esi = R32(0x95F8FCu);  // 002CD28D mov esi, [0x0095F8FC]
        W8(0x95F919u, uint8_t(0x1u));  // 002CD293 mov byte ptr [0x0095F919], 0x01
        CallAt(c, 0x0032DDE0, 0x002CD29F);  // 002CD29A call 0x0032DDE0
        c.eax = R32(0x934330u);  // 002CD29F mov eax, [0x00934330]
        c.edi = Pop(c);  // 002CD2A4 pop edi
        c.esi = Pop(c);  // 002CD2A5 pop esi
        c.eax = c.eax & 0x3u;  // 002CD2A6 and eax, 0x03
        c.ebp = Pop(c);  // 002CD2A9 pop ebp
        W32(0x934330u, c.eax);  // 002CD2AA mov [0x00934330], eax
        c.ebx = Pop(c);  // 002CD2AF pop ebx
        c.esp = c.esp + 0x400u;  // 002CD2B0 add esp, 0x400
        return Ret(c);  // 002CD2B6 ret
    }
    if (c.eax != 0x3u) {  // 002CD2BA jz 0x002CD2C5
        if (c.eax != 0x4u) goto loc_002CD43A;  // 002CD2BF jnz 0x002CD43A
    }
    c.ebx = R32(0x95F4C4u);  // 002CD2C5 mov ebx, [0x0095F4C4]
    CallAt(c, 0x002C8D60, 0x002CD2D0);  // 002CD2CB call 0x002C8D60
    c.edi = Pop(c);  // 002CD2D0 pop edi
    c.esi = Pop(c);  // 002CD2D1 pop esi
    c.ebp = Pop(c);  // 002CD2D2 pop ebp
    c.ebx = Pop(c);  // 002CD2D3 pop ebx
    c.esp = c.esp + 0x400u;  // 002CD2D4 add esp, 0x400
    return Ret(c);  // 002CD2DA ret
loc_002CD2DB:
    if (c.edi != c.ebx) goto loc_002CD305;  // 002CD2DD jnz 0x002CD305
loc_002CD2DF:
    c.eax = R32(c.esi * 8 + 0x93425Cu);  // 002CD2DF mov eax, [esi*8+0x93425C]
    if (c.eax == c.ebx) goto loc_002CD43A;  // 002CD2E8 jz 0x002CD43A
    if (uint32_t(R8(c.eax)) != 0x2Bu) goto loc_002CD43A;  // 002CD2F1 jnz 0x002CD43A
    Push(c, c.ebp);  // 002CD2F7 push ebp
    Push(c, c.esi);  // 002CD2F8 push esi
    c.eax = c.eax + 1u;  // 002CD2F9 inc eax
    Push(c, c.eax);  // 002CD2FA push eax
    Push(c, 0x8344E8u);  // 002CD2FB push 0x8344E8
    goto loc_002CD408;  // 002CD300 jmp 0x002CD408
loc_002CD305:
    if (((c.edx & 0xFF) & 0x3u) != 0) goto loc_002CD43A;  // 002CD308 jnz 0x002CD43A
    if (c.eax == c.ebx) goto loc_002CD43A;  // 002CD310 jz 0x002CD43A
    c.eax = R32(c.esi * 8 + 0x93425Cu);  // 002CD316 mov eax, [esi*8+0x93425C]
    if (c.eax != c.ebx) goto loc_002CD3FB;  // 002CD31F jnz 0x002CD3FB
    if (int32_t(c.esi) < int32_t(0xC8u)) goto loc_002CD43A;  // 002CD32B jl 0x002CD43A
    if (c.esi == 0xFFFFFFFFu) goto loc_002CD43A;  // 002CD334 jz 0x002CD43A
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_002CD43A;  // 002CD33C jl 0x002CD43A
    if (int32_t(c.esi) > int32_t(0xFFu)) goto loc_002CD43A;  // 002CD348 jnle 0x002CD43A
    if (int32_t(c.esi) <= int32_t(0x20u)) goto loc_002CD37A;  // 002CD351 jle 0x002CD37A
    if (int32_t(c.esi) >= int32_t(0x7Fu)) goto loc_002CD37A;  // 002CD356 jnl 0x002CD37A
    if (c.esi == 0x22u) goto loc_002CD37A;  // 002CD35B jz 0x002CD37A
    Push(c, c.esi);  // 002CD35D push esi
    CallAt(c, 0x001EFD6D, 0x002CD363);  // 002CD35E call 0x001EFD6D
    c.esp = c.esp + 0x4u;  // 002CD363 add esp, 0x04
    ua = c.esi; ub = 0x3Bu;
    W8(0x98B5C8u, uint8_t((c.eax & 0xFF)));  // 002CD369 mov byte ptr [0x0098B5C8], al
    W8(0x98B5C9u, uint8_t((c.ebx & 0xFF)));  // 002CD36E mov byte ptr [0x0098B5C9], bl
    if (ua != ub) goto loc_002CD43A;  // 002CD374 jnz 0x002CD43A
loc_002CD37A:
    ua = R32(0x8D30B8u); ub = c.ebx;
    c.eax = 0x8D30B8u;  // 002CD380 mov eax, 0x8D30B8
    if (ua == ub) goto loc_002CD39A;  // 002CD385 jz 0x002CD39A
loc_002CD387:
    if (c.esi == R32(c.eax + 0x4u)) goto loc_002CD43A;  // 002CD38A jz 0x002CD43A
    c.ecx = R32(c.eax + 0x8u);  // 002CD390 mov ecx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 002CD393 add eax, 0x08
    if (c.ecx != c.ebx) goto loc_002CD387;  // 002CD398 jnz 0x002CD387
loc_002CD39A:
    c.eax = c.esi;  // 002CD39A mov eax, esi
    c.eax = uint32_t(int32_t(c.eax) >> 4u);  // 002CD39C sar eax, 0x04
    c.esi = c.esi & 0xFu;  // 002CD39F and esi, 0x0F
    ua = c.eax; ub = 0x9u;
    c.ecx = c.esi;  // 002CD3A5 mov ecx, esi
    W8(0x98B5C8u, uint8_t(0x30u));  // 002CD3A7 mov byte ptr [0x0098B5C8], 0x30
    W8(0x98B5C9u, uint8_t(0x78u));  // 002CD3AE mov byte ptr [0x0098B5C9], 0x78
    if (int32_t(ua) > int32_t(ub)) {  // 002CD3B5 jle 0x002CD3BB
        SetLow8(c.eax, (c.eax & 0xFF) + 0x57u);  // 002CD3B7 add al, 0x57
        goto loc_002CD3BD;  // 002CD3B9 jmp 0x002CD3BD
    }
    SetLow8(c.eax, (c.eax & 0xFF) + 0x30u);  // 002CD3BB add al, 0x30
loc_002CD3BD:
    ua = c.ecx; ub = 0x9u;
    W8(0x98B5CAu, uint8_t((c.eax & 0xFF)));  // 002CD3C0 mov byte ptr [0x0098B5CA], al
    if (int32_t(ua) > int32_t(ub)) {  // 002CD3C5 jle 0x002CD3E1
        c.edi = Pop(c);  // 002CD3C7 pop edi
        c.esi = Pop(c);  // 002CD3C8 pop esi
        SetLow8(c.ecx, (c.ecx & 0xFF) + 0x57u);  // 002CD3C9 add cl, 0x57
        c.ebp = Pop(c);  // 002CD3CC pop ebp
        W8(0x98B5CCu, uint8_t((c.ebx & 0xFF)));  // 002CD3CD mov byte ptr [0x0098B5CC], bl
        W8(0x98B5CBu, uint8_t((c.ecx & 0xFF)));  // 002CD3D3 mov byte ptr [0x0098B5CB], cl
        c.ebx = Pop(c);  // 002CD3D9 pop ebx
        c.esp = c.esp + 0x400u;  // 002CD3DA add esp, 0x400
        return Ret(c);  // 002CD3E0 ret
    }
    c.edi = Pop(c);  // 002CD3E1 pop edi
    c.esi = Pop(c);  // 002CD3E2 pop esi
    SetLow8(c.ecx, (c.ecx & 0xFF) + 0x30u);  // 002CD3E3 add cl, 0x30
    c.ebp = Pop(c);  // 002CD3E6 pop ebp
    W8(0x98B5CCu, uint8_t((c.ebx & 0xFF)));  // 002CD3E7 mov byte ptr [0x0098B5CC], bl
    W8(0x98B5CBu, uint8_t((c.ecx & 0xFF)));  // 002CD3ED mov byte ptr [0x0098B5CB], cl
    c.ebx = Pop(c);  // 002CD3F3 pop ebx
    c.esp = c.esp + 0x400u;  // 002CD3F4 add esp, 0x400
    return Ret(c);  // 002CD3FA ret
loc_002CD3FB:
    if (uint32_t(R8(c.eax)) != 0x2Bu) goto loc_002CD42B;  // 002CD3FE jnz 0x002CD42B
    Push(c, c.ebp);  // 002CD400 push ebp
    Push(c, c.esi);  // 002CD401 push esi
    Push(c, c.eax);  // 002CD402 push eax
    Push(c, 0x8344DCu);  // 002CD403 push 0x8344DC
loc_002CD408:
    c.esi = 0x400u;  // 002CD408 mov esi, 0x400
    c.edi = c.esp + 0x20u;  // 002CD40D lea edi, [esp+0x20]
    CallAt(c, 0x002A9460, 0x002CD416);  // 002CD411 call 0x002A9460
    c.esp = c.esp + 0x10u;  // 002CD416 add esp, 0x10
    c.eax = c.edi;  // 002CD419 mov eax, edi
    CallAt(c, 0x002AABB0, 0x002CD420);  // 002CD41B call 0x002AABB0
    c.edi = Pop(c);  // 002CD420 pop edi
    c.esi = Pop(c);  // 002CD421 pop esi
    c.ebp = Pop(c);  // 002CD422 pop ebp
    c.ebx = Pop(c);  // 002CD423 pop ebx
    c.esp = c.esp + 0x400u;  // 002CD424 add esp, 0x400
    return Ret(c);  // 002CD42A ret
loc_002CD42B:
    CallAt(c, 0x002AABB0, 0x002CD430);  // 002CD42B call 0x002AABB0
    c.eax = 0x82D288u;  // 002CD430 mov eax, 0x82D288
    CallAt(c, 0x002AABB0, 0x002CD43A);  // 002CD435 call 0x002AABB0
loc_002CD43A:
    c.edi = Pop(c);  // 002CD43A pop edi
    c.esi = Pop(c);  // 002CD43B pop esi
    c.ebp = Pop(c);  // 002CD43C pop ebp
    c.ebx = Pop(c);  // 002CD43D pop ebx
    c.esp = c.esp + 0x400u;  // 002CD43E add esp, 0x400
    return Ret(c);  // 002CD444 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002CD0C0) { decomp::CL_KeyEvent(ctx); }
