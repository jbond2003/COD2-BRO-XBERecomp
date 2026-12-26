// qcommon / freetype, agent 1 round 95: the font library's TrueType driver (names after what the code does)
// Drafted by tools/decomp/draft.py from the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// TT_LoadCharMap (000304F0): (the character map and its table) the glyph index table of a TrueType font read by its format (0, 2, 4 or 6) and the matching lookup function set
void TT_LoadCharMap(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000304F0 push ebp
    c.ebp = c.esp;  // 000304F1 mov ebp, esp
    c.esp = c.esp - 0xCu;  // 000304F3 sub esp, 0x0C
    Push(c, c.ebx);  // 000304F6 push ebx
    c.ebx = 0u;  // 000304F7 xor ebx, ebx
    ua = uint32_t(R16(c.ebp + 0x8u)); ub = 0xFFFFu;
    W32(c.ebp - 0x4u, c.ebx);  // 000304FF mov [ebp-0x04], ebx
    if (ua == ub) {  // 00030502 jnz 0x00030515
        W32(c.edi + 0xD0u, 0x301AAu);  // 00030504 mov dword ptr [edi+0xD0], 0x301AA
        c.eax = 0u;  // 0003050E xor eax, eax
        goto loc_00030681;  // 00030510 jmp 0x00030681
    }
    Push(c, c.esi);  // 00030515 push esi
    Push(c, c.ebx);  // 00030516 push ebx
    Push(c, c.ebx);  // 00030517 push ebx
    Push(c, 0x8u);  // 00030518 push 0x08
    c.esi = c.ebp - 0xCu;  // 0003051A lea esi, [ebp-0x0C]
    c.ecx = Pop(c);  // 0003051D pop ecx
    c.edx = c.edx | 0xFFFFFFFFu;  // 0003051E or edx, 0xFFFFFFFF
    c.eax = c.edi;  // 00030521 mov eax, edi
    CallAt(c, 0x00030154, 0x00030528);  // 00030523 call 0x00030154
    ua = c.eax; ub = c.ebx;
    W32(c.ebp - 0x8u, c.eax);  // 0003052A mov [ebp-0x08], eax
    if (ua != ub) goto loc_00030680;  // 0003052D jnz 0x00030680
    c.esi = R32(c.ebp - 0xCu);  // 00030533 mov esi, [ebp-0x0C]
    if (c.esi == c.ebx) {  // 00030538 jnz 0x0003054B
        W32(c.edi + 0xD0u, 0x301AAu);  // 0003053A mov dword ptr [edi+0xD0], 0x301AA
        c.eax = 0u;  // 00030544 xor eax, eax
        goto loc_00030680;  // 00030546 jmp 0x00030680
    }
    c.ecx = 0u;  // 0003054B xor ecx, ecx
    SetHigh8(c.ecx, uint32_t(R8(c.esi + 0x2u)));  // 0003054D mov ch, byte ptr [esi+0x02]
    c.eax = c.esi + 0x4u;  // 00030550 lea eax, [esi+0x04]
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x3u)));  // 00030553 mov cl, byte ptr [esi+0x03]
    c.ecx = c.esi + c.ecx * 8 + 0x4u;  // 00030556 lea ecx, [esi+ecx*8+0x04]
    if (c.eax >= c.ecx) goto loc_000305BA;  // 0003055C jnb 0x000305BA
loc_0003055E:
    if (R32(c.ebp - 0x4u) != c.ebx) goto loc_000305D1;  // 00030561 jnz 0x000305D1
    c.ecx = 0u;  // 00030563 xor ecx, ecx
    SetHigh8(c.ecx, uint32_t(R8(c.eax)));  // 00030565 mov ch, byte ptr [eax]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 00030567 mov cl, byte ptr [eax+0x01]
    if ((c.ecx & 0xFFFF) != uint32_t(R16(c.ebp + 0x8u))) goto loc_000305A2;  // 0003056E jnz 0x000305A2
    c.ecx = 0u;  // 00030570 xor ecx, ecx
    SetHigh8(c.ecx, uint32_t(R8(c.eax + 0x2u)));  // 00030572 mov ch, byte ptr [eax+0x02]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x3u)));  // 00030575 mov cl, byte ptr [eax+0x03]
    if ((c.ecx & 0xFFFF) != uint32_t(R16(c.ebp + 0xCu))) goto loc_000305A2;  // 0003057C jnz 0x000305A2
    c.edx = uint32_t(R8(c.eax + 0x6u));  // 0003057E movzx edx, byte ptr [eax+0x06]
    c.ecx = 0u;  // 00030582 xor ecx, ecx
    SetHigh8(c.ecx, uint32_t(R8(c.eax + 0x4u)));  // 00030584 mov ch, byte ptr [eax+0x04]
    W32(c.ebp - 0x4u, 0x1u);  // 00030587 mov dword ptr [ebp-0x04], 0x01
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x5u)));  // 0003058E mov cl, byte ptr [eax+0x05]
    c.ecx = c.ecx << 8u;  // 00030591 shl ecx, 0x08
    c.ecx = c.ecx | c.edx;  // 00030594 or ecx, edx
    c.edx = uint32_t(R8(c.eax + 0x7u));  // 00030596 movzx edx, byte ptr [eax+0x07]
    c.ecx = c.ecx << 8u;  // 0003059A shl ecx, 0x08
    c.ecx = c.ecx | c.edx;  // 0003059D or ecx, edx
    W32(c.edi + 0x10u, c.ecx);  // 0003059F mov [edi+0x10], ecx
loc_000305A2:
    c.ecx = 0u;  // 000305A2 xor ecx, ecx
    SetHigh8(c.ecx, uint32_t(R8(c.esi + 0x2u)));  // 000305A4 mov ch, byte ptr [esi+0x02]
    c.eax = c.eax + 0x8u;  // 000305A7 add eax, 0x08
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x3u)));  // 000305AA mov cl, byte ptr [esi+0x03]
    c.ecx = c.esi + c.ecx * 8 + 0x4u;  // 000305AD lea ecx, [esi+ecx*8+0x04]
    if (c.eax < c.ecx) goto loc_0003055E;  // 000305B3 jb 0x0003055E
    if (R32(c.ebp - 0x4u) != c.ebx) goto loc_000305D1;  // 000305B8 jnz 0x000305D1
loc_000305BA:
    W32(c.edi + 0x10u, c.ebx);  // 000305BA mov [edi+0x10], ebx
    W32(c.edi + 0xD0u, 0x301AAu);  // 000305BD mov dword ptr [edi+0xD0], 0x301AA
    c.ebx = 0x1406u;  // 000305C7 mov ebx, 0x1406
    goto loc_00030676;  // 000305CC jmp 0x00030676
loc_000305D1:
    c.eax = R32(c.edi + 0x10u);  // 000305D1 mov eax, [edi+0x10]
    c.edx = c.eax + 0x6u;  // 000305D4 lea edx, [eax+0x06]
    c.ecx = c.eax + c.esi * 1;  // 000305D7 lea ecx, [eax+esi*1]
    W32(c.edi + 0x10u, c.edx);  // 000305DA mov [edi+0x10], edx
    SetLow16(c.eax, uint32_t(R8(c.ecx + 0x1u)));  // 000305DD movzx ax, byte ptr [ecx+0x01]
    c.ebx = 0u;  // 000305E2 xor ebx, ebx
    SetHigh8(c.ebx, uint32_t(R8(c.ecx)));  // 000305E4 mov bh, byte ptr [ecx]
    c.eax = c.eax | c.ebx;  // 000305E6 or eax, ebx
    W16(c.edi + 0xCCu, uint16_t((c.eax & 0xFFFF)));  // 000305E8 mov word ptr [edi+0xCC], ax
    c.eax = (c.eax & 0xFFFF);  // 000305EF movzx eax, ax
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 000305F2 sub eax, 0x00
    if (ua != ub) {  // 000305F5 jz 0x00030669
        c.eax = c.eax - 1u;  // 000305F7 dec eax
        c.eax = c.eax - 1u;  // 000305F8 dec eax
        if (c.eax != 0) {  // 000305F9 jz 0x0003065D
            c.eax = c.eax - 1u;  // 000305FB dec eax
            c.eax = c.eax - 1u;  // 000305FC dec eax
            if (c.eax != 0) {  // 000305FD jz 0x00030622
                c.eax = c.eax - 1u;  // 000305FF dec eax
                c.eax = c.eax - 1u;  // 00030600 dec eax
                if (c.eax != 0) {  // 00030601 jz 0x00030616
                    W32(c.edi + 0xD0u, 0x301AAu);  // 00030603 mov dword ptr [edi+0xD0], 0x301AA
                    W32(c.ebp - 0x8u, 0x140Au);  // 0003060D mov dword ptr [ebp-0x08], 0x140A
                    goto loc_00030673;  // 00030614 jmp 0x00030673
                }
                W32(c.edi + 0xD0u, 0x304B8u);  // 00030616 mov dword ptr [edi+0xD0], 0x304B8
                goto loc_00030673;  // 00030620 jmp 0x00030673
            }
            c.eax = c.edi + 0xDAu;  // 00030622 lea eax, [edi+0xDA]
            Push(c, c.eax);  // 00030628 push eax
            c.eax = c.edi + 0xD8u;  // 00030629 lea eax, [edi+0xD8]
            Push(c, c.eax);  // 0003062F push eax
            c.eax = c.edi + 0xD6u;  // 00030630 lea eax, [edi+0xD6]
            Push(c, c.eax);  // 00030636 push eax
            c.edx = c.edx + c.esi;  // 00030637 add edx, esi
            W32(c.edi + 0xD0u, 0x30251u);  // 00030639 mov dword ptr [edi+0xD0], 0x30251
            SetLow8(c.eax, uint32_t(R8(c.edx + 0x1u)));  // 00030643 mov al, byte ptr [edx+0x01]
            SetLow16(c.ecx, uint32_t(R8(c.edx)));  // 00030646 movzx cx, byte ptr [edx]
            SetLow8(c.eax, (c.eax & 0xFF) >> 1u);  // 0003064A shr al, 0x01
            SetLow16(c.eax, (c.eax & 0xFF));  // 0003064C movzx ax, al
            c.ecx = c.ecx << 7u;  // 00030650 shl ecx, 0x07
            c.eax = c.eax | c.ecx;  // 00030653 or eax, ecx
            Push(c, c.eax);  // 00030655 push eax
            CallAt(c, 0x00030686, 0x0003065B);  // 00030656 call 0x00030686
            goto loc_00030673;  // 0003065B jmp 0x00030673
        }
        W32(c.edi + 0xD0u, 0x301CFu);  // 0003065D mov dword ptr [edi+0xD0], 0x301CF
        goto loc_00030673;  // 00030667 jmp 0x00030673
    }
    W32(c.edi + 0xD0u, 0x301B0u);  // 00030669 mov dword ptr [edi+0xD0], 0x301B0
loc_00030673:
    c.ebx = R32(c.ebp - 0x8u);  // 00030673 mov ebx, [ebp-0x08]
loc_00030676:
    Push(c, c.esi);  // 00030676 push esi
    Push(c, R32(c.edi));  // 00030677 push [edi]
    CallAt(c, R32(c.edi + 0x8u), 0x0003067C);  // 00030679 call [edi+0x08]
    c.ecx = Pop(c);  // 0003067C pop ecx
    c.ecx = Pop(c);  // 0003067D pop ecx
    c.eax = c.ebx;  // 0003067E mov eax, ebx
loc_00030680:
    c.esi = Pop(c);  // 00030680 pop esi
loc_00030681:
    c.ebx = Pop(c);  // 00030681 pop ebx
    c.esp = c.ebp; c.ebp = Pop(c);  // 00030682 leave
    return Ret(c, 0x8);  // 00030683 ret 0x08
}

