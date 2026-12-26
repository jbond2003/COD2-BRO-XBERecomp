// anim/dobj: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// XModelParts_FindBone (00029170)
// XModelParts_FindBone (name in ebx, parts in esi): the index of the bone (12-byte entries at +0x14, the name text
// at +0; +0x10 of them) whose name is the text, any case (_stricmp), or -1; none for a null text
void XModelParts_FindBone(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.ebx;
    Push(c, c.edi);  // 00029172 push edi
    if (ua == 0) goto loc_000291BD;  // 00029173 jz 0x000291BD
    c.eax = R32(c.esi + 0x10u);  // 00029175 mov eax, [esi+0x10]
    c.edi = 0u;  // 00029178 xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_000291BD;  // 0002917C jbe 0x000291BD
    // 0002917E mov edi, edi (filler)
loc_00029180:
    ua = c.edi; ub = R32(c.esi + 0x10u);
    c.eax = c.edi;  // 00029183 mov eax, edi
    if (ua >= ub) {  // 00029185 jb 0x00029189
        c.eax = 0u;  // 00029187 xor eax, eax
    }
    c.ecx = R32(c.esi + 0x14u);  // 00029189 mov ecx, [esi+0x14]
    c.eax = c.eax + c.eax * 2;  // 0002918C lea eax, [eax+eax*2]
    if (R32(c.ecx + c.eax * 4) != 0x0u) {  // 00029193 jz 0x000291B5
        ua = c.edi; ub = R32(c.esi + 0x10u);
        c.eax = c.edi;  // 00029198 mov eax, edi
        if (ua >= ub) {  // 0002919A jb 0x0002919E
            c.eax = 0u;  // 0002919C xor eax, eax
        }
        c.edx = c.eax + c.eax * 2;  // 0002919E lea edx, [eax+eax*2]
        c.eax = R32(c.esi + 0x14u);  // 000291A1 mov eax, [esi+0x14]
        c.eax = R32(c.eax + c.edx * 4);  // 000291A4 mov eax, [eax+edx*4]
        Push(c, c.ebx);  // 000291A7 push ebx
        Push(c, c.eax);  // 000291A8 push eax
        CallAt(c, 0x001F1443, 0x000291AE);  // 000291A9 call 0x001F1443
        c.esp = c.esp + 0x8u;  // 000291AE add esp, 0x08
        if (c.eax == 0) goto loc_000291C2;  // 000291B3 jz 0x000291C2
    }
    c.eax = R32(c.esi + 0x10u);  // 000291B5 mov eax, [esi+0x10]
    c.edi = c.edi + 1u;  // 000291B8 inc edi
    if (c.edi < c.eax) goto loc_00029180;  // 000291BB jb 0x00029180
loc_000291BD:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000291BD or eax, 0xFFFFFFFF
    c.edi = Pop(c);  // 000291C0 pop edi
    return Ret(c);  // 000291C1 ret
loc_000291C2:
    c.eax = c.edi;  // 000291C2 mov eax, edi
    c.edi = Pop(c);  // 000291C4 pop edi
    return Ret(c);  // 000291C5 ret
}

