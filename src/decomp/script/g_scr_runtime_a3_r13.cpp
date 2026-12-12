// script / g_scr_runtime, agent 3 round 13: the script runtime's container helpers (a vector of 0x1C-byte elements'
// resize and push back, the hash map's insert) at 0x1E59F0-0x1E6A00.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game: callers and callees see the registers, the guest stack and the SEH frames (fs:[0]) as
// the game leaves them. Checked with hand-built vectors and hash maps (tools/decomp/tests/a3_n13.h) and autotest.py.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// DynArray_Reserve28 (001E59F0): a vector of 0x1C-byte elements (two strings and three words) resized to the first
// argument (ret 8): grown in place with default elements (0x45BCD0) or shrunk destroying the tail (0x11D640 on both
// strings) while it fits the capacity, else moved into a new block of the second argument's capacity (0x45C120: the
// elements copied, the old ones destroyed and the old block freed)
void DynArray_Reserve28(X86Context& c) {
    // a C++ throw out of a callee resumes in the game's handler (X86Resume), as in the translated code
    const uint32_t x86_frame = c.esp;
    try {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001E59F0 push 0xFFFFFFFF
    c.eax = R32(c.fs_base);  // 001E59F2 mov eax, fs:[0x00000000]
    Push(c, 0x372277u);  // 001E59F8 push 0x372277
    Push(c, c.eax);  // 001E59FD push eax
    W32(c.fs_base, c.esp);  // 001E59FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 001E5A05 sub esp, 0x08
    Push(c, c.ebx);  // 001E5A08 push ebx
    Push(c, c.ebp);  // 001E5A09 push ebp
    Push(c, c.esi);  // 001E5A0A push esi
    c.esi = R32(c.esp + 0x24u);  // 001E5A0B mov esi, [esp+0x24]
    c.ebx = c.ecx;  // 001E5A0F mov ebx, ecx
    ua = c.esi; ub = R32(c.ebx + 0x4u);
    Push(c, c.edi);  // 001E5A14 push edi
    if (ua > ub) goto loc_001E5AC0;  // 001E5A15 jnbe 0x001E5AC0
    c.eax = R32(c.ebx + 0x8u);  // 001E5A1B mov eax, [ebx+0x08]
    if (c.esi <= c.eax) goto loc_001E5A6F;  // 001E5A20 jbe 0x001E5A6F
    c.ecx = R32(c.ebx);  // 001E5A22 mov ecx, [ebx]
    c.eax = c.eax * 0x1Cu;  // 001E5A24 imul eax, eax, 0x1C
    c.esi = c.esi * 0x1Cu;  // 001E5A27 imul esi, esi, 0x1C
    c.eax = c.eax + c.ecx;  // 001E5A2A add eax, ecx
    c.edi = c.eax;  // 001E5A2C mov edi, eax
    c.esi = c.esi + c.ecx;  // 001E5A2E add esi, ecx
    ua = c.edi; ub = c.esi;
    W32(c.esp + 0x2Cu, c.edi);  // 001E5A32 mov [esp+0x2C], edi
    if (ua == ub) goto loc_001E5AB7;  // 001E5A36 jz 0x001E5AB7
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 001E5A3C or ebp, 0xFFFFFFFF
loc_001E5A40:
    W32(c.esp + 0x14u, c.edi);  // 001E5A40 mov [esp+0x14], edi
    ua = c.edi;
    W32(c.esp + 0x20u, 0x0u);  // 001E5A46 mov dword ptr [esp+0x20], 0x00
    if (ua != 0) {  // 001E5A4E jz 0x001E5A57
        c.ecx = c.edi;  // 001E5A50 mov ecx, edi
        CallAt(c, 0x0045BCD0, 0x001E5A57);  // 001E5A52 call 0x0045BCD0
    }
    c.edi = c.edi + 0x1Cu;  // 001E5A57 add edi, 0x1C
    ua = c.edi; ub = c.esi;
    W32(c.esp + 0x20u, c.ebp);  // 001E5A5C mov [esp+0x20], ebp
    W32(c.esp + 0x2Cu, c.edi);  // 001E5A60 mov [esp+0x2C], edi
    if (ua != ub) goto loc_001E5A40;  // 001E5A64 jnz 0x001E5A40
    c.esi = R32(c.esp + 0x28u);  // 001E5A66 mov esi, [esp+0x28]
    goto loc_001E5BA3;  // 001E5A6A jmp 0x001E5BA3
loc_001E5A6F:
    if (c.esi >= c.eax) goto loc_001E5BA3;  // 001E5A6F jnb 0x001E5BA3 (the flags of the compare at 001E5A1E)
    c.ecx = R32(c.ebx);  // 001E5A75 mov ecx, [ebx]
    c.eax = c.eax * 0x1Cu;  // 001E5A77 imul eax, eax, 0x1C
    c.esi = c.esi * 0x1Cu;  // 001E5A7A imul esi, esi, 0x1C
    c.eax = c.eax + c.ecx;  // 001E5A7D add eax, ecx
    c.esi = c.esi + c.ecx;  // 001E5A7F add esi, ecx
    c.edi = c.eax;  // 001E5A81 mov edi, eax
    ua = c.esi; ub = c.edi;
    W32(c.esp + 0x2Cu, c.esi);  // 001E5A85 mov [esp+0x2C], esi
    if (ua == ub) goto loc_001E5AB7;  // 001E5A89 jz 0x001E5AB7
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 001E5A8B or ebp, 0xFFFFFFFF
    c.edi = c.edi;  // 001E5A8E mov edi, edi
loc_001E5A90:
    c.ecx = c.esi + 0xCu;  // 001E5A90 lea ecx, [esi+0x0C]
    W32(c.esp + 0x20u, 0x1u);  // 001E5A93 mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D640, 0x001E5AA0);  // 001E5A9B call 0x0011D640
    c.ecx = c.esi + 0x4u;  // 001E5AA0 lea ecx, [esi+0x04]
    W32(c.esp + 0x20u, c.ebp);  // 001E5AA3 mov [esp+0x20], ebp
    CallAt(c, 0x0011D640, 0x001E5AAC);  // 001E5AA7 call 0x0011D640
    c.esi = c.esi + 0x1Cu;  // 001E5AAC add esi, 0x1C
    ua = c.esi; ub = c.edi;
    W32(c.esp + 0x2Cu, c.esi);  // 001E5AB1 mov [esp+0x2C], esi
    if (ua != ub) goto loc_001E5A90;  // 001E5AB5 jnz 0x001E5A90
loc_001E5AB7:
    c.esi = R32(c.esp + 0x28u);  // 001E5AB7 mov esi, [esp+0x28]
    goto loc_001E5BA3;  // 001E5ABB jmp 0x001E5BA3
loc_001E5AC0:
    c.eax = R32(c.esp + 0x2Cu);  // 001E5AC0 mov eax, [esp+0x2C]
    Push(c, c.eax);  // 001E5AC4 push eax
    c.ecx = c.ebx;  // 001E5AC5 mov ecx, ebx
    CallAt(c, 0x0045C120, 0x001E5ACC);  // 001E5AC7 call 0x0045C120
    c.ebp = 0xFFFFFFF8u;  // 001E5ACC mov ebp, 0xFFFFFFF8
    W32(c.esp + 0x14u, c.eax);  // 001E5AD1 mov [esp+0x14], eax
    W32(c.esp + 0x10u, 0x0u);  // 001E5AD5 mov dword ptr [esp+0x10], 0x00
    c.edi = c.eax + 0x8u;  // 001E5ADD lea edi, [eax+0x08]
    c.ebp = c.ebp - c.eax;  // 001E5AE0 sub ebp, eax
loc_001E5AE2:
    c.eax = R32(c.ebx + 0x8u);  // 001E5AE2 mov eax, [ebx+0x08]
    c.ecx = R32(c.esp + 0x10u);  // 001E5AE5 mov ecx, [esp+0x10]
    if (c.eax >= c.esi) c.eax = c.esi;  // 001E5AEB cmovnb eax, esi
    if (c.ecx < c.eax) {  // 001E5AF0 jnb 0x001E5B3A
        c.ecx = R32(c.ebx);  // 001E5AF2 mov ecx, [ebx]
        c.esi = c.edi + c.ebp * 1;  // 001E5AF4 lea esi, [edi+ebp*1]
        c.esi = c.esi + c.ecx;  // 001E5AF7 add esi, ecx
        c.ecx = R32(c.esi);  // 001E5AF9 mov ecx, [esi]
        c.edx = c.esi + 0x4u;  // 001E5AFB lea edx, [esi+0x04]
        W32(c.edi - 0x8u, c.ecx);  // 001E5AFE mov [edi-0x08], ecx
        Push(c, c.edx);  // 001E5B01 push edx
        c.ecx = c.edi - 0x4u;  // 001E5B02 lea ecx, [edi-0x04]
        CallAt(c, 0x0011D600, 0x001E5B0A);  // 001E5B05 call 0x0011D600
        c.eax = R32(c.esi + 0x8u);  // 001E5B0A mov eax, [esi+0x08]
        c.ecx = c.esi + 0xCu;  // 001E5B0D lea ecx, [esi+0x0C]
        Push(c, c.ecx);  // 001E5B10 push ecx
        c.ecx = c.edi + 0x4u;  // 001E5B11 lea ecx, [edi+0x04]
        W32(c.edi, c.eax);  // 001E5B14 mov [edi], eax
        CallAt(c, 0x0011D600, 0x001E5B1B);  // 001E5B16 call 0x0011D600
        c.edx = R32(c.esi + 0x10u);  // 001E5B1B mov edx, [esi+0x10]
        W32(c.edi + 0x8u, c.edx);  // 001E5B1E mov [edi+0x08], edx
        c.eax = R32(c.esi + 0x14u);  // 001E5B21 mov eax, [esi+0x14]
        W32(c.edi + 0xCu, c.eax);  // 001E5B24 mov [edi+0x0C], eax
        c.ecx = R32(c.esi + 0x18u);  // 001E5B27 mov ecx, [esi+0x18]
        c.esi = R32(c.esp + 0x28u);  // 001E5B2A mov esi, [esp+0x28]
        W32(c.edi + 0x10u, c.ecx);  // 001E5B2E mov [edi+0x10], ecx
        W32(c.esp + 0x10u, R32(c.esp + 0x10u) + 1u);  // 001E5B31 inc [esp+0x10]
        c.edi = c.edi + 0x1Cu;  // 001E5B35 add edi, 0x1C
        goto loc_001E5AE2;  // 001E5B38 jmp 0x001E5AE2
    }
    c.eax = R32(c.ebx);  // 001E5B3A mov eax, [ebx]
    if (c.eax == 0) goto loc_001E5B96;  // 001E5B3E jz 0x001E5B96
    c.edi = R32(c.ebx + 0x8u);  // 001E5B40 mov edi, [ebx+0x08]
    c.edi = c.edi * 0x1Cu;  // 001E5B43 imul edi, edi, 0x1C
    c.esi = c.eax;  // 001E5B46 mov esi, eax
    c.edi = c.edi + c.esi;  // 001E5B48 add edi, esi
    ua = c.esi; ub = c.edi;
    W32(c.esp + 0x10u, c.esi);  // 001E5B4C mov [esp+0x10], esi
    if (ua == ub) goto loc_001E5B87;  // 001E5B50 jz 0x001E5B87
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 001E5B52 or ebp, 0xFFFFFFFF
    goto loc_001E5B60;  // 001E5B55 jmp 0x001E5B60
loc_001E5B60:
    c.ecx = c.esi + 0xCu;  // 001E5B60 lea ecx, [esi+0x0C]
    W32(c.esp + 0x20u, 0x2u);  // 001E5B63 mov dword ptr [esp+0x20], 0x02
    CallAt(c, 0x0011D640, 0x001E5B70);  // 001E5B6B call 0x0011D640
    c.ecx = c.esi + 0x4u;  // 001E5B70 lea ecx, [esi+0x04]
    W32(c.esp + 0x20u, c.ebp);  // 001E5B73 mov [esp+0x20], ebp
    CallAt(c, 0x0011D640, 0x001E5B7C);  // 001E5B77 call 0x0011D640
    c.esi = c.esi + 0x1Cu;  // 001E5B7C add esi, 0x1C
    ua = c.esi; ub = c.edi;
    W32(c.esp + 0x10u, c.esi);  // 001E5B81 mov [esp+0x10], esi
    if (ua != ub) goto loc_001E5B60;  // 001E5B85 jnz 0x001E5B60
loc_001E5B87:
    c.edx = R32(c.ebx);  // 001E5B87 mov edx, [ebx]
    Push(c, c.edx);  // 001E5B89 push edx
    CallAt(c, 0x002F5E10, 0x001E5B8F);  // 001E5B8A call 0x002F5E10
    c.esi = R32(c.esp + 0x2Cu);  // 001E5B8F mov esi, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 001E5B93 add esp, 0x04
loc_001E5B96:
    c.eax = R32(c.esp + 0x14u);  // 001E5B96 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x2Cu);  // 001E5B9A mov ecx, [esp+0x2C]
    W32(c.ebx, c.eax);  // 001E5B9E mov [ebx], eax
    W32(c.ebx + 0x4u, c.ecx);  // 001E5BA0 mov [ebx+0x04], ecx
loc_001E5BA3:
    c.ecx = R32(c.esp + 0x18u);  // 001E5BA3 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 001E5BA7 pop edi
    W32(c.ebx + 0x8u, c.esi);  // 001E5BA8 mov [ebx+0x08], esi
    c.esi = Pop(c);  // 001E5BAB pop esi
    c.ebp = Pop(c);  // 001E5BAC pop ebp
    c.ebx = Pop(c);  // 001E5BAD pop ebx
    W32(c.fs_base, c.ecx);  // 001E5BAE mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 001E5BB5 add esp, 0x14
    return Ret(c, 0x8);  // 001E5BB8 ret 0x08
    } catch (const X86Resume& r) {
        if (r.esp >= x86_frame) throw;
        x86_resume(c, kernel::g_base, r);
    }
}

