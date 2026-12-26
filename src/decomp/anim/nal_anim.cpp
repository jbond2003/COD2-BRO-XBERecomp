// anim / nal_anim: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include <vector>
#include "decomp/regs.h"
#undef NAL_SKIP_CACHED
#undef NAL_SKIP_BLOCK
#undef NAL_DECODE_BLOCK
#undef NAL_DECODE_FRAMES
#undef NAL_ENTROPY_DECODE_BLOCK
#include <bit>
#include <cmath>

// ---- from anim_script.cpp ----
// The AI's animation scripts: the per-script weight tables, the script objects and their teardown, the name hash,
// the clip channel lookups and the small containers around them, and the animscript event builder and starter.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {
constexpr uint32_t kAlloc = 0x00093950;     // an aligned allocation (size, alignment, flags; cdecl)
constexpr uint32_t kSetRef = 0x0011D5D0;    // a script reference set to the argument (ecx the slot; ret 4)
}  // namespace

// a stored offset made a pointer: *slot += **slot; the old pointer in eax, the new in edx
uint32_t AnimScript_FixupOffset(uint32_t slot, uint32_t& edx) {
    const uint32_t p = at<uint32_t>(slot, 0);
    edx = at<uint32_t>(p, 0) + p;
    at<uint32_t>(slot, 0) = edx;
    return p;
}

}  // namespace

// the slot on the stack, popped by the callee
DECOMP_FUNC(0001DB70) {
    uint32_t edx = 0;
    ctx.ecx = decomp::Arg(ctx, 0);
    ctx.eax = decomp::AnimScript_FixupOffset(ctx.ecx, edx);
    ctx.edx = edx;
    ctx.esp += 8;
}

// ---- from core_regs.cpp ----
// Small common-engine helpers written register for register: the random range's shared tail, bit set iterators and
// the handle tables' allocation (a free bit taken, the handle made from its serial), a 1344-bit set complemented,
// the cod note decoder's channel skips, a case-folded string hash, a sorted name table's search, a slot's release, a
// deleting destructor, the pointer vectors' push and resize, a std::vector resize, a small object's constructor and
// two std::map subtree erases.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx and edx as the game leaves them, pushes land where
// the game's do, and calls are made at the game's stack depth with its return addresses.
namespace decomp {
namespace {

}  // namespace
}  // namespace
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// NAL_CodNote_SkipBlock (decoder, _, _, _, channel table; ret 0x14): as the decode, a channel's index read through the
// table entry test the game makes (both ways give the same index)
static void NAL_CodNote_SkipBlock(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00022B20 push ebx
    Push(c, c.esi);  // 00022B21 push esi
    c.esi = R32(c.esp + 0xCu);  // 00022B22 mov esi, [esp+0x0C]
    c.ebx = R32(c.esi + 0xCu);  // 00022B26 mov ebx, [esi+0x0C]
    c.eax = R32(c.ebx);  // 00022B29 mov eax, [ebx]
    c.eax = c.eax + 0x3u;  // 00022B2B add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 00022B2E and eax, 0xFFFFFFFC
    W32(c.ebx, c.eax);  // 00022B31 mov [ebx], eax
    c.eax = R32(c.esi + 0x4u);  // 00022B33 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00022B36 mov ecx, [eax+0x28]
    Push(c, c.edi);  // 00022B39 push edi
    c.edi = 0u;  // 00022B3A xor edi, edi
    if (int32_t(c.ecx) <= 0) goto loc_00022B8B;  // 00022B3E jle 0x00022B8B
    Push(c, c.ebp);  // 00022B40 push ebp
loc_00022B41:
    c.ecx = R32(c.eax + 0x24u);  // 00022B41 mov ecx, [eax+0x24]
    c.edx = R32(c.esp + 0x24u);  // 00022B44 mov edx, [esp+0x24]
    c.ecx = c.ecx + c.edi;  // 00022B48 add ecx, edi
    ua = R32(c.edx + c.ecx * 4); ub = 0x0u;
    c.ebp = 0x1u;  // 00022B4E mov ebp, 0x01
    if (int32_t(ua) >= int32_t(ub)) {  // 00022B53 jl 0x00022B5D
        c.eax = R32(c.esi + 0x4u);  // 00022B55 mov eax, [esi+0x04]
        c.ecx = R32(c.eax + 0x24u);  // 00022B58 mov ecx, [eax+0x24]
        c.ecx = c.ecx + c.edi;  // 00022B5B add ecx, edi
    }
    c.eax = c.ecx;  // 00022B5D mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00022B5F cdq
    c.edx = c.edx & 0x1Fu;  // 00022B60 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00022B63 add eax, edx
    c.edx = R32(c.esi);  // 00022B65 mov edx, [esi]
    c.edx = R32(c.edx + 0x54u);  // 00022B67 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00022B6A and ecx, 0x1F
    c.ebp = c.ebp << (c.ecx & 31);  // 00022B6D shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00022B6F sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00022B75 jz 0x00022B7F
        c.eax = R32(c.ebx);  // 00022B77 mov eax, [ebx]
        c.ecx = R32(c.eax);  // 00022B79 mov ecx, [eax]
        c.ecx = c.ecx + c.eax;  // 00022B7B add ecx, eax
        W32(c.ebx, c.ecx);  // 00022B7D mov [ebx], ecx
    }
    c.eax = R32(c.esi + 0x4u);  // 00022B7F mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00022B82 mov ecx, [eax+0x28]
    c.edi = c.edi + 1u;  // 00022B85 inc edi
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_00022B41;  // 00022B88 jl 0x00022B41
    c.ebp = Pop(c);  // 00022B8A pop ebp
loc_00022B8B:
    c.edi = Pop(c);  // 00022B8B pop edi
    c.esi = Pop(c);  // 00022B8C pop esi
    c.ebx = Pop(c);  // 00022B8D pop ebx
    return Ret(c, 0x14);  // 00022B8E ret 0x14
}
}  // namespace decomp::exact
DECOMP_FUNC(00022B20) { decomp::exact::NAL_CodNote_SkipBlock(ctx); }
namespace decomp::exact {
// SlotTable_Release (ecx the table, the slot; ret 4): the object in the slot (+4 on) released through its own
// virtual (+8) and the slot cleared
static void SlotTable_Release(X86Context& c) {
    Push(c, c.esi);  // 00025200 push esi
    Push(c, c.edi);  // 00025201 push edi
    c.edi = R32(c.esp + 0xCu);  // 00025202 mov edi, [esp+0x0C]
    c.esi = c.ecx;  // 00025206 mov esi, ecx
    c.eax = R32(c.esi + c.edi * 4 + 0x4u);  // 00025208 mov eax, [esi+edi*4+0x04]
    if (c.eax != 0) {  // 0002520E jz 0x0002521E
        c.edx = R32(c.esi);  // 00025210 mov edx, [esi]
        Push(c, c.eax);  // 00025212 push eax
        CallAt(c, R32(c.edx + 0x8u), 0x00025216);  // 00025213 call [edx+0x08]
        W32(c.esi + c.edi * 4 + 0x4u, 0x0u);  // 00025216 mov dword ptr [esi+edi*4+0x04], 0x00
    }
    c.edi = Pop(c);  // 0002521E pop edi
    c.esi = Pop(c);  // 0002521F pop esi
    return Ret(c, 0x4);  // 00025220 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00025200) { decomp::exact::SlotTable_Release(ctx); }

// ---- from eng_small5.cpp ----
// Small engine helpers (messages, parsing, keys, client, script, animation and text) in 0x2A0000-0x2F3FFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small5.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

}  // namespace
}  // namespace
// ---- from nal_anim.cpp ----
// The NAL animation library: its managers' lookups and releases, the anim objects' destructors, the registered
// channel classes and the player's bindings.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {

namespace {
constexpr uint32_t kFreeAligned = 0x000939B0;  // its free (cdecl)

// a virtual call: the object in ecx, the function at its vtable's offset, eax as the game's call site leaves it
uint32_t VirtualEax(uint32_t obj, uint32_t offset, uint32_t eax, std::initializer_list<uint32_t> args) {
    return CallRegs(at<uint32_t>(at<uint32_t>(obj, 0), offset), {{&X86Context::ecx, obj}, {&X86Context::eax, eax}},
                    args);
}

// the same with the vtable in eax, as most call sites leave it
uint32_t Virtual(uint32_t obj, uint32_t offset, std::initializer_list<uint32_t> args) {
    return VirtualEax(obj, offset, at<uint32_t>(obj, 0), args);
}
}  // namespace

// the deleting destructors of NAL_AnimTrack (0x87420), NAL_AnimPlayer (0x8ED50) and NAL_StreamedAnim (0x8E370):
// the destructor, then the free when flags bit 0 is set; self
uint32_t NAL_DeletingDtor(uint32_t self, uint32_t flags, uint32_t dtor) {
    CallRegs(dtor, {{&X86Context::ecx, self}}, {});
    if (flags & 1) Call(kFreeAligned, {self});
    return self;
}

// NAL_AnimPlayer_AddBinding: a binding (0x10 bytes: a, b, then two zeros) appended to the player's (ecx) list
// (+8 first, +0xc last, linked at +0xc); the binding
uint32_t NAL_AnimPlayer_AddBinding(uint32_t self, uint32_t a, uint32_t b) {
    const uint32_t p = Call(kAlloc, {0x10, 4, 0});
    at<uint32_t>(p, 0x00) = a;
    at<uint32_t>(p, 0x04) = b;
    at<uint32_t>(p, 0x08) = 0;
    at<uint32_t>(p, 0x0C) = 0;
    const uint32_t last = at<uint32_t>(self, 0x0C);
    if (last != 0) {
        at<uint32_t>(last, 0x0C) = p;
        at<uint32_t>(self, 0x0C) = p;
    } else {
        at<uint32_t>(self, 0x08) = p;
        at<uint32_t>(self, 0x0C) = p;
    }
    return p;
}

namespace {

}  // namespace


namespace {

}  // namespace

// NAL_Skeleton_BoneTransform: a bone's (third argument) transform for the pose (ecx) into out: its translation
// (+0x24) and rotation (+0x28) from the skeleton's (the pose's +0) static data (+0xb0) when its flags (+0x20) bits 0
// and 1 say so, from the pose's data (+8) otherwise, times its parent's (+0x2c, none when negative) the same way
void NAL_Skeleton_BoneTransform(uint32_t pose, uint32_t out, uint32_t bone) {
    const uint32_t skel = at<uint32_t>(pose, 0);
    const uint32_t entry = at<uint32_t>(skel, 0x74) + bone * 0x30;
    const uint32_t flags = at<uint32_t>(entry, 0x20);
    const uint32_t pos = at<uint32_t>(entry, 0x24) + ((flags & 1) ? at<uint32_t>(skel, 0xB0) : at<uint32_t>(pose, 0x08));
    GuestArray<uint32_t, 8> local({});
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(local.addr(), 0x10 + i) = at<uint32_t>(pos, i);
    const uint32_t rot = at<uint32_t>(entry, 0x28) + ((flags & 2) ? at<uint32_t>(skel, 0xB0) : at<uint32_t>(pose, 0x08));
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(local.addr(), i) = at<uint32_t>(rot, i);
    const uint32_t parent = at<uint32_t>(entry, 0x2C);
    if (int32_t(parent) >= 0) {
        GuestArray<uint32_t, 8> up({});
        GuestArray<uint32_t, 8> product({});
        NAL_Skeleton_BoneTransform(pose, up.addr(), parent);
        for (uint32_t i = 0; i < 32; i += 4) at<uint32_t>(local.addr(), i) = at<uint32_t>(product.addr(), i);
    }
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out, i) = at<uint32_t>(local.addr(), i);
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(out, 0x10 + i) = at<uint32_t>(local.addr(), 0x10 + i);
    for (int i = 0; i < 4; i++) t_ctx->xmm[0].u[i] = 0;
    t_ctx->xmm[0].u[0] = at<uint32_t>(out, 0x18);
}


namespace {

}  // namespace

}  // namespace


// the managers' ForEachPass (NalManagerKey8 0x25230, AnimManager 0x25750): this in ecx; notify, the context and the
// passes popped by the callee. For each pass 1..passes, every item of the manager's iterator (its +0x14 virtual; +4
// restart, +8 more, +0x10 current, +4 skip, +0xc next) given to the manager's +0x20 virtual with the pass and the
// context; a result of 0 with notify set calls the manager's +4 virtual. The iterator is deleted at the end.
// Register for register: the item's words are copied into the frame as the game does
namespace decomp::exact {
using namespace regs;
static void NalManagerKey8_ForEachPass(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x20u;  // 00025230 sub esp, 0x20
    Push(c, c.ebx);  // 00025233 push ebx
    Push(c, c.esi);  // 00025234 push esi
    Push(c, c.edi);  // 00025235 push edi
    c.edi = c.ecx;  // 00025236 mov edi, ecx
    c.eax = R32(c.edi);  // 00025238 mov eax, [edi]
    CallAt(c, R32(c.eax + 0x14u), 0x0002523D);  // 0002523A call [eax+0x14]
    c.esi = c.eax;  // 0002523D mov esi, eax
    c.eax = R32(c.esp + 0x38u);  // 0002523F mov eax, [esp+0x38]
    c.ebx = 0x1u;  // 00025243 mov ebx, 0x01
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_000252F4;  // 0002524A jl 0x000252F4
    Push(c, c.ebp);  // 00025250 push ebp
loc_00025251:
    c.edx = R32(c.esi);  // 00025251 mov edx, [esi]
    c.ecx = c.esi;  // 00025253 mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x00025258);  // 00025255 call [edx+0x04]
    c.eax = R32(c.esi);  // 00025258 mov eax, [esi]
    c.ecx = c.esi;  // 0002525A mov ecx, esi
    CallAt(c, R32(c.eax + 0x8u), 0x0002525F);  // 0002525C call [eax+0x08]
    if ((c.eax & 0xFF) == 0) goto loc_000252E6;  // 00025261 jz 0x000252E6
loc_00025267:
    c.edx = R32(c.esi);  // 00025267 mov edx, [esi]
    c.ecx = c.esi;  // 00025269 mov ecx, esi
    CallAt(c, R32(c.edx + 0x10u), 0x0002526E);  // 0002526B call [edx+0x10]
    c.ecx = R32(c.eax + 0x8u);  // 0002526E mov ecx, [eax+0x08]
    W32(c.esp + 0x10u, c.ecx);  // 00025271 mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0xCu);  // 00025275 mov edx, [eax+0x0C]
    W32(c.esp + 0x14u, c.edx);  // 00025278 mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x10u);  // 0002527C mov ecx, [eax+0x10]
    W32(c.esp + 0x18u, c.ecx);  // 0002527F mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x14u);  // 00025283 mov edx, [eax+0x14]
    W32(c.esp + 0x1Cu, c.edx);  // 00025286 mov [esp+0x1C], edx
    c.ecx = R32(c.eax + 0x18u);  // 0002528A mov ecx, [eax+0x18]
    W32(c.esp + 0x20u, c.ecx);  // 0002528D mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x1Cu);  // 00025291 mov edx, [eax+0x1C]
    W32(c.esp + 0x24u, c.edx);  // 00025294 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x20u);  // 00025298 mov ecx, [eax+0x20]
    W32(c.esp + 0x28u, c.ecx);  // 0002529B mov [esp+0x28], ecx
    c.ecx = R32(c.esp + 0x38u);  // 0002529F mov ecx, [esp+0x38]
    c.edx = R32(c.eax + 0x24u);  // 000252A3 mov edx, [eax+0x24]
    Push(c, c.ecx);  // 000252A6 push ecx
    Push(c, c.ebx);  // 000252A7 push ebx
    W32(c.esp + 0x34u, c.edx);  // 000252A8 mov [esp+0x34], edx
    c.edx = R32(c.edi);  // 000252AC mov edx, [edi]
    Push(c, c.eax);  // 000252AE push eax
    c.ecx = c.edi;  // 000252AF mov ecx, edi
    CallAt(c, R32(c.edx + 0x20u), 0x000252B4);  // 000252B1 call [edx+0x20]
    c.ebp = c.eax;  // 000252B4 mov ebp, eax
    ua = c.ebp;
    c.ecx = c.esi;  // 000252B8 mov ecx, esi
    if (int32_t(ua) <= 0) {  // 000252BA jnle 0x000252C3
        c.edx = R32(c.esi);  // 000252BC mov edx, [esi]
        CallAt(c, R32(c.edx + 0x4u), 0x000252C1);  // 000252BE call [edx+0x04]
        goto loc_000252C8;  // 000252C1 jmp 0x000252C8
    }
    c.eax = R32(c.esi);  // 000252C3 mov eax, [esi]
    CallAt(c, R32(c.eax + 0xCu), 0x000252C8);  // 000252C5 call [eax+0x0C]
loc_000252C8:
    if (c.ebp != 0) goto loc_000252DB;  // 000252CA jnz 0x000252DB
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x34u)));  // 000252CC mov al, byte ptr [esp+0x34]
    if ((c.eax & 0xFF) == 0) goto loc_000252DB;  // 000252D2 jz 0x000252DB
    c.edx = R32(c.edi);  // 000252D4 mov edx, [edi]
    c.ecx = c.edi;  // 000252D6 mov ecx, edi
    CallAt(c, R32(c.edx + 0x4u), 0x000252DB);  // 000252D8 call [edx+0x04]