// TT_LoadCompositeGlyph (00031190): (the loader) a composite glyph's parts read: for each its flags, glyph index, two arguments (bytes or words) and scale (none, one, two or a 2x2 matrix), until one says it is the last
void TT_LoadCompositeGlyph(X86Context& c) {
    bool f_311E5 = false, f_311FC = false, f_3120E = false;
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00031190 push ebp
    c.ebp = c.esp;  // 00031191 mov ebp, esp
    c.edx = R32(c.ebp + 0x34u);  // 00031193 mov edx, [ebp+0x34]
    c.eax = R32(c.ebp + 0x8u);  // 00031196 mov eax, [ebp+0x08]
    c.eax = R32(c.eax + 0x4u);  // 00031199 mov eax, [eax+0x04]
    Push(c, c.ebx);  // 0003119C push ebx
    Push(c, c.esi);  // 0003119D push esi
    Push(c, c.edi);  // 0003119E push edi
    Push(c, 0x9u);  // 0003119F push 0x09
    c.ecx = Pop(c);  // 000311A1 pop ecx
    c.esi = 0x831294u;  // 000311A2 mov esi, 0x831294
    c.edi = c.edx;  // 000311A7 mov edi, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 000311A9 rep movsd
    c.ecx = R32(c.ebp + 0x24u);  // 000311AB mov ecx, [ebp+0x24]
    c.esi = 0u;  // 000311AE xor esi, esi
    W16(c.ecx, uint16_t((c.esi & 0xFFFF)));  // 000311B0 mov word ptr [ecx], si
    c.ecx = R32(c.ebp + 0x28u);  // 000311B3 mov ecx, [ebp+0x28]
    W16(c.ecx, uint16_t((c.esi & 0xFFFF)));  // 000311B6 mov word ptr [ecx], si
    c.ecx = R32(c.ebp + 0x2Cu);  // 000311B9 mov ecx, [ebp+0x2C]
    W16(c.ecx, uint16_t((c.esi & 0xFFFF)));  // 000311BC mov word ptr [ecx], si
    c.ecx = R32(c.ebp + 0x30u);  // 000311BF mov ecx, [ebp+0x30]
    W16(c.ecx, uint16_t((c.esi & 0xFFFF)));  // 000311C2 mov word ptr [ecx], si
    c.ecx = R32(c.ebp + 0x38u);  // 000311C5 mov ecx, [ebp+0x38]
    W32(c.ecx, c.esi);  // 000311C8 mov [ecx], esi
    c.ecx = 0u;  // 000311CA xor ecx, ecx
    SetHigh8(c.ecx, uint32_t(R8(c.eax)));  // 000311CC mov ch, byte ptr [eax]
    c.ebx = R32(c.ebp + 0x1Cu);  // 000311CE mov ebx, [ebp+0x1C]
    c.eax = c.eax + 1u;  // 000311D1 inc eax
    c.eax = c.eax + 1u;  // 000311D2 inc eax
    SetLow8(c.ecx, uint32_t(R8(c.eax - 0x1u)));  // 000311D3 mov cl, byte ptr [eax-0x01]
    c.edi = c.ecx;  // 000311D6 mov edi, ecx
    SetLow16(c.edi, (c.edi & 0xFFFF) & 0x100u);  // 000311D8 and di, 0x100
    SetLow16(c.edi, (c.edi & 0xFFFF) - 0x100u);  // 000311DD sub di, 0x100
    f_311E5 = (c.edi & 0xFFFF) != 0;  // 000311E2 neg di (the flags 000311E5 uses)
    SetLow16(c.edi, 0u - (c.edi & 0xFFFF));  // 000311E2 neg di
    c.edi = c.edi - c.edi - ((f_311E5) ? 1u : 0u);  // 000311E5 sbb edi, edi
    c.edi = c.edi + 1u;  // 000311E7 inc edi
    W32(c.ebx, c.edi);  // 000311E8 mov [ebx], edi
    c.ebx = R32(c.ebp + 0x14u);  // 000311EA mov ebx, [ebp+0x14]
    c.edi = c.ecx;  // 000311ED mov edi, ecx
    SetLow16(c.edi, (c.edi & 0xFFFF) & 0x200u);  // 000311EF and di, 0x200
    SetLow16(c.edi, (c.edi & 0xFFFF) - 0x200u);  // 000311F4 sub di, 0x200
    f_311FC = (c.edi & 0xFFFF) != 0;  // 000311F9 neg di (the flags 000311FC uses)
    SetLow16(c.edi, 0u - (c.edi & 0xFFFF));  // 000311F9 neg di
    c.edi = c.edi - c.edi - ((f_311FC) ? 1u : 0u);  // 000311FC sbb edi, edi
    c.edi = c.edi + 1u;  // 000311FE inc edi
    W32(c.ebx, c.edi);  // 000311FF mov [ebx], edi
    c.edi = R32(c.ebp + 0x10u);  // 00031201 mov edi, [ebp+0x10]
    SetLow8(c.ebx, (c.ecx & 0xFF));  // 00031204 mov bl, cl
    SetLow8(c.ebx, (c.ebx & 0xFF) & 0x4u);  // 00031206 and bl, 0x04
    SetLow8(c.ebx, (c.ebx & 0xFF) - 0x4u);  // 00031209 sub bl, 0x04
    f_3120E = (c.ebx & 0xFF) != 0;  // 0003120C neg bl (the flags 0003120E uses)
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 0003120C neg bl
    c.ebx = c.ebx - c.ebx - ((f_3120E) ? 1u : 0u);  // 0003120E sbb ebx, ebx
    c.ebx = c.ebx + 1u;  // 00031210 inc ebx
    ua = ((c.ecx >> 8) & 0xFF); ub = 0x8u;
    W32(c.edi, c.ebx);  // 00031214 mov [edi], ebx
    if ((ua & ub) != 0) {  // 00031216 jz 0x00031221
        c.edi = R32(c.ebp + 0x18u);  // 00031218 mov edi, [ebp+0x18]
        W32(c.edi, 0x1u);  // 0003121B mov dword ptr [edi], 0x01
    }
    if ((((c.ecx >> 8) & 0xFF) & 0x10u) != 0) {  // 00031224 jz 0x0003122B
        c.edi = R32(c.ebp + 0x18u);  // 00031226 mov edi, [ebp+0x18]
        W32(c.edi, c.esi);  // 00031229 mov [edi], esi
    }
    c.edi = R32(c.ebp + 0x20u);  // 0003122B mov edi, [ebp+0x20]
    c.ebx = 0u;  // 0003122E xor ebx, ebx
    SetHigh8(c.ebx, uint32_t(R8(c.eax)));  // 00031230 mov bh, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00031232 inc eax
    c.eax = c.eax + 1u;  // 00031233 inc eax
    W32(c.ebp + 0x18u, c.ecx);  // 00031234 mov [ebp+0x18], ecx
    W32(c.ebp + 0x18u, R32(c.ebp + 0x18u) & 0x2u);  // 00031237 and dword ptr [ebp+0x18], 0x02
    ua = R32(c.ebp + 0x18u);
    Push(c, 0x0u);  // 0003123B push 0x00
    SetLow8(c.ebx, uint32_t(R8(c.eax - 0x1u)));  // 0003123D mov bl, byte ptr [eax-0x01]
    W16(c.edi, uint16_t((c.ebx & 0xFFFF)));  // 00031240 mov word ptr [edi], bx
    c.edi = R32(c.ebp + 0xCu);  // 00031243 mov edi, [ebp+0x0C]
    c.ebx = Pop(c);  // 00031246 pop ebx
    SetLow8(c.ebx, (ua != 0) ? 1u : 0u);  // 00031247 setnz bl
    ua = (c.ecx & 0xFF); ub = 0x1u;
    W32(c.edi, c.ebx);  // 0003124D mov [edi], ebx
    if ((ua & ub) == 0) goto loc_00031280;  // 0003124F jz 0x00031280
    c.ebx = 0u;  // 00031251 xor ebx, ebx
    SetHigh8(c.ebx, uint32_t(R8(c.eax)));  // 00031253 mov bh, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00031255 inc eax
    c.eax = c.eax + 1u;  // 00031256 inc eax
    ua = uint32_t(R16(c.ebp + 0x18u)); ub = (c.esi & 0xFFFF);
    SetLow8(c.ebx, uint32_t(R8(c.eax - 0x1u)));  // 0003125B mov bl, byte ptr [eax-0x01]
    if (ua != ub) {  // 0003125E jz 0x0003126B
        c.edi = R32(c.ebp + 0x24u);  // 00031260 mov edi, [ebp+0x24]
        W16(c.edi, uint16_t((c.ebx & 0xFFFF)));  // 00031263 mov word ptr [edi], bx
        c.edi = R32(c.ebp + 0x28u);  // 00031266 mov edi, [ebp+0x28]
        goto loc_00031274;  // 00031269 jmp 0x00031274
    }
    c.edi = R32(c.ebp + 0x2Cu);  // 0003126B mov edi, [ebp+0x2C]
    W16(c.edi, uint16_t((c.ebx & 0xFFFF)));  // 0003126E mov word ptr [edi], bx
    c.edi = R32(c.ebp + 0x30u);  // 00031271 mov edi, [ebp+0x30]
loc_00031274:
    c.ebx = 0u;  // 00031274 xor ebx, ebx
    SetHigh8(c.ebx, uint32_t(R8(c.eax)));  // 00031276 mov bh, byte ptr [eax]
    SetLow8(c.ebx, uint32_t(R8(c.eax + 0x1u)));  // 00031278 mov bl, byte ptr [eax+0x01]
    W16(c.edi, uint16_t((c.ebx & 0xFFFF)));  // 0003127B mov word ptr [edi], bx
    goto loc_000312AF;  // 0003127E jmp 0x000312AF
loc_00031280:
    if (uint32_t(R16(c.ebp + 0x18u)) != (c.esi & 0xFFFF)) {  // 00031284 jz 0x0003129A
        SetLow16(c.edi, uint32_t(int32_t(int8_t(uint32_t(R8(c.eax))))));  // 00031286 movsx di, byte ptr [eax]
        c.ebx = R32(c.ebp + 0x24u);  // 0003128A mov ebx, [ebp+0x24]
        W16(c.ebx, uint16_t((c.edi & 0xFFFF)));  // 0003128D mov word ptr [ebx], di
        SetLow16(c.edi, uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x1u))))));  // 00031290 movsx di, byte ptr [eax+0x01]
        c.ebx = R32(c.ebp + 0x28u);  // 00031295 mov ebx, [ebp+0x28]
        goto loc_000312AC;  // 00031298 jmp 0x000312AC
    }
    SetLow16(c.edi, uint32_t(R8(c.eax)));  // 0003129A movzx di, byte ptr [eax]
    c.ebx = R32(c.ebp + 0x2Cu);  // 0003129E mov ebx, [ebp+0x2C]
    W16(c.ebx, uint16_t((c.edi & 0xFFFF)));  // 000312A1 mov word ptr [ebx], di
    SetLow16(c.edi, uint32_t(R8(c.eax + 0x1u)));  // 000312A4 movzx di, byte ptr [eax+0x01]
    c.ebx = R32(c.ebp + 0x30u);  // 000312A9 mov ebx, [ebp+0x30]
loc_000312AC:
    W16(c.ebx, uint16_t((c.edi & 0xFFFF)));  // 000312AC mov word ptr [ebx], di
loc_000312AF:
    c.eax = c.eax + 1u;  // 000312AF inc eax
    c.eax = c.eax + 1u;  // 000312B0 inc eax
    if (((c.ecx & 0xFF) & 0xC8u) == 0) goto loc_00031335;  // 000312B4 jz 0x00031335
    c.edi = R32(c.ebp + 0x38u);  // 000312B6 mov edi, [ebp+0x38]
    c.ebx = 0u;  // 000312B9 xor ebx, ebx
    ua = (c.ecx & 0xFF);
    W32(c.edi, 0x1u);  // 000312BD mov dword ptr [edi], 0x01
    if (int8_t(ua) < 0) {  // 000312C3 jns 0x00031303
        SetHigh8(c.ebx, uint32_t(R8(c.eax)));  // 000312C5 mov bh, byte ptr [eax]
        c.edi = uint32_t(R8(c.eax + 0x1u));  // 000312C7 movzx edi, byte ptr [eax+0x01]
        c.esi = uint32_t(int32_t(int16_t((c.ebx & 0xFFFF))));  // 000312CB movsx esi, bx
        c.esi = c.esi | c.edi;  // 000312CE or esi, edi
        c.esi = c.esi << 2u;  // 000312D0 shl esi, 0x02
        W32(c.edx, c.esi);  // 000312D3 mov [edx], esi
        c.eax = c.eax + 1u;  // 000312D5 inc eax
        c.edi = uint32_t(R8(c.eax + 0x2u));  // 000312D6 movzx edi, byte ptr [eax+0x02]
        c.eax = c.eax + 1u;  // 000312DA inc eax
        c.ebx = 0u;  // 000312DB xor ebx, ebx
        SetHigh8(c.ebx, uint32_t(R8(c.eax)));  // 000312DD mov bh, byte ptr [eax]
        c.esi = uint32_t(int32_t(int16_t((c.ebx & 0xFFFF))));  // 000312DF movsx esi, bx
        c.esi = c.esi | c.edi;  // 000312E2 or esi, edi
        c.eax = c.eax + 1u;  // 000312E4 inc eax
        c.esi = c.esi << 2u;  // 000312E5 shl esi, 0x02
        c.eax = c.eax + 1u;  // 000312E8 inc eax
        W32(c.edx + 0x4u, c.esi);  // 000312E9 mov [edx+0x04], esi
        c.edi = uint32_t(R8(c.eax + 0x1u));  // 000312EC movzx edi, byte ptr [eax+0x01]
        c.ebx = 0u;  // 000312F0 xor ebx, ebx
        SetHigh8(c.ebx, uint32_t(R8(c.eax)));  // 000312F2 mov bh, byte ptr [eax]
        c.esi = uint32_t(int32_t(int16_t((c.ebx & 0xFFFF))));  // 000312F4 movsx esi, bx
        c.esi = c.esi | c.edi;  // 000312F7 or esi, edi
        c.eax = c.eax + 1u;  // 000312F9 inc eax
        c.eax = c.eax + 1u;  // 000312FA inc eax
        c.esi = c.esi << 2u;  // 000312FB shl esi, 0x02
        W32(c.edx + 0xCu, c.esi);  // 000312FE mov [edx+0x0C], esi
        goto loc_00031320;  // 00031301 jmp 0x00031320
    }
    W32(c.edx + 0x4u, c.esi);  // 00031303 mov [edx+0x04], esi
    W32(c.edx + 0xCu, c.esi);  // 00031306 mov [edx+0x0C], esi
    SetHigh8(c.ebx, uint32_t(R8(c.eax)));  // 00031309 mov bh, byte ptr [eax]
    c.edi = uint32_t(R8(c.eax + 0x1u));  // 0003130B movzx edi, byte ptr [eax+0x01]
    c.esi = uint32_t(int32_t(int16_t((c.ebx & 0xFFFF))));  // 0003130F movsx esi, bx
    c.esi = c.esi | c.edi;  // 00031312 or esi, edi
    c.eax = c.eax + 1u;  // 00031314 inc eax
    c.esi = c.esi << 2u;  // 00031315 shl esi, 0x02
    c.eax = c.eax + 1u;  // 00031318 inc eax
    ua = (c.ecx & 0xFF); ub = 0x40u;
    W32(c.edx, c.esi);  // 0003131C mov [edx], esi
    if ((ua & ub) == 0) goto loc_00031332;  // 0003131E jz 0x00031332
loc_00031320:
    c.edi = uint32_t(R8(c.eax + 0x1u));  // 00031320 movzx edi, byte ptr [eax+0x01]
    c.ebx = 0u;  // 00031324 xor ebx, ebx
    SetHigh8(c.ebx, uint32_t(R8(c.eax)));  // 00031326 mov bh, byte ptr [eax]
    c.esi = uint32_t(int32_t(int16_t((c.ebx & 0xFFFF))));  // 00031328 movsx esi, bx
    c.esi = c.esi | c.edi;  // 0003132B or esi, edi
    c.eax = c.eax + 1u;  // 0003132D inc eax
    c.eax = c.eax + 1u;  // 0003132E inc eax
    c.esi = c.esi << 2u;  // 0003132F shl esi, 0x02
loc_00031332:
    W32(c.edx + 0x10u, c.esi);  // 00031332 mov [edx+0x10], esi
loc_00031335:
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x20u);  // 00031335 and cl, 0x20
    c.edx = 0u;  // 00031338 xor edx, edx
    ua = (c.ecx & 0xFF); ub = 0x20u;
    c.ecx = R32(c.ebp + 0x3Cu);  // 0003133D mov ecx, [ebp+0x3C]
    SetLow8(c.edx, (ua != ub) ? 1u : 0u);  // 00031340 setnz dl
    c.edi = Pop(c);  // 00031343 pop edi
    c.esi = Pop(c);  // 00031344 pop esi
    c.ebx = Pop(c);  // 00031345 pop ebx
    W32(c.ecx, c.edx);  // 00031346 mov [ecx], edx
    c.ecx = R32(c.ebp + 0x8u);  // 00031348 mov ecx, [ebp+0x08]
    ua = R32(c.ecx + 0x8u); ub = c.eax;
    W32(c.ecx + 0x4u, c.eax);  // 0003134E mov [ecx+0x04], eax
    c.eax = c.eax - c.eax - ((ua < ub) ? 1u : 0u);  // 00031351 sbb eax, eax
    c.eax = c.eax & 0x140Du;  // 00031353 and eax, 0x140D
    c.ebp = Pop(c);  // 00031358 pop ebp
    return Ret(c, 0x38);  // 00031359 ret 0x38
}