// DynArray_PushBack28 (001E5BC0): a copy of the 0x1C-byte element in the argument appended to the vector in ecx (ret
// 4); when full, the vector first moved into a block four elements larger (0x1E58A0), the old elements destroyed
// (0x458FD0) and their block freed
void DynArray_PushBack28(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 001E5BC0 sub esp, 0x0C
    Push(c, c.ebx);  // 001E5BC3 push ebx
    c.ebx = c.ecx;  // 001E5BC4 mov ebx, ecx
    c.eax = R32(c.ebx + 0x8u);  // 001E5BC6 mov eax, [ebx+0x08]
    ua = c.eax; ub = R32(c.ebx + 0x4u);
    Push(c, c.esi);  // 001E5BCC push esi
    Push(c, c.edi);  // 001E5BCD push edi
    if (ua < ub) goto loc_001E5C89;  // 001E5BCE jb 0x001E5C89
    c.ecx = c.eax + 0x4u;  // 001E5BD4 lea ecx, [eax+0x04]
    Push(c, c.ebp);  // 001E5BD7 push ebp
    c.eax = c.eax + 1u;  // 001E5BD8 inc eax
    Push(c, c.eax);  // 001E5BD9 push eax
    W32(c.esp + 0x1Cu, c.ecx);  // 001E5BDA mov [esp+0x1C], ecx
    Push(c, c.ecx);  // 001E5BDE push ecx
    c.ecx = c.ebx;  // 001E5BDF mov ecx, ebx
    CallAt(c, 0x001E58A0, 0x001E5BE6);  // 001E5BE1 call 0x001E58A0
    c.ecx = R32(c.ebx + 0x8u);  // 001E5BE6 mov ecx, [ebx+0x08]
    c.ebp = 0u;  // 001E5BE9 xor ebp, ebp
    ua = c.ecx;
    W32(c.esp + 0x10u, c.eax);  // 001E5BED mov [esp+0x10], eax
    if (int32_t(ua) == 0) goto loc_001E5C50;  // 001E5BF1 jbe 0x001E5C50
    c.esi = 0xFFFFFFF8u;  // 001E5BF3 mov esi, 0xFFFFFFF8
    c.esi = c.esi - c.eax;  // 001E5BF8 sub esi, eax
    c.edi = c.eax + 0x8u;  // 001E5BFA lea edi, [eax+0x08]
    W32(c.esp + 0x14u, c.esi);  // 001E5BFD mov [esp+0x14], esi
    goto loc_001E5C07;  // 001E5C01 jmp 0x001E5C07
loc_001E5C03:
    c.esi = R32(c.esp + 0x14u);  // 001E5C03 mov esi, [esp+0x14]
loc_001E5C07:
    c.eax = R32(c.ebx);  // 001E5C07 mov eax, [ebx]
    c.esi = c.esi + c.edi;  // 001E5C09 add esi, edi
    c.esi = c.esi + c.eax;  // 001E5C0B add esi, eax
    c.eax = R32(c.esi);  // 001E5C0D mov eax, [esi]
    c.ecx = c.esi + 0x4u;  // 001E5C0F lea ecx, [esi+0x04]
    Push(c, c.ecx);  // 001E5C12 push ecx
    c.ecx = c.edi - 0x4u;  // 001E5C13 lea ecx, [edi-0x04]
    W32(c.edi - 0x8u, c.eax);  // 001E5C16 mov [edi-0x08], eax
    CallAt(c, 0x0011D600, 0x001E5C1E);  // 001E5C19 call 0x0011D600
    c.edx = R32(c.esi + 0x8u);  // 001E5C1E mov edx, [esi+0x08]
    c.eax = c.esi + 0xCu;  // 001E5C21 lea eax, [esi+0x0C]
    Push(c, c.eax);  // 001E5C24 push eax
    c.ecx = c.edi + 0x4u;  // 001E5C25 lea ecx, [edi+0x04]
    W32(c.edi, c.edx);  // 001E5C28 mov [edi], edx
    CallAt(c, 0x0011D600, 0x001E5C2F);  // 001E5C2A call 0x0011D600
    c.ecx = R32(c.esi + 0x10u);  // 001E5C2F mov ecx, [esi+0x10]
    W32(c.edi + 0x8u, c.ecx);  // 001E5C32 mov [edi+0x08], ecx
    c.edx = R32(c.esi + 0x14u);  // 001E5C35 mov edx, [esi+0x14]
    W32(c.edi + 0xCu, c.edx);  // 001E5C38 mov [edi+0x0C], edx
    c.eax = R32(c.esi + 0x18u);  // 001E5C3B mov eax, [esi+0x18]
    W32(c.edi + 0x10u, c.eax);  // 001E5C3E mov [edi+0x10], eax
    c.eax = R32(c.ebx + 0x8u);  // 001E5C41 mov eax, [ebx+0x08]
    c.ebp = c.ebp + 1u;  // 001E5C44 inc ebp
    c.edi = c.edi + 0x1Cu;  // 001E5C45 add edi, 0x1C
    if (c.ebp < c.eax) goto loc_001E5C03;  // 001E5C4A jb 0x001E5C03
    c.eax = R32(c.esp + 0x10u);  // 001E5C4C mov eax, [esp+0x10]
loc_001E5C50:
    c.esi = R32(c.ebx);  // 001E5C50 mov esi, [ebx]
    ua = c.esi;
    c.ebp = Pop(c);  // 001E5C54 pop ebp
    if (ua == 0) goto loc_001E5C80;  // 001E5C55 jz 0x001E5C80
    c.edi = R32(c.ebx + 0x8u);  // 001E5C57 mov edi, [ebx+0x08]
    c.edi = c.edi * 0x1Cu;  // 001E5C5A imul edi, edi, 0x1C
    c.edi = c.edi + c.esi;  // 001E5C5D add edi, esi
    if (c.esi == c.edi) goto loc_001E5C71;  // 001E5C61 jz 0x001E5C71
loc_001E5C63:
    c.ecx = c.esi;  // 001E5C63 mov ecx, esi
    CallAt(c, 0x00458FD0, 0x001E5C6A);  // 001E5C65 call 0x00458FD0
    c.esi = c.esi + 0x1Cu;  // 001E5C6A add esi, 0x1C
    if (c.esi != c.edi) goto loc_001E5C63;  // 001E5C6F jnz 0x001E5C63
loc_001E5C71:
    c.ecx = R32(c.ebx);  // 001E5C71 mov ecx, [ebx]
    Push(c, c.ecx);  // 001E5C73 push ecx
    CallAt(c, 0x002F5E10, 0x001E5C79);  // 001E5C74 call 0x002F5E10
    c.eax = R32(c.esp + 0x10u);  // 001E5C79 mov eax, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 001E5C7D add esp, 0x04
loc_001E5C80:
    c.edx = R32(c.esp + 0x14u);  // 001E5C80 mov edx, [esp+0x14]
    W32(c.ebx, c.eax);  // 001E5C84 mov [ebx], eax
    W32(c.ebx + 0x4u, c.edx);  // 001E5C86 mov [ebx+0x04], edx
loc_001E5C89:
    c.eax = R32(c.ebx + 0x8u);  // 001E5C89 mov eax, [ebx+0x08]
    c.edi = R32(c.ebx);  // 001E5C8C mov edi, [ebx]
    c.esi = c.eax;  // 001E5C8E mov esi, eax
    c.esi = c.esi * 0x1Cu;  // 001E5C90 imul esi, esi, 0x1C
    c.esi = c.esi + c.edi;  // 001E5C93 add esi, edi
    c.edi = R32(c.esp + 0x1Cu);  // 001E5C95 mov edi, [esp+0x1C]
    c.eax = c.eax + 1u;  // 001E5C99 inc eax
    W32(c.ebx + 0x8u, c.eax);  // 001E5C9A mov [ebx+0x08], eax
    c.eax = R32(c.edi);  // 001E5C9D mov eax, [edi]
    c.ecx = c.edi + 0x4u;  // 001E5C9F lea ecx, [edi+0x04]
    Push(c, c.ecx);  // 001E5CA2 push ecx
    c.ecx = c.esi + 0x4u;  // 001E5CA3 lea ecx, [esi+0x04]
    W32(c.esi, c.eax);  // 001E5CA6 mov [esi], eax
    CallAt(c, 0x0011D600, 0x001E5CAD);  // 001E5CA8 call 0x0011D600
    c.edx = R32(c.edi + 0x8u);  // 001E5CAD mov edx, [edi+0x08]
    c.eax = c.edi + 0xCu;  // 001E5CB0 lea eax, [edi+0x0C]
    Push(c, c.eax);  // 001E5CB3 push eax
    c.ecx = c.esi + 0xCu;  // 001E5CB4 lea ecx, [esi+0x0C]
    W32(c.esi + 0x8u, c.edx);  // 001E5CB7 mov [esi+0x08], edx
    CallAt(c, 0x0011D600, 0x001E5CBF);  // 001E5CBA call 0x0011D600
    c.ecx = R32(c.edi + 0x10u);  // 001E5CBF mov ecx, [edi+0x10]
    W32(c.esi + 0x10u, c.ecx);  // 001E5CC2 mov [esi+0x10], ecx
    c.edx = R32(c.edi + 0x14u);  // 001E5CC5 mov edx, [edi+0x14]
    W32(c.esi + 0x14u, c.edx);  // 001E5CC8 mov [esi+0x14], edx
    c.eax = R32(c.edi + 0x18u);  // 001E5CCB mov eax, [edi+0x18]
    c.edi = Pop(c);  // 001E5CCE pop edi
    W32(c.esi + 0x18u, c.eax);  // 001E5CCF mov [esi+0x18], eax
    c.esi = Pop(c);  // 001E5CD2 pop esi
    c.ebx = Pop(c);  // 001E5CD3 pop ebx
    c.esp = c.esp + 0xCu;  // 001E5CD4 add esp, 0x0C
    return Ret(c, 0x4);  // 001E5CD7 ret 0x04
}

