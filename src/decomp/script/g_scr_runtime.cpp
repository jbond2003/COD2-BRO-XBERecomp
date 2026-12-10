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

// Scr_EntitySetActorTime (handle, seconds): a live handle's entity with an actor (+0x240) has 0x24afe0 run on it
// (edi the actor, eax the seconds times 0x83eb9c (1000), truncated)
void Scr_EntitySetActorTime(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t ent = EntityOfHandle(c, R32_scr_builtins(esp0 + 4));
    if (ent == 0) return;
    const uint32_t edi0 = c.edi;
    W32_scr_builtins(esp0 - 4, c.edi);
    c.edi = R32_scr_builtins(ent + 0x240);
    if (c.edi != 0) {
        LoadSS_scr_builtins(c, 0, esp0 + 8);
        c.xmm[0].f[0] = c.xmm[0].f[0] * RF(0x0083EB9C);
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
        c.esp = esp0 - 4;
        Raw_scr_builtins(0x0024AFE0, {}, 0x002F8F9D);
        c.esp = esp0;
    }
    c.edi = edi0;
}

// Scr_EntitySetFlag2000000 (handle): the entity's flags (+0x2a4) get 0x2000000, when the handle is live
void Scr_EntitySetFlag2000000(X86Context& c) {
    const uint32_t ent = EntityOfHandle(c, R32_scr_builtins(c.esp + 4));
    if (ent != 0) W32_scr_builtins(ent + 0x2A4, R32_scr_builtins(ent + 0x2A4) | 0x2000000);
}

// Scr_EntityModelCall (handle, value): a live handle's entity with a model (+0x22c) goes on to 0x14610 (eax the
// value, edx the model; the game's tail call)
void Scr_EntityModelCall(X86Context& c) {
    const uint32_t ent = EntityOfHandle(c, R32_scr_builtins(c.esp + 4));
    if (ent == 0) return;
    c.edx = R32_scr_builtins(ent + 0x22C);
    if (c.edx == 0) return;
    c.eax = R32_scr_builtins(c.esp + 8);
    Tail(0x00014610);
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
DECOMP_FUNC(002F8F50) {
    decomp::Scr_EntitySetActorTime(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F9510) {
    decomp::Scr_EntitySetFlag2000000(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F9550) {
    decomp::Scr_EntityModelCall(ctx);
    decomp::ReturnCdecl(ctx);
}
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

// Scr_CallWithAnimSlot (a0, a1, a2, a3, slot): when the slot's low word is not 0xffff, 0x307460 (a0, a1, a2, a3, slot,
// &string, slot's high word, 1) with a local script string made empty first; the string released after
void Scr_CallWithAnimSlot(X86Context& c) {
    const uint32_t esp0 = c.esp, local = esp0 - 4;
    W32_scr_handles(local, c.ecx);
    W32_scr_handles(esp0 - 8, 0);
    c.esp = esp0 - 8;
    c.ecx = local;
    Raw_scr_handles(kStrInit, {}, 0x00307CFC);
    c.esp = local;
    c.eax = R32_scr_handles(esp0 + 0x14);
    if (uint16_t(c.eax) != 0xFFFF) {
        c.ecx = c.eax & 0xFFFF0000u;
        const uint32_t hi = c.ecx;
        c.ecx = R32_scr_handles(esp0 + 0x0C);
        c.edx = R32_scr_handles(esp0 + 8);
        const uint32_t slot = c.eax;
        c.eax = R32_scr_handles(esp0 + 0x10);
        const uint32_t a3 = c.eax;
        c.eax = R32_scr_handles(esp0 + 4);
        Raw_scr_handles(0x00307460, {c.eax, c.edx, c.ecx, a3, slot, local, hi, 1}, 0x00307D30);
    }
    c.ecx = local;
    Raw_scr_handles(kStrFree, {}, 0x00307D3B);
    c.ecx = R32_scr_handles(local);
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
DECOMP_FUNC(00307CF0) {
    decomp::Scr_CallWithAnimSlot(ctx);
    decomp::ReturnCdecl(ctx);
}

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

// Scr_IsActorAlive (handle): 1 when the handle's entity has an actor (+0x22c) without the dead flag (+0x9c bit 0)
void Scr_IsActorAlive(X86Context& c) {
    c.ecx = R32_scr_regs(c.esp + 4);
    if (EntityOfHandle_scr_regs(c) == 0) {
        c.eax = 0;
        return;
    }
    c.eax = R32_scr_regs(c.eax + 0x22C);
    if (c.eax != 0 && !(R8_scr_regs(c.eax + 0x9C) & 1)) c.eax = 1;
    else c.eax = 0;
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
DECOMP_FUNC(002F94C0) {
    decomp::Scr_IsActorAlive(ctx);
    decomp::ReturnCdecl(ctx);
}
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
