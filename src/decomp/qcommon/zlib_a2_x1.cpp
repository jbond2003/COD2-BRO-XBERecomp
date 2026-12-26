// qcommon/zlib: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// deflate_fast (00059390)
// zlib's deflate_fast(s, flush): levels 1 to 3, no lazy evaluation: each string hashed, the longest match taken at
// once (a match no longer than max_lazy_match with enough lookahead has its strings all hashed, else the hash is
// restarted after it), literals and matches tallied into the literal and distance buffers, a block flushed when
// they fill. Returns the block state as deflate_stored. The game keeps the hash head in its frame slot e-4
void deflate_fast(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00059390 push ecx
    Push(c, c.ebx);  // 00059391 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 00059392 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 00059396 push ebp
    Push(c, c.esi);  // 00059397 push esi
    Push(c, c.edi);  // 00059398 push edi
    c.edi = 0u;  // 00059399 xor edi, edi
    W32(c.esp + 0x10u, c.edi);  // 0005939B mov [esp+0x10], edi
loc_0005939F:
    c.ebp = R32(c.esp + 0x1Cu);  // 0005939F mov ebp, [esp+0x1C]
loc_000593A3:
    c.eax = R32(c.ebx + 0x6Cu);  // 000593A3 mov eax, [ebx+0x6C]
    if (c.eax < 0x106u) {  // 000593AB jnb 0x000593CC
        CallAt(c, 0x00058FF0, 0x000593B2);  // 000593AD call 0x00058FF0
        c.eax = R32(c.ebx + 0x6Cu);  // 000593B2 mov eax, [ebx+0x6C]
        if (c.eax < 0x106u) {  // 000593BA jnb 0x000593C4
            if (c.ebp == 0) goto loc_00059687;  // 000593BE jz 0x00059687
        }
        if (c.eax == 0) goto loc_0005968F;  // 000593C6 jz 0x0005968F
    }
    if (c.eax < 0x3u) goto loc_00059413;  // 000593CF jb 0x00059413
    c.eax = R32(c.ebx + 0x40u);  // 000593D1 mov eax, [ebx+0x40]
    c.ecx = R32(c.ebx + 0x50u);  // 000593D4 mov ecx, [ebx+0x50]
    c.edx = R32(c.ebx + 0x64u);  // 000593D7 mov edx, [ebx+0x64]
    c.esi = R32(c.ebx + 0x4Cu);  // 000593DA mov esi, [ebx+0x4C]
    c.eax = c.eax << (c.ecx & 31);  // 000593DD shl eax, cl
    c.ecx = R32(c.ebx + 0x30u);  // 000593DF mov ecx, [ebx+0x30]
    c.ecx = uint32_t(R8(c.ecx + c.edx * 1 + 0x2u));  // 000593E2 movzx ecx, byte ptr [ecx+edx*1+0x02]
    c.eax = c.eax ^ c.ecx;  // 000593E7 xor eax, ecx
    c.ecx = R32(c.ebx + 0x3Cu);  // 000593E9 mov ecx, [ebx+0x3C]
    c.eax = c.eax & c.esi;  // 000593EC and eax, esi
    W32(c.ebx + 0x40u, c.eax);  // 000593EE mov [ebx+0x40], eax
    c.edi = uint32_t(R16(c.ecx + c.eax * 2));  // 000593F1 movzx edi, word ptr [ecx+eax*2]
    c.eax = R32(c.ebx + 0x2Cu);  // 000593F5 mov eax, [ebx+0x2C]
    c.ecx = R32(c.ebx + 0x38u);  // 000593F8 mov ecx, [ebx+0x38]
    c.eax = c.eax & c.edx;  // 000593FB and eax, edx
    W16(c.ecx + c.eax * 2, uint16_t((c.edi & 0xFFFF)));  // 000593FD mov word ptr [ecx+eax*2], di
    c.edx = R32(c.ebx + 0x40u);  // 00059401 mov edx, [ebx+0x40]
    c.eax = R32(c.ebx + 0x3Cu);  // 00059404 mov eax, [ebx+0x3C]
    SetLow16(c.ecx, uint32_t(R16(c.ebx + 0x64u)));  // 00059407 mov cx, word ptr [ebx+0x64]
    W32(c.esp + 0x10u, c.edi);  // 0005940B mov [esp+0x10], edi
    W16(c.eax + c.edx * 2, uint16_t((c.ecx & 0xFFFF)));  // 0005940F mov word ptr [eax+edx*2], cx
loc_00059413:
    if (c.edi == 0) goto loc_0005943D;  // 00059415 jz 0x0005943D
    c.edx = R32(c.ebx + 0x64u);  // 00059417 mov edx, [ebx+0x64]
    c.eax = R32(c.ebx + 0x24u);  // 0005941A mov eax, [ebx+0x24]
    c.edx = c.edx - c.edi;  // 0005941D sub edx, edi
    c.eax = c.eax - 0x106u;  // 0005941F sub eax, 0x106
    if (c.edx > c.eax) goto loc_0005943D;  // 00059426 jnbe 0x0005943D
    if (R32(c.ebx + 0x80u) == 0x2u) goto loc_0005943D;  // 0005942F jz 0x0005943D
    c.eax = c.edi;  // 00059431 mov eax, edi
    c.esi = c.ebx;  // 00059433 mov esi, ebx
    CallAt(c, 0x00058E80, 0x0005943A);  // 00059435 call 0x00058E80
    W32(c.ebx + 0x58u, c.eax);  // 0005943A mov [ebx+0x58], eax
loc_0005943D:
    c.eax = R32(c.ebx + 0x58u);  // 0005943D mov eax, [ebx+0x58]
    if (c.eax < 0x3u) goto loc_0005957F;  // 00059443 jb 0x0005957F
    c.edx = R32(c.ebx + 0x1698u);  // 00059449 mov edx, [ebx+0x1698]
    c.esi = R32(c.ebx + 0x169Cu);  // 0005944F mov esi, [ebx+0x169C]
    SetLow8(c.ecx, (c.eax & 0xFF));  // 00059455 mov cl, al
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x64u)));  // 00059457 mov ax, word ptr [ebx+0x64]
    SetLow16(c.eax, (c.eax & 0xFFFF) - uint32_t(R16(c.ebx + 0x68u)));  // 0005945B sub ax, word ptr [ebx+0x68]
    SetLow8(c.ecx, (c.ecx & 0xFF) - 0x3u);  // 0005945F sub cl, 0x03
    W16(c.esi + c.edx * 2, uint16_t((c.eax & 0xFFFF)));  // 00059462 mov word ptr [esi+edx*2], ax
    c.edx = R32(c.ebx + 0x1690u);  // 00059466 mov edx, [ebx+0x1690]
    c.esi = R32(c.ebx + 0x1698u);  // 0005946C mov esi, [ebx+0x1698]
    W8(c.edx + c.esi * 1, uint8_t((c.ecx & 0xFF)));  // 00059472 mov byte ptr [edx+esi*1], cl
    c.edx = R32(c.ebx + 0x1698u);  // 00059475 mov edx, [ebx+0x1698]
    c.edx = c.edx + 1u;  // 0005947B inc edx
    c.ecx = (c.ecx & 0xFF);  // 0005947C movzx ecx, cl
    W32(c.ebx + 0x1698u, c.edx);  // 0005947F mov [ebx+0x1698], edx
    c.edx = uint32_t(R8(c.ecx + 0x7BBC80u));  // 00059485 movzx edx, byte ptr [ecx+0x7BBC80]
    c.eax = c.eax + 0xFFFFu;  // 0005948C add eax, 0xFFFF
    W16(c.ebx + c.edx * 4 + 0x490u, uint16_t(uint32_t(R16(c.ebx + c.edx * 4 + 0x490u)) + 1u));  // 00059491 inc word ptr [ebx+edx*4+0x490]
    ua = (c.eax & 0xFFFF); ub = 0x100u;
    c.ecx = c.ebx + c.edx * 4 + 0x490u;  // 0005949D lea ecx, [ebx+edx*4+0x490]
    if (ua < ub) {  // 000594A4 jnb 0x000594B2
        c.eax = (c.eax & 0xFFFF);  // 000594A6 movzx eax, ax
        c.eax = uint32_t(R8(c.eax + 0x7BBA80u));  // 000594A9 movzx eax, byte ptr [eax+0x7BBA80]
        goto loc_000594BF;  // 000594B0 jmp 0x000594BF
    }
    c.ecx = (c.eax & 0xFFFF);  // 000594B2 movzx ecx, ax
    c.ecx = c.ecx >> 7u;  // 000594B5 shr ecx, 0x07
    c.eax = uint32_t(R8(c.ecx + 0x7BBB80u));  // 000594B8 movzx eax, byte ptr [ecx+0x7BBB80]
loc_000594BF:
    W16(c.ebx + c.eax * 4 + 0x980u, uint16_t(uint32_t(R16(c.ebx + c.eax * 4 + 0x980u)) + 1u));  // 000594BF inc word ptr [ebx+eax*4+0x980]
    c.edx = R32(c.ebx + 0x1694u);  // 000594C7 mov edx, [ebx+0x1694]
    c.esi = R32(c.ebx + 0x1698u);  // 000594CD mov esi, [ebx+0x1698]
    c.ecx = R32(c.ebx + 0x6Cu);  // 000594D3 mov ecx, [ebx+0x6C]
    c.eax = 0u;  // 000594D6 xor eax, eax
    c.edx = c.edx - 1u;  // 000594D8 dec edx
    ua = c.esi; ub = c.edx;
    c.edx = R32(c.ebx + 0x78u);  // 000594DB mov edx, [ebx+0x78]
    SetLow8(c.eax, (ua == ub) ? 1u : 0u);  // 000594DE setz al
    c.esi = c.eax;  // 000594E1 mov esi, eax
    c.eax = R32(c.ebx + 0x58u);  // 000594E3 mov eax, [ebx+0x58]
    c.ecx = c.ecx - c.eax;  // 000594E6 sub ecx, eax
    ua = c.eax; ub = c.edx;
    W32(c.ebx + 0x6Cu, c.ecx);  // 000594EA mov [ebx+0x6C], ecx
    if (ua > ub) goto loc_00059552;  // 000594ED jnbe 0x00059552
    if (c.ecx < 0x3u) goto loc_00059552;  // 000594F2 jb 0x00059552
    c.eax = c.eax - 1u;  // 000594F4 dec eax
    W32(c.ebx + 0x58u, c.eax);  // 000594F5 mov [ebx+0x58], eax
    goto loc_00059500;  // 000594F8 jmp 0x00059500
loc_00059500:
    c.edx = R32(c.ebx + 0x64u);  // 00059500 mov edx, [ebx+0x64]
    c.ecx = R32(c.ebx + 0x30u);  // 00059503 mov ecx, [ebx+0x30]
    c.edi = R32(c.ebx + 0x40u);  // 00059506 mov edi, [ebx+0x40]
    c.edx = c.edx + 1u;  // 00059509 inc edx
    W32(c.ebx + 0x64u, c.edx);  // 0005950A mov [ebx+0x64], edx
    c.eax = uint32_t(R8(c.edx + c.ecx * 1 + 0x2u));  // 0005950D movzx eax, byte ptr [edx+ecx*1+0x02]
    c.ecx = R32(c.ebx + 0x50u);  // 00059512 mov ecx, [ebx+0x50]
    c.edi = c.edi << (c.ecx & 31);  // 00059515 shl edi, cl
    c.ecx = R32(c.ebx + 0x3Cu);  // 00059517 mov ecx, [ebx+0x3C]
    c.eax = c.eax ^ c.edi;  // 0005951A xor eax, edi
    c.eax = c.eax & R32(c.ebx + 0x4Cu);  // 0005951C and eax, [ebx+0x4C]
    W32(c.ebx + 0x40u, c.eax);  // 0005951F mov [ebx+0x40], eax
    c.edi = uint32_t(R16(c.ecx + c.eax * 2));  // 00059522 movzx edi, word ptr [ecx+eax*2]
    c.ecx = R32(c.ebx + 0x2Cu);  // 00059526 mov ecx, [ebx+0x2C]
    c.eax = R32(c.ebx + 0x38u);  // 00059529 mov eax, [ebx+0x38]
    c.edx = c.edx & c.ecx;  // 0005952C and edx, ecx
    W16(c.eax + c.edx * 2, uint16_t((c.edi & 0xFFFF)));  // 0005952E mov word ptr [eax+edx*2], di
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x64u)));  // 00059532 mov ax, word ptr [ebx+0x64]
    c.ecx = R32(c.ebx + 0x40u);  // 00059536 mov ecx, [ebx+0x40]
    c.edx = R32(c.ebx + 0x3Cu);  // 00059539 mov edx, [ebx+0x3C]
    W16(c.edx + c.ecx * 2, uint16_t((c.eax & 0xFFFF)));  // 0005953C mov word ptr [edx+ecx*2], ax
    c.eax = R32(c.ebx + 0x58u);  // 00059540 mov eax, [ebx+0x58]
    c.eax = c.eax - 1u;  // 00059543 dec eax
    ua = c.eax;
    W32(c.esp + 0x10u, c.edi);  // 00059544 mov [esp+0x10], edi
    W32(c.ebx + 0x58u, c.eax);  // 00059548 mov [ebx+0x58], eax
    if (ua != 0) goto loc_00059500;  // 0005954B jnz 0x00059500
    goto loc_000595E5;  // 0005954D jmp 0x000595E5
loc_00059552:
    c.ecx = R32(c.ebx + 0x64u);  // 00059552 mov ecx, [ebx+0x64]
    c.edx = R32(c.ebx + 0x30u);  // 00059555 mov edx, [ebx+0x30]
    c.ecx = c.ecx + c.eax;  // 00059558 add ecx, eax
    c.edx = c.edx + c.ecx;  // 0005955A add edx, ecx
    W32(c.ebx + 0x64u, c.ecx);  // 0005955C mov [ebx+0x64], ecx
    c.ecx = R32(c.ebx + 0x50u);  // 0005955F mov ecx, [ebx+0x50]
    W32(c.ebx + 0x58u, 0x0u);  // 00059562 mov dword ptr [ebx+0x58], 0x00
    c.eax = uint32_t(R8(c.edx));  // 00059569 movzx eax, byte ptr [edx]
    W32(c.ebx + 0x40u, c.eax);  // 0005956C mov [ebx+0x40], eax
    c.eax = c.eax << (c.ecx & 31);  // 0005956F shl eax, cl
    c.ecx = uint32_t(R8(c.edx + 0x1u));  // 00059571 movzx ecx, byte ptr [edx+0x01]
    c.eax = c.eax ^ c.ecx;  // 00059575 xor eax, ecx
    c.eax = c.eax & R32(c.ebx + 0x4Cu);  // 00059577 and eax, [ebx+0x4C]
    W32(c.ebx + 0x40u, c.eax);  // 0005957A mov [ebx+0x40], eax
    goto loc_000595E8;  // 0005957D jmp 0x000595E8
loc_0005957F:
    c.edx = R32(c.ebx + 0x64u);  // 0005957F mov edx, [ebx+0x64]
    c.eax = R32(c.ebx + 0x30u);  // 00059582 mov eax, [ebx+0x30]
    SetLow8(c.eax, uint32_t(R8(c.edx + c.eax * 1)));  // 00059585 mov al, byte ptr [edx+eax*1]
    c.ecx = R32(c.ebx + 0x1698u);  // 00059588 mov ecx, [ebx+0x1698]
    c.edx = R32(c.ebx + 0x169Cu);  // 0005958E mov edx, [ebx+0x169C]
    W16(c.edx + c.ecx * 2, uint16_t(0x0u));  // 00059594 mov word ptr [edx+ecx*2], 0x00
    c.edx = R32(c.ebx + 0x1698u);  // 0005959A mov edx, [ebx+0x1698]
    c.ecx = R32(c.ebx + 0x1690u);  // 000595A0 mov ecx, [ebx+0x1690]
    W8(c.ecx + c.edx * 1, uint8_t((c.eax & 0xFF)));  // 000595A6 mov byte ptr [ecx+edx*1], al
    c.edx = R32(c.ebx + 0x1698u);  // 000595A9 mov edx, [ebx+0x1698]
    c.edx = c.edx + 1u;  // 000595AF inc edx
    c.eax = (c.eax & 0xFF);  // 000595B0 movzx eax, al
    W32(c.ebx + 0x1698u, c.edx);  // 000595B3 mov [ebx+0x1698], edx
    W16(c.ebx + c.eax * 4 + 0x8Cu, uint16_t(uint32_t(R16(c.ebx + c.eax * 4 + 0x8Cu)) + 1u));  // 000595B9 inc word ptr [ebx+eax*4+0x8C]
    c.ecx = R32(c.ebx + 0x1694u);  // 000595C1 mov ecx, [ebx+0x1694]
    c.esi = R32(c.ebx + 0x1698u);  // 000595C7 mov esi, [ebx+0x1698]
    c.eax = c.ebx + c.eax * 4 + 0x8Cu;  // 000595CD lea eax, [ebx+eax*4+0x8C]
    c.ecx = c.ecx - 1u;  // 000595D4 dec ecx
    c.edx = 0u;  // 000595D5 xor edx, edx
    ua = c.esi; ub = c.ecx;
    c.ecx = R32(c.ebx + 0x6Cu);  // 000595D9 mov ecx, [ebx+0x6C]
    SetLow8(c.edx, (ua == ub) ? 1u : 0u);  // 000595DC setz dl
    c.ecx = c.ecx - 1u;  // 000595DF dec ecx
    W32(c.ebx + 0x6Cu, c.ecx);  // 000595E0 mov [ebx+0x6C], ecx
    c.esi = c.edx;  // 000595E3 mov esi, edx
loc_000595E5:
    W32(c.ebx + 0x64u, R32(c.ebx + 0x64u) + 1u);  // 000595E5 inc [ebx+0x64]
loc_000595E8:
    if (c.esi == 0) goto loc_000593A3;  // 000595EA jz 0x000593A3
    c.ecx = R32(c.ebx + 0x54u);  // 000595F0 mov ecx, [ebx+0x54]
    if (int32_t(c.ecx) >= 0) {  // 000595F5 jl 0x000595FE
        c.eax = R32(c.ebx + 0x30u);  // 000595F7 mov eax, [ebx+0x30]
        c.eax = c.eax + c.ecx;  // 000595FA add eax, ecx
        goto loc_00059600;  // 000595FC jmp 0x00059600
    }
    c.eax = 0u;  // 000595FE xor eax, eax
loc_00059600:
    c.edx = R32(c.ebx + 0x64u);  // 00059600 mov edx, [ebx+0x64]
    Push(c, 0x0u);  // 00059603 push 0x00
    c.edx = c.edx - c.ecx;  // 00059605 sub edx, ecx
    Push(c, c.edx);  // 00059607 push edx
    Push(c, c.eax);  // 00059608 push eax
    Push(c, c.ebx);  // 00059609 push ebx
    CallAt(c, 0x0005C820, 0x0005960F);  // 0005960A call 0x0005C820
    c.eax = R32(c.ebx + 0x64u);  // 0005960F mov eax, [ebx+0x64]
    W32(c.ebx + 0x54u, c.eax);  // 00059612 mov [ebx+0x54], eax
    c.eax = R32(c.ebx);  // 00059615 mov eax, [ebx]
    c.esi = R32(c.eax + 0x1Cu);  // 00059617 mov esi, [eax+0x1C]
    c.edx = R32(c.esi + 0x14u);  // 0005961A mov edx, [esi+0x14]
    c.ecx = R32(c.eax + 0x10u);  // 0005961D mov ecx, [eax+0x10]
    c.esp = c.esp + 0x10u;  // 00059620 add esp, 0x10
    if (c.edx > c.ecx) c.edx = c.ecx;  // 00059625 cmovnbe edx, ecx
    if (c.edx == 0) goto loc_0005967A;  // 0005962A jz 0x0005967A
    c.esi = R32(c.esi + 0x10u);  // 0005962C mov esi, [esi+0x10]
    c.edi = R32(c.eax + 0xCu);  // 0005962F mov edi, [eax+0x0C]
    c.ecx = c.edx;  // 00059632 mov ecx, edx
    c.ebp = c.ecx;  // 00059634 mov ebp, ecx
    c.ecx = c.ecx >> 2u;  // 00059636 shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 00059639 rep movsd
    c.ecx = c.ebp;  // 0005963B mov ecx, ebp
    c.ecx = c.ecx & 0x3u;  // 0005963D and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 00059640 rep movsb
    c.edi = R32(c.eax + 0xCu);  // 00059642 mov edi, [eax+0x0C]
    c.ecx = R32(c.eax + 0x1Cu);  // 00059645 mov ecx, [eax+0x1C]
    c.edi = c.edi + c.edx;  // 00059648 add edi, edx
    W32(c.eax + 0xCu, c.edi);  // 0005964A mov [eax+0x0C], edi
    W32(c.ecx + 0x10u, R32(c.ecx + 0x10u) + c.edx);  // 0005964D add [ecx+0x10], edx
    c.ebp = R32(c.eax + 0x14u);  // 00059650 mov ebp, [eax+0x14]
    c.edi = R32(c.eax + 0x10u);  // 00059653 mov edi, [eax+0x10]
    c.ecx = R32(c.eax + 0x1Cu);  // 00059656 mov ecx, [eax+0x1C]
    c.edi = c.edi - c.edx;  // 00059659 sub edi, edx
    W32(c.eax + 0x10u, c.edi);  // 0005965B mov [eax+0x10], edi
    c.edi = R32(c.esp + 0x10u);  // 0005965E mov edi, [esp+0x10]
    c.ebp = c.ebp + c.edx;  // 00059662 add ebp, edx
    W32(c.eax + 0x14u, c.ebp);  // 00059664 mov [eax+0x14], ebp
    W32(c.ecx + 0x14u, R32(c.ecx + 0x14u) - c.edx);  // 00059667 sub [ecx+0x14], edx
    c.eax = R32(c.eax + 0x1Cu);  // 0005966A mov eax, [eax+0x1C]
    c.ecx = R32(c.eax + 0x14u);  // 0005966D mov ecx, [eax+0x14]
    if (c.ecx != 0) goto loc_0005967A;  // 00059672 jnz 0x0005967A
    c.ecx = R32(c.eax + 0x8u);  // 00059674 mov ecx, [eax+0x08]
    W32(c.eax + 0x10u, c.ecx);  // 00059677 mov [eax+0x10], ecx
loc_0005967A:
    c.edx = R32(c.ebx);  // 0005967A mov edx, [ebx]
    c.eax = R32(c.edx + 0x10u);  // 0005967C mov eax, [edx+0x10]
    if (c.eax != 0) goto loc_0005939F;  // 00059681 jnz 0x0005939F
loc_00059687:
    c.edi = Pop(c);  // 00059687 pop edi
    c.esi = Pop(c);  // 00059688 pop esi
    c.ebp = Pop(c);  // 00059689 pop ebp
    c.eax = 0u;  // 0005968A xor eax, eax
    c.ebx = Pop(c);  // 0005968C pop ebx
    c.ecx = Pop(c);  // 0005968D pop ecx
    return Ret(c);  // 0005968E ret
loc_0005968F:
    c.esi = R32(c.ebx + 0x54u);  // 0005968F mov esi, [ebx+0x54]
    if (int32_t(c.esi) >= 0) {  // 00059694 jl 0x0005969D
        c.eax = R32(c.ebx + 0x30u);  // 00059696 mov eax, [ebx+0x30]
        c.eax = c.eax + c.esi;  // 00059699 add eax, esi
        goto loc_0005969F;  // 0005969B jmp 0x0005969F
    }
    c.eax = 0u;  // 0005969D xor eax, eax
loc_0005969F:
    c.edx = R32(c.ebx + 0x64u);  // 0005969F mov edx, [ebx+0x64]
    c.ecx = 0u;  // 000596A2 xor ecx, ecx
    SetLow8(c.ecx, (c.ebp == 0x4u) ? 1u : 0u);  // 000596A7 setz cl
    c.edx = c.edx - c.esi;  // 000596AA sub edx, esi
    Push(c, c.ecx);  // 000596AC push ecx
    Push(c, c.edx);  // 000596AD push edx
    Push(c, c.eax);  // 000596AE push eax
    Push(c, c.ebx);  // 000596AF push ebx
    CallAt(c, 0x0005C820, 0x000596B5);  // 000596B0 call 0x0005C820
    c.eax = R32(c.ebx + 0x64u);  // 000596B5 mov eax, [ebx+0x64]
    W32(c.ebx + 0x54u, c.eax);  // 000596B8 mov [ebx+0x54], eax
    c.eax = R32(c.ebx);  // 000596BB mov eax, [ebx]
    c.esp = c.esp + 0x10u;  // 000596BD add esp, 0x10
    CallAt(c, 0x00058810, 0x000596C5);  // 000596C0 call 0x00058810
    c.ecx = R32(c.ebx);  // 000596C5 mov ecx, [ebx]
    c.eax = R32(c.ecx + 0x10u);  // 000596C7 mov eax, [ecx+0x10]
    if (c.eax == 0) {  // 000596CC jnz 0x000596E0
        c.eax = 0u;  // 000596CE xor eax, eax
        SetLow8(c.eax, (c.ebp != 0x4u) ? 1u : 0u);  // 000596D3 setnz al
        c.edi = Pop(c);  // 000596D6 pop edi
        c.esi = Pop(c);  // 000596D7 pop esi
        c.ebp = Pop(c);  // 000596D8 pop ebp
        c.ebx = Pop(c);  // 000596D9 pop ebx
        c.eax = c.eax - 1u;  // 000596DA dec eax
        c.eax = c.eax & 0x2u;  // 000596DB and eax, 0x02
        c.ecx = Pop(c);  // 000596DE pop ecx
        return Ret(c);  // 000596DF ret
    }
    c.eax = 0u;  // 000596E0 xor eax, eax
    SetLow8(c.eax, (c.ebp == 0x4u) ? 1u : 0u);  // 000596E5 setz al
    c.edi = Pop(c);  // 000596E8 pop edi
    c.esi = Pop(c);  // 000596E9 pop esi
    c.ebp = Pop(c);  // 000596EA pop ebp
    c.ebx = Pop(c);  // 000596EB pop ebx
    c.eax = c.eax + c.eax * 1 + 0x1u;  // 000596EC lea eax, [eax+eax*1+0x01]
    c.ecx = Pop(c);  // 000596F0 pop ecx
    return Ret(c);  // 000596F1 ret
}