// TT_LoadGlyphMetrics (000313A0): (the loader and the glyph) the glyph's metrics looked for in the font's own tables, which one gave them noted (1, 2 or 3)
void TT_LoadGlyphMetrics(X86Context& c) {
    Push(c, c.ebp);  // 000313A0 push ebp
    c.ebp = c.esp;  // 000313A1 mov ebp, esp
    Push(c, c.ecx);  // 000313A3 push ecx
    Push(c, c.ecx);  // 000313A4 push ecx
    c.eax = R32(c.ebp + 0x1Cu);  // 000313A5 mov eax, [ebp+0x1C]
    c.ecx = R32(c.ebp + 0x20u);  // 000313A8 mov ecx, [ebp+0x20]
    W16(c.eax, uint16_t(0x1u));  // 000313AB mov word ptr [eax], 0x01
    c.eax = 0u;  // 000313B0 xor eax, eax
    Push(c, c.esi);  // 000313B2 push esi
    Push(c, c.eax);  // 000313B3 push eax
    Push(c, c.eax);  // 000313B4 push eax
    W32(c.edi, c.eax);  // 000313B5 mov [edi], eax
    W16(c.ebx, uint16_t((c.eax & 0xFFFF)));  // 000313B7 mov word ptr [ebx], ax
    W16(c.ecx, uint16_t((c.eax & 0xFFFF)));  // 000313BA mov word ptr [ecx], ax
    c.eax = R32(c.ebp + 0x8u);  // 000313BD mov eax, [ebp+0x08]
    Push(c, 0x11u);  // 000313C0 push 0x11
    c.esi = c.ebp - 0x4u;  // 000313C2 lea esi, [ebp-0x04]
    c.ecx = Pop(c);  // 000313C5 pop ecx
    c.edx = c.edx | 0xFFFFFFFFu;  // 000313C6 or edx, 0xFFFFFFFF
    CallAt(c, 0x00030154, 0x000313CE);  // 000313C9 call 0x00030154
    if (c.eax != 0) goto loc_00031406;  // 000313D0 jnz 0x00031406
    c.edx = R32(c.ebp - 0x4u);  // 000313D2 mov edx, [ebp-0x04]
    if (c.edx == 0) goto loc_00031404;  // 000313D7 jz 0x00031404
    Push(c, c.edi);  // 000313D9 push edi
    Push(c, R32(c.ebp + 0x18u));  // 000313DA push [ebp+0x18]
    Push(c, R32(c.ebp + 0x14u));  // 000313DD push [ebp+0x14]
    Push(c, R32(c.ebp + 0x10u));  // 000313E0 push [ebp+0x10]
    Push(c, R32(c.ebp + 0xCu));  // 000313E3 push [ebp+0x0C]
    CallAt(c, 0x00031488, 0x000313EB);  // 000313E6 call 0x00031488
    if (c.eax == 0) goto loc_0003140B;  // 000313ED jz 0x0003140B
    c.eax = R32(c.ebp + 0x1Cu);  // 000313EF mov eax, [ebp+0x1C]
    W16(c.eax, uint16_t(0x2u));  // 000313F2 mov word ptr [eax], 0x02
loc_000313F7:
    c.esi = R32(c.ebp + 0x8u);  // 000313F7 mov esi, [ebp+0x08]
loc_000313FA:
    Push(c, R32(c.ebp - 0x4u));  // 000313FA push [ebp-0x04]
    Push(c, R32(c.esi));  // 000313FD push [esi]
    CallAt(c, R32(c.esi + 0x8u), 0x00031402);  // 000313FF call [esi+0x08]
    c.ecx = Pop(c);  // 00031402 pop ecx
    c.ecx = Pop(c);  // 00031403 pop ecx
loc_00031404:
    c.eax = 0u;  // 00031404 xor eax, eax
loc_00031406:
    c.esi = Pop(c);  // 00031406 pop esi
    c.esp = c.ebp; c.ebp = Pop(c);  // 00031407 leave
    return Ret(c, 0x1C);  // 00031408 ret 0x1C
loc_0003140B:
    c.eax = R32(c.ebp + 0x8u);  // 0003140B mov eax, [ebp+0x08]
    Push(c, 0x0u);  // 0003140E push 0x00
    Push(c, 0x0u);  // 00031410 push 0x00
    Push(c, 0x12u);  // 00031412 push 0x12
    c.esi = c.ebp - 0x8u;  // 00031414 lea esi, [ebp-0x08]
    c.ecx = Pop(c);  // 00031417 pop ecx
    c.edx = c.edx | 0xFFFFFFFFu;  // 00031418 or edx, 0xFFFFFFFF
    CallAt(c, 0x00030154, 0x00031420);  // 0003141B call 0x00030154
    if (c.eax != 0) goto loc_00031406;  // 00031422 jnz 0x00031406
    c.esi = R32(c.ebp - 0x8u);  // 00031424 mov esi, [ebp-0x08]
    if (c.esi == 0) goto loc_000313F7;  // 00031429 jz 0x000313F7
    Push(c, c.edi);  // 0003142B push edi
    Push(c, R32(c.ebp + 0x10u));  // 0003142C push [ebp+0x10]
    c.eax = c.esi;  // 0003142F mov eax, esi
    Push(c, R32(c.ebp + 0xCu));  // 00031431 push [ebp+0x0C]
    CallAt(c, 0x0003159B, 0x00031439);  // 00031434 call 0x0003159B
    if (c.eax == 0) goto loc_00031478;  // 0003143B jz 0x00031478
    c.eax = R32(c.edi);  // 0003143D mov eax, [edi]
    SetLow16(c.eax, uint32_t(R8(c.eax + c.esi * 1 + 0x1Au)));  // 0003143F movzx ax, byte ptr [eax+esi*1+0x1A]
    c.ecx = R32(c.ebp + 0x20u);  // 00031445 mov ecx, [ebp+0x20]
    c.edx = R32(c.ebp - 0x4u);  // 00031448 mov edx, [ebp-0x04]
    W16(c.ebx, uint16_t((c.eax & 0xFFFF)));  // 0003144B mov word ptr [ebx], ax
    c.eax = R32(c.edi);  // 0003144E mov eax, [edi]
    SetLow16(c.eax, uint32_t(R8(c.eax + c.esi * 1 + 0x1Bu)));  // 00031450 movzx ax, byte ptr [eax+esi*1+0x1B]
    Push(c, c.edi);  // 00031456 push edi
    Push(c, R32(c.ebp + 0x18u));  // 00031457 push [ebp+0x18]
    W16(c.ecx, uint16_t((c.eax & 0xFFFF)));  // 0003145A mov word ptr [ecx], ax
    Push(c, R32(c.ebp + 0x14u));  // 0003145D push [ebp+0x14]
    Push(c, c.eax);  // 00031460 push eax
    c.eax = 0u;  // 00031461 xor eax, eax
    SetLow16(c.eax, uint32_t(R16(c.ebx)));  // 00031463 mov ax, word ptr [ebx]
    Push(c, c.eax);  // 00031466 push eax
    CallAt(c, 0x00031488, 0x0003146C);  // 00031467 call 0x00031488
    if (c.eax == 0) goto loc_00031478;  // 0003146E jz 0x00031478
    c.eax = R32(c.ebp + 0x1Cu);  // 00031470 mov eax, [ebp+0x1C]
    W16(c.eax, uint16_t(0x3u));  // 00031473 mov word ptr [eax], 0x03
loc_00031478:
    Push(c, c.esi);  // 00031478 push esi
    c.esi = R32(c.ebp + 0x8u);  // 00031479 mov esi, [ebp+0x08]
    Push(c, R32(c.esi));  // 0003147C push [esi]
    CallAt(c, R32(c.esi + 0x8u), 0x00031481);  // 0003147E call [esi+0x08]
    c.ecx = Pop(c);  // 00031481 pop ecx
    c.ecx = Pop(c);  // 00031482 pop ecx
    goto loc_000313FA;  // 00031483 jmp 0x000313FA
}

// TT_PickOffsets (00032580): (ecx the record, esi the base, edx and edi where the two go, their defaults on the stack) two addresses set from the record's offsets (+0x48, +0x4C) and the base, or from the defaults where an offset is 0
void TT_PickOffsets(X86Context& c) {
    c.eax = R32(c.ecx + 0x48u);  // 00032580 mov eax, [ecx+0x48]
    if (c.eax != 0) {  // 00032585 jz 0x0003258B
        c.eax = c.eax + c.esi;  // 00032587 add eax, esi
        goto loc_0003258F;  // 00032589 jmp 0x0003258F
    }
    c.eax = R32(c.esp + 0x4u);  // 0003258B mov eax, [esp+0x04]
loc_0003258F:
    W32(c.edx, c.eax);  // 0003258F mov [edx], eax
    c.ecx = R32(c.ecx + 0x4Cu);  // 00032591 mov ecx, [ecx+0x4C]
    if (c.ecx != 0) {  // 00032596 jz 0x0003259E
        c.ecx = c.ecx + c.esi;  // 00032598 add ecx, esi
        W32(c.edi, c.ecx);  // 0003259A mov [edi], ecx
        goto loc_000325A4;  // 0003259C jmp 0x000325A4
    }
    c.eax = R32(c.esp + 0x8u);  // 0003259E mov eax, [esp+0x08]
    W32(c.edi, c.eax);  // 000325A2 mov [edi], eax
loc_000325A4:
    return Ret(c, 0x8);  // 000325A4 ret 0x08
}

// TT_RunForward (00032750): (eax the driver's record, three words on the stack) the call passed on to 0x3B759 with the record's word at +8
void TT_RunForward(X86Context& c) {
    Push(c, R32(c.esp + 0xCu));  // 00032750 push [esp+0x0C]
    Push(c, R32(c.eax + 0x8u));  // 00032754 push [eax+0x08]
    c.eax = R32(c.esp + 0xCu);  // 00032757 mov eax, [esp+0x0C]
    Push(c, R32(c.esp + 0x10u));  // 0003275B push [esp+0x10]
    CallAt(c, 0x0003B759, 0x00032764);  // 0003275F call 0x0003B759
    return Ret(c, 0xC);  // 00032764 ret 0x0C
}

// FT_CrossSign (00033910): (eax, ecx and two words on the stack) the sign of a cross product: -1, 0 or 1
void FT_CrossSign(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(R32(c.esp + 0x4u)));  // 00033910 imul ecx, [esp+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.esp + 0x8u)));  // 00033915 imul eax, [esp+0x08]
    ua = c.eax; ub = c.ecx;
    c.eax = c.eax - c.ecx;  // 0003391A sub eax, ecx
    if (int32_t(ua - ub) < 0) {  // 0003391C jns 0x00033923
        c.eax = c.eax | 0xFFFFFFFFu;  // 0003391E or eax, 0xFFFFFFFF
        goto loc_0003392C;  // 00033921 jmp 0x0003392C
    }
    c.ecx = 0u;  // 00033923 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00033927 setnle cl
    c.eax = c.ecx;  // 0003392A mov eax, ecx
loc_0003392C:
    return Ret(c, 0x8);  // 0003392C ret 0x08
}

// FT_SegmentBounds (000345A0): (two points on the stack, eax and ecx where the least and the greatest corner go) the box around a segment
void FT_SegmentBounds(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0xCu);  // 000345A0 mov edx, [esp+0x0C]
    Push(c, c.ebx);  // 000345A4 push ebx
    Push(c, c.esi);  // 000345A5 push esi
    c.esi = R32(c.esp + 0xCu);  // 000345A6 mov esi, [esp+0x0C]
    ua = c.edx; ub = c.esi;
    Push(c, c.edi);  // 000345AC push edi
    c.edi = R32(c.esp + 0x14u);  // 000345AD mov edi, [esp+0x14]
    W32(c.eax, c.esi);  // 000345B1 mov [eax], esi
    W32(c.eax + 0x4u, c.edi);  // 000345B3 mov [eax+0x04], edi
    if (int32_t(ua) < int32_t(ub)) {  // 000345B6 jnl 0x000345BA
        W32(c.eax, c.edx);  // 000345B8 mov [eax], edx
    }
    c.ebx = R32(c.esp + 0x1Cu);  // 000345BA mov ebx, [esp+0x1C]
    if (int32_t(c.ebx) < int32_t(R32(c.eax + 0x4u))) {  // 000345C1 jnl 0x000345C6
        W32(c.eax + 0x4u, c.ebx);  // 000345C3 mov [eax+0x04], ebx
    }
    ua = c.edx; ub = c.esi;
    W32(c.ecx, c.esi);  // 000345C8 mov [ecx], esi
    W32(c.ecx + 0x4u, c.edi);  // 000345CA mov [ecx+0x04], edi
    if (int32_t(ua) > int32_t(ub)) {  // 000345CD jle 0x000345D1
        W32(c.ecx, c.edx);  // 000345CF mov [ecx], edx
    }
    if (int32_t(c.ebx) > int32_t(R32(c.ecx + 0x4u))) {  // 000345D4 jle 0x000345D9
        W32(c.ecx + 0x4u, c.ebx);  // 000345D6 mov [ecx+0x04], ebx
    }
    c.edi = Pop(c);  // 000345D9 pop edi
    c.esi = Pop(c);  // 000345DA pop esi
    c.ebx = Pop(c);  // 000345DB pop ebx
    return Ret(c, 0x10);  // 000345DC ret 0x10
}

// TT_CopySizeTables (00034F60): (eax the source, edx the copy) the control values' and the storage's pairs of words copied from one record to another, with their count and the word at +0x16E
void TT_CopySizeTables(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00034F60 push ebp
    c.ebp = c.esp;  // 00034F61 mov ebp, esp
    Push(c, c.ecx);  // 00034F63 push ecx
    c.ecx = R32(c.eax + 0x130u);  // 00034F64 mov ecx, [eax+0x130]
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) & 0x0u);  // 00034F6A and dword ptr [ebp-0x04], 0x00
    ua = uint32_t(R16(c.ecx + 0x14u)); ub = 0x0u;
    Push(c, c.ebx);  // 00034F73 push ebx
    Push(c, c.esi);  // 00034F74 push esi
    Push(c, c.edi);  // 00034F75 push edi
    if (ua <= ub) goto loc_00034FAA;  // 00034F76 jbe 0x00034FAA