// DObj_FindBoneIndex2 (0023A340)
// DObj_FindBoneIndex2: a bone's index in a model by name: each of the model's parts (their count a byte at +0x2e,
// pointers from +0x38) looked up by name (0x00029170: the part's bone names in esi, the name in ebx) in its first
// level of detail; the index in that part plus the bones of the parts before it, or -1. The game keeps the part
// pointer's place in the name's argument slot (name_slot); ecx and edx as the game leaves them
void DObj_FindBoneIndex2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 0023A340 sub esp, 0x08
    c.eax = R32(c.esp + 0xCu);  // 0023A343 mov eax, [esp+0x0C]
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x2Eu)));  // 0023A347 mov dl, byte ptr [eax+0x2E]
    Push(c, c.ebx);  // 0023A34A push ebx
    c.ebx = R32(c.esp + 0x14u);  // 0023A34B mov ebx, [esp+0x14]
    Push(c, c.ebp);  // 0023A34F push ebp
    c.ecx = 0u;  // 0023A350 xor ecx, ecx
    ua = (c.edx & 0xFF); ub = (c.ecx & 0xFF);
    Push(c, c.esi);  // 0023A354 push esi
    Push(c, c.edi);  // 0023A355 push edi
    W32(c.esp + 0x10u, c.ecx);  // 0023A356 mov [esp+0x10], ecx
    W32(c.esp + 0x14u, c.ecx);  // 0023A35A mov [esp+0x14], ecx
    if (ua <= ub) goto loc_0023A417;  // 0023A35E jbe 0x0023A417
    c.eax = c.eax + 0x38u;  // 0023A364 add eax, 0x38
    W32(c.esp + 0x20u, c.eax);  // 0023A367 mov [esp+0x20], eax
    goto loc_0023A370;  // 0023A36B jmp 0x0023A370
loc_0023A370:
    c.eax = R32(c.esp + 0x20u);  // 0023A370 mov eax, [esp+0x20]
    c.ebp = R32(c.eax);  // 0023A374 mov ebp, [eax]
    c.ecx = R32(c.ebp + 0x24u);  // 0023A376 mov ecx, [ebp+0x24]
    c.edi = c.ebp + 0x24u;  // 0023A379 lea edi, [ebp+0x24]
    c.eax = 0u;  // 0023A37C xor eax, eax
    if (c.ecx != 0) goto loc_0023A38F;  // 0023A380 jnz 0x0023A38F
    c.ecx = c.edi;  // 0023A382 mov ecx, edi
loc_0023A384:
    c.edx = R32(c.ecx + 0x4u);  // 0023A384 mov edx, [ecx+0x04]
    c.ecx = c.ecx + 0x4u;  // 0023A387 add ecx, 0x04
    c.eax = c.eax + 1u;  // 0023A38A inc eax
    if (c.edx == 0) goto loc_0023A384;  // 0023A38D jz 0x0023A384
loc_0023A38F:
    c.ecx = R32(c.ebp + c.eax * 4 + 0x24u);  // 0023A38F mov ecx, [ebp+eax*4+0x24]
    c.esi = R32(c.ecx + 0x8u);  // 0023A393 mov esi, [ecx+0x08]
    CallAt(c, 0x00029170, 0x0023A39B);  // 0023A396 call 0x00029170
    if (int32_t(c.eax) >= 0) goto loc_0023A424;  // 0023A39D jnl 0x0023A424
    c.edx = R32(c.edi);  // 0023A3A3 mov edx, [edi]
    c.ecx = 0u;  // 0023A3A5 xor ecx, ecx
    if (c.edx != 0) goto loc_0023A3BB;  // 0023A3A9 jnz 0x0023A3BB
    c.eax = c.edi;  // 0023A3AB mov eax, edi
    // 0023A3AD lea ecx, [ecx] (filler)
loc_0023A3B0:
    c.esi = R32(c.eax + 0x4u);  // 0023A3B0 mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 0023A3B3 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 0023A3B6 inc ecx
    if (c.esi == 0) goto loc_0023A3B0;  // 0023A3B9 jz 0x0023A3B0
loc_0023A3BB:
    c.eax = R32(c.ebp + c.ecx * 4 + 0x24u);  // 0023A3BB mov eax, [ebp+ecx*4+0x24]
    c.ecx = R32(c.eax + 0x8u);  // 0023A3BF mov ecx, [eax+0x08]
    if (c.ecx == 0) goto loc_0023A3E7;  // 0023A3C4 jz 0x0023A3E7
    c.ecx = 0u;  // 0023A3C6 xor ecx, ecx
    if (c.edx != 0) goto loc_0023A3DB;  // 0023A3CA jnz 0x0023A3DB
    c.eax = c.edi;  // 0023A3CC mov eax, edi
    // 0023A3CE mov edi, edi (filler)