// HashMap_Insert_11 (001E6A00): inserts the entry the second argument points to (its key first) into the hash map in
// ecx (ret 8): when the entries pass four per bucket the table grows by one bucket (0x1E6760 when its vector is full)
// and the bucket being split is relinked; then the key's bucket (key ^ 0xDEADBEEF masked) is walked from its end: an
// equal key returns that node and false in the pair at the first argument, else a new node (0x1E63D0) is linked in
// before the first larger key and returned with true
void HashMap_Insert_11(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 001E6A00 push ecx
    Push(c, c.ebx);  // 001E6A01 push ebx
    Push(c, c.ebp);  // 001E6A02 push ebp
    Push(c, c.esi);  // 001E6A03 push esi
    c.esi = c.ecx;  // 001E6A04 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 001E6A06 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 001E6A09 push edi
    c.edi = R32(c.esi + 0x24u);  // 001E6A0A mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 001E6A0D shr eax, 0x02
    if (c.edi > c.eax) goto loc_001E6B69;  // 001E6A12 jnbe 0x001E6B69
    c.edx = R32(c.esi + 0x14u);  // 001E6A18 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 001E6A1D lea ecx, [esi+0x10]
    if (ua == 0) {  // 001E6A20 jnz 0x001E6A26
        c.eax = 0u;  // 001E6A22 xor eax, eax
        goto loc_001E6A2E;  // 001E6A24 jmp 0x001E6A2E
    }
    c.eax = R32(c.ecx + 0x8u);  // 001E6A26 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 001E6A29 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 001E6A2B sar eax, 0x02
loc_001E6A2E:
    c.eax = c.eax - 1u;  // 001E6A2E dec eax
    if (c.eax > c.edi) goto loc_001E6A5C;  // 001E6A31 jnbe 0x001E6A5C
    c.edx = R32(c.ecx + 0x4u);  // 001E6A33 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 001E6A38 jnz 0x001E6A3E
        c.eax = 0u;  // 001E6A3A xor eax, eax
        goto loc_001E6A46;  // 001E6A3C jmp 0x001E6A46
    }
    c.eax = R32(c.ecx + 0x8u);  // 001E6A3E mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 001E6A41 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 001E6A43 sar eax, 0x02
