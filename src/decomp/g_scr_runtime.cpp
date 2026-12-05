// The game's side of the script runtime: name hashes through the script interface, the script threads' handles,
// script memory (the small-block heap 0x0095f4a4 and the large heap 0x0095f4a0), the queued notifies without a
// handler and the team names.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include "kernel/memory.h"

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

// the same with an entity argument: the value {0x007f964c, 0, 0, *number}, and the handlers get the 16-byte argument
// {*number, 0, f, f} (f the script's 0x00922eb8) in the game's own frame
void G_NotifyWithEntity(uint32_t ent, uint32_t notify, uint32_t number) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    ctx.esp -= 0x10;
    const uint32_t arg = ctx.esp;
    uint32_t record = Method(kHeapAlloc, title_global<uint32_t>(kNotifyPool), {0x14, 0});
    if (record != 0) {
        uint32_t value = Method(kHeapAlloc, title_global<uint32_t>(kValuePool), {0x10, 0});
        if (value != 0) {
            at<uint32_t>(value, 4) = 0;
            at<uint32_t>(value, 8) = 0;
            at<uint32_t>(value, 0) = 0x007F964C;
            at<uint32_t>(value, 0x0C) = at<uint32_t>(number, 0);
        }
        at<uint32_t>(record, 0) = 0;
        at<uint32_t>(record, 4) = 0;
        at<uint32_t>(record, 8) = notify;
        at<uint32_t>(record, 0x0C) = at<uint32_t>(ent, 0x224);
        at<uint32_t>(record, 0x10) = value;
    }
    LinkNotify(record);
    const uint32_t f = title_global<uint32_t>(0x00922EB8);
    title_global<uint32_t>(arg + 8) = f;
    title_global<uint32_t>(arg + 0x0C) = f;
    title_global<uint32_t>(arg + 4) = 0;
    title_global<uint32_t>(arg) = at<uint32_t>(number, 0);
    X86Xmm& x = ctx.xmm[0];
    x.u[0] = f, x.u[1] = 0, x.u[2] = 0, x.u[3] = 0;  // the game's movss of f
    RunHandlers(ent, notify, arg);
    ctx.esp = entry;
}