loc_0023A3D0:
    c.edx = R32(c.eax + 0x4u);  // 0023A3D0 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 0023A3D3 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 0023A3D6 inc ecx
    if (c.edx == 0) goto loc_0023A3D0;  // 0023A3D9 jz 0x0023A3D0
loc_0023A3DB:
    c.ecx = R32(c.ebp + c.ecx * 4 + 0x24u);  // 0023A3DB mov ecx, [ebp+ecx*4+0x24]
    c.edx = R32(c.ecx + 0x8u);  // 0023A3DF mov edx, [ecx+0x08]
    c.eax = R32(c.edx + 0x10u);  // 0023A3E2 mov eax, [edx+0x10]
    goto loc_0023A3E9;  // 0023A3E5 jmp 0x0023A3E9
loc_0023A3E7:
    c.eax = 0u;  // 0023A3E7 xor eax, eax
loc_0023A3E9:
    c.edx = R32(c.esp + 0x20u);  // 0023A3E9 mov edx, [esp+0x20]
    c.edi = R32(c.esp + 0x10u);  // 0023A3ED mov edi, [esp+0x10]
    c.ecx = R32(c.esp + 0x1Cu);  // 0023A3F1 mov ecx, [esp+0x1C]
    c.edx = c.edx + 0x4u;  // 0023A3F5 add edx, 0x04
    c.edi = c.edi + c.eax;  // 0023A3F8 add edi, eax
    c.eax = R32(c.esp + 0x14u);  // 0023A3FA mov eax, [esp+0x14]
    W32(c.esp + 0x20u, c.edx);  // 0023A3FE mov [esp+0x20], edx
    c.edx = uint32_t(R8(c.ecx + 0x2Eu));  // 0023A402 movzx edx, byte ptr [ecx+0x2E]
    c.eax = c.eax + 1u;  // 0023A406 inc eax
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x10u, c.edi);  // 0023A409 mov [esp+0x10], edi
    W32(c.esp + 0x14u, c.eax);  // 0023A40D mov [esp+0x14], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_0023A370;  // 0023A411 jl 0x0023A370
loc_0023A417:
    c.edi = Pop(c);  // 0023A417 pop edi
    c.esi = Pop(c);  // 0023A418 pop esi
    c.ebp = Pop(c);  // 0023A419 pop ebp
    c.eax = c.eax | 0xFFFFFFFFu;  // 0023A41A or eax, 0xFFFFFFFF
    c.ebx = Pop(c);  // 0023A41D pop ebx
    c.esp = c.esp + 0x8u;  // 0023A41E add esp, 0x08
    return Ret(c, 0x8);  // 0023A421 ret 0x08
loc_0023A424:
    c.ecx = R32(c.esp + 0x10u);  // 0023A424 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0023A428 pop edi
    c.esi = Pop(c);  // 0023A429 pop esi
    c.ebp = Pop(c);  // 0023A42A pop ebp
    c.eax = c.eax + c.ecx;  // 0023A42B add eax, ecx
    c.ebx = Pop(c);  // 0023A42D pop ebx
    c.esp = c.esp + 0x8u;  // 0023A42E add esp, 0x08
    return Ret(c, 0x8);  // 0023A431 ret 0x08
}