// deflateReset (00059AF0)
// cdecl: strm
void deflateReset(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 00059AF0 mov eax, [esp+0x04]
    c.ecx = 0u;  // 00059AF4 xor ecx, ecx
    ua = c.eax; ub = c.ecx;
    Push(c, c.esi);  // 00059AF8 push esi
    if (ua == ub) goto loc_00059B5B;  // 00059AF9 jz 0x00059B5B
    c.esi = R32(c.eax + 0x1Cu);  // 00059AFB mov esi, [eax+0x1C]
    if (c.esi == c.ecx) goto loc_00059B5B;  // 00059B00 jz 0x00059B5B
    if (R32(c.eax + 0x20u) == c.ecx) goto loc_00059B5B;  // 00059B05 jz 0x00059B5B
    if (R32(c.eax + 0x24u) == c.ecx) goto loc_00059B5B;  // 00059B0A jz 0x00059B5B
    W32(c.eax + 0x14u, c.ecx);  // 00059B0C mov [eax+0x14], ecx
    W32(c.eax + 0x8u, c.ecx);  // 00059B0F mov [eax+0x08], ecx
    W32(c.eax + 0x18u, c.ecx);  // 00059B12 mov [eax+0x18], ecx
    W32(c.eax + 0x2Cu, 0x2u);  // 00059B15 mov dword ptr [eax+0x2C], 0x02
    c.edx = R32(c.esi + 0x8u);  // 00059B1C mov edx, [esi+0x08]
    W32(c.esi + 0x10u, c.edx);  // 00059B1F mov [esi+0x10], edx
    ua = R32(c.esi + 0x18u); ub = c.ecx;
    W32(c.esi + 0x14u, c.ecx);  // 00059B25 mov [esi+0x14], ecx
    if (int32_t(ua) < int32_t(ub)) {  // 00059B28 jnl 0x00059B2D
        W32(c.esi + 0x18u, c.ecx);  // 00059B2A mov [esi+0x18], ecx
    }
    c.edx = R32(c.esi + 0x18u);  // 00059B2D mov edx, [esi+0x18]
    c.edx = 0u - c.edx;  // 00059B30 neg edx
    c.edx = (c.edx != 0) ? 0xFFFFFFFFu : 0u;  // 00059B32 sbb edx, edx
    c.edx = c.edx & 0x47u;  // 00059B34 and edx, 0x47
    c.edx = c.edx + 0x2Au;  // 00059B37 add edx, 0x2A
    W32(c.esi + 0x4u, c.edx);  // 00059B3A mov [esi+0x04], edx
    W32(c.eax + 0x30u, 0x1u);  // 00059B3D mov dword ptr [eax+0x30], 0x01
    Push(c, c.esi);  // 00059B44 push esi
    W32(c.esi + 0x20u, c.ecx);  // 00059B45 mov [esi+0x20], ecx
    CallAt(c, 0x0005C220, 0x00059B4D);  // 00059B48 call 0x0005C220
    c.esp = c.esp + 0x4u;  // 00059B4D add esp, 0x04
    c.edx = c.esi;  // 00059B50 mov edx, esi
    CallAt(c, 0x00058DF0, 0x00059B57);  // 00059B52 call 0x00058DF0
    c.eax = 0u;  // 00059B57 xor eax, eax
    c.esi = Pop(c);  // 00059B59 pop esi
    return Ret(c);  // 00059B5A ret
loc_00059B5B:
    c.eax = 0xFFFFFFFEu;  // 00059B5B mov eax, 0xFFFFFFFE
    c.esi = Pop(c);  // 00059B60 pop esi
    return Ret(c);  // 00059B61 ret
}

// deflateInit2_ (00059DF0)
// zlib's deflateInit2_(strm, level, method, windowBits, memLevel, strategy, version, stream_size): the default
// allocator when the stream has none, level -1 as 6 (written back into its argument slot, as the game does), a
// negative windowBits for no zlib header; then a state (0x16b8 bytes) with its window, prev links, hash heads and
// the pending buffer that also holds the literal and distance buffers, then reset. Z_VERSION_ERROR, Z_STREAM_ERROR
// for a bad parameter, Z_MEM_ERROR (with its message) without memory. The state: +0x00 strm, +0x18 noheader,
// +0x24 w_size, +0x28 w_bits, +0x2C w_mask, +0x44 hash_size, +0x48 hash_bits, +0x4C hash_mask, +0x50 hash_shift,
// +0x0C pending_buf_size, +0x7C level, +0x80 strategy, +0x1D method, +0x1690 l_buf, +0x1694 lit_bufsize, +0x169C d_buf
void deflateInit2_(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x1Cu);  // 00059DF0 mov eax, [esp+0x1C]
    Push(c, c.ebx);  // 00059DF4 push ebx
    Push(c, c.ebp);  // 00059DF5 push ebp
    c.edx = 0u;  // 00059DF6 xor edx, edx
    c.ebp = 0u;  // 00059DF8 xor ebp, ebp
    if (c.eax == c.edx) goto loc_00059FD2;  // 00059DFC jz 0x00059FD2
    c.ecx = R32(0x8A0C10u);  // 00059E02 mov ecx, [0x008A0C10]
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00059E08 mov al, byte ptr [eax]
    if ((c.eax & 0xFF) != uint32_t(R8(c.ecx))) goto loc_00059FD2;  // 00059E0C jnz 0x00059FD2
    if (R32(c.esp + 0x28u) != 0x38u) goto loc_00059FD2;  // 00059E17 jnz 0x00059FD2
    Push(c, c.edi);  // 00059E1D push edi
    c.edi = R32(c.esp + 0x10u);  // 00059E1E mov edi, [esp+0x10]
    if (c.edi != c.edx) goto loc_00059E2F;  // 00059E24 jnz 0x00059E2F
loc_00059E26:
    c.edi = Pop(c);  // 00059E26 pop edi
    c.ebp = Pop(c);  // 00059E27 pop ebp
    c.eax = 0xFFFFFFFEu;  // 00059E28 mov eax, 0xFFFFFFFE
    c.ebx = Pop(c);  // 00059E2D pop ebx
    return Ret(c);  // 00059E2E ret
loc_00059E2F:
    ua = R32(c.edi + 0x20u); ub = c.edx;
    W32(c.edi + 0x18u, c.edx);  // 00059E32 mov [edi+0x18], edx
    if (ua == ub) {  // 00059E35 jnz 0x00059E41
        W32(c.edi + 0x20u, 0x5AF00u);  // 00059E37 mov dword ptr [edi+0x20], 0x5AF00
        W32(c.edi + 0x28u, c.edx);  // 00059E3E mov [edi+0x28], edx
    }
    if (R32(c.edi + 0x24u) == c.edx) {  // 00059E44 jnz 0x00059E4D
        W32(c.edi + 0x24u, 0x5AF20u);  // 00059E46 mov dword ptr [edi+0x24], 0x5AF20
    }
    c.ecx = R32(c.esp + 0x14u);  // 00059E4D mov ecx, [esp+0x14]
    if (c.ecx == 0xFFFFFFFFu) {  // 00059E54 jnz 0x00059E62
        W32(c.esp + 0x14u, 0x6u);  // 00059E56 mov dword ptr [esp+0x14], 0x06
        c.ecx = R32(c.esp + 0x14u);  // 00059E5E mov ecx, [esp+0x14]
    }
    c.ebx = R32(c.esp + 0x1Cu);  // 00059E62 mov ebx, [esp+0x1C]
    if (int32_t(c.ebx) < int32_t(c.edx)) {  // 00059E68 jnl 0x00059E71
        c.ebp = 0x1u;  // 00059E6A mov ebp, 0x01
        c.ebx = 0u - c.ebx;  // 00059E6F neg ebx
    }
    c.eax = R32(c.esp + 0x20u);  // 00059E71 mov eax, [esp+0x20]
    if (int32_t(c.eax) < int32_t(0x1u)) goto loc_00059E26;  // 00059E78 jl 0x00059E26
    if (int32_t(c.eax) > int32_t(0x9u)) goto loc_00059E26;  // 00059E7D jnle 0x00059E26
    if (R32(c.esp + 0x18u) != 0x8u) goto loc_00059E26;  // 00059E84 jnz 0x00059E26
    if (int32_t(c.ebx) < int32_t(0x9u)) goto loc_00059E26;  // 00059E89 jl 0x00059E26
    if (int32_t(c.ebx) > int32_t(0xFu)) goto loc_00059E26;  // 00059E8E jnle 0x00059E26
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_00059E26;  // 00059E92 jl 0x00059E26
    if (int32_t(c.ecx) > int32_t(0x9u)) goto loc_00059E26;  // 00059E97 jnle 0x00059E26
    c.eax = R32(c.esp + 0x24u);  // 00059E99 mov eax, [esp+0x24]
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_00059E26;  // 00059E9F jl 0x00059E26
    if (int32_t(c.eax) > int32_t(0x2u)) goto loc_00059E26;  // 00059EA4 jnle 0x00059E26
    c.edx = R32(c.edi + 0x28u);  // 00059EA6 mov edx, [edi+0x28]
    Push(c, c.esi);  // 00059EA9 push esi
    Push(c, 0x16B8u);  // 00059EAA push 0x16B8
    Push(c, 0x1u);  // 00059EAF push 0x01
    Push(c, c.edx);  // 00059EB1 push edx
    CallAt(c, R32(c.edi + 0x20u), 0x00059EB5);  // 00059EB2 call [edi+0x20]
    c.esi = c.eax;  // 00059EB5 mov esi, eax
    c.esp = c.esp + 0xCu;  // 00059EB7 add esp, 0x0C
    if (c.esi == 0) goto loc_00059FC8;  // 00059EBC jz 0x00059FC8
    W32(c.edi + 0x1Cu, c.esi);  // 00059EC2 mov [edi+0x1C], esi
    W32(c.esi + 0x18u, c.ebp);  // 00059EC5 mov [esi+0x18], ebp
    c.ecx = c.ebx;  // 00059EC8 mov ecx, ebx
    c.ebp = 0x1u;  // 00059ECA mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 00059ECF shl ebp, cl
    W32(c.esi + 0x28u, c.ebx);  // 00059ED1 mov [esi+0x28], ebx
    c.ebx = R32(c.esp + 0x24u);  // 00059ED4 mov ebx, [esp+0x24]
    c.ecx = c.ebx + 0x7u;  // 00059ED8 lea ecx, [ebx+0x07]
    c.eax = c.ebp - 0x1u;  // 00059EDB lea eax, [ebp-0x01]
    W32(c.esi + 0x2Cu, c.eax);  // 00059EDE mov [esi+0x2C], eax
    c.eax = 0x1u;  // 00059EE1 mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 00059EE6 shl eax, cl
    W32(c.esi + 0x48u, c.ecx);  // 00059EE8 mov [esi+0x48], ecx
    c.ecx = c.ecx + 0x2u;  // 00059EEB add ecx, 0x02
    Push(c, 0x2u);  // 00059EEE push 0x02
    W32(c.esi + 0x44u, c.eax);  // 00059EF0 mov [esi+0x44], eax
    c.eax = c.eax - 1u;  // 00059EF3 dec eax
    W32(c.esi + 0x4Cu, c.eax);  // 00059EF4 mov [esi+0x4C], eax
    c.eax = 0xAAAAAAABu;  // 00059EF7 mov eax, 0xAAAAAAAB
    { const uint64_t p = uint64_t(c.eax) * c.ecx; c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 00059EFC mul ecx
    c.edx = c.edx >> 1u;  // 00059EFE shr edx, 0x01
    W32(c.esi, c.edi);  // 00059F00 mov [esi], edi
    W32(c.esi + 0x24u, c.ebp);  // 00059F02 mov [esi+0x24], ebp
    W32(c.esi + 0x50u, c.edx);  // 00059F05 mov [esi+0x50], edx
    c.ecx = R32(c.edi + 0x28u);  // 00059F08 mov ecx, [edi+0x28]
    Push(c, c.ebp);  // 00059F0B push ebp
    Push(c, c.ecx);  // 00059F0C push ecx
    CallAt(c, R32(c.edi + 0x20u), 0x00059F10);  // 00059F0D call [edi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 00059F10 mov edx, [esi+0x24]
    Push(c, 0x2u);  // 00059F13 push 0x02
    W32(c.esi + 0x30u, c.eax);  // 00059F15 mov [esi+0x30], eax
    c.eax = R32(c.edi + 0x28u);  // 00059F18 mov eax, [edi+0x28]
    Push(c, c.edx);  // 00059F1B push edx
    Push(c, c.eax);  // 00059F1C push eax
    CallAt(c, R32(c.edi + 0x20u), 0x00059F20);  // 00059F1D call [edi+0x20]
    c.ecx = R32(c.esi + 0x44u);  // 00059F20 mov ecx, [esi+0x44]
    Push(c, 0x2u);  // 00059F23 push 0x02
    W32(c.esi + 0x38u, c.eax);  // 00059F25 mov [esi+0x38], eax
    c.edx = R32(c.edi + 0x28u);  // 00059F28 mov edx, [edi+0x28]
    Push(c, c.ecx);  // 00059F2B push ecx
    Push(c, c.edx);  // 00059F2C push edx
    CallAt(c, R32(c.edi + 0x20u), 0x00059F30);  // 00059F2D call [edi+0x20]
    W32(c.esi + 0x3Cu, c.eax);  // 00059F30 mov [esi+0x3C], eax
    c.ecx = c.ebx + 0x6u;  // 00059F33 lea ecx, [ebx+0x06]
    c.eax = 0x1u;  // 00059F36 mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 00059F3B shl eax, cl
    Push(c, 0x4u);  // 00059F3D push 0x04
    Push(c, c.eax);  // 00059F3F push eax
    W32(c.esi + 0x1694u, c.eax);  // 00059F40 mov [esi+0x1694], eax
    c.eax = R32(c.edi + 0x28u);  // 00059F46 mov eax, [edi+0x28]
    Push(c, c.eax);  // 00059F49 push eax
    CallAt(c, R32(c.edi + 0x20u), 0x00059F4D);  // 00059F4A call [edi+0x20]
    c.ecx = R32(c.esi + 0x1694u);  // 00059F4D mov ecx, [esi+0x1694]
    c.edx = c.ecx * 4;  // 00059F53 lea edx, [ecx*4]
    W32(c.esi + 0xCu, c.edx);  // 00059F5A mov [esi+0x0C], edx
    c.edx = R32(c.esi + 0x30u);  // 00059F5D mov edx, [esi+0x30]
    c.esp = c.esp + 0x30u;  // 00059F60 add esp, 0x30
    ua = c.edx;
    W32(c.esi + 0x8u, c.eax);  // 00059F65 mov [esi+0x08], eax
    if (ua == 0) goto loc_00059FB7;  // 00059F68 jz 0x00059FB7
    c.edx = R32(c.esi + 0x38u);  // 00059F6A mov edx, [esi+0x38]
    if (c.edx == 0) goto loc_00059FB7;  // 00059F6F jz 0x00059FB7
    c.edx = R32(c.esi + 0x3Cu);  // 00059F71 mov edx, [esi+0x3C]
    if (c.edx == 0) goto loc_00059FB7;  // 00059F76 jz 0x00059FB7
    if (c.eax == 0) goto loc_00059FB7;  // 00059F7A jz 0x00059FB7
    c.edx = c.ecx;  // 00059F7C mov edx, ecx
    c.edx = c.edx >> 1u;  // 00059F7E shr edx, 0x01
    c.edx = c.eax + c.edx * 2;  // 00059F80 lea edx, [eax+edx*2]
    c.eax = c.eax + c.ecx * 2;  // 00059F83 lea eax, [eax+ecx*2]
    c.eax = c.eax + c.ecx;  // 00059F86 add eax, ecx
    c.ecx = R32(c.esp + 0x18u);  // 00059F88 mov ecx, [esp+0x18]
    W32(c.esi + 0x169Cu, c.edx);  // 00059F8C mov [esi+0x169C], edx
    c.edx = R32(c.esp + 0x28u);  // 00059F92 mov edx, [esp+0x28]
    Push(c, c.edi);  // 00059F96 push edi
    W32(c.esi + 0x1690u, c.eax);  // 00059F97 mov [esi+0x1690], eax
    W32(c.esi + 0x7Cu, c.ecx);  // 00059F9D mov [esi+0x7C], ecx
    W32(c.esi + 0x80u, c.edx);  // 00059FA0 mov [esi+0x80], edx
    W8(c.esi + 0x1Du, uint8_t(0x8u));  // 00059FA6 mov byte ptr [esi+0x1D], 0x08
    CallAt(c, 0x00059AF0, 0x00059FAF);  // 00059FAA call 0x00059AF0
    c.esp = c.esp + 0x4u;  // 00059FAF add esp, 0x04
    c.esi = Pop(c);  // 00059FB2 pop esi
    c.edi = Pop(c);  // 00059FB3 pop edi
    c.ebp = Pop(c);  // 00059FB4 pop ebp
    c.ebx = Pop(c);  // 00059FB5 pop ebx
    return Ret(c);  // 00059FB6 ret
loc_00059FB7:
    c.eax = R32(0x8A0C2Cu);  // 00059FB7 mov eax, [0x008A0C2C]
    Push(c, c.edi);  // 00059FBC push edi
    W32(c.edi + 0x18u, c.eax);  // 00059FBD mov [edi+0x18], eax
    CallAt(c, 0x00058B10, 0x00059FC5);  // 00059FC0 call 0x00058B10
    c.esp = c.esp + 0x4u;  // 00059FC5 add esp, 0x04
loc_00059FC8:
    c.esi = Pop(c);  // 00059FC8 pop esi
    c.edi = Pop(c);  // 00059FC9 pop edi
    c.ebp = Pop(c);  // 00059FCA pop ebp
    c.eax = 0xFFFFFFFCu;  // 00059FCB mov eax, 0xFFFFFFFC
    c.ebx = Pop(c);  // 00059FD0 pop ebx
    return Ret(c);  // 00059FD1 ret
loc_00059FD2:
    c.ebp = Pop(c);  // 00059FD2 pop ebp
    c.eax = 0xFFFFFFFAu;  // 00059FD3 mov eax, 0xFFFFFFFA
    c.ebx = Pop(c);  // 00059FD8 pop ebx
    return Ret(c);  // 00059FD9 ret
}

// deflateInit_ (00059FE0): (strm, level, version, stream_size): deflateInit2_ with deflate (8), a 15-bit window,
// memory level 8 and the default strategy
void deflateInit_(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 00059FE0 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 00059FE4 mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 00059FE8 mov edx, [esp+0x08]
    Push(c, c.eax);  // 00059FEC push eax
    c.eax = R32(c.esp + 0x8u);  // 00059FED mov eax, [esp+0x08]
    Push(c, c.ecx);  // 00059FF1 push ecx
    Push(c, 0x0u);  // 00059FF2 push 0x00
    Push(c, 0x8u);  // 00059FF4 push 0x08
    Push(c, 0xFu);  // 00059FF6 push 0x0F
    Push(c, 0x8u);  // 00059FF8 push 0x08
    Push(c, c.edx);  // 00059FFA push edx
    Push(c, c.eax);  // 00059FFB push eax
    CallAt(c, 0x00059DF0, 0x0005A001);  // 00059FFC call 0x00059DF0
    c.esp = c.esp + 0x20u;  // 0005A001 add esp, 0x20
    return Ret(c);  // 0005A004 ret
}

// inflate_blocks_reset (0005A010)
// inflate_blocks_reset(s, z, c): the blocks state back to its start: the check value handed out (c), the code length
// work area (BTREE and DTREE) or the codes state (CODES) freed, the window emptied, TYPE with no bits held, and the
// check value started again through its function (+0x38) into the stream's adler too. Returns what the game leaves
// in eax (the new check value, or the absent function's 0)
void inflate_blocks_reset(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0xCu);  // 0005A010 mov eax, [esp+0x0C]
    ua = c.eax;
    Push(c, c.esi);  // 0005A016 push esi
    c.esi = R32(c.esp + 0x8u);  // 0005A017 mov esi, [esp+0x08]
    Push(c, c.edi);  // 0005A01B push edi
    if (ua != 0) {  // 0005A01C jz 0x0005A023
        c.ecx = R32(c.esi + 0x3Cu);  // 0005A01E mov ecx, [esi+0x3C]
        W32(c.eax, c.ecx);  // 0005A021 mov [eax], ecx
    }
    c.eax = R32(c.esi);  // 0005A023 mov eax, [esi]
    ua = c.eax; ub = 0x4u;
    c.edi = R32(c.esp + 0x10u);  // 0005A028 mov edi, [esp+0x10]
    if (ua != ub) {  // 0005A02C jz 0x0005A033
        if (c.eax != 0x5u) goto loc_0005A041;  // 0005A031 jnz 0x0005A041
    }
    c.edx = R32(c.esi + 0xCu);  // 0005A033 mov edx, [esi+0x0C]
    c.eax = R32(c.edi + 0x28u);  // 0005A036 mov eax, [edi+0x28]
    Push(c, c.edx);  // 0005A039 push edx
    Push(c, c.eax);  // 0005A03A push eax
    CallAt(c, R32(c.edi + 0x24u), 0x0005A03E);  // 0005A03B call [edi+0x24]
    c.esp = c.esp + 0x8u;  // 0005A03E add esp, 0x08
loc_0005A041:
    if (R32(c.esi) == 0x6u) {  // 0005A044 jnz 0x0005A053
        c.ecx = R32(c.esi + 0x4u);  // 0005A046 mov ecx, [esi+0x04]
        Push(c, c.edi);  // 0005A049 push edi
        Push(c, c.ecx);  // 0005A04A push ecx
        CallAt(c, 0x0005D170, 0x0005A050);  // 0005A04B call 0x0005D170
        c.esp = c.esp + 0x8u;  // 0005A050 add esp, 0x08
    }
    c.eax = R32(c.esi + 0x28u);  // 0005A053 mov eax, [esi+0x28]
    W32(c.esi + 0x34u, c.eax);  // 0005A056 mov [esi+0x34], eax
    W32(c.esi + 0x30u, c.eax);  // 0005A059 mov [esi+0x30], eax
    c.eax = R32(c.esi + 0x38u);  // 0005A05C mov eax, [esi+0x38]
    ua = c.eax;
    W32(c.esi, 0x0u);  // 0005A061 mov dword ptr [esi], 0x00
    W32(c.esi + 0x1Cu, 0x0u);  // 0005A067 mov dword ptr [esi+0x1C], 0x00
    W32(c.esi + 0x20u, 0x0u);  // 0005A06E mov dword ptr [esi+0x20], 0x00
    if (ua != 0) {  // 0005A075 jz 0x0005A088
        Push(c, 0x0u);  // 0005A077 push 0x00
        Push(c, 0x0u);  // 0005A079 push 0x00
        Push(c, 0x0u);  // 0005A07B push 0x00
        CallAt(c, c.eax, 0x0005A07F);  // 0005A07D call eax
        W32(c.esi + 0x3Cu, c.eax);  // 0005A07F mov [esi+0x3C], eax
        c.esp = c.esp + 0xCu;  // 0005A082 add esp, 0x0C
        W32(c.edi + 0x30u, c.eax);  // 0005A085 mov [edi+0x30], eax
    }
    c.edi = Pop(c);  // 0005A088 pop edi
    c.esi = Pop(c);  // 0005A089 pop esi
    return Ret(c);  // 0005A08A ret
}

