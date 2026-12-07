// The command buffers: the console's command text run a line at a time (Cbuf_Execute), the second buffer that the
// game fills for the server side and its line runner.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx as the game leaves them, the 4 KB line
// buffers sit in the game's frames, and calls are made at the game's stack depth with the game's return addresses.
#include "decomp/decomp.h"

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

uint32_t R32(uint32_t a) { return kernel::R32(a); }
void W32(uint32_t a, uint32_t v) { kernel::W32(a, v); }
uint8_t R8(uint32_t a) { return kernel::G<uint8_t>(a); }
void W8(uint32_t a, uint8_t v) { kernel::G<uint8_t>(a) = v; }

constexpr uint32_t kChkStk = 0x001F0FB0;   // _chkstk
constexpr uint32_t kMemmove = 0x001EF0C0;  // memmove(dst, src, n)

// push ebp; mov ebp, esp; and esp, -8; _chkstk(0x1000); push ebx; push ebp; push esi; push edi: what the probe
// leaves (its return address at both ends of the 4 KB, ecx saved under the aligned top, eax its return address),
// the registers pushed; esp at the last push, ebp at the frame. Returns the 4 KB line buffer (esp + 0x10)
uint32_t LineFrame(X86Context& c, uint32_t probe_ret) {
    const uint32_t frame = c.esp - 4;
    W32(frame, c.ebp);
    c.ebp = frame;
    const uint32_t aligned = frame & ~7u;
    W32(aligned - 4, probe_ret);
    W32(aligned - 8, c.ecx);
    const uint32_t low = aligned - 0x1000;
    W32(low - 4, probe_ret);
    c.eax = probe_ret;
    W32(low - 4, c.ebx);
    W32(low - 8, c.ebp);
    W32(low - 12, c.esi);
    W32(low - 16, c.edi);
    c.esp = low - 16;
    return low;
}

// pop edi; pop esi; pop ebp; pop ebx; mov esp, ebp; pop ebp; ret
void LineFrameEnd(X86Context& c) {
    c.edi = R32(c.esp);
    c.esi = R32(c.esp + 4);
    const uint32_t frame = R32(c.esp + 8);
    c.ebx = R32(c.esp + 12);
    c.ebp = R32(frame);
    c.esp = frame + 8;
}

