// script / script_string: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/regs.h"
#include "decomp/decomp.h"
#include <cmath>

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

// SL_AddRefIndex (002A86A0): the script string slot eax (0..1023, an error otherwise) of 0x964CE0 given a reference
// (0x11D600) (in: EAX)
void SL_AddRefIndex(X86Context& c) {
    if (int32_t(c.eax) >= 0) {
        if (int32_t(c.eax) < int32_t(0x400u)) goto loc_002A86BB;
    }
    Push(c, c.eax);
    Push(c, 0x832D34u);
    Push(c, 0x1u);
    CallAt(c, 0x002938F0, 0x002A86B8);
    c.esp = c.esp + 0xCu;
loc_002A86BB:
    c.eax = c.eax * 4 + 0x964CE0u;
    Push(c, c.eax);
    CallAt(c, 0x0011D600, 0x002A86C8);
    return Ret(c);
}

// SL_ConvertToString (002B8370): the text of script string eax (0x964CE0, +6), 0 when empty (in: EAX)
void SL_ConvertToString(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x964CE0u);
    if (c.eax != 0) {
        c.eax = c.eax + 0x6u;
        return Ret(c);
    }
    c.eax = 0u;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002A86A0) { decomp::SL_AddRefIndex(ctx); }
DECOMP_FUNC(002B8370) { decomp::SL_ConvertToString(ctx); }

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

uint8_t B(uint32_t addr) { return at<uint8_t>(addr, 0); }
}  // namespace

// a string (ecx) given a rep, no count taken; returns the string
uint32_t ScriptString_FromRep(uint32_t self, uint32_t rep) {
    at<uint32_t>(self, 0) = rep;
    return self;
}

// a string (ecx) made a copy of another: cleared first, then the other's rep shared; returns the string
uint32_t ScriptString_Copy(uint32_t self, uint32_t other) {
    at<uint32_t>(self, 0) = 0;
    const uint32_t rep = at<uint32_t>(other, 0);
    if (rep != 0) {
        at<uint32_t>(self, 0) = rep;
        at<uint32_t>(rep, 4) = at<uint32_t>(rep, 4) + 1;
    }
    return self;
}

// a rep (ecx) set up: the short (+0), the length (+2), one owner and a copy of the text (or no text); returns the rep
uint32_t ScriptStringRep_Init(uint32_t self, uint32_t first, uint32_t length, uint32_t text) {
    at<uint16_t>(self, 0) = uint16_t(first);
    at<uint16_t>(self, 4) = 1;
    at<uint16_t>(self, 2) = uint16_t(length);
    if (text == 0) {
        at<uint8_t>(self, 6) = 0;
        return self;
    }
    for (uint32_t i = 0;; i++) {
        const uint8_t c = B(text + i);
        at<uint8_t>(self + 6 + i, 0) = c;
        if (c == 0) break;
    }
    return self;
}

// a text appended to a rep (ecx): copied after its text ("(null)", 0x82350c, for none) and the given length added to
// its length. eax as the code leaves it (the old length with its low byte cleared)
uint32_t ScriptStringRep_Append(uint32_t self, uint32_t text, uint32_t length) {
    if (text == 0) text = 0x0082350C;
    const uint32_t old = at<uint16_t>(self, 2);
    const uint32_t out = old + self + 6;
    for (uint32_t i = 0;; i++) {
        const uint8_t c = B(text + i);
        at<uint8_t>(out + i, 0) = c;
        if (c == 0) break;
    }
    at<uint16_t>(self, 2) = uint16_t(at<uint16_t>(self, 2) + uint16_t(length));
    return old & ~0xFFu;
}

// the first index from `start` of a character in a string (ecx), or -1
uint32_t ScriptString_FindChar(uint32_t self, uint32_t start, uint32_t c) {
    const uint32_t rep = at<uint32_t>(self, 0);
    for (uint32_t i = start; rep != 0 && i < at<uint16_t>(rep, 2); i++)
        if (B(rep + i + 6) == uint8_t(c)) return i;
    return 0xFFFFFFFFu;
}

// a key's value in a key table (ecx): the value's address, or 0
uint32_t ScriptKeyTable_Find(uint32_t table, uint32_t key) {
    const uint32_t n = at<uint32_t>(table, 0);
    if (n == 0) return 0;
    const uint32_t e = at<uint32_t>(table, 8);
    for (uint32_t i = 0; i < n; i++)
        if (at<uint32_t>(e + i * 8, 0) == key) return e + i * 8 + 4;
    return 0;
}

// a text's first place in a string (ecx) from `start` (strstr, 0x1efb10), as an index, or -1 (also for a start past
// the end)
uint32_t ScriptString_Find(uint32_t self, uint32_t text, uint32_t start) {
    StackDepth pushes(4);  // esi
    const uint32_t rep = at<uint32_t>(self, 0);
    const uint32_t len = rep != 0 ? at<uint16_t>(rep, 2) : 0;
    if (start > len) return 0xFFFFFFFFu;
    const uint32_t base = rep != 0 ? rep + 6 : 0;
    const uint32_t found = Call(0x001EFB10, {base + start, text});
    if (found == 0) return 0xFFFFFFFFu;
    const uint32_t rep2 = at<uint32_t>(self, 0);
    return found - (rep2 != 0 ? rep2 + 6 : 0);
}

// whether a string (cdecl: the string's address) holds the same text as a C string (none: false). eax as the code
// leaves it, its low byte the answer
uint32_t ScriptString_Equals(uint32_t self, uint32_t text) {
    if (text == 0) return t_ctx->eax & ~0xFFu;
    uint32_t n = 0;
    while (B(text + n) != 0) n++;
    const uint32_t rep = at<uint32_t>(self, 0);
    const uint32_t len = rep != 0 ? at<uint16_t>(rep, 2) : 0;
    if (len != n || rep == 0) return n & ~0xFFu;
    uint32_t p = rep + 6;
    const uint32_t d = text - p;
    uint8_t c = B(p);
    while (c != 0) {
        if (c != B(d + p)) return p & ~0xFFu;
        c = B(p + 1);
        p++;
    }
    return (p & ~0xFFu) | 1;
}

// whether two strings (cdecl: their addresses) are the same text: the same length, both with a rep, compared to the
// end of the first. eax as the code leaves it, its low byte the answer
uint32_t ScriptString_EqualsString(uint32_t a, uint32_t b) {
    const uint32_t ra = at<uint32_t>(a, 0);
    const uint32_t la = ra != 0 ? at<uint16_t>(ra, 2) : 0;
    const uint32_t rb = at<uint32_t>(b, 0);
    const uint32_t lb = rb != 0 ? at<uint16_t>(rb, 2) : 0;
    if (la != lb || ra == 0) return lb & ~0xFFu;
    uint32_t p = ra + 6;
    if (rb == 0) return p & ~0xFFu;
    const uint32_t d = (rb + 6) - p;
    uint8_t c = B(p);
    while (c != 0) {
        if (c != B(d + p)) return p & ~0xFFu;
        c = B(p + 1);
        p++;
    }
    return (p & ~0xFFu) | 1;
}

}  // namespace

// the character on the stack; cdecl
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// a character in lower case (A-Z only, compared as a signed byte); cdecl
static void Scr_ToLower(X86Context& c) {
    c.eax = 0u;  // 0011D500 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 0011D502 mov al, byte ptr [esp+0x04]
    if (int8_t((c.eax & 0xFF)) < int8_t(0x41u)) goto loc_0011D511;  // 0011D508 jl 0x0011D511
    if (int8_t((c.eax & 0xFF)) > int8_t(0x5Au)) goto loc_0011D511;  // 0011D50C jnle 0x0011D511
    c.eax = c.eax + 0x20u;  // 0011D50E add eax, 0x20
loc_0011D511:
    return Ret(c);  // 0011D511 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0011D500) { decomp::exact::Scr_ToLower(ctx); }

// the string on the stack; cdecl
namespace decomp::exact {
// a C string's length, 0 for none; cdecl
static void Scr_StrLen(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0011D520 mov ecx, [esp+0x04]
    c.eax = 0u;  // 0011D524 xor eax, eax
    if (c.ecx == 0) goto loc_0011D539;  // 0011D528 jz 0x0011D539
    if (uint32_t(R8(c.ecx)) == 0x0u) goto loc_0011D539;  // 0011D52D jz 0x0011D539
loc_0011D530:
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x1u)));  // 0011D530 mov dl, byte ptr [ecx+0x01]
    c.ecx = c.ecx + 1u;  // 0011D533 inc ecx
    c.eax = c.eax + 1u;  // 0011D534 inc eax
    if ((c.edx & 0xFF) != 0) goto loc_0011D530;  // 0011D537 jnz 0x0011D530
loc_0011D539:
    return Ret(c);  // 0011D539 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0011D520) { decomp::exact::Scr_StrLen(ctx); }