// inflate_blocks_new (0005A090)
// zlib's inflate_blocks_new(z, c, w): a blocks state (0x40 bytes), its huft area (8 x 0x5a0) and a window of w bytes
// from the stream's allocator, the check function c kept, then reset. 0 when any allocation fails (the others freed)
void inflate_blocks_new(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0005A090 push esi
    Push(c, c.edi);  // 0005A091 push edi
    c.edi = R32(c.esp + 0xCu);  // 0005A092 mov edi, [esp+0x0C]
    c.eax = R32(c.edi + 0x28u);  // 0005A096 mov eax, [edi+0x28]
    Push(c, 0x40u);  // 0005A099 push 0x40
    Push(c, 0x1u);  // 0005A09B push 0x01
    Push(c, c.eax);  // 0005A09D push eax
    CallAt(c, R32(c.edi + 0x20u), 0x0005A0A1);  // 0005A09E call [edi+0x20]
    c.esi = c.eax;  // 0005A0A1 mov esi, eax
    c.esp = c.esp + 0xCu;  // 0005A0A3 add esp, 0x0C
    if (c.esi != 0) {  // 0005A0A8 jz 0x0005A0CD
        c.ecx = R32(c.edi + 0x28u);  // 0005A0AA mov ecx, [edi+0x28]
        Push(c, 0x5A0u);  // 0005A0AD push 0x5A0
        Push(c, 0x8u);  // 0005A0B2 push 0x08
        Push(c, c.ecx);  // 0005A0B4 push ecx
        CallAt(c, R32(c.edi + 0x20u), 0x0005A0B8);  // 0005A0B5 call [edi+0x20]
        c.esp = c.esp + 0xCu;  // 0005A0B8 add esp, 0x0C
        ua = c.eax;
        W32(c.esi + 0x24u, c.eax);  // 0005A0BD mov [esi+0x24], eax
        if (ua != 0) goto loc_0005A0D2;  // 0005A0C0 jnz 0x0005A0D2
        c.edx = R32(c.edi + 0x28u);  // 0005A0C2 mov edx, [edi+0x28]
        Push(c, c.esi);  // 0005A0C5 push esi
        Push(c, c.edx);  // 0005A0C6 push edx
        CallAt(c, R32(c.edi + 0x24u), 0x0005A0CA);  // 0005A0C7 call [edi+0x24]
        c.esp = c.esp + 0x8u;  // 0005A0CA add esp, 0x08
    }
    c.edi = Pop(c);  // 0005A0CD pop edi
    c.eax = 0u;  // 0005A0CE xor eax, eax
    c.esi = Pop(c);  // 0005A0D0 pop esi
    return Ret(c);  // 0005A0D1 ret
loc_0005A0D2:
    c.eax = R32(c.edi + 0x28u);  // 0005A0D2 mov eax, [edi+0x28]
    Push(c, c.ebx);  // 0005A0D5 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 0005A0D6 mov ebx, [esp+0x18]
    Push(c, c.ebx);  // 0005A0DA push ebx
    Push(c, 0x1u);  // 0005A0DB push 0x01
    Push(c, c.eax);  // 0005A0DD push eax
    CallAt(c, R32(c.edi + 0x20u), 0x0005A0E1);  // 0005A0DE call [edi+0x20]
    c.esp = c.esp + 0xCu;  // 0005A0E1 add esp, 0x0C
    ua = c.eax;
    W32(c.esi + 0x28u, c.eax);  // 0005A0E6 mov [esi+0x28], eax
    if (ua == 0) {  // 0005A0E9 jnz 0x0005A107
        c.ecx = R32(c.esi + 0x24u);  // 0005A0EB mov ecx, [esi+0x24]
        c.edx = R32(c.edi + 0x28u);  // 0005A0EE mov edx, [edi+0x28]
        Push(c, c.ecx);  // 0005A0F1 push ecx
        Push(c, c.edx);  // 0005A0F2 push edx
        CallAt(c, R32(c.edi + 0x24u), 0x0005A0F6);  // 0005A0F3 call [edi+0x24]
        c.eax = R32(c.edi + 0x28u);  // 0005A0F6 mov eax, [edi+0x28]
        Push(c, c.esi);  // 0005A0F9 push esi
        Push(c, c.eax);  // 0005A0FA push eax
        CallAt(c, R32(c.edi + 0x24u), 0x0005A0FE);  // 0005A0FB call [edi+0x24]
        c.esp = c.esp + 0x10u;  // 0005A0FE add esp, 0x10
        c.ebx = Pop(c);  // 0005A101 pop ebx
        c.edi = Pop(c);  // 0005A102 pop edi
        c.eax = 0u;  // 0005A103 xor eax, eax
        c.esi = Pop(c);  // 0005A105 pop esi
        return Ret(c);  // 0005A106 ret
    }
    c.ecx = R32(c.esp + 0x14u);  // 0005A107 mov ecx, [esp+0x14]
    Push(c, 0x0u);  // 0005A10B push 0x00
    c.eax = c.eax + c.ebx;  // 0005A10D add eax, ebx
    Push(c, c.edi);  // 0005A10F push edi
    Push(c, c.esi);  // 0005A110 push esi
    W32(c.esi + 0x2Cu, c.eax);  // 0005A111 mov [esi+0x2C], eax
    W32(c.esi + 0x38u, c.ecx);  // 0005A114 mov [esi+0x38], ecx
    W32(c.esi, 0x0u);  // 0005A117 mov dword ptr [esi], 0x00
    CallAt(c, 0x0005A010, 0x0005A122);  // 0005A11D call 0x0005A010
    c.esp = c.esp + 0xCu;  // 0005A122 add esp, 0x0C
    c.ebx = Pop(c);  // 0005A125 pop ebx
    c.edi = Pop(c);  // 0005A126 pop edi
    c.eax = c.esi;  // 0005A127 mov eax, esi
    c.esi = Pop(c);  // 0005A129 pop esi
    return Ret(c);  // 0005A12A ret
}

// inflate_blocks_free (0005ACC0)
// zlib's inflate_blocks_free(s, z): the code length work area (BTREE, DTREE) or codes state (CODES) freed and the
// state reset as inflate_blocks_reset does (its check value started again into the stream's adler), then the window,
// the huft area and the state itself freed. Returns 0. The blocks state: +0x00 mode, +0x04 codes, +0x0C blens,
// +0x1C bitk, +0x20 bitb, +0x24 hufts, +0x28 window, +0x30 read, +0x34 write, +0x38 checkfn, +0x3C check
void inflate_blocks_free(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0005ACC0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0005ACC1 mov esi, [esp+0x08]
    c.eax = R32(c.esi);  // 0005ACC5 mov eax, [esi]
    ua = c.eax; ub = 0x4u;
    Push(c, c.edi);  // 0005ACCA push edi
    c.edi = R32(c.esp + 0x10u);  // 0005ACCB mov edi, [esp+0x10]
    if (ua != ub) {  // 0005ACCF jz 0x0005ACD6
        if (c.eax != 0x5u) goto loc_0005ACE4;  // 0005ACD4 jnz 0x0005ACE4
    }
    c.eax = R32(c.esi + 0xCu);  // 0005ACD6 mov eax, [esi+0x0C]
    c.ecx = R32(c.edi + 0x28u);  // 0005ACD9 mov ecx, [edi+0x28]
    Push(c, c.eax);  // 0005ACDC push eax
    Push(c, c.ecx);  // 0005ACDD push ecx
    CallAt(c, R32(c.edi + 0x24u), 0x0005ACE1);  // 0005ACDE call [edi+0x24]
    c.esp = c.esp + 0x8u;  // 0005ACE1 add esp, 0x08
loc_0005ACE4:
    if (R32(c.esi) == 0x6u) {  // 0005ACE7 jnz 0x0005ACF6
        c.edx = R32(c.esi + 0x4u);  // 0005ACE9 mov edx, [esi+0x04]
        Push(c, c.edi);  // 0005ACEC push edi
        Push(c, c.edx);  // 0005ACED push edx
        CallAt(c, 0x0005D170, 0x0005ACF3);  // 0005ACEE call 0x0005D170
        c.esp = c.esp + 0x8u;  // 0005ACF3 add esp, 0x08
    }
    c.eax = R32(c.esi + 0x28u);  // 0005ACF6 mov eax, [esi+0x28]
    c.ecx = 0u;  // 0005ACF9 xor ecx, ecx
    W32(c.esi + 0x34u, c.eax);  // 0005ACFB mov [esi+0x34], eax
    W32(c.esi + 0x30u, c.eax);  // 0005ACFE mov [esi+0x30], eax
    c.eax = R32(c.esi + 0x38u);  // 0005AD01 mov eax, [esi+0x38]
    ua = c.eax; ub = c.ecx;
    W32(c.esi, c.ecx);  // 0005AD06 mov [esi], ecx
    W32(c.esi + 0x1Cu, c.ecx);  // 0005AD08 mov [esi+0x1C], ecx
    W32(c.esi + 0x20u, c.ecx);  // 0005AD0B mov [esi+0x20], ecx
    if (ua != ub) {  // 0005AD0E jz 0x0005AD1E
        Push(c, c.ecx);  // 0005AD10 push ecx
        Push(c, c.ecx);  // 0005AD11 push ecx
        Push(c, c.ecx);  // 0005AD12 push ecx
        CallAt(c, c.eax, 0x0005AD15);  // 0005AD13 call eax
        W32(c.esi + 0x3Cu, c.eax);  // 0005AD15 mov [esi+0x3C], eax
        c.esp = c.esp + 0xCu;  // 0005AD18 add esp, 0x0C
        W32(c.edi + 0x30u, c.eax);  // 0005AD1B mov [edi+0x30], eax
    }
    c.eax = R32(c.esi + 0x28u);  // 0005AD1E mov eax, [esi+0x28]
    c.ecx = R32(c.edi + 0x28u);  // 0005AD21 mov ecx, [edi+0x28]
    Push(c, c.eax);  // 0005AD24 push eax
    Push(c, c.ecx);  // 0005AD25 push ecx
    CallAt(c, R32(c.edi + 0x24u), 0x0005AD29);  // 0005AD26 call [edi+0x24]
    c.edx = R32(c.esi + 0x24u);  // 0005AD29 mov edx, [esi+0x24]
    c.eax = R32(c.edi + 0x28u);  // 0005AD2C mov eax, [edi+0x28]
    Push(c, c.edx);  // 0005AD2F push edx
    Push(c, c.eax);  // 0005AD30 push eax
    CallAt(c, R32(c.edi + 0x24u), 0x0005AD34);  // 0005AD31 call [edi+0x24]
    c.ecx = R32(c.edi + 0x28u);  // 0005AD34 mov ecx, [edi+0x28]
    Push(c, c.esi);  // 0005AD37 push esi
    Push(c, c.ecx);  // 0005AD38 push ecx
    CallAt(c, R32(c.edi + 0x24u), 0x0005AD3C);  // 0005AD39 call [edi+0x24]
    c.esp = c.esp + 0x18u;  // 0005AD3C add esp, 0x18
    c.edi = Pop(c);  // 0005AD3F pop edi
    c.eax = 0u;  // 0005AD40 xor eax, eax
    c.esi = Pop(c);  // 0005AD42 pop esi
    return Ret(c);  // 0005AD43 ret
}

// zcalloc (0005AF00): (opaque, items, size): malloc of items * size
void zcalloc(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0005AF00 mov eax, [esp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.esp + 0xCu)));  // 0005AF04 imul eax, [esp+0x0C]
    Push(c, c.eax);  // 0005AF09 push eax
    CallAt(c, 0x001F0D14, 0x0005AF0F);  // 0005AF0A call 0x001F0D14
    c.esp = c.esp + 0x4u;  // 0005AF0F add esp, 0x04
    return Ret(c);  // 0005AF12 ret
}

// zcfree (0005AF20)
// zcfree(opaque, ptr): the C library's free (0x1f0c69) of ptr; eax what it returns, ecx its argument slot popped
void zcfree(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0005AF20 mov eax, [esp+0x08]
    Push(c, c.eax);  // 0005AF24 push eax
    CallAt(c, 0x001F0C69, 0x0005AF2A);  // 0005AF25 call 0x001F0C69
    c.ecx = Pop(c);  // 0005AF2A pop ecx
    return Ret(c);  // 0005AF2B ret
}

// gen_bitlen (0005B080)
// zlib's gen_bitlen(s, desc): the bit lengths of the tree from the heap built by build_tree, capped at max_length
// (the overflowing codes moved down to lengths still free, then the lengths given out again by frequency); bl_count
// counted and opt_len and static_len (with the static tree) added up. eax: the state (the game's callers read no other
// register it leaves)
void gen_bitlen(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x20u;  // 0005B080 sub esp, 0x20
    c.edx = R32(c.ecx + 0x4u);  // 0005B083 mov edx, [ecx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 0005B086 mov [esp+0x14], edx
    Push(c, c.ebx);  // 0005B08A push ebx
    c.ebx = R32(c.ecx);  // 0005B08B mov ebx, [ecx]
    c.ecx = R32(c.ecx + 0x8u);  // 0005B08D mov ecx, [ecx+0x08]
    c.edx = R32(c.ecx + 0x4u);  // 0005B090 mov edx, [ecx+0x04]
    W32(c.esp + 0x20u, c.edx);  // 0005B093 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x8u);  // 0005B097 mov edx, [ecx+0x08]
    W32(c.esp + 0x1Cu, c.edx);  // 0005B09A mov [esp+0x1C], edx
    c.edx = 0u;  // 0005B09E xor edx, edx
    Push(c, c.ebp);  // 0005B0A0 push ebp
    c.ebp = R32(c.ecx);  // 0005B0A1 mov ebp, [ecx]
    Push(c, c.esi);  // 0005B0A3 push esi
    c.esi = R32(c.ecx + 0x10u);  // 0005B0A4 mov esi, [ecx+0x10]
    W32(c.eax + 0xB34u, c.edx);  // 0005B0A7 mov [eax+0xB34], edx
    W32(c.eax + 0xB38u, c.edx);  // 0005B0AD mov [eax+0xB38], edx
    W32(c.eax + 0xB3Cu, c.edx);  // 0005B0B3 mov [eax+0xB3C], edx
    W32(c.eax + 0xB40u, c.edx);  // 0005B0B9 mov [eax+0xB40], edx
    W32(c.eax + 0xB44u, c.edx);  // 0005B0BF mov [eax+0xB44], edx
    W32(c.eax + 0xB48u, c.edx);  // 0005B0C5 mov [eax+0xB48], edx
    W32(c.eax + 0xB4Cu, c.edx);  // 0005B0CB mov [eax+0xB4C], edx
    W32(c.eax + 0xB50u, c.edx);  // 0005B0D1 mov [eax+0xB50], edx
    c.edx = R32(c.eax + 0x144Cu);  // 0005B0D7 mov edx, [eax+0x144C]
    c.edx = R32(c.eax + c.edx * 4 + 0xB54u);  // 0005B0DD mov edx, [eax+edx*4+0xB54]
    c.ecx = 0u;  // 0005B0E4 xor ecx, ecx
    Push(c, c.edi);  // 0005B0E6 push edi
    W16(c.ebx + c.edx * 4 + 0x2u, uint16_t((c.ecx & 0xFFFF)));  // 0005B0E7 mov word ptr [ebx+edx*4+0x02], cx
    c.edi = R32(c.eax + 0x144Cu);  // 0005B0EC mov edi, [eax+0x144C]
    c.edi = c.edi + 1u;  // 0005B0F2 inc edi
    ua = c.edi; ub = 0x23Du;
    W32(c.esp + 0x1Cu, c.esi);  // 0005B0F9 mov [esp+0x1C], esi
    W32(c.esp + 0x18u, c.ecx);  // 0005B0FD mov [esp+0x18], ecx
    if (int32_t(ua) >= int32_t(ub)) goto loc_0005B2AB;  // 0005B101 jnl 0x0005B2AB
    c.ecx = c.eax + c.edi * 4 + 0xB54u;  // 0005B107 lea ecx, [eax+edi*4+0xB54]
    W32(c.esp + 0x14u, c.ecx);  // 0005B10E mov [esp+0x14], ecx
    c.ecx = 0x23Du;  // 0005B112 mov ecx, 0x23D
    c.ecx = c.ecx - c.edi;  // 0005B117 sub ecx, edi
    c.edi = c.edi + c.ecx;  // 0005B119 add edi, ecx
    W32(c.esp + 0x20u, c.ecx);  // 0005B11B mov [esp+0x20], ecx
    W32(c.esp + 0x10u, c.edi);  // 0005B11F mov [esp+0x10], edi
    goto loc_0005B130;  // 0005B123 jmp 0x0005B130
loc_0005B125:
    c.esi = R32(c.esp + 0x1Cu);  // 0005B125 mov esi, [esp+0x1C]
    // 0005B129 lea esp, [esp] (filler)
loc_0005B130:
    c.edx = R32(c.esp + 0x14u);  // 0005B130 mov edx, [esp+0x14]
    c.edx = R32(c.edx);  // 0005B134 mov edx, [edx]
    c.ecx = uint32_t(R16(c.ebx + c.edx * 4 + 0x2u));  // 0005B136 movzx ecx, word ptr [ebx+edx*4+0x02]
    c.ecx = uint32_t(R16(c.ebx + c.ecx * 4 + 0x2u));  // 0005B13B movzx ecx, word ptr [ebx+ecx*4+0x02]
    c.ecx = c.ecx + 1u;  // 0005B140 inc ecx
    if (int32_t(c.ecx) > int32_t(c.esi)) {  // 0005B143 jle 0x0005B14B
        c.ecx = c.esi;  // 0005B145 mov ecx, esi
        W32(c.esp + 0x18u, R32(c.esp + 0x18u) + 1u);  // 0005B147 inc [esp+0x18]
    }
    ua = c.edx; ub = R32(c.esp + 0x24u);
    W16(c.ebx + c.edx * 4 + 0x2u, uint16_t((c.ecx & 0xFFFF)));  // 0005B14F mov word ptr [ebx+edx*4+0x02], cx
    if (int32_t(ua) <= int32_t(ub)) {  // 0005B154 jnle 0x0005B1A2
        c.edi = R32(c.esp + 0x28u);  // 0005B156 mov edi, [esp+0x28]
        W16(c.eax + c.ecx * 2 + 0xB34u, uint16_t(uint32_t(R16(c.eax + c.ecx * 2 + 0xB34u)) + 1u));  // 0005B15A inc word ptr [eax+ecx*2+0xB34]
        c.esi = 0u;  // 0005B162 xor esi, esi
        if (int32_t(c.edx) >= int32_t(c.edi)) {  // 0005B166 jl 0x0005B173
            c.esi = c.edx;  // 0005B168 mov esi, edx
            c.esi = c.esi - c.edi;  // 0005B16A sub esi, edi
            c.edi = R32(c.esp + 0x2Cu);  // 0005B16C mov edi, [esp+0x2C]
            c.esi = R32(c.edi + c.esi * 4);  // 0005B170 mov esi, [edi+esi*4]
        }
        c.edi = uint32_t(R16(c.ebx + c.edx * 4));  // 0005B173 movzx edi, word ptr [ebx+edx*4]
        c.ecx = c.ecx + c.esi;  // 0005B177 add ecx, esi
        c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(c.edi));  // 0005B179 imul ecx, edi
        W32(c.eax + 0x16A0u, R32(c.eax + 0x16A0u) + c.ecx);  // 0005B17C add [eax+0x16A0], ecx
        if (c.ebp != 0) {  // 0005B184 jz 0x0005B19E
            c.edx = uint32_t(R16(c.ebp + c.edx * 4 + 0x2u));  // 0005B186 movzx edx, word ptr [ebp+edx*4+0x02]
            c.ecx = R32(c.eax + 0x16A4u);  // 0005B18B mov ecx, [eax+0x16A4]
            c.edx = c.edx + c.esi;  // 0005B191 add edx, esi
            c.edx = uint32_t(uint32_t(c.edx) * uint32_t(c.edi));  // 0005B193 imul edx, edi
            c.ecx = c.ecx + c.edx;  // 0005B196 add ecx, edx
            W32(c.eax + 0x16A4u, c.ecx);  // 0005B198 mov [eax+0x16A4], ecx
        }
        c.edi = R32(c.esp + 0x10u);  // 0005B19E mov edi, [esp+0x10]
    }
    c.edx = R32(c.esp + 0x14u);  // 0005B1A2 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0005B1A6 mov ecx, [esp+0x20]
    c.edx = c.edx + 0x4u;  // 0005B1AA add edx, 0x04
    c.ecx = c.ecx - 1u;  // 0005B1AD dec ecx
    ua = c.ecx;
    W32(c.esp + 0x14u, c.edx);  // 0005B1AE mov [esp+0x14], edx
    W32(c.esp + 0x20u, c.ecx);  // 0005B1B2 mov [esp+0x20], ecx
    if (ua != 0) goto loc_0005B125;  // 0005B1B6 jnz 0x0005B125
    c.ebp = R32(c.esp + 0x18u);  // 0005B1BC mov ebp, [esp+0x18]
    if (c.ebp == 0) goto loc_0005B2AB;  // 0005B1C2 jz 0x0005B2AB
    c.ecx = R32(c.esp + 0x1Cu);  // 0005B1C8 mov ecx, [esp+0x1C]
    c.edx = c.ecx - 0x1u;  // 0005B1CC lea edx, [ecx-0x01]
    W32(c.esp + 0x2Cu, c.edx);  // 0005B1CF mov [esp+0x2C], edx
    c.esi = c.eax + c.ecx * 2 + 0xB34u;  // 0005B1D3 lea esi, [eax+ecx*2+0xB34]
    // 0005B1DA lea ebx, [ebx] (filler)
loc_0005B1E0:
    c.ecx = R32(c.esp + 0x2Cu);  // 0005B1E0 mov ecx, [esp+0x2C]
    ua = uint32_t(R16(c.eax + c.ecx * 2 + 0xB34u)); ub = 0x0u;
    c.edx = c.eax + c.ecx * 2 + 0xB34u;  // 0005B1ED lea edx, [eax+ecx*2+0xB34]
    if (ua != ub) goto loc_0005B200;  // 0005B1F4 jnz 0x0005B200
loc_0005B1F6:
    c.edx = c.edx - 0x2u;  // 0005B1F6 sub edx, 0x02
    c.ecx = c.ecx - 1u;  // 0005B1F9 dec ecx
    if (uint32_t(R16(c.edx)) == 0x0u) goto loc_0005B1F6;  // 0005B1FE jz 0x0005B1F6
loc_0005B200:
    W16(c.eax + c.ecx * 2 + 0xB34u, uint16_t(uint32_t(R16(c.eax + c.ecx * 2 + 0xB34u)) - 1u));  // 0005B200 dec word ptr [eax+ecx*2+0xB34]
    W16(c.eax + c.ecx * 2 + 0xB36u, uint16_t(uint32_t(R16(c.eax + c.ecx * 2 + 0xB36u)) + 0x2u));  // 0005B208 add word ptr [eax+ecx*2+0xB36], 0x02
    W16(c.esi, uint16_t(uint32_t(R16(c.esi)) - 1u));  // 0005B211 dec word ptr [esi]
    c.ebp = c.ebp - 0x2u;  // 0005B214 sub ebp, 0x02
    if (int32_t(c.ebp) > 0) goto loc_0005B1E0;  // 0005B219 jnle 0x0005B1E0
    c.edx = R32(c.esp + 0x1Cu);  // 0005B21B mov edx, [esp+0x1C]
    if (c.edx == 0) goto loc_0005B2AB;  // 0005B221 jz 0x0005B2AB
    W32(c.esp + 0x20u, c.esi);  // 0005B227 mov [esp+0x20], esi
    goto loc_0005B230;  // 0005B22B jmp 0x0005B230
loc_0005B230:
    c.esi = uint32_t(R16(c.esi));  // 0005B230 movzx esi, word ptr [esi]
    ua = c.esi;
    W32(c.esp + 0x1Cu, c.esi);  // 0005B235 mov [esp+0x1C], esi
    if (ua == 0) goto loc_0005B29B;  // 0005B239 jz 0x0005B29B
    c.ebp = c.eax + c.edi * 4 + 0xB54u;  // 0005B23B lea ebp, [eax+edi*4+0xB54]
loc_0005B242:
    c.edi = R32(c.esp + 0x10u);  // 0005B242 mov edi, [esp+0x10]
    c.ecx = R32(c.ebp - 0x4u);  // 0005B246 mov ecx, [ebp-0x04]
    c.edi = c.edi - 1u;  // 0005B249 dec edi
    c.ebp = c.ebp - 0x4u;  // 0005B24A sub ebp, 0x04
    W32(c.esp + 0x10u, c.edi);  // 0005B24D mov [esp+0x10], edi
    ua = c.ecx; ub = R32(c.esp + 0x24u);
    W32(c.esp + 0x2Cu, c.ebp);  // 0005B255 mov [esp+0x2C], ebp
    if (int32_t(ua) <= int32_t(ub)) {  // 0005B259 jnle 0x0005B293
        c.edi = uint32_t(R16(c.ebx + c.ecx * 4 + 0x2u));  // 0005B25B movzx edi, word ptr [ebx+ecx*4+0x02]
        ua = c.edi; ub = c.edx;
        c.esi = c.ebx + c.ecx * 4 + 0x2u;  // 0005B262 lea esi, [ebx+ecx*4+0x02]
        if (ua != ub) {  // 0005B266 jz 0x0005B288
            c.ecx = uint32_t(R16(c.ebx + c.ecx * 4));  // 0005B268 movzx ecx, word ptr [ebx+ecx*4]
            c.ebp = c.edx;  // 0005B26C mov ebp, edx
            c.ebp = c.ebp - c.edi;  // 0005B26E sub ebp, edi
            c.ebp = uint32_t(uint32_t(c.ebp) * uint32_t(c.ecx));  // 0005B270 imul ebp, ecx
            c.ecx = R32(c.eax + 0x16A0u);  // 0005B273 mov ecx, [eax+0x16A0]
            c.ecx = c.ecx + c.ebp;  // 0005B279 add ecx, ebp
            c.ebp = R32(c.esp + 0x2Cu);  // 0005B27B mov ebp, [esp+0x2C]
            W32(c.eax + 0x16A0u, c.ecx);  // 0005B27F mov [eax+0x16A0], ecx
            W16(c.esi, uint16_t((c.edx & 0xFFFF)));  // 0005B285 mov word ptr [esi], dx
        }
        c.ecx = R32(c.esp + 0x1Cu);  // 0005B288 mov ecx, [esp+0x1C]
        c.ecx = c.ecx - 1u;  // 0005B28C dec ecx
        W32(c.esp + 0x1Cu, c.ecx);  // 0005B28D mov [esp+0x1C], ecx
        c.esi = c.ecx;  // 0005B291 mov esi, ecx
    }
    if (c.esi != 0) goto loc_0005B242;  // 0005B295 jnz 0x0005B242
    c.edi = R32(c.esp + 0x10u);  // 0005B297 mov edi, [esp+0x10]
loc_0005B29B:
    c.esi = R32(c.esp + 0x20u);  // 0005B29B mov esi, [esp+0x20]
    c.edx = c.edx - 1u;  // 0005B29F dec edx
    c.esi = c.esi - 0x2u;  // 0005B2A0 sub esi, 0x02
    ua = c.edx;
    W32(c.esp + 0x20u, c.esi);  // 0005B2A5 mov [esp+0x20], esi
    if (ua != 0) goto loc_0005B230;  // 0005B2A9 jnz 0x0005B230
loc_0005B2AB:
    c.edi = Pop(c);  // 0005B2AB pop edi
    c.esi = Pop(c);  // 0005B2AC pop esi
    c.ebp = Pop(c);  // 0005B2AD pop ebp
    c.ebx = Pop(c);  // 0005B2AE pop ebx
    c.esp = c.esp + 0x20u;  // 0005B2AF add esp, 0x20
    return Ret(c);  // 0005B2B2 ret
}