// the next line of a command buffer (text at ebp, edx bytes): up to the first ';' outside quotes or line end (at
// most 0xfff bytes), copied into buf as a C string; the rest moved to the buffer's start, its size written to
// `cursize`. ebx counts the quotes from the value it has (the scan's register)
void TakeLine(X86Context& c, uint32_t buf, uint32_t cursize, uint32_t memmove_ret, bool server) {
    c.eax = 0;
    if (int32_t(c.edx) > 0) {
        do {
            const uint8_t ch = R8(c.eax + c.ebp);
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
    for (uint32_t i = 0; i < c.eax; i++) W8(buf + i, R8(c.ebp + i));
    c.esi = c.ebp + c.eax;
    c.edi = buf + c.eax;
    c.ecx = 0;
    if (!server) c.ebx = 0;
    W8(buf + c.eax, 0);
    if (c.eax == c.edx) {
        W32(cursize, 0);
        return;
    }
    c.eax++;
    c.edx -= c.eax;
    c.eax += c.ebp;
    W32(cursize, c.edx);
    Raw(kMemmove, {c.ebp, c.eax, c.edx}, memmove_ret);
}

}  // namespace

// Cbuf_Execute: while the command buffer (text 0x929c10, size 0x929c18) holds text, its next line is taken off and
// run by Cmd_ExecuteString (0x2b1eb0, eax the line). Nothing runs while the server runs (com_sv_running, 0x93fcf0,
// +0x20) with 0x92f548 set
void Cbuf_Execute(X86Context& c) {
    const uint32_t buf = LineFrame(c, 0x002BA760);
    c.eax = R32(0x0093FCF0);
    c.ebx = 0;
    if (!(c.eax != 0 && R32(c.eax + 0x20) != 0 && R32(0x0092F548) != 0)) {
        c.edx = R32(0x00929C18);
        while (c.edx != 0) {
            c.ebp = R32(0x00929C10);
            TakeLine(c, buf, 0x00929C18, 0x002BA809, false);
            c.eax = buf;
            Raw(0x002B1EB0, {}, 0x002BA815);
            c.edx = R32(0x00929C18);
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
    W32(c.esp, 0);
    c.eax = text;
    W32(0x00927F50, text);
    Raw(0x002AA8B0, {}, 0x002C614F);
    c.eax = R32(0x00934248);
    c.esp = esp0;
    if (c.eax == 0) {
        c.esp = esp0 + 4;
        return;
    }
    const uint32_t esi0 = c.esi, edi0 = c.edi;
    W32(esp0 - 4, c.esi);
    W32(esp0 - 8, c.edi);
    c.esp = esp0 - 8;
    auto done = [&]() {
        c.esi = esi0;
        c.edi = edi0;
        c.esp = esp0 + 4;
    };
    c.eax = R32(0x00929B04);
    c.edi = 0x00929B04;
    if (c.eax != 0) {
        do {
            c.ecx = R32(0x0092DF90);
            c.esi = R32(c.edi);
            c.eax = R32(c.esi + 4);
            if (c.ecx != 0 && c.eax != 0) {
                Raw(0x000441C0, {c.ecx, c.eax, 0x1869F}, 0x002C618F);
                if (c.eax == 0) {
                    // found: to the front of the list, its function run (a command without one goes on as below)
                    c.eax = R32(c.esi);
                    W32(c.edi, c.eax);
                    c.ecx = R32(0x00929B04);
                    W32(c.esi, c.ecx);
                    W32(0x00929B04, c.esi);
                    c.esi = R32(c.esi + 8);
                    if (c.esi != 0) {
                        Raw(c.esi, {}, 0x002C6205);
                        done();
                        return;
                    }
                    break;
                }
            }
            c.edi = c.esi;
        } while (R32(c.esi) != 0);
    }
    c.eax = R32(0x00934248) != 0 ? R32(0x0092DF90) : 0x0082DFEB;
    Raw(0x00299710, {c.eax}, 0x002C61B6);
    if (c.eax != 0) {
        c.ecx = R32(0x00934248);
        if (c.ecx != 1) {
            c.ecx = c.ecx > 1 ? R32(0x0092DF94) : 0x0082DFEB;
            c.edx = R32(c.eax);
            Raw(0x0029C030, {c.edx, c.ecx, 0}, 0x002C61E4);
        }
        done();
        return;
    }
    c.eax = R32(0x00947704);
    if (c.eax != 0) {
        c.ecx = R32(c.eax + 0x20);
        if (c.ecx != 0) {
            c.edx = R32(0x0093F7F8);
            if (c.edx != 0) {
                Raw(0x002A84E0, {2}, 0x002C6229);
                if (c.eax != 0) {
                    done();
                    return;
                }
            }
        }
    }
    c.eax = R32(0x0093FCF0);
    if (c.eax != 0) {
        c.ecx = R32(c.eax + 0x20);
        if (c.ecx != 0 && R32(0x00964CD4) == 2) {
            c.edx = R32(0x0095F50C);
            Raw(0x002A84E0, {0x0C}, 0x002C6256);
            if (c.eax != 0) {
                done();
                return;
            }
        }
    }
    c.ecx = R32(0x00934248);
    if (c.ecx == 0) {
        c.eax = 0x0082DFEB;
    } else {
        c.eax = R32(0x0092DF90);
        if (R8(c.eax) == 0x2D) {
            done();
            return;
        }
    }
    c.edx = R32(0x0092BDF0);
    if (c.edx != 0 && R8(c.eax) != 0x2B) {
        Raw(0x002AB8D0, {int32_t(c.ecx) > 1 ? text : c.eax}, int32_t(c.ecx) > 1 ? 0x002C6292 : 0x002C629E);
    }
    done();
}

// Cbuf_ExecuteServer: while the server command buffer (text 0x935328, size 0x935330) holds text and no wait is
// pending (0x929bfc, counted down by one instead), its next line is taken off and run by Cmd_ExecuteServerString;
// then the console's buffer runs (Cbuf_Execute)
void Cbuf_ExecuteServer(X86Context& c) {
    c.edx = R32(0x00935330);
    const uint32_t buf = LineFrame(c, 0x002C62C0);
    if (c.edx != 0) {
        for (;;) {
            c.eax = R32(0x00929BFC);
            if (c.eax != 0) {
                W32(0x00929BFC, c.eax - 1);
                break;
            }
            c.ebp = R32(0x00935328);
            c.ebx = 0;
            TakeLine(c, buf, 0x00935330, 0x002C6359, true);
            c.ebx = buf;
            Raw(0x002C6140, {}, 0x002C6365);
            c.edx = R32(0x00935330);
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

}  // namespace decomp

DECOMP_FUNC(002BA750) {
    decomp::Cbuf_Execute(ctx);
}
DECOMP_FUNC(002C6140) {
    decomp::Cmd_ExecuteServerString(ctx);
}
DECOMP_FUNC(002C62B0) {
    decomp::Cbuf_ExecuteServer(ctx);
}