loc_000252DB:
    c.eax = R32(c.esi);  // 000252DB mov eax, [esi]
    c.ecx = c.esi;  // 000252DD mov ecx, esi
    CallAt(c, R32(c.eax + 0x8u), 0x000252E2);  // 000252DF call [eax+0x08]
    if ((c.eax & 0xFF) != 0) goto loc_00025267;  // 000252E4 jnz 0x00025267
loc_000252E6:
    c.eax = R32(c.esp + 0x3Cu);  // 000252E6 mov eax, [esp+0x3C]
    c.ebx = c.ebx + 1u;  // 000252EA inc ebx
    if (int32_t(c.ebx) <= int32_t(c.eax)) goto loc_00025251;  // 000252ED jle 0x00025251
    c.ebp = Pop(c);  // 000252F3 pop ebp
loc_000252F4:
    if (c.esi != 0) {  // 000252F6 jz 0x00025300
        c.edx = R32(c.esi);  // 000252F8 mov edx, [esi]
        Push(c, 0x1u);  // 000252FA push 0x01
        c.ecx = c.esi;  // 000252FC mov ecx, esi
        CallAt(c, R32(c.edx), 0x00025300);  // 000252FE call [edx]
    }
    c.edi = Pop(c);  // 00025300 pop edi
    c.esi = Pop(c);  // 00025301 pop esi
    c.ebx = Pop(c);  // 00025302 pop ebx
    c.esp = c.esp + 0x20u;  // 00025303 add esp, 0x20
    return Ret(c, 0xC);  // 00025306 ret 0x0C
}
}  // namespace decomp::exact
DECOMP_FUNC(00025230) { decomp::exact::NalManagerKey8_ForEachPass(ctx); }

// AnimManager_ForEachPass: this in ecx, notify, the context and the passes popped by the callee
namespace decomp::exact {
}  // namespace decomp::exact
namespace decomp::exact {
static void AnimManager_ForEachPass(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x20u;  // 00025750 sub esp, 0x20
    Push(c, c.ebx);  // 00025753 push ebx
    Push(c, c.esi);  // 00025754 push esi
    Push(c, c.edi);  // 00025755 push edi
    c.edi = c.ecx;  // 00025756 mov edi, ecx
    c.eax = R32(c.edi);  // 00025758 mov eax, [edi]
    CallAt(c, R32(c.eax + 0x14u), 0x0002575D);  // 0002575A call [eax+0x14]
    c.esi = c.eax;  // 0002575D mov esi, eax
    c.eax = R32(c.esp + 0x38u);  // 0002575F mov eax, [esp+0x38]
    c.ebx = 0x1u;  // 00025763 mov ebx, 0x01
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_00025814;  // 0002576A jl 0x00025814
    Push(c, c.ebp);  // 00025770 push ebp
loc_00025771:
    c.edx = R32(c.esi);  // 00025771 mov edx, [esi]
    c.ecx = c.esi;  // 00025773 mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x00025778);  // 00025775 call [edx+0x04]
    c.eax = R32(c.esi);  // 00025778 mov eax, [esi]
    c.ecx = c.esi;  // 0002577A mov ecx, esi
    CallAt(c, R32(c.eax + 0x8u), 0x0002577F);  // 0002577C call [eax+0x08]
    if ((c.eax & 0xFF) == 0) goto loc_00025806;  // 00025781 jz 0x00025806
loc_00025787:
    c.edx = R32(c.esi);  // 00025787 mov edx, [esi]
    c.ecx = c.esi;  // 00025789 mov ecx, esi
    CallAt(c, R32(c.edx + 0x10u), 0x0002578E);  // 0002578B call [edx+0x10]
    c.ecx = R32(c.eax + 0x10u);  // 0002578E mov ecx, [eax+0x10]
    W32(c.esp + 0x10u, c.ecx);  // 00025791 mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x14u);  // 00025795 mov edx, [eax+0x14]
    W32(c.esp + 0x14u, c.edx);  // 00025798 mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x18u);  // 0002579C mov ecx, [eax+0x18]
    W32(c.esp + 0x18u, c.ecx);  // 0002579F mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x1Cu);  // 000257A3 mov edx, [eax+0x1C]
    W32(c.esp + 0x1Cu, c.edx);  // 000257A6 mov [esp+0x1C], edx
    c.ecx = R32(c.eax + 0x20u);  // 000257AA mov ecx, [eax+0x20]
    W32(c.esp + 0x20u, c.ecx);  // 000257AD mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x24u);  // 000257B1 mov edx, [eax+0x24]
    W32(c.esp + 0x24u, c.edx);  // 000257B4 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x28u);  // 000257B8 mov ecx, [eax+0x28]
    W32(c.esp + 0x28u, c.ecx);  // 000257BB mov [esp+0x28], ecx
    c.ecx = R32(c.esp + 0x38u);  // 000257BF mov ecx, [esp+0x38]
    c.edx = R32(c.eax + 0x2Cu);  // 000257C3 mov edx, [eax+0x2C]
    Push(c, c.ecx);  // 000257C6 push ecx
    Push(c, c.ebx);  // 000257C7 push ebx
    W32(c.esp + 0x34u, c.edx);  // 000257C8 mov [esp+0x34], edx
    c.edx = R32(c.edi);  // 000257CC mov edx, [edi]
    Push(c, c.eax);  // 000257CE push eax
    c.ecx = c.edi;  // 000257CF mov ecx, edi
    CallAt(c, R32(c.edx + 0x20u), 0x000257D4);  // 000257D1 call [edx+0x20]
    c.ebp = c.eax;  // 000257D4 mov ebp, eax
    ua = c.ebp;
    c.ecx = c.esi;  // 000257D8 mov ecx, esi
    if (int32_t(ua) <= 0) {  // 000257DA jnle 0x000257E3
        c.edx = R32(c.esi);  // 000257DC mov edx, [esi]
        CallAt(c, R32(c.edx + 0x4u), 0x000257E1);  // 000257DE call [edx+0x04]
        goto loc_000257E8;  // 000257E1 jmp 0x000257E8
    }
    c.eax = R32(c.esi);  // 000257E3 mov eax, [esi]
    CallAt(c, R32(c.eax + 0xCu), 0x000257E8);  // 000257E5 call [eax+0x0C]
loc_000257E8:
    if (c.ebp != 0) goto loc_000257FB;  // 000257EA jnz 0x000257FB
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x34u)));  // 000257EC mov al, byte ptr [esp+0x34]
    if ((c.eax & 0xFF) == 0) goto loc_000257FB;  // 000257F2 jz 0x000257FB
    c.edx = R32(c.edi);  // 000257F4 mov edx, [edi]
    c.ecx = c.edi;  // 000257F6 mov ecx, edi
    CallAt(c, R32(c.edx + 0x4u), 0x000257FB);  // 000257F8 call [edx+0x04]
loc_000257FB:
    c.eax = R32(c.esi);  // 000257FB mov eax, [esi]
    c.ecx = c.esi;  // 000257FD mov ecx, esi
    CallAt(c, R32(c.eax + 0x8u), 0x00025802);  // 000257FF call [eax+0x08]
    if ((c.eax & 0xFF) != 0) goto loc_00025787;  // 00025804 jnz 0x00025787
loc_00025806:
    c.eax = R32(c.esp + 0x3Cu);  // 00025806 mov eax, [esp+0x3C]
    c.ebx = c.ebx + 1u;  // 0002580A inc ebx
    if (int32_t(c.ebx) <= int32_t(c.eax)) goto loc_00025771;  // 0002580D jle 0x00025771
    c.ebp = Pop(c);  // 00025813 pop ebp
loc_00025814:
    if (c.esi != 0) {  // 00025816 jz 0x00025820
        c.edx = R32(c.esi);  // 00025818 mov edx, [esi]
        Push(c, 0x1u);  // 0002581A push 0x01
        c.ecx = c.esi;  // 0002581C mov ecx, esi
        CallAt(c, R32(c.edx), 0x00025820);  // 0002581E call [edx]
    }
    c.edi = Pop(c);  // 00025820 pop edi
    c.esi = Pop(c);  // 00025821 pop esi
    c.ebx = Pop(c);  // 00025822 pop ebx
    c.esp = c.esp + 0x20u;  // 00025823 add esp, 0x20
    return Ret(c, 0xC);  // 00025826 ret 0x0C
}
}  // namespace decomp::exact
DECOMP_FUNC(00025750) { decomp::exact::AnimManager_ForEachPass(ctx); }


// ---- from nal_codec.cpp ----
// The NAL animation library's channel codecs: the channel classes' state, fixup and skip steps and the small
// value conversions they use.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

void ClearUpper(int r) { t_ctx->xmm[r].u[1] = t_ctx->xmm[r].u[2] = t_ctx->xmm[r].u[3] = 0; }
}  // namespace

}  // namespace

namespace decomp {

}  // namespace


// ---- from xanim.cpp ----
// The animation trees (AnimTree) and their animations' data (XAnim).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// calls made at the game's stack depth (esp as the game has it at the call), for callees whose results depend on it
struct GameEsp {
    uint32_t saved;
    explicit GameEsp(uint32_t esp) : saved(t_ctx->esp) { t_ctx->esp = esp; }
    ~GameEsp() { t_ctx->esp = saved; }
    GameEsp(const GameEsp&) = delete;
    GameEsp& operator=(const GameEsp&) = delete;
};

}  // namespace

}  // namespace

namespace decomp::exact {
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
[[maybe_unused]] static inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
[[maybe_unused]] static inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}
// AnimTree_CalcPose_r (cdecl: node, dst, src, a3, a4, min level; the tree info at 0x928588): node `index` into the
// pose dst. A node without anim data first loses its anim's track (+0x1c of the 0x965d00 entry; released through its
// vtable, inside the info's memory context (+0x10, -1 none: 0x28f6c0 / 0x28c690 around it)). A leaf samples its track
// (0x881c0 at the anim's frame + time (+8 + +0, +0xa + +4), dst, src; AL its clip's root motion flag, +0x34 bit 1),
// or copies src without one (0x86e50). Other nodes take their weighted children (weight +0x14, not 0): first the
// normal ones (node flag +0x34 bit 4 clear), then the additive ones on top. One such child is evaluated straight into
// dst (the additive one over dst); several have their weights (in the frame's arrays) divided by their sum, the last
// evaluated into a pose object (0x87ad0) and each one before blended in (0x87890) at its weight over the weight left,
// the result copied to dst; a3 and a4 are 0 and 1 for those. AL the normal children's root motion flag; the rest of
// eax as the game leaves it. esp the function's entry esp
static void AnimTree_CalcPose_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xB8u;  // 002BEB60 sub esp, 0xB8
    c.edx = R32(0x928588u);  // 002BEB66 mov edx, [0x00928588]
    c.ecx = R32(c.edx + 0x8u);  // 002BEB6C mov ecx, [edx+0x08]
    Push(c, c.ebx);  // 002BEB6F push ebx
    Push(c, c.ebp);  // 002BEB70 push ebp
    c.ebp = R32(c.esp + 0xC4u);  // 002BEB71 mov ebp, [esp+0xC4]
    c.ecx = c.ecx + 0x4u;  // 002BEB78 add ecx, 0x04
    Push(c, c.esi);  // 002BEB7B push esi
    ua = c.ebp; ub = R32(c.ecx);
    Push(c, c.edi);  // 002BEB7E push edi
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 002BEB7F mov byte ptr [esp+0x13], 0x00
    c.eax = c.ebp;  // 002BEB84 mov eax, ebp
    if (ua >= ub) {  // 002BEB86 jb 0x002BEB8A
        c.eax = 0u;  // 002BEB88 xor eax, eax
    }
    c.esi = R32(c.ecx + 0x4u);  // 002BEB8A mov esi, [ecx+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002BEB8D imul eax, eax, 0x38
    c.eax = c.eax + c.esi;  // 002BEB90 add eax, esi
    c.esi = c.eax;  // 002BEB92 mov esi, eax
    c.eax = R32(c.esi + 0x24u);  // 002BEB94 mov eax, [esi+0x24]
    ua = c.eax;
    W32(c.esp + 0x18u, c.esi);  // 002BEB99 mov [esp+0x18], esi
    if (ua != 0) goto loc_002BEC47;  // 002BEB9D jnz 0x002BEC47
    c.eax = uint32_t(R16(c.edx + c.ebp * 2 + 0x18u));  // 002BEBA3 movzx eax, word ptr [edx+ebp*2+0x18]
    c.eax = c.eax + c.eax * 2;  // 002BEBA8 lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 002BEBAB shl eax, 0x04
    c.ecx = R32(c.eax + 0x965D1Cu);  // 002BEBAE mov ecx, [eax+0x965D1C]
    if (c.ecx == 0) goto loc_002BEC47;  // 002BEBB6 jz 0x002BEC47
    c.edi = R32(c.edx + 0x10u);  // 002BEBBC mov edi, [edx+0x10]
    if (c.edi != 0xFFFFFFFFu) {  // 002BEBC2 jz 0x002BEBF0
        SetLow8(c.eax, uint32_t(R8(0x95F5D0u)));  // 002BEBC4 mov al, byte ptr [0x0095F5D0]
        c.esi = R32(0x95F638u);  // 002BEBC9 mov esi, [0x0095F638]
        W8(0x95F5D1u, uint8_t(0x0u));  // 002BEBCF mov byte ptr [0x0095F5D1], 0x00
        W8(0x95F5D0u, uint8_t(0x1u));  // 002BEBD6 mov byte ptr [0x0095F5D0], 0x01
        SetLow8(c.ebx, (c.eax & 0xFF));  // 002BEBDD mov bl, al
        CallAt(c, 0x0028F6C0, 0x002BEBE4);  // 002BEBDF call 0x0028F6C0
        c.esi = R32(c.esp + 0x18u);  // 002BEBE4 mov esi, [esp+0x18]
        c.edx = R32(0x928588u);  // 002BEBE8 mov edx, [0x00928588]
        goto loc_002BEBF4;  // 002BEBEE jmp 0x002BEBF4
    }
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x30u)));  // 002BEBF0 mov bl, byte ptr [esp+0x30]
loc_002BEBF4:
    c.eax = uint32_t(R16(c.edx + c.ebp * 2 + 0x18u));  // 002BEBF4 movzx eax, word ptr [edx+ebp*2+0x18]
    c.ecx = c.eax + c.eax * 2;  // 002BEBF9 lea ecx, [eax+eax*2]
    c.ecx = c.ecx << 4u;  // 002BEBFC shl ecx, 0x04
    c.ecx = R32(c.ecx + 0x965D1Cu);  // 002BEBFF mov ecx, [ecx+0x965D1C]
    if (c.ecx != 0) {  // 002BEC07 jz 0x002BEC15
        c.edx = R32(c.ecx);  // 002BEC09 mov edx, [ecx]
        Push(c, 0x1u);  // 002BEC0B push 0x01
        CallAt(c, R32(c.edx), 0x002BEC0F);  // 002BEC0D call [edx]
        c.edx = R32(0x928588u);  // 002BEC0F mov edx, [0x00928588]
    }
    c.eax = uint32_t(R16(c.edx + c.ebp * 2 + 0x18u));  // 002BEC15 movzx eax, word ptr [edx+ebp*2+0x18]
    c.eax = c.eax + c.eax * 2;  // 002BEC1A lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 002BEC1D shl eax, 0x04
    ua = c.edi; ub = 0xFFFFFFFFu;
    W32(c.eax + 0x965D1Cu, 0x0u);  // 002BEC23 mov dword ptr [eax+0x965D1C], 0x00
    if (ua == ub) goto loc_002BEC47;  // 002BEC2D jz 0x002BEC47
    c.edx = R32(0x95F638u);  // 002BEC2F mov edx, [0x0095F638]
    W8(0x95F5D1u, uint8_t(0x0u));  // 002BEC35 mov byte ptr [0x0095F5D1], 0x00
    W8(0x95F5D0u, uint8_t((c.ebx & 0xFF)));  // 002BEC3C mov byte ptr [0x0095F5D0], bl
    CallAt(c, 0x0028C690, 0x002BEC47);  // 002BEC42 call 0x0028C690