// DObj_GetTagIndex (0023AEA0)
// DObj_GetTagIndex (object in eax, name in esi): the bone index of the name, or -1; 0 for the "tag_origin" name
// (hashed once into 0x98b83c, guard bit 0 of 0x98b840) when the object has no such bone
void DObj_GetTagIndex(X86Context& c) {
    uint32_t ua = 0;
    ua = c.esi;
    Push(c, c.edi);  // 0023AEA2 push edi
    if (ua != 0) {  // 0023AEA3 jz 0x0023AEAF
        Push(c, c.esi);  // 0023AEA5 push esi
        CallAt(c, 0x0023A440, 0x0023AEAB);  // 0023AEA6 call 0x0023A440
        c.edi = c.eax;  // 0023AEAB mov edi, eax
        goto loc_0023AEB2;  // 0023AEAD jmp 0x0023AEB2
    }
    c.edi = c.edi | 0xFFFFFFFFu;  // 0023AEAF or edi, 0xFFFFFFFF
loc_0023AEB2:
    SetLow8(c.ecx, uint32_t(R8(0x98B840u)));  // 0023AEB2 mov cl, byte ptr [0x0098B840]
    c.eax = 0x1u;  // 0023AEB8 mov eax, 0x01
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) == 0) {  // 0023AEBF jnz 0x0023AEDE
        c.ecx = R32(0x98B840u);  // 0023AEC1 mov ecx, [0x0098B840]
        c.ecx = c.ecx | c.eax;  // 0023AEC7 or ecx, eax
        c.edx = 0x832B04u;  // 0023AEC9 mov edx, 0x832B04
        W32(0x98B840u, c.ecx);  // 0023AECE mov [0x0098B840], ecx
        CallAt(c, 0x00292FE0, 0x0023AED9);  // 0023AED4 call 0x00292FE0
        W32(0x98B83Cu, c.eax);  // 0023AED9 mov [0x0098B83C], eax
    }
    if (int32_t(c.edi) >= 0) goto loc_0023AEEE;  // 0023AEE0 jnl 0x0023AEEE
    if (c.esi != R32(0x98B83Cu)) goto loc_0023AEEE;  // 0023AEE8 jnz 0x0023AEEE
    c.eax = 0u;  // 0023AEEA xor eax, eax
    c.edi = Pop(c);  // 0023AEEC pop edi
    return Ret(c);  // 0023AEED ret
loc_0023AEEE:
    c.eax = c.edi;  // 0023AEEE mov eax, edi
    c.edi = Pop(c);  // 0023AEF0 pop edi
    return Ret(c);  // 0023AEF1 ret
}