// thiscall: the string in ecx, the rep (ret 4)
DECOMP_FUNC(0011D5D0) {
    ctx.eax = decomp::ScriptString_FromRep(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// thiscall: the string in ecx, the other (ret 4)
DECOMP_FUNC(0011D5E0) {
    ctx.eax = decomp::ScriptString_Copy(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// thiscall: the string in ecx, the index and the character (ret 8)
namespace decomp::exact {
// a character of a string (ecx) set when the index is inside its text. eax: the rep
static void ScriptString_SetChar(X86Context& c) {
    c.eax = R32(c.ecx);  // 0011D7A0 mov eax, [ecx]
    if (c.eax == 0) goto loc_0011D7BA;  // 0011D7A4 jz 0x0011D7BA
    c.edx = uint32_t(R16(c.eax + 0x2u));  // 0011D7A6 movzx edx, word ptr [eax+0x02]
    c.ecx = R32(c.esp + 0x4u);  // 0011D7AA mov ecx, [esp+0x04]
    if (c.ecx >= c.edx) goto loc_0011D7BA;  // 0011D7B0 jnb 0x0011D7BA
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x8u)));  // 0011D7B2 mov dl, byte ptr [esp+0x08]
    W8(c.eax + c.ecx * 1 + 0x6u, uint8_t((c.edx & 0xFF)));  // 0011D7B6 mov byte ptr [eax+ecx*1+0x06], dl
loc_0011D7BA:
    return Ret(c, 0x8);  // 0011D7BA ret 0x08
}
}  // namespace decomp::exact
DECOMP_FUNC(0011D7A0) { decomp::exact::ScriptString_SetChar(ctx); }

// thiscall: the rep in ecx, the short, the length and the text (ret 12)
DECOMP_FUNC(0011D540) {
    ctx.eax = decomp::ScriptStringRep_Init(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 12;
}

// thiscall: the rep in ecx, the text and the length (ret 8)
DECOMP_FUNC(0011D580) {
    ctx.eax = decomp::ScriptStringRep_Append(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// thiscall: the string in ecx, the start and the character (ret 8)
DECOMP_FUNC(0011D700) {
    ctx.eax = decomp::ScriptString_FindChar(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// thiscall: the table in ecx, the key (ret 4)
namespace decomp::exact {
// whether a key table (ecx: count +0, pairs at +8) holds a key. eax: the index reached, its low byte the answer
static void ScriptKeyTable_Has(X86Context& c) {
    c.edx = R32(c.ecx);  // 0011DB40 mov edx, [ecx]
    Push(c, c.esi);  // 0011DB42 push esi
    c.eax = 0u;  // 0011DB43 xor eax, eax
    if (int32_t(c.edx) == 0) goto loc_0011DB5C;  // 0011DB47 jbe 0x0011DB5C
    c.ecx = R32(c.ecx + 0x8u);  // 0011DB49 mov ecx, [ecx+0x08]
    c.esi = R32(c.esp + 0x8u);  // 0011DB4C mov esi, [esp+0x08]
loc_0011DB50:
    if (R32(c.ecx) == c.esi) goto loc_0011DB62;  // 0011DB52 jz 0x0011DB62
    c.eax = c.eax + 1u;  // 0011DB54 inc eax
    c.ecx = c.ecx + 0x8u;  // 0011DB55 add ecx, 0x08
    if (c.eax < c.edx) goto loc_0011DB50;  // 0011DB5A jb 0x0011DB50
loc_0011DB5C:
    SetLow8(c.eax, 0u);  // 0011DB5C xor al, al
    c.esi = Pop(c);  // 0011DB5E pop esi
    return Ret(c, 0x4);  // 0011DB5F ret 0x04
loc_0011DB62:
    SetLow8(c.eax, 0x1u);  // 0011DB62 mov al, 0x01
    c.esi = Pop(c);  // 0011DB64 pop esi
    return Ret(c, 0x4);  // 0011DB65 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(0011DB40) { decomp::exact::ScriptKeyTable_Has(ctx); }

// thiscall: the table in ecx, the key (ret 4)
DECOMP_FUNC(0011DB70) {
    ctx.eax = decomp::ScriptKeyTable_Find(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// thiscall: the string in ecx, the text and the start (ret 8)
DECOMP_FUNC(0011D6A0) {
    ctx.eax = decomp::ScriptString_Find(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// thiscall: the string in ecx, the text (ret 4)
namespace decomp::exact {
// a text's last place in a string (ecx), as an index, or -1
static void ScriptString_FindLast(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0011D730 push ebx
    Push(c, c.ebp);  // 0011D731 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0011D732 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 0011D736 push esi
    c.eax = c.ebp;  // 0011D737 mov eax, ebp
    Push(c, c.edi);  // 0011D739 push edi
    c.esi = c.eax + 0x1u;  // 0011D73A lea esi, [eax+0x01]
    c.ecx = c.ecx;  // 0011D73D lea ecx, [ecx]
loc_0011D740:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 0011D740 mov dl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0011D742 inc eax
    if ((c.edx & 0xFF) != 0) goto loc_0011D740;  // 0011D745 jnz 0x0011D740
    c.eax = c.eax - c.esi;  // 0011D747 sub eax, esi
    c.esi = R32(c.ecx);  // 0011D749 mov esi, [ecx]
    if (c.esi != 0) {  // 0011D74D jz 0x0011D755
        c.ecx = uint32_t(R16(c.esi + 0x2u));  // 0011D74F movzx ecx, word ptr [esi+0x02]
        goto loc_0011D757;  // 0011D753 jmp 0x0011D757
    }
    c.ecx = 0u;  // 0011D755 xor ecx, ecx
loc_0011D757:
    ua = c.ecx; ub = c.eax;
    c.ecx = c.ecx - c.eax;  // 0011D757 sub ecx, eax
    c.edi = c.ecx;  // 0011D759 mov edi, ecx
    if (int32_t(ua - ub) < 0) goto loc_0011D789;  // 0011D75B js 0x0011D789
    c.ecx = c.ecx;  // 0011D75D lea ecx, [ecx]
loc_0011D760:
    c.ecx = 0u;  // 0011D760 xor ecx, ecx
    if (int32_t(c.eax) <= 0) goto loc_0011D782;  // 0011D764 jle 0x0011D782
loc_0011D766:
    if (c.esi != 0) {  // 0011D768 jz 0x0011D76F
        c.edx = c.esi + 0x6u;  // 0011D76A lea edx, [esi+0x06]
        goto loc_0011D771;  // 0011D76D jmp 0x0011D771
    }
    c.edx = 0u;  // 0011D76F xor edx, edx
loc_0011D771:
    SetLow8(c.ebx, uint32_t(R8(c.ecx + c.ebp * 1)));  // 0011D771 mov bl, byte ptr [ecx+ebp*1]
    c.edx = c.edx + c.ecx;  // 0011D774 add edx, ecx
    SetLow8(c.edx, uint32_t(R8(c.edx + c.edi * 1)));  // 0011D776 mov dl, byte ptr [edx+edi*1]
    if ((c.edx & 0xFF) != (c.ebx & 0xFF)) goto loc_0011D782;  // 0011D77B jnz 0x0011D782
    c.ecx = c.ecx + 1u;  // 0011D77D inc ecx
    if (int32_t(c.ecx) < int32_t(c.eax)) goto loc_0011D766;  // 0011D780 jl 0x0011D766
loc_0011D782:
    if (c.ecx == c.eax) goto loc_0011D793;  // 0011D784 jz 0x0011D793
    c.edi = c.edi - 1u;  // 0011D786 dec edi
    if (int32_t(c.edi) >= 0) goto loc_0011D760;  // 0011D787 jns 0x0011D760
loc_0011D789:
    c.edi = Pop(c);  // 0011D789 pop edi
    c.esi = Pop(c);  // 0011D78A pop esi
    c.ebp = Pop(c);  // 0011D78B pop ebp
    c.eax = c.eax | 0xFFFFFFFFu;  // 0011D78C or eax, 0xFFFFFFFF
    c.ebx = Pop(c);  // 0011D78F pop ebx
    return Ret(c, 0x4);  // 0011D790 ret 0x04
loc_0011D793:
    c.eax = c.edi;  // 0011D793 mov eax, edi
    c.edi = Pop(c);  // 0011D795 pop edi
    c.esi = Pop(c);  // 0011D796 pop esi
    c.ebp = Pop(c);  // 0011D797 pop ebp
    c.ebx = Pop(c);  // 0011D798 pop ebx
    return Ret(c, 0x4);  // 0011D799 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(0011D730) { decomp::exact::ScriptString_FindLast(ctx); }

// cdecl: the string and the text
DECOMP_FUNC(0011D7C0) {
    ctx.eax = decomp::ScriptString_Equals(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the two strings
DECOMP_FUNC(0011D820) {
    ctx.eax = decomp::ScriptString_EqualsString(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the name on the stack; cdecl
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// a script interface function looked up by name through the host's lookup (0x922e70: the name and four out slots,
// cdecl), the one of the four slots `slot` asked for (a local cleared first), or the given stand-in when there is no
// lookup or it finds nothing
static void ScriptInterface_Lookup(X86Context& c) {
    Push(c, c.ecx);  // 0011DBA0 push ecx
    c.eax = R32(0x922E70u);  // 0011DBA1 mov eax, [0x00922E70]
    if (c.eax != 0) {  // 0011DBA8 jz 0x0011DBCF
        c.edx = R32(c.esp + 0x8u);  // 0011DBAA mov edx, [esp+0x08]
        Push(c, 0x0u);  // 0011DBAE push 0x00
        Push(c, 0x0u);  // 0011DBB0 push 0x00
        Push(c, 0x0u);  // 0011DBB2 push 0x00
        c.ecx = c.esp + 0xCu;  // 0011DBB4 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0011DBB8 push ecx
        Push(c, c.edx);  // 0011DBB9 push edx
        W32(c.esp + 0x14u, 0x0u);  // 0011DBBA mov dword ptr [esp+0x14], 0x00
        CallAt(c, c.eax, 0x0011DBC4);  // 0011DBC2 call eax
        c.eax = R32(c.esp + 0x14u);  // 0011DBC4 mov eax, [esp+0x14]
        c.esp = c.esp + 0x14u;  // 0011DBC8 add esp, 0x14
        if (c.eax != 0) goto loc_0011DBD4;  // 0011DBCD jnz 0x0011DBD4
    }
    c.eax = 0x11DAE0u;  // 0011DBCF mov eax, 0x11DAE0
loc_0011DBD4:
    c.ecx = Pop(c);  // 0011DBD4 pop ecx
    return Ret(c);  // 0011DBD5 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0011DBA0) { decomp::exact::ScriptInterface_Lookup(ctx); }

// the name on the stack; cdecl
namespace decomp::exact {
static void ScriptInterface_Lookup_0011DBE0(X86Context& c) {
    Push(c, c.ecx);  // 0011DBE0 push ecx
    c.eax = R32(0x922E70u);  // 0011DBE1 mov eax, [0x00922E70]
    if (c.eax != 0) {  // 0011DBE8 jz 0x0011DC0F
        c.edx = R32(c.esp + 0x8u);  // 0011DBEA mov edx, [esp+0x08]
        Push(c, 0x0u);  // 0011DBEE push 0x00
        Push(c, 0x0u);  // 0011DBF0 push 0x00
        c.ecx = c.esp + 0x8u;  // 0011DBF2 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0011DBF6 push ecx
        Push(c, 0x0u);  // 0011DBF7 push 0x00
        Push(c, c.edx);  // 0011DBF9 push edx
        W32(c.esp + 0x14u, 0x0u);  // 0011DBFA mov dword ptr [esp+0x14], 0x00
        CallAt(c, c.eax, 0x0011DC04);  // 0011DC02 call eax
        c.eax = R32(c.esp + 0x14u);  // 0011DC04 mov eax, [esp+0x14]
        c.esp = c.esp + 0x14u;  // 0011DC08 add esp, 0x14
        if (c.eax != 0) goto loc_0011DC14;  // 0011DC0D jnz 0x0011DC14
    }
    c.eax = 0x11DAF0u;  // 0011DC0F mov eax, 0x11DAF0
loc_0011DC14:
    c.ecx = Pop(c);  // 0011DC14 pop ecx
    return Ret(c);  // 0011DC15 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0011DBE0) { decomp::exact::ScriptInterface_Lookup_0011DBE0(ctx); }

// the name on the stack; cdecl
namespace decomp::exact {
static void ScriptInterface_Lookup_0011DC20(X86Context& c) {
    Push(c, c.ecx);  // 0011DC20 push ecx
    c.eax = R32(0x922E70u);  // 0011DC21 mov eax, [0x00922E70]
    if (c.eax != 0) {  // 0011DC28 jz 0x0011DC4F
        c.edx = R32(c.esp + 0x8u);  // 0011DC2A mov edx, [esp+0x08]
        Push(c, 0x0u);  // 0011DC2E push 0x00
        c.ecx = c.esp + 0x4u;  // 0011DC30 lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0011DC34 push ecx
        Push(c, 0x0u);  // 0011DC35 push 0x00
        Push(c, 0x0u);  // 0011DC37 push 0x00
        Push(c, c.edx);  // 0011DC39 push edx
        W32(c.esp + 0x14u, 0x0u);  // 0011DC3A mov dword ptr [esp+0x14], 0x00
        CallAt(c, c.eax, 0x0011DC44);  // 0011DC42 call eax
        c.eax = R32(c.esp + 0x14u);  // 0011DC44 mov eax, [esp+0x14]
        c.esp = c.esp + 0x14u;  // 0011DC48 add esp, 0x14
        if (c.eax != 0) goto loc_0011DC54;  // 0011DC4D jnz 0x0011DC54
    }
    c.eax = 0x11DB10u;  // 0011DC4F mov eax, 0x11DB10
loc_0011DC54:
    c.ecx = Pop(c);  // 0011DC54 pop ecx
    return Ret(c);  // 0011DC55 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0011DC20) { decomp::exact::ScriptInterface_Lookup_0011DC20(ctx); }

// the name on the stack; cdecl
namespace decomp::exact {
static void ScriptInterface_Lookup_0011DC60(X86Context& c) {
    Push(c, c.ecx);  // 0011DC60 push ecx
    c.eax = R32(0x922E70u);  // 0011DC61 mov eax, [0x00922E70]
    if (c.eax != 0) {  // 0011DC68 jz 0x0011DC8E
        c.edx = R32(c.esp + 0x8u);  // 0011DC6A mov edx, [esp+0x08]
        c.ecx = c.esp;  // 0011DC6E lea ecx, [esp]
        Push(c, c.ecx);  // 0011DC71 push ecx
        Push(c, 0x0u);  // 0011DC72 push 0x00
        Push(c, 0x0u);  // 0011DC74 push 0x00
        Push(c, 0x0u);  // 0011DC76 push 0x00
        Push(c, c.edx);  // 0011DC78 push edx
        W32(c.esp + 0x14u, 0x0u);  // 0011DC79 mov dword ptr [esp+0x14], 0x00
        CallAt(c, c.eax, 0x0011DC83);  // 0011DC81 call eax
        c.eax = R32(c.esp + 0x14u);  // 0011DC83 mov eax, [esp+0x14]
        c.esp = c.esp + 0x14u;  // 0011DC87 add esp, 0x14
        if (c.eax != 0) goto loc_0011DC93;  // 0011DC8C jnz 0x0011DC93
    }
    c.eax = 0x11DB00u;  // 0011DC8E mov eax, 0x11DB00
loc_0011DC93:
    c.ecx = Pop(c);  // 0011DC93 pop ecx
    return Ret(c);  // 0011DC94 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0011DC60) { decomp::exact::ScriptInterface_Lookup_0011DC60(ctx); }

// cdecl: the out pair and the size
namespace decomp::exact {
// a rep's storage from script memory (0x2fb3d0, 4-aligned): the size plus the header and the terminator rounded to
// 32 bytes; the block and the room for text (that size less 6) kept in `out`; returns out
static void ScriptStringRep_AllocBuffer(X86Context& c) {
    Push(c, c.esi);  // 0011DCA0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0011DCA1 mov esi, [esp+0x0C]
    c.esi = c.esi + 0x26u;  // 0011DCA5 add esi, 0x26
    c.esi = c.esi & 0xFFFFFFE0u;  // 0011DCA8 and esi, 0xFFFFFFE0
    Push(c, 0x4u);  // 0011DCAB push 0x04
    Push(c, c.esi);  // 0011DCAD push esi
    CallAt(c, 0x002FB3D0, 0x0011DCB3);  // 0011DCAE call 0x002FB3D0
    c.ecx = R32(c.esp + 0x10u);  // 0011DCB3 mov ecx, [esp+0x10]
    c.esi = c.esi + 0xFFFFFFFAu;  // 0011DCB7 add esi, 0xFFFFFFFA
    c.esp = c.esp + 0x8u;  // 0011DCBA add esp, 0x08
    W32(c.ecx, c.eax);  // 0011DCBD mov [ecx], eax
    W32(c.ecx + 0x4u, c.esi);  // 0011DCBF mov [ecx+0x04], esi
    c.eax = c.ecx;  // 0011DCC2 mov eax, ecx
    c.esi = Pop(c);  // 0011DCC4 pop esi
    return Ret(c);  // 0011DCC5 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0011DCA0) { decomp::exact::ScriptStringRep_AllocBuffer(ctx); }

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
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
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

// TroinaWadLevel_DeletingDtor (0011CCB0): troina_wad::Level's destructor (0x11CCD0), freed when the flag asks
void TroinaWadLevel_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0011CCB0 push esi
    c.esi = c.ecx;  // 0011CCB1 mov esi, ecx
    CallAt(c, 0x0011CCD0, 0x0011CCB8);  // 0011CCB3 call 0x0011CCD0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0011CCBD jz 0x0011CCC8
        Push(c, c.esi);  // 0011CCBF push esi
        CallAt(c, 0x002F5E10, 0x0011CCC5);  // 0011CCC0 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011CCC5 add esp, 0x04
    }
    c.eax = c.esi;  // 0011CCC8 mov eax, esi
    c.esi = Pop(c);  // 0011CCCA pop esi
    return Ret(c, 0x4);  // 0011CCCB ret 0x04
}

// TroinaWadLevel_Dtor (0011CCD0): troina_wad::Level's destructor: frees its script buffer, then util_wad::Level's (0x11AD40)
void TroinaWadLevel_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0011CCD0 push 0xFFFFFFFF
    Push(c, 0x35B5C8u);  // 0011CCD2 push 0x35B5C8
    c.eax = R32(c.fs_base);  // 0011CCD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011CCDD push eax
    W32(c.fs_base, c.esp);  // 0011CCDE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011CCE5 push ecx
    Push(c, c.esi);  // 0011CCE6 push esi
    c.esi = c.ecx;  // 0011CCE7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0011CCE9 mov [esp+0x04], esi
    W32(c.esi, 0x815830u);  // 0011CCED mov dword ptr [esi], 0x815830
    c.eax = R32(c.esi + 0x930u);  // 0011CCF3 mov eax, [esi+0x930]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x0u);  // 0011CCFB mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 0011CD03 jz 0x0011CD0E
        Push(c, c.eax);  // 0011CD05 push eax
        CallAt(c, 0x002F5E10, 0x0011CD0B);  // 0011CD06 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011CD0B add esp, 0x04
    }
    c.ecx = c.esi;  // 0011CD0E mov ecx, esi
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0011CD10 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011AD40, 0x0011CD1D);  // 0011CD18 call 0x0011AD40
    c.ecx = R32(c.esp + 0x8u);  // 0011CD1D mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0011CD21 pop esi
    W32(c.fs_base, c.ecx);  // 0011CD22 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011CD29 add esp, 0x10
    return Ret(c);  // 0011CD2C ret
}

// ScrObj_GetString_A98 (0011CD30): a script string from the object's handle through the script interface (0x922A98), copied to the result
void ScrObj_GetString_A98(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011CD30 push 0xFFFFFFFF
    Push(c, 0x35B601u);  // 0011CD32 push 0x35B601
    c.eax = R32(c.fs_base);  // 0011CD37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011CD3D push eax
    W32(c.fs_base, c.esp);  // 0011CD3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011CD45 sub esp, 0x08
    W32(c.esp, 0x0u);  // 0011CD48 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 0011CD4F mov eax, [ecx]
    Push(c, c.esi);  // 0011CD51 push esi
    Push(c, c.eax);  // 0011CD52 push eax
    c.ecx = c.esp + 0xCu;  // 0011CD53 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011CD57 push ecx
    CallAt(c, R32(0x922A98u), 0x0011CD5E);  // 0011CD58 call [0x00922A98]
    c.esp = c.esp + 0x8u;  // 0011CD5E add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 0011CD61 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 0011CD65 push eax
    c.ecx = c.esi;  // 0011CD66 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 0011CD68 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x0011CD75);  // 0011CD70 call 0x0011D5E0   <<ScriptString_Copy
    c.ecx = c.esp + 0x8u;  // 0011CD75 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 0011CD79 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011CD81 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011CD8B);  // 0011CD86 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011CD8B mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011CD8F mov eax, esi
    c.esi = Pop(c);  // 0011CD91 pop esi
    W32(c.fs_base, c.ecx);  // 0011CD92 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011CD99 add esp, 0x14
    return Ret(c, 0x4);  // 0011CD9C ret 0x04
}

// Wad_Call52BD10 (0011CDA0): 0x52BD10 on the object 0xC bytes back with the key 0x9C1519AC
void Wad_Call52BD10(X86Context& c) {
    Push(c, c.ecx);  // 0011CDA0 push ecx
    Push(c, c.esi);  // 0011CDA1 push esi
    c.esi = R32(c.esp + 0xCu);  // 0011CDA2 mov esi, [esp+0x0C]
    Push(c, 0x9C1519ACu);  // 0011CDA6 push 0x9C1519AC
    Push(c, c.esi);  // 0011CDAB push esi
    c.ecx = c.ecx + 0xFFFFFFF4u;  // 0011CDAC add ecx, 0xFFFFFFF4
    W32(c.esp + 0xCu, 0x0u);  // 0011CDAF mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0052BD10, 0x0011CDBC);  // 0011CDB7 call 0x0052BD10
    c.eax = c.esi;  // 0011CDBC mov eax, esi
    c.esi = Pop(c);  // 0011CDBE pop esi
    c.ecx = Pop(c);  // 0011CDBF pop ecx
    return Ret(c, 0x4);  // 0011CDC0 ret 0x04
}

// OmahaBeachWadLevel_DeletingDtor (0011CDF0): omaha_beach_wad::Level's destructor (0x11CE10), freed when the flag asks
void OmahaBeachWadLevel_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0011CDF0 push esi
    c.esi = c.ecx;  // 0011CDF1 mov esi, ecx
    CallAt(c, 0x0011CE10, 0x0011CDF8);  // 0011CDF3 call 0x0011CE10
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0011CDFD jz 0x0011CE08
        Push(c, c.esi);  // 0011CDFF push esi
        CallAt(c, 0x002F5E10, 0x0011CE05);  // 0011CE00 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011CE05 add esp, 0x04
    }
    c.eax = c.esi;  // 0011CE08 mov eax, esi
    c.esi = Pop(c);  // 0011CE0A pop esi
    return Ret(c, 0x4);  // 0011CE0B ret 0x04
}

// ScrIface_Call5C8 (0011D010): the script interface's 0x9225C8 with a handle, five arguments and a 1
void ScrIface_Call5C8(X86Context& c) {
    c.eax = R32(c.esp + 0x18u);  // 0011D010 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x14u);  // 0011D014 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 0011D018 mov edx, [esp+0x10]
    Push(c, 0x1u);  // 0011D01C push 0x01
    Push(c, c.eax);  // 0011D01E push eax
    c.eax = R32(c.esp + 0x14u);  // 0011D01F mov eax, [esp+0x14]
    Push(c, c.ecx);  // 0011D023 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 0011D024 mov ecx, [esp+0x14]
    Push(c, c.edx);  // 0011D028 push edx
    c.edx = R32(c.esp + 0x14u);  // 0011D029 mov edx, [esp+0x14]
    Push(c, c.eax);  // 0011D02D push eax
    c.eax = R32(c.edx);  // 0011D02E mov eax, [edx]
    Push(c, c.ecx);  // 0011D030 push ecx
    Push(c, c.eax);  // 0011D031 push eax
    CallAt(c, R32(0x9225C8u), 0x0011D038);  // 0011D032 call [0x009225C8]
    c.esp = c.esp + 0x1Cu;  // 0011D038 add esp, 0x1C
    return Ret(c);  // 0011D03B ret
}

// ScrParams_InitDefaults (0011D040): fills a parameter block: 3, 13, 0.5, 0x83ECE8, 1.0 and 0.5 (after the undefined values)
void ScrParams_InitDefaults(X86Context& c) {
    LoadSS(c, 1, R32(0x83ECE8u));  // 0011D040 movss xmm1, dword ptr [0x0083ECE8]
    c.eax = c.ecx;  // 0011D048 mov eax, ecx
    c.ecx = R32(0x922EC0u);  // 0011D04A mov ecx, [0x00922EC0]
    W32(c.eax, c.ecx);  // 0011D050 mov [eax], ecx
    c.edx = R32(0x922EC0u);  // 0011D052 mov edx, [0x00922EC0]
    W32(c.eax + 0x4u, c.edx);  // 0011D058 mov [eax+0x04], edx
    LoadSS(c, 0, R32(0x922EACu));  // 0011D05B movss xmm0, dword ptr [0x00922EAC]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0011D063 movss [eax+0x08], xmm0
    LoadSS(c, 0, R32(0x922EACu));  // 0011D068 movss xmm0, dword ptr [0x00922EAC]
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0011D070 movss [eax+0x0C], xmm0
    LoadSS(c, 0, R32(0x922EACu));  // 0011D075 movss xmm0, dword ptr [0x00922EAC]
    W32(c.eax + 0x10u, c.xmm[0].u[0]);  // 0011D07D movss [eax+0x10], xmm0
    LoadSS(c, 0, R32(0x922EACu));  // 0011D082 movss xmm0, dword ptr [0x00922EAC]
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 0011D08A movss [eax+0x14], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 0011D08F movss xmm0, dword ptr [0x0083EB24]
    W32(c.eax + 0xCu, c.xmm[1].u[0]);  // 0011D097 movss [eax+0x0C], xmm1
    LoadSS(c, 1, R32(0x83EBF8u));  // 0011D09C movss xmm1, dword ptr [0x0083EBF8]
    W32(c.eax, 0x3u);  // 0011D0A4 mov dword ptr [eax], 0x03
    W32(c.eax + 0x4u, 0xDu);  // 0011D0AA mov dword ptr [eax+0x04], 0x0D
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0011D0B1 movss [eax+0x08], xmm0
    W32(c.eax + 0x10u, c.xmm[1].u[0]);  // 0011D0B6 movss [eax+0x10], xmm1
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 0011D0BB movss [eax+0x14], xmm0
    return Ret(c);  // 0011D0C0 ret
}

// KeyTable_GetOrAdd4FCDC42E (0011D0D0): the entry for a key in the table under key 0x4FCDC42E (0x4E9B30, 0x45E6D0), added when missing (0x4608A0); its value's address
void KeyTable_GetOrAdd4FCDC42E(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 0011D0D0 sub esp, 0x10
    Push(c, c.esi);  // 0011D0D3 push esi
    Push(c, c.edi);  // 0011D0D4 push edi
    c.edi = R32(c.esp + 0x1Cu);  // 0011D0D5 mov edi, [esp+0x1C]
    Push(c, 0x4FCDC42Eu);  // 0011D0D9 push 0x4FCDC42E
    c.ecx = c.ecx + 0xFFFFFFECu;  // 0011D0DE add ecx, 0xFFFFFFEC
    W32(c.esp + 0x20u, c.edi);  // 0011D0E1 mov [esp+0x20], edi
    CallAt(c, 0x004E9B30, 0x0011D0EA);  // 0011D0E5 call 0x004E9B30
    c.esi = c.eax;  // 0011D0EA mov esi, eax
    c.eax = c.esp + 0x1Cu;  // 0011D0EC lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0011D0F0 push eax
    c.ecx = c.esp + 0xCu;  // 0011D0F1 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011D0F5 push ecx
    c.ecx = c.esi;  // 0011D0F6 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0011D0FD);  // 0011D0F8 call 0x0045E6D0
    c.eax = R32(c.esp + 0x8u);  // 0011D0FD mov eax, [esp+0x08]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0011D104 jnz 0x0011D125
        c.edx = c.esp + 0x8u;  // 0011D106 lea edx, [esp+0x08]
        Push(c, c.edx);  // 0011D10A push edx
        c.eax = c.esp + 0x14u;  // 0011D10B lea eax, [esp+0x14]
        Push(c, c.eax);  // 0011D10F push eax
        c.ecx = c.esi;  // 0011D110 mov ecx, esi
        W32(c.esp + 0x10u, c.edi);  // 0011D112 mov [esp+0x10], edi
        W32(c.esp + 0x14u, 0x0u);  // 0011D116 mov dword ptr [esp+0x14], 0x00
        CallAt(c, 0x004608A0, 0x0011D123);  // 0011D11E call 0x004608A0
        c.eax = R32(c.eax);  // 0011D123 mov eax, [eax]
    }
    c.edi = Pop(c);  // 0011D125 pop edi
    c.eax = c.eax + 0xCu;  // 0011D126 add eax, 0x0C
    c.esi = Pop(c);  // 0011D129 pop esi
    c.esp = c.esp + 0x10u;  // 0011D12A add esp, 0x10
    return Ret(c, 0x4);  // 0011D12D ret 0x04
}

// Mons1WadLevel_DeletingDtor (0011D130): mons1_wad::Level's destructor (0x11D150), freed when the flag asks
void Mons1WadLevel_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0011D130 push esi
    c.esi = c.ecx;  // 0011D131 mov esi, ecx
    CallAt(c, 0x0011D150, 0x0011D138);  // 0011D133 call 0x0011D150
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0011D13D jz 0x0011D148
        Push(c, c.esi);  // 0011D13F push esi
        CallAt(c, 0x002F5E10, 0x0011D145);  // 0011D140 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011D145 add esp, 0x04
    }
    c.eax = c.esi;  // 0011D148 mov eax, esi
    c.esi = Pop(c);  // 0011D14A pop esi
    return Ret(c, 0x4);  // 0011D14B ret 0x04
}

// Mons1WadLevel_Dtor (0011D150): mons1_wad::Level's destructor: frees its script buffers and two lists, then util_wad::Level's (0x11AD40)
void Mons1WadLevel_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0011D150 push 0xFFFFFFFF
    Push(c, 0x365450u);  // 0011D152 push 0x365450
    c.eax = R32(c.fs_base);  // 0011D157 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011D15D push eax
    W32(c.fs_base, c.esp);  // 0011D15E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011D165 push ecx
    Push(c, c.esi);  // 0011D166 push esi
    c.esi = c.ecx;  // 0011D167 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0011D169 mov [esp+0x04], esi
    W32(c.esi, 0x81D404u);  // 0011D16D mov dword ptr [esi], 0x81D404
    c.eax = R32(c.esi + 0xA64u);  // 0011D173 mov eax, [esi+0xA64]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x4u);  // 0011D17B mov dword ptr [esp+0x10], 0x04
    if (ua != 0) {  // 0011D183 jz 0x0011D18E
        Push(c, c.eax);  // 0011D185 push eax
        CallAt(c, 0x002F5E10, 0x0011D18B);  // 0011D186 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011D18B add esp, 0x04
    }
    c.eax = R32(c.esi + 0x9A4u);  // 0011D18E mov eax, [esi+0x9A4]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x3u));  // 0011D196 mov byte ptr [esp+0x10], 0x03
    if (ua != 0) {  // 0011D19B jz 0x0011D1A6
        Push(c, c.eax);  // 0011D19D push eax
        CallAt(c, 0x002F5E10, 0x0011D1A3);  // 0011D19E call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011D1A3 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x964u);  // 0011D1A6 mov eax, [esi+0x964]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x2u));  // 0011D1AE mov byte ptr [esp+0x10], 0x02
    if (ua != 0) {  // 0011D1B3 jz 0x0011D1BE
        Push(c, c.eax);  // 0011D1B5 push eax
        CallAt(c, 0x002F5E10, 0x0011D1BB);  // 0011D1B6 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011D1BB add esp, 0x04
    }
    c.ecx = c.esi + 0x8E0u;  // 0011D1BE lea ecx, [esi+0x8E0]
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 0011D1C4 mov byte ptr [esp+0x10], 0x01
    CallAt(c, 0x0045EC50, 0x0011D1CE);  // 0011D1C9 call 0x0045EC50
    c.ecx = c.esi + 0x8B4u;  // 0011D1CE lea ecx, [esi+0x8B4]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0011D1D4 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0045EBE0, 0x0011D1DE);  // 0011D1D9 call 0x0045EBE0
    c.ecx = c.esi;  // 0011D1DE mov ecx, esi
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0011D1E0 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011AD40, 0x0011D1ED);  // 0011D1E8 call 0x0011AD40
    c.ecx = R32(c.esp + 0x8u);  // 0011D1ED mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0011D1F1 pop esi
    W32(c.fs_base, c.ecx);  // 0011D1F2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011D1F9 add esp, 0x10
    return Ret(c);  // 0011D1FC ret
}

// EilendorfWadLevel_DeletingDtor (0011D200): eilendorf_wad::Level's destructor (0x11D220), freed when the flag asks
void EilendorfWadLevel_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0011D200 push esi
    c.esi = c.ecx;  // 0011D201 mov esi, ecx
    CallAt(c, 0x0011D220, 0x0011D208);  // 0011D203 call 0x0011D220
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0011D20D jz 0x0011D218
        Push(c, c.esi);  // 0011D20F push esi
        CallAt(c, 0x002F5E10, 0x0011D215);  // 0011D210 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011D215 add esp, 0x04
    }
    c.eax = c.esi;  // 0011D218 mov eax, esi
    c.esi = Pop(c);  // 0011D21A pop esi
    return Ret(c, 0x4);  // 0011D21B ret 0x04
}

// EilendorfWadLevel_Dtor (0011D220): eilendorf_wad::Level's destructor: releases its string and four lists, then util_wad::Level's (0x11AD40)
void EilendorfWadLevel_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011D220 push 0xFFFFFFFF
    Push(c, 0x367920u);  // 0011D222 push 0x367920
    c.eax = R32(c.fs_base);  // 0011D227 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011D22D push eax
    W32(c.fs_base, c.esp);  // 0011D22E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011D235 push ecx
    Push(c, c.esi);  // 0011D236 push esi
    c.esi = c.ecx;  // 0011D237 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0011D239 mov [esp+0x04], esi
    W32(c.esi, 0x820538u);  // 0011D23D mov dword ptr [esi], 0x820538
    c.ecx = c.esi + 0x95Cu;  // 0011D243 lea ecx, [esi+0x95C]
    W32(c.esp + 0x10u, 0x4u);  // 0011D249 mov dword ptr [esp+0x10], 0x04
    CallAt(c, 0x0011D640, 0x0011D256);  // 0011D251 call 0x0011D640
    c.ecx = c.esi + 0x910u;  // 0011D256 lea ecx, [esi+0x910]
    W8(c.esp + 0x10u, uint8_t(0x3u));  // 0011D25C mov byte ptr [esp+0x10], 0x03
    CallAt(c, 0x0045EBE0, 0x0011D266);  // 0011D261 call 0x0045EBE0
    c.ecx = c.esi + 0x8D4u;  // 0011D266 lea ecx, [esi+0x8D4]
    W8(c.esp + 0x10u, uint8_t(0x2u));  // 0011D26C mov byte ptr [esp+0x10], 0x02
    CallAt(c, 0x0045EC50, 0x0011D276);  // 0011D271 call 0x0045EC50
    c.ecx = c.esi + 0x8A0u;  // 0011D276 lea ecx, [esi+0x8A0]
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 0011D27C mov byte ptr [esp+0x10], 0x01
    CallAt(c, 0x0045EC50, 0x0011D286);  // 0011D281 call 0x0045EC50
    c.ecx = c.esi + 0x858u;  // 0011D286 lea ecx, [esi+0x858]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0011D28C mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0045EC50, 0x0011D296);  // 0011D291 call 0x0045EC50
    c.ecx = c.esi;  // 0011D296 mov ecx, esi
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0011D298 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011AD40, 0x0011D2A5);  // 0011D2A0 call 0x0011AD40
    c.ecx = R32(c.esp + 0x8u);  // 0011D2A5 mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0011D2A9 pop esi
    W32(c.fs_base, c.ecx);  // 0011D2AA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011D2B1 add esp, 0x10
    return Ret(c);  // 0011D2B4 ret
}

// ScrRecord_Construct (0011D2D0): zeroes a record's first two fields, sets the third to the undefined int and constructs its two members (0x78C6A0, 0x78C720)
void ScrRecord_Construct(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011D2D0 push 0xFFFFFFFF
    Push(c, 0x3697BBu);  // 0011D2D2 push 0x3697BB
    c.eax = R32(c.fs_base);  // 0011D2D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011D2DD push eax
    W32(c.fs_base, c.esp);  // 0011D2DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011D2E5 sub esp, 0x08
    Push(c, c.esi);  // 0011D2E8 push esi
    c.esi = c.ecx;  // 0011D2E9 mov esi, ecx
    W32(c.esi, 0x0u);  // 0011D2EB mov dword ptr [esi], 0x00
    W32(c.esi + 0x4u, 0x0u);  // 0011D2F1 mov dword ptr [esi+0x04], 0x00
    c.eax = R32(0x922EC0u);  // 0011D2F8 mov eax, [0x00922EC0]
    c.edx = c.esp + 0x7u;  // 0011D2FD lea edx, [esp+0x07]
    W32(c.esi + 0x8u, c.eax);  // 0011D301 mov [esi+0x08], eax
    Push(c, c.edx);  // 0011D304 push edx
    c.eax = c.esp + 0xBu;  // 0011D305 lea eax, [esp+0x0B]
    c.ecx = c.esi + 0xCu;  // 0011D309 lea ecx, [esi+0x0C]
    Push(c, c.eax);  // 0011D30C push eax
    W32(c.esp + 0x10u, c.esi);  // 0011D30D mov [esp+0x10], esi
    CallAt(c, 0x0078C6A0, 0x0011D316);  // 0011D311 call 0x0078C6A0
    c.ecx = c.esp + 0x7u;  // 0011D316 lea ecx, [esp+0x07]
    Push(c, c.ecx);  // 0011D31A push ecx
    c.edx = c.esp + 0xBu;  // 0011D31B lea edx, [esp+0x0B]
    Push(c, c.edx);  // 0011D31F push edx
    c.ecx = c.esi + 0x34u;  // 0011D320 lea ecx, [esi+0x34]
    W32(c.esp + 0x1Cu, 0x0u);  // 0011D323 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0078C720, 0x0011D330);  // 0011D32B call 0x0078C720
    c.ecx = R32(c.esp + 0xCu);  // 0011D330 mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011D334 mov eax, esi
    c.esi = Pop(c);  // 0011D336 pop esi
    W32(c.fs_base, c.ecx);  // 0011D337 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011D33E add esp, 0x14
    return Ret(c);  // 0011D341 ret
}

// BuchholzWadLevel_DeletingDtor (0011D370): buchholz_wad::Level's destructor (0x11D390), freed when the flag asks
void BuchholzWadLevel_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0011D370 push esi
    c.esi = c.ecx;  // 0011D371 mov esi, ecx
    CallAt(c, 0x0011D390, 0x0011D378);  // 0011D373 call 0x0011D390
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0011D37D jz 0x0011D388
        Push(c, c.esi);  // 0011D37F push esi
        CallAt(c, 0x002F5E10, 0x0011D385);  // 0011D380 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011D385 add esp, 0x04
    }
    c.eax = c.esi;  // 0011D388 mov eax, esi
    c.esi = Pop(c);  // 0011D38A pop esi
    return Ret(c, 0x4);  // 0011D38B ret 0x04
}

// BuchholzWadLevel_Dtor (0011D390): buchholz_wad::Level's destructor: destroys its members and buffer, then util_wad::Level's (0x11AD40)
void BuchholzWadLevel_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0011D390 push 0xFFFFFFFF
    Push(c, 0x369BACu);  // 0011D392 push 0x369BAC
    c.eax = R32(c.fs_base);  // 0011D397 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011D39D push eax
    W32(c.fs_base, c.esp);  // 0011D39E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011D3A5 push ecx
    Push(c, c.esi);  // 0011D3A6 push esi
    c.esi = c.ecx;  // 0011D3A7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0011D3A9 mov [esp+0x04], esi
    W32(c.esi, 0x821F34u);  // 0011D3AD mov dword ptr [esi], 0x821F34
    c.ecx = c.esi + 0x968u;  // 0011D3B3 lea ecx, [esi+0x968]
    W32(c.esp + 0x10u, 0x6u);  // 0011D3B9 mov dword ptr [esp+0x10], 0x06
    CallAt(c, 0x0078D830, 0x0011D3C6);  // 0011D3C1 call 0x0078D830
    c.ecx = c.esi + 0x938u;  // 0011D3C6 lea ecx, [esi+0x938]
    W8(c.esp + 0x10u, uint8_t(0x5u));  // 0011D3CC mov byte ptr [esp+0x10], 0x05
    CallAt(c, 0x0078D910, 0x0011D3D6);  // 0011D3D1 call 0x0078D910
    c.eax = R32(c.esi + 0x91Cu);  // 0011D3D6 mov eax, [esi+0x91C]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x4u));  // 0011D3DE mov byte ptr [esp+0x10], 0x04
    if (ua != 0) {  // 0011D3E3 jz 0x0011D3EE
        Push(c, c.eax);  // 0011D3E5 push eax
        CallAt(c, 0x002F5E10, 0x0011D3EB);  // 0011D3E6 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011D3EB add esp, 0x04
    }
    c.ecx = c.esi + 0x8D8u;  // 0011D3EE lea ecx, [esi+0x8D8]
    W8(c.esp + 0x10u, uint8_t(0x3u));  // 0011D3F4 mov byte ptr [esp+0x10], 0x03
    CallAt(c, 0x0045F1A0, 0x0011D3FE);  // 0011D3F9 call 0x0045F1A0
    c.ecx = c.esi + 0x8A8u;  // 0011D3FE lea ecx, [esi+0x8A8]
    W8(c.esp + 0x10u, uint8_t(0x2u));  // 0011D404 mov byte ptr [esp+0x10], 0x02
    CallAt(c, 0x00464B70, 0x0011D40E);  // 0011D409 call 0x00464B70
    c.ecx = c.esi + 0x87Cu;  // 0011D40E lea ecx, [esi+0x87C]
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 0011D414 mov byte ptr [esp+0x10], 0x01
    CallAt(c, 0x0045FE40, 0x0011D41E);  // 0011D419 call 0x0045FE40
    c.ecx = c.esi + 0x840u;  // 0011D41E lea ecx, [esi+0x840]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0011D424 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0078D8A0, 0x0011D42E);  // 0011D429 call 0x0078D8A0
    c.ecx = c.esi;  // 0011D42E mov ecx, esi
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0011D430 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011AD40, 0x0011D43D);  // 0011D438 call 0x0011AD40
    c.ecx = R32(c.esp + 0x8u);  // 0011D43D mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0011D441 pop esi
    W32(c.fs_base, c.ecx);  // 0011D442 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011D449 add esp, 0x10
    return Ret(c);  // 0011D44C ret
}

// DragonsTeethWadLevel_DeletingDtor (0011D450): dragons_teeth_wad::Level's destructor (0x11D470), freed when the flag asks
void DragonsTeethWadLevel_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0011D450 push esi
    c.esi = c.ecx;  // 0011D451 mov esi, ecx
    CallAt(c, 0x0011D470, 0x0011D458);  // 0011D453 call 0x0011D470
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0011D45D jz 0x0011D468
        Push(c, c.esi);  // 0011D45F push esi
        CallAt(c, 0x002F5E10, 0x0011D465);  // 0011D460 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011D465 add esp, 0x04
    }
    c.eax = c.esi;  // 0011D468 mov eax, esi
    c.esi = Pop(c);  // 0011D46A pop esi
    return Ret(c, 0x4);  // 0011D46B ret 0x04
}

// DragonsTeethWadLevel_Dtor (0011D470): dragons_teeth_wad::Level's destructor: frees its buffer and list, then util_wad::Level's (0x11AD40)
void DragonsTeethWadLevel_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0011D470 push 0xFFFFFFFF
    Push(c, 0x36AFA6u);  // 0011D472 push 0x36AFA6
    c.eax = R32(c.fs_base);  // 0011D477 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011D47D push eax
    W32(c.fs_base, c.esp);  // 0011D47E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011D485 push ecx
    Push(c, c.esi);  // 0011D486 push esi
    c.esi = c.ecx;  // 0011D487 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0011D489 mov [esp+0x04], esi
    W32(c.esi, 0x823508u);  // 0011D48D mov dword ptr [esi], 0x823508
    c.eax = R32(c.esi + 0x8FCu);  // 0011D493 mov eax, [esi+0x8FC]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x1u);  // 0011D49B mov dword ptr [esp+0x10], 0x01
    if (ua != 0) {  // 0011D4A3 jz 0x0011D4AE
        Push(c, c.eax);  // 0011D4A5 push eax
        CallAt(c, 0x002F5E10, 0x0011D4AB);  // 0011D4A6 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011D4AB add esp, 0x04
    }
    c.ecx = c.esi + 0x8ACu;  // 0011D4AE lea ecx, [esi+0x8AC]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0011D4B4 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0045EBE0, 0x0011D4BE);  // 0011D4B9 call 0x0045EBE0
    c.ecx = c.esi;  // 0011D4BE mov ecx, esi
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0011D4C0 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011AD40, 0x0011D4CD);  // 0011D4C8 call 0x0011AD40
    c.ecx = R32(c.esp + 0x8u);  // 0011D4CD mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0011D4D1 pop esi
    W32(c.fs_base, c.ecx);  // 0011D4D2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011D4D9 add esp, 0x10
    return Ret(c);  // 0011D4DC ret
}

// Char_IsAlpha (0011D4E0): 1 for an ASCII letter, else 0
void Char_IsAlpha(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 0011D4E0 mov al, byte ptr [esp+0x04]
    if (int8_t((c.eax & 0xFF)) >= int8_t(0x61u)) {  // 0011D4E6 jl 0x0011D4EC
        if (int8_t((c.eax & 0xFF)) <= int8_t(0x7Au)) goto loc_0011D4F4;  // 0011D4EA jle 0x0011D4F4
    }
    if (int8_t((c.eax & 0xFF)) < int8_t(0x41u)) goto loc_0011D4F7;  // 0011D4EE jl 0x0011D4F7
    if (int8_t((c.eax & 0xFF)) > int8_t(0x5Au)) goto loc_0011D4F7;  // 0011D4F2 jnle 0x0011D4F7
loc_0011D4F4:
    SetLow8(c.eax, 0x1u);  // 0011D4F4 mov al, 0x01
    return Ret(c);  // 0011D4F6 ret
loc_0011D4F7:
    SetLow8(c.eax, 0u);  // 0011D4F7 xor al, al
    return Ret(c);  // 0011D4F9 ret
}

// ScrIface_KeyOf (0011DA60): tail jump to the script interface's key of a text (0x9229E0)
void ScrIface_KeyOf(X86Context& c) {
    return Jump(c, R32(0x9229E0u));  // 0011DA60 jmp [0x009229E0]
}

// KeyCompare_Int (0011DA70): 1 when the text as an int (0x1EEB81) equals the value
void KeyCompare_Int(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0011DA70 mov eax, [esp+0x08]
    Push(c, c.eax);  // 0011DA74 push eax
    CallAt(c, 0x001EEB81, 0x0011DA7A);  // 0011DA75 call 0x001EEB81
    c.edx = R32(c.esp + 0x8u);  // 0011DA7A mov edx, [esp+0x08]
    c.ecx = 0u;  // 0011DA7E xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0011DA80 add esp, 0x04
    SetLow8(c.ecx, (c.edx == c.eax) ? 1u : 0u);  // 0011DA85 setz cl
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0011DA88 mov al, cl
    return Ret(c);  // 0011DA8A ret
}

// KeyCompare_Float (0011DA90): 1 when the text as a float (0x1EF056) equals the value
void KeyCompare_Float(X86Context& c) {
    double da = 0, db = 0;
    c.eax = R32(c.esp + 0x8u);  // 0011DA90 mov eax, [esp+0x08]
    Push(c, c.eax);  // 0011DA94 push eax
    CallAt(c, 0x001EF056, 0x0011DA9A);  // 0011DA95 call 0x001EF056
    x87_push(c, double(F(c.esp + 0x8u)));  // 0011DA9A fld [esp+0x08]
    c.esp = c.esp + 0x4u;  // 0011DA9E add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0011DAA1 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0011DAA3 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 0011DAA5 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0011DAA9 jp 0x0011DAB1
        c.eax = 0x1u;  // 0011DAAB mov eax, 0x01
        return Ret(c);  // 0011DAB0 ret
    }
    c.eax = 0u;  // 0011DAB1 xor eax, eax
    return Ret(c);  // 0011DAB3 ret
}

// KeyCallback_ReturnZero (0011DAE0): returns 0
void KeyCallback_ReturnZero(X86Context& c) {
    c.eax = 0u;  // 0011DAE0 xor eax, eax
    return Ret(c);  // 0011DAE2 ret
}

// ScrIface_Jump9E8 (0011DB20): tail jump to the script interface's 0x9229E8
void ScrIface_Jump9E8(X86Context& c) {
    return Jump(c, R32(0x9229E8u));  // 0011DB20 jmp [0x009229E8]
}

// ScrTriple_Zero (0011DB30): zeroes three fields and returns the object
void ScrTriple_Zero(X86Context& c) {
    c.eax = c.ecx;  // 0011DB30 mov eax, ecx
    c.ecx = 0u;  // 0011DB32 xor ecx, ecx
    W32(c.eax, c.ecx);  // 0011DB34 mov [eax], ecx
    W32(c.eax + 0x4u, c.ecx);  // 0011DB36 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.ecx);  // 0011DB39 mov [eax+0x08], ecx
    return Ret(c);  // 0011DB3C ret
}

// ScrString_FromIntA (0011DE70): a script string of an int (the format at 0x8325B8)
void ScrString_FromIntA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 0011DE70 mov eax, [esp+0x04]
    c.esp = c.esp - 0x10u;  // 0011DE74 sub esp, 0x10
    Push(c, c.esi);  // 0011DE77 push esi
    Push(c, c.eax);  // 0011DE78 push eax
    c.esi = c.ecx;  // 0011DE79 mov esi, ecx
    c.ecx = c.esp + 0x8u;  // 0011DE7B lea ecx, [esp+0x08]
    Push(c, 0x8325B8u);  // 0011DE7F push 0x8325B8
    Push(c, c.ecx);  // 0011DE84 push ecx
    CallAt(c, R32(0x922158u), 0x0011DE8B);  // 0011DE85 call [0x00922158]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x10u)));  // 0011DE8B mov dl, byte ptr [esp+0x10]
    c.esp = c.esp + 0xCu;  // 0011DE8F add esp, 0x0C
    c.ecx = 0u;  // 0011DE92 xor ecx, ecx
    ua = (c.edx & 0xFF);
    c.eax = c.esp + 0x4u;  // 0011DE96 lea eax, [esp+0x04]
    if (ua == 0) goto loc_0011DEA9;  // 0011DE9A jz 0x0011DEA9
    c.esp = c.esp;  // 0011DE9C lea esp, [esp]
loc_0011DEA0:
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 0011DEA0 mov dl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 0011DEA3 inc eax
    c.ecx = c.ecx + 1u;  // 0011DEA4 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_0011DEA0;  // 0011DEA7 jnz 0x0011DEA0
loc_0011DEA9:
    Push(c, 0x0u);  // 0011DEA9 push 0x00
    Push(c, c.ecx);  // 0011DEAB push ecx
    c.edx = c.esp + 0xCu;  // 0011DEAC lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0011DEB0 push edx
    CallAt(c, 0x0011DCD0, 0x0011DEB6);  // 0011DEB1 call 0x0011DCD0
    W32(c.esi, c.eax);  // 0011DEB6 mov [esi], eax
    c.esp = c.esp + 0xCu;  // 0011DEB8 add esp, 0x0C
    c.eax = c.esi;  // 0011DEBB mov eax, esi
    c.esi = Pop(c);  // 0011DEBD pop esi
    c.esp = c.esp + 0x10u;  // 0011DEBE add esp, 0x10
    return Ret(c, 0x4);  // 0011DEC1 ret 0x04
}

// ScrString_FromFloatA (0011DF30): a script string of a float (the format at 0x8324D4)
void ScrString_FromFloatA(X86Context& c) {
    uint32_t ua = 0;
    x87_push(c, double(F(c.esp + 0x4u)));  // 0011DF30 fld [esp+0x04]
    c.esp = c.esp - 0x80u;  // 0011DF34 sub esp, 0x80
    Push(c, c.esi);  // 0011DF3A push esi
    c.esp = c.esp - 0x8u;  // 0011DF3B sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0011DF3E fstp [esp]
    c.eax = c.esp + 0xCu;  // 0011DF41 lea eax, [esp+0x0C]
    Push(c, 0x8324D4u);  // 0011DF45 push 0x8324D4
    Push(c, c.eax);  // 0011DF4A push eax
    c.esi = c.ecx;  // 0011DF4B mov esi, ecx
    CallAt(c, R32(0x922158u), 0x0011DF53);  // 0011DF4D call [0x00922158]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x14u)));  // 0011DF53 mov dl, byte ptr [esp+0x14]
    c.esp = c.esp + 0x10u;  // 0011DF57 add esp, 0x10
    c.ecx = 0u;  // 0011DF5A xor ecx, ecx
    ua = (c.edx & 0xFF);
    c.eax = c.esp + 0x4u;  // 0011DF5E lea eax, [esp+0x04]
    if (ua == 0) goto loc_0011DF6D;  // 0011DF62 jz 0x0011DF6D
loc_0011DF64:
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 0011DF64 mov dl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 0011DF67 inc eax
    c.ecx = c.ecx + 1u;  // 0011DF68 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_0011DF64;  // 0011DF6B jnz 0x0011DF64
loc_0011DF6D:
    Push(c, 0x0u);  // 0011DF6D push 0x00
    Push(c, c.ecx);  // 0011DF6F push ecx
    c.ecx = c.esp + 0xCu;  // 0011DF70 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011DF74 push ecx
    CallAt(c, 0x0011DCD0, 0x0011DF7A);  // 0011DF75 call 0x0011DCD0
    W32(c.esi, c.eax);  // 0011DF7A mov [esi], eax
    c.esp = c.esp + 0xCu;  // 0011DF7C add esp, 0x0C
    c.eax = c.esi;  // 0011DF7F mov eax, esi
    c.esi = Pop(c);  // 0011DF81 pop esi
    c.esp = c.esp + 0x80u;  // 0011DF82 add esp, 0x80
    return Ret(c, 0x4);  // 0011DF88 ret 0x04
}

// ScrString_FromIntC (0011E050): a script string of an int (the format at 0x8325B8)
void ScrString_FromIntC(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 0011E050 mov eax, [esp+0x04]
    c.esp = c.esp - 0x10u;  // 0011E054 sub esp, 0x10
    Push(c, c.esi);  // 0011E057 push esi
    Push(c, c.eax);  // 0011E058 push eax
    c.esi = c.ecx;  // 0011E059 mov esi, ecx
    c.ecx = c.esp + 0x8u;  // 0011E05B lea ecx, [esp+0x08]
    Push(c, 0x8325B8u);  // 0011E05F push 0x8325B8
    Push(c, c.ecx);  // 0011E064 push ecx
    CallAt(c, R32(0x922158u), 0x0011E06B);  // 0011E065 call [0x00922158]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x10u)));  // 0011E06B mov dl, byte ptr [esp+0x10]
    c.esp = c.esp + 0xCu;  // 0011E06F add esp, 0x0C
    c.ecx = 0u;  // 0011E072 xor ecx, ecx
    ua = (c.edx & 0xFF);
    c.eax = c.esp + 0x4u;  // 0011E076 lea eax, [esp+0x04]
    if (ua == 0) goto loc_0011E089;  // 0011E07A jz 0x0011E089
    c.esp = c.esp;  // 0011E07C lea esp, [esp]
loc_0011E080:
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 0011E080 mov dl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 0011E083 inc eax
    c.ecx = c.ecx + 1u;  // 0011E084 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_0011E080;  // 0011E087 jnz 0x0011E080
loc_0011E089:
    Push(c, 0x0u);  // 0011E089 push 0x00
    Push(c, c.ecx);  // 0011E08B push ecx
    c.edx = c.esp + 0xCu;  // 0011E08C lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0011E090 push edx
    CallAt(c, 0x0011DCD0, 0x0011E096);  // 0011E091 call 0x0011DCD0
    W32(c.esi, c.eax);  // 0011E096 mov [esi], eax
    c.esp = c.esp + 0xCu;  // 0011E098 add esp, 0x0C
    c.eax = c.esi;  // 0011E09B mov eax, esi
    c.esi = Pop(c);  // 0011E09D pop esi
    c.esp = c.esp + 0x10u;  // 0011E09E add esp, 0x10
    return Ret(c, 0x4);  // 0011E0A1 ret 0x04
}

// ScrString_FromBool (0011E0B0): a script string "true" or "false" (0x833C78, 0x833C80)
void ScrString_FromBool(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 0011E0B0 mov al, byte ptr [esp+0x04]
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 0011E0B6 push esi
    c.esi = c.ecx;  // 0011E0B7 mov esi, ecx
    Push(c, 0x0u);  // 0011E0B9 push 0x00
    if (ua != 0) {  // 0011E0BB jz 0x0011E0D4
        Push(c, 0x4u);  // 0011E0BD push 0x04
        Push(c, 0x833C78u);  // 0011E0BF push 0x833C78
        CallAt(c, 0x0011DCD0, 0x0011E0C9);  // 0011E0C4 call 0x0011DCD0
        W32(c.esi, c.eax);  // 0011E0C9 mov [esi], eax
        c.esp = c.esp + 0xCu;  // 0011E0CB add esp, 0x0C
        c.eax = c.esi;  // 0011E0CE mov eax, esi
        c.esi = Pop(c);  // 0011E0D0 pop esi
        return Ret(c, 0x4);  // 0011E0D1 ret 0x04
    }
    Push(c, 0x5u);  // 0011E0D4 push 0x05
    Push(c, 0x833C80u);  // 0011E0D6 push 0x833C80
    CallAt(c, 0x0011DCD0, 0x0011E0E0);  // 0011E0DB call 0x0011DCD0
    W32(c.esi, c.eax);  // 0011E0E0 mov [esi], eax
    c.esp = c.esp + 0xCu;  // 0011E0E2 add esp, 0x0C
    c.eax = c.esi;  // 0011E0E5 mov eax, esi
    c.esi = Pop(c);  // 0011E0E7 pop esi
    return Ret(c, 0x4);  // 0011E0E8 ret 0x04
}

// ScrString_SetFloat (0011E130): sets a script string to a float's text (the format at 0x8325B4)
void ScrString_SetFloat(X86Context& c) {
    x87_push(c, double(F(c.esp + 0x4u)));  // 0011E130 fld [esp+0x04]
    c.esp = c.esp - 0x10u;  // 0011E134 sub esp, 0x10
    Push(c, c.esi);  // 0011E137 push esi
    c.esp = c.esp - 0x8u;  // 0011E138 sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0011E13B fstp [esp]
    c.eax = c.esp + 0xCu;  // 0011E13E lea eax, [esp+0x0C]
    Push(c, 0x8325B4u);  // 0011E142 push 0x8325B4
    Push(c, c.eax);  // 0011E147 push eax
    c.esi = c.ecx;  // 0011E148 mov esi, ecx
    CallAt(c, R32(0x922158u), 0x0011E150);  // 0011E14A call [0x00922158]
    c.esp = c.esp + 0x10u;  // 0011E150 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0011E153 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0011E157 push ecx
    c.ecx = c.esi;  // 0011E158 mov ecx, esi
    CallAt(c, 0x0011DD20, 0x0011E15F);  // 0011E15A call 0x0011DD20   <<ScriptString_SetText*
    c.eax = c.esi;  // 0011E15F mov eax, esi
    c.esi = Pop(c);  // 0011E161 pop esi
    c.esp = c.esp + 0x10u;  // 0011E162 add esp, 0x10
    return Ret(c, 0x4);  // 0011E165 ret 0x04
}

// ScrString_SetVec3 (0011E170): sets a script string to a vector's text (the format at 0x823514)
void ScrString_SetVec3(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0011E170 mov eax, [esp+0x04]
    x87_push(c, double(F(c.eax + 0x8u)));  // 0011E174 fld [eax+0x08]
    c.esp = c.esp - 0x40u;  // 0011E177 sub esp, 0x40
    Push(c, c.esi);  // 0011E17A push esi
    c.esp = c.esp - 0x18u;  // 0011E17B sub esp, 0x18
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0011E17E fstp [esp+0x10]
    c.esi = c.ecx;  // 0011E182 mov esi, ecx
    x87_push(c, double(F(c.eax + 0x4u)));  // 0011E184 fld [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0011E187 fstp [esp+0x08]
    x87_push(c, double(F(c.eax)));  // 0011E18B fld [eax]
    c.eax = c.esp + 0x1Cu;  // 0011E18D lea eax, [esp+0x1C]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0011E191 fstp [esp]
    Push(c, 0x823514u);  // 0011E194 push 0x823514
    Push(c, c.eax);  // 0011E199 push eax
    CallAt(c, R32(0x922158u), 0x0011E1A0);  // 0011E19A call [0x00922158]
    c.esp = c.esp + 0x20u;  // 0011E1A0 add esp, 0x20
    c.ecx = c.esp + 0x4u;  // 0011E1A3 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0011E1A7 push ecx
    c.ecx = c.esi;  // 0011E1A8 mov ecx, esi
    CallAt(c, 0x0011DD20, 0x0011E1AF);  // 0011E1AA call 0x0011DD20   <<ScriptString_SetText*
    c.eax = c.esi;  // 0011E1AF mov eax, esi
    c.esi = Pop(c);  // 0011E1B1 pop esi
    c.esp = c.esp + 0x40u;  // 0011E1B2 add esp, 0x40
    return Ret(c, 0x4);  // 0011E1B5 ret 0x04
}

// ScrString_KeyEquals (0011E3F0): 1 when the key of a script string's text equals the value
void ScrString_KeyEquals(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0011E3F0 mov eax, [esp+0x08]
    c.eax = R32(c.eax);  // 0011E3F4 mov eax, [eax]
    if (c.eax != 0) {  // 0011E3F8 jz 0x0011E3FF
        c.eax = c.eax + 0x6u;  // 0011E3FA add eax, 0x06
        goto loc_0011E401;  // 0011E3FD jmp 0x0011E401
    }
    c.eax = 0u;  // 0011E3FF xor eax, eax
loc_0011E401:
    Push(c, c.eax);  // 0011E401 push eax
    CallAt(c, R32(0x9229E4u), 0x0011E408);  // 0011E402 call [0x009229E4]
    c.edx = R32(c.esp + 0x8u);  // 0011E408 mov edx, [esp+0x08]
    c.ecx = 0u;  // 0011E40C xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0011E40E add esp, 0x04
    SetLow8(c.ecx, (c.edx == c.eax) ? 1u : 0u);  // 0011E413 setz cl
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0011E416 mov al, cl
    return Ret(c);  // 0011E418 ret
}

// ScrString_KeyEqualsR (0011E420): 1 when the key of a script string's text equals the value (arguments the other way)
void ScrString_KeyEqualsR(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0011E420 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 0011E424 mov eax, [eax]
    if (c.eax != 0) {  // 0011E428 jz 0x0011E42F
        c.eax = c.eax + 0x6u;  // 0011E42A add eax, 0x06
        goto loc_0011E431;  // 0011E42D jmp 0x0011E431
    }
    c.eax = 0u;  // 0011E42F xor eax, eax
loc_0011E431:
    Push(c, c.eax);  // 0011E431 push eax
    CallAt(c, R32(0x9229E4u), 0x0011E438);  // 0011E432 call [0x009229E4]
    c.edx = R32(c.esp + 0xCu);  // 0011E438 mov edx, [esp+0x0C]
    c.ecx = 0u;  // 0011E43C xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0011E43E add esp, 0x04
    SetLow8(c.ecx, (c.edx == c.eax) ? 1u : 0u);  // 0011E443 setz cl
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0011E446 mov al, cl
    return Ret(c);  // 0011E448 ret
}

// ScrString_KeyDiffers (0011E450): 1 when the key of a script string's text differs from the value
void ScrString_KeyDiffers(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0011E450 mov eax, [esp+0x08]
    c.eax = R32(c.eax);  // 0011E454 mov eax, [eax]
    if (c.eax != 0) {  // 0011E458 jz 0x0011E45F
        c.eax = c.eax + 0x6u;  // 0011E45A add eax, 0x06
        goto loc_0011E461;  // 0011E45D jmp 0x0011E461
    }
    c.eax = 0u;  // 0011E45F xor eax, eax
loc_0011E461:
    Push(c, c.eax);  // 0011E461 push eax
    CallAt(c, R32(0x9229E4u), 0x0011E468);  // 0011E462 call [0x009229E4]
    c.edx = R32(c.esp + 0x8u);  // 0011E468 mov edx, [esp+0x08]
    c.ecx = 0u;  // 0011E46C xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0011E46E add esp, 0x04
    SetLow8(c.ecx, (c.edx != c.eax) ? 1u : 0u);  // 0011E473 setnz cl
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0011E476 mov al, cl
    return Ret(c);  // 0011E478 ret
}

// ScrString_KeyDiffersR (0011E480): 1 when the key of a script string's text differs from the value (arguments the other way)
void ScrString_KeyDiffersR(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0011E480 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 0011E484 mov eax, [eax]
    if (c.eax != 0) {  // 0011E488 jz 0x0011E48F
        c.eax = c.eax + 0x6u;  // 0011E48A add eax, 0x06
        goto loc_0011E491;  // 0011E48D jmp 0x0011E491
    }
    c.eax = 0u;  // 0011E48F xor eax, eax
loc_0011E491:
    Push(c, c.eax);  // 0011E491 push eax
    CallAt(c, R32(0x9229E4u), 0x0011E498);  // 0011E492 call [0x009229E4]
    c.edx = R32(c.esp + 0xCu);  // 0011E498 mov edx, [esp+0x0C]
    c.ecx = 0u;  // 0011E49C xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0011E49E add esp, 0x04
    SetLow8(c.ecx, (c.edx != c.eax) ? 1u : 0u);  // 0011E4A3 setnz cl
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0011E4A6 mov al, cl
    return Ret(c);  // 0011E4A8 ret
}
}  // namespace
DECOMP_FUNC(0011CCB0) { decomp::TroinaWadLevel_DeletingDtor(ctx); }
DECOMP_FUNC(0011CCD0) { decomp::TroinaWadLevel_Dtor(ctx); }
DECOMP_FUNC(0011CD30) { decomp::ScrObj_GetString_A98(ctx); }
DECOMP_FUNC(0011CDA0) { decomp::Wad_Call52BD10(ctx); }
DECOMP_FUNC(0011CDF0) { decomp::OmahaBeachWadLevel_DeletingDtor(ctx); }
DECOMP_FUNC(0011D010) { decomp::ScrIface_Call5C8(ctx); }
DECOMP_FUNC(0011D040) { decomp::ScrParams_InitDefaults(ctx); }
DECOMP_FUNC(0011D0D0) { decomp::KeyTable_GetOrAdd4FCDC42E(ctx); }
DECOMP_FUNC(0011D130) { decomp::Mons1WadLevel_DeletingDtor(ctx); }
DECOMP_FUNC(0011D150) { decomp::Mons1WadLevel_Dtor(ctx); }
DECOMP_FUNC(0011D200) { decomp::EilendorfWadLevel_DeletingDtor(ctx); }
DECOMP_FUNC(0011D220) { decomp::EilendorfWadLevel_Dtor(ctx); }
DECOMP_FUNC(0011D2D0) { decomp::ScrRecord_Construct(ctx); }
DECOMP_FUNC(0011D370) { decomp::BuchholzWadLevel_DeletingDtor(ctx); }
DECOMP_FUNC(0011D390) { decomp::BuchholzWadLevel_Dtor(ctx); }
DECOMP_FUNC(0011D450) { decomp::DragonsTeethWadLevel_DeletingDtor(ctx); }
DECOMP_FUNC(0011D470) { decomp::DragonsTeethWadLevel_Dtor(ctx); }
DECOMP_FUNC(0011D4E0) { decomp::Char_IsAlpha(ctx); }
DECOMP_FUNC(0011DA60) { decomp::ScrIface_KeyOf(ctx); }
DECOMP_FUNC(0011DA70) { decomp::KeyCompare_Int(ctx); }
DECOMP_FUNC(0011DA90) { decomp::KeyCompare_Float(ctx); }
DECOMP_FUNC(0011DAE0) { decomp::KeyCallback_ReturnZero(ctx); }
DECOMP_FUNC(0011DB20) { decomp::ScrIface_Jump9E8(ctx); }
DECOMP_FUNC(0011DB30) { decomp::ScrTriple_Zero(ctx); }
DECOMP_FUNC(0011DE70) { decomp::ScrString_FromIntA(ctx); }
DECOMP_FUNC(0011DF30) { decomp::ScrString_FromFloatA(ctx); }
DECOMP_FUNC(0011E050) { decomp::ScrString_FromIntC(ctx); }
DECOMP_FUNC(0011E0B0) { decomp::ScrString_FromBool(ctx); }
DECOMP_FUNC(0011E130) { decomp::ScrString_SetFloat(ctx); }
DECOMP_FUNC(0011E170) { decomp::ScrString_SetVec3(ctx); }
DECOMP_FUNC(0011E3F0) { decomp::ScrString_KeyEquals(ctx); }
DECOMP_FUNC(0011E420) { decomp::ScrString_KeyEqualsR(ctx); }
DECOMP_FUNC(0011E450) { decomp::ScrString_KeyDiffers(ctx); }
DECOMP_FUNC(0011E480) { decomp::ScrString_KeyDiffersR(ctx); }

// ---- a1 round 1 ----
// Agent 1, round 1: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// ScriptString_IsEmpty (00011200): al 1 when the script string (ecx) is unset, or its text (+6) is empty
void ScriptString_IsEmpty(X86Context& c) {
    c.eax = R32(c.ecx);  // 00011200 mov eax, [ecx]
    if (c.eax == 0) goto loc_00011213;  // 00011204 jz 0x00011213
    c.eax = c.eax + 0x6u;  // 00011206 add eax, 0x06
    if (c.eax == 0) goto loc_00011213;  // 00011209 jz 0x00011213
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_00011213;  // 0001120E jz 0x00011213
    SetLow8(c.eax, 0u);  // 00011210 xor al, al
    return Ret(c);  // 00011212 ret
loc_00011213:
    SetLow8(c.eax, 0x1u);  // 00011213 mov al, 0x01
    return Ret(c);  // 00011215 ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(00011200) { decomp::ScriptString_IsEmpty(ctx); }

// ---- a1 round 2 ----
// Agent 1, round 2: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// ScrStringArray_FreeData (0001B7B0): a script string array's strings released (0x11D640 each) and its data freed (small heap 0x95F4A4 when it owns it, else the heap 0x95F4A0)
void ScrStringArray_FreeData(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 0001B7B0 push ebx
    c.ebx = c.ecx;  // 0001B7B1 mov ebx, ecx
    Push(c, c.esi);  // 0001B7B3 push esi
    c.esi = R32(c.ebx);  // 0001B7B4 mov esi, [ebx]
    if (c.esi == 0) goto loc_0001B800;  // 0001B7B8 jz 0x0001B800
    c.eax = R32(c.ebx + 0x8u);  // 0001B7BA mov eax, [ebx+0x08]
    Push(c, c.edi);  // 0001B7BD push edi
    c.edi = c.esi + c.eax * 4;  // 0001B7BE lea edi, [esi+eax*4]
    if (c.esi == c.edi) goto loc_0001B7D3;  // 0001B7C3 jz 0x0001B7D3
loc_0001B7C5:
    c.ecx = c.esi;  // 0001B7C5 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0001B7CC);  // 0001B7C7 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 0001B7CC add esi, 0x04
    if (c.esi != c.edi) goto loc_0001B7C5;  // 0001B7D1 jnz 0x0001B7C5
loc_0001B7D3:
    c.ebx = R32(c.ebx);  // 0001B7D3 mov ebx, [ebx]
    c.ecx = R32(0x95F4A4u);  // 0001B7D5 mov ecx, [0x0095F4A4]
    Push(c, c.ebx);  // 0001B7DB push ebx
    CallAt(c, 0x00044960, 0x0001B7E1);  // 0001B7DC call 0x00044960
    ua = (c.eax & 0xFF);
    c.edi = Pop(c);  // 0001B7E3 pop edi
    Push(c, c.ebx);  // 0001B7E4 push ebx
    if (ua != 0) {  // 0001B7E5 jz 0x0001B7F5
        c.ecx = R32(0x95F4A4u);  // 0001B7E7 mov ecx, [0x0095F4A4]
        CallAt(c, 0x00044910, 0x0001B7F2);  // 0001B7ED call 0x00044910
        c.esi = Pop(c);  // 0001B7F2 pop esi
        c.ebx = Pop(c);  // 0001B7F3 pop ebx
        return Ret(c);  // 0001B7F4 ret
    }
    c.ecx = R32(0x95F4A0u);  // 0001B7F5 mov ecx, [0x0095F4A0]
    CallAt(c, 0x00042E30, 0x0001B800);  // 0001B7FB call 0x00042E30
loc_0001B800:
    c.esi = Pop(c);  // 0001B800 pop esi
    c.ebx = Pop(c);  // 0001B801 pop ebx
    return Ret(c);  // 0001B802 ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(0001B7B0) { decomp::ScrStringArray_FreeData(ctx); }

// ---- a1 round 3 ----
// Agent 1, round 3: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// ScrStringArray_PushBack (00015BE0): a script-string array (ecx) grown when full (ScrStringArray_AllocData, each string copied, ScrStringArray_FreeData) and the string appended
void ScrStringArray_PushBack(X86Context& c) {
    Push(c, c.esi);  // 00015BE0 push esi
    c.esi = c.ecx;  // 00015BE1 mov esi, ecx
    c.eax = R32(c.esi + 0x8u);  // 00015BE3 mov eax, [esi+0x08]
    if (c.eax < R32(c.esi + 0x4u)) goto loc_00015C3B;  // 00015BE9 jb 0x00015C3B
    Push(c, c.ebx);  // 00015BEB push ebx
    Push(c, c.ebp);  // 00015BEC push ebp
    c.ebp = c.eax + 0x4u;  // 00015BED lea ebp, [eax+0x04]
    Push(c, c.edi);  // 00015BF0 push edi
    c.eax = c.eax + 1u;  // 00015BF1 inc eax
    Push(c, c.eax);  // 00015BF2 push eax
    Push(c, c.ebp);  // 00015BF3 push ebp
    c.ecx = c.esi;  // 00015BF4 mov ecx, esi
    CallAt(c, 0x0001B740, 0x00015BFB);  // 00015BF6 call 0x0001B740
    c.ebx = c.eax;  // 00015BFB mov ebx, eax
    c.eax = R32(c.esi + 0x8u);  // 00015BFD mov eax, [esi+0x08]
    c.edi = 0u;  // 00015C00 xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_00015C2C;  // 00015C04 jbe 0x00015C2C
    goto loc_00015C10;  // 00015C06 jmp 0x00015C10
loc_00015C10:
    c.ecx = R32(c.esi);  // 00015C10 mov ecx, [esi]
    c.eax = c.edi * 4;  // 00015C12 lea eax, [edi*4]
    c.ecx = c.ecx + c.eax;  // 00015C19 add ecx, eax
    Push(c, c.ecx);  // 00015C1B push ecx
    c.ecx = c.eax + c.ebx * 1;  // 00015C1C lea ecx, [eax+ebx*1]
    CallAt(c, 0x0011D600, 0x00015C24);  // 00015C1F call 0x0011D600
    c.eax = R32(c.esi + 0x8u);  // 00015C24 mov eax, [esi+0x08]
    c.edi = c.edi + 1u;  // 00015C27 inc edi
    if (c.edi < c.eax) goto loc_00015C10;  // 00015C2A jb 0x00015C10
loc_00015C2C:
    c.ecx = c.esi;  // 00015C2C mov ecx, esi
    CallAt(c, 0x0001B7B0, 0x00015C33);  // 00015C2E call 0x0001B7B0
    c.edi = Pop(c);  // 00015C33 pop edi
    W32(c.esi + 0x4u, c.ebp);  // 00015C34 mov [esi+0x04], ebp
    c.ebp = Pop(c);  // 00015C37 pop ebp
    W32(c.esi, c.ebx);  // 00015C38 mov [esi], ebx
    c.ebx = Pop(c);  // 00015C3A pop ebx
loc_00015C3B:
    c.eax = R32(c.esi + 0x8u);  // 00015C3B mov eax, [esi+0x08]
    c.edx = R32(c.esi);  // 00015C3E mov edx, [esi]
    c.ecx = c.edx + c.eax * 4;  // 00015C40 lea ecx, [edx+eax*4]
    c.eax = c.eax + 1u;  // 00015C43 inc eax
    W32(c.esi + 0x8u, c.eax);  // 00015C44 mov [esi+0x08], eax
    c.esi = Pop(c);  // 00015C47 pop esi
    return Jump(c, 0x0011D600);  // 00015C48 jmp 0x0011D600
}

}  // namespace
}  // namespace
DECOMP_FUNC(00015BE0) { decomp::ScrStringArray_PushBack(ctx); }

// ---- a1 round 6 ----
// Agent 1, round 6: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// ScrClass_00819a34_Dtor (0011CE10): a script class's destructor: its arrays freed (Scr_Free), its hash maps destroyed and its script strings released
void ScrClass_00819a34_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0011CE10 push 0xFFFFFFFF
    Push(c, 0x35F760u);  // 0011CE12 push 0x35F760
    c.eax = R32(c.fs_base);  // 0011CE17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011CE1D push eax
    W32(c.fs_base, c.esp);  // 0011CE1E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011CE25 push ecx
    Push(c, c.esi);  // 0011CE26 push esi
    c.esi = c.ecx;  // 0011CE27 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0011CE29 mov [esp+0x04], esi
    W32(c.esi, 0x819A34u);  // 0011CE2D mov dword ptr [esi], 0x819A34
    c.eax = R32(c.esi + 0xA94u);  // 0011CE33 mov eax, [esi+0xA94]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x14u);  // 0011CE3B mov dword ptr [esp+0x10], 0x14
    if (ua != 0) {  // 0011CE43 jz 0x0011CE4E
        Push(c, c.eax);  // 0011CE45 push eax
        CallAt(c, 0x002F5E10, 0x0011CE4B);  // 0011CE46 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011CE4B add esp, 0x04
    }
    c.eax = R32(c.esi + 0xA60u);  // 0011CE4E mov eax, [esi+0xA60]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x13u));  // 0011CE56 mov byte ptr [esp+0x10], 0x13
    if (ua != 0) {  // 0011CE5B jz 0x0011CE66
        Push(c, c.eax);  // 0011CE5D push eax
        CallAt(c, 0x002F5E10, 0x0011CE63);  // 0011CE5E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011CE63 add esp, 0x04
    }
    c.eax = R32(c.esi + 0xA48u);  // 0011CE66 mov eax, [esi+0xA48]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x12u));  // 0011CE6E mov byte ptr [esp+0x10], 0x12
    if (ua != 0) {  // 0011CE73 jz 0x0011CE7E
        Push(c, c.eax);  // 0011CE75 push eax
        CallAt(c, 0x002F5E10, 0x0011CE7B);  // 0011CE76 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011CE7B add esp, 0x04
    }
    c.eax = R32(c.esi + 0xA3Cu);  // 0011CE7E mov eax, [esi+0xA3C]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x11u));  // 0011CE86 mov byte ptr [esp+0x10], 0x11
    if (ua != 0) {  // 0011CE8B jz 0x0011CE96
        Push(c, c.eax);  // 0011CE8D push eax
        CallAt(c, 0x002F5E10, 0x0011CE93);  // 0011CE8E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011CE93 add esp, 0x04
    }
    c.eax = R32(c.esi + 0xA08u);  // 0011CE96 mov eax, [esi+0xA08]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x10u));  // 0011CE9E mov byte ptr [esp+0x10], 0x10
    if (ua != 0) {  // 0011CEA3 jz 0x0011CEAE
        Push(c, c.eax);  // 0011CEA5 push eax
        CallAt(c, 0x002F5E10, 0x0011CEAB);  // 0011CEA6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011CEAB add esp, 0x04
    }
    c.eax = R32(c.esi + 0x9F8u);  // 0011CEAE mov eax, [esi+0x9F8]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0xFu));  // 0011CEB6 mov byte ptr [esp+0x10], 0x0F
    if (ua != 0) {  // 0011CEBB jz 0x0011CEC6
        Push(c, c.eax);  // 0011CEBD push eax
        CallAt(c, 0x002F5E10, 0x0011CEC3);  // 0011CEBE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011CEC3 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x9D8u);  // 0011CEC6 mov eax, [esi+0x9D8]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0xEu));  // 0011CECE mov byte ptr [esp+0x10], 0x0E
    if (ua != 0) {  // 0011CED3 jz 0x0011CEDE
        Push(c, c.eax);  // 0011CED5 push eax
        CallAt(c, 0x002F5E10, 0x0011CEDB);  // 0011CED6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011CEDB add esp, 0x04
    }
    c.eax = R32(c.esi + 0x9CCu);  // 0011CEDE mov eax, [esi+0x9CC]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0xDu));  // 0011CEE6 mov byte ptr [esp+0x10], 0x0D
    if (ua != 0) {  // 0011CEEB jz 0x0011CEF6
        Push(c, c.eax);  // 0011CEED push eax
        CallAt(c, 0x002F5E10, 0x0011CEF3);  // 0011CEEE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011CEF3 add esp, 0x04
    }
    c.ecx = c.esi + 0x984u;  // 0011CEF6 lea ecx, [esi+0x984]
    W8(c.esp + 0x10u, uint8_t(0xCu));  // 0011CEFC mov byte ptr [esp+0x10], 0x0C
    CallAt(c, 0x0045EBE0, 0x0011CF06);  // 0011CF01 call 0x0045EBE0
    c.eax = R32(c.esi + 0x978u);  // 0011CF06 mov eax, [esi+0x978]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0xBu));  // 0011CF0E mov byte ptr [esp+0x10], 0x0B
    if (ua != 0) {  // 0011CF13 jz 0x0011CF1E
        Push(c, c.eax);  // 0011CF15 push eax
        CallAt(c, 0x002F5E10, 0x0011CF1B);  // 0011CF16 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011CF1B add esp, 0x04
    }
    c.ecx = c.esi + 0x938u;  // 0011CF1E lea ecx, [esi+0x938]
    W8(c.esp + 0x10u, uint8_t(0xAu));  // 0011CF24 mov byte ptr [esp+0x10], 0x0A
    CallAt(c, 0x0045EC50, 0x0011CF2E);  // 0011CF29 call 0x0045EC50
    c.ecx = c.esi + 0x910u;  // 0011CF2E lea ecx, [esi+0x910]
    W8(c.esp + 0x10u, uint8_t(0x9u));  // 0011CF34 mov byte ptr [esp+0x10], 0x09
    CallAt(c, 0x0045EC50, 0x0011CF3E);  // 0011CF39 call 0x0045EC50
    c.ecx = c.esi + 0x908u;  // 0011CF3E lea ecx, [esi+0x908]
    W8(c.esp + 0x10u, uint8_t(0x8u));  // 0011CF44 mov byte ptr [esp+0x10], 0x08
    CallAt(c, 0x0011D640, 0x0011CF4E);  // 0011CF49 call 0x0011D640
    c.ecx = c.esi + 0x904u;  // 0011CF4E lea ecx, [esi+0x904]
    W8(c.esp + 0x10u, uint8_t(0x7u));  // 0011CF54 mov byte ptr [esp+0x10], 0x07
    CallAt(c, 0x0011D640, 0x0011CF5E);  // 0011CF59 call 0x0011D640
    c.ecx = c.esi + 0x8DCu;  // 0011CF5E lea ecx, [esi+0x8DC]
    W8(c.esp + 0x10u, uint8_t(0x6u));  // 0011CF64 mov byte ptr [esp+0x10], 0x06
    CallAt(c, 0x0045EC50, 0x0011CF6E);  // 0011CF69 call 0x0045EC50
    c.eax = R32(c.esi + 0x8D0u);  // 0011CF6E mov eax, [esi+0x8D0]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x5u));  // 0011CF76 mov byte ptr [esp+0x10], 0x05
    if (ua != 0) {  // 0011CF7B jz 0x0011CF86
        Push(c, c.eax);  // 0011CF7D push eax
        CallAt(c, 0x002F5E10, 0x0011CF83);  // 0011CF7E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011CF83 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x8C4u);  // 0011CF86 mov eax, [esi+0x8C4]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x4u));  // 0011CF8E mov byte ptr [esp+0x10], 0x04
    if (ua != 0) {  // 0011CF93 jz 0x0011CF9E
        Push(c, c.eax);  // 0011CF95 push eax
        CallAt(c, 0x002F5E10, 0x0011CF9B);  // 0011CF96 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011CF9B add esp, 0x04
    }
    c.ecx = c.esi + 0x8B4u;  // 0011CF9E lea ecx, [esi+0x8B4]
    W8(c.esp + 0x10u, uint8_t(0x3u));  // 0011CFA4 mov byte ptr [esp+0x10], 0x03
    CallAt(c, 0x0011D640, 0x0011CFAE);  // 0011CFA9 call 0x0011D640
    c.eax = R32(c.esi + 0x8A4u);  // 0011CFAE mov eax, [esi+0x8A4]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x2u));  // 0011CFB6 mov byte ptr [esp+0x10], 0x02
    if (ua != 0) {  // 0011CFBB jz 0x0011CFC6
        Push(c, c.eax);  // 0011CFBD push eax
        CallAt(c, 0x002F5E10, 0x0011CFC3);  // 0011CFBE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011CFC3 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x884u);  // 0011CFC6 mov eax, [esi+0x884]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 0011CFCE mov byte ptr [esp+0x10], 0x01
    if (ua != 0) {  // 0011CFD3 jz 0x0011CFDE
        Push(c, c.eax);  // 0011CFD5 push eax
        CallAt(c, 0x002F5E10, 0x0011CFDB);  // 0011CFD6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011CFDB add esp, 0x04
    }
    c.ecx = c.esi + 0x858u;  // 0011CFDE lea ecx, [esi+0x858]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0011CFE4 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0045EC50, 0x0011CFEE);  // 0011CFE9 call 0x0045EC50
    c.ecx = c.esi;  // 0011CFEE mov ecx, esi
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0011CFF0 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011AD40, 0x0011CFFD);  // 0011CFF8 call 0x0011AD40
    c.ecx = R32(c.esp + 0x8u);  // 0011CFFD mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0011D001 pop esi
    W32(c.fs_base, c.ecx);  // 0011D002 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011D009 add esp, 0x10
    return Ret(c);  // 0011D00C ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(0011CE10) { decomp::ScrClass_00819a34_Dtor(ctx); }