loc_002BEC47:
    c.edi = uint32_t(R16(c.esi + 0x20u));  // 002BEC47 movzx edi, word ptr [esi+0x20]
    ua = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 002BEC4D mov [esp+0x14], edi
    if (ua == 0) {  // 002BEC51 jnz 0x002BECFD
        c.ecx = R32(0x928588u);  // 002BEC57 mov ecx, [0x00928588]
        c.eax = uint32_t(R16(c.ecx + c.ebp * 2 + 0x18u));  // 002BEC5D movzx eax, word ptr [ecx+ebp*2+0x18]
        c.eax = c.eax + c.eax * 2;  // 002BEC62 lea eax, [eax+eax*2]
        c.eax = c.eax << 4u;  // 002BEC65 shl eax, 0x04
        c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x965D08u)))));  // 002BEC68 movsx edx, word ptr [eax+0x965D08]
        c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x965D0Au)))));  // 002BEC6F movsx ecx, word ptr [eax+0x965D0A]
        c.esi = R32(c.eax + 0x965D1Cu);  // 002BEC76 mov esi, [eax+0x965D1C]
        ua = c.esi;
        c.xmm[0].f[0] = float(int32_t(c.edx));  // 002BEC7E cvtsi2ss xmm0, edx
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x965D00u));  // 002BEC82 addss xmm0, [eax+0x965D00]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002BEC8A movss [esp+0x24], xmm0
        c.xmm[0].f[0] = float(int32_t(c.ecx));  // 002BEC90 cvtsi2ss xmm0, ecx
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x965D04u));  // 002BEC94 addss xmm0, [eax+0x965D04]
        c.ecx = R32(c.esp + 0xD0u);  // 002BEC9C mov ecx, [esp+0xD0]
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002BECA3 movss [esp+0x2C], xmm0
        if (ua != 0) {  // 002BECA9 jz 0x002BECE3
            c.edx = R32(c.esp + 0xE0u);  // 002BECAB mov edx, [esp+0xE0]
            c.eax = R32(c.esp + 0xD4u);  // 002BECB2 mov eax, [esp+0xD4]
            Push(c, c.edi);  // 002BECB9 push edi
            Push(c, c.edx);  // 002BECBA push edx
            c.edx = R32(c.esp + 0x34u);  // 002BECBB mov edx, [esp+0x34]
            Push(c, c.eax);  // 002BECBF push eax
            c.eax = R32(c.esp + 0x30u);  // 002BECC0 mov eax, [esp+0x30]
            Push(c, c.ecx);  // 002BECC4 push ecx
            Push(c, c.edx);  // 002BECC5 push edx
            Push(c, c.eax);  // 002BECC6 push eax
            c.ecx = c.esi;  // 002BECC7 mov ecx, esi
            CallAt(c, 0x000881C0, 0x002BECCE);  // 002BECC9 call 0x000881C0
            c.ecx = R32(c.esi + 0x10u);  // 002BECCE mov ecx, [esi+0x10]
            c.eax = R32(c.ecx + 0x34u);  // 002BECD1 mov eax, [ecx+0x34]
            c.edi = Pop(c);  // 002BECD4 pop edi
            c.esi = Pop(c);  // 002BECD5 pop esi
            c.eax = c.eax >> 1u;  // 002BECD6 shr eax, 0x01
            c.ebp = Pop(c);  // 002BECD8 pop ebp
            SetLow8(c.eax, (c.eax & 0xFF) & 0x1u);  // 002BECD9 and al, 0x01
            c.ebx = Pop(c);  // 002BECDB pop ebx
            c.esp = c.esp + 0xB8u;  // 002BECDC add esp, 0xB8
            return Ret(c);  // 002BECE2 ret
        }
        c.edx = R32(c.esp + 0xD4u);  // 002BECE3 mov edx, [esp+0xD4]
        Push(c, c.edx);  // 002BECEA push edx
        CallAt(c, 0x00086E50, 0x002BECF0);  // 002BECEB call 0x00086E50
        c.edi = Pop(c);  // 002BECF0 pop edi
        c.esi = Pop(c);  // 002BECF1 pop esi
        c.ebp = Pop(c);  // 002BECF2 pop ebp
        SetLow8(c.eax, 0u);  // 002BECF3 xor al, al
        c.ebx = Pop(c);  // 002BECF5 pop ebx
        c.esp = c.esp + 0xB8u;  // 002BECF6 add esp, 0xB8
        return Ret(c);  // 002BECFC ret
    }
    c.ebp = 0u;  // 002BECFD xor ebp, ebp
    ua = c.edi;
    W8(c.esp + 0x12u, uint8_t(0x0u));  // 002BED01 mov byte ptr [esp+0x12], 0x00
    W32(c.esp + 0x1Cu, c.ebp);  // 002BED06 mov [esp+0x1C], ebp
    if (int32_t(ua) <= 0) goto loc_002BF254;  // 002BED0A jle 0x002BF254
    c.eax = R32(c.esp + 0x18u);  // 002BED10 mov eax, [esp+0x18]
    c.edx = uint32_t(R16(c.eax + 0x36u));  // 002BED14 movzx edx, word ptr [eax+0x36]
    c.ebx = R32(0x928588u);  // 002BED18 mov ebx, [0x00928588]
    c.esi = c.ebx + c.edx * 2 + 0x18u;  // 002BED1E lea esi, [ebx+edx*2+0x18]
loc_002BED22:
    SetLow16(c.eax, uint32_t(R16(c.esi)));  // 002BED22 mov ax, word ptr [esi]
    if ((c.eax & 0xFFFF) == 0) goto loc_002BED68;  // 002BED28 jz 0x002BED68
    c.xmm[1] = X86Xmm{};  // 002BED2A xorps xmm1, xmm1
    c.eax = (c.eax & 0xFFFF);  // 002BED2D movzx eax, ax
    c.ecx = c.eax + c.eax * 2;  // 002BED30 lea ecx, [eax+eax*2]
    c.ecx = c.ecx << 4u;  // 002BED33 shl ecx, 0x04
    LoadSS(c, 2, R32(c.ecx + 0x965D14u));  // 002BED36 movss xmm2, dword ptr [ecx+0x965D14]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[1].f[0]));  // 002BED41 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 002BED45 movss [esp+0x24], xmm2
    if (!EvenParity(ua & ub)) goto loc_002BED68;  // 002BED4B jnp 0x002BED68
    c.eax = R32(c.ebx + 0x8u);  // 002BED4D mov eax, [ebx+0x08]
    c.eax = c.eax + 0x4u;  // 002BED50 add eax, 0x04
    ua = c.edx; ub = R32(c.eax);
    c.ecx = c.edx;  // 002BED55 mov ecx, edx
    if (ua >= ub) {  // 002BED57 jb 0x002BED5B
        c.ecx = 0u;  // 002BED59 xor ecx, ecx
    }
    c.eax = R32(c.eax + 0x4u);  // 002BED5B mov eax, [eax+0x04]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x38u));  // 002BED5E imul ecx, ecx, 0x38
    if ((uint32_t(R8(c.eax + c.ecx * 1 + 0x34u)) & 0x10u) == 0) goto loc_002BED7A;  // 002BED66 jz 0x002BED7A
loc_002BED68:
    c.ebp = c.ebp + 1u;  // 002BED68 inc ebp
    c.esi = c.esi + 0x2u;  // 002BED69 add esi, 0x02
    c.edx = c.edx + 1u;  // 002BED6C inc edx
    if (int32_t(c.ebp) < int32_t(c.edi)) goto loc_002BED22;  // 002BED6F jl 0x002BED22
    W32(c.esp + 0x1Cu, c.ebp);  // 002BED71 mov [esp+0x1C], ebp
    goto loc_002BF254;  // 002BED75 jmp 0x002BF254
loc_002BED7A:
    c.eax = R32(c.esp + 0x14u);  // 002BED7A mov eax, [esp+0x14]
    c.edi = c.ebp + 0x1u;  // 002BED7E lea edi, [ebp+0x01]
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x1Cu, c.ebp);  // 002BED83 mov [esp+0x1C], ebp
    if (int32_t(ua) >= int32_t(ub)) goto loc_002BF215;  // 002BED87 jnl 0x002BF215
    goto loc_002BEDA0;  // 002BED8D jmp 0x002BEDA0
loc_002BED8F:
    c.ebx = R32(0x928588u);  // 002BED8F mov ebx, [0x00928588]
    goto loc_002BEDA0;  // 002BED95 jmp 0x002BEDA0
loc_002BEDA0:
    c.ecx = R32(c.esp + 0x18u);  // 002BEDA0 mov ecx, [esp+0x18]
    c.ecx = uint32_t(R16(c.ecx + 0x36u));  // 002BEDA4 movzx ecx, word ptr [ecx+0x36]
    W32(c.esp + 0x28u, c.ecx);  // 002BEDA8 mov [esp+0x28], ecx
    c.ecx = c.ecx + c.edi;  // 002BEDAC add ecx, edi
    SetLow16(c.eax, uint32_t(R16(c.ebx + c.ecx * 2 + 0x18u)));  // 002BEDAE mov ax, word ptr [ebx+ecx*2+0x18]
    if ((c.eax & 0xFFFF) == 0) goto loc_002BF200;  // 002BEDB6 jz 0x002BF200
    c.eax = (c.eax & 0xFFFF);  // 002BEDBC movzx eax, ax
    c.edx = c.eax + c.eax * 2;  // 002BEDBF lea edx, [eax+eax*2]
    c.edx = c.edx << 4u;  // 002BEDC2 shl edx, 0x04
    LoadSS(c, 0, R32(c.edx + 0x965D14u));  // 002BEDC5 movss xmm0, dword ptr [edx+0x965D14]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002BEDD0 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002BF200;  // 002BEDD4 jnp 0x002BF200
    c.eax = c.ecx;  // 002BEDDA mov eax, ecx
    c.ecx = R32(0x928588u);  // 002BEDDC mov ecx, [0x00928588]
    c.ebx = R32(c.ecx + 0x8u);  // 002BEDE2 mov ebx, [ecx+0x08]
    if (c.eax >= R32(c.ebx + 0x4u)) {  // 002BEDE8 jb 0x002BEDEC
        c.eax = 0u;  // 002BEDEA xor eax, eax
    }
    c.edx = R32(c.ebx + 0x8u);  // 002BEDEC mov edx, [ebx+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002BEDEF imul eax, eax, 0x38
    if ((uint32_t(R8(c.eax + c.edx * 1 + 0x34u)) & 0x10u) != 0) goto loc_002BF200;  // 002BEDF7 jnz 0x002BF200
    c.edx = R32(c.esp + 0x14u);  // 002BEDFD mov edx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.edi);  // 002BEE01 mov [esp+0x3C], edi
    c.edi = c.edi + 1u;  // 002BEE05 inc edi
    c.eax = c.edx;  // 002BEE06 mov eax, edx
    c.eax = c.eax - c.edi;  // 002BEE08 sub eax, edi
    ua = c.eax; ub = 0x4u;
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 002BEE0D movss [esp+0x58], xmm2
    W32(c.esp + 0x38u, c.ebp);  // 002BEE13 mov [esp+0x38], ebp
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 002BEE17 movss [esp+0x5C], xmm0
    c.esi = 0x2u;  // 002BEE1D mov esi, 0x02
    W32(c.esp + 0x20u, c.edi);  // 002BEE22 mov [esp+0x20], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_002BEF7E;  // 002BEE26 jl 0x002BEF7E
    c.ecx = R32(c.esp + 0x28u);  // 002BEE2C mov ecx, [esp+0x28]
    c.edx = R32(0x928588u);  // 002BEE30 mov edx, [0x00928588]
    c.eax = c.ecx + c.edi * 1;  // 002BEE36 lea eax, [ecx+edi*1]
    c.ecx = c.eax + 0x2u;  // 002BEE39 lea ecx, [eax+0x02]
    c.ebp = c.edx + c.eax * 2 + 0x1Au;  // 002BEE3C lea ebp, [edx+eax*2+0x1A]