loc_001E6A46:
    c.edx = R32(c.esi + 0x8u);  // 001E6A46 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 001E6A49 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 001E6A4D mov [esi+0x20], eax
    Push(c, c.edx);  // 001E6A50 push edx
    c.eax = c.eax + 0x2u;  // 001E6A51 add eax, 0x02
    Push(c, c.eax);  // 001E6A54 push eax
    CallAt(c, 0x001E6760, 0x001E6A5A);  // 001E6A55 call 0x001E6760
    goto loc_001E6A6A;  // 001E6A5A jmp 0x001E6A6A
loc_001E6A5C:
    c.eax = R32(c.esi + 0x20u);  // 001E6A5C mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_001E6A6A;  // 001E6A61 jnb 0x001E6A6A
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 001E6A63 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 001E6A67 mov [esi+0x20], ecx
loc_001E6A6A:
    c.eax = R32(c.esi + 0x20u);  // 001E6A6A mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 001E6A6D mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 001E6A70 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 001E6A73 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 001E6A75 sub edx, eax
    c.edx = c.edx - 1u;  // 001E6A77 dec edx
    c.ebx = c.edx * 4;  // 001E6A78 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 001E6A7F mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 001E6A82 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 001E6A88 mov [esp+0x10], edx
    if (ua == ub) goto loc_001E6B66;  // 001E6A8C jz 0x001E6B66
