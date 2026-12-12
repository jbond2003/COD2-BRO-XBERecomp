// qcommon / unzip: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/regs.h"
#include "decomp/decomp.h"

// ---- from unzip.cpp ----
// The game's copy of zlib's minizip (unzip.c: the zip reader under the file system), decompiled: the small helpers.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The zip file (unz_s): +0x7C the file being read (file_in_zip_read_info_s: +0x18 the uncompressed bytes read).
namespace decomp {
namespace {

constexpr uint32_t UNZ_PARAMERROR = 0xFFFFFF9A;  // -102

// an ASCII letter in upper case (the game compares signed chars, so bytes from 0x80 stay as they are)
int8_t ToUpper(int8_t c) { return c >= 'a' && c <= 'z' ? int8_t(c - 0x20) : c; }
}  // namespace

// minizip's unztell: how far into the open file the reading is (the bytes given out so far); UNZ_PARAMERROR without a
// file or an open file in it
uint32_t unztell(uint32_t file) {
    if (file == 0) return UNZ_PARAMERROR;
    const uint32_t info = at<uint32_t>(file, 0x7C);
    if (info == 0) return UNZ_PARAMERROR;
    return at<uint32_t>(info, 0x18);
}

// minizip's strcmpcasenosensitive_internal: two names compared without case: -1, 0 or 1. The game's loop takes its
// characters from b (edx) against a (eax): 1 when a ends first, -1 when b ends first or its character is the smaller.
// ecx: b's last character in its low byte (upper case), edx: past it
struct StrcmpResult {
    uint32_t eax, cl, edx;
};
StrcmpResult strcmpcasenosensitive_internal(uint32_t a, uint32_t b) {
    for (;;) {
        const int8_t cb = ToUpper(at<int8_t>(b, 0));
        const int8_t ca = ToUpper(at<int8_t>(a, 0));
        b++, a++;
        if (cb == 0) return {ca != 0 ? 0xFFFFFFFFu : 0u, uint8_t(cb), b};
        if (ca == 0) return {1, uint8_t(cb), b};
        if (cb < ca) return {0xFFFFFFFFu, uint8_t(cb), b};
        if (cb > ca) return {1, uint8_t(cb), b};
    }
}
}  // namespace