loc_002BEE40:
    SetLow16(c.eax, uint32_t(R16(c.ebp - 0x2u)));  // 002BEE40 mov ax, word ptr [ebp-0x02]
    if ((c.eax & 0xFFFF) == 0) goto loc_002BEE87;  // 002BEE47 jz 0x002BEE87
    c.eax = (c.eax & 0xFFFF);  // 002BEE49 movzx eax, ax
    c.eax = c.eax + c.eax * 2;  // 002BEE4C lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 002BEE4F shl eax, 0x04
    LoadSS(c, 0, R32(c.eax + 0x965D14u));  // 002BEE52 movss xmm0, dword ptr [eax+0x965D14]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002BEE5D lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002BEE87;  // 002BEE61 jnp 0x002BEE87
    c.edx = R32(c.ebx + 0x4u);  // 002BEE63 mov edx, [ebx+0x04]
    c.eax = c.ecx - 0x2u;  // 002BEE66 lea eax, [ecx-0x02]
    if (c.eax >= c.edx) {  // 002BEE6B jb 0x002BEE6F
        c.eax = 0u;  // 002BEE6D xor eax, eax
    }
    c.edx = R32(c.ebx + 0x8u);  // 002BEE6F mov edx, [ebx+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002BEE72 imul eax, eax, 0x38
    if ((uint32_t(R8(c.eax + c.edx * 1 + 0x34u)) & 0x10u) != 0) goto loc_002BEE87;  // 002BEE7A jnz 0x002BEE87
    W32(c.esp + c.esi * 4 + 0x58u, c.xmm[0].u[0]);  // 002BEE7C movss [esp+esi*4+0x58], xmm0
    W32(c.esp + c.esi * 4 + 0x38u, c.edi);  // 002BEE82 mov [esp+esi*4+0x38], edi
    c.esi = c.esi + 1u;  // 002BEE86 inc esi
loc_002BEE87:
    SetLow16(c.eax, uint32_t(R16(c.ebp)));  // 002BEE87 mov ax, word ptr [ebp]
    if ((c.eax & 0xFFFF) == 0) goto loc_002BEED1;  // 002BEE8E jz 0x002BEED1
    c.eax = (c.eax & 0xFFFF);  // 002BEE90 movzx eax, ax
    c.eax = c.eax + c.eax * 2;  // 002BEE93 lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 002BEE96 shl eax, 0x04
    LoadSS(c, 0, R32(c.eax + 0x965D14u));  // 002BEE99 movss xmm0, dword ptr [eax+0x965D14]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002BEEA4 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002BEED1;  // 002BEEA8 jnp 0x002BEED1
    c.edx = R32(c.ebx + 0x4u);  // 002BEEAA mov edx, [ebx+0x04]
    c.eax = c.ecx - 0x1u;  // 002BEEAD lea eax, [ecx-0x01]
    if (c.eax >= c.edx) {  // 002BEEB2 jb 0x002BEEB6
        c.eax = 0u;  // 002BEEB4 xor eax, eax
    }
    c.edx = R32(c.ebx + 0x8u);  // 002BEEB6 mov edx, [ebx+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002BEEB9 imul eax, eax, 0x38
    if ((uint32_t(R8(c.eax + c.edx * 1 + 0x34u)) & 0x10u) != 0) goto loc_002BEED1;  // 002BEEC1 jnz 0x002BEED1
    c.eax = c.edi + 0x1u;  // 002BEEC3 lea eax, [edi+0x01]
    W32(c.esp + c.esi * 4 + 0x58u, c.xmm[0].u[0]);  // 002BEEC6 movss [esp+esi*4+0x58], xmm0
    W32(c.esp + c.esi * 4 + 0x38u, c.eax);  // 002BEECC mov [esp+esi*4+0x38], eax
    c.esi = c.esi + 1u;  // 002BEED0 inc esi
loc_002BEED1:
    SetLow16(c.eax, uint32_t(R16(c.ebp + 0x2u)));  // 002BEED1 mov ax, word ptr [ebp+0x02]
    if ((c.eax & 0xFFFF) == 0) goto loc_002BEF18;  // 002BEED8 jz 0x002BEF18
    c.eax = (c.eax & 0xFFFF);  // 002BEEDA movzx eax, ax
    c.edx = c.eax + c.eax * 2;  // 002BEEDD lea edx, [eax+eax*2]
    c.edx = c.edx << 4u;  // 002BEEE0 shl edx, 0x04
    LoadSS(c, 0, R32(c.edx + 0x965D14u));  // 002BEEE3 movss xmm0, dword ptr [edx+0x965D14]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002BEEEE lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002BEF18;  // 002BEEF2 jnp 0x002BEF18
    ua = c.ecx; ub = R32(c.ebx + 0x4u);
    c.eax = c.ecx;  // 002BEEF7 mov eax, ecx
    if (ua >= ub) {  // 002BEEF9 jb 0x002BEEFD
        c.eax = 0u;  // 002BEEFB xor eax, eax
    }
    c.edx = R32(c.ebx + 0x8u);  // 002BEEFD mov edx, [ebx+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002BEF00 imul eax, eax, 0x38
    if ((uint32_t(R8(c.eax + c.edx * 1 + 0x34u)) & 0x10u) != 0) goto loc_002BEF18;  // 002BEF08 jnz 0x002BEF18
    c.eax = c.edi + 0x2u;  // 002BEF0A lea eax, [edi+0x02]
    W32(c.esp + c.esi * 4 + 0x58u, c.xmm[0].u[0]);  // 002BEF0D movss [esp+esi*4+0x58], xmm0
    W32(c.esp + c.esi * 4 + 0x38u, c.eax);  // 002BEF13 mov [esp+esi*4+0x38], eax
    c.esi = c.esi + 1u;  // 002BEF17 inc esi
loc_002BEF18:
    SetLow16(c.eax, uint32_t(R16(c.ebp + 0x4u)));  // 002BEF18 mov ax, word ptr [ebp+0x04]
    if ((c.eax & 0xFFFF) == 0) goto loc_002BEF62;  // 002BEF1F jz 0x002BEF62
    c.eax = (c.eax & 0xFFFF);  // 002BEF21 movzx eax, ax
    c.edx = c.eax + c.eax * 2;  // 002BEF24 lea edx, [eax+eax*2]
    c.edx = c.edx << 4u;  // 002BEF27 shl edx, 0x04
    LoadSS(c, 0, R32(c.edx + 0x965D14u));  // 002BEF2A movss xmm0, dword ptr [edx+0x965D14]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002BEF35 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002BEF62;  // 002BEF39 jnp 0x002BEF62
    c.edx = R32(c.ebx + 0x4u);  // 002BEF3B mov edx, [ebx+0x04]
    c.eax = c.ecx + 0x1u;  // 002BEF3E lea eax, [ecx+0x01]
    if (c.eax >= c.edx) {  // 002BEF43 jb 0x002BEF47
        c.eax = 0u;  // 002BEF45 xor eax, eax
    }
    c.edx = R32(c.ebx + 0x8u);  // 002BEF47 mov edx, [ebx+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002BEF4A imul eax, eax, 0x38
    if ((uint32_t(R8(c.eax + c.edx * 1 + 0x34u)) & 0x10u) != 0) goto loc_002BEF62;  // 002BEF52 jnz 0x002BEF62
    c.eax = c.edi + 0x3u;  // 002BEF54 lea eax, [edi+0x03]
    W32(c.esp + c.esi * 4 + 0x58u, c.xmm[0].u[0]);  // 002BEF57 movss [esp+esi*4+0x58], xmm0
    W32(c.esp + c.esi * 4 + 0x38u, c.eax);  // 002BEF5D mov [esp+esi*4+0x38], eax
    c.esi = c.esi + 1u;  // 002BEF61 inc esi
loc_002BEF62:
    c.edx = R32(c.esp + 0x14u);  // 002BEF62 mov edx, [esp+0x14]
    c.edi = c.edi + 0x4u;  // 002BEF66 add edi, 0x04
    c.eax = c.edx - 0x3u;  // 002BEF69 lea eax, [edx-0x03]
    c.ebp = c.ebp + 0x8u;  // 002BEF6C add ebp, 0x08
    c.ecx = c.ecx + 0x4u;  // 002BEF6F add ecx, 0x04
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002BEE40;  // 002BEF74 jl 0x002BEE40
    W32(c.esp + 0x20u, c.edi);  // 002BEF7A mov [esp+0x20], edi
loc_002BEF7E:
    if (int32_t(c.edi) >= int32_t(c.edx)) goto loc_002BEFE6;  // 002BEF80 jnl 0x002BEFE6
    c.ecx = R32(c.esp + 0x28u);  // 002BEF82 mov ecx, [esp+0x28]
    c.edx = R32(0x928588u);  // 002BEF86 mov edx, [0x00928588]
    c.ecx = c.ecx + c.edi;  // 002BEF8C add ecx, edi
    c.edx = c.edx + c.ecx * 2 + 0x18u;  // 002BEF8E lea edx, [edx+ecx*2+0x18]
loc_002BEF92:
    SetLow16(c.eax, uint32_t(R16(c.edx)));  // 002BEF92 mov ax, word ptr [edx]
    if ((c.eax & 0xFFFF) == 0) goto loc_002BEFD5;  // 002BEF98 jz 0x002BEFD5
    c.eax = (c.eax & 0xFFFF);  // 002BEF9A movzx eax, ax
    c.eax = c.eax + c.eax * 2;  // 002BEF9D lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 002BEFA0 shl eax, 0x04
    LoadSS(c, 0, R32(c.eax + 0x965D14u));  // 002BEFA3 movss xmm0, dword ptr [eax+0x965D14]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002BEFAE lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002BEFD5;  // 002BEFB2 jnp 0x002BEFD5
    ua = c.ecx; ub = R32(c.ebx + 0x4u);
    c.eax = c.ecx;  // 002BEFB7 mov eax, ecx
    if (ua >= ub) {  // 002BEFB9 jb 0x002BEFBD
        c.eax = 0u;  // 002BEFBB xor eax, eax
    }
    c.ebp = R32(c.ebx + 0x8u);  // 002BEFBD mov ebp, [ebx+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002BEFC0 imul eax, eax, 0x38
    if ((uint32_t(R8(c.eax + c.ebp * 1 + 0x34u)) & 0x10u) != 0) goto loc_002BEFD5;  // 002BEFC8 jnz 0x002BEFD5
    W32(c.esp + c.esi * 4 + 0x58u, c.xmm[0].u[0]);  // 002BEFCA movss [esp+esi*4+0x58], xmm0
    W32(c.esp + c.esi * 4 + 0x38u, c.edi);  // 002BEFD0 mov [esp+esi*4+0x38], edi
    c.esi = c.esi + 1u;  // 002BEFD4 inc esi
loc_002BEFD5:
    c.eax = R32(c.esp + 0x14u);  // 002BEFD5 mov eax, [esp+0x14]
    c.edi = c.edi + 1u;  // 002BEFD9 inc edi
    c.edx = c.edx + 0x2u;  // 002BEFDA add edx, 0x02
    c.ecx = c.ecx + 1u;  // 002BEFDD inc ecx
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002BEF92;  // 002BEFE0 jl 0x002BEF92
    W32(c.esp + 0x20u, c.edi);  // 002BEFE2 mov [esp+0x20], edi
loc_002BEFE6:
    c.eax = 0u;  // 002BEFE6 xor eax, eax
    ua = c.esi; ub = 0x4u;
    c.xmm[0] = c.xmm[1];  // 002BEFEB movaps xmm0, xmm1
    if (int32_t(ua) < int32_t(ub)) goto loc_002BF02F;  // 002BEFEE jl 0x002BF02F
    c.ecx = c.esi - 0x3u;  // 002BEFF0 lea ecx, [esi-0x03]
    goto loc_002BF000;  // 002BEFF3 jmp 0x002BF000
loc_002BF000:
    LoadSS(c, 2, R32(c.esp + c.eax * 4 + 0x58u));  // 002BF000 movss xmm2, dword ptr [esp+eax*4+0x58]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002BF006 addss xmm2, xmm0
    LoadSS(c, 0, R32(c.esp + c.eax * 4 + 0x5Cu));  // 002BF00A movss xmm0, dword ptr [esp+eax*4+0x5C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002BF010 addss xmm0, xmm2
    LoadSS(c, 2, R32(c.esp + c.eax * 4 + 0x60u));  // 002BF014 movss xmm2, dword ptr [esp+eax*4+0x60]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002BF01A addss xmm2, xmm0
    LoadSS(c, 0, R32(c.esp + c.eax * 4 + 0x64u));  // 002BF01E movss xmm0, dword ptr [esp+eax*4+0x64]
    c.eax = c.eax + 0x4u;  // 002BF024 add eax, 0x04
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002BF029 addss xmm0, xmm2
    if (int32_t(ua) < int32_t(ub)) goto loc_002BF000;  // 002BF02D jl 0x002BF000
loc_002BF02F:
    if (int32_t(c.eax) >= int32_t(c.esi)) goto loc_002BF045;  // 002BF031 jnl 0x002BF045
loc_002BF033:
    LoadSS(c, 2, R32(c.esp + c.eax * 4 + 0x58u));  // 002BF033 movss xmm2, dword ptr [esp+eax*4+0x58]
    c.eax = c.eax + 1u;  // 002BF039 inc eax
    ua = c.eax; ub = c.esi;
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002BF03C addss xmm2, xmm0
    c.xmm[0] = c.xmm[2];  // 002BF040 movaps xmm0, xmm2
    if (int32_t(ua) < int32_t(ub)) goto loc_002BF033;  // 002BF043 jl 0x002BF033
loc_002BF045:
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_002BF0C5;  // 002BF048 jbe 0x002BF0C5
    c.eax = 0u;  // 002BF04A xor eax, eax
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_002BF0A7;  // 002BF04F jl 0x002BF0A7
    c.ecx = c.esi - 0x3u;  // 002BF051 lea ecx, [esi-0x03]
    goto loc_002BF060;  // 002BF054 jmp 0x002BF060