// send_all_trees (0005B8B0)
// zlib's send_all_trees(s, lcodes, dcodes, blcodes): the dynamic block's header: the code counts (5, 5 and 4 bits),
// the bit length codes' lengths in bl_order (3 bits each), then both trees sent in bit length codes (send_tree
// 0x5b3a0). The game spills dcodes into blcodes' argument slot (e+0xC) whenever one of the counts fills the bit buffer
void send_all_trees(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.eax + 0x16B4u);  // 0005B8B0 mov ecx, [eax+0x16B4]
    ua = c.ecx; ub = 0xBu;
    Push(c, c.ebx);  // 0005B8B9 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 0005B8BA mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 0005B8BE push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0005B8BF mov ebp, [esp+0x14]
    Push(c, c.esi);  // 0005B8C3 push esi
    Push(c, c.edi);  // 0005B8C4 push edi
    if (int32_t(ua) > int32_t(ub)) {  // 0005B8C5 jle 0x0005B92E
        c.esi = R32(c.esp + 0x14u);  // 0005B8C7 mov esi, [esp+0x14]
        c.esi = c.esi + 0xFFFFFEFFu;  // 0005B8CB add esi, 0xFFFFFEFF
        c.edx = c.esi;  // 0005B8D1 mov edx, esi
        c.edx = c.edx << (c.ecx & 31);  // 0005B8D3 shl edx, cl
        c.ecx = R32(c.eax + 0x14u);  // 0005B8D5 mov ecx, [eax+0x14]
        W32(c.esp + 0x1Cu, c.ebx);  // 0005B8D8 mov [esp+0x1C], ebx
        W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005B8DC or word ptr [eax+0x16B0], dx
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B0u)));  // 0005B8E3 mov bl, byte ptr [eax+0x16B0]
        c.edx = R32(c.eax + 0x8u);  // 0005B8E9 mov edx, [eax+0x08]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005B8EC mov byte ptr [ecx+edx*1], bl
        c.edx = R32(c.eax + 0x14u);  // 0005B8EF mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B1u)));  // 0005B8F2 mov bl, byte ptr [eax+0x16B1]
        c.edx = c.edx + 1u;  // 0005B8F8 inc edx
        W32(c.eax + 0x14u, c.edx);  // 0005B8F9 mov [eax+0x14], edx
        c.ecx = c.edx;  // 0005B8FC mov ecx, edx
        c.edx = R32(c.eax + 0x8u);  // 0005B8FE mov edx, [eax+0x08]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005B901 mov byte ptr [ecx+edx*1], bl
        c.ecx = R32(c.eax + 0x14u);  // 0005B904 mov ecx, [eax+0x14]
        c.edx = R32(c.eax + 0x16B4u);  // 0005B907 mov edx, [eax+0x16B4]
        c.ebx = R32(c.esp + 0x1Cu);  // 0005B90D mov ebx, [esp+0x1C]
        c.ecx = c.ecx + 1u;  // 0005B911 inc ecx
        W32(c.eax + 0x14u, c.ecx);  // 0005B912 mov [eax+0x14], ecx
        SetLow8(c.ecx, 0x10u);  // 0005B915 mov cl, 0x10
        SetLow8(c.ecx, (c.ecx & 0xFF) - (c.edx & 0xFF));  // 0005B917 sub cl, dl
        SetLow16(c.esi, (c.esi & 0xFFFF) >> (c.ecx & 31));  // 0005B919 shr si, cl
        c.edx = c.edx + 0xFFFFFFF5u;  // 0005B91C add edx, 0xFFFFFFF5
        W32(c.eax + 0x16B4u, c.edx);  // 0005B91F mov [eax+0x16B4], edx
        W16(c.eax + 0x16B0u, uint16_t((c.esi & 0xFFFF)));  // 0005B925 mov word ptr [eax+0x16B0], si
        goto loc_0005B94A;  // 0005B92C jmp 0x0005B94A
    }
    c.edx = R32(c.esp + 0x14u);  // 0005B92E mov edx, [esp+0x14]
    c.edx = c.edx + 0xFFFFFEFFu;  // 0005B932 add edx, 0xFFFFFEFF
    c.edx = c.edx << (c.ecx & 31);  // 0005B938 shl edx, cl
    W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005B93A or word ptr [eax+0x16B0], dx
    c.ecx = c.ecx + 0x5u;  // 0005B941 add ecx, 0x05
    W32(c.eax + 0x16B4u, c.ecx);  // 0005B944 mov [eax+0x16B4], ecx
loc_0005B94A:
    c.ecx = R32(c.eax + 0x16B4u);  // 0005B94A mov ecx, [eax+0x16B4]
    if (int32_t(c.ecx) > int32_t(0xBu)) {  // 0005B953 jle 0x0005B9B5
        c.esi = c.ebx - 0x1u;  // 0005B955 lea esi, [ebx-0x01]
        c.edx = c.esi;  // 0005B958 mov edx, esi
        c.edx = c.edx << (c.ecx & 31);  // 0005B95A shl edx, cl
        c.ecx = R32(c.eax + 0x14u);  // 0005B95C mov ecx, [eax+0x14]
        W32(c.esp + 0x1Cu, c.ebx);  // 0005B95F mov [esp+0x1C], ebx
        W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005B963 or word ptr [eax+0x16B0], dx
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B0u)));  // 0005B96A mov bl, byte ptr [eax+0x16B0]
        c.edx = R32(c.eax + 0x8u);  // 0005B970 mov edx, [eax+0x08]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005B973 mov byte ptr [ecx+edx*1], bl
        c.edx = R32(c.eax + 0x14u);  // 0005B976 mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B1u)));  // 0005B979 mov bl, byte ptr [eax+0x16B1]
        c.edx = c.edx + 1u;  // 0005B97F inc edx
        W32(c.eax + 0x14u, c.edx);  // 0005B980 mov [eax+0x14], edx
        c.ecx = c.edx;  // 0005B983 mov ecx, edx
        c.edx = R32(c.eax + 0x8u);  // 0005B985 mov edx, [eax+0x08]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005B988 mov byte ptr [ecx+edx*1], bl
        c.ecx = R32(c.eax + 0x14u);  // 0005B98B mov ecx, [eax+0x14]
        c.edx = R32(c.eax + 0x16B4u);  // 0005B98E mov edx, [eax+0x16B4]
        c.ebx = R32(c.esp + 0x1Cu);  // 0005B994 mov ebx, [esp+0x1C]
        c.ecx = c.ecx + 1u;  // 0005B998 inc ecx
        W32(c.eax + 0x14u, c.ecx);  // 0005B999 mov [eax+0x14], ecx
        SetLow8(c.ecx, 0x10u);  // 0005B99C mov cl, 0x10
        SetLow8(c.ecx, (c.ecx & 0xFF) - (c.edx & 0xFF));  // 0005B99E sub cl, dl
        SetLow16(c.esi, (c.esi & 0xFFFF) >> (c.ecx & 31));  // 0005B9A0 shr si, cl
        c.edx = c.edx + 0xFFFFFFF5u;  // 0005B9A3 add edx, 0xFFFFFFF5
        W32(c.eax + 0x16B4u, c.edx);  // 0005B9A6 mov [eax+0x16B4], edx
        W16(c.eax + 0x16B0u, uint16_t((c.esi & 0xFFFF)));  // 0005B9AC mov word ptr [eax+0x16B0], si
        goto loc_0005B9CA;  // 0005B9B3 jmp 0x0005B9CA
    }
    c.edx = c.ebx - 0x1u;  // 0005B9B5 lea edx, [ebx-0x01]
    c.edx = c.edx << (c.ecx & 31);  // 0005B9B8 shl edx, cl
    W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005B9BA or word ptr [eax+0x16B0], dx
    c.ecx = c.ecx + 0x5u;  // 0005B9C1 add ecx, 0x05
    W32(c.eax + 0x16B4u, c.ecx);  // 0005B9C4 mov [eax+0x16B4], ecx
loc_0005B9CA:
    c.ecx = R32(c.eax + 0x16B4u);  // 0005B9CA mov ecx, [eax+0x16B4]
    if (int32_t(c.ecx) > int32_t(0xCu)) {  // 0005B9D3 jle 0x0005BA35
        c.esi = c.ebp - 0x4u;  // 0005B9D5 lea esi, [ebp-0x04]
        c.edx = c.esi;  // 0005B9D8 mov edx, esi
        c.edx = c.edx << (c.ecx & 31);  // 0005B9DA shl edx, cl
        c.ecx = R32(c.eax + 0x14u);  // 0005B9DC mov ecx, [eax+0x14]
        W32(c.esp + 0x1Cu, c.ebx);  // 0005B9DF mov [esp+0x1C], ebx
        W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005B9E3 or word ptr [eax+0x16B0], dx
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B0u)));  // 0005B9EA mov bl, byte ptr [eax+0x16B0]
        c.edx = R32(c.eax + 0x8u);  // 0005B9F0 mov edx, [eax+0x08]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005B9F3 mov byte ptr [ecx+edx*1], bl
        c.edx = R32(c.eax + 0x14u);  // 0005B9F6 mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B1u)));  // 0005B9F9 mov bl, byte ptr [eax+0x16B1]
        c.edx = c.edx + 1u;  // 0005B9FF inc edx
        W32(c.eax + 0x14u, c.edx);  // 0005BA00 mov [eax+0x14], edx
        c.ecx = c.edx;  // 0005BA03 mov ecx, edx
        c.edx = R32(c.eax + 0x8u);  // 0005BA05 mov edx, [eax+0x08]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005BA08 mov byte ptr [ecx+edx*1], bl
        c.ecx = R32(c.eax + 0x14u);  // 0005BA0B mov ecx, [eax+0x14]
        c.edx = R32(c.eax + 0x16B4u);  // 0005BA0E mov edx, [eax+0x16B4]
        c.ebx = R32(c.esp + 0x1Cu);  // 0005BA14 mov ebx, [esp+0x1C]
        c.ecx = c.ecx + 1u;  // 0005BA18 inc ecx
        W32(c.eax + 0x14u, c.ecx);  // 0005BA19 mov [eax+0x14], ecx
        SetLow8(c.ecx, 0x10u);  // 0005BA1C mov cl, 0x10
        SetLow8(c.ecx, (c.ecx & 0xFF) - (c.edx & 0xFF));  // 0005BA1E sub cl, dl
        SetLow16(c.esi, (c.esi & 0xFFFF) >> (c.ecx & 31));  // 0005BA20 shr si, cl
        c.edx = c.edx + 0xFFFFFFF4u;  // 0005BA23 add edx, 0xFFFFFFF4
        W32(c.eax + 0x16B4u, c.edx);  // 0005BA26 mov [eax+0x16B4], edx
        W16(c.eax + 0x16B0u, uint16_t((c.esi & 0xFFFF)));  // 0005BA2C mov word ptr [eax+0x16B0], si
        goto loc_0005BA4A;  // 0005BA33 jmp 0x0005BA4A
    }
    c.edx = c.ebp - 0x4u;  // 0005BA35 lea edx, [ebp-0x04]
    c.edx = c.edx << (c.ecx & 31);  // 0005BA38 shl edx, cl
    W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005BA3A or word ptr [eax+0x16B0], dx
    c.ecx = c.ecx + 0x4u;  // 0005BA41 add ecx, 0x04
    W32(c.eax + 0x16B4u, c.ecx);  // 0005BA44 mov [eax+0x16B4], ecx
loc_0005BA4A:
    c.edi = 0u;  // 0005BA4A xor edi, edi
    if (int32_t(c.ebp) <= 0) goto loc_0005BAF7;  // 0005BA4E jle 0x0005BAF7
    goto loc_0005BA60;  // 0005BA54 jmp 0x0005BA60
loc_0005BA60:
    c.ecx = R32(c.eax + 0x16B4u);  // 0005BA60 mov ecx, [eax+0x16B4]
    ua = c.ecx; ub = 0xDu;
    c.edx = uint32_t(R8(c.edi + 0x7BB574u));  // 0005BA69 movzx edx, byte ptr [edi+0x7BB574]
    if (int32_t(ua) > int32_t(ub)) {  // 0005BA70 jle 0x0005BACF
        c.esi = uint32_t(R16(c.eax + c.edx * 4 + 0xA76u));  // 0005BA72 movzx esi, word ptr [eax+edx*4+0xA76]
        c.edx = c.esi;  // 0005BA7A mov edx, esi
        c.edx = c.edx << (c.ecx & 31);  // 0005BA7C shl edx, cl
        c.ecx = R32(c.eax + 0x14u);  // 0005BA7E mov ecx, [eax+0x14]
        W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005BA81 or word ptr [eax+0x16B0], dx
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B0u)));  // 0005BA88 mov bl, byte ptr [eax+0x16B0]
        c.edx = R32(c.eax + 0x8u);  // 0005BA8E mov edx, [eax+0x08]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005BA91 mov byte ptr [ecx+edx*1], bl
        c.edx = R32(c.eax + 0x14u);  // 0005BA94 mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B1u)));  // 0005BA97 mov bl, byte ptr [eax+0x16B1]
        c.edx = c.edx + 1u;  // 0005BA9D inc edx
        W32(c.eax + 0x14u, c.edx);  // 0005BA9E mov [eax+0x14], edx
        c.ecx = c.edx;  // 0005BAA1 mov ecx, edx
        c.edx = R32(c.eax + 0x8u);  // 0005BAA3 mov edx, [eax+0x08]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005BAA6 mov byte ptr [ecx+edx*1], bl
        c.ecx = R32(c.eax + 0x14u);  // 0005BAA9 mov ecx, [eax+0x14]
        c.edx = R32(c.eax + 0x16B4u);  // 0005BAAC mov edx, [eax+0x16B4]
        c.ecx = c.ecx + 1u;  // 0005BAB2 inc ecx
        W32(c.eax + 0x14u, c.ecx);  // 0005BAB3 mov [eax+0x14], ecx
        SetLow8(c.ecx, 0x10u);  // 0005BAB6 mov cl, 0x10
        SetLow8(c.ecx, (c.ecx & 0xFF) - (c.edx & 0xFF));  // 0005BAB8 sub cl, dl
        SetLow16(c.esi, (c.esi & 0xFFFF) >> (c.ecx & 31));  // 0005BABA shr si, cl
        c.edx = c.edx + 0xFFFFFFF3u;  // 0005BABD add edx, 0xFFFFFFF3
        W32(c.eax + 0x16B4u, c.edx);  // 0005BAC0 mov [eax+0x16B4], edx
        W16(c.eax + 0x16B0u, uint16_t((c.esi & 0xFFFF)));  // 0005BAC6 mov word ptr [eax+0x16B0], si
        goto loc_0005BAEA;  // 0005BACD jmp 0x0005BAEA
    }
    SetLow16(c.edx, uint32_t(R16(c.eax + c.edx * 4 + 0xA76u)));  // 0005BACF mov dx, word ptr [eax+edx*4+0xA76]
    SetLow16(c.edx, (c.edx & 0xFFFF) << (c.ecx & 31));  // 0005BAD7 shl dx, cl
    W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005BADA or word ptr [eax+0x16B0], dx
    c.ecx = c.ecx + 0x3u;  // 0005BAE1 add ecx, 0x03
    W32(c.eax + 0x16B4u, c.ecx);  // 0005BAE4 mov [eax+0x16B4], ecx
loc_0005BAEA:
    c.edi = c.edi + 1u;  // 0005BAEA inc edi
    if (int32_t(c.edi) < int32_t(c.ebp)) goto loc_0005BA60;  // 0005BAED jl 0x0005BA60
    c.ebx = R32(c.esp + 0x18u);  // 0005BAF3 mov ebx, [esp+0x18]
loc_0005BAF7:
    c.ecx = R32(c.esp + 0x14u);  // 0005BAF7 mov ecx, [esp+0x14]
    c.ecx = c.ecx - 1u;  // 0005BAFB dec ecx
    Push(c, c.ecx);  // 0005BAFC push ecx
    c.ecx = c.eax + 0x8Cu;  // 0005BAFD lea ecx, [eax+0x8C]
    CallAt(c, 0x0005B3A0, 0x0005BB08);  // 0005BB03 call 0x0005B3A0
    c.ebx = c.ebx - 1u;  // 0005BB08 dec ebx
    Push(c, c.ebx);  // 0005BB09 push ebx
    c.ecx = c.eax + 0x980u;  // 0005BB0A lea ecx, [eax+0x980]
    CallAt(c, 0x0005B3A0, 0x0005BB15);  // 0005BB10 call 0x0005B3A0
    c.esp = c.esp + 0x8u;  // 0005BB15 add esp, 0x08
    c.edi = Pop(c);  // 0005BB18 pop edi
    c.esi = Pop(c);  // 0005BB19 pop esi
    c.ebp = Pop(c);  // 0005BB1A pop ebp
    c.ebx = Pop(c);  // 0005BB1B pop ebx
    return Ret(c);  // 0005BB1C ret
}

// compress_block (0005BBD0)
// zlib's compress_block(s, ltree, dtree): the block's symbols from the literal and distance buffers sent with the
// trees (a literal as its code; a match as its length code and extra bits, then its distance code and extra bits),
// then the end-of-block code, whose length is kept as last_eob_len. eax: the state; ecx and edx as the end-of-block
// code's send leaves them
void compress_block(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.eax + 0x1698u);  // 0005BBD0 mov edx, [eax+0x1698]
    c.esp = c.esp - 0xCu;  // 0005BBD6 sub esp, 0x0C
    Push(c, c.ebx);  // 0005BBD9 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 0005BBDA mov ebx, [esp+0x14]
    Push(c, c.ebp);  // 0005BBDE push ebp
    Push(c, c.esi);  // 0005BBDF push esi
    c.ecx = 0u;  // 0005BBE0 xor ecx, ecx
    ua = c.edx;
    Push(c, c.edi);  // 0005BBE4 push edi
    if (ua == 0) goto loc_0005BF31;  // 0005BBE5 jz 0x0005BF31
    goto loc_0005BBF0;  // 0005BBEB jmp 0x0005BBF0
loc_0005BBF0:
    c.edx = R32(c.eax + 0x169Cu);  // 0005BBF0 mov edx, [eax+0x169C]
    c.ebp = uint32_t(R16(c.edx + c.ecx * 2));  // 0005BBF6 movzx ebp, word ptr [edx+ecx*2]
    c.edx = R32(c.eax + 0x1690u);  // 0005BBFA mov edx, [eax+0x1690]
    c.esi = uint32_t(R8(c.ecx + c.edx * 1));  // 0005BC00 movzx esi, byte ptr [ecx+edx*1]
    c.ecx = c.ecx + 1u;  // 0005BC04 inc ecx
    ua = c.ebp;
    W32(c.esp + 0x18u, c.ecx);  // 0005BC07 mov [esp+0x18], ecx
    c.ecx = R32(c.eax + 0x16B4u);  // 0005BC0B mov ecx, [eax+0x16B4]
    if (ua == 0) {  // 0005BC11 jnz 0x0005BC9B
        c.edi = uint32_t(R16(c.ebx + c.esi * 4 + 0x2u));  // 0005BC17 movzx edi, word ptr [ebx+esi*4+0x02]
        c.edx = 0x10u;  // 0005BC1C mov edx, 0x10
        c.edx = c.edx - c.edi;  // 0005BC21 sub edx, edi
        if (int32_t(c.ecx) > int32_t(c.edx)) {  // 0005BC25 jle 0x0005BC86
            c.esi = uint32_t(R16(c.ebx + c.esi * 4));  // 0005BC27 movzx esi, word ptr [ebx+esi*4]
            c.edx = c.esi;  // 0005BC2B mov edx, esi
            c.edx = c.edx << (c.ecx & 31);  // 0005BC2D shl edx, cl
            c.ecx = R32(c.eax + 0x8u);  // 0005BC2F mov ecx, [eax+0x08]
            W32(c.esp + 0x10u, c.ebx);  // 0005BC32 mov [esp+0x10], ebx
            W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005BC36 or word ptr [eax+0x16B0], dx
            c.edx = R32(c.eax + 0x14u);  // 0005BC3D mov edx, [eax+0x14]
            SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B0u)));  // 0005BC40 mov bl, byte ptr [eax+0x16B0]
            W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005BC46 mov byte ptr [ecx+edx*1], bl
            c.edx = R32(c.eax + 0x14u);  // 0005BC49 mov edx, [eax+0x14]
            SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B1u)));  // 0005BC4C mov bl, byte ptr [eax+0x16B1]
            c.edx = c.edx + 1u;  // 0005BC52 inc edx
            W32(c.eax + 0x14u, c.edx);  // 0005BC53 mov [eax+0x14], edx
            c.ecx = c.edx;  // 0005BC56 mov ecx, edx
            c.edx = R32(c.eax + 0x8u);  // 0005BC58 mov edx, [eax+0x08]
            W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005BC5B mov byte ptr [ecx+edx*1], bl
            c.ecx = R32(c.eax + 0x14u);  // 0005BC5E mov ecx, [eax+0x14]
            c.edx = R32(c.eax + 0x16B4u);  // 0005BC61 mov edx, [eax+0x16B4]
            c.ebx = R32(c.esp + 0x10u);  // 0005BC67 mov ebx, [esp+0x10]
            c.ecx = c.ecx + 1u;  // 0005BC6B inc ecx
            W32(c.eax + 0x14u, c.ecx);  // 0005BC6C mov [eax+0x14], ecx
            SetLow8(c.ecx, 0x10u);  // 0005BC6F mov cl, 0x10
            SetLow8(c.ecx, (c.ecx & 0xFF) - (c.edx & 0xFF));  // 0005BC71 sub cl, dl
            SetLow16(c.esi, (c.esi & 0xFFFF) >> (c.ecx & 31));  // 0005BC73 shr si, cl
            c.ecx = c.edx + c.edi * 1 - 0x10u;  // 0005BC76 lea ecx, [edx+edi*1-0x10]
            W16(c.eax + 0x16B0u, uint16_t((c.esi & 0xFFFF)));  // 0005BC7A mov word ptr [eax+0x16B0], si
            goto loc_0005BF1B;  // 0005BC81 jmp 0x0005BF1B
        }
        SetLow16(c.edx, uint32_t(R16(c.ebx + c.esi * 4)));  // 0005BC86 mov dx, word ptr [ebx+esi*4]
        SetLow16(c.edx, (c.edx & 0xFFFF) << (c.ecx & 31));  // 0005BC8A shl dx, cl
        W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005BC8D or word ptr [eax+0x16B0], dx
        c.ecx = c.ecx + c.edi;  // 0005BC94 add ecx, edi
        goto loc_0005BF1B;  // 0005BC96 jmp 0x0005BF1B
    }
    c.edx = uint32_t(R8(c.esi + 0x7BBC80u));  // 0005BC9B movzx edx, byte ptr [esi+0x7BBC80]
    c.edi = uint32_t(R16(c.ebx + c.edx * 4 + 0x406u));  // 0005BCA2 movzx edi, word ptr [ebx+edx*4+0x406]
    c.ebx = 0x10u;  // 0005BCAA mov ebx, 0x10
    c.ebx = c.ebx - c.edi;  // 0005BCAF sub ebx, edi
    ua = c.ecx; ub = c.ebx;
    W32(c.esp + 0x10u, c.edi);  // 0005BCB3 mov [esp+0x10], edi
    c.edi = R32(c.esp + 0x20u);  // 0005BCB7 mov edi, [esp+0x20]
    W32(c.esp + 0x14u, c.edx);  // 0005BCBB mov [esp+0x14], edx
    if (int32_t(ua) > int32_t(ub)) {  // 0005BCBF jle 0x0005BD27
        c.edi = uint32_t(R16(c.edi + c.edx * 4 + 0x404u));  // 0005BCC1 movzx edi, word ptr [edi+edx*4+0x404]
        c.edx = c.edi;  // 0005BCC9 mov edx, edi
        c.edx = c.edx << (c.ecx & 31);  // 0005BCCB shl edx, cl
        c.ecx = R32(c.eax + 0x8u);  // 0005BCCD mov ecx, [eax+0x08]
        W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005BCD0 or word ptr [eax+0x16B0], dx
        c.edx = R32(c.eax + 0x14u);  // 0005BCD7 mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B0u)));  // 0005BCDA mov bl, byte ptr [eax+0x16B0]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005BCE0 mov byte ptr [ecx+edx*1], bl
        c.edx = R32(c.eax + 0x14u);  // 0005BCE3 mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B1u)));  // 0005BCE6 mov bl, byte ptr [eax+0x16B1]
        c.edx = c.edx + 1u;  // 0005BCEC inc edx
        W32(c.eax + 0x14u, c.edx);  // 0005BCED mov [eax+0x14], edx
        c.ecx = c.edx;  // 0005BCF0 mov ecx, edx
        c.edx = R32(c.eax + 0x8u);  // 0005BCF2 mov edx, [eax+0x08]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005BCF5 mov byte ptr [ecx+edx*1], bl
        c.ecx = R32(c.eax + 0x14u);  // 0005BCF8 mov ecx, [eax+0x14]
        c.edx = R32(c.eax + 0x16B4u);  // 0005BCFB mov edx, [eax+0x16B4]
        c.ecx = c.ecx + 1u;  // 0005BD01 inc ecx
        W32(c.eax + 0x14u, c.ecx);  // 0005BD02 mov [eax+0x14], ecx
        SetLow8(c.ecx, 0x10u);  // 0005BD05 mov cl, 0x10
        SetLow8(c.ecx, (c.ecx & 0xFF) - (c.edx & 0xFF));  // 0005BD07 sub cl, dl
        SetLow16(c.edi, (c.edi & 0xFFFF) >> (c.ecx & 31));  // 0005BD09 shr di, cl
        c.ecx = R32(c.esp + 0x10u);  // 0005BD0C mov ecx, [esp+0x10]
        c.edx = c.edx + c.ecx * 1 - 0x10u;  // 0005BD10 lea edx, [edx+ecx*1-0x10]
        W32(c.eax + 0x16B4u, c.edx);  // 0005BD14 mov [eax+0x16B4], edx
        c.edx = R32(c.esp + 0x14u);  // 0005BD1A mov edx, [esp+0x14]
        W16(c.eax + 0x16B0u, uint16_t((c.edi & 0xFFFF)));  // 0005BD1E mov word ptr [eax+0x16B0], di
        goto loc_0005BD45;  // 0005BD25 jmp 0x0005BD45
    }
    SetLow16(c.edi, uint32_t(R16(c.edi + c.edx * 4 + 0x404u)));  // 0005BD27 mov di, word ptr [edi+edx*4+0x404]
    SetLow16(c.edi, (c.edi & 0xFFFF) << (c.ecx & 31));  // 0005BD2F shl di, cl
    W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edi & 0xFFFF)));  // 0005BD32 or word ptr [eax+0x16B0], di
    c.edi = R32(c.esp + 0x10u);  // 0005BD39 mov edi, [esp+0x10]
    c.ecx = c.ecx + c.edi;  // 0005BD3D add ecx, edi
    W32(c.eax + 0x16B4u, c.ecx);  // 0005BD3F mov [eax+0x16B4], ecx