// cdecl: file
DECOMP_FUNC(00057810) {
    ctx.eax = decomp::unztell(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the names in eax and edx
DECOMP_FUNC(00056B80) {
    const decomp::StrcmpResult r = decomp::strcmpcasenosensitive_internal(ctx.eax, ctx.edx);
    ctx.eax = r.eax, ctx.ecx = (ctx.ecx & ~0xFFu) | r.cl, ctx.edx = r.edx;
    decomp::ReturnCdecl(ctx);
}

// ---- a1 round 9 ----
// Agent 1, round 9: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// unzGoToNextFile (00057260): minizip unzGoToNextFile: the next entry of the zip's central directory read (unzlocal_GetCurrentFileInfoInternal), UNZ_END_OF_LIST_OF_FILE at the end
void unzGoToNextFile(X86Context& c) {
    Push(c, c.esi);  // 00057260 push esi
    c.esi = R32(c.esp + 0x8u);  // 00057261 mov esi, [esp+0x08]
    if (c.esi == 0) {  // 00057267 jnz 0x00057270
        c.eax = 0xFFFFFF9Au;  // 00057269 mov eax, 0xFFFFFF9A
        c.esi = Pop(c);  // 0005726E pop esi
        return Ret(c);  // 0005726F ret
    }
    c.eax = R32(c.esi + 0x18u);  // 00057270 mov eax, [esi+0x18]
    if (c.eax != 0) {  // 00057275 jz 0x00057282
        c.eax = R32(c.esi + 0x10u);  // 00057277 mov eax, [esi+0x10]
        c.ecx = R32(c.esi + 0x4u);  // 0005727A mov ecx, [esi+0x04]
        c.eax = c.eax + 1u;  // 0005727D inc eax
        if (c.eax != c.ecx) goto loc_00057289;  // 00057280 jnz 0x00057289
    }
    c.eax = 0xFFFFFF9Cu;  // 00057282 mov eax, 0xFFFFFF9C
    c.esi = Pop(c);  // 00057287 pop esi
    return Ret(c);  // 00057288 ret
loc_00057289:
    c.edx = R32(c.esi + 0x4Cu);  // 00057289 mov edx, [esi+0x4C]
    c.ecx = R32(c.esi + 0x50u);  // 0005728C mov ecx, [esi+0x50]
    Push(c, 0x0u);  // 0005728F push 0x00
    c.ecx = c.ecx + c.edx;  // 00057291 add ecx, edx
    c.edx = R32(c.esi + 0x48u);  // 00057293 mov edx, [esi+0x48]
    Push(c, 0x0u);  // 00057296 push 0x00
    Push(c, 0x0u);  // 00057298 push 0x00
    c.ecx = c.ecx + c.edx * 1 + 0x2Eu;  // 0005729A lea ecx, [ecx+edx*1+0x2E]
    c.edx = R32(c.esi + 0x14u);  // 0005729E mov edx, [esi+0x14]
    Push(c, 0x0u);  // 000572A1 push 0x00
    c.edx = c.edx + c.ecx;  // 000572A3 add edx, ecx
    Push(c, 0x0u);  // 000572A5 push 0x00
    W32(c.esi + 0x14u, c.edx);  // 000572A7 mov [esi+0x14], edx
    W32(c.esi + 0x10u, c.eax);  // 000572AA mov [esi+0x10], eax
    Push(c, 0x0u);  // 000572AD push 0x00
    c.edx = c.esi + 0x78u;  // 000572AF lea edx, [esi+0x78]
    Push(c, c.edx);  // 000572B2 push edx
    c.eax = c.esi + 0x28u;  // 000572B3 lea eax, [esi+0x28]
    Push(c, c.eax);  // 000572B6 push eax
    c.eax = c.esi;  // 000572B7 mov eax, esi
    CallAt(c, 0x00056E10, 0x000572BE);  // 000572B9 call 0x00056E10
    c.ecx = 0u;  // 000572BE xor ecx, ecx
    c.esp = c.esp + 0x20u;  // 000572C0 add esp, 0x20
    SetLow8(c.ecx, (c.eax == 0) ? 1u : 0u);  // 000572C5 setz cl
    W32(c.esi + 0x18u, c.ecx);  // 000572C8 mov [esi+0x18], ecx
    c.esi = Pop(c);  // 000572CB pop esi
    return Ret(c);  // 000572CC ret
}

// unzClose (00057B90): minizip unzClose: the open entry closed, the file closed (fclose) and the handle freed
void unzClose(X86Context& c) {
    Push(c, c.esi);  // 00057B90 push esi
    c.esi = R32(c.esp + 0x8u);  // 00057B91 mov esi, [esp+0x08]
    if (c.esi == 0) {  // 00057B97 jnz 0x00057BA0
        c.eax = 0xFFFFFF9Au;  // 00057B99 mov eax, 0xFFFFFF9A
        c.esi = Pop(c);  // 00057B9E pop esi
        return Ret(c);  // 00057B9F ret
    }
    c.eax = R32(c.esi + 0x7Cu);  // 00057BA0 mov eax, [esi+0x7C]
    if (c.eax != 0) {  // 00057BA5 jz 0x00057BB0
        Push(c, c.esi);  // 00057BA7 push esi
        CallAt(c, 0x000578F0, 0x00057BAD);  // 00057BA8 call 0x000578F0
        c.esp = c.esp + 0x4u;  // 00057BAD add esp, 0x04
    }
    c.eax = R32(c.esi);  // 00057BB0 mov eax, [esi]
    Push(c, c.eax);  // 00057BB2 push eax
    CallAt(c, 0x001F0790, 0x00057BB8);  // 00057BB3 call 0x001F0790
    Push(c, c.esi);  // 00057BB8 push esi
    CallAt(c, 0x001F0C69, 0x00057BBE);  // 00057BB9 call 0x001F0C69
    c.esp = c.esp + 0x8u;  // 00057BBE add esp, 0x08
    c.eax = 0u;  // 00057BC1 xor eax, eax
    c.esi = Pop(c);  // 00057BC3 pop esi
    return Ret(c);  // 00057BC4 ret
}

// unzOpenCurrentFile (00057BD0): minizip unzOpenCurrentFile: the entry's local header checked, its read state allocated and inflate set up for a deflated entry
void unzOpenCurrentFile(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00057BD0 sub esp, 0x08
    Push(c, c.ebx);  // 00057BD3 push ebx
    Push(c, c.esi);  // 00057BD4 push esi
    c.esi = R32(c.esp + 0x14u);  // 00057BD5 mov esi, [esp+0x14]
    c.ebx = 0u;  // 00057BD9 xor ebx, ebx
    if (c.esi != c.ebx) {  // 00057BDD jz 0x00057BE4
        if (R32(c.esi + 0x18u) != c.ebx) goto loc_00057BEF;  // 00057BE2 jnz 0x00057BEF
    }
    c.esi = Pop(c);  // 00057BE4 pop esi
    c.eax = 0xFFFFFF9Au;  // 00057BE5 mov eax, 0xFFFFFF9A
    c.ebx = Pop(c);  // 00057BEA pop ebx
    c.esp = c.esp + 0x8u;  // 00057BEB add esp, 0x08
    return Ret(c);  // 00057BEE ret
loc_00057BEF:
    if (R32(c.esi + 0x7Cu) != c.ebx) {  // 00057BF2 jz 0x00057BFD
        Push(c, c.esi);  // 00057BF4 push esi
        CallAt(c, 0x000578F0, 0x00057BFA);  // 00057BF5 call 0x000578F0
        c.esp = c.esp + 0x4u;  // 00057BFA add esp, 0x04
    }
    c.eax = c.esp + 0x8u;  // 00057BFD lea eax, [esp+0x08]
    Push(c, c.eax);  // 00057C01 push eax
    c.ecx = c.esp + 0x18u;  // 00057C02 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00057C06 push ecx
    c.edx = c.esp + 0x14u;  // 00057C07 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00057C0B push edx
    CallAt(c, 0x00057470, 0x00057C11);  // 00057C0C call 0x00057470
    c.esp = c.esp + 0xCu;  // 00057C11 add esp, 0x0C
    if (c.eax != 0) {  // 00057C16 jz 0x00057C23
        c.esi = Pop(c);  // 00057C18 pop esi
        c.eax = 0xFFFFFF99u;  // 00057C19 mov eax, 0xFFFFFF99
        c.ebx = Pop(c);  // 00057C1E pop ebx
        c.esp = c.esp + 0x8u;  // 00057C1F add esp, 0x08
        return Ret(c);  // 00057C22 ret
    }
    Push(c, c.edi);  // 00057C23 push edi
    Push(c, 0x6Cu);  // 00057C24 push 0x6C
    CallAt(c, 0x001F0D14, 0x00057C2B);  // 00057C26 call 0x001F0D14
    c.edi = c.eax;  // 00057C2B mov edi, eax
    c.esp = c.esp + 0x4u;  // 00057C2D add esp, 0x04
    if (c.edi != c.ebx) {  // 00057C32 jz 0x00057C61
        Push(c, 0x4000u);  // 00057C34 push 0x4000
        CallAt(c, 0x001F0D14, 0x00057C3E);  // 00057C39 call 0x001F0D14
        c.ecx = R32(c.esp + 0x1Cu);  // 00057C3E mov ecx, [esp+0x1C]
        c.edx = R32(c.esp + 0x10u);  // 00057C42 mov edx, [esp+0x10]
        c.esp = c.esp + 0x4u;  // 00057C46 add esp, 0x04
        ua = c.eax; ub = c.ebx;
        W32(c.edi, c.eax);  // 00057C4B mov [edi], eax
        W32(c.edi + 0x44u, c.ecx);  // 00057C4D mov [edi+0x44], ecx
        W32(c.edi + 0x48u, c.edx);  // 00057C50 mov [edi+0x48], edx
        W32(c.edi + 0x4Cu, c.ebx);  // 00057C53 mov [edi+0x4C], ebx
        if (ua != ub) goto loc_00057C6D;  // 00057C56 jnz 0x00057C6D
        Push(c, c.edi);  // 00057C58 push edi
        CallAt(c, 0x001F0C69, 0x00057C5E);  // 00057C59 call 0x001F0C69
        c.esp = c.esp + 0x4u;  // 00057C5E add esp, 0x04
    }
    c.edi = Pop(c);  // 00057C61 pop edi
    c.esi = Pop(c);  // 00057C62 pop esi
    c.eax = 0xFFFFFF98u;  // 00057C63 mov eax, 0xFFFFFF98
    c.ebx = Pop(c);  // 00057C68 pop ebx
    c.esp = c.esp + 0x8u;  // 00057C69 add esp, 0x08
    return Ret(c);  // 00057C6C ret
loc_00057C6D:
    W32(c.edi + 0x40u, c.ebx);  // 00057C6D mov [edi+0x40], ebx
    c.edx = R32(c.esi + 0x34u);  // 00057C70 mov edx, [esi+0x34]
    c.ecx = R32(c.esi + 0x3Cu);  // 00057C73 mov ecx, [esi+0x3C]
    c.eax = 0u;  // 00057C76 xor eax, eax
    ua = c.edx; ub = c.ebx;
    W32(c.edi + 0x54u, c.ecx);  // 00057C7A mov [edi+0x54], ecx
    W32(c.edi + 0x50u, c.ebx);  // 00057C7D mov [edi+0x50], ebx
    c.edx = R32(c.esi + 0x34u);  // 00057C80 mov edx, [esi+0x34]
    SetLow8(c.eax, (ua == ub) ? 1u : 0u);  // 00057C83 setz al
    W32(c.edi + 0x64u, c.edx);  // 00057C86 mov [edi+0x64], edx
    c.ecx = R32(c.esi);  // 00057C89 mov ecx, [esi]
    W32(c.edi + 0x60u, c.ecx);  // 00057C8B mov [edi+0x60], ecx
    c.edx = R32(c.esi + 0xCu);  // 00057C8E mov edx, [esi+0x0C]
    W32(c.edi + 0x68u, c.edx);  // 00057C91 mov [edi+0x68], edx
    W32(c.edi + 0x18u, c.ebx);  // 00057C94 mov [edi+0x18], ebx
    if (c.eax != c.ebx) goto loc_00057CC4;  // 00057C99 jnz 0x00057CC4
    Push(c, 0x38u);  // 00057C9B push 0x38
    Push(c, 0x7BADDCu);  // 00057C9D push 0x7BADDC
    c.eax = c.edi + 0x4u;  // 00057CA2 lea eax, [edi+0x04]
    Push(c, 0xFFFFFFF1u);  // 00057CA5 push 0xFFFFFFF1
    Push(c, c.eax);  // 00057CA7 push eax
    W32(c.edi + 0x24u, c.ebx);  // 00057CA8 mov [edi+0x24], ebx
    W32(c.edi + 0x28u, c.ebx);  // 00057CAB mov [edi+0x28], ebx
    W32(c.edi + 0x2Cu, c.ebx);  // 00057CAE mov [edi+0x2C], ebx
    CallAt(c, 0x00057F00, 0x00057CB6);  // 00057CB1 call 0x00057F00
    c.esp = c.esp + 0x10u;  // 00057CB6 add esp, 0x10
    if (c.eax != 0) goto loc_00057CC4;  // 00057CBB jnz 0x00057CC4
    W32(c.edi + 0x40u, 0x1u);  // 00057CBD mov dword ptr [edi+0x40], 0x01
loc_00057CC4:
    c.ecx = R32(c.esi + 0x40u);  // 00057CC4 mov ecx, [esi+0x40]
    W32(c.edi + 0x58u, c.ecx);  // 00057CC7 mov [edi+0x58], ecx
    c.edx = R32(c.esi + 0x44u);  // 00057CCA mov edx, [esi+0x44]
    c.ecx = R32(c.esp + 0x10u);  // 00057CCD mov ecx, [esp+0x10]
    W32(c.edi + 0x5Cu, c.edx);  // 00057CD1 mov [edi+0x5C], edx
    c.eax = R32(c.esi + 0x78u);  // 00057CD4 mov eax, [esi+0x78]
    c.edx = c.eax + c.ecx * 1 + 0x1Eu;  // 00057CD7 lea edx, [eax+ecx*1+0x1E]
    W32(c.edi + 0x8u, c.ebx);  // 00057CDB mov [edi+0x08], ebx
    W32(c.edi + 0x3Cu, c.edx);  // 00057CDE mov [edi+0x3C], edx
    W32(c.esi + 0x7Cu, c.edi);  // 00057CE1 mov [esi+0x7C], edi
    c.edi = Pop(c);  // 00057CE4 pop edi
    c.esi = Pop(c);  // 00057CE5 pop esi
    c.eax = 0u;  // 00057CE6 xor eax, eax
    c.ebx = Pop(c);  // 00057CE8 pop ebx
    c.esp = c.esp + 0x8u;  // 00057CE9 add esp, 0x08
    return Ret(c);  // 00057CEC ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(00057260) { decomp::unzGoToNextFile(ctx); }
DECOMP_FUNC(00057B90) { decomp::unzClose(ctx); }
DECOMP_FUNC(00057BD0) { decomp::unzOpenCurrentFile(ctx); }

// ---- a3 round 12 ----
// Agent 3, round 12: ngl, stream, unzip and zlib helpers (0x54300 to 0x5E570).
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n12.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Unz_GetGlobalInfo (00056DA0): unzGetGlobalInfo: the archive's entry count and comment size copied out; UNZ_PARAMERROR without a file
void Unz_GetGlobalInfo(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00056DA0 mov eax, [esp+0x04]
    if (c.eax == 0) {  // 00056DA6 jnz 0x00056DAE
        c.eax = 0xFFFFFF9Au;  // 00056DA8 mov eax, 0xFFFFFF9A
        return Ret(c);  // 00056DAD ret
    }
    c.edx = R32(c.eax + 0x4u);  // 00056DAE mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 00056DB1 mov ecx, [esp+0x08]
    W32(c.ecx, c.edx);  // 00056DB5 mov [ecx], edx
    c.eax = R32(c.eax + 0x8u);  // 00056DB7 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.eax);  // 00056DBA mov [ecx+0x04], eax
    c.eax = 0u;  // 00056DBD xor eax, eax
    return Ret(c);  // 00056DBF ret
}

// Unz_DosDateToTmuDate (00056DC0): unzlocal_DosDateToTmuDate: a DOS date and time split into the tm fields
void Unz_DosDateToTmuDate(X86Context& c) {
    Push(c, c.esi);  // 00056DC0 push esi
    c.eax = c.ecx;  // 00056DC1 mov eax, ecx
    c.eax = c.eax >> 16u;  // 00056DC3 shr eax, 0x10
    c.esi = c.eax;  // 00056DC6 mov esi, eax
    c.esi = c.esi & 0x1Fu;  // 00056DC8 and esi, 0x1F
    W32(c.edx + 0xCu, c.esi);  // 00056DCB mov [edx+0x0C], esi
    c.esi = c.eax;  // 00056DCE mov esi, eax
    c.eax = c.eax >> 9u;  // 00056DD0 shr eax, 0x09
    c.eax = c.eax & 0x7Fu;  // 00056DD3 and eax, 0x7F
    c.eax = c.eax + 0x7BCu;  // 00056DD6 add eax, 0x7BC
    W32(c.edx + 0x14u, c.eax);  // 00056DDB mov [edx+0x14], eax
    c.eax = c.ecx;  // 00056DDE mov eax, ecx
    c.eax = c.eax >> 11u;  // 00056DE0 shr eax, 0x0B
    c.eax = c.eax & 0x1Fu;  // 00056DE3 and eax, 0x1F
    c.esi = c.esi >> 5u;  // 00056DE6 shr esi, 0x05
    W32(c.edx + 0x8u, c.eax);  // 00056DE9 mov [edx+0x08], eax
    c.eax = c.ecx;  // 00056DEC mov eax, ecx
    c.esi = c.esi & 0xFu;  // 00056DEE and esi, 0x0F
    c.esi = c.esi - 1u;  // 00056DF1 dec esi
    c.eax = c.eax >> 5u;  // 00056DF2 shr eax, 0x05
    c.ecx = c.ecx & 0x1Fu;  // 00056DF5 and ecx, 0x1F
    c.eax = c.eax & 0x3Fu;  // 00056DF8 and eax, 0x3F
    c.ecx = c.ecx << 1u;  // 00056DFB shl ecx, 0x01
    W32(c.edx + 0x10u, c.esi);  // 00056DFD mov [edx+0x10], esi
    W32(c.edx + 0x4u, c.eax);  // 00056E00 mov [edx+0x04], eax
    W32(c.edx, c.ecx);  // 00056E03 mov [edx], ecx
    c.esi = Pop(c);  // 00056E05 pop esi
    return Ret(c);  // 00056E06 ret
}

// Unz_GetCentralDirPos (000572D0): the current entry's position in the central directory copied out; UNZ_PARAMERROR without a file
void Unz_GetCentralDirPos(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000572D0 mov eax, [esp+0x04]
    if (c.eax == 0) {  // 000572D6 jnz 0x000572DE
        c.eax = 0xFFFFFF9Au;  // 000572D8 mov eax, 0xFFFFFF9A
        return Ret(c);  // 000572DD ret
    }
    c.eax = R32(c.eax + 0x14u);  // 000572DE mov eax, [eax+0x14]
    c.ecx = R32(c.esp + 0x8u);  // 000572E1 mov ecx, [esp+0x08]
    W32(c.ecx, c.eax);  // 000572E5 mov [ecx], eax
    c.eax = 0u;  // 000572E7 xor eax, eax
    return Ret(c);  // 000572E9 ret
}

// Unz_Eof (00057830): unzeof: 1 when the open entry has nothing left to read; UNZ_PARAMERROR without one
void Unz_Eof(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00057830 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 00057836 jz 0x0005783F
        c.eax = R32(c.eax + 0x7Cu);  // 00057838 mov eax, [eax+0x7C]
        if (c.eax != 0) goto loc_00057845;  // 0005783D jnz 0x00057845
    }
    c.eax = 0xFFFFFF9Au;  // 0005783F mov eax, 0xFFFFFF9A
    return Ret(c);  // 00057844 ret
loc_00057845:
    c.edx = R32(c.eax + 0x5Cu);  // 00057845 mov edx, [eax+0x5C]
    c.ecx = 0u;  // 00057848 xor ecx, ecx
    SetLow8(c.ecx, (c.edx == 0) ? 1u : 0u);  // 0005784C setz cl
    c.eax = c.ecx;  // 0005784F mov eax, ecx
    return Ret(c);  // 00057851 ret
}
}  // namespace decomp

DECOMP_FUNC(00056DA0) { decomp::Unz_GetGlobalInfo(ctx); }
DECOMP_FUNC(00056DC0) { decomp::Unz_DosDateToTmuDate(ctx); }
DECOMP_FUNC(000572D0) { decomp::Unz_GetCentralDirPos(ctx); }
DECOMP_FUNC(00057830) { decomp::Unz_Eof(ctx); }