loc_002BF060:
    LoadSS(c, 1, R32(c.esp + c.eax * 4 + 0x58u));  // 002BF060 movss xmm1, dword ptr [esp+eax*4+0x58]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 002BF066 divss xmm1, xmm0
    W32(c.esp + c.eax * 4 + 0x58u, c.xmm[1].u[0]);  // 002BF06A movss [esp+eax*4+0x58], xmm1
    LoadSS(c, 1, R32(c.esp + c.eax * 4 + 0x5Cu));  // 002BF070 movss xmm1, dword ptr [esp+eax*4+0x5C]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 002BF076 divss xmm1, xmm0
    W32(c.esp + c.eax * 4 + 0x5Cu, c.xmm[1].u[0]);  // 002BF07A movss [esp+eax*4+0x5C], xmm1
    LoadSS(c, 1, R32(c.esp + c.eax * 4 + 0x60u));  // 002BF080 movss xmm1, dword ptr [esp+eax*4+0x60]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 002BF086 divss xmm1, xmm0
    W32(c.esp + c.eax * 4 + 0x60u, c.xmm[1].u[0]);  // 002BF08A movss [esp+eax*4+0x60], xmm1
    LoadSS(c, 1, R32(c.esp + c.eax * 4 + 0x64u));  // 002BF090 movss xmm1, dword ptr [esp+eax*4+0x64]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 002BF096 divss xmm1, xmm0
    W32(c.esp + c.eax * 4 + 0x64u, c.xmm[1].u[0]);  // 002BF09A movss [esp+eax*4+0x64], xmm1
    c.eax = c.eax + 0x4u;  // 002BF0A0 add eax, 0x04
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_002BF060;  // 002BF0A5 jl 0x002BF060
loc_002BF0A7:
    if (int32_t(c.eax) >= int32_t(c.esi)) goto loc_002BF0C5;  // 002BF0A9 jnl 0x002BF0C5
    goto loc_002BF0B0;  // 002BF0AB jmp 0x002BF0B0
loc_002BF0B0:
    LoadSS(c, 1, R32(c.esp + c.eax * 4 + 0x58u));  // 002BF0B0 movss xmm1, dword ptr [esp+eax*4+0x58]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 002BF0B6 divss xmm1, xmm0
    W32(c.esp + c.eax * 4 + 0x58u, c.xmm[1].u[0]);  // 002BF0BA movss [esp+eax*4+0x58], xmm1
    c.eax = c.eax + 1u;  // 002BF0C0 inc eax
    if (int32_t(c.eax) < int32_t(c.esi)) goto loc_002BF0B0;  // 002BF0C3 jl 0x002BF0B0
loc_002BF0C5:
    c.edi = R32(c.esp + 0xD0u);  // 002BF0C5 mov edi, [esp+0xD0]
    c.ecx = R32(c.edi);  // 002BF0CC mov ecx, [edi]
    Push(c, 0x0u);  // 002BF0CE push 0x00
    Push(c, c.ecx);  // 002BF0D0 push ecx
    c.ecx = c.esp + 0x80u;  // 002BF0D1 lea ecx, [esp+0x80]
    CallAt(c, 0x00087AD0, 0x002BF0DD);  // 002BF0D8 call 0x00087AD0
    c.edx = R32(c.edi);  // 002BF0DD mov edx, [edi]
    Push(c, 0x0u);  // 002BF0DF push 0x00
    Push(c, c.edx);  // 002BF0E1 push edx
    c.ecx = c.esp + 0xC0u;  // 002BF0E2 lea ecx, [esp+0xC0]
    CallAt(c, 0x00087AD0, 0x002BF0EE);  // 002BF0E9 call 0x00087AD0
    c.eax = R32(c.esp + 0xE0u);  // 002BF0EE mov eax, [esp+0xE0]
    c.ecx = R32(c.esp + 0xD4u);  // 002BF0F5 mov ecx, [esp+0xD4]
    c.edi = R32(c.esp + c.esi * 4 + 0x34u);  // 002BF0FC mov edi, [esp+esi*4+0x34]
    Push(c, c.eax);  // 002BF100 push eax
    c.eax = R32(c.esp + 0x1Cu);  // 002BF101 mov eax, [esp+0x1C]
    Push(c, 0x1u);  // 002BF105 push 0x01
    Push(c, 0x0u);  // 002BF107 push 0x00
    Push(c, c.ecx);  // 002BF109 push ecx
    c.ecx = uint32_t(R16(c.eax + 0x36u));  // 002BF10A movzx ecx, word ptr [eax+0x36]
    c.edx = c.esp + 0x88u;  // 002BF10E lea edx, [esp+0x88]
    Push(c, c.edx);  // 002BF115 push edx
    c.ecx = c.ecx + c.edi;  // 002BF116 add ecx, edi
    Push(c, c.ecx);  // 002BF118 push ecx
    CallAt(c, 0x002BEB60, 0x002BF11E);  // 002BF119 call 0x002BEB60
    LoadSS(c, 0, R32(0x83EB20u));  // 002BF11E movss xmm0, dword ptr [0x0083EB20]
    c.esp = c.esp + 0x18u;  // 002BF126 add esp, 0x18
    c.esi = c.esi - 1u;  // 002BF129 dec esi
    ua = c.esi; ub = 0x1u;
    W8(c.esp + 0x13u, uint8_t((c.eax & 0xFF)));  // 002BF12D mov byte ptr [esp+0x13], al
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 002BF131 movss [esp+0x34], xmm0
    if (int32_t(ua) < int32_t(ub)) goto loc_002BF1C4;  // 002BF137 jl 0x002BF1C4
    c.ebp = R32(c.esp + 0x18u);  // 002BF13D mov ebp, [esp+0x18]
    c.ebx = R32(c.esp + 0xE0u);  // 002BF141 mov ebx, [esp+0xE0]
    c.edi = c.esp + c.esi * 4 + 0x34u;  // 002BF148 lea edi, [esp+esi*4+0x34]
    c.esp = c.esp;  // 002BF14C lea esp, [esp]
loc_002BF150:
    c.ecx = uint32_t(R16(c.ebp + 0x36u));  // 002BF150 movzx ecx, word ptr [ebp+0x36]
    LoadSS(c, 0, R32(c.esp + c.esi * 4 + 0x58u));  // 002BF154 movss xmm0, dword ptr [esp+esi*4+0x58]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x34u);  // 002BF15A divss xmm0, [esp+0x34]
    Push(c, c.ebx);  // 002BF160 push ebx
    Push(c, 0x1u);  // 002BF161 push 0x01
    Push(c, 0x0u);  // 002BF163 push 0x00
    c.edx = c.esp + 0x84u;  // 002BF165 lea edx, [esp+0x84]
    Push(c, c.edx);  // 002BF16C push edx
    c.eax = c.esp + 0xC8u;  // 002BF16D lea eax, [esp+0xC8]
    Push(c, c.eax);  // 002BF174 push eax
    c.ecx = c.ecx + R32(c.edi);  // 002BF175 add ecx, [edi]
    Push(c, c.ecx);  // 002BF177 push ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 002BF178 movss [esp+0x44], xmm0
    CallAt(c, 0x002BEB60, 0x002BF183);  // 002BF17E call 0x002BEB60
    c.ecx = R32(c.esp + 0x44u);  // 002BF183 mov ecx, [esp+0x44]
    c.edx = c.esp + 0x90u;  // 002BF187 lea edx, [esp+0x90]
    Push(c, c.edx);  // 002BF18E push edx
    c.eax = c.esp + 0xD4u;  // 002BF18F lea eax, [esp+0xD4]
    Push(c, c.eax);  // 002BF196 push eax
    Push(c, c.ecx);  // 002BF197 push ecx
    Push(c, c.edx);  // 002BF198 push edx
    CallAt(c, 0x00087890, 0x002BF19E);  // 002BF199 call 0x00087890
    LoadSS(c, 0, R32(0x83EB20u));  // 002BF19E movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x54u);  // 002BF1A6 subss xmm0, [esp+0x54]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x5Cu));  // 002BF1AC mulss xmm0, [esp+0x5C]
    c.esp = c.esp + 0x28u;  // 002BF1B2 add esp, 0x28
    c.esi = c.esi - 1u;  // 002BF1B5 dec esi
    c.edi = c.edi - 0x4u;  // 002BF1B6 sub edi, 0x04
    ua = c.esi; ub = 0x1u;
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 002BF1BC movss [esp+0x34], xmm0
    if (int32_t(ua) >= int32_t(ub)) goto loc_002BF150;  // 002BF1C2 jnl 0x002BF150
loc_002BF1C4:
    c.ecx = R32(c.esp + 0xD0u);  // 002BF1C4 mov ecx, [esp+0xD0]
    c.eax = c.esp + 0x78u;  // 002BF1CB lea eax, [esp+0x78]
    Push(c, c.eax);  // 002BF1CF push eax
    CallAt(c, 0x00086E50, 0x002BF1D5);  // 002BF1D0 call 0x00086E50
    c.ecx = c.esp + 0xB8u;  // 002BF1D5 lea ecx, [esp+0xB8]
    W8(c.esp + 0x12u, uint8_t(0x1u));  // 002BF1DC mov byte ptr [esp+0x12], 0x01
    CallAt(c, 0x00086DA0, 0x002BF1E6);  // 002BF1E1 call 0x00086DA0
    c.ecx = c.esp + 0x78u;  // 002BF1E6 lea ecx, [esp+0x78]
    CallAt(c, 0x00086DA0, 0x002BF1EF);  // 002BF1EA call 0x00086DA0
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 002BF1EF movss xmm2, dword ptr [esp+0x24]
    c.xmm[1] = X86Xmm{};  // 002BF1F5 xorps xmm1, xmm1
    c.edi = R32(c.esp + 0x20u);  // 002BF1F8 mov edi, [esp+0x20]
    c.ebp = R32(c.esp + 0x1Cu);  // 002BF1FC mov ebp, [esp+0x1C]
loc_002BF200:
    c.eax = R32(c.esp + 0x14u);  // 002BF200 mov eax, [esp+0x14]
    c.edi = c.edi + 1u;  // 002BF204 inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002BED8F;  // 002BF207 jl 0x002BED8F
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x12u)));  // 002BF20D mov al, byte ptr [esp+0x12]
    if ((c.eax & 0xFF) != 0) goto loc_002BF257;  // 002BF213 jnz 0x002BF257
loc_002BF215:
    c.ecx = R32(c.esp + 0xE0u);  // 002BF215 mov ecx, [esp+0xE0]
    c.edx = R32(c.esp + 0xDCu);  // 002BF21C mov edx, [esp+0xDC]
    c.eax = R32(c.esp + 0xD8u);  // 002BF223 mov eax, [esp+0xD8]
    Push(c, c.ecx);  // 002BF22A push ecx
    c.ecx = R32(c.esp + 0xD8u);  // 002BF22B mov ecx, [esp+0xD8]
    Push(c, c.edx);  // 002BF232 push edx
    c.edx = R32(c.esp + 0xD8u);  // 002BF233 mov edx, [esp+0xD8]
    Push(c, c.eax);  // 002BF23A push eax
    c.eax = R32(c.esp + 0x24u);  // 002BF23B mov eax, [esp+0x24]
    Push(c, c.ecx);  // 002BF23F push ecx
    c.ecx = uint32_t(R16(c.eax + 0x36u));  // 002BF240 movzx ecx, word ptr [eax+0x36]
    Push(c, c.edx);  // 002BF244 push edx
    c.ecx = c.ecx + c.ebp;  // 002BF245 add ecx, ebp
    Push(c, c.ecx);  // 002BF247 push ecx
    CallAt(c, 0x002BEB60, 0x002BF24D);  // 002BF248 call 0x002BEB60
    c.esp = c.esp + 0x18u;  // 002BF24D add esp, 0x18
    W8(c.esp + 0x13u, uint8_t((c.eax & 0xFF)));  // 002BF250 mov byte ptr [esp+0x13], al
loc_002BF254:
    c.xmm[1] = X86Xmm{};  // 002BF254 xorps xmm1, xmm1
loc_002BF257:
    c.eax = R32(c.esp + 0x14u);  // 002BF257 mov eax, [esp+0x14]
    c.edi = 0u;  // 002BF25B xor edi, edi
    ua = c.eax;
    W8(c.esp + 0x12u, uint8_t(0x0u));  // 002BF25F mov byte ptr [esp+0x12], 0x00
    W32(c.esp + 0x1Cu, c.edi);  // 002BF264 mov [esp+0x1C], edi
    if (int32_t(ua) <= 0) goto loc_002BF7C0;  // 002BF268 jle 0x002BF7C0
    c.edx = R32(c.esp + 0x18u);  // 002BF26E mov edx, [esp+0x18]
    c.edx = uint32_t(R16(c.edx + 0x36u));  // 002BF272 movzx edx, word ptr [edx+0x36]
    c.ebp = R32(0x928588u);  // 002BF276 mov ebp, [0x00928588]
    c.esi = c.ebp + c.edx * 2 + 0x18u;  // 002BF27C lea esi, [ebp+edx*2+0x18]
    c.ebx = c.eax;  // 002BF280 mov ebx, eax
loc_002BF282:
    SetLow16(c.eax, uint32_t(R16(c.esi)));  // 002BF282 mov ax, word ptr [esi]
    if ((c.eax & 0xFFFF) == 0) goto loc_002BF2C5;  // 002BF288 jz 0x002BF2C5
    c.eax = (c.eax & 0xFFFF);  // 002BF28A movzx eax, ax
    c.eax = c.eax + c.eax * 2;  // 002BF28D lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 002BF290 shl eax, 0x04
    LoadSS(c, 2, R32(c.eax + 0x965D14u));  // 002BF293 movss xmm2, dword ptr [eax+0x965D14]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[1].f[0]));  // 002BF29E lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 002BF2A2 movss [esp+0x24], xmm2
    if (!EvenParity(ua & ub)) goto loc_002BF2C5;  // 002BF2A8 jnp 0x002BF2C5
    c.eax = R32(c.ebp + 0x8u);  // 002BF2AA mov eax, [ebp+0x08]
    c.eax = c.eax + 0x4u;  // 002BF2AD add eax, 0x04
    ua = c.edx; ub = R32(c.eax);
    c.ecx = c.edx;  // 002BF2B2 mov ecx, edx
    if (ua >= ub) {  // 002BF2B4 jb 0x002BF2B8
        c.ecx = 0u;  // 002BF2B6 xor ecx, ecx
    }
    c.eax = R32(c.eax + 0x4u);  // 002BF2B8 mov eax, [eax+0x04]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x38u));  // 002BF2BB imul ecx, ecx, 0x38
    if ((uint32_t(R8(c.ecx + c.eax * 1 + 0x34u)) & 0x10u) != 0) goto loc_002BF2E1;  // 002BF2C3 jnz 0x002BF2E1
loc_002BF2C5:
    c.edi = c.edi + 1u;  // 002BF2C5 inc edi
    c.esi = c.esi + 0x2u;  // 002BF2C6 add esi, 0x02
    c.edx = c.edx + 1u;  // 002BF2C9 inc edx
    if (int32_t(c.edi) < int32_t(c.ebx)) goto loc_002BF282;  // 002BF2CC jl 0x002BF282
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 002BF2CE mov al, byte ptr [esp+0x13]
    W32(c.esp + 0x1Cu, c.edi);  // 002BF2D2 mov [esp+0x1C], edi
    c.edi = Pop(c);  // 002BF2D6 pop edi
    c.esi = Pop(c);  // 002BF2D7 pop esi
    c.ebp = Pop(c);  // 002BF2D8 pop ebp
    c.ebx = Pop(c);  // 002BF2D9 pop ebx
    c.esp = c.esp + 0xB8u;  // 002BF2DA add esp, 0xB8
    return Ret(c);  // 002BF2E0 ret
loc_002BF2E1:
    c.eax = R32(c.esp + 0x14u);  // 002BF2E1 mov eax, [esp+0x14]
    c.ebx = c.edi + 0x1u;  // 002BF2E5 lea ebx, [edi+0x01]
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x1Cu, c.edi);  // 002BF2EA mov [esp+0x1C], edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002BF765;  // 002BF2EE jnl 0x002BF765
    goto loc_002BF300;  // 002BF2F4 jmp 0x002BF300
