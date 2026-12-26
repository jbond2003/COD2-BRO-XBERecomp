// ui / fe_setup, agent 2 round 52: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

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

// FE_SetupBonusConceptsMenu (00326010): the bonus menu's concept art page: title, the mission items with their stamps, help bar, picture and three quads
void FE_SetupBonusConceptsMenu(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x24u;  // 00326010 sub esp, 0x24
    Push(c, c.ebx);  // 00326013 push ebx
    Push(c, c.ebp);  // 00326014 push ebp
    Push(c, c.esi);  // 00326015 push esi
    Push(c, c.edi);  // 00326016 push edi
    c.edi = c.eax;  // 00326017 mov edi, eax
    c.esi = c.ecx;  // 00326019 mov esi, ecx
    Push(c, 0x2u);  // 0032601B push 0x02
    W32(c.esi + 0x34u, c.edi);  // 0032601D mov [esi+0x34], edi
    CallAt(c, 0x00310070, 0x00326025);  // 00326020 call 0x00310070
    c.eax = R32(c.esi + 0x34u);  // 00326025 mov eax, [esi+0x34]
    Push(c, c.eax);  // 00326028 push eax
    c.ebx = 0x82B3A0u;  // 00326029 mov ebx, 0x82B3A0
    CallAt(c, 0x003215C0, 0x00326033);  // 0032602E call 0x003215C0
    c.edx = R32(c.eax);  // 00326033 mov edx, [eax]
    Push(c, 0x82BB9Cu);  // 00326035 push 0x82BB9C
    c.ecx = c.eax;  // 0032603A mov ecx, eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x0032603F);  // 0032603C call [edx+0x6C]
    c.eax = R32(c.esi + 0x34u);  // 0032603F mov eax, [esi+0x34]
    Push(c, c.eax);  // 00326042 push eax
    CallAt(c, 0x003215C0, 0x00326048);  // 00326043 call 0x003215C0
    c.edx = R32(c.eax);  // 00326048 mov edx, [eax]
    W8(c.esp + 0x10u, uint8_t(0x19u));  // 0032604A mov byte ptr [esp+0x10], 0x19
    W8(c.esp + 0x11u, uint8_t(0x21u));  // 0032604F mov byte ptr [esp+0x11], 0x21
    W8(c.esp + 0x12u, uint8_t(0x28u));  // 00326054 mov byte ptr [esp+0x12], 0x28
    W8(c.esp + 0x13u, uint8_t(0xFFu));  // 00326059 mov byte ptr [esp+0x13], 0xFF
    c.ecx = R32(c.esp + 0x10u);  // 0032605E mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 00326062 push ecx
    c.ecx = c.eax;  // 00326063 mov ecx, eax
    CallAt(c, R32(c.edx + 0x90u), 0x0032606B);  // 00326065 call [edx+0x90]
    c.edx = R32(c.esi + 0x34u);  // 0032606B mov edx, [esi+0x34]
    c.edi = R32(c.esi);  // 0032606E mov edi, [esi]
    Push(c, 0x0u);  // 00326070 push 0x00
    Push(c, c.edx);  // 00326072 push edx
    c.ebx = 0x82B394u;  // 00326073 mov ebx, 0x82B394
    CallAt(c, 0x003215C0, 0x0032607D);  // 00326078 call 0x003215C0
    Push(c, c.eax);  // 0032607D push eax
    Push(c, 0x0u);  // 0032607E push 0x00
    c.ecx = c.esi;  // 00326080 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00326085);  // 00326082 call [edi+0x04]
    c.eax = R32(c.esi + 0x34u);  // 00326085 mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 00326088 mov edi, [esi]
    Push(c, 0x0u);  // 0032608A push 0x00
    Push(c, c.eax);  // 0032608C push eax
    c.ebx = 0x82B384u;  // 0032608D mov ebx, 0x82B384
    CallAt(c, 0x003215C0, 0x00326097);  // 00326092 call 0x003215C0
    Push(c, c.eax);  // 00326097 push eax
    Push(c, 0x1u);  // 00326098 push 0x01
    c.ecx = c.esi;  // 0032609A mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x0032609F);  // 0032609C call [edi+0x04]
    c.ecx = R32(c.esi + 0x34u);  // 0032609F mov ecx, [esi+0x34]
    c.edi = R32(c.esi);  // 003260A2 mov edi, [esi]
    Push(c, 0x0u);  // 003260A4 push 0x00
    Push(c, c.ecx);  // 003260A6 push ecx
    c.ebx = 0x82B36Cu;  // 003260A7 mov ebx, 0x82B36C
    CallAt(c, 0x003215C0, 0x003260B1);  // 003260AC call 0x003215C0
    Push(c, c.eax);  // 003260B1 push eax
    Push(c, 0x2u);  // 003260B2 push 0x02
    c.ecx = c.esi;  // 003260B4 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x003260B9);  // 003260B6 call [edi+0x04]
    c.edx = R32(c.esi + 0x34u);  // 003260B9 mov edx, [esi+0x34]
    c.edi = R32(c.esi);  // 003260BC mov edi, [esi]
    Push(c, 0x0u);  // 003260BE push 0x00
    Push(c, c.edx);  // 003260C0 push edx
    c.ebx = 0x82B358u;  // 003260C1 mov ebx, 0x82B358
    CallAt(c, 0x003215C0, 0x003260CB);  // 003260C6 call 0x003215C0
    Push(c, c.eax);  // 003260CB push eax
    Push(c, 0x3u);  // 003260CC push 0x03
    c.ecx = c.esi;  // 003260CE mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x003260D3);  // 003260D0 call [edi+0x04]
    c.eax = R32(c.esi + 0x34u);  // 003260D3 mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 003260D6 mov edi, [esi]
    Push(c, 0x0u);  // 003260D8 push 0x00
    Push(c, c.eax);  // 003260DA push eax
    c.ebx = 0x82B344u;  // 003260DB mov ebx, 0x82B344
    CallAt(c, 0x003215C0, 0x003260E5);  // 003260E0 call 0x003215C0
    Push(c, c.eax);  // 003260E5 push eax
    Push(c, 0x4u);  // 003260E6 push 0x04
    c.ecx = c.esi;  // 003260E8 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x003260ED);  // 003260EA call [edi+0x04]
    c.edi = R32(c.esi);  // 003260ED mov edi, [esi]
    Push(c, 0x0u);  // 003260EF push 0x00
    c.ecx = R32(c.esi + 0x34u);  // 003260F1 mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 003260F4 push ecx
    c.ebx = 0x82B338u;  // 003260F5 mov ebx, 0x82B338
    CallAt(c, 0x003215C0, 0x003260FF);  // 003260FA call 0x003215C0
    Push(c, c.eax);  // 003260FF push eax
    Push(c, 0x5u);  // 00326100 push 0x05
    c.ecx = c.esi;  // 00326102 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00326107);  // 00326104 call [edi+0x04]
    c.edx = R32(c.esi + 0x34u);  // 00326107 mov edx, [esi+0x34]
    c.edi = R32(c.esi);  // 0032610A mov edi, [esi]
    Push(c, 0x0u);  // 0032610C push 0x00
    Push(c, c.edx);  // 0032610E push edx
    c.ebx = 0x82B324u;  // 0032610F mov ebx, 0x82B324
    CallAt(c, 0x003215C0, 0x00326119);  // 00326114 call 0x003215C0
    Push(c, c.eax);  // 00326119 push eax
    Push(c, 0x6u);  // 0032611A push 0x06
    c.ecx = c.esi;  // 0032611C mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00326121);  // 0032611E call [edi+0x04]
    c.eax = R32(c.esi + 0x34u);  // 00326121 mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 00326124 mov edi, [esi]
    Push(c, 0x0u);  // 00326126 push 0x00
    Push(c, c.eax);  // 00326128 push eax
    c.ebx = 0x82B314u;  // 00326129 mov ebx, 0x82B314
    CallAt(c, 0x003215C0, 0x00326133);  // 0032612E call 0x003215C0
    Push(c, c.eax);  // 00326133 push eax
    Push(c, 0x7u);  // 00326134 push 0x07
    c.ecx = c.esi;  // 00326136 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x0032613B);  // 00326138 call [edi+0x04]
    c.ecx = R32(c.esi + 0x34u);  // 0032613B mov ecx, [esi+0x34]
    c.edi = R32(c.esi);  // 0032613E mov edi, [esi]
    Push(c, 0x0u);  // 00326140 push 0x00
    Push(c, c.ecx);  // 00326142 push ecx
    c.ebx = 0x82B300u;  // 00326143 mov ebx, 0x82B300
    CallAt(c, 0x003215C0, 0x0032614D);  // 00326148 call 0x003215C0
    Push(c, c.eax);  // 0032614D push eax
    Push(c, 0x8u);  // 0032614E push 0x08
    c.ecx = c.esi;  // 00326150 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00326155);  // 00326152 call [edi+0x04]
    c.edx = R32(c.esi + 0x34u);  // 00326155 mov edx, [esi+0x34]
    c.edi = R32(c.esi);  // 00326158 mov edi, [esi]
    Push(c, 0x0u);  // 0032615A push 0x00
    Push(c, c.edx);  // 0032615C push edx
    c.ebx = 0x82B2F4u;  // 0032615D mov ebx, 0x82B2F4
    CallAt(c, 0x003215C0, 0x00326167);  // 00326162 call 0x003215C0
    Push(c, c.eax);  // 00326167 push eax
    Push(c, 0x9u);  // 00326168 push 0x09
    c.ecx = c.esi;  // 0032616A mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x0032616F);  // 0032616C call [edi+0x04]
    c.eax = R32(c.esi + 0x34u);  // 0032616F mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 00326172 mov edi, [esi]
    Push(c, 0x0u);  // 00326174 push 0x00
    Push(c, c.eax);  // 00326176 push eax
    c.ebx = 0x82B2E0u;  // 00326177 mov ebx, 0x82B2E0
    CallAt(c, 0x003215C0, 0x00326181);  // 0032617C call 0x003215C0
    Push(c, c.eax);  // 00326181 push eax
    Push(c, 0xAu);  // 00326182 push 0x0A
    c.ecx = c.esi;  // 00326184 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00326189);  // 00326186 call [edi+0x04]
    c.ecx = R32(c.esi + 0x34u);  // 00326189 mov ecx, [esi+0x34]
    c.edi = R32(c.esi);  // 0032618C mov edi, [esi]
    Push(c, 0x0u);  // 0032618E push 0x00
    Push(c, c.ecx);  // 00326190 push ecx
    c.ebx = 0x82B2D0u;  // 00326191 mov ebx, 0x82B2D0
    CallAt(c, 0x003215C0, 0x0032619B);  // 00326196 call 0x003215C0
    Push(c, c.eax);  // 0032619B push eax
    Push(c, 0xBu);  // 0032619C push 0x0B
    c.ecx = c.esi;  // 0032619E mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x003261A3);  // 003261A0 call [edi+0x04]
    c.edx = R32(c.esi + 0x34u);  // 003261A3 mov edx, [esi+0x34]
    c.edi = R32(c.esi);  // 003261A6 mov edi, [esi]
    Push(c, 0x0u);  // 003261A8 push 0x00
    Push(c, c.edx);  // 003261AA push edx
    c.ebx = 0x82B2BCu;  // 003261AB mov ebx, 0x82B2BC
    CallAt(c, 0x003215C0, 0x003261B5);  // 003261B0 call 0x003215C0
    Push(c, c.eax);  // 003261B5 push eax
    Push(c, 0xCu);  // 003261B6 push 0x0C
    c.ecx = c.esi;  // 003261B8 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x003261BD);  // 003261BA call [edi+0x04]
    c.edi = 0x1u;  // 003261BD mov edi, 0x01
    c.ebx = 0u;  // 003261C2 xor ebx, ebx
    c.ebp = c.esi + 0x48u;  // 003261C4 lea ebp, [esi+0x48]
    W32(c.esp + 0x10u, 0xDu);  // 003261C7 mov dword ptr [esp+0x10], 0x0D
loc_003261D0:
    Push(c, c.edi);  // 003261D0 push edi
    c.eax = c.esp + 0x18u;  // 003261D1 lea eax, [esp+0x18]
    Push(c, 0x82B3B0u);  // 003261D5 push 0x82B3B0
    Push(c, c.eax);  // 003261DA push eax
    CallAt(c, 0x001EE901, 0x003261E0);  // 003261DB call 0x001EE901
    c.ecx = R32(c.esi + 0x4u);  // 003261E0 mov ecx, [esi+0x04]
    c.ecx = R32(c.ebx + c.ecx * 1);  // 003261E3 mov ecx, [ebx+ecx*1]
    c.edx = R32(c.ecx);  // 003261E6 mov edx, [ecx]
    c.esp = c.esp + 0xCu;  // 003261E8 add esp, 0x0C
    c.eax = c.esp + 0x14u;  // 003261EB lea eax, [esp+0x14]
    Push(c, c.eax);  // 003261EF push eax
    CallAt(c, R32(c.edx + 0x30u), 0x003261F3);  // 003261F0 call [edx+0x30]
    Push(c, c.edi);  // 003261F3 push edi
    c.ecx = c.esp + 0x18u;  // 003261F4 lea ecx, [esp+0x18]
    Push(c, 0x82B2ACu);  // 003261F8 push 0x82B2AC
    Push(c, c.ecx);  // 003261FD push ecx
    CallAt(c, 0x001EE901, 0x00326203);  // 003261FE call 0x001EE901
    c.eax = R32(c.esi + 0x34u);  // 00326203 mov eax, [esi+0x34]
    c.esp = c.esp + 0xCu;  // 00326206 add esp, 0x0C
    c.edx = c.esp + 0x14u;  // 00326209 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0032620D push edx
    CallAt(c, 0x00321650, 0x00326213);  // 0032620E call 0x00321650
    W32(c.ebp, c.eax);  // 00326213 mov [ebp], eax
    c.edx = R32(c.eax);  // 00326216 mov edx, [eax]
    Push(c, 0x0u);  // 00326218 push 0x00
    c.ecx = c.eax;  // 0032621A mov ecx, eax
    CallAt(c, R32(c.edx + 0x7Cu), 0x0032621F);  // 0032621C call [edx+0x7C]
    c.eax = R32(c.esp + 0x10u);  // 0032621F mov eax, [esp+0x10]
    c.ebx = c.ebx + 0x4u;  // 00326223 add ebx, 0x04
    c.ebp = c.ebp + 0x4u;  // 00326226 add ebp, 0x04
    c.edi = c.edi + 1u;  // 00326229 inc edi
    c.eax = c.eax - 1u;  // 0032622A dec eax
    ua = c.eax;
    W32(c.esp + 0x10u, c.eax);  // 0032622B mov [esp+0x10], eax
    if (ua != 0) goto loc_003261D0;  // 0032622F jnz 0x003261D0
    c.eax = R32(c.esi + 0x34u);  // 00326231 mov eax, [esi+0x34]
    Push(c, c.eax);  // 00326234 push eax
    c.ebx = 0x82CBD0u;  // 00326235 mov ebx, 0x82CBD0
    CallAt(c, 0x003215C0, 0x0032623F);  // 0032623A call 0x003215C0
    Push(c, 0x98u);  // 0032623F push 0x98
    c.edi = c.eax;  // 00326244 mov edi, eax
    CallAt(c, 0x00042C10, 0x0032624B);  // 00326246 call 0x00042C10
    c.ebx = c.eax;  // 0032624B mov ebx, eax
    c.esp = c.esp + 0x4u;  // 0032624D add esp, 0x04
    if (c.ebx != 0) {  // 00326252 jz 0x003262AB
        c.edx = R32(c.edi);  // 00326254 mov edx, [edi]
        c.eax = c.esp + 0x10u;  // 00326256 lea eax, [esp+0x10]
        Push(c, c.eax);  // 0032625A push eax
        c.ecx = c.edi;  // 0032625B mov ecx, edi
        CallAt(c, R32(c.edx + 0xB4u), 0x00326263);  // 0032625D call [edx+0xB4]
        c.ecx = R32(c.eax);  // 00326263 mov ecx, [eax]
        c.edx = R32(c.edi);  // 00326265 mov edx, [edi]
        Push(c, c.ecx);  // 00326267 push ecx
        c.ecx = c.edi;  // 00326268 mov ecx, edi
        CallAt(c, R32(c.edx + 0xA4u), 0x00326270);  // 0032626A call [edx+0xA4]
        c.eax = R32(c.edi);  // 00326270 mov eax, [edi]
        Push(c, c.ecx);  // 00326272 push ecx
        FstpF(c, c.esp);  // 00326273 fstp [esp]
        Push(c, 0x0u);  // 00326276 push 0x00
        Push(c, 0x0u);  // 00326278 push 0x00
        c.ecx = c.edi;  // 0032627A mov ecx, edi
        CallAt(c, R32(c.eax + 0xCCu), 0x00326282);  // 0032627C call [eax+0xCC]
        c.edx = R32(c.edi);  // 00326282 mov edx, [edi]
        Push(c, c.ecx);  // 00326284 push ecx
        c.ecx = c.edi;  // 00326285 mov ecx, edi
        FstpF(c, c.esp);  // 00326287 fstp [esp]
        CallAt(c, R32(c.edx + 0xC8u), 0x00326290);  // 0032628A call [edx+0xC8]
        c.eax = R32(c.edi);  // 00326290 mov eax, [edi]
        Push(c, c.ecx);  // 00326292 push ecx
        c.ecx = c.edi;  // 00326293 mov ecx, edi
        FstpF(c, c.esp);  // 00326295 fstp [esp]
        CallAt(c, R32(c.eax + 0xB0u), 0x0032629E);  // 00326298 call [eax+0xB0]
        Push(c, c.eax);  // 0032629E push eax
        Push(c, c.ebx);  // 0032629F push ebx
        c.ecx = 0u;  // 003262A0 xor ecx, ecx
        c.edx = 0u;  // 003262A2 xor edx, edx
        CallAt(c, 0x00320690, 0x003262A9);  // 003262A4 call 0x00320690
        goto loc_003262AD;  // 003262A9 jmp 0x003262AD
    }
    c.eax = 0u;  // 003262AB xor eax, eax
loc_003262AD:
    W32(c.esi + 0x38u, c.eax);  // 003262AD mov [esi+0x38], eax
    c.edx = R32(c.eax);  // 003262B0 mov edx, [eax]
    Push(c, 0x1u);  // 003262B2 push 0x01
    c.ecx = c.eax;  // 003262B4 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x003262BC);  // 003262B6 call [edx+0x13C]
    c.ecx = R32(c.esi + 0x38u);  // 003262BC mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 003262BF mov eax, [ecx]
    Push(c, 0x82B618u);  // 003262C1 push 0x82B618
    CallAt(c, R32(c.eax + 0x6Cu), 0x003262C9);  // 003262C6 call [eax+0x6C]
    c.ecx = R32(c.esi + 0x34u);  // 003262C9 mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 003262CC push ecx
    c.ebx = 0x82BA30u;  // 003262CD mov ebx, 0x82BA30
    CallAt(c, 0x003215C0, 0x003262D7);  // 003262D2 call 0x003215C0
    W8(c.esp + 0x10u, uint8_t(0x19u));  // 003262D7 mov byte ptr [esp+0x10], 0x19
    W8(c.esp + 0x11u, uint8_t(0x21u));  // 003262DC mov byte ptr [esp+0x11], 0x21
    W8(c.esp + 0x12u, uint8_t(0x28u));  // 003262E1 mov byte ptr [esp+0x12], 0x28
    W8(c.esp + 0x13u, uint8_t(0xFFu));  // 003262E6 mov byte ptr [esp+0x13], 0xFF
    c.ecx = R32(c.esp + 0x10u);  // 003262EB mov ecx, [esp+0x10]
    W32(c.esi + 0x3Cu, c.eax);  // 003262EF mov [esi+0x3C], eax
    c.edx = R32(c.eax);  // 003262F2 mov edx, [eax]
    Push(c, c.ecx);  // 003262F4 push ecx
    c.ecx = c.eax;  // 003262F5 mov ecx, eax
    CallAt(c, R32(c.edx + 0x90u), 0x003262FD);  // 003262F7 call [edx+0x90]
    c.eax = R32(c.esi + 0x34u);  // 003262FD mov eax, [esi+0x34]
    Push(c, 0x82BA40u);  // 00326300 push 0x82BA40
    CallAt(c, 0x00321650, 0x0032630A);  // 00326305 call 0x00321650
    c.edi = c.eax;  // 0032630A mov edi, eax
    c.edx = R32(c.edi);  // 0032630C mov edx, [edi]
    c.ecx = c.edi;  // 0032630E mov ecx, edi
    CallAt(c, R32(c.edx + 0xB0u), 0x00326316);  // 00326310 call [edx+0xB0]
    CallAt(c, 0x001F0BF4, 0x0032631B);  // 00326316 call 0x001F0BF4
    W32(c.esi + 0x1FCu, c.eax);  // 0032631B mov [esi+0x1FC], eax
    c.eax = R32(c.edi);  // 00326321 mov eax, [edi]
    c.ecx = c.edi;  // 00326323 mov ecx, edi
    CallAt(c, R32(c.eax + 0xB4u), 0x0032632B);  // 00326325 call [eax+0xB4]
    CallAt(c, 0x001F0BF4, 0x00326330);  // 0032632B call 0x001F0BF4
    W32(c.esi + 0x200u, c.eax);  // 00326330 mov [esi+0x200], eax
    c.edx = R32(c.edi);  // 00326336 mov edx, [edi]
    c.ecx = c.edi;  // 00326338 mov ecx, edi
    CallAt(c, R32(c.edx + 0x9Cu), 0x00326340);  // 0032633A call [edx+0x9C]
    { uint32_t ea = (uint32_t)(c.esi + 0x1FCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00326340 fild [esi+0x1FC]
    { uint32_t ea = (uint32_t)(0x83ECB0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint64_t>(ea)))); }  // 00326346 fmul [0x0083ECB0]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Sub(d, s)); x87_pop(c); }  // 0032634C fsubp st1, st0
    CallAt(c, 0x001F0BF4, 0x00326353);  // 0032634E call 0x001F0BF4
    W32(c.esi + 0x204u, c.eax);  // 00326353 mov [esi+0x204], eax
    c.eax = R32(c.edi);  // 00326359 mov eax, [edi]
    c.ecx = c.edi;  // 0032635B mov ecx, edi
    CallAt(c, R32(c.eax + 0xA0u), 0x00326363);  // 0032635D call [eax+0xA0]
    { uint32_t ea = (uint32_t)(c.esi + 0x200u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00326363 fild [esi+0x200]
    { uint32_t ea = (uint32_t)(0x83ECB0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint64_t>(ea)))); }  // 00326369 fmul [0x0083ECB0]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Sub(d, s)); x87_pop(c); }  // 0032636F fsubp st1, st0
    CallAt(c, 0x001F0BF4, 0x00326376);  // 00326371 call 0x001F0BF4
    W32(c.esi + 0x208u, c.eax);  // 00326376 mov [esi+0x208], eax
    c.edx = R32(c.edi);  // 0032637C mov edx, [edi]
    Push(c, 0x0u);  // 0032637E push 0x00
    c.ecx = c.edi;  // 00326380 mov ecx, edi
    CallAt(c, R32(c.edx + 0x7Cu), 0x00326385);  // 00326382 call [edx+0x7C]
    c.edi = c.esi + 0xD0u;  // 00326385 lea edi, [esi+0xD0]
    Push(c, c.edi);  // 0032638B push edi
    CallAt(c, 0x0005DDB0, 0x00326391);  // 0032638C call 0x0005DDB0
    c.eax = R32(c.esi + 0x208u);  // 00326391 mov eax, [esi+0x208]
    c.edx = R32(c.esi + 0x200u);  // 00326397 mov edx, [esi+0x200]
    c.ecx = R32(c.esi + 0x204u);  // 0032639D mov ecx, [esi+0x204]
    c.edx = c.edx + c.eax;  // 003263A3 add edx, eax
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 003263A5 cvtsi2ss xmm0, edx
    c.edx = R32(c.esi + 0x1FCu);  // 003263A9 mov edx, [esi+0x1FC]
    W32(c.esp, c.xmm[0].u[0]);  // 003263AF movss [esp], xmm0
    c.esp = c.esp - 0xCu;  // 003263B4 sub esp, 0x0C
    c.edx = c.edx + c.ecx;  // 003263B7 add edx, ecx
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 003263B9 cvtsi2ss xmm0, edx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 003263BD movss [esp+0x08], xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 003263C3 cvtsi2ss xmm0, eax
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 003263C7 movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 003263CD cvtsi2ss xmm0, ecx
    W32(c.esp, c.xmm[0].u[0]);  // 003263D1 movss [esp], xmm0
    Push(c, c.edi);  // 003263D6 push edi
    CallAt(c, 0x0005DED0, 0x003263DC);  // 003263D7 call 0x0005DED0
    Push(c, 0x0u);  // 003263DC push 0x00
    Push(c, c.edi);  // 003263DE push edi
    CallAt(c, 0x0005DF20, 0x003263E4);  // 003263DF call 0x0005DF20
    c.edi = c.esi + 0x134u;  // 003263E4 lea edi, [esi+0x134]
    Push(c, c.edi);  // 003263EA push edi
    CallAt(c, 0x0005DDB0, 0x003263F0);  // 003263EB call 0x0005DDB0
    Push(c, 0x44160000u);  // 003263F0 push 0x44160000
    Push(c, 0x44200000u);  // 003263F5 push 0x44200000
    Push(c, 0xC28C0000u);  // 003263FA push 0xC28C0000
    Push(c, 0x0u);  // 003263FF push 0x00
    Push(c, c.edi);  // 00326401 push edi
    CallAt(c, 0x0005DED0, 0x00326407);  // 00326402 call 0x0005DED0
    Push(c, 0x0u);  // 00326407 push 0x00
    Push(c, c.edi);  // 00326409 push edi
    CallAt(c, 0x0005DF20, 0x0032640F);  // 0032640A call 0x0005DF20
    c.esi = c.esi + 0x198u;  // 0032640F add esi, 0x198
    Push(c, c.esi);  // 00326415 push esi
    CallAt(c, 0x0005DDB0, 0x0032641B);  // 00326416 call 0x0005DDB0
    c.esp = c.esp + 0x40u;  // 0032641B add esp, 0x40
    Push(c, 0x43F00000u);  // 0032641E push 0x43F00000
    Push(c, 0x44200000u);  // 00326423 push 0x44200000
    Push(c, 0x0u);  // 00326428 push 0x00
    Push(c, 0x0u);  // 0032642A push 0x00
    Push(c, c.esi);  // 0032642C push esi
    CallAt(c, 0x0005DED0, 0x00326432);  // 0032642D call 0x0005DED0
    Push(c, 0xFF000000u);  // 00326432 push 0xFF000000
    Push(c, c.esi);  // 00326437 push esi
    CallAt(c, 0x0005DEB0, 0x0032643D);  // 00326438 call 0x0005DEB0
    Push(c, 0x3F800000u);  // 0032643D push 0x3F800000
    Push(c, c.esi);  // 00326442 push esi
    CallAt(c, 0x0005DF20, 0x00326448);  // 00326443 call 0x0005DF20
    c.esp = c.esp + 0x24u;  // 00326448 add esp, 0x24
    c.edi = Pop(c);  // 0032644B pop edi
    c.esi = Pop(c);  // 0032644C pop esi
    c.ebp = Pop(c);  // 0032644D pop ebp
    c.ebx = Pop(c);  // 0032644E pop ebx
    c.esp = c.esp + 0x24u;  // 0032644F add esp, 0x24
    return Ret(c);  // 00326452 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00326010) { decomp::FE_SetupBonusConceptsMenu(ctx); }
