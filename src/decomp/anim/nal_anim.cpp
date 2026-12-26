// anim / nal_anim: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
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

// a script reference (ecx) cleared to none; this in eax
uint32_t AnimScriptRef_Construct(uint32_t self) {
    CallRegs(kSetRef, {{&X86Context::ecx, self}, {&X86Context::esi, self}}, {0});
    return self;
}

// Anim_CreateClipState: a clip's state object (0x10 bytes, NAL_AnimState_Init with the clip), allocated in the
// client's memory context (index, -1 for the current one); the state, or 0
uint32_t Anim_CreateClipState(uint32_t context, uint32_t clip) {
    uint8_t saved = 0;
    if (context != 0xFFFFFFFFu) {
        saved = title_global<uint8_t>(0x0095F5D0);
        const uint32_t stack = title_global<uint32_t>(0x0095F638);
        title_global<uint8_t>(0x0095F5D1) = 0;
        title_global<uint8_t>(0x0095F5D0) = 1;
        CallRegs(0x0028F6C0, {{&X86Context::esi, stack}, {&X86Context::edi, context}}, {});
    }
    const uint32_t p = Call(kAlloc, {0x10, 4, 0});
    const uint32_t state = p != 0 ? CallRegs(0x00087AD0, {{&X86Context::ecx, p}}, {clip, 0}) : 0;
    if (context != 0xFFFFFFFFu) {
        const uint32_t stack = title_global<uint32_t>(0x0095F638);
        title_global<uint8_t>(0x0095F5D1) = 0;
        title_global<uint8_t>(0x0095F5D0) = saved;
        CallRegs(0x0028C690, {{&X86Context::edx, stack}, {&X86Context::edi, context}}, {});
    }
    return state;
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

// this in ecx
DECOMP_FUNC(0001DC00) {
    ctx.eax = decomp::AnimScriptRef_Construct(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the memory context in eax, the clip on the stack
DECOMP_FUNC(0001DB80) {
    ctx.eax = decomp::Anim_CreateClipState(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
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

// NAL_SampleOrCopy (002B7D50): with a track (esi): sampled and its looping bit (+0x10, +0x34 bit 1) returned; else
// the state copied and 0 (in: ESI)
void NAL_SampleOrCopy(X86Context& c) {
    if (c.esi != 0) {
        Push(c, c.edx);
        c.edx = R32(c.esp + 0x10u);
        Push(c, c.edx);
        Push(c, c.eax);
        c.eax = R32(c.esp + 0x10u);
        Push(c, c.ecx);
        c.ecx = R32(c.esp + 0x18u);
        Push(c, c.eax);
        Push(c, c.ecx);
        c.ecx = c.esi;
        CallAt(c, 0x000881C0, 0x002B7D6D);
        c.edx = R32(c.esi + 0x10u);
        c.eax = R32(c.edx + 0x34u);
        c.eax = c.eax >> 1u;
        c.eax = c.eax & 0x1u;
        return Ret(c);
    }
    Push(c, c.eax);
    CallAt(c, 0x00086E50, 0x002B7D7F);
    SetLow8(c.eax, 0u);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002B7D50) { decomp::NAL_SampleOrCopy(ctx); }

// ---- from nal_anim.cpp ----
// The NAL animation library: its managers' lookups and releases, the anim objects' destructors, the registered
// channel classes and the player's bindings.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {

void AnimTransform_Multiply(uint32_t out, uint32_t a, uint32_t b);  // anim_script.cpp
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

// NAL_FindClip: the clip manager's (0x00909830) lookup of name
uint32_t NAL_FindClip(uint32_t name) { return Virtual(title_global<uint32_t>(0x00909830), 0x08, {name}); }

// NAL_FindSkeleton: the skeleton manager's (0x00909838) lookup of name
uint32_t NAL_FindSkeleton(uint32_t name) { return Virtual(title_global<uint32_t>(0x00909838), 0x08, {name}); }

// NAL_PtrField4: p's +4, or 0 without p
uint32_t NAL_PtrField4(uint32_t p) { return p != 0 ? at<uint32_t>(p, 4) : 0; }

// NAL_AnimFile_Release, NAL_Manager828_Release, NAL_Skeleton_Release: the item handed back to its manager
uint32_t NAL_ManagerRelease(uint32_t manager_global, uint32_t item) {
    return Virtual(title_global<uint32_t>(manager_global), 0x20, {item, 0, 0});
}

// NAL_GenericAnim_DestroyState: a state (if any) destroyed (NAL_AnimState_Destroy) and freed; eax is the free's
// result then, untouched otherwise
void NAL_GenericAnim_DestroyState(uint32_t state, uint32_t& eax) {
    if (state == 0) return;
    CallRegs(0x00086DA0, {{&X86Context::ecx, state}}, {});
    eax = Call(kFreeAligned, {state});
}

// the deleting destructors of NAL_AnimTrack (0x87420), NAL_AnimPlayer (0x8ED50) and NAL_StreamedAnim (0x8E370):
// the destructor, then the free when flags bit 0 is set; self
uint32_t NAL_DeletingDtor(uint32_t self, uint32_t flags, uint32_t dtor) {
    CallRegs(dtor, {{&X86Context::ecx, self}}, {});
    if (flags & 1) Call(kFreeAligned, {self});
    return self;
}

// NAL_GenericAnim_DeletingDtor: its state (+0xc8) destroyed, the base vtable set, freed when flags bit 0 is set
uint32_t NAL_GenericAnim_DeletingDtor(uint32_t self, uint32_t flags) {
    CallRegs(0x00086DA0, {{&X86Context::ecx, self + 0xC8}}, {});
    at<uint32_t>(self, 0) = 0x007C2370;
    if (flags & 1) Call(kFreeAligned, {self});
    return self;
}

// NAL_AnimTrackBase_DeletingDtor: the base vtable set, its clip's (+0x10) user count (+0x3c) dropped, freed when
// flags bit 0 is set
uint32_t NAL_AnimTrackBase_DeletingDtor(uint32_t self, uint32_t flags) {
    const uint32_t clip = at<uint32_t>(self, 0x10);
    at<uint32_t>(self, 0) = 0x007C3250;
    at<uint32_t>(clip, 0x3C) -= 1;
    if (flags & 1) Call(kFreeAligned, {self});
    return self;
}

// NAL_InitRegisteredTypes: each registered type (the list at 0x00909840, linked at +4) initialised by its first
// virtual; eax is the last one's result, untouched without any
void NAL_InitRegisteredTypes(uint32_t& eax) {
    for (uint32_t type = title_global<uint32_t>(0x00909840); type != 0; type = at<uint32_t>(type, 4))
        eax = Virtual(type, 0x00, {});
}

// NAL_ChannelClass_Register: the class (ecx) registered with the channel registry (0x00903ff4) under its name
// (+8, made a name object on the stack) with its id (+0xc)
uint32_t NAL_ChannelClass_Register(uint32_t self) {
    GuestArray<uint32_t, 8> name({});
    const uint32_t str = at<uint32_t>(self, 0x08);
    const uint32_t eax = CallRegs(0x00011060, {{&X86Context::ecx, name.addr()}, {&X86Context::eax, str}}, {str});
    return CallRegs(0x00093C70, {{&X86Context::ecx, 0x00903FF4}, {&X86Context::eax, eax}},
                    {name.addr(), at<uint32_t>(self, 0x0C)});
}

// NAL_GenericAnim_GetRootTransform: the anim's (ecx) root transform (+0xd8, an offset into the state's data at +8;
// the identity at 0x00909850 when negative), 8 dwords copied to out; eax ends as the offset
uint32_t NAL_GenericAnim_GetRootTransform(uint32_t self, uint32_t state, uint32_t out) {
    const uint32_t offset = at<uint32_t>(self, 0xD8);
    const uint32_t src = int32_t(offset) >= 0 ? offset + at<uint32_t>(state, 0x08) : 0x00909850;
    for (uint32_t i = 0; i < 32; i += 4) at<uint32_t>(out, i) = at<uint32_t>(src, i);
    return offset;
}

// NAL_ClipSetPlayer_Create: a clip set player (0x20 bytes) for the owner (ecx), NAL_ClipSetPlayer_Init with a and b;
// the player, or 0
uint32_t NAL_ClipSetPlayer_Create(uint32_t owner, uint32_t a, uint32_t b) {
    const uint32_t p = Call(kAlloc, {0x20, 4, 0});
    if (p == 0) return 0;
    return CallRegs(0x0008F0D0, {{&X86Context::ecx, p}, {&X86Context::eax, p}}, {owner, a, b});
}

// NAL_BlockCache_FreeAll: each block of the cache's (ecx) list (+8, linked at +8) unlinked and handed to its
// allocator's (+0) free virtual with its size (+0xc)
void NAL_BlockCache_FreeAll(uint32_t self) {
    while (at<uint32_t>(self, 0x08) != 0) {
        const uint32_t block = at<uint32_t>(self, 0x08);
        at<uint32_t>(self, 0x08) = at<uint32_t>(block, 0x08);
        const uint32_t size = at<uint32_t>(block, 0x0C);
        VirtualEax(at<uint32_t>(self, 0), 0x08, block, {block, size});
    }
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

// NAL_GroupedAnimFile_ForEachClip: each clip of each group of the file (groups at +0x34 linked at +0, clips at the
// group's +8 linked at +4) given its third virtual; eax is the last one's result, the file without any
uint32_t NAL_GroupedAnimFile_ForEachClip(uint32_t file) {
    uint32_t eax = file;
    for (uint32_t group = at<uint32_t>(file, 0x34); group != 0; group = at<uint32_t>(group, 0))
        for (uint32_t clip = at<uint32_t>(group, 0x08); clip != 0; clip = at<uint32_t>(clip, 0x04))
            eax = VirtualEax(clip, 0x08, eax, {});
    return eax;
}

// NAL_AnimPlayer_Dtor: the player's (ecx) vtable set; each binding (+8, linked at +0xc) unlinked, its anim (+0)
// given its fourth virtual, its state (+8, if any) deleted, then freed
void NAL_AnimPlayer_Dtor(uint32_t self) {
    at<uint32_t>(self, 0) = 0x007C3C60;
    while (at<uint32_t>(self, 0x08) != 0) {
        const uint32_t binding = at<uint32_t>(self, 0x08);
        at<uint32_t>(self, 0x08) = at<uint32_t>(binding, 0x0C);
        VirtualEax(at<uint32_t>(binding, 0), 0x0C, at<uint32_t>(binding, 0x0C), {});
        const uint32_t state = at<uint32_t>(binding, 0x08);
        if (state != 0) Virtual(state, 0x00, {1});
        Call(kFreeAligned, {binding});
    }
}
namespace {

// the channels' copy: each of the state type's channels (0x30 bytes from its +0x88; as many as the frame's count,
// the type's +0x64 table of 0x14-byte entries, or +0x84 before the first frame) given the copy virtual (+0x38 of its
// class at +0x20) with the two cursors (dst, src) it advances; eax the last result, none without any
uint32_t CopyChannels(uint32_t self, uint32_t frame, uint32_t dst_slot, uint32_t src_slot, uint32_t src,
                      uint32_t none) {
    const uint32_t type = at<uint32_t>(self, 0);
    uint32_t n = int32_t(frame - 1) >= 0 ? at<uint32_t>(at<uint32_t>(type, 0x64), frame * 20 - 8)
                                         : at<uint32_t>(type, 0x84);
    at<uint32_t>(self, 0x04) = frame;
    at<uint32_t>(src_slot, 0) = at<uint32_t>(src, 0x08);
    at<uint32_t>(dst_slot, 0) = at<uint32_t>(self, 0x08);
    uint32_t channel = at<uint32_t>(type, 0x88);
    uint32_t eax = none;
    if (int32_t(n) > 0) {
        do {
            eax = VirtualEax(at<uint32_t>(channel, 0x20), 0x38, dst_slot, {channel, dst_slot, src_slot});
            channel += 0x30;
        } while (--n != 0);
    }
    return eax;
}
}  // namespace

// NAL_AnimState_Copy: the state (ecx) made a copy of src at its frame (+4); dst_slot (the game's local) and the
// argument slot hold the cursors; eax as the game leaves it (src's data without channels)
uint32_t NAL_AnimState_Copy(uint32_t self, uint32_t src, uint32_t dst_slot, uint32_t src_slot) {
    return CopyChannels(self, at<uint32_t>(src, 0x04), dst_slot, src_slot, src, at<uint32_t>(src, 0x08));
}

// NAL_AnimState_CopyRange: the state (ecx) made a copy of src at the given frame; the two argument slots hold the
// cursors (dst, src); eax as the game leaves it (the state's type without channels)
uint32_t NAL_AnimState_CopyRange(uint32_t self, uint32_t src, uint32_t frame, uint32_t dst_slot, uint32_t src_slot) {
    return CopyChannels(self, frame, dst_slot, src_slot, src, at<uint32_t>(self, 0));
}

// NAL_Skeleton_Register: the skeleton by its name (+8) from the skeleton manager (0x00909838) with its user count
// (+0x48) raised; otherwise this one given the vtable of its type (0x00093f10 of the type registry 0x00903fe0 by
// the type name at +0x28: its +0x20's +0x2c), set up (its +0x10 and +8 virtuals), +0x50 cleared and added to the
// manager. The skeleton
uint32_t NAL_Skeleton_Register(uint32_t skel) {
    const uint32_t found = Virtual(title_global<uint32_t>(0x00909838), 0x08, {skel + 0x08});
    if (found != 0) {
        at<uint32_t>(found, 0x48) += 1;
        return found;
    }
    const uint32_t type =
        CallRegs(0x00093F10, {{&X86Context::ecx, 0x00903FE0}, {&X86Context::eax, skel + 0x28}}, {skel + 0x28});
    const uint32_t vtable = at<uint32_t>(at<uint32_t>(type, 0x20), 0x2C);
    at<uint32_t>(skel, 0) = vtable;
    const uint32_t eax = Virtual(skel, 0x10, {});
    VirtualEax(skel, 0x08, eax, {});
    at<uint32_t>(skel, 0x50) = 0;
    Virtual(title_global<uint32_t>(0x00909838), 0x0C, {skel});
    return skel;
}

// NAL_StreamedAnim_Create: a streamed anim (0x7c bytes) for the six arguments, its fields cleared; the anim, or 0
uint32_t NAL_StreamedAnim_Create(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    const uint32_t p = Call(kAlloc, {0x7C, 4, 0});
    if (p == 0) return 0;
    at<uint32_t>(p, 0x20) = a4;
    at<uint32_t>(p, 0x24) = a5;
    at<uint32_t>(p, 0x28) = a0;
    at<uint32_t>(p, 0x44) = a3;
    at<uint32_t>(p, 0x04) = 0;
    at<uint32_t>(p, 0x08) = 0;
    at<uint32_t>(p, 0x0C) = 0;
    at<uint32_t>(p, 0x18) = 0;
    at<uint32_t>(p, 0x1C) = 0;
    at<uint32_t>(p, 0x38) = 0;
    at<uint8_t>(p, 0x78) = 0;
    at<uint8_t>(p, 0x79) = 0;
    at<uint32_t>(p, 0x48) = 0;
    at<float>(p, 0x10) = 0.0f;
    at<float>(p, 0x14) = 0.0f;
    at<uint32_t>(p, 0) = 0x007C3C70;
    at<uint32_t>(p, 0x58) = a1;
    at<uint32_t>(p, 0x70) = a2;
    for (int i = 0; i < 4; i++) t_ctx->xmm[0].u[i] = 0;
    return p;
}

// NAL_BlockCache_Touch: the block moved to the front (+8) of the cache's (ecx) list (prev +4, next +8; +4 the
// back); the block
uint32_t NAL_BlockCache_Touch(uint32_t cache, uint32_t block) {
    if (block == 0 || at<uint32_t>(cache, 0x08) == block) return block;
    const uint32_t prev = at<uint32_t>(block, 0x04);
    if (prev != 0) at<uint32_t>(prev, 0x08) = at<uint32_t>(block, 0x08);
    else at<uint32_t>(cache, 0x08) = at<uint32_t>(block, 0x08);
    const uint32_t next = at<uint32_t>(block, 0x08);
    if (next != 0) at<uint32_t>(next, 0x04) = at<uint32_t>(block, 0x04);
    else at<uint32_t>(cache, 0x04) = at<uint32_t>(block, 0x04);
    at<uint32_t>(block, 0x04) = 0;
    at<uint32_t>(block, 0x08) = at<uint32_t>(cache, 0x08);
    const uint32_t head = at<uint32_t>(cache, 0x08);
    if (head != 0) at<uint32_t>(head, 0x04) = block;
    else at<uint32_t>(cache, 0x04) = block;
    at<uint32_t>(cache, 0x08) = block;
    return block;
}

// NAL_AnimState_Destroy: each channel of the state's (ecx) type (as many as +0x84) given its free virtual (+0x34 of
// its class) with a cursor over the state's data (+8); the data then freed when the state owns it (+0xc), or put
// back to the pool when it is one of the pool's blocks (0x00904010..0x00906810). eax as the game leaves it
void NAL_AnimState_Destroy(uint32_t state, uint32_t& eax) {
    const uint32_t type = at<uint32_t>(state, 0);
    if (type == 0) return;
    GuestArray<uint32_t, 1> cursor({at<uint32_t>(state, 0x08)});
    eax = at<uint32_t>(type, 0x84);
    uint32_t channel = at<uint32_t>(type, 0x88);
    if (int32_t(eax) > 0) {
        uint32_t i = 0;
        do {
            VirtualEax(at<uint32_t>(channel, 0x20), 0x34, cursor.addr(), {channel, cursor.addr()});
            eax = at<uint32_t>(type, 0x84);
            i++;
            channel += 0x30;
        } while (int32_t(i) < int32_t(eax));
    }
    const uint8_t owned = at<uint8_t>(state, 0x0C);
    eax = (eax & ~0xFFu) | owned;
    if (owned != 0) {
        eax = Call(kFreeAligned, {at<uint32_t>(state, 0x08)});
        return;
    }
    const uint32_t data = at<uint32_t>(state, 0x08);
    if (data >= 0x00904010 && data < 0x00906810) {
        eax = at<uint32_t>(title_global<uint32_t>(0x00906814), 0x0090400C);
        title_global<uint32_t>(0x00906814) = eax;
    }
}

// NAL_AnimTrack_Dtor: the track's (ecx) entry in the shared table (0x00906810, 0x43 chains by its +0xc and its
// clip's +0x30) released, freed with its last user; its state (+0x14) destroyed, the base vtable set and the clip's
// (+0x10) user count (+0x3c) dropped
void NAL_AnimTrack_Dtor(uint32_t self, uint32_t& eax) {
    const uint32_t clip = at<uint32_t>(self, 0x10);
    at<uint32_t>(self, 0) = 0x007C3258;
    const uint32_t hash = (((at<uint32_t>(self, 0x0C) >> 3) ^ at<uint32_t>(clip, 0x30)) >> 3) % 0x43;
    uint32_t prev = 0;
    uint32_t node = at<uint32_t>(title_global<uint32_t>(0x00906810), hash * 4);
    eax = node;
    if (node != 0) {
        const uint32_t entry = at<uint32_t>(self, 0x2C);
        while (entry != node) {
            prev = node;
            node = at<uint32_t>(node, 0x04);
            if (node == 0) break;
        }
        eax = node;
        if (node != 0) {
            at<uint32_t>(entry, 0) -= 1;
            if (at<uint32_t>(at<uint32_t>(self, 0x2C), 0) == 0) {
                if (prev != 0) at<uint32_t>(prev, 0x04) = at<uint32_t>(node, 0x04);
                else at<uint32_t>(title_global<uint32_t>(0x00906810), hash * 4) = at<uint32_t>(node, 0x04);
                eax = CallRegs(kFreeAligned, {{&X86Context::eax, eax}}, {at<uint32_t>(self, 0x2C)});
            }
        }
    }
    NAL_AnimState_Destroy(self + 0x14, eax);
    at<uint32_t>(self, 0) = 0x007C3250;
    at<uint32_t>(at<uint32_t>(self, 0x10), 0x3C) -= 1;
}

// NAL_StreamedAnim_Dtor: the anim's (ecx) vtable set; each request (+8, linked at +0xc) unlinked, its state (+8,
// if any) deleted and its owner (the state's +0x10) given its third virtual, its anim (+0) its fourth, then freed;
// its buffers (+0x38, +0x48, +4) freed, then the player's destructor
void NAL_StreamedAnim_Dtor(uint32_t self) {
    at<uint32_t>(self, 0) = 0x007C3C70;
    while (at<uint32_t>(self, 0x08) != 0) {
        const uint32_t request = at<uint32_t>(self, 0x08);
        at<uint32_t>(self, 0x08) = at<uint32_t>(request, 0x0C);
        uint32_t eax = at<uint32_t>(request, 0x0C);
        const uint32_t state = at<uint32_t>(request, 0x08);
        if (state != 0) {
            const uint32_t owner = at<uint32_t>(state, 0x10);
            VirtualEax(state, 0x00, eax, {1});
            eax = Virtual(owner, 0x08, {});
        }
        const uint32_t anim = at<uint32_t>(request, 0);
        if (anim != 0) VirtualEax(anim, 0x0C, eax, {});
        Call(kFreeAligned, {request});
    }
    Call(kFreeAligned, {at<uint32_t>(self, 0x38)});
    Call(kFreeAligned, {at<uint32_t>(self, 0x48)});
    Call(kFreeAligned, {at<uint32_t>(self, 0x04)});
    NAL_AnimPlayer_Dtor(self);
}

// StaticInit_Vec4_909850: the identity transform's constant (0x00909850) set to (0, 0, 0, 1)
void StaticInit_Vec4_909850() {
    title_global<uint32_t>(0x00909850) = 0;
    title_global<uint32_t>(0x00909854) = 0;
    title_global<uint32_t>(0x00909858) = 0;
    title_global<uint32_t>(0x0090985C) = title_global<uint32_t>(0x0083EB20);
    for (int i = 0; i < 4; i++) t_ctx->xmm[0].u[i] = title_global<uint32_t>(0x00909850 + i * 4);
}

// StaticInit_AnimHashStrings: the anim type (0x00903fac, vtable 0x007c23ac) linked in front of the registered types
// (0x00909840) with its name (0x007c2dcc, a name object at +8) and the two type ids (0x00903f98, 0x00903fdc) after
// it; eax, ecx and edx as the game leaves them
void StaticInit_AnimHashStrings(uint32_t& eax, uint32_t& ecx, uint32_t& edx) {
    GuestArray<uint32_t, 8> name({});
    CallRegs(0x00011060, {{&X86Context::ecx, name.addr()}}, {0x007C2DCC});
    title_global<uint32_t>(0x00903FB0) = title_global<uint32_t>(0x00909840);
    for (uint32_t i = 0; i < 8; i++) title_global<uint32_t>(0x00903FB4 + i * 4) = at<uint32_t>(name.addr(), i * 4);
    eax = title_global<uint32_t>(0x00903F98);
    ecx = title_global<uint32_t>(0x00903FDC);
    edx = at<uint32_t>(name.addr(), 0x1C);
    title_global<uint32_t>(0x00909840) = 0x00903FAC;
    title_global<uint32_t>(0x00903FAC) = 0x007C23AC;
    title_global<uint32_t>(0x00903FD4) = eax;
    title_global<uint32_t>(0x00903FD8) = ecx;
}

// NAL_AnimTrack_SampleFrame: the track's (ecx) frame (first argument) sampled: its block (the frame over the clip's
// block length +0x68, from the clip's block table +0x60) touched in the block cache (0x00903f9c) when it is decoded
// up to the last frame (fourth argument), decoded otherwise (0x000874b0); then NAL_AnimTrack_EvaluateFrame on the
// output (second argument's data) with the remainder, the third argument's data and the track's shared entry; the
// output's +4 set to the last frame. The remainder is left in the first argument's slot; eax is the evaluation's
uint32_t NAL_AnimTrack_SampleFrame(uint32_t self, uint32_t frame, uint32_t out, uint32_t in, uint32_t last,
                                   uint32_t frame_slot) {
    const uint32_t clip = at<uint32_t>(self, 0x10);
    const int32_t length = int32_t(at<uint32_t>(clip, 0x68));
    const uint32_t block_index = uint32_t(int32_t(frame) / length);
    const uint32_t rest = uint32_t(int32_t(frame) % length);
    const uint32_t block = at<uint32_t>(at<uint32_t>(clip, 0x60), block_index * 4);
    at<uint32_t>(frame_slot, 0) = rest;
    if (block != 0 && int32_t(at<uint32_t>(block, 0x10)) <= int32_t(last))
        CallRegs(0x0008F220, {{&X86Context::ecx, 0x00903F9C}, {&X86Context::eax, block}}, {block});
    else
        CallRegs(0x000874B0, {{&X86Context::ecx, self}, {&X86Context::eax, block}}, {block_index, last});
    const uint32_t entry = at<uint32_t>(at<uint32_t>(self, 0x2C), 0x10);
    const uint32_t in_data = at<uint32_t>(in, 0x08);
    const uint32_t table = at<uint32_t>(clip, 0x60);
    const uint32_t result = CallRegs(0x00087690, {{&X86Context::ecx, self}, {&X86Context::eax, table}},
                                     {at<uint32_t>(out, 0x08), at<uint32_t>(table, block_index * 4),
                                      at<uint32_t>(frame_slot, 0), in_data, entry, last});
    at<uint32_t>(out, 0x04) = last;
    return result;
}

// NAL_AnimFile_Register: the file by its name (the first argument, 0x20 bytes) from the file manager (0x0090982c)
// with its user count (+0x44) raised; otherwise the loaded file (second argument) given the name, one user and
// flag 4, fixed up (NAL_AnimFile_Fixup) and added to the manager. The file, or 0 when the fixup fails
uint32_t NAL_AnimFile_Register(uint32_t name, uint32_t file) {
    const uint32_t found = Virtual(title_global<uint32_t>(0x0090982C), 0x08, {name});
    if (found != 0) {
        at<uint32_t>(found, 0x44) += 1;
        return found;
    }
    for (uint32_t i = 0; i < 0x20; i += 4) at<uint32_t>(file, 0x10 + i) = at<uint32_t>(name, i);
    const uint32_t flags = at<uint32_t>(file, 0x04) | 4;
    at<uint32_t>(file, 0x44) = 1;
    at<uint32_t>(file, 0x04) = flags;
    const uint32_t ok = CallRegs(0x0008D9B0, {{&X86Context::eax, flags}}, {file});
    if ((ok & 0xFF) == 0) return 0;
    Virtual(title_global<uint32_t>(0x0090982C), 0x0C, {file});
    return file;
}

// NAL_BlockCache_Free: the block unlinked from the cache's (ecx) list (prev +4, next +8; the cache's +8 front,
// +4 back), its owner's pointer (+0) cleared, then it and its chained extra pieces (+0x14, linked at +0, sizes at
// +4) handed to the allocator's (+0) free virtual with their sizes (the block's +0xc)
void NAL_BlockCache_Free(uint32_t cache, uint32_t block) {
    if (block == 0) return;
    const uint32_t owner = at<uint32_t>(block, 0);
    if (owner != 0) at<uint32_t>(owner, 0) = 0;
    const uint32_t prev = at<uint32_t>(block, 0x04);
    if (prev != 0) at<uint32_t>(prev, 0x08) = at<uint32_t>(block, 0x08);
    else at<uint32_t>(cache, 0x08) = at<uint32_t>(block, 0x08);
    const uint32_t next = at<uint32_t>(block, 0x08);
    if (next != 0) at<uint32_t>(next, 0x04) = at<uint32_t>(block, 0x04);
    else at<uint32_t>(cache, 0x04) = at<uint32_t>(block, 0x04);
    const uint32_t size = at<uint32_t>(block, 0x0C);
    uint32_t piece = at<uint32_t>(block, 0x14);
    VirtualEax(at<uint32_t>(cache, 0), 0x08, block, {block, size});
    while (piece != 0) {
        const uint32_t piece_size = at<uint32_t>(piece, 0x04);
        const uint32_t following = at<uint32_t>(piece, 0);
        VirtualEax(at<uint32_t>(cache, 0), 0x08, piece, {piece, piece_size});
        piece = following;
    }
}
namespace {

// the state's data: from the pool when the state lies in the pool range and it fits, allocated and owned otherwise;
// then each channel of its type given its init virtual (+0x30 of its class) with the cursor (cursor_slot)
void InitData(uint32_t state, uint32_t type, uint32_t cursor_slot) {
    at<uint32_t>(state, 0x08) = 0;
    at<uint8_t>(state, 0x0C) = 0;
    if (state >= title_global<uint32_t>(0x009098F0) && state < title_global<uint32_t>(0x009098F4)) {
        const uint32_t align = at<uint32_t>(type, 0x90);
        const uint32_t offset = (title_global<uint32_t>(0x00906814) + align - 1) & ~(align - 1);
        at<uint32_t>(state, 0x08) = offset + 0x00904010;
        const uint32_t end = (at<uint32_t>(type, 0x8C) + offset + 3) & ~3u;
        const uint32_t top = end + 4;
        if (top > 0x2800) {
            at<uint32_t>(state, 0x08) = 0;
        } else {
            at<uint32_t>(end + 0x00904010, 0) = title_global<uint32_t>(0x00906814);
            title_global<uint32_t>(0x00906814) = top;
        }
    }
    if (at<uint32_t>(state, 0x08) == 0) {
        const uint32_t t = at<uint32_t>(state, 0);
        at<uint32_t>(state, 0x08) = Call(kAlloc, {at<uint32_t>(t, 0x8C), at<uint32_t>(t, 0x90), 0});
        at<uint8_t>(state, 0x0C) = 1;
    }
    at<uint32_t>(cursor_slot, 0) = at<uint32_t>(state, 0x08);
    const uint32_t t = at<uint32_t>(state, 0);
    uint32_t channel = at<uint32_t>(t, 0x88);
    for (int32_t i = 0; i < int32_t(at<uint32_t>(t, 0x84)); i++, channel += 0x30)
        VirtualEax(at<uint32_t>(channel, 0x20), 0x30, cursor_slot, {channel, cursor_slot});
}
}  // namespace

// NAL_AnimState_Init: the state (ecx) for a type (first argument) and owner (second): its data (the type's +0x8c
// bytes, aligned to +0x90) from the pool (0x00904010, its top at 0x00906814, each block followed by the old top)
// when the state itself lies in the pool range (0x009098f0..0x009098f4) and it fits, allocated and owned
// otherwise; then each channel of the type given its init virtual (+0x30 of its class) with a cursor over the data
// (kept in the type argument's slot). The state
uint32_t NAL_AnimState_Init(uint32_t state, uint32_t type, uint32_t owner, uint32_t cursor_slot) {
    at<uint32_t>(state, 0x00) = type;
    at<uint32_t>(state, 0x04) = owner;
    InitData(state, type, cursor_slot);
    return state;
}

// NAL_AnimState_InitFrom: the state (ecx) for src's type and owner, its data as NAL_AnimState_Init; with copy set
// (second argument's low byte) a copy of src at its frame (NAL_AnimState_CopyRange). The state
uint32_t NAL_AnimState_InitFrom(uint32_t state, uint32_t src, uint32_t copy, uint32_t cursor_slot) {
    const uint32_t owner = at<uint32_t>(src, 0x04);
    at<uint32_t>(state, 0x00) = at<uint32_t>(src, 0x00);
    at<uint32_t>(state, 0x04) = owner;
    InitData(state, at<uint32_t>(state, 0), cursor_slot);
    if ((copy & 0xFF) != 0)
        CallRegs(0x00086EC0, {{&X86Context::ecx, state}, {&X86Context::eax, src}}, {src, at<uint32_t>(src, 0x04)});
    return state;
}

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
        AnimTransform_Multiply(product.addr(), local.addr(), up.addr());
        for (uint32_t i = 0; i < 32; i += 4) at<uint32_t>(local.addr(), i) = at<uint32_t>(product.addr(), i);
    }
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out, i) = at<uint32_t>(local.addr(), i);
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(out, 0x10 + i) = at<uint32_t>(local.addr(), 0x10 + i);
    for (int i = 0; i < 4; i++) t_ctx->xmm[0].u[i] = 0;
    t_ctx->xmm[0].u[0] = at<uint32_t>(out, 0x18);
}

// NAL_BlockCache_Extend: the block (first argument) touched in the cache (ecx), then its chain of extra pieces
// (+0x14, linked at +0) grown downward from the clip's last frame to the first frame wanted (third argument): each
// frame's piece (the frame table, the second argument's +4, times the stride, fourth argument, plus 0x10) from the
// allocator's (+0) second virtual, the cache's back block (+4) freed while that fails. The second argument's slot
// keeps the chain's last piece
void NAL_BlockCache_Extend(uint32_t cache, uint32_t block, uint32_t frames, uint32_t first, uint32_t stride,
                           uint32_t last_slot) {
    CallRegs(0x0008F220, {{&X86Context::ecx, cache}}, {block});
    int32_t i = int32_t(at<uint32_t>(frames, 0)) - 1;
    at<uint32_t>(last_slot, 0) = 0;
    if (i > int32_t(at<uint32_t>(block, 0x10))) {
        uint32_t n = uint32_t(i) - at<uint32_t>(block, 0x10);
        i -= int32_t(n);
        do {
            const uint32_t last = at<uint32_t>(last_slot, 0);
            at<uint32_t>(last_slot, 0) = last == 0 ? at<uint32_t>(block, 0x14) : at<uint32_t>(last, 0);
        } while (--n != 0);
    }
    i--;
    while (i >= int32_t(first)) {
        const uint32_t size = at<uint32_t>(at<uint32_t>(frames, 4), uint32_t(i) * 4) * stride + 0x10;
        const uint32_t piece = Virtual(at<uint32_t>(cache, 0), 0x04, {size});
        if (piece == 0) {
            const uint32_t back = at<uint32_t>(cache, 0x04);
            CallRegs(0x0008F1A0, {{&X86Context::ecx, cache}, {&X86Context::eax, back}}, {back});
            continue;
        }
        at<uint32_t>(piece, 0x04) = at<uint32_t>(at<uint32_t>(frames, 4), uint32_t(i) * 4) * stride + 0x10;
        if (at<uint32_t>(block, 0x14) == 0) at<uint32_t>(block, 0x14) = piece;
        else at<uint32_t>(at<uint32_t>(last_slot, 0), 0) = piece;
        at<uint32_t>(piece, 0) = 0;
        at<uint32_t>(last_slot, 0) = piece;
        i--;
    }
}

// NAL_StreamedAnim_RequestNext: the anim's (ecx) next read: when the pending one (+0x6c, -1 for none) is done
// (0x000c9db0 not 4) the position (+0x5c) moves on by its length (+0x68) and the buffer (+0x79) flips; while the
// buffers are not both in use (+0x78), the next read (0x000caed0 on the file +0x28) of the remaining length
// (+0x44 less the header +0x3c) into the other buffer (+0x48 table), from the start again when the anim loops
// (its clip's +4 flag 2). eax as the game leaves it
uint32_t NAL_StreamedAnim_RequestNext(uint32_t self) {
    uint32_t eax = at<uint32_t>(self, 0x6C);
    uint8_t buffer;
    if (eax == 0xFFFFFFFFu) {
        buffer = at<uint8_t>(self, 0x79);
        if (buffer == at<uint8_t>(self, 0x78)) return eax;
        eax = at<uint32_t>(self, 0x5C);
    } else {
        eax = Call(0x000C9DB0, {eax});
        if (eax == 4) return eax;
        const uint32_t position = at<uint32_t>(self, 0x5C) + at<uint32_t>(self, 0x68);
        at<uint32_t>(self, 0x5C) = position;
        eax = position;
        buffer = at<uint8_t>(self, 0x79) ^ 1;
        const uint8_t in_use = at<uint8_t>(self, 0x78);
        at<uint32_t>(self, 0x6C) = 0xFFFFFFFFu;
        at<uint8_t>(self, 0x79) = buffer;
        if (buffer == in_use) return eax;
    }
    uint32_t position, length;
    if (int32_t(eax) < int32_t(at<uint32_t>(self, 0x70))) {
        at<uint32_t>(self, buffer * 4u + 0x50) = eax - at<uint32_t>(self, 0x3C);
        const uint32_t header = at<uint32_t>(self, 0x3C);
        length = at<uint32_t>(self, 0x44) - header;
        at<uint32_t>(self, 0x68) = length;
        const uint32_t dst = at<uint32_t>(self, at<uint8_t>(self, 0x79) * 4u + 0x48) + header;
        position = at<uint32_t>(self, 0x58) + at<uint32_t>(self, 0x5C);
        eax = Call(0x000CAED0, {at<uint32_t>(self, 0x28), position, dst, length});
    } else {
        eax = at<uint32_t>(self, 0x04);
        if ((at<uint8_t>(eax, 0x04) & 2) == 0) return eax;
        at<uint32_t>(self, 0x5C) = 0;
        at<uint32_t>(self, buffer * 4u + 0x50) = 0;
        length = at<uint32_t>(self, 0x44);
        at<uint32_t>(self, 0x68) = length;
        const uint32_t dst = at<uint32_t>(self, at<uint8_t>(self, 0x79) * 4u + 0x48);
        position = at<uint32_t>(self, 0x58);
        eax = Call(0x000CAED0, {at<uint32_t>(self, 0x28), position, dst, length});
    }
    at<uint32_t>(self, 0x6C) = eax;
    return eax;
}

// NAL_AnimFile_Fixup: the file's skeletons (+0xc of them, names of 0x20 bytes from +0x48) looked up in the
// skeleton manager (0x00909838) into a temporary table; then each clip (+0x34, offsets from the file, linked at +4)
// made a pointer, given its skeleton (+0x30 from its index +0x28) and the vtable of the skeleton's type (0x00093f10
// of the registry 0x00903fe0: its +0x20's +0x28), set up (its +0xc and +4 virtuals, +0x3c cleared) and added to
// the clip manager (0x00909830); the file flagged 8. Always 1 in al
uint32_t NAL_AnimFile_Fixup(uint32_t file) {
    uint32_t name = file + 0x48;
    const uint32_t skeletons = Call(kAlloc, {at<uint32_t>(file, 0x0C) << 2, 4, 0});
    for (int32_t i = 0; i < int32_t(at<uint32_t>(file, 0x0C)); i++, name += 0x20)
        at<uint32_t>(skeletons, uint32_t(i) * 4) = Virtual(title_global<uint32_t>(0x00909838), 0x08, {name});
    const uint32_t first = at<uint32_t>(file, 0x34);
    if (first != 0) {
        uint32_t clip = first + file;
        at<uint32_t>(file, 0x34) = clip;
        while (clip != 0) {
            const uint32_t next = at<uint32_t>(clip, 0x04);
            if (next != 0) at<uint32_t>(clip, 0x04) = next + clip;
            const uint32_t skel = at<uint32_t>(skeletons, at<uint32_t>(clip, 0x28) * 4);
            at<uint32_t>(clip, 0x30) = skel;
            const uint32_t type =
                CallRegs(0x00093F10, {{&X86Context::ecx, 0x00903FE0}, {&X86Context::eax, skel + 0x28}}, {skel + 0x28});
            const uint32_t vtable = at<uint32_t>(at<uint32_t>(type, 0x20), 0x28);
            at<uint32_t>(clip, 0) = vtable;
            const uint32_t eax = Virtual(clip, 0x0C, {});
            at<uint32_t>(clip, 0x3C) = 0;
            VirtualEax(clip, 0x04, eax, {});
            Virtual(title_global<uint32_t>(0x00909830), 0x0C, {clip});
            clip = at<uint32_t>(clip, 0x04);
        }
    }
    Call(kFreeAligned, {skeletons});
    const uint32_t flags = at<uint32_t>(file, 0x04) | 8;
    at<uint32_t>(file, 0x04) = flags;
    return (flags & ~0xFFu) | 1;
}

// NAL_ClipSetPlayer_Init: the player (ecx) for the grouped file's (first argument) first group (+0x34): a binding
// (0x10 bytes: the anim, the clip, two zeros) for each clip (the group's +8, then NAL_PtrField4) the filter (second
// argument, cdecl: file, the clip's name +8, the context third argument) gives an anim for. The player
uint32_t NAL_ClipSetPlayer_Init(uint32_t self, uint32_t file, uint32_t filter, uint32_t context) {
    at<uint32_t>(self, 0x18) = 0;
    at<uint32_t>(self, 0x04) = file;
    at<uint32_t>(self, 0x08) = 0;
    at<uint32_t>(self, 0x0C) = 0;
    at<float>(self, 0x10) = 0.0f;
    at<float>(self, 0x14) = 0.0f;
    at<uint32_t>(self, 0x00) = 0x007C4160;
    for (int i = 0; i < 4; i++) t_ctx->xmm[0].u[i] = 0;
    const uint32_t group = at<uint32_t>(file, 0x34);
    at<uint32_t>(self, 0x1C) = group;
    at<uint32_t>(self, 0x18) = group;
    for (uint32_t clip = at<uint32_t>(group, 0x08); clip != 0;) {
        const uint32_t anim =
            CallRegs(filter, {{&X86Context::eax, context}, {&X86Context::ecx, file}}, {file, clip + 0x08, context});
        uint32_t eax = anim;
        if (anim != 0) {
            const uint32_t p = Call(kAlloc, {0x10, 4, 0});
            at<uint32_t>(p, 0x00) = anim;
            at<uint32_t>(p, 0x04) = clip;
            at<uint32_t>(p, 0x08) = 0;
            at<uint32_t>(p, 0x0C) = 0;
            const uint32_t last = at<uint32_t>(self, 0x0C);
            if (last != 0) at<uint32_t>(last, 0x0C) = p;
            else at<uint32_t>(self, 0x08) = p;
            at<uint32_t>(self, 0x0C) = p;
            eax = p;
        }
        clip = CallRegs(0x0008D9A0, {{&X86Context::eax, eax}}, {clip});
    }
    return self;
}

// NAL_StreamedAnim_Setup: the anim's (ecx) skeletons (its header +4: +0xc names of 0x20 bytes from +0x50) looked
// up into its table (+0x38); its clip group (+0x18; its +0 into +0x74) made pointers, each clip typed and set up as
// NAL_AnimFile_Fixup does and bound (NAL_AnimPlayer_AddBinding) to the anim its factory (+0x20, cdecl: header,
// name, context +0x24) makes; state 6 (+0x1c). eax as the game leaves it
uint32_t NAL_StreamedAnim_Setup(uint32_t self) {
    uint32_t name = at<uint32_t>(self, 0x04) + 0x50;
    at<uint32_t>(self, 0x38) = Call(kAlloc, {at<uint32_t>(at<uint32_t>(self, 0x04), 0x0C) << 2, 4, 0});
    for (int32_t i = 0; i < int32_t(at<uint32_t>(at<uint32_t>(self, 0x04), 0x0C)); i++, name += 0x20) {
        const uint32_t skel = Virtual(title_global<uint32_t>(0x00909838), 0x08, {name});
        at<uint32_t>(at<uint32_t>(self, 0x38), uint32_t(i) * 4) = skel;
    }
    const uint32_t group = at<uint32_t>(self, 0x18);
    uint32_t eax = group;
    at<uint32_t>(self, 0x74) = at<uint32_t>(group, 0);
    const uint32_t first = at<uint32_t>(group, 0x08);
    if (first != 0) {
        at<uint32_t>(group, 0x08) = first + group;
        for (uint32_t clip = at<uint32_t>(at<uint32_t>(self, 0x18), 0x08); clip != 0; clip = at<uint32_t>(clip, 0x04)) {
            const uint32_t next = at<uint32_t>(clip, 0x04);
            if (next != 0) at<uint32_t>(clip, 0x04) = next + clip;
            const uint32_t skel = at<uint32_t>(at<uint32_t>(self, 0x38), at<uint32_t>(clip, 0x28) * 4);
            at<uint32_t>(clip, 0x30) = skel;
            const uint32_t type =
                CallRegs(0x00093F10, {{&X86Context::ecx, 0x00903FE0}, {&X86Context::eax, skel + 0x28}}, {skel + 0x28});
            at<uint32_t>(clip, 0) = at<uint32_t>(at<uint32_t>(type, 0x20), 0x28);
            Virtual(clip, 0x0C, {});
            Virtual(clip, 0x04, {});
            const uint32_t header = at<uint32_t>(self, 0x04);
            const uint32_t anim = CallRegs(at<uint32_t>(self, 0x20), {{&X86Context::eax, header}},
                                           {header, clip + 0x08, at<uint32_t>(self, 0x24)});
            eax = NAL_AnimPlayer_AddBinding(self, anim, clip);
        }
    }
    at<uint32_t>(self, 0x1C) = 6;
    return eax;
}

// NAL_GroupedAnimFile_Fixup: the grouped file's skeletons (+0xc names of 0x20 bytes from +0x50) looked up into a
// temporary table; each group (+0x34, offsets from the file, linked at +0) and each of its clips (+8, linked at +4)
// made pointers, the clips given their skeleton (+0x30 from +0x28) and its type's vtable (as NAL_AnimFile_Fixup)
// and set up (their +0xc and +4 virtuals). 1 in al
uint32_t NAL_GroupedAnimFile_Fixup(uint32_t file) {
    uint32_t name = file + 0x50;
    const uint32_t skeletons = Call(kAlloc, {at<uint32_t>(file, 0x0C) << 2, 4, 0});
    for (int32_t i = 0; i < int32_t(at<uint32_t>(file, 0x0C)); i++, name += 0x20)
        at<uint32_t>(skeletons, uint32_t(i) * 4) = Virtual(title_global<uint32_t>(0x00909838), 0x08, {name});
    const uint32_t first = at<uint32_t>(file, 0x34);
    if (first != 0) {
        uint32_t group = first + file;
        at<uint32_t>(file, 0x34) = group;
        while (group != 0) {
            const uint32_t next_group = at<uint32_t>(group, 0);
            if (next_group != 0) at<uint32_t>(group, 0) = next_group + group;
            const uint32_t clips = at<uint32_t>(group, 0x08);
            if (clips != 0) {
                uint32_t clip = clips + group;
                at<uint32_t>(group, 0x08) = clip;
                while (clip != 0) {
                    const uint32_t next = at<uint32_t>(clip, 0x04);
                    if (next != 0) at<uint32_t>(clip, 0x04) = next + clip;
                    const uint32_t skel = at<uint32_t>(skeletons, at<uint32_t>(clip, 0x28) * 4);
                    at<uint32_t>(clip, 0x30) = skel;
                    const uint32_t type = CallRegs(0x00093F10, {{&X86Context::ecx, 0x00903FE0}, {&X86Context::eax, skel + 0x28}},
                                                   {skel + 0x28});
                    at<uint32_t>(clip, 0) = at<uint32_t>(at<uint32_t>(type, 0x20), 0x28);
                    const uint32_t eax = Virtual(clip, 0x0C, {});
                    VirtualEax(clip, 0x04, eax, {});
                    clip = at<uint32_t>(clip, 0x04);
                }
            }
            group = at<uint32_t>(group, 0);
        }
    }
    const uint32_t eax = Call(kFreeAligned, {skeletons});
    return (eax & ~0xFFu) | 1;
}

// NAL_BlockCache_Alloc: a block for the clip's frames (first argument: count, frame size table at +4) from the
// last frame down to the first wanted (second argument) at a stride (third): the last frame's block (its size
// +0x20, +0xc) from the allocator's (+0) second virtual for the owner (fourth argument, which gets a pointer back),
// put at the front of the cache (ecx), then the lower frames as pieces chained from its +0x14 (as
// NAL_BlockCache_Extend); the cache's back block is freed while an allocation fails. The first argument's slot keeps
// the chain's last piece. The block
uint32_t NAL_BlockCache_Alloc(uint32_t cache, uint32_t frames, uint32_t first, uint32_t stride, uint32_t owner,
                              uint32_t last_slot) {
    int32_t i = int32_t(at<uint32_t>(frames, 0)) - 1;
    uint32_t block;
    for (;;) {
        const uint32_t size = at<uint32_t>(at<uint32_t>(frames, 4), uint32_t(i) * 4) * stride + 0x20;
        block = Virtual(at<uint32_t>(cache, 0), 0x04, {size});
        if (block != 0) break;
        const uint32_t back = at<uint32_t>(cache, 0x04);
        CallRegs(0x0008F1A0, {{&X86Context::ecx, cache}, {&X86Context::eax, back}}, {back});
    }
    at<uint32_t>(block, 0x0C) = at<uint32_t>(at<uint32_t>(frames, 4), uint32_t(i) * 4) * stride + 0x20;
    at<uint32_t>(block, 0x00) = owner;
    if (owner != 0) at<uint32_t>(owner, 0) = block;
    at<uint32_t>(block, 0x04) = 0;
    at<uint32_t>(block, 0x08) = at<uint32_t>(cache, 0x08);
    at<uint32_t>(block, 0x10) = 0xFFFFFFFFu;
    at<uint32_t>(block, 0x14) = 0;
    const uint32_t front = at<uint32_t>(cache, 0x08);
    if (front != 0) at<uint32_t>(front, 0x04) = block;
    else at<uint32_t>(cache, 0x04) = block;
    i--;
    at<uint32_t>(cache, 0x08) = block;
    at<uint32_t>(last_slot, 0) = 0;
    while (i >= int32_t(first)) {
        const uint32_t size = at<uint32_t>(at<uint32_t>(frames, 4), uint32_t(i) * 4) * stride + 0x10;
        const uint32_t piece = Virtual(at<uint32_t>(cache, 0), 0x04, {size});
        if (piece == 0) {
            const uint32_t back = at<uint32_t>(cache, 0x04);
            CallRegs(0x0008F1A0, {{&X86Context::ecx, cache}, {&X86Context::eax, back}}, {back});
            continue;
        }
        at<uint32_t>(piece, 0x04) = at<uint32_t>(at<uint32_t>(frames, 4), uint32_t(i) * 4) * stride + 0x10;
        if (at<uint32_t>(block, 0x14) == 0) at<uint32_t>(block, 0x14) = piece;
        else at<uint32_t>(at<uint32_t>(last_slot, 0), 0) = piece;
        at<uint32_t>(piece, 0) = 0;
        at<uint32_t>(last_slot, 0) = piece;
        i--;
    }
    return block;
}
namespace {

// the channel count of a state type at a frame: the type's +0x64 table of 0x14-byte entries, or +0x84 before the
// first frame
uint32_t ChannelsAt(uint32_t type, uint32_t frame) {
    return int32_t(frame - 1) >= 0 ? at<uint32_t>(at<uint32_t>(type, 0x64), frame * 20 - 8) : at<uint32_t>(type, 0x84);
}

// the blends' second part: the channels the later frame has beyond the earlier one's (from channel done on) copied
// from the state with the earlier frame (a's on a tie) into out through their copy virtual (+0x38), the cursors in
// dst_slot and src_slot; eax the last copy's result, the earlier frame's count without any
uint32_t CopyRest(uint32_t type, uint32_t channel, uint32_t done, uint32_t out, uint32_t a, uint32_t b,
                  uint32_t dst_slot, uint32_t src_slot, bool eax_is_dst) {
    const uint32_t src = int32_t(at<uint32_t>(a, 0x04)) <= int32_t(at<uint32_t>(b, 0x04)) ? a : b;
    const uint32_t count = ChannelsAt(type, at<uint32_t>(src, 0x04));
    if (int32_t(done) >= int32_t(count)) return count;
    uint32_t eax = count;
    for (uint32_t n = count - done; n != 0; n--, channel += 0x30) {
        const uint32_t offset = at<uint32_t>(channel, 0x2C);
        at<uint32_t>(src_slot, 0) = at<uint32_t>(src, 0x08) + offset;
        at<uint32_t>(dst_slot, 0) = at<uint32_t>(out, 0x08) + offset;
        const uint32_t cls = at<uint32_t>(channel, 0x20);
        eax = VirtualEax(cls, 0x38, eax_is_dst ? dst_slot : at<uint32_t>(cls, 0), {channel, dst_slot, src_slot});
    }
    return eax;
}
}  // namespace

// NAL_AnimState_Blend: out (first argument) the blend of states a and b (third and fourth) by a weight (second): at
// the earlier of their frames, each channel both have blended by its class's +8 virtual (id +0x28, data offsets
// +0x2c), the rest copied from the earlier state. The argument slots of a and b end as cursors (a's first holds
// the blended count). eax as the game leaves it
uint32_t NAL_AnimState_Blend(uint32_t out, uint32_t weight, uint32_t a, uint32_t b, uint32_t a_slot, uint32_t b_slot) {
    const uint32_t fa = at<uint32_t>(a, 0x04);
    const uint32_t fb = at<uint32_t>(b, 0x04);
    const uint32_t later = int32_t(fa) <= int32_t(fb) ? fb : fa;
    at<uint32_t>(out, 0x04) = int32_t(fa) < int32_t(fb) ? fa : fb;
    const uint32_t type = at<uint32_t>(a, 0);
    const uint32_t count = ChannelsAt(type, later);
    uint32_t channel = at<uint32_t>(type, 0x88);
    uint32_t done = 0;
    if (int32_t(count) > 0) {
        at<uint32_t>(a_slot, 0) = count;
        for (uint32_t n = count; n != 0; n--, channel += 0x30) {
            const uint32_t offset = at<uint32_t>(channel, 0x2C);
            const uint32_t id = at<uint32_t>(channel, 0x28);
            VirtualEax(at<uint32_t>(channel, 0x20), 0x08, id,
                       {id, at<uint32_t>(out, 0x08) + offset, at<uint32_t>(a, 0x08) + offset,
                        at<uint32_t>(b, 0x08) + offset, weight});
        }
        done = at<uint32_t>(a_slot, 0);
    }
    return CopyRest(type, channel, done, out, a, b, a_slot, b_slot, true);
}

// NAL_AnimState_BlendWeighted: out (first argument) the blend of states a and b (second and third) with the
// per-channel weights of the blender (ecx: its +8, a cursor the channels' +0xc virtual advances): at the later of
// their frames each channel blended, the rest copied as in NAL_AnimState_Blend. The argument slots end as cursors
// (a's first holds the blended count). eax as the game leaves it
uint32_t NAL_AnimState_BlendWeighted(uint32_t self, uint32_t out, uint32_t a, uint32_t b, uint32_t weights_slot,
                                     uint32_t out_slot, uint32_t a_slot, uint32_t b_slot) {
    const uint32_t fa = at<uint32_t>(a, 0x04);
    const uint32_t fb = at<uint32_t>(b, 0x04);
    const uint32_t later = int32_t(fa) <= int32_t(fb) ? fb : fa;
    at<uint32_t>(out, 0x04) = int32_t(fa) > int32_t(fb) ? fa : fb;
    const uint32_t type = at<uint32_t>(a, 0);
    at<uint32_t>(weights_slot, 0) = at<uint32_t>(self, 0x08);
    const uint32_t count = ChannelsAt(type, later);
    uint32_t channel = at<uint32_t>(type, 0x88);
    at<uint32_t>(a_slot, 0) = 0;
    if (int32_t(count) > 0) {
        at<uint32_t>(a_slot, 0) = count;
        for (uint32_t n = count; n != 0; n--, channel += 0x30) {
            const uint32_t offset = at<uint32_t>(channel, 0x2C);
            const uint32_t id = at<uint32_t>(channel, 0x28);
            VirtualEax(at<uint32_t>(channel, 0x20), 0x0C, id,
                       {id, at<uint32_t>(out, 0x08) + offset, at<uint32_t>(a, 0x08) + offset,
                        at<uint32_t>(b, 0x08) + offset, weights_slot});
        }
    }
    return CopyRest(type, channel, at<uint32_t>(a_slot, 0), out, a, b, b_slot, out_slot, false);
}

// NAL_GenericAnim_Unload: each decoded block of the anim (ecx; table +0x60 of +0x64 blocks of +0x68 frames, the
// last one short of the frame count +0x44) given, frame by frame (frame size from +0x5c's +0, past a 0x20 header)
// and channel by channel (its type +0x30: +0x84 channels of 0x30 bytes from +0x88), its class's +0x3c virtual with
// a request on the stack {anim, channel, &type's +0xc4, &anim's +0x50} and the frame cursor; then freed from the
// block cache (0x00903f9c) and cleared. Finally the offsets table (+0x6c, +0x64 entries) made relative to its end.
// frame is the game's stack frame (its esp before the locals), where the cursor and request live. eax the count
uint32_t NAL_GenericAnim_Unload(uint32_t self, uint32_t frame) {
    const uint32_t cursor_a = frame + 0x1C, cursor_b = frame + 0x20, cursor = frame + 0x24, request = frame + 0x28;
    const uint32_t type = at<uint32_t>(self, 0x30);
    for (int32_t i = 0; i < int32_t(at<uint32_t>(self, 0x64)); i++) {
        if (at<uint32_t>(at<uint32_t>(self, 0x60), uint32_t(i) * 4) == 0) continue;
        int32_t len = int32_t(at<uint32_t>(self, 0x68));
        const int32_t total = int32_t(at<uint32_t>(self, 0x44));
        if (int32_t(uint32_t(i + 1) * uint32_t(len)) > total) len = int32_t(uint32_t(total) - uint32_t(len) * uint32_t(i));
        if (len > 0) {
            uint32_t n = at<uint32_t>(type, 0x84);
            for (int32_t f = 0; f < len; f++) {
                const uint32_t size = at<uint32_t>(at<uint32_t>(self, 0x5C), 0);
                const uint32_t block = at<uint32_t>(at<uint32_t>(self, 0x60), uint32_t(i) * 4);
                at<uint32_t>(cursor, 0) = size * uint32_t(f) + block + 0x20;
                uint32_t channel = at<uint32_t>(type, 0x88);
                at<uint32_t>(cursor_a, 0) = at<uint32_t>(type, 0xC4);
                at<uint32_t>(cursor_b, 0) = at<uint32_t>(self, 0x50);
                if (int32_t(n) > 0) {
                    uint32_t c = 0;
                    do {
                        at<uint32_t>(request, 0x08) = cursor_a;
                        at<uint32_t>(request, 0x0C) = cursor_b;
                        at<uint32_t>(request, 0x00) = self;
                        at<uint32_t>(request, 0x04) = channel;
                        VirtualEax(at<uint32_t>(channel, 0x20), 0x3C, request, {request, cursor});
                        n = at<uint32_t>(type, 0x84);
                        c++;
                        channel += 0x30;
                    } while (int32_t(c) < int32_t(n));
                }
            }
        }
        const uint32_t block = at<uint32_t>(at<uint32_t>(self, 0x60), uint32_t(i) * 4);
        CallRegs(0x0008F1A0, {{&X86Context::ecx, 0x00903F9C}}, {block});
        at<uint32_t>(at<uint32_t>(self, 0x60), uint32_t(i) * 4) = 0;
    }
    const uint32_t end = at<uint32_t>(self, 0x6C) + at<uint32_t>(self, 0x64) * 4;
    uint32_t k = 0;
    if (int32_t(at<uint32_t>(self, 0x64)) > 0) {
        do {
            at<uint32_t>(at<uint32_t>(self, 0x6C), k * 4) -= end;
            k++;
        } while (int32_t(k) < int32_t(at<uint32_t>(self, 0x64)));
    }
    return k;
}

// NAL_AnimTrack_EvaluateFrame: the track's (ecx) clip (+0x10) frames from the last down to the first wanted (sixth
// argument), through its type (the clip's +0x30): first, when the track's state type (+0xc) differs, each of that
// type's channels converted by its class's copy virtual (+0x38) with cursors from the first and fourth arguments;
// then for each frame, its channels (the frame table +0x64: from its +0xc to the previous entry's, +0x84 below frame
// 1) given to their class's +0x24 virtual with a request {clip, channel, &type's +0xc4, &clip's +0x50}, the first
// argument, the frame cursor (a frame's size from the clip's +0x5c table times the stride, third argument, into the
// block: the second argument past 0x20 for the last frame, then its pieces (+0x14, linked at +0) past 0x10), the
// fourth and fifth. The cursors and the request live in the game's frame (its esp past the locals). eax the last
// piece (the first frame's cursor when no frame is wanted)
uint32_t NAL_AnimTrack_EvaluateFrame(uint32_t self, uint32_t frame, uint32_t a0, uint32_t block, uint32_t stride,
                                     uint32_t a3, uint32_t a4, uint32_t first) {
    const uint32_t piece_slot = frame + 0x10, type_slot = frame + 0x14, pos_slot = frame + 0x18,
                   cursor = frame + 0x1C, field_c4 = frame + 0x20, field_50 = frame + 0x24, request = frame + 0x28;
    const uint32_t clip = at<uint32_t>(self, 0x10);
    uint32_t type = at<uint32_t>(clip, 0x30);
    const uint32_t cur = at<uint32_t>(self, 0x0C);
    at<uint32_t>(field_c4, 0) = at<uint32_t>(type, 0xC4);
    at<uint32_t>(type_slot, 0) = type;
    at<uint32_t>(field_50, 0) = at<uint32_t>(clip, 0x50);
    if (cur != type) {
        at<uint32_t>(piece_slot, 0) = a0;
        uint32_t channel = at<uint32_t>(cur, 0x88);
        at<uint32_t>(pos_slot, 0) = a3;
        for (uint32_t q = 0; int32_t(q) < int32_t(at<uint32_t>(cur, 0x84)); q++, channel += 0x30)
            VirtualEax(at<uint32_t>(channel, 0x20), 0x38, piece_slot, {channel, piece_slot, pos_slot});
        type = at<uint32_t>(type_slot, 0);
    }
    const uint32_t n = at<uint32_t>(type, 0x60);
    uint32_t eax = at<uint32_t>(at<uint32_t>(clip, 0x5C), n * 4 - 4) * stride + block + 0x20;
    int32_t i = int32_t(n - 1);
    at<uint32_t>(cursor, 0) = eax;
    at<uint32_t>(piece_slot, 0) = 0;
    uint32_t ecx = block;
    if (i < int32_t(first)) {
        t_ctx->ecx = ecx;
        t_ctx->edx = type;
        return eax;
    }
    uint32_t pos = uint32_t(i) * 20;
    at<uint32_t>(pos_slot, 0) = pos;
    do {
        const uint32_t table = at<uint32_t>(type, 0x64);
        const uint32_t start = at<uint32_t>(table + pos, 0x0C);
        const uint32_t end = i >= 1 ? at<uint32_t>(table + pos, uint32_t(-8)) : at<uint32_t>(type, 0x84);
        uint32_t channel = start * 0x30 + at<uint32_t>(type, 0x88);
        if (int32_t(start) < int32_t(end)) {
            uint32_t count = end - start;
            do {
                const uint32_t cls = at<uint32_t>(channel, 0x20);
                at<uint32_t>(request, 0x0C) = field_50;
                at<uint32_t>(request, 0x00) = clip;
                at<uint32_t>(request, 0x04) = channel;
                at<uint32_t>(request, 0x08) = field_c4;
                VirtualEax(cls, 0x24, request, {request, a0, cursor, a3, a4});
                channel += 0x30;
            } while (--count != 0);
            pos = at<uint32_t>(pos_slot, 0);
            type = at<uint32_t>(type_slot, 0);
        }
        const uint32_t piece = at<uint32_t>(piece_slot, 0);
        pos -= 0x14;
        i--;
        at<uint32_t>(pos_slot, 0) = pos;
        eax = piece != 0 ? at<uint32_t>(piece, 0) : at<uint32_t>(block, 0x14);
        at<uint32_t>(piece_slot, 0) = eax;
        ecx = at<uint32_t>(at<uint32_t>(clip, 0x5C), uint32_t(i) * 4) * stride + eax + 0x10;
        at<uint32_t>(cursor, 0) = ecx;
    } while (i >= int32_t(first));
    t_ctx->ecx = ecx;
    t_ctx->edx = type;
    return eax;
}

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
uint32_t NAL_AnimTrack_DecodeBlock(uint32_t self, uint32_t frame, uint32_t block_slot, uint32_t first) {
    const uint32_t len_slot = frame + 0x10, piece_slot = frame + 0x14, pos_slot = frame + 0x18,
                   cursor = frame + 0x1C, field_c4 = frame + 0x20, field_50 = frame + 0x24, offset = frame + 0x28,
                   type_slot = frame + 0x2C, request_a = frame + 0x30, request_b = frame + 0x40;
    const uint32_t idx = at<uint32_t>(block_slot, 0);
    const uint32_t anim = at<uint32_t>(self, 0x10);
    uint32_t len = at<uint32_t>(anim, 0x68);
    const uint32_t total = at<uint32_t>(anim, 0x44);
    uint32_t type = at<uint32_t>(anim, 0x30);
    at<uint32_t>(type_slot, 0) = type;
    at<uint32_t>(len_slot, 0) = len;
    if (int32_t((idx + 1) * len) > int32_t(total)) {
        len = total - len * idx;
        at<uint32_t>(len_slot, 0) = len;
    }
    const uint32_t entry = at<uint32_t>(anim, 0x60) + idx * 4;
    uint32_t block = at<uint32_t>(entry, 0);
    at<uint32_t>(block_slot, 0) = block;
    if (block != 0 && int32_t(first) < int32_t(at<uint32_t>(block, 0x10))) {
        CallRegs(0x0008F380, {{&X86Context::ecx, 0x00903F9C}, {&X86Context::eax, entry}}, {block, anim + 0x58, first, len});
    } else {
        block = CallRegs(0x0008F280, {{&X86Context::ecx, 0x00903F9C}, {&X86Context::eax, entry}},
                         {anim + 0x58, first, len, entry});
        at<uint32_t>(block_slot, 0) = block;
    }
    at<uint32_t>(offset, 0) = at<uint32_t>(at<uint32_t>(anim, 0x6C), idx * 4);
    at<uint32_t>(cursor, 0) = block + 0x20;
    at<uint32_t>(field_c4, 0) = at<uint32_t>(type, 0xC4);
    at<uint32_t>(field_50, 0) = at<uint32_t>(anim, 0x50);
    int32_t i = int32_t(at<uint32_t>(type, 0x60) - 1);
    at<uint32_t>(piece_slot, 0) = 0;
    at<uint32_t>(pos_slot, 0) = uint32_t(i) * 20;
    uint32_t piece;
    do {
        const uint32_t row = at<uint32_t>(type, 0x64) + at<uint32_t>(pos_slot, 0);
        const uint32_t start = at<uint32_t>(row, 0x0C);
        const uint32_t end = i >= 1 ? at<uint32_t>(row, uint32_t(-8)) : at<uint32_t>(type, 0x84);
        uint32_t channel = start * 0x30 + at<uint32_t>(type, 0x88);
        const int32_t held = int32_t(at<uint32_t>(at<uint32_t>(block_slot, 0), 0x10));
        if (int32_t(start) < int32_t(end)) {
            uint32_t count = end - start;
            const bool decoded = held >= 0 && i >= held;
            do {
                const uint32_t cls = at<uint32_t>(channel, 0x20);
                if (decoded) {
                    at<uint32_t>(request_a, 0x08) = field_c4;
                    at<uint32_t>(request_a, 0x0C) = field_50;
                    at<uint32_t>(request_a, 0x00) = anim;
                    at<uint32_t>(request_a, 0x04) = channel;
                    VirtualEax(cls, 0x20, request_a, {request_a, cursor, offset, at<uint32_t>(len_slot, 0)});
                } else {
                    at<uint32_t>(request_b, 0x0C) = field_50;
                    at<uint32_t>(request_b, 0x08) = field_c4;
                    at<uint32_t>(request_b, 0x00) = anim;
                    at<uint32_t>(request_b, 0x04) = channel;
                    const uint32_t size = at<uint32_t>(at<uint32_t>(anim, 0x5C), uint32_t(i) * 4);
                    Virtual(cls, 0x1C, {request_b, cursor, offset, at<uint32_t>(len_slot, 0), size});
                }
                channel += 0x30;
            } while (--count != 0);
            type = at<uint32_t>(type_slot, 0);
        }
        const uint32_t prev = at<uint32_t>(piece_slot, 0);
        at<uint32_t>(pos_slot, 0) -= 0x14;
        i--;
        piece = prev != 0 ? at<uint32_t>(prev, 0) : at<uint32_t>(at<uint32_t>(block_slot, 0), 0x14);
        at<uint32_t>(piece_slot, 0) = piece;
        at<uint32_t>(cursor, 0) = piece + 0x10;
    } while (piece != 0);
    block = at<uint32_t>(block_slot, 0);
    at<uint32_t>(block, 0x10) = first;
    t_ctx->ecx = block;
    t_ctx->edx = piece + 0x10;
    return first;
}

// NAL_ClipSetPlayer_Update: the player (ecx) advanced by dt (the argument): unless its file (+4) loops (flags +4 bit
// 1) and the time (+0x10) is past the file's end (+0x3c), the clip time (+0x14) grows by dt; while it reaches the
// current clip's (+0x18 group's +8) length (+0x38) the bindings (+8, linked at +0xc; a state made by the anim's
// first virtual when missing) are played to the clip's end through the anim's second virtual (state, to, from,
// time, the previous time; fractions of the length, to at most 1), the time moved on, and the next group taken
// (+0, or the first +0x1c when looping; none ends the loop) with the bindings rebound to its clips (states deleted);
// then the rest of dt played the same way. The dt slot ends as the last scale; xmm0-xmm4 and eax as the game leaves
// them
uint32_t NAL_ClipSetPlayer_Update(uint32_t self, uint32_t dt_slot) {
    auto& x = t_ctx->xmm;
    auto ld = [&](int r, float v) {
        x[r].f[0] = v;
        x[r].u[1] = x[r].u[2] = x[r].u[3] = 0;
    };
    auto add = [&](int r, float v) { const float a = x[r].f[0] + v; x[r].f[0] = a; };
    auto sub = [&](int r, float v) { const float a = x[r].f[0] - v; x[r].f[0] = a; };
    auto mul = [&](int r, float v) { const float a = x[r].f[0] * v; x[r].f[0] = a; };
    auto div = [&](int r, float v) { const float a = x[r].f[0] / v; x[r].f[0] = a; };
    const float one = g(0x0083EB20);
    const uint32_t file = at<uint32_t>(self, 0x04);
    uint32_t eax = file;
    if (((at<uint32_t>(file, 0x04) >> 1) & 1) == 0) {
        ld(0, at<float>(self, 0x10));
        if (x[0].f[0] >= at<float>(file, 0x3C)) return eax;
    }
    ld(0, at<float>(self, 0x10));
    uint32_t prev_time = x[0].u[0];
    ld(0, at<float>(self, 0x14));
    uint32_t from = x[0].u[0];
    add(0, at<float>(dt_slot, 0));
    at<float>(self, 0x14) = x[0].f[0];
    eax = at<uint32_t>(at<uint32_t>(self, 0x18), 0x08);
    ld(2, at<float>(eax, 0x38));
    uint32_t length = x[2].u[0];
    bool again = x[0].f[0] >= x[2].f[0];
    if (!again) ld(3, one);
    while (again) {
        ld(4, std::bit_cast<float>(from));
        ld(1, at<float>(dt_slot, 0));
        ld(3, one);
        x[0] = x[2];
        sub(0, x[4].f[0]);
        sub(1, x[0].f[0]);
        at<float>(dt_slot, 0) = x[1].f[0];
        ld(1, at<float>(self, 0x10));
        add(1, x[0].f[0]);
        at<float>(self, 0x10) = x[1].f[0];
        x[0] = x[3];
        div(0, x[2].f[0]);
        x[1] = x[0];
        mul(1, at<float>(self, 0x14));
        const uint32_t to = x[1].f[0] > x[3].f[0] ? x[3].u[0] : x[1].u[0];
        uint32_t binding = at<uint32_t>(self, 0x08);
        if (binding != 0) {
            mul(0, x[4].f[0]);
            const uint32_t scaled = x[0].u[0];
            do {
                if (at<uint32_t>(binding, 0x08) == 0) {
                    const uint32_t clip = at<uint32_t>(binding, 0x04);
                    at<uint32_t>(binding, 0x08) = VirtualEax(at<uint32_t>(binding, 0), 0x00, clip, {clip});
                }
                const uint32_t state = at<uint32_t>(binding, 0x08);
                eax = VirtualEax(at<uint32_t>(binding, 0), 0x04, state,
                                 {state, to, scaled, at<uint32_t>(self, 0x10), prev_time});
                binding = at<uint32_t>(binding, 0x0C);
            } while (binding != 0);
            ld(3, one);
            ld(2, std::bit_cast<float>(length));
        }
        const uint32_t group = at<uint32_t>(self, 0x18);
        eax = group;
        uint32_t next;
        if (at<uint32_t>(group, 0) != 0) {
            ld(0, at<float>(self, 0x14));
            sub(0, x[2].f[0]);
            at<float>(self, 0x14) = x[0].f[0];
            next = at<uint32_t>(group, 0);
        } else {
            eax = at<uint32_t>(at<uint32_t>(self, 0x04), 0x04) >> 1;
            if ((eax & 1) == 0) break;
            ld(0, at<float>(self, 0x14));
            next = at<uint32_t>(self, 0x1C);
            sub(0, x[2].f[0]);
            at<float>(self, 0x14) = x[0].f[0];
        }
        binding = at<uint32_t>(self, 0x08);
        x[0] = {};
        at<uint32_t>(self, 0x18) = next;
        uint32_t clip = at<uint32_t>(next, 0x08);
        from = 0;
        if (binding != 0) {
            do {
                const uint32_t state = at<uint32_t>(binding, 0x08);
                if (state != 0) eax = Virtual(state, 0x00, {1});
                at<uint32_t>(binding, 0x04) = clip;
                at<uint32_t>(binding, 0x08) = 0;
                eax = Call(0x0008D9A0, {clip});
                clip = eax;
                binding = at<uint32_t>(binding, 0x0C);
            } while (binding != 0);
            ld(3, one);
        }
        ld(1, at<float>(self, 0x10));
        ld(0, at<float>(at<uint32_t>(at<uint32_t>(self, 0x18), 0x08), 0x38));
        prev_time = x[1].u[0];
        ld(1, at<float>(self, 0x14));
        length = x[0].u[0];
        x[2] = x[0];
        again = x[1].f[0] >= x[0].f[0];
    }
    ld(0, at<float>(self, 0x10));
    uint32_t binding = at<uint32_t>(self, 0x08);
    add(0, at<float>(dt_slot, 0));
    at<float>(self, 0x10) = x[0].f[0];
    if (binding == 0) return eax;
    div(3, x[2].f[0]);
    at<float>(dt_slot, 0) = x[3].f[0];
    mul(3, std::bit_cast<float>(from));
    const uint32_t scaled = x[3].u[0];
    do {
        if (at<uint32_t>(binding, 0x08) == 0)
            at<uint32_t>(binding, 0x08) = Virtual(at<uint32_t>(binding, 0), 0x00, {at<uint32_t>(binding, 0x04)});
        ld(0, at<float>(dt_slot, 0));
        mul(0, at<float>(self, 0x14));
        eax = Virtual(at<uint32_t>(binding, 0), 0x04,
                      {at<uint32_t>(binding, 0x08), x[0].u[0], scaled, at<uint32_t>(self, 0x10), prev_time});
        binding = at<uint32_t>(binding, 0x0C);
    } while (binding != 0);
    return eax;
}

// NAL_AnimTrack_Construct: the track (ecx) of the clip (first argument) for the skeleton type (second; 0: the
// clip's +0x30): its length (+0x38) and inverse (0 for a zero length), the clip's user count (+0x3c) up, the state
// (+0x14, NAL_AnimState_Init) and the speed [0x007c3260]; then its channel map (+0x2c) shared through the table
// 0x00906810 (0x43 chains by the two types; {users, next, clip type, type, map, then the map}) or made: for the
// clip's own type each channel's entries numbered by their offsets (the channel class's size, +4 virtual), for
// another type -1 for every entry, then each entry of a type channel whose class id (+0 virtual) matches a clip
// channel's and whose bone and entry names (0x20 bytes) match, the clip channel's data offset for it. The argument
// slots end as the type and the last counter. The track
uint32_t NAL_AnimTrack_Construct(uint32_t self, uint32_t args) {
    const uint32_t clip_slot = args, skel_slot = args + 4;
    X86Context& c = *t_ctx;
    const uint32_t clip = at<uint32_t>(clip_slot, 0);
    at<uint32_t>(self, 0x00) = 0x007C3250;
    for (int i = 0; i < 4; i++) c.xmm[0].u[i] = 0;
    const float len = at<float>(clip, 0x38);
    for (int i = 0; i < 4; i++) c.xmm[1].u[i] = 0;
    c.xmm[1].f[0] = len;
    at<float>(self, 0x04) = len;
    if (!(len == 0.0f)) {
        const float inv = g(0x0083EB20) / len;
        c.xmm[0].f[0] = inv;
    }
    const uint32_t skel = at<uint32_t>(skel_slot, 0);
    at<float>(self, 0x08) = c.xmm[0].f[0];
    const uint32_t chosen = skel != 0 ? skel : at<uint32_t>(clip, 0x30);
    at<uint32_t>(self, 0x10) = clip;
    at<uint32_t>(self, 0x0C) = chosen;
    at<uint32_t>(clip, 0x3C) += 1;
    at<uint32_t>(self, 0x00) = 0x007C3258;
    CallRegs(0x00087AD0, {{&X86Context::ecx, self + 0x14}, {&X86Context::eax, chosen}}, {skel, 0});
    for (int i = 0; i < 4; i++) c.xmm[0].u[i] = 0;
    c.xmm[0].f[0] = g(0x007C3260);
    const uint32_t type = at<uint32_t>(self, 0x0C);
    at<float>(self, 0x24) = c.xmm[0].f[0];
    const uint32_t ctype = at<uint32_t>(at<uint32_t>(self, 0x10), 0x30);
    at<uint32_t>(clip_slot, 0) = type;
    if (title_global<uint32_t>(0x00906810) == 0) {
        const uint32_t table = Call(kAlloc, {0x10C, 4, 0});
        title_global<uint32_t>(0x00906810) = table;
        for (uint32_t i = 0; i < 0x43; i++) at<uint32_t>(table, i * 4) = 0;
    }
    const uint32_t hash = (((type >> 3) ^ ctype) >> 3) % 0x43;
    for (uint32_t e = at<uint32_t>(title_global<uint32_t>(0x00906810), hash * 4); e != 0; e = at<uint32_t>(e, 0x04)) {
        if (at<uint32_t>(e, 0x08) == ctype && at<uint32_t>(e, 0x0C) == at<uint32_t>(clip_slot, 0)) {
            at<uint32_t>(self, 0x2C) = e;
            at<uint32_t>(e, 0) += 1;
            return self;
        }
    }
    const uint32_t entry = Call(kAlloc, {at<uint32_t>(ctype, 0x7C) * 4 + 0x14, 4, 0});
    at<uint32_t>(self, 0x2C) = entry;
    at<uint32_t>(entry, 0x00) = 1;
    at<uint32_t>(entry, 0x08) = ctype;
    at<uint32_t>(entry, 0x0C) = type;
    at<uint32_t>(entry, 0x04) = at<uint32_t>(title_global<uint32_t>(0x00906810), hash * 4);
    at<uint32_t>(entry, 0x10) = entry + 0x14;
    at<uint32_t>(title_global<uint32_t>(0x00906810), hash * 4) = entry;
    auto map = [&]() { return at<uint32_t>(at<uint32_t>(self, 0x2C), 0x10); };
    if (type == ctype) {
        uint32_t index = 0;
        at<uint32_t>(skel_slot, 0) = 0;
        if (int32_t(at<uint32_t>(type, 0x84)) <= 0) return self;
        uint32_t ch = at<uint32_t>(type, 0x88);
        do {
            uint32_t offset = at<uint32_t>(ch, 0x2C);
            for (uint32_t k = 0; int32_t(k) < int32_t(at<uint32_t>(ch, 0x28)); k++, index++) {
                at<uint32_t>(map(), index * 4) = offset;
                offset += Virtual(at<uint32_t>(ch, 0x20), 0x04, {});
            }
            at<uint32_t>(skel_slot, 0) += 1;
            ch += 0x30;
        } while (int32_t(at<uint32_t>(skel_slot, 0)) < int32_t(at<uint32_t>(at<uint32_t>(clip_slot, 0), 0x84)));
        return self;
    }
    for (uint32_t i = 0; int32_t(i) < int32_t(at<uint32_t>(ctype, 0x7C)); i++) at<uint32_t>(map(), i * 4) = 0xFFFFFFFFu;
    if (int32_t(at<uint32_t>(ctype, 0x84)) <= 0) return self;
    uint32_t cch = at<uint32_t>(ctype, 0x88);  // the clip type's channel i
    for (uint32_t i = 0; int32_t(i) < int32_t(at<uint32_t>(ctype, 0x84)); i++, cch += 0x30) {
        uint32_t tch = at<uint32_t>(type, 0x88);  // the type's channel k
        for (uint32_t k = 0; int32_t(k) < int32_t(at<uint32_t>(type, 0x84)); k++, tch += 0x30) {
            const uint32_t id = Virtual(at<uint32_t>(cch, 0x20), 0x00, {});
            at<uint32_t>(skel_slot, 0) = id;
            const uint32_t tcls = at<uint32_t>(tch, 0x20);
            if (VirtualEax(tcls, 0x00, id, {}) != at<uint32_t>(skel_slot, 0)) continue;
            if (int32_t(at<uint32_t>(cch, 0x28)) <= 0) continue;
            const uint32_t first = at<uint32_t>(cch, 0x24);
            uint32_t centry = first * 40;
            at<uint32_t>(skel_slot, 0) = first * 4;
            for (uint32_t m = 0; int32_t(m) < int32_t(at<uint32_t>(cch, 0x28)); m++, centry += 40) {
                const uint32_t count = at<uint32_t>(tch, 0x28);
                uint32_t idx = at<uint32_t>(tch, 0x24);
                if (int32_t(count) > 0) {
                    const uint32_t tbones = at<uint32_t>(type, 0x74);
                    const uint32_t ce = at<uint32_t>(ctype, 0x80) + centry;
                    const uint32_t cbone = at<uint32_t>(ce, 0x20) * 0x30 + at<uint32_t>(ctype, 0x74);
                    uint32_t te = at<uint32_t>(type, 0x80) + idx * 40;
                    for (uint32_t n = 0; int32_t(n) < int32_t(count); n++, idx++, te += 40) {
                        const uint32_t tbone = at<uint32_t>(te, 0x20) * 0x30 + tbones;
                        bool same = true;
                        for (uint32_t w = 0; w < 32 && same; w += 4) same = at<uint32_t>(tbone, w) == at<uint32_t>(cbone, w);
                        for (uint32_t w = 0; w < 32 && same; w += 4) same = at<uint32_t>(te, w) == at<uint32_t>(ce, w);
                        if (!same) continue;
                        const uint32_t size = Virtual(at<uint32_t>(tch, 0x20), 0x04, {});
                        at<uint32_t>(map(), at<uint32_t>(skel_slot, 0)) =
                            size * (idx - at<uint32_t>(tch, 0x24)) + at<uint32_t>(tch, 0x2C);
                        break;
                    }
                }
                at<uint32_t>(skel_slot, 0) += 4;
            }
        }
    }
    return self;
}

// NAL_AnimTrack_Sample: the track's (ecx) pose for times t0 and t1 (first and second arguments, fractions of the
// clip; wrapped when the clip (+0x10) loops (+0x34 bit 0, the frame delta counted), else clamped to [0, 1]) into
// out (third), with the fourth and fifth arguments for the frame sampling (NAL_AnimTrack_SampleFrame) and flags
// (sixth; bit 0: the nearest frame, else the two frames around blended): when t1 moved from the last one (+0x24)
// the track's state (+0x14) is sampled at t1; out is sampled at t0; a wrap (the later frame before the earlier)
// gives each channel to its class's +0x28 virtual {clip, channel, &type's +0xc4, &clip's +0x50}; then a copy of out
// at the type's last frame goes through each channel's +0x2c virtual and into the track's state, t0 kept in +0x24.
// The states and requests live in the game's frame (frame: its esp past the locals); the argument slots are reused
// as the game does. eax as the game leaves it
uint32_t NAL_AnimTrack_Sample(uint32_t self, uint32_t frame) {
    X86Context& c = *t_ctx;
    auto& x = c.xmm;
    auto slot = [&](uint32_t off) -> uint32_t& { return at<uint32_t>(frame, off); };
    auto fslot = [&](uint32_t off) -> float& { return at<float>(frame, off); };
    auto ld = [&](int r, float v) {
        x[r].f[0] = v;
        x[r].u[1] = x[r].u[2] = x[r].u[3] = 0;
    };
    const uint32_t a2 = slot(0x74), a3 = slot(0x78), a4 = slot(0x7C);
    for (int i = 0; i < 4; i++) x[2].u[i] = 0;
    ld(0, fslot(0x6C));
    const uint32_t clip = at<uint32_t>(self, 0x10);
    const bool loops = (at<uint8_t>(clip, 0x34) & 1) != 0;
    slot(0x18) = at<uint32_t>(clip, 0x30);
    uint32_t type = at<uint32_t>(self, 0x0C);
    slot(0x10) = type;
    slot(0x20) = 0;
    const float one = g(0x0083EB20);
    if (loops) {
        uint32_t eax;
        if (x[0].f[0] >= 0.0f) {
            eax = uint32_t(sse_cvtt(x[0].f[0]));
            x[1].f[0] = float(int32_t(eax));
            const float r = x[0].f[0] - x[1].f[0];
            x[0].f[0] = r;
            fslot(0x6C) = r;
        } else {
            eax = 1u - uint32_t(sse_cvtt(x[0].f[0]));
            x[1].f[0] = float(int32_t(eax));
            const float r = x[1].f[0] + x[0].f[0];
            x[1].f[0] = r;
            fslot(0x6C) = r;
        }
        ld(0, fslot(0x70));
        uint32_t ecx;
        if (x[0].f[0] >= 0.0f) {
            ecx = uint32_t(sse_cvtt(x[0].f[0]));
            x[1].f[0] = float(int32_t(ecx));
            const float r = x[0].f[0] - x[1].f[0];
            x[0].f[0] = r;
            x[1] = x[0];
        } else {
            ecx = 1u - uint32_t(sse_cvtt(x[0].f[0]));
            x[1].f[0] = float(int32_t(ecx));
            const float r = x[1].f[0] + x[0].f[0];
            x[1].f[0] = r;
        }
        fslot(0x70) = x[1].f[0];
        slot(0x20) = eax - ecx;
    } else {
        ld(1, one);
        if (!(x[1].f[0] > x[0].f[0])) {
            x[0] = x[1];
            fslot(0x6C) = x[0].f[0];
        } else {
            fslot(0x6C) = x[2].f[0];
            if (!(x[2].f[0] > x[0].f[0])) fslot(0x6C) = x[0].f[0];
        }
        ld(0, fslot(0x70));
        if (!(x[1].f[0] > x[0].f[0])) {
            x[0] = x[1];
            fslot(0x70) = x[0].f[0];
        } else {
            fslot(0x70) = x[2].f[0];
            if (!(x[2].f[0] > x[0].f[0])) fslot(0x70) = x[0].f[0];
        }
        ld(1, fslot(0x70));
    }
    at<uint8_t>(frame, 0x1C) = uint8_t((at<uint32_t>(clip, 0x34) >> 1) & 1);
    const uint32_t n = at<uint32_t>(type, 0x60);
    slot(0x14) = int32_t(n - 2) >= 0 ? at<uint32_t>(at<uint32_t>(type, 0x64), n * 20 - 0x1C) : at<uint32_t>(type, 0x84);
    auto nearest = [&](float t, bool loops) {
        const uint32_t count = at<uint32_t>(clip, 0x44);
        if (loops) {
            x[0].f[0] = float(int32_t(count));
            const float m = x[0].f[0] * t;
            x[0].f[0] = m;
            const uint32_t f = uint32_t(sse_cvtt(m));
            return int32_t(f) >= int32_t(count) ? 0u : f;
        }
        x[0].f[0] = float(int32_t(count - 1));
        const float m = x[0].f[0] * t;
        x[0].f[0] = m;
        const uint32_t f = uint32_t(sse_cvtt(m));
        return int32_t(f) >= int32_t(count) ? at<uint32_t>(clip, 0x44) - 1 : f;
    };
    // the two frames around t and the fraction between them (into the weight slot); wrap_first clamps the first
    // frame of a looping clip as well
    auto around = [&](float t, bool loops, bool wrap_first, uint32_t weight_slot, uint32_t& lo, uint32_t& hi) {
        uint32_t count = at<uint32_t>(clip, 0x44);
        if (loops) {
            x[0].f[0] = float(int32_t(count));
            const float m = x[0].f[0] * t;
            x[0].f[0] = m;
            lo = uint32_t(sse_cvtt(m));
            if (wrap_first && int32_t(lo) >= int32_t(count)) lo = 0;
            if (wrap_first) count = at<uint32_t>(clip, 0x44);
            hi = lo + 1;
            if (int32_t(hi) >= int32_t(count)) hi = 0;
        } else {
            x[0].f[0] = float(int32_t(count - 1));
            const float m = x[0].f[0] * t;
            x[0].f[0] = m;
            lo = uint32_t(sse_cvtt(m));
            if (int32_t(lo) >= int32_t(count)) lo = at<uint32_t>(clip, 0x44) - 1;
            count = at<uint32_t>(clip, 0x44);
            hi = lo + 1;
            if (int32_t(hi) >= int32_t(count)) hi = count - 1;
        }
        x[1].f[0] = float(int32_t(lo));
        const float w = x[0].f[0] - x[1].f[0];
        x[0].f[0] = w;
        fslot(weight_slot) = w;
        return count;
    };
    auto sample = [&](uint32_t eax, uint32_t f, uint32_t state) {
        return CallRegs(0x00087810, {{&X86Context::ecx, self}, {&X86Context::eax, eax}}, {f, state, a3, a4});
    };
    // a wrap: each channel of the clip's type to its class's +0x28 virtual
    auto wrap = [&](uint32_t request, uint32_t c4_slot, uint32_t f50_slot, uint32_t data) {
        const uint32_t ctype = slot(0x18);
        uint32_t left = slot(0x14);
        slot(c4_slot) = at<uint32_t>(ctype, 0xC4);
        slot(f50_slot) = at<uint32_t>(clip, 0x50);
        uint32_t ch = at<uint32_t>(ctype, 0x88);
        if (int32_t(left) <= 0) return;
        do {
            at<uint32_t>(request, 0x08) = frame + c4_slot;
            at<uint32_t>(request, 0x0C) = frame + f50_slot;
            at<uint32_t>(request, 0x00) = clip;
            at<uint32_t>(request, 0x04) = ch;
            const uint32_t map = at<uint32_t>(at<uint32_t>(self, 0x2C), 0x10);
            VirtualEax(at<uint32_t>(ch, 0x20), 0x28, request, {request, at<uint32_t>(data, 0), slot(0x1C), map});
            ch += 0x30;
        } while (--left != 0);
    };
    uint32_t eax = 0;
    uint32_t edx = type;
    const float t1 = x[1].f[0];
    if (!(t1 == at<float>(self, 0x24))) {
        if (slot(0x80) & 1) {
            const uint32_t f = nearest(t1, loops);
            eax = sample(f, f, self + 0x14);
        } else {
            uint32_t lo, hi;
            const uint32_t count = around(t1, loops, false, 0x2C, lo, hi);
            eax = CallRegs(0x00087AD0, {{&X86Context::ecx, frame + 0x58}, {&X86Context::eax, count}}, {edx, 0});
            eax = CallRegs(0x00087AD0, {{&X86Context::ecx, frame + 0x48}, {&X86Context::eax, eax}}, {slot(0x10), 0});
            eax = sample(a4, lo, frame + 0x58);
            eax = sample(a4, hi, frame + 0x48);
            if (int32_t(lo) > int32_t(hi)) wrap(frame + 0x38, 0x24, 0x28, frame + 0x50);
            eax = CallRegs(0x00087890, {{&X86Context::eax, slot(0x2C)}}, {self + 0x14, slot(0x2C), frame + 0x58, frame + 0x48});
            eax = CallRegs(0x00086DA0, {{&X86Context::ecx, frame + 0x48}, {&X86Context::eax, eax}}, {});
            eax = CallRegs(0x00086DA0, {{&X86Context::ecx, frame + 0x58}, {&X86Context::eax, eax}}, {});
        }
        ld(0, fslot(0x70));
        edx = slot(0x10);
        at<float>(self, 0x24) = x[0].f[0];
    }
    const float t0 = fslot(0x6C);
    const bool loops0 = (at<uint8_t>(clip, 0x34) & 1) != 0;
    if (slot(0x80) & 1) {
        const uint32_t f = nearest(t0, loops0);
        eax = CallRegs(0x00087810, {{&X86Context::ecx, self}, {&X86Context::eax, f}}, {f, a2, a3, a4});
    } else {
        uint32_t lo, hi;
        const uint32_t count = around(t0, loops0, true, 0x80, lo, hi);
        eax = CallRegs(0x00087AD0, {{&X86Context::ecx, frame + 0x58}, {&X86Context::eax, count}}, {edx, 0});
        eax = CallRegs(0x00087AD0, {{&X86Context::ecx, frame + 0x38}, {&X86Context::eax, eax}}, {slot(0x10), 0});
        eax = sample(a4, lo, frame + 0x58);
        eax = sample(a4, hi, frame + 0x38);
        if (int32_t(lo) > int32_t(hi)) wrap(frame + 0x48, 0x70, 0x7C, frame + 0x40);
        eax = CallRegs(0x00087890, {{&X86Context::eax, slot(0x80)}}, {a2, slot(0x80), frame + 0x58, frame + 0x38});
        eax = CallRegs(0x00086DA0, {{&X86Context::ecx, frame + 0x38}, {&X86Context::eax, eax}}, {});
        eax = CallRegs(0x00086DA0, {{&X86Context::ecx, frame + 0x58}, {&X86Context::eax, eax}}, {});
    }
    eax = CallRegs(0x00087BB0, {{&X86Context::ecx, frame + 0x58}, {&X86Context::eax, eax}}, {a2, 1});
    type = slot(0x10);
    const uint32_t ctype = slot(0x18);
    slot(0x30) = at<uint32_t>(ctype, 0xC4);
    slot(0x5C) = at<uint32_t>(type, 0x60) - 1;
    slot(0x34) = at<uint32_t>(clip, 0x50);
    uint32_t ch = at<uint32_t>(ctype, 0x88);
    eax = slot(0x14);
    if (int32_t(eax) > 0) {
        slot(0x70) = eax;
        const uint32_t request = frame + 0x48;
        do {
            at<uint32_t>(request, 0x08) = frame + 0x30;
            at<uint32_t>(request, 0x0C) = frame + 0x34;
            at<uint32_t>(request, 0x00) = clip;
            at<uint32_t>(request, 0x04) = ch;
            const uint32_t map = at<uint32_t>(at<uint32_t>(self, 0x2C), 0x10);
            VirtualEax(at<uint32_t>(ch, 0x20), 0x2C, request,
                       {request, at<uint32_t>(a2, 0x08), at<uint32_t>(self, 0x1C), slot(0x20), slot(0x1C), map});
            ch += 0x30;
            eax = slot(0x70) - 1;
            slot(0x70) = eax;
        } while (eax != 0);
    }
    eax = CallRegs(0x00086E50, {{&X86Context::ecx, self + 0x14}, {&X86Context::eax, eax}}, {frame + 0x58});
    ld(0, fslot(0x6C));
    at<float>(self, 0x24) = x[0].f[0];
    return CallRegs(0x00086DA0, {{&X86Context::ecx, frame + 0x58}, {&X86Context::eax, eax}}, {});
}

// Anim_InitManagers: the animation system set up: the first call's pool (0x4000 bytes at 0x009098d0), the four
// managers (file 0x0090982c, clip 0x00909830, 0x00909828, skeleton 0x00909838: 0x14 bytes each, a list from
// 0x001efcc0, 7 and 0), the two registries (0x00903fe0, 0x00903ff4) and the registered types; the block cache
// (0x00903f9c, also 0x00903d78) on the given allocator, or the default one (0x008bb124, 1 MB). eax the allocator
uint32_t Anim_InitManagers(uint32_t allocator) {
    Call(0x00093A10, {});
    const uint32_t count = title_global<uint32_t>(0x009098C8);
    title_global<uint32_t>(0x009098C8) = count + 1;
    if (count == 0) title_global<uint32_t>(0x009098D0) = Call(kAlloc, {0x4000, 0x10, 0});
    title_global<uint8_t>(0x00903E80) = 0;
    title_global<uint8_t>(0x00903D80) = 0;
    const uint32_t managers[4][2] = {{0x007C2C9C, 0x0090982C}, {0x007C2CE8, 0x00909830},
                                     {0x007C2D34, 0x00909828}, {0x007C2D80, 0x00909838}};
    uint32_t eax = 0;
    for (const auto& m : managers) {
        const uint32_t p = Call(kAlloc, {0x14, 4, 0});
        eax = p;
        if (p != 0) {
            at<uint32_t>(p, 0x00) = m[0];
            eax = CallRegs(0x001EFCC0, {{&X86Context::eax, p}}, {});
            at<uint32_t>(p, 0x04) = eax;
            at<uint32_t>(p, 0x08) = 7;
            at<uint32_t>(p, 0x0C) = 0;
        }
        title_global<uint32_t>(m[1]) = p;
    }
    eax = CallRegs(0x00094070, {{&X86Context::ecx, 0x00903FE0}, {&X86Context::eax, eax}}, {});
    eax = CallRegs(0x00094070, {{&X86Context::ecx, 0x00903FF4}, {&X86Context::eax, eax}}, {});
    NAL_InitRegisteredTypes(eax);
    if (allocator == 0) {
        title_global<uint32_t>(0x008BB128) = 0x100000;
        title_global<uint32_t>(0x008BB12C) = 0;
        allocator = 0x008BB124;
    }
    title_global<uint32_t>(0x00903FA4) = 0;
    title_global<uint32_t>(0x00903FA0) = 0;
    title_global<uint32_t>(0x00903D78) = allocator;
    title_global<uint32_t>(0x00903F9C) = allocator;
    return allocator;
}

// NAL_GenericAnim_Init: the anim's (ecx) tables laid out after its header (from +0xe4, 4-aligned: frame table of
// +0x60 entries of 0x14 bytes, two blobs sized by the table's +4 and +8, +0x70 channels of 0x30, +0x78 entries of
// 0x28, +0x84 channels of 0x30, data blocks of +0x8c, +0x98, +0xa0 channels of 0x30, +0xa8 and +0xb4 bytes, three of
// them aligned to +0x90, +0xac and +0xc0); each channel of the two channel sets given its class (0x00093f10 of the
// registry 0x00903ff4 by the channel's name: its +0x20) and its init virtual (+0x10) with the two cursors over its
// data, kept in the game's locals (frame: its esp past the locals). eax as the game leaves it
uint32_t NAL_GenericAnim_Init(uint32_t self, uint32_t frame) {
    const uint32_t first = frame + 0x0C, second = frame + 0x10;
    const uint32_t base = (self + 0xE3) & ~3u;
    const uint32_t frames = base + at<uint32_t>(self, 0x60) * 20;
    at<uint32_t>(self, 0x64) = base;
    at<uint32_t>(self, 0x68) = frames;
    const uint32_t blob = frames + at<uint32_t>(base, 0x04);
    at<uint32_t>(self, 0x6C) = blob;
    const uint32_t a = (at<uint32_t>(base, 0x08) + blob + 3) & ~3u;
    at<uint32_t>(self, 0x74) = a;
    const uint32_t b = (at<uint32_t>(self, 0x70) * 48 + a + 3) & ~3u;
    at<uint32_t>(self, 0x80) = b;
    const uint32_t c = (b + at<uint32_t>(self, 0x78) * 40 + 3) & ~3u;
    at<uint32_t>(self, 0x88) = c;
    uint32_t align = at<uint32_t>(self, 0x90);
    const uint32_t d = (at<uint32_t>(self, 0x84) * 48 + c + align - 1) & ~(align - 1);
    at<uint32_t>(self, 0x94) = d;
    const uint32_t e = (at<uint32_t>(self, 0x8C) + d + 3) & ~3u;
    at<uint32_t>(self, 0x9C) = e;
    const uint32_t f = (at<uint32_t>(self, 0x98) + e + 3) & ~3u;
    at<uint32_t>(self, 0xA4) = f;
    align = at<uint32_t>(self, 0xAC);
    const uint32_t g = (at<uint32_t>(self, 0xA0) * 48 + f + align - 1) & ~(align - 1);
    at<uint32_t>(self, 0xB0) = g;
    const uint32_t h = (at<uint32_t>(self, 0xA8) + g + 3) & ~3u;
    at<uint32_t>(self, 0xB8) = h;
    align = at<uint32_t>(self, 0xC0);
    const uint32_t k = (at<uint32_t>(self, 0xB4) + h + align - 1) & ~(align - 1);
    at<uint32_t>(self, 0xC4) = k;
    at<uint32_t>(self, 0xC8) = self;
    at<uint32_t>(self, 0xD0) = at<uint32_t>(self, 0x94);
    const uint32_t sets[2][2] = {{0x84, 0x88}, {0xA0, 0xA4}};
    for (const auto& set : sets) {
        uint32_t eax = at<uint32_t>(self, set[0]);
        for (uint32_t q = 0; int32_t(q) < int32_t(eax); q++) {
            const uint32_t channel = at<uint32_t>(self, set[1]) + q * 0x30;
            const uint32_t type = CallRegs(0x00093F10, {{&X86Context::ecx, 0x00903FF4}, {&X86Context::eax, eax}}, {channel});
            at<uint32_t>(at<uint32_t>(self, set[1]) + q * 0x30, 0x20) = at<uint32_t>(type, 0x20);
            eax = at<uint32_t>(self, set[0]);
        }
    }
    const uint32_t cursors[2][4] = {{0x84, 0x88, 0x94, 0x9C}, {0xA0, 0xA4, 0xB0, 0xB8}};
    uint32_t eax = 0;
    for (int set = 0; set < 2; set++) {
        const auto& cs = cursors[set];
        at<uint32_t>(second, 0) = at<uint32_t>(self, cs[2]);
        at<uint32_t>(first, 0) = at<uint32_t>(self, cs[3]);
        uint32_t channel = at<uint32_t>(self, cs[1]);
        eax = at<uint32_t>(self, cs[0]);
        for (uint32_t q = 0; int32_t(q) < int32_t(at<uint32_t>(self, cs[0])); q++, channel += 0x30) {
            const uint32_t cls = at<uint32_t>(channel, 0x20);
            eax = VirtualEax(cls, 0x10, set == 0 ? at<uint32_t>(cls, 0) : second, {channel, second, first});
            eax = at<uint32_t>(self, cs[0]);
        }
    }
    return eax;
}
}  // namespace

// the name on the stack
DECOMP_FUNC(0008D950) {
    ctx.eax = decomp::NAL_FindClip(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the name on the stack
DECOMP_FUNC(0008E0D0) {
    ctx.eax = decomp::NAL_FindSkeleton(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// p on the stack
DECOMP_FUNC(0008D9A0) {
    ctx.eax = decomp::NAL_PtrField4(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// NAL_AnimFile_Release: the file on the stack
DECOMP_FUNC(0008DCB0) {
    ctx.eax = decomp::NAL_ManagerRelease(0x0090982C, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// NAL_Manager828_Release: the item on the stack
DECOMP_FUNC(0008E060) {
    ctx.eax = decomp::NAL_ManagerRelease(0x00909828, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// NAL_Skeleton_Release: the skeleton on the stack
DECOMP_FUNC(0008E2C0) {
    ctx.eax = decomp::NAL_ManagerRelease(0x00909838, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the state popped by the callee
DECOMP_FUNC(0007BD20) {
    decomp::NAL_GenericAnim_DestroyState(decomp::Arg(ctx, 0), ctx.eax);
    ctx.esp += 8;
}

// NAL_AnimTrack_DeletingDtor: this in ecx, the flags popped by the callee
DECOMP_FUNC(0008B480) {
    ctx.eax = decomp::NAL_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), 0x00087420);
    ctx.esp += 8;
}

// NAL_AnimPlayer_DeletingDtor: this in ecx, the flags popped by the callee
DECOMP_FUNC(0008E330) {
    ctx.eax = decomp::NAL_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), 0x0008ED50);
    ctx.esp += 8;
}

// NAL_StreamedAnim_DeletingDtor: this in ecx, the flags popped by the callee
DECOMP_FUNC(0008E350) {
    ctx.eax = decomp::NAL_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), 0x0008E370);
    ctx.esp += 8;
}

// this in ecx, the flags popped by the callee
DECOMP_FUNC(0007BD40) {
    ctx.eax = decomp::NAL_GenericAnim_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// this in ecx, the flags popped by the callee
DECOMP_FUNC(00086CB0) {
    ctx.eax = decomp::NAL_AnimTrackBase_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

DECOMP_FUNC(0008ED30) {
    decomp::NAL_InitRegisteredTypes(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// this in ecx
DECOMP_FUNC(0008B4D0) {
    ctx.eax = decomp::NAL_ChannelClass_Register(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// this in ecx, the state and out popped by the callee
DECOMP_FUNC(00086D30) {
    ctx.eax = decomp::NAL_GenericAnim_GetRootTransform(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.ecx = 0;
    ctx.esp += 12;
}

// the owner in ecx, a and b popped by the callee
DECOMP_FUNC(0008EE40) {
    ctx.eax = decomp::NAL_ClipSetPlayer_Create(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 12;
}

// this in ecx
DECOMP_FUNC(0008F170) {
    decomp::NAL_BlockCache_FreeAll(ctx.ecx);
    ctx.eax = 0;
    decomp::ReturnCdecl(ctx);
}

// this in ecx, a and b popped by the callee
DECOMP_FUNC(0008EDA0) {
    ctx.eax = decomp::NAL_AnimPlayer_AddBinding(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 12;
}

// the file on the stack
DECOMP_FUNC(0008DE20) {
    ctx.eax = decomp::NAL_GroupedAnimFile_ForEachClip(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// this in ecx
DECOMP_FUNC(0008ED50) {
    decomp::NAL_AnimPlayer_Dtor(ctx.ecx);
    ctx.eax = 0;
    decomp::ReturnCdecl(ctx);
}

// this in ecx, src popped by the callee
DECOMP_FUNC(00086E50) {
    // the destination cursor is the game's local just below the return address, its frame kept clear of the calls
    const uint32_t src = decomp::Arg(ctx, 0);
    const uint32_t ret = ctx.esp;
    ctx.esp -= 0x0C;
    ctx.eax = decomp::NAL_AnimState_Copy(ctx.ecx, src, ret - 4, ret + 4);
    ctx.esp = ret + 8;
}

// this in ecx, src and the frame popped by the callee
DECOMP_FUNC(00086EC0) {
    ctx.eax = decomp::NAL_AnimState_CopyRange(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp + 4, ctx.esp + 8);
    ctx.esp += 12;
}

// the skeleton on the stack
DECOMP_FUNC(0008E130) {
    ctx.eax = decomp::NAL_Skeleton_Register(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// six arguments on the stack
DECOMP_FUNC(0008E3F0) {
    ctx.eax = decomp::NAL_StreamedAnim_Create(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                              decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5));
    decomp::ReturnCdecl(ctx);
}

// the cache in ecx, the block popped by the callee
DECOMP_FUNC(0008F220) {
    ctx.eax = decomp::NAL_BlockCache_Touch(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// this in ecx
DECOMP_FUNC(00086DA0) {
    decomp::NAL_AnimState_Destroy(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// this in ecx
DECOMP_FUNC(00087420) {
    decomp::NAL_AnimTrack_Dtor(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// this in ecx
DECOMP_FUNC(0008E370) {
    decomp::NAL_StreamedAnim_Dtor(ctx.ecx);
    ctx.eax = 0;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00378CA0) {
    decomp::StaticInit_Vec4_909850();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00378830) {
    decomp::StaticInit_AnimHashStrings(ctx.eax, ctx.ecx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// this in ecx, the frame, out, in and the last frame popped by the callee
DECOMP_FUNC(00087810) {
    ctx.eax = decomp::NAL_AnimTrack_SampleFrame(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                decomp::Arg(ctx, 3), ctx.esp + 4);
    ctx.esp += 4 + 0x10;
}

// the name and the file on the stack
DECOMP_FUNC(0008DBB0) {
    ctx.eax = decomp::NAL_AnimFile_Register(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the cache in ecx, the block popped by the callee
DECOMP_FUNC(0008F1A0) {
    decomp::NAL_BlockCache_Free(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.eax = 0;
    ctx.esp += 8;
}

// this in ecx, the type and the owner popped by the callee; this in eax
DECOMP_FUNC(00087AD0) {
    ctx.eax = decomp::NAL_AnimState_Init(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp + 4);
    ctx.esp += 12;
}

// the cache in ecx, the block, the frames, the first frame and the stride popped by the callee
DECOMP_FUNC(0008F380) {
    const uint32_t first = decomp::Arg(ctx, 2);
    decomp::NAL_BlockCache_Extend(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), first, decomp::Arg(ctx, 3),
                                  ctx.esp + 8);
    ctx.eax = first;
    ctx.esp += 4 + 0x10;
}

// this in ecx
DECOMP_FUNC(0008E560) {
    ctx.eax = decomp::NAL_StreamedAnim_RequestNext(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the file on the stack
DECOMP_FUNC(0008D9B0) {
    ctx.eax = decomp::NAL_AnimFile_Fixup(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// this in ecx, src and the copy flag popped by the callee; the cursor is the game's local below the return address
DECOMP_FUNC(00087BB0) {
    const uint32_t src = decomp::Arg(ctx, 0);
    const uint32_t copy = decomp::Arg(ctx, 1);
    const uint32_t ret = ctx.esp;
    ctx.esp -= 0x14;
    ctx.eax = decomp::NAL_AnimState_InitFrom(ctx.ecx, src, copy, ret - 4);
    ctx.esp = ret + 12;
}

// the pose in ecx, out and the bone popped by the callee; out in eax
DECOMP_FUNC(00087CB0) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::NAL_Skeleton_BoneTransform(ctx.ecx, out, decomp::Arg(ctx, 1));
    ctx.eax = out;
    ctx.edx = out;
    ctx.ecx = decomp::at<uint32_t>(out, 0x0C);
    ctx.esp += 12;
}

// this in ecx, the file, the filter and the context popped by the callee; this in eax
DECOMP_FUNC(0008F0D0) {
    ctx.eax = decomp::NAL_ClipSetPlayer_Init(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0x0C;
}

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
using namespace regs;
}  // namespace decomp::exact
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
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

// this in ecx
DECOMP_FUNC(0008E480) {
    ctx.eax = decomp::NAL_StreamedAnim_Setup(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the file on the stack
DECOMP_FUNC(0008DD40) {
    ctx.eax = decomp::NAL_GroupedAnimFile_Fixup(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the cache in ecx, the frames, the first frame, the stride and the owner popped by the callee; the block in eax
DECOMP_FUNC(0008F280) {
    ctx.eax = decomp::NAL_BlockCache_Alloc(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                           decomp::Arg(ctx, 3), ctx.esp + 4);
    ctx.esp += 4 + 0x10;
}

// out, the weight, a and b on the stack
DECOMP_FUNC(00087890) {
    ctx.eax = decomp::NAL_AnimState_Blend(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                          decomp::Arg(ctx, 3), ctx.esp + 12, ctx.esp + 16);
    decomp::ReturnCdecl(ctx);
}

// the blender in ecx, out, a and b popped by the callee; the weights cursor is the game's local below the return
DECOMP_FUNC(000879A0) {
    const uint32_t ret = ctx.esp;
    const uint32_t out = decomp::Arg(ctx, 0), a = decomp::Arg(ctx, 1), b = decomp::Arg(ctx, 2);
    ctx.esp -= 0x18;
    ctx.eax = decomp::NAL_AnimState_BlendWeighted(ctx.ecx, out, a, b, ret - 8, ret + 4, ret + 8, ret + 12);
    ctx.esp = ret + 4 + 0x0C;
}

// this in ecx; its locals below the return address, the stack kept clear of them for the calls
DECOMP_FUNC(000872E0) {
    const uint32_t ret = ctx.esp;
    ctx.esp = ret - 0x38;
    ctx.eax = decomp::NAL_GenericAnim_Unload(ctx.ecx, ret - 0x38);
    ctx.esp = ret + 4;
}

// the allocator on the stack
DECOMP_FUNC(0007BAC0) {
    ctx.eax = decomp::Anim_InitManagers(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// this in ecx; its two cursors are the game's locals below the return address, the stack kept clear for the calls
DECOMP_FUNC(00087030) {
    const uint32_t ret = ctx.esp;
    ctx.esp = ret - 0x14;
    ctx.eax = decomp::NAL_GenericAnim_Init(ctx.ecx, ret - 0x14);
    ctx.esp = ret + 4;
}

// the track in ecx, six arguments popped by the callee; the cursors and the request are the game's locals below the
// return address
DECOMP_FUNC(00087690) {
    const uint32_t ret = ctx.esp;
    const uint32_t a0 = decomp::Arg(ctx, 0), block = decomp::Arg(ctx, 1), stride = decomp::Arg(ctx, 2);
    const uint32_t a3 = decomp::Arg(ctx, 3), a4 = decomp::Arg(ctx, 4), first = decomp::Arg(ctx, 5);
    ctx.esp = ret - 0x38;
    ctx.eax = decomp::NAL_AnimTrack_EvaluateFrame(ctx.ecx, ret - 0x38, a0, block, stride, a3, a4, first);
    ctx.esp = ret + 4 + 0x18;
}

// the track in ecx, the block index and the first frame popped by the callee; the cursors and the requests are the
// game's locals below the return address, the index's slot keeps the block
DECOMP_FUNC(000874B0) {
    const uint32_t ret = ctx.esp;
    const uint32_t first = decomp::Arg(ctx, 1);
    ctx.esp = ret - 0x50;
    ctx.eax = decomp::NAL_AnimTrack_DecodeBlock(ctx.ecx, ret - 0x50, ret + 4, first);
    ctx.esp = ret + 4 + 8;
}

// the player in ecx, dt popped by the callee (its slot reused)
DECOMP_FUNC(0008EE80) {
    ctx.eax = decomp::NAL_ClipSetPlayer_Update(ctx.ecx, ctx.esp + 4);
    ctx.esp += 4 + 4;
}

// the track in ecx, the clip and the skeleton type popped by the callee (their slots reused)
DECOMP_FUNC(00087DD0) {
    ctx.eax = decomp::NAL_AnimTrack_Construct(ctx.ecx, ctx.esp + 4);
    ctx.esp += 4 + 8;
}

// the track in ecx, six arguments popped by the callee (their slots reused); the states, requests and cursors are
// the game's locals below the return address
DECOMP_FUNC(000881C0) {
    const uint32_t ret = ctx.esp;
    ctx.esp = ret - 0x68;
    ctx.eax = decomp::NAL_AnimTrack_Sample(ctx.ecx, ret - 0x68);
    ctx.esp = ret + 4 + 0x18;
}

// ---- from nal_codec.cpp ----
// The NAL animation library's channel codecs: the channel classes' state, fixup and skip steps and the small
// value conversions they use.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

void ClearUpper(int r) { t_ctx->xmm[r].u[1] = t_ctx->xmm[r].u[2] = t_ctx->xmm[r].u[3] = 0; }
}  // namespace

// NAL_Packed16EntropyIKSpin_Blend: count (first argument) channels of 0x50 bytes blended by
// NAL_Packed16EntropyIKSpin_Lerp (eax the fourth argument's, ecx the third's, then the second's, t and 1 - t), the
// three cursors moving together; the count's slot counts down. eax as the game leaves it
uint32_t NAL_Packed16EntropyIKSpin_Blend(uint32_t args) {
    auto& x = t_ctx->xmm;
    uint32_t eax = at<uint32_t>(args, 0);
    x[0].f[0] = g(0x0083EB20);
    ClearUpper(0);
    const float rest = x[0].f[0] - at<float>(args, 0x10);
    x[0].f[0] = rest;
    if (int32_t(eax) <= 0) return eax;
    uint32_t a = at<uint32_t>(args, 4), b = at<uint32_t>(args, 8), c = at<uint32_t>(args, 0x0C);
    const uint32_t t = at<uint32_t>(args, 0x10);
    do {
        CallRegs(0x0008CC40, {{&X86Context::eax, c}, {&X86Context::ecx, b}}, {a, t, Bits(rest)});
        a += 0x50, b += 0x50, c += 0x50;
        eax = at<uint32_t>(args, 0) - 1;
        at<uint32_t>(args, 0) = eax;
    } while (eax != 0);
    return eax;
}
}  // namespace

// five arguments popped by the callee (the count's slot reused)
DECOMP_FUNC(0008D1E0) {
    ctx.eax = decomp::NAL_Packed16EntropyIKSpin_Blend(ctx.esp + 4);
    ctx.esp += 4 + 0x14;
}
namespace decomp {

// the byte channel blends (stdcall: count, dst, a, b, t or &weights; `esp` the entry esp): count bytes a * (1 - t)
// + b * t (x87, the byte loaded through the count's or dst's argument slot), plus 0.5 when rounded, to int by _ftol
// (at the game's esp, `pushes` below the entry) into dst. The weighted ones take t from the weights' cursor (on by 4
// per byte) and count down in the count's slot. The plain ones keep 1 - t (SSE) in xmm0 and a local. eax as the game
// leaves it
uint32_t NAL_Byte_Blend(uint32_t esp, uint32_t eax, bool weighted, bool round) {
    auto& x = t_ctx->xmm;
    const int32_t count = int32_t(at<uint32_t>(esp, 4));
    const uint32_t dst = at<uint32_t>(esp, 8), a = at<uint32_t>(esp, 0x0C), b = at<uint32_t>(esp, 0x10);
    float omt = 0.0f;
    if (!weighted) {
        x[0].f[0] = g(0x0083EB20);
        x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
        omt = x[0].f[0] - at<float>(esp, 0x14);
        x[0].f[0] = omt;
        at<float>(esp - 4, 0) = omt;
    }
    if (count <= 0) return weighted ? uint32_t(count) : eax;
    const uint32_t slot = weighted ? 8 : 4;
    const uint32_t ftol_esp = esp - (weighted ? 0x10 : 0x14);
    for (int32_t i = 0; i < count; i++) {
        const uint32_t av = at<uint8_t>(a + uint32_t(i), 0), bv = at<uint8_t>(b + uint32_t(i), 0);
        double s;
        if (weighted) {
            const uint32_t w = at<uint32_t>(esp, 0x14);
            const uint32_t p = at<uint32_t>(w, 0);
            const double t = double(at<float>(p, 0));
            if (round) at<uint32_t>(w, 0) = p + 4;
            at<uint32_t>(esp, slot) = av;
            at<uint32_t>(esp, slot) = bv;
            const double omw = X87(double(g(0x0083EB20)) - t);
            const double pa = X87(double(av) * omw);
            const double pb = X87(double(bv) * t);
            s = X87(pa + pb);
        } else {
            at<uint32_t>(esp, slot) = av;
            const double pa = X87(double(av) * double(omt));
            at<uint32_t>(esp, slot) = bv;
            const double pb = X87(double(bv) * double(at<float>(esp, 0x14)));
            s = X87(pa + pb);
        }
        if (round) s = X87(s + double(g(0x0083EB24)));
        x87_push(*t_ctx, s);
        const uint32_t saved = t_ctx->esp;
        t_ctx->esp = ftol_esp;
        eax = Call(0x001F0BF4, {});  // _ftol
        t_ctx->esp = saved;
        at<uint8_t>(dst + uint32_t(i), 0) = uint8_t(eax);
        if (weighted) {
            if (!round) {
                const uint32_t w = at<uint32_t>(esp, 0x14);
                at<uint32_t>(w, 0) += 4;
            }
            eax = uint32_t(count - i - 1);
            at<uint32_t>(esp, 4) = eax;
        }
    }
    return eax;
}

// the byte channel's nearest blend (stdcall: count, dst, a, b, t): a for t < 0.5, else b (imul by 0 and 1, the sum
// truncated to a byte); t's slot counts down. xmm0 0.5; eax as the game leaves it
uint32_t NAL_Byte_BlendNearest(uint32_t esp) {
    auto& x = t_ctx->xmm;
    x[0].f[0] = g(0x0083EB24);
    x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
    const uint8_t pick_b = x[0].f[0] > at<float>(esp, 0x14) ? 0 : 1;
    const uint8_t pick_a = uint8_t(1 - pick_b);
    const int32_t count = int32_t(at<uint32_t>(esp, 4));
    if (count <= 0) return uint32_t(count);
    const uint32_t dst = at<uint32_t>(esp, 8), a = at<uint32_t>(esp, 0x0C), b = at<uint32_t>(esp, 0x10);
    for (int32_t i = 0; i < count; i++) {
        const uint8_t va = uint8_t(int8_t(at<uint8_t>(a + uint32_t(i), 0)) * int8_t(pick_a));
        const uint8_t vb = uint8_t(int8_t(at<uint8_t>(b + uint32_t(i), 0)) * int8_t(pick_b));
        at<uint8_t>(dst + uint32_t(i), 0) = uint8_t(va + vb);
        at<uint32_t>(esp, 0x14) = uint32_t(count - i - 1);
    }
    return 0;
}

// the byte channel's weighted nearest blend (stdcall: count, dst, a, b, &weights): per byte a for a weight < 0.5,
// else b, the weights' cursor on by 4. xmm0 0.5, xmm1 the last weight; eax dst's end
uint32_t NAL_Byte_BlendNearestWeighted(uint32_t esp) {
    auto& x = t_ctx->xmm;
    x[0].f[0] = g(0x0083EB24);
    x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
    const int32_t count = int32_t(at<uint32_t>(esp, 4));
    const uint32_t dst = at<uint32_t>(esp, 8), a = at<uint32_t>(esp, 0x0C), b = at<uint32_t>(esp, 0x10);
    const uint32_t weights = at<uint32_t>(esp, 0x14);
    if (count >= 4) at<uint32_t>(esp, 8) = (((uint32_t(count) - 4) >> 2) + 1) * 4;
    for (int32_t i = 0; i < count; i++) {
        const uint32_t p = at<uint32_t>(weights, 0);
        x[1].f[0] = at<float>(p, 0);
        x[1].u[1] = x[1].u[2] = x[1].u[3] = 0;
        at<uint32_t>(weights, 0) = p + 4;
        const uint8_t v = x[0].f[0] > x[1].f[0] ? at<uint8_t>(a + uint32_t(i), 0) : at<uint8_t>(b + uint32_t(i), 0);
        at<uint8_t>(dst + uint32_t(i), 0) = v;
    }
    return dst + uint32_t(count > 0 ? count : 0);
}
}  // namespace

// the byte channel blends (stdcall: count, dst, a, b, t or &weights)
DECOMP_FUNC(0008B500) {  // a * (1 - t) + b * t
    ctx.eax = decomp::NAL_Byte_Blend(ctx.esp, ctx.eax, false, false);
    ctx.esp += 4 + 0x14;
}
DECOMP_FUNC(0008B570) {  // weighted
    ctx.eax = decomp::NAL_Byte_Blend(ctx.esp, ctx.eax, true, false);
    ctx.esp += 4 + 0x14;
}
DECOMP_FUNC(0008B740) {  // rounded
    ctx.eax = decomp::NAL_Byte_Blend(ctx.esp, ctx.eax, false, true);
    ctx.esp += 4 + 0x14;
}
DECOMP_FUNC(0008B7B0) {  // weighted, rounded
    ctx.eax = decomp::NAL_Byte_Blend(ctx.esp, ctx.eax, true, true);
    ctx.esp += 4 + 0x14;
}
DECOMP_FUNC(0008B5E0) {  // nearest
    ctx.eax = decomp::NAL_Byte_BlendNearest(ctx.esp);
    ctx.esp += 4 + 0x14;
}

// NAL_AnimTrack_Sample (0x881c0, track in ecx) with flags 0 (stdcall: time, previous, dst, src, min level)
DECOMP_FUNC(0008B4A0) {
    ctx.eax = decomp::Call(0x000881C0, {decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                                        decomp::Arg(ctx, 4), 0});
    ctx.esp += 4 + 0x14;
}

// the byte channel's weighted nearest blend (stdcall: count, dst, a, b, &weights)
DECOMP_FUNC(0008B650) {
    ctx.eax = decomp::NAL_Byte_BlendNearestWeighted(ctx.esp);
    ctx.esp += 4 + 0x14;
}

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
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x965D00u);  // 002BEC82 addss xmm0, [eax+0x965D00]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002BEC8A movss [esp+0x24], xmm0
        c.xmm[0].f[0] = float(int32_t(c.ecx));  // 002BEC90 cvtsi2ss xmm0, ecx
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x965D04u);  // 002BEC94 addss xmm0, [eax+0x965D04]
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
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 002BF006 addss xmm2, xmm0
    LoadSS(c, 0, R32(c.esp + c.eax * 4 + 0x5Cu));  // 002BF00A movss xmm0, dword ptr [esp+eax*4+0x5C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002BF010 addss xmm0, xmm2
    LoadSS(c, 2, R32(c.esp + c.eax * 4 + 0x60u));  // 002BF014 movss xmm2, dword ptr [esp+eax*4+0x60]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 002BF01A addss xmm2, xmm0
    LoadSS(c, 0, R32(c.esp + c.eax * 4 + 0x64u));  // 002BF01E movss xmm0, dword ptr [esp+eax*4+0x64]
    c.eax = c.eax + 0x4u;  // 002BF024 add eax, 0x04
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002BF029 addss xmm0, xmm2
    if (int32_t(ua) < int32_t(ub)) goto loc_002BF000;  // 002BF02D jl 0x002BF000
loc_002BF02F:
    if (int32_t(c.eax) >= int32_t(c.esi)) goto loc_002BF045;  // 002BF031 jnl 0x002BF045
loc_002BF033:
    LoadSS(c, 2, R32(c.esp + c.eax * 4 + 0x58u));  // 002BF033 movss xmm2, dword ptr [esp+eax*4+0x58]
    c.eax = c.eax + 1u;  // 002BF039 inc eax
    ua = c.eax; ub = c.esi;
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 002BF03C addss xmm2, xmm0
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
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x5Cu);  // 002BF1AC mulss xmm0, [esp+0x5C]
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
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 002BF566 addss xmm2, xmm0
    LoadSS(c, 0, R32(c.esp + c.eax * 4 + 0x3Cu));  // 002BF56A movss xmm0, dword ptr [esp+eax*4+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002BF570 addss xmm0, xmm2
    LoadSS(c, 2, R32(c.esp + c.eax * 4 + 0x40u));  // 002BF574 movss xmm2, dword ptr [esp+eax*4+0x40]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 002BF57A addss xmm2, xmm0
    LoadSS(c, 0, R32(c.esp + c.eax * 4 + 0x44u));  // 002BF57E movss xmm0, dword ptr [esp+eax*4+0x44]
    c.eax = c.eax + 0x4u;  // 002BF584 add eax, 0x04
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002BF589 addss xmm0, xmm2
    if (int32_t(ua) < int32_t(ub)) goto loc_002BF560;  // 002BF58D jl 0x002BF560
loc_002BF58F:
    if (int32_t(c.eax) >= int32_t(c.esi)) goto loc_002BF5A5;  // 002BF591 jnl 0x002BF5A5
loc_002BF593:
    LoadSS(c, 2, R32(c.esp + c.eax * 4 + 0x38u));  // 002BF593 movss xmm2, dword ptr [esp+eax*4+0x38]
    c.eax = c.eax + 1u;  // 002BF599 inc eax
    ua = c.eax; ub = c.esi;
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 002BF59C addss xmm2, xmm0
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
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x48u);  // 002BF6FD mulss xmm0, [esp+0x48]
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