loc_002BF2F6:
    c.ebp = R32(0x928588u);  // 002BF2F6 mov ebp, [0x00928588]
    c.esp = c.esp;  // 002BF2FC lea esp, [esp]
loc_002BF300:
    c.ecx = R32(c.esp + 0x18u);  // 002BF300 mov ecx, [esp+0x18]
    c.ecx = uint32_t(R16(c.ecx + 0x36u));  // 002BF304 movzx ecx, word ptr [ecx+0x36]
    W32(c.esp + 0x28u, c.ecx);  // 002BF308 mov [esp+0x28], ecx
    c.ecx = c.ecx + c.ebx;  // 002BF30C add ecx, ebx
    SetLow16(c.eax, uint32_t(R16(c.ebp + c.ecx * 2 + 0x18u)));  // 002BF30E mov ax, word ptr [ebp+ecx*2+0x18]
    if ((c.eax & 0xFFFF) == 0) goto loc_002BF750;  // 002BF316 jz 0x002BF750
    c.eax = (c.eax & 0xFFFF);  // 002BF31C movzx eax, ax
    c.edx = c.eax + c.eax * 2;  // 002BF31F lea edx, [eax+eax*2]
    c.edx = c.edx << 4u;  // 002BF322 shl edx, 0x04
    LoadSS(c, 0, R32(c.edx + 0x965D14u));  // 002BF325 movss xmm0, dword ptr [edx+0x965D14]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002BF330 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002BF750;  // 002BF334 jnp 0x002BF750
    c.eax = c.ecx;  // 002BF33A mov eax, ecx
    c.ecx = R32(0x928588u);  // 002BF33C mov ecx, [0x00928588]
    c.ebp = R32(c.ecx + 0x8u);  // 002BF342 mov ebp, [ecx+0x08]
    if (c.eax >= R32(c.ebp + 0x4u)) {  // 002BF348 jb 0x002BF34C
        c.eax = 0u;  // 002BF34A xor eax, eax
    }
    c.edx = R32(c.ebp + 0x8u);  // 002BF34C mov edx, [ebp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002BF34F imul eax, eax, 0x38
    if ((uint32_t(R8(c.eax + c.edx * 1 + 0x34u)) & 0x10u) == 0) goto loc_002BF750;  // 002BF357 jz 0x002BF750
    c.edx = R32(c.esp + 0x14u);  // 002BF35D mov edx, [esp+0x14]
    W32(c.esp + 0x9Cu, c.ebx);  // 002BF361 mov [esp+0x9C], ebx
    c.ebx = c.ebx + 1u;  // 002BF368 inc ebx
    c.eax = c.edx;  // 002BF369 mov eax, edx
    c.eax = c.eax - c.ebx;  // 002BF36B sub eax, ebx
    ua = c.eax; ub = 0x4u;
    W32(c.esp + 0x38u, c.xmm[2].u[0]);  // 002BF370 movss [esp+0x38], xmm2
    W32(c.esp + 0x98u, c.edi);  // 002BF376 mov [esp+0x98], edi
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 002BF37D movss [esp+0x3C], xmm0
    c.esi = 0x2u;  // 002BF383 mov esi, 0x02
    if (int32_t(ua) < int32_t(ub)) goto loc_002BF4E7;  // 002BF388 jl 0x002BF4E7
    c.ecx = R32(c.esp + 0x28u);  // 002BF38E mov ecx, [esp+0x28]
    c.edx = R32(0x928588u);  // 002BF392 mov edx, [0x00928588]
    c.eax = c.ecx + c.ebx * 1;  // 002BF398 lea eax, [ecx+ebx*1]
    c.ecx = c.eax + 0x2u;  // 002BF39B lea ecx, [eax+0x02]
    c.edi = c.edx + c.eax * 2 + 0x1Au;  // 002BF39E lea edi, [edx+eax*2+0x1A]
loc_002BF3A2:
    SetLow16(c.eax, uint32_t(R16(c.edi - 0x2u)));  // 002BF3A2 mov ax, word ptr [edi-0x02]
    if ((c.eax & 0xFFFF) == 0) goto loc_002BF3EC;  // 002BF3A9 jz 0x002BF3EC
    c.eax = (c.eax & 0xFFFF);  // 002BF3AB movzx eax, ax
    c.eax = c.eax + c.eax * 2;  // 002BF3AE lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 002BF3B1 shl eax, 0x04
    LoadSS(c, 0, R32(c.eax + 0x965D14u));  // 002BF3B4 movss xmm0, dword ptr [eax+0x965D14]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002BF3BF lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002BF3EC;  // 002BF3C3 jnp 0x002BF3EC
    c.edx = R32(c.ebp + 0x4u);  // 002BF3C5 mov edx, [ebp+0x04]
    c.eax = c.ecx - 0x2u;  // 002BF3C8 lea eax, [ecx-0x02]
    if (c.eax >= c.edx) {  // 002BF3CD jb 0x002BF3D1
        c.eax = 0u;  // 002BF3CF xor eax, eax
    }
    c.edx = R32(c.ebp + 0x8u);  // 002BF3D1 mov edx, [ebp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002BF3D4 imul eax, eax, 0x38
    if ((uint32_t(R8(c.eax + c.edx * 1 + 0x34u)) & 0x10u) == 0) goto loc_002BF3EC;  // 002BF3DC jz 0x002BF3EC
    W32(c.esp + c.esi * 4 + 0x38u, c.xmm[0].u[0]);  // 002BF3DE movss [esp+esi*4+0x38], xmm0
    W32(c.esp + c.esi * 4 + 0x98u, c.ebx);  // 002BF3E4 mov [esp+esi*4+0x98], ebx
    c.esi = c.esi + 1u;  // 002BF3EB inc esi
loc_002BF3EC:
    SetLow16(c.eax, uint32_t(R16(c.edi)));  // 002BF3EC mov ax, word ptr [edi]
    if ((c.eax & 0xFFFF) == 0) goto loc_002BF438;  // 002BF3F2 jz 0x002BF438
    c.eax = (c.eax & 0xFFFF);  // 002BF3F4 movzx eax, ax
    c.eax = c.eax + c.eax * 2;  // 002BF3F7 lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 002BF3FA shl eax, 0x04
    LoadSS(c, 0, R32(c.eax + 0x965D14u));  // 002BF3FD movss xmm0, dword ptr [eax+0x965D14]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002BF408 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002BF438;  // 002BF40C jnp 0x002BF438
    c.edx = R32(c.ebp + 0x4u);  // 002BF40E mov edx, [ebp+0x04]
    c.eax = c.ecx - 0x1u;  // 002BF411 lea eax, [ecx-0x01]
    if (c.eax >= c.edx) {  // 002BF416 jb 0x002BF41A
        c.eax = 0u;  // 002BF418 xor eax, eax
    }
    c.edx = R32(c.ebp + 0x8u);  // 002BF41A mov edx, [ebp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002BF41D imul eax, eax, 0x38
    if ((uint32_t(R8(c.eax + c.edx * 1 + 0x34u)) & 0x10u) == 0) goto loc_002BF438;  // 002BF425 jz 0x002BF438
    c.eax = c.ebx + 0x1u;  // 002BF427 lea eax, [ebx+0x01]
    W32(c.esp + c.esi * 4 + 0x38u, c.xmm[0].u[0]);  // 002BF42A movss [esp+esi*4+0x38], xmm0
    W32(c.esp + c.esi * 4 + 0x98u, c.eax);  // 002BF430 mov [esp+esi*4+0x98], eax
    c.esi = c.esi + 1u;  // 002BF437 inc esi
loc_002BF438:
    SetLow16(c.eax, uint32_t(R16(c.edi + 0x2u)));  // 002BF438 mov ax, word ptr [edi+0x02]
    if ((c.eax & 0xFFFF) == 0) goto loc_002BF482;  // 002BF43F jz 0x002BF482
    c.eax = (c.eax & 0xFFFF);  // 002BF441 movzx eax, ax
    c.edx = c.eax + c.eax * 2;  // 002BF444 lea edx, [eax+eax*2]
    c.edx = c.edx << 4u;  // 002BF447 shl edx, 0x04
    LoadSS(c, 0, R32(c.edx + 0x965D14u));  // 002BF44A movss xmm0, dword ptr [edx+0x965D14]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002BF455 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002BF482;  // 002BF459 jnp 0x002BF482
    ua = c.ecx; ub = R32(c.ebp + 0x4u);
    c.eax = c.ecx;  // 002BF45E mov eax, ecx
    if (ua >= ub) {  // 002BF460 jb 0x002BF464
        c.eax = 0u;  // 002BF462 xor eax, eax
    }
    c.edx = R32(c.ebp + 0x8u);  // 002BF464 mov edx, [ebp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002BF467 imul eax, eax, 0x38
    if ((uint32_t(R8(c.eax + c.edx * 1 + 0x34u)) & 0x10u) == 0) goto loc_002BF482;  // 002BF46F jz 0x002BF482
    c.eax = c.ebx + 0x2u;  // 002BF471 lea eax, [ebx+0x02]
    W32(c.esp + c.esi * 4 + 0x38u, c.xmm[0].u[0]);  // 002BF474 movss [esp+esi*4+0x38], xmm0
    W32(c.esp + c.esi * 4 + 0x98u, c.eax);  // 002BF47A mov [esp+esi*4+0x98], eax
    c.esi = c.esi + 1u;  // 002BF481 inc esi
loc_002BF482:
    SetLow16(c.eax, uint32_t(R16(c.edi + 0x4u)));  // 002BF482 mov ax, word ptr [edi+0x04]
    if ((c.eax & 0xFFFF) == 0) goto loc_002BF4CF;  // 002BF489 jz 0x002BF4CF
    c.eax = (c.eax & 0xFFFF);  // 002BF48B movzx eax, ax
    c.edx = c.eax + c.eax * 2;  // 002BF48E lea edx, [eax+eax*2]
    c.edx = c.edx << 4u;  // 002BF491 shl edx, 0x04
    LoadSS(c, 0, R32(c.edx + 0x965D14u));  // 002BF494 movss xmm0, dword ptr [edx+0x965D14]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002BF49F lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002BF4CF;  // 002BF4A3 jnp 0x002BF4CF
    c.edx = R32(c.ebp + 0x4u);  // 002BF4A5 mov edx, [ebp+0x04]
    c.eax = c.ecx + 0x1u;  // 002BF4A8 lea eax, [ecx+0x01]
    if (c.eax >= c.edx) {  // 002BF4AD jb 0x002BF4B1
        c.eax = 0u;  // 002BF4AF xor eax, eax
    }
    c.edx = R32(c.ebp + 0x8u);  // 002BF4B1 mov edx, [ebp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002BF4B4 imul eax, eax, 0x38
    if ((uint32_t(R8(c.eax + c.edx * 1 + 0x34u)) & 0x10u) == 0) goto loc_002BF4CF;  // 002BF4BC jz 0x002BF4CF
    c.eax = c.ebx + 0x3u;  // 002BF4BE lea eax, [ebx+0x03]
    W32(c.esp + c.esi * 4 + 0x38u, c.xmm[0].u[0]);  // 002BF4C1 movss [esp+esi*4+0x38], xmm0
    W32(c.esp + c.esi * 4 + 0x98u, c.eax);  // 002BF4C7 mov [esp+esi*4+0x98], eax
    c.esi = c.esi + 1u;  // 002BF4CE inc esi
loc_002BF4CF:
    c.edx = R32(c.esp + 0x14u);  // 002BF4CF mov edx, [esp+0x14]
    c.ebx = c.ebx + 0x4u;  // 002BF4D3 add ebx, 0x04
    c.eax = c.edx - 0x3u;  // 002BF4D6 lea eax, [edx-0x03]
    c.edi = c.edi + 0x8u;  // 002BF4D9 add edi, 0x08
    c.ecx = c.ecx + 0x4u;  // 002BF4DC add ecx, 0x04
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_002BF3A2;  // 002BF4E1 jl 0x002BF3A2
loc_002BF4E7:
    if (int32_t(c.ebx) >= int32_t(c.edx)) goto loc_002BF553;  // 002BF4E9 jnl 0x002BF553
    c.ecx = R32(c.esp + 0x28u);  // 002BF4EB mov ecx, [esp+0x28]
    c.edx = R32(0x928588u);  // 002BF4EF mov edx, [0x00928588]
    c.ecx = c.ecx + c.ebx;  // 002BF4F5 add ecx, ebx
    c.edx = c.edx + c.ecx * 2 + 0x18u;  // 002BF4F7 lea edx, [edx+ecx*2+0x18]
    goto loc_002BF500;  // 002BF4FB jmp 0x002BF500
loc_002BF500:
    SetLow16(c.eax, uint32_t(R16(c.edx)));  // 002BF500 mov ax, word ptr [edx]
    if ((c.eax & 0xFFFF) == 0) goto loc_002BF546;  // 002BF506 jz 0x002BF546
    c.eax = (c.eax & 0xFFFF);  // 002BF508 movzx eax, ax
    c.eax = c.eax + c.eax * 2;  // 002BF50B lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 002BF50E shl eax, 0x04
    LoadSS(c, 0, R32(c.eax + 0x965D14u));  // 002BF511 movss xmm0, dword ptr [eax+0x965D14]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002BF51C lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002BF546;  // 002BF520 jnp 0x002BF546
    ua = c.ecx; ub = R32(c.ebp + 0x4u);
    c.eax = c.ecx;  // 002BF525 mov eax, ecx
    if (ua >= ub) {  // 002BF527 jb 0x002BF52B
        c.eax = 0u;  // 002BF529 xor eax, eax
    }
    c.edi = R32(c.ebp + 0x8u);  // 002BF52B mov edi, [ebp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002BF52E imul eax, eax, 0x38
    if ((uint32_t(R8(c.eax + c.edi * 1 + 0x34u)) & 0x10u) == 0) goto loc_002BF546;  // 002BF536 jz 0x002BF546
    W32(c.esp + c.esi * 4 + 0x38u, c.xmm[0].u[0]);  // 002BF538 movss [esp+esi*4+0x38], xmm0
    W32(c.esp + c.esi * 4 + 0x98u, c.ebx);  // 002BF53E mov [esp+esi*4+0x98], ebx
    c.esi = c.esi + 1u;  // 002BF545 inc esi
loc_002BF546:
    c.eax = R32(c.esp + 0x14u);  // 002BF546 mov eax, [esp+0x14]
    c.ebx = c.ebx + 1u;  // 002BF54A inc ebx
    c.edx = c.edx + 0x2u;  // 002BF54B add edx, 0x02
    c.ecx = c.ecx + 1u;  // 002BF54E inc ecx
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_002BF500;  // 002BF551 jl 0x002BF500
loc_002BF553:
    c.eax = 0u;  // 002BF553 xor eax, eax
    ua = c.esi; ub = 0x4u;
    c.xmm[0] = c.xmm[1];  // 002BF558 movaps xmm0, xmm1
    if (int32_t(ua) < int32_t(ub)) goto loc_002BF58F;  // 002BF55B jl 0x002BF58F
    c.ecx = c.esi - 0x3u;  // 002BF55D lea ecx, [esi-0x03]