loc_0005BD45:
    c.edi = R32(c.edx * 4 + 0x7BB438u);  // 0005BD45 mov edi, [edx*4+0x7BB438]
    ua = c.edi;
    c.ebx = R32(c.esp + 0x20u);  // 0005BD4E mov ebx, [esp+0x20]
    if (ua == 0) goto loc_0005BDD5;  // 0005BD52 jz 0x0005BDD5
    c.esi = c.esi - R32(c.edx * 4 + 0x7BBD80u);  // 0005BD58 sub esi, [edx*4+0x7BBD80]
    c.ecx = R32(c.eax + 0x16B4u);  // 0005BD5F mov ecx, [eax+0x16B4]
    c.edx = 0x10u;  // 0005BD65 mov edx, 0x10
    c.edx = c.edx - c.edi;  // 0005BD6A sub edx, edi
    if (int32_t(c.ecx) > int32_t(c.edx)) {  // 0005BD6E jle 0x0005BDC4
        c.edx = c.esi;  // 0005BD70 mov edx, esi
        c.edx = c.edx << (c.ecx & 31);  // 0005BD72 shl edx, cl
        c.ecx = R32(c.eax + 0x8u);  // 0005BD74 mov ecx, [eax+0x08]
        W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005BD77 or word ptr [eax+0x16B0], dx
        c.edx = R32(c.eax + 0x14u);  // 0005BD7E mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B0u)));  // 0005BD81 mov bl, byte ptr [eax+0x16B0]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005BD87 mov byte ptr [ecx+edx*1], bl
        c.edx = R32(c.eax + 0x14u);  // 0005BD8A mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B1u)));  // 0005BD8D mov bl, byte ptr [eax+0x16B1]
        c.edx = c.edx + 1u;  // 0005BD93 inc edx
        W32(c.eax + 0x14u, c.edx);  // 0005BD94 mov [eax+0x14], edx
        c.ecx = c.edx;  // 0005BD97 mov ecx, edx
        c.edx = R32(c.eax + 0x8u);  // 0005BD99 mov edx, [eax+0x08]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005BD9C mov byte ptr [ecx+edx*1], bl
        c.ecx = R32(c.eax + 0x14u);  // 0005BD9F mov ecx, [eax+0x14]
        c.edx = R32(c.eax + 0x16B4u);  // 0005BDA2 mov edx, [eax+0x16B4]
        c.ebx = R32(c.esp + 0x20u);  // 0005BDA8 mov ebx, [esp+0x20]
        c.ecx = c.ecx + 1u;  // 0005BDAC inc ecx
        W32(c.eax + 0x14u, c.ecx);  // 0005BDAD mov [eax+0x14], ecx
        SetLow8(c.ecx, 0x10u);  // 0005BDB0 mov cl, 0x10
        SetLow8(c.ecx, (c.ecx & 0xFF) - (c.edx & 0xFF));  // 0005BDB2 sub cl, dl
        SetLow16(c.esi, (c.esi & 0xFFFF) >> (c.ecx & 31));  // 0005BDB4 shr si, cl
        c.ecx = c.edx + c.edi * 1 - 0x10u;  // 0005BDB7 lea ecx, [edx+edi*1-0x10]
        W16(c.eax + 0x16B0u, uint16_t((c.esi & 0xFFFF)));  // 0005BDBB mov word ptr [eax+0x16B0], si
        goto loc_0005BDCF;  // 0005BDC2 jmp 0x0005BDCF
    }
    c.esi = c.esi << (c.ecx & 31);  // 0005BDC4 shl esi, cl
    W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.esi & 0xFFFF)));  // 0005BDC6 or word ptr [eax+0x16B0], si
    c.ecx = c.ecx + c.edi;  // 0005BDCD add ecx, edi
loc_0005BDCF:
    W32(c.eax + 0x16B4u, c.ecx);  // 0005BDCF mov [eax+0x16B4], ecx
loc_0005BDD5:
    c.ebp = c.ebp - 1u;  // 0005BDD5 dec ebp
    if (c.ebp < 0x100u) {  // 0005BDDC jnb 0x0005BDE7
        c.edi = uint32_t(R8(c.ebp + 0x7BBA80u));  // 0005BDDE movzx edi, byte ptr [ebp+0x7BBA80]
        goto loc_0005BDF3;  // 0005BDE5 jmp 0x0005BDF3
    }
    c.edx = c.ebp;  // 0005BDE7 mov edx, ebp
    c.edx = c.edx >> 7u;  // 0005BDE9 shr edx, 0x07
    c.edi = uint32_t(R8(c.edx + 0x7BBB80u));  // 0005BDEC movzx edi, byte ptr [edx+0x7BBB80]
loc_0005BDF3:
    c.ecx = R32(c.esp + 0x24u);  // 0005BDF3 mov ecx, [esp+0x24]
    c.edx = uint32_t(R16(c.ecx + c.edi * 4 + 0x2u));  // 0005BDF7 movzx edx, word ptr [ecx+edi*4+0x02]
    c.ecx = R32(c.eax + 0x16B4u);  // 0005BDFC mov ecx, [eax+0x16B4]
    c.esi = 0x10u;  // 0005BE02 mov esi, 0x10
    c.esi = c.esi - c.edx;  // 0005BE07 sub esi, edx
    ua = c.ecx; ub = c.esi;
    W32(c.esp + 0x14u, c.edx);  // 0005BE0B mov [esp+0x14], edx
    if (int32_t(ua) > int32_t(ub)) {  // 0005BE0F jle 0x0005BE77
        c.edx = R32(c.esp + 0x24u);  // 0005BE11 mov edx, [esp+0x24]
        c.esi = uint32_t(R16(c.edx + c.edi * 4));  // 0005BE15 movzx esi, word ptr [edx+edi*4]
        c.edx = c.esi;  // 0005BE19 mov edx, esi
        c.edx = c.edx << (c.ecx & 31);  // 0005BE1B shl edx, cl
        c.ecx = R32(c.eax + 0x8u);  // 0005BE1D mov ecx, [eax+0x08]
        W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005BE20 or word ptr [eax+0x16B0], dx
        c.edx = R32(c.eax + 0x14u);  // 0005BE27 mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B0u)));  // 0005BE2A mov bl, byte ptr [eax+0x16B0]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005BE30 mov byte ptr [ecx+edx*1], bl
        c.edx = R32(c.eax + 0x14u);  // 0005BE33 mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B1u)));  // 0005BE36 mov bl, byte ptr [eax+0x16B1]
        c.edx = c.edx + 1u;  // 0005BE3C inc edx
        W32(c.eax + 0x14u, c.edx);  // 0005BE3D mov [eax+0x14], edx
        c.ecx = c.edx;  // 0005BE40 mov ecx, edx
        c.edx = R32(c.eax + 0x8u);  // 0005BE42 mov edx, [eax+0x08]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005BE45 mov byte ptr [ecx+edx*1], bl
        c.ecx = R32(c.eax + 0x14u);  // 0005BE48 mov ecx, [eax+0x14]
        c.edx = R32(c.eax + 0x16B4u);  // 0005BE4B mov edx, [eax+0x16B4]
        c.ebx = R32(c.esp + 0x20u);  // 0005BE51 mov ebx, [esp+0x20]
        c.ecx = c.ecx + 1u;  // 0005BE55 inc ecx
        W32(c.eax + 0x14u, c.ecx);  // 0005BE56 mov [eax+0x14], ecx
        SetLow8(c.ecx, 0x10u);  // 0005BE59 mov cl, 0x10
        SetLow8(c.ecx, (c.ecx & 0xFF) - (c.edx & 0xFF));  // 0005BE5B sub cl, dl
        SetLow16(c.esi, (c.esi & 0xFFFF) >> (c.ecx & 31));  // 0005BE5D shr si, cl
        c.ecx = R32(c.esp + 0x14u);  // 0005BE60 mov ecx, [esp+0x14]
        c.edx = c.edx + c.ecx * 1 - 0x10u;  // 0005BE64 lea edx, [edx+ecx*1-0x10]
        W32(c.eax + 0x16B4u, c.edx);  // 0005BE68 mov [eax+0x16B4], edx
        W16(c.eax + 0x16B0u, uint16_t((c.esi & 0xFFFF)));  // 0005BE6E mov word ptr [eax+0x16B0], si
        goto loc_0005BE91;  // 0005BE75 jmp 0x0005BE91
    }
    c.esi = R32(c.esp + 0x24u);  // 0005BE77 mov esi, [esp+0x24]
    SetLow16(c.esi, uint32_t(R16(c.esi + c.edi * 4)));  // 0005BE7B mov si, word ptr [esi+edi*4]
    SetLow16(c.esi, (c.esi & 0xFFFF) << (c.ecx & 31));  // 0005BE7F shl si, cl
    W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.esi & 0xFFFF)));  // 0005BE82 or word ptr [eax+0x16B0], si
    c.ecx = c.ecx + c.edx;  // 0005BE89 add ecx, edx
    W32(c.eax + 0x16B4u, c.ecx);  // 0005BE8B mov [eax+0x16B4], ecx
loc_0005BE91:
    c.esi = R32(c.edi * 4 + 0x7BB4B0u);  // 0005BE91 mov esi, [edi*4+0x7BB4B0]
    if (c.esi == 0) goto loc_0005BF21;  // 0005BE9A jz 0x0005BF21
    c.ebp = c.ebp - R32(c.edi * 4 + 0x7BBDF8u);  // 0005BEA0 sub ebp, [edi*4+0x7BBDF8]
    c.ecx = R32(c.eax + 0x16B4u);  // 0005BEA7 mov ecx, [eax+0x16B4]
    c.edx = 0x10u;  // 0005BEAD mov edx, 0x10
    c.edx = c.edx - c.esi;  // 0005BEB2 sub edx, esi
    if (int32_t(c.ecx) > int32_t(c.edx)) {  // 0005BEB6 jle 0x0005BF10
        c.edx = c.ebp;  // 0005BEB8 mov edx, ebp
        c.edx = c.edx << (c.ecx & 31);  // 0005BEBA shl edx, cl
        c.ecx = R32(c.eax + 0x8u);  // 0005BEBC mov ecx, [eax+0x08]
        W32(c.esp + 0x14u, c.ebx);  // 0005BEBF mov [esp+0x14], ebx
        W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005BEC3 or word ptr [eax+0x16B0], dx
        c.edx = R32(c.eax + 0x14u);  // 0005BECA mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B0u)));  // 0005BECD mov bl, byte ptr [eax+0x16B0]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005BED3 mov byte ptr [ecx+edx*1], bl
        c.edx = R32(c.eax + 0x14u);  // 0005BED6 mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B1u)));  // 0005BED9 mov bl, byte ptr [eax+0x16B1]
        c.edx = c.edx + 1u;  // 0005BEDF inc edx
        W32(c.eax + 0x14u, c.edx);  // 0005BEE0 mov [eax+0x14], edx
        c.ecx = c.edx;  // 0005BEE3 mov ecx, edx
        c.edx = R32(c.eax + 0x8u);  // 0005BEE5 mov edx, [eax+0x08]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005BEE8 mov byte ptr [ecx+edx*1], bl
        c.ecx = R32(c.eax + 0x14u);  // 0005BEEB mov ecx, [eax+0x14]
        c.edx = R32(c.eax + 0x16B4u);  // 0005BEEE mov edx, [eax+0x16B4]
        c.ebx = R32(c.esp + 0x14u);  // 0005BEF4 mov ebx, [esp+0x14]
        c.ecx = c.ecx + 1u;  // 0005BEF8 inc ecx
        W32(c.eax + 0x14u, c.ecx);  // 0005BEF9 mov [eax+0x14], ecx
        SetLow8(c.ecx, 0x10u);  // 0005BEFC mov cl, 0x10
        SetLow8(c.ecx, (c.ecx & 0xFF) - (c.edx & 0xFF));  // 0005BEFE sub cl, dl
        SetLow16(c.ebp, (c.ebp & 0xFFFF) >> (c.ecx & 31));  // 0005BF00 shr bp, cl
        c.ecx = c.edx + c.esi * 1 - 0x10u;  // 0005BF03 lea ecx, [edx+esi*1-0x10]
        W16(c.eax + 0x16B0u, uint16_t((c.ebp & 0xFFFF)));  // 0005BF07 mov word ptr [eax+0x16B0], bp
        goto loc_0005BF1B;  // 0005BF0E jmp 0x0005BF1B
    }
    c.ebp = c.ebp << (c.ecx & 31);  // 0005BF10 shl ebp, cl
    W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.ebp & 0xFFFF)));  // 0005BF12 or word ptr [eax+0x16B0], bp
    c.ecx = c.ecx + c.esi;  // 0005BF19 add ecx, esi
loc_0005BF1B:
    W32(c.eax + 0x16B4u, c.ecx);  // 0005BF1B mov [eax+0x16B4], ecx
loc_0005BF21:
    c.ecx = R32(c.esp + 0x18u);  // 0005BF21 mov ecx, [esp+0x18]
    if (c.ecx < R32(c.eax + 0x1698u)) goto loc_0005BBF0;  // 0005BF2B jb 0x0005BBF0
loc_0005BF31:
    c.edi = uint32_t(R16(c.ebx + 0x402u));  // 0005BF31 movzx edi, word ptr [ebx+0x402]
    c.ecx = R32(c.eax + 0x16B4u);  // 0005BF38 mov ecx, [eax+0x16B4]
    c.edx = 0x10u;  // 0005BF3E mov edx, 0x10
    c.edx = c.edx - c.edi;  // 0005BF43 sub edx, edi
    if (int32_t(c.ecx) > int32_t(c.edx)) {  // 0005BF47 jle 0x0005BFC1
        c.esi = uint32_t(R16(c.ebx + 0x400u));  // 0005BF49 movzx esi, word ptr [ebx+0x400]
        c.edx = c.esi;  // 0005BF50 mov edx, esi
        c.edx = c.edx << (c.ecx & 31);  // 0005BF52 shl edx, cl
        c.ecx = R32(c.eax + 0x8u);  // 0005BF54 mov ecx, [eax+0x08]
        W32(c.esp + 0x20u, c.ebx);  // 0005BF57 mov [esp+0x20], ebx
        W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005BF5B or word ptr [eax+0x16B0], dx
        c.edx = R32(c.eax + 0x14u);  // 0005BF62 mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B0u)));  // 0005BF65 mov bl, byte ptr [eax+0x16B0]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005BF6B mov byte ptr [ecx+edx*1], bl
        c.edx = R32(c.eax + 0x14u);  // 0005BF6E mov edx, [eax+0x14]
        c.ecx = R32(c.eax + 0x8u);  // 0005BF71 mov ecx, [eax+0x08]
        c.ebx = R32(c.esp + 0x20u);  // 0005BF74 mov ebx, [esp+0x20]
        c.edx = c.edx + 1u;  // 0005BF78 inc edx
        W32(c.eax + 0x14u, c.edx);  // 0005BF79 mov [eax+0x14], edx
        c.ebp = c.edx;  // 0005BF7C mov ebp, edx
        SetLow8(c.edx, uint32_t(R8(c.eax + 0x16B1u)));  // 0005BF7E mov dl, byte ptr [eax+0x16B1]
        W8(c.ecx + c.ebp * 1, uint8_t((c.edx & 0xFF)));  // 0005BF84 mov byte ptr [ecx+ebp*1], dl
        c.ecx = R32(c.eax + 0x14u);  // 0005BF87 mov ecx, [eax+0x14]
        c.edx = R32(c.eax + 0x16B4u);  // 0005BF8A mov edx, [eax+0x16B4]
        c.ecx = c.ecx + 1u;  // 0005BF90 inc ecx
        W32(c.eax + 0x14u, c.ecx);  // 0005BF91 mov [eax+0x14], ecx
        SetLow8(c.ecx, 0x10u);  // 0005BF94 mov cl, 0x10
        SetLow8(c.ecx, (c.ecx & 0xFF) - (c.edx & 0xFF));  // 0005BF96 sub cl, dl
        SetLow16(c.esi, (c.esi & 0xFFFF) >> (c.ecx & 31));  // 0005BF98 shr si, cl
        c.ecx = c.edx + c.edi * 1 - 0x10u;  // 0005BF9B lea ecx, [edx+edi*1-0x10]
        c.edi = Pop(c);  // 0005BF9F pop edi
        W32(c.eax + 0x16B4u, c.ecx);  // 0005BFA0 mov [eax+0x16B4], ecx
        W16(c.eax + 0x16B0u, uint16_t((c.esi & 0xFFFF)));  // 0005BFA6 mov word ptr [eax+0x16B0], si
        c.edx = uint32_t(R16(c.ebx + 0x402u));  // 0005BFAD movzx edx, word ptr [ebx+0x402]
        c.esi = Pop(c);  // 0005BFB4 pop esi
        c.ebp = Pop(c);  // 0005BFB5 pop ebp
        W32(c.eax + 0x16ACu, c.edx);  // 0005BFB6 mov [eax+0x16AC], edx
        c.ebx = Pop(c);  // 0005BFBC pop ebx
        c.esp = c.esp + 0xCu;  // 0005BFBD add esp, 0x0C
        return Ret(c);  // 0005BFC0 ret
    }
    SetLow16(c.edx, uint32_t(R16(c.ebx + 0x400u)));  // 0005BFC1 mov dx, word ptr [ebx+0x400]
    SetLow16(c.edx, (c.edx & 0xFFFF) << (c.ecx & 31));  // 0005BFC8 shl dx, cl
    W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005BFCB or word ptr [eax+0x16B0], dx
    c.ecx = c.ecx + c.edi;  // 0005BFD2 add ecx, edi
    c.edi = Pop(c);  // 0005BFD4 pop edi
    W32(c.eax + 0x16B4u, c.ecx);  // 0005BFD5 mov [eax+0x16B4], ecx
    c.ecx = uint32_t(R16(c.ebx + 0x402u));  // 0005BFDB movzx ecx, word ptr [ebx+0x402]
    c.esi = Pop(c);  // 0005BFE2 pop esi
    c.ebp = Pop(c);  // 0005BFE3 pop ebp
    W32(c.eax + 0x16ACu, c.ecx);  // 0005BFE4 mov [eax+0x16AC], ecx
    c.ebx = Pop(c);  // 0005BFEA pop ebx
    c.esp = c.esp + 0xCu;  // 0005BFEB add esp, 0x0C
    return Ret(c);  // 0005BFEE ret
}

// copy_block (0005C190)
// zlib's copy_block: the bit buffer flushed, then len bytes of buf copied to the pending output, after the length
// and its complement when header is set. The game's loop keeps its count in the header's argument slot (slot)
void copy_block(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 0005C190 push ebx
    Push(c, c.esi);  // 0005C191 push esi
    Push(c, c.edi);  // 0005C192 push edi
    c.ebx = c.ecx;  // 0005C193 mov ebx, ecx
    c.edi = c.edx;  // 0005C195 mov edi, edx
    CallAt(c, 0x0005C120, 0x0005C19C);  // 0005C197 call 0x0005C120
    c.ecx = R32(c.esp + 0x10u);  // 0005C19C mov ecx, [esp+0x10]
    ua = c.ecx;
    W32(c.eax + 0x16ACu, 0x8u);  // 0005C1A2 mov dword ptr [eax+0x16AC], 0x08
    if (ua != 0) {  // 0005C1AC jz 0x0005C1E9
        c.ecx = R32(c.eax + 0x14u);  // 0005C1AE mov ecx, [eax+0x14]
        c.edx = R32(c.eax + 0x8u);  // 0005C1B1 mov edx, [eax+0x08]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005C1B4 mov byte ptr [ecx+edx*1], bl
        c.ecx = R32(c.eax + 0x14u);  // 0005C1B7 mov ecx, [eax+0x14]
        c.edx = R32(c.eax + 0x8u);  // 0005C1BA mov edx, [eax+0x08]
        c.ecx = c.ecx + 1u;  // 0005C1BD inc ecx
        W32(c.eax + 0x14u, c.ecx);  // 0005C1BE mov [eax+0x14], ecx
        W8(c.ecx + c.edx * 1, uint8_t(((c.ebx >> 8) & 0xFF)));  // 0005C1C1 mov byte ptr [ecx+edx*1], bh
        c.esi = R32(c.eax + 0x14u);  // 0005C1C4 mov esi, [eax+0x14]
        c.edx = R32(c.eax + 0x8u);  // 0005C1C7 mov edx, [eax+0x08]
        c.esi = c.esi + 1u;  // 0005C1CA inc esi
        W32(c.eax + 0x14u, c.esi);  // 0005C1CB mov [eax+0x14], esi
        SetLow8(c.ecx, (c.ebx & 0xFF));  // 0005C1CE mov cl, bl
        SetLow8(c.ecx, ~(c.ecx & 0xFF));  // 0005C1D0 not cl
        W8(c.esi + c.edx * 1, uint8_t((c.ecx & 0xFF)));  // 0005C1D2 mov byte ptr [esi+edx*1], cl
        c.esi = R32(c.eax + 0x14u);  // 0005C1D5 mov esi, [eax+0x14]
        c.edx = R32(c.eax + 0x8u);  // 0005C1D8 mov edx, [eax+0x08]
        c.esi = c.esi + 1u;  // 0005C1DB inc esi
        c.ecx = c.ebx;  // 0005C1DC mov ecx, ebx
        c.ecx = ~c.ecx;  // 0005C1DE not ecx
        W32(c.eax + 0x14u, c.esi);  // 0005C1E0 mov [eax+0x14], esi
        W8(c.esi + c.edx * 1, uint8_t(((c.ecx >> 8) & 0xFF)));  // 0005C1E3 mov byte ptr [esi+edx*1], ch
        W32(c.eax + 0x14u, R32(c.eax + 0x14u) + 1u);  // 0005C1E6 inc [eax+0x14]
    }
    if (c.ebx == 0) goto loc_0005C20E;  // 0005C1EB jz 0x0005C20E
    // 0005C1ED lea ecx, [ecx] (filler)
loc_0005C1F0:
    c.ecx = R32(c.eax + 0x14u);  // 0005C1F0 mov ecx, [eax+0x14]
    c.edx = R32(c.eax + 0x8u);  // 0005C1F3 mov edx, [eax+0x08]
    W32(c.esp + 0x10u, c.ebx);  // 0005C1F6 mov [esp+0x10], ebx
    SetLow8(c.ebx, uint32_t(R8(c.edi)));  // 0005C1FA mov bl, byte ptr [edi]
    W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005C1FC mov byte ptr [ecx+edx*1], bl
    c.esi = R32(c.eax + 0x14u);  // 0005C1FF mov esi, [eax+0x14]
    c.ebx = R32(c.esp + 0x10u);  // 0005C202 mov ebx, [esp+0x10]
    c.esi = c.esi + 1u;  // 0005C206 inc esi
    c.edi = c.edi + 1u;  // 0005C207 inc edi
    c.ebx = c.ebx - 1u;  // 0005C208 dec ebx
    ua = c.ebx;
    W32(c.eax + 0x14u, c.esi);  // 0005C209 mov [eax+0x14], esi
    if (ua != 0) goto loc_0005C1F0;  // 0005C20C jnz 0x0005C1F0
loc_0005C20E:
    c.edi = Pop(c);  // 0005C20E pop edi
    c.esi = Pop(c);  // 0005C20F pop esi
    c.ebx = Pop(c);  // 0005C210 pop ebx
    return Ret(c);  // 0005C211 ret
}