// G_NotifyWithEntity on other's entity (edi) with ent's own number (+0x224) as the argument, in the game's frame
void G_NotifyWithOwnHandle(uint32_t ent, uint32_t notify) {
    X86Context& ctx = *t_ctx;
    Pushed number(at<uint32_t>(ent, 0x224));
    Call(0x000265A0, {notify, ctx.esp});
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

// G_EntityRunNotifyCallbacks: each of the block's six {notify, handler} pairs (+8) for the notify runs its handler
// (0x002f5d60: the value in eax, the handler in esi, the entity in ecx), then the parent block's (+0x38) with no
// value; whether any ran in al (the rest of eax as the game leaves it)
uint32_t G_EntityRunNotifyCallbacks(uint32_t block, uint32_t ent, uint32_t notify, uint32_t value) {
    uint8_t ran = 0;
    for (uint32_t i = 0; i < 6; i++) {
        const uint32_t pair = block + 0x0C + i * 8;
        if (at<uint32_t>(pair, uint32_t(-4)) != notify) continue;
        CallRegs(0x002F5D60, {{&X86Context::eax, value}, {&X86Context::ecx, ent}, {&X86Context::esi, at<uint32_t>(pair, 0)},
                              {&X86Context::edi, pair}, {&X86Context::ebp, ent}}, {});
        ran = 1;
    }
    const uint32_t parent = at<uint32_t>(block, 0x38);
    if (parent == 0) return ran;
    const uint32_t eax = CallRegs(0x002B6DE0, {{&X86Context::ecx, parent}, {&X86Context::ebp, ent}}, {ent, notify, 0});
    return (eax & ~0xFFu) | uint8_t(ran | uint8_t(eax));
}

// SmallHeap_Owns: whether the small-block heap holds block: one of its pools (count at +0, pool pointers from +4)
// spans it (the pool's first and last block at +0x18 and +0x1c, both included). The answer in al, the rest of eax the
// pool slot reached; ecx the last pool looked at, edx the block, as the game leaves them
uint32_t SmallHeap_Owns(uint32_t heap, uint32_t block) {
    X86Context& c = *t_ctx;
    const uint32_t count = at<uint32_t>(heap, 0);
    c.edx = count;
    uint32_t slot = heap + 4;
    const uint32_t end = heap + count * 4 + 4;
    if (slot == end) return slot & ~0xFFu;
    c.edx = block;
    for (; slot != end; slot += 4) {
        c.ecx = at<uint32_t>(slot, 0);
        if (block >= at<uint32_t>(c.ecx, 0x18) && block <= at<uint32_t>(c.ecx, 0x1C)) return (slot & ~0xFFu) | 1;
    }
    return slot & ~0xFFu;
}

// Heap_AllocFromHeap: size bytes at the alignment from the heap (thiscall): 0 when the heap's use (+0x488) would pass
// its limit (+0x484), else Heap_AllocAligned (0x00042af0) with the heap made current (Heap_SetCurrent 0x00042ca0)
// for the call and the previous one put back
uint32_t Heap_AllocFromHeap(uint32_t heap, uint32_t size, uint32_t align) {
    X86Context& c = *t_ctx;
    c.edx = at<uint32_t>(heap, 0x484);
    if (at<uint32_t>(heap, 0x488) + size > c.edx) return 0;
    const uint32_t previous = Call(0x00042CA0, {heap});
    const uint32_t block = Call(0x00042AF0, {align, size});
    Call(0x00042CA0, {previous});
    return block;
}

// SmallHeap_Alloc: a block of size bytes from the small-block heap (thiscall): unless nosmall, or the heap is closed
// (+0x39), the first pool (pointers from +4, their count at +0x24) whose block size (int16s from +0x28) fits and that
// has a free block (its count of free blocks +8, the free list +0x24) gives one (the free count less one, the most in
// use +0x14 raised to the blocks +4 less the free); else Z_Malloc (0x00042c50) unless +0x3a forbids it (0). The game
// keeps its place in the size list in nosmall's slot (arg1 here: that slot's address)
uint32_t SmallHeap_Alloc(uint32_t heap, uint32_t size, uint32_t arg1) {
    X86Context& c = *t_ctx;
    if (!at<uint8_t>(arg1, 0) && !at<uint8_t>(heap, 0x39) && int32_t(at<uint32_t>(heap, 0x24)) > 0) {
        uint32_t sizes = heap + 0x28;
        title_global<uint32_t>(arg1) = sizes;
        for (int32_t i = 0; i < int32_t(at<uint32_t>(heap, 0x24)); i++) {
            c.edx = uint32_t(int32_t(at<int16_t>(sizes, 0)));
            if (int32_t(uint16_t(size)) <= int32_t(c.edx)) {
                c.edx = at<uint32_t>(heap, 4 + uint32_t(i) * 4);
                if (at<uint32_t>(c.edx, 8) != 0 && at<uint32_t>(c.edx, 0x24) != 0) {
                    const uint32_t block = at<uint32_t>(c.edx, 0x24);
                    at<uint32_t>(c.edx, 0x24) = at<uint32_t>(block, 0);
                    const uint32_t result = block - 4;
                    const uint32_t free = at<uint32_t>(c.edx, 8) - 1;
                    at<uint32_t>(c.edx, 8) = free;
                    const uint32_t used = at<uint32_t>(c.edx, 4) - free;
                    const uint32_t most = at<uint32_t>(c.edx, 0x14);
                    at<uint32_t>(c.edx, 0x14) = most > used ? most : used;
                    if (result != 0) return result;
                }
            }
            sizes += 2;
            title_global<uint32_t>(arg1) = sizes;
        }
    }
    if (at<uint8_t>(heap, 0x3A)) return 0;
    return Call(0x00042C50, {0x10, size});
}

}  // namespace decomp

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

// the entity in edi, the notify and a pointer to the other entity's number on the stack (the function pops them)
DECOMP_FUNC(000265A0) {
    decomp::G_NotifyWithEntity(ctx.edi, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 12;
}

// the entity in eax, the notified entity in edi, the notify on the stack
DECOMP_FUNC(0024F570) {
    decomp::G_NotifyWithOwnHandle(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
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

// the block in ecx, then the entity, the notify and the value on the stack (ret 0xc)
DECOMP_FUNC(002B6DE0) {
    ctx.eax = decomp::G_EntityRunNotifyCallbacks(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0x0C;
}

// the heap in ecx, the block on the stack (ret 4)
DECOMP_FUNC(00044960) {
    ctx.eax = decomp::SmallHeap_Owns(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the heap in ecx, the size and nosmall on the stack (ret 8)
DECOMP_FUNC(00044850) {
    ctx.eax = decomp::SmallHeap_Alloc(ctx.ecx, decomp::Arg(ctx, 0), ctx.esp + 8);
    ctx.esp += 12;
}

// the heap in ecx, the size and the alignment on the stack (ret 8)
DECOMP_FUNC(00042DE0) {
    ctx.eax = decomp::Heap_AllocFromHeap(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 12;
}