loc_002BF560:
    LoadSS(c, 2, R32(c.esp + c.eax * 4 + 0x38u));  // 002BF560 movss xmm2, dword ptr [esp+eax*4+0x38]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002BF566 addss xmm2, xmm0
    LoadSS(c, 0, R32(c.esp + c.eax * 4 + 0x3Cu));  // 002BF56A movss xmm0, dword ptr [esp+eax*4+0x3C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002BF570 addss xmm0, xmm2
    LoadSS(c, 2, R32(c.esp + c.eax * 4 + 0x40u));  // 002BF574 movss xmm2, dword ptr [esp+eax*4+0x40]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002BF57A addss xmm2, xmm0
    LoadSS(c, 0, R32(c.esp + c.eax * 4 + 0x44u));  // 002BF57E movss xmm0, dword ptr [esp+eax*4+0x44]
    c.eax = c.eax + 0x4u;  // 002BF584 add eax, 0x04
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002BF589 addss xmm0, xmm2
    if (int32_t(ua) < int32_t(ub)) goto loc_002BF560;  // 002BF58D jl 0x002BF560
loc_002BF58F:
    if (int32_t(c.eax) >= int32_t(c.esi)) goto loc_002BF5A5;  // 002BF591 jnl 0x002BF5A5
loc_002BF593:
    LoadSS(c, 2, R32(c.esp + c.eax * 4 + 0x38u));  // 002BF593 movss xmm2, dword ptr [esp+eax*4+0x38]
    c.eax = c.eax + 1u;  // 002BF599 inc eax
    ua = c.eax; ub = c.esi;
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002BF59C addss xmm2, xmm0
    c.xmm[0] = c.xmm[2];  // 002BF5A0 movaps xmm0, xmm2
    if (int32_t(ua) < int32_t(ub)) goto loc_002BF593;  // 002BF5A3 jl 0x002BF593
loc_002BF5A5:
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_002BF625;  // 002BF5A8 jbe 0x002BF625
    c.eax = 0u;  // 002BF5AE xor eax, eax
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_002BF607;  // 002BF5B3 jl 0x002BF607
    c.ecx = c.esi - 0x3u;  // 002BF5B5 lea ecx, [esi-0x03]
    goto loc_002BF5C0;  // 002BF5B8 jmp 0x002BF5C0
loc_002BF5C0:
    LoadSS(c, 1, R32(c.esp + c.eax * 4 + 0x38u));  // 002BF5C0 movss xmm1, dword ptr [esp+eax*4+0x38]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 002BF5C6 divss xmm1, xmm0
    W32(c.esp + c.eax * 4 + 0x38u, c.xmm[1].u[0]);  // 002BF5CA movss [esp+eax*4+0x38], xmm1
    LoadSS(c, 1, R32(c.esp + c.eax * 4 + 0x3Cu));  // 002BF5D0 movss xmm1, dword ptr [esp+eax*4+0x3C]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 002BF5D6 divss xmm1, xmm0
    W32(c.esp + c.eax * 4 + 0x3Cu, c.xmm[1].u[0]);  // 002BF5DA movss [esp+eax*4+0x3C], xmm1
    LoadSS(c, 1, R32(c.esp + c.eax * 4 + 0x40u));  // 002BF5E0 movss xmm1, dword ptr [esp+eax*4+0x40]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 002BF5E6 divss xmm1, xmm0
    W32(c.esp + c.eax * 4 + 0x40u, c.xmm[1].u[0]);  // 002BF5EA movss [esp+eax*4+0x40], xmm1
    LoadSS(c, 1, R32(c.esp + c.eax * 4 + 0x44u));  // 002BF5F0 movss xmm1, dword ptr [esp+eax*4+0x44]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 002BF5F6 divss xmm1, xmm0
    W32(c.esp + c.eax * 4 + 0x44u, c.xmm[1].u[0]);  // 002BF5FA movss [esp+eax*4+0x44], xmm1
    c.eax = c.eax + 0x4u;  // 002BF600 add eax, 0x04
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_002BF5C0;  // 002BF605 jl 0x002BF5C0
loc_002BF607:
    if (int32_t(c.eax) >= int32_t(c.esi)) goto loc_002BF625;  // 002BF609 jnl 0x002BF625
    goto loc_002BF610;  // 002BF60B jmp 0x002BF610
loc_002BF610:
    LoadSS(c, 1, R32(c.esp + c.eax * 4 + 0x38u));  // 002BF610 movss xmm1, dword ptr [esp+eax*4+0x38]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 002BF616 divss xmm1, xmm0
    W32(c.esp + c.eax * 4 + 0x38u, c.xmm[1].u[0]);  // 002BF61A movss [esp+eax*4+0x38], xmm1
    c.eax = c.eax + 1u;  // 002BF620 inc eax
    if (int32_t(c.eax) < int32_t(c.esi)) goto loc_002BF610;  // 002BF623 jl 0x002BF610
loc_002BF625:
    c.edi = R32(c.esp + 0xD0u);  // 002BF625 mov edi, [esp+0xD0]
    c.ecx = R32(c.edi);  // 002BF62C mov ecx, [edi]
    Push(c, 0x0u);  // 002BF62E push 0x00
    Push(c, c.ecx);  // 002BF630 push ecx
    c.ecx = c.esp + 0x90u;  // 002BF631 lea ecx, [esp+0x90]
    CallAt(c, 0x00087AD0, 0x002BF63D);  // 002BF638 call 0x00087AD0
    c.edx = R32(c.edi);  // 002BF63D mov edx, [edi]
    Push(c, 0x0u);  // 002BF63F push 0x00
    Push(c, c.edx);  // 002BF641 push edx
    c.ecx = c.esp + 0x60u;  // 002BF642 lea ecx, [esp+0x60]
    CallAt(c, 0x00087AD0, 0x002BF64B);  // 002BF646 call 0x00087AD0
    c.eax = R32(c.esp + 0xE0u);  // 002BF64B mov eax, [esp+0xE0]
    c.edx = R32(c.esp + 0x18u);  // 002BF652 mov edx, [esp+0x18]
    Push(c, c.eax);  // 002BF656 push eax
    c.eax = uint32_t(R16(c.edx + 0x36u));  // 002BF657 movzx eax, word ptr [edx+0x36]
    Push(c, 0x1u);  // 002BF65B push 0x01
    Push(c, 0x0u);  // 002BF65D push 0x00
    Push(c, c.edi);  // 002BF65F push edi
    c.edi = R32(c.esp + c.esi * 4 + 0xA4u);  // 002BF660 mov edi, [esp+esi*4+0xA4]
    c.ecx = c.esp + 0x98u;  // 002BF667 lea ecx, [esp+0x98]
    Push(c, c.ecx);  // 002BF66E push ecx
    c.eax = c.eax + c.edi;  // 002BF66F add eax, edi
    Push(c, c.eax);  // 002BF671 push eax
    CallAt(c, 0x002BEB60, 0x002BF677);  // 002BF672 call 0x002BEB60
    LoadSS(c, 0, R32(0x83EB20u));  // 002BF677 movss xmm0, dword ptr [0x0083EB20]
    c.esp = c.esp + 0x18u;  // 002BF67F add esp, 0x18
    c.esi = c.esi - 1u;  // 002BF682 dec esi
    ua = c.esi; ub = 0x1u;
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002BF686 movss [esp+0x20], xmm0
    if (int32_t(ua) < int32_t(ub)) goto loc_002BF715;  // 002BF68C jl 0x002BF715
    c.ebp = R32(c.esp + 0x18u);  // 002BF692 mov ebp, [esp+0x18]
    c.edi = c.esp + c.esi * 4 + 0x94u;  // 002BF696 lea edi, [esp+esi*4+0x94]
    c.ecx = c.ecx;  // 002BF69D lea ecx, [ecx]
loc_002BF6A0:
    c.ecx = R32(c.esp + 0xE0u);  // 002BF6A0 mov ecx, [esp+0xE0]
    LoadSS(c, 0, R32(c.esp + c.esi * 4 + 0x38u));  // 002BF6A7 movss xmm0, dword ptr [esp+esi*4+0x38]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x20u);  // 002BF6AD divss xmm0, [esp+0x20]
    Push(c, c.ecx);  // 002BF6B3 push ecx
    c.ecx = uint32_t(R16(c.ebp + 0x36u));  // 002BF6B4 movzx ecx, word ptr [ebp+0x36]
    Push(c, 0x1u);  // 002BF6B8 push 0x01
    Push(c, 0x0u);  // 002BF6BA push 0x00
    c.edx = c.esp + 0x94u;  // 002BF6BC lea edx, [esp+0x94]
    Push(c, c.edx);  // 002BF6C3 push edx
    c.eax = c.esp + 0x68u;  // 002BF6C4 lea eax, [esp+0x68]
    Push(c, c.eax);  // 002BF6C8 push eax
    c.ecx = c.ecx + R32(c.edi);  // 002BF6C9 add ecx, [edi]
    Push(c, c.ecx);  // 002BF6CB push ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 002BF6CC movss [esp+0x44], xmm0
    CallAt(c, 0x002BEB60, 0x002BF6D7);  // 002BF6D2 call 0x002BEB60
    c.ecx = R32(c.esp + 0x44u);  // 002BF6D7 mov ecx, [esp+0x44]
    c.edx = c.esp + 0xA0u;  // 002BF6DB lea edx, [esp+0xA0]
    Push(c, c.edx);  // 002BF6E2 push edx
    c.eax = c.esp + 0x74u;  // 002BF6E3 lea eax, [esp+0x74]
    Push(c, c.eax);  // 002BF6E7 push eax
    Push(c, c.ecx);  // 002BF6E8 push ecx
    Push(c, c.edx);  // 002BF6E9 push edx
    CallAt(c, 0x00087890, 0x002BF6EF);  // 002BF6EA call 0x00087890
    LoadSS(c, 0, R32(0x83EB20u));  // 002BF6EF movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x54u);  // 002BF6F7 subss xmm0, [esp+0x54]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x48u));  // 002BF6FD mulss xmm0, [esp+0x48]
    c.esp = c.esp + 0x28u;  // 002BF703 add esp, 0x28
    c.esi = c.esi - 1u;  // 002BF706 dec esi
    c.edi = c.edi - 0x4u;  // 002BF707 sub edi, 0x04
    ua = c.esi; ub = 0x1u;
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002BF70D movss [esp+0x20], xmm0
    if (int32_t(ua) >= int32_t(ub)) goto loc_002BF6A0;  // 002BF713 jnl 0x002BF6A0
loc_002BF715:
    c.ecx = R32(c.esp + 0xD0u);  // 002BF715 mov ecx, [esp+0xD0]
    c.eax = c.esp + 0x88u;  // 002BF71C lea eax, [esp+0x88]
    Push(c, c.eax);  // 002BF723 push eax
    CallAt(c, 0x00086E50, 0x002BF729);  // 002BF724 call 0x00086E50
    c.ecx = c.esp + 0x58u;  // 002BF729 lea ecx, [esp+0x58]
    W8(c.esp + 0x12u, uint8_t(0x1u));  // 002BF72D mov byte ptr [esp+0x12], 0x01
    CallAt(c, 0x00086DA0, 0x002BF737);  // 002BF732 call 0x00086DA0
    c.ecx = c.esp + 0x88u;  // 002BF737 lea ecx, [esp+0x88]
    CallAt(c, 0x00086DA0, 0x002BF743);  // 002BF73E call 0x00086DA0
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 002BF743 movss xmm2, dword ptr [esp+0x24]
    c.xmm[1] = X86Xmm{};  // 002BF749 xorps xmm1, xmm1
    c.edi = R32(c.esp + 0x1Cu);  // 002BF74C mov edi, [esp+0x1C]
loc_002BF750:
    c.eax = R32(c.esp + 0x14u);  // 002BF750 mov eax, [esp+0x14]
    c.ebx = c.ebx + 1u;  // 002BF754 inc ebx
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_002BF2F6;  // 002BF757 jl 0x002BF2F6
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x12u)));  // 002BF75D mov al, byte ptr [esp+0x12]
    if ((c.eax & 0xFF) != 0) goto loc_002BF7C0;  // 002BF763 jnz 0x002BF7C0
loc_002BF765:
    c.esi = R32(c.esp + 0xD0u);  // 002BF765 mov esi, [esp+0xD0]
    c.ecx = R32(c.esi);  // 002BF76C mov ecx, [esi]
    Push(c, 0x0u);  // 002BF76E push 0x00
    Push(c, c.ecx);  // 002BF770 push ecx
    c.ecx = c.esp + 0x60u;  // 002BF771 lea ecx, [esp+0x60]
    CallAt(c, 0x00087AD0, 0x002BF77A);  // 002BF775 call 0x00087AD0
    c.edx = R32(c.esp + 0xE0u);  // 002BF77A mov edx, [esp+0xE0]
    c.eax = R32(c.esp + 0xDCu);  // 002BF781 mov eax, [esp+0xDC]
    c.ecx = R32(c.esp + 0xD8u);  // 002BF788 mov ecx, [esp+0xD8]
    Push(c, c.edx);  // 002BF78F push edx
    Push(c, c.eax);  // 002BF790 push eax
    c.eax = R32(c.esp + 0x20u);  // 002BF791 mov eax, [esp+0x20]
    Push(c, c.ecx);  // 002BF795 push ecx
    c.ecx = uint32_t(R16(c.eax + 0x36u));  // 002BF796 movzx ecx, word ptr [eax+0x36]
    Push(c, c.esi);  // 002BF79A push esi
    c.edx = c.esp + 0x68u;  // 002BF79B lea edx, [esp+0x68]
    Push(c, c.edx);  // 002BF79F push edx
    c.ecx = c.ecx + c.edi;  // 002BF7A0 add ecx, edi
    Push(c, c.ecx);  // 002BF7A2 push ecx
    CallAt(c, 0x002BEB60, 0x002BF7A8);  // 002BF7A3 call 0x002BEB60
    c.esp = c.esp + 0x18u;  // 002BF7A8 add esp, 0x18
    c.edx = c.esp + 0x58u;  // 002BF7AB lea edx, [esp+0x58]
    Push(c, c.edx);  // 002BF7AF push edx
    c.ecx = c.esi;  // 002BF7B0 mov ecx, esi
    CallAt(c, 0x00086E50, 0x002BF7B7);  // 002BF7B2 call 0x00086E50
    c.ecx = c.esp + 0x58u;  // 002BF7B7 lea ecx, [esp+0x58]
    CallAt(c, 0x00086DA0, 0x002BF7C0);  // 002BF7BB call 0x00086DA0
loc_002BF7C0:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 002BF7C0 mov al, byte ptr [esp+0x13]
    c.edi = Pop(c);  // 002BF7C4 pop edi
    c.esi = Pop(c);  // 002BF7C5 pop esi
    c.ebp = Pop(c);  // 002BF7C6 pop ebp
    c.ebx = Pop(c);  // 002BF7C7 pop ebx
    c.esp = c.esp + 0xB8u;  // 002BF7C8 add esp, 0xB8
    return Ret(c);  // 002BF7CE ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002BEB60) { decomp::exact::AnimTree_CalcPose_r(ctx); }