loc_001E6A92:
    c.eax = R32(c.edi + 0x8u);  // 001E6A92 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 001E6A95 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 001E6A98 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 001E6A9D and eax, ebp
    if (c.eax == c.edx) {  // 001E6AA1 jnz 0x001E6AAA
        c.edi = R32(c.edi);  // 001E6AA3 mov edi, [edi]
        goto loc_001E6B4C;  // 001E6AA5 jmp 0x001E6B4C
    }
    c.ebp = R32(c.edi);  // 001E6AAA mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_001E6B22;  // 001E6AAF jz 0x001E6B22
    c.ecx = R32(c.esi + 0x14u);  // 001E6AB1 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 001E6AB4 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 001E6AB8 mov eax, edx
    if (ua != ub) goto loc_001E6ADA;  // 001E6ABA jnz 0x001E6ADA
    c.esp = c.esp;  // 001E6ABC lea esp, [esp]
loc_001E6AC0:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 001E6AC2 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 001E6AC5 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 001E6AC8 mov [ecx], ebp
    if (ua == 0) goto loc_001E6ADA;  // 001E6ACA jz 0x001E6ADA
    c.ecx = R32(c.esi + 0x14u);  // 001E6ACC mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 001E6ACF dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 001E6AD0 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 001E6AD5 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_001E6AC0;  // 001E6AD8 jz 0x001E6AC0
