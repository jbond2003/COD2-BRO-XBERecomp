// qcommon / common: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include <cmath>
#include "decomp/regs.h"
#include "decomp/decomp.h"
#include <cstdio>
#include <string>
#include <bit>

// ---- from ai_game_small3.cpp ----
// Small actor, sentient, path, player, vehicle and game entity helpers, decompiled from drafts of tools/decomp/draft.py and checked against the original with made-up cases
// (tools/decomp/tests/ai_game_small3.h).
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

}  // namespace
}  // namespace
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// Cmd_DropWeapon_f (002694E0): drop the current weapon (Drop_Weapon, event 0x97) when 0x00955184 and cheats are
// set.
static void Cmd_DropWeapon_f(X86Context& c) {
    c.eax = R32(0x955184u);  // 002694E0 mov eax, [0x00955184]
    if (c.eax == 0) goto loc_0026951C;  // 002694E7 jz 0x0026951C
    c.eax = R32(0x954F34u);  // 002694E9 mov eax, [0x00954F34]
    if (c.eax == 0) goto loc_0026951C;  // 002694F0 jz 0x0026951C
    Push(c, c.edi);  // 002694F2 push edi
    c.edi = R32(c.esp + 0x8u);  // 002694F3 mov edi, [esp+0x08]
    c.eax = uint32_t(R8(c.edi + 0x3u));  // 002694F7 movzx eax, byte ptr [edi+0x03]
    Push(c, 0x0u);  // 002694FB push 0x00
    Push(c, c.eax);  // 002694FD push eax
    CallAt(c, 0x00268350, 0x00269503);  // 002694FE call 0x00268350
    c.esp = c.esp + 0x8u;  // 00269503 add esp, 0x08
    if (c.eax != 0) {  // 00269508 jz 0x0026951B
        Push(c, 0x0u);  // 0026950A push 0x00
        Push(c, 0x97u);  // 0026950C push 0x97
        c.eax = c.edi;  // 00269511 mov eax, edi
        CallAt(c, 0x002A80B0, 0x00269518);  // 00269513 call 0x002A80B0
        c.esp = c.esp + 0x8u;  // 00269518 add esp, 0x08
    }
    c.edi = Pop(c);  // 0026951B pop edi
loc_0026951C:
    return Ret(c);  // 0026951C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002694E0) { decomp::exact::Cmd_DropWeapon_f(ctx); }
namespace decomp::exact {
// Cmd_Kill_f (00269520): "kill": unless 0x0095bf9c, health 0, flag bit 0 cleared, player_die (mod 0x15, damage
// 100000).
static void Cmd_Kill_f(X86Context& c) {
    c.eax = R32(0x95BF9Cu);  // 00269520 mov eax, [0x0095BF9C]
    c.ecx = 0u;  // 00269525 xor ecx, ecx
    if (c.eax == c.ecx) {  // 00269529 jnz 0x00269566
        c.eax = R32(c.esp + 0x4u);  // 0026952B mov eax, [esp+0x04]
        c.edx = R32(c.eax + 0x2A4u);  // 0026952F mov edx, [eax+0x2A4]
        Push(c, c.ecx);  // 00269535 push ecx
        Push(c, c.ecx);  // 00269536 push ecx
        Push(c, c.ecx);  // 00269537 push ecx
        Push(c, c.ecx);  // 00269538 push ecx
        Push(c, 0x15u);  // 00269539 push 0x15
        Push(c, 0x186A0u);  // 0026953B push 0x186A0
        c.edx = c.edx & 0xFFFFFFFEu;  // 00269540 and edx, 0xFFFFFFFE
        Push(c, c.eax);  // 00269543 push eax
        W32(c.eax + 0x2A4u, c.edx);  // 00269544 mov [eax+0x2A4], edx
        c.edx = R32(c.eax + 0x23Cu);  // 0026954A mov edx, [eax+0x23C]
        Push(c, c.eax);  // 00269550 push eax
        W32(c.eax + 0x350u, c.ecx);  // 00269551 mov [eax+0x350], ecx
        Push(c, c.eax);  // 00269557 push eax
        W32(c.edx + 0x100u, c.ecx);  // 00269558 mov [edx+0x100], ecx
        CallAt(c, 0x00269450, 0x00269563);  // 0026955E call 0x00269450
        c.esp = c.esp + 0x24u;  // 00269563 add esp, 0x24
    }
    return Ret(c);  // 00269566 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00269520) { decomp::exact::Cmd_Kill_f(ctx); }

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

// Cmd_PakRender_f (0028CD40)
void Cmd_PakRender_f(X86Context& c) {
    c.eax = R32(0x95F638u);
    c.ecx = R32(c.eax);
    c.edx = R32(c.eax);
    c.ecx = ~c.ecx;
    c.ecx = c.ecx ^ c.edx;
    c.ecx = c.ecx & 0x1u;
    c.edx = c.edx ^ c.ecx;
    W32(c.eax, c.edx);
    return Ret(c);
}

// HeapAllocator_Free (00293020): (HeapAllocator vtable slot 2; the second argument unused): Heap_FreeIn(the heap
// at +8, mem).
void HeapAllocator_Free(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.eax);
    c.ecx = c.ecx + 0x8u;
    Push(c, c.ecx);
    CallAt(c, 0x00042710, 0x0029302E);
    c.esp = c.esp + 0x8u;
    return Ret(c, 0x8);
}

// HeapAllocator_Alloc (00293040): (vtable 0x008376c4 +0x04, ret 4): null when +0x490 + size exceeds 1 MB, else
// Heap_AllocAligned(16, size) in the allocator's heap (+8 made current, the previous one restored).
void HeapAllocator_Alloc(X86Context& c) {
    c.eax = R32(c.ecx + 0x490u);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x8u);
    c.eax = c.eax + c.edi;
    if (c.eax > 0x100000u) {
        c.eax = 0u;
        c.edi = Pop(c);
        return Ret(c, 0x4);
    }
    c.ecx = c.ecx + 0x8u;
    Push(c, c.esi);
    Push(c, c.ecx);
    CallAt(c, 0x00042CA0, 0x00293064);
    Push(c, c.edi);
    Push(c, 0x10u);
    c.esi = c.eax;
    CallAt(c, 0x00042AF0, 0x0029306E);
    Push(c, c.esi);
    c.edi = c.eax;
    CallAt(c, 0x00042CA0, 0x00293076);
    c.esp = c.esp + 0x10u;
    c.esi = Pop(c);
    c.eax = c.edi;
    c.edi = Pop(c);
    return Ret(c, 0x4);
}

// SCR_UpdateLoadingIconForced (00299780)
void SCR_UpdateLoadingIconForced(X86Context& c) {
    Push(c, c.ebx);
    SetLow8(c.ebx, 0x1u);
    CallAt(c, 0x00298170, 0x00299788);
    c.ebx = Pop(c);
    return Ret(c);
}

}  // namespace
}  // namespace
DECOMP_FUNC(0028CD40) { decomp::Cmd_PakRender_f(ctx); }
DECOMP_FUNC(00293020) { decomp::HeapAllocator_Free(ctx); }
DECOMP_FUNC(00293040) { decomp::HeapAllocator_Alloc(ctx); }
DECOMP_FUNC(00299780) { decomp::SCR_UpdateLoadingIconForced(ctx); }
namespace decomp::exact {
// Cvar_SetFromCvar_f (0029E380): "setfromcvar <name> <cvar>" (exactly two arguments): Cvar_Set2(name, the other
// cvar's value or "", 0).
static void Cvar_SetFromCvar_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (R32(0x934248u) != 0x3u) goto loc_0029E3C5;  // 0029E387 jnz 0x0029E3C5
    c.eax = R32(0x92DF98u);  // 0029E389 mov eax, [0x0092DF98]
    Push(c, c.eax);  // 0029E38E push eax
    CallAt(c, 0x00299710, 0x0029E394);  // 0029E38F call 0x00299710
    c.esp = c.esp + 0x4u;  // 0029E394 add esp, 0x04
    if (c.eax == 0) {  // 0029E399 jnz 0x0029E3A2
        c.eax = 0x82DFEBu;  // 0029E39B mov eax, 0x82DFEB
        goto loc_0029E3A5;  // 0029E3A0 jmp 0x0029E3A5
    }
    c.eax = R32(c.eax + 0x4u);  // 0029E3A2 mov eax, [eax+0x04]
loc_0029E3A5:
    ua = R32(0x934248u); ub = 0x1u;
    c.ecx = 0x82DFEBu;  // 0029E3AC mov ecx, 0x82DFEB
    if (ua > ub) {  // 0029E3B1 jbe 0x0029E3B9
        c.ecx = R32(0x92DF94u);  // 0029E3B3 mov ecx, [0x0092DF94]
    }
    Push(c, 0x0u);  // 0029E3B9 push 0x00
    Push(c, c.eax);  // 0029E3BB push eax
    Push(c, c.ecx);  // 0029E3BC push ecx
    CallAt(c, 0x0029C030, 0x0029E3C2);  // 0029E3BD call 0x0029C030
    c.esp = c.esp + 0xCu;  // 0029E3C2 add esp, 0x0C
loc_0029E3C5:
    return Ret(c);  // 0029E3C5 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029E380) { decomp::exact::Cvar_SetFromCvar_f(ctx); }

// ---- from cmd_buf.cpp ----
// The command buffers: the console's command text run a line at a time (Cbuf_Execute), the second buffer that the
// game fills for the server side and its line runner.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx as the game leaves them, the 4 KB line
// buffers sit in the game's frames, and calls are made at the game's stack depth with the game's return addresses.
namespace decomp {
namespace {

// a call into recompiled code from the game's esp: every register as the game has it and left as the callee leaves
// it; the arguments pushed are taken off again. `ret` is the game's own return address
uint32_t Raw(uint32_t fn, std::initializer_list<uint32_t> args, uint32_t ret) {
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

uint32_t R32_cmd_buf(uint32_t a) { return kernel::R32(a); }
void W32_cmd_buf(uint32_t a, uint32_t v) { kernel::W32(a, v); }
uint8_t R8_cmd_buf(uint32_t a) { return kernel::G<uint8_t>(a); }
void W8_cmd_buf(uint32_t a, uint8_t v) { kernel::G<uint8_t>(a) = v; }

constexpr uint32_t kChkStk = 0x001F0FB0;   // _chkstk
constexpr uint32_t kMemmove = 0x001EF0C0;  // memmove(dst, src, n)

// push ebp; mov ebp, esp; and esp, -8; _chkstk(0x1000); push ebx; push ebp; push esi; push edi: what the probe
// leaves (its return address at both ends of the 4 KB, ecx saved under the aligned top, eax its return address),
// the registers pushed; esp at the last push, ebp at the frame. Returns the 4 KB line buffer (esp + 0x10)
uint32_t LineFrame(X86Context& c, uint32_t probe_ret) {
    const uint32_t frame = c.esp - 4;
    W32_cmd_buf(frame, c.ebp);
    c.ebp = frame;
    const uint32_t aligned = frame & ~7u;
    W32_cmd_buf(aligned - 4, probe_ret);
    W32_cmd_buf(aligned - 8, c.ecx);
    const uint32_t low = aligned - 0x1000;
    W32_cmd_buf(low - 4, probe_ret);
    c.eax = probe_ret;
    W32_cmd_buf(low - 4, c.ebx);
    W32_cmd_buf(low - 8, c.ebp);
    W32_cmd_buf(low - 12, c.esi);
    W32_cmd_buf(low - 16, c.edi);
    c.esp = low - 16;
    return low;
}

// pop edi; pop esi; pop ebp; pop ebx; mov esp, ebp; pop ebp; ret
void LineFrameEnd(X86Context& c) {
    c.edi = R32_cmd_buf(c.esp);
    c.esi = R32_cmd_buf(c.esp + 4);
    const uint32_t frame = R32_cmd_buf(c.esp + 8);
    c.ebx = R32_cmd_buf(c.esp + 12);
    c.ebp = R32_cmd_buf(frame);
    c.esp = frame + 8;
}

// the next line of a command buffer (text at ebp, edx bytes): up to the first ';' outside quotes or line end (at
// most 0xfff bytes), copied into buf as a C string; the rest moved to the buffer's start, its size written to
// `cursize`. ebx counts the quotes from the value it has (the scan's register)
void TakeLine(X86Context& c, uint32_t buf, uint32_t cursize, uint32_t memmove_ret, bool server) {
    c.eax = 0;
    if (int32_t(c.edx) > 0) {
        do {
            const uint8_t ch = R8_cmd_buf(c.eax + c.ebp);
            c.ecx = (c.ecx & 0xFFFFFF00u) | ch;
            if (ch == 0x22) c.ebx++;
            if ((c.ebx & 1) == 0 && ch == 0x3B) break;
            if (ch == 0x0A || ch == 0x0D) break;
            c.eax++;
        } while (int32_t(c.eax) < int32_t(c.edx));
    }
    if (int32_t(c.eax) >= 0xFFF) c.eax = 0xFFF;
    // mov ecx, eax; mov ebx, ecx; rep movsd; rep movsb
    c.ebx = c.eax;
    for (uint32_t i = 0; i < c.eax; i++) W8_cmd_buf(buf + i, R8_cmd_buf(c.ebp + i));
    c.esi = c.ebp + c.eax;
    c.edi = buf + c.eax;
    c.ecx = 0;
    if (!server) c.ebx = 0;
    W8_cmd_buf(buf + c.eax, 0);
    if (c.eax == c.edx) {
        W32_cmd_buf(cursize, 0);
        return;
    }
    c.eax++;
    c.edx -= c.eax;
    c.eax += c.ebp;
    W32_cmd_buf(cursize, c.edx);
    Raw(kMemmove, {c.ebp, c.eax, c.edx}, memmove_ret);
}
}  // namespace

// Cbuf_Execute: while the command buffer (text 0x929c10, size 0x929c18) holds text, its next line is taken off and
// run by Cmd_ExecuteString (0x2b1eb0, eax the line). Nothing runs while the server runs (com_sv_running, 0x93fcf0,
// +0x20) with 0x92f548 set
void Cbuf_Execute(X86Context& c) {
    const uint32_t buf = LineFrame(c, 0x002BA760);
    c.eax = R32_cmd_buf(0x0093FCF0);
    c.ebx = 0;
    if (!(c.eax != 0 && R32_cmd_buf(c.eax + 0x20) != 0 && R32_cmd_buf(0x0092F548) != 0)) {
        c.edx = R32_cmd_buf(0x00929C18);
        while (c.edx != 0) {
            c.ebp = R32_cmd_buf(0x00929C10);
            TakeLine(c, buf, 0x00929C18, 0x002BA809, false);
            c.eax = buf;
            Raw(0x002B1EB0, {}, 0x002BA815);
            c.edx = R32_cmd_buf(0x00929C18);
        }
    }
    LineFrameEnd(c);
}

// Cmd_ExecuteServerString (ebx the line): tokenized (0x2aa8b0); a command of the list at 0x929b04 named argv(0)
// (compared by 0x441c0 to 99999 characters) is moved to the list's front and its function run; a cvar of that name
// (0x299710) takes argv(1) as its value (Cvar_Set2) when there is one; otherwise the game (VM_Call 0x2a84e0, its
// console command, with the game VM 0x947704 loaded and 0x93f7f8) or, with the server running in state 2, the server
// game (0x95f50c, call 0x0c) may take it; anything else not starting with '-' or '+' goes to the server as a reliable
// command (0x2ab8d0: the whole line, or argv(0) alone) while 0x92bdf0 is set
void Cmd_ExecuteServerString(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t text = c.ebx;
    c.esp = esp0 - 4;
    W32_cmd_buf(c.esp, 0);
    c.eax = text;
    W32_cmd_buf(0x00927F50, text);
    Raw(0x002AA8B0, {}, 0x002C614F);
    c.eax = R32_cmd_buf(0x00934248);
    c.esp = esp0;
    if (c.eax == 0) {
        c.esp = esp0 + 4;
        return;
    }
    const uint32_t esi0 = c.esi, edi0 = c.edi;
    W32_cmd_buf(esp0 - 4, c.esi);
    W32_cmd_buf(esp0 - 8, c.edi);
    c.esp = esp0 - 8;
    auto done = [&]() {
        c.esi = esi0;
        c.edi = edi0;
        c.esp = esp0 + 4;
    };
    c.eax = R32_cmd_buf(0x00929B04);
    c.edi = 0x00929B04;
    if (c.eax != 0) {
        do {
            c.ecx = R32_cmd_buf(0x0092DF90);
            c.esi = R32_cmd_buf(c.edi);
            c.eax = R32_cmd_buf(c.esi + 4);
            if (c.ecx != 0 && c.eax != 0) {
                Raw(0x000441C0, {c.ecx, c.eax, 0x1869F}, 0x002C618F);
                if (c.eax == 0) {
                    // found: to the front of the list, its function run (a command without one goes on as below)
                    c.eax = R32_cmd_buf(c.esi);
                    W32_cmd_buf(c.edi, c.eax);
                    c.ecx = R32_cmd_buf(0x00929B04);
                    W32_cmd_buf(c.esi, c.ecx);
                    W32_cmd_buf(0x00929B04, c.esi);
                    c.esi = R32_cmd_buf(c.esi + 8);
                    if (c.esi != 0) {
                        Raw(c.esi, {}, 0x002C6205);
                        done();
                        return;
                    }
                    break;
                }
            }
            c.edi = c.esi;
        } while (R32_cmd_buf(c.esi) != 0);
    }
    c.eax = R32_cmd_buf(0x00934248) != 0 ? R32_cmd_buf(0x0092DF90) : 0x0082DFEB;
    Raw(0x00299710, {c.eax}, 0x002C61B6);
    if (c.eax != 0) {
        c.ecx = R32_cmd_buf(0x00934248);
        if (c.ecx != 1) {
            c.ecx = c.ecx > 1 ? R32_cmd_buf(0x0092DF94) : 0x0082DFEB;
            c.edx = R32_cmd_buf(c.eax);
            Raw(0x0029C030, {c.edx, c.ecx, 0}, 0x002C61E4);
        }
        done();
        return;
    }
    c.eax = R32_cmd_buf(0x00947704);
    if (c.eax != 0) {
        c.ecx = R32_cmd_buf(c.eax + 0x20);
        if (c.ecx != 0) {
            c.edx = R32_cmd_buf(0x0093F7F8);
            if (c.edx != 0) {
                Raw(0x002A84E0, {2}, 0x002C6229);
                if (c.eax != 0) {
                    done();
                    return;
                }
            }
        }
    }
    c.eax = R32_cmd_buf(0x0093FCF0);
    if (c.eax != 0) {
        c.ecx = R32_cmd_buf(c.eax + 0x20);
        if (c.ecx != 0 && R32_cmd_buf(0x00964CD4) == 2) {
            c.edx = R32_cmd_buf(0x0095F50C);
            Raw(0x002A84E0, {0x0C}, 0x002C6256);
            if (c.eax != 0) {
                done();
                return;
            }
        }
    }
    c.ecx = R32_cmd_buf(0x00934248);
    if (c.ecx == 0) {
        c.eax = 0x0082DFEB;
    } else {
        c.eax = R32_cmd_buf(0x0092DF90);
        if (R8_cmd_buf(c.eax) == 0x2D) {
            done();
            return;
        }
    }
    c.edx = R32_cmd_buf(0x0092BDF0);
    if (c.edx != 0 && R8_cmd_buf(c.eax) != 0x2B) {
        Raw(0x002AB8D0, {int32_t(c.ecx) > 1 ? text : c.eax}, int32_t(c.ecx) > 1 ? 0x002C6292 : 0x002C629E);
    }
    done();
}

// Cbuf_ExecuteServer: while the server command buffer (text 0x935328, size 0x935330) holds text and no wait is
// pending (0x929bfc, counted down by one instead), its next line is taken off and run by Cmd_ExecuteServerString;
// then the console's buffer runs (Cbuf_Execute)
void Cbuf_ExecuteServer(X86Context& c) {
    c.edx = R32_cmd_buf(0x00935330);
    const uint32_t buf = LineFrame(c, 0x002C62C0);
    if (c.edx != 0) {
        for (;;) {
            c.eax = R32_cmd_buf(0x00929BFC);
            if (c.eax != 0) {
                W32_cmd_buf(0x00929BFC, c.eax - 1);
                break;
            }
            c.ebp = R32_cmd_buf(0x00935328);
            c.ebx = 0;
            TakeLine(c, buf, 0x00935330, 0x002C6359, true);
            c.ebx = buf;
            Raw(0x002C6140, {}, 0x002C6365);
            c.edx = R32_cmd_buf(0x00935330);
            if (c.edx == 0) {
                Raw(0x002BA750, {}, 0x002C6378);
                LineFrameEnd(c);
                return;
            }
        }
    }
    Raw(0x002BA750, {}, 0x002C638B);
    LineFrameEnd(c);
}
}  // namespace

DECOMP_FUNC(002BA750) {
    decomp::Cbuf_Execute(ctx);
}
DECOMP_FUNC(002C6140) {
    decomp::Cmd_ExecuteServerString(ctx);
}
DECOMP_FUNC(002C62B0) {
    decomp::Cbuf_ExecuteServer(ctx);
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

uint32_t Raw_core_regs(uint32_t fn, std::initializer_list<uint32_t> args, uint32_t ret) {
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
void W32_core_regs(uint32_t a, uint32_t v) { kernel::W32(a, v); }
uint8_t R8_core_regs(uint32_t a) { return kernel::G<uint8_t>(a); }
uint32_t SetLow(uint32_t reg, uint8_t b) { return (reg & ~0xFFu) | b; }

// String_HashNoCase (eax the string): rotate-left-5 xor hash of its characters, upper case ones folded to lower case
// (the C library's isupper/tolower)
void String_HashNoCase(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t esi0 = c.esi, edi0 = c.edi;
    W32_core_regs(esp0 - 4, c.esi);
    c.esi = c.eax;
    c.eax = SetLow(c.eax, R8_core_regs(c.esi));
    W32_core_regs(esp0 - 8, c.edi);
    c.edi = 0;
    c.esp = esp0 - 8;
    if (c.eax & 0xFF) {
        do {
            c.eax = R8_core_regs(c.esi);
            Raw_core_regs(0x001EEF49, {c.eax}, 0x00024459);
            if (c.eax != 0) {
                c.ecx = R8_core_regs(c.esi);
                Raw_core_regs(0x001EED48, {c.ecx}, 0x00024469);
            } else {
                c.eax = SetLow(c.eax, R8_core_regs(c.esi));
            }
            c.edx = c.edi >> 27;
            c.edi <<= 5;
            c.edx |= c.edi;
            c.eax &= 0xFF;
            c.edx ^= c.eax;
            c.eax = SetLow(c.eax, R8_core_regs(c.esi + 1));
            c.esi++;
            c.edi = c.edx;
        } while (c.eax & 0xFF);
    }
    c.eax = c.edi;
    c.edi = edi0, c.esi = esi0;
    c.esp = esp0;
}
}  // namespace
}  // namespace
// the string in eax
DECOMP_FUNC(00024440) {
    decomp::String_HashNoCase(ctx);
    decomp::ReturnCdecl(ctx);
}

// ---- from core_small.cpp ----
// Small core helpers: the compiler's array constructor and destructor loops, scalar deleting destructors of a few
// classes, flag setters, the forwarding of a call through an object's vtable, a pointer table walk, a string copy
// and a sort comparison.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx and the SSE registers as the game leaves
// them, pushes land where the game's do, and calls are made at the game's stack depth with its return addresses.
namespace decomp {
namespace {

uint32_t R32_core_small(uint32_t a) { return kernel::R32(a); }
uint8_t R8_core_small(uint32_t a) { return kernel::G<uint8_t>(a); }
void W8_core_small(uint32_t a, uint8_t v) { kernel::G<uint8_t>(a) = v; }
void SetLow8_core_small(uint32_t& r, uint8_t v) { r = (r & 0xFFFFFF00u) | v; }
}  // namespace

// Q_strcpy (dst, src): src copied into dst with its terminator (eax ends past it, edx dst - src)
void Q_strcpy(X86Context& c) {
    c.eax = R32_core_small(c.esp + 8);
    c.edx = R32_core_small(c.esp + 4) - c.eax;
    uint8_t ch;
    do {
        ch = R8_core_small(c.eax);
        SetLow8_core_small(c.ecx, ch);
        W8_core_small(c.edx + c.eax, ch);
        c.eax++;
    } while (ch != 0);
}

}  // namespace
DECOMP_FUNC(00248830) {
    decomp::Q_strcpy(ctx);
    decomp::ReturnCdecl(ctx);
}
namespace decomp::exact {
// CompareByY (a, b): -1 when b's +4 is above a's, else 1 (a qsort comparison)
static void CompareByY(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002AA110 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 002AA114 mov ecx, [esp+0x04]
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 002AA118 movss xmm0, dword ptr [eax+0x04]
    if (c.xmm[0].f[0] > F(c.ecx + 0x4u)) {  // 002AA121 jbe 0x002AA127
        c.eax = c.eax | 0xFFFFFFFFu;  // 002AA123 or eax, 0xFFFFFFFF
        return Ret(c);  // 002AA126 ret
    }
    c.eax = 0x1u;  // 002AA127 mov eax, 0x01
    return Ret(c);  // 002AA12C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA110) { decomp::exact::CompareByY(ctx); }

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

// Mem_AllocPhysicalPools: the physical memory pools made (0x232b000 bytes contiguous and 0x3ac000 write-combined) and their bounds kept at 0x901af0..0x901b10
void Mem_AllocPhysicalPools(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 00043FB0 sub esp, 0x20
    c.eax = c.esp;  // 00043FB3 lea eax, [esp]
    Push(c, c.eax);  // 00043FB6 push eax
    CallAt(c, 0x001E7C35, 0x00043FBC);  // 00043FB7 call 0x001E7C35
    Push(c, 0x4u);  // 00043FBC push 0x04
    Push(c, 0x1000u);  // 00043FBE push 0x1000
    Push(c, 0xFFFFFFFFu);  // 00043FC3 push 0xFFFFFFFF
    Push(c, 0x232B000u);  // 00043FC5 push 0x232B000
    W32(0x901AFCu, 0xFFFFFFFFu);  // 00043FCA mov dword ptr [0x00901AFC], 0xFFFFFFFF
    W32(0x901B00u, 0xFFFFFFFFu);  // 00043FD4 mov dword ptr [0x00901B00], 0xFFFFFFFF
    W32(0x901B04u, 0x0u);  // 00043FDE mov dword ptr [0x00901B04], 0x00
    W32(0x901AF8u, 0x232B000u);  // 00043FE8 mov dword ptr [0x00901AF8], 0x232B000
    CallAt(c, 0x001E763A, 0x00043FF7);  // 00043FF2 call 0x001E763A
    c.ecx = R32(0x901AF8u);  // 00043FF7 mov ecx, [0x00901AF8]
    Push(c, 0x404u);  // 00043FFD push 0x404
    Push(c, 0x1000u);  // 00044002 push 0x1000
    W32(0x901AF0u, c.eax);  // 00044007 mov [0x00901AF0], eax
    Push(c, 0xFFFFFFFFu);  // 0004400C push 0xFFFFFFFF
    c.eax = c.eax + c.ecx;  // 0004400E add eax, ecx
    Push(c, 0x3AC000u);  // 00044010 push 0x3AC000
    W32(0x901AF4u, c.eax);  // 00044015 mov [0x00901AF4], eax
    W32(0x901B10u, 0x3AC000u);  // 0004401A mov dword ptr [0x00901B10], 0x3AC000
    CallAt(c, 0x001E763A, 0x00044029);  // 00044024 call 0x001E763A
    c.edx = R32(0x901B10u);  // 00044029 mov edx, [0x00901B10]
    W32(0x901B08u, c.eax);  // 0004402F mov [0x00901B08], eax
    c.eax = c.eax + c.edx;  // 00044034 add eax, edx
    W32(0x901B0Cu, c.eax);  // 00044036 mov [0x00901B0C], eax
    c.esp = c.esp + 0x20u;  // 0004403B add esp, 0x20
    return Ret(c);  // 0004403E ret
}

// Mem_FindStackTop: the stack's 64 KB pages walked up while they are mapped (0x1e76c0); the bounds kept at 0x9098f0
void Mem_FindStackTop(X86Context& c) {
    Push(c, c.ecx);  // 00093A10 push ecx
    c.eax = c.esp;  // 00093A11 lea eax, [esp]
    c.eax = c.eax & 0xFFFF0000u;  // 00093A14 and eax, 0xFFFF0000
    Push(c, c.eax);  // 00093A19 push eax
    W32(0x9098F0u, c.eax);  // 00093A1A mov [0x009098F0], eax
    W32(0x9098F4u, c.eax);  // 00093A1F mov [0x009098F4], eax
    CallAt(c, 0x001E76C0, 0x00093A29);  // 00093A24 call 0x001E76C0
    // test al, 0x04
    if (int8_t(((c.eax & 0xFF) & 0x4u)) != 0) {  // 00093A2B jz 0x00093A49
        // lea ecx, [ecx]: no change
        do {
            c.eax = R32(0x9098F4u);  // 00093A30 mov eax, [0x009098F4]
            c.eax = c.eax + 0x10000u;  // 00093A35 add eax, 0x10000
            Push(c, c.eax);  // 00093A3A push eax
            W32(0x9098F4u, c.eax);  // 00093A3B mov [0x009098F4], eax
            CallAt(c, 0x001E76C0, 0x00093A45);  // 00093A40 call 0x001E76C0
            // test al, 0x04
        } while (int8_t(((c.eax & 0xFF) & 0x4u)) != 0);  // 00093A47 jnz 0x00093A30
    }
    c.ecx = Pop(c);  // 00093A49 pop ecx
    return Ret(c);  // 00093A4A ret
}

// Mem_AlignedFreeCall: the argument freed (0x939b0) (ret 4)
void Mem_AlignedFreeCall(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00094140 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00094144 push eax
    CallAt(c, 0x000939B0, 0x0009414A);  // 00094145 call 0x000939B0
    c.ecx = Pop(c);  // 0009414A pop ecx
    return Ret(c, 0x4);  // 0009414B ret 0x04
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_HOOKED_FUNC(00043FB0) { Mem_AllocPhysicalPools(ctx); }
DECOMP_FUNC(00093A10) { Mem_FindStackTop(ctx); }
DECOMP_FUNC(00094140) { Mem_AlignedFreeCall(ctx); }

// ---- from eng_small2.cpp ----
// Small engine functions, second batch: handle lookups, the heap, renderer resources (vertex buffers, textures,
// render targets, meshes, shader lists), resource release passes and effect pools.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// Z_MallocThunk: a jump to Z_Malloc (0x42cb0)
void Z_MallocThunk(X86Context& c) {
    return Jump(c, 0x00042CB0);  // 00042C10 jmp 0x00042CB0
}

// Heap_Alloc16Thunk: a jump to 0x42af0 (the heap allocator)
void Heap_Alloc16Thunk(X86Context& c) {
    return Jump(c, 0x00042AF0);  // 00042C50 jmp 0x00042AF0
}

// Heap_Alloc16Thunk2: the same jump to 0x42af0
void Heap_Alloc16Thunk2(X86Context& c) {
    return Jump(c, 0x00042AF0);  // 00042C60 jmp 0x00042AF0
}

// nglAllocFrameGpuThunk: a jump to Mem_AlignedAlloc (0x93950)
void nglAllocFrameGpuThunk(X86Context& c) {
    return Jump(c, 0x00093950);  // 00066AF0 jmp 0x00093950
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(00042C10) { Z_MallocThunk(ctx); }
DECOMP_FUNC(00042C50) { Heap_Alloc16Thunk(ctx); }
DECOMP_FUNC(00042C60) { Heap_Alloc16Thunk2(ctx); }
DECOMP_FUNC(00066AF0) { nglAllocFrameGpuThunk(ctx); }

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

// Sys_ReturnFalse_293080 (00293080): returns false in al
void Sys_ReturnFalse_293080(X86Context& c) {
    SetLow8(c.eax, 0u);
    return Ret(c);
}

// Sys_EmptyStub_2930B0 (002930B0): does nothing (ret 4)
void Sys_EmptyStub_2930B0(X86Context& c) {
    return Ret(c, 0x4);
}

// Sys_ReturnFalse_293110 (00293110): returns false in al
void Sys_ReturnFalse_293110(X86Context& c) {
    SetLow8(c.eax, 0u);
    return Ret(c);
}

// Com_EmptyStub_296770 (00296770): does nothing
void Com_EmptyStub_296770(X86Context& c) {
    return Ret(c);
}

// Com_ErrorTest_f (00297090): the error test command: a drop error with developer above 1, else a fatal error
void Com_ErrorTest_f(X86Context& c) {
    if (int32_t(R32(0x934248u)) > int32_t(0x1u)) {
        Push(c, 0x837D08u);
        Push(c, 0x1u);
        CallAt(c, 0x002938F0, 0x002970A5);
        c.esp = c.esp + 0x8u;
        return Ret(c);
    }
    Push(c, 0x837CF0u);
    Push(c, 0x0u);
    CallAt(c, 0x002938F0, 0x002970B5);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// RcString_MakeUnique (0029BDD0): a reference-counted string made unique: a copy allocated and the old reference
// dropped when it is shared (in: EDI)
void RcString_MakeUnique(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = R32(c.edi);
    c.eax = R32(c.esi + 0x4u);
    c.ebx = 0u;
    if (c.eax == c.ebx) goto loc_0029BE4E;
    ua = c.esi; ub = c.ebx;
    Push(c, c.ebp);
    if (ua != ub) {
        c.ebp = R32(c.esi);
        goto loc_0029BDE8;
    }
    c.ebp = 0u;
loc_0029BDE8:
    Push(c, 0x10u);
    CallAt(c, 0x00042C10, 0x0029BDEF);
    c.esp = c.esp + 0x4u;
    if (c.eax != c.ebx) {
        W32(c.eax, c.ebx);
        W32(c.eax + 0x4u, c.ebx);
        W32(c.eax + 0x8u, c.ebx);
        W32(c.eax + 0xCu, c.ebx);
        goto loc_0029BE05;
    }
    c.eax = 0u;
loc_0029BE05:
    Push(c, 0x0u);
    c.ebx = c.ebp + 0x1u;
    Push(c, c.ebx);
    c.ecx = c.edi;
    W32(c.edi, c.eax);
    CallAt(c, 0x0029E2D0, 0x0029BE14);
    c.eax = R32(c.esi + 0x8u);
    c.ecx = R32(c.edi);
    c.edx = R32(c.ecx + 0x8u);
    Push(c, c.ebx);
    Push(c, c.eax);
    Push(c, c.edx);
    CallAt(c, 0x001EED80, 0x0029BE24);
    c.eax = R32(c.edi);
    W32(c.eax, c.ebp);
    c.eax = R32(c.esi + 0x4u);
    c.esp = c.esp + 0xCu;
    c.eax = c.eax - 1u;
    ua = c.eax;
    W32(c.esi + 0x4u, c.eax);
    c.ebp = Pop(c);
    if (int32_t(ua) >= 0) goto loc_0029BE4E;
    c.eax = R32(c.esi + 0x8u);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x0029BE42);
        c.esp = c.esp + 0x4u;
    }
    Push(c, c.esi);
    CallAt(c, 0x000428D0, 0x0029BE4B);
    c.esp = c.esp + 0x4u;
loc_0029BE4E:
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// Com_EmptyStub_2A8190 (002A8190): does nothing (ret 4)
void Com_EmptyStub_2A8190(X86Context& c) {
    return Ret(c, 0x4);
}

// Com_SetFlag93FCD0 (002A8870): sets the byte flag 0x93FCD0
void Com_SetFlag93FCD0(X86Context& c) {
    W8(0x93FCD0u, uint8_t(0x1u));
    return Ret(c);
}

// Com_EmptyStub_2A8880 (002A8880): does nothing
void Com_EmptyStub_2A8880(X86Context& c) {
    return Ret(c);
}

// Com_EmptyStub_2AA000 (002AA000): does nothing
void Com_EmptyStub_2AA000(X86Context& c) {
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00293080) { decomp::Sys_ReturnFalse_293080(ctx); }
DECOMP_FUNC(002930B0) { decomp::Sys_EmptyStub_2930B0(ctx); }
DECOMP_FUNC(00293110) { decomp::Sys_ReturnFalse_293110(ctx); }
namespace decomp::exact {
// Sys_EmptyStub_293810 (00293810): does nothing
static void Sys_EmptyStub_293810(X86Context& c) {
    return Ret(c);  // 00293810 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293810) { decomp::exact::Sys_EmptyStub_293810(ctx); }
namespace decomp::exact {
// Sys_EmptyStub_293820 (00293820): does nothing
static void Sys_EmptyStub_293820(X86Context& c) {
    return Ret(c);  // 00293820 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293820) { decomp::exact::Sys_EmptyStub_293820(ctx); }
DECOMP_FUNC(00296770) { decomp::Com_EmptyStub_296770(ctx); }
DECOMP_FUNC(00297090) { decomp::Com_ErrorTest_f(ctx); }
DECOMP_FUNC(0029BDD0) { decomp::RcString_MakeUnique(ctx); }
DECOMP_FUNC(002A8190) { decomp::Com_EmptyStub_2A8190(ctx); }
DECOMP_FUNC(002A8870) { decomp::Com_SetFlag93FCD0(ctx); }
DECOMP_FUNC(002A8880) { decomp::Com_EmptyStub_2A8880(ctx); }
DECOMP_FUNC(002AA000) { decomp::Com_EmptyStub_2AA000(ctx); }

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

// ReadVec3FromStream (002A8490): three floats read from the stream pointer at eax (advanced) into ecx (in: EAX, ECX)
void ReadVec3FromStream(X86Context& c) {
    Push(c, c.ecx);
    c.edx = R32(c.eax);
    Push(c, c.esi);
    c.esi = R32(c.edx);
    c.edx = c.edx + 0x4u;
    W32(c.eax, c.edx);
    W32(c.esp + 0x4u, c.esi);
    LoadSS(c, 0, R32(c.esp + 0x4u));
    W32(c.ecx, c.xmm[0].u[0]);
    c.edx = R32(c.eax);
    c.esi = R32(c.edx);
    W32(c.esp + 0x4u, c.esi);
    LoadSS(c, 0, R32(c.esp + 0x4u));
    c.edx = c.edx + 0x4u;
    W32(c.eax, c.edx);
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);
    c.edx = R32(c.eax);
    c.esi = R32(c.edx);
    W32(c.esp + 0x4u, c.esi);
    LoadSS(c, 0, R32(c.esp + 0x4u));
    c.edx = c.edx + 0x4u;
    W32(c.eax, c.edx);
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);
    c.esi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// Com_ClearState (002A8920): 0x93EF68 and 0x929C00 cleared
void Com_ClearState(X86Context& c) {
    c.eax = 0u;
    W8(0x93EF68u, uint8_t((c.eax & 0xFF)));
    W32(0x929C00u, c.eax);
    return Ret(c);
}

// Com_CountRecords (002A8930): the number of 28-byte records between 0x95FEFC and 0x95FF00, 0 when there is no list
// (in: EDX)
void Com_CountRecords(X86Context& c) {
    c.eax = R32(0x95FEFCu);
    if (c.eax == 0) {
        return Ret(c);
    }
    c.ecx = R32(0x95FF00u);
    c.ecx = c.ecx - c.eax;
    c.eax = 0x92492493u;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = c.edx + c.ecx;
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    return Ret(c);
}

// IsDoubleByteLead (002A8B60): 1 when al is 0xA1..0xF7 and cl 0xA1..0xFE, else 0 (in: EAX, ECX)
void IsDoubleByteLead(X86Context& c) {
    if ((c.eax & 0xFF) < 0xA1u) goto loc_002A8B78;
    if ((c.eax & 0xFF) > 0xF7u) goto loc_002A8B78;
    if ((c.ecx & 0xFF) <= 0xA0u) goto loc_002A8B78;
    if ((c.ecx & 0xFF) >= 0xFFu) goto loc_002A8B78;
    c.eax = 0x1u;
    return Ret(c);
loc_002A8B78:
    c.eax = 0u;
    return Ret(c);
}

// Com_GetModeName (002A8C80): entry eax (0..13) of the table at 0x8D4CA8 (8 bytes each), else the first (in: EAX)
void Com_GetModeName(X86Context& c) {
    if (int32_t(c.eax) < 0) goto loc_002A8C91;
    if (int32_t(c.eax) >= int32_t(0xEu)) goto loc_002A8C91;
    c.eax = R32(c.eax * 8 + 0x8D4CA8u);
    return Ret(c);
loc_002A8C91:
    c.eax = R32(0x8D4CA8u);
    return Ret(c);
}

// Table_SetSlot (002A8D10): slot (argument) (+4) of the table at eax set to ecx (ret 4) (in: EAX, ECX)
void Table_SetSlot(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);
    W32(c.eax + c.edx * 4 + 0x4u, c.ecx);
    return Ret(c, 0x4);
}

// AxisTransposeMultiplyVec (002A9000): the vector at eax through the transposed axis at ecx+0xC, into edx (in: ECX,
// EAX, EDX)
void AxisTransposeMultiplyVec(X86Context& c) {
    LoadSS(c, 0, R32(c.ecx + 0x24u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x8u);
    LoadSS(c, 1, R32(c.ecx + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0x18u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x28u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x8u);
    LoadSS(c, 1, R32(c.ecx + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0x1Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x2Cu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x8u);
    LoadSS(c, 1, R32(c.ecx + 0x14u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0x20u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// AxisTransformPoint (002A9080): the point at ecx through the transposed axis at eax+0xC plus the origin at eax,
// into edx (in: EAX, ECX, EDX)
void AxisTransformPoint(X86Context& c) {
    LoadSS(c, 0, R32(c.eax + 0x24u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x8u);
    LoadSS(c, 1, R32(c.eax + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x18u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax);
    W32(c.edx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x28u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x8u);
    LoadSS(c, 1, R32(c.eax + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x1Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x4u);
    W32(c.edx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x2Cu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x8u);
    LoadSS(c, 1, R32(c.eax + 0x14u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x20u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x8u);
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// DebugPoints_Add (002A9390): the point (xmm0 and two arguments) stored in the ring of 8 at 0x98B320 (index
// 0x98B380) (in: XMM0)
void DebugPoints_Add(X86Context& c) {
    c.ecx = R32(0x98B380u);
    c.eax = c.ecx + c.ecx * 2;
    c.eax = c.eax * 4 + 0x98B320u;
    W32(c.eax, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x4u));
    c.ecx = c.ecx + 1u;
    c.ecx = c.ecx & 0x7u;
    W32(c.eax + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x8u));
    W32(0x98B380u, c.ecx);
    W32(c.eax + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// Q_stricmpnArgs (002A95B0): Q_stricmpn with edx, ecx and eax
void Q_stricmpnArgs(X86Context& c) {
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x000441C0, 0x002A95B8);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// Q_strncpyz (002A95C0): at most esi less 1 characters of ecx copied into edi, terminated (in: ESI, EDI)
void Q_strncpyz(X86Context& c) {
    c.eax = c.esi - 0x1u;
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edi);
    CallAt(c, 0x001EED80, 0x002A95CB);
    c.esp = c.esp + 0xCu;
    W8(c.edi + c.esi * 1 - 0x1u, uint8_t(0x0u));
    return Ret(c);
}

// Q_isalpha (002A9630): 1 for a letter eax, else 0 (in: EAX)
void Q_isalpha(X86Context& c) {
    if (int32_t(c.eax) >= int32_t(0x61u)) {
        if (int32_t(c.eax) <= int32_t(0x7Au)) goto loc_002A9644;
    }
    if (int32_t(c.eax) < int32_t(0x41u)) goto loc_002A964A;
    if (int32_t(c.eax) > int32_t(0x5Au)) goto loc_002A964A;
loc_002A9644:
    c.eax = 0x1u;
    return Ret(c);
loc_002A964A:
    c.eax = 0u;
    return Ret(c);
}

// Q_isupper (002A9650): 1 for 'A'..'Z', else 0 (in: EAX)
void Q_isupper(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x41u)) goto loc_002A9660;
    if (int32_t(c.eax) > int32_t(0x5Au)) goto loc_002A9660;
    c.eax = 0x1u;
    return Ret(c);
loc_002A9660:
    c.eax = 0u;
    return Ret(c);
}

// Q_islower (002A9670): 1 for 'a'..'z', else 0 (in: EAX)
void Q_islower(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x61u)) goto loc_002A9680;
    if (int32_t(c.eax) > int32_t(0x7Au)) goto loc_002A9680;
    c.eax = 0x1u;
    return Ret(c);
loc_002A9680:
    c.eax = 0u;
    return Ret(c);
}

// Q_isprint (002A9690): 1 for 0x20..0x7E, else 0 (in: EAX)
void Q_isprint(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x20u)) goto loc_002A96A0;
    if (int32_t(c.eax) > int32_t(0x7Eu)) goto loc_002A96A0;
    c.eax = 0x1u;
    return Ret(c);
loc_002A96A0:
    c.eax = 0u;
    return Ret(c);
}

// Bit_Clear (002A9850): bit ecx of the array at edx cleared (in: ECX, EDX)
void Bit_Clear(X86Context& c) {
    c.eax = c.ecx;
    c.eax = uint32_t(int32_t(c.eax) >> 5u);
    c.eax = c.edx + c.eax * 4;
    c.ecx = c.ecx & 0x1Fu;
    c.edx = 0x1u;
    c.edx = c.edx << (c.ecx & 31);
    c.ecx = R32(c.eax);
    c.edx = ~c.edx;
    c.ecx = c.ecx & c.edx;
    W32(c.eax, c.ecx);
    return Ret(c);
}

// Bit_Set (002A9870): bit ecx of the array at edx set (in: ECX, EDX)
void Bit_Set(X86Context& c) {
    c.eax = c.ecx;
    c.eax = uint32_t(int32_t(c.eax) >> 5u);
    c.eax = c.edx + c.eax * 4;
    c.ecx = c.ecx & 0x1Fu;
    c.edx = 0x1u;
    c.edx = c.edx << (c.ecx & 31);
    W32(c.eax, R32(c.eax) | c.edx);
    return Ret(c);
}

// ColorIndex (002A9990): the digit al less '0', 7 when not 0..9 (in: EAX)
void ColorIndex(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow8(c.eax, (c.eax & 0xFF) - 0x30u);
    ua = (c.eax & 0xFF); ub = 0xAu;
    c.eax = (c.eax & 0xFF);
    if (ua >= ub) {
        c.eax = 0x7u;
    }
    return Ret(c);
}

// Parse_RestoreState (002A9B70): the parse state at eax put back into the current parse info (0x8D4CA0) and the line
// into esi (in: EAX, ESI)
void Parse_RestoreState(X86Context& c) {
    c.edx = R32(c.eax);
    c.ecx = R32(0x8D4CA0u);
    W32(c.ecx + 0x80u, c.edx);
    c.edx = R32(c.eax + 0x4u);
    W32(c.esi, c.edx);
    c.edx = R32(c.eax + 0x8u);
    W32(c.ecx + 0x84u, c.edx);
    c.edx = R32(c.eax + 0xCu);
    W32(c.ecx + 0x94u, c.edx);
    c.eax = R32(c.eax + 0x10u);
    W32(c.ecx + 0x98u, c.eax);
    return Ret(c);
}

// Parse_SaveState (002A9BA0): the current parse info's state, and the word the argument points to, saved into eax
// (in: EAX)
void Parse_SaveState(X86Context& c) {
    c.ecx = R32(0x8D4CA0u);
    c.edx = R32(c.ecx + 0x80u);
    W32(c.eax, c.edx);
    c.edx = R32(c.esp + 0x4u);
    c.edx = R32(c.edx);
    W32(c.eax + 0x4u, c.edx);
    c.edx = R32(c.ecx + 0x84u);
    W32(c.eax + 0x8u, c.edx);
    c.edx = R32(c.ecx + 0x94u);
    W32(c.eax + 0xCu, c.edx);
    c.ecx = R32(c.ecx + 0x98u);
    W32(c.eax + 0x10u, c.ecx);
    return Ret(c);
}

// Parse_GetCurrentPos (002A9C60): +0x80 of the current parse info
void Parse_GetCurrentPos(X86Context& c) {
    c.eax = R32(0x8D4CA0u);
    c.eax = R32(c.eax + 0x80u);
    return Ret(c);
}

// Parse_SetField90 (002A9C70): +0x90 of the current parse info set to ecx (in: ECX)
void Parse_SetField90(X86Context& c) {
    c.eax = R32(0x8D4CA0u);
    W32(c.eax + 0x90u, c.ecx);
    return Ret(c);
}

// Parse_SetField8C (002A9C80): +0x8C of the current parse info set to ecx (in: ECX)
void Parse_SetField8C(X86Context& c) {
    c.eax = R32(0x8D4CA0u);
    W32(c.eax + 0x8Cu, c.ecx);
    return Ret(c);
}

// Parse_SetField88 (002A9C90): +0x88 of the current parse info set to ecx (in: ECX)
void Parse_SetField88(X86Context& c) {
    c.eax = R32(0x8D4CA0u);
    W32(c.eax + 0x88u, c.ecx);
    return Ret(c);
}

// Com_InitParseInfo (002A9CA0): the parse depth (0x927F54) cleared and the current parse info set to the first
// (0x8D3AE0)
void Com_InitParseInfo(X86Context& c) {
    W32(0x927F54u, 0x0u);
    W32(0x8D4CA0u, 0x8D3AE0u);
    return Ret(c);
}

// Com_EndParseSession (002A9CC0): the parse depth lowered (an error when 0) and the current parse info set to it
void Com_EndParseSession(X86Context& c) {
    c.eax = R32(0x927F54u);
    if (c.eax == 0) {
        Push(c, 0x8338C8u);
        Push(c, c.eax);
        CallAt(c, 0x002938F0, 0x002A9CD4);
        c.esp = c.esp + 0x8u;
    }
    c.eax = c.eax - 1u;
    W32(0x927F54u, c.eax);
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x11Cu));
    c.eax = c.eax + 0x8D3AE0u;
    W32(0x8D4CA0u, c.eax);
    return Ret(c);
}

// SetContentsFlags (002A9FC0): bits 0, 1 and 2 of +0x46 of eax set from bits 4, 3 and 2 of ecx's +0x2C (nothing for
// no ecx) (in: ECX, EAX, EBX)
void SetContentsFlags(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (c.ecx == 0) goto loc_002A9FFB;
    if ((uint32_t(R8(c.ecx + 0x2Cu)) & 0x10u) != 0) {
        W8(c.eax + 0x46u, uint8_t(uint32_t(R8(c.eax + 0x46u)) | 0x1u));
        goto loc_002A9FD4;
    }
    W8(c.eax + 0x46u, uint8_t(uint32_t(R8(c.eax + 0x46u)) & 0xFEu));
loc_002A9FD4:
    if ((uint32_t(R8(c.ecx + 0x2Cu)) & 0x8u) != 0) {
        W8(c.eax + 0x46u, uint8_t(uint32_t(R8(c.eax + 0x46u)) | 0x2u));
        goto loc_002A9FE4;
    }
    W8(c.eax + 0x46u, uint8_t(uint32_t(R8(c.eax + 0x46u)) & 0xFDu));
loc_002A9FE4:
    Push(c, c.ebx);
    SetLow8(c.ebx, uint32_t(R8(c.ecx + 0x2Cu)));
    c.edx = 0x4u;
    ua = (c.edx & 0xFF); ub = (c.ebx & 0xFF);
    c.ebx = Pop(c);
    if ((ua & ub) != 0) {
        W16(c.eax + 0x46u, uint16_t(uint32_t(R16(c.eax + 0x46u)) | (c.edx & 0xFFFF)));
        return Ret(c);
    }
    W8(c.eax + 0x46u, uint8_t(uint32_t(R8(c.eax + 0x46u)) & 0xFBu));
loc_002A9FFB:
    return Ret(c);
}

// ContentsToMask (002AA010): 7 less 1 for bit 2, less 2 for bit 3, less 4 for bit 4 of ecx's +0x2C; 0 for no ecx
// (in: ECX)
void ContentsToMask(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (c.ecx == 0) {
        c.eax = 0u;
        return Ret(c);
    }
    SetLow16(c.ecx, uint32_t(R16(c.ecx + 0x2Cu)));
    ua = (c.ecx & 0xFF); ub = 0x4u;
    c.eax = 0x7u;
    if ((ua & ub) != 0) {
        c.eax = 0x6u;
    }
    if (((c.ecx & 0xFF) & 0x8u) != 0) {
        c.eax = c.eax & 0xFFFFFFFDu;
    }
    if (((c.ecx & 0xFF) & 0x10u) != 0) {
        c.eax = c.eax & 0xFFFFFFFBu;
    }
    return Ret(c);
}

// Timer_IsRunning (002AA040): 1 when timer ecx (+0x14) of edx is after the level time, else 0 (in: ECX, EDX)
void Timer_IsRunning(X86Context& c) {
    c.ecx = R32(c.edx + c.ecx * 4 + 0x14u);
    c.edx = R32(0x98540Cu);
    c.eax = 0u;
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edx)) ? 1u : 0u);
    return Ret(c);
}

// Timer_Start5s (002AA060): timer ecx (+0x14) of edx set to the level time plus 5000 (in: ECX, EDX)
void Timer_Start5s(X86Context& c) {
    c.eax = R32(0x98540Cu);
    c.eax = c.eax + 0x1388u;
    W32(c.edx + c.ecx * 4 + 0x14u, c.eax);
    return Ret(c);
}

// Timer_CheckOwner (002AA080): 1 when +4 is edx; else, with the argument set, 0 while edx's own timer is running,
// otherwise 1 when +8 has passed (in: EAX, EDX)
void Timer_CheckOwner(X86Context& c) {
    uint32_t ua = 0;
    if (R32(c.eax + 0x4u) == c.edx) {
        c.eax = 0x1u;
        return Ret(c);
    }
    c.ecx = R32(c.esp + 0x4u);
    ua = c.ecx;
    c.ecx = R32(0x98540Cu);
    Push(c, c.esi);
    if (ua == 0) goto loc_002AA0A7;
    c.edx = R32(c.edx + 0x4u);
    if (int32_t(c.ecx) > int32_t(R32(c.eax + c.edx * 4 + 0x8u))) goto loc_002AA0A7;
    c.eax = 0u;
    c.esi = Pop(c);
    return Ret(c);
loc_002AA0A7:
    c.esi = R32(c.eax + 0x8u);
    c.edx = 0u;
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);
    c.esi = Pop(c);
    c.eax = c.edx;
    return Ret(c);
}

// Com_NextServerId2 (002AC420): the server id 0x93FC28 raised (1 after a wrap to 0)
void Com_NextServerId2(X86Context& c) {
    W32(0x93FC28u, R32(0x93FC28u) + 1u);
    if (R32(0x93FC28u) == 0) {
        W32(0x93FC28u, 0x1u);
    }
    return Ret(c);
}

// Com_VersionString (002AC740): "%d %s %s" of 4504, the build date and time into 0x934C78, returned
void Com_VersionString(X86Context& c) {
    Push(c, 0x8353DCu);
    Push(c, 0x8353D0u);
    Push(c, 0x1198u);
    Push(c, 0x8353C4u);
    Push(c, 0x934C78u);
    CallAt(c, 0x001EE901, 0x002AC75E);
    c.esp = c.esp + 0x14u;
    c.eax = 0x934C78u;
    return Ret(c);
}

// StringOrEmpty (002AD150): eax stored at ecx, or the empty string 0x95F4DD when it is empty (in: EAX, ECX)
void StringOrEmpty(X86Context& c) {
    if (uint32_t(R8(c.eax)) == 0x0u) {
        W32(c.ecx, 0x95F4DDu);
        return Ret(c);
    }
    W32(c.ecx, c.eax);
    return Ret(c);
}

// Com_GetField20Bits (002AD6B0): bits 20..24 of 0x95FFE4, 0 when bit 13 is set
void Com_GetField20Bits(X86Context& c) {
    c.eax = R32(0x95FFE4u);
    if ((((c.eax >> 8) & 0xFF) & 0x20u) != 0) {
        c.eax = 0u;
        return Ret(c);
    }
    c.eax = uint32_t(int32_t(c.eax) >> 20u);
    c.eax = c.eax & 0x1Fu;
    return Ret(c);
}

// Com_GetRecord34 (002AD740): record eax (0..0x95F4D4, an error otherwise) of 52 bytes at 0x96BD10 (in: EAX)
void Com_GetRecord34(X86Context& c) {
    if (int32_t(c.eax) >= 0) {
        if (int32_t(c.eax) <= int32_t(R32(0x95F4D4u))) goto loc_002AD75C;
    }
    Push(c, c.eax);
    Push(c, 0x837524u);
    Push(c, 0x1u);
    CallAt(c, 0x002938F0, 0x002AD759);
    c.esp = c.esp + 0xCu;
loc_002AD75C:
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x34u));
    c.eax = c.eax + 0x96BD10u;
    return Ret(c);
}

// Range_IsValid (002AD7F0): 1 when +4 is set, +0 is 0 and +8 is not negative, else 0 (in: EAX)
void Range_IsValid(X86Context& c) {
    c.ecx = R32(c.eax + 0x4u);
    if (c.ecx == 0) goto loc_002AD809;
    if (R32(c.eax) != 0x0u) goto loc_002AD809;
    c.ecx = R32(c.eax + 0x8u);
    if (int32_t(c.ecx) < 0) goto loc_002AD809;
    c.eax = 0x1u;
    return Ret(c);
loc_002AD809:
    c.eax = 0u;
    return Ret(c);
}

// Fade_Start (002AD850): +0x14 set to xmm0, +0x18 to 0.0 and the state +0x1C to 2 (in: EAX, XMM0)
void Fade_Start(X86Context& c) {
    W32(c.eax + 0x14u, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    W32(c.eax + 0x1Cu, 0x2u);
    W32(c.eax + 0x18u, c.xmm[0].u[0]);
    return Ret(c);
}

// Fill23Words (002AD8A0): the 23 words at ecx set to eax (in: ECX, EAX)
void Fill23Words(X86Context& c) {
    W32(c.ecx, c.eax);
    W32(c.ecx + 0x4u, c.eax);
    W32(c.ecx + 0x8u, c.eax);
    W32(c.ecx + 0xCu, c.eax);
    W32(c.ecx + 0x10u, c.eax);
    W32(c.ecx + 0x14u, c.eax);
    W32(c.ecx + 0x18u, c.eax);
    W32(c.ecx + 0x1Cu, c.eax);
    W32(c.ecx + 0x20u, c.eax);
    W32(c.ecx + 0x24u, c.eax);
    W32(c.ecx + 0x28u, c.eax);
    W32(c.ecx + 0x2Cu, c.eax);
    W32(c.ecx + 0x30u, c.eax);
    W32(c.ecx + 0x34u, c.eax);
    W32(c.ecx + 0x38u, c.eax);
    W32(c.ecx + 0x3Cu, c.eax);
    W32(c.ecx + 0x40u, c.eax);
    W32(c.ecx + 0x44u, c.eax);
    W32(c.ecx + 0x48u, c.eax);
    W32(c.ecx + 0x4Cu, c.eax);
    W32(c.ecx + 0x50u, c.eax);
    W32(c.ecx + 0x54u, c.eax);
    W32(c.ecx + 0x58u, c.eax);
    return Ret(c);
}

// vtosInt (002AEA10): "(%i %i %i)" of the vector at eax truncated, in the next of eight 32-byte buffers at 0x98B6E8
// (in: EAX)
void vtosInt(X86Context& c) {
    c.ecx = R32(0x98B7E8u);
    c.edx = uint32_t(sse_cvtt(F(c.eax + 0x4u)));
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.ecx;
    c.edi = c.edi << 5u;
    c.edi = c.edi + 0x98B6E8u;
    c.ecx = c.ecx + 1u;
    c.ecx = c.ecx & 0x7u;
    W32(0x98B7E8u, c.ecx);
    c.ecx = uint32_t(sse_cvtt(F(c.eax + 0x8u)));
    c.eax = uint32_t(sse_cvtt(F(c.eax)));
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.eax);
    Push(c, 0x832864u);
    c.esi = 0x20u;
    CallAt(c, 0x002A9460, 0x002AEA4D);
    c.esp = c.esp + 0x10u;
    c.eax = c.edi;
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// Loc_GetFilePath (002AF810): "localizedstrings/<name>" of localized file eax (28-byte records at 0x9600FC), "" when
// out of range (in: EAX, EDX)
void Loc_GetFilePath(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(0x9600FCu);
    ua = c.edi;
    c.esi = c.eax;
    if (ua == 0) goto loc_002AF869;
    c.ecx = R32(0x960100u);
    c.ecx = c.ecx - c.edi;
    c.eax = 0x92492493u;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = c.edx + c.ecx;
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    if (c.esi >= c.eax) goto loc_002AF869;
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x1Cu));
    c.eax = R32(c.esi + c.edi * 1 + 0x18u);
    c.esi = c.esi + c.edi;
    if (c.eax >= 0x10u) {
        c.esi = R32(c.esi + 0x4u);
        goto loc_002AF853;
    }
    c.esi = c.esi + 0x4u;
loc_002AF853:
    Push(c, c.esi);
    Push(c, 0x833210u);
    Push(c, 0x833208u);
    CallAt(c, 0x002A93D0, 0x002AF863);
    c.esp = c.esp + 0xCu;
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
loc_002AF869:
    c.edi = Pop(c);
    c.eax = 0x82DFEBu;
    c.esi = Pop(c);
    return Ret(c);
}

// Loc_GetFileName (002AF880): the name of localized file eax (inline below 16 characters), "" when out of range (in:
// EAX, EDX)
void Loc_GetFileName(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(0x9600FCu);
    ua = c.edi;
    c.esi = c.eax;
    if (ua == 0) goto loc_002AF8C7;
    c.ecx = R32(0x960100u);
    c.ecx = c.ecx - c.edi;
    c.eax = 0x92492493u;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = c.edx + c.ecx;
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    if (c.esi >= c.eax) goto loc_002AF8C7;
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x1Cu));
    c.eax = R32(c.esi + c.edi * 1 + 0x18u);
    c.esi = c.esi + c.edi;
    if (c.eax >= 0x10u) {
        c.eax = R32(c.esi + 0x4u);
        c.edi = Pop(c);
        c.esi = Pop(c);
        return Ret(c);
    }
    c.edi = Pop(c);
    c.eax = c.esi + 0x4u;
    c.esi = Pop(c);
    return Ret(c);
loc_002AF8C7:
    c.edi = Pop(c);
    c.eax = 0x82DFEBu;
    c.esi = Pop(c);
    return Ret(c);
}

// Com_GetRecordName (002AF8D0): the name of record eax (28-byte records at 0x95FEFC, inline below 16 characters), ""
// when out of range (in: EAX, EDX)
void Com_GetRecordName(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(0x95FEFCu);
    ua = c.edi;
    c.esi = c.eax;
    if (ua == 0) goto loc_002AF917;
    c.ecx = R32(0x95FF00u);
    c.ecx = c.ecx - c.edi;
    c.eax = 0x92492493u;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = c.edx + c.ecx;
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    if (c.esi >= c.eax) goto loc_002AF917;
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x1Cu));
    c.eax = R32(c.esi + c.edi * 1 + 0x18u);
    c.esi = c.esi + c.edi;
    if (c.eax >= 0x10u) {
        c.eax = R32(c.esi + 0x4u);
        c.edi = Pop(c);
        c.esi = Pop(c);
        return Ret(c);
    }
    c.edi = Pop(c);
    c.eax = c.esi + 0x4u;
    c.esi = Pop(c);
    return Ret(c);
loc_002AF917:
    c.edi = Pop(c);
    c.eax = 0x82DFEBu;
    c.esi = Pop(c);
    return Ret(c);
}

// StdString_CStr (002AF920): a short string's text inline (+8) or its pointer (+8) for 16 characters and more (in:
// EAX)
void StdString_CStr(X86Context& c) {
    if (R32(c.eax + 0x1Cu) >= 0x10u) {
        c.eax = R32(c.eax + 0x8u);
        return Ret(c);
    }
    c.eax = c.eax + 0x8u;
    return Ret(c);
}

// Com_DirNameSkipPath (002AFA10): the path's directory name (Com_DirName), then past its path (COM_SkipPath) (ret 4)
void Com_DirNameSkipPath(X86Context& c) {
    CallAt(c, 0x002A8AE0, 0x002AFA15);
    c.edx = c.eax;
    CallAt(c, 0x002A8A40, 0x002AFA1C);
    return Ret(c, 0x4);
}

// IsShiftJisPair (002AFA60): 1 when ecx is a Shift-JIS double-byte character, else 0 (in: ECX)
void IsShiftJisPair(X86Context& c) {
    c.eax = c.ecx;
    c.eax = c.eax >> 8u;
    if ((c.eax & 0xFF) >= 0x81u) {
        if ((c.eax & 0xFF) <= 0x9Fu) goto loc_002AFA75;
    }
    if ((c.eax & 0xFF) < 0xE0u) goto loc_002AFA8C;
    if ((c.eax & 0xFF) > 0xEFu) goto loc_002AFA8C;
loc_002AFA75:
    if ((c.ecx & 0xFF) >= 0x40u) {
        if ((c.ecx & 0xFF) <= 0x7Eu) goto loc_002AFA89;
    }
    if ((c.ecx & 0xFF) < 0x80u) goto loc_002AFA8C;
    if ((c.ecx & 0xFF) > 0xFCu) goto loc_002AFA8C;
loc_002AFA89:
    SetLow8(c.eax, 0x1u);
    return Ret(c);
loc_002AFA8C:
    SetLow8(c.eax, 0u);
    return Ret(c);
}

// Big5ToIndex (002AFA90): the glyph index of the Big5 character ecx, 0 when it is not one (in: ECX)
void Big5ToIndex(X86Context& c) {
    c.eax = c.ecx;
    c.eax = c.eax >> 8u;
    if ((c.eax & 0xFF) >= 0xA1u) {
        if ((c.eax & 0xFF) <= 0xC6u) goto loc_002AFAA5;
    }
    if ((c.eax & 0xFF) < 0xC9u) goto loc_002AFAE2;
    if ((c.eax & 0xFF) > 0xF9u) goto loc_002AFAE2;
loc_002AFAA5:
    if ((c.ecx & 0xFF) >= 0x40u) {
        if ((c.ecx & 0xFF) <= 0x7Eu) goto loc_002AFAB9;
    }
    if ((c.ecx & 0xFF) < 0xA1u) goto loc_002AFAE2;
    if ((c.ecx & 0xFF) > 0xFEu) goto loc_002AFAE2;
loc_002AFAB9:
    c.ecx = c.ecx - 0xA140u;
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFu;
    if (c.eax >= 0x60u) {
        c.ecx = c.ecx - 0x20u;
    }
    c.eax = c.ecx;
    c.eax = c.eax >> 8u;
    c.eax = c.eax + c.eax * 4;
    c.eax = c.eax << 5u;
    c.ecx = c.ecx & 0xFFu;
    c.eax = c.eax + c.ecx;
    return Ret(c);
loc_002AFAE2:
    c.eax = 0u;
    return Ret(c);
}

// Q_stricmpPtrs (002B5900): Q_stricmpn of the strings at eax and ecx (99999 characters), -1 when either is missing
// (in: EAX, ECX)
void Q_stricmpPtrs(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.eax);
    ua = c.eax;
    c.ecx = R32(c.ecx);
    if (ua == 0) goto loc_002B591C;
    if (c.ecx == 0) goto loc_002B591C;
    Push(c, 0x1869Fu);
    Push(c, c.ecx);
    Push(c, c.eax);
    CallAt(c, 0x000441C0, 0x002B5918);
    c.esp = c.esp + 0xCu;
    return Ret(c);
loc_002B591C:
    c.eax = c.eax | 0xFFFFFFFFu;
    return Ret(c);
}

// Com_GetField20Plus74 (002B5FA0): bits 20..24 of 0x95FFE4 plus 0x74, 0x74 when bit 13 is set
void Com_GetField20Plus74(X86Context& c) {
    c.eax = R32(0x95FFE4u);
    if ((((c.eax >> 8) & 0xFF) & 0x20u) != 0) {
        c.eax = 0u;
        c.eax = 0x74u;
        return Ret(c);
    }
    c.eax = uint32_t(int32_t(c.eax) >> 20u);
    c.eax = c.eax & 0x1Fu;
    c.eax = c.eax + 0x74u;
    return Ret(c);
}

// Com_FindValue (002B8400): 0x29A6C0 of ecx and eax, its +4 when found, else 0
void Com_FindValue(X86Context& c) {
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x0029A6C0, 0x002B8407);
    c.esp = c.esp + 0x8u;
    if (c.eax == 0) {
        return Ret(c);
    }
    c.eax = R32(c.eax + 0x4u);
    return Ret(c);
}

// Cvar_InfoStringBuffer (002B8520): the info string for flag 4 copied into ebx (esi bytes; an error when below 1)
// (in: ESI, EBX)
void Cvar_InfoStringBuffer(X86Context& c) {
    if (int32_t(c.esi) < int32_t(0x1u)) {
        Push(c, c.esi);
        Push(c, 0x832E58u);
        Push(c, 0x1u);
        CallAt(c, 0x002938F0, 0x002B8532);
        c.esp = c.esp + 0xCu;
    }
    Push(c, c.edi);
    c.edi = 0x4u;
    CallAt(c, 0x00299630, 0x002B8540);
    c.ecx = c.esi - 0x1u;
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, c.ebx);
    CallAt(c, 0x001EED80, 0x002B854B);
    c.esp = c.esp + 0xCu;
    W8(c.ebx + c.esi * 1 - 0x1u, uint8_t(0x0u));
    c.edi = Pop(c);
    return Ret(c);
}

// Big5LeadToIndex (002B8890): the glyph index (95 per row) of the double-byte character ecx (0xA1..0xF7 lead), 0
// when it is not one (in: ECX)
void Big5LeadToIndex(X86Context& c) {
    c.eax = c.ecx;
    c.eax = c.eax >> 8u;
    if ((c.eax & 0xFF) < 0xA1u) goto loc_002B88BE;
    if ((c.eax & 0xFF) > 0xF7u) goto loc_002B88BE;
    if ((c.ecx & 0xFF) <= 0xA0u) goto loc_002B88BE;
    if ((c.ecx & 0xFF) >= 0xFFu) goto loc_002B88BE;
    c.ecx = c.ecx - 0xA1A0u;
    c.eax = c.ecx;
    c.eax = c.eax >> 8u;
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x5Fu));
    c.ecx = c.ecx & 0xFFu;
    c.eax = c.eax + c.ecx;
    return Ret(c);
loc_002B88BE:
    c.eax = 0u;
    return Ret(c);
}

// ShiftJisToIndex (002B88D0): the glyph index (188 per row) of the Shift-JIS character ecx, 0 when it is not one
// (in: ECX)
void ShiftJisToIndex(X86Context& c) {
    c.eax = c.ecx;
    c.eax = c.eax >> 8u;
    if ((c.eax & 0xFF) >= 0x81u) {
        if ((c.eax & 0xFF) <= 0x9Fu) goto loc_002B88E5;
    }
    if ((c.eax & 0xFF) < 0xE0u) goto loc_002B8936;
    if ((c.eax & 0xFF) > 0xEFu) goto loc_002B8936;
loc_002B88E5:
    if ((c.ecx & 0xFF) >= 0x40u) {
        if ((c.ecx & 0xFF) <= 0x7Eu) goto loc_002B88F9;
    }
    if ((c.ecx & 0xFF) < 0x80u) goto loc_002B8936;
    if ((c.ecx & 0xFF) > 0xFCu) goto loc_002B8936;
loc_002B88F9:
    c.ecx = c.ecx - 0x8140u;
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFu;
    if (c.eax >= 0x40u) {
        c.ecx = c.ecx - 1u;
    }
    c.edx = c.ecx;
    c.edx = c.edx & 0xFF00u;
    if (c.edx >= 0x5F00u) {
        c.ecx = c.ecx - 0x4000u;
    }
    c.eax = c.ecx;
    c.eax = c.eax >> 8u;
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xBCu));
    c.ecx = c.ecx & 0xFFu;
    c.eax = c.eax + c.ecx;
    return Ret(c);
loc_002B8936:
    c.eax = 0u;
    return Ret(c);
}

// Gb2312ToIndex (002B8940): the glyph index (96 per row) of the GB2312 character ecx, 0 when it is not one (in: ECX)
void Gb2312ToIndex(X86Context& c) {
    c.eax = c.ecx;
    c.eax = c.eax >> 8u;
    if ((c.eax & 0xFF) < 0xB0u) goto loc_002B8971;
    if ((c.eax & 0xFF) > 0xC8u) goto loc_002B8971;
    if ((c.ecx & 0xFF) <= 0xA0u) goto loc_002B8971;
    if ((c.ecx & 0xFF) >= 0xFFu) goto loc_002B8971;
    c.ecx = c.ecx - 0xB0A0u;
    c.eax = c.ecx;
    c.eax = c.eax >> 8u;
    c.eax = c.eax + c.eax * 2;
    c.eax = c.eax << 5u;
    c.ecx = c.ecx & 0xFFu;
    c.eax = c.eax + c.ecx;
    return Ret(c);
loc_002B8971:
    c.eax = 0u;
    return Ret(c);
}

// Q_isfilename (002B9040): 1 for a letter, digit, '_' or '-', else 0 (in: EAX)
void Q_isfilename(X86Context& c) {
    if (int32_t(c.eax) >= int32_t(0x61u)) {
        if (int32_t(c.eax) <= int32_t(0x7Au)) goto loc_002B9068;
    }
    if (int32_t(c.eax) >= int32_t(0x41u)) {
        if (int32_t(c.eax) <= int32_t(0x5Au)) goto loc_002B9068;
    }
    if (int32_t(c.eax) >= int32_t(0x30u)) {
        if (int32_t(c.eax) <= int32_t(0x39u)) goto loc_002B9068;
    }
    if (c.eax == 0x5Fu) goto loc_002B9068;
    if (c.eax != 0x2Du) goto loc_002B9073;
loc_002B9068:
    if (c.eax == 0x20u) goto loc_002B9073;
    c.eax = 0x1u;
    return Ret(c);
loc_002B9073:
    c.eax = 0u;
    return Ret(c);
}

// Com_ParseUnget (002B90D0): the pushed back token used when there is one, then COM_ParseExt of ecx (in: ECX)
void Com_ParseUnget(X86Context& c) {
    c.eax = R32(0x8D4CA0u);
    c.edx = R32(c.eax + 0x84u);
    if (c.edx != 0) {
        c.edx = R32(c.eax + 0x98u);
        W32(c.eax + 0x84u, 0x0u);
        W32(c.ecx, c.edx);
        c.edx = R32(c.eax + 0x94u);
        W32(c.eax + 0x80u, c.edx);
    }
    Push(c, 0x1u);
    Push(c, c.ecx);
    CallAt(c, 0x002B0250, 0x002B9105);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// Com_FormatTableName2 (002BA510): va of 0x833A5C with the name of entry eax (16-byte entries at 0x8D3990) (in: EAX)
void Com_FormatTableName2(X86Context& c) {
    c.eax = c.eax << 4u;
    c.eax = R32(c.eax + 0x8D3990u);
    Push(c, c.eax);
    Push(c, 0x833A5Cu);
    CallAt(c, 0x002A93D0, 0x002BA524);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002A8490) { decomp::ReadVec3FromStream(ctx); }
DECOMP_FUNC(002A8920) { decomp::Com_ClearState(ctx); }
DECOMP_FUNC(002A8930) { decomp::Com_CountRecords(ctx); }
DECOMP_FUNC(002A8B60) { decomp::IsDoubleByteLead(ctx); }
DECOMP_FUNC(002A8C80) { decomp::Com_GetModeName(ctx); }
DECOMP_FUNC(002A8D10) { decomp::Table_SetSlot(ctx); }
DECOMP_FUNC(002A9000) { decomp::AxisTransposeMultiplyVec(ctx); }
DECOMP_FUNC(002A9080) { decomp::AxisTransformPoint(ctx); }
DECOMP_FUNC(002A9390) { decomp::DebugPoints_Add(ctx); }
DECOMP_FUNC(002A95B0) { decomp::Q_stricmpnArgs(ctx); }
DECOMP_FUNC(002A95C0) { decomp::Q_strncpyz(ctx); }
DECOMP_FUNC(002A9630) { decomp::Q_isalpha(ctx); }
DECOMP_FUNC(002A9650) { decomp::Q_isupper(ctx); }
DECOMP_FUNC(002A9670) { decomp::Q_islower(ctx); }
DECOMP_FUNC(002A9690) { decomp::Q_isprint(ctx); }
DECOMP_FUNC(002A9850) { decomp::Bit_Clear(ctx); }
DECOMP_FUNC(002A9870) { decomp::Bit_Set(ctx); }
DECOMP_FUNC(002A9990) { decomp::ColorIndex(ctx); }
DECOMP_FUNC(002A9B70) { decomp::Parse_RestoreState(ctx); }
DECOMP_FUNC(002A9BA0) { decomp::Parse_SaveState(ctx); }
DECOMP_FUNC(002A9C60) { decomp::Parse_GetCurrentPos(ctx); }
DECOMP_FUNC(002A9C70) { decomp::Parse_SetField90(ctx); }
DECOMP_FUNC(002A9C80) { decomp::Parse_SetField8C(ctx); }
DECOMP_FUNC(002A9C90) { decomp::Parse_SetField88(ctx); }
DECOMP_FUNC(002A9CA0) { decomp::Com_InitParseInfo(ctx); }
DECOMP_FUNC(002A9CC0) { decomp::Com_EndParseSession(ctx); }
DECOMP_FUNC(002A9FC0) { decomp::SetContentsFlags(ctx); }
DECOMP_FUNC(002AA010) { decomp::ContentsToMask(ctx); }
DECOMP_FUNC(002AA040) { decomp::Timer_IsRunning(ctx); }
DECOMP_FUNC(002AA060) { decomp::Timer_Start5s(ctx); }
DECOMP_FUNC(002AA080) { decomp::Timer_CheckOwner(ctx); }
namespace decomp::exact {
// CompareY (002AA0F0): -1 when eax's +4 is above ecx's, else 1 (in: EAX, ECX)
static void CompareY(X86Context& c) {
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 002AA0F0 movss xmm0, dword ptr [eax+0x04]
    if (c.xmm[0].f[0] > F(c.ecx + 0x4u)) {  // 002AA0F9 jbe 0x002AA0FF
        c.eax = c.eax | 0xFFFFFFFFu;  // 002AA0FB or eax, 0xFFFFFFFF
        return Ret(c);  // 002AA0FE ret
    }
    c.eax = 0x1u;  // 002AA0FF mov eax, 0x01
    return Ret(c);  // 002AA104 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA0F0) { decomp::exact::CompareY(ctx); }
namespace decomp::exact {
// Record_InitType2 (002AA160): the five words at eax cleared, the first set to 2, 1 returned (in: EAX)
static void Record_InitType2(X86Context& c) {
    c.ecx = 0u;  // 002AA160 xor ecx, ecx
    c.edx = c.eax;  // 002AA162 mov edx, eax
    W32(c.edx, c.ecx);  // 002AA164 mov [edx], ecx
    W32(c.edx + 0x4u, c.ecx);  // 002AA166 mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.ecx);  // 002AA169 mov [edx+0x08], ecx
    W32(c.edx + 0xCu, c.ecx);  // 002AA16C mov [edx+0x0C], ecx
    W32(c.edx + 0x10u, c.ecx);  // 002AA16F mov [edx+0x10], ecx
    W32(c.eax, 0x2u);  // 002AA172 mov dword ptr [eax], 0x02
    c.eax = 0x1u;  // 002AA178 mov eax, 0x01
    return Ret(c);  // 002AA17D ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA160) { decomp::exact::Record_InitType2(ctx); }
namespace decomp::exact {
// IsTwo (002AA250): 1 when the argument is 2, else 0
static void IsTwo(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002AA250 mov ecx, [esp+0x04]
    c.eax = 0u;  // 002AA254 xor eax, eax
    SetLow8(c.eax, (c.ecx == 0x2u) ? 1u : 0u);  // 002AA259 setz al
    return Ret(c);  // 002AA25C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA250) { decomp::exact::IsTwo(ctx); }
namespace decomp::exact {
// MSG_ReadShortRaw (002AA600): two bytes read from the message at eax (+4 data, +0x10 read count), -1 when past its
// size (+0xC) (in: EAX, EDX)
static void MSG_ReadShortRaw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002AA600 push ecx
    c.ecx = R32(c.eax + 0x10u);  // 002AA601 mov ecx, [eax+0x10]
    Push(c, c.esi);  // 002AA604 push esi
    c.esi = R32(c.eax + 0x4u);  // 002AA605 mov esi, [eax+0x04]
    SetLow8(c.edx, uint32_t(R8(c.esi + c.ecx * 1)));  // 002AA608 mov dl, byte ptr [esi+ecx*1]
    c.ecx = c.ecx + 1u;  // 002AA60B inc ecx
    W32(c.eax + 0x10u, c.ecx);  // 002AA60C mov [eax+0x10], ecx
    W8(c.esp + 0x4u, uint8_t((c.edx & 0xFF)));  // 002AA60F mov byte ptr [esp+0x04], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.esi * 1)));  // 002AA613 mov dl, byte ptr [ecx+esi*1]
    W8(c.esp + 0x5u, uint8_t((c.edx & 0xFF)));  // 002AA616 mov byte ptr [esp+0x05], dl
    c.edx = R32(c.eax + 0xCu);  // 002AA61A mov edx, [eax+0x0C]
    c.ecx = c.ecx + 1u;  // 002AA61D inc ecx
    ua = c.ecx; ub = c.edx;
    W32(c.eax + 0x10u, c.ecx);  // 002AA620 mov [eax+0x10], ecx
    c.esi = Pop(c);  // 002AA623 pop esi
    if (int32_t(ua) > int32_t(ub)) {  // 002AA624 jle 0x002AA62D
        W32(c.esp, 0xFFFFFFFFu);  // 002AA626 mov dword ptr [esp], 0xFFFFFFFF
    }
    SetLow16(c.eax, uint32_t(R16(c.esp)));  // 002AA62D mov ax, word ptr [esp]
    c.ecx = Pop(c);  // 002AA631 pop ecx
    return Ret(c);  // 002AA632 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA600) { decomp::exact::MSG_ReadShortRaw(ctx); }
namespace decomp::exact {
// MSG_ReadByteRaw (002AA640): one byte read from the message at ecx, 0xFF when past its size (in: ECX)
static void MSG_ReadByteRaw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.ecx + 0x10u);  // 002AA640 mov edx, [ecx+0x10]
    c.eax = R32(c.ecx + 0x4u);  // 002AA643 mov eax, [ecx+0x04]
    SetLow8(c.eax, uint32_t(R8(c.edx + c.eax * 1)));  // 002AA646 mov al, byte ptr [edx+eax*1]
    Push(c, c.esi);  // 002AA649 push esi
    c.esi = R32(c.ecx + 0xCu);  // 002AA64A mov esi, [ecx+0x0C]
    c.edx = c.edx + 1u;  // 002AA64D inc edx
    ua = c.edx; ub = c.esi;
    W32(c.ecx + 0x10u, c.edx);  // 002AA650 mov [ecx+0x10], edx
    c.esi = Pop(c);  // 002AA653 pop esi
    if (int32_t(ua) > int32_t(ub)) {  // 002AA654 jle 0x002AA658
        SetLow8(c.eax, (c.eax & 0xFF) | 0xFFu);  // 002AA656 or al, 0xFF
    }
    return Ret(c);  // 002AA658 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA640) { decomp::exact::MSG_ReadByteRaw(ctx); }
namespace decomp::exact {
// MSG_ReadByteRaw2 (002AA660): one byte read from the message at ecx, 0xFF when past its size (a second copy) (in:
// ECX)
static void MSG_ReadByteRaw2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.ecx + 0x10u);  // 002AA660 mov edx, [ecx+0x10]
    c.eax = R32(c.ecx + 0x4u);  // 002AA663 mov eax, [ecx+0x04]
    SetLow8(c.eax, uint32_t(R8(c.edx + c.eax * 1)));  // 002AA666 mov al, byte ptr [edx+eax*1]
    Push(c, c.esi);  // 002AA669 push esi
    c.esi = R32(c.ecx + 0xCu);  // 002AA66A mov esi, [ecx+0x0C]
    c.edx = c.edx + 1u;  // 002AA66D inc edx
    ua = c.edx; ub = c.esi;
    W32(c.ecx + 0x10u, c.edx);  // 002AA670 mov [ecx+0x10], edx
    c.esi = Pop(c);  // 002AA673 pop esi
    if (int32_t(ua) > int32_t(ub)) {  // 002AA674 jle 0x002AA678
        SetLow8(c.eax, (c.eax & 0xFF) | 0xFFu);  // 002AA676 or al, 0xFF
    }
    return Ret(c);  // 002AA678 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA660) { decomp::exact::MSG_ReadByteRaw2(ctx); }
namespace decomp::exact {
// MSG_WriteLongRaw (002AA680): the argument's four bytes appended to the message at eax (+4 data, +0xC size) (in:
// EAX, EBX)
static void MSG_WriteLongRaw(X86Context& c) {
    c.edx = R32(c.eax + 0xCu);  // 002AA680 mov edx, [eax+0x0C]
    c.ecx = R32(c.eax + 0x4u);  // 002AA683 mov ecx, [eax+0x04]
    Push(c, c.ebx);  // 002AA686 push ebx
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x8u)));  // 002AA687 mov bl, byte ptr [esp+0x08]
    W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 002AA68B mov byte ptr [ecx+edx*1], bl
    c.ecx = R32(c.eax + 0xCu);  // 002AA68E mov ecx, [eax+0x0C]
    c.edx = R32(c.eax + 0x4u);  // 002AA691 mov edx, [eax+0x04]
    c.ebx = R32(c.esp + 0x8u);  // 002AA694 mov ebx, [esp+0x08]
    c.ecx = c.ecx + 1u;  // 002AA698 inc ecx
    W32(c.eax + 0xCu, c.ecx);  // 002AA699 mov [eax+0x0C], ecx
    c.ebx = c.ebx >> 8u;  // 002AA69C shr ebx, 0x08
    W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 002AA69F mov byte ptr [ecx+edx*1], bl
    c.ebx = R32(c.eax + 0xCu);  // 002AA6A2 mov ebx, [eax+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 002AA6A5 mov edx, [esp+0x08]
    Push(c, c.esi);  // 002AA6A9 push esi
    c.esi = R32(c.eax + 0x4u);  // 002AA6AA mov esi, [eax+0x04]
    c.ebx = c.ebx + 1u;  // 002AA6AD inc ebx
    W32(c.eax + 0xCu, c.ebx);  // 002AA6AE mov [eax+0x0C], ebx
    c.edx = c.edx >> 16u;  // 002AA6B1 shr edx, 0x10
    c.ecx = c.ebx;  // 002AA6B4 mov ecx, ebx
    W8(c.ecx + c.esi * 1, uint8_t((c.edx & 0xFF)));  // 002AA6B6 mov byte ptr [ecx+esi*1], dl
    c.esi = R32(c.eax + 0xCu);  // 002AA6B9 mov esi, [eax+0x0C]
    c.esi = c.esi + 1u;  // 002AA6BC inc esi
    W32(c.eax + 0xCu, c.esi);  // 002AA6BD mov [eax+0x0C], esi
    c.ecx = c.esi;  // 002AA6C0 mov ecx, esi
    c.esi = R32(c.eax + 0x4u);  // 002AA6C2 mov esi, [eax+0x04]
    W8(c.ecx + c.esi * 1, uint8_t(((c.edx >> 8) & 0xFF)));  // 002AA6C5 mov byte ptr [ecx+esi*1], dh
    c.ecx = R32(c.eax + 0xCu);  // 002AA6C8 mov ecx, [eax+0x0C]
    c.ecx = c.ecx + 1u;  // 002AA6CB inc ecx
    c.esi = Pop(c);  // 002AA6CC pop esi
    W32(c.eax + 0xCu, c.ecx);  // 002AA6CD mov [eax+0x0C], ecx
    c.ebx = Pop(c);  // 002AA6D0 pop ebx
    return Ret(c);  // 002AA6D1 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA680) { decomp::exact::MSG_WriteLongRaw(ctx); }
namespace decomp::exact {
// MSG_WriteShortRaw (002AA730): the argument's two low bytes appended to the message at eax (in: EAX)
static void MSG_WriteShortRaw(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002AA730 mov ecx, [esp+0x04]
    c.edx = R32(c.eax + 0x4u);  // 002AA734 mov edx, [eax+0x04]
    Push(c, c.esi);  // 002AA737 push esi
    c.esi = R32(c.eax + 0xCu);  // 002AA738 mov esi, [eax+0x0C]
    W8(c.edx + c.esi * 1, uint8_t((c.ecx & 0xFF)));  // 002AA73B mov byte ptr [edx+esi*1], cl
    c.edx = R32(c.eax + 0xCu);  // 002AA73E mov edx, [eax+0x0C]
    c.esi = R32(c.eax + 0x4u);  // 002AA741 mov esi, [eax+0x04]
    c.edx = c.edx + 1u;  // 002AA744 inc edx
    W32(c.eax + 0xCu, c.edx);  // 002AA745 mov [eax+0x0C], edx
    W8(c.edx + c.esi * 1, uint8_t(((c.ecx >> 8) & 0xFF)));  // 002AA748 mov byte ptr [edx+esi*1], ch
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) + 1u);  // 002AA74B inc [eax+0x0C]
    c.esi = Pop(c);  // 002AA74E pop esi
    return Ret(c);  // 002AA74F ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA730) { decomp::exact::MSG_WriteShortRaw(ctx); }
namespace decomp::exact {
// MSG_WriteByteRaw (002AA780): the argument's low byte appended to the message at eax (in: EAX, EBX)
static void MSG_WriteByteRaw(X86Context& c) {
    c.ecx = R32(c.eax + 0x4u);  // 002AA780 mov ecx, [eax+0x04]
    c.edx = R32(c.eax + 0xCu);  // 002AA783 mov edx, [eax+0x0C]
    Push(c, c.ebx);  // 002AA786 push ebx
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x8u)));  // 002AA787 mov bl, byte ptr [esp+0x08]
    W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 002AA78B mov byte ptr [ecx+edx*1], bl
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) + 1u);  // 002AA78E inc [eax+0x0C]
    c.ebx = Pop(c);  // 002AA791 pop ebx
    return Ret(c);  // 002AA792 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA780) { decomp::exact::MSG_WriteByteRaw(ctx); }
namespace decomp::exact {
// MSG_WriteByteRaw2 (002AA7A0): the argument's low byte appended to the message at eax (a second copy) (in: EAX,
// EBX)
static void MSG_WriteByteRaw2(X86Context& c) {
    c.ecx = R32(c.eax + 0x4u);  // 002AA7A0 mov ecx, [eax+0x04]
    c.edx = R32(c.eax + 0xCu);  // 002AA7A3 mov edx, [eax+0x0C]
    Push(c, c.ebx);  // 002AA7A6 push ebx
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x8u)));  // 002AA7A7 mov bl, byte ptr [esp+0x08]
    W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 002AA7AB mov byte ptr [ecx+edx*1], bl
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) + 1u);  // 002AA7AE inc [eax+0x0C]
    c.ebx = Pop(c);  // 002AA7B1 pop ebx
    return Ret(c);  // 002AA7B2 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA7A0) { decomp::exact::MSG_WriteByteRaw2(ctx); }
namespace decomp::exact {
// MSG_ReadByteNoCheck (002AA7C0): one byte read from the message at ecx, no size check (in: ECX)
static void MSG_ReadByteNoCheck(X86Context& c) {
    c.edx = R32(c.ecx + 0x10u);  // 002AA7C0 mov edx, [ecx+0x10]
    c.eax = R32(c.ecx + 0x4u);  // 002AA7C3 mov eax, [ecx+0x04]
    c.eax = uint32_t(R8(c.eax + c.edx * 1));  // 002AA7C6 movzx eax, byte ptr [eax+edx*1]
    c.edx = c.edx + 1u;  // 002AA7CA inc edx
    W32(c.ecx + 0x10u, c.edx);  // 002AA7CB mov [ecx+0x10], edx
    return Ret(c);  // 002AA7CE ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA7C0) { decomp::exact::MSG_ReadByteNoCheck(ctx); }
namespace decomp::exact {
// MSG_WriteByteRaw3 (002AA7D0): the argument's low byte appended to the message at eax (a third copy) (in: EAX, EBX)
static void MSG_WriteByteRaw3(X86Context& c) {
    c.ecx = R32(c.eax + 0x4u);  // 002AA7D0 mov ecx, [eax+0x04]
    c.edx = R32(c.eax + 0xCu);  // 002AA7D3 mov edx, [eax+0x0C]
    Push(c, c.ebx);  // 002AA7D6 push ebx
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x8u)));  // 002AA7D7 mov bl, byte ptr [esp+0x08]
    W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 002AA7DB mov byte ptr [ecx+edx*1], bl
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) + 1u);  // 002AA7DE inc [eax+0x0C]
    c.ebx = Pop(c);  // 002AA7E1 pop ebx
    return Ret(c);  // 002AA7E2 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA7D0) { decomp::exact::MSG_WriteByteRaw3(ctx); }
namespace decomp::exact {
// Com_ErrorBadIndex (002AB330): the fatal error 0x833F88 with eax's first word, -1 returned (in: EAX)
static void Com_ErrorBadIndex(X86Context& c) {
    c.ecx = R32(c.eax);  // 002AB330 mov ecx, [eax]
    Push(c, c.ecx);  // 002AB332 push ecx
    Push(c, 0x833F88u);  // 002AB333 push 0x833F88
    Push(c, 0x1u);  // 002AB338 push 0x01
    CallAt(c, 0x002938F0, 0x002AB33F);  // 002AB33A call 0x002938F0
    c.esp = c.esp + 0xCu;  // 002AB33F add esp, 0x0C
    c.eax = c.eax | 0xFFFFFFFFu;  // 002AB342 or eax, 0xFFFFFFFF
    return Ret(c);  // 002AB345 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AB330) { decomp::exact::Com_ErrorBadIndex(ctx); }
DECOMP_FUNC(002AC420) { decomp::Com_NextServerId2(ctx); }
DECOMP_FUNC(002AC740) { decomp::Com_VersionString(ctx); }
DECOMP_FUNC(002AD150) { decomp::StringOrEmpty(ctx); }
DECOMP_FUNC(002AD6B0) { decomp::Com_GetField20Bits(ctx); }
DECOMP_FUNC(002AD740) { decomp::Com_GetRecord34(ctx); }
DECOMP_FUNC(002AD7F0) { decomp::Range_IsValid(ctx); }
DECOMP_FUNC(002AD850) { decomp::Fade_Start(ctx); }
DECOMP_FUNC(002AD8A0) { decomp::Fill23Words(ctx); }
DECOMP_FUNC(002AEA10) { decomp::vtosInt(ctx); }
DECOMP_FUNC(002AF810) { decomp::Loc_GetFilePath(ctx); }
DECOMP_FUNC(002AF880) { decomp::Loc_GetFileName(ctx); }
DECOMP_FUNC(002AF8D0) { decomp::Com_GetRecordName(ctx); }
DECOMP_FUNC(002AF920) { decomp::StdString_CStr(ctx); }
DECOMP_FUNC(002AFA10) { decomp::Com_DirNameSkipPath(ctx); }
DECOMP_FUNC(002AFA60) { decomp::IsShiftJisPair(ctx); }
DECOMP_FUNC(002AFA90) { decomp::Big5ToIndex(ctx); }
namespace decomp::exact {
// Ease2MinusAbs (002AFD80): xmm1 times (2 less its absolute value) (in: XMM1)
static void Ease2MinusAbs(X86Context& c) {
    Push(c, c.ecx);  // 002AFD80 push ecx
    LoadSS(c, 0, R32(0x83EBA8u));  // 002AFD81 movss xmm0, dword ptr [0x0083EBA8]
    W32(c.esp, c.xmm[1].u[0]);  // 002AFD89 movss [esp], xmm1
    c.eax = R32(c.esp);  // 002AFD8E mov eax, [esp]
    c.eax = c.eax & 0x7FFFFFFFu;  // 002AFD91 and eax, 0x7FFFFFFF
    W32(c.esp, c.eax);  // 002AFD96 mov [esp], eax
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp);  // 002AFD99 subss xmm0, [esp]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 002AFD9E mulss xmm0, xmm1
    c.ecx = Pop(c);  // 002AFDA2 pop ecx
    return Ret(c);  // 002AFDA3 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AFD80) { decomp::exact::Ease2MinusAbs(ctx); }
namespace decomp::exact {
// Q_isalnum (002B0110): 1 for a letter or digit eax, else 0 (in: EAX)
static void Q_isalnum(X86Context& c) {
    if (int32_t(c.eax) >= int32_t(0x61u)) {  // 002B0113 jl 0x002B011A
        if (int32_t(c.eax) <= int32_t(0x7Au)) goto loc_002B0131;  // 002B0118 jle 0x002B0131
    }
    if (int32_t(c.eax) >= int32_t(0x41u)) {  // 002B011D jl 0x002B0124
        if (int32_t(c.eax) <= int32_t(0x5Au)) goto loc_002B0131;  // 002B0122 jle 0x002B0131
    }
    if (int32_t(c.eax) >= int32_t(0x30u)) {  // 002B0127 jl 0x002B012E
        if (int32_t(c.eax) <= int32_t(0x39u)) goto loc_002B0131;  // 002B012C jle 0x002B0131
    }
    c.eax = 0u;  // 002B012E xor eax, eax
    return Ret(c);  // 002B0130 ret
loc_002B0131:
    c.eax = 0x1u;  // 002B0131 mov eax, 0x01
    return Ret(c);  // 002B0136 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002B0110) { decomp::exact::Q_isalnum(ctx); }
namespace decomp::exact {
// Com_UngetToken (002B05B0): the last token pushed back (an error when it already was), its line restored
static void Com_UngetToken(X86Context& c) {
    c.eax = R32(0x8D4CA0u);  // 002B05B0 mov eax, [0x008D4CA0]
    c.ecx = R32(c.eax + 0x84u);  // 002B05B5 mov ecx, [eax+0x84]
    if (c.ecx != 0) {  // 002B05BD jz 0x002B05E8
        Push(c, 0x833898u);  // 002B05BF push 0x833898
        CallAt(c, 0x002A9C10, 0x002B05C9);  // 002B05C4 call 0x002A9C10
        c.eax = R32(0x8D4CA0u);  // 002B05C9 mov eax, [0x008D4CA0]
        c.ecx = R32(0x92EFECu);  // 002B05CE mov ecx, [0x0092EFEC]
        c.esp = c.esp + 0x4u;  // 002B05D4 add esp, 0x04
        W32(0x9355D4u, c.ecx);  // 002B05D7 mov [0x009355D4], ecx
        W32(c.eax + 0x84u, 0x1u);  // 002B05DD mov dword ptr [eax+0x84], 0x01
        return Ret(c);  // 002B05E7 ret
    }
    c.edx = R32(0x92EFECu);  // 002B05E8 mov edx, [0x0092EFEC]
    W32(0x9355D4u, c.edx);  // 002B05EE mov [0x009355D4], edx
    W32(c.eax + 0x84u, 0x1u);  // 002B05F4 mov dword ptr [eax+0x84], 0x01
    return Ret(c);  // 002B05FE ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002B05B0) { decomp::exact::Com_UngetToken(ctx); }
namespace decomp::exact {
// Com_FormatTableName (002B1310): va of 0x833A5C with the name of entry eax (16-byte entries at 0x8D3990) (in: EAX)
static void Com_FormatTableName(X86Context& c) {
    c.eax = c.eax << 4u;  // 002B1310 shl eax, 0x04
    c.eax = R32(c.eax + 0x8D3990u);  // 002B1313 mov eax, [eax+0x8D3990]
    Push(c, c.eax);  // 002B1319 push eax
    Push(c, 0x833A5Cu);  // 002B131A push 0x833A5C
    CallAt(c, 0x002A93D0, 0x002B1324);  // 002B131F call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002B1324 add esp, 0x08
    return Ret(c);  // 002B1327 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002B1310) { decomp::exact::Com_FormatTableName(ctx); }
namespace decomp::exact {
// Cmd_TokenizeStringNoIgnore (002B1E40): Cmd_TokenizeString with 0
static void Cmd_TokenizeStringNoIgnore(X86Context& c) {
    Push(c, 0x0u);  // 002B1E40 push 0x00
    CallAt(c, 0x002AA8B0, 0x002B1E47);  // 002B1E42 call 0x002AA8B0
    c.ecx = Pop(c);  // 002B1E47 pop ecx
    return Ret(c);  // 002B1E48 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002B1E40) { decomp::exact::Cmd_TokenizeStringNoIgnore(ctx); }
namespace decomp::exact {
// Cmd_ArgvBuffer (002B1E70): argument eax (or "" past the count 0x934248) copied into edi, at most esi less 1
// characters, terminated (in: EAX, ESI, EDI)
static void Cmd_ArgvBuffer(X86Context& c) {
    if (c.eax >= R32(0x934248u)) {  // 002B1E76 jb 0x002B1E91
        c.ecx = c.esi - 0x1u;  // 002B1E78 lea ecx, [esi-0x01]
        Push(c, c.ecx);  // 002B1E7B push ecx
        c.eax = 0x82DFEBu;  // 002B1E7C mov eax, 0x82DFEB
        Push(c, c.eax);  // 002B1E81 push eax
        Push(c, c.edi);  // 002B1E82 push edi
        CallAt(c, 0x001EED80, 0x002B1E88);  // 002B1E83 call 0x001EED80
        c.esp = c.esp + 0xCu;  // 002B1E88 add esp, 0x0C
        W8(c.edi + c.esi * 1 - 0x1u, uint8_t(0x0u));  // 002B1E8B mov byte ptr [edi+esi*1-0x01], 0x00
        return Ret(c);  // 002B1E90 ret
    }
    c.eax = R32(c.eax * 4 + 0x92DF90u);  // 002B1E91 mov eax, [eax*4+0x92DF90]
    c.ecx = c.esi - 0x1u;  // 002B1E98 lea ecx, [esi-0x01]
    Push(c, c.ecx);  // 002B1E9B push ecx
    Push(c, c.eax);  // 002B1E9C push eax
    Push(c, c.edi);  // 002B1E9D push edi
    CallAt(c, 0x001EED80, 0x002B1EA3);  // 002B1E9E call 0x001EED80
    c.esp = c.esp + 0xCu;  // 002B1EA3 add esp, 0x0C
    W8(c.edi + c.esi * 1 - 0x1u, uint8_t(0x0u));  // 002B1EA6 mov byte ptr [edi+esi*1-0x01], 0x00
    return Ret(c);  // 002B1EAB ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002B1E70) { decomp::exact::Cmd_ArgvBuffer(ctx); }
DECOMP_FUNC(002B5900) { decomp::Q_stricmpPtrs(ctx); }
DECOMP_FUNC(002B5FA0) { decomp::Com_GetField20Plus74(ctx); }
DECOMP_FUNC(002B8400) { decomp::Com_FindValue(ctx); }
DECOMP_FUNC(002B8520) { decomp::Cvar_InfoStringBuffer(ctx); }
DECOMP_FUNC(002B8890) { decomp::Big5LeadToIndex(ctx); }
DECOMP_FUNC(002B88D0) { decomp::ShiftJisToIndex(ctx); }
DECOMP_FUNC(002B8940) { decomp::Gb2312ToIndex(ctx); }
DECOMP_FUNC(002B9040) { decomp::Q_isfilename(ctx); }
DECOMP_FUNC(002B90D0) { decomp::Com_ParseUnget(ctx); }
DECOMP_FUNC(002BA510) { decomp::Com_FormatTableName2(ctx); }

// ---- from fe_small.cpp ----
// Small methods of the front end's and the HUD's C++ objects (elements, texts, menu items, menus, dialogs, HUD
// components): getters and setters of single fields, the forwarding of a call to an owned object's vtable, alignment
// and focus setters, and a few wrappers that pass their arguments on.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction: every register the game's code sets is set the same way, pushes land where the
// game's do, calls are made at the game's stack depth with its return addresses, and tail jumps stay tail jumps (the
// callee returns straight to the caller). The objects are thiscall (ecx); a few of the game's helpers take the object
// in esi, eax or edi.
namespace decomp {
namespace {

// a tail jump: the function run on the caller's return address (it returns straight to the caller)
void Jump_fe_small(X86Context& c, uint32_t fn) {
    X86GuestFp guest_fp(c);
    x86_icall(c, kernel::g_base, fn);
}

// ---- 0x11000: UI elements, texts and menu items ----

// a jump to Z_Free (the deleting part of a destructor)
void Thunk_ZFree(X86Context& c) { Jump_fe_small(c, 0x000428D0); }
}  // namespace
}  // namespace

using namespace decomp;

DECOMP_FUNC(00011050) { Thunk_ZFree(ctx); }

// ---- from g_ents_small.cpp ----
// Small game entity and renderer command helpers: trigger touch and use callbacks passed on, damage forwarded to an
// owner, artillery and hurt thinks, turret idle and use checks, anim tree handles, string table and screenshot
// commands, fog values set by script, and a few renderer entry points passed on.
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

// Cmd_ScreenshotHigh_f: unless a screenshot is pending (0x95f6c0), the high one asked for (0x95f6bc and the
// renderer's +0x20 set, 0x897954 zero)
void Cmd_ScreenshotHigh_f(X86Context& c) {
    c.eax = R32(0x0095F6C0);
    if (c.eax == 0) {
        c.ecx = R32(0x0093FCD8);
        c.xmm[0] = X86Xmm{};
        c.eax = 1;
        W32(0x0095F6BC, c.eax);
        W32(c.ecx + 0x20, c.eax);
        W32(0x00897954, c.xmm[0].u[0]);
    }
    Ret(c);
}

// Cmd_Screenshot_f: the next screenshot number (0x98ad64) formatted (0x29680, format 0x83c3d8) into a stack buffer,
// then the shot taken (0x634d0) under that name
void Cmd_Screenshot_f(X86Context& c) {
    c.eax = R32(0x0098AD64);
    c.esp -= 0x40;
    Push(c, c.esi);
    c.eax += 1;
    Push(c, c.eax);
    Push(c, 0x0083C3D8);
    c.esi = c.esp + 0x0C;
    W32(0x0098AD64, c.eax);
    CallAt(c, 0x00029680, 0x0023740E);
    c.eax = c.esi;
    Push(c, c.eax);
    CallAt(c, 0x000634D0, 0x00237416);
    c.esp += 0x0C;
    c.esi = Pop(c);
    c.esp += 0x40;
    Ret(c);
}
}  // namespace
}  // namespace

DECOMP_FUNC(00235C20) { decomp::Cmd_ScreenshotHigh_f(ctx); }
DECOMP_FUNC(002373F0) { decomp::Cmd_Screenshot_f(ctx); }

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

// PathNodeTree_Link_r (002A9DB0): a path node linked into the node tree, down its branches (in: ECX)
void PathNodeTree_Link_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x14u);
    c.esi = R32(c.edi);
    c.eax = c.esi + 0x10u;
    W32(c.edi, c.eax);
    ua = R32(c.esi); ub = 0x0u;
    c.ebx = c.ecx;
    if (int32_t(ua) >= int32_t(ub)) {
        Push(c, c.ebp);
        c.ebp = R32(c.esp + 0x14u);
        Push(c, c.edi);
        Push(c, c.ebp);
        CallAt(c, 0x002A9DB0, 0x002A9DD1);
        Push(c, c.edi);
        Push(c, c.ebp);
        c.ecx = c.ebx;
        W32(c.esi + 0x8u, c.eax);
        CallAt(c, 0x002A9DB0, 0x002A9DDD);
        c.ebp = Pop(c);
        W32(c.esi + 0xCu, c.eax);
        c.edi = Pop(c);
        c.eax = c.esi;
        c.esi = Pop(c);
        c.ebx = Pop(c);
        return Ret(c, 0x8);
    }
    c.ecx = R32(c.esi + 0x8u);
    c.edx = R32(c.esp + 0x10u);
    c.eax = c.edx + c.ecx * 4;
    W32(c.esi + 0x8u, c.eax);
    c.edi = Pop(c);
    c.eax = c.esi;
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c, 0x8);
}

// Cmd_ExecuteRegisteredCommand (002B1EB0): a registered command found by name and run (in: EAX)
void Cmd_ExecuteRegisteredCommand(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);
    W32(0x927F50u, c.eax);
    CallAt(c, 0x002AA8B0, 0x002B1EBC);
    c.eax = R32(0x934248u);
    c.esp = c.esp + 0x4u;
    if (c.eax == 0) goto loc_002B1F2D;
    c.eax = R32(0x9284E4u);
    ua = c.eax;
    Push(c, c.edi);
    c.edi = 0x9284E4u;
    if (ua == 0) goto loc_002B1F2C;
    c.ecx = R32(0x92DF90u);
    Push(c, c.esi);
    c.edi = c.edi;
loc_002B1EE0:
    ua = c.ecx;
    c.esi = R32(c.edi);
    c.eax = R32(c.esi + 0x4u);
    if (ua == 0) goto loc_002B1F06;
    if (c.eax == 0) goto loc_002B1F06;
    Push(c, 0x1869Fu);
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x000441C0, 0x002B1EF9);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) goto loc_002B1F10;
    c.ecx = R32(0x92DF90u);
loc_002B1F06:
    ua = R32(c.esi); ub = 0x0u;
    c.edi = c.esi;
    if (ua != ub) goto loc_002B1EE0;
    c.esi = Pop(c);
    c.edi = Pop(c);
    return Ret(c);
loc_002B1F10:
    c.eax = R32(c.esi);
    W32(c.edi, c.eax);
    c.ecx = R32(0x9284E4u);
    W32(c.esi, c.ecx);
    W32(0x9284E4u, c.esi);
    c.esi = R32(c.esi + 0x8u);
    if (c.esi != 0) {
        CallAt(c, c.esi, 0x002B1F2B);
    }
    c.esi = Pop(c);
loc_002B1F2C:
    c.edi = Pop(c);
loc_002B1F2D:
    return Ret(c);
}

// Loc_PopSemicolonToken (002B86B0): the text up to the next semicolon taken off a string (in: ECX, ESI)
void Loc_PopSemicolonToken(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);
    Push(c, c.ebx);
    c.ebx = R32(c.esi + 0x18u);
    ua = c.ebx; ub = 0x10u;
    c.edx = c.esi + 0x4u;
    if (ua >= ub) {
        c.eax = R32(c.edx);
        goto loc_002B86C3;
    }
    c.eax = c.edx;
loc_002B86C3:
    Push(c, c.edi);
    c.edi = c.eax + 0x1u;
loc_002B86C7:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_002B86C7;
    ua = c.eax; ub = c.edi;
    c.eax = c.eax - c.edi;
    W32(c.esp + 0x8u, c.eax);
    c.edi = Pop(c);
    if (ua == ub) {
        c.eax = 0u;
        c.ebx = Pop(c);
        c.ecx = Pop(c);
        return Ret(c);
    }
    if (c.ebx >= 0x10u) {
        c.edx = R32(c.edx);
    }
    Push(c, 0x7Fu);
    Push(c, c.edx);
    Push(c, 0x98BB78u);
    CallAt(c, 0x001EED80, 0x002B86F0);
    Push(c, 0x3Bu);
    Push(c, 0x98BB78u);
    W8(0x98BBF7u, uint8_t(0x0u));
    CallAt(c, 0x001EF5E0, 0x002B8703);
    c.esp = c.esp + 0x14u;
    ua = c.eax;
    c.ecx = c.esi;
    if (ua != 0) {
        W8(c.eax, uint8_t(0x0u));
        c.eax = c.eax - 0x98BB78u;
        c.eax = c.eax + 1u;
        Push(c, c.eax);
        Push(c, 0x0u);
        CallAt(c, 0x00015110, 0x002B871D);
        c.eax = 0x98BB78u;
        c.ebx = Pop(c);
        c.ecx = Pop(c);
        return Ret(c);
    }
    Push(c, 0xFFFFFFFFu);
    Push(c, 0x0u);
    CallAt(c, 0x00015110, 0x002B872E);
    c.eax = 0x98BB78u;
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// Loc_FindEntryValue (002C5260): a localisation entry's value found by name (in: EDX, ECX)
void Loc_FindEntryValue(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x20u;
    Push(c, c.ebx);
    Push(c, c.esi);
    c.ebx = 0u;
    c.eax = c.edx;
    Push(c, c.edi);
    W32(c.esp + 0x28u, 0xFu);
    W32(c.esp + 0x24u, c.ebx);
    W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));
    c.esi = c.eax + 0x1u;
    c.ecx = c.ecx;
loc_002C5280:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002C5280;
    c.eax = c.eax - c.esi;
    Push(c, c.eax);
    Push(c, c.edx);
    c.ecx = c.esp + 0x18u;
    CallAt(c, 0x00015920, 0x002C5294);
    c.esi = c.esp + 0x10u;
    c.ebx = c.esp + 0xCu;
    c.edi = 0x95FEE8u;
    CallAt(c, 0x0001F2E0, 0x002C52A6);
    ua = R32(c.esp + 0x28u); ub = 0x10u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    if (ua >= ub) {
        c.eax = R32(c.esp + 0x8u);
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002C52BA);
        c.esp = c.esp + 0x4u;
    }
    c.eax = R32(c.esp);
    if (c.eax != R32(0x95FEECu)) {
        c.eax = R32(c.eax + 0x60u);
        c.esp = c.esp + 0x20u;
        return Ret(c);
    }
    c.eax = 0u;
    c.esp = c.esp + 0x20u;
    return Ret(c);
}

// Loc_FindStringEntry (002C5310): a localisation string entry found by name (in: EDX, ECX)
void Loc_FindStringEntry(X86Context& c) {
    c.esp = c.esp - 0x20u;
    Push(c, c.ebx);
    Push(c, c.esi);
    c.ebx = 0u;
    c.eax = c.edx;
    Push(c, c.edi);
    W32(c.esp + 0x28u, 0xFu);
    W32(c.esp + 0x24u, c.ebx);
    W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));
    c.esi = c.eax + 0x1u;
    c.ecx = c.ecx;
loc_002C5330:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002C5330;
    c.eax = c.eax - c.esi;
    Push(c, c.eax);
    Push(c, c.edx);
    c.ecx = c.esp + 0x18u;
    CallAt(c, 0x00015920, 0x002C5344);
    c.esi = c.esp + 0x10u;
    c.ebx = c.esp + 0xCu;
    c.edi = 0x95FEE8u;
    CallAt(c, 0x0001F2E0, 0x002C5356);
    c.eax = R32(c.esp + 0x28u);
    c.esi = 0x10u;
    if (c.eax >= c.esi) {
        c.eax = R32(c.esp + 0x14u);
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002C536D);
        c.esp = c.esp + 0x4u;
    }
    c.eax = R32(c.esp + 0xCu);
    if (c.eax == R32(0x95FEECu)) goto loc_002C53C0;
    c.ecx = R32(c.esp + 0x30u);
    if (c.ecx == 0) goto loc_002C53A7;
    c.ecx = R32(0x95FEF4u);
    if (c.ecx == 0) goto loc_002C53A7;
    if (R32(c.eax + 0x5Cu) >= c.esi) {
        c.eax = R32(c.eax + 0x48u);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebx = Pop(c);
        c.esp = c.esp + 0x20u;
        return Ret(c);
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = c.eax + 0x48u;
    c.ebx = Pop(c);
    c.esp = c.esp + 0x20u;
    return Ret(c);
loc_002C53A7:
    if (R32(c.eax + 0x40u) >= c.esi) {
        c.eax = R32(c.eax + 0x2Cu);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebx = Pop(c);
        c.esp = c.esp + 0x20u;
        return Ret(c);
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = c.eax + 0x2Cu;
    c.ebx = Pop(c);
    c.esp = c.esp + 0x20u;
    return Ret(c);
loc_002C53C0:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    c.esp = c.esp + 0x20u;
    return Ret(c);
}

// Loc_FindFlagBit (002C5700): a localisation flag's bit found by name (in: EDX, ECX)
void Loc_FindFlagBit(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x1Cu;
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x28u);
    Push(c, c.esi);
    c.ebx = 0u;
    c.eax = c.edx;
    Push(c, c.edi);
    W32(c.esp + 0x28u, 0xFu);
    W32(c.esp + 0x24u, c.ebx);
    W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));
    c.esi = c.eax + 0x1u;
loc_002C5722:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002C5722;
    c.eax = c.eax - c.esi;
    Push(c, c.eax);
    Push(c, c.edx);
    c.ecx = c.esp + 0x18u;
    CallAt(c, 0x00015920, 0x002C5736);
    c.edi = c.ebp + 0x98u;
    c.esi = c.esp + 0x10u;
    c.ebx = c.esp + 0x30u;
    CallAt(c, 0x0001F500, 0x002C5749);
    if (R32(c.esp + 0x28u) >= 0x10u) {
        c.eax = R32(c.esp + 0x14u);
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002C575A);
        c.esp = c.esp + 0x4u;
    }
    c.ecx = R32(c.ebp + 0x9Cu);
    c.eax = R32(c.esp + 0x30u);
    ua = c.eax; ub = c.ecx;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    if (ua != ub) {
        c.eax = R32(c.eax + 0x28u);
        c.esp = c.esp + 0x1Cu;
        return Ret(c, 0x4);
    }
    c.eax = 0u;
    c.esp = c.esp + 0x1Cu;
    return Ret(c, 0x4);
}

// Loc_ReplaceNewlineEscapes (002C5920): the "\n" escapes of a string replaced with new lines (in: EAX)
void Loc_ReplaceNewlineEscapes(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);
    c.esi = c.eax;
    if ((uint32_t(R8(0x98BCF8u)) & 0x1u) == 0) {
        c.edx = R32(0x98BCF8u);
        c.edx = c.edx | 0x1u;
        Push(c, 0x379960u);
        W32(0x98BCF8u, c.edx);
        W32(0x98BCF4u, 0xFu);
        W32(0x98BCF0u, 0x0u);
        W8(0x98BCE0u, uint8_t(0x0u));
        CallAt(c, 0x001EED36, 0x002C5960);
        c.esp = c.esp + 0x4u;
    }
    c.eax = c.esi;
    c.edx = c.eax + 0x1u;
loc_002C5968:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_002C5968;
    c.eax = c.eax - c.edx;
    Push(c, c.eax);
    Push(c, c.esi);
    c.ecx = 0x98BCDCu;
    CallAt(c, 0x00015920, 0x002C597D);
    Push(c, 0x2u);
    Push(c, 0x82D278u);
    Push(c, 0x98BCDCu);
    c.eax = 0u;
    CallAt(c, 0x0001F950, 0x002C5990);
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.esi = 0x10u;
    if (ua == ub) goto loc_002C59DD;
    c.ebx = c.ebx;
loc_002C59A0:
    ua = R32(0x98BCF4u); ub = c.esi;
    c.ecx = R32(0x98BCE0u);
    if (ua < ub) {
        c.ecx = 0x98BCE0u;
    }
    W8(c.ecx + c.eax * 1, uint8_t(0xAu));
    Push(c, 0x1u);
    c.eax = c.eax + 1u;
    Push(c, c.eax);
    c.ecx = 0x98BCDCu;
    CallAt(c, 0x00015110, 0x002C59C5);
    Push(c, 0x2u);
    Push(c, 0x82D278u);
    Push(c, 0x98BCDCu);
    c.eax = 0u;
    CallAt(c, 0x0001F950, 0x002C59D8);
    if (c.eax != 0xFFFFFFFFu) goto loc_002C59A0;
loc_002C59DD:
    ua = R32(0x98BCF4u); ub = c.esi;
    c.eax = R32(0x98BCE0u);
    c.esi = Pop(c);
    if (ua < ub) {
        c.eax = 0x98BCE0u;
    }
    return Ret(c);
}
}  // namespace
}  // namespace
namespace decomp::exact {
// Str_StripLineComments (002A99A0): (ECX text): "//" comments taken out of the text up to each line end (in: ECX,
// EDX, EAX, EBX)
static void Str_StripLineComments(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 002A99A0 push esi
    Push(c, c.edi);  // 002A99A1 push edi
    c.edi = 0u;  // 002A99A2 xor edi, edi
    ua = c.ecx;
    c.esi = c.ecx;  // 002A99A6 mov esi, ecx
    if (ua == 0) goto loc_002A9A23;  // 002A99A8 jz 0x002A9A23
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 002A99AA mov dl, byte ptr [ecx]
    if ((c.edx & 0xFF) == 0) goto loc_002A9A23;  // 002A99AE jz 0x002A9A23
    SetLow8(c.eax, 0x2Fu);  // 002A99B0 mov al, 0x2F
    Push(c, c.ebx);  // 002A99B2 push ebx
loc_002A99B3:
    if ((c.edx & 0xFF) == 0xDu) goto loc_002A9A17;  // 002A99B6 jz 0x002A9A17
    if ((c.edx & 0xFF) == 0xAu) goto loc_002A9A17;  // 002A99BB jz 0x002A9A17
    if ((c.edx & 0xFF) != (c.eax & 0xFF)) goto loc_002A9A17;  // 002A99BF jnz 0x002A9A17
    SetLow8(c.ebx, uint32_t(R8(c.ecx + 0x1u)));  // 002A99C1 mov bl, byte ptr [ecx+0x01]
    if ((c.ebx & 0xFF) != (c.eax & 0xFF)) goto loc_002A99DF;  // 002A99C6 jnz 0x002A99DF
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 002A99C8 mov dl, byte ptr [ecx]
    if ((c.edx & 0xFF) == 0) goto loc_002A9A1C;  // 002A99CC jz 0x002A9A1C
    c.edi = c.edi;  // 002A99CE mov edi, edi
loc_002A99D0:
    if ((c.edx & 0xFF) == 0xAu) goto loc_002A9A1C;  // 002A99D3 jz 0x002A9A1C
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x1u)));  // 002A99D5 mov dl, byte ptr [ecx+0x01]
    c.ecx = c.ecx + 1u;  // 002A99D8 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_002A99D0;  // 002A99DB jnz 0x002A99D0
    goto loc_002A9A1C;  // 002A99DD jmp 0x002A9A1C
loc_002A99DF:
    if ((c.ebx & 0xFF) != 0x2Au) goto loc_002A9A17;  // 002A99E2 jnz 0x002A9A17
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 002A99E4 mov dl, byte ptr [ecx]
    if ((c.edx & 0xFF) == 0) goto loc_002A9A1C;  // 002A99E8 jz 0x002A9A1C
    c.ebx = c.ebx;  // 002A99EA lea ebx, [ebx]
loc_002A99F0:
    if ((c.edx & 0xFF) == 0x2Au) {  // 002A99F3 jnz 0x002A99FA
        if (uint32_t(R8(c.ecx + 0x1u)) == (c.eax & 0xFF)) goto loc_002A9A0D;  // 002A99F8 jz 0x002A9A0D
    }
    if ((c.edx & 0xFF) == 0xAu) {  // 002A99FD jnz 0x002A9A03
        W8(c.esi, uint8_t((c.edx & 0xFF)));  // 002A99FF mov byte ptr [esi], dl
        c.esi = c.esi + 1u;  // 002A9A01 inc esi
        c.edi = c.edi + 1u;  // 002A9A02 inc edi
    }
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x1u)));  // 002A9A03 mov dl, byte ptr [ecx+0x01]
    c.ecx = c.ecx + 1u;  // 002A9A06 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_002A99F0;  // 002A9A09 jnz 0x002A99F0
    goto loc_002A9A1C;  // 002A9A0B jmp 0x002A9A1C
loc_002A9A0D:
    if (uint32_t(R8(c.ecx)) == 0x0u) goto loc_002A9A1C;  // 002A9A10 jz 0x002A9A1C
    c.ecx = c.ecx + 0x2u;  // 002A9A12 add ecx, 0x02
    goto loc_002A9A1C;  // 002A9A15 jmp 0x002A9A1C
loc_002A9A17:
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 002A9A17 mov byte ptr [esi], dl
    c.esi = c.esi + 1u;  // 002A9A19 inc esi
    c.edi = c.edi + 1u;  // 002A9A1A inc edi
    c.ecx = c.ecx + 1u;  // 002A9A1B inc ecx
loc_002A9A1C:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 002A9A1C mov dl, byte ptr [ecx]
    if ((c.edx & 0xFF) != 0) goto loc_002A99B3;  // 002A9A20 jnz 0x002A99B3
    c.ebx = Pop(c);  // 002A9A22 pop ebx
loc_002A9A23:
    c.eax = c.edi;  // 002A9A23 mov eax, edi
    c.edi = Pop(c);  // 002A9A25 pop edi
    W8(c.esi, uint8_t(0x0u));  // 002A9A26 mov byte ptr [esi], 0x00
    c.esi = Pop(c);  // 002A9A29 pop esi
    return Ret(c);  // 002A9A2A ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002A99A0) { decomp::exact::Str_StripLineComments(ctx); }
DECOMP_FUNC(002A9DB0) { decomp::PathNodeTree_Link_r(ctx); }
DECOMP_FUNC(002B1EB0) { decomp::Cmd_ExecuteRegisteredCommand(ctx); }
DECOMP_FUNC(002B86B0) { decomp::Loc_PopSemicolonToken(ctx); }
DECOMP_FUNC(002C5260) { decomp::Loc_FindEntryValue(ctx); }
DECOMP_FUNC(002C5310) { decomp::Loc_FindStringEntry(ctx); }
DECOMP_FUNC(002C5700) { decomp::Loc_FindFlagBit(ctx); }
DECOMP_FUNC(002C5920) { decomp::Loc_ReplaceNewlineEscapes(ctx); }

// ---- from g_mid_small4.cpp ----
// Mid-sized actor, game entity, vehicle, weapon, path node and localisation functions with drafts complete in 0x200000-0x2F3FFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_mid_small4.h) and in play.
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

// Loc_AddStringEntry (002C5400): a localisation string entry added (in: ECX)
void Loc_AddStringEntry(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x1Cu;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x28u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x2Cu);
    if (R32(c.edi + 0x54u) >= 0x10u) {
        c.eax = R32(c.edi + 0x40u);
        goto loc_002C541C;
    }
    c.eax = c.edi + 0x40u;
loc_002C541C:
    Push(c, c.ebx);
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, 0x82D7D0u);
    CallAt(c, 0x002A93D0, 0x002C5429);
    c.esp = c.esp + 0xCu;
    c.ebx = 0u;
    c.ecx = c.eax;
    W32(c.esp + 0x28u, 0xFu);
    W32(c.esp + 0x24u, c.ebx);
    W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));
    c.esi = c.ecx + 0x1u;
loc_002C5443:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));
    c.ecx = c.ecx + 1u;
    if ((c.edx & 0xFF) != (c.ebx & 0xFF)) goto loc_002C5443;
    c.ecx = c.ecx - c.esi;
    Push(c, c.ecx);
    Push(c, c.eax);
    c.ecx = c.esp + 0x18u;
    CallAt(c, 0x00015920, 0x002C5457);
    c.edi = c.edi + 0x78u;
    c.esi = c.esp + 0x10u;
    c.ebx = c.esp + 0x34u;
    CallAt(c, 0x0001F2E0, 0x002C5467);
    ua = R32(c.esp + 0x28u); ub = 0x10u;
    c.ebx = Pop(c);
    if (ua >= ub) {
        c.edx = R32(c.esp + 0x10u);
        Push(c, c.edx);
        CallAt(c, 0x000428D0, 0x002C5479);
        c.esp = c.esp + 0x4u;
    }
    c.edi = R32(c.esp + 0x2Cu);
    c.esi = R32(c.esp + 0x30u);
    if (c.esi == R32(c.edi + 0x7Cu)) goto loc_002C5583;
    c.eax = R32(c.esp + 0x34u);
    c.esi = c.esi + 0x28u;
    if (c.eax != 0) goto loc_002C550B;
    c.eax = R32(c.edi + 0x74u);
    if (c.eax != 0) goto loc_002C550B;
    Push(c, 0x833278u);
    Push(c, c.ebp);
    CallAt(c, 0x001F1443, 0x002C54AA);
    c.esp = c.esp + 0x8u;
    if (c.eax == 0) {
        Push(c, 0xFFFFFFFFu);
        Push(c, c.eax);
        c.eax = c.edi + 0x20u;
        Push(c, c.eax);
        c.ecx = c.esi;
        CallAt(c, 0x00014CE0, 0x002C54BF);
        c.eax = R32(c.edi + 0x84u);
        if (c.eax == 0) goto loc_002C5583;
        c.esi = c.esi + 0x1Cu;
        Push(c, c.esi);
        c.edx = 0x833284u;
        CallAt(c, 0x0001EDD0, 0x002C54DB);
        Push(c, c.esi);
        c.ecx = 0x833278u;
        CallAt(c, 0x0001EDF0, 0x002C54E6);
        Push(c, c.esi);
        c.ecx = 0x833280u;
        CallAt(c, 0x0001EDF0, 0x002C54F1);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        c.esp = c.esp + 0x1Cu;
        return Ret(c, 0xC);
    }
    Push(c, c.esi);
    c.edx = c.ebp;
    CallAt(c, 0x0001EDD0, 0x002C5502);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x1Cu;
    return Ret(c, 0xC);
loc_002C550B:
    c.eax = c.ebp;
    c.edx = c.eax + 0x1u;
loc_002C5510:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_002C5510;
    c.eax = c.eax - c.edx;
    Push(c, c.eax);
    Push(c, c.ebp);
    c.ecx = c.esi;
    CallAt(c, 0x00015920, 0x002C5522);
    c.eax = R32(c.edi + 0x84u);
    if (c.eax == 0) goto loc_002C5565;
    c.esi = c.esi + 0x1Cu;
    Push(c, 0x1u);
    Push(c, 0x833284u);
    c.ecx = c.esi;
    CallAt(c, 0x00015920, 0x002C553D);
    c.eax = c.ebp;
    c.edx = c.eax + 0x1u;
loc_002C5542:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_002C5542;
    c.eax = c.eax - c.edx;
    c.ecx = c.ebp;
    c.edx = c.esi;
    CallAt(c, 0x00020890, 0x002C5554);
    c.eax = 0x1u;
    c.ecx = 0x833280u;
    c.edx = c.esi;
    CallAt(c, 0x00020890, 0x002C5565);
loc_002C5565:
    c.eax = c.ebp;
    c.edx = c.eax + 0x1u;
    c.ebx = c.ebx;
loc_002C5570:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_002C5570;
    c.eax = c.eax - c.edx;
    Push(c, c.eax);
    Push(c, c.ebp);
    c.ecx = c.edi + 0x20u;
    CallAt(c, 0x00015920, 0x002C5583);
loc_002C5583:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x1Cu;
    return Ret(c, 0xC);
}

// Loc_BeginReference (002C5590): a localisation reference started
void Loc_BeginReference(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x58u;
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x64u);
    ua = R32(c.ebp + 0x54u); ub = 0x10u;
    Push(c, c.esi);
    if (ua >= ub) {
        c.eax = R32(c.ebp + 0x40u);
        goto loc_002C55A8;
    }
    c.eax = c.ebp + 0x40u;
loc_002C55A8:
    c.ecx = R32(c.esp + 0x6Cu);
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, 0x82D7D0u);
    CallAt(c, 0x002A93D0, 0x002C55B8);
    c.esp = c.esp + 0xCu;
    c.ebx = 0u;
    c.ecx = c.eax;
    W32(c.esp + 0x24u, 0xFu);
    W32(c.esp + 0x20u, c.ebx);
    W8(c.esp + 0x10u, uint8_t((c.ebx & 0xFF)));
    c.esi = c.ecx + 0x1u;
loc_002C55D2:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));
    c.ecx = c.ecx + 1u;
    if ((c.edx & 0xFF) != (c.ebx & 0xFF)) goto loc_002C55D2;
    Push(c, c.edi);
    c.ecx = c.ecx - c.esi;
    Push(c, c.ecx);
    Push(c, c.eax);
    c.ecx = c.esp + 0x18u;
    CallAt(c, 0x00015920, 0x002C55E7);
    c.edi = c.ebp + 0x78u;
    c.esi = c.esp + 0x10u;
    c.ebx = c.esp + 0x6Cu;
    CallAt(c, 0x0001F2E0, 0x002C55F7);
    if (R32(c.esp + 0x28u) >= 0x10u) {
        c.edx = R32(c.esp + 0x14u);
        Push(c, c.edx);
        CallAt(c, 0x000428D0, 0x002C5608);
        c.esp = c.esp + 0x4u;
    }
    c.eax = R32(c.esp + 0x6Cu);
    c.ecx = R32(c.ebp + 0x7Cu);
    c.ebx = 0u;
    if (c.eax != c.ecx) goto loc_002C56D3;
    ua = R32(c.ebp + 0x54u); ub = 0x10u;
    c.esi = 0xFu;
    W32(c.esp + 0x44u, c.esi);
    W32(c.esp + 0x40u, c.ebx);
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));
    W32(c.esp + 0x60u, c.esi);
    W32(c.esp + 0x5Cu, c.ebx);
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));
    W32(c.esp + 0x64u, c.ebx);
    if (ua >= ub) {
        c.eax = R32(c.ebp + 0x40u);
        goto loc_002C564B;
    }
    c.eax = c.ebp + 0x40u;
loc_002C564B:
    c.ecx = R32(c.esp + 0x70u);
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, 0x82D7D0u);
    CallAt(c, 0x002A93D0, 0x002C565B);
    c.ecx = c.eax;
    W32(c.esp + 0x34u, c.esi);
    c.esp = c.esp + 0xCu;
    W32(c.esp + 0x24u, c.ebx);
    W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));
    c.esi = c.ecx + 0x1u;
loc_002C5670:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));
    c.ecx = c.ecx + 1u;
    if ((c.edx & 0xFF) != (c.ebx & 0xFF)) goto loc_002C5670;
    c.ecx = c.ecx - c.esi;
    Push(c, c.ecx);
    Push(c, c.eax);
    c.ecx = c.esp + 0x18u;
    CallAt(c, 0x00015920, 0x002C5684);
    Push(c, c.edi);
    c.eax = c.esp + 0x14u;
    CallAt(c, 0x0001F1F0, 0x002C568E);
    Push(c, 0xFFFFFFFFu);
    c.esi = c.eax;
    Push(c, c.ebx);
    c.edx = c.esp + 0x34u;
    Push(c, c.edx);
    c.ecx = c.esi;
    CallAt(c, 0x00014CE0, 0x002C569F);
    Push(c, 0xFFFFFFFFu);
    Push(c, c.ebx);
    c.eax = c.esp + 0x50u;
    Push(c, c.eax);
    c.ecx = c.esi + 0x1Cu;
    CallAt(c, 0x00014CE0, 0x002C56AF);
    c.ecx = R32(c.esp + 0x64u);
    W32(c.esi + 0x38u, c.ecx);
    if (R32(c.esp + 0x28u) >= 0x10u) {
        c.edx = R32(c.esp + 0x14u);
        Push(c, c.edx);
        CallAt(c, 0x000428D0, 0x002C56C7);
        c.esp = c.esp + 0x4u;
    }
    c.esi = c.esp + 0x2Cu;
    CallAt(c, 0x0001DAF0, 0x002C56D3);
loc_002C56D3:
    c.esi = R32(c.esp + 0x70u);
    c.eax = c.esi;
    c.edx = c.eax + 0x1u;
    c.edi = Pop(c);
    c.ecx = c.ecx;
loc_002C56E0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002C56E0;
    c.eax = c.eax - c.edx;
    Push(c, c.eax);
    Push(c, c.esi);
    c.ecx = c.ebp + 0x4u;
    CallAt(c, 0x00015920, 0x002C56F3);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x58u;
    return Ret(c, 0x8);
}

// Loc_FindReferenceEntry (002C5780): a localisation reference's entry found (in: EAX)
void Loc_FindReferenceEntry(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);
    c.esi = c.eax;
    ua = uint32_t(R8(0x98BCD8u)); ub = 0x1u;
    Push(c, c.edi);
    if ((ua & ub) == 0) {
        c.edx = R32(0x98BCD8u);
        c.edx = c.edx | 0x1u;
        Push(c, 0x379990u);
        W32(0x98BCD8u, c.edx);
        W32(0x98BCD4u, 0xFu);
        W32(0x98BCD0u, 0x0u);
        W8(0x98BCC0u, uint8_t(0x0u));
        CallAt(c, 0x001EED36, 0x002C57C1);
        c.esp = c.esp + 0x4u;
    }
    Push(c, 0x0u);
    Push(c, 0x82DFEBu);
    c.ecx = 0x98BCBCu;
    CallAt(c, 0x00015920, 0x002C57D5);
loc_002C57D5:
    SetLow8(c.eax, uint32_t(R8(c.esi)));
    if ((c.eax & 0xFF) != 0x20u) {
        if ((c.eax & 0xFF) != 0x9u) goto loc_002C57E2;
    }
    c.esi = c.esi + 1u;
    goto loc_002C57D5;
loc_002C57E2:
    if (uint32_t(R8(c.esi)) == 0x22u) {
        c.esi = c.esi + 1u;
    }
    c.eax = c.esi;
    c.edx = c.eax + 0x1u;
    c.ecx = c.ecx;
loc_002C57F0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_002C57F0;
    c.eax = c.eax - c.edx;
    Push(c, c.eax);
    Push(c, c.esi);
    c.ecx = 0x98BCBCu;
    CallAt(c, 0x00015920, 0x002C5805);
    if (uint32_t(R8(c.esi)) == 0x0u) goto loc_002C5907;
    c.edi = c.edi;
loc_002C5810:
    c.edi = R32(0x98BCD4u);
    ua = c.edi; ub = 0x10u;
    c.eax = R32(0x98BCC0u);
    c.ecx = c.eax;
    if (ua < ub) {
        c.ecx = 0x98BCC0u;
    }
    c.esi = c.ecx + 0x1u;
    c.ebx = c.ebx;
loc_002C5830:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));
    c.ecx = c.ecx + 1u;
    if ((c.edx & 0xFF) != 0) goto loc_002C5830;
    c.ecx = c.ecx - c.esi;
    ua = c.edi; ub = 0x10u;
    c.edx = c.eax;
    if (ua < ub) {
        c.edx = 0x98BCC0u;
    }
    if (uint32_t(R8(c.edx + c.ecx * 1 - 0x1u)) == 0x20u) goto loc_002C587C;
    ua = c.edi; ub = 0x10u;
    c.ecx = c.eax;
    if (ua < ub) {
        c.ecx = 0x98BCC0u;
    }
    c.esi = c.ecx + 0x1u;
    goto loc_002C5860;
loc_002C5860:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));
    c.ecx = c.ecx + 1u;
    if ((c.edx & 0xFF) != 0) goto loc_002C5860;
    c.ecx = c.ecx - c.esi;
    ua = c.edi; ub = 0x10u;
    c.edx = c.eax;
    if (ua < ub) {
        c.edx = 0x98BCC0u;
    }
    if (uint32_t(R8(c.edx + c.ecx * 1 - 0x1u)) != 0x9u) goto loc_002C58AC;
loc_002C587C:
    if (c.edi < 0x10u) {
        c.eax = 0x98BCC0u;
    }
    c.edx = c.eax + 0x1u;
    c.esp = c.esp;
loc_002C5890:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_002C5890;
    c.eax = c.eax - c.edx;
    Push(c, 0x1u);
    c.eax = c.eax - 1u;
    Push(c, c.eax);
    c.ecx = 0x98BCBCu;
    CallAt(c, 0x00015110, 0x002C58A7);
    goto loc_002C5810;
loc_002C58AC:
    ua = c.edi; ub = 0x10u;
    c.ecx = c.eax;
    if (ua < ub) {
        c.ecx = 0x98BCC0u;
    }
    c.esi = c.ecx + 0x1u;
    goto loc_002C58C0;
loc_002C58C0:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));
    c.ecx = c.ecx + 1u;
    if ((c.edx & 0xFF) != 0) goto loc_002C58C0;
    c.ecx = c.ecx - c.esi;
    ua = c.edi; ub = 0x10u;
    c.edx = c.eax;
    if (ua < ub) {
        c.edx = 0x98BCC0u;
    }
    if (uint32_t(R8(c.edx + c.ecx * 1 - 0x1u)) != 0x22u) goto loc_002C5912;
    if (c.edi < 0x10u) {
        c.eax = 0x98BCC0u;
    }
    c.edx = c.eax + 0x1u;
    c.esp = c.esp;
loc_002C58F0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_002C58F0;
    c.eax = c.eax - c.edx;
    Push(c, 0x1u);
    c.eax = c.eax - 1u;
    Push(c, c.eax);
    c.ecx = 0x98BCBCu;
    CallAt(c, 0x00015110, 0x002C5907);
loc_002C5907:
    c.eax = R32(0x98BCC0u);
    c.edi = R32(0x98BCD4u);
loc_002C5912:
    ua = c.edi; ub = 0x10u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    if (ua < ub) {
        c.eax = 0x98BCC0u;
    }
    return Ret(c);
}

// Loc_RegisterFlag (002CA660): a localisation flag registered (in: EAX)
void Loc_RegisterFlag(X86Context& c) {
    c.esp = c.esp - 0x1Cu;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x24u);
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.esi = c.eax;
    Push(c, c.ebx);
    c.edx = c.esi;
    CallAt(c, 0x002C5700, 0x002CA675);
    c.ebp = c.eax;
    if (c.ebp != 0) goto loc_002CA74A;
    W32(c.esp + 0x24u, c.eax);
    W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));
    c.eax = c.esi;
    W32(c.esp + 0x28u, 0xFu);
    c.edx = c.eax + 0x1u;
loc_002CA694:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_002CA694;
    c.eax = c.eax - c.edx;
    Push(c, c.eax);
    Push(c, c.esi);
    c.ecx = c.esp + 0x18u;
    CallAt(c, 0x00015920, 0x002CA6A8);
    c.edi = c.ebx + 0x88u;
    c.ecx = c.esp + 0x10u;
    c.eax = c.edi;
    CallAt(c, 0x0001F370, 0x002CA6B9);
    if (R32(c.esp + 0x28u) >= 0x10u) {
        c.eax = R32(c.esp + 0x14u);
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002CA6CA);
        c.esp = c.esp + 0x4u;
    }
    c.eax = R32(c.edi + 0x4u);
    if (c.eax != 0) {
        c.ecx = R32(c.edi + 0x8u);
        c.ecx = c.ecx - c.eax;
        c.eax = 0x92492493u;
        { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
        c.edx = c.edx + c.ecx;
        c.edx = uint32_t(int32_t(c.edx) >> 4u);
        c.eax = c.edx;
        c.eax = c.eax >> 31u;
        c.eax = c.eax + c.edx;
    }
    c.ecx = c.eax - 0x1u;
    c.ebp = 0x1u;
    c.eax = c.esi;
    c.ebp = c.ebp << (c.ecx & 31);
    W32(c.esp + 0x28u, 0xFu);
    W32(c.esp + 0x24u, 0x0u);
    W8(c.esp + 0x14u, uint8_t(0x0u));
    c.edx = c.eax + 0x1u;
loc_002CA710:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_002CA710;
    c.eax = c.eax - c.edx;
    Push(c, c.eax);
    Push(c, c.esi);
    c.ecx = c.esp + 0x18u;
    CallAt(c, 0x00015920, 0x002CA724);
    c.ecx = c.ebx + 0x98u;
    Push(c, c.ecx);
    c.eax = c.esp + 0x14u;
    CallAt(c, 0x0001F460, 0x002CA734);
    W32(c.eax, c.ebp);
    if (R32(c.esp + 0x28u) < 0x10u) goto loc_002CA74A;
    c.edx = R32(c.esp + 0x14u);
    Push(c, c.edx);
    CallAt(c, 0x000428D0, 0x002CA747);
    c.esp = c.esp + 0x4u;
loc_002CA74A:
    if (R32(c.ebx + 0x54u) >= 0x10u) {
        c.eax = R32(c.ebx + 0x40u);
        goto loc_002CA758;
    }
    c.eax = c.ebx + 0x40u;
loc_002CA758:
    c.ecx = R32(c.esp + 0x34u);
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, 0x82D7D0u);
    CallAt(c, 0x002A93D0, 0x002CA768);
    c.ecx = c.eax;
    c.esp = c.esp + 0xCu;
    W32(c.esp + 0x28u, 0xFu);
    W32(c.esp + 0x24u, 0x0u);
    W8(c.esp + 0x14u, uint8_t(0x0u));
    c.esi = c.ecx + 0x1u;
loc_002CA785:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));
    c.ecx = c.ecx + 1u;
    if ((c.edx & 0xFF) != 0) goto loc_002CA785;
    c.ecx = c.ecx - c.esi;
    Push(c, c.ecx);
    Push(c, c.eax);
    c.ecx = c.esp + 0x18u;
    CallAt(c, 0x00015920, 0x002CA799);
    c.edi = c.ebx + 0x78u;
    c.esi = c.esp + 0x10u;
    c.ebx = c.esp + 0x34u;
    CallAt(c, 0x0001F2E0, 0x002CA7A9);
    if (R32(c.esp + 0x28u) >= 0x10u) {
        c.edx = R32(c.esp + 0x14u);
        Push(c, c.edx);
        CallAt(c, 0x000428D0, 0x002CA7BA);
        c.esp = c.esp + 0x4u;
    }
    c.ecx = R32(c.esp + 0x30u);
    c.eax = R32(c.esp + 0x34u);
    if (c.eax != R32(c.ecx + 0x7Cu)) {
        W32(c.eax + 0x60u, R32(c.eax + 0x60u) | c.ebp);
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x1Cu;
    return Ret(c, 0x8);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002C5400) { decomp::Loc_AddStringEntry(ctx); }
DECOMP_FUNC(002C5590) { decomp::Loc_BeginReference(ctx); }
DECOMP_FUNC(002C5780) { decomp::Loc_FindReferenceEntry(ctx); }
DECOMP_FUNC(002CA660) { decomp::Loc_RegisterFlag(ctx); }

// ---- from g_small4.cpp ----
// Small ragdoll, memory pool, game entity, trigger, turret and command helpers in 0x225000-0x26FFFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_small4.h) and in play.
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

// Mem_InitSmallBlockPools (00236C80): the FX particle library set up and the small block pools added, then the large
// ones; the pool heap made from a zone block (in: EBX)
void Mem_InitSmallBlockPools(X86Context& c) {
    uint32_t ua = 0;
    ua = (c.ebx & 0xFF);
    W8(0x95F6DCu, uint8_t((c.ebx & 0xFF)));
    if (ua != 0) {
        c.eax = 0x400000u;
    }
    Push(c, c.eax);
    CallAt(c, 0x0009B680, 0x00236C95);
    Push(c, 0x1F4u);
    CallAt(c, 0x0009B690, 0x00236C9F);
    Push(c, 0xFAu);
    CallAt(c, 0x0009B6A0, 0x00236CA9);
    Push(c, 0xC8u);
    CallAt(c, 0x0009B6B0, 0x00236CB3);
    c.esp = c.esp + 0x10u;
    CallAt(c, 0x0009C070, 0x00236CBB);
    if ((c.ebx & 0xFF) != 0) {
        CallAt(c, 0x00234A00, 0x00236CC4);
        goto loc_00236CFC;
    }
    Push(c, 0x10u);
    Push(c, 0x190u);
    CallAt(c, 0x0009C050, 0x00236CD2);
    Push(c, 0x20u);
    Push(c, 0x190u);
    CallAt(c, 0x0009C050, 0x00236CDE);
    Push(c, 0x40u);
    Push(c, 0x190u);
    CallAt(c, 0x0009C050, 0x00236CEA);
    Push(c, 0x80u);
    Push(c, 0x190u);
    CallAt(c, 0x0009C050, 0x00236CF9);
    c.esp = c.esp + 0x20u;
loc_00236CFC:
    Push(c, 0x494u);
    CallAt(c, 0x00042C10, 0x00236D06);
    c.esp = c.esp + 0x4u;
    if (c.eax != 0) {
        Push(c, 0x40000u);
        c.ecx = c.eax;
        CallAt(c, 0x00042DA0, 0x00236D19);
        W32(0x95F6D8u, c.eax);
        return Ret(c);
    }
    W32(0x95F6D8u, 0x0u);
    return Ret(c);
}

// Cmd_EmptyStub_248C10 (00248C10): an empty console command
void Cmd_EmptyStub_248C10(X86Context& c) {
    return Ret(c);
}

// Cmd_EmptyStub_248C40 (00248C40): an empty console command
void Cmd_EmptyStub_248C40(X86Context& c) {
    return Ret(c);
}

// Cmd_EmptyStub_248C50 (00248C50): an empty console command
void Cmd_EmptyStub_248C50(X86Context& c) {
    return Ret(c);
}

// Cmd_EmptyStub_248CA0 (00248CA0): an empty console command
void Cmd_EmptyStub_248CA0(X86Context& c) {
    return Ret(c);
}

// Cmd_EmptyStub_248CB0 (00248CB0): an empty console command
void Cmd_EmptyStub_248CB0(X86Context& c) {
    return Ret(c);
}

// Cmd_ToggleDebugView5_f (00248CC0): the renderer's debug view mode toggled between 5 and 0
void Cmd_ToggleDebugView5_f(X86Context& c) {
    CallAt(c, 0x00045620, 0x00248CC5);
    if (c.eax == 0x5u) {
        Push(c, 0x0u);
        CallAt(c, 0x00045610, 0x00248CD1);
        c.esp = c.esp + 0x4u;
        return Ret(c);
    }
    Push(c, 0x5u);
    CallAt(c, 0x00045610, 0x00248CDC);
    c.ecx = Pop(c);
    return Ret(c);
}

// Cmd_ToggleDebugView4_f (00248CE0): the renderer's debug view mode toggled between 4 and 0
void Cmd_ToggleDebugView4_f(X86Context& c) {
    CallAt(c, 0x00045620, 0x00248CE5);
    if (c.eax == 0x4u) {
        Push(c, 0x0u);
        CallAt(c, 0x00045610, 0x00248CF1);
        c.esp = c.esp + 0x4u;
        return Ret(c);
    }
    Push(c, 0x4u);
    CallAt(c, 0x00045610, 0x00248CFC);
    c.ecx = Pop(c);
    return Ret(c);
}

// Cmd_ToggleDebugView3_f (00248D00): the renderer's debug view mode toggled between 3 and 0
void Cmd_ToggleDebugView3_f(X86Context& c) {
    CallAt(c, 0x00045620, 0x00248D05);
    if (c.eax == 0x3u) {
        Push(c, 0x0u);
        CallAt(c, 0x00045610, 0x00248D11);
        c.esp = c.esp + 0x4u;
        return Ret(c);
    }
    Push(c, 0x3u);
    CallAt(c, 0x00045610, 0x00248D1C);
    c.ecx = Pop(c);
    return Ret(c);
}

// Cmd_ToggleDebugView1_f (00248D20): the renderer's debug view mode toggled between 1 and 0
void Cmd_ToggleDebugView1_f(X86Context& c) {
    CallAt(c, 0x00045620, 0x00248D25);
    if (c.eax == 0x1u) {
        Push(c, 0x0u);
        CallAt(c, 0x00045610, 0x00248D31);
        c.esp = c.esp + 0x4u;
        return Ret(c);
    }
    Push(c, 0x1u);
    CallAt(c, 0x00045610, 0x00248D3C);
    c.ecx = Pop(c);
    return Ret(c);
}

// Cmd_ToggleDebugView2_f (00248D40): the renderer's debug view mode toggled between 2 and 0
void Cmd_ToggleDebugView2_f(X86Context& c) {
    CallAt(c, 0x00045620, 0x00248D45);
    if (c.eax == 0x2u) {
        Push(c, 0x0u);
        CallAt(c, 0x00045610, 0x00248D51);
        c.esp = c.esp + 0x4u;
        return Ret(c);
    }
    Push(c, 0x2u);
    CallAt(c, 0x00045610, 0x00248D5C);
    c.ecx = Pop(c);
    return Ret(c);
}

// Cmd_ToggleFlag902B68To2_f (00248D60): the byte 0x902B68 toggled between 2 and 0 (in: EAX)
void Cmd_ToggleFlag902B68To2_f(X86Context& c) {
    SetLow8(c.eax, (uint32_t(R8(0x902B68u)) == 0x2u) ? 1u : 0u);
    SetLow8(c.eax, (c.eax & 0xFF) - 1u);
    c.eax = c.eax & 0x2u;
    W8(0x902B68u, uint8_t((c.eax & 0xFF)));
    return Ret(c);
}

// Cmd_EmptyStub_248D80 (00248D80): an empty console command
void Cmd_EmptyStub_248D80(X86Context& c) {
    return Ret(c);
}

// Cmd_ToggleFlag902B68To1_f (00248DA0): the byte 0x902B68 set to 1 unless it is 1, else 0 (in: EAX)
void Cmd_ToggleFlag902B68To1_f(X86Context& c) {
    SetLow8(c.eax, (uint32_t(R8(0x902B68u)) != 0x1u) ? 1u : 0u);
    W8(0x902B68u, uint8_t((c.eax & 0xFF)));
    return Ret(c);
}

// Cmd_EmptyStub_248DC0 (00248DC0): an empty console command
void Cmd_EmptyStub_248DC0(X86Context& c) {
    return Ret(c);
}

// Cmd_NglToggleShader_f (0024D160): with two arguments, the second (copied to a local buffer) names an ngl shader to
// toggle
void Cmd_NglToggleShader_f(X86Context& c) {
    c.eax = R32(0x934248u);
    c.esp = c.esp - 0x100u;
    if (c.eax == 0x2u) {
        c.eax = R32(0x92DF94u);
        Push(c, 0xFFu);
        Push(c, c.eax);
        c.ecx = c.esp + 0x8u;
        Push(c, c.ecx);
        CallAt(c, 0x001EED80, 0x0024D185);
        c.edx = c.esp + 0xCu;
        Push(c, c.edx);
        W8(c.esp + 0x10Fu, uint8_t(0x0u));
        CallAt(c, 0x00045F40, 0x0024D197);
        c.esp = c.esp + 0x10u;
    }
    c.esp = c.esp + 0x100u;
    return Ret(c);
}

// Cmd_SetTextureMip_f (0024D1B0): with two arguments, the second (a number) is set as the texture mip
void Cmd_SetTextureMip_f(X86Context& c) {
    c.eax = R32(0x934248u);
    c.esp = c.esp - 0x100u;
    if (c.eax == 0x2u) {
        c.eax = R32(0x92DF94u);
        Push(c, 0xFFu);
        Push(c, c.eax);
        c.ecx = c.esp + 0x8u;
        Push(c, c.ecx);
        CallAt(c, 0x001EED80, 0x0024D1D5);
        c.edx = c.esp + 0xCu;
        Push(c, c.edx);
        W8(c.esp + 0x10Fu, uint8_t(0x0u));
        CallAt(c, 0x001EEB81, 0x0024D1E7);
        Push(c, c.eax);
        CallAt(c, 0x00045630, 0x0024D1ED);
        c.esp = c.esp + 0x14u;
    }
    c.esp = c.esp + 0x100u;
    return Ret(c);
}

// Cmd_Fog_f (002516E0): the fog command: its arguments concatenated and given to G_SetFog
void Cmd_Fog_f(X86Context& c) {
    Push(c, c.esi);
    c.ecx = 0x1u;
    CallAt(c, 0x0024D250, 0x002516EB);
    c.esi = c.eax;
    CallAt(c, 0x00250A70, 0x002516F2);
    c.esi = Pop(c);
    return Ret(c);
}

// Cmd_JumpToNode_f (00258D90): the jumptonode command: the player teleported to a path node by number
void Cmd_JumpToNode_f(X86Context& c) {
    c.eax = R32(0x954F34u);
    c.esp = c.esp - 0x90u;
    if (c.eax == 0) {
        c.eax = R32(c.esp + 0x94u);
        c.eax = R32(c.eax + 0x224u);
        Push(c, c.eax);
        c.eax = 0x83BD78u;
        CallAt(c, 0x002BFFD0, 0x00258DB7);
        c.esp = c.esp + 0x4u;
        c.esp = c.esp + 0x90u;
        return Ret(c);
    }
    if (R32(0x934248u) != 0x2u) {
        c.ecx = R32(c.esp + 0x94u);
        c.eax = R32(c.ecx + 0x224u);
        Push(c, c.eax);
        c.eax = 0x83BC64u;
        CallAt(c, 0x002BFFD0, 0x00258DE2);
        c.esp = c.esp + 0x4u;
        c.esp = c.esp + 0x90u;
        return Ret(c);
    }
    c.edx = R32(0x92DF94u);
    Push(c, c.esi);
    Push(c, 0x7Fu);
    Push(c, c.edx);
    c.eax = c.esp + 0x1Cu;
    Push(c, c.eax);
    CallAt(c, 0x001EED80, 0x00258E00);
    c.ecx = c.esp + 0x20u;
    Push(c, c.ecx);
    W8(c.esp + 0xA3u, uint8_t(0x0u));
    CallAt(c, 0x001EEB81, 0x00258E12);
    c.edx = R32(0x95F4F4u);
    c.esp = c.esp + 0x10u;
    if (int32_t(c.eax) < 0) goto loc_00258E7D;
    c.ecx = R32(c.edx + 0x194u);
    if (int32_t(c.eax) >= int32_t(R32(c.ecx + 0x4u))) goto loc_00258E7D;
    W16(c.esp + 0x6u, uint16_t((c.eax & 0xFFFF)));
    Push(c, c.edi);
    c.eax = c.esp + 0xAu;
    CallAt(c, 0x000145D0, 0x00258E39);
    LoadSS(c, 1, R32(c.eax + 0x50u));
    c.xmm[0] = X86Xmm{};
    c.edi = R32(c.esp + 0x9Cu);
    c.ecx = c.eax + 0x44u;
    c.eax = c.edi;
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    W32(c.esp + 0x10u, c.xmm[1].u[0]);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    CallAt(c, 0x0024EEC0, 0x00258E64);
    c.eax = c.esp + 0xCu;
    c.edx = c.edi;
    CallAt(c, 0x0024EBF0, 0x00258E6F);
    CallAt(c, 0x002D7FE0, 0x00258E74);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0x90u;
    return Ret(c);
loc_00258E7D:
    c.edx = R32(c.edx + 0x194u);
    c.eax = R32(c.edx + 0x4u);
    c.ecx = R32(c.esp + 0x98u);
    c.esi = R32(c.ecx + 0x224u);
    Push(c, c.eax);
    Push(c, 0x83BC3Cu);
    CallAt(c, 0x002A93D0, 0x00258E9E);
    Push(c, c.esi);
    CallAt(c, 0x002BFFD0, 0x00258EA4);
    c.esp = c.esp + 0xCu;
    c.esi = Pop(c);
    c.esp = c.esp + 0x90u;
    return Ret(c);
}

// SP_trigger_damage (00259260): spawn of trigger_damage: its keys read and the trigger linked
void SP_trigger_damage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    c.ebx = R32(0x98E8E4u);
    ua = (c.ebx & 0xFF); ub = 0x1u;
    Push(c, c.esi);
    Push(c, c.edi);
    if ((ua & ub) == 0) {
        c.ebx = c.ebx | 0x1u;
        c.edx = 0x833C88u;
        W32(0x98E8E4u, c.ebx);
        CallAt(c, 0x00292FE0, 0x00259281);
        W32(0x98E8E0u, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x2u) == 0) {
        c.ebx = c.ebx | 0x2u;
        c.edx = 0x83B648u;
        W32(0x98E8E4u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0025929E);
        W32(0x98E8DCu, c.eax);
    }
    c.esi = R32(c.esp + 0x10u);
    c.edx = R32(0x98E8E0u);
    c.edi = c.esi + 0x384u;
    Push(c, c.edi);
    Push(c, 0x3F000000u);
    CallAt(c, 0x00249DA0, 0x002592BE);
    c.edx = R32(0x98E8DCu);
    c.ebx = c.esi + 0x388u;
    Push(c, c.ebx);
    Push(c, 0x0u);
    CallAt(c, 0x00249DA0, 0x002592D2);
    LoadSS(c, 0, R32(c.ebx));
    c.esp = c.esp + 0x10u;
    if (!(c.xmm[0].f[0] >= F(c.edi))) goto loc_002592F7;
    LoadSS(c, 0, R32(c.edi));
    if (!(c.xmm[0].f[0] >= F(0x83EAFCu))) goto loc_002592F7;
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB90u);
    W32(c.ebx, c.xmm[0].u[0]);
loc_002592F7:
    c.ebx = R32(0x98E8E4u);
    if (((c.ebx & 0xFF) & 0x4u) == 0) {
        c.ebx = c.ebx | 0x4u;
        c.edx = 0x839C9Cu;
        W32(0x98E8E4u, c.ebx);
        CallAt(c, 0x00292FE0, 0x00259315);
        W32(0x98E8D8u, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x8u) == 0) {
        c.ebx = c.ebx | 0x8u;
        c.edx = 0x839C90u;
        W32(0x98E8E4u, c.ebx);
        CallAt(c, 0x00292FE0, 0x00259332);
        W32(0x98E8D4u, c.eax);
    }
    c.edx = R32(0x98E8D8u);
    c.edi = c.esi + 0x370u;
    Push(c, 0x0u);
    CallAt(c, 0x00249D40, 0x0025934A);
    c.edx = R32(0x98E8D4u);
    c.edi = c.esi + 0x3B4u;
    Push(c, 0x0u);
    CallAt(c, 0x00249D40, 0x0025935D);
    c.eax = 0x5u;
    c.esp = c.esp + 0x8u;
    c.ebx = c.esi;
    W32(c.esi + 0x350u, 0x7D00u);
    W32(c.esi + 0x29Cu, 0x1u);
    W32(c.esi + 0x33Cu, 0xAu);
    W32(c.esi + 0x340u, c.eax);
    W32(c.esi + 0x344u, c.eax);
    CallAt(c, 0x00255150, 0x00259396);
    c.edi = c.esi;
    CallAt(c, 0x002D7FE0, 0x0025939D);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// SP_trigger_hurt (002593F0): spawn of trigger_hurt: trigger made, its sound and damage keys read
void SP_trigger_hurt(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0xCu);
    Push(c, c.edi);
    c.ebx = c.esi;
    CallAt(c, 0x00255150, 0x002593FE);
    Push(c, 0x0u);
    Push(c, 0x1u);
    Push(c, 0xA0u);
    Push(c, 0x839CB0u);
    c.ebx = 0x40u;
    CallAt(c, 0x002C39A0, 0x00259416);
    W8(c.esi + 0x295u, uint8_t((c.eax & 0xFF)));
    SetLow8(c.eax, uint32_t(R8(0x98E8F0u)));
    c.ebx = 0x1u;
    c.esp = c.esp + 0x10u;
    if (((c.ebx & 0xFF) & (c.eax & 0xFF)) == 0) {
        c.eax = R32(0x98E8F0u);
        c.eax = c.eax | c.ebx;
        c.edx = 0x83B060u;
        W32(0x98E8F0u, c.eax);
        CallAt(c, 0x00292FE0, 0x00259443);
        W32(0x98E8ECu, c.eax);
    }
    c.edx = R32(0x98E8ECu);
    c.edi = c.esi + 0x358u;
    Push(c, 0x32u);
    CallAt(c, 0x00249D40, 0x0025945B);
    c.eax = R32(c.edi);
    c.esp = c.esp + 0x4u;
    if (c.eax == 0) {
        W32(c.edi, 0x32u);
    }
    ua = uint32_t(R8(c.esi + 0x2A0u)); ub = (c.ebx & 0xFF);
    W32(c.esi + 0x134u, 0x405C0008u);
    W32(c.esi + 0x33Cu, c.ebx);
    if ((ua & ub) == 0) {
        W32(c.esi + 0x338u, 0x3u);
    }
    SetLow8(c.ecx, uint32_t(R8(0x98E8F0u)));
    c.eax = 0x2u;
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) == 0) {
        c.ecx = R32(0x98E8F0u);
        c.ecx = c.ecx | c.eax;
        c.edx = 0x839CA8u;
        W32(0x98E8F0u, c.ecx);
        CallAt(c, 0x00292FE0, 0x002594B3);
        W32(0x98E8E8u, c.eax);
    }
    c.edx = R32(0x98E8E8u);
    c.eax = c.esp + 0x10u;
    Push(c, c.eax);
    Push(c, 0x0u);
    CallAt(c, 0x00249DA0, 0x002594CA);
    LoadSS(c, 0, R32(c.esp + 0x18u));
    c.esp = c.esp + 0x8u;
    c.edi = Pop(c);
    W32(c.esi + 0x38Cu, c.xmm[0].u[0]);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// SP_trigger_multiple (00259530): spawn of trigger_multiple: wait and random keys read, trigger made and linked
void SP_trigger_multiple(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    c.ebx = R32(0x98E8FCu);
    ua = (c.ebx & 0xFF); ub = 0x1u;
    Push(c, c.esi);
    Push(c, c.edi);
    if ((ua & ub) == 0) {
        c.ebx = c.ebx | 0x1u;
        c.edx = 0x833C88u;
        W32(0x98E8FCu, c.ebx);
        CallAt(c, 0x00292FE0, 0x00259551);
        W32(0x98E8F8u, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x2u) == 0) {
        c.ebx = c.ebx | 0x2u;
        c.edx = 0x83B648u;
        W32(0x98E8FCu, c.ebx);
        CallAt(c, 0x00292FE0, 0x0025956E);
        W32(0x98E8F4u, c.eax);
    }
    c.edi = R32(c.esp + 0x10u);
    c.edx = R32(0x98E8F8u);
    c.esi = c.edi + 0x384u;
    Push(c, c.esi);
    Push(c, 0x3F000000u);
    CallAt(c, 0x00249DA0, 0x0025958E);
    c.edx = R32(0x98E8F4u);
    c.ebx = c.edi + 0x388u;
    Push(c, c.ebx);
    Push(c, 0x0u);
    CallAt(c, 0x00249DA0, 0x002595A2);
    LoadSS(c, 0, R32(c.ebx));
    c.esp = c.esp + 0x10u;
    if (!(c.xmm[0].f[0] >= F(c.esi))) goto loc_002595C7;
    LoadSS(c, 0, R32(c.esi));
    if (!(c.xmm[0].f[0] >= F(0x83EAFCu))) goto loc_002595C7;
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB90u);
    W32(c.ebx, c.xmm[0].u[0]);
loc_002595C7:
    c.eax = 0x9u;
    c.ebx = c.edi;
    W32(c.edi + 0x338u, c.eax);
    W32(c.edi + 0x33Cu, c.eax);
    CallAt(c, 0x00255150, 0x002595DF);
    c.eax = c.edi;
    CallAt(c, 0x002482F0, 0x002595E6);
    CallAt(c, 0x002D7FE0, 0x002595EB);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00236C80) { decomp::Mem_InitSmallBlockPools(ctx); }
DECOMP_FUNC(00248C10) { decomp::Cmd_EmptyStub_248C10(ctx); }
DECOMP_FUNC(00248C40) { decomp::Cmd_EmptyStub_248C40(ctx); }
DECOMP_FUNC(00248C50) { decomp::Cmd_EmptyStub_248C50(ctx); }
DECOMP_FUNC(00248CA0) { decomp::Cmd_EmptyStub_248CA0(ctx); }
DECOMP_FUNC(00248CB0) { decomp::Cmd_EmptyStub_248CB0(ctx); }
DECOMP_FUNC(00248CC0) { decomp::Cmd_ToggleDebugView5_f(ctx); }
DECOMP_FUNC(00248CE0) { decomp::Cmd_ToggleDebugView4_f(ctx); }
DECOMP_FUNC(00248D00) { decomp::Cmd_ToggleDebugView3_f(ctx); }
DECOMP_FUNC(00248D20) { decomp::Cmd_ToggleDebugView1_f(ctx); }
DECOMP_FUNC(00248D40) { decomp::Cmd_ToggleDebugView2_f(ctx); }
DECOMP_FUNC(00248D60) { decomp::Cmd_ToggleFlag902B68To2_f(ctx); }
DECOMP_FUNC(00248D80) { decomp::Cmd_EmptyStub_248D80(ctx); }
DECOMP_FUNC(00248DA0) { decomp::Cmd_ToggleFlag902B68To1_f(ctx); }
DECOMP_FUNC(00248DC0) { decomp::Cmd_EmptyStub_248DC0(ctx); }
DECOMP_FUNC(0024D160) { decomp::Cmd_NglToggleShader_f(ctx); }
DECOMP_FUNC(0024D1B0) { decomp::Cmd_SetTextureMip_f(ctx); }
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// Cmd_MenuResponse_f (0024EA60): a menu response command: the menu and response strings sent to the player entity as
// a script notify
static void Cmd_MenuResponse_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x934248u);  // 0024EA60 mov eax, [0x00934248]
    c.esp = c.esp - 0x108u;  // 0024EA65 sub esp, 0x108
    ua = c.eax; ub = 0x3u;
    Push(c, c.ebx);  // 0024EA6E push ebx
    if (ua != ub) {  // 0024EA6F jz 0x0024EA83
        W8(c.esp + 0xCu, uint8_t(0x0u));  // 0024EA71 mov byte ptr [esp+0x0C], 0x00
        W32(c.esp + 0x8Cu, 0x646162u);  // 0024EA76 mov dword ptr [esp+0x8C], 0x646162
        goto loc_0024EAF8;  // 0024EA81 jmp 0x0024EAF8
    }
    c.eax = R32(0x92DF94u);  // 0024EA83 mov eax, [0x0092DF94]
    Push(c, 0x7Fu);  // 0024EA88 push 0x7F
    Push(c, c.eax);  // 0024EA8A push eax
    c.ecx = c.esp + 0x14u;  // 0024EA8B lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0024EA8F push ecx
    CallAt(c, 0x001EED80, 0x0024EA95);  // 0024EA90 call 0x001EED80
    c.edx = c.esp + 0x18u;  // 0024EA95 lea edx, [esp+0x18]
    c.ebx = 0u;  // 0024EA99 xor ebx, ebx
    Push(c, c.edx);  // 0024EA9B push edx
    W8(c.esp + 0x9Bu, uint8_t((c.ebx & 0xFF)));  // 0024EA9C mov byte ptr [esp+0x9B], bl
    CallAt(c, 0x001EEB81, 0x0024EAA8);  // 0024EAA3 call 0x001EEB81
    c.esp = c.esp + 0x10u;  // 0024EAA8 add esp, 0x10
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_0024EACB;  // 0024EAAD jl 0x0024EACB
    if (int32_t(c.eax) >= int32_t(0x1u)) goto loc_0024EACB;  // 0024EAB2 jnl 0x0024EACB
    Push(c, c.esi);  // 0024EAB4 push esi
    Push(c, c.edi);  // 0024EAB5 push edi
    c.eax = c.eax + 0x272u;  // 0024EAB6 add eax, 0x272
    c.esi = 0x80u;  // 0024EABB mov esi, 0x80
    c.edi = c.esp + 0x14u;  // 0024EAC0 lea edi, [esp+0x14]
    CallAt(c, 0x002B8390, 0x0024EAC9);  // 0024EAC4 call 0x002B8390
    c.edi = Pop(c);  // 0024EAC9 pop edi
    c.esi = Pop(c);  // 0024EACA pop esi
loc_0024EACB:
    ua = R32(0x934248u); ub = 0x2u;
    c.eax = 0x82DFEBu;  // 0024EAD2 mov eax, 0x82DFEB
    if (ua > ub) {  // 0024EAD7 jbe 0x0024EADE
        c.eax = R32(0x92DF98u);  // 0024EAD9 mov eax, [0x0092DF98]
    }
    Push(c, 0x7Fu);  // 0024EADE push 0x7F
    Push(c, c.eax);  // 0024EAE0 push eax
    c.eax = c.esp + 0x94u;  // 0024EAE1 lea eax, [esp+0x94]
    Push(c, c.eax);  // 0024EAE8 push eax
    CallAt(c, 0x001EED80, 0x0024EAEE);  // 0024EAE9 call 0x001EED80
    c.esp = c.esp + 0xCu;  // 0024EAEE add esp, 0x0C
    W8(c.esp + 0x10Bu, uint8_t((c.ebx & 0xFF)));  // 0024EAF1 mov byte ptr [esp+0x10B], bl
loc_0024EAF8:
    c.ecx = c.esp + 0xCu;  // 0024EAF8 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0024EAFC push ecx
    c.ecx = c.esp + 0x8u;  // 0024EAFD lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0024EB06);  // 0024EB01 call 0x0011EB50
    Push(c, c.eax);  // 0024EB06 push eax
    c.edx = c.esp + 0x90u;  // 0024EB07 lea edx, [esp+0x90]
    Push(c, c.edx);  // 0024EB0E push edx
    c.ecx = c.esp + 0x10u;  // 0024EB0F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0024EB18);  // 0024EB13 call 0x0011EB50
    c.ebx = R32(c.esp + 0x114u);  // 0024EB18 mov ebx, [esp+0x114]
    Push(c, c.eax);  // 0024EB1F push eax
    c.eax = R32(0x97A71Cu);  // 0024EB20 mov eax, [0x0097A71C]
    Push(c, c.eax);  // 0024EB25 push eax
    CallAt(c, 0x00029000, 0x0024EB2B);  // 0024EB26 call 0x00029000
    c.ecx = c.esp + 0x8u;  // 0024EB2B lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x0024EB34);  // 0024EB2F call 0x0011D640
    c.ecx = c.esp + 0x4u;  // 0024EB34 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D640, 0x0024EB3D);  // 0024EB38 call 0x0011D640
    c.ebx = Pop(c);  // 0024EB3D pop ebx
    c.esp = c.esp + 0x108u;  // 0024EB3E add esp, 0x108
    return Ret(c);  // 0024EB44 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0024EA60) { decomp::exact::Cmd_MenuResponse_f(ctx); }
DECOMP_FUNC(002516E0) { decomp::Cmd_Fog_f(ctx); }
DECOMP_FUNC(00258D90) { decomp::Cmd_JumpToNode_f(ctx); }
DECOMP_FUNC(00259260) { decomp::SP_trigger_damage(ctx); }
DECOMP_FUNC(002593F0) { decomp::SP_trigger_hurt(ctx); }
DECOMP_FUNC(00259530) { decomp::SP_trigger_multiple(ctx); }

// ---- from g_small5.cpp ----
// Small actor, physics, vehicle, renderer, effects and game entity helpers in 0x200000-0x26FFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_small5.h, autotest.py) and in play.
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

// Sys_InitArchCvars (002244E0): the arch cvar set to "ps2" and sys_cpuid to 1.0, then on into IN_InitCvars
void Sys_InitArchCvars(X86Context& c) {
    Push(c, 0x1u);
    Push(c, 0x83CAB0u);
    Push(c, 0x83CAA8u);
    CallAt(c, 0x0029C030, 0x002244F1);
    Push(c, 0x3F800000u);
    Push(c, 0x83CA9Cu);
    CallAt(c, 0x0029FDD0, 0x00224500);
    c.esp = c.esp + 0x14u;
    return Jump(c, 0x002BE180);
}

}  // namespace
}  // namespace
DECOMP_FUNC(002244E0) { decomp::Sys_InitArchCvars(ctx); }
namespace decomp::exact {
// Cmd_CheatsOk (00250B30): 1 when cheats are on (0x954F34) and the client alive (+0x350 above 0), else the matching
// print sent to the client and 0 (in: EAX)
static void Cmd_CheatsOk(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(0x954F34u);  // 00250B30 mov ecx, [0x00954F34]
    ua = c.ecx;
    Push(c, c.esi);  // 00250B38 push esi
    if (ua == 0) {  // 00250B39 jnz 0x00250B42
        Push(c, 0x83BD78u);  // 00250B3B push 0x83BD78
        goto loc_00250B51;  // 00250B40 jmp 0x00250B51
    }
    c.ecx = R32(c.eax + 0x350u);  // 00250B42 mov ecx, [eax+0x350]
    if (int32_t(c.ecx) > 0) goto loc_00250B69;  // 00250B4A jnle 0x00250B69
    Push(c, 0x83BD58u);  // 00250B4C push 0x83BD58
loc_00250B51:
    c.esi = R32(c.eax + 0x224u);  // 00250B51 mov esi, [eax+0x224]
    CallAt(c, 0x002A93D0, 0x00250B5C);  // 00250B57 call 0x002A93D0
    Push(c, c.esi);  // 00250B5C push esi
    CallAt(c, 0x002BFFD0, 0x00250B62);  // 00250B5D call 0x002BFFD0
    c.esp = c.esp + 0x8u;  // 00250B62 add esp, 0x08
    c.eax = 0u;  // 00250B65 xor eax, eax
    c.esi = Pop(c);  // 00250B67 pop esi
    return Ret(c);  // 00250B68 ret
loc_00250B69:
    c.eax = 0x1u;  // 00250B69 mov eax, 0x01
    c.esi = Pop(c);  // 00250B6E pop esi
    return Ret(c);  // 00250B6F ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00250B30) { decomp::exact::Cmd_CheatsOk(ctx); }

// ---- from g_utils.cpp ----
// The server game's entity helpers: entity handles, setting an entity's origin and angles, trigger contents and the
// triggers' use and think functions, finding entities in lists, the entity's events, the client list of 0x00960074,
// traces, spawn vars, a few spawn functions, anim trees, weapon registration and the vehicles' references.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {

// Com_HashKeyNoCase: a name's hash, lower case: each character (A-Z made a-z, signed) xored into the hash rotated left
// by 5; 0 for no name. ecx's low byte and edx as the game leaves them (the last character read, the name's end)
uint32_t Com_HashKeyNoCase(uint32_t name) {
    X86Context& c = *t_ctx;
    if (name == 0) return 0;
    uint32_t hash = 0;
    int8_t ch = at<int8_t>(name, 0);
    c.ecx = (c.ecx & ~0xFFu) | uint8_t(ch);
    if (ch == 0) return 0;
    for (;;) {
        if (ch >= 0x41 && ch <= 0x5A) ch = int8_t(ch + 0x20);
        hash = ((hash << 5) | (hash >> 27)) ^ uint32_t(int32_t(ch));
        ch = at<int8_t>(name, 1);
        name++;
        if (ch == 0) break;
    }
    c.ecx = c.ecx & ~0xFFu;
    c.edx = name;
    return hash;
}

// Q_strncpySubLen: up to count characters of src from start copied into dest (stopping at src's end, and at max - 1
// characters from the start of src), dest ended with 0 and the copied count written to *length; nothing at all when
// start is not below max. Returns length (start when nothing was done); ecx as the game leaves it
uint32_t Q_strncpySubLen(uint32_t dest, uint32_t length, uint32_t src, int32_t start, int32_t count, int32_t max) {
    X86Context& c = *t_ctx;
    c.edx = uint32_t(max);
    if (start >= max) return uint32_t(start);
    c.ecx = uint32_t(count) + uint32_t(start);
    int32_t end = max - 1;
    if (end >= int32_t(c.ecx)) end = int32_t(c.ecx);
    uint32_t copied = 0;
    for (int32_t i = start; i < end; i++) {
        const uint8_t ch = at<uint8_t>(src, uint32_t(i));
        c.ecx = (c.ecx & ~0xFFu) | ch;
        if (ch == 0) break;
        at<uint8_t>(dest, uint32_t(i - start)) = ch;
        copied++;
    }
    c.edx = copied;
    at<uint32_t>(length, 0) = copied;
    at<uint8_t>(dest, copied) = 0;
    return length;
}

constexpr uint32_t kVaBuffer = 0x0092F148;   // va's format buffer (0x400)
constexpr uint32_t kVaStrings = 0x00927F60;  // the ring its results are kept in (0x400), the next place at 0x0098ad2c
constexpr uint32_t kVaNext = 0x0098AD2C;

// va: the format with the arguments (args: their address on the stack) printed (_vsnprintf 0x001efce2) into a buffer,
// an error (Com_Error 0x002938f0) when it does not fit, then copied into the next place of a ring of 0x400 characters
// (from its start when it would not fit before 0x3ff) and returned; ecx 0, edx the copy
uint32_t va(uint32_t format, uint32_t args) {
    X86Context& c = *t_ctx;
    const int32_t length = int32_t(Call(0x001EFCE2, {kVaBuffer, 0x400, format, args}));
    title_global<uint8_t>(kVaBuffer + 0x3FF) = 0;
    if (length < 0 || length >= 0x400) Call(0x002938F0, {1, 0x00833830});
    uint32_t next = title_global<uint32_t>(kVaNext);
    if (int32_t(next + uint32_t(length)) >= 0x3FF) next = 0;
    const uint32_t copy = kVaStrings + next;
    for (uint32_t i = 0; i <= uint32_t(length); i++) at<uint8_t>(copy, i) = at<uint8_t>(kVaBuffer, i);
    title_global<uint32_t>(kVaNext) = next + uint32_t(length) + 1;
    c.ecx = 0;
    c.edx = copy;
    return copy;
}

// a 16-byte SSE value of the game's
X86Xmm Xmm(uint32_t va) {
    X86Xmm v;
    for (uint32_t i = 0; i < 4; i++) v.u[i] = title_global<uint32_t>(va + i * 4);
    return v;
}

// FastSinCos: the sine and cosine of an angle (radians) at once, as the game's packed SSE code computes them: the four
// lanes {angle + c, angle, angle + c, angle} (c = 0x0083efe0, a quarter turn) reduced into one period by the rounding
// constant 0x008febd0 and the masks and constants from 0x0082e0b0, then a polynomial of odd powers to the ninth. Lane 0
// is the sine and lane 1 the cosine. xmm0 to xmm6 end as the game leaves them
void FastSinCos(uint32_t sine, uint32_t cosine, float angle) {
    X86Context& c = *t_ctx;
    const float quarter = g(0x0083EFE0);
    const X86Xmm mask = Xmm(0x0082E0B0), round = Xmm(0x008FEBD0);
    const X86Xmm k1 = Xmm(0x0082E1E0), k3 = Xmm(0x0082E1F0), k4 = Xmm(0x0082E200), p1 = Xmm(0x0082E210),
                 p3 = Xmm(0x0082E220), p5 = Xmm(0x0082E230), p7 = Xmm(0x0082E240), p9 = Xmm(0x0082E250);
    X86Xmm x, x2, x3, x4, x5, x7, r;
    for (int i = 0; i < 4; i++) {
        const float a = (i & 1) ? angle + 0.0f : angle + quarter;
        const uint32_t abs = ~mask.u[i] & std::bit_cast<uint32_t>(a);
        float v = std::bit_cast<float>(mask.u[i] ^ abs);
        v = v * k1.f[i];
        float t = v - round.f[i];
        t = t + round.f[i];
        t = t - v;
        t = t - k3.f[i];
        float y = std::bit_cast<float>(~mask.u[i] & std::bit_cast<uint32_t>(t));
        y = y - k4.f[i];
        x.f[i] = y;
        x2.f[i] = y * y;
        x4.f[i] = x2.f[i] * x2.f[i];
        x3.f[i] = y * x2.f[i];
        x5.f[i] = y * x4.f[i];
        float sum = x5.f[i] * x4.f[i];
        sum = sum * p9.f[i];
        x7.f[i] = x3.f[i] * x4.f[i];
        x7.f[i] = x7.f[i] * p7.f[i];
        sum = sum + x7.f[i];
        x5.f[i] = x5.f[i] * p5.f[i];
        sum = sum + x5.f[i];
        x3.f[i] = x3.f[i] * p3.f[i];
        sum = sum + x3.f[i];
        x.f[i] = x.f[i] * p1.f[i];
        sum = sum + x.f[i];
        r.f[i] = sum;
    }
    title_global<float>(sine) = r.f[0];
    title_global<float>(cosine) = r.f[1];
    c.xmm[0] = X86Xmm{};
    c.xmm[0].f[0] = r.f[1];
    c.xmm[1] = p1;
    c.xmm[2] = p3;
    c.xmm[3] = p5;
    c.xmm[4] = r;
    c.xmm[5] = p7;
    c.xmm[6] = x7;
}

// a scalar in an xmm register (its other lanes 0)
X86Xmm Scalar(float f) {
    X86Xmm v{};
    v.f[0] = f;
    return v;
}

// AnglesToAxis (the game's AngleVectors): forward, right and up from pitch, yaw and roll (degrees, made radians by
// 0x0083edd8 on the x87): forward {cp*cy, cp*sy, -sp}, right and up with the sign constant 0x0083eb34. The game keeps
// each angle in its second argument's slot (arg2 here: the address of that slot) and the sines of pitch and roll in
// its argument slots; eax, ecx, edx and xmm0 to xmm7 end as the game leaves them (ecx is a local's address: entry
// esp - 4)
void AnglesToAxis(uint32_t angles, uint32_t forward, uint32_t right, uint32_t up, uint32_t arg0) {
    X86Context& c = *t_ctx;
    const uint32_t arg1 = arg0 + 4;
    const uint32_t local = arg0 - 0x14;  // the game's locals: sy, cy, cp, cr at entry esp - 0x10..-4
    const uint32_t sy = local, cy = local + 4, cp = local + 8, cr = local + 0x0C;
    const double scale = double(g(0x0083EDD8));
    title_global<float>(arg1) = float(X87(double(at<float>(angles, 4)) * scale));
    FastSinCos(sy, cy, title_global<float>(arg1));
    title_global<float>(arg1) = float(X87(double(at<float>(angles, 0)) * scale));
    FastSinCos(arg0, cp, title_global<float>(arg1));
    const float fsy = title_global<float>(sy), fcy = title_global<float>(cy), fcp = title_global<float>(cp);
    at<float>(forward, 4) = fcp * fsy;
    at<float>(forward, 0) = fcp * fcy;
    at<float>(forward, 8) = 0.0f - title_global<float>(arg0);
    const float roll = float(X87(double(at<float>(angles, 8)) * scale));
    title_global<float>(arg1) = roll;
    c.edx = Bits(roll);
    FastSinCos(arg1, cr, roll);
    const float sr = title_global<float>(arg1), sp = title_global<float>(arg0), fcr = title_global<float>(cr);
    const float sign = g(0x0083EB34);
    const float srsp = sr * sp;
    const float srspcy = srsp * fcy;
    const float crsy = fcr * fsy;
    at<float>(right, 0) = crsy - srspcy;
    const float srspsy = srsp * fsy;
    float t = fcr * fcy;
    t = t * sign;
    at<float>(right, 4) = t - srspsy;
    float rz = sr * fcp;
    rz = rz * sign;
    at<float>(right, 8) = rz;
    const float crsp = fcr * sp;
    const float crspcy = crsp * fcy;
    const float srsy = sr * fsy;
    const float crspsy = crsp * fsy;
    const float srcy = sr * fcy;
    const float u0 = crspcy + srsy;
    const float u1 = crspsy - srcy;
    const float u2 = fcr * fcp;
    at<float>(up, 0) = u0;
    at<float>(up, 4) = u1;
    at<float>(up, 8) = u2;
    c.eax = arg1;
    c.ecx = cr;
    c.xmm[0] = Scalar(u1);
    c.xmm[1] = Scalar(srcy);
    c.xmm[2] = Scalar(u2);
    c.xmm[3] = Scalar(fcy);
    c.xmm[4] = Scalar(fsy);
    c.xmm[5] = Scalar(fcp);
    c.xmm[6] = Scalar(u0);
    c.xmm[7] = Scalar(srsy);
}
}  // namespace

// the name in edx
DECOMP_FUNC(00292FE0) {
    ctx.eax = decomp::Com_HashKeyNoCase(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// dest, the length's address, src, start, count and max on the stack
DECOMP_FUNC(000443E0) {
    using decomp::Arg;
    ctx.eax = decomp::Q_strncpySubLen(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), int32_t(Arg(ctx, 3)), int32_t(Arg(ctx, 4)),
                                      int32_t(Arg(ctx, 5)));
    decomp::ReturnCdecl(ctx);
}

// the format, then its arguments, on the stack
DECOMP_FUNC(002A93D0) {
    ctx.eax = decomp::va(decomp::Arg(ctx, 0), ctx.esp + 8);
    decomp::ReturnCdecl(ctx);
}

// the sine's address in eax, the cosine's in ecx, the angle on the stack
DECOMP_FUNC(000110F0) {
    decomp::FastSinCos(ctx.eax, ctx.ecx, decomp::ArgF(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the angles and forward on the stack, right in edi, up in esi
DECOMP_FUNC(002A2AF0) {
    decomp::AnglesToAxis(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.edi, ctx.esi, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// ---- from game_small2.cpp ----
// Small game functions, second batch: the server frame, weapons and inventory script methods, movers, links, models,
// sounds and anim trees of entities, script waits and threads, the script heaps.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// G_InitScriptHeaps: the script heaps made: the small-block heap (0x20 of 0x7530, 0x40 of 0x7d0, 0x80 of 0x64 bytes) kept at 0x95f4a4 and a 0x4b000-byte zone heap at 0x95f4a0; 0x2fd6e0 added to the frame callbacks (0x988780)
void G_InitScriptHeaps(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xC4u;  // 002FF3E0 sub esp, 0xC4
    Push(c, c.edi);  // 002FF3E6 push edi
    c.edi = 0u;  // 002FF3E7 xor edi, edi
    W32(c.esp + 0x4u, c.edi);  // 002FF3E9 mov [esp+0x04], edi
    c.eax = c.esp + 0x10u;  // 002FF3ED lea eax, [esp+0x10]
    c.ecx = 0x10u;  // 002FF3F1 mov ecx, 0x10
    c.edx = 0x4u;  // 002FF3F6 mov edx, 0x04
    goto loc_002FF400;  // 002FF3FB jmp 0x002FF400
loc_002FF400:
    W32(c.eax - 0x8u, c.edi);  // 002FF400 mov [eax-0x08], edi
    W32(c.eax - 0x4u, c.edx);  // 002FF403 mov [eax-0x04], edx
    W32(c.eax, c.edi);  // 002FF406 mov [eax], edi
    c.eax = c.eax + 0xCu;  // 002FF408 add eax, 0x0C
    c.ecx = c.ecx - 1u;  // 002FF40B dec ecx
    if (c.ecx != 0) goto loc_002FF400;  // 002FF40C jnz 0x002FF400
    c.eax = R32(c.esp + 0x4u);  // 002FF40E mov eax, [esp+0x04]
    ua = c.eax; ub = 0x10u;
    Push(c, c.esi);  // 002FF415 push esi
    c.ecx = 0x20u;  // 002FF416 mov ecx, 0x20
    c.esi = 0x7530u;  // 002FF41B mov esi, 0x7530
    if (int32_t(ua) < int32_t(ub)) {  // 002FF420 jnl 0x002FF43A
        c.eax = c.eax + c.eax * 2;  // 002FF422 lea eax, [eax+eax*2]
        c.eax = c.esp + c.eax * 4 + 0xCu;  // 002FF425 lea eax, [esp+eax*4+0x0C]
        W32(c.eax, c.ecx);  // 002FF429 mov [eax], ecx
        W32(c.eax + 0x4u, c.edx);  // 002FF42B mov [eax+0x04], edx
        W32(c.eax + 0x8u, c.esi);  // 002FF42E mov [eax+0x08], esi
        c.eax = R32(c.esp + 0x8u);  // 002FF431 mov eax, [esp+0x08]
        c.eax = c.eax + 1u;  // 002FF435 inc eax
        W32(c.esp + 0x8u, c.eax);  // 002FF436 mov [esp+0x08], eax
    }
    ua = c.eax; ub = 0x10u;
    c.ecx = 0x40u;  // 002FF43D mov ecx, 0x40
    c.esi = 0x7D0u;  // 002FF442 mov esi, 0x7D0
    if (int32_t(ua) < int32_t(ub)) {  // 002FF447 jnl 0x002FF461
        c.eax = c.eax + c.eax * 2;  // 002FF449 lea eax, [eax+eax*2]
        c.eax = c.esp + c.eax * 4 + 0xCu;  // 002FF44C lea eax, [esp+eax*4+0x0C]
        W32(c.eax, c.ecx);  // 002FF450 mov [eax], ecx
        W32(c.eax + 0x4u, c.edx);  // 002FF452 mov [eax+0x04], edx
        W32(c.eax + 0x8u, c.esi);  // 002FF455 mov [eax+0x08], esi
        c.eax = R32(c.esp + 0x8u);  // 002FF458 mov eax, [esp+0x08]
        c.eax = c.eax + 1u;  // 002FF45C inc eax
        W32(c.esp + 0x8u, c.eax);  // 002FF45D mov [esp+0x08], eax
    }
    ua = c.eax; ub = 0x10u;
    c.ecx = 0x80u;  // 002FF464 mov ecx, 0x80
    c.esi = 0x64u;  // 002FF469 mov esi, 0x64
    if (int32_t(ua) < int32_t(ub)) {  // 002FF46E jnl 0x002FF483
        c.eax = c.eax + c.eax * 2;  // 002FF470 lea eax, [eax+eax*2]
        c.eax = c.esp + c.eax * 4 + 0xCu;  // 002FF473 lea eax, [esp+eax*4+0x0C]
        W32(c.eax, c.ecx);  // 002FF477 mov [eax], ecx
        W32(c.eax + 0x4u, c.edx);  // 002FF479 mov [eax+0x04], edx
        W32(c.eax + 0x8u, c.esi);  // 002FF47C mov [eax+0x08], esi
        W32(c.esp + 0x8u, R32(c.esp + 0x8u) + 1u);  // 002FF47F inc [esp+0x08]
    }
    Push(c, 0x3Cu);  // 002FF483 push 0x3C
    CallAt(c, 0x00042C10, 0x002FF48A);  // 002FF485 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 002FF48A add esp, 0x04
    ua = c.eax; ub = c.edi;
    c.esi = Pop(c);  // 002FF48F pop esi
    if (ua != ub) {  // 002FF490 jz 0x002FF4A8
        Push(c, 0x1u);  // 002FF492 push 0x01
        Push(c, c.edi);  // 002FF494 push edi
        c.ecx = c.esp + 0xCu;  // 002FF495 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 002FF499 push ecx
        c.ecx = c.eax;  // 002FF49A mov ecx, eax
        CallAt(c, 0x00044770, 0x002FF4A1);  // 002FF49C call 0x00044770
        W32(0x95F4A4u, c.eax);  // 002FF4A1 mov [0x0095F4A4], eax
        goto loc_002FF4AE;  // 002FF4A6 jmp 0x002FF4AE
    }
    W32(0x95F4A4u, c.edi);  // 002FF4A8 mov [0x0095F4A4], edi
loc_002FF4AE:
    Push(c, 0x494u);  // 002FF4AE push 0x494
    CallAt(c, 0x00042C10, 0x002FF4B8);  // 002FF4B3 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 002FF4B8 add esp, 0x04
    if (c.eax != c.edi) {  // 002FF4BD jz 0x002FF4D2
        Push(c, 0x4B000u);  // 002FF4BF push 0x4B000
        c.ecx = c.eax;  // 002FF4C4 mov ecx, eax
        CallAt(c, 0x00042DA0, 0x002FF4CB);  // 002FF4C6 call 0x00042DA0
        W32(0x95F4A0u, c.eax);  // 002FF4CB mov [0x0095F4A0], eax
        goto loc_002FF4D8;  // 002FF4D0 jmp 0x002FF4D8
    }
    W32(0x95F4A0u, c.edi);  // 002FF4D2 mov [0x0095F4A0], edi
loc_002FF4D8:
    c.eax = R32(0x988780u);  // 002FF4D8 mov eax, [0x00988780]
    ua = c.eax; ub = 0x20u;
    c.edi = Pop(c);  // 002FF4E0 pop edi
    if (int32_t(ua) < int32_t(ub)) {  // 002FF4E1 jnl 0x002FF4F4
        W32(c.eax * 4 + 0x988784u, 0x2FD6E0u);  // 002FF4E3 mov dword ptr [eax*4+0x988784], 0x2FD6E0
        W32(0x988780u, R32(0x988780u) + 1u);  // 002FF4EE inc [0x00988780]
    }
    c.esp = c.esp + 0xC4u;  // 002FF4F4 add esp, 0xC4
    return Ret(c);  // 002FF4FA ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(002FF3E0) { G_InitScriptHeaps(ctx); }

// ---- from net_msg.cpp ----
// The common engine's messages and addresses (Q3's msg.c and net_chan.c): a string written into a message, a user
// command written and read against the one before it, a reliable command put into a client's command buffer, and an
// address turned into text, and an out of band text packet sent over the loopback.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kMsgReadLong = 0x002AA5B0;   // MSG_ReadLong(eax msg)
constexpr uint32_t kMsgReadFloat = 0x002AA560;  // MSG_ReadFloat(eax msg): the value in xmm0, eax kept
constexpr uint32_t kComSprintf = 0x002A9460;    // Com_sprintf(edi buffer, esi size; format, ...)
constexpr uint32_t kNtohs = 0x0092F138;         // the address of the network library's ntohs
constexpr uint32_t kAdrString = 0x0098B388;     // NET_AdrToString's static buffer (0x40 bytes)

// a call into recompiled code with registers set for it, leaving eax, ecx and edx as the callee leaves them (the
// caller's ebx, esi, edi, ebp and esp kept)
uint32_t CallScratch(uint32_t fn, std::initializer_list<RegArg> regs, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    for (const RegArg& r : regs) c.*r.reg = r.value;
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
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return c.eax;
}

// the game's esp for calls made below the registers it saved
struct GameEsp {
    uint32_t saved;
    explicit GameEsp(uint32_t esp) : saved(t_ctx->esp) { t_ctx->esp = esp; }
    ~GameEsp() { t_ctx->esp = saved; }
    GameEsp(const GameEsp&) = delete;
    GameEsp& operator=(const GameEsp&) = delete;
};
}  // namespace

// NET_AdrToString: an address (passed by value: its type +0, IP +4, IPX network +8 and node +0xc, port +0x12) as text
// in the static buffer 0x0098b388 through Com_sprintf: "loopback" (0x00833c00) for type 2; the IP and port
// (0x00833bf0) for type 4; else the IPX address (0x00833bc0). The port through the network library's ntohs, taken
// as a signed short. The buffer is returned; the calls go at the game's esp (below its two saved registers, and the
// argument it gave ntohs, which stays pushed), from the entry esp
uint32_t NET_AdrToString(uint32_t adr, uint32_t entry) {
    GameEsp esp(entry - 8);
    const uint32_t type = at<uint32_t>(adr, 0);
    auto sprintf = [&](std::initializer_list<uint32_t> args) {
        CallScratch(kComSprintf, {{&X86Context::esi, 0x40}, {&X86Context::edi, kAdrString}}, args);
    };
    if (type == 2) {
        sprintf({0x00833C00});
        return kAdrString;
    }
    const uint32_t port_raw = Call(title_global<uint32_t>(kNtohs), {at<uint32_t>(adr, 0x12)});
    at<uint32_t>(entry - 0xC, 0) = at<uint32_t>(adr, 0x12);
    GameEsp below(entry - 0xC);
    const uint32_t port = uint32_t(int32_t(int16_t(uint16_t(port_raw))));
    auto b = [&](uint32_t off) { return uint32_t(at<uint8_t>(adr, off)); };
    if (type == 4) {
        sprintf({0x00833BF0, b(4), b(5), b(6), b(7), port});
    } else {
        sprintf({0x00833BC0, b(8), b(9), b(0xA), b(0xB), b(0xC), b(0xD), b(0xE), b(0xF), b(0x10), b(0x11), port});
    }
    return kAdrString;
}
}  // namespace

// the message in ebx, the string in eax
namespace decomp::exact {
// MSG_WriteString: a string written into a message (data +4, its size so far +0xc) with its terminating 0, as the
// game does it: no string writes only the 0, and one of 0x100 characters or more writes only the 0 too; no check of
// the message's room. eax, ecx and edx as the game leaves them (edx past the copy in the game's own frame, from
// the entry esp)
static void MSG_WriteString(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002B1B60 push ebp
    c.ebp = c.esp;  // 002B1B61 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 002B1B63 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x108u;  // 002B1B66 sub esp, 0x108
    Push(c, c.esi);  // 002B1B6C push esi
    c.esi = c.eax;  // 002B1B6D mov esi, eax
    ua = c.esi;
    Push(c, c.edi);  // 002B1B71 push edi
    if (ua == 0) {  // 002B1B72 jnz 0x002B1B87
        c.eax = R32(c.ebx + 0x4u);  // 002B1B74 mov eax, [ebx+0x04]
        c.ecx = R32(c.ebx + 0xCu);  // 002B1B77 mov ecx, [ebx+0x0C]
        W8(c.eax + c.ecx * 1, uint8_t(0x0u));  // 002B1B7A mov byte ptr [eax+ecx*1], 0x00
        W32(c.ebx + 0xCu, R32(c.ebx + 0xCu) + 1u);  // 002B1B7E inc [ebx+0x0C]
        c.edi = Pop(c);  // 002B1B81 pop edi
        c.esi = Pop(c);  // 002B1B82 pop esi
        c.esp = c.ebp;  // 002B1B83 mov esp, ebp
        c.ebp = Pop(c);  // 002B1B85 pop ebp
        return Ret(c);  // 002B1B86 ret
    }
    c.eax = c.esi;  // 002B1B87 mov eax, esi
    c.edx = c.eax + 0x1u;  // 002B1B89 lea edx, [eax+0x01]
    c.esp = c.esp;  // 002B1B8C lea esp, [esp]
loc_002B1B90:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002B1B90 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002B1B92 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002B1B90;  // 002B1B95 jnz 0x002B1B90
    c.eax = c.eax - c.edx;  // 002B1B97 sub eax, edx
    ua = c.eax; ub = 0x100u;
    W32(c.esp + 0xCu, c.eax);  // 002B1B9E mov [esp+0x0C], eax
    if (int32_t(ua) >= int32_t(ub)) {  // 002B1BA2 jl 0x002B1BB6
        c.eax = R32(c.ebx + 0xCu);  // 002B1BA4 mov eax, [ebx+0x0C]
        c.edx = R32(c.ebx + 0x4u);  // 002B1BA7 mov edx, [ebx+0x04]
        W8(c.edx + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 002B1BAA mov byte ptr [edx+eax*1], cl
        W32(c.ebx + 0xCu, R32(c.ebx + 0xCu) + 1u);  // 002B1BAD inc [ebx+0x0C]
        c.edi = Pop(c);  // 002B1BB0 pop edi
        c.esi = Pop(c);  // 002B1BB1 pop esi
        c.esp = c.ebp;  // 002B1BB2 mov esp, ebp
        c.ebp = Pop(c);  // 002B1BB4 pop ebp
        return Ret(c);  // 002B1BB5 ret
    }
    c.ecx = 0u;  // 002B1BB6 xor ecx, ecx
    if (int32_t(c.eax) > 0) {  // 002B1BBA jle 0x002B1BD2
        c.ecx = c.eax;  // 002B1BBC mov ecx, eax
        c.edx = c.ecx;  // 002B1BBE mov edx, ecx
        c.ecx = c.ecx >> 2u;  // 002B1BC0 shr ecx, 0x02
        c.edi = c.esp + 0x10u;  // 002B1BC3 lea edi, [esp+0x10]
        x86_rep_movs(c, kernel::g_base, 4);  // 002B1BC7 rep movsd
        c.ecx = c.edx;  // 002B1BC9 mov ecx, edx
        c.ecx = c.ecx & 0x3u;  // 002B1BCB and ecx, 0x03
        x86_rep_movs(c, kernel::g_base, 1);  // 002B1BCE rep movsb
        c.ecx = c.eax;  // 002B1BD0 mov ecx, eax
    }
    c.eax = R32(c.ebx + 0x4u);  // 002B1BD2 mov eax, [ebx+0x04]
    W8(c.esp + c.ecx * 1 + 0x10u, uint8_t(0x0u));  // 002B1BD5 mov byte ptr [esp+ecx*1+0x10], 0x00
    c.ecx = R32(c.ebx + 0xCu);  // 002B1BDA mov ecx, [ebx+0x0C]
    c.edx = c.esp + 0x10u;  // 002B1BDD lea edx, [esp+0x10]
    c.eax = c.eax + c.ecx;  // 002B1BE1 add eax, ecx
loc_002B1BE3:
    SetLow8(c.ecx, uint32_t(R8(c.edx)));  // 002B1BE3 mov cl, byte ptr [edx]
    c.edx = c.edx + 1u;  // 002B1BE5 inc edx
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 002B1BE6 mov byte ptr [eax], cl
    c.eax = c.eax + 1u;  // 002B1BE8 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002B1BE3;  // 002B1BEB jnz 0x002B1BE3
    c.eax = R32(c.esp + 0xCu);  // 002B1BED mov eax, [esp+0x0C]
    c.ecx = R32(c.ebx + 0xCu);  // 002B1BF1 mov ecx, [ebx+0x0C]
    c.eax = c.eax + 1u;  // 002B1BF4 inc eax
    c.ecx = c.ecx + c.eax;  // 002B1BF5 add ecx, eax
    c.edi = Pop(c);  // 002B1BF7 pop edi
    W32(c.ebx + 0xCu, c.ecx);  // 002B1BF8 mov [ebx+0x0C], ecx
    c.esi = Pop(c);  // 002B1BFB pop esi
    c.esp = c.ebp;  // 002B1BFC mov esp, ebp
    c.ebp = Pop(c);  // 002B1BFE pop ebp
    return Ret(c);  // 002B1BFF ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002B1B60) { decomp::exact::MSG_WriteString(ctx); }

// the old command in eax, the message in esi, the new command in edi
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// MSG_ReadDeltaUsercmd: a user command read from a message (data +4, size +0xc, read count +0x10) against the one
// before it: the server time (+0) as a byte's delta when a flag byte is set, else a long; then a flag byte: without
// it everything else is the old command's; with it the three angles (+8, +0xc, +0x10) as shorts (-1 when the read
// runs past the end), the moves +0x14, +0x15, +0x16 and the buttons +4, +5, +6 as bytes (0xff past the end) and five
// floats from +0x18. The game reads each angle's two bytes into the slot it saved ecx in, so ecx comes back as the
// last angle's bytes over the caller's ecx; eax and edx as the last read leaves them
static void MSG_ReadDeltaUsercmd(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002B1570 push ecx
    Push(c, c.ebx);  // 002B1571 push ebx
    c.ebx = c.eax;  // 002B1572 mov ebx, eax
    c.eax = R32(c.esi + 0x10u);  // 002B1574 mov eax, [esi+0x10]
    Push(c, c.ebp);  // 002B1577 push ebp
    c.ebp = R32(c.esi + 0x4u);  // 002B1578 mov ebp, [esi+0x04]
    c.ecx = uint32_t(R8(c.eax + c.ebp * 1));  // 002B157B movzx ecx, byte ptr [eax+ebp*1]
    c.eax = c.eax + 1u;  // 002B157F inc eax
    ua = c.ecx;
    W32(c.esi + 0x10u, c.eax);  // 002B1582 mov [esi+0x10], eax
    if (ua != 0) {  // 002B1585 jz 0x002B159F
        SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebp * 1)));  // 002B1587 mov cl, byte ptr [eax+ebp*1]
        c.edx = R32(c.esi + 0xCu);  // 002B158A mov edx, [esi+0x0C]
        c.eax = c.eax + 1u;  // 002B158D inc eax
        ua = c.eax; ub = c.edx;
        W32(c.esi + 0x10u, c.eax);  // 002B1590 mov [esi+0x10], eax
        if (int32_t(ua) > int32_t(ub)) {  // 002B1593 jle 0x002B1598
            SetLow8(c.ecx, (c.ecx & 0xFF) | 0xFFu);  // 002B1595 or cl, 0xFF
        }
        c.eax = (c.ecx & 0xFF);  // 002B1598 movzx eax, cl
        c.eax = c.eax + R32(c.ebx);  // 002B159B add eax, [ebx]
        goto loc_002B15A6;  // 002B159D jmp 0x002B15A6
    }
    c.eax = c.esi;  // 002B159F mov eax, esi
    CallAt(c, 0x002AA5B0, 0x002B15A6);  // 002B15A1 call 0x002AA5B0
loc_002B15A6:
    W32(c.edi, c.eax);  // 002B15A6 mov [edi], eax
    c.eax = R32(c.esi + 0x10u);  // 002B15A8 mov eax, [esi+0x10]
    c.ecx = R32(c.esi + 0x4u);  // 002B15AB mov ecx, [esi+0x04]
    c.edx = uint32_t(R8(c.ecx + c.eax * 1));  // 002B15AE movzx edx, byte ptr [ecx+eax*1]
    c.eax = c.eax + 1u;  // 002B15B2 inc eax
    ua = c.edx;
    W32(c.esi + 0x10u, c.eax);  // 002B15B5 mov [esi+0x10], eax
    if (ua != 0) {  // 002B15B8 jz 0x002B171B
        SetLow8(c.edx, uint32_t(R8(c.eax + c.ecx * 1)));  // 002B15BE mov dl, byte ptr [eax+ecx*1]
        c.eax = c.eax + 1u;  // 002B15C1 inc eax
        W32(c.esi + 0x10u, c.eax);  // 002B15C2 mov [esi+0x10], eax
        SetLow8(c.ecx, uint32_t(R8(c.eax + c.ecx * 1)));  // 002B15C5 mov cl, byte ptr [eax+ecx*1]
        W8(c.esp + 0x9u, uint8_t((c.ecx & 0xFF)));  // 002B15C8 mov byte ptr [esp+0x09], cl
        c.ecx = R32(c.esi + 0xCu);  // 002B15CC mov ecx, [esi+0x0C]
        c.eax = c.eax + 1u;  // 002B15CF inc eax
        ua = c.eax; ub = c.ecx;
        W8(c.esp + 0x8u, uint8_t((c.edx & 0xFF)));  // 002B15D2 mov byte ptr [esp+0x08], dl
        W32(c.esi + 0x10u, c.eax);  // 002B15D6 mov [esi+0x10], eax
        c.edx = 0xFFFFFFFFu;  // 002B15D9 mov edx, 0xFFFFFFFF
        if (int32_t(ua) > int32_t(ub)) {  // 002B15DE jle 0x002B15E4
            W32(c.esp + 0x8u, c.edx);  // 002B15E0 mov [esp+0x08], edx
        }
        c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esp + 0x8u)))));  // 002B15E4 movsx eax, word ptr [esp+0x08]
        W32(c.edi + 0x8u, c.eax);  // 002B15E9 mov [edi+0x08], eax
        c.eax = R32(c.esi + 0x10u);  // 002B15EC mov eax, [esi+0x10]
        c.ecx = R32(c.esi + 0x4u);  // 002B15EF mov ecx, [esi+0x04]
        SetLow8(c.ebx, uint32_t(R8(c.ecx + c.eax * 1)));  // 002B15F2 mov bl, byte ptr [ecx+eax*1]
        c.eax = c.eax + 1u;  // 002B15F5 inc eax
        W32(c.esi + 0x10u, c.eax);  // 002B15F6 mov [esi+0x10], eax
        SetLow8(c.ecx, uint32_t(R8(c.eax + c.ecx * 1)));  // 002B15F9 mov cl, byte ptr [eax+ecx*1]
        W8(c.esp + 0x9u, uint8_t((c.ecx & 0xFF)));  // 002B15FC mov byte ptr [esp+0x09], cl
        c.ecx = R32(c.esi + 0xCu);  // 002B1600 mov ecx, [esi+0x0C]
        c.eax = c.eax + 1u;  // 002B1603 inc eax
        ua = c.eax; ub = c.ecx;
        W8(c.esp + 0x8u, uint8_t((c.ebx & 0xFF)));  // 002B1606 mov byte ptr [esp+0x08], bl
        W32(c.esi + 0x10u, c.eax);  // 002B160A mov [esi+0x10], eax
        if (int32_t(ua) > int32_t(ub)) {  // 002B160D jle 0x002B1613
            W32(c.esp + 0x8u, c.edx);  // 002B160F mov [esp+0x08], edx
        }
        c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esp + 0x8u)))));  // 002B1613 movsx eax, word ptr [esp+0x08]
        W32(c.edi + 0xCu, c.eax);  // 002B1618 mov [edi+0x0C], eax
        c.eax = R32(c.esi + 0x10u);  // 002B161B mov eax, [esi+0x10]
        c.ecx = R32(c.esi + 0x4u);  // 002B161E mov ecx, [esi+0x04]
        SetLow8(c.ebx, uint32_t(R8(c.ecx + c.eax * 1)));  // 002B1621 mov bl, byte ptr [ecx+eax*1]
        c.eax = c.eax + 1u;  // 002B1624 inc eax
        W32(c.esi + 0x10u, c.eax);  // 002B1625 mov [esi+0x10], eax
        SetLow8(c.ecx, uint32_t(R8(c.eax + c.ecx * 1)));  // 002B1628 mov cl, byte ptr [eax+ecx*1]
        W8(c.esp + 0x9u, uint8_t((c.ecx & 0xFF)));  // 002B162B mov byte ptr [esp+0x09], cl
        c.ecx = R32(c.esi + 0xCu);  // 002B162F mov ecx, [esi+0x0C]
        c.eax = c.eax + 1u;  // 002B1632 inc eax
        ua = c.eax; ub = c.ecx;
        W8(c.esp + 0x8u, uint8_t((c.ebx & 0xFF)));  // 002B1635 mov byte ptr [esp+0x08], bl
        W32(c.esi + 0x10u, c.eax);  // 002B1639 mov [esi+0x10], eax
        if (int32_t(ua) > int32_t(ub)) {  // 002B163C jle 0x002B1642
            W32(c.esp + 0x8u, c.edx);  // 002B163E mov [esp+0x08], edx
        }
        c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esp + 0x8u)))));  // 002B1642 movsx eax, word ptr [esp+0x08]
        W32(c.edi + 0x10u, c.eax);  // 002B1647 mov [edi+0x10], eax
        c.eax = R32(c.esi + 0x10u);  // 002B164A mov eax, [esi+0x10]
        c.ecx = R32(c.esi + 0x4u);  // 002B164D mov ecx, [esi+0x04]
        SetLow8(c.ecx, uint32_t(R8(c.eax + c.ecx * 1)));  // 002B1650 mov cl, byte ptr [eax+ecx*1]
        c.ebx = R32(c.esi + 0xCu);  // 002B1653 mov ebx, [esi+0x0C]
        c.eax = c.eax + 1u;  // 002B1656 inc eax
        ua = c.eax; ub = c.ebx;
        W32(c.esi + 0x10u, c.eax);  // 002B1659 mov [esi+0x10], eax
        if (int32_t(ua) > int32_t(ub)) {  // 002B165C jle 0x002B1660
            SetLow8(c.ecx, (c.edx & 0xFF));  // 002B165E mov cl, dl
        }
        W8(c.edi + 0x14u, uint8_t((c.ecx & 0xFF)));  // 002B1660 mov byte ptr [edi+0x14], cl
        c.eax = R32(c.esi + 0x10u);  // 002B1663 mov eax, [esi+0x10]
        c.ecx = R32(c.esi + 0x4u);  // 002B1666 mov ecx, [esi+0x04]
        SetLow8(c.ecx, uint32_t(R8(c.eax + c.ecx * 1)));  // 002B1669 mov cl, byte ptr [eax+ecx*1]
        c.ebx = R32(c.esi + 0xCu);  // 002B166C mov ebx, [esi+0x0C]
        c.eax = c.eax + 1u;  // 002B166F inc eax
        ua = c.eax; ub = c.ebx;
        W32(c.esi + 0x10u, c.eax);  // 002B1672 mov [esi+0x10], eax
        if (int32_t(ua) > int32_t(ub)) {  // 002B1675 jle 0x002B1679
            SetLow8(c.ecx, (c.edx & 0xFF));  // 002B1677 mov cl, dl
        }
        W8(c.edi + 0x15u, uint8_t((c.ecx & 0xFF)));  // 002B1679 mov byte ptr [edi+0x15], cl
        c.eax = R32(c.esi + 0x10u);  // 002B167C mov eax, [esi+0x10]
        c.ecx = R32(c.esi + 0x4u);  // 002B167F mov ecx, [esi+0x04]
        SetLow8(c.ecx, uint32_t(R8(c.eax + c.ecx * 1)));  // 002B1682 mov cl, byte ptr [eax+ecx*1]
        c.ebx = R32(c.esi + 0xCu);  // 002B1685 mov ebx, [esi+0x0C]
        c.eax = c.eax + 1u;  // 002B1688 inc eax
        ua = c.eax; ub = c.ebx;
        W32(c.esi + 0x10u, c.eax);  // 002B168B mov [esi+0x10], eax
        if (int32_t(ua) > int32_t(ub)) {  // 002B168E jle 0x002B1692
            SetLow8(c.ecx, (c.edx & 0xFF));  // 002B1690 mov cl, dl
        }
        W8(c.edi + 0x16u, uint8_t((c.ecx & 0xFF)));  // 002B1692 mov byte ptr [edi+0x16], cl
        c.eax = R32(c.esi + 0x10u);  // 002B1695 mov eax, [esi+0x10]
        c.edx = R32(c.esi + 0x4u);  // 002B1698 mov edx, [esi+0x04]
        SetLow8(c.ecx, uint32_t(R8(c.eax + c.edx * 1)));  // 002B169B mov cl, byte ptr [eax+edx*1]
        c.edx = R32(c.esi + 0xCu);  // 002B169E mov edx, [esi+0x0C]
        c.eax = c.eax + 1u;  // 002B16A1 inc eax
        ua = c.eax; ub = c.edx;
        W32(c.esi + 0x10u, c.eax);  // 002B16A4 mov [esi+0x10], eax
        if (int32_t(ua) > int32_t(ub)) {  // 002B16A7 jle 0x002B16AC
            SetLow8(c.ecx, (c.ecx & 0xFF) | 0xFFu);  // 002B16A9 or cl, 0xFF
        }
        W8(c.edi + 0x4u, uint8_t((c.ecx & 0xFF)));  // 002B16AC mov byte ptr [edi+0x04], cl
        c.eax = R32(c.esi + 0x10u);  // 002B16AF mov eax, [esi+0x10]
        c.ecx = R32(c.esi + 0x4u);  // 002B16B2 mov ecx, [esi+0x04]
        SetLow8(c.ecx, uint32_t(R8(c.eax + c.ecx * 1)));  // 002B16B5 mov cl, byte ptr [eax+ecx*1]
        c.edx = R32(c.esi + 0xCu);  // 002B16B8 mov edx, [esi+0x0C]
        c.eax = c.eax + 1u;  // 002B16BB inc eax
        ua = c.eax; ub = c.edx;
        W32(c.esi + 0x10u, c.eax);  // 002B16BE mov [esi+0x10], eax
        if (int32_t(ua) > int32_t(ub)) {  // 002B16C1 jle 0x002B16C6
            SetLow8(c.ecx, (c.ecx & 0xFF) | 0xFFu);  // 002B16C3 or cl, 0xFF
        }
        W8(c.edi + 0x5u, uint8_t((c.ecx & 0xFF)));  // 002B16C6 mov byte ptr [edi+0x05], cl
        c.eax = R32(c.esi + 0x10u);  // 002B16C9 mov eax, [esi+0x10]
        c.edx = R32(c.esi + 0x4u);  // 002B16CC mov edx, [esi+0x04]
        SetLow8(c.ecx, uint32_t(R8(c.eax + c.edx * 1)));  // 002B16CF mov cl, byte ptr [eax+edx*1]
        c.edx = R32(c.esi + 0xCu);  // 002B16D2 mov edx, [esi+0x0C]
        c.eax = c.eax + 1u;  // 002B16D5 inc eax
        ua = c.eax; ub = c.edx;
        W32(c.esi + 0x10u, c.eax);  // 002B16D8 mov [esi+0x10], eax
        if (int32_t(ua) > int32_t(ub)) {  // 002B16DB jle 0x002B16E0
            SetLow8(c.ecx, (c.ecx & 0xFF) | 0xFFu);  // 002B16DD or cl, 0xFF
        }
        c.eax = c.esi;  // 002B16E0 mov eax, esi
        W8(c.edi + 0x6u, uint8_t((c.ecx & 0xFF)));  // 002B16E2 mov byte ptr [edi+0x06], cl
        CallAt(c, 0x002AA560, 0x002B16EA);  // 002B16E5 call 0x002AA560
        W32(c.edi + 0x18u, c.xmm[0].u[0]);  // 002B16EA movss [edi+0x18], xmm0
        CallAt(c, 0x002AA560, 0x002B16F4);  // 002B16EF call 0x002AA560
        W32(c.edi + 0x1Cu, c.xmm[0].u[0]);  // 002B16F4 movss [edi+0x1C], xmm0
        CallAt(c, 0x002AA560, 0x002B16FE);  // 002B16F9 call 0x002AA560
        W32(c.edi + 0x20u, c.xmm[0].u[0]);  // 002B16FE movss [edi+0x20], xmm0
        CallAt(c, 0x002AA560, 0x002B1708);  // 002B1703 call 0x002AA560
        W32(c.edi + 0x24u, c.xmm[0].u[0]);  // 002B1708 movss [edi+0x24], xmm0
        CallAt(c, 0x002AA560, 0x002B1712);  // 002B170D call 0x002AA560
        c.ebp = Pop(c);  // 002B1712 pop ebp
        W32(c.edi + 0x28u, c.xmm[0].u[0]);  // 002B1713 movss [edi+0x28], xmm0
        c.ebx = Pop(c);  // 002B1718 pop ebx
        c.ecx = Pop(c);  // 002B1719 pop ecx
        return Ret(c);  // 002B171A ret
    }
    c.eax = R32(c.ebx + 0x8u);  // 002B171B mov eax, [ebx+0x08]
    W32(c.edi + 0x8u, c.eax);  // 002B171E mov [edi+0x08], eax
    c.ecx = R32(c.ebx + 0xCu);  // 002B1721 mov ecx, [ebx+0x0C]
    W32(c.edi + 0xCu, c.ecx);  // 002B1724 mov [edi+0x0C], ecx
    c.edx = R32(c.ebx + 0x10u);  // 002B1727 mov edx, [ebx+0x10]
    W32(c.edi + 0x10u, c.edx);  // 002B172A mov [edi+0x10], edx
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x14u)));  // 002B172D mov al, byte ptr [ebx+0x14]
    W8(c.edi + 0x14u, uint8_t((c.eax & 0xFF)));  // 002B1730 mov byte ptr [edi+0x14], al
    SetLow8(c.ecx, uint32_t(R8(c.ebx + 0x15u)));  // 002B1733 mov cl, byte ptr [ebx+0x15]
    W8(c.edi + 0x15u, uint8_t((c.ecx & 0xFF)));  // 002B1736 mov byte ptr [edi+0x15], cl
    SetLow8(c.edx, uint32_t(R8(c.ebx + 0x16u)));  // 002B1739 mov dl, byte ptr [ebx+0x16]
    W8(c.edi + 0x16u, uint8_t((c.edx & 0xFF)));  // 002B173C mov byte ptr [edi+0x16], dl
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x4u)));  // 002B173F mov al, byte ptr [ebx+0x04]
    W8(c.edi + 0x4u, uint8_t((c.eax & 0xFF)));  // 002B1742 mov byte ptr [edi+0x04], al
    SetLow8(c.ecx, uint32_t(R8(c.ebx + 0x5u)));  // 002B1745 mov cl, byte ptr [ebx+0x05]
    W8(c.edi + 0x5u, uint8_t((c.ecx & 0xFF)));  // 002B1748 mov byte ptr [edi+0x05], cl
    SetLow8(c.edx, uint32_t(R8(c.ebx + 0x6u)));  // 002B174B mov dl, byte ptr [ebx+0x06]
    W8(c.edi + 0x6u, uint8_t((c.edx & 0xFF)));  // 002B174E mov byte ptr [edi+0x06], dl
    c.eax = R32(c.ebx + 0x18u);  // 002B1751 mov eax, [ebx+0x18]
    W32(c.edi + 0x18u, c.eax);  // 002B1754 mov [edi+0x18], eax
    c.ecx = R32(c.ebx + 0x1Cu);  // 002B1757 mov ecx, [ebx+0x1C]
    W32(c.edi + 0x1Cu, c.ecx);  // 002B175A mov [edi+0x1C], ecx
    c.edx = R32(c.ebx + 0x20u);  // 002B175D mov edx, [ebx+0x20]
    W32(c.edi + 0x20u, c.edx);  // 002B1760 mov [edi+0x20], edx
    c.eax = R32(c.ebx + 0x24u);  // 002B1763 mov eax, [ebx+0x24]
    W32(c.edi + 0x24u, c.eax);  // 002B1766 mov [edi+0x24], eax
    c.ecx = R32(c.ebx + 0x28u);  // 002B1769 mov ecx, [ebx+0x28]
    c.ebp = Pop(c);  // 002B176C pop ebp
    W32(c.edi + 0x28u, c.ecx);  // 002B176D mov [edi+0x28], ecx
    c.ebx = Pop(c);  // 002B1770 pop ebx
    c.ecx = Pop(c);  // 002B1771 pop ecx
    return Ret(c);  // 002B1772 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002B1570) { decomp::exact::MSG_ReadDeltaUsercmd(ctx); }

// the old command in eax, the message in ecx, the new command in edx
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
// MSG_WriteDeltaUsercmd: a user command written into a message (data +4, size +0xc) against the one before it, a
// byte at a time with no check of the message's room: the server time (+0) as a flag byte 1 and its low byte's delta
// when the new one is less than 0x100 past the old (signed), else a flag byte 0 and the whole long; then a flag byte:
// 0 when nothing else changed (the angles +8, +0xc, +0x10, the moves +0x14..+0x16, the buttons +4..+6 and five floats
// from +0x18, compared as floats: a NaN always counts as changed), else 1 and the angles as shorts, the moves and the
// buttons as bytes and the floats' four bytes each. eax comes back as the message's size, ecx the message; edx its
// data when nothing changed, else the last float's high half; xmm0 the last float the comparison or the write loaded
// (the game's own frame, below the entry esp, keeps ebx, esi and edi and the last long written through it)
static void MSG_WriteDeltaUsercmd(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 002B1780 sub esp, 0x08
    Push(c, c.ebx);  // 002B1783 push ebx
    Push(c, c.esi);  // 002B1784 push esi
    c.esi = R32(c.ecx + 0x4u);  // 002B1785 mov esi, [ecx+0x04]
    Push(c, c.edi);  // 002B1788 push edi
    c.edi = c.eax;  // 002B1789 mov edi, eax
    c.eax = R32(c.edx);  // 002B178B mov eax, [edx]
    c.eax = c.eax - R32(c.edi);  // 002B178D sub eax, [edi]
    ua = c.eax; ub = 0x100u;
    c.eax = R32(c.ecx + 0xCu);  // 002B1794 mov eax, [ecx+0x0C]
    if (int32_t(ua) < int32_t(ub)) {  // 002B1797 jnl 0x002B17B4
        W8(c.eax + c.esi * 1, uint8_t(0x1u));  // 002B1799 mov byte ptr [eax+esi*1], 0x01
        c.eax = R32(c.ecx + 0xCu);  // 002B179D mov eax, [ecx+0x0C]
        c.eax = c.eax + 1u;  // 002B17A0 inc eax
        W32(c.ecx + 0xCu, c.eax);  // 002B17A1 mov [ecx+0x0C], eax
        SetLow8(c.ebx, uint32_t(R8(c.edi)));  // 002B17A4 mov bl, byte ptr [edi]
        c.esi = c.eax;  // 002B17A6 mov esi, eax
        SetLow8(c.eax, uint32_t(R8(c.edx)));  // 002B17A8 mov al, byte ptr [edx]
        SetLow8(c.eax, (c.eax & 0xFF) - (c.ebx & 0xFF));  // 002B17AA sub al, bl
        c.ebx = R32(c.ecx + 0x4u);  // 002B17AC mov ebx, [ecx+0x04]
        W8(c.esi + c.ebx * 1, uint8_t((c.eax & 0xFF)));  // 002B17AF mov byte ptr [esi+ebx*1], al
        goto loc_002B17F9;  // 002B17B2 jmp 0x002B17F9
    }
    W8(c.eax + c.esi * 1, uint8_t(0x0u));  // 002B17B4 mov byte ptr [eax+esi*1], 0x00
    c.ebx = R32(c.ecx + 0xCu);  // 002B17B8 mov ebx, [ecx+0x0C]
    c.ebx = c.ebx + 1u;  // 002B17BB inc ebx
    W32(c.ecx + 0xCu, c.ebx);  // 002B17BC mov [ecx+0x0C], ebx
    c.eax = R32(c.edx);  // 002B17BF mov eax, [edx]
    c.esi = c.ebx;  // 002B17C1 mov esi, ebx
    c.ebx = R32(c.ecx + 0x4u);  // 002B17C3 mov ebx, [ecx+0x04]
    W8(c.esi + c.ebx * 1, uint8_t((c.eax & 0xFF)));  // 002B17C6 mov byte ptr [esi+ebx*1], al
    c.esi = R32(c.ecx + 0xCu);  // 002B17C9 mov esi, [ecx+0x0C]
    c.ebx = R32(c.ecx + 0x4u);  // 002B17CC mov ebx, [ecx+0x04]
    c.esi = c.esi + 1u;  // 002B17CF inc esi
    W32(c.ecx + 0xCu, c.esi);  // 002B17D0 mov [ecx+0x0C], esi
    W8(c.esi + c.ebx * 1, uint8_t(((c.eax >> 8) & 0xFF)));  // 002B17D3 mov byte ptr [esi+ebx*1], ah
    c.ebx = R32(c.ecx + 0xCu);  // 002B17D6 mov ebx, [ecx+0x0C]
    c.ebx = c.ebx + 1u;  // 002B17D9 inc ebx
    W32(c.ecx + 0xCu, c.ebx);  // 002B17DA mov [ecx+0x0C], ebx
    c.esi = c.ebx;  // 002B17DD mov esi, ebx
    c.ebx = R32(c.ecx + 0x4u);  // 002B17DF mov ebx, [ecx+0x04]
    W32(c.esp + 0xCu, c.eax);  // 002B17E2 mov [esp+0x0C], eax
    c.eax = c.eax >> 16u;  // 002B17E6 shr eax, 0x10
    W8(c.esi + c.ebx * 1, uint8_t((c.eax & 0xFF)));  // 002B17E9 mov byte ptr [esi+ebx*1], al
    c.esi = R32(c.ecx + 0xCu);  // 002B17EC mov esi, [ecx+0x0C]
    c.ebx = R32(c.ecx + 0x4u);  // 002B17EF mov ebx, [ecx+0x04]
    c.esi = c.esi + 1u;  // 002B17F2 inc esi
    W32(c.ecx + 0xCu, c.esi);  // 002B17F3 mov [ecx+0x0C], esi
    W8(c.esi + c.ebx * 1, uint8_t(((c.eax >> 8) & 0xFF)));  // 002B17F6 mov byte ptr [esi+ebx*1], ah
loc_002B17F9:
    c.eax = R32(c.ecx + 0xCu);  // 002B17F9 mov eax, [ecx+0x0C]
    c.eax = c.eax + 1u;  // 002B17FC inc eax
    W32(c.ecx + 0xCu, c.eax);  // 002B17FD mov [ecx+0x0C], eax
    c.ebx = R32(c.edx + 0x8u);  // 002B1800 mov ebx, [edx+0x08]
    c.esi = c.eax;  // 002B1803 mov esi, eax
    c.eax = R32(c.edi + 0x8u);  // 002B1805 mov eax, [edi+0x08]
    if (c.eax != c.ebx) goto loc_002B18C0;  // 002B180A jnz 0x002B18C0
    c.eax = R32(c.edi + 0xCu);  // 002B1810 mov eax, [edi+0x0C]
    if (c.eax != R32(c.edx + 0xCu)) goto loc_002B18C0;  // 002B1816 jnz 0x002B18C0
    c.eax = R32(c.edi + 0x10u);  // 002B181C mov eax, [edi+0x10]
    if (c.eax != R32(c.edx + 0x10u)) goto loc_002B18C0;  // 002B1822 jnz 0x002B18C0
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x14u)));  // 002B1828 mov al, byte ptr [edi+0x14]
    if ((c.eax & 0xFF) != uint32_t(R8(c.edx + 0x14u))) goto loc_002B18C0;  // 002B182E jnz 0x002B18C0
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x15u)));  // 002B1834 mov al, byte ptr [edi+0x15]
    if ((c.eax & 0xFF) != uint32_t(R8(c.edx + 0x15u))) goto loc_002B18C0;  // 002B183A jnz 0x002B18C0
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x16u)));  // 002B1840 mov al, byte ptr [edi+0x16]
    if ((c.eax & 0xFF) != uint32_t(R8(c.edx + 0x16u))) goto loc_002B18C0;  // 002B1846 jnz 0x002B18C0
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x4u)));  // 002B1848 mov al, byte ptr [edi+0x04]
    if ((c.eax & 0xFF) != uint32_t(R8(c.edx + 0x4u))) goto loc_002B18C0;  // 002B184E jnz 0x002B18C0
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x5u)));  // 002B1850 mov al, byte ptr [edi+0x05]
    if ((c.eax & 0xFF) != uint32_t(R8(c.edx + 0x5u))) goto loc_002B18C0;  // 002B1856 jnz 0x002B18C0
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x6u)));  // 002B1858 mov al, byte ptr [edi+0x06]
    if ((c.eax & 0xFF) != uint32_t(R8(c.edx + 0x6u))) goto loc_002B18C0;  // 002B185E jnz 0x002B18C0
    LoadSS(c, 0, R32(c.edi + 0x18u));  // 002B1860 movss xmm0, dword ptr [edi+0x18]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.edx + 0x18u)));  // 002B1869 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002B18C0;  // 002B186D jp 0x002B18C0
    LoadSS(c, 0, R32(c.edi + 0x1Cu));  // 002B186F movss xmm0, dword ptr [edi+0x1C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.edx + 0x1Cu)));  // 002B1878 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002B18C0;  // 002B187C jp 0x002B18C0
    LoadSS(c, 0, R32(c.edi + 0x20u));  // 002B187E movss xmm0, dword ptr [edi+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.edx + 0x20u)));  // 002B1887 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002B18C0;  // 002B188B jp 0x002B18C0
    LoadSS(c, 0, R32(c.edi + 0x24u));  // 002B188D movss xmm0, dword ptr [edi+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.edx + 0x24u)));  // 002B1896 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002B18C0;  // 002B189A jp 0x002B18C0
    LoadSS(c, 0, R32(c.edi + 0x28u));  // 002B189C movss xmm0, dword ptr [edi+0x28]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.edx + 0x28u)));  // 002B18A5 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002B18C0;  // 002B18A9 jp 0x002B18C0
    c.edx = R32(c.ecx + 0x4u);  // 002B18AB mov edx, [ecx+0x04]
    W8(c.esi + c.edx * 1, uint8_t(0x0u));  // 002B18AE mov byte ptr [esi+edx*1], 0x00
    c.eax = R32(c.ecx + 0xCu);  // 002B18B2 mov eax, [ecx+0x0C]
    c.edi = Pop(c);  // 002B18B5 pop edi
    c.eax = c.eax + 1u;  // 002B18B6 inc eax
    c.esi = Pop(c);  // 002B18B7 pop esi
    W32(c.ecx + 0xCu, c.eax);  // 002B18B8 mov [ecx+0x0C], eax
    c.ebx = Pop(c);  // 002B18BB pop ebx
    c.esp = c.esp + 0x8u;  // 002B18BC add esp, 0x08
    return Ret(c);  // 002B18BF ret
loc_002B18C0:
    c.eax = R32(c.ecx + 0x4u);  // 002B18C0 mov eax, [ecx+0x04]
    W8(c.esi + c.eax * 1, uint8_t(0x1u));  // 002B18C3 mov byte ptr [esi+eax*1], 0x01
    c.eax = R32(c.ecx + 0xCu);  // 002B18C7 mov eax, [ecx+0x0C]
    c.edi = R32(c.ecx + 0x4u);  // 002B18CA mov edi, [ecx+0x04]
    c.eax = c.eax + 1u;  // 002B18CD inc eax
    W32(c.ecx + 0xCu, c.eax);  // 002B18CE mov [ecx+0x0C], eax
    c.esi = c.eax;  // 002B18D1 mov esi, eax
    c.eax = R32(c.edx + 0x8u);  // 002B18D3 mov eax, [edx+0x08]
    W8(c.esi + c.edi * 1, uint8_t((c.eax & 0xFF)));  // 002B18D6 mov byte ptr [esi+edi*1], al
    c.ebx = R32(c.ecx + 0xCu);  // 002B18D9 mov ebx, [ecx+0x0C]
    c.edi = R32(c.ecx + 0x4u);  // 002B18DC mov edi, [ecx+0x04]
    c.ebx = c.ebx + 1u;  // 002B18DF inc ebx
    W32(c.ecx + 0xCu, c.ebx);  // 002B18E0 mov [ecx+0x0C], ebx
    c.esi = c.ebx;  // 002B18E3 mov esi, ebx
    W8(c.esi + c.edi * 1, uint8_t(((c.eax >> 8) & 0xFF)));  // 002B18E5 mov byte ptr [esi+edi*1], ah
    c.edi = R32(c.ecx + 0xCu);  // 002B18E8 mov edi, [ecx+0x0C]
    c.edi = c.edi + 1u;  // 002B18EB inc edi
    W32(c.ecx + 0xCu, c.edi);  // 002B18EC mov [ecx+0x0C], edi
    c.eax = R32(c.edx + 0xCu);  // 002B18EF mov eax, [edx+0x0C]
    c.esi = c.edi;  // 002B18F2 mov esi, edi
    c.edi = R32(c.ecx + 0x4u);  // 002B18F4 mov edi, [ecx+0x04]
    W8(c.esi + c.edi * 1, uint8_t((c.eax & 0xFF)));  // 002B18F7 mov byte ptr [esi+edi*1], al
    c.esi = R32(c.ecx + 0xCu);  // 002B18FA mov esi, [ecx+0x0C]
    c.edi = R32(c.ecx + 0x4u);  // 002B18FD mov edi, [ecx+0x04]
    c.esi = c.esi + 1u;  // 002B1900 inc esi
    W32(c.ecx + 0xCu, c.esi);  // 002B1901 mov [ecx+0x0C], esi
    W8(c.esi + c.edi * 1, uint8_t(((c.eax >> 8) & 0xFF)));  // 002B1904 mov byte ptr [esi+edi*1], ah
    c.eax = R32(c.ecx + 0xCu);  // 002B1907 mov eax, [ecx+0x0C]
    c.edi = R32(c.ecx + 0x4u);  // 002B190A mov edi, [ecx+0x04]
    c.eax = c.eax + 1u;  // 002B190D inc eax
    W32(c.ecx + 0xCu, c.eax);  // 002B190E mov [ecx+0x0C], eax
    c.esi = c.eax;  // 002B1911 mov esi, eax
    c.eax = R32(c.edx + 0x10u);  // 002B1913 mov eax, [edx+0x10]
    W8(c.esi + c.edi * 1, uint8_t((c.eax & 0xFF)));  // 002B1916 mov byte ptr [esi+edi*1], al
    c.ebx = R32(c.ecx + 0xCu);  // 002B1919 mov ebx, [ecx+0x0C]
    c.edi = R32(c.ecx + 0x4u);  // 002B191C mov edi, [ecx+0x04]
    c.ebx = c.ebx + 1u;  // 002B191F inc ebx
    W32(c.ecx + 0xCu, c.ebx);  // 002B1920 mov [ecx+0x0C], ebx
    c.esi = c.ebx;  // 002B1923 mov esi, ebx
    W8(c.esi + c.edi * 1, uint8_t(((c.eax >> 8) & 0xFF)));  // 002B1925 mov byte ptr [esi+edi*1], ah
    c.edi = R32(c.ecx + 0xCu);  // 002B1928 mov edi, [ecx+0x0C]
    c.eax = R32(c.ecx + 0x4u);  // 002B192B mov eax, [ecx+0x04]
    c.edi = c.edi + 1u;  // 002B192E inc edi
    W32(c.ecx + 0xCu, c.edi);  // 002B192F mov [ecx+0x0C], edi
    SetLow8(c.ebx, uint32_t(R8(c.edx + 0x14u)));  // 002B1932 mov bl, byte ptr [edx+0x14]
    c.esi = c.edi;  // 002B1935 mov esi, edi
    W8(c.esi + c.eax * 1, uint8_t((c.ebx & 0xFF)));  // 002B1937 mov byte ptr [esi+eax*1], bl
    c.esi = R32(c.ecx + 0xCu);  // 002B193A mov esi, [ecx+0x0C]
    c.eax = R32(c.ecx + 0x4u);  // 002B193D mov eax, [ecx+0x04]
    c.esi = c.esi + 1u;  // 002B1940 inc esi
    W32(c.ecx + 0xCu, c.esi);  // 002B1941 mov [ecx+0x0C], esi
    SetLow8(c.ebx, uint32_t(R8(c.edx + 0x15u)));  // 002B1944 mov bl, byte ptr [edx+0x15]
    W8(c.esi + c.eax * 1, uint8_t((c.ebx & 0xFF)));  // 002B1947 mov byte ptr [esi+eax*1], bl
    c.eax = R32(c.ecx + 0xCu);  // 002B194A mov eax, [ecx+0x0C]
    c.eax = c.eax + 1u;  // 002B194D inc eax
    W32(c.ecx + 0xCu, c.eax);  // 002B194E mov [ecx+0x0C], eax
    SetLow8(c.ebx, uint32_t(R8(c.edx + 0x16u)));  // 002B1951 mov bl, byte ptr [edx+0x16]
    c.esi = c.eax;  // 002B1954 mov esi, eax
    c.eax = R32(c.ecx + 0x4u);  // 002B1956 mov eax, [ecx+0x04]
    W8(c.esi + c.eax * 1, uint8_t((c.ebx & 0xFF)));  // 002B1959 mov byte ptr [esi+eax*1], bl
    c.ebx = R32(c.ecx + 0xCu);  // 002B195C mov ebx, [ecx+0x0C]
    c.eax = R32(c.ecx + 0x4u);  // 002B195F mov eax, [ecx+0x04]
    c.ebx = c.ebx + 1u;  // 002B1962 inc ebx
    W32(c.ecx + 0xCu, c.ebx);  // 002B1963 mov [ecx+0x0C], ebx
    c.esi = c.ebx;  // 002B1966 mov esi, ebx
    SetLow8(c.ebx, uint32_t(R8(c.edx + 0x4u)));  // 002B1968 mov bl, byte ptr [edx+0x04]
    W8(c.esi + c.eax * 1, uint8_t((c.ebx & 0xFF)));  // 002B196B mov byte ptr [esi+eax*1], bl
    c.edi = R32(c.ecx + 0xCu);  // 002B196E mov edi, [ecx+0x0C]
    c.eax = R32(c.ecx + 0x4u);  // 002B1971 mov eax, [ecx+0x04]
    c.edi = c.edi + 1u;  // 002B1974 inc edi
    W32(c.ecx + 0xCu, c.edi);  // 002B1975 mov [ecx+0x0C], edi
    SetLow8(c.ebx, uint32_t(R8(c.edx + 0x5u)));  // 002B1978 mov bl, byte ptr [edx+0x05]
    c.esi = c.edi;  // 002B197B mov esi, edi
    W8(c.esi + c.eax * 1, uint8_t((c.ebx & 0xFF)));  // 002B197D mov byte ptr [esi+eax*1], bl
    c.esi = R32(c.ecx + 0xCu);  // 002B1980 mov esi, [ecx+0x0C]
    c.eax = R32(c.ecx + 0x4u);  // 002B1983 mov eax, [ecx+0x04]
    c.esi = c.esi + 1u;  // 002B1986 inc esi
    W32(c.ecx + 0xCu, c.esi);  // 002B1987 mov [ecx+0x0C], esi
    SetLow8(c.ebx, uint32_t(R8(c.edx + 0x6u)));  // 002B198A mov bl, byte ptr [edx+0x06]
    W8(c.esi + c.eax * 1, uint8_t((c.ebx & 0xFF)));  // 002B198D mov byte ptr [esi+eax*1], bl
    c.eax = R32(c.ecx + 0xCu);  // 002B1990 mov eax, [ecx+0x0C]
    c.eax = c.eax + 1u;  // 002B1993 inc eax
    W32(c.ecx + 0xCu, c.eax);  // 002B1994 mov [ecx+0x0C], eax
    LoadSS(c, 0, R32(c.edx + 0x18u));  // 002B1997 movss xmm0, dword ptr [edx+0x18]
    c.esi = c.eax;  // 002B199C mov esi, eax
    c.eax = R32(c.ecx + 0x4u);  // 002B199E mov eax, [ecx+0x04]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002B19A1 movss [esp+0x0C], xmm0
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0xCu)));  // 002B19A7 mov bl, byte ptr [esp+0x0C]
    W8(c.esi + c.eax * 1, uint8_t((c.ebx & 0xFF)));  // 002B19AB mov byte ptr [esi+eax*1], bl
    c.ebx = R32(c.ecx + 0xCu);  // 002B19AE mov ebx, [ecx+0x0C]
    c.eax = R32(c.ecx + 0x4u);  // 002B19B1 mov eax, [ecx+0x04]
    c.ebx = c.ebx + 1u;  // 002B19B4 inc ebx
    W32(c.ecx + 0xCu, c.ebx);  // 002B19B5 mov [ecx+0x0C], ebx
    c.esi = c.ebx;  // 002B19B8 mov esi, ebx
    c.ebx = R32(c.esp + 0xCu);  // 002B19BA mov ebx, [esp+0x0C]
    c.ebx = c.ebx >> 8u;  // 002B19BE shr ebx, 0x08
    W8(c.esi + c.eax * 1, uint8_t((c.ebx & 0xFF)));  // 002B19C1 mov byte ptr [esi+eax*1], bl
    c.edi = R32(c.ecx + 0xCu);  // 002B19C4 mov edi, [ecx+0x0C]
    c.eax = R32(c.esp + 0xCu);  // 002B19C7 mov eax, [esp+0x0C]
    c.edi = c.edi + 1u;  // 002B19CB inc edi
    W32(c.ecx + 0xCu, c.edi);  // 002B19CC mov [ecx+0x0C], edi
    c.eax = c.eax >> 16u;  // 002B19CF shr eax, 0x10
    c.esi = c.edi;  // 002B19D2 mov esi, edi
    c.edi = R32(c.ecx + 0x4u);  // 002B19D4 mov edi, [ecx+0x04]
    W8(c.esi + c.edi * 1, uint8_t((c.eax & 0xFF)));  // 002B19D7 mov byte ptr [esi+edi*1], al
    c.esi = R32(c.ecx + 0xCu);  // 002B19DA mov esi, [ecx+0x0C]
    c.edi = R32(c.ecx + 0x4u);  // 002B19DD mov edi, [ecx+0x04]
    c.esi = c.esi + 1u;  // 002B19E0 inc esi
    W32(c.ecx + 0xCu, c.esi);  // 002B19E1 mov [ecx+0x0C], esi
    W8(c.esi + c.edi * 1, uint8_t(((c.eax >> 8) & 0xFF)));  // 002B19E4 mov byte ptr [esi+edi*1], ah
    c.eax = R32(c.ecx + 0xCu);  // 002B19E7 mov eax, [ecx+0x0C]
    c.eax = c.eax + 1u;  // 002B19EA inc eax
    W32(c.ecx + 0xCu, c.eax);  // 002B19EB mov [ecx+0x0C], eax
    LoadSS(c, 0, R32(c.edx + 0x1Cu));  // 002B19EE movss xmm0, dword ptr [edx+0x1C]
    c.esi = c.eax;  // 002B19F3 mov esi, eax
    c.eax = R32(c.ecx + 0x4u);  // 002B19F5 mov eax, [ecx+0x04]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002B19F8 movss [esp+0x0C], xmm0
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0xCu)));  // 002B19FE mov bl, byte ptr [esp+0x0C]
    W8(c.esi + c.eax * 1, uint8_t((c.ebx & 0xFF)));  // 002B1A02 mov byte ptr [esi+eax*1], bl
    c.ebx = R32(c.ecx + 0xCu);  // 002B1A05 mov ebx, [ecx+0x0C]
    c.eax = R32(c.ecx + 0x4u);  // 002B1A08 mov eax, [ecx+0x04]
    c.ebx = c.ebx + 1u;  // 002B1A0B inc ebx
    W32(c.ecx + 0xCu, c.ebx);  // 002B1A0C mov [ecx+0x0C], ebx
    c.esi = c.ebx;  // 002B1A0F mov esi, ebx
    c.ebx = R32(c.esp + 0xCu);  // 002B1A11 mov ebx, [esp+0x0C]
    c.ebx = c.ebx >> 8u;  // 002B1A15 shr ebx, 0x08
    W8(c.esi + c.eax * 1, uint8_t((c.ebx & 0xFF)));  // 002B1A18 mov byte ptr [esi+eax*1], bl
    c.edi = R32(c.ecx + 0xCu);  // 002B1A1B mov edi, [ecx+0x0C]
    c.eax = R32(c.esp + 0xCu);  // 002B1A1E mov eax, [esp+0x0C]
    c.edi = c.edi + 1u;  // 002B1A22 inc edi
    W32(c.ecx + 0xCu, c.edi);  // 002B1A23 mov [ecx+0x0C], edi
    c.eax = c.eax >> 16u;  // 002B1A26 shr eax, 0x10
    c.esi = c.edi;  // 002B1A29 mov esi, edi
    c.edi = R32(c.ecx + 0x4u);  // 002B1A2B mov edi, [ecx+0x04]
    W8(c.esi + c.edi * 1, uint8_t((c.eax & 0xFF)));  // 002B1A2E mov byte ptr [esi+edi*1], al
    c.esi = R32(c.ecx + 0xCu);  // 002B1A31 mov esi, [ecx+0x0C]
    c.edi = R32(c.ecx + 0x4u);  // 002B1A34 mov edi, [ecx+0x04]
    c.esi = c.esi + 1u;  // 002B1A37 inc esi
    W32(c.ecx + 0xCu, c.esi);  // 002B1A38 mov [ecx+0x0C], esi
    W8(c.esi + c.edi * 1, uint8_t(((c.eax >> 8) & 0xFF)));  // 002B1A3B mov byte ptr [esi+edi*1], ah
    c.eax = R32(c.ecx + 0xCu);  // 002B1A3E mov eax, [ecx+0x0C]
    c.eax = c.eax + 1u;  // 002B1A41 inc eax
    W32(c.ecx + 0xCu, c.eax);  // 002B1A42 mov [ecx+0x0C], eax
    LoadSS(c, 0, R32(c.edx + 0x20u));  // 002B1A45 movss xmm0, dword ptr [edx+0x20]
    c.esi = c.eax;  // 002B1A4A mov esi, eax
    c.eax = R32(c.ecx + 0x4u);  // 002B1A4C mov eax, [ecx+0x04]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002B1A4F movss [esp+0x0C], xmm0
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0xCu)));  // 002B1A55 mov bl, byte ptr [esp+0x0C]
    W8(c.esi + c.eax * 1, uint8_t((c.ebx & 0xFF)));  // 002B1A59 mov byte ptr [esi+eax*1], bl
    c.ebx = R32(c.ecx + 0xCu);  // 002B1A5C mov ebx, [ecx+0x0C]
    c.eax = R32(c.ecx + 0x4u);  // 002B1A5F mov eax, [ecx+0x04]
    c.ebx = c.ebx + 1u;  // 002B1A62 inc ebx
    W32(c.ecx + 0xCu, c.ebx);  // 002B1A63 mov [ecx+0x0C], ebx
    c.esi = c.ebx;  // 002B1A66 mov esi, ebx
    c.ebx = R32(c.esp + 0xCu);  // 002B1A68 mov ebx, [esp+0x0C]
    c.ebx = c.ebx >> 8u;  // 002B1A6C shr ebx, 0x08
    W8(c.esi + c.eax * 1, uint8_t((c.ebx & 0xFF)));  // 002B1A6F mov byte ptr [esi+eax*1], bl
    c.edi = R32(c.ecx + 0xCu);  // 002B1A72 mov edi, [ecx+0x0C]
    c.edi = c.edi + 1u;  // 002B1A75 inc edi
    W32(c.ecx + 0xCu, c.edi);  // 002B1A76 mov [ecx+0x0C], edi
    c.esi = c.edi;  // 002B1A79 mov esi, edi
    c.edi = R32(c.ecx + 0x4u);  // 002B1A7B mov edi, [ecx+0x04]
    c.eax = R32(c.esp + 0xCu);  // 002B1A7E mov eax, [esp+0x0C]
    c.eax = c.eax >> 16u;  // 002B1A82 shr eax, 0x10
    W8(c.esi + c.edi * 1, uint8_t((c.eax & 0xFF)));  // 002B1A85 mov byte ptr [esi+edi*1], al
    c.esi = R32(c.ecx + 0xCu);  // 002B1A88 mov esi, [ecx+0x0C]
    c.edi = R32(c.ecx + 0x4u);  // 002B1A8B mov edi, [ecx+0x04]
    c.esi = c.esi + 1u;  // 002B1A8E inc esi
    W32(c.ecx + 0xCu, c.esi);  // 002B1A8F mov [ecx+0x0C], esi
    W8(c.esi + c.edi * 1, uint8_t(((c.eax >> 8) & 0xFF)));  // 002B1A92 mov byte ptr [esi+edi*1], ah
    c.eax = R32(c.ecx + 0xCu);  // 002B1A95 mov eax, [ecx+0x0C]
    c.eax = c.eax + 1u;  // 002B1A98 inc eax
    W32(c.ecx + 0xCu, c.eax);  // 002B1A99 mov [ecx+0x0C], eax
    LoadSS(c, 0, R32(c.edx + 0x24u));  // 002B1A9C movss xmm0, dword ptr [edx+0x24]
    c.esi = c.eax;  // 002B1AA1 mov esi, eax
    c.eax = R32(c.ecx + 0x4u);  // 002B1AA3 mov eax, [ecx+0x04]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002B1AA6 movss [esp+0x0C], xmm0
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0xCu)));  // 002B1AAC mov bl, byte ptr [esp+0x0C]
    W8(c.esi + c.eax * 1, uint8_t((c.ebx & 0xFF)));  // 002B1AB0 mov byte ptr [esi+eax*1], bl
    c.ebx = R32(c.ecx + 0xCu);  // 002B1AB3 mov ebx, [ecx+0x0C]
    c.eax = R32(c.ecx + 0x4u);  // 002B1AB6 mov eax, [ecx+0x04]
    c.ebx = c.ebx + 1u;  // 002B1AB9 inc ebx
    W32(c.ecx + 0xCu, c.ebx);  // 002B1ABA mov [ecx+0x0C], ebx
    c.esi = c.ebx;  // 002B1ABD mov esi, ebx
    c.ebx = R32(c.esp + 0xCu);  // 002B1ABF mov ebx, [esp+0x0C]
    c.ebx = c.ebx >> 8u;  // 002B1AC3 shr ebx, 0x08
    W8(c.esi + c.eax * 1, uint8_t((c.ebx & 0xFF)));  // 002B1AC6 mov byte ptr [esi+eax*1], bl
    c.edi = R32(c.ecx + 0xCu);  // 002B1AC9 mov edi, [ecx+0x0C]
    c.eax = R32(c.esp + 0xCu);  // 002B1ACC mov eax, [esp+0x0C]
    c.edi = c.edi + 1u;  // 002B1AD0 inc edi
    W32(c.ecx + 0xCu, c.edi);  // 002B1AD1 mov [ecx+0x0C], edi
    c.eax = c.eax >> 16u;  // 002B1AD4 shr eax, 0x10
    c.esi = c.edi;  // 002B1AD7 mov esi, edi
    c.edi = R32(c.ecx + 0x4u);  // 002B1AD9 mov edi, [ecx+0x04]
    W8(c.esi + c.edi * 1, uint8_t((c.eax & 0xFF)));  // 002B1ADC mov byte ptr [esi+edi*1], al
    c.esi = R32(c.ecx + 0xCu);  // 002B1ADF mov esi, [ecx+0x0C]
    c.edi = R32(c.ecx + 0x4u);  // 002B1AE2 mov edi, [ecx+0x04]
    c.esi = c.esi + 1u;  // 002B1AE5 inc esi
    W32(c.ecx + 0xCu, c.esi);  // 002B1AE6 mov [ecx+0x0C], esi
    W8(c.esi + c.edi * 1, uint8_t(((c.eax >> 8) & 0xFF)));  // 002B1AE9 mov byte ptr [esi+edi*1], ah
    c.eax = R32(c.ecx + 0xCu);  // 002B1AEC mov eax, [ecx+0x0C]
    c.eax = c.eax + 1u;  // 002B1AEF inc eax
    W32(c.ecx + 0xCu, c.eax);  // 002B1AF0 mov [ecx+0x0C], eax
    LoadSS(c, 0, R32(c.edx + 0x28u));  // 002B1AF3 movss xmm0, dword ptr [edx+0x28]
    c.edx = R32(c.ecx + 0x4u);  // 002B1AF8 mov edx, [ecx+0x04]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002B1AFB movss [esp+0x0C], xmm0
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0xCu)));  // 002B1B01 mov bl, byte ptr [esp+0x0C]
    W8(c.eax + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 002B1B05 mov byte ptr [eax+edx*1], bl
    c.ebx = R32(c.ecx + 0xCu);  // 002B1B08 mov ebx, [ecx+0x0C]
    c.edx = R32(c.ecx + 0x4u);  // 002B1B0B mov edx, [ecx+0x04]
    c.ebx = c.ebx + 1u;  // 002B1B0E inc ebx
    W32(c.ecx + 0xCu, c.ebx);  // 002B1B0F mov [ecx+0x0C], ebx
    c.eax = c.ebx;  // 002B1B12 mov eax, ebx
    c.ebx = R32(c.esp + 0xCu);  // 002B1B14 mov ebx, [esp+0x0C]
    c.ebx = c.ebx >> 8u;  // 002B1B18 shr ebx, 0x08
    W8(c.eax + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 002B1B1B mov byte ptr [eax+edx*1], bl
    c.edi = R32(c.ecx + 0xCu);  // 002B1B1E mov edi, [ecx+0x0C]
    c.esi = R32(c.ecx + 0x4u);  // 002B1B21 mov esi, [ecx+0x04]
    c.edx = R32(c.esp + 0xCu);  // 002B1B24 mov edx, [esp+0x0C]
    c.edi = c.edi + 1u;  // 002B1B28 inc edi
    W32(c.ecx + 0xCu, c.edi);  // 002B1B29 mov [ecx+0x0C], edi
    c.edx = c.edx >> 16u;  // 002B1B2C shr edx, 0x10
    c.eax = c.edi;  // 002B1B2F mov eax, edi
    W8(c.eax + c.esi * 1, uint8_t((c.edx & 0xFF)));  // 002B1B31 mov byte ptr [eax+esi*1], dl
    c.esi = R32(c.ecx + 0xCu);  // 002B1B34 mov esi, [ecx+0x0C]
    c.esi = c.esi + 1u;  // 002B1B37 inc esi
    W32(c.ecx + 0xCu, c.esi);  // 002B1B38 mov [ecx+0x0C], esi
    c.eax = c.esi;  // 002B1B3B mov eax, esi
    c.esi = R32(c.ecx + 0x4u);  // 002B1B3D mov esi, [ecx+0x04]
    W8(c.eax + c.esi * 1, uint8_t(((c.edx >> 8) & 0xFF)));  // 002B1B40 mov byte ptr [eax+esi*1], dh
    c.eax = R32(c.ecx + 0xCu);  // 002B1B43 mov eax, [ecx+0x0C]
    c.edi = Pop(c);  // 002B1B46 pop edi
    c.eax = c.eax + 1u;  // 002B1B47 inc eax
    c.esi = Pop(c);  // 002B1B48 pop esi
    W32(c.ecx + 0xCu, c.eax);  // 002B1B49 mov [ecx+0x0C], eax
    c.ebx = Pop(c);  // 002B1B4C pop ebx
    c.esp = c.esp + 0x8u;  // 002B1B4D add esp, 0x08
    return Ret(c);  // 002B1B50 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002B1780) { decomp::exact::MSG_WriteDeltaUsercmd(ctx); }

// the address by value on the stack; the text in eax
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
static void NET_AdrToString(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 002AA2F0 mov eax, [esp+0x04]
    ua = c.eax; ub = 0x2u;
    Push(c, c.esi);  // 002AA2F7 push esi
    Push(c, c.edi);  // 002AA2F8 push edi
    if (ua == ub) {  // 002AA2F9 jnz 0x002AA317
        Push(c, 0x833C00u);  // 002AA2FB push 0x833C00
        c.esi = 0x40u;  // 002AA300 mov esi, 0x40
        c.edi = 0x98B388u;  // 002AA305 mov edi, 0x98B388
        CallAt(c, 0x002A9460, 0x002AA30F);  // 002AA30A call 0x002A9460
        c.esp = c.esp + 0x4u;  // 002AA30F add esp, 0x04
        c.eax = c.edi;  // 002AA312 mov eax, edi
        c.edi = Pop(c);  // 002AA314 pop edi
        c.esi = Pop(c);  // 002AA315 pop esi
        return Ret(c);  // 002AA316 ret
    }
    ua = c.eax; ub = 0x4u;
    c.eax = R32(c.esp + 0x1Eu);  // 002AA31A mov eax, [esp+0x1E]
    Push(c, c.eax);  // 002AA31E push eax
    if (ua == ub) {  // 002AA31F jnz 0x002AA35F
        CallAt(c, R32(0x92F138u), 0x002AA327);  // 002AA321 call [0x0092F138]
        c.edx = uint32_t(R8(c.esp + 0x17u));  // 002AA327 movzx edx, byte ptr [esp+0x17]
        c.ecx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002AA32C movsx ecx, ax
        c.eax = uint32_t(R8(c.esp + 0x16u));  // 002AA32F movzx eax, byte ptr [esp+0x16]
        Push(c, c.ecx);  // 002AA334 push ecx
        c.ecx = uint32_t(R8(c.esp + 0x19u));  // 002AA335 movzx ecx, byte ptr [esp+0x19]
        Push(c, c.edx);  // 002AA33A push edx
        c.edx = uint32_t(R8(c.esp + 0x1Cu));  // 002AA33B movzx edx, byte ptr [esp+0x1C]
        Push(c, c.eax);  // 002AA340 push eax
        Push(c, c.ecx);  // 002AA341 push ecx
        Push(c, c.edx);  // 002AA342 push edx
        Push(c, 0x833BF0u);  // 002AA343 push 0x833BF0
        c.esi = 0x40u;  // 002AA348 mov esi, 0x40
        c.edi = 0x98B388u;  // 002AA34D mov edi, 0x98B388
        CallAt(c, 0x002A9460, 0x002AA357);  // 002AA352 call 0x002A9460
        c.esp = c.esp + 0x1Cu;  // 002AA357 add esp, 0x1C
        c.eax = c.edi;  // 002AA35A mov eax, edi
        c.edi = Pop(c);  // 002AA35C pop edi
        c.esi = Pop(c);  // 002AA35D pop esi
        return Ret(c);  // 002AA35E ret
    }
    CallAt(c, R32(0x92F138u), 0x002AA365);  // 002AA35F call [0x0092F138]
    c.edx = uint32_t(R8(c.esp + 0x21u));  // 002AA365 movzx edx, byte ptr [esp+0x21]
    c.ecx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002AA36A movsx ecx, ax
    c.eax = uint32_t(R8(c.esp + 0x20u));  // 002AA36D movzx eax, byte ptr [esp+0x20]
    Push(c, c.ecx);  // 002AA372 push ecx
    c.ecx = uint32_t(R8(c.esp + 0x23u));  // 002AA373 movzx ecx, byte ptr [esp+0x23]
    Push(c, c.edx);  // 002AA378 push edx
    c.edx = uint32_t(R8(c.esp + 0x26u));  // 002AA379 movzx edx, byte ptr [esp+0x26]
    Push(c, c.eax);  // 002AA37E push eax
    c.eax = uint32_t(R8(c.esp + 0x29u));  // 002AA37F movzx eax, byte ptr [esp+0x29]
    Push(c, c.ecx);  // 002AA384 push ecx
    c.ecx = uint32_t(R8(c.esp + 0x2Cu));  // 002AA385 movzx ecx, byte ptr [esp+0x2C]
    Push(c, c.edx);  // 002AA38A push edx
    c.edx = uint32_t(R8(c.esp + 0x2Fu));  // 002AA38B movzx edx, byte ptr [esp+0x2F]
    Push(c, c.eax);  // 002AA390 push eax
    c.eax = uint32_t(R8(c.esp + 0x32u));  // 002AA391 movzx eax, byte ptr [esp+0x32]
    Push(c, c.ecx);  // 002AA396 push ecx
    c.ecx = uint32_t(R8(c.esp + 0x35u));  // 002AA397 movzx ecx, byte ptr [esp+0x35]
    Push(c, c.edx);  // 002AA39C push edx
    c.edx = uint32_t(R8(c.esp + 0x38u));  // 002AA39D movzx edx, byte ptr [esp+0x38]
    Push(c, c.eax);  // 002AA3A2 push eax
    Push(c, c.ecx);  // 002AA3A3 push ecx
    Push(c, c.edx);  // 002AA3A4 push edx
    Push(c, 0x833BC0u);  // 002AA3A5 push 0x833BC0
    c.esi = 0x40u;  // 002AA3AA mov esi, 0x40
    c.edi = 0x98B388u;  // 002AA3AF mov edi, 0x98B388
    CallAt(c, 0x002A9460, 0x002AA3B9);  // 002AA3B4 call 0x002A9460
    c.esp = c.esp + 0x34u;  // 002AA3B9 add esp, 0x34
    c.eax = c.edi;  // 002AA3BC mov eax, edi
    c.edi = Pop(c);  // 002AA3BE pop edi
    c.esi = Pop(c);  // 002AA3BF pop esi
    return Ret(c);  // 002AA3C0 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA2F0) { decomp::exact::NET_AdrToString(ctx); }

// ---- from qcom_small5.cpp ----
// Small memory context, stream, common, math and cvar helpers in 0x28C000-0x29FFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/qcom_small5.h, autotest.py) and in play.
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

// Com_HasBraces (00292F40): 1 when the string has both a '{' and a '}' (0x1EF5E0, strchr), else 0
void Com_HasBraces(X86Context& c) {
    Push(c, 0x7Bu);
    Push(c, c.eax);
    CallAt(c, 0x001EF5E0, 0x00292F48);
    c.esp = c.esp + 0x8u;
    if (c.eax == 0) goto loc_00292F61;
    Push(c, 0x7Du);
    Push(c, c.eax);
    CallAt(c, 0x001EF5E0, 0x00292F57);
    c.esp = c.esp + 0x8u;
    if (c.eax == 0) goto loc_00292F61;
    SetLow8(c.eax, 0x1u);
    return Ret(c);
loc_00292F61:
    SetLow8(c.eax, 0u);
    return Ret(c);
}

// MemContext_SwapSaved (00293090): the saved byte 0x95F5D1 set to al, the current byte 0x95F5D0 returned in al and
// replaced by cl (in: EAX, ECX)
void MemContext_SwapSaved(X86Context& c) {
    W8(0x95F5D1u, uint8_t((c.eax & 0xFF)));
    SetLow8(c.eax, uint32_t(R8(0x95F5D0u)));
    W8(0x95F5D0u, uint8_t((c.ecx & 0xFF)));
    return Ret(c);
}

// Com_HasDedicated (00296040): 1 when 0x95F578 is set, else 0
void Com_HasDedicated(X86Context& c) {
    c.ecx = R32(0x95F578u);
    c.eax = 0u;
    SetLow8(c.eax, (c.ecx != 0) ? 1u : 0u);
    return Ret(c);
}

// Mem_InstallHooks (002968F0): the six allocator hooks written into the table at esi and installed
// (Mem_SetAllocatorHooks) (in: ESI)
void Mem_InstallHooks(X86Context& c) {
    Push(c, c.esi);
    W32(c.esi, 0x293080u);
    W32(c.esi + 0x4u, 0x2968E0u);
    W32(c.esi + 0x8u, 0x296760u);
    W32(c.esi + 0xCu, 0x296770u);
    W32(c.esi + 0x10u, 0x296820u);
    W32(c.esi + 0x14u, 0x296780u);
    CallAt(c, 0x000938F0, 0x0029691F);
    c.esp = c.esp + 0x4u;
    c.eax = c.esi;
    return Ret(c);
}

// Rand_NextFloat (00297930): the seed at ecx advanced (times 0x10DCD plus 1) and its low 16 bits over 65536 in xmm0
// (in: ECX)
void Rand_NextFloat(X86Context& c) {
    c.eax = R32(c.ecx);
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x10DCDu));
    c.eax = c.eax + 1u;
    W32(c.ecx, c.eax);
    c.eax = c.eax & 0xFFFFu;
    c.xmm[0].f[0] = float(int32_t(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EB40u);
    return Ret(c);
}

// Com_HashEntName (00298550): the case-insensitive hash of the name at eax's first word (+6), or of no name, stored
// at esi (in: EAX, ESI)
void Com_HashEntName(X86Context& c) {
    c.eax = R32(c.eax);
    if (c.eax != 0) {
        c.edx = c.eax + 0x6u;
        CallAt(c, 0x00292FE0, 0x0029855E);
        W32(c.esi, c.eax);
        c.eax = c.esi;
        return Ret(c);
    }
    c.edx = 0u;
    CallAt(c, 0x00292FE0, 0x0029856A);
    W32(c.esi, c.eax);
    c.eax = c.esi;
    return Ret(c);
}

// Parser_Reset (002995D0): the parser (esi): +0x45C cleared, its parameter block reset (0x237B0) and +0x258 emptied
// (in: ESI)
void Parser_Reset(X86Context& c) {
    c.eax = c.esi + 0x8u;
    W32(c.esi + 0x45Cu, 0x0u);
    CallAt(c, 0x000237B0, 0x002995E2);
    W8(c.esi + 0x258u, uint8_t(0x0u));
    return Ret(c);
}

// Com_LookupNameExt (0029AE20): "name.ext" (ecx, eax) formatted into a 128-byte stack buffer and looked up in the
// string map (0x2BF80); the found word stored at esi, which is returned (ret 8) (in: ESI)
void Com_LookupNameExt(X86Context& c) {
    c.esp = c.esp - 0x84u;
    Push(c, c.eax);
    Push(c, c.ecx);
    c.edx = c.esp + 0xCu;
    Push(c, 0x8379D0u);
    Push(c, c.edx);
    W8(c.esp + 0x93u, uint8_t(0x0u));
    W8(c.esp + 0x14u, uint8_t(0x0u));
    CallAt(c, 0x001EE901, 0x0029AE44);
    c.esp = c.esp + 0x10u;
    Push(c, 0x0u);
    W8(c.esp + 0x4u, uint8_t(0x0u));
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x90u);
    c.ecx = c.esp + 0xCu;
    Push(c, c.ecx);
    c.edx = c.esp + 0xCu;
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x9Cu);
    Push(c, c.eax);
    CallAt(c, 0x0002BF80, 0x0029AE71);
    c.ecx = R32(c.esp);
    W32(c.esi, c.ecx);
    c.eax = c.esi;
    c.esp = c.esp + 0x84u;
    return Ret(c, 0x8);
}

// Parser_Reset2 (0029BDB0): as Parser_Reset (a second copy) (in: ESI)
void Parser_Reset2(X86Context& c) {
    c.eax = c.esi + 0x8u;
    W32(c.esi + 0x45Cu, 0x0u);
    CallAt(c, 0x000237B0, 0x0029BDC2);
    W8(c.esi + 0x258u, uint8_t(0x0u));
    return Ret(c);
}

}  // namespace
}  // namespace
DECOMP_FUNC(00292F40) { decomp::Com_HasBraces(ctx); }
DECOMP_FUNC(00293090) { decomp::MemContext_SwapSaved(ctx); }
namespace decomp::exact {
// Com_GetLocalizedName (002936B0): the name of entry eax (1..22) in the table 0x8D4D08, else "default" (in: EAX)
static void Com_GetLocalizedName(X86Context& c) {
    if (int32_t(c.eax) <= 0) goto loc_002936C3;  // 002936B2 jle 0x002936C3
    if (int32_t(c.eax) >= int32_t(0x17u)) goto loc_002936C3;  // 002936B7 jnl 0x002936C3
    c.eax = c.eax << 4u;  // 002936B9 shl eax, 0x04
    c.eax = R32(c.eax + 0x8D4D08u);  // 002936BC mov eax, [eax+0x8D4D08]
    return Ret(c);  // 002936C2 ret
loc_002936C3:
    c.eax = 0x831F70u;  // 002936C3 mov eax, 0x831F70
    return Ret(c);  // 002936C8 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002936B0) { decomp::exact::Com_GetLocalizedName(ctx); }
namespace decomp::exact {
// Com_ClearPending (002936D0): the word at 0x95F590 cleared when set
static void Com_ClearPending(X86Context& c) {
    c.eax = R32(0x95F590u);  // 002936D0 mov eax, [0x0095F590]
    if (c.eax != 0) {  // 002936D7 jz 0x002936E3
        W32(0x95F590u, 0x0u);  // 002936D9 mov dword ptr [0x0095F590], 0x00
    }
    return Ret(c);  // 002936E3 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002936D0) { decomp::exact::Com_ClearPending(ctx); }
namespace decomp::exact {
// Com_NextServerId (00293900): the server id 0x93FC28 raised (1 after a wrap to 0) and 0x95F510 and 0x95F4EC cleared
static void Com_NextServerId(X86Context& c) {
    W32(0x93FC28u, R32(0x93FC28u) + 1u);  // 00293900 inc [0x0093FC28]
    if (R32(0x93FC28u) == 0) {  // 00293906 jnz 0x00293912
        W32(0x93FC28u, 0x1u);  // 00293908 mov dword ptr [0x0093FC28], 0x01
    }
    c.eax = 0u;  // 00293912 xor eax, eax
    W32(0x95F510u, c.eax);  // 00293914 mov [0x0095F510], eax
    W32(0x95F4ECu, c.eax);  // 00293919 mov [0x0095F4EC], eax
    return Ret(c);  // 0029391E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293900) { decomp::exact::Com_NextServerId(ctx); }
namespace decomp::exact {
// Com_SetRedirect (002939A0): with all three set: the redirect buffer (eax), size (edx) and flush (ecx) kept and the
// buffer emptied (in: EAX, EDX, ECX)
static void Com_SetRedirect(X86Context& c) {
    if (c.eax == 0) goto loc_002939C0;  // 002939A2 jz 0x002939C0
    if (c.edx == 0) goto loc_002939C0;  // 002939A6 jz 0x002939C0
    if (c.ecx == 0) goto loc_002939C0;  // 002939AA jz 0x002939C0
    W32(0x947B00u, c.eax);  // 002939AC mov [0x00947B00], eax
    W32(0x93FCB0u, c.edx);  // 002939B1 mov [0x0093FCB0], edx
    W32(0x940354u, c.ecx);  // 002939B7 mov [0x00940354], ecx
    W8(c.eax, uint8_t(0x0u));  // 002939BD mov byte ptr [eax], 0x00
loc_002939C0:
    return Ret(c);  // 002939C0 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002939A0) { decomp::exact::Com_SetRedirect(ctx); }
namespace decomp::exact {
// Com_RandomRange (00293DE0): the next random number (seed 0x8D5A70, times 0x343FD plus 0x269EC3) scaled into
// edx..ecx (in: ECX, EDX)
static void Com_RandomRange(X86Context& c) {
    c.eax = R32(0x8D5A70u);  // 00293DE0 mov eax, [0x008D5A70]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x343FDu));  // 00293DE5 imul eax, eax, 0x343FD
    c.eax = c.eax + 0x269EC3u;  // 00293DEB add eax, 0x269EC3
    W32(0x8D5A70u, c.eax);  // 00293DF0 mov [0x008D5A70], eax
    c.eax = c.eax >> 17u;  // 00293DF5 shr eax, 0x11
    c.ecx = c.ecx - c.edx;  // 00293DF8 sub ecx, edx
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.ecx));  // 00293DFA imul eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 15u);  // 00293DFD sar eax, 0x0F
    c.eax = c.eax + c.edx;  // 00293E00 add eax, edx
    return Ret(c);  // 00293E02 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293DE0) { decomp::exact::Com_RandomRange(ctx); }
DECOMP_FUNC(00296040) { decomp::Com_HasDedicated(ctx); }
DECOMP_FUNC(002968F0) { decomp::Mem_InstallHooks(ctx); }
DECOMP_FUNC(00297930) { decomp::Rand_NextFloat(ctx); }
DECOMP_FUNC(00298550) { decomp::Com_HashEntName(ctx); }
DECOMP_FUNC(002995D0) { decomp::Parser_Reset(ctx); }
DECOMP_FUNC(0029AE20) { decomp::Com_LookupNameExt(ctx); }
DECOMP_FUNC(0029BDB0) { decomp::Parser_Reset2(ctx); }
namespace decomp::exact {
// Cvar_InfoStringInto (0029BE60): the info string (Cvar_InfoString) copied into ebx, at most esi less 1 characters,
// terminated (in: ESI, EBX)
static void Cvar_InfoStringInto(X86Context& c) {
    CallAt(c, 0x00299630, 0x0029BE65);  // 0029BE60 call 0x00299630
    c.ecx = c.esi - 0x1u;  // 0029BE65 lea ecx, [esi-0x01]
    Push(c, c.ecx);  // 0029BE68 push ecx
    Push(c, c.eax);  // 0029BE69 push eax
    Push(c, c.ebx);  // 0029BE6A push ebx
    CallAt(c, 0x001EED80, 0x0029BE70);  // 0029BE6B call 0x001EED80
    c.esp = c.esp + 0xCu;  // 0029BE70 add esp, 0x0C
    W8(c.ebx + c.esi * 1 - 0x1u, uint8_t(0x0u));  // 0029BE73 mov byte ptr [ebx+esi*1-0x01], 0x00
    return Ret(c);  // 0029BE78 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029BE60) { decomp::exact::Cvar_InfoStringInto(ctx); }
namespace decomp::exact {
// Cvar_VariableStringBuffer (0029BFA0): the named cvar's string copied into esi (edi bytes), empty when there is no
// such cvar (in: ESI, EDI)
static void Cvar_VariableStringBuffer(X86Context& c) {
    Push(c, c.eax);  // 0029BFA0 push eax
    CallAt(c, 0x00299710, 0x0029BFA6);  // 0029BFA1 call 0x00299710
    c.esp = c.esp + 0x4u;  // 0029BFA6 add esp, 0x04
    if (c.eax == 0) {  // 0029BFAB jnz 0x0029BFB0
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0029BFAD mov byte ptr [esi], al
        return Ret(c);  // 0029BFAF ret
    }
    c.edx = R32(c.eax + 0x4u);  // 0029BFB0 mov edx, [eax+0x04]
    c.ecx = c.edi - 0x1u;  // 0029BFB3 lea ecx, [edi-0x01]
    Push(c, c.ecx);  // 0029BFB6 push ecx
    Push(c, c.edx);  // 0029BFB7 push edx
    Push(c, c.esi);  // 0029BFB8 push esi
    CallAt(c, 0x001EED80, 0x0029BFBE);  // 0029BFB9 call 0x001EED80
    c.esp = c.esp + 0xCu;  // 0029BFBE add esp, 0x0C
    W8(c.esi + c.edi * 1 - 0x1u, uint8_t(0x0u));  // 0029BFC1 mov byte ptr [esi+edi*1-0x01], 0x00
    return Ret(c);  // 0029BFC6 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029BFA0) { decomp::exact::Cvar_VariableStringBuffer(ctx); }
namespace decomp::exact {
// Cvar_VariableString (0029BFD0): the named cvar's string, "" when there is none
static void Cvar_VariableString(X86Context& c) {
    Push(c, c.eax);  // 0029BFD0 push eax
    CallAt(c, 0x00299710, 0x0029BFD6);  // 0029BFD1 call 0x00299710
    c.esp = c.esp + 0x4u;  // 0029BFD6 add esp, 0x04
    if (c.eax == 0) {  // 0029BFDB jnz 0x0029BFE3
        c.eax = 0x82DFEBu;  // 0029BFDD mov eax, 0x82DFEB
        return Ret(c);  // 0029BFE2 ret
    }
    c.eax = R32(c.eax + 0x4u);  // 0029BFE3 mov eax, [eax+0x04]
    return Ret(c);  // 0029BFE6 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029BFD0) { decomp::exact::Cvar_VariableString(ctx); }
namespace decomp::exact {
// Cvar_VariableInteger (0029BFF0): the named cvar's integer (+0x20), 0 when there is none
static void Cvar_VariableInteger(X86Context& c) {
    Push(c, c.eax);  // 0029BFF0 push eax
    CallAt(c, 0x00299710, 0x0029BFF6);  // 0029BFF1 call 0x00299710
    c.esp = c.esp + 0x4u;  // 0029BFF6 add esp, 0x04
    if (c.eax == 0) {  // 0029BFFB jnz 0x0029BFFE
        return Ret(c);  // 0029BFFD ret
    }
    c.eax = R32(c.eax + 0x20u);  // 0029BFFE mov eax, [eax+0x20]
    return Ret(c);  // 0029C001 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029BFF0) { decomp::exact::Cvar_VariableInteger(ctx); }
namespace decomp::exact {
// Cvar_VariableValue (0029C010): the named cvar's value (+0x1C) in xmm0, 0.0 when there is none
static void Cvar_VariableValue(X86Context& c) {
    Push(c, c.eax);  // 0029C010 push eax
    CallAt(c, 0x00299710, 0x0029C016);  // 0029C011 call 0x00299710
    c.xmm[0] = X86Xmm{};  // 0029C016 xorps xmm0, xmm0
    c.esp = c.esp + 0x4u;  // 0029C019 add esp, 0x04
    if (c.eax != 0) {  // 0029C01E jz 0x0029C025
        LoadSS(c, 0, R32(c.eax + 0x1Cu));  // 0029C020 movss xmm0, dword ptr [eax+0x1C]
    }
    return Ret(c);  // 0029C025 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029C010) { decomp::exact::Cvar_VariableValue(ctx); }

// ---- from qcommon.cpp ----
// The common engine's small helpers: the command line's arguments, bit arrays, string compares and copies, lower
// case, the parser's white space, file names' paths and extensions, and the file and cvar name hashes; also the byte
// order setup, comma-separated tokens and the text tokenizer (COM_ParseExt), an info string's value for a key and the
// loopback packets; a vmCvar's update, a cvar set from a vmCvar's handle or to a number, a key taken out of an info
// string and the console's filter match; console and server commands added and removed, and the seta and sets commands;
// a file name added to a list.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kArgc = 0x00934248;       // cmd_argc
constexpr uint32_t kArgv = 0x0092DF90;       // cmd_argv: the arguments' pointers
constexpr uint32_t kEmptyString = 0x0082DFEB;  // ""
constexpr uint32_t kToLower = 0x001EED48;    // the C library's tolower

constexpr uint32_t kStrncpy = 0x001EED80;   // the C library's strncpy
constexpr uint32_t kComError = 0x002938F0;  // Com_Error

int32_t ToLower(int8_t c) { return int32_t(Call(kToLower, {uint32_t(int32_t(c))})); }

// the length of a string the way the game's inline strlen counts it; the low byte of ecx (0) as it leaves it
uint32_t StrLen(uint32_t s) {
    uint32_t n = 0;
    while (at<uint8_t>(s, n) != 0) n++;
    t_ctx->ecx &= ~0xFFu;
    return n;
}

// xmm0 set to a float with its other lanes cleared (a movss load)
void SetXmm0(float v) {
    X86Context& c = *t_ctx;
    for (int i = 0; i < 4; i++) c.xmm[0].u[i] = 0;
    c.xmm[0].f[0] = v;
}
}  // namespace

// Cmd_Argc: the number of arguments of the command being run
uint32_t Cmd_Argc() { return title_global<uint32_t>(kArgc); }

// Com_BitCheck: whether bit is set in an array of words (bit / 32 by an arithmetic shift); ecx the array and edx the
// word's index, as the game leaves them
uint32_t Com_BitCheck(uint32_t array, int32_t bit) {
    X86Context& c = *t_ctx;
    c.ecx = array;
    c.edx = uint32_t(bit >> 5);
    return (at<uint32_t>(array, c.edx * 4) & (1u << (uint32_t(bit) & 0x1F))) != 0 ? 1 : 0;
}

// Q_stricmpn: two strings compared without case (A-Z, signed characters) for at most n characters: 0 when they match,
// else the difference of the first two characters that differ (made lower case). ecx the last character of s2 read
// and edx the place reached in s1, as the game leaves them
int32_t Q_stricmpn(uint32_t s1, uint32_t s2, int32_t n) {
    X86Context& c = *t_ctx;
    for (;;) {
        int32_t c1 = at<int8_t>(s1, 0), c2 = at<int8_t>(s2, 0);
        s1++, s2++;
        c.ecx = uint32_t(c2);
        c.edx = s1;
        if (n-- == 0) return 0;
        if (c1 != c2) {
            if (c1 >= 0x41 && c1 <= 0x5A) c1 += 0x20;
            if (c2 >= 0x41 && c2 <= 0x5A) c2 += 0x20;
            c.ecx = uint32_t(c2);
            if (c1 != c2) return c1 - c2;
        }
        if (c1 == 0) return 0;
    }
}

// Q_stricmp: Q_stricmpn over all of both strings (99999 characters); -1 when either is missing
int32_t Q_stricmp(uint32_t s1, uint32_t s2) {
    if (s1 == 0 || s2 == 0) return -1;
    return Q_stricmpn(s1, s2, 99999);
}

// Q_strlwr: a string made lower case in place (the C library's tolower); returns it
uint32_t Q_strlwr(uint32_t s) {
    for (uint32_t p = s; at<uint8_t>(p, 0) != 0; p++) at<uint8_t>(p, 0) = uint8_t(ToLower(at<int8_t>(p, 0)));
    return s;
}

// SkipWhitespace: past the white space (characters up to 0x20, signed) at data, counting the new lines into the parse
// session (0x008d4ca0, +0x80) and setting *hasNewLines; 0 at the end of the text. ecx the last character read and edx
// the session, as the game leaves them
uint32_t SkipWhitespace(uint32_t data, uint32_t hasNewLines) {
    X86Context& c = *t_ctx;
    int32_t ch = at<int8_t>(data, 0);
    c.ecx = uint32_t(ch);
    if (ch > 0x20) return data;
    c.edx = title_global<uint32_t>(0x008D4CA0);
    while (ch <= 0x20) {
        if (ch == 0) return 0;
        if (ch == 0x0A) {
            at<uint32_t>(c.edx, 0x80) += 1;
            at<uint32_t>(hasNewLines, 0) = 1;
        }
        ch = at<int8_t>(data, 1);
        c.ecx = uint32_t(ch);
        data++;
    }
    return data;
}

// COM_SkipPath: a path's last part (after its last / or \) copied into a static buffer (0x0098b1a0) and returned;
// ecx's low byte (0) and edx as the game leaves them
uint32_t COM_SkipPath(uint32_t path) {
    X86Context& c = *t_ctx;
    constexpr uint32_t kBuffer = 0x0098B1A0;
    uint32_t last = path;
    for (uint32_t p = path; at<uint8_t>(p, 0) != 0; p++) {
        const uint8_t ch = at<uint8_t>(p, 0);
        if (ch == 0x2F || ch == 0x5C) last = p + 1;
    }
    c.edx = kBuffer - last;
    uint32_t i = 0;
    do {
        at<uint8_t>(kBuffer, i) = at<uint8_t>(last, i);
    } while (at<uint8_t>(last, i++) != 0);
    c.ecx &= ~0xFFu;
    return kBuffer;
}

// COM_GetExtension: what follows a name's last dot, "" when there is none or a / or \ comes after it; ecx's low byte
// (0) and edx (the name's end) as the game leaves them
uint32_t COM_GetExtension(uint32_t name) {
    X86Context& c = *t_ctx;
    uint32_t ext = kEmptyString;
    uint8_t ch = at<uint8_t>(name, 0);
    c.ecx = (c.ecx & ~0xFFu) | ch;
    if (ch == 0) return ext;
    for (;;) {
        if (ch == 0x2E) ext = name + 1;
        else if (ch == 0x2F || ch == 0x5C) ext = kEmptyString;
        ch = at<uint8_t>(name, 1);
        name++;
        if (ch == 0) break;
    }
    c.ecx &= ~0xFFu;
    c.edx = name;
    return ext;
}

// Q_strncpyLen: src copied into dest, at most max characters, dest ended with 0 and the count written to *length.
// Returns length, or dest when src is missing or empty; ecx the count and edx as the game leaves them
uint32_t Q_strncpyLen(uint32_t dest, uint32_t length, int32_t max, uint32_t src) {
    X86Context& c = *t_ctx;
    c.ecx = 0;
    if (src == 0 || at<uint8_t>(src, 0) == 0) {
        c.edx = length;
        at<uint8_t>(dest, 0) = 0;
        at<uint32_t>(length, 0) = 0;
        return dest;
    }
    uint32_t p = dest;
    while (int32_t(c.ecx) < max) {
        const uint8_t ch = at<uint8_t>(src, 0);
        at<uint8_t>(p, 0) = ch;
        const uint8_t next = at<uint8_t>(src, 1);
        c.edx = (c.edx & ~0xFFu) | next;
        p++, src++, c.ecx++;
        if (next == 0) break;
    }
    at<uint8_t>(p, 0) = 0;
    at<uint32_t>(length, 0) = c.ecx;
    return length;
}

// FS_HashFileName: a file name's hash for a table of size entries (a power of two): each character made lower case
// (\ as /) times 0x77 plus its place, summed up to the end or a dot, folded by two arithmetic shifts of 10
uint32_t FS_HashFileName(uint32_t name, uint32_t size) {
    X86Context& c = *t_ctx;
    uint32_t hash = 0;
    for (uint32_t i = 0; at<uint8_t>(name, i) != 0; i++) {
        int32_t letter = ToLower(at<int8_t>(name, i));
        if (letter == 0x2E) break;
        if (letter == 0x5C) letter = 0x2F;
        c.ecx = (0x77 + i) * uint32_t(letter);
        hash += c.ecx;
    }
    c.edx = size - 1;
    const int32_t h = int32_t(hash);
    return uint32_t(((h >> 10) ^ h) >> 10 ^ h) & c.edx;
}

// generateHashValue: a cvar name's hash: each character made lower case times 0x77 plus its place, summed, the low 8
// bits (an error, Com_Error 0x002938f0, for no name)
uint32_t generateHashValue(uint32_t name) {
    if (name == 0) Call(0x002938F0, {1, 0x00837B5C});
    uint32_t hash = 0;
    for (uint32_t i = 0; at<uint8_t>(name, i) != 0; i++) hash += uint32_t(ToLower(at<int8_t>(name, i))) * (0x77 + i);
    return hash & 0xFF;
}

// Q_strcat: src added to the end of dest (a buffer of size bytes) with strncpy, the buffer's last byte 0 (an error,
// Com_Error, when dest already fills it); eax, ecx and edx as strncpy leaves them
void Q_strcat(uint32_t dest, int32_t size, uint32_t src) {
    const int32_t len = int32_t(StrLen(dest));
    if (len >= size) Call(kComError, {0, 0x0083385C});  // "Q_strcat: already overflowed"
    const uint32_t left = uint32_t(size - len);
    CallScratch(kStrncpy, {}, {dest + uint32_t(len), src, left - 1});
    at<uint8_t>(dest + uint32_t(len), left - 1) = 0;
}

// COM_DefaultExtension: extension added to path (a buffer of maxSize bytes) unless its last part has a dot: path
// copied (0x7f characters) into a buffer in the game's frame, then Com_sprintf "%s%s" back into path. ecx's low byte
// and edx as the game leaves them when it adds nothing, else eax, ecx and edx as Com_sprintf leaves them
void COM_DefaultExtension(uint32_t path, uint32_t maxSize, uint32_t extension) {
    X86Context& c = *t_ctx;
    const uint32_t len = StrLen(path);
    c.edx = path + 1;
    uint32_t p = path + len - 1;
    uint8_t ch = at<uint8_t>(p, 0);
    c.ecx = (c.ecx & ~0xFFu) | ch;
    c.eax = p;
    if (ch != 0x2F) {
        for (;;) {
            if (p == path) break;
            if (ch == 0x2E) return;
            ch = at<uint8_t>(p, uint32_t(-1));
            p--;
            c.ecx = (c.ecx & ~0xFFu) | ch;
            c.eax = p;
            if (ch == 0x2F) break;
        }
    }
    const uint32_t esp0 = c.esp;
    const uint32_t buffer = esp0 - 0x80;
    c.esp = esp0 - 0x88;
    CallScratch(kStrncpy, {}, {buffer, path, 0x7F});
    c.esp = esp0 - 0x94;
    at<uint8_t>(buffer, 0x7F) = 0;
    CallScratch(0x002A9460, {{&X86Context::edi, path}, {&X86Context::esi, maxSize}, {&X86Context::ecx, extension},
                             {&X86Context::edx, buffer}},
                {0x0082D800, buffer, extension});
    c.esp = esp0;
}

// Cmd_ArgsFrom: the command's arguments from arg on, joined by spaces into a static buffer (0x00927b30) and returned;
// ecx (0) and edx (the last argument) as the game leaves them
uint32_t Cmd_ArgsFrom(int32_t arg) {
    X86Context& c = *t_ctx;
    constexpr uint32_t kBuffer = 0x00927B30;
    const int32_t last = int32_t(title_global<uint32_t>(kArgc)) - 1;
    title_global<uint8_t>(kBuffer) = 0;
    if (arg >= last + 1) return kBuffer;
    do {
        const uint32_t s = title_global<uint32_t>(kArgv + uint32_t(arg) * 4);
        c.edx = s;
        uint32_t n = 1;
        while (at<uint8_t>(s, n - 1) != 0) n++;
        uint32_t end = kBuffer;
        while (at<uint8_t>(end, 0) != 0) end++;
        for (uint32_t i = 0; i < n; i++) at<uint8_t>(end, i) = at<uint8_t>(s, i);
        c.ecx = 0;
        if (arg != last) {
            end = kBuffer;
            while (at<uint8_t>(end, 0) != 0) end++;
            at<uint16_t>(end, 0) = title_global<uint16_t>(0x0082D6E4);  // " "
        }
        arg++;
    } while (arg < int32_t(title_global<uint32_t>(kArgc)));
    return kBuffer;
}

// Com_Memset32: count words at dest set to value, eight at a time from the top, then 4, 2 and 1; returns value, ecx
// and edx as the game leaves them
uint32_t Com_Memset32(uint32_t dest, uint32_t value, uint32_t count) {
    X86Context& c = *t_ctx;
    c.edx = dest;
    uint32_t i = count & ~7u;
    if (i != 0) {
        i -= 8;
        do {
            for (uint32_t k = 0; k < 8; k++) at<uint32_t>(dest + i * 4, k * 4) = value;
            i -= 8;
        } while (int32_t(i) >= 0);
    }
    int32_t left = int32_t(count & 7);
    c.ecx = uint32_t(left);
    if (left == 0) return value;
    uint32_t p = dest + (count & ~7u) * 4;
    if (left >= 4) {
        for (uint32_t k = 0; k < 4; k++) at<uint32_t>(p, k * 4) = value;
        p += 16, left -= 4;
    }
    if (left >= 2) {
        at<uint32_t>(p, 0) = value;
        at<uint32_t>(p, 4) = value;
        p += 8, left -= 2;
    }
    if (left >= 1) at<uint32_t>(p, 0) = value;
    c.ecx = uint32_t(left);
    c.edx = p;
    return value;
}

// Com_Memset: count bytes at dest set to value's low byte: under 8 bytes by a word, half word and byte; else by
// Com_Memset32 with value spread over a word (value << 8 | value, then that | itself << 16, from the whole word
// passed), then the last 1 to 3 bytes. Returns, with ecx and edx, what the game leaves
uint32_t Com_Memset(uint32_t dest, uint32_t value, uint32_t count) {
    X86Context& c = *t_ctx;
    if (count < 8) {
        const uint32_t low = (value & 0xFFu) * 0x0101u;
        const uint32_t word = (low << 16) + low;
        int32_t left = int32_t(count);
        uint32_t p = dest;
        if (left >= 4) at<uint32_t>(p, 0) = word, p += 4, left -= 4;
        if (left >= 2) at<uint16_t>(p, 0) = uint16_t(word), p += 2, left -= 2;
        if (left != 0) at<uint8_t>(p, 0) = uint8_t(word);
        c.ecx = uint32_t(left);
        c.edx = p;
        return word;
    }
    uint32_t word = (value << 8) | value;
    word |= word << 16;
    Com_Memset32(dest, word, count >> 2);
    const uint32_t left = count & 3;
    c.ecx = left;
    if (left == 0) return count;
    const uint32_t p = dest + (count & ~3u);
    if (left >= 2) {
        at<uint16_t>(p, 0) = uint16_t(word);
        if (left != 2) at<uint8_t>(p, 2) = uint8_t(word);
    } else {
        at<uint8_t>(p, 0) = uint8_t(word);
    }
    return word;
}

// MSG_ReadLong: four bytes read from a message (its data +4, cursize +0xc, readcount +0x10), low byte first; -1 when
// that reads past cursize. ecx the four bytes (the game's stack word they were read into) and edx the old readcount
// + 3, as the game leaves them
uint32_t MSG_ReadLong(uint32_t msg) {
    X86Context& c = *t_ctx;
    const uint32_t data = at<uint32_t>(msg, 4);
    uint32_t read = at<uint32_t>(msg, 0x10);
    uint32_t value = 0;
    for (uint32_t k = 0; k < 4; k++) {
        value |= uint32_t(at<uint8_t>(data, read)) << (k * 8);
        read++;
        at<uint32_t>(msg, 0x10) = read;
    }
    c.ecx = value;
    c.edx = read - 1;
    if (int32_t(read) > int32_t(at<uint32_t>(msg, 0x0C))) return 0xFFFFFFFFu;
    return value;
}

// FS_ReturnPath: a file name's folder part (up to its last / or \) copied into path, and the number of folders in it
// written to *depth (one less when the name ends in a slash). Returns the place of the last slash; ecx and edx as the
// game leaves them
uint32_t FS_ReturnPath(uint32_t name, uint32_t path, uint32_t depth) {
    X86Context& c = *t_ctx;
    int32_t folders = 0;
    at<uint8_t>(path, 0) = 0;
    uint32_t last = 0, len = 0;
    for (; at<uint8_t>(name, len) != 0; len++) {
        const uint8_t ch = at<uint8_t>(name, len);
        if (ch == 0x2F || ch == 0x5C) last = len, folders++;
    }
    uint32_t i = 0;
    do {
        at<uint8_t>(path, i) = at<uint8_t>(name, i);
    } while (at<uint8_t>(name, i++) != 0);
    at<uint8_t>(path, last) = 0;
    c.edx &= ~0xFFu;
    if (last + 1 == len) {
        c.ecx = last + 1;
        c.edx = depth;
        folders--;
    } else {
        c.ecx = depth;
    }
    at<int32_t>(depth, 0) = folders;
    return last;
}

// FS_HandleForFile: the first free file handle (fsh, 0x120 bytes each from 0x009477a0, free when its first word is 0):
// of handles 1 and 2 for a normal file; none for the other kind (eax not 0), an error (Com_Error) and -1 when there is
// none free. ecx the handles looked at and edx their count, as the game leaves them
int32_t FS_HandleForFile(uint32_t other) {
    X86Context& c = *t_ctx;
    const int32_t first = other != 0 ? 3 : 1;
    const int32_t count = other != 0 ? 0 : 2;
    c.edx = uint32_t(count);
    int32_t i = 0;
    c.ecx = 0;
    for (; i < count; i++) {
        if (title_global<uint32_t>(0x009477A0 + uint32_t(first + i) * 0x120) == 0) {
            c.ecx = uint32_t(i);
            return i + first;
        }
    }
    c.ecx = uint32_t(i);
    Call(kComError, {1, 0x008380D4});  // "FS_HandleForFile: none free"
    return -1;
}

// FS_FilenameCompare: two file names compared without case (a-z made upper case), \ and : counting as /: 0 when they
// match, else -1. ecx the last character of s1 read and edx the place reached in s2, as the game leaves them
int32_t FS_FilenameCompare(uint32_t s1, uint32_t s2) {
    X86Context& c = *t_ctx;
    auto fold = [](int32_t ch) {
        if (ch >= 0x61 && ch <= 0x7A) ch -= 0x20;
        if (ch == 0x5C || ch == 0x3A) ch = 0x2F;
        return ch;
    };
    for (;;) {
        const int32_t c2 = fold(at<int8_t>(s2, 0)), c1 = fold(at<int8_t>(s1, 0));
        s2++, s1++;
        c.ecx = uint32_t(c1);
        c.edx = s2;
        if (c2 != c1) return -1;
        if (c2 == 0) return 0;
    }
}

// Cvar_FindVar: the cvar of a name, by its hash's chain (0x009472f8, each cvar's next in the chain at +0x28), names
// compared by Q_stricmpn without case; 0 when there is none. ecx and edx as the last call leaves them
uint32_t Cvar_FindVar(uint32_t name) {
    const uint32_t hash = CallScratch(0x00296F60, {{&X86Context::eax, name}}, {});  // generateHashValue
    for (uint32_t var = title_global<uint32_t>(0x009472F8 + hash * 4); var != 0; var = at<uint32_t>(var, 0x28)) {
        const uint32_t varName = at<uint32_t>(var, 0);
        if (name == 0 || varName == 0) continue;
        if (CallScratch(0x000441C0, {}, {name, varName, 99999}) == 0) return var;  // Q_stricmpn
    }
    return 0;
}

// Cbuf_InsertText: text put in front of the command buffer (data 0x00935328, maxsize 0x0093532c, cursize
// 0x00935330), followed by a new line; nothing when it does not fit. Returns, with ecx and edx, what the game leaves
uint32_t Cbuf_InsertText(uint32_t text) {
    X86Context& c = *t_ctx;
    const uint32_t len = StrLen(text);
    c.edx = text + 1;
    c.ecx = title_global<uint32_t>(0x0093532C);
    const uint32_t size = title_global<uint32_t>(0x00935330);
    const uint32_t total = size + len + 1;
    if (int32_t(total) > int32_t(c.ecx)) return size;
    const uint32_t data = title_global<uint32_t>(0x00935328);
    int32_t i = int32_t(size) - 1;
    if (i >= 0) {
        uint8_t ch;
        do {
            i--;
            ch = at<uint8_t>(data + uint32_t(i), 1);
            at<uint8_t>(data + len + 1 + uint32_t(i), 1) = ch;
        } while (i >= 0);
    }
    for (uint32_t k = 0; k < len; k++) at<uint8_t>(data, k) = at<uint8_t>(text, k);
    at<uint8_t>(data, len) = 0x0A;
    title_global<uint32_t>(0x00935330) = total;
    c.ecx = 0;
    c.edx = data;
    return len;
}

// Cvar_Set: Cvar_Set2 (0x0029c030) forced
uint32_t Cvar_Set(uint32_t name, uint32_t value) { return Call(0x0029C030, {name, value, 1}); }

// Cmd_ArgsBuffer: the command's arguments from the first on (Cmd_ArgsFrom) copied into buffer, at most size - 1
// characters and a 0; eax, ecx and edx as strncpy leaves them
void Cmd_ArgsBuffer(uint32_t buffer, uint32_t size) {
    const uint32_t args = Cmd_ArgsFrom(1);
    CallScratch(kStrncpy, {}, {buffer, args, size - 1});
    at<uint8_t>(buffer, size - 1) = 0;
}

// FS_FreeFile: a file's buffer from FS_ReadFile given back (Z_Free) and the count of loaded files (0x00940a0c) taken
// down; an error (Com_Error) for a null buffer
void FS_FreeFile(uint32_t buffer) {
    if (buffer == 0) Call(kComError, {0, 0x00837F10});  // "FS_FreeFile( NULL )"
    title_global<uint32_t>(0x00940A0C) -= 1;
    CallScratch(0x000428D0, {}, {buffer});
}

// MSG_ReadFloat: the next 4 bytes of a message as a float in xmm0, or -1 (0x0083eb34) when that reads past its size;
// ecx the 4 bytes (popped from the slot they were gathered in) and edx the last one's place, as the game leaves them
void MSG_ReadFloat(uint32_t msg) {
    X86Context& c = *t_ctx;
    const uint32_t data = at<uint32_t>(msg, 4);
    const uint32_t read = at<uint32_t>(msg, 0x10);
    uint32_t bits = 0;
    for (uint32_t i = 0; i < 4; i++) {
        bits |= uint32_t(at<uint8_t>(data, read + i)) << (i * 8);
        at<uint32_t>(msg, 0x10) = read + i + 1;
    }
    c.ecx = bits;  // popped from the slot the bytes were gathered in
    c.edx = read + 3;
    SetXmm0(int32_t(read + 4) > int32_t(at<uint32_t>(msg, 0x0C)) ? g(0x0083EB34) : std::bit_cast<float>(bits));
}

// MSG_ReadString: the message's next string copied into a static buffer (0x0098b4c8) and returned, the read count
// moved past it; an empty string (nothing read) when it is 0x100 characters or more or reaches the message's size.
// ecx and edx as the game leaves them
uint32_t MSG_ReadString(uint32_t msg) {
    X86Context& c = *t_ctx;
    constexpr uint32_t kBuffer = 0x0098B4C8;
    const uint32_t s = at<uint32_t>(msg, 4) + at<uint32_t>(msg, 0x10);
    uint32_t len = 0;
    while (at<uint8_t>(s, len) != 0) len++;
    if (int32_t(len) >= 0x100 || int32_t(at<uint32_t>(msg, 0x10) + len) >= int32_t(at<uint32_t>(msg, 0x0C))) {
        c.ecx = s;
        c.edx &= ~0xFFu;
        title_global<uint8_t>(kBuffer) = 0;
        return kBuffer;
    }
    uint32_t i = 0;
    do {
        at<uint8_t>(kBuffer, i) = at<uint8_t>(s, i);
    } while (at<uint8_t>(s, i++) != 0);
    uint32_t copied = 0;
    while (at<uint8_t>(kBuffer, copied) != 0) copied++;
    c.ecx = at<uint32_t>(msg, 0x10) + copied + 1;
    at<uint32_t>(msg, 0x10) = c.ecx;
    c.edx = kBuffer + 1;
    return kBuffer;
}

// Cvar_InfoString: the cvars (list at 0x0093fcec, linked through +0x24) with any of bit in their flags (+0x10) put
// into an info string (Info_SetValueForKey 0x002aff40: the buffer on the stack, the name +0 in ecx, the value +4 in
// eax), a static buffer at 0x0093f818 emptied first and returned
uint32_t Cvar_InfoString(uint32_t bit) {
    constexpr uint32_t kInfo = 0x0093F818;
    title_global<uint8_t>(kInfo) = 0;
    for (uint32_t var = title_global<uint32_t>(0x0093FCEC); var; var = at<uint32_t>(var, 0x24)) {
        if (at<uint32_t>(var, 0x10) & bit)
            CallRegs(0x002AFF40, {{&X86Context::eax, at<uint32_t>(var, 4)}, {&X86Context::ecx, at<uint32_t>(var, 0)}},
                     {kInfo});
    }
    return kInfo;
}

// Cvar_InfoString_Big: the same into the big info string at 0x0093fd78 (Info_SetValueForKey_Big 0x002afdb0: the
// name in eax, the buffer and the value on the stack)
uint32_t Cvar_InfoString_Big(uint32_t bit) {
    constexpr uint32_t kInfo = 0x0093FD78;
    title_global<uint8_t>(kInfo) = 0;
    for (uint32_t var = title_global<uint32_t>(0x0093FCEC); var; var = at<uint32_t>(var, 0x24)) {
        if (at<uint32_t>(var, 0x10) & bit) CallEax(0x002AFDB0, at<uint32_t>(var, 0), {kInfo, at<uint32_t>(var, 4)});
    }
    return kInfo;
}


// Com_ParseCommaToken: the next comma-separated token of *data_p into the parser's token (0x008d4ca0's buffer, at
// most 0x7f characters): carriage returns dropped, double-quoted parts copied without their quotes ("" for one quote),
// the token ending at a comma (passed over) or a line break (left in place); with no line breaks allowed (edx 0) a
// line break at the start gives an empty token. The parse's last and current places (0x0092efec, 0x009355d4) kept;
// *data_p is 0 at the end of the text. Returns the token; ecx its length and edx as the game leaves them
uint32_t Com_ParseCommaToken(X86Context& ctx, uint32_t data_p, uint32_t allow_breaks, uint32_t esp0) {
    const uint32_t token = title_global<uint32_t>(0x008D4CA0);
    auto setdl = [&](uint8_t c) { ctx.edx = (ctx.edx & ~0xFFu) | c; };
    uint32_t n = 0;
    at<uint32_t>(esp0, -4) = ctx.esi;
    uint32_t p = at<uint32_t>(data_p, 0);
    at<uint8_t>(token, 0) = 0;
    ctx.ecx = 0;
    if (allow_breaks == 0) {
        const uint8_t c = at<uint8_t>(p, 0);
        setdl(c);
        if (c == 0x0D || c == 0x0A) return token;
    } else {
        for (;;) {
            const uint8_t c = at<uint8_t>(p, 0);
            setdl(c);
            if (c != 0x0D && c != 0x0A) break;
            p++;
        }
    }
    ctx.edx = title_global<uint32_t>(0x009355D4);
    title_global<uint32_t>(0x0092EFEC) = ctx.edx;
    uint8_t c = at<uint8_t>(p, 0);
    setdl(c);
    at<uint32_t>(esp0, -8) = ctx.ebx;
    title_global<uint32_t>(0x009355D4) = p;
    auto put = [&](uint8_t ch) {
        if (int32_t(n) < 0x7F) at<uint8_t>(token, n++) = ch;
    };
    while (c != 0) {
        if (c == 0x2C || c == 0x0A) {
            if (c != 0x0A) p++;
            at<uint32_t>(data_p, 0) = p;
            at<uint8_t>(token, n) = 0;
            ctx.ecx = n;
            return token;
        }
        if (c != 0x0D) {
            if (c == 0x22) {
                // a quoted part: to its closing quote, "" giving one quote
                p++;
                for (;;) {
                    c = at<uint8_t>(p, 0);
                    setdl(c);
                    if (c == 0x22) {
                        if (at<uint8_t>(p, 1) != 0x22) break;
                        put(0x22);
                        p += 2;
                        continue;
                    }
                    put(c);
                    p++;
                }
            } else {
                put(c);
            }
        }
        c = at<uint8_t>(p, 1);
        setdl(c);
        p++;
    }
    at<uint32_t>(data_p, 0) = 0;
    at<uint8_t>(token, n) = 0;
    ctx.ecx = n;
    return token;
}

// COM_ParseExt: the next token of the text at *data_p into the parse session's token (0x008d4ca0: the token's 0x80
// bytes, the line count at +0x80), at most 0x7f characters. White space and // and /* */ comments are passed over,
// counting their new lines; with line breaks not allowed, a new line before the token gives an empty token. A token is
// a double-quoted string (\" for a quote; the new lines in it counted), with +0x88 set anything up to white space, a
// number (digits and points, an exponent; with +0x90 set a leading minus), a name (letters, digits, _ / \ : and .), or
// else the first of the punctuation table's strings (0x008d3aa0) the text starts with, or else one character.
// With +0x8c set the token is a comma-separated one (Com_ParseCommaToken). The line count and the text are kept at
// +0x94 and +0x98, the parse's last and current places at 0x0092efec and 0x009355d4; *data_p is 0 at the end of the
// text. A null data_p is an error (Com_Error, ERR_FATAL). Returns the token; ecx hasNewLines and edx as the game leaves
// them. esp0 is the game's esp at the call (hasNewLines lives in its frame, below it)
uint32_t COM_ParseExt(X86Context& ctx, uint32_t data_p, uint32_t allowLineBreaks, uint32_t esp0) {
    constexpr uint32_t kTokenPtr = 0x008D4CA0, kPunctuation = 0x008D3AA0;
    auto setdl = [&](uint8_t c) { ctx.edx = (ctx.edx & ~0xFFu) | c; };
    const uint32_t hasNewLines = esp0 - 4;
    at<uint32_t>(hasNewLines, 0) = 0;
    if (data_p == 0) {
        ctx.esp = esp0 - 0x10;
        CallScratch(kComError, {}, {0, 0x0083387C});
        ctx.esp = esp0;
    }
    uint32_t data = at<uint32_t>(data_p, 0);
    const uint32_t token = title_global<uint32_t>(kTokenPtr);
    auto done = [&](uint32_t result) {
        ctx.ecx = at<uint32_t>(hasNewLines, 0);
        return result;
    };
    at<uint8_t>(token, 0) = 0;
    if (data == 0) {
        at<uint32_t>(data_p, 0) = 0;
        return done(token);
    }
    at<uint32_t>(token, 0x94) = at<uint32_t>(token, 0x80);
    at<uint32_t>(token, 0x98) = data;
    if (at<uint32_t>(token, 0x8C) != 0) {
        at<uint32_t>(esp0, -0x14) = 0x002B02B0;  // the call's return address
        ctx.edx = allowLineBreaks;
        return done(Com_ParseCommaToken(ctx, data_p, allowLineBreaks, esp0 - 0x14));
    }

    // white space and comments
    uint8_t c;
    for (;;) {
        at<uint32_t>(esp0, -0x18) = 0x002B02BF;  // the call's return address
        data = SkipWhitespace(data, hasNewLines);
        if (data == 0) {
            at<uint32_t>(data_p, 0) = 0;
            return done(token);
        }
        if (at<uint32_t>(hasNewLines, 0) != 0 && allowLineBreaks == 0) {
            at<uint32_t>(data_p, 0) = data;
            return done(token);
        }
        c = at<uint8_t>(data, 0);
        if (c != '/') break;
        const uint8_t next = at<uint8_t>(data, 1);
        setdl(next);
        if (next == '/') {
            while (c != '\n') {
                c = at<uint8_t>(data, 1);
                data++;
                if (c == 0) break;
            }
        } else if (next == '*') {
            for (;;) {
                if (c == '*' && at<uint8_t>(data, 1) == '/') {
                    if (at<uint8_t>(data, 0) != 0) data += 2;
                    break;
                }
                if (c == '\n') at<uint32_t>(token, 0x80) += 1;
                c = at<uint8_t>(data, 1);
                data++;
                if (c == 0) break;
            }
        } else {
            break;
        }
    }

    ctx.edx = title_global<uint32_t>(0x009355D4);
    title_global<uint32_t>(0x0092EFEC) = ctx.edx;
    title_global<uint32_t>(0x009355D4) = data;
    int32_t len = 0;
    auto put = [&](uint8_t ch) {
        if (len < 0x7F) at<uint8_t>(token, uint32_t(len++)) = ch;
    };
    auto next = [&] {
        c = at<uint8_t>(data, 1);
        data++;
    };
    auto digit = [](uint8_t ch) { return int8_t(ch) >= '0' && int8_t(ch) <= '9'; };
    auto end = [&] {
        if (len == 0x80) len = 0;
        at<uint8_t>(token, uint32_t(len)) = 0;
        at<uint32_t>(data_p, 0) = data;
        return done(token);
    };

    // a quoted string
    if (c == '"') {
        data++;
        for (;;) {
            c = at<uint8_t>(data, 0);
            data++;
            if (c == '\\' && at<uint8_t>(data, 0) == '"') {
                c = '"';
                data++;
            } else {
                if (c != '\\' && (c == '"' || c == 0)) {
                    at<uint8_t>(token, uint32_t(len)) = 0;
                    at<uint32_t>(data_p, 0) = data;
                    return done(token);
                }
                if (at<uint8_t>(data, 0) == '\n') at<uint32_t>(token, 0x80) += 1;
            }
            put(c);
        }
    }

    // anything up to white space
    ctx.edx = at<uint32_t>(token, 0x88);
    if (ctx.edx != 0) {
        do {
            put(c);
            next();
        } while (int8_t(c) > 0x20);
        return end();
    }

    bool number = digit(c);
    if (!number) {
        ctx.edx = at<uint32_t>(token, 0x90);
        bool punct;
        if (ctx.edx != 0 && c == '-') {
            setdl(at<uint8_t>(data, 1));
            number = digit(at<uint8_t>(data, 1));
            punct = !number;
        } else if (c == '.') {
            setdl(at<uint8_t>(data, 1));
            number = digit(at<uint8_t>(data, 1));
            punct = !number;
        } else {
            const int8_t s = int8_t(c);
            const bool name = (s >= 'a' && s <= 'z') || (s >= 'A' && s <= 'Z') || c == '_' || c == '/' || c == '\\';
            punct = !name;
            if (name) {
                // a name
                for (;;) {
                    put(c);
                    next();
                    const int8_t n = int8_t(c);
                    if ((n >= 'a' && n <= 'z') || (n >= 'A' && n <= 'Z') || c == '_' || digit(c) || c == '/' || c == '\\' ||
                        c == ':' || c == '.')
                        continue;
                    break;
                }
                return end();
            }
        }
        if (punct) {
            // the first punctuation string the text starts with
            for (uint32_t entry = kPunctuation; at<uint32_t>(entry, 0) != 0; entry += 4) {
                const uint32_t p = at<uint32_t>(entry, 0);
                int32_t plen = 0;
                while (at<uint8_t>(p, uint32_t(plen)) != 0) plen++;
                setdl(0);
                int32_t i = 0;
                if (plen > 0) {
                    do {
                        const uint8_t d = at<uint8_t>(data, uint32_t(i));
                        setdl(d);
                        if (d != at<uint8_t>(p, uint32_t(i))) break;
                        i++;
                    } while (i < plen);
                }
                if (i == plen) {
                    for (int32_t k = 0; k < plen; k++) at<uint8_t>(token, uint32_t(k)) = at<uint8_t>(p, uint32_t(k));
                    ctx.edx = uint32_t(plen);
                    at<uint8_t>(token, uint32_t(plen)) = 0;
                    at<uint32_t>(data_p, 0) = data + uint32_t(plen);
                    return done(token);
                }
            }
            // one character
            at<uint8_t>(token, 0) = at<uint8_t>(data, 0);
            at<uint8_t>(token, 1) = 0;
            at<uint32_t>(data_p, 0) = data + 1;
            return done(token);
        }
    }

    // a number
    do {
        put(c);
        next();
    } while (digit(c) || c == '.');
    if (c == 'e' || c == 'E') {
        put(c);
        next();
        if (c == '-' || c == '+') {
            put(c);
            next();
        }
        do {
            put(c);
            next();
        } while (digit(c));
    }
    return end();
}

// Info_ValueForKey: the value of key in an info string ("\\key\\value\\key\\value", keys compared by the
// game's Q_stricmpn) copied into the next of two static buffers (0x00927320, 0x400 bytes each, the one in use at
// 0x0098ad28), or "" when there is no such key; a string of 0x400 bytes or more is an error (Com_Error, ERR_DROP).
// The key is copied into its 0x2000-byte frame below the stack probe; ecx and edx as the game leaves them
uint32_t Info_ValueForKey(X86Context& ctx, uint32_t s, uint32_t key, uint32_t esp0) {
    constexpr uint32_t kEmpty = 0x0082DFEB, kValues = 0x00927320, kValueIndex = 0x0098AD28;
    // the stack probe (_chkstk of 0x2000 bytes): its saved ecx and return address, as it leaves them
    at<uint32_t>(esp0, -4) = 0x002B8F5A;
    at<uint32_t>(esp0, -8) = ctx.ecx;
    at<uint32_t>(esp0, -0x2004) = ctx.esi;
    const uint32_t frame = esp0 - 0x2004;  // esp after its push of esi
    const uint32_t keybuf = frame + 4;
    ctx.eax = 0x002B8F5A;
    if (s == 0 || key == 0) return kEmpty;
    uint32_t len = 0;
    while (at<uint8_t>(s, len) != 0) len++;
    ctx.edx = s + 1;
    if (len >= 0x400) {
        const uint32_t esp = ctx.esp;
        ctx.esp = frame;
        CallScratch(0x002938F0, {{&X86Context::esi, s}}, {1, 0x00833808});
        ctx.esp = esp;
    }
    uint32_t index = title_global<uint32_t>(kValueIndex) ^ 1;
    title_global<uint32_t>(kValueIndex) = index;
    uint32_t p = s;
    if (at<uint8_t>(p, 0) == 0x5C) p++;
    for (;;) {
        uint8_t c = at<uint8_t>(p, 0);
        ctx.edx = keybuf;
        while (c != 0x5C) {
            if (c == 0) {
                ctx.ecx = index;
                return kEmpty;
            }
            at<uint8_t>(ctx.edx, 0) = c;
            ctx.edx++;
            c = at<uint8_t>(p, 1);
            p++;
        }
        c = at<uint8_t>(p, 1);
        p++;
        uint32_t out = (index << 10) + kValues;
        at<uint8_t>(ctx.edx, 0) = 0;
        while (c != 0x5C && c != 0) {
            at<uint8_t>(out, 0) = c;
            c = at<uint8_t>(p, 1);
            out++;
            p++;
        }
        at<uint8_t>(out, 0) = 0;
        const uint32_t esp = ctx.esp;
        ctx.esp = frame;
        const uint32_t differ = CallScratch(0x000441C0, {{&X86Context::esi, p}}, {key, keybuf, 0x1869F});
        ctx.esp = esp;
        kernel::W32(frame - 0x10, 0x002B8FF6);
        if (differ == 0) return (title_global<uint32_t>(kValueIndex) << 10) + kValues;
        if (at<uint8_t>(p, 0) == 0) return kEmpty;
        index = title_global<uint32_t>(kValueIndex);
        p++;
    }
}

// Cvar_Update: a vmCvar (its handle +0, modification count +4, value text +0x10, the float and int values +8 and +0xc)
// brought up to date from its cvar (the 44-byte records at 0x00940a10): nothing when the count matches or the cvar
// has no string; an error for a handle past 0x009476f8 and for a value of more than 127 characters (Com_Error
// 0x002938f0), then the value copied (Q_strncpyz 0x001eed80, 127 at most, the last byte cleared) with the cvar's
// float and int values. eax, ecx and edx as the game leaves them
void Cvar_Update(X86Context& c, uint32_t vm) {
    c.eax = at<uint32_t>(vm, 0);
    if (c.eax >= title_global<uint32_t>(0x009476F8)) CallScratch(0x002938F0, {}, {1, 0x00837AD8});
    c.ecx = at<uint32_t>(vm, 4);
    const uint32_t cv = at<uint32_t>(vm, 0) * 0x2C + 0x00940A10;
    c.eax = at<uint32_t>(cv, 0x18);
    if (c.eax == c.ecx) return;
    c.ecx = at<uint32_t>(cv, 4);
    if (c.ecx == 0) return;
    at<uint32_t>(vm, 4) = c.eax;
    c.ecx = at<uint32_t>(cv, 4);
    uint32_t len = 0;
    while (at<uint8_t>(c.ecx, len) != 0) len++;
    if (len + 1 > 0x80) CallScratch(0x002938F0, {}, {1, 0x00837A98, c.ecx, len, 0x80});
    CallScratch(0x001EED80, {}, {vm + 0x10, at<uint32_t>(cv, 4), 0x7F});
    at<uint8_t>(vm, 0x8F) = 0;
    c.edx = at<uint32_t>(cv, 0x1C);
    at<uint32_t>(vm, 8) = c.edx;
    c.eax = at<uint32_t>(cv, 0x20);
    at<uint32_t>(vm, 0xC) = c.eax;
}

// Cvar_SetValue: a cvar set (Cvar_Set2 0x0029c030, forced) to a number's text: "%i" (0x0082ded4) of its truncation
// when that is the same number, else "%f" (0x008325b4) of it as a double, through Com_sprintf into a 32-byte frame
// buffer; xmm0 the value and xmm1 its truncation, as the game leaves them for the calls
void Cvar_SetValue(X86Context& c, uint32_t name, float value) {
    GuestArray<uint32_t, 8> buf({});
    const int32_t i = sse_cvtt(value);
    for (int k = 0; k < 4; k++) c.xmm[0].u[k] = 0;
    c.xmm[0].f[0] = value;
    c.xmm[1].f[0] = float(i);
    if (float(i) == value) {
        CallScratch(0x002A9460,
                    {{&X86Context::edi, buf.addr()}, {&X86Context::esi, 0x20}, {&X86Context::ecx, uint32_t(i)}},
                    {0x0082DED4, uint32_t(i)});
    } else {
        const uint64_t d = std::bit_cast<uint64_t>(double(value));
        CallScratch(0x002A9460,
                    {{&X86Context::edi, buf.addr()}, {&X86Context::esi, 0x20}, {&X86Context::ecx, uint32_t(i)}},
                    {0x008325B4, uint32_t(d), uint32_t(d >> 32)});
    }
    CallScratch(0x0029C030, {}, {name, buf.addr(), 1});
}

// Info_RemoveKey and Info_RemoveKey_Big: the key and its value taken out of an info string ("\key\value..."; the rest
// moved down over them): an error (Com_Error, the format err) for a string of 1024 or more characters; nothing for a
// key holding a backslash, or a key not found. The keys are compared as the game's inline strcmp does
void Info_RemoveKey(uint32_t s, uint32_t key, uint32_t err) {
    if (StrLen(s) >= 0x400) CallScratch(0x002938F0, {}, {1, err});
    if (CallScratch(0x001EF5E0, {}, {key, 0x5C}) != 0) return;
    std::string pkey;
    for (;;) {
        const uint32_t start = s;
        if (at<uint8_t>(s, 0) == '\\') s++;
        pkey.clear();
        for (uint8_t ch = at<uint8_t>(s, 0); ch != '\\'; ch = at<uint8_t>(++s, 0)) {
            if (ch == 0) return;
            pkey += char(ch);
        }
        s++;
        while (at<uint8_t>(s, 0) != '\\' && at<uint8_t>(s, 0) != 0) s++;
        uint32_t i = 0;
        while (at<uint8_t>(key, i) == uint8_t(pkey.c_str()[i]) && at<uint8_t>(key, i) != 0) i++;
        if (at<uint8_t>(key, i) == uint8_t(pkey.c_str()[i])) {
            uint8_t ch;
            uint32_t d = start;
            do {
                ch = at<uint8_t>(s++, 0);
                at<uint8_t>(d++, 0) = ch;
            } while (ch != 0);
            return;
        }
        if (at<uint8_t>(s, 0) == 0) return;
    }
}
namespace {

constexpr uint32_t kCmdFunctions = 0x00929B04;      // cmd_functions: the commands' list (next +0, name +4, function +8)
constexpr uint32_t kServerCommands = 0x009284E4;    // the server commands' list, the same records
constexpr uint32_t kZMalloc = 0x00042C10;
constexpr uint32_t kZFree = 0x000428D0;
constexpr uint32_t kServerCmdStub = 0x002AAAE0;     // the function a server command's console entry runs
constexpr uint32_t kCvarSetF = 0x0029E3D0;          // Cvar_Set_f
constexpr uint32_t kCvarFindVarDecomp = 0x00299710; // Cvar_FindVar(name)

// the game's inline strcmp, for equality only: 0 when equal, else -1 or 1 (the sbb pair)
uint32_t StrCmp(uint32_t a, uint32_t b) {
    for (;; a++, b++) {
        const uint8_t x = at<uint8_t>(a, 0), y = at<uint8_t>(b, 0);
        if (x != y) return x < y ? 0xFFFFFFFFu : 1u;
        if (x == 0) return 0;
    }
}

// a copy of a string in memory from the zone heaps (cleared first), CopyString_qcommon's code as the game inlines it
uint32_t CopyString_qcommon(uint32_t s) {
    const uint32_t size = StrLen(s) + 1;
    const uint32_t copy = CallScratch(kZMalloc, {}, {size});
    Com_Memset(copy, 0, size);
    for (uint32_t i = 0;; i++) {
        const uint8_t b = at<uint8_t>(s, i);
        at<uint8_t>(copy, i) = b;
        if (b == 0) break;
    }
    t_ctx->ecx = copy - s;
    return copy;
}

// a command record added at the head of a list (12 bytes, cleared) with a copy of its name and its function; unless
// a command of that name is in the list already (0 back then, else the function)
uint32_t Cmd_AddToList(uint32_t list, uint32_t name, uint32_t function) {
    for (uint32_t cmd = title_global<uint32_t>(list); cmd != 0; cmd = at<uint32_t>(cmd, 0)) {
        if (StrCmp(name, at<uint32_t>(cmd, 4)) == 0) return 0;
    }
    const uint32_t cmd = CallScratch(kZMalloc, {}, {12});
    Com_Memset(cmd, 0, 12);
    const uint32_t copy = CopyString_qcommon(name);
    at<uint32_t>(cmd, 4) = copy;
    at<uint32_t>(cmd, 8) = function;
    at<uint32_t>(cmd, 0) = title_global<uint32_t>(list);
    title_global<uint32_t>(list) = cmd;
    return function;
}

// Cmd_AddCommand: a console command added to cmd_functions
uint32_t Cmd_AddCommand(uint32_t name, uint32_t function) { return Cmd_AddToList(kCmdFunctions, name, function); }

// Cmd_AddServerCommand: a server command: a console command of that name (which forwards it) and the server's own
uint32_t Cmd_AddServerCommand(uint32_t name, uint32_t function) {
    Cmd_AddCommand(name, kServerCmdStub);
    return Cmd_AddToList(kServerCommands, name, function);
}

// Cvar_SetA_f and Cvar_SetS_f: "seta/sets <name> <value>": Cvar_Set_f, then the cvar given a flag (archive 1, server
// info 4)
void Cvar_SetFlagged_f(uint32_t flag) {
    if (title_global<uint32_t>(kArgc) != 3) return;
    CallScratch(kCvarSetF, {}, {});
    t_ctx->eax = title_global<uint32_t>(kArgc) > 1 ? title_global<uint32_t>(kArgv + 4) : kEmptyString;
    t_ctx->eax = CallScratch(kCvarFindVarDecomp, {}, {t_ctx->eax});
    if (t_ctx->eax != 0) at<uint32_t>(t_ctx->eax, 0x10) |= flag;
}
}  // namespace

// FS_AddFileToList: a file name (esi) added to a list of up to 0xfff names unless one already matches it (Q_stricmpn
// 0x441c0, 99999 characters): a zeroed copy made with Z_Malloc (0x42c10) and memset (0x2971a0), the count plus one
// returned; the count as it was when full or found. ecx and edx as the game leaves them
uint32_t FS_AddFileToList(uint32_t name, uint32_t list, uint32_t count, uint32_t entry) {
    X86Context& c = *t_ctx;
    if (count == 0xFFF) return count;
    const uint32_t esp = c.esp;
    c.esp = entry - 8;
    for (int32_t i = 0; i < int32_t(count); i++) {
        const uint32_t other = at<uint32_t>(list, uint32_t(i) * 4);
        if (!name || !other) continue;
        if (!CallScratch(0x000441C0, {}, {name, other, 0x1869F})) {
            c.esp = esp;
            return count;
        }
    }
    uint32_t len = 0;
    while (at<uint8_t>(name, len)) len++;
    c.ecx &= ~0xFFu;  // the inline strlen's last byte
    c.edx = name + 1;
    c.esp = entry - 0xC;
    const uint32_t copy = CallScratch(0x00042C10, {}, {len + 1});
    c.esp = entry - 0x10;
    CallScratch(0x002971A0, {{&X86Context::ebx, copy}}, {copy, 0, len + 1});
    c.esp = esp;
    for (uint32_t i = 0; i <= len; i++) at<uint8_t>(copy, i) = at<uint8_t>(name, i);
    at<uint32_t>(list, count * 4) = copy;
    c.ecx = list;
    return count + 1;
}
}  // namespace

// the name and the function on the stack
DECOMP_FUNC(002BA5C0) {
    ctx.eax = decomp::Cmd_AddCommand(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the name and the function on the stack
DECOMP_FUNC(002BA680) {
    ctx.eax = decomp::Cmd_AddServerCommand(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the name on the stack
namespace decomp::exact {
static void Cmd_RemoveCommand(X86Context& c) {
    uint32_t ub = 0;
    uint32_t ua = 0;
    Push(c, c.ebp);  // 002B1DC0 push ebp
    Push(c, c.edi);  // 002B1DC1 push edi
    c.edi = R32(0x929B04u);  // 002B1DC2 mov edi, [0x00929B04]
    ua = c.edi;
    c.ebp = 0x929B04u;  // 002B1DCA mov ebp, 0x929B04
    if (ua == 0) goto loc_002B1E3A;  // 002B1DCF jz 0x002B1E3A
    c.edx = R32(c.esp + 0xCu);  // 002B1DD1 mov edx, [esp+0x0C]
    Push(c, c.ebx);  // 002B1DD5 push ebx
    Push(c, c.esi);  // 002B1DD6 push esi
loc_002B1DD7:
    c.esi = R32(c.edi + 0x4u);  // 002B1DD7 mov esi, [edi+0x04]
    c.eax = c.edx;  // 002B1DDA mov eax, edx
    c.esp = c.esp;  // 002B1DDC lea esp, [esp]
loc_002B1DE0:
    SetLow8(c.ebx, uint32_t(R8(c.eax)));  // 002B1DE0 mov bl, byte ptr [eax]
    SetLow8(c.ecx, (c.ebx & 0xFF));  // 002B1DE2 mov cl, bl
    ub = uint32_t(R8(c.esi));
    if ((c.ebx & 0xFF) != ub) goto loc_002B1E04;  // 002B1DE6 jnz 0x002B1E04
    if ((c.ecx & 0xFF) != 0) {  // 002B1DEA jz 0x002B1E00
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x1u)));  // 002B1DEC mov bl, byte ptr [eax+0x01]
        SetLow8(c.ecx, (c.ebx & 0xFF));  // 002B1DEF mov cl, bl
        ub = uint32_t(R8(c.esi + 0x1u));
        if ((c.ebx & 0xFF) != ub) goto loc_002B1E04;  // 002B1DF4 jnz 0x002B1E04
        c.eax = c.eax + 0x2u;  // 002B1DF6 add eax, 0x02
        c.esi = c.esi + 0x2u;  // 002B1DF9 add esi, 0x02
        if ((c.ecx & 0xFF) != 0) goto loc_002B1DE0;  // 002B1DFE jnz 0x002B1DE0
    }
    c.eax = 0u;  // 002B1E00 xor eax, eax
    goto loc_002B1E09;  // 002B1E02 jmp 0x002B1E09
loc_002B1E04:
    c.eax = (c.ebx & 0xFF) < ub ? 0xFFFFFFFFu : 1u;  // sbb eax, eax; sbb eax, 0xFFFFFFFF
loc_002B1E09:
    if (c.eax != 0) {  // 002B1E0B jz 0x002B1E1A
        c.ebp = c.edi;  // 002B1E0D mov ebp, edi
        c.edi = R32(c.edi);  // 002B1E0F mov edi, [edi]
        if (c.edi != 0) goto loc_002B1DD7;  // 002B1E13 jnz 0x002B1DD7
        c.esi = Pop(c);  // 002B1E15 pop esi
        c.ebx = Pop(c);  // 002B1E16 pop ebx
        c.edi = Pop(c);  // 002B1E17 pop edi
        c.ebp = Pop(c);  // 002B1E18 pop ebp
        return Ret(c);  // 002B1E19 ret
    }
    c.eax = R32(c.edi);  // 002B1E1A mov eax, [edi]
    W32(c.ebp, c.eax);  // 002B1E1C mov [ebp], eax
    c.eax = R32(c.edi + 0x4u);  // 002B1E1F mov eax, [edi+0x04]
    if (c.eax != 0) {  // 002B1E24 jz 0x002B1E2F
        Push(c, c.eax);  // 002B1E26 push eax
        CallAt(c, 0x000428D0, 0x002B1E2C);  // 002B1E27 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002B1E2C add esp, 0x04
    }
    Push(c, c.edi);  // 002B1E2F push edi
    CallAt(c, 0x000428D0, 0x002B1E35);  // 002B1E30 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 002B1E35 add esp, 0x04
    c.esi = Pop(c);  // 002B1E38 pop esi
    c.ebx = Pop(c);  // 002B1E39 pop ebx
loc_002B1E3A:
    c.edi = Pop(c);  // 002B1E3A pop edi
    c.ebp = Pop(c);  // 002B1E3B pop ebp
    return Ret(c);  // 002B1E3C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002B1DC0) { decomp::exact::Cmd_RemoveCommand(ctx); }

DECOMP_FUNC(0029FCE0) {
    decomp::Cvar_SetFlagged_f(1);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0029FD20) {
    decomp::Cvar_SetFlagged_f(4);
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
static void Cmd_Argc(X86Context& c) {
    c.eax = R32(0x934248u);  // 002AAAC0 mov eax, [0x00934248]
    return Ret(c);  // 002AAAC5 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AAAC0) { decomp::exact::Cmd_Argc(ctx); }

// the argument's number on the stack
namespace decomp::exact {
// Cmd_Argv: an argument of the command being run, "" past the last
static void Cmd_Argv(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002AAAA0 mov eax, [esp+0x04]
    if (c.eax >= R32(0x934248u)) {  // 002AAAAA jb 0x002AAAB2
        c.eax = 0x82DFEBu;  // 002AAAAC mov eax, 0x82DFEB
        return Ret(c);  // 002AAAB1 ret
    }
    c.eax = R32(c.eax * 4 + 0x92DF90u);  // 002AAAB2 mov eax, [eax*4+0x92DF90]
    return Ret(c);  // 002AAAB9 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AAAA0) { decomp::exact::Cmd_Argv(ctx); }

// the array on the stack, the bit in edx
DECOMP_FUNC(002A9890) {
    ctx.eax = decomp::Com_BitCheck(decomp::Arg(ctx, 0), int32_t(ctx.edx));
    decomp::ReturnCdecl(ctx);
}

// s1, s2 and n on the stack
DECOMP_FUNC(000441C0) {
    using decomp::Arg;
    ctx.eax = uint32_t(decomp::Q_stricmpn(Arg(ctx, 0), Arg(ctx, 1), int32_t(Arg(ctx, 2))));
    decomp::ReturnCdecl(ctx);
}

// s1 in ecx, s2 in eax
DECOMP_FUNC(002B00F0) {
    ctx.eax = uint32_t(decomp::Q_stricmp(ctx.ecx, ctx.eax));
    decomp::ReturnCdecl(ctx);
}

// the string in edi
DECOMP_FUNC(002A9540) {
    ctx.eax = decomp::Q_strlwr(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the text in eax, hasNewLines in esi
namespace decomp::exact {
static void SkipWhitespace(X86Context& c) {
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax)))));  // 002A9B30 movsx ecx, byte ptr [eax]
    if (int32_t(c.ecx) > int32_t(0x20u)) goto loc_002A9B62;  // 002A9B36 jnle 0x002A9B62
    c.edx = R32(0x8D4CA0u);  // 002A9B38 mov edx, [0x008D4CA0]
    c.edi = c.edi;  // 002A9B3E mov edi, edi
loc_002A9B40:
    if (c.ecx != 0) {  // 002A9B42 jz 0x002A9B60
        if (c.ecx == 0xAu) {  // 002A9B47 jnz 0x002A9B55
            W32(c.edx + 0x80u, R32(c.edx + 0x80u) + 1u);  // 002A9B49 inc [edx+0x80]
            W32(c.esi, 0x1u);  // 002A9B4F mov dword ptr [esi], 0x01
        }
        c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x1u)))));  // 002A9B55 movsx ecx, byte ptr [eax+0x01]
        c.eax = c.eax + 1u;  // 002A9B59 inc eax
        if (int32_t(c.ecx) <= int32_t(0x20u)) goto loc_002A9B40;  // 002A9B5D jle 0x002A9B40
        return Ret(c);  // 002A9B5F ret
    }
    c.eax = 0u;  // 002A9B60 xor eax, eax
loc_002A9B62:
    return Ret(c);  // 002A9B62 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002A9B30) { decomp::exact::SkipWhitespace(ctx); }

// the path in edx
DECOMP_FUNC(002A8A40) {
    ctx.eax = decomp::COM_SkipPath(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the name in edx
DECOMP_FUNC(00295E00) {
    ctx.eax = decomp::COM_GetExtension(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// dest, length, max and src on the stack
DECOMP_FUNC(000442E0) {
    using decomp::Arg;
    ctx.eax = decomp::Q_strncpyLen(Arg(ctx, 0), Arg(ctx, 1), int32_t(Arg(ctx, 2)), Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// the name in eax, the table's size on the stack
DECOMP_FUNC(00295F90) {
    ctx.eax = decomp::FS_HashFileName(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the name in eax
DECOMP_FUNC(00296F60) {
    ctx.eax = decomp::generateHashValue(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// n in eax, s1 in ecx, s2 in edx
namespace decomp::exact {
// Q_stricmpn2: two strings compared without case (a-z made upper case, signed characters) for at most n characters:
// 0 when they match, -1 when they differ. ecx the last character of s1 read (made upper case) and edx the place
// reached in s2, as the game leaves them
static void Q_stricmpn2(X86Context& c) {
    Push(c, c.ebx);  // 002B0050 push ebx
    Push(c, c.esi);  // 002B0051 push esi
    Push(c, c.edi);  // 002B0052 push edi
    c.edi = c.eax;  // 002B0053 mov edi, eax
    c.esi = c.ecx;  // 002B0055 mov esi, ecx
loc_002B0057:
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.edx)))));  // 002B0057 movsx eax, byte ptr [edx]
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi)))));  // 002B005A movsx ecx, byte ptr [esi]
    c.edx = c.edx + 1u;  // 002B005D inc edx
    c.esi = c.esi + 1u;  // 002B005E inc esi
    c.ebx = c.edi;  // 002B005F mov ebx, edi
    c.edi = c.edi - 1u;  // 002B0061 dec edi
    if (c.ebx == 0) goto loc_002B008C;  // 002B0064 jz 0x002B008C
    if (c.eax == c.ecx) goto loc_002B0088;  // 002B0068 jz 0x002B0088
    if (int32_t(c.eax) < int32_t(0x61u)) goto loc_002B0077;  // 002B006D jl 0x002B0077
    if (int32_t(c.eax) > int32_t(0x7Au)) goto loc_002B0077;  // 002B0072 jnle 0x002B0077
    c.eax = c.eax - 0x20u;  // 002B0074 sub eax, 0x20
loc_002B0077:
    if (int32_t(c.ecx) < int32_t(0x61u)) goto loc_002B0084;  // 002B007A jl 0x002B0084
    if (int32_t(c.ecx) > int32_t(0x7Au)) goto loc_002B0084;  // 002B007F jnle 0x002B0084
    c.ecx = c.ecx - 0x20u;  // 002B0081 sub ecx, 0x20
loc_002B0084:
    if (c.eax != c.ecx) goto loc_002B0092;  // 002B0086 jnz 0x002B0092
loc_002B0088:
    if (c.eax != 0) goto loc_002B0057;  // 002B008A jnz 0x002B0057
loc_002B008C:
    c.edi = Pop(c);  // 002B008C pop edi
    c.esi = Pop(c);  // 002B008D pop esi
    c.eax = 0u;  // 002B008E xor eax, eax
    c.ebx = Pop(c);  // 002B0090 pop ebx
    return Ret(c);  // 002B0091 ret
loc_002B0092:
    c.edi = Pop(c);  // 002B0092 pop edi
    c.esi = Pop(c);  // 002B0093 pop esi
    c.eax = c.eax | 0xFFFFFFFFu;  // 002B0094 or eax, 0xFFFFFFFF
    c.ebx = Pop(c);  // 002B0097 pop ebx
    return Ret(c);  // 002B0098 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002B0050) { decomp::exact::Q_stricmpn2(ctx); }

// size in eax, dest in edx, src on the stack
DECOMP_FUNC(002B00A0) {
    decomp::Q_strcat(ctx.edx, int32_t(ctx.eax), decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// path in eax, maxSize and extension on the stack
DECOMP_FUNC(002A98B0) {
    decomp::COM_DefaultExtension(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the first argument's number in eax
namespace decomp::exact {
static void Cmd_ArgsFrom(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 002AAA10 push ebx
    Push(c, c.ebp);  // 002AAA11 push ebp
    c.ebp = R32(0x934248u);  // 002AAA12 mov ebp, [0x00934248]
    ua = c.eax; ub = c.ebp;
    W8(0x927B30u, uint8_t(0x0u));  // 002AAA1A mov byte ptr [0x00927B30], 0x00
    c.ebx = c.eax;  // 002AAA21 mov ebx, eax
    if (int32_t(ua) >= int32_t(ub)) goto loc_002AAA8F;  // 002AAA23 jnl 0x002AAA8F
    Push(c, c.esi);  // 002AAA25 push esi
    c.ebp = c.ebp - 1u;  // 002AAA26 dec ebp
    Push(c, c.edi);  // 002AAA27 push edi
    goto loc_002AAA30;  // 002AAA28 jmp 0x002AAA30
loc_002AAA30:
    c.eax = R32(c.ebx * 4 + 0x92DF90u);  // 002AAA30 mov eax, [ebx*4+0x92DF90]
    c.edx = c.eax;  // 002AAA37 mov edx, eax
    c.esp = c.esp;  // 002AAA39 lea esp, [esp]
loc_002AAA40:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002AAA40 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002AAA42 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002AAA40;  // 002AAA45 jnz 0x002AAA40
    c.edi = 0x927B30u;  // 002AAA47 mov edi, 0x927B30
    c.eax = c.eax - c.edx;  // 002AAA4C sub eax, edx
    c.edi = c.edi - 1u;  // 002AAA4E dec edi
loc_002AAA50:
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x1u)));  // 002AAA50 mov cl, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 002AAA53 inc edi
    if ((c.ecx & 0xFF) != 0) goto loc_002AAA50;  // 002AAA56 jnz 0x002AAA50
    c.ecx = c.eax;  // 002AAA58 mov ecx, eax
    c.ecx = c.ecx >> 2u;  // 002AAA5A shr ecx, 0x02
    c.esi = c.edx;  // 002AAA5D mov esi, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 002AAA5F rep movsd
    c.ecx = c.eax;  // 002AAA61 mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 002AAA63 and ecx, 0x03
    ua = c.ebx; ub = c.ebp;
    x86_rep_movs(c, kernel::g_base, 1);  // 002AAA68 rep movsb
    if (ua == ub) goto loc_002AAA83;  // 002AAA6A jz 0x002AAA83
    c.edi = 0x927B30u;  // 002AAA6C mov edi, 0x927B30
    c.edi = c.edi - 1u;  // 002AAA71 dec edi
loc_002AAA72:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x1u)));  // 002AAA72 mov al, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 002AAA75 inc edi
    if ((c.eax & 0xFF) != 0) goto loc_002AAA72;  // 002AAA78 jnz 0x002AAA72
    SetLow16(c.eax, uint32_t(R16(0x82D6E4u)));  // 002AAA7A mov ax, word ptr [0x0082D6E4]
    W16(c.edi, uint16_t((c.eax & 0xFFFF)));  // 002AAA80 mov word ptr [edi], ax
loc_002AAA83:
    c.eax = R32(0x934248u);  // 002AAA83 mov eax, [0x00934248]
    c.ebx = c.ebx + 1u;  // 002AAA88 inc ebx
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_002AAA30;  // 002AAA8B jl 0x002AAA30
    c.edi = Pop(c);  // 002AAA8D pop edi
    c.esi = Pop(c);  // 002AAA8E pop esi
loc_002AAA8F:
    c.ebp = Pop(c);  // 002AAA8F pop ebp
    c.eax = 0x927B30u;  // 002AAA90 mov eax, 0x927B30
    c.ebx = Pop(c);  // 002AAA95 pop ebx
    return Ret(c);  // 002AAA96 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AAA10) { decomp::exact::Cmd_ArgsFrom(ctx); }

// dest, value and count on the stack
namespace decomp::exact {
static void Com_Memset32(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00293BE0 push ebp
    c.ebp = c.esp;  // 00293BE1 mov ebp, esp
    Push(c, c.ebx);  // 00293BE3 push ebx
    c.edx = R32(c.ebp + 0x8u);  // 00293BE4 mov edx, [ebp+0x08]
    c.eax = R32(c.ebp + 0xCu);  // 00293BE7 mov eax, [ebp+0x0C]
    c.ecx = R32(c.ebp + 0x10u);  // 00293BEA mov ecx, [ebp+0x10]
    c.ecx = c.ecx & 0xFFFFFFF8u;  // 00293BED and ecx, 0xFFFFFFF8
    if (c.ecx == 0) goto loc_00293C28;  // 00293BF0 jz 0x00293C28
    c.ecx = c.ecx - 0x8u;  // 00293BF2 sub ecx, 0x08
    goto loc_00293C00;  // 00293BF5 jmp 0x00293C00
loc_00293C00:
    W32(c.edx + c.ecx * 4, c.eax);  // 00293C04 mov [edx+ecx*4], eax
    W32(c.edx + c.ecx * 4 + 0x4u, c.eax);  // 00293C07 mov [edx+ecx*4+0x04], eax
    W32(c.edx + c.ecx * 4 + 0x8u, c.eax);  // 00293C0B mov [edx+ecx*4+0x08], eax
    W32(c.edx + c.ecx * 4 + 0xCu, c.eax);  // 00293C0F mov [edx+ecx*4+0x0C], eax
    W32(c.edx + c.ecx * 4 + 0x10u, c.eax);  // 00293C13 mov [edx+ecx*4+0x10], eax
    W32(c.edx + c.ecx * 4 + 0x14u, c.eax);  // 00293C17 mov [edx+ecx*4+0x14], eax
    W32(c.edx + c.ecx * 4 + 0x18u, c.eax);  // 00293C1B mov [edx+ecx*4+0x18], eax
    W32(c.edx + c.ecx * 4 + 0x1Cu, c.eax);  // 00293C1F mov [edx+ecx*4+0x1C], eax
    ua = c.ecx; ub = 0x8u;
    c.ecx = c.ecx - 0x8u;  // 00293C23 sub ecx, 0x08
    if (int32_t(ua) >= int32_t(ub)) goto loc_00293C00;  // 00293C26 jnl 0x00293C00
loc_00293C28:
    c.ecx = R32(c.ebp + 0x10u);  // 00293C28 mov ecx, [ebp+0x10]
    c.ebx = c.ecx;  // 00293C2B mov ebx, ecx
    c.ecx = c.ecx & 0x7u;  // 00293C2D and ecx, 0x07
    if (c.ecx == 0) goto loc_00293C67;  // 00293C30 jz 0x00293C67
    c.ebx = c.ebx & 0xFFFFFFF8u;  // 00293C32 and ebx, 0xFFFFFFF8
    c.edx = c.edx + c.ebx * 4;  // 00293C35 lea edx, [edx+ebx*4]
    if (int32_t(c.ecx) >= int32_t(0x4u)) {  // 00293C3D jl 0x00293C50
        W32(c.edx, c.eax);  // 00293C3F mov [edx], eax
        W32(c.edx + 0x4u, c.eax);  // 00293C41 mov [edx+0x04], eax
        W32(c.edx + 0x8u, c.eax);  // 00293C44 mov [edx+0x08], eax
        W32(c.edx + 0xCu, c.eax);  // 00293C47 mov [edx+0x0C], eax
        c.edx = c.edx + 0x10u;  // 00293C4A add edx, 0x10
        c.ecx = c.ecx - 0x4u;  // 00293C4D sub ecx, 0x04
    }
    if (int32_t(c.ecx) >= int32_t(0x2u)) {  // 00293C53 jl 0x00293C60
        W32(c.edx, c.eax);  // 00293C55 mov [edx], eax
        W32(c.edx + 0x4u, c.eax);  // 00293C57 mov [edx+0x04], eax
        c.edx = c.edx + 0x8u;  // 00293C5A add edx, 0x08
        c.ecx = c.ecx - 0x2u;  // 00293C5D sub ecx, 0x02
    }
    if (int32_t(c.ecx) < int32_t(0x1u)) goto loc_00293C67;  // 00293C63 jl 0x00293C67
    W32(c.edx, c.eax);  // 00293C65 mov [edx], eax
loc_00293C67:
    c.ebx = Pop(c);  // 00293C67 pop ebx
    c.ebp = Pop(c);  // 00293C68 pop ebp
    return Ret(c);  // 00293C69 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293BE0) { decomp::exact::Com_Memset32(ctx); }

// dest, value and count on the stack
DECOMP_FUNC(002971A0) {
    using decomp::Arg;
    ctx.eax = decomp::Com_Memset(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// the message in eax
namespace decomp::exact {
static void MSG_ReadLong(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002AA5B0 push ecx
    c.ecx = R32(c.eax + 0x4u);  // 002AA5B1 mov ecx, [eax+0x04]
    Push(c, c.esi);  // 002AA5B4 push esi
    c.esi = R32(c.eax + 0x10u);  // 002AA5B5 mov esi, [eax+0x10]
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.esi * 1)));  // 002AA5B8 mov dl, byte ptr [ecx+esi*1]
    c.esi = c.esi + 1u;  // 002AA5BB inc esi
    W32(c.eax + 0x10u, c.esi);  // 002AA5BC mov [eax+0x10], esi
    W8(c.esp + 0x4u, uint8_t((c.edx & 0xFF)));  // 002AA5BF mov byte ptr [esp+0x04], dl
    SetLow8(c.edx, uint32_t(R8(c.esi + c.ecx * 1)));  // 002AA5C3 mov dl, byte ptr [esi+ecx*1]
    c.esi = c.esi + 1u;  // 002AA5C6 inc esi
    W32(c.eax + 0x10u, c.esi);  // 002AA5C7 mov [eax+0x10], esi
    W8(c.esp + 0x5u, uint8_t((c.edx & 0xFF)));  // 002AA5CA mov byte ptr [esp+0x05], dl
    SetLow8(c.edx, uint32_t(R8(c.esi + c.ecx * 1)));  // 002AA5CE mov dl, byte ptr [esi+ecx*1]
    W8(c.esp + 0x6u, uint8_t((c.edx & 0xFF)));  // 002AA5D1 mov byte ptr [esp+0x06], dl
    c.edx = c.esi + 0x1u;  // 002AA5D5 lea edx, [esi+0x01]
    W32(c.eax + 0x10u, c.edx);  // 002AA5D8 mov [eax+0x10], edx
    SetLow8(c.ecx, uint32_t(R8(c.edx + c.ecx * 1)));  // 002AA5DB mov cl, byte ptr [edx+ecx*1]
    W8(c.esp + 0x7u, uint8_t((c.ecx & 0xFF)));  // 002AA5DE mov byte ptr [esp+0x07], cl
    c.ecx = c.edx + 0x1u;  // 002AA5E2 lea ecx, [edx+0x01]
    ua = c.ecx; ub = R32(c.eax + 0xCu);
    W32(c.eax + 0x10u, c.ecx);  // 002AA5E8 mov [eax+0x10], ecx
    c.esi = Pop(c);  // 002AA5EB pop esi
    if (int32_t(ua) > int32_t(ub)) {  // 002AA5EC jle 0x002AA5F3
        c.eax = c.eax | 0xFFFFFFFFu;  // 002AA5EE or eax, 0xFFFFFFFF
        c.ecx = Pop(c);  // 002AA5F1 pop ecx
        return Ret(c);  // 002AA5F2 ret
    }
    c.eax = R32(c.esp);  // 002AA5F3 mov eax, [esp]
    c.ecx = Pop(c);  // 002AA5F6 pop ecx
    return Ret(c);  // 002AA5F7 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA5B0) { decomp::exact::MSG_ReadLong(ctx); }

// the message in eax, the value on the stack
namespace decomp::exact {
// MSG_WriteLong: four bytes written to a message (its data +4 at cursize +0xc), low byte first. ecx the place of the
// last byte and edx the value's high half, as the game leaves them
static void MSG_WriteLong(X86Context& c) {
    c.edx = R32(c.eax + 0x4u);  // 002AA6E0 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x4u);  // 002AA6E3 mov ecx, [esp+0x04]
    Push(c, c.esi);  // 002AA6E7 push esi
    c.esi = R32(c.eax + 0xCu);  // 002AA6E8 mov esi, [eax+0x0C]
    W8(c.edx + c.esi * 1, uint8_t((c.ecx & 0xFF)));  // 002AA6EB mov byte ptr [edx+esi*1], cl
    c.edx = R32(c.eax + 0xCu);  // 002AA6EE mov edx, [eax+0x0C]
    c.esi = R32(c.eax + 0x4u);  // 002AA6F1 mov esi, [eax+0x04]
    c.edx = c.edx + 1u;  // 002AA6F4 inc edx
    W32(c.eax + 0xCu, c.edx);  // 002AA6F5 mov [eax+0x0C], edx
    W8(c.edx + c.esi * 1, uint8_t(((c.ecx >> 8) & 0xFF)));  // 002AA6F8 mov byte ptr [edx+esi*1], ch
    c.ecx = R32(c.eax + 0xCu);  // 002AA6FB mov ecx, [eax+0x0C]
    c.esi = R32(c.eax + 0x4u);  // 002AA6FE mov esi, [eax+0x04]
    c.edx = R32(c.esp + 0x8u);  // 002AA701 mov edx, [esp+0x08]
    c.ecx = c.ecx + 1u;  // 002AA705 inc ecx
    W32(c.eax + 0xCu, c.ecx);  // 002AA706 mov [eax+0x0C], ecx
    c.edx = c.edx >> 16u;  // 002AA709 shr edx, 0x10
    W8(c.ecx + c.esi * 1, uint8_t((c.edx & 0xFF)));  // 002AA70C mov byte ptr [ecx+esi*1], dl
    c.esi = R32(c.eax + 0xCu);  // 002AA70F mov esi, [eax+0x0C]
    c.esi = c.esi + 1u;  // 002AA712 inc esi
    W32(c.eax + 0xCu, c.esi);  // 002AA713 mov [eax+0x0C], esi
    c.ecx = c.esi;  // 002AA716 mov ecx, esi
    c.esi = R32(c.eax + 0x4u);  // 002AA718 mov esi, [eax+0x04]
    W8(c.ecx + c.esi * 1, uint8_t(((c.edx >> 8) & 0xFF)));  // 002AA71B mov byte ptr [ecx+esi*1], dh
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) + 1u);  // 002AA71E inc [eax+0x0C]
    c.esi = Pop(c);  // 002AA721 pop esi
    return Ret(c);  // 002AA722 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA6E0) { decomp::exact::MSG_WriteLong(ctx); }

// a in eax, b in edx
namespace decomp::exact {
// NET_CompareAdr: two network addresses compared: their types' difference, then 0 for loopback (2), for IP (4) and
// IPX (5) their ports' difference then their 4 (IP, +4) or 10 (IPX, +8) address bytes as memcmp does (-1, 0 or 1);
// 0 for any other type. ecx and edx as the game leaves them
static void NET_CompareAdr(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.edx);  // 002AA260 mov ecx, [edx]
    Push(c, c.esi);  // 002AA262 push esi
    c.esi = c.eax;  // 002AA263 mov esi, eax
    c.eax = R32(c.esi);  // 002AA265 mov eax, [esi]
    if (c.eax != c.ecx) {  // 002AA269 jz 0x002AA26F
        c.eax = c.eax - c.ecx;  // 002AA26B sub eax, ecx
        c.esi = Pop(c);  // 002AA26D pop esi
        return Ret(c);  // 002AA26E ret
    }
    if (c.eax == 0x2u) {  // 002AA272 jnz 0x002AA278
        c.eax = 0u;  // 002AA274 xor eax, eax
        c.esi = Pop(c);  // 002AA276 pop esi
        return Ret(c);  // 002AA277 ret
    }
    ua = c.eax; ub = 0x4u;
    Push(c, c.edi);  // 002AA27B push edi
    if (ua == ub) {  // 002AA27C jnz 0x002AA2AE
        SetLow16(c.eax, uint32_t(R16(c.esi + 0x12u)));  // 002AA27E mov ax, word ptr [esi+0x12]
        SetLow16(c.ecx, uint32_t(R16(c.edx + 0x12u)));  // 002AA282 mov cx, word ptr [edx+0x12]
        if ((c.eax & 0xFFFF) != (c.ecx & 0xFFFF)) {  // 002AA289 jz 0x002AA296
            c.ecx = (c.ecx & 0xFFFF);  // 002AA28B movzx ecx, cx
            c.eax = (c.eax & 0xFFFF);  // 002AA28E movzx eax, ax
            c.edi = Pop(c);  // 002AA291 pop edi
            c.eax = c.eax - c.ecx;  // 002AA292 sub eax, ecx
            c.esi = Pop(c);  // 002AA294 pop esi
            return Ret(c);  // 002AA295 ret
        }
        c.ecx = 0x4u;  // 002AA296 mov ecx, 0x04
        c.esi = c.esi + c.ecx;  // 002AA29B add esi, ecx
        c.edi = c.edx + 0x4u;  // 002AA29D lea edi, [edx+0x04]
        c.eax = 0u;  // 002AA2A0 xor eax, eax
        do {  // repe cmpsb
            ua = uint32_t(R8(c.esi++)); ub = uint32_t(R8(c.edi++)); c.ecx--;
        } while (ua == ub && c.ecx != 0);
        if (ua == ub) goto loc_002AA2E6;  // 002AA2A4 jz 0x002AA2E6
        c.eax = ua < ub ? 0xFFFFFFFFu : 1u;  // 002AA2A6 sbb eax, eax; sbb eax, 0xFFFFFFFF
        c.edi = Pop(c);  // 002AA2A8 pop edi
        c.esi = Pop(c);  // 002AA2AC pop esi
        return Ret(c);  // 002AA2AD ret
    }
    if (c.eax == 0x5u) {  // 002AA2B1 jnz 0x002AA2E4
        SetLow16(c.eax, uint32_t(R16(c.esi + 0x12u)));  // 002AA2B3 mov ax, word ptr [esi+0x12]
        SetLow16(c.ecx, uint32_t(R16(c.edx + 0x12u)));  // 002AA2B7 mov cx, word ptr [edx+0x12]
        if ((c.eax & 0xFFFF) != (c.ecx & 0xFFFF)) {  // 002AA2BE jz 0x002AA2CB
            c.edx = (c.ecx & 0xFFFF);  // 002AA2C0 movzx edx, cx
            c.eax = (c.eax & 0xFFFF);  // 002AA2C3 movzx eax, ax
            c.edi = Pop(c);  // 002AA2C6 pop edi
            c.eax = c.eax - c.edx;  // 002AA2C7 sub eax, edx
            c.esi = Pop(c);  // 002AA2C9 pop esi
            return Ret(c);  // 002AA2CA ret
        }
        c.esi = c.esi + 0x8u;  // 002AA2CB add esi, 0x08
        c.ecx = 0xAu;  // 002AA2CE mov ecx, 0x0A
        c.edi = c.edx + 0x8u;  // 002AA2D3 lea edi, [edx+0x08]
        c.eax = 0u;  // 002AA2D6 xor eax, eax
        do {  // repe cmpsb
            ua = uint32_t(R8(c.esi++)); ub = uint32_t(R8(c.edi++)); c.ecx--;
        } while (ua == ub && c.ecx != 0);
        if (ua == ub) goto loc_002AA2E6;  // 002AA2DA jz 0x002AA2E6
        c.eax = ua < ub ? 0xFFFFFFFFu : 1u;  // 002AA2DC sbb eax, eax; sbb eax, 0xFFFFFFFF
        c.edi = Pop(c);  // 002AA2DE pop edi
        c.esi = Pop(c);  // 002AA2E2 pop esi
        return Ret(c);  // 002AA2E3 ret
    }
    c.eax = 0u;  // 002AA2E4 xor eax, eax
loc_002AA2E6:
    c.edi = Pop(c);  // 002AA2E6 pop edi
    c.esi = Pop(c);  // 002AA2E7 pop esi
    return Ret(c);  // 002AA2E8 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA260) { decomp::exact::NET_CompareAdr(ctx); }
// the name in ecx, path and depth on the stack
DECOMP_FUNC(00295D90) {
    ctx.eax = decomp::FS_ReturnPath(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the kind of file in eax
DECOMP_FUNC(00295F30) {
    ctx.eax = uint32_t(decomp::FS_HandleForFile(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

// s1 in eax, s2 in edx
DECOMP_FUNC(00297D10) {
    ctx.eax = uint32_t(decomp::FS_FilenameCompare(ctx.eax, ctx.edx));
    decomp::ReturnCdecl(ctx);
}

// the name on the stack
DECOMP_FUNC(00299710) {
    ctx.eax = decomp::Cvar_FindVar(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the text in eax
namespace decomp::exact {
static void Cbuf_InsertText(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 002AAB40 push ebx
    Push(c, c.ebp);  // 002AAB41 push ebp
    Push(c, c.esi);  // 002AAB42 push esi
    c.esi = c.eax;  // 002AAB43 mov esi, eax
    c.edx = c.eax + 0x1u;  // 002AAB45 lea edx, [eax+0x01]
loc_002AAB48:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002AAB48 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002AAB4A inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002AAB48;  // 002AAB4D jnz 0x002AAB48
    c.ecx = R32(0x93532Cu);  // 002AAB4F mov ecx, [0x0093532C]
    c.eax = c.eax - c.edx;  // 002AAB55 sub eax, edx
    c.ebp = c.eax;  // 002AAB57 mov ebp, eax
    c.eax = R32(0x935330u);  // 002AAB59 mov eax, [0x00935330]
    c.ebx = c.eax + c.ebp * 1 + 0x1u;  // 002AAB5E lea ebx, [eax+ebp*1+0x01]
    if (int32_t(c.ebx) > int32_t(c.ecx)) goto loc_002AABA8;  // 002AAB64 jnle 0x002AABA8
    c.edx = R32(0x935328u);  // 002AAB66 mov edx, [0x00935328]
    c.ecx = c.eax - 0x1u;  // 002AAB6C lea ecx, [eax-0x01]
    ua = c.ecx;
    Push(c, c.edi);  // 002AAB71 push edi
    if (int32_t(ua) < 0) goto loc_002AAB8B;  // 002AAB72 jl 0x002AAB8B
    c.edi = c.edx + c.ebp * 1 + 0x1u;  // 002AAB74 lea edi, [edx+ebp*1+0x01]
    goto loc_002AAB80;  // 002AAB78 jmp 0x002AAB80
loc_002AAB80:
    c.ecx = c.ecx - 1u;  // 002AAB80 dec ecx
    ua = c.ecx;
    SetLow8(c.eax, uint32_t(R8(c.edx + c.ecx * 1 + 0x1u)));  // 002AAB81 mov al, byte ptr [edx+ecx*1+0x01]
    W8(c.edi + c.ecx * 1 + 0x1u, uint8_t((c.eax & 0xFF)));  // 002AAB85 mov byte ptr [edi+ecx*1+0x01], al
    if (int32_t(ua) >= 0) goto loc_002AAB80;  // 002AAB89 jns 0x002AAB80
loc_002AAB8B:
    c.ecx = c.ebp;  // 002AAB8B mov ecx, ebp
    c.eax = c.ecx;  // 002AAB8D mov eax, ecx
    c.ecx = c.ecx >> 2u;  // 002AAB8F shr ecx, 0x02
    c.edi = c.edx;  // 002AAB92 mov edi, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 002AAB94 rep movsd
    c.ecx = c.eax;  // 002AAB96 mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 002AAB98 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 002AAB9B rep movsb
    W8(c.edx + c.ebp * 1, uint8_t(0xAu));  // 002AAB9D mov byte ptr [edx+ebp*1], 0x0A
    W32(0x935330u, c.ebx);  // 002AABA1 mov [0x00935330], ebx
    c.edi = Pop(c);  // 002AABA7 pop edi
loc_002AABA8:
    c.esi = Pop(c);  // 002AABA8 pop esi
    c.ebp = Pop(c);  // 002AABA9 pop ebp
    c.ebx = Pop(c);  // 002AABAA pop ebx
    return Ret(c);  // 002AABAB ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AAB40) { decomp::exact::Cbuf_InsertText(ctx); }


// the name and the value on the stack
DECOMP_FUNC(0029E6E0) {
    ctx.eax = decomp::Cvar_Set(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the buffer in edi, its size in esi
DECOMP_FUNC(002B1E50) {
    decomp::Cmd_ArgsBuffer(ctx.edi, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the buffer on the stack
DECOMP_FUNC(00297A30) {
    decomp::FS_FreeFile(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the message in eax
namespace decomp::exact {
static void MSG_ReadFloat(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002AA560 push ecx
    c.ecx = R32(c.eax + 0x4u);  // 002AA561 mov ecx, [eax+0x04]
    LoadSS(c, 0, R32(0x83EB34u));  // 002AA564 movss xmm0, dword ptr [0x0083EB34]
    Push(c, c.esi);  // 002AA56C push esi
    c.esi = R32(c.eax + 0x10u);  // 002AA56D mov esi, [eax+0x10]
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.esi * 1)));  // 002AA570 mov dl, byte ptr [ecx+esi*1]
    c.esi = c.esi + 1u;  // 002AA573 inc esi
    W32(c.eax + 0x10u, c.esi);  // 002AA574 mov [eax+0x10], esi
    W8(c.esp + 0x4u, uint8_t((c.edx & 0xFF)));  // 002AA577 mov byte ptr [esp+0x04], dl
    SetLow8(c.edx, uint32_t(R8(c.esi + c.ecx * 1)));  // 002AA57B mov dl, byte ptr [esi+ecx*1]
    c.esi = c.esi + 1u;  // 002AA57E inc esi
    W32(c.eax + 0x10u, c.esi);  // 002AA57F mov [eax+0x10], esi
    W8(c.esp + 0x5u, uint8_t((c.edx & 0xFF)));  // 002AA582 mov byte ptr [esp+0x05], dl
    SetLow8(c.edx, uint32_t(R8(c.esi + c.ecx * 1)));  // 002AA586 mov dl, byte ptr [esi+ecx*1]
    W8(c.esp + 0x6u, uint8_t((c.edx & 0xFF)));  // 002AA589 mov byte ptr [esp+0x06], dl
    c.edx = c.esi + 0x1u;  // 002AA58D lea edx, [esi+0x01]
    W32(c.eax + 0x10u, c.edx);  // 002AA590 mov [eax+0x10], edx
    SetLow8(c.ecx, uint32_t(R8(c.edx + c.ecx * 1)));  // 002AA593 mov cl, byte ptr [edx+ecx*1]
    W8(c.esp + 0x7u, uint8_t((c.ecx & 0xFF)));  // 002AA596 mov byte ptr [esp+0x07], cl
    c.ecx = c.edx + 0x1u;  // 002AA59A lea ecx, [edx+0x01]
    ua = c.ecx; ub = R32(c.eax + 0xCu);
    W32(c.eax + 0x10u, c.ecx);  // 002AA5A0 mov [eax+0x10], ecx
    c.esi = Pop(c);  // 002AA5A3 pop esi
    if (int32_t(ua) <= int32_t(ub)) {  // 002AA5A4 jnle 0x002AA5AB
        LoadSS(c, 0, R32(c.esp));  // 002AA5A6 movss xmm0, dword ptr [esp]
    }
    c.ecx = Pop(c);  // 002AA5AB pop ecx
    return Ret(c);  // 002AA5AC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA560) { decomp::exact::MSG_ReadFloat(ctx); }

// the message in edi
namespace decomp::exact {
static void MSG_ReadString(X86Context& c) {
    c.eax = R32(c.edi + 0x4u);  // 002AA4F0 mov eax, [edi+0x04]
    Push(c, c.ebx);  // 002AA4F3 push ebx
    Push(c, c.esi);  // 002AA4F4 push esi
    c.esi = R32(c.edi + 0x10u);  // 002AA4F5 mov esi, [edi+0x10]
    c.ecx = c.eax + c.esi * 1;  // 002AA4F8 lea ecx, [eax+esi*1]
    c.eax = c.ecx;  // 002AA4FB mov eax, ecx
    c.ebx = c.eax + 0x1u;  // 002AA4FD lea ebx, [eax+0x01]
loc_002AA500:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 002AA500 mov dl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002AA502 inc eax
    if ((c.edx & 0xFF) != 0) goto loc_002AA500;  // 002AA505 jnz 0x002AA500
    c.eax = c.eax - c.ebx;  // 002AA507 sub eax, ebx
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_002AA54C;  // 002AA50E jnl 0x002AA54C
    c.esi = c.esi + c.eax;  // 002AA510 add esi, eax
    if (int32_t(c.esi) >= int32_t(R32(c.edi + 0xCu))) goto loc_002AA54C;  // 002AA515 jnl 0x002AA54C
    c.edx = 0x98B4C8u;  // 002AA517 mov edx, 0x98B4C8
    c.esp = c.esp;  // 002AA51C lea esp, [esp]
loc_002AA520:
    SetLow8(c.eax, uint32_t(R8(c.ecx)));  // 002AA520 mov al, byte ptr [ecx]
    c.ecx = c.ecx + 1u;  // 002AA522 inc ecx
    W8(c.edx, uint8_t((c.eax & 0xFF)));  // 002AA523 mov byte ptr [edx], al
    c.edx = c.edx + 1u;  // 002AA525 inc edx
    if ((c.eax & 0xFF) != 0) goto loc_002AA520;  // 002AA528 jnz 0x002AA520
    c.eax = 0x98B4C8u;  // 002AA52A mov eax, 0x98B4C8
    c.edx = c.eax + 0x1u;  // 002AA52F lea edx, [eax+0x01]
loc_002AA532:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002AA532 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002AA534 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002AA532;  // 002AA537 jnz 0x002AA532
    c.ecx = R32(c.edi + 0x10u);  // 002AA539 mov ecx, [edi+0x10]
    c.eax = c.eax - c.edx;  // 002AA53C sub eax, edx
    c.eax = c.eax + 1u;  // 002AA53E inc eax
    c.ecx = c.ecx + c.eax;  // 002AA53F add ecx, eax
    c.esi = Pop(c);  // 002AA541 pop esi
    W32(c.edi + 0x10u, c.ecx);  // 002AA542 mov [edi+0x10], ecx
    c.eax = 0x98B4C8u;  // 002AA545 mov eax, 0x98B4C8
    c.ebx = Pop(c);  // 002AA54A pop ebx
    return Ret(c);  // 002AA54B ret
loc_002AA54C:
    c.esi = Pop(c);  // 002AA54C pop esi
    W8(0x98B4C8u, uint8_t(0x0u));  // 002AA54D mov byte ptr [0x0098B4C8], 0x00
    c.eax = 0x98B4C8u;  // 002AA554 mov eax, 0x98B4C8
    c.ebx = Pop(c);  // 002AA559 pop ebx
    return Ret(c);  // 002AA55A ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA4F0) { decomp::exact::MSG_ReadString(ctx); }

// the flag in edi
DECOMP_FUNC(00299630) {
    ctx.eax = decomp::Cvar_InfoString(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the flag in edi
DECOMP_FUNC(002995F0) {
    ctx.eax = decomp::Cvar_InfoString_Big(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the msec in ecx
namespace decomp::exact {
// Com_ModifyMsec: a frame's msec made from the real one: com_fixedtime's value (0x0093fcc0) when set, else scaled by
// com_timescale's (0x0093fce4, a float at +0x1c; unchanged at 0.0) and truncated; at least 1 while the scale is not
// 0.0, at most 100; 0 while the cvar at 0x0093fcd8 is set. ecx the msec, edx that cvar, xmm0 zero and xmm1 the last
// float worked on, as the game leaves them
static void Com_ModifyMsec(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x93FCC0u);  // 002937A0 mov eax, [0x0093FCC0]
    c.eax = R32(c.eax + 0x20u);  // 002937A5 mov eax, [eax+0x20]
    ua = c.eax;
    c.edx = R32(0x93FCE4u);  // 002937AA mov edx, [0x0093FCE4]
    c.xmm[0] = X86Xmm{};  // 002937B0 xorps xmm0, xmm0
    if (ua != 0) {  // 002937B3 jz 0x002937B9
        c.ecx = c.eax;  // 002937B5 mov ecx, eax
        goto loc_002937D4;  // 002937B7 jmp 0x002937D4
    }
    LoadSS(c, 1, R32(c.edx + 0x1Cu));  // 002937B9 movss xmm1, dword ptr [edx+0x1C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002937C1 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002937D4;  // 002937C5 jnp 0x002937D4
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 002937C7 cvtsi2ss xmm1, ecx
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.edx + 0x1Cu);  // 002937CB mulss xmm1, [edx+0x1C]
    c.ecx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 002937D0 cvttss2si ecx, xmm1
loc_002937D4:
    if (int32_t(c.ecx) >= int32_t(0x1u)) goto loc_002937EC;  // 002937D7 jnl 0x002937EC
    LoadSS(c, 1, R32(c.edx + 0x1Cu));  // 002937D9 movss xmm1, dword ptr [edx+0x1C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002937E1 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002937EC;  // 002937E5 jnp 0x002937EC
    c.ecx = 0x1u;  // 002937E7 mov ecx, 0x01
loc_002937EC:
    if (int32_t(c.ecx) > int32_t(0x64u)) {  // 002937EF jle 0x002937F6
        c.ecx = 0x64u;  // 002937F1 mov ecx, 0x64
    }
    c.edx = R32(0x93FCD8u);  // 002937F6 mov edx, [0x0093FCD8]
    c.eax = R32(c.edx + 0x20u);  // 002937FC mov eax, [edx+0x20]
    if (c.eax != 0) {  // 00293801 jz 0x00293806
        c.eax = 0u;  // 00293803 xor eax, eax
        return Ret(c);  // 00293805 ret
    }
    c.eax = c.ecx;  // 00293806 mov eax, ecx
    return Ret(c);  // 00293808 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002937A0) { decomp::exact::Com_ModifyMsec(ctx); }

// the name on the stack
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// Com_BeginParseSession: the next of 16 parse sessions (0x11c bytes from 0x008d3ae0, the depth at 0x00927f54; an
// error, Com_Error, past the last) made current (0x008d4ca0): its line counts (+0x80, +0x88) 1, +0x84 and +0x8c 0,
// and its name (+0x9c) copied from name (0x7f characters, then a 0). Returns, with ecx and edx, what strncpy leaves
static void Com_BeginParseSession(X86Context& c) {
    c.eax = R32(0x927F54u);  // 002A9CF0 mov eax, [0x00927F54]
    if (c.eax == 0xFu) {  // 002A9CF8 jnz 0x002A9D09
        Push(c, 0x8338F0u);  // 002A9CFA push 0x8338F0
        Push(c, 0x0u);  // 002A9CFF push 0x00
        CallAt(c, 0x002938F0, 0x002A9D06);  // 002A9D01 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002A9D06 add esp, 0x08
    }
    c.eax = c.eax + 1u;  // 002A9D09 inc eax
    W32(0x927F54u, c.eax);  // 002A9D0A mov [0x00927F54], eax
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x11Cu));  // 002A9D0F imul eax, eax, 0x11C
    c.eax = c.eax + 0x8D3AE0u;  // 002A9D15 add eax, 0x8D3AE0
    Push(c, c.esi);  // 002A9D1A push esi
    c.ecx = 0x1u;  // 002A9D1B mov ecx, 0x01
    c.esi = c.eax + 0x9Cu;  // 002A9D20 lea esi, [eax+0x9C]
    W32(0x8D4CA0u, c.eax);  // 002A9D26 mov [0x008D4CA0], eax
    W32(c.eax + 0x80u, c.ecx);  // 002A9D2B mov [eax+0x80], ecx
    W32(c.eax + 0x84u, 0x0u);  // 002A9D31 mov dword ptr [eax+0x84], 0x00
    W32(c.eax + 0x88u, c.ecx);  // 002A9D3B mov [eax+0x88], ecx
    W32(c.eax + 0x8Cu, 0x0u);  // 002A9D41 mov dword ptr [eax+0x8C], 0x00
    c.eax = R32(c.esp + 0x8u);  // 002A9D4B mov eax, [esp+0x08]
    Push(c, 0x7Fu);  // 002A9D4F push 0x7F
    Push(c, c.eax);  // 002A9D51 push eax
    Push(c, c.esi);  // 002A9D52 push esi
    CallAt(c, 0x001EED80, 0x002A9D58);  // 002A9D53 call 0x001EED80
    c.esp = c.esp + 0xCu;  // 002A9D58 add esp, 0x0C
    W8(c.esi + 0x7Fu, uint8_t(0x0u));  // 002A9D5B mov byte ptr [esi+0x7F], 0x00
    c.esi = Pop(c);  // 002A9D5F pop esi
    return Ret(c);  // 002A9D60 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002A9CF0) { decomp::exact::Com_BeginParseSession(ctx); }

// Com_sprintf: vsnprintf (0x001efce2) of the format on the stack and the arguments after it into the buffer in edi of
// the size in esi, then the buffer's last byte made 0; returns what vsnprintf returns, ecx and edx as it leaves them.
// The call goes at the game's own esp: vsnprintf gets the address of the arguments in this function's frame
DECOMP_FUNC(002A9460) {
    const uint32_t r = decomp::CallScratch(0x001EFCE2, {}, {ctx.edi, ctx.esi, decomp::Arg(ctx, 0), ctx.esp + 8});
    decomp::at<uint8_t>(ctx.edi + ctx.esi, uint32_t(-1)) = 0;
    ctx.eax = r;
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
}  // namespace decomp::exact
namespace decomp::exact {
static void Cmd_Wait_f(X86Context& c) {
    if (R32(0x934248u) == 0x2u) {  // 002AAC47 jnz 0x002AAC5D
        c.eax = R32(0x92DF94u);  // 002AAC49 mov eax, [0x0092DF94]
        Push(c, c.eax);  // 002AAC4E push eax
        CallAt(c, 0x001EEB81, 0x002AAC54);  // 002AAC4F call 0x001EEB81
        c.esp = c.esp + 0x4u;  // 002AAC54 add esp, 0x04
        W32(0x929BFCu, c.eax);  // 002AAC57 mov [0x00929BFC], eax
        return Ret(c);  // 002AAC5C ret
    }
    W32(0x929BFCu, 0x1u);  // 002AAC5D mov dword ptr [0x00929BFC], 0x01
    return Ret(c);  // 002AAC67 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AAC40) { decomp::exact::Cmd_Wait_f(ctx); }

namespace decomp::exact {
// Swap_Init: the byte order helpers chosen: the game tests the order on a pushed slot (bytes 1, 0), which on the
// Xbox is always little-endian, and sets the no-swap ones (short, long, 64-bit and float, little and big). The slot
// is popped back into ecx (its low word 1)
static void Swap_Init(X86Context& c) {
    Push(c, c.ecx);  // 002B0140 push ecx
    c.eax = 0x1u;  // 002B0141 mov eax, 0x01
    W8(c.esp, uint8_t((c.eax & 0xFF)));  // 002B0146 mov byte ptr [esp], al
    W8(c.esp + 0x1u, uint8_t(0x0u));  // 002B0149 mov byte ptr [esp+0x01], 0x00
    if (uint32_t(R16(c.esp)) == (c.eax & 0xFFFF)) {  // 002B0152 jnz 0x002B01A6
        W32(0x92F138u, 0x2A97C0u);  // 002B0154 mov dword ptr [0x0092F138], 0x2A97C0
        W32(0x92F134u, 0x2A97B0u);  // 002B015E mov dword ptr [0x0092F134], 0x2A97B0
        W32(0x933E38u, 0x2A9780u);  // 002B0168 mov dword ptr [0x00933E38], 0x2A9780
        W32(0x927DE0u, 0x2A9770u);  // 002B0172 mov dword ptr [0x00927DE0], 0x2A9770
        W32(0x929B10u, 0x2A9710u);  // 002B017C mov dword ptr [0x00929B10], 0x2A9710
        W32(0x929C24u, 0x2A9700u);  // 002B0186 mov dword ptr [0x00929C24], 0x2A9700
        W32(0x934A58u, 0x2A96C0u);  // 002B0190 mov dword ptr [0x00934A58], 0x2A96C0
        W32(0x929B20u, 0x2A96B0u);  // 002B019A mov dword ptr [0x00929B20], 0x2A96B0
        c.ecx = Pop(c);  // 002B01A4 pop ecx
        return Ret(c);  // 002B01A5 ret
    }
    W32(0x92F138u, 0x2A97B0u);  // 002B01A6 mov dword ptr [0x0092F138], 0x2A97B0
    W32(0x92F134u, 0x2A97C0u);  // 002B01B0 mov dword ptr [0x0092F134], 0x2A97C0
    W32(0x933E38u, 0x2A9770u);  // 002B01BA mov dword ptr [0x00933E38], 0x2A9770
    W32(0x927DE0u, 0x2A9780u);  // 002B01C4 mov dword ptr [0x00927DE0], 0x2A9780
    W32(0x929B10u, 0x2A9700u);  // 002B01CE mov dword ptr [0x00929B10], 0x2A9700
    W32(0x929C24u, 0x2A9710u);  // 002B01D8 mov dword ptr [0x00929C24], 0x2A9710
    W32(0x934A58u, 0x2A96B0u);  // 002B01E2 mov dword ptr [0x00934A58], 0x2A96B0
    W32(0x929B20u, 0x2A96C0u);  // 002B01EC mov dword ptr [0x00929B20], 0x2A96C0
    c.ecx = Pop(c);  // 002B01F6 pop ecx
    return Ret(c);  // 002B01F7 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002B0140) { decomp::exact::Swap_Init(ctx); }
// data_p in edi, whether line breaks are allowed in edx
namespace decomp::exact {
static void Com_ParseCommaToken(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x8D4CA0u);  // 002A9A60 mov eax, [0x008D4CA0]
    c.ecx = 0u;  // 002A9A65 xor ecx, ecx
    ua = c.edx;
    Push(c, c.esi);  // 002A9A69 push esi
    c.esi = R32(c.edi);  // 002A9A6A mov esi, [edi]
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 002A9A6C mov byte ptr [eax], cl
    if (ua != 0) goto loc_002A9AC8;  // 002A9A6E jnz 0x002A9AC8
    SetLow8(c.edx, uint32_t(R8(c.esi)));  // 002A9A70 mov dl, byte ptr [esi]
    if ((c.edx & 0xFF) == 0xDu) goto loc_002A9AC6;  // 002A9A75 jz 0x002A9AC6
    if ((c.edx & 0xFF) == 0xAu) goto loc_002A9AC6;  // 002A9A7A jz 0x002A9AC6
loc_002A9A7C:
    c.edx = R32(0x9355D4u);  // 002A9A7C mov edx, [0x009355D4]
    W32(0x92EFECu, c.edx);  // 002A9A82 mov [0x0092EFEC], edx
    SetLow8(c.edx, uint32_t(R8(c.esi)));  // 002A9A88 mov dl, byte ptr [esi]
    ua = (c.edx & 0xFF);
    Push(c, c.ebx);  // 002A9A8C push ebx
    W32(0x9355D4u, c.esi);  // 002A9A8D mov [0x009355D4], esi
    if (ua == 0) goto loc_002A9ABB;  // 002A9A93 jz 0x002A9ABB
    SetLow8(c.ebx, 0x22u);  // 002A9A95 mov bl, 0x22
loc_002A9A97:
    if ((c.edx & 0xFF) == 0x2Cu) goto loc_002A9AFC;  // 002A9A9A jz 0x002A9AFC
    if ((c.edx & 0xFF) == 0xAu) goto loc_002A9AFC;  // 002A9A9F jz 0x002A9AFC
    if ((c.edx & 0xFF) == 0xDu) goto loc_002A9AB3;  // 002A9AA4 jz 0x002A9AB3
    if ((c.edx & 0xFF) == (c.ebx & 0xFF)) goto loc_002A9AD7;  // 002A9AA8 jz 0x002A9AD7
    if (int32_t(c.ecx) >= int32_t(0x7Fu)) goto loc_002A9AB3;  // 002A9AAD jnl 0x002A9AB3
    W8(c.eax + c.ecx * 1, uint8_t((c.edx & 0xFF)));  // 002A9AAF mov byte ptr [eax+ecx*1], dl
    c.ecx = c.ecx + 1u;  // 002A9AB2 inc ecx
loc_002A9AB3:
    SetLow8(c.edx, uint32_t(R8(c.esi + 0x1u)));  // 002A9AB3 mov dl, byte ptr [esi+0x01]
    c.esi = c.esi + 1u;  // 002A9AB6 inc esi
    if ((c.edx & 0xFF) != 0) goto loc_002A9A97;  // 002A9AB9 jnz 0x002A9A97
loc_002A9ABB:
    W32(c.edi, 0x0u);  // 002A9ABB mov dword ptr [edi], 0x00
    W8(c.eax + c.ecx * 1, uint8_t(0x0u));  // 002A9AC1 mov byte ptr [eax+ecx*1], 0x00
    c.ebx = Pop(c);  // 002A9AC5 pop ebx
loc_002A9AC6:
    c.esi = Pop(c);  // 002A9AC6 pop esi
    return Ret(c);  // 002A9AC7 ret
loc_002A9AC8:
    SetLow8(c.edx, uint32_t(R8(c.esi)));  // 002A9AC8 mov dl, byte ptr [esi]
    if ((c.edx & 0xFF) != 0xDu) {  // 002A9ACD jz 0x002A9AD4
        if ((c.edx & 0xFF) != 0xAu) goto loc_002A9A7C;  // 002A9AD2 jnz 0x002A9A7C
    }
    c.esi = c.esi + 1u;  // 002A9AD4 inc esi
    goto loc_002A9AC8;  // 002A9AD5 jmp 0x002A9AC8
loc_002A9AD7:
    c.esi = c.esi + 1u;  // 002A9AD7 inc esi
loc_002A9AD8:
    SetLow8(c.edx, uint32_t(R8(c.esi)));  // 002A9AD8 mov dl, byte ptr [esi]
    if ((c.edx & 0xFF) == (c.ebx & 0xFF)) {  // 002A9ADC jnz 0x002A9AF1
        if (uint32_t(R8(c.esi + 0x1u)) != (c.ebx & 0xFF)) goto loc_002A9AB3;  // 002A9AE1 jnz 0x002A9AB3
        if (int32_t(c.ecx) < int32_t(0x7Fu)) {  // 002A9AE6 jnl 0x002A9AEC
            W8(c.eax + c.ecx * 1, uint8_t((c.ebx & 0xFF)));  // 002A9AE8 mov byte ptr [eax+ecx*1], bl
            c.ecx = c.ecx + 1u;  // 002A9AEB inc ecx
        }
        c.esi = c.esi + 0x2u;  // 002A9AEC add esi, 0x02
        goto loc_002A9AD8;  // 002A9AEF jmp 0x002A9AD8
    }
    if (int32_t(c.ecx) >= int32_t(0x7Fu)) goto loc_002A9AD7;  // 002A9AF4 jnl 0x002A9AD7
    W8(c.eax + c.ecx * 1, uint8_t((c.edx & 0xFF)));  // 002A9AF6 mov byte ptr [eax+ecx*1], dl
    c.ecx = c.ecx + 1u;  // 002A9AF9 inc ecx
    goto loc_002A9AD7;  // 002A9AFA jmp 0x002A9AD7
loc_002A9AFC:
    SetLow8(c.edx, uint32_t(R8(c.esi)));  // 002A9AFC mov dl, byte ptr [esi]
    if ((c.edx & 0xFF) == 0) goto loc_002A9ABB;  // 002A9B00 jz 0x002A9ABB
    if ((c.edx & 0xFF) != 0xAu) {  // 002A9B05 jz 0x002A9B08
        c.esi = c.esi + 1u;  // 002A9B07 inc esi
    }
    W32(c.edi, c.esi);  // 002A9B08 mov [edi], esi
    c.ebx = Pop(c);  // 002A9B0A pop ebx
    W8(c.eax + c.ecx * 1, uint8_t(0x0u));  // 002A9B0B mov byte ptr [eax+ecx*1], 0x00
    c.esi = Pop(c);  // 002A9B0F pop esi
    return Ret(c);  // 002A9B10 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002A9A60) { decomp::exact::Com_ParseCommaToken(ctx); }

// data_p and allowLineBreaks on the stack
DECOMP_FUNC(002B0250) {
    using decomp::Arg;
    ctx.eax = decomp::COM_ParseExt(ctx, Arg(ctx, 0), Arg(ctx, 1), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the string in ecx, the key in edi
DECOMP_FUNC(002B8F50) {
    ctx.eax = decomp::Info_ValueForKey(ctx, ctx.ecx, ctx.edi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}
// the socket in eax, msg in ebx, from on the stack
namespace decomp::exact {
// NET_GetLoopPacket: the loopback queue of a socket (0x00928590, 0x93c bytes each: one message's data +0, its length
// +0x930, the read and sent counts +0x934, +0x938) read: the read count brought to at most one behind the sent one,
// and when a message is waiting its data copied into msg (data +4, size +0xc) and from set to a loopback address
// (type 2, the rest cleared). ecx and edx as the game leaves them
static void NET_GetLoopPacket(X86Context& c) {
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x93Cu));  // 002AA1C0 imul eax, eax, 0x93C
    c.eax = c.eax + 0x928590u;  // 002AA1C6 add eax, 0x928590
    c.ecx = R32(c.eax + 0x938u);  // 002AA1CB mov ecx, [eax+0x938]
    Push(c, c.ebp);  // 002AA1D1 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 002AA1D2 mov ebp, [esp+0x08]
    Push(c, c.edi);  // 002AA1D6 push edi
    c.edi = R32(c.eax + 0x934u);  // 002AA1D7 mov edi, [eax+0x934]
    c.edx = c.ecx;  // 002AA1DD mov edx, ecx
    c.edx = c.edx - c.edi;  // 002AA1DF sub edx, edi
    if (int32_t(c.edx) > int32_t(0x1u)) {  // 002AA1E4 jle 0x002AA1EF
        c.edx = c.ecx - 0x1u;  // 002AA1E6 lea edx, [ecx-0x01]
        W32(c.eax + 0x934u, c.edx);  // 002AA1E9 mov [eax+0x934], edx
    }
    c.edx = R32(c.eax + 0x934u);  // 002AA1EF mov edx, [eax+0x934]
    if (int32_t(c.edx) >= int32_t(c.ecx)) {  // 002AA1F7 jl 0x002AA1FE
        c.edi = Pop(c);  // 002AA1F9 pop edi
        c.eax = 0u;  // 002AA1FA xor eax, eax
        c.ebp = Pop(c);  // 002AA1FC pop ebp
        return Ret(c);  // 002AA1FD ret
    }
    c.edx = c.edx + 1u;  // 002AA1FE inc edx
    W32(c.eax + 0x934u, c.edx);  // 002AA1FF mov [eax+0x934], edx
    c.ecx = R32(c.eax + 0x930u);  // 002AA205 mov ecx, [eax+0x930]
    c.edi = R32(c.ebx + 0x4u);  // 002AA20B mov edi, [ebx+0x04]
    c.edx = c.ecx;  // 002AA20E mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 002AA210 shr ecx, 0x02
    Push(c, c.esi);  // 002AA213 push esi
    c.esi = c.eax;  // 002AA214 mov esi, eax
    x86_rep_movs(c, kernel::g_base, 4);  // 002AA216 rep movsd
    c.ecx = c.edx;  // 002AA218 mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 002AA21A and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 002AA21D rep movsb
    c.eax = R32(c.eax + 0x930u);  // 002AA21F mov eax, [eax+0x930]
    W32(c.ebx + 0xCu, c.eax);  // 002AA225 mov [ebx+0x0C], eax
    c.ecx = 0u;  // 002AA228 xor ecx, ecx
    c.edx = c.ebp;  // 002AA22A mov edx, ebp
    W32(c.edx, c.ecx);  // 002AA22C mov [edx], ecx
    W32(c.edx + 0x4u, c.ecx);  // 002AA22E mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.ecx);  // 002AA231 mov [edx+0x08], ecx
    W32(c.edx + 0xCu, c.ecx);  // 002AA234 mov [edx+0x0C], ecx
    c.esi = Pop(c);  // 002AA237 pop esi
    W32(c.edx + 0x10u, c.ecx);  // 002AA238 mov [edx+0x10], ecx
    c.edi = Pop(c);  // 002AA23B pop edi
    W32(c.ebp, 0x2u);  // 002AA23C mov dword ptr [ebp], 0x02
    c.eax = 0x1u;  // 002AA243 mov eax, 0x01
    c.ebp = Pop(c);  // 002AA248 pop ebp
    return Ret(c);  // 002AA249 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA1C0) { decomp::exact::NET_GetLoopPacket(ctx); }

// Cvar_Update: the vmCvar in ebx
DECOMP_FUNC(00296EC0) {
    decomp::Cvar_Update(ctx, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// Cvar_SetByVmIndex: the value text in eax, the vmCvar on the stack
namespace decomp::exact {
// Cvar_SetByVmIndex: the vmCvar's cvar set to value (Cvar_Set2 0x0029c030, forced) and the vmCvar updated
static void Cvar_SetByVmIndex(X86Context& c) {
    Push(c, c.ebx);  // 0029FE40 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0029FE41 mov ebx, [esp+0x08]
    c.ecx = R32(c.ebx);  // 0029FE45 mov ecx, [ebx]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x2Cu));  // 0029FE47 imul ecx, ecx, 0x2C
    c.edx = R32(c.ecx + 0x940A10u);  // 0029FE4A mov edx, [ecx+0x940A10]
    Push(c, 0x1u);  // 0029FE50 push 0x01
    Push(c, c.eax);  // 0029FE52 push eax
    Push(c, c.edx);  // 0029FE53 push edx
    CallAt(c, 0x0029C030, 0x0029FE59);  // 0029FE54 call 0x0029C030
    c.esp = c.esp + 0xCu;  // 0029FE59 add esp, 0x0C
    CallAt(c, 0x00296EC0, 0x0029FE61);  // 0029FE5C call 0x00296EC0
    c.ebx = Pop(c);  // 0029FE61 pop ebx
    return Ret(c);  // 0029FE62 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029FE40) { decomp::exact::Cvar_SetByVmIndex(ctx); }

// Cvar_SetValue: the name and the value on the stack
namespace decomp::exact {
// st(i) of the x87 stack
[[maybe_unused]] static inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
static void Cvar_SetValue(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 0029FDD0 movss xmm0, dword ptr [esp+0x08]
    c.esp = c.esp - 0x20u;  // 0029FDD6 sub esp, 0x20
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0029FDD9 cvttss2si ecx, xmm0
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 0029FDDD cvtsi2ss xmm1, ecx
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    Push(c, c.esi);  // 0029FDE4 push esi
    SetHigh8(c.eax, LahfOf(fa, fb));  // 0029FDE5 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    Push(c, c.edi);  // 0029FDE9 push edi
    c.edi = c.esp + 0x8u;  // 0029FDEA lea edi, [esp+0x08]
    c.esi = 0x20u;  // 0029FDEE mov esi, 0x20
    if (!EvenParity(ua & ub)) {  // 0029FDF3 jp 0x0029FE05
        Push(c, c.ecx);  // 0029FDF5 push ecx
        Push(c, 0x82DED4u);  // 0029FDF6 push 0x82DED4
        CallAt(c, 0x002A9460, 0x0029FE00);  // 0029FDFB call 0x002A9460
        c.esp = c.esp + 0x8u;  // 0029FE00 add esp, 0x08
        goto loc_0029FE1C;  // 0029FE03 jmp 0x0029FE1C
    }
    x87_push(c, double(F(c.esp + 0x30u)));  // 0029FE05 fld [esp+0x30]
    c.esp = c.esp - 0x8u;  // 0029FE09 sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0029FE0C fstp [esp]
    Push(c, 0x8325B4u);  // 0029FE0F push 0x8325B4
    CallAt(c, 0x002A9460, 0x0029FE19);  // 0029FE14 call 0x002A9460
    c.esp = c.esp + 0xCu;  // 0029FE19 add esp, 0x0C
loc_0029FE1C:
    c.ecx = R32(c.esp + 0x2Cu);  // 0029FE1C mov ecx, [esp+0x2C]
    Push(c, 0x1u);  // 0029FE20 push 0x01
    c.eax = c.esp + 0xCu;  // 0029FE22 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0029FE26 push eax
    Push(c, c.ecx);  // 0029FE27 push ecx
    CallAt(c, 0x0029C030, 0x0029FE2D);  // 0029FE28 call 0x0029C030
    c.esp = c.esp + 0xCu;  // 0029FE2D add esp, 0x0C
    c.edi = Pop(c);  // 0029FE30 pop edi
    c.esi = Pop(c);  // 0029FE31 pop esi
    c.esp = c.esp + 0x20u;  // 0029FE32 add esp, 0x20
    return Ret(c);  // 0029FE35 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029FDD0) { decomp::exact::Cvar_SetValue(ctx); }

// Info_RemoveKey: the string in eax, the key in ebx
DECOMP_FUNC(002A9240) {
    decomp::Info_RemoveKey(ctx.eax, ctx.ebx, 0x008337E0);
    decomp::ReturnCdecl(ctx);
}

// Info_RemoveKey_Big: the string in ecx, the key in ebx
DECOMP_FUNC(002A9140) {
    decomp::Info_RemoveKey(ctx.ecx, ctx.ebx, 0x008337B4);
    decomp::ReturnCdecl(ctx);
}

// the name in esi; the list and its count on the stack; the new count in eax
DECOMP_FUNC(0029A810) {
    ctx.eax = decomp::FS_AddFileToList(ctx.esi, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// ---- from qcommon_cmd.cpp ----
// The common engine's command line and commands: the command line split into lines, its "set" lines run as cvars
// and the rest added to the command buffer, the safe-mode lines, the cvar restart, the event queue's push, a file
// name's base, the vstr command, the parser's next token on the line, and the server's cheat commands (god, noclip,
// notarget, ufo, where, setspawnpt); the command, cvar, network channel and localization setup, and a file list
// freed.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kPathBaseName = 0x00044500;   // Path_BaseName(dest, length out, path, size, strip)
constexpr uint32_t kFixedStrCopy = 0x00044370;   // FixedStr_Copy(dest, length out, max, src, length)
constexpr uint32_t kStricmpn = 0x000441C0;       // Q_stricmpn(a, b, n)
constexpr uint32_t kCvarFindVar = 0x00299710;    // Cvar_FindVar(name)
constexpr uint32_t kCvarSet2 = 0x0029C030;       // Cvar_Set2(name, value, force)
constexpr uint32_t kCvarGet = 0x0029C2D0;        // Cvar_Get(name, default, flags)
constexpr uint32_t kVa = 0x002A93D0;             // va(format, ...)
constexpr uint32_t kTokenize = 0x002AA8B0;       // Cmd_TokenizeString(eax text; 0)
constexpr uint32_t kCbufInsertText = 0x002AAB40; // Cbuf_InsertText(eax text)

constexpr uint32_t kEmpty_qcommon_cmd = 0x0082DFEB;          // ""
constexpr uint32_t kSet = 0x00837D70;            // "set"
constexpr uint32_t kCvarRestart = 0x00837D74;    // "cvar_restart"
constexpr uint32_t kNewline = 0x0082D288;        // "\n"

constexpr uint32_t kConsoleLines = 0x0093FCF8;   // com_consoleLines: 0x20 line pointers
constexpr uint32_t kNumConsoleLines = 0x009403E0;
constexpr uint32_t kCmdArgc = 0x00934248;
constexpr uint32_t kCmdArgv = 0x0092DF90;
constexpr uint32_t kCmdTextData = 0x00935328;    // cmd_text: data, maxsize, cursize
constexpr uint32_t kCmdTextMax = 0x0093532C;
constexpr uint32_t kCmdTextSize = 0x00935330;
constexpr uint32_t kCvarVars = 0x0093FCEC;       // cvar_vars: the first cvar (next at +0x24)
constexpr uint32_t kEventQueue = 0x00940400;     // com_pushedEvents: 0x40 events of 0x18 bytes
constexpr uint32_t kEventHead = 0x0095F588;
constexpr uint32_t kEventTail = 0x0095F58C;
constexpr uint32_t kEventOverflowed = 0x0098AD44;

uint32_t Argv(uint32_t i) { return title_global<uint32_t>(kCmdArgv + i * 4); }
uint32_t Argc() { return title_global<uint32_t>(kCmdArgc); }
uint32_t Lo8(uint32_t reg, uint8_t b) { return (reg & ~0xFFu) | b; }
}  // namespace

// Com_AddStartupCommands: every console line that is not empty added to the command buffer with a newline (each
// part only when it fits); returns whether any of them is not a "set" line. ecx and edx as the game leaves them
uint32_t Com_AddStartupCommands() {
    X86Context& ctx = *t_ctx;
    uint32_t ecx = title_global<uint32_t>(kNumConsoleLines), edx = ctx.edx;
    uint32_t added = 0;
    for (uint32_t i = 0; int32_t(i) < int32_t(title_global<uint32_t>(kNumConsoleLines)); i++) {
        const uint32_t line = title_global<uint32_t>(kConsoleLines + i * 4);
        if (line == 0 || at<uint8_t>(line, 0) == 0) continue;
        if (CallScratch(kStricmpn, {}, {line, kSet, 3}) != 0) added = 1;
        uint32_t len = 0;
        while (at<uint8_t>(line + len, 0)) len++;
        const uint32_t data = title_global<uint32_t>(kCmdTextData);
        edx = title_global<uint32_t>(kCmdTextSize);
        if (int32_t(edx + len) < int32_t(title_global<uint32_t>(kCmdTextMax))) {
            for (uint32_t k = 0; k < len; k++) at<uint8_t>(data + edx, k) = at<uint8_t>(line, k);
            edx += len;
            title_global<uint32_t>(kCmdTextSize) = edx;
        }
        ecx = title_global<uint32_t>(kCmdTextMax);
        if (int32_t(edx + 1) < int32_t(ecx)) {
            ecx = Lo8(ecx, title_global<uint8_t>(kNewline));
            at<uint8_t>(data + edx, 0) = uint8_t(ecx);
            title_global<uint32_t>(kCmdTextSize) = edx + 1;
        }
    }
    ctx.ecx = ecx, ctx.edx = edx;
    return added;
}

// Com_PushEvent: an event (0x18 bytes) copied into the pushed-event queue; when the queue is full the oldest is
// dropped (its data freed) and the overflow flag set, else the flag is cleared. eax the new head, ecx and edx the
// event's last two words
void Com_PushEvent(uint32_t event) {
    X86Context& ctx = *t_ctx;
    const uint32_t head = title_global<uint32_t>(kEventHead);
    const uint32_t slot = kEventQueue + (head & 0x3F) * 0x18;
    if (int32_t(head - title_global<uint32_t>(kEventTail)) >= 0x40) {
        if (title_global<uint32_t>(kEventOverflowed) == 0) title_global<uint32_t>(kEventOverflowed) = 1;
        if (const uint32_t data = at<uint32_t>(slot, 0x14)) CallScratch(kZFree, {}, {data});
        title_global<uint32_t>(kEventTail)++;
    } else {
        title_global<uint32_t>(kEventOverflowed) = 0;
    }
    for (uint32_t o = 0; o < 0x18; o += 4) at<uint32_t>(slot, o) = at<uint32_t>(event, o);
    ctx.ecx = at<uint32_t>(event, 0x10);
    ctx.edx = at<uint32_t>(event, 0x14);
    ctx.eax = title_global<uint32_t>(kEventHead) + 1;
    title_global<uint32_t>(kEventHead) = ctx.eax;
}

// Cvar_Restart_f: every cvar not flagged 0x450 reset: one the user created (0x80) unlinked and its name, value,
// latched and reset strings freed (its name cleared), any other set back to its reset value (forced). eax, ecx and
// edx as the game leaves them
void Cvar_Restart_f() {
    X86Context& ctx = *t_ctx;
    uint32_t prev = kCvarVars;
    for (uint32_t var = title_global<uint32_t>(kCvarVars); var != 0; var = at<uint32_t>(prev, 0)) {
        ctx.eax = at<uint32_t>(var, 0x10);
        if (ctx.eax & 0x450) {
            prev = var + 0x24;
        } else if (ctx.eax & 0x80) {
            at<uint32_t>(prev, 0) = at<uint32_t>(var, 0x24);
            for (const uint32_t o : {0x00u, 0x04u, 0x0Cu, 0x08u}) {
                ctx.eax = at<uint32_t>(var, o);
                if (ctx.eax) CallScratch(kZFree, {}, {ctx.eax});
            }
            at<uint32_t>(var, 0) = 0;
        } else {
            ctx.ecx = at<uint32_t>(var, 0x08);
            ctx.edx = at<uint32_t>(var, 0x00);
            CallScratch(kCvarSet2, {}, {ctx.edx, ctx.ecx, 1});
            prev = var + 0x24;
        }
    }
}

// Cmd_Vstr_f: "vstr name": the cvar's value (empty when there is none) with a newline put in front of the command
// buffer
void Cmd_Vstr_f() {
    if (Argc() != 2) return;
    const uint32_t var = CallScratch(kCvarFindVar, {}, {Argv(1)});
    const uint32_t text = CallScratch(kVa, {}, {0x008325CC, var == 0 ? kEmpty_qcommon_cmd : at<uint32_t>(var, 4)});
    CallScratch(kCbufInsertText, {{&X86Context::eax, text}}, {});
}
namespace {
constexpr uint32_t kCmdAddCommand = 0x002BA5C0;  // Cmd_AddCommand(name, function)
}  // namespace

// Cmd_Init: the command system's own commands (cmdlist, exec, vstr, echo, wait)
void Cmd_Init() {
    CallScratch(kCmdAddCommand, {}, {0x00833CA8, 0x002AA870});
    CallScratch(kCmdAddCommand, {}, {0x00833CA0, 0x002CAE20});
    CallScratch(kCmdAddCommand, {}, {0x00833C98, 0x002C0D30});
    CallScratch(kCmdAddCommand, {}, {0x00833C90, 0x002AAAD0});
    CallScratch(kCmdAddCommand, {}, {0x00833C88, 0x002AAC40});
}

// FS_FreeFileList: a file list's names freed, then the list
void FS_FreeFileList(uint32_t list) {
    if (list == 0) return;
    for (uint32_t p = list; at<uint32_t>(p, 0) != 0; p += 4) CallScratch(kZFree, {}, {at<uint32_t>(p, 0)});
    CallScratch(kZFree, {}, {list});
}
}  // namespace

// the source in eax, the destination in esi, the strip flag on the stack (removed on return)
namespace decomp::exact {
// FixedStr_BaseName: the base name of a 0x80-byte fixed string (its length in its last byte) into another one (the
// extension stripped when strip is set), through Path_BaseName and FixedStr_Copy into a stem in the game's frame;
// returns dest. ecx as the copy leaves it, edx's low byte the copied length
static void FixedStr_BaseName(X86Context& c) {
    c.esp = c.esp - 0x88u;  // 0001F040 sub esp, 0x88
    c.edx = uint32_t(R8(c.eax + 0x7Fu));  // 0001F046 movzx edx, byte ptr [eax+0x7F]
    SetLow8(c.ecx, 0u);  // 0001F04A xor cl, cl
    W8(c.esp + 0x87u, uint8_t((c.ecx & 0xFF)));  // 0001F04C mov byte ptr [esp+0x87], cl
    W8(c.esp + 0x8u, uint8_t((c.ecx & 0xFF)));  // 0001F053 mov byte ptr [esp+0x08], cl
    c.ecx = R32(c.esp + 0x8Cu);  // 0001F057 mov ecx, [esp+0x8C]
    Push(c, c.ecx);  // 0001F05E push ecx
    Push(c, c.edx);  // 0001F05F push edx
    Push(c, c.eax);  // 0001F060 push eax
    c.eax = c.esp + 0x10u;  // 0001F061 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0001F065 push eax
    c.ecx = c.esp + 0x18u;  // 0001F066 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0001F06A push ecx
    CallAt(c, 0x00044500, 0x0001F070);  // 0001F06B call 0x00044500
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x18u)));  // 0001F070 mov al, byte ptr [esp+0x18]
    c.edx = (c.eax & 0xFF);  // 0001F074 movzx edx, al
    Push(c, c.edx);  // 0001F077 push edx
    W8(c.esp + 0x9Fu, uint8_t((c.eax & 0xFF)));  // 0001F078 mov byte ptr [esp+0x9F], al
    c.eax = c.esp + 0x20u;  // 0001F07F lea eax, [esp+0x20]
    Push(c, c.eax);  // 0001F083 push eax
    Push(c, 0x7Fu);  // 0001F084 push 0x7F
    c.ecx = c.esp + 0x20u;  // 0001F086 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0001F08A push ecx
    Push(c, c.esi);  // 0001F08B push esi
    CallAt(c, 0x00044370, 0x0001F091);  // 0001F08C call 0x00044370
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x28u)));  // 0001F091 mov dl, byte ptr [esp+0x28]
    W8(c.esi + 0x7Fu, uint8_t((c.edx & 0xFF)));  // 0001F095 mov byte ptr [esi+0x7F], dl
    c.eax = c.esi;  // 0001F098 mov eax, esi
    c.esp = c.esp + 0xB0u;  // 0001F09A add esp, 0xB0
    return Ret(c, 0x4);  // 0001F0A0 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(0001F040) { decomp::exact::FixedStr_BaseName(ctx); }

// the command line in eax
namespace decomp::exact {
// Com_ParseCommandLine: the command line split into console lines at each '+' or newline (each made a 0 and the
// next line starting after it), at most 0x20 lines. eax, ecx and edx as the game's loop leaves them
static void Com_ParseCommandLine(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    W32(0x93FCF8u, c.eax);  // 002938A0 mov [0x0093FCF8], eax
    ua = uint32_t(R8(c.eax)); ub = 0x0u;
    c.edx = 0x1u;  // 002938A8 mov edx, 0x01
    W32(0x9403E0u, c.edx);  // 002938AD mov [0x009403E0], edx
    if (ua == ub) goto loc_002938E2;  // 002938B3 jz 0x002938E2
loc_002938B5:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002938B5 mov cl, byte ptr [eax]
    if ((c.ecx & 0xFF) != 0x2Bu) {  // 002938BA jz 0x002938C1
        if ((c.ecx & 0xFF) != 0xAu) goto loc_002938D4;  // 002938BF jnz 0x002938D4
    }
    if (c.edx == 0x20u) goto loc_002938DC;  // 002938C4 jz 0x002938DC
    c.ecx = c.eax + 0x1u;  // 002938C6 lea ecx, [eax+0x01]
    W32(c.edx * 4 + 0x93FCF8u, c.ecx);  // 002938C9 mov [edx*4+0x93FCF8], ecx
    c.edx = c.edx + 1u;  // 002938D0 inc edx
    W8(c.eax, uint8_t(0x0u));  // 002938D1 mov byte ptr [eax], 0x00
loc_002938D4:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 002938D4 mov cl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 002938D7 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002938B5;  // 002938DA jnz 0x002938B5
loc_002938DC:
    W32(0x9403E0u, c.edx);  // 002938DC mov [0x009403E0], edx
loc_002938E2:
    return Ret(c);  // 002938E2 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002938A0) { decomp::exact::Com_ParseCommandLine(ctx); }

DECOMP_FUNC(002970C0) {
    ctx.eax = decomp::Com_AddStartupCommands();
    decomp::ReturnCdecl(ctx);
}

// the event in edi
DECOMP_FUNC(00299800) {
    decomp::Com_PushEvent(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
// Com_StartupVariable: every "set name value" console line run as Cvar_Set2 (forced), its cvar then flagged as
// set by the user (0x80); with a name to match, only that cvar's lines. eax the line count, ecx and edx as the
// game's compares and calls leave them
static void Com_StartupVariable(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x9403E0u);  // 0029E930 mov eax, [0x009403E0]
    Push(c, c.ebx);  // 0029E935 push ebx
    c.ebx = 0u;  // 0029E936 xor ebx, ebx
    if (int32_t(c.eax) <= 0) goto loc_0029EA12;  // 0029E93A jle 0x0029EA12
    Push(c, c.ebp);  // 0029E940 push ebp
    Push(c, c.esi);  // 0029E941 push esi
    Push(c, c.edi);  // 0029E942 push edi
    goto loc_0029E950;  // 0029E943 jmp 0x0029E950
loc_0029E950:
    c.eax = R32(c.ebx * 4 + 0x93FCF8u);  // 0029E950 mov eax, [ebx*4+0x93FCF8]
    Push(c, 0x0u);  // 0029E957 push 0x00
    CallAt(c, 0x002AA8B0, 0x0029E95E);  // 0029E959 call 0x002AA8B0
    c.ebp = R32(0x934248u);  // 0029E95E mov ebp, [0x00934248]
    c.esp = c.esp + 0x4u;  // 0029E964 add esp, 0x04
    ua = c.ebp;
    c.esi = 0x82DFEBu;  // 0029E969 mov esi, 0x82DFEB
    if (int32_t(ua) != 0) {  // 0029E96E jbe 0x0029E976
        c.esi = R32(0x92DF90u);  // 0029E970 mov esi, [0x0092DF90]
    }
    c.edi = 0x837D70u;  // 0029E976 mov edi, 0x837D70
    c.ecx = 0x4u;  // 0029E97B mov ecx, 0x04
    c.eax = 0u;  // 0029E980 xor eax, eax
    ua = c.eax;
    do {  // repe cmpsb
        ua = uint32_t(R8(c.esi++)) ^ uint32_t(R8(c.edi++)), c.ecx--;
    } while (ua == 0 && c.ecx != 0);
    if (ua != 0) goto loc_0029EA01;  // 0029E984 jnz 0x0029EA01
    ua = c.ebp; ub = 0x1u;
    c.edi = 0x82DFEBu;  // 0029E989 mov edi, 0x82DFEB
    if (ua > ub) {  // 0029E98E jbe 0x0029E996
        c.edi = R32(0x92DF94u);  // 0029E990 mov edi, [0x0092DF94]
    }
    c.esi = R32(c.esp + 0x14u);  // 0029E996 mov esi, [esp+0x14]
    if (c.esi == 0) goto loc_0029E9CD;  // 0029E99C jz 0x0029E9CD
    c.eax = c.edi;  // 0029E99E mov eax, edi
loc_0029E9A0:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 0029E9A0 mov dl, byte ptr [eax]
    SetLow8(c.ecx, (c.edx & 0xFF));  // 0029E9A2 mov cl, dl
    ub = uint32_t(R8(c.esi));
    if ((c.edx & 0xFF) != ub) goto loc_0029E9C4;  // 0029E9A6 jnz 0x0029E9C4
    if ((c.ecx & 0xFF) != 0) {  // 0029E9AA jz 0x0029E9C0
        SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 0029E9AC mov dl, byte ptr [eax+0x01]
        SetLow8(c.ecx, (c.edx & 0xFF));  // 0029E9AF mov cl, dl
        ub = uint32_t(R8(c.esi + 0x1u));
        if ((c.edx & 0xFF) != ub) goto loc_0029E9C4;  // 0029E9B4 jnz 0x0029E9C4
        c.eax = c.eax + 0x2u;  // 0029E9B6 add eax, 0x02
        c.esi = c.esi + 0x2u;  // 0029E9B9 add esi, 0x02
        if ((c.ecx & 0xFF) != 0) goto loc_0029E9A0;  // 0029E9BE jnz 0x0029E9A0
    }
    c.eax = 0u;  // 0029E9C0 xor eax, eax
    goto loc_0029E9C9;  // 0029E9C2 jmp 0x0029E9C9
loc_0029E9C4:
    c.eax = (c.edx & 0xFF) < ub ? 0xFFFFFFFFu : 1u;  // sbb eax, eax; sbb eax, 0xFFFFFFFF
loc_0029E9C9:
    if (c.eax != 0) goto loc_0029EA01;  // 0029E9CB jnz 0x0029EA01
loc_0029E9CD:
    ua = c.ebp; ub = 0x2u;
    c.eax = 0x82DFEBu;  // 0029E9D0 mov eax, 0x82DFEB
    if (ua > ub) {  // 0029E9D5 jbe 0x0029E9DC
        c.eax = R32(0x92DF98u);  // 0029E9D7 mov eax, [0x0092DF98]
    }
    Push(c, 0x1u);  // 0029E9DC push 0x01
    Push(c, c.eax);  // 0029E9DE push eax
    Push(c, c.edi);  // 0029E9DF push edi
    CallAt(c, 0x0029C030, 0x0029E9E5);  // 0029E9E0 call 0x0029C030
    Push(c, 0x0u);  // 0029E9E5 push 0x00
    Push(c, 0x82DFEBu);  // 0029E9E7 push 0x82DFEB
    Push(c, c.edi);  // 0029E9EC push edi
    CallAt(c, 0x0029C2D0, 0x0029E9F2);  // 0029E9ED call 0x0029C2D0
    c.ecx = R32(c.eax + 0x10u);  // 0029E9F2 mov ecx, [eax+0x10]
    c.esp = c.esp + 0x18u;  // 0029E9F5 add esp, 0x18
    c.ecx = c.ecx | 0x80u;  // 0029E9F8 or ecx, 0x80
    W32(c.eax + 0x10u, c.ecx);  // 0029E9FE mov [eax+0x10], ecx
loc_0029EA01:
    c.eax = R32(0x9403E0u);  // 0029EA01 mov eax, [0x009403E0]
    c.ebx = c.ebx + 1u;  // 0029EA06 inc ebx
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_0029E950;  // 0029EA09 jl 0x0029E950
    c.edi = Pop(c);  // 0029EA0F pop edi
    c.esi = Pop(c);  // 0029EA10 pop esi
    c.ebp = Pop(c);  // 0029EA11 pop ebp
loc_0029EA12:
    c.ebx = Pop(c);  // 0029EA12 pop ebx
    return Ret(c);  // 0029EA13 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029E930) { decomp::exact::Com_StartupVariable(ctx); }

DECOMP_FUNC(0029FC30) {
    decomp::Cvar_Restart_f();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C0D30) {
    decomp::Cmd_Vstr_f();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002D1460) {
    decomp::Cmd_Init();
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
// Cvar_Init: the cvar commands (toggle, set, sets, seta, reset, cvarlist, cvar_restart)
static void Cvar_Init(X86Context& c) {
    Push(c, 0x29E4D0u);  // 002A23B0 push 0x29E4D0
    Push(c, 0x837A64u);  // 002A23B5 push 0x837A64
    CallAt(c, 0x002BA5C0, 0x002A23BF);  // 002A23BA call 0x002BA5C0
    Push(c, 0x29E3D0u);  // 002A23BF push 0x29E3D0
    Push(c, 0x837D70u);  // 002A23C4 push 0x837D70
    CallAt(c, 0x002BA5C0, 0x002A23CE);  // 002A23C9 call 0x002BA5C0
    Push(c, 0x29FD20u);  // 002A23CE push 0x29FD20
    Push(c, 0x837A5Cu);  // 002A23D3 push 0x837A5C
    CallAt(c, 0x002BA5C0, 0x002A23DD);  // 002A23D8 call 0x002BA5C0
    Push(c, 0x29FCE0u);  // 002A23DD push 0x29FCE0
    Push(c, 0x837A54u);  // 002A23E2 push 0x837A54
    CallAt(c, 0x002BA5C0, 0x002A23EC);  // 002A23E7 call 0x002BA5C0
    Push(c, 0x29E380u);  // 002A23EC push 0x29E380
    Push(c, 0x837A48u);  // 002A23F1 push 0x837A48
    CallAt(c, 0x002BA5C0, 0x002A23FB);  // 002A23F6 call 0x002BA5C0
    Push(c, 0x29FCC0u);  // 002A23FB push 0x29FCC0
    Push(c, 0x837A40u);  // 002A2400 push 0x837A40
    CallAt(c, 0x002BA5C0, 0x002A240A);  // 002A2405 call 0x002BA5C0
    Push(c, 0x29FC30u);  // 002A240A push 0x29FC30
    Push(c, 0x837D74u);  // 002A240F push 0x837D74
    CallAt(c, 0x002BA5C0, 0x002A2419);  // 002A2414 call 0x002BA5C0
    c.esp = c.esp + 0x38u;  // 002A2419 add esp, 0x38
    return Ret(c);  // 002A241C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002A23B0) { decomp::exact::Cvar_Init(ctx); }

DECOMP_FUNC(002979F0) {
    decomp::FS_FreeFileList(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// ---- from qcommon_core.cpp ----
// The common engine's memory: the zone heaps (aligned allocations, frees, the current heap, its fallbacks and the level
// heaps), the handle pools (fixed arrays of items handed out by handle), and the open files' and file requests'
// records looked up by handle (a file's record, driver data, size and device bit, a request's status), the file
// devices by bit, a string appended within a bound and the forward vector of angles; also the std library's fill,
// copy and erase of words, a 256-handle table's free, a name map's node, the string-keyed maps' lower and upper
// bounds, a block's tail cleared and a vector turned by a physics body; a heap set up (also over zone memory) and its
// region detached, the small heaps' setup, free and destroy, the aligned allocator's hooks, a colour scaled,
// clamped and packed, and the current heap's summary.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

}  // namespace

// HandlePool_First: the handle of the first item in use
uint32_t HandlePool_First(uint32_t pool) { return at<uint32_t>(at<uint32_t>(pool, 0x10), 8); }

}  // namespace

// Z_MallocDebug: Z_Malloc (0x00042cb0); the size on the stack
DECOMP_FUNC(00042C20) {
    ctx.eax = decomp::Call(0x00042CB0, {decomp::Arg(ctx, 0)});
    decomp::ReturnCdecl(ctx);
}

// the pool on the stack
namespace decomp::exact {
static void HandlePool_First(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000CB5E0 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0x10u);  // 000CB5E4 mov ecx, [eax+0x10]
    c.eax = R32(c.ecx + 0x8u);  // 000CB5E7 mov eax, [ecx+0x08]
    return Ret(c);  // 000CB5EA ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000CB5E0) { decomp::exact::HandlePool_First(ctx); }

// the pool and the handle on the stack
namespace decomp::exact {
// HandlePool_Next: the handle of the item in use after handle's, -1 when handle is not a live one
static void HandlePool_Next(X86Context& c) {
    Push(c, c.esi);  // 000CB600 push esi
    c.esi = R32(c.esp + 0xCu);  // 000CB601 mov esi, [esp+0x0C]
    if (int32_t(c.esi) < 0) goto loc_000CB62D;  // 000CB607 js 0x000CB62D
    c.edx = R32(c.esp + 0x8u);  // 000CB609 mov edx, [esp+0x08]
    c.ecx = R32(c.edx + 0x24u);  // 000CB60D mov ecx, [edx+0x24]
    c.eax = R32(c.edx + 0x20u);  // 000CB610 mov eax, [edx+0x20]
    c.ecx = c.ecx & c.esi;  // 000CB613 and ecx, esi
    if (c.ecx >= c.eax) goto loc_000CB62D;  // 000CB617 jnb 0x000CB62D
    c.eax = R32(c.edx + 0x1Cu);  // 000CB619 mov eax, [edx+0x1C]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.ecx));  // 000CB61C imul eax, ecx
    c.eax = c.eax + R32(c.edx);  // 000CB61F add eax, [edx]
    if (c.esi != R32(c.eax + 0x8u)) goto loc_000CB62D;  // 000CB624 jnz 0x000CB62D
    c.eax = R32(c.eax);  // 000CB626 mov eax, [eax]
    c.eax = R32(c.eax + 0x8u);  // 000CB628 mov eax, [eax+0x08]
    c.esi = Pop(c);  // 000CB62B pop esi
    return Ret(c);  // 000CB62C ret
loc_000CB62D:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000CB62D or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 000CB630 pop esi
    return Ret(c);  // 000CB631 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000CB600) { decomp::exact::HandlePool_Next(ctx); }

// the pool and the handle on the stack
namespace decomp::exact {
// HandlePool_Resolve: a live handle's index in the items, -1 when it is not live
static void HandlePool_Resolve(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 000CB440 push esi
    c.esi = R32(c.esp + 0xCu);  // 000CB441 mov esi, [esp+0x0C]
    ua = c.esi;
    Push(c, c.edi);  // 000CB447 push edi
    if (int32_t(ua) < 0) goto loc_000CB470;  // 000CB448 js 0x000CB470
    c.edx = R32(c.esp + 0xCu);  // 000CB44A mov edx, [esp+0x0C]
    c.edi = R32(c.edx + 0x24u);  // 000CB44E mov edi, [edx+0x24]
    c.eax = R32(c.edx + 0x20u);  // 000CB451 mov eax, [edx+0x20]
    c.ecx = c.edi;  // 000CB454 mov ecx, edi
    c.ecx = c.ecx & c.esi;  // 000CB456 and ecx, esi
    if (c.ecx >= c.eax) goto loc_000CB470;  // 000CB45A jnb 0x000CB470
    c.eax = R32(c.edx + 0x1Cu);  // 000CB45C mov eax, [edx+0x1C]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.ecx));  // 000CB45F imul eax, ecx
    c.eax = c.eax + R32(c.edx);  // 000CB462 add eax, [edx]
    c.eax = R32(c.eax + 0x8u);  // 000CB464 mov eax, [eax+0x08]
    if (c.esi != c.eax) goto loc_000CB470;  // 000CB469 jnz 0x000CB470
    c.eax = c.eax & c.edi;  // 000CB46B and eax, edi
    c.edi = Pop(c);  // 000CB46D pop edi
    c.esi = Pop(c);  // 000CB46E pop esi
    return Ret(c);  // 000CB46F ret
loc_000CB470:
    c.edi = Pop(c);  // 000CB470 pop edi
    c.eax = c.eax | 0xFFFFFFFFu;  // 000CB471 or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 000CB474 pop esi
    return Ret(c);  // 000CB475 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000CB440) { decomp::exact::HandlePool_Resolve(ctx); }

// ---- from qcommon_cvar.cpp ----
// Console variables: a string copied into the zone, a cvar got (made with its value and flags, or an existing one's
// flags and reset value updated), the cheat cvars put back to their reset values, and the "toggle" and "reset"
// commands.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx and edx (and the stack) as the game leaves them.
namespace decomp {
namespace {
constexpr uint32_t kCvarCount = 0x009476F8;      // cvars made so far (0x262 at most)
constexpr uint32_t kCvarIndexes = 0x00940A10;    // the cvar array, 0x2c bytes each
constexpr uint32_t kCvarHashTable = 0x009472F8;  // the hash chains (each next at +0x28)
constexpr uint32_t kCvarModified = 0x009403EC;   // cvar_modifiedFlags
constexpr uint32_t kCheatsCvar = 0x00940358;     // sv_cheats (its integer +0x20)
constexpr uint32_t kEmpty_qcommon_cvar = 0x0082DFEB;          // ""
constexpr uint32_t kMemset = 0x002971A0;
constexpr uint32_t kStrchr = 0x001EF5E0;
constexpr uint32_t kAtof = 0x001EF056;
constexpr uint32_t kAtoi = 0x001EEB81;
constexpr uint32_t kStricmp = 0x001F1443;
constexpr uint32_t kHashName = 0x00296F60;    // the hash of a name (eax)
constexpr uint32_t kCopyString = 0x00299C80;  // CopyString(ebx text)

// a call into recompiled code from the game's esp, every register as the game has it and left as the callee leaves
// it; the arguments it pushes are taken off again
uint32_t Raw_qcommon_cvar(uint32_t fn, std::initializer_list<uint32_t> args) {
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

uint32_t R(uint32_t a) { return kernel::R32(a); }
uint8_t R8_qcommon_cvar(uint32_t a) { return kernel::G<uint8_t>(a); }
void Wr(uint32_t a, uint32_t v) { kernel::W32(a, v); }
void Low(uint32_t& r, uint8_t v) { r = (r & 0xFFFFFF00u) | v; }

struct Saved {
    X86Context& c;
    uint32_t ebx, esi, edi, ebp;
    explicit Saved(X86Context& c_) : c(c_), ebx(c_.ebx), esi(c_.esi), edi(c_.edi), ebp(c_.ebp) {}
    ~Saved() { c.ebx = ebx, c.esi = esi, c.edi = edi, c.ebp = ebp; }
};

// cmd_argv(i) as the game inlines it: "" past the arguments
uint32_t Argv_qcommon_cvar(uint32_t i) { return i < R(kArgc) ? R(kArgv + i * 4) : kEmpty_qcommon_cvar; }
}  // namespace

// CopyString: a text (ebx) copied into a zeroed zone block of its length; the copy in eax
void CopyString(X86Context& c) {
    const uint32_t esp0 = c.esp, esi = c.esi, edi = c.edi;
    c.eax = c.ebx;
    c.edx = c.eax + 1;
    uint8_t ch;
    do {
        ch = R8_qcommon_cvar(c.eax);
        Low(c.ecx, ch);
        c.eax++;
    } while (ch != 0);
    c.eax -= c.edx;
    c.esi = c.eax + 1;
    c.esp = esp0 - 8;
    Raw_qcommon_cvar(kZMalloc, {c.esi});
    c.edi = c.eax;
    c.esp = esp0 - 0xC;  // Z_Malloc's argument still on the stack
    Raw_qcommon_cvar(kMemset, {c.edi, 0, c.esi});
    c.ecx = c.edi - c.ebx;
    c.eax = c.ebx;
    do {
        ch = R8_qcommon_cvar(c.eax);
        Low(c.edx, ch);
        kernel::G<uint8_t>(c.ecx + c.eax) = ch;
        c.eax++;
    } while (ch != 0);
    c.eax = c.edi;
    c.esi = esi, c.edi = edi;
    c.esp = esp0 + 4;
}

// Cvar_Get: the cvar of a name, made when there is none (its name, value, reset value, float and integer, flags,
// put in the sorted list and its hash chain); for one there is: a user-made or unsafe one given these flags its value
// as reset value, the flags added, an empty reset value set, a latched value applied, and the value set when the
// flags ask (0x40, or a cheat cvar while cheats are off). A null or bad name is an error. Returns it in eax.
void Cvar_Get(X86Context& c) {
    Saved saved(c);
    const uint32_t esp0 = c.esp;
    const uint32_t name = R(esp0 + 4), value = R(esp0 + 8), flags = R(esp0 + 12);
    c.ebx = name;
    c.ebp = value;
    c.esp = esp0 - 0x10;
    if (c.ebx == 0 || c.ebp == 0) Raw_qcommon_cvar(kComError, {0, 0x00837B40});  // "Cvar_Get: NULL parameter"
    if (c.ebx != 0 && (Raw_qcommon_cvar(kStrchr, {c.ebx, 0x5C}) != 0 || Raw_qcommon_cvar(kStrchr, {c.ebx, 0x22}) != 0 ||
                       Raw_qcommon_cvar(kStrchr, {c.ebx, 0x3B}) != 0)) {
        // "invalid cvar name string: %s"
        const uint32_t text = Raw_qcommon_cvar(kVa, {0x00837B20, c.ebx});
        c.esp -= 8;  // va's arguments stay on the stack
        Raw_qcommon_cvar(kComError, {0, text});
        c.esp += 8;
    }
    c.esi = Raw_qcommon_cvar(kCvarFindVar, {c.ebx});
    if (c.esi != 0) {
        const uint32_t var = c.esi;
        c.eax = R(var + 0x10);
        if ((c.eax & 0x1080) != 0) {
            c.ecx = flags;
            if ((c.ecx & 0x1080) == 0 && (R8_qcommon_cvar(c.ebp) != 0 || (c.ecx & 0x200) != 0)) {
                // a user-made or unsafe cvar now made by the game: the value becomes its reset value
                c.eax &= 0xFFFFEF7Fu;
                Wr(var + 0x10, c.eax);
                c.eax = R(var + 8);
                Raw_qcommon_cvar(kZFree, {c.eax});
                c.ebx = c.ebp;
                Raw_qcommon_cvar(kCopyString, {});
                c.ecx = flags;
                Wr(var + 8, c.eax);
                Wr(kCvarModified, R(kCvarModified) | c.ecx);
            }
        }
        c.edi = R(var + 0x10);
        c.edx = flags;
        c.eax = R(var + 8);
        c.edi |= c.edx;
        Wr(var + 0x10, c.edi);
        if (R8_qcommon_cvar(c.eax) == 0) {
            Raw_qcommon_cvar(kZFree, {c.eax});
            c.ebx = c.ebp;
            Raw_qcommon_cvar(kCopyString, {});
            Wr(var + 8, c.eax);
        }
        // a latched value applied
        c.edi = R(var + 0xC);
        c.ebx = name;
        if (c.edi != 0) {
            Wr(var + 0xC, 0);
            Raw_qcommon_cvar(kCvarSet2, {c.ebx, c.edi, 1});
            c.esp -= 0xC;  // popped together with Z_Free's
            Raw_qcommon_cvar(kZFree, {c.edi});
            c.esp += 0xC;
        }
        if ((flags & 0x40) != 0) Raw_qcommon_cvar(kCvarSet2, {c.ebx, c.ebp, 1});
        c.eax = R(var + 0x10);
        if ((c.eax & 0x200) != 0) {
            c.eax = title_global<uint32_t>(kCheatsCvar);
            if (c.eax != 0) {
                c.ecx = R(c.eax + 0x20);
                if (c.ecx == 0) Raw_qcommon_cvar(kCvarSet2, {c.ebx, c.ebp, 1});
            }
        }
        c.eax = var;
        c.esp = esp0 + 4;
        return;
    }
    // a new cvar
    c.eax = title_global<uint32_t>(kCvarCount);
    if (int32_t(c.eax) >= 0x262) Raw_qcommon_cvar(kComError, {0, 0x00837B14});  // "MAX_CVARS"
    c.esi = c.eax * 0x2C + kCvarIndexes;
    const uint32_t var = c.esi;
    c.eax++;
    title_global<uint32_t>(kCvarCount) = c.eax;
    Raw_qcommon_cvar(kCopyString, {});
    c.ebx = c.ebp;
    Wr(var, c.eax);
    Raw_qcommon_cvar(kCopyString, {});
    c.ecx = 1;
    Wr(var + 4, c.eax);
    Wr(var + 0x14, c.ecx);
    Wr(var + 0x18, c.ecx);
    Raw_qcommon_cvar(kAtof, {c.eax});
    {
        X86Context& ctx = c;
        at<float>(var, 0x1C) = float(X87_ST(0));
        x87_pop(ctx);
    }
    c.eax = R(var + 4);
    c.esp -= 4;  // atof's argument stays until after atoi
    Raw_qcommon_cvar(kAtoi, {c.eax});
    c.esp += 4;
    Wr(var + 0x20, c.eax);
    Raw_qcommon_cvar(kCopyString, {});
    Wr(var + 8, c.eax);
    // put in the sorted list before the first name it sorts before
    c.eax = title_global<uint32_t>(kCvarVars);
    c.edi = kCvarVars;
    if (c.eax != 0) {
        do {
            c.ecx = R(c.edi);
            c.edx = R(c.ecx);
            c.eax = R(var);
            if (int32_t(Raw_qcommon_cvar(kStricmp, {c.eax, c.edx})) < 0) break;
            c.edi = R(c.edi);
            c.eax = R(c.edi + 0x24);
            c.edi += 0x24;
        } while (c.eax != 0);
    }
    c.ecx = R(c.edi);
    c.edx = flags;
    c.eax = name;
    Wr(var + 0x24, c.ecx);
    Wr(c.edi, var);
    Wr(var + 0x10, c.edx);
    Raw_qcommon_cvar(kHashName, {});
    c.ecx = R(c.eax * 4 + kCvarHashTable);
    Wr(var + 0x28, c.ecx);
    Wr(c.eax * 4 + kCvarHashTable, var);
    c.eax = var;
    c.esp = esp0 + 4;
}

}  // namespace

// the text in ebx
DECOMP_FUNC(00299C80) { decomp::CopyString(ctx); }

// name, value, flags on the stack
DECOMP_FUNC(0029C2D0) { decomp::Cvar_Get(ctx); }

namespace decomp::exact {
// Cvar_SetCheatState: every cheat cvar (flag 0x200) whose value is not its reset value set back to it
static void Cvar_SetCheatState(X86Context& c) {
    uint32_t ub = 0;
    Push(c, c.edi);  // 0029FD60 push edi
    c.edi = R32(0x93FCECu);  // 0029FD61 mov edi, [0x0093FCEC]
    if (c.edi == 0) goto loc_0029FDC4;  // 0029FD69 jz 0x0029FDC4
    Push(c, c.ebp);  // 0029FD6B push ebp
    Push(c, c.esi);  // 0029FD6C push esi
    c.ecx = c.ecx;  // 0029FD6D lea ecx, [ecx]
loc_0029FD70:
    c.eax = R32(c.edi + 0x10u);  // 0029FD70 mov eax, [edi+0x10]
    if ((((c.eax >> 8) & 0xFF) & 0x2u) == 0) goto loc_0029FDBB;  // 0029FD76 jz 0x0029FDBB
    c.ebp = R32(c.edi + 0x8u);  // 0029FD78 mov ebp, [edi+0x08]
    c.esi = R32(c.edi + 0x4u);  // 0029FD7B mov esi, [edi+0x04]
    c.eax = c.ebp;  // 0029FD7E mov eax, ebp
loc_0029FD80:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 0029FD80 mov dl, byte ptr [eax]
    SetLow8(c.ecx, (c.edx & 0xFF));  // 0029FD82 mov cl, dl
    ub = uint32_t(R8(c.esi));
    if ((c.edx & 0xFF) != ub) goto loc_0029FDA4;  // 0029FD86 jnz 0x0029FDA4
    if ((c.ecx & 0xFF) != 0) {  // 0029FD8A jz 0x0029FDA0
        SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 0029FD8C mov dl, byte ptr [eax+0x01]
        SetLow8(c.ecx, (c.edx & 0xFF));  // 0029FD8F mov cl, dl
        ub = uint32_t(R8(c.esi + 0x1u));
        if ((c.edx & 0xFF) != ub) goto loc_0029FDA4;  // 0029FD94 jnz 0x0029FDA4
        c.eax = c.eax + 0x2u;  // 0029FD96 add eax, 0x02
        c.esi = c.esi + 0x2u;  // 0029FD99 add esi, 0x02
        if ((c.ecx & 0xFF) != 0) goto loc_0029FD80;  // 0029FD9E jnz 0x0029FD80
    }
    c.eax = 0u;  // 0029FDA0 xor eax, eax
    goto loc_0029FDA9;  // 0029FDA2 jmp 0x0029FDA9
loc_0029FDA4:
    c.eax = (c.edx & 0xFF) < ub ? 0xFFFFFFFFu : 1u;  // sbb eax, eax; sbb eax, 0xFFFFFFFF
loc_0029FDA9:
    if (c.eax == 0) goto loc_0029FDBB;  // 0029FDAB jz 0x0029FDBB
    c.eax = R32(c.edi);  // 0029FDAD mov eax, [edi]
    Push(c, 0x1u);  // 0029FDAF push 0x01
    Push(c, c.ebp);  // 0029FDB1 push ebp
    Push(c, c.eax);  // 0029FDB2 push eax
    CallAt(c, 0x0029C030, 0x0029FDB8);  // 0029FDB3 call 0x0029C030
    c.esp = c.esp + 0xCu;  // 0029FDB8 add esp, 0x0C
loc_0029FDBB:
    c.edi = R32(c.edi + 0x24u);  // 0029FDBB mov edi, [edi+0x24]
    if (c.edi != 0) goto loc_0029FD70;  // 0029FDC0 jnz 0x0029FD70
    c.esi = Pop(c);  // 0029FDC2 pop esi
    c.ebp = Pop(c);  // 0029FDC3 pop ebp
loc_0029FDC4:
    c.edi = Pop(c);  // 0029FDC4 pop edi
    return Ret(c);  // 0029FDC5 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029FD60) { decomp::exact::Cvar_SetCheatState(ctx); }

// Cvar_Reset_f: "reset <cvar>" (exactly one argument) sets it back to its reset value (Cvar_Set2 with no value)
DECOMP_FUNC(0029FCC0) {
    if (kernel::R32(0x00934248) == 2) {
        ctx.eax = kernel::R32(0x0092DF94);
        decomp::Raw_qcommon_cvar(0x0029C030, {ctx.eax, 0, 0});
    }
    decomp::ReturnCdecl(ctx);
}

// ---- from qcommon_fs.cpp ----
// The common engine's byte order helpers (the Xbox's little-endian "no swap" ones), the double-byte character sets'
// lead and trail byte tests the localized text uses (Korean KSC 5601, Japanese Shift-JIS, Chinese Big5 and GB 2312),
// two small constructors, a pak's top zone and its zone by key, the int hash map's lookup of a value, a vector
// scaled, a direction's byte, a string cleaned to lower case, a value taken out of a pointer array, the localization
// file's keywords and extensions, the pak's load progress, state, loaded zones, zones by name and zone stack, the
// axes of a yaw and of angles, and a vector's angles into out; also a 4x4 matrix's axes, the node ring, angles
// wrapped near another, a random point in the unit circle, the plane through three points, a string searched for
// another, a localization line's comment cut, a message's string line read, and 4x3 matrix products; also a
// localized string looked up by name, and a localization file's next line read.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// a movss load: the float in lane 0, the others cleared
void LoadSs(X86Xmm& x, uint32_t bits) {
    x.u[0] = bits;
    x.u[1] = x.u[2] = x.u[3] = 0;
}
}  // namespace

// MatrixMultiply43To44: out (4x4) = a (a 4x4's three axes and translation, rows 16 bytes apart) * b (4x3), each
// element the sum of its three products in the game's order (b's translation added to the translation row), the
// fourth column 0, 0, 0, 1 (0x0083eb20); xmm0 and xmm1 the last value and product
void MatrixMultiply43To44(X86Context& ctx, uint32_t a, uint32_t b, uint32_t out) {
    struct Element { uint8_t out, a0, b0, a1, b1, a2, b2, trans; };
    static constexpr Element kOrder[12] = {
        {0x00, 0x00, 0x00, 0x04, 0x0C, 0x08, 0x18, 0}, {0x10, 0x14, 0x0C, 0x10, 0x00, 0x18, 0x18, 0},
        {0x20, 0x24, 0x0C, 0x20, 0x00, 0x28, 0x18, 0}, {0x04, 0x04, 0x10, 0x08, 0x1C, 0x00, 0x04, 0},
        {0x14, 0x18, 0x1C, 0x14, 0x10, 0x10, 0x04, 0}, {0x24, 0x28, 0x1C, 0x24, 0x10, 0x20, 0x04, 0},
        {0x08, 0x00, 0x08, 0x04, 0x14, 0x08, 0x20, 0}, {0x18, 0x18, 0x20, 0x14, 0x14, 0x10, 0x08, 0},
        {0x28, 0x28, 0x20, 0x24, 0x14, 0x20, 0x08, 0}, {0x30, 0x30, 0x00, 0x38, 0x18, 0x34, 0x0C, 0x24},
        {0x34, 0x38, 0x1C, 0x34, 0x10, 0x30, 0x04, 0x28}, {0x38, 0x30, 0x08, 0x38, 0x20, 0x34, 0x14, 0x2C},
    };
    float sum = 0.0f, term = 0.0f;
    for (int i = 0; i < 12; i++) {
        const Element& e = kOrder[i];
        sum = at<float>(a, e.a0) * at<float>(b, e.b0);
        term = at<float>(a, e.a1) * at<float>(b, e.b1);
        sum = sum + term;
        term = at<float>(a, e.a2) * at<float>(b, e.b2);
        sum = sum + term;
        if (e.trans) sum = sum + at<float>(b, e.trans);
        at<float>(out, e.out) = sum;
        if (i == 8) at<uint32_t>(out, 0x0C) = at<uint32_t>(out, 0x1C) = at<uint32_t>(out, 0x2C) = 0;
    }
    at<float>(out, 0x3C) = g(0x0083EB20);
    LoadSs(ctx.xmm[0], Bits(g(0x0083EB20)));
    LoadSs(ctx.xmm[1], Bits(term));
}
}  // namespace

using decomp::Arg;

// HashStrMap_Ctor: an empty map (its two words cleared); this in ecx, returned
DECOMP_FUNC(00093C00) {
    decomp::at<uint32_t>(ctx.ecx, 0) = 0;
    decomp::at<uint32_t>(ctx.ecx, 4) = 0;
    ctx.eax = ctx.ecx;
    decomp::ReturnCdecl(ctx);
}
// a in ecx, b in eax, out in edx
DECOMP_FUNC(00295060) {
    decomp::MatrixMultiply43To44(ctx, ctx.ecx, ctx.eax, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// ---- from qcommon_glue.cpp ----
// Small engine-core functions that hand their work on: three of the stream's zone loaders (anim trees, dcg, the
// world's collision tree), an allocation from a zone's memory context or the
// heap, a memory context scope entered, the stream memory's slots checked and its table freed, printf into the
// game's fixed strings, a block prefetched, the search path's pack list freed, the skill's cvars from a profile, and
// zlib's init wrappers and its allocator.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// CallScratch with its arguments pushed from esp, the game's own stack position at that call
uint32_t CallAt_qcommon_glue(uint32_t esp, uint32_t fn, std::initializer_list<RegArg> regs, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved = c.esp;
    c.esp = esp;
    const uint32_t r = CallScratch(fn, regs, args);
    c.esp = saved;
    return r;
}
}  // namespace

// FS_FreePackList: each pack of the list freed with its hash table at +0x8c, following +0x90
void FS_FreePackList(uint32_t entry, uint32_t pack) {
    while (pack != 0) {
        const uint32_t hash = at<uint32_t>(pack, 0x8C), next = at<uint32_t>(pack, 0x90);
        CallAt_qcommon_glue(entry - 8, kZFree, {{&X86Context::eax, hash}}, {hash});
        CallAt_qcommon_glue(entry - 0x0C, kZFree, {}, {pack});
        pack = next;
    }
}
}  // namespace

using decomp::Arg;

// FS_FreePackList: the first pack in eax
DECOMP_FUNC(00297950) {
    decomp::FS_FreePackList(ctx.esp, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// ---- from qcommon_math.cpp ----
// The common engine's maths helpers: two bounding spheres merged, a 3x4 rotation matrix from an axis and the sine
// and cosine of its angle, from a rotation vector and between two vectors, a quaternion from a rotation vector, a
// quaternion to a 4x4 matrix and back, a rigid 4x4 matrix inverted, a fast arc cosine, a ray's fraction to a plane,
// angle differences wrapped into [-180, 180] (one angle, two angles against the view's, three against another set),
// 2D and 3D distances, the pitch of a plane along a yaw, a rotation matrix's angles, a general 4x4 matrix inverted,
// a vector's angles (vectoangles, and its copy without the wrap to [0, 360)), the noise tables made, and a
// vector's yaw (two ways) and pitch.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {
constexpr uint32_t k180 = 0x0083EB60;      // 180.0f
constexpr uint32_t k360 = 0x0083EBCC;      // 360.0f
constexpr uint32_t kMinus180 = 0x0083EBD0; // -180.0f
constexpr uint32_t k360d = 0x0083ED40;     // 360.0 (double), the fmod divisor

// fmod(x, y) through the game's C library (__CIfmod 0x0033acda: x and y on the x87 stack, the result left there);
// eax, ecx and edx as it leaves them
double CrtFmod(double x, double y) {
    X86Context& c = *t_ctx;
    x87_push(c, x);
    x87_push(c, y);
    CallScratch(0x0033ACDA, {}, {});
    const double r = c.st[c.top & 7];
    x87_pop(c);
    return r;
}

void SetLanes(X86Xmm& x, float a, float b, float c, float d) {
    x.f[0] = a, x.f[1] = b, x.f[2] = c, x.f[3] = d;
}

// an angle difference a - b (x87, at the game's precision) taken mod 360 and stored as a float, then brought into
// [-180, 180] by one step of 360 each way (the game's SSE compares); xmm0 the answer and xmm1 -180
float AngleDiff180(float a, float b, float& raw) {
    raw = float(CrtFmod(X87(double(a) - double(b)), title_global<double>(k360d)));
    float v = raw;
    if (v > g(k180)) v = v - g(k360);
    if (g(kMinus180) > v) v = v + g(k360);
    SetLanes(t_ctx->xmm[0], v, 0.0f, 0.0f, 0.0f);
    SetLanes(t_ctx->xmm[1], g(kMinus180), 0.0f, 0.0f, 0.0f);
    return v;
}
}  // namespace

// Q_fmod: a - b wrapped into [-180, 180] (the raw difference kept in a's stack slot); xmm0 the answer, xmm1 360 and
// xmm2 -180
void Q_fmod(X86Context& c, uint32_t slot) {
    float raw = 0.0f;
    const float v = AngleDiff180(at<float>(slot, 0), at<float>(slot, 4), raw);
    at<float>(slot, 0) = raw;
    SetLanes(c.xmm[0], v, 0.0f, 0.0f, 0.0f);
    SetLanes(c.xmm[1], g(k360), 0.0f, 0.0f, 0.0f);
    SetLanes(c.xmm[2], g(kMinus180), 0.0f, 0.0f, 0.0f);
}
}  // namespace

using decomp::Arg;

// Q_fmod: a and b on the stack; the answer in xmm0
DECOMP_FUNC(002974A0) {
    decomp::Q_fmod(ctx, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// ---- from qcommon_misc.cpp ----
// The common engine's odds and ends: a block copy that touches its source first, a path built from the game folder,
// a base folder and a name, the command tokenizer, an info string's key set, a localized string's text, items taken
// out of an array, the floats' byte order helpers, the heap's summary taken and dropped, and a stream chunk that
// needs no loading, and a save header checked against the game's magic and version; also a big info string's key set.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {
constexpr uint32_t kInfoRemoveKey = 0x002A9240;  // Info_RemoveKey(eax info, ebx key)
constexpr uint32_t kCmdTokenized = 0x0092E9E8;   // the tokens' text

constexpr uint32_t kEmptyString_qcommon_misc = 0x0093FC30;

uint32_t StrLen_qcommon_misc(uint32_t s) {
    uint32_t n = 0;
    while (at<uint8_t>(s + n, 0)) n++;
    return n;
}

void CopyBytes(uint32_t dst, uint32_t src, uint32_t n) {
    for (uint32_t i = 0; i < n; i++) at<uint8_t>(dst + i, 0) = at<uint8_t>(src + i, 0);
}
}  // namespace

// FS_BuildOSPath: game, base and qpath joined into out as "game/base/qpath" (a missing or empty base read as "", and
// then left out with its slash), every slash after game turned into a backslash. A path of 0x80 characters or more
// is an error (Com_Error 0, 0x008380a8), or with quiet an empty out. ecx comes back as qpath's length (the game keeps
// it in the slot it saved ecx in); eax and edx as the game leaves them
void FS_BuildOSPath(uint32_t base, uint32_t game, uint32_t qpath, uint32_t out, uint32_t quiet) {
    X86Context& ctx = *t_ctx;
    if (!base || !at<uint8_t>(base, 0)) base = kEmptyString_qcommon_misc;
    const uint32_t game_len = StrLen_qcommon_misc(game);
    const uint32_t base_len = StrLen_qcommon_misc(base);
    const uint32_t qpath_len = StrLen_qcommon_misc(qpath);
    if (int32_t(qpath_len + base_len + game_len + 2) >= 0x80) {
        if (quiet) {
            at<uint8_t>(out, 0) = 0;
            ctx.eax = base_len, ctx.ecx = qpath_len, ctx.edx = out;
            return;
        }
        Call(kComError, {0, 0x008380A8});
    }
    CopyBytes(out, game, game_len);
    const uint32_t slash = out + game_len;
    at<uint8_t>(slash, 0) = '/';
    CopyBytes(slash + 1, base, base_len);
    uint32_t len = base_len;
    if (base_len) {
        at<uint8_t>(out + base_len + game_len, 1) = '/';
    } else {
        len = 0xFFFFFFFFu;
    }
    CopyBytes(out + len + game_len + 2, qpath, qpath_len + 1);
    uint32_t p = slash;
    if (at<uint8_t>(p, 0)) {
        for (;;) {
            const uint8_t c = at<uint8_t>(p, 0);
            if (c == '/' || c == '\\') at<uint8_t>(p, 0) = '\\';
            const uint8_t next = at<uint8_t>(p, 1);
            p++;
            if (!next) break;
        }
    }
    ctx.eax = p, ctx.ecx = qpath_len, ctx.edx = slash;
}


// Cmd_TokenizeString: text split into the command's tokens (Q3's Cmd_TokenizeString2): the count at 0x00934248, the
// pointers at 0x0092df90 into the token text at 0x0092e9e8; at most limit - 1 tokens, the last one taking the rest
// of the line; white space is any character up to 0x20 as a signed char (so bytes from 0x80 too), "//" ends the
// text, "/* */" is skipped, a quoted token runs to the closing quote; at most 0x200 tokens. eax is left at the text
// where it stopped; ecx and edx keep their upper bytes and get the last character read, as the game's byte reads do
void Cmd_TokenizeString(uint32_t text, uint32_t limit) {
    X86Context& ctx = *t_ctx;
    uint32_t argc = 0;
    title_global<uint32_t>(kCmdArgc) = 0;
    uint8_t cl = uint8_t(ctx.ecx), dl = uint8_t(ctx.edx);
    struct Done {
        X86Context& c;
        uint32_t& t;
        uint8_t& cl;
        uint8_t& dl;
        ~Done() {
            c.eax = t;
            c.ecx = (c.ecx & ~0xFFu) | cl;
            c.edx = (c.edx & ~0xFFu) | dl;
        }
    } done{ctx, text, cl, dl};
    if (!text) return;
    uint32_t out = kCmdTokenized;
    auto ch = [&](uint32_t off) { return at<uint8_t>(text + off, 0); };
    auto space = [](uint8_t c) { return int8_t(c) <= 0x20; };
    auto add_token = [&]() {
        title_global<uint32_t>(kCmdArgv + argc * 4) = out;
        argc++;
        title_global<uint32_t>(kCmdArgc) = argc;
    };
    for (;;) {
        if (--limit == 0) {
            // the rest of the line as the last token
            if (!ch(0)) return;
            add_token();
            cl = ch(0);
            while (cl) {
                at<uint8_t>(out++, 0) = cl;
                cl = ch(1);
                text++;
            }
            at<uint8_t>(out, 0) = 0;
            return;
        }
        // white space and comments
        for (;;) {
            cl = ch(0);
            if (!cl) return;
            while (space(cl)) {
                cl = ch(1);
                text++;
                if (!cl) return;
            }
            cl = ch(0);
            if (cl == '/') {
                dl = ch(1);
                if (dl == '/') return;
                if (dl == '*') {
                    for (;;) {
                        if (cl == '*' && ch(1) == '/') break;
                        cl = ch(1);
                        text++;
                        if (!cl) return;
                    }
                    text += 2;
                    continue;
                }
            }
            break;
        }
        add_token();
        if (cl == '"') {
            cl = ch(1);
            text++;
            while (cl && cl != '"') {
                at<uint8_t>(out++, 0) = cl;
                cl = ch(1);
                text++;
            }
            at<uint8_t>(out, 0) = 0;
            cl = ch(0);
            out++;
            if (!cl) return;
            text++;
        } else {
            cl = ch(0);
            if (!space(cl)) {
                for (;;) {
                    if (cl == '"') break;
                    if (cl == '/') {
                        dl = ch(1);
                        if (dl == '/' || dl == '*') break;
                    }
                    at<uint8_t>(out++, 0) = cl;
                    cl = ch(1);
                    text++;
                    if (space(cl)) break;
                }
            }
            at<uint8_t>(out, 0) = 0;
            out++;
        }
        cl = ch(0);
        if (!cl) return;
        if (space(cl)) text++;
        if (argc == 0x200) return;
    }
}


}  // namespace

// base in eax, game in ecx; qpath, out and the quiet flag on the stack
DECOMP_FUNC(00297EF0) {
    using decomp::Arg;
    decomp::FS_BuildOSPath(ctx.eax, ctx.ecx, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// the text in eax, the token limit on the stack
namespace decomp::exact {
static void Cmd_TokenizeString(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002AA8B0 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 002AA8B1 mov ebp, [esp+0x08]
    Push(c, c.edi);  // 002AA8B5 push edi
    c.edi = 0u;  // 002AA8B6 xor edi, edi
    ua = c.eax;
    W32(0x934248u, c.edi);  // 002AA8BA mov [0x00934248], edi
    if (ua == 0) goto loc_002AAA00;  // 002AA8C0 jz 0x002AAA00
    Push(c, c.ebx);  // 002AA8C6 push ebx
    Push(c, c.esi);  // 002AA8C7 push esi
    c.esi = 0x92E9E8u;  // 002AA8C8 mov esi, 0x92E9E8
    SetLow8(c.ebx, 0x2Fu);  // 002AA8CD mov bl, 0x2F
loc_002AA8D0:
    c.ebp = c.ebp - 1u;  // 002AA8D0 dec ebp
    if (c.ebp == 0) goto loc_002AA9D2;  // 002AA8D1 jz 0x002AA9D2
    goto loc_002AA8E0;  // 002AA8D7 jmp 0x002AA8E0
loc_002AA8E0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002AA8E0 mov cl, byte ptr [eax]
    if ((c.ecx & 0xFF) == 0) goto loc_002AA9FE;  // 002AA8E4 jz 0x002AA9FE
    c.ebx = c.ebx;  // 002AA8EA lea ebx, [ebx]
loc_002AA8F0:
    if (int8_t((c.ecx & 0xFF)) <= int8_t(0x20u)) {  // 002AA8F3 jnle 0x002AA902
        SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 002AA8F5 mov cl, byte ptr [eax+0x01]
        c.eax = c.eax + 1u;  // 002AA8F8 inc eax
        if ((c.ecx & 0xFF) != 0) goto loc_002AA8F0;  // 002AA8FB jnz 0x002AA8F0
        c.esi = Pop(c);  // 002AA8FD pop esi
        c.ebx = Pop(c);  // 002AA8FE pop ebx
        c.edi = Pop(c);  // 002AA8FF pop edi
        c.ebp = Pop(c);  // 002AA900 pop ebp
        return Ret(c);  // 002AA901 ret
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002AA902 mov cl, byte ptr [eax]
    if ((c.ecx & 0xFF) == 0) goto loc_002AA9FE;  // 002AA906 jz 0x002AA9FE
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002AA945;  // 002AA90E jnz 0x002AA945
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 002AA910 mov dl, byte ptr [eax+0x01]
    if ((c.edx & 0xFF) == (c.ebx & 0xFF)) goto loc_002AA9FE;  // 002AA915 jz 0x002AA9FE
    if ((c.edx & 0xFF) != 0x2Au) goto loc_002AA945;  // 002AA91E jnz 0x002AA945
loc_002AA920:
    if ((c.ecx & 0xFF) == 0x2Au) {  // 002AA923 jnz 0x002AA92A
        if (uint32_t(R8(c.eax + 0x1u)) == (c.ebx & 0xFF)) goto loc_002AA937;  // 002AA928 jz 0x002AA937
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 002AA92A mov cl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 002AA92D inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002AA920;  // 002AA930 jnz 0x002AA920
    c.esi = Pop(c);  // 002AA932 pop esi
    c.ebx = Pop(c);  // 002AA933 pop ebx
    c.edi = Pop(c);  // 002AA934 pop edi
    c.ebp = Pop(c);  // 002AA935 pop ebp
    return Ret(c);  // 002AA936 ret
loc_002AA937:
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002AA9FE;  // 002AA93A jz 0x002AA9FE
    c.eax = c.eax + 0x2u;  // 002AA940 add eax, 0x02
    goto loc_002AA8E0;  // 002AA943 jmp 0x002AA8E0
loc_002AA945:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002AA945 mov cl, byte ptr [eax]
    W32(c.edi * 4 + 0x92DF90u, c.esi);  // 002AA947 mov [edi*4+0x92DF90], esi
    c.edi = c.edi + 1u;  // 002AA94E inc edi
    ua = (c.ecx & 0xFF); ub = 0x22u;
    W32(0x934248u, c.edi);  // 002AA952 mov [0x00934248], edi
    if (ua != ub) goto loc_002AA983;  // 002AA958 jnz 0x002AA983
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 002AA95A mov cl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 002AA95D inc eax
    if ((c.ecx & 0xFF) == 0) goto loc_002AA972;  // 002AA960 jz 0x002AA972
loc_002AA962:
    if ((c.ecx & 0xFF) == 0x22u) goto loc_002AA972;  // 002AA965 jz 0x002AA972
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 002AA967 mov byte ptr [esi], cl
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 002AA969 mov cl, byte ptr [eax+0x01]
    c.esi = c.esi + 1u;  // 002AA96C inc esi
    c.eax = c.eax + 1u;  // 002AA96D inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002AA962;  // 002AA970 jnz 0x002AA962
loc_002AA972:
    W8(c.esi, uint8_t(0x0u));  // 002AA972 mov byte ptr [esi], 0x00
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002AA975 mov cl, byte ptr [eax]
    c.esi = c.esi + 1u;  // 002AA977 inc esi
    if ((c.ecx & 0xFF) == 0) goto loc_002AA9FE;  // 002AA97A jz 0x002AA9FE
    c.eax = c.eax + 1u;  // 002AA980 inc eax
    goto loc_002AA9B5;  // 002AA981 jmp 0x002AA9B5
loc_002AA983:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002AA983 mov cl, byte ptr [eax]
    if (int8_t((c.ecx & 0xFF)) <= int8_t(0x20u)) goto loc_002AA9B1;  // 002AA988 jle 0x002AA9B1
    c.ebx = c.ebx;  // 002AA98A lea ebx, [ebx]
loc_002AA990:
    if ((c.ecx & 0xFF) == 0x22u) goto loc_002AA9B1;  // 002AA993 jz 0x002AA9B1
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) {  // 002AA997 jnz 0x002AA9A5
        SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 002AA999 mov dl, byte ptr [eax+0x01]
        if ((c.edx & 0xFF) == (c.ebx & 0xFF)) goto loc_002AA9B1;  // 002AA99E jz 0x002AA9B1
        if ((c.edx & 0xFF) == 0x2Au) goto loc_002AA9B1;  // 002AA9A3 jz 0x002AA9B1
    }
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 002AA9A5 mov byte ptr [esi], cl
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 002AA9A7 mov cl, byte ptr [eax+0x01]
    c.esi = c.esi + 1u;  // 002AA9AA inc esi
    c.eax = c.eax + 1u;  // 002AA9AB inc eax
    if (int8_t((c.ecx & 0xFF)) > int8_t(0x20u)) goto loc_002AA990;  // 002AA9AF jnle 0x002AA990
loc_002AA9B1:
    W8(c.esi, uint8_t(0x0u));  // 002AA9B1 mov byte ptr [esi], 0x00
    c.esi = c.esi + 1u;  // 002AA9B4 inc esi
loc_002AA9B5:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002AA9B5 mov cl, byte ptr [eax]
    if ((c.ecx & 0xFF) == 0) goto loc_002AA9FE;  // 002AA9B9 jz 0x002AA9FE
    if (int8_t((c.ecx & 0xFF)) <= int8_t(0x20u)) {  // 002AA9BE jnle 0x002AA9C1
        c.eax = c.eax + 1u;  // 002AA9C0 inc eax
    }
    if (c.edi != 0x200u) goto loc_002AA8D0;  // 002AA9C7 jnz 0x002AA8D0
    c.esi = Pop(c);  // 002AA9CD pop esi
    c.ebx = Pop(c);  // 002AA9CE pop ebx
    c.edi = Pop(c);  // 002AA9CF pop edi
    c.ebp = Pop(c);  // 002AA9D0 pop ebp
    return Ret(c);  // 002AA9D1 ret
loc_002AA9D2:
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002AA9FE;  // 002AA9D5 jz 0x002AA9FE
    W32(c.edi * 4 + 0x92DF90u, c.esi);  // 002AA9D7 mov [edi*4+0x92DF90], esi
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002AA9DE mov cl, byte ptr [eax]
    c.edi = c.edi + 1u;  // 002AA9E0 inc edi
    ua = (c.ecx & 0xFF);
    W32(0x934248u, c.edi);  // 002AA9E3 mov [0x00934248], edi
    if (ua == 0) goto loc_002AA9FB;  // 002AA9E9 jz 0x002AA9FB
    goto loc_002AA9F0;  // 002AA9EB jmp 0x002AA9F0
loc_002AA9F0:
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 002AA9F0 mov byte ptr [esi], cl
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 002AA9F2 mov cl, byte ptr [eax+0x01]
    c.esi = c.esi + 1u;  // 002AA9F5 inc esi
    c.eax = c.eax + 1u;  // 002AA9F6 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002AA9F0;  // 002AA9F9 jnz 0x002AA9F0
loc_002AA9FB:
    W8(c.esi, uint8_t(0x0u));  // 002AA9FB mov byte ptr [esi], 0x00
loc_002AA9FE:
    c.esi = Pop(c);  // 002AA9FE pop esi
    c.ebx = Pop(c);  // 002AA9FF pop ebx
loc_002AAA00:
    c.edi = Pop(c);  // 002AAA00 pop edi
    c.ebp = Pop(c);  // 002AAA01 pop ebp
    return Ret(c);  // 002AAA02 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA8B0) { decomp::exact::Cmd_TokenizeString(ctx); }

// the value in eax, the key in ecx, the info string on the stack
namespace decomp::exact {
// Info_SetValueForKey: key set to value in an info string: the value copied without backslashes, semicolons and
// quotes (from at most its first 0x3ff characters) into the game's frame, an error (Com_Error 1) for a key with one of
// them, the key's old pair removed (Info_RemoveKey), and with a value left "\\key\\value" (0x00833714) made by
// Com_sprintf in the frame and appended, with no check of the info string's room. eax, ecx and edx as the game
// leaves them; the frame's two buffers at the game's places from the entry esp
static void Info_SetValueForKey(X86Context& c) {
    c.esp = c.esp - 0x800u;  // 002AFF40 sub esp, 0x800
    Push(c, c.ebx);  // 002AFF46 push ebx
    Push(c, c.ebp);  // 002AFF47 push ebp
    c.ebp = R32(c.esp + 0x80Cu);  // 002AFF48 mov ebp, [esp+0x80C]
    Push(c, c.esi);  // 002AFF4F push esi
    c.ebx = c.ecx;  // 002AFF50 mov ebx, ecx
    c.edx = 0u;  // 002AFF52 xor edx, edx
    c.esi = c.eax;  // 002AFF54 mov esi, eax
    c.ecx = 0u;  // 002AFF56 xor ecx, ecx
loc_002AFF58:
    SetLow8(c.eax, uint32_t(R8(c.ecx + c.esi * 1)));  // 002AFF58 mov al, byte ptr [ecx+esi*1]
    if ((c.eax & 0xFF) == 0) goto loc_002AFF79;  // 002AFF5D jz 0x002AFF79
    if ((c.eax & 0xFF) == 0x5Cu) goto loc_002AFF70;  // 002AFF61 jz 0x002AFF70
    if ((c.eax & 0xFF) == 0x3Bu) goto loc_002AFF70;  // 002AFF65 jz 0x002AFF70
    if ((c.eax & 0xFF) == 0x22u) goto loc_002AFF70;  // 002AFF69 jz 0x002AFF70
    W8(c.esp + c.edx * 1 + 0xCu, uint8_t((c.eax & 0xFF)));  // 002AFF6B mov byte ptr [esp+edx*1+0x0C], al
    c.edx = c.edx + 1u;  // 002AFF6F inc edx
loc_002AFF70:
    c.ecx = c.ecx + 1u;  // 002AFF70 inc ecx
    if (int32_t(c.ecx) < int32_t(0x3FFu)) goto loc_002AFF58;  // 002AFF77 jl 0x002AFF58
loc_002AFF79:
    Push(c, 0x5Cu);  // 002AFF79 push 0x5C
    Push(c, c.ebx);  // 002AFF7B push ebx
    W8(c.esp + c.edx * 1 + 0x14u, uint8_t(0x0u));  // 002AFF7C mov byte ptr [esp+edx*1+0x14], 0x00
    CallAt(c, 0x001EF5E0, 0x002AFF86);  // 002AFF81 call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 002AFF86 add esp, 0x08
    if (c.eax != 0) {  // 002AFF8B jz 0x002AFF9E
        Push(c, c.esi);  // 002AFF8D push esi
        Push(c, c.ebx);  // 002AFF8E push ebx
        Push(c, 0x833784u);  // 002AFF8F push 0x833784
        Push(c, 0x1u);  // 002AFF94 push 0x01
        CallAt(c, 0x002938F0, 0x002AFF9B);  // 002AFF96 call 0x002938F0
        c.esp = c.esp + 0x10u;  // 002AFF9B add esp, 0x10
    }
    Push(c, 0x3Bu);  // 002AFF9E push 0x3B
    Push(c, c.ebx);  // 002AFFA0 push ebx
    CallAt(c, 0x001EF5E0, 0x002AFFA6);  // 002AFFA1 call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 002AFFA6 add esp, 0x08
    if (c.eax != 0) {  // 002AFFAB jz 0x002AFFBE
        Push(c, c.esi);  // 002AFFAD push esi
        Push(c, c.ebx);  // 002AFFAE push ebx
        Push(c, 0x83374Cu);  // 002AFFAF push 0x83374C
        Push(c, 0x1u);  // 002AFFB4 push 0x01
        CallAt(c, 0x002938F0, 0x002AFFBB);  // 002AFFB6 call 0x002938F0
        c.esp = c.esp + 0x10u;  // 002AFFBB add esp, 0x10
    }
    Push(c, 0x22u);  // 002AFFBE push 0x22
    Push(c, c.ebx);  // 002AFFC0 push ebx
    CallAt(c, 0x001EF5E0, 0x002AFFC6);  // 002AFFC1 call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 002AFFC6 add esp, 0x08
    if (c.eax != 0) {  // 002AFFCB jz 0x002AFFDE
        Push(c, c.esi);  // 002AFFCD push esi
        Push(c, c.ebx);  // 002AFFCE push ebx
        Push(c, 0x83371Cu);  // 002AFFCF push 0x83371C
        Push(c, 0x1u);  // 002AFFD4 push 0x01
        CallAt(c, 0x002938F0, 0x002AFFDB);  // 002AFFD6 call 0x002938F0
        c.esp = c.esp + 0x10u;  // 002AFFDB add esp, 0x10
    }
    c.eax = c.ebp;  // 002AFFDE mov eax, ebp
    CallAt(c, 0x002A9240, 0x002AFFE5);  // 002AFFE0 call 0x002A9240
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xCu)));  // 002AFFE5 mov al, byte ptr [esp+0x0C]
    if ((c.eax & 0xFF) == 0) goto loc_002B0039;  // 002AFFEB jz 0x002B0039
    Push(c, c.edi);  // 002AFFED push edi
    c.eax = c.esp + 0x10u;  // 002AFFEE lea eax, [esp+0x10]
    Push(c, c.eax);  // 002AFFF2 push eax
    Push(c, c.ebx);  // 002AFFF3 push ebx
    Push(c, 0x833714u);  // 002AFFF4 push 0x833714
    c.esi = 0x400u;  // 002AFFF9 mov esi, 0x400
    c.edi = c.esp + 0x41Cu;  // 002AFFFE lea edi, [esp+0x41C]
    CallAt(c, 0x002A9460, 0x002B000A);  // 002B0005 call 0x002A9460
    c.eax = c.edi;  // 002B000A mov eax, edi
    c.esp = c.esp + 0xCu;  // 002B000C add esp, 0x0C
    c.edx = c.eax;  // 002B000F mov edx, eax
loc_002B0011:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002B0011 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002B0013 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002B0011;  // 002B0016 jnz 0x002B0011
    c.eax = c.eax - c.edx;  // 002B0018 sub eax, edx
    c.ebp = c.ebp - 1u;  // 002B001A dec ebp
    c.edi = c.ebp;  // 002B001B mov edi, ebp
    c.ecx = c.ecx;  // 002B001D lea ecx, [ecx]
loc_002B0020:
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x1u)));  // 002B0020 mov cl, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 002B0023 inc edi
    if ((c.ecx & 0xFF) != 0) goto loc_002B0020;  // 002B0026 jnz 0x002B0020
    c.ecx = c.eax;  // 002B0028 mov ecx, eax
    c.ecx = c.ecx >> 2u;  // 002B002A shr ecx, 0x02
    c.esi = c.edx;  // 002B002D mov esi, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 002B002F rep movsd
    c.ecx = c.eax;  // 002B0031 mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 002B0033 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 002B0036 rep movsb
    c.edi = Pop(c);  // 002B0038 pop edi
loc_002B0039:
    c.esi = Pop(c);  // 002B0039 pop esi
    c.ebp = Pop(c);  // 002B003A pop ebp
    c.ebx = Pop(c);  // 002B003B pop ebx
    c.esp = c.esp + 0x800u;  // 002B003C add esp, 0x800
    return Ret(c);  // 002B0042 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AFF40) { decomp::exact::Info_SetValueForKey(ctx); }

// the key in eax; the info string and the value on the stack
namespace decomp::exact {
// Info_SetValueForKey_Big: the same for a big info string (0x400 bytes): an error (Com_Error 1, 0x008336e8) for an
// info string already that long, the old pair removed by Info_RemoveKey_Big (0x2a9140, the string in ecx), and an
// error (0x008336a0) when the new pair would not fit; the pair appended all the same. eax, ecx and edx as the game
// leaves them; the frame's two buffers at the game's places from the entry esp
static void Info_SetValueForKey_Big(X86Context& c) {
    c.esp = c.esp - 0x800u;  // 002AFDB0 sub esp, 0x800
    Push(c, c.ebx);  // 002AFDB6 push ebx
    Push(c, c.ebp);  // 002AFDB7 push ebp
    c.ebp = R32(c.esp + 0x80Cu);  // 002AFDB8 mov ebp, [esp+0x80C]
    c.ebx = c.eax;  // 002AFDBF mov ebx, eax
    c.eax = c.ebp;  // 002AFDC1 mov eax, ebp
    Push(c, c.esi);  // 002AFDC3 push esi
    c.edx = c.eax + 0x1u;  // 002AFDC4 lea edx, [eax+0x01]
loc_002AFDC7:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002AFDC7 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002AFDC9 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002AFDC7;  // 002AFDCC jnz 0x002AFDC7
    c.eax = c.eax - c.edx;  // 002AFDCE sub eax, edx
    if (c.eax >= 0x400u) {  // 002AFDD5 jb 0x002AFDE6
        Push(c, 0x8336E8u);  // 002AFDD7 push 0x8336E8
        Push(c, 0x1u);  // 002AFDDC push 0x01
        CallAt(c, 0x002938F0, 0x002AFDE3);  // 002AFDDE call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002AFDE3 add esp, 0x08
    }
    c.edx = 0u;  // 002AFDE6 xor edx, edx
    c.ecx = 0u;  // 002AFDE8 xor ecx, ecx
    c.ebx = c.ebx;  // 002AFDEA lea ebx, [ebx]
loc_002AFDF0:
    c.esi = R32(c.esp + 0x814u);  // 002AFDF0 mov esi, [esp+0x814]
    SetLow8(c.eax, uint32_t(R8(c.ecx + c.esi * 1)));  // 002AFDF7 mov al, byte ptr [ecx+esi*1]
    if ((c.eax & 0xFF) == 0) goto loc_002AFE18;  // 002AFDFC jz 0x002AFE18
    if ((c.eax & 0xFF) == 0x5Cu) goto loc_002AFE0F;  // 002AFE00 jz 0x002AFE0F
    if ((c.eax & 0xFF) == 0x3Bu) goto loc_002AFE0F;  // 002AFE04 jz 0x002AFE0F
    if ((c.eax & 0xFF) == 0x22u) goto loc_002AFE0F;  // 002AFE08 jz 0x002AFE0F
    W8(c.esp + c.edx * 1 + 0xCu, uint8_t((c.eax & 0xFF)));  // 002AFE0A mov byte ptr [esp+edx*1+0x0C], al
    c.edx = c.edx + 1u;  // 002AFE0E inc edx
loc_002AFE0F:
    c.ecx = c.ecx + 1u;  // 002AFE0F inc ecx
    if (int32_t(c.ecx) < int32_t(0x3FFu)) goto loc_002AFDF0;  // 002AFE16 jl 0x002AFDF0
loc_002AFE18:
    Push(c, 0x5Cu);  // 002AFE18 push 0x5C
    Push(c, c.ebx);  // 002AFE1A push ebx
    W8(c.esp + c.edx * 1 + 0x14u, uint8_t(0x0u));  // 002AFE1B mov byte ptr [esp+edx*1+0x14], 0x00
    CallAt(c, 0x001EF5E0, 0x002AFE25);  // 002AFE20 call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 002AFE25 add esp, 0x08
    if (c.eax != 0) {  // 002AFE2A jz 0x002AFE3D
        Push(c, c.esi);  // 002AFE2C push esi
        Push(c, c.ebx);  // 002AFE2D push ebx
        Push(c, 0x833784u);  // 002AFE2E push 0x833784
        Push(c, 0x1u);  // 002AFE33 push 0x01
        CallAt(c, 0x002938F0, 0x002AFE3A);  // 002AFE35 call 0x002938F0
        c.esp = c.esp + 0x10u;  // 002AFE3A add esp, 0x10
    }
    Push(c, 0x3Bu);  // 002AFE3D push 0x3B
    Push(c, c.ebx);  // 002AFE3F push ebx
    CallAt(c, 0x001EF5E0, 0x002AFE45);  // 002AFE40 call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 002AFE45 add esp, 0x08
    if (c.eax != 0) {  // 002AFE4A jz 0x002AFE5D
        Push(c, c.esi);  // 002AFE4C push esi
        Push(c, c.ebx);  // 002AFE4D push ebx
        Push(c, 0x83374Cu);  // 002AFE4E push 0x83374C
        Push(c, 0x1u);  // 002AFE53 push 0x01
        CallAt(c, 0x002938F0, 0x002AFE5A);  // 002AFE55 call 0x002938F0
        c.esp = c.esp + 0x10u;  // 002AFE5A add esp, 0x10
    }
    Push(c, 0x22u);  // 002AFE5D push 0x22
    Push(c, c.ebx);  // 002AFE5F push ebx
    CallAt(c, 0x001EF5E0, 0x002AFE65);  // 002AFE60 call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 002AFE65 add esp, 0x08
    if (c.eax != 0) {  // 002AFE6A jz 0x002AFE7D
        Push(c, c.esi);  // 002AFE6C push esi
        Push(c, c.ebx);  // 002AFE6D push ebx
        Push(c, 0x83371Cu);  // 002AFE6E push 0x83371C
        Push(c, 0x1u);  // 002AFE73 push 0x01
        CallAt(c, 0x002938F0, 0x002AFE7A);  // 002AFE75 call 0x002938F0
        c.esp = c.esp + 0x10u;  // 002AFE7A add esp, 0x10
    }
    c.ecx = c.ebp;  // 002AFE7D mov ecx, ebp
    CallAt(c, 0x002A9140, 0x002AFE84);  // 002AFE7F call 0x002A9140
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xCu)));  // 002AFE84 mov al, byte ptr [esp+0x0C]
    if ((c.eax & 0xFF) == 0) goto loc_002AFF29;  // 002AFE8A jz 0x002AFF29
    Push(c, c.edi);  // 002AFE90 push edi
    c.eax = c.esp + 0x10u;  // 002AFE91 lea eax, [esp+0x10]
    Push(c, c.eax);  // 002AFE95 push eax
    Push(c, c.ebx);  // 002AFE96 push ebx
    Push(c, 0x833714u);  // 002AFE97 push 0x833714
    c.esi = 0x400u;  // 002AFE9C mov esi, 0x400
    c.edi = c.esp + 0x41Cu;  // 002AFEA1 lea edi, [esp+0x41C]
    CallAt(c, 0x002A9460, 0x002AFEAD);  // 002AFEA8 call 0x002A9460
    c.eax = c.edi;  // 002AFEAD mov eax, edi
    c.esp = c.esp + 0xCu;  // 002AFEAF add esp, 0x0C
    c.edx = c.eax + 0x1u;  // 002AFEB2 lea edx, [eax+0x01]
loc_002AFEB5:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002AFEB5 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002AFEB7 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002AFEB5;  // 002AFEBA jnz 0x002AFEB5
    c.eax = c.eax - c.edx;  // 002AFEBC sub eax, edx
    c.edx = c.eax;  // 002AFEBE mov edx, eax
    c.eax = c.ebp;  // 002AFEC0 mov eax, ebp
    c.esi = c.eax + 0x1u;  // 002AFEC2 lea esi, [eax+0x01]
loc_002AFEC5:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002AFEC5 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002AFEC7 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002AFEC5;  // 002AFECA jnz 0x002AFEC5
    c.eax = c.eax - c.esi;  // 002AFECC sub eax, esi
    c.eax = c.eax + c.edx;  // 002AFECE add eax, edx
    if (c.eax > 0x400u) {  // 002AFED5 jbe 0x002AFEF0
        c.ecx = R32(c.esp + 0x818u);  // 002AFED7 mov ecx, [esp+0x818]
        Push(c, c.ebp);  // 002AFEDE push ebp
        Push(c, c.ecx);  // 002AFEDF push ecx
        Push(c, c.ebx);  // 002AFEE0 push ebx
        Push(c, 0x8336A0u);  // 002AFEE1 push 0x8336A0
        Push(c, 0x1u);  // 002AFEE6 push 0x01
        CallAt(c, 0x002938F0, 0x002AFEED);  // 002AFEE8 call 0x002938F0
        c.esp = c.esp + 0x14u;  // 002AFEED add esp, 0x14
    }
    c.eax = c.esp + 0x410u;  // 002AFEF0 lea eax, [esp+0x410]
    c.edx = c.eax;  // 002AFEF7 mov edx, eax
    c.esp = c.esp;  // 002AFEF9 lea esp, [esp]
loc_002AFF00:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002AFF00 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002AFF02 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002AFF00;  // 002AFF05 jnz 0x002AFF00
    c.eax = c.eax - c.edx;  // 002AFF07 sub eax, edx
    c.ebp = c.ebp - 1u;  // 002AFF09 dec ebp
    c.edi = c.ebp;  // 002AFF0A mov edi, ebp
    c.esp = c.esp;  // 002AFF0C lea esp, [esp]
loc_002AFF10:
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x1u)));  // 002AFF10 mov cl, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 002AFF13 inc edi
    if ((c.ecx & 0xFF) != 0) goto loc_002AFF10;  // 002AFF16 jnz 0x002AFF10
    c.ecx = c.eax;  // 002AFF18 mov ecx, eax
    c.ecx = c.ecx >> 2u;  // 002AFF1A shr ecx, 0x02
    c.esi = c.edx;  // 002AFF1D mov esi, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 002AFF1F rep movsd
    c.ecx = c.eax;  // 002AFF21 mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 002AFF23 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 002AFF26 rep movsb
    c.edi = Pop(c);  // 002AFF28 pop edi
loc_002AFF29:
    c.esi = Pop(c);  // 002AFF29 pop esi
    c.ebp = Pop(c);  // 002AFF2A pop ebp
    c.ebx = Pop(c);  // 002AFF2B pop ebx
    c.esp = c.esp + 0x800u;  // 002AFF2C add esp, 0x800
    return Ret(c);  // 002AFF32 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AFDB0) { decomp::exact::Info_SetValueForKey_Big(ctx); }

// ---- from qcommon_small.cpp ----
// The common engine's small pieces: a file path's check before its folders are made, named cvars' values written
// out as text, the script's dynamic arrays of 12, 24 and 52-byte slots (filled allocations and pushes), and a value put
// in the global name map.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kStrstr = 0x001EFB10;
constexpr uint32_t kSnprintf = 0x001EEBFF;
}  // namespace

// FS_CreatePath: 1 when the path holds either of the two strings at 0x8380a4 and 0x8380a0 (".." and "::"), which the
// game refuses; else the path walked from its second character (each '\\' written back as it is) and 0
uint32_t FS_CreatePath(uint32_t path) {
    X86Context& ctx = *t_ctx;
    if (CallScratch(kStrstr, {}, {path, 0x008380A4})) return 1;
    if (CallScratch(kStrstr, {}, {path, 0x008380A0})) return 1;
    uint8_t c = at<uint8_t>(path, 1);
    ctx.ecx = (ctx.ecx & ~0xFFu) | c;
    for (uint32_t p = path + 1; c; p++) {
        if (at<uint8_t>(p, 0) == 0x5C) at<uint8_t>(p, 0) = 0x5C;
        c = at<uint8_t>(p, 1);
        ctx.ecx = (ctx.ecx & ~0xFFu) | c;
    }
    return 0;
}

// Cvar_WriteNamedValues: "name value" lines (the format at 0x834544) of each named cvar into a buffer, a missing
// cvar's value the empty string 0x82dfeb; 0 when the buffer runs out (_snprintf below 0), else 1
uint32_t Cvar_WriteNamedValues(uint32_t names, int32_t count, uint32_t buf, uint32_t size, uint32_t entry) {
    GameEsp game(entry - 0x10);
    for (int32_t i = 0; i < count; i++) {
        const uint32_t var = CallScratch(kCvarFindVar, {}, {at<uint32_t>(names + uint32_t(i) * 4, 0)});
        const uint32_t value = var ? at<uint32_t>(var, 4) : 0x0082DFEBu;
        const int32_t n = int32_t(CallScratch(kSnprintf, {{&X86Context::eax, value}},
                                              {buf, size, 0x00834544, at<uint32_t>(names + uint32_t(i) * 4, 0), value}));
        if (n < 0) return 0;
        buf += uint32_t(n);
        size -= uint32_t(n);
    }
    return 1;
}
}  // namespace

// the path in esi; the answer in eax
DECOMP_FUNC(00295EB0) {
    ctx.eax = decomp::FS_CreatePath(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the names, their count, the buffer and its size on the stack; the answer in eax
DECOMP_FUNC(0029C4F0) {
    using decomp::Arg;
    ctx.eax = decomp::Cvar_WriteNamedValues(Arg(ctx, 0), int32_t(Arg(ctx, 1)), Arg(ctx, 2), Arg(ctx, 3), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// ---- from sv_cm_small3.cpp ----
// Small server, collision, script, model and sound helpers, decompiled from drafts of tools/decomp/draft.py and checked against the original with made-up cases
// (tools/decomp/tests/sv_cm_small3.h).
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

// Com_RunAndTimeServerPacket (002A2510): (from address in ESI; msg on the stack): SV_PacketEvent(msg in EAX, the
// 5-word address by value), Sys_Milliseconds before and after while com_speeds is set (results unused).
void Com_RunAndTimeServerPacket(X86Context& c) {
    c.eax = R32(0x9403E8u);
    c.ecx = R32(c.eax + 0x20u);
    if (c.ecx != 0) {
        CallAt(c, 0x002B1CA0, 0x002A2521);
    }
    c.edx = R32(c.esi);
    c.eax = R32(c.esi + 0x4u);
    c.esp = c.esp - 0x14u;
    c.ecx = c.esp;
    W32(c.ecx, c.edx);
    c.edx = R32(c.esi + 0x8u);
    W32(c.ecx + 0x4u, c.eax);
    c.eax = R32(c.esi + 0xCu);
    W32(c.ecx + 0x8u, c.edx);
    c.edx = R32(c.esi + 0x10u);
    W32(c.ecx + 0xCu, c.eax);
    c.eax = R32(c.esp + 0x18u);
    W32(c.ecx + 0x10u, c.edx);
    CallAt(c, 0x002C9DE0, 0x002A254B);
    c.eax = R32(0x9403E8u);
    c.ecx = R32(c.eax + 0x20u);
    c.esp = c.esp + 0x14u;
    if (c.ecx != 0) {
        return Jump(c, 0x002B1CA0);
    }
    return Ret(c);
}

// Com_Quit_f (002A6DC0): Q3's Com_Quit_f without Sys_Quit (unless 0x00947b08): CL/SV/Com/FS shutdown.
void Com_Quit_f(X86Context& c) {
    c.ecx = R32(0x947B08u);
    c.eax = 0u;
    if (c.ecx == c.eax) {
        W32(0x93FC28u, R32(0x93FC28u) + 1u);
        if (R32(0x93FC28u) == 0) {
            W32(0x93FC28u, 0x1u);
        }
        W32(0x95F510u, c.eax);
        W32(0x95F4ECu, c.eax);
        CallAt(c, 0x002F08E0, 0x002A6DED);
        CallAt(c, 0x002D86B0, 0x002A6DF2);
        CallAt(c, 0x0029C5B0, 0x002A6DF7);
        Push(c, 0x1u);
        CallAt(c, 0x0029A5C0, 0x002A6DFE);
        c.ecx = Pop(c);
    }
    return Ret(c);
}

// Cmd_Invert_f (002A8840): invert, 0x002c5130 loadgame_continue, 0x002a8880 stringUsage, 0x002af760 frontend.
void Cmd_Invert_f(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x929C0Cu);
    ua = c.eax;
    W8(0x8DCE71u, uint8_t(0x1u));
    if (ua == 0) goto loc_002A886B;
    LoadSS(c, 0, R32(c.eax + 0x1Cu));
    if (!(c.xmm[0].f[0] > F(0x83EAFCu))) goto loc_002A886B;
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB34u);
    W32(c.eax + 0x1Cu, c.xmm[0].u[0]);
loc_002A886B:
    return Ret(c);
}

// Com_PrintfStub (002A9BE0): formats into a 32000-byte local (_vsprintf) and drops it (a disabled print).
void Com_PrintfStub(X86Context& c) {
    c.eax = 0x7D00u;
    CallAt(c, 0x001F0FB0, 0x002A9BEA);
    c.ecx = R32(c.esp + 0x7D04u);
    c.eax = c.esp + 0x7D08u;
    Push(c, c.eax);
    Push(c, c.ecx);
    c.edx = c.esp + 0x8u;
    Push(c, c.edx);
    CallAt(c, 0x001EEA95, 0x002A9C04);
    c.esp = c.esp + 0x7D0Cu;
    return Ret(c);
}

// Com_ParseError (002A9C10): (was FUN_002a9c10): __break 1 "File %s, line %i: %s" with the parse info at
// 0x008d4ca0.
void Com_ParseError(X86Context& c) {
    c.eax = 0x7D00u;
    CallAt(c, 0x001F0FB0, 0x002A9C1A);
    c.ecx = R32(c.esp + 0x7D04u);
    c.eax = c.esp + 0x7D08u;
    Push(c, c.eax);
    Push(c, c.ecx);
    c.edx = c.esp + 0x8u;
    Push(c, c.edx);
    CallAt(c, 0x001EEA95, 0x002A9C34);
    c.eax = c.esp + 0xCu;
    Push(c, c.eax);
    c.eax = R32(0x8D4CA0u);
    c.ecx = R32(c.eax + 0x80u);
    Push(c, c.ecx);
    c.eax = c.eax + 0x9Cu;
    Push(c, c.eax);
    Push(c, 0x8338B0u);
    Push(c, 0x1u);
    CallAt(c, 0x002938F0, 0x002A9C57);
    c.esp = c.esp + 0x7D20u;
    return Ret(c);
}

// ProneBlend_Update (002AD810): (blend in EDX, time in ESI): 0 without a running blend (+4) or with +0 set, or
// when a blend out has ended (start cleared); else 1 (an ended blend in clears its duration).
void ProneBlend_Update(X86Context& c) {
    c.eax = R32(c.edx + 0x4u);
    if (c.eax == 0) goto loc_002AD832;
    if (R32(c.edx) != 0x0u) goto loc_002AD832;
    c.ecx = R32(c.edx + 0x8u);
    if (c.ecx == 0) goto loc_002AD842;
    if (int32_t(c.ecx) >= 0) goto loc_002AD835;
    c.eax = c.eax - c.ecx;
    if (int32_t(c.eax) >= int32_t(c.esi)) goto loc_002AD842;
    W32(c.edx + 0x4u, 0x0u);
loc_002AD832:
    c.eax = 0u;
    return Ret(c);
loc_002AD835:
    c.ecx = c.ecx + c.eax;
    if (int32_t(c.ecx) >= int32_t(c.esi)) goto loc_002AD842;
    W32(c.edx + 0x8u, 0x0u);
loc_002AD842:
    c.eax = 0x1u;
    return Ret(c);
}

// Cmd_Frontend_f (002AF760)
void Cmd_Frontend_f(X86Context& c) {
    if (R32(0x934248u) <= 0x1u) goto loc_002AF77A;
    c.eax = R32(0x92DF94u);
    if (uint32_t(R8(c.eax)) != 0x31u) goto loc_002AF77A;
    W8(0x95F914u, uint8_t(0x0u));
loc_002AF77A:
    return Ret(c);
}

// Loc_FindScopedEntryValue (002C52E0): (name in EAX, prefix in ECX): Loc_FindEntryValue of "prefix_name".
void Loc_FindScopedEntryValue(X86Context& c) {
    c.esp = c.esp - 0x100u;
    Push(c, c.eax);
    Push(c, c.ecx);
    c.edx = c.esp + 0x8u;
    Push(c, 0x82D7D0u);
    Push(c, c.edx);
    CallAt(c, 0x001EE901, 0x002C52F7);
    c.edx = c.esp + 0x10u;
    CallAt(c, 0x002C5260, 0x002C5300);
    c.esp = c.esp + 0x110u;
    return Ret(c);
}

// Loc_FindScopedStringEntry (002C53D0): (name in EAX, prefix in ECX): Loc_FindStringEntry of "prefix_name".
void Loc_FindScopedStringEntry(X86Context& c) {
    c.esp = c.esp - 0x100u;
    Push(c, c.eax);
    Push(c, c.ecx);
    c.edx = c.esp + 0x8u;
    Push(c, 0x82D7D0u);
    Push(c, c.edx);
    CallAt(c, 0x001EE901, 0x002C53E7);
    c.eax = R32(c.esp + 0x114u);
    Push(c, c.eax);
    c.edx = c.esp + 0x14u;
    CallAt(c, 0x002C5310, 0x002C53F8);
    c.esp = c.esp + 0x114u;
    return Ret(c);
}

// Loc_ResetGlobalStringFile (002CA5C0): / 0x002ca5d0 (two identical copies): Loc_ResetStringFileState(0x0095fe70,
// 0).
void Loc_ResetGlobalStringFile(X86Context& c) {
    Push(c, c.ebx);
    Push(c, 0x0u);
    c.ebx = 0x95FE70u;
    CallAt(c, 0x002C5AC0, 0x002CA5CD);
    c.ebx = Pop(c);
    return Ret(c);
}

// Loc_ResetGlobalStringFile_2 (002CA5D0)
void Loc_ResetGlobalStringFile_2(X86Context& c) {
    Push(c, c.ebx);
    Push(c, 0x0u);
    c.ebx = 0x95FE70u;
    CallAt(c, 0x002C5AC0, 0x002CA5DD);
    c.ebx = Pop(c);
    return Ret(c);
}

// Loc_ClearStrings (002CA5E0): empties the localized-string map (0x0095fee8) and the two current-file strings.
void Loc_ClearStrings(X86Context& c) {
    c.eax = R32(0x95FEECu);
    c.ecx = R32(c.eax + 0x4u);
    Push(c, c.ecx);
    c.ecx = 0x95FEE8u;
    CallAt(c, 0x000200D0, 0x002CA5F3);
    c.eax = R32(0x95FEECu);
    W32(c.eax + 0x4u, c.eax);
    c.eax = R32(0x95FEECu);
    W32(0x95FEF0u, 0x0u);
    W32(c.eax, c.eax);
    c.eax = R32(0x95FEECu);
    Push(c, 0x0u);
    W32(c.eax + 0x8u, c.eax);
    Push(c, 0x82DFEBu);
    c.ecx = 0x95FE74u;
    W32(0x95FE70u, 0x0u);
    CallAt(c, 0x00015920, 0x002CA62F);
    Push(c, 0x0u);
    Push(c, 0x82DFEBu);
    c.ecx = 0x95FE90u;
    CallAt(c, 0x00015920, 0x002CA640);
    return Ret(c);
}

// Loc_FindGlobalFlagBit (002CA650): (name in EDX): Loc_FindFlagBit in the string file state 0x0095fe70.
void Loc_FindGlobalFlagBit(X86Context& c) {
    Push(c, 0x95FE70u);
    CallAt(c, 0x002C5700, 0x002CA65A);
    return Ret(c);
}

// Loc_ListStringFiles (002CFC70): (list std::string in ESI): the ".str" files under `dir` ("dir/file;" each,
// Loc_LoadStringDir_r); their count (0x00929cd8).
void Loc_ListStringFiles(X86Context& c) {
    Push(c, 0x0u);
    Push(c, 0x82DFEBu);
    c.ecx = c.esi;
    W32(0x929CD8u, 0x0u);
    CallAt(c, 0x00015920, 0x002CFC88);
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.esi);
    Push(c, c.eax);
    Push(c, 0x833200u);
    CallAt(c, 0x002CA430, 0x002CFC98);
    c.eax = R32(0x929CD8u);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// Think_ScriptLinked (002E74F0): think for script-linked entities: next think level_time + 1, G_GeneralLink while
// linked.
void Think_ScriptLinked(X86Context& c) {
    c.eax = R32(0x98540Cu);
    c.ecx = c.eax + 0x1u;
    c.eax = R32(c.esp + 0x4u);
    W32(c.eax + 0x328u, c.ecx);
    c.ecx = R32(c.eax + 0x3CCu);
    if (c.ecx != 0) {
        return Jump(c, 0x002E6490);
    }
    return Ret(c);
}
}  // namespace
}  // namespace

namespace decomp::exact {
// FS_ListFiles (002A1FB0): FS_ListFilteredFiles(path, extension, null, count).
static void FS_ListFiles(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 002A1FB0 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 002A1FB4 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 002A1FB8 mov edx, [esp+0x04]
    Push(c, c.eax);  // 002A1FBC push eax
    Push(c, 0x0u);  // 002A1FBD push 0x00
    Push(c, c.ecx);  // 002A1FBF push ecx
    Push(c, c.edx);  // 002A1FC0 push edx
    CallAt(c, 0x0029EA80, 0x002A1FC6);  // 002A1FC1 call 0x0029EA80
    c.esp = c.esp + 0x10u;  // 002A1FC6 add esp, 0x10
    return Ret(c);  // 002A1FC9 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002A1FB0) { decomp::exact::FS_ListFiles(ctx); }
DECOMP_FUNC(002A2510) { decomp::Com_RunAndTimeServerPacket(ctx); }
DECOMP_FUNC(002A6DC0) { decomp::Com_Quit_f(ctx); }
DECOMP_FUNC(002A8840) { decomp::Cmd_Invert_f(ctx); }
DECOMP_FUNC(002A9BE0) { decomp::Com_PrintfStub(ctx); }
DECOMP_FUNC(002A9C10) { decomp::Com_ParseError(ctx); }
DECOMP_FUNC(002AD810) { decomp::ProneBlend_Update(ctx); }
DECOMP_FUNC(002AF760) { decomp::Cmd_Frontend_f(ctx); }
namespace decomp::exact {
// Cmd_Cg_f (002AFB90)
static void Cmd_Cg_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x934248u);  // 002AFB90 mov eax, [0x00934248]
    c.ecx = 0x1u;  // 002AFB95 mov ecx, 0x01
    ua = c.eax; ub = c.ecx;
    c.eax = R32(0x95F4FCu);  // 002AFB9C mov eax, [0x0095F4FC]
    if (int32_t(ua) > int32_t(ub)) {  // 002AFBA1 jle 0x002AFBA7
        W32(c.eax + 0x4u, R32(c.eax + 0x4u) | c.ecx);  // 002AFBA3 or [eax+0x04], ecx
        return Ret(c);  // 002AFBA6 ret
    }
    c.edx = R32(c.eax + 0x4u);  // 002AFBA7 mov edx, [eax+0x04]
    Push(c, c.esi);  // 002AFBAA push esi
    c.esi = R32(c.eax + 0x4u);  // 002AFBAB mov esi, [eax+0x04]
    c.edx = ~c.edx;  // 002AFBAE not edx
    c.edx = c.edx ^ c.esi;  // 002AFBB0 xor edx, esi
    c.edx = c.edx & c.ecx;  // 002AFBB2 and edx, ecx
    c.ecx = c.esi;  // 002AFBB4 mov ecx, esi
    c.ecx = c.ecx ^ c.edx;  // 002AFBB6 xor ecx, edx
    W32(c.eax + 0x4u, c.ecx);  // 002AFBB8 mov [eax+0x04], ecx
    c.esi = Pop(c);  // 002AFBBB pop esi
    return Ret(c);  // 002AFBBC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AFB90) { decomp::exact::Cmd_Cg_f(ctx); }
namespace decomp::exact {
// Cmd_RenderEnts_f (002AFC90)
static void Cmd_RenderEnts_f(X86Context& c) {
    c.eax = R32(0x95F4F8u);  // 002AFC90 mov eax, [0x0095F4F8]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1A4u)));  // 002AFC95 mov cl, byte ptr [eax+0x1A4]
    SetLow8(c.ecx, ((c.ecx & 0xFF) == 0) ? 1u : 0u);  // 002AFC9D setz cl
    W8(c.eax + 0x1A4u, uint8_t((c.ecx & 0xFF)));  // 002AFCA0 mov byte ptr [eax+0x1A4], cl
    return Ret(c);  // 002AFCA6 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AFC90) { decomp::exact::Cmd_RenderEnts_f(ctx); }
DECOMP_FUNC(002C52E0) { decomp::Loc_FindScopedEntryValue(ctx); }
DECOMP_FUNC(002C53D0) { decomp::Loc_FindScopedStringEntry(ctx); }
DECOMP_FUNC(002CA5C0) { decomp::Loc_ResetGlobalStringFile(ctx); }
DECOMP_FUNC(002CA5D0) { decomp::Loc_ResetGlobalStringFile_2(ctx); }
DECOMP_FUNC(002CA5E0) { decomp::Loc_ClearStrings(ctx); }
DECOMP_FUNC(002CA650) { decomp::Loc_FindGlobalFlagBit(ctx); }
DECOMP_FUNC(002CFC70) { decomp::Loc_ListStringFiles(ctx); }
DECOMP_FUNC(002E74F0) { decomp::Think_ScriptLinked(ctx); }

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
}  // namespace

// GameApi_Break_2F4BB0 (002F4BB0): tail jump to the debug break check at 0x42460
void GameApi_Break_2F4BB0(X86Context& c) {
    return Jump(c, 0x00042460);  // 002F4BB0 jmp 0x00042460
}

// GameApi_Break_2F4BC0 (002F4BC0): tail jump to the debug break check at 0x42460
void GameApi_Break_2F4BC0(X86Context& c) {
    return Jump(c, 0x00042460);  // 002F4BC0 jmp 0x00042460
}

// ScrField_Break_2F4EF0 (002F4EF0): tail jump to the debug break check at 0x42460
void ScrField_Break_2F4EF0(X86Context& c) {
    return Jump(c, 0x00042460);  // 002F4EF0 jmp 0x00042460
}
}  // namespace
DECOMP_FUNC(002F4BB0) { decomp::GameApi_Break_2F4BB0(ctx); }
DECOMP_FUNC(002F4BC0) { decomp::GameApi_Break_2F4BC0(ctx); }
DECOMP_FUNC(002F4EF0) { decomp::ScrField_Break_2F4EF0(ctx); }

// ---- from a3_r10.cpp ----
// Small common, client, server and winding helpers in 0x2A0000-0x2F3FFF (batch r10),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r10.h, autotest.py) and in play where reached.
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

// Com_SplitTime (002A8890): a time in seconds (eax, at most 359999) split into days, hours, minutes and seconds,
// stored through the four arguments (seconds first) (in: EAX, EDX)
void Com_SplitTime(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    if (int32_t(c.esi) > int32_t(0x57E3Fu)) {
        c.esi = 0x57E3Fu;
    }
    c.eax = c.esi;
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;
    c.ecx = 0x15180u;
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x2A88A8, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2A88A8, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2A88A8, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }
    c.eax = 0xC22E4507u;
    c.ecx = c.edx;
    c.esi = c.esi - c.ecx;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.esi); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = c.edx + c.esi;
    c.edx = uint32_t(int32_t(c.edx) >> 16u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    c.edx = R32(c.esp + 0x14u);
    W32(c.edx, c.eax);
    c.eax = c.ecx;
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;
    c.esi = 0xE10u;
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x2A88CF, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2A88CF, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2A88CF, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }
    c.eax = 0x91A2B3C5u;
    c.esi = c.edx;
    c.ecx = c.ecx - c.esi;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = c.edx + c.ecx;
    c.ecx = R32(c.esp + 0x10u);
    c.edx = uint32_t(int32_t(c.edx) >> 11u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    W32(c.ecx, c.eax);
    c.eax = c.esi;
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;
    c.ecx = 0x3Cu;
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x2A88F6, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2A88F6, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2A88F6, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }
    c.eax = 0x88888889u;
    c.ecx = c.edx;
    c.esi = c.esi - c.ecx;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.esi); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = c.edx + c.esi;
    c.edx = uint32_t(int32_t(c.edx) >> 5u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    c.edx = R32(c.esp + 0xCu);
    W32(c.edx, c.eax);
    c.eax = R32(c.esp + 0x8u);
    W32(c.eax, c.ecx);
    c.esi = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace

DECOMP_FUNC(002A8890) { decomp::Com_SplitTime(ctx); }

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

// Q_EmptyUnused_248880 (00248880): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Q_EmptyUnused_248880(X86Context& c) {
    return Ret(c);
}

// Q_EmptyUnused_248890 (00248890): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Q_EmptyUnused_248890(X86Context& c) {
    return Ret(c);
}

// Q_EmptyUnused_2488A0 (002488A0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Q_EmptyUnused_2488A0(X86Context& c) {
    return Ret(c);
}

// Q_EmptyUnused_2488B0 (002488B0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Q_EmptyUnused_2488B0(X86Context& c) {
    return Ret(c);
}

// Cmd_EmptyUnused_248C20 (00248C20)
void Cmd_EmptyUnused_248C20(X86Context& c) {
    return Ret(c);
}

// Cmd_EmptyUnused_28CCE0 (0028CCE0)
void Cmd_EmptyUnused_28CCE0(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_292F70 (00292F70)
void Com_EmptyUnused_292F70(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_292F80 (00292F80)
void Com_EmptyUnused_292F80(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_296761 (00296761)
void Com_EmptyUnused_296761(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2A81C0 (002A81C0)
void Com_EmptyUnused_2A81C0(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2A81D0 (002A81D0)
void Com_EmptyUnused_2A81D0(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2A81F0 (002A81F0)
void Com_EmptyUnused_2A81F0(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2A83B0 (002A83B0)
void Com_EmptyUnused_2A83B0(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2A83C0 (002A83C0)
void Com_EmptyUnused_2A83C0(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2A83D0 (002A83D0)
void Com_EmptyUnused_2A83D0(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2A83F0 (002A83F0)
void Com_EmptyUnused_2A83F0(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2A8400 (002A8400)
void Com_EmptyUnused_2A8400(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2A8DA0 (002A8DA0)
void Com_EmptyUnused_2A8DA0(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2A8DB0 (002A8DB0)
void Com_EmptyUnused_2A8DB0(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2A8DC0 (002A8DC0)
void Com_EmptyUnused_2A8DC0(X86Context& c) {
    return Ret(c);
}

// Q_EmptyUnused_2A9480 (002A9480): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Q_EmptyUnused_2A9480(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2AC440 (002AC440)
void Com_EmptyUnused_2AC440(X86Context& c) {
    return Ret(c);
}
}  // namespace
}  // namespace
namespace decomp::exact {
// Com_EmptyUnused_234AC0 (00234AC0)
static void Com_EmptyUnused_234AC0(X86Context& c) {
    return Ret(c);  // 00234AC0 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00234AC0) { decomp::exact::Com_EmptyUnused_234AC0(ctx); }
DECOMP_FUNC(00248880) { decomp::Q_EmptyUnused_248880(ctx); }
DECOMP_FUNC(00248890) { decomp::Q_EmptyUnused_248890(ctx); }
DECOMP_FUNC(002488A0) { decomp::Q_EmptyUnused_2488A0(ctx); }
DECOMP_FUNC(002488B0) { decomp::Q_EmptyUnused_2488B0(ctx); }
DECOMP_FUNC(00248C20) { decomp::Cmd_EmptyUnused_248C20(ctx); }
DECOMP_FUNC(0028CCE0) { decomp::Cmd_EmptyUnused_28CCE0(ctx); }
DECOMP_FUNC(00292F70) { decomp::Com_EmptyUnused_292F70(ctx); }
DECOMP_FUNC(00292F80) { decomp::Com_EmptyUnused_292F80(ctx); }
namespace decomp::exact {
// Com_EmptyUnused_2935C0 (002935C0)
static void Com_EmptyUnused_2935C0(X86Context& c) {
    return Ret(c);  // 002935C0 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002935C0) { decomp::exact::Com_EmptyUnused_2935C0(ctx); }
namespace decomp::exact {
// Com_EmptyUnused_2935D0 (002935D0)
static void Com_EmptyUnused_2935D0(X86Context& c) {
    return Ret(c);  // 002935D0 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002935D0) { decomp::exact::Com_EmptyUnused_2935D0(ctx); }
namespace decomp::exact {
// Com_EmptyUnused_2935E0 (002935E0)
static void Com_EmptyUnused_2935E0(X86Context& c) {
    return Ret(c);  // 002935E0 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002935E0) { decomp::exact::Com_EmptyUnused_2935E0(ctx); }
namespace decomp::exact {
// Com_EmptyUnused_293660 (00293660)
static void Com_EmptyUnused_293660(X86Context& c) {
    return Ret(c);  // 00293660 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293660) { decomp::exact::Com_EmptyUnused_293660(ctx); }
namespace decomp::exact {
// Com_EmptyUnused_293670 (00293670)
static void Com_EmptyUnused_293670(X86Context& c) {
    return Ret(c);  // 00293670 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293670) { decomp::exact::Com_EmptyUnused_293670(ctx); }
namespace decomp::exact {
// Sys_EmptyUnused_293830 (00293830)
static void Sys_EmptyUnused_293830(X86Context& c) {
    return Ret(c);  // 00293830 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293830) { decomp::exact::Sys_EmptyUnused_293830(ctx); }
namespace decomp::exact {
// Sys_EmptyUnused_293840 (00293840)
static void Sys_EmptyUnused_293840(X86Context& c) {
    return Ret(c);  // 00293840 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293840) { decomp::exact::Sys_EmptyUnused_293840(ctx); }
namespace decomp::exact {
// Com_EmptyUnused_293880 (00293880)
static void Com_EmptyUnused_293880(X86Context& c) {
    return Ret(c);  // 00293880 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293880) { decomp::exact::Com_EmptyUnused_293880(ctx); }
namespace decomp::exact {
// Com_EmptyUnused_2938F1 (002938F1)
static void Com_EmptyUnused_2938F1(X86Context& c) {
    return Ret(c);  // 002938F1 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002938F1) { decomp::exact::Com_EmptyUnused_2938F1(ctx); }
namespace decomp::exact {
// Com_EmptyUnused_293920 (00293920)
static void Com_EmptyUnused_293920(X86Context& c) {
    return Ret(c);  // 00293920 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293920) { decomp::exact::Com_EmptyUnused_293920(ctx); }
namespace decomp::exact {
// Com_EmptyUnused_293930 (00293930)
static void Com_EmptyUnused_293930(X86Context& c) {
    return Ret(c);  // 00293930 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293930) { decomp::exact::Com_EmptyUnused_293930(ctx); }
namespace decomp::exact {
// Com_EmptyUnused_293940 (00293940)
static void Com_EmptyUnused_293940(X86Context& c) {
    return Ret(c);  // 00293940 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293940) { decomp::exact::Com_EmptyUnused_293940(ctx); }
namespace decomp::exact {
// Com_EmptyUnused_293950 (00293950)
static void Com_EmptyUnused_293950(X86Context& c) {
    return Ret(c);  // 00293950 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293950) { decomp::exact::Com_EmptyUnused_293950(ctx); }
namespace decomp::exact {
// Com_EmptyUnused_293C70 (00293C70)
static void Com_EmptyUnused_293C70(X86Context& c) {
    return Ret(c);  // 00293C70 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293C70) { decomp::exact::Com_EmptyUnused_293C70(ctx); }
DECOMP_FUNC(00296761) { decomp::Com_EmptyUnused_296761(ctx); }
DECOMP_FUNC(002A81C0) { decomp::Com_EmptyUnused_2A81C0(ctx); }
DECOMP_FUNC(002A81D0) { decomp::Com_EmptyUnused_2A81D0(ctx); }
DECOMP_FUNC(002A81F0) { decomp::Com_EmptyUnused_2A81F0(ctx); }
DECOMP_FUNC(002A83B0) { decomp::Com_EmptyUnused_2A83B0(ctx); }
DECOMP_FUNC(002A83C0) { decomp::Com_EmptyUnused_2A83C0(ctx); }
DECOMP_FUNC(002A83D0) { decomp::Com_EmptyUnused_2A83D0(ctx); }
DECOMP_FUNC(002A83F0) { decomp::Com_EmptyUnused_2A83F0(ctx); }
DECOMP_FUNC(002A8400) { decomp::Com_EmptyUnused_2A8400(ctx); }
DECOMP_FUNC(002A8DA0) { decomp::Com_EmptyUnused_2A8DA0(ctx); }
DECOMP_FUNC(002A8DB0) { decomp::Com_EmptyUnused_2A8DB0(ctx); }
DECOMP_FUNC(002A8DC0) { decomp::Com_EmptyUnused_2A8DC0(ctx); }
DECOMP_FUNC(002A9480) { decomp::Q_EmptyUnused_2A9480(ctx); }
namespace decomp::exact {
// Com_EmptyUnused_2AA150 (002AA150)
static void Com_EmptyUnused_2AA150(X86Context& c) {
    return Ret(c);  // 002AA150 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA150) { decomp::exact::Com_EmptyUnused_2AA150(ctx); }
DECOMP_FUNC(002AC440) { decomp::Com_EmptyUnused_2AC440(ctx); }

// ---- from a3_r12.cpp ----
// Run-on parts and small renderer, client game, stream, effects command, network and server functions (batch r12),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r12.h, autotest.py) and in play where reached.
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

// Com_BigFloat (002A97E0): a jump through the float byte order function (_BigFloat, 0x934A58)
void Com_BigFloat(X86Context& c) {
    return Jump(c, R32(0x934A58u));
}

// Com_LoadMpExe_f (002CF920): the load_mp_exe command: the sound stopped, the movie stream closed (0x316320), the
// session state (0x8DD120..0x8DD12C, 0x8DCF1C) saved, the launch path formatted, the devices shut down (0xC9910),
// the launch loading screen drawn, the display kept (D3DDevice_PersistDisplay) and the multiplayer executable
// launched (0x1E6D5C)
void Com_LoadMpExe_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF8u;
    c.esp = c.esp - 0xC48u;
    Push(c, c.esi);
    c.esi = R32(0x95F4CCu);
    Push(c, c.edi);
    CallAt(c, 0x002C8BC0, 0x002CF939);
    Push(c, 0x0u);
    CallAt(c, 0x00316320, 0x002CF940);
    c.esp = c.esp + 0x4u;
    CallAt(c, 0x000C3700, 0x002CF948);
    c.edx = R32(0x95F6FCu);
    c.eax = R32(c.edx + 0x4u);
    ua = c.eax; ub = 0x2u;
    W32(0x8DD128u, c.eax);
    if (ua != ub) goto loc_002CF9C7;
    ua = R32(c.edx + 0x4470u); ub = 0x1u;
    c.eax = R32(c.edx + 0x44D0u);
    if (ua == ub) {
        c.eax = 0u;
    }
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFE8u));
    SetLow8(c.eax, uint32_t(R8(c.eax + c.edx * 1 + 0x6Cu)));
    SetLow8(c.eax, (c.eax & 0xFF) & 0x1u);
    W8(0x8DD1CDu, uint8_t((c.eax & 0xFF)));
    c.eax = 0u;
    c.ecx = 0x81u;
    c.edi = 0x8DCF1Cu;
    x86_rep_stos(c, kernel::g_base, 4);
    ua = R32(c.edx + 0x4u); ub = 0x2u;
    W32(c.esp + 0xCu, c.edx);
    if (ua != ub) goto loc_002CF9B2;
    Push(c, 0x8DCF1Cu);
    CallAt(c, 0x00379EC6, 0x002CF99F);
    CallAt(c, 0x00221450, 0x002CF9A4);
    ua = c.eax;
    c.edx = R32(0x95F6FCu);
    if (ua != 0) goto loc_002CF9B2;
    SetLow8(c.eax, 0x1u);
    goto loc_002CF9B4;
loc_002CF9B2:
    SetLow8(c.eax, 0u);
loc_002CF9B4:
    W8(0x8DD120u, uint8_t((c.eax & 0xFF)));
    c.ecx = R32(c.edx + 0x4470u);
    W32(0x8DD124u, c.ecx);
    goto loc_002CF9D7;
loc_002CF9C7:
    if (c.eax != 0) goto loc_002CF9D7;
    c.edx = R32(c.edx + 0x446Cu);
    W32(0x8DD12Cu, c.edx);
loc_002CF9D7:
    Push(c, 0x832F68u);
    Push(c, 0x82DDD4u);
    c.eax = c.esp + 0x18u;
    Push(c, 0x40u);
    c.ecx = 0xE9u;
    c.esi = 0x8DCE30u;
    c.edi = c.esp + 0x5Cu;
    Push(c, c.eax);
    x86_rep_movs(c, kernel::g_base, 4);
    CallAt(c, 0x001EEBFF, 0x002CF9FD);
    c.esp = c.esp + 0x10u;
    CallAt(c, 0x00064570, 0x002CFA05);
    CallAt(c, 0x000C9910, 0x002CFA0A);
    c.eax = 0xFFu;
    W32(0x95F63Cu, 0x0u);
    CallAt(c, 0x0032ED10, 0x002CFA1E);
    CallAt(c, 0x003E6720, 0x002CFA23);
    c.ecx = c.esp + 0x50u;
    Push(c, c.ecx);
    c.edx = c.esp + 0x14u;
    Push(c, c.edx);
    CallAt(c, 0x001E6D5C, 0x002CFA32);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// Com_Reboot_f (002CFA40): the reboot command: the saved profile values (0x8DCE44, 0x8DCE48) kept below 14, the
// session state saved, the launch path formatted, the devices shut down (0xC9910), the launch loading screen drawn,
// the display kept (D3DDevice_PersistDisplay) and the title launched again (0x1E6D5C) (in: EAX)
void Com_Reboot_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF8u;
    c.esp = c.esp - 0xC44u;
    SetLow8(c.eax, uint32_t(R8(0x95EE08u)));
    Push(c, c.ebx);
    Push(c, c.esi);
    ua = (c.eax & 0xFF);
    c.eax = R32(0x8DCE48u);
    Push(c, c.edi);
    c.ebx = 0x1u;
    if (ua == 0) {
        if (int32_t(c.eax) < int32_t(0xEu)) goto loc_002CFA8A;
        W8(0x95EE08u, uint8_t((c.ebx & 0xFF)));
        goto loc_002CFA74;
    }
    if (int32_t(c.eax) < int32_t(0xEu)) goto loc_002CFA8A;
loc_002CFA74:
    c.eax = 0xDu;
    W32(0x8DCE48u, c.eax);
    W8(0x8DCE54u, uint8_t((c.ebx & 0xFF)));
    W8(0x8DCE55u, uint8_t((c.ebx & 0xFF)));
loc_002CFA8A:
    c.ecx = R32(0x8DCE44u);
    if (int32_t(c.ecx) < int32_t(c.eax)) {
        c.ecx = c.eax;
        W32(0x8DCE44u, c.ecx);
    }
    if (int32_t(c.ecx) >= int32_t(0xEu)) {
        W32(0x8DCE44u, 0xDu);
    }
    c.esi = R32(0x95F6FCu);
    c.eax = R32(c.esi + 0x4u);
    ua = c.eax; ub = 0x2u;
    W32(0x8DD128u, c.eax);
    if (ua != ub) goto loc_002CFB1F;
    ua = R32(c.esi + 0x4470u); ub = c.ebx;
    c.eax = R32(c.esi + 0x44D0u);
    if (ua == ub) {
        c.eax = 0u;
    }
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFE8u));
    SetLow8(c.eax, uint32_t(R8(c.eax + c.esi * 1 + 0x6Cu)));
    SetLow8(c.eax, (c.eax & 0xFF) & (c.ebx & 0xFF));
    W8(0x8DD1CDu, uint8_t((c.eax & 0xFF)));
    c.eax = 0u;
    c.ecx = 0x81u;
    c.edi = 0x8DCF1Cu;
    x86_rep_stos(c, kernel::g_base, 4);
    if (R32(c.esi + 0x4u) != 0x2u) goto loc_002CFB0A;
    Push(c, 0x8DCF1Cu);
    CallAt(c, 0x00379EC6, 0x002CFAFD);
    CallAt(c, 0x00221450, 0x002CFB02);
    if (c.eax != 0) goto loc_002CFB0A;
    SetLow8(c.eax, (c.ebx & 0xFF));
    goto loc_002CFB0C;
loc_002CFB0A:
    SetLow8(c.eax, 0u);
loc_002CFB0C:
    W8(0x8DD120u, uint8_t((c.eax & 0xFF)));
    c.ecx = R32(c.esi + 0x4470u);
    W32(0x8DD124u, c.ecx);
    goto loc_002CFB2F;
loc_002CFB1F:
    if (c.eax != 0) goto loc_002CFB2F;
    c.edx = R32(c.esi + 0x446Cu);
    W32(0x8DD12Cu, c.edx);
loc_002CFB2F:
    SetLow8(c.eax, uint32_t(R8(0x95EE08u)));
    if ((c.eax & 0xFF) != 0) {
        W8(0x8DD1CCu, uint8_t((c.ebx & 0xFF)));
    }
    Push(c, 0x832F7Cu);
    Push(c, 0x82DDD4u);
    c.eax = c.esp + 0x18u;
    Push(c, 0x40u);
    c.ecx = 0xE9u;
    c.esi = 0x8DCE30u;
    c.edi = c.esp + 0x5Cu;
    Push(c, c.eax);
    x86_rep_movs(c, kernel::g_base, 4);
    CallAt(c, 0x001EEBFF, 0x002CFB64);
    c.esp = c.esp + 0x10u;
    CallAt(c, 0x00064570, 0x002CFB6C);
    CallAt(c, 0x000C9910, 0x002CFB71);
    c.eax = 0x96u;
    W32(0x95F63Cu, 0x0u);
    CallAt(c, 0x0032ED10, 0x002CFB85);
    CallAt(c, 0x003E6720, 0x002CFB8A);
    c.ecx = c.esp + 0x50u;
    Push(c, c.ecx);
    c.edx = c.esp + 0x14u;
    Push(c, c.edx);
    CallAt(c, 0x001E6D5C, 0x002CFB99);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
namespace decomp::exact {
// Sys_ForceCrash (00293850): 0x12345678 written to address 0, to crash on purpose
static void Sys_ForceCrash(X86Context& c) {
    W32(0x0u, 0x12345678u);  // 00293850 mov dword ptr [0x00000000], 0x12345678
    return Ret(c);  // 0029385A ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293850) { decomp::exact::Sys_ForceCrash(ctx); }
DECOMP_FUNC(002A97E0) { decomp::Com_BigFloat(ctx); }
DECOMP_FUNC(002CF920) { decomp::Com_LoadMpExe_f(ctx); }
DECOMP_FUNC(002CFA40) { decomp::Com_Reboot_f(ctx); }

// ---- from a3_r14.cpp ----
// Renderer, stream, file system, effects, sound bank and client functions with loops (batch r14),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r14.h, autotest.py) and in play where reached.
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

// Cvar_Shutdown (00299670): every cvar's strings and name freed through the hash chains and the cvar globals cleared
void Cvar_Shutdown(X86Context& c) {
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = 0u;
    c.ebx = 0u;
    goto loc_00299680;
loc_00299680:
    c.esi = R32(c.ebx + 0x9472F8u);
    if (c.esi == c.edi) goto loc_002996DD;
    c.ebx = c.ebx;
loc_00299690:
    c.eax = R32(c.esi + 0xCu);
    if (c.eax != c.edi) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x0029969D);
        c.esp = c.esp + 0x4u;
        W32(c.esi + 0xCu, c.edi);
    }
    c.eax = R32(c.esi + 0x4u);
    if (c.eax != c.edi) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002996B0);
        c.esp = c.esp + 0x4u;
        W32(c.esi + 0x4u, c.edi);
    }
    c.eax = R32(c.esi + 0x8u);
    if (c.eax != c.edi) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002996C3);
        c.esp = c.esp + 0x4u;
        W32(c.esi + 0x8u, c.edi);
    }
    c.eax = R32(c.esi);
    Push(c, c.eax);
    CallAt(c, 0x000428D0, 0x002996D1);
    W32(c.esi, c.edi);
    c.esi = R32(c.esi + 0x28u);
    c.esp = c.esp + 0x4u;
    if (c.esi != c.edi) goto loc_00299690;
loc_002996DD:
    W32(c.ebx + 0x9472F8u, c.edi);
    c.ebx = c.ebx + 0x4u;
    if (c.ebx < 0x400u) goto loc_00299680;
    W32(0x9476F8u, c.edi);
    W32(0x93FCECu, c.edi);
    W32(0x940358u, c.edi);
    W32(0x9403ECu, c.edi);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

}  // namespace
}  // namespace
DECOMP_FUNC(00299670) { decomp::Cvar_Shutdown(ctx); }
namespace decomp::exact {
static void Cvar_Set_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = 0x1000u;  // 0029E3D0 mov eax, 0x1000
    CallAt(c, 0x001F0FB0, 0x0029E3DA);  // 0029E3D5 call 0x001F0FB0
    Push(c, c.edi);  // 0029E3DA push edi
    c.edi = R32(0x934248u);  // 0029E3DB mov edi, [0x00934248]
    if (int32_t(c.edi) < int32_t(0x3u)) goto loc_0029E4C5;  // 0029E3E4 jl 0x0029E4C5
    Push(c, c.ebx);  // 0029E3EA push ebx
    Push(c, c.esi);  // 0029E3EB push esi
    c.ebx = 0x2u;  // 0029E3EC mov ebx, 0x02
    c.esi = 0u;  // 0029E3F1 xor esi, esi
    ua = c.edi; ub = c.ebx;
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 0029E3F5 mov byte ptr [esp+0x0C], 0x00
    if (int32_t(ua) <= int32_t(ub)) goto loc_0029E4A4;  // 0029E3FA jle 0x0029E4A4
    Push(c, c.ebp);  // 0029E400 push ebp
loc_0029E401:
    ua = c.ebx; ub = c.edi;
    c.eax = 0x82DFEBu;  // 0029E403 mov eax, 0x82DFEB
    if (ua < ub) {  // 0029E408 jnb 0x0029E411
        c.eax = R32(c.ebx * 4 + 0x92DF90u);  // 0029E40A mov eax, [ebx*4+0x92DF90]
    }
    c.eax = c.eax + 1u;  // 0029E411 inc eax
    c.edx = c.eax + 0x1u;  // 0029E412 lea edx, [eax+0x01]
loc_0029E415:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0029E415 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0029E417 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0029E415;  // 0029E41A jnz 0x0029E415
    c.eax = c.eax - c.edx;  // 0029E41C sub eax, edx
    c.ebp = c.eax + c.esi * 1;  // 0029E41E lea ebp, [eax+esi*1]
    if (int32_t(c.ebp) >= int32_t(0xFFEu)) goto loc_0029E4A3;  // 0029E427 jnl 0x0029E4A3
    ua = c.ebx; ub = c.edi;
    c.eax = 0x82DFEBu;  // 0029E42B mov eax, 0x82DFEB
    if (ua < ub) {  // 0029E430 jnb 0x0029E439
        c.eax = R32(c.ebx * 4 + 0x92DF90u);  // 0029E432 mov eax, [ebx*4+0x92DF90]
    }
    c.edx = c.eax;  // 0029E439 mov edx, eax
    goto loc_0029E440;  // 0029E43B jmp 0x0029E440
loc_0029E440:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0029E440 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0029E442 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0029E440;  // 0029E445 jnz 0x0029E440
    c.edi = c.esp + 0x10u;  // 0029E447 lea edi, [esp+0x10]
    c.eax = c.eax - c.edx;  // 0029E44B sub eax, edx
    c.edi = c.edi - 1u;  // 0029E44D dec edi
    c.edi = c.edi;  // 0029E44E mov edi, edi
loc_0029E450:
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x1u)));  // 0029E450 mov cl, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 0029E453 inc edi
    if ((c.ecx & 0xFF) != 0) goto loc_0029E450;  // 0029E456 jnz 0x0029E450
    c.ecx = c.eax;  // 0029E458 mov ecx, eax
    c.ecx = c.ecx >> 2u;  // 0029E45A shr ecx, 0x02
    c.esi = c.edx;  // 0029E45D mov esi, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 0029E45F rep movsd
    c.ecx = c.eax;  // 0029E461 mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 0029E463 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 0029E466 rep movsb
    c.ecx = R32(0x934248u);  // 0029E468 mov ecx, [0x00934248]
    c.eax = c.ecx - 0x1u;  // 0029E46E lea eax, [ecx-0x01]
    if (c.ebx == c.eax) goto loc_0029E492;  // 0029E473 jz 0x0029E492
    c.edi = c.esp + 0x10u;  // 0029E475 lea edi, [esp+0x10]
    c.edi = c.edi - 1u;  // 0029E479 dec edi
    c.ebx = c.ebx;  // 0029E47A lea ebx, [ebx]
loc_0029E480:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x1u)));  // 0029E480 mov al, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 0029E483 inc edi
    if ((c.eax & 0xFF) != 0) goto loc_0029E480;  // 0029E486 jnz 0x0029E480
    SetLow16(c.edx, uint32_t(R16(0x82D6E4u)));  // 0029E488 mov dx, word ptr [0x0082D6E4]
    W16(c.edi, uint16_t((c.edx & 0xFFFF)));  // 0029E48F mov word ptr [edi], dx
loc_0029E492:
    c.edi = R32(0x934248u);  // 0029E492 mov edi, [0x00934248]
    c.ebx = c.ebx + 1u;  // 0029E498 inc ebx
    ua = c.ebx; ub = c.ecx;
    c.esi = c.ebp;  // 0029E49B mov esi, ebp
    if (int32_t(ua) < int32_t(ub)) goto loc_0029E401;  // 0029E49D jl 0x0029E401
loc_0029E4A3:
    c.ebp = Pop(c);  // 0029E4A3 pop ebp
loc_0029E4A4:
    ua = c.edi; ub = 0x1u;
    c.esi = Pop(c);  // 0029E4A7 pop esi
    c.ebx = Pop(c);  // 0029E4A8 pop ebx
    c.eax = 0x82DFEBu;  // 0029E4A9 mov eax, 0x82DFEB
    if (ua > ub) {  // 0029E4AE jbe 0x0029E4B5
        c.eax = R32(0x92DF94u);  // 0029E4B0 mov eax, [0x0092DF94]
    }
    Push(c, 0x0u);  // 0029E4B5 push 0x00
    c.ecx = c.esp + 0x8u;  // 0029E4B7 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0029E4BB push ecx
    Push(c, c.eax);  // 0029E4BC push eax
    CallAt(c, 0x0029C030, 0x0029E4C2);  // 0029E4BD call 0x0029C030
    c.esp = c.esp + 0xCu;  // 0029E4C2 add esp, 0x0C
loc_0029E4C5:
    c.edi = Pop(c);  // 0029E4C5 pop edi
    c.esp = c.esp + 0x1000u;  // 0029E4C6 add esp, 0x1000
    return Ret(c);  // 0029E4CC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029E3D0) { decomp::exact::Cvar_Set_f(ctx); }

// ---- from a3_r15.cpp ----
// File system, cvar, command buffer, game spawn and asset loading functions with loops (batch r15),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r15.h, autotest.py) and in play where reached.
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

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// Cmd_SetViewpos_f (00258EB0): the setviewpos command: "GAME_CHEATSNOTENABLED" unless cheats are on (0x954F34), the
// usage unless there are four arguments (x y z yaw); else the player teleported there (TeleportPlayer), its view
// angles set to the yaw (0x24EBF0) and linked
void Cmd_SetViewpos_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x954F34u);
    c.esp = c.esp - 0x98u;
    if (c.eax == 0) {
        c.eax = R32(c.esp + 0x9Cu);
        c.eax = R32(c.eax + 0x224u);
        Push(c, c.eax);
        c.eax = 0x83BD78u;
        CallAt(c, 0x002BFFD0, 0x00258ED7);
        c.esp = c.esp + 0x4u;
        c.esp = c.esp + 0x98u;
        return Ret(c);
    }
    if (R32(0x934248u) != 0x5u) {
        c.ecx = R32(c.esp + 0x9Cu);
        c.eax = R32(c.ecx + 0x224u);
        Push(c, c.eax);
        c.eax = 0x83BC90u;
        CallAt(c, 0x002BFFD0, 0x00258F02);
        c.esp = c.esp + 0x4u;
        c.esp = c.esp + 0x98u;
        return Ret(c);
    }
    c.xmm[0] = X86Xmm{};
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = 0u;
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    W32(c.esp + 0x8u, c.xmm[0].u[0]);
    c.esi = 0u;
loc_00258F21:
    c.eax = R32(0x934248u);
    c.edi = c.edi + 1u;
    ua = c.edi; ub = c.eax;
    c.eax = 0x82DFEBu;
    if (ua < ub) {
        c.eax = R32(c.esi + 0x92DF94u);
    }
    Push(c, 0x7Fu);
    Push(c, c.eax);
    c.edx = c.esp + 0x28u;
    Push(c, c.edx);
    CallAt(c, 0x001EED80, 0x00258F43);
    c.eax = c.esp + 0x2Cu;
    Push(c, c.eax);
    W8(c.esp + 0xAFu, uint8_t(0x0u));
    CallAt(c, 0x001EF056, 0x00258F55);
    FstpF(c, c.esp + c.esi + 0x24u);
    c.esi = c.esi + 0x4u;
    c.esp = c.esp + 0x10u;
    if (int32_t(c.esi) < int32_t(0xCu)) goto loc_00258F21;
    ua = R32(0x934248u); ub = 0x4u;
    c.eax = 0x82DFEBu;
    if (ua > ub) {
        c.eax = R32(0x92DFA0u);
    }
    Push(c, 0x7Fu);
    Push(c, c.eax);
    c.ecx = c.esp + 0x28u;
    Push(c, c.ecx);
    CallAt(c, 0x001EED80, 0x00258F84);
    c.edx = c.esp + 0x2Cu;
    Push(c, c.edx);
    W8(c.esp + 0xAFu, uint8_t(0x0u));
    CallAt(c, 0x001EF056, 0x00258F96);
    FstpF(c, c.esp + 0x1Cu);
    c.edi = R32(c.esp + 0xB4u);
    c.esp = c.esp + 0x10u;
    c.ecx = c.esp + 0x14u;
    c.eax = c.edi;
    CallAt(c, 0x0024EEC0, 0x00258FAF);
    c.eax = c.esp + 0x8u;
    c.edx = c.edi;
    CallAt(c, 0x0024EBF0, 0x00258FBA);
    CallAt(c, 0x002D7FE0, 0x00258FBF);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0x98u;
    return Ret(c);
}

}  // namespace
}  // namespace
DECOMP_FUNC(00258EB0) { decomp::Cmd_SetViewpos_f(ctx); }
namespace decomp::exact {
// Cvar_WriteSetCommands (0029BE80): a "set name "value"" line written to the file (argument) for every cvar other
// than cl_cdkey without the flags 0x12C0 (best name from what it writes: it is the non-archived counterpart of
// Cvar_WriteVariables)
static void Cvar_WriteSetCommands(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x400u;  // 0029BE80 sub esp, 0x400
    Push(c, c.ebx);  // 0029BE86 push ebx
    c.ebx = R32(0x93FCECu);  // 0029BE87 mov ebx, [0x0093FCEC]
    ua = c.ebx;
    Push(c, c.ebp);  // 0029BE8F push ebp
    c.ebp = R32(c.esp + 0x40Cu);  // 0029BE90 mov ebp, [esp+0x40C]
    if (ua == 0) goto loc_0029BEFA;  // 0029BE97 jz 0x0029BEFA
    Push(c, c.esi);  // 0029BE99 push esi
    Push(c, c.edi);  // 0029BE9A push edi
    goto loc_0029BEA0;  // 0029BE9B jmp 0x0029BEA0
loc_0029BEA0:
    c.eax = R32(c.ebx);  // 0029BEA0 mov eax, [ebx]
    if (c.eax != 0) {  // 0029BEA4 jz 0x0029BEBD
        Push(c, 0x1869Fu);  // 0029BEA6 push 0x1869F
        Push(c, 0x837A8Cu);  // 0029BEAB push 0x837A8C
        Push(c, c.eax);  // 0029BEB0 push eax
        CallAt(c, 0x000441C0, 0x0029BEB6);  // 0029BEB1 call 0x000441C0
        c.esp = c.esp + 0xCu;  // 0029BEB6 add esp, 0x0C
        if (c.eax == 0) goto loc_0029BEF1;  // 0029BEBB jz 0x0029BEF1
    }
    if ((R32(c.ebx + 0x10u) & 0x12C0u) != 0) goto loc_0029BEF1;  // 0029BEC4 jnz 0x0029BEF1
    c.eax = R32(c.ebx + 0x8u);  // 0029BEC6 mov eax, [ebx+0x08]
    c.ecx = R32(c.ebx);  // 0029BEC9 mov ecx, [ebx]
    Push(c, c.eax);  // 0029BECB push eax
    Push(c, c.ecx);  // 0029BECC push ecx
    Push(c, 0x837A6Cu);  // 0029BECD push 0x837A6C
    c.esi = 0x400u;  // 0029BED2 mov esi, 0x400
    c.edi = c.esp + 0x1Cu;  // 0029BED7 lea edi, [esp+0x1C]
    CallAt(c, 0x002A9460, 0x0029BEE0);  // 0029BEDB call 0x002A9460
    c.edx = c.edi;  // 0029BEE0 mov edx, edi
    Push(c, c.edx);  // 0029BEE2 push edx
    Push(c, 0x82DDD4u);  // 0029BEE3 push 0x82DDD4
    Push(c, c.ebp);  // 0029BEE8 push ebp
    CallAt(c, 0x0029AAC0, 0x0029BEEE);  // 0029BEE9 call 0x0029AAC0
    c.esp = c.esp + 0x18u;  // 0029BEEE add esp, 0x18
loc_0029BEF1:
    c.ebx = R32(c.ebx + 0x24u);  // 0029BEF1 mov ebx, [ebx+0x24]
    if (c.ebx != 0) goto loc_0029BEA0;  // 0029BEF6 jnz 0x0029BEA0
    c.edi = Pop(c);  // 0029BEF8 pop edi
    c.esi = Pop(c);  // 0029BEF9 pop esi
loc_0029BEFA:
    c.ebp = Pop(c);  // 0029BEFA pop ebp
    c.ebx = Pop(c);  // 0029BEFB pop ebx
    c.esp = c.esp + 0x400u;  // 0029BEFC add esp, 0x400
    return Ret(c);  // 0029BF02 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029BE80) { decomp::exact::Cvar_WriteSetCommands(ctx); }
namespace decomp::exact {
// Cvar_WriteVariables (0029BF10): Q3's Cvar_WriteVariables: a "seta name "value"" line (the latched string when
// there is one) written to the file for every archived cvar (flag 1) other than cl_cdkey
static void Cvar_WriteVariables(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x400u;  // 0029BF10 sub esp, 0x400
    Push(c, c.ebp);  // 0029BF16 push ebp
    c.ebp = R32(0x93FCECu);  // 0029BF17 mov ebp, [0x0093FCEC]
    if (c.ebp == 0) goto loc_0029BF96;  // 0029BF1F jz 0x0029BF96
    Push(c, c.esi);  // 0029BF21 push esi
    Push(c, c.edi);  // 0029BF22 push edi
loc_0029BF23:
    c.eax = R32(c.ebp);  // 0029BF23 mov eax, [ebp]
    if (c.eax != 0) {  // 0029BF28 jz 0x0029BF41
        Push(c, 0x1869Fu);  // 0029BF2A push 0x1869F
        Push(c, 0x837A8Cu);  // 0029BF2F push 0x837A8C
        Push(c, c.eax);  // 0029BF34 push eax
        CallAt(c, 0x000441C0, 0x0029BF3A);  // 0029BF35 call 0x000441C0
        c.esp = c.esp + 0xCu;  // 0029BF3A add esp, 0x0C
        if (c.eax == 0) goto loc_0029BF8D;  // 0029BF3F jz 0x0029BF8D
    }
    if ((uint32_t(R8(c.ebp + 0x10u)) & 0x1u) == 0) goto loc_0029BF8D;  // 0029BF45 jz 0x0029BF8D
    c.eax = R32(c.ebp + 0xCu);  // 0029BF47 mov eax, [ebp+0x0C]
    ua = c.eax;
    c.edi = c.esp + 0xCu;  // 0029BF4C lea edi, [esp+0x0C]
    c.esi = 0x400u;  // 0029BF50 mov esi, 0x400
    if (ua != 0) {  // 0029BF55 jz 0x0029BF5E
        Push(c, c.eax);  // 0029BF57 push eax
        c.eax = R32(c.ebp);  // 0029BF58 mov eax, [ebp]
        Push(c, c.eax);  // 0029BF5B push eax
        goto loc_0029BF66;  // 0029BF5C jmp 0x0029BF66
    }
    c.ecx = R32(c.ebp + 0x4u);  // 0029BF5E mov ecx, [ebp+0x04]
    c.edx = R32(c.ebp);  // 0029BF61 mov edx, [ebp]
    Push(c, c.ecx);  // 0029BF64 push ecx
    Push(c, c.edx);  // 0029BF65 push edx
loc_0029BF66:
    Push(c, 0x837A7Cu);  // 0029BF66 push 0x837A7C
    CallAt(c, 0x002A9460, 0x0029BF70);  // 0029BF6B call 0x002A9460
    c.ecx = R32(c.esp + 0x41Cu);  // 0029BF70 mov ecx, [esp+0x41C]
    c.esp = c.esp + 0xCu;  // 0029BF77 add esp, 0x0C
    c.eax = c.esp + 0xCu;  // 0029BF7A lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0029BF7E push eax
    Push(c, 0x82DDD4u);  // 0029BF7F push 0x82DDD4
    Push(c, c.ecx);  // 0029BF84 push ecx
    CallAt(c, 0x0029AAC0, 0x0029BF8A);  // 0029BF85 call 0x0029AAC0
    c.esp = c.esp + 0xCu;  // 0029BF8A add esp, 0x0C
loc_0029BF8D:
    c.ebp = R32(c.ebp + 0x24u);  // 0029BF8D mov ebp, [ebp+0x24]
    if (c.ebp != 0) goto loc_0029BF23;  // 0029BF92 jnz 0x0029BF23
    c.edi = Pop(c);  // 0029BF94 pop edi
    c.esi = Pop(c);  // 0029BF95 pop esi
loc_0029BF96:
    c.ebp = Pop(c);  // 0029BF96 pop ebp
    c.esp = c.esp + 0x400u;  // 0029BF97 add esp, 0x400
    return Ret(c);  // 0029BF9D ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029BF10) { decomp::exact::Cvar_WriteVariables(ctx); }

// ---- from a3_r9.cpp ----
// Small common, file system, shake and effects command helpers in 0x290000-0x2AFFFF (batch r9),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r9.h, autotest.py) and in play where reached.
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

// Hunk_AllocShared (00296FF0): the one shared hunk block (0x95F59C) handed to a new user (the argument, kept at
// 0x95F5A0, the old user stored at ebx): made the first time (Z_Malloc of eax bytes, "hunk", common.cpp line 0xCF4)
// and zeroed; 0 for a size not above 0 (in: EAX, EBX)
void Hunk_AllocShared(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x8u);
    Push(c, c.esi);
    c.esi = c.eax;
    if (int32_t(c.esi) <= 0) {
        c.esi = Pop(c);
        c.eax = 0u;
        c.ebp = Pop(c);
        return Ret(c);
    }
    c.edx = R32(0x95F59Cu);
    if (c.edx != 0) {
        c.eax = R32(0x95F5A0u);
        ua = c.eax;
        W32(c.ebx, c.eax);
        if (ua != 0) goto loc_00297061;
        c.esi = Pop(c);
        W32(0x95F5A0u, c.ebp);
        c.eax = c.edx;
        c.ebp = Pop(c);
        return Ret(c);
    }
    Push(c, c.edi);
    Push(c, 0xCF4u);
    Push(c, 0x837B7Cu);
    Push(c, 0x83534Cu);
    Push(c, c.esi);
    CallAt(c, 0x00042C20, 0x00297037);
    c.edx = c.eax;
    c.ecx = c.esi;
    c.ecx = c.ecx >> 2u;
    c.eax = 0u;
    c.edi = c.edx;
    x86_rep_stos(c, kernel::g_base, 4);
    c.esp = c.esp + 0x10u;
    c.ecx = c.esi;
    c.ecx = c.ecx & 0x3u;
    x86_rep_stos(c, kernel::g_base, 1);
    W32(0x95F59Cu, c.edx);
    W32(c.ebx, 0x0u);
    c.edi = Pop(c);
    W32(0x95F5A0u, c.ebp);
loc_00297061:
    c.esi = Pop(c);
    c.eax = c.edx;
    c.ebp = Pop(c);
    return Ret(c);
}

}  // namespace
}  // namespace

DECOMP_FUNC(00296FF0) { decomp::Hunk_AllocShared(ctx); }
namespace decomp::exact {
// Com_InitJournal (0029FE70): Q3's Com_InitJournaling: the journal cvar made (Cvar_Get "journal"); 1 opens
// journal.dat and journaldata.dat for writing (0x29D3C0), 2 for reading (0x29CDE0); when either failed both cleared
// and com_journal set to 0
static void Com_InitJournal(X86Context& c) {
    Push(c, 0x837D68u);  // 0029FE70 push 0x837D68
    CallAt(c, 0x0029E930, 0x0029FE7A);  // 0029FE75 call 0x0029E930
    Push(c, 0x10u);  // 0029FE7A push 0x10
    Push(c, 0x82E098u);  // 0029FE7C push 0x82E098
    Push(c, 0x837D68u);  // 0029FE81 push 0x837D68
    CallAt(c, 0x0029C2D0, 0x0029FE8B);  // 0029FE86 call 0x0029C2D0
    W32(0x940A00u, c.eax);  // 0029FE8B mov [0x00940A00], eax
    c.eax = R32(c.eax + 0x20u);  // 0029FE90 mov eax, [eax+0x20]
    c.esp = c.esp + 0x10u;  // 0029FE93 add esp, 0x10
    if (c.eax == 0) goto loc_0029FF41;  // 0029FE98 jz 0x0029FF41
    if (c.eax == 0x1u) {  // 0029FEA1 jnz 0x0029FEC5
        Push(c, c.ebx);  // 0029FEA3 push ebx
        c.ebx = 0x838094u;  // 0029FEA4 mov ebx, 0x838094
        CallAt(c, 0x0029D3C0, 0x0029FEAE);  // 0029FEA9 call 0x0029D3C0
        c.ebx = 0x838084u;  // 0029FEAE mov ebx, 0x838084
        W32(0x93FCE0u, c.eax);  // 0029FEB3 mov [0x0093FCE0], eax
        CallAt(c, 0x0029D3C0, 0x0029FEBD);  // 0029FEB8 call 0x0029D3C0
        W32(0x93FCD4u, c.eax);  // 0029FEBD mov [0x0093FCD4], eax
        c.ebx = Pop(c);  // 0029FEC2 pop ebx
        goto loc_0029FF07;  // 0029FEC3 jmp 0x0029FF07
    }
    if (c.eax != 0x2u) goto loc_0029FF07;  // 0029FEC8 jnz 0x0029FF07
    Push(c, 0x0u);  // 0029FECA push 0x00
    Push(c, 0x1u);  // 0029FECC push 0x01
    Push(c, 0x93FCE0u);  // 0029FECE push 0x93FCE0
    Push(c, 0x838094u);  // 0029FED3 push 0x838094
    W32(0x940280u, 0x1u);  // 0029FED8 mov dword ptr [0x00940280], 0x01
    CallAt(c, 0x0029CDE0, 0x0029FEE7);  // 0029FEE2 call 0x0029CDE0
    Push(c, 0x0u);  // 0029FEE7 push 0x00
    Push(c, 0x1u);  // 0029FEE9 push 0x01
    Push(c, 0x93FCD4u);  // 0029FEEB push 0x93FCD4
    Push(c, 0x838084u);  // 0029FEF0 push 0x838084
    W32(0x940280u, 0x1u);  // 0029FEF5 mov dword ptr [0x00940280], 0x01
    CallAt(c, 0x0029CDE0, 0x0029FF04);  // 0029FEFF call 0x0029CDE0
    c.esp = c.esp + 0x20u;  // 0029FF04 add esp, 0x20
loc_0029FF07:
    c.eax = R32(0x93FCE0u);  // 0029FF07 mov eax, [0x0093FCE0]
    if (c.eax != 0) {  // 0029FF0E jz 0x0029FF19
        c.eax = R32(0x93FCD4u);  // 0029FF10 mov eax, [0x0093FCD4]
        if (c.eax != 0) goto loc_0029FF41;  // 0029FF17 jnz 0x0029FF41
    }
    Push(c, 0x1u);  // 0029FF19 push 0x01
    Push(c, 0x82E098u);  // 0029FF1B push 0x82E098
    Push(c, 0x837D5Cu);  // 0029FF20 push 0x837D5C
    CallAt(c, 0x0029C030, 0x0029FF2A);  // 0029FF25 call 0x0029C030
    c.esp = c.esp + 0xCu;  // 0029FF2A add esp, 0x0C
    W32(0x93FCE0u, 0x0u);  // 0029FF2D mov dword ptr [0x0093FCE0], 0x00
    W32(0x93FCD4u, 0x0u);  // 0029FF37 mov dword ptr [0x0093FCD4], 0x00
loc_0029FF41:
    return Ret(c);  // 0029FF41 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029FE70) { decomp::exact::Com_InitJournal(ctx); }

// ---- from cg_small6.cpp ----
// Small client game (HUD, view, local entities, events) and stream helpers in 0x270000-0x28BFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/cg_small6.h, autotest.py) and in play.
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

// Z_FreeThunk_278EA0 (00278EA0): Z_Free of eax
void Z_FreeThunk_278EA0(X86Context& c) {
    Push(c, c.eax);
    CallAt(c, 0x000428D0, 0x00278EA6);
    c.ecx = Pop(c);
    return Ret(c);
}

// Mem_AllocZeroed_278EB0 (00278EB0): edi bytes allocated (0x42C10) and zeroed (Com_Memset); returned
void Mem_AllocZeroed_278EB0(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    CallAt(c, 0x00042C10, 0x00278EB7);
    Push(c, c.edi);
    c.esi = c.eax;
    Push(c, 0x0u);
    Push(c, c.esi);
    CallAt(c, 0x002971A0, 0x00278EC2);
    c.esp = c.esp + 0x10u;
    c.eax = c.esi;
    c.esi = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00278EA0) { decomp::Z_FreeThunk_278EA0(ctx); }
DECOMP_FUNC(00278EB0) { decomp::Mem_AllocZeroed_278EB0(ctx); }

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

// Com_GetField04_2A81A0 (002A81A0): the word at eax+4 (in: EAX)
void Com_GetField04_2A81A0(X86Context& c) {
    c.eax = R32(c.eax + 0x4u);
    return Ret(c);
}

// Com_SetSlot04 (002A81B0): ecx stored at eax+4 + edx*4 (in: EAX, EDX, ECX)
void Com_SetSlot04(X86Context& c) {
    W32(c.eax + c.edx * 4 + 0x4u, c.ecx);
    return Ret(c);
}

// Com_CopyRecord30 (002A81E0): 12 words copied from eax to edx (in: EAX, EDX)
void Com_CopyRecord30(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.ecx = 0xCu;
    c.esi = c.eax;
    c.edi = c.edx;
    x86_rep_movs(c, kernel::g_base, 4);
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// Com_ReturnOneFloat (002A8320): returns 1.0 (0x83EB20) in xmm0
void Com_ReturnOneFloat(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB20u));
    return Ret(c);
}

// Com_GetField08_2A8390 (002A8390): the word at eax+8 (in: EAX)
void Com_GetField08_2A8390(X86Context& c) {
    c.eax = R32(c.eax + 0x8u);
    return Ret(c);
}

// Com_ReturnZero_2A83A0 (002A83A0): returns 0
void Com_ReturnZero_2A83A0(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// Com_IncGlobal8D508C (002A83E0): the word at 0x8D508C raised by one
void Com_IncGlobal8D508C(X86Context& c) {
    W32(0x8D508Cu, R32(0x8D508Cu) + 1u);
    return Ret(c);
}

// Com_SetGlobal964CD0 (002A86D0): eax stored at 0x964CD0 (in: EAX)
void Com_SetGlobal964CD0(X86Context& c) {
    W32(0x964CD0u, c.eax);
    return Ret(c);
}

// Com_IsAsianLanguage (002A8B30): whether the language is an Asian one (0x93E750)
void Com_IsAsianLanguage(X86Context& c) {
    c.eax = R32(0x93E750u);
    return Ret(c);
}

// Com_ClearField0C (002A8CB0): the word at eax+0xC cleared (in: EAX)
void Com_ClearField0C(X86Context& c) {
    W32(c.eax + 0xCu, 0x0u);
    return Ret(c);
}

// Com_GetSlot10 (002A8CC0): the word at eax+0x10 + ecx*4 (in: EAX, ECX)
void Com_GetSlot10(X86Context& c) {
    c.eax = R32(c.eax + c.ecx * 4 + 0x10u);
    return Ret(c);
}

// Com_GetSlot04_2A8D00 (002A8D00): the word at eax+4 + ecx*4 (in: EAX, ECX)
void Com_GetSlot04_2A8D00(X86Context& c) {
    c.eax = R32(c.eax + c.ecx * 4 + 0x4u);
    return Ret(c);
}

// Com_GetSlot04_2A8D20 (002A8D20): the word at eax+4 + ecx*4 (in: EAX, ECX)
void Com_GetSlot04_2A8D20(X86Context& c) {
    c.eax = R32(c.eax + c.ecx * 4 + 0x4u);
    return Ret(c);
}

// Com_GetGlobal9355D4 (002A9B20): the word at 0x9355D4
void Com_GetGlobal9355D4(X86Context& c) {
    c.eax = R32(0x9355D4u);
    return Ret(c);
}

// Com_ClearShort46 (002A9F80): the short at eax+0x46 cleared (in: EAX)
void Com_ClearShort46(X86Context& c) {
    W16(c.eax + 0x46u, uint16_t(0x0u));
    return Ret(c);
}

// Com_ClearSlot08 (002AA070): the word at ecx+8 + eax*4 cleared (in: EAX, ECX)
void Com_ClearSlot08(X86Context& c) {
    W32(c.ecx + c.eax * 4 + 0x8u, 0x0u);
    return Ret(c);
}

// Com_GetField224 (002AEAA0): the word at eax+0x224 (in: EAX)
void Com_GetField224(X86Context& c) {
    c.eax = R32(c.eax + 0x224u);
    return Ret(c);
}

// Com_GetFirstWord_2AEF90 (002AEF90): the word at eax (in: EAX)
void Com_GetFirstWord_2AEF90(X86Context& c) {
    c.eax = R32(c.eax);
    return Ret(c);
}

// Com_DupBlock_2AF6A0 (002AF6A0): eax bytes of the argument copied into a new block (Z_MallocDebug, line 0x26A);
// returned (in: EAX)
void Com_DupBlock_2AF6A0(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, 0x26Au);
    Push(c, 0x832E14u);
    c.esi = c.eax;
    Push(c, 0x83534Cu);
    Push(c, c.esi);
    CallAt(c, 0x00042C20, 0x002AF6B9);
    c.ecx = c.esi;
    c.esi = R32(c.esp + 0x1Cu);
    c.edx = c.ecx;
    c.ecx = c.ecx >> 2u;
    c.edi = c.eax;
    x86_rep_movs(c, kernel::g_base, 4);
    c.ecx = c.edx;
    c.esp = c.esp + 0x10u;
    c.ecx = c.ecx & 0x3u;
    x86_rep_movs(c, kernel::g_base, 1);
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// Com_ReplaceBuffer (002AF710): when the buffer at 0x965CE0 is set, ebx bytes of it copied to the argument, freed,
// and the argument and ebx kept in its place (in: EBX)
void Com_ReplaceBuffer(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x8u);
    Push(c, c.esi);
    c.esi = R32(0x965CE0u);
    if (c.esi != 0) {
        Push(c, c.edi);
        c.ecx = c.ebx;
        c.eax = c.ecx;
        c.ecx = c.ecx >> 2u;
        c.edi = c.ebp;
        x86_rep_movs(c, kernel::g_base, 4);
        c.ecx = c.eax;
        c.ecx = c.ecx & 0x3u;
        x86_rep_movs(c, kernel::g_base, 1);
        c.ecx = R32(0x965CE0u);
        Push(c, c.ecx);
        CallAt(c, 0x000428D0, 0x002AF73F);
        c.esp = c.esp + 0x4u;
        c.edi = Pop(c);
    }
    c.esi = Pop(c);
    W32(0x965CE0u, c.ebp);
    W32(0x965CE4u, c.ebx);
    c.ebp = Pop(c);
    return Ret(c);
}

// Com_DupBlock_2B4960 (002B4960): eax bytes of the argument copied into a new block (Z_MallocDebug, line 0x88);
// returned (in: EAX)
void Com_DupBlock_2B4960(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, 0x88u);
    Push(c, 0x835354u);
    c.esi = c.eax;
    Push(c, 0x83534Cu);
    Push(c, c.esi);
    CallAt(c, 0x00042C20, 0x002B4979);
    c.ecx = c.esi;
    c.esi = R32(c.esp + 0x1Cu);
    c.edi = c.eax;
    c.eax = c.ecx;
    c.ecx = c.ecx >> 2u;
    x86_rep_movs(c, kernel::g_base, 4);
    c.ecx = c.eax;
    c.esp = c.esp + 0x10u;
    c.ecx = c.ecx & 0x3u;
    x86_rep_movs(c, kernel::g_base, 1);
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// Q_stricmpFull (002B9030): Q_stricmpn2 with the length 99999
void Q_stricmpFull(X86Context& c) {
    c.eax = 0x1869Fu;
    return Jump(c, 0x002B0050);
}

// Cvar_SetStringSlot (002BB7F0): a cvar slot's (esi, unless -1) string at 0x93425C + 8 each freed and replaced
// (CopyString), the modified flag (0x9403EC) set (in: ESI)
void Cvar_SetStringSlot(X86Context& c) {
    if (c.esi != 0xFFFFFFFFu) {
        c.eax = R32(c.esi * 8 + 0x93425Cu);
        if (c.eax != 0) {
            Push(c, c.eax);
            CallAt(c, 0x000428D0, 0x002BB806);
            c.esp = c.esp + 0x4u;
        }
        CallAt(c, 0x00299C80, 0x002BB80E);
        W32(c.esi * 8 + 0x93425Cu, c.eax);
        W32(0x9403ECu, R32(0x9403ECu) | 0x1u);
    }
    return Ret(c);
}

// Cmd_AddCommandNull (002BB930): Cmd_AddCommand of the name eax with no function
void Cmd_AddCommandNull(X86Context& c) {
    Push(c, 0x0u);
    Push(c, c.eax);
    CallAt(c, 0x002BA5C0, 0x002BB938);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// Com_Thunk_2C00B0 (002C5130): a jump to 0x2C00B0
void Com_Thunk_2C00B0(X86Context& c) {
    return Jump(c, 0x002C00B0);
}

// Loc_GetStringIfSet (002C5B80): a localized string of eax (Loc_GetString) when localization is on (0x929B4C +0x20)
// and the string has at least two characters (in: EAX)
void Loc_GetStringIfSet(X86Context& c) {
    c.ecx = R32(0x929B4Cu);
    if (c.ecx == 0) goto loc_002C5BA6;
    c.edx = R32(c.ecx + 0x20u);
    if (c.edx == 0) goto loc_002C5BA6;
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002C5BA6;
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));
    if ((c.ecx & 0xFF) == 0) goto loc_002C5BA6;
    Push(c, c.esi);
    c.esi = c.eax;
    CallAt(c, 0x0029D5F0, 0x002C5BA5);
    c.esi = Pop(c);
loc_002C5BA6:
    return Ret(c);
}

// Cmd_AddMapCommands (002C7790): four commands added (Cmd_AddCommand: 0x83453C, 0x834534, 0x834528, 0x83451C)
void Cmd_AddMapCommands(X86Context& c) {
    Push(c, 0x2C1C20u);
    Push(c, 0x83453Cu);
    CallAt(c, 0x002BA5C0, 0x002C779F);
    Push(c, 0x2C1DB0u);
    Push(c, 0x834534u);
    CallAt(c, 0x002BA5C0, 0x002C77AE);
    Push(c, 0x2C1D60u);
    Push(c, 0x834528u);
    CallAt(c, 0x002BA5C0, 0x002C77BD);
    Push(c, 0x2B3370u);
    Push(c, 0x83451Cu);
    CallAt(c, 0x002BA5C0, 0x002C77CC);
    c.esp = c.esp + 0x20u;
    return Ret(c);
}

// Cvar_SetLoadingState (002C7E50): the cvar 0x8351CC set to 0x82E098 or 0x82E058 by the flags at 0x934180 and
// 0x934000
void Cvar_SetLoadingState(X86Context& c) {
    c.eax = R32(0x934180u);
    if (c.eax != 0) goto loc_002C7E77;
    c.eax = R32(0x934000u);
    if (c.eax != 0) goto loc_002C7E77;
    Push(c, 0x1u);
    Push(c, 0x82E098u);
    Push(c, 0x8351CCu);
    CallAt(c, 0x0029C030, 0x002C7E73);
    c.esp = c.esp + 0xCu;
    return Ret(c);
loc_002C7E77:
    Push(c, 0x1u);
    Push(c, 0x82E058u);
    Push(c, 0x8351CCu);
    CallAt(c, 0x0029C030, 0x002C7E88);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// Com_PrintLocalized (002C7E90): a localized message (Loc_GetString when on) printed on channel 7 or as an error
// (the run-on part follows) (in: EAX)
void Com_PrintLocalized(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(0x929B4Cu);
    if (c.eax == 0) goto loc_002C7EB6;
    c.ecx = R32(c.eax + 0x20u);
    if (c.ecx == 0) goto loc_002C7EB6;
    if (uint32_t(R8(c.esi)) == 0x0u) goto loc_002C7EB6;
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));
    if ((c.eax & 0xFF) == 0) goto loc_002C7EB6;
    CallAt(c, 0x0029D5F0, 0x002C7EB4);
    goto loc_002C7EB8;
loc_002C7EB6:
    c.eax = c.esi;
loc_002C7EB8:
    if (c.eax != 0) goto loc_002C7EF3;
    c.eax = R32(0x93F804u);
    c.ecx = R32(c.eax + 0x20u);
    if (c.ecx == 0) goto loc_002C7EF3;
    c.ecx = R32(0x927B2Cu);
    c.eax = R32(c.ecx + 0x20u);
    if (c.eax != 0) {
        Push(c, c.esi);
        Push(c, 0x83527Cu);
        Push(c, 0x7u);
        CallAt(c, 0x002938F0, 0x002C7EE2);
        c.esp = c.esp + 0xCu;
    }
    Push(c, c.esi);
    Push(c, 0x835264u);
    CallAt(c, 0x002A93D0, 0x002C7EF0);
    c.esp = c.esp + 0x8u;
loc_002C7EF3:
    c.esi = Pop(c);
    return Ret(c);
}

// Loc_ClearStringsThunk (002CA9B0): a jump to Loc_ClearStrings
void Loc_ClearStringsThunk(X86Context& c) {
    return Jump(c, 0x002CA5E0);
}
}  // namespace
}  // namespace
namespace decomp::exact {
// Cvar_InitWithExtra (002A2420): the cvar 0x8340D0 made (Cvar_Get, flags 0x48) and kept at 0x940358, then on to
// Cvar_Init
static void Cvar_InitWithExtra(X86Context& c) {
    Push(c, 0x48u);  // 002A2420 push 0x48
    Push(c, 0x82E098u);  // 002A2422 push 0x82E098
    Push(c, 0x8340D0u);  // 002A2427 push 0x8340D0
    CallAt(c, 0x0029C2D0, 0x002A2431);  // 002A242C call 0x0029C2D0
    c.esp = c.esp + 0xCu;  // 002A2431 add esp, 0x0C
    W32(0x940358u, c.eax);  // 002A2434 mov [0x00940358], eax
    return Jump(c, 0x002A23B0);  // 002A2439 jmp 0x002A23B0
}
}  // namespace decomp::exact
DECOMP_FUNC(002A2420) { decomp::exact::Cvar_InitWithExtra(ctx); }
DECOMP_FUNC(002A81A0) { decomp::Com_GetField04_2A81A0(ctx); }
DECOMP_FUNC(002A81B0) { decomp::Com_SetSlot04(ctx); }
DECOMP_FUNC(002A81E0) { decomp::Com_CopyRecord30(ctx); }
DECOMP_FUNC(002A8320) { decomp::Com_ReturnOneFloat(ctx); }
DECOMP_FUNC(002A8390) { decomp::Com_GetField08_2A8390(ctx); }
DECOMP_FUNC(002A83A0) { decomp::Com_ReturnZero_2A83A0(ctx); }
DECOMP_FUNC(002A83E0) { decomp::Com_IncGlobal8D508C(ctx); }
DECOMP_FUNC(002A86D0) { decomp::Com_SetGlobal964CD0(ctx); }
DECOMP_FUNC(002A8B30) { decomp::Com_IsAsianLanguage(ctx); }
DECOMP_FUNC(002A8CB0) { decomp::Com_ClearField0C(ctx); }
DECOMP_FUNC(002A8CC0) { decomp::Com_GetSlot10(ctx); }
DECOMP_FUNC(002A8D00) { decomp::Com_GetSlot04_2A8D00(ctx); }
DECOMP_FUNC(002A8D20) { decomp::Com_GetSlot04_2A8D20(ctx); }
DECOMP_FUNC(002A9B20) { decomp::Com_GetGlobal9355D4(ctx); }
DECOMP_FUNC(002A9F80) { decomp::Com_ClearShort46(ctx); }
DECOMP_FUNC(002AA070) { decomp::Com_ClearSlot08(ctx); }
namespace decomp::exact {
// Com_Thunk_1FB470 (002AA130): a jump to 0x1FB470
static void Com_Thunk_1FB470(X86Context& c) {
    return Jump(c, 0x001FB470);  // 002AA130 jmp 0x001FB470
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA130) { decomp::exact::Com_Thunk_1FB470(ctx); }
namespace decomp::exact {
// Com_ReturnZero_2AA140 (002AA140): returns 0
static void Com_ReturnZero_2AA140(X86Context& c) {
    c.eax = 0u;  // 002AA140 xor eax, eax
    return Ret(c);  // 002AA142 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA140) { decomp::exact::Com_ReturnZero_2AA140(ctx); }
namespace decomp::exact {
// Net_StoreLoopbackPacket (002AA180): a packet (the argument, edx bytes) copied into the other side's loopback
// buffer (0x928590, 0x93C each), its count raised and its size kept (in: EAX, EDX)
static void Net_StoreLoopbackPacket(X86Context& c) {
    c.eax = c.eax ^ 0x1u;  // 002AA180 xor eax, 0x01
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x93Cu));  // 002AA183 imul eax, eax, 0x93C
    c.eax = c.eax + 0x928590u;  // 002AA189 add eax, 0x928590
    W32(c.eax + 0x938u, R32(c.eax + 0x938u) + 1u);  // 002AA18E inc [eax+0x938]
    Push(c, c.ebx);  // 002AA194 push ebx
    Push(c, c.esi);  // 002AA195 push esi
    c.esi = R32(c.esp + 0xCu);  // 002AA196 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 002AA19A push edi
    c.ecx = c.edx;  // 002AA19B mov ecx, edx
    c.ebx = c.ecx;  // 002AA19D mov ebx, ecx
    c.ecx = c.ecx >> 2u;  // 002AA19F shr ecx, 0x02
    c.edi = c.eax;  // 002AA1A2 mov edi, eax
    x86_rep_movs(c, kernel::g_base, 4);  // 002AA1A4 rep movsd
    c.ecx = c.ebx;  // 002AA1A6 mov ecx, ebx
    c.ecx = c.ecx & 0x3u;  // 002AA1A8 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 002AA1AB rep movsb
    c.edi = Pop(c);  // 002AA1AD pop edi
    c.esi = Pop(c);  // 002AA1AE pop esi
    W32(c.eax + 0x930u, c.edx);  // 002AA1AF mov [eax+0x930], edx
    c.ebx = Pop(c);  // 002AA1B5 pop ebx
    return Ret(c);  // 002AA1B6 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA180) { decomp::exact::Net_StoreLoopbackPacket(ctx); }
namespace decomp::exact {
// Msg_WriteData (002AA750): edx bytes from the argument appended to the message (eax) at its cursor (+0xC), which
// moves on (in: EAX, EDX)
static void Msg_WriteData(X86Context& c) {
    Push(c, c.ebx);  // 002AA750 push ebx
    c.ebx = R32(c.eax + 0xCu);  // 002AA751 mov ebx, [eax+0x0C]
    Push(c, c.esi);  // 002AA754 push esi
    c.esi = R32(c.esp + 0xCu);  // 002AA755 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 002AA759 push edi
    c.edi = R32(c.eax + 0x4u);  // 002AA75A mov edi, [eax+0x04]
    c.edi = c.edi + c.ebx;  // 002AA75D add edi, ebx
    c.ecx = c.edx;  // 002AA75F mov ecx, edx
    c.ebx = c.ecx;  // 002AA761 mov ebx, ecx
    c.ecx = c.ecx >> 2u;  // 002AA763 shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 002AA766 rep movsd
    c.ecx = c.ebx;  // 002AA768 mov ecx, ebx
    c.ecx = c.ecx & 0x3u;  // 002AA76A and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 002AA76D rep movsb
    c.ecx = R32(c.eax + 0xCu);  // 002AA76F mov ecx, [eax+0x0C]
    c.edi = Pop(c);  // 002AA772 pop edi
    c.ecx = c.ecx + c.edx;  // 002AA773 add ecx, edx
    c.esi = Pop(c);  // 002AA775 pop esi
    W32(c.eax + 0xCu, c.ecx);  // 002AA776 mov [eax+0x0C], ecx
    c.ebx = Pop(c);  // 002AA779 pop ebx
    return Ret(c);  // 002AA77A ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA750) { decomp::exact::Msg_WriteData(ctx); }
namespace decomp::exact {
// Com_ClearFirstByte (002AB370): the byte at eax cleared (in: EAX)
static void Com_ClearFirstByte(X86Context& c) {
    W8(c.eax, uint8_t(0x0u));  // 002AB370 mov byte ptr [eax], 0x00
    return Ret(c);  // 002AB373 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AB370) { decomp::exact::Com_ClearFirstByte(ctx); }
DECOMP_FUNC(002AEAA0) { decomp::Com_GetField224(ctx); }
DECOMP_FUNC(002AEF90) { decomp::Com_GetFirstWord_2AEF90(ctx); }
DECOMP_FUNC(002AF6A0) { decomp::Com_DupBlock_2AF6A0(ctx); }
DECOMP_FUNC(002AF710) { decomp::Com_ReplaceBuffer(ctx); }
namespace decomp::exact {
// Res_Destruct_2AFC80 (002AFC80): the vtable set to 0x832634, then on to ResourceManager_Destruct (in: ECX)
static void Res_Destruct_2AFC80(X86Context& c) {
    W32(c.ecx, 0x832634u);  // 002AFC80 mov dword ptr [ecx], 0x832634
    return Jump(c, 0x0028D7D0);  // 002AFC86 jmp 0x0028D7D0
}
}  // namespace decomp::exact
DECOMP_FUNC(002AFC80) { decomp::exact::Res_Destruct_2AFC80(ctx); }
namespace decomp::exact {
// Com_FreeTable929C34 (002B12E0): 0x1FB470 called and the buffer at 0x929C34 freed and cleared
static void Com_FreeTable929C34(X86Context& c) {
    CallAt(c, 0x001FB470, 0x002B12E5);  // 002B12E0 call 0x001FB470
    c.eax = R32(0x929C34u);  // 002B12E5 mov eax, [0x00929C34]
    if (c.eax != 0) {  // 002B12EC jz 0x002B1301
        Push(c, c.eax);  // 002B12EE push eax
        CallAt(c, 0x000428D0, 0x002B12F4);  // 002B12EF call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002B12F4 add esp, 0x04
        W32(0x929C34u, 0x0u);  // 002B12F7 mov dword ptr [0x00929C34], 0x00
    }
    return Ret(c);  // 002B1301 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002B12E0) { decomp::exact::Com_FreeTable929C34(ctx); }
namespace decomp::exact {
// Com_AllocCounted (002B2740): a block of eax*12+4 bytes allocated (0x42C10) and zeroed, the count at 0x927B28
// raised and its peak at 0x929B00 kept (in: EAX)
static void Com_AllocCounted(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x927B28u);  // 002B2740 mov ecx, [0x00927B28]
    c.edx = R32(0x929B00u);  // 002B2746 mov edx, [0x00929B00]
    c.ecx = c.ecx + 1u;  // 002B274C inc ecx
    ua = c.ecx; ub = c.edx;
    W32(0x927B28u, c.ecx);  // 002B274F mov [0x00927B28], ecx
    if (int32_t(ua) > int32_t(ub)) {  // 002B2755 jle 0x002B275D
        W32(0x929B00u, c.ecx);  // 002B2757 mov [0x00929B00], ecx
    }
    Push(c, c.esi);  // 002B275D push esi
    c.esi = c.eax + c.eax * 2;  // 002B275E lea esi, [eax+eax*2]
    Push(c, c.edi);  // 002B2761 push edi
    c.esi = c.esi * 4 + 0x4u;  // 002B2762 lea esi, [esi*4+0x04]
    Push(c, c.esi);  // 002B2769 push esi
    CallAt(c, 0x00042C10, 0x002B276F);  // 002B276A call 0x00042C10
    Push(c, c.esi);  // 002B276F push esi
    c.edi = c.eax;  // 002B2770 mov edi, eax
    Push(c, 0x0u);  // 002B2772 push 0x00
    Push(c, c.edi);  // 002B2774 push edi
    CallAt(c, 0x002971A0, 0x002B277A);  // 002B2775 call 0x002971A0
    c.esp = c.esp + 0x10u;  // 002B277A add esp, 0x10
    c.eax = c.edi;  // 002B277D mov eax, edi
    c.edi = Pop(c);  // 002B277F pop edi
    c.esi = Pop(c);  // 002B2780 pop esi
    return Ret(c);  // 002B2781 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002B2740) { decomp::exact::Com_AllocCounted(ctx); }
DECOMP_FUNC(002B4960) { decomp::Com_DupBlock_2B4960(ctx); }
DECOMP_FUNC(002B9030) { decomp::Q_stricmpFull(ctx); }
DECOMP_FUNC(002BB7F0) { decomp::Cvar_SetStringSlot(ctx); }
DECOMP_FUNC(002BB930) { decomp::Cmd_AddCommandNull(ctx); }
namespace decomp::exact {
// Com_UpdateAsianLanguage (002C02D0): the cl_language cvar made (Cvar_Get) and the Asian language flag (0x93E750)
// set when the language is 8..12, else cleared
static void Com_UpdateAsianLanguage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x21u);  // 002C02D0 push 0x21
    Push(c, 0x82E098u);  // 002C02D2 push 0x82E098
    Push(c, 0x83349Cu);  // 002C02D7 push 0x83349C
    CallAt(c, 0x0029C2D0, 0x002C02E1);  // 002C02DC call 0x0029C2D0
    c.eax = R32(0x93F7FCu);  // 002C02E1 mov eax, [0x0093F7FC]
    c.eax = R32(c.eax + 0x20u);  // 002C02E6 mov eax, [eax+0x20]
    c.esp = c.esp + 0xCu;  // 002C02E9 add esp, 0x0C
    if (int32_t(c.eax) >= int32_t(0x8u)) {  // 002C02EF jl 0x002C0300
        ua = c.eax; ub = 0xCu;
        W32(0x93E750u, 0x1u);  // 002C02F4 mov dword ptr [0x0093E750], 0x01
        if (int32_t(ua) <= int32_t(ub)) goto loc_002C030A;  // 002C02FE jle 0x002C030A
    }
    W32(0x93E750u, 0x0u);  // 002C0300 mov dword ptr [0x0093E750], 0x00
loc_002C030A:
    return Ret(c);  // 002C030A ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002C02D0) { decomp::exact::Com_UpdateAsianLanguage(ctx); }
DECOMP_FUNC(002C5130) { decomp::Com_Thunk_2C00B0(ctx); }
DECOMP_FUNC(002C5B80) { decomp::Loc_GetStringIfSet(ctx); }
DECOMP_FUNC(002C7790) { decomp::Cmd_AddMapCommands(ctx); }
DECOMP_FUNC(002C7E50) { decomp::Cvar_SetLoadingState(ctx); }
DECOMP_FUNC(002C7E90) { decomp::Com_PrintLocalized(ctx); }
DECOMP_FUNC(002CA9B0) { decomp::Loc_ClearStringsThunk(ctx); }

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

// Sys_RegisterExitHandler (002239B0): the function 0x223130 registered (0x1E7767)
void Sys_RegisterExitHandler(X86Context& c) {
    Push(c, 0x223130u);
    CallAt(c, 0x001E7767, 0x002239BA);
    return Ret(c);
}

// Z_FreeThunk_238720 (00238720): Z_Free of eax
void Z_FreeThunk_238720(X86Context& c) {
    Push(c, c.eax);
    CallAt(c, 0x000428D0, 0x00238726);
    c.ecx = Pop(c);
    return Ret(c);
}

// Mem_AllocZeroed_238730 (00238730): edi bytes allocated (0x42C10) and zeroed (Com_Memset); returned
void Mem_AllocZeroed_238730(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    CallAt(c, 0x00042C10, 0x00238737);
    Push(c, c.edi);
    c.esi = c.eax;
    Push(c, 0x0u);
    Push(c, c.esi);
    CallAt(c, 0x002971A0, 0x00238742);
    c.esp = c.esp + 0x10u;
    c.eax = c.esi;
    c.esi = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002239B0) { decomp::Sys_RegisterExitHandler(ctx); }
DECOMP_FUNC(00238720) { decomp::Z_FreeThunk_238720(ctx); }
DECOMP_FUNC(00238730) { decomp::Mem_AllocZeroed_238730(ctx); }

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

// Z_FreeIfSet_28D7C0 (0028D7C0): Z_Free of eax when it is set (in: EAX)
void Z_FreeIfSet_28D7C0(X86Context& c) {
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x0028D7CA);
        c.ecx = Pop(c);
    }
    return Ret(c);
}

// Com_ClearGlobal95F604 (00292ED0): the word at 0x95F604 cleared
void Com_ClearGlobal95F604(X86Context& c) {
    W32(0x95F604u, 0x0u);
    return Ret(c);
}

// Com_GetLanguageName (00292FC0): the name of language eax (the table at 0x8D5A80) (in: EAX)
void Com_GetLanguageName(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x8D5A80u);
    return Ret(c);
}

// Com_GetTable8DDAAC (00292FD0): the word at 0x8DDAAC + eax*8 (in: EAX)
void Com_GetTable8DDAAC(X86Context& c) {
    c.eax = R32(c.eax * 8 + 0x8DDAACu);
    return Ret(c);
}

// Com_SetBit0Field50 (00296CE0): bit 0 of the word at eax+0x50 set (in: EAX)
void Com_SetBit0Field50(X86Context& c) {
    W32(c.eax + 0x50u, R32(c.eax + 0x50u) | 0x1u);
    return Ret(c);
}

// Com_FreeOwnedBuffer (00296FB0): when eax owns the buffer (0x95F5A0) and the argument is 0, the buffer at 0x95F59C
// freed and both cleared (in: EAX)
void Com_FreeOwnedBuffer(X86Context& c) {
    if (c.eax == R32(0x95F5A0u)) {
        c.eax = R32(c.esp + 0x4u);
        if (c.eax == 0) {
            c.ecx = R32(0x95F59Cu);
            Push(c, c.ecx);
            CallAt(c, 0x000428D0, 0x00296FCC);
            c.esp = c.esp + 0x4u;
            W32(0x95F59Cu, 0x0u);
        }
        W32(0x95F5A0u, 0x0u);
    }
    return Ret(c);
}

// Z_MallocDebug_297070 (00297070): Z_MallocDebug of eax bytes (line 0xCC5)
void Z_MallocDebug_297070(X86Context& c) {
    Push(c, 0xCC5u);
    Push(c, 0x837B7Cu);
    Push(c, 0x83534Cu);
    Push(c, c.eax);
    CallAt(c, 0x00042C20, 0x00297085);
    c.esp = c.esp + 0x10u;
    return Ret(c);
}

// Mem_AllocZeroed_297250 (00297250): edi bytes allocated (0x42C10) and zeroed (Com_Memset); returned
void Mem_AllocZeroed_297250(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    CallAt(c, 0x00042C10, 0x00297257);
    Push(c, c.edi);
    c.esi = c.eax;
    Push(c, 0x0u);
    Push(c, c.esi);
    CallAt(c, 0x002971A0, 0x00297262);
    c.esp = c.esp + 0x10u;
    c.eax = c.esi;
    c.esi = Pop(c);
    return Ret(c);
}

// Z_FreeThunk_297270 (00297270): Z_Free of eax
void Z_FreeThunk_297270(X86Context& c) {
    Push(c, c.eax);
    CallAt(c, 0x000428D0, 0x00297276);
    c.ecx = Pop(c);
    return Ret(c);
}

// AnimTree_FreeThunk1 (00299760): a jump to AnimTree_Free
void AnimTree_FreeThunk1(X86Context& c) {
    return Jump(c, 0x002AF200);
}

// AnimTree_FreeThunk2 (00299770): a jump to AnimTree_Free
void AnimTree_FreeThunk2(X86Context& c) {
    return Jump(c, 0x002AF200);
}

}  // namespace
}  // namespace
DECOMP_FUNC(0028D7C0) { decomp::Z_FreeIfSet_28D7C0(ctx); }
DECOMP_FUNC(00292ED0) { decomp::Com_ClearGlobal95F604(ctx); }
DECOMP_FUNC(00292FC0) { decomp::Com_GetLanguageName(ctx); }
DECOMP_FUNC(00292FD0) { decomp::Com_GetTable8DDAAC(ctx); }
namespace decomp::exact {
// Com_PickRandom104 (00293560): a random entry (Q_rand mod count) of the list at edi+0x108 with its count at
// edi+0x104, or 0 when empty (in: EDI)
static void Com_PickRandom104(X86Context& c) {
    Push(c, c.esi);  // 00293560 push esi
    c.esi = R32(c.edi + 0x104u);  // 00293561 mov esi, [edi+0x104]
    if (c.esi == 0) {  // 00293569 jnz 0x0029356F
        c.eax = 0u;  // 0029356B xor eax, eax
        c.esi = Pop(c);  // 0029356D pop esi
        return Ret(c);  // 0029356E ret
    }
    CallAt(c, 0x001EFCC0, 0x00293574);  // 0029356F call 0x001EFCC0
    c.edx = 0u;  // 00293574 xor edx, edx
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.esi; if (!d) x86_trap(c, 0x293576, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0x293576, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 00293576 div esi
    c.esi = Pop(c);  // 00293578 pop esi
    c.eax = R32(c.edi + c.edx * 4 + 0x108u);  // 00293579 mov eax, [edi+edx*4+0x108]
    return Ret(c);  // 00293580 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293560) { decomp::exact::Com_PickRandom104(ctx); }
namespace decomp::exact {
// Com_PickRandom0 (00293590): a random entry (Q_rand mod count) of the list at edi+4 with its count at edi, or 0
// when empty (in: EDI)
static void Com_PickRandom0(X86Context& c) {
    Push(c, c.esi);  // 00293590 push esi
    c.esi = R32(c.edi);  // 00293591 mov esi, [edi]
    if (c.esi == 0) {  // 00293595 jnz 0x0029359B
        c.eax = 0u;  // 00293597 xor eax, eax
        c.esi = Pop(c);  // 00293599 pop esi
        return Ret(c);  // 0029359A ret
    }
    CallAt(c, 0x001EFCC0, 0x002935A0);  // 0029359B call 0x001EFCC0
    c.edx = 0u;  // 002935A0 xor edx, edx
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.esi; if (!d) x86_trap(c, 0x2935A2, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0x2935A2, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002935A2 div esi
    c.esi = Pop(c);  // 002935A4 pop esi
    c.eax = R32(c.edi + c.edx * 4 + 0x4u);  // 002935A5 mov eax, [edi+edx*4+0x04]
    return Ret(c);  // 002935A9 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293590) { decomp::exact::Com_PickRandom0(ctx); }
namespace decomp::exact {
// Com_SetGlobal95F590 (002936F0): 0x95F590 set to 1
static void Com_SetGlobal95F590(X86Context& c) {
    W32(0x95F590u, 0x1u);  // 002936F0 mov dword ptr [0x0095F590], 0x01
    return Ret(c);  // 002936FA ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002936F0) { decomp::exact::Com_SetGlobal95F590(ctx); }
namespace decomp::exact {
// Com_InitTable100 (00293700): a table (edx) cleared: its 0x40 words at +0x1C and its first two, the size +8 set to
// 0x100 (in: EDX)
static void Com_InitTable100(X86Context& c) {
    Push(c, c.edi);  // 00293700 push edi
    c.eax = 0u;  // 00293701 xor eax, eax
    c.ecx = 0x40u;  // 00293703 mov ecx, 0x40
    c.edi = c.edx + 0x1Cu;  // 00293708 lea edi, [edx+0x1C]
    x86_rep_stos(c, kernel::g_base, 4);  // 0029370B rep stosd
    W32(c.edx, c.eax);  // 0029370D mov [edx], eax
    W32(c.edx + 0x4u, c.eax);  // 0029370F mov [edx+0x04], eax
    W32(c.edx + 0x8u, 0x100u);  // 00293712 mov dword ptr [edx+0x08], 0x100
    c.edi = Pop(c);  // 00293719 pop edi
    return Ret(c);  // 0029371A ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293700) { decomp::exact::Com_InitTable100(ctx); }
namespace decomp::exact {
// Com_ClearEventQueue (00293860): the event queue cleared: its 64 entries of 0x18 bytes (0x940400) and its head and
// tail (0x95F588, 0x95F58C)
static void Com_ClearEventQueue(X86Context& c) {
    Push(c, c.edi);  // 00293860 push edi
    c.eax = 0u;  // 00293861 xor eax, eax
    c.ecx = 0x180u;  // 00293863 mov ecx, 0x180
    c.edi = 0x940400u;  // 00293868 mov edi, 0x940400
    x86_rep_stos(c, kernel::g_base, 4);  // 0029386D rep stosd
    W32(0x95F588u, c.eax);  // 0029386F mov [0x0095F588], eax
    W32(0x95F58Cu, c.eax);  // 00293874 mov [0x0095F58C], eax
    c.edi = Pop(c);  // 00293879 pop edi
    return Ret(c);  // 0029387A ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293860) { decomp::exact::Com_ClearEventQueue(ctx); }
namespace decomp::exact {
// Com_SetGlobal95F594 (00293890): 0x95F594 set to 1
static void Com_SetGlobal95F594(X86Context& c) {
    W32(0x95F594u, 0x1u);  // 00293890 mov dword ptr [0x0095F594], 0x01
    return Ret(c);  // 0029389A ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293890) { decomp::exact::Com_SetGlobal95F594(ctx); }
namespace decomp::exact {
// Com_GetLocalTime (00293C80): when esi is set, the current time (0x1F01E6 of a time word) broken down, its nine
// words copied to esi; returns that time word (in: ESI)
static void Com_GetLocalTime(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00293C80 push ecx
    ua = c.esi;
    c.eax = R32(c.esp);  // 00293C83 mov eax, [esp]
    W32(c.esp, c.eax);  // 00293C86 mov [esp], eax
    if (ua != 0) {  // 00293C89 jz 0x00293CD2
        c.eax = c.esp;  // 00293C8B lea eax, [esp]
        Push(c, c.eax);  // 00293C8E push eax
        CallAt(c, 0x001F01E6, 0x00293C94);  // 00293C8F call 0x001F01E6
        c.esp = c.esp + 0x4u;  // 00293C94 add esp, 0x04
        if (c.eax != 0) {  // 00293C99 jz 0x00293CCF
            c.ecx = R32(c.eax);  // 00293C9B mov ecx, [eax]
            W32(c.esi, c.ecx);  // 00293C9D mov [esi], ecx
            c.edx = R32(c.eax + 0x4u);  // 00293C9F mov edx, [eax+0x04]
            W32(c.esi + 0x4u, c.edx);  // 00293CA2 mov [esi+0x04], edx
            c.ecx = R32(c.eax + 0x8u);  // 00293CA5 mov ecx, [eax+0x08]
            W32(c.esi + 0x8u, c.ecx);  // 00293CA8 mov [esi+0x08], ecx
            c.edx = R32(c.eax + 0xCu);  // 00293CAB mov edx, [eax+0x0C]
            W32(c.esi + 0xCu, c.edx);  // 00293CAE mov [esi+0x0C], edx
            c.ecx = R32(c.eax + 0x10u);  // 00293CB1 mov ecx, [eax+0x10]
            W32(c.esi + 0x10u, c.ecx);  // 00293CB4 mov [esi+0x10], ecx
            c.edx = R32(c.eax + 0x14u);  // 00293CB7 mov edx, [eax+0x14]
            W32(c.esi + 0x14u, c.edx);  // 00293CBA mov [esi+0x14], edx
            c.ecx = R32(c.eax + 0x18u);  // 00293CBD mov ecx, [eax+0x18]
            W32(c.esi + 0x18u, c.ecx);  // 00293CC0 mov [esi+0x18], ecx
            c.edx = R32(c.eax + 0x1Cu);  // 00293CC3 mov edx, [eax+0x1C]
            W32(c.esi + 0x1Cu, c.edx);  // 00293CC6 mov [esi+0x1C], edx
            c.eax = R32(c.eax + 0x20u);  // 00293CC9 mov eax, [eax+0x20]
            W32(c.esi + 0x20u, c.eax);  // 00293CCC mov [esi+0x20], eax
        }
        c.eax = R32(c.esp);  // 00293CCF mov eax, [esp]
    }
    c.ecx = Pop(c);  // 00293CD2 pop ecx
    return Ret(c);  // 00293CD3 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293C80) { decomp::exact::Com_GetLocalTime(ctx); }
namespace decomp::exact {
// Com_SetGlobal8D5A70 (00293E60): eax stored at 0x8D5A70 (in: EAX)
static void Com_SetGlobal8D5A70(X86Context& c) {
    W32(0x8D5A70u, c.eax);  // 00293E60 mov [0x008D5A70], eax
    return Ret(c);  // 00293E65 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293E60) { decomp::exact::Com_SetGlobal8D5A70(ctx); }
DECOMP_FUNC(00296CE0) { decomp::Com_SetBit0Field50(ctx); }
DECOMP_FUNC(00296FB0) { decomp::Com_FreeOwnedBuffer(ctx); }
DECOMP_FUNC(00297070) { decomp::Z_MallocDebug_297070(ctx); }
DECOMP_FUNC(00297250) { decomp::Mem_AllocZeroed_297250(ctx); }
DECOMP_FUNC(00297270) { decomp::Z_FreeThunk_297270(ctx); }
DECOMP_FUNC(00299760) { decomp::AnimTree_FreeThunk1(ctx); }
DECOMP_FUNC(00299770) { decomp::AnimTree_FreeThunk2(ctx); }
namespace decomp::exact {
// Cvar_ResetFromString (0029E630): the cvar named by 0x92DF90 (when more than one client) found and set (Cvar_Set2)
// to 0x92DF94 or the empty string; 1 when found
static void Cvar_ResetFromString(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x934248u);  // 0029E630 mov eax, [0x00934248]
    ua = c.eax;
    c.eax = 0x82DFEBu;  // 0029E637 mov eax, 0x82DFEB
    if (int32_t(ua) != 0) {  // 0029E63C jbe 0x0029E643
        c.eax = R32(0x92DF90u);  // 0029E63E mov eax, [0x0092DF90]
    }
    Push(c, c.eax);  // 0029E643 push eax
    CallAt(c, 0x00299710, 0x0029E649);  // 0029E644 call 0x00299710
    c.esp = c.esp + 0x4u;  // 0029E649 add esp, 0x04
    if (c.eax == 0) {  // 0029E64E jnz 0x0029E651
        return Ret(c);  // 0029E650 ret
    }
    c.ecx = R32(0x934248u);  // 0029E651 mov ecx, [0x00934248]
    ua = c.ecx; ub = 0x1u;
    if (c.ecx != 0x1u) {  // 0029E65A jz 0x0029E677
        c.ecx = 0x82DFEBu;  // 0029E65C mov ecx, 0x82DFEB
        if (ua > ub) {  // 0029E661 jbe 0x0029E669
            c.ecx = R32(0x92DF94u);  // 0029E663 mov ecx, [0x0092DF94]
        }
        c.eax = R32(c.eax);  // 0029E669 mov eax, [eax]
        Push(c, 0x0u);  // 0029E66B push 0x00
        Push(c, c.ecx);  // 0029E66D push ecx
        Push(c, c.eax);  // 0029E66E push eax
        CallAt(c, 0x0029C030, 0x0029E674);  // 0029E66F call 0x0029C030
        c.esp = c.esp + 0xCu;  // 0029E674 add esp, 0x0C
    }
    c.eax = 0x1u;  // 0029E677 mov eax, 0x01
    return Ret(c);  // 0029E67C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029E630) { decomp::exact::Cvar_ResetFromString(ctx); }
namespace decomp::exact {
// Cvar_GetIndexed (0029E680): a cvar made (Cvar_Get) and, when ebx is set, its index in the table (0x940A10, 0x2C
// bytes each) and -1 stored there and the cvars updated (Cvar_Update)
static void Cvar_GetIndexed(X86Context& c) {
    Push(c, c.ebx);  // 0029E680 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0029E681 mov ebx, [esp+0x08]
    Push(c, c.eax);  // 0029E685 push eax
    Push(c, c.ecx);  // 0029E686 push ecx
    Push(c, c.edx);  // 0029E687 push edx
    CallAt(c, 0x0029C2D0, 0x0029E68D);  // 0029E688 call 0x0029C2D0
    c.esp = c.esp + 0xCu;  // 0029E68D add esp, 0x0C
    if (c.ebx != 0) {  // 0029E692 jz 0x0029E6BA
        c.eax = c.eax - 0x940A10u;  // 0029E694 sub eax, 0x940A10
        c.ecx = c.eax;  // 0029E699 mov ecx, eax
        c.eax = 0x2E8BA2E9u;  // 0029E69B mov eax, 0x2E8BA2E9
        { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0029E6A0 imul ecx
        c.edx = uint32_t(int32_t(c.edx) >> 3u);  // 0029E6A2 sar edx, 0x03
        c.eax = c.edx;  // 0029E6A5 mov eax, edx
        c.eax = c.eax >> 31u;  // 0029E6A7 shr eax, 0x1F
        c.eax = c.eax + c.edx;  // 0029E6AA add eax, edx
        W32(c.ebx, c.eax);  // 0029E6AC mov [ebx], eax
        W32(c.ebx + 0x4u, 0xFFFFFFFFu);  // 0029E6AE mov dword ptr [ebx+0x04], 0xFFFFFFFF
        CallAt(c, 0x00296EC0, 0x0029E6BA);  // 0029E6B5 call 0x00296EC0
    }
    c.ebx = Pop(c);  // 0029E6BA pop ebx
    return Ret(c);  // 0029E6BB ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029E680) { decomp::exact::Cvar_GetIndexed(ctx); }
namespace decomp::exact {
// Cvar_SetEmpty (0029E6C0): Cvar_Set2 of the cvar eax to null
static void Cvar_SetEmpty(X86Context& c) {
    Push(c, 0x0u);  // 0029E6C0 push 0x00
    Push(c, 0x0u);  // 0029E6C2 push 0x00
    Push(c, c.eax);  // 0029E6C4 push eax
    CallAt(c, 0x0029C030, 0x0029E6CA);  // 0029E6C5 call 0x0029C030
    c.esp = c.esp + 0xCu;  // 0029E6CA add esp, 0x0C
    return Ret(c);  // 0029E6CD ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029E6C0) { decomp::exact::Cvar_SetEmpty(ctx); }
namespace decomp::exact {
// Cvar_SetString (0029E6D0): Cvar_Set2 of the cvar ecx to eax
static void Cvar_SetString(X86Context& c) {
    Push(c, 0x0u);  // 0029E6D0 push 0x00
    Push(c, c.eax);  // 0029E6D2 push eax
    Push(c, c.ecx);  // 0029E6D3 push ecx
    CallAt(c, 0x0029C030, 0x0029E6D9);  // 0029E6D4 call 0x0029C030
    c.esp = c.esp + 0xCu;  // 0029E6D9 add esp, 0x0C
    return Ret(c);  // 0029E6DC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029E6D0) { decomp::exact::Cvar_SetString(ctx); }
namespace decomp::exact {
// Cvar_WriteConfig (0029E8A0): a config file opened (0x29D3C0) and, when open, a header written (0x29AAC0), the
// cvars written (0x29BE80) and the file closed (FS_FCloseFile)
static void Cvar_WriteConfig(X86Context& c) {
    Push(c, c.esi);  // 0029E8A0 push esi
    CallAt(c, 0x0029D3C0, 0x0029E8A6);  // 0029E8A1 call 0x0029D3C0
    c.esi = c.eax;  // 0029E8A6 mov esi, eax
    if (c.esi != 0) {  // 0029E8AA jz 0x0029E8C6
        Push(c, 0x837B98u);  // 0029E8AC push 0x837B98
        Push(c, c.esi);  // 0029E8B1 push esi
        CallAt(c, 0x0029AAC0, 0x0029E8B7);  // 0029E8B2 call 0x0029AAC0
        Push(c, c.esi);  // 0029E8B7 push esi
        CallAt(c, 0x0029BE80, 0x0029E8BD);  // 0029E8B8 call 0x0029BE80
        Push(c, c.esi);  // 0029E8BD push esi
        CallAt(c, 0x00297D70, 0x0029E8C3);  // 0029E8BE call 0x00297D70
        c.esp = c.esp + 0x10u;  // 0029E8C3 add esp, 0x10
    }
    c.esi = Pop(c);  // 0029E8C6 pop esi
    return Ret(c);  // 0029E8C7 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029E8A0) { decomp::exact::Cvar_WriteConfig(ctx); }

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

// Cmd_Noclip (002FCA10): the first client's noclip (+0x584) switched, 0x95f679 noted and GAME_NOCLIPON or GAME_NOCLIPOFF printed to it
void Cmd_Noclip(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F534u);  // 002FCA10 mov eax, [0x0095F534]
    Push(c, c.esi);  // 002FCA15 push esi
    c.esi = R32(c.eax + 0x4u);  // 002FCA16 mov esi, [eax+0x04]
    if (c.esi == 0) goto loc_002FCA70;  // 002FCA1B jz 0x002FCA70
    c.eax = R32(c.esi + 0x23Cu);  // 002FCA1D mov eax, [esi+0x23C]
    c.ecx = R32(c.eax + 0x584u);  // 002FCA23 mov ecx, [eax+0x584]
    ua = c.ecx;
    Push(c, c.edi);  // 002FCA2B push edi
    if (ua != 0) {  // 002FCA2C jz 0x002FCA3C
        c.edi = 0x831D78u;  // 002FCA2E mov edi, 0x831D78
        W8(0x95F679u, uint8_t(0x0u));  // 002FCA33 mov byte ptr [0x0095F679], 0x00
        goto loc_002FCA48;  // 002FCA3A jmp 0x002FCA48
    }
    c.edi = 0x831D68u;  // 002FCA3C mov edi, 0x831D68
    W8(0x95F679u, uint8_t(0x1u));  // 002FCA41 mov byte ptr [0x0095F679], 0x01
loc_002FCA48:
    c.edx = 0u;  // 002FCA48 xor edx, edx
    SetLow8(c.edx, (c.ecx == 0) ? 1u : 0u);  // 002FCA4C setz dl
    Push(c, c.edi);  // 002FCA4F push edi
    Push(c, 0x831D5Cu);  // 002FCA50 push 0x831D5C
    W32(c.eax + 0x584u, c.edx);  // 002FCA55 mov [eax+0x584], edx
    c.esi = R32(c.esi + 0x224u);  // 002FCA5B mov esi, [esi+0x224]
    CallAt(c, 0x002A93D0, 0x002FCA66);  // 002FCA61 call 0x002A93D0
    Push(c, c.esi);  // 002FCA66 push esi
    CallAt(c, 0x002BFFD0, 0x002FCA6C);  // 002FCA67 call 0x002BFFD0
    c.esp = c.esp + 0xCu;  // 002FCA6C add esp, 0x0C
    c.edi = Pop(c);  // 002FCA6F pop edi
loc_002FCA70:
    c.esi = Pop(c);  // 002FCA70 pop esi
    return Ret(c);  // 002FCA71 ret
}

// Cvar_GetValueByName (002FDA60): st0 a cvar's float value (+0x1c), 0 when there is no such cvar
void Cvar_GetValueByName(X86Context& c) {
    Push(c, c.ecx);  // 002FDA60 push ecx
    c.eax = R32(c.esp + 0x8u);  // 002FDA61 mov eax, [esp+0x08]
    Push(c, c.eax);  // 002FDA65 push eax
    CallAt(c, 0x00299710, 0x002FDA6B);  // 002FDA66 call 0x00299710
    c.xmm[0] = X86Xmm{};  // 002FDA6B xorps xmm0, xmm0
    c.esp = c.esp + 0x4u;  // 002FDA6E add esp, 0x04
    if (c.eax != 0) {  // 002FDA73 jz 0x002FDA7A
        LoadSS(c, 0, R32(c.eax + 0x1Cu));  // 002FDA75 movss xmm0, dword ptr [eax+0x1C]
    }
    W32(c.esp, c.xmm[0].u[0]);  // 002FDA7A movss [esp], xmm0
    x87_push(c, double(F(c.esp)));  // 002FDA7F fld [esp]
    c.ecx = Pop(c);  // 002FDA82 pop ecx
    return Ret(c);  // 002FDA83 ret
}

// Cvar_SetFloatValue (002FF850): a cvar set (Cvar_Get, 0x29c030) to a float printed with "%f", quotes in the text replaced
void Cvar_SetFloatValue(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    x87_push(c, double(F(c.esp + 0x8u)));  // 002FF850 fld [esp+0x08]
    c.esp = c.esp - 0x800u;  // 002FF854 sub esp, 0x800
    c.esp = c.esp - 0x8u;  // 002FF85A sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST_scr_misc_api(c, 0); x87_pop(c); }  // 002FF85D fstp [esp]
    c.eax = c.esp + 0x8u;  // 002FF860 lea eax, [esp+0x08]
    Push(c, 0x8325B4u);  // 002FF864 push 0x8325B4
    Push(c, c.eax);  // 002FF869 push eax
    CallAt(c, 0x001EE901, 0x002FF86F);  // 002FF86A call 0x001EE901
    c.esp = c.esp + 0x10u;  // 002FF86F add esp, 0x10
    c.ecx = 0u;  // 002FF872 xor ecx, ecx
loc_002FF874:
    SetLow8(c.eax, uint32_t(R8(c.esp + c.ecx * 1)));  // 002FF874 mov al, byte ptr [esp+ecx*1]
    if ((c.eax & 0xFF) != 0) {  // 002FF879 jz 0x002FF897
        ua = (c.eax & 0xFF); ub = 0x22u;
        W8(c.esp + c.ecx * 1 + 0x400u, uint8_t((c.eax & 0xFF)));  // 002FF87D mov byte ptr [esp+ecx*1+0x400], al
        if (ua == ub) {  // 002FF884 jnz 0x002FF88E
            W8(c.esp + c.ecx * 1 + 0x400u, uint8_t(0x27u));  // 002FF886 mov byte ptr [esp+ecx*1+0x400], 0x27
        }
        c.ecx = c.ecx + 1u;  // 002FF88E inc ecx
        if (int32_t(c.ecx) < int32_t(0x400u)) goto loc_002FF874;  // 002FF895 jl 0x002FF874
    }
    Push(c, c.esi);  // 002FF897 push esi
    c.esi = R32(c.esp + 0x808u);  // 002FF898 mov esi, [esp+0x808]
    Push(c, 0x1000u);  // 002FF89F push 0x1000
    c.ecx = c.esp + 0x8u;  // 002FF8A4 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 002FF8A8 push ecx
    Push(c, c.esi);  // 002FF8A9 push esi
    CallAt(c, 0x0029C2D0, 0x002FF8AF);  // 002FF8AA call 0x0029C2D0
    Push(c, 0x1u);  // 002FF8AF push 0x01
    c.edx = c.esp + 0x14u;  // 002FF8B1 lea edx, [esp+0x14]
    Push(c, c.edx);  // 002FF8B5 push edx
    Push(c, c.esi);  // 002FF8B6 push esi
    CallAt(c, 0x0029C030, 0x002FF8BC);  // 002FF8B7 call 0x0029C030
    c.esp = c.esp + 0x18u;  // 002FF8BC add esp, 0x18
    c.esi = Pop(c);  // 002FF8BF pop esi
    c.esp = c.esp + 0x800u;  // 002FF8C0 add esp, 0x800
    return Ret(c);  // 002FF8C6 ret
}
}  // namespace
DECOMP_FUNC(002FCA10) { decomp::Cmd_Noclip(ctx); }
DECOMP_FUNC(002FDA60) { decomp::Cvar_GetValueByName(ctx); }
DECOMP_FUNC(002FF850) { decomp::Cvar_SetFloatValue(ctx); }

// ---- a3 round 1 ----
// Agent 3, round 1: small functions of 0x1E0000 and above: the at-exit of the localized strings.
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

// AtExit_LocStrings (00379950): at exit: the localized string table 0x95FE70 destroyed (0x1D9D0)
void AtExit_LocStrings(X86Context& c) {
    Push(c, 0x95FE70u);  // 00379950 push 0x95FE70
    CallAt(c, 0x0001D9D0, 0x0037995A);  // 00379955 call 0x0001D9D0
    return Ret(c);  // 0037995A ret
}
}  // namespace decomp

DECOMP_FUNC(00379950) { decomp::AtExit_LocStrings(ctx); }

// ---- a3 round 2 ----
// Agent 3, round 2: small functions of 0x1E0000 and above: the at-exit of a string vector.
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

// AtExit_StringVector_9600fc (003799C0): at exit: the strings of the vector 0x9600FC destroyed and its buffer freed (Z_Free), then the vector cleared
void AtExit_StringVector_9600fc(X86Context& c) {
    Push(c, c.ecx);  // 003799C0 push ecx
    c.eax = R32(0x9600FCu);  // 003799C1 mov eax, [0x009600FC]
    if (c.eax != 0) {  // 003799C8 jz 0x003799EA
        c.ecx = R32(c.esp);  // 003799CA mov ecx, [esp]
        Push(c, c.edi);  // 003799CD push edi
        c.edi = R32(0x960100u);  // 003799CE mov edi, [0x00960100]
        Push(c, c.ecx);  // 003799D4 push ecx
        CallAt(c, 0x00023510, 0x003799DA);  // 003799D5 call 0x00023510
        c.edx = R32(0x9600FCu);  // 003799DA mov edx, [0x009600FC]
        Push(c, c.edx);  // 003799E0 push edx
        CallAt(c, 0x000428D0, 0x003799E6);  // 003799E1 call 0x000428D0
        c.esp = c.esp + 0x8u;  // 003799E6 add esp, 0x08
        c.edi = Pop(c);  // 003799E9 pop edi
    }
    W32(0x9600FCu, 0x0u);  // 003799EA mov dword ptr [0x009600FC], 0x00
    W32(0x960100u, 0x0u);  // 003799F4 mov dword ptr [0x00960100], 0x00
    W32(0x960104u, 0x0u);  // 003799FE mov dword ptr [0x00960104], 0x00
    c.ecx = Pop(c);  // 00379A08 pop ecx
    return Ret(c);  // 00379A09 ret
}
}  // namespace decomp

DECOMP_FUNC(003799C0) { decomp::AtExit_StringVector_9600fc(ctx); }

// ---- a3 round 3 ----
// Agent 3, round 3: game functions of 0x1E0000 and above: a vector rotation.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r3.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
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
}  // namespace

// Vec3_RotateByAngles (002A2560): rotates a vector by yaw, pitch and roll angles (FastSinCos)
void Vec3_RotateByAngles(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x3Cu;  // 002A2560 sub esp, 0x3C
    LoadSS(c, 2, R32(c.eax));  // 002A2563 movss xmm2, dword ptr [eax]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 002A2567 movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 002A256C movss xmm0, dword ptr [eax+0x08]
    Push(c, c.esi);  // 002A2571 push esi
    c.ecx = 0x1u;  // 002A2572 mov ecx, 0x01
    c.eax = 0x2u;  // 002A2577 mov eax, 0x02
    c.esi = 0u;  // 002A257C xor esi, esi
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 002A257E movss [esp+0x10], xmm2
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002A2584 movss [esp+0x14], xmm1
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002A258A movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 002A2590 movss [esp+0x1C], xmm2
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 002A2596 movss [esp+0x20], xmm1
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002A259C movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.ecx);  // 002A25A2 mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.eax);  // 002A25A6 mov [esp+0x2C], eax
    W32(c.esp + 0x30u, c.eax);  // 002A25AA mov [esp+0x30], eax
    W32(c.esp + 0x34u, c.esi);  // 002A25AE mov [esp+0x34], esi
    W32(c.esp + 0x38u, c.esi);  // 002A25B2 mov [esp+0x38], esi
    W32(c.esp + 0x3Cu, c.ecx);  // 002A25B6 mov [esp+0x3C], ecx
    c.ebx = c.ebx;  // 002A25BA lea ebx, [ebx]
loc_002A25C0:
    LoadSS(c, 3, R32(c.edi + c.esi * 4));  // 002A25C0 movss xmm3, dword ptr [edi+esi*4]
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], F(0x83EAFCu)));  // 002A25CC lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002A25D0 jnp 0x002A2668
        x87_push(c, double(F(c.edi + c.esi * 4u)));  // 002A25D6 fld [edi+esi*4]
        c.ecx = c.esp + 0x8u;  // 002A25D9 lea ecx, [esp+0x08]
        { uint32_t ea = (uint32_t)(0x83ED00u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002A25DD fmul [0x0083ED00]
        { uint32_t ea = (uint32_t)(0x83EB60u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }  // 002A25E3 fdiv [0x0083EB60]
        FstpF(c, c.esp + 0x4u);  // 002A25E9 fstp [esp+0x04]
        c.eax = R32(c.esp + 0x4u);  // 002A25ED mov eax, [esp+0x04]
        Push(c, c.eax);  // 002A25F1 push eax
        c.eax = c.esp + 0x10u;  // 002A25F2 lea eax, [esp+0x10]
        CallAt(c, 0x000110F0, 0x002A25FB);  // 002A25F6 call 0x000110F0
        c.eax = R32(c.esp + c.esi * 8 + 0x2Cu);  // 002A25FB mov eax, [esp+esi*8+0x2C]
        c.ecx = R32(c.esp + c.esi * 8 + 0x30u);  // 002A25FF mov ecx, [esp+esi*8+0x30]
        LoadSS(c, 0, R32(c.esp + 0xCu));  // 002A2603 movss xmm0, dword ptr [esp+0x0C]
        LoadSS(c, 1, R32(c.esp + 0x10u));  // 002A2609 movss xmm1, dword ptr [esp+0x10]
        c.eax = c.eax << 2u;  // 002A260F shl eax, 0x02
        LoadSS(c, 2, R32(c.esp + c.eax * 1 + 0x14u));  // 002A2612 movss xmm2, dword ptr [esp+eax*1+0x14]
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 002A2618 mulss xmm2, xmm0
        c.esp = c.esp + 0x4u;  // 002A261C add esp, 0x04
        c.ecx = c.ecx << 2u;  // 002A261F shl ecx, 0x02
        LoadSS(c, 3, R32(c.esp + c.ecx * 1 + 0x10u));  // 002A2622 movss xmm3, dword ptr [esp+ecx*1+0x10]
        c.edx = c.esp + c.eax * 1 + 0x10u;  // 002A2628 lea edx, [esp+eax*1+0x10]
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[1].f[0];  // 002A262C mulss xmm3, xmm1
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 002A2630 subss xmm2, xmm3
        W32(c.esp + c.eax * 1 + 0x1Cu, c.xmm[2].u[0]);  // 002A2634 movss [esp+eax*1+0x1C], xmm2
        LoadSS(c, 2, R32(c.edx));  // 002A263A movss xmm2, dword ptr [edx]
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 002A263E mulss xmm2, xmm1
        LoadSS(c, 1, R32(c.esp + c.ecx * 1 + 0x10u));  // 002A2642 movss xmm1, dword ptr [esp+ecx*1+0x10]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002A2648 mulss xmm1, xmm0
        c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];  // 002A264C addss xmm2, xmm1
        W32(c.esp + c.ecx * 1 + 0x1Cu, c.xmm[2].u[0]);  // 002A2650 movss [esp+ecx*1+0x1C], xmm2
        LoadSS(c, 0, R32(c.esp + 0x24u));  // 002A2656 movss xmm0, dword ptr [esp+0x24]
        LoadSS(c, 1, R32(c.esp + 0x20u));  // 002A265C movss xmm1, dword ptr [esp+0x20]
        LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 002A2662 movss xmm2, dword ptr [esp+0x1C]
    }
    c.esi = c.esi + 1u;  // 002A2668 inc esi
    ua = c.esi; ub = 0x3u;
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 002A266C movss [esp+0x10], xmm2
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002A2672 movss [esp+0x14], xmm1
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002A2678 movss [esp+0x18], xmm0
    if (int32_t(ua) < int32_t(ub)) goto loc_002A25C0;  // 002A267E jl 0x002A25C0
    W32(c.ebx, c.xmm[2].u[0]);  // 002A2684 movss [ebx], xmm2
    W32(c.ebx + 0x4u, c.xmm[1].u[0]);  // 002A2688 movss [ebx+0x04], xmm1
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 002A268D movss [ebx+0x08], xmm0
    c.esi = Pop(c);  // 002A2692 pop esi
    c.esp = c.esp + 0x3Cu;  // 002A2693 add esp, 0x3C
    return Ret(c);  // 002A2696 ret
}
}  // namespace decomp

DECOMP_FUNC(002A2560) { decomp::Vec3_RotateByAngles(ctx); }

// ---- a3 round 4 ----
// Agent 3, round 4: game functions of 0x1E0000 and above: the checkpoint start.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r4.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// G_ApplyCheckpointStart (002C7F00): starts the level at a checkpoint: the player's spawn node and the actors' nodes from the checkpoint name
void G_ApplyCheckpointStart(X86Context& c) {
    Push(c, c.esi);  // 002C7F00 push esi
    Push(c, c.edi);  // 002C7F01 push edi
    c.esi = c.ecx;  // 002C7F02 mov esi, ecx
    c.edi = c.eax;  // 002C7F04 mov edi, eax
    c.eax = R32(c.esi + 0x55Cu);  // 002C7F06 mov eax, [esi+0x55C]
    if (c.eax != 0) {  // 002C7F0E jz 0x002C7F15
        c.eax = c.eax + 0x6u;  // 002C7F10 add eax, 0x06
        goto loc_002C7F17;  // 002C7F13 jmp 0x002C7F17
    }
    c.eax = 0u;  // 002C7F15 xor eax, eax
loc_002C7F17:
    Push(c, 0x988C58u);  // 002C7F17 push 0x988C58
    Push(c, c.eax);  // 002C7F1C push eax
    CallAt(c, 0x001F1443, 0x002C7F22);  // 002C7F1D call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002C7F22 add esp, 0x08
    if (c.eax != 0) goto loc_002C80A3;  // 002C7F27 jnz 0x002C80A3
    c.eax = R32(c.esi + 0x558u);  // 002C7F2D mov eax, [esi+0x558]
    if (c.eax == 0) goto loc_002C80A3;  // 002C7F35 jz 0x002C80A3
    if (c.eax == 0) goto loc_002C80A3;  // 002C7F3D jz 0x002C80A3
    c.eax = c.eax + 0x6u;  // 002C7F43 add eax, 0x06
    if (c.eax == 0) goto loc_002C80A3;  // 002C7F46 jz 0x002C80A3
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002C80A3;  // 002C7F4F jz 0x002C80A3
    c.eax = R32(c.esi + 0x558u);  // 002C7F55 mov eax, [esi+0x558]
    if (c.eax != 0) {  // 002C7F5D jz 0x002C7F64
        c.eax = c.eax + 0x6u;  // 002C7F5F add eax, 0x06
        goto loc_002C7F66;  // 002C7F62 jmp 0x002C7F66
    }
    c.eax = 0u;  // 002C7F64 xor eax, eax
loc_002C7F66:
    Push(c, 0x1u);  // 002C7F66 push 0x01
    Push(c, c.eax);  // 002C7F68 push eax
    Push(c, 0x8353B8u);  // 002C7F69 push 0x8353B8
    CallAt(c, 0x0029C030, 0x002C7F73);  // 002C7F6E call 0x0029C030
    c.eax = c.edi + 0x25Cu;  // 002C7F73 lea eax, [edi+0x25C]
    Push(c, 0x8353A4u);  // 002C7F79 push 0x8353A4
    Push(c, c.eax);  // 002C7F7E push eax
    CallAt(c, 0x0011D7C0, 0x002C7F84);  // 002C7F7F call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 002C7F84 add esp, 0x14
    if ((c.eax & 0xFF) != 0) {  // 002C7F89 jz 0x002C7FD3
        c.ecx = R32(c.esi + 0x384u);  // 002C7F8B mov ecx, [esi+0x384]
        W32(c.edi + 0x140u, c.ecx);  // 002C7F91 mov [edi+0x140], ecx
        c.edx = R32(c.esi + 0x388u);  // 002C7F97 mov edx, [esi+0x388]
        W32(c.edi + 0x144u, c.edx);  // 002C7F9D mov [edi+0x144], edx
        c.eax = R32(c.esi + 0x38Cu);  // 002C7FA3 mov eax, [esi+0x38C]
        W32(c.edi + 0x148u, c.eax);  // 002C7FA9 mov [edi+0x148], eax
        c.ecx = R32(c.esi + 0x378u);  // 002C7FAF mov ecx, [esi+0x378]
        W32(c.edi + 0x150u, c.ecx);  // 002C7FB5 mov [edi+0x150], ecx
        c.edx = R32(c.esi + 0x37Cu);  // 002C7FBB mov edx, [esi+0x37C]
        W32(c.edi + 0x154u, c.edx);  // 002C7FC1 mov [edi+0x154], edx
        c.eax = R32(c.esi + 0x380u);  // 002C7FC7 mov eax, [esi+0x380]
        W32(c.edi + 0x158u, c.eax);  // 002C7FCD mov [edi+0x158], eax
    }
    c.eax = R32(c.esi + 0x554u);  // 002C7FD3 mov eax, [esi+0x554]
    Push(c, c.ebx);  // 002C7FD9 push ebx
    c.ebx = 0u;  // 002C7FDA xor ebx, ebx
    if (int32_t(c.eax) <= 0) goto loc_002C8069;  // 002C7FDE jle 0x002C8069
    Push(c, c.ebp);  // 002C7FE4 push ebp
    c.ebp = c.esi + 0x394u;  // 002C7FE5 lea ebp, [esi+0x394]
    goto loc_002C7FF0;  // 002C7FEB jmp 0x002C7FF0
loc_002C7FF0:
    c.eax = c.edi + 0x264u;  // 002C7FF0 lea eax, [edi+0x264]
    Push(c, c.ebp);  // 002C7FF6 push ebp
    Push(c, c.eax);  // 002C7FF7 push eax
    CallAt(c, 0x0011D820, 0x002C7FFD);  // 002C7FF8 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 002C7FFD add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 002C8002 jnz 0x002C8014
        c.eax = R32(c.esi + 0x554u);  // 002C8004 mov eax, [esi+0x554]
        c.ebx = c.ebx + 1u;  // 002C800A inc ebx
        c.ebp = c.ebp + 0x1Cu;  // 002C800B add ebp, 0x1C
        if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_002C7FF0;  // 002C8010 jl 0x002C7FF0
        goto loc_002C8068;  // 002C8012 jmp 0x002C8068
    }
    c.ecx = c.ebx;  // 002C8014 mov ecx, ebx
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x1Cu));  // 002C8016 imul ecx, ecx, 0x1C
    c.edx = R32(c.ecx + c.esi * 1 + 0x3A4u);  // 002C8019 mov edx, [ecx+esi*1+0x3A4]
    c.eax = c.ecx + c.esi * 1;  // 002C8020 lea eax, [ecx+esi*1]
    W32(c.edi + 0x140u, c.edx);  // 002C8023 mov [edi+0x140], edx
    c.ecx = R32(c.eax + 0x3A8u);  // 002C8029 mov ecx, [eax+0x3A8]
    W32(c.edi + 0x144u, c.ecx);  // 002C802F mov [edi+0x144], ecx
    c.edx = R32(c.eax + 0x3ACu);  // 002C8035 mov edx, [eax+0x3AC]
    c.ebx = c.ebx + 0x21u;  // 002C803B add ebx, 0x21
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(0x1Cu));  // 002C803E imul ebx, ebx, 0x1C
    W32(c.edi + 0x148u, c.edx);  // 002C8041 mov [edi+0x148], edx
    c.ecx = R32(c.eax + 0x398u);  // 002C8047 mov ecx, [eax+0x398]
    W32(c.edi + 0x150u, c.ecx);  // 002C804D mov [edi+0x150], ecx
    c.edx = R32(c.ebx + c.esi * 1);  // 002C8053 mov edx, [ebx+esi*1]
    W32(c.edi + 0x154u, c.edx);  // 002C8056 mov [edi+0x154], edx
    c.eax = R32(c.eax + 0x3A0u);  // 002C805C mov eax, [eax+0x3A0]
    W32(c.edi + 0x158u, c.eax);  // 002C8062 mov [edi+0x158], eax
loc_002C8068:
    c.ebp = Pop(c);  // 002C8068 pop ebp
loc_002C8069:
    c.edi = R32(c.edi + 0x244u);  // 002C8069 mov edi, [edi+0x244]
    if (c.edi != 0) {  // 002C8071 jz 0x002C80A2
        c.esi = c.edi + 0x48u;  // 002C8073 lea esi, [edi+0x48]
        c.eax = c.esi;  // 002C8076 mov eax, esi
        CallAt(c, 0x00014480, 0x002C807D);  // 002C8078 call 0x00014480
        if ((c.eax & 0xFF) != 0) {  // 002C807F jz 0x002C8094
            c.eax = c.esi;  // 002C8081 mov eax, esi
            CallAt(c, 0x002BA010, 0x002C8088);  // 002C8083 call 0x002BA010
            c.edx = c.eax;  // 002C8088 mov edx, eax
            CallAt(c, 0x002BA2A0, 0x002C808F);  // 002C808A call 0x002BA2A0
            W16(c.esi, uint16_t(0x0u));  // 002C808F mov word ptr [esi], 0x00
        }
        c.ecx = R32(0x95F4F4u);  // 002C8094 mov ecx, [0x0095F4F4]
        Push(c, c.ecx);  // 002C809A push ecx
        c.ebx = c.edi;  // 002C809B mov ebx, edi
        CallAt(c, 0x002B0600, 0x002C80A2);  // 002C809D call 0x002B0600
    }
    c.ebx = Pop(c);  // 002C80A2 pop ebx
loc_002C80A3:
    c.edi = Pop(c);  // 002C80A3 pop edi
    c.esi = Pop(c);  // 002C80A4 pop esi
    return Ret(c);  // 002C80A5 ret
}
}  // namespace decomp

DECOMP_FUNC(002C7F00) { decomp::G_ApplyCheckpointStart(ctx); }

// ---- a3 round 7 ----
// Agent 3, round 7: game functions of 0x209000-0x373400 (Live and voice, streaming and file system, loading screens, menus, actors, doors, ragdolls, renderer and client init).
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n7.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
inline double& ST_a3r7(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF_a3r7(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3r7(c, 0));
    x87_pop(c);
}
}  // namespace

// Com_Freeze_f (0029E8D0): the freeze command: with two arguments (0x934248), busy-waits (Com_Milliseconds) until the seconds of the argument (atof) have passed
void Com_Freeze_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 0029E8D0 push ebp
    c.ebp = c.esp;  // 0029E8D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0029E8D3 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x14u;  // 0029E8D6 sub esp, 0x14
    ua = R32(0x934248u); ub = 0x2u;
    Push(c, c.esi);  // 0029E8E0 push esi
    if (ua != ub) goto loc_0029E929;  // 0029E8E1 jnz 0x0029E929
    c.eax = R32(0x92DF94u);  // 0029E8E3 mov eax, [0x0092DF94]
    Push(c, c.eax);  // 0029E8E8 push eax
    CallAt(c, 0x001EF056, 0x0029E8EE);  // 0029E8E9 call 0x001EF056
    FstpF_a3r7(c, c.esp + 0x18u);  // 0029E8EE fstp [esp+0x18]
    c.esp = c.esp + 0x4u;  // 0029E8F2 add esp, 0x04
    CallAt(c, 0x0029C6B0, 0x0029E8FA);  // 0029E8F5 call 0x0029C6B0
    c.esi = c.eax;  // 0029E8FA mov esi, eax
    c.esp = c.esp;  // 0029E8FC lea esp, [esp]
loc_0029E900:
    CallAt(c, 0x0029C6B0, 0x0029E905);  // 0029E900 call 0x0029C6B0
    c.eax = c.eax - c.esi;  // 0029E905 sub eax, esi
    W32(c.esp + 0x8u, c.eax);  // 0029E907 mov [esp+0x08], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0029E90B fild [esp+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST_a3r7(c, 0); x87_pop(c); }  // 0029E90F fstp [esp+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); x87_push(c, kernel::G<double>(ea)); }  // 0029E913 fld [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83EF88u); double s = kernel::G<double>(ea); double d = ST_a3r7(c, 0); ST_a3r7(c, 0) = x87_prec(c, (d * s)); }  // 0029E917 fmul [0x0083EF88]
    x87_push(c, double(F(c.esp + 0x14u)));  // 0029E91D fld [esp+0x14]
    { double t = ST_a3r7(c, 0); ST_a3r7(c, 0) = ST_a3r7(c, 1); ST_a3r7(c, 1) = t; }  // 0029E921 fxch st1
    da = ST_a3r7(c, 0); db = ST_a3r7(c, 1); x87_pop(c);  // 0029E923 fcomip st0, st1
    { ST_a3r7(c, 0) = ST_a3r7(c, 0); x87_pop(c); }  // 0029E925 fstp st0
    if (!(da > db)) goto loc_0029E900;  // 0029E927 jbe 0x0029E900
loc_0029E929:
    c.esi = Pop(c);  // 0029E929 pop esi
    c.esp = c.ebp;  // 0029E92A mov esp, ebp
    c.ebp = Pop(c);  // 0029E92C pop ebp
    return Ret(c);  // 0029E92D ret
}

// PathNodeTree_ReservoirPickDeepest (002A9D70): a path node esi offered to the pick [edi] with count [ebx]: a deeper one (+0x5e) replaces it and resets the count to 1; one as deep replaces it with chance 1/count (rand 0x1efcc0)
void PathNodeTree_ReservoirPickDeepest(X86Context& c) {
    c.eax = R32(c.edi);  // 002A9D70 mov eax, [edi]
    if (c.eax != 0) {  // 002A9D74 jz 0x002A9D99
        SetLow16(c.ecx, uint32_t(R16(c.esi + 0x5Eu)));  // 002A9D76 mov cx, word ptr [esi+0x5E]
        SetLow16(c.eax, uint32_t(R16(c.eax + 0x5Eu)));  // 002A9D7A mov ax, word ptr [eax+0x5E]
        if ((c.ecx & 0xFFFF) == (c.eax & 0xFFFF)) {  // 002A9D81 jnz 0x002A9D97
            W32(c.ebx, R32(c.ebx) + 1u);  // 002A9D83 inc [ebx]
            CallAt(c, 0x001EFCC0, 0x002A9D8A);  // 002A9D85 call 0x001EFCC0
            c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.ebx)));  // 002A9D8A imul eax, [ebx]
            if (int32_t(c.eax) > int32_t(0x7FFFu)) goto loc_002A9DA1;  // 002A9D92 jnle 0x002A9DA1
            W32(c.edi, c.esi);  // 002A9D94 mov [edi], esi
            return Ret(c);  // 002A9D96 ret
        }
        if (int16_t(c.ecx) <= int16_t(c.eax)) goto loc_002A9DA1;  // 002A9D97 jle 0x002A9DA1 (cmp cx, ax)
    }
    W32(c.edi, c.esi);  // 002A9D99 mov [edi], esi
    W32(c.ebx, 0x1u);  // 002A9D9B mov dword ptr [ebx], 0x01
loc_002A9DA1:
    return Ret(c);  // 002A9DA1 ret
}
}  // namespace decomp

DECOMP_FUNC(0029E8D0) { decomp::Com_Freeze_f(ctx); }
DECOMP_FUNC(002A9D70) { decomp::PathNodeTree_ReservoirPickDeepest(ctx); }

// ---- a3 round 8 ----
// Agent 3, round 8: game, client, Live, stream, front end and file functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n8.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Loc_BeginStringFile (002C5A00): a localized string file's reader edi begun for the path eax (ret 4): its name (no path, no extension, upper case) kept as a string at +0x3c, its folder at +0x58, +0x74 set when the folder is english, and the argument kept at +0x84
void Loc_BeginStringFile(X86Context& c) {
    c.esp = c.esp - 0x80u;  // 002C5A00 sub esp, 0x80
    Push(c, c.esi);  // 002C5A06 push esi
    c.esi = c.eax;  // 002C5A07 mov esi, eax
    CallAt(c, 0x002A8A80, 0x002C5A0E);  // 002C5A09 call 0x002A8A80
    c.edx = c.eax;  // 002C5A0E mov edx, eax
    CallAt(c, 0x002A8A40, 0x002C5A15);  // 002C5A10 call 0x002A8A40
    c.edx = c.esp + 0x4u;  // 002C5A15 lea edx, [esp+0x04]
    c.esp = c.esp;  // 002C5A19 lea esp, [esp]
loc_002C5A20:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002C5A20 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002C5A22 inc eax
    W8(c.edx, uint8_t((c.ecx & 0xFF)));  // 002C5A23 mov byte ptr [edx], cl
    c.edx = c.edx + 1u;  // 002C5A25 inc edx
    if ((c.ecx & 0xFF) != 0) goto loc_002C5A20;  // 002C5A28 jnz 0x002C5A20
    c.eax = c.esp + 0x4u;  // 002C5A2A lea eax, [esp+0x04]
    Push(c, c.eax);  // 002C5A2E push eax
    CallAt(c, 0x001FA3D5, 0x002C5A34);  // 002C5A2F call 0x001FA3D5
    c.eax = c.esp + 0x8u;  // 002C5A34 lea eax, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 002C5A38 add esp, 0x04
    c.edx = c.eax + 0x1u;  // 002C5A3B lea edx, [eax+0x01]
    c.edi = c.edi;  // 002C5A3E mov edi, edi
loc_002C5A40:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002C5A40 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002C5A42 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002C5A40;  // 002C5A45 jnz 0x002C5A40
    c.eax = c.eax - c.edx;  // 002C5A47 sub eax, edx
    Push(c, c.eax);  // 002C5A49 push eax
    c.ecx = c.esp + 0x8u;  // 002C5A4A lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 002C5A4E push ecx
    c.ecx = c.edi + 0x3Cu;  // 002C5A4F lea ecx, [edi+0x3C]
    CallAt(c, 0x00015920, 0x002C5A57);  // 002C5A52 call 0x00015920
    c.eax = c.esi;  // 002C5A57 mov eax, esi
    CallAt(c, 0x002A8AE0, 0x002C5A5E);  // 002C5A59 call 0x002A8AE0
    c.edx = c.eax;  // 002C5A5E mov edx, eax
    CallAt(c, 0x002A8A40, 0x002C5A65);  // 002C5A60 call 0x002A8A40
    c.ecx = c.eax;  // 002C5A65 mov ecx, eax
    c.esi = c.ecx + 0x1u;  // 002C5A67 lea esi, [ecx+0x01]
    c.ebx = c.ebx;  // 002C5A6A lea ebx, [ebx]
loc_002C5A70:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 002C5A70 mov dl, byte ptr [ecx]
    c.ecx = c.ecx + 1u;  // 002C5A72 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_002C5A70;  // 002C5A75 jnz 0x002C5A70
    c.ecx = c.ecx - c.esi;  // 002C5A77 sub ecx, esi
    Push(c, c.ecx);  // 002C5A79 push ecx
    c.esi = c.edi + 0x58u;  // 002C5A7A lea esi, [edi+0x58]
    Push(c, c.eax);  // 002C5A7D push eax
    c.ecx = c.esi;  // 002C5A7E mov ecx, esi
    CallAt(c, 0x00015920, 0x002C5A85);  // 002C5A80 call 0x00015920
    if (R32(c.esi + 0x18u) >= 0x10u) {  // 002C5A89 jb 0x002C5A90
        c.esi = R32(c.esi + 0x4u);  // 002C5A8B mov esi, [esi+0x04]
        goto loc_002C5A93;  // 002C5A8E jmp 0x002C5A93
    }
    c.esi = c.esi + 0x4u;  // 002C5A90 add esi, 0x04
loc_002C5A93:
    Push(c, 0x833518u);  // 002C5A93 push 0x833518
    Push(c, c.esi);  // 002C5A98 push esi
    CallAt(c, 0x001F1443, 0x002C5A9E);  // 002C5A99 call 0x001F1443
    c.edx = R32(c.esp + 0x90u);  // 002C5A9E mov edx, [esp+0x90]
    c.esp = c.esp + 0x8u;  // 002C5AA5 add esp, 0x08
    // 002C5AA8 neg eax; 002C5AAA sbb eax, eax (-1 when eax was not 0); 002C5AAC inc eax
    c.eax = (c.eax == 0) ? 1u : 0u;
    W32(c.edi + 0x74u, c.eax);  // 002C5AAD mov [edi+0x74], eax
    W32(c.edi + 0x84u, c.edx);  // 002C5AB0 mov [edi+0x84], edx
    c.esi = Pop(c);  // 002C5AB6 pop esi
    c.esp = c.esp + 0x80u;  // 002C5AB7 add esp, 0x80
    return Ret(c, 0x4);  // 002C5ABD ret 0x04
}
}  // namespace decomp

DECOMP_FUNC(002C5A00) { decomp::Loc_BeginStringFile(ctx); }

// ---- a3 round 9 ----
// Agent 3, round 9: actor, Live, stream, client, server, localization and front end functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n9.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// CG_ShellShock_ParseParams (0029E700): parses the shell shock parameters
void CG_ShellShock_ParseParams(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0029E700 push ebp
    c.ebp = c.esp;  // 0029E701 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0029E703 and esp, 0xFFFFFFF8
    c.eax = 0x10004u;  // 0029E706 mov eax, 0x10004
    CallAt(c, 0x001F0FB0, 0x0029E710);  // 0029E70B call 0x001F0FB0
    c.ecx = R32(c.ebp + 0xCu);  // 0029E710 mov ecx, [ebp+0x0C]
    Push(c, c.ebx);  // 0029E713 push ebx
    c.edx = c.ecx;  // 0029E714 mov edx, ecx
    Push(c, c.esi);  // 0029E716 push esi
    Push(c, c.edi);  // 0029E717 push edi
    c.ecx = c.ecx >> 2u;  // 0029E718 shr ecx, 0x02
    c.eax = 0u;  // 0029E71B xor eax, eax
    c.edi = c.esp + 0x10u;  // 0029E71D lea edi, [esp+0x10]
    x86_rep_stos(c, kernel::g_base, 4);  // 0029E721 rep stosd
    c.ecx = c.edx;  // 0029E723 mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 0029E725 and ecx, 0x03
    x86_rep_stos(c, kernel::g_base, 1);  // 0029E728 rep stosb
    c.eax = R32(c.ebp + 0x14u);  // 0029E72A mov eax, [ebp+0x14]
    Push(c, c.eax);  // 0029E72D push eax
    W32(c.esp + 0x10u, 0x0u);  // 0029E72E mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x002A9CF0, 0x0029E73B);  // 0029E736 call 0x002A9CF0
    c.ebx = R32(0x8D4CA0u);  // 0029E73B mov ebx, [0x008D4CA0]
    c.esp = c.esp + 0x4u;  // 0029E741 add esp, 0x04
loc_0029E744:
    c.eax = R32(c.ebx + 0x84u);  // 0029E744 mov eax, [ebx+0x84]
    c.esi = 0u;  // 0029E74A xor esi, esi
    if (c.eax != c.esi) {  // 0029E74E jz 0x0029E76B
        c.ecx = R32(c.ebx + 0x98u);  // 0029E750 mov ecx, [ebx+0x98]
        c.edx = R32(c.ebx + 0x94u);  // 0029E756 mov edx, [ebx+0x94]
        W32(c.ebx + 0x84u, c.esi);  // 0029E75C mov [ebx+0x84], esi
        W32(c.ebp + 0x10u, c.ecx);  // 0029E762 mov [ebp+0x10], ecx
        W32(c.ebx + 0x80u, c.edx);  // 0029E765 mov [ebx+0x80], edx
    }
    c.eax = c.ebp + 0x10u;  // 0029E76B lea eax, [ebp+0x10]
    Push(c, 0x1u);  // 0029E76E push 0x01
    Push(c, c.eax);  // 0029E770 push eax
    CallAt(c, 0x002B0250, 0x0029E776);  // 0029E771 call 0x002B0250
    c.edi = c.eax;  // 0029E776 mov edi, eax
    SetLow8(c.eax, uint32_t(R8(c.edi)));  // 0029E778 mov al, byte ptr [edi]
    c.esp = c.esp + 0x8u;  // 0029E77A add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0029E853;  // 0029E77F jz 0x0029E853
    c.eax = R32(c.ebp + 0xCu);  // 0029E785 mov eax, [ebp+0x0C]
    if (int32_t(c.eax) <= 0) goto loc_0029E81C;  // 0029E78A jle 0x0029E81C
loc_0029E790:
    c.ebx = R32(c.ebp + 0x8u);  // 0029E790 mov ebx, [ebp+0x08]
    c.ecx = R32(c.ebx + c.esi * 4);  // 0029E793 mov ecx, [ebx+esi*4]
    Push(c, c.ecx);  // 0029E796 push ecx
    Push(c, c.edi);  // 0029E797 push edi
    CallAt(c, 0x001F1443, 0x0029E79D);  // 0029E798 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0029E79D add esp, 0x08
    if (c.eax != 0) {  // 0029E7A2 jz 0x0029E7AE
        c.eax = R32(c.ebp + 0xCu);  // 0029E7A4 mov eax, [ebp+0x0C]
        c.esi = c.esi + 1u;  // 0029E7A7 inc esi
        if (int32_t(c.esi) < int32_t(c.eax)) goto loc_0029E790;  // 0029E7AA jl 0x0029E790
        goto loc_0029E816;  // 0029E7AC jmp 0x0029E816
    }
    c.eax = R32(0x8D4CA0u);  // 0029E7AE mov eax, [0x008D4CA0]
    c.ecx = R32(c.eax + 0x84u);  // 0029E7B3 mov ecx, [eax+0x84]
    if (c.ecx != 0) {  // 0029E7BB jz 0x0029E7E6
        c.ecx = R32(c.eax + 0x88u);  // 0029E7BD mov ecx, [eax+0x88]
        ua = c.ecx;
        W32(c.eax + 0x84u, 0x0u);  // 0029E7C5 mov dword ptr [eax+0x84], 0x00
        if (ua == 0) goto loc_0029E7F4;  // 0029E7CF jz 0x0029E7F4
        c.edx = R32(c.eax + 0x98u);  // 0029E7D1 mov edx, [eax+0x98]
        c.ecx = R32(c.eax + 0x94u);  // 0029E7D7 mov ecx, [eax+0x94]
        W32(c.ebp + 0x10u, c.edx);  // 0029E7DD mov [ebp+0x10], edx
        W32(c.eax + 0x80u, c.ecx);  // 0029E7E0 mov [eax+0x80], ecx
    }
    c.edx = c.ebp + 0x10u;  // 0029E7E6 lea edx, [ebp+0x10]
    Push(c, 0x0u);  // 0029E7E9 push 0x00
    Push(c, c.edx);  // 0029E7EB push edx
    CallAt(c, 0x002B0250, 0x0029E7F1);  // 0029E7EC call 0x002B0250
    c.esp = c.esp + 0x8u;  // 0029E7F1 add esp, 0x08
loc_0029E7F4:
    Push(c, 0x1u);  // 0029E7F4 push 0x01
    Push(c, c.eax);  // 0029E7F6 push eax
    c.eax = R32(c.ebx + c.esi * 4);  // 0029E7F7 mov eax, [ebx+esi*4]
    Push(c, c.eax);  // 0029E7FA push eax
    CallAt(c, 0x0029C030, 0x0029E800);  // 0029E7FB call 0x0029C030
    SetLow8(c.ecx, uint32_t(R8(c.esp + c.esi * 1 + 0x1Cu)));  // 0029E800 mov cl, byte ptr [esp+esi*1+0x1C]
    c.eax = c.esp + c.esi * 1 + 0x1Cu;  // 0029E804 lea eax, [esp+esi*1+0x1C]
    c.esp = c.esp + 0xCu;  // 0029E808 add esp, 0x0C
    if ((c.ecx & 0xFF) != 0) goto loc_0029E816;  // 0029E80D jnz 0x0029E816
    W8(c.eax, uint8_t(0x1u));  // 0029E80F mov byte ptr [eax], 0x01
    W32(c.esp + 0xCu, R32(c.esp + 0xCu) + 1u);  // 0029E812 inc [esp+0x0C]
loc_0029E816:
    c.ebx = R32(0x8D4CA0u);  // 0029E816 mov ebx, [0x008D4CA0]
loc_0029E81C:
    c.ecx = R32(c.ebp + 0x10u);  // 0029E81C mov ecx, [ebp+0x10]
    if (c.ecx == 0) goto loc_0029E744;  // 0029E821 jz 0x0029E744
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx)))));  // 0029E827 movsx eax, byte ptr [ecx]
    if (c.eax == 0) goto loc_0029E84B;  // 0029E82C jz 0x0029E84B
    c.edi = c.edi;  // 0029E82E mov edi, edi
loc_0029E830:
    c.ecx = c.ecx + 1u;  // 0029E830 inc ecx
    if (c.eax != 0xAu) {  // 0029E834 jz 0x0029E845
        c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx)))));  // 0029E836 movsx eax, byte ptr [ecx]
        if (c.eax != 0) goto loc_0029E830;  // 0029E83B jnz 0x0029E830
        W32(c.ebp + 0x10u, c.ecx);  // 0029E83D mov [ebp+0x10], ecx
        goto loc_0029E744;  // 0029E840 jmp 0x0029E744
    }
    W32(c.ebx + 0x80u, R32(c.ebx + 0x80u) + 1u);  // 0029E845 inc [ebx+0x80]
loc_0029E84B:
    W32(c.ebp + 0x10u, c.ecx);  // 0029E84B mov [ebp+0x10], ecx
    goto loc_0029E744;  // 0029E84E jmp 0x0029E744
loc_0029E853:
    c.eax = R32(0x927F54u);  // 0029E853 mov eax, [0x00927F54]
    if (c.eax == c.esi) {  // 0029E85A jnz 0x0029E86A
        Push(c, 0x8338C8u);  // 0029E85C push 0x8338C8
        Push(c, c.esi);  // 0029E861 push esi
        CallAt(c, 0x002938F0, 0x0029E867);  // 0029E862 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 0029E867 add esp, 0x08
    }
    c.ecx = R32(c.ebp + 0xCu);  // 0029E86A mov ecx, [ebp+0x0C]
    c.edx = R32(c.esp + 0xCu);  // 0029E86D mov edx, [esp+0x0C]
    c.eax = c.eax - 1u;  // 0029E871 dec eax
    W32(0x927F54u, c.eax);  // 0029E872 mov [0x00927F54], eax
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x11Cu));  // 0029E877 imul eax, eax, 0x11C
    c.eax = c.eax + 0x8D3AE0u;  // 0029E87D add eax, 0x8D3AE0
    W32(0x8D4CA0u, c.eax);  // 0029E882 mov [0x008D4CA0], eax
    c.edi = Pop(c);  // 0029E887 pop edi
    c.eax = 0u;  // 0029E888 xor eax, eax
    ua = c.edx; ub = c.ecx;
    c.esi = Pop(c);  // 0029E88C pop esi
    SetLow8(c.eax, (ua == ub) ? 1u : 0u);  // 0029E88D setz al
    c.ebx = Pop(c);  // 0029E890 pop ebx
    c.esp = c.ebp;  // 0029E891 mov esp, ebp
    c.ebp = Pop(c);  // 0029E893 pop ebp
    return Ret(c);  // 0029E894 ret
}
}  // namespace decomp

DECOMP_FUNC(0029E700) { decomp::CG_ShellShock_ParseParams(ctx); }

// ---- a1 round 9 ----
// Agent 1, round 9: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// Z_MallocJump (00011040): a second entry of the zone allocator: a jump to Z_MallocThunk (0x42C10)
void Z_MallocJump(X86Context& c) {
    return Jump(c, 0x00042C10);  // 00011040 jmp 0x00042C10
}

}  // namespace
}  // namespace
DECOMP_FUNC(00011040) { decomp::Z_MallocJump(ctx); }
// ---- a3 round 10 ----
// Agent 3, round 10: actor, vehicle, mover, cgame, file system, stream, input and front end functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n10.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
inline double& ST_a3r10(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF_a3r10(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3r10(c, 0));
    x87_pop(c);
}
}  // namespace

// FS_Seek (0029A8B0): seeks in a file
void FS_Seek(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = 0x10000u;  // 0029A8B0 mov eax, 0x10000
    CallAt(c, 0x001F0FB0, 0x0029A8BA);  // 0029A8B5 call 0x001F0FB0
    Push(c, c.ebp);  // 0029A8BA push ebp
    c.ebp = R32(c.esp + 0x1000Cu);  // 0029A8BB mov ebp, [esp+0x1000C]
    Push(c, c.esi);  // 0029A8C2 push esi
    c.esi = R32(c.esp + 0x1000Cu);  // 0029A8C3 mov esi, [esp+0x1000C]
    c.esi = c.esi + c.esi * 8;  // 0029A8CA lea esi, [esi+esi*8]
    c.esi = c.esi << 5u;  // 0029A8CD shl esi, 0x05
    c.eax = R32(c.esi + 0x9477B8u);  // 0029A8D0 mov eax, [esi+0x9477B8]
    ua = c.eax;
    Push(c, c.edi);  // 0029A8D8 push edi
    c.edi = c.ecx;  // 0029A8D9 mov edi, ecx
    if (ua == 0) goto loc_0029AA57;  // 0029A8DB jz 0x0029AA57
    if (c.edi != 0) goto loc_0029A926;  // 0029A8E3 jnz 0x0029A926
    if (c.ebp == 0x2u) {  // 0029A8E8 jnz 0x0029A916
        c.eax = R32(c.esi + 0x9477B4u);  // 0029A8EA mov eax, [esi+0x9477B4]
        c.ecx = R32(c.esi + 0x9477A0u);  // 0029A8F0 mov ecx, [esi+0x9477A0]
        Push(c, c.eax);  // 0029A8F6 push eax
        Push(c, c.ecx);  // 0029A8F7 push ecx
        CallAt(c, 0x000572F0, 0x0029A8FD);  // 0029A8F8 call 0x000572F0
        c.edx = R32(c.esi + 0x9477A0u);  // 0029A8FD mov edx, [esi+0x9477A0]
        Push(c, c.edx);  // 0029A903 push edx
        CallAt(c, 0x00057BD0, 0x0029A909);  // 0029A904 call 0x00057BD0
        c.esp = c.esp + 0xCu;  // 0029A909 add esp, 0x0C
        c.edi = Pop(c);  // 0029A90C pop edi
        c.esi = Pop(c);  // 0029A90D pop esi
        c.ebp = Pop(c);  // 0029A90E pop ebp
        c.esp = c.esp + 0x10000u;  // 0029A90F add esp, 0x10000
        return Ret(c);  // 0029A915 ret
    }
    if (c.ebp != 0) goto loc_0029A926;  // 0029A918 jnz 0x0029A926
    c.edi = Pop(c);  // 0029A91A pop edi
    c.esi = Pop(c);  // 0029A91B pop esi
    c.eax = 0u;  // 0029A91C xor eax, eax
    c.ebp = Pop(c);  // 0029A91E pop ebp
    c.esp = c.esp + 0x10000u;  // 0029A91F add esp, 0x10000
    return Ret(c);  // 0029A925 ret
loc_0029A926:
    c.eax = R32(c.esi + 0x9477A0u);  // 0029A926 mov eax, [esi+0x9477A0]
    Push(c, c.ebx);  // 0029A92C push ebx
    Push(c, c.eax);  // 0029A92D push eax
    CallAt(c, 0x00057810, 0x0029A933);  // 0029A92E call 0x00057810
    c.esp = c.esp + 0x4u;  // 0029A933 add esp, 0x04
    ua = c.ebp;
    c.ebx = c.eax;  // 0029A938 mov ebx, eax
    if (ua == 0) {  // 0029A93A jnz 0x0029A96E
        if (int32_t(c.edi) >= 0) goto loc_0029A9F4;  // 0029A93E jnl 0x0029A9F4
        c.ecx = R32(c.esi + 0x9477B4u);  // 0029A944 mov ecx, [esi+0x9477B4]
        c.edx = R32(c.esi + 0x9477A0u);  // 0029A94A mov edx, [esi+0x9477A0]
        Push(c, c.ecx);  // 0029A950 push ecx
        Push(c, c.edx);  // 0029A951 push edx
        CallAt(c, 0x000572F0, 0x0029A957);  // 0029A952 call 0x000572F0
        c.eax = R32(c.esi + 0x9477A0u);  // 0029A957 mov eax, [esi+0x9477A0]
        Push(c, c.eax);  // 0029A95D push eax
        CallAt(c, 0x00057BD0, 0x0029A963);  // 0029A95E call 0x00057BD0
        c.esp = c.esp + 0xCu;  // 0029A963 add esp, 0x0C
        c.esi = c.ebx + c.edi * 1;  // 0029A966 lea esi, [ebx+edi*1]
        goto loc_0029A9F6;  // 0029A969 jmp 0x0029A9F6
    }
    if (c.ebp == 0x1u) {  // 0029A971 jnz 0x0029A9C5
        c.ebp = R32(c.esp + 0x10014u);  // 0029A973 mov ebp, [esp+0x10014]
        c.eax = c.ebp;  // 0029A97A mov eax, ebp
        CallAt(c, 0x00298000, 0x0029A981);  // 0029A97C call 0x00298000
        c.eax = c.eax + c.edi;  // 0029A981 add eax, edi
        if (int32_t(c.eax) < int32_t(c.ebx)) {  // 0029A985 jnl 0x0029A9B6
            c.ecx = R32(c.esi + 0x9477B4u);  // 0029A987 mov ecx, [esi+0x9477B4]
            c.edx = R32(c.esi + 0x9477A0u);  // 0029A98D mov edx, [esi+0x9477A0]
            Push(c, c.ecx);  // 0029A993 push ecx
            Push(c, c.edx);  // 0029A994 push edx
            CallAt(c, 0x000572F0, 0x0029A99A);  // 0029A995 call 0x000572F0
            c.eax = R32(c.esi + 0x9477A0u);  // 0029A99A mov eax, [esi+0x9477A0]
            Push(c, c.eax);  // 0029A9A0 push eax
            CallAt(c, 0x00057BD0, 0x0029A9A6);  // 0029A9A1 call 0x00057BD0
            c.esp = c.esp + 0xCu;  // 0029A9A6 add esp, 0x0C
            c.eax = c.ebp;  // 0029A9A9 mov eax, ebp
            CallAt(c, 0x00298000, 0x0029A9B0);  // 0029A9AB call 0x00298000
            c.esi = c.eax;  // 0029A9B0 mov esi, eax
            c.esi = c.esi + c.edi;  // 0029A9B2 add esi, edi
            goto loc_0029A9FD;  // 0029A9B4 jmp 0x0029A9FD
        }
        c.eax = c.ebp;  // 0029A9B6 mov eax, ebp
        CallAt(c, 0x00298000, 0x0029A9BD);  // 0029A9B8 call 0x00298000
        c.esi = c.eax;  // 0029A9BD mov esi, eax
        c.edi = c.edi - c.ebx;  // 0029A9BF sub edi, ebx
        c.esi = c.esi + c.edi;  // 0029A9C1 add esi, edi
        goto loc_0029A9FD;  // 0029A9C3 jmp 0x0029A9FD
    }
    if (c.ebp != 0x2u) goto loc_0029AA49;  // 0029A9C8 jnz 0x0029AA49
    if (int32_t(c.edi) < int32_t(c.ebx)) {  // 0029A9CC jnl 0x0029A9F2
        c.ecx = R32(c.esi + 0x9477B4u);  // 0029A9CE mov ecx, [esi+0x9477B4]
        c.edx = R32(c.esi + 0x9477A0u);  // 0029A9D4 mov edx, [esi+0x9477A0]
        Push(c, c.ecx);  // 0029A9DA push ecx
        Push(c, c.edx);  // 0029A9DB push edx
        CallAt(c, 0x000572F0, 0x0029A9E1);  // 0029A9DC call 0x000572F0
        c.eax = R32(c.esi + 0x9477A0u);  // 0029A9E1 mov eax, [esi+0x9477A0]
        Push(c, c.eax);  // 0029A9E7 push eax
        CallAt(c, 0x00057BD0, 0x0029A9ED);  // 0029A9E8 call 0x00057BD0
        c.esp = c.esp + 0xCu;  // 0029A9ED add esp, 0x0C
        goto loc_0029A9F4;  // 0029A9F0 jmp 0x0029A9F4
    }
    c.edi = c.edi - c.ebx;  // 0029A9F2 sub edi, ebx
loc_0029A9F4:
    c.esi = c.edi;  // 0029A9F4 mov esi, edi
loc_0029A9F6:
    c.ebp = R32(c.esp + 0x10014u);  // 0029A9F6 mov ebp, [esp+0x10014]
loc_0029A9FD:
    if (c.esi == 0) goto loc_0029AA3C;  // 0029A9FF jz 0x0029AA3C
loc_0029AA01:
    ua = c.esi; ub = 0x10000u;
    Push(c, c.ebp);  // 0029AA07 push ebp
    if (int32_t(ua) < int32_t(ub)) {  // 0029AA08 jnl 0x0029AA1C
        c.ecx = c.esp + 0x14u;  // 0029AA0A lea ecx, [esp+0x14]
        Push(c, c.esi);  // 0029AA0E push esi
        Push(c, c.ecx);  // 0029AA0F push ecx
        CallAt(c, 0x00297AF0, 0x0029AA15);  // 0029AA10 call 0x00297AF0
        c.esp = c.esp + 0xCu;  // 0029AA15 add esp, 0x0C
        c.esi = 0u;  // 0029AA18 xor esi, esi
        goto loc_0029AA34;  // 0029AA1A jmp 0x0029AA34
    }
    c.edx = c.esp + 0x14u;  // 0029AA1C lea edx, [esp+0x14]
    Push(c, 0x10000u);  // 0029AA20 push 0x10000
    Push(c, c.edx);  // 0029AA25 push edx
    CallAt(c, 0x00297AF0, 0x0029AA2B);  // 0029AA26 call 0x00297AF0
    c.esp = c.esp + 0xCu;  // 0029AA2B add esp, 0x0C
    c.esi = c.esi - 0x10000u;  // 0029AA2E sub esi, 0x10000
loc_0029AA34:
    if (c.eax == 0) goto loc_0029AA49;  // 0029AA36 jz 0x0029AA49
    if (c.esi != 0) goto loc_0029AA01;  // 0029AA3A jnz 0x0029AA01
loc_0029AA3C:
    c.eax = 0u;  // 0029AA3C xor eax, eax
    c.ebx = Pop(c);  // 0029AA3E pop ebx
loc_0029AA3F:
    c.edi = Pop(c);  // 0029AA3F pop edi
    c.esi = Pop(c);  // 0029AA40 pop esi
    c.ebp = Pop(c);  // 0029AA41 pop ebp
    c.esp = c.esp + 0x10000u;  // 0029AA42 add esp, 0x10000
    return Ret(c);  // 0029AA48 ret
loc_0029AA49:
    c.ebx = Pop(c);  // 0029AA49 pop ebx
    c.edi = Pop(c);  // 0029AA4A pop edi
    c.esi = Pop(c);  // 0029AA4B pop esi
    c.eax = c.eax | 0xFFFFFFFFu;  // 0029AA4C or eax, 0xFFFFFFFF
    c.ebp = Pop(c);  // 0029AA4F pop ebp
    c.esp = c.esp + 0x10000u;  // 0029AA50 add esp, 0x10000
    return Ret(c);  // 0029AA56 ret
loc_0029AA57:
    ua = c.ebp; ub = 0x0u;
    c.ebp = c.ebp - 0x0u;  // 0029AA57 sub ebp, 0x00
    c.esi = R32(c.esi + 0x9477A0u);  // 0029AA5A mov esi, [esi+0x9477A0]
    if (ua != ub) {  // 0029AA60 jz 0x0029AA99
        c.ebp = c.ebp - 1u;  // 0029AA62 dec ebp
        if (c.ebp != 0) {  // 0029AA63 jz 0x0029AA7F
            c.eax = 0u;  // 0029AA65 xor eax, eax
            c.ebp = c.ebp - 1u;  // 0029AA67 dec ebp
            if (c.ebp != 0) goto loc_0029AA3F;  // 0029AA68 jnz 0x0029AA3F
            Push(c, c.eax);  // 0029AA6A push eax
            Push(c, c.edi);  // 0029AA6B push edi
            Push(c, c.esi);  // 0029AA6C push esi
            CallAt(c, 0x001F06FB, 0x0029AA72);  // 0029AA6D call 0x001F06FB
            c.esp = c.esp + 0xCu;  // 0029AA72 add esp, 0x0C
            c.edi = Pop(c);  // 0029AA75 pop edi
            c.esi = Pop(c);  // 0029AA76 pop esi
            c.ebp = Pop(c);  // 0029AA77 pop ebp
            c.esp = c.esp + 0x10000u;  // 0029AA78 add esp, 0x10000
            return Ret(c);  // 0029AA7E ret
        }
        c.eax = 0x2u;  // 0029AA7F mov eax, 0x02
        Push(c, c.eax);  // 0029AA84 push eax
        Push(c, c.edi);  // 0029AA85 push edi
        Push(c, c.esi);  // 0029AA86 push esi
        CallAt(c, 0x001F06FB, 0x0029AA8C);  // 0029AA87 call 0x001F06FB
        c.esp = c.esp + 0xCu;  // 0029AA8C add esp, 0x0C
        c.edi = Pop(c);  // 0029AA8F pop edi
        c.esi = Pop(c);  // 0029AA90 pop esi
        c.ebp = Pop(c);  // 0029AA91 pop ebp
        c.esp = c.esp + 0x10000u;  // 0029AA92 add esp, 0x10000
        return Ret(c);  // 0029AA98 ret
    }
    c.eax = 0x1u;  // 0029AA99 mov eax, 0x01
    Push(c, c.eax);  // 0029AA9E push eax
    Push(c, c.edi);  // 0029AA9F push edi
    Push(c, c.esi);  // 0029AAA0 push esi
    CallAt(c, 0x001F06FB, 0x0029AAA6);  // 0029AAA1 call 0x001F06FB
    c.esp = c.esp + 0xCu;  // 0029AAA6 add esp, 0x0C
    c.edi = Pop(c);  // 0029AAA9 pop edi
    c.esi = Pop(c);  // 0029AAAA pop esi
    c.ebp = Pop(c);  // 0029AAAB pop ebp
    c.esp = c.esp + 0x10000u;  // 0029AAAC add esp, 0x10000
    return Ret(c);  // 0029AAB2 ret
}

// Cvar_Set2 (0029C030): sets a cvar's value, checking its flags
void Cvar_Set2(X86Context& c) {
    uint32_t sa = 0, sb = 0;
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0029C030 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 0029C031 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 0029C035 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0029C036 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 0029C03A push esi
    Push(c, c.edi);  // 0029C03B push edi
    Push(c, c.ebx);  // 0029C03C push ebx
    Push(c, c.ebp);  // 0029C03D push ebp
    Push(c, 0x837AFCu);  // 0029C03E push 0x837AFC
    CallAt(c, 0x002A93D0, 0x0029C048);  // 0029C043 call 0x002A93D0
    c.eax = c.ebx;  // 0029C048 mov eax, ebx
    c.esp = c.esp + 0xCu;  // 0029C04A add esp, 0x0C
    c.edx = 0u;  // 0029C04D xor edx, edx
    c.esi = c.eax + 0x1u;  // 0029C04F lea esi, [eax+0x01]
loc_0029C052:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0029C052 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0029C054 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0029C052;  // 0029C057 jnz 0x0029C052
    ua = c.eax; ub = c.esi;
    c.eax = c.eax - c.esi;  // 0029C059 sub eax, esi
    W32(c.esp + 0x14u, c.eax);  // 0029C05B mov [esp+0x14], eax
    if (ua == ub) goto loc_0029C07E;  // 0029C05F jz 0x0029C07E
loc_0029C061:
    if (uint32_t(R8(c.edx + c.ebx * 1)) == 0x5Cu) {  // 0029C065 jnz 0x0029C06B
        W8(c.edx + c.ebx * 1, uint8_t(0x2Fu));  // 0029C067 mov byte ptr [edx+ebx*1], 0x2F
    }
    c.eax = c.ebx;  // 0029C06B mov eax, ebx
    c.edx = c.edx + 1u;  // 0029C06D inc edx
    c.esi = c.eax + 0x1u;  // 0029C06E lea esi, [eax+0x01]
loc_0029C071:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0029C071 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0029C073 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0029C071;  // 0029C076 jnz 0x0029C071
    c.eax = c.eax - c.esi;  // 0029C078 sub eax, esi
    if (c.edx < c.eax) goto loc_0029C061;  // 0029C07C jb 0x0029C061
loc_0029C07E:
    if (c.ebp == 0) goto loc_0029C0AF;  // 0029C080 jz 0x0029C0AF
    Push(c, 0x5Cu);  // 0029C082 push 0x5C
    Push(c, c.ebp);  // 0029C084 push ebp
    CallAt(c, 0x001EF5E0, 0x0029C08A);  // 0029C085 call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 0029C08A add esp, 0x08
    if (c.eax != 0) goto loc_0029C0AF;  // 0029C08F jnz 0x0029C0AF
    Push(c, 0x22u);  // 0029C091 push 0x22
    Push(c, c.ebp);  // 0029C093 push ebp
    CallAt(c, 0x001EF5E0, 0x0029C099);  // 0029C094 call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 0029C099 add esp, 0x08
    if (c.eax != 0) goto loc_0029C0AF;  // 0029C09E jnz 0x0029C0AF
    Push(c, 0x3Bu);  // 0029C0A0 push 0x3B
    Push(c, c.ebp);  // 0029C0A2 push ebp
    CallAt(c, 0x001EF5E0, 0x0029C0A8);  // 0029C0A3 call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 0029C0A8 add esp, 0x08
    if (c.eax == 0) goto loc_0029C0C5;  // 0029C0AD jz 0x0029C0C5
loc_0029C0AF:
    Push(c, c.ebp);  // 0029C0AF push ebp
    Push(c, 0x837B20u);  // 0029C0B0 push 0x837B20
    CallAt(c, 0x002A93D0, 0x0029C0BA);  // 0029C0B5 call 0x002A93D0
    Push(c, c.eax);  // 0029C0BA push eax
    Push(c, 0x0u);  // 0029C0BB push 0x00
    CallAt(c, 0x002938F0, 0x0029C0C2);  // 0029C0BD call 0x002938F0
    c.esp = c.esp + 0x10u;  // 0029C0C2 add esp, 0x10
loc_0029C0C5:
    Push(c, c.ebp);  // 0029C0C5 push ebp
    CallAt(c, 0x00299710, 0x0029C0CB);  // 0029C0C6 call 0x00299710
    c.edi = c.eax;  // 0029C0CB mov edi, eax
    c.esp = c.esp + 0x4u;  // 0029C0CD add esp, 0x04
    if (c.edi == 0) {  // 0029C0D2 jnz 0x0029C10A
        if (c.ebx == 0) {  // 0029C0D6 jnz 0x0029C0DD
            c.edi = Pop(c);  // 0029C0D8 pop edi
            c.esi = Pop(c);  // 0029C0D9 pop esi
            c.ebp = Pop(c);  // 0029C0DA pop ebp
            c.ebx = Pop(c);  // 0029C0DB pop ebx
            return Ret(c);  // 0029C0DC ret
        }
        c.eax = R32(c.esp + 0x1Cu);  // 0029C0DD mov eax, [esp+0x1C]
        if (c.eax == 0) {  // 0029C0E3 jnz 0x0029C0F9
            Push(c, 0x80u);  // 0029C0E5 push 0x80
            Push(c, c.ebx);  // 0029C0EA push ebx
            Push(c, c.ebp);  // 0029C0EB push ebp
            CallAt(c, 0x0029C2D0, 0x0029C0F1);  // 0029C0EC call 0x0029C2D0
            c.esp = c.esp + 0xCu;  // 0029C0F1 add esp, 0x0C
            c.edi = Pop(c);  // 0029C0F4 pop edi
            c.esi = Pop(c);  // 0029C0F5 pop esi
            c.ebp = Pop(c);  // 0029C0F6 pop ebp
            c.ebx = Pop(c);  // 0029C0F7 pop ebx
            return Ret(c);  // 0029C0F8 ret
        }
        Push(c, 0x0u);  // 0029C0F9 push 0x00
        Push(c, c.ebx);  // 0029C0FB push ebx
        Push(c, c.ebp);  // 0029C0FC push ebp
        CallAt(c, 0x0029C2D0, 0x0029C102);  // 0029C0FD call 0x0029C2D0
        c.esp = c.esp + 0xCu;  // 0029C102 add esp, 0x0C
        c.edi = Pop(c);  // 0029C105 pop edi
        c.esi = Pop(c);  // 0029C106 pop esi
        c.ebp = Pop(c);  // 0029C107 pop ebp
        c.ebx = Pop(c);  // 0029C108 pop ebx
        return Ret(c);  // 0029C109 ret
    }
    if (c.ebx == 0) {  // 0029C10C jnz 0x0029C115
        c.ebx = R32(c.edi + 0x8u);  // 0029C10E mov ebx, [edi+0x08]
        W32(c.esp + 0x18u, c.ebx);  // 0029C111 mov [esp+0x18], ebx
    }
    c.edx = R32(c.edi + 0x4u);  // 0029C115 mov edx, [edi+0x04]
    c.esi = c.edx;  // 0029C118 mov esi, edx
    c.eax = c.ebx;  // 0029C11A mov eax, ebx
    c.esp = c.esp;  // 0029C11C lea esp, [esp]
loc_0029C120:
    SetLow8(c.ebx, uint32_t(R8(c.eax)));  // 0029C120 mov bl, byte ptr [eax]
    SetLow8(c.ecx, (c.ebx & 0xFF));  // 0029C122 mov cl, bl
    sa = (c.ebx & 0xFF); sb = uint32_t(R8(c.esi));
    if (sa != sb) goto loc_0029C144;  // 0029C126 jnz 0x0029C144
    if ((c.ecx & 0xFF) != 0) {  // 0029C12A jz 0x0029C140
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x1u)));  // 0029C12C mov bl, byte ptr [eax+0x01]
        SetLow8(c.ecx, (c.ebx & 0xFF));  // 0029C12F mov cl, bl
        sa = (c.ebx & 0xFF); sb = uint32_t(R8(c.esi + 0x1u));
        if (sa != sb) goto loc_0029C144;  // 0029C134 jnz 0x0029C144
        c.eax = c.eax + 0x2u;  // 0029C136 add eax, 0x02
        c.esi = c.esi + 0x2u;  // 0029C139 add esi, 0x02
        if ((c.ecx & 0xFF) != 0) goto loc_0029C120;  // 0029C13E jnz 0x0029C120
    }
    c.eax = 0u;  // 0029C140 xor eax, eax
    goto loc_0029C149;  // 0029C142 jmp 0x0029C149
loc_0029C144:
    c.eax = (sa < sb) ? 0xFFFFFFFFu : 1u;  // sbb eax, eax; sbb eax, 0xFFFFFFFF (the strcmp's -1 or 1)
loc_0029C149:
    c.esi = 0u;  // 0029C149 xor esi, esi
    if (c.eax != c.esi) goto loc_0029C16F;  // 0029C14D jnz 0x0029C16F
    if ((uint32_t(R8(c.edi + 0x10u)) & 0x20u) == 0) goto loc_0029C168;  // 0029C153 jz 0x0029C168
    c.eax = R32(c.edi + 0xCu);  // 0029C155 mov eax, [edi+0x0C]
    if (c.eax == c.esi) goto loc_0029C168;  // 0029C15A jz 0x0029C168
    Push(c, c.eax);  // 0029C15C push eax
    CallAt(c, 0x000428D0, 0x0029C162);  // 0029C15D call 0x000428D0
    c.esp = c.esp + 0x4u;  // 0029C162 add esp, 0x04
    W32(c.edi + 0xCu, c.esi);  // 0029C165 mov [edi+0x0C], esi
loc_0029C168:
    c.eax = c.edi;  // 0029C168 mov eax, edi
    c.edi = Pop(c);  // 0029C16A pop edi
    c.esi = Pop(c);  // 0029C16B pop esi
    c.ebp = Pop(c);  // 0029C16C pop ebp
    c.ebx = Pop(c);  // 0029C16D pop ebx
    return Ret(c);  // 0029C16E ret
loc_0029C16F:
    c.ebx = R32(0x9403ECu);  // 0029C16F mov ebx, [0x009403EC]
    c.eax = R32(c.edi + 0x10u);  // 0029C175 mov eax, [edi+0x10]
    c.ecx = R32(c.esp + 0x1Cu);  // 0029C178 mov ecx, [esp+0x1C]
    c.ebx = c.ebx | c.eax;  // 0029C17C or ebx, eax
    ua = c.ecx; ub = c.esi;
    W32(0x9403ECu, c.ebx);  // 0029C180 mov [0x009403EC], ebx
    if (ua != ub) goto loc_0029C244;  // 0029C186 jnz 0x0029C244
    if (((c.eax & 0xFF) & 0x40u) != 0) goto loc_0029C23D;  // 0029C18E jnz 0x0029C23D
    if (((c.eax & 0xFF) & 0x10u) != 0) goto loc_0029C23D;  // 0029C196 jnz 0x0029C23D
    if ((((c.eax >> 8) & 0xFF) & 0x2u) != 0) {  // 0029C19F jz 0x0029C1B0
        c.ecx = R32(0x940358u);  // 0029C1A1 mov ecx, [0x00940358]
        if (R32(c.ecx + 0x20u) == c.esi) goto loc_0029C23D;  // 0029C1AA jz 0x0029C23D
    }
    if (((c.eax & 0xFF) & 0x20u) == 0) goto loc_0029C257;  // 0029C1B2 jz 0x0029C257
    c.ebp = R32(c.edi + 0xCu);  // 0029C1B8 mov ebp, [edi+0x0C]
    ua = c.ebp; ub = c.esi;
    c.ebx = R32(c.esp + 0x18u);  // 0029C1BD mov ebx, [esp+0x18]
    c.eax = c.ebx;  // 0029C1C1 mov eax, ebx
    if (ua == ub) goto loc_0029C1FF;  // 0029C1C3 jz 0x0029C1FF
    c.esi = c.ebp;  // 0029C1C5 mov esi, ebp
loc_0029C1C7:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 0029C1C7 mov dl, byte ptr [eax]
    SetLow8(c.ecx, (c.edx & 0xFF));  // 0029C1C9 mov cl, dl
    sa = (c.edx & 0xFF); sb = uint32_t(R8(c.esi));
    if (sa != sb) goto loc_0029C1EB;  // 0029C1CD jnz 0x0029C1EB
    if ((c.ecx & 0xFF) != 0) {  // 0029C1D1 jz 0x0029C1E7
        SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 0029C1D3 mov dl, byte ptr [eax+0x01]
        SetLow8(c.ecx, (c.edx & 0xFF));  // 0029C1D6 mov cl, dl
        sa = (c.edx & 0xFF); sb = uint32_t(R8(c.esi + 0x1u));
        if (sa != sb) goto loc_0029C1EB;  // 0029C1DB jnz 0x0029C1EB
        c.eax = c.eax + 0x2u;  // 0029C1DD add eax, 0x02
        c.esi = c.esi + 0x2u;  // 0029C1E0 add esi, 0x02
        if ((c.ecx & 0xFF) != 0) goto loc_0029C1C7;  // 0029C1E5 jnz 0x0029C1C7
    }
    c.eax = 0u;  // 0029C1E7 xor eax, eax
    goto loc_0029C1F0;  // 0029C1E9 jmp 0x0029C1F0
loc_0029C1EB:
    c.eax = (sa < sb) ? 0xFFFFFFFFu : 1u;  // sbb eax, eax; sbb eax, 0xFFFFFFFF (the strcmp's -1 or 1)
loc_0029C1F0:
    if (c.eax == 0) goto loc_0029C23D;  // 0029C1F2 jz 0x0029C23D
    Push(c, c.ebp);  // 0029C1F4 push ebp
    CallAt(c, 0x000428D0, 0x0029C1FA);  // 0029C1F5 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 0029C1FA add esp, 0x04
    goto loc_0029C22E;  // 0029C1FD jmp 0x0029C22E
loc_0029C1FF:
    c.esi = c.edx;  // 0029C1FF mov esi, edx
loc_0029C201:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 0029C201 mov dl, byte ptr [eax]
    SetLow8(c.ecx, (c.edx & 0xFF));  // 0029C203 mov cl, dl
    sa = (c.edx & 0xFF); sb = uint32_t(R8(c.esi));
    if (sa != sb) goto loc_0029C225;  // 0029C207 jnz 0x0029C225
    if ((c.ecx & 0xFF) != 0) {  // 0029C20B jz 0x0029C221
        SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 0029C20D mov dl, byte ptr [eax+0x01]
        SetLow8(c.ecx, (c.edx & 0xFF));  // 0029C210 mov cl, dl
        sa = (c.edx & 0xFF); sb = uint32_t(R8(c.esi + 0x1u));
        if (sa != sb) goto loc_0029C225;  // 0029C215 jnz 0x0029C225
        c.eax = c.eax + 0x2u;  // 0029C217 add eax, 0x02
        c.esi = c.esi + 0x2u;  // 0029C21A add esi, 0x02
        if ((c.ecx & 0xFF) != 0) goto loc_0029C201;  // 0029C21F jnz 0x0029C201
    }
    c.eax = 0u;  // 0029C221 xor eax, eax
    goto loc_0029C22A;  // 0029C223 jmp 0x0029C22A
loc_0029C225:
    c.eax = (sa < sb) ? 0xFFFFFFFFu : 1u;  // sbb eax, eax; sbb eax, 0xFFFFFFFF (the strcmp's -1 or 1)
loc_0029C22A:
    if (c.eax == 0) goto loc_0029C23D;  // 0029C22C jz 0x0029C23D
loc_0029C22E:
    CallAt(c, 0x00299C80, 0x0029C233);  // 0029C22E call 0x00299C80
    W32(c.edi + 0xCu, c.eax);  // 0029C233 mov [edi+0x0C], eax
    W32(c.edi + 0x14u, 0x1u);  // 0029C236 mov dword ptr [edi+0x14], 0x01
loc_0029C23D:
    c.eax = c.edi;  // 0029C23D mov eax, edi
    c.edi = Pop(c);  // 0029C23F pop edi
    c.esi = Pop(c);  // 0029C240 pop esi
    c.ebp = Pop(c);  // 0029C241 pop ebp
    c.ebx = Pop(c);  // 0029C242 pop ebx
    return Ret(c);  // 0029C243 ret
loc_0029C244:
    c.eax = R32(c.edi + 0xCu);  // 0029C244 mov eax, [edi+0x0C]
    if (c.eax == c.esi) goto loc_0029C257;  // 0029C249 jz 0x0029C257
    Push(c, c.eax);  // 0029C24B push eax
    CallAt(c, 0x000428D0, 0x0029C251);  // 0029C24C call 0x000428D0
    c.esp = c.esp + 0x4u;  // 0029C251 add esp, 0x04
    W32(c.edi + 0xCu, c.esi);  // 0029C254 mov [edi+0x0C], esi
loc_0029C257:
    c.ebp = R32(c.edi + 0x4u);  // 0029C257 mov ebp, [edi+0x04]
    c.ebx = R32(c.esp + 0x18u);  // 0029C25A mov ebx, [esp+0x18]
    c.esi = c.ebp;  // 0029C25E mov esi, ebp
    c.eax = c.ebx;  // 0029C260 mov eax, ebx
loc_0029C262:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 0029C262 mov dl, byte ptr [eax]
    SetLow8(c.ecx, (c.edx & 0xFF));  // 0029C264 mov cl, dl
    sa = (c.edx & 0xFF); sb = uint32_t(R8(c.esi));
    if (sa != sb) goto loc_0029C286;  // 0029C268 jnz 0x0029C286
    if ((c.ecx & 0xFF) != 0) {  // 0029C26C jz 0x0029C282
        SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 0029C26E mov dl, byte ptr [eax+0x01]
        SetLow8(c.ecx, (c.edx & 0xFF));  // 0029C271 mov cl, dl
        sa = (c.edx & 0xFF); sb = uint32_t(R8(c.esi + 0x1u));
        if (sa != sb) goto loc_0029C286;  // 0029C276 jnz 0x0029C286
        c.eax = c.eax + 0x2u;  // 0029C278 add eax, 0x02
        c.esi = c.esi + 0x2u;  // 0029C27B add esi, 0x02
        if ((c.ecx & 0xFF) != 0) goto loc_0029C262;  // 0029C280 jnz 0x0029C262
    }
    c.eax = 0u;  // 0029C282 xor eax, eax
    goto loc_0029C28B;  // 0029C284 jmp 0x0029C28B
loc_0029C286:
    c.eax = (sa < sb) ? 0xFFFFFFFFu : 1u;  // sbb eax, eax; sbb eax, 0xFFFFFFFF (the strcmp's -1 or 1)
loc_0029C28B:
    if (c.eax == 0) goto loc_0029C23D;  // 0029C28D jz 0x0029C23D
    c.ecx = R32(c.edi + 0x18u);  // 0029C28F mov ecx, [edi+0x18]
    c.ecx = c.ecx + 1u;  // 0029C292 inc ecx
    Push(c, c.ebp);  // 0029C293 push ebp
    W32(c.edi + 0x14u, 0x1u);  // 0029C294 mov dword ptr [edi+0x14], 0x01
    W32(c.edi + 0x18u, c.ecx);  // 0029C29B mov [edi+0x18], ecx
    CallAt(c, 0x000428D0, 0x0029C2A3);  // 0029C29E call 0x000428D0
    CallAt(c, 0x00299C80, 0x0029C2A8);  // 0029C2A3 call 0x00299C80
    Push(c, c.eax);  // 0029C2A8 push eax
    W32(c.edi + 0x4u, c.eax);  // 0029C2A9 mov [edi+0x04], eax
    CallAt(c, 0x001EF056, 0x0029C2B1);  // 0029C2AC call 0x001EF056
    FstpF_a3r10(c, c.edi + 0x1Cu);  // 0029C2B1 fstp [edi+0x1C]
    c.eax = R32(c.edi + 0x4u);  // 0029C2B4 mov eax, [edi+0x04]
    Push(c, c.eax);  // 0029C2B7 push eax
    CallAt(c, 0x001EEB81, 0x0029C2BD);  // 0029C2B8 call 0x001EEB81
    c.esp = c.esp + 0xCu;  // 0029C2BD add esp, 0x0C
    W32(c.edi + 0x20u, c.eax);  // 0029C2C0 mov [edi+0x20], eax
    c.eax = c.edi;  // 0029C2C3 mov eax, edi
    c.edi = Pop(c);  // 0029C2C5 pop edi
    c.esi = Pop(c);  // 0029C2C6 pop esi
    c.ebp = Pop(c);  // 0029C2C7 pop ebp
    c.ebx = Pop(c);  // 0029C2C8 pop ebx
    return Ret(c);  // 0029C2C9 ret
}

// FX_AnglesToMatrix (0029FF50): builds a matrix from angles for effects
void FX_AnglesToMatrix(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0029FF50 push ebp
    c.ebp = c.esp;  // 0029FF51 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0029FF53 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xA8u;  // 0029FF56 sub esp, 0xA8
    Push(c, c.esi);  // 0029FF5C push esi
    c.esi = c.ecx;  // 0029FF5D mov esi, ecx
    Push(c, c.edi);  // 0029FF5F push edi
    c.edi = c.eax;  // 0029FF60 mov edi, eax
    c.eax = R32(c.esi);  // 0029FF62 mov eax, [esi]
    W32(c.esp + 0x14u, c.eax);  // 0029FF64 mov [esp+0x14], eax
    x87_push(c, double(F(c.esp + 0x14u)));  // 0029FF68 fld [esp+0x14]
    CallAt(c, 0x0033AE60, 0x0029FF71);  // 0029FF6C call 0x0033AE60
    FstpF_a3r10(c, c.esp + 0x14u);  // 0029FF71 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 0029FF75 fld [esp+0x14]
    c.ecx = R32(c.esi);  // 0029FF79 mov ecx, [esi]
    FstpF_a3r10(c, c.esp + 0x34u);  // 0029FF7B fstp [esp+0x34]
    W32(c.esp + 0x14u, c.ecx);  // 0029FF7F mov [esp+0x14], ecx
    x87_push(c, double(F(c.esp + 0x14u)));  // 0029FF83 fld [esp+0x14]
    CallAt(c, 0x0033ADB0, 0x0029FF8C);  // 0029FF87 call 0x0033ADB0
    FstpF_a3r10(c, c.esp + 0x14u);  // 0029FF8C fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 0029FF90 fld [esp+0x14]
    c.edx = R32(c.esi + 0x4u);  // 0029FF94 mov edx, [esi+0x04]
    FstpF_a3r10(c, c.esp + 0x3Cu);  // 0029FF97 fstp [esp+0x3C]
    W32(c.esp + 0x14u, c.edx);  // 0029FF9B mov [esp+0x14], edx
    x87_push(c, double(F(c.esp + 0x14u)));  // 0029FF9F fld [esp+0x14]
    CallAt(c, 0x0033AE60, 0x0029FFA8);  // 0029FFA3 call 0x0033AE60
    FstpF_a3r10(c, c.esp + 0x14u);  // 0029FFA8 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 0029FFAC fld [esp+0x14]
    c.eax = R32(c.esi + 0x4u);  // 0029FFB0 mov eax, [esi+0x04]
    FstpF_a3r10(c, c.esp + 0x14u);  // 0029FFB3 fstp [esp+0x14]
    W32(c.esp + 0x1Cu, c.eax);  // 0029FFB7 mov [esp+0x1C], eax
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 0029FFBB fld [esp+0x1C]
    CallAt(c, 0x0033ADB0, 0x0029FFC4);  // 0029FFBF call 0x0033ADB0
    FstpF_a3r10(c, c.esp + 0x1Cu);  // 0029FFC4 fstp [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 0029FFC8 fld [esp+0x1C]
    c.ecx = R32(c.esi + 0x8u);  // 0029FFCC mov ecx, [esi+0x08]
    FstpF_a3r10(c, c.esp + 0x1Cu);  // 0029FFCF fstp [esp+0x1C]
    W32(c.esp + 0x18u, c.ecx);  // 0029FFD3 mov [esp+0x18], ecx
    x87_push(c, double(F(c.esp + 0x18u)));  // 0029FFD7 fld [esp+0x18]
    CallAt(c, 0x0033AE60, 0x0029FFE0);  // 0029FFDB call 0x0033AE60
    FstpF_a3r10(c, c.esp + 0x18u);  // 0029FFE0 fstp [esp+0x18]
    x87_push(c, double(F(c.esp + 0x18u)));  // 0029FFE4 fld [esp+0x18]
    c.edx = R32(c.esi + 0x8u);  // 0029FFE8 mov edx, [esi+0x08]
    FstpF_a3r10(c, c.esp + 0x38u);  // 0029FFEB fstp [esp+0x38]
    W32(c.esp + 0x18u, c.edx);  // 0029FFEF mov [esp+0x18], edx
    x87_push(c, double(F(c.esp + 0x18u)));  // 0029FFF3 fld [esp+0x18]
    CallAt(c, 0x0033ADB0, 0x0029FFFC);  // 0029FFF7 call 0x0033ADB0
    FstpF_a3r10(c, c.esp + 0x18u);  // 0029FFFC fstp [esp+0x18]
    ua = c.edi;
    x87_push(c, double(F(c.esp + 0x18u)));  // 002A0002 fld [esp+0x18]
    FstpF_a3r10(c, c.esp + 0x18u);  // 002A0006 fstp [esp+0x18]
    if (ua != 0) {  // 002A000A jz 0x002A0010
        c.eax = c.edi;  // 002A000C mov eax, edi
        goto loc_002A003A;  // 002A000E jmp 0x002A003A
    }
    c.eax = R32(0x82E290u);  // 002A0010 mov eax, [0x0082E290]
    c.ecx = R32(0x82E294u);  // 002A0015 mov ecx, [0x0082E294]
    c.edx = R32(0x82E298u);  // 002A001B mov edx, [0x0082E298]
    W32(c.esp + 0x60u, c.eax);  // 002A0021 mov [esp+0x60], eax
    c.eax = R32(0x82E29Cu);  // 002A0025 mov eax, [0x0082E29C]
    return Jump(c, 0x002A002A);  // 002A0025 runs on into 002A002A
loc_002A003A:
    LoadSS(c, 5, R32(c.esp + 0x3Cu));  // 002A003A movss xmm5, dword ptr [esp+0x3C]
    LoadSS(c, 2, R32(c.esp + 0x38u));  // 002A0040 movss xmm2, dword ptr [esp+0x38]
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 002A0046 movss xmm0, dword ptr [esp+0x1C]
    LoadSS(c, 6, R32(c.esp + 0x34u));  // 002A004C movss xmm6, dword ptr [esp+0x34]
    LoadSS(c, 4, R32(c.esp + 0x14u));  // 002A0052 movss xmm4, dword ptr [esp+0x14]
    LoadSS(c, 3, R32(c.esp + 0x18u));  // 002A0058 movss xmm3, dword ptr [esp+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[5].f[0];  // 002A005E mulss xmm0, xmm5
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 002A0062 movss [esp+0x3C], xmm0
    c.xmm[0] = c.xmm[2];  // 002A0068 movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 002A006B mulss xmm0, xmm4
    c.xmm[1] = c.xmm[0];  // 002A006F movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[5].f[0];  // 002A0072 mulss xmm1, xmm5
    c.xmm[7] = c.xmm[3];  // 002A0076 movaps xmm7, xmm3
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[6].f[0];  // 002A0079 mulss xmm7, xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[7].f[0];  // 002A007D subss xmm1, xmm7
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 002A0081 movss [esp+0x34], xmm1
    c.xmm[1] = c.xmm[3];  // 002A0087 movaps xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[4].f[0];  // 002A008A mulss xmm1, xmm4
    c.xmm[4] = c.xmm[1];  // 002A008E movaps xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[5].f[0];  // 002A0091 mulss xmm4, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[6].f[0];  // 002A0095 mulss xmm0, xmm6
    c.xmm[7] = c.xmm[2];  // 002A0099 movaps xmm7, xmm2
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[6].f[0];  // 002A009C mulss xmm7, xmm6
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[7].f[0];  // 002A00A0 addss xmm4, xmm7
    LoadSS(c, 7, R32(c.esp + 0x1Cu));  // 002A00A4 movss xmm7, dword ptr [esp+0x1C]
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[6].f[0];  // 002A00AA mulss xmm7, xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[6].f[0];  // 002A00AE mulss xmm1, xmm6
    c.xmm[6] = c.xmm[2];  // 002A00B2 movaps xmm6, xmm2
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[5].f[0];  // 002A00B5 mulss xmm6, xmm5
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[6].f[0];  // 002A00B9 subss xmm1, xmm6
    LoadSS(c, 6, R32(c.esp + 0x1Cu));  // 002A00BD movss xmm6, dword ptr [esp+0x1C]
    W32(c.esp + 0x38u, c.xmm[7].u[0]);  // 002A00C3 movss [esp+0x38], xmm7
    c.xmm[7] = c.xmm[3];  // 002A00C9 movaps xmm7, xmm3
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[6].f[0];  // 002A00CC mulss xmm3, xmm6
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[6].f[0];  // 002A00D0 mulss xmm2, xmm6
    LoadSS(c, 6, R32(c.esp + 0x3Cu));  // 002A00D4 movss xmm6, dword ptr [esp+0x3C]
    W32(c.esp + 0x28u, c.xmm[6].u[0]);  // 002A00DA movss [esp+0x28], xmm6
    LoadSS(c, 6, R32(c.esp + 0x34u));  // 002A00E0 movss xmm6, dword ptr [esp+0x34]
    W32(c.esp + 0x2Cu, c.xmm[4].u[0]);  // 002A00E6 movss [esp+0x2C], xmm4
    W32(c.esp + 0x20u, c.xmm[4].u[0]);  // 002A00EC movss [esp+0x20], xmm4
    W32(c.esp + 0x24u, c.xmm[6].u[0]);  // 002A00F2 movss [esp+0x24], xmm6
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 002A00F8 movaps xmm4, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[4]; }  // 002A00FD movaps [esp+0x50], xmm4
    LoadSS(c, 4, R32(c.esp + 0x38u));  // 002A0102 movss xmm4, dword ptr [esp+0x38]
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[5].f[0];  // 002A0108 mulss xmm7, xmm5
    c.xmm[5] = X86Xmm{};  // 002A010C xorps xmm5, xmm5
    c.xmm[5].f[0] = c.xmm[5].f[0] - F(c.esp + 0x14u);  // 002A010F subss xmm5, [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[7].f[0];  // 002A0115 addss xmm0, xmm7
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 002A0119 movss [esp+0x2C], xmm1
    W32(c.esp + 0x28u, c.xmm[4].u[0]);  // 002A011F movss [esp+0x28], xmm4
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002A0125 movss [esp+0x24], xmm0
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 002A012B movss [esp+0x20], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002A0131 movaps xmm0, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002A0136 movaps [esp+0x40], xmm0
    W32(c.esp + 0x2Cu, c.xmm[3].u[0]);  // 002A013B movss [esp+0x2C], xmm3
    W32(c.esp + 0x28u, c.xmm[5].u[0]);  // 002A0141 movss [esp+0x28], xmm5
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 002A0147 movss [esp+0x24], xmm2
    W32(c.esp + 0x20u, c.xmm[3].u[0]);  // 002A014D movss [esp+0x20], xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002A0153 movaps xmm0, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002A0158 movaps [esp+0x20], xmm0
    c.ecx = R32(c.esp + 0x20u);  // 002A015D mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 002A0161 mov edx, [esp+0x24]
    W32(c.esp + 0x70u, c.ecx);  // 002A0165 mov [esp+0x70], ecx
    c.ecx = R32(c.esp + 0x28u);  // 002A0169 mov ecx, [esp+0x28]
    W32(c.esp + 0x74u, c.edx);  // 002A016D mov [esp+0x74], edx
    c.edx = R32(c.esp + 0x2Cu);  // 002A0171 mov edx, [esp+0x2C]
    W32(c.esp + 0x78u, c.ecx);  // 002A0175 mov [esp+0x78], ecx
    c.ecx = R32(c.esp + 0x40u);  // 002A0179 mov ecx, [esp+0x40]
    W32(c.esp + 0x7Cu, c.edx);  // 002A017D mov [esp+0x7C], edx
    c.edx = R32(c.esp + 0x44u);  // 002A0181 mov edx, [esp+0x44]
    W32(c.esp + 0x80u, c.ecx);  // 002A0185 mov [esp+0x80], ecx
    c.ecx = R32(c.esp + 0x48u);  // 002A018C mov ecx, [esp+0x48]
    W32(c.esp + 0x84u, c.edx);  // 002A0190 mov [esp+0x84], edx
    c.edx = R32(c.esp + 0x4Cu);  // 002A0197 mov edx, [esp+0x4C]
    W32(c.esp + 0x88u, c.ecx);  // 002A019B mov [esp+0x88], ecx
    c.ecx = R32(c.esp + 0x50u);  // 002A01A2 mov ecx, [esp+0x50]
    W32(c.esp + 0x8Cu, c.edx);  // 002A01A6 mov [esp+0x8C], edx
    c.edx = R32(c.esp + 0x54u);  // 002A01AD mov edx, [esp+0x54]
    W32(c.esp + 0x90u, c.ecx);  // 002A01B1 mov [esp+0x90], ecx
    c.ecx = R32(c.esp + 0x58u);  // 002A01B8 mov ecx, [esp+0x58]
    W32(c.esp + 0x94u, c.edx);  // 002A01BC mov [esp+0x94], edx
    c.edx = R32(c.esp + 0x5Cu);  // 002A01C3 mov edx, [esp+0x5C]
    c.edi = R32(c.ebp + 0x8u);  // 002A01C7 mov edi, [ebp+0x08]
    W32(c.esp + 0x98u, c.ecx);  // 002A01CA mov [esp+0x98], ecx
    c.ecx = R32(c.eax);  // 002A01D1 mov ecx, [eax]
    W32(c.esp + 0x9Cu, c.edx);  // 002A01D3 mov [esp+0x9C], edx
    c.edx = R32(c.eax + 0x4u);  // 002A01DA mov edx, [eax+0x04]
    W32(c.esp + 0xA0u, c.ecx);  // 002A01DD mov [esp+0xA0], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002A01E4 mov ecx, [eax+0x08]
    W32(c.esp + 0xA4u, c.edx);  // 002A01E7 mov [esp+0xA4], edx
    c.edx = R32(c.eax + 0xCu);  // 002A01EE mov edx, [eax+0x0C]
    W32(c.esp + 0xA8u, c.ecx);  // 002A01F1 mov [esp+0xA8], ecx
    c.ecx = 0x10u;  // 002A01F8 mov ecx, 0x10
    c.esi = c.esp + 0x70u;  // 002A01FD lea esi, [esp+0x70]
    W32(c.esp + 0xACu, c.edx);  // 002A0201 mov [esp+0xAC], edx
    x86_rep_movs(c, kernel::g_base, 4);  // 002A0208 rep movsd
    c.edi = Pop(c);  // 002A020A pop edi
    c.esi = Pop(c);  // 002A020B pop esi
    c.esp = c.ebp;  // 002A020C mov esp, ebp
    c.ebp = Pop(c);  // 002A020E pop ebp
    return Ret(c);  // 002A020F ret
}

// FS_ReadFile (002A1FD0): reads a whole file into memory
void FS_ReadFile(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x108u;  // 002A1FD0 sub esp, 0x108
    Push(c, c.ebx);  // 002A1FD6 push ebx
    Push(c, c.esi);  // 002A1FD7 push esi
    Push(c, c.edi);  // 002A1FD8 push edi
    c.edi = R32(c.esp + 0x118u);  // 002A1FD9 mov edi, [esp+0x118]
    if (c.edi != 0) {  // 002A1FE2 jz 0x002A1FE9
        if (uint32_t(R8(c.edi)) != 0x0u) goto loc_002A1FF8;  // 002A1FE7 jnz 0x002A1FF8
    }
    Push(c, 0x837F74u);  // 002A1FE9 push 0x837F74
    Push(c, 0x0u);  // 002A1FEE push 0x00
    CallAt(c, 0x002938F0, 0x002A1FF5);  // 002A1FF0 call 0x002938F0
    c.esp = c.esp + 0x8u;  // 002A1FF5 add esp, 0x08
loc_002A1FF8:
    Push(c, 0x833CB4u);  // 002A1FF8 push 0x833CB4
    Push(c, c.edi);  // 002A1FFD push edi
    CallAt(c, 0x001EFB10, 0x002A2003);  // 002A1FFE call 0x001EFB10
    c.esp = c.esp + 0x8u;  // 002A2003 add esp, 0x08
    ua = c.eax;
    c.esi = 0x1u;  // 002A2008 mov esi, 0x01
    if (ua == 0) goto loc_002A20F9;  // 002A200D jz 0x002A20F9
    c.eax = R32(0x940A00u);  // 002A2013 mov eax, [0x00940A00]
    ua = c.eax;
    c.ebx = c.esi;  // 002A201A mov ebx, esi
    if (ua == 0) goto loc_002A20FD;  // 002A201C jz 0x002A20FD
    if (R32(c.eax + 0x20u) != 0x2u) goto loc_002A20FD;  // 002A2026 jnz 0x002A20FD
    c.eax = R32(0x93FCD4u);  // 002A202C mov eax, [0x0093FCD4]
    Push(c, c.eax);  // 002A2031 push eax
    c.ecx = c.esp + 0x10u;  // 002A2032 lea ecx, [esp+0x10]
    Push(c, 0x4u);  // 002A2036 push 0x04
    Push(c, c.ecx);  // 002A2038 push ecx
    CallAt(c, 0x00297AF0, 0x002A203E);  // 002A2039 call 0x00297AF0
    c.esp = c.esp + 0xCu;  // 002A203E add esp, 0x0C
    if (c.eax == 0x4u) goto loc_002A2064;  // 002A2044 jz 0x002A2064
    c.eax = R32(c.esp + 0x11Cu);  // 002A2046 mov eax, [esp+0x11C]
    if (c.eax == 0) goto loc_002A2057;  // 002A204F jz 0x002A2057
loc_002A2051:
    W32(c.eax, 0x0u);  // 002A2051 mov dword ptr [eax], 0x00
loc_002A2057:
    c.edi = Pop(c);  // 002A2057 pop edi
    c.esi = Pop(c);  // 002A2058 pop esi
    c.eax = c.eax | 0xFFFFFFFFu;  // 002A2059 or eax, 0xFFFFFFFF
    c.ebx = Pop(c);  // 002A205C pop ebx
    c.esp = c.esp + 0x108u;  // 002A205D add esp, 0x108
    return Ret(c);  // 002A2063 ret
loc_002A2064:
    c.eax = R32(c.esp + 0xCu);  // 002A2064 mov eax, [esp+0x0C]
    if (c.eax == 0) {  // 002A206A jnz 0x002A2083
        c.eax = R32(c.esp + 0x11Cu);  // 002A206C mov eax, [esp+0x11C]
        if (c.eax != 0) goto loc_002A2051;  // 002A2075 jnz 0x002A2051
        c.edi = Pop(c);  // 002A2077 pop edi
        c.eax = c.esi;  // 002A2078 mov eax, esi
        c.esi = Pop(c);  // 002A207A pop esi
        c.ebx = Pop(c);  // 002A207B pop ebx
        c.esp = c.esp + 0x108u;  // 002A207C add esp, 0x108
        return Ret(c);  // 002A2082 ret
    }
    c.edi = R32(c.esp + 0x11Cu);  // 002A2083 mov edi, [esp+0x11C]
    if (c.edi == 0) goto loc_002A227D;  // 002A208C jz 0x002A227D
    Push(c, 0x6BEu);  // 002A2092 push 0x6BE
    Push(c, 0x837F54u);  // 002A2097 push 0x837F54
    c.eax = c.eax + 1u;  // 002A209C inc eax
    Push(c, 0x837F50u);  // 002A209D push 0x837F50
    Push(c, c.eax);  // 002A20A2 push eax
    CallAt(c, 0x00042C20, 0x002A20A8);  // 002A20A3 call 0x00042C20
    c.esi = c.eax;  // 002A20A8 mov esi, eax
    c.eax = R32(c.esp + 0x1Cu);  // 002A20AA mov eax, [esp+0x1C]
    W32(c.edi, c.esi);  // 002A20AE mov [edi], esi
    c.edx = R32(0x93FCD4u);  // 002A20B0 mov edx, [0x0093FCD4]
    Push(c, c.edx);  // 002A20B6 push edx
    Push(c, c.eax);  // 002A20B7 push eax
    Push(c, c.esi);  // 002A20B8 push esi
    CallAt(c, 0x00297AF0, 0x002A20BE);  // 002A20B9 call 0x00297AF0
    c.ecx = R32(c.esp + 0x28u);  // 002A20BE mov ecx, [esp+0x28]
    c.esp = c.esp + 0x1Cu;  // 002A20C2 add esp, 0x1C
    if (c.eax != c.ecx) {  // 002A20C7 jz 0x002A20D8
        Push(c, 0x837F34u);  // 002A20C9 push 0x837F34
        Push(c, 0x0u);  // 002A20CE push 0x00
        CallAt(c, 0x002938F0, 0x002A20D5);  // 002A20D0 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002A20D5 add esp, 0x08
    }
    c.eax = R32(0x940A0Cu);  // 002A20D8 mov eax, [0x00940A0C]
    c.ecx = R32(c.esp + 0xCu);  // 002A20DD mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 002A20E1 pop edi
    c.eax = c.eax + 1u;  // 002A20E2 inc eax
    W8(c.ecx + c.esi * 1, uint8_t(0x0u));  // 002A20E3 mov byte ptr [ecx+esi*1], 0x00
    c.esi = Pop(c);  // 002A20E7 pop esi
    W32(0x940A0Cu, c.eax);  // 002A20E8 mov [0x00940A0C], eax
    c.eax = R32(c.esp + 0x4u);  // 002A20ED mov eax, [esp+0x04]
    c.ebx = Pop(c);  // 002A20F1 pop ebx
    c.esp = c.esp + 0x108u;  // 002A20F2 add esp, 0x108
    return Ret(c);  // 002A20F8 ret
loc_002A20F9:
    c.ebx = 0u;  // 002A20F9 xor ebx, ebx
    goto loc_002A2114;  // 002A20FB jmp 0x002A2114
loc_002A20FD:
    Push(c, c.edi);  // 002A20FD push edi
    c.edx = c.esp + 0x18u;  // 002A20FE lea edx, [esp+0x18]
    Push(c, 0x837F28u);  // 002A2102 push 0x837F28
    Push(c, c.edx);  // 002A2107 push edx
    CallAt(c, 0x001EE901, 0x002A210D);  // 002A2108 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 002A210D add esp, 0x0C
    c.edi = c.esp + 0x14u;  // 002A2110 lea edi, [esp+0x14]
loc_002A2114:
    Push(c, 0x0u);  // 002A2114 push 0x00
    Push(c, 0x0u);  // 002A2116 push 0x00
    c.eax = c.esp + 0x18u;  // 002A2118 lea eax, [esp+0x18]
    Push(c, c.eax);  // 002A211C push eax
    Push(c, c.edi);  // 002A211D push edi
    W32(0x940280u, c.esi);  // 002A211E mov [0x00940280], esi
    CallAt(c, 0x0029CDE0, 0x002A2129);  // 002A2124 call 0x0029CDE0
    c.edi = R32(c.esp + 0x20u);  // 002A2129 mov edi, [esp+0x20]
    c.esp = c.esp + 0x10u;  // 002A212D add esp, 0x10
    ua = c.edi;
    W32(c.esp + 0xCu, c.eax);  // 002A2132 mov [esp+0x0C], eax
    if (ua != 0) goto loc_002A2199;  // 002A2136 jnz 0x002A2199
    c.eax = R32(c.esp + 0x11Cu);  // 002A2138 mov eax, [esp+0x11C]
    if (c.eax != 0) {  // 002A2141 jz 0x002A2145
        W32(c.eax, c.edi);  // 002A2143 mov [eax], edi
    }
    if (c.ebx == 0) goto loc_002A218C;  // 002A2147 jz 0x002A218C
    c.eax = R32(0x940A00u);  // 002A2149 mov eax, [0x00940A00]
    if (c.eax == 0) goto loc_002A218C;  // 002A2150 jz 0x002A218C
    if (R32(c.eax + 0x20u) != c.esi) goto loc_002A218C;  // 002A2155 jnz 0x002A218C
    c.ecx = R32(0x93FCD4u);  // 002A2157 mov ecx, [0x0093FCD4]
    Push(c, c.ecx);  // 002A215D push ecx
    c.edx = c.esp + 0x10u;  // 002A215E lea edx, [esp+0x10]
    Push(c, 0x4u);  // 002A2162 push 0x04
    Push(c, c.edx);  // 002A2164 push edx
    W32(c.esp + 0x18u, 0x0u);  // 002A2165 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x00297A60, 0x002A2172);  // 002A216D call 0x00297A60
    c.eax = R32(0x93FCD4u);  // 002A2172 mov eax, [0x0093FCD4]
    c.eax = c.eax + c.eax * 8;  // 002A2177 lea eax, [eax+eax*8]
    c.eax = c.eax << 5u;  // 002A217A shl eax, 0x05
    c.ecx = R32(c.eax + 0x9477A0u);  // 002A217D mov ecx, [eax+0x9477A0]
    Push(c, c.ecx);  // 002A2183 push ecx
    CallAt(c, 0x001EFEFE, 0x002A2189);  // 002A2184 call 0x001EFEFE
    c.esp = c.esp + 0x10u;  // 002A2189 add esp, 0x10
loc_002A218C:
    c.edi = Pop(c);  // 002A218C pop edi
    c.esi = Pop(c);  // 002A218D pop esi
    c.eax = c.eax | 0xFFFFFFFFu;  // 002A218E or eax, 0xFFFFFFFF
    c.ebx = Pop(c);  // 002A2191 pop ebx
    c.esp = c.esp + 0x108u;  // 002A2192 add esp, 0x108
    return Ret(c);  // 002A2198 ret
loc_002A2199:
    Push(c, c.ebp);  // 002A2199 push ebp
    c.ebp = R32(c.esp + 0x120u);  // 002A219A mov ebp, [esp+0x120]
    if (c.ebp != 0) goto loc_002A21EF;  // 002A21A3 jnz 0x002A21EF
    if (c.ebx == 0) goto loc_002A21D7;  // 002A21A7 jz 0x002A21D7
    c.eax = R32(0x940A00u);  // 002A21A9 mov eax, [0x00940A00]
    if (c.eax == 0) goto loc_002A21D7;  // 002A21B0 jz 0x002A21D7
    if (R32(c.eax + 0x20u) != c.esi) goto loc_002A21D7;  // 002A21B5 jnz 0x002A21D7
    c.edx = R32(0x93FCD4u);  // 002A21B7 mov edx, [0x0093FCD4]
    Push(c, c.edx);  // 002A21BD push edx
    c.eax = c.esp + 0x14u;  // 002A21BE lea eax, [esp+0x14]
    Push(c, 0x4u);  // 002A21C2 push 0x04
    Push(c, c.eax);  // 002A21C4 push eax
    CallAt(c, 0x00297A60, 0x002A21CA);  // 002A21C5 call 0x00297A60
    c.eax = R32(0x93FCD4u);  // 002A21CA mov eax, [0x0093FCD4]
    c.esp = c.esp + 0xCu;  // 002A21CF add esp, 0x0C
    CallAt(c, 0x00295BF0, 0x002A21D7);  // 002A21D2 call 0x00295BF0
loc_002A21D7:
    Push(c, c.edi);  // 002A21D7 push edi
    CallAt(c, 0x00297D70, 0x002A21DD);  // 002A21D8 call 0x00297D70
    c.eax = R32(c.esp + 0x14u);  // 002A21DD mov eax, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 002A21E1 add esp, 0x04
    c.ebp = Pop(c);  // 002A21E4 pop ebp
    c.edi = Pop(c);  // 002A21E5 pop edi
    c.esi = Pop(c);  // 002A21E6 pop esi
    c.ebx = Pop(c);  // 002A21E7 pop ebx
    c.esp = c.esp + 0x108u;  // 002A21E8 add esp, 0x108
    return Ret(c);  // 002A21EE ret
loc_002A21EF:
    c.esi = R32(0x940A0Cu);  // 002A21EF mov esi, [0x00940A0C]
    Push(c, 0x6FBu);  // 002A21F5 push 0x6FB
    Push(c, 0x837F54u);  // 002A21FA push 0x837F54
    c.esi = c.esi + 1u;  // 002A21FF inc esi
    c.eax = c.eax + 1u;  // 002A2200 inc eax
    Push(c, 0x837F50u);  // 002A2201 push 0x837F50
    Push(c, c.eax);  // 002A2206 push eax
    W32(0x940A0Cu, c.esi);  // 002A2207 mov [0x00940A0C], esi
    CallAt(c, 0x00042C20, 0x002A2212);  // 002A220D call 0x00042C20
    c.ecx = R32(c.esp + 0x20u);  // 002A2212 mov ecx, [esp+0x20]
    Push(c, c.edi);  // 002A2216 push edi
    c.esi = c.eax;  // 002A2217 mov esi, eax
    Push(c, c.ecx);  // 002A2219 push ecx
    Push(c, c.esi);  // 002A221A push esi
    W32(c.ebp, c.esi);  // 002A221B mov [ebp], esi
    CallAt(c, 0x00297AF0, 0x002A2223);  // 002A221E call 0x00297AF0
    c.edx = R32(c.esp + 0x2Cu);  // 002A2223 mov edx, [esp+0x2C]
    Push(c, c.edi);  // 002A2227 push edi
    W8(c.edx + c.esi * 1, uint8_t(0x0u));  // 002A2228 mov byte ptr [edx+esi*1], 0x00
    CallAt(c, 0x00297D70, 0x002A2231);  // 002A222C call 0x00297D70
    c.esp = c.esp + 0x20u;  // 002A2231 add esp, 0x20
    if (c.ebx == 0) goto loc_002A2278;  // 002A2236 jz 0x002A2278
    c.eax = R32(0x940A00u);  // 002A2238 mov eax, [0x00940A00]
    if (c.eax == 0) goto loc_002A2278;  // 002A223F jz 0x002A2278
    if (R32(c.eax + 0x20u) != 0x1u) goto loc_002A2278;  // 002A2245 jnz 0x002A2278
    c.eax = R32(0x93FCD4u);  // 002A2247 mov eax, [0x0093FCD4]
    Push(c, c.eax);  // 002A224C push eax
    c.ecx = c.esp + 0x14u;  // 002A224D lea ecx, [esp+0x14]
    Push(c, 0x4u);  // 002A2251 push 0x04
    Push(c, c.ecx);  // 002A2253 push ecx
    CallAt(c, 0x00297A60, 0x002A2259);  // 002A2254 call 0x00297A60
    c.edx = R32(0x93FCD4u);  // 002A2259 mov edx, [0x0093FCD4]
    c.eax = R32(c.esp + 0x1Cu);  // 002A225F mov eax, [esp+0x1C]
    Push(c, c.edx);  // 002A2263 push edx
    Push(c, c.eax);  // 002A2264 push eax
    Push(c, c.esi);  // 002A2265 push esi
    CallAt(c, 0x00297A60, 0x002A226B);  // 002A2266 call 0x00297A60
    c.eax = R32(0x93FCD4u);  // 002A226B mov eax, [0x0093FCD4]
    c.esp = c.esp + 0x18u;  // 002A2270 add esp, 0x18
    CallAt(c, 0x00295BF0, 0x002A2278);  // 002A2273 call 0x00295BF0
loc_002A2278:
    c.eax = R32(c.esp + 0x10u);  // 002A2278 mov eax, [esp+0x10]
    c.ebp = Pop(c);  // 002A227C pop ebp
loc_002A227D:
    c.edi = Pop(c);  // 002A227D pop edi
    c.esi = Pop(c);  // 002A227E pop esi
    c.ebx = Pop(c);  // 002A227F pop ebx
    c.esp = c.esp + 0x108u;  // 002A2280 add esp, 0x108
    return Ret(c);  // 002A2286 ret
}

// SV_Shutdown (002A6E00): shuts the server down
void SV_Shutdown(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x95F5E0u);  // 002A6E00 mov eax, [0x0095F5E0]
    Push(c, c.esi);  // 002A6E05 push esi
    c.esi = 0u;  // 002A6E06 xor esi, esi
    if (c.eax != c.esi) {  // 002A6E0A jz 0x002A6E15
        Push(c, c.eax);  // 002A6E0C push eax
        CallAt(c, 0x000428D0, 0x002A6E12);  // 002A6E0D call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002A6E12 add esp, 0x04
    }
    c.eax = R32(0x95F4E0u);  // 002A6E15 mov eax, [0x0095F4E0]
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 002A6E1C push edi
    W32(0x95F5E0u, c.esi);  // 002A6E1D mov [0x0095F5E0], esi
    c.edi = c.eax;  // 002A6E23 mov edi, eax
    if (ua != ub) {  // 002A6E25 jz 0x002A6E35
        CallAt(c, 0x002C1FF0, 0x002A6E2C);  // 002A6E27 call 0x002C1FF0
        Push(c, c.edi);  // 002A6E2C push edi
        CallAt(c, 0x000428D0, 0x002A6E32);  // 002A6E2D call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002A6E32 add esp, 0x04
    }
    c.ecx = R32(0x95F564u);  // 002A6E35 mov ecx, [0x0095F564]
    ua = c.ecx; ub = c.esi;
    W32(0x95F4E0u, c.esi);  // 002A6E3D mov [0x0095F4E0], esi
    if (ua != ub) {  // 002A6E43 jz 0x002A6E4B
        c.eax = R32(c.ecx);  // 002A6E45 mov eax, [ecx]
        Push(c, 0x1u);  // 002A6E47 push 0x01
        CallAt(c, R32(c.eax), 0x002A6E4B);  // 002A6E49 call [eax]
    }
    c.ecx = R32(0x95F5D8u);  // 002A6E4B mov ecx, [0x0095F5D8]
    ua = c.ecx; ub = c.esi;
    W32(0x95F564u, c.esi);  // 002A6E53 mov [0x0095F564], esi
    if (ua != ub) {  // 002A6E59 jz 0x002A6E61
        c.edx = R32(c.ecx);  // 002A6E5B mov edx, [ecx]
        Push(c, 0x1u);  // 002A6E5D push 0x01
        CallAt(c, R32(c.edx), 0x002A6E61);  // 002A6E5F call [edx]
    }
    c.ecx = R32(0x95F4F4u);  // 002A6E61 mov ecx, [0x0095F4F4]
    ua = c.ecx; ub = c.esi;
    W32(0x95F5D8u, c.esi);  // 002A6E69 mov [0x0095F5D8], esi
    if (ua != ub) {  // 002A6E6F jz 0x002A6E77
        c.eax = R32(c.ecx);  // 002A6E71 mov eax, [ecx]
        Push(c, 0x1u);  // 002A6E73 push 0x01
        CallAt(c, R32(c.eax), 0x002A6E77);  // 002A6E75 call [eax]
    }
    c.ecx = R32(0x95F5D4u);  // 002A6E77 mov ecx, [0x0095F5D4]
    ua = c.ecx; ub = c.esi;
    W32(0x95F4F4u, c.esi);  // 002A6E7F mov [0x0095F4F4], esi
    if (ua != ub) {  // 002A6E85 jz 0x002A6E8D
        c.edx = R32(c.ecx);  // 002A6E87 mov edx, [ecx]
        Push(c, 0x1u);  // 002A6E89 push 0x01
        CallAt(c, R32(c.edx), 0x002A6E8D);  // 002A6E8B call [edx]
    }
    c.ecx = R32(0x95F534u);  // 002A6E8D mov ecx, [0x0095F534]
    ua = c.ecx; ub = c.esi;
    W32(0x95F5D4u, c.esi);  // 002A6E95 mov [0x0095F5D4], esi
    if (ua != ub) {  // 002A6E9B jz 0x002A6EA3
        c.eax = R32(c.ecx);  // 002A6E9D mov eax, [ecx]
        Push(c, 0x1u);  // 002A6E9F push 0x01
        CallAt(c, R32(c.eax), 0x002A6EA3);  // 002A6EA1 call [eax]
    }
    c.ecx = R32(0x95F4F8u);  // 002A6EA3 mov ecx, [0x0095F4F8]
    ua = c.ecx; ub = c.esi;
    W32(0x95F534u, c.esi);  // 002A6EAB mov [0x0095F534], esi
    if (ua != ub) {  // 002A6EB1 jz 0x002A6EB9
        c.edx = R32(c.ecx);  // 002A6EB3 mov edx, [ecx]
        Push(c, 0x1u);  // 002A6EB5 push 0x01
        CallAt(c, R32(c.edx), 0x002A6EB9);  // 002A6EB7 call [edx]
    }
    c.ecx = R32(0x95F5ACu);  // 002A6EB9 mov ecx, [0x0095F5AC]
    ua = c.ecx; ub = c.esi;
    W32(0x95F4F8u, c.esi);  // 002A6EC1 mov [0x0095F4F8], esi
    if (ua != ub) {  // 002A6EC7 jz 0x002A6ECF
        c.eax = R32(c.ecx);  // 002A6EC9 mov eax, [ecx]
        Push(c, 0x1u);  // 002A6ECB push 0x01
        CallAt(c, R32(c.eax), 0x002A6ECF);  // 002A6ECD call [eax]
    }
    c.eax = R32(0x95F5B4u);  // 002A6ECF mov eax, [0x0095F5B4]
    ua = c.eax; ub = c.esi;
    W32(0x95F5ACu, c.esi);  // 002A6ED6 mov [0x0095F5AC], esi
    c.edi = c.eax;  // 002A6EDC mov edi, eax
    if (ua != ub) {  // 002A6EDE jz 0x002A6EEE
        CallAt(c, 0x002991C0, 0x002A6EE5);  // 002A6EE0 call 0x002991C0
        Push(c, c.edi);  // 002A6EE5 push edi
        CallAt(c, 0x000428D0, 0x002A6EEB);  // 002A6EE6 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002A6EEB add esp, 0x04
    }
    c.ecx = R32(0x95F5A8u);  // 002A6EEE mov ecx, [0x0095F5A8]
    ua = c.ecx; ub = c.esi;
    W32(0x95F5B4u, c.esi);  // 002A6EF6 mov [0x0095F5B4], esi
    if (ua != ub) {  // 002A6EFC jz 0x002A6F04
        c.edx = R32(c.ecx);  // 002A6EFE mov edx, [ecx]
        Push(c, 0x1u);  // 002A6F00 push 0x01
        CallAt(c, R32(c.edx), 0x002A6F04);  // 002A6F02 call [edx]
    }
    c.ecx = R32(0x95F640u);  // 002A6F04 mov ecx, [0x0095F640]
    ua = c.ecx; ub = c.esi;
    W32(0x95F5A8u, c.esi);  // 002A6F0C mov [0x0095F5A8], esi
    if (ua != ub) {  // 002A6F12 jz 0x002A6F1A
        c.eax = R32(c.ecx);  // 002A6F14 mov eax, [ecx]
        Push(c, 0x1u);  // 002A6F16 push 0x01
        CallAt(c, R32(c.eax), 0x002A6F1A);  // 002A6F18 call [eax]
    }
    c.eax = R32(0x95F4CCu);  // 002A6F1A mov eax, [0x0095F4CC]
    ua = c.eax; ub = c.esi;
    W32(0x95F640u, c.esi);  // 002A6F21 mov [0x0095F640], esi
    c.edi = c.eax;  // 002A6F27 mov edi, eax
    if (ua != ub) {  // 002A6F29 jz 0x002A6F39
        CallAt(c, 0x002CE6A0, 0x002A6F30);  // 002A6F2B call 0x002CE6A0
        Push(c, c.edi);  // 002A6F30 push edi
        CallAt(c, 0x000428D0, 0x002A6F36);  // 002A6F31 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002A6F36 add esp, 0x04
    }
    c.eax = R32(0x95F4C8u);  // 002A6F39 mov eax, [0x0095F4C8]
    ua = c.eax; ub = c.esi;
    W32(0x95F4CCu, c.esi);  // 002A6F40 mov [0x0095F4CC], esi
    if (ua != ub) {  // 002A6F46 jz 0x002A6F51
        Push(c, c.eax);  // 002A6F48 push eax
        CallAt(c, 0x000428D0, 0x002A6F4E);  // 002A6F49 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002A6F4E add esp, 0x04
    }
    c.ecx = R32(0x95F4C0u);  // 002A6F51 mov ecx, [0x0095F4C0]
    ua = c.ecx; ub = c.esi;
    W32(0x95F4C8u, c.esi);  // 002A6F59 mov [0x0095F4C8], esi
    if (ua != ub) {  // 002A6F5F jz 0x002A6F67
        c.edx = R32(c.ecx);  // 002A6F61 mov edx, [ecx]
        Push(c, 0x1u);  // 002A6F63 push 0x01
        CallAt(c, R32(c.edx), 0x002A6F67);  // 002A6F65 call [edx]
    }
    c.eax = R32(0x95F4C4u);  // 002A6F67 mov eax, [0x0095F4C4]
    ua = c.eax; ub = c.esi;
    W32(0x95F4C0u, c.esi);  // 002A6F6E mov [0x0095F4C0], esi
    c.edi = c.eax;  // 002A6F74 mov edi, eax
    if (ua != ub) {  // 002A6F76 jz 0x002A6F86
        CallAt(c, 0x002C8ED0, 0x002A6F7D);  // 002A6F78 call 0x002C8ED0
        Push(c, c.edi);  // 002A6F7D push edi
        CallAt(c, 0x000428D0, 0x002A6F83);  // 002A6F7E call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002A6F83 add esp, 0x04
    }
    c.ecx = R32(0x95F6B0u);  // 002A6F86 mov ecx, [0x0095F6B0]
    ua = c.ecx; ub = c.esi;
    W32(0x95F4C4u, c.esi);  // 002A6F8E mov [0x0095F4C4], esi
    if (ua != ub) {  // 002A6F94 jz 0x002A6F9C
        c.eax = R32(c.ecx);  // 002A6F96 mov eax, [ecx]
        Push(c, 0x1u);  // 002A6F98 push 0x01
        CallAt(c, R32(c.eax), 0x002A6F9C);  // 002A6F9A call [eax]
    }
    c.ecx = R32(0x95F6ACu);  // 002A6F9C mov ecx, [0x0095F6AC]
    ua = c.ecx; ub = c.esi;
    W32(0x95F6B0u, c.esi);  // 002A6FA4 mov [0x0095F6B0], esi
    if (ua != ub) {  // 002A6FAA jz 0x002A6FB2
        c.edx = R32(c.ecx);  // 002A6FAC mov edx, [ecx]
        Push(c, 0x1u);  // 002A6FAE push 0x01
        CallAt(c, R32(c.edx), 0x002A6FB2);  // 002A6FB0 call [edx]
    }
    c.ecx = R32(0x95F718u);  // 002A6FB2 mov ecx, [0x0095F718]
    ua = c.ecx; ub = c.esi;
    W32(0x95F6ACu, c.esi);  // 002A6FBA mov [0x0095F6AC], esi
    if (ua != ub) {  // 002A6FC0 jz 0x002A6FC8
        c.eax = R32(c.ecx);  // 002A6FC2 mov eax, [ecx]
        Push(c, 0x1u);  // 002A6FC4 push 0x01
        CallAt(c, R32(c.eax), 0x002A6FC8);  // 002A6FC6 call [eax]
    }
    c.ecx = R32(0x95F6A0u);  // 002A6FC8 mov ecx, [0x0095F6A0]
    ua = c.ecx; ub = c.esi;
    W32(0x95F718u, c.esi);  // 002A6FD0 mov [0x0095F718], esi
    if (ua != ub) {  // 002A6FD6 jz 0x002A6FDE
        c.edx = R32(c.ecx);  // 002A6FD8 mov edx, [ecx]
        Push(c, 0x1u);  // 002A6FDA push 0x01
        CallAt(c, R32(c.edx), 0x002A6FDE);  // 002A6FDC call [edx]
    }
    c.ecx = R32(0x95F630u);  // 002A6FDE mov ecx, [0x0095F630]
    ua = c.ecx; ub = c.esi;
    W32(0x95F6A0u, c.esi);  // 002A6FE6 mov [0x0095F6A0], esi
    if (ua != ub) {  // 002A6FEC jz 0x002A6FF4
        c.eax = R32(c.ecx);  // 002A6FEE mov eax, [ecx]
        Push(c, 0x1u);  // 002A6FF0 push 0x01
        CallAt(c, R32(c.eax), 0x002A6FF4);  // 002A6FF2 call [eax]
    }
    c.eax = R32(0x95F62Cu);  // 002A6FF4 mov eax, [0x0095F62C]
    ua = c.eax; ub = c.esi;
    W32(0x95F630u, c.esi);  // 002A6FFB mov [0x0095F630], esi
    c.edi = c.eax;  // 002A7001 mov edi, eax
    if (ua != ub) {  // 002A7003 jz 0x002A7013
        CallAt(c, 0x0028EF40, 0x002A700A);  // 002A7005 call 0x0028EF40
        Push(c, c.edi);  // 002A700A push edi
        CallAt(c, 0x000428D0, 0x002A7010);  // 002A700B call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002A7010 add esp, 0x04
    }
    W32(0x95F62Cu, c.esi);  // 002A7013 mov [0x0095F62C], esi
    CallAt(c, 0x00023E00, 0x002A701E);  // 002A7019 call 0x00023E00
    c.ecx = R32(0x95F480u);  // 002A701E mov ecx, [0x0095F480]
    if (c.ecx != c.esi) {  // 002A7026 jz 0x002A702F
        c.edx = R32(c.ecx);  // 002A7028 mov edx, [ecx]
        Push(c, 0x1u);  // 002A702A push 0x01
        CallAt(c, R32(c.edx + 0x4u), 0x002A702F);  // 002A702C call [edx+0x04]
    }
    c.eax = R32(0x95F5C4u);  // 002A702F mov eax, [0x0095F5C4]
    ua = c.eax; ub = c.esi;
    W32(0x95F480u, c.esi);  // 002A7036 mov [0x0095F480], esi
    c.edi = c.eax;  // 002A703C mov edi, eax
    if (ua != ub) {  // 002A703E jz 0x002A704E
        CallAt(c, 0x00298D30, 0x002A7045);  // 002A7040 call 0x00298D30
        Push(c, c.edi);  // 002A7045 push edi
        CallAt(c, 0x000428D0, 0x002A704B);  // 002A7046 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002A704B add esp, 0x04
    }
    W32(0x95F5C4u, c.esi);  // 002A704E mov [0x0095F5C4], esi
    CallAt(c, 0x000B41A0, 0x002A7059);  // 002A7054 call 0x000B41A0
    c.eax = R32(0x947704u);  // 002A7059 mov eax, [0x00947704]
    ua = c.eax; ub = c.esi;
    c.edi = Pop(c);  // 002A7060 pop edi
    if (ua == ub) goto loc_002A7087;  // 002A7061 jz 0x002A7087
    if (R32(c.eax + 0x20u) == c.esi) goto loc_002A7087;  // 002A7066 jz 0x002A7087
    Push(c, 0x1u);  // 002A7068 push 0x01
    Push(c, 0x82E058u);  // 002A706A push 0x82E058
    Push(c, 0x835238u);  // 002A706F push 0x835238
    CallAt(c, 0x0029C030, 0x002A7079);  // 002A7074 call 0x0029C030
    c.esp = c.esp + 0xCu;  // 002A7079 add esp, 0x0C
    CallAt(c, 0x002CD020, 0x002A7081);  // 002A707C call 0x002CD020
    W32(0x92BDF0u, c.esi);  // 002A7081 mov [0x0092BDF0], esi
loc_002A7087:
    CallAt(c, 0x002B4910, 0x002A708C);  // 002A7087 call 0x002B4910
    CallAt(c, 0x002F0750, 0x002A7091);  // 002A708C call 0x002F0750
    c.eax = R32(0x9284E8u);  // 002A7091 mov eax, [0x009284E8]
    if (c.eax != c.esi) {  // 002A7098 jz 0x002A70A0
        Push(c, c.esi);  // 002A709A push esi
        CallAt(c, c.eax, 0x002A709D);  // 002A709B call eax
        c.esp = c.esp + 0x4u;  // 002A709D add esp, 0x04
    }
    W32(0x92BE80u, c.esi);  // 002A70A0 mov [0x0092BE80], esi
    CallAt(c, 0x002D86B0, 0x002A70AB);  // 002A70A6 call 0x002D86B0
    c.esi = Pop(c);  // 002A70AB pop esi
    return Jump(c, 0x002F0A50);  // 002A70AC jmp 0x002F0A50
}

// Com_Frame (002A70C0): the common frame: events, server and client
void Com_Frame(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002A70C0 push ebp
    c.ebp = c.esp;  // 002A70C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002A70C3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 002A70C6 sub esp, 0x14
    Push(c, c.ebx);  // 002A70C9 push ebx
    Push(c, c.esi);  // 002A70CA push esi
    Push(c, c.edi);  // 002A70CB push edi
    Push(c, 0x98AA90u);  // 002A70CC push 0x98AA90
    CallAt(c, 0x0021BAE0, 0x002A70D6);  // 002A70D1 call 0x0021BAE0
    SetLow8(c.eax, uint32_t(R8(0x8D50DDu)));  // 002A70D6 mov al, byte ptr [0x008D50DD]
    if ((c.eax & 0xFF) == 0) goto loc_002A7211;  // 002A70DD jz 0x002A7211
    SetLow8(c.eax, uint32_t(R8(0x8D50DCu)));  // 002A70E3 mov al, byte ptr [0x008D50DC]
    if ((c.eax & 0xFF) == 0) {  // 002A70EA jnz 0x002A7167
        c.eax = R32(0x95F8F4u);  // 002A70EC mov eax, [0x0095F8F4]
        if (c.eax == 0) goto loc_002A7211;  // 002A70F3 jz 0x002A7211
        SetLow8(c.eax, uint32_t(R8(0x95F538u)));  // 002A70F9 mov al, byte ptr [0x0095F538]
        if ((c.eax & 0xFF) == 0) {  // 002A7100 jnz 0x002A7144
            c.eax = R32(0x95F4C4u);  // 002A7102 mov eax, [0x0095F4C4]
            CallAt(c, 0x002B6BE0, 0x002A710C);  // 002A7107 call 0x002B6BE0
            c.eax = R32(0x93FCD8u);  // 002A710C mov eax, [0x0093FCD8]
            c.edi = R32(c.eax + 0x20u);  // 002A7111 mov edi, [eax+0x20]
            Push(c, 0x1u);  // 002A7114 push 0x01
            SetLow8(c.ecx, (c.edi != 0) ? 1u : 0u);  // 002A7118 setnz cl
            Push(c, 0x82E058u);  // 002A711B push 0x82E058
            Push(c, 0x82CA00u);  // 002A7120 push 0x82CA00
            W8(0x95F539u, uint8_t((c.ecx & 0xFF)));  // 002A7125 mov byte ptr [0x0095F539], cl
            CallAt(c, 0x0029C030, 0x002A7130);  // 002A712B call 0x0029C030
            c.esp = c.esp + 0xCu;  // 002A7130 add esp, 0x0C
            c.esi = 0x95F8D0u;  // 002A7133 mov esi, 0x95F8D0
            W8(0x95F538u, uint8_t(0x1u));  // 002A7138 mov byte ptr [0x0095F538], 0x01
            CallAt(c, 0x0030F190, 0x002A7144);  // 002A713F call 0x0030F190
        }
        c.edx = R32(0x95F4C4u);  // 002A7144 mov edx, [0x0095F4C4]
        Push(c, c.edx);  // 002A714A push edx
        CallAt(c, 0x002C8C20, 0x002A7150);  // 002A714B call 0x002C8C20
        c.eax = R32(0x95F4C0u);  // 002A7150 mov eax, [0x0095F4C0]
        Push(c, c.eax);  // 002A7155 push eax
        CallAt(c, 0x002C8F60, 0x002A715B);  // 002A7156 call 0x002C8F60
        CallAt(c, 0x000CA690, 0x002A7160);  // 002A715B call 0x000CA690
        c.edi = Pop(c);  // 002A7160 pop edi
        c.esi = Pop(c);  // 002A7161 pop esi
        c.ebx = Pop(c);  // 002A7162 pop ebx
        c.esp = c.ebp;  // 002A7163 mov esp, ebp
        c.ebp = Pop(c);  // 002A7165 pop ebp
        return Ret(c);  // 002A7166 ret
    }
    SetLow8(c.eax, uint32_t(R8(0x95F538u)));  // 002A7167 mov al, byte ptr [0x0095F538]
    if ((c.eax & 0xFF) == 0) goto loc_002A7211;  // 002A716E jz 0x002A7211
    c.ecx = R32(0x8D50D8u);  // 002A7174 mov ecx, [0x008D50D8]
    Push(c, 0xEu);  // 002A717A push 0x0E
    Push(c, c.ecx);  // 002A717C push ecx
    CallAt(c, 0x00055E40, 0x002A7182);  // 002A717D call 0x00055E40
    c.ecx = c.eax;  // 002A7182 mov ecx, eax
    CallAt(c, 0x00056580, 0x002A7189);  // 002A7184 call 0x00056580
    if ((c.eax & 0xFF) == 0) goto loc_002A747F;  // 002A718B jz 0x002A747F
    c.eax = R32(0x95F4C4u);  // 002A7191 mov eax, [0x0095F4C4]
    CallAt(c, 0x002B6BA0, 0x002A719B);  // 002A7196 call 0x002B6BA0
    CallAt(c, 0x00293720, 0x002A71A0);  // 002A719B call 0x00293720
    SetLow8(c.eax, uint32_t(R8(0x95F539u)));  // 002A71A0 mov al, byte ptr [0x0095F539]
    ua = (c.eax & 0xFF);
    Push(c, 0x1u);  // 002A71A7 push 0x01
    if (ua != 0) {  // 002A71A9 jz 0x002A71B2
        Push(c, 0x82E058u);  // 002A71AB push 0x82E058
        goto loc_002A71B7;  // 002A71B0 jmp 0x002A71B7
    }
    Push(c, 0x82E098u);  // 002A71B2 push 0x82E098
loc_002A71B7:
    Push(c, 0x82CA00u);  // 002A71B7 push 0x82CA00
    CallAt(c, 0x0029C030, 0x002A71C1);  // 002A71BC call 0x0029C030
    c.ecx = R32(0x95F6FCu);  // 002A71C1 mov ecx, [0x0095F6FC]
    c.edx = R32(c.ecx);  // 002A71C7 mov edx, [ecx]
    c.esp = c.esp + 0xCu;  // 002A71C9 add esp, 0x0C
    CallAt(c, R32(c.edx + 0x1Cu), 0x002A71CF);  // 002A71CC call [edx+0x1C]
    SetLow8(c.eax, uint32_t(R8(0x95F919u)));  // 002A71CF mov al, byte ptr [0x0095F919]
    ua = (c.eax & 0xFF);
    W8(0x95F538u, uint8_t(0x0u));  // 002A71D6 mov byte ptr [0x0095F538], 0x00
    if (ua == 0) goto loc_002A747F;  // 002A71DD jz 0x002A747F
    c.eax = R32(0x95F8FCu);  // 002A71E3 mov eax, [0x0095F8FC]
    c.eax = R32(c.eax + 0xCu);  // 002A71E8 mov eax, [eax+0x0C]
    if (c.eax == 0x2u) goto loc_002A7203;  // 002A71EE jz 0x002A7203
    if (c.eax == 0x3u) goto loc_002A7203;  // 002A71F3 jz 0x002A7203
    if (c.eax == 0x4u) goto loc_002A7203;  // 002A71F8 jz 0x002A7203
    if (c.eax != 0x5u) goto loc_002A747F;  // 002A71FD jnz 0x002A747F
loc_002A7203:
    W8(0x9403F4u, uint8_t(0x1u));  // 002A7203 mov byte ptr [0x009403F4], 0x01
    c.edi = Pop(c);  // 002A720A pop edi
    c.esi = Pop(c);  // 002A720B pop esi
    c.ebx = Pop(c);  // 002A720C pop ebx
    c.esp = c.ebp;  // 002A720D mov esp, ebp
    c.ebp = Pop(c);  // 002A720F pop ebp
    return Ret(c);  // 002A7210 ret
loc_002A7211:
    c.ecx = R32(0x93FC20u);  // 002A7211 mov ecx, [0x0093FC20]
    c.eax = R32(c.ecx + 0x20u);  // 002A7217 mov eax, [ecx+0x20]
    c.ebx = 0u;  // 002A721A xor ebx, ebx
    if (c.eax == c.ebx) goto loc_002A722E;  // 002A721E jz 0x002A722E
    if (R32(0x940280u) == c.ebx) goto loc_002A722E;  // 002A7226 jz 0x002A722E
    W32(0x940280u, c.ebx);  // 002A7228 mov [0x00940280], ebx
loc_002A722E:
    c.eax = R32(0x93FCB4u);  // 002A722E mov eax, [0x0093FCB4]
    if (R32(c.eax + 0x14u) != c.ebx) {  // 002A7236 jz 0x002A723B
        W32(c.eax + 0x14u, c.ebx);  // 002A7238 mov [eax+0x14], ebx
    }
    c.edx = R32(0x9472E8u);  // 002A723B mov edx, [0x009472E8]
    c.eax = R32(c.edx + 0x20u);  // 002A7241 mov eax, [edx+0x20]
    c.ecx = R32(0x9403E8u);  // 002A7244 mov ecx, [0x009403E8]
    W32(0x95F4B8u, c.eax);  // 002A724A mov [0x0095F4B8], eax
    if (R32(c.ecx + 0x20u) != c.ebx) {  // 002A7252 jz 0x002A7259
        CallAt(c, 0x002B1CA0, 0x002A7259);  // 002A7254 call 0x002B1CA0
    }
    c.edx = R32(0x94770Cu);  // 002A7259 mov edx, [0x0094770C]
    c.ecx = R32(c.edx + 0x20u);  // 002A725F mov ecx, [edx+0x20]
    ua = c.ecx; ub = c.ebx;
    c.edi = 0x1u;  // 002A7264 mov edi, 0x01
    if (int32_t(ua) <= int32_t(ub)) goto loc_002A7275;  // 002A7269 jle 0x002A7275
    c.eax = 0x3E8u;  // 002A726B mov eax, 0x3E8
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002A7270 cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x2A7271, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2A7271, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2A7271, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002A7271 idiv ecx
    c.edi = c.eax;  // 002A7273 mov edi, eax
loc_002A7275:
    CallAt(c, 0x002A40F0, 0x002A727A);  // 002A7275 call 0x002A40F0
    c.ecx = R32(0x98F2D4u);  // 002A727A mov ecx, [0x0098F2D4]
    ua = c.ecx; ub = c.eax;
    W32(0x947710u, c.eax);  // 002A7282 mov [0x00947710], eax
    if (int32_t(ua) > int32_t(ub)) {  // 002A7287 jle 0x002A7291
        c.ecx = c.eax;  // 002A7289 mov ecx, eax
        W32(0x98F2D4u, c.ecx);  // 002A728B mov [0x0098F2D4], ecx
    }
    c.esi = c.eax;  // 002A7291 mov esi, eax
    c.esi = c.esi - c.ecx;  // 002A7293 sub esi, ecx
    if (int32_t(c.esi) < int32_t(c.edi)) goto loc_002A7275;  // 002A7297 jl 0x002A7275
    W32(0x98F2D4u, c.eax);  // 002A7299 mov [0x0098F2D4], eax
    CallAt(c, 0x002C62B0, 0x002A72A3);  // 002A729E call 0x002C62B0
    c.eax = R32(0x93FCBCu);  // 002A72A3 mov eax, [0x0093FCBC]
    if (R32(c.eax + 0x20u) != c.ebx) {  // 002A72AB jz 0x002A72C1
        Push(c, 0x1u);  // 002A72AD push 0x01
        Push(c, 0x82E098u);  // 002A72AF push 0x82E098
        Push(c, 0x82CA00u);  // 002A72B4 push 0x82CA00
        CallAt(c, 0x0029C030, 0x002A72BE);  // 002A72B9 call 0x0029C030
        c.esp = c.esp + 0xCu;  // 002A72BE add esp, 0x0C
    }
    c.ecx = c.esi;  // 002A72C1 mov ecx, esi
    c.ebx = c.esi;  // 002A72C3 mov ebx, esi
    CallAt(c, 0x002937A0, 0x002A72CA);  // 002A72C5 call 0x002937A0
    c.ecx = R32(0x9403E8u);  // 002A72CA mov ecx, [0x009403E8]
    c.edi = c.eax;  // 002A72D0 mov edi, eax
    c.eax = R32(c.ecx + 0x20u);  // 002A72D2 mov eax, [ecx+0x20]
    ua = c.eax;
    W32(c.esp + 0x10u, c.edi);  // 002A72D7 mov [esp+0x10], edi
    if (ua != 0) {  // 002A72DB jz 0x002A72E2
        CallAt(c, 0x002B1CA0, 0x002A72E2);  // 002A72DD call 0x002B1CA0
    }
    c.eax = R32(0x95F6C0u);  // 002A72E2 mov eax, [0x0095F6C0]
    if (c.eax != 0) {  // 002A72E9 jz 0x002A72F1
        c.edi = 0u;  // 002A72EB xor edi, edi
        W32(c.esp + 0x10u, c.edi);  // 002A72ED mov [esp+0x10], edi
    }
    c.ecx = R32(0x8DDA98u);  // 002A72F1 mov ecx, [0x008DDA98]
    c.ecx = c.ecx + 1u;  // 002A72F7 inc ecx
    ua = c.edi; ub = 0x1u;
    W32(0x8DDA98u, c.ecx);  // 002A72FB mov [0x008DDA98], ecx
    W32(0x8DDA9Cu, c.edi);  // 002A7301 mov [0x008DDA9C], edi
    if (int32_t(ua) <= int32_t(ub)) {  // 002A7307 jnle 0x002A7313
        W32(0x8DDA9Cu, 0x1u);  // 002A7309 mov dword ptr [0x008DDA9C], 0x01
    }
    LoadSS(c, 0, R32(0x83EB9Cu));  // 002A7313 movss xmm0, dword ptr [0x0083EB9C]
    c.xmm[2].f[0] = float(int32_t(c.edi));  // 002A731B cvtsi2ss xmm2, edi
    c.xmm[1] = c.xmm[2];  // 002A731F movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 002A7322 divss xmm1, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 002A7326 divss xmm0, xmm2
    W32(0x8DDAA4u, c.xmm[0].u[0]);  // 002A732A movss [0x008DDAA4], xmm0
    LoadSS(c, 0, R32(0x8DDAA8u));  // 002A7332 movss xmm0, dword ptr [0x008DDAA8]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002A733A addss xmm0, xmm1
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 002A733E movss [esp+0x1C], xmm2
    W32(0x8DDAA0u, c.xmm[1].u[0]);  // 002A7344 movss [0x008DDAA0], xmm1
    W32(0x8DDAA8u, c.xmm[0].u[0]);  // 002A734C movss [0x008DDAA8], xmm0
    CallAt(c, 0x0029ED00, 0x002A7359);  // 002A7354 call 0x0029ED00
    CallAt(c, 0x00251F90, 0x002A735E);  // 002A7359 call 0x00251F90
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002A735E fild [esp+0x10]
    c.eax = R32(0x95F474u);  // 002A7362 mov eax, [0x0095F474]
    ua = c.eax;
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST_a3r10(c, 0); x87_pop(c); }  // 002A7369 fstp [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, kernel::G<double>(ea)); }  // 002A736D fld [esp+0x10]
    { uint32_t ea = (uint32_t)(0x83EF88u); double s = kernel::G<double>(ea); double d = ST_a3r10(c, 0); ST_a3r10(c, 0) = x87_prec(c, (d * s)); }  // 002A7371 fmul [0x0083EF88]
    { uint32_t ea = (uint32_t)(0x92708Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3r10(c, 0); ST_a3r10(c, 0) = x87_prec(c, (d + s)); }  // 002A7377 fadd [0x0092708C]
    FstpF_a3r10(c, 0x92708Cu);  // 002A737D fstp [0x0092708C]
    if (ua == 0) goto loc_002A73A5;  // 002A7383 jz 0x002A73A5
    LoadSS(c, 0, R32(0x92708Cu));  // 002A7385 movss xmm0, dword ptr [0x0092708C]
    if (!(c.xmm[0].f[0] > F(0x926E24u))) goto loc_002A73A5;  // 002A7394 jbe 0x002A73A5
    Push(c, 0x926E30u);  // 002A7396 push 0x926E30
    c.eax = 0u;  // 002A739B xor eax, eax
    CallAt(c, 0x0032F650, 0x002A73A2);  // 002A739D call 0x0032F650
    c.esp = c.esp + 0x4u;  // 002A73A2 add esp, 0x04
loc_002A73A5:
    Push(c, 0x0u);  // 002A73A5 push 0x00
    Push(c, 0x82E098u);  // 002A73A7 push 0x82E098
    Push(c, 0x82CA00u);  // 002A73AC push 0x82CA00
    CallAt(c, 0x0029C2D0, 0x002A73B6);  // 002A73B1 call 0x0029C2D0
    c.ecx = R32(c.eax + 0x20u);  // 002A73B6 mov ecx, [eax+0x20]
    c.esp = c.esp + 0xCu;  // 002A73B9 add esp, 0x0C
    ua = c.ecx;
    c.esi = 0x8DD1D8u;  // 002A73BE mov esi, 0x8DD1D8
    if (ua != 0) {  // 002A73C3 jz 0x002A73C9
        Push(c, 0x0u);  // 002A73C5 push 0x00
        goto loc_002A73DD;  // 002A73C7 jmp 0x002A73DD
    }
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 002A73C9 movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 002A73CF mulss xmm0, [0x0083EB4C]
    Push(c, c.ecx);  // 002A73D7 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 002A73D8 movss [esp], xmm0
loc_002A73DD:
    CallAt(c, 0x0030B9E0, 0x002A73E2);  // 002A73DD call 0x0030B9E0
    c.esi = c.edi;  // 002A73E2 mov esi, edi
    CallAt(c, 0x002F4400, 0x002A73E9);  // 002A73E4 call 0x002F4400
    c.edx = R32(0x9403E8u);  // 002A73E9 mov edx, [0x009403E8]
    c.eax = R32(c.edx + 0x20u);  // 002A73EF mov eax, [edx+0x20]
    if (c.eax != 0) {  // 002A73F4 jz 0x002A73FB
        CallAt(c, 0x002B1CA0, 0x002A73FB);  // 002A73F6 call 0x002B1CA0
    }
    CallAt(c, 0x002A40F0, 0x002A7400);  // 002A73FB call 0x002A40F0
    CallAt(c, 0x002C62B0, 0x002A7405);  // 002A7400 call 0x002C62B0
    c.eax = R32(0x9403E8u);  // 002A7405 mov eax, [0x009403E8]
    c.ecx = R32(c.eax + 0x20u);  // 002A740A mov ecx, [eax+0x20]
    if (c.ecx != 0) {  // 002A740F jz 0x002A7416
        CallAt(c, 0x002B1CA0, 0x002A7416);  // 002A7411 call 0x002B1CA0
    }
    c.eax = c.ebx;  // 002A7416 mov eax, ebx
    CallAt(c, 0x002F2630, 0x002A741D);  // 002A7418 call 0x002F2630
    c.ecx = R32(0x93FC20u);  // 002A741D mov ecx, [0x0093FC20]
    c.eax = R32(c.ecx + 0x20u);  // 002A7423 mov eax, [ecx+0x20]
    if (c.eax == 0) {  // 002A7428 jnz 0x002A7437
        c.edx = R32(0x9403E8u);  // 002A742A mov edx, [0x009403E8]
        c.eax = R32(c.edx + 0x20u);  // 002A7430 mov eax, [edx+0x20]
        if (c.eax == 0) goto loc_002A7441;  // 002A7435 jz 0x002A7441
    }
    CallAt(c, 0x002B1CA0, 0x002A743C);  // 002A7437 call 0x002B1CA0
    W32(0x98F2D0u, c.eax);  // 002A743C mov [0x0098F2D0], eax
loc_002A7441:
    c.edx = R32(0x947B0Cu);  // 002A7441 mov edx, [0x00947B0C]
    c.eax = R32(0x93FCBCu);  // 002A7447 mov eax, [0x0093FCBC]
    c.ecx = R32(c.eax + 0x20u);  // 002A744C mov ecx, [eax+0x20]
    c.edx = c.edx + 1u;  // 002A744F inc edx
    ua = c.ecx;
    W32(0x947B0Cu, c.edx);  // 002A7452 mov [0x00947B0C], edx
    if (ua == 0) goto loc_002A747F;  // 002A7458 jz 0x002A747F
    Push(c, 0x1u);  // 002A745A push 0x01
    Push(c, 0x82E058u);  // 002A745C push 0x82E058
    Push(c, 0x82CA00u);  // 002A7461 push 0x82CA00
    CallAt(c, 0x0029C030, 0x002A746B);  // 002A7466 call 0x0029C030
    Push(c, 0x1u);  // 002A746B push 0x01
    Push(c, 0x82E098u);  // 002A746D push 0x82E098
    Push(c, 0x837C0Cu);  // 002A7472 push 0x837C0C
    CallAt(c, 0x0029C030, 0x002A747C);  // 002A7477 call 0x0029C030
    c.esp = c.esp + 0x18u;  // 002A747C add esp, 0x18
loc_002A747F:
    c.edi = Pop(c);  // 002A747F pop edi
    c.esi = Pop(c);  // 002A7480 pop esi
    c.ebx = Pop(c);  // 002A7481 pop ebx
    c.esp = c.ebp;  // 002A7482 mov esp, ebp
    c.ebp = Pop(c);  // 002A7484 pop ebp
    return Ret(c);  // 002A7485 ret
}

// Loc_ParseStringFile (002D0080): parses a localized string file
void Loc_ParseStringFile(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002D0080 push ebp
    c.ebp = c.esp;  // 002D0081 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 002D0083 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x408u;  // 002D0086 sub esp, 0x408
    c.eax = R32(c.ebp + 0x8u);  // 002D008C mov eax, [ebp+0x08]
    ua = c.eax;
    Push(c, c.esi);  // 002D0091 push esi
    Push(c, c.edi);  // 002D0092 push edi
    W32(c.esp + 0xCu, 0x0u);  // 002D0093 mov dword ptr [esp+0x0C], 0x00
    if (ua == 0) goto loc_002D03AB;  // 002D009B jz 0x002D03AB
    c.esi = c.ebp + 0x8u;  // 002D00A1 lea esi, [ebp+0x08]
    c.edi = 0x8333A0u;  // 002D00A4 mov edi, 0x8333A0
    CallAt(c, 0x002A89F0, 0x002D00AE);  // 002D00A9 call 0x002A89F0
    if (c.eax != 0) {  // 002D00B0 jz 0x002D00E8
        c.eax = R32(c.ebp + 0x8u);  // 002D00B2 mov eax, [ebp+0x08]
        CallAt(c, 0x002C5780, 0x002D00BA);  // 002D00B5 call 0x002C5780
        Push(c, c.eax);  // 002D00BA push eax
        CallAt(c, 0x001EEB81, 0x002D00C0);  // 002D00BB call 0x001EEB81
        c.esp = c.esp + 0x4u;  // 002D00C0 add esp, 0x04
        if (c.eax == 0x1u) goto loc_002D03AB;  // 002D00C6 jz 0x002D03AB
        Push(c, 0x1u);  // 002D00CC push 0x01
        Push(c, c.eax);  // 002D00CE push eax
        Push(c, 0x833370u);  // 002D00CF push 0x833370
        CallAt(c, 0x002A93D0, 0x002D00D9);  // 002D00D4 call 0x002A93D0
        c.esp = c.esp + 0xCu;  // 002D00D9 add esp, 0x0C
        W32(c.esp + 0xCu, c.eax);  // 002D00DC mov [esp+0x0C], eax
        c.edi = Pop(c);  // 002D00E0 pop edi
        c.esi = Pop(c);  // 002D00E1 pop esi
        c.esp = c.ebp;  // 002D00E2 mov esp, ebp
        c.ebp = Pop(c);  // 002D00E4 pop ebp
        return Ret(c, 0x4);  // 002D00E5 ret 0x04
    }
    c.esi = c.ebp + 0x8u;  // 002D00E8 lea esi, [ebp+0x08]
    c.edi = 0x833368u;  // 002D00EB mov edi, 0x833368
    CallAt(c, 0x002A89F0, 0x002D00F5);  // 002D00F0 call 0x002A89F0
    if (c.eax != 0) goto loc_002D03AB;  // 002D00F7 jnz 0x002D03AB
    c.edi = 0x83335Cu;  // 002D00FD mov edi, 0x83335C
    CallAt(c, 0x002A89F0, 0x002D0107);  // 002D0102 call 0x002A89F0
    if (c.eax != 0) goto loc_002D03AB;  // 002D0109 jnz 0x002D03AB
    c.edi = 0x833354u;  // 002D010F mov edi, 0x833354
    CallAt(c, 0x002A89F0, 0x002D0119);  // 002D0114 call 0x002A89F0
    if (c.eax != 0) goto loc_002D03AB;  // 002D011B jnz 0x002D03AB
    c.edi = 0x833348u;  // 002D0121 mov edi, 0x833348
    CallAt(c, 0x002A89F0, 0x002D012B);  // 002D0126 call 0x002A89F0
    if (c.eax != 0) {  // 002D012D jz 0x002D014A
        c.eax = R32(c.ebp + 0x8u);  // 002D012F mov eax, [ebp+0x08]
        CallAt(c, 0x002C5780, 0x002D0137);  // 002D0132 call 0x002C5780
        Push(c, c.eax);  // 002D0137 push eax
        Push(c, c.ebx);  // 002D0138 push ebx
        CallAt(c, 0x002C5590, 0x002D013E);  // 002D0139 call 0x002C5590
        c.eax = R32(c.esp + 0xCu);  // 002D013E mov eax, [esp+0x0C]
        c.edi = Pop(c);  // 002D0142 pop edi
        c.esi = Pop(c);  // 002D0143 pop esi
        c.esp = c.ebp;  // 002D0144 mov esp, ebp
        c.ebp = Pop(c);  // 002D0146 pop ebp
        return Ret(c, 0x4);  // 002D0147 ret 0x04
    }
    c.esi = c.ebp + 0x8u;  // 002D014A lea esi, [ebp+0x08]
    c.edi = 0x833340u;  // 002D014D mov edi, 0x833340
    CallAt(c, 0x002A89F0, 0x002D0157);  // 002D0152 call 0x002A89F0
    if (c.eax == 0) goto loc_002D020D;  // 002D0159 jz 0x002D020D
    if (R32(c.ebx + 0x1Cu) >= 0x10u) {  // 002D0163 jb 0x002D016E
        c.eax = R32(c.ebx + 0x8u);  // 002D0165 mov eax, [ebx+0x08]
        W32(c.esp + 0x8u, c.eax);  // 002D0168 mov [esp+0x08], eax
        goto loc_002D0175;  // 002D016C jmp 0x002D0175
    }
    c.ecx = c.ebx + 0x8u;  // 002D016E lea ecx, [ebx+0x08]
    W32(c.esp + 0x8u, c.ecx);  // 002D0171 mov [esp+0x08], ecx
loc_002D0175:
    c.edx = R32(c.esp + 0x8u);  // 002D0175 mov edx, [esp+0x08]
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002D01F9;  // 002D017C jz 0x002D01F9
    c.eax = 0u;  // 002D017E xor eax, eax
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 002D0180 mov byte ptr [esp+0x10], 0x00
    c.ecx = 0xFFu;  // 002D0185 mov ecx, 0xFF
    c.edi = c.esp + 0x11u;  // 002D018A lea edi, [esp+0x11]
    x86_rep_stos(c, kernel::g_base, 4);  // 002D018E rep stosd
    { int32_t d = c.df ? -2 : 2; kernel::G<uint16_t>(c.edi) = (uint16_t)c.eax; c.edi += d; }  // 002D0190 stosw
    { int32_t d = c.df ? -1 : 1; kernel::G<uint8_t>(c.edi) = (uint8_t)c.eax; c.edi += d; }  // 002D0192 stosb
    c.eax = R32(c.ebp + 0x8u);  // 002D0193 mov eax, [ebp+0x08]
    Push(c, 0x3FFu);  // 002D0196 push 0x3FF
    Push(c, c.eax);  // 002D019B push eax
    c.ecx = c.esp + 0x18u;  // 002D019C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 002D01A0 push ecx
    CallAt(c, 0x001EED80, 0x002D01A6);  // 002D01A1 call 0x001EED80
    c.edx = c.esp + 0x1Cu;  // 002D01A6 lea edx, [esp+0x1C]
    Push(c, 0x83333Cu);  // 002D01AA push 0x83333C
    Push(c, c.edx);  // 002D01AF push edx
    CallAt(c, 0x001EEEA4, 0x002D01B5);  // 002D01B0 call 0x001EEEA4
    c.esi = c.eax;  // 002D01B5 mov esi, eax
    c.esp = c.esp + 0x14u;  // 002D01B7 add esp, 0x14
    if (c.esi == 0) goto loc_002D03AB;  // 002D01BC jz 0x002D03AB
loc_002D01C2:
    Push(c, c.esi);  // 002D01C2 push esi
    CallAt(c, 0x001FA3D5, 0x002D01C8);  // 002D01C3 call 0x001FA3D5
    c.eax = R32(c.esp + 0xCu);  // 002D01C8 mov eax, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 002D01CC add esp, 0x04
    Push(c, c.eax);  // 002D01CF push eax
    Push(c, c.ebx);  // 002D01D0 push ebx
    c.eax = c.esi;  // 002D01D1 mov eax, esi
    CallAt(c, 0x002CA660, 0x002D01D8);  // 002D01D3 call 0x002CA660
    Push(c, 0x83333Cu);  // 002D01D8 push 0x83333C
    Push(c, 0x0u);  // 002D01DD push 0x00
    CallAt(c, 0x001EEEA4, 0x002D01E4);  // 002D01DF call 0x001EEEA4
    c.esi = c.eax;  // 002D01E4 mov esi, eax
    c.esp = c.esp + 0x8u;  // 002D01E6 add esp, 0x08
    if (c.esi != 0) goto loc_002D01C2;  // 002D01EB jnz 0x002D01C2
    c.eax = R32(c.esp + 0xCu);  // 002D01ED mov eax, [esp+0x0C]
    c.edi = Pop(c);  // 002D01F1 pop edi
    c.esi = Pop(c);  // 002D01F2 pop esi
    c.esp = c.ebp;  // 002D01F3 mov esp, ebp
    c.ebp = Pop(c);  // 002D01F5 pop ebp
    return Ret(c, 0x4);  // 002D01F6 ret 0x04
loc_002D01F9:
    W32(c.esp + 0xCu, 0x833314u);  // 002D01F9 mov dword ptr [esp+0x0C], 0x833314
    c.eax = R32(c.esp + 0xCu);  // 002D0201 mov eax, [esp+0x0C]
    c.edi = Pop(c);  // 002D0205 pop edi
    c.esi = Pop(c);  // 002D0206 pop esi
    c.esp = c.ebp;  // 002D0207 mov esp, ebp
    c.ebp = Pop(c);  // 002D0209 pop ebp
    return Ret(c, 0x4);  // 002D020A ret 0x04
loc_002D020D:
    c.esi = c.ebp + 0x8u;  // 002D020D lea esi, [ebp+0x08]
    c.edi = 0x833308u;  // 002D0210 mov edi, 0x833308
    CallAt(c, 0x002A89F0, 0x002D021A);  // 002D0215 call 0x002A89F0
    if (c.eax != 0) {  // 002D021C jz 0x002D0230
        W32(c.ebx, 0x1u);  // 002D021E mov dword ptr [ebx], 0x01
        c.eax = R32(c.esp + 0xCu);  // 002D0224 mov eax, [esp+0x0C]
        c.edi = Pop(c);  // 002D0228 pop edi
        c.esi = Pop(c);  // 002D0229 pop esi
        c.esp = c.ebp;  // 002D022A mov esp, ebp
        c.ebp = Pop(c);  // 002D022C pop ebp
        return Ret(c, 0x4);  // 002D022D ret 0x04
    }
    c.esi = R32(c.ebp + 0x8u);  // 002D0230 mov esi, [ebp+0x08]
    Push(c, 0x5u);  // 002D0233 push 0x05
    Push(c, c.esi);  // 002D0235 push esi
    Push(c, 0x833300u);  // 002D0236 push 0x833300
    CallAt(c, 0x001F1486, 0x002D0240);  // 002D023B call 0x001F1486
    c.esp = c.esp + 0xCu;  // 002D0240 add esp, 0x0C
    if (c.eax != 0) goto loc_002D0399;  // 002D0245 jnz 0x002D0399
    if (R32(c.ebx + 0x1Cu) >= 0x10u) {  // 002D024F jb 0x002D025A
        c.ecx = R32(c.ebx + 0x8u);  // 002D0251 mov ecx, [ebx+0x08]
        W32(c.esp + 0x8u, c.ecx);  // 002D0254 mov [esp+0x08], ecx
        goto loc_002D0261;  // 002D0258 jmp 0x002D0261
    }
    c.edx = c.ebx + 0x8u;  // 002D025A lea edx, [ebx+0x08]
    W32(c.esp + 0x8u, c.edx);  // 002D025D mov [esp+0x08], edx
loc_002D0261:
    c.eax = R32(c.esp + 0x8u);  // 002D0261 mov eax, [esp+0x08]
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002D0385;  // 002D0268 jz 0x002D0385
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x5u)));  // 002D026E mov al, byte ptr [esi+0x05]
    c.esi = c.esi + 0x5u;  // 002D0271 add esi, 0x05
    ua = (c.eax & 0xFF);
    c.edx = c.esi;  // 002D0276 mov edx, esi
    if (ua == 0) goto loc_002D0290;  // 002D0278 jz 0x002D0290
    c.ebx = c.ebx;  // 002D027A lea ebx, [ebx]
loc_002D0280:
    if ((c.eax & 0xFF) == 0x20u) goto loc_002D0290;  // 002D0282 jz 0x002D0290
    if ((c.eax & 0xFF) == 0x9u) goto loc_002D0290;  // 002D0286 jz 0x002D0290
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x1u)));  // 002D0288 mov al, byte ptr [edx+0x01]
    c.edx = c.edx + 1u;  // 002D028B inc edx
    if ((c.eax & 0xFF) != 0) goto loc_002D0280;  // 002D028E jnz 0x002D0280
loc_002D0290:
    c.eax = 0u;  // 002D0290 xor eax, eax
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 002D0292 mov byte ptr [esp+0x10], 0x00
    c.ecx = 0xFFu;  // 002D0297 mov ecx, 0xFF
    c.edi = c.esp + 0x11u;  // 002D029C lea edi, [esp+0x11]
    x86_rep_stos(c, kernel::g_base, 4);  // 002D02A0 rep stosd
    { int32_t d = c.df ? -2 : 2; kernel::G<uint16_t>(c.edi) = (uint16_t)c.eax; c.edi += d; }  // 002D02A2 stosw
    c.edx = c.edx - c.esi;  // 002D02A4 sub edx, esi
    ua = c.edx; ub = 0x3FFu;
    { int32_t d = c.df ? -1 : 1; kernel::G<uint8_t>(c.edi) = (uint8_t)c.eax; c.edi += d; }  // 002D02AC stosb
    if (ua > ub) {  // 002D02AD jbe 0x002D02B4
        c.edx = 0x3FFu;  // 002D02AF mov edx, 0x3FF
    }
    Push(c, c.edx);  // 002D02B4 push edx
    c.ecx = c.esp + 0x14u;  // 002D02B5 lea ecx, [esp+0x14]
    Push(c, c.esi);  // 002D02B9 push esi
    Push(c, c.ecx);  // 002D02BA push ecx
    CallAt(c, 0x001EED80, 0x002D02C0);  // 002D02BB call 0x001EED80
    c.eax = c.esp + 0x1Cu;  // 002D02C0 lea eax, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 002D02C4 add esp, 0x0C
    c.edx = c.eax + 0x1u;  // 002D02C7 lea edx, [eax+0x01]
    c.ebx = c.ebx;  // 002D02CA lea ebx, [ebx]
loc_002D02D0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002D02D0 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002D02D2 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002D02D0;  // 002D02D5 jnz 0x002D02D0
    c.eax = c.eax - c.edx;  // 002D02D7 sub eax, edx
    c.esi = c.esi + c.eax;  // 002D02D9 add esi, eax
    c.eax = c.esi;  // 002D02DB mov eax, esi
    CallAt(c, 0x002C5780, 0x002D02E2);  // 002D02DD call 0x002C5780
    CallAt(c, 0x002C5920, 0x002D02E7);  // 002D02E2 call 0x002C5920
    c.esi = c.eax;  // 002D02E7 mov esi, eax
    c.eax = R32(c.ebx + 0x74u);  // 002D02E9 mov eax, [ebx+0x74]
    if (c.eax != 0) {  // 002D02EE jz 0x002D0309
        c.ecx = R32(c.esp + 0x8u);  // 002D02F0 mov ecx, [esp+0x08]
        Push(c, 0x0u);  // 002D02F4 push 0x00
        Push(c, c.esi);  // 002D02F6 push esi
        Push(c, c.ebx);  // 002D02F7 push ebx
        CallAt(c, 0x002C5400, 0x002D02FD);  // 002D02F8 call 0x002C5400
        c.eax = R32(c.esp + 0xCu);  // 002D02FD mov eax, [esp+0x0C]
        c.edi = Pop(c);  // 002D0301 pop edi
        c.esi = Pop(c);  // 002D0302 pop esi
        c.esp = c.ebp;  // 002D0303 mov esp, ebp
        c.ebp = Pop(c);  // 002D0305 pop ebp
        return Ret(c, 0x4);  // 002D0306 ret 0x04
    }
    c.edx = c.esp + 0x10u;  // 002D0309 lea edx, [esp+0x10]
    Push(c, 0x833518u);  // 002D030D push 0x833518
    Push(c, c.edx);  // 002D0312 push edx
    CallAt(c, 0x001F1443, 0x002D0318);  // 002D0313 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002D0318 add esp, 0x08
    c.edi = c.eax;  // 002D031B mov edi, eax
    c.edi = 0u - c.edi;  // 002D031D neg edi
    c.edi = (c.edi != 0) ? 0xFFFFFFFFu : 0u;  // 002D031F sbb edi, edi (the carry of the neg: edi was not 0)
    c.edi = c.edi + 1u;  // 002D0321 inc edi
    if (c.edi != 0) goto loc_002D036D;  // 002D0322 jnz 0x002D036D
    if (R32(c.ebx + 0x70u) >= 0x10u) {  // 002D0328 jb 0x002D032F
        c.eax = R32(c.ebx + 0x5Cu);  // 002D032A mov eax, [ebx+0x5C]
        goto loc_002D0332;  // 002D032D jmp 0x002D0332
    }
    c.eax = c.ebx + 0x5Cu;  // 002D032F lea eax, [ebx+0x5C]
loc_002D0332:
    c.ecx = c.esp + 0x10u;  // 002D0332 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 002D0336 push ecx
    Push(c, c.eax);  // 002D0337 push eax
    CallAt(c, 0x001F1443, 0x002D033D);  // 002D0338 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002D033D add esp, 0x08
    if (c.eax == 0) goto loc_002D036D;  // 002D0342 jz 0x002D036D
    if (R32(c.ebx + 0x70u) >= 0x10u) {  // 002D0348 jb 0x002D034F
        c.eax = R32(c.ebx + 0x5Cu);  // 002D034A mov eax, [ebx+0x5C]
        goto loc_002D0352;  // 002D034D jmp 0x002D0352
    }
    c.eax = c.ebx + 0x5Cu;  // 002D034F lea eax, [ebx+0x5C]
loc_002D0352:
    Push(c, c.eax);  // 002D0352 push eax
    c.edx = c.esp + 0x14u;  // 002D0353 lea edx, [esp+0x14]
    Push(c, c.edx);  // 002D0357 push edx
    Push(c, 0x8332D4u);  // 002D0358 push 0x8332D4
    CallAt(c, 0x002A93D0, 0x002D0362);  // 002D035D call 0x002A93D0
    c.esp = c.esp + 0xCu;  // 002D0362 add esp, 0x0C
    ua = c.eax;
    W32(c.esp + 0xCu, c.eax);  // 002D0367 mov [esp+0x0C], eax
    if (ua != 0) goto loc_002D03AB;  // 002D036B jnz 0x002D03AB
loc_002D036D:
    c.ecx = R32(c.esp + 0x8u);  // 002D036D mov ecx, [esp+0x08]
    Push(c, c.edi);  // 002D0371 push edi
    Push(c, c.esi);  // 002D0372 push esi
    Push(c, c.ebx);  // 002D0373 push ebx
    CallAt(c, 0x002C5400, 0x002D0379);  // 002D0374 call 0x002C5400
    c.eax = R32(c.esp + 0xCu);  // 002D0379 mov eax, [esp+0x0C]
    c.edi = Pop(c);  // 002D037D pop edi
    c.esi = Pop(c);  // 002D037E pop esi
    c.esp = c.ebp;  // 002D037F mov esp, ebp
    c.ebp = Pop(c);  // 002D0381 pop ebp
    return Ret(c, 0x4);  // 002D0382 ret 0x04
loc_002D0385:
    W32(c.esp + 0xCu, 0x8332ACu);  // 002D0385 mov dword ptr [esp+0x0C], 0x8332AC
    c.eax = R32(c.esp + 0xCu);  // 002D038D mov eax, [esp+0x0C]
    c.edi = Pop(c);  // 002D0391 pop edi
    c.esi = Pop(c);  // 002D0392 pop esi
    c.esp = c.ebp;  // 002D0393 mov esp, ebp
    c.ebp = Pop(c);  // 002D0395 pop ebp
    return Ret(c, 0x4);  // 002D0396 ret 0x04
loc_002D0399:
    Push(c, c.esi);  // 002D0399 push esi
    Push(c, 0x833288u);  // 002D039A push 0x833288
    CallAt(c, 0x002A93D0, 0x002D03A4);  // 002D039F call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002D03A4 add esp, 0x08
    W32(c.esp + 0xCu, c.eax);  // 002D03A7 mov [esp+0x0C], eax
loc_002D03AB:
    c.eax = R32(c.esp + 0xCu);  // 002D03AB mov eax, [esp+0x0C]
    c.edi = Pop(c);  // 002D03AF pop edi
    c.esi = Pop(c);  // 002D03B0 pop esi
    c.esp = c.ebp;  // 002D03B1 mov esp, ebp
    c.ebp = Pop(c);  // 002D03B3 pop ebp
    return Ret(c, 0x4);  // 002D03B4 ret 0x04
}

// SEH_LocalizeTextMessage (002D03C0): translates a text message, erroring when it is too long
void SEH_LocalizeTextMessage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x98AD24u);  // 002D03C0 mov eax, [0x0098AD24]
    c.esp = c.esp - 0x214u;  // 002D03C5 sub esp, 0x214
    Push(c, c.ebx);  // 002D03CB push ebx
    Push(c, c.ebp);  // 002D03CC push ebp
    c.eax = c.eax + 1u;  // 002D03CD inc eax
    c.eax = c.eax & 0x80000001u;  // 002D03CE and eax, 0x80000001
    ua = c.eax;
    Push(c, c.esi);  // 002D03D3 push esi
    Push(c, c.edi);  // 002D03D4 push edi
    if (int32_t(ua) < 0) {  // 002D03D5 jns 0x002D03DC
        c.eax = c.eax - 1u;  // 002D03D7 dec eax
        c.eax = c.eax | 0xFFFFFFFEu;  // 002D03D8 or eax, 0xFFFFFFFE
        c.eax = c.eax + 1u;  // 002D03DB inc eax
    }
    W32(0x98AD24u, c.eax);  // 002D03DC mov [0x0098AD24], eax
    c.eax = c.eax << 8u;  // 002D03E1 shl eax, 0x08
    c.ebp = c.eax + 0x98BF58u;  // 002D03E4 lea ebp, [eax+0x98BF58]
    c.eax = 0u;  // 002D03EA xor eax, eax
    c.ecx = 0x40u;  // 002D03EC mov ecx, 0x40
    c.edi = c.ebp;  // 002D03F1 mov edi, ebp
    x86_rep_stos(c, kernel::g_base, 4);  // 002D03F3 rep stosd
    c.eax = R32(c.esp + 0x228u);  // 002D03F5 mov eax, [esp+0x228]
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002D03FC mov cl, byte ptr [eax]
    c.edx = 0u;  // 002D03FE xor edx, edx
    c.ebx = 0x1u;  // 002D0400 mov ebx, 0x01
    c.esi = 0u;  // 002D0405 xor esi, esi
    ua = (c.ecx & 0xFF);
    c.edi = c.eax;  // 002D0409 mov edi, eax
    W32(c.esp + 0x10u, c.edx);  // 002D040B mov [esp+0x10], edx
    W32(c.esp + 0x1Cu, c.ebx);  // 002D040F mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edx);  // 002D0413 mov [esp+0x14], edx
    W32(c.esp + 0x20u, c.edx);  // 002D0417 mov [esp+0x20], edx
    W32(c.esp + 0x18u, c.edi);  // 002D041B mov [esp+0x18], edi
    if (ua == 0) goto loc_002D0662;  // 002D041F jz 0x002D0662
loc_002D0425:
    SetLow8(c.ecx, uint32_t(R8(c.edi)));  // 002D0425 mov cl, byte ptr [edi]
    if ((c.ecx & 0xFF) == 0) goto loc_002D0444;  // 002D0429 jz 0x002D0444
    if ((c.ecx & 0xFF) == 0x14u) goto loc_002D0444;  // 002D042E jz 0x002D0444
    if ((c.ecx & 0xFF) == 0x15u) goto loc_002D0444;  // 002D0433 jz 0x002D0444
    if ((c.ecx & 0xFF) == 0x16u) goto loc_002D0444;  // 002D0438 jz 0x002D0444
    c.edi = c.edi + 1u;  // 002D043A inc edi
    W32(c.esp + 0x18u, c.edi);  // 002D043B mov [esp+0x18], edi
    goto loc_002D063C;  // 002D043F jmp 0x002D063C
loc_002D0444:
    if (c.edi <= c.eax) goto loc_002D060C;  // 002D0446 jbe 0x002D060C
    c.edi = c.edi - c.eax;  // 002D044C sub edi, eax
    c.ecx = c.edi;  // 002D044E mov ecx, edi
    Push(c, c.ecx);  // 002D0450 push ecx
    Push(c, c.eax);  // 002D0451 push eax
    c.edx = c.esp + 0x2Cu;  // 002D0452 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 002D0456 push edx
    CallAt(c, 0x001EED80, 0x002D045C);  // 002D0457 call 0x001EED80
    c.eax = R32(c.esp + 0x28u);  // 002D045C mov eax, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 002D0460 add esp, 0x0C
    ua = c.eax;
    W8(c.esp + c.edi * 1 + 0x24u, uint8_t(0x0u));  // 002D0465 mov byte ptr [esp+edi*1+0x24], 0x00
    if (ua == 0) goto loc_002D04AB;  // 002D046A jz 0x002D04AB
    c.eax = R32(c.esp + 0x22Cu);  // 002D046C mov eax, [esp+0x22C]
    c.edi = R32(c.esp + 0x230u);  // 002D0473 mov edi, [esp+0x230]
    Push(c, c.eax);  // 002D047A push eax
    c.ecx = c.esp + 0x28u;  // 002D047B lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 002D047F push ecx
    c.eax = c.ecx;  // 002D0480 mov eax, ecx
    CallAt(c, 0x002CA7E0, 0x002D0487);  // 002D0482 call 0x002CA7E0
    c.esp = c.esp + 0x8u;  // 002D0487 add esp, 0x08
    if (c.eax == 0) goto loc_002D066F;  // 002D048C jz 0x002D066F
    c.eax = c.esp + 0x24u;  // 002D0492 lea eax, [esp+0x24]
    c.edx = c.eax + 0x1u;  // 002D0496 lea edx, [eax+0x01]
    c.esp = c.esp;  // 002D0499 lea esp, [esp]
loc_002D04A0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002D04A0 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002D04A2 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002D04A0;  // 002D04A5 jnz 0x002D04A0
    c.eax = c.eax - c.edx;  // 002D04A7 sub eax, edx
    c.edi = c.eax;  // 002D04A9 mov edi, eax
loc_002D04AB:
    c.edx = R32(c.esp + 0x10u);  // 002D04AB mov edx, [esp+0x10]
    c.eax = c.edi + c.edx * 1;  // 002D04AF lea eax, [edi+edx*1]
    if (c.eax < 0x100u) goto loc_002D0502;  // 002D04B7 jb 0x002D0502
    c.eax = R32(0x93F804u);  // 002D04B9 mov eax, [0x0093F804]
    if (c.eax == 0) goto loc_002D0502;  // 002D04C0 jz 0x002D0502
    c.ecx = R32(c.eax + 0x20u);  // 002D04C2 mov ecx, [eax+0x20]
    if (c.ecx == 0) goto loc_002D0502;  // 002D04C7 jz 0x002D0502
    c.eax = R32(0x927B2Cu);  // 002D04C9 mov eax, [0x00927B2C]
    if (c.eax == 0) goto loc_002D0502;  // 002D04D0 jz 0x002D0502
    c.ecx = R32(c.eax + 0x20u);  // 002D04D2 mov ecx, [eax+0x20]
    if (c.ecx == 0) goto loc_002D0502;  // 002D04D7 jz 0x002D0502
    if (R32(c.esp + 0x230u) == 0x1u) goto loc_002D0502;  // 002D04E1 jz 0x002D0502
    c.ecx = R32(c.esp + 0x228u);  // 002D04E3 mov ecx, [esp+0x228]
    c.eax = R32(c.esp + 0x22Cu);  // 002D04EA mov eax, [esp+0x22C]
    Push(c, c.ecx);  // 002D04F1 push ecx
    Push(c, c.eax);  // 002D04F2 push eax
    Push(c, 0x8333B0u);  // 002D04F3 push 0x8333B0
    Push(c, 0x1u);  // 002D04F8 push 0x01
    CallAt(c, 0x002938F0, 0x002D04FF);  // 002D04FA call 0x002938F0
    c.esp = c.esp + 0x10u;  // 002D04FF add esp, 0x10
loc_002D0502:
    c.ecx = c.edi - 0x1u;  // 002D0502 lea ecx, [edi-0x01]
    c.eax = 0u;  // 002D0505 xor eax, eax
    if (int32_t(c.ecx) <= 0) goto loc_002D0547;  // 002D0509 jle 0x002D0547
    goto loc_002D0510;  // 002D050B jmp 0x002D0510
loc_002D0510:
    if (uint32_t(R8(c.esp + c.eax * 1 + 0x24u)) != 0x25u) goto loc_002D053E;  // 002D0515 jnz 0x002D053E
    if (uint32_t(R8(c.esp + c.eax * 1 + 0x25u)) != 0x73u) goto loc_002D053E;  // 002D051C jnz 0x002D053E
    if (c.ebx == 0) goto loc_002D0531;  // 002D0520 jz 0x002D0531
    if (c.esi != 0) goto loc_002D0531;  // 002D0524 jnz 0x002D0531
    W32(c.esp + 0x14u, R32(c.esp + 0x14u) + 1u);  // 002D0526 inc [esp+0x14]
    c.esi = 0x1u;  // 002D052A mov esi, 0x01
    goto loc_002D053E;  // 002D052F jmp 0x002D053E
loc_002D0531:
    W8(c.esp + c.eax * 1 + 0x24u, uint8_t(0x16u));  // 002D0531 mov byte ptr [esp+eax*1+0x24], 0x16
    W32(c.esp + 0x20u, 0x1u);  // 002D0536 mov dword ptr [esp+0x20], 0x01
loc_002D053E:
    c.eax = c.eax + 1u;  // 002D053E inc eax
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_002D0510;  // 002D0541 jl 0x002D0510
    c.edx = R32(c.esp + 0x10u);  // 002D0543 mov edx, [esp+0x10]
loc_002D0547:
    c.ecx = R32(c.esp + 0x14u);  // 002D0547 mov ecx, [esp+0x14]
    ua = c.ecx; ub = c.esi;
    c.ecx = c.ecx - c.esi;  // 002D054B sub ecx, esi
    if (ua == ub) goto loc_002D05E0;  // 002D054D jz 0x002D05E0
    c.ecx = c.edx - 0x1u;  // 002D0553 lea ecx, [edx-0x01]
    c.eax = 0u;  // 002D0556 xor eax, eax
    if (int32_t(c.ecx) <= 0) goto loc_002D058E;  // 002D055A jle 0x002D058E
    c.esp = c.esp;  // 002D055C lea esp, [esp]
loc_002D0560:
    if (uint32_t(R8(c.eax + c.ebp * 1)) == 0x25u) {  // 002D0564 jnz 0x002D056D
        if (uint32_t(R8(c.eax + c.ebp * 1 + 0x1u)) == 0x73u) goto loc_002D0574;  // 002D056B jz 0x002D0574
    }
    c.eax = c.eax + 1u;  // 002D056D inc eax
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_002D0560;  // 002D0570 jl 0x002D0560
    goto loc_002D058E;  // 002D0572 jmp 0x002D058E
loc_002D0574:
    c.ecx = c.eax + c.ebp * 1 + 0x2u;  // 002D0574 lea ecx, [eax+ebp*1+0x02]
    c.esi = c.esp + 0x124u;  // 002D0578 lea esi, [esp+0x124]
    c.esi = c.esi - c.ecx;  // 002D057F sub esi, ecx
loc_002D0581:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 002D0581 mov dl, byte ptr [ecx]
    W8(c.esi + c.ecx * 1, uint8_t((c.edx & 0xFF)));  // 002D0583 mov byte ptr [esi+ecx*1], dl
    c.ecx = c.ecx + 1u;  // 002D0586 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_002D0581;  // 002D0589 jnz 0x002D0581
    W8(c.eax + c.ebp * 1, uint8_t((c.edx & 0xFF)));  // 002D058B mov byte ptr [eax+ebp*1], dl
loc_002D058E:
    c.ecx = c.esp + 0x24u;  // 002D058E lea ecx, [esp+0x24]
    c.esi = c.ecx;  // 002D0592 mov esi, ecx
    c.edx = c.eax;  // 002D0594 mov edx, eax
    c.edx = c.edx - c.esi;  // 002D0596 sub edx, esi
    c.esi = c.edx + c.ebp * 1;  // 002D0598 lea esi, [edx+ebp*1]
    goto loc_002D05A0;  // 002D059B jmp 0x002D05A0
loc_002D05A0:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 002D05A0 mov dl, byte ptr [ecx]
    W8(c.esi + c.ecx * 1, uint8_t((c.edx & 0xFF)));  // 002D05A2 mov byte ptr [esi+ecx*1], dl
    c.ecx = c.ecx + 1u;  // 002D05A5 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_002D05A0;  // 002D05A8 jnz 0x002D05A0
    c.ecx = c.esp + 0x124u;  // 002D05AA lea ecx, [esp+0x124]
    c.edx = c.ecx;  // 002D05B1 mov edx, ecx
    c.eax = c.eax - c.edx;  // 002D05B3 sub eax, edx
    c.eax = c.eax + c.edi;  // 002D05B5 add eax, edi
    c.edx = c.eax + c.ebp * 1;  // 002D05B7 lea edx, [eax+ebp*1]
    c.ebx = c.ebx;  // 002D05BA lea ebx, [ebx]
loc_002D05C0:
    SetLow8(c.eax, uint32_t(R8(c.ecx)));  // 002D05C0 mov al, byte ptr [ecx]
    W8(c.edx + c.ecx * 1, uint8_t((c.eax & 0xFF)));  // 002D05C2 mov byte ptr [edx+ecx*1], al
    c.ecx = c.ecx + 1u;  // 002D05C5 inc ecx
    if ((c.eax & 0xFF) != 0) goto loc_002D05C0;  // 002D05C8 jnz 0x002D05C0
    c.ecx = R32(c.esp + 0x10u);  // 002D05CA mov ecx, [esp+0x10]
    c.eax = R32(c.esp + 0x14u);  // 002D05CE mov eax, [esp+0x14]
    c.ecx = c.ecx - 0x2u;  // 002D05D2 sub ecx, 0x02
    c.eax = c.eax - 1u;  // 002D05D5 dec eax
    W32(c.esp + 0x10u, c.ecx);  // 002D05D6 mov [esp+0x10], ecx
    W32(c.esp + 0x14u, c.eax);  // 002D05DA mov [esp+0x14], eax
    goto loc_002D05FA;  // 002D05DE jmp 0x002D05FA
loc_002D05E0:
    c.eax = c.esp + 0x24u;  // 002D05E0 lea eax, [esp+0x24]
    c.ecx = c.eax;  // 002D05E4 mov ecx, eax
    c.edx = c.edx - c.ecx;  // 002D05E6 sub edx, ecx
    c.edx = c.edx + c.ebp;  // 002D05E8 add edx, ebp
    c.ebx = c.ebx;  // 002D05EA lea ebx, [ebx]
loc_002D05F0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002D05F0 mov cl, byte ptr [eax]
    W8(c.edx + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 002D05F2 mov byte ptr [edx+eax*1], cl
    c.eax = c.eax + 1u;  // 002D05F5 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002D05F0;  // 002D05F8 jnz 0x002D05F0
loc_002D05FA:
    c.eax = R32(c.esp + 0x10u);  // 002D05FA mov eax, [esp+0x10]
    c.esi = 0u;  // 002D05FE xor esi, esi
    c.eax = c.eax + c.edi;  // 002D0600 add eax, edi
    c.edi = R32(c.esp + 0x18u);  // 002D0602 mov edi, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 002D0606 mov [esp+0x10], eax
    c.edx = c.eax;  // 002D060A mov edx, eax
loc_002D060C:
    SetLow8(c.eax, uint32_t(R8(c.edi)));  // 002D060C mov al, byte ptr [edi]
    ua = (c.eax & 0xFF); ub = 0x14u;
    c.ebx = 0x1u;  // 002D0610 mov ebx, 0x01
    if (ua == ub) {  // 002D0615 jnz 0x002D061D
        W32(c.esp + 0x1Cu, c.ebx);  // 002D0617 mov [esp+0x1C], ebx
        goto loc_002D0629;  // 002D061B jmp 0x002D0629
    }
    if ((c.eax & 0xFF) != 0x15u) goto loc_002D062E;  // 002D061F jnz 0x002D062E
    W32(c.esp + 0x1Cu, 0x0u);  // 002D0621 mov dword ptr [esp+0x1C], 0x00
loc_002D0629:
    c.edi = c.edi + 1u;  // 002D0629 inc edi
    W32(c.esp + 0x18u, c.edi);  // 002D062A mov [esp+0x18], edi
loc_002D062E:
    if (uint32_t(R8(c.edi)) == 0x16u) {  // 002D0631 jnz 0x002D063A
        c.ebx = 0u;  // 002D0633 xor ebx, ebx
        c.edi = c.edi + 1u;  // 002D0635 inc edi
        W32(c.esp + 0x18u, c.edi);  // 002D0636 mov [esp+0x18], edi
    }
    c.eax = c.edi;  // 002D063A mov eax, edi
loc_002D063C:
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_002D0425;  // 002D063F jnz 0x002D0425
    c.eax = R32(c.esp + 0x20u);  // 002D0645 mov eax, [esp+0x20]
    if (c.eax == 0) goto loc_002D0662;  // 002D064B jz 0x002D0662
    c.eax = 0u;  // 002D064D xor eax, eax
    if (int32_t(c.edx) <= 0) goto loc_002D0662;  // 002D0651 jle 0x002D0662
loc_002D0653:
    if (uint32_t(R8(c.eax + c.ebp * 1)) == 0x16u) {  // 002D0657 jnz 0x002D065D
        W8(c.eax + c.ebp * 1, uint8_t(0x25u));  // 002D0659 mov byte ptr [eax+ebp*1], 0x25
    }
    c.eax = c.eax + 1u;  // 002D065D inc eax
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_002D0653;  // 002D0660 jl 0x002D0653
loc_002D0662:
    c.edi = Pop(c);  // 002D0662 pop edi
    c.esi = Pop(c);  // 002D0663 pop esi
    c.eax = c.ebp;  // 002D0664 mov eax, ebp
    c.ebp = Pop(c);  // 002D0666 pop ebp
    c.ebx = Pop(c);  // 002D0667 pop ebx
    c.esp = c.esp + 0x214u;  // 002D0668 add esp, 0x214
    return Ret(c);  // 002D066E ret
loc_002D066F:
    c.edi = Pop(c);  // 002D066F pop edi
    c.esi = Pop(c);  // 002D0670 pop esi
    c.ebp = Pop(c);  // 002D0671 pop ebp
    c.eax = 0u;  // 002D0672 xor eax, eax
    c.ebx = Pop(c);  // 002D0674 pop ebx
    c.esp = c.esp + 0x214u;  // 002D0675 add esp, 0x214
    return Ret(c);  // 002D067B ret
}
}  // namespace decomp

DECOMP_FUNC(0029A8B0) { decomp::FS_Seek(ctx); }
DECOMP_FUNC(0029C030) { decomp::Cvar_Set2(ctx); }
DECOMP_FUNC(0029FF50) { decomp::FX_AnglesToMatrix(ctx); }
DECOMP_FUNC(002A1FD0) { decomp::FS_ReadFile(ctx); }
DECOMP_FUNC(002A6E00) { decomp::SV_Shutdown(ctx); }
DECOMP_FUNC(002A70C0) { decomp::Com_Frame(ctx); }
DECOMP_FUNC(002D0080) { decomp::Loc_ParseStringFile(ctx); }
DECOMP_FUNC(002D03C0) { decomp::SEH_LocalizeTextMessage(ctx); }