// ---- a3 round 1 ----
// Agent 3, round 1: small functions of 0x1E0000 and above: the at-exit clear of the NAL class map.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r1.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// AtExit_NalClassMap_903fe0 (00379DC0): at exit: the NAL class map 0x903FE0 cleared (HashStrMap_Clear)
void AtExit_NalClassMap_903fe0(X86Context& c) {
    c.ecx = 0x903FE0u;  // 00379DC0 mov ecx, 0x903FE0
    return Jump(c, 0x00094010);  // 00379DC5 jmp 0x00094010
}
}  // namespace decomp

DECOMP_FUNC(00379DC0) { decomp::AtExit_NalClassMap_903fe0(ctx); }

// ---- a1 round 8 ----
// Agent 1, round 8: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// AnimScript_Construct (0001DC10): an anim script made: its name hash table set up (HashStr_Init, Com_HashKeyNoCase), its entity found (G_FindEntityByIntField), its clip's position, rotation and float channels found and its weights made (Z_Malloc, AnimWeights_Construct)
void AnimScript_Construct(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    W32(c.ebx, 0x832624u);  // 0001DC10 mov dword ptr [ebx], 0x832624
    W32(c.ebx + 0x4u, c.eax);  // 0001DC16 mov [ebx+0x04], eax
    c.esp = c.esp - 0x40u;  // 0001DC19 sub esp, 0x40
    Push(c, c.ebp);  // 0001DC1C push ebp
    Push(c, c.esi);  // 0001DC1D push esi
    c.esi = c.ecx;  // 0001DC1E mov esi, ecx
    c.ecx = R32(c.esi);  // 0001DC20 mov ecx, [esi]
    W32(c.ebx + 0x8u, c.ecx);  // 0001DC22 mov [ebx+0x08], ecx
    c.edx = R32(c.esi + 0x4u);  // 0001DC25 mov edx, [esi+0x04]
    W32(c.ebx + 0xCu, c.edx);  // 0001DC28 mov [ebx+0x0C], edx
    c.eax = R32(c.esi + 0x8u);  // 0001DC2B mov eax, [esi+0x08]
    W32(c.ebx + 0x10u, c.eax);  // 0001DC2E mov [ebx+0x10], eax
    c.ecx = R32(c.esi + 0xCu);  // 0001DC31 mov ecx, [esi+0x0C]
    W32(c.ebx + 0x14u, c.ecx);  // 0001DC34 mov [ebx+0x14], ecx
    c.edx = R32(c.esi + 0x10u);  // 0001DC37 mov edx, [esi+0x10]
    W32(c.ebx + 0x18u, c.edx);  // 0001DC3A mov [ebx+0x18], edx
    c.eax = R32(c.esi + 0x14u);  // 0001DC3D mov eax, [esi+0x14]
    W32(c.ebx + 0x1Cu, c.eax);  // 0001DC40 mov [ebx+0x1C], eax
    c.ecx = R32(c.esi + 0x18u);  // 0001DC43 mov ecx, [esi+0x18]
    W32(c.ebx + 0x20u, c.ecx);  // 0001DC46 mov [ebx+0x20], ecx
    c.edx = R32(c.esi + 0x1Cu);  // 0001DC49 mov edx, [esi+0x1C]
    W32(c.ebx + 0x24u, c.edx);  // 0001DC4C mov [ebx+0x24], edx
    c.ebp = 0u;  // 0001DC4F xor ebp, ebp
    W32(c.ebx + 0x28u, c.ebp);  // 0001DC51 mov [ebx+0x28], ebp
    W32(c.ebx + 0x2Cu, c.ebp);  // 0001DC54 mov [ebx+0x2C], ebp
    W32(c.ebx + 0x30u, c.ebp);  // 0001DC57 mov [ebx+0x30], ebp
    W32(c.ebx + 0x40u, c.ebp);  // 0001DC5A mov [ebx+0x40], ebp
    W32(c.ebx + 0xA8u, c.ebp);  // 0001DC5D mov [ebx+0xA8], ebp
    W32(c.ebx + 0xB8u, c.ebp);  // 0001DC63 mov [ebx+0xB8], ebp
    Push(c, c.edi);  // 0001DC69 push edi
    W32(c.ebx + 0xCCu, c.xmm[0].u[0]);  // 0001DC6A movss [ebx+0xCC], xmm0
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 0001DC72 movss xmm0, dword ptr [esp+0x50]
    Push(c, 0x832A58u);  // 0001DC78 push 0x832A58
    c.ecx = c.esp + 0x30u;  // 0001DC7D lea ecx, [esp+0x30]
    W32(c.ebx + 0xC8u, c.ebp);  // 0001DC81 mov [ebx+0xC8], ebp
    W32(c.ebx + 0xD0u, c.xmm[0].u[0]);  // 0001DC87 movss [ebx+0xD0], xmm0
    CallAt(c, 0x00011060, 0x0001DC94);  // 0001DC8F call 0x00011060
    c.edx = 0u;  // 0001DC94 xor edx, edx
    c.ecx = c.esi;  // 0001DC96 mov ecx, esi
    c.eax = c.eax - c.esi;  // 0001DC98 sub eax, esi
    c.ebx = c.ebx;  // 0001DC9A lea ebx, [ebx]
loc_0001DCA0:
    c.esi = R32(c.ecx);  // 0001DCA0 mov esi, [ecx]
    if (c.esi == R32(c.eax + c.ecx * 1)) {  // 0001DCA5 jnz 0x0001DCC7
        c.edx = c.edx + 1u;  // 0001DCA7 inc edx
        c.ecx = c.ecx + 0x4u;  // 0001DCA8 add ecx, 0x04
        if (int32_t(c.edx) < int32_t(0x8u)) goto loc_0001DCA0;  // 0001DCAE jl 0x0001DCA0
        c.eax = R32(c.ebx + 0x28u);  // 0001DCB0 mov eax, [ebx+0x28]
        c.edi = Pop(c);  // 0001DCB3 pop edi
        c.eax = c.eax | 0x1u;  // 0001DCB4 or eax, 0x01
        c.esi = Pop(c);  // 0001DCB7 pop esi
        W32(c.ebx + 0x28u, c.eax);  // 0001DCB8 mov [ebx+0x28], eax
        W32(c.ebx + 0x2Cu, c.ebp);  // 0001DCBB mov [ebx+0x2C], ebp
        c.eax = c.ebx;  // 0001DCBE mov eax, ebx
        c.ebp = Pop(c);  // 0001DCC0 pop ebp
        c.esp = c.esp + 0x40u;  // 0001DCC1 add esp, 0x40
        return Ret(c, 0x4);  // 0001DCC4 ret 0x04
    }
    c.edx = c.ebx + 0xCu;  // 0001DCC7 lea edx, [ebx+0x0C]
    CallAt(c, 0x00292FE0, 0x0001DCCF);  // 0001DCCA call 0x00292FE0
    Push(c, c.eax);  // 0001DCCF push eax
    c.edi = 0x288u;  // 0001DCD0 mov edi, 0x288
    c.esi = 0x97A8C0u;  // 0001DCD5 mov esi, 0x97A8C0
    CallAt(c, 0x0024D700, 0x0001DCDF);  // 0001DCDA call 0x0024D700
    c.edi = c.eax;  // 0001DCDF mov edi, eax
    ua = c.edi; ub = c.ebp;
    W32(c.esp + 0x50u, c.edi);  // 0001DCE3 mov [esp+0x50], edi
    if (ua == ub) goto loc_0001DE0C;  // 0001DCE7 jz 0x0001DE0C
    c.eax = R32(c.edi + 0x224u);  // 0001DCED mov eax, [edi+0x224]
    W32(c.ebx + 0x2Cu, c.eax);  // 0001DCF3 mov [ebx+0x2C], eax
    c.eax = R32(c.edi + 0x22Cu);  // 0001DCF6 mov eax, [edi+0x22C]
    if (c.eax == c.ebp) goto loc_0001DE02;  // 0001DCFE jz 0x0001DE02
    c.edx = R32(c.eax + 0x38u);  // 0001DD04 mov edx, [eax+0x38]
    c.esi = R32(c.edx + 0x24u);  // 0001DD07 mov esi, [edx+0x24]
    c.eax = c.edx + 0x24u;  // 0001DD0A lea eax, [edx+0x24]
    c.ecx = 0u;  // 0001DD0D xor ecx, ecx
    if (c.esi != c.ebp) goto loc_0001DD1E;  // 0001DD11 jnz 0x0001DD1E
loc_0001DD13:
    c.esi = R32(c.eax + 0x4u);  // 0001DD13 mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 0001DD16 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 0001DD19 inc ecx
    if (c.esi == c.ebp) goto loc_0001DD13;  // 0001DD1C jz 0x0001DD13
loc_0001DD1E:
    c.ecx = R32(c.edx + c.ecx * 4 + 0x24u);  // 0001DD1E mov ecx, [edx+ecx*4+0x24]
    c.edx = R32(c.ecx + 0x8u);  // 0001DD22 mov edx, [ecx+0x08]
    c.esi = R32(c.edx + 0x38u);  // 0001DD25 mov esi, [edx+0x38]
    if (c.esi != c.ebp) {  // 0001DD2A jz 0x0001DD36
        c.eax = R32(c.esi);  // 0001DD2C mov eax, [esi]
        if (c.eax == R32(0x903FDCu)) goto loc_0001DD38;  // 0001DD34 jz 0x0001DD38
    }
    c.esi = 0u;  // 0001DD36 xor esi, esi
loc_0001DD38:
    c.eax = R32(c.edi + 0x22Cu);  // 0001DD38 mov eax, [edi+0x22C]
    if (R32(c.eax + 0x68u) == c.ebp) goto loc_0001DE02;  // 0001DD41 jz 0x0001DE02
    Push(c, 0x832A4Cu);  // 0001DD47 push 0x832A4C
    c.ecx = c.esp + 0x10u;  // 0001DD4C lea ecx, [esp+0x10]
    CallAt(c, 0x00011060, 0x0001DD55);  // 0001DD50 call 0x00011060
    Push(c, 0x832B10u);  // 0001DD55 push 0x832B10
    c.ecx = c.esp + 0x30u;  // 0001DD5A lea ecx, [esp+0x30]
    CallAt(c, 0x00011060, 0x0001DD63);  // 0001DD5E call 0x00011060
    c.ecx = c.esp + 0xCu;  // 0001DD63 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0001DD67 push ecx
    c.edx = c.esp + 0x30u;  // 0001DD68 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0001DD6C push edx
    c.edi = c.ebx + 0xA8u;  // 0001DD6D lea edi, [ebx+0xA8]
    Push(c, c.edi);  // 0001DD73 push edi
    CallAt(c, 0x00022EB0, 0x0001DD79);  // 0001DD74 call 0x00022EB0
    if (R32(c.edi) == c.ebp) {  // 0001DD7B jnz 0x0001DDA9
        Push(c, 0x832A4Cu);  // 0001DD7D push 0x832A4C
        c.ecx = c.esp + 0x30u;  // 0001DD82 lea ecx, [esp+0x30]
        CallAt(c, 0x00011060, 0x0001DD8B);  // 0001DD86 call 0x00011060
        Push(c, 0x832B04u);  // 0001DD8B push 0x832B04
        c.ecx = c.esp + 0x10u;  // 0001DD90 lea ecx, [esp+0x10]
        CallAt(c, 0x00011060, 0x0001DD99);  // 0001DD94 call 0x00011060
        c.eax = c.esp + 0x2Cu;  // 0001DD99 lea eax, [esp+0x2C]
        Push(c, c.eax);  // 0001DD9D push eax
        c.ecx = c.esp + 0x10u;  // 0001DD9E lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0001DDA2 push ecx
        Push(c, c.edi);  // 0001DDA3 push edi
        CallAt(c, 0x00022EB0, 0x0001DDA9);  // 0001DDA4 call 0x00022EB0
    }
    Push(c, 0x832A40u);  // 0001DDA9 push 0x832A40
    c.ecx = c.esp + 0x30u;  // 0001DDAE lea ecx, [esp+0x30]
    CallAt(c, 0x00011060, 0x0001DDB7);  // 0001DDB2 call 0x00011060
    Push(c, 0x832A30u);  // 0001DDB7 push 0x832A30
    c.ecx = c.esp + 0x10u;  // 0001DDBC lea ecx, [esp+0x10]
    CallAt(c, 0x00011060, 0x0001DDC5);  // 0001DDC0 call 0x00011060
    c.edx = c.esp + 0x2Cu;  // 0001DDC5 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0001DDC9 push edx
    c.eax = c.esp + 0x10u;  // 0001DDCA lea eax, [esp+0x10]
    Push(c, c.eax);  // 0001DDCE push eax
    c.eax = c.ebx + 0xB8u;  // 0001DDCF lea eax, [ebx+0xB8]
    Push(c, c.eax);  // 0001DDD5 push eax
    CallAt(c, 0x00023000, 0x0001DDDB);  // 0001DDD6 call 0x00023000
    Push(c, 0xCu);  // 0001DDDB push 0x0C
    CallAt(c, 0x00042C10, 0x0001DDE2);  // 0001DDDD call 0x00042C10
    c.ecx = c.eax;  // 0001DDE2 mov ecx, eax
    c.esp = c.esp + 0x4u;  // 0001DDE4 add esp, 0x04
    if (c.ecx != c.ebp) {  // 0001DDE9 jz 0x0001DDF6
        c.eax = c.esi;  // 0001DDEB mov eax, esi
        c.esi = c.ecx;  // 0001DDED mov esi, ecx
        CallAt(c, 0x0001CD80, 0x0001DDF4);  // 0001DDEF call 0x0001CD80
        goto loc_0001DDF8;  // 0001DDF4 jmp 0x0001DDF8
    }
    c.eax = 0u;  // 0001DDF6 xor eax, eax
loc_0001DDF8:
    c.edi = R32(c.esp + 0x50u);  // 0001DDF8 mov edi, [esp+0x50]
    W32(c.ebx + 0xC8u, c.eax);  // 0001DDFC mov [ebx+0xC8], eax
loc_0001DE02:
    W32(c.edi + 0x2A4u, R32(c.edi + 0x2A4u) | 0x40000000u);  // 0001DE02 or dword ptr [edi+0x2A4], 0x40000000
loc_0001DE0C:
    c.edi = Pop(c);  // 0001DE0C pop edi
    c.esi = Pop(c);  // 0001DE0D pop esi
    c.eax = c.ebx;  // 0001DE0E mov eax, ebx
    c.ebp = Pop(c);  // 0001DE10 pop ebp
    c.esp = c.esp + 0x40u;  // 0001DE11 add esp, 0x40
    return Ret(c, 0x4);  // 0001DE14 ret 0x04
}

}  // namespace
}  // namespace
DECOMP_FUNC(0001DC10) { decomp::AnimScript_Construct(ctx); }