loc_001E6ADA:
    c.ebx = R32(c.esi + 0x8u);  // 001E6ADA mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 001E6ADD lea ecx, [esi+0x04]
    // 001E6AE0 cmp ecx, ecx / jz 0x001E6AEF: always taken (the list's size change by 0 at 001E6AE4 is never called)
    c.eax = R32(c.edi + 0x4u);  // 001E6AEF mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 001E6AF2 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 001E6AF4 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 001E6AF7 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 001E6AF9 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 001E6AFC mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 001E6AFE mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 001E6B01 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 001E6B04 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 001E6B07 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 001E6B0A mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 001E6B0D mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 001E6B10 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 001E6B13 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 001E6B16 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 001E6B19 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 001E6B1C lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 001E6B20 mov [ecx], eax
loc_001E6B22:
    c.eax = R32(c.esi + 0x24u);  // 001E6B22 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_001E6B45;  // 001E6B27 jnb 0x001E6B45
    c.esp = c.esp;  // 001E6B29 lea esp, [esp]
loc_001E6B30:
    c.ecx = R32(c.esi + 0x14u);  // 001E6B30 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 001E6B33 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 001E6B39 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_001E6B45;  // 001E6B3C jnz 0x001E6B45
    c.eax = c.eax - 1u;  // 001E6B3E dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 001E6B41 mov [ecx], edi
    if (ua < ub) goto loc_001E6B30;  // 001E6B43 jb 0x001E6B30
