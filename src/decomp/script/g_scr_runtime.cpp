// script / g_scr_runtime: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include <vector>
#include <cmath>
#include "decomp/regs.h"
#include "kernel/memory.h"

// ---- from anim_script.cpp ----
// The AI's animation scripts: the per-script weight tables, the script objects and their teardown, the name hash,
// the clip channel lookups and the small containers around them, and the animscript event builder and starter.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// a call made where the game's code makes it: its arguments pushed below the game's esp, the game's return address,
// the registers given; esp put back to `esp` after (cdecl or not), the result in eax
uint32_t CallAt_anim_script(uint32_t esp, uint32_t ret, uint32_t fn, std::initializer_list<uint32_t> args,
                std::initializer_list<RegArg> regs = {}) {
    X86Context& ctx = *t_ctx;
    ctx.esp = esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        ctx.esp -= 4;
        kernel::W32(ctx.esp, *--p);
    }
    ctx.esp -= 4;
    kernel::W32(ctx.esp, ret);
    for (const RegArg& r : regs) ctx.*r.reg = r.value;
    {
        X86GuestFp guest_fp(ctx);
        x86_icall(ctx, kernel::g_base, fn);
    }
    ctx.esp = esp;
    return ctx.eax;
}

constexpr uint32_t kGetValue = 0x00024940;  // ParamChoice_GetValue (choice in edi, id in bx): the value's address or 0
constexpr uint32_t kHash = 0x00292FE0;      // Com_HashKeyNoCase (name in edx)
constexpr uint32_t kStrCtor = 0x0011EB50;   // a script string made from a C string (ecx the string; ret 4)
constexpr uint32_t kStrRelease = 0x0011D640;  // a script string released (ecx)

// a game import (0x95f49c) by its offset
uint32_t Import(uint32_t off) { return at<uint32_t>(title_global<uint32_t>(0x0095F49C), off); }
constexpr uint32_t kEventDone = 0x001FDDA0;  // the event (edi) marked failed (+0x10) and its end announced
constexpr uint32_t kMapHas = 0x00013DF0;     // a hash map (edx) holds the key (by address; ret 4): al
}  // namespace

// AnimScript_StartEvent: the anim script event (eax; +8 the entity's handle, +0xc the anim, +0x14 the parameter
// definition) started. With no entity behind the handle the event is done (failed) at once. The entity's anim map
// (+0x230) must hold the name hash 0x98bcfc (0x83ce88), else nothing happens; when it also holds 0x98bd04
// (0x832b28) or 0x98bd00 (0x83ce54) the event is done and rebuilt (AnimScript_BuildEvent). Then a parameter set
// (0x8376b8) on the stack gets the anim as parameter 2 and is resolved; for each choice, its parameter 1 (an anim
// name) found in the map gives a waiter (0x20 bytes, 0x2028a0) for the entity named by its parameter 0 (import
// +0x84, field 0x98a4d4), appended to the list at 0x8feba8. The three name hashes are made once (bits of 0x98bd08).
// The frame is the game's own (0x6fc bytes, esi, edi, ebx, ebp saved), every call is made at the game's esp with its
// return address and the registers the game's code has there
void AnimScript_StartEvent(uint32_t event) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, esi0 = ctx.esi, edi0 = ctx.edi, ebx0 = ctx.ebx, ebp0 = ctx.ebp;
    kernel::W32(entry - 0x700, esi0);
    kernel::W32(entry - 0x704, edi0);
    auto restore = [&]() {
        ctx.esp = entry;
        ctx.esi = esi0, ctx.edi = edi0, ctx.ebx = ebx0, ctx.ebp = ebp0;
    };
    ctx.edi = event;
    const uint32_t handle = at<uint32_t>(event, 8), slot = handle & 0xFFF;
    ctx.ecx = handle;
    ctx.eax = slot;
    uint32_t ent = 0;
    if (slot < 0x540) {
        ctx.edx = title_global<uint32_t>(0x0097A96C + slot * 8);
        ctx.ecx = handle >> 12;
        if (ctx.ecx == ctx.edx) {
            ent = title_global<uint32_t>(0x0097A968 + slot * 8);
            ctx.eax = ent;
            ctx.esi = 0;
        }
    }
    if (ent == 0) {
        CallAt_anim_script(entry - 0x704, 0x002032BB, kEventDone, {});
        return restore();
    }
    kernel::W32(entry - 0x708, ebx0);
    kernel::W32(entry - 0x70C, ebp0);
    const uint32_t frame = entry - 0x70C, key = entry - 0x6FC, index = key, cursor = entry - 0x6F8;
    const uint32_t str = entry - 0x6F4, map_slot = entry - 0x6F0, name = entry - 0x6EC;
    const uint32_t out = entry - 0x66C, set = entry - 0x460;
    uint32_t made = title_global<uint32_t>(0x0098BD08);
    ctx.ebx = made;
    const uint32_t map = at<uint32_t>(ent, 0x230);
    ctx.ebp = map;
    kernel::W32(map_slot, map);
    // the name hashes, made once
    auto once = [&](uint32_t bit, uint32_t text, uint32_t global, uint32_t ret) {
        if (made & bit) return;
        made |= bit;
        ctx.ebx = made;
        ctx.edx = text;
        title_global<uint32_t>(0x0098BD08) = made;
        title_global<uint32_t>(global) = CallAt_anim_script(frame, ret, kHash, {});
    };
    once(1, 0x00832B28, 0x0098BD04, 0x002032EE);
    once(2, 0x0083CE54, 0x0098BD00, 0x0020330B);
    once(4, 0x0083CE88, 0x0098BCFC, 0x00203328);
    if (map == 0) {
        return restore();
    }
    // the map holds the hash (stored in the key slot)
    auto has = [&](uint32_t global, uint32_t ret) {
        kernel::W32(key, title_global<uint32_t>(global));
        return uint8_t(CallAt_anim_script(frame, ret, kMapHas, {key}, {{&X86Context::edx, map}})) != 0;
    };
    ctx.eax = title_global<uint32_t>(0x0098BCFC);
    ctx.ecx = key;
    if (!has(0x0098BCFC, 0x0020334A)) {
        return restore();
    }
    ctx.eax = key;
    bool again = has(0x0098BD04, 0x00203368);
    if (!again) {
        ctx.ecx = title_global<uint32_t>(0x0098BD00);
        again = has(0x0098BD00, 0x00203382);
    }
    if (again) {
        CallAt_anim_script(frame, 0x0020338B, kEventDone, {});
        CallAt_anim_script(frame, 0x00203391, 0x00200450, {event});  // AnimScript_BuildEvent
    }
    // the parameter set: the anim as parameter 2, resolved into two choice lists
    at<uint32_t>(set, 4) = at<uint32_t>(event, 0x14);
    at<uint32_t>(out, 0) = 0;      // list 0 count
    at<uint32_t>(out, 0x104) = 0;  // list 1 count
    at<uint32_t>(out, 0x208) = 0;  // the best priority
    at<uint32_t>(set, 0) = 0x008376B8;
    CallAt_anim_script(frame, 0x002033C7, 0x00023690, {}, {{&X86Context::eax, set + 8}});  // ParamList_Init
    const uint32_t anim = at<uint32_t>(event, 0x0C);
    at<uint8_t>(set, 0x258) = 0;
    at<uint32_t>(set, 0x45C) = 0;
    CallAt_anim_script(frame, 0x002033E6, 0x001EED80, {name, anim, 0x7F}, {{&X86Context::ecx, anim}, {&X86Context::edx, name}});
    at<uint8_t>(name, 0x7F) = 0;
    CallAt_anim_script(frame, 0x00203406, 0x00024630, {2, name, 1}, {{&X86Context::eax, name}, {&X86Context::edx, set}});
    const uint32_t vtable = at<uint32_t>(set, 0);
    CallAt_anim_script(frame, 0x0020341F, at<uint32_t>(vtable, 4), {out}, {{&X86Context::ecx, set}, {&X86Context::edx, vtable}});
    kernel::W32(index, 0);
    if (at<int32_t>(out, 0) <= 0) {
        return restore();
    }
    ctx.eax = out + 0x108;
    kernel::W32(cursor, out + 0x108);  // list 1
    do {
        const uint32_t choice = at<uint32_t>(kernel::R32(cursor), 0);
        ctx.ecx = kernel::R32(cursor);
        ctx.edi = choice;
        ctx.ebx = 1;
        const uint32_t p = CallAt_anim_script(frame, 0x00203450, kGetValue, {});
        const uint32_t anim_name = p ? at<uint32_t>(p, 0) : 0;
        ctx.ebp = anim_name;
        ctx.edx = anim_name;
        const uint32_t hash = CallAt_anim_script(frame, 0x00203461, kHash, {});
        // the map's entries (+0x10, up to the end at +0x14), each tested only while it has a next one
        const uint32_t end = kernel::R32(map_slot) + 0x14;
        uint32_t node = at<uint32_t>(kernel::R32(map_slot), 0x10);
        uint32_t next = node ? at<uint32_t>(node, 0) : 0;
        ctx.esi = end;
        bool found = false;
        if (node != end && next != 0) {
            for (;;) {
                if (at<uint32_t>(node, 8) == hash) {
                    found = true;
                    break;
                }
                node = next;
                next = at<uint32_t>(next, 0);
                if (next == 0) break;
            }
        }
        ctx.ecx = next;
        ctx.edx = node;
        if (found) {
            ctx.ebx = 0;
            const uint32_t q = CallAt_anim_script(frame, 0x0020349E, kGetValue, {});
            const uint32_t target = q ? at<uint32_t>(q, 0) : 0;
            CallAt_anim_script(frame, 0x002034B2, kStrCtor, {target}, {{&X86Context::eax, target}, {&X86Context::ecx, str}});
            const uint32_t field = title_global<uint32_t>(0x0098A4D4);
            const uint32_t who = CallAt_anim_script(frame, 0x002034D0, Import(0x84), {str, field, 0, 0, 0},
                                        {{&X86Context::eax, str},
                                         {&X86Context::ecx, title_global<uint32_t>(0x0095F49C)},
                                         {&X86Context::edx, field}});
            ctx.esi = who;
            CallAt_anim_script(frame, 0x002034DE, kStrRelease, {}, {{&X86Context::ecx, str}});
            uint32_t waiter = CallAt_anim_script(frame, 0x002034E5, 0x00042C10, {0x20});
            if (waiter != 0) {
                waiter = CallAt_anim_script(frame, 0x002034F6, 0x002028A0, {who},
                                {{&X86Context::ecx, anim_name}, {&X86Context::edi, waiter}});
            }
            at<uint32_t>(waiter, 0) = 0x008FEBA8;
            const uint32_t tail = title_global<uint32_t>(0x008FEBAC);
            at<uint32_t>(waiter, 4) = tail;
            at<uint32_t>(tail, 0) = waiter;
            title_global<uint32_t>(0x008FEBAC) = waiter;
            title_global<uint32_t>(0x008FEBA0) = title_global<uint32_t>(0x008FEBA0) + 1;
            ctx.eax = waiter;
            ctx.ecx = tail;
            ctx.edx = tail;
        }
        const uint32_t i = kernel::R32(index) + 1;
        const uint32_t c = kernel::R32(cursor) + 4;
        const uint32_t count = at<uint32_t>(out, 0);
        kernel::W32(index, i);
        kernel::W32(cursor, c);
        ctx.eax = i;
        ctx.edx = c;
        ctx.ecx = count;
        if (int32_t(i) >= int32_t(count)) break;
    } while (true);
    restore();
}
}  // namespace

// the event in eax
DECOMP_FUNC(00203280) {
    decomp::AnimScript_StartEvent(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// ---- from cg_com_small3.cpp ----
// Small client game, view, rumble, cvar, string and common helpers, decompiled from drafts of tools/decomp/draft.py and checked against the original with made-up cases
// (tools/decomp/tests/cg_com_small3.h).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx, the SSE registers and the guest stack as
// the game leaves them, pushes land where the game's do, and calls are made at the game's stack depth with its
// return addresses. Each function ends with the game's own ret (or its jump into the next function, which returns
// to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Scr_LinkEntityWaitList (002980F0): (list in EAX, entity in ECX): a new entity wait list for the entity, appended
// to the global list; returns it.
void Scr_LinkEntityWaitList(X86Context& c) {
    W32(c.eax, 0x0u);
    W32(c.eax + 0x4u, 0x0u);
    c.edx = R32(c.ecx + 0x224u);
    W32(c.eax + 0x8u, c.edx);
    W32(c.eax + 0x14u, 0x0u);
    W32(c.eax + 0xCu, 0x0u);
    c.ecx = c.eax + 0x14u;
    W32(c.eax + 0x10u, c.ecx);
    c.edx = c.eax + 0x10u;
    W32(c.eax + 0x18u, c.edx);
    W32(c.eax + 0x24u, 0x0u);
    W32(c.eax + 0x1Cu, 0x0u);
    c.ecx = c.eax + 0x24u;
    W32(c.eax + 0x20u, c.ecx);
    c.edx = c.eax + 0x20u;
    W32(c.eax + 0x28u, c.edx);
    W32(c.eax, 0x8DDA90u);
    c.ecx = R32(0x8DDA94u);
    W32(c.eax + 0x4u, c.ecx);
    c.edx = R32(0x8DDA94u);
    W32(c.edx, c.eax);
    c.ecx = R32(0x8DDA88u);
    c.ecx = c.ecx + 1u;
    W32(0x8DDA94u, c.eax);
    W32(0x8DDA88u, c.ecx);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002980F0) { decomp::Scr_LinkEntityWaitList(ctx); }

// ---- from eng_small.cpp ----
// Small engine functions: the renderer's (ngl) materials, textures, fonts, vertex buffers and render lists, the
// animation library's (NAL) small methods, memory pools, and other helpers of the engine below the game.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (ifs and loops where it jumps).
namespace decomp {
namespace {
using namespace regs;

// Scr_NotifyWithString: a notify of an entity (ebx) with a string argument: the parameter object (vtable 0x7f963c) queued on the notify list 0x8dd200 and the entity's notify sent (0x2b6de0) when it has a script object (ret 8)
void Scr_NotifyWithString(X86Context& c) {
    uint32_t flags_a = 0;
    c.ecx = R32(0x95F56Cu);  // 00022DF0 mov ecx, [0x0095F56C]
    Push(c, c.esi);  // 00022DF6 push esi
    Push(c, 0x0u);  // 00022DF7 push 0x00
    Push(c, 0x14u);  // 00022DF9 push 0x14
    CallAt(c, 0x00044850, 0x00022E00);  // 00022DFB call 0x00044850
    c.esi = c.eax;  // 00022E00 mov esi, eax
    // test esi, esi
    if (c.esi != 0) {  // 00022E04 jz 0x00022E64
        c.ecx = R32(0x95F574u);  // 00022E06 mov ecx, [0x0095F574]
        Push(c, c.edi);  // 00022E0C push edi
        Push(c, 0x0u);  // 00022E0D push 0x00
        Push(c, 0x10u);  // 00022E0F push 0x10
        CallAt(c, 0x00044850, 0x00022E16);  // 00022E11 call 0x00044850
        c.edi = c.eax;  // 00022E16 mov edi, eax
        // test edi, edi
        if (c.edi != 0) {  // 00022E1A jz 0x00022E3F
            c.eax = R32(c.esp + 0x10u);  // 00022E1C mov eax, [esp+0x10]
            W32(c.edi + 0x4u, 0x0u);  // 00022E20 mov dword ptr [edi+0x04], 0x00
            W32(c.edi + 0x8u, 0x0u);  // 00022E27 mov dword ptr [edi+0x08], 0x00
            Push(c, c.eax);  // 00022E2E push eax
            c.ecx = c.edi + 0xCu;  // 00022E2F lea ecx, [edi+0x0C]
            W32(c.edi, 0x7F963Cu);  // 00022E32 mov dword ptr [edi], 0x7F963C
            CallAt(c, 0x0011D5E0, 0x00022E3D);  // 00022E38 call 0x0011D5E0
        } else {
            c.edi = 0u;  // 00022E3F xor edi, edi
        }
        c.eax = R32(c.ebx + 0x224u);  // 00022E41 mov eax, [ebx+0x224]
        c.ecx = R32(c.esp + 0xCu);  // 00022E47 mov ecx, [esp+0x0C]
        W32(c.esi + 0x10u, c.edi);  // 00022E4B mov [esi+0x10], edi
        W32(c.esi, 0x0u);  // 00022E4E mov dword ptr [esi], 0x00
        W32(c.esi + 0x4u, 0x0u);  // 00022E54 mov dword ptr [esi+0x04], 0x00
        W32(c.esi + 0x8u, c.ecx);  // 00022E5B mov [esi+0x08], ecx
        W32(c.esi + 0xCu, c.eax);  // 00022E5E mov [esi+0x0C], eax
        c.edi = Pop(c);  // 00022E61 pop edi
    } else {
        c.esi = 0u;  // 00022E64 xor esi, esi
    }
    W32(c.esi, 0x8DD200u);  // 00022E66 mov dword ptr [esi], 0x8DD200
    c.eax = R32(0x8DD204u);  // 00022E6C mov eax, [0x008DD204]
    W32(c.esi + 0x4u, c.eax);  // 00022E71 mov [esi+0x04], eax
    W32(c.eax, c.esi);  // 00022E74 mov [eax], esi
    c.ecx = R32(0x8DD1F8u);  // 00022E76 mov ecx, [0x008DD1F8]
    c.ecx = c.ecx + 1u;  // 00022E7C inc ecx
    W32(0x8DD204u, c.esi);  // 00022E7D mov [0x008DD204], esi
    W32(0x8DD1F8u, c.ecx);  // 00022E83 mov [0x008DD1F8], ecx
    c.ecx = R32(c.ebx + 0x234u);  // 00022E89 mov ecx, [ebx+0x234]
    flags_a = c.ecx;  // 00022E8F test ecx, ecx
    c.esi = Pop(c);  // 00022E91 pop esi
    if (flags_a != 0) {  // 00022E92 jz 0x00022EA1
        c.edx = R32(c.esp + 0x4u);  // 00022E94 mov edx, [esp+0x04]
        Push(c, 0x0u);  // 00022E98 push 0x00
        Push(c, c.edx);  // 00022E9A push edx
        Push(c, c.ebx);  // 00022E9B push ebx
        CallAt(c, 0x002B6DE0, 0x00022EA1);  // 00022E9C call 0x002B6DE0
    }
    return Ret(c, 0x8);  // 00022EA1 ret 0x08
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(00022DF0) { Scr_NotifyWithString(ctx); }

// ---- from eng_small4.cpp ----
// Small stream, zone, FX/sound component, network, path node, entity and client helpers in 0x270000-0x2F3FFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small4.h) and in play.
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

// Scr_ClearStringSets (002C5AC0): (EBX object): its string map emptied, and with a zero argument its string arrays
// freed and its string sets reset (in: EBX)
void Scr_ClearStringSets(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.ebx + 0x7Cu);
    c.ecx = R32(c.eax + 0x4u);
    Push(c, c.ebp);
    Push(c, c.esi);
    c.esi = c.ebx + 0x78u;
    Push(c, c.ecx);
    c.ecx = c.esi;
    CallAt(c, 0x000200D0, 0x002C5AD3);
    c.eax = R32(c.esi + 0x4u);
    W32(c.eax + 0x4u, c.eax);
    c.eax = R32(c.esi + 0x4u);
    c.ebp = 0u;
    W32(c.esi + 0x8u, c.ebp);
    W32(c.eax, c.eax);
    ua = R32(c.esp + 0xCu); ub = c.ebp;
    c.esi = R32(c.esi + 0x4u);
    W32(c.esi + 0x8u, c.esi);
    if (ua == ub) {
        c.eax = R32(c.ebx + 0x8Cu);
        if (c.eax != c.ebp) {
            c.edx = R32(c.esp + 0xCu);
            Push(c, c.edi);
            c.edi = R32(c.ebx + 0x90u);
            Push(c, c.edx);
            CallAt(c, 0x00023510, 0x002C5B0A);
            c.eax = R32(c.ebx + 0x8Cu);
            Push(c, c.eax);
            CallAt(c, 0x000428D0, 0x002C5B16);
            c.esp = c.esp + 0x8u;
            c.edi = Pop(c);
        }
        W32(c.ebx + 0x8Cu, c.ebp);
        W32(c.ebx + 0x90u, c.ebp);
        W32(c.ebx + 0x94u, c.ebp);
        c.ecx = R32(c.ebx + 0x9Cu);
        c.edx = R32(c.ecx + 0x4u);
        c.esi = c.ebx + 0x98u;
        Push(c, c.edx);
        c.ecx = c.esi;
        CallAt(c, 0x00020610, 0x002C5B43);
        c.eax = R32(c.esi + 0x4u);
        W32(c.eax + 0x4u, c.eax);
        c.eax = R32(c.esi + 0x4u);
        W32(c.esi + 0x8u, c.ebp);
        W32(c.eax, c.eax);
        c.esi = R32(c.esi + 0x4u);
        W32(c.esi + 0x8u, c.esi);
    }
    Push(c, c.ebp);
    Push(c, 0x82DFEBu);
    c.ecx = c.ebx + 0x4u;
    W32(c.ebx, c.ebp);
    CallAt(c, 0x00015920, 0x002C5B67);
    Push(c, c.ebp);
    Push(c, 0x82DFEBu);
    c.ecx = c.ebx + 0x20u;
    CallAt(c, 0x00015920, 0x002C5B75);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c, 0x4);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002C5AC0) { decomp::Scr_ClearStringSets(ctx); }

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

// Scr_GetEntityByHandle (002B6C20): the entity of handle (argument: number in the low 12 bits, serial above) in the
// 512-slot table 0x962860, 0 when stale (ret 4)
void Scr_GetEntityByHandle(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);
    c.ecx = c.edx;
    c.ecx = c.ecx & 0xFFFu;
    c.eax = 0u;
    if (int32_t(c.ecx) >= int32_t(0x200u)) goto loc_002B6C4D;
    Push(c, c.esi);
    c.esi = R32(c.ecx * 8 + 0x962864u);
    c.edx = c.edx >> 12u;
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);
    if (ua != ub) goto loc_002B6C4D;
    c.eax = R32(c.ecx * 8 + 0x962860u);
loc_002B6C4D:
    return Ret(c, 0x4);
}

// Scr_GetEntityByHandle2 (002B6C50): the same (a second copy) (ret 4)
void Scr_GetEntityByHandle2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);
    c.ecx = c.edx;
    c.ecx = c.ecx & 0xFFFu;
    c.eax = 0u;
    if (int32_t(c.ecx) >= int32_t(0x200u)) goto loc_002B6C7D;
    Push(c, c.esi);
    c.esi = R32(c.ecx * 8 + 0x962864u);
    c.edx = c.edx >> 12u;
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);
    if (ua != ub) goto loc_002B6C7D;
    c.eax = R32(c.ecx * 8 + 0x962860u);
loc_002B6C7D:
    return Ret(c, 0x4);
}

// Scr_FreeTempString (002B80D0): the script string at 0x965CE8 released when it is set and not empty
void Scr_FreeTempString(X86Context& c) {
    c.eax = R32(0x965CE8u);
    if (c.eax == 0) goto loc_002B80ED;
    c.eax = c.eax + 0x6u;
    if (c.eax == 0) goto loc_002B80ED;
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002B80ED;
    c.ecx = 0x965CE8u;
    return Jump(c, 0x0011D660);
loc_002B80ED:
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002B6C20) { decomp::Scr_GetEntityByHandle(ctx); }
DECOMP_FUNC(002B6C50) { decomp::Scr_GetEntityByHandle2(ctx); }
DECOMP_FUNC(002B80D0) { decomp::Scr_FreeTempString(ctx); }

// ---- from g_loop_small4.cpp ----
// Small actor, ragdoll, renderer, game entity, path node, localisation and module helpers with loops or calls through tables in 0x200000-0x2F3FFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_loop_small4.h) and in play.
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

// VM_Call (002A84E0): a call into the game module through its entry point with up to the arguments given (in: EDX)
void VM_Call(X86Context& c) {
    c.esp = c.esp - 0x40u;
    Push(c, c.esi);
    c.esi = R32(0x95F514u);
    Push(c, c.edi);
    W32(0x95F514u, c.edx);
    c.eax = 0u;
    c.ecx = c.esp + 0x4Cu;
    goto loc_002A8500;
loc_002A8500:
    c.edi = R32(c.ecx + 0x4u);
    c.ecx = c.ecx + 0x4u;
    W32(c.esp + c.eax * 4 + 0x8u, c.edi);
    c.eax = c.eax + 1u;
    if (c.eax < 0x10u) goto loc_002A8500;
    c.eax = R32(c.esp + 0x44u);
    c.ecx = R32(c.esp + 0x40u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x40u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x40u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x40u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x40u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x40u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x40u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x40u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x40u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x40u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x40u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x40u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x40u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x40u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x40u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x88u);
    Push(c, c.ecx);
    Push(c, c.eax);
    CallAt(c, R32(c.edx + 0x88u), 0x002A856E);
    c.esp = c.esp + 0x44u;
    c.edi = Pop(c);
    W32(0x95F514u, c.esi);
    c.esi = Pop(c);
    c.esp = c.esp + 0x40u;
    return Ret(c);
}

// VM_DllSyscall (002A8580): a system call from the game module through the syscall pointer
void VM_DllSyscall(X86Context& c) {
    c.ecx = R32(0x95F514u);
    c.eax = c.esp + 0x4u;
    Push(c, c.eax);
    CallAt(c, R32(c.ecx), 0x002A858D);
    c.esp = c.esp + 0x4u;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002A84E0) { decomp::VM_Call(ctx); }
DECOMP_FUNC(002A8580) { decomp::VM_DllSyscall(ctx); }

// ---- from g_misc_lists.cpp ----
// Small game-side helpers: a node list purged of its finished nodes, an entity's physics body let go, the player's
// view state copied out, a value taken out of an entity list, the corpse queue resized to its cvar, an object
// registered and cleared, a box query that keeps the items of one list that overlap a box.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx (and the SSE registers) as the game leaves
// them, and calls are made at the game's stack depth.
namespace decomp {
namespace {

// a call into recompiled code from the game's esp: every register as the game has it and left as the callee leaves
// it; the arguments pushed are taken off again (cdecl and callee-popped alike). `ret` is the return address pushed:
// the game's own where the port's code reads it (calls return through the host stack either way)
uint32_t Raw(uint32_t fn, std::initializer_list<uint32_t> args, uint32_t ret = 0xFFFFFFF0u) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, ret);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
    return c.eax;
}

uint32_t R32_g_misc_lists(uint32_t a) { return kernel::R32(a); }
void W32_g_misc_lists(uint32_t a, uint32_t v) { kernel::W32(a, v); }
}  // namespace

// NodeList_Purge (ebx the list: a count +0, the first node +4, the end node +8): each node (next +0, previous +4) with
// its done flag (+0x10) is unlinked and counted off; the others are updated by 0x203280 (eax the node). The walk
// stops at the node before the last
void NodeList_Purge(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi, edi0 = c.edi;
    c.esp = esp0 - 0x10;
    c.edi = R32_g_misc_lists(c.ebx + 4);
    c.esi = c.edi != 0 ? R32_g_misc_lists(c.edi) : 0;
    c.eax = c.ebx + 8;
    if (c.edi != c.eax && c.esi != 0) {
        do {
            c.eax = c.edi;
            c.ecx = c.esi;
            if (c.esi != 0) {
                c.edi = c.esi;
                c.esi = R32_g_misc_lists(c.esi);
            }
            W32_g_misc_lists(esp0 - 4, c.ecx);
            c.ecx = (c.ecx & 0xFFFFFF00u) | kernel::G<uint8_t>(c.eax + 0x10);
            if ((c.ecx & 0xFF) != 0) {
                c.ecx = R32_g_misc_lists(c.eax);
                c.edx = R32_g_misc_lists(c.eax + 4);
                W32_g_misc_lists(c.ecx + 4, c.edx);
                c.ecx = R32_g_misc_lists(c.eax + 4);
                c.edx = R32_g_misc_lists(c.eax);
                W32_g_misc_lists(c.ecx, c.edx);
                W32_g_misc_lists(c.ebx, R32_g_misc_lists(c.ebx) - 1);
            } else {
                Raw(0x00203280, {});
            }
        } while (c.esi != 0);
    }
    c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 4;
}
}  // namespace

// ebx the list
DECOMP_FUNC(002040A0) { decomp::NodeList_Purge(ctx); }

// ---- from g_scr_runtime.cpp ----
// The game's side of the script runtime: name hashes through the script interface, the script threads' handles,
// script memory (the small-block heap 0x0095f4a4 and the large heap 0x0095f4a0), the queued notifies without a
// handler and the team names.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kHashKeyNoCase = 0x009229E4;  // the script interface's HashKeyNoCase(name) slot
constexpr uint32_t kEndOn = 0x00922188;          // the script interface's Scr_EndOn slot
constexpr uint32_t kCurrentThread = 0x008DDA2C;  // the script thread running, 0 when none
constexpr uint32_t kThreadSlots = 0x008DD228;    // {thread, generation} for each of the 0x100 thread handles
constexpr uint32_t kHandleSlots = 0x0097A968;    // {entity, generation} for each of the 0x540 entity handles
constexpr uint32_t kSmallHeap = 0x0095F4A4;      // script memory: the small-block heap
constexpr uint32_t kLargeHeap = 0x0095F4A0;      // and the large one
constexpr uint32_t kHeapAlloc = 0x00044850;      // small-block heap Alloc(ecx heap, size, 0)
constexpr uint32_t kNotifyPool = 0x0095F56C;     // the heap of the queued notifies (0x14 bytes each)
constexpr uint32_t kValuePool = 0x0095F574;      // the heap of their values (0x10 bytes each)
constexpr uint32_t kNotifyList = 0x008DD200;     // the queued notifies' list head; its last at 0x008dd204
constexpr uint32_t kNotifyCount = 0x008DD1F8;

// a word pushed on the guest stack (the game's push), kept until the scope ends
class Pushed {
public:
    explicit Pushed(uint32_t value) {
        t_ctx->esp -= 4;
        title_global<uint32_t>(t_ctx->esp) = value;
    }
    ~Pushed() { t_ctx->esp += 4; }
    Pushed(const Pushed&) = delete;
    Pushed& operator=(const Pushed&) = delete;
};

uint32_t Hash(uint32_t name) { return Call(title_global<uint32_t>(kHashKeyNoCase), {name}); }

// a method of a game heap object (thiscall)
uint32_t Method(uint32_t fn, uint32_t self, std::initializer_list<uint32_t> args) {
    return CallReg(&X86Context::ecx, self, fn, args);
}

// a notify record (0x14 bytes: {next, prev, notify, entity number, value}) from its heap, or 0
uint32_t NewNotify(uint32_t notify, uint32_t number, uint32_t value) {
    const uint32_t record = Method(kHeapAlloc, title_global<uint32_t>(kNotifyPool), {0x14, 0});
    if (record != 0) {
        at<uint32_t>(record, 0) = 0;
        at<uint32_t>(record, 4) = 0;
        at<uint32_t>(record, 8) = notify;
        at<uint32_t>(record, 0x0C) = number;
        at<uint32_t>(record, 0x10) = value;
    }
    return record;
}

// a record at the end of the queued notifies (a 0 record is linked as the game does); returns the new count
uint32_t LinkNotify(uint32_t record) {
    at<uint32_t>(record, 0) = kNotifyList;
    const uint32_t last = title_global<uint32_t>(kNotifyList + 4);
    at<uint32_t>(record, 4) = last;
    at<uint32_t>(last, 0) = record;
    const uint32_t count = title_global<uint32_t>(kNotifyCount) + 1;
    title_global<uint32_t>(kNotifyList + 4) = record;
    title_global<uint32_t>(kNotifyCount) = count;
    return count;
}

// the handlers of the entity's script object (+0x234) for the notify, when it has one (0x002b6de0, ecx the object);
// returns its result, or `none` without one
uint32_t RunHandlers(uint32_t ent, uint32_t notify, uint32_t value, uint32_t none = 0) {
    const uint32_t object = at<uint32_t>(ent, 0x234);
    if (object != 0) return Method(0x002B6DE0, object, {ent, notify, value});
    return none;
}

// the thread (or 0) a thread handle names: its slot in the low 8 bits and that slot's generation above
uint32_t HandleThread(uint32_t handle) {
    const uint32_t slot = handle & 0xFF;
    if ((handle >> 8) != title_global<uint32_t>(kThreadSlots + 4 + slot * 8)) return 0;
    return title_global<uint32_t>(kThreadSlots + slot * 8);
}
}  // namespace

// *out = the key hash of name; returns out
uint32_t Scr_HashName(uint32_t out, uint32_t name) {
    const uint32_t hash = Hash(name);
    at<uint32_t>(out, 0) = hash;
    return out;
}

// *out = the key hash of a script string's text ({rep}, its text at rep + 6; a null rep hashes no name); returns out
uint32_t Scr_HashScriptString(uint32_t out, uint32_t string) {
    const uint32_t rep = at<uint32_t>(string, 0);
    const uint32_t hash = Hash(rep != 0 ? rep + 6 : 0);
    at<uint32_t>(out, 0) = hash;
    return out;
}

// count pointers of script memory (4-aligned), each zeroed
uint32_t Scr_AllocPtrArray(uint32_t count) {
    const uint32_t size = count << 2;
    const uint32_t array = Call(0x002FB3D0, {size, 4});
    const uint32_t end = array + size;
    for (uint32_t p = array; p != end; p += 4) {
        if (p != 0) at<uint32_t>(p, 0) = 0;
    }
    return array;
}

// whether a script thread is running: in al, eax's upper bits those of the running thread
uint32_t Scr_InThread() {
    const uint32_t thread = title_global<uint32_t>(kCurrentThread);
    return (thread & 0xFFFFFF00u) | (thread != 0 ? 1 : 0);
}

// whether the handle names a live thread
bool Scr_ThreadHandleIsValid(uint32_t handle) { return HandleThread(handle) != 0; }

// whether the handle names a live entity
bool Scr_EntityHandleIsValid(uint32_t handle) {
    const uint32_t slot = handle & 0xFFF;
    if (int32_t(slot) >= 0x540) return false;
    if ((handle >> 12) != title_global<uint32_t>(kHandleSlots + 4 + slot * 8)) return false;
    return title_global<uint32_t>(kHandleSlots + slot * 8) != 0;
}

// flags the live thread a handle names (+0x10) to end: 8, 0x40 and 4
void Scr_TerminateThread(uint32_t handle) {
    const uint32_t thread = HandleThread(handle);
    if (thread == 0) return;
    at<uint32_t>(thread, 0x10) |= 0x08;
    at<uint32_t>(thread, 0x10) |= 0x40;
    at<uint32_t>(thread, 0x10) |= 0x04;
}

// script memory: the small-block heap for sizes up to its largest block size (its last of +0x24 sizes, words at
// +0x28), else (or when it is full) the large heap with the alignment; an int3 when that fails too
uint32_t Scr_Alloc(uint32_t size, uint32_t align) {
    const uint32_t heap = title_global<uint32_t>(kSmallHeap);
    const int32_t last = int32_t(at<uint32_t>(heap, 0x24) - 1);
    const uint32_t index = last <= 0 ? 0 : uint32_t(last);
    const uint32_t largest = uint32_t(int32_t(at<int16_t>(heap, 0x28 + index * 2)));
    if (size <= largest) {
        const uint32_t block = Method(kHeapAlloc, heap, {size, 0});
        if (block != 0) return block;
    }
    const uint32_t block = Method(0x00042DE0, title_global<uint32_t>(kLargeHeap), {size, align});
    if (block == 0) x86_trap(*t_ctx, 0x002FB413, "int3");
    return block;
}

// frees script memory to the heap that owns it (the small-block heap's Owns, 0x00044960)
uint32_t Scr_Free(uint32_t block) {
    if (Method(0x00044960, title_global<uint32_t>(kSmallHeap), {block}) & 0xFF)
        return Method(0x00044910, title_global<uint32_t>(kSmallHeap), {block});
    return Method(0x00042E30, title_global<uint32_t>(kLargeHeap), {block});
}

// queues a notify {next, prev, a1 at +0xc, a2 at +8, a value {kind, 0, 0, a3}} at the end of the list, no handler
// run; returns the new count (a failed allocation leaves a 0 as the game does)
uint32_t Scr_QueueNotifyValue(uint32_t kind, uint32_t a1, uint32_t a2, uint32_t a3) {
    uint32_t record = Method(kHeapAlloc, title_global<uint32_t>(kNotifyPool), {0x14, 0});
    if (record != 0) {
        uint32_t value = Method(kHeapAlloc, title_global<uint32_t>(kValuePool), {0x10, 0});
        if (value != 0) {
            at<uint32_t>(value, 4) = 0;
            at<uint32_t>(value, 8) = 0;
            at<uint32_t>(value, 0) = kind;
            at<uint32_t>(value, 0x0C) = a3;
        }
        at<uint32_t>(record, 0) = 0;
        at<uint32_t>(record, 4) = 0;
        at<uint32_t>(record, 8) = a2;
        at<uint32_t>(record, 0x0C) = a1;
        at<uint32_t>(record, 0x10) = value;
    }
    return LinkNotify(record);
}

// Scr_Notify: queues the notify for the entity (its number +0x224, no value) and runs its script object's handlers.
// eax the handlers' result, or the record (0 when its allocation failed) without them
uint32_t Scr_Notify(uint32_t ent, uint32_t notify) {
    const uint32_t record = NewNotify(notify, at<uint32_t>(ent, 0x224), 0);
    LinkNotify(record);
    return RunHandlers(ent, notify, 0, record);
}

// sends the entity's pending sound-done notify (+0x3c4, Scr_Notify) and makes notify the pending one (+0x3c8 cleared)
void G_SetSoundDoneNotify(uint32_t ent, uint32_t notify) {
    X86Context& ctx = *t_ctx;
    Pushed esi(ctx.esi);
    Pushed edi(ctx.edi);
    if (ent != 0 && at<uint32_t>(ent, 0x3C4) != 0) {
        CallReg(&X86Context::esi, ent, 0x002B75C0, {at<uint32_t>(ent, 0x3C4)});
        at<uint32_t>(ent, 0x3C4) = 0;
        at<uint32_t>(ent, 0x3C8) = 0;
    }
    at<uint32_t>(ent, 0x3C8) = 0;
    at<uint32_t>(ent, 0x3C4) = notify;
}

// Scr_Notify by entity handle: the record keeps the handle; the handlers run when the handle names a live entity.
// eax as the game leaves it: the slot, the entity or the handlers' result
uint32_t Scr_QueueNotify(uint32_t handle, uint32_t notify) {
    const uint32_t record = Method(kHeapAlloc, title_global<uint32_t>(kNotifyPool), {0x14, 0});
    if (record != 0) {
        at<uint32_t>(record, 0) = 0;
        at<uint32_t>(record, 4) = 0;
        at<uint32_t>(record, 8) = notify;
        at<uint32_t>(record, 0x0C) = handle;
        at<uint32_t>(record, 0x10) = 0;
    }
    at<uint32_t>(record, 0) = kNotifyList;
    const uint32_t last = title_global<uint32_t>(kNotifyList + 4);
    at<uint32_t>(record, 4) = last;
    at<uint32_t>(last, 0) = record;
    title_global<uint32_t>(kNotifyList + 4) = record;
    title_global<uint32_t>(kNotifyCount) += 1;
    const uint32_t slot = handle & 0xFFF;
    if (int32_t(slot) >= 0x540 || (handle >> 12) != title_global<uint32_t>(kHandleSlots + 4 + slot * 8)) return slot;
    const uint32_t ent = title_global<uint32_t>(kHandleSlots + slot * 8);
    if (ent == 0) return ent;
    return RunHandlers(ent, notify, 0, ent);
}

// the running thread's handle (+0x14), given one from the handle pool (0x000147e0, eax the pool, ebx the slot it
// fills) on first use; 0 when no thread runs. The pool call gets the game's frame.
uint32_t Scr_GetCurrentThreadHandle() {
    X86Context& ctx = *t_ctx;
    const uint32_t thread = title_global<uint32_t>(kCurrentThread);
    if (thread == 0) return 0;
    if (at<uint32_t>(thread, 0x14) == 0) {
        const uint32_t entry = ctx.esp;
        ctx.esp -= 4;
        title_global<uint32_t>(ctx.esp) = ctx.ecx;
        const uint32_t slot = ctx.esp;
        ctx.esp -= 4;
        title_global<uint32_t>(ctx.esp) = ctx.esi;
        ctx.esp -= 4;
        title_global<uint32_t>(ctx.esp) = ctx.ebx;
        const uint32_t handle = at<uint32_t>(CallRegs(0x000147E0, {{&X86Context::eax, 0x008DD208}, {&X86Context::ebx, slot}}, {}), 0);
        ctx.esp = entry;
        const uint32_t index = handle & 0xFF;
        title_global<uint32_t>(kThreadSlots + index * 8) = thread;
        at<uint32_t>(thread, 0x14) = handle;
    }
    return at<uint32_t>(thread, 0x14);
}

// the team mask of a team name (the script strings at 0x00984cd0, 0x00984cd4, 0x00984cd8 -> 2, 4, 8); anything else
// goes to the game's break (0x00042460) and gives 0
uint32_t Scr_TeamFromString(uint32_t name) {
    if (Call(0x0011D820, {name, 0x00984CD0}) & 0xFF) return 2;
    if (Call(0x0011D820, {name, 0x00984CD4}) & 0xFF) return 4;
    if (Call(0x0011D820, {name, 0x00984CD8}) & 0xFF) return 8;
    Call(0x00042460, {});
    return 0;
}
}  // namespace

// out and the name on the stack; out in eax
DECOMP_FUNC(0011D890) {
    ctx.eax = decomp::Scr_HashName(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// out and the script string on the stack; out in eax
DECOMP_FUNC(0011D8B0) {
    ctx.eax = decomp::Scr_HashScriptString(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// Scr_EndOnString: the name's hash in place of the name (the second argument), then the game's jump to Scr_EndOn
DECOMP_FUNC(0011D930) {
    const uint32_t hash = decomp::Call(decomp::title_global<uint32_t>(decomp::kHashKeyNoCase), {decomp::Arg(ctx, 1)});
    decomp::title_global<uint32_t>(ctx.esp + 8) = hash;
    ctx.eax = hash;
    x86_icall(ctx, mem::Base(), decomp::title_global<uint32_t>(decomp::kEndOn));
}

// the count and one more word on the stack (the function pops both); the array in eax
DECOMP_FUNC(0011F660) {
    ctx.eax = decomp::Scr_AllocPtrArray(decomp::Arg(ctx, 0));
    ctx.esp += 12;
}

DECOMP_FUNC(002F62B0) {
    ctx.eax = decomp::Scr_InThread();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002F6270) {
    ctx.eax = decomp::Scr_ThreadHandleIsValid(decomp::Arg(ctx, 0)) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002FAE90) {
    ctx.eax = decomp::Scr_EntityHandleIsValid(decomp::Arg(ctx, 0)) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002F6220) {
    decomp::Scr_TerminateThread(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the size and alignment on the stack; the block in eax
DECOMP_FUNC(002FB3D0) {
    ctx.eax = decomp::Scr_Alloc(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002F5E10) {
    ctx.eax = decomp::Scr_Free(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// Scr_QueueNotifyCallback26: a1, a2 and the value on the stack (kind 0x008317d8)
DECOMP_FUNC(002FBD70) {
    using decomp::Arg;
    ctx.eax = decomp::Scr_QueueNotifyValue(0x008317D8, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// Scr_QueueNotifyCallback29: the same with kind 0x008317ec
DECOMP_FUNC(002FBC40) {
    using decomp::Arg;
    ctx.eax = decomp::Scr_QueueNotifyValue(0x008317EC, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002FDBF0) {
    ctx.eax = decomp::Scr_GetCurrentThreadHandle();
    decomp::ReturnCdecl(ctx);
}

// the name (a script string) in esi; the mask in eax
DECOMP_FUNC(002F5250) {
    ctx.eax = decomp::Scr_TeamFromString(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the entity in esi, the notify on the stack (the function pops it)
DECOMP_FUNC(002B75C0) {
    ctx.eax = decomp::Scr_Notify(ctx.esi, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the entity in eax, the new notify in ebx
DECOMP_FUNC(002BE3E0) {
    decomp::G_SetSoundDoneNotify(ctx.eax, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the handle and the notify on the stack
DECOMP_FUNC(002FBE00) {
    ctx.eax = decomp::Scr_QueueNotify(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// ---- from game_small.cpp ----
// Small game functions: server set-up, entity script methods (look targets, turning, sounds, spawning), HUD
// elements, rumble, and front-end menus, dialogs and movie streams.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (ifs and loops where it jumps).
namespace decomp {
namespace {
using namespace regs;

// Crt_CallFree: the argument passed on to 0x1ef056
void Crt_CallFree(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002F5340 mov eax, [esp+0x04]
    Push(c, c.eax);  // 002F5344 push eax
    CallAt(c, 0x001EF056, 0x002F534A);  // 002F5345 call 0x001EF056
    c.esp = c.esp + 0x4u;  // 002F534A add esp, 0x04
    return Ret(c);  // 002F534D ret
}

// HudElem_SetupFromArgs: a HUD element's fields filled from the arguments (0x300f20) and updated (0x2d7fe0)
void HudElem_SetupFromArgs(X86Context& c) {
    Push(c, c.ebx);  // 00302740 push ebx
    Push(c, c.esi);  // 00302741 push esi
    Push(c, c.edi);  // 00302742 push edi
    c.ebx = R32(c.esp + 0x10u);  // 00302743 mov ebx, [esp+0x10]
    c.edi = c.eax;  // 00302747 mov edi, eax
    c.eax = c.edi + 0x3A0u;  // 00302749 lea eax, [edi+0x3A0]
    Push(c, c.eax);  // 0030274F push eax
    c.ecx = c.edi + 0x390u;  // 00302750 lea ecx, [edi+0x390]
    Push(c, c.ecx);  // 00302756 push ecx
    c.edx = c.edi + 0x310u;  // 00302757 lea edx, [edi+0x310]
    Push(c, c.edx);  // 0030275D push edx
    c.eax = c.edi + 0x388u;  // 0030275E lea eax, [edi+0x388]
    Push(c, c.eax);  // 00302764 push eax
    c.ecx = c.edi + 0x2F4u;  // 00302765 lea ecx, [edi+0x2F4]
    Push(c, c.ecx);  // 0030276B push ecx
    c.ecx = R32(c.esp + 0x30u);  // 0030276C mov ecx, [esp+0x30]
    c.edx = c.edi + 0x300u;  // 00302770 lea edx, [edi+0x300]
    Push(c, c.edx);  // 00302776 push edx
    c.edx = R32(c.esp + 0x30u);  // 00302777 mov edx, [esp+0x30]
    c.eax = c.edi + 0x150u;  // 0030277B lea eax, [edi+0x150]
    Push(c, c.eax);  // 00302781 push eax
    c.eax = R32(c.esp + 0x30u);  // 00302782 mov eax, [esp+0x30]
    Push(c, c.ecx);  // 00302786 push ecx
    Push(c, c.edx);  // 00302787 push edx
    Push(c, c.eax);  // 00302788 push eax
    c.esi = c.edi + 0x38u;  // 00302789 lea esi, [edi+0x38]
    CallAt(c, 0x00300F20, 0x00302791);  // 0030278C call 0x00300F20
    c.esp = c.esp + 0x28u;  // 00302791 add esp, 0x28
    CallAt(c, 0x002D7FE0, 0x00302799);  // 00302794 call 0x002D7FE0
    c.edi = Pop(c);  // 00302799 pop edi
    c.esi = Pop(c);  // 0030279A pop esi
    c.ebx = Pop(c);  // 0030279B pop ebx
    return Ret(c);  // 0030279C ret
}

// HudElem_StartFade: a HUD element's fade set up: start time, length (ms), the start and end colours, mode 5
void HudElem_StartFade(X86Context& c) {
    c.ecx = R32(0x98540Cu);  // 00302800 mov ecx, [0x0098540C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 00302806 mulss xmm0, [0x0083EB9C]
    W32(c.esi + 0x18u, c.ecx);  // 0030280E mov [esi+0x18], ecx
    Push(c, c.edi);  // 00302811 push edi
    c.edi = c.esi + 0x14u;  // 00302812 lea edi, [esi+0x14]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00302815 cvttss2si edx, xmm0
    W32(c.edi + 0x8u, c.edx);  // 00302819 mov [edi+0x08], edx
    c.edx = R32(c.esi + 0x140u);  // 0030281C mov edx, [esi+0x140]
    W32(c.edi + 0xCu, c.edx);  // 00302822 mov [edi+0x0C], edx
    c.edx = R32(c.esi + 0x144u);  // 00302825 mov edx, [esi+0x144]
    c.ecx = c.esi + 0x140u;  // 0030282B lea ecx, [esi+0x140]
    W32(c.edi + 0x10u, c.edx);  // 00302831 mov [edi+0x10], edx
    c.edx = R32(c.esi + 0x148u);  // 00302834 mov edx, [esi+0x148]
    W32(c.edi + 0x14u, c.edx);  // 0030283A mov [edi+0x14], edx
    c.edx = R32(c.eax);  // 0030283D mov edx, [eax]
    W32(c.edi + 0x18u, c.edx);  // 0030283F mov [edi+0x18], edx
    c.edx = R32(c.eax + 0x4u);  // 00302842 mov edx, [eax+0x04]
    W32(c.edi + 0x1Cu, c.edx);  // 00302845 mov [edi+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 00302848 mov eax, [eax+0x08]
    W32(c.edi + 0x20u, c.eax);  // 0030284B mov [edi+0x20], eax
    W32(c.edi, 0x5u);  // 0030284E mov dword ptr [edi], 0x05
    c.eax = R32(0x98540Cu);  // 00302854 mov eax, [0x0098540C]
    CallAt(c, 0x002D62C0, 0x0030285E);  // 00302859 call 0x002D62C0
    c.edi = c.esi;  // 0030285E mov edi, esi
    CallAt(c, 0x002D7FE0, 0x00302865);  // 00302860 call 0x002D7FE0
    c.edi = Pop(c);  // 00302865 pop edi
    return Ret(c);  // 00302866 ret
}

// UIText_ReplaceNewlines: the text's "\n" pairs replaced by a space and a line feed, the result assigned to edi
void UIText_ReplaceNewlines(X86Context& c) {
    Push(c, c.esi);  // 0030F4D0 push esi
    Push(c, 0x0u);  // 0030F4D1 push 0x00
    Push(c, 0x82D278u);  // 0030F4D3 push 0x82D278
    c.ecx = c.esp + 0x10u;  // 0030F4D8 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D6A0, 0x0030F4E1);  // 0030F4DC call 0x0011D6A0
    c.esi = c.eax;  // 0030F4E1 mov esi, eax
    // test esi, esi
    if (int32_t(c.esi) > 0) {  // 0030F4E5 jle 0x0030F51A
        do {
            Push(c, 0x20u);  // 0030F4E7 push 0x20
            Push(c, c.esi);  // 0030F4E9 push esi
            c.ecx = c.esp + 0x10u;  // 0030F4EA lea ecx, [esp+0x10]
            CallAt(c, 0x0011D7A0, 0x0030F4F3);  // 0030F4EE call 0x0011D7A0
            Push(c, 0xAu);  // 0030F4F3 push 0x0A
            c.eax = c.esi + 0x1u;  // 0030F4F5 lea eax, [esi+0x01]
            Push(c, c.eax);  // 0030F4F8 push eax
            c.ecx = c.esp + 0x10u;  // 0030F4F9 lea ecx, [esp+0x10]
            CallAt(c, 0x0011D7A0, 0x0030F502);  // 0030F4FD call 0x0011D7A0
            c.esi = c.esi + 0x2u;  // 0030F502 add esi, 0x02
            Push(c, c.esi);  // 0030F505 push esi
            Push(c, 0x82D278u);  // 0030F506 push 0x82D278
            c.ecx = c.esp + 0x10u;  // 0030F50B lea ecx, [esp+0x10]
            CallAt(c, 0x0011D6A0, 0x0030F514);  // 0030F50F call 0x0011D6A0
            c.esi = c.eax;  // 0030F514 mov esi, eax
            // test esi, esi
        } while (int32_t(c.esi) > 0);  // 0030F518 jnle 0x0030F4E7
    }
    c.ecx = c.esp + 0x8u;  // 0030F51A lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0030F51E push ecx
    c.ecx = c.edi;  // 0030F51F mov ecx, edi
    CallAt(c, 0x0011D5E0, 0x0030F526);  // 0030F521 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 0030F526 lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x0030F52F);  // 0030F52A call 0x0011D640
    c.eax = c.edi;  // 0030F52F mov eax, edi
    c.esi = Pop(c);  // 0030F531 pop esi
    return Ret(c);  // 0030F532 ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(002F5340) { Crt_CallFree(ctx); }
DECOMP_FUNC(00302740) { HudElem_SetupFromArgs(ctx); }
DECOMP_FUNC(00302800) { HudElem_StartFade(ctx); }
DECOMP_FUNC(0030F4D0) { UIText_ReplaceNewlines(ctx); }

// ---- from lahf_large.cpp ----
// Larger free functions with ucomiss/fucomip + lahf + test ah + jp compares: the script mover's trajectory setup,
// the effects system's view, the renderer's scene start, an effects draw, the subtitles, the anim parameter
// defaults and a script box test (a1).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's. x87 arithmetic is the game's own, at its precision (x87_prec), one operation a line.
namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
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

// ScriptMover_SetupMove: a script mover's trajectory (esi) for a move of the given time with accel and decel times: the current position from the old trajectory (BG_EvaluateTrajectory 0x2D62C0) when it moves, then a linear move (type 3) when the accel and decel times are both 0, else the move with acceleration worked out on the x87 from the distance and times (type 9, or 3), its speeds and times written to the pointers passed; start time level.time (0x98540C), duration the time times 1000 (0x83EB9C)
void ScriptMover_SetupMove(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.eax = R32(c.esi);  // 00300F20 mov eax, [esi]
    c.esp = c.esp - 0x24u;  // 00300F22 sub esp, 0x24
    ua = c.eax;
    Push(c, c.ebp);  // 00300F27 push ebp
    c.ebp = R32(c.esp + 0x38u);  // 00300F28 mov ebp, [esp+0x38]
    Push(c, c.edi);  // 00300F2C push edi
    if (ua != 0) {  // 00300F2D jz 0x00300F3D
        c.eax = R32(0x98540Cu);  // 00300F2F mov eax, [0x0098540C]
        c.ecx = c.ebp;  // 00300F34 mov ecx, ebp
        c.edi = c.esi;  // 00300F36 mov edi, esi
        CallAt(c, 0x002D62C0, 0x00300F3D);  // 00300F38 call 0x002D62C0
    }
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00300F3D movss xmm0, dword ptr [esp+0x34]
    c.xmm[1] = X86Xmm{};  // 00300F43 xorps xmm1, xmm1
    LoadSS(c, 2, R32(c.esp + 0x38u));  // 00300F46 movss xmm2, dword ptr [esp+0x38]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 00300F4F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00300FE7;  // 00300F53 jp 0x00300FE7
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[1].f[0]));  // 00300F5C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00300FE7;  // 00300F60 jp 0x00300FE7
    c.eax = R32(0x98540Cu);  // 00300F66 mov eax, [0x0098540C]
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00300F6B movss xmm0, dword ptr [esp+0x30]
    c.edx = R32(c.esp + 0x44u);  // 00300F71 mov edx, [esp+0x44]
    W32(c.esi + 0x4u, c.eax);  // 00300F75 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x48u);  // 00300F78 mov eax, [esp+0x48]
    c.xmm[2] = c.xmm[0];  // 00300F7C movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83EB9Cu);  // 00300F7F mulss xmm2, [0x0083EB9C]
    c.ecx = uint32_t(sse_cvtt(c.xmm[2].f[0]));  // 00300F87 cvttss2si ecx, xmm2
    W32(c.esi + 0x8u, c.ecx);  // 00300F8B mov [esi+0x08], ecx
    W32(c.edx, c.xmm[0].u[0]);  // 00300F8E movss [edx], xmm0
    W32(c.eax, c.xmm[1].u[0]);  // 00300F92 movss [eax], xmm1
    c.ecx = R32(c.ebp);  // 00300F96 mov ecx, [ebp]
    W32(c.esi + 0xCu, c.ecx);  // 00300F99 mov [esi+0x0C], ecx
    c.edx = R32(c.ebp + 0x4u);  // 00300F9C mov edx, [ebp+0x04]
    W32(c.esi + 0x10u, c.edx);  // 00300F9F mov [esi+0x10], edx
    c.eax = R32(c.ebp + 0x8u);  // 00300FA2 mov eax, [ebp+0x08]
    W32(c.esi + 0x14u, c.eax);  // 00300FA5 mov [esi+0x14], eax
    c.ecx = R32(c.ebx);  // 00300FA8 mov ecx, [ebx]
    W32(c.esi + 0x18u, c.ecx);  // 00300FAA mov [esi+0x18], ecx
    c.edx = R32(c.ebx + 0x4u);  // 00300FAD mov edx, [ebx+0x04]
    W32(c.esi + 0x1Cu, c.edx);  // 00300FB0 mov [esi+0x1C], edx
    c.eax = R32(c.ebx + 0x8u);  // 00300FB3 mov eax, [ebx+0x08]
    W32(c.esi + 0x20u, c.eax);  // 00300FB6 mov [esi+0x20], eax
    W32(c.esi, 0x3u);  // 00300FB9 mov dword ptr [esi], 0x03
    c.eax = R32(0x98540Cu);  // 00300FBF mov eax, [0x0098540C]
    c.ecx = c.ebp;  // 00300FC4 mov ecx, ebp
    c.edi = c.esi;  // 00300FC6 mov edi, esi
    CallAt(c, 0x002D62C0, 0x00300FCD);  // 00300FC8 call 0x002D62C0
    c.ecx = R32(0x98540Cu);  // 00300FCD mov ecx, [0x0098540C]
    c.eax = R32(c.esi + 0x8u);  // 00300FD3 mov eax, [esi+0x08]
    c.eax = c.eax + c.ecx;  // 00300FD6 add eax, ecx
    c.ecx = R32(c.esp + 0x54u);  // 00300FD8 mov ecx, [esp+0x54]
    CallAt(c, 0x002D62C0, 0x00300FE1);  // 00300FDC call 0x002D62C0
    c.edi = Pop(c);  // 00300FE1 pop edi
    c.ebp = Pop(c);  // 00300FE2 pop ebp
    c.esp = c.esp + 0x24u;  // 00300FE3 add esp, 0x24
    return Ret(c);  // 00300FE6 ret
loc_00300FE7:
    LoadSS(c, 3, R32(c.esp + 0x30u));  // 00300FE7 movss xmm3, dword ptr [esp+0x30]
    c.edx = R32(c.esp + 0x44u);  // 00300FED mov edx, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00300FF1 mov ecx, [esp+0x48]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 00300FF5 subss xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];  // 00300FF9 subss xmm3, xmm2
    W32(c.edx, c.xmm[3].u[0]);  // 00300FFD movss [edx], xmm3
    W32(c.ecx, c.xmm[2].u[0]);  // 00301001 movss [ecx], xmm2
    x87_push(c, double(F(c.ebx + 0x8u)));  // 00301005 fld [ebx+0x08]
    x87_push(c, double(F(c.ebx + 0x4u)));  // 00301008 fld [ebx+0x04]
    c.eax = R32(c.esp + 0x40u);  // 0030100B mov eax, [esp+0x40]
    x87_push(c, double(F(c.ebx)));  // 0030100F fld [ebx]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    { double v = ST(c, 0); x87_push(c, v); }  // 00301014 fld st0
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00301016 fmul st0, st1
    { double v = ST(c, 2); x87_push(c, v); }  // 00301018 fld st2
    { double s = ST(c, 3); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0030101A fmul st0, st3
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 0030101C faddp st1, st0
    { double v = ST(c, 3); x87_push(c, v); }  // 0030101E fld st3
    { double s = ST(c, 4); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00301020 fmul st0, st4
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 00301022 faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 00301024 fsqrt
    { ST(c, 3) = ST(c, 0); x87_pop(c); }  // 00301026 fstp st3
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00301028 fstp st0
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0030102A fstp st0
    FstpF(c, c.eax);  // 0030102C fstp [eax]
    SetHigh8(c.eax, LahfOf(fa, fb));  // 0030102E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00301032 jnp 0x00301098
        c.ecx = R32(0x98540Cu);  // 00301034 mov ecx, [0x0098540C]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 0030103A mulss xmm0, [0x0083EB9C]
        W32(c.esi + 0x4u, c.ecx);  // 00301042 mov [esi+0x04], ecx
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00301045 cvttss2si eax, xmm0
        W32(c.esi + 0x8u, c.eax);  // 00301049 mov [esi+0x08], eax
        c.edx = R32(c.ebp);  // 0030104C mov edx, [ebp]
        W32(c.esi + 0xCu, c.edx);  // 0030104F mov [esi+0x0C], edx
        c.ecx = R32(c.ebp + 0x4u);  // 00301052 mov ecx, [ebp+0x04]
        W32(c.esi + 0x10u, c.ecx);  // 00301055 mov [esi+0x10], ecx
        c.edx = R32(c.ebp + 0x8u);  // 00301058 mov edx, [ebp+0x08]
        W32(c.esi + 0x14u, c.edx);  // 0030105B mov [esi+0x14], edx
        c.ecx = R32(c.ebx);  // 0030105E mov ecx, [ebx]
        W32(c.esi + 0x18u, c.ecx);  // 00301060 mov [esi+0x18], ecx
        c.edx = R32(c.ebx + 0x4u);  // 00301063 mov edx, [ebx+0x04]
        W32(c.esi + 0x1Cu, c.edx);  // 00301066 mov [esi+0x1C], edx
        c.ecx = R32(c.ebx + 0x8u);  // 00301069 mov ecx, [ebx+0x08]
        W32(c.esi + 0x20u, c.ecx);  // 0030106C mov [esi+0x20], ecx
        c.ecx = R32(c.esp + 0x4Cu);  // 0030106F mov ecx, [esp+0x4C]
        W32(c.esi, 0x9u);  // 00301073 mov dword ptr [esi], 0x09
        c.edx = R32(0x98540Cu);  // 00301079 mov edx, [0x0098540C]
        c.eax = c.eax + c.edx;  // 0030107F add eax, edx
        c.edi = c.esi;  // 00301081 mov edi, esi
        CallAt(c, 0x002D62C0, 0x00301088);  // 00301083 call 0x002D62C0
        c.xmm[1] = X86Xmm{};  // 00301088 xorps xmm1, xmm1
        c.edi = R32(c.esp + 0x4Cu);  // 0030108B mov edi, [esp+0x4C]
        c.edx = R32(c.esp + 0x44u);  // 0030108F mov edx, [esp+0x44]
        goto loc_00301145;  // 00301093 jmp 0x00301145
    }
    c.eax = R32(c.ebp);  // 00301098 mov eax, [ebp]
    c.edi = R32(c.esp + 0x4Cu);  // 0030109B mov edi, [esp+0x4C]
    W32(c.edi, c.eax);  // 0030109F mov [edi], eax
    c.eax = R32(c.ebp + 0x4u);  // 003010A1 mov eax, [ebp+0x04]
    W32(c.edi + 0x4u, c.eax);  // 003010A4 mov [edi+0x04], eax
    c.eax = R32(c.ebp + 0x8u);  // 003010A7 mov eax, [ebp+0x08]
    W32(c.edi + 0x8u, c.eax);  // 003010AA mov [edi+0x08], eax
    LoadSS(c, 0, R32(c.edx));  // 003010AD movss xmm0, dword ptr [edx]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 003010B4 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 003010B8 jnp 0x00301101
        c.ecx = R32(0x98540Cu);  // 003010BA mov ecx, [0x0098540C]
        W32(c.esi + 0x4u, c.ecx);  // 003010C0 mov [esi+0x04], ecx
        LoadSS(c, 0, R32(c.edx));  // 003010C3 movss xmm0, dword ptr [edx]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 003010C7 mulss xmm0, [0x0083EB9C]
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 003010CF cvttss2si eax, xmm0
        W32(c.esi + 0x8u, c.eax);  // 003010D3 mov [esi+0x08], eax
        c.ecx = R32(c.ebp);  // 003010D6 mov ecx, [ebp]
        W32(c.esi + 0xCu, c.ecx);  // 003010D9 mov [esi+0x0C], ecx
        c.eax = R32(c.ebp + 0x4u);  // 003010DC mov eax, [ebp+0x04]
        W32(c.esi + 0x10u, c.eax);  // 003010DF mov [esi+0x10], eax
        c.ecx = R32(c.ebp + 0x8u);  // 003010E2 mov ecx, [ebp+0x08]
        W32(c.esi + 0x14u, c.ecx);  // 003010E5 mov [esi+0x14], ecx
        c.eax = R32(c.ebx);  // 003010E8 mov eax, [ebx]
        W32(c.esi + 0x18u, c.eax);  // 003010EA mov [esi+0x18], eax
        c.ecx = R32(c.ebx + 0x4u);  // 003010ED mov ecx, [ebx+0x04]
        W32(c.esi + 0x1Cu, c.ecx);  // 003010F0 mov [esi+0x1C], ecx
        c.eax = R32(c.ebx + 0x8u);  // 003010F3 mov eax, [ebx+0x08]
        W32(c.esi + 0x20u, c.eax);  // 003010F6 mov [esi+0x20], eax
        W32(c.esi, 0x3u);  // 003010F9 mov dword ptr [esi], 0x03
        goto loc_00301145;  // 003010FF jmp 0x00301145
    }
    c.eax = R32(0x98540Cu);  // 00301101 mov eax, [0x0098540C]
    W32(c.esi + 0x4u, c.eax);  // 00301106 mov [esi+0x04], eax
    LoadSS(c, 0, R32(c.ecx));  // 00301109 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 0030110D mulss xmm0, [0x0083EB9C]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00301115 cvttss2si ecx, xmm0
    W32(c.esi + 0x8u, c.ecx);  // 00301119 mov [esi+0x08], ecx
    c.eax = R32(c.ebp);  // 0030111C mov eax, [ebp]
    W32(c.esi + 0xCu, c.eax);  // 0030111F mov [esi+0x0C], eax
    c.ecx = R32(c.ebp + 0x4u);  // 00301122 mov ecx, [ebp+0x04]
    W32(c.esi + 0x10u, c.ecx);  // 00301125 mov [esi+0x10], ecx
    c.eax = R32(c.ebp + 0x8u);  // 00301128 mov eax, [ebp+0x08]
    W32(c.esi + 0x14u, c.eax);  // 0030112B mov [esi+0x14], eax
    c.ecx = R32(c.ebx);  // 0030112E mov ecx, [ebx]
    W32(c.esi + 0x18u, c.ecx);  // 00301130 mov [esi+0x18], ecx
    c.eax = R32(c.ebx + 0x4u);  // 00301133 mov eax, [ebx+0x04]
    W32(c.esi + 0x1Cu, c.eax);  // 00301136 mov [esi+0x1C], eax
    c.ecx = R32(c.ebx + 0x8u);  // 00301139 mov ecx, [ebx+0x08]
    W32(c.esi + 0x20u, c.ecx);  // 0030113C mov [esi+0x20], ecx
    W32(c.esi, 0xAu);  // 0030113F mov dword ptr [esi], 0x0A
loc_00301145:
    LoadSS(c, 0, R32(c.edx));  // 00301145 movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebx);  // 00301149 mulss xmm0, [ebx]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.edi);  // 0030114D addss xmm0, [edi]
    c.ecx = R32(c.esp + 0x50u);  // 00301151 mov ecx, [esp+0x50]
    W32(c.ecx, c.xmm[0].u[0]);  // 00301155 movss [ecx], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x4u));  // 00301159 movss xmm0, dword ptr [ebx+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.edx);  // 0030115E mulss xmm0, [edx]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.edi + 0x4u);  // 00301162 addss xmm0, [edi+0x04]
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 00301167 movss [ecx+0x04], xmm0
    LoadSS(c, 0, R32(c.edx));  // 0030116C movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebx + 0x8u);  // 00301170 mulss xmm0, [ebx+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.edi + 0x8u);  // 00301175 addss xmm0, [edi+0x08]
    c.edx = R32(c.esp + 0x48u);  // 0030117A mov edx, [esp+0x48]
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 0030117E movss [ecx+0x08], xmm0
    LoadSS(c, 0, R32(c.edx));  // 00301183 movss xmm0, dword ptr [edx]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 0030118A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0030118E jnp 0x00301218
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 00301194 mulss xmm0, [0x0083EB9C]
        c.eax = R32(0x98540Cu);  // 0030119C mov eax, [0x0098540C]
        c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 003011A1 cvttss2si edx, xmm0
        LoadSS(c, 0, R32(c.ecx));  // 003011A5 movss xmm0, dword ptr [ecx]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 003011A9 movss [esp+0x14], xmm0
        LoadSS(c, 0, R32(c.ecx + 0x4u));  // 003011AF movss xmm0, dword ptr [ecx+0x04]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 003011B4 movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(c.ecx + 0x8u));  // 003011BA movss xmm0, dword ptr [ecx+0x08]
        c.ecx = R32(c.esp + 0x54u);  // 003011BF mov ecx, [esp+0x54]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 003011C3 movss [esp+0x1C], xmm0
        LoadSS(c, 0, R32(c.ebx));  // 003011C9 movss xmm0, dword ptr [ebx]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 003011CD movss [esp+0x20], xmm0
        LoadSS(c, 0, R32(c.ebx + 0x4u));  // 003011D3 movss xmm0, dword ptr [ebx+0x04]
        W32(c.esp + 0xCu, c.eax);  // 003011D8 mov [esp+0x0C], eax
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 003011DC movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(c.ebx + 0x8u));  // 003011E2 movss xmm0, dword ptr [ebx+0x08]
        c.eax = c.eax + c.edx;  // 003011E7 add eax, edx
        c.edi = c.esp + 0x8u;  // 003011E9 lea edi, [esp+0x08]
        W32(c.esp + 0x8u, 0xAu);  // 003011ED mov dword ptr [esp+0x08], 0x0A
        W32(c.esp + 0x10u, c.edx);  // 003011F5 mov [esp+0x10], edx
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 003011F9 movss [esp+0x28], xmm0
        CallAt(c, 0x002D62C0, 0x00301204);  // 003011FF call 0x002D62C0
        c.eax = R32(0x98540Cu);  // 00301204 mov eax, [0x0098540C]
        c.ecx = c.ebp;  // 00301209 mov ecx, ebp
        c.edi = c.esi;  // 0030120B mov edi, esi
        CallAt(c, 0x002D62C0, 0x00301212);  // 0030120D call 0x002D62C0
        c.edi = Pop(c);  // 00301212 pop edi
        c.ebp = Pop(c);  // 00301213 pop ebp
        c.esp = c.esp + 0x24u;  // 00301214 add esp, 0x24
        return Ret(c);  // 00301217 ret
    }
    c.edx = R32(c.ecx);  // 00301218 mov edx, [ecx]
    c.eax = R32(c.esp + 0x54u);  // 0030121A mov eax, [esp+0x54]
    W32(c.eax, c.edx);  // 0030121E mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 00301220 mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00301223 mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x8u);  // 00301226 mov ecx, [ecx+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 00301229 mov [eax+0x08], ecx
    c.eax = R32(0x98540Cu);  // 0030122C mov eax, [0x0098540C]
    c.ecx = c.ebp;  // 00301231 mov ecx, ebp
    c.edi = c.esi;  // 00301233 mov edi, esi
    CallAt(c, 0x002D62C0, 0x0030123A);  // 00301235 call 0x002D62C0
    c.edi = Pop(c);  // 0030123A pop edi
    c.ebp = Pop(c);  // 0030123B pop ebp
    c.esp = c.esp + 0x24u;  // 0030123C add esp, 0x24
    return Ret(c);  // 0030123F ret
}

// ScriptMover_SetupMoveTo: a script mover's trajectory (eax) toward the target in ebx from the position in esi over the given time with accel and decel times (as ScriptMover_SetupMove), for the origin or the angles
void ScriptMover_SetupMoveTo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x18u;  // 00301240 sub esp, 0x18
    LoadSS(c, 2, R32(c.ebx));  // 00301243 movss xmm2, dword ptr [ebx]
    LoadSS(c, 3, R32(c.ebx + 0x4u));  // 00301247 movss xmm3, dword ptr [ebx+0x04]
    LoadSS(c, 0, R32(c.ebx + 0x8u));  // 0030124C movss xmm0, dword ptr [ebx+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi);  // 00301251 subss xmm2, [esi]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.esi + 0x4u);  // 00301255 subss xmm3, [esi+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x8u);  // 0030125A subss xmm0, [esi+0x08]
    Push(c, c.ebp);  // 0030125F push ebp
    c.ebp = R32(c.esp + 0x30u);  // 00301260 mov ebp, [esp+0x30]
    Push(c, c.edi);  // 00301264 push edi
    c.edi = c.eax;  // 00301265 mov edi, eax
    ua = R32(c.edi); ub = 0x0u;
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 0030126A movss [esp+0x14], xmm2
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 00301270 movss [esp+0x18], xmm3
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00301276 movss [esp+0x1C], xmm0
    if (ua != ub) {  // 0030127C jz 0x0030129C
        c.eax = R32(0x98540Cu);  // 0030127E mov eax, [0x0098540C]
        c.ecx = c.esi;  // 00301283 mov ecx, esi
        CallAt(c, 0x002D62C0, 0x0030128A);  // 00301285 call 0x002D62C0
        LoadSS(c, 3, R32(c.esp + 0x18u));  // 0030128A movss xmm3, dword ptr [esp+0x18]
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00301290 movss xmm0, dword ptr [esp+0x1C]
        LoadSS(c, 2, R32(c.esp + 0x14u));  // 00301296 movss xmm2, dword ptr [esp+0x14]
    }
    LoadSS(c, 4, R32(c.esp + 0x28u));  // 0030129C movss xmm4, dword ptr [esp+0x28]
    c.xmm[5] = X86Xmm{};  // 003012A2 xorps xmm5, xmm5
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 003012A5 movss xmm1, dword ptr [esp+0x2C]
    SetHigh8(c.eax, LahfOf(c.xmm[4].f[0], c.xmm[5].f[0]));  // 003012AE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0030135D;  // 003012B2 jp 0x0030135D
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[5].f[0]));  // 003012BB lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0030135D;  // 003012BF jp 0x0030135D
    c.eax = R32(0x98540Cu);  // 003012C5 mov eax, [0x0098540C]
    LoadSS(c, 4, R32(c.esp + 0x24u));  // 003012CA movss xmm4, dword ptr [esp+0x24]
    LoadSS(c, 1, R32(0x83EB9Cu));  // 003012D0 movss xmm1, dword ptr [0x0083EB9C]
    c.edx = R32(c.esp + 0x38u);  // 003012D8 mov edx, [esp+0x38]
    W32(c.edi + 0x4u, c.eax);  // 003012DC mov [edi+0x04], eax
    c.eax = R32(c.esp + 0x44u);  // 003012DF mov eax, [esp+0x44]
    c.xmm[6] = c.xmm[4];  // 003012E3 movaps xmm6, xmm4
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[1].f[0];  // 003012E6 mulss xmm6, xmm1
    c.ecx = uint32_t(sse_cvtt(c.xmm[6].f[0]));  // 003012EA cvttss2si ecx, xmm6
    W32(c.edi + 0x8u, c.ecx);  // 003012EE mov [edi+0x08], ecx
    W32(c.ebp, c.xmm[4].u[0]);  // 003012F1 movss [ebp], xmm4
    W32(c.edx, c.xmm[5].u[0]);  // 003012F6 movss [edx], xmm5
    c.ecx = R32(c.ebx);  // 003012FA mov ecx, [ebx]
    W32(c.eax, c.ecx);  // 003012FC mov [eax], ecx
    c.edx = R32(c.ebx + 0x4u);  // 003012FE mov edx, [ebx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00301301 mov [eax+0x04], edx
    c.ecx = R32(c.ebx + 0x8u);  // 00301304 mov ecx, [ebx+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 00301307 mov [eax+0x08], ecx
    c.edx = R32(c.esi);  // 0030130A mov edx, [esi]
    c.xmm[4].f[0] = float(int32_t(R32(c.edi + 0x8u)));  // 0030130C cvtsi2ss xmm4, [edi+0x08]
    W32(c.edi + 0xCu, c.edx);  // 00301311 mov [edi+0x0C], edx
    c.eax = R32(c.esi + 0x4u);  // 00301314 mov eax, [esi+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[4].f[0];  // 00301317 divss xmm1, xmm4
    c.xmm[4] = c.xmm[1];  // 0030131B movaps xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 0030131E mulss xmm4, xmm2
    W32(c.edi + 0x10u, c.eax);  // 00301322 mov [edi+0x10], eax
    c.ecx = R32(c.esi + 0x8u);  // 00301325 mov ecx, [esi+0x08]
    c.xmm[2] = c.xmm[1];  // 00301328 movaps xmm2, xmm1
    W32(c.edi + 0x14u, c.ecx);  // 0030132B mov [edi+0x14], ecx
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 0030132E mulss xmm2, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00301332 mulss xmm1, xmm0
    W32(c.edi + 0x18u, c.xmm[4].u[0]);  // 00301336 movss [edi+0x18], xmm4
    W32(c.edi + 0x1Cu, c.xmm[2].u[0]);  // 0030133B movss [edi+0x1C], xmm2
    W32(c.edi + 0x20u, c.xmm[1].u[0]);  // 00301340 movss [edi+0x20], xmm1
    W32(c.edi, 0x3u);  // 00301345 mov dword ptr [edi], 0x03
    c.eax = R32(0x98540Cu);  // 0030134B mov eax, [0x0098540C]
    c.ecx = c.esi;  // 00301350 mov ecx, esi
    CallAt(c, 0x002D62C0, 0x00301357);  // 00301352 call 0x002D62C0
    c.edi = Pop(c);  // 00301357 pop edi
    c.ebp = Pop(c);  // 00301358 pop ebp
    c.esp = c.esp + 0x18u;  // 00301359 add esp, 0x18
    return Ret(c);  // 0030135C ret
loc_0030135D:
    LoadSS(c, 5, R32(c.esp + 0x24u));  // 0030135D movss xmm5, dword ptr [esp+0x24]
    c.edx = R32(c.esp + 0x38u);  // 00301363 mov edx, [esp+0x38]
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[4].f[0];  // 00301367 subss xmm5, xmm4
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[1].f[0];  // 0030136B subss xmm5, xmm1
    W32(c.ebp, c.xmm[5].u[0]);  // 0030136F movss [ebp], xmm5
    W32(c.edx, c.xmm[1].u[0]);  // 00301374 movss [edx], xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];  // 00301378 mulss xmm0, xmm0
    c.xmm[1] = c.xmm[3];  // 0030137C movaps xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 0030137F mulss xmm1, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00301383 addss xmm0, xmm1
    c.xmm[1] = c.xmm[2];  // 00301387 movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 0030138A mulss xmm1, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0030138E addss xmm0, xmm1
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00301392 movss [esp+0x08], xmm0
    x87_push(c, double(F(c.esp + 0x8u)));  // 00301398 fld [esp+0x08]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0030139C movss [esp+0x0C], xmm0
    CallAt(c, 0x0033ACF4, 0x003013A7);  // 003013A2 call 0x0033ACF4
    FstpF(c, c.esp + 0x8u);  // 003013A7 fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 003013AB fld [esp+0x08]
    LoadSS(c, 2, R32(0x83EBA8u));  // 003013AF movss xmm2, dword ptr [0x0083EBA8]
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 003013B7 movss xmm0, dword ptr [esp+0x24]
    c.eax = R32(c.esp + 0x30u);  // 003013BD mov eax, [esp+0x30]
    FstpF(c, c.esp + 0x8u);  // 003013C1 fstp [esp+0x08]
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 003013C5 movss xmm1, dword ptr [esp+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 003013CB mulss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x28u);  // 003013CF subss xmm0, [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x2Cu);  // 003013D5 subss xmm0, [esp+0x2C]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 003013DB mulss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 003013DF divss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 003013E3 movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 003013E9 movss [esp+0x08], xmm0
    x87_push(c, double(F(c.esp + 0x8u)));  // 003013EF fld [esp+0x08]
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 003013F3 movss [esp+0x10], xmm1
    W32(c.eax, c.xmm[1].u[0]);  // 003013F9 movss [eax], xmm1
    CallAt(c, 0x0033ACF4, 0x00301402);  // 003013FD call 0x0033ACF4
    FstpF(c, c.esp + 0xCu);  // 00301402 fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00301406 fld [esp+0x0C]
    c.xmm[5] = X86Xmm{};  // 0030140A xorps xmm5, xmm5
    FstpF(c, c.esp + 0x8u);  // 0030140D fstp [esp+0x08]
    x87_push(c, double(F(0x83EAFCu)));  // 00301411 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x8u)));  // 00301417 fld [esp+0x08]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0030141B fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0030141D fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 0030141F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00301423 jnp 0x0030144D
        LoadSS(c, 0, R32(0x83EB20u));  // 00301425 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x8u);  // 0030142D divss xmm0, [esp+0x08]
        c.xmm[3] = c.xmm[0];  // 00301433 movaps xmm3, xmm0
        c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.esp + 0x14u);  // 00301436 mulss xmm3, [esp+0x14]
        c.xmm[4] = c.xmm[0];  // 0030143C movaps xmm4, xmm0
        c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.esp + 0x18u);  // 0030143F mulss xmm4, [esp+0x18]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x1Cu);  // 00301445 mulss xmm0, [esp+0x1C]
        goto loc_00301456;  // 0030144B jmp 0x00301456
    }
    c.xmm[0] = c.xmm[5];  // 0030144D movaps xmm0, xmm5
    c.xmm[4] = c.xmm[5];  // 00301450 movaps xmm4, xmm5
    c.xmm[3] = c.xmm[5];  // 00301453 movaps xmm3, xmm5
loc_00301456:
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00301456 movss xmm1, dword ptr [esp+0x10]
    c.xmm[2] = c.xmm[1];  // 0030145C movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 0030145F mulss xmm2, xmm3
    c.xmm[3] = c.xmm[1];  // 00301463 movaps xmm3, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00301466 mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0030146A movss xmm0, dword ptr [esp+0x28]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[5].f[0]));  // 00301473 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[4].f[0];  // 00301477 mulss xmm3, xmm4
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 0030147B movss [esp+0x14], xmm2
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 00301481 movss [esp+0x18], xmm3
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00301487 movss [esp+0x1C], xmm1
    if (EvenParity(ua & ub)) {  // 0030148D jnp 0x003014F9
        c.ecx = R32(0x98540Cu);  // 0030148F mov ecx, [0x0098540C]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 00301495 mulss xmm0, [0x0083EB9C]
        W32(c.edi + 0x4u, c.ecx);  // 0030149D mov [edi+0x04], ecx
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 003014A0 cvttss2si eax, xmm0
        W32(c.edi + 0x8u, c.eax);  // 003014A4 mov [edi+0x08], eax
        c.edx = R32(c.esi);  // 003014A7 mov edx, [esi]
        W32(c.edi + 0xCu, c.edx);  // 003014A9 mov [edi+0x0C], edx
        c.ecx = R32(c.esi + 0x4u);  // 003014AC mov ecx, [esi+0x04]
        W32(c.edi + 0x10u, c.ecx);  // 003014AF mov [edi+0x10], ecx
        c.edx = R32(c.esi + 0x8u);  // 003014B2 mov edx, [esi+0x08]
        W32(c.edi + 0x14u, c.edx);  // 003014B5 mov [edi+0x14], edx
        W32(c.edi + 0x18u, c.xmm[2].u[0]);  // 003014B8 movss [edi+0x18], xmm2
        W32(c.edi + 0x1Cu, c.xmm[3].u[0]);  // 003014BD movss [edi+0x1C], xmm3
        W32(c.edi + 0x20u, c.xmm[1].u[0]);  // 003014C2 movss [edi+0x20], xmm1
        W32(c.edi, 0x9u);  // 003014C7 mov dword ptr [edi], 0x09
        c.ecx = R32(0x98540Cu);  // 003014CD mov ecx, [0x0098540C]
        c.eax = c.eax + c.ecx;  // 003014D3 add eax, ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 003014D5 mov ecx, [esp+0x3C]
        CallAt(c, 0x002D62C0, 0x003014DE);  // 003014D9 call 0x002D62C0
        LoadSS(c, 2, R32(c.esp + 0x14u));  // 003014DE movss xmm2, dword ptr [esp+0x14]
        LoadSS(c, 3, R32(c.esp + 0x18u));  // 003014E4 movss xmm3, dword ptr [esp+0x18]
        LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 003014EA movss xmm1, dword ptr [esp+0x1C]
        c.ecx = R32(c.esp + 0x3Cu);  // 003014F0 mov ecx, [esp+0x3C]
        goto loc_003015DF;  // 003014F4 jmp 0x003015DF
    }
    c.edx = R32(c.esi);  // 003014F9 mov edx, [esi]
    c.ecx = R32(c.esp + 0x3Cu);  // 003014FB mov ecx, [esp+0x3C]
    W32(c.ecx, c.edx);  // 003014FF mov [ecx], edx
    c.eax = R32(c.esi + 0x4u);  // 00301501 mov eax, [esi+0x04]
    W32(c.ecx + 0x4u, c.eax);  // 00301504 mov [ecx+0x04], eax
    c.edx = R32(c.esi + 0x8u);  // 00301507 mov edx, [esi+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 0030150A mov [ecx+0x08], edx
    LoadSS(c, 0, R32(c.ebp));  // 0030150D movss xmm0, dword ptr [ebp]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[5].f[0]));  // 00301515 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00301519 jnp 0x00301599
        c.eax = R32(0x98540Cu);  // 0030151B mov eax, [0x0098540C]
        LoadSS(c, 0, R32(0x83EB9Cu));  // 00301520 movss xmm0, dword ptr [0x0083EB9C]
        W32(c.edi + 0x4u, c.eax);  // 00301528 mov [edi+0x04], eax
        LoadSS(c, 4, R32(c.ebp));  // 0030152B movss xmm4, dword ptr [ebp]
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 00301530 mulss xmm4, xmm0
        c.edx = uint32_t(sse_cvtt(c.xmm[4].f[0]));  // 00301534 cvttss2si edx, xmm4
        W32(c.edi + 0x8u, c.edx);  // 00301538 mov [edi+0x08], edx
        c.eax = R32(c.esi);  // 0030153B mov eax, [esi]
        c.xmm[7].f[0] = float(int32_t(R32(c.edi + 0x8u)));  // 0030153D cvtsi2ss xmm7, [edi+0x08]
        W32(c.edi + 0xCu, c.eax);  // 00301542 mov [edi+0x0C], eax
        c.edx = R32(c.esi + 0x4u);  // 00301545 mov edx, [esi+0x04]
        W32(c.edi + 0x10u, c.edx);  // 00301548 mov [edi+0x10], edx
        c.eax = R32(c.esi + 0x8u);  // 0030154B mov eax, [esi+0x08]
        W32(c.edi + 0x14u, c.eax);  // 0030154E mov [edi+0x14], eax
        LoadSS(c, 4, R32(c.ebp));  // 00301551 movss xmm4, dword ptr [ebp]
        LoadSS(c, 5, R32(c.ebp));  // 00301556 movss xmm5, dword ptr [ebp]
        LoadSS(c, 6, R32(c.ebp));  // 0030155B movss xmm6, dword ptr [ebp]
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[7].f[0];  // 00301560 divss xmm0, xmm7
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 00301564 mulss xmm4, xmm2
        c.xmm[7] = c.xmm[0];  // 00301568 movaps xmm7, xmm0
        c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[4].f[0];  // 0030156B mulss xmm7, xmm4
        c.xmm[4] = c.xmm[0];  // 0030156F movaps xmm4, xmm0
        c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[3].f[0];  // 00301572 mulss xmm5, xmm3
        c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[1].f[0];  // 00301576 mulss xmm6, xmm1
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[5].f[0];  // 0030157A mulss xmm4, xmm5
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[6].f[0];  // 0030157E mulss xmm0, xmm6
        W32(c.edi + 0x18u, c.xmm[7].u[0]);  // 00301582 movss [edi+0x18], xmm7
        W32(c.edi + 0x1Cu, c.xmm[4].u[0]);  // 00301587 movss [edi+0x1C], xmm4
        W32(c.edi + 0x20u, c.xmm[0].u[0]);  // 0030158C movss [edi+0x20], xmm0
        W32(c.edi, 0x3u);  // 00301591 mov dword ptr [edi], 0x03
        goto loc_003015DF;  // 00301597 jmp 0x003015DF
    }
    c.edx = R32(0x98540Cu);  // 00301599 mov edx, [0x0098540C]
    c.eax = R32(c.esp + 0x38u);  // 0030159F mov eax, [esp+0x38]
    W32(c.edi + 0x4u, c.edx);  // 003015A3 mov [edi+0x04], edx
    LoadSS(c, 0, R32(c.eax));  // 003015A6 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 003015AA mulss xmm0, [0x0083EB9C]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 003015B2 cvttss2si edx, xmm0
    W32(c.edi + 0x8u, c.edx);  // 003015B6 mov [edi+0x08], edx
    c.eax = R32(c.esi);  // 003015B9 mov eax, [esi]
    W32(c.edi + 0xCu, c.eax);  // 003015BB mov [edi+0x0C], eax
    c.edx = R32(c.esi + 0x4u);  // 003015BE mov edx, [esi+0x04]
    W32(c.edi + 0x10u, c.edx);  // 003015C1 mov [edi+0x10], edx
    c.eax = R32(c.esi + 0x8u);  // 003015C4 mov eax, [esi+0x08]
    W32(c.edi + 0x14u, c.eax);  // 003015C7 mov [edi+0x14], eax
    W32(c.edi + 0x18u, c.xmm[2].u[0]);  // 003015CA movss [edi+0x18], xmm2
    W32(c.edi + 0x1Cu, c.xmm[3].u[0]);  // 003015CF movss [edi+0x1C], xmm3
    W32(c.edi + 0x20u, c.xmm[1].u[0]);  // 003015D4 movss [edi+0x20], xmm1
    W32(c.edi, 0xAu);  // 003015D9 mov dword ptr [edi], 0x0A
loc_003015DF:
    LoadSS(c, 0, R32(c.ebp));  // 003015DF movss xmm0, dword ptr [ebp]
    c.eax = R32(c.esp + 0x40u);  // 003015E4 mov eax, [esp+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 003015E8 mulss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx);  // 003015EC addss xmm0, [ecx]
    W32(c.eax, c.xmm[0].u[0]);  // 003015F0 movss [eax], xmm0
    LoadSS(c, 0, R32(c.ebp));  // 003015F4 movss xmm0, dword ptr [ebp]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 003015F9 mulss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0x4u);  // 003015FD addss xmm0, [ecx+0x04]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00301602 movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(c.ebp));  // 00301607 movss xmm0, dword ptr [ebp]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 0030160C mulss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0x8u);  // 00301610 addss xmm0, [ecx+0x08]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00301615 movss [eax+0x08], xmm0
    c.ecx = R32(c.ebx);  // 0030161A mov ecx, [ebx]
    c.eax = R32(c.esp + 0x44u);  // 0030161C mov eax, [esp+0x44]
    W32(c.eax, c.ecx);  // 00301620 mov [eax], ecx
    c.edx = R32(c.ebx + 0x4u);  // 00301622 mov edx, [ebx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00301625 mov [eax+0x04], edx
    c.ecx = R32(c.ebx + 0x8u);  // 00301628 mov ecx, [ebx+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 0030162B mov [eax+0x08], ecx
    c.eax = R32(0x98540Cu);  // 0030162E mov eax, [0x0098540C]
    c.ecx = c.esi;  // 00301633 mov ecx, esi
    CallAt(c, 0x002D62C0, 0x0030163A);  // 00301635 call 0x002D62C0
    c.edi = Pop(c);  // 0030163A pop edi
    c.ebp = Pop(c);  // 0030163B pop ebp
    c.esp = c.esp + 0x18u;  // 0030163C add esp, 0x18
    return Ret(c);  // 0030163F ret
}

// ScrNative_BoxTest_131180: script code: the byte at the first argument: 1 when the three values worked out from the object's vector fields (0x6ff72745 through 0x12A500, 0xe2e8d8a5 through 0x12BCF0) and the vectors read through [0x922B20] (a difference projected on axes) each lie between their bounds, as a box test, else 0
void ScrNative_BoxTest_131180(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 00131180 sub esp, 0x30
    c.eax = R32(0x922EECu);  // 00131183 mov eax, [0x00922EEC]
    Push(c, c.ebx);  // 00131188 push ebx
    Push(c, c.ebp);  // 00131189 push ebp
    Push(c, c.esi);  // 0013118A push esi
    Push(c, c.edi);  // 0013118B push edi
    Push(c, c.eax);  // 0013118C push eax
    c.ecx = c.esp + 0x38u;  // 0013118D lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00131191 push ecx
    CallAt(c, R32(0x922B20u), 0x00131198);  // 00131192 call [0x00922B20]
    c.esi = R32(c.esp + 0x50u);  // 00131198 mov esi, [esp+0x50]
    c.edi = R32(c.eax);  // 0013119C mov edi, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 0013119E mov ebx, [eax+0x04]
    c.ebp = R32(c.eax + 0x8u);  // 001311A1 mov ebp, [eax+0x08]
    c.edx = c.esp + 0x30u;  // 001311A4 lea edx, [esp+0x30]
    Push(c, c.esi);  // 001311A8 push esi
    Push(c, c.edx);  // 001311A9 push edx
    CallAt(c, R32(0x922B20u), 0x001311B0);  // 001311AA call [0x00922B20]
    c.ecx = R32(c.eax);  // 001311B0 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001311B2 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001311B5 mov eax, [eax+0x08]
    W32(c.esp + 0x20u, c.ecx);  // 001311B8 mov [esp+0x20], ecx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 001311BC movss xmm0, dword ptr [esp+0x20]
    W32(c.esp + 0x24u, c.edx);  // 001311C2 mov [esp+0x24], edx
    W32(c.esp + 0x2Cu, c.edi);  // 001311C6 mov [esp+0x2C], edi
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x2Cu);  // 001311CA subss xmm0, [esp+0x2C]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 001311D0 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 001311D6 movss xmm0, dword ptr [esp+0x24]
    c.ecx = R32(c.esp + 0x38u);  // 001311DC mov ecx, [esp+0x38]
    W32(c.esp + 0x28u, c.eax);  // 001311E0 mov [esp+0x28], eax
    W32(c.esp + 0x30u, c.ebx);  // 001311E4 mov [esp+0x30], ebx
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x30u);  // 001311E8 subss xmm0, [esp+0x30]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 001311EE movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 001311F4 movss xmm0, dword ptr [esp+0x28]
    c.edx = R32(c.esp + 0x3Cu);  // 001311FA mov edx, [esp+0x3C]
    W32(c.esp + 0x34u, c.ebp);  // 001311FE mov [esp+0x34], ebp
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x34u);  // 00131202 subss xmm0, [esp+0x34]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00131208 movss [esp+0x40], xmm0
    c.eax = R32(c.esp + 0x40u);  // 0013120E mov eax, [esp+0x40]
    c.esp = c.esp + 0xCu;  // 00131212 add esp, 0x0C
    W32(c.esp + 0x1Cu, c.eax);  // 00131215 mov [esp+0x1C], eax
    c.eax = c.esp;  // 00131219 mov eax, esp
    W32(c.esp + 0x14u, c.ecx);  // 0013121B mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.edx);  // 0013121F mov [esp+0x18], edx
    W32(c.eax, c.esi);  // 00131223 mov [eax], esi
    CallAt(c, 0x0012A500, 0x0013122A);  // 00131225 call 0x0012A500
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0013122A movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 0013122F movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x18u);  // 00131234 mulss xmm1, [esp+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x1Cu);  // 0013123A mulss xmm0, [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00131240 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 00131244 movss xmm1, dword ptr [esp+0x14]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);  // 0013124A mulss xmm1, [eax]
    c.eax = c.esp;  // 0013124E mov eax, esp
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00131250 addss xmm0, xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00131254 movss [esp+0x4C], xmm0
    W32(c.eax, c.esi);  // 0013125A mov [eax], esi
    CallAt(c, 0x0012BCF0, 0x00131261);  // 0013125C call 0x0012BCF0
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 00131261 movss xmm0, dword ptr [esp+0x50]
    LoadSS(c, 1, R32(c.eax));  // 00131267 movss xmm1, dword ptr [eax]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0013126B mulss xmm1, xmm0
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0013126F movss [esp+0x20], xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 00131275 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0013127A mulss xmm1, xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0013127E movss [esp+0x24], xmm1
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 00131284 movss xmm1, dword ptr [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 00131289 lea ecx, [esp+0x38]
    Push(c, c.esi);  // 0013128D push esi
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0013128E mulss xmm1, xmm0
    Push(c, c.ecx);  // 00131292 push ecx
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 00131293 movss [esp+0x30], xmm1
    CallAt(c, R32(0x922B20u), 0x0013129F);  // 00131299 call [0x00922B20]
    c.edx = R32(c.eax);  // 0013129F mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 001312A1 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 001312A4 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x8u);  // 001312A8 mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 001312AB movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x28u);  // 001312B1 addss xmm0, [esp+0x28]
    W32(c.esp + 0x38u, c.ecx);  // 001312B7 mov [esp+0x38], ecx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 001312BB movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 001312C1 movss xmm0, dword ptr [esp+0x38]
    W32(c.esp + 0x3Cu, c.edx);  // 001312C7 mov [esp+0x3C], edx
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x2Cu);  // 001312CB addss xmm0, [esp+0x2C]
    c.eax = R32(0x922EECu);  // 001312D1 mov eax, [0x00922EEC]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 001312D6 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 001312DC movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x30u);  // 001312E2 addss xmm0, [esp+0x30]
    Push(c, c.eax);  // 001312E8 push eax
    c.ecx = c.esp + 0x38u;  // 001312E9 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 001312ED push ecx
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 001312EE movss [esp+0x50], xmm0
    CallAt(c, R32(0x922B20u), 0x001312FA);  // 001312F4 call [0x00922B20]
    c.edx = R32(c.eax);  // 001312FA mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 001312FC mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 001312FF mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x8u);  // 00131303 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x48u);  // 00131306 mov eax, [esp+0x48]
    W32(c.esp + 0x34u, c.ecx);  // 0013130A mov [esp+0x34], ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 0013130E mov ecx, [esp+0x4C]
    W32(c.esp + 0x3Cu, c.eax);  // 00131312 mov [esp+0x3C], eax
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 00131316 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x30u);  // 0013131C subss xmm0, [esp+0x30]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00131322 movss [esp+0x48], xmm0
    c.eax = R32(c.esp + 0x48u);  // 00131328 mov eax, [esp+0x48]
    W32(c.esp + 0x38u, c.edx);  // 0013132C mov [esp+0x38], edx
    c.edx = R32(c.esp + 0x50u);  // 00131330 mov edx, [esp+0x50]
    W32(c.esp + 0x40u, c.ecx);  // 00131334 mov [esp+0x40], ecx
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 00131338 movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x34u);  // 0013133E subss xmm0, [esp+0x34]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00131344 movss [esp+0x4C], xmm0
    c.ecx = R32(c.esp + 0x4Cu);  // 0013134A mov ecx, [esp+0x4C]
    W32(c.esp + 0x44u, c.edx);  // 0013134E mov [esp+0x44], edx
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 00131352 movss xmm0, dword ptr [esp+0x44]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x38u);  // 00131358 subss xmm0, [esp+0x38]
    c.esp = c.esp + 0x10u;  // 0013135E add esp, 0x10
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00131361 movss [esp+0x40], xmm0
    c.edx = R32(c.esp + 0x40u);  // 00131367 mov edx, [esp+0x40]
    W32(c.esp + 0x14u, c.eax);  // 0013136B mov [esp+0x14], eax
    c.eax = c.esp;  // 0013136F mov eax, esp
    W32(c.esp + 0x18u, c.ecx);  // 00131371 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 00131375 mov [esp+0x1C], edx
    W32(c.eax, c.esi);  // 00131379 mov [eax], esi
    CallAt(c, 0x0012BCF0, 0x00131380);  // 0013137B call 0x0012BCF0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00131380 movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 00131385 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x18u);  // 0013138A mulss xmm1, [esp+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x1Cu);  // 00131390 mulss xmm0, [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00131396 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax));  // 0013139A movss xmm1, dword ptr [eax]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x14u);  // 0013139E mulss xmm1, [esp+0x14]
    c.eax = c.esp;  // 001313A4 mov eax, esp
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 001313A6 addss xmm0, xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 001313AA movss [esp+0x50], xmm0
    W32(c.eax, c.esi);  // 001313B0 mov [eax], esi
    CallAt(c, 0x0012BCF0, 0x001313B7);  // 001313B2 call 0x0012BCF0
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 001313B7 movss xmm0, dword ptr [esp+0x54]
    LoadSS(c, 1, R32(c.eax));  // 001313BD movss xmm1, dword ptr [eax]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 001313C1 mulss xmm1, xmm0
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 001313C5 movss [esp+0x2C], xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 001313CB movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 001313D0 mulss xmm1, xmm0
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 001313D4 movss [esp+0x30], xmm1
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 001313DA movss xmm1, dword ptr [eax+0x08]
    c.eax = c.esp + 0x20u;  // 001313DF lea eax, [esp+0x20]
    Push(c, c.esi);  // 001313E3 push esi
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 001313E4 mulss xmm1, xmm0
    Push(c, c.eax);  // 001313E8 push eax
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 001313E9 movss [esp+0x3C], xmm1
    CallAt(c, R32(0x922B20u), 0x001313F5);  // 001313EF call [0x00922B20]
    c.ecx = R32(c.eax);  // 001313F5 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001313F7 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001313FA mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.ecx);  // 001313FD mov [esp+0x40], ecx
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 00131401 movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x34u);  // 00131407 addss xmm0, [esp+0x34]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0013140D movss [esp+0x28], xmm0
    W32(c.esp + 0x44u, c.edx);  // 00131413 mov [esp+0x44], edx
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 00131417 movss xmm0, dword ptr [esp+0x44]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x38u);  // 0013141D addss xmm0, [esp+0x38]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00131423 movss [esp+0x2C], xmm0
    W32(c.esp + 0x48u, c.eax);  // 00131429 mov [esp+0x48], eax
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0013142D movss xmm0, dword ptr [esp+0x48]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x3Cu);  // 00131433 addss xmm0, [esp+0x3C]
    c.ecx = R32(0x922EECu);  // 00131439 mov ecx, [0x00922EEC]
    Push(c, c.ecx);  // 0013143F push ecx
    c.edx = c.esp + 0x44u;  // 00131440 lea edx, [esp+0x44]
    Push(c, c.edx);  // 00131444 push edx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00131445 movss [esp+0x38], xmm0
    CallAt(c, R32(0x922B20u), 0x00131451);  // 0013144B call [0x00922B20]
    c.ecx = R32(c.eax);  // 00131451 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00131453 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00131456 mov eax, [eax+0x08]
    W32(c.esp + 0x3Cu, c.ecx);  // 00131459 mov [esp+0x3C], ecx
    c.ecx = R32(c.esp + 0x30u);  // 0013145D mov ecx, [esp+0x30]
    W32(c.esp + 0x40u, c.edx);  // 00131461 mov [esp+0x40], edx
    c.edx = R32(c.esp + 0x34u);  // 00131465 mov edx, [esp+0x34]
    W32(c.esp + 0x48u, c.ecx);  // 00131469 mov [esp+0x48], ecx
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0013146D movss xmm0, dword ptr [esp+0x48]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x3Cu);  // 00131473 subss xmm0, [esp+0x3C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00131479 movss [esp+0x30], xmm0
    c.ecx = R32(c.esp + 0x30u);  // 0013147F mov ecx, [esp+0x30]
    W32(c.esp + 0x44u, c.eax);  // 00131483 mov [esp+0x44], eax
    c.eax = R32(c.esp + 0x38u);  // 00131487 mov eax, [esp+0x38]
    W32(c.esp + 0x4Cu, c.edx);  // 0013148B mov [esp+0x4C], edx
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 0013148F movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);  // 00131495 subss xmm0, [esp+0x40]
    W32(c.esp + 0x50u, c.eax);  // 0013149B mov [esp+0x50], eax
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0013149F movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 001314A5 movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x44u);  // 001314AB subss xmm0, [esp+0x44]
    c.edx = R32(c.esp + 0x34u);  // 001314B1 mov edx, [esp+0x34]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 001314B5 movss [esp+0x38], xmm0
    c.eax = R32(c.esp + 0x38u);  // 001314BB mov eax, [esp+0x38]
    c.esp = c.esp + 0x10u;  // 001314BF add esp, 0x10
    W32(c.esp + 0x1Cu, c.eax);  // 001314C2 mov [esp+0x1C], eax
    c.eax = c.esp;  // 001314C6 mov eax, esp
    W32(c.esp + 0x14u, c.ecx);  // 001314C8 mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.edx);  // 001314CC mov [esp+0x18], edx
    W32(c.eax, c.esi);  // 001314D0 mov [eax], esi
    CallAt(c, 0x0012BCF0, 0x001314D7);  // 001314D2 call 0x0012BCF0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 001314D7 movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x1Cu);  // 001314DC mulss xmm0, [esp+0x1C]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 001314E2 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x18u);  // 001314E7 mulss xmm1, [esp+0x18]
    c.ecx = R32(c.esp + 0x4Cu);  // 001314ED mov ecx, [esp+0x4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 001314F1 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax));  // 001314F5 movss xmm1, dword ptr [eax]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x14u);  // 001314F9 mulss xmm1, [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 001314FF addss xmm0, xmm1
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00131503 movss [esp+0x54], xmm0
    c.xmm[0] = X86Xmm{};  // 00131509 xorps xmm0, xmm0
    W32(c.esp + 0x4Cu, c.ecx);  // 0013150C mov [esp+0x4C], ecx
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 00131510 movss xmm1, dword ptr [esp+0x4C]
    c.esp = c.esp + 0x4u;  // 00131516 add esp, 0x04
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0013151C jbe 0x00131525
        c.eax = 0x1u;  // 0013151E mov eax, 0x01
        goto loc_00131527;  // 00131523 jmp 0x00131527
    }
    c.eax = 0u;  // 00131525 xor eax, eax
loc_00131527:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00131527 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0013152E lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00131591;  // 00131532 jnp 0x00131591
    c.edx = R32(c.esp + 0x4Cu);  // 00131534 mov edx, [esp+0x4C]
    W32(c.esp + 0x48u, c.edx);  // 00131538 mov [esp+0x48], edx
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 0013153C movss xmm1, dword ptr [esp+0x48]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00131545 jbe 0x0013154E
        c.eax = 0x1u;  // 00131547 mov eax, 0x01
        goto loc_00131550;  // 0013154C jmp 0x00131550
    }
    c.eax = 0u;  // 0013154E xor eax, eax
loc_00131550:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00131550 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00131557 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00131591;  // 0013155B jnp 0x00131591
    c.eax = R32(c.esp + 0x50u);  // 0013155D mov eax, [esp+0x50]
    W32(c.esp + 0x48u, c.eax);  // 00131561 mov [esp+0x48], eax
    if (c.xmm[0].f[0] > F(c.esp + 0x48u)) {  // 0013156A jbe 0x00131573
        c.eax = 0x1u;  // 0013156C mov eax, 0x01
        goto loc_00131575;  // 00131571 jmp 0x00131575
    }
    c.eax = 0u;  // 00131573 xor eax, eax
loc_00131575:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00131575 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0013157C lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00131591;  // 00131580 jnp 0x00131591
    c.eax = R32(c.esp + 0x44u);  // 00131582 mov eax, [esp+0x44]
    W8(c.eax, uint8_t(0x1u));  // 00131586 mov byte ptr [eax], 0x01
    c.edi = Pop(c);  // 00131589 pop edi
    c.esi = Pop(c);  // 0013158A pop esi
    c.ebp = Pop(c);  // 0013158B pop ebp
    c.ebx = Pop(c);  // 0013158C pop ebx
    c.esp = c.esp + 0x30u;  // 0013158D add esp, 0x30
    return Ret(c);  // 00131590 ret
loc_00131591:
    c.eax = R32(c.esp + 0x44u);  // 00131591 mov eax, [esp+0x44]
    c.edi = Pop(c);  // 00131595 pop edi
    c.esi = Pop(c);  // 00131596 pop esi
    c.ebp = Pop(c);  // 00131597 pop ebp
    W8(c.eax, uint8_t(0x0u));  // 00131598 mov byte ptr [eax], 0x00
    c.ebx = Pop(c);  // 0013159B pop ebx
    c.esp = c.esp + 0x30u;  // 0013159C add esp, 0x30
    return Ret(c);  // 0013159F ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(00131180) { ScrNative_BoxTest_131180(ctx); }
DECOMP_FUNC(00300F20) { ScriptMover_SetupMove(ctx); }
DECOMP_FUNC(00301240) { ScriptMover_SetupMoveTo(ctx); }

// ---- from scr_builtins.cpp ----
// Small script-side functions: the field setters and getters the script's builtins call (a value clamped into a
// structure, an entity's flags through its handle), the waits that count down, a script object's text kept in a
// chain of 0xfc-byte blocks, and the script variable bookkeeping around them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx and the SSE registers as the game leaves
// them, pushes land where the game's do, and calls are made at the game's stack depth with its return addresses.
namespace decomp {
namespace {

uint32_t Raw_scr_builtins(uint32_t fn, std::initializer_list<uint32_t> args, uint32_t ret) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, ret);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
    return c.eax;
}

uint32_t R32_scr_builtins(uint32_t a) { return kernel::R32(a); }
void W32_scr_builtins(uint32_t a, uint32_t v) { kernel::W32(a, v); }
float RF(uint32_t a) { return kernel::G<float>(a); }
void WF(uint32_t a, float v) { kernel::G<float>(a) = v; }

// movss xmm, m32 (the upper lanes cleared); xorps xmm, xmm; movaps
void LoadSS_scr_builtins(X86Context& c, int x, uint32_t va) {
    c.xmm[x].u[0] = R32_scr_builtins(va);
    c.xmm[x].u[1] = c.xmm[x].u[2] = c.xmm[x].u[3] = 0;
}
void Zero(X86Context& c, int x) { c.xmm[x].u[0] = c.xmm[x].u[1] = c.xmm[x].u[2] = c.xmm[x].u[3] = 0; }

constexpr uint32_t kEntityHandles = 0x0097A968;  // {entity, serial} pairs by handle & 0xfff (0x540 of them)

// the entity of a handle (eax) with the registers the game's inline lookup leaves (ecx the handle's serial when its
// slot is in range, edx the slot's serial), or 0 for a stale handle
uint32_t EntityOfHandle(X86Context& c, uint32_t handle) {
    c.ecx = handle;
    c.eax = handle & 0xFFF;
    if (int32_t(c.eax) >= 0x540) return 0;
    c.edx = R32_scr_builtins(c.eax * 8 + kEntityHandles + 4);
    c.ecx >>= 12;
    if (c.ecx != c.edx) return 0;
    c.eax = R32_scr_builtins(c.eax * 8 + kEntityHandles);
    return c.eax;
}

// a tail call (the game's jmp): the callee runs on the caller's return address, as the game's does
void Tail(uint32_t fn) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
}
}  // namespace

// ScrWait_TickTime (ecx the wait; one argument, popped): the time left (+0x14) less the frame time (0x8ddaa0); at or
// below 0 the wait is done (+0x0c set) and 2 is returned, else 0
void ScrWait_TickTime(X86Context& c) {
    LoadSS_scr_builtins(c, 0, c.ecx + 0x14);
    c.xmm[0].f[0] = c.xmm[0].f[0] - RF(0x008DDAA0);
    Zero(c, 1);
    const float v = c.xmm[0].f[0];
    WF(c.ecx + 0x14, v);
    if (v != v || 0.0f < v) {
        c.eax = 0;
    } else {
        kernel::G<uint8_t>(c.ecx + 0x0C) = 1;
        c.eax = 2;
    }
    c.esp += 8;
}

// ScrWait_Construct (eax the wait, ecx its owner; six arguments, popped): its vtable (0x8317f8), owner (+0x10), the
// first argument (+0x14), four values (+0x18..+0x24) and a byte (+0x2c); +0x28 gets a bit for each of the four that
// is 0
void ScrWait_Construct(X86Context& c) {
    const uint32_t esp0 = c.esp;
    auto arg = [&](uint32_t i) { return R32_scr_builtins(esp0 + 4 + i * 4); };
    c.edx = arg(0);
    W32_scr_builtins(esp0 - 4, c.ebx);
    const uint32_t w = c.eax;
    W32_scr_builtins(w + 4, 0);
    W32_scr_builtins(w + 8, 0);
    W32_scr_builtins(w + 0x10, c.ecx);
    W32_scr_builtins(w + 0x14, c.edx);
    kernel::G<uint8_t>(w + 0x0C) = 0;
    W32_scr_builtins(w, 0x008317F8);
    c.edx = w + 0x18;
    W32_scr_builtins(w + 0x18, 0);
    W32_scr_builtins(w + 0x1C, 0);
    W32_scr_builtins(w + 0x20, 0);
    W32_scr_builtins(w + 0x24, 0);
    const uint8_t flag = kernel::G<uint8_t>(esp0 + 0x18);
    kernel::G<uint8_t>(w + 0x2C) = flag;
    W32_scr_builtins(w + 0x28, 0);
    W32_scr_builtins(w + 0x18, arg(1));
    W32_scr_builtins(w + 0x1C, arg(2));
    W32_scr_builtins(w + 0x20, arg(3));
    c.ecx = arg(4);
    W32_scr_builtins(w + 0x24, c.ecx);
    if (R32_scr_builtins(w + 0x18) == 0) W32_scr_builtins(w + 0x28, R32_scr_builtins(w + 0x28) | 1);
    if (R32_scr_builtins(w + 0x1C) == 0) W32_scr_builtins(w + 0x28, R32_scr_builtins(w + 0x28) | 2);
    if (R32_scr_builtins(w + 0x20) == 0) W32_scr_builtins(w + 0x28, R32_scr_builtins(w + 0x28) | 4);
    if (R32_scr_builtins(w + 0x24) == 0) W32_scr_builtins(w + 0x28, R32_scr_builtins(w + 0x28) | 8);
    c.esp = esp0 + 4 + 0x18;
}

// ScrField_SetScaleSquared (object, -, the value's address): the value, raised to 0 and then to 0x83100c when below
// them, in +0x18 and its square in +0x1c
void ScrField_SetScaleSquared(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32_scr_builtins(esp0 + 0x0C);
    Zero(c, 0);
    if (!(0.0f > RF(c.eax))) LoadSS_scr_builtins(c, 0, c.eax);
    LoadSS_scr_builtins(c, 1, 0x0083100C);
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) c.xmm[0] = c.xmm[1];
    c.eax = R32_scr_builtins(esp0 + 4);
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    WF(c.eax + 0x18, c.xmm[0].f[0]);
    WF(c.eax + 0x1C, c.xmm[1].f[0]);
}

// ScrField_SetFraction (object, offset, the value's address): the value clamped to 0..0x83eb20 (1) at object+offset
void ScrField_SetFraction(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.edx = R32_scr_builtins(esp0 + 0x0C);
    LoadSS_scr_builtins(c, 0, c.edx);
    LoadSS_scr_builtins(c, 1, 0x0083EB20);
    c.eax = R32_scr_builtins(esp0 + 4);
    c.ecx = R32_scr_builtins(esp0 + 8);
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {
        c.xmm[0] = c.xmm[1];
    } else {
        Zero(c, 1);
        if (0.0f > c.xmm[0].f[0]) c.xmm[0] = c.xmm[1];
    }
    WF(c.eax + c.ecx, c.xmm[0].f[0]);
}

// Scr_EntitySetFlag400 (handle): the entity's flags (+0x2a4) get 0x400, when the handle is live
void Scr_EntitySetFlag400(X86Context& c) {
    const uint32_t ent = EntityOfHandle(c, R32_scr_builtins(c.esp + 4));
    if (ent != 0) W32_scr_builtins(ent + 0x2A4, R32_scr_builtins(ent + 0x2A4) | 0x400);
}

// Scr_EntityHasPhysics (handle): 1 when the handle is live and its entity has a physics body (+0x244), else 0
void Scr_EntityHasPhysics(X86Context& c) {
    const uint32_t ent = EntityOfHandle(c, R32_scr_builtins(c.esp + 4));
    if (ent != 0) {
        c.ecx = R32_scr_builtins(ent + 0x244);
        if (c.ecx != 0) {
            c.eax = 1;
            return;
        }
    }
    c.eax = 0;
}

// Scr_EntityIsActive (handle): for a live handle's entity, with an actor (+0x240) whether its +0x2d0 is set,
// without one whether its +0x350 is above 0
void Scr_EntityIsActive(X86Context& c) {
    const uint32_t ent = EntityOfHandle(c, R32_scr_builtins(c.esp + 4));
    if (ent != 0) {
        c.ecx = R32_scr_builtins(ent + 0x240);
        if (c.ecx != 0) {
            c.eax = R32_scr_builtins(c.ecx + 0x2D0);
            if (c.eax != 0) {
                c.eax = 1;
                return;
            }
        } else {
            c.ecx = R32_scr_builtins(ent + 0x350);
            if (int32_t(c.ecx) > 0) {
                c.eax = 1;
                return;
            }
        }
    }
    c.eax = 0;
}

// ScrField_SetTextFromEntity (object, -, the script string): an object with a model (+0x22c) whose +0x38 has a text
// (+0x48) sets the string from it (0x11dd20, ecx the string)
void ScrField_SetTextFromEntity(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32_scr_builtins(R32_scr_builtins(esp0 + 4) + 0x22C);
    if (c.eax == 0) return;
    c.eax = R32_scr_builtins(c.eax + 0x38);
    if (c.eax == 0) return;
    c.ecx = R32_scr_builtins(c.eax + 0x48);
    const uint32_t text = c.ecx;
    c.ecx = R32_scr_builtins(esp0 + 0x0C);
    Raw_scr_builtins(0x0011DD20, {text}, 0x002FB012);
}

// Scr_GetCvarValue (name): the cvar's +0x20 (0x299710 finds it), or 0 when there is none
void Scr_GetCvarValue(X86Context& c) {
    Raw_scr_builtins(0x00299710, {R32_scr_builtins(c.esp + 4)}, 0x002FDA9A);
    if (c.eax != 0) c.eax = R32_scr_builtins(c.eax + 0x20);
}

// ScrObject_GetId (esi the out triple, edi the object): the triple cleared and its third word the object's id
// (+0x14), which a first call gets from the id pool at 0x8dd208 (0x147e0), the object recorded in that id's slot
void ScrObject_GetId(X86Context& c) {
    const uint32_t esp0 = c.esp;
    W32_scr_builtins(esp0 - 4, c.ecx);
    c.esp = esp0 - 4;
    c.eax = 0;
    W32_scr_builtins(c.esi, 0);
    W32_scr_builtins(c.esi + 4, 0);
    W32_scr_builtins(c.esi + 8, 0);
    if (R32_scr_builtins(c.edi + 0x14) == 0) {
        const uint32_t ebx0 = c.ebx;
        W32_scr_builtins(esp0 - 8, c.ebx);
        c.esp = esp0 - 8;
        c.ebx = esp0 - 4;
        c.eax = 0x008DD208;
        Raw_scr_builtins(0x000147E0, {}, 0x002FDF5F);
        c.ecx = R32_scr_builtins(c.eax);
        c.eax = c.ecx & 0xFF;
        c.ebx = ebx0;
        c.esp = esp0 - 4;
        if (int32_t(c.eax) < 0x100) W32_scr_builtins(c.eax * 8 + 0x008DD228, c.edi);
        W32_scr_builtins(c.edi + 0x14, c.ecx);
    }
    c.eax = R32_scr_builtins(c.edi + 0x14);
    W32_scr_builtins(c.esi + 8, c.eax);
    c.eax = c.esi;
    c.ecx = R32_scr_builtins(esp0 - 4);
    c.esp = esp0;
}

// ScrVar_Free (eax the owner, ecx the variable): the variable unlinked, its owner's count (+0x10 for a variable
// with bit 11 of +0x10 set, +0 otherwise) one less, 0x2fc540 run, and the variable freed into the pool at 0x95f488;
// the owner forgets it as its +0x854
void ScrVar_Free(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t edi0 = c.edi;
    W32_scr_builtins(esp0 - 4, c.edi);
    c.esp = esp0 - 4;
    c.edi = c.ecx;
    if (c.edi != 0) {
        if (R32_scr_builtins(c.eax + 0x854) == c.edi) W32_scr_builtins(c.eax + 0x854, 0);
        c.ecx = R32_scr_builtins(c.edi + 0x10);
        c.edx = R32_scr_builtins(c.edi);
        c.ecx >>= 11;
        const bool bit = (c.ecx & 1) != 0;
        c.ecx = R32_scr_builtins(c.edi + 4);
        W32_scr_builtins(c.edx + 4, c.ecx);
        c.ecx = R32_scr_builtins(c.edi);
        c.edx = R32_scr_builtins(c.edi + 4);
        W32_scr_builtins(c.edx, c.ecx);
        if (bit) {
            W32_scr_builtins(c.eax + 0x10, R32_scr_builtins(c.eax + 0x10) - 1);
            Raw_scr_builtins(0x002FC540, {}, 0x002FDFCB);
            c.ecx = R32_scr_builtins(0x0095F488);
            Raw_scr_builtins(0x00044910, {c.edi}, 0x002FDFD7);
        } else {
            W32_scr_builtins(c.eax, R32_scr_builtins(c.eax) - 1);
            Raw_scr_builtins(0x002FC540, {}, 0x002FDFE0);
            c.ecx = R32_scr_builtins(0x0095F488);
            Raw_scr_builtins(0x00044910, {c.edi}, 0x002FDFEC);
        }
    }
    c.edi = edi0;
    c.esp = esp0;
}

// ScrText_Read (eax the source {first block, length}, ecx the destination): the text copied out of its chain of
// blocks (0xfc bytes each, the next block's address at +0xfc) a dword at a time; counts a read (0x98ad18)
void ScrText_Read(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t slot = esp0 - 4;
    const uint32_t ebx0 = c.ebx, edi0 = c.edi;
    W32_scr_builtins(slot, c.ecx);
    c.edx = R32_scr_builtins(c.eax);
    W32_scr_builtins(esp0 - 8, c.ebx);
    c.ebx = c.ecx;
    c.ecx = R32_scr_builtins(0x0098AD18);
    W32_scr_builtins(esp0 - 12, c.edi);
    c.edi = R32_scr_builtins(c.eax + 4);
    c.ecx++;
    W32_scr_builtins(slot, c.edx);
    W32_scr_builtins(0x0098AD18, c.ecx);
    if (c.edi != 0) {
        const uint32_t ebp0 = c.ebp, esi0 = c.esi;
        W32_scr_builtins(esp0 - 16, c.ebp);
        W32_scr_builtins(esp0 - 20, c.esi);
        for (;;) {
            c.esi = int32_t(c.edi) < 0xFC ? c.edi : 0xFC;
            c.ecx = c.ebx;
            if (int32_t(c.esi) > 0) {
                c.eax = ((c.esi - 1) >> 2) + 1;
                c.edx -= c.ebx;
                do {
                    c.ebp = R32_scr_builtins(c.edx + c.ecx);
                    W32_scr_builtins(c.ecx, c.ebp);
                    c.ecx += 4;
                } while (--c.eax != 0);
                c.edx = R32_scr_builtins(slot);
            }
            c.edi -= c.esi;
            c.ebx += c.esi;
            if (c.edi == 0) break;
            c.edx = R32_scr_builtins(c.edx + 0xFC);
            W32_scr_builtins(slot, c.edx);
        }
        c.esi = esi0, c.ebp = ebp0;
    }
    c.edi = edi0, c.ebx = ebx0;
    c.ecx = R32_scr_builtins(slot);
    c.esp = esp0;
}

// ScrText_Write (eax the source, ecx its end; the destination {first block, length} as the argument, popped): the
// bytes from eax to ecx copied into the destination's chain of 0xfc-byte blocks, a dword at a time, blocks taken
// from the pool at 0x95f490 (0x44850, 0x100 bytes) as needed and the ones left over freed (0x44910); the length set
void ScrText_Write(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t s = esp0 - 0x18;  // esp after its locals and pushes
    const uint32_t ebx0 = c.ebx, ebp0 = c.ebp, esi0 = c.esi, edi0 = c.edi;
    W32_scr_builtins(s + 0x0C, c.ebx);
    W32_scr_builtins(s + 0x08, c.ebp);
    W32_scr_builtins(s + 0x04, c.esi);
    c.esi = R32_scr_builtins(esp0 + 4);
    W32_scr_builtins(s, c.edi);
    c.esp = s;
    c.edi = c.eax;
    c.eax = R32_scr_builtins(c.esi);
    c.ebx = c.ecx - c.edi;
    c.ebp = 0;
    W32_scr_builtins(s + 0x14, c.ebx);
    auto block = [&](uint32_t ret) {
        c.ecx = R32_scr_builtins(0x0095F490);
        Raw_scr_builtins(0x00044850, {0x100, 0}, ret);
        if (c.eax != 0) {
            W32_scr_builtins(c.eax + 0xFC, 0);
        } else {
            c.eax = 0;
        }
    };
    if (c.eax == 0) {
        block(0x002F669E);
        W32_scr_builtins(c.esi, c.eax);
    }
    c.esi = R32_scr_builtins(c.esi);
    W32_scr_builtins(s + 0x10, c.edi);
    if (c.ebx != 0) {
        do {
            c.edi = int32_t(c.ebx) < 0xFC ? c.ebx : 0xFC;
            c.ecx = c.esi;
            if (int32_t(c.edi) > 0) {
                c.edx = R32_scr_builtins(s + 0x10);
                c.eax = ((c.edi - 1) >> 2) + 1;
                c.edx -= c.esi;
                do {
                    c.ebp = R32_scr_builtins(c.edx + c.ecx);
                    W32_scr_builtins(c.ecx, c.ebp);
                    c.ecx += 4;
                } while (--c.eax != 0);
                c.ebp = 0;
            }
            c.ecx = R32_scr_builtins(s + 0x10);
            c.ebx -= c.edi;
            c.ecx += c.edi;
            W32_scr_builtins(s + 0x10, c.ecx);
            if (c.ebx != 0 && R32_scr_builtins(c.esi + 0xFC) == 0) {
                block(0x002F6718);
                W32_scr_builtins(c.esi + 0xFC, c.eax);
            }
            c.eax = c.esi;
            c.esi = R32_scr_builtins(c.esi + 0xFC);
        } while (c.ebx != 0);
        if (c.eax != 0) W32_scr_builtins(c.eax + 0xFC, 0);
    }
    if (c.esi != 0) {
        do {
            c.ecx = R32_scr_builtins(0x0095F490);
            c.eax = c.esi;
            c.esi = R32_scr_builtins(c.esi + 0xFC);
            Raw_scr_builtins(0x00044910, {c.eax}, 0x002F6764);
        } while (c.esi != 0);
        c.eax = R32_scr_builtins(s + 0x14);
        c.ecx = R32_scr_builtins(esp0 + 4);
        W32_scr_builtins(c.ecx + 4, c.eax);
    } else {
        c.edx = R32_scr_builtins(s + 0x14);
        c.eax = R32_scr_builtins(esp0 + 4);
        W32_scr_builtins(c.eax + 4, c.edx);
    }
    c.edi = edi0, c.esi = esi0, c.ebp = ebp0, c.ebx = ebx0;
    c.esp = esp0 + 8;
}

// Scr_EntityAddNotify (handle, name): a live handle's entity gets a notify of that name (a 0x20-byte node from the
// pool at 0x95f494, made by 0x2ffa60) at the end of the current thread's (0x8dda2c) list (+0x20, count +0x18),
// unless 0x2fc3c0 finds it there already; the thread is first brought up to date (0x42460) when its +0x14 is the
// frame's (0x95f49c +0x898)
void Scr_EntityAddNotify(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t ebx0 = c.ebx;
    W32_scr_builtins(esp0 - 4, c.ebx);
    c.ebx = R32_scr_builtins(esp0 + 4);
    c.eax = c.ebx & 0xFFF;
    auto out = [&]() {
        c.ebx = ebx0;
    };
    if (int32_t(c.eax) >= 0x540) return out();
    c.edx = R32_scr_builtins(c.eax * 8 + kEntityHandles + 4);
    c.ecx = c.ebx >> 12;
    if (c.ecx != c.edx) return out();
    c.eax = R32_scr_builtins(c.eax * 8 + kEntityHandles);
    if (c.eax == 0) return out();
    c.edx = R32_scr_builtins(0x0095F49C);
    c.ecx = R32_scr_builtins(c.edx + 0x898);
    const uint32_t edi0 = c.edi, esi0 = c.esi;
    W32_scr_builtins(esp0 - 8, c.edi);
    c.esp = esp0 - 8;
    c.edi = R32_scr_builtins(0x008DDA2C);
    c.eax = R32_scr_builtins(c.edi + 0x14);
    if (c.eax == c.ecx) Raw_scr_builtins(0x00042460, {}, 0x00300801);
    W32_scr_builtins(esp0 - 12, c.esi);
    c.esp = esp0 - 12;
    c.esi = R32_scr_builtins(esp0 + 8);
    c.edx = c.edi;
    Raw_scr_builtins(0x002FC3C0, {}, 0x0030080D);
    if ((c.eax & 0xFF) == 0) {
        c.ecx = R32_scr_builtins(0x0095F494);
        Raw_scr_builtins(0x00044850, {0x20, 0}, 0x00300820);
        if (c.eax != 0) {
            const uint32_t node = c.eax;
            c.eax = 3;
            c.edx = c.esi;
            Raw_scr_builtins(0x002FFA60, {node, c.ebx}, 0x00300832);
        } else {
            c.eax = 0;
        }
        c.eax += 4;
        c.ecx = c.edi + 0x20;
        W32_scr_builtins(c.eax, c.ecx);
        c.ecx = R32_scr_builtins(c.edi + 0x24);
        W32_scr_builtins(c.eax + 4, c.ecx);
        W32_scr_builtins(c.ecx, c.eax);
        W32_scr_builtins(c.edi + 0x24, c.eax);
        W32_scr_builtins(c.edi + 0x18, R32_scr_builtins(c.edi + 0x18) + 1);
    }
    c.esi = esi0, c.edi = edi0;
    c.esp = esp0;
    out();
}

// Scr_EntityDropToTeam (handle): a live handle's entity of team 0x97a784 or 0x97a788 (+0x260) is unlinked
// (+0x10 |= 2, +0x134 cleared) and linked again (SV_LinkEntity, 0x2d7fe0); one of team 0x97a78c is left alone; any
// other team is an error message (0x2a93d0 with 0x831e60 in place of the handle; the game's tail call)
void Scr_EntityDropToTeam(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.ecx = R32_scr_builtins(esp0 + 4);
    c.eax = c.ecx & 0xFFF;
    if (int32_t(c.eax) >= 0x540) return;
    c.edx = R32_scr_builtins(c.eax * 8 + kEntityHandles + 4);
    c.ecx >>= 12;
    if (c.ecx != c.edx) return;
    const uint32_t edi0 = c.edi;
    W32_scr_builtins(esp0 - 4, c.edi);
    c.edi = R32_scr_builtins(c.eax * 8 + kEntityHandles);
    if (c.edi != 0) {
        c.ecx = R32_scr_builtins(0x0097A784);
        c.eax = R32_scr_builtins(c.edi + 0x260);
        const bool a = c.eax == c.ecx;
        c.ecx = R32_scr_builtins(0x0097A78C);
        if (a || c.eax == R32_scr_builtins(0x0097A788)) {
            if (c.eax != c.ecx) {
                c.eax = R32_scr_builtins(c.edi + 0x10) | 2;
                W32_scr_builtins(c.edi + 0x134, 0);
                W32_scr_builtins(c.edi + 0x10, c.eax);
                c.esp = esp0 - 4;
                Raw_scr_builtins(0x002D7FE0, {}, 0x003026B8);
                c.esp = esp0;
            }
        } else if (c.eax != c.ecx) {
            c.edi = edi0;
            W32_scr_builtins(esp0 + 4, 0x00831E60);
            Tail(0x002A93D0);
            return;
        }
    }
    c.edi = edi0;
}

// Scr_EntitySetOrigin (entity, -, the position's address): the position as the entity's trajectory base (+0x20)
// and current origin (+0x140), its delta (+0x2c) and trajectory type (+0x14..) cleared; its physics body (+0x244)
// gets +0x5a cleared, and a linked entity (+0xd0) is linked again (SV_LinkEntity)
void Scr_EntitySetOrigin(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32_scr_builtins(esp0 + 0x0C);
    LoadSS_scr_builtins(c, 0, c.eax);
    LoadSS_scr_builtins(c, 1, c.eax + 4);
    LoadSS_scr_builtins(c, 2, c.eax + 8);
    Zero(c, 3);
    c.ecx = 0;
    const uint32_t edi0 = c.edi;
    W32_scr_builtins(esp0 - 4, c.edi);
    c.edi = R32_scr_builtins(esp0 + 4);
    const uint32_t e = c.edi;
    W32_scr_builtins(e + 0x20, c.xmm[0].u[0]);
    W32_scr_builtins(e + 0x24, c.xmm[1].u[0]);
    W32_scr_builtins(e + 0x28, c.xmm[2].u[0]);
    W32_scr_builtins(e + 0x14, 0);
    W32_scr_builtins(e + 0x18, 0);
    W32_scr_builtins(e + 0x1C, 0);
    W32_scr_builtins(e + 0x34, 0);
    W32_scr_builtins(e + 0x30, 0);
    W32_scr_builtins(e + 0x2C, 0);
    W32_scr_builtins(e + 0x140, c.xmm[0].u[0]);
    W32_scr_builtins(e + 0x144, c.xmm[1].u[0]);
    W32_scr_builtins(e + 0x148, c.xmm[2].u[0]);
    c.eax = R32_scr_builtins(e + 0x244);
    if (c.eax != 0) kernel::G<uint8_t>(c.eax + 0x5A) = 0;
    if (R32_scr_builtins(e + 0xD0) != 0) {
        c.esp = esp0 - 4;
        Raw_scr_builtins(0x002D7FE0, {}, 0x00302A75);
        c.esp = esp0;
    }
    c.edi = edi0;
}

// Scr_EntityPrintModel (handle): for a live handle's entity, a message (0x2a93d0, format 0x8320b8) with its model
// name (+0x25c's text, or none); an entity with flag 0x1000 (+0x2a4) has 0x2c5ef0 run instead (esi 0x95f4f4)
void Scr_EntityPrintModel(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t ent = EntityOfHandle(c, R32_scr_builtins(esp0 + 4));
    if (ent == 0) return;
    c.ecx = R32_scr_builtins(ent + 0x2A4);
    if ((c.ecx & 0x1000) != 0) {
        const uint32_t esi0 = c.esi;
        W32_scr_builtins(esp0 - 4, c.esi);
        c.esp = esp0 - 4;
        c.esi = R32_scr_builtins(0x0095F4F4);
        Raw_scr_builtins(0x002C5EF0, {}, 0x002FF18F);
        c.esi = esi0;
        c.esp = esp0;
        return;
    }
    c.eax = R32_scr_builtins(ent + 0x25C);
    if (c.eax != 0) {
        c.eax += 6;
        Raw_scr_builtins(0x002A93D0, {0x008320B8, c.eax}, 0x002FF16E);
    } else {
        c.eax = 0;
        Raw_scr_builtins(0x002A93D0, {0x008320B8, c.eax}, 0x002FF17F);
    }
}

// Scr_SetCvar (name, value): the value copied into a 1 KB frame buffer with '"' turned into '\'' (the copy is not
// used further), then the cvar made (Cvar_Get, flags 0x1000) and set (Cvar_Set2, forced)
void Scr_SetCvar(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t s = esp0 - 0x408;
    const uint32_t esi0 = c.esi, edi0 = c.edi;
    W32_scr_builtins(esp0 - 0x404, c.esi);
    W32_scr_builtins(s, c.edi);
    c.esp = s;
    c.edi = R32_scr_builtins(esp0 + 8);
    c.esi = c.edi;
    c.eax = s + 8;
    c.edx = 0;
    c.esi -= c.eax;
    do {
        c.ecx = s + 8 + c.edx;
        const uint8_t ch = kernel::G<uint8_t>(c.esi + c.ecx);
        c.eax = (c.eax & 0xFFFFFF00u) | ch;
        if (ch == 0) break;
        kernel::G<uint8_t>(c.ecx) = ch;
        if (ch == 0x22) kernel::G<uint8_t>(c.ecx) = 0x27;
        c.edx++;
    } while (int32_t(c.edx) < 0x400);
    c.esi = R32_scr_builtins(esp0 + 4);
    Raw_scr_builtins(0x0029C2D0, {c.esi, c.edi, 0x1000}, 0x002FF9A0);
    c.esp = s - 12;
    Raw_scr_builtins(0x0029C030, {c.esi, c.edi, 1}, 0x002FF9A9);
    c.edi = edi0, c.esi = esi0;
    c.esp = esp0;
}

// Scr_ClearObjective (index's address, name's address): the objective slot (0x7c bytes at 0x94ccb8) cleared; a
// name (the string's text, +6) that is not empty is looked up (0x2c39a0, ebx 0x40) and the result kept in +0x38
void Scr_ClearObjective(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32_scr_builtins(esp0 + 4);
    Zero(c, 0);
    c.ecx = R32_scr_builtins(esp0 + 8);
    const uint32_t esi0 = c.esi;
    W32_scr_builtins(esp0 - 4, c.esi);
    c.esp = esp0 - 4;
    c.esi = R32_scr_builtins(c.eax) * 0x7C;
    c.eax = 0;
    for (uint32_t o : {0x00u, 0x04u, 0x08u, 0x0Cu, 0x10u, 0x14u, 0x18u, 0x2Cu, 0x30u, 0x34u, 0x38u})
        W32_scr_builtins(c.esi + 0x0094CCB8 + o, 0);
    c.ecx = R32_scr_builtins(c.ecx);
    c.ecx = c.ecx != 0 ? c.ecx + 6 : 0;
    if (kernel::G<uint8_t>(c.ecx) != 0) {
        const uint32_t ebx0 = c.ebx;
        W32_scr_builtins(esp0 - 8, c.ebx);
        c.esp = esp0 - 8;
        c.ebx = 0x40;
        Raw_scr_builtins(0x002C39A0, {c.ecx, 0x293, 1, 0x00832888}, 0x00300620);
        c.ebx = ebx0;
        c.esp = esp0 - 4;
    }
    W32_scr_builtins(c.esi + 0x0094CCF0, c.eax);
    c.esi = esi0;
    c.esp = esp0;
}

// ScrNotify_ClearList (list; popped): each node of the list (+0x24, its head +0x28, count +0x20) unlinked; a node
// whose handle (+0x0c) is still a live entity goes on to that entity's free list (its +0x230 block, made from the
// pool at 0x95f570 by 0x2980f0 when it has none), any other has its object (+0x10) released (vtable +0, 1) and is
// freed into the pool at 0x95f56c
void ScrNotify_ClearList(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t ebx0 = c.ebx, ebp0 = c.ebp, esi0 = c.esi, edi0 = c.edi;
    W32_scr_builtins(esp0 - 0x14, c.ebx);
    W32_scr_builtins(esp0 - 0x18, c.ebp);
    c.ebp = R32_scr_builtins(esp0 + 4);
    W32_scr_builtins(esp0 - 0x1C, c.esi);
    c.esp = esp0 - 0x1C;
    c.esi = R32_scr_builtins(c.ebp + 0x24);
    W32_scr_builtins(esp0 - 0x10, c.esi);
    c.ebx = c.esi != 0 ? R32_scr_builtins(c.esi) : 0;
    c.eax = c.ebp + 0x28;
    if (c.esi != c.eax && c.ebx != 0) {
        const uint32_t s = esp0 - 0x20;
        W32_scr_builtins(s, c.edi);
        c.esp = s;
        bool first = true;
        do {
            if (!first) c.esi = R32_scr_builtins(s + 0x10);
            first = false;
            c.eax = c.ebx;
            if (c.ebx != 0) {
                W32_scr_builtins(s + 0x10, c.ebx);
                c.ebx = R32_scr_builtins(c.ebx);
            }
            c.ecx = R32_scr_builtins(c.esi);
            c.edx = R32_scr_builtins(c.esi + 4);
            W32_scr_builtins(c.ecx + 4, c.edx);
            c.ecx = R32_scr_builtins(c.esi);
            W32_scr_builtins(s + 0x1C, c.eax);
            c.eax = R32_scr_builtins(c.esi + 4);
            W32_scr_builtins(c.eax, c.ecx);
            W32_scr_builtins(c.ebp + 0x20, R32_scr_builtins(c.ebp + 0x20) - 1);
            c.ecx = R32_scr_builtins(c.esi + 0x0C);
            c.eax = c.ecx & 0xFFF;
            bool live = false;
            if (int32_t(c.eax) < 0x540) {
                c.edx = R32_scr_builtins(c.eax * 8 + kEntityHandles + 4);
                c.ecx >>= 12;
                if (c.ecx == c.edx) {
                    c.edi = R32_scr_builtins(c.eax * 8 + kEntityHandles);
                    live = c.edi != 0;
                }
            }
            if (live) {
                c.eax = R32_scr_builtins(c.edi + 0x230);
                if (c.eax == 0) {
                    c.ecx = R32_scr_builtins(0x0095F570);
                    Raw_scr_builtins(0x00044850, {0x2C, 0}, 0x002FE08A);
                    if (c.eax != 0) {
                        c.ecx = c.edi;
                        Raw_scr_builtins(0x002980F0, {}, 0x002FE095);
                    } else {
                        c.eax = 0;
                    }
                    W32_scr_builtins(c.edi + 0x230, c.eax);
                }
                c.eax = R32_scr_builtins(c.edi + 0x230) + 0x0C;
                c.edx = c.eax + 8;
                W32_scr_builtins(c.esi, c.edx);
                c.ecx = R32_scr_builtins(c.eax + 0x0C);
                W32_scr_builtins(c.esi + 4, c.ecx);
                W32_scr_builtins(c.ecx, c.esi);
                c.ecx = R32_scr_builtins(c.eax) + 1;
                W32_scr_builtins(c.eax + 0x0C, c.esi);
                W32_scr_builtins(c.eax, c.ecx);
            } else {
                c.ecx = R32_scr_builtins(c.esi + 0x10);
                if (c.ecx != 0) {
                    c.eax = R32_scr_builtins(c.ecx);
                    Raw_scr_builtins(R32_scr_builtins(c.eax), {1}, 0x002FE0CC);
                }
                c.ecx = R32_scr_builtins(0x0095F56C);
                W32_scr_builtins(c.esi + 0x10, 0);
                Raw_scr_builtins(0x00044910, {c.esi}, 0x002FE0DF);
            }
        } while (c.ebx != 0);
    }
    c.edi = edi0, c.esi = esi0, c.ebp = ebp0, c.ebx = ebx0;
    c.esp = esp0 + 8;
}
}  // namespace

DECOMP_FUNC(002F6400) {
    decomp::ScrWait_TickTime(ctx);
}
DECOMP_FUNC(002F6350) {
    decomp::ScrWait_Construct(ctx);
}
DECOMP_FUNC(002F4CA0) {
    decomp::ScrField_SetScaleSquared(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F4E60) {
    decomp::ScrField_SetFraction(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FA730) {
    decomp::Scr_EntitySetFlag400(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FAD70) {
    decomp::Scr_EntityHasPhysics(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FAE30) {
    decomp::Scr_EntityIsActive(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FAFF0) {
    decomp::ScrField_SetTextFromEntity(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FDA90) {
    decomp::Scr_GetCvarValue(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FDF40) {
    decomp::ScrObject_GetId(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FDF90) {
    decomp::ScrVar_Free(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F6600) {
    decomp::ScrText_Read(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F6670) {
    decomp::ScrText_Write(ctx);
}
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// Scr_EntitySetActorTime (handle, seconds): a live handle's entity with an actor (+0x240) has 0x24afe0 run on it
// (edi the actor, eax the seconds times 0x83eb9c (1000), truncated)
static void Scr_EntitySetActorTime(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F8F50 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8F54 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8F56 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8F9E;  // 002F8F60 jnl 0x002F8F9E
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8F62 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8F69 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8F9E;  // 002F8F6E jnz 0x002F8F9E
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8F70 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F8F9E;  // 002F8F79 jz 0x002F8F9E
    Push(c, c.edi);  // 002F8F7B push edi
    c.edi = R32(c.eax + 0x240u);  // 002F8F7C mov edi, [eax+0x240]
    if (c.edi != 0) {  // 002F8F84 jz 0x002F8F9D
        LoadSS(c, 0, R32(c.esp + 0xCu));  // 002F8F86 movss xmm0, dword ptr [esp+0x0C]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 002F8F8C mulss xmm0, [0x0083EB9C]
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002F8F94 cvttss2si eax, xmm0
        CallAt(c, 0x0024AFE0, 0x002F8F9D);  // 002F8F98 call 0x0024AFE0
    }
    c.edi = Pop(c);  // 002F8F9D pop edi
loc_002F8F9E:
    return Ret(c);  // 002F8F9E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002F8F50) { decomp::exact::Scr_EntitySetActorTime(ctx); }
namespace decomp::exact {
// Scr_EntitySetFlag2000000 (handle): the entity's flags (+0x2a4) get 0x2000000, when the handle is live
static void Scr_EntitySetFlag2000000(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9510 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9514 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9516 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9545;  // 002F9520 jnl 0x002F9545
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9522 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9529 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9545;  // 002F952E jnz 0x002F9545
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9530 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F9545;  // 002F9539 jz 0x002F9545
    W32(c.eax + 0x2A4u, R32(c.eax + 0x2A4u) | 0x2000000u);  // 002F953B or dword ptr [eax+0x2A4], 0x2000000
loc_002F9545:
    return Ret(c);  // 002F9545 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002F9510) { decomp::exact::Scr_EntitySetFlag2000000(ctx); }
namespace decomp::exact {
// Scr_EntityModelCall (handle, value): a live handle's entity with a model (+0x22c) goes on to 0x14610 (eax the
// value, edx the model; the game's tail call)
static void Scr_EntityModelCall(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9550 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9554 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9556 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F958E;  // 002F9560 jnl 0x002F958E
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9562 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9569 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F958E;  // 002F956E jnz 0x002F958E
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9570 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F958E;  // 002F9579 jz 0x002F958E
    c.edx = R32(c.eax + 0x22Cu);  // 002F957B mov edx, [eax+0x22C]
    if (c.edx == 0) goto loc_002F958E;  // 002F9583 jz 0x002F958E
    c.eax = R32(c.esp + 0x8u);  // 002F9585 mov eax, [esp+0x08]
    return Jump(c, 0x00014610);  // 002F9589 jmp 0x00014610
loc_002F958E:
    return Ret(c);  // 002F958E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002F9550) { decomp::exact::Scr_EntityModelCall(ctx); }
DECOMP_FUNC(003007B0) {
    decomp::Scr_EntityAddNotify(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00302640) {
    decomp::Scr_EntityDropToTeam(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00302A00) {
    decomp::Scr_EntitySetOrigin(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FF120) {
    decomp::Scr_EntityPrintModel(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FF950) {
    decomp::Scr_SetCvar(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(003005A0) {
    decomp::Scr_ClearObjective(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FDFF0) {
    decomp::ScrNotify_ClearList(ctx);
}

// ---- from scr_eh_small.cpp ----
// Small script functions with C++ exception frames: script strings got through the script imports, call records,
// key tables and key array maps, entity script fields and spawns. Each keeps the game's SEH frame (fs:[0]).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// ScrString_EqualsInt: whether a script string (second argument) equals the text of an integer (0x11ded0, 0x11d820), under its SEH frame
void ScrString_EqualsInt(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00119A20 push 0xFFFFFFFF
    Push(c, 0x33AFD8u);  // 00119A22 push 0x33AFD8
    c.eax = R32(c.fs_base);  // 00119A27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00119A2D push eax
    W32(c.fs_base, c.esp);  // 00119A2E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00119A35 push ecx
    c.eax = R32(c.esp + 0x18u);  // 00119A36 mov eax, [esp+0x18]
    Push(c, c.ebx);  // 00119A3A push ebx
    Push(c, c.eax);  // 00119A3B push eax
    c.ecx = c.esp + 0x8u;  // 00119A3C lea ecx, [esp+0x08]
    CallAt(c, 0x0011DED0, 0x00119A45);  // 00119A40 call 0x0011DED0
    c.ecx = R32(c.esp + 0x18u);  // 00119A45 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 00119A49 push eax
    Push(c, c.ecx);  // 00119A4A push ecx
    W32(c.esp + 0x18u, 0x0u);  // 00119A4B mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D820, 0x00119A58);  // 00119A53 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 00119A58 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00119A5B lea ecx, [esp+0x04]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00119A5F mov bl, al
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00119A61 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00119A6E);  // 00119A69 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00119A6E mov ecx, [esp+0x08]
    SetLow8(c.eax, (c.ebx & 0xFF));  // 00119A72 mov al, bl
    c.ebx = Pop(c);  // 00119A74 pop ebx
    W32(c.fs_base, c.ecx);  // 00119A75 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00119A7C add esp, 0x10
    return Ret(c);  // 00119A7F ret
}

// ScrString_AppendInt: the result (first argument) made from a text and an integer appended to it (0x11eb50, 0x11ec30); the result returned
void ScrString_AppendInt(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011A7D0 push 0xFFFFFFFF
    Push(c, 0x33DD41u);  // 0011A7D2 push 0x33DD41
    c.eax = R32(c.fs_base);  // 0011A7D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011A7DD push eax
    W32(c.fs_base, c.esp);  // 0011A7DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011A7E5 sub esp, 0x08
    c.eax = R32(c.esp + 0x1Cu);  // 0011A7E8 mov eax, [esp+0x1C]
    Push(c, c.esi);  // 0011A7EC push esi
    Push(c, c.eax);  // 0011A7ED push eax
    c.ecx = c.esp + 0x8u;  // 0011A7EE lea ecx, [esp+0x08]
    W32(c.esp + 0xCu, 0x0u);  // 0011A7F2 mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011EB50, 0x0011A7FF);  // 0011A7FA call 0x0011EB50
    c.ecx = R32(c.esp + 0x24u);  // 0011A7FF mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 0011A803 push ecx
    c.ecx = c.esp + 0x8u;  // 0011A804 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0x1u);  // 0011A808 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011EC30, 0x0011A815);  // 0011A810 call 0x0011EC30
    c.esi = R32(c.esp + 0x1Cu);  // 0011A815 mov esi, [esp+0x1C]
    c.edx = c.esp + 0x4u;  // 0011A819 lea edx, [esp+0x04]
    Push(c, c.edx);  // 0011A81D push edx
    c.ecx = c.esi;  // 0011A81E mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x0011A825);  // 0011A820 call 0x0011D5E0
    c.ecx = c.esp + 0x4u;  // 0011A825 lea ecx, [esp+0x04]
    W32(c.esp + 0x8u, 0x1u);  // 0011A829 mov dword ptr [esp+0x08], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011A831 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011A83B);  // 0011A836 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011A83B mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011A83F mov eax, esi
    c.esi = Pop(c);  // 0011A841 pop esi
    W32(c.fs_base, c.ecx);  // 0011A842 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011A849 add esp, 0x14
    return Ret(c);  // 0011A84C ret
}

// ScriptStringRep_New: a script string representation made for a C text: its length counted, a block of the length plus the header rounded to 32 bytes (0x2fb3d0) set up (0x11d540); 0 for an empty or null text
void ScriptStringRep_New(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0011EFC0 push 0xFFFFFFFF
    Push(c, 0x36B008u);  // 0011EFC2 push 0x36B008
    c.eax = R32(c.fs_base);  // 0011EFC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011EFCD push eax
    W32(c.fs_base, c.esp);  // 0011EFCE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011EFD5 push ecx
    Push(c, c.ebx);  // 0011EFD6 push ebx
    c.eax = c.esp + 0x4u;  // 0011EFD7 lea eax, [esp+0x04]
    Push(c, c.edi);  // 0011EFDB push edi
    W32(c.esp + 0x8u, c.eax);  // 0011EFDC mov [esp+0x08], eax
    c.ebx = R32(c.esp + 0x1Cu);  // 0011EFE0 mov ebx, [esp+0x1C]
    c.edi = 0u;  // 0011EFE4 xor edi, edi
    ua = c.ebx;
    W32(c.esp + 0x14u, 0x0u);  // 0011EFE8 mov dword ptr [esp+0x14], 0x00
    if (ua == 0) goto loc_0011F009;  // 0011EFF0 jz 0x0011F009
    ua = uint32_t(R8(c.ebx)); ub = 0x0u;
    c.eax = c.ebx;  // 0011EFF5 mov eax, ebx
    if (ua == ub) goto loc_0011F009;  // 0011EFF7 jz 0x0011F009
    c.esp = c.esp;  // 0011EFF9 lea esp, [esp]
loc_0011F000:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 0011F000 mov cl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 0011F003 inc eax
    c.edi = c.edi + 1u;  // 0011F004 inc edi
    if ((c.ecx & 0xFF) != 0) goto loc_0011F000;  // 0011F007 jnz 0x0011F000
loc_0011F009:
    Push(c, c.esi);  // 0011F009 push esi
    c.esi = c.edi + 0x27u;  // 0011F00A lea esi, [edi+0x27]
    c.esi = c.esi & 0xFFFFFFE0u;  // 0011F00D and esi, 0xFFFFFFE0
    Push(c, 0x4u);  // 0011F010 push 0x04
    Push(c, c.esi);  // 0011F012 push esi
    CallAt(c, 0x002FB3D0, 0x0011F018);  // 0011F013 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 0011F018 add esp, 0x08
    ua = c.eax;
    c.ecx = c.esi - 0x6u;  // 0011F01D lea ecx, [esi-0x06]
    c.esi = Pop(c);  // 0011F020 pop esi
    if (ua != 0) {  // 0011F021 jz 0x0011F03E
        Push(c, c.ebx);  // 0011F023 push ebx
        Push(c, c.edi);  // 0011F024 push edi
        Push(c, c.ecx);  // 0011F025 push ecx
        c.ecx = c.eax;  // 0011F026 mov ecx, eax
        CallAt(c, 0x0011D540, 0x0011F02D);  // 0011F028 call 0x0011D540
        c.edi = Pop(c);  // 0011F02D pop edi
        c.ebx = Pop(c);  // 0011F02E pop ebx
        c.ecx = R32(c.esp + 0x4u);  // 0011F02F mov ecx, [esp+0x04]
        W32(c.fs_base, c.ecx);  // 0011F033 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x10u;  // 0011F03A add esp, 0x10
        return Ret(c);  // 0011F03D ret
    }
    c.ecx = R32(c.esp + 0xCu);  // 0011F03E mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 0011F042 pop edi
    c.eax = 0u;  // 0011F043 xor eax, eax
    c.ebx = Pop(c);  // 0011F045 pop ebx
    W32(c.fs_base, c.ecx);  // 0011F046 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011F04D add esp, 0x10
    return Ret(c);  // 0011F050 ret
}

// ScrHandle_GetString2DB8: the script string the import 0x0922db8 gives for the handle at ecx, copied into the result (first argument) and the temporary released; the result returned (ret 4)
void ScrHandle_GetString2DB8(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011F7B0 push 0xFFFFFFFF
    Push(c, 0x36B0A1u);  // 0011F7B2 push 0x36B0A1
    c.eax = R32(c.fs_base);  // 0011F7B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011F7BD push eax
    W32(c.fs_base, c.esp);  // 0011F7BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011F7C5 sub esp, 0x08
    W32(c.esp, 0x0u);  // 0011F7C8 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 0011F7CF mov eax, [ecx]
    Push(c, c.esi);  // 0011F7D1 push esi
    Push(c, c.eax);  // 0011F7D2 push eax
    c.ecx = c.esp + 0xCu;  // 0011F7D3 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011F7D7 push ecx
    CallAt(c, R32(0x922DB8u), 0x0011F7DE);  // 0011F7D8 call [0x00922DB8]
    c.esp = c.esp + 0x8u;  // 0011F7DE add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 0011F7E1 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 0011F7E5 push eax
    c.ecx = c.esi;  // 0011F7E6 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 0011F7E8 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x0011F7F5);  // 0011F7F0 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 0011F7F5 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 0011F7F9 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011F801 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011F80B);  // 0011F806 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011F80B mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011F80F mov eax, esi
    c.esi = Pop(c);  // 0011F811 pop esi
    W32(c.fs_base, c.ecx);  // 0011F812 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011F819 add esp, 0x14
    return Ret(c, 0x4);  // 0011F81C ret 0x04
}

// ScrKeyTable_SetNew: a key table entry (0x28 bytes from 0x2fb3d0, made by 0x458f60) set under the key given (0x11ea10) (ret 8)
void ScrKeyTable_SetNew(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 001E49B0 push 0xFFFFFFFF
    Push(c, 0x3721BBu);  // 001E49B2 push 0x3721BB
    c.eax = R32(c.fs_base);  // 001E49B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E49BD push eax
    W32(c.fs_base, c.esp);  // 001E49BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001E49C5 push ecx
    Push(c, c.esi);  // 001E49C6 push esi
    Push(c, 0x4u);  // 001E49C7 push 0x04
    Push(c, 0x28u);  // 001E49C9 push 0x28
    c.esi = c.ecx;  // 001E49CB mov esi, ecx
    CallAt(c, 0x002FB3D0, 0x001E49D2);  // 001E49CD call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 001E49D2 add esp, 0x08
    W32(c.esp + 0x4u, c.eax);  // 001E49D5 mov [esp+0x04], eax
    ua = c.eax;
    W32(c.esp + 0x10u, 0x1u);  // 001E49DB mov dword ptr [esp+0x10], 0x01
    if (ua != 0) {  // 001E49E3 jz 0x001E49F3
        c.ecx = R32(c.esp + 0x1Cu);  // 001E49E5 mov ecx, [esp+0x1C]
        Push(c, c.ecx);  // 001E49E9 push ecx
        c.ecx = c.eax;  // 001E49EA mov ecx, eax
        CallAt(c, 0x00458F60, 0x001E49F1);  // 001E49EC call 0x00458F60
        goto loc_001E49F5;  // 001E49F1 jmp 0x001E49F5
    }
    c.eax = 0u;  // 001E49F3 xor eax, eax
loc_001E49F5:
    c.edx = R32(c.esp + 0x18u);  // 001E49F5 mov edx, [esp+0x18]
    Push(c, c.eax);  // 001E49F9 push eax
    Push(c, c.edx);  // 001E49FA push edx
    c.ecx = c.esi;  // 001E49FB mov ecx, esi
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 001E49FD mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011EA10, 0x001E4A0A);  // 001E4A05 call 0x0011EA10
    c.ecx = R32(c.esp + 0x8u);  // 001E4A0A mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 001E4A0E pop esi
    W32(c.fs_base, c.ecx);  // 001E4A0F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001E4A16 add esp, 0x10
    return Ret(c, 0x8);  // 001E4A19 ret 0x08
}
}  // namespace
}  // namespace

using namespace decomp;

DECOMP_FUNC(00119A20) { ScrString_EqualsInt(ctx); }
DECOMP_FUNC(0011A7D0) { ScrString_AppendInt(ctx); }
DECOMP_FUNC(0011EFC0) { ScriptStringRep_New(ctx); }
DECOMP_FUNC(0011F7B0) { ScrHandle_GetString2DB8(ctx); }
DECOMP_FUNC(001E49B0) { ScrKeyTable_SetNew(ctx); }

// ---- from scr_entity.cpp ----
// Script helpers around entities and their names: an entity's hashed name set, an entity's lazily made objects (by
// its handle), the level's "loaded_" notify, a weapon's model name hash, a name looked up in the level's name map,
// a cvar's text read into a script string.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx and edx as the game leaves them, calls are made at
// the game's stack depth, and argument slots the game reuses are written as the game writes them.
namespace decomp {
namespace {

// a call into recompiled code from the game's esp: every register as the game has it and left as the callee leaves
// it; the arguments pushed are taken off again (cdecl and callee-popped alike)
uint32_t Raw_scr_entity(uint32_t fn, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);  // calls return through the host stack
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
    return c.eax;
}

uint32_t R32_scr_entity(uint32_t a) { return kernel::R32(a); }
void W32_scr_entity(uint32_t a, uint32_t v) { kernel::W32(a, v); }

constexpr uint32_t kHashKeyNoCase_scr_entity = 0x00292FE0;  // Com_HashKeyNoCase (edx the text)
}  // namespace

// Scr_NotifyLoaded (name): the level entity (the client's +8) notified "loaded_<name>" when there is one
void Scr_NotifyLoaded(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi, edi0 = c.edi;
    const uint32_t str = esp0 - 4;  // the script string, the game's local (push ecx)
    W32_scr_entity(str, c.ecx);
    c.esp = esp0 - 0xC;
    c.ecx = str;
    Raw_scr_entity(0x0011EB50, {0x00832344});  // ScriptString_FromText "loaded_"
    c.eax = R32_scr_entity(esp0 + 4);
    c.ecx = str;
    Raw_scr_entity(0x0011EBC0, {c.eax});  // ScriptString_AppendText
    c.ecx = R32_scr_entity(0x0095F534);
    c.esi = R32_scr_entity(c.ecx + 8);
    if (c.esi != 0) {
        c.eax = R32_scr_entity(str);
        W32_scr_entity(esp0 - 0x10, c.ecx);  // a slot pushed, then the hash written into it
        c.edi = esp0 - 0x10;
        c.edx = c.eax != 0 ? c.eax + 6 : 0;
        c.esp = esp0 - 0x10;
        Raw_scr_entity(kHashKeyNoCase_scr_entity, {});
        W32_scr_entity(c.edi, c.eax);
        c.esp = esp0 - 0xC;
        Raw_scr_entity(0x002B75C0, {c.eax});  // Scr_Notify (esi the entity; the hash, ret 4)
    }
    c.ecx = str;
    Raw_scr_entity(0x0011D640, {});  // ScriptString_Release (ecx the string)
    c.ecx = R32_scr_entity(str);     // popped
    c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 4;
}

// Scr_GetWeaponModelHash (weapon index): the hash of the weapon's model name (+0x57c, through a tail call to
// Com_HashKeyNoCase); weapons 1.. are searched by their index (+4), and only the low byte of the position found is
// kept (so the first weapon is never found); an unknown index other than 0xfefefefe and the level's no weapon
// (0x97a86c) has its warning formatted (not printed). 0 when not found
void Scr_GetWeaponModelHash(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi, edi0 = c.edi;
    c.ecx = R32_scr_entity(0x0095F4D4);
    c.edx = R32_scr_entity(esp0 + 4);
    c.esi = R32_scr_entity(0x0095F4D8);
    c.eax = 0;
    bool found = false;
    if (int32_t(c.ecx) >= 0) {
        do {
            c.edi = R32_scr_entity(c.esi + c.eax * 4);
            if (c.edx == R32_scr_entity(c.edi + 4)) {
                found = true;
                break;
            }
            c.eax++;
        } while (int32_t(c.eax) <= int32_t(c.ecx));
    }
    if (!found) c.eax &= 0xFFFFFF00u;
    c.eax &= 0xFF;
    if (c.eax != 0) {
        c.eax = R32_scr_entity(c.esi + c.eax * 4);
        c.edx = R32_scr_entity(c.eax + 0x57C);
        c.esi = esi0, c.edi = edi0;
        c.esp = esp0;  // a tail call: the callee returns to the caller
        Raw_scr_entity(kHashKeyNoCase_scr_entity, {});
        c.esp = esp0 + 4;
        return;
    }
    c.esp = esp0 - 8;
    if (c.edx != 0xFEFEFEFEu && c.edx != R32_scr_entity(0x0097A86C)) Raw_scr_entity(0x002A93D0, {0x00832550, c.edx});  // va
    c.esi = esi0, c.edi = edi0;
    c.eax = 0;
    c.esp = esp0 + 4;
}

// Scr_LevelNameIndexLookup (name string): the name's text looked up in the level's name map (its +0x18, the map at
// +8; the key passed through the argument slot), and the table entry (+0x14) at the index found, at index 0 when it
// is out of range; 0 when there is no map or the name is not in it
void Scr_LevelNameIndexLookup(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, esi0 = c.esi;
    c.eax = R32_scr_entity(R32_scr_entity(esp0 + 4));
    c.eax = c.eax != 0 ? c.eax + 6 : 0;
    c.ecx = R32_scr_entity(0x0095F638);
    c.esi = R32_scr_entity(c.ecx + 0x18);
    if (c.esi == 0) {
        c.eax = 0;
    } else {
        c.edx = esp0 + 4;
        c.ebx = c.esi + 8;
        W32_scr_entity(esp0 + 4, c.eax);
        c.esp = esp0 - 8;
        Raw_scr_entity(0x000249A0, {c.edx});  // the map's find (ebx the map; the key's address, ret 4)
        c.ebx = ebx0;
        if (c.eax == 0) {
            c.eax = 0;
        } else {
            c.eax = R32_scr_entity(c.eax);
            if (c.eax >= R32_scr_entity(c.esi + 0x10)) c.eax = 0;
            c.ecx = R32_scr_entity(c.esi + 0x14);
            c.eax = R32_scr_entity(c.ecx + c.eax * 4);
        }
    }
    c.ebx = ebx0, c.esi = esi0;
    c.esp = esp0 + 4;
}

// Scr_GetCvarString (string, cvar name): the string set to the cvar's text (its first 127 characters, through a buffer
// on the stack), or to "" when there is no such cvar
void Scr_GetCvarString(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t buf = esp0 - 0x80;
    c.eax = R32_scr_entity(esp0 + 8);
    c.esp = buf;
    Raw_scr_entity(0x00299710, {c.eax});  // Cvar_FindVar
    if (c.eax == 0) {
        c.ecx = R32_scr_entity(esp0 + 4);
        kernel::G<uint8_t>(buf) = uint8_t(c.eax);
        c.eax = buf;
        Raw_scr_entity(0x0011DD20, {c.eax});  // ScriptString_SetText (ecx the string; ret 4)
    } else {
        c.ecx = R32_scr_entity(c.eax + 4);
        c.edx = buf;
        Raw_scr_entity(0x001EED80, {c.edx, c.ecx, 0x7F});  // strncpy
        c.ecx = R32_scr_entity(esp0 + 4);
        c.eax = buf;
        kernel::G<uint8_t>(buf + 0x7F) = 0;
        Raw_scr_entity(0x0011DD20, {c.eax});
    }
    c.esp = esp0 + 4;
}
}  // namespace
// the name on the stack (cdecl)
DECOMP_FUNC(002FB480) { decomp::Scr_NotifyLoaded(ctx); }
// the weapon index on the stack (cdecl)
DECOMP_FUNC(002FBB30) { decomp::Scr_GetWeaponModelHash(ctx); }
// the name string on the stack (cdecl)
DECOMP_FUNC(002FD840) { decomp::Scr_LevelNameIndexLookup(ctx); }
// the string and the cvar name on the stack (cdecl)
DECOMP_FUNC(002FDAB0) { decomp::Scr_GetCvarString(ctx); }

// ---- from scr_handles.cpp ----
// Script builtins and helpers that work on an entity by its handle (the low 12 bits index the handle table 0x97a968,
// {entity, serial} for 0x540 entities, the bits above must match the serial): an actor part check, a byte of the
// entity's render entity, the angles and origin of a tag, the actor's script flags and anim slot, and a few script
// side helpers around them (a string argument passed on as an empty script string, the music call, the anim tree
// update of every BRO function, two entity searches by field, the BRO import slots).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx and the SSE registers as the game leaves
// them, pushes land where the game's do, and calls are made at the game's stack depth with its return addresses.
namespace decomp {
namespace {
constexpr uint32_t kStrInit = 0x0011D5D0;  // the script string made from a text (ecx the string; text, popped)
constexpr uint32_t kStrFree = 0x0011D640;  // the script string released (ecx the string)

uint32_t R32_scr_handles(uint32_t a) { return kernel::R32(a); }
void W32_scr_handles(uint32_t a, uint32_t v) { kernel::W32(a, v); }

// a call with its arguments pushed below esp and the game's return address; registers as the callee leaves them,
// esp back where it was before the pushes
uint32_t Raw_scr_handles(uint32_t fn, std::initializer_list<uint32_t> args, uint32_t ret) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        W32_scr_handles(c.esp, *--p);
    }
    c.esp -= 4;
    W32_scr_handles(c.esp, ret);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
    return c.eax;
}
}  // namespace

// Scr_CallWithEmptyString (value): 0x2fd9b0 (value, &string) with a local script string made empty first and released
// after; ecx the local's word left as the game pops it
void Scr_CallWithEmptyString(X86Context& c) {
    const uint32_t esp0 = c.esp, local = esp0 - 4;
    W32_scr_handles(local, c.ecx);
    W32_scr_handles(esp0 - 8, 0);
    c.esp = esp0 - 8;
    c.ecx = local;
    Raw_scr_handles(kStrInit, {}, 0x002FF81C);
    c.esp = local;
    c.ecx = R32_scr_handles(esp0 + 4);
    c.eax = local;
    Raw_scr_handles(0x002FD9B0, {c.ecx, c.eax}, 0x002FF82A);
    c.ecx = local;
    Raw_scr_handles(kStrFree, {}, 0x002FF835);
    c.ecx = R32_scr_handles(local);
    c.esp = esp0;
}

// Scr_PlayMusic (&alias string): Music_Play of the string's text (0 for none), crossfade 0x95f4cc in eax
void Scr_PlayMusic(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32_scr_handles(R32_scr_handles(esp0 + 4));
    if (c.eax != 0) {
        c.eax += 6;
        const uint32_t name = c.eax;
        c.eax = R32_scr_handles(0x0095F4CC);
        Raw_scr_handles(0x002CE520, {name}, 0x00300798);
    } else {
        c.eax = 0;
        const uint32_t name = c.eax;
        c.eax = R32_scr_handles(0x0095F4CC);
        Raw_scr_handles(0x002CE520, {name}, 0x003007A6);
    }
    c.esp = esp0;
}

}  // namespace
DECOMP_FUNC(002FF810) {
    decomp::Scr_CallWithEmptyString(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00300780) {
    decomp::Scr_PlayMusic(ctx);
    decomp::ReturnCdecl(ctx);
}
namespace decomp::exact {
// Scr_CallWithAnimSlot (a0, a1, a2, a3, slot): when the slot's low word is not 0xffff, 0x307460 (a0, a1, a2, a3, slot,
// &string, slot's high word, 1) with a local script string made empty first; the string released after
static void Scr_CallWithAnimSlot(X86Context& c) {
    Push(c, c.ecx);  // 00307CF0 push ecx
    Push(c, 0x0u);  // 00307CF1 push 0x00
    c.ecx = c.esp + 0x4u;  // 00307CF3 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D5D0, 0x00307CFC);  // 00307CF7 call 0x0011D5D0
    c.eax = R32(c.esp + 0x18u);  // 00307CFC mov eax, [esp+0x18]
    if ((c.eax & 0xFFFF) != 0xFFFFu) {  // 00307D04 jz 0x00307D33
        Push(c, 0x1u);  // 00307D06 push 0x01
        c.ecx = c.eax;  // 00307D08 mov ecx, eax
        c.ecx = c.ecx & 0xFFFF0000u;  // 00307D0A and ecx, 0xFFFF0000
        Push(c, c.ecx);  // 00307D10 push ecx
        c.ecx = R32(c.esp + 0x18u);  // 00307D11 mov ecx, [esp+0x18]
        c.edx = c.esp + 0x8u;  // 00307D15 lea edx, [esp+0x08]
        Push(c, c.edx);  // 00307D19 push edx
        c.edx = R32(c.esp + 0x18u);  // 00307D1A mov edx, [esp+0x18]
        Push(c, c.eax);  // 00307D1E push eax
        c.eax = R32(c.esp + 0x24u);  // 00307D1F mov eax, [esp+0x24]
        Push(c, c.eax);  // 00307D23 push eax
        c.eax = R32(c.esp + 0x1Cu);  // 00307D24 mov eax, [esp+0x1C]
        Push(c, c.ecx);  // 00307D28 push ecx
        Push(c, c.edx);  // 00307D29 push edx
        Push(c, c.eax);  // 00307D2A push eax
        CallAt(c, 0x00307460, 0x00307D30);  // 00307D2B call 0x00307460
        c.esp = c.esp + 0x20u;  // 00307D30 add esp, 0x20
    }
    c.ecx = c.esp;  // 00307D33 lea ecx, [esp]
    CallAt(c, 0x0011D640, 0x00307D3B);  // 00307D36 call 0x0011D640
    c.ecx = Pop(c);  // 00307D3B pop ecx
    return Ret(c);  // 00307D3C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00307CF0) { decomp::exact::Scr_CallWithAnimSlot(ctx); }

// ---- from scr_native_small.cpp ----
// Small functions of the level scripts compiled to native code (0x120000-0x1E0000): field getters and setters by
// hash, threads started on objects, argument forwarders, and the vector and list helpers they share. They reach the
// script VM through its table of imports (0x922xxx).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code. The script functions have no names of their own: each is named for what
// it does.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (ifs and loops where it jumps).
namespace decomp {
namespace {
using namespace regs;

// ScrThread_Start5: script code: a thread object (vtable 0x824428) holding five argument words made and started (0x92216c)
void ScrThread_Start5(X86Context& c) {
    Push(c, 0x1Cu);  // 0017ADA0 push 0x1C
    CallAt(c, R32(0x922928u), 0x0017ADA8);  // 0017ADA2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017ADA8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0017ADAC add esp, 0x04
    // test eax, eax
    if (c.eax != 0) {  // 0017ADB1 jz 0x0017ADE9
        c.edx = R32(c.esp + 0x14u);  // 0017ADB3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0017ADB7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0017ADBA mov edx, [esp+0x1C]
        W32(c.eax, 0x824428u);  // 0017ADBE mov dword ptr [eax], 0x824428
        W32(c.eax + 0x8u, c.ecx);  // 0017ADC4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0017ADC7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0017ADC9 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0017ADCC mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0017ADD0 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0017ADD2 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 0017ADD5 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 0017ADD9 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 0017ADDB mov [eax+0x14], edx
        c.edx = R32(c.esp + 0x28u);  // 0017ADDE mov edx, [esp+0x28]
        c.edx = R32(c.edx);  // 0017ADE2 mov edx, [edx]
        W32(c.eax + 0x18u, c.edx);  // 0017ADE4 mov [eax+0x18], edx
    } else {
        c.eax = 0u;  // 0017ADE9 xor eax, eax
    }
    c.edx = R32(c.esp + 0x4u);  // 0017ADEB mov edx, [esp+0x04]
    Push(c, c.edx);  // 0017ADEF push edx
    c.edx = R32(c.esp + 0xCu);  // 0017ADF0 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0017ADF4 push eax
    c.eax = R32(c.esp + 0x18u);  // 0017ADF5 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0017ADF9 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0017ADFA mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0017ADFE push eax
    Push(c, c.ecx);  // 0017ADFF push ecx
    Push(c, c.edx);  // 0017AE00 push edx
    CallAt(c, R32(0x92216Cu), 0x0017AE07);  // 0017AE01 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0017AE07 add esp, 0x18
    return Ret(c);  // 0017AE0A ret
}

// ScrThread_Start9: script code: a thread object (vtable 0x824470) holding nine argument words made and started
void ScrThread_Start9(X86Context& c) {
    Push(c, 0x2Cu);  // 0017B0C0 push 0x2C
    CallAt(c, R32(0x922928u), 0x0017B0C8);  // 0017B0C2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017B0C8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0017B0CC add esp, 0x04
    // test eax, eax
    if (c.eax != 0) {  // 0017B0D1 jz 0x0017B12D
        c.edx = R32(c.esp + 0x14u);  // 0017B0D3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0017B0D7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0017B0DA mov edx, [esp+0x1C]
        W32(c.eax, 0x824470u);  // 0017B0DE mov dword ptr [eax], 0x824470
        W32(c.eax + 0x8u, c.ecx);  // 0017B0E4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0017B0E7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0017B0E9 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0017B0EC mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0017B0F0 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0017B0F2 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 0017B0F5 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 0017B0F9 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 0017B0FB mov [eax+0x14], edx
        c.edx = R32(c.esp + 0x28u);  // 0017B0FE mov edx, [esp+0x28]
        c.edx = R32(c.edx);  // 0017B102 mov edx, [edx]
        W32(c.eax + 0x18u, c.edx);  // 0017B104 mov [eax+0x18], edx
        c.edx = R32(c.esp + 0x2Cu);  // 0017B107 mov edx, [esp+0x2C]
        c.edx = R32(c.edx);  // 0017B10B mov edx, [edx]
        W32(c.eax + 0x1Cu, c.edx);  // 0017B10D mov [eax+0x1C], edx
        c.edx = R32(c.esp + 0x30u);  // 0017B110 mov edx, [esp+0x30]
        c.edx = R32(c.edx);  // 0017B114 mov edx, [edx]
        W32(c.eax + 0x20u, c.edx);  // 0017B116 mov [eax+0x20], edx
        c.edx = R32(c.esp + 0x34u);  // 0017B119 mov edx, [esp+0x34]
        c.edx = R32(c.edx);  // 0017B11D mov edx, [edx]
        W32(c.eax + 0x24u, c.edx);  // 0017B11F mov [eax+0x24], edx
        c.edx = R32(c.esp + 0x38u);  // 0017B122 mov edx, [esp+0x38]
        c.edx = R32(c.edx);  // 0017B126 mov edx, [edx]
        W32(c.eax + 0x28u, c.edx);  // 0017B128 mov [eax+0x28], edx
    } else {
        c.eax = 0u;  // 0017B12D xor eax, eax
    }
    c.edx = R32(c.esp + 0x4u);  // 0017B12F mov edx, [esp+0x04]
    Push(c, c.edx);  // 0017B133 push edx
    c.edx = R32(c.esp + 0xCu);  // 0017B134 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0017B138 push eax
    c.eax = R32(c.esp + 0x18u);  // 0017B139 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0017B13D push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0017B13E mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0017B142 push eax
    Push(c, c.ecx);  // 0017B143 push ecx
    Push(c, c.edx);  // 0017B144 push edx
    CallAt(c, R32(0x92216Cu), 0x0017B14B);  // 0017B145 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0017B14B add esp, 0x18
    return Ret(c);  // 0017B14E ret
}

// ScrThread_Start6: script code: a thread object (vtable 0x8244a0) holding six argument words made and started
void ScrThread_Start6(X86Context& c) {
    Push(c, 0x20u);  // 0017B270 push 0x20
    CallAt(c, R32(0x922928u), 0x0017B278);  // 0017B272 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017B278 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0017B27C add esp, 0x04
    // test eax, eax
    if (c.eax != 0) {  // 0017B281 jz 0x0017B2C2
        c.edx = R32(c.esp + 0x14u);  // 0017B283 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0017B287 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0017B28A mov edx, [esp+0x1C]
        W32(c.eax, 0x8244A0u);  // 0017B28E mov dword ptr [eax], 0x8244A0
        W32(c.eax + 0x8u, c.ecx);  // 0017B294 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0017B297 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0017B299 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0017B29C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0017B2A0 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0017B2A2 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 0017B2A5 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 0017B2A9 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 0017B2AB mov [eax+0x14], edx
        c.edx = R32(c.esp + 0x28u);  // 0017B2AE mov edx, [esp+0x28]
        c.edx = R32(c.edx);  // 0017B2B2 mov edx, [edx]
        W32(c.eax + 0x18u, c.edx);  // 0017B2B4 mov [eax+0x18], edx
        c.edx = R32(c.esp + 0x2Cu);  // 0017B2B7 mov edx, [esp+0x2C]
        c.edx = R32(c.edx);  // 0017B2BB mov edx, [edx]
        W32(c.eax + 0x1Cu, c.edx);  // 0017B2BD mov [eax+0x1C], edx
    } else {
        c.eax = 0u;  // 0017B2C2 xor eax, eax
    }
    c.edx = R32(c.esp + 0x4u);  // 0017B2C4 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0017B2C8 push edx
    c.edx = R32(c.esp + 0xCu);  // 0017B2C9 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0017B2CD push eax
    c.eax = R32(c.esp + 0x18u);  // 0017B2CE mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0017B2D2 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0017B2D3 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0017B2D7 push eax
    Push(c, c.ecx);  // 0017B2D8 push ecx
    Push(c, c.edx);  // 0017B2D9 push edx
    CallAt(c, R32(0x92216Cu), 0x0017B2E0);  // 0017B2DA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0017B2E0 add esp, 0x18
    return Ret(c);  // 0017B2E3 ret
}

// ScrThread_Start7: script code: a thread object (vtable 0x8244ac) holding seven argument words made and started
void ScrThread_Start7(X86Context& c) {
    Push(c, 0x24u);  // 0017B2F0 push 0x24
    CallAt(c, R32(0x922928u), 0x0017B2F8);  // 0017B2F2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017B2F8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0017B2FC add esp, 0x04
    // test eax, eax
    if (c.eax != 0) {  // 0017B301 jz 0x0017B34B
        c.edx = R32(c.esp + 0x14u);  // 0017B303 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0017B307 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0017B30A mov edx, [esp+0x1C]
        W32(c.eax, 0x8244ACu);  // 0017B30E mov dword ptr [eax], 0x8244AC
        W32(c.eax + 0x8u, c.ecx);  // 0017B314 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0017B317 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0017B319 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0017B31C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0017B320 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0017B322 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 0017B325 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 0017B329 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 0017B32B mov [eax+0x14], edx
        c.edx = R32(c.esp + 0x28u);  // 0017B32E mov edx, [esp+0x28]
        c.edx = R32(c.edx);  // 0017B332 mov edx, [edx]
        W32(c.eax + 0x18u, c.edx);  // 0017B334 mov [eax+0x18], edx
        c.edx = R32(c.esp + 0x2Cu);  // 0017B337 mov edx, [esp+0x2C]
        c.edx = R32(c.edx);  // 0017B33B mov edx, [edx]
        W32(c.eax + 0x1Cu, c.edx);  // 0017B33D mov [eax+0x1C], edx
        c.edx = R32(c.esp + 0x30u);  // 0017B340 mov edx, [esp+0x30]
        c.edx = R32(c.edx);  // 0017B344 mov edx, [edx]
        W32(c.eax + 0x20u, c.edx);  // 0017B346 mov [eax+0x20], edx
    } else {
        c.eax = 0u;  // 0017B34B xor eax, eax
    }
    c.edx = R32(c.esp + 0x4u);  // 0017B34D mov edx, [esp+0x04]
    Push(c, c.edx);  // 0017B351 push edx
    c.edx = R32(c.esp + 0xCu);  // 0017B352 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0017B356 push eax
    c.eax = R32(c.esp + 0x18u);  // 0017B357 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0017B35B push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0017B35C mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0017B360 push eax
    Push(c, c.ecx);  // 0017B361 push ecx
    Push(c, c.edx);  // 0017B362 push edx
    CallAt(c, R32(0x92216Cu), 0x0017B369);  // 0017B363 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0017B369 add esp, 0x18
    return Ret(c);  // 0017B36C ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(0017ADA0) { ScrThread_Start5(ctx); }
DECOMP_FUNC(0017B0C0) { ScrThread_Start9(ctx); }
DECOMP_FUNC(0017B270) { ScrThread_Start6(ctx); }
DECOMP_FUNC(0017B2F0) { ScrThread_Start7(ctx); }

// ---- from scr_regs.cpp ----
// Script-side helpers written register for register: field getters that hand a team's, a class's or a state's name
// to a script string, a free name slot filled with a name's hash, the script entity pool's allocation, a signed
// name hash, an anim tree lookup by name, the scripted entities' handle tests (an entity's script object, its
// sentient, its vehicle), the notify waits' checks and their list walks, a script string's field index, the game type
// and weapon name getters, small calls with a global in a register, a level sound alias, a string table lookup, a
// wait's constructor, the script threads' creation and the scripted anim calls.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx and edx as the game leaves them, pushes land where
// the game's do, and calls are made at the game's stack depth with its return addresses.
namespace decomp {
namespace {

uint32_t Raw_scr_regs(uint32_t fn, std::initializer_list<uint32_t> args, uint32_t ret) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, ret);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
    return c.eax;
}

uint32_t R32_scr_regs(uint32_t a) { return kernel::R32(a); }
void W32_scr_regs(uint32_t a, uint32_t v) { kernel::W32(a, v); }
uint8_t R8_scr_regs(uint32_t a) { return kernel::G<uint8_t>(a); }
void W8_scr_regs(uint32_t a, uint8_t v) { kernel::G<uint8_t>(a) = v; }
uint16_t R16_scr_regs(uint32_t a) { return kernel::G<uint16_t>(a); }
uint32_t SetLow(uint32_t reg, uint8_t b) { return (reg & ~0xFFu) | b; }
constexpr uint32_t kScrStringSet = 0x0011D600;   // a script string set from a text holder (ecx the string; popped)
constexpr uint32_t kScrStringSetText = 0x0011DD20;  // a script string set from a text (ecx the string; popped)
constexpr uint32_t kPoolAlloc = 0x00044850;      // a block from a pool (ecx the pool; size, flags; popped)
constexpr uint32_t kPoolFree = 0x00044910;       // a block given back to its pool (ecx the pool; popped)

// the entity of a handle (ecx) with the registers the game's inline lookup leaves (eax the slot, ecx the handle's
// serial when the slot is in range, edx the slot's serial), or 0 for a stale handle
uint32_t EntityOfHandle_scr_regs(X86Context& c) {
    c.eax = c.ecx & 0xFFF;
    if (int32_t(c.eax) >= 0x540) return 0;
    c.edx = R32_scr_regs(c.eax * 8 + kEntityHandles + 4);
    c.ecx >>= 12;
    if (c.ecx != c.edx) return 0;
    c.eax = R32_scr_regs(c.eax * 8 + kEntityHandles);
    return c.eax;
}

// ScrField_GetTeam (entity, _, string): the team's (+4, 1 to 4) name string (0x984cd0 on) set into the script string
void ScrField_GetTeam(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32_scr_regs(R32_scr_regs(esp0 + 4) + 4);
    c.eax--;
    if (c.eax > 3) return;
    // the game's jump table (0x2f4d30) picks the case
    switch (R32_scr_regs(0x002F4D30 + c.eax * 4)) {
    case 0x002F4CF4: c.ecx = R32_scr_regs(esp0 + 0x0C); Raw_scr_regs(kScrStringSet, {0x00984CD0}, 0x002F4D02); break;
    case 0x002F4D03: c.ecx = R32_scr_regs(esp0 + 0x0C); Raw_scr_regs(kScrStringSet, {0x00984CD4}, 0x002F4D11); break;
    case 0x002F4D12: c.ecx = R32_scr_regs(esp0 + 0x0C); Raw_scr_regs(kScrStringSet, {0x00984CD8}, 0x002F4D20); break;
    default: c.ecx = R32_scr_regs(esp0 + 0x0C); Raw_scr_regs(kScrStringSet, {0x00984CDC}, 0x002F4D2F); break;
    }
}

// ScrField_GetClassName (entity, _, string): the entity class's (+0x28) name (0x8d3948 table) as the string
void ScrField_GetClassName(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32_scr_regs(esp0 + 4);
    c.ecx = R32_scr_regs(c.eax + 0x28);
    c.edx = R32_scr_regs(c.ecx * 4 + 0x008D3948);
    c.ecx = R32_scr_regs(esp0 + 0x0C);
    Raw_scr_regs(kScrStringSetText, {c.edx}, 0x002F4D68);
}

// ScrField_GetStateName (entity, _, string): a state (+0x2c0) from 1 to 22 by its name (0x8d4d08, 16-byte entries),
// another nonzero one as 0x831f70; none leaves the string alone
void ScrField_GetStateName(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32_scr_regs(R32_scr_regs(esp0 + 4) + 0x2C0);
    if (c.eax == 0) return;
    if (int32_t(c.eax) > 0 && int32_t(c.eax) < 0x17) {
        c.ecx = R32_scr_regs(esp0 + 0x0C);
        c.eax <<= 4;
        c.eax = R32_scr_regs(c.eax + 0x008D4D08);
        Raw_scr_regs(kScrStringSetText, {c.eax}, 0x002F4DB8);
        return;
    }
    c.ecx = R32_scr_regs(esp0 + 0x0C);
    c.eax = 0x00831F70;
    Raw_scr_regs(kScrStringSetText, {c.eax}, 0x002F4DC8);
}

// NameSlot_Add (name, value): the first free slot of 0x927170 (52 of {hash, value}) given the name's lower-case
// rotate-left-5 xor hash and the value; none free ends in the debug break (0x42460, a tail jump)
void NameSlot_Add(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t esi0 = c.esi;
    W32_scr_regs(esp0 - 4, c.esi);
    c.esi = 0x00927170;
    c.eax = 0;
    while (R32_scr_regs(c.esi) != 0) {
        c.eax++;
        c.esi += 8;
        if (int32_t(c.eax) >= 0x34) {
            c.esi = esi0;
            Tail(0x00042460);
            return;
        }
    }
    c.edx = R32_scr_regs(esp0 + 4);
    c.ecx = 0;
    if (c.edx != 0) {
        c.eax = SetLow(c.eax, R8_scr_regs(c.edx));
        if (c.eax & 0xFF) {
            W32_scr_regs(esp0 - 8, c.edi);
            const uint32_t edi0 = c.edi;
            do {
                uint8_t al = uint8_t(c.eax);
                if (int8_t(al) >= 0x41 && int8_t(al) <= 0x5A) al = uint8_t(al + 0x20);
                c.eax = SetLow(c.eax, al);
                c.edi = c.ecx;
                c.edi >>= 27;
                c.ecx <<= 5;
                c.edi |= c.ecx;
                c.eax = uint32_t(int32_t(int8_t(al)));
                c.edi ^= c.eax;
                c.eax = SetLow(c.eax, R8_scr_regs(c.edx + 1));
                c.edx++;
                c.ecx = c.edi;
            } while (c.eax & 0xFF);
            c.edi = edi0;
        }
    }
    W32_scr_regs(c.esi, c.ecx);
    c.ecx = R32_scr_regs(esp0 + 8);
    W32_scr_regs(c.esi + 4, c.ecx);
    c.esi = esi0;
}

// Scr_EntityByHandleTail (handle, ...): the handle's entity passed on in eax to 0x2b7900 (a tail jump)
void Scr_EntityByHandleTail(X86Context& c) {
    c.ecx = R32_scr_regs(c.esp + 4);
    if (EntityOfHandle_scr_regs(c) == 0) return;
    Tail(0x002B7900);
}

// ScrField_SetName (entity, _, value holder): the script string at off set from the holder, and its name index
// (0x292fe0 of the text past its 6-byte header, or of none) stored next to it
void ScrField_SetNameAt(X86Context& c, uint32_t off, uint32_t ret1, uint32_t ret2, uint32_t ret3) {
    const uint32_t esp0 = c.esp;
    const uint32_t esi0 = c.esi, edi0 = c.edi;
    W32_scr_regs(esp0 - 4, c.esi);
    c.esi = R32_scr_regs(esp0 + 0x0C);
    W32_scr_regs(esp0 - 8, c.edi);
    c.edi = R32_scr_regs(esp0 + 4);
    c.esp = esp0 - 8;
    c.ecx = c.edi + off;
    Raw_scr_regs(kScrStringSet, {c.esi}, ret1);
    c.eax = R32_scr_regs(c.esi);
    if (c.eax != 0) {
        c.edx = c.eax + 6;
        Raw_scr_regs(0x00292FE0, {}, ret2);
    } else {
        c.edx = 0;
        Raw_scr_regs(0x00292FE0, {}, ret3);
    }
    W32_scr_regs(c.edi + off + 4, c.eax);
    c.edi = edi0, c.esi = esi0;
    c.esp = esp0;
}

// Scr_NotifyLevel (name): the level object's (0x8ddaa2c: list +0x28, set +0x2c) notify of the name (0x2f6670)
void Scr_NotifyLevel(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32_scr_regs(0x008DDA2C);
    c.ecx = c.eax + 0x2C;
    const uint32_t set = c.ecx;
    c.ecx = R32_scr_regs(c.eax + 0x28);
    c.eax = R32_scr_regs(esp0 + 4);
    Raw_scr_regs(0x002F6670, {set}, 0x002FBEB5);
}

// Scr_EntityNotify (handle, name, arg): the handle's entity's script object (+0x230) notified (0x29acb0); the name
// is copied over the handle's argument slot and passed by address. al 0 when there is no object
void Scr_EntityNotify(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.ecx = R32_scr_regs(esp0 + 4);
    c.eax = c.ecx;
    if (EntityOfHandle_scr_regs(c) != 0) {
        c.eax = R32_scr_regs(c.eax + 0x230);
        if (c.eax != 0) {
            c.ecx = R32_scr_regs(esp0 + 8);
            c.edx = R32_scr_regs(esp0 + 0x0C);
            W32_scr_regs(esp0 + 4, c.ecx);
            const uint32_t arg = c.edx;
            c.ecx = esp0 + 4;
            c.edx = c.eax;
            Raw_scr_regs(0x0029ACB0, {c.ecx, arg}, 0x002FBF0E);
            return;
        }
    }
    c.eax = SetLow(c.eax, 0);
}

// Scr_VehicleCall (handle, a, b): the handle's entity's vehicle (+0x234) passed (edx) to 0x2b6e50 with a and b; al 0
// when there is none
void Scr_VehicleCall(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.ecx = R32_scr_regs(esp0 + 4);
    c.eax = c.ecx;
    if (EntityOfHandle_scr_regs(c) != 0) {
        c.eax = R32_scr_regs(c.eax + 0x234);
        if (c.eax != 0) {
            c.ecx = R32_scr_regs(esp0 + 0x0C);
            c.edx = R32_scr_regs(esp0 + 8);
            const uint32_t a = c.edx;
            c.edx = c.eax;
            Raw_scr_regs(0x002B6E50, {a, c.ecx}, 0x002FDB66);
            return;
        }
    }
    c.eax = SetLow(c.eax, 0);
}

// ScrWaitAny_Check (ecx the wait, the notify; ret 4): a wait on up to four names (+0x18 on) of the entity (+0x14):
// each not yet seen (bit in +0x28) that the notify (+0x10 bit 7) matches (0x13df0) is either the end (no "all" flag
// +0x2c: done) or marked; all four seen is done too. Done: +0x0c set, the wait's result (+0x10) returned; a gone
// entity: +0x0c set, 3
void ScrWaitAny_Check(X86Context& c) {
    const uint32_t esp0 = c.esp;
    W32_scr_regs(esp0 - 4, c.ecx);
    W32_scr_regs(esp0 - 8, c.ebp);
    c.ebp = c.ecx;
    c.ecx = R32_scr_regs(c.ebp + 0x14);
    c.eax = c.ecx;
    if (EntityOfHandle_scr_regs(c) == 0) {
        W8_scr_regs(c.ebp + 0x0C, 1);
        c.eax = 3;
        c.ebp = R32_scr_regs(esp0 - 8);
        c.ecx = R32_scr_regs(esp0 - 4);
        c.esp = esp0 + 8;
        return;
    }
    const uint32_t s = esp0 - 0x14;
    c.ecx = R32_scr_regs(esp0 + 4);
    c.edx = R32_scr_regs(c.ecx + 0x10);
    W32_scr_regs(esp0 - 0x0C, c.ebx);
    c.edx >>= 7;
    W32_scr_regs(esp0 - 0x10, c.esi);
    W32_scr_regs(s, c.edi);
    c.esp = s;
    bool done = false;
    if (c.edx & 1) {
        c.eax = R32_scr_regs(c.eax + 0x230);
        W32_scr_regs(s + 0x10, c.eax);
        if (c.eax != 0) {
            c.ecx = 0;
            W32_scr_regs(s + 0x18, c.ecx);
            c.ebx = c.ebp + 0x18;
            for (;;) {
                if (R32_scr_regs(c.ebx) != 0) {
                    c.edi = R32_scr_regs(c.ebp + 0x28);
                    c.esi = 1u << (c.ecx & 31);
                    if (!(c.esi & c.edi)) {
                        c.edx = c.eax;
                        Raw_scr_regs(0x00013DF0, {c.ebx}, 0x002FC0BB);
                        if (c.eax & 0xFF) {
                            c.eax = SetLow(c.eax, R8_scr_regs(c.ebp + 0x2C));
                            if (!(c.eax & 0xFF)) {
                                done = true;
                                break;
                            }
                            c.edi |= c.esi;
                            W32_scr_regs(c.ebp + 0x28, c.edi);
                            W32_scr_regs(c.ebx, 0);
                        }
                    }
                }
                c.ecx = R32_scr_regs(s + 0x18);
                c.ecx++;
                c.ebx += 4;
                W32_scr_regs(s + 0x18, c.ecx);
                if (int32_t(c.ecx) >= 4) break;
                c.eax = R32_scr_regs(s + 0x10);
            }
            if (!done) {
                c.eax = R32_scr_regs(c.ebp + 0x28);
                c.eax &= 0x0F;
                done = (c.eax & 0xFF) == 0x0F;
            }
        }
    }
    c.edi = R32_scr_regs(s);
    c.esi = R32_scr_regs(s + 4);
    c.ebx = R32_scr_regs(s + 8);
    if (done) {
        c.eax = R32_scr_regs(c.ebp + 0x10);
        W8_scr_regs(c.ebp + 0x0C, 1);
    } else {
        c.eax = 0;
    }
    c.ebp = R32_scr_regs(esp0 - 8);
    c.ecx = R32_scr_regs(esp0 - 4);
    c.esp = esp0 + 8;
}

// ScrWaitOne_Check (ecx the wait, the notify; ret 4): a wait on one name (+0x18) of the entity (+0x14): the notify
// (+0x10 bit 7) matching it (0x13df0, the name copied over the argument) ends the wait (+0x0c set, its result +0x10);
// a gone entity: +0x0c set, 3
void ScrWaitOne_Check(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t esi0 = c.esi;
    W32_scr_regs(esp0 - 4, c.esi);
    c.esi = c.ecx;
    c.ecx = R32_scr_regs(c.esi + 0x14);
    c.eax = c.ecx;
    if (EntityOfHandle_scr_regs(c) == 0) {
        W8_scr_regs(c.esi + 0x0C, 1);
        c.eax = 3;
        c.esi = esi0;
        c.esp = esp0 + 8;
        return;
    }
    c.ecx = R32_scr_regs(esp0 + 4);
    c.edx = R32_scr_regs(c.ecx + 0x10);
    c.edx >>= 7;
    if (c.edx & 1) {
        c.eax = R32_scr_regs(c.eax + 0x230);
        if (c.eax != 0) {
            c.ecx = R32_scr_regs(c.esi + 0x18);
            c.edx = esp0 + 4;
            const uint32_t arg = c.edx;
            c.edx = c.eax;
            W32_scr_regs(esp0 + 4, c.ecx);
            c.esp = esp0 - 4;
            Raw_scr_regs(0x00013DF0, {arg}, 0x002FC216);
            c.esp = esp0;
            if (c.eax & 0xFF) {
                c.eax = R32_scr_regs(c.esi + 0x10);
                W8_scr_regs(c.esi + 0x0C, 1);
                c.esi = esi0;
                c.esp = esp0 + 8;
                return;
            }
        }
    }
    c.eax = 0;
    c.esi = esi0;
    c.esp = esp0 + 8;
}

// ScrWait_Destruct (esi the wait): vtable 0x831800; a wait still listed (+0x1c) is unlinked from its entity's
// script object's list (count +0x1c) when the entity is still there, and its node given back to the pool 0x95f498;
// then the base vtable 0x8317e4
void ScrWait_Destruct(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.edx = R32_scr_regs(c.esi + 0x1C);
    W32_scr_regs(c.esi, 0x00831800);
    if (c.edx != 0) {
        c.ecx = R32_scr_regs(c.esi + 0x14);
        c.eax = c.ecx & 0xFFF;
        if (int32_t(c.eax) < 0x540) {
            const uint32_t edi0 = c.edi;
            W32_scr_regs(esp0 - 4, c.edi);
            c.edi = R32_scr_regs(c.eax * 8 + kEntityHandles + 4);
            c.ecx >>= 12;
            if (c.ecx == c.edi) {
                c.eax = R32_scr_regs(c.eax * 8 + kEntityHandles);
                if (c.eax != 0) {
                    c.eax = R32_scr_regs(c.eax + 0x230);
                    if (c.eax != 0) {
                        c.ecx = R32_scr_regs(c.edx);
                        c.edi = R32_scr_regs(c.edx + 4);
                        W32_scr_regs(c.ecx + 4, c.edi);
                        c.ecx = R32_scr_regs(c.edx + 4);
                        c.edx = R32_scr_regs(c.edx);
                        W32_scr_regs(c.ecx, c.edx);
                        W32_scr_regs(c.eax + 0x1C, R32_scr_regs(c.eax + 0x1C) - 1);
                    }
                }
            }
            c.edi = edi0;
        }
        c.eax = R32_scr_regs(c.esi + 0x1C);
        c.ecx = R32_scr_regs(0x0095F498);
        Raw_scr_regs(kPoolFree, {c.eax}, 0x002FC294);
    }
    W32_scr_regs(c.esi, 0x008317E4);
}

// ScrObject_HasWait (edx the script object, esi the wait's owner): a listed wait (+0x1c list, head +0x20) of kind 3
// (+0x0c) for the owner (+0x14). Returns al
void ScrObject_HasWait(X86Context& c) {
    c.eax = R32_scr_regs(c.edx + 0x1C);
    c.ecx = c.eax != 0 ? R32_scr_regs(c.eax) : 0;
    c.edx += 0x20;
    if (c.eax != c.edx && c.ecx != 0) {
        c.edx = 3;
        do {
            if (R32_scr_regs(c.eax + 0x0C) == c.edx && R32_scr_regs(c.eax + 0x14) == c.esi) {
                c.eax = SetLow(c.eax, 1);
                return;
            }
            c.eax = c.ecx;
            c.ecx = R32_scr_regs(c.ecx);
        } while (c.ecx != 0);
    }
    c.eax = SetLow(c.eax, 0);
}

// ScrObject_RunWaits (esi the script object): with its entity (+0x08) there and not frozen (+0x10 bit 6), each
// listed wait (+0x1c, head +0x20) checked through its virtual (+4): 2 or 3 mark the object's flags (+0x10: 3 sets 8
// and 0x40; both set 4 and clear 0x10); a finished wait (+0x0c) is unlinked (count +0x18) and deleted. A gone or
// frozen entity sets 0x40 and 8, and 4 unless bit 0 is set
void ScrObject_RunWaits(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.ecx = R32_scr_regs(c.esi + 8);
    c.eax = c.ecx;
    c.esp = esp0 - 8;
    bool gone = EntityOfHandle_scr_regs(c) == 0;
    if (!gone) {
        c.eax = R32_scr_regs(c.esi + 0x10);
        c.eax >>= 6;
        gone = c.eax & 1;
    }
    if (gone) {
        c.edx = R32_scr_regs(c.esi + 0x10);
        c.edx |= 0x40;
        c.ecx = c.edx;
        c.ecx |= 8;
        c.eax = SetLow(c.eax, uint8_t(c.ecx));
        W32_scr_regs(c.esi + 0x10, c.edx);
        W32_scr_regs(c.esi + 0x10, c.ecx);
        if (!(c.eax & 1)) {
            c.eax = c.ecx;
            c.eax |= 4;
            W32_scr_regs(c.esi + 0x10, c.eax);
        }
        c.esp = esp0;
        return;
    }
    const uint32_t ebx0 = c.ebx, ebp0 = c.ebp;
    W32_scr_regs(esp0 - 0x0C, c.ebx);
    W32_scr_regs(esp0 - 0x10, c.ebp);
    c.ebp = R32_scr_regs(c.esi + 0x1C);
    c.ebx = c.ebp != 0 ? R32_scr_regs(c.ebp) : 0;
    c.ecx = c.esi + 0x20;
    if (c.ebp != c.ecx && c.ebx != 0) {
        const uint32_t edi0 = c.edi;
        W32_scr_regs(esp0 - 0x14, c.edi);
        c.esp = esp0 - 0x14;
        do {
            c.eax = c.ebp;
            c.ecx = c.ebx;
            if (c.ebx != 0) {
                c.ebp = c.ebx;
                c.ebx = R32_scr_regs(c.ebx);
            }
            c.edx = R32_scr_regs(c.eax - 4);
            c.edi = c.eax - 4;
            W32_scr_regs(esp0 - 4, c.ecx);
            c.ecx = c.edi;
            Raw_scr_regs(R32_scr_regs(c.edx + 4), {c.esi}, 0x002FC4BF);
            c.eax -= 2;
            bool both = c.eax == 0;
            if (!both) {
                c.eax--;
                if (c.eax == 0) {
                    c.ecx = R32_scr_regs(c.esi + 0x10);
                    c.ecx |= 8;
                    c.eax = c.ecx;
                    c.eax |= 0x40;
                    W32_scr_regs(c.esi + 0x10, c.ecx);
                    W32_scr_regs(c.esi + 0x10, c.eax);
                    both = true;
                }
            }
            if (both) {
                c.ecx = R32_scr_regs(c.esi + 0x10);
                c.ecx |= 4;
                c.eax = c.ecx;
                c.eax &= 0xFFFFFFEFu;
                W32_scr_regs(c.esi + 0x10, c.ecx);
                W32_scr_regs(c.esi + 0x10, c.eax);
            }
            c.eax = SetLow(c.eax, R8_scr_regs(c.edi + 0x0C));
            if (c.eax & 0xFF) {
                c.eax = R32_scr_regs(c.edi + 4);
                c.ecx = R32_scr_regs(c.edi + 8);
                W32_scr_regs(c.eax + 4, c.ecx);
                c.edx = R32_scr_regs(c.edi + 8);
                c.eax = R32_scr_regs(c.edi + 4);
                W32_scr_regs(c.edx, c.eax);
                W32_scr_regs(c.esi + 0x18, R32_scr_regs(c.esi + 0x18) - 1);
                c.edx = R32_scr_regs(c.edi);
                c.ecx = c.edi;
                Raw_scr_regs(R32_scr_regs(c.edx), {1}, 0x002FC50C);
            }
        } while (c.ebx != 0);
        c.edi = edi0;
    }
    c.ebp = ebp0, c.ebx = ebx0;
    c.esp = esp0;
}

// ScrString_GetFieldIndex (string, _, out): a string id's (+0x48: block in the top 7 bits, entry in the low 9) entry
// in the string table (0x95f4f4 blocks +8, entries +0x10, 128 bytes each); the id written out when it has one, else 0
void ScrString_GetFieldIndex(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t esi0 = c.esi;
    c.edx = R32_scr_regs(esp0 + 4);
    const uint16_t ax = R16_scr_regs(c.edx + 0x48);
    c.eax = (c.eax & 0xFFFF0000u) | ax;
    W32_scr_regs(esp0 - 4, c.esi);
    bool ok = false;
    if (ax != 0 && ax != 0xFFFF) {
        c.esi = R32_scr_regs(0x0095F4F4);
        c.ecx = uint16_t(ax >> 9);
        c.ecx--;
        c.ecx &= 0xFFFF;
        c.ecx = R32_scr_regs(c.esi + c.ecx * 4 + 8);
        if (c.ecx != 0) {
            c.esi = R32_scr_regs(c.ecx + 0x10);
            c.eax &= 0x1FF;
            c.eax <<= 7;
            c.eax += c.esi;
            W32_scr_regs(esp0 + 4, c.eax);
            ok = c.eax != 0;
        }
    }
    if (ok) {
        c.edx = R16_scr_regs(c.edx + 0x48);
        c.eax = R32_scr_regs(esp0 + 0x0C);
        W32_scr_regs(c.eax, c.edx);
    } else {
        c.ecx = R32_scr_regs(esp0 + 0x0C);
        W32_scr_regs(c.ecx, 0);
    }
    c.esi = esi0;
}

// Scr_PlayLevelSound (alias): the text "0x832338" with the alias appended in a frame string; with a sound list
// (0x95f534 +8) the result's name index (0x292fe0) passed to 0x2b75c0. The frame string freed
void Scr_PlayLevelAlias(X86Context& c) {
    const uint32_t esp0 = c.esp, str = esp0 - 4;
    const uint32_t esi0 = c.esi, edi0 = c.edi;
    W32_scr_regs(str, c.ecx);
    W32_scr_regs(esp0 - 8, c.esi);
    W32_scr_regs(esp0 - 0x0C, c.edi);
    c.esp = esp0 - 0x0C;
    c.ecx = str;
    Raw_scr_regs(0x0011EB50, {0x00832338}, 0x002FB431);
    c.eax = R32_scr_regs(esp0 + 4);
    c.ecx = str;
    Raw_scr_regs(0x0011EBC0, {c.eax}, 0x002FB43F);
    c.ecx = R32_scr_regs(0x0095F534);
    c.esi = R32_scr_regs(c.ecx + 8);
    if (c.esi != 0) {
        c.eax = R32_scr_regs(str);
        W32_scr_regs(esp0 - 0x10, c.ecx);
        c.esp = esp0 - 0x10;
        c.edi = c.esp;
        c.edx = c.eax != 0 ? c.eax + 6 : 0;
        Raw_scr_regs(0x00292FE0, {}, 0x002FB463);
        W32_scr_regs(c.edi, c.eax);
        Raw_scr_regs(0x002B75C0, {}, 0x002FB46A);  // its argument is the word just written; it pops it
        c.esp = esp0 - 0x0C;
    }
    c.ecx = str;
    Raw_scr_regs(0x0011D640, {}, 0x002FB473);
    c.edi = edi0, c.esi = esi0;
    c.ecx = R32_scr_regs(str);
    c.esp = esp0;
}

// Scr_StringTableLookup (a, b, c): the two strings' texts copied into script strings (one over b's argument), looked
// up (0x2b9c00 in the string table 0x95f4f4 with c), both freed. Returns the lookup's result
void Scr_StringTableLookup(X86Context& c) {
    const uint32_t esp0 = c.esp, loc = esp0 - 4;
    const uint32_t esi0 = c.esi;
    W32_scr_regs(loc, c.ecx);
    c.esp = loc;
    c.eax = R32_scr_regs(R32_scr_regs(esp0 + 8));
    c.eax = c.eax != 0 ? c.eax + 6 : 0;
    c.ecx = loc;
    Raw_scr_regs(0x0011EB50, {c.eax}, 0x002FAF5C);
    c.ecx = R32_scr_regs(esp0 + 4);
    c.eax = R32_scr_regs(c.ecx);
    c.eax = c.eax != 0 ? c.eax + 6 : 0;
    W32_scr_regs(esp0 - 8, c.esi);
    c.esp = esp0 - 8;
    c.ecx = esp0 + 8;
    Raw_scr_regs(0x0011EB50, {c.eax}, 0x002FAF78);
    c.edx = R32_scr_regs(esp0 + 0x0C);
    c.ecx = R32_scr_regs(0x0095F4F4);
    c.eax = loc;
    Raw_scr_regs(0x002B9C00, {c.ecx, esp0 + 8, c.edx}, 0x002FAF92);
    c.ecx = esp0 + 8;
    c.esi = c.eax;
    Raw_scr_regs(0x0011D640, {}, 0x002FAF9D);
    c.ecx = loc;
    Raw_scr_regs(0x0011D640, {}, 0x002FAFA6);
    c.eax = c.esi;
    c.esi = esi0;
    c.ecx = R32_scr_regs(loc);
    c.esp = esp0;
}

// ScrWait_Construct (this, handle; eax the kind, edx the name; ret 8): a wait {vtable 0x831800, kind, handle, name};
// a kind 3 wait on the "death"-like name (0x95fdfc) of a live entity is linked into the entity's script object
// (made from the pool 0x95f570 when it has none) through a node from the pool 0x95f498 (0x2fdf40). Returns this
void ScrWait_Construct3(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t ebp0 = c.ebp, edi0 = c.edi;
    c.ecx = R32_scr_regs(esp0 + 8);
    W32_scr_regs(esp0 - 4, c.ebp);
    c.ebp = R32_scr_regs(esp0 + 4);
    W32_scr_regs(esp0 - 8, c.edi);
    c.edi = 0;
    W32_scr_regs(c.ebp + 4, 0);
    W32_scr_regs(c.ebp + 8, 0);
    W8_scr_regs(c.ebp + 0x0C, 0);
    W32_scr_regs(c.ebp + 0x10, c.eax);
    W32_scr_regs(c.ebp, 0x00831800);
    W32_scr_regs(c.ebp + 0x14, c.ecx);
    W32_scr_regs(c.ebp + 0x18, c.edx);
    W32_scr_regs(c.ebp + 0x1C, 0);
    c.esp = esp0 - 8;
    if (c.eax == 3 && c.edx == R32_scr_regs(0x0095FDFC)) {
        c.eax = c.ecx & 0xFFF;
        if (int32_t(c.eax) < 0x540) {
            c.edx = R32_scr_regs(c.eax * 8 + kEntityHandles + 4);
            c.ecx >>= 12;
            if (c.ecx == c.edx) {
                const uint32_t esi0 = c.esi;
                W32_scr_regs(esp0 - 0x0C, c.esi);
                c.esi = R32_scr_regs(c.eax * 8 + kEntityHandles);
                if (c.esi != 0) {
                    const uint32_t ebx0 = c.ebx;
                    W32_scr_regs(esp0 - 0x10, c.ebx);
                    c.esp = esp0 - 0x10;
                    c.ebx = R32_scr_regs(c.esi + 0x230);
                    if (c.ebx == 0) {
                        c.ecx = R32_scr_regs(0x0095F570);
                        Raw_scr_regs(kPoolAlloc, {0x2C, 0}, 0x002FFAE7);
                        if (c.eax != 0) {
                            c.ecx = c.esi;
                            Raw_scr_regs(0x002980F0, {}, 0x002FFAF2);
                            c.ebx = c.eax;
                        } else {
                            c.ebx = 0;
                        }
                        W32_scr_regs(c.esi + 0x230, c.ebx);
                    }
                    c.ecx = R32_scr_regs(0x0095F498);
                    Raw_scr_regs(kPoolAlloc, {0x0C, 0}, 0x002FFB0C);
                    if (c.eax != 0) {
                        c.edi = R32_scr_regs(0x008DDA2C);
                        c.esi = c.eax;
                        Raw_scr_regs(0x002FDF40, {}, 0x002FFB1D);
                    } else {
                        c.eax = 0;
                    }
                    W32_scr_regs(c.ebp + 0x1C, c.eax);
                    c.ecx = c.ebx + 0x24;
                    W32_scr_regs(c.eax, c.ecx);
                    c.ecx = R32_scr_regs(c.ebx + 0x28);
                    W32_scr_regs(c.eax + 4, c.ecx);
                    W32_scr_regs(c.ecx, c.eax);
                    W32_scr_regs(c.ebx + 0x28, c.eax);
                    W32_scr_regs(c.ebx + 0x1C, R32_scr_regs(c.ebx + 0x1C) + 1);
                    c.ebx = ebx0;
                }
                c.esi = esi0;
            }
        }
    }
    c.edi = edi0;
    c.eax = c.ebp;
    c.ebp = ebp0;
    c.esp = esp0 + 0x0C;
}

// ScrThread_Create (_, _, _, a, b, keep): a script thread object (0x34 bytes from the pool 0x95f488: {a, b} at +8,
// flags +0x10 bit 0, an empty wait list +0x1c..+0x24) put on a thread list (vtable/list head, count); with keep, a
// handle from the handle table 0x8dd208 written over keep's argument and the thread put in its slot. Returns the
// thread's handle (+0x14)
void ScrThread_Create(X86Context& c, bool level) {
    const uint32_t esp0 = c.esp;
    const uint32_t ebx0 = c.ebx, esi0 = c.esi;
    c.ecx = R32_scr_regs(0x0095F488);
    W32_scr_regs(esp0 - 4, c.ebx);
    W32_scr_regs(esp0 - 8, c.esi);
    c.ebx = 0;
    c.esp = esp0 - 8;
    Raw_scr_regs(kPoolAlloc, {0x34, 0}, level ? 0x002FDC52 : 0x002FDD12);
    if (c.eax != 0) {
        c.ecx = R32_scr_regs(esp0 + 0x10);
        c.edx = R32_scr_regs(esp0 + 0x14);
        W32_scr_regs(c.eax, 0);
        W32_scr_regs(c.eax + 4, 0);
        W32_scr_regs(c.eax + 8, c.ecx);
        W32_scr_regs(c.eax + 0x0C, c.edx);
        W32_scr_regs(c.eax + 0x10, 0);
        W32_scr_regs(c.eax + 0x14, 0);
        c.ecx = c.eax + 0x20;
        W32_scr_regs(c.eax + 0x1C, c.ecx);
        W32_scr_regs(c.ecx, 0);
        W32_scr_regs(c.eax + 0x18, 0);
        c.edx = c.eax + 0x1C;
        W32_scr_regs(c.eax + 0x24, c.edx);
        W32_scr_regs(c.eax + 0x2C, 0);
        W32_scr_regs(c.eax + 0x30, 0);
        W32_scr_regs(c.eax + 0x10, R32_scr_regs(c.eax + 0x10) | 1);
        c.esi = c.eax;
    } else {
        c.esi = 0;
    }
    if (level) {
        W32_scr_regs(c.esi, 0x008DD1F0);
        c.eax = R32_scr_regs(0x008DD1F4);
        W32_scr_regs(c.esi + 4, c.eax);
        W32_scr_regs(c.eax, c.esi);
        c.edx = R32_scr_regs(0x008DD1E8);
        c.eax = SetLow(c.eax, R8_scr_regs(esp0 + 0x18));
        c.edx++;
        W32_scr_regs(0x008DD1F4, c.esi);
        W32_scr_regs(0x008DD1E8, c.edx);
        W32_scr_regs(0x008DDA30, c.esi);
        c.ecx = R32_scr_regs(c.esi + 0x10);
        c.ecx |= 0x800;
        W32_scr_regs(c.esi + 0x10, c.ecx);
    } else {
        W32_scr_regs(c.esi, 0x008DD1E0);
        c.eax = R32_scr_regs(0x008DD1E4);
        W32_scr_regs(c.esi + 4, c.eax);
        c.ecx = c.eax;
        c.eax = SetLow(c.eax, R8_scr_regs(esp0 + 0x18));
        W32_scr_regs(c.ecx, c.esi);
        c.ecx = R32_scr_regs(0x008DD1D8);
        c.ecx++;
        W32_scr_regs(0x008DD1E4, c.esi);
        W32_scr_regs(0x008DD1D8, c.ecx);
    }
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) {
        c.ebx = esp0 + 0x18;
        c.eax = 0x008DD208;
        Raw_scr_regs(0x000147E0, {}, level ? 0x002FDCDB : 0x002FDD8B);
        c.ecx = R32_scr_regs(c.eax);
        c.eax = c.ecx & 0xFF;
        if (int32_t(c.eax) < 0x100) W32_scr_regs(c.eax * 8 + 0x008DD228, c.esi);
        W32_scr_regs(c.esi + 0x14, c.ecx);
    }
    c.eax = R32_scr_regs(c.esi + 0x14);
    c.esi = esi0, c.ebx = ebx0;
    c.esp = esp0;
}

// the anim player of an entity: a turret-like entity (type 0xb) takes its owner's (+0x240 -> +0) player, made
// (0x2c4a00 with the anim set 0x987a90) when it has none; the player (+0x254) returned with eax the entity's
uint32_t EntityAnimPlayer(X86Context& c, uint32_t esp_call, uint32_t ret) {
    c.esi = R32_scr_regs(c.eax + 0x240);
    c.eax = R32_scr_regs(c.esi);
    c.ecx = R32_scr_regs(c.eax + 0x254);
    if (c.ecx == 0) {
        c.ecx = R32_scr_regs(0x00987A90);
        const uint32_t saved = c.esp;
        c.esp = esp_call;
        Raw_scr_regs(0x002C4A00, {c.eax, c.ecx}, ret);
        c.esp = saved;
        c.edx = R32_scr_regs(c.esi);
        W32_scr_regs(c.edx + 0x254, c.eax);
    }
    c.eax = R32_scr_regs(c.esi);
    return c.eax;
}

// Scr_PlayAnimBlend (handle, a, b, c, d, e, f, g): the handle's entity's anim player (none: nothing) given the anim
// (0x2cf330: b and c as words, d, e, f, a, 0, g's byte)
void Scr_PlayAnimBlend(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.ecx = R32_scr_regs(esp0 + 4);
    if (EntityOfHandle_scr_regs(c) == 0) return;
    c.ecx = R8_scr_regs(c.eax);
    c.ecx -= 0x0B;
    const uint32_t esi0 = c.esi;
    W32_scr_regs(esp0 - 4, c.esi);
    c.esp = esp0 - 4;
    if (c.ecx == 0) EntityAnimPlayer(c, esp0 - 4, 0x00301747);
    c.esi = R32_scr_regs(c.eax + 0x254);
    if (c.esi != 0) {
        c.ecx = R8_scr_regs(esp0 + 0x20);
        c.edx = R32_scr_regs(esp0 + 8);
        c.eax = R32_scr_regs(esp0 + 0x1C);
        const uint32_t flag = c.ecx, a = c.edx, f = c.eax;
        c.ecx = R32_scr_regs(esp0 + 0x18);
        c.edx = R32_scr_regs(esp0 + 0x14);
        c.eax = R16_scr_regs(esp0 + 0x10);
        const uint32_t cw = c.eax;
        c.eax = R16_scr_regs(esp0 + 0x0C);
        Raw_scr_regs(0x002CF330, {cw, c.edx, c.ecx, f, a, 0, flag}, 0x0030178A);
    }
    c.esi = esi0;
    c.esp = esp0;
}

// Scr_PlayAnim (handle, a, b, c, d, e): the handle's entity's anim player given the anim (0x2cf090: player, b, c, d,
// 0, 0, e's byte; a as a word in eax)
void Scr_PlayAnim(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.ecx = R32_scr_regs(esp0 + 4);
    if (EntityOfHandle_scr_regs(c) == 0) return;
    c.ecx = R8_scr_regs(c.eax);
    c.ecx -= 0x0B;
    if (c.ecx == 0) {
        const uint32_t esi0 = c.esi;
        W32_scr_regs(esp0 - 4, c.esi);
        EntityAnimPlayer(c, esp0 - 4, 0x0030196C);
        c.esi = esi0;
    } else {
        c.ecx -= 2;
    }
    c.edx = R8_scr_regs(esp0 + 0x18);
    c.ecx = R32_scr_regs(c.eax + 0x254);
    c.eax = R32_scr_regs(esp0 + 0x14);
    const uint32_t flag = c.edx, d = c.eax;
    c.edx = R32_scr_regs(esp0 + 0x10);
    c.eax = R32_scr_regs(esp0 + 0x0C);
    const uint32_t b = c.eax;
    c.eax = R16_scr_regs(esp0 + 8);
    Raw_scr_regs(0x002CF090, {c.ecx, b, c.edx, d, 0, 0, flag}, 0x003019A4);
}
}  // namespace
}  // namespace

DECOMP_FUNC(002F4CE0) {
    decomp::ScrField_GetTeam(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F4D50) {
    decomp::ScrField_GetClassName(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F4D90) {
    decomp::ScrField_GetStateName(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F4F90) {
    decomp::NameSlot_Add(ctx);
    decomp::ReturnCdecl(ctx);
}
namespace decomp::exact {
// Scr_IsActorAlive (handle): 1 when the handle's entity has an actor (+0x22c) without the dead flag (+0x9c bit 0)
static void Scr_IsActorAlive(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F94C0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F94C4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F94C6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F950A;  // 002F94D0 jnl 0x002F950A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F94D2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F94D9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F950A;  // 002F94DE jnz 0x002F950A
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F94E0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F950A;  // 002F94E9 jz 0x002F950A
    c.eax = R32(c.eax + 0x22Cu);  // 002F94EB mov eax, [eax+0x22C]
    if (c.eax == 0) goto loc_002F9504;  // 002F94F3 jz 0x002F9504
    if ((uint32_t(R8(c.eax + 0x9Cu)) & 0x1u) != 0) goto loc_002F9504;  // 002F94FC jnz 0x002F9504
    SetLow8(c.eax, 0x1u);  // 002F94FE mov al, 0x01
    c.eax = (c.eax & 0xFF);  // 002F9500 movzx eax, al
    return Ret(c);  // 002F9503 ret
loc_002F9504:
    SetLow8(c.eax, 0u);  // 002F9504 xor al, al
    c.eax = (c.eax & 0xFF);  // 002F9506 movzx eax, al
    return Ret(c);  // 002F9509 ret
loc_002F950A:
    c.eax = 0u;  // 002F950A xor eax, eax
    return Ret(c);  // 002F950C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002F94C0) { decomp::exact::Scr_IsActorAlive(ctx); }
DECOMP_FUNC(002FABF0) {
    decomp::Scr_EntityByHandleTail(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FBEA0) {
    decomp::Scr_NotifyLevel(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FBEC0) {
    decomp::Scr_EntityNotify(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FDB20) {
    decomp::Scr_VehicleCall(ctx);
    decomp::ReturnCdecl(ctx);
}
// the wait in ecx
DECOMP_FUNC(002FC030) {
    decomp::ScrWaitAny_Check(ctx);
}
DECOMP_FUNC(002FC1B0) {
    decomp::ScrWaitOne_Check(ctx);
}
// the wait in esi
DECOMP_FUNC(002FC230) {
    decomp::ScrWait_Destruct(ctx);
    decomp::ReturnCdecl(ctx);
}
// the object in edx, the owner in esi
DECOMP_FUNC(002FC3C0) {
    decomp::ScrObject_HasWait(ctx);
    decomp::ReturnCdecl(ctx);
}
// the object in esi
DECOMP_FUNC(002FC440) {
    decomp::ScrObject_RunWaits(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FD3C0) {
    decomp::ScrString_GetFieldIndex(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FB060) {
    decomp::ScrField_SetNameAt(ctx, 0x27C, 0x002FB076, 0x002FB084, 0x002FB094);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FB420) {
    decomp::Scr_PlayLevelAlias(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FAF40) {
    decomp::Scr_StringTableLookup(ctx);
    decomp::ReturnCdecl(ctx);
}
// the kind in eax, the name in edx
DECOMP_FUNC(002FFA60) {
    decomp::ScrWait_Construct3(ctx);
}
DECOMP_FUNC(002FDC40) {
    decomp::ScrThread_Create(ctx, true);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FDD00) {
    decomp::ScrThread_Create(ctx, false);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(003016F0) {
    decomp::Scr_PlayAnimBlend(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00301910) {
    decomp::Scr_PlayAnim(ctx);
    decomp::ReturnCdecl(ctx);
}

// ---- from scr_small2.cpp ----
// Small script functions, second batch: key tables, entity fields read by the script natives, script arrays, actor
// alertness threads and script call records.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// ScrKeyTable_Copy: a script key table (ecx) made a copy of the argument's: count and capacity, a new entry block (0x2fb3d0), each key copied and each value copied through the hook at 0x922e70 or 0x11daf0 (ret 4)
void ScrKeyTable_Copy(X86Context& c) {
    Push(c, c.ebx);  // 0011E870 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0011E871 mov ebx, [esp+0x08]
    c.eax = R32(c.ebx);  // 0011E875 mov eax, [ebx]
    Push(c, c.esi);  // 0011E877 push esi
    Push(c, c.edi);  // 0011E878 push edi
    c.edi = c.ecx;  // 0011E879 mov edi, ecx
    W32(c.edi, c.eax);  // 0011E87B mov [edi], eax
    c.eax = R32(c.ebx + 0x4u);  // 0011E87D mov eax, [ebx+0x04]
    W32(c.edi + 0x4u, c.eax);  // 0011E880 mov [edi+0x04], eax
    c.eax = c.eax << 3u;  // 0011E883 shl eax, 0x03
    Push(c, 0x4u);  // 0011E886 push 0x04
    Push(c, c.eax);  // 0011E888 push eax
    CallAt(c, 0x002FB3D0, 0x0011E88E);  // 0011E889 call 0x002FB3D0
    W32(c.edi + 0x8u, c.eax);  // 0011E88E mov [edi+0x08], eax
    c.eax = R32(c.edi);  // 0011E891 mov eax, [edi]
    c.esp = c.esp + 0x8u;  // 0011E893 add esp, 0x08
    c.esi = 0u;  // 0011E896 xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_0011E8FC;  // 0011E89A jbe 0x0011E8FC
    c.esp = c.esp;  // 0011E89C lea esp, [esp]
loc_0011E8A0:
    c.ecx = R32(c.ebx + 0x8u);  // 0011E8A0 mov ecx, [ebx+0x08]
    c.eax = R32(c.ecx + c.esi * 8);  // 0011E8A3 mov eax, [ecx+esi*8]
    c.edx = R32(c.edi + 0x8u);  // 0011E8A6 mov edx, [edi+0x08]
    W32(c.edx + c.esi * 8, c.eax);  // 0011E8A9 mov [edx+esi*8], eax
    c.eax = R32(0x922E70u);  // 0011E8AC mov eax, [0x00922E70]
    if (c.eax != 0) {  // 0011E8B3 jz 0x0011E8DC
        c.edx = R32(c.edi + 0x8u);  // 0011E8B5 mov edx, [edi+0x08]
        Push(c, 0x0u);  // 0011E8B8 push 0x00
        Push(c, 0x0u);  // 0011E8BA push 0x00
        c.ecx = c.esp + 0x18u;  // 0011E8BC lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0011E8C0 push ecx
        c.ecx = R32(c.edx + c.esi * 8);  // 0011E8C1 mov ecx, [edx+esi*8]
        Push(c, 0x0u);  // 0011E8C4 push 0x00
        Push(c, c.ecx);  // 0011E8C6 push ecx
        W32(c.esp + 0x24u, 0x0u);  // 0011E8C7 mov dword ptr [esp+0x24], 0x00
        CallAt(c, c.eax, 0x0011E8D1);  // 0011E8CF call eax
        c.eax = R32(c.esp + 0x24u);  // 0011E8D1 mov eax, [esp+0x24]
        c.esp = c.esp + 0x14u;  // 0011E8D5 add esp, 0x14
        if (c.eax != 0) goto loc_0011E8E1;  // 0011E8DA jnz 0x0011E8E1
    }
    c.eax = 0x11DAF0u;  // 0011E8DC mov eax, 0x11DAF0
loc_0011E8E1:
    c.edx = R32(c.ebx + 0x8u);  // 0011E8E1 mov edx, [ebx+0x08]
    c.ecx = R32(c.edx + c.esi * 8 + 0x4u);  // 0011E8E4 mov ecx, [edx+esi*8+0x04]
    Push(c, c.ecx);  // 0011E8E8 push ecx
    CallAt(c, c.eax, 0x0011E8EB);  // 0011E8E9 call eax
    c.edx = R32(c.edi + 0x8u);  // 0011E8EB mov edx, [edi+0x08]
    c.esp = c.esp + 0x4u;  // 0011E8EE add esp, 0x04
    W32(c.edx + c.esi * 8 + 0x4u, c.eax);  // 0011E8F1 mov [edx+esi*8+0x04], eax
    c.eax = R32(c.edi);  // 0011E8F5 mov eax, [edi]
    c.esi = c.esi + 1u;  // 0011E8F7 inc esi
    if (c.esi < c.eax) goto loc_0011E8A0;  // 0011E8FA jb 0x0011E8A0
loc_0011E8FC:
    c.eax = c.edi;  // 0011E8FC mov eax, edi
    c.edi = Pop(c);  // 0011E8FE pop edi
    c.esi = Pop(c);  // 0011E8FF pop esi
    c.ebx = Pop(c);  // 0011E900 pop ebx
    return Ret(c, 0x4);  // 0011E901 ret 0x04
}

// ScrObject_RemoveKey: the key table of the object the script import 0x9229e8 finds for ecx's handle has the argument removed (0x11e980) (ret 4)
void ScrObject_RemoveKey(X86Context& c) {
    c.ecx = R32(c.ecx);  // 0011EB30 mov ecx, [ecx]
    Push(c, c.ecx);  // 0011EB32 push ecx
    CallAt(c, R32(0x9229E8u), 0x0011EB39);  // 0011EB33 call [0x009229E8]
    c.esp = c.esp + 0x4u;  // 0011EB39 add esp, 0x04
    if (c.eax != 0) {  // 0011EB3E jz 0x0011EB47
        c.ecx = c.eax;  // 0011EB40 mov ecx, eax
        return Jump(c, 0x0011E980);  // 0011EB42 jmp 0x0011E980
    }
    return Ret(c, 0x4);  // 0011EB47 ret 0x04
}

// ScrArray_AppendEntityList: up to 0x400 entities the script import 0x9221cc lists appended to a script array (0x11f6a0 to reserve, 0x1e5ec0 for each; a 0 for a missing one)
void ScrArray_AppendEntityList(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = 0x1004u;  // 0011F1B0 mov eax, 0x1004
    CallAt(c, 0x001F0FB0, 0x0011F1BA);  // 0011F1B5 call 0x001F0FB0
    Push(c, c.ebx);  // 0011F1BA push ebx
    Push(c, c.esi);  // 0011F1BB push esi
    Push(c, c.edi);  // 0011F1BC push edi
    c.edi = R32(c.esp + 0x101Cu);  // 0011F1BD mov edi, [esp+0x101C]
    Push(c, 0x0u);  // 0011F1C4 push 0x00
    Push(c, 0x0u);  // 0011F1C6 push 0x00
    c.ecx = c.edi;  // 0011F1C8 mov ecx, edi
    CallAt(c, 0x0045D480, 0x0011F1CF);  // 0011F1CA call 0x0045D480
    c.ecx = R32(c.esp + 0x1018u);  // 0011F1CF mov ecx, [esp+0x1018]
    c.edx = R32(c.esp + 0x1014u);  // 0011F1D6 mov edx, [esp+0x1014]
    Push(c, 0x400u);  // 0011F1DD push 0x400
    c.eax = c.esp + 0x14u;  // 0011F1E2 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0011F1E6 push eax
    Push(c, c.ecx);  // 0011F1E7 push ecx
    Push(c, c.edx);  // 0011F1E8 push edx
    CallAt(c, R32(0x9221CCu), 0x0011F1EF);  // 0011F1E9 call [0x009221CC]
    c.ebx = c.eax;  // 0011F1EF mov ebx, eax
    c.eax = R32(c.edi + 0x8u);  // 0011F1F1 mov eax, [edi+0x08]
    c.esp = c.esp + 0x10u;  // 0011F1F4 add esp, 0x10
    c.eax = c.eax + c.ebx;  // 0011F1F7 add eax, ebx
    Push(c, c.eax);  // 0011F1F9 push eax
    c.ecx = c.edi;  // 0011F1FA mov ecx, edi
    CallAt(c, 0x0011F6A0, 0x0011F201);  // 0011F1FC call 0x0011F6A0
    c.esi = 0u;  // 0011F201 xor esi, esi
    if (int32_t(c.ebx) <= 0) goto loc_0011F236;  // 0011F205 jle 0x0011F236
    goto loc_0011F210;  // 0011F207 jmp 0x0011F210
loc_0011F210:
    c.eax = R32(c.esp + c.esi * 4 + 0x10u);  // 0011F210 mov eax, [esp+esi*4+0x10]
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0xCu, c.eax);  // 0011F217 mov [esp+0x0C], eax
    if (ua == ub) {  // 0011F21B jnz 0x0011F225
        W32(c.esp + 0xCu, 0x0u);  // 0011F21D mov dword ptr [esp+0x0C], 0x00
    }
    c.ecx = c.esp + 0xCu;  // 0011F225 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011F229 push ecx
    c.ecx = c.edi;  // 0011F22A mov ecx, edi
    CallAt(c, 0x001E5EC0, 0x0011F231);  // 0011F22C call 0x001E5EC0
    c.esi = c.esi + 1u;  // 0011F231 inc esi
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_0011F210;  // 0011F234 jl 0x0011F210
loc_0011F236:
    c.edi = Pop(c);  // 0011F236 pop edi
    c.esi = Pop(c);  // 0011F237 pop esi
    c.ebx = Pop(c);  // 0011F238 pop ebx
    c.esp = c.esp + 0x1004u;  // 0011F239 add esp, 0x1004
    return Ret(c);  // 0011F23F ret
}

// ScrArray_AppendList: the same for the list from the script import 0x9221d0, appended through 0x11f6f0 and 0x45c550
void ScrArray_AppendList(X86Context& c) {
    c.eax = 0x1004u;  // 0011F320 mov eax, 0x1004
    CallAt(c, 0x001F0FB0, 0x0011F32A);  // 0011F325 call 0x001F0FB0
    Push(c, c.ebx);  // 0011F32A push ebx
    c.ebx = R32(c.esp + 0x1014u);  // 0011F32B mov ebx, [esp+0x1014]
    Push(c, c.edi);  // 0011F332 push edi
    Push(c, 0x0u);  // 0011F333 push 0x00
    Push(c, 0x0u);  // 0011F335 push 0x00
    c.ecx = c.ebx;  // 0011F337 mov ecx, ebx
    CallAt(c, 0x0045C4A0, 0x0011F33E);  // 0011F339 call 0x0045C4A0
    c.ecx = R32(c.esp + 0x1014u);  // 0011F33E mov ecx, [esp+0x1014]
    c.edx = R32(c.esp + 0x1010u);  // 0011F345 mov edx, [esp+0x1010]
    Push(c, 0x400u);  // 0011F34C push 0x400
    c.eax = c.esp + 0x10u;  // 0011F351 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0011F355 push eax
    Push(c, c.ecx);  // 0011F356 push ecx
    Push(c, c.edx);  // 0011F357 push edx
    CallAt(c, R32(0x9221D0u), 0x0011F35E);  // 0011F358 call [0x009221D0]
    c.edi = c.eax;  // 0011F35E mov edi, eax
    c.esp = c.esp + 0x10u;  // 0011F360 add esp, 0x10
    if (int32_t(c.edi) <= 0) goto loc_0011F39A;  // 0011F365 jle 0x0011F39A
    c.eax = R32(c.ebx + 0x8u);  // 0011F367 mov eax, [ebx+0x08]
    Push(c, c.esi);  // 0011F36A push esi
    c.eax = c.eax + c.edi;  // 0011F36B add eax, edi
    Push(c, c.eax);  // 0011F36D push eax
    c.ecx = c.ebx;  // 0011F36E mov ecx, ebx
    CallAt(c, 0x0011F6F0, 0x0011F375);  // 0011F370 call 0x0011F6F0
    c.esi = 0u;  // 0011F375 xor esi, esi
    if (int32_t(c.edi) <= 0) goto loc_0011F399;  // 0011F379 jle 0x0011F399
    goto loc_0011F380;  // 0011F37B jmp 0x0011F380
loc_0011F380:
    c.ecx = R32(c.esp + c.esi * 4 + 0x10u);  // 0011F380 mov ecx, [esp+esi*4+0x10]
    c.edx = c.esp + 0xCu;  // 0011F384 lea edx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0011F388 mov [esp+0x0C], ecx
    Push(c, c.edx);  // 0011F38C push edx
    c.ecx = c.ebx;  // 0011F38D mov ecx, ebx
    CallAt(c, 0x0045C550, 0x0011F394);  // 0011F38F call 0x0045C550
    c.esi = c.esi + 1u;  // 0011F394 inc esi
    if (int32_t(c.esi) < int32_t(c.edi)) goto loc_0011F380;  // 0011F397 jl 0x0011F380
loc_0011F399:
    c.esi = Pop(c);  // 0011F399 pop esi
loc_0011F39A:
    c.edi = Pop(c);  // 0011F39A pop edi
    c.ebx = Pop(c);  // 0011F39B pop ebx
    c.esp = c.esp + 0x1004u;  // 0011F39C add esp, 0x1004
    return Ret(c);  // 0011F3A2 ret
}

// PtrArray_Grow: a pointer array (ecx: data, capacity, count) grown to the capacity given when larger: a new block (0x11f660), the entries copied, the old block freed (0x2f5e10) (ret 4)
void PtrArray_Grow(X86Context& c) {
    Push(c, c.ebx);  // 0011F6A0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0011F6A1 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 0011F6A5 push esi
    c.esi = c.ecx;  // 0011F6A6 mov esi, ecx
    if (c.ebx <= R32(c.esi + 0x4u)) goto loc_0011F6E8;  // 0011F6AB jbe 0x0011F6E8
    c.eax = R32(c.esi + 0x8u);  // 0011F6AD mov eax, [esi+0x08]
    Push(c, c.edi);  // 0011F6B0 push edi
    Push(c, c.eax);  // 0011F6B1 push eax
    Push(c, c.ebx);  // 0011F6B2 push ebx
    CallAt(c, 0x0011F660, 0x0011F6B8);  // 0011F6B3 call 0x0011F660
    c.ecx = R32(c.esi + 0x8u);  // 0011F6B8 mov ecx, [esi+0x08]
    c.edi = c.eax;  // 0011F6BB mov edi, eax
    c.eax = 0u;  // 0011F6BD xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_0011F6D3;  // 0011F6C1 jbe 0x0011F6D3
loc_0011F6C3:
    c.ecx = R32(c.esi);  // 0011F6C3 mov ecx, [esi]
    c.edx = R32(c.ecx + c.eax * 4);  // 0011F6C5 mov edx, [ecx+eax*4]
    W32(c.edi + c.eax * 4, c.edx);  // 0011F6C8 mov [edi+eax*4], edx
    c.ecx = R32(c.esi + 0x8u);  // 0011F6CB mov ecx, [esi+0x08]
    c.eax = c.eax + 1u;  // 0011F6CE inc eax
    if (c.eax < c.ecx) goto loc_0011F6C3;  // 0011F6D1 jb 0x0011F6C3
loc_0011F6D3:
    c.eax = R32(c.esi);  // 0011F6D3 mov eax, [esi]
    if (c.eax != 0) {  // 0011F6D7 jz 0x0011F6E2
        Push(c, c.eax);  // 0011F6D9 push eax
        CallAt(c, 0x002F5E10, 0x0011F6DF);  // 0011F6DA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011F6DF add esp, 0x04
    }
    W32(c.esi, c.edi);  // 0011F6E2 mov [esi], edi
    W32(c.esi + 0x4u, c.ebx);  // 0011F6E4 mov [esi+0x04], ebx
    c.edi = Pop(c);  // 0011F6E7 pop edi
loc_0011F6E8:
    c.esi = Pop(c);  // 0011F6E8 pop esi
    c.ebx = Pop(c);  // 0011F6E9 pop ebx
    return Ret(c, 0x4);  // 0011F6EA ret 0x04
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(0011E870) { ScrKeyTable_Copy(ctx); }
DECOMP_FUNC(0011EB30) { ScrObject_RemoveKey(ctx); }
DECOMP_FUNC(0011F1B0) { ScrArray_AppendEntityList(ctx); }
DECOMP_FUNC(0011F320) { ScrArray_AppendList(ctx); }
DECOMP_FUNC(0011F6A0) { PtrArray_Grow(ctx); }

// ---- from script_string.cpp ----
// The game's script strings: a string is a pointer to a shared, counted text (+0 a short the game keeps, +2 its
// length, +4 its count of owners, the text from +6), freed through script memory (0x2f5e10) when its last owner
// lets go; and the tables of script keys (a count +0 and pairs of key and value at +8).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// the game's stack depth for the life of the scope (its pushes, or a call's return address)
struct StackDepth {
    uint32_t saved;
    explicit StackDepth(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~StackDepth() { t_ctx->esp = saved; }
};

constexpr uint32_t kScrFree = 0x002F5E10;  // script memory freed (cdecl, the block)

// a rep's count of owners dropped (the count is a dword, tested as a short); freed at 0 or below. eax as the code
// leaves it: the free's result, or `eax`
uint32_t RepRelease(uint32_t rep, uint32_t eax) {
    at<uint32_t>(rep, 4) = at<uint32_t>(rep, 4) - 1;
    if (int16_t(at<uint16_t>(rep, 4)) > 0) return eax;
    return Call(kScrFree, {rep});
}
}  // namespace

// a rep let go (ecx). eax as the code leaves it
uint32_t ScriptStringRep_Release(uint32_t rep) { return RepRelease(rep, t_ctx->eax); }

// a string (ecx) assigned another: the other's rep shared, then the old one let go; returns the string
uint32_t ScriptString_Assign(uint32_t self, uint32_t other) {
    StackDepth pushes(4);  // esi
    const uint32_t rep = at<uint32_t>(other, 0);
    const uint32_t old = at<uint32_t>(self, 0);
    at<uint32_t>(self, 0) = rep;
    if (rep != 0) at<uint32_t>(rep, 4) = at<uint32_t>(rep, 4) + 1;
    if (old != 0) RepRelease(old, 0);
    return self;
}

// a string (ecx) let go of its rep (the string itself kept). eax as the code leaves it
uint32_t ScriptString_Release(uint32_t self) {
    const uint32_t rep = at<uint32_t>(self, 0);
    if (rep == 0) return 0;
    return RepRelease(rep, rep);
}

// a string (ecx) emptied: a shared rep let go (the string left without one), one of its own cut to no text. eax as the
// code leaves it
uint32_t ScriptString_Clear(uint32_t self) {
    StackDepth pushes(4);  // esi
    const uint32_t rep = at<uint32_t>(self, 0);
    if (rep == 0) return 0;
    if (int16_t(at<uint16_t>(rep, 4)) > 1) {
        const uint32_t eax = RepRelease(rep, rep);
        at<uint32_t>(self, 0) = 0;
        return eax;
    }
    at<uint8_t>(rep, 6) = 0;
    at<uint16_t>(rep, 2) = 0;
    return rep;
}

// a rep made from a text of `length` with room for `capacity` (or the length when 0): script memory rounded as
// above, set up by ScriptStringRep_Init with the room as its short; 0 when memory runs out
uint32_t ScriptStringRep_Create(uint32_t text, uint32_t length, uint32_t capacity) {
    StackDepth push_edi(4);
    const uint32_t room = capacity != 0 ? capacity + 1 : length + 1;
    uint32_t bytes;
    uint32_t block;
    {
        StackDepth push_esi(4);
        bytes = (room + 0x26) & ~0x1Fu;
        block = Call(0x002FB3D0, {bytes, 4});
    }
    if (block == 0) return 0;
    return CallReg(&X86Context::ecx, block, 0x0011D540, {bytes - 6, length, text});
}
}  // namespace

// thiscall: the rep in ecx
DECOMP_FUNC(0011D5B0) {
    ctx.eax = decomp::ScriptStringRep_Release(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// thiscall: the string in ecx, the other (ret 4)
DECOMP_FUNC(0011D600) {
    ctx.eax = decomp::ScriptString_Assign(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// thiscall: the string in ecx
DECOMP_FUNC(0011D640) {
    ctx.eax = decomp::ScriptString_Release(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// thiscall: the string in ecx
DECOMP_FUNC(0011D660) {
    ctx.eax = decomp::ScriptString_Clear(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// cdecl: the text, its length and the room
DECOMP_FUNC(0011DCD0) {
    ctx.eax = decomp::ScriptStringRep_Create(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// ---- from script_string_ops.cpp ----
// Script string operations (set, append, substring, concatenation, trims) and the script key tables (a count +0, a
// capacity +4 and pairs of key and value at +8, each value let go through a destructor the script engine names).
// A string is a pointer to a shared, counted text: +0 its capacity (a short), +2 its length, +4 its count of owners
// (taken and dropped as a short here), the text from +6 (see script_string.cpp).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx and edx as the game leaves them, calls are made at
// the game's stack depth, and stack slots the game reuses (its argument slots) are written as the game writes them.
namespace decomp {
namespace {

constexpr uint32_t kRepCreate = 0x0011DCD0;   // ScriptStringRep_Create(text, length, room): a new rep (cdecl)
constexpr uint32_t kRepInit = 0x0011D540;     // ScriptStringRep_Init (ecx the rep; capacity, length, text; ret 0xc)
constexpr uint32_t kRepAppend = 0x0011D580;   // ScriptStringRep_Append (ecx the rep; text, length; ret 8)
constexpr uint32_t kRepRelease = 0x0011D5B0;  // ScriptStringRep_Release (ecx the rep)
constexpr uint32_t kScrAlloc = 0x002FB3D0;    // script memory allocated (cdecl: size, alignment)
constexpr uint32_t kStrchr = 0x001EF5E0;      // strchr (cdecl)
constexpr uint32_t kNop = 0x0011DB00;         // a destructor that does nothing (ret)
constexpr uint32_t kKeyDestructor = 0x00922E70;  // the script engine's query for a key's handlers (a function pointer)
constexpr uint32_t kKeyFromName = 0x009229E4;    // the script engine's key for a name (a function pointer)

// a call into recompiled code from the game's esp: every register as the game has it and left as the callee leaves
// it; the arguments pushed are taken off again (cdecl and callee-popped alike)
uint32_t Raw_script_string_ops(uint32_t fn, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);  // calls return through the host stack
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
    return c.eax;
}

uint32_t R32_script_string_ops(uint32_t a) { return kernel::R32(a); }
void W32_script_string_ops(uint32_t a, uint32_t v) { kernel::W32(a, v); }
uint16_t R16_script_string_ops(uint32_t a) { return kernel::G<uint16_t>(a); }
uint8_t B(uint32_t a) { return kernel::G<uint8_t>(a); }
void Low(uint32_t& r, uint8_t v) { r = (r & 0xFFFFFF00u) | v; }

// a rep's count of owners (a short) taken and dropped; dropped to 0 or below, the rep is freed (eax, ecx, edx as the
// free leaves them)
void Inc16(uint32_t a) { kernel::G<uint16_t>(a) = uint16_t(R16_script_string_ops(a) + 1); }
void DropRep(uint32_t rep) {
    kernel::G<uint16_t>(rep + 4) = uint16_t(R16_script_string_ops(rep + 4) - 1);
    if (int16_t(R16_script_string_ops(rep + 4)) <= 0) Raw_script_string_ops(kScrFree, {rep});
}

// the SEH frame the C++ helpers open (push -1; push the scope table; push fs:[0]; fs:[0] = esp), and its close
struct SehFrame {
    uint32_t link, old;
    SehFrame(uint32_t esp0, uint32_t scope_table) {
        X86Context& c = *t_ctx;
        old = R32_script_string_ops(c.fs_base);
        link = esp0 - 0xC;
        W32_script_string_ops(esp0 - 4, 0xFFFFFFFFu);
        W32_script_string_ops(esp0 - 8, scope_table);
        W32_script_string_ops(link, old);
        W32_script_string_ops(c.fs_base, link);
    }
    // the close: ecx the old link, as the game reloads it
    void Close() {
        X86Context& c = *t_ctx;
        c.ecx = R32_script_string_ops(link);
        W32_script_string_ops(c.fs_base, c.ecx);
    }
};
}  // namespace

// ScriptString_SetText (ecx the string; text): a rep owned by this string alone is written over when the text fits in
// it; otherwise a new rep of the text (a shared one let go first, an alone one after). Returns the string
void ScriptString_SetText(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, esi0 = c.esi, edi0 = c.edi;
    const uint32_t self = c.ecx, text = R32_script_string_ops(esp0 + 4);
    c.edi = self;
    c.ecx = R32_script_string_ops(self);
    bool create = true;
    if (c.ecx != 0) {
        if (R16_script_string_ops(c.ecx + 4) == 1) {
            create = false;
            c.esp = esp0 - 0xC;
            c.esi = text;
            c.eax = 0;
            if (c.esi != 0 && B(c.esi) != 0) {
                c.edx = c.esi;
                do {
                    Low(c.ebx, B(c.edx + 1));
                    c.edx++, c.eax++;
                } while ((c.ebx & 0xFF) != 0);
            }
            c.ebx = R16_script_string_ops(c.ecx);
            c.edx = c.eax + 1;
            if (c.edx < c.ebx) {
                // written over in place
                c.eax = c.ecx + 6;
                kernel::G<uint16_t>(c.ecx + 2) = 0;
                Low(c.ecx, B(c.esi));
                c.edx = c.esi;
                kernel::G<uint8_t>(c.eax) = uint8_t(c.ecx);
                while ((c.ecx & 0xFF) != 0) {
                    c.ecx = R32_script_string_ops(c.edi);
                    c.eax++, c.edx++;
                    kernel::G<uint16_t>(c.ecx + 2) = uint16_t(R16_script_string_ops(c.ecx + 2) + 1);
                    Low(c.ecx, B(c.edx));
                    kernel::G<uint8_t>(c.eax) = uint8_t(c.ecx);
                }
            } else {
                c.esi = Raw_script_string_ops(kRepCreate, {c.esi, c.eax, c.eax});
                c.eax = R32_script_string_ops(c.edi);
                DropRep(c.eax);
                W32_script_string_ops(c.edi, c.esi);
            }
        } else {
            c.esp = esp0 - 8;
            DropRep(c.ecx);
        }
    }
    if (create) {
        c.esp = esp0 - 8;
        c.edx = R32_script_string_ops(esp0 + 4);
        c.ecx = 0;
        if (c.edx != 0 && B(c.edx) != 0) {
            c.eax = c.edx;
            do {
                Low(c.ebx, B(c.eax + 1));
                c.eax++, c.ecx++;
            } while ((c.ebx & 0xFF) != 0);
        }
        W32_script_string_ops(c.edi, Raw_script_string_ops(kRepCreate, {c.edx, c.ecx, 0}));
    }
    c.eax = c.edi;
    c.ebx = ebx0, c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 8;
}

// ScriptString_AppendN (ecx the string; text, length): nothing for no text or no length; a string without a rep gets a
// new one; a rep with room, owned alone, has the text appended; otherwise a new rep of both (the old one let go)
void ScriptString_AppendN(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, ebp0 = c.ebp, esi0 = c.esi, edi0 = c.edi;
    c.eax = R32_script_string_ops(esp0 + 4);
    c.esi = c.ecx;
    if (c.eax != 0) {
        c.edi = R32_script_string_ops(esp0 + 8);
        if (c.edi != 0) {
            c.ecx = R32_script_string_ops(c.esi);
            if (c.ecx == 0) {
                c.esp = esp0 - 8;
                W32_script_string_ops(c.esi, Raw_script_string_ops(kRepCreate, {c.eax, c.edi, c.ecx}));
            } else {
                c.esp = esp0 - 0x10;
                c.eax = R16_script_string_ops(c.ecx + 2);
                c.ebp = R16_script_string_ops(c.ecx);
                c.edx = c.eax + c.edi;
                c.ebx = c.edx + 1;
                if (c.ebx >= c.ebp) {
                    c.ebx = Raw_script_string_ops(kRepCreate, {c.ecx + 6, c.eax, c.edx});
                    c.ecx = c.ebx;
                    c.eax = R32_script_string_ops(esp0 + 4);
                    Raw_script_string_ops(kRepAppend, {c.eax, c.edi});
                    c.eax = R32_script_string_ops(c.esi);
                    DropRep(c.eax);
                    W32_script_string_ops(c.esi, c.ebx);
                } else if (R16_script_string_ops(c.ecx + 4) == 1) {
                    c.edx = R32_script_string_ops(esp0 + 4);
                    Raw_script_string_ops(kRepAppend, {c.edx, c.edi});
                } else {
                    c.ebx = Raw_script_string_ops(kRepCreate, {c.ecx + 6, c.eax, c.edx});
                    c.ecx = c.ebx;
                    c.eax = R32_script_string_ops(esp0 + 4);
                    Raw_script_string_ops(kRepAppend, {c.eax, c.edi});
                    c.ecx = R32_script_string_ops(c.esi);
                    Raw_script_string_ops(kRepRelease, {});
                    W32_script_string_ops(c.esi, c.ebx);
                }
            }
        }
    }
    c.ebx = ebx0, c.ebp = ebp0, c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 0xC;
}

// ScriptString_Substr (ecx the string; out, start, count): a new string of count characters from start (clamped to
// the text) made in out, or none when the string is empty, start is past its end or count is 0; the character after
// the piece is cut to 0 while it is copied and kept meanwhile in the start argument's slot. Returns out
void ScriptString_Substr(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, ebp0 = c.ebp, esi0 = c.esi, edi0 = c.edi;
    const uint32_t out = R32_script_string_ops(esp0 + 4), self = c.ecx;
    c.esi = c.ecx;
    c.ecx = R32_script_string_ops(c.esi);
    bool none = true;
    if (c.ecx != 0) {
        c.edx = R16_script_string_ops(c.ecx + 2);
        c.eax = R32_script_string_ops(esp0 + 8);
        if (c.eax < c.edx) {
            c.edi = R32_script_string_ops(esp0 + 0xC);
            if (c.edi != 0) {
                none = false;
                c.ebx = c.eax + c.edi;
                if (c.ebx > c.edx) {
                    c.edx -= c.eax;
                    c.edi = c.edx;
                }
                c.ebp = c.eax + c.edi;
                Low(c.edx, B(c.ecx + c.ebp + 6));
                kernel::G<uint8_t>(c.ecx + c.ebp + 6) = 0;
                c.ecx = R32_script_string_ops(c.esi);
                c.esi = (c.edi + 0x27) & 0xFFFFFFE0u;
                kernel::G<uint8_t>(esp0 + 8) = uint8_t(c.edx);
                c.ebx = c.ecx + c.eax + 6;
                c.esp = esp0 - 0x18;
                Raw_script_string_ops(kScrAlloc, {c.esi, 4});
                c.esi += 0xFFFFFFFAu;
                if (c.eax != 0) {
                    c.ecx = c.eax;
                    Raw_script_string_ops(kRepInit, {c.esi, c.edi, c.ebx});
                } else {
                    c.eax = 0;
                }
                c.edx = self;  // from the game's local
                c.ecx = R32_script_string_ops(c.edx);
                Low(c.edx, B(esp0 + 8));
                kernel::G<uint8_t>(c.ecx + c.ebp + 6) = uint8_t(c.edx);
                c.ecx = out;
                W32_script_string_ops(c.ecx, c.eax);
                c.eax = c.ecx;
            }
        }
    }
    if (none) {
        c.eax = out;
        W32_script_string_ops(c.eax, 0);
    }
    c.ebx = ebx0, c.ebp = ebp0, c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 0x10;
}

// ScriptString_Concat (out, a, b): out made a string of a's text followed by b's; when one is empty out shares the
// other's rep (or has none). Returns out
uint32_t ScriptString_Concat(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi;
    const uint32_t out = R32_script_string_ops(esp0 + 4), a = R32_script_string_ops(esp0 + 8), b = R32_script_string_ops(esp0 + 0xC);
    c.esi = b;
    c.eax = R32_script_string_ops(c.esi);
    W32_script_string_ops(esp0 - 4, 0);
    bool b_empty = c.eax == 0;
    if (!b_empty) {
        c.edx = R16_script_string_ops(c.eax + 2);
        b_empty = c.edx == 0;
    }
    if (b_empty) {
        c.eax = out;
        W32_script_string_ops(c.eax, 0);
        c.ecx = R32_script_string_ops(a);
        if (c.ecx != 0) {
            W32_script_string_ops(c.eax, c.ecx);
            Inc16(c.ecx + 4);
        }
    } else {
        c.ecx = R32_script_string_ops(a);
        bool a_empty = c.ecx == 0;
        if (!a_empty) {
            c.eax = R16_script_string_ops(c.ecx + 2);
            a_empty = c.eax == 0;
        }
        if (a_empty) {
            c.eax = out;
            W32_script_string_ops(c.eax, 0);
            c.ecx = R32_script_string_ops(c.esi);
            if (c.ecx != 0) {
                W32_script_string_ops(c.eax, c.ecx);
                Inc16(c.ecx + 4);
            }
        } else {
            c.edx += c.eax;
            c.esp = esp0 - 8;
            c.ecx = Raw_script_string_ops(kRepCreate, {c.ecx + 6, c.eax, c.edx});
            c.eax = R32_script_string_ops(c.esi);
            c.edx = c.eax != 0 ? R16_script_string_ops(c.eax + 2) : 0;
            Raw_script_string_ops(kRepAppend, {c.eax != 0 ? c.eax + 6 : 0, c.edx});
            c.eax = out;
            W32_script_string_ops(c.eax, c.ecx);
        }
    }
    c.ecx = R32_script_string_ops(esp0 - 4);  // the game's local, popped into ecx
    c.esi = esi0;
    c.esp = esp0 + 4;
    return c.eax;
}

// ScriptString_FromText (ecx the string; text): the string given a new rep of the text (none for a null text, an
// empty one for ""), whatever it held before not let go. Returns the string
void ScriptString_FromText(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, esi0 = c.esi;
    c.edx = R32_script_string_ops(esp0 + 4);
    c.esi = c.ecx;
    c.ecx = 0;
    if (c.edx != 0) {
        if (B(c.edx) != 0) {
            c.eax = c.edx;
            do {
                Low(c.ebx, B(c.eax + 1));
                c.eax++, c.ecx++;
            } while ((c.ebx & 0xFF) != 0);
        }
        c.ebx = ebx0;
    }
    c.esp = esp0 - 4;
    W32_script_string_ops(c.esi, Raw_script_string_ops(kRepCreate, {c.edx, c.ecx, 0}));
    c.eax = c.esi;
    c.esi = esi0;
    c.esp = esp0 + 8;
}

// ScriptString_AppendText (ecx the string; text): the text appended through ScriptString_AppendN with its length.
// Returns the string
void ScriptString_AppendText(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, esi0 = c.esi;
    c.edx = R32_script_string_ops(esp0 + 4);
    c.esi = c.ecx;
    c.ecx = 0;
    if (c.edx != 0) {
        if (B(c.edx) != 0) {
            c.eax = c.edx;
            do {
                Low(c.ebx, B(c.eax + 1));
                c.eax++, c.ecx++;
            } while ((c.ebx & 0xFF) != 0);
        }
        c.ebx = ebx0;
    }
    c.esp = esp0 - 4;
    const uint32_t length = c.ecx;
    c.ecx = c.esi;
    Raw_script_string_ops(0x0011E1C0, {c.edx, length});
    c.eax = c.esi;
    c.esi = esi0;
    c.esp = esp0 + 8;
}

// ScriptString_ConcatText (out, a, text): out made a string of a's text followed by the C text; with no text out
// shares a's rep; with a empty out gets a new rep of the text. Returns out
void ScriptString_ConcatText(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, esi0 = c.esi, edi0 = c.edi;
    SehFrame seh(esp0, 0x0036AFED);
    c.edi = R32_script_string_ops(esp0 + 0xC);
    W32_script_string_ops(esp0 - 0x10, 0);
    if (c.edi == 0) {
        c.eax = R32_script_string_ops(esp0 + 4);
        c.ecx = R32_script_string_ops(esp0 + 8);
        W32_script_string_ops(c.eax, c.edi);
        c.ecx = R32_script_string_ops(c.ecx);
        if (c.ecx != 0) {
            W32_script_string_ops(c.eax, c.ecx);
            Inc16(c.ecx + 4);
        }
    } else {
        c.edx = R32_script_string_ops(R32_script_string_ops(esp0 + 8));
        bool a_empty = c.edx == 0;
        if (!a_empty) {
            c.ecx = R16_script_string_ops(c.edx + 2);
            a_empty = c.ecx == 0;
        }
        if (a_empty) {
            c.esi = R32_script_string_ops(esp0 + 4);
            c.esp = esp0 - 0x18;
            c.ecx = c.esi;
            Raw_script_string_ops(0x0011EB50, {c.edi});
            c.eax = c.esi;
        } else {
            c.esp = esp0 - 0x1C;
            Low(c.ebx, B(c.edi));
            c.esi = 0;
            c.eax = c.edi;
            if ((c.ebx & 0xFF) != 0) {
                do {
                    Low(c.ebx, B(c.eax + 1));
                    c.eax++, c.esi++;
                } while ((c.ebx & 0xFF) != 0);
            }
            c.eax = c.ecx + c.esi + 1;
            c.edx += 6;
            c.ecx = Raw_script_string_ops(kRepCreate, {c.edx, c.ecx, c.eax});
            Raw_script_string_ops(kRepAppend, {c.edi, c.esi});
            c.esi = R32_script_string_ops(esp0 + 4);
            W32_script_string_ops(c.esi, 0);
            c.ebx = ebx0;
            if (c.ecx != 0) {
                W32_script_string_ops(c.esi, c.ecx);
                Inc16(c.ecx + 4);
            }
            W32_script_string_ops(esp0 - 0x10, 1);
            if (c.ecx != 0) {
                c.esp = esp0 - 0x18;
                DropRep(c.ecx);
            }
            c.eax = c.esi;
        }
    }
    seh.Close();
    c.ebx = ebx0, c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 4;
}
namespace {

// the piece (start, count) of the string (edi) made into the argument slot and put in place of the string's rep
void ReplaceWithPiece(X86Context& c, uint32_t esp0, uint32_t start, uint32_t count, SehFrame& seh) {
    c.esp = esp0 - 0x18;
    c.ecx = c.edi;
    Raw_script_string_ops(0x0011E290, {esp0 + 4, start, count});  // ScriptString_Substr (eax is esp0 + 4 at the left trim's call)
    c.esi = R32_script_string_ops(esp0 + 4);
    c.eax = R32_script_string_ops(c.edi);
    W32_script_string_ops(esp0 - 4, 0);
    W32_script_string_ops(c.edi, c.esi);
    if (c.esi != 0) Inc16(c.esi + 4);
    if (c.eax != 0) DropRep(c.eax);
    W32_script_string_ops(esp0 - 4, 0xFFFFFFFFu);
    if (c.esi != 0) DropRep(c.esi);
    seh.Close();
    c.eax = c.edi;
}
}  // namespace

// ScriptString_TrimLeft (ecx the string; characters): the leading characters found in the set cut off. Returns the
// string
void ScriptString_TrimLeft(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, esi0 = c.esi, edi0 = c.edi;
    SehFrame seh(esp0, 0x0036AFB8);
    c.ebx = R32_script_string_ops(esp0 + 4);
    c.edi = c.ecx;
    c.esi = 0;
    c.esp = esp0 - 0x18;
    for (;;) {
        c.eax = R32_script_string_ops(c.edi);
        if (c.eax == 0) break;
        c.ecx = R16_script_string_ops(c.eax + 2);
        if (c.esi >= c.ecx) break;
        c.edx = uint32_t(int32_t(int8_t(B(c.eax + c.esi + 6))));
        Raw_script_string_ops(kStrchr, {c.ebx, c.edx});
        if (c.eax == 0) break;
        c.esi++;
    }
    c.eax = R32_script_string_ops(c.edi);
    if (c.eax != 0) c.eax = R16_script_string_ops(c.eax + 2);
    const uint32_t count = c.eax;
    c.eax = esp0 + 4;
    ReplaceWithPiece(c, esp0, c.esi, count, seh);
    c.ebx = ebx0, c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 8;
}

// ScriptString_TrimRight (ecx the string; characters): the trailing characters found in the set cut off. Returns the
// string
void ScriptString_TrimRight(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, esi0 = c.esi, edi0 = c.edi;
    SehFrame seh(esp0, 0x0036AFCA);
    c.edi = c.ecx;
    c.esp = esp0 - 0x18;
    c.eax = R32_script_string_ops(c.edi);
    if (c.eax == 0) {
        c.esi = 0;
    } else {
        c.esi = R16_script_string_ops(c.eax + 2);
        if (c.esi != 0) {
            c.ebx = R32_script_string_ops(esp0 + 4);
            do {
                c.eax = R32_script_string_ops(c.edi);
                c.eax = c.eax != 0 ? c.eax + 6 : 0;
                c.eax = uint32_t(int32_t(int8_t(B(c.eax + c.esi - 1))));
                Raw_script_string_ops(kStrchr, {c.ebx, c.eax});
                if (c.eax == 0) break;
                c.esi--;
            } while (c.esi != 0);
        }
    }
    ReplaceWithPiece(c, esp0, 0, c.esi, seh);
    c.ebx = ebx0, c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 8;
}
namespace {

// the destructor the script engine names for a key (its query called with the key, three zeros and the slot `slot`
// for the answer, cleared first), or the do-nothing one; eax the destructor
void KeyDestructor(X86Context& c, uint32_t key, uint32_t slot) {
    c.eax = R32_script_string_ops(kKeyDestructor);
    if (c.eax != 0) {
        c.esp -= 0x14;
        const uint32_t esp = c.esp;
        W32_script_string_ops(esp, key), W32_script_string_ops(esp + 4, 0), W32_script_string_ops(esp + 8, 0), W32_script_string_ops(esp + 0xC, 0), W32_script_string_ops(esp + 0x10, slot);
        W32_script_string_ops(slot, 0);
        Raw_script_string_ops(c.eax, {});
        c.eax = R32_script_string_ops(slot);
        c.esp += 0x14;
        if (c.eax != 0) return;
    }
    c.eax = kNop;
}
}  // namespace

// KeyTable_Clear (ecx the table): every value let go through its key's destructor, the pairs freed (the count kept)
void KeyTable_Clear(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi, edi0 = c.edi;
    W32_script_string_ops(esp0 - 4, c.ecx);  // the slot for the destructor (push ecx), popped into ecx at the end
    c.esi = c.ecx;
    c.eax = R32_script_string_ops(c.esi);
    c.edi = 0;
    c.esp = esp0 - 0xC;
    if (c.eax != 0) {
        do {
            if (R32_script_string_ops(kKeyDestructor) != 0) {
                c.edx = R32_script_string_ops(c.esi + 8);
                c.ecx = R32_script_string_ops(c.edx + c.edi * 8);
            }
            KeyDestructor(c, R32_script_string_ops(R32_script_string_ops(c.esi + 8) + c.edi * 8), esp0 - 4);
            c.edx = R32_script_string_ops(c.esi + 8);
            c.ecx = R32_script_string_ops(c.edx + c.edi * 8 + 4);
            Raw_script_string_ops(c.eax, {c.ecx});
            c.eax = R32_script_string_ops(c.esi);
            c.edi++;
        } while (c.edi < c.eax);
    }
    c.edx = R32_script_string_ops(c.esi + 8);
    Raw_script_string_ops(kScrFree, {c.edx});
    W32_script_string_ops(c.esi + 8, 0);
    c.ecx = R32_script_string_ops(esp0 - 4);
    c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 4;
}

// KeyTable_Remove (ecx the table; key): the key's pair, when there is one, has its value let go through the key's
// destructor and the last pair moved into its place
void KeyTable_Remove(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi, edi0 = c.edi;
    c.esi = c.ecx;
    c.eax = R32_script_string_ops(c.esi);
    c.edi = 0;
    if (c.eax != 0) {
        c.ecx = R32_script_string_ops(c.esi + 8);
        c.edx = R32_script_string_ops(esp0 + 4);
        c.eax = c.ecx;
        const uint32_t ebx0 = c.ebx;
        bool found = false;
        for (;;) {
            if (R32_script_string_ops(c.eax) == c.edx) {
                found = true;
                break;
            }
            c.ebx = R32_script_string_ops(c.esi);
            c.edi++;
            c.eax += 8;
            if (c.edi >= c.ebx) break;
        }
        if (found) {
            c.esp = esp0 - 0xC;
            const uint32_t key = R32_script_string_ops(c.ecx + c.edi * 8);
            if (R32_script_string_ops(kKeyDestructor) != 0) c.ecx = key, c.edx = esp0 + 4;
            KeyDestructor(c, key, esp0 + 4);
            c.edx = R32_script_string_ops(c.esi + 8);
            c.ecx = R32_script_string_ops(c.edx + c.edi * 8 + 4);
            Raw_script_string_ops(c.eax, {c.ecx});
            c.ecx = R32_script_string_ops(c.esi) - 1;
            W32_script_string_ops(c.esi, c.ecx);
            if (c.edi < c.ecx) {
                c.eax = R32_script_string_ops(c.esi + 8);
                c.edx = R32_script_string_ops(c.eax + c.ecx * 8);
                W32_script_string_ops(c.eax + c.edi * 8, c.edx);
                c.eax = R32_script_string_ops(c.esi + 8);
                c.ecx = R32_script_string_ops(c.esi);
                c.edx = R32_script_string_ops(c.eax + c.ecx * 8 + 4);
                W32_script_string_ops(c.eax + c.edi * 8 + 4, c.edx);
            }
        }
        c.ebx = ebx0;
    }
    c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 8;
}

// KeyTable_Set (ecx the table; key, value): the key's value replaced (the old one let go through its destructor), or
// a new pair added at the end, the pairs grown by 8 when full. The script engine's own table (0x922e94) may not be
// changed: it throws. Returns the value's slot
void KeyTable_Set(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, ebp0 = c.ebp, esi0 = c.esi, edi0 = c.edi;
    c.esi = c.ecx;
    if (c.esi == 0x00922E94) {
        c.esp = esp0 - 4;
        Raw_script_string_ops(R32_script_string_ops(0x0092219C), {});
        Low(c.eax, B(esp0 + 8));
        c.ecx = esp0 + 8;
        kernel::G<uint8_t>(esp0 + 8) = uint8_t(c.eax);
        Raw_script_string_ops(0x001F2302, {c.ecx, 0x0088AC80});
    }
    c.ecx = R32_script_string_ops(c.esi);
    c.ebx = R32_script_string_ops(esp0 + 4);
    c.edi = 0;
    c.esp = esp0 - 0x10;
    bool found = false;
    if (c.ecx != 0) {
        c.edx = R32_script_string_ops(c.esi + 8);
        c.eax = c.edx;
        for (;;) {
            if (R32_script_string_ops(c.eax) == c.ebx) {
                found = true;
                break;
            }
            c.ebp = R32_script_string_ops(c.esi);
            c.edi++;
            c.eax += 8;
            if (c.edi >= c.ebp) break;
        }
    }
    if (found) {
        const uint32_t key = R32_script_string_ops(c.edx + c.edi * 8);
        if (R32_script_string_ops(kKeyDestructor) != 0) c.edx = key, c.ecx = esp0 + 4;
        KeyDestructor(c, key, esp0 + 4);
        c.ecx = R32_script_string_ops(c.esi + 8);
        c.edx = R32_script_string_ops(c.ecx + c.edi * 8 + 4);
        Raw_script_string_ops(c.eax, {c.edx});
        c.eax = R32_script_string_ops(c.esi + 8);
        c.ecx = R32_script_string_ops(esp0 + 8);
        W32_script_string_ops(c.eax + c.edi * 8 + 4, c.ecx);
        c.edx = R32_script_string_ops(c.esi + 8);
        c.eax = c.edx + c.edi * 8 + 4;
    } else {
        c.eax = R32_script_string_ops(c.esi + 4);
        if (c.ecx == c.eax) {
            c.edi = R32_script_string_ops(c.esi + 8);
            c.eax += 8;
            W32_script_string_ops(c.esi + 4, c.eax);
            c.eax <<= 3;
            Raw_script_string_ops(kScrAlloc, {c.eax, 4});
            c.ecx = R32_script_string_ops(c.esi);
            W32_script_string_ops(c.esi + 8, c.eax);
            c.eax = 0;
            if (c.ecx != 0) {
                do {
                    c.edx = R32_script_string_ops(c.edi + c.eax * 8);
                    c.ecx = R32_script_string_ops(c.esi + 8);
                    W32_script_string_ops(c.ecx + c.eax * 8, c.edx);
                    c.edx = R32_script_string_ops(c.edi + c.eax * 8 + 4);
                    W32_script_string_ops(c.ecx + c.eax * 8 + 4, c.edx);
                    c.ecx = R32_script_string_ops(c.esi);
                    c.eax++;
                } while (c.eax < c.ecx);
            }
            Raw_script_string_ops(kScrFree, {c.edi});
        }
        c.eax = R32_script_string_ops(c.esi);
        c.ecx = R32_script_string_ops(c.esi + 8);
        W32_script_string_ops(c.ecx + c.eax * 8, c.ebx);
        c.edx = R32_script_string_ops(c.esi);
        c.eax = R32_script_string_ops(c.esi + 8);
        c.ecx = R32_script_string_ops(esp0 + 8);
        W32_script_string_ops(c.eax + c.edx * 8 + 4, c.ecx);
        c.ecx = R32_script_string_ops(c.esi);
        c.edx = R32_script_string_ops(c.esi + 8);
        c.eax = c.edx + c.ecx * 8 + 4;
        c.ecx++;
        W32_script_string_ops(c.esi, c.ecx);
    }
    c.ebx = ebx0, c.ebp = ebp0, c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 0xC;
}

// KeyTable_FromList (pairs, count): a new table, each name of the list made a key by the script engine and its value
// set through the key's converter when the engine names one. Returns the table
void KeyTable_FromList(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, ebp0 = c.ebp, esi0 = c.esi, edi0 = c.edi;
    c.esp = esp0 - 0x10;
    Raw_script_string_ops(kScrAlloc, {0xC, 4});
    c.edi = 0;
    if (c.eax != 0) {
        W32_script_string_ops(c.eax, 0), W32_script_string_ops(c.eax + 4, 0), W32_script_string_ops(c.eax + 8, 0);
    }
    W32_script_string_ops(esp0 - 0xC, c.eax);
    if (int32_t(R32_script_string_ops(esp0 + 8)) > 0) {
        c.ebp = R32_script_string_ops(esp0 + 4);
        c.esp = esp0 - 0x1C;
        do {
            c.eax = R32_script_string_ops(c.ebp + c.edi * 8);
            c.ebx = R32_script_string_ops(c.ebp + c.edi * 8 + 4);
            c.esp = esp0 - 0x20;
            W32_script_string_ops(c.esp, c.eax);
            Raw_script_string_ops(R32_script_string_ops(kKeyFromName), {});
            c.esi = c.eax;
            c.eax = 0;
            c.ecx = esp0 - 4;
            c.edx = esp0 - 8;
            c.esp = esp0 - 0x34;
            W32_script_string_ops(c.esp, c.esi), W32_script_string_ops(c.esp + 4, c.edx), W32_script_string_ops(c.esp + 8, 0), W32_script_string_ops(c.esp + 0xC, 0), W32_script_string_ops(c.esp + 0x10, c.ecx);
            W32_script_string_ops(esp0 - 8, 0), W32_script_string_ops(esp0 - 4, 0);
            Raw_script_string_ops(R32_script_string_ops(kKeyDestructor), {});
            c.eax = R32_script_string_ops(esp0 - 8);
            c.esp = esp0 - 0x1C;
            if (c.eax != 0) {
                Raw_script_string_ops(c.eax, {c.ebx});
                c.ecx = R32_script_string_ops(esp0 - 0xC);
                Raw_script_string_ops(0x0011EA10, {c.esi, c.eax});
            }
            c.eax = R32_script_string_ops(esp0 + 8);
            c.edi++;
        } while (int32_t(c.edi) < int32_t(c.eax));
    }
    c.eax = R32_script_string_ops(esp0 - 0xC);
    c.ebx = ebx0, c.ebp = ebp0, c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 4;
}
}  // namespace

// ecx the string, the text on the stack (ret 4)
DECOMP_FUNC(0011DD20) { decomp::ScriptString_SetText(ctx); }
// ecx the string; text and length on the stack (ret 8)
DECOMP_FUNC(0011E1C0) { decomp::ScriptString_AppendN(ctx); }
// ecx the string; out, start and count on the stack (ret 0xc)
DECOMP_FUNC(0011E290) { decomp::ScriptString_Substr(ctx); }
// out, a and b on the stack (cdecl)
DECOMP_FUNC(0011E340) { decomp::ScriptString_Concat(ctx); }
// ecx the string, the text on the stack (ret 4)
DECOMP_FUNC(0011EB50) { decomp::ScriptString_FromText(ctx); }
// ecx the string, the text on the stack (ret 4)
DECOMP_FUNC(0011EBC0) { decomp::ScriptString_AppendText(ctx); }
// out, a and the text on the stack (cdecl)
DECOMP_FUNC(0011EEC0) { decomp::ScriptString_ConcatText(ctx); }
// ecx the string, the set of characters on the stack (ret 4)
DECOMP_FUNC(0011ED20) { decomp::ScriptString_TrimLeft(ctx); }
// ecx the string, the set of characters on the stack (ret 4)
DECOMP_FUNC(0011EDF0) { decomp::ScriptString_TrimRight(ctx); }
// ecx the table
DECOMP_FUNC(0011E910) { decomp::KeyTable_Clear(ctx); }
// ecx the table, the key on the stack (ret 4)
DECOMP_FUNC(0011E980) { decomp::KeyTable_Remove(ctx); }
// ecx the table; key and value on the stack (ret 8)
DECOMP_FUNC(0011EA10) { decomp::KeyTable_Set(ctx); }
// the pairs and their count on the stack (cdecl)
DECOMP_FUNC(0011F060) { decomp::KeyTable_FromList(ctx); }

// ---- from sys_small.cpp ----
// Small system functions: collision pools and trace settings, physics resets, the sound system, the file system and
// its requests, the save device, and the script VM's import calls and string helpers (its result setters, which
// suspend the script thread, are left to the recompiled code).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (ifs and loops where it jumps).
namespace decomp {
namespace {
using namespace regs;

// Scr_AddThreadImport: a script thread object (vtable 0x7f5ba0) made and passed to the script import at 0x92216c
void Scr_AddThreadImport(X86Context& c) {
    Push(c, 0xCu);  // 0011A910 push 0x0C
    CallAt(c, R32(0x922928u), 0x0011A918);  // 0011A912 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0011A918 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0011A91C add esp, 0x04
    // test eax, eax
    if (c.eax != 0) {  // 0011A921 jz 0x0011A935
        c.edx = R32(c.esp + 0x14u);  // 0011A923 mov edx, [esp+0x14]
        W32(c.eax, 0x7F5BA0u);  // 0011A927 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edx);  // 0011A92D mov [eax+0x04], edx
        W32(c.eax + 0x8u, c.ecx);  // 0011A930 mov [eax+0x08], ecx
    } else {
        c.eax = 0u;  // 0011A935 xor eax, eax
    }
    c.edx = R32(c.esp + 0x4u);  // 0011A937 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0011A93B push edx
    c.edx = R32(c.esp + 0xCu);  // 0011A93C mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0011A940 push eax
    c.eax = R32(c.esp + 0x18u);  // 0011A941 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0011A945 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0011A946 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0011A94A push eax
    Push(c, c.ecx);  // 0011A94B push ecx
    Push(c, c.edx);  // 0011A94C push edx
    CallAt(c, R32(0x92216Cu), 0x0011A953);  // 0011A94D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0011A953 add esp, 0x18
    return Ret(c);  // 0011A956 ret
}

// ScrString_FromInt: a script string made from a number printed with the format 0x8325b8 (ret 4)
void ScrString_FromInt(X86Context& c) {
    uint32_t flags_a = 0;
    c.eax = R32(c.esp + 0x4u);  // 0011DED0 mov eax, [esp+0x04]
    flags_a = c.esp; c.esp = c.esp - 0x10u;  // 0011DED4 sub esp, 0x10
    Push(c, c.esi);  // 0011DED7 push esi
    Push(c, c.eax);  // 0011DED8 push eax
    c.esi = c.ecx;  // 0011DED9 mov esi, ecx
    c.ecx = c.esp + 0x8u;  // 0011DEDB lea ecx, [esp+0x08]
    Push(c, 0x8325B8u);  // 0011DEDF push 0x8325B8
    Push(c, c.ecx);  // 0011DEE4 push ecx
    CallAt(c, R32(0x922158u), 0x0011DEEB);  // 0011DEE5 call [0x00922158]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x10u)));  // 0011DEEB mov dl, [esp+0x10]
    c.esp = c.esp + 0xCu;  // 0011DEEF add esp, 0x0C
    c.ecx = 0u;  // 0011DEF2 xor ecx, ecx
    flags_a = (c.edx & 0xFF);  // 0011DEF4 test dl, dl
    c.eax = c.esp + 0x4u;  // 0011DEF6 lea eax, [esp+0x04]
    if (flags_a != 0) {  // 0011DEFA jz 0x0011DF09
        // lea esp, [esp]: no change
        do {
            SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 0011DF00 mov dl, [eax+0x01]
            c.eax = c.eax + 1u;  // 0011DF03 inc eax
            c.ecx = c.ecx + 1u;  // 0011DF04 inc ecx
            // test dl, dl
        } while (int8_t(((c.edx & 0xFF) & (c.edx & 0xFF))) != 0);  // 0011DF07 jnz 0x0011DF00
    }
    Push(c, 0x0u);  // 0011DF09 push 0x00
    Push(c, c.ecx);  // 0011DF0B push ecx
    c.edx = c.esp + 0xCu;  // 0011DF0C lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0011DF10 push edx
    CallAt(c, 0x0011DCD0, 0x0011DF16);  // 0011DF11 call 0x0011DCD0
    W32(c.esi, c.eax);  // 0011DF16 mov [esi], eax
    c.esp = c.esp + 0xCu;  // 0011DF18 add esp, 0x0C
    c.eax = c.esi;  // 0011DF1B mov eax, esi
    c.esi = Pop(c);  // 0011DF1D pop esi
    c.esp = c.esp + 0x10u;  // 0011DF1E add esp, 0x10
    return Ret(c, 0x4);  // 0011DF21 ret 0x04
}

// ScrBuffer_AppendChar: one character appended to the buffer (0x11e1c0) (ret 4)
void ScrBuffer_AppendChar(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 0011EB90 mov al, [esp+0x04]
    Push(c, c.esi);  // 0011EB94 push esi
    c.esi = c.ecx;  // 0011EB95 mov esi, ecx
    Push(c, 0x1u);  // 0011EB97 push 0x01
    c.ecx = c.esp + 0xCu;  // 0011EB99 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011EB9D push ecx
    c.ecx = c.esi;  // 0011EB9E mov ecx, esi
    W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 0011EBA0 mov [esp+0x10], al
    W8(c.esp + 0x11u, uint8_t(0x0u));  // 0011EBA4 mov byte ptr [esp+0x11], 0x00
    CallAt(c, 0x0011E1C0, 0x0011EBAE);  // 0011EBA9 call 0x0011E1C0
    c.eax = c.esi;  // 0011EBAE mov eax, esi
    c.esi = Pop(c);  // 0011EBB0 pop esi
    return Ret(c, 0x4);  // 0011EBB1 ret 0x04
}

// ScrBuffer_AppendString: a counted string appended to the buffer (0x11e1c0), nothing for none (ret 4)
void ScrBuffer_AppendString(X86Context& c) {
    uint32_t flags_a = 0;
    c.eax = R32(c.esp + 0x4u);  // 0011EBF0 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 0011EBF4 mov eax, [eax]
    flags_a = c.eax;  // 0011EBF6 test eax, eax
    Push(c, c.esi);  // 0011EBF8 push esi
    c.esi = c.ecx;  // 0011EBF9 mov esi, ecx
    if (flags_a != 0) {  // 0011EBFB jz 0x0011EC03
        c.ecx = uint32_t(R16(c.eax + 0x2u));  // 0011EBFD movzx ecx, word ptr [eax+0x02]
    } else {
        c.ecx = 0u;  // 0011EC03 xor ecx, ecx
    }
    // test eax, eax
    if (c.eax != 0) {  // 0011EC07 jz 0x0011EC1B
        Push(c, c.ecx);  // 0011EC09 push ecx
        c.eax = c.eax + 0x6u;  // 0011EC0A add eax, 0x06
        Push(c, c.eax);  // 0011EC0D push eax
        c.ecx = c.esi;  // 0011EC0E mov ecx, esi
        CallAt(c, 0x0011E1C0, 0x0011EC15);  // 0011EC10 call 0x0011E1C0
        c.eax = c.esi;  // 0011EC15 mov eax, esi
        c.esi = Pop(c);  // 0011EC17 pop esi
        return Ret(c, 0x4);  // 0011EC18 ret 0x04
    }
    Push(c, c.ecx);  // 0011EC1B push ecx
    c.eax = 0u;  // 0011EC1C xor eax, eax
    Push(c, c.eax);  // 0011EC1E push eax
    c.ecx = c.esi;  // 0011EC1F mov ecx, esi
    CallAt(c, 0x0011E1C0, 0x0011EC26);  // 0011EC21 call 0x0011E1C0
    c.eax = c.esi;  // 0011EC26 mov eax, esi
    c.esi = Pop(c);  // 0011EC28 pop esi
    return Ret(c, 0x4);  // 0011EC29 ret 0x04
}

// ScrBuffer_AppendInt: a number printed with the format 0x8325b8 and appended to the buffer (0x11e1c0) (ret 4)
void ScrBuffer_AppendInt(X86Context& c) {
    uint32_t flags_a = 0;
    c.eax = R32(c.esp + 0x4u);  // 0011EC30 mov eax, [esp+0x04]
    flags_a = c.esp; c.esp = c.esp - 0x10u;  // 0011EC34 sub esp, 0x10
    Push(c, c.esi);  // 0011EC37 push esi
    Push(c, c.eax);  // 0011EC38 push eax
    c.esi = c.ecx;  // 0011EC39 mov esi, ecx
    c.ecx = c.esp + 0x8u;  // 0011EC3B lea ecx, [esp+0x08]
    Push(c, 0x8325B8u);  // 0011EC3F push 0x8325B8
    Push(c, c.ecx);  // 0011EC44 push ecx
    CallAt(c, R32(0x922158u), 0x0011EC4B);  // 0011EC45 call [0x00922158]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x10u)));  // 0011EC4B mov dl, [esp+0x10]
    c.esp = c.esp + 0xCu;  // 0011EC4F add esp, 0x0C
    c.ecx = 0u;  // 0011EC52 xor ecx, ecx
    flags_a = (c.edx & 0xFF);  // 0011EC54 test dl, dl
    c.eax = c.esp + 0x4u;  // 0011EC56 lea eax, [esp+0x04]
    if (flags_a != 0) {  // 0011EC5A jz 0x0011EC69
        // lea esp, [esp]: no change
        do {
            SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 0011EC60 mov dl, [eax+0x01]
            c.eax = c.eax + 1u;  // 0011EC63 inc eax
            c.ecx = c.ecx + 1u;  // 0011EC64 inc ecx
            // test dl, dl
        } while (int8_t(((c.edx & 0xFF) & (c.edx & 0xFF))) != 0);  // 0011EC67 jnz 0x0011EC60
    }
    Push(c, c.ecx);  // 0011EC69 push ecx
    c.edx = c.esp + 0x8u;  // 0011EC6A lea edx, [esp+0x08]
    Push(c, c.edx);  // 0011EC6E push edx
    c.ecx = c.esi;  // 0011EC6F mov ecx, esi
    CallAt(c, 0x0011E1C0, 0x0011EC76);  // 0011EC71 call 0x0011E1C0
    c.eax = c.esi;  // 0011EC76 mov eax, esi
    c.esi = Pop(c);  // 0011EC78 pop esi
    c.esp = c.esp + 0x10u;  // 0011EC79 add esp, 0x10
    return Ret(c, 0x4);  // 0011EC7C ret 0x04
}

// Scr_DeleteObject: an object destroyed (0x11e910) and freed, when there is one
void Scr_DeleteObject(X86Context& c) {
    Push(c, c.esi);  // 0011F160 push esi
    c.esi = R32(c.esp + 0x8u);  // 0011F161 mov esi, [esp+0x08]
    // test esi, esi
    if (c.esi != 0) {  // 0011F167 jz 0x0011F179
        c.ecx = c.esi;  // 0011F169 mov ecx, esi
        CallAt(c, 0x0011E910, 0x0011F170);  // 0011F16B call 0x0011E910
        Push(c, c.esi);  // 0011F170 push esi
        CallAt(c, 0x002F5E10, 0x0011F176);  // 0011F171 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011F176 add esp, 0x04
    }
    c.esi = Pop(c);  // 0011F179 pop esi
    return Ret(c);  // 0011F17A ret
}

// Scr_SetObjectCallbacks: four callbacks (0x11f060, 0x11f160, 0x11e800, 0x11f100) put in the table of the argument
void Scr_SetObjectCallbacks(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0011F180 mov eax, [esp+0x04]
    W32(c.eax + 0x4u, 0x11F060u);  // 0011F184 mov dword ptr [eax+0x04], 0x11F060
    W32(c.eax + 0x8u, 0x11F160u);  // 0011F18B mov dword ptr [eax+0x08], 0x11F160
    W32(c.eax + 0xCu, 0x11E800u);  // 0011F192 mov dword ptr [eax+0x0C], 0x11E800
    W32(c.eax + 0x10u, 0x11F100u);  // 0011F199 mov dword ptr [eax+0x10], 0x11F100
    return Ret(c);  // 0011F1A0 ret
}

// Scr_GetArgStrings: the script's arguments read (0x9221c4) and each added to the string list
void Scr_GetArgStrings(X86Context& c) {
    c.eax = 0x1004u;  // 0011F5D0 mov eax, 0x1004
    CallAt(c, 0x001F0FB0, 0x0011F5DA);  // 0011F5D5 call 0x001F0FB0
    Push(c, c.ebx);  // 0011F5DA push ebx
    Push(c, c.esi);  // 0011F5DB push esi
    Push(c, c.edi);  // 0011F5DC push edi
    c.edi = R32(c.esp + 0x101Cu);  // 0011F5DD mov edi, [esp+0x101C]
    Push(c, 0x0u);  // 0011F5E4 push 0x00
    Push(c, 0x0u);  // 0011F5E6 push 0x00
    c.ecx = c.edi;  // 0011F5E8 mov ecx, edi
    CallAt(c, 0x00015A90, 0x0011F5EF);  // 0011F5EA call 0x00015A90
    c.eax = R32(c.esp + 0x1020u);  // 0011F5EF mov eax, [esp+0x1020]
    c.edx = R32(c.esp + 0x1018u);  // 0011F5F6 mov edx, [esp+0x1018]
    Push(c, c.eax);  // 0011F5FD push eax
    c.eax = R32(c.esp + 0x1018u);  // 0011F5FE mov eax, [esp+0x1018]
    Push(c, 0x400u);  // 0011F605 push 0x400
    c.ecx = c.esp + 0x18u;  // 0011F60A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0011F60E push ecx
    Push(c, c.edx);  // 0011F60F push edx
    Push(c, c.eax);  // 0011F610 push eax
    CallAt(c, R32(0x9221C4u), 0x0011F617);  // 0011F611 call [0x009221C4]
    c.ecx = R32(c.edi + 0x8u);  // 0011F617 mov ecx, [edi+0x08]
    c.ebx = c.eax;  // 0011F61A mov ebx, eax
    c.ecx = c.ecx + c.ebx;  // 0011F61C add ecx, ebx
    c.esp = c.esp + 0x14u;  // 0011F61E add esp, 0x14
    Push(c, c.ecx);  // 0011F621 push ecx
    c.ecx = c.edi;  // 0011F622 mov ecx, edi
    CallAt(c, 0x00015A10, 0x0011F629);  // 0011F624 call 0x00015A10
    c.esi = 0u;  // 0011F629 xor esi, esi
    // test ebx, ebx
    if (int32_t(c.ebx) > 0) {  // 0011F62D jle 0x0011F649
        // nop
        do {
            c.edx = R32(c.esp + c.esi * 4 + 0x10u);  // 0011F630 mov edx, [esp+esi*4+0x10]
            c.eax = c.esp + 0xCu;  // 0011F634 lea eax, [esp+0x0C]
            Push(c, c.eax);  // 0011F638 push eax
            c.ecx = c.edi;  // 0011F639 mov ecx, edi
            W32(c.esp + 0x10u, c.edx);  // 0011F63B mov [esp+0x10], edx
            CallAt(c, 0x00015B50, 0x0011F644);  // 0011F63F call 0x00015B50
            c.esi = c.esi + 1u;  // 0011F644 inc esi
            // cmp esi, ebx
        } while (int32_t(c.esi) < int32_t(c.ebx));  // 0011F647 jl 0x0011F630
    }
    c.edi = Pop(c);  // 0011F649 pop edi
    c.esi = Pop(c);  // 0011F64A pop esi
    c.ebx = Pop(c);  // 0011F64B pop ebx
    c.esp = c.esp + 0x1004u;  // 0011F64C add esp, 0x1004
    return Ret(c);  // 0011F652 ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(0011A910) { Scr_AddThreadImport(ctx); }
DECOMP_FUNC(0011DED0) { ScrString_FromInt(ctx); }
DECOMP_FUNC(0011EB90) { ScrBuffer_AppendChar(ctx); }
DECOMP_FUNC(0011EBF0) { ScrBuffer_AppendString(ctx); }
DECOMP_FUNC(0011EC30) { ScrBuffer_AppendInt(ctx); }
DECOMP_FUNC(0011F160) { Scr_DeleteObject(ctx); }
DECOMP_FUNC(0011F180) { Scr_SetObjectCallbacks(ctx); }
DECOMP_FUNC(0011F5D0) { Scr_GetArgStrings(ctx); }

// ---- from a1_r25.cpp ----
// Agent 1, round 25: more of the game's script interface functions (the table filled at 0x309xxx, after those of
// scr_misc_api.cpp): entity links to tags, bad places, box and item spawns, rotations and moves along one axis,
// cached tag matrices, anim deltas and start origins, actor grenades, turrets, prone, melee, visibility and cover,
// doors' paths, sounds, radius damage, magic bullets and actor spawners.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Entity handles hold the entity's index in the
// low 12 bits (below 0x540) and the slot's serial above, checked against the table at 0x97a968 (entity, serial).
// Script strings hold a pointer to their rep, whose text starts at +6.
namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST_a1_r25(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_a1_r25(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a1_r25(c, 0));
    x87_pop(c);
}
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf_a1_r25(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity_a1_r25(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}
}  // namespace

// Scr_BadPlaceDelete (00303880): a script string: the bad place of that name deleted (BadPlace_Delete) when the text is not empty
void Scr_BadPlaceDelete(X86Context& c) {
    Push(c, c.ebx);  // 00303880 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00303881 mov ebx, [esp+0x08]
    c.eax = R32(c.ebx);  // 00303885 mov eax, [ebx]
    if (c.eax == 0) goto loc_0030389A;  // 00303889 jz 0x0030389A
    c.eax = c.eax + 0x6u;  // 0030388B add eax, 0x06
    if (c.eax == 0) goto loc_0030389A;  // 0030388E jz 0x0030389A
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_0030389A;  // 00303893 jz 0x0030389A
    CallAt(c, 0x00205AD0, 0x0030389A);  // 00303895 call 0x00205AD0
loc_0030389A:
    c.ebx = Pop(c);  // 0030389A pop ebx
    return Ret(c);  // 0030389B ret
}

// Scr_SpawnBoxEntity (003038A0): two corners (sorted into mins and maxs, axis by axis), a solid flag and a memory context: a new entity (G_Spawn) with the classname 0x984c64 and its hash, the bounds at +0xe0 and +0xf0, BoxEntity_SetSolidity and the string hashes; eax the entity number
void Scr_SpawnBoxEntity(X86Context& c) {
    Push(c, c.ebx);  // 003038A0 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 003038A1 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 003038A5 push ebp
    Push(c, c.esi);  // 003038A6 push esi
    Push(c, c.edi);  // 003038A7 push edi
    c.edi = R32(c.esp + 0x14u);  // 003038A8 mov edi, [esp+0x14]
    LoadSS(c, 0, R32(c.edi));  // 003038AC movss xmm0, dword ptr [edi]
    if (c.xmm[0].f[0] > F(c.ebx)) {  // 003038B3 jbe 0x003038BD
        c.eax = R32(c.ebx);  // 003038B5 mov eax, [ebx]
        W32(c.edi, c.eax);  // 003038B7 mov [edi], eax
        W32(c.ebx, c.xmm[0].u[0]);  // 003038B9 movss [ebx], xmm0
    }
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 003038BD movss xmm0, dword ptr [edi+0x04]
    if (c.xmm[0].f[0] > F(c.ebx + 0x4u)) {  // 003038C6 jbe 0x003038D3
        c.ecx = R32(c.ebx + 0x4u);  // 003038C8 mov ecx, [ebx+0x04]
        W32(c.edi + 0x4u, c.ecx);  // 003038CB mov [edi+0x04], ecx
        W32(c.ebx + 0x4u, c.xmm[0].u[0]);  // 003038CE movss [ebx+0x04], xmm0
    }
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 003038D3 movss xmm0, dword ptr [edi+0x08]
    if (c.xmm[0].f[0] > F(c.ebx + 0x8u)) {  // 003038DC jbe 0x003038E9
        c.edx = R32(c.ebx + 0x8u);  // 003038DE mov edx, [ebx+0x08]
        W32(c.edi + 0x8u, c.edx);  // 003038E1 mov [edi+0x08], edx
        W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 003038E4 movss [ebx+0x08], xmm0
    }
    c.eax = R32(c.esp + 0x20u);  // 003038E9 mov eax, [esp+0x20]
    if (c.eax == 0) {  // 003038EF jnz 0x003038F6
        c.eax = c.eax | 0xFFFFFFFFu;  // 003038F1 or eax, 0xFFFFFFFF
        goto loc_003038F9;  // 003038F4 jmp 0x003038F9
    }
    c.eax = R32(c.eax + 0x28u);  // 003038F6 mov eax, [eax+0x28]
loc_003038F9:
    CallAt(c, 0x002D7030, 0x003038FE);  // 003038F9 call 0x002D7030
    c.esi = c.eax;  // 003038FE mov esi, eax
    c.ebp = c.esi + 0x25Cu;  // 00303900 lea ebp, [esi+0x25C]
    Push(c, 0x984C64u);  // 00303906 push 0x984C64
    c.ecx = c.ebp;  // 0030390B mov ecx, ebp
    CallAt(c, 0x0011D600, 0x00303912);  // 0030390D call 0x0011D600
    c.ebp = R32(c.ebp);  // 00303912 mov ebp, [ebp]
    if (c.ebp != 0) {  // 00303917 jz 0x0030391E
        c.edx = c.ebp + 0x6u;  // 00303919 lea edx, [ebp+0x06]
        goto loc_00303920;  // 0030391C jmp 0x00303920
    }
    c.edx = 0u;  // 0030391E xor edx, edx
loc_00303920:
    CallAt(c, 0x00292FE0, 0x00303925);  // 00303920 call 0x00292FE0
    W32(c.esi + 0x260u, c.eax);  // 00303925 mov [esi+0x260], eax
    c.eax = R32(c.edi);  // 0030392B mov eax, [edi]
    W32(c.esi + 0xE0u, c.eax);  // 0030392D mov [esi+0xE0], eax
    c.ecx = R32(c.edi + 0x4u);  // 00303933 mov ecx, [edi+0x04]
    W32(c.esi + 0xE4u, c.ecx);  // 00303936 mov [esi+0xE4], ecx
    c.edx = R32(c.edi + 0x8u);  // 0030393C mov edx, [edi+0x08]
    W32(c.esi + 0xE8u, c.edx);  // 0030393F mov [esi+0xE8], edx
    c.eax = R32(c.ebx);  // 00303945 mov eax, [ebx]
    W32(c.esi + 0xF0u, c.eax);  // 00303947 mov [esi+0xF0], eax
    c.ecx = R32(c.ebx + 0x4u);  // 0030394D mov ecx, [ebx+0x04]
    W32(c.esi + 0xF4u, c.ecx);  // 00303950 mov [esi+0xF4], ecx
    c.edx = R32(c.ebx + 0x8u);  // 00303956 mov edx, [ebx+0x08]
    c.ecx = uint32_t(R8(c.esp + 0x1Cu));  // 00303959 movzx ecx, byte ptr [esp+0x1C]
    c.eax = c.esi;  // 0030395E mov eax, esi
    W32(c.esi + 0xF8u, c.edx);  // 00303960 mov [esi+0xF8], edx
    CallAt(c, 0x00259180, 0x0030396B);  // 00303966 call 0x00259180
    CallAt(c, 0x002FB310, 0x00303970);  // 0030396B call 0x002FB310
    c.eax = R32(c.esi + 0x224u);  // 00303970 mov eax, [esi+0x224]
    c.edi = Pop(c);  // 00303976 pop edi
    c.esi = Pop(c);  // 00303977 pop esi
    c.ebp = Pop(c);  // 00303978 pop ebp
    c.ebx = Pop(c);  // 00303979 pop ebx
    return Ret(c);  // 0030397A ret
}

// Scr_ActorStopUseTurret (00303B70): an entity handle: the actor (+0x240) leaves its turret (Actor_LeaveTurret)
void Scr_ActorStopUseTurret(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00303B70 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00303B74 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00303B76 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00303BAE;  // 00303B80 jnl 0x00303BAE
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00303B82 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00303B89 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00303BAE;  // 00303B8E jnz 0x00303BAE
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00303B90 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00303BAE;  // 00303B99 jz 0x00303BAE
    c.eax = R32(c.eax + 0x240u);  // 00303B9B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00303BAE;  // 00303BA3 jz 0x00303BAE
    Push(c, c.esi);  // 00303BA5 push esi
    c.esi = c.eax;  // 00303BA6 mov esi, eax
    CallAt(c, 0x00205EF0, 0x00303BAD);  // 00303BA8 call 0x00205EF0
    c.esi = Pop(c);  // 00303BAD pop esi
loc_00303BAE:
    return Ret(c);  // 00303BAE ret
}

// Scr_BadPlaceArc (00303D20): a name, a time, an origin, a radius, a height, a direction and two yaw spreads and a team: an arc bad place (BadPlace 0x206020, "badplace_arc"), its yaws (from vectoyaw) brought into 0..360
void Scr_BadPlaceArc(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x1Cu;  // 00303D20 sub esp, 0x1C
    x87_push(c, double(F(c.esp + 0x24u)));  // 00303D23 fld [esp+0x24]
    Push(c, c.esi);  // 00303D27 push esi
    { uint32_t ea = (uint32_t)(0x83EB9Cu); double s = (double)kernel::G<float>(ea); double d = ST_a1_r25(c, 0); ST_a1_r25(c, 0) = x87_prec(c, (d * s)); }  // 00303D28 fmul [0x0083EB9C]
    Push(c, c.edi);  // 00303D2E push edi
    c.esp = c.esp - 0x8u;  // 00303D2F sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST_a1_r25(c, 0); x87_pop(c); }  // 00303D32 fstp [esp]
    CallAt(c, 0x001EF3FD, 0x00303D3A);  // 00303D35 call 0x001EF3FD
    FstpF_a1_r25(c, c.esp + 0x34u);  // 00303D3A fstp [esp+0x34]
    c.esp = c.esp + 0x8u;  // 00303D3E add esp, 0x08
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 00303D41 fld [esp+0x2C]
    CallAt(c, 0x001F0BF4, 0x00303D4A);  // 00303D45 call 0x001F0BF4
    c.ecx = R32(c.esp + 0x3Cu);  // 00303D4A mov ecx, [esp+0x3C]
    c.edi = c.eax;  // 00303D4E mov edi, eax
    c.eax = R32(c.esp + 0x30u);  // 00303D50 mov eax, [esp+0x30]
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00303D54 movss xmm0, dword ptr [eax+0x08]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00303D59 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00303D5F movss xmm0, dword ptr [eax+0x04]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00303D64 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00303D6A movss xmm0, dword ptr [eax+0x08]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00303D6F movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00303D75 movss xmm0, dword ptr [esp+0x34]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00303D7B movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00303D81 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB24u);  // 00303D87 mulss xmm0, [0x0083EB24]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00303D8F movss [esp+0x18], xmm0
    CallAt(c, 0x002A1830, 0x00303D9A);  // 00303D95 call 0x002A1830
    LoadSS(c, 2, R32(0x83EBCCu));  // 00303D9A movss xmm2, dword ptr [0x0083EBCC]
    c.xmm[1] = c.xmm[0];  // 00303DA2 movaps xmm1, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x44u);  // 00303DA5 addss xmm0, [esp+0x44]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x40u);  // 00303DAB subss xmm1, [esp+0x40]
    c.xmm[3] = c.xmm[0];  // 00303DB1 movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 00303DB4 subss xmm3, xmm1
    fa = c.xmm[3].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00303DBB movss [esp+0x1C], xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00303DC1 movss [esp+0x20], xmm0
    if (fa >= fb) {  // 00303DC7 jb 0x00303DDA
        c.xmm[0] = X86Xmm{};  // 00303DC9 xorps xmm0, xmm0
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00303DCC movss [esp+0x1C], xmm0
        W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 00303DD2 movss [esp+0x20], xmm2
        goto loc_00303E25;  // 00303DD8 jmp 0x00303E25
    }
    c.xmm[3] = X86Xmm{};  // 00303DDA xorps xmm3, xmm3
    if (!(c.xmm[3].f[0] > c.xmm[1].f[0])) goto loc_00303DED;  // 00303DE0 jbe 0x00303DED
loc_00303DE2:
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 00303DE2 addss xmm1, xmm2
    if (c.xmm[3].f[0] > c.xmm[1].f[0]) goto loc_00303DE2;  // 00303DE9 jnbe 0x00303DE2
    goto loc_00303DFB;  // 00303DEB jmp 0x00303DFB
loc_00303DED:
    if (!(c.xmm[1].f[0] >= c.xmm[2].f[0])) goto loc_00303E01;  // 00303DF0 jb 0x00303E01
loc_00303DF2:
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00303DF2 subss xmm1, xmm2
    if (c.xmm[1].f[0] >= c.xmm[2].f[0]) goto loc_00303DF2;  // 00303DF9 jnb 0x00303DF2
loc_00303DFB:
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00303DFB movss [esp+0x1C], xmm1
loc_00303E01:
    if (!(c.xmm[3].f[0] > c.xmm[0].f[0])) goto loc_00303E11;  // 00303E04 jbe 0x00303E11
loc_00303E06:
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 00303E06 addss xmm0, xmm2
    if (c.xmm[3].f[0] > c.xmm[0].f[0]) goto loc_00303E06;  // 00303E0D jnbe 0x00303E06
    goto loc_00303E1F;  // 00303E0F jmp 0x00303E1F
loc_00303E11:
    if (!(c.xmm[0].f[0] >= c.xmm[2].f[0])) goto loc_00303E25;  // 00303E14 jb 0x00303E25
loc_00303E16:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00303E16 subss xmm0, xmm2
    if (c.xmm[0].f[0] >= c.xmm[2].f[0]) goto loc_00303E16;  // 00303E1D jnb 0x00303E16
loc_00303E1F:
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00303E1F movss [esp+0x20], xmm0
loc_00303E25:
    Push(c, 0x83240Cu);  // 00303E25 push 0x83240C
    c.ecx = c.esp + 0x30u;  // 00303E2A lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x00303E33);  // 00303E2E call 0x0011EB50
    c.esi = R32(c.esp + 0x48u);  // 00303E33 mov esi, [esp+0x48]
    CallAt(c, 0x002F5250, 0x00303E3C);  // 00303E37 call 0x002F5250
    c.ecx = c.esp + 0x2Cu;  // 00303E3C lea ecx, [esp+0x2C]
    c.esi = c.eax;  // 00303E40 mov esi, eax
    CallAt(c, 0x0011D640, 0x00303E47);  // 00303E42 call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 00303E47 mov eax, [esp+0x28]
    Push(c, c.esi);  // 00303E4B push esi
    Push(c, c.eax);  // 00303E4C push eax
    c.edx = c.esp + 0x10u;  // 00303E4D lea edx, [esp+0x10]
    c.eax = c.edi;  // 00303E51 mov eax, edi
    CallAt(c, 0x00206020, 0x00303E58);  // 00303E53 call 0x00206020
    c.esp = c.esp + 0x8u;  // 00303E58 add esp, 0x08
    c.edi = Pop(c);  // 00303E5B pop edi
    c.esi = Pop(c);  // 00303E5C pop esi
    c.esp = c.esp + 0x1Cu;  // 00303E5D add esp, 0x1C
    return Ret(c);  // 00303E60 ret
}

// Scr_BadPlaceCylinder (00303E70): a name, a time, an origin, a radius, a height and a team: a cylinder bad place (0x206020, "badplace_cylinder") with the full 0..360 arc
void Scr_BadPlaceCylinder(X86Context& c) {
    c.esp = c.esp - 0x1Cu;  // 00303E70 sub esp, 0x1C
    x87_push(c, double(F(c.esp + 0x24u)));  // 00303E73 fld [esp+0x24]
    Push(c, c.ebx);  // 00303E77 push ebx
    { uint32_t ea = (uint32_t)(0x83EB9Cu); double s = (double)kernel::G<float>(ea); double d = ST_a1_r25(c, 0); ST_a1_r25(c, 0) = x87_prec(c, (d * s)); }  // 00303E78 fmul [0x0083EB9C]
    Push(c, c.esi);  // 00303E7E push esi
    Push(c, c.edi);  // 00303E7F push edi
    c.esp = c.esp - 0x8u;  // 00303E80 sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST_a1_r25(c, 0); x87_pop(c); }  // 00303E83 fstp [esp]
    CallAt(c, 0x001EF3FD, 0x00303E8B);  // 00303E86 call 0x001EF3FD
    c.esp = c.esp + 0x8u;  // 00303E8B add esp, 0x08
    CallAt(c, 0x001F0BF4, 0x00303E93);  // 00303E8E call 0x001F0BF4
    c.edi = c.eax;  // 00303E93 mov edi, eax
    c.eax = R32(c.esp + 0x34u);  // 00303E95 mov eax, [esp+0x34]
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00303E99 movss xmm0, dword ptr [eax+0x08]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00303E9E movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00303EA4 movss xmm0, dword ptr [eax+0x04]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00303EA9 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00303EAF movss xmm0, dword ptr [eax+0x08]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00303EB4 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00303EBA movss xmm0, dword ptr [esp+0x38]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00303EC0 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 00303EC6 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB24u);  // 00303ECC mulss xmm0, [0x0083EB24]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00303ED4 movss [esp+0x1C], xmm0
    c.xmm[0] = X86Xmm{};  // 00303EDA xorps xmm0, xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00303EDD movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83EBCCu));  // 00303EE3 movss xmm0, dword ptr [0x0083EBCC]
    Push(c, 0x83241Cu);  // 00303EEB push 0x83241C
    c.ecx = c.esp + 0x34u;  // 00303EF0 lea ecx, [esp+0x34]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00303EF4 movss [esp+0x28], xmm0
    CallAt(c, 0x0011EB50, 0x00303EFF);  // 00303EFA call 0x0011EB50
    c.esi = R32(c.esp + 0x2Cu);  // 00303EFF mov esi, [esp+0x2C]
    CallAt(c, 0x002F5250, 0x00303F08);  // 00303F03 call 0x002F5250
    c.ecx = c.esp + 0x30u;  // 00303F08 lea ecx, [esp+0x30]
    c.ebx = c.eax;  // 00303F0C mov ebx, eax
    CallAt(c, 0x0011D640, 0x00303F13);  // 00303F0E call 0x0011D640
    Push(c, c.ebx);  // 00303F13 push ebx
    Push(c, c.esi);  // 00303F14 push esi
    c.edx = c.esp + 0x14u;  // 00303F15 lea edx, [esp+0x14]
    c.eax = c.edi;  // 00303F19 mov eax, edi
    CallAt(c, 0x00206020, 0x00303F20);  // 00303F1B call 0x00206020
    c.esp = c.esp + 0x8u;  // 00303F20 add esp, 0x08
    c.edi = Pop(c);  // 00303F23 pop edi
    c.esi = Pop(c);  // 00303F24 pop esi
    c.ebx = Pop(c);  // 00303F25 pop ebx
    c.esp = c.esp + 0x1Cu;  // 00303F26 add esp, 0x1C
    return Ret(c);  // 00303F29 ret
}

// Scr_EntSetModel (00304DC0): an entity handle and a model name: Ent_SetModel with no flags, for a valid handle
void Scr_EntSetModel(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00304DC0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00304DC4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00304DC6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00304DFF;  // 00304DD0 jnl 0x00304DFF
    Push(c, c.esi);  // 00304DD2 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00304DD3 mov esi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 00304DDA mov edx, ecx
    c.edx = c.edx >> 12u;  // 00304DDC shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 00304DE1 pop esi
    if (ua != ub) goto loc_00304DFF;  // 00304DE2 jnz 0x00304DFF
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00304DE4 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00304DFF;  // 00304DED jz 0x00304DFF
    c.eax = R32(c.esp + 0x8u);  // 00304DEF mov eax, [esp+0x08]
    Push(c, 0x0u);  // 00304DF3 push 0x00
    Push(c, c.eax);  // 00304DF5 push eax
    Push(c, c.ecx);  // 00304DF6 push ecx
    CallAt(c, 0x00304570, 0x00304DFC);  // 00304DF7 call 0x00304570
    c.esp = c.esp + 0xCu;  // 00304DFC add esp, 0x0C
loc_00304DFF:
    return Ret(c);  // 00304DFF ret
}

// Scr_ActorMagicGrenade (00304E00): an entity handle, a velocity, a start point and a fuse time: the actor's grenade (+0x131c) fired from the point (G_FireGrenade 0x25e6e0, the time in ms)
void Scr_ActorMagicGrenade(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00304E00 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00304E04 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00304E06 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00304E5F;  // 00304E10 jnl 0x00304E5F
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00304E12 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00304E19 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00304E5F;  // 00304E1E jnz 0x00304E5F
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 00304E20 mov edx, [eax*8+0x97A968]
    if (c.edx == 0) goto loc_00304E5F;  // 00304E29 jz 0x00304E5F
    c.eax = R32(c.edx + 0x240u);  // 00304E2B mov eax, [edx+0x240]
    if (c.eax == 0) goto loc_00304E5F;  // 00304E33 jz 0x00304E5F
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00304E35 movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 00304E3B mulss xmm0, [0x0083EB9C]
    c.eax = R32(c.eax + 0x131Cu);  // 00304E43 mov eax, [eax+0x131C]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00304E49 cvttss2si ecx, xmm0
    Push(c, c.ecx);  // 00304E4D push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00304E4E mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00304E52 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 00304E53 mov ecx, [esp+0x14]
    CallAt(c, 0x0025E6E0, 0x00304E5C);  // 00304E57 call 0x0025E6E0
    c.esp = c.esp + 0x8u;  // 00304E5C add esp, 0x08
loc_00304E5F:
    return Ret(c);  // 00304E5F ret
}

// Scr_SpawnItem (00305280): a classname, an origin, an item name, angles and a memory context: a new entity (G_Spawn) with the classname and its hash, the origin (+0x140) and angles (+0x150), the item set up from the name (0x25e9b0) and the string hashes; eax the entity number
void Scr_SpawnItem(X86Context& c) {
    c.eax = R32(c.esp + 0x14u);  // 00305280 mov eax, [esp+0x14]
    if (c.eax == 0) {  // 00305286 jnz 0x0030528D
        c.eax = c.eax | 0xFFFFFFFFu;  // 00305288 or eax, 0xFFFFFFFF
        goto loc_00305290;  // 0030528B jmp 0x00305290
    }
    c.eax = R32(c.eax + 0x28u);  // 0030528D mov eax, [eax+0x28]
loc_00305290:
    Push(c, c.esi);  // 00305290 push esi
    Push(c, c.edi);  // 00305291 push edi
    CallAt(c, 0x002D7030, 0x00305297);  // 00305292 call 0x002D7030
    c.esi = c.eax;  // 00305297 mov esi, eax
    c.eax = R32(c.esp + 0xCu);  // 00305299 mov eax, [esp+0x0C]
    c.edi = c.esi + 0x25Cu;  // 0030529D lea edi, [esi+0x25C]
    Push(c, c.eax);  // 003052A3 push eax
    c.ecx = c.edi;  // 003052A4 mov ecx, edi
    CallAt(c, 0x0011D600, 0x003052AB);  // 003052A6 call 0x0011D600
    c.edi = R32(c.edi);  // 003052AB mov edi, [edi]
    if (c.edi != 0) {  // 003052AF jz 0x003052B6
        c.edx = c.edi + 0x6u;  // 003052B1 lea edx, [edi+0x06]
        goto loc_003052B8;  // 003052B4 jmp 0x003052B8
    }
    c.edx = 0u;  // 003052B6 xor edx, edx
loc_003052B8:
    CallAt(c, 0x00292FE0, 0x003052BD);  // 003052B8 call 0x00292FE0
    W32(c.esi + 0x260u, c.eax);  // 003052BD mov [esi+0x260], eax
    c.eax = R32(c.esp + 0x10u);  // 003052C3 mov eax, [esp+0x10]
    c.ecx = R32(c.eax);  // 003052C7 mov ecx, [eax]
    W32(c.esi + 0x140u, c.ecx);  // 003052C9 mov [esi+0x140], ecx
    c.edx = R32(c.eax + 0x4u);  // 003052CF mov edx, [eax+0x04]
    W32(c.esi + 0x144u, c.edx);  // 003052D2 mov [esi+0x144], edx
    c.eax = R32(c.eax + 0x8u);  // 003052D8 mov eax, [eax+0x08]
    W32(c.esi + 0x148u, c.eax);  // 003052DB mov [esi+0x148], eax
    c.eax = R32(c.esp + 0x18u);  // 003052E1 mov eax, [esp+0x18]
    c.ecx = R32(c.eax);  // 003052E5 mov ecx, [eax]
    W32(c.esi + 0x150u, c.ecx);  // 003052E7 mov [esi+0x150], ecx
    c.edx = R32(c.eax + 0x4u);  // 003052ED mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x14u);  // 003052F0 mov ecx, [esp+0x14]
    W32(c.esi + 0x154u, c.edx);  // 003052F4 mov [esi+0x154], edx
    c.eax = R32(c.eax + 0x8u);  // 003052FA mov eax, [eax+0x08]
    W32(c.esi + 0x158u, c.eax);  // 003052FD mov [esi+0x158], eax
    c.eax = R32(c.ecx);  // 00305303 mov eax, [ecx]
    if (c.eax != 0) {  // 00305307 jz 0x0030530E
        c.eax = c.eax + 0x6u;  // 00305309 add eax, 0x06
        goto loc_00305310;  // 0030530C jmp 0x00305310
    }
    c.eax = 0u;  // 0030530E xor eax, eax
loc_00305310:
    Push(c, c.eax);  // 00305310 push eax
    CallAt(c, 0x0025E9B0, 0x00305316);  // 00305311 call 0x0025E9B0
    c.esp = c.esp + 0x4u;  // 00305316 add esp, 0x04
    CallAt(c, 0x002FB310, 0x0030531E);  // 00305319 call 0x002FB310
    c.eax = R32(c.esi + 0x224u);  // 0030531E mov eax, [esi+0x224]
    c.edi = Pop(c);  // 00305324 pop edi
    c.esi = Pop(c);  // 00305325 pop esi
    return Ret(c);  // 00305326 ret
}

// Scr_ActorGrabGrenade (00305560): an entity handle: the actor grabs its grenade (Actor_Grenade_Grab) when it has one (+0x1310)
void Scr_ActorGrabGrenade(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00305560 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00305564 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00305566 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003055A6;  // 00305570 jnl 0x003055A6
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00305572 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00305579 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003055A6;  // 0030557E jnz 0x003055A6
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00305580 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_003055A6;  // 00305589 jz 0x003055A6
    Push(c, c.esi);  // 0030558B push esi
    c.esi = R32(c.eax + 0x240u);  // 0030558C mov esi, [eax+0x240]
    if (c.esi == 0) goto loc_003055A5;  // 00305594 jz 0x003055A5
    c.eax = R32(c.esi + 0x1310u);  // 00305596 mov eax, [esi+0x1310]
    if (c.eax == 0) goto loc_003055A5;  // 0030559E jz 0x003055A5
    CallAt(c, 0x002091E0, 0x003055A5);  // 003055A0 call 0x002091E0
loc_003055A5:
    c.esi = Pop(c);  // 003055A5 pop esi
loc_003055A6:
    return Ret(c);  // 003055A6 ret
}

// Scr_ActorEnterProne (003055B0): an entity handle and a time: the actor goes prone (Actor_EnterProne) over the time in ms
void Scr_ActorEnterProne(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 003055B0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 003055B4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 003055B6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00305602;  // 003055C0 jnl 0x00305602
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003055C2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 003055C9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00305602;  // 003055CE jnz 0x00305602
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 003055D0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00305602;  // 003055D9 jz 0x00305602
    c.eax = R32(c.eax + 0x240u);  // 003055DB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00305602;  // 003055E3 jz 0x00305602
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 003055E5 movss xmm0, dword ptr [esp+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 003055EB mulss xmm0, [0x0083EB9C]
    Push(c, c.ebx);  // 003055F3 push ebx
    Push(c, c.edi);  // 003055F4 push edi
    c.edi = c.eax;  // 003055F5 mov edi, eax
    c.ebx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 003055F7 cvttss2si ebx, xmm0
    CallAt(c, 0x00265900, 0x00305600);  // 003055FB call 0x00265900
    c.edi = Pop(c);  // 00305600 pop edi
    c.ebx = Pop(c);  // 00305601 pop ebx
loc_00305602:
    return Ret(c);  // 00305602 ret
}

// Scr_ActorMagicGrenadeDefault (00305610): an entity handle, a velocity and a start point: Scr_ActorMagicGrenade with a 5 second fuse
void Scr_ActorMagicGrenadeDefault(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 00305610 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 00305614 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 00305618 mov edx, [esp+0x04]
    Push(c, 0x40A00000u);  // 0030561C push 0x40A00000
    Push(c, c.eax);  // 00305621 push eax
    Push(c, c.ecx);  // 00305622 push ecx
    Push(c, c.edx);  // 00305623 push edx
    CallAt(c, 0x00304E00, 0x00305629);  // 00305624 call 0x00304E00
    c.esp = c.esp + 0x10u;  // 00305629 add esp, 0x10
    return Ret(c);  // 0030562C ret
}

// Scr_Spawn (00306120): a classname, an origin, spawn flags and a memory context: a new entity (G_Spawn) with the classname and its hash, the origin and flags (+0x2a0), G_CallSpawn; eax the entity number, 0 with "unable to spawn" formatted when it fails
void Scr_Spawn(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 00306120 mov eax, [esp+0x10]
    if (c.eax == 0) {  // 00306126 jnz 0x0030612D
        c.eax = c.eax | 0xFFFFFFFFu;  // 00306128 or eax, 0xFFFFFFFF
        goto loc_00306130;  // 0030612B jmp 0x00306130
    }
    c.eax = R32(c.eax + 0x28u);  // 0030612D mov eax, [eax+0x28]
loc_00306130:
    Push(c, c.ebx);  // 00306130 push ebx
    Push(c, c.esi);  // 00306131 push esi
    Push(c, c.edi);  // 00306132 push edi
    CallAt(c, 0x002D7030, 0x00306138);  // 00306133 call 0x002D7030
    c.ebx = R32(c.esp + 0x10u);  // 00306138 mov ebx, [esp+0x10]
    c.esi = c.eax;  // 0030613C mov esi, eax
    c.edi = c.esi + 0x25Cu;  // 0030613E lea edi, [esi+0x25C]
    Push(c, c.ebx);  // 00306144 push ebx
    c.ecx = c.edi;  // 00306145 mov ecx, edi
    CallAt(c, 0x0011D600, 0x0030614C);  // 00306147 call 0x0011D600
    c.edi = R32(c.edi);  // 0030614C mov edi, [edi]
    if (c.edi != 0) {  // 00306150 jz 0x00306157
        c.edx = c.edi + 0x6u;  // 00306152 lea edx, [edi+0x06]
        goto loc_00306159;  // 00306155 jmp 0x00306159
    }
    c.edx = 0u;  // 00306157 xor edx, edx
loc_00306159:
    CallAt(c, 0x00292FE0, 0x0030615E);  // 00306159 call 0x00292FE0
    W32(c.esi + 0x260u, c.eax);  // 0030615E mov [esi+0x260], eax
    c.eax = R32(c.esp + 0x14u);  // 00306164 mov eax, [esp+0x14]
    c.ecx = R32(c.eax);  // 00306168 mov ecx, [eax]
    W32(c.esi + 0x140u, c.ecx);  // 0030616A mov [esi+0x140], ecx
    c.edx = R32(c.eax + 0x4u);  // 00306170 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x18u);  // 00306173 mov ecx, [esp+0x18]
    W32(c.esi + 0x144u, c.edx);  // 00306177 mov [esi+0x144], edx
    c.eax = R32(c.eax + 0x8u);  // 0030617D mov eax, [eax+0x08]
    W32(c.esi + 0x148u, c.eax);  // 00306180 mov [esi+0x148], eax
    c.edi = c.esi;  // 00306186 mov edi, esi
    W32(c.esi + 0x2A0u, c.ecx);  // 00306188 mov [esi+0x2A0], ecx
    CallAt(c, 0x00260220, 0x00306193);  // 0030618E call 0x00260220
    if (c.eax != 0) {  // 00306195 jz 0x003061A6
        CallAt(c, 0x002FB310, 0x0030619C);  // 00306197 call 0x002FB310
        c.eax = R32(c.esi + 0x224u);  // 0030619C mov eax, [esi+0x224]
        c.edi = Pop(c);  // 003061A2 pop edi
        c.esi = Pop(c);  // 003061A3 pop esi
        c.ebx = Pop(c);  // 003061A4 pop ebx
        return Ret(c);  // 003061A5 ret
    }
    c.eax = R32(c.ebx);  // 003061A6 mov eax, [ebx]
    if (c.eax != 0) {  // 003061AA jz 0x003061C3
        c.eax = c.eax + 0x6u;  // 003061AC add eax, 0x06
        Push(c, c.eax);  // 003061AF push eax
        Push(c, 0x832598u);  // 003061B0 push 0x832598
        CallAt(c, 0x002A93D0, 0x003061BA);  // 003061B5 call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 003061BA add esp, 0x08
        c.edi = Pop(c);  // 003061BD pop edi
        c.esi = Pop(c);  // 003061BE pop esi
        c.eax = 0u;  // 003061BF xor eax, eax
        c.ebx = Pop(c);  // 003061C1 pop ebx
        return Ret(c);  // 003061C2 ret
    }
    c.eax = 0u;  // 003061C3 xor eax, eax
    Push(c, c.eax);  // 003061C5 push eax
    Push(c, 0x832598u);  // 003061C6 push 0x832598
    CallAt(c, 0x002A93D0, 0x003061D0);  // 003061CB call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 003061D0 add esp, 0x08
    c.edi = Pop(c);  // 003061D3 pop edi
    c.esi = Pop(c);  // 003061D4 pop esi
    c.eax = 0u;  // 003061D5 xor eax, eax
    c.ebx = Pop(c);  // 003061D7 pop ebx
    return Ret(c);  // 003061D8 ret
}

// Scr_RadiusDamage (00306F60): an origin, a range, two damages and an entity handle: 0x268e60 (means 0x17) with the entity as inflictor and attacker, 0x98600c set from 0x986010 meanwhile
void Scr_RadiusDamage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00306F60 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00306F64 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00306F66 and eax, 0xFFF
    c.edx = 0u;  // 00306F6B xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00306F8B;  // 00306F72 jnl 0x00306F8B
    Push(c, c.esi);  // 00306F74 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00306F75 mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00306F7C shr ecx, 0x0C
    ua = c.ecx; ub = c.esi;
    c.esi = Pop(c);  // 00306F81 pop esi
    if (ua != ub) goto loc_00306F8B;  // 00306F82 jnz 0x00306F8B
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 00306F84 mov edx, [eax*8+0x97A968]
loc_00306F8B:
    c.eax = R32(0x986010u);  // 00306F8B mov eax, [0x00986010]
    c.ecx = R32(c.esp + 0xCu);  // 00306F90 mov ecx, [esp+0x0C]
    Push(c, 0x17u);  // 00306F94 push 0x17
    Push(c, 0x0u);  // 00306F96 push 0x00
    Push(c, c.ecx);  // 00306F98 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00306F99 mov ecx, [esp+0x1C]
    W32(0x98600Cu, c.eax);  // 00306F9D mov [0x0098600C], eax
    c.eax = R32(c.esp + 0x20u);  // 00306FA2 mov eax, [esp+0x20]
    Push(c, c.eax);  // 00306FA6 push eax
    Push(c, c.ecx);  // 00306FA7 push ecx
    Push(c, c.edx);  // 00306FA8 push edx
    Push(c, c.edx);  // 00306FA9 push edx
    c.edx = R32(c.esp + 0x24u);  // 00306FAA mov edx, [esp+0x24]
    Push(c, c.edx);  // 00306FAE push edx
    CallAt(c, 0x00268E60, 0x00306FB4);  // 00306FAF call 0x00268E60
    c.esp = c.esp + 0x20u;  // 00306FB4 add esp, 0x20
    W32(0x98600Cu, 0x0u);  // 00306FB7 mov dword ptr [0x0098600C], 0x00
    return Ret(c);  // 00306FC1 ret
}

// Scr_ActorCanUseTurret (00307250): two entity handles: al whether the actor can use the turret (Actor_CanUseTurret)
void Scr_ActorCanUseTurret(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00307250 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00307254 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00307256 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00307285;  // 00307260 jnl 0x00307285
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00307262 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00307269 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00307285;  // 0030726E jnz 0x00307285
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00307270 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00307285;  // 00307279 jz 0x00307285
    c.ecx = R32(c.eax + 0x240u);  // 0030727B mov ecx, [eax+0x240]
    if (c.ecx != 0) goto loc_00307288;  // 00307283 jnz 0x00307288
loc_00307285:
    SetLow8(c.eax, 0u);  // 00307285 xor al, al
    return Ret(c);  // 00307287 ret
loc_00307288:
    c.edx = R32(c.esp + 0x8u);  // 00307288 mov edx, [esp+0x08]
    c.eax = c.edx;  // 0030728C mov eax, edx
    c.eax = c.eax & 0xFFFu;  // 0030728E and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.edi);  // 00307298 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_003072B4;  // 00307299 jnl 0x003072B4
    c.edi = R32(c.eax * 8 + 0x97A96Cu);  // 0030729B mov edi, [eax*8+0x97A96C]
    c.edx = c.edx >> 12u;  // 003072A2 shr edx, 0x0C
    if (c.edx != c.edi) goto loc_003072B4;  // 003072A7 jnz 0x003072B4
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 003072A9 mov eax, [eax*8+0x97A968]
    if (c.eax != 0) goto loc_003072B8;  // 003072B2 jnz 0x003072B8
loc_003072B4:
    SetLow8(c.eax, 0u);  // 003072B4 xor al, al
    c.edi = Pop(c);  // 003072B6 pop edi
    return Ret(c);  // 003072B7 ret
loc_003072B8:
    c.edi = c.eax;  // 003072B8 mov edi, eax
    CallAt(c, 0x0026C4D0, 0x003072BF);  // 003072BA call 0x0026C4D0
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 003072C1 setnz al
    c.edi = Pop(c);  // 003072C4 pop edi
    return Ret(c);  // 003072C5 ret
}

// Scr_ActorMelee (00307300): an entity handle: Actor_MeleeAttack, 0x95f704 the actor's entity meanwhile
void Scr_ActorMelee(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00307300 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00307304 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00307306 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0030734C;  // 00307310 jnl 0x0030734C
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00307312 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00307319 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0030734C;  // 0030731E jnz 0x0030734C
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00307320 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0030734C;  // 00307329 jz 0x0030734C
    c.eax = R32(c.eax + 0x240u);  // 0030732B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0030734C;  // 00307333 jz 0x0030734C
    c.ecx = R32(c.eax);  // 00307335 mov ecx, [eax]
    W32(0x95F704u, c.ecx);  // 00307337 mov [0x0095F704], ecx
    CallAt(c, 0x0020FD20, 0x00307342);  // 0030733D call 0x0020FD20
    W32(0x95F704u, 0x0u);  // 00307342 mov dword ptr [0x0095F704], 0x00
loc_0030734C:
    return Ret(c);  // 0030734C ret
}

// Scr_ActorUseTurret (00307690): two entity handles: the turret set as the actor's (+0x136c) when Actor_CanUseTurret, cleared otherwise; al whether it was
void Scr_ActorUseTurret(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00307690 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00307694 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00307696 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 003076A0 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_003076C6;  // 003076A1 jnl 0x003076C6
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003076A3 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 003076AA shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003076C6;  // 003076AF jnz 0x003076C6
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 003076B1 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_003076C6;  // 003076BA jz 0x003076C6
    c.esi = R32(c.eax + 0x240u);  // 003076BC mov esi, [eax+0x240]
    if (c.esi != 0) goto loc_003076CA;  // 003076C4 jnz 0x003076CA
loc_003076C6:
    SetLow8(c.eax, 0u);  // 003076C6 xor al, al
    c.esi = Pop(c);  // 003076C8 pop esi
    return Ret(c);  // 003076C9 ret
loc_003076CA:
    c.ecx = R32(c.esp + 0xCu);  // 003076CA mov ecx, [esp+0x0C]
    c.eax = c.ecx;  // 003076CE mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 003076D0 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.edi);  // 003076DA push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00307707;  // 003076DB jnl 0x00307707
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003076DD mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 003076E4 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00307707;  // 003076E9 jnz 0x00307707
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 003076EB mov edi, [eax*8+0x97A968]
    if (c.edi == 0) goto loc_00307707;  // 003076F4 jz 0x00307707
    c.ecx = c.esi;  // 003076F6 mov ecx, esi
    CallAt(c, 0x0026C4D0, 0x003076FD);  // 003076F8 call 0x0026C4D0
    if (c.eax != 0) goto loc_0030770C;  // 003076FF jnz 0x0030770C
    W32(c.esi + 0x136Cu, c.eax);  // 00307701 mov [esi+0x136C], eax
loc_00307707:
    c.edi = Pop(c);  // 00307707 pop edi
    SetLow8(c.eax, 0u);  // 00307708 xor al, al
    c.esi = Pop(c);  // 0030770A pop esi
    return Ret(c);  // 0030770B ret
loc_0030770C:
    W32(c.esi + 0x136Cu, c.edi);  // 0030770C mov [esi+0x136C], edi
    c.edi = Pop(c);  // 00307712 pop edi
    SetLow8(c.eax, 0x1u);  // 00307713 mov al, 0x01
    c.esi = Pop(c);  // 00307715 pop esi
    return Ret(c);  // 00307716 ret
}

// Scr_MagicBullet (00308720): a weapon name, a start and an end point: a bullet of the weapon fired between them (Weapon_FireBullet) and an event 0xa3 temp entity with the weapon index; a message formatted for an unknown weapon
void Scr_MagicBullet(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0x4Cu;  // 00308720 sub esp, 0x4C
    Push(c, c.ebx);  // 00308723 push ebx
    Push(c, c.esi);  // 00308724 push esi
    Push(c, c.edi);  // 00308725 push edi
    c.edi = R32(c.esp + 0x5Cu);  // 00308726 mov edi, [esp+0x5C]
    c.eax = R32(c.edi);  // 0030872A mov eax, [edi]
    if (c.eax == 0) goto loc_0030874A;  // 0030872E jz 0x0030874A
    c.edx = c.eax + 0x6u;  // 00308730 lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_0030874A;  // 00308735 jz 0x0030874A
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_0030874A;  // 0030873A jz 0x0030874A
    CallAt(c, 0x00292FE0, 0x00308741);  // 0030873C call 0x00292FE0
    c.esi = c.eax;  // 00308741 mov esi, eax
    CallAt(c, 0x002ACB00, 0x00308748);  // 00308743 call 0x002ACB00
    goto loc_0030874C;  // 00308748 jmp 0x0030874C
loc_0030874A:
    SetLow8(c.eax, 0u);  // 0030874A xor al, al
loc_0030874C:
    c.ebx = (c.eax & 0xFF);  // 0030874C movzx ebx, al
    if (c.ebx == 0) {  // 00308751 jnz 0x0030876A
        c.eax = R32(c.edi);  // 00308753 mov eax, [edi]
        Push(c, c.eax);  // 00308755 push eax
        Push(c, 0x832454u);  // 00308756 push 0x832454
        CallAt(c, 0x002A93D0, 0x00308760);  // 0030875B call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 00308760 add esp, 0x08
        c.edi = Pop(c);  // 00308763 pop edi
        c.esi = Pop(c);  // 00308764 pop esi
        c.ebx = Pop(c);  // 00308765 pop ebx
        c.esp = c.esp + 0x4Cu;  // 00308766 add esp, 0x4C
        return Ret(c);  // 00308769 ret
    }
    c.esi = R32(c.esp + 0x60u);  // 0030876A mov esi, [esp+0x60]
    c.ecx = R32(0x95F4D8u);  // 0030876E mov ecx, [0x0095F4D8]
    c.edi = R32(c.ecx + c.ebx * 4);  // 00308774 mov edi, [ecx+ebx*4]
    c.eax = R32(c.esp + 0x64u);  // 00308777 mov eax, [esp+0x64]
    LoadSS(c, 0, R32(c.esi));  // 0030877B movss xmm0, dword ptr [esi]
    LoadSS(c, 2, R32(c.eax + 0x8u));  // 0030877F movss xmm2, dword ptr [eax+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi + 0x8u);  // 00308784 subss xmm2, [esi+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 00308789 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x4u);  // 0030878E subss xmm1, [esi+0x04]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00308793 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 00308799 movss xmm0, dword ptr [esi+0x04]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0030879E movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 003087A4 movss xmm0, dword ptr [esi+0x08]
    c.xmm[3] = c.xmm[2];  // 003087A9 movaps xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 003087AC mulss xmm3, xmm2
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 003087B0 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.eax));  // 003087B6 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi);  // 003087BA subss xmm0, [esi]
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 003087BE movss [esp+0x14], xmm2
    c.xmm[2] = c.xmm[1];  // 003087C4 movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 003087C7 mulss xmm2, xmm1
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 003087CB movss [esp+0x10], xmm1
    c.xmm[1] = c.xmm[0];  // 003087D1 movaps xmm1, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];  // 003087D4 addss xmm3, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 003087D8 mulss xmm1, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];  // 003087DC addss xmm3, xmm1
    W32(c.esp + 0x5Cu, c.xmm[3].u[0]);  // 003087E0 movss [esp+0x5C], xmm3
    x87_push(c, double(F(c.esp + 0x5Cu)));  // 003087E6 fld [esp+0x5C]
    W32(c.esp + 0x54u, c.edi);  // 003087EA mov [esp+0x54], edi
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 003087EE movss [esp+0x0C], xmm0
    CallAt(c, 0x0033ACF4, 0x003087F9);  // 003087F4 call 0x0033ACF4
    FstpF_a1_r25(c, c.esp + 0x5Cu);  // 003087F9 fstp [esp+0x5C]
    x87_push(c, double(F(c.esp + 0x5Cu)));  // 003087FD fld [esp+0x5C]
    FstpF_a1_r25(c, c.esp + 0x5Cu);  // 00308801 fstp [esp+0x5C]
    x87_push(c, double(F(0x83EAFCu)));  // 00308805 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x5Cu)));  // 0030880B fld [esp+0x5C]
    da = ST_a1_r25(c, 0); db = ST_a1_r25(c, 1); x87_pop(c);  // 0030880F fucomip st0, st1
    { ST_a1_r25(c, 0) = ST_a1_r25(c, 0); x87_pop(c); }  // 00308811 fstp st0
    SetHigh8(c.eax, LahfOf_a1_r25(da, db));  // 00308813 lahf
    if (EvenParity_a1_r25(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00308817 jnp 0x00308841
        LoadSS(c, 0, R32(0x83EB20u));  // 00308819 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x5Cu);  // 00308821 divss xmm0, [esp+0x5C]
        c.xmm[1] = c.xmm[0];  // 00308827 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0xCu);  // 0030882A mulss xmm1, [esp+0x0C]
        c.xmm[2] = c.xmm[0];  // 00308830 movaps xmm2, xmm0
        c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0x10u);  // 00308833 mulss xmm2, [esp+0x10]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x14u);  // 00308839 mulss xmm0, [esp+0x14]
        goto loc_00308853;  // 0030883F jmp 0x00308853
    }
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00308841 movss xmm0, dword ptr [esp+0x14]
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 00308847 movss xmm2, dword ptr [esp+0x10]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 0030884D movss xmm1, dword ptr [esp+0x0C]
loc_00308853:
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 00308853 movss [esp+0x18], xmm1
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 00308859 movss [esp+0x1C], xmm2
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0030885F movss [esp+0x20], xmm0
    c.eax = R32(c.edi + 0x94u);  // 00308865 mov eax, [edi+0x94]
    if (c.eax == 0) {  // 0030886D jnz 0x0030889F
        c.edx = R32(c.edi + 0x5B8u);  // 0030886F mov edx, [edi+0x5B8]
        c.eax = R32(0x95F534u);  // 00308875 mov eax, [0x0095F534]
        c.ecx = R32(c.eax + 0x8u);  // 0030887A mov ecx, [eax+0x08]
        Push(c, 0x0u);  // 0030887D push 0x00
        Push(c, 0x0u);  // 0030887F push 0x00
        Push(c, c.edx);  // 00308881 push edx
        Push(c, 0x0u);  // 00308882 push 0x00
        Push(c, c.ecx);  // 00308884 push ecx
        c.eax = c.esp + 0x2Cu;  // 00308885 lea eax, [esp+0x2C]
        CallAt(c, 0x002704C0, 0x0030888E);  // 00308889 call 0x002704C0
        Push(c, 0xA3u);  // 0030888E push 0xA3
        Push(c, c.esi);  // 00308893 push esi
        CallAt(c, 0x002DE2D0, 0x00308899);  // 00308894 call 0x002DE2D0
        c.esp = c.esp + 0x1Cu;  // 00308899 add esp, 0x1C
        W8(c.eax + 0x3u, uint8_t((c.ebx & 0xFF)));  // 0030889C mov byte ptr [eax+0x03], bl
    }
    c.edi = Pop(c);  // 0030889F pop edi
    c.esi = Pop(c);  // 003088A0 pop esi
    c.ebx = Pop(c);  // 003088A1 pop ebx
    c.esp = c.esp + 0x4Cu;  // 003088A2 add esp, 0x4C
    return Ret(c);  // 003088A5 ret
}

// Scr_ActorShoot (00308A30): an entity handle and a value: the actor fires (0x219390 with value, 0, 1), 0x95f704 the actor's entity meanwhile
void Scr_ActorShoot(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00308A30 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00308A34 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00308A36 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00308A89;  // 00308A40 jnl 0x00308A89
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00308A42 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00308A49 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00308A89;  // 00308A4E jnz 0x00308A89
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00308A50 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00308A89;  // 00308A59 jz 0x00308A89
    c.eax = R32(c.eax + 0x240u);  // 00308A5B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00308A89;  // 00308A63 jz 0x00308A89
    c.edx = R32(c.esp + 0x8u);  // 00308A65 mov edx, [esp+0x08]
    c.ecx = R32(c.eax);  // 00308A69 mov ecx, [eax]
    Push(c, 0x1u);  // 00308A6B push 0x01
    Push(c, 0x0u);  // 00308A6D push 0x00
    Push(c, c.edx);  // 00308A6F push edx
    Push(c, c.eax);  // 00308A70 push eax
    W32(0x95F704u, c.ecx);  // 00308A71 mov [0x0095F704], ecx
    CallAt(c, 0x00219390, 0x00308A7C);  // 00308A77 call 0x00219390
    c.esp = c.esp + 0x10u;  // 00308A7C add esp, 0x10
    W32(0x95F704u, 0x0u);  // 00308A7F mov dword ptr [0x0095F704], 0x00
loc_00308A89:
    return Ret(c);  // 00308A89 ret
}

// Scr_ActorShootAccuracy (00308A90): an entity handle and a value: the same with (1.0, value, 1)
void Scr_ActorShootAccuracy(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00308A90 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00308A94 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00308A96 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00308AEC;  // 00308AA0 jnl 0x00308AEC
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00308AA2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00308AA9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00308AEC;  // 00308AAE jnz 0x00308AEC
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00308AB0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00308AEC;  // 00308AB9 jz 0x00308AEC
    c.eax = R32(c.eax + 0x240u);  // 00308ABB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00308AEC;  // 00308AC3 jz 0x00308AEC
    c.edx = R32(c.esp + 0xCu);  // 00308AC5 mov edx, [esp+0x0C]
    c.ecx = R32(c.eax);  // 00308AC9 mov ecx, [eax]
    Push(c, 0x1u);  // 00308ACB push 0x01
    Push(c, c.edx);  // 00308ACD push edx
    Push(c, 0x3F800000u);  // 00308ACE push 0x3F800000
    Push(c, c.eax);  // 00308AD3 push eax
    W32(0x95F704u, c.ecx);  // 00308AD4 mov [0x0095F704], ecx
    CallAt(c, 0x00219390, 0x00308ADF);  // 00308ADA call 0x00219390
    c.esp = c.esp + 0x10u;  // 00308ADF add esp, 0x10
    W32(0x95F704u, 0x0u);  // 00308AE2 mov dword ptr [0x0095F704], 0x00
loc_00308AEC:
    return Ret(c);  // 00308AEC ret
}

// Scr_TurretFire (00308BB0): two entity handles: Turret_FireForUserOrDriver (jumped to) for a turret (+0x24c), "is not a turret" formatted (va, jumped to) otherwise
void Scr_TurretFire(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00308BB0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00308BB4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00308BB6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00308C4E;  // 00308BC0 jnl 0x00308C4E
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00308BC6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00308BCD shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00308C4E;  // 00308BD2 jnz 0x00308C4E
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00308BD4 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00308C4E;  // 00308BDD jz 0x00308C4E
    Push(c, c.esi);  // 00308BDF push esi
    c.esi = R32(c.esp + 0xCu);  // 00308BE0 mov esi, [esp+0x0C]
    c.edx = c.esi;  // 00308BE4 mov edx, esi
    c.edx = c.edx & 0xFFFu;  // 00308BE6 and edx, 0xFFF
    c.ecx = 0u;  // 00308BEC xor ecx, ecx
    if (int32_t(c.edx) >= int32_t(0x540u)) goto loc_00308C0D;  // 00308BF4 jnl 0x00308C0D
    Push(c, c.edi);  // 00308BF6 push edi
    c.edi = R32(c.edx * 8 + 0x97A96Cu);  // 00308BF7 mov edi, [edx*8+0x97A96C]
    c.esi = c.esi >> 12u;  // 00308BFE shr esi, 0x0C
    ua = c.esi; ub = c.edi;
    c.edi = Pop(c);  // 00308C03 pop edi
    if (ua != ub) goto loc_00308C0D;  // 00308C04 jnz 0x00308C0D
    c.ecx = R32(c.edx * 8 + 0x97A968u);  // 00308C06 mov ecx, [edx*8+0x97A968]
loc_00308C0D:
    c.edx = R32(c.eax + 0x24Cu);  // 00308C0D mov edx, [eax+0x24C]
    ua = c.edx;
    c.esi = Pop(c);  // 00308C15 pop esi
    if (ua == 0) {  // 00308C16 jnz 0x00308C49
        c.eax = R32(c.eax + 0x25Cu);  // 00308C18 mov eax, [eax+0x25C]
        if (c.eax != 0) {  // 00308C20 jz 0x00308C36
            c.eax = c.eax + 0x6u;  // 00308C22 add eax, 0x06
            W32(c.esp + 0x8u, c.eax);  // 00308C25 mov [esp+0x08], eax
            W32(c.esp + 0x4u, 0x832094u);  // 00308C29 mov dword ptr [esp+0x04], 0x832094
            return Jump(c, 0x002A93D0);  // 00308C31 jmp 0x002A93D0
        }
        c.eax = 0u;  // 00308C36 xor eax, eax
        W32(c.esp + 0x8u, c.eax);  // 00308C38 mov [esp+0x08], eax
        W32(c.esp + 0x4u, 0x832094u);  // 00308C3C mov dword ptr [esp+0x04], 0x832094
        return Jump(c, 0x002A93D0);  // 00308C44 jmp 0x002A93D0
    }
    return Jump(c, 0x00271B20);  // 00308C49 jmp 0x00271B20
loc_00308C4E:
    return Ret(c);  // 00308C4E ret
}

// Scr_ActorFindBetterCover (00308C50): an entity handle: Actor_Cover_FindBetterCover when the actor's +0x8 or +0xa4 is 1, 0x95f704 the actor's entity meanwhile; eax its result, 0 otherwise
void Scr_ActorFindBetterCover(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00308C50 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00308C54 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00308C56 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00308C99;  // 00308C60 jnl 0x00308C99
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00308C62 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00308C69 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00308C99;  // 00308C6E jnz 0x00308C99
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00308C70 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00308C99;  // 00308C79 jz 0x00308C99
    c.eax = R32(c.eax + 0x240u);  // 00308C7B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00308C99;  // 00308C83 jz 0x00308C99
    c.edx = R32(c.eax + 0x8u);  // 00308C85 mov edx, [eax+0x08]
    c.ecx = 0x1u;  // 00308C88 mov ecx, 0x01
    if (c.edx == c.ecx) goto loc_00308C9C;  // 00308C8F jz 0x00308C9C
    if (R32(c.eax + 0xA4u) == c.ecx) goto loc_00308C9C;  // 00308C97 jz 0x00308C9C
loc_00308C99:
    c.eax = 0u;  // 00308C99 xor eax, eax
    return Ret(c);  // 00308C9B ret
loc_00308C9C:
    c.ecx = R32(c.eax);  // 00308C9C mov ecx, [eax]
    W32(0x95F704u, c.ecx);  // 00308C9E mov [0x0095F704], ecx
    CallAt(c, 0x0021D590, 0x00308CA9);  // 00308CA4 call 0x0021D590
    W32(0x95F704u, 0x0u);  // 00308CA9 mov dword ptr [0x0095F704], 0x00
    return Ret(c);  // 00308CB3 ret
}

// Scr_StalingradSpawn (00308CC0): a spawner's entity handle, a name and a memory context: an actor spawned (0x21ceb0, forced) from an actor spawner not used this frame (+0x2f0 set); eax the new entity number, 0 with a message formatted for another entity
void Scr_StalingradSpawn(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00308CC0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00308CC4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00308CC6 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00308CD0 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00308D94;  // 00308CD1 jnl 0x00308D94
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00308CD7 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00308CDE shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00308D94;  // 00308CE3 jnz 0x00308D94
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00308CE9 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00308D94;  // 00308CF2 jz 0x00308D94
    Push(c, 0x0u);  // 00308CF8 push 0x00
    c.ecx = c.esp + 0xCu;  // 00308CFA lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D5D0, 0x00308D03);  // 00308CFE call 0x0011D5D0
    c.eax = R32(c.esp + 0xCu);  // 00308D03 mov eax, [esp+0x0C]
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x8u;  // 00308D0A lea ecx, [esp+0x08]
    if (ua != ub) {  // 00308D0E jz 0x00308D18
        Push(c, c.eax);  // 00308D10 push eax
        CallAt(c, 0x0011D600, 0x00308D16);  // 00308D11 call 0x0011D600
        goto loc_00308D1F;  // 00308D16 jmp 0x00308D1F
    }
    Push(c, 0x0u);  // 00308D18 push 0x00
    CallAt(c, 0x0011E0F0, 0x00308D1F);  // 00308D1A call 0x0011E0F0
loc_00308D1F:
    if (uint32_t(R8(c.esi)) == 0xCu) goto loc_00308D98;  // 00308D22 jz 0x00308D98
    c.eax = R32(c.esi + 0x264u);  // 00308D24 mov eax, [esi+0x264]
    if (c.eax == 0) goto loc_00308D46;  // 00308D2C jz 0x00308D46
    c.eax = c.eax + 0x6u;  // 00308D2E add eax, 0x06
    if (c.eax == 0) goto loc_00308D46;  // 00308D31 jz 0x00308D46
    c.eax = R32(c.esi + 0x264u);  // 00308D33 mov eax, [esi+0x264]
    if (c.eax != 0) {  // 00308D3B jz 0x00308D42
        c.ecx = c.eax + 0x6u;  // 00308D3D lea ecx, [eax+0x06]
        goto loc_00308D4B;  // 00308D40 jmp 0x00308D4B
    }
    c.ecx = 0u;  // 00308D42 xor ecx, ecx
    goto loc_00308D4B;  // 00308D44 jmp 0x00308D4B
loc_00308D46:
    c.ecx = 0x83223Cu;  // 00308D46 mov ecx, 0x83223C
loc_00308D4B:
    c.eax = R32(c.esi + 0x25Cu);  // 00308D4B mov eax, [esi+0x25C]
    if (c.eax != 0) {  // 00308D53 jz 0x00308D5A
        c.eax = c.eax + 0x6u;  // 00308D55 add eax, 0x06
        goto loc_00308D5C;  // 00308D58 jmp 0x00308D5C
    }
    c.eax = 0u;  // 00308D5A xor eax, eax
loc_00308D5C:
    x87_push(c, double(F(c.esi + 0x148u)));  // 00308D5C fld [esi+0x148]
    c.esp = c.esp - 0x18u;  // 00308D62 sub esp, 0x18
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST_a1_r25(c, 0); x87_pop(c); }  // 00308D65 fstp [esp+0x10]
    x87_push(c, double(F(c.esi + 0x144u)));  // 00308D69 fld [esi+0x144]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST_a1_r25(c, 0); x87_pop(c); }  // 00308D6F fstp [esp+0x08]
    x87_push(c, double(F(c.esi + 0x140u)));  // 00308D73 fld [esi+0x140]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST_a1_r25(c, 0); x87_pop(c); }  // 00308D79 fstp [esp]
    Push(c, c.eax);  // 00308D7C push eax
    Push(c, c.ecx);  // 00308D7D push ecx
    Push(c, 0x8321B8u);  // 00308D7E push 0x8321B8
    CallAt(c, 0x002A93D0, 0x00308D88);  // 00308D83 call 0x002A93D0
    c.esp = c.esp + 0x24u;  // 00308D88 add esp, 0x24
loc_00308D8B:
    c.ecx = c.esp + 0x8u;  // 00308D8B lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x00308D94);  // 00308D8F call 0x0011D640
loc_00308D94:
    c.eax = 0u;  // 00308D94 xor eax, eax
    c.esi = Pop(c);  // 00308D96 pop esi
    return Ret(c);  // 00308D97 ret
loc_00308D98:
    c.eax = R32(c.esi + 0x2F0u);  // 00308D98 mov eax, [esi+0x2F0]
    if (int32_t(c.eax) >= int32_t(R32(0x98540Cu))) goto loc_00308D8B;  // 00308DA4 jnl 0x00308D8B
    c.eax = R32(c.esp + 0x10u);  // 00308DA6 mov eax, [esp+0x10]
    if (c.eax == 0) {  // 00308DAC jnz 0x00308DB3
        c.eax = c.eax | 0xFFFFFFFFu;  // 00308DAE or eax, 0xFFFFFFFF
        goto loc_00308DB6;  // 00308DB1 jmp 0x00308DB6
    }
    c.eax = R32(c.eax + 0x28u);  // 00308DB3 mov eax, [eax+0x28]
loc_00308DB6:
    Push(c, c.eax);  // 00308DB6 push eax
    Push(c, 0x1u);  // 00308DB7 push 0x01
    c.ecx = c.esp + 0x10u;  // 00308DB9 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00308DBD push ecx
    Push(c, c.esi);  // 00308DBE push esi
    CallAt(c, 0x0021CEB0, 0x00308DC4);  // 00308DBF call 0x0021CEB0
    c.esp = c.esp + 0x10u;  // 00308DC4 add esp, 0x10
    if (c.eax == 0) goto loc_00308D8B;  // 00308DC9 jz 0x00308D8B
    c.edx = R32(0x98540Cu);  // 00308DCB mov edx, [0x0098540C]
    W32(c.esi + 0x2F0u, c.edx);  // 00308DD1 mov [esi+0x2F0], edx
    c.esi = R32(c.eax + 0x224u);  // 00308DD7 mov esi, [eax+0x224]
    c.ecx = c.esp + 0x8u;  // 00308DDD lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x00308DE6);  // 00308DE1 call 0x0011D640
    c.eax = c.esi;  // 00308DE6 mov eax, esi
    c.esi = Pop(c);  // 00308DE8 pop esi
    return Ret(c);  // 00308DE9 ret
}

// Scr_DoSpawn (00308DF0): the same, not forced
void Scr_DoSpawn(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00308DF0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00308DF4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00308DF6 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00308E00 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00308EBB;  // 00308E01 jnl 0x00308EBB
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00308E07 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00308E0E shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00308EBB;  // 00308E13 jnz 0x00308EBB
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00308E19 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00308EBB;  // 00308E22 jz 0x00308EBB
    Push(c, 0x0u);  // 00308E28 push 0x00
    c.ecx = c.esp + 0xCu;  // 00308E2A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D5D0, 0x00308E33);  // 00308E2E call 0x0011D5D0
    c.eax = R32(c.esp + 0xCu);  // 00308E33 mov eax, [esp+0x0C]
    if (R32(c.eax) != 0x0u) {  // 00308E3A jz 0x00308E46
        Push(c, c.eax);  // 00308E3C push eax
        c.ecx = c.esp + 0xCu;  // 00308E3D lea ecx, [esp+0x0C]
        CallAt(c, 0x0011D600, 0x00308E46);  // 00308E41 call 0x0011D600
    }
    if (uint32_t(R8(c.esi)) == 0xCu) goto loc_00308EBF;  // 00308E49 jz 0x00308EBF
    c.eax = R32(c.esi + 0x264u);  // 00308E4B mov eax, [esi+0x264]
    if (c.eax == 0) goto loc_00308E6D;  // 00308E53 jz 0x00308E6D
    c.eax = c.eax + 0x6u;  // 00308E55 add eax, 0x06
    if (c.eax == 0) goto loc_00308E6D;  // 00308E58 jz 0x00308E6D
    c.eax = R32(c.esi + 0x264u);  // 00308E5A mov eax, [esi+0x264]
    if (c.eax != 0) {  // 00308E62 jz 0x00308E69
        c.ecx = c.eax + 0x6u;  // 00308E64 lea ecx, [eax+0x06]
        goto loc_00308E72;  // 00308E67 jmp 0x00308E72
    }
    c.ecx = 0u;  // 00308E69 xor ecx, ecx
    goto loc_00308E72;  // 00308E6B jmp 0x00308E72
loc_00308E6D:
    c.ecx = 0x83223Cu;  // 00308E6D mov ecx, 0x83223C
loc_00308E72:
    c.eax = R32(c.esi + 0x25Cu);  // 00308E72 mov eax, [esi+0x25C]
    if (c.eax != 0) {  // 00308E7A jz 0x00308E81
        c.eax = c.eax + 0x6u;  // 00308E7C add eax, 0x06
        goto loc_00308E83;  // 00308E7F jmp 0x00308E83
    }
    c.eax = 0u;  // 00308E81 xor eax, eax
loc_00308E83:
    x87_push(c, double(F(c.esi + 0x148u)));  // 00308E83 fld [esi+0x148]
    c.esp = c.esp - 0x18u;  // 00308E89 sub esp, 0x18
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST_a1_r25(c, 0); x87_pop(c); }  // 00308E8C fstp [esp+0x10]
    x87_push(c, double(F(c.esi + 0x144u)));  // 00308E90 fld [esi+0x144]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST_a1_r25(c, 0); x87_pop(c); }  // 00308E96 fstp [esp+0x08]
    x87_push(c, double(F(c.esi + 0x140u)));  // 00308E9A fld [esi+0x140]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST_a1_r25(c, 0); x87_pop(c); }  // 00308EA0 fstp [esp]
    Push(c, c.eax);  // 00308EA3 push eax
    Push(c, c.ecx);  // 00308EA4 push ecx
    Push(c, 0x8321B8u);  // 00308EA5 push 0x8321B8
    CallAt(c, 0x002A93D0, 0x00308EAF);  // 00308EAA call 0x002A93D0
    c.esp = c.esp + 0x24u;  // 00308EAF add esp, 0x24
loc_00308EB2:
    c.ecx = c.esp + 0x8u;  // 00308EB2 lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x00308EBB);  // 00308EB6 call 0x0011D640
loc_00308EBB:
    c.eax = 0u;  // 00308EBB xor eax, eax
    c.esi = Pop(c);  // 00308EBD pop esi
    return Ret(c);  // 00308EBE ret
loc_00308EBF:
    c.eax = R32(c.esi + 0x2F0u);  // 00308EBF mov eax, [esi+0x2F0]
    if (int32_t(c.eax) >= int32_t(R32(0x98540Cu))) goto loc_00308EB2;  // 00308ECB jnl 0x00308EB2
    c.eax = R32(c.esp + 0x10u);  // 00308ECD mov eax, [esp+0x10]
    if (c.eax == 0) {  // 00308ED3 jnz 0x00308EDA
        c.eax = c.eax | 0xFFFFFFFFu;  // 00308ED5 or eax, 0xFFFFFFFF
        goto loc_00308EDD;  // 00308ED8 jmp 0x00308EDD
    }
    c.eax = R32(c.eax + 0x28u);  // 00308EDA mov eax, [eax+0x28]
loc_00308EDD:
    Push(c, c.eax);  // 00308EDD push eax
    Push(c, 0x0u);  // 00308EDE push 0x00
    c.ecx = c.esp + 0x10u;  // 00308EE0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00308EE4 push ecx
    Push(c, c.esi);  // 00308EE5 push esi
    CallAt(c, 0x0021CEB0, 0x00308EEB);  // 00308EE6 call 0x0021CEB0
    c.esp = c.esp + 0x10u;  // 00308EEB add esp, 0x10
    if (c.eax == 0) goto loc_00308EB2;  // 00308EF0 jz 0x00308EB2
    c.edx = R32(0x98540Cu);  // 00308EF2 mov edx, [0x0098540C]
    W32(c.esi + 0x2F0u, c.edx);  // 00308EF8 mov [esi+0x2F0], edx
    c.esi = R32(c.eax + 0x224u);  // 00308EFE mov esi, [eax+0x224]
    c.ecx = c.esp + 0x8u;  // 00308F04 lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x00308F0D);  // 00308F08 call 0x0011D640
    c.eax = c.esi;  // 00308F0D mov eax, esi
    c.esi = Pop(c);  // 00308F0F pop esi
    return Ret(c);  // 00308F10 ret
}

// Scr_DoSpawnUnnamed (00308FF0): a spawner's entity handle and a memory context: Scr_DoSpawn with an empty name
void Scr_DoSpawnUnnamed(X86Context& c) {
    Push(c, c.ecx);  // 00308FF0 push ecx
    Push(c, c.esi);  // 00308FF1 push esi
    Push(c, 0x0u);  // 00308FF2 push 0x00
    c.ecx = c.esp + 0x8u;  // 00308FF4 lea ecx, [esp+0x08]
    CallAt(c, 0x0011D5D0, 0x00308FFD);  // 00308FF8 call 0x0011D5D0
    c.eax = R32(c.esp + 0x10u);  // 00308FFD mov eax, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 00309001 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 00309005 push eax
    c.ecx = c.esp + 0x8u;  // 00309006 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0030900A push ecx
    Push(c, c.edx);  // 0030900B push edx
    CallAt(c, 0x00308DF0, 0x00309011);  // 0030900C call 0x00308DF0
    c.esp = c.esp + 0xCu;  // 00309011 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 00309014 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00309018 mov esi, eax
    CallAt(c, 0x0011D640, 0x0030901F);  // 0030901A call 0x0011D640
    c.eax = c.esi;  // 0030901F mov eax, esi
    c.esi = Pop(c);  // 00309021 pop esi
    c.ecx = Pop(c);  // 00309022 pop ecx
    return Ret(c);  // 00309023 ret
}
}  // namespace
DECOMP_FUNC(00303880) { decomp::Scr_BadPlaceDelete(ctx); }
DECOMP_FUNC(003038A0) { decomp::Scr_SpawnBoxEntity(ctx); }
DECOMP_FUNC(00303B70) { decomp::Scr_ActorStopUseTurret(ctx); }
DECOMP_FUNC(00303D20) { decomp::Scr_BadPlaceArc(ctx); }
DECOMP_FUNC(00303E70) { decomp::Scr_BadPlaceCylinder(ctx); }
DECOMP_FUNC(00304DC0) { decomp::Scr_EntSetModel(ctx); }
DECOMP_FUNC(00304E00) { decomp::Scr_ActorMagicGrenade(ctx); }
DECOMP_FUNC(00305280) { decomp::Scr_SpawnItem(ctx); }
DECOMP_FUNC(00305560) { decomp::Scr_ActorGrabGrenade(ctx); }
DECOMP_FUNC(003055B0) { decomp::Scr_ActorEnterProne(ctx); }
DECOMP_FUNC(00305610) { decomp::Scr_ActorMagicGrenadeDefault(ctx); }
DECOMP_FUNC(00306120) { decomp::Scr_Spawn(ctx); }
DECOMP_FUNC(00306F60) { decomp::Scr_RadiusDamage(ctx); }
DECOMP_FUNC(00307250) { decomp::Scr_ActorCanUseTurret(ctx); }
DECOMP_FUNC(00307300) { decomp::Scr_ActorMelee(ctx); }
DECOMP_FUNC(00307690) { decomp::Scr_ActorUseTurret(ctx); }
DECOMP_FUNC(00308720) { decomp::Scr_MagicBullet(ctx); }
DECOMP_FUNC(00308A30) { decomp::Scr_ActorShoot(ctx); }
DECOMP_FUNC(00308A90) { decomp::Scr_ActorShootAccuracy(ctx); }
DECOMP_FUNC(00308BB0) { decomp::Scr_TurretFire(ctx); }
DECOMP_FUNC(00308C50) { decomp::Scr_ActorFindBetterCover(ctx); }
DECOMP_FUNC(00308CC0) { decomp::Scr_StalingradSpawn(ctx); }
DECOMP_FUNC(00308DF0) { decomp::Scr_DoSpawn(ctx); }
DECOMP_FUNC(00308FF0) { decomp::Scr_DoSpawnUnnamed(ctx); }

// ---- from a1_r27.cpp ----
// Agent 1, round 27: small functions from 0x2F4550 to 0x302210: the game interface entries the tables at
// [0x95F49C] and 0x8D20EC..0x8D2170 point at (setters of globals, script field accessors, empty and constant entries),
// checkpoint values, HUD message and meter calls, script waits and threads, objectives, turrets, teams, hints,
// weapon slots and ammo, actor angles, and the load command.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0) where
// it names them; the others are named from what the code does. The code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Entity handles hold the entity's index in the
// low 12 bits (below 0x540) and the slot's serial above, checked against the table at 0x97a968 (entity, serial).
// Script strings hold a pointer to their rep, whose text starts at +6.
//
namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST_a1_r27(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
}  // namespace

// ScrField_Nop_2F4D40 (002F4D40): an empty script field accessor (ret)
void ScrField_Nop_2F4D40(X86Context& c) {
    return Ret(c);  // 002F4D40 ret
}

// ScrField_GetMsAsSeconds (002F4E00): script field getter: the int at the field's offset times 0.001, truncated
void ScrField_GetMsAsSeconds(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002F4E00 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 002F4E04 mov ecx, [esp+0x04]
    c.xmm[0].f[0] = float(int32_t(R32(c.ecx + c.eax * 1)));  // 002F4E08 cvtsi2ss xmm0, [ecx+eax*1]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 002F4E0D mulss xmm0, [0x0083EB4C]
    c.eax = R32(c.esp + 0xCu);  // 002F4E15 mov eax, [esp+0x0C]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002F4E19 cvttss2si edx, xmm0
    W32(c.eax, c.edx);  // 002F4E1D mov [eax], edx
    return Ret(c);  // 002F4E1F ret
}

// ScrField_Nop_2F4E50 (002F4E50): an empty script field accessor (ret)
void ScrField_Nop_2F4E50(X86Context& c) {
    return Ret(c);  // 002F4E50 ret
}

// Nop_002F4E90 (002F4E90): an empty function (ret)
void Nop_002F4E90(X86Context& c) {
    return Ret(c);  // 002F4E90 ret
}

// ScrField_GetByte (002F4EB0): script field getter: the byte at the field's offset, widened
void ScrField_GetByte(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002F4EB0 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 002F4EB4 mov ecx, [esp+0x04]
    c.edx = uint32_t(R8(c.ecx + c.eax * 1));  // 002F4EB8 movzx edx, byte ptr [ecx+eax*1]
    c.eax = R32(c.esp + 0xCu);  // 002F4EBC mov eax, [esp+0x0C]
    W32(c.eax, c.edx);  // 002F4EC0 mov [eax], edx
    return Ret(c);  // 002F4EC2 ret
}

// ScrField_SetByte (002F4ED0): script field setter: the value's byte into the field's offset
void ScrField_SetByte(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 002F4ED0 mov eax, [esp+0x0C]
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002F4ED4 mov cl, byte ptr [eax]
    c.edx = R32(c.esp + 0x8u);  // 002F4ED6 mov edx, [esp+0x08]
    c.eax = R32(c.esp + 0x4u);  // 002F4EDA mov eax, [esp+0x04]
    W8(c.eax + c.edx * 1, uint8_t((c.ecx & 0xFF)));  // 002F4EDE mov byte ptr [eax+edx*1], cl
    return Ret(c);  // 002F4EE1 ret
}

// GameApi_FreeEntityScriptObject (002F4F00): frees the script object at esi+0x428 through the import table (+0x808) and clears it
void GameApi_FreeEntityScriptObject(X86Context& c) {
    c.eax = R32(c.esi + 0x428u);  // 002F4F00 mov eax, [esi+0x428]
    if (c.eax == 0) goto loc_002F4F20;  // 002F4F08 jz 0x002F4F20
    c.ecx = R32(0x95F49Cu);  // 002F4F0A mov ecx, [0x0095F49C]
    c.ecx = R32(c.ecx + 0x808u);  // 002F4F10 mov ecx, [ecx+0x808]
    if (c.ecx == 0) goto loc_002F4F20;  // 002F4F18 jz 0x002F4F20
    Push(c, c.eax);  // 002F4F1A push eax
    CallAt(c, c.ecx, 0x002F4F1D);  // 002F4F1B call ecx
    c.esp = c.esp + 0x4u;  // 002F4F1D add esp, 0x04
loc_002F4F20:
    W32(c.esi + 0x428u, 0x0u);  // 002F4F20 mov dword ptr [esi+0x428], 0x00
    return Ret(c);  // 002F4F2A ret
}

// BroFunc_FindByName (002F4F30): looks a name's hash up in the 0x34 BroFunc entries at 0x927170, printing "BroFunc: %s, NOT FOUND" when asked
void BroFunc_FindByName(X86Context& c) {
    c.esp = c.esp - 0x80u;  // 002F4F30 sub esp, 0x80
    c.edx = c.esi;  // 002F4F36 mov edx, esi
    CallAt(c, 0x00292FE0, 0x002F4F3D);  // 002F4F38 call 0x00292FE0
    c.edx = 0x927170u;  // 002F4F3D mov edx, 0x927170
    c.ecx = 0u;  // 002F4F42 xor ecx, ecx
loc_002F4F44:
    if (c.eax != R32(c.edx)) {  // 002F4F46 jz 0x002F4F78
        c.ecx = c.ecx + 1u;  // 002F4F48 inc ecx
        c.edx = c.edx + 0x8u;  // 002F4F49 add edx, 0x08
        if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_002F4F44;  // 002F4F4F jl 0x002F4F44
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x84u)));  // 002F4F51 mov al, byte ptr [esp+0x84]
        if ((c.eax & 0xFF) != 0) {  // 002F4F5A jz 0x002F4F6F
            Push(c, c.esi);  // 002F4F5C push esi
            c.eax = c.esp + 0x4u;  // 002F4F5D lea eax, [esp+0x04]
            Push(c, 0x832320u);  // 002F4F61 push 0x832320
            Push(c, c.eax);  // 002F4F66 push eax
            CallAt(c, 0x001EE901, 0x002F4F6C);  // 002F4F67 call 0x001EE901
            c.esp = c.esp + 0xCu;  // 002F4F6C add esp, 0x0C
        }
        c.eax = 0u;  // 002F4F6F xor eax, eax
        c.esp = c.esp + 0x80u;  // 002F4F71 add esp, 0x80
        return Ret(c);  // 002F4F77 ret
    }
    c.eax = R32(c.edx + 0x4u);  // 002F4F78 mov eax, [edx+0x04]
    c.esp = c.esp + 0x80u;  // 002F4F7B add esp, 0x80
    return Ret(c);  // 002F4F81 ret
}

// GameApi_NotifyByNames (002F5010): hashes two names and notifies through the import table (+0x858)
void GameApi_NotifyByNames(X86Context& c) {
    Push(c, c.esi);  // 002F5010 push esi
    Push(c, c.eax);  // 002F5011 push eax
    CallAt(c, 0x001FA3B2, 0x002F5017);  // 002F5012 call 0x001FA3B2
    c.edx = c.eax;  // 002F5017 mov edx, eax
    CallAt(c, 0x00292FE0, 0x002F501E);  // 002F5019 call 0x00292FE0
    c.ecx = R32(c.esp + 0xCu);  // 002F501E mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 002F5022 push ecx
    c.esi = c.eax;  // 002F5023 mov esi, eax
    CallAt(c, 0x001FA3B2, 0x002F502A);  // 002F5025 call 0x001FA3B2
    c.edx = c.eax;  // 002F502A mov edx, eax
    CallAt(c, 0x00292FE0, 0x002F5031);  // 002F502C call 0x00292FE0
    c.edx = R32(c.esp + 0x18u);  // 002F5031 mov edx, [esp+0x18]
    c.ecx = R32(c.esp + 0x14u);  // 002F5035 mov ecx, [esp+0x14]
    Push(c, c.edx);  // 002F5039 push edx
    c.edx = R32(0x95F49Cu);  // 002F503A mov edx, [0x0095F49C]
    Push(c, c.esi);  // 002F5040 push esi
    Push(c, c.ecx);  // 002F5041 push ecx
    Push(c, c.eax);  // 002F5042 push eax
    CallAt(c, R32(c.edx + 0x858u), 0x002F5049);  // 002F5043 call [edx+0x858]
    c.esp = c.esp + 0x18u;  // 002F5049 add esp, 0x18
    c.esi = Pop(c);  // 002F504C pop esi
    return Ret(c);  // 002F504D ret
}

// GameApi_GetGlobal92716C (002F5050): returns the word at 0x92716c
void GameApi_GetGlobal92716C(X86Context& c) {
    c.eax = R32(0x92716Cu);  // 002F5050 mov eax, [0x0092716C]
    return Ret(c);  // 002F5055 ret
}

// GameApi_SetGlobal92716C (002F5060): stores eax into 0x92716c
void GameApi_SetGlobal92716C(X86Context& c) {
    W32(0x92716Cu, c.eax);  // 002F5060 mov [0x0092716C], eax
    return Ret(c);  // 002F5065 ret
}

// GameApi_CallHook927090 (002F5070): calls the function at 0x927090 when one is set
void GameApi_CallHook927090(X86Context& c) {
    c.eax = R32(0x927090u);  // 002F5070 mov eax, [0x00927090]
    if (c.eax != 0) {  // 002F5077 jz 0x002F507B
        return Jump(c, c.eax);  // 002F5079 jmp eax
    }
    return Ret(c);  // 002F507B ret
}

// GameApi_RefEntityScriptObject (002F5090): takes a reference to the entity's script object (+0x428) through the import table (+0x810)
void GameApi_RefEntityScriptObject(X86Context& c) {
    c.ecx = R32(0x95F49Cu);  // 002F5090 mov ecx, [0x0095F49C]
    if (c.ecx == 0) goto loc_002F50B8;  // 002F5098 jz 0x002F50B8
    c.eax = R32(c.eax + 0x428u);  // 002F509A mov eax, [eax+0x428]
    if (c.eax == 0) goto loc_002F50B8;  // 002F50A2 jz 0x002F50B8
    Push(c, c.eax);  // 002F50A4 push eax
    CallAt(c, R32(c.ecx + 0x810u), 0x002F50AB);  // 002F50A5 call [ecx+0x810]
    c.ecx = R32(c.esp + 0x8u);  // 002F50AB mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 002F50AF add esp, 0x04
    W32(c.ecx + 0x428u, c.eax);  // 002F50B2 mov [ecx+0x428], eax
loc_002F50B8:
    return Ret(c);  // 002F50B8 ret
}

// GameApi_CallImport804 (002F50C0): calls the import table's +0x804 with edx and ecx, or returns 0 without a table
void GameApi_CallImport804(X86Context& c) {
    c.eax = R32(0x95F49Cu);  // 002F50C0 mov eax, [0x0095F49C]
    if (c.eax != 0) {  // 002F50C7 jz 0x002F50D5
        Push(c, c.ecx);  // 002F50C9 push ecx
        Push(c, c.edx);  // 002F50CA push edx
        CallAt(c, R32(c.eax + 0x804u), 0x002F50D1);  // 002F50CB call [eax+0x804]
        c.esp = c.esp + 0x8u;  // 002F50D1 add esp, 0x08
        return Ret(c);  // 002F50D4 ret
    }
    c.eax = 0u;  // 002F50D5 xor eax, eax
    return Ret(c);  // 002F50D7 ret
}

// GameApi_ClearDword (002F5150): clears the word at eax
void GameApi_ClearDword(X86Context& c) {
    W32(c.eax, 0x0u);  // 002F5150 mov dword ptr [eax], 0x00
    return Ret(c);  // 002F5156 ret
}

// GameApi_SetCountAndRun (002F5DD0): stores the count into 0x92716c and runs the import table's +0x85c then +0x864
void GameApi_SetCountAndRun(X86Context& c) {
    c.ecx = R32(0x95F49Cu);  // 002F5DD0 mov ecx, [0x0095F49C]
    W32(0x92716Cu, c.eax);  // 002F5DD6 mov [0x0092716C], eax
    CallAt(c, R32(c.ecx + 0x85Cu), 0x002F5DE1);  // 002F5DDB call [ecx+0x85C]
    c.edx = R32(0x95F49Cu);  // 002F5DE1 mov edx, [0x0095F49C]
    return Jump(c, R32(c.edx + 0x864u));  // 002F5DE7 jmp [edx+0x864]
}

// GameApi_NotifyIndirect (002F5DF0): notifies through the import table (+0x858) with words read through its pointers
void GameApi_NotifyIndirect(X86Context& c) {
    c.edx = R32(c.ecx);  // 002F5DF0 mov edx, [ecx]
    c.ecx = R32(c.esp + 0x4u);  // 002F5DF2 mov ecx, [esp+0x04]
    Push(c, c.eax);  // 002F5DF6 push eax
    c.eax = R32(c.esp + 0xCu);  // 002F5DF7 mov eax, [esp+0x0C]
    Push(c, c.edx);  // 002F5DFB push edx
    c.edx = R32(c.ecx);  // 002F5DFC mov edx, [ecx]
    Push(c, c.eax);  // 002F5DFE push eax
    c.eax = R32(0x95F49Cu);  // 002F5DFF mov eax, [0x0095F49C]
    Push(c, c.edx);  // 002F5E04 push edx
    CallAt(c, R32(c.eax + 0x858u), 0x002F5E0B);  // 002F5E05 call [eax+0x858]
    c.esp = c.esp + 0x10u;  // 002F5E0B add esp, 0x10
    return Ret(c);  // 002F5E0E ret
}

// Scr_GetWeaponInSlot (002F7210): the weapon in a client's named weapon slot, or an error for an unknown slot
void Scr_GetWeaponInSlot(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F7210 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F7214 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F7216 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.ebx);  // 002F7220 push ebx
    if (int32_t(ua) >= int32_t(ub)) goto loc_002F72B9;  // 002F7221 jnl 0x002F72B9
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F7227 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F722E shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F72B9;  // 002F7233 jnz 0x002F72B9
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 002F7239 mov ebx, [eax*8+0x97A968]
    if (c.ebx == 0) goto loc_002F72B9;  // 002F7242 jz 0x002F72B9
    c.eax = R32(c.ebx + 0x23Cu);  // 002F7244 mov eax, [ebx+0x23C]
    if (c.eax == 0) goto loc_002F72B9;  // 002F724C jz 0x002F72B9
    Push(c, c.ebp);  // 002F724E push ebp
    c.ebp = R32(c.esp + 0x10u);  // 002F724F mov ebp, [esp+0x10]
    c.eax = R32(c.ebp);  // 002F7253 mov eax, [ebp]
    ua = c.eax;
    Push(c, c.esi);  // 002F7258 push esi
    Push(c, c.edi);  // 002F7259 push edi
    if (ua != 0) {  // 002F725A jz 0x002F7261
        c.edi = c.eax + 0x6u;  // 002F725C lea edi, [eax+0x06]
        goto loc_002F7263;  // 002F725F jmp 0x002F7263
    }
    c.edi = 0u;  // 002F7261 xor edi, edi
loc_002F7263:
    c.esi = 0u;  // 002F7263 xor esi, esi
loc_002F7265:
    c.eax = R32(c.esi * 4 + 0x8D23A8u);  // 002F7265 mov eax, [esi*4+0x8D23A8]
    Push(c, c.eax);  // 002F726C push eax
    Push(c, c.edi);  // 002F726D push edi
    CallAt(c, 0x001F1443, 0x002F7273);  // 002F726E call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F7273 add esp, 0x08
    if (c.eax != 0) {  // 002F7278 jz 0x002F7284
        c.esi = c.esi + 1u;  // 002F727A inc esi
        if (int32_t(c.esi) < int32_t(0x7u)) goto loc_002F7265;  // 002F727E jl 0x002F7265
        c.esi = 0u;  // 002F7280 xor esi, esi
        goto loc_002F7288;  // 002F7282 jmp 0x002F7288
    }
    if (c.esi != 0) goto loc_002F72A4;  // 002F7286 jnz 0x002F72A4
loc_002F7288:
    c.eax = R32(c.ebp);  // 002F7288 mov eax, [ebp]
    if (c.eax != 0) {  // 002F728D jz 0x002F7294
        c.eax = c.eax + 0x6u;  // 002F728F add eax, 0x06
        goto loc_002F7296;  // 002F7292 jmp 0x002F7296
    }
    c.eax = 0u;  // 002F7294 xor eax, eax
loc_002F7296:
    Push(c, c.eax);  // 002F7296 push eax
    Push(c, 0x831CB0u);  // 002F7297 push 0x831CB0
    CallAt(c, 0x002A93D0, 0x002F72A1);  // 002F729C call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002F72A1 add esp, 0x08
loc_002F72A4:
    c.ecx = R32(c.ebx + 0x23Cu);  // 002F72A4 mov ecx, [ebx+0x23C]
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + c.esi * 1 + 0x3F8u)))));  // 002F72AA movsx eax, byte ptr [ecx+esi*1+0x3F8]
    ua = c.eax;
    c.edi = Pop(c);  // 002F72B4 pop edi
    c.esi = Pop(c);  // 002F72B5 pop esi
    c.ebp = Pop(c);  // 002F72B6 pop ebp
    if (ua != 0) goto loc_002F72BD;  // 002F72B7 jnz 0x002F72BD
loc_002F72B9:
    c.eax = 0u;  // 002F72B9 xor eax, eax
    c.ebx = Pop(c);  // 002F72BB pop ebx
    return Ret(c);  // 002F72BC ret
loc_002F72BD:
    c.edx = R32(0x95F4D8u);  // 002F72BD mov edx, [0x0095F4D8]
    c.eax = R32(c.edx + c.eax * 4);  // 002F72C3 mov eax, [edx+eax*4]
    c.eax = R32(c.eax + 0x5A8u);  // 002F72C6 mov eax, [eax+0x5A8]
    c.ebx = Pop(c);  // 002F72CC pop ebx
    return Ret(c);  // 002F72CD ret
}

// Scr_GetWeaponAmmoFraction (002F7EF0): the fraction of a client's weapon's ammo left (clip or stock), 1 or 0 when none
void Scr_GetWeaponAmmoFraction(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F7EF0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F7EF4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F7EF6 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.edi);  // 002F7F00 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002F7F26;  // 002F7F01 jnl 0x002F7F26
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F7F03 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F7F0A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F7F26;  // 002F7F0F jnz 0x002F7F26
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F7F11 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F7F26;  // 002F7F1A jz 0x002F7F26
    c.edi = R32(c.eax + 0x23Cu);  // 002F7F1C mov edi, [eax+0x23C]
    if (c.edi != 0) goto loc_002F7F2E;  // 002F7F24 jnz 0x002F7F2E
loc_002F7F26:
    x87_push(c, double(F(0x83EAFCu)));  // 002F7F26 fld [0x0083EAFC]
    c.edi = Pop(c);  // 002F7F2C pop edi
    return Ret(c);  // 002F7F2D ret
loc_002F7F2E:
    c.eax = R32(c.esp + 0xCu);  // 002F7F2E mov eax, [esp+0x0C]
    c.eax = R32(c.eax);  // 002F7F32 mov eax, [eax]
    ua = c.eax;
    Push(c, c.esi);  // 002F7F36 push esi
    if (ua == 0) goto loc_002F7F53;  // 002F7F37 jz 0x002F7F53
    c.edx = c.eax + 0x6u;  // 002F7F39 lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002F7F53;  // 002F7F3E jz 0x002F7F53
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002F7F53;  // 002F7F43 jz 0x002F7F53
    CallAt(c, 0x00292FE0, 0x002F7F4A);  // 002F7F45 call 0x00292FE0
    c.esi = c.eax;  // 002F7F4A mov esi, eax
    CallAt(c, 0x002ACB00, 0x002F7F51);  // 002F7F4C call 0x002ACB00
    goto loc_002F7F55;  // 002F7F51 jmp 0x002F7F55
loc_002F7F53:
    SetLow8(c.eax, 0u);  // 002F7F53 xor al, al
loc_002F7F55:
    c.eax = (c.eax & 0xFF);  // 002F7F55 movzx eax, al
    c.ecx = c.eax;  // 002F7F58 mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 002F7F5A and ecx, 0x1F
    c.edx = 0x1u;  // 002F7F5D mov edx, 0x01
    c.esi = c.edx;  // 002F7F62 mov esi, edx
    c.esi = c.esi << (c.ecx & 31);  // 002F7F64 shl esi, cl
    c.ecx = c.eax;  // 002F7F66 mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002F7F68 sar ecx, 0x05
    if ((R32(c.edi + c.ecx * 4 + 0x3F0u) & c.esi) == 0) goto loc_002F7FEA;  // 002F7F72 jz 0x002F7FEA
    c.ecx = R32(0x95F4D8u);  // 002F7F74 mov ecx, [0x0095F4D8]
    c.eax = R32(c.ecx + c.eax * 4);  // 002F7F7A mov eax, [ecx+eax*4]
    c.ecx = R32(c.eax + 0x6ECu);  // 002F7F7D mov ecx, [eax+0x6EC]
    if (c.ecx == 0) goto loc_002F7FBF;  // 002F7F85 jz 0x002F7FBF
    c.ecx = R32(c.eax + 0x5A0u);  // 002F7F87 mov ecx, [eax+0x5A0]
    if (int32_t(R32(c.ecx * 4 + 0x935338u)) < int32_t(c.edx)) goto loc_002F7FEA;  // 002F7F94 jl 0x002F7FEA
    if (int32_t(R32(c.edi + c.ecx * 4 + 0x280u)) >= int32_t(c.edx)) goto loc_002F7FA8;  // 002F7F9D jnl 0x002F7FA8
loc_002F7F9F:
    x87_push(c, double(F(0x83EAFCu)));  // 002F7F9F fld [0x0083EAFC]
    c.esi = Pop(c);  // 002F7FA5 pop esi
    c.edi = Pop(c);  // 002F7FA6 pop edi
    return Ret(c);  // 002F7FA7 ret
loc_002F7FA8:
    c.eax = R32(c.eax + 0x5A0u);  // 002F7FA8 mov eax, [eax+0x5A0]
    { uint32_t ea = (uint32_t)(c.edi + c.eax * 4u + 0x280u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002F7FAE fild [edi+eax*4+0x280]
    c.esi = Pop(c);  // 002F7FB5 pop esi
    c.edi = Pop(c);  // 002F7FB6 pop edi
    { uint32_t ea = (uint32_t)(c.eax * 4u + 0x935338u); double s = (double)(int32_t)kernel::G<uint32_t>(ea); double d = ST_a1_r27(c, 0); ST_a1_r27(c, 0) = x87_prec(c, (d / s)); }  // 002F7FB7 fidiv [eax*4+0x935338]
    return Ret(c);  // 002F7FBE ret
loc_002F7FBF:
    c.ecx = R32(c.eax + 0x598u);  // 002F7FBF mov ecx, [eax+0x598]
    if (int32_t(R32(c.ecx * 4 + 0x929818u)) < int32_t(c.edx)) goto loc_002F7FEA;  // 002F7FCC jl 0x002F7FEA
    if (int32_t(R32(c.edi + c.ecx * 4 + 0x110u)) < int32_t(c.edx)) goto loc_002F7F9F;  // 002F7FD5 jl 0x002F7F9F
    c.eax = c.ecx;  // 002F7FD7 mov eax, ecx
    { uint32_t ea = (uint32_t)(c.edi + c.eax * 4u + 0x110u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002F7FD9 fild [edi+eax*4+0x110]
    c.esi = Pop(c);  // 002F7FE0 pop esi
    c.edi = Pop(c);  // 002F7FE1 pop edi
    { uint32_t ea = (uint32_t)(c.eax * 4u + 0x929818u); double s = (double)(int32_t)kernel::G<uint32_t>(ea); double d = ST_a1_r27(c, 0); ST_a1_r27(c, 0) = x87_prec(c, (d / s)); }  // 002F7FE2 fidiv [eax*4+0x929818]
    return Ret(c);  // 002F7FE9 ret
loc_002F7FEA:
    x87_push(c, double(F(0x83EB20u)));  // 002F7FEA fld [0x0083EB20]
    c.esi = Pop(c);  // 002F7FF0 pop esi
    c.edi = Pop(c);  // 002F7FF1 pop edi
    return Ret(c);  // 002F7FF2 ret
}

// ScrField_SetTeam (002F9590): script field setter: the team axis, allies or neutral, or an error
void ScrField_SetTeam(X86Context& c) {
    Push(c, c.esi);  // 002F9590 push esi
    c.esi = R32(c.esp + 0x10u);  // 002F9591 mov esi, [esp+0x10]
    c.eax = R32(c.esi);  // 002F9595 mov eax, [esi]
    if (c.eax != 0) {  // 002F9599 jz 0x002F95A0
        c.eax = c.eax + 0x6u;  // 002F959B add eax, 0x06
        goto loc_002F95A2;  // 002F959E jmp 0x002F95A2
    }
    c.eax = 0u;  // 002F95A0 xor eax, eax
loc_002F95A2:
    Push(c, 0x83208Cu);  // 002F95A2 push 0x83208C
    Push(c, c.eax);  // 002F95A7 push eax
    CallAt(c, 0x001F1443, 0x002F95AD);  // 002F95A8 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F95AD add esp, 0x08
    if (c.eax == 0) {  // 002F95B2 jnz 0x002F95CD
        c.eax = R32(c.esp + 0x8u);  // 002F95B4 mov eax, [esp+0x08]
        c.edx = R32(c.eax + 0x4u);  // 002F95B8 mov edx, [eax+0x04]
        c.ecx = 0x1u;  // 002F95BB mov ecx, 0x01
        if (c.edx == c.ecx) goto loc_002F965E;  // 002F95C2 jz 0x002F965E
        W32(c.eax + 0x4u, c.ecx);  // 002F95C8 mov [eax+0x04], ecx
        c.esi = Pop(c);  // 002F95CB pop esi
        return Ret(c);  // 002F95CC ret
    }
    c.eax = R32(c.esi);  // 002F95CD mov eax, [esi]
    if (c.eax != 0) {  // 002F95D1 jz 0x002F95D8
        c.eax = c.eax + 0x6u;  // 002F95D3 add eax, 0x06
        goto loc_002F95DA;  // 002F95D6 jmp 0x002F95DA
    }
    c.eax = 0u;  // 002F95D8 xor eax, eax
loc_002F95DA:
    Push(c, 0x832084u);  // 002F95DA push 0x832084
    Push(c, c.eax);  // 002F95DF push eax
    CallAt(c, 0x001F1443, 0x002F95E5);  // 002F95E0 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F95E5 add esp, 0x08
    if (c.eax == 0) {  // 002F95EA jnz 0x002F9601
        c.eax = R32(c.esp + 0x8u);  // 002F95EC mov eax, [esp+0x08]
        c.edx = R32(c.eax + 0x4u);  // 002F95F0 mov edx, [eax+0x04]
        c.ecx = 0x2u;  // 002F95F3 mov ecx, 0x02
        if (c.edx == c.ecx) goto loc_002F965E;  // 002F95FA jz 0x002F965E
        W32(c.eax + 0x4u, c.ecx);  // 002F95FC mov [eax+0x04], ecx
        c.esi = Pop(c);  // 002F95FF pop esi
        return Ret(c);  // 002F9600 ret
    }
    c.eax = R32(c.esi);  // 002F9601 mov eax, [esi]
    if (c.eax != 0) {  // 002F9605 jz 0x002F960C
        c.eax = c.eax + 0x6u;  // 002F9607 add eax, 0x06
        goto loc_002F960E;  // 002F960A jmp 0x002F960E
    }
    c.eax = 0u;  // 002F960C xor eax, eax
loc_002F960E:
    Push(c, 0x831F14u);  // 002F960E push 0x831F14
    Push(c, c.eax);  // 002F9613 push eax
    CallAt(c, 0x001F1443, 0x002F9619);  // 002F9614 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F9619 add esp, 0x08
    if (c.eax == 0) {  // 002F961E jnz 0x002F9635
        c.eax = R32(c.esp + 0x8u);  // 002F9620 mov eax, [esp+0x08]
        c.edx = R32(c.eax + 0x4u);  // 002F9624 mov edx, [eax+0x04]
        c.ecx = 0x3u;  // 002F9627 mov ecx, 0x03
        if (c.edx == c.ecx) goto loc_002F965E;  // 002F962E jz 0x002F965E
        W32(c.eax + 0x4u, c.ecx);  // 002F9630 mov [eax+0x04], ecx
        c.esi = Pop(c);  // 002F9633 pop esi
        return Ret(c);  // 002F9634 ret
    }
    c.eax = R32(c.esi);  // 002F9635 mov eax, [esi]
    if (c.eax != 0) {  // 002F9639 jz 0x002F964E
        c.eax = c.eax + 0x6u;  // 002F963B add eax, 0x06
        Push(c, c.eax);  // 002F963E push eax
        Push(c, 0x831EA4u);  // 002F963F push 0x831EA4
        CallAt(c, 0x002A93D0, 0x002F9649);  // 002F9644 call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 002F9649 add esp, 0x08
        c.esi = Pop(c);  // 002F964C pop esi
        return Ret(c);  // 002F964D ret
    }
    c.eax = 0u;  // 002F964E xor eax, eax
    Push(c, c.eax);  // 002F9650 push eax
    Push(c, 0x831EA4u);  // 002F9651 push 0x831EA4
    CallAt(c, 0x002A93D0, 0x002F965B);  // 002F9656 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002F965B add esp, 0x08
loc_002F965E:
    c.esi = Pop(c);  // 002F965E pop esi
    return Ret(c);  // 002F965F ret
}

// Scr_SetSpawnerTeam (002F9900): sets a spawner's (type 0xc) team axis, allies or neutral, or an error
void Scr_SetSpawnerTeam(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9900 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9904 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9906 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9961;  // 002F9910 jnl 0x002F9961
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9912 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9919 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9961;  // 002F991E jnz 0x002F9961
    Push(c, c.edi);  // 002F9920 push edi
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 002F9921 mov edi, [eax*8+0x97A968]
    if (c.edi == 0) goto loc_002F9960;  // 002F992A jz 0x002F9960
    if (uint32_t(R8(c.edi)) != 0xCu) goto loc_002F9960;  // 002F992F jnz 0x002F9960
    Push(c, c.esi);  // 002F9931 push esi
    c.esi = R32(c.esp + 0x10u);  // 002F9932 mov esi, [esp+0x10]
    c.eax = R32(c.esi);  // 002F9936 mov eax, [esi]
    if (c.eax != 0) {  // 002F993A jz 0x002F9941
        c.eax = c.eax + 0x6u;  // 002F993C add eax, 0x06
        goto loc_002F9943;  // 002F993F jmp 0x002F9943
    }
    c.eax = 0u;  // 002F9941 xor eax, eax
loc_002F9943:
    Push(c, 0x83208Cu);  // 002F9943 push 0x83208C
    Push(c, c.eax);  // 002F9948 push eax
    CallAt(c, 0x001F1443, 0x002F994E);  // 002F9949 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F994E add esp, 0x08
    if (c.eax != 0) goto loc_002F9962;  // 002F9953 jnz 0x002F9962
    W32(c.edi + 0x3B4u, 0x1u);  // 002F9955 mov dword ptr [edi+0x3B4], 0x01
    c.esi = Pop(c);  // 002F995F pop esi
loc_002F9960:
    c.edi = Pop(c);  // 002F9960 pop edi
loc_002F9961:
    return Ret(c);  // 002F9961 ret
loc_002F9962:
    c.eax = R32(c.esi);  // 002F9962 mov eax, [esi]
    if (c.eax != 0) {  // 002F9966 jz 0x002F996D
        c.eax = c.eax + 0x6u;  // 002F9968 add eax, 0x06
        goto loc_002F996F;  // 002F996B jmp 0x002F996F
    }
    c.eax = 0u;  // 002F996D xor eax, eax
loc_002F996F:
    Push(c, 0x832084u);  // 002F996F push 0x832084
    Push(c, c.eax);  // 002F9974 push eax
    CallAt(c, 0x001F1443, 0x002F997A);  // 002F9975 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F997A add esp, 0x08
    if (c.eax == 0) {  // 002F997F jnz 0x002F998E
        c.esi = Pop(c);  // 002F9981 pop esi
        W32(c.edi + 0x3B4u, 0x2u);  // 002F9982 mov dword ptr [edi+0x3B4], 0x02
        c.edi = Pop(c);  // 002F998C pop edi
        return Ret(c);  // 002F998D ret
    }
    c.eax = R32(c.esi);  // 002F998E mov eax, [esi]
    if (c.eax != 0) {  // 002F9992 jz 0x002F9999
        c.eax = c.eax + 0x6u;  // 002F9994 add eax, 0x06
        goto loc_002F999B;  // 002F9997 jmp 0x002F999B
    }
    c.eax = 0u;  // 002F9999 xor eax, eax
loc_002F999B:
    Push(c, 0x831F14u);  // 002F999B push 0x831F14
    Push(c, c.eax);  // 002F99A0 push eax
    CallAt(c, 0x001F1443, 0x002F99A6);  // 002F99A1 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F99A6 add esp, 0x08
    if (c.eax == 0) {  // 002F99AB jnz 0x002F99BA
        c.esi = Pop(c);  // 002F99AD pop esi
        W32(c.edi + 0x3B4u, 0x3u);  // 002F99AE mov dword ptr [edi+0x3B4], 0x03
        c.edi = Pop(c);  // 002F99B8 pop edi
        return Ret(c);  // 002F99B9 ret
    }
    c.eax = R32(c.esi);  // 002F99BA mov eax, [esi]
    c.esi = Pop(c);  // 002F99BC pop esi
    c.edi = Pop(c);  // 002F99BD pop edi
    W32(c.esp + 0x8u, c.eax);  // 002F99BE mov [esp+0x08], eax
    W32(c.esp + 0x4u, 0x831EDCu);  // 002F99C2 mov dword ptr [esp+0x04], 0x831EDC
    return Jump(c, 0x002A93D0);  // 002F99CA jmp 0x002A93D0
}

// Scr_SetHintString (002F9EF0): sets a trigger's hint type by name (HINT_INHERIT or one of the table), or an error
void Scr_SetHintString(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F9EF0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9EF4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9EF6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9FE0;  // 002F9F00 jnl 0x002F9FE0
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9F06 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9F0D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9FE0;  // 002F9F12 jnz 0x002F9FE0
    Push(c, c.edi);  // 002F9F18 push edi
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 002F9F19 mov edi, [eax*8+0x97A968]
    if (c.edi == 0) goto loc_002F9FDF;  // 002F9F22 jz 0x002F9FDF
    c.eax = R32(c.edi + 0x260u);  // 002F9F28 mov eax, [edi+0x260]
    ua = c.eax; ub = R32(0x97A81Cu);
    Push(c, c.ebx);  // 002F9F34 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 002F9F35 mov ebx, [esp+0x10]
    if (ua != ub) goto loc_002F9F68;  // 002F9F39 jnz 0x002F9F68
    c.eax = R32(c.ebx);  // 002F9F3B mov eax, [ebx]
    if (c.eax != 0) {  // 002F9F3F jz 0x002F9F46
        c.edx = c.eax + 0x6u;  // 002F9F41 lea edx, [eax+0x06]
        goto loc_002F9F48;  // 002F9F44 jmp 0x002F9F48
    }
    c.edx = 0u;  // 002F9F46 xor edx, edx
loc_002F9F48:
    c.eax = 0x1869Fu;  // 002F9F48 mov eax, 0x1869F
    c.ecx = 0x832040u;  // 002F9F4D mov ecx, 0x832040
    CallAt(c, 0x002B0050, 0x002F9F57);  // 002F9F52 call 0x002B0050
    if (c.eax != 0) goto loc_002F9F68;  // 002F9F59 jnz 0x002F9F68
    c.ebx = Pop(c);  // 002F9F5B pop ebx
    W32(c.edi + 0xC0u, 0xFFFFFFFFu);  // 002F9F5C mov dword ptr [edi+0xC0], 0xFFFFFFFF
    c.edi = Pop(c);  // 002F9F66 pop edi
    return Ret(c);  // 002F9F67 ret
loc_002F9F68:
    Push(c, c.esi);  // 002F9F68 push esi
    c.esi = 0x1u;  // 002F9F69 mov esi, 0x01
    c.edi = c.edi;  // 002F9F6E mov edi, edi
loc_002F9F70:
    c.ecx = R32(c.esi * 4 + 0x8DAE44u);  // 002F9F70 mov ecx, [esi*4+0x8DAE44]
    if (c.ecx == 0) goto loc_002F9F9F;  // 002F9F79 jz 0x002F9F9F
    c.eax = R32(c.ebx);  // 002F9F7B mov eax, [ebx]
    if (c.eax != 0) {  // 002F9F7F jz 0x002F9F86
        c.edx = c.eax + 0x6u;  // 002F9F81 lea edx, [eax+0x06]
        goto loc_002F9F88;  // 002F9F84 jmp 0x002F9F88
    }
    c.edx = 0u;  // 002F9F86 xor edx, edx
loc_002F9F88:
    c.eax = 0x1869Fu;  // 002F9F88 mov eax, 0x1869F
    CallAt(c, 0x002B0050, 0x002F9F92);  // 002F9F8D call 0x002B0050
    if (c.eax == 0) goto loc_002F9FD7;  // 002F9F94 jz 0x002F9FD7
    c.esi = c.esi + 1u;  // 002F9F96 inc esi
    if (int32_t(c.esi) < int32_t(0x10Cu)) goto loc_002F9F70;  // 002F9F9D jl 0x002F9F70
loc_002F9F9F:
    c.eax = 0x8DAE4Cu;  // 002F9F9F mov eax, 0x8DAE4C
loc_002F9FA4:
    c.ecx = R32(c.eax - 0x4u);  // 002F9FA4 mov ecx, [eax-0x04]
    if (c.ecx == 0) goto loc_002F9FC1;  // 002F9FA9 jz 0x002F9FC1
    if (R32(c.eax) == 0x0u) goto loc_002F9FC1;  // 002F9FAE jz 0x002F9FC1
    c.ecx = R32(c.eax + 0x4u);  // 002F9FB0 mov ecx, [eax+0x04]
    if (c.ecx == 0) goto loc_002F9FC1;  // 002F9FB5 jz 0x002F9FC1
    c.eax = c.eax + 0xCu;  // 002F9FB7 add eax, 0x0C
    if (int32_t(c.eax) < int32_t(0x8DB278u)) goto loc_002F9FA4;  // 002F9FBF jl 0x002F9FA4
loc_002F9FC1:
    c.ecx = R32(c.ebx);  // 002F9FC1 mov ecx, [ebx]
    c.esi = Pop(c);  // 002F9FC3 pop esi
    c.ebx = Pop(c);  // 002F9FC4 pop ebx
    c.edi = Pop(c);  // 002F9FC5 pop edi
    W32(c.esp + 0x8u, c.ecx);  // 002F9FC6 mov [esp+0x08], ecx
    W32(c.esp + 0x4u, 0x831FF8u);  // 002F9FCA mov dword ptr [esp+0x04], 0x831FF8
    return Jump(c, 0x002A93D0);  // 002F9FD2 jmp 0x002A93D0
loc_002F9FD7:
    W32(c.edi + 0xC0u, c.esi);  // 002F9FD7 mov [edi+0xC0], esi
    c.esi = Pop(c);  // 002F9FDD pop esi
    c.ebx = Pop(c);  // 002F9FDE pop ebx
loc_002F9FDF:
    c.edi = Pop(c);  // 002F9FDF pop edi
loc_002F9FE0:
    return Ret(c);  // 002F9FE0 ret
}

// Scr_GetTurretOwner (002F9FF0): the entity number of a turret's owner, or an error when the entity is not a turret
void Scr_GetTurretOwner(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9FF0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9FF4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9FF6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA053;  // 002FA000 jnl 0x002FA053
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA002 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA009 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA053;  // 002FA00E jnz 0x002FA053
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA010 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA053;  // 002FA019 jz 0x002FA053
    c.ecx = R32(c.eax + 0x24Cu);  // 002FA01B mov ecx, [eax+0x24C]
    if (c.ecx != 0) goto loc_002FA056;  // 002FA023 jnz 0x002FA056
    c.eax = R32(c.eax + 0x25Cu);  // 002FA025 mov eax, [eax+0x25C]
    if (c.eax != 0) {  // 002FA02D jz 0x002FA043
        c.eax = c.eax + 0x6u;  // 002FA02F add eax, 0x06
        Push(c, c.eax);  // 002FA032 push eax
        Push(c, 0x832094u);  // 002FA033 push 0x832094
        CallAt(c, 0x002A93D0, 0x002FA03D);  // 002FA038 call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 002FA03D add esp, 0x08
        c.eax = 0u;  // 002FA040 xor eax, eax
        return Ret(c);  // 002FA042 ret
    }
    c.eax = 0u;  // 002FA043 xor eax, eax
    Push(c, c.eax);  // 002FA045 push eax
    Push(c, 0x832094u);  // 002FA046 push 0x832094
    CallAt(c, 0x002A93D0, 0x002FA050);  // 002FA04B call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002FA050 add esp, 0x08
loc_002FA053:
    c.eax = 0u;  // 002FA053 xor eax, eax
    return Ret(c);  // 002FA055 ret
loc_002FA056:
    c.eax = R32(c.ecx + 0xCu);  // 002FA056 mov eax, [ecx+0x0C]
    if (c.eax == 0) goto loc_002FA053;  // 002FA05B jz 0x002FA053
    if ((uint32_t(R8(c.ecx + 0x2u)) & 0x40u) == 0) goto loc_002FA053;  // 002FA061 jz 0x002FA053
    c.eax = R32(c.eax + 0x224u);  // 002FA063 mov eax, [eax+0x224]
    return Ret(c);  // 002FA069 ret
}

// Scr_GetTurretTarget (002FA500): the turret's target (+0x1a0) when it has one, or an error when the entity is not a turret
void Scr_GetTurretTarget(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA500 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA504 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA506 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA563;  // 002FA510 jnl 0x002FA563
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA512 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA519 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA563;  // 002FA51E jnz 0x002FA563
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA520 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA563;  // 002FA529 jz 0x002FA563
    c.ecx = R32(c.eax + 0x24Cu);  // 002FA52B mov ecx, [eax+0x24C]
    if (c.ecx != 0) goto loc_002FA566;  // 002FA533 jnz 0x002FA566
    c.eax = R32(c.eax + 0x25Cu);  // 002FA535 mov eax, [eax+0x25C]
    if (c.eax != 0) {  // 002FA53D jz 0x002FA553
        c.eax = c.eax + 0x6u;  // 002FA53F add eax, 0x06
        Push(c, c.eax);  // 002FA542 push eax
        Push(c, 0x832094u);  // 002FA543 push 0x832094
        CallAt(c, 0x002A93D0, 0x002FA54D);  // 002FA548 call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 002FA54D add esp, 0x08
        c.eax = 0u;  // 002FA550 xor eax, eax
        return Ret(c);  // 002FA552 ret
    }
    c.eax = 0u;  // 002FA553 xor eax, eax
    Push(c, c.eax);  // 002FA555 push eax
    Push(c, 0x832094u);  // 002FA556 push 0x832094
    CallAt(c, 0x002A93D0, 0x002FA560);  // 002FA55B call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002FA560 add esp, 0x08
loc_002FA563:
    c.eax = 0u;  // 002FA563 xor eax, eax
    return Ret(c);  // 002FA565 ret
loc_002FA566:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x297u)));  // 002FA566 mov cl, byte ptr [eax+0x297]
    if ((c.ecx & 0xFF) == 0) goto loc_002FA563;  // 002FA56E jz 0x002FA563
    c.eax = R32(c.eax + 0x1A0u);  // 002FA570 mov eax, [eax+0x1A0]
    return Ret(c);  // 002FA576 ret
}

// Scr_GiveWeaponAndAmmo (002FCCE0): gives a client a weapon by name and its ammo, noting whether it had it
void Scr_GiveWeaponAndAmmo(X86Context& c) {
    bool cf = false;  // the carry neg leaves for sbb
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002FCCE0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FCCE4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FCCE6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FCD93;  // 002FCCF0 jnl 0x002FCD93
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FCCF6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FCCFD shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FCD93;  // 002FCD02 jnz 0x002FCD93
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FCD08 mov eax, [eax*8+0x97A968]
    ua = c.eax;
    W32(c.esp + 0x4u, c.eax);  // 002FCD11 mov [esp+0x04], eax
    if (ua == 0) goto loc_002FCD93;  // 002FCD15 jz 0x002FCD93
    Push(c, c.ebp);  // 002FCD17 push ebp
    c.ebp = R32(c.eax + 0x23Cu);  // 002FCD18 mov ebp, [eax+0x23C]
    if (c.ebp == 0) goto loc_002FCD92;  // 002FCD20 jz 0x002FCD92
    c.eax = R32(c.esp + 0xCu);  // 002FCD22 mov eax, [esp+0x0C]
    c.eax = R32(c.eax);  // 002FCD26 mov eax, [eax]
    ua = c.eax;
    Push(c, c.ebx);  // 002FCD2A push ebx
    Push(c, c.esi);  // 002FCD2B push esi
    Push(c, c.edi);  // 002FCD2C push edi
    if (ua == 0) goto loc_002FCD49;  // 002FCD2D jz 0x002FCD49
    c.edx = c.eax + 0x6u;  // 002FCD2F lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002FCD49;  // 002FCD34 jz 0x002FCD49
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002FCD49;  // 002FCD39 jz 0x002FCD49
    CallAt(c, 0x00292FE0, 0x002FCD40);  // 002FCD3B call 0x00292FE0
    c.esi = c.eax;  // 002FCD40 mov esi, eax
    CallAt(c, 0x002ACB00, 0x002FCD47);  // 002FCD42 call 0x002ACB00
    goto loc_002FCD4B;  // 002FCD47 jmp 0x002FCD4B
loc_002FCD49:
    SetLow8(c.eax, 0u);  // 002FCD49 xor al, al
loc_002FCD4B:
    c.ebx = (c.eax & 0xFF);  // 002FCD4B movzx ebx, al
    c.ecx = c.ebx;  // 002FCD4E mov ecx, ebx
    c.ecx = c.ecx & 0x1Fu;  // 002FCD50 and ecx, 0x1F
    c.edi = 0x1u;  // 002FCD53 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 002FCD58 shl edi, cl
    c.ecx = c.ebx;  // 002FCD5A mov ecx, ebx
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002FCD5C sar ecx, 0x05
    c.edi = c.edi & R32(c.ebp + c.ecx * 4 + 0x3F0u);  // 002FCD5F and edi, [ebp+ecx*4+0x3F0]
    cf = c.edi != 0;
    c.edi = 0u - c.edi;  // 002FCD66 neg edi
    c.edi = cf ? 0xFFFFFFFFu : 0u;  // 002FCD68 sbb edi, edi
    c.eax = c.ebx;  // 002FCD6A mov eax, ebx
    c.esi = c.ebp;  // 002FCD6C mov esi, ebp
    c.edi = 0u - c.edi;  // 002FCD6E neg edi
    CallAt(c, 0x002B5690, 0x002FCD75);  // 002FCD70 call 0x002B5690
    c.eax = R32(c.esp + 0x1Cu);  // 002FCD75 mov eax, [esp+0x1C]
    c.edx = 0u;  // 002FCD79 xor edx, edx
    SetLow8(c.edx, (c.edi == 0) ? 1u : 0u);  // 002FCD7D setz dl
    Push(c, c.edx);  // 002FCD80 push edx
    Push(c, c.eax);  // 002FCD81 push eax
    c.eax = R32(c.esp + 0x1Cu);  // 002FCD82 mov eax, [esp+0x1C]
    Push(c, c.ebx);  // 002FCD86 push ebx
    CallAt(c, 0x0024E7A0, 0x002FCD8C);  // 002FCD87 call 0x0024E7A0
    c.esp = c.esp + 0xCu;  // 002FCD8C add esp, 0x0C
    c.edi = Pop(c);  // 002FCD8F pop edi
    c.esi = Pop(c);  // 002FCD90 pop esi
    c.ebx = Pop(c);  // 002FCD91 pop ebx
loc_002FCD92:
    c.ebp = Pop(c);  // 002FCD92 pop ebp
loc_002FCD93:
    return Ret(c);  // 002FCD93 ret
}

// Scr_WaitFloat (002FDDB0): queues a float wait on the running script thread and yields
void Scr_WaitFloat(X86Context& c) {
    c.ecx = R32(0x95F494u);  // 002FDDB0 mov ecx, [0x0095F494]
    Push(c, 0x0u);  // 002FDDB6 push 0x00
    Push(c, 0x18u);  // 002FDDB8 push 0x18
    CallAt(c, 0x00044850, 0x002FDDBF);  // 002FDDBA call 0x00044850
    if (c.eax != 0) {  // 002FDDC1 jz 0x002FDDF1
        LoadSS(c, 0, R32(c.esp + 0x4u));  // 002FDDC3 movss xmm0, dword ptr [esp+0x04]
        W32(c.eax + 0x4u, 0x0u);  // 002FDDC9 mov dword ptr [eax+0x04], 0x00
        W32(c.eax + 0x8u, 0x0u);  // 002FDDD0 mov dword ptr [eax+0x08], 0x00
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 002FDDD7 mov byte ptr [eax+0x0C], 0x00
        W32(c.eax + 0x10u, 0x2u);  // 002FDDDB mov dword ptr [eax+0x10], 0x02
        W32(c.eax, 0x831824u);  // 002FDDE2 mov dword ptr [eax], 0x831824
        W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 002FDDE8 movss [eax+0x14], xmm0
        c.edx = c.eax;  // 002FDDED mov edx, eax
        goto loc_002FDDF3;  // 002FDDEF jmp 0x002FDDF3
    }
    c.edx = 0u;  // 002FDDF1 xor edx, edx
loc_002FDDF3:
    c.ecx = R32(0x8DDA2Cu);  // 002FDDF3 mov ecx, [0x008DDA2C]
    c.eax = c.ecx + 0x10u;  // 002FDDF9 lea eax, [ecx+0x10]
    Push(c, c.esi);  // 002FDDFC push esi
    c.esi = R32(c.eax);  // 002FDDFD mov esi, [eax]
    c.esi = c.esi | 0x2u;  // 002FDDFF or esi, 0x02
    W32(c.eax, c.esi);  // 002FDE02 mov [eax], esi
    c.esi = c.esi | 0x10u;  // 002FDE04 or esi, 0x10
    W32(c.eax, c.esi);  // 002FDE07 mov [eax], esi
    c.esi = c.esi | 0x200u;  // 002FDE09 or esi, 0x200
    W32(c.eax, c.esi);  // 002FDE0F mov [eax], esi
    c.eax = c.edx + 0x4u;  // 002FDE11 lea eax, [edx+0x04]
    c.edx = c.ecx + 0x20u;  // 002FDE14 lea edx, [ecx+0x20]
    W32(c.eax, c.edx);  // 002FDE17 mov [eax], edx
    c.edx = R32(c.ecx + 0x24u);  // 002FDE19 mov edx, [ecx+0x24]
    W32(c.eax + 0x4u, c.edx);  // 002FDE1C mov [eax+0x04], edx
    W32(c.edx, c.eax);  // 002FDE1F mov [edx], eax
    c.edx = R32(c.ecx + 0x18u);  // 002FDE21 mov edx, [ecx+0x18]
    c.edx = c.edx + 1u;  // 002FDE24 inc edx
    W32(c.ecx + 0x24u, c.eax);  // 002FDE25 mov [ecx+0x24], eax
    W32(c.ecx + 0x18u, c.edx);  // 002FDE28 mov [ecx+0x18], edx
    c.esi = Pop(c);  // 002FDE2B pop esi
    W32(c.esp + 0x4u, 0x92709Cu);  // 002FDE2C mov dword ptr [esp+0x04], 0x92709C
    return Jump(c, 0x002F5660);  // 002FDE34 jmp 0x002F5660
}

// Scr_WaitInt (002FDE40): queues an int wait on the running script thread and yields
void Scr_WaitInt(X86Context& c) {
    c.ecx = R32(0x95F494u);  // 002FDE40 mov ecx, [0x0095F494]
    Push(c, 0x0u);  // 002FDE46 push 0x00
    Push(c, 0x18u);  // 002FDE48 push 0x18
    CallAt(c, 0x00044850, 0x002FDE4F);  // 002FDE4A call 0x00044850
    if (c.eax != 0) {  // 002FDE51 jz 0x002FDE7D
        c.ecx = R32(c.esp + 0x4u);  // 002FDE53 mov ecx, [esp+0x04]
        W32(c.eax + 0x4u, 0x0u);  // 002FDE57 mov dword ptr [eax+0x04], 0x00
        W32(c.eax + 0x8u, 0x0u);  // 002FDE5E mov dword ptr [eax+0x08], 0x00
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 002FDE65 mov byte ptr [eax+0x0C], 0x00
        W32(c.eax + 0x10u, 0x2u);  // 002FDE69 mov dword ptr [eax+0x10], 0x02
        W32(c.eax, 0x831808u);  // 002FDE70 mov dword ptr [eax], 0x831808
        W32(c.eax + 0x14u, c.ecx);  // 002FDE76 mov [eax+0x14], ecx
        c.edx = c.eax;  // 002FDE79 mov edx, eax
        goto loc_002FDE7F;  // 002FDE7B jmp 0x002FDE7F
    }
    c.edx = 0u;  // 002FDE7D xor edx, edx
loc_002FDE7F:
    c.ecx = R32(0x8DDA2Cu);  // 002FDE7F mov ecx, [0x008DDA2C]
    c.eax = c.ecx + 0x10u;  // 002FDE85 lea eax, [ecx+0x10]
    Push(c, c.esi);  // 002FDE88 push esi
    c.esi = R32(c.eax);  // 002FDE89 mov esi, [eax]
    c.esi = c.esi | 0x2u;  // 002FDE8B or esi, 0x02
    W32(c.eax, c.esi);  // 002FDE8E mov [eax], esi
    c.esi = c.esi | 0x10u;  // 002FDE90 or esi, 0x10
    W32(c.eax, c.esi);  // 002FDE93 mov [eax], esi
    c.esi = c.esi | 0x200u;  // 002FDE95 or esi, 0x200
    W32(c.eax, c.esi);  // 002FDE9B mov [eax], esi
    c.eax = c.edx + 0x4u;  // 002FDE9D lea eax, [edx+0x04]
    c.edx = c.ecx + 0x20u;  // 002FDEA0 lea edx, [ecx+0x20]
    W32(c.eax, c.edx);  // 002FDEA3 mov [eax], edx
    c.edx = R32(c.ecx + 0x24u);  // 002FDEA5 mov edx, [ecx+0x24]
    W32(c.eax + 0x4u, c.edx);  // 002FDEA8 mov [eax+0x04], edx
    W32(c.edx, c.eax);  // 002FDEAB mov [edx], eax
    c.edx = R32(c.ecx + 0x18u);  // 002FDEAD mov edx, [ecx+0x18]
    c.edx = c.edx + 1u;  // 002FDEB0 inc edx
    W32(c.ecx + 0x24u, c.eax);  // 002FDEB1 mov [ecx+0x24], eax
    W32(c.ecx + 0x18u, c.edx);  // 002FDEB4 mov [ecx+0x18], edx
    c.esi = Pop(c);  // 002FDEB7 pop esi
    W32(c.esp + 0x4u, 0x92709Cu);  // 002FDEB8 mov dword ptr [esp+0x04], 0x92709C
    return Jump(c, 0x002F5660);  // 002FDEC0 jmp 0x002F5660
}

// Scr_SetObjectiveState (002FE5E0): sets an objective's state configstring
void Scr_SetObjectiveState(X86Context& c) {
    c.esp = c.esp - 0x108u;  // 002FE5E0 sub esp, 0x108
    Push(c, c.ebp);  // 002FE5E6 push ebp
    Push(c, 0x0u);  // 002FE5E7 push 0x00
    c.ecx = c.esp + 0x8u;  // 002FE5E9 lea ecx, [esp+0x08]
    CallAt(c, 0x0011D5D0, 0x002FE5F2);  // 002FE5ED call 0x0011D5D0
    c.ebp = R32(c.esp + 0x110u);  // 002FE5F2 mov ebp, [esp+0x110]
    if (int32_t(c.ebp) < 0) goto loc_002FE6C1;  // 002FE5FB jl 0x002FE6C1
    if (int32_t(c.ebp) >= int32_t(0x10u)) goto loc_002FE6C1;  // 002FE604 jnl 0x002FE6C1
    Push(c, c.ebx);  // 002FE60A push ebx
    c.ebx = c.ebp + 0x10u;  // 002FE60B lea ebx, [ebp+0x10]
    if (int32_t(c.ebx) >= 0) {  // 002FE610 jl 0x002FE61A
        if (int32_t(c.ebx) < int32_t(0x400u)) goto loc_002FE62A;  // 002FE618 jl 0x002FE62A
    }
    Push(c, c.ebx);  // 002FE61A push ebx
    Push(c, 0x832D34u);  // 002FE61B push 0x832D34
    Push(c, 0x1u);  // 002FE620 push 0x01
    CallAt(c, 0x002938F0, 0x002FE627);  // 002FE622 call 0x002938F0
    c.esp = c.esp + 0xCu;  // 002FE627 add esp, 0x0C
loc_002FE62A:
    c.eax = R32(c.ebx * 4 + 0x964CE0u);  // 002FE62A mov eax, [ebx*4+0x964CE0]
    if (c.eax != 0) {  // 002FE633 jz 0x002FE63A
        c.eax = c.eax + 0x6u;  // 002FE635 add eax, 0x06
        goto loc_002FE63C;  // 002FE638 jmp 0x002FE63C
    }
    c.eax = 0u;  // 002FE63A xor eax, eax
loc_002FE63C:
    Push(c, c.esi);  // 002FE63C push esi
    Push(c, c.edi);  // 002FE63D push edi
    Push(c, 0xFFu);  // 002FE63E push 0xFF
    Push(c, c.eax);  // 002FE643 push eax
    c.eax = c.esp + 0x20u;  // 002FE644 lea eax, [esp+0x20]
    Push(c, c.eax);  // 002FE648 push eax
    CallAt(c, 0x001EED80, 0x002FE64E);  // 002FE649 call 0x001EED80
    c.ecx = R32(c.esp + 0x12Cu);  // 002FE64E mov ecx, [esp+0x12C]
    c.esp = c.esp + 0xCu;  // 002FE655 add esp, 0x0C
    Push(c, c.ecx);  // 002FE658 push ecx
    c.ecx = c.esp + 0x14u;  // 002FE659 lea ecx, [esp+0x14]
    W8(c.esp + 0x11Bu, uint8_t(0x0u));  // 002FE65D mov byte ptr [esp+0x11B], 0x00
    CallAt(c, 0x0011D600, 0x002FE66A);  // 002FE665 call 0x0011D600
    c.esi = c.esp + 0x10u;  // 002FE66A lea esi, [esp+0x10]
    c.edi = c.esp + 0x14u;  // 002FE66E lea edi, [esp+0x14]
    CallAt(c, 0x002F4A50, 0x002FE677);  // 002FE672 call 0x002F4A50
    if ((c.eax & 0xFF) != 0) {  // 002FE679 jz 0x002FE6AD
        c.edx = R32(c.esp + 0x14u);  // 002FE67B mov edx, [esp+0x14]
        Push(c, c.edx);  // 002FE67F push edx
        Push(c, 0x82DED4u);  // 002FE680 push 0x82DED4
        CallAt(c, 0x002A93D0, 0x002FE68A);  // 002FE685 call 0x002A93D0
        c.ecx = c.esp + 0x20u;  // 002FE68A lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 002FE68E push ecx
        c.ecx = 0x831B30u;  // 002FE68F mov ecx, 0x831B30
        CallAt(c, 0x002AFF40, 0x002FE699);  // 002FE694 call 0x002AFF40
        c.edx = c.esp + 0x24u;  // 002FE699 lea edx, [esp+0x24]
        Push(c, c.edx);  // 002FE69D push edx
        Push(c, c.ebx);  // 002FE69E push ebx
        CallAt(c, 0x002BFD80, 0x002FE6A4);  // 002FE69F call 0x002BFD80
        Push(c, c.ebp);  // 002FE6A4 push ebp
        CallAt(c, 0x002FC920, 0x002FE6AA);  // 002FE6A5 call 0x002FC920
        c.esp = c.esp + 0x18u;  // 002FE6AA add esp, 0x18
    }
    c.ecx = c.esp + 0x10u;  // 002FE6AD lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x002FE6B6);  // 002FE6B1 call 0x0011D640
    c.edi = Pop(c);  // 002FE6B6 pop edi
    c.esi = Pop(c);  // 002FE6B7 pop esi
    c.ebx = Pop(c);  // 002FE6B8 pop ebx
    c.ebp = Pop(c);  // 002FE6B9 pop ebp
    c.esp = c.esp + 0x108u;  // 002FE6BA add esp, 0x108
    return Ret(c);  // 002FE6C0 ret
loc_002FE6C1:
    Push(c, 0xFu);  // 002FE6C1 push 0x0F
    Push(c, c.ebp);  // 002FE6C3 push ebp
    Push(c, 0x831B38u);  // 002FE6C4 push 0x831B38
    CallAt(c, 0x002A93D0, 0x002FE6CE);  // 002FE6C9 call 0x002A93D0
    c.esp = c.esp + 0xCu;  // 002FE6CE add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 002FE6D1 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D640, 0x002FE6DA);  // 002FE6D5 call 0x0011D640
    c.ebp = Pop(c);  // 002FE6DA pop ebp
    c.esp = c.esp + 0x108u;  // 002FE6DB add esp, 0x108
    return Ret(c);  // 002FE6E1 ret
}

// Scr_SetObjectiveString (002FEC10): sets an objective's text and state configstring, refusing bad characters and long text
void Scr_SetObjectiveString(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002FEC10 mov eax, [esp+0x08]
    c.esp = c.esp - 0x108u;  // 002FEC14 sub esp, 0x108
    Push(c, c.ebx);  // 002FEC1A push ebx
    Push(c, c.eax);  // 002FEC1B push eax
    c.ecx = c.esp + 0x8u;  // 002FEC1C lea ecx, [esp+0x08]
    CallAt(c, 0x0011D5E0, 0x002FEC25);  // 002FEC20 call 0x0011D5E0
    c.ebx = R32(c.esp + 0x110u);  // 002FEC25 mov ebx, [esp+0x110]
    if (int32_t(c.ebx) < 0) goto loc_002FEE20;  // 002FEC2E jl 0x002FEE20
    if (int32_t(c.ebx) >= int32_t(0x10u)) goto loc_002FEE20;  // 002FEC37 jnl 0x002FEE20
    Push(c, c.ebp);  // 002FEC3D push ebp
    c.ebp = c.ebx + 0x10u;  // 002FEC3E lea ebp, [ebx+0x10]
    if (int32_t(c.ebp) >= 0) {  // 002FEC43 jl 0x002FEC4D
        if (int32_t(c.ebp) < int32_t(0x400u)) goto loc_002FEC5D;  // 002FEC4B jl 0x002FEC5D
    }
    Push(c, c.ebp);  // 002FEC4D push ebp
    Push(c, 0x832D34u);  // 002FEC4E push 0x832D34
    Push(c, 0x1u);  // 002FEC53 push 0x01
    CallAt(c, 0x002938F0, 0x002FEC5A);  // 002FEC55 call 0x002938F0
    c.esp = c.esp + 0xCu;  // 002FEC5A add esp, 0x0C
loc_002FEC5D:
    c.eax = R32(c.ebp * 4 + 0x964CE0u);  // 002FEC5D mov eax, [ebp*4+0x964CE0]
    if (c.eax != 0) {  // 002FEC66 jz 0x002FEC6D
        c.eax = c.eax + 0x6u;  // 002FEC68 add eax, 0x06
        goto loc_002FEC6F;  // 002FEC6B jmp 0x002FEC6F
    }
    c.eax = 0u;  // 002FEC6D xor eax, eax
loc_002FEC6F:
    Push(c, c.esi);  // 002FEC6F push esi
    Push(c, c.edi);  // 002FEC70 push edi
    Push(c, 0xFFu);  // 002FEC71 push 0xFF
    Push(c, c.eax);  // 002FEC76 push eax
    c.ecx = c.esp + 0x20u;  // 002FEC77 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 002FEC7B push ecx
    CallAt(c, 0x001EED80, 0x002FEC81);  // 002FEC7C call 0x001EED80
    c.esp = c.esp + 0xCu;  // 002FEC81 add esp, 0x0C
    c.esi = c.esp + 0x10u;  // 002FEC84 lea esi, [esp+0x10]
    c.edi = c.esp + 0x14u;  // 002FEC88 lea edi, [esp+0x14]
    W8(c.esp + 0x117u, uint8_t(0x0u));  // 002FEC8C mov byte ptr [esp+0x117], 0x00
    CallAt(c, 0x002F4A50, 0x002FEC99);  // 002FEC94 call 0x002F4A50
    if ((c.eax & 0xFF) == 0) goto loc_002FED61;  // 002FEC9B jz 0x002FED61
    c.edx = R32(c.esp + 0x14u);  // 002FECA1 mov edx, [esp+0x14]
    Push(c, c.edx);  // 002FECA5 push edx
    Push(c, 0x82DED4u);  // 002FECA6 push 0x82DED4
    CallAt(c, 0x002A93D0, 0x002FECB0);  // 002FECAB call 0x002A93D0
    c.ecx = c.esp + 0x20u;  // 002FECB0 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 002FECB4 push ecx
    c.ecx = 0x831B30u;  // 002FECB5 mov ecx, 0x831B30
    CallAt(c, 0x002AFF40, 0x002FECBF);  // 002FECBA call 0x002AFF40
    c.edi = R32(c.esp + 0x130u);  // 002FECBF mov edi, [esp+0x130]
    c.eax = R32(c.edi);  // 002FECC6 mov eax, [edi]
    c.esp = c.esp + 0xCu;  // 002FECC8 add esp, 0x0C
    if (c.eax == 0) goto loc_002FEDE2;  // 002FECCD jz 0x002FEDE2
    c.ebx = uint32_t(R16(c.eax + 0x2u));  // 002FECD3 movzx ebx, word ptr [eax+0x02]
    c.esi = 0u;  // 002FECD7 xor esi, esi
    if (int32_t(c.ebx) <= 0) goto loc_002FED44;  // 002FECDB jle 0x002FED44
    c.ecx = c.ecx;  // 002FECDD lea ecx, [ecx]
loc_002FECE0:
    c.eax = R32(c.edi);  // 002FECE0 mov eax, [edi]
    if (c.eax != 0) {  // 002FECE4 jz 0x002FECEB
        c.eax = c.eax + 0x6u;  // 002FECE6 add eax, 0x06
        goto loc_002FECED;  // 002FECE9 jmp 0x002FECED
    }
    c.eax = 0u;  // 002FECEB xor eax, eax
loc_002FECED:
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + c.esi * 1)))));  // 002FECED movsx edx, byte ptr [eax+esi*1]
    Push(c, c.edx);  // 002FECF1 push edx
    CallAt(c, 0x001EEF49, 0x002FECF7);  // 002FECF2 call 0x001EEF49
    c.esp = c.esp + 0x4u;  // 002FECF7 add esp, 0x04
    if (c.eax != 0) goto loc_002FED44;  // 002FECFC jnz 0x002FED44
    c.eax = R32(c.edi);  // 002FECFE mov eax, [edi]
    if (c.eax != 0) {  // 002FED02 jz 0x002FED09
        c.ecx = c.eax + 0x6u;  // 002FED04 lea ecx, [eax+0x06]
        goto loc_002FED0B;  // 002FED07 jmp 0x002FED0B
    }
    c.ecx = 0u;  // 002FED09 xor ecx, ecx
loc_002FED0B:
    if (uint32_t(R8(c.ecx + c.esi * 1)) == 0x14u) goto loc_002FED22;  // 002FED0F jz 0x002FED22
    if (c.eax != 0) {  // 002FED13 jz 0x002FED1A
        c.ecx = c.eax + 0x6u;  // 002FED15 lea ecx, [eax+0x06]
        goto loc_002FED1C;  // 002FED18 jmp 0x002FED1C
    }
    c.ecx = 0u;  // 002FED1A xor ecx, ecx
loc_002FED1C:
    if (uint32_t(R8(c.ecx + c.esi * 1)) != 0x15u) goto loc_002FED3F;  // 002FED20 jnz 0x002FED3F
loc_002FED22:
    if (c.eax != 0) {  // 002FED24 jz 0x002FED2B
        c.eax = c.eax + 0x6u;  // 002FED26 add eax, 0x06
        goto loc_002FED2D;  // 002FED29 jmp 0x002FED2D
    }
    c.eax = 0u;  // 002FED2B xor eax, eax
loc_002FED2D:
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + c.esi * 1)))));  // 002FED2D movsx eax, byte ptr [eax+esi*1]
    Push(c, c.eax);  // 002FED31 push eax
    Push(c, 0x831B04u);  // 002FED32 push 0x831B04
    CallAt(c, 0x002A93D0, 0x002FED3C);  // 002FED37 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002FED3C add esp, 0x08
loc_002FED3F:
    c.esi = c.esi + 1u;  // 002FED3F inc esi
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_002FECE0;  // 002FED42 jl 0x002FECE0
loc_002FED44:
    if (int32_t(c.ebx) < int32_t(0x100u)) goto loc_002FED75;  // 002FED4A jl 0x002FED75
    c.ecx = R32(c.edi);  // 002FED4C mov ecx, [edi]
    Push(c, c.ecx);  // 002FED4E push ecx
    Push(c, 0xFFu);  // 002FED4F push 0xFF
    Push(c, 0x831AD8u);  // 002FED54 push 0x831AD8
    CallAt(c, 0x002A93D0, 0x002FED5E);  // 002FED59 call 0x002A93D0
loc_002FED5E:
    c.esp = c.esp + 0xCu;  // 002FED5E add esp, 0x0C
loc_002FED61:
    c.ecx = c.esp + 0x10u;  // 002FED61 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x002FED6A);  // 002FED65 call 0x0011D640
    c.edi = Pop(c);  // 002FED6A pop edi
    c.esi = Pop(c);  // 002FED6B pop esi
    c.ebp = Pop(c);  // 002FED6C pop ebp
    c.ebx = Pop(c);  // 002FED6D pop ebx
    c.esp = c.esp + 0x108u;  // 002FED6E add esp, 0x108
    return Ret(c);  // 002FED74 ret
loc_002FED75:
    c.eax = R32(c.edi);  // 002FED75 mov eax, [edi]
    if (c.eax != 0) {  // 002FED79 jz 0x002FED80
        c.esi = c.eax + 0x6u;  // 002FED7B lea esi, [eax+0x06]
        goto loc_002FED82;  // 002FED7E jmp 0x002FED82
    }
    c.esi = 0u;  // 002FED80 xor esi, esi
loc_002FED82:
    Push(c, 0x22u);  // 002FED82 push 0x22
    Push(c, c.esi);  // 002FED84 push esi
    CallAt(c, 0x001EF5E0, 0x002FED8A);  // 002FED85 call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 002FED8A add esp, 0x08
    if (c.eax != 0) goto loc_002FEDFC;  // 002FED8F jnz 0x002FEDFC
    Push(c, 0x3Bu);  // 002FED91 push 0x3B
    Push(c, c.esi);  // 002FED93 push esi
    CallAt(c, 0x001EF5E0, 0x002FED99);  // 002FED94 call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 002FED99 add esp, 0x08
    if (c.eax != 0) goto loc_002FEDFC;  // 002FED9E jnz 0x002FEDFC
    c.eax = R32(c.edi);  // 002FEDA0 mov eax, [edi]
    if (c.eax != 0) {  // 002FEDA4 jz 0x002FEDAB
        c.eax = c.eax + 0x6u;  // 002FEDA6 add eax, 0x06
        goto loc_002FEDAD;  // 002FEDA9 jmp 0x002FEDAD
    }
    c.eax = 0u;  // 002FEDAB xor eax, eax
loc_002FEDAD:
    Push(c, 0x5Cu);  // 002FEDAD push 0x5C
    Push(c, c.eax);  // 002FEDAF push eax
    CallAt(c, 0x001EF5E0, 0x002FEDB5);  // 002FEDB0 call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 002FEDB5 add esp, 0x08
    if (c.eax != 0) goto loc_002FEDFC;  // 002FEDBA jnz 0x002FEDFC
    c.eax = R32(c.edi);  // 002FEDBC mov eax, [edi]
    if (c.eax != 0) {  // 002FEDC0 jz 0x002FEDC7
        c.eax = c.eax + 0x6u;  // 002FEDC2 add eax, 0x06
        goto loc_002FEDC9;  // 002FEDC5 jmp 0x002FEDC9
    }
    c.eax = 0u;  // 002FEDC7 xor eax, eax
loc_002FEDC9:
    c.edx = c.esp + 0x18u;  // 002FEDC9 lea edx, [esp+0x18]
    Push(c, c.edx);  // 002FEDCD push edx
    c.ecx = 0x831A78u;  // 002FEDCE mov ecx, 0x831A78
    CallAt(c, 0x002AFF40, 0x002FEDD8);  // 002FEDD3 call 0x002AFF40
    c.ebx = R32(c.esp + 0x120u);  // 002FEDD8 mov ebx, [esp+0x120]
    c.esp = c.esp + 0x4u;  // 002FEDDF add esp, 0x04
loc_002FEDE2:
    c.ecx = c.esp + 0x18u;  // 002FEDE2 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 002FEDE6 push ecx
    Push(c, c.ebp);  // 002FEDE7 push ebp
    CallAt(c, 0x002BFD80, 0x002FEDED);  // 002FEDE8 call 0x002BFD80
    Push(c, c.ebx);  // 002FEDED push ebx
    c.esi = c.esp + 0x1Cu;  // 002FEDEE lea esi, [esp+0x1C]
    CallAt(c, 0x002FC920, 0x002FEDF7);  // 002FEDF2 call 0x002FC920
    goto loc_002FED5E;  // 002FEDF7 jmp 0x002FED5E
loc_002FEDFC:
    c.eax = R32(c.edi);  // 002FEDFC mov eax, [edi]
    Push(c, c.eax);  // 002FEDFE push eax
    Push(c, 0x831A80u);  // 002FEDFF push 0x831A80
    CallAt(c, 0x002A93D0, 0x002FEE09);  // 002FEE04 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002FEE09 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 002FEE0C lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x002FEE15);  // 002FEE10 call 0x0011D640
    c.edi = Pop(c);  // 002FEE15 pop edi
    c.esi = Pop(c);  // 002FEE16 pop esi
    c.ebp = Pop(c);  // 002FEE17 pop ebp
    c.ebx = Pop(c);  // 002FEE18 pop ebx
    c.esp = c.esp + 0x108u;  // 002FEE19 add esp, 0x108
    return Ret(c);  // 002FEE1F ret
loc_002FEE20:
    Push(c, 0xFu);  // 002FEE20 push 0x0F
    Push(c, c.ebx);  // 002FEE22 push ebx
    Push(c, 0x831B38u);  // 002FEE23 push 0x831B38
    CallAt(c, 0x002A93D0, 0x002FEE2D);  // 002FEE28 call 0x002A93D0
    c.esp = c.esp + 0xCu;  // 002FEE2D add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 002FEE30 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D640, 0x002FEE39);  // 002FEE34 call 0x0011D640
    c.ebx = Pop(c);  // 002FEE39 pop ebx
    c.esp = c.esp + 0x108u;  // 002FEE3A add esp, 0x108
    return Ret(c);  // 002FEE40 ret
}

// Scr_WaitTillEvent (00300850): queues a wait on the running script thread: an entity notify, a timed or plain wait
void Scr_WaitTillEvent(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebx);  // 00300850 push ebx
    Push(c, c.esi);  // 00300851 push esi
    c.esi = R32(c.esp + 0x10u);  // 00300852 mov esi, [esp+0x10]
    c.ebx = 0u;  // 00300856 xor ebx, ebx
    ua = c.esi; ub = c.ebx;
    Push(c, c.edi);  // 0030085A push edi
    if (ua == ub) goto loc_003008E6;  // 0030085B jz 0x003008E6
    c.ecx = R32(0x95F494u);  // 00300861 mov ecx, [0x0095F494]
    Push(c, c.ebx);  // 00300867 push ebx
    Push(c, 0x1Cu);  // 00300868 push 0x1C
    CallAt(c, 0x00044850, 0x0030086F);  // 0030086A call 0x00044850
    if (c.eax != c.ebx) {  // 00300871 jz 0x00300897
        c.ecx = R32(c.esp + 0x18u);  // 00300873 mov ecx, [esp+0x18]
        W32(c.eax + 0x4u, c.ebx);  // 00300877 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.ebx);  // 0030087A mov [eax+0x08], ebx
        W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 0030087D mov byte ptr [eax+0x0C], bl
        W32(c.eax + 0x10u, 0x2u);  // 00300880 mov dword ptr [eax+0x10], 0x02
        W32(c.eax, 0x83181Cu);  // 00300887 mov dword ptr [eax], 0x83181C
        W32(c.eax + 0x14u, c.esi);  // 0030088D mov [eax+0x14], esi
        W32(c.eax + 0x18u, c.ecx);  // 00300890 mov [eax+0x18], ecx
        c.edx = c.eax;  // 00300893 mov edx, eax
        goto loc_00300899;  // 00300895 jmp 0x00300899
    }
    c.edx = 0u;  // 00300897 xor edx, edx
loc_00300899:
    c.ecx = R32(0x8DDA2Cu);  // 00300899 mov ecx, [0x008DDA2C]
    c.ebx = R32(c.ecx + 0x10u);  // 0030089F mov ebx, [ecx+0x10]
    c.eax = c.ecx + 0x10u;  // 003008A2 lea eax, [ecx+0x10]
    c.ebx = c.ebx | 0x2u;  // 003008A5 or ebx, 0x02
    W32(c.eax, c.ebx);  // 003008A8 mov [eax], ebx
    c.edi = c.ebx;  // 003008AA mov edi, ebx
    c.edi = c.edi | 0x10u;  // 003008AC or edi, 0x10
    W32(c.eax, c.edi);  // 003008AF mov [eax], edi
    c.esi = c.edi;  // 003008B1 mov esi, edi
    c.esi = c.esi | 0x200u;  // 003008B3 or esi, 0x200
    W32(c.eax, c.esi);  // 003008B9 mov [eax], esi
    c.eax = c.edx + 0x4u;  // 003008BB lea eax, [edx+0x04]
    c.edx = c.ecx + 0x20u;  // 003008BE lea edx, [ecx+0x20]
    W32(c.eax, c.edx);  // 003008C1 mov [eax], edx
    c.edx = R32(c.ecx + 0x24u);  // 003008C3 mov edx, [ecx+0x24]
    W32(c.eax + 0x4u, c.edx);  // 003008C6 mov [eax+0x04], edx
    W32(c.edx, c.eax);  // 003008C9 mov [edx], eax
    W32(c.ecx + 0x24u, c.eax);  // 003008CB mov [ecx+0x24], eax
    c.eax = R32(c.ecx + 0x18u);  // 003008CE mov eax, [ecx+0x18]
    c.eax = c.eax + 1u;  // 003008D1 inc eax
    Push(c, 0x92709Cu);  // 003008D2 push 0x92709C
    W32(c.ecx + 0x18u, c.eax);  // 003008D7 mov [ecx+0x18], eax
    CallAt(c, 0x002F5660, 0x003008DF);  // 003008DA call 0x002F5660
    c.esp = c.esp + 0x4u;  // 003008DF add esp, 0x04
    c.edi = Pop(c);  // 003008E2 pop edi
    c.esi = Pop(c);  // 003008E3 pop esi
    c.ebx = Pop(c);  // 003008E4 pop ebx
    return Ret(c);  // 003008E5 ret
loc_003008E6:
    c.esi = R32(c.esp + 0x10u);  // 003008E6 mov esi, [esp+0x10]
    c.eax = c.esi;  // 003008EA mov eax, esi
    c.eax = c.eax & 0xFFFu;  // 003008EC and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00300A0F;  // 003008F6 jnl 0x00300A0F
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003008FC mov edx, [eax*8+0x97A96C]
    c.ecx = c.esi;  // 00300903 mov ecx, esi
    c.ecx = c.ecx >> 12u;  // 00300905 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00300A0F;  // 0030090A jnz 0x00300A0F
    if (R32(c.eax * 8 + 0x97A968u) == c.ebx) goto loc_00300A0F;  // 00300917 jz 0x00300A0F
    c.edi = R32(c.esp + 0x1Cu);  // 0030091D mov edi, [esp+0x1C]
    c.eax = R32(c.esp + 0x24u);  // 00300921 mov eax, [esp+0x24]
    c.ecx = R32(0x95F494u);  // 00300925 mov ecx, [0x0095F494]
    Push(c, c.ebp);  // 0030092B push ebp
    c.ebp = R32(c.esp + 0x24u);  // 0030092C mov ebp, [esp+0x24]
    c.edx = c.edi;  // 00300930 mov edx, edi
    c.edx = c.edx | c.ebp;  // 00300932 or edx, ebp
    c.edx = c.edx | c.eax;  // 00300934 or edx, eax
    ua = c.edx;
    Push(c, c.ebx);  // 00300936 push ebx
    if (ua == 0) {  // 00300937 jnz 0x00300996
        LoadSS(c, 0, R32(c.esp + 0x34u));  // 00300939 movss xmm0, dword ptr [esp+0x34]
        fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
        Push(c, 0x20u);  // 00300946 push 0x20
        if (fa > fb) {  // 00300948 jbe 0x00300968
            CallAt(c, 0x00044850, 0x0030094F);  // 0030094A call 0x00044850
            if (c.eax == c.ebx) goto loc_003009BF;  // 00300951 jz 0x003009BF
            c.ecx = R32(c.esp + 0x1Cu);  // 00300953 mov ecx, [esp+0x1C]
            LoadSS(c, 0, R32(c.esp + 0x30u));  // 00300957 movss xmm0, dword ptr [esp+0x30]
            Push(c, 0x2u);  // 0030095D push 0x02
            Push(c, c.ecx);  // 0030095F push ecx
            Push(c, c.esi);  // 00300960 push esi
            CallAt(c, 0x002F64F0, 0x00300966);  // 00300961 call 0x002F64F0
            goto loc_003009C1;  // 00300966 jmp 0x003009C1
        }
        CallAt(c, 0x00044850, 0x0030096D);  // 00300968 call 0x00044850
        if (c.eax == c.ebx) goto loc_003009BF;  // 0030096F jz 0x003009BF
        c.edx = R32(c.esp + 0x1Cu);  // 00300971 mov edx, [esp+0x1C]
        W32(c.eax + 0x4u, c.ebx);  // 00300975 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.ebx);  // 00300978 mov [eax+0x08], ebx
        W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 0030097B mov byte ptr [eax+0x0C], bl
        W32(c.eax + 0x10u, 0x2u);  // 0030097E mov dword ptr [eax+0x10], 0x02
        W32(c.eax, 0x831800u);  // 00300985 mov dword ptr [eax], 0x831800
        W32(c.eax + 0x14u, c.esi);  // 0030098B mov [eax+0x14], esi
        W32(c.eax + 0x18u, c.edx);  // 0030098E mov [eax+0x18], edx
        W32(c.eax + 0x1Cu, c.ebx);  // 00300991 mov [eax+0x1C], ebx
        goto loc_003009C1;  // 00300994 jmp 0x003009C1
    }
    Push(c, 0x30u);  // 00300996 push 0x30
    CallAt(c, 0x00044850, 0x0030099D);  // 00300998 call 0x00044850
    if (c.eax == c.ebx) goto loc_003009BF;  // 0030099F jz 0x003009BF
    c.ecx = R32(c.esp + 0x2Cu);  // 003009A1 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x28u);  // 003009A5 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 003009A9 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 003009AA mov ecx, [esp+0x20]
    Push(c, c.edx);  // 003009AE push edx
    Push(c, c.ebp);  // 003009AF push ebp
    Push(c, c.edi);  // 003009B0 push edi
    Push(c, c.ecx);  // 003009B1 push ecx
    Push(c, c.esi);  // 003009B2 push esi
    c.ecx = 0x2u;  // 003009B3 mov ecx, 0x02
    CallAt(c, 0x002F6350, 0x003009BD);  // 003009B8 call 0x002F6350
    goto loc_003009C1;  // 003009BD jmp 0x003009C1
loc_003009BF:
    c.eax = 0u;  // 003009BF xor eax, eax
loc_003009C1:
    c.edx = R32(0x8DDA2Cu);  // 003009C1 mov edx, [0x008DDA2C]
    c.ebx = R32(c.edx + 0x10u);  // 003009C7 mov ebx, [edx+0x10]
    c.ecx = c.edx + 0x10u;  // 003009CA lea ecx, [edx+0x10]
    c.ebx = c.ebx | 0x2u;  // 003009CD or ebx, 0x02
    W32(c.ecx, c.ebx);  // 003009D0 mov [ecx], ebx
    c.edi = c.ebx;  // 003009D2 mov edi, ebx
    c.edi = c.edi | 0x10u;  // 003009D4 or edi, 0x10
    W32(c.ecx, c.edi);  // 003009D7 mov [ecx], edi
    c.eax = c.eax + 0x4u;  // 003009D9 add eax, 0x04
    c.esi = c.edi;  // 003009DC mov esi, edi
    c.esi = c.esi | 0x200u;  // 003009DE or esi, 0x200
    W32(c.ecx, c.esi);  // 003009E4 mov [ecx], esi
    c.ecx = c.edx + 0x20u;  // 003009E6 lea ecx, [edx+0x20]
    W32(c.eax, c.ecx);  // 003009E9 mov [eax], ecx
    c.ecx = R32(c.edx + 0x24u);  // 003009EB mov ecx, [edx+0x24]
    W32(c.eax + 0x4u, c.ecx);  // 003009EE mov [eax+0x04], ecx
    W32(c.ecx, c.eax);  // 003009F1 mov [ecx], eax
    W32(c.edx + 0x24u, c.eax);  // 003009F3 mov [edx+0x24], eax
    c.eax = R32(c.edx + 0x18u);  // 003009F6 mov eax, [edx+0x18]
    c.eax = c.eax + 1u;  // 003009F9 inc eax
    c.ebp = Pop(c);  // 003009FA pop ebp
    Push(c, 0x92709Cu);  // 003009FB push 0x92709C
    W32(c.edx + 0x18u, c.eax);  // 00300A00 mov [edx+0x18], eax
    CallAt(c, 0x002F5660, 0x00300A08);  // 00300A03 call 0x002F5660
    c.esp = c.esp + 0x4u;  // 00300A08 add esp, 0x04
    c.edi = Pop(c);  // 00300A0B pop edi
    c.esi = Pop(c);  // 00300A0C pop esi
    c.ebx = Pop(c);  // 00300A0D pop ebx
    return Ret(c);  // 00300A0E ret
loc_00300A0F:
    c.eax = R32(0x8DDA2Cu);  // 00300A0F mov eax, [0x008DDA2C]
    c.esi = R32(c.eax + 0x10u);  // 00300A14 mov esi, [eax+0x10]
    c.eax = c.eax + 0x10u;  // 00300A17 add eax, 0x10
    c.esi = c.esi | 0x8u;  // 00300A1A or esi, 0x08
    c.edx = c.esi;  // 00300A1D mov edx, esi
    c.edx = c.edx | 0x40u;  // 00300A1F or edx, 0x40
    c.ecx = c.edx;  // 00300A22 mov ecx, edx
    W32(c.eax, c.esi);  // 00300A24 mov [eax], esi
    c.ecx = c.ecx | 0x4u;  // 00300A26 or ecx, 0x04
    W32(c.eax, c.edx);  // 00300A29 mov [eax], edx
    Push(c, 0x92709Cu);  // 00300A2B push 0x92709C
    W32(c.eax, c.ecx);  // 00300A30 mov [eax], ecx
    CallAt(c, 0x002F5660, 0x00300A37);  // 00300A32 call 0x002F5660
    c.esp = c.esp + 0x4u;  // 00300A37 add esp, 0x04
    c.edi = Pop(c);  // 00300A3A pop edi
    c.esi = Pop(c);  // 00300A3B pop esi
    c.ebx = Pop(c);  // 00300A3C pop ebx
    return Ret(c);  // 00300A3D ret
}

// Scr_CreateThreadWait (00300A40): creates a script thread record and its first wait and links it into the thread list
void Scr_CreateThreadWait(X86Context& c) {
    c.ecx = R32(0x95F488u);  // 00300A40 mov ecx, [0x0095F488]
    Push(c, c.ebx);  // 00300A46 push ebx
    Push(c, c.esi);  // 00300A47 push esi
    Push(c, c.edi);  // 00300A48 push edi
    c.edi = 0u;  // 00300A49 xor edi, edi
    Push(c, c.edi);  // 00300A4B push edi
    Push(c, 0x34u);  // 00300A4C push 0x34
    CallAt(c, 0x00044850, 0x00300A53);  // 00300A4E call 0x00044850
    if (c.eax != c.edi) {  // 00300A55 jz 0x00300A8F
        c.ecx = R32(c.esp + 0x1Cu);  // 00300A57 mov ecx, [esp+0x1C]
        c.edx = R32(c.esp + 0x28u);  // 00300A5B mov edx, [esp+0x28]
        W32(c.eax, c.edi);  // 00300A5F mov [eax], edi
        W32(c.eax + 0x4u, c.edi);  // 00300A61 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.ecx);  // 00300A64 mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.edx);  // 00300A67 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, c.edi);  // 00300A6A mov [eax+0x10], edi
        W32(c.eax + 0x14u, c.edi);  // 00300A6D mov [eax+0x14], edi
        c.ecx = c.eax + 0x20u;  // 00300A70 lea ecx, [eax+0x20]
        W32(c.eax + 0x1Cu, c.ecx);  // 00300A73 mov [eax+0x1C], ecx
        W32(c.ecx, c.edi);  // 00300A76 mov [ecx], edi
        W32(c.eax + 0x18u, c.edi);  // 00300A78 mov [eax+0x18], edi
        c.edx = c.eax + 0x1Cu;  // 00300A7B lea edx, [eax+0x1C]
        W32(c.eax + 0x24u, c.edx);  // 00300A7E mov [eax+0x24], edx
        W32(c.eax + 0x2Cu, c.edi);  // 00300A81 mov [eax+0x2C], edi
        W32(c.eax + 0x30u, c.edi);  // 00300A84 mov [eax+0x30], edi
        W32(c.eax + 0x10u, R32(c.eax + 0x10u) | 0x1u);  // 00300A87 or dword ptr [eax+0x10], 0x01
        c.esi = c.eax;  // 00300A8B mov esi, eax
        goto loc_00300A91;  // 00300A8D jmp 0x00300A91
    }
    c.esi = 0u;  // 00300A8F xor esi, esi
loc_00300A91:
    c.ecx = R32(0x95F494u);  // 00300A91 mov ecx, [0x0095F494]
    Push(c, c.edi);  // 00300A97 push edi
    Push(c, 0x20u);  // 00300A98 push 0x20
    CallAt(c, 0x00044850, 0x00300A9F);  // 00300A9A call 0x00044850
    c.ebx = c.eax;  // 00300A9F mov ebx, eax
    if (c.ebx != c.edi) {  // 00300AA3 jz 0x00300ABF
        c.edi = R32(c.esp + 0x20u);  // 00300AA5 mov edi, [esp+0x20]
        c.edx = R32(c.esp + 0x24u);  // 00300AA9 mov edx, [esp+0x24]
        Push(c, c.ecx);  // 00300AAD push ecx
        c.ecx = c.esp;  // 00300AAE mov ecx, esp
        c.eax = 0x2u;  // 00300AB0 mov eax, 0x02
        Push(c, c.ebx);  // 00300AB5 push ebx
        W32(c.ecx, c.edi);  // 00300AB6 mov [ecx], edi
        CallAt(c, 0x002FFA60, 0x00300ABD);  // 00300AB8 call 0x002FFA60
        goto loc_00300AC1;  // 00300ABD jmp 0x00300AC1
    }
    c.eax = 0u;  // 00300ABF xor eax, eax
loc_00300AC1:
    c.ebx = R32(c.esi + 0x10u);  // 00300AC1 mov ebx, [esi+0x10]
    c.ebx = c.ebx | 0x2u;  // 00300AC4 or ebx, 0x02
    W32(c.esi + 0x10u, c.ebx);  // 00300AC7 mov [esi+0x10], ebx
    c.edi = c.ebx;  // 00300ACA mov edi, ebx
    c.edi = c.edi | 0x10u;  // 00300ACC or edi, 0x10
    W32(c.esi + 0x10u, c.edi);  // 00300ACF mov [esi+0x10], edi
    c.eax = c.eax + 0x4u;  // 00300AD2 add eax, 0x04
    c.edx = c.edi;  // 00300AD5 mov edx, edi
    c.edx = c.edx | 0x200u;  // 00300AD7 or edx, 0x200
    W32(c.esi + 0x10u, c.edx);  // 00300ADD mov [esi+0x10], edx
    c.ecx = c.esi + 0x20u;  // 00300AE0 lea ecx, [esi+0x20]
    W32(c.eax, c.ecx);  // 00300AE3 mov [eax], ecx
    c.ecx = R32(c.esi + 0x24u);  // 00300AE5 mov ecx, [esi+0x24]
    W32(c.eax + 0x4u, c.ecx);  // 00300AE8 mov [eax+0x04], ecx
    W32(c.ecx, c.eax);  // 00300AEB mov [ecx], eax
    c.ecx = R32(c.esi + 0x18u);  // 00300AED mov ecx, [esi+0x18]
    W32(c.esi + 0x24u, c.eax);  // 00300AF0 mov [esi+0x24], eax
    c.ecx = c.ecx + 1u;  // 00300AF3 inc ecx
    W32(c.esi + 0x18u, c.ecx);  // 00300AF4 mov [esi+0x18], ecx
    W32(c.esi, 0x8DD1E0u);  // 00300AF7 mov dword ptr [esi], 0x8DD1E0
    c.edx = R32(0x8DD1E4u);  // 00300AFD mov edx, [0x008DD1E4]
    W32(c.esi + 0x4u, c.edx);  // 00300B03 mov [esi+0x04], edx
    c.eax = c.edx;  // 00300B06 mov eax, edx
    W32(c.eax, c.esi);  // 00300B08 mov [eax], esi
    c.eax = R32(0x8DD1D8u);  // 00300B0A mov eax, [0x008DD1D8]
    c.edi = Pop(c);  // 00300B0F pop edi
    c.eax = c.eax + 1u;  // 00300B10 inc eax
    W32(0x8DD1E4u, c.esi);  // 00300B11 mov [0x008DD1E4], esi
    c.esi = Pop(c);  // 00300B17 pop esi
    W32(0x8DD1D8u, c.eax);  // 00300B18 mov [0x008DD1D8], eax
    c.eax = 0u;  // 00300B1D xor eax, eax
    c.ebx = Pop(c);  // 00300B1F pop ebx
    return Ret(c);  // 00300B20 ret
}

// Scr_GetModelBoneName (00302210): the name of a model's bone by index, or an error out of range
void Scr_GetModelBoneName(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);  // 00302210 mov eax, [esp+0x08]
    c.eax = R32(c.eax);  // 00302214 mov eax, [eax]
    if (c.eax != 0) {  // 00302218 jz 0x0030221F
        c.eax = c.eax + 0x6u;  // 0030221A add eax, 0x06
        goto loc_00302221;  // 0030221D jmp 0x00302221
    }
    c.eax = 0u;  // 0030221F xor eax, eax
loc_00302221:
    c.ecx = R32(0x95F638u);  // 00302221 mov ecx, [0x0095F638]
    c.edx = R32(c.ecx + 0x34u);  // 00302227 mov edx, [ecx+0x34]
    Push(c, c.esi);  // 0030222A push esi
    Push(c, c.edi);  // 0030222B push edi
    Push(c, c.edx);  // 0030222C push edx
    c.edx = R32(0x95F6ACu);  // 0030222D mov edx, [0x0095F6AC]
    c.ecx = c.esp + 0x14u;  // 00302233 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00302237 push ecx
    Push(c, c.edx);  // 00302238 push edx
    CallAt(c, 0x00241F40, 0x0030223E);  // 00302239 call 0x00241F40
    c.esi = R32(c.esp + 0x10u);  // 0030223E mov esi, [esp+0x10]
    Push(c, c.esi);  // 00302242 push esi
    CallAt(c, 0x0023B1E0, 0x00302248);  // 00302243 call 0x0023B1E0
    c.edi = R32(c.esp + 0x18u);  // 00302248 mov edi, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 0030224C add esp, 0x04
    if (c.edi >= c.eax) {  // 00302251 jb 0x00302262
        c.eax = c.eax - 1u;  // 00302253 dec eax
        Push(c, c.eax);  // 00302254 push eax
        Push(c, 0x832438u);  // 00302255 push 0x832438
        CallAt(c, 0x002A93D0, 0x0030225F);  // 0030225A call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 0030225F add esp, 0x08
    }
    c.edx = R32(c.esi + 0x24u);  // 00302262 mov edx, [esi+0x24]
    c.eax = c.esi + 0x24u;  // 00302265 lea eax, [esi+0x24]
    c.ecx = 0u;  // 00302268 xor ecx, ecx
    if (c.edx != 0) goto loc_0030227B;  // 0030226C jnz 0x0030227B
    c.edi = c.edi;  // 0030226E mov edi, edi
loc_00302270:
    c.edx = R32(c.eax + 0x4u);  // 00302270 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 00302273 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 00302276 inc ecx
    if (c.edx == 0) goto loc_00302270;  // 00302279 jz 0x00302270
loc_0030227B:
    c.eax = R32(c.esi + c.ecx * 4 + 0x24u);  // 0030227B mov eax, [esi+ecx*4+0x24]
    c.eax = R32(c.eax + 0x8u);  // 0030227F mov eax, [eax+0x08]
    c.ecx = R32(c.eax + 0x10u);  // 00302282 mov ecx, [eax+0x10]
    c.eax = c.eax + 0x10u;  // 00302285 add eax, 0x10
    ua = c.edi; ub = c.ecx;
    c.edx = c.edi;  // 0030228A mov edx, edi
    if (ua >= ub) {  // 0030228C jb 0x00302290
        c.edx = 0u;  // 0030228E xor edx, edx
    }
    c.ecx = c.edx + c.edx * 2;  // 00302290 lea ecx, [edx+edx*2]
    c.edx = R32(c.eax + 0x4u);  // 00302293 mov edx, [eax+0x04]
    c.eax = R32(c.edx + c.ecx * 4 + 0x4u);  // 00302296 mov eax, [edx+ecx*4+0x04]
    W32(c.esp + 0x10u, c.eax);  // 0030229A mov [esp+0x10], eax
    c.ecx = c.esp + 0x10u;  // 0030229E lea ecx, [esp+0x10]
    c.eax = c.esp + 0x14u;  // 003022A2 lea eax, [esp+0x14]
    c.esi = 0x95FE00u;  // 003022A6 mov esi, 0x95FE00
    CallAt(c, 0x00014E40, 0x003022B0);  // 003022AB call 0x00014E40
    c.eax = R32(c.esp + 0x14u);  // 003022B0 mov eax, [esp+0x14]
    ua = c.eax; ub = R32(0x95FE08u);
    c.edi = Pop(c);  // 003022BA pop edi
    c.esi = Pop(c);  // 003022BB pop esi
    if (ua != ub) {  // 003022BC jz 0x003022CC
        c.ecx = R32(c.esp + 0x4u);  // 003022BE mov ecx, [esp+0x04]
        c.eax = c.eax + 0xCu;  // 003022C2 add eax, 0x0C
        Push(c, c.eax);  // 003022C5 push eax
        CallAt(c, 0x0011DD20, 0x003022CB);  // 003022C6 call 0x0011DD20
        return Ret(c);  // 003022CB ret
    }
    c.ecx = R32(c.esp + 0x4u);  // 003022CC mov ecx, [esp+0x04]
    c.eax = 0u;  // 003022D0 xor eax, eax
    Push(c, c.eax);  // 003022D2 push eax
    CallAt(c, 0x0011DD20, 0x003022D8);  // 003022D3 call 0x0011DD20
    return Ret(c);  // 003022D8 ret
}
}  // namespace
DECOMP_FUNC(002F4D40) { decomp::ScrField_Nop_2F4D40(ctx); }
DECOMP_FUNC(002F4E00) { decomp::ScrField_GetMsAsSeconds(ctx); }
DECOMP_FUNC(002F4E50) { decomp::ScrField_Nop_2F4E50(ctx); }
DECOMP_FUNC(002F4E90) { decomp::Nop_002F4E90(ctx); }
DECOMP_FUNC(002F4EB0) { decomp::ScrField_GetByte(ctx); }
DECOMP_FUNC(002F4ED0) { decomp::ScrField_SetByte(ctx); }
DECOMP_FUNC(002F4F00) { decomp::GameApi_FreeEntityScriptObject(ctx); }
DECOMP_FUNC(002F4F30) { decomp::BroFunc_FindByName(ctx); }
DECOMP_FUNC(002F5010) { decomp::GameApi_NotifyByNames(ctx); }
DECOMP_FUNC(002F5050) { decomp::GameApi_GetGlobal92716C(ctx); }
DECOMP_FUNC(002F5060) { decomp::GameApi_SetGlobal92716C(ctx); }
DECOMP_FUNC(002F5070) { decomp::GameApi_CallHook927090(ctx); }
DECOMP_FUNC(002F5090) { decomp::GameApi_RefEntityScriptObject(ctx); }
DECOMP_FUNC(002F50C0) { decomp::GameApi_CallImport804(ctx); }
DECOMP_FUNC(002F5150) { decomp::GameApi_ClearDword(ctx); }
DECOMP_FUNC(002F5DD0) { decomp::GameApi_SetCountAndRun(ctx); }
DECOMP_FUNC(002F5DF0) { decomp::GameApi_NotifyIndirect(ctx); }
DECOMP_FUNC(002F7210) { decomp::Scr_GetWeaponInSlot(ctx); }
DECOMP_FUNC(002F7EF0) { decomp::Scr_GetWeaponAmmoFraction(ctx); }
DECOMP_FUNC(002F9590) { decomp::ScrField_SetTeam(ctx); }
DECOMP_FUNC(002F9900) { decomp::Scr_SetSpawnerTeam(ctx); }
DECOMP_FUNC(002F9EF0) { decomp::Scr_SetHintString(ctx); }
DECOMP_FUNC(002F9FF0) { decomp::Scr_GetTurretOwner(ctx); }
DECOMP_FUNC(002FA500) { decomp::Scr_GetTurretTarget(ctx); }
DECOMP_FUNC(002FCCE0) { decomp::Scr_GiveWeaponAndAmmo(ctx); }
DECOMP_FUNC(002FDDB0) { decomp::Scr_WaitFloat(ctx); }
DECOMP_FUNC(002FDE40) { decomp::Scr_WaitInt(ctx); }
DECOMP_FUNC(002FE5E0) { decomp::Scr_SetObjectiveState(ctx); }
DECOMP_FUNC(002FEC10) { decomp::Scr_SetObjectiveString(ctx); }
DECOMP_FUNC(00300850) { decomp::Scr_WaitTillEvent(ctx); }
DECOMP_FUNC(00300A40) { decomp::Scr_CreateThreadWait(ctx); }
DECOMP_FUNC(00302210) { decomp::Scr_GetModelBoneName(ctx); }

// ---- from a1_r28.cpp ----
// Agent 1, round 28: small functions from 0x103780 to 0x11FFF0: the spectrum analysis helpers the sound code calls
// (band tables, fast log2 and exp2, peak picking, bit reversal copies for the FFT, a Park-Miller generator), and the
// mission script runtime: calls through the script interface (the function pointers at 0x922150..0x922F00 the
// mission sections use), script string formatting, key table callbacks, waits, and the per mission Level classes'
// destructors (their names come from the game's own RTTI, e.g. tunisia_wad::Level).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0) where
// it names them; the others are named from what the code does. The code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. x87 code keeps the game's stack and precision
// steps (x87_prec) as the recompiled code does. Script strings hold a pointer to their rep, whose text starts at +6.
//
namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST_a1_r28(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
}  // namespace

// ScrThread_StartFunctor170 (0011A960): makes an AeThreadFunctor1 (0x7F5BA0) for an entity method and tail jumps to the script interface's thread start (0x922170)
void ScrThread_StartFunctor170(X86Context& c) {
    Push(c, 0xCu);  // 0011A960 push 0x0C
    CallAt(c, R32(0x922928u), 0x0011A968);  // 0011A962 call [0x00922928]
    c.ecx = R32(c.esp + 0x20u);  // 0011A968 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 0011A96C add esp, 0x04
    if (c.eax != 0) {  // 0011A971 jz 0x0011A985
        c.edx = R32(c.esp + 0x18u);  // 0011A973 mov edx, [esp+0x18]
        W32(c.eax, 0x7F5BA0u);  // 0011A977 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edx);  // 0011A97D mov [eax+0x04], edx
        W32(c.eax + 0x8u, c.ecx);  // 0011A980 mov [eax+0x08], ecx
        goto loc_0011A987;  // 0011A983 jmp 0x0011A987
    }
    c.eax = 0u;  // 0011A985 xor eax, eax
loc_0011A987:
    W32(c.esp + 0x1Cu, c.eax);  // 0011A987 mov [esp+0x1C], eax
    c.eax = R32(c.esp + 0x14u);  // 0011A98B mov eax, [esp+0x14]
    W32(c.esp + 0x18u, c.eax);  // 0011A98F mov [esp+0x18], eax
    c.edx = R32(c.esp + 0x10u);  // 0011A993 mov edx, [esp+0x10]
    W32(c.esp + 0x14u, c.edx);  // 0011A997 mov [esp+0x14], edx
    W32(c.esp + 0x10u, c.ecx);  // 0011A99B mov [esp+0x10], ecx
    return Jump(c, R32(0x922170u));  // 0011A99F jmp [0x00922170]
}

// ScrString_CopyAppendInt (0011B1C0): a copy of a script string with an int appended (ScrBuffer_AppendInt), copied to the result
void ScrString_CopyAppendInt(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011B1C0 push 0xFFFFFFFF
    Push(c, 0x3430D1u);  // 0011B1C2 push 0x3430D1
    c.eax = R32(c.fs_base);  // 0011B1C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011B1CD push eax
    W32(c.fs_base, c.esp);  // 0011B1CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011B1D5 sub esp, 0x08
    c.eax = R32(c.esp + 0x1Cu);  // 0011B1D8 mov eax, [esp+0x1C]
    Push(c, c.esi);  // 0011B1DC push esi
    Push(c, c.eax);  // 0011B1DD push eax
    c.ecx = c.esp + 0x8u;  // 0011B1DE lea ecx, [esp+0x08]
    W32(c.esp + 0xCu, 0x0u);  // 0011B1E2 mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D5E0, 0x0011B1EF);  // 0011B1EA call 0x0011D5E0   <<ScriptString_Copy
    c.ecx = R32(c.esp + 0x24u);  // 0011B1EF mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 0011B1F3 push ecx
    c.ecx = c.esp + 0x8u;  // 0011B1F4 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0x1u);  // 0011B1F8 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011EC30, 0x0011B205);  // 0011B200 call 0x0011EC30
    c.esi = R32(c.esp + 0x1Cu);  // 0011B205 mov esi, [esp+0x1C]
    c.edx = c.esp + 0x4u;  // 0011B209 lea edx, [esp+0x04]
    Push(c, c.edx);  // 0011B20D push edx
    c.ecx = c.esi;  // 0011B20E mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x0011B215);  // 0011B210 call 0x0011D5E0   <<ScriptString_Copy
    c.ecx = c.esp + 0x4u;  // 0011B215 lea ecx, [esp+0x04]
    W32(c.esp + 0x8u, 0x1u);  // 0011B219 mov dword ptr [esp+0x08], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011B221 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011B22B);  // 0011B226 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011B22B mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011B22F mov eax, esi
    c.esi = Pop(c);  // 0011B231 pop esi
    W32(c.fs_base, c.ecx);  // 0011B232 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011B239 add esp, 0x14
    return Ret(c);  // 0011B23C ret
}

// ScrThread_StartFunctor168 (0011B4D0): makes an AeThreadFunctor1 (0x7F5BA0), starts it through the script interface (0x922168) and runs 0x11E540 with 0 when 0x92218C says so
void ScrThread_StartFunctor168(X86Context& c) {
    Push(c, 0xCu);  // 0011B4D0 push 0x0C
    CallAt(c, R32(0x922928u), 0x0011B4D8);  // 0011B4D2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0011B4D8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0011B4DC add esp, 0x04
    if (c.eax != 0) {  // 0011B4E1 jz 0x0011B4F5
        c.edx = R32(c.esp + 0x14u);  // 0011B4E3 mov edx, [esp+0x14]
        W32(c.eax, 0x7F5BA0u);  // 0011B4E7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edx);  // 0011B4ED mov [eax+0x04], edx
        W32(c.eax + 0x8u, c.ecx);  // 0011B4F0 mov [eax+0x08], ecx
        goto loc_0011B4F7;  // 0011B4F3 jmp 0x0011B4F7
    }
    c.eax = 0u;  // 0011B4F5 xor eax, eax
loc_0011B4F7:
    c.edx = R32(c.esp + 0x4u);  // 0011B4F7 mov edx, [esp+0x04]
    Push(c, c.esi);  // 0011B4FB push esi
    Push(c, c.edx);  // 0011B4FC push edx
    c.edx = R32(c.esp + 0x10u);  // 0011B4FD mov edx, [esp+0x10]
    Push(c, c.eax);  // 0011B501 push eax
    c.eax = R32(c.esp + 0x1Cu);  // 0011B502 mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 0011B506 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0011B507 mov ecx, [esp+0x1C]
    Push(c, c.eax);  // 0011B50B push eax
    Push(c, c.ecx);  // 0011B50C push ecx
    Push(c, c.edx);  // 0011B50D push edx
    CallAt(c, R32(0x922168u), 0x0011B514);  // 0011B50E call [0x00922168]
    c.esp = c.esp + 0x18u;  // 0011B514 add esp, 0x18
    c.esi = c.eax;  // 0011B517 mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x0011B51F);  // 0011B519 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 0011B521 jz 0x0011B52D
        Push(c, 0x0u);  // 0011B523 push 0x00
        CallAt(c, 0x0011E540, 0x0011B52A);  // 0011B525 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 0011B52A add esp, 0x04
    }
    c.eax = c.esi;  // 0011B52D mov eax, esi
    c.esi = Pop(c);  // 0011B52F pop esi
    return Ret(c);  // 0011B530 ret
}

// ScrIface_NotifyStringKey (0011B830): the key of a script string's text (none when empty) passed to 0x11E750
void ScrIface_NotifyStringKey(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0011B830 mov eax, [esp+0x08]
    c.eax = R32(c.eax);  // 0011B834 mov eax, [eax]
    if (c.eax != 0) {  // 0011B838 jz 0x0011B850
        c.eax = c.eax + 0x6u;  // 0011B83A add eax, 0x06
        Push(c, c.eax);  // 0011B83D push eax
        Push(c, c.ecx);  // 0011B83E push ecx
        c.ecx = R32(c.esp + 0xCu);  // 0011B83F mov ecx, [esp+0x0C]
        c.eax = c.esp;  // 0011B843 mov eax, esp
        W32(c.eax, c.ecx);  // 0011B845 mov [eax], ecx
        CallAt(c, 0x0011E750, 0x0011B84C);  // 0011B847 call 0x0011E750
        c.esp = c.esp + 0x8u;  // 0011B84C add esp, 0x08
        return Ret(c);  // 0011B84F ret
    }
    c.eax = 0u;  // 0011B850 xor eax, eax
    Push(c, c.eax);  // 0011B852 push eax
    Push(c, c.ecx);  // 0011B853 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 0011B854 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 0011B858 mov eax, esp
    W32(c.eax, c.ecx);  // 0011B85A mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0011B861);  // 0011B85C call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0011B861 add esp, 0x08
    return Ret(c);  // 0011B864 ret
}

// ScrString_KeyOf (0011BA80): the key (0x9229E0) of a script string's text, none when empty
void ScrString_KeyOf(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0011BA80 mov eax, [esp+0x08]
    c.eax = R32(c.eax);  // 0011BA84 mov eax, [eax]
    if (c.eax != 0) {  // 0011BA88 jz 0x0011BAA0
        c.eax = c.eax + 0x6u;  // 0011BA8A add eax, 0x06
        Push(c, c.eax);  // 0011BA8D push eax
        CallAt(c, R32(0x9229E0u), 0x0011BA94);  // 0011BA8E call [0x009229E0]
        c.ecx = R32(c.esp + 0x8u);  // 0011BA94 mov ecx, [esp+0x08]
        W32(c.ecx, c.eax);  // 0011BA98 mov [ecx], eax
        c.esp = c.esp + 0x4u;  // 0011BA9A add esp, 0x04
        c.eax = c.ecx;  // 0011BA9D mov eax, ecx
        return Ret(c);  // 0011BA9F ret
    }
    c.eax = 0u;  // 0011BAA0 xor eax, eax
    Push(c, c.eax);  // 0011BAA2 push eax
    CallAt(c, R32(0x9229E0u), 0x0011BAA9);  // 0011BAA3 call [0x009229E0]
    c.ecx = R32(c.esp + 0x8u);  // 0011BAA9 mov ecx, [esp+0x08]
    W32(c.ecx, c.eax);  // 0011BAAD mov [ecx], eax
    c.esp = c.esp + 0x4u;  // 0011BAAF add esp, 0x04
    c.eax = c.ecx;  // 0011BAB2 mov eax, ecx
    return Ret(c);  // 0011BAB4 ret
}

// ScrString_CharAt (0011C0C0): a script string's character at an index, 0 when out of range or empty
void ScrString_CharAt(X86Context& c) {
    c.eax = R32(c.ecx);  // 0011C0C0 mov eax, [ecx]
    if (c.eax == 0) goto loc_0011C0D9;  // 0011C0C4 jz 0x0011C0D9
    c.edx = uint32_t(R16(c.eax + 0x2u));  // 0011C0C6 movzx edx, word ptr [eax+0x02]
    c.ecx = R32(c.esp + 0x4u);  // 0011C0CA mov ecx, [esp+0x04]
    if (c.ecx >= c.edx) goto loc_0011C0D9;  // 0011C0D0 jnb 0x0011C0D9
    SetLow8(c.eax, uint32_t(R8(c.eax + c.ecx * 1 + 0x6u)));  // 0011C0D2 mov al, byte ptr [eax+ecx*1+0x06]
    return Ret(c, 0x4);  // 0011C0D6 ret 0x04
loc_0011C0D9:
    SetLow8(c.eax, 0u);  // 0011C0D9 xor al, al
    return Ret(c, 0x4);  // 0011C0DB ret 0x04
}

// Str_ComparePrefix (0011D8F0): compares two strings until either ends: -1, 0 or 1
void Str_ComparePrefix(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);  // 0011D8F0 mov edx, [esp+0x04]
    ua = uint32_t(R8(c.edx)); ub = 0x0u;
    Push(c, c.esi);  // 0011D8F7 push esi
    c.esi = R32(c.esp + 0xCu);  // 0011D8F8 mov esi, [esp+0x0C]
    if (ua == ub) goto loc_0011D915;  // 0011D8FC jz 0x0011D915
    c.edi = c.edi;  // 0011D8FE mov edi, edi
loc_0011D900:
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 0011D900 mov al, byte ptr [esi]
    if ((c.eax & 0xFF) == 0) goto loc_0011D915;  // 0011D904 jz 0x0011D915
    SetLow8(c.ecx, uint32_t(R8(c.edx)));  // 0011D906 mov cl, byte ptr [edx]
    c.edx = c.edx + 1u;  // 0011D908 inc edx
    c.esi = c.esi + 1u;  // 0011D909 inc esi
    if (int8_t((c.ecx & 0xFF)) < int8_t((c.eax & 0xFF))) goto loc_0011D919;  // 0011D90C jl 0x0011D919
    if (int8_t((c.ecx & 0xFF)) > int8_t((c.eax & 0xFF))) goto loc_0011D91E;  // 0011D90E jnle 0x0011D91E
    if (uint32_t(R8(c.edx)) != 0x0u) goto loc_0011D900;  // 0011D913 jnz 0x0011D900
loc_0011D915:
    c.eax = 0u;  // 0011D915 xor eax, eax
    c.esi = Pop(c);  // 0011D917 pop esi
    return Ret(c);  // 0011D918 ret
loc_0011D919:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0011D919 or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 0011D91C pop esi
    return Ret(c);  // 0011D91D ret
loc_0011D91E:
    c.eax = 0x1u;  // 0011D91E mov eax, 0x01
    c.esi = Pop(c);  // 0011D923 pop esi
    return Ret(c);  // 0011D924 ret
}

// KeyCallback_ReturnZero2 (0011DAF0): returns 0
void KeyCallback_ReturnZero2(X86Context& c) {
    c.eax = 0u;  // 0011DAF0 xor eax, eax
    return Ret(c);  // 0011DAF2 ret
}

// KeyCallback_Nop (0011DB00): an empty function (ret)
void KeyCallback_Nop(X86Context& c) {
    return Ret(c);  // 0011DB00 ret
}

// KeyCallback_ReturnFalse (0011DB10): returns 0 in al
void KeyCallback_ReturnFalse(X86Context& c) {
    SetLow8(c.eax, 0u);  // 0011DB10 xor al, al
    return Ret(c);  // 0011DB12 ret
}

// ScrString_AssignChar (0011DE00): makes the string one character long (reusing an unshared rep, else a new one)
void ScrString_AssignChar(X86Context& c) {
    Push(c, c.esi);  // 0011DE00 push esi
    c.esi = c.ecx;  // 0011DE01 mov esi, ecx
    c.eax = R32(c.esi);  // 0011DE03 mov eax, [esi]
    if (c.eax == 0) goto loc_0011DE3F;  // 0011DE07 jz 0x0011DE3F
    if (uint32_t(R16(c.eax + 0x4u)) == 0x1u) {  // 0011DE0E jnz 0x0011DE2B
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));  // 0011DE10 mov cl, byte ptr [esp+0x08]
        W8(c.eax + 0x6u, uint8_t((c.ecx & 0xFF)));  // 0011DE14 mov byte ptr [eax+0x06], cl
        c.edx = R32(c.esi);  // 0011DE17 mov edx, [esi]
        W8(c.edx + 0x7u, uint8_t(0x0u));  // 0011DE19 mov byte ptr [edx+0x07], 0x00
        c.eax = R32(c.esi);  // 0011DE1D mov eax, [esi]
        W16(c.eax + 0x2u, uint16_t(0x1u));  // 0011DE1F mov word ptr [eax+0x02], 0x01
        c.eax = c.esi;  // 0011DE25 mov eax, esi
        c.esi = Pop(c);  // 0011DE27 pop esi
        return Ret(c, 0x4);  // 0011DE28 ret 0x04
    }
    W16(c.eax + 0x4u, uint16_t(uint32_t(R16(c.eax + 0x4u)) - 1u));  // 0011DE2B dec word ptr [eax+0x04]
    if (int16_t(uint32_t(R16(c.eax + 0x4u))) > int16_t(0x0u)) goto loc_0011DE3F;  // 0011DE34 jnle 0x0011DE3F
    Push(c, c.eax);  // 0011DE36 push eax
    CallAt(c, 0x002F5E10, 0x0011DE3C);  // 0011DE37 call 0x002F5E10   <<Scr_Free
    c.esp = c.esp + 0x4u;  // 0011DE3C add esp, 0x04
loc_0011DE3F:
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));  // 0011DE3F mov cl, byte ptr [esp+0x08]
    Push(c, 0x0u);  // 0011DE43 push 0x00
    c.edx = c.esp + 0xCu;  // 0011DE45 lea edx, [esp+0x0C]
    Push(c, 0x1u);  // 0011DE49 push 0x01
    Push(c, c.edx);  // 0011DE4B push edx
    W8(c.esp + 0x14u, uint8_t((c.ecx & 0xFF)));  // 0011DE4C mov byte ptr [esp+0x14], cl
    W8(c.esp + 0x15u, uint8_t(0x0u));  // 0011DE50 mov byte ptr [esp+0x15], 0x00
    CallAt(c, 0x0011DCD0, 0x0011DE5A);  // 0011DE55 call 0x0011DCD0
    W32(c.esi, c.eax);  // 0011DE5A mov [esi], eax
    c.esp = c.esp + 0xCu;  // 0011DE5C add esp, 0x0C
    c.eax = c.esi;  // 0011DE5F mov eax, esi
    c.esi = Pop(c);  // 0011DE61 pop esi
    return Ret(c, 0x4);  // 0011DE62 ret 0x04
}

// ScrString_FromIntB (0011DF90): a script string of an int (the format at 0x8325B8)
void ScrString_FromIntB(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 0011DF90 mov eax, [esp+0x04]
    c.esp = c.esp - 0x10u;  // 0011DF94 sub esp, 0x10
    Push(c, c.esi);  // 0011DF97 push esi
    Push(c, c.eax);  // 0011DF98 push eax
    c.esi = c.ecx;  // 0011DF99 mov esi, ecx
    c.ecx = c.esp + 0x8u;  // 0011DF9B lea ecx, [esp+0x08]
    Push(c, 0x8325B8u);  // 0011DF9F push 0x8325B8
    Push(c, c.ecx);  // 0011DFA4 push ecx
    CallAt(c, R32(0x922158u), 0x0011DFAB);  // 0011DFA5 call [0x00922158]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x10u)));  // 0011DFAB mov dl, byte ptr [esp+0x10]
    c.esp = c.esp + 0xCu;  // 0011DFAF add esp, 0x0C
    c.ecx = 0u;  // 0011DFB2 xor ecx, ecx
    ua = (c.edx & 0xFF);
    c.eax = c.esp + 0x4u;  // 0011DFB6 lea eax, [esp+0x04]
    if (ua == 0) goto loc_0011DFC9;  // 0011DFBA jz 0x0011DFC9
    c.esp = c.esp;  // 0011DFBC lea esp, [esp]
loc_0011DFC0:
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 0011DFC0 mov dl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 0011DFC3 inc eax
    c.ecx = c.ecx + 1u;  // 0011DFC4 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_0011DFC0;  // 0011DFC7 jnz 0x0011DFC0
loc_0011DFC9:
    Push(c, 0x0u);  // 0011DFC9 push 0x00
    Push(c, c.ecx);  // 0011DFCB push ecx
    c.edx = c.esp + 0xCu;  // 0011DFCC lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0011DFD0 push edx
    CallAt(c, 0x0011DCD0, 0x0011DFD6);  // 0011DFD1 call 0x0011DCD0
    W32(c.esi, c.eax);  // 0011DFD6 mov [esi], eax
    c.esp = c.esp + 0xCu;  // 0011DFD8 add esp, 0x0C
    c.eax = c.esi;  // 0011DFDB mov eax, esi
    c.esi = Pop(c);  // 0011DFDD pop esi
    c.esp = c.esp + 0x10u;  // 0011DFDE add esp, 0x10
    return Ret(c, 0x4);  // 0011DFE1 ret 0x04
}

// ScrString_FromFloat (0011DFF0): a script string of a float (the format at 0x8325B4)
void ScrString_FromFloat(X86Context& c) {
    uint32_t ua = 0;
    x87_push(c, double(F(c.esp + 0x4u)));  // 0011DFF0 fld [esp+0x04]
    c.esp = c.esp - 0x80u;  // 0011DFF4 sub esp, 0x80
    Push(c, c.esi);  // 0011DFFA push esi
    c.esp = c.esp - 0x8u;  // 0011DFFB sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST_a1_r28(c, 0); x87_pop(c); }  // 0011DFFE fstp [esp]
    c.eax = c.esp + 0xCu;  // 0011E001 lea eax, [esp+0x0C]
    Push(c, 0x8325B4u);  // 0011E005 push 0x8325B4
    Push(c, c.eax);  // 0011E00A push eax
    c.esi = c.ecx;  // 0011E00B mov esi, ecx
    CallAt(c, R32(0x922158u), 0x0011E013);  // 0011E00D call [0x00922158]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x14u)));  // 0011E013 mov dl, byte ptr [esp+0x14]
    c.esp = c.esp + 0x10u;  // 0011E017 add esp, 0x10
    c.ecx = 0u;  // 0011E01A xor ecx, ecx
    ua = (c.edx & 0xFF);
    c.eax = c.esp + 0x4u;  // 0011E01E lea eax, [esp+0x04]
    if (ua == 0) goto loc_0011E02D;  // 0011E022 jz 0x0011E02D
loc_0011E024:
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 0011E024 mov dl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 0011E027 inc eax
    c.ecx = c.ecx + 1u;  // 0011E028 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_0011E024;  // 0011E02B jnz 0x0011E024
loc_0011E02D:
    Push(c, 0x0u);  // 0011E02D push 0x00
    Push(c, c.ecx);  // 0011E02F push ecx
    c.ecx = c.esp + 0xCu;  // 0011E030 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011E034 push ecx
    CallAt(c, 0x0011DCD0, 0x0011E03A);  // 0011E035 call 0x0011DCD0
    W32(c.esi, c.eax);  // 0011E03A mov [esi], eax
    c.esp = c.esp + 0xCu;  // 0011E03C add esp, 0x0C
    c.eax = c.esi;  // 0011E03F mov eax, esi
    c.esi = Pop(c);  // 0011E041 pop esi
    c.esp = c.esp + 0x80u;  // 0011E042 add esp, 0x80
    return Ret(c, 0x4);  // 0011E048 ret 0x04
}

// ScrWait_NotifyName (0011E750): the key of a name (0x9229E4) and ScrWait_Notify with it
void ScrWait_NotifyName(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0011E750 mov eax, [esp+0x08]
    Push(c, c.eax);  // 0011E754 push eax
    CallAt(c, R32(0x9229E4u), 0x0011E75B);  // 0011E755 call [0x009229E4]
    c.esp = c.esp + 0x4u;  // 0011E75B add esp, 0x04
    Push(c, c.eax);  // 0011E75E push eax
    Push(c, c.ecx);  // 0011E75F push ecx
    c.ecx = R32(c.esp + 0xCu);  // 0011E760 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 0011E764 mov eax, esp
    W32(c.eax, c.ecx);  // 0011E766 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0011E76D);  // 0011E768 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0011E76D add esp, 0x08
    return Ret(c);  // 0011E770 ret
}

// ScrString_AppendIntText (0011EC80): appends an int's text (the format at 0x8325B8) to a script string
void ScrString_AppendIntText(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 0011EC80 mov eax, [esp+0x04]
    c.esp = c.esp - 0x10u;  // 0011EC84 sub esp, 0x10
    Push(c, c.esi);  // 0011EC87 push esi
    Push(c, c.eax);  // 0011EC88 push eax
    c.esi = c.ecx;  // 0011EC89 mov esi, ecx
    c.ecx = c.esp + 0x8u;  // 0011EC8B lea ecx, [esp+0x08]
    Push(c, 0x8325B8u);  // 0011EC8F push 0x8325B8
    Push(c, c.ecx);  // 0011EC94 push ecx
    CallAt(c, R32(0x922158u), 0x0011EC9B);  // 0011EC95 call [0x00922158]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x10u)));  // 0011EC9B mov dl, byte ptr [esp+0x10]
    c.esp = c.esp + 0xCu;  // 0011EC9F add esp, 0x0C
    c.ecx = 0u;  // 0011ECA2 xor ecx, ecx
    ua = (c.edx & 0xFF);
    c.eax = c.esp + 0x4u;  // 0011ECA6 lea eax, [esp+0x04]
    if (ua == 0) goto loc_0011ECB9;  // 0011ECAA jz 0x0011ECB9
    c.esp = c.esp;  // 0011ECAC lea esp, [esp]
loc_0011ECB0:
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 0011ECB0 mov dl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 0011ECB3 inc eax
    c.ecx = c.ecx + 1u;  // 0011ECB4 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_0011ECB0;  // 0011ECB7 jnz 0x0011ECB0
loc_0011ECB9:
    Push(c, c.ecx);  // 0011ECB9 push ecx
    c.edx = c.esp + 0x8u;  // 0011ECBA lea edx, [esp+0x08]
    Push(c, c.edx);  // 0011ECBE push edx
    c.ecx = c.esi;  // 0011ECBF mov ecx, esi
    CallAt(c, 0x0011E1C0, 0x0011ECC6);  // 0011ECC1 call 0x0011E1C0   <<ScriptString_AppendN*
    c.eax = c.esi;  // 0011ECC6 mov eax, esi
    c.esi = Pop(c);  // 0011ECC8 pop esi
    c.esp = c.esp + 0x10u;  // 0011ECC9 add esp, 0x10
    return Ret(c, 0x4);  // 0011ECCC ret 0x04
}

// ScrString_AppendFloat (0011ECD0): appends a float's text (the format at 0x823524) to a script string
void ScrString_AppendFloat(X86Context& c) {
    uint32_t ua = 0;
    x87_push(c, double(F(c.esp + 0x4u)));  // 0011ECD0 fld [esp+0x04]
    c.esp = c.esp - 0x20u;  // 0011ECD4 sub esp, 0x20
    Push(c, c.esi);  // 0011ECD7 push esi
    c.esp = c.esp - 0x8u;  // 0011ECD8 sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST_a1_r28(c, 0); x87_pop(c); }  // 0011ECDB fstp [esp]
    c.eax = c.esp + 0xCu;  // 0011ECDE lea eax, [esp+0x0C]
    Push(c, 0x823524u);  // 0011ECE2 push 0x823524
    Push(c, c.eax);  // 0011ECE7 push eax
    c.esi = c.ecx;  // 0011ECE8 mov esi, ecx
    CallAt(c, R32(0x922158u), 0x0011ECF0);  // 0011ECEA call [0x00922158]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x14u)));  // 0011ECF0 mov dl, byte ptr [esp+0x14]
    c.esp = c.esp + 0x10u;  // 0011ECF4 add esp, 0x10
    c.ecx = 0u;  // 0011ECF7 xor ecx, ecx
    ua = (c.edx & 0xFF);
    c.eax = c.esp + 0x4u;  // 0011ECFB lea eax, [esp+0x04]
    if (ua == 0) goto loc_0011ED0A;  // 0011ECFF jz 0x0011ED0A
loc_0011ED01:
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 0011ED01 mov dl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 0011ED04 inc eax
    c.ecx = c.ecx + 1u;  // 0011ED05 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_0011ED01;  // 0011ED08 jnz 0x0011ED01
loc_0011ED0A:
    Push(c, c.ecx);  // 0011ED0A push ecx
    c.ecx = c.esp + 0x8u;  // 0011ED0B lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0011ED0F push ecx
    c.ecx = c.esi;  // 0011ED10 mov ecx, esi
    CallAt(c, 0x0011E1C0, 0x0011ED17);  // 0011ED12 call 0x0011E1C0   <<ScriptString_AppendN*
    c.eax = c.esi;  // 0011ED17 mov eax, esi
    c.esi = Pop(c);  // 0011ED19 pop esi
    c.esp = c.esp + 0x20u;  // 0011ED1A add esp, 0x20
    return Ret(c, 0x4);  // 0011ED1D ret 0x04
}

// ScrObject_New (0011F100): allocates a 0xC byte script object (Scr_Alloc) and constructs it (0x11E870), 0 when the allocation fails
void ScrObject_New(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0011F100 push 0xFFFFFFFF
    Push(c, 0x36B01Du);  // 0011F102 push 0x36B01D
    c.eax = R32(c.fs_base);  // 0011F107 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011F10D push eax
    W32(c.fs_base, c.esp);  // 0011F10E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011F115 push ecx
    Push(c, 0x4u);  // 0011F116 push 0x04
    Push(c, 0xCu);  // 0011F118 push 0x0C
    CallAt(c, 0x002FB3D0, 0x0011F11F);  // 0011F11A call 0x002FB3D0   <<Scr_Alloc
    c.esp = c.esp + 0x8u;  // 0011F11F add esp, 0x08
    W32(c.esp, c.eax);  // 0011F122 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0011F127 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0011F12F jz 0x0011F14C
        c.ecx = R32(c.esp + 0x14u);  // 0011F131 mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 0011F135 push ecx
        c.ecx = c.eax;  // 0011F136 mov ecx, eax
        CallAt(c, 0x0011E870, 0x0011F13D);  // 0011F138 call 0x0011E870
        c.ecx = R32(c.esp + 0x4u);  // 0011F13D mov ecx, [esp+0x04]
        W32(c.fs_base, c.ecx);  // 0011F141 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x10u;  // 0011F148 add esp, 0x10
        return Ret(c);  // 0011F14B ret
    }
    c.ecx = R32(c.esp + 0x4u);  // 0011F14C mov ecx, [esp+0x04]
    c.eax = 0u;  // 0011F150 xor eax, eax
    W32(c.fs_base, c.ecx);  // 0011F152 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011F159 add esp, 0x10
    return Ret(c);  // 0011F15C ret
}

// ScrArray_Reserve (0011F6F0): grows an array's buffer to a new capacity (0x45A410), copying the entries and freeing the old one
void ScrArray_Reserve(X86Context& c) {
    Push(c, c.ebx);  // 0011F6F0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0011F6F1 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 0011F6F5 push esi
    c.esi = c.ecx;  // 0011F6F6 mov esi, ecx
    if (c.ebx <= R32(c.esi + 0x4u)) goto loc_0011F738;  // 0011F6FB jbe 0x0011F738
    c.eax = R32(c.esi + 0x8u);  // 0011F6FD mov eax, [esi+0x08]
    Push(c, c.edi);  // 0011F700 push edi
    Push(c, c.eax);  // 0011F701 push eax
    Push(c, c.ebx);  // 0011F702 push ebx
    CallAt(c, 0x0045A410, 0x0011F708);  // 0011F703 call 0x0045A410
    c.ecx = R32(c.esi + 0x8u);  // 0011F708 mov ecx, [esi+0x08]
    c.edi = c.eax;  // 0011F70B mov edi, eax
    c.eax = 0u;  // 0011F70D xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_0011F723;  // 0011F711 jbe 0x0011F723
loc_0011F713:
    c.ecx = R32(c.esi);  // 0011F713 mov ecx, [esi]
    c.edx = R32(c.ecx + c.eax * 4);  // 0011F715 mov edx, [ecx+eax*4]
    W32(c.edi + c.eax * 4, c.edx);  // 0011F718 mov [edi+eax*4], edx
    c.ecx = R32(c.esi + 0x8u);  // 0011F71B mov ecx, [esi+0x08]
    c.eax = c.eax + 1u;  // 0011F71E inc eax
    if (c.eax < c.ecx) goto loc_0011F713;  // 0011F721 jb 0x0011F713
loc_0011F723:
    c.eax = R32(c.esi);  // 0011F723 mov eax, [esi]
    if (c.eax != 0) {  // 0011F727 jz 0x0011F732
        Push(c, c.eax);  // 0011F729 push eax
        CallAt(c, 0x002F5E10, 0x0011F72F);  // 0011F72A call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011F72F add esp, 0x04
    }
    W32(c.esi, c.edi);  // 0011F732 mov [esi], edi
    W32(c.esi + 0x4u, c.ebx);  // 0011F734 mov [esi+0x04], ebx
    c.edi = Pop(c);  // 0011F737 pop edi
loc_0011F738:
    c.esi = Pop(c);  // 0011F738 pop esi
    c.ebx = Pop(c);  // 0011F739 pop ebx
    return Ret(c, 0x4);  // 0011F73A ret 0x04
}

// ScrObj_GetString_DA0 (0011F740): a script string from the object's handle through the script interface (0x922DA0), copied to the result
void ScrObj_GetString_DA0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011F740 push 0xFFFFFFFF
    Push(c, 0x36B0A1u);  // 0011F742 push 0x36B0A1
    c.eax = R32(c.fs_base);  // 0011F747 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011F74D push eax
    W32(c.fs_base, c.esp);  // 0011F74E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011F755 sub esp, 0x08
    W32(c.esp, 0x0u);  // 0011F758 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 0011F75F mov eax, [ecx]
    Push(c, c.esi);  // 0011F761 push esi
    Push(c, c.eax);  // 0011F762 push eax
    c.ecx = c.esp + 0xCu;  // 0011F763 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011F767 push ecx
    CallAt(c, R32(0x922DA0u), 0x0011F76E);  // 0011F768 call [0x00922DA0]
    c.esp = c.esp + 0x8u;  // 0011F76E add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 0011F771 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 0011F775 push eax
    c.ecx = c.esi;  // 0011F776 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 0011F778 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x0011F785);  // 0011F780 call 0x0011D5E0   <<ScriptString_Copy
    c.ecx = c.esp + 0x8u;  // 0011F785 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 0011F789 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011F791 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011F79B);  // 0011F796 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011F79B mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011F79F mov eax, esi
    c.esi = Pop(c);  // 0011F7A1 pop esi
    W32(c.fs_base, c.ecx);  // 0011F7A2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011F7A9 add esp, 0x14
    return Ret(c, 0x4);  // 0011F7AC ret 0x04
}

// ScrObj_SetHandle_DC4 (0011F820): passes a handle with the object's handle to the script interface (0x922DC4)
void ScrObj_SetHandle_DC4(X86Context& c) {
    c.ecx = R32(c.ecx);  // 0011F820 mov ecx, [ecx]
    Push(c, c.esi);  // 0011F822 push esi
    c.esi = R32(c.esp + 0x8u);  // 0011F823 mov esi, [esp+0x08]
    c.eax = R32(c.esi);  // 0011F827 mov eax, [esi]
    Push(c, c.eax);  // 0011F829 push eax
    Push(c, c.ecx);  // 0011F82A push ecx
    CallAt(c, R32(0x922DC4u), 0x0011F831);  // 0011F82B call [0x00922DC4]
    c.esp = c.esp + 0x8u;  // 0011F831 add esp, 0x08
    c.eax = c.esi;  // 0011F834 mov eax, esi
    c.esi = Pop(c);  // 0011F836 pop esi
    return Ret(c, 0x4);  // 0011F837 ret 0x04
}

// ScrIface_Call5D8 (0011F840): the script interface's 0x9225D8 with a handle, four arguments and a 0
void ScrIface_Call5D8(X86Context& c) {
    c.eax = R32(c.esp + 0x14u);  // 0011F840 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x10u);  // 0011F844 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 0011F848 mov edx, [esp+0x0C]
    Push(c, 0x0u);  // 0011F84C push 0x00
    Push(c, c.eax);  // 0011F84E push eax
    c.eax = R32(c.esp + 0x10u);  // 0011F84F mov eax, [esp+0x10]
    Push(c, c.ecx);  // 0011F853 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 0011F854 mov ecx, [esp+0x10]
    Push(c, c.edx);  // 0011F858 push edx
    c.edx = R32(c.ecx);  // 0011F859 mov edx, [ecx]
    Push(c, c.eax);  // 0011F85B push eax
    Push(c, c.edx);  // 0011F85C push edx
    CallAt(c, R32(0x9225D8u), 0x0011F863);  // 0011F85D call [0x009225D8]
    c.esp = c.esp + 0x18u;  // 0011F863 add esp, 0x18
    return Ret(c);  // 0011F866 ret
}

// ScrIface_Call5DC (0011F870): the script interface's 0x9225DC with a handle, four arguments and a 0
void ScrIface_Call5DC(X86Context& c) {
    c.eax = R32(c.esp + 0x14u);  // 0011F870 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x10u);  // 0011F874 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 0011F878 mov edx, [esp+0x0C]
    Push(c, 0x0u);  // 0011F87C push 0x00
    Push(c, c.eax);  // 0011F87E push eax
    c.eax = R32(c.esp + 0x10u);  // 0011F87F mov eax, [esp+0x10]
    Push(c, c.ecx);  // 0011F883 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 0011F884 mov ecx, [esp+0x10]
    Push(c, c.edx);  // 0011F888 push edx
    c.edx = R32(c.ecx);  // 0011F889 mov edx, [ecx]
    Push(c, c.eax);  // 0011F88B push eax
    Push(c, c.edx);  // 0011F88C push edx
    CallAt(c, R32(0x9225DCu), 0x0011F893);  // 0011F88D call [0x009225DC]
    c.esp = c.esp + 0x18u;  // 0011F893 add esp, 0x18
    return Ret(c);  // 0011F896 ret
}

// ScrIface_Call5E0 (0011F8A0): the script interface's 0x9225E0 with two handles, four arguments and a 1
void ScrIface_Call5E0(X86Context& c) {
    c.eax = R32(c.esp + 0x18u);  // 0011F8A0 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x14u);  // 0011F8A4 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 0011F8A8 mov edx, [esp+0x10]
    Push(c, 0x1u);  // 0011F8AC push 0x01
    Push(c, c.eax);  // 0011F8AE push eax
    c.eax = R32(c.esp + 0x14u);  // 0011F8AF mov eax, [esp+0x14]
    Push(c, c.ecx);  // 0011F8B3 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 0011F8B4 mov ecx, [esp+0x14]
    Push(c, c.edx);  // 0011F8B8 push edx
    c.edx = R32(c.ecx);  // 0011F8B9 mov edx, [ecx]
    Push(c, c.eax);  // 0011F8BB push eax
    c.eax = R32(c.esp + 0x18u);  // 0011F8BC mov eax, [esp+0x18]
    c.ecx = R32(c.eax);  // 0011F8C0 mov ecx, [eax]
    Push(c, c.edx);  // 0011F8C2 push edx
    Push(c, c.ecx);  // 0011F8C3 push ecx
    CallAt(c, R32(0x9225E0u), 0x0011F8CA);  // 0011F8C4 call [0x009225E0]
    c.esp = c.esp + 0x1Cu;  // 0011F8CA add esp, 0x1C
    return Ret(c);  // 0011F8CD ret
}

// ScrString_FromCall8A0 (0011F8D0): a script string filled by the script interface's 0x9228A0, copied to the result
void ScrString_FromCall8A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011F8D0 push 0xFFFFFFFF
    Push(c, 0x36B0D1u);  // 0011F8D2 push 0x36B0D1
    c.eax = R32(c.fs_base);  // 0011F8D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011F8DD push eax
    W32(c.fs_base, c.esp);  // 0011F8DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011F8E5 sub esp, 0x08
    Push(c, c.esi);  // 0011F8E8 push esi
    Push(c, 0x0u);  // 0011F8E9 push 0x00
    c.ecx = c.esp + 0x8u;  // 0011F8EB lea ecx, [esp+0x08]
    W32(c.esp + 0xCu, 0x0u);  // 0011F8EF mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D5D0, 0x0011F8FC);  // 0011F8F7 call 0x0011D5D0   <<ScriptString_FromRep
    c.edx = R32(c.esp + 0x24u);  // 0011F8FC mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x20u);  // 0011F900 mov eax, [esp+0x20]
    c.eax = R32(c.eax);  // 0011F904 mov eax, [eax]
    c.ecx = c.esp + 0x4u;  // 0011F906 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0011F90A push ecx
    Push(c, c.edx);  // 0011F90B push edx
    Push(c, c.eax);  // 0011F90C push eax
    W32(c.esp + 0x20u, 0x1u);  // 0011F90D mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x9228A0u), 0x0011F91B);  // 0011F915 call [0x009228A0]
    c.esi = R32(c.esp + 0x28u);  // 0011F91B mov esi, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 0011F91F add esp, 0x0C
    c.eax = c.esp + 0x4u;  // 0011F922 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0011F926 push eax
    c.ecx = c.esi;  // 0011F927 mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x0011F92E);  // 0011F929 call 0x0011D5E0   <<ScriptString_Copy
    c.ecx = c.esp + 0x4u;  // 0011F92E lea ecx, [esp+0x04]
    W32(c.esp + 0x8u, 0x1u);  // 0011F932 mov dword ptr [esp+0x08], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011F93A mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011F944);  // 0011F93F call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011F944 mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011F948 mov eax, esi
    c.esi = Pop(c);  // 0011F94A pop esi
    W32(c.fs_base, c.ecx);  // 0011F94B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011F952 add esp, 0x14
    return Ret(c);  // 0011F955 ret
}

// ScrString_FromCall3E8 (0011F960): a script string from the script interface's 0x9223E8, copied to the result
void ScrString_FromCall3E8(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011F960 push 0xFFFFFFFF
    Push(c, 0x36B0A1u);  // 0011F962 push 0x36B0A1
    c.eax = R32(c.fs_base);  // 0011F967 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011F96D push eax
    W32(c.fs_base, c.esp);  // 0011F96E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011F975 sub esp, 0x08
    c.eax = R32(c.esp + 0x1Cu);  // 0011F978 mov eax, [esp+0x1C]
    Push(c, c.esi);  // 0011F97C push esi
    Push(c, c.eax);  // 0011F97D push eax
    c.ecx = c.esp + 0xCu;  // 0011F97E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011F982 push ecx
    W32(c.esp + 0xCu, 0x0u);  // 0011F983 mov dword ptr [esp+0x0C], 0x00
    CallAt(c, R32(0x9223E8u), 0x0011F991);  // 0011F98B call [0x009223E8]
    c.esp = c.esp + 0x8u;  // 0011F991 add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 0011F994 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 0011F998 push eax
    c.ecx = c.esi;  // 0011F999 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 0011F99B mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x0011F9A8);  // 0011F9A3 call 0x0011D5E0   <<ScriptString_Copy
    c.ecx = c.esp + 0x8u;  // 0011F9A8 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 0011F9AC mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011F9B4 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011F9BE);  // 0011F9B9 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011F9BE mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011F9C2 mov eax, esi
    c.esi = Pop(c);  // 0011F9C4 pop esi
    W32(c.fs_base, c.ecx);  // 0011F9C5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011F9CC add esp, 0x14
    return Ret(c);  // 0011F9CF ret
}

// ScrString_FromCall3EC (0011F9D0): a script string from the script interface's 0x9223EC, copied to the result
void ScrString_FromCall3EC(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011F9D0 push 0xFFFFFFFF
    Push(c, 0x36B0A1u);  // 0011F9D2 push 0x36B0A1
    c.eax = R32(c.fs_base);  // 0011F9D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011F9DD push eax
    W32(c.fs_base, c.esp);  // 0011F9DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011F9E5 sub esp, 0x08
    c.eax = R32(c.esp + 0x1Cu);  // 0011F9E8 mov eax, [esp+0x1C]
    Push(c, c.esi);  // 0011F9EC push esi
    Push(c, c.eax);  // 0011F9ED push eax
    c.ecx = c.esp + 0xCu;  // 0011F9EE lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011F9F2 push ecx
    W32(c.esp + 0xCu, 0x0u);  // 0011F9F3 mov dword ptr [esp+0x0C], 0x00
    CallAt(c, R32(0x9223ECu), 0x0011FA01);  // 0011F9FB call [0x009223EC]
    c.esp = c.esp + 0x8u;  // 0011FA01 add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 0011FA04 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 0011FA08 push eax
    c.ecx = c.esi;  // 0011FA09 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 0011FA0B mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x0011FA18);  // 0011FA13 call 0x0011D5E0   <<ScriptString_Copy
    c.ecx = c.esp + 0x8u;  // 0011FA18 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 0011FA1C mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011FA24 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011FA2E);  // 0011FA29 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011FA2E mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011FA32 mov eax, esi
    c.esi = Pop(c);  // 0011FA34 pop esi
    W32(c.fs_base, c.ecx);  // 0011FA35 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011FA3C add esp, 0x14
    return Ret(c);  // 0011FA3F ret
}

// ScrNotify_Callback831F60 (0011FAC0): a notify callback: clears the entity's fields (0x922188), waits on the name at 0x831F60, then notifies (0x9221A4)
void ScrNotify_Callback831F60(X86Context& c) {
    Push(c, c.esi);  // 0011FAC0 push esi
    c.esi = R32(c.esp + 0x10u);  // 0011FAC1 mov esi, [esp+0x10]
    Push(c, c.edi);  // 0011FAC5 push edi
    c.edi = R32(c.esp + 0xCu);  // 0011FAC6 mov edi, [esp+0x0C]
    Push(c, c.esi);  // 0011FACA push esi
    Push(c, c.edi);  // 0011FACB push edi
    CallAt(c, R32(0x922188u), 0x0011FAD2);  // 0011FACC call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0011FAD2 add esp, 0x08
    Push(c, 0x831F60u);  // 0011FAD5 push 0x831F60
    Push(c, c.ecx);  // 0011FADA push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0011FADB mov ecx, [esp+0x18]
    c.eax = c.esp;  // 0011FADF mov eax, esp
    W32(c.eax, c.ecx);  // 0011FAE1 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0011FAE8);  // 0011FAE3 call 0x0011E750
    Push(c, c.esi);  // 0011FAE8 push esi
    Push(c, c.edi);  // 0011FAE9 push edi
    CallAt(c, R32(0x9221A4u), 0x0011FAF0);  // 0011FAEA call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0011FAF0 add esp, 0x10
    c.edi = Pop(c);  // 0011FAF3 pop edi
    c.esi = Pop(c);  // 0011FAF4 pop esi
    return Ret(c);  // 0011FAF5 ret
}
}  // namespace
DECOMP_FUNC(0011A960) { decomp::ScrThread_StartFunctor170(ctx); }
DECOMP_FUNC(0011B1C0) { decomp::ScrString_CopyAppendInt(ctx); }
DECOMP_FUNC(0011B4D0) { decomp::ScrThread_StartFunctor168(ctx); }
DECOMP_FUNC(0011B830) { decomp::ScrIface_NotifyStringKey(ctx); }
DECOMP_FUNC(0011BA80) { decomp::ScrString_KeyOf(ctx); }
DECOMP_FUNC(0011C0C0) { decomp::ScrString_CharAt(ctx); }
DECOMP_FUNC(0011D8F0) { decomp::Str_ComparePrefix(ctx); }
DECOMP_FUNC(0011DAF0) { decomp::KeyCallback_ReturnZero2(ctx); }
DECOMP_FUNC(0011DB00) { decomp::KeyCallback_Nop(ctx); }
DECOMP_FUNC(0011DB10) { decomp::KeyCallback_ReturnFalse(ctx); }
DECOMP_FUNC(0011DE00) { decomp::ScrString_AssignChar(ctx); }
DECOMP_FUNC(0011DF90) { decomp::ScrString_FromIntB(ctx); }
DECOMP_FUNC(0011DFF0) { decomp::ScrString_FromFloat(ctx); }
DECOMP_FUNC(0011E750) { decomp::ScrWait_NotifyName(ctx); }
DECOMP_FUNC(0011EC80) { decomp::ScrString_AppendIntText(ctx); }
DECOMP_FUNC(0011ECD0) { decomp::ScrString_AppendFloat(ctx); }
DECOMP_FUNC(0011F100) { decomp::ScrObject_New(ctx); }
DECOMP_FUNC(0011F6F0) { decomp::ScrArray_Reserve(ctx); }
DECOMP_FUNC(0011F740) { decomp::ScrObj_GetString_DA0(ctx); }
DECOMP_FUNC(0011F820) { decomp::ScrObj_SetHandle_DC4(ctx); }
DECOMP_FUNC(0011F840) { decomp::ScrIface_Call5D8(ctx); }
DECOMP_FUNC(0011F870) { decomp::ScrIface_Call5DC(ctx); }
DECOMP_FUNC(0011F8A0) { decomp::ScrIface_Call5E0(ctx); }
DECOMP_FUNC(0011F8D0) { decomp::ScrString_FromCall8A0(ctx); }
DECOMP_FUNC(0011F960) { decomp::ScrString_FromCall3E8(ctx); }
DECOMP_FUNC(0011F9D0) { decomp::ScrString_FromCall3EC(ctx); }
DECOMP_FUNC(0011FAC0) { decomp::ScrNotify_Callback831F60(ctx); }

// ---- from a1_r32.cpp ----
// Agent 1, round 32: small functions from 0x140090 to 0x15FEF0, more of the first missions' script code: script
// field slot getters and setters, vehicle set ups (the class name, health by skill, functor threads), script thread
// starts, and small callbacks that find an entity by name or forward undefined values to a callee.
// Named from what the code does.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Calls through the script interface (the
// function pointers at 0x922150..0x922F00) are indirect calls, as in the game.
//
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Tank_SetHealthBySkill (00151270): sets health by the skill (0x9223CC: 6500, 5500, 5000, 3500 or 7500, 5000 otherwise) and starts a functor thread (0x92216C)
void Tank_SetHealthBySkill(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00151270 push 0xFFFFFFFF
    Push(c, 0x36D12Au);  // 00151272 push 0x36D12A
    c.eax = R32(c.fs_base);  // 00151277 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0015127D push eax
    W32(c.fs_base, c.esp);  // 0015127E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00151285 sub esp, 0x08
    Push(c, c.esi);  // 00151288 push esi
    Push(c, 0x0u);  // 00151289 push 0x00
    c.ecx = c.esp + 0x8u;  // 0015128B lea ecx, [esp+0x08]
    CallAt(c, 0x0011D5D0, 0x00151294);  // 0015128F call 0x0011D5D0
    c.eax = c.esp + 0x4u;  // 00151294 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00151298 push eax
    W32(c.esp + 0x18u, 0x0u);  // 00151299 mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x9223CCu), 0x001512A7);  // 001512A1 call [0x009223CC]
    c.ecx = c.esp + 0x8u;  // 001512A7 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 001512AB push ecx
    c.edx = c.esp + 0x10u;  // 001512AC lea edx, [esp+0x10]
    Push(c, c.edx);  // 001512B0 push edx
    c.esi = 0x1388u;  // 001512B1 mov esi, 0x1388
    CallAt(c, 0x0011D8B0, 0x001512BB);  // 001512B6 call 0x0011D8B0
    c.eax = R32(c.esp + 0x14u);  // 001512BB mov eax, [esp+0x14]
    c.esp = c.esp + 0xCu;  // 001512BF add esp, 0x0C
    if (c.eax == 0x330A19u) {  // 001512C7 jnz 0x001512D0
        c.esi = 0x1964u;  // 001512C9 mov esi, 0x1964
        goto loc_00151306;  // 001512CE jmp 0x00151306
    }
    if (c.eax == 0xDC63AACDu) {  // 001512D5 jnz 0x001512DE
        c.esi = 0x157Cu;  // 001512D7 mov esi, 0x157C
        goto loc_00151306;  // 001512DC jmp 0x00151306
    }
    if (c.eax == 0x358A24u) {  // 001512E3 jnz 0x001512EC
        c.esi = 0x1388u;  // 001512E5 mov esi, 0x1388
        goto loc_00151306;  // 001512EA jmp 0x00151306
    }
    if (c.eax == 0xCB5u) {  // 001512F1 jnz 0x001512FA
        c.esi = 0xDACu;  // 001512F3 mov esi, 0xDAC
        goto loc_00151306;  // 001512F8 jmp 0x00151306
    }
    if (c.eax != 0x3229D0u) goto loc_00151306;  // 001512FF jnz 0x00151306
    c.esi = 0x1D4Cu;  // 00151301 mov esi, 0x1D4C
loc_00151306:
    Push(c, c.esi);  // 00151306 push esi
    c.esi = R32(c.esp + 0x20u);  // 00151307 mov esi, [esp+0x20]
    Push(c, c.esi);  // 0015130B push esi
    CallAt(c, R32(0x922B94u), 0x00151312);  // 0015130C call [0x00922B94]
    Push(c, 0xCu);  // 00151312 push 0x0C
    CallAt(c, R32(0x922928u), 0x0015131A);  // 00151314 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0015131A add esp, 0x0C
    if (c.eax != 0) {  // 0015131F jz 0x00151333
        W32(c.eax, 0x7F5BA0u);  // 00151321 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x14D0A0u);  // 00151327 mov dword ptr [eax+0x04], 0x14D0A0
        W32(c.eax + 0x8u, c.esi);  // 0015132E mov [eax+0x08], esi
        goto loc_00151335;  // 00151331 jmp 0x00151335
    }
    c.eax = 0u;  // 00151333 xor eax, eax
loc_00151335:
    Push(c, 0x0u);  // 00151335 push 0x00
    Push(c, c.eax);  // 00151337 push eax
    Push(c, c.esi);  // 00151338 push esi
    Push(c, 0x0u);  // 00151339 push 0x00
    Push(c, 0x0u);  // 0015133B push 0x00
    Push(c, 0x0u);  // 0015133D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00151345);  // 0015133F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00151345 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00151348 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0015134C mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00151359);  // 00151354 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00151359 mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 0015135D pop esi
    W32(c.fs_base, c.ecx);  // 0015135E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00151365 add esp, 0x14
    return Ret(c);  // 00151368 ret
}
}  // namespace
DECOMP_FUNC(00151270) { decomp::Tank_SetHealthBySkill(ctx); }

// ---- from a1_r33.cpp ----
// Agent 1, round 33: small functions from 0x160010 to 0x17A440, more of the first missions' script code: calls
// that fill a callee's missing arguments with the undefined values (0x922EA4..0x922EC0) or the level's values,
// effect origins ("script_origin" named "_fx_creation"), vehicle set ups, level checks and thread starts, and the
// script functor's constructor and run.
// Named from what the code does; a wrapper is named after the callee it fills in for.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Calls through the script interface (the
// function pointers at 0x922150..0x922F00) are indirect calls, as in the game.
//
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// PanzerIV_Init5 (00168220): names the entity "panzerIV" (0x9225F0) and starts the functor thread 0x1679B0 (0x92216C)
void PanzerIV_Init5(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00168220 push 0xFFFFFFFF
    Push(c, 0x36E55Au);  // 00168222 push 0x36E55A
    c.eax = R32(c.fs_base);  // 00168227 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0016822D push eax
    W32(c.fs_base, c.esp);  // 0016822E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00168235 push ecx
    Push(c, c.esi);  // 00168236 push esi
    Push(c, 0x7F499Cu);  // 00168237 push 0x7F499C
    c.ecx = c.esp + 0x8u;  // 0016823C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00168245);  // 00168240 call 0x0011EB50
    c.esi = R32(c.esp + 0x18u);  // 00168245 mov esi, [esp+0x18]
    c.eax = c.esp + 0x4u;  // 00168249 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0016824D push eax
    Push(c, c.esi);  // 0016824E push esi
    W32(c.esp + 0x18u, 0x0u);  // 0016824F mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x9225F0u), 0x0016825D);  // 00168257 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0016825D add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00168260 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00168264 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00168271);  // 0016826C call 0x0011D640
    Push(c, 0xCu);  // 00168271 push 0x0C
    CallAt(c, R32(0x922928u), 0x00168279);  // 00168273 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00168279 add esp, 0x04
    if (c.eax != 0) {  // 0016827E jz 0x00168292
        W32(c.eax, 0x7F5BA0u);  // 00168280 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1679B0u);  // 00168286 mov dword ptr [eax+0x04], 0x1679B0
        W32(c.eax + 0x8u, c.esi);  // 0016828D mov [eax+0x08], esi
        goto loc_00168294;  // 00168290 jmp 0x00168294
    }
    c.eax = 0u;  // 00168292 xor eax, eax
loc_00168294:
    Push(c, 0x0u);  // 00168294 push 0x00
    Push(c, c.eax);  // 00168296 push eax
    Push(c, c.esi);  // 00168297 push esi
    Push(c, 0x0u);  // 00168298 push 0x00
    Push(c, 0x0u);  // 0016829A push 0x00
    Push(c, 0x0u);  // 0016829C push 0x00
    CallAt(c, R32(0x92216Cu), 0x001682A4);  // 0016829E call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 001682A4 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 001682A8 add esp, 0x18
    c.esi = Pop(c);  // 001682AB pop esi
    W32(c.fs_base, c.ecx);  // 001682AC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001682B3 add esp, 0x10
    return Ret(c);  // 001682B6 ret
}
}  // namespace
DECOMP_FUNC(00168220) { decomp::PanzerIV_Init5(ctx); }

// ---- from a1_r34.cpp ----
// Agent 1, round 34: small functions from 0x17A550 to 0x17F490, the script runtime's containers: the script
// functors (each a vtable with a constructor that stores the function and its arguments, a run that calls the
// function with copies of them and a destructor that releases them), argument slot sets, script arrays' element
// access, the typed script tables' find-or-add and find-and-copy, and list node erases.
// Named from what the code does; a functor class is named after its vtable.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Calls through the script interface (the
// function pointers at 0x922150..0x922F00) and through a functor's function pointer are indirect calls, as in the
// game.
//
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// ScrFunctor824458_Start (0017B050): allocates (0x922928) and builds a ScrFunctor824458 (0x17A550) and starts it as a functor thread (0x92216C)
void ScrFunctor824458_Start(X86Context& c) {
    Push(c, 0x2Cu);  // 0017B050 push 0x2C
    CallAt(c, R32(0x922928u), 0x0017B058);  // 0017B052 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0017B058 add esp, 0x04
    if (c.eax != 0) {  // 0017B05D jz 0x0017B090
        c.ecx = R32(c.esp + 0x30u);  // 0017B05F mov ecx, [esp+0x30]
        c.edx = R32(c.esp + 0x2Cu);  // 0017B063 mov edx, [esp+0x2C]
        Push(c, c.ecx);  // 0017B067 push ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 0017B068 mov ecx, [esp+0x2C]
        Push(c, c.edx);  // 0017B06C push edx
        c.edx = R32(c.esp + 0x2Cu);  // 0017B06D mov edx, [esp+0x2C]
        Push(c, c.ecx);  // 0017B071 push ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 0017B072 mov ecx, [esp+0x2C]
        Push(c, c.edx);  // 0017B076 push edx
        c.edx = R32(c.esp + 0x2Cu);  // 0017B077 mov edx, [esp+0x2C]
        Push(c, c.ecx);  // 0017B07B push ecx
        Push(c, c.edx);  // 0017B07C push edx
        c.edx = R32(c.esp + 0x2Cu);  // 0017B07D mov edx, [esp+0x2C]
        c.ecx = c.esp + 0x30u;  // 0017B081 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0017B085 push ecx
        Push(c, c.edx);  // 0017B086 push edx
        c.ecx = c.eax;  // 0017B087 mov ecx, eax
        CallAt(c, 0x0017A550, 0x0017B08E);  // 0017B089 call 0x0017A550
        goto loc_0017B092;  // 0017B08E jmp 0x0017B092
    }
    c.eax = 0u;  // 0017B090 xor eax, eax
loc_0017B092:
    c.ecx = R32(c.esp + 0x4u);  // 0017B092 mov ecx, [esp+0x04]
    c.edx = R32(c.esp + 0x18u);  // 0017B096 mov edx, [esp+0x18]
    Push(c, c.ecx);  // 0017B09A push ecx
    c.ecx = R32(c.esp + 0x10u);  // 0017B09B mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0017B09F push eax
    c.eax = R32(c.esp + 0x18u);  // 0017B0A0 mov eax, [esp+0x18]
    Push(c, c.edx);  // 0017B0A4 push edx
    c.edx = R32(c.esp + 0x14u);  // 0017B0A5 mov edx, [esp+0x14]
    Push(c, c.eax);  // 0017B0A9 push eax
    Push(c, c.ecx);  // 0017B0AA push ecx
    Push(c, c.edx);  // 0017B0AB push edx
    CallAt(c, R32(0x92216Cu), 0x0017B0B2);  // 0017B0AC call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0017B0B2 add esp, 0x18
    return Ret(c);  // 0017B0B5 ret
}

// ScrTable_GetOrAdd1C (0017C080): finds key n in a script table (0x11DB70) or adds a new zeroed 0x1C-byte entry (0x2FB3D0, 0x11EA10); returns its first word
void ScrTable_GetOrAdd1C(X86Context& c) {
    c.esp = c.esp - 0x1Cu;  // 0017C080 sub esp, 0x1C
    Push(c, c.ebx);  // 0017C083 push ebx
    Push(c, c.ebp);  // 0017C084 push ebp
    c.ebp = R32(c.esp + 0x28u);  // 0017C085 mov ebp, [esp+0x28]
    Push(c, c.esi);  // 0017C089 push esi
    Push(c, c.ebp);  // 0017C08A push ebp
    c.ebx = c.ecx;  // 0017C08B mov ebx, ecx
    CallAt(c, 0x0011DB70, 0x0017C092);  // 0017C08D call 0x0011DB70
    c.esi = 0u;  // 0017C092 xor esi, esi
    if (c.eax == c.esi) {  // 0017C096 jnz 0x0017C0F2
        Push(c, 0x4u);  // 0017C098 push 0x04
        Push(c, 0x1Cu);  // 0017C09A push 0x1C
        W32(c.esp + 0x14u, c.esi);  // 0017C09C mov [esp+0x14], esi
        W32(c.esp + 0x18u, c.esi);  // 0017C0A0 mov [esp+0x18], esi
        W32(c.esp + 0x1Cu, c.esi);  // 0017C0A4 mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.esi);  // 0017C0A8 mov [esp+0x20], esi
        W32(c.esp + 0x24u, c.esi);  // 0017C0AC mov [esp+0x24], esi
        W32(c.esp + 0x28u, c.esi);  // 0017C0B0 mov [esp+0x28], esi
        W32(c.esp + 0x2Cu, c.esi);  // 0017C0B4 mov [esp+0x2C], esi
        CallAt(c, 0x002FB3D0, 0x0017C0BD);  // 0017C0B8 call 0x002FB3D0
        c.esp = c.esp + 0x8u;  // 0017C0BD add esp, 0x08
        if (c.eax != c.esi) {  // 0017C0C2 jz 0x0017C0E7
            Push(c, c.edi);  // 0017C0C4 push edi
            c.edi = c.eax;  // 0017C0C5 mov edi, eax
            c.ecx = 0x7u;  // 0017C0C7 mov ecx, 0x07
            c.esi = c.esp + 0x10u;  // 0017C0CC lea esi, [esp+0x10]
            x86_rep_movs(c, kernel::g_base, 4);  // 0017C0D0 rep movsd
            c.edi = Pop(c);  // 0017C0D2 pop edi
            Push(c, c.eax);  // 0017C0D3 push eax
            Push(c, c.ebp);  // 0017C0D4 push ebp
            c.ecx = c.ebx;  // 0017C0D5 mov ecx, ebx
            CallAt(c, 0x0011EA10, 0x0017C0DC);  // 0017C0D7 call 0x0011EA10
            c.eax = R32(c.eax);  // 0017C0DC mov eax, [eax]
            c.esi = Pop(c);  // 0017C0DE pop esi
            c.ebp = Pop(c);  // 0017C0DF pop ebp
            c.ebx = Pop(c);  // 0017C0E0 pop ebx
            c.esp = c.esp + 0x1Cu;  // 0017C0E1 add esp, 0x1C
            return Ret(c, 0x4);  // 0017C0E4 ret 0x04
        }
        c.eax = 0u;  // 0017C0E7 xor eax, eax
        Push(c, c.eax);  // 0017C0E9 push eax
        Push(c, c.ebp);  // 0017C0EA push ebp
        c.ecx = c.ebx;  // 0017C0EB mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x0017C0F2);  // 0017C0ED call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0017C0F2 mov eax, [eax]
    c.esi = Pop(c);  // 0017C0F4 pop esi
    c.ebp = Pop(c);  // 0017C0F5 pop ebp
    c.ebx = Pop(c);  // 0017C0F6 pop ebx
    c.esp = c.esp + 0x1Cu;  // 0017C0F7 add esp, 0x1C
    return Ret(c, 0x4);  // 0017C0FA ret 0x04
}

// ScrTable_GetOrAdd_17C200 (0017C280): finds key n in a script table (0x11DB70) or adds an empty entry (0x17C200); returns its first word
void ScrTable_GetOrAdd_17C200(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0017C280 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0017C286 push 0xFFFFFFFF
    Push(c, 0x36F418u);  // 0017C288 push 0x36F418
    Push(c, c.eax);  // 0017C28D push eax
    W32(c.fs_base, c.esp);  // 0017C28E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0017C295 sub esp, 0x0C
    Push(c, c.esi);  // 0017C298 push esi
    Push(c, c.edi);  // 0017C299 push edi
    c.edi = R32(c.esp + 0x24u);  // 0017C29A mov edi, [esp+0x24]
    Push(c, c.edi);  // 0017C29E push edi
    c.esi = c.ecx;  // 0017C29F mov esi, ecx
    CallAt(c, 0x0011DB70, 0x0017C2A6);  // 0017C2A1 call 0x0011DB70
    c.ecx = 0u;  // 0017C2A6 xor ecx, ecx
    if (c.eax == c.ecx) {  // 0017C2AA jnz 0x0017C2C9
        W32(c.esp + 0x8u, c.ecx);  // 0017C2AC mov [esp+0x08], ecx
        W32(c.esp + 0xCu, c.ecx);  // 0017C2B0 mov [esp+0x0C], ecx
        W32(c.esp + 0x10u, c.ecx);  // 0017C2B4 mov [esp+0x10], ecx
        c.eax = c.esp + 0x8u;  // 0017C2B8 lea eax, [esp+0x08]
        Push(c, c.eax);  // 0017C2BC push eax
        W32(c.esp + 0x20u, c.ecx);  // 0017C2BD mov [esp+0x20], ecx
        Push(c, c.edi);  // 0017C2C1 push edi
        c.ecx = c.esi;  // 0017C2C2 mov ecx, esi
        CallAt(c, 0x0017C200, 0x0017C2C9);  // 0017C2C4 call 0x0017C200
    }
    c.ecx = R32(c.esp + 0x14u);  // 0017C2C9 mov ecx, [esp+0x14]
    c.eax = R32(c.eax);  // 0017C2CD mov eax, [eax]
    c.edi = Pop(c);  // 0017C2CF pop edi
    c.esi = Pop(c);  // 0017C2D0 pop esi
    W32(c.fs_base, c.ecx);  // 0017C2D1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0017C2D8 add esp, 0x18
    return Ret(c, 0x4);  // 0017C2DB ret 0x04
}

// ScrTable_GetCopy_45C410 (0017C2E0): finds key n in a script table (0x11DB70) and copies its entry to the result (0x45C410), or clears the result
void ScrTable_GetCopy_45C410(X86Context& c) {
    Push(c, c.ecx);  // 0017C2E0 push ecx
    c.eax = R32(c.esp + 0xCu);  // 0017C2E1 mov eax, [esp+0x0C]
    Push(c, c.edi);  // 0017C2E5 push edi
    c.edi = 0u;  // 0017C2E6 xor edi, edi
    Push(c, c.eax);  // 0017C2E8 push eax
    W32(c.esp + 0x8u, c.edi);  // 0017C2E9 mov [esp+0x08], edi
    CallAt(c, 0x0011DB70, 0x0017C2F2);  // 0017C2ED call 0x0011DB70
    if (c.eax != c.edi) {  // 0017C2F4 jz 0x0017C315
        c.eax = R32(c.eax);  // 0017C2F6 mov eax, [eax]
        Push(c, c.esi);  // 0017C2F8 push esi
        c.esi = R32(c.esp + 0x10u);  // 0017C2F9 mov esi, [esp+0x10]
        Push(c, c.eax);  // 0017C2FD push eax
        c.ecx = c.esi;  // 0017C2FE mov ecx, esi
        W32(c.esi, c.edi);  // 0017C300 mov [esi], edi
        W32(c.esi + 0x4u, c.edi);  // 0017C302 mov [esi+0x04], edi
        W32(c.esi + 0x8u, c.edi);  // 0017C305 mov [esi+0x08], edi
        CallAt(c, 0x0045C410, 0x0017C30D);  // 0017C308 call 0x0045C410
        c.eax = c.esi;  // 0017C30D mov eax, esi
        c.esi = Pop(c);  // 0017C30F pop esi
        c.edi = Pop(c);  // 0017C310 pop edi
        c.ecx = Pop(c);  // 0017C311 pop ecx
        return Ret(c, 0x8);  // 0017C312 ret 0x08
    }
    c.eax = R32(c.esp + 0xCu);  // 0017C315 mov eax, [esp+0x0C]
    W32(c.eax, c.edi);  // 0017C319 mov [eax], edi
    W32(c.eax + 0x4u, c.edi);  // 0017C31B mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.edi);  // 0017C31E mov [eax+0x08], edi
    c.edi = Pop(c);  // 0017C321 pop edi
    c.ecx = Pop(c);  // 0017C322 pop ecx
    return Ret(c, 0x8);  // 0017C323 ret 0x08
}

// ScrTable_GetCopy_45C7C0 (0017C3B0): finds key n in a script table (0x11DB70) and copies its entry to the result (0x45C7C0), or clears the result
void ScrTable_GetCopy_45C7C0(X86Context& c) {
    Push(c, c.ecx);  // 0017C3B0 push ecx
    c.eax = R32(c.esp + 0xCu);  // 0017C3B1 mov eax, [esp+0x0C]
    Push(c, c.edi);  // 0017C3B5 push edi
    c.edi = 0u;  // 0017C3B6 xor edi, edi
    Push(c, c.eax);  // 0017C3B8 push eax
    W32(c.esp + 0x8u, c.edi);  // 0017C3B9 mov [esp+0x08], edi
    CallAt(c, 0x0011DB70, 0x0017C3C2);  // 0017C3BD call 0x0011DB70
    if (c.eax != c.edi) {  // 0017C3C4 jz 0x0017C3E5
        c.eax = R32(c.eax);  // 0017C3C6 mov eax, [eax]
        Push(c, c.esi);  // 0017C3C8 push esi
        c.esi = R32(c.esp + 0x10u);  // 0017C3C9 mov esi, [esp+0x10]
        Push(c, c.eax);  // 0017C3CD push eax
        c.ecx = c.esi;  // 0017C3CE mov ecx, esi
        W32(c.esi, c.edi);  // 0017C3D0 mov [esi], edi
        W32(c.esi + 0x4u, c.edi);  // 0017C3D2 mov [esi+0x04], edi
        W32(c.esi + 0x8u, c.edi);  // 0017C3D5 mov [esi+0x08], edi
        CallAt(c, 0x0045C7C0, 0x0017C3DD);  // 0017C3D8 call 0x0045C7C0
        c.eax = c.esi;  // 0017C3DD mov eax, esi
        c.esi = Pop(c);  // 0017C3DF pop esi
        c.edi = Pop(c);  // 0017C3E0 pop edi
        c.ecx = Pop(c);  // 0017C3E1 pop ecx
        return Ret(c, 0x8);  // 0017C3E2 ret 0x08
    }
    c.eax = R32(c.esp + 0xCu);  // 0017C3E5 mov eax, [esp+0x0C]
    W32(c.eax, c.edi);  // 0017C3E9 mov [eax], edi
    W32(c.eax + 0x4u, c.edi);  // 0017C3EB mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.edi);  // 0017C3EE mov [eax+0x08], edi
    c.edi = Pop(c);  // 0017C3F1 pop edi
    c.ecx = Pop(c);  // 0017C3F2 pop ecx
    return Ret(c, 0x8);  // 0017C3F3 ret 0x08
}

// ScrTable_GetOrAdd_17C330 (0017C400): finds key n in a script table (0x11DB70) or adds an empty entry (0x17C330); returns its first word
void ScrTable_GetOrAdd_17C330(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0017C400 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0017C406 push 0xFFFFFFFF
    Push(c, 0x36F438u);  // 0017C408 push 0x36F438
    Push(c, c.eax);  // 0017C40D push eax
    W32(c.fs_base, c.esp);  // 0017C40E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0017C415 sub esp, 0x0C
    Push(c, c.esi);  // 0017C418 push esi
    Push(c, c.edi);  // 0017C419 push edi
    c.edi = R32(c.esp + 0x24u);  // 0017C41A mov edi, [esp+0x24]
    Push(c, c.edi);  // 0017C41E push edi
    c.esi = c.ecx;  // 0017C41F mov esi, ecx
    CallAt(c, 0x0011DB70, 0x0017C426);  // 0017C421 call 0x0011DB70
    c.ecx = 0u;  // 0017C426 xor ecx, ecx
    if (c.eax == c.ecx) {  // 0017C42A jnz 0x0017C449
        W32(c.esp + 0x8u, c.ecx);  // 0017C42C mov [esp+0x08], ecx
        W32(c.esp + 0xCu, c.ecx);  // 0017C430 mov [esp+0x0C], ecx
        W32(c.esp + 0x10u, c.ecx);  // 0017C434 mov [esp+0x10], ecx
        c.eax = c.esp + 0x8u;  // 0017C438 lea eax, [esp+0x08]
        Push(c, c.eax);  // 0017C43C push eax
        W32(c.esp + 0x20u, c.ecx);  // 0017C43D mov [esp+0x20], ecx
        Push(c, c.edi);  // 0017C441 push edi
        c.ecx = c.esi;  // 0017C442 mov ecx, esi
        CallAt(c, 0x0017C330, 0x0017C449);  // 0017C444 call 0x0017C330
    }
    c.ecx = R32(c.esp + 0x14u);  // 0017C449 mov ecx, [esp+0x14]
    c.eax = R32(c.eax);  // 0017C44D mov eax, [eax]
    c.edi = Pop(c);  // 0017C44F pop edi
    c.esi = Pop(c);  // 0017C450 pop esi
    W32(c.fs_base, c.ecx);  // 0017C451 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0017C458 add esp, 0x18
    return Ret(c, 0x4);  // 0017C45B ret 0x04
}

// ScrTable_GetCopy_45C860 (0017C4E0): finds key n in a script table (0x11DB70) and copies its entry to the result (0x45C860), or clears the result
void ScrTable_GetCopy_45C860(X86Context& c) {
    Push(c, c.ecx);  // 0017C4E0 push ecx
    c.eax = R32(c.esp + 0xCu);  // 0017C4E1 mov eax, [esp+0x0C]
    Push(c, c.edi);  // 0017C4E5 push edi
    c.edi = 0u;  // 0017C4E6 xor edi, edi
    Push(c, c.eax);  // 0017C4E8 push eax
    W32(c.esp + 0x8u, c.edi);  // 0017C4E9 mov [esp+0x08], edi
    CallAt(c, 0x0011DB70, 0x0017C4F2);  // 0017C4ED call 0x0011DB70
    if (c.eax != c.edi) {  // 0017C4F4 jz 0x0017C515
        c.eax = R32(c.eax);  // 0017C4F6 mov eax, [eax]
        Push(c, c.esi);  // 0017C4F8 push esi
        c.esi = R32(c.esp + 0x10u);  // 0017C4F9 mov esi, [esp+0x10]
        Push(c, c.eax);  // 0017C4FD push eax
        c.ecx = c.esi;  // 0017C4FE mov ecx, esi
        W32(c.esi, c.edi);  // 0017C500 mov [esi], edi
        W32(c.esi + 0x4u, c.edi);  // 0017C502 mov [esi+0x04], edi
        W32(c.esi + 0x8u, c.edi);  // 0017C505 mov [esi+0x08], edi
        CallAt(c, 0x0045C860, 0x0017C50D);  // 0017C508 call 0x0045C860
        c.eax = c.esi;  // 0017C50D mov eax, esi
        c.esi = Pop(c);  // 0017C50F pop esi
        c.edi = Pop(c);  // 0017C510 pop edi
        c.ecx = Pop(c);  // 0017C511 pop ecx
        return Ret(c, 0x8);  // 0017C512 ret 0x08
    }
    c.eax = R32(c.esp + 0xCu);  // 0017C515 mov eax, [esp+0x0C]
    W32(c.eax, c.edi);  // 0017C519 mov [eax], edi
    W32(c.eax + 0x4u, c.edi);  // 0017C51B mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.edi);  // 0017C51E mov [eax+0x08], edi
    c.edi = Pop(c);  // 0017C521 pop edi
    c.ecx = Pop(c);  // 0017C522 pop ecx
    return Ret(c, 0x8);  // 0017C523 ret 0x08
}

// ScrTable_GetOrAdd_17C460 (0017C530): finds key n in a script table (0x11DB70) or adds an empty entry (0x17C460); returns its first word
void ScrTable_GetOrAdd_17C460(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0017C530 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0017C536 push 0xFFFFFFFF
    Push(c, 0x36F458u);  // 0017C538 push 0x36F458
    Push(c, c.eax);  // 0017C53D push eax
    W32(c.fs_base, c.esp);  // 0017C53E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0017C545 sub esp, 0x0C
    Push(c, c.esi);  // 0017C548 push esi
    Push(c, c.edi);  // 0017C549 push edi
    c.edi = R32(c.esp + 0x24u);  // 0017C54A mov edi, [esp+0x24]
    Push(c, c.edi);  // 0017C54E push edi
    c.esi = c.ecx;  // 0017C54F mov esi, ecx
    CallAt(c, 0x0011DB70, 0x0017C556);  // 0017C551 call 0x0011DB70
    c.ecx = 0u;  // 0017C556 xor ecx, ecx
    if (c.eax == c.ecx) {  // 0017C55A jnz 0x0017C579
        W32(c.esp + 0x8u, c.ecx);  // 0017C55C mov [esp+0x08], ecx
        W32(c.esp + 0xCu, c.ecx);  // 0017C560 mov [esp+0x0C], ecx
        W32(c.esp + 0x10u, c.ecx);  // 0017C564 mov [esp+0x10], ecx
        c.eax = c.esp + 0x8u;  // 0017C568 lea eax, [esp+0x08]
        Push(c, c.eax);  // 0017C56C push eax
        W32(c.esp + 0x20u, c.ecx);  // 0017C56D mov [esp+0x20], ecx
        Push(c, c.edi);  // 0017C571 push edi
        c.ecx = c.esi;  // 0017C572 mov ecx, esi
        CallAt(c, 0x0017C460, 0x0017C579);  // 0017C574 call 0x0017C460
    }
    c.ecx = R32(c.esp + 0x14u);  // 0017C579 mov ecx, [esp+0x14]
    c.eax = R32(c.eax);  // 0017C57D mov eax, [eax]
    c.edi = Pop(c);  // 0017C57F pop edi
    c.esi = Pop(c);  // 0017C580 pop esi
    W32(c.fs_base, c.ecx);  // 0017C581 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0017C588 add esp, 0x18
    return Ret(c, 0x4);  // 0017C58B ret 0x04
}

// ScrTable_GetCopy_45C8E0 (0017C610): finds key n in a script table (0x11DB70) and copies its entry to the result (0x45C8E0), or clears the result
void ScrTable_GetCopy_45C8E0(X86Context& c) {
    Push(c, c.ecx);  // 0017C610 push ecx
    c.eax = R32(c.esp + 0xCu);  // 0017C611 mov eax, [esp+0x0C]
    Push(c, c.edi);  // 0017C615 push edi
    c.edi = 0u;  // 0017C616 xor edi, edi
    Push(c, c.eax);  // 0017C618 push eax
    W32(c.esp + 0x8u, c.edi);  // 0017C619 mov [esp+0x08], edi
    CallAt(c, 0x0011DB70, 0x0017C622);  // 0017C61D call 0x0011DB70
    if (c.eax != c.edi) {  // 0017C624 jz 0x0017C645
        c.eax = R32(c.eax);  // 0017C626 mov eax, [eax]
        Push(c, c.esi);  // 0017C628 push esi
        c.esi = R32(c.esp + 0x10u);  // 0017C629 mov esi, [esp+0x10]
        Push(c, c.eax);  // 0017C62D push eax
        c.ecx = c.esi;  // 0017C62E mov ecx, esi
        W32(c.esi, c.edi);  // 0017C630 mov [esi], edi
        W32(c.esi + 0x4u, c.edi);  // 0017C632 mov [esi+0x04], edi
        W32(c.esi + 0x8u, c.edi);  // 0017C635 mov [esi+0x08], edi
        CallAt(c, 0x0045C8E0, 0x0017C63D);  // 0017C638 call 0x0045C8E0
        c.eax = c.esi;  // 0017C63D mov eax, esi
        c.esi = Pop(c);  // 0017C63F pop esi
        c.edi = Pop(c);  // 0017C640 pop edi
        c.ecx = Pop(c);  // 0017C641 pop ecx
        return Ret(c, 0x8);  // 0017C642 ret 0x08
    }
    c.eax = R32(c.esp + 0xCu);  // 0017C645 mov eax, [esp+0x0C]
    W32(c.eax, c.edi);  // 0017C649 mov [eax], edi
    W32(c.eax + 0x4u, c.edi);  // 0017C64B mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.edi);  // 0017C64E mov [eax+0x08], edi
    c.edi = Pop(c);  // 0017C651 pop edi
    c.ecx = Pop(c);  // 0017C652 pop ecx
    return Ret(c, 0x8);  // 0017C653 ret 0x08
}

// ScrTable_GetOrAdd_17C590 (0017C660): finds key n in a script table (0x11DB70) or adds an empty entry (0x17C590); returns its first word
void ScrTable_GetOrAdd_17C590(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0017C660 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0017C666 push 0xFFFFFFFF
    Push(c, 0x36F498u);  // 0017C668 push 0x36F498
    Push(c, c.eax);  // 0017C66D push eax
    W32(c.fs_base, c.esp);  // 0017C66E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0017C675 sub esp, 0x0C
    Push(c, c.esi);  // 0017C678 push esi
    Push(c, c.edi);  // 0017C679 push edi
    c.edi = R32(c.esp + 0x24u);  // 0017C67A mov edi, [esp+0x24]
    Push(c, c.edi);  // 0017C67E push edi
    c.esi = c.ecx;  // 0017C67F mov esi, ecx
    CallAt(c, 0x0011DB70, 0x0017C686);  // 0017C681 call 0x0011DB70
    c.ecx = 0u;  // 0017C686 xor ecx, ecx
    if (c.eax == c.ecx) {  // 0017C68A jnz 0x0017C6A9
        W32(c.esp + 0x8u, c.ecx);  // 0017C68C mov [esp+0x08], ecx
        W32(c.esp + 0xCu, c.ecx);  // 0017C690 mov [esp+0x0C], ecx
        W32(c.esp + 0x10u, c.ecx);  // 0017C694 mov [esp+0x10], ecx
        c.eax = c.esp + 0x8u;  // 0017C698 lea eax, [esp+0x08]
        Push(c, c.eax);  // 0017C69C push eax
        W32(c.esp + 0x20u, c.ecx);  // 0017C69D mov [esp+0x20], ecx
        Push(c, c.edi);  // 0017C6A1 push edi
        c.ecx = c.esi;  // 0017C6A2 mov ecx, esi
        CallAt(c, 0x0017C590, 0x0017C6A9);  // 0017C6A4 call 0x0017C590
    }
    c.ecx = R32(c.esp + 0x14u);  // 0017C6A9 mov ecx, [esp+0x14]
    c.eax = R32(c.eax);  // 0017C6AD mov eax, [eax]
    c.edi = Pop(c);  // 0017C6AF pop edi
    c.esi = Pop(c);  // 0017C6B0 pop esi
    W32(c.fs_base, c.ecx);  // 0017C6B1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0017C6B8 add esp, 0x18
    return Ret(c, 0x4);  // 0017C6BB ret 0x04
}

// ScrTable_GetOrAdd_17C100 (0017C6C0): finds key n in a script table (0x11DB70) or adds an empty entry (0x17C100); returns its first word
void ScrTable_GetOrAdd_17C100(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0017C6C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0017C6C6 push 0xFFFFFFFF
    Push(c, 0x36F4B8u);  // 0017C6C8 push 0x36F4B8
    Push(c, c.eax);  // 0017C6CD push eax
    W32(c.fs_base, c.esp);  // 0017C6CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0017C6D5 sub esp, 0x0C
    Push(c, c.esi);  // 0017C6D8 push esi
    Push(c, c.edi);  // 0017C6D9 push edi
    c.edi = R32(c.esp + 0x24u);  // 0017C6DA mov edi, [esp+0x24]
    Push(c, c.edi);  // 0017C6DE push edi
    c.esi = c.ecx;  // 0017C6DF mov esi, ecx
    CallAt(c, 0x0011DB70, 0x0017C6E6);  // 0017C6E1 call 0x0011DB70
    c.ecx = 0u;  // 0017C6E6 xor ecx, ecx
    if (c.eax == c.ecx) {  // 0017C6EA jnz 0x0017C709
        W32(c.esp + 0x8u, c.ecx);  // 0017C6EC mov [esp+0x08], ecx
        W32(c.esp + 0xCu, c.ecx);  // 0017C6F0 mov [esp+0x0C], ecx
        W32(c.esp + 0x10u, c.ecx);  // 0017C6F4 mov [esp+0x10], ecx
        c.eax = c.esp + 0x8u;  // 0017C6F8 lea eax, [esp+0x08]
        Push(c, c.eax);  // 0017C6FC push eax
        W32(c.esp + 0x20u, c.ecx);  // 0017C6FD mov [esp+0x20], ecx
        Push(c, c.edi);  // 0017C701 push edi
        c.ecx = c.esi;  // 0017C702 mov ecx, esi
        CallAt(c, 0x0017C100, 0x0017C709);  // 0017C704 call 0x0017C100
    }
    c.ecx = R32(c.esp + 0x14u);  // 0017C709 mov ecx, [esp+0x14]
    c.eax = R32(c.eax);  // 0017C70D mov eax, [eax]
    c.edi = Pop(c);  // 0017C70F pop edi
    c.esi = Pop(c);  // 0017C710 pop esi
    W32(c.fs_base, c.ecx);  // 0017C711 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0017C718 add esp, 0x18
    return Ret(c, 0x4);  // 0017C71B ret 0x04
}

// ScrTable_GetCopy_17BB40 (0017C720): finds key n in a script table (0x11DB70) and copies its entry to the result (0x17BB40), or clears the result
void ScrTable_GetCopy_17BB40(X86Context& c) {
    Push(c, c.ecx);  // 0017C720 push ecx
    c.eax = R32(c.esp + 0xCu);  // 0017C721 mov eax, [esp+0x0C]
    Push(c, c.edi);  // 0017C725 push edi
    c.edi = 0u;  // 0017C726 xor edi, edi
    Push(c, c.eax);  // 0017C728 push eax
    W32(c.esp + 0x8u, c.edi);  // 0017C729 mov [esp+0x08], edi
    CallAt(c, 0x0011DB70, 0x0017C732);  // 0017C72D call 0x0011DB70
    if (c.eax != c.edi) {  // 0017C734 jz 0x0017C755
        c.eax = R32(c.eax);  // 0017C736 mov eax, [eax]
        Push(c, c.esi);  // 0017C738 push esi
        c.esi = R32(c.esp + 0x10u);  // 0017C739 mov esi, [esp+0x10]
        Push(c, c.eax);  // 0017C73D push eax
        c.ecx = c.esi;  // 0017C73E mov ecx, esi
        W32(c.esi, c.edi);  // 0017C740 mov [esi], edi
        W32(c.esi + 0x4u, c.edi);  // 0017C742 mov [esi+0x04], edi
        W32(c.esi + 0x8u, c.edi);  // 0017C745 mov [esi+0x08], edi
        CallAt(c, 0x0017BB40, 0x0017C74D);  // 0017C748 call 0x0017BB40
        c.eax = c.esi;  // 0017C74D mov eax, esi
        c.esi = Pop(c);  // 0017C74F pop esi
        c.edi = Pop(c);  // 0017C750 pop edi
        c.ecx = Pop(c);  // 0017C751 pop ecx
        return Ret(c, 0x8);  // 0017C752 ret 0x08
    }
    c.eax = R32(c.esp + 0xCu);  // 0017C755 mov eax, [esp+0x0C]
    W32(c.eax, c.edi);  // 0017C759 mov [eax], edi
    W32(c.eax + 0x4u, c.edi);  // 0017C75B mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.edi);  // 0017C75E mov [eax+0x08], edi
    c.edi = Pop(c);  // 0017C761 pop edi
    c.ecx = Pop(c);  // 0017C762 pop ecx
    return Ret(c, 0x8);  // 0017C763 ret 0x08
}
}  // namespace
DECOMP_FUNC(0017B050) { decomp::ScrFunctor824458_Start(ctx); }
DECOMP_FUNC(0017C080) { decomp::ScrTable_GetOrAdd1C(ctx); }
DECOMP_FUNC(0017C280) { decomp::ScrTable_GetOrAdd_17C200(ctx); }
DECOMP_FUNC(0017C2E0) { decomp::ScrTable_GetCopy_45C410(ctx); }
DECOMP_FUNC(0017C3B0) { decomp::ScrTable_GetCopy_45C7C0(ctx); }
DECOMP_FUNC(0017C400) { decomp::ScrTable_GetOrAdd_17C330(ctx); }
DECOMP_FUNC(0017C4E0) { decomp::ScrTable_GetCopy_45C860(ctx); }
DECOMP_FUNC(0017C530) { decomp::ScrTable_GetOrAdd_17C460(ctx); }
DECOMP_FUNC(0017C610) { decomp::ScrTable_GetCopy_45C8E0(ctx); }
DECOMP_FUNC(0017C660) { decomp::ScrTable_GetOrAdd_17C590(ctx); }
DECOMP_FUNC(0017C6C0) { decomp::ScrTable_GetOrAdd_17C100(ctx); }
DECOMP_FUNC(0017C720) { decomp::ScrTable_GetCopy_17BB40(ctx); }

// ---- from a3_r11.cpp ----
// Empty functions (ret only) that nothing in the game refers to, in 0x220000-0x2F3FFF (batch r11),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r11.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
//
// Every function here is a bare ret: an empty function that nothing in the game's code or data refers to (no call,
// no jump, no table entry holds its address), left over from the libraries and source files linked in. Its role
// cannot be told, so each is named by its module (from the decompiled functions around it) and its address.
namespace decomp {
namespace {

using namespace decomp::regs;

// VM_EmptyUnused_2A85A0 (002A85A0)
void VM_EmptyUnused_2A85A0(X86Context& c) {
    return Ret(c);
}

// VM_EmptyUnused_2A85B0 (002A85B0)
void VM_EmptyUnused_2A85B0(X86Context& c) {
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002A85A0) { decomp::VM_EmptyUnused_2A85A0(ctx); }
DECOMP_FUNC(002A85B0) { decomp::VM_EmptyUnused_2A85B0(ctx); }

// ---- from a3_r16.cpp ----
// agent 3, batch r16: vehicle spawn, stream, file system, sound, script and server reload functions,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r16.h, autotest.py) and in play where reached.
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

// Scr_FindBroFunc (002BA440): best name from what it does: the script node's (edi) name (+0x3C, text at +6) hashed
// (Com_HashKeyNoCase) and looked up in the 52 "BroFunc" entries (0x927170: hash, function); the function stored at
// +0x40, else "BroFunc: %s, NOT FOUND" formatted (into a buffer nothing reads), 0 stored there and 0 written to *ebx
// when ebx is set (in: EDI, EBX)
void Scr_FindBroFunc(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.edi + 0x3Cu);
    c.esp = c.esp - 0x80u;
    if (c.eax == 0) goto loc_002BA491;
    ua = c.eax;
    Push(c, c.esi);
    if (ua != 0) {
        c.esi = c.eax + 0x6u;
        goto loc_002BA459;
    }
    c.esi = 0u;
loc_002BA459:
    c.edx = c.esi;
    CallAt(c, 0x00292FE0, 0x002BA460);
    c.edx = 0x927170u;
    c.ecx = 0u;
loc_002BA467:
    if (c.eax == R32(c.edx)) goto loc_002BA4A2;
    c.ecx = c.ecx + 1u;
    c.edx = c.edx + 0x8u;
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_002BA467;
    Push(c, c.esi);
    c.eax = c.esp + 0x8u;
    Push(c, 0x832320u);
    Push(c, c.eax);
    CallAt(c, 0x001EE901, 0x002BA484);
    c.esp = c.esp + 0xCu;
    c.edx = 0u;
loc_002BA489:
    ua = c.edx;
    c.esi = Pop(c);
    W32(c.edi + 0x40u, c.edx);
    if (ua != 0) goto loc_002BA49B;
loc_002BA491:
    if (c.ebx == 0) goto loc_002BA49B;
    W32(c.ebx, 0x0u);
loc_002BA49B:
    c.esp = c.esp + 0x80u;
    return Ret(c);
loc_002BA4A2:
    c.edx = R32(c.edx + 0x4u);
    goto loc_002BA489;
}
}  // namespace
}  // namespace
DECOMP_FUNC(002BA440) { decomp::Scr_FindBroFunc(ctx); }

// ---- from eng_small6.cpp ----
// Small engine helpers (messages, parsing, keys, client, script, animation and text) in 0x2A0000-0x2F3FFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small6.h, autotest.py) and in play.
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

// Scr_ReadStringTable (002AEA60): with a 0x4004-byte frame (_chkstk), when bx is set a table read (0x28FB0 of
// 0x264); returns 0
void Scr_ReadStringTable(X86Context& c) {
    c.eax = 0x4004u;
    CallAt(c, 0x001F0FB0, 0x002AEA6A);
    Push(c, c.ebx);
    c.ebx = c.ecx;
    if ((c.ebx & 0xFFFF) != 0) {
        Push(c, c.esi);
        Push(c, 0x264u);
        c.esi = c.esp + 0xCu;
        W32(c.esp + 0xCu, 0x0u);
        CallAt(c, 0x00028FB0, 0x002AEA89);
        c.esp = c.esp + 0x4u;
        c.esi = Pop(c);
    }
    c.eax = 0u;
    c.ebx = Pop(c);
    c.esp = c.esp + 0x4004u;
    return Ret(c);
}

// Scr_NotifyEntityOfSound (002BD9C0): when a sound's (ecx) entity handle (+0x20, serial checked) is live and it has
// a notify (+0x2C), the entity notified (Scr_Notify) (in: ECX)
void Scr_NotifyEntityOfSound(X86Context& c) {
    c.edx = R32(c.ecx + 0x20u);
    c.eax = c.edx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002BD9FD;
    Push(c, c.esi);
    c.esi = R32(c.eax * 8 + 0x97A96Cu);
    c.edx = c.edx >> 12u;
    if (c.edx != c.esi) goto loc_002BD9FC;
    c.eax = R32(c.eax * 8 + 0x97A968u);
    if (c.eax == 0) goto loc_002BD9FC;
    c.edx = R32(c.ecx + 0x2Cu);
    if (c.edx == 0) goto loc_002BD9FC;
    c.ecx = c.edx;
    Push(c, c.ecx);
    c.esi = c.eax;
    CallAt(c, 0x002B75C0, 0x002BD9FC);
loc_002BD9FC:
    c.esi = Pop(c);
loc_002BD9FD:
    return Ret(c);
}

// Scr_LinkWaitNode (002BE290): the entity's (edi) wait list made when missing (SmallHeap_Alloc,
// Scr_LinkEntityWaitList) and the node esi linked at its tail, its count raised (in: EDI, ESI)
void Scr_LinkWaitNode(X86Context& c) {
    c.eax = R32(c.edi + 0x230u);
    if (c.eax != 0) goto loc_002BE2BE;
    c.ecx = R32(0x95F570u);
    Push(c, 0x0u);
    Push(c, 0x2Cu);
    CallAt(c, 0x00044850, 0x002BE2A9);
    if (c.eax != 0) {
        c.ecx = c.edi;
        CallAt(c, 0x002980F0, 0x002BE2B4);
        goto loc_002BE2B8;
    }
    c.eax = 0u;
loc_002BE2B8:
    W32(c.edi + 0x230u, c.eax);
loc_002BE2BE:
    c.eax = R32(c.edi + 0x230u);
    c.eax = c.eax + 0xCu;
    c.ecx = c.eax + 0x8u;
    W32(c.esi, c.ecx);
    c.ecx = R32(c.eax + 0xCu);
    W32(c.esi + 0x4u, c.ecx);
    W32(c.ecx, c.esi);
    c.ecx = R32(c.eax);
    c.ecx = c.ecx + 1u;
    W32(c.eax + 0xCu, c.esi);
    W32(c.eax, c.ecx);
    return Ret(c);
}

// Scr_ClearStringSets_CA9C0 (002CA9C0): Scr_ClearStringSets of 0x95FE70 from 0
void Scr_ClearStringSets_CA9C0(X86Context& c) {
    Push(c, c.ebx);
    Push(c, 0x0u);
    c.ebx = 0x95FE70u;
    CallAt(c, 0x002C5AC0, 0x002CA9CD);
    c.ebx = Pop(c);
    return Ret(c);
}

// Scr_ClearStringSets_CA9D0 (002CA9D0): Scr_ClearStringSets of 0x95FE70 from 0
void Scr_ClearStringSets_CA9D0(X86Context& c) {
    Push(c, c.ebx);
    Push(c, 0x0u);
    c.ebx = 0x95FE70u;
    CallAt(c, 0x002C5AC0, 0x002CA9DD);
    c.ebx = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002AEA60) { decomp::Scr_ReadStringTable(ctx); }
DECOMP_FUNC(002BD9C0) { decomp::Scr_NotifyEntityOfSound(ctx); }
DECOMP_FUNC(002BE290) { decomp::Scr_LinkWaitNode(ctx); }
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// Scr_NotifyPlayer_837560 (002C3690): the player (0x95F534 +8) notified (Scr_Notify) of the name 0x837560
static void Scr_NotifyPlayer_837560(X86Context& c) {
    c.eax = R32(0x95F534u);  // 002C3690 mov eax, [0x0095F534]
    Push(c, c.esi);  // 002C3695 push esi
    c.esi = R32(c.eax + 0x8u);  // 002C3696 mov esi, [eax+0x08]
    if (c.esi != 0) {  // 002C369B jz 0x002C36AD
        c.edx = 0x837560u;  // 002C369D mov edx, 0x837560
        CallAt(c, 0x00292FE0, 0x002C36A7);  // 002C36A2 call 0x00292FE0
        Push(c, c.eax);  // 002C36A7 push eax
        CallAt(c, 0x002B75C0, 0x002C36AD);  // 002C36A8 call 0x002B75C0
    }
    c.esi = Pop(c);  // 002C36AD pop esi
    return Ret(c);  // 002C36AE ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002C3690) { decomp::exact::Scr_NotifyPlayer_837560(ctx); }
namespace decomp::exact {
// Scr_NotifyPlayer_837570 (002C36B0): the player (0x95F534 +8) notified (Scr_Notify) of the name 0x837570
static void Scr_NotifyPlayer_837570(X86Context& c) {
    c.eax = R32(0x95F534u);  // 002C36B0 mov eax, [0x0095F534]
    Push(c, c.esi);  // 002C36B5 push esi
    c.esi = R32(c.eax + 0x8u);  // 002C36B6 mov esi, [eax+0x08]
    if (c.esi != 0) {  // 002C36BB jz 0x002C36CD
        c.edx = 0x837570u;  // 002C36BD mov edx, 0x837570
        CallAt(c, 0x00292FE0, 0x002C36C7);  // 002C36C2 call 0x00292FE0
        Push(c, c.eax);  // 002C36C7 push eax
        CallAt(c, 0x002B75C0, 0x002C36CD);  // 002C36C8 call 0x002B75C0
    }
    c.esi = Pop(c);  // 002C36CD pop esi
    return Ret(c);  // 002C36CE ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002C36B0) { decomp::exact::Scr_NotifyPlayer_837570(ctx); }
DECOMP_FUNC(002CA9C0) { decomp::Scr_ClearStringSets_CA9C0(ctx); }
DECOMP_FUNC(002CA9D0) { decomp::Scr_ClearStringSets_CA9D0(ctx); }

// ---- from g_small6.cpp ----
// Small actor, physics, vehicle, renderer, effects and game entity helpers in 0x200000-0x26FFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_small6.h, autotest.py) and in play.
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

// Scr_FreeStringThunk (0024B080): 0x28FB0 called with eax
void Scr_FreeStringThunk(X86Context& c) {
    Push(c, c.eax);
    CallAt(c, 0x00028FB0, 0x0024B086);
    c.ecx = Pop(c);
    return Ret(c);
}

// Scr_SetStringCopy (0024B090): a script string copied (ScriptString_Copy) from eax into a temporary and passed with
// the argument to 0x28EF0 (ret 4)
void Scr_SetStringCopy(X86Context& c) {
    Push(c, c.ecx);
    c.ecx = c.esp;
    Push(c, c.eax);
    CallAt(c, 0x0011D5E0, 0x0024B099);
    c.ecx = R32(c.esp + 0x8u);
    Push(c, c.ecx);
    CallAt(c, 0x00028EF0, 0x0024B0A3);
    c.esp = c.esp + 0x8u;
    return Ret(c, 0x4);
}

// Scr_MakeNamedString (002547D0): the name (esi) hashed (Com_HashKeyNoCase) and, when it is a name, added to the
// name map (NameMap_Insert); the hash stored at edi, which is returned (in: ESI, EDI)
void Scr_MakeNamedString(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);
    c.edx = c.esi;
    CallAt(c, 0x00292FE0, 0x002547D8);
    ua = c.esi;
    c.ebx = c.eax;
    if (ua != 0) {
        Push(c, c.esi);
        CallAt(c, 0x002F5470, 0x002547E4);
        Push(c, c.esi);
        Push(c, c.eax);
        CallAt(c, 0x00300B30, 0x002547EB);
        c.esp = c.esp + 0xCu;
    }
    W32(c.edi, c.ebx);
    c.eax = c.edi;
    c.ebx = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(0024B080) { decomp::Scr_FreeStringThunk(ctx); }
DECOMP_FUNC(0024B090) { decomp::Scr_SetStringCopy(ctx); }
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// Scr_CallWithArg_24D5D0 (0024D5D0): 0x28F60 called with ecx and the argument (ret 4)
static void Scr_CallWithArg_24D5D0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0024D5D0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0024D5D4 push eax
    Push(c, c.ecx);  // 0024D5D5 push ecx
    CallAt(c, 0x00028F60, 0x0024D5DB);  // 0024D5D6 call 0x00028F60
    c.esp = c.esp + 0x8u;  // 0024D5DB add esp, 0x08
    return Ret(c, 0x4);  // 0024D5DE ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(0024D5D0) { decomp::exact::Scr_CallWithArg_24D5D0(ctx); }
DECOMP_FUNC(002547D0) { decomp::Scr_MakeNamedString(ctx); }

// ---- from qcom_small6.cpp ----
// Small memory context, stream, common, math and cvar helpers in 0x28C000-0x29FFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/qcom_small6.h, autotest.py) and in play.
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

// Scr_AddWaitEntry (0029AD00): a 0x14-byte entry allocated from the small heap (0x95F56C) with the two arguments,
// and linked at the tail of the list at esi+0x14, its count raised (ret 8) (in: ESI)
void Scr_AddWaitEntry(X86Context& c) {
    c.ecx = R32(0x95F56Cu);
    Push(c, 0x0u);
    Push(c, 0x14u);
    CallAt(c, 0x00044850, 0x0029AD0F);
    if (c.eax != 0) {
        c.ecx = R32(c.esp + 0x4u);
        c.ecx = R32(c.ecx);
        c.edx = R32(c.esp + 0x8u);
        W32(c.eax, 0x0u);
        W32(c.eax + 0x4u, 0x0u);
        W32(c.eax + 0x8u, c.ecx);
        W32(c.eax + 0xCu, c.edx);
        W32(c.eax + 0x10u, 0x0u);
        goto loc_0029AD3B;
    }
    c.eax = 0u;
loc_0029AD3B:
    c.ecx = c.esi + 0x14u;
    W32(c.eax, c.ecx);
    c.ecx = R32(c.esi + 0x18u);
    W32(c.eax + 0x4u, c.ecx);
    W32(c.ecx, c.eax);
    W32(c.esi + 0x18u, c.eax);
    W32(c.esi + 0xCu, R32(c.esi + 0xCu) + 1u);
    return Ret(c, 0x8);
}
}  // namespace
}  // namespace
DECOMP_FUNC(0029AD00) { decomp::Scr_AddWaitEntry(ctx); }

// ---- from scr_misc_api.cpp ----
// Game script interface functions (agent 1, round 24): weapons by name, level changes, client names, queued
// script events and waits on entities, objectives, noclip, players' ammo and teleport, shakes and rumbles, hud
// timers, key bindings, hint strings, tracers, game messages, sounds, entity anims (goal weights, knobs, blends),
// models, bounds, contents and links, from the table the game's script interface fills at 0x302xxx-0x30bxxx (after
// those of scr_game_api.cpp and scr_ent_api.cpp).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Entity handles hold the entity's index in the
// low 12 bits (below 0x540) and the slot's serial above, checked against the table at 0x97a968 (entity, serial).
// Script strings hold a pointer to their rep, whose text starts at +6.
namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST_scr_misc_api(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
}  // namespace

// ScrEvent_QueueFloat (002FBBA0): a queued script event (0x14 bytes from the small heap [0x95f56c]) holding an argument object with a float (vtable 0x831810), appended to the event list 0x8dd200 (count 0x8dd1f8)
void ScrEvent_QueueFloat(X86Context& c) {
    c.ecx = R32(0x95F56Cu);  // 002FBBA0 mov ecx, [0x0095F56C]
    Push(c, c.esi);  // 002FBBA6 push esi
    Push(c, 0x0u);  // 002FBBA7 push 0x00
    Push(c, 0x14u);  // 002FBBA9 push 0x14
    CallAt(c, 0x00044850, 0x002FBBB0);  // 002FBBAB call 0x00044850
    c.esi = c.eax;  // 002FBBB0 mov esi, eax
    if (c.esi == 0) goto loc_002FBC13;  // 002FBBB4 jz 0x002FBC13
    c.ecx = R32(0x95F574u);  // 002FBBB6 mov ecx, [0x0095F574]
    Push(c, 0x0u);  // 002FBBBC push 0x00
    Push(c, 0x14u);  // 002FBBBE push 0x14
    CallAt(c, 0x00044850, 0x002FBBC5);  // 002FBBC0 call 0x00044850
    if (c.eax != 0) {  // 002FBBC7 jz 0x002FBBF1
        c.ecx = R32(c.esp + 0x14u);  // 002FBBC9 mov ecx, [esp+0x14]
        LoadSS(c, 0, R32(c.esp + 0x10u));  // 002FBBCD movss xmm0, dword ptr [esp+0x10]
        W32(c.eax + 0x4u, 0x0u);  // 002FBBD3 mov dword ptr [eax+0x04], 0x00
        W32(c.eax + 0x8u, 0x0u);  // 002FBBDA mov dword ptr [eax+0x08], 0x00
        W32(c.eax, 0x831810u);  // 002FBBE1 mov dword ptr [eax], 0x831810
        W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 002FBBE7 movss [eax+0x0C], xmm0
        W32(c.eax + 0x10u, c.ecx);  // 002FBBEC mov [eax+0x10], ecx
        goto loc_002FBBF3;  // 002FBBEF jmp 0x002FBBF3
    }
    c.eax = 0u;  // 002FBBF1 xor eax, eax
loc_002FBBF3:
    c.edx = R32(c.esp + 0xCu);  // 002FBBF3 mov edx, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 002FBBF7 mov ecx, [esp+0x08]
    W32(c.esi, 0x0u);  // 002FBBFB mov dword ptr [esi], 0x00
    W32(c.esi + 0x4u, 0x0u);  // 002FBC01 mov dword ptr [esi+0x04], 0x00
    W32(c.esi + 0x8u, c.edx);  // 002FBC08 mov [esi+0x08], edx
    W32(c.esi + 0xCu, c.ecx);  // 002FBC0B mov [esi+0x0C], ecx
    W32(c.esi + 0x10u, c.eax);  // 002FBC0E mov [esi+0x10], eax
    goto loc_002FBC15;  // 002FBC11 jmp 0x002FBC15
loc_002FBC13:
    c.esi = 0u;  // 002FBC13 xor esi, esi
loc_002FBC15:
    W32(c.esi, 0x8DD200u);  // 002FBC15 mov dword ptr [esi], 0x8DD200
    c.eax = R32(0x8DD204u);  // 002FBC1B mov eax, [0x008DD204]
    W32(c.esi + 0x4u, c.eax);  // 002FBC20 mov [esi+0x04], eax
    W32(c.eax, c.esi);  // 002FBC23 mov [eax], esi
    c.eax = R32(0x8DD1F8u);  // 002FBC25 mov eax, [0x008DD1F8]
    c.eax = c.eax + 1u;  // 002FBC2A inc eax
    W32(0x8DD204u, c.esi);  // 002FBC2B mov [0x008DD204], esi
    W32(0x8DD1F8u, c.eax);  // 002FBC31 mov [0x008DD1F8], eax
    c.esi = Pop(c);  // 002FBC36 pop esi
    return Ret(c);  // 002FBC37 ret
}

// ScrEvent_QueueString (002FBCD0): the same with a script string argument (vtable 0x7f963c, the string copied by 0x11d5e0)
void ScrEvent_QueueString(X86Context& c) {
    c.ecx = R32(0x95F56Cu);  // 002FBCD0 mov ecx, [0x0095F56C]
    Push(c, c.esi);  // 002FBCD6 push esi
    Push(c, 0x0u);  // 002FBCD7 push 0x00
    Push(c, 0x14u);  // 002FBCD9 push 0x14
    CallAt(c, 0x00044850, 0x002FBCE0);  // 002FBCDB call 0x00044850
    c.esi = c.eax;  // 002FBCE0 mov esi, eax
    if (c.esi == 0) goto loc_002FBD42;  // 002FBCE4 jz 0x002FBD42
    c.ecx = R32(0x95F574u);  // 002FBCE6 mov ecx, [0x0095F574]
    Push(c, c.edi);  // 002FBCEC push edi
    Push(c, 0x0u);  // 002FBCED push 0x00
    Push(c, 0x10u);  // 002FBCEF push 0x10
    CallAt(c, 0x00044850, 0x002FBCF6);  // 002FBCF1 call 0x00044850
    c.edi = c.eax;  // 002FBCF6 mov edi, eax
    if (c.edi != 0) {  // 002FBCFA jz 0x002FBD1F
        c.eax = R32(c.esp + 0x14u);  // 002FBCFC mov eax, [esp+0x14]
        W32(c.edi + 0x4u, 0x0u);  // 002FBD00 mov dword ptr [edi+0x04], 0x00
        W32(c.edi + 0x8u, 0x0u);  // 002FBD07 mov dword ptr [edi+0x08], 0x00
        Push(c, c.eax);  // 002FBD0E push eax
        c.ecx = c.edi + 0xCu;  // 002FBD0F lea ecx, [edi+0x0C]
        W32(c.edi, 0x7F963Cu);  // 002FBD12 mov dword ptr [edi], 0x7F963C
        CallAt(c, 0x0011D5E0, 0x002FBD1D);  // 002FBD18 call 0x0011D5E0
        goto loc_002FBD21;  // 002FBD1D jmp 0x002FBD21
    }
    c.edi = 0u;  // 002FBD1F xor edi, edi
loc_002FBD21:
    c.ecx = R32(c.esp + 0x10u);  // 002FBD21 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 002FBD25 mov edx, [esp+0x0C]
    W32(c.esi + 0x10u, c.edi);  // 002FBD29 mov [esi+0x10], edi
    W32(c.esi, 0x0u);  // 002FBD2C mov dword ptr [esi], 0x00
    W32(c.esi + 0x4u, 0x0u);  // 002FBD32 mov dword ptr [esi+0x04], 0x00
    W32(c.esi + 0x8u, c.ecx);  // 002FBD39 mov [esi+0x08], ecx
    W32(c.esi + 0xCu, c.edx);  // 002FBD3C mov [esi+0x0C], edx
    c.edi = Pop(c);  // 002FBD3F pop edi
    goto loc_002FBD44;  // 002FBD40 jmp 0x002FBD44
loc_002FBD42:
    c.esi = 0u;  // 002FBD42 xor esi, esi
loc_002FBD44:
    W32(c.esi, 0x8DD200u);  // 002FBD44 mov dword ptr [esi], 0x8DD200
    c.eax = R32(0x8DD204u);  // 002FBD4A mov eax, [0x008DD204]
    W32(c.esi + 0x4u, c.eax);  // 002FBD4F mov [esi+0x04], eax
    W32(c.eax, c.esi);  // 002FBD52 mov [eax], esi
    c.eax = R32(0x8DD1F8u);  // 002FBD54 mov eax, [0x008DD1F8]
    c.eax = c.eax + 1u;  // 002FBD59 inc eax
    W32(0x8DD204u, c.esi);  // 002FBD5A mov [0x008DD204], esi
    W32(0x8DD1F8u, c.eax);  // 002FBD60 mov [0x008DD1F8], eax
    c.esi = Pop(c);  // 002FBD65 pop esi
    return Ret(c);  // 002FBD66 ret
}

// Scr_DebugLine (002FBF20): a debug line (DebugDraw_AddLine) from the start to the end point with a colour
void Scr_DebugLine(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 002FBF20 sub esp, 0x10
    c.eax = R32(c.esp + 0x1Cu);  // 002FBF23 mov eax, [esp+0x1C]
    LoadSS(c, 0, R32(c.eax));  // 002FBF27 movss xmm0, dword ptr [eax]
    c.edx = R32(c.esp + 0x14u);  // 002FBF2B mov edx, [esp+0x14]
    Push(c, 0x0u);  // 002FBF2F push 0x00
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002FBF31 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 002FBF37 movss xmm0, dword ptr [eax+0x04]
    Push(c, 0x1u);  // 002FBF3C push 0x01
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002FBF3E movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 002FBF44 movss xmm0, dword ptr [eax+0x08]
    c.eax = R32(c.esp + 0x2Cu);  // 002FBF49 mov eax, [esp+0x2C]
    Push(c, 0x0u);  // 002FBF4D push 0x00
    Push(c, c.eax);  // 002FBF4F push eax
    c.eax = R32(c.esp + 0x28u);  // 002FBF50 mov eax, [esp+0x28]
    c.ecx = c.esp + 0x10u;  // 002FBF54 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 002FBF58 push ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002FBF59 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 002FBF5F movss xmm0, dword ptr [esp+0x34]
    Push(c, c.edx);  // 002FBF65 push edx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002FBF66 movss [esp+0x24], xmm0
    CallAt(c, 0x002B2F20, 0x002FBF71);  // 002FBF6C call 0x002B2F20
    c.esp = c.esp + 0x28u;  // 002FBF71 add esp, 0x28
    return Ret(c);  // 002FBF74 ret
}

// Scr_DebugPrint3D (002FBF80): a debug string (DebugDraw_AddString) at a point with a colour and scale
void Scr_DebugPrint3D(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x10u;  // 002FBF80 sub esp, 0x10
    c.eax = R32(c.esp + 0x1Cu);  // 002FBF83 mov eax, [esp+0x1C]
    LoadSS(c, 0, R32(c.eax));  // 002FBF87 movss xmm0, dword ptr [eax]
    W32(c.esp, c.xmm[0].u[0]);  // 002FBF8B movss [esp], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 002FBF90 movss xmm0, dword ptr [eax+0x04]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002FBF95 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 002FBF9B movss xmm0, dword ptr [eax+0x08]
    c.eax = R32(c.esp + 0x18u);  // 002FBFA0 mov eax, [esp+0x18]
    c.eax = R32(c.eax);  // 002FBFA4 mov eax, [eax]
    ua = c.eax;
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002FBFA8 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 002FBFAE movss xmm0, dword ptr [esp+0x20]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002FBFB4 movss [esp+0x0C], xmm0
    if (ua != 0) {  // 002FBFBA jz 0x002FBFC1
        c.eax = c.eax + 0x6u;  // 002FBFBC add eax, 0x06
        goto loc_002FBFC3;  // 002FBFBF jmp 0x002FBFC3
    }
    c.eax = 0u;  // 002FBFC1 xor eax, eax
loc_002FBFC3:
    c.ecx = R32(c.esp + 0x24u);  // 002FBFC3 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x14u);  // 002FBFC7 mov edx, [esp+0x14]
    Push(c, c.edi);  // 002FBFCB push edi
    Push(c, 0x1u);  // 002FBFCC push 0x01
    Push(c, c.eax);  // 002FBFCE push eax
    Push(c, c.ecx);  // 002FBFCF push ecx
    Push(c, c.edx);  // 002FBFD0 push edx
    c.edi = c.esp + 0x14u;  // 002FBFD1 lea edi, [esp+0x14]
    CallAt(c, 0x002B30D0, 0x002FBFDA);  // 002FBFD5 call 0x002B30D0
    c.esp = c.esp + 0x10u;  // 002FBFDA add esp, 0x10
    c.edi = Pop(c);  // 002FBFDD pop edi
    c.esp = c.esp + 0x10u;  // 002FBFDE add esp, 0x10
    return Ret(c);  // 002FBFE1 ret
}

// ScrNotifyMap_EraseKey (002FBFF0): a key erased from the int map 0x95fe00 (0x14af0); al 1 when it was there
void ScrNotifyMap_EraseKey(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002FBFF0 push ecx
    Push(c, c.esi);  // 002FBFF1 push esi
    c.ecx = c.esp + 0xCu;  // 002FBFF2 lea ecx, [esp+0x0C]
    c.eax = c.esp + 0x4u;  // 002FBFF6 lea eax, [esp+0x04]
    c.esi = 0x95FE00u;  // 002FBFFA mov esi, 0x95FE00
    CallAt(c, 0x00014E40, 0x002FC004);  // 002FBFFF call 0x00014E40
    c.eax = R32(c.esp + 0x4u);  // 002FC004 mov eax, [esp+0x04]
    ua = c.eax; ub = R32(0x95FE08u);
    c.esi = Pop(c);  // 002FC00E pop esi
    if (ua != ub) {  // 002FC00F jz 0x002FC028
        Push(c, c.ebx);  // 002FC011 push ebx
        Push(c, c.edi);  // 002FC012 push edi
        Push(c, c.eax);  // 002FC013 push eax
        c.ebx = c.esp + 0xCu;  // 002FC014 lea ebx, [esp+0x0C]
        c.edi = 0x95FE00u;  // 002FC018 mov edi, 0x95FE00
        CallAt(c, 0x00014AF0, 0x002FC022);  // 002FC01D call 0x00014AF0
        c.edi = Pop(c);  // 002FC022 pop edi
        SetLow8(c.eax, 0x1u);  // 002FC023 mov al, 0x01
        c.ebx = Pop(c);  // 002FC025 pop ebx
        c.ecx = Pop(c);  // 002FC026 pop ecx
        return Ret(c);  // 002FC027 ret
    }
    SetLow8(c.eax, 0u);  // 002FC028 xor al, al
    c.ecx = Pop(c);  // 002FC02A pop ecx
    return Ret(c);  // 002FC02B ret
}

// ScrEntWait_Think (002FC110): ecx a wait on an entity: done (+0xc 1, eax 3) when the entity (+0x14) is gone; else its time (+0x1c) counted down by the frame time (0x8ddaa0) and, when it has run out, a key list lookup of +0x18 (0x13df0)
void ScrEntWait_Think(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.esi);  // 002FC110 push esi
    c.esi = c.ecx;  // 002FC111 mov esi, ecx
    c.ecx = R32(c.esi + 0x14u);  // 002FC113 mov ecx, [esi+0x14]
    c.eax = c.ecx;  // 002FC116 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FC118 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FC13D;  // 002FC122 jnl 0x002FC13D
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FC124 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FC12B shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FC13D;  // 002FC130 jnz 0x002FC13D
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FC132 mov eax, [eax*8+0x97A968]
    if (c.eax != 0) goto loc_002FC14A;  // 002FC13B jnz 0x002FC14A
loc_002FC13D:
    W8(c.esi + 0xCu, uint8_t(0x1u));  // 002FC13D mov byte ptr [esi+0x0C], 0x01
    c.eax = 0x3u;  // 002FC141 mov eax, 0x03
    c.esi = Pop(c);  // 002FC146 pop esi
    return Ret(c, 0x4);  // 002FC147 ret 0x04
loc_002FC14A:
    LoadSS(c, 0, R32(c.esi + 0x1Cu));  // 002FC14A movss xmm0, dword ptr [esi+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x8DDAA0u);  // 002FC14F subss xmm0, [0x008DDAA0]
    c.xmm[1] = X86Xmm{};  // 002FC157 xorps xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);  // 002FC15D movss [esi+0x1C], xmm0
    if (!(fa >= fb)) {  // 002FC162 jnb 0x002FC192
        c.ecx = R32(c.esp + 0x8u);  // 002FC164 mov ecx, [esp+0x08]
        c.edx = R32(c.ecx + 0x10u);  // 002FC168 mov edx, [ecx+0x10]
        c.edx = c.edx >> 7u;  // 002FC16B shr edx, 0x07
        if (((c.edx & 0xFF) & 0x1u) == 0) goto loc_002FC19D;  // 002FC171 jz 0x002FC19D
        c.edx = R32(c.eax + 0x230u);  // 002FC173 mov edx, [eax+0x230]
        if (c.edx == 0) goto loc_002FC19D;  // 002FC17B jz 0x002FC19D
        c.eax = R32(c.esi + 0x18u);  // 002FC17D mov eax, [esi+0x18]
        c.ecx = c.esp + 0x8u;  // 002FC180 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 002FC184 push ecx
        W32(c.esp + 0xCu, c.eax);  // 002FC185 mov [esp+0x0C], eax
        CallAt(c, 0x00013DF0, 0x002FC18E);  // 002FC189 call 0x00013DF0
        if ((c.eax & 0xFF) == 0) goto loc_002FC19D;  // 002FC190 jz 0x002FC19D
    }
    c.eax = R32(c.esi + 0x10u);  // 002FC192 mov eax, [esi+0x10]
    W8(c.esi + 0xCu, uint8_t(0x1u));  // 002FC195 mov byte ptr [esi+0x0C], 0x01
    c.esi = Pop(c);  // 002FC199 pop esi
    return Ret(c, 0x4);  // 002FC19A ret 0x04
loc_002FC19D:
    c.eax = 0u;  // 002FC19D xor eax, eax
    c.esi = Pop(c);  // 002FC19F pop esi
    return Ret(c, 0x4);  // 002FC1A0 ret 0x04
}

// Scr_SetReverb (002FC9D0): a client's reverb command ("reverb \"%s\" %g %g") sent to it
void Scr_SetReverb(X86Context& c) {
    x87_push(c, double(F(c.esp + 0x10u)));  // 002FC9D0 fld [esp+0x10]
    c.eax = R32(c.esp + 0x8u);  // 002FC9D4 mov eax, [esp+0x08]
    c.ecx = R32(c.eax);  // 002FC9D8 mov ecx, [eax]
    c.esp = c.esp - 0x10u;  // 002FC9DA sub esp, 0x10
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST_scr_misc_api(c, 0); x87_pop(c); }  // 002FC9DD fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 002FC9E1 fld [esp+0x1C]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST_scr_misc_api(c, 0); x87_pop(c); }  // 002FC9E5 fstp [esp]
    Push(c, c.ecx);  // 002FC9E8 push ecx
    Push(c, 0x831D48u);  // 002FC9E9 push 0x831D48
    CallAt(c, 0x002A93D0, 0x002FC9F3);  // 002FC9EE call 0x002A93D0
    c.edx = R32(c.esp + 0x1Cu);  // 002FC9F3 mov edx, [esp+0x1C]
    Push(c, c.edx);  // 002FC9F7 push edx
    CallAt(c, 0x002BFFD0, 0x002FC9FD);  // 002FC9F8 call 0x002BFFD0
    c.esp = c.esp + 0x1Cu;  // 002FC9FD add esp, 0x1C
    return Ret(c);  // 002FCA00 ret
}

// Scr_ClosePopup (002FCA80): "popupclose" sent to the clients (SV_GameSendServerCommand, jumped to)
void Scr_ClosePopup(X86Context& c) {
    c.eax = 0x831D88u;  // 002FCA80 mov eax, 0x831D88
    return Jump(c, 0x002BFFD0);  // 002FCA85 jmp 0x002BFFD0
}

// Scr_ShakeRumble (002FD1E0): a shake and rumble description (0x146a0) of an earthquake and a rumble set from the arguments (a channel left off when its strength is not above 0), started (ShakeRumble_Start) when there is a shake system ([0x95f5c4]); its two script strings released
void Scr_ShakeRumble(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x40u;  // 002FD1E0 sub esp, 0x40
    Push(c, c.esi);  // 002FD1E3 push esi
    Push(c, c.edi);  // 002FD1E4 push edi
    c.esi = c.esp + 0x8u;  // 002FD1E5 lea esi, [esp+0x08]
    CallAt(c, 0x000146A0, 0x002FD1EE);  // 002FD1E9 call 0x000146A0
    LoadSS(c, 1, R32(c.esp + 0x64u));  // 002FD1EE movss xmm1, dword ptr [esp+0x64]
    c.xmm[0] = X86Xmm{};  // 002FD1F4 xorps xmm0, xmm0
    LoadSS(c, 2, R32(0x83EB20u));  // 002FD1F7 movss xmm2, dword ptr [0x0083EB20]
    c.ecx = 0u;  // 002FD1FF xor ecx, ecx
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002FD204 jbe 0x002FD220
        W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002FD206 movss [esp+0x18], xmm1
        LoadSS(c, 1, R32(c.esp + 0x60u));  // 002FD20C movss xmm1, dword ptr [esp+0x60]
        W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 002FD212 movss [esp+0x10], xmm2
        W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 002FD218 movss [esp+0x0C], xmm1
        goto loc_002FD224;  // 002FD21E jmp 0x002FD224
    }
    W8(c.esp + 0x8u, uint8_t((c.ecx & 0xFF)));  // 002FD220 mov byte ptr [esp+0x08], cl
loc_002FD224:
    LoadSS(c, 1, R32(0x83EB94u));  // 002FD224 movss xmm1, dword ptr [0x0083EB94]
    LoadSS(c, 3, R32(c.esp + 0x54u));  // 002FD22C movss xmm3, dword ptr [esp+0x54]
    if (c.xmm[1].f[0] > c.xmm[3].f[0]) {  // 002FD235 jbe 0x002FD23D
        W8(c.esp + 0x28u, uint8_t((c.ecx & 0xFF)));  // 002FD237 mov byte ptr [esp+0x28], cl
        goto loc_002FD283;  // 002FD23B jmp 0x002FD283
    }
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 002FD23D movss xmm1, dword ptr [esp+0x50]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) goto loc_002FD253;  // 002FD246 jnbe 0x002FD253
    fa = c.xmm[1].f[0]; fb = c.xmm[2].f[0];
    c.xmm[0] = c.xmm[2];  // 002FD24B movaps xmm0, xmm2
    if (fa > fb) goto loc_002FD253;  // 002FD24E jnbe 0x002FD253
    c.xmm[0] = c.xmm[1];  // 002FD250 movaps xmm0, xmm1
loc_002FD253:
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002FD253 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 002FD259 movss xmm0, dword ptr [esp+0x4C]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002FD25F movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 002FD265 movss xmm0, dword ptr [esp+0x58]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 002FD26B movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 002FD271 movss xmm0, dword ptr [esp+0x5C]
    W32(c.esp + 0x38u, c.xmm[3].u[0]);  // 002FD277 movss [esp+0x38], xmm3
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 002FD27D movss [esp+0x3C], xmm0
loc_002FD283:
    c.eax = R32(0x95F5C4u);  // 002FD283 mov eax, [0x0095F5C4]
    if (c.eax != c.ecx) {  // 002FD28A jz 0x002FD2A0
        Push(c, 0x3F800000u);  // 002FD28C push 0x3F800000
        c.ecx = c.esp + 0x68u;  // 002FD291 lea ecx, [esp+0x68]
        Push(c, c.ecx);  // 002FD295 push ecx
        Push(c, c.eax);  // 002FD296 push eax
        c.ecx = c.esp + 0x14u;  // 002FD297 lea ecx, [esp+0x14]
        CallAt(c, 0x0029B1F0, 0x002FD2A0);  // 002FD29B call 0x0029B1F0
    }
    c.esi = c.esp + 0x60u;  // 002FD2A0 lea esi, [esp+0x60]
    c.edi = 0x2u;  // 002FD2A4 mov edi, 0x02
    c.esp = c.esp;  // 002FD2A9 lea esp, [esp]
loc_002FD2B0:
    c.esi = c.esi - 0x20u;  // 002FD2B0 sub esi, 0x20
    c.ecx = c.esi;  // 002FD2B3 mov ecx, esi
    CallAt(c, 0x0011D640, 0x002FD2BA);  // 002FD2B5 call 0x0011D640
    c.edi = c.edi - 1u;  // 002FD2BA dec edi
    if (c.edi != 0) goto loc_002FD2B0;  // 002FD2BB jnz 0x002FD2B0
    c.edi = Pop(c);  // 002FD2BD pop edi
    c.esi = Pop(c);  // 002FD2BE pop esi
    c.esp = c.esp + 0x40u;  // 002FD2BF add esp, 0x40
    return Ret(c);  // 002FD2C2 ret
}

// Scr_ShakeRumbleNamed (002FD2D0): the same with named shake and rumble channels (script strings assigned)
void Scr_ShakeRumbleNamed(X86Context& c) {
    c.esp = c.esp - 0x40u;  // 002FD2D0 sub esp, 0x40
    Push(c, c.esi);  // 002FD2D3 push esi
    Push(c, c.edi);  // 002FD2D4 push edi
    c.esi = c.esp + 0x8u;  // 002FD2D5 lea esi, [esp+0x08]
    CallAt(c, 0x000146A0, 0x002FD2DE);  // 002FD2D9 call 0x000146A0
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 002FD2DE movss xmm0, dword ptr [esp+0x50]
    if (c.xmm[0].f[0] > F(0x83EAFCu)) {  // 002FD2EB jbe 0x002FD317
        c.eax = R32(c.esp + 0x54u);  // 002FD2ED mov eax, [esp+0x54]
        Push(c, c.eax);  // 002FD2F1 push eax
        c.ecx = c.esp + 0x24u;  // 002FD2F2 lea ecx, [esp+0x24]
        CallAt(c, 0x0011D600, 0x002FD2FB);  // 002FD2F6 call 0x0011D600
        LoadSS(c, 0, R32(c.esp + 0x58u));  // 002FD2FB movss xmm0, dword ptr [esp+0x58]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002FD301 movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(0x83EB20u));  // 002FD307 movss xmm0, dword ptr [0x0083EB20]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002FD30F movss [esp+0x10], xmm0
        goto loc_002FD31C;  // 002FD315 jmp 0x002FD31C
    }
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 002FD317 mov byte ptr [esp+0x08], 0x00
loc_002FD31C:
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 002FD31C movss xmm0, dword ptr [esp+0x50]
    if (c.xmm[0].f[0] > F(0x83EAFCu)) {  // 002FD329 jbe 0x002FD355
        c.ecx = R32(c.esp + 0x4Cu);  // 002FD32B mov ecx, [esp+0x4C]
        Push(c, c.ecx);  // 002FD32F push ecx
        c.ecx = c.esp + 0x44u;  // 002FD330 lea ecx, [esp+0x44]
        CallAt(c, 0x0011D600, 0x002FD339);  // 002FD334 call 0x0011D600
        LoadSS(c, 0, R32(c.esp + 0x50u));  // 002FD339 movss xmm0, dword ptr [esp+0x50]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002FD33F movss [esp+0x38], xmm0
        LoadSS(c, 0, R32(0x83EB20u));  // 002FD345 movss xmm0, dword ptr [0x0083EB20]
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002FD34D movss [esp+0x30], xmm0
        goto loc_002FD35A;  // 002FD353 jmp 0x002FD35A
    }
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 002FD355 mov byte ptr [esp+0x28], 0x00
loc_002FD35A:
    c.eax = R32(0x95F5C4u);  // 002FD35A mov eax, [0x0095F5C4]
    if (c.eax != 0) {  // 002FD361 jz 0x002FD377
        Push(c, 0x3F800000u);  // 002FD363 push 0x3F800000
        c.edx = c.esp + 0x54u;  // 002FD368 lea edx, [esp+0x54]
        Push(c, c.edx);  // 002FD36C push edx
        Push(c, c.eax);  // 002FD36D push eax
        c.ecx = c.esp + 0x14u;  // 002FD36E lea ecx, [esp+0x14]
        CallAt(c, 0x0029B1F0, 0x002FD377);  // 002FD372 call 0x0029B1F0
    }
    c.esi = c.esp + 0x60u;  // 002FD377 lea esi, [esp+0x60]
    c.edi = 0x2u;  // 002FD37B mov edi, 0x02
loc_002FD380:
    c.esi = c.esi - 0x20u;  // 002FD380 sub esi, 0x20
    c.ecx = c.esi;  // 002FD383 mov ecx, esi
    CallAt(c, 0x0011D640, 0x002FD38A);  // 002FD385 call 0x0011D640
    c.edi = c.edi - 1u;  // 002FD38A dec edi
    if (c.edi != 0) goto loc_002FD380;  // 002FD38B jnz 0x002FD380
    c.edi = Pop(c);  // 002FD38D pop edi
    c.esi = Pop(c);  // 002FD38E pop esi
    c.esp = c.esp + 0x40u;  // 002FD38F add esp, 0x40
    return Ret(c);  // 002FD392 ret
}

// Scr_LoadAnimTreeFromCvars (002FD570): the cvars "script_animtree" and "script_name" as script strings; when both are set, the game interface's +0x86c called with them; eax its result or 0
void Scr_LoadAnimTreeFromCvars(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 002FD570 sub esp, 0x08
    Push(c, 0x8322B4u);  // 002FD573 push 0x8322B4
    CallAt(c, 0x00299710, 0x002FD57D);  // 002FD578 call 0x00299710
    c.esp = c.esp + 0x4u;  // 002FD57D add esp, 0x04
    if (c.eax == 0) {  // 002FD582 jnz 0x002FD58B
        c.eax = 0x82DFEBu;  // 002FD584 mov eax, 0x82DFEB
        goto loc_002FD58E;  // 002FD589 jmp 0x002FD58E
    }
    c.eax = R32(c.eax + 0x4u);  // 002FD58B mov eax, [eax+0x04]
loc_002FD58E:
    Push(c, c.eax);  // 002FD58E push eax
    c.ecx = c.esp + 0x8u;  // 002FD58F lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x002FD598);  // 002FD593 call 0x0011EB50
    Push(c, 0x8322A8u);  // 002FD598 push 0x8322A8
    CallAt(c, 0x00299710, 0x002FD5A2);  // 002FD59D call 0x00299710
    c.esp = c.esp + 0x4u;  // 002FD5A2 add esp, 0x04
    if (c.eax == 0) {  // 002FD5A7 jnz 0x002FD5B0
        c.eax = 0x82DFEBu;  // 002FD5A9 mov eax, 0x82DFEB
        goto loc_002FD5B3;  // 002FD5AE jmp 0x002FD5B3
    }
    c.eax = R32(c.eax + 0x4u);  // 002FD5B0 mov eax, [eax+0x04]
loc_002FD5B3:
    Push(c, c.eax);  // 002FD5B3 push eax
    c.ecx = c.esp + 0x4u;  // 002FD5B4 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x002FD5BD);  // 002FD5B8 call 0x0011EB50
    c.eax = R32(c.esp + 0x4u);  // 002FD5BD mov eax, [esp+0x04]
    if (c.eax == 0) goto loc_002FD60E;  // 002FD5C3 jz 0x002FD60E
    c.ecx = c.eax + 0x6u;  // 002FD5C5 lea ecx, [eax+0x06]
    if (c.ecx == 0) goto loc_002FD60E;  // 002FD5CA jz 0x002FD60E
    if (uint32_t(R8(c.ecx)) == 0x0u) goto loc_002FD60E;  // 002FD5CF jz 0x002FD60E
    c.eax = R32(c.esp);  // 002FD5D1 mov eax, [esp]
    if (c.eax == 0) goto loc_002FD60E;  // 002FD5D6 jz 0x002FD60E
    c.eax = c.eax + 0x6u;  // 002FD5D8 add eax, 0x06
    if (c.eax == 0) goto loc_002FD60E;  // 002FD5DB jz 0x002FD60E
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002FD60E;  // 002FD5E0 jz 0x002FD60E
    Push(c, c.esi);  // 002FD5E2 push esi
    Push(c, c.eax);  // 002FD5E3 push eax
    c.eax = R32(0x95F49Cu);  // 002FD5E4 mov eax, [0x0095F49C]
    Push(c, c.ecx);  // 002FD5E9 push ecx
    CallAt(c, R32(c.eax + 0x86Cu), 0x002FD5F0);  // 002FD5EA call [eax+0x86C]
    c.esp = c.esp + 0x8u;  // 002FD5F0 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 002FD5F3 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 002FD5F7 mov esi, eax
    CallAt(c, 0x0011D640, 0x002FD5FE);  // 002FD5F9 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 002FD5FE lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x002FD607);  // 002FD602 call 0x0011D640
    c.eax = c.esi;  // 002FD607 mov eax, esi
    c.esi = Pop(c);  // 002FD609 pop esi
    c.esp = c.esp + 0x8u;  // 002FD60A add esp, 0x08
    return Ret(c);  // 002FD60D ret
loc_002FD60E:
    c.ecx = c.esp;  // 002FD60E lea ecx, [esp]
    CallAt(c, 0x0011D640, 0x002FD616);  // 002FD611 call 0x0011D640
    c.ecx = c.esp + 0x4u;  // 002FD616 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D640, 0x002FD61F);  // 002FD61A call 0x0011D640
    c.eax = 0u;  // 002FD61F xor eax, eax
    c.esp = c.esp + 0x8u;  // 002FD621 add esp, 0x08
    return Ret(c);  // 002FD624 ret
}

// DynArray_AssignRange (002FD970): ebx an array, eax a count and words after it: the array emptied, given room and the words pushed
void DynArray_AssignRange(X86Context& c) {
    Push(c, c.esi);  // 002FD970 push esi
    Push(c, c.edi);  // 002FD971 push edi
    Push(c, 0x0u);  // 002FD972 push 0x00
    Push(c, 0x0u);  // 002FD974 push 0x00
    c.ecx = c.ebx;  // 002FD976 mov ecx, ebx
    c.edi = c.eax;  // 002FD978 mov edi, eax
    CallAt(c, 0x00015A90, 0x002FD97F);  // 002FD97A call 0x00015A90
    c.eax = R32(c.edi);  // 002FD97F mov eax, [edi]
    Push(c, c.eax);  // 002FD981 push eax
    c.ecx = c.ebx;  // 002FD982 mov ecx, ebx
    CallAt(c, 0x00015A10, 0x002FD989);  // 002FD984 call 0x00015A10
    c.ecx = R32(c.edi);  // 002FD989 mov ecx, [edi]
    c.esi = c.edi + 0x4u;  // 002FD98B lea esi, [edi+0x04]
    c.edi = c.edi + c.ecx * 4 + 0x4u;  // 002FD98E lea edi, [edi+ecx*4+0x04]
    if (c.esi == c.edi) goto loc_002FD9A5;  // 002FD994 jz 0x002FD9A5
loc_002FD996:
    Push(c, c.esi);  // 002FD996 push esi
    c.ecx = c.ebx;  // 002FD997 mov ecx, ebx
    CallAt(c, 0x00015B50, 0x002FD99E);  // 002FD999 call 0x00015B50
    c.esi = c.esi + 0x4u;  // 002FD99E add esi, 0x04
    if (c.esi != c.edi) goto loc_002FD996;  // 002FD9A3 jnz 0x002FD996
loc_002FD9A5:
    c.edi = Pop(c);  // 002FD9A5 pop edi
    c.esi = Pop(c);  // 002FD9A6 pop esi
    return Ret(c);  // 002FD9A7 ret
}

// Scr_SendCommand (002FDED0): a command and its text ("%s \"%s\"") sent to every client
void Scr_SendCommand(X86Context& c) {
    Push(c, c.eax);  // 002FDED0 push eax
    Push(c, c.ecx);  // 002FDED1 push ecx
    Push(c, 0x8325C4u);  // 002FDED2 push 0x8325C4
    CallAt(c, 0x002A93D0, 0x002FDEDC);  // 002FDED7 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002FDEDC add esp, 0x08
    c.ecx = c.esp;  // 002FDEDF mov ecx, esp
    W32(c.ecx, 0x0u);  // 002FDEE1 mov dword ptr [ecx], 0x00
    CallAt(c, 0x002BFFD0, 0x002FDEEC);  // 002FDEE7 call 0x002BFFD0
    c.ecx = Pop(c);  // 002FDEEC pop ecx
    return Ret(c);  // 002FDEED ret
}

// Scr_SetLocalizedInt (002FEB50): an integer printed ("%d"), checked for a valid localized string reference (alphanumeric, a message otherwise) and passed as a script string to 0x2fe6f0
void Scr_SetLocalizedInt(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 002FEB50 mov eax, [esp+0x0C]
    c.esp = c.esp - 0x404u;  // 002FEB54 sub esp, 0x404
    Push(c, c.eax);  // 002FEB5A push eax
    c.ecx = c.esp + 0x8u;  // 002FEB5B lea ecx, [esp+0x08]
    Push(c, 0x8325B8u);  // 002FEB5F push 0x8325B8
    Push(c, c.ecx);  // 002FEB64 push ecx
    CallAt(c, 0x001EE901, 0x002FEB6A);  // 002FEB65 call 0x001EE901
    c.eax = c.esp + 0x10u;  // 002FEB6A lea eax, [esp+0x10]
    c.esp = c.esp + 0xCu;  // 002FEB6E add esp, 0x0C
    c.edx = c.eax + 0x1u;  // 002FEB71 lea edx, [eax+0x01]
loc_002FEB74:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002FEB74 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002FEB76 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002FEB74;  // 002FEB79 jnz 0x002FEB74
    c.eax = c.eax - c.edx;  // 002FEB7B sub eax, edx
    Push(c, c.edi);  // 002FEB7D push edi
    c.edi = c.eax;  // 002FEB7E mov edi, eax
    if (int32_t(c.edi) <= int32_t(0x1u)) goto loc_002FEBC1;  // 002FEB83 jle 0x002FEBC1
    Push(c, c.esi);  // 002FEB85 push esi
    c.esi = 0u;  // 002FEB86 xor esi, esi
    if (int32_t(c.edi) <= 0) goto loc_002FEBC0;  // 002FEB8A jle 0x002FEBC0
    c.esp = c.esp;  // 002FEB8C lea esp, [esp]
loc_002FEB90:
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.esp + c.esi * 1 + 0xCu)))));  // 002FEB90 movsx edx, byte ptr [esp+esi*1+0x0C]
    Push(c, c.edx);  // 002FEB95 push edx
    CallAt(c, 0x001EEFC9, 0x002FEB9B);  // 002FEB96 call 0x001EEFC9
    c.esp = c.esp + 0x4u;  // 002FEB9B add esp, 0x04
    if (c.eax != 0) goto loc_002FEBBB;  // 002FEBA0 jnz 0x002FEBBB
    if (uint32_t(R8(c.esp + c.esi * 1 + 0xCu)) == 0x5Fu) goto loc_002FEBBB;  // 002FEBA7 jz 0x002FEBBB
    c.eax = c.esp + 0xCu;  // 002FEBA9 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 002FEBAD push eax
    Push(c, 0x831B80u);  // 002FEBAE push 0x831B80
    CallAt(c, 0x002A93D0, 0x002FEBB8);  // 002FEBB3 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002FEBB8 add esp, 0x08
loc_002FEBBB:
    c.esi = c.esi + 1u;  // 002FEBBB inc esi
    if (int32_t(c.esi) < int32_t(c.edi)) goto loc_002FEB90;  // 002FEBBE jl 0x002FEB90
loc_002FEBC0:
    c.esi = Pop(c);  // 002FEBC0 pop esi
loc_002FEBC1:
    c.ecx = c.esp + 0x8u;  // 002FEBC1 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 002FEBC5 push ecx
    c.ecx = c.esp + 0x8u;  // 002FEBC6 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x002FEBCF);  // 002FEBCA call 0x0011EB50
    c.edx = R32(c.esp + 0x418u);  // 002FEBCF mov edx, [esp+0x418]
    c.ecx = R32(c.esp + 0x410u);  // 002FEBD6 mov ecx, [esp+0x410]
    Push(c, c.edx);  // 002FEBDD push edx
    c.edx = R32(c.esp + 0x410u);  // 002FEBDE mov edx, [esp+0x410]
    c.eax = c.esp + 0x8u;  // 002FEBE5 lea eax, [esp+0x08]
    Push(c, c.eax);  // 002FEBE9 push eax
    Push(c, c.ecx);  // 002FEBEA push ecx
    Push(c, c.edx);  // 002FEBEB push edx
    CallAt(c, 0x002FE6F0, 0x002FEBF1);  // 002FEBEC call 0x002FE6F0
    c.esp = c.esp + 0x10u;  // 002FEBF1 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 002FEBF4 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D640, 0x002FEBFD);  // 002FEBF8 call 0x0011D640
    c.edi = Pop(c);  // 002FEBFD pop edi
    c.esp = c.esp + 0x404u;  // 002FEBFE add esp, 0x404
    return Ret(c);  // 002FEC04 ret
}

// Scr_SetStringByName (002FEE50): a name looked up (0x2984f0 in [0x95f5d8]: its +0x8 or else +0xc text) and passed as a script string to 0x2fec10
void Scr_SetStringByName(X86Context& c) {
    Push(c, c.ecx);  // 002FEE50 push ecx
    c.eax = R32(c.esp + 0x10u);  // 002FEE51 mov eax, [esp+0x10]
    Push(c, c.esi);  // 002FEE55 push esi
    Push(c, c.eax);  // 002FEE56 push eax
    c.eax = R32(0x95F5D8u);  // 002FEE57 mov eax, [0x0095F5D8]
    c.esi = 0u;  // 002FEE5C xor esi, esi
    CallAt(c, 0x002984F0, 0x002FEE63);  // 002FEE5E call 0x002984F0
    if (c.eax == 0) goto loc_002FEE71;  // 002FEE65 jz 0x002FEE71
    c.esi = R32(c.eax + 0x8u);  // 002FEE67 mov esi, [eax+0x08]
    if (c.esi != 0) goto loc_002FEE71;  // 002FEE6C jnz 0x002FEE71
    c.esi = R32(c.eax + 0xCu);  // 002FEE6E mov esi, [eax+0x0C]
loc_002FEE71:
    Push(c, c.esi);  // 002FEE71 push esi
    c.ecx = c.esp + 0x8u;  // 002FEE72 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x002FEE7B);  // 002FEE76 call 0x0011EB50
    c.edx = R32(c.esp + 0x10u);  // 002FEE7B mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0xCu);  // 002FEE7F mov eax, [esp+0x0C]
    c.ecx = c.esp + 0x4u;  // 002FEE83 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 002FEE87 push ecx
    Push(c, c.edx);  // 002FEE88 push edx
    Push(c, c.eax);  // 002FEE89 push eax
    CallAt(c, 0x002FEC10, 0x002FEE8F);  // 002FEE8A call 0x002FEC10
    c.esp = c.esp + 0xCu;  // 002FEE8F add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 002FEE92 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D640, 0x002FEE9B);  // 002FEE96 call 0x0011D640
    c.esi = Pop(c);  // 002FEE9B pop esi
    c.ecx = Pop(c);  // 002FEE9C pop ecx
    return Ret(c);  // 002FEE9D ret
}

// Scr_SetLocalizedInt2 (002FEEA0): the same as Scr_SetLocalizedInt passing to 0x2fec10
void Scr_SetLocalizedInt2(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 002FEEA0 mov eax, [esp+0x0C]
    c.esp = c.esp - 0x404u;  // 002FEEA4 sub esp, 0x404
    Push(c, c.eax);  // 002FEEAA push eax
    c.ecx = c.esp + 0x8u;  // 002FEEAB lea ecx, [esp+0x08]
    Push(c, 0x8325B8u);  // 002FEEAF push 0x8325B8
    Push(c, c.ecx);  // 002FEEB4 push ecx
    CallAt(c, 0x001EE901, 0x002FEEBA);  // 002FEEB5 call 0x001EE901
    c.eax = c.esp + 0x10u;  // 002FEEBA lea eax, [esp+0x10]
    c.esp = c.esp + 0xCu;  // 002FEEBE add esp, 0x0C
    c.edx = c.eax + 0x1u;  // 002FEEC1 lea edx, [eax+0x01]
loc_002FEEC4:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002FEEC4 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002FEEC6 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002FEEC4;  // 002FEEC9 jnz 0x002FEEC4
    c.eax = c.eax - c.edx;  // 002FEECB sub eax, edx
    Push(c, c.edi);  // 002FEECD push edi
    c.edi = c.eax;  // 002FEECE mov edi, eax
    if (int32_t(c.edi) <= int32_t(0x1u)) goto loc_002FEF11;  // 002FEED3 jle 0x002FEF11
    Push(c, c.esi);  // 002FEED5 push esi
    c.esi = 0u;  // 002FEED6 xor esi, esi
    if (int32_t(c.edi) <= 0) goto loc_002FEF10;  // 002FEEDA jle 0x002FEF10
    c.esp = c.esp;  // 002FEEDC lea esp, [esp]
loc_002FEEE0:
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.esp + c.esi * 1 + 0xCu)))));  // 002FEEE0 movsx edx, byte ptr [esp+esi*1+0x0C]
    Push(c, c.edx);  // 002FEEE5 push edx
    CallAt(c, 0x001EEFC9, 0x002FEEEB);  // 002FEEE6 call 0x001EEFC9
    c.esp = c.esp + 0x4u;  // 002FEEEB add esp, 0x04
    if (c.eax != 0) goto loc_002FEF0B;  // 002FEEF0 jnz 0x002FEF0B
    if (uint32_t(R8(c.esp + c.esi * 1 + 0xCu)) == 0x5Fu) goto loc_002FEF0B;  // 002FEEF7 jz 0x002FEF0B
    c.eax = c.esp + 0xCu;  // 002FEEF9 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 002FEEFD push eax
    Push(c, 0x831B80u);  // 002FEEFE push 0x831B80
    CallAt(c, 0x002A93D0, 0x002FEF08);  // 002FEF03 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002FEF08 add esp, 0x08
loc_002FEF0B:
    c.esi = c.esi + 1u;  // 002FEF0B inc esi
    if (int32_t(c.esi) < int32_t(c.edi)) goto loc_002FEEE0;  // 002FEF0E jl 0x002FEEE0
loc_002FEF10:
    c.esi = Pop(c);  // 002FEF10 pop esi
loc_002FEF11:
    c.ecx = c.esp + 0x8u;  // 002FEF11 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 002FEF15 push ecx
    c.ecx = c.esp + 0x8u;  // 002FEF16 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x002FEF1F);  // 002FEF1A call 0x0011EB50
    c.eax = R32(c.esp + 0x410u);  // 002FEF1F mov eax, [esp+0x410]
    c.ecx = R32(c.esp + 0x40Cu);  // 002FEF26 mov ecx, [esp+0x40C]
    c.edx = c.esp + 0x4u;  // 002FEF2D lea edx, [esp+0x04]
    Push(c, c.edx);  // 002FEF31 push edx
    Push(c, c.eax);  // 002FEF32 push eax
    Push(c, c.ecx);  // 002FEF33 push ecx
    CallAt(c, 0x002FEC10, 0x002FEF39);  // 002FEF34 call 0x002FEC10
    c.esp = c.esp + 0xCu;  // 002FEF39 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 002FEF3C lea ecx, [esp+0x04]
    CallAt(c, 0x0011D640, 0x002FEF45);  // 002FEF40 call 0x0011D640
    c.edi = Pop(c);  // 002FEF45 pop edi
    c.esp = c.esp + 0x404u;  // 002FEF46 add esp, 0x404
    return Ret(c);  // 002FEF4C ret
}

// Scr_SetEmptyString (002FEF50): an empty script string passed to 0x2fec10
void Scr_SetEmptyString(X86Context& c) {
    Push(c, c.ecx);  // 002FEF50 push ecx
    Push(c, 0x0u);  // 002FEF51 push 0x00
    c.ecx = c.esp + 0x4u;  // 002FEF53 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D5D0, 0x002FEF5C);  // 002FEF57 call 0x0011D5D0
    c.ecx = R32(c.esp + 0x8u);  // 002FEF5C mov ecx, [esp+0x08]
    Push(c, c.eax);  // 002FEF60 push eax
    c.eax = R32(c.esp + 0x10u);  // 002FEF61 mov eax, [esp+0x10]
    Push(c, c.eax);  // 002FEF65 push eax
    Push(c, c.ecx);  // 002FEF66 push ecx
    CallAt(c, 0x002FEC10, 0x002FEF6C);  // 002FEF67 call 0x002FEC10
    c.esp = c.esp + 0xCu;  // 002FEF6C add esp, 0x0C
    c.ecx = c.esp;  // 002FEF6F lea ecx, [esp]
    CallAt(c, 0x0011D640, 0x002FEF77);  // 002FEF72 call 0x0011D640
    c.ecx = Pop(c);  // 002FEF77 pop ecx
    return Ret(c);  // 002FEF78 ret
}

// Scr_SpawnTracer (002FF5A0): a tracer (CG_SpawnTracer) between two points, when a random number (rand & 0x1f) is below the tracer chance (0x94a8e0, or 0x83ed28 for some clients) scaled by 0x83eeac
void Scr_SpawnTracer(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 002FF5A0 push ebp
    c.ebp = c.esp;  // 002FF5A1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002FF5A3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x30u;  // 002FF5A6 sub esp, 0x30
    c.eax = R32(c.ebp + 0xCu);  // 002FF5A9 mov eax, [ebp+0x0C]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 002FF5AC movss xmm1, dword ptr [eax+0x08]
    LoadSS(c, 0, R32(c.eax));  // 002FF5B1 movss xmm0, dword ptr [eax]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002FF5B5 movss [esp+0x18], xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 002FF5BB movss xmm1, dword ptr [eax+0x04]
    c.eax = R32(c.ebp + 0x8u);  // 002FF5C0 mov eax, [ebp+0x08]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002FF5C3 movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002FF5C9 movss [esp+0x14], xmm1
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 002FF5CF movss xmm1, dword ptr [eax+0x08]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002FF5D4 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002FF5DA movaps xmm0, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002FF5DF movaps [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.eax));  // 002FF5E4 movss xmm0, dword ptr [eax]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002FF5E8 movss [esp+0x18], xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 002FF5EE movss xmm1, dword ptr [eax+0x04]
    c.eax = R32(0x95F4D8u);  // 002FF5F3 mov eax, [0x0095F4D8]
    c.eax = R32(c.eax);  // 002FF5F8 mov eax, [eax]
    ua = c.eax;
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002FF5FC movss [esp+0x1C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002FF602 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002FF608 movss [esp+0x14], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002FF60E movaps xmm0, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002FF613 movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x94A8E0u));  // 002FF618 movss xmm0, dword ptr [0x0094A8E0]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002FF620 movss [esp+0x0C], xmm0
    if (ua == 0) goto loc_002FF646;  // 002FF626 jz 0x002FF646
    c.eax = R32(c.eax + 0xA8u);  // 002FF628 mov eax, [eax+0xA8]
    if (c.eax != 0x3u) {  // 002FF631 jz 0x002FF638
        if (c.eax != 0x4u) goto loc_002FF646;  // 002FF636 jnz 0x002FF646
    }
    LoadSS(c, 0, R32(0x83ED28u));  // 002FF638 movss xmm0, dword ptr [0x0083ED28]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002FF640 movss [esp+0x0C], xmm0
loc_002FF646:
    CallAt(c, 0x001EFCC0, 0x002FF64B);  // 002FF646 call 0x001EFCC0
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002FF64B movss xmm0, dword ptr [esp+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EEACu);  // 002FF651 mulss xmm0, [0x0083EEAC]
    c.eax = c.eax & 0x1Fu;  // 002FF659 and eax, 0x1F
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 002FF65C cvtsi2ss xmm1, eax
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 002FF663 jbe 0x002FF677
        Push(c, 0x0u);  // 002FF665 push 0x00
        c.eax = c.esp + 0x24u;  // 002FF667 lea eax, [esp+0x24]
        c.ecx = c.esp + 0x14u;  // 002FF66B lea ecx, [esp+0x14]
        CallAt(c, 0x0027A000, 0x002FF674);  // 002FF66F call 0x0027A000
        c.esp = c.esp + 0x4u;  // 002FF674 add esp, 0x04
    }
    c.esp = c.ebp;  // 002FF677 mov esp, ebp
    c.ebp = Pop(c);  // 002FF679 pop ebp
    return Ret(c);  // 002FF67A ret
}

// Scr_GetPlayerNumbers (002FF760): the entity numbers (+0x224) of the live entities in the list 0x97d370 (count [0x97d36c]) collected and assigned to the out array
void Scr_GetPlayerNumbers(X86Context& c) {
    Push(c, c.ebp);  // 002FF760 push ebp
    c.ebp = c.esp;  // 002FF761 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 002FF763 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x80Cu;  // 002FF766 sub esp, 0x80C
    Push(c, c.ebx);  // 002FF76C push ebx
    Push(c, c.esi);  // 002FF76D push esi
    Push(c, c.edi);  // 002FF76E push edi
    c.eax = 0u;  // 002FF76F xor eax, eax
    W32(c.esp + 0x10u, 0x0u);  // 002FF771 mov dword ptr [esp+0x10], 0x00
    c.ecx = 0x200u;  // 002FF779 mov ecx, 0x200
    c.edi = c.esp + 0x14u;  // 002FF77E lea edi, [esp+0x14]
    x86_rep_stos(c, kernel::g_base, 4);  // 002FF782 rep stosd
    c.edx = R32(0x97D36Cu);  // 002FF784 mov edx, [0x0097D36C]
    c.ebx = R32(c.esp + 0x10u);  // 002FF78A mov ebx, [esp+0x10]
    c.eax = 0x97D370u;  // 002FF78E mov eax, 0x97D370
    c.edx = c.edx * 4 + 0x97D370u;  // 002FF793 lea edx, [edx*4+0x97D370]
    if (c.edx == c.eax) goto loc_002FF7CD;  // 002FF79C jz 0x002FF7CD
    c.edi = c.edi;  // 002FF79E mov edi, edi
loc_002FF7A0:
    c.ecx = R32(c.eax);  // 002FF7A0 mov ecx, [eax]
    if (c.ecx == 0) goto loc_002FF7C6;  // 002FF7A4 jz 0x002FF7C6
    if (uint32_t(R8(c.ecx)) != 0xCu) goto loc_002FF7C6;  // 002FF7A9 jnz 0x002FF7C6
    if (int32_t(c.ebx) >= int32_t(0x200u)) goto loc_002FF7C6;  // 002FF7B1 jnl 0x002FF7C6
    c.ecx = R32(c.ecx + 0x224u);  // 002FF7B3 mov ecx, [ecx+0x224]
    W32(c.esp + c.ebx * 4 + 0x14u, c.ecx);  // 002FF7B9 mov [esp+ebx*4+0x14], ecx
    c.ebx = R32(c.esp + 0x10u);  // 002FF7BD mov ebx, [esp+0x10]
    c.ebx = c.ebx + 1u;  // 002FF7C1 inc ebx
    W32(c.esp + 0x10u, c.ebx);  // 002FF7C2 mov [esp+0x10], ebx
loc_002FF7C6:
    c.eax = c.eax + 0x4u;  // 002FF7C6 add eax, 0x04
    if (c.eax != c.edx) goto loc_002FF7A0;  // 002FF7CB jnz 0x002FF7A0
loc_002FF7CD:
    c.edi = R32(c.ebp + 0x8u);  // 002FF7CD mov edi, [ebp+0x08]
    Push(c, 0x0u);  // 002FF7D0 push 0x00
    Push(c, 0x0u);  // 002FF7D2 push 0x00
    c.ecx = c.edi;  // 002FF7D4 mov ecx, edi
    CallAt(c, 0x00015A90, 0x002FF7DB);  // 002FF7D6 call 0x00015A90
    Push(c, c.ebx);  // 002FF7DB push ebx
    c.ecx = c.edi;  // 002FF7DC mov ecx, edi
    CallAt(c, 0x00015A10, 0x002FF7E3);  // 002FF7DE call 0x00015A10
    c.esi = c.esp + 0x14u;  // 002FF7E3 lea esi, [esp+0x14]
    c.ebx = c.esp + c.ebx * 4 + 0x14u;  // 002FF7E7 lea ebx, [esp+ebx*4+0x14]
    c.edx = c.esi;  // 002FF7EB mov edx, esi
    if (c.edx == c.ebx) goto loc_002FF800;  // 002FF7EF jz 0x002FF800
loc_002FF7F1:
    Push(c, c.esi);  // 002FF7F1 push esi
    c.ecx = c.edi;  // 002FF7F2 mov ecx, edi
    CallAt(c, 0x00015B50, 0x002FF7F9);  // 002FF7F4 call 0x00015B50
    c.esi = c.esi + 0x4u;  // 002FF7F9 add esi, 0x04
    if (c.esi != c.ebx) goto loc_002FF7F1;  // 002FF7FE jnz 0x002FF7F1
loc_002FF800:
    c.edi = Pop(c);  // 002FF800 pop edi
    c.esi = Pop(c);  // 002FF801 pop esi
    c.ebx = Pop(c);  // 002FF802 pop ebx
    c.esp = c.ebp;  // 002FF803 mov esp, ebp
    c.ebp = Pop(c);  // 002FF805 pop ebp
    return Ret(c);  // 002FF806 ret
}

// Scr_SendGameMessageBold (002FF9C0): the text ("gmb \"%s\"") sent to every client
void Scr_SendGameMessageBold(X86Context& c) {
    c.eax = 0x2000u;  // 002FF9C0 mov eax, 0x2000
    CallAt(c, 0x001F0FB0, 0x002FF9CA);  // 002FF9C5 call 0x001F0FB0
    c.eax = R32(c.esp + 0x2004u);  // 002FF9CA mov eax, [esp+0x2004]
    Push(c, c.eax);  // 002FF9D1 push eax
    c.ecx = c.esp + 0x4u;  // 002FF9D2 lea ecx, [esp+0x04]
    Push(c, 0x8325CCu);  // 002FF9D6 push 0x8325CC
    Push(c, c.ecx);  // 002FF9DB push ecx
    CallAt(c, 0x001EE901, 0x002FF9E1);  // 002FF9DC call 0x001EE901
    c.edx = c.esp + 0xCu;  // 002FF9E1 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 002FF9E5 push edx
    Push(c, 0x8325BCu);  // 002FF9E6 push 0x8325BC
    Push(c, 0x8325C4u);  // 002FF9EB push 0x8325C4
    CallAt(c, 0x002A93D0, 0x002FF9F5);  // 002FF9F0 call 0x002A93D0
    c.esp = c.esp + 0x14u;  // 002FF9F5 add esp, 0x14
    c.ecx = c.esp;  // 002FF9F8 mov ecx, esp
    W32(c.ecx, 0x0u);  // 002FF9FA mov dword ptr [ecx], 0x00
    CallAt(c, 0x002BFFD0, 0x002FFA05);  // 002FFA00 call 0x002BFFD0
    c.esp = c.esp + 0x2004u;  // 002FFA05 add esp, 0x2004
    return Ret(c);  // 002FFA0B ret
}

// Scr_SendGameMessage (002FFA10): the text ("gm \"%s\"") sent to every client
void Scr_SendGameMessage(X86Context& c) {
    c.eax = 0x2000u;  // 002FFA10 mov eax, 0x2000
    CallAt(c, 0x001F0FB0, 0x002FFA1A);  // 002FFA15 call 0x001F0FB0
    c.eax = R32(c.esp + 0x2004u);  // 002FFA1A mov eax, [esp+0x2004]
    Push(c, c.eax);  // 002FFA21 push eax
    c.ecx = c.esp + 0x4u;  // 002FFA22 lea ecx, [esp+0x04]
    Push(c, 0x8325CCu);  // 002FFA26 push 0x8325CC
    Push(c, c.ecx);  // 002FFA2B push ecx
    CallAt(c, 0x001EE901, 0x002FFA31);  // 002FFA2C call 0x001EE901
    c.edx = c.esp + 0xCu;  // 002FFA31 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 002FFA35 push edx
    Push(c, 0x8325C0u);  // 002FFA36 push 0x8325C0
    Push(c, 0x8325C4u);  // 002FFA3B push 0x8325C4
    CallAt(c, 0x002A93D0, 0x002FFA45);  // 002FFA40 call 0x002A93D0
    c.esp = c.esp + 0x14u;  // 002FFA45 add esp, 0x14
    c.ecx = c.esp;  // 002FFA48 mov ecx, esp
    W32(c.ecx, 0x0u);  // 002FFA4A mov dword ptr [ecx], 0x00
    CallAt(c, 0x002BFFD0, 0x002FFA55);  // 002FFA50 call 0x002BFFD0
    c.esp = c.esp + 0x2004u;  // 002FFA55 add esp, 0x2004
    return Ret(c);  // 002FFA5B ret
}

// Scr_Call2FE3B0Off (002FFB50): 0x2fe3b0 with the two arguments and 0
void Scr_Call2FE3B0Off(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002FFB50 mov eax, [esp+0x08]
    Push(c, c.ebx);  // 002FFB54 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 002FFB55 mov ebx, [esp+0x08]
    Push(c, 0x0u);  // 002FFB59 push 0x00
    Push(c, c.eax);  // 002FFB5B push eax
    CallAt(c, 0x002FE3B0, 0x002FFB61);  // 002FFB5C call 0x002FE3B0
    c.esp = c.esp + 0x8u;  // 002FFB61 add esp, 0x08
    c.ebx = Pop(c);  // 002FFB64 pop ebx
    return Ret(c);  // 002FFB65 ret
}

// Scr_Call2FE3B0On (002FFB70): 0x2fe3b0 with the two arguments and 1
void Scr_Call2FE3B0On(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002FFB70 mov eax, [esp+0x08]
    Push(c, c.ebx);  // 002FFB74 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 002FFB75 mov ebx, [esp+0x08]
    Push(c, 0x1u);  // 002FFB79 push 0x01
    Push(c, c.eax);  // 002FFB7B push eax
    CallAt(c, 0x002FE3B0, 0x002FFB81);  // 002FFB7C call 0x002FE3B0
    c.esp = c.esp + 0x8u;  // 002FFB81 add esp, 0x08
    c.ebx = Pop(c);  // 002FFB84 pop ebx
    return Ret(c);  // 002FFB85 ret
}

// Scr_PlayLocalSound (002FFB90): a sound alias found (a message when unknown), its configstring index (0xa0..) and "ls %i" sent to a client
void Scr_PlayLocalSound(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 002FFB90 push esi
    c.esi = R32(c.esp + 0xCu);  // 002FFB91 mov esi, [esp+0x0C]
    c.eax = R32(c.esi);  // 002FFB95 mov eax, [esi]
    if (c.eax != 0) {  // 002FFB99 jz 0x002FFBA0
        c.eax = c.eax + 0x6u;  // 002FFB9B add eax, 0x06
        goto loc_002FFBA2;  // 002FFB9E jmp 0x002FFBA2
    }
    c.eax = 0u;  // 002FFBA0 xor eax, eax
loc_002FFBA2:
    Push(c, c.eax);  // 002FFBA2 push eax
    CallAt(c, 0x000C5810, 0x002FFBA8);  // 002FFBA3 call 0x000C5810
    c.esp = c.esp + 0x4u;  // 002FFBA8 add esp, 0x04
    if (c.eax == 0xFFFFFFFFu) {  // 002FFBAE jnz 0x002FFBC0
        c.eax = R32(c.esi);  // 002FFBB0 mov eax, [esi]
        Push(c, c.eax);  // 002FFBB2 push eax
        Push(c, 0x831D2Cu);  // 002FFBB3 push 0x831D2C
        CallAt(c, 0x002A93D0, 0x002FFBBD);  // 002FFBB8 call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 002FFBBD add esp, 0x08
    }
    c.eax = R32(c.esi);  // 002FFBC0 mov eax, [esi]
    ua = c.eax;
    c.esi = Pop(c);  // 002FFBC4 pop esi
    if (ua != 0) {  // 002FFBC5 jz 0x002FFBCC
        c.eax = c.eax + 0x6u;  // 002FFBC7 add eax, 0x06
        goto loc_002FFBCE;  // 002FFBCA jmp 0x002FFBCE
    }
    c.eax = 0u;  // 002FFBCC xor eax, eax
loc_002FFBCE:
    Push(c, c.ebx);  // 002FFBCE push ebx
    Push(c, 0x0u);  // 002FFBCF push 0x00
    Push(c, 0x1u);  // 002FFBD1 push 0x01
    Push(c, 0xA0u);  // 002FFBD3 push 0xA0
    Push(c, c.eax);  // 002FFBD8 push eax
    c.ebx = 0x40u;  // 002FFBD9 mov ebx, 0x40
    CallAt(c, 0x002C39A0, 0x002FFBE3);  // 002FFBDE call 0x002C39A0
    c.ecx = (c.eax & 0xFF);  // 002FFBE3 movzx ecx, al
    Push(c, c.ecx);  // 002FFBE6 push ecx
    Push(c, 0x831D24u);  // 002FFBE7 push 0x831D24
    CallAt(c, 0x002A93D0, 0x002FFBF1);  // 002FFBEC call 0x002A93D0
    c.edx = R32(c.esp + 0x20u);  // 002FFBF1 mov edx, [esp+0x20]
    Push(c, c.edx);  // 002FFBF5 push edx
    CallAt(c, 0x002BFFD0, 0x002FFBFB);  // 002FFBF6 call 0x002BFFD0
    c.esp = c.esp + 0x1Cu;  // 002FFBFB add esp, 0x1C
    c.ebx = Pop(c);  // 002FFBFE pop ebx
    return Ret(c);  // 002FFBFF ret
}

// Scr_StartSubtitle (00300360): a script string: Subtitle_Start with its text (jumped to)
void Scr_StartSubtitle(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00300360 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 00300364 mov eax, [eax]
    if (c.eax != 0) {  // 00300368 jz 0x0030037A
        c.eax = c.eax + 0x6u;  // 0030036A add eax, 0x06
        W32(c.esp + 0x4u, 0x0u);  // 0030036D mov dword ptr [esp+0x04], 0x00
        return Jump(c, 0x0032F650);  // 00300375 jmp 0x0032F650
    }
    c.eax = 0u;  // 0030037A xor eax, eax
    W32(c.esp + 0x4u, c.eax);  // 0030037C mov [esp+0x04], eax
    return Jump(c, 0x0032F650);  // 00300380 jmp 0x0032F650
}

// Scr_PlayAmbient (00300750): a script string and a fade: S_AmbientPlay with its text
void Scr_PlayAmbient(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00300750 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 00300754 mov eax, [eax]
    if (c.eax != 0) {  // 00300758 jz 0x0030076D
        c.ecx = R32(c.esp + 0x8u);  // 0030075A mov ecx, [esp+0x08]
        c.edx = c.eax + 0x6u;  // 0030075E lea edx, [eax+0x06]
        c.eax = R32(0x95F4CCu);  // 00300761 mov eax, [0x0095F4CC]
        Push(c, c.ecx);  // 00300766 push ecx
        CallAt(c, 0x002CE370, 0x0030076C);  // 00300767 call 0x002CE370
        return Ret(c);  // 0030076C ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 0030076D mov ecx, [esp+0x08]
    c.eax = R32(0x95F4CCu);  // 00300771 mov eax, [0x0095F4CC]
    c.edx = 0u;  // 00300776 xor edx, edx
    Push(c, c.ecx);  // 00300778 push ecx
    CallAt(c, 0x002CE370, 0x0030077E);  // 00300779 call 0x002CE370
    return Ret(c);  // 0030077E ret
}

// Scr_Call2FE3B0ByName (00300BA0): a name looked up (0x2984f0) and passed as a script string to 0x2fe3b0 with 1
void Scr_Call2FE3B0ByName(X86Context& c) {
    Push(c, c.ecx);  // 00300BA0 push ecx
    c.eax = R32(c.esp + 0xCu);  // 00300BA1 mov eax, [esp+0x0C]
    Push(c, c.ebx);  // 00300BA5 push ebx
    Push(c, c.esi);  // 00300BA6 push esi
    Push(c, c.eax);  // 00300BA7 push eax
    c.eax = R32(0x95F5D8u);  // 00300BA8 mov eax, [0x0095F5D8]
    c.esi = 0u;  // 00300BAD xor esi, esi
    CallAt(c, 0x002984F0, 0x00300BB4);  // 00300BAF call 0x002984F0
    if (c.eax == 0) goto loc_00300BC2;  // 00300BB6 jz 0x00300BC2
    c.esi = R32(c.eax + 0x8u);  // 00300BB8 mov esi, [eax+0x08]
    if (c.esi != 0) goto loc_00300BC2;  // 00300BBD jnz 0x00300BC2
    c.esi = R32(c.eax + 0xCu);  // 00300BBF mov esi, [eax+0x0C]
loc_00300BC2:
    Push(c, c.esi);  // 00300BC2 push esi
    c.ecx = c.esp + 0xCu;  // 00300BC3 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00300BCC);  // 00300BC7 call 0x0011EB50
    c.ebx = R32(c.esp + 0x10u);  // 00300BCC mov ebx, [esp+0x10]
    c.ecx = c.esp + 0x8u;  // 00300BD0 lea ecx, [esp+0x08]
    Push(c, 0x1u);  // 00300BD4 push 0x01
    Push(c, c.ecx);  // 00300BD6 push ecx
    CallAt(c, 0x002FE3B0, 0x00300BDC);  // 00300BD7 call 0x002FE3B0
    c.esp = c.esp + 0x8u;  // 00300BDC add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00300BDF lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x00300BE8);  // 00300BE3 call 0x0011D640
    c.esi = Pop(c);  // 00300BE8 pop esi
    c.ebx = Pop(c);  // 00300BE9 pop ebx
    c.ecx = Pop(c);  // 00300BEA pop ecx
    return Ret(c);  // 00300BEB ret
}

// ScriptEnt_SetSolid (003026C0): an entity handle: a script entity's flag 0x2 of +0x10 cleared, +0x134 set to 1 and relinked; a message for another entity
void ScriptEnt_SetSolid(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 003026C0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 003026C4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 003026C6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0030273B;  // 003026D0 jnl 0x0030273B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003026D2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 003026D9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0030273B;  // 003026DE jnz 0x0030273B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 003026E0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0030273B;  // 003026E9 jz 0x0030273B
    c.edx = R32(0x97A784u);  // 003026EB mov edx, [0x0097A784]
    c.ecx = R32(c.eax + 0x260u);  // 003026F1 mov ecx, [eax+0x260]
    ua = c.ecx; ub = c.edx;
    c.edx = R32(0x97A78Cu);  // 003026F9 mov edx, [0x0097A78C]
    Push(c, c.edi);  // 003026FF push edi
    if (ua == ub) goto loc_0030271C;  // 00302700 jz 0x0030271C
    if (c.ecx == R32(0x97A788u)) goto loc_0030271C;  // 00302708 jz 0x0030271C
    if (c.ecx == c.edx) goto loc_0030273A;  // 0030270C jz 0x0030273A
    c.edi = Pop(c);  // 0030270E pop edi
    W32(c.esp + 0x4u, 0x831E60u);  // 0030270F mov dword ptr [esp+0x04], 0x831E60
    return Jump(c, 0x002A93D0);  // 00302717 jmp 0x002A93D0
loc_0030271C:
    if (c.ecx == c.edx) goto loc_0030273A;  // 0030271E jz 0x0030273A
    c.ecx = R32(c.eax + 0x10u);  // 00302720 mov ecx, [eax+0x10]
    c.ecx = c.ecx & 0xFFFFFFFDu;  // 00302723 and ecx, 0xFFFFFFFD
    c.edi = c.eax;  // 00302726 mov edi, eax
    W32(c.eax + 0x134u, 0x1u);  // 00302728 mov dword ptr [eax+0x134], 0x01
    W32(c.eax + 0x10u, c.ecx);  // 00302732 mov [eax+0x10], ecx
    CallAt(c, 0x002D7FE0, 0x0030273A);  // 00302735 call 0x002D7FE0
loc_0030273A:
    c.edi = Pop(c);  // 0030273A pop edi
loc_0030273B:
    return Ret(c);  // 0030273B ret
}

// Scr_ActorAdvanceAnimTime (00302BE0): an entity handle: the actor's model's anim trees advanced by the frame time (0x8dda9c times 0x83eb4c); al whether there was a model
void Scr_ActorAdvanceAnimTime(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00302BE0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00302BE1 mov ebx, [esp+0x08]
    c.eax = c.ebx;  // 00302BE5 mov eax, ebx
    c.eax = c.eax & 0xFFFu;  // 00302BE7 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.edi);  // 00302BF1 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00302C19;  // 00302BF2 jnl 0x00302C19
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00302BF4 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ebx;  // 00302BFB mov ecx, ebx
    c.ecx = c.ecx >> 12u;  // 00302BFD shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00302C19;  // 00302C02 jnz 0x00302C19
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00302C04 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00302C19;  // 00302C0D jz 0x00302C19
    c.edi = R32(c.eax + 0x240u);  // 00302C0F mov edi, [eax+0x240]
    if (c.edi != 0) goto loc_00302C1E;  // 00302C17 jnz 0x00302C1E
loc_00302C19:
    c.edi = Pop(c);  // 00302C19 pop edi
    SetLow8(c.eax, 0u);  // 00302C1A xor al, al
    c.ebx = Pop(c);  // 00302C1C pop ebx
    return Ret(c);  // 00302C1D ret
loc_00302C1E:
    c.eax = R32(c.edi);  // 00302C1E mov eax, [edi]
    c.eax = R32(c.eax + 0x22Cu);  // 00302C20 mov eax, [eax+0x22C]
    ua = c.eax;
    Push(c, c.esi);  // 00302C28 push esi
    if (ua != 0) {  // 00302C29 jz 0x00302C4E
        c.xmm[0].f[0] = float(int32_t(R32(0x8DDA9Cu)));  // 00302C2B cvtsi2ss xmm0, [0x008DDA9C]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 00302C33 mulss xmm0, [0x0083EB4C]
        Push(c, 0x0u);  // 00302C3B push 0x00
        Push(c, c.ecx);  // 00302C3D push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 00302C3E movss [esp], xmm0
        Push(c, c.eax);  // 00302C43 push eax
        c.esi = 0u;  // 00302C44 xor esi, esi
        CallAt(c, 0x002D7F20, 0x00302C4B);  // 00302C46 call 0x002D7F20
        c.esp = c.esp + 0xCu;  // 00302C4B add esp, 0x0C
    }
    c.edi = R32(c.edi);  // 00302C4E mov edi, [edi]
    c.eax = R32(c.edi + 0x22Cu);  // 00302C50 mov eax, [edi+0x22C]
    if (c.eax == 0) {  // 00302C58 jnz 0x00302C60
        c.esi = Pop(c);  // 00302C5A pop esi
        c.edi = Pop(c);  // 00302C5B pop edi
        SetLow8(c.eax, 0u);  // 00302C5C xor al, al
        c.ebx = Pop(c);  // 00302C5E pop ebx
        return Ret(c);  // 00302C5F ret
    }
    c.xmm[0].f[0] = float(int32_t(R32(0x8DDA9Cu)));  // 00302C60 cvtsi2ss xmm0, [0x008DDA9C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 00302C68 mulss xmm0, [0x0083EB4C]
    SetLow8(c.edx, (c.ebx != 0) ? 1u : 0u);  // 00302C72 setnz dl
    c.esi = 0u;  // 00302C75 xor esi, esi
    Push(c, c.edx);  // 00302C77 push edx
    Push(c, c.ecx);  // 00302C78 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00302C79 movss [esp], xmm0
    Push(c, c.eax);  // 00302C7E push eax
    CallAt(c, 0x002D7F20, 0x00302C84);  // 00302C7F call 0x002D7F20
    c.esp = c.esp + 0xCu;  // 00302C84 add esp, 0x0C
    c.esi = Pop(c);  // 00302C87 pop esi
    c.edi = Pop(c);  // 00302C88 pop edi
    c.ebx = Pop(c);  // 00302C89 pop ebx
    return Ret(c);  // 00302C8A ret
}

// ScriptEnt_MoveAxis (00303080): ecx an entity handle: a script entity moved (Mover_SetupMove) along one axis by a distance over a time; a message for another entity
void ScriptEnt_MoveAxis(X86Context& c) {
    Push(c, c.ebp);  // 00303080 push ebp
    c.ebp = c.esp;  // 00303081 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00303083 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00303086 sub esp, 0x10
    c.eax = c.ecx;  // 00303089 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0030308B and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00303149;  // 00303095 jnl 0x00303149
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0030309B mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 003030A2 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00303149;  // 003030A7 jnz 0x00303149
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 003030AD mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00303149;  // 003030B6 jz 0x00303149
    c.ecx = R32(c.eax + 0x260u);  // 003030BC mov ecx, [eax+0x260]
    if (c.ecx == R32(0x97A784u)) goto loc_003030EB;  // 003030C8 jz 0x003030EB
    if (c.ecx == R32(0x97A788u)) goto loc_003030EB;  // 003030D0 jz 0x003030EB
    if (c.ecx == R32(0x97A78Cu)) goto loc_003030EB;  // 003030D8 jz 0x003030EB
    Push(c, 0x831E60u);  // 003030DA push 0x831E60
    CallAt(c, 0x002A93D0, 0x003030E4);  // 003030DF call 0x002A93D0
    c.esp = c.esp + 0x4u;  // 003030E4 add esp, 0x04
    c.esp = c.ebp;  // 003030E7 mov esp, ebp
    c.ebp = Pop(c);  // 003030E9 pop ebp
    return Ret(c);  // 003030EA ret
loc_003030EB:
    if ((uint32_t(R8(c.eax + 0x2A4u)) & 0x10u) != 0) goto loc_00303149;  // 003030F2 jnz 0x00303149
    LoadSS(c, 0, R32(c.eax + 0x140u));  // 003030F4 movss xmm0, dword ptr [eax+0x140]
    c.ecx = R32(c.ebp + 0x8u);  // 003030FC mov ecx, [ebp+0x08]
    c.edx = R32(c.ebp + 0x14u);  // 003030FF mov edx, [ebp+0x14]
    W32(c.esp, c.xmm[0].u[0]);  // 00303102 movss [esp], xmm0
    LoadSS(c, 0, R32(c.eax + 0x144u));  // 00303107 movss xmm0, dword ptr [eax+0x144]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0030310F movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0x148u));  // 00303115 movss xmm0, dword ptr [eax+0x148]
    c.ecx = c.esp + c.ecx * 4;  // 0030311D lea ecx, [esp+ecx*4]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00303120 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.ecx));  // 00303126 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ebp + 0xCu);  // 0030312A addss xmm0, [ebp+0x0C]
    W32(c.ecx, c.xmm[0].u[0]);  // 0030312F movss [ecx], xmm0
    c.ecx = R32(c.ebp + 0x18u);  // 00303133 mov ecx, [ebp+0x18]
    Push(c, c.ecx);  // 00303136 push ecx
    c.ecx = R32(c.ebp + 0x10u);  // 00303137 mov ecx, [ebp+0x10]
    Push(c, c.edx);  // 0030313A push edx
    Push(c, c.ecx);  // 0030313B push ecx
    c.edx = c.esp + 0xCu;  // 0030313C lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00303140 push edx
    CallAt(c, 0x00302870, 0x00303146);  // 00303141 call 0x00302870
    c.esp = c.esp + 0x10u;  // 00303146 add esp, 0x10
loc_00303149:
    c.esp = c.ebp;  // 00303149 mov esp, ebp
    c.ebp = Pop(c);  // 0030314B pop ebp
    return Ret(c);  // 0030314C ret
}
}  // namespace
DECOMP_FUNC(002FBBA0) { decomp::ScrEvent_QueueFloat(ctx); }
DECOMP_FUNC(002FBCD0) { decomp::ScrEvent_QueueString(ctx); }
DECOMP_FUNC(002FBF20) { decomp::Scr_DebugLine(ctx); }
DECOMP_FUNC(002FBF80) { decomp::Scr_DebugPrint3D(ctx); }
DECOMP_FUNC(002FBFF0) { decomp::ScrNotifyMap_EraseKey(ctx); }
DECOMP_FUNC(002FC110) { decomp::ScrEntWait_Think(ctx); }
DECOMP_FUNC(002FC9D0) { decomp::Scr_SetReverb(ctx); }
DECOMP_FUNC(002FCA80) { decomp::Scr_ClosePopup(ctx); }
DECOMP_FUNC(002FD1E0) { decomp::Scr_ShakeRumble(ctx); }
DECOMP_FUNC(002FD2D0) { decomp::Scr_ShakeRumbleNamed(ctx); }
DECOMP_FUNC(002FD570) { decomp::Scr_LoadAnimTreeFromCvars(ctx); }
DECOMP_FUNC(002FD970) { decomp::DynArray_AssignRange(ctx); }
DECOMP_FUNC(002FDED0) { decomp::Scr_SendCommand(ctx); }
DECOMP_FUNC(002FEB50) { decomp::Scr_SetLocalizedInt(ctx); }
DECOMP_FUNC(002FEE50) { decomp::Scr_SetStringByName(ctx); }
DECOMP_FUNC(002FEEA0) { decomp::Scr_SetLocalizedInt2(ctx); }
DECOMP_FUNC(002FEF50) { decomp::Scr_SetEmptyString(ctx); }
DECOMP_FUNC(002FF5A0) { decomp::Scr_SpawnTracer(ctx); }
DECOMP_FUNC(002FF760) { decomp::Scr_GetPlayerNumbers(ctx); }
DECOMP_FUNC(002FF9C0) { decomp::Scr_SendGameMessageBold(ctx); }
DECOMP_FUNC(002FFA10) { decomp::Scr_SendGameMessage(ctx); }
DECOMP_FUNC(002FFB50) { decomp::Scr_Call2FE3B0Off(ctx); }
DECOMP_FUNC(002FFB70) { decomp::Scr_Call2FE3B0On(ctx); }
DECOMP_FUNC(002FFB90) { decomp::Scr_PlayLocalSound(ctx); }
DECOMP_FUNC(00300360) { decomp::Scr_StartSubtitle(ctx); }
DECOMP_FUNC(00300750) { decomp::Scr_PlayAmbient(ctx); }
DECOMP_FUNC(00300BA0) { decomp::Scr_Call2FE3B0ByName(ctx); }
DECOMP_FUNC(003026C0) { decomp::ScriptEnt_SetSolid(ctx); }
DECOMP_FUNC(00302BE0) { decomp::Scr_ActorAdvanceAnimTime(ctx); }
DECOMP_FUNC(00303080) { decomp::ScriptEnt_MoveAxis(ctx); }

// ---- a3 round 1 ----
// Agent 3, round 1: small functions of 0x1E0000 and above: at-exit and static-init code of script globals and a script key table getter.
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

// ScriptKeyTable_GetArray9EF08B23 (001E6300): the array under the key 0x9EF08B23 of the script key table 0xC before ecx, copied (0x1E60D0) into the result in the first argument, or empty; returns that argument (ret 4)
void ScriptKeyTable_GetArray9EF08B23(X86Context& c) {
    Push(c, c.ecx);  // 001E6300 push ecx
    Push(c, c.esi);  // 001E6301 push esi
    c.esi = R32(c.esp + 0xCu);  // 001E6302 mov esi, [esp+0x0C]
    Push(c, 0x9EF08B23u);  // 001E6306 push 0x9EF08B23
    Push(c, c.esi);  // 001E630B push esi
    c.ecx = c.ecx + 0xFFFFFFF4u;  // 001E630C add ecx, 0xFFFFFFF4
    W32(c.esp + 0xCu, 0x0u);  // 001E630F mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x001E60D0, 0x001E631C);  // 001E6317 call 0x001E60D0
    c.eax = c.esi;  // 001E631C mov eax, esi
    c.esi = Pop(c);  // 001E631E pop esi
    c.ecx = Pop(c);  // 001E631F pop ecx
    return Ret(c, 0x4);  // 001E6320 ret 0x04
}

// AtExit_ReleaseScriptString_971908 (00379B10): at exit: the script string 0x971908 released
void AtExit_ReleaseScriptString_971908(X86Context& c) {
    c.ecx = 0x971908u;  // 00379B10 mov ecx, 0x971908
    return Jump(c, 0x0011D640);  // 00379B15 jmp 0x0011D640
}

// AtExit_ReleaseScriptStrings_986028 (00379B30): at exit: the script strings 0x986028 and 0x985EC0 released
void AtExit_ReleaseScriptStrings_986028(X86Context& c) {
    c.ecx = 0x986028u;  // 00379B30 mov ecx, 0x986028
    CallAt(c, 0x0011D640, 0x00379B3A);  // 00379B35 call 0x0011D640
    c.ecx = 0x985EC0u;  // 00379B3A mov ecx, 0x985EC0
    return Jump(c, 0x0011D640);  // 00379B3F jmp 0x0011D640
}

// StaticInit_List_8feba0 (00379D70): static init: the anim notetrack list 0x8FEBA0 made empty (count 0, its head node 0x8FEBA4 linked to itself through 0x8FEBA8)
void StaticInit_List_8feba0(X86Context& c) {
    c.eax = 0u;  // 00379D70 xor eax, eax
    W32(0x8FEBA0u, c.eax);  // 00379D72 mov [0x008FEBA0], eax
    W32(0x8FEBA4u, 0x8FEBA8u);  // 00379D77 mov dword ptr [0x008FEBA4], 0x8FEBA8
    W32(0x8FEBA8u, c.eax);  // 00379D81 mov [0x008FEBA8], eax
    W32(0x8FEBACu, 0x8FEBA4u);  // 00379D86 mov dword ptr [0x008FEBAC], 0x8FEBA4
    return Ret(c);  // 00379D90 ret
}

// AtExit_ScrFree_922e90 (00379E50): at exit: the reference count (+4, 16 bits) of the script object 0x922E90 dropped, and the object freed (Scr_Free) when none are left
void AtExit_ScrFree_922e90(X86Context& c) {
    c.eax = R32(0x922E90u);  // 00379E50 mov eax, [0x00922E90]
    if (c.eax == 0) goto loc_00379E6E;  // 00379E57 jz 0x00379E6E
    c.ecx = c.eax;  // 00379E59 mov ecx, eax
    c.eax = c.eax + 0x4u;  // 00379E5B add eax, 0x04
    W16(c.eax, uint16_t(uint32_t(R16(c.eax)) - 1u));  // 00379E5E dec word ptr [eax]
    if (int16_t(uint32_t(R16(c.eax))) > int16_t(0x0u)) goto loc_00379E6E;  // 00379E65 jnle 0x00379E6E
    Push(c, c.ecx);  // 00379E67 push ecx
    CallAt(c, 0x002F5E10, 0x00379E6D);  // 00379E68 call 0x002F5E10
    c.ecx = Pop(c);  // 00379E6D pop ecx
loc_00379E6E:
    return Ret(c);  // 00379E6E ret
}

// AtExit_ScriptKeyTable (00379E70): at exit: the script key table 0x922E94 cleared
void AtExit_ScriptKeyTable(X86Context& c) {
    c.ecx = 0x922E94u;  // 00379E70 mov ecx, 0x922E94
    return Jump(c, 0x0011E910);  // 00379E75 jmp 0x0011E910
}
}  // namespace decomp

DECOMP_FUNC(001E6300) { decomp::ScriptKeyTable_GetArray9EF08B23(ctx); }
DECOMP_FUNC(00379B10) { decomp::AtExit_ReleaseScriptString_971908(ctx); }
DECOMP_FUNC(00379B30) { decomp::AtExit_ReleaseScriptStrings_986028(ctx); }
DECOMP_FUNC(00379D70) { decomp::StaticInit_List_8feba0(ctx); }
DECOMP_FUNC(00379E50) { decomp::AtExit_ScrFree_922e90(ctx); }
DECOMP_FUNC(00379E70) { decomp::AtExit_ScriptKeyTable(ctx); }
// ---- a1 round 1 ----
// Agent 1, round 1: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// AeThreadFunctor4_ent_f_f_b_Invoke (0017A3A0): a script functor run: its function (+4) called with its entity, two floats and a bool (+8..+0x14)
void AeThreadFunctor4_ent_f_f_b_Invoke(X86Context& c) {
    c.edx = R32(c.ecx + 0x10u);  // 0017A3A0 mov edx, [ecx+0x10]
    c.eax = 0u;  // 0017A3A3 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x14u)));  // 0017A3A5 mov al, byte ptr [ecx+0x14]
    Push(c, c.eax);  // 0017A3A8 push eax
    c.eax = R32(c.ecx + 0xCu);  // 0017A3A9 mov eax, [ecx+0x0C]
    Push(c, c.edx);  // 0017A3AC push edx
    c.edx = R32(c.ecx + 0x8u);  // 0017A3AD mov edx, [ecx+0x08]
    Push(c, c.eax);  // 0017A3B0 push eax
    Push(c, c.ecx);  // 0017A3B1 push ecx
    c.eax = c.esp;  // 0017A3B2 mov eax, esp
    W32(c.eax, c.edx);  // 0017A3B4 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0017A3B9);  // 0017A3B6 call [ecx+0x04]
    c.esp = c.esp + 0x10u;  // 0017A3B9 add esp, 0x10
    return Ret(c);  // 0017A3BC ret
}

// AeThreadFunctor3_ent_vec_b_Invoke (0017AB40): a script functor run: its function (+4) called with its entity (+8), vector (+0xC) and bool (+0x18)
void AeThreadFunctor3_ent_vec_b_Invoke(X86Context& c) {
    c.eax = 0u;  // 0017AB40 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x18u)));  // 0017AB42 mov al, byte ptr [ecx+0x18]
    Push(c, c.esi);  // 0017AB45 push esi
    c.edx = c.ecx + 0xCu;  // 0017AB46 lea edx, [ecx+0x0C]
    c.esi = R32(c.edx);  // 0017AB49 mov esi, [edx]
    Push(c, c.eax);  // 0017AB4B push eax
    c.esp = c.esp - 0xCu;  // 0017AB4C sub esp, 0x0C
    c.eax = c.esp;  // 0017AB4F mov eax, esp
    W32(c.eax, c.esi);  // 0017AB51 mov [eax], esi
    c.esi = R32(c.edx + 0x4u);  // 0017AB53 mov esi, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 0017AB56 mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.esi);  // 0017AB59 mov [eax+0x04], esi
    W32(c.eax + 0x8u, c.edx);  // 0017AB5C mov [eax+0x08], edx
    c.edx = R32(c.ecx + 0x8u);  // 0017AB5F mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0017AB62 push ecx
    c.eax = c.esp;  // 0017AB63 mov eax, esp
    W32(c.eax, c.edx);  // 0017AB65 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0017AB6A);  // 0017AB67 call [ecx+0x04]
    c.esp = c.esp + 0x14u;  // 0017AB6A add esp, 0x14
    c.esi = Pop(c);  // 0017AB6D pop esi
    return Ret(c);  // 0017AB6E ret
}

// AeThreadFunctor4_ent_ent_str_vec_DeletingDtor (0017B680): a script functor's deleting destructor: destructed (0x17B6A0) and freed through the script interface (0x92292C) when bit 0 of the flag is set
void AeThreadFunctor4_ent_ent_str_vec_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0017B680 push esi
    c.esi = c.ecx;  // 0017B681 mov esi, ecx
    CallAt(c, 0x0017B6A0, 0x0017B688);  // 0017B683 call 0x0017B6A0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0017B68D jz 0x0017B699
        Push(c, c.esi);  // 0017B68F push esi
        CallAt(c, R32(0x92292Cu), 0x0017B696);  // 0017B690 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0017B696 add esp, 0x04
    }
    c.eax = c.esi;  // 0017B699 mov eax, esi
    c.esi = Pop(c);  // 0017B69B pop esi
    return Ret(c, 0x4);  // 0017B69C ret 0x04
}

// AeThreadFunctor5_ent_ent_i_str_b_DeletingDtor (0017B6F0): the same with the destructor 0x17B710
void AeThreadFunctor5_ent_ent_i_str_b_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0017B6F0 push esi
    c.esi = c.ecx;  // 0017B6F1 mov esi, ecx
    CallAt(c, 0x0017B710, 0x0017B6F8);  // 0017B6F3 call 0x0017B710
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0017B6FD jz 0x0017B709
        Push(c, c.esi);  // 0017B6FF push esi
        CallAt(c, R32(0x92292Cu), 0x0017B706);  // 0017B700 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0017B706 add esp, 0x04
    }
    c.eax = c.esi;  // 0017B709 mov eax, esi
    c.esi = Pop(c);  // 0017B70B pop esi
    return Ret(c, 0x4);  // 0017B70C ret 0x04
}

// AeThreadFunctor5_ent_vec_str_vec_f_DeletingDtor (0017B7D0): the same with the destructor 0x17B7F0
void AeThreadFunctor5_ent_vec_str_vec_f_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0017B7D0 push esi
    c.esi = c.ecx;  // 0017B7D1 mov esi, ecx
    CallAt(c, 0x0017B7F0, 0x0017B7D8);  // 0017B7D3 call 0x0017B7F0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0017B7DD jz 0x0017B7E9
        Push(c, c.esi);  // 0017B7DF push esi
        CallAt(c, R32(0x92292Cu), 0x0017B7E6);  // 0017B7E0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0017B7E6 add esp, 0x04
    }
    c.eax = c.esi;  // 0017B7E9 mov eax, esi
    c.esi = Pop(c);  // 0017B7EB pop esi
    return Ret(c, 0x4);  // 0017B7EC ret 0x04
}

// AeThreadFunctor5_ent_ent_RespawnerAttributes_i_str_DeletingDtor (0017B840): the same with the destructor 0x17B860
void AeThreadFunctor5_ent_ent_RespawnerAttributes_i_str_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0017B840 push esi
    c.esi = c.ecx;  // 0017B841 mov esi, ecx
    CallAt(c, 0x0017B860, 0x0017B848);  // 0017B843 call 0x0017B860
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0017B84D jz 0x0017B859
        Push(c, c.esi);  // 0017B84F push esi
        CallAt(c, R32(0x92292Cu), 0x0017B856);  // 0017B850 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0017B856 add esp, 0x04
    }
    c.eax = c.esi;  // 0017B859 mov eax, esi
    c.esi = Pop(c);  // 0017B85B pop esi
    return Ret(c, 0x4);  // 0017B85C ret 0x04
}

// AeThreadFunctor2_ent_RespawnerAttributes_DeletingDtor (0017B8C0): the same with the destructor 0x17B8E0
void AeThreadFunctor2_ent_RespawnerAttributes_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0017B8C0 push esi
    c.esi = c.ecx;  // 0017B8C1 mov esi, ecx
    CallAt(c, 0x0017B8E0, 0x0017B8C8);  // 0017B8C3 call 0x0017B8E0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0017B8CD jz 0x0017B8D9
        Push(c, c.esi);  // 0017B8CF push esi
        CallAt(c, R32(0x92292Cu), 0x0017B8D6);  // 0017B8D0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0017B8D6 add esp, 0x04
    }
    c.eax = c.esi;  // 0017B8D9 mov eax, esi
    c.esi = Pop(c);  // 0017B8DB pop esi
    return Ret(c, 0x4);  // 0017B8DC ret 0x04
}

// AeThreadFunctor4_ent_str_i_str_DeletingDtor (0017B930): the same with the destructor 0x17B950
void AeThreadFunctor4_ent_str_i_str_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0017B930 push esi
    c.esi = c.ecx;  // 0017B931 mov esi, ecx
    CallAt(c, 0x0017B950, 0x0017B938);  // 0017B933 call 0x0017B950
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0017B93D jz 0x0017B949
        Push(c, c.esi);  // 0017B93F push esi
        CallAt(c, R32(0x92292Cu), 0x0017B946);  // 0017B940 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0017B946 add esp, 0x04
    }
    c.eax = c.esi;  // 0017B949 mov eax, esi
    c.esi = Pop(c);  // 0017B94B pop esi
    return Ret(c, 0x4);  // 0017B94C ret 0x04
}

// AeThreadFunctor4_ent_ent_arrf_i_DeletingDtor (0017C8B0): the same with the destructor 0x17C8D0
void AeThreadFunctor4_ent_ent_arrf_i_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0017C8B0 push esi
    c.esi = c.ecx;  // 0017C8B1 mov esi, ecx
    CallAt(c, 0x0017C8D0, 0x0017C8B8);  // 0017C8B3 call 0x0017C8D0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0017C8BD jz 0x0017C8C9
        Push(c, c.esi);  // 0017C8BF push esi
        CallAt(c, R32(0x92292Cu), 0x0017C8C6);  // 0017C8C0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0017C8C6 add esp, 0x04
    }
    c.eax = c.esi;  // 0017C8C9 mov eax, esi
    c.esi = Pop(c);  // 0017C8CB pop esi
    return Ret(c, 0x4);  // 0017C8CC ret 0x04
}

// AeThreadFunctor9_ent_ent_arrent_f_f_hash_hash_i_arr_DeletingDtor (0017C920): the same with the destructor 0x17C940
void AeThreadFunctor9_ent_ent_arrent_f_f_hash_hash_i_arr_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0017C920 push esi
    c.esi = c.ecx;  // 0017C921 mov esi, ecx
    CallAt(c, 0x0017C940, 0x0017C928);  // 0017C923 call 0x0017C940
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0017C92D jz 0x0017C939
        Push(c, c.esi);  // 0017C92F push esi
        CallAt(c, R32(0x92292Cu), 0x0017C936);  // 0017C930 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0017C936 add esp, 0x04
    }
    c.eax = c.esi;  // 0017C939 mov eax, esi
    c.esi = Pop(c);  // 0017C93B pop esi
    return Ret(c, 0x4);  // 0017C93C ret 0x04
}

// AeThreadFunctor4_ent_ent_ent_arrent_DeletingDtor (0017C9A0): the same with the destructor 0x17C9C0
void AeThreadFunctor4_ent_ent_ent_arrent_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0017C9A0 push esi
    c.esi = c.ecx;  // 0017C9A1 mov esi, ecx
    CallAt(c, 0x0017C9C0, 0x0017C9A8);  // 0017C9A3 call 0x0017C9C0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0017C9AD jz 0x0017C9B9
        Push(c, c.esi);  // 0017C9AF push esi
        CallAt(c, R32(0x92292Cu), 0x0017C9B6);  // 0017C9B0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0017C9B6 add esp, 0x04
    }
    c.eax = c.esi;  // 0017C9B9 mov eax, esi
    c.esi = Pop(c);  // 0017C9BB pop esi
    return Ret(c, 0x4);  // 0017C9BC ret 0x04
}

}  // namespace
}  // namespace
DECOMP_FUNC(0017A3A0) { decomp::AeThreadFunctor4_ent_f_f_b_Invoke(ctx); }
DECOMP_FUNC(0017AB40) { decomp::AeThreadFunctor3_ent_vec_b_Invoke(ctx); }
DECOMP_FUNC(0017B680) { decomp::AeThreadFunctor4_ent_ent_str_vec_DeletingDtor(ctx); }
DECOMP_FUNC(0017B6F0) { decomp::AeThreadFunctor5_ent_ent_i_str_b_DeletingDtor(ctx); }
DECOMP_FUNC(0017B7D0) { decomp::AeThreadFunctor5_ent_vec_str_vec_f_DeletingDtor(ctx); }
DECOMP_FUNC(0017B840) { decomp::AeThreadFunctor5_ent_ent_RespawnerAttributes_i_str_DeletingDtor(ctx); }
DECOMP_FUNC(0017B8C0) { decomp::AeThreadFunctor2_ent_RespawnerAttributes_DeletingDtor(ctx); }
DECOMP_FUNC(0017B930) { decomp::AeThreadFunctor4_ent_str_i_str_DeletingDtor(ctx); }
DECOMP_FUNC(0017C8B0) { decomp::AeThreadFunctor4_ent_ent_arrf_i_DeletingDtor(ctx); }
DECOMP_FUNC(0017C920) { decomp::AeThreadFunctor9_ent_ent_arrent_f_f_hash_hash_i_arr_DeletingDtor(ctx); }
DECOMP_FUNC(0017C9A0) { decomp::AeThreadFunctor4_ent_ent_ent_arrent_DeletingDtor(ctx); }

// ---- a3 round 2 ----
// Agent 3, round 2: small functions of 0x1E0000 and above: the script functors (constructors, runs, destructors), the thread starters that make them, the typed script key table getters and setters, their arrays and the entity wait list pruning.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r2.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// AeThreadFunctor4_ent_ent_b_hash_Invoke (001E3DC0): runs a script functor (entity, entity, bool, hash): its function (+4) called with copies of its arguments (+8, +0xC, the byte +0x10, +0x14)
void AeThreadFunctor4_ent_ent_b_hash_Invoke(X86Context& c) {
    c.eax = R32(c.ecx + 0x14u);  // 001E3DC0 mov eax, [ecx+0x14]
    c.edx = 0u;  // 001E3DC3 xor edx, edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x10u)));  // 001E3DC5 mov dl, byte ptr [ecx+0x10]
    Push(c, c.eax);  // 001E3DC8 push eax
    Push(c, c.edx);  // 001E3DC9 push edx
    c.edx = R32(c.ecx + 0xCu);  // 001E3DCA mov edx, [ecx+0x0C]
    Push(c, c.ecx);  // 001E3DCD push ecx
    c.eax = c.esp;  // 001E3DCE mov eax, esp
    W32(c.eax, c.edx);  // 001E3DD0 mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 001E3DD2 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 001E3DD5 push ecx
    c.eax = c.esp;  // 001E3DD6 mov eax, esp
    W32(c.eax, c.edx);  // 001E3DD8 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x001E3DDD);  // 001E3DDA call [ecx+0x04]
    c.esp = c.esp + 0x10u;  // 001E3DDD add esp, 0x10
    return Ret(c);  // 001E3DE0 ret
}

// AeThreadFunctor5_ent_ent_str_ent_ent_Ctor (001E3DF0): constructs a script functor (entity, entity, string, entity, entity): vtable 0x825BC0, the function and arguments stored, the string copied (ScriptString_Copy) (ret 0x18)
void AeThreadFunctor5_ent_ent_str_ent_ent_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001E3DF0 push 0xFFFFFFFF
    Push(c, 0x372178u);  // 001E3DF2 push 0x372178
    c.eax = R32(c.fs_base);  // 001E3DF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E3DFD push eax
    W32(c.fs_base, c.esp);  // 001E3DFE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001E3E05 push ecx
    Push(c, c.esi);  // 001E3E06 push esi
    c.esi = c.ecx;  // 001E3E07 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 001E3E09 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 001E3E0D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 001E3E11 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 001E3E15 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 001E3E18 mov eax, [esp+0x20]
    W32(c.esi, 0x825BC0u);  // 001E3E1C mov dword ptr [esi], 0x825BC0
    c.edx = R32(c.ecx);  // 001E3E22 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 001E3E24 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 001E3E27 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 001E3E29 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 001E3E2D mov [esi+0x0C], ecx
    Push(c, c.edx);  // 001E3E30 push edx
    c.ecx = c.esi + 0x10u;  // 001E3E31 lea ecx, [esi+0x10]
    W32(c.esp + 0x14u, 0x0u);  // 001E3E34 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x001E3E41);  // 001E3E3C call 0x0011D5E0
    c.eax = R32(c.esp + 0x28u);  // 001E3E41 mov eax, [esp+0x28]
    c.ecx = R32(c.eax);  // 001E3E45 mov ecx, [eax]
    c.edx = R32(c.esp + 0x2Cu);  // 001E3E47 mov edx, [esp+0x2C]
    W32(c.esi + 0x14u, c.ecx);  // 001E3E4B mov [esi+0x14], ecx
    c.eax = R32(c.edx);  // 001E3E4E mov eax, [edx]
    c.ecx = R32(c.esp + 0x8u);  // 001E3E50 mov ecx, [esp+0x08]
    W32(c.esi + 0x18u, c.eax);  // 001E3E54 mov [esi+0x18], eax
    c.eax = c.esi;  // 001E3E57 mov eax, esi
    c.esi = Pop(c);  // 001E3E59 pop esi
    W32(c.fs_base, c.ecx);  // 001E3E5A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001E3E61 add esp, 0x10
    return Ret(c, 0x18);  // 001E3E64 ret 0x18
}

// AeThreadFunctor5_ent_ent_str_ent_ent_Invoke (001E3E70): runs a script functor (entity, entity, string, entity, entity): its function (+4) called with copies of its arguments, the string copied
void AeThreadFunctor5_ent_ent_str_ent_ent_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 001E3E70 push ecx
    Push(c, c.esi);  // 001E3E71 push esi
    Push(c, c.ecx);  // 001E3E72 push ecx
    c.esi = c.ecx;  // 001E3E73 mov esi, ecx
    c.ecx = R32(c.esi + 0x18u);  // 001E3E75 mov ecx, [esi+0x18]
    c.eax = c.esp;  // 001E3E78 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 001E3E7A mov [esp+0x08], esp
    Push(c, c.ecx);  // 001E3E7E push ecx
    W32(c.eax, c.ecx);  // 001E3E7F mov [eax], ecx
    c.edx = R32(c.esi + 0x14u);  // 001E3E81 mov edx, [esi+0x14]
    c.eax = c.esp;  // 001E3E84 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 001E3E86 mov [esp+0x0C], esp
    Push(c, c.ecx);  // 001E3E8A push ecx
    W32(c.eax, c.edx);  // 001E3E8B mov [eax], edx
    c.eax = c.esi + 0x10u;  // 001E3E8D lea eax, [esi+0x10]
    c.ecx = c.esp;  // 001E3E90 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 001E3E92 mov [esp+0x10], esp
    Push(c, c.eax);  // 001E3E96 push eax
    CallAt(c, 0x0011D5E0, 0x001E3E9C);  // 001E3E97 call 0x0011D5E0
    Push(c, c.ecx);  // 001E3E9C push ecx
    c.ecx = R32(c.esi + 0xCu);  // 001E3E9D mov ecx, [esi+0x0C]
    c.eax = c.esp;  // 001E3EA0 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001E3EA2 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 001E3EA6 mov [eax], ecx
    c.edx = R32(c.esi + 0x8u);  // 001E3EA8 mov edx, [esi+0x08]
    Push(c, c.ecx);  // 001E3EAB push ecx
    c.eax = c.esp;  // 001E3EAC mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 001E3EAE mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 001E3EB2 mov [eax], edx
    CallAt(c, R32(c.esi + 0x4u), 0x001E3EB7);  // 001E3EB4 call [esi+0x04]
    c.esp = c.esp + 0x14u;  // 001E3EB7 add esp, 0x14
    c.esi = Pop(c);  // 001E3EBA pop esi
    c.ecx = Pop(c);  // 001E3EBB pop ecx
    return Ret(c);  // 001E3EBC ret
}

// AeThreadFunctor4_ent_i_pathnode_str_Ctor (001E3EC0): constructs a script functor (entity, int, path node, string): vtable 0x825BCC, the function and arguments stored, the string copied (ret 0x14)
void AeThreadFunctor4_ent_i_pathnode_str_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001E3EC0 push 0xFFFFFFFF
    Push(c, 0x372178u);  // 001E3EC2 push 0x372178
    c.eax = R32(c.fs_base);  // 001E3EC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E3ECD push eax
    W32(c.fs_base, c.esp);  // 001E3ECE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001E3ED5 push ecx
    Push(c, c.esi);  // 001E3ED6 push esi
    c.esi = c.ecx;  // 001E3ED7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 001E3ED9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 001E3EDD mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 001E3EE1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 001E3EE5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 001E3EE8 mov eax, [esp+0x20]
    W32(c.esi, 0x825BCCu);  // 001E3EEC mov dword ptr [esi], 0x825BCC
    c.edx = R32(c.ecx);  // 001E3EF2 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 001E3EF4 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 001E3EF7 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 001E3EF9 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 001E3EFD mov [esi+0x0C], ecx
    c.ecx = R32(c.esp + 0x28u);  // 001E3F00 mov ecx, [esp+0x28]
    c.eax = R32(c.edx);  // 001E3F04 mov eax, [edx]
    Push(c, c.ecx);  // 001E3F06 push ecx
    c.ecx = c.esi + 0x14u;  // 001E3F07 lea ecx, [esi+0x14]
    W32(c.esp + 0x14u, 0x0u);  // 001E3F0A mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x10u, c.eax);  // 001E3F12 mov [esi+0x10], eax
    CallAt(c, 0x0011D5E0, 0x001E3F1A);  // 001E3F15 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 001E3F1A mov ecx, [esp+0x08]
    c.eax = c.esi;  // 001E3F1E mov eax, esi
    c.esi = Pop(c);  // 001E3F20 pop esi
    W32(c.fs_base, c.ecx);  // 001E3F21 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001E3F28 add esp, 0x10
    return Ret(c, 0x14);  // 001E3F2B ret 0x14
}

// AeThreadFunctor4_ent_i_pathnode_str_Invoke (001E3F30): runs a script functor (entity, int, path node, string): its function (+4) called with copies of its arguments, the string copied
void AeThreadFunctor4_ent_i_pathnode_str_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 001E3F30 push ecx
    Push(c, c.esi);  // 001E3F31 push esi
    c.esi = c.ecx;  // 001E3F32 mov esi, ecx
    Push(c, c.ecx);  // 001E3F34 push ecx
    c.eax = c.esi + 0x14u;  // 001E3F35 lea eax, [esi+0x14]
    c.ecx = c.esp;  // 001E3F38 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 001E3F3A mov [esp+0x08], esp
    Push(c, c.eax);  // 001E3F3E push eax
    CallAt(c, 0x0011D5E0, 0x001E3F44);  // 001E3F3F call 0x0011D5E0
    c.ecx = R32(c.esi + 0x10u);  // 001E3F44 mov ecx, [esi+0x10]
    c.edx = R32(c.esi + 0xCu);  // 001E3F47 mov edx, [esi+0x0C]
    Push(c, c.ecx);  // 001E3F4A push ecx
    Push(c, c.edx);  // 001E3F4B push edx
    Push(c, c.ecx);  // 001E3F4C push ecx
    c.ecx = R32(c.esi + 0x8u);  // 001E3F4D mov ecx, [esi+0x08]
    c.eax = c.esp;  // 001E3F50 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001E3F52 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 001E3F56 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x001E3F5B);  // 001E3F58 call [esi+0x04]
    c.esp = c.esp + 0x10u;  // 001E3F5B add esp, 0x10
    c.esi = Pop(c);  // 001E3F5E pop esi
    c.ecx = Pop(c);  // 001E3F5F pop ecx
    return Ret(c);  // 001E3F60 ret
}

// AeThreadFunctor4_ent_ent_i_vec_Invoke (001E3F70): runs a script functor (entity, entity, int, vector): its function (+4) called with copies of its arguments, the vector (+0x14) by value
void AeThreadFunctor4_ent_ent_i_vec_Invoke(X86Context& c) {
    Push(c, c.esi);  // 001E3F70 push esi
    c.esp = c.esp - 0xCu;  // 001E3F71 sub esp, 0x0C
    c.eax = c.ecx + 0x14u;  // 001E3F74 lea eax, [ecx+0x14]
    c.esi = R32(c.eax);  // 001E3F77 mov esi, [eax]
    c.edx = c.esp;  // 001E3F79 mov edx, esp
    W32(c.edx, c.esi);  // 001E3F7B mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 001E3F7D mov esi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001E3F80 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.esi);  // 001E3F83 mov [edx+0x04], esi
    W32(c.edx + 0x8u, c.eax);  // 001E3F86 mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0x10u);  // 001E3F89 mov edx, [ecx+0x10]
    Push(c, c.edx);  // 001E3F8C push edx
    c.edx = R32(c.ecx + 0xCu);  // 001E3F8D mov edx, [ecx+0x0C]
    Push(c, c.ecx);  // 001E3F90 push ecx
    c.eax = c.esp;  // 001E3F91 mov eax, esp
    W32(c.eax, c.edx);  // 001E3F93 mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 001E3F95 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 001E3F98 push ecx
    c.eax = c.esp;  // 001E3F99 mov eax, esp
    W32(c.eax, c.edx);  // 001E3F9B mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x001E3FA0);  // 001E3F9D call [ecx+0x04]
    c.esp = c.esp + 0x18u;  // 001E3FA0 add esp, 0x18
    c.esi = Pop(c);  // 001E3FA3 pop esi
    return Ret(c);  // 001E3FA4 ret
}

// AeThreadFunctor6_ent_hash_i_str_i_ent_Ctor (001E3FB0): constructs a script functor (entity, hash, int, string, int, entity): vtable 0x825BF0, the function and arguments stored, the string copied (ret 0x1C)
void AeThreadFunctor6_ent_hash_i_str_i_ent_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001E3FB0 push 0xFFFFFFFF
    Push(c, 0x372178u);  // 001E3FB2 push 0x372178
    c.eax = R32(c.fs_base);  // 001E3FB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E3FBD push eax
    W32(c.fs_base, c.esp);  // 001E3FBE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001E3FC5 push ecx
    Push(c, c.esi);  // 001E3FC6 push esi
    c.esi = c.ecx;  // 001E3FC7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 001E3FC9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 001E3FCD mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 001E3FD1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 001E3FD5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 001E3FD8 mov eax, [esp+0x20]
    W32(c.esi, 0x825BF0u);  // 001E3FDC mov dword ptr [esi], 0x825BF0
    c.edx = R32(c.ecx);  // 001E3FE2 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 001E3FE4 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 001E3FE7 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 001E3FE9 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 001E3FED mov [esi+0x0C], ecx
    c.ecx = R32(c.esp + 0x28u);  // 001E3FF0 mov ecx, [esp+0x28]
    c.eax = R32(c.edx);  // 001E3FF4 mov eax, [edx]
    Push(c, c.ecx);  // 001E3FF6 push ecx
    c.ecx = c.esi + 0x14u;  // 001E3FF7 lea ecx, [esi+0x14]
    W32(c.esp + 0x14u, 0x0u);  // 001E3FFA mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x10u, c.eax);  // 001E4002 mov [esi+0x10], eax
    CallAt(c, 0x0011D5E0, 0x001E400A);  // 001E4005 call 0x0011D5E0
    c.edx = R32(c.esp + 0x2Cu);  // 001E400A mov edx, [esp+0x2C]
    c.eax = R32(c.edx);  // 001E400E mov eax, [edx]
    c.ecx = R32(c.esp + 0x30u);  // 001E4010 mov ecx, [esp+0x30]
    W32(c.esi + 0x18u, c.eax);  // 001E4014 mov [esi+0x18], eax
    c.edx = R32(c.ecx);  // 001E4017 mov edx, [ecx]
    c.ecx = R32(c.esp + 0x8u);  // 001E4019 mov ecx, [esp+0x08]
    W32(c.esi + 0x1Cu, c.edx);  // 001E401D mov [esi+0x1C], edx
    c.eax = c.esi;  // 001E4020 mov eax, esi
    c.esi = Pop(c);  // 001E4022 pop esi
    W32(c.fs_base, c.ecx);  // 001E4023 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001E402A add esp, 0x10
    return Ret(c, 0x1C);  // 001E402D ret 0x1C
}

// AeThreadFunctor6_ent_hash_i_str_i_ent_Invoke (001E4030): runs a script functor (entity, hash, int, string, int, entity): its function (+4) called with copies of its arguments, the string copied
void AeThreadFunctor6_ent_hash_i_str_i_ent_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 001E4030 push ecx
    Push(c, c.esi);  // 001E4031 push esi
    Push(c, c.ecx);  // 001E4032 push ecx
    c.esi = c.ecx;  // 001E4033 mov esi, ecx
    c.ecx = R32(c.esi + 0x1Cu);  // 001E4035 mov ecx, [esi+0x1C]
    c.eax = c.esp;  // 001E4038 mov eax, esp
    W32(c.eax, c.ecx);  // 001E403A mov [eax], ecx
    c.edx = R32(c.esi + 0x18u);  // 001E403C mov edx, [esi+0x18]
    W32(c.esp + 0x8u, c.esp);  // 001E403F mov [esp+0x08], esp
    Push(c, c.edx);  // 001E4043 push edx
    Push(c, c.ecx);  // 001E4044 push ecx
    c.eax = c.esi + 0x14u;  // 001E4045 lea eax, [esi+0x14]
    c.ecx = c.esp;  // 001E4048 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 001E404A mov [esp+0x10], esp
    Push(c, c.eax);  // 001E404E push eax
    CallAt(c, 0x0011D5E0, 0x001E4054);  // 001E404F call 0x0011D5E0
    c.ecx = R32(c.esi + 0x10u);  // 001E4054 mov ecx, [esi+0x10]
    c.edx = R32(c.esi + 0xCu);  // 001E4057 mov edx, [esi+0x0C]
    Push(c, c.ecx);  // 001E405A push ecx
    Push(c, c.edx);  // 001E405B push edx
    Push(c, c.ecx);  // 001E405C push ecx
    c.ecx = R32(c.esi + 0x8u);  // 001E405D mov ecx, [esi+0x08]
    c.eax = c.esp;  // 001E4060 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 001E4062 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 001E4066 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x001E406B);  // 001E4068 call [esi+0x04]
    c.esp = c.esp + 0x18u;  // 001E406B add esp, 0x18
    c.esi = Pop(c);  // 001E406E pop esi
    c.ecx = Pop(c);  // 001E406F pop ecx
    return Ret(c);  // 001E4070 ret
}

// AeThreadFunctor5_ent_hash_AnimDirections_AnimAngles_f_Ctor (001E4080): constructs a script functor (entity, hash, anim directions, anim angles, float): vtable 0x825BFC, the function and arguments stored, the two 12-byte values copied (ret 0x18)
void AeThreadFunctor5_ent_hash_AnimDirections_AnimAngles_f_Ctor(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);  // 001E4080 mov edx, [esp+0x08]
    c.eax = c.ecx;  // 001E4084 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 001E4086 mov ecx, [esp+0x04]
    W32(c.eax + 0x4u, c.ecx);  // 001E408A mov [eax+0x04], ecx
    W32(c.eax, 0x825BFCu);  // 001E408D mov dword ptr [eax], 0x825BFC
    c.ecx = R32(c.edx);  // 001E4093 mov ecx, [edx]
    c.edx = R32(c.esp + 0xCu);  // 001E4095 mov edx, [esp+0x0C]
    W32(c.eax + 0x8u, c.ecx);  // 001E4099 mov [eax+0x08], ecx
    c.ecx = R32(c.edx);  // 001E409C mov ecx, [edx]
    W32(c.eax + 0xCu, c.ecx);  // 001E409E mov [eax+0x0C], ecx
    c.ecx = R32(c.esp + 0x10u);  // 001E40A1 mov ecx, [esp+0x10]
    Push(c, c.esi);  // 001E40A5 push esi
    c.esi = R32(c.ecx);  // 001E40A6 mov esi, [ecx]
    c.edx = c.eax + 0x10u;  // 001E40A8 lea edx, [eax+0x10]
    W32(c.edx, c.esi);  // 001E40AB mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 001E40AD mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 001E40B0 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 001E40B3 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 001E40B6 mov [edx+0x08], ecx
    c.ecx = R32(c.esp + 0x18u);  // 001E40B9 mov ecx, [esp+0x18]
    c.esi = R32(c.ecx);  // 001E40BD mov esi, [ecx]
    c.edx = c.eax + 0x1Cu;  // 001E40BF lea edx, [eax+0x1C]
    W32(c.edx, c.esi);  // 001E40C2 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 001E40C4 mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 001E40C7 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 001E40CA mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 001E40CD mov [edx+0x08], ecx
    c.edx = R32(c.esp + 0x1Cu);  // 001E40D0 mov edx, [esp+0x1C]
    c.ecx = R32(c.edx);  // 001E40D4 mov ecx, [edx]
    W32(c.eax + 0x28u, c.ecx);  // 001E40D6 mov [eax+0x28], ecx
    c.esi = Pop(c);  // 001E40D9 pop esi
    return Ret(c, 0x18);  // 001E40DA ret 0x18
}

// AeThreadFunctor5_ent_hash_AnimDirections_AnimAngles_f_Invoke (001E40E0): runs a script functor (entity, hash, anim directions, anim angles, float): its function (+4) called with copies of its arguments, the 12-byte values by value
void AeThreadFunctor5_ent_hash_AnimDirections_AnimAngles_f_Invoke(X86Context& c) {
    c.eax = R32(c.ecx + 0x28u);  // 001E40E0 mov eax, [ecx+0x28]
    Push(c, c.esi);  // 001E40E3 push esi
    Push(c, c.eax);  // 001E40E4 push eax
    c.esp = c.esp - 0xCu;  // 001E40E5 sub esp, 0x0C
    c.edx = c.ecx + 0x1Cu;  // 001E40E8 lea edx, [ecx+0x1C]
    c.esi = R32(c.edx);  // 001E40EB mov esi, [edx]
    c.eax = c.esp;  // 001E40ED mov eax, esp
    W32(c.eax, c.esi);  // 001E40EF mov [eax], esi
    c.esi = R32(c.edx + 0x4u);  // 001E40F1 mov esi, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 001E40F4 mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.esi);  // 001E40F7 mov [eax+0x04], esi
    W32(c.eax + 0x8u, c.edx);  // 001E40FA mov [eax+0x08], edx
    c.eax = c.ecx + 0x10u;  // 001E40FD lea eax, [ecx+0x10]
    c.esi = R32(c.eax);  // 001E4100 mov esi, [eax]
    c.esp = c.esp - 0xCu;  // 001E4102 sub esp, 0x0C
    c.edx = c.esp;  // 001E4105 mov edx, esp
    W32(c.edx, c.esi);  // 001E4107 mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 001E4109 mov esi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001E410C mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.esi);  // 001E410F mov [edx+0x04], esi
    W32(c.edx + 0x8u, c.eax);  // 001E4112 mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0xCu);  // 001E4115 mov edx, [ecx+0x0C]
    Push(c, c.edx);  // 001E4118 push edx
    c.edx = R32(c.ecx + 0x8u);  // 001E4119 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 001E411C push ecx
    c.eax = c.esp;  // 001E411D mov eax, esp
    W32(c.eax, c.edx);  // 001E411F mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x001E4124);  // 001E4121 call [ecx+0x04]
    c.esp = c.esp + 0x24u;  // 001E4124 add esp, 0x24
    c.esi = Pop(c);  // 001E4127 pop esi
    return Ret(c);  // 001E4128 ret
}

// AeThreadFunctor4_ent_hash_i_f_Invoke (001E4130): runs a script functor (entity, hash, int, float): its function (+4) called with copies of its arguments (+8..+0x14)
void AeThreadFunctor4_ent_hash_i_f_Invoke(X86Context& c) {
    c.eax = R32(c.ecx + 0x14u);  // 001E4130 mov eax, [ecx+0x14]
    c.edx = R32(c.ecx + 0x10u);  // 001E4133 mov edx, [ecx+0x10]
    Push(c, c.eax);  // 001E4136 push eax
    c.eax = R32(c.ecx + 0xCu);  // 001E4137 mov eax, [ecx+0x0C]
    Push(c, c.edx);  // 001E413A push edx
    c.edx = R32(c.ecx + 0x8u);  // 001E413B mov edx, [ecx+0x08]
    Push(c, c.eax);  // 001E413E push eax
    Push(c, c.ecx);  // 001E413F push ecx
    c.eax = c.esp;  // 001E4140 mov eax, esp
    W32(c.eax, c.edx);  // 001E4142 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x001E4147);  // 001E4144 call [ecx+0x04]
    c.esp = c.esp + 0x10u;  // 001E4147 add esp, 0x10
    return Ret(c);  // 001E414A ret
}

// AeThreadFunctor4_ent_str_hash_hash_Ctor (001E4280): constructs a script functor (entity, string, hash, hash): vtable 0x825C20, the function and arguments stored, the string copied (ret 0x14)
void AeThreadFunctor4_ent_str_hash_hash_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001E4280 push 0xFFFFFFFF
    Push(c, 0x372178u);  // 001E4282 push 0x372178
    c.eax = R32(c.fs_base);  // 001E4287 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E428D push eax
    W32(c.fs_base, c.esp);  // 001E428E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001E4295 push ecx
    Push(c, c.esi);  // 001E4296 push esi
    c.esi = c.ecx;  // 001E4297 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 001E4299 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 001E429D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 001E42A1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 001E42A5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 001E42A8 mov eax, [esp+0x20]
    W32(c.esi, 0x825C20u);  // 001E42AC mov dword ptr [esi], 0x825C20
    c.edx = R32(c.ecx);  // 001E42B2 mov edx, [ecx]
    Push(c, c.eax);  // 001E42B4 push eax
    c.ecx = c.esi + 0xCu;  // 001E42B5 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 001E42B8 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 001E42C0 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x001E42C8);  // 001E42C3 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 001E42C8 mov ecx, [esp+0x24]
    c.edx = R32(c.ecx);  // 001E42CC mov edx, [ecx]
    c.eax = R32(c.esp + 0x28u);  // 001E42CE mov eax, [esp+0x28]
    W32(c.esi + 0x10u, c.edx);  // 001E42D2 mov [esi+0x10], edx
    c.ecx = R32(c.eax);  // 001E42D5 mov ecx, [eax]
    W32(c.esi + 0x14u, c.ecx);  // 001E42D7 mov [esi+0x14], ecx
    c.ecx = R32(c.esp + 0x8u);  // 001E42DA mov ecx, [esp+0x08]
    c.eax = c.esi;  // 001E42DE mov eax, esi
    c.esi = Pop(c);  // 001E42E0 pop esi
    W32(c.fs_base, c.ecx);  // 001E42E1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001E42E8 add esp, 0x10
    return Ret(c, 0x14);  // 001E42EB ret 0x14
}

// AeThreadFunctor4_ent_str_hash_hash_Invoke (001E42F0): runs a script functor (entity, string, hash, hash): its function (+4) called with copies of its arguments, the string copied
void AeThreadFunctor4_ent_str_hash_hash_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 001E42F0 push ecx
    Push(c, c.esi);  // 001E42F1 push esi
    c.esi = c.ecx;  // 001E42F2 mov esi, ecx
    c.eax = R32(c.esi + 0x14u);  // 001E42F4 mov eax, [esi+0x14]
    c.ecx = R32(c.esi + 0x10u);  // 001E42F7 mov ecx, [esi+0x10]
    Push(c, c.eax);  // 001E42FA push eax
    Push(c, c.ecx);  // 001E42FB push ecx
    Push(c, c.ecx);  // 001E42FC push ecx
    c.edx = c.esi + 0xCu;  // 001E42FD lea edx, [esi+0x0C]
    c.ecx = c.esp;  // 001E4300 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 001E4302 mov [esp+0x10], esp
    Push(c, c.edx);  // 001E4306 push edx
    CallAt(c, 0x0011D5E0, 0x001E430C);  // 001E4307 call 0x0011D5E0
    Push(c, c.ecx);  // 001E430C push ecx
    c.ecx = R32(c.esi + 0x8u);  // 001E430D mov ecx, [esi+0x08]
    c.eax = c.esp;  // 001E4310 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001E4312 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 001E4316 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x001E431B);  // 001E4318 call [esi+0x04]
    c.esp = c.esp + 0x10u;  // 001E431B add esp, 0x10
    c.esi = Pop(c);  // 001E431E pop esi
    c.ecx = Pop(c);  // 001E431F pop ecx
    return Ret(c);  // 001E4320 ret
}

// AeThreadFunctor5_ent_vec_vec_vec_i_Ctor (001E4330): constructs a script functor (entity, vector, vector, vector, int): vtable 0x825C38, the function and arguments stored, the vectors copied (ret 0x18)
void AeThreadFunctor5_ent_vec_vec_vec_i_Ctor(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);  // 001E4330 mov edx, [esp+0x08]
    c.eax = c.ecx;  // 001E4334 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 001E4336 mov ecx, [esp+0x04]
    W32(c.eax + 0x4u, c.ecx);  // 001E433A mov [eax+0x04], ecx
    W32(c.eax, 0x825C38u);  // 001E433D mov dword ptr [eax], 0x825C38
    c.ecx = R32(c.edx);  // 001E4343 mov ecx, [edx]
    W32(c.eax + 0x8u, c.ecx);  // 001E4345 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0xCu);  // 001E4348 mov ecx, [esp+0x0C]
    Push(c, c.esi);  // 001E434C push esi
    c.esi = R32(c.ecx);  // 001E434D mov esi, [ecx]
    c.edx = c.eax + 0xCu;  // 001E434F lea edx, [eax+0x0C]
    W32(c.edx, c.esi);  // 001E4352 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 001E4354 mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 001E4357 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 001E435A mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 001E435D mov [edx+0x08], ecx
    c.ecx = R32(c.esp + 0x14u);  // 001E4360 mov ecx, [esp+0x14]
    c.esi = R32(c.ecx);  // 001E4364 mov esi, [ecx]
    c.edx = c.eax + 0x18u;  // 001E4366 lea edx, [eax+0x18]
    W32(c.edx, c.esi);  // 001E4369 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 001E436B mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 001E436E mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 001E4371 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 001E4374 mov [edx+0x08], ecx
    c.ecx = R32(c.esp + 0x18u);  // 001E4377 mov ecx, [esp+0x18]
    c.esi = R32(c.ecx);  // 001E437B mov esi, [ecx]
    c.edx = c.eax + 0x24u;  // 001E437D lea edx, [eax+0x24]
    W32(c.edx, c.esi);  // 001E4380 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 001E4382 mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 001E4385 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 001E4388 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 001E438B mov [edx+0x08], ecx
    c.edx = R32(c.esp + 0x1Cu);  // 001E438E mov edx, [esp+0x1C]
    c.ecx = R32(c.edx);  // 001E4392 mov ecx, [edx]
    W32(c.eax + 0x30u, c.ecx);  // 001E4394 mov [eax+0x30], ecx
    c.esi = Pop(c);  // 001E4397 pop esi
    return Ret(c, 0x18);  // 001E4398 ret 0x18
}

// AeThreadFunctor5_ent_vec_vec_vec_i_Invoke (001E43A0): runs a script functor (entity, vector, vector, vector, int): its function (+4) called with copies of its arguments, the vectors by value
void AeThreadFunctor5_ent_vec_vec_vec_i_Invoke(X86Context& c) {
    c.eax = R32(c.ecx + 0x30u);  // 001E43A0 mov eax, [ecx+0x30]
    Push(c, c.esi);  // 001E43A3 push esi
    Push(c, c.eax);  // 001E43A4 push eax
    c.esp = c.esp - 0xCu;  // 001E43A5 sub esp, 0x0C
    c.edx = c.ecx + 0x24u;  // 001E43A8 lea edx, [ecx+0x24]
    c.esi = R32(c.edx);  // 001E43AB mov esi, [edx]
    c.eax = c.esp;  // 001E43AD mov eax, esp
    W32(c.eax, c.esi);  // 001E43AF mov [eax], esi
    c.esi = R32(c.edx + 0x4u);  // 001E43B1 mov esi, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 001E43B4 mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.esi);  // 001E43B7 mov [eax+0x04], esi
    W32(c.eax + 0x8u, c.edx);  // 001E43BA mov [eax+0x08], edx
    c.eax = c.ecx + 0x18u;  // 001E43BD lea eax, [ecx+0x18]
    c.esi = R32(c.eax);  // 001E43C0 mov esi, [eax]
    c.esp = c.esp - 0xCu;  // 001E43C2 sub esp, 0x0C
    c.edx = c.esp;  // 001E43C5 mov edx, esp
    W32(c.edx, c.esi);  // 001E43C7 mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 001E43C9 mov esi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001E43CC mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.esi);  // 001E43CF mov [edx+0x04], esi
    W32(c.edx + 0x8u, c.eax);  // 001E43D2 mov [edx+0x08], eax
    c.edx = c.ecx + 0xCu;  // 001E43D5 lea edx, [ecx+0x0C]
    c.esi = R32(c.edx);  // 001E43D8 mov esi, [edx]
    c.esp = c.esp - 0xCu;  // 001E43DA sub esp, 0x0C
    c.eax = c.esp;  // 001E43DD mov eax, esp
    W32(c.eax, c.esi);  // 001E43DF mov [eax], esi
    c.esi = R32(c.edx + 0x4u);  // 001E43E1 mov esi, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 001E43E4 mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.esi);  // 001E43E7 mov [eax+0x04], esi
    W32(c.eax + 0x8u, c.edx);  // 001E43EA mov [eax+0x08], edx
    c.edx = R32(c.ecx + 0x8u);  // 001E43ED mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 001E43F0 push ecx
    c.eax = c.esp;  // 001E43F1 mov eax, esp
    W32(c.eax, c.edx);  // 001E43F3 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x001E43F8);  // 001E43F5 call [ecx+0x04]
    c.esp = c.esp + 0x2Cu;  // 001E43F8 add esp, 0x2C
    c.esi = Pop(c);  // 001E43FB pop esi
    return Ret(c);  // 001E43FC ret
}

// DynArray_Erase28 (001E4880): erases an element of an array of 28-byte records (two script strings each): the ones after it moved down one, the last destroyed (0x458FD0) and the count (+8) taken down (ret 4)
void DynArray_Erase28(X86Context& c) {
    Push(c, c.ebx);  // 001E4880 push ebx
    c.ebx = c.ecx;  // 001E4881 mov ebx, ecx
    c.eax = R32(c.ebx + 0x8u);  // 001E4883 mov eax, [ebx+0x08]
    c.ecx = R32(c.ebx);  // 001E4886 mov ecx, [ebx]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x1Cu));  // 001E4888 imul eax, eax, 0x1C
    c.eax = c.eax + c.ecx;  // 001E488B add eax, ecx
    c.ecx = R32(c.esp + 0x8u);  // 001E488D mov ecx, [esp+0x08]
    if (c.ecx == c.eax) goto loc_001E48EC;  // 001E4893 jz 0x001E48EC
    Push(c, c.edi);  // 001E4895 push edi
    c.edi = c.eax - 0x1Cu;  // 001E4896 lea edi, [eax-0x1C]
    if (c.ecx == c.edi) goto loc_001E48E1;  // 001E489B jz 0x001E48E1
    Push(c, c.esi);  // 001E489D push esi
    c.esi = c.ecx + 0x24u;  // 001E489E lea esi, [ecx+0x24]
loc_001E48A1:
    c.edx = R32(c.esi - 0x8u);  // 001E48A1 mov edx, [esi-0x08]
    c.eax = c.esi - 0x4u;  // 001E48A4 lea eax, [esi-0x04]
    Push(c, c.eax);  // 001E48A7 push eax
    c.ecx = c.esi - 0x20u;  // 001E48A8 lea ecx, [esi-0x20]
    W32(c.esi - 0x24u, c.edx);  // 001E48AB mov [esi-0x24], edx
    CallAt(c, 0x0011D600, 0x001E48B3);  // 001E48AE call 0x0011D600
    c.ecx = R32(c.esi);  // 001E48B3 mov ecx, [esi]
    c.edx = c.esi + 0x4u;  // 001E48B5 lea edx, [esi+0x04]
    W32(c.esi - 0x1Cu, c.ecx);  // 001E48B8 mov [esi-0x1C], ecx
    Push(c, c.edx);  // 001E48BB push edx
    c.ecx = c.esi - 0x18u;  // 001E48BC lea ecx, [esi-0x18]
    CallAt(c, 0x0011D600, 0x001E48C4);  // 001E48BF call 0x0011D600
    c.eax = R32(c.esi + 0x8u);  // 001E48C4 mov eax, [esi+0x08]
    W32(c.esi - 0x14u, c.eax);  // 001E48C7 mov [esi-0x14], eax
    c.ecx = R32(c.esi + 0xCu);  // 001E48CA mov ecx, [esi+0x0C]
    W32(c.esi - 0x10u, c.ecx);  // 001E48CD mov [esi-0x10], ecx
    c.edx = R32(c.esi + 0x10u);  // 001E48D0 mov edx, [esi+0x10]
    W32(c.esi - 0xCu, c.edx);  // 001E48D3 mov [esi-0x0C], edx
    c.esi = c.esi + 0x1Cu;  // 001E48D6 add esi, 0x1C
    c.eax = c.esi - 0x24u;  // 001E48D9 lea eax, [esi-0x24]
    if (c.eax != c.edi) goto loc_001E48A1;  // 001E48DE jnz 0x001E48A1
    c.esi = Pop(c);  // 001E48E0 pop esi
loc_001E48E1:
    c.ecx = c.edi;  // 001E48E1 mov ecx, edi
    CallAt(c, 0x00458FD0, 0x001E48E8);  // 001E48E3 call 0x00458FD0
    W32(c.ebx + 0x8u, R32(c.ebx + 0x8u) - 1u);  // 001E48E8 dec [ebx+0x08]
    c.edi = Pop(c);  // 001E48EB pop edi
loc_001E48EC:
    c.ebx = Pop(c);  // 001E48EC pop ebx
    return Ret(c, 0x4);  // 001E48ED ret 0x04
}

// Scr_CallThread_vt00825be4_2 (001E4C00): starts a script thread with a two-argument functor (vtable 0x825BE4, 20 bytes from the script allocator 0x922928) through the script interface (0x922168), then waits a frame (Scr_WaitFrames) when the interface asks (0x92218C); returns the thread
void Scr_CallThread_vt00825be4_2(X86Context& c) {
    Push(c, 0x14u);  // 001E4C00 push 0x14
    CallAt(c, R32(0x922928u), 0x001E4C08);  // 001E4C02 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 001E4C08 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 001E4C0C add esp, 0x04
    if (c.eax != 0) {  // 001E4C11 jz 0x001E4C37
        c.edx = R32(c.esp + 0x14u);  // 001E4C13 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 001E4C17 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 001E4C1A mov edx, [esp+0x1C]
        W32(c.eax, 0x825BE4u);  // 001E4C1E mov dword ptr [eax], 0x825BE4
        W32(c.eax + 0x8u, c.ecx);  // 001E4C24 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 001E4C27 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 001E4C29 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 001E4C2C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 001E4C30 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 001E4C32 mov [eax+0x10], edx
        goto loc_001E4C39;  // 001E4C35 jmp 0x001E4C39
    }
    c.eax = 0u;  // 001E4C37 xor eax, eax
loc_001E4C39:
    c.edx = R32(c.esp + 0x4u);  // 001E4C39 mov edx, [esp+0x04]
    Push(c, c.esi);  // 001E4C3D push esi
    Push(c, c.edx);  // 001E4C3E push edx
    c.edx = R32(c.esp + 0x10u);  // 001E4C3F mov edx, [esp+0x10]
    Push(c, c.eax);  // 001E4C43 push eax
    c.eax = R32(c.esp + 0x1Cu);  // 001E4C44 mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 001E4C48 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 001E4C49 mov ecx, [esp+0x1C]
    Push(c, c.eax);  // 001E4C4D push eax
    Push(c, c.ecx);  // 001E4C4E push ecx
    Push(c, c.edx);  // 001E4C4F push edx
    CallAt(c, R32(0x922168u), 0x001E4C56);  // 001E4C50 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001E4C56 add esp, 0x18
    c.esi = c.eax;  // 001E4C59 mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x001E4C61);  // 001E4C5B call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 001E4C63 jz 0x001E4C6F
        Push(c, 0x0u);  // 001E4C65 push 0x00
        CallAt(c, 0x0011E540, 0x001E4C6C);  // 001E4C67 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 001E4C6C add esp, 0x04
    }
    c.eax = c.esi;  // 001E4C6F mov eax, esi
    c.esi = Pop(c);  // 001E4C71 pop esi
    return Ret(c);  // 001E4C72 ret
}

// Scr_CallThread_ent_f_ent_3 (001E4C80): starts a script thread with an (entity, float, entity) functor (vtable 0x7F4BFC) as Scr_CallThread_vt00825be4_2 does
void Scr_CallThread_ent_f_ent_3(X86Context& c) {
    Push(c, 0x14u);  // 001E4C80 push 0x14
    CallAt(c, R32(0x922928u), 0x001E4C88);  // 001E4C82 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 001E4C88 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 001E4C8C add esp, 0x04
    if (c.eax != 0) {  // 001E4C91 jz 0x001E4CB7
        c.edx = R32(c.esp + 0x14u);  // 001E4C93 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 001E4C97 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 001E4C9A mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4BFCu);  // 001E4C9E mov dword ptr [eax], 0x7F4BFC
        W32(c.eax + 0x8u, c.ecx);  // 001E4CA4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 001E4CA7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 001E4CA9 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 001E4CAC mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 001E4CB0 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 001E4CB2 mov [eax+0x10], edx
        goto loc_001E4CB9;  // 001E4CB5 jmp 0x001E4CB9
    }
    c.eax = 0u;  // 001E4CB7 xor eax, eax
loc_001E4CB9:
    c.edx = R32(c.esp + 0x4u);  // 001E4CB9 mov edx, [esp+0x04]
    Push(c, c.esi);  // 001E4CBD push esi
    Push(c, c.edx);  // 001E4CBE push edx
    c.edx = R32(c.esp + 0x10u);  // 001E4CBF mov edx, [esp+0x10]
    Push(c, c.eax);  // 001E4CC3 push eax
    c.eax = R32(c.esp + 0x1Cu);  // 001E4CC4 mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 001E4CC8 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 001E4CC9 mov ecx, [esp+0x1C]
    Push(c, c.eax);  // 001E4CCD push eax
    Push(c, c.ecx);  // 001E4CCE push ecx
    Push(c, c.edx);  // 001E4CCF push edx
    CallAt(c, R32(0x922168u), 0x001E4CD6);  // 001E4CD0 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001E4CD6 add esp, 0x18
    c.esi = c.eax;  // 001E4CD9 mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x001E4CE1);  // 001E4CDB call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 001E4CE3 jz 0x001E4CEF
        Push(c, 0x0u);  // 001E4CE5 push 0x00
        CallAt(c, 0x0011E540, 0x001E4CEC);  // 001E4CE7 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 001E4CEC add esp, 0x04
    }
    c.eax = c.esi;  // 001E4CEF mov eax, esi
    c.esi = Pop(c);  // 001E4CF1 pop esi
    return Ret(c);  // 001E4CF2 ret
}

// Scr_CallThread_ent_hash_f_4 (001E4DC0): starts a script thread with an (entity, hash, float) functor (vtable 0x7F4A58) as Scr_CallThread_vt00825be4_2 does
void Scr_CallThread_ent_hash_f_4(X86Context& c) {
    Push(c, 0x14u);  // 001E4DC0 push 0x14
    CallAt(c, R32(0x922928u), 0x001E4DC8);  // 001E4DC2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 001E4DC8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 001E4DCC add esp, 0x04
    if (c.eax != 0) {  // 001E4DD1 jz 0x001E4DF7
        c.edx = R32(c.esp + 0x14u);  // 001E4DD3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 001E4DD7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 001E4DDA mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4A58u);  // 001E4DDE mov dword ptr [eax], 0x7F4A58
        W32(c.eax + 0x8u, c.ecx);  // 001E4DE4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 001E4DE7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 001E4DE9 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 001E4DEC mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 001E4DF0 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 001E4DF2 mov [eax+0x10], edx
        goto loc_001E4DF9;  // 001E4DF5 jmp 0x001E4DF9
    }
    c.eax = 0u;  // 001E4DF7 xor eax, eax
loc_001E4DF9:
    c.edx = R32(c.esp + 0x4u);  // 001E4DF9 mov edx, [esp+0x04]
    Push(c, c.esi);  // 001E4DFD push esi
    Push(c, c.edx);  // 001E4DFE push edx
    c.edx = R32(c.esp + 0x10u);  // 001E4DFF mov edx, [esp+0x10]
    Push(c, c.eax);  // 001E4E03 push eax
    c.eax = R32(c.esp + 0x1Cu);  // 001E4E04 mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 001E4E08 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 001E4E09 mov ecx, [esp+0x1C]
    Push(c, c.eax);  // 001E4E0D push eax
    Push(c, c.ecx);  // 001E4E0E push ecx
    Push(c, c.edx);  // 001E4E0F push edx
    CallAt(c, R32(0x922168u), 0x001E4E16);  // 001E4E10 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001E4E16 add esp, 0x18
    c.esi = c.eax;  // 001E4E19 mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x001E4E21);  // 001E4E1B call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 001E4E23 jz 0x001E4E2F
        Push(c, 0x0u);  // 001E4E25 push 0x00
        CallAt(c, 0x0011E540, 0x001E4E2C);  // 001E4E27 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 001E4E2C add esp, 0x04
    }
    c.eax = c.esi;  // 001E4E2F mov eax, esi
    c.esi = Pop(c);  // 001E4E31 pop esi
    return Ret(c);  // 001E4E32 ret
}

// Scr_CallThread_ent_vec (001E4F00): starts a script thread with an (entity, vector) functor (vtable 0x7F49E0, the vector copied) as Scr_CallThread_vt00825be4_2 does
void Scr_CallThread_ent_vec(X86Context& c) {
    Push(c, c.esi);  // 001E4F00 push esi
    Push(c, 0x18u);  // 001E4F01 push 0x18
    CallAt(c, R32(0x922928u), 0x001E4F09);  // 001E4F03 call [0x00922928]
    c.ecx = R32(c.esp + 0x20u);  // 001E4F09 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 001E4F0D add esp, 0x04
    if (c.eax != 0) {  // 001E4F12 jz 0x001E4F3F
        c.edx = R32(c.esp + 0x18u);  // 001E4F14 mov edx, [esp+0x18]
        c.esi = R32(c.esp + 0x20u);  // 001E4F18 mov esi, [esp+0x20]
        W32(c.eax + 0x4u, c.edx);  // 001E4F1C mov [eax+0x04], edx
        W32(c.eax, 0x7F49E0u);  // 001E4F1F mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x8u, c.ecx);  // 001E4F25 mov [eax+0x08], ecx
        Push(c, c.edi);  // 001E4F28 push edi
        c.edi = R32(c.esi);  // 001E4F29 mov edi, [esi]
        c.edx = c.eax + 0xCu;  // 001E4F2B lea edx, [eax+0x0C]
        W32(c.edx, c.edi);  // 001E4F2E mov [edx], edi
        c.edi = R32(c.esi + 0x4u);  // 001E4F30 mov edi, [esi+0x04]
        W32(c.edx + 0x4u, c.edi);  // 001E4F33 mov [edx+0x04], edi
        c.esi = R32(c.esi + 0x8u);  // 001E4F36 mov esi, [esi+0x08]
        W32(c.edx + 0x8u, c.esi);  // 001E4F39 mov [edx+0x08], esi
        c.edi = Pop(c);  // 001E4F3C pop edi
        goto loc_001E4F41;  // 001E4F3D jmp 0x001E4F41
    }
    c.eax = 0u;  // 001E4F3F xor eax, eax
loc_001E4F41:
    c.edx = R32(c.esp + 0x8u);  // 001E4F41 mov edx, [esp+0x08]
    Push(c, c.edx);  // 001E4F45 push edx
    c.edx = R32(c.esp + 0x10u);  // 001E4F46 mov edx, [esp+0x10]
    Push(c, c.eax);  // 001E4F4A push eax
    c.eax = R32(c.esp + 0x1Cu);  // 001E4F4B mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 001E4F4F push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 001E4F50 mov ecx, [esp+0x1C]
    Push(c, c.eax);  // 001E4F54 push eax
    Push(c, c.ecx);  // 001E4F55 push ecx
    Push(c, c.edx);  // 001E4F56 push edx
    CallAt(c, R32(0x922168u), 0x001E4F5D);  // 001E4F57 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001E4F5D add esp, 0x18
    c.esi = c.eax;  // 001E4F60 mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x001E4F68);  // 001E4F62 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 001E4F6A jz 0x001E4F76
        Push(c, 0x0u);  // 001E4F6C push 0x00
        CallAt(c, 0x0011E540, 0x001E4F73);  // 001E4F6E call 0x0011E540
        c.esp = c.esp + 0x4u;  // 001E4F73 add esp, 0x04
    }
    c.eax = c.esi;  // 001E4F76 mov eax, esi
    c.esi = Pop(c);  // 001E4F78 pop esi
    return Ret(c);  // 001E4F79 ret
}

// Scr_CallThread_ent_f_f_5 (001E4F80): starts a script thread with an (entity, float, float) functor (vtable 0x7F4A64) as Scr_CallThread_vt00825be4_2 does
void Scr_CallThread_ent_f_f_5(X86Context& c) {
    Push(c, 0x14u);  // 001E4F80 push 0x14
    CallAt(c, R32(0x922928u), 0x001E4F88);  // 001E4F82 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 001E4F88 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 001E4F8C add esp, 0x04
    if (c.eax != 0) {  // 001E4F91 jz 0x001E4FB7
        c.edx = R32(c.esp + 0x14u);  // 001E4F93 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 001E4F97 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 001E4F9A mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4A64u);  // 001E4F9E mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x8u, c.ecx);  // 001E4FA4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 001E4FA7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 001E4FA9 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 001E4FAC mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 001E4FB0 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 001E4FB2 mov [eax+0x10], edx
        goto loc_001E4FB9;  // 001E4FB5 jmp 0x001E4FB9
    }
    c.eax = 0u;  // 001E4FB7 xor eax, eax
loc_001E4FB9:
    c.edx = R32(c.esp + 0x4u);  // 001E4FB9 mov edx, [esp+0x04]
    Push(c, c.esi);  // 001E4FBD push esi
    Push(c, c.edx);  // 001E4FBE push edx
    c.edx = R32(c.esp + 0x10u);  // 001E4FBF mov edx, [esp+0x10]
    Push(c, c.eax);  // 001E4FC3 push eax
    c.eax = R32(c.esp + 0x1Cu);  // 001E4FC4 mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 001E4FC8 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 001E4FC9 mov ecx, [esp+0x1C]
    Push(c, c.eax);  // 001E4FCD push eax
    Push(c, c.ecx);  // 001E4FCE push ecx
    Push(c, c.edx);  // 001E4FCF push edx
    CallAt(c, R32(0x922168u), 0x001E4FD6);  // 001E4FD0 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001E4FD6 add esp, 0x18
    c.esi = c.eax;  // 001E4FD9 mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x001E4FE1);  // 001E4FDB call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 001E4FE3 jz 0x001E4FEF
        Push(c, 0x0u);  // 001E4FE5 push 0x00
        CallAt(c, 0x0011E540, 0x001E4FEC);  // 001E4FE7 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 001E4FEC add esp, 0x04
    }
    c.eax = c.esi;  // 001E4FEF mov eax, esi
    c.esi = Pop(c);  // 001E4FF1 pop esi
    return Ret(c);  // 001E4FF2 ret
}

// Scr_CallThread_ent_hash_AnimDirections_AnimAngles_f_2 (001E5000): starts a script thread with an (entity, hash, anim directions, anim angles, float) functor (0x2C bytes, its constructor 0x1E4080) as Scr_CallThread_vt00825be4_2 does
void Scr_CallThread_ent_hash_AnimDirections_AnimAngles_f_2(X86Context& c) {
    Push(c, 0x2Cu);  // 001E5000 push 0x2C
    CallAt(c, R32(0x922928u), 0x001E5008);  // 001E5002 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001E5008 add esp, 0x04
    if (c.eax != 0) {  // 001E500D jz 0x001E5036
        c.ecx = R32(c.esp + 0x28u);  // 001E500F mov ecx, [esp+0x28]
        c.edx = R32(c.esp + 0x24u);  // 001E5013 mov edx, [esp+0x24]
        Push(c, c.ecx);  // 001E5017 push ecx
        c.ecx = R32(c.esp + 0x24u);  // 001E5018 mov ecx, [esp+0x24]
        Push(c, c.edx);  // 001E501C push edx
        c.edx = R32(c.esp + 0x24u);  // 001E501D mov edx, [esp+0x24]
        Push(c, c.ecx);  // 001E5021 push ecx
        Push(c, c.edx);  // 001E5022 push edx
        c.edx = R32(c.esp + 0x24u);  // 001E5023 mov edx, [esp+0x24]
        c.ecx = c.esp + 0x28u;  // 001E5027 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 001E502B push ecx
        Push(c, c.edx);  // 001E502C push edx
        c.ecx = c.eax;  // 001E502D mov ecx, eax
        CallAt(c, 0x001E4080, 0x001E5034);  // 001E502F call 0x001E4080
        goto loc_001E5038;  // 001E5034 jmp 0x001E5038
    }
    c.eax = 0u;  // 001E5036 xor eax, eax
loc_001E5038:
    c.ecx = R32(c.esp + 0x4u);  // 001E5038 mov ecx, [esp+0x04]
    c.edx = R32(c.esp + 0x18u);  // 001E503C mov edx, [esp+0x18]
    Push(c, c.esi);  // 001E5040 push esi
    Push(c, c.ecx);  // 001E5041 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 001E5042 mov ecx, [esp+0x14]
    Push(c, c.eax);  // 001E5046 push eax
    c.eax = R32(c.esp + 0x1Cu);  // 001E5047 mov eax, [esp+0x1C]
    Push(c, c.edx);  // 001E504B push edx
    c.edx = R32(c.esp + 0x18u);  // 001E504C mov edx, [esp+0x18]
    Push(c, c.eax);  // 001E5050 push eax
    Push(c, c.ecx);  // 001E5051 push ecx
    Push(c, c.edx);  // 001E5052 push edx
    CallAt(c, R32(0x922168u), 0x001E5059);  // 001E5053 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001E5059 add esp, 0x18
    c.esi = c.eax;  // 001E505C mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x001E5064);  // 001E505E call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 001E5066 jz 0x001E5072
        Push(c, 0x0u);  // 001E5068 push 0x00
        CallAt(c, 0x0011E540, 0x001E506F);  // 001E506A call 0x0011E540
        c.esp = c.esp + 0x4u;  // 001E506F add esp, 0x04
    }
    c.eax = c.esi;  // 001E5072 mov eax, esi
    c.esi = Pop(c);  // 001E5074 pop esi
    return Ret(c);  // 001E5075 ret
}

// Scr_CallThread_ent_hash_i_f_2 (001E5080): starts a script thread with an (entity, hash, int, float) functor (vtable 0x825C08) as Scr_CallThread_vt00825be4_2 does
void Scr_CallThread_ent_hash_i_f_2(X86Context& c) {
    Push(c, 0x18u);  // 001E5080 push 0x18
    CallAt(c, R32(0x922928u), 0x001E5088);  // 001E5082 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 001E5088 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 001E508C add esp, 0x04
    if (c.eax != 0) {  // 001E5091 jz 0x001E50C0
        c.edx = R32(c.esp + 0x14u);  // 001E5093 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 001E5097 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 001E509A mov edx, [esp+0x1C]
        W32(c.eax, 0x825C08u);  // 001E509E mov dword ptr [eax], 0x825C08
        W32(c.eax + 0x8u, c.ecx);  // 001E50A4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 001E50A7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 001E50A9 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 001E50AC mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 001E50B0 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 001E50B2 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 001E50B5 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 001E50B9 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 001E50BB mov [eax+0x14], edx
        goto loc_001E50C2;  // 001E50BE jmp 0x001E50C2
    }
    c.eax = 0u;  // 001E50C0 xor eax, eax
loc_001E50C2:
    c.edx = R32(c.esp + 0x4u);  // 001E50C2 mov edx, [esp+0x04]
    Push(c, c.esi);  // 001E50C6 push esi
    Push(c, c.edx);  // 001E50C7 push edx
    c.edx = R32(c.esp + 0x10u);  // 001E50C8 mov edx, [esp+0x10]
    Push(c, c.eax);  // 001E50CC push eax
    c.eax = R32(c.esp + 0x1Cu);  // 001E50CD mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 001E50D1 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 001E50D2 mov ecx, [esp+0x1C]
    Push(c, c.eax);  // 001E50D6 push eax
    Push(c, c.ecx);  // 001E50D7 push ecx
    Push(c, c.edx);  // 001E50D8 push edx
    CallAt(c, R32(0x922168u), 0x001E50DF);  // 001E50D9 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001E50DF add esp, 0x18
    c.esi = c.eax;  // 001E50E2 mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x001E50EA);  // 001E50E4 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 001E50EC jz 0x001E50F8
        Push(c, 0x0u);  // 001E50EE push 0x00
        CallAt(c, 0x0011E540, 0x001E50F5);  // 001E50F0 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 001E50F5 add esp, 0x04
    }
    c.eax = c.esi;  // 001E50F8 mov eax, esi
    c.esi = Pop(c);  // 001E50FA pop esi
    return Ret(c);  // 001E50FB ret
}

// Scr_CallThread_ent_f_hash_hash_4 (001E5270): starts a script thread with an (entity, float, hash, hash) functor (vtable 0x825C2C) as Scr_CallThread_vt00825be4_2 does
void Scr_CallThread_ent_f_hash_hash_4(X86Context& c) {
    Push(c, 0x18u);  // 001E5270 push 0x18
    CallAt(c, R32(0x922928u), 0x001E5278);  // 001E5272 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 001E5278 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 001E527C add esp, 0x04
    if (c.eax != 0) {  // 001E5281 jz 0x001E52B0
        c.edx = R32(c.esp + 0x14u);  // 001E5283 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 001E5287 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 001E528A mov edx, [esp+0x1C]
        W32(c.eax, 0x825C2Cu);  // 001E528E mov dword ptr [eax], 0x825C2C
        W32(c.eax + 0x8u, c.ecx);  // 001E5294 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 001E5297 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 001E5299 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 001E529C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 001E52A0 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 001E52A2 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 001E52A5 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 001E52A9 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 001E52AB mov [eax+0x14], edx
        goto loc_001E52B2;  // 001E52AE jmp 0x001E52B2
    }
    c.eax = 0u;  // 001E52B0 xor eax, eax
loc_001E52B2:
    c.edx = R32(c.esp + 0x4u);  // 001E52B2 mov edx, [esp+0x04]
    Push(c, c.esi);  // 001E52B6 push esi
    Push(c, c.edx);  // 001E52B7 push edx
    c.edx = R32(c.esp + 0x10u);  // 001E52B8 mov edx, [esp+0x10]
    Push(c, c.eax);  // 001E52BC push eax
    c.eax = R32(c.esp + 0x1Cu);  // 001E52BD mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 001E52C1 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 001E52C2 mov ecx, [esp+0x1C]
    Push(c, c.eax);  // 001E52C6 push eax
    Push(c, c.ecx);  // 001E52C7 push ecx
    Push(c, c.edx);  // 001E52C8 push edx
    CallAt(c, R32(0x922168u), 0x001E52CF);  // 001E52C9 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001E52CF add esp, 0x18
    c.esi = c.eax;  // 001E52D2 mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x001E52DA);  // 001E52D4 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 001E52DC jz 0x001E52E8
        Push(c, 0x0u);  // 001E52DE push 0x00
        CallAt(c, 0x0011E540, 0x001E52E5);  // 001E52E0 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 001E52E5 add esp, 0x04
    }
    c.eax = c.esi;  // 001E52E8 mov eax, esi
    c.esi = Pop(c);  // 001E52EA pop esi
    return Ret(c);  // 001E52EB ret
}

// Scr_CallThread_ent_vec_vec_vec_i (001E52F0): starts a script thread with an (entity, vector, vector, vector, int) functor (0x34 bytes, its constructor 0x1E4330) as Scr_CallThread_vt00825be4_2 does
void Scr_CallThread_ent_vec_vec_vec_i(X86Context& c) {
    Push(c, 0x34u);  // 001E52F0 push 0x34
    CallAt(c, R32(0x922928u), 0x001E52F8);  // 001E52F2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001E52F8 add esp, 0x04
    if (c.eax != 0) {  // 001E52FD jz 0x001E5326
        c.ecx = R32(c.esp + 0x28u);  // 001E52FF mov ecx, [esp+0x28]
        c.edx = R32(c.esp + 0x24u);  // 001E5303 mov edx, [esp+0x24]
        Push(c, c.ecx);  // 001E5307 push ecx
        c.ecx = R32(c.esp + 0x24u);  // 001E5308 mov ecx, [esp+0x24]
        Push(c, c.edx);  // 001E530C push edx
        c.edx = R32(c.esp + 0x24u);  // 001E530D mov edx, [esp+0x24]
        Push(c, c.ecx);  // 001E5311 push ecx
        Push(c, c.edx);  // 001E5312 push edx
        c.edx = R32(c.esp + 0x24u);  // 001E5313 mov edx, [esp+0x24]
        c.ecx = c.esp + 0x28u;  // 001E5317 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 001E531B push ecx
        Push(c, c.edx);  // 001E531C push edx
        c.ecx = c.eax;  // 001E531D mov ecx, eax
        CallAt(c, 0x001E4330, 0x001E5324);  // 001E531F call 0x001E4330
        goto loc_001E5328;  // 001E5324 jmp 0x001E5328
    }
    c.eax = 0u;  // 001E5326 xor eax, eax
loc_001E5328:
    c.ecx = R32(c.esp + 0x4u);  // 001E5328 mov ecx, [esp+0x04]
    c.edx = R32(c.esp + 0x18u);  // 001E532C mov edx, [esp+0x18]
    Push(c, c.esi);  // 001E5330 push esi
    Push(c, c.ecx);  // 001E5331 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 001E5332 mov ecx, [esp+0x14]
    Push(c, c.eax);  // 001E5336 push eax
    c.eax = R32(c.esp + 0x1Cu);  // 001E5337 mov eax, [esp+0x1C]
    Push(c, c.edx);  // 001E533B push edx
    c.edx = R32(c.esp + 0x18u);  // 001E533C mov edx, [esp+0x18]
    Push(c, c.eax);  // 001E5340 push eax
    Push(c, c.ecx);  // 001E5341 push ecx
    Push(c, c.edx);  // 001E5342 push edx
    CallAt(c, R32(0x922168u), 0x001E5349);  // 001E5343 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001E5349 add esp, 0x18
    c.esi = c.eax;  // 001E534C mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x001E5354);  // 001E534E call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 001E5356 jz 0x001E5362
        Push(c, 0x0u);  // 001E5358 push 0x00
        CallAt(c, 0x0011E540, 0x001E535F);  // 001E535A call 0x0011E540
        c.esp = c.esp + 0x4u;  // 001E535F add esp, 0x04
    }
    c.eax = c.esi;  // 001E5362 mov eax, esi
    c.esi = Pop(c);  // 001E5364 pop esi
    return Ret(c);  // 001E5365 ret
}

// Scr_CallThread_ent_f (001E5370): starts a script thread with an (entity, float) functor (vtable 0x7F4A70) as Scr_CallThread_vt00825be4_2 does
void Scr_CallThread_ent_f(X86Context& c) {
    Push(c, 0x10u);  // 001E5370 push 0x10
    CallAt(c, R32(0x922928u), 0x001E5378);  // 001E5372 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 001E5378 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 001E537C add esp, 0x04
    if (c.eax != 0) {  // 001E5381 jz 0x001E539E
        c.edx = R32(c.esp + 0x14u);  // 001E5383 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 001E5387 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 001E538A mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4A70u);  // 001E538E mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x8u, c.ecx);  // 001E5394 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 001E5397 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 001E5399 mov [eax+0x0C], edx
        goto loc_001E53A0;  // 001E539C jmp 0x001E53A0
    }
    c.eax = 0u;  // 001E539E xor eax, eax
loc_001E53A0:
    c.edx = R32(c.esp + 0x4u);  // 001E53A0 mov edx, [esp+0x04]
    Push(c, c.esi);  // 001E53A4 push esi
    Push(c, c.edx);  // 001E53A5 push edx
    c.edx = R32(c.esp + 0x10u);  // 001E53A6 mov edx, [esp+0x10]
    Push(c, c.eax);  // 001E53AA push eax
    c.eax = R32(c.esp + 0x1Cu);  // 001E53AB mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 001E53AF push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 001E53B0 mov ecx, [esp+0x1C]
    Push(c, c.eax);  // 001E53B4 push eax
    Push(c, c.ecx);  // 001E53B5 push ecx
    Push(c, c.edx);  // 001E53B6 push edx
    CallAt(c, R32(0x922168u), 0x001E53BD);  // 001E53B7 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001E53BD add esp, 0x18
    c.esi = c.eax;  // 001E53C0 mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x001E53C8);  // 001E53C2 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 001E53CA jz 0x001E53D6
        Push(c, 0x0u);  // 001E53CC push 0x00
        CallAt(c, 0x0011E540, 0x001E53D3);  // 001E53CE call 0x0011E540
        c.esp = c.esp + 0x4u;  // 001E53D3 add esp, 0x04
    }
    c.eax = c.esi;  // 001E53D6 mov eax, esi
    c.esi = Pop(c);  // 001E53D8 pop esi
    return Ret(c);  // 001E53D9 ret
}

// Scr_CallThread_ent_hash_hash_f_5 (001E55C0): starts a script thread with an (entity, hash, hash, float) functor (vtable 0x825C68) as Scr_CallThread_vt00825be4_2 does
void Scr_CallThread_ent_hash_hash_f_5(X86Context& c) {
    Push(c, 0x18u);  // 001E55C0 push 0x18
    CallAt(c, R32(0x922928u), 0x001E55C8);  // 001E55C2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 001E55C8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 001E55CC add esp, 0x04
    if (c.eax != 0) {  // 001E55D1 jz 0x001E5600
        c.edx = R32(c.esp + 0x14u);  // 001E55D3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 001E55D7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 001E55DA mov edx, [esp+0x1C]
        W32(c.eax, 0x825C68u);  // 001E55DE mov dword ptr [eax], 0x825C68
        W32(c.eax + 0x8u, c.ecx);  // 001E55E4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 001E55E7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 001E55E9 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 001E55EC mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 001E55F0 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 001E55F2 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 001E55F5 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 001E55F9 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 001E55FB mov [eax+0x14], edx
        goto loc_001E5602;  // 001E55FE jmp 0x001E5602
    }
    c.eax = 0u;  // 001E5600 xor eax, eax
loc_001E5602:
    c.edx = R32(c.esp + 0x4u);  // 001E5602 mov edx, [esp+0x04]
    Push(c, c.esi);  // 001E5606 push esi
    Push(c, c.edx);  // 001E5607 push edx
    c.edx = R32(c.esp + 0x10u);  // 001E5608 mov edx, [esp+0x10]
    Push(c, c.eax);  // 001E560C push eax
    c.eax = R32(c.esp + 0x1Cu);  // 001E560D mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 001E5611 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 001E5612 mov ecx, [esp+0x1C]
    Push(c, c.eax);  // 001E5616 push eax
    Push(c, c.ecx);  // 001E5617 push ecx
    Push(c, c.edx);  // 001E5618 push edx
    CallAt(c, R32(0x922168u), 0x001E561F);  // 001E5619 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001E561F add esp, 0x18
    c.esi = c.eax;  // 001E5622 mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x001E562A);  // 001E5624 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 001E562C jz 0x001E5638
        Push(c, 0x0u);  // 001E562E push 0x00
        CallAt(c, 0x0011E540, 0x001E5635);  // 001E5630 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 001E5635 add esp, 0x04
    }
    c.eax = c.esi;  // 001E5638 mov eax, esi
    c.esi = Pop(c);  // 001E563A pop esi
    return Ret(c);  // 001E563B ret
}

// AeThreadFunctor5_ent_ent_str_ent_ent_DeletingDtor (001E5660): the deleting destructor of the (entity, entity, string, entity, entity) functor: its destructor, then freed through the script allocator (0x92292C) when bit 0 of the flags is set (ret 4)
void AeThreadFunctor5_ent_ent_str_ent_ent_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 001E5660 push esi
    c.esi = c.ecx;  // 001E5661 mov esi, ecx
    CallAt(c, 0x001E5680, 0x001E5668);  // 001E5663 call 0x001E5680
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 001E566D jz 0x001E5679
        Push(c, c.esi);  // 001E566F push esi
        CallAt(c, R32(0x92292Cu), 0x001E5676);  // 001E5670 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 001E5676 add esp, 0x04
    }
    c.eax = c.esi;  // 001E5679 mov eax, esi
    c.esi = Pop(c);  // 001E567B pop esi
    return Ret(c, 0x4);  // 001E567C ret 0x04
}

// AeThreadFunctor5_ent_ent_str_ent_ent_Dtor (001E5680): the destructor of the (entity, entity, string, entity, entity) functor: its string (+0x10) released and the base vtable 0x7F48D4 set, in an SEH frame
void AeThreadFunctor5_ent_ent_str_ent_ent_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001E5680 push 0xFFFFFFFF
    Push(c, 0x372178u);  // 001E5682 push 0x372178
    c.eax = R32(c.fs_base);  // 001E5687 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E568D push eax
    W32(c.fs_base, c.esp);  // 001E568E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001E5695 push ecx
    Push(c, c.esi);  // 001E5696 push esi
    c.esi = c.ecx;  // 001E5697 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 001E5699 mov [esp+0x04], esi
    c.ecx = c.esi + 0x10u;  // 001E569D lea ecx, [esi+0x10]
    W32(c.esp + 0x10u, 0x0u);  // 001E56A0 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x001E56AD);  // 001E56A8 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 001E56AD mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 001E56B1 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 001E56B7 pop esi
    W32(c.fs_base, c.ecx);  // 001E56B8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001E56BF add esp, 0x10
    return Ret(c);  // 001E56C2 ret
}

// AeThreadFunctor_DeletingDtor_2 (001E56D0): the deleting destructor of a functor with a string at +0x14: its destructor, then freed through the script allocator when bit 0 of the flags is set (ret 4)
void AeThreadFunctor_DeletingDtor_2(X86Context& c) {
    Push(c, c.esi);  // 001E56D0 push esi
    c.esi = c.ecx;  // 001E56D1 mov esi, ecx
    CallAt(c, 0x001E56F0, 0x001E56D8);  // 001E56D3 call 0x001E56F0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 001E56DD jz 0x001E56E9
        Push(c, c.esi);  // 001E56DF push esi
        CallAt(c, R32(0x92292Cu), 0x001E56E6);  // 001E56E0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 001E56E6 add esp, 0x04
    }
    c.eax = c.esi;  // 001E56E9 mov eax, esi
    c.esi = Pop(c);  // 001E56EB pop esi
    return Ret(c, 0x4);  // 001E56EC ret 0x04
}

// AeThreadFunctor_Dtor_2 (001E56F0): the destructor of a functor with a string at +0x14: the string released and the base vtable 0x7F48D4 set, in an SEH frame
void AeThreadFunctor_Dtor_2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001E56F0 push 0xFFFFFFFF
    Push(c, 0x372178u);  // 001E56F2 push 0x372178
    c.eax = R32(c.fs_base);  // 001E56F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E56FD push eax
    W32(c.fs_base, c.esp);  // 001E56FE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001E5705 push ecx
    Push(c, c.esi);  // 001E5706 push esi
    c.esi = c.ecx;  // 001E5707 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 001E5709 mov [esp+0x04], esi
    c.ecx = c.esi + 0x14u;  // 001E570D lea ecx, [esi+0x14]
    W32(c.esp + 0x10u, 0x0u);  // 001E5710 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x001E571D);  // 001E5718 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 001E571D mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 001E5721 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 001E5727 pop esi
    W32(c.fs_base, c.ecx);  // 001E5728 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001E572F add esp, 0x10
    return Ret(c);  // 001E5732 ret
}

// AeThreadFunctor4_ent_str_hash_hash_DeletingDtor (001E57C0): the deleting destructor of the (entity, string, hash, hash) functor: its destructor, then freed through the script allocator when bit 0 of the flags is set (ret 4)
void AeThreadFunctor4_ent_str_hash_hash_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 001E57C0 push esi
    c.esi = c.ecx;  // 001E57C1 mov esi, ecx
    CallAt(c, 0x001E57E0, 0x001E57C8);  // 001E57C3 call 0x001E57E0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 001E57CD jz 0x001E57D9
        Push(c, c.esi);  // 001E57CF push esi
        CallAt(c, R32(0x92292Cu), 0x001E57D6);  // 001E57D0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 001E57D6 add esp, 0x04
    }
    c.eax = c.esi;  // 001E57D9 mov eax, esi
    c.esi = Pop(c);  // 001E57DB pop esi
    return Ret(c, 0x4);  // 001E57DC ret 0x04
}

// AeThreadFunctor4_ent_str_hash_hash_Dtor (001E57E0): the destructor of the (entity, string, hash, hash) functor: its string (+0xC) released and the base vtable 0x7F48D4 set, in an SEH frame
void AeThreadFunctor4_ent_str_hash_hash_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001E57E0 push 0xFFFFFFFF
    Push(c, 0x372178u);  // 001E57E2 push 0x372178
    c.eax = R32(c.fs_base);  // 001E57E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E57ED push eax
    W32(c.fs_base, c.esp);  // 001E57EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001E57F5 push ecx
    Push(c, c.esi);  // 001E57F6 push esi
    c.esi = c.ecx;  // 001E57F7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 001E57F9 mov [esp+0x04], esi
    c.ecx = c.esi + 0xCu;  // 001E57FD lea ecx, [esi+0x0C]
    W32(c.esp + 0x10u, 0x0u);  // 001E5800 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x001E580D);  // 001E5808 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 001E580D mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 001E5811 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 001E5817 pop esi
    W32(c.fs_base, c.ecx);  // 001E5818 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001E581F add esp, 0x10
    return Ret(c);  // 001E5822 ret
}

// DynArray_Alloc28 (001E58A0): allocates an array of n 28-byte records (Scr_Alloc, 4-aligned) and constructs each (0x45BCD0), in an SEH frame; returns it (ret 8)
void DynArray_Alloc28(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001E58A0 push 0xFFFFFFFF
    Push(c, 0x372241u);  // 001E58A2 push 0x372241
    c.eax = R32(c.fs_base);  // 001E58A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E58AD push eax
    W32(c.fs_base, c.esp);  // 001E58AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001E58B5 push ecx
    Push(c, c.ebx);  // 001E58B6 push ebx
    Push(c, c.esi);  // 001E58B7 push esi
    Push(c, c.edi);  // 001E58B8 push edi
    c.edi = R32(c.esp + 0x20u);  // 001E58B9 mov edi, [esp+0x20]
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(0x1Cu));  // 001E58BD imul edi, edi, 0x1C
    Push(c, 0x4u);  // 001E58C0 push 0x04
    Push(c, c.edi);  // 001E58C2 push edi
    CallAt(c, 0x002FB3D0, 0x001E58C8);  // 001E58C3 call 0x002FB3D0
    c.ebx = c.eax;  // 001E58C8 mov ebx, eax
    c.edi = c.edi + c.ebx;  // 001E58CA add edi, ebx
    c.esp = c.esp + 0x8u;  // 001E58CC add esp, 0x08
    ua = c.ebx; ub = c.edi;
    c.esi = c.ebx;  // 001E58D1 mov esi, ebx
    W32(c.esp + 0x20u, c.esi);  // 001E58D3 mov [esp+0x20], esi
    if (ua == ub) goto loc_001E590A;  // 001E58D7 jz 0x001E590A
    c.esp = c.esp;  // 001E58D9 lea esp, [esp]
loc_001E58E0:
    W32(c.esp + 0xCu, c.esi);  // 001E58E0 mov [esp+0x0C], esi
    ua = c.esi;
    W32(c.esp + 0x18u, 0x0u);  // 001E58E6 mov dword ptr [esp+0x18], 0x00
    if (ua != 0) {  // 001E58EE jz 0x001E58F7
        c.ecx = c.esi;  // 001E58F0 mov ecx, esi
        CallAt(c, 0x0045BCD0, 0x001E58F7);  // 001E58F2 call 0x0045BCD0
    }
    c.esi = c.esi + 0x1Cu;  // 001E58F7 add esi, 0x1C
    ua = c.esi; ub = c.edi;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 001E58FC mov dword ptr [esp+0x18], 0xFFFFFFFF
    W32(c.esp + 0x20u, c.esi);  // 001E5904 mov [esp+0x20], esi
    if (ua != ub) goto loc_001E58E0;  // 001E5908 jnz 0x001E58E0
loc_001E590A:
    c.ecx = R32(c.esp + 0x10u);  // 001E590A mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 001E590E pop edi
    c.esi = Pop(c);  // 001E590F pop esi
    c.eax = c.ebx;  // 001E5910 mov eax, ebx
    c.ebx = Pop(c);  // 001E5912 pop ebx
    W32(c.fs_base, c.ecx);  // 001E5913 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001E591A add esp, 0x10
    return Ret(c, 0x8);  // 001E591D ret 0x08
}

// ScriptKeyTable_SetArray_5 (001E5F20): sets a key of a script key table to a new 12-byte array (Scr_Alloc) assigned from the second argument (DynArray_Assign4), through ScriptKeyTable_Set (ret 8)
void ScriptKeyTable_SetArray_5(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001E5F20 push 0xFFFFFFFF
    Push(c, 0x3721BBu);  // 001E5F22 push 0x3721BB
    c.eax = R32(c.fs_base);  // 001E5F27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E5F2D push eax
    W32(c.fs_base, c.esp);  // 001E5F2E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001E5F35 push ecx
    Push(c, c.esi);  // 001E5F36 push esi
    Push(c, c.edi);  // 001E5F37 push edi
    Push(c, 0x4u);  // 001E5F38 push 0x04
    Push(c, 0xCu);  // 001E5F3A push 0x0C
    c.edi = c.ecx;  // 001E5F3C mov edi, ecx
    CallAt(c, 0x002FB3D0, 0x001E5F43);  // 001E5F3E call 0x002FB3D0
    c.esi = c.eax;  // 001E5F43 mov esi, eax
    c.esp = c.esp + 0x8u;  // 001E5F45 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 001E5F48 mov [esp+0x08], esi
    c.eax = 0u;  // 001E5F4C xor eax, eax
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x14u, 0x1u);  // 001E5F50 mov dword ptr [esp+0x14], 0x01
    if (ua != ub) {  // 001E5F58 jz 0x001E5F70
        W32(c.esi, c.eax);  // 001E5F5A mov [esi], eax
        W32(c.esi + 0x4u, c.eax);  // 001E5F5C mov [esi+0x04], eax
        W32(c.esi + 0x8u, c.eax);  // 001E5F5F mov [esi+0x08], eax
        c.eax = R32(c.esp + 0x20u);  // 001E5F62 mov eax, [esp+0x20]
        Push(c, c.eax);  // 001E5F66 push eax
        c.ecx = c.esi;  // 001E5F67 mov ecx, esi
        CallAt(c, 0x0017BA30, 0x001E5F6E);  // 001E5F69 call 0x0017BA30
        goto loc_001E5F72;  // 001E5F6E jmp 0x001E5F72
    }
    c.esi = 0u;  // 001E5F70 xor esi, esi
loc_001E5F72:
    c.ecx = R32(c.esp + 0x1Cu);  // 001E5F72 mov ecx, [esp+0x1C]
    Push(c, c.esi);  // 001E5F76 push esi
    Push(c, c.ecx);  // 001E5F77 push ecx
    c.ecx = c.edi;  // 001E5F78 mov ecx, edi
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 001E5F7A mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011EA10, 0x001E5F87);  // 001E5F82 call 0x0011EA10
    c.ecx = R32(c.esp + 0xCu);  // 001E5F87 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 001E5F8B pop edi
    c.esi = Pop(c);  // 001E5F8C pop esi
    W32(c.fs_base, c.ecx);  // 001E5F8D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001E5F94 add esp, 0x10
    return Ret(c, 0x8);  // 001E5F97 ret 0x08
}

// ScriptKeyTable_SetNewArray_2 (001E5FA0): sets a key of a script key table to a new 12-byte array (Scr_Alloc) copied from the second argument (0x45D5F0), through ScriptKeyTable_Set (ret 8)
void ScriptKeyTable_SetNewArray_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001E5FA0 push 0xFFFFFFFF
    Push(c, 0x3721BBu);  // 001E5FA2 push 0x3721BB
    c.eax = R32(c.fs_base);  // 001E5FA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E5FAD push eax
    W32(c.fs_base, c.esp);  // 001E5FAE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001E5FB5 push ecx
    Push(c, c.esi);  // 001E5FB6 push esi
    Push(c, c.edi);  // 001E5FB7 push edi
    Push(c, 0x4u);  // 001E5FB8 push 0x04
    Push(c, 0xCu);  // 001E5FBA push 0x0C
    c.edi = c.ecx;  // 001E5FBC mov edi, ecx
    CallAt(c, 0x002FB3D0, 0x001E5FC3);  // 001E5FBE call 0x002FB3D0
    c.esi = c.eax;  // 001E5FC3 mov esi, eax
    c.esp = c.esp + 0x8u;  // 001E5FC5 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 001E5FC8 mov [esp+0x08], esi
    c.eax = 0u;  // 001E5FCC xor eax, eax
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x14u, 0x1u);  // 001E5FD0 mov dword ptr [esp+0x14], 0x01
    if (ua != ub) {  // 001E5FD8 jz 0x001E5FF0
        W32(c.esi, c.eax);  // 001E5FDA mov [esi], eax
        W32(c.esi + 0x4u, c.eax);  // 001E5FDC mov [esi+0x04], eax
        W32(c.esi + 0x8u, c.eax);  // 001E5FDF mov [esi+0x08], eax
        c.eax = R32(c.esp + 0x20u);  // 001E5FE2 mov eax, [esp+0x20]
        Push(c, c.eax);  // 001E5FE6 push eax
        c.ecx = c.esi;  // 001E5FE7 mov ecx, esi
        CallAt(c, 0x0045D5F0, 0x001E5FEE);  // 001E5FE9 call 0x0045D5F0
        goto loc_001E5FF2;  // 001E5FEE jmp 0x001E5FF2
    }
    c.esi = 0u;  // 001E5FF0 xor esi, esi
loc_001E5FF2:
    c.ecx = R32(c.esp + 0x1Cu);  // 001E5FF2 mov ecx, [esp+0x1C]
    Push(c, c.esi);  // 001E5FF6 push esi
    Push(c, c.ecx);  // 001E5FF7 push ecx
    c.ecx = c.edi;  // 001E5FF8 mov ecx, edi
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 001E5FFA mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011EA10, 0x001E6007);  // 001E6002 call 0x0011EA10
    c.ecx = R32(c.esp + 0xCu);  // 001E6007 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 001E600B pop edi
    c.esi = Pop(c);  // 001E600C pop esi
    W32(c.fs_base, c.ecx);  // 001E600D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001E6014 add esp, 0x10
    return Ret(c, 0x8);  // 001E6017 ret 0x08
}

// ScriptKeyTable_GetArrayCopyOrEmpty_7 (001E6020): the array under a key of a script key table (ScriptKeyTable_Find) copied (0x45D5F0) into the result in the first argument, or an empty one (ret 8)
void ScriptKeyTable_GetArrayCopyOrEmpty_7(X86Context& c) {
    Push(c, c.ecx);  // 001E6020 push ecx
    c.eax = R32(c.esp + 0xCu);  // 001E6021 mov eax, [esp+0x0C]
    Push(c, c.edi);  // 001E6025 push edi
    c.edi = 0u;  // 001E6026 xor edi, edi
    Push(c, c.eax);  // 001E6028 push eax
    W32(c.esp + 0x8u, c.edi);  // 001E6029 mov [esp+0x08], edi
    CallAt(c, 0x0011DB70, 0x001E6032);  // 001E602D call 0x0011DB70
    if (c.eax != c.edi) {  // 001E6034 jz 0x001E6055
        c.eax = R32(c.eax);  // 001E6036 mov eax, [eax]
        Push(c, c.esi);  // 001E6038 push esi
        c.esi = R32(c.esp + 0x10u);  // 001E6039 mov esi, [esp+0x10]
        Push(c, c.eax);  // 001E603D push eax
        c.ecx = c.esi;  // 001E603E mov ecx, esi
        W32(c.esi, c.edi);  // 001E6040 mov [esi], edi
        W32(c.esi + 0x4u, c.edi);  // 001E6042 mov [esi+0x04], edi
        W32(c.esi + 0x8u, c.edi);  // 001E6045 mov [esi+0x08], edi
        CallAt(c, 0x0045D5F0, 0x001E604D);  // 001E6048 call 0x0045D5F0
        c.eax = c.esi;  // 001E604D mov eax, esi
        c.esi = Pop(c);  // 001E604F pop esi
        c.edi = Pop(c);  // 001E6050 pop edi
        c.ecx = Pop(c);  // 001E6051 pop ecx
        return Ret(c, 0x8);  // 001E6052 ret 0x08
    }
    c.eax = R32(c.esp + 0xCu);  // 001E6055 mov eax, [esp+0x0C]
    W32(c.eax, c.edi);  // 001E6059 mov [eax], edi
    W32(c.eax + 0x4u, c.edi);  // 001E605B mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.edi);  // 001E605E mov [eax+0x08], edi
    c.edi = Pop(c);  // 001E6061 pop edi
    c.ecx = Pop(c);  // 001E6062 pop ecx
    return Ret(c, 0x8);  // 001E6063 ret 0x08
}

// ScriptKeyTable_GetOrAddArray_6 (001E6070): the array under a key of a script key table, added empty (ScriptKeyTable_SetNewArray_2) when the key is missing; returns it (ret 4)
void ScriptKeyTable_GetOrAddArray_6(X86Context& c) {
    c.eax = R32(c.fs_base);  // 001E6070 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 001E6076 push 0xFFFFFFFF
    Push(c, 0x372298u);  // 001E6078 push 0x372298
    Push(c, c.eax);  // 001E607D push eax
    W32(c.fs_base, c.esp);  // 001E607E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 001E6085 sub esp, 0x0C
    Push(c, c.esi);  // 001E6088 push esi
    Push(c, c.edi);  // 001E6089 push edi
    c.edi = R32(c.esp + 0x24u);  // 001E608A mov edi, [esp+0x24]
    Push(c, c.edi);  // 001E608E push edi
    c.esi = c.ecx;  // 001E608F mov esi, ecx
    CallAt(c, 0x0011DB70, 0x001E6096);  // 001E6091 call 0x0011DB70
    c.ecx = 0u;  // 001E6096 xor ecx, ecx
    if (c.eax == c.ecx) {  // 001E609A jnz 0x001E60B9
        W32(c.esp + 0x8u, c.ecx);  // 001E609C mov [esp+0x08], ecx
        W32(c.esp + 0xCu, c.ecx);  // 001E60A0 mov [esp+0x0C], ecx
        W32(c.esp + 0x10u, c.ecx);  // 001E60A4 mov [esp+0x10], ecx
        c.eax = c.esp + 0x8u;  // 001E60A8 lea eax, [esp+0x08]
        Push(c, c.eax);  // 001E60AC push eax
        W32(c.esp + 0x20u, c.ecx);  // 001E60AD mov [esp+0x20], ecx
        Push(c, c.edi);  // 001E60B1 push edi
        c.ecx = c.esi;  // 001E60B2 mov ecx, esi
        CallAt(c, 0x001E5FA0, 0x001E60B9);  // 001E60B4 call 0x001E5FA0
    }
    c.ecx = R32(c.esp + 0x14u);  // 001E60B9 mov ecx, [esp+0x14]
    c.eax = R32(c.eax);  // 001E60BD mov eax, [eax]
    c.edi = Pop(c);  // 001E60BF pop edi
    c.esi = Pop(c);  // 001E60C0 pop esi
    W32(c.fs_base, c.ecx);  // 001E60C1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 001E60C8 add esp, 0x18
    return Ret(c, 0x4);  // 001E60CB ret 0x04
}

// ScriptKeyTable_GetArrayCopyOrEmpty_4 (001E60D0): the array under a key of a script key table copied (0x45C740) into the result in the first argument, or an empty one (ret 8)
void ScriptKeyTable_GetArrayCopyOrEmpty_4(X86Context& c) {
    Push(c, c.ecx);  // 001E60D0 push ecx
    c.eax = R32(c.esp + 0xCu);  // 001E60D1 mov eax, [esp+0x0C]
    Push(c, c.edi);  // 001E60D5 push edi
    c.edi = 0u;  // 001E60D6 xor edi, edi
    Push(c, c.eax);  // 001E60D8 push eax
    W32(c.esp + 0x8u, c.edi);  // 001E60D9 mov [esp+0x08], edi
    CallAt(c, 0x0011DB70, 0x001E60E2);  // 001E60DD call 0x0011DB70
    if (c.eax != c.edi) {  // 001E60E4 jz 0x001E6105
        c.eax = R32(c.eax);  // 001E60E6 mov eax, [eax]
        Push(c, c.esi);  // 001E60E8 push esi
        c.esi = R32(c.esp + 0x10u);  // 001E60E9 mov esi, [esp+0x10]
        Push(c, c.eax);  // 001E60ED push eax
        c.ecx = c.esi;  // 001E60EE mov ecx, esi
        W32(c.esi, c.edi);  // 001E60F0 mov [esi], edi
        W32(c.esi + 0x4u, c.edi);  // 001E60F2 mov [esi+0x04], edi
        W32(c.esi + 0x8u, c.edi);  // 001E60F5 mov [esi+0x08], edi
        CallAt(c, 0x0045C740, 0x001E60FD);  // 001E60F8 call 0x0045C740
        c.eax = c.esi;  // 001E60FD mov eax, esi
        c.esi = Pop(c);  // 001E60FF pop esi
        c.edi = Pop(c);  // 001E6100 pop edi
        c.ecx = Pop(c);  // 001E6101 pop ecx
        return Ret(c, 0x8);  // 001E6102 ret 0x08
    }
    c.eax = R32(c.esp + 0xCu);  // 001E6105 mov eax, [esp+0x0C]
    W32(c.eax, c.edi);  // 001E6109 mov [eax], edi
    W32(c.eax + 0x4u, c.edi);  // 001E610B mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.edi);  // 001E610E mov [eax+0x08], edi
    c.edi = Pop(c);  // 001E6111 pop edi
    c.ecx = Pop(c);  // 001E6112 pop ecx
    return Ret(c, 0x8);  // 001E6113 ret 0x08
}

// ScriptKeyTable_SetNewArray_3 (001E6120): sets a key of a script key table to a new 12-byte array (Scr_Alloc) copied from the second argument (0x45C6B0), through ScriptKeyTable_Set (ret 8)
void ScriptKeyTable_SetNewArray_3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001E6120 push 0xFFFFFFFF
    Push(c, 0x3721BBu);  // 001E6122 push 0x3721BB
    c.eax = R32(c.fs_base);  // 001E6127 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E612D push eax
    W32(c.fs_base, c.esp);  // 001E612E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001E6135 push ecx
    Push(c, c.esi);  // 001E6136 push esi
    Push(c, c.edi);  // 001E6137 push edi
    Push(c, 0x4u);  // 001E6138 push 0x04
    Push(c, 0xCu);  // 001E613A push 0x0C
    c.edi = c.ecx;  // 001E613C mov edi, ecx
    CallAt(c, 0x002FB3D0, 0x001E6143);  // 001E613E call 0x002FB3D0
    c.esi = c.eax;  // 001E6143 mov esi, eax
    c.esp = c.esp + 0x8u;  // 001E6145 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 001E6148 mov [esp+0x08], esi
    c.eax = 0u;  // 001E614C xor eax, eax
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x14u, 0x1u);  // 001E6150 mov dword ptr [esp+0x14], 0x01
    if (ua != ub) {  // 001E6158 jz 0x001E6170
        W32(c.esi, c.eax);  // 001E615A mov [esi], eax
        W32(c.esi + 0x4u, c.eax);  // 001E615C mov [esi+0x04], eax
        W32(c.esi + 0x8u, c.eax);  // 001E615F mov [esi+0x08], eax
        c.eax = R32(c.esp + 0x20u);  // 001E6162 mov eax, [esp+0x20]
        Push(c, c.eax);  // 001E6166 push eax
        c.ecx = c.esi;  // 001E6167 mov ecx, esi
        CallAt(c, 0x0045C6B0, 0x001E616E);  // 001E6169 call 0x0045C6B0
        goto loc_001E6172;  // 001E616E jmp 0x001E6172
    }
    c.esi = 0u;  // 001E6170 xor esi, esi
loc_001E6172:
    c.ecx = R32(c.esp + 0x1Cu);  // 001E6172 mov ecx, [esp+0x1C]
    Push(c, c.esi);  // 001E6176 push esi
    Push(c, c.ecx);  // 001E6177 push ecx
    c.ecx = c.edi;  // 001E6178 mov ecx, edi
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 001E617A mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011EA10, 0x001E6187);  // 001E6182 call 0x0011EA10
    c.ecx = R32(c.esp + 0xCu);  // 001E6187 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 001E618B pop edi
    c.esi = Pop(c);  // 001E618C pop esi
    W32(c.fs_base, c.ecx);  // 001E618D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001E6194 add esp, 0x10
    return Ret(c, 0x8);  // 001E6197 ret 0x08
}

// ScriptKeyTable_GetArrayCopyOrEmpty_5 (001E61A0): the array under a key of a script key table copied (0x45C6B0) into the result in the first argument, or an empty one (ret 8)
void ScriptKeyTable_GetArrayCopyOrEmpty_5(X86Context& c) {
    Push(c, c.ecx);  // 001E61A0 push ecx
    c.eax = R32(c.esp + 0xCu);  // 001E61A1 mov eax, [esp+0x0C]
    Push(c, c.edi);  // 001E61A5 push edi
    c.edi = 0u;  // 001E61A6 xor edi, edi
    Push(c, c.eax);  // 001E61A8 push eax
    W32(c.esp + 0x8u, c.edi);  // 001E61A9 mov [esp+0x08], edi
    CallAt(c, 0x0011DB70, 0x001E61B2);  // 001E61AD call 0x0011DB70
    if (c.eax != c.edi) {  // 001E61B4 jz 0x001E61D5
        c.eax = R32(c.eax);  // 001E61B6 mov eax, [eax]
        Push(c, c.esi);  // 001E61B8 push esi
        c.esi = R32(c.esp + 0x10u);  // 001E61B9 mov esi, [esp+0x10]
        Push(c, c.eax);  // 001E61BD push eax
        c.ecx = c.esi;  // 001E61BE mov ecx, esi
        W32(c.esi, c.edi);  // 001E61C0 mov [esi], edi
        W32(c.esi + 0x4u, c.edi);  // 001E61C2 mov [esi+0x04], edi
        W32(c.esi + 0x8u, c.edi);  // 001E61C5 mov [esi+0x08], edi
        CallAt(c, 0x0045C6B0, 0x001E61CD);  // 001E61C8 call 0x0045C6B0
        c.eax = c.esi;  // 001E61CD mov eax, esi
        c.esi = Pop(c);  // 001E61CF pop esi
        c.edi = Pop(c);  // 001E61D0 pop edi
        c.ecx = Pop(c);  // 001E61D1 pop ecx
        return Ret(c, 0x8);  // 001E61D2 ret 0x08
    }
    c.eax = R32(c.esp + 0xCu);  // 001E61D5 mov eax, [esp+0x0C]
    W32(c.eax, c.edi);  // 001E61D9 mov [eax], edi
    W32(c.eax + 0x4u, c.edi);  // 001E61DB mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.edi);  // 001E61DE mov [eax+0x08], edi
    c.edi = Pop(c);  // 001E61E1 pop edi
    c.ecx = Pop(c);  // 001E61E2 pop ecx
    return Ret(c, 0x8);  // 001E61E3 ret 0x08
}

// ScriptKeyTable_FindOrAdd (001E61F0): the array under a key of a script key table, added empty (ScriptKeyTable_SetNewArray_3) when the key is missing; returns it (ret 4)
void ScriptKeyTable_FindOrAdd(X86Context& c) {
    c.eax = R32(c.fs_base);  // 001E61F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 001E61F6 push 0xFFFFFFFF
    Push(c, 0x3722B8u);  // 001E61F8 push 0x3722B8
    Push(c, c.eax);  // 001E61FD push eax
    W32(c.fs_base, c.esp);  // 001E61FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 001E6205 sub esp, 0x0C
    Push(c, c.esi);  // 001E6208 push esi
    Push(c, c.edi);  // 001E6209 push edi
    c.edi = R32(c.esp + 0x24u);  // 001E620A mov edi, [esp+0x24]
    Push(c, c.edi);  // 001E620E push edi
    c.esi = c.ecx;  // 001E620F mov esi, ecx
    CallAt(c, 0x0011DB70, 0x001E6216);  // 001E6211 call 0x0011DB70
    c.ecx = 0u;  // 001E6216 xor ecx, ecx
    if (c.eax == c.ecx) {  // 001E621A jnz 0x001E6239
        W32(c.esp + 0x8u, c.ecx);  // 001E621C mov [esp+0x08], ecx
        W32(c.esp + 0xCu, c.ecx);  // 001E6220 mov [esp+0x0C], ecx
        W32(c.esp + 0x10u, c.ecx);  // 001E6224 mov [esp+0x10], ecx
        c.eax = c.esp + 0x8u;  // 001E6228 lea eax, [esp+0x08]
        Push(c, c.eax);  // 001E622C push eax
        W32(c.esp + 0x20u, c.ecx);  // 001E622D mov [esp+0x20], ecx
        Push(c, c.edi);  // 001E6231 push edi
        c.ecx = c.esi;  // 001E6232 mov ecx, esi
        CallAt(c, 0x001E6120, 0x001E6239);  // 001E6234 call 0x001E6120
    }
    c.ecx = R32(c.esp + 0x14u);  // 001E6239 mov ecx, [esp+0x14]
    c.eax = R32(c.eax);  // 001E623D mov eax, [eax]
    c.edi = Pop(c);  // 001E623F pop edi
    c.esi = Pop(c);  // 001E6240 pop esi
    W32(c.fs_base, c.ecx);  // 001E6241 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 001E6248 add esp, 0x18
    return Ret(c, 0x4);  // 001E624B ret 0x04
}

// ScriptKeyTable_GetOrAddArray_7 (001E6250): the array under a key of a script key table, added empty (ScriptKeyTable_SetArray_5) when the key is missing; returns it (ret 4)
void ScriptKeyTable_GetOrAddArray_7(X86Context& c) {
    c.eax = R32(c.fs_base);  // 001E6250 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 001E6256 push 0xFFFFFFFF
    Push(c, 0x3722D8u);  // 001E6258 push 0x3722D8
    Push(c, c.eax);  // 001E625D push eax
    W32(c.fs_base, c.esp);  // 001E625E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 001E6265 sub esp, 0x0C
    Push(c, c.esi);  // 001E6268 push esi
    Push(c, c.edi);  // 001E6269 push edi
    c.edi = R32(c.esp + 0x24u);  // 001E626A mov edi, [esp+0x24]
    Push(c, c.edi);  // 001E626E push edi
    c.esi = c.ecx;  // 001E626F mov esi, ecx
    CallAt(c, 0x0011DB70, 0x001E6276);  // 001E6271 call 0x0011DB70
    c.ecx = 0u;  // 001E6276 xor ecx, ecx
    if (c.eax == c.ecx) {  // 001E627A jnz 0x001E6299
        W32(c.esp + 0x8u, c.ecx);  // 001E627C mov [esp+0x08], ecx
        W32(c.esp + 0xCu, c.ecx);  // 001E6280 mov [esp+0x0C], ecx
        W32(c.esp + 0x10u, c.ecx);  // 001E6284 mov [esp+0x10], ecx
        c.eax = c.esp + 0x8u;  // 001E6288 lea eax, [esp+0x08]
        Push(c, c.eax);  // 001E628C push eax
        W32(c.esp + 0x20u, c.ecx);  // 001E628D mov [esp+0x20], ecx
        Push(c, c.edi);  // 001E6291 push edi
        c.ecx = c.esi;  // 001E6292 mov ecx, esi
        CallAt(c, 0x001E5F20, 0x001E6299);  // 001E6294 call 0x001E5F20
    }
    c.ecx = R32(c.esp + 0x14u);  // 001E6299 mov ecx, [esp+0x14]
    c.eax = R32(c.eax);  // 001E629D mov eax, [eax]
    c.edi = Pop(c);  // 001E629F pop edi
    c.esi = Pop(c);  // 001E62A0 pop esi
    W32(c.fs_base, c.ecx);  // 001E62A1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 001E62A8 add esp, 0x18
    return Ret(c, 0x4);  // 001E62AB ret 0x04
}

// ScriptKeyTable_GetArrayCopyOrEmpty_6 (001E62B0): the array under a key of a script key table copied (DynArray_Assign4) into the result in the first argument, or an empty one (ret 8)
void ScriptKeyTable_GetArrayCopyOrEmpty_6(X86Context& c) {
    Push(c, c.ecx);  // 001E62B0 push ecx
    c.eax = R32(c.esp + 0xCu);  // 001E62B1 mov eax, [esp+0x0C]
    Push(c, c.edi);  // 001E62B5 push edi
    c.edi = 0u;  // 001E62B6 xor edi, edi
    Push(c, c.eax);  // 001E62B8 push eax
    W32(c.esp + 0x8u, c.edi);  // 001E62B9 mov [esp+0x08], edi
    CallAt(c, 0x0011DB70, 0x001E62C2);  // 001E62BD call 0x0011DB70
    if (c.eax != c.edi) {  // 001E62C4 jz 0x001E62E5
        c.eax = R32(c.eax);  // 001E62C6 mov eax, [eax]
        Push(c, c.esi);  // 001E62C8 push esi
        c.esi = R32(c.esp + 0x10u);  // 001E62C9 mov esi, [esp+0x10]
        Push(c, c.eax);  // 001E62CD push eax
        c.ecx = c.esi;  // 001E62CE mov ecx, esi
        W32(c.esi, c.edi);  // 001E62D0 mov [esi], edi
        W32(c.esi + 0x4u, c.edi);  // 001E62D2 mov [esi+0x04], edi
        W32(c.esi + 0x8u, c.edi);  // 001E62D5 mov [esi+0x08], edi
        CallAt(c, 0x0017BA30, 0x001E62DD);  // 001E62D8 call 0x0017BA30
        c.eax = c.esi;  // 001E62DD mov eax, esi
        c.esi = Pop(c);  // 001E62DF pop esi
        c.edi = Pop(c);  // 001E62E0 pop edi
        c.ecx = Pop(c);  // 001E62E1 pop ecx
        return Ret(c, 0x8);  // 001E62E2 ret 0x08
    }
    c.eax = R32(c.esp + 0xCu);  // 001E62E5 mov eax, [esp+0x0C]
    W32(c.eax, c.edi);  // 001E62E9 mov [eax], edi
    W32(c.eax + 0x4u, c.edi);  // 001E62EB mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.edi);  // 001E62EE mov [eax+0x08], edi
    c.edi = Pop(c);  // 001E62F1 pop edi
    c.ecx = Pop(c);  // 001E62F2 pop ecx
    return Ret(c, 0x8);  // 001E62F3 ret 0x08
}

// std_list_IncSize_3 (001E6470): a list's size (+8) grown by the argument; throws length_error ("list<T> too long", 0x831848) when it would pass 0x0FFFFFFF (ret 4)
void std_list_IncSize_3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 001E6470 mov eax, fs:[0x00000000]
    c.edx = R32(c.esp + 0x4u);  // 001E6476 mov edx, [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 001E647A push 0xFFFFFFFF
    Push(c, 0x372318u);  // 001E647C push 0x372318
    Push(c, c.eax);  // 001E6481 push eax
    W32(c.fs_base, c.esp);  // 001E6482 mov fs:[0x00000000], esp
    c.eax = R32(c.ecx + 0x8u);  // 001E6489 mov eax, [ecx+0x08]
    c.esp = c.esp - 0x44u;  // 001E648C sub esp, 0x44
    Push(c, c.esi);  // 001E648F push esi
    c.esi = 0xFFFFFFFu;  // 001E6490 mov esi, 0xFFFFFFF
    c.esi = c.esi - c.eax;  // 001E6495 sub esi, eax
    ua = c.esi; ub = c.edx;
    c.esi = Pop(c);  // 001E6499 pop esi
    if (ua < ub) {  // 001E649A jnb 0x001E64ED
        Push(c, 0x10u);  // 001E649C push 0x10
        Push(c, 0x831848u);  // 001E649E push 0x831848
        c.ecx = c.esp + 0x8u;  // 001E64A3 lea ecx, [esp+0x08]
        W32(c.esp + 0x20u, 0xFu);  // 001E64A7 mov dword ptr [esp+0x20], 0x0F
        W32(c.esp + 0x1Cu, 0x0u);  // 001E64AF mov dword ptr [esp+0x1C], 0x00
        W8(c.esp + 0xCu, uint8_t(0x0u));  // 001E64B7 mov byte ptr [esp+0x0C], 0x00
        CallAt(c, 0x00015920, 0x001E64C1);  // 001E64BC call 0x00015920
        c.eax = c.esp;  // 001E64C1 lea eax, [esp]
        Push(c, c.eax);  // 001E64C4 push eax
        c.ecx = c.esp + 0x20u;  // 001E64C5 lea ecx, [esp+0x20]
        W32(c.esp + 0x50u, 0x0u);  // 001E64C9 mov dword ptr [esp+0x50], 0x00
        CallAt(c, 0x00013D90, 0x001E64D6);  // 001E64D1 call 0x00013D90
        Push(c, 0x895AF4u);  // 001E64D6 push 0x895AF4
        c.ecx = c.esp + 0x20u;  // 001E64DB lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 001E64DF push ecx
        W32(c.esp + 0x24u, 0x7F7784u);  // 001E64E0 mov dword ptr [esp+0x24], 0x7F7784
        CallAt(c, 0x001F2302, 0x001E64ED);  // 001E64E8 call 0x001F2302
    }
    c.eax = c.eax + c.edx;  // 001E64ED add eax, edx
    W32(c.ecx + 0x8u, c.eax);  // 001E64EF mov [ecx+0x08], eax
    c.ecx = R32(c.esp + 0x44u);  // 001E64F2 mov ecx, [esp+0x44]
    W32(c.fs_base, c.ecx);  // 001E64F6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x50u;  // 001E64FD add esp, 0x50
    return Ret(c, 0x4);  // 001E6500 ret 0x04
}

// HashMap_CopyCtor_6 (001E6990): a hash map's copy constructor: its flag byte, a fresh list head (0x45CA60) and empty buckets, then the other map's entries copied (HashMap_CopyFrom_6) (ret 4)
void HashMap_CopyCtor_6(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001E6990 push 0xFFFFFFFF
    Push(c, 0x372376u);  // 001E6992 push 0x372376
    c.eax = R32(c.fs_base);  // 001E6997 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E699D push eax
    W32(c.fs_base, c.esp);  // 001E699E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001E69A5 push ecx
    Push(c, c.ebx);  // 001E69A6 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 001E69A7 mov ebx, [esp+0x18]
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 001E69AB mov al, byte ptr [ebx]
    Push(c, c.esi);  // 001E69AD push esi
    c.esi = c.ecx;  // 001E69AE mov esi, ecx
    Push(c, c.edi);  // 001E69B0 push edi
    c.edi = c.esi + 0x4u;  // 001E69B1 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 001E69B4 mov ecx, edi
    W32(c.esp + 0xCu, c.esi);  // 001E69B6 mov [esp+0x0C], esi
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 001E69BA mov byte ptr [esi], al
    CallAt(c, 0x0045CA60, 0x001E69C1);  // 001E69BC call 0x0045CA60
    W32(c.edi + 0x4u, c.eax);  // 001E69C1 mov [edi+0x04], eax
    c.eax = 0u;  // 001E69C4 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 001E69C6 mov [edi+0x08], eax
    W32(c.esp + 0x18u, c.eax);  // 001E69C9 mov [esp+0x18], eax
    W32(c.esi + 0x14u, c.eax);  // 001E69CD mov [esi+0x14], eax
    W32(c.esi + 0x18u, c.eax);  // 001E69D0 mov [esi+0x18], eax
    W32(c.esi + 0x1Cu, c.eax);  // 001E69D3 mov [esi+0x1C], eax
    Push(c, c.ebx);  // 001E69D6 push ebx
    c.ecx = c.esi;  // 001E69D7 mov ecx, esi
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 001E69D9 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x001E6880, 0x001E69E3);  // 001E69DE call 0x001E6880
    c.ecx = R32(c.esp + 0x10u);  // 001E69E3 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 001E69E7 pop edi
    c.eax = c.esi;  // 001E69E8 mov eax, esi
    c.esi = Pop(c);  // 001E69EA pop esi
    c.ebx = Pop(c);  // 001E69EB pop ebx
    W32(c.fs_base, c.ecx);  // 001E69EC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001E69F3 add esp, 0x10
    return Ret(c, 0x4);  // 001E69F6 ret 0x04
}

// Scr_EntityWaitList_NotifyByKey (0029ACB0): finds the wait of a wait list (edx: its list at +0x10, end +0x14) whose key (+8) is the first argument's word, and calls its waiter's notify (vtable +4) with the second argument; al 1 when one was found (ret 8)
void Scr_EntityWaitList_NotifyByKey(X86Context& c) {
    c.ecx = R32(c.edx + 0x10u);  // 0029ACB0 mov ecx, [edx+0x10]
    if (c.ecx != 0) {  // 0029ACB5 jz 0x0029ACBB
        c.eax = R32(c.ecx);  // 0029ACB7 mov eax, [ecx]
        goto loc_0029ACBD;  // 0029ACB9 jmp 0x0029ACBD
    }
    c.eax = 0u;  // 0029ACBB xor eax, eax
loc_0029ACBD:
    c.edx = c.edx + 0x14u;  // 0029ACBD add edx, 0x14
    if (c.ecx == c.edx) goto loc_0029ACDD;  // 0029ACC2 jz 0x0029ACDD
    if (c.eax == 0) goto loc_0029ACDD;  // 0029ACC6 jz 0x0029ACDD
    c.edx = R32(c.esp + 0x4u);  // 0029ACC8 mov edx, [esp+0x04]
    c.edx = R32(c.edx);  // 0029ACCC mov edx, [edx]
    c.edi = c.edi;  // 0029ACCE mov edi, edi
loc_0029ACD0:
    if (R32(c.ecx + 0x8u) == c.edx) goto loc_0029ACE2;  // 0029ACD3 jz 0x0029ACE2
    c.ecx = c.eax;  // 0029ACD5 mov ecx, eax
    c.eax = R32(c.eax);  // 0029ACD7 mov eax, [eax]
    if (c.eax != 0) goto loc_0029ACD0;  // 0029ACDB jnz 0x0029ACD0
loc_0029ACDD:
    SetLow8(c.eax, 0u);  // 0029ACDD xor al, al
    return Ret(c, 0x8);  // 0029ACDF ret 0x08
loc_0029ACE2:
    c.ecx = R32(c.ecx + 0x10u);  // 0029ACE2 mov ecx, [ecx+0x10]
    if (c.ecx == 0) goto loc_0029ACDD;  // 0029ACE7 jz 0x0029ACDD
    c.edx = R32(c.esp + 0x8u);  // 0029ACE9 mov edx, [esp+0x08]
    c.eax = R32(c.ecx);  // 0029ACED mov eax, [ecx]
    Push(c, c.edx);  // 0029ACEF push edx
    CallAt(c, R32(c.eax + 0x4u), 0x0029ACF3);  // 0029ACF0 call [eax+0x04]
    SetLow8(c.eax, 0x1u);  // 0029ACF3 mov al, 0x01
    return Ret(c, 0x8);  // 0029ACF5 ret 0x08
}

// Scr_PruneEntityWaitLists (0029ED00): goes through the entity wait lists (0x8DDA8C, end 0x8DDA90): each list whose waits are all freed (Scr_EntityWaitList_FreeWaits) is unlinked (Scr_UnlinkEntityWaitList) and freed (SmallHeap_Free on 0x95F570)
void Scr_PruneEntityWaitLists(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x8DDA8Cu);  // 0029ED00 mov eax, [0x008DDA8C]
    c.esp = c.esp - 0x8u;  // 0029ED05 sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 0029ED0A push esi
    Push(c, c.edi);  // 0029ED0B push edi
    c.edi = c.eax;  // 0029ED0C mov edi, eax
    if (ua != 0) {  // 0029ED0E jz 0x0029ED14
        c.esi = R32(c.eax);  // 0029ED10 mov esi, [eax]
        goto loc_0029ED16;  // 0029ED12 jmp 0x0029ED16
    }
    c.esi = 0u;  // 0029ED14 xor esi, esi
loc_0029ED16:
    if (c.eax == 0x8DDA90u) goto loc_0029ED57;  // 0029ED1B jz 0x0029ED57
    if (c.esi == 0) goto loc_0029ED57;  // 0029ED1F jz 0x0029ED57
    Push(c, c.ebx);  // 0029ED21 push ebx
loc_0029ED22:
    ua = c.esi;
    c.ebx = c.edi;  // 0029ED24 mov ebx, edi
    c.eax = c.esi;  // 0029ED26 mov eax, esi
    if (ua != 0) {  // 0029ED28 jz 0x0029ED2E
        c.edi = c.esi;  // 0029ED2A mov edi, esi
        c.esi = R32(c.esi);  // 0029ED2C mov esi, [esi]
    }
    W32(c.esp + 0x10u, c.eax);  // 0029ED2E mov [esp+0x10], eax
    CallAt(c, 0x0029AC20, 0x0029ED37);  // 0029ED32 call 0x0029AC20
    if ((c.eax & 0xFF) == 0) goto loc_0029ED52;  // 0029ED39 jz 0x0029ED52
    if (c.ebx == 0) goto loc_0029ED52;  // 0029ED3D jz 0x0029ED52
    c.eax = c.ebx;  // 0029ED3F mov eax, ebx
    CallAt(c, 0x0029D500, 0x0029ED46);  // 0029ED41 call 0x0029D500
    c.ecx = R32(0x95F570u);  // 0029ED46 mov ecx, [0x0095F570]
    Push(c, c.ebx);  // 0029ED4C push ebx
    CallAt(c, 0x00044910, 0x0029ED52);  // 0029ED4D call 0x00044910
loc_0029ED52:
    if (c.esi != 0) goto loc_0029ED22;  // 0029ED54 jnz 0x0029ED22
    c.ebx = Pop(c);  // 0029ED56 pop ebx
loc_0029ED57:
    c.edi = Pop(c);  // 0029ED57 pop edi
    c.esi = Pop(c);  // 0029ED58 pop esi
    c.esp = c.esp + 0x8u;  // 0029ED59 add esp, 0x08
    return Ret(c);  // 0029ED5C ret
}

// AtExit_ReleaseScriptStrings_9616b8 (00379900): at exit: the 1024 script strings before 0x9616B8 released, last first
void AtExit_ReleaseScriptStrings_9616b8(X86Context& c) {
    Push(c, c.esi);  // 00379900 push esi
    Push(c, c.edi);  // 00379901 push edi
    c.esi = 0x9616B8u;  // 00379902 mov esi, 0x9616B8
    c.edi = 0x400u;  // 00379907 mov edi, 0x400
    c.esp = c.esp;  // 0037990C lea esp, [esp]
loc_00379910:
    c.esi = c.esi - 0x4u;  // 00379910 sub esi, 0x04
    c.ecx = c.esi;  // 00379913 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0037991A);  // 00379915 call 0x0011D640
    c.edi = c.edi - 1u;  // 0037991A dec edi
    if (c.edi != 0) goto loc_00379910;  // 0037991B jnz 0x00379910
    c.edi = Pop(c);  // 0037991D pop edi
    c.esi = Pop(c);  // 0037991E pop esi
    return Ret(c);  // 0037991F ret
}

// AtExit_ReleaseScriptStrings_98aa74 (00379D50): at exit: the script strings of the 32 40-byte records before 0x98AA74 released, last first
void AtExit_ReleaseScriptStrings_98aa74(X86Context& c) {
    Push(c, c.esi);  // 00379D50 push esi
    Push(c, c.edi);  // 00379D51 push edi
    c.esi = 0x98AA74u;  // 00379D52 mov esi, 0x98AA74
    c.edi = 0x20u;  // 00379D57 mov edi, 0x20
    c.esp = c.esp;  // 00379D5C lea esp, [esp]
loc_00379D60:
    c.esi = c.esi - 0x28u;  // 00379D60 sub esi, 0x28
    c.ecx = c.esi;  // 00379D63 mov ecx, esi
    CallAt(c, 0x0011D640, 0x00379D6A);  // 00379D65 call 0x0011D640
    c.edi = c.edi - 1u;  // 00379D6A dec edi
    if (c.edi != 0) goto loc_00379D60;  // 00379D6B jnz 0x00379D60
    c.edi = Pop(c);  // 00379D6D pop edi
    c.esi = Pop(c);  // 00379D6E pop esi
    return Ret(c);  // 00379D6F ret
}
}  // namespace decomp

DECOMP_FUNC(001E3DC0) { decomp::AeThreadFunctor4_ent_ent_b_hash_Invoke(ctx); }
DECOMP_FUNC(001E3DF0) { decomp::AeThreadFunctor5_ent_ent_str_ent_ent_Ctor(ctx); }
DECOMP_FUNC(001E3E70) { decomp::AeThreadFunctor5_ent_ent_str_ent_ent_Invoke(ctx); }
DECOMP_FUNC(001E3EC0) { decomp::AeThreadFunctor4_ent_i_pathnode_str_Ctor(ctx); }
DECOMP_FUNC(001E3F30) { decomp::AeThreadFunctor4_ent_i_pathnode_str_Invoke(ctx); }
DECOMP_FUNC(001E3F70) { decomp::AeThreadFunctor4_ent_ent_i_vec_Invoke(ctx); }
DECOMP_FUNC(001E3FB0) { decomp::AeThreadFunctor6_ent_hash_i_str_i_ent_Ctor(ctx); }
DECOMP_FUNC(001E4030) { decomp::AeThreadFunctor6_ent_hash_i_str_i_ent_Invoke(ctx); }
DECOMP_FUNC(001E4080) { decomp::AeThreadFunctor5_ent_hash_AnimDirections_AnimAngles_f_Ctor(ctx); }
DECOMP_FUNC(001E40E0) { decomp::AeThreadFunctor5_ent_hash_AnimDirections_AnimAngles_f_Invoke(ctx); }
DECOMP_FUNC(001E4130) { decomp::AeThreadFunctor4_ent_hash_i_f_Invoke(ctx); }
DECOMP_FUNC(001E4280) { decomp::AeThreadFunctor4_ent_str_hash_hash_Ctor(ctx); }
DECOMP_FUNC(001E42F0) { decomp::AeThreadFunctor4_ent_str_hash_hash_Invoke(ctx); }
DECOMP_FUNC(001E4330) { decomp::AeThreadFunctor5_ent_vec_vec_vec_i_Ctor(ctx); }
DECOMP_FUNC(001E43A0) { decomp::AeThreadFunctor5_ent_vec_vec_vec_i_Invoke(ctx); }
DECOMP_FUNC(001E4880) { decomp::DynArray_Erase28(ctx); }
DECOMP_FUNC(001E4C00) { decomp::Scr_CallThread_vt00825be4_2(ctx); }
DECOMP_FUNC(001E4C80) { decomp::Scr_CallThread_ent_f_ent_3(ctx); }
DECOMP_FUNC(001E4DC0) { decomp::Scr_CallThread_ent_hash_f_4(ctx); }
DECOMP_FUNC(001E4F00) { decomp::Scr_CallThread_ent_vec(ctx); }
DECOMP_FUNC(001E4F80) { decomp::Scr_CallThread_ent_f_f_5(ctx); }
DECOMP_FUNC(001E5000) { decomp::Scr_CallThread_ent_hash_AnimDirections_AnimAngles_f_2(ctx); }
DECOMP_FUNC(001E5080) { decomp::Scr_CallThread_ent_hash_i_f_2(ctx); }
DECOMP_FUNC(001E5270) { decomp::Scr_CallThread_ent_f_hash_hash_4(ctx); }
DECOMP_FUNC(001E52F0) { decomp::Scr_CallThread_ent_vec_vec_vec_i(ctx); }
DECOMP_FUNC(001E5370) { decomp::Scr_CallThread_ent_f(ctx); }
DECOMP_FUNC(001E55C0) { decomp::Scr_CallThread_ent_hash_hash_f_5(ctx); }
DECOMP_FUNC(001E5660) { decomp::AeThreadFunctor5_ent_ent_str_ent_ent_DeletingDtor(ctx); }
DECOMP_FUNC(001E5680) { decomp::AeThreadFunctor5_ent_ent_str_ent_ent_Dtor(ctx); }
DECOMP_FUNC(001E56D0) { decomp::AeThreadFunctor_DeletingDtor_2(ctx); }
DECOMP_FUNC(001E56F0) { decomp::AeThreadFunctor_Dtor_2(ctx); }
DECOMP_FUNC(001E57C0) { decomp::AeThreadFunctor4_ent_str_hash_hash_DeletingDtor(ctx); }
DECOMP_FUNC(001E57E0) { decomp::AeThreadFunctor4_ent_str_hash_hash_Dtor(ctx); }
DECOMP_FUNC(001E58A0) { decomp::DynArray_Alloc28(ctx); }
DECOMP_FUNC(001E5F20) { decomp::ScriptKeyTable_SetArray_5(ctx); }
DECOMP_FUNC(001E5FA0) { decomp::ScriptKeyTable_SetNewArray_2(ctx); }
DECOMP_FUNC(001E6020) { decomp::ScriptKeyTable_GetArrayCopyOrEmpty_7(ctx); }
DECOMP_FUNC(001E6070) { decomp::ScriptKeyTable_GetOrAddArray_6(ctx); }
DECOMP_FUNC(001E60D0) { decomp::ScriptKeyTable_GetArrayCopyOrEmpty_4(ctx); }
DECOMP_FUNC(001E6120) { decomp::ScriptKeyTable_SetNewArray_3(ctx); }
DECOMP_FUNC(001E61A0) { decomp::ScriptKeyTable_GetArrayCopyOrEmpty_5(ctx); }
DECOMP_FUNC(001E61F0) { decomp::ScriptKeyTable_FindOrAdd(ctx); }
DECOMP_FUNC(001E6250) { decomp::ScriptKeyTable_GetOrAddArray_7(ctx); }
DECOMP_FUNC(001E62B0) { decomp::ScriptKeyTable_GetArrayCopyOrEmpty_6(ctx); }
DECOMP_FUNC(001E6470) { decomp::std_list_IncSize_3(ctx); }
DECOMP_FUNC(001E6990) { decomp::HashMap_CopyCtor_6(ctx); }
DECOMP_FUNC(0029ACB0) { decomp::Scr_EntityWaitList_NotifyByKey(ctx); }
DECOMP_FUNC(0029ED00) { decomp::Scr_PruneEntityWaitLists(ctx); }
DECOMP_FUNC(00379900) { decomp::AtExit_ReleaseScriptStrings_9616b8(ctx); }
DECOMP_FUNC(00379D50) { decomp::AtExit_ReleaseScriptStrings_98aa74(ctx); }
// ---- a1 round 2 ----
// Agent 1, round 2: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// AeThreadFunctor5_ent_ent_i_str_b_Ctor (0017A490): a script functor built: vtable, function, two entities, an int, a string (copied) and a bool
void AeThreadFunctor5_ent_ent_i_str_b_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017A490 push 0xFFFFFFFF
    Push(c, 0x36F4F8u);  // 0017A492 push 0x36F4F8
    c.eax = R32(c.fs_base);  // 0017A497 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017A49D push eax
    W32(c.fs_base, c.esp);  // 0017A49E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017A4A5 push ecx
    Push(c, c.esi);  // 0017A4A6 push esi
    c.esi = c.ecx;  // 0017A4A7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017A4A9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0017A4AD mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017A4B1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0017A4B5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0017A4B8 mov eax, [esp+0x20]
    W32(c.esi, 0x82444Cu);  // 0017A4BC mov dword ptr [esi], 0x82444C
    c.edx = R32(c.ecx);  // 0017A4C2 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 0017A4C4 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 0017A4C7 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 0017A4C9 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 0017A4CD mov [esi+0x0C], ecx
    c.ecx = R32(c.esp + 0x28u);  // 0017A4D0 mov ecx, [esp+0x28]
    c.eax = R32(c.edx);  // 0017A4D4 mov eax, [edx]
    Push(c, c.ecx);  // 0017A4D6 push ecx
    c.ecx = c.esi + 0x14u;  // 0017A4D7 lea ecx, [esi+0x14]
    W32(c.esp + 0x14u, 0x0u);  // 0017A4DA mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x10u, c.eax);  // 0017A4E2 mov [esi+0x10], eax
    CallAt(c, 0x0011D5E0, 0x0017A4EA);  // 0017A4E5 call 0x0011D5E0
    c.edx = R32(c.esp + 0x2Cu);  // 0017A4EA mov edx, [esp+0x2C]
    SetLow8(c.eax, uint32_t(R8(c.edx)));  // 0017A4EE mov al, byte ptr [edx]
    c.ecx = R32(c.esp + 0x8u);  // 0017A4F0 mov ecx, [esp+0x08]
    W8(c.esi + 0x18u, uint8_t((c.eax & 0xFF)));  // 0017A4F4 mov byte ptr [esi+0x18], al
    c.eax = c.esi;  // 0017A4F7 mov eax, esi
    c.esi = Pop(c);  // 0017A4F9 pop esi
    W32(c.fs_base, c.ecx);  // 0017A4FA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017A501 add esp, 0x10
    return Ret(c, 0x18);  // 0017A504 ret 0x18
}

// AeThreadFunctor5_ent_ent_i_str_b_Invoke (0017A510): a script functor run: its function (+4) called with copies of its arguments
void AeThreadFunctor5_ent_ent_i_str_b_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 0017A510 push ecx
    Push(c, c.esi);  // 0017A511 push esi
    c.esi = c.ecx;  // 0017A512 mov esi, ecx
    c.eax = 0u;  // 0017A514 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x18u)));  // 0017A516 mov al, byte ptr [esi+0x18]
    c.edx = c.esi + 0x14u;  // 0017A519 lea edx, [esi+0x14]
    Push(c, c.eax);  // 0017A51C push eax
    Push(c, c.ecx);  // 0017A51D push ecx
    c.ecx = c.esp;  // 0017A51E mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0017A520 mov [esp+0x0C], esp
    Push(c, c.edx);  // 0017A524 push edx
    CallAt(c, 0x0011D5E0, 0x0017A52A);  // 0017A525 call 0x0011D5E0
    c.eax = R32(c.esi + 0x10u);  // 0017A52A mov eax, [esi+0x10]
    Push(c, c.eax);  // 0017A52D push eax
    Push(c, c.ecx);  // 0017A52E push ecx
    c.ecx = R32(c.esi + 0xCu);  // 0017A52F mov ecx, [esi+0x0C]
    c.eax = c.esp;  // 0017A532 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0017A534 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0017A538 mov [eax], ecx
    c.edx = R32(c.esi + 0x8u);  // 0017A53A mov edx, [esi+0x08]
    Push(c, c.ecx);  // 0017A53D push ecx
    c.eax = c.esp;  // 0017A53E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0017A540 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0017A544 mov [eax], edx
    CallAt(c, R32(c.esi + 0x4u), 0x0017A549);  // 0017A546 call [esi+0x04]
    c.esp = c.esp + 0x14u;  // 0017A549 add esp, 0x14
    c.esi = Pop(c);  // 0017A54C pop esi
    c.ecx = Pop(c);  // 0017A54D pop ecx
    return Ret(c);  // 0017A54E ret
}

// Scr_StartThread_ent_f_f_b (0017AE10): a functor (entity, two floats, bool) allocated (0x922928) and started as a script thread (0x92216C)
void Scr_StartThread_ent_f_f_b(X86Context& c) {
    Push(c, 0x18u);  // 0017AE10 push 0x18
    CallAt(c, R32(0x922928u), 0x0017AE18);  // 0017AE12 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017AE18 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0017AE1C add esp, 0x04
    if (c.eax != 0) {  // 0017AE21 jz 0x0017AE50
        c.edx = R32(c.esp + 0x14u);  // 0017AE23 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0017AE27 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0017AE2A mov edx, [esp+0x1C]
        W32(c.eax, 0x824434u);  // 0017AE2E mov dword ptr [eax], 0x824434
        W32(c.eax + 0x8u, c.ecx);  // 0017AE34 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0017AE37 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0017AE39 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0017AE3C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0017AE40 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0017AE42 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 0017AE45 mov edx, [esp+0x24]
        SetLow8(c.edx, uint32_t(R8(c.edx)));  // 0017AE49 mov dl, byte ptr [edx]
        W8(c.eax + 0x14u, uint8_t((c.edx & 0xFF)));  // 0017AE4B mov byte ptr [eax+0x14], dl
        goto loc_0017AE52;  // 0017AE4E jmp 0x0017AE52
    }
    c.eax = 0u;  // 0017AE50 xor eax, eax
loc_0017AE52:
    c.edx = R32(c.esp + 0x4u);  // 0017AE52 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0017AE56 push edx
    c.edx = R32(c.esp + 0xCu);  // 0017AE57 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0017AE5B push eax
    c.eax = R32(c.esp + 0x18u);  // 0017AE5C mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0017AE60 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0017AE61 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0017AE65 push eax
    Push(c, c.ecx);  // 0017AE66 push ecx
    Push(c, c.edx);  // 0017AE67 push edx
    CallAt(c, R32(0x92216Cu), 0x0017AE6E);  // 0017AE68 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0017AE6E add esp, 0x18
    return Ret(c);  // 0017AE71 ret
}

// Scr_StartThread_ent_RespawnerAttributes (0017B410): a functor (entity, respawner attributes) allocated and started as a script thread
void Scr_StartThread_ent_RespawnerAttributes(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0017B410 push 0xFFFFFFFF
    Push(c, 0x36F53Bu);  // 0017B412 push 0x36F53B
    c.eax = R32(c.fs_base);  // 0017B417 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017B41D push eax
    W32(c.fs_base, c.esp);  // 0017B41E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017B425 push ecx
    Push(c, 0xECu);  // 0017B426 push 0xEC
    CallAt(c, R32(0x922928u), 0x0017B431);  // 0017B42B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0017B431 add esp, 0x04
    W32(c.esp, c.eax);  // 0017B434 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0017B439 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0017B441 jz 0x0017B45B
        c.ecx = R32(c.esp + 0x2Cu);  // 0017B443 mov ecx, [esp+0x2C]
        Push(c, c.ecx);  // 0017B447 push ecx
        c.ecx = R32(c.esp + 0x28u);  // 0017B448 mov ecx, [esp+0x28]
        c.edx = c.esp + 0x2Cu;  // 0017B44C lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0017B450 push edx
        Push(c, c.ecx);  // 0017B451 push ecx
        c.ecx = c.eax;  // 0017B452 mov ecx, eax
        CallAt(c, 0x0017A9A0, 0x0017B459);  // 0017B454 call 0x0017A9A0
        goto loc_0017B45D;  // 0017B459 jmp 0x0017B45D
    }
    c.eax = 0u;  // 0017B45B xor eax, eax
loc_0017B45D:
    c.edx = R32(c.esp + 0x14u);  // 0017B45D mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0017B461 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0017B465 push edx
    c.edx = R32(c.esp + 0x20u);  // 0017B466 mov edx, [esp+0x20]
    Push(c, c.eax);  // 0017B46A push eax
    c.eax = R32(c.esp + 0x30u);  // 0017B46B mov eax, [esp+0x30]
    Push(c, c.eax);  // 0017B46F push eax
    c.eax = R32(c.esp + 0x24u);  // 0017B470 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0017B474 push ecx
    Push(c, c.edx);  // 0017B475 push edx
    Push(c, c.eax);  // 0017B476 push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0017B477 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0017B485);  // 0017B47F call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017B485 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0017B489 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0017B490 add esp, 0x28
    return Ret(c);  // 0017B493 ret
}

// Scr_StartThread_ent_vec_b_3 (0017B5C0): a functor (entity, vector, bool) allocated and started as a script thread
void Scr_StartThread_ent_vec_b_3(X86Context& c) {
    Push(c, 0x1Cu);  // 0017B5C0 push 0x1C
    CallAt(c, R32(0x922928u), 0x0017B5C8);  // 0017B5C2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017B5C8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0017B5CC add esp, 0x04
    if (c.eax != 0) {  // 0017B5D1 jz 0x0017B609
        c.edx = R32(c.esp + 0x14u);  // 0017B5D3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0017B5D7 mov [eax+0x04], edx
        Push(c, c.esi);  // 0017B5DA push esi
        c.esi = R32(c.esp + 0x20u);  // 0017B5DB mov esi, [esp+0x20]
        W32(c.eax, 0x8244DCu);  // 0017B5DF mov dword ptr [eax], 0x8244DC
        W32(c.eax + 0x8u, c.ecx);  // 0017B5E5 mov [eax+0x08], ecx
        Push(c, c.edi);  // 0017B5E8 push edi
        c.edi = R32(c.esi);  // 0017B5E9 mov edi, [esi]
        c.edx = c.eax + 0xCu;  // 0017B5EB lea edx, [eax+0x0C]
        W32(c.edx, c.edi);  // 0017B5EE mov [edx], edi
        c.edi = R32(c.esi + 0x4u);  // 0017B5F0 mov edi, [esi+0x04]
        W32(c.edx + 0x4u, c.edi);  // 0017B5F3 mov [edx+0x04], edi
        c.esi = R32(c.esi + 0x8u);  // 0017B5F6 mov esi, [esi+0x08]
        W32(c.edx + 0x8u, c.esi);  // 0017B5F9 mov [edx+0x08], esi
        c.edx = R32(c.esp + 0x28u);  // 0017B5FC mov edx, [esp+0x28]
        SetLow8(c.edx, uint32_t(R8(c.edx)));  // 0017B600 mov dl, byte ptr [edx]
        c.edi = Pop(c);  // 0017B602 pop edi
        W8(c.eax + 0x18u, uint8_t((c.edx & 0xFF)));  // 0017B603 mov byte ptr [eax+0x18], dl
        c.esi = Pop(c);  // 0017B606 pop esi
        goto loc_0017B60B;  // 0017B607 jmp 0x0017B60B
    }
    c.eax = 0u;  // 0017B609 xor eax, eax
loc_0017B60B:
    c.edx = R32(c.esp + 0x4u);  // 0017B60B mov edx, [esp+0x04]
    Push(c, c.edx);  // 0017B60F push edx
    c.edx = R32(c.esp + 0xCu);  // 0017B610 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0017B614 push eax
    c.eax = R32(c.esp + 0x18u);  // 0017B615 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0017B619 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0017B61A mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0017B61E push eax
    Push(c, c.ecx);  // 0017B61F push ecx
    Push(c, c.edx);  // 0017B620 push edx
    CallAt(c, R32(0x92216Cu), 0x0017B627);  // 0017B621 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0017B627 add esp, 0x18
    return Ret(c);  // 0017B62A ret
}

// ScriptKeyTable_SetArrayBytes (0017C100): a new 12-byte array (Scr_Alloc) built from the argument (0x17BB40) and set at the key in the table (ScriptKeyTable_Set)
void ScriptKeyTable_SetArrayBytes(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0017C100 push 0xFFFFFFFF
    Push(c, 0x36F47Bu);  // 0017C102 push 0x36F47B
    c.eax = R32(c.fs_base);  // 0017C107 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017C10D push eax
    W32(c.fs_base, c.esp);  // 0017C10E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017C115 push ecx
    Push(c, c.esi);  // 0017C116 push esi
    Push(c, c.edi);  // 0017C117 push edi
    Push(c, 0x4u);  // 0017C118 push 0x04
    Push(c, 0xCu);  // 0017C11A push 0x0C
    c.edi = c.ecx;  // 0017C11C mov edi, ecx
    CallAt(c, 0x002FB3D0, 0x0017C123);  // 0017C11E call 0x002FB3D0
    c.esi = c.eax;  // 0017C123 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0017C125 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 0017C128 mov [esp+0x08], esi
    c.eax = 0u;  // 0017C12C xor eax, eax
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x14u, 0x1u);  // 0017C130 mov dword ptr [esp+0x14], 0x01
    if (ua != ub) {  // 0017C138 jz 0x0017C150
        W32(c.esi, c.eax);  // 0017C13A mov [esi], eax
        W32(c.esi + 0x4u, c.eax);  // 0017C13C mov [esi+0x04], eax
        W32(c.esi + 0x8u, c.eax);  // 0017C13F mov [esi+0x08], eax
        c.eax = R32(c.esp + 0x20u);  // 0017C142 mov eax, [esp+0x20]
        Push(c, c.eax);  // 0017C146 push eax
        c.ecx = c.esi;  // 0017C147 mov ecx, esi
        CallAt(c, 0x0017BB40, 0x0017C14E);  // 0017C149 call 0x0017BB40
        goto loc_0017C152;  // 0017C14E jmp 0x0017C152
    }
    c.esi = 0u;  // 0017C150 xor esi, esi
loc_0017C152:
    c.ecx = R32(c.esp + 0x1Cu);  // 0017C152 mov ecx, [esp+0x1C]
    Push(c, c.esi);  // 0017C156 push esi
    Push(c, c.ecx);  // 0017C157 push ecx
    c.ecx = c.edi;  // 0017C158 mov ecx, edi
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0017C15A mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011EA10, 0x0017C167);  // 0017C162 call 0x0011EA10
    c.ecx = R32(c.esp + 0xCu);  // 0017C167 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 0017C16B pop edi
    c.esi = Pop(c);  // 0017C16C pop esi
    W32(c.fs_base, c.ecx);  // 0017C16D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017C174 add esp, 0x10
    return Ret(c, 0x8);  // 0017C177 ret 0x08
}

// ScriptKeyTable_SetArray_2 (0017C200): a new array built from the argument and set at the key in the table
void ScriptKeyTable_SetArray_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0017C200 push 0xFFFFFFFF
    Push(c, 0x36F47Bu);  // 0017C202 push 0x36F47B
    c.eax = R32(c.fs_base);  // 0017C207 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017C20D push eax
    W32(c.fs_base, c.esp);  // 0017C20E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017C215 push ecx
    Push(c, c.esi);  // 0017C216 push esi
    Push(c, c.edi);  // 0017C217 push edi
    Push(c, 0x4u);  // 0017C218 push 0x04
    Push(c, 0xCu);  // 0017C21A push 0x0C
    c.edi = c.ecx;  // 0017C21C mov edi, ecx
    CallAt(c, 0x002FB3D0, 0x0017C223);  // 0017C21E call 0x002FB3D0
    c.esi = c.eax;  // 0017C223 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0017C225 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 0017C228 mov [esp+0x08], esi
    c.eax = 0u;  // 0017C22C xor eax, eax
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x14u, 0x1u);  // 0017C230 mov dword ptr [esp+0x14], 0x01
    if (ua != ub) {  // 0017C238 jz 0x0017C250
        W32(c.esi, c.eax);  // 0017C23A mov [esi], eax
        W32(c.esi + 0x4u, c.eax);  // 0017C23C mov [esi+0x04], eax
        W32(c.esi + 0x8u, c.eax);  // 0017C23F mov [esi+0x08], eax
        c.eax = R32(c.esp + 0x20u);  // 0017C242 mov eax, [esp+0x20]
        Push(c, c.eax);  // 0017C246 push eax
        c.ecx = c.esi;  // 0017C247 mov ecx, esi
        CallAt(c, 0x0045C740, 0x0017C24E);  // 0017C249 call 0x0045C740
        goto loc_0017C252;  // 0017C24E jmp 0x0017C252
    }
    c.esi = 0u;  // 0017C250 xor esi, esi
loc_0017C252:
    c.ecx = R32(c.esp + 0x1Cu);  // 0017C252 mov ecx, [esp+0x1C]
    Push(c, c.esi);  // 0017C256 push esi
    Push(c, c.ecx);  // 0017C257 push ecx
    c.ecx = c.edi;  // 0017C258 mov ecx, edi
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0017C25A mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011EA10, 0x0017C267);  // 0017C262 call 0x0011EA10
    c.ecx = R32(c.esp + 0xCu);  // 0017C267 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 0017C26B pop edi
    c.esi = Pop(c);  // 0017C26C pop esi
    W32(c.fs_base, c.ecx);  // 0017C26D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017C274 add esp, 0x10
    return Ret(c, 0x8);  // 0017C277 ret 0x08
}

// ScriptKeyTable_SetArray_3 (0017C330): a new array built from the argument and set at the key in the table
void ScriptKeyTable_SetArray_3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0017C330 push 0xFFFFFFFF
    Push(c, 0x36F47Bu);  // 0017C332 push 0x36F47B
    c.eax = R32(c.fs_base);  // 0017C337 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017C33D push eax
    W32(c.fs_base, c.esp);  // 0017C33E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017C345 push ecx
    Push(c, c.esi);  // 0017C346 push esi
    Push(c, c.edi);  // 0017C347 push edi
    Push(c, 0x4u);  // 0017C348 push 0x04
    Push(c, 0xCu);  // 0017C34A push 0x0C
    c.edi = c.ecx;  // 0017C34C mov edi, ecx
    CallAt(c, 0x002FB3D0, 0x0017C353);  // 0017C34E call 0x002FB3D0
    c.esi = c.eax;  // 0017C353 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0017C355 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 0017C358 mov [esp+0x08], esi
    c.eax = 0u;  // 0017C35C xor eax, eax
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x14u, 0x1u);  // 0017C360 mov dword ptr [esp+0x14], 0x01
    if (ua != ub) {  // 0017C368 jz 0x0017C380
        W32(c.esi, c.eax);  // 0017C36A mov [esi], eax
        W32(c.esi + 0x4u, c.eax);  // 0017C36C mov [esi+0x04], eax
        W32(c.esi + 0x8u, c.eax);  // 0017C36F mov [esi+0x08], eax
        c.eax = R32(c.esp + 0x20u);  // 0017C372 mov eax, [esp+0x20]
        Push(c, c.eax);  // 0017C376 push eax
        c.ecx = c.esi;  // 0017C377 mov ecx, esi
        CallAt(c, 0x0045C7C0, 0x0017C37E);  // 0017C379 call 0x0045C7C0
        goto loc_0017C382;  // 0017C37E jmp 0x0017C382
    }
    c.esi = 0u;  // 0017C380 xor esi, esi
loc_0017C382:
    c.ecx = R32(c.esp + 0x1Cu);  // 0017C382 mov ecx, [esp+0x1C]
    Push(c, c.esi);  // 0017C386 push esi
    Push(c, c.ecx);  // 0017C387 push ecx
    c.ecx = c.edi;  // 0017C388 mov ecx, edi
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0017C38A mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011EA10, 0x0017C397);  // 0017C392 call 0x0011EA10
    c.ecx = R32(c.esp + 0xCu);  // 0017C397 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 0017C39B pop edi
    c.esi = Pop(c);  // 0017C39C pop esi
    W32(c.fs_base, c.ecx);  // 0017C39D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017C3A4 add esp, 0x10
    return Ret(c, 0x8);  // 0017C3A7 ret 0x08
}

// ScriptKeyTable_SetArray_4 (0017C460): a new array built from the argument and set at the key in the table
void ScriptKeyTable_SetArray_4(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0017C460 push 0xFFFFFFFF
    Push(c, 0x36F47Bu);  // 0017C462 push 0x36F47B
    c.eax = R32(c.fs_base);  // 0017C467 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017C46D push eax
    W32(c.fs_base, c.esp);  // 0017C46E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017C475 push ecx
    Push(c, c.esi);  // 0017C476 push esi
    Push(c, c.edi);  // 0017C477 push edi
    Push(c, 0x4u);  // 0017C478 push 0x04
    Push(c, 0xCu);  // 0017C47A push 0x0C
    c.edi = c.ecx;  // 0017C47C mov edi, ecx
    CallAt(c, 0x002FB3D0, 0x0017C483);  // 0017C47E call 0x002FB3D0
    c.esi = c.eax;  // 0017C483 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0017C485 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 0017C488 mov [esp+0x08], esi
    c.eax = 0u;  // 0017C48C xor eax, eax
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x14u, 0x1u);  // 0017C490 mov dword ptr [esp+0x14], 0x01
    if (ua != ub) {  // 0017C498 jz 0x0017C4B0
        W32(c.esi, c.eax);  // 0017C49A mov [esi], eax
        W32(c.esi + 0x4u, c.eax);  // 0017C49C mov [esi+0x04], eax
        W32(c.esi + 0x8u, c.eax);  // 0017C49F mov [esi+0x08], eax
        c.eax = R32(c.esp + 0x20u);  // 0017C4A2 mov eax, [esp+0x20]
        Push(c, c.eax);  // 0017C4A6 push eax
        c.ecx = c.esi;  // 0017C4A7 mov ecx, esi
        CallAt(c, 0x0045C860, 0x0017C4AE);  // 0017C4A9 call 0x0045C860
        goto loc_0017C4B2;  // 0017C4AE jmp 0x0017C4B2
    }
    c.esi = 0u;  // 0017C4B0 xor esi, esi
loc_0017C4B2:
    c.ecx = R32(c.esp + 0x1Cu);  // 0017C4B2 mov ecx, [esp+0x1C]
    Push(c, c.esi);  // 0017C4B6 push esi
    Push(c, c.ecx);  // 0017C4B7 push ecx
    c.ecx = c.edi;  // 0017C4B8 mov ecx, edi
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0017C4BA mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011EA10, 0x0017C4C7);  // 0017C4C2 call 0x0011EA10
    c.ecx = R32(c.esp + 0xCu);  // 0017C4C7 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 0017C4CB pop edi
    c.esi = Pop(c);  // 0017C4CC pop esi
    W32(c.fs_base, c.ecx);  // 0017C4CD mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017C4D4 add esp, 0x10
    return Ret(c, 0x8);  // 0017C4D7 ret 0x08
}

// ScriptKeyTable_SetNewArray (0017C590): a new array (Scr_Alloc, 0x45C8E0) set at the key in the table
void ScriptKeyTable_SetNewArray(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0017C590 push 0xFFFFFFFF
    Push(c, 0x36F47Bu);  // 0017C592 push 0x36F47B
    c.eax = R32(c.fs_base);  // 0017C597 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017C59D push eax
    W32(c.fs_base, c.esp);  // 0017C59E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017C5A5 push ecx
    Push(c, c.esi);  // 0017C5A6 push esi
    Push(c, c.edi);  // 0017C5A7 push edi
    Push(c, 0x4u);  // 0017C5A8 push 0x04
    Push(c, 0xCu);  // 0017C5AA push 0x0C
    c.edi = c.ecx;  // 0017C5AC mov edi, ecx
    CallAt(c, 0x002FB3D0, 0x0017C5B3);  // 0017C5AE call 0x002FB3D0
    c.esi = c.eax;  // 0017C5B3 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0017C5B5 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 0017C5B8 mov [esp+0x08], esi
    c.eax = 0u;  // 0017C5BC xor eax, eax
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x14u, 0x1u);  // 0017C5C0 mov dword ptr [esp+0x14], 0x01
    if (ua != ub) {  // 0017C5C8 jz 0x0017C5E0
        W32(c.esi, c.eax);  // 0017C5CA mov [esi], eax
        W32(c.esi + 0x4u, c.eax);  // 0017C5CC mov [esi+0x04], eax
        W32(c.esi + 0x8u, c.eax);  // 0017C5CF mov [esi+0x08], eax
        c.eax = R32(c.esp + 0x20u);  // 0017C5D2 mov eax, [esp+0x20]
        Push(c, c.eax);  // 0017C5D6 push eax
        c.ecx = c.esi;  // 0017C5D7 mov ecx, esi
        CallAt(c, 0x0045C8E0, 0x0017C5DE);  // 0017C5D9 call 0x0045C8E0
        goto loc_0017C5E2;  // 0017C5DE jmp 0x0017C5E2
    }
    c.esi = 0u;  // 0017C5E0 xor esi, esi
loc_0017C5E2:
    c.ecx = R32(c.esp + 0x1Cu);  // 0017C5E2 mov ecx, [esp+0x1C]
    Push(c, c.esi);  // 0017C5E6 push esi
    Push(c, c.ecx);  // 0017C5E7 push ecx
    c.ecx = c.edi;  // 0017C5E8 mov ecx, edi
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0017C5EA mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011EA10, 0x0017C5F7);  // 0017C5F2 call 0x0011EA10
    c.ecx = R32(c.esp + 0xCu);  // 0017C5F7 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 0017C5FB pop edi
    c.esi = Pop(c);  // 0017C5FC pop esi
    W32(c.fs_base, c.ecx);  // 0017C5FD mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017C604 add esp, 0x10
    return Ret(c, 0x8);  // 0017C607 ret 0x08
}

// AeThreadFunctor4_ent_ent_arrf_i_Dtor (0017C8D0): a script functor destructed: its array (+0x10) freed (Scr_Free), the base vtable restored
void AeThreadFunctor4_ent_ent_arrf_i_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0017C8D0 push 0xFFFFFFFF
    Push(c, 0x36F4F8u);  // 0017C8D2 push 0x36F4F8
    c.eax = R32(c.fs_base);  // 0017C8D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017C8DD push eax
    W32(c.fs_base, c.esp);  // 0017C8DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017C8E5 push ecx
    Push(c, c.esi);  // 0017C8E6 push esi
    c.esi = c.ecx;  // 0017C8E7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017C8E9 mov [esp+0x04], esi
    c.eax = R32(c.esi + 0x10u);  // 0017C8ED mov eax, [esi+0x10]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x0u);  // 0017C8F2 mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 0017C8FA jz 0x0017C905
        Push(c, c.eax);  // 0017C8FC push eax
        CallAt(c, 0x002F5E10, 0x0017C902);  // 0017C8FD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0017C902 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 0017C905 mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0017C909 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0017C90F pop esi
    W32(c.fs_base, c.ecx);  // 0017C910 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017C917 add esp, 0x10
    return Ret(c);  // 0017C91A ret
}

// AeThreadFunctor9_ent_ent_arrent_f_f_hash_hash_i_arr_Dtor (0017C940): a script functor destructed: its two arrays freed (Scr_Free), the base vtable restored
void AeThreadFunctor9_ent_ent_arrent_f_f_hash_hash_i_arr_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0017C940 push 0xFFFFFFFF
    Push(c, 0x36F4E3u);  // 0017C942 push 0x36F4E3
    c.eax = R32(c.fs_base);  // 0017C947 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017C94D push eax
    W32(c.fs_base, c.esp);  // 0017C94E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017C955 push ecx
    Push(c, c.esi);  // 0017C956 push esi
    c.esi = c.ecx;  // 0017C957 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017C959 mov [esp+0x04], esi
    c.eax = R32(c.esi + 0x30u);  // 0017C95D mov eax, [esi+0x30]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x1u);  // 0017C962 mov dword ptr [esp+0x10], 0x01
    if (ua != 0) {  // 0017C96A jz 0x0017C975
        Push(c, c.eax);  // 0017C96C push eax
        CallAt(c, 0x002F5E10, 0x0017C972);  // 0017C96D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0017C972 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x10u);  // 0017C975 mov eax, [esi+0x10]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0017C97A mov byte ptr [esp+0x10], 0x00
    if (ua != 0) {  // 0017C97F jz 0x0017C98A
        Push(c, c.eax);  // 0017C981 push eax
        CallAt(c, 0x002F5E10, 0x0017C987);  // 0017C982 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0017C987 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 0017C98A mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0017C98E mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0017C994 pop esi
    W32(c.fs_base, c.ecx);  // 0017C995 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017C99C add esp, 0x10
    return Ret(c);  // 0017C99F ret
}

// AeThreadFunctor4_ent_ent_ent_arrent_Dtor (0017C9C0): a script functor destructed: its array (+0x14) freed (Scr_Free), the base vtable restored
void AeThreadFunctor4_ent_ent_ent_arrent_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0017C9C0 push 0xFFFFFFFF
    Push(c, 0x36F4F8u);  // 0017C9C2 push 0x36F4F8
    c.eax = R32(c.fs_base);  // 0017C9C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017C9CD push eax
    W32(c.fs_base, c.esp);  // 0017C9CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017C9D5 push ecx
    Push(c, c.esi);  // 0017C9D6 push esi
    c.esi = c.ecx;  // 0017C9D7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017C9D9 mov [esp+0x04], esi
    c.eax = R32(c.esi + 0x14u);  // 0017C9DD mov eax, [esi+0x14]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x0u);  // 0017C9E2 mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 0017C9EA jz 0x0017C9F5
        Push(c, c.eax);  // 0017C9EC push eax
        CallAt(c, 0x002F5E10, 0x0017C9F2);  // 0017C9ED call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0017C9F2 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 0017C9F5 mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0017C9F9 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0017C9FF pop esi
    W32(c.fs_base, c.ecx);  // 0017CA00 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017CA07 add esp, 0x10
    return Ret(c);  // 0017CA0A ret
}

// HashMap_Ctor (0017E3E0): a script hash map built: its flag byte, list head (std_list_BuyHead), nine buckets (0x17E190) and sizes
void HashMap_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017E3E0 push 0xFFFFFFFF
    Push(c, 0x36F64Bu);  // 0017E3E2 push 0x36F64B
    c.eax = R32(c.fs_base);  // 0017E3E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017E3ED push eax
    W32(c.fs_base, c.esp);  // 0017E3EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017E3F5 push ecx
    c.eax = R32(c.esp + 0x14u);  // 0017E3F6 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0017E3FA push esi
    c.esi = c.ecx;  // 0017E3FB mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0017E3FD mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0017E3FF push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 0017E400 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 0017E402 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0017E405 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 0017E407 mov [esp+0x08], esi
    CallAt(c, 0x0017BC80, 0x0017E410);  // 0017E40B call 0x0017BC80
    W32(c.edi + 0x4u, c.eax);  // 0017E410 mov [edi+0x04], eax
    c.eax = 0u;  // 0017E413 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0017E415 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 0017E418 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0017E41B mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0017E41F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0017E423 push eax
    Push(c, 0x9u);  // 0017E424 push 0x09
    c.ecx = c.esi + 0x10u;  // 0017E426 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 0017E429 mov [esp+0x24], edx
    CallAt(c, 0x0017E190, 0x0017E432);  // 0017E42D call 0x0017E190
    c.ecx = R32(c.esp + 0xCu);  // 0017E432 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 0017E436 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 0017E43B mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 0017E43E mov [esi+0x24], eax
    c.edi = Pop(c);  // 0017E441 pop edi
    c.eax = c.esi;  // 0017E442 mov eax, esi
    c.esi = Pop(c);  // 0017E444 pop esi
    W32(c.fs_base, c.ecx);  // 0017E445 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017E44C add esp, 0x10
    return Ret(c, 0x8);  // 0017E44F ret 0x08
}

// HashMap_CopyCtor (0017EB20): a script hash map built as a copy of the argument (HashMap_CopyFrom)
void HashMap_CopyCtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017EB20 push 0xFFFFFFFF
    Push(c, 0x36F696u);  // 0017EB22 push 0x36F696
    c.eax = R32(c.fs_base);  // 0017EB27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017EB2D push eax
    W32(c.fs_base, c.esp);  // 0017EB2E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017EB35 push ecx
    Push(c, c.ebx);  // 0017EB36 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 0017EB37 mov ebx, [esp+0x18]
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 0017EB3B mov al, byte ptr [ebx]
    Push(c, c.esi);  // 0017EB3D push esi
    c.esi = c.ecx;  // 0017EB3E mov esi, ecx
    Push(c, c.edi);  // 0017EB40 push edi
    c.edi = c.esi + 0x4u;  // 0017EB41 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0017EB44 mov ecx, edi
    W32(c.esp + 0xCu, c.esi);  // 0017EB46 mov [esp+0x0C], esi
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0017EB4A mov byte ptr [esi], al
    CallAt(c, 0x0017BC80, 0x0017EB51);  // 0017EB4C call 0x0017BC80
    W32(c.edi + 0x4u, c.eax);  // 0017EB51 mov [edi+0x04], eax
    c.eax = 0u;  // 0017EB54 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0017EB56 mov [edi+0x08], eax
    W32(c.esp + 0x18u, c.eax);  // 0017EB59 mov [esp+0x18], eax
    W32(c.esi + 0x14u, c.eax);  // 0017EB5D mov [esi+0x14], eax
    W32(c.esi + 0x18u, c.eax);  // 0017EB60 mov [esi+0x18], eax
    W32(c.esi + 0x1Cu, c.eax);  // 0017EB63 mov [esi+0x1C], eax
    Push(c, c.ebx);  // 0017EB66 push ebx
    c.ecx = c.esi;  // 0017EB67 mov ecx, esi
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 0017EB69 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0017E460, 0x0017EB73);  // 0017EB6E call 0x0017E460
    c.ecx = R32(c.esp + 0x10u);  // 0017EB73 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0017EB77 pop edi
    c.eax = c.esi;  // 0017EB78 mov eax, esi
    c.esi = Pop(c);  // 0017EB7A pop esi
    c.ebx = Pop(c);  // 0017EB7B pop ebx
    W32(c.fs_base, c.ecx);  // 0017EB7C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017EB83 add esp, 0x10
    return Ret(c, 0x4);  // 0017EB86 ret 0x04
}

// HashMap_CopyCtor_2 (0017EB90): a script hash map built as a copy of the argument
void HashMap_CopyCtor_2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017EB90 push 0xFFFFFFFF
    Push(c, 0x36F6B6u);  // 0017EB92 push 0x36F6B6
    c.eax = R32(c.fs_base);  // 0017EB97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017EB9D push eax
    W32(c.fs_base, c.esp);  // 0017EB9E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017EBA5 push ecx
    Push(c, c.ebx);  // 0017EBA6 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 0017EBA7 mov ebx, [esp+0x18]
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 0017EBAB mov al, byte ptr [ebx]
    Push(c, c.esi);  // 0017EBAD push esi
    c.esi = c.ecx;  // 0017EBAE mov esi, ecx
    Push(c, c.edi);  // 0017EBB0 push edi
    c.edi = c.esi + 0x4u;  // 0017EBB1 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0017EBB4 mov ecx, edi
    W32(c.esp + 0xCu, c.esi);  // 0017EBB6 mov [esp+0x0C], esi
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0017EBBA mov byte ptr [esi], al
    CallAt(c, 0x0078AE80, 0x0017EBC1);  // 0017EBBC call 0x0078AE80
    W32(c.edi + 0x4u, c.eax);  // 0017EBC1 mov [edi+0x04], eax
    c.eax = 0u;  // 0017EBC4 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0017EBC6 mov [edi+0x08], eax
    W32(c.esp + 0x18u, c.eax);  // 0017EBC9 mov [esp+0x18], eax
    W32(c.esi + 0x14u, c.eax);  // 0017EBCD mov [esi+0x14], eax
    W32(c.esi + 0x18u, c.eax);  // 0017EBD0 mov [esi+0x18], eax
    W32(c.esi + 0x1Cu, c.eax);  // 0017EBD3 mov [esi+0x1C], eax
    Push(c, c.ebx);  // 0017EBD6 push ebx
    c.ecx = c.esi;  // 0017EBD7 mov ecx, esi
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 0017EBD9 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0017E570, 0x0017EBE3);  // 0017EBDE call 0x0017E570
    c.ecx = R32(c.esp + 0x10u);  // 0017EBE3 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0017EBE7 pop edi
    c.eax = c.esi;  // 0017EBE8 mov eax, esi
    c.esi = Pop(c);  // 0017EBEA pop esi
    c.ebx = Pop(c);  // 0017EBEB pop ebx
    W32(c.fs_base, c.ecx);  // 0017EBEC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017EBF3 add esp, 0x10
    return Ret(c, 0x4);  // 0017EBF6 ret 0x04
}

// HashMap_CopyCtor_3 (0017F9C0): a script hash map built as a copy of the argument
void HashMap_CopyCtor_3(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017F9C0 push 0xFFFFFFFF
    Push(c, 0x36F816u);  // 0017F9C2 push 0x36F816
    c.eax = R32(c.fs_base);  // 0017F9C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017F9CD push eax
    W32(c.fs_base, c.esp);  // 0017F9CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017F9D5 push ecx
    Push(c, c.ebx);  // 0017F9D6 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 0017F9D7 mov ebx, [esp+0x18]
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 0017F9DB mov al, byte ptr [ebx]
    Push(c, c.esi);  // 0017F9DD push esi
    c.esi = c.ecx;  // 0017F9DE mov esi, ecx
    Push(c, c.edi);  // 0017F9E0 push edi
    c.edi = c.esi + 0x4u;  // 0017F9E1 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0017F9E4 mov ecx, edi
    W32(c.esp + 0xCu, c.esi);  // 0017F9E6 mov [esp+0x0C], esi
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0017F9EA mov byte ptr [esi], al
    CallAt(c, 0x0045CA80, 0x0017F9F1);  // 0017F9EC call 0x0045CA80
    W32(c.edi + 0x4u, c.eax);  // 0017F9F1 mov [edi+0x04], eax
    c.eax = 0u;  // 0017F9F4 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0017F9F6 mov [edi+0x08], eax
    W32(c.esp + 0x18u, c.eax);  // 0017F9F9 mov [esp+0x18], eax
    W32(c.esi + 0x14u, c.eax);  // 0017F9FD mov [esi+0x14], eax
    W32(c.esi + 0x18u, c.eax);  // 0017FA00 mov [esi+0x18], eax
    W32(c.esi + 0x1Cu, c.eax);  // 0017FA03 mov [esi+0x1C], eax
    Push(c, c.ebx);  // 0017FA06 push ebx
    c.ecx = c.esi;  // 0017FA07 mov ecx, esi
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 0017FA09 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0017F750, 0x0017FA13);  // 0017FA0E call 0x0017F750
    c.ecx = R32(c.esp + 0x10u);  // 0017FA13 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0017FA17 pop edi
    c.eax = c.esi;  // 0017FA18 mov eax, esi
    c.esi = Pop(c);  // 0017FA1A pop esi
    c.ebx = Pop(c);  // 0017FA1B pop ebx
    W32(c.fs_base, c.ecx);  // 0017FA1C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017FA23 add esp, 0x10
    return Ret(c, 0x4);  // 0017FA26 ret 0x04
}

// HashMap_Ctor_3 (0017FED0): a script hash map built: its flag byte, list head and buckets (0x17E110)
void HashMap_Ctor_3(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017FED0 push 0xFFFFFFFF
    Push(c, 0x36F82Bu);  // 0017FED2 push 0x36F82B
    c.eax = R32(c.fs_base);  // 0017FED7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017FEDD push eax
    W32(c.fs_base, c.esp);  // 0017FEDE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017FEE5 push ecx
    c.eax = R32(c.esp + 0x14u);  // 0017FEE6 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0017FEEA push esi
    c.esi = c.ecx;  // 0017FEEB mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0017FEED mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0017FEEF push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 0017FEF0 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 0017FEF2 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0017FEF5 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 0017FEF7 mov [esp+0x08], esi
    CallAt(c, 0x0017BC80, 0x0017FF00);  // 0017FEFB call 0x0017BC80
    W32(c.edi + 0x4u, c.eax);  // 0017FF00 mov [edi+0x04], eax
    c.eax = 0u;  // 0017FF03 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0017FF05 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 0017FF08 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0017FF0B mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0017FF0F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0017FF13 push eax
    Push(c, 0x9u);  // 0017FF14 push 0x09
    c.ecx = c.esi + 0x10u;  // 0017FF16 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 0017FF19 mov [esp+0x24], edx
    CallAt(c, 0x0017E110, 0x0017FF22);  // 0017FF1D call 0x0017E110
    c.ecx = R32(c.esp + 0xCu);  // 0017FF22 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 0017FF26 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 0017FF2B mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 0017FF2E mov [esi+0x24], eax
    c.edi = Pop(c);  // 0017FF31 pop edi
    c.eax = c.esi;  // 0017FF32 mov eax, esi
    c.esi = Pop(c);  // 0017FF34 pop esi
    W32(c.fs_base, c.ecx);  // 0017FF35 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017FF3C add esp, 0x10
    return Ret(c, 0x8);  // 0017FF3F ret 0x08
}

}  // namespace
}  // namespace
DECOMP_FUNC(0017A490) { decomp::AeThreadFunctor5_ent_ent_i_str_b_Ctor(ctx); }
DECOMP_FUNC(0017A510) { decomp::AeThreadFunctor5_ent_ent_i_str_b_Invoke(ctx); }
DECOMP_FUNC(0017AE10) { decomp::Scr_StartThread_ent_f_f_b(ctx); }
DECOMP_FUNC(0017B410) { decomp::Scr_StartThread_ent_RespawnerAttributes(ctx); }
DECOMP_FUNC(0017B5C0) { decomp::Scr_StartThread_ent_vec_b_3(ctx); }
DECOMP_FUNC(0017C100) { decomp::ScriptKeyTable_SetArrayBytes(ctx); }
DECOMP_FUNC(0017C200) { decomp::ScriptKeyTable_SetArray_2(ctx); }
DECOMP_FUNC(0017C330) { decomp::ScriptKeyTable_SetArray_3(ctx); }
DECOMP_FUNC(0017C460) { decomp::ScriptKeyTable_SetArray_4(ctx); }
DECOMP_FUNC(0017C590) { decomp::ScriptKeyTable_SetNewArray(ctx); }
DECOMP_FUNC(0017C8D0) { decomp::AeThreadFunctor4_ent_ent_arrf_i_Dtor(ctx); }
DECOMP_FUNC(0017C940) { decomp::AeThreadFunctor9_ent_ent_arrent_f_f_hash_hash_i_arr_Dtor(ctx); }
DECOMP_FUNC(0017C9C0) { decomp::AeThreadFunctor4_ent_ent_ent_arrent_Dtor(ctx); }
DECOMP_FUNC(0017E3E0) { decomp::HashMap_Ctor(ctx); }
DECOMP_FUNC(0017EB20) { decomp::HashMap_CopyCtor(ctx); }
DECOMP_FUNC(0017EB90) { decomp::HashMap_CopyCtor_2(ctx); }
DECOMP_FUNC(0017F9C0) { decomp::HashMap_CopyCtor_3(ctx); }
DECOMP_FUNC(0017FED0) { decomp::HashMap_Ctor_3(ctx); }

// ---- a3 round 3 ----
// Agent 3, round 3: game functions of 0x1E0000 and above: script thread starters and callers, script key tables and their containers, entity wait lists.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r3.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// ScriptKeyTable_GetStruct28 (001E4A20): the 28-byte struct of a script key table under a key: found, or added with the default value (0x922EB4, 0x922EB8 floats) and an empty string
void ScriptKeyTable_GetStruct28(X86Context& c) {
    c.eax = R32(c.fs_base);  // 001E4A20 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 001E4A26 push 0xFFFFFFFF
    Push(c, 0x3721D8u);  // 001E4A28 push 0x3721D8
    Push(c, c.eax);  // 001E4A2D push eax
    W32(c.fs_base, c.esp);  // 001E4A2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 001E4A35 sub esp, 0x28
    Push(c, c.esi);  // 001E4A38 push esi
    Push(c, c.edi);  // 001E4A39 push edi
    c.edi = R32(c.esp + 0x40u);  // 001E4A3A mov edi, [esp+0x40]
    Push(c, c.edi);  // 001E4A3E push edi
    c.esi = c.ecx;  // 001E4A3F mov esi, ecx
    CallAt(c, 0x0011DB70, 0x001E4A46);  // 001E4A41 call 0x0011DB70
    if (c.eax == 0) {  // 001E4A48 jnz 0x001E4AC7
        LoadSS(c, 0, R32(0x922EB8u));  // 001E4A4A movss xmm0, dword ptr [0x00922EB8]
        c.eax = R32(0x922EB4u);  // 001E4A52 mov eax, [0x00922EB4]
        Push(c, 0x0u);  // 001E4A57 push 0x00
        c.ecx = c.esp + 0x2Cu;  // 001E4A59 lea ecx, [esp+0x2C]
        W32(c.esp + 0xCu, c.eax);  // 001E4A5D mov [esp+0x0C], eax
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 001E4A61 movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 001E4A67 movss [esp+0x14], xmm0
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 001E4A6D movss [esp+0x18], xmm0
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 001E4A73 movss [esp+0x1C], xmm0
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 001E4A79 movss [esp+0x20], xmm0
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 001E4A7F movss [esp+0x24], xmm0
        CallAt(c, 0x0011D5D0, 0x001E4A8A);  // 001E4A85 call 0x0011D5D0
        c.ecx = c.esp + 0x8u;  // 001E4A8A lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 001E4A8E push ecx
        Push(c, c.edi);  // 001E4A8F push edi
        c.ecx = c.esi;  // 001E4A90 mov ecx, esi
        W32(c.esp + 0x40u, 0x0u);  // 001E4A92 mov dword ptr [esp+0x40], 0x00
        CallAt(c, 0x001E49B0, 0x001E4A9F);  // 001E4A9A call 0x001E49B0
        c.ecx = c.esp + 0x28u;  // 001E4A9F lea ecx, [esp+0x28]
        c.esi = c.eax;  // 001E4AA3 mov esi, eax
        W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 001E4AA5 mov dword ptr [esp+0x38], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x001E4AB2);  // 001E4AAD call 0x0011D640
        c.eax = R32(c.esi);  // 001E4AB2 mov eax, [esi]
        c.edi = Pop(c);  // 001E4AB4 pop edi
        c.esi = Pop(c);  // 001E4AB5 pop esi
        c.ecx = R32(c.esp + 0x28u);  // 001E4AB6 mov ecx, [esp+0x28]
        W32(c.fs_base, c.ecx);  // 001E4ABA mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x34u;  // 001E4AC1 add esp, 0x34
        return Ret(c, 0x4);  // 001E4AC4 ret 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 001E4AC7 mov ecx, [esp+0x30]
    c.eax = R32(c.eax);  // 001E4ACB mov eax, [eax]
    c.edi = Pop(c);  // 001E4ACD pop edi
    c.esi = Pop(c);  // 001E4ACE pop esi
    W32(c.fs_base, c.ecx);  // 001E4ACF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 001E4AD6 add esp, 0x34
    return Ret(c, 0x4);  // 001E4AD9 ret 0x04
}

// Scr_StartThread_ent_ent_str_ent_ent_4 (001E4AE0): starts a script thread (0x92216C) with a new functor (entity, entity, string, entity, entity), or none when the allocator (0x922928) fails
void Scr_StartThread_ent_ent_str_ent_ent_4(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 001E4AE0 push 0xFFFFFFFF
    Push(c, 0x3721FBu);  // 001E4AE2 push 0x3721FB
    c.eax = R32(c.fs_base);  // 001E4AE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E4AED push eax
    W32(c.fs_base, c.esp);  // 001E4AEE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001E4AF5 push ecx
    Push(c, 0x1Cu);  // 001E4AF6 push 0x1C
    CallAt(c, R32(0x922928u), 0x001E4AFE);  // 001E4AF8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001E4AFE add esp, 0x04
    W32(c.esp, c.eax);  // 001E4B01 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 001E4B06 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 001E4B0E jz 0x001E4B37
        c.ecx = R32(c.esp + 0x38u);  // 001E4B10 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x34u);  // 001E4B14 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 001E4B18 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 001E4B19 mov ecx, [esp+0x34]
        Push(c, c.edx);  // 001E4B1D push edx
        c.edx = R32(c.esp + 0x34u);  // 001E4B1E mov edx, [esp+0x34]
        Push(c, c.ecx);  // 001E4B22 push ecx
        Push(c, c.edx);  // 001E4B23 push edx
        c.edx = R32(c.esp + 0x34u);  // 001E4B24 mov edx, [esp+0x34]
        c.ecx = c.esp + 0x38u;  // 001E4B28 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 001E4B2C push ecx
        Push(c, c.edx);  // 001E4B2D push edx
        c.ecx = c.eax;  // 001E4B2E mov ecx, eax
        CallAt(c, 0x001E3DF0, 0x001E4B35);  // 001E4B30 call 0x001E3DF0
        goto loc_001E4B39;  // 001E4B35 jmp 0x001E4B39
    }
    c.eax = 0u;  // 001E4B37 xor eax, eax
loc_001E4B39:
    c.ecx = R32(c.esp + 0x14u);  // 001E4B39 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 001E4B3D mov edx, [esp+0x28]
    Push(c, c.ecx);  // 001E4B41 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 001E4B42 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 001E4B46 push eax
    c.eax = R32(c.esp + 0x28u);  // 001E4B47 mov eax, [esp+0x28]
    Push(c, c.edx);  // 001E4B4B push edx
    c.edx = R32(c.esp + 0x24u);  // 001E4B4C mov edx, [esp+0x24]
    Push(c, c.eax);  // 001E4B50 push eax
    Push(c, c.ecx);  // 001E4B51 push ecx
    Push(c, c.edx);  // 001E4B52 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 001E4B53 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x001E4B61);  // 001E4B5B call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 001E4B61 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 001E4B65 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 001E4B6C add esp, 0x28
    return Ret(c);  // 001E4B6F ret
}

// Scr_StartThread_ent_i_pathnode_str_3 (001E4B70): starts a script thread (0x92216C) with a new functor (entity, int, path node, string), or none when the allocator fails
void Scr_StartThread_ent_i_pathnode_str_3(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 001E4B70 push 0xFFFFFFFF
    Push(c, 0x3721FBu);  // 001E4B72 push 0x3721FB
    c.eax = R32(c.fs_base);  // 001E4B77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E4B7D push eax
    W32(c.fs_base, c.esp);  // 001E4B7E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001E4B85 push ecx
    Push(c, 0x18u);  // 001E4B86 push 0x18
    CallAt(c, R32(0x922928u), 0x001E4B8E);  // 001E4B88 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001E4B8E add esp, 0x04
    W32(c.esp, c.eax);  // 001E4B91 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 001E4B96 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 001E4B9E jz 0x001E4BC2
        c.ecx = R32(c.esp + 0x34u);  // 001E4BA0 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 001E4BA4 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 001E4BA8 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 001E4BA9 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 001E4BAD push edx
        Push(c, c.ecx);  // 001E4BAE push ecx
        c.ecx = R32(c.esp + 0x30u);  // 001E4BAF mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 001E4BB3 lea edx, [esp+0x34]
        Push(c, c.edx);  // 001E4BB7 push edx
        Push(c, c.ecx);  // 001E4BB8 push ecx
        c.ecx = c.eax;  // 001E4BB9 mov ecx, eax
        CallAt(c, 0x001E3EC0, 0x001E4BC0);  // 001E4BBB call 0x001E3EC0
        goto loc_001E4BC4;  // 001E4BC0 jmp 0x001E4BC4
    }
    c.eax = 0u;  // 001E4BC2 xor eax, eax
loc_001E4BC4:
    c.edx = R32(c.esp + 0x14u);  // 001E4BC4 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 001E4BC8 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 001E4BCC push edx
    c.edx = R32(c.esp + 0x20u);  // 001E4BCD mov edx, [esp+0x20]
    Push(c, c.eax);  // 001E4BD1 push eax
    c.eax = R32(c.esp + 0x30u);  // 001E4BD2 mov eax, [esp+0x30]
    Push(c, c.eax);  // 001E4BD6 push eax
    c.eax = R32(c.esp + 0x24u);  // 001E4BD7 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 001E4BDB push ecx
    Push(c, c.edx);  // 001E4BDC push edx
    Push(c, c.eax);  // 001E4BDD push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 001E4BDE mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x001E4BEC);  // 001E4BE6 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 001E4BEC mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 001E4BF0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 001E4BF7 add esp, 0x28
    return Ret(c);  // 001E4BFA ret
}

// Scr_CallThread_ent_hash_i_str_i_ent (001E4D00): calls a script thread (0x922168) with a new functor (entity, hash, int, string, int, entity) and waits a frame when the thread is still running (0x92218C)
void Scr_CallThread_ent_hash_i_str_i_ent(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 001E4D00 push 0xFFFFFFFF
    Push(c, 0x3721FBu);  // 001E4D02 push 0x3721FB
    c.eax = R32(c.fs_base);  // 001E4D07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E4D0D push eax
    W32(c.fs_base, c.esp);  // 001E4D0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001E4D15 push ecx
    Push(c, 0x20u);  // 001E4D16 push 0x20
    CallAt(c, R32(0x922928u), 0x001E4D1E);  // 001E4D18 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001E4D1E add esp, 0x04
    W32(c.esp, c.eax);  // 001E4D21 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 001E4D26 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 001E4D2E jz 0x001E4D5C
        c.ecx = R32(c.esp + 0x3Cu);  // 001E4D30 mov ecx, [esp+0x3C]
        c.edx = R32(c.esp + 0x38u);  // 001E4D34 mov edx, [esp+0x38]
        Push(c, c.ecx);  // 001E4D38 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 001E4D39 mov ecx, [esp+0x38]
        Push(c, c.edx);  // 001E4D3D push edx
        c.edx = R32(c.esp + 0x38u);  // 001E4D3E mov edx, [esp+0x38]
        Push(c, c.ecx);  // 001E4D42 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 001E4D43 mov ecx, [esp+0x38]
        Push(c, c.edx);  // 001E4D47 push edx
        Push(c, c.ecx);  // 001E4D48 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 001E4D49 mov ecx, [esp+0x38]
        c.edx = c.esp + 0x3Cu;  // 001E4D4D lea edx, [esp+0x3C]
        Push(c, c.edx);  // 001E4D51 push edx
        Push(c, c.ecx);  // 001E4D52 push ecx
        c.ecx = c.eax;  // 001E4D53 mov ecx, eax
        CallAt(c, 0x001E3FB0, 0x001E4D5A);  // 001E4D55 call 0x001E3FB0
        goto loc_001E4D5E;  // 001E4D5A jmp 0x001E4D5E
    }
    c.eax = 0u;  // 001E4D5C xor eax, eax
loc_001E4D5E:
    c.edx = R32(c.esp + 0x14u);  // 001E4D5E mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 001E4D62 mov ecx, [esp+0x20]
    Push(c, c.esi);  // 001E4D66 push esi
    Push(c, c.edx);  // 001E4D67 push edx
    c.edx = R32(c.esp + 0x24u);  // 001E4D68 mov edx, [esp+0x24]
    Push(c, c.eax);  // 001E4D6C push eax
    c.eax = R32(c.esp + 0x34u);  // 001E4D6D mov eax, [esp+0x34]
    Push(c, c.eax);  // 001E4D71 push eax
    c.eax = R32(c.esp + 0x28u);  // 001E4D72 mov eax, [esp+0x28]
    Push(c, c.ecx);  // 001E4D76 push ecx
    Push(c, c.edx);  // 001E4D77 push edx
    Push(c, c.eax);  // 001E4D78 push eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 001E4D79 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, R32(0x922168u), 0x001E4D87);  // 001E4D81 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001E4D87 add esp, 0x18
    c.esi = c.eax;  // 001E4D8A mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x001E4D92);  // 001E4D8C call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 001E4D94 jz 0x001E4DA0
        Push(c, 0x0u);  // 001E4D96 push 0x00
        CallAt(c, 0x0011E540, 0x001E4D9D);  // 001E4D98 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 001E4D9D add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 001E4DA0 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 001E4DA4 mov eax, esi
    c.esi = Pop(c);  // 001E4DA6 pop esi
    W32(c.fs_base, c.ecx);  // 001E4DA7 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001E4DAE add esp, 0x10
    return Ret(c);  // 001E4DB1 ret
}

// Scr_CallThread_ent_vec_f_str_i_ent_i (001E4E40): calls a script thread with a new functor (entity, vector, float, string, int, entity, int) and waits a frame when it is still running
void Scr_CallThread_ent_vec_f_str_i_ent_i(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 001E4E40 push 0xFFFFFFFF
    Push(c, 0x3721FBu);  // 001E4E42 push 0x3721FB
    c.eax = R32(c.fs_base);  // 001E4E47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E4E4D push eax
    W32(c.fs_base, c.esp);  // 001E4E4E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001E4E55 push ecx
    Push(c, 0x2Cu);  // 001E4E56 push 0x2C
    CallAt(c, R32(0x922928u), 0x001E4E5E);  // 001E4E58 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001E4E5E add esp, 0x04
    W32(c.esp, c.eax);  // 001E4E61 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 001E4E66 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 001E4E6E jz 0x001E4EA1
        c.ecx = R32(c.esp + 0x40u);  // 001E4E70 mov ecx, [esp+0x40]
        c.edx = R32(c.esp + 0x3Cu);  // 001E4E74 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 001E4E78 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 001E4E79 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 001E4E7D push edx
        c.edx = R32(c.esp + 0x3Cu);  // 001E4E7E mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 001E4E82 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 001E4E83 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 001E4E87 push edx
        c.edx = R32(c.esp + 0x3Cu);  // 001E4E88 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 001E4E8C push ecx
        Push(c, c.edx);  // 001E4E8D push edx
        c.edx = R32(c.esp + 0x3Cu);  // 001E4E8E mov edx, [esp+0x3C]
        c.ecx = c.esp + 0x40u;  // 001E4E92 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 001E4E96 push ecx
        Push(c, c.edx);  // 001E4E97 push edx
        c.ecx = c.eax;  // 001E4E98 mov ecx, eax
        CallAt(c, 0x00564FA0, 0x001E4E9F);  // 001E4E9A call 0x00564FA0
        goto loc_001E4EA3;  // 001E4E9F jmp 0x001E4EA3
    }
    c.eax = 0u;  // 001E4EA1 xor eax, eax
loc_001E4EA3:
    c.ecx = R32(c.esp + 0x14u);  // 001E4EA3 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 001E4EA7 mov edx, [esp+0x28]
    Push(c, c.esi);  // 001E4EAB push esi
    Push(c, c.ecx);  // 001E4EAC push ecx
    c.ecx = R32(c.esp + 0x24u);  // 001E4EAD mov ecx, [esp+0x24]
    Push(c, c.eax);  // 001E4EB1 push eax
    c.eax = R32(c.esp + 0x2Cu);  // 001E4EB2 mov eax, [esp+0x2C]
    Push(c, c.edx);  // 001E4EB6 push edx
    c.edx = R32(c.esp + 0x28u);  // 001E4EB7 mov edx, [esp+0x28]
    Push(c, c.eax);  // 001E4EBB push eax
    Push(c, c.ecx);  // 001E4EBC push ecx
    Push(c, c.edx);  // 001E4EBD push edx
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 001E4EBE mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, R32(0x922168u), 0x001E4ECC);  // 001E4EC6 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001E4ECC add esp, 0x18
    c.esi = c.eax;  // 001E4ECF mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x001E4ED7);  // 001E4ED1 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 001E4ED9 jz 0x001E4EE5
        Push(c, 0x0u);  // 001E4EDB push 0x00
        CallAt(c, 0x0011E540, 0x001E4EE2);  // 001E4EDD call 0x0011E540
        c.esp = c.esp + 0x4u;  // 001E4EE2 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 001E4EE5 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 001E4EE9 mov eax, esi
    c.esi = Pop(c);  // 001E4EEB pop esi
    W32(c.fs_base, c.ecx);  // 001E4EEC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001E4EF3 add esp, 0x10
    return Ret(c);  // 001E4EF6 ret
}

// Scr_CallThread_ent_anim_str_f_hash_str_f_b (001E5100): calls a script thread with a new functor (entity, anim, string, float, hash, string, float, bool) and waits a frame when it is still running
void Scr_CallThread_ent_anim_str_f_hash_str_f_b(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 001E5100 push 0xFFFFFFFF
    Push(c, 0x3721FBu);  // 001E5102 push 0x3721FB
    c.eax = R32(c.fs_base);  // 001E5107 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E510D push eax
    W32(c.fs_base, c.esp);  // 001E510E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001E5115 push ecx
    Push(c, 0x28u);  // 001E5116 push 0x28
    CallAt(c, R32(0x922928u), 0x001E511E);  // 001E5118 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001E511E add esp, 0x04
    W32(c.esp, c.eax);  // 001E5121 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 001E5126 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 001E512E jz 0x001E5166
        c.ecx = R32(c.esp + 0x44u);  // 001E5130 mov ecx, [esp+0x44]
        c.edx = R32(c.esp + 0x40u);  // 001E5134 mov edx, [esp+0x40]
        Push(c, c.ecx);  // 001E5138 push ecx
        c.ecx = R32(c.esp + 0x40u);  // 001E5139 mov ecx, [esp+0x40]
        Push(c, c.edx);  // 001E513D push edx
        c.edx = R32(c.esp + 0x40u);  // 001E513E mov edx, [esp+0x40]
        Push(c, c.ecx);  // 001E5142 push ecx
        c.ecx = R32(c.esp + 0x40u);  // 001E5143 mov ecx, [esp+0x40]
        Push(c, c.edx);  // 001E5147 push edx
        c.edx = R32(c.esp + 0x40u);  // 001E5148 mov edx, [esp+0x40]
        Push(c, c.ecx);  // 001E514C push ecx
        c.ecx = R32(c.esp + 0x40u);  // 001E514D mov ecx, [esp+0x40]
        Push(c, c.edx);  // 001E5151 push edx
        Push(c, c.ecx);  // 001E5152 push ecx
        c.ecx = R32(c.esp + 0x40u);  // 001E5153 mov ecx, [esp+0x40]
        c.edx = c.esp + 0x44u;  // 001E5157 lea edx, [esp+0x44]
        Push(c, c.edx);  // 001E515B push edx
        Push(c, c.ecx);  // 001E515C push ecx
        c.ecx = c.eax;  // 001E515D mov ecx, eax
        CallAt(c, 0x001E4150, 0x001E5164);  // 001E515F call 0x001E4150
        goto loc_001E5168;  // 001E5164 jmp 0x001E5168
    }
    c.eax = 0u;  // 001E5166 xor eax, eax
loc_001E5168:
    c.edx = R32(c.esp + 0x14u);  // 001E5168 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 001E516C mov ecx, [esp+0x20]
    Push(c, c.esi);  // 001E5170 push esi
    Push(c, c.edx);  // 001E5171 push edx
    c.edx = R32(c.esp + 0x24u);  // 001E5172 mov edx, [esp+0x24]
    Push(c, c.eax);  // 001E5176 push eax
    c.eax = R32(c.esp + 0x34u);  // 001E5177 mov eax, [esp+0x34]
    Push(c, c.eax);  // 001E517B push eax
    c.eax = R32(c.esp + 0x28u);  // 001E517C mov eax, [esp+0x28]
    Push(c, c.ecx);  // 001E5180 push ecx
    Push(c, c.edx);  // 001E5181 push edx
    Push(c, c.eax);  // 001E5182 push eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 001E5183 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, R32(0x922168u), 0x001E5191);  // 001E518B call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001E5191 add esp, 0x18
    c.esi = c.eax;  // 001E5194 mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x001E519C);  // 001E5196 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 001E519E jz 0x001E51AA
        Push(c, 0x0u);  // 001E51A0 push 0x00
        CallAt(c, 0x0011E540, 0x001E51A7);  // 001E51A2 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 001E51A7 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 001E51AA mov ecx, [esp+0x08]
    c.eax = c.esi;  // 001E51AE mov eax, esi
    c.esi = Pop(c);  // 001E51B0 pop esi
    W32(c.fs_base, c.ecx);  // 001E51B1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001E51B8 add esp, 0x10
    return Ret(c);  // 001E51BB ret
}

// Scr_CallThread_ent_str_hash_hash_3 (001E51C0): calls a script thread with a new functor (entity, string, hash, hash) and waits a frame when it is still running
void Scr_CallThread_ent_str_hash_hash_3(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 001E51C0 push 0xFFFFFFFF
    Push(c, 0x3721FBu);  // 001E51C2 push 0x3721FB
    c.eax = R32(c.fs_base);  // 001E51C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E51CD push eax
    W32(c.fs_base, c.esp);  // 001E51CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001E51D5 push ecx
    Push(c, 0x18u);  // 001E51D6 push 0x18
    CallAt(c, R32(0x922928u), 0x001E51DE);  // 001E51D8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001E51DE add esp, 0x04
    W32(c.esp, c.eax);  // 001E51E1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 001E51E6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 001E51EE jz 0x001E5212
        c.ecx = R32(c.esp + 0x34u);  // 001E51F0 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 001E51F4 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 001E51F8 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 001E51F9 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 001E51FD push edx
        Push(c, c.ecx);  // 001E51FE push ecx
        c.ecx = R32(c.esp + 0x30u);  // 001E51FF mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 001E5203 lea edx, [esp+0x34]
        Push(c, c.edx);  // 001E5207 push edx
        Push(c, c.ecx);  // 001E5208 push ecx
        c.ecx = c.eax;  // 001E5209 mov ecx, eax
        CallAt(c, 0x001E4280, 0x001E5210);  // 001E520B call 0x001E4280
        goto loc_001E5214;  // 001E5210 jmp 0x001E5214
    }
    c.eax = 0u;  // 001E5212 xor eax, eax
loc_001E5214:
    c.edx = R32(c.esp + 0x14u);  // 001E5214 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 001E5218 mov ecx, [esp+0x20]
    Push(c, c.esi);  // 001E521C push esi
    Push(c, c.edx);  // 001E521D push edx
    c.edx = R32(c.esp + 0x24u);  // 001E521E mov edx, [esp+0x24]
    Push(c, c.eax);  // 001E5222 push eax
    c.eax = R32(c.esp + 0x34u);  // 001E5223 mov eax, [esp+0x34]
    Push(c, c.eax);  // 001E5227 push eax
    c.eax = R32(c.esp + 0x28u);  // 001E5228 mov eax, [esp+0x28]
    Push(c, c.ecx);  // 001E522C push ecx
    Push(c, c.edx);  // 001E522D push edx
    Push(c, c.eax);  // 001E522E push eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 001E522F mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, R32(0x922168u), 0x001E523D);  // 001E5237 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001E523D add esp, 0x18
    c.esi = c.eax;  // 001E5240 mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x001E5248);  // 001E5242 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 001E524A jz 0x001E5256
        Push(c, 0x0u);  // 001E524C push 0x00
        CallAt(c, 0x0011E540, 0x001E5253);  // 001E524E call 0x0011E540
        c.esp = c.esp + 0x4u;  // 001E5253 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 001E5256 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 001E525A mov eax, esi
    c.esi = Pop(c);  // 001E525C pop esi
    W32(c.fs_base, c.ecx);  // 001E525D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001E5264 add esp, 0x10
    return Ret(c);  // 001E5267 ret
}

// Scr_CallThread_ent_anim_anim_anim_anim_anim_anim (001E53E0): calls a script thread with a new functor (entity and six anims, vtable 0x825C44) and waits a frame when it is still running
void Scr_CallThread_ent_anim_anim_anim_anim_anim_anim(X86Context& c) {
    Push(c, 0x24u);  // 001E53E0 push 0x24
    CallAt(c, R32(0x922928u), 0x001E53E8);  // 001E53E2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 001E53E8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 001E53EC add esp, 0x04
    if (c.eax != 0) {  // 001E53F1 jz 0x001E543B
        c.edx = R32(c.esp + 0x14u);  // 001E53F3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 001E53F7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 001E53FA mov edx, [esp+0x1C]
        W32(c.eax, 0x825C44u);  // 001E53FE mov dword ptr [eax], 0x825C44
        W32(c.eax + 0x8u, c.ecx);  // 001E5404 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 001E5407 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 001E5409 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 001E540C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 001E5410 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 001E5412 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 001E5415 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 001E5419 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 001E541B mov [eax+0x14], edx
        c.edx = R32(c.esp + 0x28u);  // 001E541E mov edx, [esp+0x28]
        c.edx = R32(c.edx);  // 001E5422 mov edx, [edx]
        W32(c.eax + 0x18u, c.edx);  // 001E5424 mov [eax+0x18], edx
        c.edx = R32(c.esp + 0x2Cu);  // 001E5427 mov edx, [esp+0x2C]
        c.edx = R32(c.edx);  // 001E542B mov edx, [edx]
        W32(c.eax + 0x1Cu, c.edx);  // 001E542D mov [eax+0x1C], edx
        c.edx = R32(c.esp + 0x30u);  // 001E5430 mov edx, [esp+0x30]
        c.edx = R32(c.edx);  // 001E5434 mov edx, [edx]
        W32(c.eax + 0x20u, c.edx);  // 001E5436 mov [eax+0x20], edx
        goto loc_001E543D;  // 001E5439 jmp 0x001E543D
    }
    c.eax = 0u;  // 001E543B xor eax, eax
loc_001E543D:
    c.edx = R32(c.esp + 0x4u);  // 001E543D mov edx, [esp+0x04]
    Push(c, c.esi);  // 001E5441 push esi
    Push(c, c.edx);  // 001E5442 push edx
    c.edx = R32(c.esp + 0x10u);  // 001E5443 mov edx, [esp+0x10]
    Push(c, c.eax);  // 001E5447 push eax
    c.eax = R32(c.esp + 0x1Cu);  // 001E5448 mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 001E544C push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 001E544D mov ecx, [esp+0x1C]
    Push(c, c.eax);  // 001E5451 push eax
    Push(c, c.ecx);  // 001E5452 push ecx
    Push(c, c.edx);  // 001E5453 push edx
    CallAt(c, R32(0x922168u), 0x001E545A);  // 001E5454 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001E545A add esp, 0x18
    c.esi = c.eax;  // 001E545D mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x001E5465);  // 001E545F call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 001E5467 jz 0x001E5473
        Push(c, 0x0u);  // 001E5469 push 0x00
        CallAt(c, 0x0011E540, 0x001E5470);  // 001E546B call 0x0011E540
        c.esp = c.esp + 0x4u;  // 001E5470 add esp, 0x04
    }
    c.eax = c.esi;  // 001E5473 mov eax, esi
    c.esi = Pop(c);  // 001E5475 pop esi
    return Ret(c);  // 001E5476 ret
}

// Scr_CallThread_vt00825c50 (001E5480): calls a script thread with a new functor (vtable 0x825C50) and waits a frame when it is still running
void Scr_CallThread_vt00825c50(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 001E5480 push 0xFFFFFFFF
    Push(c, 0x3721FBu);  // 001E5482 push 0x3721FB
    c.eax = R32(c.fs_base);  // 001E5487 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E548D push eax
    W32(c.fs_base, c.esp);  // 001E548E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001E5495 push ecx
    Push(c, 0x1Cu);  // 001E5496 push 0x1C
    CallAt(c, R32(0x922928u), 0x001E549E);  // 001E5498 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001E549E add esp, 0x04
    W32(c.esp, c.eax);  // 001E54A1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 001E54A6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 001E54AE jz 0x001E54D7
        c.ecx = R32(c.esp + 0x38u);  // 001E54B0 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x34u);  // 001E54B4 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 001E54B8 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 001E54B9 mov ecx, [esp+0x34]
        Push(c, c.edx);  // 001E54BD push edx
        c.edx = R32(c.esp + 0x34u);  // 001E54BE mov edx, [esp+0x34]
        Push(c, c.ecx);  // 001E54C2 push ecx
        Push(c, c.edx);  // 001E54C3 push edx
        c.edx = R32(c.esp + 0x34u);  // 001E54C4 mov edx, [esp+0x34]
        c.ecx = c.esp + 0x38u;  // 001E54C8 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 001E54CC push ecx
        Push(c, c.edx);  // 001E54CD push edx
        c.ecx = c.eax;  // 001E54CE mov ecx, eax
        CallAt(c, 0x001E4430, 0x001E54D5);  // 001E54D0 call 0x001E4430
        goto loc_001E54D9;  // 001E54D5 jmp 0x001E54D9
    }
    c.eax = 0u;  // 001E54D7 xor eax, eax
loc_001E54D9:
    c.ecx = R32(c.esp + 0x14u);  // 001E54D9 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 001E54DD mov edx, [esp+0x28]
    Push(c, c.esi);  // 001E54E1 push esi
    Push(c, c.ecx);  // 001E54E2 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 001E54E3 mov ecx, [esp+0x24]
    Push(c, c.eax);  // 001E54E7 push eax
    c.eax = R32(c.esp + 0x2Cu);  // 001E54E8 mov eax, [esp+0x2C]
    Push(c, c.edx);  // 001E54EC push edx
    c.edx = R32(c.esp + 0x28u);  // 001E54ED mov edx, [esp+0x28]
    Push(c, c.eax);  // 001E54F1 push eax
    Push(c, c.ecx);  // 001E54F2 push ecx
    Push(c, c.edx);  // 001E54F3 push edx
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 001E54F4 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, R32(0x922168u), 0x001E5502);  // 001E54FC call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001E5502 add esp, 0x18
    c.esi = c.eax;  // 001E5505 mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x001E550D);  // 001E5507 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 001E550F jz 0x001E551B
        Push(c, 0x0u);  // 001E5511 push 0x00
        CallAt(c, 0x0011E540, 0x001E5518);  // 001E5513 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 001E5518 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 001E551B mov ecx, [esp+0x08]
    c.eax = c.esi;  // 001E551F mov eax, esi
    c.esi = Pop(c);  // 001E5521 pop esi
    W32(c.fs_base, c.ecx);  // 001E5522 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001E5529 add esp, 0x10
    return Ret(c);  // 001E552C ret
}

// Scr_CallThread_ent_f_hash_hash_hash_i_2 (001E5530): calls a script thread with a new functor (entity, float, three hashes, int; vtable 0x825C5C) and waits a frame when it is still running
void Scr_CallThread_ent_f_hash_hash_hash_i_2(X86Context& c) {
    Push(c, 0x20u);  // 001E5530 push 0x20
    CallAt(c, R32(0x922928u), 0x001E5538);  // 001E5532 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 001E5538 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 001E553C add esp, 0x04
    if (c.eax != 0) {  // 001E5541 jz 0x001E5582
        c.edx = R32(c.esp + 0x14u);  // 001E5543 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 001E5547 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 001E554A mov edx, [esp+0x1C]
        W32(c.eax, 0x825C5Cu);  // 001E554E mov dword ptr [eax], 0x825C5C
        W32(c.eax + 0x8u, c.ecx);  // 001E5554 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 001E5557 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 001E5559 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 001E555C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 001E5560 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 001E5562 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 001E5565 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 001E5569 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 001E556B mov [eax+0x14], edx
        c.edx = R32(c.esp + 0x28u);  // 001E556E mov edx, [esp+0x28]
        c.edx = R32(c.edx);  // 001E5572 mov edx, [edx]
        W32(c.eax + 0x18u, c.edx);  // 001E5574 mov [eax+0x18], edx
        c.edx = R32(c.esp + 0x2Cu);  // 001E5577 mov edx, [esp+0x2C]
        c.edx = R32(c.edx);  // 001E557B mov edx, [edx]
        W32(c.eax + 0x1Cu, c.edx);  // 001E557D mov [eax+0x1C], edx
        goto loc_001E5584;  // 001E5580 jmp 0x001E5584
    }
    c.eax = 0u;  // 001E5582 xor eax, eax
loc_001E5584:
    c.edx = R32(c.esp + 0x4u);  // 001E5584 mov edx, [esp+0x04]
    Push(c, c.esi);  // 001E5588 push esi
    Push(c, c.edx);  // 001E5589 push edx
    c.edx = R32(c.esp + 0x10u);  // 001E558A mov edx, [esp+0x10]
    Push(c, c.eax);  // 001E558E push eax
    c.eax = R32(c.esp + 0x1Cu);  // 001E558F mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 001E5593 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 001E5594 mov ecx, [esp+0x1C]
    Push(c, c.eax);  // 001E5598 push eax
    Push(c, c.ecx);  // 001E5599 push ecx
    Push(c, c.edx);  // 001E559A push edx
    CallAt(c, R32(0x922168u), 0x001E55A1);  // 001E559B call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001E55A1 add esp, 0x18
    c.esi = c.eax;  // 001E55A4 mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x001E55AC);  // 001E55A6 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 001E55AE jz 0x001E55BA
        Push(c, 0x0u);  // 001E55B0 push 0x00
        CallAt(c, 0x0011E540, 0x001E55B7);  // 001E55B2 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 001E55B7 add esp, 0x04
    }
    c.eax = c.esi;  // 001E55BA mov eax, esi
    c.esi = Pop(c);  // 001E55BC pop esi
    return Ret(c);  // 001E55BD ret
}

// std_list_BuyNodeKeyArray_4 (001E63D0): allocates a list node (Scr_Alloc 0x18) holding the next and previous links, a key and a copy of an int array
void std_list_BuyNodeKeyArray_4(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 001E63D0 push ebp
    c.ebp = c.esp;  // 001E63D1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 001E63D3 push 0xFFFFFFFF
    Push(c, 0x372301u);  // 001E63D5 push 0x372301
    c.eax = R32(c.fs_base);  // 001E63DA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E63E0 push eax
    W32(c.fs_base, c.esp);  // 001E63E1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 001E63E8 sub esp, 0x0C
    Push(c, c.ebx);  // 001E63EB push ebx
    Push(c, c.esi);  // 001E63EC push esi
    Push(c, c.edi);  // 001E63ED push edi
    W32(c.ebp - 0x10u, c.esp);  // 001E63EE mov [ebp-0x10], esp
    Push(c, 0x4u);  // 001E63F1 push 0x04
    Push(c, 0x18u);  // 001E63F3 push 0x18
    CallAt(c, 0x002FB3D0, 0x001E63FA);  // 001E63F5 call 0x002FB3D0
    c.esi = c.eax;  // 001E63FA mov esi, eax
    c.edx = 0u;  // 001E63FC xor edx, edx
    c.esp = c.esp + 0x8u;  // 001E63FE add esp, 0x08
    W32(c.ebp - 0x14u, c.esi);  // 001E6401 mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, c.edx);  // 001E6404 mov [ebp-0x04], edx
    W32(c.ebp - 0x18u, c.esi);  // 001E6407 mov [ebp-0x18], esi
    ua = c.esi; ub = c.edx;
    W8(c.ebp - 0x4u, uint8_t(0x1u));  // 001E640C mov byte ptr [ebp-0x04], 0x01
    if (ua != ub) {  // 001E6410 jz 0x001E6439
        c.eax = R32(c.ebp + 0x8u);  // 001E6412 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 001E6415 mov ecx, [ebp+0x0C]
        W32(c.esi, c.eax);  // 001E6418 mov [esi], eax
        c.eax = R32(c.ebp + 0x10u);  // 001E641A mov eax, [ebp+0x10]
        W32(c.esi + 0x4u, c.ecx);  // 001E641D mov [esi+0x04], ecx
        c.ecx = R32(c.eax);  // 001E6420 mov ecx, [eax]
        W32(c.esi + 0x8u, c.ecx);  // 001E6422 mov [esi+0x08], ecx
        c.ecx = c.esi + 0xCu;  // 001E6425 lea ecx, [esi+0x0C]
        c.eax = c.eax + 0x4u;  // 001E6428 add eax, 0x04
        Push(c, c.eax);  // 001E642B push eax
        W32(c.ecx, c.edx);  // 001E642C mov [ecx], edx
        W32(c.ecx + 0x4u, c.edx);  // 001E642E mov [ecx+0x04], edx
        W32(c.ecx + 0x8u, c.edx);  // 001E6431 mov [ecx+0x08], edx
        CallAt(c, 0x0045C270, 0x001E6439);  // 001E6434 call 0x0045C270
    }
    c.ecx = R32(c.ebp - 0xCu);  // 001E6439 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 001E643C pop edi
    c.eax = c.esi;  // 001E643D mov eax, esi
    c.esi = Pop(c);  // 001E643F pop esi
    W32(c.fs_base, c.ecx);  // 001E6440 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001E6447 pop ebx
    c.esp = c.ebp;  // 001E6448 mov esp, ebp
    c.ebp = Pop(c);  // 001E644A pop ebp
    return Ret(c, 0xC);  // 001E644B ret 0x0C
}

// std_vector_Resize4_7 (001E6760): resizes a vector of words: inserts copies of the value at the end when growing, erases the tail when shrinking
void std_vector_Resize4_7(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.ecx + 0x4u);  // 001E6760 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 001E6765 jnz 0x001E676B
        c.eax = 0u;  // 001E6767 xor eax, eax
        goto loc_001E6773;  // 001E6769 jmp 0x001E6773
    }
    c.eax = R32(c.ecx + 0x8u);  // 001E676B mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 001E676E sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 001E6770 sar eax, 0x02
loc_001E6773:
    Push(c, c.esi);  // 001E6773 push esi
    c.esi = R32(c.esp + 0x8u);  // 001E6774 mov esi, [esp+0x08]
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 001E677A push edi
    if (ua >= ub) goto loc_001E67A3;  // 001E677B jnb 0x001E67A3
    if (c.edx == 0) {  // 001E677F jnz 0x001E6785
        c.eax = 0u;  // 001E6781 xor eax, eax
        goto loc_001E678D;  // 001E6783 jmp 0x001E678D
    }
    c.eax = R32(c.ecx + 0x8u);  // 001E6785 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 001E6788 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 001E678A sar eax, 0x02
loc_001E678D:
    c.edx = R32(c.ecx + 0x8u);  // 001E678D mov edx, [ecx+0x08]
    c.edi = c.esp + 0x10u;  // 001E6790 lea edi, [esp+0x10]
    Push(c, c.edi);  // 001E6794 push edi
    c.esi = c.esi - c.eax;  // 001E6795 sub esi, eax
    Push(c, c.esi);  // 001E6797 push esi
    Push(c, c.edx);  // 001E6798 push edx
    CallAt(c, 0x001E6510, 0x001E679E);  // 001E6799 call 0x001E6510
    c.edi = Pop(c);  // 001E679E pop edi
    c.esi = Pop(c);  // 001E679F pop esi
    return Ret(c, 0x8);  // 001E67A0 ret 0x08
loc_001E67A3:
    if (c.edx == 0) goto loc_001E67C4;  // 001E67A5 jz 0x001E67C4
    c.edi = R32(c.ecx + 0x8u);  // 001E67A7 mov edi, [ecx+0x08]
    c.eax = c.edi;  // 001E67AA mov eax, edi
    c.eax = c.eax - c.edx;  // 001E67AC sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 001E67AE sar eax, 0x02
    if (c.esi >= c.eax) goto loc_001E67C4;  // 001E67B3 jnb 0x001E67C4
    c.eax = c.edx + c.esi * 4;  // 001E67B5 lea eax, [edx+esi*4]
    Push(c, c.edi);  // 001E67B8 push edi
    Push(c, c.eax);  // 001E67B9 push eax
    c.eax = c.esp + 0x14u;  // 001E67BA lea eax, [esp+0x14]
    Push(c, c.eax);  // 001E67BE push eax
    CallAt(c, 0x0017CD50, 0x001E67C4);  // 001E67BF call 0x0017CD50
loc_001E67C4:
    c.edi = Pop(c);  // 001E67C4 pop edi
    c.esi = Pop(c);  // 001E67C5 pop esi
    return Ret(c, 0x8);  // 001E67C6 ret 0x08
}

// std_list_InsertRange_6 (001E67D0): inserts copies of the nodes of the range [first, last) before a node of a list, counting them
void std_list_InsertRange_6(X86Context& c) {
    Push(c, c.ebp);  // 001E67D0 push ebp
    c.ebp = c.esp;  // 001E67D1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 001E67D3 push 0xFFFFFFFF
    Push(c, 0x372340u);  // 001E67D5 push 0x372340
    c.eax = R32(c.fs_base);  // 001E67DA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E67E0 push eax
    W32(c.fs_base, c.esp);  // 001E67E1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 001E67E8 sub esp, 0x0C
    Push(c, c.ebx);  // 001E67EB push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 001E67EC mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 001E67EF push esi
    c.esi = R32(c.ebp + 0xCu);  // 001E67F0 mov esi, [ebp+0x0C]
    Push(c, c.edi);  // 001E67F3 push edi
    W32(c.ebp - 0x10u, c.esp);  // 001E67F4 mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.ecx);  // 001E67F7 mov [ebp-0x14], ecx
    W32(c.ebp - 0x18u, c.esi);  // 001E67FA mov [ebp-0x18], esi
    W32(c.ebp - 0x4u, 0x0u);  // 001E67FD mov dword ptr [ebp-0x04], 0x00
loc_001E6804:
    if (c.esi != R32(c.ebp + 0x10u)) {  // 001E6807 jz 0x001E6863
        c.ecx = R32(c.ebp - 0x14u);  // 001E6809 mov ecx, [ebp-0x14]
        c.eax = c.esi + 0x8u;  // 001E680C lea eax, [esi+0x08]
        Push(c, c.eax);  // 001E680F push eax
        c.eax = R32(c.ebx + 0x4u);  // 001E6810 mov eax, [ebx+0x04]
        Push(c, c.eax);  // 001E6813 push eax
        Push(c, c.ebx);  // 001E6814 push ebx
        CallAt(c, 0x0045CAA0, 0x001E681A);  // 001E6815 call 0x0045CAA0
        c.ecx = R32(c.ebp - 0x14u);  // 001E681A mov ecx, [ebp-0x14]
        Push(c, 0x1u);  // 001E681D push 0x01
        c.edi = c.eax;  // 001E681F mov edi, eax
        CallAt(c, 0x0045EAD0, 0x001E6826);  // 001E6821 call 0x0045EAD0
        W32(c.ebx + 0x4u, c.edi);  // 001E6826 mov [ebx+0x04], edi
        c.ecx = R32(c.edi + 0x4u);  // 001E6829 mov ecx, [edi+0x04]
        W32(c.ecx, c.edi);  // 001E682C mov [ecx], edi
        c.esi = R32(c.esi);  // 001E682E mov esi, [esi]
        W32(c.ebp + 0xCu, c.esi);  // 001E6830 mov [ebp+0x0C], esi
        goto loc_001E6804;  // 001E6833 jmp 0x001E6804
    }
    c.ecx = R32(c.ebp - 0xCu);  // 001E6863 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 001E6866 pop edi
    c.esi = Pop(c);  // 001E6867 pop esi
    W32(c.fs_base, c.ecx);  // 001E6868 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001E686F pop ebx
    c.esp = c.ebp;  // 001E6870 mov esp, ebp
    c.ebp = Pop(c);  // 001E6872 pop ebp
    return Ret(c, 0x10);  // 001E6873 ret 0x10
}

// HashMap_CopyFrom_6 (001E6880): a hash map made a copy of another: its bucket vector resized, then each bucket's nodes inserted
void HashMap_CopyFrom_6(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 001E6880 push ebp
    c.ebp = c.esp;  // 001E6881 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 001E6883 push 0xFFFFFFFF
    Push(c, 0x372350u);  // 001E6885 push 0x372350
    c.eax = R32(c.fs_base);  // 001E688A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E6890 push eax
    W32(c.fs_base, c.esp);  // 001E6891 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 001E6898 sub esp, 0x08
    Push(c, c.ebx);  // 001E689B push ebx
    Push(c, c.esi);  // 001E689C push esi
    Push(c, c.edi);  // 001E689D push edi
    c.edi = R32(c.ebp + 0x8u);  // 001E689E mov edi, [ebp+0x08]
    c.esi = c.ecx;  // 001E68A1 mov esi, ecx
    c.ecx = R32(c.edi + 0x14u);  // 001E68A3 mov ecx, [edi+0x14]
    ua = c.ecx;
    c.edx = R32(c.esi + 0x8u);  // 001E68A8 mov edx, [esi+0x08]
    W32(c.ebp - 0x10u, c.esp);  // 001E68AB mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.esi);  // 001E68AE mov [ebp-0x14], esi
    if (ua == 0) {  // 001E68B1 jnz 0x001E68B7
        c.eax = 0u;  // 001E68B3 xor eax, eax
        goto loc_001E68BF;  // 001E68B5 jmp 0x001E68BF
    }
    c.eax = R32(c.edi + 0x18u);  // 001E68B7 mov eax, [edi+0x18]
    c.eax = c.eax - c.ecx;  // 001E68BA sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 001E68BC sar eax, 0x02
loc_001E68BF:
    Push(c, c.edx);  // 001E68BF push edx
    c.ecx = c.esi + 0x10u;  // 001E68C0 lea ecx, [esi+0x10]
    Push(c, c.eax);  // 001E68C3 push eax
    CallAt(c, 0x0045F250, 0x001E68C9);  // 001E68C4 call 0x0045F250
    c.eax = R32(c.edi + 0x20u);  // 001E68C9 mov eax, [edi+0x20]
    W32(c.esi + 0x20u, c.eax);  // 001E68CC mov [esi+0x20], eax
    c.ecx = R32(c.edi + 0x24u);  // 001E68CF mov ecx, [edi+0x24]
    W32(c.esi + 0x24u, c.ecx);  // 001E68D2 mov [esi+0x24], ecx
    c.ebx = c.esi + 0x4u;  // 001E68D5 lea ebx, [esi+0x04]
    c.ecx = c.ebx;  // 001E68D8 mov ecx, ebx
    CallAt(c, 0x0045CA00, 0x001E68DF);  // 001E68DA call 0x0045CA00
    c.eax = R32(c.edi + 0x8u);  // 001E68DF mov eax, [edi+0x08]
    c.edx = R32(c.ebp + 0x8u);  // 001E68E2 mov edx, [ebp+0x08]
    c.ecx = R32(c.eax);  // 001E68E5 mov ecx, [eax]
    Push(c, c.edx);  // 001E68E7 push edx
    Push(c, c.eax);  // 001E68E8 push eax
    c.eax = R32(c.esi + 0x8u);  // 001E68E9 mov eax, [esi+0x08]
    Push(c, c.ecx);  // 001E68EC push ecx
    Push(c, c.eax);  // 001E68ED push eax
    c.ecx = c.ebx;  // 001E68EE mov ecx, ebx
    W32(c.ebp - 0x4u, 0x0u);  // 001E68F0 mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x001E67D0, 0x001E68FC);  // 001E68F7 call 0x001E67D0
    SetLow8(c.eax, uint32_t(R8(c.edi)));  // 001E68FC mov al, byte ptr [edi]
    c.ecx = R32(c.esi + 0x8u);  // 001E68FE mov ecx, [esi+0x08]
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 001E6901 mov byte ptr [esi], al
    c.edx = R32(c.ecx);  // 001E6903 mov edx, [ecx]
    c.eax = R32(c.edi + 0x8u);  // 001E6905 mov eax, [edi+0x08]
    c.ebx = R32(c.eax);  // 001E6908 mov ebx, [eax]
    W32(c.ebp + 0x8u, c.edx);  // 001E690A mov [ebp+0x08], edx
    c.edx = 0u;  // 001E690D xor edx, edx
loc_001E6910:
    c.ecx = R32(c.esi + 0x14u);  // 001E6910 mov ecx, [esi+0x14]
    if (c.ecx == 0) goto loc_001E697A;  // 001E6915 jz 0x001E697A
    c.eax = R32(c.esi + 0x18u);  // 001E6917 mov eax, [esi+0x18]
    c.eax = c.eax - c.ecx;  // 001E691A sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 001E691C sar eax, 0x02
    if (c.edx >= c.eax) goto loc_001E697A;  // 001E6921 jnb 0x001E697A
    c.eax = R32(c.edi + 0x14u);  // 001E6923 mov eax, [edi+0x14]
    c.ecx = c.edx * 4;  // 001E6926 lea ecx, [edx*4]
    c.eax = c.eax + c.ecx;  // 001E692D add eax, ecx
    if (c.ebx == R32(c.eax)) {  // 001E6931 jnz 0x001E6940
        c.eax = R32(c.esi + 0x14u);  // 001E6933 mov eax, [esi+0x14]
        c.eax = c.eax + c.ecx;  // 001E6936 add eax, ecx
        c.ecx = R32(c.ebp + 0x8u);  // 001E6938 mov ecx, [ebp+0x08]
        W32(c.eax, c.ecx);  // 001E693B mov [eax], ecx
        c.edx = c.edx + 1u;  // 001E693D inc edx
        goto loc_001E6910;  // 001E693E jmp 0x001E6910
    }
    c.eax = R32(c.ebp + 0x8u);  // 001E6940 mov eax, [ebp+0x08]
    c.ecx = R32(c.eax);  // 001E6943 mov ecx, [eax]
    c.ebx = R32(c.ebx);  // 001E6945 mov ebx, [ebx]
    W32(c.ebp + 0x8u, c.ecx);  // 001E6947 mov [ebp+0x08], ecx
    goto loc_001E6910;  // 001E694A jmp 0x001E6910
loc_001E697A:
    c.ecx = R32(c.ebp - 0xCu);  // 001E697A mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 001E697D pop edi
    c.esi = Pop(c);  // 001E697E pop esi
    W32(c.fs_base, c.ecx);  // 001E697F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001E6986 pop ebx
    c.esp = c.ebp;  // 001E6987 mov esp, ebp
    c.ebp = Pop(c);  // 001E6989 pop ebp
    return Ret(c, 0x4);  // 001E698A ret 0x04
}

// Scr_EntityWaitList_FreeWaits (0029AC20): frees each wait of an entity's wait list (its callback first)
void Scr_EntityWaitList_FreeWaits(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 0029AC20 sub esp, 0x08
    Push(c, c.ebp);  // 0029AC23 push ebp
    c.ebp = R32(c.ebx + 0x10u);  // 0029AC24 mov ebp, [ebx+0x10]
    ua = c.ebp;
    Push(c, c.edi);  // 0029AC29 push edi
    if (ua != 0) {  // 0029AC2A jz 0x0029AC31
        c.edi = R32(c.ebp);  // 0029AC2C mov edi, [ebp]
        goto loc_0029AC33;  // 0029AC2F jmp 0x0029AC33
    }
    c.edi = 0u;  // 0029AC31 xor edi, edi
loc_0029AC33:
    c.eax = c.ebx + 0x14u;  // 0029AC33 lea eax, [ebx+0x14]
    if (c.ebp == c.eax) goto loc_0029AC87;  // 0029AC38 jz 0x0029AC87
    if (c.edi == 0) goto loc_0029AC87;  // 0029AC3C jz 0x0029AC87
    Push(c, c.esi);  // 0029AC3E push esi
loc_0029AC40:
    ua = c.edi;
    c.esi = c.ebp;  // 0029AC42 mov esi, ebp
    c.eax = c.edi;  // 0029AC44 mov eax, edi
    if (ua != 0) {  // 0029AC46 jz 0x0029AC4C
        c.ebp = c.edi;  // 0029AC48 mov ebp, edi
        c.edi = R32(c.edi);  // 0029AC4A mov edi, [edi]
    }
    c.ecx = R32(c.esi);  // 0029AC4C mov ecx, [esi]
    c.edx = R32(c.esi + 0x4u);  // 0029AC4E mov edx, [esi+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0029AC51 mov [ecx+0x04], edx
    c.ecx = R32(c.esi);  // 0029AC54 mov ecx, [esi]
    W32(c.esp + 0x10u, c.eax);  // 0029AC56 mov [esp+0x10], eax
    c.eax = R32(c.esi + 0x4u);  // 0029AC5A mov eax, [esi+0x04]
    W32(c.eax, c.ecx);  // 0029AC5D mov [eax], ecx
    W32(c.ebx + 0xCu, R32(c.ebx + 0xCu) - 1u);  // 0029AC5F dec [ebx+0x0C]
    c.ecx = R32(c.esi + 0x10u);  // 0029AC62 mov ecx, [esi+0x10]
    if (c.ecx != 0) {  // 0029AC67 jz 0x0029AC6F
        c.edx = R32(c.ecx);  // 0029AC69 mov edx, [ecx]
        Push(c, 0x1u);  // 0029AC6B push 0x01
        CallAt(c, R32(c.edx), 0x0029AC6F);  // 0029AC6D call [edx]
    }
    c.ecx = R32(0x95F56Cu);  // 0029AC6F mov ecx, [0x0095F56C]
    Push(c, c.esi);  // 0029AC75 push esi
    W32(c.esi + 0x10u, 0x0u);  // 0029AC76 mov dword ptr [esi+0x10], 0x00
    CallAt(c, 0x00044910, 0x0029AC82);  // 0029AC7D call 0x00044910
    if (c.edi != 0) goto loc_0029AC40;  // 0029AC84 jnz 0x0029AC40
    c.esi = Pop(c);  // 0029AC86 pop esi
loc_0029AC87:
    c.ecx = R32(c.ebx + 0x10u);  // 0029AC87 mov ecx, [ebx+0x10]
    c.eax = c.ebx + 0x14u;  // 0029AC8A lea eax, [ebx+0x14]
    ua = c.ecx; ub = c.eax;
    c.edi = Pop(c);  // 0029AC8F pop edi
    c.ebp = Pop(c);  // 0029AC90 pop ebp
    if (ua != ub) goto loc_0029ACA6;  // 0029AC91 jnz 0x0029ACA6
    c.eax = R32(c.ebx + 0x20u);  // 0029AC93 mov eax, [ebx+0x20]
    c.ecx = c.ebx + 0x24u;  // 0029AC96 lea ecx, [ebx+0x24]
    if (c.eax != c.ecx) goto loc_0029ACA6;  // 0029AC9B jnz 0x0029ACA6
    c.eax = 0x1u;  // 0029AC9D mov eax, 0x01
    c.esp = c.esp + 0x8u;  // 0029ACA2 add esp, 0x08
    return Ret(c);  // 0029ACA5 ret
loc_0029ACA6:
    c.eax = 0u;  // 0029ACA6 xor eax, eax
    c.esp = c.esp + 0x8u;  // 0029ACA8 add esp, 0x08
    return Ret(c);  // 0029ACAB ret
}

// SoundParams_Clear (002BE2E0): clears an entity's 0xCC-byte parameter block (eax): bytes, words, vectors and four zero rows
void SoundParams_Clear(X86Context& c) {
    Push(c, c.ebp);  // 002BE2E0 push ebp
    c.ebp = c.esp;  // 002BE2E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002BE2E3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1Cu;  // 002BE2E6 sub esp, 0x1C
    Push(c, c.esi);  // 002BE2E9 push esi
    c.xmm[0] = X86Xmm{};  // 002BE2EA xorps xmm0, xmm0
    c.ecx = 0u;  // 002BE2ED xor ecx, ecx
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 002BE2EF mov byte ptr [eax], cl
    W8(c.eax + 0x1u, uint8_t((c.ecx & 0xFF)));  // 002BE2F1 mov byte ptr [eax+0x01], cl
    W8(c.eax + 0x2u, uint8_t((c.ecx & 0xFF)));  // 002BE2F4 mov byte ptr [eax+0x02], cl
    W8(c.eax + 0x3u, uint8_t((c.ecx & 0xFF)));  // 002BE2F7 mov byte ptr [eax+0x03], cl
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 002BE2FA mov byte ptr [eax+0x04], cl
    W8(c.eax + 0x5u, uint8_t((c.ecx & 0xFF)));  // 002BE2FD mov byte ptr [eax+0x05], cl
    W32(c.eax + 0x8u, c.ecx);  // 002BE300 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.ecx);  // 002BE303 mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.ecx);  // 002BE306 mov [eax+0x10], ecx
    W32(c.eax + 0x14u, c.ecx);  // 002BE309 mov [eax+0x14], ecx
    W32(c.eax + 0x18u, c.ecx);  // 002BE30C mov [eax+0x18], ecx
    W32(c.eax + 0x1Cu, c.ecx);  // 002BE30F mov [eax+0x1C], ecx
    W32(c.eax + 0x28u, c.xmm[0].u[0]);  // 002BE312 movss [eax+0x28], xmm0
    W32(c.eax + 0x24u, c.xmm[0].u[0]);  // 002BE317 movss [eax+0x24], xmm0
    W32(c.eax + 0x20u, c.xmm[0].u[0]);  // 002BE31C movss [eax+0x20], xmm0
    W32(c.eax + 0x34u, c.xmm[0].u[0]);  // 002BE321 movss [eax+0x34], xmm0
    W32(c.eax + 0x30u, c.xmm[0].u[0]);  // 002BE326 movss [eax+0x30], xmm0
    W32(c.eax + 0x2Cu, c.xmm[0].u[0]);  // 002BE32B movss [eax+0x2C], xmm0
    W32(c.eax + 0x38u, c.ecx);  // 002BE330 mov [eax+0x38], ecx
    W32(c.eax + 0x3Cu, c.ecx);  // 002BE333 mov [eax+0x3C], ecx
    W32(c.eax + 0x40u, c.ecx);  // 002BE336 mov [eax+0x40], ecx
    W32(c.eax + 0x4Cu, c.xmm[0].u[0]);  // 002BE339 movss [eax+0x4C], xmm0
    W32(c.eax + 0x48u, c.xmm[0].u[0]);  // 002BE33E movss [eax+0x48], xmm0
    W32(c.eax + 0x44u, c.xmm[0].u[0]);  // 002BE343 movss [eax+0x44], xmm0
    W32(c.eax + 0x58u, c.xmm[0].u[0]);  // 002BE348 movss [eax+0x58], xmm0
    W32(c.eax + 0x54u, c.xmm[0].u[0]);  // 002BE34D movss [eax+0x54], xmm0
    W32(c.eax + 0x50u, c.xmm[0].u[0]);  // 002BE352 movss [eax+0x50], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002BE357 movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002BE35D movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002BE363 movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002BE369 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002BE36F movaps xmm1, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.eax + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002BE374 movaps [eax+0x60], xmm1
    { uint32_t ea = (uint32_t)(c.eax + 0x70u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002BE378 movaps [eax+0x70], xmm1
    { uint32_t ea = (uint32_t)(c.eax + 0x80u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002BE37C movaps [eax+0x80], xmm1
    { uint32_t ea = (uint32_t)(c.eax + 0x90u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002BE383 movaps [eax+0x90], xmm1
    W32(c.eax + 0xA0u, c.ecx);  // 002BE38A mov [eax+0xA0], ecx
    W32(c.eax + 0xA4u, c.ecx);  // 002BE390 mov [eax+0xA4], ecx
    W32(c.eax + 0xA8u, c.ecx);  // 002BE396 mov [eax+0xA8], ecx
    W32(c.eax + 0xACu, c.ecx);  // 002BE39C mov [eax+0xAC], ecx
    W32(c.eax + 0xB0u, c.ecx);  // 002BE3A2 mov [eax+0xB0], ecx
    W32(c.eax + 0xBCu, c.xmm[0].u[0]);  // 002BE3A8 movss [eax+0xBC], xmm0
    W32(c.eax + 0xC0u, c.ecx);  // 002BE3B0 mov [eax+0xC0], ecx
    W32(c.eax + 0xC4u, c.ecx);  // 002BE3B6 mov [eax+0xC4], ecx
    W32(c.eax + 0xC8u, c.ecx);  // 002BE3BC mov [eax+0xC8], ecx
    W16(c.eax + 0x6u, uint16_t((c.ecx & 0xFFFF)));  // 002BE3C2 mov word ptr [eax+0x06], cx
    c.edx = c.eax + 0xB8u;  // 002BE3C6 lea edx, [eax+0xB8]
    c.esi = 0x4u;  // 002BE3CC mov esi, 0x04
loc_002BE3D1:
    W8(c.edx - 0x4u, uint8_t((c.ecx & 0xFF)));  // 002BE3D1 mov byte ptr [edx-0x04], cl
    W8(c.edx, uint8_t((c.ecx & 0xFF)));  // 002BE3D4 mov byte ptr [edx], cl
    c.edx = c.edx + 1u;  // 002BE3D6 inc edx
    c.esi = c.esi - 1u;  // 002BE3D7 dec esi
    if (c.esi != 0) goto loc_002BE3D1;  // 002BE3D8 jnz 0x002BE3D1
    c.esi = Pop(c);  // 002BE3DA pop esi
    c.esp = c.ebp;  // 002BE3DB mov esp, ebp
    c.ebp = Pop(c);  // 002BE3DD pop ebp
    return Ret(c);  // 002BE3DE ret
}
}  // namespace decomp

DECOMP_FUNC(001E4A20) { decomp::ScriptKeyTable_GetStruct28(ctx); }
DECOMP_FUNC(001E4AE0) { decomp::Scr_StartThread_ent_ent_str_ent_ent_4(ctx); }
DECOMP_FUNC(001E4B70) { decomp::Scr_StartThread_ent_i_pathnode_str_3(ctx); }
DECOMP_FUNC(001E4D00) { decomp::Scr_CallThread_ent_hash_i_str_i_ent(ctx); }
DECOMP_FUNC(001E4E40) { decomp::Scr_CallThread_ent_vec_f_str_i_ent_i(ctx); }
DECOMP_FUNC(001E5100) { decomp::Scr_CallThread_ent_anim_str_f_hash_str_f_b(ctx); }
DECOMP_FUNC(001E51C0) { decomp::Scr_CallThread_ent_str_hash_hash_3(ctx); }
DECOMP_FUNC(001E53E0) { decomp::Scr_CallThread_ent_anim_anim_anim_anim_anim_anim(ctx); }
DECOMP_FUNC(001E5480) { decomp::Scr_CallThread_vt00825c50(ctx); }
DECOMP_FUNC(001E5530) { decomp::Scr_CallThread_ent_f_hash_hash_hash_i_2(ctx); }
DECOMP_FUNC(001E63D0) { decomp::std_list_BuyNodeKeyArray_4(ctx); }
DECOMP_FUNC(001E6760) { decomp::std_vector_Resize4_7(ctx); }
DECOMP_FUNC(001E67D0) { decomp::std_list_InsertRange_6(ctx); }
DECOMP_FUNC(001E6880) { decomp::HashMap_CopyFrom_6(ctx); }
DECOMP_FUNC(0029AC20) { decomp::Scr_EntityWaitList_FreeWaits(ctx); }
DECOMP_FUNC(002BE2E0) { decomp::SoundParams_Clear(ctx); }
// ---- a1 round 3 ----
// Agent 1, round 3: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// DynArray_AllocHashMap (0017EC50): an array of n 0x28-byte hash maps allocated (Scr_Alloc) and each one built (0x45F8B0) in a loop
void DynArray_AllocHashMap(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0017EC50 push 0xFFFFFFFF
    Push(c, 0x36F6D1u);  // 0017EC52 push 0x36F6D1
    c.eax = R32(c.fs_base);  // 0017EC57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017EC5D push eax
    W32(c.fs_base, c.esp);  // 0017EC5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017EC65 push ecx
    c.eax = R32(c.esp + 0x14u);  // 0017EC66 mov eax, [esp+0x14]
    Push(c, c.ebx);  // 0017EC6A push ebx
    Push(c, c.esi);  // 0017EC6B push esi
    Push(c, c.edi);  // 0017EC6C push edi
    c.edi = c.eax + c.eax * 4;  // 0017EC6D lea edi, [eax+eax*4]
    c.edi = c.edi << 3u;  // 0017EC70 shl edi, 0x03
    Push(c, 0x4u);  // 0017EC73 push 0x04
    Push(c, c.edi);  // 0017EC75 push edi
    CallAt(c, 0x002FB3D0, 0x0017EC7B);  // 0017EC76 call 0x002FB3D0
    c.ebx = c.eax;  // 0017EC7B mov ebx, eax
    c.edi = c.edi + c.ebx;  // 0017EC7D add edi, ebx
    c.esp = c.esp + 0x8u;  // 0017EC7F add esp, 0x08
    ua = c.ebx; ub = c.edi;
    c.esi = c.ebx;  // 0017EC84 mov esi, ebx
    W32(c.esp + 0x20u, c.esi);  // 0017EC86 mov [esp+0x20], esi
    if (ua == ub) goto loc_0017ECC4;  // 0017EC8A jz 0x0017ECC4
    c.esp = c.esp;  // 0017EC8C lea esp, [esp]
loc_0017EC90:
    W32(c.esp + 0xCu, c.esi);  // 0017EC90 mov [esp+0x0C], esi
    ua = c.esi;
    W32(c.esp + 0x18u, 0x0u);  // 0017EC96 mov dword ptr [esp+0x18], 0x00
    if (ua != 0) {  // 0017EC9E jz 0x0017ECB1
        c.eax = c.esp + 0x20u;  // 0017ECA0 lea eax, [esp+0x20]
        Push(c, c.eax);  // 0017ECA4 push eax
        c.ecx = c.esp + 0x24u;  // 0017ECA5 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 0017ECA9 push ecx
        c.ecx = c.esi;  // 0017ECAA mov ecx, esi
        CallAt(c, 0x0045F8B0, 0x0017ECB1);  // 0017ECAC call 0x0045F8B0
    }
    c.esi = c.esi + 0x28u;  // 0017ECB1 add esi, 0x28
    ua = c.esi; ub = c.edi;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0017ECB6 mov dword ptr [esp+0x18], 0xFFFFFFFF
    W32(c.esp + 0x20u, c.esi);  // 0017ECBE mov [esp+0x20], esi
    if (ua != ub) goto loc_0017EC90;  // 0017ECC2 jnz 0x0017EC90
loc_0017ECC4:
    c.ecx = R32(c.esp + 0x10u);  // 0017ECC4 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0017ECC8 pop edi
    c.esi = Pop(c);  // 0017ECC9 pop esi
    c.eax = c.ebx;  // 0017ECCA mov eax, ebx
    c.ebx = Pop(c);  // 0017ECCC pop ebx
    W32(c.fs_base, c.ecx);  // 0017ECCD mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017ECD4 add esp, 0x10
    return Ret(c, 0x4);  // 0017ECD7 ret 0x04
}

// DynArray_AllocHashMap_2 (0017ECE0): an array of n 0x28-byte hash maps of the second kind allocated (Scr_Alloc) and each one built (0x45FC30) in a loop
void DynArray_AllocHashMap_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0017ECE0 push 0xFFFFFFFF
    Push(c, 0x36F6D1u);  // 0017ECE2 push 0x36F6D1
    c.eax = R32(c.fs_base);  // 0017ECE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017ECED push eax
    W32(c.fs_base, c.esp);  // 0017ECEE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017ECF5 push ecx
    c.eax = R32(c.esp + 0x14u);  // 0017ECF6 mov eax, [esp+0x14]
    Push(c, c.ebx);  // 0017ECFA push ebx
    Push(c, c.esi);  // 0017ECFB push esi
    Push(c, c.edi);  // 0017ECFC push edi
    c.edi = c.eax + c.eax * 4;  // 0017ECFD lea edi, [eax+eax*4]
    c.edi = c.edi << 3u;  // 0017ED00 shl edi, 0x03
    Push(c, 0x4u);  // 0017ED03 push 0x04
    Push(c, c.edi);  // 0017ED05 push edi
    CallAt(c, 0x002FB3D0, 0x0017ED0B);  // 0017ED06 call 0x002FB3D0
    c.ebx = c.eax;  // 0017ED0B mov ebx, eax
    c.edi = c.edi + c.ebx;  // 0017ED0D add edi, ebx
    c.esp = c.esp + 0x8u;  // 0017ED0F add esp, 0x08
    ua = c.ebx; ub = c.edi;
    c.esi = c.ebx;  // 0017ED14 mov esi, ebx
    W32(c.esp + 0x20u, c.esi);  // 0017ED16 mov [esp+0x20], esi
    if (ua == ub) goto loc_0017ED54;  // 0017ED1A jz 0x0017ED54
    c.esp = c.esp;  // 0017ED1C lea esp, [esp]
loc_0017ED20:
    W32(c.esp + 0xCu, c.esi);  // 0017ED20 mov [esp+0x0C], esi
    ua = c.esi;
    W32(c.esp + 0x18u, 0x0u);  // 0017ED26 mov dword ptr [esp+0x18], 0x00
    if (ua != 0) {  // 0017ED2E jz 0x0017ED41
        c.eax = c.esp + 0x20u;  // 0017ED30 lea eax, [esp+0x20]
        Push(c, c.eax);  // 0017ED34 push eax
        c.ecx = c.esp + 0x24u;  // 0017ED35 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 0017ED39 push ecx
        c.ecx = c.esi;  // 0017ED3A mov ecx, esi
        CallAt(c, 0x0045FC30, 0x0017ED41);  // 0017ED3C call 0x0045FC30
    }
    c.esi = c.esi + 0x28u;  // 0017ED41 add esi, 0x28
    ua = c.esi; ub = c.edi;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0017ED46 mov dword ptr [esp+0x18], 0xFFFFFFFF
    W32(c.esp + 0x20u, c.esi);  // 0017ED4E mov [esp+0x20], esi
    if (ua != ub) goto loc_0017ED20;  // 0017ED52 jnz 0x0017ED20
loc_0017ED54:
    c.ecx = R32(c.esp + 0x10u);  // 0017ED54 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0017ED58 pop edi
    c.esi = Pop(c);  // 0017ED59 pop esi
    c.eax = c.ebx;  // 0017ED5A mov eax, ebx
    c.ebx = Pop(c);  // 0017ED5C pop ebx
    W32(c.fs_base, c.ecx);  // 0017ED5D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017ED64 add esp, 0x10
    return Ret(c, 0x4);  // 0017ED67 ret 0x04
}

// HashMap_Index_2 (0017EDF0): a hash map's slot for the key: found (0x17CB40), or a new entry inserted (HashMap_Insert_3) and its value returned
void HashMap_Index_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0017EDF0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0017EDF6 push 0xFFFFFFFF
    Push(c, 0x36F6F0u);  // 0017EDF8 push 0x36F6F0
    Push(c, c.eax);  // 0017EDFD push eax
    W32(c.fs_base, c.esp);  // 0017EDFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 0017EE05 sub esp, 0x24
    Push(c, c.esi);  // 0017EE08 push esi
    Push(c, c.edi);  // 0017EE09 push edi
    c.edi = R32(c.esp + 0x3Cu);  // 0017EE0A mov edi, [esp+0x3C]
    Push(c, c.edi);  // 0017EE0E push edi
    c.eax = c.esp + 0x40u;  // 0017EE0F lea eax, [esp+0x40]
    Push(c, c.eax);  // 0017EE13 push eax
    c.esi = c.ecx;  // 0017EE14 mov esi, ecx
    CallAt(c, 0x0017CB40, 0x0017EE1B);  // 0017EE16 call 0x0017CB40
    c.eax = R32(c.esi + 0x8u);  // 0017EE1B mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x3Cu);  // 0017EE1E mov ecx, [esp+0x3C]
    if (c.ecx == c.eax) {  // 0017EE24 jnz 0x0017EE9D
        Push(c, c.ebx);  // 0017EE26 push ebx
        c.ebx = 0u;  // 0017EE27 xor ebx, ebx
        W32(c.esp + 0x14u, c.ebx);  // 0017EE29 mov [esp+0x14], ebx
        W32(c.esp + 0x18u, c.ebx);  // 0017EE2D mov [esp+0x18], ebx
        W32(c.esp + 0x1Cu, c.ebx);  // 0017EE31 mov [esp+0x1C], ebx
        c.ecx = R32(c.edi);  // 0017EE35 mov ecx, [edi]
        c.edx = c.esp + 0x14u;  // 0017EE37 lea edx, [esp+0x14]
        W32(c.esp + 0x20u, c.ecx);  // 0017EE3B mov [esp+0x20], ecx
        Push(c, c.edx);  // 0017EE3F push edx
        c.ecx = c.esp + 0x28u;  // 0017EE40 lea ecx, [esp+0x28]
        W32(c.esp + 0x3Cu, c.ebx);  // 0017EE44 mov [esp+0x3C], ebx
        W32(c.esp + 0x28u, c.ebx);  // 0017EE48 mov [esp+0x28], ebx
        W32(c.esp + 0x2Cu, c.ebx);  // 0017EE4C mov [esp+0x2C], ebx
        W32(c.esp + 0x30u, c.ebx);  // 0017EE50 mov [esp+0x30], ebx
        CallAt(c, 0x0017BA30, 0x0017EE59);  // 0017EE54 call 0x0017BA30
        c.eax = c.esp + 0x20u;  // 0017EE59 lea eax, [esp+0x20]
        Push(c, c.eax);  // 0017EE5D push eax
        c.ecx = c.esp + 0x10u;  // 0017EE5E lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0017EE62 push ecx
        c.ecx = c.esi;  // 0017EE63 mov ecx, esi
        W8(c.esp + 0x40u, uint8_t(0x1u));  // 0017EE65 mov byte ptr [esp+0x40], 0x01
        CallAt(c, 0x0017E8D0, 0x0017EE6F);  // 0017EE6A call 0x0017E8D0
        c.esi = R32(c.eax);  // 0017EE6F mov esi, [eax]
        c.eax = R32(c.esp + 0x24u);  // 0017EE71 mov eax, [esp+0x24]
        W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0017EE75 mov byte ptr [esp+0x38], bl
        ua = c.eax; ub = c.ebx;
        c.ebx = Pop(c);  // 0017EE7B pop ebx
        if (ua != ub) {  // 0017EE7C jz 0x0017EE87
            Push(c, c.eax);  // 0017EE7E push eax
            CallAt(c, 0x002F5E10, 0x0017EE84);  // 0017EE7F call 0x002F5E10
            c.esp = c.esp + 0x4u;  // 0017EE84 add esp, 0x04
        }
        c.edi = Pop(c);  // 0017EE87 pop edi
        c.eax = c.esi + 0xCu;  // 0017EE88 lea eax, [esi+0x0C]
        c.esi = Pop(c);  // 0017EE8B pop esi
        c.ecx = R32(c.esp + 0x24u);  // 0017EE8C mov ecx, [esp+0x24]
        W32(c.fs_base, c.ecx);  // 0017EE90 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x30u;  // 0017EE97 add esp, 0x30
        return Ret(c, 0x4);  // 0017EE9A ret 0x04
    }
    c.eax = c.ecx + 0xCu;  // 0017EE9D lea eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x2Cu);  // 0017EEA0 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 0017EEA4 pop edi
    c.esi = Pop(c);  // 0017EEA5 pop esi
    W32(c.fs_base, c.ecx);  // 0017EEA6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x30u;  // 0017EEAD add esp, 0x30
    return Ret(c, 0x4);  // 0017EEB0 ret 0x04
}

// DynArray_AssignHashMap (0017F020): an array of hash maps assigned from another: the old elements destroyed (0x11AA90) and freed, a new array allocated (DynArray_AllocHashMap) and each element copied (0x45F650)
void DynArray_AssignHashMap(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0017F020 push ecx
    Push(c, c.ebx);  // 0017F021 push ebx
    Push(c, c.ebp);  // 0017F022 push ebp
    Push(c, c.esi);  // 0017F023 push esi
    Push(c, c.edi);  // 0017F024 push edi
    c.edi = c.ecx;  // 0017F025 mov edi, ecx
    c.esi = R32(c.edi);  // 0017F027 mov esi, [edi]
    c.ebp = 0u;  // 0017F029 xor ebp, ebp
    ua = c.esi; ub = c.ebp;
    W32(c.esp + 0x10u, c.edi);  // 0017F02D mov [esp+0x10], edi
    if (ua == ub) goto loc_0017F059;  // 0017F031 jz 0x0017F059
    c.eax = R32(c.edi + 0x8u);  // 0017F033 mov eax, [edi+0x08]
    c.eax = c.eax + c.eax * 4;  // 0017F036 lea eax, [eax+eax*4]
    c.ebx = c.esi + c.eax * 8;  // 0017F039 lea ebx, [esi+eax*8]
    if (c.esi == c.ebx) goto loc_0017F04E;  // 0017F03E jz 0x0017F04E
loc_0017F040:
    c.ecx = c.esi;  // 0017F040 mov ecx, esi
    CallAt(c, 0x0011AA90, 0x0017F047);  // 0017F042 call 0x0011AA90
    c.esi = c.esi + 0x28u;  // 0017F047 add esi, 0x28
    if (c.esi != c.ebx) goto loc_0017F040;  // 0017F04C jnz 0x0017F040
loc_0017F04E:
    c.ecx = R32(c.edi);  // 0017F04E mov ecx, [edi]
    Push(c, c.ecx);  // 0017F050 push ecx
    CallAt(c, 0x002F5E10, 0x0017F056);  // 0017F051 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0017F056 add esp, 0x04
loc_0017F059:
    c.esi = R32(c.esp + 0x18u);  // 0017F059 mov esi, [esp+0x18]
    if (R32(c.esi + 0x8u) == c.ebp) goto loc_0017F0BC;  // 0017F060 jz 0x0017F0BC
    c.eax = R32(c.esi + 0x4u);  // 0017F062 mov eax, [esi+0x04]
    Push(c, c.eax);  // 0017F065 push eax
    c.ecx = c.edi;  // 0017F066 mov ecx, edi
    CallAt(c, 0x0017EC50, 0x0017F06D);  // 0017F068 call 0x0017EC50
    ua = R32(c.esi + 0x8u); ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 0017F070 mov [esp+0x18], eax
    if (int32_t(ua) <= int32_t(ub)) goto loc_0017F0A6;  // 0017F074 jle 0x0017F0A6
    c.ebx = 0u;  // 0017F076 xor ebx, ebx
    c.edi = c.eax;  // 0017F078 mov edi, eax
    c.ebx = c.ebx;  // 0017F07A lea ebx, [ebx]
loc_0017F080:
    c.eax = R32(c.esi);  // 0017F080 mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 0017F082 add eax, ebx
    if (c.edi != c.eax) {  // 0017F086 jz 0x0017F090
        Push(c, c.eax);  // 0017F088 push eax
        c.ecx = c.edi;  // 0017F089 mov ecx, edi
        CallAt(c, 0x0045F650, 0x0017F090);  // 0017F08B call 0x0045F650
    }
    c.eax = R32(c.esi + 0x8u);  // 0017F090 mov eax, [esi+0x08]
    c.ebp = c.ebp + 1u;  // 0017F093 inc ebp
    c.ebx = c.ebx + 0x28u;  // 0017F094 add ebx, 0x28
    c.edi = c.edi + 0x28u;  // 0017F097 add edi, 0x28
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_0017F080;  // 0017F09C jl 0x0017F080
    c.edi = R32(c.esp + 0x10u);  // 0017F09E mov edi, [esp+0x10]
    c.eax = R32(c.esp + 0x18u);  // 0017F0A2 mov eax, [esp+0x18]
loc_0017F0A6:
    W32(c.edi, c.eax);  // 0017F0A6 mov [edi], eax
    c.edx = R32(c.esi + 0x8u);  // 0017F0A8 mov edx, [esi+0x08]
    W32(c.edi + 0x8u, c.edx);  // 0017F0AB mov [edi+0x08], edx
    c.eax = R32(c.esi + 0x4u);  // 0017F0AE mov eax, [esi+0x04]
    W32(c.edi + 0x4u, c.eax);  // 0017F0B1 mov [edi+0x04], eax
    c.edi = Pop(c);  // 0017F0B4 pop edi
    c.esi = Pop(c);  // 0017F0B5 pop esi
    c.ebp = Pop(c);  // 0017F0B6 pop ebp
    c.ebx = Pop(c);  // 0017F0B7 pop ebx
    c.ecx = Pop(c);  // 0017F0B8 pop ecx
    return Ret(c, 0x4);  // 0017F0B9 ret 0x04
loc_0017F0BC:
    W32(c.edi, c.ebp);  // 0017F0BC mov [edi], ebp
    W32(c.edi + 0x8u, c.ebp);  // 0017F0BE mov [edi+0x08], ebp
    W32(c.edi + 0x4u, c.ebp);  // 0017F0C1 mov [edi+0x04], ebp
    c.edi = Pop(c);  // 0017F0C4 pop edi
    c.esi = Pop(c);  // 0017F0C5 pop esi
    c.ebp = Pop(c);  // 0017F0C6 pop ebp
    c.ebx = Pop(c);  // 0017F0C7 pop ebx
    c.ecx = Pop(c);  // 0017F0C8 pop ecx
    return Ret(c, 0x4);  // 0017F0C9 ret 0x04
}

// DynArray_AssignHashMap_2 (0017F230): the same for the second hash-map kind (0x45F220, DynArray_AllocHashMap_2, 0x45F760)
void DynArray_AssignHashMap_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0017F230 push ecx
    Push(c, c.ebx);  // 0017F231 push ebx
    Push(c, c.ebp);  // 0017F232 push ebp
    Push(c, c.esi);  // 0017F233 push esi
    Push(c, c.edi);  // 0017F234 push edi
    c.edi = c.ecx;  // 0017F235 mov edi, ecx
    c.esi = R32(c.edi);  // 0017F237 mov esi, [edi]
    c.ebp = 0u;  // 0017F239 xor ebp, ebp
    ua = c.esi; ub = c.ebp;
    W32(c.esp + 0x10u, c.edi);  // 0017F23D mov [esp+0x10], edi
    if (ua == ub) goto loc_0017F269;  // 0017F241 jz 0x0017F269
    c.eax = R32(c.edi + 0x8u);  // 0017F243 mov eax, [edi+0x08]
    c.eax = c.eax + c.eax * 4;  // 0017F246 lea eax, [eax+eax*4]
    c.ebx = c.esi + c.eax * 8;  // 0017F249 lea ebx, [esi+eax*8]
    if (c.esi == c.ebx) goto loc_0017F25E;  // 0017F24E jz 0x0017F25E
loc_0017F250:
    c.ecx = c.esi;  // 0017F250 mov ecx, esi
    CallAt(c, 0x0045F220, 0x0017F257);  // 0017F252 call 0x0045F220
    c.esi = c.esi + 0x28u;  // 0017F257 add esi, 0x28
    if (c.esi != c.ebx) goto loc_0017F250;  // 0017F25C jnz 0x0017F250
loc_0017F25E:
    c.ecx = R32(c.edi);  // 0017F25E mov ecx, [edi]
    Push(c, c.ecx);  // 0017F260 push ecx
    CallAt(c, 0x002F5E10, 0x0017F266);  // 0017F261 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0017F266 add esp, 0x04
loc_0017F269:
    c.esi = R32(c.esp + 0x18u);  // 0017F269 mov esi, [esp+0x18]
    if (R32(c.esi + 0x8u) == c.ebp) goto loc_0017F2CC;  // 0017F270 jz 0x0017F2CC
    c.eax = R32(c.esi + 0x4u);  // 0017F272 mov eax, [esi+0x04]
    Push(c, c.eax);  // 0017F275 push eax
    c.ecx = c.edi;  // 0017F276 mov ecx, edi
    CallAt(c, 0x0017ECE0, 0x0017F27D);  // 0017F278 call 0x0017ECE0
    ua = R32(c.esi + 0x8u); ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 0017F280 mov [esp+0x18], eax
    if (int32_t(ua) <= int32_t(ub)) goto loc_0017F2B6;  // 0017F284 jle 0x0017F2B6
    c.ebx = 0u;  // 0017F286 xor ebx, ebx
    c.edi = c.eax;  // 0017F288 mov edi, eax
    c.ebx = c.ebx;  // 0017F28A lea ebx, [ebx]
loc_0017F290:
    c.eax = R32(c.esi);  // 0017F290 mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 0017F292 add eax, ebx
    if (c.edi != c.eax) {  // 0017F296 jz 0x0017F2A0
        Push(c, c.eax);  // 0017F298 push eax
        c.ecx = c.edi;  // 0017F299 mov ecx, edi
        CallAt(c, 0x0045F760, 0x0017F2A0);  // 0017F29B call 0x0045F760
    }
    c.eax = R32(c.esi + 0x8u);  // 0017F2A0 mov eax, [esi+0x08]
    c.ebp = c.ebp + 1u;  // 0017F2A3 inc ebp
    c.ebx = c.ebx + 0x28u;  // 0017F2A4 add ebx, 0x28
    c.edi = c.edi + 0x28u;  // 0017F2A7 add edi, 0x28
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_0017F290;  // 0017F2AC jl 0x0017F290
    c.edi = R32(c.esp + 0x10u);  // 0017F2AE mov edi, [esp+0x10]
    c.eax = R32(c.esp + 0x18u);  // 0017F2B2 mov eax, [esp+0x18]
loc_0017F2B6:
    W32(c.edi, c.eax);  // 0017F2B6 mov [edi], eax
    c.edx = R32(c.esi + 0x8u);  // 0017F2B8 mov edx, [esi+0x08]
    W32(c.edi + 0x8u, c.edx);  // 0017F2BB mov [edi+0x08], edx
    c.eax = R32(c.esi + 0x4u);  // 0017F2BE mov eax, [esi+0x04]
    W32(c.edi + 0x4u, c.eax);  // 0017F2C1 mov [edi+0x04], eax
    c.edi = Pop(c);  // 0017F2C4 pop edi
    c.esi = Pop(c);  // 0017F2C5 pop esi
    c.ebp = Pop(c);  // 0017F2C6 pop ebp
    c.ebx = Pop(c);  // 0017F2C7 pop ebx
    c.ecx = Pop(c);  // 0017F2C8 pop ecx
    return Ret(c, 0x4);  // 0017F2C9 ret 0x04
loc_0017F2CC:
    W32(c.edi, c.ebp);  // 0017F2CC mov [edi], ebp
    W32(c.edi + 0x8u, c.ebp);  // 0017F2CE mov [edi+0x08], ebp
    W32(c.edi + 0x4u, c.ebp);  // 0017F2D1 mov [edi+0x04], ebp
    c.edi = Pop(c);  // 0017F2D4 pop edi
    c.esi = Pop(c);  // 0017F2D5 pop esi
    c.ebp = Pop(c);  // 0017F2D6 pop ebp
    c.ebx = Pop(c);  // 0017F2D7 pop ebx
    c.ecx = Pop(c);  // 0017F2D8 pop ecx
    return Ret(c, 0x4);  // 0017F2D9 ret 0x04
}

}  // namespace
}  // namespace
DECOMP_FUNC(0017EC50) { decomp::DynArray_AllocHashMap(ctx); }
DECOMP_FUNC(0017ECE0) { decomp::DynArray_AllocHashMap_2(ctx); }
DECOMP_FUNC(0017EDF0) { decomp::HashMap_Index_2(ctx); }
DECOMP_FUNC(0017F020) { decomp::DynArray_AssignHashMap(ctx); }
DECOMP_FUNC(0017F230) { decomp::DynArray_AssignHashMap_2(ctx); }

// ---- a1 round 4 ----
// Agent 1, round 4: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// Scr_StartThread_ent_ent_str_vec (0017AE80): a thread functor allocated through the script interface (0x922928), built (ScrFunctor_Construct) and started through 0x92216C
void Scr_StartThread_ent_ent_str_vec(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0017AE80 push 0xFFFFFFFF
    Push(c, 0x36F53Bu);  // 0017AE82 push 0x36F53B
    c.eax = R32(c.fs_base);  // 0017AE87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017AE8D push eax
    W32(c.fs_base, c.esp);  // 0017AE8E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017AE95 push ecx
    Push(c, 0x20u);  // 0017AE96 push 0x20
    CallAt(c, R32(0x922928u), 0x0017AE9E);  // 0017AE98 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0017AE9E add esp, 0x04
    W32(c.esp, c.eax);  // 0017AEA1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0017AEA6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0017AEAE jz 0x0017AED2
        c.ecx = R32(c.esp + 0x34u);  // 0017AEB0 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 0017AEB4 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 0017AEB8 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0017AEB9 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 0017AEBD push edx
        Push(c, c.ecx);  // 0017AEBE push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0017AEBF mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 0017AEC3 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0017AEC7 push edx
        Push(c, c.ecx);  // 0017AEC8 push ecx
        c.ecx = c.eax;  // 0017AEC9 mov ecx, eax
        CallAt(c, 0x0017A3C0, 0x0017AED0);  // 0017AECB call 0x0017A3C0
        goto loc_0017AED4;  // 0017AED0 jmp 0x0017AED4
    }
    c.eax = 0u;  // 0017AED2 xor eax, eax
loc_0017AED4:
    c.edx = R32(c.esp + 0x14u);  // 0017AED4 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0017AED8 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0017AEDC push edx
    c.edx = R32(c.esp + 0x20u);  // 0017AEDD mov edx, [esp+0x20]
    Push(c, c.eax);  // 0017AEE1 push eax
    c.eax = R32(c.esp + 0x30u);  // 0017AEE2 mov eax, [esp+0x30]
    Push(c, c.eax);  // 0017AEE6 push eax
    c.eax = R32(c.esp + 0x24u);  // 0017AEE7 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0017AEEB push ecx
    Push(c, c.edx);  // 0017AEEC push edx
    Push(c, c.eax);  // 0017AEED push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0017AEEE mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0017AEFC);  // 0017AEF6 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017AEFC mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0017AF00 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0017AF07 add esp, 0x28
    return Ret(c);  // 0017AF0A ret
}

// Scr_StartThread_ent_ent_i_str_b_2 (0017AF10): a thread functor allocated through the script interface, built (AeThreadFunctor5_ent_ent_i_str_b_Ctor) and started through 0x92216C
void Scr_StartThread_ent_ent_i_str_b_2(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0017AF10 push 0xFFFFFFFF
    Push(c, 0x36F53Bu);  // 0017AF12 push 0x36F53B
    c.eax = R32(c.fs_base);  // 0017AF17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017AF1D push eax
    W32(c.fs_base, c.esp);  // 0017AF1E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017AF25 push ecx
    Push(c, 0x1Cu);  // 0017AF26 push 0x1C
    CallAt(c, R32(0x922928u), 0x0017AF2E);  // 0017AF28 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0017AF2E add esp, 0x04
    W32(c.esp, c.eax);  // 0017AF31 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0017AF36 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0017AF3E jz 0x0017AF67
        c.ecx = R32(c.esp + 0x38u);  // 0017AF40 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x34u);  // 0017AF44 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0017AF48 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 0017AF49 mov ecx, [esp+0x34]
        Push(c, c.edx);  // 0017AF4D push edx
        c.edx = R32(c.esp + 0x34u);  // 0017AF4E mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0017AF52 push ecx
        Push(c, c.edx);  // 0017AF53 push edx
        c.edx = R32(c.esp + 0x34u);  // 0017AF54 mov edx, [esp+0x34]
        c.ecx = c.esp + 0x38u;  // 0017AF58 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 0017AF5C push ecx
        Push(c, c.edx);  // 0017AF5D push edx
        c.ecx = c.eax;  // 0017AF5E mov ecx, eax
        CallAt(c, 0x0017A490, 0x0017AF65);  // 0017AF60 call 0x0017A490
        goto loc_0017AF69;  // 0017AF65 jmp 0x0017AF69
    }
    c.eax = 0u;  // 0017AF67 xor eax, eax
loc_0017AF69:
    c.ecx = R32(c.esp + 0x14u);  // 0017AF69 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0017AF6D mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0017AF71 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0017AF72 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0017AF76 push eax
    c.eax = R32(c.esp + 0x28u);  // 0017AF77 mov eax, [esp+0x28]
    Push(c, c.edx);  // 0017AF7B push edx
    c.edx = R32(c.esp + 0x24u);  // 0017AF7C mov edx, [esp+0x24]
    Push(c, c.eax);  // 0017AF80 push eax
    Push(c, c.ecx);  // 0017AF81 push ecx
    Push(c, c.edx);  // 0017AF82 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0017AF83 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0017AF91);  // 0017AF8B call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017AF91 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0017AF95 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0017AF9C add esp, 0x28
    return Ret(c);  // 0017AF9F ret
}

// Scr_StartThreadFunctorN (0017B150): a 0x1C-byte thread functor allocated through the script interface (0x922928), built (0x17A650) and started through 0x92216C
void Scr_StartThreadFunctorN(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0017B150 push 0xFFFFFFFF
    Push(c, 0x36F53Bu);  // 0017B152 push 0x36F53B
    c.eax = R32(c.fs_base);  // 0017B157 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017B15D push eax
    W32(c.fs_base, c.esp);  // 0017B15E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017B165 push ecx
    Push(c, 0x1Cu);  // 0017B166 push 0x1C
    CallAt(c, R32(0x922928u), 0x0017B16E);  // 0017B168 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0017B16E add esp, 0x04
    W32(c.esp, c.eax);  // 0017B171 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0017B176 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0017B17E jz 0x0017B19D
        c.ecx = R32(c.esp + 0x30u);  // 0017B180 mov ecx, [esp+0x30]
        c.edx = R32(c.esp + 0x2Cu);  // 0017B184 mov edx, [esp+0x2C]
        Push(c, c.ecx);  // 0017B188 push ecx
        Push(c, c.edx);  // 0017B189 push edx
        c.edx = R32(c.esp + 0x2Cu);  // 0017B18A mov edx, [esp+0x2C]
        c.ecx = c.esp + 0x30u;  // 0017B18E lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0017B192 push ecx
        Push(c, c.edx);  // 0017B193 push edx
        c.ecx = c.eax;  // 0017B194 mov ecx, eax
        CallAt(c, 0x0017A650, 0x0017B19B);  // 0017B196 call 0x0017A650
        goto loc_0017B19F;  // 0017B19B jmp 0x0017B19F
    }
    c.eax = 0u;  // 0017B19D xor eax, eax
loc_0017B19F:
    c.ecx = R32(c.esp + 0x14u);  // 0017B19F mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0017B1A3 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0017B1A7 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0017B1A8 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0017B1AC push eax
    c.eax = R32(c.esp + 0x28u);  // 0017B1AD mov eax, [esp+0x28]
    Push(c, c.edx);  // 0017B1B1 push edx
    c.edx = R32(c.esp + 0x24u);  // 0017B1B2 mov edx, [esp+0x24]
    Push(c, c.eax);  // 0017B1B6 push eax
    Push(c, c.ecx);  // 0017B1B7 push ecx
    Push(c, c.edx);  // 0017B1B8 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0017B1B9 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0017B1C7);  // 0017B1C1 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017B1C7 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0017B1CB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0017B1D2 add esp, 0x28
    return Ret(c);  // 0017B1D5 ret
}

// Scr_StartThread_ent_vec_str_vec_f_3 (0017B1E0): a thread functor allocated through the script interface, built (ScrFunctor824494_Construct) and started through 0x92216C
void Scr_StartThread_ent_vec_str_vec_f_3(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0017B1E0 push 0xFFFFFFFF
    Push(c, 0x36F53Bu);  // 0017B1E2 push 0x36F53B
    c.eax = R32(c.fs_base);  // 0017B1E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017B1ED push eax
    W32(c.fs_base, c.esp);  // 0017B1EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017B1F5 push ecx
    Push(c, 0x2Cu);  // 0017B1F6 push 0x2C
    CallAt(c, R32(0x922928u), 0x0017B1FE);  // 0017B1F8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0017B1FE add esp, 0x04
    W32(c.esp, c.eax);  // 0017B201 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0017B206 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0017B20E jz 0x0017B237
        c.ecx = R32(c.esp + 0x38u);  // 0017B210 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x34u);  // 0017B214 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0017B218 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 0017B219 mov ecx, [esp+0x34]
        Push(c, c.edx);  // 0017B21D push edx
        c.edx = R32(c.esp + 0x34u);  // 0017B21E mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0017B222 push ecx
        Push(c, c.edx);  // 0017B223 push edx
        c.edx = R32(c.esp + 0x34u);  // 0017B224 mov edx, [esp+0x34]
        c.ecx = c.esp + 0x38u;  // 0017B228 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 0017B22C push ecx
        Push(c, c.edx);  // 0017B22D push edx
        c.ecx = c.eax;  // 0017B22E mov ecx, eax
        CallAt(c, 0x0017A740, 0x0017B235);  // 0017B230 call 0x0017A740
        goto loc_0017B239;  // 0017B235 jmp 0x0017B239
    }
    c.eax = 0u;  // 0017B237 xor eax, eax
loc_0017B239:
    c.ecx = R32(c.esp + 0x14u);  // 0017B239 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0017B23D mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0017B241 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0017B242 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0017B246 push eax
    c.eax = R32(c.esp + 0x28u);  // 0017B247 mov eax, [esp+0x28]
    Push(c, c.edx);  // 0017B24B push edx
    c.edx = R32(c.esp + 0x24u);  // 0017B24C mov edx, [esp+0x24]
    Push(c, c.eax);  // 0017B250 push eax
    Push(c, c.ecx);  // 0017B251 push ecx
    Push(c, c.edx);  // 0017B252 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0017B253 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0017B261);  // 0017B25B call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017B261 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0017B265 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0017B26C add esp, 0x28
    return Ret(c);  // 0017B26F ret
}

// Scr_StartThread_ent_ent_RespawnerAttributes_i_str (0017B370): a thread functor allocated through the script interface, built (ScrFunctor8244B8_Construct) and started through 0x92216C
void Scr_StartThread_ent_ent_RespawnerAttributes_i_str(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0017B370 push 0xFFFFFFFF
    Push(c, 0x36F53Bu);  // 0017B372 push 0x36F53B
    c.eax = R32(c.fs_base);  // 0017B377 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017B37D push eax
    W32(c.fs_base, c.esp);  // 0017B37E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017B385 push ecx
    Push(c, 0xF8u);  // 0017B386 push 0xF8
    CallAt(c, R32(0x922928u), 0x0017B391);  // 0017B38B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0017B391 add esp, 0x04
    W32(c.esp, c.eax);  // 0017B394 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0017B399 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0017B3A1 jz 0x0017B3CA
        c.ecx = R32(c.esp + 0x38u);  // 0017B3A3 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x34u);  // 0017B3A7 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0017B3AB push ecx
        c.ecx = R32(c.esp + 0x34u);  // 0017B3AC mov ecx, [esp+0x34]
        Push(c, c.edx);  // 0017B3B0 push edx
        c.edx = R32(c.esp + 0x34u);  // 0017B3B1 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0017B3B5 push ecx
        Push(c, c.edx);  // 0017B3B6 push edx
        c.edx = R32(c.esp + 0x34u);  // 0017B3B7 mov edx, [esp+0x34]
        c.ecx = c.esp + 0x38u;  // 0017B3BB lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 0017B3BF push ecx
        Push(c, c.edx);  // 0017B3C0 push edx
        c.ecx = c.eax;  // 0017B3C1 mov ecx, eax
        CallAt(c, 0x0017A870, 0x0017B3C8);  // 0017B3C3 call 0x0017A870
        goto loc_0017B3CC;  // 0017B3C8 jmp 0x0017B3CC
    }
    c.eax = 0u;  // 0017B3CA xor eax, eax
loc_0017B3CC:
    c.ecx = R32(c.esp + 0x14u);  // 0017B3CC mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0017B3D0 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0017B3D4 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0017B3D5 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0017B3D9 push eax
    c.eax = R32(c.esp + 0x28u);  // 0017B3DA mov eax, [esp+0x28]
    Push(c, c.edx);  // 0017B3DE push edx
    c.edx = R32(c.esp + 0x24u);  // 0017B3DF mov edx, [esp+0x24]
    Push(c, c.eax);  // 0017B3E3 push eax
    Push(c, c.ecx);  // 0017B3E4 push ecx
    Push(c, c.edx);  // 0017B3E5 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0017B3E6 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0017B3F4);  // 0017B3EE call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017B3F4 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0017B3F8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0017B3FF add esp, 0x28
    return Ret(c);  // 0017B402 ret
}

// Scr_StartThread_ent_str_i_str_2 (0017B4A0): a thread functor allocated through the script interface, built (ScrFunctor8244D0_Construct) and started through 0x92216C
void Scr_StartThread_ent_str_i_str_2(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0017B4A0 push 0xFFFFFFFF
    Push(c, 0x36F53Bu);  // 0017B4A2 push 0x36F53B
    c.eax = R32(c.fs_base);  // 0017B4A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017B4AD push eax
    W32(c.fs_base, c.esp);  // 0017B4AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017B4B5 push ecx
    Push(c, 0x18u);  // 0017B4B6 push 0x18
    CallAt(c, R32(0x922928u), 0x0017B4BE);  // 0017B4B8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0017B4BE add esp, 0x04
    W32(c.esp, c.eax);  // 0017B4C1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0017B4C6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0017B4CE jz 0x0017B4F2
        c.ecx = R32(c.esp + 0x34u);  // 0017B4D0 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 0017B4D4 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 0017B4D8 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0017B4D9 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 0017B4DD push edx
        Push(c, c.ecx);  // 0017B4DE push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0017B4DF mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 0017B4E3 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0017B4E7 push edx
        Push(c, c.ecx);  // 0017B4E8 push ecx
        c.ecx = c.eax;  // 0017B4E9 mov ecx, eax
        CallAt(c, 0x0017AA40, 0x0017B4F0);  // 0017B4EB call 0x0017AA40
        goto loc_0017B4F4;  // 0017B4F0 jmp 0x0017B4F4
    }
    c.eax = 0u;  // 0017B4F2 xor eax, eax
loc_0017B4F4:
    c.edx = R32(c.esp + 0x14u);  // 0017B4F4 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0017B4F8 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0017B4FC push edx
    c.edx = R32(c.esp + 0x20u);  // 0017B4FD mov edx, [esp+0x20]
    Push(c, c.eax);  // 0017B501 push eax
    c.eax = R32(c.esp + 0x30u);  // 0017B502 mov eax, [esp+0x30]
    Push(c, c.eax);  // 0017B506 push eax
    c.eax = R32(c.esp + 0x24u);  // 0017B507 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0017B50B push ecx
    Push(c, c.edx);  // 0017B50C push edx
    Push(c, c.eax);  // 0017B50D push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0017B50E mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0017B51C);  // 0017B516 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017B51C mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0017B520 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0017B527 add esp, 0x28
    return Ret(c);  // 0017B52A ret
}

// Scr_BeginThread_ent_str (0017B530): a 0x10-byte thread functor allocated through the script interface (0x922928), built (0x4591E0) and started through 0x922170
void Scr_BeginThread_ent_str(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0017B530 push 0xFFFFFFFF
    Push(c, 0x36F53Bu);  // 0017B532 push 0x36F53B
    c.eax = R32(c.fs_base);  // 0017B537 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017B53D push eax
    W32(c.fs_base, c.esp);  // 0017B53E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017B545 push ecx
    Push(c, 0x10u);  // 0017B546 push 0x10
    CallAt(c, R32(0x922928u), 0x0017B54E);  // 0017B548 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0017B54E add esp, 0x04
    W32(c.esp, c.eax);  // 0017B551 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0017B556 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0017B55E jz 0x0017B578
        c.ecx = R32(c.esp + 0x30u);  // 0017B560 mov ecx, [esp+0x30]
        Push(c, c.ecx);  // 0017B564 push ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 0017B565 mov ecx, [esp+0x2C]
        c.edx = c.esp + 0x30u;  // 0017B569 lea edx, [esp+0x30]
        Push(c, c.edx);  // 0017B56D push edx
        Push(c, c.ecx);  // 0017B56E push ecx
        c.ecx = c.eax;  // 0017B56F mov ecx, eax
        CallAt(c, 0x004591E0, 0x0017B576);  // 0017B571 call 0x004591E0
        goto loc_0017B57A;  // 0017B576 jmp 0x0017B57A
    }
    c.eax = 0u;  // 0017B578 xor eax, eax
loc_0017B57A:
    c.edx = R32(c.esp + 0x24u);  // 0017B57A mov edx, [esp+0x24]
    c.ecx = R32(c.esp + 0x2Cu);  // 0017B57E mov ecx, [esp+0x2C]
    Push(c, c.eax);  // 0017B582 push eax
    c.eax = R32(c.esp + 0x24u);  // 0017B583 mov eax, [esp+0x24]
    Push(c, c.edx);  // 0017B587 push edx
    c.edx = R32(c.esp + 0x24u);  // 0017B588 mov edx, [esp+0x24]
    Push(c, c.eax);  // 0017B58C push eax
    c.eax = R32(c.esp + 0x24u);  // 0017B58D mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0017B591 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 0017B592 mov ecx, [esp+0x24]
    Push(c, c.edx);  // 0017B596 push edx
    Push(c, c.eax);  // 0017B597 push eax
    Push(c, c.ecx);  // 0017B598 push ecx
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0017B599 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, R32(0x922170u), 0x0017B5A7);  // 0017B5A1 call [0x00922170]
    c.ecx = R32(c.esp + 0x20u);  // 0017B5A7 mov ecx, [esp+0x20]
    W32(c.fs_base, c.ecx);  // 0017B5AB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x2Cu;  // 0017B5B2 add esp, 0x2C
    return Ret(c);  // 0017B5B5 ret
}

// Scr_StartThread_ent_ent_arrent_f_f_hash_hash_i_arr (0017CC10): a thread functor allocated through the script interface, built (ScrFunctor82494C_Construct) and started through 0x92216C
void Scr_StartThread_ent_ent_arrent_f_f_hash_hash_i_arr(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0017CC10 push 0xFFFFFFFF
    Push(c, 0x36F53Bu);  // 0017CC12 push 0x36F53B
    c.eax = R32(c.fs_base);  // 0017CC17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017CC1D push eax
    W32(c.fs_base, c.esp);  // 0017CC1E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017CC25 push ecx
    Push(c, 0x3Cu);  // 0017CC26 push 0x3C
    CallAt(c, R32(0x922928u), 0x0017CC2E);  // 0017CC28 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0017CC2E add esp, 0x04
    W32(c.esp, c.eax);  // 0017CC31 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0017CC36 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0017CC3E jz 0x0017CC7B
        c.ecx = R32(c.esp + 0x48u);  // 0017CC40 mov ecx, [esp+0x48]
        c.edx = R32(c.esp + 0x44u);  // 0017CC44 mov edx, [esp+0x44]
        Push(c, c.ecx);  // 0017CC48 push ecx
        c.ecx = R32(c.esp + 0x44u);  // 0017CC49 mov ecx, [esp+0x44]
        Push(c, c.edx);  // 0017CC4D push edx
        c.edx = R32(c.esp + 0x44u);  // 0017CC4E mov edx, [esp+0x44]
        Push(c, c.ecx);  // 0017CC52 push ecx
        c.ecx = R32(c.esp + 0x44u);  // 0017CC53 mov ecx, [esp+0x44]
        Push(c, c.edx);  // 0017CC57 push edx
        c.edx = R32(c.esp + 0x44u);  // 0017CC58 mov edx, [esp+0x44]
        Push(c, c.ecx);  // 0017CC5C push ecx
        c.ecx = R32(c.esp + 0x44u);  // 0017CC5D mov ecx, [esp+0x44]
        Push(c, c.edx);  // 0017CC61 push edx
        c.edx = R32(c.esp + 0x44u);  // 0017CC62 mov edx, [esp+0x44]
        Push(c, c.ecx);  // 0017CC66 push ecx
        Push(c, c.edx);  // 0017CC67 push edx
        c.edx = R32(c.esp + 0x44u);  // 0017CC68 mov edx, [esp+0x44]
        c.ecx = c.esp + 0x48u;  // 0017CC6C lea ecx, [esp+0x48]
        Push(c, c.ecx);  // 0017CC70 push ecx
        Push(c, c.edx);  // 0017CC71 push edx
        c.ecx = c.eax;  // 0017CC72 mov ecx, eax
        CallAt(c, 0x0017C770, 0x0017CC79);  // 0017CC74 call 0x0017C770
        goto loc_0017CC7D;  // 0017CC79 jmp 0x0017CC7D
    }
    c.eax = 0u;  // 0017CC7B xor eax, eax
loc_0017CC7D:
    c.ecx = R32(c.esp + 0x14u);  // 0017CC7D mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0017CC81 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0017CC85 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0017CC86 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0017CC8A push eax
    c.eax = R32(c.esp + 0x28u);  // 0017CC8B mov eax, [esp+0x28]
    Push(c, c.edx);  // 0017CC8F push edx
    c.edx = R32(c.esp + 0x24u);  // 0017CC90 mov edx, [esp+0x24]
    Push(c, c.eax);  // 0017CC94 push eax
    Push(c, c.ecx);  // 0017CC95 push ecx
    Push(c, c.edx);  // 0017CC96 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0017CC97 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0017CCA5);  // 0017CC9F call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017CCA5 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0017CCA9 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0017CCB0 add esp, 0x28
    return Ret(c);  // 0017CCB3 ret
}

// Scr_StartThreadFunctor_20_3 (0017CCC0): a thread functor allocated through the script interface, built (ScrFunctor824958_Construct) and started through 0x92216C
void Scr_StartThreadFunctor_20_3(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0017CCC0 push 0xFFFFFFFF
    Push(c, 0x36F53Bu);  // 0017CCC2 push 0x36F53B
    c.eax = R32(c.fs_base);  // 0017CCC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017CCCD push eax
    W32(c.fs_base, c.esp);  // 0017CCCE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017CCD5 push ecx
    Push(c, 0x20u);  // 0017CCD6 push 0x20
    CallAt(c, R32(0x922928u), 0x0017CCDE);  // 0017CCD8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0017CCDE add esp, 0x04
    W32(c.esp, c.eax);  // 0017CCE1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0017CCE6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0017CCEE jz 0x0017CD12
        c.ecx = R32(c.esp + 0x34u);  // 0017CCF0 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 0017CCF4 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 0017CCF8 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0017CCF9 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 0017CCFD push edx
        Push(c, c.ecx);  // 0017CCFE push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0017CCFF mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 0017CD03 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0017CD07 push edx
        Push(c, c.ecx);  // 0017CD08 push ecx
        c.ecx = c.eax;  // 0017CD09 mov ecx, eax
        CallAt(c, 0x0017C830, 0x0017CD10);  // 0017CD0B call 0x0017C830
        goto loc_0017CD14;  // 0017CD10 jmp 0x0017CD14
    }
    c.eax = 0u;  // 0017CD12 xor eax, eax
loc_0017CD14:
    c.edx = R32(c.esp + 0x14u);  // 0017CD14 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0017CD18 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0017CD1C push edx
    c.edx = R32(c.esp + 0x20u);  // 0017CD1D mov edx, [esp+0x20]
    Push(c, c.eax);  // 0017CD21 push eax
    c.eax = R32(c.esp + 0x30u);  // 0017CD22 mov eax, [esp+0x30]
    Push(c, c.eax);  // 0017CD26 push eax
    c.eax = R32(c.esp + 0x24u);  // 0017CD27 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0017CD2B push ecx
    Push(c, c.edx);  // 0017CD2C push edx
    Push(c, c.eax);  // 0017CD2D push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0017CD2E mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0017CD3C);  // 0017CD36 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017CD3C mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0017CD40 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0017CD47 add esp, 0x28
    return Ret(c);  // 0017CD4A ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(0017AE80) { decomp::Scr_StartThread_ent_ent_str_vec(ctx); }
DECOMP_FUNC(0017AF10) { decomp::Scr_StartThread_ent_ent_i_str_b_2(ctx); }
DECOMP_FUNC(0017B150) { decomp::Scr_StartThreadFunctorN(ctx); }
DECOMP_FUNC(0017B1E0) { decomp::Scr_StartThread_ent_vec_str_vec_f_3(ctx); }
DECOMP_FUNC(0017B370) { decomp::Scr_StartThread_ent_ent_RespawnerAttributes_i_str(ctx); }
DECOMP_FUNC(0017B4A0) { decomp::Scr_StartThread_ent_str_i_str_2(ctx); }
DECOMP_FUNC(0017B530) { decomp::Scr_BeginThread_ent_str(ctx); }
DECOMP_FUNC(0017CC10) { decomp::Scr_StartThread_ent_ent_arrent_f_f_hash_hash_i_arr(ctx); }
DECOMP_FUNC(0017CCC0) { decomp::Scr_StartThreadFunctor_20_3(ctx); }

// ---- a1 round 7 ----
// Agent 1, round 7: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// Scr_CallThread_ent_ent_str (0017AFA0): a thread functor (ent, ent, str) made and run on the entity through the script interface, then a frame wait
void Scr_CallThread_ent_ent_str(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0017AFA0 push 0xFFFFFFFF
    Push(c, 0x36F53Bu);  // 0017AFA2 push 0x36F53B
    c.eax = R32(c.fs_base);  // 0017AFA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017AFAD push eax
    W32(c.fs_base, c.esp);  // 0017AFAE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017AFB5 push ecx
    Push(c, 0x14u);  // 0017AFB6 push 0x14
    CallAt(c, R32(0x922928u), 0x0017AFBE);  // 0017AFB8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0017AFBE add esp, 0x04
    W32(c.esp, c.eax);  // 0017AFC1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0017AFC6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0017AFCE jz 0x0017AFED
        c.ecx = R32(c.esp + 0x30u);  // 0017AFD0 mov ecx, [esp+0x30]
        c.edx = R32(c.esp + 0x2Cu);  // 0017AFD4 mov edx, [esp+0x2C]
        Push(c, c.ecx);  // 0017AFD8 push ecx
        Push(c, c.edx);  // 0017AFD9 push edx
        c.edx = R32(c.esp + 0x2Cu);  // 0017AFDA mov edx, [esp+0x2C]
        c.ecx = c.esp + 0x30u;  // 0017AFDE lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0017AFE2 push ecx
        Push(c, c.edx);  // 0017AFE3 push edx
        c.ecx = c.eax;  // 0017AFE4 mov ecx, eax
        CallAt(c, 0x00459B70, 0x0017AFEB);  // 0017AFE6 call 0x00459B70
        goto loc_0017AFEF;  // 0017AFEB jmp 0x0017AFEF
    }
    c.eax = 0u;  // 0017AFED xor eax, eax
loc_0017AFEF:
    c.ecx = R32(c.esp + 0x14u);  // 0017AFEF mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0017AFF3 mov edx, [esp+0x28]
    Push(c, c.esi);  // 0017AFF7 push esi
    Push(c, c.ecx);  // 0017AFF8 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 0017AFF9 mov ecx, [esp+0x24]
    Push(c, c.eax);  // 0017AFFD push eax
    c.eax = R32(c.esp + 0x2Cu);  // 0017AFFE mov eax, [esp+0x2C]
    Push(c, c.edx);  // 0017B002 push edx
    c.edx = R32(c.esp + 0x28u);  // 0017B003 mov edx, [esp+0x28]
    Push(c, c.eax);  // 0017B007 push eax
    Push(c, c.ecx);  // 0017B008 push ecx
    Push(c, c.edx);  // 0017B009 push edx
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0017B00A mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, R32(0x922168u), 0x0017B018);  // 0017B012 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 0017B018 add esp, 0x18
    c.esi = c.eax;  // 0017B01B mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x0017B023);  // 0017B01D call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 0017B025 jz 0x0017B031
        Push(c, 0x0u);  // 0017B027 push 0x00
        CallAt(c, 0x0011E540, 0x0017B02E);  // 0017B029 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 0017B02E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 0017B031 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0017B035 mov eax, esi
    c.esi = Pop(c);  // 0017B037 pop esi
    W32(c.fs_base, c.ecx);  // 0017B038 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017B03F add esp, 0x10
    return Ret(c);  // 0017B042 ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(0017AFA0) { decomp::Scr_CallThread_ent_ent_str(ctx); }

// ---- a2 round 13 ----
// agent 2, round 13: drafted by tools/decomp/draft.py and reviewed against the game's listing, written register
// for register (src/decomp/regs.h); checked with made-up cases (tools/decomp/tests/a2_r13.h), autotest.py and in
// play where reached.
namespace decomp {
namespace {

using namespace decomp::regs;

// Scr_GetNodeArrayNoKey (0011F240): (out, name): the path nodes with a name (GScr_GetNode in a loop) gathered into a script array
void Scr_GetNodeArrayNoKey(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0011F240 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0011F246 push 0xFFFFFFFF
    Push(c, 0x36B032u);  // 0011F248 push 0x36B032
    Push(c, c.eax);  // 0011F24D push eax
    c.eax = 0x1008u;  // 0011F24E mov eax, 0x1008
    W32(c.fs_base, c.esp);  // 0011F253 mov fs:[0x00000000], esp
    CallAt(c, 0x001F0FB0, 0x0011F25F);  // 0011F25A call 0x001F0FB0
    Push(c, c.ebx);  // 0011F25F push ebx
    c.ebx = R32(c.esp + 0x101Cu);  // 0011F260 mov ebx, [esp+0x101C]
    Push(c, c.ebp);  // 0011F267 push ebp
    Push(c, c.edi);  // 0011F268 push edi
    c.ebp = 0u;  // 0011F269 xor ebp, ebp
    Push(c, c.ebp);  // 0011F26B push ebp
    Push(c, c.ebp);  // 0011F26C push ebp
    c.ecx = c.ebx;  // 0011F26D mov ecx, ebx
    CallAt(c, 0x0045D480, 0x0011F274);  // 0011F26F call 0x0045D480
    W32(c.esp + 0xCu, c.ebp);  // 0011F274 mov [esp+0x0C], ebp
    Push(c, 0x400u);  // 0011F278 push 0x400
    c.eax = c.esp + 0x18u;  // 0011F27D lea eax, [esp+0x18]
    Push(c, c.eax);  // 0011F281 push eax
    c.ecx = c.esp + 0x14u;  // 0011F282 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0011F286 push ecx
    c.edx = c.ecx;  // 0011F287 mov edx, ecx
    Push(c, c.edx);  // 0011F289 push edx
    W32(c.esp + 0x102Cu, c.ebp);  // 0011F28A mov [esp+0x102C], ebp
    CallAt(c, R32(0x9221CCu), 0x0011F297);  // 0011F291 call [0x009221CC]
    c.edi = c.eax;  // 0011F297 mov edi, eax
    c.esp = c.esp + 0x10u;  // 0011F299 add esp, 0x10
    if (int32_t(c.edi) <= int32_t(c.ebp)) goto loc_0011F2D7;  // 0011F29E jle 0x0011F2D7
    c.eax = R32(c.ebx + 0x8u);  // 0011F2A0 mov eax, [ebx+0x08]
    Push(c, c.esi);  // 0011F2A3 push esi
    c.eax = c.eax + c.edi;  // 0011F2A4 add eax, edi
    Push(c, c.eax);  // 0011F2A6 push eax
    c.ecx = c.ebx;  // 0011F2A7 mov ecx, ebx
    CallAt(c, 0x0011F6A0, 0x0011F2AE);  // 0011F2A9 call 0x0011F6A0
    c.esi = 0u;  // 0011F2AE xor esi, esi
    if (int32_t(c.edi) <= int32_t(c.ebp)) goto loc_0011F2D6;  // 0011F2B2 jle 0x0011F2D6
loc_0011F2B4:
    c.eax = R32(c.esp + c.esi * 4 + 0x18u);  // 0011F2B4 mov eax, [esp+esi*4+0x18]
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x14u, c.eax);  // 0011F2BB mov [esp+0x14], eax
    if (ua == ub) {  // 0011F2BF jnz 0x0011F2C5
        W32(c.esp + 0x14u, c.ebp);  // 0011F2C1 mov [esp+0x14], ebp
    }
    c.eax = c.esp + 0x14u;  // 0011F2C5 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0011F2C9 push eax
    c.ecx = c.ebx;  // 0011F2CA mov ecx, ebx
    CallAt(c, 0x001E5EC0, 0x0011F2D1);  // 0011F2CC call 0x001E5EC0
    c.esi = c.esi + 1u;  // 0011F2D1 inc esi
    if (int32_t(c.esi) < int32_t(c.edi)) goto loc_0011F2B4;  // 0011F2D4 jl 0x0011F2B4
loc_0011F2D6:
    c.esi = Pop(c);  // 0011F2D6 pop esi
loc_0011F2D7:
    c.eax = R32(c.esp + 0xCu);  // 0011F2D7 mov eax, [esp+0x0C]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x101Cu, 0xFFFFFFFFu);  // 0011F2DD mov dword ptr [esp+0x101C], 0xFFFFFFFF
    if (ua == ub) goto loc_0011F300;  // 0011F2E8 jz 0x0011F300
    c.ecx = c.eax;  // 0011F2EA mov ecx, eax
    c.eax = c.eax + 0x4u;  // 0011F2EC add eax, 0x04
    W16(c.eax, uint16_t(uint32_t(R16(c.eax)) - 1u));  // 0011F2EF dec word ptr [eax]
    if (int16_t(uint32_t(R16(c.eax))) > int16_t((c.ebp & 0xFFFF))) goto loc_0011F300;  // 0011F2F5 jnle 0x0011F300
    Push(c, c.ecx);  // 0011F2F7 push ecx
    CallAt(c, 0x002F5E10, 0x0011F2FD);  // 0011F2F8 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011F2FD add esp, 0x04
loc_0011F300:
    c.ecx = R32(c.esp + 0x1014u);  // 0011F300 mov ecx, [esp+0x1014]
    c.edi = Pop(c);  // 0011F307 pop edi
    c.ebp = Pop(c);  // 0011F308 pop ebp
    c.ebx = Pop(c);  // 0011F309 pop ebx
    W32(c.fs_base, c.ecx);  // 0011F30A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1014u;  // 0011F311 add esp, 0x1014
    return Ret(c);  // 0011F317 ret
}

// Scr_NotifyLoop100ms (0011FDF0): (self, notify, end): ends on the end string, then notifies the string on self every 0.1 seconds (Scr_QueueNotify, Scr_Wait)
void Scr_NotifyLoop100ms(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0011FDF0 push 0xFFFFFFFF
    Push(c, 0x36B12Au);  // 0011FDF2 push 0x36B12A
    c.eax = R32(c.fs_base);  // 0011FDF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011FDFD push eax
    W32(c.fs_base, c.esp);  // 0011FDFE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011FE05 push ecx
    Push(c, c.esi);  // 0011FE06 push esi
    c.ecx = R32(c.esp + 0x38u);  // 0011FE07 mov ecx, [esp+0x38]
    ua = c.ecx;
    W32(c.esp + 0x10u, 0x2u);  // 0011FE0D mov dword ptr [esp+0x10], 0x02
    if (ua == 0) goto loc_0011FE3A;  // 0011FE15 jz 0x0011FE3A
    c.eax = R32(0x922EE0u);  // 0011FE17 mov eax, [0x00922EE0]
    if (c.eax != 0) {  // 0011FE1E jz 0x0011FE25
        c.eax = c.eax + 0x4u;  // 0011FE20 add eax, 0x04
        goto loc_0011FE27;  // 0011FE23 jmp 0x0011FE27
    }
    c.eax = 0u;  // 0011FE25 xor eax, eax
loc_0011FE27:
    c.eax = R32(c.eax);  // 0011FE27 mov eax, [eax]
    c.ecx = c.ecx + 0x6u;  // 0011FE29 add ecx, 0x06
    Push(c, c.ecx);  // 0011FE2C push ecx
    Push(c, c.ecx);  // 0011FE2D push ecx
    c.ecx = c.esp;  // 0011FE2E mov ecx, esp
    W32(c.ecx, c.eax);  // 0011FE30 mov [ecx], eax
    CallAt(c, 0x0011D930, 0x0011FE37);  // 0011FE32 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 0011FE37 add esp, 0x08
loc_0011FE3A:
    c.eax = R32(c.esp + 0x34u);  // 0011FE3A mov eax, [esp+0x34]
    if (c.eax == 0) goto loc_0011FEA0;  // 0011FE40 jz 0x0011FEA0
    c.eax = R32(0x922EE0u);  // 0011FE42 mov eax, [0x00922EE0]
    if (c.eax != 0) {  // 0011FE49 jz 0x0011FE50
        c.esi = c.eax + 0x4u;  // 0011FE4B lea esi, [eax+0x04]
        goto loc_0011FE52;  // 0011FE4E jmp 0x0011FE52
    }
    c.esi = 0u;  // 0011FE50 xor esi, esi
loc_0011FE52:
    c.eax = c.esp + 0x34u;  // 0011FE52 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0011FE56 push eax
    c.ecx = c.esp + 0x8u;  // 0011FE57 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0011FE5B push ecx
    CallAt(c, 0x0011D8B0, 0x0011FE61);  // 0011FE5C call 0x0011D8B0
    c.eax = R32(c.eax);  // 0011FE61 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0011FE63 mov ecx, [esi]
    Push(c, c.eax);  // 0011FE65 push eax
    Push(c, c.ecx);  // 0011FE66 push ecx
    CallAt(c, R32(0x9221A4u), 0x0011FE6D);  // 0011FE67 call [0x009221A4]
    c.eax = R32(0x922EE0u);  // 0011FE6D mov eax, [0x00922EE0]
    c.esp = c.esp + 0x10u;  // 0011FE72 add esp, 0x10
    if (c.eax != 0) {  // 0011FE77 jz 0x0011FE7E
        c.eax = c.eax + 0x4u;  // 0011FE79 add eax, 0x04
        goto loc_0011FE80;  // 0011FE7C jmp 0x0011FE80
    }
    c.eax = 0u;  // 0011FE7E xor eax, eax
loc_0011FE80:
    c.ecx = R32(c.esp + 0x34u);  // 0011FE80 mov ecx, [esp+0x34]
    ua = c.ecx;
    c.eax = R32(c.eax);  // 0011FE86 mov eax, [eax]
    if (ua != 0) {  // 0011FE88 jz 0x0011FE8F
        c.ecx = c.ecx + 0x6u;  // 0011FE8A add ecx, 0x06
        goto loc_0011FE91;  // 0011FE8D jmp 0x0011FE91
    }
    c.ecx = 0u;  // 0011FE8F xor ecx, ecx
loc_0011FE91:
    Push(c, c.ecx);  // 0011FE91 push ecx
    Push(c, c.ecx);  // 0011FE92 push ecx
    c.ecx = c.esp;  // 0011FE93 mov ecx, esp
    W32(c.ecx, c.eax);  // 0011FE95 mov [ecx], eax
    CallAt(c, 0x0011D930, 0x0011FE9C);  // 0011FE97 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 0011FE9C add esp, 0x08
loc_0011FEA0:
    Push(c, 0x3DCCCCCDu);  // 0011FEA0 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0011FEAA);  // 0011FEA5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0011FEAA add esp, 0x04
    goto loc_0011FEA0;  // 0011FEAD jmp 0x0011FEA0
}

// Scr_NotifyLoop60ms (0011FEB0): (self, notify, end): as Scr_NotifyLoop100ms every 0.06 seconds
void Scr_NotifyLoop60ms(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0011FEB0 push 0xFFFFFFFF
    Push(c, 0x36B144u);  // 0011FEB2 push 0x36B144
    c.eax = R32(c.fs_base);  // 0011FEB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011FEBD push eax
    W32(c.fs_base, c.esp);  // 0011FEBE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011FEC5 push ecx
    Push(c, c.esi);  // 0011FEC6 push esi
    c.ecx = R32(c.esp + 0x40u);  // 0011FEC7 mov ecx, [esp+0x40]
    ua = c.ecx;
    W32(c.esp + 0x10u, 0x1u);  // 0011FECD mov dword ptr [esp+0x10], 0x01
    if (ua == 0) goto loc_0011FEFA;  // 0011FED5 jz 0x0011FEFA
    c.eax = R32(0x922EE0u);  // 0011FED7 mov eax, [0x00922EE0]
    if (c.eax != 0) {  // 0011FEDE jz 0x0011FEE5
        c.eax = c.eax + 0x4u;  // 0011FEE0 add eax, 0x04
        goto loc_0011FEE7;  // 0011FEE3 jmp 0x0011FEE7
    }
    c.eax = 0u;  // 0011FEE5 xor eax, eax
loc_0011FEE7:
    c.eax = R32(c.eax);  // 0011FEE7 mov eax, [eax]
    c.ecx = c.ecx + 0x6u;  // 0011FEE9 add ecx, 0x06
    Push(c, c.ecx);  // 0011FEEC push ecx
    Push(c, c.ecx);  // 0011FEED push ecx
    c.ecx = c.esp;  // 0011FEEE mov ecx, esp
    W32(c.ecx, c.eax);  // 0011FEF0 mov [ecx], eax
    CallAt(c, 0x0011D930, 0x0011FEF7);  // 0011FEF2 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 0011FEF7 add esp, 0x08
loc_0011FEFA:
    c.eax = R32(c.esp + 0x3Cu);  // 0011FEFA mov eax, [esp+0x3C]
    if (c.eax == 0) goto loc_0011FF60;  // 0011FF00 jz 0x0011FF60
    c.eax = R32(0x922EE0u);  // 0011FF02 mov eax, [0x00922EE0]
    if (c.eax != 0) {  // 0011FF09 jz 0x0011FF10
        c.esi = c.eax + 0x4u;  // 0011FF0B lea esi, [eax+0x04]
        goto loc_0011FF12;  // 0011FF0E jmp 0x0011FF12
    }
    c.esi = 0u;  // 0011FF10 xor esi, esi
loc_0011FF12:
    c.eax = c.esp + 0x3Cu;  // 0011FF12 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0011FF16 push eax
    c.ecx = c.esp + 0x8u;  // 0011FF17 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0011FF1B push ecx
    CallAt(c, 0x0011D8B0, 0x0011FF21);  // 0011FF1C call 0x0011D8B0
    c.eax = R32(c.eax);  // 0011FF21 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0011FF23 mov ecx, [esi]
    Push(c, c.eax);  // 0011FF25 push eax
    Push(c, c.ecx);  // 0011FF26 push ecx
    CallAt(c, R32(0x9221A4u), 0x0011FF2D);  // 0011FF27 call [0x009221A4]
    c.eax = R32(0x922EE0u);  // 0011FF2D mov eax, [0x00922EE0]
    c.esp = c.esp + 0x10u;  // 0011FF32 add esp, 0x10
    if (c.eax != 0) {  // 0011FF37 jz 0x0011FF3E
        c.eax = c.eax + 0x4u;  // 0011FF39 add eax, 0x04
        goto loc_0011FF40;  // 0011FF3C jmp 0x0011FF40
    }
    c.eax = 0u;  // 0011FF3E xor eax, eax
loc_0011FF40:
    c.ecx = R32(c.esp + 0x3Cu);  // 0011FF40 mov ecx, [esp+0x3C]
    ua = c.ecx;
    c.eax = R32(c.eax);  // 0011FF46 mov eax, [eax]
    if (ua != 0) {  // 0011FF48 jz 0x0011FF4F
        c.ecx = c.ecx + 0x6u;  // 0011FF4A add ecx, 0x06
        goto loc_0011FF51;  // 0011FF4D jmp 0x0011FF51
    }
    c.ecx = 0u;  // 0011FF4F xor ecx, ecx
loc_0011FF51:
    Push(c, c.ecx);  // 0011FF51 push ecx
    Push(c, c.ecx);  // 0011FF52 push ecx
    c.ecx = c.esp;  // 0011FF53 mov ecx, esp
    W32(c.ecx, c.eax);  // 0011FF55 mov [ecx], eax
    CallAt(c, 0x0011D930, 0x0011FF5C);  // 0011FF57 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 0011FF5C add esp, 0x08
loc_0011FF60:
    Push(c, 0x3D75C28Fu);  // 0011FF60 push 0x3D75C28F
    CallAt(c, 0x0011E4F0, 0x0011FF6A);  // 0011FF65 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0011FF6A add esp, 0x04
    goto loc_0011FF60;  // 0011FF6D jmp 0x0011FF60
}

}  // namespace
}  // namespace
DECOMP_FUNC(0011F240) { decomp::Scr_GetNodeArrayNoKey(ctx); }
DECOMP_FUNC(0011FDF0) { decomp::Scr_NotifyLoop100ms(ctx); }
DECOMP_FUNC(0011FEB0) { decomp::Scr_NotifyLoop60ms(ctx); }
