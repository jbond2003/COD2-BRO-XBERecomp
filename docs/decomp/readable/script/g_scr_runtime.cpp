// Reference only, not compiled: the readable versions of functions of src/decomp/script/g_scr_runtime.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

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

// the event in eax
DECOMP_FUNC(00203280) {
    decomp::AnimScript_StartEvent(ctx.eax);
    decomp::ReturnCdecl(ctx);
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

// the thread (or 0) a thread handle names: its slot in the low 8 bits and that slot's generation above
uint32_t HandleThread(uint32_t handle) {
    const uint32_t slot = handle & 0xFF;
    if ((handle >> 8) != title_global<uint32_t>(kThreadSlots + 4 + slot * 8)) return 0;
    return title_global<uint32_t>(kThreadSlots + slot * 8);
}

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

// Scr_EntitySetFlag400 (handle): the entity's flags (+0x2a4) get 0x400, when the handle is live
void Scr_EntitySetFlag400(X86Context& c) {
    const uint32_t ent = EntityOfHandle(c, R32_scr_builtins(c.esp + 4));
    if (ent != 0) W32_scr_builtins(ent + 0x2A4, R32_scr_builtins(ent + 0x2A4) | 0x400);
}

// Scr_EntitySetFlag2000000 (handle): the entity's flags (+0x2a4) get 0x2000000, when the handle is live
void Scr_EntitySetFlag2000000(X86Context& c) {
    const uint32_t ent = EntityOfHandle(c, R32_scr_builtins(c.esp + 4));
    if (ent != 0) W32_scr_builtins(ent + 0x2A4, R32_scr_builtins(ent + 0x2A4) | 0x2000000);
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

DECOMP_FUNC(002FF120) {
    decomp::Scr_EntityPrintModel(ctx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(003005A0) {
    decomp::Scr_ClearObjective(ctx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00307CF0) {
    decomp::Scr_CallWithAnimSlot(ctx);
    decomp::ReturnCdecl(ctx);
}

void W8_scr_regs(uint32_t a, uint8_t v) { kernel::G<uint8_t>(a) = v; }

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

// a rep's count of owners dropped (the count is a dword, tested as a short); freed at 0 or below. eax as the code
// leaves it: the free's result, or `eax`
uint32_t RepRelease(uint32_t rep, uint32_t eax) {
    at<uint32_t>(rep, 4) = at<uint32_t>(rep, 4) - 1;
    if (int16_t(at<uint16_t>(rep, 4)) > 0) return eax;
    return Call(kScrFree, {rep});
}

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

void W32_script_string_ops(uint32_t a, uint32_t v) { kernel::W32(a, v); }

uint16_t R16_script_string_ops(uint32_t a) { return kernel::G<uint16_t>(a); }

// a rep's count of owners (a short) taken and dropped; dropped to 0 or below, the rep is freed (eax, ecx, edx as the
// free leaves them)
void Inc16(uint32_t a) { kernel::G<uint16_t>(a) = uint16_t(R16_script_string_ops(a) + 1); }

void DropRep(uint32_t rep) {
    kernel::G<uint16_t>(rep + 4) = uint16_t(R16_script_string_ops(rep + 4) - 1);
    if (int16_t(R16_script_string_ops(rep + 4)) <= 0) Raw_script_string_ops(kScrFree, {rep});
}