loc_00034F78:
    c.ecx = R32(c.ebp - 0x4u);  // 00034F78 mov ecx, [ebp-0x04]
    c.esi = R32(c.eax + 0x94u);  // 00034F7B mov esi, [eax+0x94]
    c.edi = R32(c.edx + 0x94u);  // 00034F81 mov edi, [edx+0x94]
    c.ecx = c.ecx << 3u;  // 00034F87 shl ecx, 0x03
    c.ebx = R32(c.esi + c.ecx * 1);  // 00034F8A mov ebx, [esi+ecx*1]
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) + 1u);  // 00034F8D inc [ebp-0x04]
    W32(c.edi + c.ecx * 1, c.ebx);  // 00034F90 mov [edi+ecx*1], ebx
    c.esi = R32(c.esi + c.ecx * 1 + 0x4u);  // 00034F93 mov esi, [esi+ecx*1+0x04]
    W32(c.edi + c.ecx * 1 + 0x4u, c.esi);  // 00034F97 mov [edi+ecx*1+0x04], esi
    c.ecx = R32(c.eax + 0x130u);  // 00034F9B mov ecx, [eax+0x130]
    c.ecx = uint32_t(R16(c.ecx + 0x14u));  // 00034FA1 movzx ecx, word ptr [ecx+0x14]
    if (int32_t(R32(c.ebp - 0x4u)) < int32_t(c.ecx)) goto loc_00034F78;  // 00034FA8 jl 0x00034F78
loc_00034FAA:
    c.ecx = R32(c.eax + 0x128u);  // 00034FAA mov ecx, [eax+0x128]
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) & 0x0u);  // 00034FB0 and dword ptr [ebp-0x04], 0x00
    W32(c.edx + 0x128u, c.ecx);  // 00034FB4 mov [edx+0x128], ecx
    if (int32_t(R32(c.eax + 0x128u)) <= int32_t(0x0u)) goto loc_00034FF1;  // 00034FC1 jle 0x00034FF1
loc_00034FC3:
    c.ecx = R32(c.ebp - 0x4u);  // 00034FC3 mov ecx, [ebp-0x04]
    c.esi = R32(c.eax + 0x98u);  // 00034FC6 mov esi, [eax+0x98]
    c.edi = R32(c.edx + 0x98u);  // 00034FCC mov edi, [edx+0x98]
    c.ecx = c.ecx << 3u;  // 00034FD2 shl ecx, 0x03
    c.ebx = R32(c.esi + c.ecx * 1);  // 00034FD5 mov ebx, [esi+ecx*1]
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) + 1u);  // 00034FD8 inc [ebp-0x04]
    W32(c.edi + c.ecx * 1, c.ebx);  // 00034FDB mov [edi+ecx*1], ebx
    c.esi = R32(c.esi + c.ecx * 1 + 0x4u);  // 00034FDE mov esi, [esi+ecx*1+0x04]
    W32(c.edi + c.ecx * 1 + 0x4u, c.esi);  // 00034FE2 mov [edi+ecx*1+0x04], esi
    c.ecx = R32(c.ebp - 0x4u);  // 00034FE6 mov ecx, [ebp-0x04]
    if (int32_t(c.ecx) < int32_t(R32(c.eax + 0x128u))) goto loc_00034FC3;  // 00034FEF jl 0x00034FC3
loc_00034FF1:
    SetLow16(c.eax, uint32_t(R16(c.eax + 0x16Eu)));  // 00034FF1 mov ax, word ptr [eax+0x16E]
    c.edi = Pop(c);  // 00034FF8 pop edi
    c.esi = Pop(c);  // 00034FF9 pop esi
    W16(c.edx + 0x16Eu, uint16_t((c.eax & 0xFFFF)));  // 00034FFA mov word ptr [edx+0x16E], ax
    c.ebx = Pop(c);  // 00035001 pop ebx
    c.esp = c.ebp; c.ebp = Pop(c);  // 00035002 leave
    return Ret(c);  // 00035003 ret
}

// FT_MulDivSaturate (00038340): (a, b and c) a fixed point product and quotient with the signs taken off, held to 0x7FFFFFFF when it is too large, the sign put back
void FT_MulDivSaturate(X86Context& c) {
    bool f_383A3 = false;
    Push(c, c.ebp);  // 00038340 push ebp
    c.ebp = c.esp;  // 00038341 mov ebp, esp
    Push(c, c.ecx);  // 00038343 push ecx
    Push(c, c.ecx);  // 00038344 push ecx
    if (c.edx == 0) goto loc_000383AA;  // 00038347 jz 0x000383AA
    if (c.eax == 0) goto loc_000383AA;  // 0003834B jz 0x000383AA
    Push(c, c.esi);  // 0003834D push esi
    c.ecx = c.ebp - 0x8u;  // 0003834E lea ecx, [ebp-0x08]
    Push(c, c.ecx);  // 00038351 push ecx
    CallAt(c, 0x00038064, 0x00038357);  // 00038352 call 0x00038064
    c.edx = R32(c.ebp - 0x4u);  // 00038357 mov edx, [ebp-0x04]
    c.eax = R32(c.ebp - 0x8u);  // 0003835A mov eax, [ebp-0x08]
    c.ecx = c.edx;  // 0003835D mov ecx, edx
    c.ecx = c.ecx >> 30u;  // 0003835F shr ecx, 0x1E
    c.esi = c.eax;  // 00038362 mov esi, eax
    c.esi = c.esi << 2u;  // 00038364 shl esi, 0x02
    c.edx = c.edx >> 29u;  // 00038367 shr edx, 0x1D
    c.ecx = c.ecx | c.esi;  // 0003836A or ecx, esi
    c.edx = c.edx & 0x1u;  // 0003836C and edx, 0x01
    c.ecx = c.ecx + c.edx;  // 0003836F add ecx, edx
    c.esi = c.eax;  // 00038371 mov esi, eax
    c.edx = 0xC0000000u;  // 00038373 mov edx, 0xC0000000
    c.esi = c.esi & c.edx;  // 00038378 and esi, edx
    if (c.esi != 0) goto loc_0003838B;  // 0003837A jnz 0x0003838B
    if (int32_t(c.ecx) < 0) goto loc_00038384;  // 0003837E jl 0x00038384
loc_00038380:
    c.eax = c.ecx;  // 00038380 mov eax, ecx
    goto loc_000383A7;  // 00038382 jmp 0x000383A7
loc_00038384:
    c.eax = 0x7FFFFFFFu;  // 00038384 mov eax, 0x7FFFFFFF
    goto loc_000383A7;  // 00038389 jmp 0x000383A7
loc_0003838B:
    if (c.esi == c.edx) {  // 0003838D jnz 0x0003839A
        if (int32_t(c.ecx) <= 0) goto loc_00038380;  // 00038391 jle 0x00038380
        c.eax = 0x80000000u;  // 00038393 mov eax, 0x80000000
        goto loc_000383A7;  // 00038398 jmp 0x000383A7
    }
    c.ecx = 0x80000000u;  // 0003839A mov ecx, 0x80000000
    c.eax = c.eax & c.ecx;  // 0003839F and eax, ecx
    f_383A3 = c.eax != 0;  // 000383A1 neg eax (the flags 000383A3 uses)
    c.eax = 0u - c.eax;  // 000383A1 neg eax
    c.eax = c.eax - c.eax - ((f_383A3) ? 1u : 0u);  // 000383A3 sbb eax, eax
    c.eax = c.eax + c.ecx;  // 000383A5 add eax, ecx
loc_000383A7:
    c.esi = Pop(c);  // 000383A7 pop esi
    c.esp = c.ebp; c.ebp = Pop(c);  // 000383A8 leave
    return Ret(c);  // 000383A9 ret
loc_000383AA:
    c.eax = 0u;  // 000383AA xor eax, eax
    c.esp = c.ebp; c.ebp = Pop(c);  // 000383AC leave
    return Ret(c);  // 000383AD ret
}

// FT_SqrtFixed (000383D0): (the value) a fixed point square root, bit by bit
void FT_SqrtFixed(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = 0u;  // 000383D0 xor ecx, ecx
    if (int32_t(c.eax) < 0) {  // 000383D4 jnl 0x000383DC
        c.eax = 0x80000000u;  // 000383D6 mov eax, 0x80000000
        return Ret(c);  // 000383DB ret
    }
    c.edx = 0x40000000u;  // 000383DC mov edx, 0x40000000
    if (c.eax >= c.edx) {  // 000383E3 jb 0x000383EC
        c.eax = c.eax + 0xC0000000u;  // 000383E5 add eax, 0xC0000000
        c.ecx = c.edx;  // 000383EA mov ecx, edx
    }
    c.edx = 0x10000000u;  // 000383EC mov edx, 0x10000000
    Push(c, c.esi);  // 000383F1 push esi
loc_000383F2:
    c.esi = c.edx + c.ecx * 1;  // 000383F2 lea esi, [edx+ecx*1]
    if (c.eax >= c.esi) {  // 000383F7 jb 0x000383FE
        c.eax = c.eax - c.esi;  // 000383F9 sub eax, esi
        c.ecx = c.ecx + c.edx * 2;  // 000383FB lea ecx, [ecx+edx*2]
    }
    c.eax = c.eax << 1u;  // 000383FE shl eax, 0x01
    c.edx = c.edx >> 1u;  // 00038400 shr edx, 0x01
    if (c.edx != 0) goto loc_000383F2;  // 00038402 jnz 0x000383F2
    ua = c.eax; ub = c.ecx;
    c.esi = Pop(c);  // 00038406 pop esi
    if (ua > ub) {  // 00038407 jbe 0x00038412
        c.eax = c.eax - c.ecx;  // 00038409 sub eax, ecx
        c.eax = c.eax + c.eax * 1 - 0x1u;  // 0003840B lea eax, [eax+eax*1-0x01]
        c.ecx = c.ecx + 1u;  // 0003840F inc ecx
        goto loc_00038414;  // 00038410 jmp 0x00038414
    }
    c.eax = c.eax << 1u;  // 00038412 shl eax, 0x01
loc_00038414:
    c.eax = c.eax - c.eax - ((c.ecx < c.eax) ? 1u : 0u);  // 00038416 sbb eax, eax
    c.eax = 0u - c.eax;  // 00038418 neg eax
    c.eax = c.eax + c.ecx;  // 0003841A add eax, ecx
    return Ret(c);  // 0003841C ret
}

// FT_MatrixCheckRows (00038570): (eax the matrix) 0x3854D on both rows, the answers or'ed
void FT_MatrixCheckRows(X86Context& c) {
    Push(c, c.ebx);  // 00038570 push ebx
    Push(c, c.esi);  // 00038571 push esi
    Push(c, c.edi);  // 00038572 push edi
    Push(c, 0x2u);  // 00038573 push 0x02
    c.esi = c.eax;  // 00038575 mov esi, eax
    c.edi = 0u;  // 00038577 xor edi, edi
    c.ebx = Pop(c);  // 00038579 pop ebx
loc_0003857A:
    c.eax = R32(c.esi);  // 0003857A mov eax, [esi]
    c.esi = c.esi + 0x4u;  // 0003857C add esi, 0x04
    c.ecx = R32(c.esi);  // 0003857F mov ecx, [esi]
    CallAt(c, 0x0003854D, 0x00038586);  // 00038581 call 0x0003854D
    c.edi = c.edi | c.eax;  // 00038586 or edi, eax
    c.esi = c.esi + 0x8u;  // 00038588 add esi, 0x08
    c.ebx = c.ebx - 1u;  // 0003858B dec ebx
    if (c.ebx != 0) goto loc_0003857A;  // 0003858C jnz 0x0003857A
    c.eax = c.edi;  // 0003858E mov eax, edi
    c.edi = Pop(c);  // 00038590 pop edi
    c.esi = Pop(c);  // 00038591 pop esi
    c.ebx = Pop(c);  // 00038592 pop ebx
    return Ret(c);  // 00038593 ret
}

// FT_CountShift (00038850): (ecx the bits) how far a word is shifted until its bits are gone
void FT_CountShift(X86Context& c) {
    c.eax = 0u;  // 00038850 xor eax, eax
    goto loc_00038857;  // 00038852 jmp 0x00038857
loc_00038854:
    c.ecx = c.ecx >> 1u;  // 00038854 shr ecx, 0x01
    c.eax = c.eax + 1u;  // 00038856 inc eax
loc_00038857:
    if (((c.ecx & 0xFF) & 0x1u) == 0) goto loc_00038854;  // 0003885A jz 0x00038854
    return Ret(c);  // 0003885C ret
}

// FT_FoldOrigin (00038870): (esi the scaler) the origin taken out of both rows' offsets (0x3819B), set to 0 and the shift made whole
void FT_FoldOrigin(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 00038870 push ebx
    c.ebx = R32(c.esi + 0x8u);  // 00038871 mov ebx, [esi+0x08]
    ua = c.ebx;
    Push(c, c.edi);  // 00038876 push edi
    c.edi = R32(c.esi + 0x20u);  // 00038877 mov edi, [esi+0x20]
    if (ua != 0) {  // 0003887A jz 0x00038897
        Push(c, c.edi);  // 0003887C push edi
        Push(c, R32(c.esi + 0x18u));  // 0003887D push [esi+0x18]
        c.edx = c.ebx;  // 00038880 mov edx, ebx
        CallAt(c, 0x0003819B, 0x00038887);  // 00038882 call 0x0003819B
        W32(c.esi, R32(c.esi) - c.eax);  // 00038887 sub [esi], eax
        Push(c, c.edi);  // 00038889 push edi
        Push(c, R32(c.esi + 0x1Cu));  // 0003888A push [esi+0x1C]
        c.edx = c.ebx;  // 0003888D mov edx, ebx
        CallAt(c, 0x0003819B, 0x00038894);  // 0003888F call 0x0003819B
        W32(c.esi + 0x4u, R32(c.esi + 0x4u) - c.eax);  // 00038894 sub [esi+0x04], eax
    }
    c.ebx = R32(c.esi + 0x14u);  // 00038897 mov ebx, [esi+0x14]
    if (c.ebx != 0) {  // 0003889C jz 0x000388BA
        Push(c, c.edi);  // 0003889E push edi
        Push(c, R32(c.esi + 0x18u));  // 0003889F push [esi+0x18]
        c.edx = c.ebx;  // 000388A2 mov edx, ebx
        CallAt(c, 0x0003819B, 0x000388A9);  // 000388A4 call 0x0003819B
        W32(c.esi + 0xCu, R32(c.esi + 0xCu) - c.eax);  // 000388A9 sub [esi+0x0C], eax
        Push(c, c.edi);  // 000388AC push edi
        Push(c, R32(c.esi + 0x1Cu));  // 000388AD push [esi+0x1C]
        c.edx = c.ebx;  // 000388B0 mov edx, ebx
        CallAt(c, 0x0003819B, 0x000388B7);  // 000388B2 call 0x0003819B
        W32(c.esi + 0x10u, R32(c.esi + 0x10u) - c.eax);  // 000388B7 sub [esi+0x10], eax
    }
    W32(c.esi + 0x1Cu, R32(c.esi + 0x1Cu) & 0x0u);  // 000388BA and dword ptr [esi+0x1C], 0x00
    W32(c.esi + 0x18u, R32(c.esi + 0x18u) & 0x0u);  // 000388BE and dword ptr [esi+0x18], 0x00
    c.edi = c.edi + 0x2u;  // 000388C2 add edi, 0x02
    c.edi = uint32_t(int32_t(c.edi) >> 14u);  // 000388C5 sar edi, 0x0E
    W32(c.esi + 0x20u, c.edi);  // 000388C8 mov [esi+0x20], edi
    c.edi = Pop(c);  // 000388CB pop edi
    c.ebx = Pop(c);  // 000388CC pop ebx
    return Ret(c);  // 000388CD ret
}