// build_tree (0005C310)
// zlib's build_tree(s, desc): the Huffman tree for the descriptor's frequencies: the used symbols put on the heap
// (at least two, forced with frequency 1), then the two least frequent nodes joined until one is left; the bit lengths
// and codes made from it (gen_bitlen, gen_codes) and max_code set. `e` the game's esp at entry; eax, ecx and edx as
// gen_codes leaves them
void build_tree(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 0005C310 sub esp, 0x08
    c.eax = R32(c.esp + 0xCu);  // 0005C313 mov eax, [esp+0x0C]
    Push(c, c.ebx);  // 0005C317 push ebx
    Push(c, c.ebp);  // 0005C318 push ebp
    Push(c, c.edi);  // 0005C319 push edi
    c.edi = R32(c.eax);  // 0005C31A mov edi, [eax]
    c.eax = R32(c.eax + 0x8u);  // 0005C31C mov eax, [eax+0x08]
    c.ecx = R32(c.eax + 0xCu);  // 0005C31F mov ecx, [eax+0x0C]
    c.ebx = R32(c.eax);  // 0005C322 mov ebx, [eax]
    c.edx = 0u;  // 0005C324 xor edx, edx
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0005C326 or ebp, 0xFFFFFFFF
    c.eax = 0u;  // 0005C329 xor eax, eax
    ua = c.ecx; ub = c.edx;
    W32(c.esp + 0x10u, c.ecx);  // 0005C32D mov [esp+0x10], ecx
    W32(c.esp + 0xCu, c.ebp);  // 0005C331 mov [esp+0x0C], ebp
    W32(c.esi + 0x1448u, c.edx);  // 0005C335 mov [esi+0x1448], edx
    W32(c.esi + 0x144Cu, 0x23Du);  // 0005C33B mov dword ptr [esi+0x144C], 0x23D
    if (int32_t(ua) <= int32_t(ub)) goto loc_0005C37E;  // 0005C345 jle 0x0005C37E
loc_0005C347:
    if (uint32_t(R16(c.edi + c.eax * 4)) != (c.edx & 0xFFFF)) {  // 0005C34B jz 0x0005C370
        c.ecx = R32(c.esi + 0x1448u);  // 0005C34D mov ecx, [esi+0x1448]
        c.ecx = c.ecx + 1u;  // 0005C353 inc ecx
        W32(c.esi + 0x1448u, c.ecx);  // 0005C354 mov [esi+0x1448], ecx
        W32(c.esi + c.ecx * 4 + 0xB54u, c.eax);  // 0005C35A mov [esi+ecx*4+0xB54], eax
        W32(c.esp + 0xCu, c.eax);  // 0005C361 mov [esp+0x0C], eax
        W8(c.eax + c.esi * 1 + 0x1450u, uint8_t((c.edx & 0xFF)));  // 0005C365 mov byte ptr [eax+esi*1+0x1450], dl
        c.ebp = c.eax;  // 0005C36C mov ebp, eax
        goto loc_0005C375;  // 0005C36E jmp 0x0005C375
    }
    W16(c.edi + c.eax * 4 + 0x2u, uint16_t((c.edx & 0xFFFF)));  // 0005C370 mov word ptr [edi+eax*4+0x02], dx
loc_0005C375:
    c.ecx = R32(c.esp + 0x10u);  // 0005C375 mov ecx, [esp+0x10]
    c.eax = c.eax + 1u;  // 0005C379 inc eax
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_0005C347;  // 0005C37C jl 0x0005C347
loc_0005C37E:
    if (int32_t(R32(c.esi + 0x1448u)) >= int32_t(0x2u)) goto loc_0005C3DD;  // 0005C385 jnl 0x0005C3DD
loc_0005C387:
    if (int32_t(c.ebp) < int32_t(0x2u)) {  // 0005C38A jnl 0x0005C391
        c.ebp = c.ebp + 1u;  // 0005C38C inc ebp
        c.eax = c.ebp;  // 0005C38D mov eax, ebp
        goto loc_0005C393;  // 0005C38F jmp 0x0005C393
    }
    c.eax = 0u;  // 0005C391 xor eax, eax
loc_0005C393:
    c.ecx = R32(c.esi + 0x1448u);  // 0005C393 mov ecx, [esi+0x1448]
    c.ecx = c.ecx + 1u;  // 0005C399 inc ecx
    W32(c.esi + 0x1448u, c.ecx);  // 0005C39A mov [esi+0x1448], ecx
    W32(c.esi + c.ecx * 4 + 0xB54u, c.eax);  // 0005C3A0 mov [esi+ecx*4+0xB54], eax
    W16(c.edi + c.eax * 4, uint16_t(0x1u));  // 0005C3A7 mov word ptr [edi+eax*4], 0x01
    W8(c.esi + c.eax * 1 + 0x1450u, uint8_t((c.edx & 0xFF)));  // 0005C3AD mov byte ptr [esi+eax*1+0x1450], dl
    c.ecx = R32(c.esi + 0x16A0u);  // 0005C3B4 mov ecx, [esi+0x16A0]
    c.ecx = c.ecx - 1u;  // 0005C3BA dec ecx
    ua = c.ebx; ub = c.edx;
    W32(c.esi + 0x16A0u, c.ecx);  // 0005C3BD mov [esi+0x16A0], ecx
    if (ua != ub) {  // 0005C3C3 jz 0x0005C3D0
        c.eax = uint32_t(R16(c.ebx + c.eax * 4 + 0x2u));  // 0005C3C5 movzx eax, word ptr [ebx+eax*4+0x02]
        W32(c.esi + 0x16A4u, R32(c.esi + 0x16A4u) - c.eax);  // 0005C3CA sub [esi+0x16A4], eax
    }
    if (int32_t(R32(c.esi + 0x1448u)) < int32_t(0x2u)) goto loc_0005C387;  // 0005C3D7 jl 0x0005C387
    W32(c.esp + 0xCu, c.ebp);  // 0005C3D9 mov [esp+0x0C], ebp
loc_0005C3DD:
    c.ecx = R32(c.esp + 0x18u);  // 0005C3DD mov ecx, [esp+0x18]
    W32(c.ecx + 0x4u, c.ebp);  // 0005C3E1 mov [ecx+0x04], ebp
    c.eax = R32(c.esi + 0x1448u);  // 0005C3E4 mov eax, [esi+0x1448]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0005C3EA cdq
    c.eax = c.eax - c.edx;  // 0005C3EB sub eax, edx
    c.ebx = c.eax;  // 0005C3ED mov ebx, eax
    c.ebx = uint32_t(int32_t(c.ebx) >> 1u);  // 0005C3EF sar ebx, 0x01
    if (int32_t(c.ebx) < int32_t(0x1u)) goto loc_0005C407;  // 0005C3F4 jl 0x0005C407
loc_0005C3F6:
    Push(c, c.ebx);  // 0005C3F6 push ebx
    c.eax = c.esi;  // 0005C3F7 mov eax, esi
    CallAt(c, 0x0005AFB0, 0x0005C3FE);  // 0005C3F9 call 0x0005AFB0
    c.esp = c.esp + 0x4u;  // 0005C3FE add esp, 0x04
    c.ebx = c.ebx - 1u;  // 0005C401 dec ebx
    if (int32_t(c.ebx) >= int32_t(0x1u)) goto loc_0005C3F6;  // 0005C405 jnl 0x0005C3F6
loc_0005C407:
    c.ebp = R32(c.esp + 0x10u);  // 0005C407 mov ebp, [esp+0x10]
    goto loc_0005C410;  // 0005C40B jmp 0x0005C410
loc_0005C410:
    c.eax = R32(c.esi + 0x1448u);  // 0005C410 mov eax, [esi+0x1448]
    c.edx = R32(c.esi + c.eax * 4 + 0xB54u);  // 0005C416 mov edx, [esi+eax*4+0xB54]
    c.ebx = R32(c.esi + 0xB58u);  // 0005C41D mov ebx, [esi+0xB58]
    c.eax = c.eax - 1u;  // 0005C423 dec eax
    W32(c.esi + 0x1448u, c.eax);  // 0005C424 mov [esi+0x1448], eax
    Push(c, 0x1u);  // 0005C42A push 0x01
    c.eax = c.esi;  // 0005C42C mov eax, esi
    W32(c.esi + 0xB58u, c.edx);  // 0005C42E mov [esi+0xB58], edx
    CallAt(c, 0x0005AFB0, 0x0005C439);  // 0005C434 call 0x0005AFB0
    c.edx = R32(c.esi + 0x144Cu);  // 0005C439 mov edx, [esi+0x144C]
    c.eax = R32(c.esi + 0xB58u);  // 0005C43F mov eax, [esi+0xB58]
    c.esp = c.esp + 0x4u;  // 0005C445 add esp, 0x04
    c.edx = c.edx - 1u;  // 0005C448 dec edx
    W32(c.esi + 0x144Cu, c.edx);  // 0005C449 mov [esi+0x144C], edx
    c.ecx = c.edx;  // 0005C44F mov ecx, edx
    W32(c.esi + c.ecx * 4 + 0xB54u, c.ebx);  // 0005C451 mov [esi+ecx*4+0xB54], ebx
    c.ecx = R32(c.esi + 0x144Cu);  // 0005C458 mov ecx, [esi+0x144C]
    c.ecx = c.ecx - 1u;  // 0005C45E dec ecx
    W32(c.esi + 0x144Cu, c.ecx);  // 0005C45F mov [esi+0x144C], ecx
    W32(c.esi + c.ecx * 4 + 0xB54u, c.eax);  // 0005C465 mov [esi+ecx*4+0xB54], eax
    SetLow16(c.ecx, uint32_t(R16(c.edi + c.eax * 4)));  // 0005C46C mov cx, word ptr [edi+eax*4]
    SetLow16(c.ecx, (c.ecx & 0xFFFF) + uint32_t(R16(c.edi + c.ebx * 4)));  // 0005C470 add cx, word ptr [edi+ebx*4]
    W16(c.edi + c.ebp * 4, uint16_t((c.ecx & 0xFFFF)));  // 0005C474 mov word ptr [edi+ebp*4], cx
    SetLow8(c.ecx, uint32_t(R8(c.esi + c.eax * 1 + 0x1450u)));  // 0005C478 mov cl, byte ptr [esi+eax*1+0x1450]
    SetLow8(c.edx, uint32_t(R8(c.esi + c.ebx * 1 + 0x1450u)));  // 0005C47F mov dl, byte ptr [esi+ebx*1+0x1450]
    if ((c.edx & 0xFF) >= (c.ecx & 0xFF)) {  // 0005C488 jb 0x0005C48F
        c.ecx = (c.edx & 0xFF);  // 0005C48A movzx ecx, dl
        goto loc_0005C492;  // 0005C48D jmp 0x0005C492
    }
    c.ecx = (c.ecx & 0xFF);  // 0005C48F movzx ecx, cl
loc_0005C492:
    SetLow8(c.ecx, (c.ecx & 0xFF) + 1u);  // 0005C492 inc cl
    W8(c.esi + c.ebp * 1 + 0x1450u, uint8_t((c.ecx & 0xFF)));  // 0005C494 mov byte ptr [esi+ebp*1+0x1450], cl
    W16(c.edi + c.eax * 4 + 0x2u, uint16_t((c.ebp & 0xFFFF)));  // 0005C49B mov word ptr [edi+eax*4+0x02], bp
    W16(c.edi + c.ebx * 4 + 0x2u, uint16_t((c.ebp & 0xFFFF)));  // 0005C4A0 mov word ptr [edi+ebx*4+0x02], bp
    W32(c.esi + 0xB58u, c.ebp);  // 0005C4A5 mov [esi+0xB58], ebp
    Push(c, 0x1u);  // 0005C4AB push 0x01
    c.eax = c.esi;  // 0005C4AD mov eax, esi
    c.ebp = c.ebp + 1u;  // 0005C4AF inc ebp
    CallAt(c, 0x0005AFB0, 0x0005C4B5);  // 0005C4B0 call 0x0005AFB0
    c.eax = R32(c.esi + 0x1448u);  // 0005C4B5 mov eax, [esi+0x1448]
    c.esp = c.esp + 0x4u;  // 0005C4BB add esp, 0x04
    if (int32_t(c.eax) >= int32_t(0x2u)) goto loc_0005C410;  // 0005C4C1 jnl 0x0005C410
    c.eax = R32(c.esi + 0x144Cu);  // 0005C4C7 mov eax, [esi+0x144C]
    c.edx = R32(c.esi + 0xB58u);  // 0005C4CD mov edx, [esi+0xB58]
    c.ecx = R32(c.esp + 0x18u);  // 0005C4D3 mov ecx, [esp+0x18]
    c.eax = c.eax - 1u;  // 0005C4D7 dec eax
    W32(c.esi + 0x144Cu, c.eax);  // 0005C4D8 mov [esi+0x144C], eax
    W32(c.esi + c.eax * 4 + 0xB54u, c.edx);  // 0005C4DE mov [esi+eax*4+0xB54], edx
    c.eax = c.esi;  // 0005C4E5 mov eax, esi
    CallAt(c, 0x0005B080, 0x0005C4EC);  // 0005C4E7 call 0x0005B080
    c.ebx = R32(c.esp + 0xCu);  // 0005C4EC mov ebx, [esp+0x0C]
    c.edx = c.esi + 0xB34u;  // 0005C4F0 lea edx, [esi+0xB34]
    CallAt(c, 0x0005C290, 0x0005C4FB);  // 0005C4F6 call 0x0005C290
    c.edi = Pop(c);  // 0005C4FB pop edi
    c.ebp = Pop(c);  // 0005C4FC pop ebp
    c.ebx = Pop(c);  // 0005C4FD pop ebx
    c.esp = c.esp + 0x8u;  // 0005C4FE add esp, 0x08
    return Ret(c);  // 0005C501 ret
}

// build_bl_tree (0005C510)
// the state in eax
void build_bl_tree(X86Context& c) {
    Push(c, c.esi);  // 0005C510 push esi
    c.esi = c.eax;  // 0005C511 mov esi, eax
    c.ecx = R32(c.esi + 0xB14u);  // 0005C513 mov ecx, [esi+0xB14]
    c.eax = c.esi + 0x8Cu;  // 0005C519 lea eax, [esi+0x8C]
    Push(c, c.esi);  // 0005C51F push esi
    CallAt(c, 0x0005B2C0, 0x0005C525);  // 0005C520 call 0x0005B2C0
    c.ecx = R32(c.esi + 0xB20u);  // 0005C525 mov ecx, [esi+0xB20]
    c.eax = c.esi + 0x980u;  // 0005C52B lea eax, [esi+0x980]
    Push(c, c.esi);  // 0005C531 push esi
    CallAt(c, 0x0005B2C0, 0x0005C537);  // 0005C532 call 0x0005B2C0
    c.eax = c.esi + 0xB28u;  // 0005C537 lea eax, [esi+0xB28]
    Push(c, c.eax);  // 0005C53D push eax
    CallAt(c, 0x0005C310, 0x0005C543);  // 0005C53E call 0x0005C310
    c.esp = c.esp + 0xCu;  // 0005C543 add esp, 0x0C
    c.eax = 0x12u;  // 0005C546 mov eax, 0x12
    goto loc_0005C550;  // 0005C54B jmp 0x0005C550
loc_0005C550:
    c.ecx = uint32_t(R8(c.eax + 0x7BB574u));  // 0005C550 movzx ecx, byte ptr [eax+0x7BB574]
    if (uint32_t(R16(c.esi + c.ecx * 4 + 0xA76u)) == 0x0u) {  // 0005C560 jnz 0x0005C568
        c.eax = c.eax - 1u;  // 0005C562 dec eax
        if (int32_t(c.eax) >= int32_t(0x3u)) goto loc_0005C550;  // 0005C566 jnl 0x0005C550
    }
    c.ecx = R32(c.esi + 0x16A0u);  // 0005C568 mov ecx, [esi+0x16A0]
    c.edx = c.eax + c.eax * 2 + 0x11u;  // 0005C56E lea edx, [eax+eax*2+0x11]
    c.ecx = c.ecx + c.edx;  // 0005C572 add ecx, edx
    W32(c.esi + 0x16A0u, c.ecx);  // 0005C574 mov [esi+0x16A0], ecx
    c.esi = Pop(c);  // 0005C57A pop esi
    return Ret(c);  // 0005C57B ret
}

// _tr_stored_block (0005C580)
// zlib's _tr_stored_block: a stored block's 3-bit header (eof in its low bit) into the bit buffer, then the data copied
// with its length. esp: the game's at entry (copy_block's argument slot is just below it)
void _tr_stored_block(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0005C580 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0x16B4u);  // 0005C584 mov ecx, [eax+0x16B4]
    if (int32_t(c.ecx) > int32_t(0xDu)) {  // 0005C58D jle 0x0005C5F9
        Push(c, c.ebx);  // 0005C58F push ebx
        Push(c, c.esi);  // 0005C590 push esi
        c.esi = R32(c.esp + 0x18u);  // 0005C591 mov esi, [esp+0x18]
        c.edx = c.esi;  // 0005C595 mov edx, esi
        c.edx = c.edx << (c.ecx & 31);  // 0005C597 shl edx, cl
        c.ecx = R32(c.eax + 0x8u);  // 0005C599 mov ecx, [eax+0x08]
        W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005C59C or word ptr [eax+0x16B0], dx
        c.edx = R32(c.eax + 0x14u);  // 0005C5A3 mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B0u)));  // 0005C5A6 mov bl, byte ptr [eax+0x16B0]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005C5AC mov byte ptr [ecx+edx*1], bl
        c.ecx = R32(c.eax + 0x14u);  // 0005C5AF mov ecx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B1u)));  // 0005C5B2 mov bl, byte ptr [eax+0x16B1]
        c.edx = R32(c.eax + 0x8u);  // 0005C5B8 mov edx, [eax+0x08]
        c.ecx = c.ecx + 1u;  // 0005C5BB inc ecx
        W32(c.eax + 0x14u, c.ecx);  // 0005C5BC mov [eax+0x14], ecx
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005C5BF mov byte ptr [ecx+edx*1], bl
        c.edx = R32(c.eax + 0x16B4u);  // 0005C5C2 mov edx, [eax+0x16B4]
        c.ebx = R32(c.eax + 0x14u);  // 0005C5C8 mov ebx, [eax+0x14]
        SetLow8(c.ecx, 0x10u);  // 0005C5CB mov cl, 0x10
        SetLow8(c.ecx, (c.ecx & 0xFF) - (c.edx & 0xFF));  // 0005C5CD sub cl, dl
        SetLow16(c.esi, (c.esi & 0xFFFF) >> (c.ecx & 31));  // 0005C5CF shr si, cl
        c.ecx = R32(c.esp + 0x14u);  // 0005C5D2 mov ecx, [esp+0x14]
        c.ebx = c.ebx + 1u;  // 0005C5D6 inc ebx
        c.edx = c.edx + 0xFFFFFFF3u;  // 0005C5D7 add edx, 0xFFFFFFF3
        W16(c.eax + 0x16B0u, uint16_t((c.esi & 0xFFFF)));  // 0005C5DA mov word ptr [eax+0x16B0], si
        c.esi = Pop(c);  // 0005C5E1 pop esi
        W32(c.eax + 0x14u, c.ebx);  // 0005C5E2 mov [eax+0x14], ebx
        W32(c.eax + 0x16B4u, c.edx);  // 0005C5E5 mov [eax+0x16B4], edx
        c.edx = R32(c.esp + 0xCu);  // 0005C5EB mov edx, [esp+0x0C]
        c.ebx = Pop(c);  // 0005C5EF pop ebx
        Push(c, 0x1u);  // 0005C5F0 push 0x01
        CallAt(c, 0x0005C190, 0x0005C5F7);  // 0005C5F2 call 0x0005C190
        c.ecx = Pop(c);  // 0005C5F7 pop ecx
        return Ret(c);  // 0005C5F8 ret
    }
    c.edx = R32(c.esp + 0x10u);  // 0005C5F9 mov edx, [esp+0x10]
    c.edx = c.edx << (c.ecx & 31);  // 0005C5FD shl edx, cl
    c.ecx = c.ecx + 0x3u;  // 0005C5FF add ecx, 0x03
    W32(c.eax + 0x16B4u, c.ecx);  // 0005C602 mov [eax+0x16B4], ecx
    c.ecx = R32(c.esp + 0xCu);  // 0005C608 mov ecx, [esp+0x0C]
    W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005C60C or word ptr [eax+0x16B0], dx
    c.edx = R32(c.esp + 0x8u);  // 0005C613 mov edx, [esp+0x08]
    Push(c, 0x1u);  // 0005C617 push 0x01
    CallAt(c, 0x0005C190, 0x0005C61E);  // 0005C619 call 0x0005C190
    c.ecx = Pop(c);  // 0005C61E pop ecx
    return Ret(c);  // 0005C61F ret
}

// _tr_align (0005C620)
// zlib's _tr_align: an empty static block (its 3-bit header and the end-of-block code, 7 zero bits) sent and the bit
// buffer flushed, a second one when the decoder could not otherwise see a full lookahead of 9 bits from the last
// block's end-of-block code (last_eob_len +0x16AC, then 7). eax: the state; ecx and edx as the last flush leaves them
void _tr_align(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0005C620 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0x16B4u);  // 0005C624 mov ecx, [eax+0x16B4]
    c.edx = 0x2u;  // 0005C62A mov edx, 0x02
    c.edx = c.edx << (c.ecx & 31);  // 0005C62F shl edx, cl
    Push(c, c.ebx);  // 0005C631 push ebx
    Push(c, c.esi);  // 0005C632 push esi
    W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005C633 or word ptr [eax+0x16B0], dx
    if (int32_t(c.ecx) > int32_t(0xDu)) {  // 0005C63D jle 0x0005C68C
        c.edx = R32(c.eax + 0x14u);  // 0005C63F mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B0u)));  // 0005C642 mov bl, byte ptr [eax+0x16B0]
        c.ecx = R32(c.eax + 0x8u);  // 0005C648 mov ecx, [eax+0x08]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005C64B mov byte ptr [ecx+edx*1], bl
        c.ecx = R32(c.eax + 0x14u);  // 0005C64E mov ecx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B1u)));  // 0005C651 mov bl, byte ptr [eax+0x16B1]
        c.edx = R32(c.eax + 0x8u);  // 0005C657 mov edx, [eax+0x08]
        c.ecx = c.ecx + 1u;  // 0005C65A inc ecx
        W32(c.eax + 0x14u, c.ecx);  // 0005C65B mov [eax+0x14], ecx
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005C65E mov byte ptr [ecx+edx*1], bl
        c.edx = R32(c.eax + 0x16B4u);  // 0005C661 mov edx, [eax+0x16B4]
        c.ebx = R32(c.eax + 0x14u);  // 0005C667 mov ebx, [eax+0x14]
        SetLow8(c.ecx, 0x10u);  // 0005C66A mov cl, 0x10
        SetLow8(c.ecx, (c.ecx & 0xFF) - (c.edx & 0xFF));  // 0005C66C sub cl, dl
        c.esi = 0x2u;  // 0005C66E mov esi, 0x02
        SetLow16(c.esi, (c.esi & 0xFFFF) >> (c.ecx & 31));  // 0005C673 shr si, cl
        c.ebx = c.ebx + 1u;  // 0005C676 inc ebx
        c.edx = c.edx + 0xFFFFFFF3u;  // 0005C677 add edx, 0xFFFFFFF3
        W32(c.eax + 0x14u, c.ebx);  // 0005C67A mov [eax+0x14], ebx
        W16(c.eax + 0x16B0u, uint16_t((c.esi & 0xFFFF)));  // 0005C67D mov word ptr [eax+0x16B0], si
        W32(c.eax + 0x16B4u, c.edx);  // 0005C684 mov [eax+0x16B4], edx
        goto loc_0005C695;  // 0005C68A jmp 0x0005C695
    }
    c.ecx = c.ecx + 0x3u;  // 0005C68C add ecx, 0x03
    W32(c.eax + 0x16B4u, c.ecx);  // 0005C68F mov [eax+0x16B4], ecx
loc_0005C695:
    c.ecx = R32(c.eax + 0x16B4u);  // 0005C695 mov ecx, [eax+0x16B4]
    c.edx = 0u;  // 0005C69B xor edx, edx
    c.edx = c.edx << (c.ecx & 31);  // 0005C69D shl edx, cl
    W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005C69F or word ptr [eax+0x16B0], dx
    if (int32_t(c.ecx) > int32_t(0x9u)) {  // 0005C6A9 jle 0x0005C6F5
        c.edx = R32(c.eax + 0x14u);  // 0005C6AB mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B0u)));  // 0005C6AE mov bl, byte ptr [eax+0x16B0]
        c.ecx = R32(c.eax + 0x8u);  // 0005C6B4 mov ecx, [eax+0x08]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005C6B7 mov byte ptr [ecx+edx*1], bl
        c.ecx = R32(c.eax + 0x14u);  // 0005C6BA mov ecx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B1u)));  // 0005C6BD mov bl, byte ptr [eax+0x16B1]
        c.edx = R32(c.eax + 0x8u);  // 0005C6C3 mov edx, [eax+0x08]
        c.ecx = c.ecx + 1u;  // 0005C6C6 inc ecx
        W32(c.eax + 0x14u, c.ecx);  // 0005C6C7 mov [eax+0x14], ecx
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005C6CA mov byte ptr [ecx+edx*1], bl
        c.edx = R32(c.eax + 0x16B4u);  // 0005C6CD mov edx, [eax+0x16B4]
        c.ebx = R32(c.eax + 0x14u);  // 0005C6D3 mov ebx, [eax+0x14]
        SetLow8(c.ecx, 0x10u);  // 0005C6D6 mov cl, 0x10
        SetLow8(c.ecx, (c.ecx & 0xFF) - (c.edx & 0xFF));  // 0005C6D8 sub cl, dl
        c.esi = 0u;  // 0005C6DA xor esi, esi
        SetLow16(c.esi, (c.esi & 0xFFFF) >> (c.ecx & 31));  // 0005C6DC shr si, cl
        c.ebx = c.ebx + 1u;  // 0005C6DF inc ebx
        c.edx = c.edx + 0xFFFFFFF7u;  // 0005C6E0 add edx, 0xFFFFFFF7
        W32(c.eax + 0x14u, c.ebx);  // 0005C6E3 mov [eax+0x14], ebx
        W16(c.eax + 0x16B0u, uint16_t((c.esi & 0xFFFF)));  // 0005C6E6 mov word ptr [eax+0x16B0], si
        W32(c.eax + 0x16B4u, c.edx);  // 0005C6ED mov [eax+0x16B4], edx
        goto loc_0005C6FE;  // 0005C6F3 jmp 0x0005C6FE
    }
    c.ecx = c.ecx + 0x7u;  // 0005C6F5 add ecx, 0x07
    W32(c.eax + 0x16B4u, c.ecx);  // 0005C6F8 mov [eax+0x16B4], ecx
loc_0005C6FE:
    CallAt(c, 0x0005C0A0, 0x0005C703);  // 0005C6FE call 0x0005C0A0
    c.ecx = R32(c.eax + 0x16B4u);  // 0005C703 mov ecx, [eax+0x16B4]
    c.edx = R32(c.eax + 0x16ACu);  // 0005C709 mov edx, [eax+0x16AC]
    c.edx = c.edx - c.ecx;  // 0005C70F sub edx, ecx
    c.edx = c.edx + 0xBu;  // 0005C711 add edx, 0x0B
    if (int32_t(c.edx) >= int32_t(0x9u)) goto loc_0005C804;  // 0005C717 jnl 0x0005C804
    c.edx = 0x2u;  // 0005C71D mov edx, 0x02
    c.edx = c.edx << (c.ecx & 31);  // 0005C722 shl edx, cl
    W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005C724 or word ptr [eax+0x16B0], dx
    if (int32_t(c.ecx) > int32_t(0xDu)) {  // 0005C72E jle 0x0005C77D
        c.edx = R32(c.eax + 0x14u);  // 0005C730 mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B0u)));  // 0005C733 mov bl, byte ptr [eax+0x16B0]
        c.ecx = R32(c.eax + 0x8u);  // 0005C739 mov ecx, [eax+0x08]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005C73C mov byte ptr [ecx+edx*1], bl
        c.ecx = R32(c.eax + 0x14u);  // 0005C73F mov ecx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B1u)));  // 0005C742 mov bl, byte ptr [eax+0x16B1]
        c.edx = R32(c.eax + 0x8u);  // 0005C748 mov edx, [eax+0x08]
        c.ecx = c.ecx + 1u;  // 0005C74B inc ecx
        W32(c.eax + 0x14u, c.ecx);  // 0005C74C mov [eax+0x14], ecx
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005C74F mov byte ptr [ecx+edx*1], bl
        c.edx = R32(c.eax + 0x16B4u);  // 0005C752 mov edx, [eax+0x16B4]
        c.ebx = R32(c.eax + 0x14u);  // 0005C758 mov ebx, [eax+0x14]
        SetLow8(c.ecx, 0x10u);  // 0005C75B mov cl, 0x10
        SetLow8(c.ecx, (c.ecx & 0xFF) - (c.edx & 0xFF));  // 0005C75D sub cl, dl
        c.esi = 0x2u;  // 0005C75F mov esi, 0x02
        SetLow16(c.esi, (c.esi & 0xFFFF) >> (c.ecx & 31));  // 0005C764 shr si, cl
        c.ebx = c.ebx + 1u;  // 0005C767 inc ebx
        c.edx = c.edx + 0xFFFFFFF3u;  // 0005C768 add edx, 0xFFFFFFF3
        W32(c.eax + 0x14u, c.ebx);  // 0005C76B mov [eax+0x14], ebx
        W16(c.eax + 0x16B0u, uint16_t((c.esi & 0xFFFF)));  // 0005C76E mov word ptr [eax+0x16B0], si
        W32(c.eax + 0x16B4u, c.edx);  // 0005C775 mov [eax+0x16B4], edx
        goto loc_0005C786;  // 0005C77B jmp 0x0005C786
    }
    c.ecx = c.ecx + 0x3u;  // 0005C77D add ecx, 0x03
    W32(c.eax + 0x16B4u, c.ecx);  // 0005C780 mov [eax+0x16B4], ecx