loc_001E6B45:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_001E6B66;  // 001E6B48 jz 0x001E6B66
    c.edi = c.ebp;  // 001E6B4A mov edi, ebp
loc_001E6B4C:
    c.eax = R32(c.esi + 0x14u);  // 001E6B4C mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 001E6B4F lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 001E6B56 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 001E6B5C lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_001E6A92;  // 001E6B60 jnz 0x001E6A92
loc_001E6B66:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 001E6B66 inc [esi+0x24]
loc_001E6B69:
    c.ebp = R32(c.esp + 0x1Cu);  // 001E6B69 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 001E6B6D mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 001E6B70 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 001E6B73 mov edi, [esi+0x24]
    c.eax = c.edx;  // 001E6B76 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 001E6B78 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 001E6B7D and eax, ecx
    if (c.edi <= c.eax) {  // 001E6B81 jnbe 0x001E6B8C
        c.ecx = c.ecx >> 1u;  // 001E6B83 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 001E6B85 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 001E6B88 sub edi, ecx
        c.eax = c.eax + c.edi;  // 001E6B8A add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 001E6B8C mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 001E6B8F lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 001E6B96 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 001E6B9A mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 001E6B9E lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_001E6BB9;  // 001E6BA3 jz 0x001E6BB9
loc_001E6BA5:
    c.edi = R32(c.edi + 0x4u);  // 001E6BA5 mov edi, [edi+0x04]
    if (int32_t(R32(c.edi + 0x8u)) <= int32_t(c.edx)) goto loc_001E6C29;  // 001E6BAB jle 0x001E6C29
    c.eax = R32(c.esi + 0x14u);  // 001E6BAD mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 001E6BB0 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 001E6BB3 add eax, ebx
    if (c.edi != c.ecx) goto loc_001E6BA5;  // 001E6BB7 jnz 0x001E6BA5
loc_001E6BB9:
    c.edx = R32(c.edi + 0x4u);  // 001E6BB9 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 001E6BBC push ebp
    Push(c, c.edx);  // 001E6BBD push edx
    c.ecx = c.esi + 0x4u;  // 001E6BBE lea ecx, [esi+0x04]
    Push(c, c.edi);  // 001E6BC1 push edi
    CallAt(c, 0x001E63D0, 0x001E6BC7);  // 001E6BC2 call 0x001E63D0
    Push(c, 0x1u);  // 001E6BC7 push 0x01
    c.ecx = c.esi + 0x4u;  // 001E6BC9 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 001E6BCC mov ebp, eax
    CallAt(c, 0x001E6470, 0x001E6BD3);  // 001E6BCE call 0x001E6470
    W32(c.edi + 0x4u, c.ebp);  // 001E6BD3 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 001E6BD6 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 001E6BD9 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 001E6BDB mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 001E6BDE mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 001E6BE1 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 001E6BE4 add eax, ebx
    if (c.edi != c.edx) goto loc_001E6C17;  // 001E6BE8 jnz 0x001E6C17
    c.ebx = c.ebx;  // 001E6BEA lea ebx, [ebx]
loc_001E6BF0:
    c.eax = R32(c.esi + 0x14u);  // 001E6BF0 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 001E6BF3 add eax, ebx
    W32(c.eax, c.ecx);  // 001E6BF5 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 001E6BF7 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_001E6C17;  // 001E6BFD jz 0x001E6C17
    c.eax = c.eax - 1u;  // 001E6BFF dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 001E6C00 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 001E6C04 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 001E6C0B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 001E6C0E mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 001E6C11 add eax, ebx
    if (c.edi == c.edx) goto loc_001E6BF0;  // 001E6C15 jz 0x001E6BF0
loc_001E6C17:
    c.eax = R32(c.esp + 0x18u);  // 001E6C17 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 001E6C1B pop edi
    c.esi = Pop(c);  // 001E6C1C pop esi
    c.ebp = Pop(c);  // 001E6C1D pop ebp
    W32(c.eax, c.ecx);  // 001E6C1E mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 001E6C20 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 001E6C24 pop ebx
    c.ecx = Pop(c);  // 001E6C25 pop ecx
    return Ret(c, 0x8);  // 001E6C26 ret 0x08
loc_001E6C29:
    if (int32_t(R32(c.edi + 0x8u)) >= int32_t(c.edx)) goto loc_001E6C2F;  // 001E6C29 jnl 0x001E6C2F (the flags of 001E6BA8)
    c.edi = R32(c.edi);  // 001E6C2B mov edi, [edi]
    goto loc_001E6BB9;  // 001E6C2D jmp 0x001E6BB9
loc_001E6C2F:
    c.eax = R32(c.esp + 0x18u);  // 001E6C2F mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 001E6C33 mov [eax], edi
    c.edi = Pop(c);  // 001E6C35 pop edi
    c.esi = Pop(c);  // 001E6C36 pop esi
    c.ebp = Pop(c);  // 001E6C37 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 001E6C38 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 001E6C3C pop ebx
    c.ecx = Pop(c);  // 001E6C3D pop ecx
    return Ret(c, 0x8);  // 001E6C3E ret 0x08
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(001E59F0) { decomp::DynArray_Reserve28(ctx); }
DECOMP_FUNC(001E5BC0) { decomp::DynArray_PushBack28(ctx); }
DECOMP_FUNC(001E6A00) { decomp::HashMap_Insert_11(ctx); }