// FT_SetupProjection (000392B0): (eax and ecx the two terms, esi where the ratio goes) the scale of a projection: both terms shifted to fit, their ratio kept and the fastest of three functions picked (0x3924C, 0x39267, 0x3929E)
void FT_SetupProjection(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 000392B0 push ebx
    Push(c, c.edi);  // 000392B1 push edi
    c.edi = c.eax;  // 000392B2 mov edi, eax
    c.ebx = c.ecx;  // 000392B4 mov ebx, ecx
    c.ecx = c.ecx | c.edi;  // 000392B6 or ecx, edi
    CallAt(c, 0x00038850, 0x000392BD);  // 000392B8 call 0x00038850
    c.ecx = c.eax;  // 000392BD mov ecx, eax
    c.ecx = c.ecx - 1u;  // 000392BF dec ecx
    if (int32_t(c.ecx) > 0) {  // 000392C2 jle 0x000392C8
        c.ebx = uint32_t(int32_t(c.ebx) >> (c.ecx & 31));  // 000392C4 sar ebx, cl
        c.edi = uint32_t(int32_t(c.edi) >> (c.ecx & 31));  // 000392C6 sar edi, cl
    }
    if (int32_t(c.ebx) < int32_t(0x2000000u)) {  // 000392CE jnl 0x000392D5
        c.ebx = c.ebx << 6u;  // 000392D0 shl ebx, 0x06
        goto loc_000392D8;  // 000392D3 jmp 0x000392D8
    }
    c.edi = uint32_t(int32_t(c.edi) >> 6u);  // 000392D5 sar edi, 0x06
loc_000392D8:
    Push(c, c.edi);  // 000392D8 push edi
    c.eax = c.ebx;  // 000392D9 mov eax, ebx
    CallAt(c, 0x000382FB, 0x000392E0);  // 000392DB call 0x000382FB
    ua = c.ebx; ub = 0x7FFFu;
    W32(c.esi, c.eax);  // 000392E6 mov [esi], eax
    if (int32_t(ua) <= int32_t(ub)) {  // 000392E8 jnle 0x0003930C
        c.ecx = c.edi;  // 000392EA mov ecx, edi
        CallAt(c, 0x0003883C, 0x000392F1);  // 000392EC call 0x0003883C
        ua = c.eax;
        W32(c.esi + 0x8u, c.ebx);  // 000392F3 mov [esi+0x08], ebx
        W32(c.esi + 0x4u, c.edi);  // 000392F6 mov [esi+0x04], edi
        if (int32_t(ua) >= 0) {  // 000392F9 jl 0x00039305
            W32(c.esi + 0xCu, c.eax);  // 000392FB mov [esi+0x0C], eax
            c.eax = 0x3924Cu;  // 000392FE mov eax, 0x3924C
            goto loc_00039311;  // 00039303 jmp 0x00039311
        }
        c.eax = 0x39267u;  // 00039305 mov eax, 0x39267
        goto loc_00039311;  // 0003930A jmp 0x00039311
    }
    c.eax = 0x3929Eu;  // 0003930C mov eax, 0x3929E
loc_00039311:
    c.edi = Pop(c);  // 00039311 pop edi
    c.ebx = Pop(c);  // 00039312 pop ebx
    return Ret(c);  // 00039313 ret
}

// TT_ClearZone (00039F10): (edx the glyph zone, the points and the contours on the stack) a glyph zone's arrays cleared
void TT_ClearZone(X86Context& c) {
    c.eax = uint32_t(R16(c.esp + 0x4u));  // 00039F10 movzx eax, word ptr [esp+0x04]
    Push(c, c.ebx);  // 00039F15 push ebx
    Push(c, c.esi);  // 00039F16 push esi
    Push(c, c.edi);  // 00039F17 push edi
    c.edi = R32(c.edx);  // 00039F18 mov edi, [edx]
    c.esi = c.eax;  // 00039F1A mov esi, eax
    c.eax = 0u;  // 00039F1C xor eax, eax
    c.esi = c.esi << 2u;  // 00039F1E shl esi, 0x02
    c.ecx = c.esi;  // 00039F21 mov ecx, esi
    c.ebx = c.ecx;  // 00039F23 mov ebx, ecx
    c.ecx = c.ecx >> 2u;  // 00039F25 shr ecx, 0x02
    x86_rep_stos(c, kernel::g_base, 4);  // 00039F28 rep stosd
    c.ecx = c.ebx;  // 00039F2A mov ecx, ebx
    c.ecx = c.ecx & 0x3u;  // 00039F2C and ecx, 0x03
    x86_rep_stos(c, kernel::g_base, 1);  // 00039F2F rep stosb
    c.edi = R32(c.edx + 0x8u);  // 00039F31 mov edi, [edx+0x08]
    c.eax = 0u;  // 00039F34 xor eax, eax
    c.ecx = c.esi;  // 00039F36 mov ecx, esi
    c.ecx = c.ecx >> 2u;  // 00039F38 shr ecx, 0x02
    x86_rep_stos(c, kernel::g_base, 4);  // 00039F3B rep stosd
    c.ecx = c.ebx;  // 00039F3D mov ecx, ebx
    c.ecx = c.ecx & 0x3u;  // 00039F3F and ecx, 0x03
    x86_rep_stos(c, kernel::g_base, 1);  // 00039F42 rep stosb
    c.edi = R32(c.edx + 0x10u);  // 00039F44 mov edi, [edx+0x10]
    c.eax = 0u;  // 00039F47 xor eax, eax
    c.ecx = c.esi;  // 00039F49 mov ecx, esi
    c.ecx = c.ecx >> 2u;  // 00039F4B shr ecx, 0x02
    x86_rep_stos(c, kernel::g_base, 4);  // 00039F4E rep stosd
    c.ecx = c.ebx;  // 00039F50 mov ecx, ebx
    c.ecx = c.ecx & 0x3u;  // 00039F52 and ecx, 0x03
    x86_rep_stos(c, kernel::g_base, 1);  // 00039F55 rep stosb
    c.edi = R32(c.edx + 0x4u);  // 00039F57 mov edi, [edx+0x04]
    c.eax = 0u;  // 00039F5A xor eax, eax
    c.ecx = c.esi;  // 00039F5C mov ecx, esi
    c.ecx = c.ecx >> 2u;  // 00039F5E shr ecx, 0x02
    x86_rep_stos(c, kernel::g_base, 4);  // 00039F61 rep stosd
    c.ecx = c.ebx;  // 00039F63 mov ecx, ebx
    c.ecx = c.ecx & 0x3u;  // 00039F65 and ecx, 0x03
    x86_rep_stos(c, kernel::g_base, 1);  // 00039F68 rep stosb
    c.edi = R32(c.edx + 0xCu);  // 00039F6A mov edi, [edx+0x0C]
    c.eax = 0u;  // 00039F6D xor eax, eax
    c.ecx = c.esi;  // 00039F6F mov ecx, esi
    c.ecx = c.ecx >> 2u;  // 00039F71 shr ecx, 0x02
    x86_rep_stos(c, kernel::g_base, 4);  // 00039F74 rep stosd
    c.ecx = c.ebx;  // 00039F76 mov ecx, ebx
    c.ecx = c.ecx & 0x3u;  // 00039F78 and ecx, 0x03
    x86_rep_stos(c, kernel::g_base, 1);  // 00039F7B rep stosb
    c.edi = R32(c.edx + 0x14u);  // 00039F7D mov edi, [edx+0x14]
    c.eax = 0u;  // 00039F80 xor eax, eax
    c.ecx = c.esi;  // 00039F82 mov ecx, esi
    c.ecx = c.ecx >> 2u;  // 00039F84 shr ecx, 0x02
    x86_rep_stos(c, kernel::g_base, 4);  // 00039F87 rep stosd
    c.ecx = c.esi;  // 00039F89 mov ecx, esi
    c.esi = uint32_t(R16(c.esp + 0x10u));  // 00039F8B movzx esi, word ptr [esp+0x10]
    c.ecx = c.ecx & 0x3u;  // 00039F90 and ecx, 0x03
    x86_rep_stos(c, kernel::g_base, 1);  // 00039F93 rep stosb
    c.edi = R32(c.edx + 0x18u);  // 00039F95 mov edi, [edx+0x18]
    c.ecx = c.esi;  // 00039F98 mov ecx, esi
    c.ebx = c.ecx;  // 00039F9A mov ebx, ecx
    c.ecx = c.ecx >> 2u;  // 00039F9C shr ecx, 0x02
    c.eax = 0u;  // 00039F9F xor eax, eax
    x86_rep_stos(c, kernel::g_base, 4);  // 00039FA1 rep stosd
    c.ecx = c.ebx;  // 00039FA3 mov ecx, ebx
    c.ecx = c.ecx & 0x3u;  // 00039FA5 and ecx, 0x03
    x86_rep_stos(c, kernel::g_base, 1);  // 00039FA8 rep stosb
    c.edi = R32(c.edx + 0x24u);  // 00039FAA mov edi, [edx+0x24]
    c.ecx = c.esi;  // 00039FAD mov ecx, esi
    c.ecx = c.ecx >> 2u;  // 00039FAF shr ecx, 0x02
    c.eax = 0u;  // 00039FB2 xor eax, eax
    x86_rep_stos(c, kernel::g_base, 4);  // 00039FB4 rep stosd
    c.ecx = c.esi;  // 00039FB6 mov ecx, esi
    c.esi = uint32_t(R16(c.esp + 0x14u));  // 00039FB8 movzx esi, word ptr [esp+0x14]
    c.ecx = c.ecx & 0x3u;  // 00039FBD and ecx, 0x03
    x86_rep_stos(c, kernel::g_base, 1);  // 00039FC0 rep stosb
    c.edi = R32(c.edx + 0x1Cu);  // 00039FC2 mov edi, [edx+0x1C]
    c.esi = c.esi << 1u;  // 00039FC5 shl esi, 0x01
    c.ecx = c.esi;  // 00039FC7 mov ecx, esi
    c.ebx = c.ecx;  // 00039FC9 mov ebx, ecx
    c.eax = 0u;  // 00039FCB xor eax, eax
    c.ecx = c.ecx >> 2u;  // 00039FCD shr ecx, 0x02
    x86_rep_stos(c, kernel::g_base, 4);  // 00039FD0 rep stosd
    c.ecx = c.ebx;  // 00039FD2 mov ecx, ebx
    c.ecx = c.ecx & 0x3u;  // 00039FD4 and ecx, 0x03
    x86_rep_stos(c, kernel::g_base, 1);  // 00039FD7 rep stosb
    c.edi = R32(c.edx + 0x20u);  // 00039FD9 mov edi, [edx+0x20]
    c.ecx = c.esi;  // 00039FDC mov ecx, esi
    c.edx = c.ecx;  // 00039FDE mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 00039FE0 shr ecx, 0x02
    c.eax = 0u;  // 00039FE3 xor eax, eax
    x86_rep_stos(c, kernel::g_base, 4);  // 00039FE5 rep stosd
    c.ecx = c.edx;  // 00039FE7 mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 00039FE9 and ecx, 0x03
    x86_rep_stos(c, kernel::g_base, 1);  // 00039FEC rep stosb
    c.edi = Pop(c);  // 00039FEE pop edi
    c.esi = Pop(c);  // 00039FEF pop esi
    c.ebx = Pop(c);  // 00039FF0 pop ebx
    return Ret(c, 0x8);  // 00039FF1 ret 0x08
}