loc_0005C786:
    c.ecx = R32(c.eax + 0x16B4u);  // 0005C786 mov ecx, [eax+0x16B4]
    c.edx = 0u;  // 0005C78C xor edx, edx
    c.edx = c.edx << (c.ecx & 31);  // 0005C78E shl edx, cl
    W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005C790 or word ptr [eax+0x16B0], dx
    if (int32_t(c.ecx) > int32_t(0x9u)) {  // 0005C79A jle 0x0005C7F6
        c.edx = R32(c.eax + 0x14u);  // 0005C79C mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B0u)));  // 0005C79F mov bl, byte ptr [eax+0x16B0]
        c.ecx = R32(c.eax + 0x8u);  // 0005C7A5 mov ecx, [eax+0x08]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005C7A8 mov byte ptr [ecx+edx*1], bl
        c.ecx = R32(c.eax + 0x14u);  // 0005C7AB mov ecx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B1u)));  // 0005C7AE mov bl, byte ptr [eax+0x16B1]
        c.edx = R32(c.eax + 0x8u);  // 0005C7B4 mov edx, [eax+0x08]
        c.ecx = c.ecx + 1u;  // 0005C7B7 inc ecx
        W32(c.eax + 0x14u, c.ecx);  // 0005C7B8 mov [eax+0x14], ecx
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005C7BB mov byte ptr [ecx+edx*1], bl
        c.edx = R32(c.eax + 0x16B4u);  // 0005C7BE mov edx, [eax+0x16B4]
        c.ebx = R32(c.eax + 0x14u);  // 0005C7C4 mov ebx, [eax+0x14]
        SetLow8(c.ecx, 0x10u);  // 0005C7C7 mov cl, 0x10
        SetLow8(c.ecx, (c.ecx & 0xFF) - (c.edx & 0xFF));  // 0005C7C9 sub cl, dl
        c.esi = 0u;  // 0005C7CB xor esi, esi
        SetLow16(c.esi, (c.esi & 0xFFFF) >> (c.ecx & 31));  // 0005C7CD shr si, cl
        c.ebx = c.ebx + 1u;  // 0005C7D0 inc ebx
        c.edx = c.edx + 0xFFFFFFF7u;  // 0005C7D1 add edx, 0xFFFFFFF7
        W32(c.eax + 0x14u, c.ebx);  // 0005C7D4 mov [eax+0x14], ebx
        W16(c.eax + 0x16B0u, uint16_t((c.esi & 0xFFFF)));  // 0005C7D7 mov word ptr [eax+0x16B0], si
        W32(c.eax + 0x16B4u, c.edx);  // 0005C7DE mov [eax+0x16B4], edx
        CallAt(c, 0x0005C0A0, 0x0005C7E9);  // 0005C7E4 call 0x0005C0A0
        c.esi = Pop(c);  // 0005C7E9 pop esi
        W32(c.eax + 0x16ACu, 0x7u);  // 0005C7EA mov dword ptr [eax+0x16AC], 0x07
        c.ebx = Pop(c);  // 0005C7F4 pop ebx
        return Ret(c);  // 0005C7F5 ret
    }
    c.ecx = c.ecx + 0x7u;  // 0005C7F6 add ecx, 0x07
    W32(c.eax + 0x16B4u, c.ecx);  // 0005C7F9 mov [eax+0x16B4], ecx
    CallAt(c, 0x0005C0A0, 0x0005C804);  // 0005C7FF call 0x0005C0A0
loc_0005C804:
    c.esi = Pop(c);  // 0005C804 pop esi
    W32(c.eax + 0x16ACu, 0x7u);  // 0005C805 mov dword ptr [eax+0x16AC], 0x07
    c.ebx = Pop(c);  // 0005C80F pop ebx
    return Ret(c);  // 0005C810 ret
}