// DObj_Ctor (0023AFF0)
// DObj_Ctor (object in esi, memory context in eax): the object's fields cleared, the levels (+0x94, +0x98) to -1,
// a handle (+0x8c) taken from the free bits at 0x981370 (0x27f30, into the game's local) and the object registered
// under it at 0x981418. eax the object
void DObj_Ctor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0023AFF0 push ecx
    W32(c.esi + 0x34u, c.eax);  // 0023AFF1 mov [esi+0x34], eax
    Push(c, c.ebx);  // 0023AFF4 push ebx
    Push(c, c.edi);  // 0023AFF5 push edi
    c.edi = 0u;  // 0023AFF6 xor edi, edi
    W32(c.esi + 0x38u, c.edi);  // 0023AFF8 mov [esi+0x38], edi
    c.eax = c.esi + 0x38u;  // 0023AFFB lea eax, [esi+0x38]
    W32(c.eax + 0x4u, c.edi);  // 0023AFFE mov [eax+0x04], edi
    c.eax = c.eax + 0x4u;  // 0023B001 add eax, 0x04
    W32(c.eax + 0x4u, c.edi);  // 0023B004 mov [eax+0x04], edi
    c.eax = c.eax + 0x4u;  // 0023B007 add eax, 0x04
    W32(c.eax + 0x4u, c.edi);  // 0023B00A mov [eax+0x04], edi
    c.eax = c.eax + 0x4u;  // 0023B00D add eax, 0x04
    W32(c.eax + 0x4u, c.edi);  // 0023B010 mov [eax+0x04], edi
    c.eax = c.eax + 0x4u;  // 0023B013 add eax, 0x04
    W32(c.eax + 0x4u, c.edi);  // 0023B016 mov [eax+0x04], edi
    c.eax = c.eax + 0x4u;  // 0023B019 add eax, 0x04
    W32(c.eax + 0x4u, c.edi);  // 0023B01C mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.edi);  // 0023B01F mov [eax+0x08], edi
    c.eax = c.eax + 0x4u;  // 0023B022 add eax, 0x04
    c.eax = c.eax | 0xFFFFFFFFu;  // 0023B025 or eax, 0xFFFFFFFF
    W32(c.esi + 0x88u, c.edi);  // 0023B028 mov [esi+0x88], edi
    W32(c.esi + 0x8Cu, c.edi);  // 0023B02E mov [esi+0x8C], edi
    W32(c.esi + 0x94u, c.eax);  // 0023B034 mov [esi+0x94], eax
    W32(c.esi + 0x98u, c.eax);  // 0023B03A mov [esi+0x98], eax
    c.ebx = c.esp + 0x8u;  // 0023B040 lea ebx, [esp+0x08]
    c.eax = 0x981370u;  // 0023B044 mov eax, 0x981370
    W32(c.esi + 0x90u, c.edi);  // 0023B049 mov [esi+0x90], edi
    W32(c.esi + 0x9Cu, c.edi);  // 0023B04F mov [esi+0x9C], edi
    CallAt(c, 0x00027F30, 0x0023B05A);  // 0023B055 call 0x00027F30
    c.ecx = R32(c.eax);  // 0023B05A mov ecx, [eax]
    c.eax = c.ecx;  // 0023B05C mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0023B05E and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    W32(c.esi + 0x8Cu, c.ecx);  // 0023B068 mov [esi+0x8C], ecx
    if (int32_t(ua) < int32_t(ub)) {  // 0023B06E jnl 0x0023B077
        W32(c.eax * 8 + 0x981418u, c.esi);  // 0023B070 mov [eax*8+0x981418], esi
    }
    W32(c.esi, c.edi);  // 0023B077 mov [esi], edi
    W32(c.esi + 0x68u, c.edi);  // 0023B079 mov [esi+0x68], edi
    W32(c.esi + 0x4u, c.edi);  // 0023B07C mov [esi+0x04], edi
    W32(c.esi + 0x6Cu, c.edi);  // 0023B07F mov [esi+0x6C], edi
    W32(c.esi + 0x8u, c.edi);  // 0023B082 mov [esi+0x08], edi
    W32(c.esi + 0x70u, c.edi);  // 0023B085 mov [esi+0x70], edi
    W32(c.esi + 0xCu, c.edi);  // 0023B088 mov [esi+0x0C], edi
    W32(c.esi + 0x74u, c.edi);  // 0023B08B mov [esi+0x74], edi
    W32(c.esi + 0x10u, c.edi);  // 0023B08E mov [esi+0x10], edi
    W32(c.esi + 0x78u, c.edi);  // 0023B091 mov [esi+0x78], edi
    W32(c.esi + 0x14u, c.edi);  // 0023B094 mov [esi+0x14], edi
    W32(c.esi + 0x7Cu, c.edi);  // 0023B097 mov [esi+0x7C], edi
    W32(c.esi + 0x18u, c.edi);  // 0023B09A mov [esi+0x18], edi
    W32(c.esi + 0x80u, c.edi);  // 0023B09D mov [esi+0x80], edi
    W32(c.esi + 0x1Cu, c.edi);  // 0023B0A3 mov [esi+0x1C], edi
    W32(c.esi + 0x84u, c.edi);  // 0023B0A6 mov [esi+0x84], edi
    c.edi = Pop(c);  // 0023B0AC pop edi
    c.eax = c.esi;  // 0023B0AD mov eax, esi
    c.ebx = Pop(c);  // 0023B0AF pop ebx
    c.ecx = Pop(c);  // 0023B0B0 pop ecx
    return Ret(c);  // 0023B0B1 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00029170) { decomp::exact::XModelParts_FindBone(ctx); }
DECOMP_FUNC(0023A340) { decomp::exact::DObj_FindBoneIndex2(ctx); }
DECOMP_FUNC(0023AEA0) { decomp::exact::DObj_GetTagIndex(ctx); }
DECOMP_FUNC(0023AFF0) { decomp::exact::DObj_Ctor(ctx); }