// TT_PhantomMetrics (0003A240): (esi the zone, more on the stack) the origin and the advance taken from a glyph's phantom points
void TT_PhantomMetrics(X86Context& c) {
    Push(c, c.ebp);  // 0003A240 push ebp
    c.ebp = c.esp;  // 0003A241 mov ebp, esp
    c.eax = c.esi;  // 0003A243 mov eax, esi
    CallAt(c, 0x0003A30F, 0x0003A24A);  // 0003A245 call 0x0003A30F
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x28u)))));  // 0003A24A movsx eax, word ptr [esi+0x28]
    c.ecx = R32(c.esi + 0x20u);  // 0003A24E mov ecx, [esi+0x20]
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.eax * 2 - 0x2u)));  // 0003A251 mov ax, word ptr [ecx+eax*2-0x02]
    c.edx = R32(c.esi);  // 0003A256 mov edx, [esi]
    SetLow16(c.eax, (c.eax & 0xFFFF) + 1u);  // 0003A258 inc ax
    c.ecx = (c.eax & 0xFFFF);  // 0003A25A movzx ecx, ax
    c.eax = R32(c.ebp + 0x8u);  // 0003A25D mov eax, [ebp+0x08]
    c.eax = c.eax - R32(c.edx + c.ecx * 4);  // 0003A260 sub eax, [edx+ecx*4]
    c.edx = R32(c.ebp + 0xCu);  // 0003A263 mov edx, [ebp+0x0C]
    W32(c.ebx, c.eax);  // 0003A266 mov [ebx], eax
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x28u)))));  // 0003A268 movsx eax, word ptr [esi+0x28]
    c.ecx = R32(c.esi + 0x20u);  // 0003A26C mov ecx, [esi+0x20]
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.eax * 2 - 0x2u)));  // 0003A26F mov ax, word ptr [ecx+eax*2-0x02]
    c.ecx = R32(c.esi + 0x4u);  // 0003A274 mov ecx, [esi+0x04]
    SetLow16(c.eax, (c.eax & 0xFFFF) + 1u);  // 0003A277 inc ax
    c.eax = (c.eax & 0xFFFF);  // 0003A279 movzx eax, ax
    c.edx = c.edx - R32(c.ecx + c.eax * 4);  // 0003A27C sub edx, [ecx+eax*4]
    W32(c.ebx + 0x4u, c.edx);  // 0003A27F mov [ebx+0x04], edx
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x28u)))));  // 0003A282 movsx eax, word ptr [esi+0x28]
    c.ecx = R32(c.esi + 0x20u);  // 0003A286 mov ecx, [esi+0x20]
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.eax * 2 - 0x2u)));  // 0003A289 mov ax, word ptr [ecx+eax*2-0x02]
    c.ecx = R32(c.esi);  // 0003A28E mov ecx, [esi]
    SetLow16(c.eax, (c.eax & 0xFFFF) + 0x6u);  // 0003A290 add ax, 0x06
    c.eax = (c.eax & 0xFFFF);  // 0003A294 movzx eax, ax
    c.eax = R32(c.ecx + c.eax * 4);  // 0003A297 mov eax, [ecx+eax*4]
    W32(c.edi, c.eax);  // 0003A29A mov [edi], eax
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x28u)))));  // 0003A29C movsx ecx, word ptr [esi+0x28]
    c.edx = R32(c.esi + 0x20u);  // 0003A2A0 mov edx, [esi+0x20]
    SetLow16(c.ecx, uint32_t(R16(c.edx + c.ecx * 2 - 0x2u)));  // 0003A2A3 mov cx, word ptr [edx+ecx*2-0x02]
    c.edx = R32(c.esi);  // 0003A2A8 mov edx, [esi]
    SetLow16(c.ecx, (c.ecx & 0xFFFF) + 0x5u);  // 0003A2AA add cx, 0x05
    c.ecx = (c.ecx & 0xFFFF);  // 0003A2AE movzx ecx, cx
    c.eax = c.eax - R32(c.edx + c.ecx * 4);  // 0003A2B1 sub eax, [edx+ecx*4]
    W32(c.edi, c.eax);  // 0003A2B4 mov [edi], eax
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x28u)))));  // 0003A2B6 movsx eax, word ptr [esi+0x28]
    c.ecx = R32(c.esi + 0x20u);  // 0003A2BA mov ecx, [esi+0x20]
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.eax * 2 - 0x2u)));  // 0003A2BD mov ax, word ptr [ecx+eax*2-0x02]
    c.edx = R32(c.esi + 0x4u);  // 0003A2C2 mov edx, [esi+0x04]
    SetLow16(c.eax, (c.eax & 0xFFFF) + 0x6u);  // 0003A2C5 add ax, 0x06
    c.ecx = (c.eax & 0xFFFF);  // 0003A2C9 movzx ecx, ax
    c.eax = R32(c.ebp + 0xCu);  // 0003A2CC mov eax, [ebp+0x0C]
    c.eax = c.eax - R32(c.edx + c.ecx * 4);  // 0003A2CF sub eax, [edx+ecx*4]
    W32(c.edi + 0x4u, c.eax);  // 0003A2D2 mov [edi+0x04], eax
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x28u)))));  // 0003A2D5 movsx ecx, word ptr [esi+0x28]
    c.edx = R32(c.esi + 0x20u);  // 0003A2D9 mov edx, [esi+0x20]
    SetLow16(c.ecx, uint32_t(R16(c.edx + c.ecx * 2 - 0x2u)));  // 0003A2DC mov cx, word ptr [edx+ecx*2-0x02]
    c.edx = R32(c.esi + 0x4u);  // 0003A2E1 mov edx, [esi+0x04]
    SetLow16(c.ecx, (c.ecx & 0xFFFF) + 0x5u);  // 0003A2E4 add cx, 0x05
    c.ecx = (c.ecx & 0xFFFF);  // 0003A2E8 movzx ecx, cx
    c.eax = c.eax - R32(c.edx + c.ecx * 4);  // 0003A2EB sub eax, [edx+ecx*4]
    W32(c.edi + 0x4u, c.eax);  // 0003A2EE mov [edi+0x04], eax
    c.ecx = R32(c.ebx);  // 0003A2F1 mov ecx, [ebx]
    c.eax = R32(c.ebp + 0x10u);  // 0003A2F3 mov eax, [ebp+0x10]
    W32(c.eax, c.ecx);  // 0003A2F6 mov [eax], ecx
    c.ecx = R32(c.ebx + 0x4u);  // 0003A2F8 mov ecx, [ebx+0x04]
    W32(c.eax + 0x4u, c.ecx);  // 0003A2FB mov [eax+0x04], ecx
    c.ecx = R32(c.edi);  // 0003A2FE mov ecx, [edi]
    c.eax = R32(c.ebp + 0x14u);  // 0003A300 mov eax, [ebp+0x14]
    W32(c.eax, c.ecx);  // 0003A303 mov [eax], ecx
    c.ecx = R32(c.edi + 0x4u);  // 0003A305 mov ecx, [edi+0x04]
    W32(c.eax + 0x4u, c.ecx);  // 0003A308 mov [eax+0x04], ecx
    c.ebp = Pop(c);  // 0003A30B pop ebp
    return Ret(c, 0x10);  // 0003A30C ret 0x10
}

// TT_RoundPpem (0003A4C0): (ecx the record, esi and the stack where the two go) the record's scales (+0x138, +0x13C) rounded from 16.16 to whole pixels a unit
void TT_RoundPpem(X86Context& c) {
    c.edx = R32(c.ecx + 0x138u);  // 0003A4C0 mov edx, [ecx+0x138]
    c.eax = 0x8000u;  // 0003A4C6 mov eax, 0x8000
    c.edx = c.edx + c.eax;  // 0003A4CB add edx, eax
    c.edx = uint32_t(int32_t(c.edx) >> 16u);  // 0003A4CD sar edx, 0x10
    W16(c.esi, uint16_t((c.edx & 0xFFFF)));  // 0003A4D0 mov word ptr [esi], dx
    c.ecx = R32(c.ecx + 0x13Cu);  // 0003A4D3 mov ecx, [ecx+0x13C]
    c.ecx = c.ecx + c.eax;  // 0003A4D9 add ecx, eax
    c.eax = R32(c.esp + 0x4u);  // 0003A4DB mov eax, [esp+0x04]
    c.ecx = uint32_t(int32_t(c.ecx) >> 16u);  // 0003A4DF sar ecx, 0x10
    W16(c.eax, uint16_t((c.ecx & 0xFFFF)));  // 0003A4E2 mov word ptr [eax], cx
    return Ret(c, 0x4);  // 0003A4E5 ret 0x04
}

// TT_ShiftZone (0003A550): (edx the matrix, ecx the zone, three flags on the stack) the matrix's offset, rounded to whole pixels when the flags ask for it, added to every point of the zone and its phantom points
void TT_ShiftZone(X86Context& c) {
    c.eax = R32(c.edx + 0x8u);  // 0003A550 mov eax, [edx+0x08]
    c.edx = R32(c.edx + 0x14u);  // 0003A553 mov edx, [edx+0x14]
    Push(c, c.esi);  // 0003A556 push esi
    c.esi = 0x200u;  // 0003A557 mov esi, 0x200
    c.eax = c.eax + c.esi;  // 0003A55C add eax, esi
    c.edx = c.edx + c.esi;  // 0003A55E add edx, esi
    Push(c, c.edi);  // 0003A560 push edi
    c.edi = 0u;  // 0003A561 xor edi, edi
    c.eax = uint32_t(int32_t(c.eax) >> 10u);  // 0003A563 sar eax, 0x0A
    c.edx = uint32_t(int32_t(c.edx) >> 10u);  // 0003A566 sar edx, 0x0A
    if (R32(c.esp + 0x14u) != c.edi) {  // 0003A56D jz 0x0003A574
        c.eax = c.eax + c.eax * 2;  // 0003A56F lea eax, [eax+eax*2]
        c.eax = c.eax << 1u;  // 0003A572 shl eax, 0x01
    }
    if (R32(c.esp + 0xCu) == c.edi) goto loc_0003A594;  // 0003A578 jz 0x0003A594
    if (R32(c.esp + 0x10u) != c.edi) goto loc_0003A594;  // 0003A57E jnz 0x0003A594
    if (R32(c.esp + 0x14u) != c.edi) {  // 0003A584 jz 0x0003A58E
        c.eax = c.eax + 0x2u;  // 0003A586 add eax, 0x02
        c.eax = c.eax & 0xFFFFFFFCu;  // 0003A589 and eax, 0xFFFFFFFC
        goto loc_0003A594;  // 0003A58C jmp 0x0003A594
    }
    c.eax = c.eax + 0x20u;  // 0003A58E add eax, 0x20
    c.eax = c.eax & 0xFFFFFFC0u;  // 0003A591 and eax, 0xFFFFFFC0
loc_0003A594:
    if (c.eax == c.edi) {  // 0003A596 jnz 0x0003A59C
        if (c.edx == c.edi) goto loc_0003A5D7;  // 0003A59A jz 0x0003A5D7
    }
    c.esi = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x28u)))));  // 0003A59C movsx esi, word ptr [ecx+0x28]
    Push(c, c.ebx);  // 0003A5A0 push ebx
    c.ebx = R32(c.ecx + 0x20u);  // 0003A5A1 mov ebx, [ecx+0x20]
    SetLow16(c.esi, uint32_t(R16(c.ebx + c.esi * 2 - 0x2u)));  // 0003A5A4 mov si, word ptr [ebx+esi*2-0x02]
    SetLow16(c.esi, (c.esi & 0xFFFF) + 0x9u);  // 0003A5A9 add si, 0x09
    if ((c.esi & 0xFFFF) == 0) goto loc_0003A5D6;  // 0003A5AD jz 0x0003A5D6
loc_0003A5AF:
    c.esi = R32(c.ecx);  // 0003A5AF mov esi, [ecx]
    c.esi = c.esi + c.edi * 4;  // 0003A5B1 lea esi, [esi+edi*4]
    W32(c.esi, R32(c.esi) + c.eax);  // 0003A5B4 add [esi], eax
    c.esi = R32(c.ecx + 0x4u);  // 0003A5B6 mov esi, [ecx+0x04]
    c.esi = c.esi + c.edi * 4;  // 0003A5B9 lea esi, [esi+edi*4]
    W32(c.esi, R32(c.esi) + c.edx);  // 0003A5BC add [esi], edx
    c.esi = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x28u)))));  // 0003A5BE movsx esi, word ptr [ecx+0x28]
    c.ebx = R32(c.ecx + 0x20u);  // 0003A5C2 mov ebx, [ecx+0x20]
    SetLow16(c.esi, uint32_t(R16(c.ebx + c.esi * 2 - 0x2u)));  // 0003A5C5 mov si, word ptr [ebx+esi*2-0x02]
    SetLow16(c.esi, (c.esi & 0xFFFF) + 0x9u);  // 0003A5CA add si, 0x09
    c.esi = (c.esi & 0xFFFF);  // 0003A5CE movzx esi, si
    c.edi = c.edi + 1u;  // 0003A5D1 inc edi
    if (int32_t(c.edi) < int32_t(c.esi)) goto loc_0003A5AF;  // 0003A5D4 jl 0x0003A5AF
loc_0003A5D6:
    c.ebx = Pop(c);  // 0003A5D6 pop ebx
loc_0003A5D7:
    c.edi = Pop(c);  // 0003A5D7 pop edi
    c.esi = Pop(c);  // 0003A5D8 pop esi
    return Ret(c, 0xC);  // 0003A5D9 ret 0x0C
}

// TT_InterpolatePoint (0003A9D0): (esi the zone, eax, ecx, edx and two words on the stack) a point's new place between two others, by how it lay between them before; the middle when the two were the same
void TT_InterpolatePoint(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0003A9D0 push ebp
    c.ebp = c.esp;  // 0003A9D1 mov ebp, esp
    if (c.eax == R32(c.ebp + 0xCu)) goto loc_0003AA33;  // 0003A9D6 jz 0x0003AA33
    Push(c, c.ebx);  // 0003A9D8 push ebx
    Push(c, c.edi);  // 0003A9D9 push edi
    c.edi = R32(c.esi + 0x8u);  // 0003A9DA mov edi, [esi+0x08]
    c.ecx = c.ecx << 2u;  // 0003A9DD shl ecx, 0x02
    c.ebx = R32(c.edi + c.ecx * 1);  // 0003A9E0 mov ebx, [edi+ecx*1]
    c.edx = c.edx << 2u;  // 0003A9E3 shl edx, 0x02
    if (int32_t(c.ebx) < int32_t(R32(c.edx + c.edi * 1))) {  // 0003A9E9 jnl 0x0003A9F8
        c.ebx = R32(c.edi + c.ecx * 1);  // 0003A9EB mov ebx, [edi+ecx*1]
        c.ecx = R32(c.edi + c.edx * 1);  // 0003A9EE mov ecx, [edi+edx*1]
        c.edi = c.eax;  // 0003A9F1 mov edi, eax
        c.eax = R32(c.ebp + 0xCu);  // 0003A9F3 mov eax, [ebp+0x0C]
        goto loc_0003AA01;  // 0003A9F6 jmp 0x0003AA01
    }
    c.ebx = R32(c.edi + c.edx * 1);  // 0003A9F8 mov ebx, [edi+edx*1]
    c.ecx = R32(c.edi + c.ecx * 1);  // 0003A9FB mov ecx, [edi+ecx*1]
    c.edi = R32(c.ebp + 0xCu);  // 0003A9FE mov edi, [ebp+0x0C]
loc_0003AA01:
    ua = c.ebx; ub = c.ecx;
    c.edx = R32(c.ebp + 0x8u);  // 0003AA03 mov edx, [ebp+0x08]
    W32(c.ebp + 0xCu, c.eax);  // 0003AA06 mov [ebp+0x0C], eax
    c.eax = R32(c.esi + 0x8u);  // 0003AA09 mov eax, [esi+0x08]
    c.edx = R32(c.eax + c.edx * 4);  // 0003AA0C mov edx, [eax+edx*4]
    if (ua != ub) {  // 0003AA0F jz 0x0003AA27
        c.eax = c.ecx;  // 0003AA11 mov eax, ecx
        c.eax = c.eax - c.edx;  // 0003AA13 sub eax, edx
        c.edx = c.edx - c.ebx;  // 0003AA15 sub edx, ebx
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.edi));  // 0003AA17 imul eax, edi
        c.edx = uint32_t(uint32_t(c.edx) * uint32_t(R32(c.ebp + 0xCu)));  // 0003AA1A imul edx, [ebp+0x0C]
        c.eax = c.eax + c.edx;  // 0003AA1E add eax, edx
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0003AA20 cdq
        c.ecx = c.ecx - c.ebx;  // 0003AA21 sub ecx, ebx
        { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x3AA23, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x3AA23, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x3AA23, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0003AA23 idiv ecx
        goto loc_0003AA31;  // 0003AA25 jmp 0x0003AA31
    }
    c.eax = R32(c.ebp + 0xCu);  // 0003AA27 mov eax, [ebp+0x0C]
    c.eax = c.eax + c.edi;  // 0003AA2A add eax, edi
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0003AA2C cdq
    c.eax = c.eax - c.edx;  // 0003AA2D sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 0003AA2F sar eax, 0x01
loc_0003AA31:
    c.edi = Pop(c);  // 0003AA31 pop edi
    c.ebx = Pop(c);  // 0003AA32 pop ebx
loc_0003AA33:
    c.ebp = Pop(c);  // 0003AA33 pop ebp
    return Ret(c, 0x8);  // 0003AA34 ret 0x08
}