// _tr_flush_block (0005C820)
// zlib's _tr_flush_block(s, buf, stored_len, eof): the block sent in its cheapest form: stored (when it fits and the
// data is still in the window), with the static trees, or with dynamic trees built for it (levels above 0 only), then
// the block state started again and, at the end, the bit buffer flushed. The game spills the bit length tree's index
// into eof's argument slot (e+0x10) on the dynamic path when the 3 header bits fill the bit buffer. eax, ecx and edx
// as init_block or bi_windup leave them
void _tr_flush_block(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0005C820 push ebx
    Push(c, c.ebp);  // 0005C821 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0005C822 mov ebp, [esp+0x14]
    Push(c, c.esi);  // 0005C826 push esi
    c.esi = R32(c.esp + 0x10u);  // 0005C827 mov esi, [esp+0x10]
    c.ecx = R32(c.esi + 0x7Cu);  // 0005C82B mov ecx, [esi+0x7C]
    c.eax = 0u;  // 0005C82E xor eax, eax
    ua = c.ecx;
    Push(c, c.edi);  // 0005C832 push edi
    if (int32_t(ua) > 0) {  // 0005C833 jle 0x0005C882
        if (uint32_t(R8(c.esi + 0x1Cu)) == 0x2u) {  // 0005C839 jnz 0x0005C842
            c.ecx = c.esi;  // 0005C83B mov ecx, esi
            CallAt(c, 0x0005BFF0, 0x0005C842);  // 0005C83D call 0x0005BFF0
        }
        c.eax = c.esi + 0xB10u;  // 0005C842 lea eax, [esi+0xB10]
        Push(c, c.eax);  // 0005C848 push eax
        CallAt(c, 0x0005C310, 0x0005C84E);  // 0005C849 call 0x0005C310
        c.ecx = c.esi + 0xB1Cu;  // 0005C84E lea ecx, [esi+0xB1C]
        Push(c, c.ecx);  // 0005C854 push ecx
        CallAt(c, 0x0005C310, 0x0005C85A);  // 0005C855 call 0x0005C310
        c.esp = c.esp + 0x8u;  // 0005C85A add esp, 0x08
        c.eax = c.esi;  // 0005C85D mov eax, esi
        CallAt(c, 0x0005C510, 0x0005C864);  // 0005C85F call 0x0005C510
        c.edx = R32(c.esi + 0x16A0u);  // 0005C864 mov edx, [esi+0x16A0]
        c.ecx = R32(c.esi + 0x16A4u);  // 0005C86A mov ecx, [esi+0x16A4]
        c.edx = c.edx + 0xAu;  // 0005C870 add edx, 0x0A
        c.ecx = c.ecx + 0xAu;  // 0005C873 add ecx, 0x0A
        c.edx = c.edx >> 3u;  // 0005C876 shr edx, 0x03
        c.ecx = c.ecx >> 3u;  // 0005C879 shr ecx, 0x03
        if (c.ecx > c.edx) goto loc_0005C887;  // 0005C87E jnbe 0x0005C887
        goto loc_0005C885;  // 0005C880 jmp 0x0005C885
    }
    c.ecx = c.ebp + 0x5u;  // 0005C882 lea ecx, [ebp+0x05]
loc_0005C885:
    c.edx = c.ecx;  // 0005C885 mov edx, ecx
loc_0005C887:
    c.edi = c.ebp + 0x4u;  // 0005C887 lea edi, [ebp+0x04]
    if (c.edi > c.edx) goto loc_0005C8AB;  // 0005C88C jnbe 0x0005C8AB
    c.ebx = R32(c.esp + 0x18u);  // 0005C88E mov ebx, [esp+0x18]
    if (c.ebx == 0) goto loc_0005C8AB;  // 0005C894 jz 0x0005C8AB
    c.edi = R32(c.esp + 0x20u);  // 0005C896 mov edi, [esp+0x20]
    Push(c, c.edi);  // 0005C89A push edi
    Push(c, c.ebp);  // 0005C89B push ebp
    Push(c, c.ebx);  // 0005C89C push ebx
    Push(c, c.esi);  // 0005C89D push esi
    CallAt(c, 0x0005C580, 0x0005C8A3);  // 0005C89E call 0x0005C580
    c.esp = c.esp + 0x10u;  // 0005C8A3 add esp, 0x10
    goto loc_0005C9EB;  // 0005C8A6 jmp 0x0005C9EB
loc_0005C8AB:
    c.edi = R32(c.esp + 0x20u);  // 0005C8AB mov edi, [esp+0x20]
    ua = c.ecx; ub = c.edx;
    c.ecx = R32(c.esi + 0x16B4u);  // 0005C8B1 mov ecx, [esi+0x16B4]
    if (ua != ub) goto loc_0005C945;  // 0005C8B7 jnz 0x0005C945
    ua = c.ecx; ub = 0xDu;
    c.eax = c.edi + 0x2u;  // 0005C8C0 lea eax, [edi+0x02]
    if (int32_t(ua) > int32_t(ub)) {  // 0005C8C3 jle 0x0005C91A
        c.edx = c.eax;  // 0005C8C5 mov edx, eax
        c.edx = c.edx << (c.ecx & 31);  // 0005C8C7 shl edx, cl
        c.ecx = R32(c.esi + 0x8u);  // 0005C8C9 mov ecx, [esi+0x08]
        W16(c.esi + 0x16B0u, uint16_t(uint32_t(R16(c.esi + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005C8CC or word ptr [esi+0x16B0], dx
        c.edx = R32(c.esi + 0x14u);  // 0005C8D3 mov edx, [esi+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.esi + 0x16B0u)));  // 0005C8D6 mov bl, byte ptr [esi+0x16B0]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005C8DC mov byte ptr [ecx+edx*1], bl
        c.edx = R32(c.esi + 0x14u);  // 0005C8DF mov edx, [esi+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.esi + 0x16B1u)));  // 0005C8E2 mov bl, byte ptr [esi+0x16B1]
        c.edx = c.edx + 1u;  // 0005C8E8 inc edx
        W32(c.esi + 0x14u, c.edx);  // 0005C8E9 mov [esi+0x14], edx
        c.ecx = c.edx;  // 0005C8EC mov ecx, edx
        c.edx = R32(c.esi + 0x8u);  // 0005C8EE mov edx, [esi+0x08]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005C8F1 mov byte ptr [ecx+edx*1], bl
        c.ecx = R32(c.esi + 0x14u);  // 0005C8F4 mov ecx, [esi+0x14]
        c.edx = R32(c.esi + 0x16B4u);  // 0005C8F7 mov edx, [esi+0x16B4]
        c.ecx = c.ecx + 1u;  // 0005C8FD inc ecx
        W32(c.esi + 0x14u, c.ecx);  // 0005C8FE mov [esi+0x14], ecx
        SetLow8(c.ecx, 0x10u);  // 0005C901 mov cl, 0x10
        SetLow8(c.ecx, (c.ecx & 0xFF) - (c.edx & 0xFF));  // 0005C903 sub cl, dl
        SetLow16(c.eax, (c.eax & 0xFFFF) >> (c.ecx & 31));  // 0005C905 shr ax, cl
        c.edx = c.edx + 0xFFFFFFF3u;  // 0005C908 add edx, 0xFFFFFFF3
        W32(c.esi + 0x16B4u, c.edx);  // 0005C90B mov [esi+0x16B4], edx
        W16(c.esi + 0x16B0u, uint16_t((c.eax & 0xFFFF)));  // 0005C911 mov word ptr [esi+0x16B0], ax
        goto loc_0005C92C;  // 0005C918 jmp 0x0005C92C
    }
    c.eax = c.eax << (c.ecx & 31);  // 0005C91A shl eax, cl
    W16(c.esi + 0x16B0u, uint16_t(uint32_t(R16(c.esi + 0x16B0u)) | (c.eax & 0xFFFF)));  // 0005C91C or word ptr [esi+0x16B0], ax
    c.ecx = c.ecx + 0x3u;  // 0005C923 add ecx, 0x03
    W32(c.esi + 0x16B4u, c.ecx);  // 0005C926 mov [esi+0x16B4], ecx
loc_0005C92C:
    Push(c, 0x7BBA08u);  // 0005C92C push 0x7BBA08
    Push(c, 0x7BB588u);  // 0005C931 push 0x7BB588
    c.eax = c.esi;  // 0005C936 mov eax, esi
    CallAt(c, 0x0005BBD0, 0x0005C93D);  // 0005C938 call 0x0005BBD0
    c.esp = c.esp + 0x8u;  // 0005C93D add esp, 0x08
    goto loc_0005C9EB;  // 0005C940 jmp 0x0005C9EB
loc_0005C945:
    ua = c.ecx; ub = 0xDu;
    c.edx = c.edi + 0x4u;  // 0005C948 lea edx, [edi+0x04]
    if (int32_t(ua) > int32_t(ub)) {  // 0005C94B jle 0x0005C9A8
        c.ebx = c.edx;  // 0005C94D mov ebx, edx
        c.ebx = c.ebx << (c.ecx & 31);  // 0005C94F shl ebx, cl
        c.ecx = R32(c.esi + 0x8u);  // 0005C951 mov ecx, [esi+0x08]
        W32(c.esp + 0x20u, c.eax);  // 0005C954 mov [esp+0x20], eax
        W16(c.esi + 0x16B0u, uint16_t(uint32_t(R16(c.esi + 0x16B0u)) | (c.ebx & 0xFFFF)));  // 0005C958 or word ptr [esi+0x16B0], bx
        c.ebx = R32(c.esi + 0x14u);  // 0005C95F mov ebx, [esi+0x14]
        SetLow8(c.eax, uint32_t(R8(c.esi + 0x16B0u)));  // 0005C962 mov al, byte ptr [esi+0x16B0]
        W8(c.ecx + c.ebx * 1, uint8_t((c.eax & 0xFF)));  // 0005C968 mov byte ptr [ecx+ebx*1], al
        c.ecx = R32(c.esi + 0x14u);  // 0005C96B mov ecx, [esi+0x14]
        SetLow8(c.eax, uint32_t(R8(c.esi + 0x16B1u)));  // 0005C96E mov al, byte ptr [esi+0x16B1]
        c.ebx = R32(c.esi + 0x8u);  // 0005C974 mov ebx, [esi+0x08]
        c.ecx = c.ecx + 1u;  // 0005C977 inc ecx
        W32(c.esi + 0x14u, c.ecx);  // 0005C978 mov [esi+0x14], ecx
        W8(c.ecx + c.ebx * 1, uint8_t((c.eax & 0xFF)));  // 0005C97B mov byte ptr [ecx+ebx*1], al
        c.ebx = R32(c.esi + 0x16B4u);  // 0005C97E mov ebx, [esi+0x16B4]
        c.eax = R32(c.esi + 0x14u);  // 0005C984 mov eax, [esi+0x14]
        SetLow8(c.ecx, 0x10u);  // 0005C987 mov cl, 0x10
        SetLow8(c.ecx, (c.ecx & 0xFF) - (c.ebx & 0xFF));  // 0005C989 sub cl, bl
        SetLow16(c.edx, (c.edx & 0xFFFF) >> (c.ecx & 31));  // 0005C98B shr dx, cl
        c.eax = c.eax + 1u;  // 0005C98E inc eax
        c.ebx = c.ebx + 0xFFFFFFF3u;  // 0005C98F add ebx, 0xFFFFFFF3
        W32(c.esi + 0x14u, c.eax);  // 0005C992 mov [esi+0x14], eax
        c.eax = R32(c.esp + 0x20u);  // 0005C995 mov eax, [esp+0x20]
        W16(c.esi + 0x16B0u, uint16_t((c.edx & 0xFFFF)));  // 0005C999 mov word ptr [esi+0x16B0], dx
        W32(c.esi + 0x16B4u, c.ebx);  // 0005C9A0 mov [esi+0x16B4], ebx
        goto loc_0005C9BA;  // 0005C9A6 jmp 0x0005C9BA
    }
    c.edx = c.edx << (c.ecx & 31);  // 0005C9A8 shl edx, cl
    W16(c.esi + 0x16B0u, uint16_t(uint32_t(R16(c.esi + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005C9AA or word ptr [esi+0x16B0], dx
    c.ecx = c.ecx + 0x3u;  // 0005C9B1 add ecx, 0x03
    W32(c.esi + 0x16B4u, c.ecx);  // 0005C9B4 mov [esi+0x16B4], ecx
loc_0005C9BA:
    c.ecx = R32(c.esi + 0xB14u);  // 0005C9BA mov ecx, [esi+0xB14]
    c.eax = c.eax + 1u;  // 0005C9C0 inc eax
    Push(c, c.eax);  // 0005C9C1 push eax
    c.eax = R32(c.esi + 0xB20u);  // 0005C9C2 mov eax, [esi+0xB20]
    c.eax = c.eax + 1u;  // 0005C9C8 inc eax
    Push(c, c.eax);  // 0005C9C9 push eax
    c.ecx = c.ecx + 1u;  // 0005C9CA inc ecx
    Push(c, c.ecx);  // 0005C9CB push ecx
    c.eax = c.esi;  // 0005C9CC mov eax, esi
    CallAt(c, 0x0005B8B0, 0x0005C9D3);  // 0005C9CE call 0x0005B8B0
    c.edx = c.esi + 0x980u;  // 0005C9D3 lea edx, [esi+0x980]
    Push(c, c.edx);  // 0005C9D9 push edx
    c.eax = c.esi + 0x8Cu;  // 0005C9DA lea eax, [esi+0x8C]
    Push(c, c.eax);  // 0005C9E0 push eax
    c.eax = c.esi;  // 0005C9E1 mov eax, esi
    CallAt(c, 0x0005BBD0, 0x0005C9E8);  // 0005C9E3 call 0x0005BBD0
    c.esp = c.esp + 0x14u;  // 0005C9E8 add esp, 0x14
loc_0005C9EB:
    c.edx = c.esi;  // 0005C9EB mov edx, esi
    CallAt(c, 0x0005AF40, 0x0005C9F2);  // 0005C9ED call 0x0005AF40
    ua = c.edi;
    c.edi = Pop(c);  // 0005C9F4 pop edi
    if (ua != 0) {  // 0005C9F5 jz 0x0005CA01
        c.eax = c.esi;  // 0005C9F7 mov eax, esi
        c.esi = Pop(c);  // 0005C9F9 pop esi
        c.ebp = Pop(c);  // 0005C9FA pop ebp
        c.ebx = Pop(c);  // 0005C9FB pop ebx
        return Jump(c, 0x0005C120);  // 0005C9FC jmp 0x0005C120
    }
    c.esi = Pop(c);  // 0005CA01 pop esi
    c.ebp = Pop(c);  // 0005CA02 pop ebp
    c.ebx = Pop(c);  // 0005CA03 pop ebx
    return Ret(c);  // 0005CA04 ret
}

// inflate_codes_new (0005CA10)
// inflate_codes_new(bl, bd, tl, td, z): a codes state (0x1c bytes from the stream's allocator) for the trees and
// their bits, in START. Returns it (0 without memory)
void inflate_codes_new(X86Context& c) {
    c.eax = R32(c.esp + 0x14u);  // 0005CA10 mov eax, [esp+0x14]
    c.ecx = R32(c.eax + 0x28u);  // 0005CA14 mov ecx, [eax+0x28]
    Push(c, 0x1Cu);  // 0005CA17 push 0x1C
    Push(c, 0x1u);  // 0005CA19 push 0x01
    Push(c, c.ecx);  // 0005CA1B push ecx
    CallAt(c, R32(c.eax + 0x20u), 0x0005CA1F);  // 0005CA1C call [eax+0x20]
    c.esp = c.esp + 0xCu;  // 0005CA1F add esp, 0x0C
    if (c.eax != 0) {  // 0005CA24 jz 0x0005CA48
        SetLow8(c.edx, uint32_t(R8(c.esp + 0x4u)));  // 0005CA26 mov dl, byte ptr [esp+0x04]
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));  // 0005CA2A mov cl, byte ptr [esp+0x08]
        W8(c.eax + 0x10u, uint8_t((c.edx & 0xFF)));  // 0005CA2E mov byte ptr [eax+0x10], dl
        c.edx = R32(c.esp + 0xCu);  // 0005CA31 mov edx, [esp+0x0C]
        W8(c.eax + 0x11u, uint8_t((c.ecx & 0xFF)));  // 0005CA35 mov byte ptr [eax+0x11], cl
        c.ecx = R32(c.esp + 0x10u);  // 0005CA38 mov ecx, [esp+0x10]
        W32(c.eax, 0x0u);  // 0005CA3C mov dword ptr [eax], 0x00
        W32(c.eax + 0x14u, c.edx);  // 0005CA42 mov [eax+0x14], edx
        W32(c.eax + 0x18u, c.ecx);  // 0005CA45 mov [eax+0x18], ecx
    }
    return Ret(c);  // 0005CA48 ret
}

// inflate_codes_free (0005D170)
// inflate_codes_free(c, z): the codes state freed through the stream's zfree (called with eax the stream). Returns
// what zfree leaves in eax
void inflate_codes_free(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0005D170 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0005D174 push eax
    c.eax = R32(c.esp + 0xCu);  // 0005D175 mov eax, [esp+0x0C]
    c.ecx = R32(c.eax + 0x28u);  // 0005D179 mov ecx, [eax+0x28]
    Push(c, c.ecx);  // 0005D17C push ecx
    CallAt(c, R32(c.eax + 0x24u), 0x0005D180);  // 0005D17D call [eax+0x24]
    c.esp = c.esp + 0x8u;  // 0005D180 add esp, 0x08
    return Ret(c);  // 0005D183 ret
}

// inflate_trees_bits (0005D680)
// inflate_trees_bits(c, bb, tb, hp, z): the tree for the 19 code length codes (in c) built into hp, its root at *tb
// and its bits at *bb; an oversubscribed set ("oversubscribed dynamic bit lengths tree") or an incomplete one
// ("incomplete dynamic bit lengths tree", also when *bb is 0) is Z_DATA_ERROR. Z_MEM_ERROR without a work area.
// `e` is the game's stack pointer at entry: the count of huft entries used is the game's frame word at e-4 and the
// calls are made at the game's depths (huft_build leaves words of its uninitialised locals in the table entries)
void inflate_trees_bits(X86Context& c) {
    Push(c, c.ecx);  // 0005D680 push ecx
    Push(c, c.ebx);  // 0005D681 push ebx
    Push(c, c.edi);  // 0005D682 push edi
    c.edi = R32(c.esp + 0x20u);  // 0005D683 mov edi, [esp+0x20]
    c.eax = R32(c.edi + 0x28u);  // 0005D687 mov eax, [edi+0x28]
    Push(c, 0x4u);  // 0005D68A push 0x04
    Push(c, 0x13u);  // 0005D68C push 0x13
    Push(c, c.eax);  // 0005D68E push eax
    W32(c.esp + 0x14u, 0x0u);  // 0005D68F mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(c.edi + 0x20u), 0x0005D69A);  // 0005D697 call [edi+0x20]
    c.ebx = c.eax;  // 0005D69A mov ebx, eax
    c.esp = c.esp + 0xCu;  // 0005D69C add esp, 0x0C
    if (c.ebx == 0) {  // 0005D6A1 jnz 0x0005D6AC
        c.edi = Pop(c);  // 0005D6A3 pop edi
        c.eax = 0xFFFFFFFCu;  // 0005D6A4 mov eax, 0xFFFFFFFC
        c.ebx = Pop(c);  // 0005D6A9 pop ebx
        c.ecx = Pop(c);  // 0005D6AA pop ecx
        return Ret(c);  // 0005D6AB ret
    }
    c.edx = R32(c.esp + 0x1Cu);  // 0005D6AC mov edx, [esp+0x1C]
    c.eax = R32(c.esp + 0x18u);  // 0005D6B0 mov eax, [esp+0x18]
    Push(c, c.ebp);  // 0005D6B4 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 0005D6B5 mov ebp, [esp+0x18]
    Push(c, c.esi);  // 0005D6B9 push esi
    Push(c, c.ebx);  // 0005D6BA push ebx
    c.ecx = c.esp + 0x14u;  // 0005D6BB lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0005D6BF push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0005D6C0 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0005D6C4 push edx
    Push(c, c.eax);  // 0005D6C5 push eax
    Push(c, 0x0u);  // 0005D6C6 push 0x00
    Push(c, 0x0u);  // 0005D6C8 push 0x00
    Push(c, 0x13u);  // 0005D6CA push 0x13
    Push(c, 0x13u);  // 0005D6CC push 0x13
    c.eax = c.ebp;  // 0005D6CE mov eax, ebp
    CallAt(c, 0x0005D190, 0x0005D6D5);  // 0005D6D0 call 0x0005D190
    c.esi = c.eax;  // 0005D6D5 mov esi, eax
    c.esp = c.esp + 0x20u;  // 0005D6D7 add esp, 0x20
    if (c.esi == 0xFFFFFFFDu) {  // 0005D6DD jnz 0x0005D6F9
        c.ecx = R32(c.edi + 0x28u);  // 0005D6DF mov ecx, [edi+0x28]
        Push(c, c.ebx);  // 0005D6E2 push ebx
        Push(c, c.ecx);  // 0005D6E3 push ecx
        W32(c.edi + 0x18u, 0x7BC0ECu);  // 0005D6E4 mov dword ptr [edi+0x18], 0x7BC0EC
        CallAt(c, R32(c.edi + 0x24u), 0x0005D6EE);  // 0005D6EB call [edi+0x24]
        c.esp = c.esp + 0x8u;  // 0005D6EE add esp, 0x08
        c.eax = c.esi;  // 0005D6F1 mov eax, esi
        c.esi = Pop(c);  // 0005D6F3 pop esi
        c.ebp = Pop(c);  // 0005D6F4 pop ebp
        c.edi = Pop(c);  // 0005D6F5 pop edi
        c.ebx = Pop(c);  // 0005D6F6 pop ebx
        c.ecx = Pop(c);  // 0005D6F7 pop ecx
        return Ret(c);  // 0005D6F8 ret
    }
    if (c.esi != 0xFFFFFFFBu) {  // 0005D6FC jz 0x0005D704
        if (R32(c.ebp) != 0x0u) goto loc_0005D710;  // 0005D702 jnz 0x0005D710
    }
    W32(c.edi + 0x18u, 0x7BC0C8u);  // 0005D704 mov dword ptr [edi+0x18], 0x7BC0C8
    c.esi = 0xFFFFFFFDu;  // 0005D70B mov esi, 0xFFFFFFFD
loc_0005D710:
    c.ecx = R32(c.edi + 0x28u);  // 0005D710 mov ecx, [edi+0x28]
    Push(c, c.ebx);  // 0005D713 push ebx
    Push(c, c.ecx);  // 0005D714 push ecx
    CallAt(c, R32(c.edi + 0x24u), 0x0005D718);  // 0005D715 call [edi+0x24]
    c.esp = c.esp + 0x8u;  // 0005D718 add esp, 0x08
    c.eax = c.esi;  // 0005D71B mov eax, esi
    c.esi = Pop(c);  // 0005D71D pop esi
    c.ebp = Pop(c);  // 0005D71E pop ebp
    c.edi = Pop(c);  // 0005D71F pop edi
    c.ebx = Pop(c);  // 0005D720 pop ebx
    c.ecx = Pop(c);  // 0005D721 pop ecx
    return Ret(c);  // 0005D722 ret
}

// inflate_trees_dynamic (0005D730)
// inflate_trees_dynamic(nl, nd, c, bl, bd, tl, td, hp, z): the literal/length tree from the first nl lengths (base
// and extra bits 0x007bbed8, 0x007bbf58) and the distance tree from the next nd (0x007bbfd8, 0x007bc050); each
// failure Z_DATA_ERROR with its message (the trees oversubscribed or incomplete, an empty distance tree with lengths),
// a lack of memory Z_MEM_ERROR. `e` the game's stack pointer at entry, as for inflate_trees_bits
void inflate_trees_dynamic(X86Context& c) {
    Push(c, c.ecx);  // 0005D730 push ecx
    Push(c, c.ebx);  // 0005D731 push ebx
    c.ebx = R32(c.esp + 0x2Cu);  // 0005D732 mov ebx, [esp+0x2C]
    c.eax = R32(c.ebx + 0x28u);  // 0005D736 mov eax, [ebx+0x28]
    Push(c, c.edi);  // 0005D739 push edi
    Push(c, 0x4u);  // 0005D73A push 0x04
    Push(c, 0x120u);  // 0005D73C push 0x120
    Push(c, c.eax);  // 0005D741 push eax
    W32(c.esp + 0x14u, 0x0u);  // 0005D742 mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(c.ebx + 0x20u), 0x0005D74D);  // 0005D74A call [ebx+0x20]
    c.edi = c.eax;  // 0005D74D mov edi, eax
    c.esp = c.esp + 0xCu;  // 0005D74F add esp, 0x0C
    if (c.edi == 0) {  // 0005D754 jnz 0x0005D75F
        c.edi = Pop(c);  // 0005D756 pop edi
        c.eax = 0xFFFFFFFCu;  // 0005D757 mov eax, 0xFFFFFFFC
        c.ebx = Pop(c);  // 0005D75C pop ebx
        c.ecx = Pop(c);  // 0005D75D pop ecx
        return Ret(c);  // 0005D75E ret
    }
    c.edx = R32(c.esp + 0x2Cu);  // 0005D75F mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x24u);  // 0005D763 mov eax, [esp+0x24]
    Push(c, c.ebp);  // 0005D767 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0005D768 mov ebp, [esp+0x14]
    Push(c, c.esi);  // 0005D76C push esi
    Push(c, c.edi);  // 0005D76D push edi
    c.ecx = c.esp + 0x14u;  // 0005D76E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0005D772 push ecx
    c.ecx = R32(c.esp + 0x28u);  // 0005D773 mov ecx, [esp+0x28]
    Push(c, c.edx);  // 0005D777 push edx
    Push(c, c.eax);  // 0005D778 push eax
    c.eax = R32(c.esp + 0x34u);  // 0005D779 mov eax, [esp+0x34]
    Push(c, 0x7BBF58u);  // 0005D77D push 0x7BBF58
    Push(c, 0x7BBED8u);  // 0005D782 push 0x7BBED8
    Push(c, 0x101u);  // 0005D787 push 0x101
    Push(c, c.ebp);  // 0005D78C push ebp
    CallAt(c, 0x0005D190, 0x0005D792);  // 0005D78D call 0x0005D190
    c.esi = c.eax;  // 0005D792 mov esi, eax
    c.esp = c.esp + 0x20u;  // 0005D794 add esp, 0x20
    if (c.esi != 0) goto loc_0005D870;  // 0005D799 jnz 0x0005D870
    c.ecx = R32(c.esp + 0x24u);  // 0005D79F mov ecx, [esp+0x24]
    if (R32(c.ecx) == 0x0u) goto loc_0005D894;  // 0005D7A6 jz 0x0005D894
    c.eax = R32(c.esp + 0x34u);  // 0005D7AC mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x30u);  // 0005D7B0 mov ecx, [esp+0x30]
    Push(c, c.edi);  // 0005D7B4 push edi
    c.edx = c.esp + 0x14u;  // 0005D7B5 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0005D7B9 push edx
    c.edx = R32(c.esp + 0x24u);  // 0005D7BA mov edx, [esp+0x24]
    Push(c, c.eax);  // 0005D7BE push eax
    c.eax = R32(c.esp + 0x2Cu);  // 0005D7BF mov eax, [esp+0x2C]
    Push(c, c.ecx);  // 0005D7C3 push ecx
    Push(c, 0x7BC050u);  // 0005D7C4 push 0x7BC050
    Push(c, 0x7BBFD8u);  // 0005D7C9 push 0x7BBFD8
    Push(c, c.esi);  // 0005D7CE push esi
    c.ecx = c.eax + c.ebp * 4;  // 0005D7CF lea ecx, [eax+ebp*4]
    c.eax = R32(c.esp + 0x44u);  // 0005D7D2 mov eax, [esp+0x44]
    Push(c, c.edx);  // 0005D7D6 push edx
    CallAt(c, 0x0005D190, 0x0005D7DC);  // 0005D7D7 call 0x0005D190
    c.esi = c.eax;  // 0005D7DC mov esi, eax
    c.esp = c.esp + 0x20u;  // 0005D7DE add esp, 0x20
    if (c.esi == 0) {  // 0005D7E3 jnz 0x0005D809
        c.ecx = R32(c.esp + 0x28u);  // 0005D7E5 mov ecx, [esp+0x28]
        if (R32(c.ecx) == 0x0u) {  // 0005D7EC jnz 0x0005D7F6
            if (c.ebp > 0x101u) goto loc_0005D851;  // 0005D7F4 jnbe 0x0005D851
        }
        c.edx = R32(c.ebx + 0x28u);  // 0005D7F6 mov edx, [ebx+0x28]
        Push(c, c.edi);  // 0005D7F9 push edi
        Push(c, c.edx);  // 0005D7FA push edx
        CallAt(c, R32(c.ebx + 0x24u), 0x0005D7FE);  // 0005D7FB call [ebx+0x24]
        c.esp = c.esp + 0x8u;  // 0005D7FE add esp, 0x08
        c.esi = Pop(c);  // 0005D801 pop esi
        c.ebp = Pop(c);  // 0005D802 pop ebp
        c.edi = Pop(c);  // 0005D803 pop edi
        c.eax = 0u;  // 0005D804 xor eax, eax
        c.ebx = Pop(c);  // 0005D806 pop ebx
        c.ecx = Pop(c);  // 0005D807 pop ecx
        return Ret(c);  // 0005D808 ret
    }
    if (c.esi == 0xFFFFFFFDu) {  // 0005D80C jnz 0x0005D828
        c.eax = R32(c.ebx + 0x28u);  // 0005D80E mov eax, [ebx+0x28]
        Push(c, c.edi);  // 0005D811 push edi
        Push(c, c.eax);  // 0005D812 push eax
        W32(c.ebx + 0x18u, 0x7BC198u);  // 0005D813 mov dword ptr [ebx+0x18], 0x7BC198
        CallAt(c, R32(c.ebx + 0x24u), 0x0005D81D);  // 0005D81A call [ebx+0x24]
        c.esp = c.esp + 0x8u;  // 0005D81D add esp, 0x08
        c.eax = c.esi;  // 0005D820 mov eax, esi
        c.esi = Pop(c);  // 0005D822 pop esi
        c.ebp = Pop(c);  // 0005D823 pop ebp
        c.edi = Pop(c);  // 0005D824 pop edi
        c.ebx = Pop(c);  // 0005D825 pop ebx
        c.ecx = Pop(c);  // 0005D826 pop ecx
        return Ret(c);  // 0005D827 ret
    }
    if (c.esi == 0xFFFFFFFBu) {  // 0005D82B jnz 0x0005D84C
        c.eax = R32(c.ebx + 0x28u);  // 0005D82D mov eax, [ebx+0x28]
        Push(c, c.edi);  // 0005D830 push edi
        Push(c, c.eax);  // 0005D831 push eax
        W32(c.ebx + 0x18u, 0x7BC17Cu);  // 0005D832 mov dword ptr [ebx+0x18], 0x7BC17C
        c.esi = 0xFFFFFFFDu;  // 0005D839 mov esi, 0xFFFFFFFD
        CallAt(c, R32(c.ebx + 0x24u), 0x0005D841);  // 0005D83E call [ebx+0x24]
        c.esp = c.esp + 0x8u;  // 0005D841 add esp, 0x08
        c.eax = c.esi;  // 0005D844 mov eax, esi
        c.esi = Pop(c);  // 0005D846 pop esi
        c.ebp = Pop(c);  // 0005D847 pop ebp
        c.edi = Pop(c);  // 0005D848 pop edi
        c.ebx = Pop(c);  // 0005D849 pop ebx
        c.ecx = Pop(c);  // 0005D84A pop ecx
        return Ret(c);  // 0005D84B ret
    }
    if (c.esi == 0xFFFFFFFCu) goto loc_0005D85D;  // 0005D84F jz 0x0005D85D
loc_0005D851:
    W32(c.ebx + 0x18u, 0x7BC158u);  // 0005D851 mov dword ptr [ebx+0x18], 0x7BC158
    c.esi = 0xFFFFFFFDu;  // 0005D858 mov esi, 0xFFFFFFFD
loc_0005D85D:
    c.eax = R32(c.ebx + 0x28u);  // 0005D85D mov eax, [ebx+0x28]
    Push(c, c.edi);  // 0005D860 push edi
    Push(c, c.eax);  // 0005D861 push eax
    CallAt(c, R32(c.ebx + 0x24u), 0x0005D865);  // 0005D862 call [ebx+0x24]
    c.esp = c.esp + 0x8u;  // 0005D865 add esp, 0x08
    c.eax = c.esi;  // 0005D868 mov eax, esi
    c.esi = Pop(c);  // 0005D86A pop esi
    c.ebp = Pop(c);  // 0005D86B pop ebp
    c.edi = Pop(c);  // 0005D86C pop edi
    c.ebx = Pop(c);  // 0005D86D pop ebx
    c.ecx = Pop(c);  // 0005D86E pop ecx
    return Ret(c);  // 0005D86F ret
loc_0005D870:
    if (c.esi == 0xFFFFFFFDu) {  // 0005D873 jnz 0x0005D88F
        c.ecx = R32(c.ebx + 0x28u);  // 0005D875 mov ecx, [ebx+0x28]
        Push(c, c.edi);  // 0005D878 push edi
        Push(c, c.ecx);  // 0005D879 push ecx
        W32(c.ebx + 0x18u, 0x7BC134u);  // 0005D87A mov dword ptr [ebx+0x18], 0x7BC134
        CallAt(c, R32(c.ebx + 0x24u), 0x0005D884);  // 0005D881 call [ebx+0x24]
        c.esp = c.esp + 0x8u;  // 0005D884 add esp, 0x08
        c.eax = c.esi;  // 0005D887 mov eax, esi
        c.esi = Pop(c);  // 0005D889 pop esi
        c.ebp = Pop(c);  // 0005D88A pop ebp
        c.edi = Pop(c);  // 0005D88B pop edi
        c.ebx = Pop(c);  // 0005D88C pop ebx
        c.ecx = Pop(c);  // 0005D88D pop ecx
        return Ret(c);  // 0005D88E ret
    }
    if (c.esi == 0xFFFFFFFCu) goto loc_0005D8A0;  // 0005D892 jz 0x0005D8A0
loc_0005D894:
    W32(c.ebx + 0x18u, 0x7BC114u);  // 0005D894 mov dword ptr [ebx+0x18], 0x7BC114
    c.esi = 0xFFFFFFFDu;  // 0005D89B mov esi, 0xFFFFFFFD
loc_0005D8A0:
    c.ecx = R32(c.ebx + 0x28u);  // 0005D8A0 mov ecx, [ebx+0x28]
    Push(c, c.edi);  // 0005D8A3 push edi
    Push(c, c.ecx);  // 0005D8A4 push ecx
    CallAt(c, R32(c.ebx + 0x24u), 0x0005D8A8);  // 0005D8A5 call [ebx+0x24]
    c.esp = c.esp + 0x8u;  // 0005D8A8 add esp, 0x08
    c.eax = c.esi;  // 0005D8AB mov eax, esi
    c.esi = Pop(c);  // 0005D8AD pop esi
    c.ebp = Pop(c);  // 0005D8AE pop ebp
    c.edi = Pop(c);  // 0005D8AF pop edi
    c.ebx = Pop(c);  // 0005D8B0 pop ebx
    c.ecx = Pop(c);  // 0005D8B1 pop ecx
    return Ret(c);  // 0005D8B2 ret
}

// inflate_flush (0005D8F0)
// zlib's inflate_flush: as much of the inflate window (blocks state s: +0x28 window, +0x2c end, +0x30 read, +0x34
// write) as fits copied out to the stream z (+0xc next_out): from read up to write, or to the end and then from the
// window's start (write back at the start too when it was at the end). The game keeps its read pointer in s's argument
// slot and the result in r's (slots from the entry esp); ecx and edx the output pointer as it leaves them (its local,
// popped into ecx)
void inflate_flush(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0005D8F0 push ecx
    Push(c, c.ebx);  // 0005D8F1 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 0005D8F2 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 0005D8F6 push ebp
    c.ebp = R32(c.ebx + 0x34u);  // 0005D8F7 mov ebp, [ebx+0x34]
    Push(c, c.esi);  // 0005D8FA push esi
    c.esi = R32(c.esp + 0x18u);  // 0005D8FB mov esi, [esp+0x18]
    c.eax = R32(c.esi + 0xCu);  // 0005D8FF mov eax, [esi+0x0C]
    Push(c, c.edi);  // 0005D902 push edi
    c.edi = R32(c.ebx + 0x30u);  // 0005D903 mov edi, [ebx+0x30]
    ua = c.edi; ub = c.ebp;
    W32(c.esp + 0x10u, c.eax);  // 0005D908 mov [esp+0x10], eax
    W32(c.esp + 0x18u, c.edi);  // 0005D90C mov [esp+0x18], edi
    if (ua > ub) {  // 0005D910 jbe 0x0005D915
        c.ebp = R32(c.ebx + 0x2Cu);  // 0005D912 mov ebp, [ebx+0x2C]
    }
    c.eax = R32(c.esi + 0x10u);  // 0005D915 mov eax, [esi+0x10]
    c.ebp = c.ebp - c.edi;  // 0005D918 sub ebp, edi
    if (c.ebp > c.eax) c.ebp = c.eax;  // 0005D91C cmovnbe ebp, eax
    if (c.ebp == 0) goto loc_0005D932;  // 0005D921 jz 0x0005D932
    if (R32(c.esp + 0x20u) != 0xFFFFFFFBu) goto loc_0005D932;  // 0005D928 jnz 0x0005D932
    W32(c.esp + 0x20u, 0x0u);  // 0005D92A mov dword ptr [esp+0x20], 0x00
loc_0005D932:
    c.edx = R32(c.esi + 0x14u);  // 0005D932 mov edx, [esi+0x14]
    c.eax = c.eax - c.ebp;  // 0005D935 sub eax, ebp
    c.edx = c.edx + c.ebp;  // 0005D937 add edx, ebp
    W32(c.esi + 0x10u, c.eax);  // 0005D939 mov [esi+0x10], eax
    W32(c.esi + 0x14u, c.edx);  // 0005D93C mov [esi+0x14], edx
    c.eax = R32(c.ebx + 0x38u);  // 0005D93F mov eax, [ebx+0x38]
    if (c.eax != 0) {  // 0005D944 jz 0x0005D957
        c.ecx = R32(c.ebx + 0x3Cu);  // 0005D946 mov ecx, [ebx+0x3C]
        Push(c, c.ebp);  // 0005D949 push ebp
        Push(c, c.edi);  // 0005D94A push edi
        Push(c, c.ecx);  // 0005D94B push ecx
        CallAt(c, c.eax, 0x0005D94E);  // 0005D94C call eax
        W32(c.ebx + 0x3Cu, c.eax);  // 0005D94E mov [ebx+0x3C], eax
        c.esp = c.esp + 0xCu;  // 0005D951 add esp, 0x0C
        W32(c.esi + 0x30u, c.eax);  // 0005D954 mov [esi+0x30], eax
    }
    c.eax = R32(c.esp + 0x18u);  // 0005D957 mov eax, [esp+0x18]
    c.esi = c.edi;  // 0005D95B mov esi, edi
    c.edi = R32(c.esp + 0x10u);  // 0005D95D mov edi, [esp+0x10]
    c.ecx = c.ebp;  // 0005D961 mov ecx, ebp
    c.edx = c.ecx;  // 0005D963 mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 0005D965 shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 0005D968 rep movsd
    c.ecx = c.edx;  // 0005D96A mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 0005D96C and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 0005D96F rep movsb
    c.edi = R32(c.esp + 0x10u);  // 0005D971 mov edi, [esp+0x10]
    c.ecx = R32(c.ebx + 0x2Cu);  // 0005D975 mov ecx, [ebx+0x2C]
    c.edi = c.edi + c.ebp;  // 0005D978 add edi, ebp
    c.eax = c.eax + c.ebp;  // 0005D97A add eax, ebp
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x10u, c.edi);  // 0005D97E mov [esp+0x10], edi
    if (ua != ub) goto loc_0005DA02;  // 0005D982 jnz 0x0005DA02
    ua = R32(c.ebx + 0x34u); ub = c.ecx;
    c.esi = R32(c.ebx + 0x28u);  // 0005D987 mov esi, [ebx+0x28]
    W32(c.esp + 0x18u, c.esi);  // 0005D98A mov [esp+0x18], esi
    if (ua == ub) {  // 0005D98E jnz 0x0005D993
        W32(c.ebx + 0x34u, c.esi);  // 0005D990 mov [ebx+0x34], esi
    }
    c.ebp = R32(c.ebx + 0x34u);  // 0005D993 mov ebp, [ebx+0x34]
    c.edi = R32(c.esp + 0x1Cu);  // 0005D996 mov edi, [esp+0x1C]
    c.eax = R32(c.edi + 0x10u);  // 0005D99A mov eax, [edi+0x10]
    c.ebp = c.ebp - c.esi;  // 0005D99D sub ebp, esi
    if (c.ebp > c.eax) c.ebp = c.eax;  // 0005D9A1 cmovnbe ebp, eax
    if (c.ebp == 0) goto loc_0005D9B7;  // 0005D9A6 jz 0x0005D9B7
    if (R32(c.esp + 0x20u) != 0xFFFFFFFBu) goto loc_0005D9B7;  // 0005D9AD jnz 0x0005D9B7
    W32(c.esp + 0x20u, 0x0u);  // 0005D9AF mov dword ptr [esp+0x20], 0x00
loc_0005D9B7:
    c.edx = R32(c.edi + 0x14u);  // 0005D9B7 mov edx, [edi+0x14]
    c.eax = c.eax - c.ebp;  // 0005D9BA sub eax, ebp
    c.edx = c.edx + c.ebp;  // 0005D9BC add edx, ebp
    W32(c.edi + 0x10u, c.eax);  // 0005D9BE mov [edi+0x10], eax
    W32(c.edi + 0x14u, c.edx);  // 0005D9C1 mov [edi+0x14], edx
    c.eax = R32(c.ebx + 0x38u);  // 0005D9C4 mov eax, [ebx+0x38]
    if (c.eax != 0) {  // 0005D9C9 jz 0x0005D9DC
        c.ecx = R32(c.ebx + 0x3Cu);  // 0005D9CB mov ecx, [ebx+0x3C]
        Push(c, c.ebp);  // 0005D9CE push ebp
        Push(c, c.esi);  // 0005D9CF push esi
        Push(c, c.ecx);  // 0005D9D0 push ecx
        CallAt(c, c.eax, 0x0005D9D3);  // 0005D9D1 call eax
        W32(c.ebx + 0x3Cu, c.eax);  // 0005D9D3 mov [ebx+0x3C], eax
        c.esp = c.esp + 0xCu;  // 0005D9D6 add esp, 0x0C
        W32(c.edi + 0x30u, c.eax);  // 0005D9D9 mov [edi+0x30], eax
    }
    c.eax = R32(c.esp + 0x10u);  // 0005D9DC mov eax, [esp+0x10]
    c.ecx = c.ebp;  // 0005D9E0 mov ecx, ebp
    c.edx = c.ecx;  // 0005D9E2 mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 0005D9E4 shr ecx, 0x02
    c.edi = c.eax;  // 0005D9E7 mov edi, eax
    x86_rep_movs(c, kernel::g_base, 4);  // 0005D9E9 rep movsd
    c.eax = c.eax + c.ebp;  // 0005D9EB add eax, ebp
    W32(c.esp + 0x10u, c.eax);  // 0005D9ED mov [esp+0x10], eax
    c.eax = R32(c.esp + 0x18u);  // 0005D9F1 mov eax, [esp+0x18]
    c.ecx = c.edx;  // 0005D9F5 mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 0005D9F7 and ecx, 0x03
    c.eax = c.eax + c.ebp;  // 0005D9FA add eax, ebp
    x86_rep_movs(c, kernel::g_base, 1);  // 0005D9FC rep movsb
    W32(c.esp + 0x18u, c.eax);  // 0005D9FE mov [esp+0x18], eax
loc_0005DA02:
    c.ecx = R32(c.esp + 0x1Cu);  // 0005DA02 mov ecx, [esp+0x1C]
    c.edx = R32(c.esp + 0x10u);  // 0005DA06 mov edx, [esp+0x10]
    c.edi = Pop(c);  // 0005DA0A pop edi
    c.esi = Pop(c);  // 0005DA0B pop esi
    W32(c.ecx + 0xCu, c.edx);  // 0005DA0C mov [ecx+0x0C], edx
    W32(c.ebx + 0x30u, c.eax);  // 0005DA0F mov [ebx+0x30], eax
    c.eax = R32(c.esp + 0x18u);  // 0005DA12 mov eax, [esp+0x18]
    c.ebp = Pop(c);  // 0005DA16 pop ebp
    c.ebx = Pop(c);  // 0005DA17 pop ebx
    c.ecx = Pop(c);  // 0005DA18 pop ecx
    return Ret(c);  // 0005DA19 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00059390) { decomp::exact::deflate_fast(ctx); }
DECOMP_FUNC(00059AF0) { decomp::exact::deflateReset(ctx); }
DECOMP_FUNC(00059DF0) { decomp::exact::deflateInit2_(ctx); }
DECOMP_FUNC(00059FE0) { decomp::exact::deflateInit_(ctx); }
DECOMP_FUNC(0005A010) { decomp::exact::inflate_blocks_reset(ctx); }
DECOMP_FUNC(0005A090) { decomp::exact::inflate_blocks_new(ctx); }
DECOMP_FUNC(0005ACC0) { decomp::exact::inflate_blocks_free(ctx); }
DECOMP_FUNC(0005AF00) { decomp::exact::zcalloc(ctx); }
DECOMP_FUNC(0005AF20) { decomp::exact::zcfree(ctx); }
DECOMP_FUNC(0005B080) { decomp::exact::gen_bitlen(ctx); }
DECOMP_FUNC(0005B8B0) { decomp::exact::send_all_trees(ctx); }
DECOMP_FUNC(0005BBD0) { decomp::exact::compress_block(ctx); }
DECOMP_FUNC(0005C190) { decomp::exact::copy_block(ctx); }
DECOMP_FUNC(0005C310) { decomp::exact::build_tree(ctx); }
DECOMP_FUNC(0005C510) { decomp::exact::build_bl_tree(ctx); }
DECOMP_FUNC(0005C580) { decomp::exact::_tr_stored_block(ctx); }
DECOMP_FUNC(0005C620) { decomp::exact::_tr_align(ctx); }
DECOMP_FUNC(0005C820) { decomp::exact::_tr_flush_block(ctx); }
DECOMP_FUNC(0005CA10) { decomp::exact::inflate_codes_new(ctx); }
DECOMP_FUNC(0005D170) { decomp::exact::inflate_codes_free(ctx); }
DECOMP_FUNC(0005D680) { decomp::exact::inflate_trees_bits(ctx); }
DECOMP_FUNC(0005D730) { decomp::exact::inflate_trees_dynamic(ctx); }
DECOMP_FUNC(0005D8F0) { decomp::exact::inflate_flush(ctx); }