// TT_CheckEdgePair (0003AC60): (esi the zone, eax and the stack two points and the default) whether two neighbouring points of one contour turn the same way at both ends, and what to use for the pair then
void TT_CheckEdgePair(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0003AC60 push ebp
    c.ebp = c.esp;  // 0003AC61 mov ebp, esp
    c.esp = c.esp - 0x14u;  // 0003AC63 sub esp, 0x14
    Push(c, c.ebx);  // 0003AC66 push ebx
    c.ebx = c.eax;  // 0003AC67 mov ebx, eax
    Push(c, c.edi);  // 0003AC69 push edi
    Push(c, c.ebx);  // 0003AC6A push ebx
    c.eax = c.esi;  // 0003AC6B mov eax, esi
    CallAt(c, 0x0003AC33, 0x0003AC72);  // 0003AC6D call 0x0003AC33
    c.edi = c.eax;  // 0003AC72 mov edi, eax
    ua = c.edi;
    W32(c.ebp - 0x14u, c.edi);  // 0003AC76 mov [ebp-0x14], edi
    if (int32_t(ua) < 0) goto loc_0003ADFC;  // 0003AC79 jl 0x0003ADFC
    Push(c, R32(c.ebp + 0x8u));  // 0003AC7F push [ebp+0x08]
    c.eax = c.esi;  // 0003AC82 mov eax, esi
    CallAt(c, 0x0003AC33, 0x0003AC89);  // 0003AC84 call 0x0003AC33
    if (int32_t(c.eax) < 0) goto loc_0003ADFC;  // 0003AC8B jl 0x0003ADFC
    if (c.edi == c.eax) {  // 0003AC93 jnz 0x0003ACC9
        c.edx = R32(c.esi + 0x20u);  // 0003AC95 mov edx, [esi+0x20]
        c.ecx = R32(c.esi + 0x1Cu);  // 0003AC98 mov ecx, [esi+0x1C]
        c.eax = c.edi + c.edi * 1;  // 0003AC9B lea eax, [edi+edi*1]
        c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + c.eax * 1)))));  // 0003AC9E movsx edx, word ptr [edx+eax*1]
        ua = c.ebx; ub = c.edx;
        c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 1)))));  // 0003ACA4 movsx ecx, word ptr [ecx+eax*1]
        W32(c.ebp - 0x4u, c.ecx);  // 0003ACA8 mov [ebp-0x04], ecx
        W32(c.ebp - 0xCu, c.edx);  // 0003ACAB mov [ebp-0x0C], edx
        c.eax = c.ecx;  // 0003ACAE mov eax, ecx
        if (ua != ub) {  // 0003ACB0 jz 0x0003ACB5
            c.eax = c.ebx + 0x1u;  // 0003ACB2 lea eax, [ebx+0x01]
        }
        ua = c.ebx; ub = c.ecx;
        c.ecx = c.edx;  // 0003ACB7 mov ecx, edx
        if (ua != ub) {  // 0003ACB9 jz 0x0003ACBE
            c.ecx = c.ebx - 0x1u;  // 0003ACBB lea ecx, [ebx-0x01]
        }
        c.edi = R32(c.ebp + 0x8u);  // 0003ACBE mov edi, [ebp+0x08]
        if (c.edi == c.eax) goto loc_0003ACD1;  // 0003ACC3 jz 0x0003ACD1
        if (c.edi == c.ecx) goto loc_0003ACD1;  // 0003ACC7 jz 0x0003ACD1
    }
    c.eax = R32(c.ebp + 0xCu);  // 0003ACC9 mov eax, [ebp+0x0C]
    goto loc_0003ADFE;  // 0003ACCC jmp 0x0003ADFE
loc_0003ACD1:
    ua = c.edi; ub = c.edx;
    c.edx = R32(c.ebp - 0x4u);  // 0003ACD3 mov edx, [ebp-0x04]
    if (ua != ub) {  // 0003ACD6 jz 0x0003ACDB
        c.edx = c.edi + 0x1u;  // 0003ACD8 lea edx, [edi+0x01]
    }
    ua = c.edi; ub = R32(c.ebp - 0x4u);
    W32(c.ebp - 0x8u, c.edx);  // 0003ACDE mov [ebp-0x08], edx
    if (ua == ub) {  // 0003ACE1 jnz 0x0003ACEB
        c.edx = R32(c.ebp - 0xCu);  // 0003ACE3 mov edx, [ebp-0x0C]
        W32(c.ebp - 0x4u, c.edx);  // 0003ACE6 mov [ebp-0x04], edx
        goto loc_0003ACEF;  // 0003ACE9 jmp 0x0003ACEF
    }
    c.edi = c.edi - 1u;  // 0003ACEB dec edi
    W32(c.ebp - 0x4u, c.edi);  // 0003ACEC mov [ebp-0x04], edi
loc_0003ACEF:
    c.edx = R32(c.esi + 0x10u);  // 0003ACEF mov edx, [esi+0x10]
    c.eax = c.eax << 2u;  // 0003ACF2 shl eax, 0x02
    W32(c.ebp + 0xCu, c.eax);  // 0003ACF5 mov [ebp+0x0C], eax
    c.eax = R32(c.esi + 0x14u);  // 0003ACF8 mov eax, [esi+0x14]
    c.edi = c.ecx;  // 0003ACFB mov edi, ecx
    c.edi = c.edi << 2u;  // 0003ACFD shl edi, 0x02
    c.ecx = c.ebx;  // 0003AD00 mov ecx, ebx
    W32(c.ebp - 0xCu, c.edi);  // 0003AD02 mov [ebp-0x0C], edi
    c.ecx = c.ecx << 2u;  // 0003AD05 shl ecx, 0x02
    c.ebx = R32(c.ecx + c.edx * 1);  // 0003AD08 mov ebx, [ecx+edx*1]
    c.eax = R32(c.eax + c.ecx * 1);  // 0003AD0B mov eax, [eax+ecx*1]
    W32(c.ebp - 0x10u, c.ebx);  // 0003AD0E mov [ebp-0x10], ebx
    c.ebx = c.ebx - R32(c.edx + c.edi * 1);  // 0003AD11 sub ebx, [edx+edi*1]
    c.edx = R32(c.esi + 0x14u);  // 0003AD14 mov edx, [esi+0x14]
    c.edi = R32(c.ebp + 0xCu);  // 0003AD17 mov edi, [ebp+0x0C]
    c.edi = R32(c.edx + c.edi * 1);  // 0003AD1A mov edi, [edx+edi*1]
    c.edi = c.edi - c.eax;  // 0003AD1D sub edi, eax
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(c.edi));  // 0003AD1F imul ebx, edi
    c.edi = R32(c.ebp - 0xCu);  // 0003AD22 mov edi, [ebp-0x0C]
    c.eax = c.eax - R32(c.edx + c.edi * 1);  // 0003AD25 sub eax, [edx+edi*1]
    c.edi = R32(c.ebp + 0xCu);  // 0003AD28 mov edi, [ebp+0x0C]
    c.edx = R32(c.esi + 0x10u);  // 0003AD2B mov edx, [esi+0x10]
    c.edx = R32(c.edi + c.edx * 1);  // 0003AD2E mov edx, [edi+edx*1]
    c.edx = c.edx - R32(c.ebp - 0x10u);  // 0003AD31 sub edx, [ebp-0x10]
    c.edi = R32(c.esi + 0x14u);  // 0003AD34 mov edi, [esi+0x14]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.edx));  // 0003AD37 imul eax, edx
    c.edx = 0u;  // 0003AD3A xor edx, edx
    SetLow8(c.edx, (int32_t(c.ebx) < int32_t(c.eax)) ? 1u : 0u);  // 0003AD3E setl dl
    c.eax = R32(c.esi + 0x10u);  // 0003AD41 mov eax, [esi+0x10]
    c.ebx = R32(c.ebp - 0x8u);  // 0003AD44 mov ebx, [ebp-0x08]
    c.ebx = c.ebx << 2u;  // 0003AD47 shl ebx, 0x02
    W32(c.ebp - 0xCu, c.edx);  // 0003AD4A mov [ebp-0x0C], edx
    c.edx = R32(c.ebp - 0x4u);  // 0003AD4D mov edx, [ebp-0x04]
    c.edx = c.edx << 2u;  // 0003AD50 shl edx, 0x02
    W32(c.ebp + 0xCu, c.edx);  // 0003AD53 mov [ebp+0x0C], edx
    c.edx = R32(c.ebp + 0x8u);  // 0003AD56 mov edx, [ebp+0x08]
    c.edx = c.edx << 2u;  // 0003AD59 shl edx, 0x02
    c.eax = R32(c.edx + c.eax * 1);  // 0003AD5C mov eax, [edx+eax*1]
    W32(c.ebp - 0x4u, c.edx);  // 0003AD5F mov [ebp-0x04], edx
    c.edx = R32(c.edi + c.edx * 1);  // 0003AD62 mov edx, [edi+edx*1]
    W32(c.ebp - 0x10u, c.edx);  // 0003AD65 mov [ebp-0x10], edx
    W32(c.ebp + 0x8u, c.ebx);  // 0003AD68 mov [ebp+0x08], ebx
    c.ebx = c.edx;  // 0003AD6B mov ebx, edx
    c.edx = R32(c.ebp + 0xCu);  // 0003AD6D mov edx, [ebp+0x0C]
    c.ebx = c.ebx - R32(c.edi + c.edx * 1);  // 0003AD70 sub ebx, [edi+edx*1]
    c.edx = R32(c.esi + 0x10u);  // 0003AD73 mov edx, [esi+0x10]
    c.edi = R32(c.ebp + 0x8u);  // 0003AD76 mov edi, [ebp+0x08]
    c.edi = R32(c.edi + c.edx * 1);  // 0003AD79 mov edi, [edi+edx*1]
    c.edi = c.edi - c.eax;  // 0003AD7C sub edi, eax
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(c.edi));  // 0003AD7E imul ebx, edi
    c.edi = R32(c.ebp + 0xCu);  // 0003AD81 mov edi, [ebp+0x0C]
    c.eax = c.eax - R32(c.edi + c.edx * 1);  // 0003AD84 sub eax, [edi+edx*1]
    c.edx = R32(c.esi + 0x14u);  // 0003AD87 mov edx, [esi+0x14]
    c.edi = R32(c.ebp + 0x8u);  // 0003AD8A mov edi, [ebp+0x08]
    c.edx = R32(c.edi + c.edx * 1);  // 0003AD8D mov edx, [edi+edx*1]
    c.edx = c.edx - R32(c.ebp - 0x10u);  // 0003AD90 sub edx, [ebp-0x10]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.edx));  // 0003AD93 imul eax, edx
    c.edx = 0u;  // 0003AD96 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 0003AD9A setl dl
    if (R32(c.ebp - 0xCu) != c.edx) goto loc_0003ADFC;  // 0003ADA0 jnz 0x0003ADFC
    c.eax = R32(c.esi + 0x10u);  // 0003ADA2 mov eax, [esi+0x10]
    c.edx = R32(c.ebp - 0x4u);  // 0003ADA5 mov edx, [ebp-0x04]
    c.edi = R32(c.eax + c.edx * 1);  // 0003ADA8 mov edi, [eax+edx*1]
    ua = c.edi; ub = R32(c.eax + c.ecx * 1);
    c.edi = c.edi - R32(c.eax + c.ecx * 1);  // 0003ADAB sub edi, [eax+ecx*1]
    if (int32_t(ua - ub) < 0) {  // 0003ADAE jns 0x0003ADB8
        c.edi = R32(c.eax + c.ecx * 1);  // 0003ADB0 mov edi, [eax+ecx*1]
        c.edi = c.edi - R32(c.eax + c.edx * 1);  // 0003ADB3 sub edi, [eax+edx*1]
        goto loc_0003ADBE;  // 0003ADB6 jmp 0x0003ADBE
    }
    c.edi = R32(c.eax + c.edx * 1);  // 0003ADB8 mov edi, [eax+edx*1]
    c.edi = c.edi - R32(c.eax + c.ecx * 1);  // 0003ADBB sub edi, [eax+ecx*1]
loc_0003ADBE:
    c.eax = R32(c.esi + 0x14u);  // 0003ADBE mov eax, [esi+0x14]
    c.ebx = R32(c.eax + c.edx * 1);  // 0003ADC1 mov ebx, [eax+edx*1]
    ua = c.ebx; ub = R32(c.eax + c.ecx * 1);
    c.ebx = c.ebx - R32(c.eax + c.ecx * 1);  // 0003ADC4 sub ebx, [eax+ecx*1]
    c.ebx = c.eax;  // 0003ADC7 mov ebx, eax
    if (int32_t(ua - ub) < 0) {  // 0003ADC9 jns 0x0003ADD3
        c.eax = R32(c.ebx + c.ecx * 1);  // 0003ADCB mov eax, [ebx+ecx*1]
        c.eax = c.eax - R32(c.ebx + c.edx * 1);  // 0003ADCE sub eax, [ebx+edx*1]
        goto loc_0003ADD9;  // 0003ADD1 jmp 0x0003ADD9
    }
    c.eax = R32(c.ebx + c.edx * 1);  // 0003ADD3 mov eax, [ebx+edx*1]
    c.eax = c.eax - R32(c.ebx + c.ecx * 1);  // 0003ADD6 sub eax, [ebx+ecx*1]
loc_0003ADD9:
    c.ecx = c.edi + c.edi * 1;  // 0003ADD9 lea ecx, [edi+edi*1]
    if (int32_t(c.ecx) < int32_t(c.eax)) goto loc_0003ADFC;  // 0003ADDE jl 0x0003ADFC
    c.ecx = R32(c.ebp - 0x14u);  // 0003ADE0 mov ecx, [ebp-0x14]
    c.eax = R32(c.esi + 0x2Cu);  // 0003ADE3 mov eax, [esi+0x2C]
    c.eax = uint32_t(R8(c.ecx + c.eax * 1));  // 0003ADE6 movzx eax, byte ptr [ecx+eax*1]
    c.eax = ~c.eax;  // 0003ADEA not eax
    c.eax = c.eax & 0x1u;  // 0003ADEC and eax, 0x01
    c.ecx = 0u;  // 0003ADEF xor ecx, ecx
    SetLow8(c.ecx, (c.eax != R32(c.ebp - 0xCu)) ? 1u : 0u);  // 0003ADF4 setnz cl
    c.ecx = c.ecx + 1u;  // 0003ADF7 inc ecx
    c.eax = c.ecx;  // 0003ADF8 mov eax, ecx
    goto loc_0003ADFE;  // 0003ADFA jmp 0x0003ADFE
loc_0003ADFC:
    c.eax = 0u;  // 0003ADFC xor eax, eax
loc_0003ADFE:
    c.edi = Pop(c);  // 0003ADFE pop edi
    c.ebx = Pop(c);  // 0003ADFF pop ebx
    c.esp = c.ebp; c.ebp = Pop(c);  // 0003AE00 leave
    return Ret(c, 0x8);  // 0003AE01 ret 0x08
}

// TT_RunCode (0003B6E0): (the interpreter, the code and its end) the hinting program's loop: the hook [+0x28] called before each instruction, then the instruction's function from the table at 0x8DC930, until the end or the hook is gone
void TT_RunCode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0003B6E0 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 0003B6E1 mov ebx, [esp+0x10]
    Push(c, c.esi);  // 0003B6E5 push esi
    c.esi = R32(c.esp + 0xCu);  // 0003B6E6 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 0003B6EA push edi
    c.edi = R32(c.esp + 0x14u);  // 0003B6EB mov edi, [esp+0x14]
    W32(c.esi + 0x70u, c.ebx);  // 0003B6EF mov [esi+0x70], ebx
    W32(c.esi + 0x74u, c.edi);  // 0003B6F2 mov [esi+0x74], edi
    goto loc_0003B722;  // 0003B6F5 jmp 0x0003B722
loc_0003B6F7:
    c.eax = R32(c.esi + 0x28u);  // 0003B6F7 mov eax, [esi+0x28]
    if (c.eax == 0) goto loc_0003B726;  // 0003B6FC jz 0x0003B726
    W32(c.esi + 0x1Cu, c.edi);  // 0003B6FE mov [esi+0x1C], edi
    SetLow8(c.ecx, uint32_t(R8(c.edi)));  // 0003B701 mov cl, byte ptr [edi]
    Push(c, c.ebx);  // 0003B703 push ebx
    Push(c, c.esi);  // 0003B704 push esi
    W8(c.esi + 0x40u, uint8_t((c.ecx & 0xFF)));  // 0003B705 mov byte ptr [esi+0x40], cl
    CallAt(c, c.eax, 0x0003B70A);  // 0003B708 call eax
    ua = R32(c.esi + 0x28u); ub = 0x0u;
    c.ecx = Pop(c);  // 0003B70E pop ecx
    c.ecx = Pop(c);  // 0003B70F pop ecx
    if (ua == ub) goto loc_0003B726;  // 0003B710 jz 0x0003B726
    c.eax = uint32_t(R8(c.edi));  // 0003B712 movzx eax, byte ptr [edi]
    Push(c, c.eax);  // 0003B715 push eax
    c.edi = c.edi + 1u;  // 0003B716 inc edi
    Push(c, c.edi);  // 0003B717 push edi
    Push(c, c.esi);  // 0003B718 push esi
    CallAt(c, R32(c.eax * 4 + 0x8DC930u), 0x0003B720);  // 0003B719 call [eax*4+0x8DC930]
    c.edi = c.eax;  // 0003B720 mov edi, eax
loc_0003B722:
    if (c.edi < c.ebx) goto loc_0003B6F7;  // 0003B724 jb 0x0003B6F7
loc_0003B726:
    c.edi = Pop(c);  // 0003B726 pop edi
    c.esi = Pop(c);  // 0003B727 pop esi
    c.ebx = Pop(c);  // 0003B728 pop ebx
    return Ret(c, 0xC);  // 0003B729 ret 0x0C
}

// FT_RasterLineTo (00041A80): (esi the rasteriser, edx and the stack the next point, edi more) a line of the outline: by how its end lies to the last points an upward (0x41B64) or a downward (0x41B9B) profile gone on with
void FT_RasterLineTo(X86Context& c) {
    bool f_41AA5 = false, f_41ACA = false, f_41AE3 = false, f_41AE7 = false;
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi + 0x8u);  // 00041A80 mov eax, [esi+0x08]
    ua = R32(c.esp + 0x4u); ub = c.eax;
    f_41AA5 = int32_t(R32(c.esp + 0x4u)) <= int32_t(c.eax);  // 00041A83 cmp [esp+0x04], eax (the flags 00041AA5 uses)
    c.ecx = R32(c.esi);  // 00041A87 mov ecx, [esi]
    if (int32_t(ua) >= int32_t(ub)) goto loc_00041AA5;  // 00041A89 jnl 0x00041AA5
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_00041AE9;  // 00041A8D jl 0x00041AE9
    if (int32_t(c.eax) <= int32_t(c.ecx)) goto loc_00041A9B;  // 00041A8F jle 0x00041A9B
loc_00041A91:
    Push(c, c.edi);  // 00041A91 push edi
    c.eax = c.esi;  // 00041A92 mov eax, esi
    CallAt(c, 0x00041B64, 0x00041A99);  // 00041A94 call 0x00041B64
    goto loc_00041AAD;  // 00041A99 jmp 0x00041AAD
loc_00041A9B:
    c.eax = R32(c.esi + 0xCu);  // 00041A9B mov eax, [esi+0x0C]
    if (int32_t(c.eax) >= int32_t(R32(c.esi + 0x4u))) goto loc_00041AF1;  // 00041AA1 jnl 0x00041AF1
    goto loc_00041AE9;  // 00041AA3 jmp 0x00041AE9
loc_00041AA5:
    if (f_41AA5) goto loc_00041AC1;  // 00041AA5 jle 0x00041AC1
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_00041A91;  // 00041AA9 jl 0x00041A91
    if (int32_t(c.eax) <= int32_t(c.ecx)) goto loc_00041AB7;  // 00041AAB jle 0x00041AB7
loc_00041AAD:
    Push(c, c.edi);  // 00041AAD push edi
    c.eax = c.esi;  // 00041AAE mov eax, esi
    CallAt(c, 0x00041B9B, 0x00041AB5);  // 00041AB0 call 0x00041B9B
    goto loc_00041AF1;  // 00041AB5 jmp 0x00041AF1
loc_00041AB7:
    c.eax = R32(c.esi + 0xCu);  // 00041AB7 mov eax, [esi+0x0C]
    if (int32_t(c.eax) <= int32_t(R32(c.esi + 0x4u))) goto loc_00041AF1;  // 00041ABD jle 0x00041AF1
    goto loc_00041AAD;  // 00041ABF jmp 0x00041AAD
loc_00041AC1:
    f_41ACA = int32_t(c.eax) <= int32_t(c.ecx);  // 00041AC1 cmp eax, ecx (the flags 00041ACA uses)
    if (int32_t(c.eax) < int32_t(c.ecx)) {  // 00041AC3 jnl 0x00041ACA
        f_41AE7 = int32_t(c.edx) <= int32_t(R32(c.esi + 0xCu));  // 00041AC5 cmp edx, [esi+0x0C] (the flags 00041AE7 uses)
        goto loc_00041AE7;  // 00041AC8 jmp 0x00041AE7
    }
    if (!(f_41ACA)) {  // 00041ACA jle 0x00041AD3
        if (int32_t(c.edx) >= int32_t(R32(c.esi + 0xCu))) goto loc_00041AF1;  // 00041ACF jnl 0x00041AF1
        goto loc_00041AAD;  // 00041AD1 jmp 0x00041AAD
    }
    c.eax = R32(c.esi + 0xCu);  // 00041AD3 mov eax, [esi+0x0C]
    c.ecx = R32(c.esi + 0x4u);  // 00041AD6 mov ecx, [esi+0x04]
    f_41AE3 = int32_t(c.eax) >= int32_t(c.ecx);  // 00041AD9 cmp eax, ecx (the flags 00041AE3 uses)
    if (int32_t(c.eax) > int32_t(c.ecx)) {  // 00041ADB jle 0x00041AE3
        if (int32_t(c.edx) < int32_t(c.eax)) goto loc_00041AAD;  // 00041ADF jl 0x00041AAD
        f_41AE3 = int32_t(c.eax) >= int32_t(c.ecx);  // 00041AE1 cmp eax, ecx (the flags 00041AE3 uses)
    }
    if (f_41AE3) goto loc_00041AF1;  // 00041AE3 jnl 0x00041AF1
    f_41AE7 = int32_t(c.edx) <= int32_t(c.eax);  // 00041AE5 cmp edx, eax (the flags 00041AE7 uses)
loc_00041AE7:
    if (f_41AE7) goto loc_00041AF1;  // 00041AE7 jle 0x00041AF1
loc_00041AE9:
    c.eax = c.esi;  // 00041AE9 mov eax, esi
    Push(c, c.edi);  // 00041AEB push edi
    CallAt(c, 0x00041B64, 0x00041AF1);  // 00041AEC call 0x00041B64
loc_00041AF1:
    return Ret(c, 0x4);  // 00041AF1 ret 0x04
}

}  // namespace
}  // namespace decomp

namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// TT_CharMap0Lookup (000301B0): (the character map, the character's code) a format 0 table's glyph index: 0 from code 256 on
static void TT_CharMap0Lookup(X86Context& c) {
    if (uint32_t(R16(c.esp + 0x8u)) < 0x100u) {  // 000301B7 jnb 0x000301C9
        c.eax = uint32_t(R16(c.esp + 0x8u));  // 000301B9 movzx eax, word ptr [esp+0x08]
        c.ecx = R32(c.esp + 0x4u);  // 000301BE mov ecx, [esp+0x04]
        SetLow16(c.eax, uint32_t(R8(c.eax + c.ecx * 1)));  // 000301C2 movzx ax, byte ptr [eax+ecx*1]
        goto loc_000301CC;  // 000301C7 jmp 0x000301CC
    }
    SetLow16(c.eax, 0u);  // 000301C9 xor ax, ax
loc_000301CC:
    return Ret(c, 0xC);  // 000301CC ret 0x0C
}
}  // namespace decomp::exact
DECOMP_FUNC(000301B0) { decomp::exact::TT_CharMap0Lookup(ctx); }
DECOMP_FUNC(000304F0) { decomp::TT_LoadCharMap(ctx); }
DECOMP_FUNC(00031190) { decomp::TT_LoadCompositeGlyph(ctx); }
DECOMP_FUNC(000313A0) { decomp::TT_LoadGlyphMetrics(ctx); }
DECOMP_FUNC(00032580) { decomp::TT_PickOffsets(ctx); }
DECOMP_FUNC(00032750) { decomp::TT_RunForward(ctx); }
DECOMP_FUNC(00033910) { decomp::FT_CrossSign(ctx); }
DECOMP_FUNC(000345A0) { decomp::FT_SegmentBounds(ctx); }
DECOMP_FUNC(00034F60) { decomp::TT_CopySizeTables(ctx); }
namespace decomp::exact {
// FT_MulSigned16 (00036B20): (eax the 16-bit factor, the other on the stack) 0x36AF3 on the factor without its sign, the sign put back
static void FT_MulSigned16(X86Context& c) {
    if (int16_t((c.eax & 0xFFFF)) >= 0) {  // 00036B23 jl 0x00036B31
        Push(c, c.eax);  // 00036B25 push eax
        c.eax = R32(c.esp + 0x8u);  // 00036B26 mov eax, [esp+0x08]
        CallAt(c, 0x00036AF3, 0x00036B2F);  // 00036B2A call 0x00036AF3
        goto loc_00036B3F;  // 00036B2F jmp 0x00036B3F
    }
    c.eax = 0u - c.eax;  // 00036B31 neg eax
    Push(c, c.eax);  // 00036B33 push eax
    c.eax = R32(c.esp + 0x8u);  // 00036B34 mov eax, [esp+0x08]
    CallAt(c, 0x00036AF3, 0x00036B3D);  // 00036B38 call 0x00036AF3
    c.eax = 0u - c.eax;  // 00036B3D neg eax
loc_00036B3F:
    return Ret(c, 0x4);  // 00036B3F ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00036B20) { decomp::exact::FT_MulSigned16(ctx); }
DECOMP_FUNC(00038340) { decomp::FT_MulDivSaturate(ctx); }
DECOMP_FUNC(000383D0) { decomp::FT_SqrtFixed(ctx); }
DECOMP_FUNC(00038570) { decomp::FT_MatrixCheckRows(ctx); }
namespace decomp::exact {
// FT_MatrixIsPlain (000385F0): (the matrix) whether a matrix leaves the outline alone or only mirrors it
static void FT_MatrixIsPlain(X86Context& c) {
    uint32_t ua = 0;
    if (R32(c.ecx + 0x4u) != 0x0u) goto loc_00038624;  // 000385F4 jnz 0x00038624
    if (R32(c.ecx + 0xCu) != 0x0u) goto loc_00038624;  // 000385FA jnz 0x00038624
    c.eax = R32(c.ecx);  // 000385FC mov eax, [ecx]
    ua = c.eax;
    c.edx = c.eax;  // 00038600 mov edx, eax
    if (int32_t(ua) < 0) {  // 00038602 jnl 0x00038606
        c.edx = 0u - c.edx;  // 00038604 neg edx
    }
    c.ecx = R32(c.ecx + 0x10u);  // 00038606 mov ecx, [ecx+0x10]
    if (int32_t(c.ecx) < 0) {  // 0003860B jnl 0x0003860F
        c.ecx = 0u - c.ecx;  // 0003860D neg ecx
    }
    if (c.edx != c.ecx) goto loc_00038624;  // 00038611 jnz 0x00038624
    if (int32_t(c.eax) < 0) {  // 00038615 jnl 0x00038619
        c.eax = 0u - c.eax;  // 00038617 neg eax
    }
    if (c.eax != 0x10000u) goto loc_00038624;  // 0003861E jnz 0x00038624
    c.eax = 0u;  // 00038620 xor eax, eax
    c.eax = c.eax + 1u;  // 00038622 inc eax
    return Ret(c);  // 00038623 ret
loc_00038624:
    c.eax = 0u;  // 00038624 xor eax, eax
    return Ret(c);  // 00038626 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000385F0) { decomp::exact::FT_MatrixIsPlain(ctx); }
DECOMP_FUNC(00038850) { decomp::FT_CountShift(ctx); }
DECOMP_FUNC(00038870) { decomp::FT_FoldOrigin(ctx); }
DECOMP_FUNC(000392B0) { decomp::FT_SetupProjection(ctx); }
DECOMP_FUNC(00039F10) { decomp::TT_ClearZone(ctx); }
DECOMP_FUNC(0003A240) { decomp::TT_PhantomMetrics(ctx); }
DECOMP_FUNC(0003A4C0) { decomp::TT_RoundPpem(ctx); }
DECOMP_FUNC(0003A550) { decomp::TT_ShiftZone(ctx); }
DECOMP_FUNC(0003A9D0) { decomp::TT_InterpolatePoint(ctx); }
DECOMP_FUNC(0003AC60) { decomp::TT_CheckEdgePair(ctx); }
DECOMP_FUNC(0003B6E0) { decomp::TT_RunCode(ctx); }
DECOMP_FUNC(00041A80) { decomp::FT_RasterLineTo(ctx); }
