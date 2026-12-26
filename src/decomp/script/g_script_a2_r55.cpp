// script / g_script, agent 2 round 55: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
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

// Bro_combat__rechamber (001C6040): (an actor) script thread: works the bolt after a shot: the anim by its stance and by the cover it is in (left, right or crouch, idle set a or b), the sound and note tracks, then its rechamber field cleared and the notify that it is done
void Bro_combat__rechamber(X86Context& c) {
    c.eax = R32(c.fs_base);  // 001C6040 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 001C6046 push 0xFFFFFFFF
    Push(c, 0x3715EFu);  // 001C6048 push 0x3715EF
    Push(c, c.eax);  // 001C604D push eax
    W32(c.fs_base, c.esp);  // 001C604E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 001C6055 sub esp, 0x1C
    Push(c, c.ebx);  // 001C6058 push ebx
    Push(c, c.esi);  // 001C6059 push esi
    c.esi = R32(c.esp + 0x34u);  // 001C605A mov esi, [esp+0x34]
    Push(c, c.edi);  // 001C605E push edi
    Push(c, 0x5E12D3D2u);  // 001C605F push 0x5E12D3D2
    Push(c, c.esi);  // 001C6064 push esi
    CallAt(c, R32(0x922188u), 0x001C606B);  // 001C6065 call [0x00922188]
    Push(c, 0x7B4E7F7u);  // 001C606B push 0x7B4E7F7
    Push(c, c.esi);  // 001C6070 push esi
    CallAt(c, R32(0x922188u), 0x001C6077);  // 001C6071 call [0x00922188]
    c.esp = c.esp + 0x10u;  // 001C6077 add esp, 0x10
    Push(c, 0x82C0E0u);  // 001C607A push 0x82C0E0
    Push(c, c.esi);  // 001C607F push esi
    CallAt(c, 0x0011DB20, 0x001C6085);  // 001C6080 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001C6085 add esp, 0x04
    if (c.eax == 0) {  // 001C608A jnz 0x001C6091
        c.eax = 0x922E94u;  // 001C608C mov eax, 0x922E94
    }
    Push(c, 0xC25F482Cu);  // 001C6091 push 0xC25F482C
    c.ecx = c.eax;  // 001C6096 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001C609D);  // 001C6098 call 0x00458DA0
    c.ecx = c.eax;  // 001C609D mov ecx, eax
    CallAt(c, 0x0011DD20, 0x001C60A4);  // 001C609F call 0x0011DD20
    Push(c, c.esi);  // 001C60A4 push esi
    CallAt(c, 0x0011DB20, 0x001C60AA);  // 001C60A5 call 0x0011DB20
    c.edi = c.eax;  // 001C60AA mov edi, eax
    c.esp = c.esp + 0x4u;  // 001C60AC add esp, 0x04
    if (c.edi == 0) {  // 001C60B1 jnz 0x001C60B8
        c.edi = 0x922E94u;  // 001C60B3 mov edi, 0x922E94
    }
    Push(c, 0x2181000Bu);  // 001C60B8 push 0x2181000B
    c.ecx = c.edi;  // 001C60BD mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001C60C4);  // 001C60BF call 0x0011DB70
    if (c.eax == 0) {  // 001C60C6 jnz 0x001C60DA
        c.eax = R32(0x922EB4u);  // 001C60C8 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001C60CD push eax
        Push(c, 0x2181000Bu);  // 001C60CE push 0x2181000B
        c.ecx = c.edi;  // 001C60D3 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001C60DA);  // 001C60D5 call 0x0011EA10
    }
    if (R32(c.eax) == 0xC0C70454u) {  // 001C60E0 jnz 0x001C60EC
        Push(c, c.esi);  // 001C60E2 push esi
        CallAt(c, R32(0x9226A4u), 0x001C60E9);  // 001C60E3 call [0x009226A4]
        c.esp = c.esp + 0x4u;  // 001C60E9 add esp, 0x04
    }
    Push(c, c.esi);  // 001C60EC push esi
    CallAt(c, 0x0011DB20, 0x001C60F2);  // 001C60ED call 0x0011DB20
    c.edi = c.eax;  // 001C60F2 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001C60F4 add esp, 0x04
    if (c.edi == 0) {  // 001C60F9 jnz 0x001C6100
        c.edi = 0x922E94u;  // 001C60FB mov edi, 0x922E94
    }
    Push(c, 0x1DE0C645u);  // 001C6100 push 0x1DE0C645
    c.ecx = c.edi;  // 001C6105 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001C610C);  // 001C6107 call 0x0011DB70
    if (c.eax == 0) {  // 001C610E jnz 0x001C6122
        c.eax = R32(0x922EB4u);  // 001C6110 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001C6115 push eax
        Push(c, 0x1DE0C645u);  // 001C6116 push 0x1DE0C645
        c.ecx = c.edi;  // 001C611B mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001C6122);  // 001C611D call 0x0011EA10
    }
    Push(c, 0x3E4CCCCDu);  // 001C6122 push 0x3E4CCCCD
    CallAt(c, R32(0x922230u), 0x001C612D);  // 001C6127 call [0x00922230]
    c.esp = c.esp + 0x4u;  // 001C612D add esp, 0x04
    { uint32_t ea = (uint32_t)(0x83EC18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001C6130 fadd [0x0083EC18]
    Push(c, 0x82E058u);  // 001C6136 push 0x82E058
    Push(c, c.esi);  // 001C613B push esi
    FstpF(c, c.esp + 0x24u);  // 001C613C fstp [esp+0x24]
    CallAt(c, 0x0011DB20, 0x001C6145);  // 001C6140 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001C6145 add esp, 0x04
    if (c.eax == 0) {  // 001C614A jnz 0x001C6151
        c.eax = 0x922E94u;  // 001C614C mov eax, 0x922E94
    }
    Push(c, 0xC25F482Cu);  // 001C6151 push 0xC25F482C
    c.ecx = c.eax;  // 001C6156 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001C615D);  // 001C6158 call 0x00458DA0
    c.ecx = c.eax;  // 001C615D mov ecx, eax
    CallAt(c, 0x0011DD20, 0x001C6164);  // 001C615F call 0x0011DD20
    Push(c, c.esi);  // 001C6164 push esi
    CallAt(c, R32(0x922DC0u), 0x001C616B);  // 001C6165 call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001C616B add esp, 0x04
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 001C616E or ebx, 0xFFFFFFFF
    if (c.eax != 0x70B89A4u) {  // 001C6176 jz 0x001C6508
        if (c.eax != 0x738B1A5u) {  // 001C6181 jz 0x001C6471
            if (c.eax != 0xC1165808u) {  // 001C618C jz 0x001C61C6
                c.eax = R32(c.esp + 0x1Cu);  // 001C618E mov eax, [esp+0x1C]
                c.ecx = R32(0x8CD7DCu);  // 001C6192 mov ecx, [0x008CD7DC]
                c.edx = R32(0x8CE5ECu);  // 001C6198 mov edx, [0x008CE5EC]
                Push(c, 0x0u);  // 001C619E push 0x00
                Push(c, c.eax);  // 001C61A0 push eax
                Push(c, 0x3E4CCCCDu);  // 001C61A1 push 0x3E4CCCCD
                Push(c, 0x3F800000u);  // 001C61A6 push 0x3F800000
                Push(c, c.ecx);  // 001C61AB push ecx
                Push(c, c.edx);  // 001C61AC push edx
                Push(c, 0x5E10573Au);  // 001C61AD push 0x5E10573A
                Push(c, c.esi);  // 001C61B2 push esi
                CallAt(c, R32(0x9225E4u), 0x001C61B9);  // 001C61B3 call [0x009225E4]
                c.esp = c.esp + 0x20u;  // 001C61B9 add esp, 0x20
                Push(c, 0x82677Cu);  // 001C61BC push 0x82677C
                goto loc_001C6717;  // 001C61C1 jmp 0x001C6717
            }
            Push(c, c.ecx);  // 001C61C6 push ecx
            c.eax = c.esp;  // 001C61C7 mov eax, esp
            W32(c.esp + 0x28u, c.esp);  // 001C61C9 mov [esp+0x28], esp
            W32(c.eax, c.esi);  // 001C61CD mov [eax], esi
            CallAt(c, 0x00190270, 0x001C61D4);  // 001C61CF call 0x00190270
            c.eax = R32(c.eax);  // 001C61D4 mov eax, [eax]
            c.esp = c.esp + 0x4u;  // 001C61D6 add esp, 0x04
            if (c.eax != 0x3124FE8Fu) {  // 001C61DE jz 0x001C63DA
                if (c.eax != 0x38948440u) {  // 001C61E9 jz 0x001C630D
                    if (c.eax != 0xA1CB941Du) {  // 001C61F4 jz 0x001C6266
                        c.eax = R32(c.esp + 0x1Cu);  // 001C61F6 mov eax, [esp+0x1C]
                        c.ecx = R32(0x8CD7DCu);  // 001C61FA mov ecx, [0x008CD7DC]
                        c.edx = R32(0x8CE5ECu);  // 001C6200 mov edx, [0x008CE5EC]
                        Push(c, c.eax);  // 001C6206 push eax
                        Push(c, 0x3E4CCCCDu);  // 001C6207 push 0x3E4CCCCD
                        Push(c, 0x3F800000u);  // 001C620C push 0x3F800000
                        Push(c, c.ecx);  // 001C6211 push ecx
                        Push(c, c.edx);  // 001C6212 push edx
                        c.eax = c.esp + 0x34u;  // 001C6213 lea eax, [esp+0x34]
                        Push(c, c.eax);  // 001C6217 push eax
                        c.ecx = c.esp + 0x50u;  // 001C6218 lea ecx, [esp+0x50]
                        Push(c, c.ecx);  // 001C621C push ecx
                        W32(c.esp + 0x3Cu, 0x5E10573Au);  // 001C621D mov dword ptr [esp+0x3C], 0x5E10573A
                        CallAt(c, 0x00181560, 0x001C622A);  // 001C6225 call 0x00181560
                        c.esp = c.esp + 0x1Cu;  // 001C622A add esp, 0x1C
                        Push(c, 0x826768u);  // 001C622D push 0x826768
                        Push(c, c.ecx);  // 001C6232 push ecx
                        c.eax = c.esp;  // 001C6233 mov eax, esp
                        W32(c.esp + 0x40u, c.esp);  // 001C6235 mov [esp+0x40], esp
                        W32(c.eax, c.esi);  // 001C6239 mov [eax], esi
                        CallAt(c, 0x00195910, 0x001C6240);  // 001C623B call 0x00195910
                        c.esp = c.esp + 0x4u;  // 001C6240 add esp, 0x04
                        c.ecx = c.eax;  // 001C6243 mov ecx, eax
                        CallAt(c, 0x0011DD20, 0x001C624A);  // 001C6245 call 0x0011DD20
                        Push(c, c.ecx);  // 001C624A push ecx
                        c.eax = c.esp;  // 001C624B mov eax, esp
                        W32(c.esp + 0x3Cu, c.esp);  // 001C624D mov [esp+0x3C], esp
                        W32(c.eax, c.esi);  // 001C6251 mov [eax], esi
                        CallAt(c, 0x001957E0, 0x001C6258);  // 001C6253 call 0x001957E0
                        c.esp = c.esp + 0x4u;  // 001C6258 add esp, 0x04
                        W32(c.eax, 0x0u);  // 001C625B mov dword ptr [eax], 0x00
                        goto loc_001C673C;  // 001C6261 jmp 0x001C673C
                    }
                    Push(c, c.ecx);  // 001C6266 push ecx
                    c.eax = c.esp;  // 001C6267 mov eax, esp
                    W32(c.esp + 0x28u, c.esp);  // 001C6269 mov [esp+0x28], esp
                    W32(c.eax, c.esi);  // 001C626D mov [eax], esi
                    CallAt(c, 0x00191D10, 0x001C6274);  // 001C626F call 0x00191D10
                    c.ecx = R32(c.eax);  // 001C6274 mov ecx, [eax]
                    c.esp = c.esp + 0x4u;  // 001C6276 add esp, 0x04
                    if (c.ecx == 0x61u) {  // 001C627C jnz 0x001C62BE
                        c.edx = R32(c.esp + 0x1Cu);  // 001C627E mov edx, [esp+0x1C]
                        c.eax = R32(0x8CD7DCu);  // 001C6282 mov eax, [0x008CD7DC]
                        c.ecx = R32(0x8CE3B8u);  // 001C6287 mov ecx, [0x008CE3B8]
                        Push(c, c.edx);  // 001C628D push edx
                        Push(c, 0x3E4CCCCDu);  // 001C628E push 0x3E4CCCCD
                        Push(c, 0x3F800000u);  // 001C6293 push 0x3F800000
                        Push(c, c.eax);  // 001C6298 push eax
                        Push(c, c.ecx);  // 001C6299 push ecx
                        c.edx = c.esp + 0x34u;  // 001C629A lea edx, [esp+0x34]
                        Push(c, c.edx);  // 001C629E push edx
                        c.eax = c.esp + 0x50u;  // 001C629F lea eax, [esp+0x50]
                        Push(c, c.eax);  // 001C62A3 push eax
                        W32(c.esp + 0x3Cu, 0x5E10573Au);  // 001C62A4 mov dword ptr [esp+0x3C], 0x5E10573A
                        CallAt(c, 0x00181560, 0x001C62B1);  // 001C62AC call 0x00181560
                        c.esp = c.esp + 0x1Cu;  // 001C62B1 add esp, 0x1C
                        Push(c, 0x826750u);  // 001C62B4 push 0x826750
                        goto loc_001C664D;  // 001C62B9 jmp 0x001C664D
                    }
                    Push(c, 0x826710u);  // 001C62BE push 0x826710
                    c.ecx = c.esp + 0x24u;  // 001C62C3 lea ecx, [esp+0x24]
                    CallAt(c, 0x0011EB50, 0x001C62CC);  // 001C62C7 call 0x0011EB50
                    Push(c, c.ecx);  // 001C62CC push ecx
                    c.eax = c.esp;  // 001C62CD mov eax, esp
                    W32(c.esp + 0x34u, 0x2u);  // 001C62CF mov dword ptr [esp+0x34], 0x02
                    W32(c.esp + 0x28u, c.esp);  // 001C62D7 mov [esp+0x28], esp
                    W32(c.eax, c.esi);  // 001C62DB mov [eax], esi
                    CallAt(c, 0x00191D10, 0x001C62E2);  // 001C62DD call 0x00191D10
                    c.esp = c.esp + 0x4u;  // 001C62E2 add esp, 0x04
                    c.ecx = c.esp + 0x20u;  // 001C62E5 lea ecx, [esp+0x20]
                    W32(c.esp + 0x30u, c.ebx);  // 001C62E9 mov [esp+0x30], ebx
                    CallAt(c, 0x0011D640, 0x001C62F2);  // 001C62ED call 0x0011D640
                    c.ecx = R32(c.esp + 0x1Cu);  // 001C62F2 mov ecx, [esp+0x1C]
                    c.eax = R32(0x8CE07Cu);  // 001C62F6 mov eax, [0x008CE07C]
                    Push(c, c.ecx);  // 001C62FB push ecx
                    W32(c.esp + 0x28u, 0x5E10573Au);  // 001C62FC mov dword ptr [esp+0x28], 0x5E10573A
                    c.ecx = c.esp + 0x28u;  // 001C6304 lea ecx, [esp+0x28]
                    goto loc_001C6628;  // 001C6308 jmp 0x001C6628
                }
                Push(c, c.ecx);  // 001C630D push ecx
                c.eax = c.esp;  // 001C630E mov eax, esp
                W32(c.esp + 0x28u, c.esp);  // 001C6310 mov [esp+0x28], esp
                W32(c.eax, c.esi);  // 001C6314 mov [eax], esi
                CallAt(c, 0x00191D10, 0x001C631B);  // 001C6316 call 0x00191D10
                c.ecx = R32(c.eax);  // 001C631B mov ecx, [eax]
                c.esp = c.esp + 0x4u;  // 001C631D add esp, 0x04
                if (c.ecx == 0x61u) {  // 001C6323 jnz 0x001C6366
                    c.eax = R32(c.esp + 0x1Cu);  // 001C6325 mov eax, [esp+0x1C]
                    c.ecx = R32(0x8CD7DCu);  // 001C6329 mov ecx, [0x008CD7DC]
                    c.edx = R32(0x8CE3ACu);  // 001C632F mov edx, [0x008CE3AC]
                    Push(c, c.eax);  // 001C6335 push eax
                    Push(c, 0x3E4CCCCDu);  // 001C6336 push 0x3E4CCCCD
                    Push(c, 0x3F800000u);  // 001C633B push 0x3F800000
                    Push(c, c.ecx);  // 001C6340 push ecx
                    Push(c, c.edx);  // 001C6341 push edx
                    c.eax = c.esp + 0x38u;  // 001C6342 lea eax, [esp+0x38]
                    Push(c, c.eax);  // 001C6346 push eax
                    c.ecx = c.esp + 0x50u;  // 001C6347 lea ecx, [esp+0x50]
                    Push(c, c.ecx);  // 001C634B push ecx
                    W32(c.esp + 0x40u, 0x5E10573Au);  // 001C634C mov dword ptr [esp+0x40], 0x5E10573A
                    CallAt(c, 0x00181560, 0x001C6359);  // 001C6354 call 0x00181560
                    c.esp = c.esp + 0x1Cu;  // 001C6359 add esp, 0x1C
                    Push(c, 0x8266F4u);  // 001C635C push 0x8266F4
                    goto loc_001C664D;  // 001C6361 jmp 0x001C664D
                }
                Push(c, 0x8266B0u);  // 001C6366 push 0x8266B0
                c.ecx = c.esp + 0x28u;  // 001C636B lea ecx, [esp+0x28]
                CallAt(c, 0x0011EB50, 0x001C6374);  // 001C636F call 0x0011EB50
                Push(c, c.ecx);  // 001C6374 push ecx
                c.eax = c.esp;  // 001C6375 mov eax, esp
                W32(c.esp + 0x34u, 0x3u);  // 001C6377 mov dword ptr [esp+0x34], 0x03
                W32(c.esp + 0x24u, c.esp);  // 001C637F mov [esp+0x24], esp
                W32(c.eax, c.esi);  // 001C6383 mov [eax], esi
                CallAt(c, 0x00191D10, 0x001C638A);  // 001C6385 call 0x00191D10
                c.esp = c.esp + 0x4u;  // 001C638A add esp, 0x04
                c.ecx = c.esp + 0x24u;  // 001C638D lea ecx, [esp+0x24]
                W32(c.esp + 0x30u, c.ebx);  // 001C6391 mov [esp+0x30], ebx
                CallAt(c, 0x0011D640, 0x001C639A);  // 001C6395 call 0x0011D640
                c.edx = R32(c.esp + 0x1Cu);  // 001C639A mov edx, [esp+0x1C]
                c.eax = R32(0x8CD7DCu);  // 001C639E mov eax, [0x008CD7DC]
                c.ecx = R32(0x8CE070u);  // 001C63A3 mov ecx, [0x008CE070]
                Push(c, c.edx);  // 001C63A9 push edx
                Push(c, 0x3E4CCCCDu);  // 001C63AA push 0x3E4CCCCD
                Push(c, 0x3F800000u);  // 001C63AF push 0x3F800000
                Push(c, c.eax);  // 001C63B4 push eax
                Push(c, c.ecx);  // 001C63B5 push ecx
                c.edx = c.esp + 0x34u;  // 001C63B6 lea edx, [esp+0x34]
                Push(c, c.edx);  // 001C63BA push edx
                c.eax = c.esp + 0x50u;  // 001C63BB lea eax, [esp+0x50]
                Push(c, c.eax);  // 001C63BF push eax
                W32(c.esp + 0x3Cu, 0x5E10573Au);  // 001C63C0 mov dword ptr [esp+0x3C], 0x5E10573A
                CallAt(c, 0x00181560, 0x001C63CD);  // 001C63C8 call 0x00181560
                c.esp = c.esp + 0x1Cu;  // 001C63CD add esp, 0x1C
                Push(c, 0x826698u);  // 001C63D0 push 0x826698
                goto loc_001C664D;  // 001C63D5 jmp 0x001C664D
            }
            Push(c, 0x826680u);  // 001C63DA push 0x826680
            Push(c, c.ecx);  // 001C63DF push ecx
            c.eax = c.esp;  // 001C63E0 mov eax, esp
            W32(c.esp + 0x2Cu, c.esp);  // 001C63E2 mov [esp+0x2C], esp
            W32(c.eax, c.esi);  // 001C63E6 mov [eax], esi
            CallAt(c, 0x00195910, 0x001C63ED);  // 001C63E8 call 0x00195910
            c.esp = c.esp + 0x4u;  // 001C63ED add esp, 0x04
            c.ecx = c.eax;  // 001C63F0 mov ecx, eax
            CallAt(c, 0x0011DD20, 0x001C63F7);  // 001C63F2 call 0x0011DD20
            Push(c, c.ecx);  // 001C63F7 push ecx
            c.eax = c.esp;  // 001C63F8 mov eax, esp
            W32(c.esp + 0x28u, c.esp);  // 001C63FA mov [esp+0x28], esp
            W32(c.eax, c.esi);  // 001C63FE mov [eax], esi
            CallAt(c, 0x00191D10, 0x001C6405);  // 001C6400 call 0x00191D10
            c.ecx = R32(c.eax);  // 001C6405 mov ecx, [eax]
            c.esp = c.esp + 0x4u;  // 001C6407 add esp, 0x04
            if (c.ecx != 0x62u) {  // 001C640D jz 0x001C6431
                Push(c, c.ecx);  // 001C640F push ecx
                c.ecx = c.esp;  // 001C6410 mov ecx, esp
                W32(c.esp + 0x28u, c.esp);  // 001C6412 mov [esp+0x28], esp
                Push(c, 0x922E90u);  // 001C6416 push 0x922E90
                CallAt(c, 0x0011D5E0, 0x001C6420);  // 001C641B call 0x0011D5E0
                Push(c, c.ecx);  // 001C6420 push ecx
                c.eax = c.esp;  // 001C6421 mov eax, esp
                W32(c.esp + 0x2Cu, c.esp);  // 001C6423 mov [esp+0x2C], esp
                W32(c.eax, c.esi);  // 001C6427 mov [eax], esi
                CallAt(c, 0x001C0F30, 0x001C642E);  // 001C6429 call 0x001C0F30
                c.esp = c.esp + 0x8u;  // 001C642E add esp, 0x08
            }
            c.ecx = R32(c.esp + 0x1Cu);  // 001C6431 mov ecx, [esp+0x1C]
            c.edx = R32(0x8CD7DCu);  // 001C6435 mov edx, [0x008CD7DC]
            c.eax = R32(0x8CE8ECu);  // 001C643B mov eax, [0x008CE8EC]
            Push(c, c.ecx);  // 001C6440 push ecx
            Push(c, 0x3E4CCCCDu);  // 001C6441 push 0x3E4CCCCD
            Push(c, 0x3F800000u);  // 001C6446 push 0x3F800000
            Push(c, c.edx);  // 001C644B push edx
            Push(c, c.eax);  // 001C644C push eax
            c.ecx = c.esp + 0x38u;  // 001C644D lea ecx, [esp+0x38]
            Push(c, c.ecx);  // 001C6451 push ecx
            c.edx = c.esp + 0x50u;  // 001C6452 lea edx, [esp+0x50]
            Push(c, c.edx);  // 001C6456 push edx
            W32(c.esp + 0x40u, 0x5E10573Au);  // 001C6457 mov dword ptr [esp+0x40], 0x5E10573A
            CallAt(c, 0x00181560, 0x001C6464);  // 001C645F call 0x00181560
            c.esp = c.esp + 0x1Cu;  // 001C6464 add esp, 0x1C
            Push(c, 0x826668u);  // 001C6467 push 0x826668
            goto loc_001C664D;  // 001C646C jmp 0x001C664D
        }
        c.eax = R32(c.esp + 0x1Cu);  // 001C6471 mov eax, [esp+0x1C]
        c.ecx = R32(0x8CD7DCu);  // 001C6475 mov ecx, [0x008CD7DC]
        c.edx = R32(0x8CF168u);  // 001C647B mov edx, [0x008CF168]
        Push(c, 0x0u);  // 001C6481 push 0x00
        Push(c, c.eax);  // 001C6483 push eax
        Push(c, 0x3E4CCCCDu);  // 001C6484 push 0x3E4CCCCD
        Push(c, 0x3F800000u);  // 001C6489 push 0x3F800000
        Push(c, c.ecx);  // 001C648E push ecx
        Push(c, c.edx);  // 001C648F push edx
        Push(c, 0x5E10573Au);  // 001C6490 push 0x5E10573A
        Push(c, c.esi);  // 001C6495 push esi
        CallAt(c, R32(0x9225E4u), 0x001C649C);  // 001C6496 call [0x009225E4]
        c.eax = R32(0x8CF1C8u);  // 001C649C mov eax, [0x008CF1C8]
        c.ecx = R32(0x8CF1D4u);  // 001C64A1 mov ecx, [0x008CF1D4]
        Push(c, 0x3F800000u);  // 001C64A7 push 0x3F800000
        Push(c, 0x3DCCCCCDu);  // 001C64AC push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001C64B1 push 0x3F800000
        Push(c, c.eax);  // 001C64B6 push eax
        Push(c, c.ecx);  // 001C64B7 push ecx
        Push(c, c.esi);  // 001C64B8 push esi
        CallAt(c, R32(0x9226BCu), 0x001C64BF);  // 001C64B9 call [0x009226BC]
        c.esp = c.esp + 0x38u;  // 001C64BF add esp, 0x38
        Push(c, 0x826654u);  // 001C64C2 push 0x826654
        Push(c, c.esi);  // 001C64C7 push esi
        CallAt(c, 0x0011DB20, 0x001C64CD);  // 001C64C8 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001C64CD add esp, 0x04
        if (c.eax == 0) {  // 001C64D2 jnz 0x001C64D9
            c.eax = 0x922E94u;  // 001C64D4 mov eax, 0x922E94
        }
        Push(c, 0xC25F482Cu);  // 001C64D9 push 0xC25F482C
        c.ecx = c.eax;  // 001C64DE mov ecx, eax
        CallAt(c, 0x00458DA0, 0x001C64E5);  // 001C64E0 call 0x00458DA0
        c.ecx = c.eax;  // 001C64E5 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x001C64EC);  // 001C64E7 call 0x0011DD20
        Push(c, c.ecx);  // 001C64EC push ecx
        c.eax = c.esp;  // 001C64ED mov eax, esp
        W32(c.esp + 0x3Cu, c.esp);  // 001C64EF mov [esp+0x3C], esp
        W32(c.eax, c.esi);  // 001C64F3 mov [eax], esi
        CallAt(c, 0x001957E0, 0x001C64FA);  // 001C64F5 call 0x001957E0
        c.esp = c.esp + 0x4u;  // 001C64FA add esp, 0x04
        W32(c.eax, 0x0u);  // 001C64FD mov dword ptr [eax], 0x00
        goto loc_001C673C;  // 001C6503 jmp 0x001C673C
    }
    Push(c, c.esi);  // 001C6508 push esi
    CallAt(c, 0x0011DB20, 0x001C650E);  // 001C6509 call 0x0011DB20
    c.edi = c.eax;  // 001C650E mov edi, eax
    c.esp = c.esp + 0x4u;  // 001C6510 add esp, 0x04
    if (c.edi == 0) {  // 001C6515 jnz 0x001C651C
        c.edi = 0x922E94u;  // 001C6517 mov edi, 0x922E94
    }
    Push(c, 0x175567A8u);  // 001C651C push 0x175567A8
    c.ecx = c.edi;  // 001C6521 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001C6528);  // 001C6523 call 0x0011DB70
    if (c.eax == 0) {  // 001C652A jnz 0x001C653E
        c.eax = R32(0x922EB4u);  // 001C652C mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001C6531 push eax
        Push(c, 0x175567A8u);  // 001C6532 push 0x175567A8
        c.ecx = c.edi;  // 001C6537 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001C653E);  // 001C6539 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 001C653E mov eax, [eax]
    if (c.eax == 0x38948440u) goto loc_001C6663;  // 001C6545 jz 0x001C6663
    if (c.eax != 0xA1CB941Du) {  // 001C6550 jz 0x001C6589
        c.edx = R32(c.esp + 0x1Cu);  // 001C6552 mov edx, [esp+0x1C]
        c.eax = R32(0x8CD7DCu);  // 001C6556 mov eax, [0x008CD7DC]
        c.ecx = R32(0x8CF4F8u);  // 001C655B mov ecx, [0x008CF4F8]
        Push(c, 0x0u);  // 001C6561 push 0x00
        Push(c, c.edx);  // 001C6563 push edx
        Push(c, 0x3E4CCCCDu);  // 001C6564 push 0x3E4CCCCD
        Push(c, 0x3F800000u);  // 001C6569 push 0x3F800000
        Push(c, c.eax);  // 001C656E push eax
        Push(c, c.ecx);  // 001C656F push ecx
        Push(c, 0x5E10573Au);  // 001C6570 push 0x5E10573A
        Push(c, c.esi);  // 001C6575 push esi
        CallAt(c, R32(0x9225E4u), 0x001C657C);  // 001C6576 call [0x009225E4]
        c.esp = c.esp + 0x20u;  // 001C657C add esp, 0x20
        Push(c, 0x826640u);  // 001C657F push 0x826640
        goto loc_001C6717;  // 001C6584 jmp 0x001C6717
    }
    Push(c, c.ecx);  // 001C6589 push ecx
    c.eax = c.esp;  // 001C658A mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001C658C mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001C6590 mov [eax], esi
    CallAt(c, 0x00191D10, 0x001C6597);  // 001C6592 call 0x00191D10
    c.ecx = R32(c.eax);  // 001C6597 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001C6599 add esp, 0x04
    if (c.ecx == 0x61u) {  // 001C659F jnz 0x001C65DE
        c.edx = R32(c.esp + 0x1Cu);  // 001C65A1 mov edx, [esp+0x1C]
        c.eax = R32(0x8CD7DCu);  // 001C65A5 mov eax, [0x008CD7DC]
        c.ecx = R32(0x8CE43Cu);  // 001C65AA mov ecx, [0x008CE43C]
        Push(c, c.edx);  // 001C65B0 push edx
        Push(c, 0x3E4CCCCDu);  // 001C65B1 push 0x3E4CCCCD
        Push(c, 0x3F800000u);  // 001C65B6 push 0x3F800000
        Push(c, c.eax);  // 001C65BB push eax
        Push(c, c.ecx);  // 001C65BC push ecx
        c.edx = c.esp + 0x38u;  // 001C65BD lea edx, [esp+0x38]
        Push(c, c.edx);  // 001C65C1 push edx
        c.eax = c.esp + 0x50u;  // 001C65C2 lea eax, [esp+0x50]
        Push(c, c.eax);  // 001C65C6 push eax
        W32(c.esp + 0x40u, 0x5E10573Au);  // 001C65C7 mov dword ptr [esp+0x40], 0x5E10573A
        CallAt(c, 0x00181560, 0x001C65D4);  // 001C65CF call 0x00181560
        c.esp = c.esp + 0x1Cu;  // 001C65D4 add esp, 0x1C
        Push(c, 0x826628u);  // 001C65D7 push 0x826628
        goto loc_001C664D;  // 001C65DC jmp 0x001C664D
    }
    Push(c, 0x8265E8u);  // 001C65DE push 0x8265E8
    c.ecx = c.esp + 0x28u;  // 001C65E3 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x001C65EC);  // 001C65E7 call 0x0011EB50
    Push(c, c.ecx);  // 001C65EC push ecx
    c.eax = c.esp;  // 001C65ED mov eax, esp
    W32(c.esp + 0x34u, 0x0u);  // 001C65EF mov dword ptr [esp+0x34], 0x00
    W32(c.esp + 0x24u, c.esp);  // 001C65F7 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001C65FB mov [eax], esi
    CallAt(c, 0x00191D10, 0x001C6602);  // 001C65FD call 0x00191D10
    c.esp = c.esp + 0x4u;  // 001C6602 add esp, 0x04
    c.ecx = c.esp + 0x24u;  // 001C6605 lea ecx, [esp+0x24]
    W32(c.esp + 0x30u, c.ebx);  // 001C6609 mov [esp+0x30], ebx
    CallAt(c, 0x0011D640, 0x001C6612);  // 001C660D call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 001C6612 mov ecx, [esp+0x1C]
    c.eax = R32(0x8CE2D4u);  // 001C6616 mov eax, [0x008CE2D4]
    Push(c, c.ecx);  // 001C661B push ecx
    W32(c.esp + 0x24u, 0x5E10573Au);  // 001C661C mov dword ptr [esp+0x24], 0x5E10573A
    c.ecx = c.esp + 0x24u;  // 001C6624 lea ecx, [esp+0x24]
loc_001C6628:
    c.edx = R32(0x8CD7DCu);  // 001C6628 mov edx, [0x008CD7DC]
    Push(c, 0x3E4CCCCDu);  // 001C662E push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 001C6633 push 0x3F800000
    Push(c, c.edx);  // 001C6638 push edx
    Push(c, c.eax);  // 001C6639 push eax
    Push(c, c.ecx);  // 001C663A push ecx
    c.edx = c.esp + 0x50u;  // 001C663B lea edx, [esp+0x50]
    Push(c, c.edx);  // 001C663F push edx
    CallAt(c, 0x00181560, 0x001C6645);  // 001C6640 call 0x00181560
    c.esp = c.esp + 0x1Cu;  // 001C6645 add esp, 0x1C
    Push(c, 0x8265D0u);  // 001C6648 push 0x8265D0
loc_001C664D:
    Push(c, c.ecx);  // 001C664D push ecx
    c.eax = c.esp;  // 001C664E mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001C6650 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001C6654 mov [eax], esi
    CallAt(c, 0x00195910, 0x001C665B);  // 001C6656 call 0x00195910
    c.esp = c.esp + 0x4u;  // 001C665B add esp, 0x04
    goto loc_001C6735;  // 001C665E jmp 0x001C6735
loc_001C6663:
    Push(c, c.ecx);  // 001C6663 push ecx
    c.eax = c.esp;  // 001C6664 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001C6666 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 001C666A mov [eax], esi
    CallAt(c, 0x00191D10, 0x001C6671);  // 001C666C call 0x00191D10
    c.ecx = R32(c.eax);  // 001C6671 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001C6673 add esp, 0x04
    if (c.ecx == 0x61u) {  // 001C6679 jnz 0x001C66B0
        c.eax = R32(c.esp + 0x1Cu);  // 001C667B mov eax, [esp+0x1C]
        c.ecx = R32(0x8CD7DCu);  // 001C667F mov ecx, [0x008CD7DC]
        c.edx = R32(0x8CE430u);  // 001C6685 mov edx, [0x008CE430]
        Push(c, 0x0u);  // 001C668B push 0x00
        Push(c, c.eax);  // 001C668D push eax
        Push(c, 0x3E4CCCCDu);  // 001C668E push 0x3E4CCCCD
        Push(c, 0x3F800000u);  // 001C6693 push 0x3F800000
        Push(c, c.ecx);  // 001C6698 push ecx
        Push(c, c.edx);  // 001C6699 push edx
        Push(c, 0x5E10573Au);  // 001C669A push 0x5E10573A
        Push(c, c.esi);  // 001C669F push esi
        CallAt(c, R32(0x9225E4u), 0x001C66A6);  // 001C66A0 call [0x009225E4]
        c.esp = c.esp + 0x20u;  // 001C66A6 add esp, 0x20
        Push(c, 0x8266F4u);  // 001C66A9 push 0x8266F4
        goto loc_001C6717;  // 001C66AE jmp 0x001C6717
    }
    Push(c, 0x826590u);  // 001C66B0 push 0x826590
    c.ecx = c.esp + 0x3Cu;  // 001C66B5 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x001C66BE);  // 001C66B9 call 0x0011EB50
    Push(c, c.ecx);  // 001C66BE push ecx
    c.eax = c.esp;  // 001C66BF mov eax, esp
    W32(c.esp + 0x34u, 0x1u);  // 001C66C1 mov dword ptr [esp+0x34], 0x01
    W32(c.esp + 0x28u, c.esp);  // 001C66C9 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001C66CD mov [eax], esi
    CallAt(c, 0x00191D10, 0x001C66D4);  // 001C66CF call 0x00191D10
    c.esp = c.esp + 0x4u;  // 001C66D4 add esp, 0x04
    c.ecx = c.esp + 0x38u;  // 001C66D7 lea ecx, [esp+0x38]
    W32(c.esp + 0x30u, c.ebx);  // 001C66DB mov [esp+0x30], ebx
    CallAt(c, 0x0011D640, 0x001C66E4);  // 001C66DF call 0x0011D640
    c.eax = R32(c.esp + 0x1Cu);  // 001C66E4 mov eax, [esp+0x1C]
    c.ecx = R32(0x8CD7DCu);  // 001C66E8 mov ecx, [0x008CD7DC]
    c.edx = R32(0x8CE2C8u);  // 001C66EE mov edx, [0x008CE2C8]
    Push(c, 0x0u);  // 001C66F4 push 0x00
    Push(c, c.eax);  // 001C66F6 push eax
    Push(c, 0x3E4CCCCDu);  // 001C66F7 push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 001C66FC push 0x3F800000
    Push(c, c.ecx);  // 001C6701 push ecx
    Push(c, c.edx);  // 001C6702 push edx
    Push(c, 0x5E10573Au);  // 001C6703 push 0x5E10573A
    Push(c, c.esi);  // 001C6708 push esi
    CallAt(c, R32(0x9225E4u), 0x001C670F);  // 001C6709 call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 001C670F add esp, 0x20
    Push(c, 0x826698u);  // 001C6712 push 0x826698
loc_001C6717:
    Push(c, c.esi);  // 001C6717 push esi
    CallAt(c, 0x0011DB20, 0x001C671D);  // 001C6718 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001C671D add esp, 0x04
    if (c.eax == 0) {  // 001C6722 jnz 0x001C6729
        c.eax = 0x922E94u;  // 001C6724 mov eax, 0x922E94
    }
    c.ecx = c.eax;  // 001C6729 mov ecx, eax
    Push(c, 0xC25F482Cu);  // 001C672B push 0xC25F482C
    CallAt(c, 0x00458DA0, 0x001C6735);  // 001C6730 call 0x00458DA0
loc_001C6735:
    c.ecx = c.eax;  // 001C6735 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x001C673C);  // 001C6737 call 0x0011DD20
loc_001C673C:
    Push(c, c.esi);  // 001C673C push esi
    CallAt(c, 0x0011DB20, 0x001C6742);  // 001C673D call 0x0011DB20
    c.edi = c.eax;  // 001C6742 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001C6744 add esp, 0x04
    if (c.edi == 0) {  // 001C6749 jnz 0x001C6750
        c.edi = 0x922E94u;  // 001C674B mov edi, 0x922E94
    }
    Push(c, 0xC786FA48u);  // 001C6750 push 0xC786FA48
    c.ecx = c.edi;  // 001C6755 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001C675C);  // 001C6757 call 0x0011DB70
    if (c.eax == 0) {  // 001C675E jnz 0x001C6772
        c.eax = R32(0x922EC0u);  // 001C6760 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001C6765 push eax
        Push(c, 0xC786FA48u);  // 001C6766 push 0xC786FA48
        c.ecx = c.edi;  // 001C676B mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001C6772);  // 001C676D call 0x0011EA10
    }
    Push(c, 0x826578u);  // 001C6772 push 0x826578
    c.ecx = c.esp + 0x3Cu;  // 001C6777 lea ecx, [esp+0x3C]
    W32(c.eax, 0x0u);  // 001C677B mov dword ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x001C6786);  // 001C6781 call 0x0011EB50
    Push(c, 0x0u);  // 001C6786 push 0x00
    Push(c, 0x0u);  // 001C6788 push 0x00
    Push(c, 0x0u);  // 001C678A push 0x00
    c.eax = c.esp + 0x44u;  // 001C678C lea eax, [esp+0x44]
    Push(c, c.eax);  // 001C6790 push eax
    Push(c, c.esi);  // 001C6791 push esi
    W32(c.esp + 0x44u, 0x4u);  // 001C6792 mov dword ptr [esp+0x44], 0x04
    CallAt(c, R32(0x9221DCu), 0x001C67A0);  // 001C679A call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 001C67A0 add esp, 0x14
    c.ecx = c.esp + 0x38u;  // 001C67A3 lea ecx, [esp+0x38]
    W32(c.esp + 0x30u, c.ebx);  // 001C67A7 mov [esp+0x30], ebx
    CallAt(c, 0x0011D640, 0x001C67B0);  // 001C67AB call 0x0011D640
    Push(c, c.ecx);  // 001C67B0 push ecx
    c.ecx = c.esp;  // 001C67B1 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001C67B3 mov [esp+0x3C], esp
    Push(c, 0x922E90u);  // 001C67B7 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001C67C1);  // 001C67BC call 0x0011D5E0
    Push(c, 0x0u);  // 001C67C1 push 0x00
    c.eax = 0x5E10573Au;  // 001C67C3 mov eax, 0x5E10573A
    Push(c, c.eax);  // 001C67C8 push eax
    Push(c, c.ecx);  // 001C67C9 push ecx
    c.eax = c.esp;  // 001C67CA mov eax, esp
    c.ecx = c.esp + 0x48u;  // 001C67CC lea ecx, [esp+0x48]
    W32(c.esp + 0x34u, c.esp);  // 001C67D0 mov [esp+0x34], esp
    Push(c, c.ecx);  // 001C67D4 push ecx
    W32(c.eax, c.esi);  // 001C67D5 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001C67DC);  // 001C67D7 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001C67DC add esp, 0x14
    c.ecx = c.esp + 0x38u;  // 001C67DF lea ecx, [esp+0x38]
    CallAt(c, 0x0011D640, 0x001C67E8);  // 001C67E3 call 0x0011D640
    Push(c, 0x826564u);  // 001C67E8 push 0x826564
    Push(c, c.esi);  // 001C67ED push esi
    CallAt(c, 0x0011DB20, 0x001C67F3);  // 001C67EE call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001C67F3 add esp, 0x04
    if (c.eax == 0) {  // 001C67F8 jnz 0x001C67FF
        c.eax = 0x922E94u;  // 001C67FA mov eax, 0x922E94
    }
    Push(c, 0xC25F482Cu);  // 001C67FF push 0xC25F482C
    c.ecx = c.eax;  // 001C6804 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001C680B);  // 001C6806 call 0x00458DA0
    c.ecx = c.eax;  // 001C680B mov ecx, eax
    CallAt(c, 0x0011DD20, 0x001C6812);  // 001C680D call 0x0011DD20
    Push(c, 0x5E12D3D2u);  // 001C6812 push 0x5E12D3D2
    Push(c, c.esi);  // 001C6817 push esi
    CallAt(c, R32(0x9221A4u), 0x001C681E);  // 001C6818 call [0x009221A4]
    c.ecx = R32(c.esp + 0x30u);  // 001C681E mov ecx, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 001C6822 add esp, 0x08
    c.edi = Pop(c);  // 001C6825 pop edi
    c.esi = Pop(c);  // 001C6826 pop esi
    W32(c.fs_base, c.ecx);  // 001C6827 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001C682E pop ebx
    c.esp = c.esp + 0x28u;  // 001C682F add esp, 0x28
    return Ret(c);  // 001C6832 ret
}

// BroScr_CornerBCrouchRun2AlertLeft (001D3210): the arrival at a left corner in a crouch, second set of anims: the stop anim, the fields and pose set, a reload, then the anims for hiding, looking or staying alert, by chance, combat and suppression
void BroScr_CornerBCrouchRun2AlertLeft(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001D3210 push 0xFFFFFFFF
    Push(c, 0x3718D3u);  // 001D3212 push 0x3718D3
    c.eax = R32(c.fs_base);  // 001D3217 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001D321D push eax
    W32(c.fs_base, c.esp);  // 001D321E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 001D3225 sub esp, 0x08
    Push(c, c.ebx);  // 001D3228 push ebx
    Push(c, c.esi);  // 001D3229 push esi
    Push(c, c.edi);  // 001D322A push edi
    Push(c, 0x83ADFCu);  // 001D322B push 0x83ADFC
    c.ecx = c.esp + 0x10u;  // 001D3230 lea ecx, [esp+0x10]
    SetLow8(c.ebx, 0u);  // 001D3234 xor bl, bl
    CallAt(c, 0x0011EB50, 0x001D323B);  // 001D3236 call 0x0011EB50
    c.eax = R32(c.esp + 0x28u);  // 001D323B mov eax, [esp+0x28]
    c.esi = R32(c.esp + 0x24u);  // 001D323F mov esi, [esp+0x24]
    Push(c, 0x0u);  // 001D3243 push 0x00
    Push(c, c.eax);  // 001D3245 push eax
    c.ecx = c.esp + 0x14u;  // 001D3246 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 001D324A push ecx
    Push(c, c.esi);  // 001D324B push esi
    W32(c.esp + 0x2Cu, 0x0u);  // 001D324C mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x922740u), 0x001D325A);  // 001D3254 call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001D325A add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 001D325D lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 001D3261 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001D326E);  // 001D3269 call 0x0011D640
    Push(c, c.esi);  // 001D326E push esi
    CallAt(c, 0x0011DB20, 0x001D3274);  // 001D326F call 0x0011DB20
    c.edi = c.eax;  // 001D3274 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D3276 add esp, 0x04
    if (c.edi == 0) {  // 001D327B jnz 0x001D3282
        c.edi = 0x922E94u;  // 001D327D mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001D3282 push 0xCCEE5C1
    c.ecx = c.edi;  // 001D3287 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D328E);  // 001D3289 call 0x0011DB70
    if (c.eax == 0) {  // 001D3290 jnz 0x001D32A4
        c.eax = R32(0x922EB4u);  // 001D3292 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D3297 push eax
        Push(c, 0xCCEE5C1u);  // 001D3298 push 0xCCEE5C1
        c.ecx = c.edi;  // 001D329D mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D32A4);  // 001D329F call 0x0011EA10
    }
    if (R32(c.eax) != 0x385D90u) {  // 001D32AA jz 0x001D3363
        Push(c, c.ecx);  // 001D32B0 push ecx
        c.eax = c.esp;  // 001D32B1 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 001D32B3 mov [esp+0x2C], esp
        W32(c.eax, c.esi);  // 001D32B7 mov [eax], esi
        CallAt(c, 0x00196C70, 0x001D32BE);  // 001D32B9 call 0x00196C70
        c.edx = R32(c.eax);  // 001D32BE mov edx, [eax]
        c.ecx = R32(0x8CD7DCu);  // 001D32C0 mov ecx, [0x008CD7DC]
        Push(c, 0x1u);  // 001D32C6 push 0x01
        c.eax = c.edx;  // 001D32C8 mov eax, edx
        Push(c, c.eax);  // 001D32CA push eax
        Push(c, 0x3E800000u);  // 001D32CB push 0x3E800000
        Push(c, 0x3F800000u);  // 001D32D0 push 0x3F800000
        Push(c, c.ecx);  // 001D32D5 push ecx
        W32(c.esp + 0x40u, c.edx);  // 001D32D6 mov [esp+0x40], edx
        c.edx = R32(0x8CE0ACu);  // 001D32DA mov edx, [0x008CE0AC]
        Push(c, c.edx);  // 001D32E0 push edx
        Push(c, 0x9A7145F5u);  // 001D32E1 push 0x9A7145F5
        Push(c, c.esi);  // 001D32E6 push esi
        CallAt(c, R32(0x9225E4u), 0x001D32ED);  // 001D32E7 call [0x009225E4]
        c.esp = c.esp + 0x20u;  // 001D32ED add esp, 0x20
        c.ecx = c.esp;  // 001D32F0 mov ecx, esp
        W32(c.esp + 0x2Cu, c.esp);  // 001D32F2 mov [esp+0x2C], esp
        Push(c, 0x922E90u);  // 001D32F6 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x001D3300);  // 001D32FB call 0x0011D5E0
        Push(c, 0x0u);  // 001D3300 push 0x00
        c.eax = 0x9A7145F5u;  // 001D3302 mov eax, 0x9A7145F5
        Push(c, c.eax);  // 001D3307 push eax
        Push(c, c.ecx);  // 001D3308 push ecx
        c.eax = c.esp;  // 001D3309 mov eax, esp
        W32(c.eax, c.esi);  // 001D330B mov [eax], esi
        c.eax = c.esp + 0x38u;  // 001D330D lea eax, [esp+0x38]
        W32(c.esp + 0x1Cu, c.esp);  // 001D3311 mov [esp+0x1C], esp
        Push(c, c.eax);  // 001D3315 push eax
        CallAt(c, 0x001ADA20, 0x001D331B);  // 001D3316 call 0x001ADA20
        c.esp = c.esp + 0x14u;  // 001D331B add esp, 0x14
        c.ecx = c.esp + 0x28u;  // 001D331E lea ecx, [esp+0x28]
        CallAt(c, 0x0011D640, 0x001D3327);  // 001D3322 call 0x0011D640
        Push(c, c.ecx);  // 001D3327 push ecx
        W32(c.esp + 0x2Cu, c.esp);  // 001D3328 mov [esp+0x2C], esp
        c.eax = c.esp;  // 001D332C mov eax, esp
        c.ecx = c.esp + 0x2Cu;  // 001D332E lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 001D3332 push ecx
        W32(c.eax, c.esi);  // 001D3333 mov [eax], esi
        CallAt(c, 0x001A1510, 0x001D333A);  // 001D3335 call 0x001A1510
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001D333A mov cl, byte ptr [eax]
        c.esp = c.esp + 0x8u;  // 001D333C add esp, 0x08
        if ((c.ecx & 0xFF) == 0) {  // 001D3341 jnz 0x001D3361
            Push(c, c.ecx);  // 001D3343 push ecx
            c.eax = c.esp;  // 001D3344 mov eax, esp
            W32(c.esp + 0x2Cu, c.esp);  // 001D3346 mov [esp+0x2C], esp
            Push(c, c.ecx);  // 001D334A push ecx
            W32(c.eax, 0x0u);  // 001D334B mov dword ptr [eax], 0x00
            c.eax = c.esp;  // 001D3351 mov eax, esp
            W32(c.esp + 0x30u, c.esp);  // 001D3353 mov [esp+0x30], esp
            W32(c.eax, c.esi);  // 001D3357 mov [eax], esi
            CallAt(c, 0x001A0DC0, 0x001D335E);  // 001D3359 call 0x001A0DC0
            c.esp = c.esp + 0x8u;  // 001D335E add esp, 0x08
        }
        SetLow8(c.ebx, 0x1u);  // 001D3361 mov bl, 0x01
    }
    Push(c, c.esi);  // 001D3363 push esi
    CallAt(c, 0x0011DB20, 0x001D3369);  // 001D3364 call 0x0011DB20
    c.edi = c.eax;  // 001D3369 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D336B add esp, 0x04
    if (c.edi == 0) {  // 001D3370 jnz 0x001D3377
        c.edi = 0x922E94u;  // 001D3372 mov edi, 0x922E94
    }
    Push(c, 0xBFC60F36u);  // 001D3377 push 0xBFC60F36
    c.ecx = c.edi;  // 001D337C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D3383);  // 001D337E call 0x0011DB70
    if (c.eax == 0) {  // 001D3385 jnz 0x001D3399
        c.eax = R32(0x922EB4u);  // 001D3387 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D338C push eax
        Push(c, 0xBFC60F36u);  // 001D338D push 0xBFC60F36
        c.ecx = c.edi;  // 001D3392 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D3399);  // 001D3394 call 0x0011EA10
    }
    Push(c, c.esi);  // 001D3399 push esi
    W32(c.eax, 0x62u);  // 001D339A mov dword ptr [eax], 0x62
    CallAt(c, 0x0011DB20, 0x001D33A5);  // 001D33A0 call 0x0011DB20
    c.edi = c.eax;  // 001D33A5 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D33A7 add esp, 0x04
    if (c.edi == 0) {  // 001D33AC jnz 0x001D33B3
        c.edi = 0x922E94u;  // 001D33AE mov edi, 0x922E94
    }
    Push(c, 0x175567A8u);  // 001D33B3 push 0x175567A8
    c.ecx = c.edi;  // 001D33B8 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D33BF);  // 001D33BA call 0x0011DB70
    if (c.eax == 0) {  // 001D33C1 jnz 0x001D33D5
        c.eax = R32(0x922EB4u);  // 001D33C3 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D33C8 push eax
        Push(c, 0x175567A8u);  // 001D33C9 push 0x175567A8
        c.ecx = c.edi;  // 001D33CE mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D33D5);  // 001D33D0 call 0x0011EA10
    }
    Push(c, c.esi);  // 001D33D5 push esi
    W32(c.eax, 0x38948440u);  // 001D33D6 mov dword ptr [eax], 0x38948440
    CallAt(c, 0x0011DB20, 0x001D33E1);  // 001D33DC call 0x0011DB20
    c.edi = c.eax;  // 001D33E1 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D33E3 add esp, 0x04
    if (c.edi == 0) {  // 001D33E8 jnz 0x001D33EF
        c.edi = 0x922E94u;  // 001D33EA mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001D33EF push 0xCCEE5C1
    c.ecx = c.edi;  // 001D33F4 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D33FB);  // 001D33F6 call 0x0011DB70
    if (c.eax == 0) {  // 001D33FD jnz 0x001D3411
        c.eax = R32(0x922EB4u);  // 001D33FF mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D3404 push eax
        Push(c, 0xCCEE5C1u);  // 001D3405 push 0xCCEE5C1
        c.ecx = c.edi;  // 001D340A mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D3411);  // 001D340C call 0x0011EA10
    }
    Push(c, 0x3F000000u);  // 001D3411 push 0x3F000000
    Push(c, c.esi);  // 001D3416 push esi
    W32(c.eax, 0x385D90u);  // 001D3417 mov dword ptr [eax], 0x385D90
    CallAt(c, R32(0x9226B4u), 0x001D3423);  // 001D341D call [0x009226B4]
    Push(c, 0xC1165808u);  // 001D3423 push 0xC1165808
    Push(c, c.esi);  // 001D3428 push esi
    CallAt(c, R32(0x922DC4u), 0x001D342F);  // 001D3429 call [0x00922DC4]
    c.edx = R32(0x8CF294u);  // 001D342F mov edx, [0x008CF294]
    LoadSS(c, 0, R32(0x83EB24u));  // 001D3435 movss xmm0, dword ptr [0x0083EB24]
    c.esp = c.esp + 0x10u;  // 001D343D add esp, 0x10
    Push(c, c.edx);  // 001D3440 push edx
    Push(c, c.ecx);  // 001D3441 push ecx
    c.eax = c.esp;  // 001D3442 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001D3444 mov [esp+0x30], esp
    Push(c, c.ecx);  // 001D3448 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001D3449 movss [eax], xmm0
    c.eax = c.esp;  // 001D344D mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001D344F mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 001D3453 mov [eax], esi
    CallAt(c, 0x001C99F0, 0x001D345A);  // 001D3455 call 0x001C99F0
    Push(c, c.esi);  // 001D345A push esi
    CallAt(c, 0x0011DB20, 0x001D3460);  // 001D345B call 0x0011DB20
    c.edi = c.eax;  // 001D3460 mov edi, eax
    c.esp = c.esp + 0x10u;  // 001D3462 add esp, 0x10
    if (c.edi == 0) {  // 001D3467 jnz 0x001D346E
        c.edi = 0x922E94u;  // 001D3469 mov edi, 0x922E94
    }
    Push(c, 0x602384D4u);  // 001D346E push 0x602384D4
    c.ecx = c.edi;  // 001D3473 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D347A);  // 001D3475 call 0x0011DB70
    if (c.eax == 0) {  // 001D347C jnz 0x001D3498
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 001D347E mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x28u, uint8_t((c.eax & 0xFF)));  // 001D3483 mov byte ptr [esp+0x28], al
        c.ecx = R32(c.esp + 0x28u);  // 001D3487 mov ecx, [esp+0x28]
        Push(c, c.ecx);  // 001D348B push ecx
        Push(c, 0x602384D4u);  // 001D348C push 0x602384D4
        c.ecx = c.edi;  // 001D3491 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D3498);  // 001D3493 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_001D354F;  // 001D349B jz 0x001D354F
    Push(c, 0x64u);  // 001D34A1 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001D34A9);  // 001D34A3 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001D34A9 add esp, 0x04
    Push(c, c.ecx);  // 001D34AC push ecx
    ua = c.eax; ub = 0x5Au;
    c.eax = c.esp;  // 001D34B0 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001D34B2 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001D34B6 mov [eax], esi
    if (int32_t(ua) < int32_t(ub)) {  // 001D34B8 jnl 0x001D34E4
        CallAt(c, 0x00196C70, 0x001D34BF);  // 001D34BA call 0x00196C70
        c.edx = R32(c.eax);  // 001D34BF mov edx, [eax]
        c.ecx = R32(0x8CD7DCu);  // 001D34C1 mov ecx, [0x008CD7DC]
        Push(c, 0x1u);  // 001D34C7 push 0x01
        c.eax = c.edx;  // 001D34C9 mov eax, edx
        Push(c, c.eax);  // 001D34CB push eax
        Push(c, 0x3DCCCCCDu);  // 001D34CC push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001D34D1 push 0x3F800000
        W32(c.esp + 0x38u, c.edx);  // 001D34D6 mov [esp+0x38], edx
        c.edx = R32(0x8CDA1Cu);  // 001D34DA mov edx, [0x008CDA1C]
        Push(c, c.ecx);  // 001D34E0 push ecx
        Push(c, c.edx);  // 001D34E1 push edx
        goto loc_001D350B;  // 001D34E2 jmp 0x001D350B
    }
    CallAt(c, 0x00196C70, 0x001D34E9);  // 001D34E4 call 0x00196C70
    c.eax = R32(c.eax);  // 001D34E9 mov eax, [eax]
    c.edx = R32(0x8CD7DCu);  // 001D34EB mov edx, [0x008CD7DC]
    Push(c, 0x1u);  // 001D34F1 push 0x01
    c.ecx = c.eax;  // 001D34F3 mov ecx, eax
    Push(c, c.ecx);  // 001D34F5 push ecx
    Push(c, 0x3DCCCCCDu);  // 001D34F6 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D34FB push 0x3F800000
    W32(c.esp + 0x38u, c.eax);  // 001D3500 mov [esp+0x38], eax
    c.eax = R32(0x8CD9BCu);  // 001D3504 mov eax, [0x008CD9BC]
    Push(c, c.edx);  // 001D3509 push edx
    Push(c, c.eax);  // 001D350A push eax
loc_001D350B:
    Push(c, 0x9A7145F5u);  // 001D350B push 0x9A7145F5
    Push(c, c.esi);  // 001D3510 push esi
    CallAt(c, R32(0x9225E4u), 0x001D3517);  // 001D3511 call [0x009225E4]
    c.esp = c.esp + 0x24u;  // 001D3517 add esp, 0x24
    Push(c, c.ecx);  // 001D351A push ecx
    c.ecx = c.esp;  // 001D351B mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001D351D mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 001D3521 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D352B);  // 001D3526 call 0x0011D5E0
    Push(c, 0x0u);  // 001D352B push 0x00
    c.eax = 0x9A7145F5u;  // 001D352D mov eax, 0x9A7145F5
    Push(c, c.eax);  // 001D3532 push eax
    Push(c, c.ecx);  // 001D3533 push ecx
    c.eax = c.esp;  // 001D3534 mov eax, esp
    c.ecx = c.esp + 0x34u;  // 001D3536 lea ecx, [esp+0x34]
    W32(c.esp + 0x38u, c.esp);  // 001D353A mov [esp+0x38], esp
    Push(c, c.ecx);  // 001D353E push ecx
    W32(c.eax, c.esi);  // 001D353F mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D3546);  // 001D3541 call 0x001ADA20
    c.ecx = c.esp + 0x38u;  // 001D3546 lea ecx, [esp+0x38]
    goto loc_001D3964;  // 001D354A jmp 0x001D3964
loc_001D354F:
    Push(c, c.ecx);  // 001D354F push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 001D3550 mov [esp+0x2C], esp
    c.eax = c.esp;  // 001D3554 mov eax, esp
    c.edx = c.esp + 0x2Cu;  // 001D3556 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 001D355A push edx
    W32(c.eax, c.esi);  // 001D355B mov [eax], esi
    CallAt(c, 0x001A1510, 0x001D3562);  // 001D355D call 0x001A1510
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001D3562 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001D3564 add esp, 0x08
    ua = (c.ecx & 0xFF);
    Push(c, c.ecx);  // 001D3569 push ecx
    c.eax = c.esp;  // 001D356A mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D356C mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D3570 mov [eax], esi
    if (ua == 0) goto loc_001D37C8;  // 001D3572 jz 0x001D37C8
    CallAt(c, 0x00190070, 0x001D357D);  // 001D3578 call 0x00190070
    c.ecx = R32(c.eax);  // 001D357D mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001D357F add esp, 0x04
    if (c.ecx != 0xC028584Cu) goto loc_001D3611;  // 001D3588 jnz 0x001D3611
    if ((c.ebx & 0xFF) != 0) goto loc_001D3611;  // 001D3590 jnz 0x001D3611
    Push(c, c.ecx);  // 001D3592 push ecx
    c.eax = c.esp;  // 001D3593 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D3595 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D3599 mov [eax], esi
    CallAt(c, 0x00196C70, 0x001D35A0);  // 001D359B call 0x00196C70
    c.eax = R32(c.eax);  // 001D35A0 mov eax, [eax]
    c.edx = R32(0x8CD7DCu);  // 001D35A2 mov edx, [0x008CD7DC]
    c.ecx = c.eax;  // 001D35A8 mov ecx, eax
    Push(c, c.ecx);  // 001D35AA push ecx
    Push(c, 0x3DCCCCCDu);  // 001D35AB push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D35B0 push 0x3F800000
    Push(c, c.edx);  // 001D35B5 push edx
    W32(c.esp + 0x3Cu, c.eax);  // 001D35B6 mov [esp+0x3C], eax
    c.eax = R32(0x8CD9ECu);  // 001D35BA mov eax, [0x008CD9EC]
    Push(c, c.eax);  // 001D35BF push eax
    c.ecx = c.esp + 0x24u;  // 001D35C0 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 001D35C4 push ecx
    c.edx = c.esp + 0x40u;  // 001D35C5 lea edx, [esp+0x40]
    Push(c, c.edx);  // 001D35C9 push edx
    W32(c.esp + 0x2Cu, 0x9B0142C5u);  // 001D35CA mov dword ptr [esp+0x2C], 0x9B0142C5
    CallAt(c, 0x0011A460, 0x001D35D7);  // 001D35D2 call 0x0011A460
    c.esp = c.esp + 0x1Cu;  // 001D35D7 add esp, 0x1C
    c.ecx = c.esp;  // 001D35DA mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001D35DC mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 001D35E0 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D35EA);  // 001D35E5 call 0x0011D5E0
    Push(c, 0x0u);  // 001D35EA push 0x00
    c.eax = 0x9B0142C5u;  // 001D35EC mov eax, 0x9B0142C5
    Push(c, c.eax);  // 001D35F1 push eax
    Push(c, c.ecx);  // 001D35F2 push ecx
    c.eax = c.esp;  // 001D35F3 mov eax, esp
    W32(c.eax, c.esi);  // 001D35F5 mov [eax], esi
    c.eax = c.esp + 0x34u;  // 001D35F7 lea eax, [esp+0x34]
    W32(c.esp + 0x38u, c.esp);  // 001D35FB mov [esp+0x38], esp
    Push(c, c.eax);  // 001D35FF push eax
    CallAt(c, 0x001ADA20, 0x001D3605);  // 001D3600 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001D3605 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 001D3608 lea ecx, [esp+0x24]
    CallAt(c, 0x0011D640, 0x001D3611);  // 001D360C call 0x0011D640
loc_001D3611:
    Push(c, c.ecx);  // 001D3611 push ecx
    c.eax = c.esp;  // 001D3612 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001D3614 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001D3618 mov [eax], esi
    CallAt(c, 0x00190070, 0x001D361F);  // 001D361A call 0x00190070
    W32(c.eax, 0x6279A34u);  // 001D361F mov dword ptr [eax], 0x6279A34
    c.eax = c.esp;  // 001D3625 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001D3627 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001D362B mov [eax], esi
    CallAt(c, 0x00196C70, 0x001D3632);  // 001D362D call 0x00196C70
    c.ecx = R32(c.eax);  // 001D3632 mov ecx, [eax]
    c.eax = R32(0x8CD7DCu);  // 001D3634 mov eax, [0x008CD7DC]
    Push(c, 0x0u);  // 001D3639 push 0x00
    c.edx = c.ecx;  // 001D363B mov edx, ecx
    Push(c, c.edx);  // 001D363D push edx
    Push(c, 0x3DCCCCCDu);  // 001D363E push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D3643 push 0x3F800000
    Push(c, c.eax);  // 001D3648 push eax
    W32(c.esp + 0x3Cu, c.ecx);  // 001D3649 mov [esp+0x3C], ecx
    c.ecx = R32(0x8CDFB0u);  // 001D364D mov ecx, [0x008CDFB0]
    Push(c, c.ecx);  // 001D3653 push ecx
    Push(c, 0x9A7145F5u);  // 001D3654 push 0x9A7145F5
    Push(c, c.esi);  // 001D3659 push esi
    CallAt(c, R32(0x9225E4u), 0x001D3660);  // 001D365A call [0x009225E4]
    Push(c, 0x3F800000u);  // 001D3660 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x001D366B);  // 001D3665 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001D366B fadd [0x0083EBA8]
    FstpF(c, c.esp + 0x4Cu);  // 001D3671 fstp [esp+0x4C]
    c.edx = R32(c.esp + 0x4Cu);  // 001D3675 mov edx, [esp+0x4C]
    Push(c, c.edx);  // 001D3679 push edx
    CallAt(c, 0x0011E4F0, 0x001D367F);  // 001D367A call 0x0011E4F0
    c.esp = c.esp + 0x28u;  // 001D367F add esp, 0x28
    c.eax = c.esp;  // 001D3682 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D3684 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D3688 mov [eax], esi
    CallAt(c, 0x00196C70, 0x001D368F);  // 001D368A call 0x00196C70
    c.eax = R32(c.eax);  // 001D368F mov eax, [eax]
    c.edx = R32(0x8CD7DCu);  // 001D3691 mov edx, [0x008CD7DC]
    Push(c, 0x1u);  // 001D3697 push 0x01
    c.ecx = c.eax;  // 001D3699 mov ecx, eax
    Push(c, c.ecx);  // 001D369B push ecx
    Push(c, 0x3DCCCCCDu);  // 001D369C push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D36A1 push 0x3F800000
    Push(c, c.edx);  // 001D36A6 push edx
    W32(c.esp + 0x40u, c.eax);  // 001D36A7 mov [esp+0x40], eax
    c.eax = R32(0x8CDF68u);  // 001D36AB mov eax, [0x008CDF68]
    Push(c, c.eax);  // 001D36B0 push eax
    Push(c, 0x9A7145F5u);  // 001D36B1 push 0x9A7145F5
    Push(c, c.esi);  // 001D36B6 push esi
    CallAt(c, R32(0x9225E4u), 0x001D36BD);  // 001D36B7 call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 001D36BD add esp, 0x20
    c.ecx = c.esp;  // 001D36C0 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D36C2 mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 001D36C6 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D36D0);  // 001D36CB call 0x0011D5E0
    Push(c, 0x0u);  // 001D36D0 push 0x00
    c.eax = 0x9A7145F5u;  // 001D36D2 mov eax, 0x9A7145F5
    Push(c, c.eax);  // 001D36D7 push eax
    Push(c, c.ecx);  // 001D36D8 push ecx
    c.eax = c.esp;  // 001D36D9 mov eax, esp
    c.ecx = c.esp + 0x38u;  // 001D36DB lea ecx, [esp+0x38]
    W32(c.esp + 0x1Cu, c.esp);  // 001D36DF mov [esp+0x1C], esp
    Push(c, c.ecx);  // 001D36E3 push ecx
    W32(c.eax, c.esi);  // 001D36E4 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D36EB);  // 001D36E6 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001D36EB add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 001D36EE lea ecx, [esp+0x28]
    CallAt(c, 0x0011D640, 0x001D36F7);  // 001D36F2 call 0x0011D640
    Push(c, c.ecx);  // 001D36F7 push ecx
    c.eax = c.esp;  // 001D36F8 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D36FA mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D36FE mov [eax], esi
    CallAt(c, 0x00196C70, 0x001D3705);  // 001D3700 call 0x00196C70
    c.edx = R32(c.eax);  // 001D3705 mov edx, [eax]
    Push(c, 0x1u);  // 001D3707 push 0x01
    c.eax = c.edx;  // 001D3709 mov eax, edx
    Push(c, c.eax);  // 001D370B push eax
    Push(c, 0x3DCCCCCDu);  // 001D370C push 0x3DCCCCCD
    W32(c.esp + 0x38u, c.edx);  // 001D3711 mov [esp+0x38], edx
    Push(c, 0x3F800000u);  // 001D3715 push 0x3F800000
    c.ecx = R32(0x8CD7DCu);  // 001D371A mov ecx, [0x008CD7DC]
    c.edx = R32(0x8CDF20u);  // 001D3720 mov edx, [0x008CDF20]
    Push(c, c.ecx);  // 001D3726 push ecx
    Push(c, c.edx);  // 001D3727 push edx
    Push(c, 0x9A7145F5u);  // 001D3728 push 0x9A7145F5
    Push(c, c.esi);  // 001D372D push esi
    CallAt(c, R32(0x9225E4u), 0x001D3734);  // 001D372E call [0x009225E4]
    Push(c, 0x3F800000u);  // 001D3734 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x001D373F);  // 001D3739 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001D373F fadd [0x0083EBA8]
    FstpF(c, c.esp + 0x4Cu);  // 001D3745 fstp [esp+0x4C]
    c.eax = R32(c.esp + 0x4Cu);  // 001D3749 mov eax, [esp+0x4C]
    Push(c, c.eax);  // 001D374D push eax
    CallAt(c, 0x0011E4F0, 0x001D3753);  // 001D374E call 0x0011E4F0
    c.esp = c.esp + 0x28u;  // 001D3753 add esp, 0x28
    c.eax = c.esp;  // 001D3756 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001D3758 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001D375C mov [eax], esi
    CallAt(c, 0x00196C70, 0x001D3763);  // 001D375E call 0x00196C70
    c.ecx = R32(c.eax);  // 001D3763 mov ecx, [eax]
    c.eax = R32(0x8CD7DCu);  // 001D3765 mov eax, [0x008CD7DC]
    Push(c, 0x1u);  // 001D376A push 0x01
    c.edx = c.ecx;  // 001D376C mov edx, ecx
    Push(c, c.edx);  // 001D376E push edx
    Push(c, 0x3DCCCCCDu);  // 001D376F push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D3774 push 0x3F800000
    Push(c, c.eax);  // 001D3779 push eax
    W32(c.esp + 0x3Cu, c.ecx);  // 001D377A mov [esp+0x3C], ecx
    c.ecx = R32(0x8CDED8u);  // 001D377E mov ecx, [0x008CDED8]
    Push(c, c.ecx);  // 001D3784 push ecx
    Push(c, 0x9A7145F5u);  // 001D3785 push 0x9A7145F5
    Push(c, c.esi);  // 001D378A push esi
    CallAt(c, R32(0x9225E4u), 0x001D3791);  // 001D378B call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 001D3791 add esp, 0x20
    c.ecx = c.esp;  // 001D3794 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001D3796 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 001D379A push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D37A4);  // 001D379F call 0x0011D5E0
    Push(c, 0x0u);  // 001D37A4 push 0x00
    c.eax = 0x9A7145F5u;  // 001D37A6 mov eax, 0x9A7145F5
    Push(c, c.eax);  // 001D37AB push eax
    Push(c, c.ecx);  // 001D37AC push ecx
    c.eax = c.esp;  // 001D37AD mov eax, esp
    c.edx = c.esp + 0x34u;  // 001D37AF lea edx, [esp+0x34]
    W32(c.esp + 0x38u, c.esp);  // 001D37B3 mov [esp+0x38], esp
    Push(c, c.edx);  // 001D37B7 push edx
    W32(c.eax, c.esi);  // 001D37B8 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D37BF);  // 001D37BA call 0x001ADA20
    c.ecx = c.esp + 0x38u;  // 001D37BF lea ecx, [esp+0x38]
    goto loc_001D3964;  // 001D37C3 jmp 0x001D3964
loc_001D37C8:
    CallAt(c, 0x00190070, 0x001D37CD);  // 001D37C8 call 0x00190070
    c.ecx = R32(c.eax);  // 001D37CD mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001D37CF add esp, 0x04
    if (c.ecx == 0xC028584Cu) {  // 001D37D8 jnz 0x001D37E2
        if ((c.ebx & 0xFF) == 0) goto loc_001D386F;  // 001D37DC jz 0x001D386F
    }
    Push(c, c.ecx);  // 001D37E2 push ecx
    c.eax = c.esp;  // 001D37E3 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D37E5 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D37E9 mov [eax], esi
    CallAt(c, 0x00196C70, 0x001D37F0);  // 001D37EB call 0x00196C70
    c.eax = R32(c.eax);  // 001D37F0 mov eax, [eax]
    c.edx = R32(0x8CD7DCu);  // 001D37F2 mov edx, [0x008CD7DC]
    Push(c, 0x1u);  // 001D37F8 push 0x01
    c.ecx = c.eax;  // 001D37FA mov ecx, eax
    Push(c, c.ecx);  // 001D37FC push ecx
    Push(c, 0x3DCCCCCDu);  // 001D37FD push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D3802 push 0x3F800000
    Push(c, c.edx);  // 001D3807 push edx
    W32(c.esp + 0x40u, c.eax);  // 001D3808 mov [esp+0x40], eax
    c.eax = R32(0x8CD9D4u);  // 001D380C mov eax, [0x008CD9D4]
    Push(c, c.eax);  // 001D3811 push eax
    Push(c, 0x9B0142C5u);  // 001D3812 push 0x9B0142C5
    Push(c, c.esi);  // 001D3817 push esi
    CallAt(c, R32(0x9225E4u), 0x001D381E);  // 001D3818 call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 001D381E add esp, 0x20
    c.ecx = c.esp;  // 001D3821 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D3823 mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 001D3827 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D3831);  // 001D382C call 0x0011D5E0
    Push(c, 0x0u);  // 001D3831 push 0x00
    c.eax = 0x9B0142C5u;  // 001D3833 mov eax, 0x9B0142C5
    Push(c, c.eax);  // 001D3838 push eax
    Push(c, c.ecx);  // 001D3839 push ecx
    c.eax = c.esp;  // 001D383A mov eax, esp
    c.ecx = c.esp + 0x38u;  // 001D383C lea ecx, [esp+0x38]
    W32(c.esp + 0x1Cu, c.esp);  // 001D3840 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 001D3844 push ecx
    W32(c.eax, c.esi);  // 001D3845 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D384C);  // 001D3847 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001D384C add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 001D384F lea ecx, [esp+0x28]
    CallAt(c, 0x0011D640, 0x001D3858);  // 001D3853 call 0x0011D640
    Push(c, c.ecx);  // 001D3858 push ecx
    c.eax = c.esp;  // 001D3859 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D385B mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D385F mov [eax], esi
    CallAt(c, 0x00190070, 0x001D3866);  // 001D3861 call 0x00190070
    c.esp = c.esp + 0x4u;  // 001D3866 add esp, 0x04
    W32(c.eax, 0xC028584Cu);  // 001D3869 mov dword ptr [eax], 0xC028584C
loc_001D386F:
    Push(c, 0x64u);  // 001D386F push 0x64
    CallAt(c, R32(0x92222Cu), 0x001D3877);  // 001D3871 call [0x0092222C]
    c.ecx = 0u;  // 001D3877 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 001D3879 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x3Cu)) ? 1u : 0u);  // 001D387F setl cl
    if (c.ecx != 0) {  // 001D3884 jz 0x001D38C8
        Push(c, c.ecx);  // 001D3886 push ecx
        c.eax = c.esp;  // 001D3887 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 001D3889 mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 001D388D mov [eax], esi
        CallAt(c, 0x00196C70, 0x001D3894);  // 001D388F call 0x00196C70
        c.edx = R32(c.eax);  // 001D3894 mov edx, [eax]
        c.ecx = R32(0x8CD7DCu);  // 001D3896 mov ecx, [0x008CD7DC]
        Push(c, 0x1u);  // 001D389C push 0x01
        c.eax = c.edx;  // 001D389E mov eax, edx
        Push(c, c.eax);  // 001D38A0 push eax
        Push(c, 0x3DCCCCCDu);  // 001D38A1 push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001D38A6 push 0x3F800000
        Push(c, c.ecx);  // 001D38AB push ecx
        W32(c.esp + 0x3Cu, c.edx);  // 001D38AC mov [esp+0x3C], edx
        c.edx = R32(0x8CDA1Cu);  // 001D38B0 mov edx, [0x008CDA1C]
        Push(c, c.edx);  // 001D38B6 push edx
        Push(c, 0x80BD2428u);  // 001D38B7 push 0x80BD2428
        Push(c, c.esi);  // 001D38BC push esi
        CallAt(c, R32(0x9225E4u), 0x001D38C3);  // 001D38BD call [0x009225E4]
        c.esp = c.esp + 0x24u;  // 001D38C3 add esp, 0x24
        goto loc_001D3934;  // 001D38C6 jmp 0x001D3934
    }
    c.ecx = 0u;  // 001D38C8 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x5Au)) ? 1u : 0u);  // 001D38CD setl cl
    c.eax = c.ecx;  // 001D38D0 mov eax, ecx
    Push(c, c.ecx);  // 001D38D2 push ecx
    ua = c.eax;
    c.eax = c.esp;  // 001D38D5 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D38D7 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D38DB mov [eax], esi
    if (ua != 0) {  // 001D38DD jz 0x001D38F2
        CallAt(c, 0x00196C70, 0x001D38E4);  // 001D38DF call 0x00196C70
        c.edx = R32(c.eax);  // 001D38E4 mov edx, [eax]
        W32(c.esp + 0x2Cu, c.edx);  // 001D38E6 mov [esp+0x2C], edx
        c.edx = R32(0x8CD9BCu);  // 001D38EA mov edx, [0x008CD9BC]
        goto loc_001D3903;  // 001D38F0 jmp 0x001D3903
    }
    CallAt(c, 0x00196C70, 0x001D38F7);  // 001D38F2 call 0x00196C70
    c.edx = R32(c.eax);  // 001D38F7 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 001D38F9 mov [esp+0x2C], edx
    c.edx = R32(0x8CDA04u);  // 001D38FD mov edx, [0x008CDA04]
loc_001D3903:
    c.eax = R32(c.esp + 0x2Cu);  // 001D3903 mov eax, [esp+0x2C]
    c.ecx = R32(0x8CD7DCu);  // 001D3907 mov ecx, [0x008CD7DC]
    Push(c, c.eax);  // 001D390D push eax
    Push(c, 0x3DCCCCCDu);  // 001D390E push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D3913 push 0x3F800000
    Push(c, c.ecx);  // 001D3918 push ecx
    Push(c, c.edx);  // 001D3919 push edx
    c.eax = c.esp + 0x24u;  // 001D391A lea eax, [esp+0x24]
    c.ecx = c.esp + 0x3Cu;  // 001D391E lea ecx, [esp+0x3C]
    Push(c, c.eax);  // 001D3922 push eax
    Push(c, c.ecx);  // 001D3923 push ecx
    W32(c.esp + 0x2Cu, 0x80BD2428u);  // 001D3924 mov dword ptr [esp+0x2C], 0x80BD2428
    CallAt(c, 0x0011A460, 0x001D3931);  // 001D392C call 0x0011A460
    c.esp = c.esp + 0x20u;  // 001D3931 add esp, 0x20
loc_001D3934:
    Push(c, c.ecx);  // 001D3934 push ecx
    c.ecx = c.esp;  // 001D3935 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001D3937 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 001D393B push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D3945);  // 001D3940 call 0x0011D5E0
    Push(c, 0x0u);  // 001D3945 push 0x00
    c.eax = 0x80BD2428u;  // 001D3947 mov eax, 0x80BD2428
    Push(c, c.eax);  // 001D394C push eax
    Push(c, c.ecx);  // 001D394D push ecx
    c.eax = c.esp;  // 001D394E mov eax, esp
    c.edx = c.esp + 0x20u;  // 001D3950 lea edx, [esp+0x20]
    W32(c.esp + 0x34u, c.esp);  // 001D3954 mov [esp+0x34], esp
    Push(c, c.edx);  // 001D3958 push edx
    W32(c.eax, c.esi);  // 001D3959 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D3960);  // 001D395B call 0x001ADA20
    c.ecx = c.esp + 0x24u;  // 001D3960 lea ecx, [esp+0x24]
loc_001D3964:
    c.esp = c.esp + 0x14u;  // 001D3964 add esp, 0x14
    CallAt(c, 0x0011D640, 0x001D396C);  // 001D3967 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 001D396C mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 001D3970 pop edi
    c.esi = Pop(c);  // 001D3971 pop esi
    W32(c.fs_base, c.ecx);  // 001D3972 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001D3979 pop ebx
    c.esp = c.esp + 0x14u;  // 001D397A add esp, 0x14
    return Ret(c);  // 001D397D ret
}

// BroScr_StopCoverCrouchIdle (001C0460): (an actor) brought into the crouch cover: turned to the node, and by its weapon (launcher, pistol, rifle) and the idle set it is in the anim from one set to the other with its note tracks
void BroScr_StopCoverCrouchIdle(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001C0460 push 0xFFFFFFFF
    Push(c, 0x371385u);  // 001C0462 push 0x371385
    c.eax = R32(c.fs_base);  // 001C0467 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001C046D push eax
    W32(c.fs_base, c.esp);  // 001C046E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 001C0475 sub esp, 0x08
    Push(c, c.esi);  // 001C0478 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 001C0479 mov esi, [esp+0x1C]
    Push(c, c.edi);  // 001C047D push edi
    Push(c, c.ecx);  // 001C047E push ecx
    c.eax = c.esp;  // 001C047F mov eax, esp
    W32(c.eax, c.esi);  // 001C0481 mov [eax], esi
    c.eax = c.esp + 0x24u;  // 001C0483 lea eax, [esp+0x24]
    W32(c.esp + 0x10u, c.esp);  // 001C0487 mov [esp+0x10], esp
    Push(c, c.eax);  // 001C048B push eax
    CallAt(c, 0x001A0F70, 0x001C0491);  // 001C048C call 0x001A0F70
    Push(c, c.esi);  // 001C0491 push esi
    CallAt(c, 0x0011DB20, 0x001C0497);  // 001C0492 call 0x0011DB20
    c.edi = c.eax;  // 001C0497 mov edi, eax
    c.esp = c.esp + 0xCu;  // 001C0499 add esp, 0x0C
    if (c.edi == 0) {  // 001C049E jnz 0x001C04A5
        c.edi = 0x922E94u;  // 001C04A0 mov edi, 0x922E94
    }
    Push(c, 0x175567A8u);  // 001C04A5 push 0x175567A8
    c.ecx = c.edi;  // 001C04AA mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001C04B1);  // 001C04AC call 0x0011DB70
    if (c.eax == 0) {  // 001C04B3 jnz 0x001C04C7
        c.eax = R32(0x922EB4u);  // 001C04B5 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001C04BA push eax
        Push(c, 0x175567A8u);  // 001C04BB push 0x175567A8
        c.ecx = c.edi;  // 001C04C0 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001C04C7);  // 001C04C2 call 0x0011EA10
    }
    if (R32(c.eax) != 0x3124FE8Fu) goto loc_001C087B;  // 001C04CD jnz 0x001C087B
    c.eax = R32(c.esp + 0x20u);  // 001C04D3 mov eax, [esp+0x20]
    if (c.eax == 0xA39D17DDu) {  // 001C04DC jnz 0x001C0540
        Push(c, c.ecx);  // 001C04DE push ecx
        W32(c.esp + 0x24u, c.esp);  // 001C04DF mov [esp+0x24], esp
        c.eax = c.esp;  // 001C04E3 mov eax, esp
        c.ecx = c.esp + 0x24u;  // 001C04E5 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 001C04E9 push ecx
        W32(c.eax, c.esi);  // 001C04EA mov [eax], esi
        CallAt(c, 0x00184310, 0x001C04F1);  // 001C04EC call 0x00184310
        c.edi = R32(c.eax);  // 001C04F1 mov edi, [eax]
        c.esp = c.esp + 0x8u;  // 001C04F3 add esp, 0x08
        Push(c, 0x83ADFCu);  // 001C04F6 push 0x83ADFC
        c.ecx = c.esp + 0x24u;  // 001C04FB lea ecx, [esp+0x24]
        CallAt(c, 0x0011EB50, 0x001C0504);  // 001C04FF call 0x0011EB50
        Push(c, 0x0u);  // 001C0504 push 0x00
        Push(c, c.edi);  // 001C0506 push edi
        c.edx = c.esp + 0x28u;  // 001C0507 lea edx, [esp+0x28]
        Push(c, c.edx);  // 001C050B push edx
        Push(c, c.esi);  // 001C050C push esi
        W32(c.esp + 0x28u, 0x0u);  // 001C050D mov dword ptr [esp+0x28], 0x00
        CallAt(c, R32(0x922740u), 0x001C051B);  // 001C0515 call [0x00922740]
        c.esp = c.esp + 0x10u;  // 001C051B add esp, 0x10
        c.ecx = c.esp + 0x20u;  // 001C051E lea ecx, [esp+0x20]
        W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 001C0522 mov dword ptr [esp+0x18], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x001C052F);  // 001C052A call 0x0011D640
        c.ecx = R32(c.esp + 0x10u);  // 001C052F mov ecx, [esp+0x10]
        W32(c.fs_base, c.ecx);  // 001C0533 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 001C053A pop edi
        c.esi = Pop(c);  // 001C053B pop esi
        c.esp = c.esp + 0x14u;  // 001C053C add esp, 0x14
        return Ret(c);  // 001C053F ret
    }
    if (c.eax == 0xE6A85D8Cu) goto loc_001C06FB;  // 001C0545 jz 0x001C06FB
    if (c.eax == 0x36B1A5u) goto loc_001C06FB;  // 001C0550 jz 0x001C06FB
    Push(c, c.ecx);  // 001C0556 push ecx
    c.eax = c.esp;  // 001C0557 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001C0559 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001C055D mov [eax], esi
    c.eax = c.esp + 0x24u;  // 001C055F lea eax, [esp+0x24]
    Push(c, c.eax);  // 001C0563 push eax
    CallAt(c, 0x00184310, 0x001C0569);  // 001C0564 call 0x00184310
    c.edi = R32(c.eax);  // 001C0569 mov edi, [eax]
    c.esp = c.esp + 0x8u;  // 001C056B add esp, 0x08
    Push(c, 0x83ADFCu);  // 001C056E push 0x83ADFC
    c.ecx = c.esp + 0x24u;  // 001C0573 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x001C057C);  // 001C0577 call 0x0011EB50
    Push(c, 0x0u);  // 001C057C push 0x00
    Push(c, c.edi);  // 001C057E push edi
    c.ecx = c.esp + 0x28u;  // 001C057F lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 001C0583 push ecx
    Push(c, c.esi);  // 001C0584 push esi
    W32(c.esp + 0x28u, 0x2u);  // 001C0585 mov dword ptr [esp+0x28], 0x02
    CallAt(c, R32(0x922740u), 0x001C0593);  // 001C058D call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001C0593 add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 001C0596 lea ecx, [esp+0x20]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 001C059A mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001C05A7);  // 001C05A2 call 0x0011D640
    c.edx = R32(0x922EFCu);  // 001C05A7 mov edx, [0x00922EFC]
    c.edx = c.edx + 0xB4u;  // 001C05AD add edx, 0xB4
    c.ecx = R32(c.edx);  // 001C05B3 mov ecx, [edx]
    c.esp = c.esp - 0xCu;  // 001C05B5 sub esp, 0x0C
    c.eax = c.esp;  // 001C05B8 mov eax, esp
    W32(c.eax, c.ecx);  // 001C05BA mov [eax], ecx
    c.ecx = R32(c.edx + 0x4u);  // 001C05BC mov ecx, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 001C05BF mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.ecx);  // 001C05C2 mov [eax+0x04], ecx
    Push(c, c.ecx);  // 001C05C5 push ecx
    W32(c.eax + 0x8u, c.edx);  // 001C05C6 mov [eax+0x08], edx
    c.eax = c.esp;  // 001C05C9 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001C05CB mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 001C05CF mov [eax], esi
    CallAt(c, 0x00191D10, 0x001C05D6);  // 001C05D1 call 0x00191D10
    c.eax = R32(c.eax);  // 001C05D6 mov eax, [eax]
    c.esp = c.esp + 0x4u;  // 001C05D8 add esp, 0x04
    Push(c, c.eax);  // 001C05DB push eax
    c.ecx = c.esp + 0x30u;  // 001C05DC lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 001C05E0 push ecx
    CallAt(c, 0x0018E280, 0x001C05E6);  // 001C05E1 call 0x0018E280
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 001C05E6 mov al, byte ptr [eax]
    c.esp = c.esp + 0x14u;  // 001C05E8 add esp, 0x14
    if ((c.eax & 0xFF) == 0) {  // 001C05ED jnz 0x001C0606
        Push(c, c.ecx);  // 001C05EF push ecx
        c.eax = c.esp;  // 001C05F0 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 001C05F2 mov [esp+0x24], esp
        W32(c.eax, c.esi);  // 001C05F6 mov [eax], esi
        CallAt(c, 0x00191D10, 0x001C05FD);  // 001C05F8 call 0x00191D10
        c.esp = c.esp + 0x4u;  // 001C05FD add esp, 0x04
        W32(c.eax, 0x61u);  // 001C0600 mov dword ptr [eax], 0x61
    }
    Push(c, c.ecx);  // 001C0606 push ecx
    c.eax = c.esp;  // 001C0607 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001C0609 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001C060D mov [eax], esi
    CallAt(c, 0x00191D10, 0x001C0614);  // 001C060F call 0x00191D10
    c.ecx = R32(c.eax);  // 001C0614 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001C0616 add esp, 0x04
    if (c.ecx != 0x62u) goto loc_001C0BF7;  // 001C061C jnz 0x001C0BF7
    Push(c, c.ecx);  // 001C0622 push ecx
    c.eax = c.esp;  // 001C0623 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001C0625 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001C0629 mov [eax], esi
    CallAt(c, 0x00190270, 0x001C0630);  // 001C062B call 0x00190270
    W32(c.eax, 0x36B1A5u);  // 001C0630 mov dword ptr [eax], 0x36B1A5
    c.edx = R32(0x922EA8u);  // 001C0636 mov edx, [0x00922EA8]
    c.esp = c.esp + 0x4u;  // 001C063C add esp, 0x04
    Push(c, c.edx);  // 001C063F push edx
    Push(c, c.ecx);  // 001C0640 push ecx
    c.eax = c.esp;  // 001C0641 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001C0643 mov [esp+0x28], esp
    Push(c, c.ecx);  // 001C0647 push ecx
    W32(c.eax, 0x1u);  // 001C0648 mov dword ptr [eax], 0x01
    c.eax = c.esp;  // 001C064E mov eax, esp
    W32(c.eax, 0x0u);  // 001C0650 mov dword ptr [eax], 0x00
    W32(c.esp + 0x2Cu, c.esp);  // 001C0656 mov [esp+0x2C], esp
    c.eax = 0x385D90u;  // 001C065A mov eax, 0x385D90
    Push(c, c.eax);  // 001C065F push eax
    c.eax = R32(0x8CE8D4u);  // 001C0660 mov eax, [0x008CE8D4]
    c.ecx = 0xC1165808u;  // 001C0665 mov ecx, 0xC1165808
    Push(c, c.ecx);  // 001C066A push ecx
    Push(c, c.eax);  // 001C066B push eax
    Push(c, c.ecx);  // 001C066C push ecx
    c.eax = c.esp;  // 001C066D mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001C066F mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 001C0673 mov [eax], esi
    CallAt(c, 0x001BA730, 0x001C067A);  // 001C0675 call 0x001BA730
    Push(c, 0x3F400000u);  // 001C067A push 0x3F400000
    CallAt(c, 0x0011E4F0, 0x001C0684);  // 001C067F call 0x0011E4F0
    Push(c, 0x64u);  // 001C0684 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001C068C);  // 001C0686 call [0x0092222C]
    c.esp = c.esp + 0x24u;  // 001C068C add esp, 0x24
    Push(c, c.ecx);  // 001C068F push ecx
    ua = c.eax; ub = 0x32u;
    c.eax = c.esp;  // 001C0693 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001C0695 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001C0699 mov [eax], esi
    if (int32_t(ua) <= int32_t(ub)) goto loc_001C0A52;  // 001C069B jle 0x001C0A52
    CallAt(c, 0x00191D10, 0x001C06A6);  // 001C06A1 call 0x00191D10
    W32(c.eax, 0x61u);  // 001C06A6 mov dword ptr [eax], 0x61
    W32(c.esp + 0x24u, c.esp);  // 001C06AC mov [esp+0x24], esp
loc_001C06B0:
    c.eax = c.esp;  // 001C06B0 mov eax, esp
    W32(c.eax, c.esi);  // 001C06B2 mov [eax], esi
    CallAt(c, 0x00190270, 0x001C06B9);  // 001C06B4 call 0x00190270
    W32(c.eax, 0x3124FE8Fu);  // 001C06B9 mov dword ptr [eax], 0x3124FE8F
    c.ecx = R32(0x922EA8u);  // 001C06BF mov ecx, [0x00922EA8]
    c.esp = c.esp + 0x4u;  // 001C06C5 add esp, 0x04
    Push(c, c.ecx);  // 001C06C8 push ecx
    Push(c, c.ecx);  // 001C06C9 push ecx
    c.eax = c.esp;  // 001C06CA mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001C06CC mov [esp+0x28], esp
    Push(c, c.ecx);  // 001C06D0 push ecx
    W32(c.eax, 0x1u);  // 001C06D1 mov dword ptr [eax], 0x01
    c.eax = c.esp;  // 001C06D7 mov eax, esp
    W32(c.eax, 0x0u);  // 001C06D9 mov dword ptr [eax], 0x00
    c.edx = R32(0x8CE4B4u);  // 001C06DF mov edx, [0x008CE4B4]
    W32(c.esp + 0x2Cu, c.esp);  // 001C06E5 mov [esp+0x2C], esp
    c.eax = 0x385D90u;  // 001C06E9 mov eax, 0x385D90
    Push(c, c.eax);  // 001C06EE push eax
    c.ecx = 0xC1165808u;  // 001C06EF mov ecx, 0xC1165808
    Push(c, c.ecx);  // 001C06F4 push ecx
    Push(c, c.edx);  // 001C06F5 push edx
    goto loc_001C0BE6;  // 001C06F6 jmp 0x001C0BE6
loc_001C06FB:
    Push(c, c.ecx);  // 001C06FB push ecx
    W32(c.esp + 0x24u, c.esp);  // 001C06FC mov [esp+0x24], esp
    c.eax = c.esp;  // 001C0700 mov eax, esp
    c.edx = c.esp + 0x24u;  // 001C0702 lea edx, [esp+0x24]
    Push(c, c.edx);  // 001C0706 push edx
    W32(c.eax, c.esi);  // 001C0707 mov [eax], esi
    CallAt(c, 0x00184310, 0x001C070E);  // 001C0709 call 0x00184310
    c.edi = R32(c.eax);  // 001C070E mov edi, [eax]
    c.esp = c.esp + 0x8u;  // 001C0710 add esp, 0x08
    Push(c, 0x83ADFCu);  // 001C0713 push 0x83ADFC
    c.ecx = c.esp + 0x24u;  // 001C0718 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x001C0721);  // 001C071C call 0x0011EB50
    Push(c, 0x0u);  // 001C0721 push 0x00
    Push(c, c.edi);  // 001C0723 push edi
    c.eax = c.esp + 0x28u;  // 001C0724 lea eax, [esp+0x28]
    Push(c, c.eax);  // 001C0728 push eax
    Push(c, c.esi);  // 001C0729 push esi
    W32(c.esp + 0x28u, 0x1u);  // 001C072A mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x922740u), 0x001C0738);  // 001C0732 call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001C0738 add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 001C073B lea ecx, [esp+0x20]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 001C073F mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001C074C);  // 001C0747 call 0x0011D640
    Push(c, c.ecx);  // 001C074C push ecx
    c.eax = c.esp;  // 001C074D mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001C074F mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001C0753 mov [eax], esi
    CallAt(c, 0x00191D10, 0x001C075A);  // 001C0755 call 0x00191D10
    c.ecx = R32(0x922EFCu);  // 001C075A mov ecx, [0x00922EFC]
    c.eax = R32(c.eax);  // 001C0760 mov eax, [eax]
    c.ecx = c.ecx + 0xA8u;  // 001C0762 add ecx, 0xA8
    c.edi = c.ecx;  // 001C0768 mov edi, ecx
    c.ecx = R32(c.edi);  // 001C076A mov ecx, [edi]
    c.edx = R32(c.edi + 0x4u);  // 001C076C mov edx, [edi+0x04]
    c.edi = R32(c.edi + 0x8u);  // 001C076F mov edi, [edi+0x08]
    c.esp = c.esp + 0x4u;  // 001C0772 add esp, 0x04
    if (c.eax == c.ecx) goto loc_001C0798;  // 001C0777 jz 0x001C0798
    if (c.eax == c.edx) goto loc_001C0798;  // 001C077B jz 0x001C0798
    if (c.eax == c.edi) goto loc_001C0798;  // 001C077F jz 0x001C0798
    Push(c, c.ecx);  // 001C0781 push ecx
    c.eax = c.esp;  // 001C0782 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001C0784 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001C0788 mov [eax], esi
    CallAt(c, 0x00191D10, 0x001C078F);  // 001C078A call 0x00191D10
    c.esp = c.esp + 0x4u;  // 001C078F add esp, 0x04
    W32(c.eax, 0x61u);  // 001C0792 mov dword ptr [eax], 0x61
loc_001C0798:
    Push(c, c.ecx);  // 001C0798 push ecx
    c.eax = c.esp;  // 001C0799 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001C079B mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001C079F mov [eax], esi
    CallAt(c, 0x00191D10, 0x001C07A6);  // 001C07A1 call 0x00191D10
    c.ecx = R32(c.eax);  // 001C07A6 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001C07A8 add esp, 0x04
    if (c.ecx != 0x62u) goto loc_001C0BF7;  // 001C07AE jnz 0x001C0BF7
    Push(c, c.ecx);  // 001C07B4 push ecx
    c.eax = c.esp;  // 001C07B5 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001C07B7 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001C07BB mov [eax], esi
    CallAt(c, 0x00190270, 0x001C07C2);  // 001C07BD call 0x00190270
    W32(c.eax, 0x36B1A5u);  // 001C07C2 mov dword ptr [eax], 0x36B1A5
    c.edx = R32(0x922EA8u);  // 001C07C8 mov edx, [0x00922EA8]
    c.esp = c.esp + 0x4u;  // 001C07CE add esp, 0x04
    Push(c, c.edx);  // 001C07D1 push edx
    Push(c, c.ecx);  // 001C07D2 push ecx
    c.eax = c.esp;  // 001C07D3 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001C07D5 mov [esp+0x28], esp
    Push(c, c.ecx);  // 001C07D9 push ecx
    W32(c.eax, 0x1u);  // 001C07DA mov dword ptr [eax], 0x01
    c.eax = c.esp;  // 001C07E0 mov eax, esp
    W32(c.eax, 0x0u);  // 001C07E2 mov dword ptr [eax], 0x00
    W32(c.esp + 0x2Cu, c.esp);  // 001C07E8 mov [esp+0x2C], esp
    c.eax = 0x385D90u;  // 001C07EC mov eax, 0x385D90
    Push(c, c.eax);  // 001C07F1 push eax
    c.eax = R32(0x8CEED4u);  // 001C07F2 mov eax, [0x008CEED4]
    c.ecx = 0xC1165808u;  // 001C07F7 mov ecx, 0xC1165808
    Push(c, c.ecx);  // 001C07FC push ecx
    Push(c, c.eax);  // 001C07FD push eax
    Push(c, c.ecx);  // 001C07FE push ecx
    c.eax = c.esp;  // 001C07FF mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001C0801 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 001C0805 mov [eax], esi
    CallAt(c, 0x001BA730, 0x001C080C);  // 001C0807 call 0x001BA730
    Push(c, 0x3F400000u);  // 001C080C push 0x3F400000
    CallAt(c, 0x0011E4F0, 0x001C0816);  // 001C0811 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 001C0816 add esp, 0x1C
    c.eax = c.esp;  // 001C0819 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001C081B mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001C081F mov [eax], esi
    CallAt(c, 0x00191D10, 0x001C0826);  // 001C0821 call 0x00191D10
    W32(c.eax, 0x61u);  // 001C0826 mov dword ptr [eax], 0x61
    c.eax = c.esp;  // 001C082C mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001C082E mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001C0832 mov [eax], esi
    CallAt(c, 0x00190270, 0x001C0839);  // 001C0834 call 0x00190270
    W32(c.eax, 0x3124FE8Fu);  // 001C0839 mov dword ptr [eax], 0x3124FE8F
    c.ecx = R32(0x922EA8u);  // 001C083F mov ecx, [0x00922EA8]
    c.esp = c.esp + 0x4u;  // 001C0845 add esp, 0x04
    Push(c, c.ecx);  // 001C0848 push ecx
    Push(c, c.ecx);  // 001C0849 push ecx
    c.eax = c.esp;  // 001C084A mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001C084C mov [esp+0x28], esp
    Push(c, c.ecx);  // 001C0850 push ecx
    W32(c.eax, 0x1u);  // 001C0851 mov dword ptr [eax], 0x01
    c.eax = c.esp;  // 001C0857 mov eax, esp
    W32(c.eax, 0x0u);  // 001C0859 mov dword ptr [eax], 0x00
    c.edx = R32(0x8CECE8u);  // 001C085F mov edx, [0x008CECE8]
    W32(c.esp + 0x2Cu, c.esp);  // 001C0865 mov [esp+0x2C], esp
    c.eax = 0x385D90u;  // 001C0869 mov eax, 0x385D90
    Push(c, c.eax);  // 001C086E push eax
    c.ecx = 0xC1165808u;  // 001C086F mov ecx, 0xC1165808
    Push(c, c.ecx);  // 001C0874 push ecx
    Push(c, c.edx);  // 001C0875 push edx
    goto loc_001C0BE6;  // 001C0876 jmp 0x001C0BE6
loc_001C087B:
    c.eax = 0x385D90u;  // 001C087B mov eax, 0x385D90
    Push(c, c.eax);  // 001C0880 push eax
    c.ecx = 0xC1165808u;  // 001C0881 mov ecx, 0xC1165808
    Push(c, c.ecx);  // 001C0886 push ecx
    Push(c, c.ecx);  // 001C0887 push ecx
    c.eax = c.esp;  // 001C0888 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 001C088A mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 001C088E mov [eax], esi
    CallAt(c, 0x001A00C0, 0x001C0895);  // 001C0890 call 0x001A00C0
    c.eax = R32(c.esp + 0x2Cu);  // 001C0895 mov eax, [esp+0x2C]
    c.esp = c.esp + 0xCu;  // 001C0899 add esp, 0x0C
    if (c.eax == 0xE6A85D8Cu) goto loc_001C0AEA;  // 001C08A1 jz 0x001C0AEA
    if (c.eax == 0x36B1A5u) goto loc_001C0AEA;  // 001C08AC jz 0x001C0AEA
    Push(c, c.ecx);  // 001C08B2 push ecx
    ua = c.eax; ub = 0xA39D17DDu;
    c.eax = c.esp;  // 001C08B8 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001C08BA mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001C08BE mov [eax], esi
    if (ua == ub) {  // 001C08C0 jnz 0x001C0956
        c.eax = c.esp + 0x24u;  // 001C08C6 lea eax, [esp+0x24]
        Push(c, c.eax);  // 001C08CA push eax
        CallAt(c, 0x00184310, 0x001C08D0);  // 001C08CB call 0x00184310
        c.edi = R32(c.eax);  // 001C08D0 mov edi, [eax]
        c.esp = c.esp + 0x8u;  // 001C08D2 add esp, 0x08
        Push(c, 0x83ADFCu);  // 001C08D5 push 0x83ADFC
        c.ecx = c.esp + 0x24u;  // 001C08DA lea ecx, [esp+0x24]
        CallAt(c, 0x0011EB50, 0x001C08E3);  // 001C08DE call 0x0011EB50
        Push(c, 0x0u);  // 001C08E3 push 0x00
        Push(c, c.edi);  // 001C08E5 push edi
        c.ecx = c.esp + 0x28u;  // 001C08E6 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 001C08EA push ecx
        Push(c, c.esi);  // 001C08EB push esi
        W32(c.esp + 0x28u, 0x4u);  // 001C08EC mov dword ptr [esp+0x28], 0x04
        CallAt(c, R32(0x922740u), 0x001C08FA);  // 001C08F4 call [0x00922740]
        c.esp = c.esp + 0x10u;  // 001C08FA add esp, 0x10
        c.ecx = c.esp + 0x20u;  // 001C08FD lea ecx, [esp+0x20]
        W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 001C0901 mov dword ptr [esp+0x18], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x001C090E);  // 001C0909 call 0x0011D640
        Push(c, c.ecx);  // 001C090E push ecx
        c.eax = c.esp;  // 001C090F mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 001C0911 mov [esp+0x24], esp
        W32(c.eax, c.esi);  // 001C0915 mov [eax], esi
        CallAt(c, 0x00190270, 0x001C091C);  // 001C0917 call 0x00190270
        W32(c.eax, 0x3124FE8Fu);  // 001C091C mov dword ptr [eax], 0x3124FE8F
        c.edx = R32(0x922EA8u);  // 001C0922 mov edx, [0x00922EA8]
        c.esp = c.esp + 0x4u;  // 001C0928 add esp, 0x04
        Push(c, c.edx);  // 001C092B push edx
        Push(c, c.ecx);  // 001C092C push ecx
        c.eax = c.esp;  // 001C092D mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 001C092F mov [esp+0x28], esp
        W32(c.eax, 0x1u);  // 001C0933 mov dword ptr [eax], 0x01
        Push(c, c.ecx);  // 001C0939 push ecx
        c.eax = c.esp;  // 001C093A mov eax, esp
        W32(c.eax, 0x0u);  // 001C093C mov dword ptr [eax], 0x00
        c.eax = 0x385D90u;  // 001C0942 mov eax, 0x385D90
        W32(c.esp + 0x2Cu, c.esp);  // 001C0947 mov [esp+0x2C], esp
        Push(c, c.eax);  // 001C094B push eax
        c.eax = R32(0x8CEC64u);  // 001C094C mov eax, [0x008CEC64]
        goto loc_001C0BDF;  // 001C0951 jmp 0x001C0BDF
    }
    c.ecx = c.esp + 0x24u;  // 001C0956 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 001C095A push ecx
    CallAt(c, 0x00184310, 0x001C0960);  // 001C095B call 0x00184310
    c.edi = R32(c.eax);  // 001C0960 mov edi, [eax]
    c.esp = c.esp + 0x8u;  // 001C0962 add esp, 0x08
    Push(c, 0x83ADFCu);  // 001C0965 push 0x83ADFC
    c.ecx = c.esp + 0x24u;  // 001C096A lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x001C0973);  // 001C096E call 0x0011EB50
    Push(c, 0x0u);  // 001C0973 push 0x00
    Push(c, c.edi);  // 001C0975 push edi
    c.edx = c.esp + 0x28u;  // 001C0976 lea edx, [esp+0x28]
    Push(c, c.edx);  // 001C097A push edx
    Push(c, c.esi);  // 001C097B push esi
    W32(c.esp + 0x28u, 0x5u);  // 001C097C mov dword ptr [esp+0x28], 0x05
    CallAt(c, R32(0x922740u), 0x001C098A);  // 001C0984 call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001C098A add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 001C098D lea ecx, [esp+0x20]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 001C0991 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001C099E);  // 001C0999 call 0x0011D640
    Push(c, 0x64u);  // 001C099E push 0x64
    CallAt(c, R32(0x92222Cu), 0x001C09A6);  // 001C09A0 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001C09A6 add esp, 0x04
    if (int32_t(c.eax) <= int32_t(0x46u)) {  // 001C09AC jnle 0x001C09F4
        c.eax = R32(0x922EFCu);  // 001C09AE mov eax, [0x00922EFC]
        c.eax = c.eax + 0x11Cu;  // 001C09B3 add eax, 0x11C
        c.edx = R32(c.eax);  // 001C09B8 mov edx, [eax]
        c.esp = c.esp - 0xCu;  // 001C09BA sub esp, 0x0C
        c.ecx = c.esp;  // 001C09BD mov ecx, esp
        W32(c.ecx, c.edx);  // 001C09BF mov [ecx], edx
        c.edx = R32(c.eax + 0x4u);  // 001C09C1 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 001C09C4 mov eax, [eax+0x08]
        W32(c.ecx + 0x4u, c.edx);  // 001C09C7 mov [ecx+0x04], edx
        Push(c, c.ecx);  // 001C09CA push ecx
        W32(c.ecx + 0x8u, c.eax);  // 001C09CB mov [ecx+0x08], eax
        c.eax = c.esp;  // 001C09CE mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 001C09D0 mov [esp+0x30], esp
        W32(c.eax, c.esi);  // 001C09D4 mov [eax], esi
        CallAt(c, 0x00191D10, 0x001C09DB);  // 001C09D6 call 0x00191D10
        c.ecx = R32(c.eax);  // 001C09DB mov ecx, [eax]
        c.esp = c.esp + 0x4u;  // 001C09DD add esp, 0x04
        Push(c, c.ecx);  // 001C09E0 push ecx
        c.edx = c.esp + 0x1Bu;  // 001C09E1 lea edx, [esp+0x1B]
        Push(c, c.edx);  // 001C09E5 push edx
        CallAt(c, 0x0018E280, 0x001C09EB);  // 001C09E6 call 0x0018E280
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001C09EB mov cl, byte ptr [eax]
        c.esp = c.esp + 0x14u;  // 001C09ED add esp, 0x14
        if ((c.ecx & 0xFF) != 0) goto loc_001C0A28;  // 001C09F2 jnz 0x001C0A28
    }
    Push(c, 0x64u);  // 001C09F4 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001C09FC);  // 001C09F6 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001C09FC add esp, 0x04
    Push(c, c.ecx);  // 001C09FF push ecx
    ua = c.eax; ub = 0x32u;
    c.eax = c.esp;  // 001C0A03 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001C0A05 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001C0A09 mov [eax], esi
    if (int32_t(ua) < int32_t(ub)) {  // 001C0A0B jnl 0x001C0A1A
        CallAt(c, 0x00191D10, 0x001C0A12);  // 001C0A0D call 0x00191D10
        W32(c.eax, 0x61u);  // 001C0A12 mov dword ptr [eax], 0x61
        goto loc_001C0A25;  // 001C0A18 jmp 0x001C0A25
    }
    CallAt(c, 0x00191D10, 0x001C0A1F);  // 001C0A1A call 0x00191D10
    W32(c.eax, 0x63u);  // 001C0A1F mov dword ptr [eax], 0x63
loc_001C0A25:
    c.esp = c.esp + 0x4u;  // 001C0A25 add esp, 0x04
loc_001C0A28:
    Push(c, c.ecx);  // 001C0A28 push ecx
    c.eax = c.esp;  // 001C0A29 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001C0A2B mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001C0A2F mov [eax], esi
    CallAt(c, 0x00191D10, 0x001C0A36);  // 001C0A31 call 0x00191D10
    c.eax = R32(c.eax);  // 001C0A36 mov eax, [eax]
    c.esp = c.esp + 0x4u;  // 001C0A38 add esp, 0x04
    ua = c.eax; ub = 0x61u;
    c.eax = c.eax - 0x61u;  // 001C0A3B sub eax, 0x61
    Push(c, c.ecx);  // 001C0A3E push ecx
    W32(c.esp + 0x24u, c.esp);  // 001C0A3F mov [esp+0x24], esp
    if (ua == ub) goto loc_001C06B0;  // 001C0A43 jz 0x001C06B0
    ua = c.eax; ub = 0x2u;
    c.eax = c.eax - 0x2u;  // 001C0A49 sub eax, 0x02
    c.eax = c.esp;  // 001C0A4C mov eax, esp
    W32(c.eax, c.esi);  // 001C0A4E mov [eax], esi
    if (ua == ub) goto loc_001C0AAB;  // 001C0A50 jz 0x001C0AAB
loc_001C0A52:
    CallAt(c, 0x00191D10, 0x001C0A57);  // 001C0A52 call 0x00191D10
    W32(c.eax, 0x63u);  // 001C0A57 mov dword ptr [eax], 0x63
    c.eax = c.esp;  // 001C0A5D mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001C0A5F mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001C0A63 mov [eax], esi
    CallAt(c, 0x00190270, 0x001C0A6A);  // 001C0A65 call 0x00190270
    W32(c.eax, 0x3124FE8Fu);  // 001C0A6A mov dword ptr [eax], 0x3124FE8F
    c.eax = R32(0x922EA8u);  // 001C0A70 mov eax, [0x00922EA8]
    c.esp = c.esp + 0x4u;  // 001C0A75 add esp, 0x04
    Push(c, c.eax);  // 001C0A78 push eax
    Push(c, c.ecx);  // 001C0A79 push ecx
    c.eax = c.esp;  // 001C0A7A mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001C0A7C mov [esp+0x28], esp
    Push(c, c.ecx);  // 001C0A80 push ecx
    W32(c.eax, 0x1u);  // 001C0A81 mov dword ptr [eax], 0x01
    c.eax = c.esp;  // 001C0A87 mov eax, esp
    W32(c.eax, 0x0u);  // 001C0A89 mov dword ptr [eax], 0x00
    W32(c.esp + 0x2Cu, c.esp);  // 001C0A8F mov [esp+0x2C], esp
    c.eax = 0x385D90u;  // 001C0A93 mov eax, 0x385D90
    c.ecx = 0xC1165808u;  // 001C0A98 mov ecx, 0xC1165808
    Push(c, c.eax);  // 001C0A9D push eax
    Push(c, c.ecx);  // 001C0A9E push ecx
    c.ecx = R32(0x8CE508u);  // 001C0A9F mov ecx, [0x008CE508]
    Push(c, c.ecx);  // 001C0AA5 push ecx
    goto loc_001C0BE6;  // 001C0AA6 jmp 0x001C0BE6
loc_001C0AAB:
    CallAt(c, 0x00190270, 0x001C0AB0);  // 001C0AAB call 0x00190270
    W32(c.eax, 0x3124FE8Fu);  // 001C0AB0 mov dword ptr [eax], 0x3124FE8F
    c.edx = R32(0x922EA8u);  // 001C0AB6 mov edx, [0x00922EA8]
    c.esp = c.esp + 0x4u;  // 001C0ABC add esp, 0x04
    Push(c, c.edx);  // 001C0ABF push edx
    Push(c, c.ecx);  // 001C0AC0 push ecx
    c.eax = c.esp;  // 001C0AC1 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001C0AC3 mov [esp+0x28], esp
    W32(c.eax, 0x1u);  // 001C0AC7 mov dword ptr [eax], 0x01
    Push(c, c.ecx);  // 001C0ACD push ecx
    c.eax = c.esp;  // 001C0ACE mov eax, esp
    W32(c.eax, 0x0u);  // 001C0AD0 mov dword ptr [eax], 0x00
    c.eax = 0x385D90u;  // 001C0AD6 mov eax, 0x385D90
    W32(c.esp + 0x2Cu, c.esp);  // 001C0ADB mov [esp+0x2C], esp
    Push(c, c.eax);  // 001C0ADF push eax
    c.eax = R32(0x8CE508u);  // 001C0AE0 mov eax, [0x008CE508]
    goto loc_001C0BDF;  // 001C0AE5 jmp 0x001C0BDF
loc_001C0AEA:
    Push(c, c.ecx);  // 001C0AEA push ecx
    c.eax = c.esp;  // 001C0AEB mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001C0AED mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001C0AF1 mov [eax], esi
    c.eax = c.esp + 0x24u;  // 001C0AF3 lea eax, [esp+0x24]
    Push(c, c.eax);  // 001C0AF7 push eax
    CallAt(c, 0x00184310, 0x001C0AFD);  // 001C0AF8 call 0x00184310
    c.edi = R32(c.eax);  // 001C0AFD mov edi, [eax]
    c.esp = c.esp + 0x8u;  // 001C0AFF add esp, 0x08
    Push(c, 0x83ADFCu);  // 001C0B02 push 0x83ADFC
    c.ecx = c.esp + 0x24u;  // 001C0B07 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x001C0B10);  // 001C0B0B call 0x0011EB50
    Push(c, 0x0u);  // 001C0B10 push 0x00
    Push(c, c.edi);  // 001C0B12 push edi
    c.ecx = c.esp + 0x28u;  // 001C0B13 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 001C0B17 push ecx
    Push(c, c.esi);  // 001C0B18 push esi
    W32(c.esp + 0x28u, 0x3u);  // 001C0B19 mov dword ptr [esp+0x28], 0x03
    CallAt(c, R32(0x922740u), 0x001C0B27);  // 001C0B21 call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001C0B27 add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 001C0B2A lea ecx, [esp+0x20]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 001C0B2E mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001C0B3B);  // 001C0B36 call 0x0011D640
    Push(c, c.esi);  // 001C0B3B push esi
    CallAt(c, 0x0011DB20, 0x001C0B41);  // 001C0B3C call 0x0011DB20
    c.edi = c.eax;  // 001C0B41 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001C0B43 add esp, 0x04
    if (c.edi == 0) {  // 001C0B48 jnz 0x001C0B4F
        c.edi = 0x922E94u;  // 001C0B4A mov edi, 0x922E94
    }
    Push(c, 0xBFC60F36u);  // 001C0B4F push 0xBFC60F36
    c.ecx = c.edi;  // 001C0B54 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001C0B5B);  // 001C0B56 call 0x0011DB70
    if (c.eax == 0) {  // 001C0B5D jnz 0x001C0B71
        c.eax = R32(0x922EB4u);  // 001C0B5F mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001C0B64 push eax
        Push(c, 0xBFC60F36u);  // 001C0B65 push 0xBFC60F36
        c.ecx = c.edi;  // 001C0B6A mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001C0B71);  // 001C0B6C call 0x0011EA10
    }
    Push(c, c.esi);  // 001C0B71 push esi
    W32(c.eax, 0x61u);  // 001C0B72 mov dword ptr [eax], 0x61
    CallAt(c, 0x0011DB20, 0x001C0B7D);  // 001C0B78 call 0x0011DB20
    c.edi = c.eax;  // 001C0B7D mov edi, eax
    c.esp = c.esp + 0x4u;  // 001C0B7F add esp, 0x04
    if (c.edi == 0) {  // 001C0B84 jnz 0x001C0B8B
        c.edi = 0x922E94u;  // 001C0B86 mov edi, 0x922E94
    }
    Push(c, 0x175567A8u);  // 001C0B8B push 0x175567A8
    c.ecx = c.edi;  // 001C0B90 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001C0B97);  // 001C0B92 call 0x0011DB70
    if (c.eax == 0) {  // 001C0B99 jnz 0x001C0BAD
        c.eax = R32(0x922EB4u);  // 001C0B9B mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001C0BA0 push eax
        Push(c, 0x175567A8u);  // 001C0BA1 push 0x175567A8
        c.ecx = c.edi;  // 001C0BA6 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001C0BAD);  // 001C0BA8 call 0x0011EA10
    }
    W32(c.eax, 0x3124FE8Fu);  // 001C0BAD mov dword ptr [eax], 0x3124FE8F
    c.edx = R32(0x922EA8u);  // 001C0BB3 mov edx, [0x00922EA8]
    Push(c, c.edx);  // 001C0BB9 push edx
    Push(c, c.ecx);  // 001C0BBA push ecx
    c.eax = c.esp;  // 001C0BBB mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001C0BBD mov [esp+0x28], esp
    W32(c.eax, 0x1u);  // 001C0BC1 mov dword ptr [eax], 0x01
    Push(c, c.ecx);  // 001C0BC7 push ecx
    c.eax = c.esp;  // 001C0BC8 mov eax, esp
    W32(c.eax, 0x0u);  // 001C0BCA mov dword ptr [eax], 0x00
    c.eax = 0x385D90u;  // 001C0BD0 mov eax, 0x385D90
    W32(c.esp + 0x2Cu, c.esp);  // 001C0BD5 mov [esp+0x2C], esp
    Push(c, c.eax);  // 001C0BD9 push eax
    c.eax = R32(0x8CECE8u);  // 001C0BDA mov eax, [0x008CECE8]
loc_001C0BDF:
    c.ecx = 0xC1165808u;  // 001C0BDF mov ecx, 0xC1165808
    Push(c, c.ecx);  // 001C0BE4 push ecx
    Push(c, c.eax);  // 001C0BE5 push eax
loc_001C0BE6:
    Push(c, c.ecx);  // 001C0BE6 push ecx
    c.eax = c.esp;  // 001C0BE7 mov eax, esp
    W32(c.eax, c.esi);  // 001C0BE9 mov [eax], esi
    W32(c.esp + 0x3Cu, c.esp);  // 001C0BEB mov [esp+0x3C], esp
    CallAt(c, 0x001BA730, 0x001C0BF4);  // 001C0BEF call 0x001BA730
    c.esp = c.esp + 0x1Cu;  // 001C0BF4 add esp, 0x1C
loc_001C0BF7:
    c.ecx = R32(c.esp + 0x10u);  // 001C0BF7 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 001C0BFB pop edi
    W32(c.fs_base, c.ecx);  // 001C0BFC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 001C0C03 pop esi
    c.esp = c.esp + 0x14u;  // 001C0C04 add esp, 0x14
    return Ret(c);  // 001C0C07 ret
}

// BroScr_CornerCrouchRun2AlertLeft (001D2A80): the arrival at a left corner in a crouch, first set of anims: the stop anim, the fields and pose set, a reload, then the anims for hiding, looking or staying alert, by chance, combat and suppression
void BroScr_CornerCrouchRun2AlertLeft(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001D2A80 push 0xFFFFFFFF
    Push(c, 0x3718C1u);  // 001D2A82 push 0x3718C1
    c.eax = R32(c.fs_base);  // 001D2A87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001D2A8D push eax
    W32(c.fs_base, c.esp);  // 001D2A8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 001D2A95 sub esp, 0x08
    Push(c, c.ebx);  // 001D2A98 push ebx
    Push(c, c.esi);  // 001D2A99 push esi
    Push(c, c.edi);  // 001D2A9A push edi
    Push(c, 0x83ADFCu);  // 001D2A9B push 0x83ADFC
    c.ecx = c.esp + 0x10u;  // 001D2AA0 lea ecx, [esp+0x10]
    SetLow8(c.ebx, 0u);  // 001D2AA4 xor bl, bl
    CallAt(c, 0x0011EB50, 0x001D2AAB);  // 001D2AA6 call 0x0011EB50
    c.eax = R32(c.esp + 0x28u);  // 001D2AAB mov eax, [esp+0x28]
    c.esi = R32(c.esp + 0x24u);  // 001D2AAF mov esi, [esp+0x24]
    W32(c.esp + 0x28u, c.eax);  // 001D2AB3 mov [esp+0x28], eax
    x87_push(c, double(F(c.esp + 0x28u)));  // 001D2AB7 fld [esp+0x28]
    { uint32_t ea = (uint32_t)(0x83EB60u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001D2ABB fadd [0x0083EB60]
    Push(c, 0x0u);  // 001D2AC1 push 0x00
    c.edx = c.esp + 0x10u;  // 001D2AC3 lea edx, [esp+0x10]
    W32(c.esp + 0x20u, 0x0u);  // 001D2AC7 mov dword ptr [esp+0x20], 0x00
    FstpF(c, c.esp + 0x2Cu);  // 001D2ACF fstp [esp+0x2C]
    c.ecx = R32(c.esp + 0x2Cu);  // 001D2AD3 mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 001D2AD7 push ecx
    Push(c, c.edx);  // 001D2AD8 push edx
    Push(c, c.esi);  // 001D2AD9 push esi
    CallAt(c, R32(0x922740u), 0x001D2AE0);  // 001D2ADA call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001D2AE0 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 001D2AE3 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 001D2AE7 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001D2AF4);  // 001D2AEF call 0x0011D640
    Push(c, c.esi);  // 001D2AF4 push esi
    CallAt(c, 0x0011DB20, 0x001D2AFA);  // 001D2AF5 call 0x0011DB20
    c.edi = c.eax;  // 001D2AFA mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D2AFC add esp, 0x04
    if (c.edi == 0) {  // 001D2B01 jnz 0x001D2B08
        c.edi = 0x922E94u;  // 001D2B03 mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001D2B08 push 0xCCEE5C1
    c.ecx = c.edi;  // 001D2B0D mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D2B14);  // 001D2B0F call 0x0011DB70
    if (c.eax == 0) {  // 001D2B16 jnz 0x001D2B2A
        c.eax = R32(0x922EB4u);  // 001D2B18 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D2B1D push eax
        Push(c, 0xCCEE5C1u);  // 001D2B1E push 0xCCEE5C1
        c.ecx = c.edi;  // 001D2B23 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D2B2A);  // 001D2B25 call 0x0011EA10
    }
    if (R32(c.eax) != 0x385D90u) {  // 001D2B30 jz 0x001D2BE8
        Push(c, c.ecx);  // 001D2B36 push ecx
        c.eax = c.esp;  // 001D2B37 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 001D2B39 mov [esp+0x2C], esp
        W32(c.eax, c.esi);  // 001D2B3D mov [eax], esi
        CallAt(c, 0x00196C70, 0x001D2B44);  // 001D2B3F call 0x00196C70
        c.eax = R32(c.eax);  // 001D2B44 mov eax, [eax]
        c.edx = R32(0x8CD7DCu);  // 001D2B46 mov edx, [0x008CD7DC]
        Push(c, 0x1u);  // 001D2B4C push 0x01
        c.ecx = c.eax;  // 001D2B4E mov ecx, eax
        Push(c, c.ecx);  // 001D2B50 push ecx
        Push(c, 0x3E800000u);  // 001D2B51 push 0x3E800000
        Push(c, 0x3F800000u);  // 001D2B56 push 0x3F800000
        Push(c, c.edx);  // 001D2B5B push edx
        W32(c.esp + 0x40u, c.eax);  // 001D2B5C mov [esp+0x40], eax
        c.eax = R32(0x8CDC74u);  // 001D2B60 mov eax, [0x008CDC74]
        Push(c, c.eax);  // 001D2B65 push eax
        Push(c, 0x9A7145F5u);  // 001D2B66 push 0x9A7145F5
        Push(c, c.esi);  // 001D2B6B push esi
        CallAt(c, R32(0x9225E4u), 0x001D2B72);  // 001D2B6C call [0x009225E4]
        c.esp = c.esp + 0x20u;  // 001D2B72 add esp, 0x20
        c.ecx = c.esp;  // 001D2B75 mov ecx, esp
        W32(c.esp + 0x2Cu, c.esp);  // 001D2B77 mov [esp+0x2C], esp
        Push(c, 0x922E90u);  // 001D2B7B push 0x922E90
        CallAt(c, 0x0011D5E0, 0x001D2B85);  // 001D2B80 call 0x0011D5E0
        Push(c, 0x0u);  // 001D2B85 push 0x00
        c.eax = 0x9A7145F5u;  // 001D2B87 mov eax, 0x9A7145F5
        Push(c, c.eax);  // 001D2B8C push eax
        Push(c, c.ecx);  // 001D2B8D push ecx
        c.eax = c.esp;  // 001D2B8E mov eax, esp
        c.ecx = c.esp + 0x38u;  // 001D2B90 lea ecx, [esp+0x38]
        W32(c.esp + 0x1Cu, c.esp);  // 001D2B94 mov [esp+0x1C], esp
        Push(c, c.ecx);  // 001D2B98 push ecx
        W32(c.eax, c.esi);  // 001D2B99 mov [eax], esi
        CallAt(c, 0x001ADA20, 0x001D2BA0);  // 001D2B9B call 0x001ADA20
        c.esp = c.esp + 0x14u;  // 001D2BA0 add esp, 0x14
        c.ecx = c.esp + 0x28u;  // 001D2BA3 lea ecx, [esp+0x28]
        CallAt(c, 0x0011D640, 0x001D2BAC);  // 001D2BA7 call 0x0011D640
        Push(c, c.ecx);  // 001D2BAC push ecx
        W32(c.esp + 0x2Cu, c.esp);  // 001D2BAD mov [esp+0x2C], esp
        c.eax = c.esp;  // 001D2BB1 mov eax, esp
        c.edx = c.esp + 0x2Cu;  // 001D2BB3 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 001D2BB7 push edx
        W32(c.eax, c.esi);  // 001D2BB8 mov [eax], esi
        CallAt(c, 0x001A1510, 0x001D2BBF);  // 001D2BBA call 0x001A1510
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001D2BBF mov cl, byte ptr [eax]
        c.esp = c.esp + 0x8u;  // 001D2BC1 add esp, 0x08
        if ((c.ecx & 0xFF) == 0) {  // 001D2BC6 jnz 0x001D2BE6
            Push(c, c.ecx);  // 001D2BC8 push ecx
            c.eax = c.esp;  // 001D2BC9 mov eax, esp
            W32(c.esp + 0x2Cu, c.esp);  // 001D2BCB mov [esp+0x2C], esp
            Push(c, c.ecx);  // 001D2BCF push ecx
            W32(c.eax, 0x0u);  // 001D2BD0 mov dword ptr [eax], 0x00
            c.eax = c.esp;  // 001D2BD6 mov eax, esp
            W32(c.esp + 0x30u, c.esp);  // 001D2BD8 mov [esp+0x30], esp
            W32(c.eax, c.esi);  // 001D2BDC mov [eax], esi
            CallAt(c, 0x001A0DC0, 0x001D2BE3);  // 001D2BDE call 0x001A0DC0
            c.esp = c.esp + 0x8u;  // 001D2BE3 add esp, 0x08
        }
        SetLow8(c.ebx, 0x1u);  // 001D2BE6 mov bl, 0x01
    }
    Push(c, c.esi);  // 001D2BE8 push esi
    CallAt(c, 0x0011DB20, 0x001D2BEE);  // 001D2BE9 call 0x0011DB20
    c.edi = c.eax;  // 001D2BEE mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D2BF0 add esp, 0x04
    if (c.edi == 0) {  // 001D2BF5 jnz 0x001D2BFC
        c.edi = 0x922E94u;  // 001D2BF7 mov edi, 0x922E94
    }
    Push(c, 0xBFC60F36u);  // 001D2BFC push 0xBFC60F36
    c.ecx = c.edi;  // 001D2C01 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D2C08);  // 001D2C03 call 0x0011DB70
    if (c.eax == 0) {  // 001D2C0A jnz 0x001D2C1E
        c.eax = R32(0x922EB4u);  // 001D2C0C mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D2C11 push eax
        Push(c, 0xBFC60F36u);  // 001D2C12 push 0xBFC60F36
        c.ecx = c.edi;  // 001D2C17 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D2C1E);  // 001D2C19 call 0x0011EA10
    }
    Push(c, c.esi);  // 001D2C1E push esi
    W32(c.eax, 0x61u);  // 001D2C1F mov dword ptr [eax], 0x61
    CallAt(c, 0x0011DB20, 0x001D2C2A);  // 001D2C25 call 0x0011DB20
    c.edi = c.eax;  // 001D2C2A mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D2C2C add esp, 0x04
    if (c.edi == 0) {  // 001D2C31 jnz 0x001D2C38
        c.edi = 0x922E94u;  // 001D2C33 mov edi, 0x922E94
    }
    Push(c, 0x175567A8u);  // 001D2C38 push 0x175567A8
    c.ecx = c.edi;  // 001D2C3D mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D2C44);  // 001D2C3F call 0x0011DB70
    if (c.eax == 0) {  // 001D2C46 jnz 0x001D2C5A
        c.eax = R32(0x922EB4u);  // 001D2C48 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D2C4D push eax
        Push(c, 0x175567A8u);  // 001D2C4E push 0x175567A8
        c.ecx = c.edi;  // 001D2C53 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D2C5A);  // 001D2C55 call 0x0011EA10
    }
    Push(c, c.esi);  // 001D2C5A push esi
    W32(c.eax, 0x38948440u);  // 001D2C5B mov dword ptr [eax], 0x38948440
    CallAt(c, 0x0011DB20, 0x001D2C66);  // 001D2C61 call 0x0011DB20
    c.edi = c.eax;  // 001D2C66 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D2C68 add esp, 0x04
    if (c.edi == 0) {  // 001D2C6D jnz 0x001D2C74
        c.edi = 0x922E94u;  // 001D2C6F mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001D2C74 push 0xCCEE5C1
    c.ecx = c.edi;  // 001D2C79 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D2C80);  // 001D2C7B call 0x0011DB70
    if (c.eax == 0) {  // 001D2C82 jnz 0x001D2C96
        c.eax = R32(0x922EB4u);  // 001D2C84 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D2C89 push eax
        Push(c, 0xCCEE5C1u);  // 001D2C8A push 0xCCEE5C1
        c.ecx = c.edi;  // 001D2C8F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D2C96);  // 001D2C91 call 0x0011EA10
    }
    Push(c, 0x3F000000u);  // 001D2C96 push 0x3F000000
    Push(c, c.esi);  // 001D2C9B push esi
    W32(c.eax, 0x385D90u);  // 001D2C9C mov dword ptr [eax], 0x385D90
    CallAt(c, R32(0x9226B4u), 0x001D2CA8);  // 001D2CA2 call [0x009226B4]
    Push(c, 0xC1165808u);  // 001D2CA8 push 0xC1165808
    Push(c, c.esi);  // 001D2CAD push esi
    CallAt(c, R32(0x922DC4u), 0x001D2CB4);  // 001D2CAE call [0x00922DC4]
    c.eax = R32(0x8CF264u);  // 001D2CB4 mov eax, [0x008CF264]
    LoadSS(c, 0, R32(0x83EB24u));  // 001D2CB9 movss xmm0, dword ptr [0x0083EB24]
    c.esp = c.esp + 0x10u;  // 001D2CC1 add esp, 0x10
    Push(c, c.eax);  // 001D2CC4 push eax
    Push(c, c.ecx);  // 001D2CC5 push ecx
    c.eax = c.esp;  // 001D2CC6 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001D2CC8 mov [esp+0x30], esp
    Push(c, c.ecx);  // 001D2CCC push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001D2CCD movss [eax], xmm0
    c.eax = c.esp;  // 001D2CD1 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001D2CD3 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 001D2CD7 mov [eax], esi
    CallAt(c, 0x001C99F0, 0x001D2CDE);  // 001D2CD9 call 0x001C99F0
    Push(c, c.esi);  // 001D2CDE push esi
    CallAt(c, 0x0011DB20, 0x001D2CE4);  // 001D2CDF call 0x0011DB20
    c.edi = c.eax;  // 001D2CE4 mov edi, eax
    c.esp = c.esp + 0x10u;  // 001D2CE6 add esp, 0x10
    if (c.edi == 0) {  // 001D2CEB jnz 0x001D2CF2
        c.edi = 0x922E94u;  // 001D2CED mov edi, 0x922E94
    }
    Push(c, 0x602384D4u);  // 001D2CF2 push 0x602384D4
    c.ecx = c.edi;  // 001D2CF7 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D2CFE);  // 001D2CF9 call 0x0011DB70
    if (c.eax == 0) {  // 001D2D00 jnz 0x001D2D1D
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 001D2D02 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x28u, uint8_t((c.ecx & 0xFF)));  // 001D2D08 mov byte ptr [esp+0x28], cl
        c.edx = R32(c.esp + 0x28u);  // 001D2D0C mov edx, [esp+0x28]
        Push(c, c.edx);  // 001D2D10 push edx
        Push(c, 0x602384D4u);  // 001D2D11 push 0x602384D4
        c.ecx = c.edi;  // 001D2D16 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D2D1D);  // 001D2D18 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_001D2DD3;  // 001D2D20 jz 0x001D2DD3
    Push(c, 0x64u);  // 001D2D26 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001D2D2E);  // 001D2D28 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001D2D2E add esp, 0x04
    Push(c, c.ecx);  // 001D2D31 push ecx
    ua = c.eax; ub = 0x5Au;
    c.eax = c.esp;  // 001D2D35 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001D2D37 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001D2D3B mov [eax], esi
    if (int32_t(ua) < int32_t(ub)) {  // 001D2D3D jnl 0x001D2D68
        CallAt(c, 0x00196C70, 0x001D2D44);  // 001D2D3F call 0x00196C70
        c.eax = R32(c.eax);  // 001D2D44 mov eax, [eax]
        c.edx = R32(0x8CD7DCu);  // 001D2D46 mov edx, [0x008CD7DC]
        Push(c, 0x1u);  // 001D2D4C push 0x01
        c.ecx = c.eax;  // 001D2D4E mov ecx, eax
        Push(c, c.ecx);  // 001D2D50 push ecx
        Push(c, 0x3DCCCCCDu);  // 001D2D51 push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001D2D56 push 0x3F800000
        W32(c.esp + 0x38u, c.eax);  // 001D2D5B mov [esp+0x38], eax
        c.eax = R32(0x8CD9A4u);  // 001D2D5F mov eax, [0x008CD9A4]
        Push(c, c.edx);  // 001D2D64 push edx
        Push(c, c.eax);  // 001D2D65 push eax
        goto loc_001D2D8F;  // 001D2D66 jmp 0x001D2D8F
    }
    CallAt(c, 0x00196C70, 0x001D2D6D);  // 001D2D68 call 0x00196C70
    c.ecx = R32(c.eax);  // 001D2D6D mov ecx, [eax]
    c.eax = R32(0x8CD7DCu);  // 001D2D6F mov eax, [0x008CD7DC]
    Push(c, 0x1u);  // 001D2D74 push 0x01
    c.edx = c.ecx;  // 001D2D76 mov edx, ecx
    Push(c, c.edx);  // 001D2D78 push edx
    Push(c, 0x3DCCCCCDu);  // 001D2D79 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D2D7E push 0x3F800000
    W32(c.esp + 0x38u, c.ecx);  // 001D2D83 mov [esp+0x38], ecx
    c.ecx = R32(0x8CD944u);  // 001D2D87 mov ecx, [0x008CD944]
    Push(c, c.eax);  // 001D2D8D push eax
    Push(c, c.ecx);  // 001D2D8E push ecx
loc_001D2D8F:
    Push(c, 0x9A7145F5u);  // 001D2D8F push 0x9A7145F5
    Push(c, c.esi);  // 001D2D94 push esi
    CallAt(c, R32(0x9225E4u), 0x001D2D9B);  // 001D2D95 call [0x009225E4]
    c.esp = c.esp + 0x24u;  // 001D2D9B add esp, 0x24
    Push(c, c.ecx);  // 001D2D9E push ecx
    c.ecx = c.esp;  // 001D2D9F mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001D2DA1 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 001D2DA5 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D2DAF);  // 001D2DAA call 0x0011D5E0
    Push(c, 0x0u);  // 001D2DAF push 0x00
    c.eax = 0x9A7145F5u;  // 001D2DB1 mov eax, 0x9A7145F5
    Push(c, c.eax);  // 001D2DB6 push eax
    Push(c, c.ecx);  // 001D2DB7 push ecx
    c.eax = c.esp;  // 001D2DB8 mov eax, esp
    c.edx = c.esp + 0x34u;  // 001D2DBA lea edx, [esp+0x34]
    W32(c.esp + 0x38u, c.esp);  // 001D2DBE mov [esp+0x38], esp
    Push(c, c.edx);  // 001D2DC2 push edx
    W32(c.eax, c.esi);  // 001D2DC3 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D2DCA);  // 001D2DC5 call 0x001ADA20
    c.ecx = c.esp + 0x38u;  // 001D2DCA lea ecx, [esp+0x38]
    goto loc_001D31E8;  // 001D2DCE jmp 0x001D31E8
loc_001D2DD3:
    Push(c, c.ecx);  // 001D2DD3 push ecx
    c.eax = c.esp;  // 001D2DD4 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D2DD6 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D2DDA mov [eax], esi
    c.eax = c.esp + 0x2Cu;  // 001D2DDC lea eax, [esp+0x2C]
    Push(c, c.eax);  // 001D2DE0 push eax
    CallAt(c, 0x001A1510, 0x001D2DE6);  // 001D2DE1 call 0x001A1510
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001D2DE6 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001D2DE8 add esp, 0x08
    ua = (c.ecx & 0xFF);
    Push(c, c.ecx);  // 001D2DED push ecx
    c.eax = c.esp;  // 001D2DEE mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D2DF0 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D2DF4 mov [eax], esi
    if (ua == 0) goto loc_001D304D;  // 001D2DF6 jz 0x001D304D
    CallAt(c, 0x00190070, 0x001D2E01);  // 001D2DFC call 0x00190070
    c.ecx = R32(c.eax);  // 001D2E01 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001D2E03 add esp, 0x04
    if (c.ecx != 0xC028584Cu) goto loc_001D2E95;  // 001D2E0C jnz 0x001D2E95
    if ((c.ebx & 0xFF) != 0) goto loc_001D2E95;  // 001D2E14 jnz 0x001D2E95
    Push(c, c.ecx);  // 001D2E16 push ecx
    c.eax = c.esp;  // 001D2E17 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D2E19 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D2E1D mov [eax], esi
    CallAt(c, 0x00196C70, 0x001D2E24);  // 001D2E1F call 0x00196C70
    c.ecx = R32(c.eax);  // 001D2E24 mov ecx, [eax]
    c.eax = R32(0x8CD7DCu);  // 001D2E26 mov eax, [0x008CD7DC]
    c.edx = c.ecx;  // 001D2E2B mov edx, ecx
    Push(c, c.edx);  // 001D2E2D push edx
    Push(c, 0x3DCCCCCDu);  // 001D2E2E push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D2E33 push 0x3F800000
    Push(c, c.eax);  // 001D2E38 push eax
    W32(c.esp + 0x3Cu, c.ecx);  // 001D2E39 mov [esp+0x3C], ecx
    c.ecx = R32(0x8CD974u);  // 001D2E3D mov ecx, [0x008CD974]
    Push(c, c.ecx);  // 001D2E43 push ecx
    c.edx = c.esp + 0x24u;  // 001D2E44 lea edx, [esp+0x24]
    Push(c, c.edx);  // 001D2E48 push edx
    c.eax = c.esp + 0x40u;  // 001D2E49 lea eax, [esp+0x40]
    Push(c, c.eax);  // 001D2E4D push eax
    W32(c.esp + 0x2Cu, 0x9B0142C5u);  // 001D2E4E mov dword ptr [esp+0x2C], 0x9B0142C5
    CallAt(c, 0x0011A460, 0x001D2E5B);  // 001D2E56 call 0x0011A460
    c.esp = c.esp + 0x1Cu;  // 001D2E5B add esp, 0x1C
    c.ecx = c.esp;  // 001D2E5E mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001D2E60 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 001D2E64 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D2E6E);  // 001D2E69 call 0x0011D5E0
    Push(c, 0x0u);  // 001D2E6E push 0x00
    c.eax = 0x9B0142C5u;  // 001D2E70 mov eax, 0x9B0142C5
    Push(c, c.eax);  // 001D2E75 push eax
    Push(c, c.ecx);  // 001D2E76 push ecx
    c.eax = c.esp;  // 001D2E77 mov eax, esp
    c.ecx = c.esp + 0x34u;  // 001D2E79 lea ecx, [esp+0x34]
    W32(c.esp + 0x38u, c.esp);  // 001D2E7D mov [esp+0x38], esp
    Push(c, c.ecx);  // 001D2E81 push ecx
    W32(c.eax, c.esi);  // 001D2E82 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D2E89);  // 001D2E84 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001D2E89 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 001D2E8C lea ecx, [esp+0x24]
    CallAt(c, 0x0011D640, 0x001D2E95);  // 001D2E90 call 0x0011D640
loc_001D2E95:
    Push(c, c.ecx);  // 001D2E95 push ecx
    c.eax = c.esp;  // 001D2E96 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001D2E98 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001D2E9C mov [eax], esi
    CallAt(c, 0x00190070, 0x001D2EA3);  // 001D2E9E call 0x00190070
    W32(c.eax, 0x6279A34u);  // 001D2EA3 mov dword ptr [eax], 0x6279A34
    c.eax = c.esp;  // 001D2EA9 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001D2EAB mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001D2EAF mov [eax], esi
    CallAt(c, 0x00196C70, 0x001D2EB6);  // 001D2EB1 call 0x00196C70
    c.edx = R32(c.eax);  // 001D2EB6 mov edx, [eax]
    c.ecx = R32(0x8CD7DCu);  // 001D2EB8 mov ecx, [0x008CD7DC]
    Push(c, 0x0u);  // 001D2EBE push 0x00
    c.eax = c.edx;  // 001D2EC0 mov eax, edx
    Push(c, c.eax);  // 001D2EC2 push eax
    Push(c, 0x3DCCCCCDu);  // 001D2EC3 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D2EC8 push 0x3F800000
    Push(c, c.ecx);  // 001D2ECD push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 001D2ECE mov [esp+0x3C], edx
    c.edx = R32(0x8CE394u);  // 001D2ED2 mov edx, [0x008CE394]
    Push(c, c.edx);  // 001D2ED8 push edx
    Push(c, 0x9A7145F5u);  // 001D2ED9 push 0x9A7145F5
    Push(c, c.esi);  // 001D2EDE push esi
    CallAt(c, R32(0x9225E4u), 0x001D2EE5);  // 001D2EDF call [0x009225E4]
    Push(c, 0x40400000u);  // 001D2EE5 push 0x40400000
    CallAt(c, R32(0x922230u), 0x001D2EF0);  // 001D2EEA call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001D2EF0 fadd [0x0083EBA8]
    FstpF(c, c.esp + 0x4Cu);  // 001D2EF6 fstp [esp+0x4C]
    c.eax = R32(c.esp + 0x4Cu);  // 001D2EFA mov eax, [esp+0x4C]
    Push(c, c.eax);  // 001D2EFE push eax
    CallAt(c, 0x0011E4F0, 0x001D2F04);  // 001D2EFF call 0x0011E4F0
    c.esp = c.esp + 0x28u;  // 001D2F04 add esp, 0x28
    c.eax = c.esp;  // 001D2F07 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D2F09 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D2F0D mov [eax], esi
    CallAt(c, 0x00196C70, 0x001D2F14);  // 001D2F0F call 0x00196C70
    c.ecx = R32(c.eax);  // 001D2F14 mov ecx, [eax]
    c.eax = R32(0x8CD7DCu);  // 001D2F16 mov eax, [0x008CD7DC]
    Push(c, 0x1u);  // 001D2F1B push 0x01
    c.edx = c.ecx;  // 001D2F1D mov edx, ecx
    Push(c, c.edx);  // 001D2F1F push edx
    Push(c, 0x3DCCCCCDu);  // 001D2F20 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D2F25 push 0x3F800000
    Push(c, c.eax);  // 001D2F2A push eax
    W32(c.esp + 0x40u, c.ecx);  // 001D2F2B mov [esp+0x40], ecx
    c.ecx = R32(0x8CDB84u);  // 001D2F2F mov ecx, [0x008CDB84]
    Push(c, c.ecx);  // 001D2F35 push ecx
    Push(c, 0x9A7145F5u);  // 001D2F36 push 0x9A7145F5
    Push(c, c.esi);  // 001D2F3B push esi
    CallAt(c, R32(0x9225E4u), 0x001D2F42);  // 001D2F3C call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 001D2F42 add esp, 0x20
    c.ecx = c.esp;  // 001D2F45 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D2F47 mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 001D2F4B push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D2F55);  // 001D2F50 call 0x0011D5E0
    Push(c, 0x0u);  // 001D2F55 push 0x00
    c.eax = 0x9A7145F5u;  // 001D2F57 mov eax, 0x9A7145F5
    Push(c, c.eax);  // 001D2F5C push eax
    Push(c, c.ecx);  // 001D2F5D push ecx
    c.eax = c.esp;  // 001D2F5E mov eax, esp
    c.edx = c.esp + 0x38u;  // 001D2F60 lea edx, [esp+0x38]
    W32(c.esp + 0x1Cu, c.esp);  // 001D2F64 mov [esp+0x1C], esp
    Push(c, c.edx);  // 001D2F68 push edx
    W32(c.eax, c.esi);  // 001D2F69 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D2F70);  // 001D2F6B call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001D2F70 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 001D2F73 lea ecx, [esp+0x28]
    CallAt(c, 0x0011D640, 0x001D2F7C);  // 001D2F77 call 0x0011D640
    Push(c, c.ecx);  // 001D2F7C push ecx
    c.eax = c.esp;  // 001D2F7D mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D2F7F mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D2F83 mov [eax], esi
    CallAt(c, 0x00196C70, 0x001D2F8A);  // 001D2F85 call 0x00196C70
    c.eax = R32(c.eax);  // 001D2F8A mov eax, [eax]
    Push(c, 0x1u);  // 001D2F8C push 0x01
    c.ecx = c.eax;  // 001D2F8E mov ecx, eax
    Push(c, c.ecx);  // 001D2F90 push ecx
    Push(c, 0x3DCCCCCDu);  // 001D2F91 push 0x3DCCCCCD
    W32(c.esp + 0x38u, c.eax);  // 001D2F96 mov [esp+0x38], eax
    Push(c, 0x3F800000u);  // 001D2F9A push 0x3F800000
    c.edx = R32(0x8CD7DCu);  // 001D2F9F mov edx, [0x008CD7DC]
    c.eax = R32(0x8CDB3Cu);  // 001D2FA5 mov eax, [0x008CDB3C]
    Push(c, c.edx);  // 001D2FAA push edx
    Push(c, c.eax);  // 001D2FAB push eax
    Push(c, 0x9A7145F5u);  // 001D2FAC push 0x9A7145F5
    Push(c, c.esi);  // 001D2FB1 push esi
    CallAt(c, R32(0x9225E4u), 0x001D2FB8);  // 001D2FB2 call [0x009225E4]
    Push(c, 0x3F800000u);  // 001D2FB8 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x001D2FC3);  // 001D2FBD call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001D2FC3 fadd [0x0083EBA8]
    FstpF(c, c.esp + 0x4Cu);  // 001D2FC9 fstp [esp+0x4C]
    c.ecx = R32(c.esp + 0x4Cu);  // 001D2FCD mov ecx, [esp+0x4C]
    Push(c, c.ecx);  // 001D2FD1 push ecx
    CallAt(c, 0x0011E4F0, 0x001D2FD7);  // 001D2FD2 call 0x0011E4F0
    c.esp = c.esp + 0x28u;  // 001D2FD7 add esp, 0x28
    c.eax = c.esp;  // 001D2FDA mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001D2FDC mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001D2FE0 mov [eax], esi
    CallAt(c, 0x00196C70, 0x001D2FE7);  // 001D2FE2 call 0x00196C70
    c.edx = R32(c.eax);  // 001D2FE7 mov edx, [eax]
    c.ecx = R32(0x8CD7DCu);  // 001D2FE9 mov ecx, [0x008CD7DC]
    Push(c, 0x1u);  // 001D2FEF push 0x01
    c.eax = c.edx;  // 001D2FF1 mov eax, edx
    Push(c, c.eax);  // 001D2FF3 push eax
    Push(c, 0x3DCCCCCDu);  // 001D2FF4 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D2FF9 push 0x3F800000
    Push(c, c.ecx);  // 001D2FFE push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 001D2FFF mov [esp+0x3C], edx
    c.edx = R32(0x8CDAF4u);  // 001D3003 mov edx, [0x008CDAF4]
    Push(c, c.edx);  // 001D3009 push edx
    Push(c, 0x9A7145F5u);  // 001D300A push 0x9A7145F5
    Push(c, c.esi);  // 001D300F push esi
    CallAt(c, R32(0x9225E4u), 0x001D3016);  // 001D3010 call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 001D3016 add esp, 0x20
    c.ecx = c.esp;  // 001D3019 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001D301B mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 001D301F push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D3029);  // 001D3024 call 0x0011D5E0
    Push(c, 0x0u);  // 001D3029 push 0x00
    c.eax = 0x9A7145F5u;  // 001D302B mov eax, 0x9A7145F5
    Push(c, c.eax);  // 001D3030 push eax
    Push(c, c.ecx);  // 001D3031 push ecx
    c.eax = c.esp;  // 001D3032 mov eax, esp
    W32(c.eax, c.esi);  // 001D3034 mov [eax], esi
    c.eax = c.esp + 0x34u;  // 001D3036 lea eax, [esp+0x34]
    W32(c.esp + 0x38u, c.esp);  // 001D303A mov [esp+0x38], esp
    Push(c, c.eax);  // 001D303E push eax
    CallAt(c, 0x001ADA20, 0x001D3044);  // 001D303F call 0x001ADA20
    c.ecx = c.esp + 0x38u;  // 001D3044 lea ecx, [esp+0x38]
    goto loc_001D31E8;  // 001D3048 jmp 0x001D31E8
loc_001D304D:
    CallAt(c, 0x00190070, 0x001D3052);  // 001D304D call 0x00190070
    c.ecx = R32(c.eax);  // 001D3052 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001D3054 add esp, 0x04
    if (c.ecx == 0xC028584Cu) {  // 001D305D jnz 0x001D3067
        if ((c.ebx & 0xFF) == 0) goto loc_001D30F4;  // 001D3061 jz 0x001D30F4
    }
    Push(c, c.ecx);  // 001D3067 push ecx
    c.eax = c.esp;  // 001D3068 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D306A mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D306E mov [eax], esi
    CallAt(c, 0x00196C70, 0x001D3075);  // 001D3070 call 0x00196C70
    c.ecx = R32(c.eax);  // 001D3075 mov ecx, [eax]
    c.eax = R32(0x8CD7DCu);  // 001D3077 mov eax, [0x008CD7DC]
    Push(c, 0x1u);  // 001D307C push 0x01
    c.edx = c.ecx;  // 001D307E mov edx, ecx
    Push(c, c.edx);  // 001D3080 push edx
    Push(c, 0x3DCCCCCDu);  // 001D3081 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D3086 push 0x3F800000
    Push(c, c.eax);  // 001D308B push eax
    W32(c.esp + 0x40u, c.ecx);  // 001D308C mov [esp+0x40], ecx
    c.ecx = R32(0x8CD95Cu);  // 001D3090 mov ecx, [0x008CD95C]
    Push(c, c.ecx);  // 001D3096 push ecx
    Push(c, 0x9B0142C5u);  // 001D3097 push 0x9B0142C5
    Push(c, c.esi);  // 001D309C push esi
    CallAt(c, R32(0x9225E4u), 0x001D30A3);  // 001D309D call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 001D30A3 add esp, 0x20
    c.ecx = c.esp;  // 001D30A6 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D30A8 mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 001D30AC push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D30B6);  // 001D30B1 call 0x0011D5E0
    Push(c, 0x0u);  // 001D30B6 push 0x00
    c.eax = 0x9B0142C5u;  // 001D30B8 mov eax, 0x9B0142C5
    Push(c, c.eax);  // 001D30BD push eax
    Push(c, c.ecx);  // 001D30BE push ecx
    c.eax = c.esp;  // 001D30BF mov eax, esp
    c.edx = c.esp + 0x38u;  // 001D30C1 lea edx, [esp+0x38]
    W32(c.esp + 0x1Cu, c.esp);  // 001D30C5 mov [esp+0x1C], esp
    Push(c, c.edx);  // 001D30C9 push edx
    W32(c.eax, c.esi);  // 001D30CA mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D30D1);  // 001D30CC call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001D30D1 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 001D30D4 lea ecx, [esp+0x28]
    CallAt(c, 0x0011D640, 0x001D30DD);  // 001D30D8 call 0x0011D640
    Push(c, c.ecx);  // 001D30DD push ecx
    c.eax = c.esp;  // 001D30DE mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D30E0 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D30E4 mov [eax], esi
    CallAt(c, 0x00190070, 0x001D30EB);  // 001D30E6 call 0x00190070
    c.esp = c.esp + 0x4u;  // 001D30EB add esp, 0x04
    W32(c.eax, 0xC028584Cu);  // 001D30EE mov dword ptr [eax], 0xC028584C
loc_001D30F4:
    Push(c, 0x64u);  // 001D30F4 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001D30FC);  // 001D30F6 call [0x0092222C]
    c.ecx = 0u;  // 001D30FC xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 001D30FE add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x3Cu)) ? 1u : 0u);  // 001D3104 setl cl
    if (c.ecx != 0) {  // 001D3109 jz 0x001D314C
        Push(c, c.ecx);  // 001D310B push ecx
        c.eax = c.esp;  // 001D310C mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 001D310E mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 001D3112 mov [eax], esi
        CallAt(c, 0x00196C70, 0x001D3119);  // 001D3114 call 0x00196C70
        c.eax = R32(c.eax);  // 001D3119 mov eax, [eax]
        c.edx = R32(0x8CD7DCu);  // 001D311B mov edx, [0x008CD7DC]
        Push(c, 0x1u);  // 001D3121 push 0x01
        c.ecx = c.eax;  // 001D3123 mov ecx, eax
        Push(c, c.ecx);  // 001D3125 push ecx
        Push(c, 0x3DCCCCCDu);  // 001D3126 push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001D312B push 0x3F800000
        Push(c, c.edx);  // 001D3130 push edx
        W32(c.esp + 0x3Cu, c.eax);  // 001D3131 mov [esp+0x3C], eax
        c.eax = R32(0x8CD9A4u);  // 001D3135 mov eax, [0x008CD9A4]
        Push(c, c.eax);  // 001D313A push eax
        Push(c, 0x80BD2428u);  // 001D313B push 0x80BD2428
        Push(c, c.esi);  // 001D3140 push esi
        CallAt(c, R32(0x9225E4u), 0x001D3147);  // 001D3141 call [0x009225E4]
        c.esp = c.esp + 0x24u;  // 001D3147 add esp, 0x24
        goto loc_001D31B8;  // 001D314A jmp 0x001D31B8
    }
    c.ecx = 0u;  // 001D314C xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x5Au)) ? 1u : 0u);  // 001D3151 setl cl
    c.eax = c.ecx;  // 001D3154 mov eax, ecx
    Push(c, c.ecx);  // 001D3156 push ecx
    ua = c.eax;
    c.eax = c.esp;  // 001D3159 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D315B mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D315F mov [eax], esi
    if (ua != 0) {  // 001D3161 jz 0x001D3176
        CallAt(c, 0x00196C70, 0x001D3168);  // 001D3163 call 0x00196C70
        c.edx = R32(c.eax);  // 001D3168 mov edx, [eax]
        W32(c.esp + 0x2Cu, c.edx);  // 001D316A mov [esp+0x2C], edx
        c.edx = R32(0x8CD944u);  // 001D316E mov edx, [0x008CD944]
        goto loc_001D3187;  // 001D3174 jmp 0x001D3187
    }
    CallAt(c, 0x00196C70, 0x001D317B);  // 001D3176 call 0x00196C70
    c.edx = R32(c.eax);  // 001D317B mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 001D317D mov [esp+0x2C], edx
    c.edx = R32(0x8CD98Cu);  // 001D3181 mov edx, [0x008CD98C]
loc_001D3187:
    c.eax = R32(c.esp + 0x2Cu);  // 001D3187 mov eax, [esp+0x2C]
    c.ecx = R32(0x8CD7DCu);  // 001D318B mov ecx, [0x008CD7DC]
    Push(c, c.eax);  // 001D3191 push eax
    Push(c, 0x3DCCCCCDu);  // 001D3192 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D3197 push 0x3F800000
    Push(c, c.ecx);  // 001D319C push ecx
    Push(c, c.edx);  // 001D319D push edx
    c.eax = c.esp + 0x24u;  // 001D319E lea eax, [esp+0x24]
    c.ecx = c.esp + 0x3Cu;  // 001D31A2 lea ecx, [esp+0x3C]
    Push(c, c.eax);  // 001D31A6 push eax
    Push(c, c.ecx);  // 001D31A7 push ecx
    W32(c.esp + 0x2Cu, 0x80BD2428u);  // 001D31A8 mov dword ptr [esp+0x2C], 0x80BD2428
    CallAt(c, 0x0011A460, 0x001D31B5);  // 001D31B0 call 0x0011A460
    c.esp = c.esp + 0x20u;  // 001D31B5 add esp, 0x20
loc_001D31B8:
    Push(c, c.ecx);  // 001D31B8 push ecx
    c.ecx = c.esp;  // 001D31B9 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001D31BB mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 001D31BF push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D31C9);  // 001D31C4 call 0x0011D5E0
    Push(c, 0x0u);  // 001D31C9 push 0x00
    c.eax = 0x80BD2428u;  // 001D31CB mov eax, 0x80BD2428
    Push(c, c.eax);  // 001D31D0 push eax
    Push(c, c.ecx);  // 001D31D1 push ecx
    c.eax = c.esp;  // 001D31D2 mov eax, esp
    c.edx = c.esp + 0x20u;  // 001D31D4 lea edx, [esp+0x20]
    W32(c.esp + 0x34u, c.esp);  // 001D31D8 mov [esp+0x34], esp
    Push(c, c.edx);  // 001D31DC push edx
    W32(c.eax, c.esi);  // 001D31DD mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D31E4);  // 001D31DF call 0x001ADA20
    c.ecx = c.esp + 0x24u;  // 001D31E4 lea ecx, [esp+0x24]
loc_001D31E8:
    c.esp = c.esp + 0x14u;  // 001D31E8 add esp, 0x14
    CallAt(c, 0x0011D640, 0x001D31F0);  // 001D31EB call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 001D31F0 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 001D31F4 pop edi
    c.esi = Pop(c);  // 001D31F5 pop esi
    W32(c.fs_base, c.ecx);  // 001D31F6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001D31FD pop ebx
    c.esp = c.esp + 0x14u;  // 001D31FE add esp, 0x14
    return Ret(c);  // 001D3201 ret
}

// BroScr_HangarChainUpdateLoop (001B3990): script thread, every quarter second: the dead movers and the dead or used up spots taken out of both hangar chain lists, each mover told of the change, then the level told that the lists are new
void BroScr_HangarChainUpdateLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x922EF8u);  // 001B3990 mov eax, [0x00922EF8]
    c.esp = c.esp - 0x8u;  // 001B3995 sub esp, 0x08
    ua = c.eax;
    Push(c, c.ebx);  // 001B399A push ebx
    Push(c, c.ebp);  // 001B399B push ebp
    Push(c, c.esi);  // 001B399C push esi
    Push(c, c.edi);  // 001B399D push edi
    if (ua != 0) {  // 001B399E jz 0x001B39A5
        c.eax = c.eax + 0x4u;  // 001B39A0 add eax, 0x04
        goto loc_001B39A7;  // 001B39A3 jmp 0x001B39A7
    }
    c.eax = 0u;  // 001B39A5 xor eax, eax
loc_001B39A7:
    c.eax = R32(c.eax);  // 001B39A7 mov eax, [eax]
    Push(c, 0x11066C4u);  // 001B39A9 push 0x11066C4
    Push(c, c.eax);  // 001B39AE push eax
    CallAt(c, R32(0x922188u), 0x001B39B5);  // 001B39AF call [0x00922188]
    c.esp = c.esp + 0x8u;  // 001B39B5 add esp, 0x08
    goto loc_001B39C0;  // 001B39B8 jmp 0x001B39C0
loc_001B39C0:
    c.edx = R32(0x922EF8u);  // 001B39C0 mov edx, [0x00922EF8]
    c.eax = R32(c.edx + 0x94u);  // 001B39C6 mov eax, [edx+0x94]
    c.ebx = 0u;  // 001B39CC xor ebx, ebx
    if (int32_t(c.eax) <= 0) goto loc_001B3D25;  // 001B39D0 jle 0x001B3D25
    goto loc_001B39E0;  // 001B39D6 jmp 0x001B39E0
loc_001B39E0:
    c.eax = R32(c.edx + 0x94u);  // 001B39E0 mov eax, [edx+0x94]
    ua = c.ebx; ub = c.eax;
    c.esi = c.edx + 0x8Cu;  // 001B39E8 lea esi, [edx+0x8C]
    if (ua >= ub) {  // 001B39EE jb 0x001B39FF
        c.eax = c.ebx + 0x4u;  // 001B39F0 lea eax, [ebx+0x04]
        Push(c, c.eax);  // 001B39F3 push eax
        c.ecx = c.ebx + 0x1u;  // 001B39F4 lea ecx, [ebx+0x01]
        Push(c, c.ecx);  // 001B39F7 push ecx
        c.ecx = c.esi;  // 001B39F8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B39FF);  // 001B39FA call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001B39FF mov eax, [esi]
    c.edi = c.ebx * 4;  // 001B3A01 lea edi, [ebx*4]
    c.edx = R32(c.eax + c.edi * 1);  // 001B3A08 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 001B3A0B add eax, edi
    Push(c, c.edx);  // 001B3A0D push edx
    CallAt(c, R32(0x922214u), 0x001B3A14);  // 001B3A0E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001B3A14 add esp, 0x04
    if (c.eax != 0) goto loc_001B3A7A;  // 001B3A19 jnz 0x001B3A7A
    c.edx = R32(0x922EF8u);  // 001B3A1B mov edx, [0x00922EF8]
    c.ecx = R32(c.edx + 0x94u);  // 001B3A21 mov ecx, [edx+0x94]
    ua = c.ebx; ub = c.ecx;
    c.edi = c.edx + 0x94u;  // 001B3A29 lea edi, [edx+0x94]
    c.esi = c.ebx;  // 001B3A2F mov esi, ebx
    if (ua >= ub) goto loc_001B3A74;  // 001B3A31 jnb 0x001B3A74
    c.eax = R32(c.edx + 0x8Cu);  // 001B3A33 mov eax, [edx+0x8C]
    c.ecx = c.eax + c.ecx * 4;  // 001B3A39 lea ecx, [eax+ecx*4]
    if (c.eax == c.ecx) goto loc_001B3A74;  // 001B3A3E jz 0x001B3A74
loc_001B3A40:
    if (c.esi != 0) {  // 001B3A42 jz 0x001B3A52
        c.eax = c.eax + 0x4u;  // 001B3A44 add eax, 0x04
        c.esi = c.esi - 1u;  // 001B3A47 dec esi
        if (c.eax != c.ecx) goto loc_001B3A40;  // 001B3A4A jnz 0x001B3A40
        c.ebx = c.ebx - 1u;  // 001B3A4C dec ebx
        goto loc_001B3D16;  // 001B3A4D jmp 0x001B3D16
    }
    if (c.eax == c.ecx) goto loc_001B3A74;  // 001B3A54 jz 0x001B3A74
    c.ecx = c.ecx + 0xFFFFFFFCu;  // 001B3A56 add ecx, 0xFFFFFFFC
    if (c.eax == c.ecx) goto loc_001B3A6C;  // 001B3A5B jz 0x001B3A6C
    c.ecx = c.ecx;  // 001B3A5D lea ecx, [ecx]
loc_001B3A60:
    c.edx = R32(c.eax + 0x4u);  // 001B3A60 mov edx, [eax+0x04]
    W32(c.eax, c.edx);  // 001B3A63 mov [eax], edx
    c.eax = c.eax + 0x4u;  // 001B3A65 add eax, 0x04
    if (c.eax != c.ecx) goto loc_001B3A60;  // 001B3A6A jnz 0x001B3A60
loc_001B3A6C:
    W32(c.edi, R32(c.edi) - 1u);  // 001B3A6C dec [edi]
    c.edx = R32(0x922EF8u);  // 001B3A6E mov edx, [0x00922EF8]
loc_001B3A74:
    c.ebx = c.ebx - 1u;  // 001B3A74 dec ebx
    goto loc_001B3D16;  // 001B3A75 jmp 0x001B3D16
loc_001B3A7A:
    c.esi = R32(0x922EF8u);  // 001B3A7A mov esi, [0x00922EF8]
    c.eax = R32(c.esi + 0x94u);  // 001B3A80 mov eax, [esi+0x94]
    c.esi = c.esi + 0x8Cu;  // 001B3A86 add esi, 0x8C
    if (c.ebx >= c.eax) {  // 001B3A8E jb 0x001B3A9F
        c.eax = c.ebx + 0x4u;  // 001B3A90 lea eax, [ebx+0x04]
        Push(c, c.eax);  // 001B3A93 push eax
        c.ecx = c.ebx + 0x1u;  // 001B3A94 lea ecx, [ebx+0x01]
        Push(c, c.ecx);  // 001B3A97 push ecx
        c.ecx = c.esi;  // 001B3A98 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B3A9F);  // 001B3A9A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001B3A9F mov eax, [esi]
    c.eax = c.eax + c.edi;  // 001B3AA1 add eax, edi
    c.eax = R32(c.eax);  // 001B3AA3 mov eax, [eax]
    Push(c, c.eax);  // 001B3AA5 push eax
    CallAt(c, 0x0011DB20, 0x001B3AAB);  // 001B3AA6 call 0x0011DB20
    c.esi = c.eax;  // 001B3AAB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001B3AAD add esp, 0x04
    if (c.esi == 0) {  // 001B3AB2 jnz 0x001B3AB9
        c.esi = 0x922E94u;  // 001B3AB4 mov esi, 0x922E94
    }
    Push(c, 0x14B95ADAu);  // 001B3AB9 push 0x14B95ADA
    c.ecx = c.esi;  // 001B3ABE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001B3AC5);  // 001B3AC0 call 0x0011DB70
    if (c.eax == 0) {  // 001B3AC7 jnz 0x001B3AE4
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 001B3AC9 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.edx & 0xFF)));  // 001B3ACF mov byte ptr [esp+0x10], dl
        c.eax = R32(c.esp + 0x10u);  // 001B3AD3 mov eax, [esp+0x10]
        Push(c, c.eax);  // 001B3AD7 push eax
        Push(c, 0x14B95ADAu);  // 001B3AD8 push 0x14B95ADA
        c.ecx = c.esi;  // 001B3ADD mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001B3AE4);  // 001B3ADF call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_001B3D10;  // 001B3AE7 jnz 0x001B3D10
    c.ebp = 0u;  // 001B3AED xor ebp, ebp
loc_001B3AF0:
    c.esi = R32(0x922EF8u);  // 001B3AF0 mov esi, [0x00922EF8]
    c.eax = R32(c.esi + 0x94u);  // 001B3AF6 mov eax, [esi+0x94]
    c.esi = c.esi + 0x8Cu;  // 001B3AFC add esi, 0x8C
    if (c.ebx >= c.eax) {  // 001B3B04 jb 0x001B3B15
        c.ecx = c.ebx + 0x4u;  // 001B3B06 lea ecx, [ebx+0x04]
        Push(c, c.ecx);  // 001B3B09 push ecx
        c.edx = c.ebx + 0x1u;  // 001B3B0A lea edx, [ebx+0x01]
        Push(c, c.edx);  // 001B3B0D push edx
        c.ecx = c.esi;  // 001B3B0E mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B3B15);  // 001B3B10 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001B3B15 mov eax, [esi]
    c.edi = c.ebx * 4;  // 001B3B17 lea edi, [ebx*4]
    c.eax = c.eax + c.edi;  // 001B3B1E add eax, edi
    c.eax = R32(c.eax);  // 001B3B20 mov eax, [eax]
    Push(c, c.eax);  // 001B3B22 push eax
    CallAt(c, 0x0011DB20, 0x001B3B28);  // 001B3B23 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001B3B28 add esp, 0x04
    if (c.eax == 0) {  // 001B3B2D jnz 0x001B3B34
        c.eax = 0x922E94u;  // 001B3B2F mov eax, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001B3B34 push 0x8969D6D6
    c.ecx = c.eax;  // 001B3B39 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001B3B40);  // 001B3B3B call 0x0045CD50
    c.ecx = R32(c.eax + 0x8u);  // 001B3B40 mov ecx, [eax+0x08]
    c.esi = R32(0x922EF8u);  // 001B3B43 mov esi, [0x00922EF8]
    c.eax = R32(c.esi + 0x94u);  // 001B3B49 mov eax, [esi+0x94]
    c.esi = c.esi + 0x8Cu;  // 001B3B4F add esi, 0x8C
    if (int32_t(c.ebp) >= int32_t(c.ecx)) goto loc_001B3CE7;  // 001B3B57 jnl 0x001B3CE7
    if (c.ebx >= c.eax) {  // 001B3B5F jb 0x001B3B70
        c.eax = c.ebx + 0x4u;  // 001B3B61 lea eax, [ebx+0x04]
        Push(c, c.eax);  // 001B3B64 push eax
        c.ecx = c.ebx + 0x1u;  // 001B3B65 lea ecx, [ebx+0x01]
        Push(c, c.ecx);  // 001B3B68 push ecx
        c.ecx = c.esi;  // 001B3B69 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B3B70);  // 001B3B6B call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001B3B70 mov eax, [esi]
    c.eax = c.eax + c.edi;  // 001B3B72 add eax, edi
    c.eax = R32(c.eax);  // 001B3B74 mov eax, [eax]
    Push(c, c.eax);  // 001B3B76 push eax
    CallAt(c, 0x0011DB20, 0x001B3B7C);  // 001B3B77 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001B3B7C add esp, 0x04
    if (c.eax == 0) {  // 001B3B81 jnz 0x001B3B88
        c.eax = 0x922E94u;  // 001B3B83 mov eax, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001B3B88 push 0x8969D6D6
    c.ecx = c.eax;  // 001B3B8D mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001B3B94);  // 001B3B8F call 0x0045CD50
    c.esi = c.eax;  // 001B3B94 mov esi, eax
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 001B3B99 jb 0x001B3BAA
        c.eax = c.ebp + 0x1u;  // 001B3B9B lea eax, [ebp+0x01]
        c.edx = c.eax + 0x3u;  // 001B3B9E lea edx, [eax+0x03]
        Push(c, c.edx);  // 001B3BA1 push edx
        Push(c, c.eax);  // 001B3BA2 push eax
        c.ecx = c.esi;  // 001B3BA3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B3BAA);  // 001B3BA5 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001B3BAA mov eax, [esi]
    c.edi = c.ebp * 4;  // 001B3BAC lea edi, [ebp*4]
    c.eax = c.eax + c.edi;  // 001B3BB3 add eax, edi
    c.eax = R32(c.eax);  // 001B3BB5 mov eax, [eax]
    Push(c, c.eax);  // 001B3BB7 push eax
    CallAt(c, R32(0x922210u), 0x001B3BBE);  // 001B3BB8 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 001B3BBE add esp, 0x04
    if (c.eax == 0) goto loc_001B3C49;  // 001B3BC3 jz 0x001B3C49
    c.esi = R32(0x922EF8u);  // 001B3BC9 mov esi, [0x00922EF8]
    c.eax = R32(c.esi + 0x94u);  // 001B3BCF mov eax, [esi+0x94]
    c.esi = c.esi + 0x8Cu;  // 001B3BD5 add esi, 0x8C
    if (c.ebx >= c.eax) {  // 001B3BDD jb 0x001B3BEE
        c.eax = c.ebx + 0x4u;  // 001B3BDF lea eax, [ebx+0x04]
        Push(c, c.eax);  // 001B3BE2 push eax
        c.ecx = c.ebx + 0x1u;  // 001B3BE3 lea ecx, [ebx+0x01]
        Push(c, c.ecx);  // 001B3BE6 push ecx
        c.ecx = c.esi;  // 001B3BE7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B3BEE);  // 001B3BE9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001B3BEE mov eax, [esi]
    c.ecx = c.ebx * 4;  // 001B3BF0 lea ecx, [ebx*4]
    c.eax = c.eax + c.ecx;  // 001B3BF7 add eax, ecx
    c.eax = R32(c.eax);  // 001B3BF9 mov eax, [eax]
    Push(c, c.eax);  // 001B3BFB push eax
    CallAt(c, 0x0011DB20, 0x001B3C01);  // 001B3BFC call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001B3C01 add esp, 0x04
    if (c.eax == 0) {  // 001B3C06 jnz 0x001B3C0D
        c.eax = 0x922E94u;  // 001B3C08 mov eax, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001B3C0D push 0x8969D6D6
    c.ecx = c.eax;  // 001B3C12 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001B3C19);  // 001B3C14 call 0x0045CD50
    c.esi = c.eax;  // 001B3C19 mov esi, eax
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 001B3C1E jb 0x001B3C2F
        c.eax = c.ebp + 0x1u;  // 001B3C20 lea eax, [ebp+0x01]
        c.edx = c.eax + 0x3u;  // 001B3C23 lea edx, [eax+0x03]
        Push(c, c.edx);  // 001B3C26 push edx
        Push(c, c.eax);  // 001B3C27 push eax
        c.ecx = c.esi;  // 001B3C28 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B3C2F);  // 001B3C2A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001B3C2F mov eax, [esi]
    c.eax = c.eax + c.edi;  // 001B3C31 add eax, edi
    c.eax = R32(c.eax);  // 001B3C33 mov eax, [eax]
    Push(c, c.eax);  // 001B3C35 push eax
    CallAt(c, R32(0x922214u), 0x001B3C3C);  // 001B3C36 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001B3C3C add esp, 0x04
    if (c.eax == 0) goto loc_001B3C49;  // 001B3C41 jz 0x001B3C49
    c.ebp = c.ebp + 1u;  // 001B3C43 inc ebp
    goto loc_001B3AF0;  // 001B3C44 jmp 0x001B3AF0
loc_001B3C49:
    c.esi = R32(0x922EF8u);  // 001B3C49 mov esi, [0x00922EF8]
    c.eax = R32(c.esi + 0x94u);  // 001B3C4F mov eax, [esi+0x94]
    c.esi = c.esi + 0x8Cu;  // 001B3C55 add esi, 0x8C
    if (c.ebx >= c.eax) {  // 001B3C5D jb 0x001B3C6E
        c.ecx = c.ebx + 0x4u;  // 001B3C5F lea ecx, [ebx+0x04]
        Push(c, c.ecx);  // 001B3C62 push ecx
        c.edx = c.ebx + 0x1u;  // 001B3C63 lea edx, [ebx+0x01]
        Push(c, c.edx);  // 001B3C66 push edx
        c.ecx = c.esi;  // 001B3C67 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B3C6E);  // 001B3C69 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001B3C6E mov eax, [esi]
    c.ecx = c.ebx * 4;  // 001B3C70 lea ecx, [ebx*4]
    c.eax = c.eax + c.ecx;  // 001B3C77 add eax, ecx
    c.eax = R32(c.eax);  // 001B3C79 mov eax, [eax]
    Push(c, c.eax);  // 001B3C7B push eax
    CallAt(c, 0x0011DB20, 0x001B3C81);  // 001B3C7C call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001B3C81 add esp, 0x04
    if (c.eax == 0) {  // 001B3C86 jnz 0x001B3C8D
        c.eax = 0x922E94u;  // 001B3C88 mov eax, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001B3C8D push 0x8969D6D6
    c.ecx = c.eax;  // 001B3C92 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001B3C99);  // 001B3C94 call 0x0045CD50
    c.edx = R32(c.eax + 0x8u);  // 001B3C99 mov edx, [eax+0x08]
    ua = c.ebp; ub = c.edx;
    c.esi = c.ebp;  // 001B3C9E mov esi, ebp
    if (ua >= ub) goto loc_001B3AF0;  // 001B3CA0 jnb 0x001B3AF0
    c.ecx = R32(c.eax);  // 001B3CA6 mov ecx, [eax]
    c.edx = c.ecx + c.edx * 4;  // 001B3CA8 lea edx, [ecx+edx*4]
    if (c.ecx == c.edx) goto loc_001B3AF0;  // 001B3CAD jz 0x001B3AF0
loc_001B3CB3:
    if (c.esi != 0) {  // 001B3CB5 jz 0x001B3CC4
        c.ecx = c.ecx + 0x4u;  // 001B3CB7 add ecx, 0x04
        c.esi = c.esi - 1u;  // 001B3CBA dec esi
        if (c.ecx != c.edx) goto loc_001B3CB3;  // 001B3CBD jnz 0x001B3CB3
        goto loc_001B3AF0;  // 001B3CBF jmp 0x001B3AF0
    }
    if (c.ecx == c.edx) goto loc_001B3AF0;  // 001B3CC6 jz 0x001B3AF0
    c.edx = c.edx + 0xFFFFFFFCu;  // 001B3CCC add edx, 0xFFFFFFFC
    if (c.ecx == c.edx) goto loc_001B3CDF;  // 001B3CD1 jz 0x001B3CDF
loc_001B3CD3:
    c.esi = R32(c.ecx + 0x4u);  // 001B3CD3 mov esi, [ecx+0x04]
    W32(c.ecx, c.esi);  // 001B3CD6 mov [ecx], esi
    c.ecx = c.ecx + 0x4u;  // 001B3CD8 add ecx, 0x04
    if (c.ecx != c.edx) goto loc_001B3CD3;  // 001B3CDD jnz 0x001B3CD3
loc_001B3CDF:
    W32(c.eax + 0x8u, R32(c.eax + 0x8u) - 1u);  // 001B3CDF dec [eax+0x08]
    goto loc_001B3AF0;  // 001B3CE2 jmp 0x001B3AF0
loc_001B3CE7:
    if (c.ebx >= c.eax) {  // 001B3CE9 jb 0x001B3CFA
        c.eax = c.ebx + 0x4u;  // 001B3CEB lea eax, [ebx+0x04]
        Push(c, c.eax);  // 001B3CEE push eax
        c.ecx = c.ebx + 0x1u;  // 001B3CEF lea ecx, [ebx+0x01]
        Push(c, c.ecx);  // 001B3CF2 push ecx
        c.ecx = c.esi;  // 001B3CF3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B3CFA);  // 001B3CF5 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001B3CFA mov eax, [esi]
    c.edx = R32(c.eax + c.edi * 1);  // 001B3CFC mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 001B3CFF add eax, edi
    Push(c, 0xCE19D6B0u);  // 001B3D01 push 0xCE19D6B0
    Push(c, c.edx);  // 001B3D06 push edx
    CallAt(c, R32(0x9221A4u), 0x001B3D0D);  // 001B3D07 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 001B3D0D add esp, 0x08
loc_001B3D10:
    c.edx = R32(0x922EF8u);  // 001B3D10 mov edx, [0x00922EF8]
loc_001B3D16:
    c.eax = R32(c.edx + 0x94u);  // 001B3D16 mov eax, [edx+0x94]
    c.ebx = c.ebx + 1u;  // 001B3D1C inc ebx
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_001B39E0;  // 001B3D1F jl 0x001B39E0
loc_001B3D25:
    c.eax = R32(c.edx + 0xA0u);  // 001B3D25 mov eax, [edx+0xA0]
    c.ebx = 0u;  // 001B3D2B xor ebx, ebx
    if (int32_t(c.eax) <= 0) goto loc_001B4105;  // 001B3D2F jle 0x001B4105
    goto loc_001B3D40;  // 001B3D35 jmp 0x001B3D40
loc_001B3D40:
    c.eax = R32(c.edx + 0xA0u);  // 001B3D40 mov eax, [edx+0xA0]
    ua = c.ebx; ub = c.eax;
    c.esi = c.edx + 0x98u;  // 001B3D48 lea esi, [edx+0x98]
    if (ua >= ub) {  // 001B3D4E jb 0x001B3D5F
        c.eax = c.ebx + 0x4u;  // 001B3D50 lea eax, [ebx+0x04]
        Push(c, c.eax);  // 001B3D53 push eax
        c.ecx = c.ebx + 0x1u;  // 001B3D54 lea ecx, [ebx+0x01]
        Push(c, c.ecx);  // 001B3D57 push ecx
        c.ecx = c.esi;  // 001B3D58 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B3D5F);  // 001B3D5A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001B3D5F mov eax, [esi]
    c.edi = c.ebx * 4;  // 001B3D61 lea edi, [ebx*4]
    c.edx = R32(c.eax + c.edi * 1);  // 001B3D68 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 001B3D6B add eax, edi
    Push(c, c.edx);  // 001B3D6D push edx
    CallAt(c, R32(0x922214u), 0x001B3D74);  // 001B3D6E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001B3D74 add esp, 0x04
    if (c.eax != 0) goto loc_001B3DDA;  // 001B3D79 jnz 0x001B3DDA
    c.edx = R32(0x922EF8u);  // 001B3D7B mov edx, [0x00922EF8]
    c.ecx = R32(c.edx + 0xA0u);  // 001B3D81 mov ecx, [edx+0xA0]
    ua = c.ebx; ub = c.ecx;
    c.edi = c.edx + 0xA0u;  // 001B3D89 lea edi, [edx+0xA0]
    c.esi = c.ebx;  // 001B3D8F mov esi, ebx
    if (ua >= ub) goto loc_001B3DD4;  // 001B3D91 jnb 0x001B3DD4
    c.eax = R32(c.edx + 0x98u);  // 001B3D93 mov eax, [edx+0x98]
    c.ecx = c.eax + c.ecx * 4;  // 001B3D99 lea ecx, [eax+ecx*4]
    if (c.eax == c.ecx) goto loc_001B3DD4;  // 001B3D9E jz 0x001B3DD4
loc_001B3DA0:
    if (c.esi != 0) {  // 001B3DA2 jz 0x001B3DB2
        c.eax = c.eax + 0x4u;  // 001B3DA4 add eax, 0x04
        c.esi = c.esi - 1u;  // 001B3DA7 dec esi
        if (c.eax != c.ecx) goto loc_001B3DA0;  // 001B3DAA jnz 0x001B3DA0
        c.ebx = c.ebx - 1u;  // 001B3DAC dec ebx
        goto loc_001B40F6;  // 001B3DAD jmp 0x001B40F6
    }
    if (c.eax == c.ecx) goto loc_001B3DD4;  // 001B3DB4 jz 0x001B3DD4
    c.ecx = c.ecx + 0xFFFFFFFCu;  // 001B3DB6 add ecx, 0xFFFFFFFC
    if (c.eax == c.ecx) goto loc_001B3DCC;  // 001B3DBB jz 0x001B3DCC
    c.ecx = c.ecx;  // 001B3DBD lea ecx, [ecx]
loc_001B3DC0:
    c.edx = R32(c.eax + 0x4u);  // 001B3DC0 mov edx, [eax+0x04]
    W32(c.eax, c.edx);  // 001B3DC3 mov [eax], edx
    c.eax = c.eax + 0x4u;  // 001B3DC5 add eax, 0x04
    if (c.eax != c.ecx) goto loc_001B3DC0;  // 001B3DCA jnz 0x001B3DC0
loc_001B3DCC:
    W32(c.edi, R32(c.edi) - 1u);  // 001B3DCC dec [edi]
    c.edx = R32(0x922EF8u);  // 001B3DCE mov edx, [0x00922EF8]
loc_001B3DD4:
    c.ebx = c.ebx - 1u;  // 001B3DD4 dec ebx
    goto loc_001B40F6;  // 001B3DD5 jmp 0x001B40F6
loc_001B3DDA:
    c.esi = R32(0x922EF8u);  // 001B3DDA mov esi, [0x00922EF8]
    c.eax = R32(c.esi + 0xA0u);  // 001B3DE0 mov eax, [esi+0xA0]
    c.esi = c.esi + 0x98u;  // 001B3DE6 add esi, 0x98
    if (c.ebx >= c.eax) {  // 001B3DEE jb 0x001B3DFF
        c.eax = c.ebx + 0x4u;  // 001B3DF0 lea eax, [ebx+0x04]
        Push(c, c.eax);  // 001B3DF3 push eax
        c.ecx = c.ebx + 0x1u;  // 001B3DF4 lea ecx, [ebx+0x01]
        Push(c, c.ecx);  // 001B3DF7 push ecx
        c.ecx = c.esi;  // 001B3DF8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B3DFF);  // 001B3DFA call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001B3DFF mov eax, [esi]
    c.eax = c.eax + c.edi;  // 001B3E01 add eax, edi
    c.eax = R32(c.eax);  // 001B3E03 mov eax, [eax]
    Push(c, c.eax);  // 001B3E05 push eax
    CallAt(c, 0x0011DB20, 0x001B3E0B);  // 001B3E06 call 0x0011DB20
    c.esi = c.eax;  // 001B3E0B mov esi, eax
    c.esp = c.esp + 0x4u;  // 001B3E0D add esp, 0x04
    if (c.esi == 0) {  // 001B3E12 jnz 0x001B3E19
        c.esi = 0x922E94u;  // 001B3E14 mov esi, 0x922E94
    }
    Push(c, 0x14B95ADAu);  // 001B3E19 push 0x14B95ADA
    c.ecx = c.esi;  // 001B3E1E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001B3E25);  // 001B3E20 call 0x0011DB70
    if (c.eax == 0) {  // 001B3E27 jnz 0x001B3E44
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 001B3E29 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.edx & 0xFF)));  // 001B3E2F mov byte ptr [esp+0x14], dl
        c.eax = R32(c.esp + 0x14u);  // 001B3E33 mov eax, [esp+0x14]
        Push(c, c.eax);  // 001B3E37 push eax
        Push(c, 0x14B95ADAu);  // 001B3E38 push 0x14B95ADA
        c.ecx = c.esi;  // 001B3E3D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001B3E44);  // 001B3E3F call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_001B40F0;  // 001B3E47 jnz 0x001B40F0
    c.ebp = 0u;  // 001B3E4D xor ebp, ebp
loc_001B3E50:
    c.esi = R32(0x922EF8u);  // 001B3E50 mov esi, [0x00922EF8]
    c.eax = R32(c.esi + 0xA0u);  // 001B3E56 mov eax, [esi+0xA0]
    c.esi = c.esi + 0x98u;  // 001B3E5C add esi, 0x98
    if (c.ebx >= c.eax) {  // 001B3E64 jb 0x001B3E75
        c.ecx = c.ebx + 0x4u;  // 001B3E66 lea ecx, [ebx+0x04]
        Push(c, c.ecx);  // 001B3E69 push ecx
        c.edx = c.ebx + 0x1u;  // 001B3E6A lea edx, [ebx+0x01]
        Push(c, c.edx);  // 001B3E6D push edx
        c.ecx = c.esi;  // 001B3E6E mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B3E75);  // 001B3E70 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001B3E75 mov eax, [esi]
    c.edi = c.ebx * 4;  // 001B3E77 lea edi, [ebx*4]
    c.eax = c.eax + c.edi;  // 001B3E7E add eax, edi
    c.eax = R32(c.eax);  // 001B3E80 mov eax, [eax]
    Push(c, c.eax);  // 001B3E82 push eax
    CallAt(c, 0x0011DB20, 0x001B3E88);  // 001B3E83 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001B3E88 add esp, 0x04
    if (c.eax == 0) {  // 001B3E8D jnz 0x001B3E94
        c.eax = 0x922E94u;  // 001B3E8F mov eax, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001B3E94 push 0x8969D6D6
    c.ecx = c.eax;  // 001B3E99 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001B3EA0);  // 001B3E9B call 0x0045CD50
    c.ecx = R32(c.eax + 0x8u);  // 001B3EA0 mov ecx, [eax+0x08]
    c.esi = R32(0x922EF8u);  // 001B3EA3 mov esi, [0x00922EF8]
    c.eax = R32(c.esi + 0xA0u);  // 001B3EA9 mov eax, [esi+0xA0]
    c.esi = c.esi + 0x98u;  // 001B3EAF add esi, 0x98
    if (int32_t(c.ebp) >= int32_t(c.ecx)) goto loc_001B40C7;  // 001B3EB7 jnl 0x001B40C7
    if (c.ebx >= c.eax) {  // 001B3EBF jb 0x001B3ED0
        c.eax = c.ebx + 0x4u;  // 001B3EC1 lea eax, [ebx+0x04]
        Push(c, c.eax);  // 001B3EC4 push eax
        c.ecx = c.ebx + 0x1u;  // 001B3EC5 lea ecx, [ebx+0x01]
        Push(c, c.ecx);  // 001B3EC8 push ecx
        c.ecx = c.esi;  // 001B3EC9 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B3ED0);  // 001B3ECB call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001B3ED0 mov eax, [esi]
    c.eax = c.eax + c.edi;  // 001B3ED2 add eax, edi
    c.eax = R32(c.eax);  // 001B3ED4 mov eax, [eax]
    Push(c, c.eax);  // 001B3ED6 push eax
    CallAt(c, 0x0011DB20, 0x001B3EDC);  // 001B3ED7 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001B3EDC add esp, 0x04
    if (c.eax == 0) {  // 001B3EE1 jnz 0x001B3EE8
        c.eax = 0x922E94u;  // 001B3EE3 mov eax, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001B3EE8 push 0x8969D6D6
    c.ecx = c.eax;  // 001B3EED mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001B3EF4);  // 001B3EEF call 0x0045CD50
    c.esi = c.eax;  // 001B3EF4 mov esi, eax
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 001B3EF9 jb 0x001B3F0A
        c.eax = c.ebp + 0x1u;  // 001B3EFB lea eax, [ebp+0x01]
        c.edx = c.eax + 0x3u;  // 001B3EFE lea edx, [eax+0x03]
        Push(c, c.edx);  // 001B3F01 push edx
        Push(c, c.eax);  // 001B3F02 push eax
        c.ecx = c.esi;  // 001B3F03 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B3F0A);  // 001B3F05 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001B3F0A mov eax, [esi]
    c.edi = c.ebp * 4;  // 001B3F0C lea edi, [ebp*4]
    c.eax = c.eax + c.edi;  // 001B3F13 add eax, edi
    c.eax = R32(c.eax);  // 001B3F15 mov eax, [eax]
    Push(c, c.eax);  // 001B3F17 push eax
    CallAt(c, R32(0x922210u), 0x001B3F1E);  // 001B3F18 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 001B3F1E add esp, 0x04
    if (c.eax == 0) goto loc_001B4029;  // 001B3F23 jz 0x001B4029
    c.esi = R32(0x922EF8u);  // 001B3F29 mov esi, [0x00922EF8]
    c.eax = R32(c.esi + 0xA0u);  // 001B3F2F mov eax, [esi+0xA0]
    c.esi = c.esi + 0x98u;  // 001B3F35 add esi, 0x98
    if (c.ebx >= c.eax) {  // 001B3F3D jb 0x001B3F4E
        c.eax = c.ebx + 0x4u;  // 001B3F3F lea eax, [ebx+0x04]
        Push(c, c.eax);  // 001B3F42 push eax
        c.ecx = c.ebx + 0x1u;  // 001B3F43 lea ecx, [ebx+0x01]
        Push(c, c.ecx);  // 001B3F46 push ecx
        c.ecx = c.esi;  // 001B3F47 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B3F4E);  // 001B3F49 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001B3F4E mov eax, [esi]
    c.ecx = c.ebx * 4;  // 001B3F50 lea ecx, [ebx*4]
    c.eax = c.eax + c.ecx;  // 001B3F57 add eax, ecx
    c.eax = R32(c.eax);  // 001B3F59 mov eax, [eax]
    Push(c, c.eax);  // 001B3F5B push eax
    CallAt(c, 0x0011DB20, 0x001B3F61);  // 001B3F5C call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001B3F61 add esp, 0x04
    if (c.eax == 0) {  // 001B3F66 jnz 0x001B3F6D
        c.eax = 0x922E94u;  // 001B3F68 mov eax, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001B3F6D push 0x8969D6D6
    c.ecx = c.eax;  // 001B3F72 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001B3F79);  // 001B3F74 call 0x0045CD50
    c.esi = c.eax;  // 001B3F79 mov esi, eax
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 001B3F7E jb 0x001B3F8F
        c.eax = c.ebp + 0x1u;  // 001B3F80 lea eax, [ebp+0x01]
        c.edx = c.eax + 0x3u;  // 001B3F83 lea edx, [eax+0x03]
        Push(c, c.edx);  // 001B3F86 push edx
        Push(c, c.eax);  // 001B3F87 push eax
        c.ecx = c.esi;  // 001B3F88 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B3F8F);  // 001B3F8A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001B3F8F mov eax, [esi]
    c.eax = c.eax + c.edi;  // 001B3F91 add eax, edi
    c.eax = R32(c.eax);  // 001B3F93 mov eax, [eax]
    Push(c, c.eax);  // 001B3F95 push eax
    CallAt(c, R32(0x922214u), 0x001B3F9C);  // 001B3F96 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001B3F9C add esp, 0x04
    if (c.eax == 0) goto loc_001B4029;  // 001B3FA1 jz 0x001B4029
    c.esi = R32(0x922EF8u);  // 001B3FA7 mov esi, [0x00922EF8]
    c.eax = R32(c.esi + 0xA0u);  // 001B3FAD mov eax, [esi+0xA0]
    c.esi = c.esi + 0x98u;  // 001B3FB3 add esi, 0x98
    if (c.ebx >= c.eax) {  // 001B3FBB jb 0x001B3FCC
        c.ecx = c.ebx + 0x4u;  // 001B3FBD lea ecx, [ebx+0x04]
        Push(c, c.ecx);  // 001B3FC0 push ecx
        c.edx = c.ebx + 0x1u;  // 001B3FC1 lea edx, [ebx+0x01]
        Push(c, c.edx);  // 001B3FC4 push edx
        c.ecx = c.esi;  // 001B3FC5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B3FCC);  // 001B3FC7 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001B3FCC mov eax, [esi]
    c.ecx = c.ebx * 4;  // 001B3FCE lea ecx, [ebx*4]
    c.eax = c.eax + c.ecx;  // 001B3FD5 add eax, ecx
    c.eax = R32(c.eax);  // 001B3FD7 mov eax, [eax]
    Push(c, c.eax);  // 001B3FD9 push eax
    CallAt(c, 0x0011DB20, 0x001B3FDF);  // 001B3FDA call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001B3FDF add esp, 0x04
    if (c.eax == 0) {  // 001B3FE4 jnz 0x001B3FEB
        c.eax = 0x922E94u;  // 001B3FE6 mov eax, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001B3FEB push 0x8969D6D6
    c.ecx = c.eax;  // 001B3FF0 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001B3FF7);  // 001B3FF2 call 0x0045CD50
    c.esi = c.eax;  // 001B3FF7 mov esi, eax
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 001B3FFC jb 0x001B400D
        c.eax = c.ebp + 0x1u;  // 001B3FFE lea eax, [ebp+0x01]
        c.ecx = c.eax + 0x3u;  // 001B4001 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 001B4004 push ecx
        Push(c, c.eax);  // 001B4005 push eax
        c.ecx = c.esi;  // 001B4006 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B400D);  // 001B4008 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001B400D mov eax, [esi]
    c.edx = R32(c.eax + c.edi * 1);  // 001B400F mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 001B4012 add eax, edi
    Push(c, 0x43000000u);  // 001B4014 push 0x43000000
    Push(c, c.edx);  // 001B4019 push edx
    CallAt(c, R32(0x922DF4u), 0x001B4020);  // 001B401A call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 001B4020 add esp, 0x08
    c.ebp = c.ebp + 1u;  // 001B4023 inc ebp
    goto loc_001B3E50;  // 001B4024 jmp 0x001B3E50
loc_001B4029:
    c.esi = R32(0x922EF8u);  // 001B4029 mov esi, [0x00922EF8]
    c.eax = R32(c.esi + 0xA0u);  // 001B402F mov eax, [esi+0xA0]
    c.esi = c.esi + 0x98u;  // 001B4035 add esi, 0x98
    if (c.ebx >= c.eax) {  // 001B403D jb 0x001B404E
        c.eax = c.ebx + 0x4u;  // 001B403F lea eax, [ebx+0x04]
        Push(c, c.eax);  // 001B4042 push eax
        c.ecx = c.ebx + 0x1u;  // 001B4043 lea ecx, [ebx+0x01]
        Push(c, c.ecx);  // 001B4046 push ecx
        c.ecx = c.esi;  // 001B4047 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B404E);  // 001B4049 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001B404E mov eax, [esi]
    c.ecx = c.ebx * 4;  // 001B4050 lea ecx, [ebx*4]
    c.eax = c.eax + c.ecx;  // 001B4057 add eax, ecx
    c.eax = R32(c.eax);  // 001B4059 mov eax, [eax]
    Push(c, c.eax);  // 001B405B push eax
    CallAt(c, 0x0011DB20, 0x001B4061);  // 001B405C call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001B4061 add esp, 0x04
    if (c.eax == 0) {  // 001B4066 jnz 0x001B406D
        c.eax = 0x922E94u;  // 001B4068 mov eax, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001B406D push 0x8969D6D6
    c.ecx = c.eax;  // 001B4072 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001B4079);  // 001B4074 call 0x0045CD50
    c.edx = R32(c.eax + 0x8u);  // 001B4079 mov edx, [eax+0x08]
    ua = c.ebp; ub = c.edx;
    c.esi = c.ebp;  // 001B407E mov esi, ebp
    if (ua >= ub) goto loc_001B3E50;  // 001B4080 jnb 0x001B3E50
    c.ecx = R32(c.eax);  // 001B4086 mov ecx, [eax]
    c.edx = c.ecx + c.edx * 4;  // 001B4088 lea edx, [ecx+edx*4]
    if (c.ecx == c.edx) goto loc_001B3E50;  // 001B408D jz 0x001B3E50
loc_001B4093:
    if (c.esi != 0) {  // 001B4095 jz 0x001B40A4
        c.ecx = c.ecx + 0x4u;  // 001B4097 add ecx, 0x04
        c.esi = c.esi - 1u;  // 001B409A dec esi
        if (c.ecx != c.edx) goto loc_001B4093;  // 001B409D jnz 0x001B4093
        goto loc_001B3E50;  // 001B409F jmp 0x001B3E50
    }
    if (c.ecx == c.edx) goto loc_001B3E50;  // 001B40A6 jz 0x001B3E50
    c.edx = c.edx + 0xFFFFFFFCu;  // 001B40AC add edx, 0xFFFFFFFC
    if (c.ecx == c.edx) goto loc_001B40BF;  // 001B40B1 jz 0x001B40BF
loc_001B40B3:
    c.esi = R32(c.ecx + 0x4u);  // 001B40B3 mov esi, [ecx+0x04]
    W32(c.ecx, c.esi);  // 001B40B6 mov [ecx], esi
    c.ecx = c.ecx + 0x4u;  // 001B40B8 add ecx, 0x04
    if (c.ecx != c.edx) goto loc_001B40B3;  // 001B40BD jnz 0x001B40B3
loc_001B40BF:
    W32(c.eax + 0x8u, R32(c.eax + 0x8u) - 1u);  // 001B40BF dec [eax+0x08]
    goto loc_001B3E50;  // 001B40C2 jmp 0x001B3E50
loc_001B40C7:
    if (c.ebx >= c.eax) {  // 001B40C9 jb 0x001B40DA
        c.edx = c.ebx + 0x4u;  // 001B40CB lea edx, [ebx+0x04]
        Push(c, c.edx);  // 001B40CE push edx
        c.eax = c.ebx + 0x1u;  // 001B40CF lea eax, [ebx+0x01]
        Push(c, c.eax);  // 001B40D2 push eax
        c.ecx = c.esi;  // 001B40D3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B40DA);  // 001B40D5 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001B40DA mov eax, [esi]
    c.ecx = R32(c.eax + c.edi * 1);  // 001B40DC mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 001B40DF add eax, edi
    Push(c, 0xCE19D6B0u);  // 001B40E1 push 0xCE19D6B0
    Push(c, c.ecx);  // 001B40E6 push ecx
    CallAt(c, R32(0x9221A4u), 0x001B40ED);  // 001B40E7 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 001B40ED add esp, 0x08
loc_001B40F0:
    c.edx = R32(0x922EF8u);  // 001B40F0 mov edx, [0x00922EF8]
loc_001B40F6:
    c.eax = R32(c.edx + 0xA0u);  // 001B40F6 mov eax, [edx+0xA0]
    c.ebx = c.ebx + 1u;  // 001B40FC inc ebx
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_001B3D40;  // 001B40FF jl 0x001B3D40
loc_001B4105:
    c.edx = R32(c.edx + 0x4u);  // 001B4105 mov edx, [edx+0x04]
    Push(c, 0x1B179A21u);  // 001B4108 push 0x1B179A21
    Push(c, c.edx);  // 001B410D push edx
    CallAt(c, R32(0x9221A4u), 0x001B4114);  // 001B410E call [0x009221A4]
    Push(c, 0x3E800000u);  // 001B4114 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x001B411E);  // 001B4119 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 001B411E add esp, 0x0C
    goto loc_001B39C0;  // 001B4121 jmp 0x001B39C0
}

// BroScr_CornerRun2AlertLeft (001D1960): the arrival at a left corner standing, first set of anims: the stop anim, the fields and pose set, a reload, then the anims for hiding, looking or staying alert, by chance, combat and suppression
void BroScr_CornerRun2AlertLeft(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001D1960 push 0xFFFFFFFF
    Push(c, 0x37188Du);  // 001D1962 push 0x37188D
    c.eax = R32(c.fs_base);  // 001D1967 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001D196D push eax
    W32(c.fs_base, c.esp);  // 001D196E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 001D1975 sub esp, 0x08
    Push(c, c.ebx);  // 001D1978 push ebx
    Push(c, c.esi);  // 001D1979 push esi
    Push(c, c.edi);  // 001D197A push edi
    Push(c, 0x83ADFCu);  // 001D197B push 0x83ADFC
    c.ecx = c.esp + 0x10u;  // 001D1980 lea ecx, [esp+0x10]
    SetLow8(c.ebx, 0u);  // 001D1984 xor bl, bl
    CallAt(c, 0x0011EB50, 0x001D198B);  // 001D1986 call 0x0011EB50
    c.eax = R32(c.esp + 0x28u);  // 001D198B mov eax, [esp+0x28]
    c.esi = R32(c.esp + 0x24u);  // 001D198F mov esi, [esp+0x24]
    W32(c.esp + 0x28u, c.eax);  // 001D1993 mov [esp+0x28], eax
    x87_push(c, double(F(c.esp + 0x28u)));  // 001D1997 fld [esp+0x28]
    { uint32_t ea = (uint32_t)(0x83EB60u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001D199B fadd [0x0083EB60]
    Push(c, 0x0u);  // 001D19A1 push 0x00
    c.edx = c.esp + 0x10u;  // 001D19A3 lea edx, [esp+0x10]
    W32(c.esp + 0x20u, 0x0u);  // 001D19A7 mov dword ptr [esp+0x20], 0x00
    FstpF(c, c.esp + 0x2Cu);  // 001D19AF fstp [esp+0x2C]
    c.ecx = R32(c.esp + 0x2Cu);  // 001D19B3 mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 001D19B7 push ecx
    Push(c, c.edx);  // 001D19B8 push edx
    Push(c, c.esi);  // 001D19B9 push esi
    CallAt(c, R32(0x922740u), 0x001D19C0);  // 001D19BA call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001D19C0 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 001D19C3 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 001D19C7 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001D19D4);  // 001D19CF call 0x0011D640
    Push(c, c.esi);  // 001D19D4 push esi
    CallAt(c, 0x0011DB20, 0x001D19DA);  // 001D19D5 call 0x0011DB20
    c.edi = c.eax;  // 001D19DA mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D19DC add esp, 0x04
    if (c.edi == 0) {  // 001D19E1 jnz 0x001D19E8
        c.edi = 0x922E94u;  // 001D19E3 mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001D19E8 push 0xCCEE5C1
    c.ecx = c.edi;  // 001D19ED mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D19F4);  // 001D19EF call 0x0011DB70
    if (c.eax == 0) {  // 001D19F6 jnz 0x001D1A0A
        c.eax = R32(0x922EB4u);  // 001D19F8 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D19FD push eax
        Push(c, 0xCCEE5C1u);  // 001D19FE push 0xCCEE5C1
        c.ecx = c.edi;  // 001D1A03 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D1A0A);  // 001D1A05 call 0x0011EA10
    }
    if (R32(c.eax) != 0x385D90u) {  // 001D1A10 jz 0x001D1AC8
        Push(c, c.ecx);  // 001D1A16 push ecx
        c.eax = c.esp;  // 001D1A17 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 001D1A19 mov [esp+0x2C], esp
        W32(c.eax, c.esi);  // 001D1A1D mov [eax], esi
        CallAt(c, 0x00196C70, 0x001D1A24);  // 001D1A1F call 0x00196C70
        c.eax = R32(c.eax);  // 001D1A24 mov eax, [eax]
        c.edx = R32(0x8CD7DCu);  // 001D1A26 mov edx, [0x008CD7DC]
        Push(c, 0x1u);  // 001D1A2C push 0x01
        c.ecx = c.eax;  // 001D1A2E mov ecx, eax
        Push(c, c.ecx);  // 001D1A30 push ecx
        Push(c, 0x3E800000u);  // 001D1A31 push 0x3E800000
        Push(c, 0x3F800000u);  // 001D1A36 push 0x3F800000
        Push(c, c.edx);  // 001D1A3B push edx
        W32(c.esp + 0x40u, c.eax);  // 001D1A3C mov [esp+0x40], eax
        c.eax = R32(0x8CDCE0u);  // 001D1A40 mov eax, [0x008CDCE0]
        Push(c, c.eax);  // 001D1A45 push eax
        Push(c, 0x9A7145F5u);  // 001D1A46 push 0x9A7145F5
        Push(c, c.esi);  // 001D1A4B push esi
        CallAt(c, R32(0x9225E4u), 0x001D1A52);  // 001D1A4C call [0x009225E4]
        c.esp = c.esp + 0x20u;  // 001D1A52 add esp, 0x20
        c.ecx = c.esp;  // 001D1A55 mov ecx, esp
        W32(c.esp + 0x2Cu, c.esp);  // 001D1A57 mov [esp+0x2C], esp
        Push(c, 0x922E90u);  // 001D1A5B push 0x922E90
        CallAt(c, 0x0011D5E0, 0x001D1A65);  // 001D1A60 call 0x0011D5E0
        Push(c, 0x0u);  // 001D1A65 push 0x00
        c.eax = 0x9A7145F5u;  // 001D1A67 mov eax, 0x9A7145F5
        Push(c, c.eax);  // 001D1A6C push eax
        Push(c, c.ecx);  // 001D1A6D push ecx
        c.eax = c.esp;  // 001D1A6E mov eax, esp
        c.ecx = c.esp + 0x38u;  // 001D1A70 lea ecx, [esp+0x38]
        W32(c.esp + 0x1Cu, c.esp);  // 001D1A74 mov [esp+0x1C], esp
        Push(c, c.ecx);  // 001D1A78 push ecx
        W32(c.eax, c.esi);  // 001D1A79 mov [eax], esi
        CallAt(c, 0x001ADA20, 0x001D1A80);  // 001D1A7B call 0x001ADA20
        c.esp = c.esp + 0x14u;  // 001D1A80 add esp, 0x14
        c.ecx = c.esp + 0x28u;  // 001D1A83 lea ecx, [esp+0x28]
        CallAt(c, 0x0011D640, 0x001D1A8C);  // 001D1A87 call 0x0011D640
        Push(c, c.ecx);  // 001D1A8C push ecx
        W32(c.esp + 0x2Cu, c.esp);  // 001D1A8D mov [esp+0x2C], esp
        c.eax = c.esp;  // 001D1A91 mov eax, esp
        c.edx = c.esp + 0x2Cu;  // 001D1A93 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 001D1A97 push edx
        W32(c.eax, c.esi);  // 001D1A98 mov [eax], esi
        CallAt(c, 0x001A1510, 0x001D1A9F);  // 001D1A9A call 0x001A1510
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001D1A9F mov cl, byte ptr [eax]
        c.esp = c.esp + 0x8u;  // 001D1AA1 add esp, 0x08
        if ((c.ecx & 0xFF) == 0) {  // 001D1AA6 jnz 0x001D1AC6
            Push(c, c.ecx);  // 001D1AA8 push ecx
            c.eax = c.esp;  // 001D1AA9 mov eax, esp
            W32(c.esp + 0x2Cu, c.esp);  // 001D1AAB mov [esp+0x2C], esp
            Push(c, c.ecx);  // 001D1AAF push ecx
            W32(c.eax, 0x0u);  // 001D1AB0 mov dword ptr [eax], 0x00
            c.eax = c.esp;  // 001D1AB6 mov eax, esp
            W32(c.esp + 0x30u, c.esp);  // 001D1AB8 mov [esp+0x30], esp
            W32(c.eax, c.esi);  // 001D1ABC mov [eax], esi
            CallAt(c, 0x001A0DC0, 0x001D1AC3);  // 001D1ABE call 0x001A0DC0
            c.esp = c.esp + 0x8u;  // 001D1AC3 add esp, 0x08
        }
        SetLow8(c.ebx, 0x1u);  // 001D1AC6 mov bl, 0x01
    }
    Push(c, c.esi);  // 001D1AC8 push esi
    CallAt(c, 0x0011DB20, 0x001D1ACE);  // 001D1AC9 call 0x0011DB20
    c.edi = c.eax;  // 001D1ACE mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D1AD0 add esp, 0x04
    if (c.edi == 0) {  // 001D1AD5 jnz 0x001D1ADC
        c.edi = 0x922E94u;  // 001D1AD7 mov edi, 0x922E94
    }
    Push(c, 0xBFC60F36u);  // 001D1ADC push 0xBFC60F36
    c.ecx = c.edi;  // 001D1AE1 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D1AE8);  // 001D1AE3 call 0x0011DB70
    if (c.eax == 0) {  // 001D1AEA jnz 0x001D1AFE
        c.eax = R32(0x922EB4u);  // 001D1AEC mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D1AF1 push eax
        Push(c, 0xBFC60F36u);  // 001D1AF2 push 0xBFC60F36
        c.ecx = c.edi;  // 001D1AF7 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D1AFE);  // 001D1AF9 call 0x0011EA10
    }
    Push(c, c.esi);  // 001D1AFE push esi
    W32(c.eax, 0x61u);  // 001D1AFF mov dword ptr [eax], 0x61
    CallAt(c, 0x0011DB20, 0x001D1B0A);  // 001D1B05 call 0x0011DB20
    c.edi = c.eax;  // 001D1B0A mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D1B0C add esp, 0x04
    if (c.edi == 0) {  // 001D1B11 jnz 0x001D1B18
        c.edi = 0x922E94u;  // 001D1B13 mov edi, 0x922E94
    }
    Push(c, 0x175567A8u);  // 001D1B18 push 0x175567A8
    c.ecx = c.edi;  // 001D1B1D mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D1B24);  // 001D1B1F call 0x0011DB70
    if (c.eax == 0) {  // 001D1B26 jnz 0x001D1B3A
        c.eax = R32(0x922EB4u);  // 001D1B28 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D1B2D push eax
        Push(c, 0x175567A8u);  // 001D1B2E push 0x175567A8
        c.ecx = c.edi;  // 001D1B33 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D1B3A);  // 001D1B35 call 0x0011EA10
    }
    Push(c, c.esi);  // 001D1B3A push esi
    W32(c.eax, 0x38948440u);  // 001D1B3B mov dword ptr [eax], 0x38948440
    CallAt(c, 0x0011DB20, 0x001D1B46);  // 001D1B41 call 0x0011DB20
    c.edi = c.eax;  // 001D1B46 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D1B48 add esp, 0x04
    if (c.edi == 0) {  // 001D1B4D jnz 0x001D1B54
        c.edi = 0x922E94u;  // 001D1B4F mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001D1B54 push 0xCCEE5C1
    c.ecx = c.edi;  // 001D1B59 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D1B60);  // 001D1B5B call 0x0011DB70
    if (c.eax == 0) {  // 001D1B62 jnz 0x001D1B76
        c.eax = R32(0x922EB4u);  // 001D1B64 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D1B69 push eax
        Push(c, 0xCCEE5C1u);  // 001D1B6A push 0xCCEE5C1
        c.ecx = c.edi;  // 001D1B6F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D1B76);  // 001D1B71 call 0x0011EA10
    }
    Push(c, 0x3F000000u);  // 001D1B76 push 0x3F000000
    Push(c, c.esi);  // 001D1B7B push esi
    W32(c.eax, 0x385D90u);  // 001D1B7C mov dword ptr [eax], 0x385D90
    CallAt(c, R32(0x9226B4u), 0x001D1B88);  // 001D1B82 call [0x009226B4]
    Push(c, 0x70B89A4u);  // 001D1B88 push 0x70B89A4
    Push(c, c.esi);  // 001D1B8D push esi
    CallAt(c, R32(0x922DC4u), 0x001D1B94);  // 001D1B8E call [0x00922DC4]
    c.eax = R32(0x8CF27Cu);  // 001D1B94 mov eax, [0x008CF27C]
    LoadSS(c, 0, R32(0x83EB24u));  // 001D1B99 movss xmm0, dword ptr [0x0083EB24]
    c.esp = c.esp + 0x10u;  // 001D1BA1 add esp, 0x10
    Push(c, c.eax);  // 001D1BA4 push eax
    Push(c, c.ecx);  // 001D1BA5 push ecx
    c.eax = c.esp;  // 001D1BA6 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001D1BA8 mov [esp+0x30], esp
    Push(c, c.ecx);  // 001D1BAC push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001D1BAD movss [eax], xmm0
    c.eax = c.esp;  // 001D1BB1 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001D1BB3 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 001D1BB7 mov [eax], esi
    CallAt(c, 0x001C99F0, 0x001D1BBE);  // 001D1BB9 call 0x001C99F0
    Push(c, c.esi);  // 001D1BBE push esi
    CallAt(c, 0x0011DB20, 0x001D1BC4);  // 001D1BBF call 0x0011DB20
    c.edi = c.eax;  // 001D1BC4 mov edi, eax
    c.esp = c.esp + 0x10u;  // 001D1BC6 add esp, 0x10
    if (c.edi == 0) {  // 001D1BCB jnz 0x001D1BD2
        c.edi = 0x922E94u;  // 001D1BCD mov edi, 0x922E94
    }
    Push(c, 0x602384D4u);  // 001D1BD2 push 0x602384D4
    c.ecx = c.edi;  // 001D1BD7 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D1BDE);  // 001D1BD9 call 0x0011DB70
    if (c.eax == 0) {  // 001D1BE0 jnz 0x001D1BFD
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 001D1BE2 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x28u, uint8_t((c.ecx & 0xFF)));  // 001D1BE8 mov byte ptr [esp+0x28], cl
        c.edx = R32(c.esp + 0x28u);  // 001D1BEC mov edx, [esp+0x28]
        Push(c, c.edx);  // 001D1BF0 push edx
        Push(c, 0x602384D4u);  // 001D1BF1 push 0x602384D4
        c.ecx = c.edi;  // 001D1BF6 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D1BFD);  // 001D1BF8 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_001D1CB3;  // 001D1C00 jz 0x001D1CB3
    Push(c, 0x64u);  // 001D1C06 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001D1C0E);  // 001D1C08 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001D1C0E add esp, 0x04
    Push(c, c.ecx);  // 001D1C11 push ecx
    ua = c.eax; ub = 0x5Au;
    c.eax = c.esp;  // 001D1C15 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001D1C17 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001D1C1B mov [eax], esi
    if (int32_t(ua) < int32_t(ub)) {  // 001D1C1D jnl 0x001D1C48
        CallAt(c, 0x00196C70, 0x001D1C24);  // 001D1C1F call 0x00196C70
        c.eax = R32(c.eax);  // 001D1C24 mov eax, [eax]
        c.edx = R32(0x8CD7DCu);  // 001D1C26 mov edx, [0x008CD7DC]
        Push(c, 0x1u);  // 001D1C2C push 0x01
        c.ecx = c.eax;  // 001D1C2E mov ecx, eax
        Push(c, c.ecx);  // 001D1C30 push ecx
        Push(c, 0x3DCCCCCDu);  // 001D1C31 push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001D1C36 push 0x3F800000
        W32(c.esp + 0x38u, c.eax);  // 001D1C3B mov [esp+0x38], eax
        c.eax = R32(0x8CD8B4u);  // 001D1C3F mov eax, [0x008CD8B4]
        Push(c, c.edx);  // 001D1C44 push edx
        Push(c, c.eax);  // 001D1C45 push eax
        goto loc_001D1C6F;  // 001D1C46 jmp 0x001D1C6F
    }
    CallAt(c, 0x00196C70, 0x001D1C4D);  // 001D1C48 call 0x00196C70
    c.ecx = R32(c.eax);  // 001D1C4D mov ecx, [eax]
    c.eax = R32(0x8CD7DCu);  // 001D1C4F mov eax, [0x008CD7DC]
    Push(c, 0x1u);  // 001D1C54 push 0x01
    c.edx = c.ecx;  // 001D1C56 mov edx, ecx
    Push(c, c.edx);  // 001D1C58 push edx
    Push(c, 0x3DCCCCCDu);  // 001D1C59 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D1C5E push 0x3F800000
    W32(c.esp + 0x38u, c.ecx);  // 001D1C63 mov [esp+0x38], ecx
    c.ecx = R32(0x8CD854u);  // 001D1C67 mov ecx, [0x008CD854]
    Push(c, c.eax);  // 001D1C6D push eax
    Push(c, c.ecx);  // 001D1C6E push ecx
loc_001D1C6F:
    Push(c, 0x9A7145F5u);  // 001D1C6F push 0x9A7145F5
    Push(c, c.esi);  // 001D1C74 push esi
    CallAt(c, R32(0x9225E4u), 0x001D1C7B);  // 001D1C75 call [0x009225E4]
    c.esp = c.esp + 0x24u;  // 001D1C7B add esp, 0x24
    Push(c, c.ecx);  // 001D1C7E push ecx
    c.ecx = c.esp;  // 001D1C7F mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001D1C81 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 001D1C85 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D1C8F);  // 001D1C8A call 0x0011D5E0
    Push(c, 0x0u);  // 001D1C8F push 0x00
    c.eax = 0x9A7145F5u;  // 001D1C91 mov eax, 0x9A7145F5
    Push(c, c.eax);  // 001D1C96 push eax
    Push(c, c.ecx);  // 001D1C97 push ecx
    c.eax = c.esp;  // 001D1C98 mov eax, esp
    c.edx = c.esp + 0x34u;  // 001D1C9A lea edx, [esp+0x34]
    W32(c.esp + 0x38u, c.esp);  // 001D1C9E mov [esp+0x38], esp
    Push(c, c.edx);  // 001D1CA2 push edx
    W32(c.eax, c.esi);  // 001D1CA3 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D1CAA);  // 001D1CA5 call 0x001ADA20
    c.ecx = c.esp + 0x38u;  // 001D1CAA lea ecx, [esp+0x38]
    goto loc_001D213D;  // 001D1CAE jmp 0x001D213D
loc_001D1CB3:
    Push(c, c.ecx);  // 001D1CB3 push ecx
    c.eax = c.esp;  // 001D1CB4 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D1CB6 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D1CBA mov [eax], esi
    c.eax = c.esp + 0x2Cu;  // 001D1CBC lea eax, [esp+0x2C]
    Push(c, c.eax);  // 001D1CC0 push eax
    CallAt(c, 0x001A1510, 0x001D1CC6);  // 001D1CC1 call 0x001A1510
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001D1CC6 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001D1CC8 add esp, 0x08
    ua = (c.ecx & 0xFF);
    Push(c, c.ecx);  // 001D1CCD push ecx
    c.eax = c.esp;  // 001D1CCE mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D1CD0 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D1CD4 mov [eax], esi
    if (ua == 0) goto loc_001D1FA4;  // 001D1CD6 jz 0x001D1FA4
    CallAt(c, 0x00190070, 0x001D1CE1);  // 001D1CDC call 0x00190070
    c.ecx = R32(c.eax);  // 001D1CE1 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001D1CE3 add esp, 0x04
    if (c.ecx != 0xC028584Cu) goto loc_001D1D75;  // 001D1CEC jnz 0x001D1D75
    if ((c.ebx & 0xFF) != 0) goto loc_001D1D75;  // 001D1CF4 jnz 0x001D1D75
    Push(c, c.ecx);  // 001D1CF6 push ecx
    c.eax = c.esp;  // 001D1CF7 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D1CF9 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D1CFD mov [eax], esi
    CallAt(c, 0x00196C70, 0x001D1D04);  // 001D1CFF call 0x00196C70
    c.ecx = R32(c.eax);  // 001D1D04 mov ecx, [eax]
    c.eax = R32(0x8CD7DCu);  // 001D1D06 mov eax, [0x008CD7DC]
    c.edx = c.ecx;  // 001D1D0B mov edx, ecx
    Push(c, c.edx);  // 001D1D0D push edx
    Push(c, 0x3DCCCCCDu);  // 001D1D0E push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D1D13 push 0x3F800000
    Push(c, c.eax);  // 001D1D18 push eax
    W32(c.esp + 0x3Cu, c.ecx);  // 001D1D19 mov [esp+0x3C], ecx
    c.ecx = R32(0x8CD884u);  // 001D1D1D mov ecx, [0x008CD884]
    Push(c, c.ecx);  // 001D1D23 push ecx
    c.edx = c.esp + 0x24u;  // 001D1D24 lea edx, [esp+0x24]
    Push(c, c.edx);  // 001D1D28 push edx
    c.eax = c.esp + 0x40u;  // 001D1D29 lea eax, [esp+0x40]
    Push(c, c.eax);  // 001D1D2D push eax
    W32(c.esp + 0x2Cu, 0x9B0142C5u);  // 001D1D2E mov dword ptr [esp+0x2C], 0x9B0142C5
    CallAt(c, 0x0011A460, 0x001D1D3B);  // 001D1D36 call 0x0011A460
    c.esp = c.esp + 0x1Cu;  // 001D1D3B add esp, 0x1C
    c.ecx = c.esp;  // 001D1D3E mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001D1D40 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 001D1D44 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D1D4E);  // 001D1D49 call 0x0011D5E0
    Push(c, 0x0u);  // 001D1D4E push 0x00
    c.eax = 0x9B0142C5u;  // 001D1D50 mov eax, 0x9B0142C5
    Push(c, c.eax);  // 001D1D55 push eax
    Push(c, c.ecx);  // 001D1D56 push ecx
    c.eax = c.esp;  // 001D1D57 mov eax, esp
    c.ecx = c.esp + 0x34u;  // 001D1D59 lea ecx, [esp+0x34]
    W32(c.esp + 0x38u, c.esp);  // 001D1D5D mov [esp+0x38], esp
    Push(c, c.ecx);  // 001D1D61 push ecx
    W32(c.eax, c.esi);  // 001D1D62 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D1D69);  // 001D1D64 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001D1D69 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 001D1D6C lea ecx, [esp+0x24]
    CallAt(c, 0x0011D640, 0x001D1D75);  // 001D1D70 call 0x0011D640
loc_001D1D75:
    Push(c, c.ecx);  // 001D1D75 push ecx
    c.eax = c.esp;  // 001D1D76 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001D1D78 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001D1D7C mov [eax], esi
    CallAt(c, 0x00190070, 0x001D1D83);  // 001D1D7E call 0x00190070
    Push(c, 0x1u);  // 001D1D83 push 0x01
    Push(c, 0x3F800000u);  // 001D1D85 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001D1D8A push 0x3DCCCCCD
    W32(c.eax, 0x6279A34u);  // 001D1D8F mov dword ptr [eax], 0x6279A34
    c.edx = R32(0x8CD7DCu);  // 001D1D95 mov edx, [0x008CD7DC]
    c.eax = R32(0x8CE418u);  // 001D1D9B mov eax, [0x008CE418]
    Push(c, 0x3F800000u);  // 001D1DA0 push 0x3F800000
    Push(c, c.edx);  // 001D1DA5 push edx
    Push(c, c.eax);  // 001D1DA6 push eax
    Push(c, 0x9A7145F5u);  // 001D1DA7 push 0x9A7145F5
    Push(c, c.esi);  // 001D1DAC push esi
    CallAt(c, R32(0x9225E4u), 0x001D1DB3);  // 001D1DAD call [0x009225E4]
    Push(c, 0x40800000u);  // 001D1DB3 push 0x40800000
    CallAt(c, R32(0x922230u), 0x001D1DBE);  // 001D1DB8 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001D1DBE fadd [0x0083EBA8]
    FstpF(c, c.esp + 0x4Cu);  // 001D1DC4 fstp [esp+0x4C]
    c.ecx = R32(c.esp + 0x4Cu);  // 001D1DC8 mov ecx, [esp+0x4C]
    Push(c, c.ecx);  // 001D1DCC push ecx
    CallAt(c, 0x0011E4F0, 0x001D1DD2);  // 001D1DCD call 0x0011E4F0
    Push(c, 0x64u);  // 001D1DD2 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001D1DDA);  // 001D1DD4 call [0x0092222C]
    c.edx = 0u;  // 001D1DDA xor edx, edx
    c.esp = c.esp + 0x30u;  // 001D1DDC add esp, 0x30
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(0x32u)) ? 1u : 0u);  // 001D1DE2 setl dl
    Push(c, c.ecx);  // 001D1DE5 push ecx
    c.eax = c.edx;  // 001D1DE6 mov eax, edx
    ua = c.eax;
    c.eax = c.esp;  // 001D1DEA mov eax, esp
    W32(c.eax, c.esi);  // 001D1DEC mov [eax], esi
    if (ua != 0) {  // 001D1DEE jz 0x001D1F36
        W32(c.esp + 0x2Cu, c.esp);  // 001D1DF4 mov [esp+0x2C], esp
        CallAt(c, 0x00196C70, 0x001D1DFD);  // 001D1DF8 call 0x00196C70
        c.eax = R32(c.eax);  // 001D1DFD mov eax, [eax]
        c.edx = R32(0x8CD7DCu);  // 001D1DFF mov edx, [0x008CD7DC]
        Push(c, 0x1u);  // 001D1E05 push 0x01
        c.ecx = c.eax;  // 001D1E07 mov ecx, eax
        Push(c, c.ecx);  // 001D1E09 push ecx
        Push(c, 0x3DCCCCCDu);  // 001D1E0A push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001D1E0F push 0x3F800000
        Push(c, c.edx);  // 001D1E14 push edx
        W32(c.esp + 0x40u, c.eax);  // 001D1E15 mov [esp+0x40], eax
        c.eax = R32(0x8CDD88u);  // 001D1E19 mov eax, [0x008CDD88]
        Push(c, c.eax);  // 001D1E1E push eax
        Push(c, 0x9A7145F5u);  // 001D1E1F push 0x9A7145F5
        Push(c, c.esi);  // 001D1E24 push esi
        CallAt(c, R32(0x9225E4u), 0x001D1E2B);  // 001D1E25 call [0x009225E4]
        c.esp = c.esp + 0x20u;  // 001D1E2B add esp, 0x20
        c.ecx = c.esp;  // 001D1E2E mov ecx, esp
        W32(c.esp + 0x2Cu, c.esp);  // 001D1E30 mov [esp+0x2C], esp
        Push(c, 0x922E90u);  // 001D1E34 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x001D1E3E);  // 001D1E39 call 0x0011D5E0
        Push(c, 0x0u);  // 001D1E3E push 0x00
        c.eax = 0x9A7145F5u;  // 001D1E40 mov eax, 0x9A7145F5
        Push(c, c.eax);  // 001D1E45 push eax
        Push(c, c.ecx);  // 001D1E46 push ecx
        c.eax = c.esp;  // 001D1E47 mov eax, esp
        c.ecx = c.esp + 0x38u;  // 001D1E49 lea ecx, [esp+0x38]
        W32(c.esp + 0x1Cu, c.esp);  // 001D1E4D mov [esp+0x1C], esp
        Push(c, c.ecx);  // 001D1E51 push ecx
        W32(c.eax, c.esi);  // 001D1E52 mov [eax], esi
        CallAt(c, 0x001ADA20, 0x001D1E59);  // 001D1E54 call 0x001ADA20
        c.esp = c.esp + 0x14u;  // 001D1E59 add esp, 0x14
        c.ecx = c.esp + 0x28u;  // 001D1E5C lea ecx, [esp+0x28]
        CallAt(c, 0x0011D640, 0x001D1E65);  // 001D1E60 call 0x0011D640
        Push(c, c.ecx);  // 001D1E65 push ecx
        c.eax = c.esp;  // 001D1E66 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 001D1E68 mov [esp+0x2C], esp
        W32(c.eax, c.esi);  // 001D1E6C mov [eax], esi
        CallAt(c, 0x00196C70, 0x001D1E73);  // 001D1E6E call 0x00196C70
        c.edx = R32(c.eax);  // 001D1E73 mov edx, [eax]
        c.ecx = R32(0x8CD7DCu);  // 001D1E75 mov ecx, [0x008CD7DC]
        Push(c, 0x1u);  // 001D1E7B push 0x01
        c.eax = c.edx;  // 001D1E7D mov eax, edx
        Push(c, c.eax);  // 001D1E7F push eax
        Push(c, 0x3DCCCCCDu);  // 001D1E80 push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001D1E85 push 0x3F800000
        Push(c, c.ecx);  // 001D1E8A push ecx
        W32(c.esp + 0x40u, c.edx);  // 001D1E8B mov [esp+0x40], edx
        c.edx = R32(0x8CDD40u);  // 001D1E8F mov edx, [0x008CDD40]
        Push(c, c.edx);  // 001D1E95 push edx
        Push(c, 0x9A7145F5u);  // 001D1E96 push 0x9A7145F5
        Push(c, c.esi);  // 001D1E9B push esi
        CallAt(c, R32(0x9225E4u), 0x001D1EA2);  // 001D1E9C call [0x009225E4]
        Push(c, 0x3F800000u);  // 001D1EA2 push 0x3F800000
        CallAt(c, R32(0x922230u), 0x001D1EAD);  // 001D1EA7 call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001D1EAD fadd [0x0083EBA8]
        FstpF(c, c.esp + 0x4Cu);  // 001D1EB3 fstp [esp+0x4C]
        c.eax = R32(c.esp + 0x4Cu);  // 001D1EB7 mov eax, [esp+0x4C]
        Push(c, c.eax);  // 001D1EBB push eax
        CallAt(c, 0x0011E4F0, 0x001D1EC1);  // 001D1EBC call 0x0011E4F0
        c.esp = c.esp + 0x28u;  // 001D1EC1 add esp, 0x28
        c.eax = c.esp;  // 001D1EC4 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 001D1EC6 mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 001D1ECA mov [eax], esi
        CallAt(c, 0x00196C70, 0x001D1ED1);  // 001D1ECC call 0x00196C70
        c.ecx = R32(c.eax);  // 001D1ED1 mov ecx, [eax]
        c.eax = R32(0x8CD7DCu);  // 001D1ED3 mov eax, [0x008CD7DC]
        Push(c, 0x1u);  // 001D1ED8 push 0x01
        c.edx = c.ecx;  // 001D1EDA mov edx, ecx
        Push(c, c.edx);  // 001D1EDC push edx
        Push(c, 0x3DCCCCCDu);  // 001D1EDD push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001D1EE2 push 0x3F800000
        Push(c, c.eax);  // 001D1EE7 push eax
        W32(c.esp + 0x3Cu, c.ecx);  // 001D1EE8 mov [esp+0x3C], ecx
        c.ecx = R32(0x8CDCF8u);  // 001D1EEC mov ecx, [0x008CDCF8]
        Push(c, c.ecx);  // 001D1EF2 push ecx
        Push(c, 0x9A7145F5u);  // 001D1EF3 push 0x9A7145F5
        Push(c, c.esi);  // 001D1EF8 push esi
        CallAt(c, R32(0x9225E4u), 0x001D1EFF);  // 001D1EF9 call [0x009225E4]
        c.esp = c.esp + 0x20u;  // 001D1EFF add esp, 0x20
        c.ecx = c.esp;  // 001D1F02 mov ecx, esp
        W32(c.esp + 0x28u, c.esp);  // 001D1F04 mov [esp+0x28], esp
        Push(c, 0x922E90u);  // 001D1F08 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x001D1F12);  // 001D1F0D call 0x0011D5E0
        Push(c, 0x0u);  // 001D1F12 push 0x00
        c.eax = 0x9A7145F5u;  // 001D1F14 mov eax, 0x9A7145F5
        Push(c, c.eax);  // 001D1F19 push eax
        Push(c, c.ecx);  // 001D1F1A push ecx
        c.eax = c.esp;  // 001D1F1B mov eax, esp
        c.edx = c.esp + 0x34u;  // 001D1F1D lea edx, [esp+0x34]
        W32(c.esp + 0x38u, c.esp);  // 001D1F21 mov [esp+0x38], esp
        Push(c, c.edx);  // 001D1F25 push edx
        W32(c.eax, c.esi);  // 001D1F26 mov [eax], esi
        CallAt(c, 0x001ADA20, 0x001D1F2D);  // 001D1F28 call 0x001ADA20
        c.ecx = c.esp + 0x38u;  // 001D1F2D lea ecx, [esp+0x38]
        goto loc_001D213D;  // 001D1F31 jmp 0x001D213D
    }
    W32(c.esp + 0x28u, c.esp);  // 001D1F36 mov [esp+0x28], esp
    CallAt(c, 0x00196C70, 0x001D1F3F);  // 001D1F3A call 0x00196C70
    c.eax = R32(c.eax);  // 001D1F3F mov eax, [eax]
    c.edx = R32(0x8CD7DCu);  // 001D1F41 mov edx, [0x008CD7DC]
    Push(c, 0x1u);  // 001D1F47 push 0x01
    c.ecx = c.eax;  // 001D1F49 mov ecx, eax
    Push(c, c.ecx);  // 001D1F4B push ecx
    Push(c, 0x3DCCCCCDu);  // 001D1F4C push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D1F51 push 0x3F800000
    Push(c, c.edx);  // 001D1F56 push edx
    W32(c.esp + 0x3Cu, c.eax);  // 001D1F57 mov [esp+0x3C], eax
    c.eax = R32(0x8CE400u);  // 001D1F5B mov eax, [0x008CE400]
    Push(c, c.eax);  // 001D1F60 push eax
    Push(c, 0x9A7145F5u);  // 001D1F61 push 0x9A7145F5
    Push(c, c.esi);  // 001D1F66 push esi
    CallAt(c, R32(0x9225E4u), 0x001D1F6D);  // 001D1F67 call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 001D1F6D add esp, 0x20
    c.ecx = c.esp;  // 001D1F70 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001D1F72 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 001D1F76 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D1F80);  // 001D1F7B call 0x0011D5E0
    Push(c, 0x0u);  // 001D1F80 push 0x00
    c.eax = 0x9A7145F5u;  // 001D1F82 mov eax, 0x9A7145F5
    Push(c, c.eax);  // 001D1F87 push eax
    Push(c, c.ecx);  // 001D1F88 push ecx
    c.eax = c.esp;  // 001D1F89 mov eax, esp
    c.ecx = c.esp + 0x34u;  // 001D1F8B lea ecx, [esp+0x34]
    W32(c.esp + 0x38u, c.esp);  // 001D1F8F mov [esp+0x38], esp
    Push(c, c.ecx);  // 001D1F93 push ecx
    W32(c.eax, c.esi);  // 001D1F94 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D1F9B);  // 001D1F96 call 0x001ADA20
    c.ecx = c.esp + 0x38u;  // 001D1F9B lea ecx, [esp+0x38]
    goto loc_001D213D;  // 001D1F9F jmp 0x001D213D
loc_001D1FA4:
    CallAt(c, 0x00190070, 0x001D1FA9);  // 001D1FA4 call 0x00190070
    c.ecx = R32(c.eax);  // 001D1FA9 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001D1FAB add esp, 0x04
    if (c.ecx == 0xC028584Cu) {  // 001D1FB4 jnz 0x001D1FBE
        if ((c.ebx & 0xFF) == 0) goto loc_001D204C;  // 001D1FB8 jz 0x001D204C
    }
    Push(c, c.ecx);  // 001D1FBE push ecx
    c.eax = c.esp;  // 001D1FBF mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D1FC1 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D1FC5 mov [eax], esi
    CallAt(c, 0x00196C70, 0x001D1FCC);  // 001D1FC7 call 0x00196C70
    c.edx = R32(c.eax);  // 001D1FCC mov edx, [eax]
    c.ecx = R32(0x8CD7DCu);  // 001D1FCE mov ecx, [0x008CD7DC]
    Push(c, 0x1u);  // 001D1FD4 push 0x01
    c.eax = c.edx;  // 001D1FD6 mov eax, edx
    Push(c, c.eax);  // 001D1FD8 push eax
    Push(c, 0x3DCCCCCDu);  // 001D1FD9 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D1FDE push 0x3F800000
    Push(c, c.ecx);  // 001D1FE3 push ecx
    W32(c.esp + 0x40u, c.edx);  // 001D1FE4 mov [esp+0x40], edx
    c.edx = R32(0x8CD86Cu);  // 001D1FE8 mov edx, [0x008CD86C]
    Push(c, c.edx);  // 001D1FEE push edx
    Push(c, 0x9B0142C5u);  // 001D1FEF push 0x9B0142C5
    Push(c, c.esi);  // 001D1FF4 push esi
    CallAt(c, R32(0x9225E4u), 0x001D1FFB);  // 001D1FF5 call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 001D1FFB add esp, 0x20
    c.ecx = c.esp;  // 001D1FFE mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D2000 mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 001D2004 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D200E);  // 001D2009 call 0x0011D5E0
    Push(c, 0x0u);  // 001D200E push 0x00
    c.eax = 0x9B0142C5u;  // 001D2010 mov eax, 0x9B0142C5
    Push(c, c.eax);  // 001D2015 push eax
    Push(c, c.ecx);  // 001D2016 push ecx
    c.eax = c.esp;  // 001D2017 mov eax, esp
    W32(c.eax, c.esi);  // 001D2019 mov [eax], esi
    c.eax = c.esp + 0x38u;  // 001D201B lea eax, [esp+0x38]
    W32(c.esp + 0x1Cu, c.esp);  // 001D201F mov [esp+0x1C], esp
    Push(c, c.eax);  // 001D2023 push eax
    CallAt(c, 0x001ADA20, 0x001D2029);  // 001D2024 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001D2029 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 001D202C lea ecx, [esp+0x28]
    CallAt(c, 0x0011D640, 0x001D2035);  // 001D2030 call 0x0011D640
    Push(c, c.ecx);  // 001D2035 push ecx
    c.eax = c.esp;  // 001D2036 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D2038 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D203C mov [eax], esi
    CallAt(c, 0x00190070, 0x001D2043);  // 001D203E call 0x00190070
    c.esp = c.esp + 0x4u;  // 001D2043 add esp, 0x04
    W32(c.eax, 0xC028584Cu);  // 001D2046 mov dword ptr [eax], 0xC028584C
loc_001D204C:
    Push(c, 0x64u);  // 001D204C push 0x64
    CallAt(c, R32(0x92222Cu), 0x001D2054);  // 001D204E call [0x0092222C]
    c.ecx = 0u;  // 001D2054 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 001D2056 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x3Cu)) ? 1u : 0u);  // 001D205C setl cl
    ua = c.ecx;
    Push(c, c.ecx);  // 001D2061 push ecx
    if (ua != 0) {  // 001D2062 jz 0x001D20A4
        c.eax = c.esp;  // 001D2064 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 001D2066 mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 001D206A mov [eax], esi
        CallAt(c, 0x00196C70, 0x001D2071);  // 001D206C call 0x00196C70
        c.ecx = R32(c.eax);  // 001D2071 mov ecx, [eax]
        c.eax = R32(0x8CD7DCu);  // 001D2073 mov eax, [0x008CD7DC]
        Push(c, 0x1u);  // 001D2078 push 0x01
        c.edx = c.ecx;  // 001D207A mov edx, ecx
        Push(c, c.edx);  // 001D207C push edx
        Push(c, 0x3DCCCCCDu);  // 001D207D push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001D2082 push 0x3F800000
        Push(c, c.eax);  // 001D2087 push eax
        W32(c.esp + 0x3Cu, c.ecx);  // 001D2088 mov [esp+0x3C], ecx
        c.ecx = R32(0x8CD8B4u);  // 001D208C mov ecx, [0x008CD8B4]
        Push(c, c.ecx);  // 001D2092 push ecx
        Push(c, 0x9A7145F5u);  // 001D2093 push 0x9A7145F5
        Push(c, c.esi);  // 001D2098 push esi
        CallAt(c, R32(0x9225E4u), 0x001D209F);  // 001D2099 call [0x009225E4]
        c.esp = c.esp + 0x24u;  // 001D209F add esp, 0x24
        goto loc_001D210D;  // 001D20A2 jmp 0x001D210D
    }
    c.edx = 0u;  // 001D20A4 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(0x5Au)) ? 1u : 0u);  // 001D20A9 setl dl
    W32(c.esp + 0x2Cu, c.esp);  // 001D20AC mov [esp+0x2C], esp
    c.eax = c.edx;  // 001D20B0 mov eax, edx
    ua = c.eax;
    c.eax = c.esp;  // 001D20B4 mov eax, esp
    W32(c.eax, c.esi);  // 001D20B6 mov [eax], esi
    if (ua != 0) {  // 001D20B8 jz 0x001D20CC
        CallAt(c, 0x00196C70, 0x001D20BF);  // 001D20BA call 0x00196C70
        c.eax = R32(c.eax);  // 001D20BF mov eax, [eax]
        W32(c.esp + 0x2Cu, c.eax);  // 001D20C1 mov [esp+0x2C], eax
        c.eax = R32(0x8CD854u);  // 001D20C5 mov eax, [0x008CD854]
        goto loc_001D20DC;  // 001D20CA jmp 0x001D20DC
    }
    CallAt(c, 0x00196C70, 0x001D20D1);  // 001D20CC call 0x00196C70
    c.eax = R32(c.eax);  // 001D20D1 mov eax, [eax]
    W32(c.esp + 0x2Cu, c.eax);  // 001D20D3 mov [esp+0x2C], eax
    c.eax = R32(0x8CD89Cu);  // 001D20D7 mov eax, [0x008CD89C]
loc_001D20DC:
    c.ecx = R32(c.esp + 0x2Cu);  // 001D20DC mov ecx, [esp+0x2C]
    c.edx = R32(0x8CD7DCu);  // 001D20E0 mov edx, [0x008CD7DC]
    Push(c, c.ecx);  // 001D20E6 push ecx
    Push(c, 0x3DCCCCCDu);  // 001D20E7 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D20EC push 0x3F800000
    Push(c, c.edx);  // 001D20F1 push edx
    Push(c, c.eax);  // 001D20F2 push eax
    c.ecx = c.esp + 0x24u;  // 001D20F3 lea ecx, [esp+0x24]
    c.edx = c.esp + 0x3Cu;  // 001D20F7 lea edx, [esp+0x3C]
    Push(c, c.ecx);  // 001D20FB push ecx
    Push(c, c.edx);  // 001D20FC push edx
    W32(c.esp + 0x2Cu, 0x9A7145F5u);  // 001D20FD mov dword ptr [esp+0x2C], 0x9A7145F5
    CallAt(c, 0x0011A460, 0x001D210A);  // 001D2105 call 0x0011A460
    c.esp = c.esp + 0x20u;  // 001D210A add esp, 0x20
loc_001D210D:
    Push(c, c.ecx);  // 001D210D push ecx
    c.ecx = c.esp;  // 001D210E mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001D2110 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 001D2114 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D211E);  // 001D2119 call 0x0011D5E0
    Push(c, 0x0u);  // 001D211E push 0x00
    c.eax = 0x9A7145F5u;  // 001D2120 mov eax, 0x9A7145F5
    Push(c, c.eax);  // 001D2125 push eax
    Push(c, c.ecx);  // 001D2126 push ecx
    c.eax = c.esp;  // 001D2127 mov eax, esp
    W32(c.eax, c.esi);  // 001D2129 mov [eax], esi
    c.eax = c.esp + 0x20u;  // 001D212B lea eax, [esp+0x20]
    W32(c.esp + 0x34u, c.esp);  // 001D212F mov [esp+0x34], esp
    Push(c, c.eax);  // 001D2133 push eax
    CallAt(c, 0x001ADA20, 0x001D2139);  // 001D2134 call 0x001ADA20
    c.ecx = c.esp + 0x24u;  // 001D2139 lea ecx, [esp+0x24]
loc_001D213D:
    c.esp = c.esp + 0x14u;  // 001D213D add esp, 0x14
    CallAt(c, 0x0011D640, 0x001D2145);  // 001D2140 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 001D2145 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 001D2149 pop edi
    c.esi = Pop(c);  // 001D214A pop esi
    W32(c.fs_base, c.ecx);  // 001D214B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001D2152 pop ebx
    c.esp = c.esp + 0x14u;  // 001D2153 add esp, 0x14
    return Ret(c);  // 001D2156 ret
}

// BroScr_CornerRun2AlertRight (001CF8B0): the arrival at a right corner standing, first set of anims: the stop anim, the fields and pose set, a reload, then the anims for hiding, looking or staying alert, by chance, combat and suppression
void BroScr_CornerRun2AlertRight(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001CF8B0 push 0xFFFFFFFF
    Push(c, 0x371825u);  // 001CF8B2 push 0x371825
    c.eax = R32(c.fs_base);  // 001CF8B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001CF8BD push eax
    W32(c.fs_base, c.esp);  // 001CF8BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 001CF8C5 sub esp, 0x08
    Push(c, c.ebx);  // 001CF8C8 push ebx
    Push(c, c.esi);  // 001CF8C9 push esi
    Push(c, c.edi);  // 001CF8CA push edi
    Push(c, 0x83ADFCu);  // 001CF8CB push 0x83ADFC
    c.ecx = c.esp + 0x10u;  // 001CF8D0 lea ecx, [esp+0x10]
    SetLow8(c.ebx, 0u);  // 001CF8D4 xor bl, bl
    CallAt(c, 0x0011EB50, 0x001CF8DB);  // 001CF8D6 call 0x0011EB50
    c.eax = R32(c.esp + 0x28u);  // 001CF8DB mov eax, [esp+0x28]
    c.esi = R32(c.esp + 0x24u);  // 001CF8DF mov esi, [esp+0x24]
    W32(c.esp + 0x28u, c.eax);  // 001CF8E3 mov [esp+0x28], eax
    x87_push(c, double(F(c.esp + 0x28u)));  // 001CF8E7 fld [esp+0x28]
    { uint32_t ea = (uint32_t)(0x83EB60u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001CF8EB fadd [0x0083EB60]
    Push(c, 0x0u);  // 001CF8F1 push 0x00
    c.edx = c.esp + 0x10u;  // 001CF8F3 lea edx, [esp+0x10]
    W32(c.esp + 0x20u, 0x0u);  // 001CF8F7 mov dword ptr [esp+0x20], 0x00
    FstpF(c, c.esp + 0x2Cu);  // 001CF8FF fstp [esp+0x2C]
    c.ecx = R32(c.esp + 0x2Cu);  // 001CF903 mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 001CF907 push ecx
    Push(c, c.edx);  // 001CF908 push edx
    Push(c, c.esi);  // 001CF909 push esi
    CallAt(c, R32(0x922740u), 0x001CF910);  // 001CF90A call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001CF910 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 001CF913 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 001CF917 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001CF924);  // 001CF91F call 0x0011D640
    Push(c, c.esi);  // 001CF924 push esi
    CallAt(c, 0x0011DB20, 0x001CF92A);  // 001CF925 call 0x0011DB20
    c.edi = c.eax;  // 001CF92A mov edi, eax
    c.esp = c.esp + 0x4u;  // 001CF92C add esp, 0x04
    if (c.edi == 0) {  // 001CF931 jnz 0x001CF938
        c.edi = 0x922E94u;  // 001CF933 mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001CF938 push 0xCCEE5C1
    c.ecx = c.edi;  // 001CF93D mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001CF944);  // 001CF93F call 0x0011DB70
    if (c.eax == 0) {  // 001CF946 jnz 0x001CF95A
        c.eax = R32(0x922EB4u);  // 001CF948 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001CF94D push eax
        Push(c, 0xCCEE5C1u);  // 001CF94E push 0xCCEE5C1
        c.ecx = c.edi;  // 001CF953 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001CF95A);  // 001CF955 call 0x0011EA10
    }
    if (R32(c.eax) != 0x385D90u) {  // 001CF960 jz 0x001CFA18
        Push(c, c.ecx);  // 001CF966 push ecx
        c.eax = c.esp;  // 001CF967 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 001CF969 mov [esp+0x2C], esp
        W32(c.eax, c.esi);  // 001CF96D mov [eax], esi
        CallAt(c, 0x00196C70, 0x001CF974);  // 001CF96F call 0x00196C70
        c.eax = R32(c.eax);  // 001CF974 mov eax, [eax]
        c.edx = R32(0x8CD7DCu);  // 001CF976 mov edx, [0x008CD7DC]
        Push(c, 0x1u);  // 001CF97C push 0x01
        c.ecx = c.eax;  // 001CF97E mov ecx, eax
        Push(c, c.ecx);  // 001CF980 push ecx
        Push(c, 0x3E800000u);  // 001CF981 push 0x3E800000
        Push(c, 0x3F800000u);  // 001CF986 push 0x3F800000
        Push(c, c.edx);  // 001CF98B push edx
        W32(c.esp + 0x40u, c.eax);  // 001CF98C mov [esp+0x40], eax
        c.eax = R32(0x8CDCECu);  // 001CF990 mov eax, [0x008CDCEC]
        Push(c, c.eax);  // 001CF995 push eax
        Push(c, 0x9A7145F5u);  // 001CF996 push 0x9A7145F5
        Push(c, c.esi);  // 001CF99B push esi
        CallAt(c, R32(0x9225E4u), 0x001CF9A2);  // 001CF99C call [0x009225E4]
        c.esp = c.esp + 0x20u;  // 001CF9A2 add esp, 0x20
        c.ecx = c.esp;  // 001CF9A5 mov ecx, esp
        W32(c.esp + 0x2Cu, c.esp);  // 001CF9A7 mov [esp+0x2C], esp
        Push(c, 0x922E90u);  // 001CF9AB push 0x922E90
        CallAt(c, 0x0011D5E0, 0x001CF9B5);  // 001CF9B0 call 0x0011D5E0
        Push(c, 0x0u);  // 001CF9B5 push 0x00
        c.eax = 0x9A7145F5u;  // 001CF9B7 mov eax, 0x9A7145F5
        Push(c, c.eax);  // 001CF9BC push eax
        Push(c, c.ecx);  // 001CF9BD push ecx
        c.eax = c.esp;  // 001CF9BE mov eax, esp
        c.ecx = c.esp + 0x38u;  // 001CF9C0 lea ecx, [esp+0x38]
        W32(c.esp + 0x1Cu, c.esp);  // 001CF9C4 mov [esp+0x1C], esp
        Push(c, c.ecx);  // 001CF9C8 push ecx
        W32(c.eax, c.esi);  // 001CF9C9 mov [eax], esi
        CallAt(c, 0x001ADA20, 0x001CF9D0);  // 001CF9CB call 0x001ADA20
        c.esp = c.esp + 0x14u;  // 001CF9D0 add esp, 0x14
        c.ecx = c.esp + 0x28u;  // 001CF9D3 lea ecx, [esp+0x28]
        CallAt(c, 0x0011D640, 0x001CF9DC);  // 001CF9D7 call 0x0011D640
        Push(c, c.ecx);  // 001CF9DC push ecx
        W32(c.esp + 0x2Cu, c.esp);  // 001CF9DD mov [esp+0x2C], esp
        c.eax = c.esp;  // 001CF9E1 mov eax, esp
        c.edx = c.esp + 0x2Cu;  // 001CF9E3 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 001CF9E7 push edx
        W32(c.eax, c.esi);  // 001CF9E8 mov [eax], esi
        CallAt(c, 0x001A1510, 0x001CF9EF);  // 001CF9EA call 0x001A1510
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001CF9EF mov cl, byte ptr [eax]
        c.esp = c.esp + 0x8u;  // 001CF9F1 add esp, 0x08
        if ((c.ecx & 0xFF) == 0) {  // 001CF9F6 jnz 0x001CFA16
            Push(c, c.ecx);  // 001CF9F8 push ecx
            c.eax = c.esp;  // 001CF9F9 mov eax, esp
            W32(c.esp + 0x2Cu, c.esp);  // 001CF9FB mov [esp+0x2C], esp
            Push(c, c.ecx);  // 001CF9FF push ecx
            W32(c.eax, 0x0u);  // 001CFA00 mov dword ptr [eax], 0x00
            c.eax = c.esp;  // 001CFA06 mov eax, esp
            W32(c.esp + 0x30u, c.esp);  // 001CFA08 mov [esp+0x30], esp
            W32(c.eax, c.esi);  // 001CFA0C mov [eax], esi
            CallAt(c, 0x001A0DC0, 0x001CFA13);  // 001CFA0E call 0x001A0DC0
            c.esp = c.esp + 0x8u;  // 001CFA13 add esp, 0x08
        }
        SetLow8(c.ebx, 0x1u);  // 001CFA16 mov bl, 0x01
    }
    Push(c, c.esi);  // 001CFA18 push esi
    CallAt(c, 0x0011DB20, 0x001CFA1E);  // 001CFA19 call 0x0011DB20
    c.edi = c.eax;  // 001CFA1E mov edi, eax
    c.esp = c.esp + 0x4u;  // 001CFA20 add esp, 0x04
    if (c.edi == 0) {  // 001CFA25 jnz 0x001CFA2C
        c.edi = 0x922E94u;  // 001CFA27 mov edi, 0x922E94
    }
    Push(c, 0xBFC60F36u);  // 001CFA2C push 0xBFC60F36
    c.ecx = c.edi;  // 001CFA31 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001CFA38);  // 001CFA33 call 0x0011DB70
    if (c.eax == 0) {  // 001CFA3A jnz 0x001CFA4E
        c.eax = R32(0x922EB4u);  // 001CFA3C mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001CFA41 push eax
        Push(c, 0xBFC60F36u);  // 001CFA42 push 0xBFC60F36
        c.ecx = c.edi;  // 001CFA47 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001CFA4E);  // 001CFA49 call 0x0011EA10
    }
    Push(c, c.esi);  // 001CFA4E push esi
    W32(c.eax, 0x61u);  // 001CFA4F mov dword ptr [eax], 0x61
    CallAt(c, 0x0011DB20, 0x001CFA5A);  // 001CFA55 call 0x0011DB20
    c.edi = c.eax;  // 001CFA5A mov edi, eax
    c.esp = c.esp + 0x4u;  // 001CFA5C add esp, 0x04
    if (c.edi == 0) {  // 001CFA61 jnz 0x001CFA68
        c.edi = 0x922E94u;  // 001CFA63 mov edi, 0x922E94
    }
    Push(c, 0x175567A8u);  // 001CFA68 push 0x175567A8
    c.ecx = c.edi;  // 001CFA6D mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001CFA74);  // 001CFA6F call 0x0011DB70
    if (c.eax == 0) {  // 001CFA76 jnz 0x001CFA8A
        c.eax = R32(0x922EB4u);  // 001CFA78 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001CFA7D push eax
        Push(c, 0x175567A8u);  // 001CFA7E push 0x175567A8
        c.ecx = c.edi;  // 001CFA83 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001CFA8A);  // 001CFA85 call 0x0011EA10
    }
    Push(c, c.esi);  // 001CFA8A push esi
    W32(c.eax, 0xA1CB941Du);  // 001CFA8B mov dword ptr [eax], 0xA1CB941D
    CallAt(c, 0x0011DB20, 0x001CFA96);  // 001CFA91 call 0x0011DB20
    c.edi = c.eax;  // 001CFA96 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001CFA98 add esp, 0x04
    if (c.edi == 0) {  // 001CFA9D jnz 0x001CFAA4
        c.edi = 0x922E94u;  // 001CFA9F mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001CFAA4 push 0xCCEE5C1
    c.ecx = c.edi;  // 001CFAA9 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001CFAB0);  // 001CFAAB call 0x0011DB70
    if (c.eax == 0) {  // 001CFAB2 jnz 0x001CFAC6
        c.eax = R32(0x922EB4u);  // 001CFAB4 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001CFAB9 push eax
        Push(c, 0xCCEE5C1u);  // 001CFABA push 0xCCEE5C1
        c.ecx = c.edi;  // 001CFABF mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001CFAC6);  // 001CFAC1 call 0x0011EA10
    }
    Push(c, 0x3F000000u);  // 001CFAC6 push 0x3F000000
    Push(c, c.esi);  // 001CFACB push esi
    W32(c.eax, 0x385D90u);  // 001CFACC mov dword ptr [eax], 0x385D90
    CallAt(c, R32(0x9226B4u), 0x001CFAD8);  // 001CFAD2 call [0x009226B4]
    Push(c, 0x70B89A4u);  // 001CFAD8 push 0x70B89A4
    Push(c, c.esi);  // 001CFADD push esi
    CallAt(c, R32(0x922DC4u), 0x001CFAE4);  // 001CFADE call [0x00922DC4]
    c.eax = R32(0x8CF288u);  // 001CFAE4 mov eax, [0x008CF288]
    LoadSS(c, 0, R32(0x83EB24u));  // 001CFAE9 movss xmm0, dword ptr [0x0083EB24]
    c.esp = c.esp + 0x10u;  // 001CFAF1 add esp, 0x10
    Push(c, c.eax);  // 001CFAF4 push eax
    Push(c, c.ecx);  // 001CFAF5 push ecx
    c.eax = c.esp;  // 001CFAF6 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001CFAF8 mov [esp+0x30], esp
    Push(c, c.ecx);  // 001CFAFC push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001CFAFD movss [eax], xmm0
    c.eax = c.esp;  // 001CFB01 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001CFB03 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 001CFB07 mov [eax], esi
    CallAt(c, 0x001C99F0, 0x001CFB0E);  // 001CFB09 call 0x001C99F0
    Push(c, c.esi);  // 001CFB0E push esi
    CallAt(c, 0x0011DB20, 0x001CFB14);  // 001CFB0F call 0x0011DB20
    c.edi = c.eax;  // 001CFB14 mov edi, eax
    c.esp = c.esp + 0x10u;  // 001CFB16 add esp, 0x10
    if (c.edi == 0) {  // 001CFB1B jnz 0x001CFB22
        c.edi = 0x922E94u;  // 001CFB1D mov edi, 0x922E94
    }
    Push(c, 0x602384D4u);  // 001CFB22 push 0x602384D4
    c.ecx = c.edi;  // 001CFB27 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001CFB2E);  // 001CFB29 call 0x0011DB70
    if (c.eax == 0) {  // 001CFB30 jnz 0x001CFB4D
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 001CFB32 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x28u, uint8_t((c.ecx & 0xFF)));  // 001CFB38 mov byte ptr [esp+0x28], cl
        c.edx = R32(c.esp + 0x28u);  // 001CFB3C mov edx, [esp+0x28]
        Push(c, c.edx);  // 001CFB40 push edx
        Push(c, 0x602384D4u);  // 001CFB41 push 0x602384D4
        c.ecx = c.edi;  // 001CFB46 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001CFB4D);  // 001CFB48 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_001CFC03;  // 001CFB50 jz 0x001CFC03
    Push(c, 0x64u);  // 001CFB56 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001CFB5E);  // 001CFB58 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001CFB5E add esp, 0x04
    Push(c, c.ecx);  // 001CFB61 push ecx
    ua = c.eax; ub = 0x5Au;
    c.eax = c.esp;  // 001CFB65 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001CFB67 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001CFB6B mov [eax], esi
    if (int32_t(ua) < int32_t(ub)) {  // 001CFB6D jnl 0x001CFB98
        CallAt(c, 0x00196C70, 0x001CFB74);  // 001CFB6F call 0x00196C70
        c.eax = R32(c.eax);  // 001CFB74 mov eax, [eax]
        c.edx = R32(0x8CD7DCu);  // 001CFB76 mov edx, [0x008CD7DC]
        Push(c, 0x1u);  // 001CFB7C push 0x01
        c.ecx = c.eax;  // 001CFB7E mov ecx, eax
        Push(c, c.ecx);  // 001CFB80 push ecx
        Push(c, 0x3DCCCCCDu);  // 001CFB81 push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001CFB86 push 0x3F800000
        W32(c.esp + 0x38u, c.eax);  // 001CFB8B mov [esp+0x38], eax
        c.eax = R32(0x8CD8C0u);  // 001CFB8F mov eax, [0x008CD8C0]
        Push(c, c.edx);  // 001CFB94 push edx
        Push(c, c.eax);  // 001CFB95 push eax
        goto loc_001CFBBF;  // 001CFB96 jmp 0x001CFBBF
    }
    CallAt(c, 0x00196C70, 0x001CFB9D);  // 001CFB98 call 0x00196C70
    c.ecx = R32(c.eax);  // 001CFB9D mov ecx, [eax]
    c.eax = R32(0x8CD7DCu);  // 001CFB9F mov eax, [0x008CD7DC]
    Push(c, 0x1u);  // 001CFBA4 push 0x01
    c.edx = c.ecx;  // 001CFBA6 mov edx, ecx
    Push(c, c.edx);  // 001CFBA8 push edx
    Push(c, 0x3DCCCCCDu);  // 001CFBA9 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001CFBAE push 0x3F800000
    W32(c.esp + 0x38u, c.ecx);  // 001CFBB3 mov [esp+0x38], ecx
    c.ecx = R32(0x8CD860u);  // 001CFBB7 mov ecx, [0x008CD860]
    Push(c, c.eax);  // 001CFBBD push eax
    Push(c, c.ecx);  // 001CFBBE push ecx
loc_001CFBBF:
    Push(c, 0x9A7145F5u);  // 001CFBBF push 0x9A7145F5
    Push(c, c.esi);  // 001CFBC4 push esi
    CallAt(c, R32(0x9225E4u), 0x001CFBCB);  // 001CFBC5 call [0x009225E4]
    c.esp = c.esp + 0x24u;  // 001CFBCB add esp, 0x24
    Push(c, c.ecx);  // 001CFBCE push ecx
    c.ecx = c.esp;  // 001CFBCF mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001CFBD1 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 001CFBD5 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001CFBDF);  // 001CFBDA call 0x0011D5E0
    Push(c, 0x0u);  // 001CFBDF push 0x00
    c.eax = 0x9A7145F5u;  // 001CFBE1 mov eax, 0x9A7145F5
    Push(c, c.eax);  // 001CFBE6 push eax
    Push(c, c.ecx);  // 001CFBE7 push ecx
    c.eax = c.esp;  // 001CFBE8 mov eax, esp
    c.edx = c.esp + 0x34u;  // 001CFBEA lea edx, [esp+0x34]
    W32(c.esp + 0x38u, c.esp);  // 001CFBEE mov [esp+0x38], esp
    Push(c, c.edx);  // 001CFBF2 push edx
    W32(c.eax, c.esi);  // 001CFBF3 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001CFBFA);  // 001CFBF5 call 0x001ADA20
    c.ecx = c.esp + 0x38u;  // 001CFBFA lea ecx, [esp+0x38]
    goto loc_001D00A2;  // 001CFBFE jmp 0x001D00A2
loc_001CFC03:
    Push(c, c.ecx);  // 001CFC03 push ecx
    c.eax = c.esp;  // 001CFC04 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001CFC06 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001CFC0A mov [eax], esi
    c.eax = c.esp + 0x2Cu;  // 001CFC0C lea eax, [esp+0x2C]
    Push(c, c.eax);  // 001CFC10 push eax
    CallAt(c, 0x001A1510, 0x001CFC16);  // 001CFC11 call 0x001A1510
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001CFC16 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001CFC18 add esp, 0x08
    ua = (c.ecx & 0xFF);
    Push(c, c.ecx);  // 001CFC1D push ecx
    c.eax = c.esp;  // 001CFC1E mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001CFC20 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001CFC24 mov [eax], esi
    if (ua == 0) goto loc_001CFF07;  // 001CFC26 jz 0x001CFF07
    CallAt(c, 0x00190070, 0x001CFC31);  // 001CFC2C call 0x00190070
    c.ecx = R32(c.eax);  // 001CFC31 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001CFC33 add esp, 0x04
    if (c.ecx != 0xC028584Cu) goto loc_001CFCC5;  // 001CFC3C jnz 0x001CFCC5
    if ((c.ebx & 0xFF) != 0) goto loc_001CFCC5;  // 001CFC44 jnz 0x001CFCC5
    Push(c, c.ecx);  // 001CFC46 push ecx
    c.eax = c.esp;  // 001CFC47 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001CFC49 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001CFC4D mov [eax], esi
    CallAt(c, 0x00196C70, 0x001CFC54);  // 001CFC4F call 0x00196C70
    c.ecx = R32(c.eax);  // 001CFC54 mov ecx, [eax]
    c.eax = R32(0x8CD7DCu);  // 001CFC56 mov eax, [0x008CD7DC]
    c.edx = c.ecx;  // 001CFC5B mov edx, ecx
    Push(c, c.edx);  // 001CFC5D push edx
    Push(c, 0x3DCCCCCDu);  // 001CFC5E push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001CFC63 push 0x3F800000
    Push(c, c.eax);  // 001CFC68 push eax
    W32(c.esp + 0x3Cu, c.ecx);  // 001CFC69 mov [esp+0x3C], ecx
    c.ecx = R32(0x8CD890u);  // 001CFC6D mov ecx, [0x008CD890]
    Push(c, c.ecx);  // 001CFC73 push ecx
    c.edx = c.esp + 0x24u;  // 001CFC74 lea edx, [esp+0x24]
    Push(c, c.edx);  // 001CFC78 push edx
    c.eax = c.esp + 0x40u;  // 001CFC79 lea eax, [esp+0x40]
    Push(c, c.eax);  // 001CFC7D push eax
    W32(c.esp + 0x2Cu, 0x9B0142C5u);  // 001CFC7E mov dword ptr [esp+0x2C], 0x9B0142C5
    CallAt(c, 0x0011A460, 0x001CFC8B);  // 001CFC86 call 0x0011A460
    c.esp = c.esp + 0x1Cu;  // 001CFC8B add esp, 0x1C
    c.ecx = c.esp;  // 001CFC8E mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001CFC90 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 001CFC94 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001CFC9E);  // 001CFC99 call 0x0011D5E0
    Push(c, 0x0u);  // 001CFC9E push 0x00
    c.eax = 0x9B0142C5u;  // 001CFCA0 mov eax, 0x9B0142C5
    Push(c, c.eax);  // 001CFCA5 push eax
    Push(c, c.ecx);  // 001CFCA6 push ecx
    c.eax = c.esp;  // 001CFCA7 mov eax, esp
    c.ecx = c.esp + 0x34u;  // 001CFCA9 lea ecx, [esp+0x34]
    W32(c.esp + 0x38u, c.esp);  // 001CFCAD mov [esp+0x38], esp
    Push(c, c.ecx);  // 001CFCB1 push ecx
    W32(c.eax, c.esi);  // 001CFCB2 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001CFCB9);  // 001CFCB4 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001CFCB9 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 001CFCBC lea ecx, [esp+0x24]
    CallAt(c, 0x0011D640, 0x001CFCC5);  // 001CFCC0 call 0x0011D640
loc_001CFCC5:
    Push(c, c.ecx);  // 001CFCC5 push ecx
    c.eax = c.esp;  // 001CFCC6 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001CFCC8 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001CFCCC mov [eax], esi
    CallAt(c, 0x00190070, 0x001CFCD3);  // 001CFCCE call 0x00190070
    W32(c.eax, 0x6279A34u);  // 001CFCD3 mov dword ptr [eax], 0x6279A34
    c.eax = c.esp;  // 001CFCD9 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001CFCDB mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001CFCDF mov [eax], esi
    CallAt(c, 0x00196C70, 0x001CFCE6);  // 001CFCE1 call 0x00196C70
    c.edx = R32(c.eax);  // 001CFCE6 mov edx, [eax]
    c.ecx = R32(0x8CD7DCu);  // 001CFCE8 mov ecx, [0x008CD7DC]
    Push(c, 0x1u);  // 001CFCEE push 0x01
    c.eax = c.edx;  // 001CFCF0 mov eax, edx
    Push(c, c.eax);  // 001CFCF2 push eax
    Push(c, 0x3DCCCCCDu);  // 001CFCF3 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001CFCF8 push 0x3F800000
    Push(c, c.ecx);  // 001CFCFD push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 001CFCFE mov [esp+0x3C], edx
    c.edx = R32(0x8CE424u);  // 001CFD02 mov edx, [0x008CE424]
    Push(c, c.edx);  // 001CFD08 push edx
    Push(c, 0x9A7145F5u);  // 001CFD09 push 0x9A7145F5
    Push(c, c.esi);  // 001CFD0E push esi
    CallAt(c, R32(0x9225E4u), 0x001CFD15);  // 001CFD0F call [0x009225E4]
    Push(c, 0x40800000u);  // 001CFD15 push 0x40800000
    CallAt(c, R32(0x922230u), 0x001CFD20);  // 001CFD1A call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001CFD20 fadd [0x0083EBA8]
    FstpF(c, c.esp + 0x4Cu);  // 001CFD26 fstp [esp+0x4C]
    c.eax = R32(c.esp + 0x4Cu);  // 001CFD2A mov eax, [esp+0x4C]
    Push(c, c.eax);  // 001CFD2E push eax
    CallAt(c, 0x0011E4F0, 0x001CFD34);  // 001CFD2F call 0x0011E4F0
    Push(c, 0x64u);  // 001CFD34 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001CFD3C);  // 001CFD36 call [0x0092222C]
    c.ecx = 0u;  // 001CFD3C xor ecx, ecx
    c.esp = c.esp + 0x30u;  // 001CFD3E add esp, 0x30
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x32u)) ? 1u : 0u);  // 001CFD44 setl cl
    c.eax = c.ecx;  // 001CFD47 mov eax, ecx
    Push(c, c.ecx);  // 001CFD49 push ecx
    ua = c.eax;
    c.eax = c.esp;  // 001CFD4C mov eax, esp
    W32(c.eax, c.esi);  // 001CFD4E mov [eax], esi
    if (ua != 0) {  // 001CFD50 jz 0x001CFE98
        W32(c.esp + 0x2Cu, c.esp);  // 001CFD56 mov [esp+0x2C], esp
        CallAt(c, 0x00196C70, 0x001CFD5F);  // 001CFD5A call 0x00196C70
        c.edx = R32(c.eax);  // 001CFD5F mov edx, [eax]
        c.ecx = R32(0x8CD7DCu);  // 001CFD61 mov ecx, [0x008CD7DC]
        Push(c, 0x1u);  // 001CFD67 push 0x01
        c.eax = c.edx;  // 001CFD69 mov eax, edx
        Push(c, c.eax);  // 001CFD6B push eax
        Push(c, 0x3DCCCCCDu);  // 001CFD6C push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001CFD71 push 0x3F800000
        Push(c, c.ecx);  // 001CFD76 push ecx
        W32(c.esp + 0x40u, c.edx);  // 001CFD77 mov [esp+0x40], edx
        c.edx = R32(0x8CDDACu);  // 001CFD7B mov edx, [0x008CDDAC]
        Push(c, c.edx);  // 001CFD81 push edx
        Push(c, 0x9A7145F5u);  // 001CFD82 push 0x9A7145F5
        Push(c, c.esi);  // 001CFD87 push esi
        CallAt(c, R32(0x9225E4u), 0x001CFD8E);  // 001CFD88 call [0x009225E4]
        c.esp = c.esp + 0x20u;  // 001CFD8E add esp, 0x20
        c.ecx = c.esp;  // 001CFD91 mov ecx, esp
        W32(c.esp + 0x2Cu, c.esp);  // 001CFD93 mov [esp+0x2C], esp
        Push(c, 0x922E90u);  // 001CFD97 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x001CFDA1);  // 001CFD9C call 0x0011D5E0
        Push(c, 0x0u);  // 001CFDA1 push 0x00
        c.eax = 0x9A7145F5u;  // 001CFDA3 mov eax, 0x9A7145F5
        Push(c, c.eax);  // 001CFDA8 push eax
        Push(c, c.ecx);  // 001CFDA9 push ecx
        c.eax = c.esp;  // 001CFDAA mov eax, esp
        W32(c.eax, c.esi);  // 001CFDAC mov [eax], esi
        c.eax = c.esp + 0x38u;  // 001CFDAE lea eax, [esp+0x38]
        W32(c.esp + 0x1Cu, c.esp);  // 001CFDB2 mov [esp+0x1C], esp
        Push(c, c.eax);  // 001CFDB6 push eax
        CallAt(c, 0x001ADA20, 0x001CFDBC);  // 001CFDB7 call 0x001ADA20
        c.esp = c.esp + 0x14u;  // 001CFDBC add esp, 0x14
        c.ecx = c.esp + 0x28u;  // 001CFDBF lea ecx, [esp+0x28]
        CallAt(c, 0x0011D640, 0x001CFDC8);  // 001CFDC3 call 0x0011D640
        Push(c, c.ecx);  // 001CFDC8 push ecx
        c.eax = c.esp;  // 001CFDC9 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 001CFDCB mov [esp+0x2C], esp
        W32(c.eax, c.esi);  // 001CFDCF mov [eax], esi
        CallAt(c, 0x00196C70, 0x001CFDD6);  // 001CFDD1 call 0x00196C70
        c.ecx = R32(c.eax);  // 001CFDD6 mov ecx, [eax]
        c.eax = R32(0x8CD7DCu);  // 001CFDD8 mov eax, [0x008CD7DC]
        Push(c, 0x1u);  // 001CFDDD push 0x01
        c.edx = c.ecx;  // 001CFDDF mov edx, ecx
        Push(c, c.edx);  // 001CFDE1 push edx
        Push(c, 0x3DCCCCCDu);  // 001CFDE2 push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001CFDE7 push 0x3F800000
        Push(c, c.eax);  // 001CFDEC push eax
        W32(c.esp + 0x40u, c.ecx);  // 001CFDED mov [esp+0x40], ecx
        c.ecx = R32(0x8CDD64u);  // 001CFDF1 mov ecx, [0x008CDD64]
        Push(c, c.ecx);  // 001CFDF7 push ecx
        Push(c, 0x9A7145F5u);  // 001CFDF8 push 0x9A7145F5
        Push(c, c.esi);  // 001CFDFD push esi
        CallAt(c, R32(0x9225E4u), 0x001CFE04);  // 001CFDFE call [0x009225E4]
        Push(c, 0x40000000u);  // 001CFE04 push 0x40000000
        CallAt(c, R32(0x922230u), 0x001CFE0F);  // 001CFE09 call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001CFE0F fadd [0x0083EBA8]
        FstpF(c, c.esp + 0x4Cu);  // 001CFE15 fstp [esp+0x4C]
        c.edx = R32(c.esp + 0x4Cu);  // 001CFE19 mov edx, [esp+0x4C]
        Push(c, c.edx);  // 001CFE1D push edx
        CallAt(c, 0x0011E4F0, 0x001CFE23);  // 001CFE1E call 0x0011E4F0
        c.esp = c.esp + 0x28u;  // 001CFE23 add esp, 0x28
        c.eax = c.esp;  // 001CFE26 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 001CFE28 mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 001CFE2C mov [eax], esi
        CallAt(c, 0x00196C70, 0x001CFE33);  // 001CFE2E call 0x00196C70
        c.eax = R32(c.eax);  // 001CFE33 mov eax, [eax]
        c.edx = R32(0x8CD7DCu);  // 001CFE35 mov edx, [0x008CD7DC]
        Push(c, 0x1u);  // 001CFE3B push 0x01
        c.ecx = c.eax;  // 001CFE3D mov ecx, eax
        Push(c, c.ecx);  // 001CFE3F push ecx
        Push(c, 0x3DCCCCCDu);  // 001CFE40 push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001CFE45 push 0x3F800000
        Push(c, c.edx);  // 001CFE4A push edx
        W32(c.esp + 0x3Cu, c.eax);  // 001CFE4B mov [esp+0x3C], eax
        c.eax = R32(0x8CDD1Cu);  // 001CFE4F mov eax, [0x008CDD1C]
        Push(c, c.eax);  // 001CFE54 push eax
        Push(c, 0x9A7145F5u);  // 001CFE55 push 0x9A7145F5
        Push(c, c.esi);  // 001CFE5A push esi
        CallAt(c, R32(0x9225E4u), 0x001CFE61);  // 001CFE5B call [0x009225E4]
        c.esp = c.esp + 0x20u;  // 001CFE61 add esp, 0x20
        c.ecx = c.esp;  // 001CFE64 mov ecx, esp
        W32(c.esp + 0x28u, c.esp);  // 001CFE66 mov [esp+0x28], esp
        Push(c, 0x922E90u);  // 001CFE6A push 0x922E90
        CallAt(c, 0x0011D5E0, 0x001CFE74);  // 001CFE6F call 0x0011D5E0
        Push(c, 0x0u);  // 001CFE74 push 0x00
        c.eax = 0x9A7145F5u;  // 001CFE76 mov eax, 0x9A7145F5
        Push(c, c.eax);  // 001CFE7B push eax
        Push(c, c.ecx);  // 001CFE7C push ecx
        c.eax = c.esp;  // 001CFE7D mov eax, esp
        c.ecx = c.esp + 0x34u;  // 001CFE7F lea ecx, [esp+0x34]
        W32(c.esp + 0x38u, c.esp);  // 001CFE83 mov [esp+0x38], esp
        Push(c, c.ecx);  // 001CFE87 push ecx
        W32(c.eax, c.esi);  // 001CFE88 mov [eax], esi
        CallAt(c, 0x001ADA20, 0x001CFE8F);  // 001CFE8A call 0x001ADA20
        c.ecx = c.esp + 0x38u;  // 001CFE8F lea ecx, [esp+0x38]
        goto loc_001D00A2;  // 001CFE93 jmp 0x001D00A2
    }
    W32(c.esp + 0x28u, c.esp);  // 001CFE98 mov [esp+0x28], esp
    CallAt(c, 0x00196C70, 0x001CFEA1);  // 001CFE9C call 0x00196C70
    c.edx = R32(c.eax);  // 001CFEA1 mov edx, [eax]
    c.ecx = R32(0x8CD7DCu);  // 001CFEA3 mov ecx, [0x008CD7DC]
    Push(c, 0x1u);  // 001CFEA9 push 0x01
    c.eax = c.edx;  // 001CFEAB mov eax, edx
    Push(c, c.eax);  // 001CFEAD push eax
    Push(c, 0x3DCCCCCDu);  // 001CFEAE push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001CFEB3 push 0x3F800000
    Push(c, c.ecx);  // 001CFEB8 push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 001CFEB9 mov [esp+0x3C], edx
    c.edx = R32(0x8CE40Cu);  // 001CFEBD mov edx, [0x008CE40C]
    Push(c, c.edx);  // 001CFEC3 push edx
    Push(c, 0x9A7145F5u);  // 001CFEC4 push 0x9A7145F5
    Push(c, c.esi);  // 001CFEC9 push esi
    CallAt(c, R32(0x9225E4u), 0x001CFED0);  // 001CFECA call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 001CFED0 add esp, 0x20
    c.ecx = c.esp;  // 001CFED3 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001CFED5 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 001CFED9 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001CFEE3);  // 001CFEDE call 0x0011D5E0
    Push(c, 0x0u);  // 001CFEE3 push 0x00
    c.eax = 0x9A7145F5u;  // 001CFEE5 mov eax, 0x9A7145F5
    Push(c, c.eax);  // 001CFEEA push eax
    Push(c, c.ecx);  // 001CFEEB push ecx
    c.eax = c.esp;  // 001CFEEC mov eax, esp
    W32(c.eax, c.esi);  // 001CFEEE mov [eax], esi
    c.eax = c.esp + 0x34u;  // 001CFEF0 lea eax, [esp+0x34]
    W32(c.esp + 0x38u, c.esp);  // 001CFEF4 mov [esp+0x38], esp
    Push(c, c.eax);  // 001CFEF8 push eax
    CallAt(c, 0x001ADA20, 0x001CFEFE);  // 001CFEF9 call 0x001ADA20
    c.ecx = c.esp + 0x38u;  // 001CFEFE lea ecx, [esp+0x38]
    goto loc_001D00A2;  // 001CFF02 jmp 0x001D00A2
loc_001CFF07:
    CallAt(c, 0x00190070, 0x001CFF0C);  // 001CFF07 call 0x00190070
    c.ecx = R32(c.eax);  // 001CFF0C mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001CFF0E add esp, 0x04
    if (c.ecx == 0xC028584Cu) {  // 001CFF17 jnz 0x001CFF21
        if ((c.ebx & 0xFF) == 0) goto loc_001CFFAE;  // 001CFF1B jz 0x001CFFAE
    }
    Push(c, c.ecx);  // 001CFF21 push ecx
    c.eax = c.esp;  // 001CFF22 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001CFF24 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001CFF28 mov [eax], esi
    CallAt(c, 0x00196C70, 0x001CFF2F);  // 001CFF2A call 0x00196C70
    c.ecx = R32(c.eax);  // 001CFF2F mov ecx, [eax]
    c.eax = R32(0x8CD7DCu);  // 001CFF31 mov eax, [0x008CD7DC]
    Push(c, 0x1u);  // 001CFF36 push 0x01
    c.edx = c.ecx;  // 001CFF38 mov edx, ecx
    Push(c, c.edx);  // 001CFF3A push edx
    Push(c, 0x3DCCCCCDu);  // 001CFF3B push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001CFF40 push 0x3F800000
    Push(c, c.eax);  // 001CFF45 push eax
    W32(c.esp + 0x40u, c.ecx);  // 001CFF46 mov [esp+0x40], ecx
    c.ecx = R32(0x8CD878u);  // 001CFF4A mov ecx, [0x008CD878]
    Push(c, c.ecx);  // 001CFF50 push ecx
    Push(c, 0x9A7145F5u);  // 001CFF51 push 0x9A7145F5
    Push(c, c.esi);  // 001CFF56 push esi
    CallAt(c, R32(0x9225E4u), 0x001CFF5D);  // 001CFF57 call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 001CFF5D add esp, 0x20
    c.ecx = c.esp;  // 001CFF60 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001CFF62 mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 001CFF66 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001CFF70);  // 001CFF6B call 0x0011D5E0
    Push(c, 0x0u);  // 001CFF70 push 0x00
    c.eax = 0x9A7145F5u;  // 001CFF72 mov eax, 0x9A7145F5
    Push(c, c.eax);  // 001CFF77 push eax
    Push(c, c.ecx);  // 001CFF78 push ecx
    c.eax = c.esp;  // 001CFF79 mov eax, esp
    c.edx = c.esp + 0x38u;  // 001CFF7B lea edx, [esp+0x38]
    W32(c.esp + 0x1Cu, c.esp);  // 001CFF7F mov [esp+0x1C], esp
    Push(c, c.edx);  // 001CFF83 push edx
    W32(c.eax, c.esi);  // 001CFF84 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001CFF8B);  // 001CFF86 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001CFF8B add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 001CFF8E lea ecx, [esp+0x28]
    CallAt(c, 0x0011D640, 0x001CFF97);  // 001CFF92 call 0x0011D640
    Push(c, c.ecx);  // 001CFF97 push ecx
    c.eax = c.esp;  // 001CFF98 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001CFF9A mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001CFF9E mov [eax], esi
    CallAt(c, 0x00190070, 0x001CFFA5);  // 001CFFA0 call 0x00190070
    c.esp = c.esp + 0x4u;  // 001CFFA5 add esp, 0x04
    W32(c.eax, 0xC028584Cu);  // 001CFFA8 mov dword ptr [eax], 0xC028584C
loc_001CFFAE:
    Push(c, 0x64u);  // 001CFFAE push 0x64
    CallAt(c, R32(0x92222Cu), 0x001CFFB6);  // 001CFFB0 call [0x0092222C]
    c.ecx = 0u;  // 001CFFB6 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 001CFFB8 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x3Cu)) ? 1u : 0u);  // 001CFFBE setl cl
    if (c.ecx != 0) {  // 001CFFC3 jz 0x001D0006
        Push(c, c.ecx);  // 001CFFC5 push ecx
        c.eax = c.esp;  // 001CFFC6 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 001CFFC8 mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 001CFFCC mov [eax], esi
        CallAt(c, 0x00196C70, 0x001CFFD3);  // 001CFFCE call 0x00196C70
        c.eax = R32(c.eax);  // 001CFFD3 mov eax, [eax]
        c.edx = R32(0x8CD7DCu);  // 001CFFD5 mov edx, [0x008CD7DC]
        Push(c, 0x1u);  // 001CFFDB push 0x01
        c.ecx = c.eax;  // 001CFFDD mov ecx, eax
        Push(c, c.ecx);  // 001CFFDF push ecx
        Push(c, 0x3DCCCCCDu);  // 001CFFE0 push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001CFFE5 push 0x3F800000
        Push(c, c.edx);  // 001CFFEA push edx
        W32(c.esp + 0x3Cu, c.eax);  // 001CFFEB mov [esp+0x3C], eax
        c.eax = R32(0x8CD8C0u);  // 001CFFEF mov eax, [0x008CD8C0]
        Push(c, c.eax);  // 001CFFF4 push eax
        Push(c, 0x9A7145F5u);  // 001CFFF5 push 0x9A7145F5
        Push(c, c.esi);  // 001CFFFA push esi
        CallAt(c, R32(0x9225E4u), 0x001D0001);  // 001CFFFB call [0x009225E4]
        c.esp = c.esp + 0x24u;  // 001D0001 add esp, 0x24
        goto loc_001D0072;  // 001D0004 jmp 0x001D0072
    }
    c.ecx = 0u;  // 001D0006 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x5Au)) ? 1u : 0u);  // 001D000B setl cl
    c.eax = c.ecx;  // 001D000E mov eax, ecx
    Push(c, c.ecx);  // 001D0010 push ecx
    ua = c.eax;
    c.eax = c.esp;  // 001D0013 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D0015 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D0019 mov [eax], esi
    if (ua != 0) {  // 001D001B jz 0x001D0030
        CallAt(c, 0x00196C70, 0x001D0022);  // 001D001D call 0x00196C70
        c.edx = R32(c.eax);  // 001D0022 mov edx, [eax]
        W32(c.esp + 0x2Cu, c.edx);  // 001D0024 mov [esp+0x2C], edx
        c.edx = R32(0x8CD860u);  // 001D0028 mov edx, [0x008CD860]
        goto loc_001D0041;  // 001D002E jmp 0x001D0041
    }
    CallAt(c, 0x00196C70, 0x001D0035);  // 001D0030 call 0x00196C70
    c.edx = R32(c.eax);  // 001D0035 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 001D0037 mov [esp+0x2C], edx
    c.edx = R32(0x8CD8A8u);  // 001D003B mov edx, [0x008CD8A8]
loc_001D0041:
    c.eax = R32(c.esp + 0x2Cu);  // 001D0041 mov eax, [esp+0x2C]
    c.ecx = R32(0x8CD7DCu);  // 001D0045 mov ecx, [0x008CD7DC]
    Push(c, c.eax);  // 001D004B push eax
    Push(c, 0x3DCCCCCDu);  // 001D004C push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D0051 push 0x3F800000
    Push(c, c.ecx);  // 001D0056 push ecx
    Push(c, c.edx);  // 001D0057 push edx
    c.eax = c.esp + 0x24u;  // 001D0058 lea eax, [esp+0x24]
    c.ecx = c.esp + 0x3Cu;  // 001D005C lea ecx, [esp+0x3C]
    Push(c, c.eax);  // 001D0060 push eax
    Push(c, c.ecx);  // 001D0061 push ecx
    W32(c.esp + 0x2Cu, 0x9A7145F5u);  // 001D0062 mov dword ptr [esp+0x2C], 0x9A7145F5
    CallAt(c, 0x0011A460, 0x001D006F);  // 001D006A call 0x0011A460
    c.esp = c.esp + 0x20u;  // 001D006F add esp, 0x20
loc_001D0072:
    Push(c, c.ecx);  // 001D0072 push ecx
    c.ecx = c.esp;  // 001D0073 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001D0075 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 001D0079 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D0083);  // 001D007E call 0x0011D5E0
    Push(c, 0x0u);  // 001D0083 push 0x00
    c.eax = 0x9A7145F5u;  // 001D0085 mov eax, 0x9A7145F5
    Push(c, c.eax);  // 001D008A push eax
    Push(c, c.ecx);  // 001D008B push ecx
    c.eax = c.esp;  // 001D008C mov eax, esp
    c.edx = c.esp + 0x20u;  // 001D008E lea edx, [esp+0x20]
    W32(c.esp + 0x34u, c.esp);  // 001D0092 mov [esp+0x34], esp
    Push(c, c.edx);  // 001D0096 push edx
    W32(c.eax, c.esi);  // 001D0097 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D009E);  // 001D0099 call 0x001ADA20
    c.ecx = c.esp + 0x24u;  // 001D009E lea ecx, [esp+0x24]
loc_001D00A2:
    c.esp = c.esp + 0x14u;  // 001D00A2 add esp, 0x14
    CallAt(c, 0x0011D640, 0x001D00AA);  // 001D00A5 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 001D00AA mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 001D00AE pop edi
    c.esi = Pop(c);  // 001D00AF pop esi
    W32(c.fs_base, c.ecx);  // 001D00B0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001D00B7 pop ebx
    c.esp = c.esp + 0x14u;  // 001D00B8 add esp, 0x14
    return Ret(c);  // 001D00BB ret
}

// Bro_cover_stand__cover_stand (001DC0C0): the standing cover script: aims and waits for a shot at the enemy, shoots volleys (or at the enemy's node with an automatic), and when suppressed or empty throws a grenade, reloads or idles
void Bro_cover_stand__cover_stand(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 001DC0C0 push 0xFFFFFFFF
    Push(c, 0x371CE1u);  // 001DC0C2 push 0x371CE1
    c.eax = R32(c.fs_base);  // 001DC0C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001DC0CD push eax
    W32(c.fs_base, c.esp);  // 001DC0CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x68u;  // 001DC0D5 sub esp, 0x68
    Push(c, c.ebx);  // 001DC0D8 push ebx
    Push(c, c.ebp);  // 001DC0D9 push ebp
    Push(c, c.esi);  // 001DC0DA push esi
    c.eax = 0u;  // 001DC0DB xor eax, eax
    Push(c, c.edi);  // 001DC0DD push edi
    W32(c.esp + 0x14u, c.eax);  // 001DC0DE mov [esp+0x14], eax
    c.esi = R32(c.esp + 0x88u);  // 001DC0E2 mov esi, [esp+0x88]
    Push(c, 0x7B4E7F7u);  // 001DC0E9 push 0x7B4E7F7
    Push(c, c.esi);  // 001DC0EE push esi
    W32(c.esp + 0x88u, c.eax);  // 001DC0EF mov [esp+0x88], eax
    CallAt(c, R32(0x922188u), 0x001DC0FC);  // 001DC0F6 call [0x00922188]
    c.xmm[0] = X86Xmm{};  // 001DC0FC xorps xmm0, xmm0
    c.esp = c.esp + 0x4u;  // 001DC0FF add esp, 0x04
    c.eax = c.esp;  // 001DC102 mov eax, esp
    W32(c.eax, c.esi);  // 001DC104 mov [eax], esi
    c.eax = c.esp + 0x70u;  // 001DC106 lea eax, [esp+0x70]
    W32(c.esp + 0x4Cu, c.esp);  // 001DC10A mov [esp+0x4C], esp
    Push(c, c.eax);  // 001DC10E push eax
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 001DC10F movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 001DC115 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 001DC11B movss [esp+0x64], xmm0
    CallAt(c, 0x0018E1B0, 0x001DC126);  // 001DC121 call 0x0018E1B0
    c.esp = c.esp + 0x4u;  // 001DC126 add esp, 0x04
    c.eax = c.esp;  // 001DC129 mov eax, esp
    c.ecx = c.esp + 0x64u;  // 001DC12B lea ecx, [esp+0x64]
    W32(c.esp + 0x4Cu, c.esp);  // 001DC12F mov [esp+0x4C], esp
    Push(c, c.ecx);  // 001DC133 push ecx
    W32(c.eax, c.esi);  // 001DC134 mov [eax], esi
    CallAt(c, 0x00184390, 0x001DC13B);  // 001DC136 call 0x00184390
    LoadSS(c, 0, R32(0x83EBA8u));  // 001DC13B movss xmm0, dword ptr [0x0083EBA8]
    c.esp = c.esp + 0x8u;  // 001DC143 add esp, 0x08
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 001DC146 movss [esp+0x1C], xmm0
    c.esp = c.esp;  // 001DC14C lea esp, [esp]
loc_001DC150:
    c.edx = R32(0x922EA4u);  // 001DC150 mov edx, [0x00922EA4]
    c.eax = R32(c.esp + 0x1Cu);  // 001DC156 mov eax, [esp+0x1C]
    Push(c, c.edx);  // 001DC15A push edx
    Push(c, c.eax);  // 001DC15B push eax
    CallAt(c, 0x0018C430, 0x001DC161);  // 001DC15C call 0x0018C430
    c.esp = c.esp + 0x4u;  // 001DC161 add esp, 0x04
    c.eax = c.esp;  // 001DC164 mov eax, esp
    W32(c.eax, c.esi);  // 001DC166 mov [eax], esi
    CallAt(c, 0x001C5C60, 0x001DC16D);  // 001DC168 call 0x001C5C60
    c.ecx = R32(0x92379Cu);  // 001DC16D mov ecx, [0x0092379C]
    c.edx = R32(0x9230ECu);  // 001DC173 mov edx, [0x009230EC]
    c.esp = c.esp + 0x4u;  // 001DC179 add esp, 0x04
    Push(c, c.ecx);  // 001DC17C push ecx
    Push(c, c.edx);  // 001DC17D push edx
    Push(c, c.ecx);  // 001DC17E push ecx
    c.eax = c.esp;  // 001DC17F mov eax, esp
    W32(c.eax, c.esi);  // 001DC181 mov [eax], esi
    CallAt(c, 0x001C5F20, 0x001DC188);  // 001DC183 call 0x001C5F20
    Push(c, c.esi);  // 001DC188 push esi
    CallAt(c, R32(0x92271Cu), 0x001DC18F);  // 001DC189 call [0x0092271C]
    c.esp = c.esp + 0x10u;  // 001DC18F add esp, 0x10
    if (c.eax != 0) goto loc_001DC601;  // 001DC194 jnz 0x001DC601
    c.ebx = c.ebx;  // 001DC19A lea ebx, [ebx]
loc_001DC1A0:
    Push(c, c.esi);  // 001DC1A0 push esi
    CallAt(c, 0x0011DB20, 0x001DC1A6);  // 001DC1A1 call 0x0011DB20
    c.edi = c.eax;  // 001DC1A6 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001DC1A8 add esp, 0x04
    if (c.edi == 0) {  // 001DC1AD jnz 0x001DC1B4
        c.edi = 0x922E94u;  // 001DC1AF mov edi, 0x922E94
    }
    Push(c, 0xFEDDBEAu);  // 001DC1B4 push 0xFEDDBEA
    c.ecx = c.edi;  // 001DC1B9 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001DC1C0);  // 001DC1BB call 0x0011DB70
    if (c.eax == 0) {  // 001DC1C2 jnz 0x001DC1D6
        c.eax = R32(0x922EC0u);  // 001DC1C4 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001DC1C9 push eax
        Push(c, 0xFEDDBEAu);  // 001DC1CA push 0xFEDDBEA
        c.ecx = c.edi;  // 001DC1CF mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001DC1D6);  // 001DC1D1 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 001DC1D6 mov eax, [eax]
    c.ecx = 0u;  // 001DC1D8 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 001DC1DC setnle cl
    c.eax = c.ecx;  // 001DC1DF mov eax, ecx
    if (c.eax == 0) goto loc_001DC601;  // 001DC1E3 jz 0x001DC601
    Push(c, c.esi);  // 001DC1E9 push esi
    CallAt(c, 0x0011DB20, 0x001DC1EF);  // 001DC1EA call 0x0011DB20
    c.edi = c.eax;  // 001DC1EF mov edi, eax
    c.esp = c.esp + 0x4u;  // 001DC1F1 add esp, 0x04
    if (c.edi == 0) {  // 001DC1F6 jnz 0x001DC1FD
        c.edi = 0x922E94u;  // 001DC1F8 mov edi, 0x922E94
    }
    Push(c, 0xC786FA48u);  // 001DC1FD push 0xC786FA48
    c.ecx = c.edi;  // 001DC202 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001DC209);  // 001DC204 call 0x0011DB70
    if (c.eax == 0) {  // 001DC20B jnz 0x001DC21F
        c.eax = R32(0x922EC0u);  // 001DC20D mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001DC212 push eax
        Push(c, 0xC786FA48u);  // 001DC213 push 0xC786FA48
        c.ecx = c.edi;  // 001DC218 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001DC21F);  // 001DC21A call 0x0011EA10
    }
    if (R32(c.eax) != 0x0u) goto loc_001DC601;  // 001DC222 jnz 0x001DC601
    Push(c, 0x83ADC0u);  // 001DC228 push 0x83ADC0
    c.ecx = c.esp + 0x1Cu;  // 001DC22D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x001DC236);  // 001DC231 call 0x0011EB50
    Push(c, 0x0u);  // 001DC236 push 0x00
    Push(c, 0x0u);  // 001DC238 push 0x00
    c.edx = c.esp + 0x20u;  // 001DC23A lea edx, [esp+0x20]
    Push(c, c.edx);  // 001DC23E push edx
    Push(c, c.esi);  // 001DC23F push esi
    W8(c.esp + 0x90u, uint8_t(0x1u));  // 001DC240 mov byte ptr [esp+0x90], 0x01
    CallAt(c, R32(0x922740u), 0x001DC24E);  // 001DC248 call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001DC24E add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 001DC251 lea ecx, [esp+0x18]
    W8(c.esp + 0x80u, uint8_t(0x0u));  // 001DC255 mov byte ptr [esp+0x80], 0x00
    CallAt(c, 0x0011D640, 0x001DC262);  // 001DC25D call 0x0011D640
    c.eax = c.esp + 0x20u;  // 001DC262 lea eax, [esp+0x20]
    Push(c, c.eax);  // 001DC266 push eax
    c.ecx = c.esp + 0x8Cu;  // 001DC267 lea ecx, [esp+0x8C]
    CallAt(c, 0x0011B2D0, 0x001DC273);  // 001DC26E call 0x0011B2D0
    Push(c, 0x83208Cu);  // 001DC273 push 0x83208C
    Push(c, c.eax);  // 001DC278 push eax
    W8(c.esp + 0x88u, uint8_t(0x2u));  // 001DC279 mov byte ptr [esp+0x88], 0x02
    CallAt(c, 0x0011D7C0, 0x001DC286);  // 001DC281 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001DC286 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 001DC289 lea ecx, [esp+0x20]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001DC28D mov bl, al
    W8(c.esp + 0x80u, uint8_t(0x0u));  // 001DC28F mov byte ptr [esp+0x80], 0x00
    CallAt(c, 0x0011D640, 0x001DC29C);  // 001DC297 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ecx = R32(0x922EA4u);  // 001DC29E mov ecx, [0x00922EA4]
    W32(0x92379Cu, c.ecx);  // 001DC2A4 mov [0x0092379C], ecx
    if (ua != 0) {  // 001DC2AA jz 0x001DC34B
        LoadSS(c, 0, R32(0x83EB24u));  // 001DC2B0 movss xmm0, dword ptr [0x0083EB24]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 001DC2B8 movss [esp+0x24], xmm0
        c.eax = R32(c.esp + 0x24u);  // 001DC2BE mov eax, [esp+0x24]
        LoadSS(c, 0, R32(0x922EACu));  // 001DC2C2 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x28u, c.eax);  // 001DC2CA mov [esp+0x28], eax
        LoadSS(c, 1, R32(c.esp + 0x28u));  // 001DC2CE movss xmm1, dword ptr [esp+0x28]
        c.edx = c.eax;  // 001DC2D4 mov edx, eax
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001DC2D9 lahf
        ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
        W32(0x9230ECu, c.edx);  // 001DC2DD mov [0x009230EC], edx
        if (!EvenParity(ua & ub)) {  // 001DC2E3 jp 0x001DC2FB
            LoadSS(c, 1, R32(0x83EBF8u));  // 001DC2E5 movss xmm1, dword ptr [0x0083EBF8]
            W32(0x9230ECu, c.xmm[1].u[0]);  // 001DC2ED movss [0x009230EC], xmm1
            c.edx = R32(0x9230ECu);  // 001DC2F5 mov edx, [0x009230EC]
        }
        W32(c.esp + 0x28u, c.ecx);  // 001DC2FB mov [esp+0x28], ecx
        LoadSS(c, 1, R32(c.esp + 0x28u));  // 001DC2FF movss xmm1, dword ptr [esp+0x28]
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001DC308 lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001DC3EC;  // 001DC30C jp 0x001DC3EC
        LoadSS(c, 0, R32(0x83EBA8u));  // 001DC312 movss xmm0, dword ptr [0x0083EBA8]
        W32(0x92379Cu, c.xmm[0].u[0]);  // 001DC31A movss [0x0092379C], xmm0
        c.ecx = R32(0x92379Cu);  // 001DC322 mov ecx, [0x0092379C]
        W32(c.esp + 0x28u, c.edx);  // 001DC328 mov [esp+0x28], edx
        LoadSS(c, 0, R32(c.esp + 0x28u));  // 001DC32C movss xmm0, dword ptr [esp+0x28]
        W32(c.esp + 0x2Cu, c.ecx);  // 001DC332 mov [esp+0x2C], ecx
        if (!(c.xmm[0].f[0] > F(c.esp + 0x2Cu))) goto loc_001DC3D3;  // 001DC33B jbe 0x001DC3D3
        c.eax = 0x1u;  // 001DC341 mov eax, 0x01
        goto loc_001DC3D5;  // 001DC346 jmp 0x001DC3D5
    }
    LoadSS(c, 0, R32(0x83EBF8u));  // 001DC34B movss xmm0, dword ptr [0x0083EBF8]
    LoadSS(c, 1, R32(0x922EACu));  // 001DC353 movss xmm1, dword ptr [0x00922EAC]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 001DC35B movss [esp+0x30], xmm0
    c.eax = R32(c.esp + 0x30u);  // 001DC361 mov eax, [esp+0x30]
    W32(c.esp + 0x2Cu, c.eax);  // 001DC365 mov [esp+0x2C], eax
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 001DC369 movss xmm2, dword ptr [esp+0x2C]
    c.edx = c.eax;  // 001DC36F mov edx, eax
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[1].f[0]));  // 001DC374 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(0x9230ECu, c.edx);  // 001DC378 mov [0x009230EC], edx
    if (!EvenParity(ua & ub)) {  // 001DC37E jp 0x001DC38E
        W32(0x9230ECu, c.xmm[0].u[0]);  // 001DC380 movss [0x009230EC], xmm0
        c.edx = R32(0x9230ECu);  // 001DC388 mov edx, [0x009230EC]
    }
    W32(c.esp + 0x2Cu, c.ecx);  // 001DC38E mov [esp+0x2C], ecx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 001DC392 movss xmm0, dword ptr [esp+0x2C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 001DC39B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001DC3EC;  // 001DC39F jp 0x001DC3EC
    LoadSS(c, 0, R32(0x83EBA8u));  // 001DC3A1 movss xmm0, dword ptr [0x0083EBA8]
    W32(0x92379Cu, c.xmm[0].u[0]);  // 001DC3A9 movss [0x0092379C], xmm0
    c.ecx = R32(0x92379Cu);  // 001DC3B1 mov ecx, [0x0092379C]
    W32(c.esp + 0x2Cu, c.edx);  // 001DC3B7 mov [esp+0x2C], edx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 001DC3BB movss xmm0, dword ptr [esp+0x2C]
    W32(c.esp + 0x28u, c.ecx);  // 001DC3C1 mov [esp+0x28], ecx
    if (!(c.xmm[0].f[0] > F(c.esp + 0x28u))) goto loc_001DC3D3;  // 001DC3CA jbe 0x001DC3D3
    c.eax = 0x1u;  // 001DC3CC mov eax, 0x01
    goto loc_001DC3D5;  // 001DC3D1 jmp 0x001DC3D5
loc_001DC3D3:
    c.eax = 0u;  // 001DC3D3 xor eax, eax
loc_001DC3D5:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001DC3D5 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001DC3E0 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001DC3EC;  // 001DC3E4 jnp 0x001DC3EC
    W32(0x92379Cu, c.edx);  // 001DC3E6 mov [0x0092379C], edx
loc_001DC3EC:
    Push(c, c.ecx);  // 001DC3EC push ecx
    c.eax = c.esp;  // 001DC3ED mov eax, esp
    W32(c.eax, c.esi);  // 001DC3EF mov [eax], esi
    CallAt(c, 0x001C5C60, 0x001DC3F6);  // 001DC3F1 call 0x001C5C60
    c.edx = R32(0x92379Cu);  // 001DC3F6 mov edx, [0x0092379C]
    c.eax = R32(0x9230ECu);  // 001DC3FC mov eax, [0x009230EC]
    c.esp = c.esp + 0x4u;  // 001DC401 add esp, 0x04
    Push(c, c.edx);  // 001DC404 push edx
    Push(c, c.eax);  // 001DC405 push eax
    Push(c, c.ecx);  // 001DC406 push ecx
    c.eax = c.esp;  // 001DC407 mov eax, esp
    W32(c.eax, c.esi);  // 001DC409 mov [eax], esi
    CallAt(c, 0x001C5F20, 0x001DC410);  // 001DC40B call 0x001C5F20
    c.ecx = R32(0x8CD7DCu);  // 001DC410 mov ecx, [0x008CD7DC]
    c.edx = R32(0x8CF354u);  // 001DC416 mov edx, [0x008CF354]
    c.esp = c.esp + 0xCu;  // 001DC41C add esp, 0x0C
    Push(c, 0x0u);  // 001DC41F push 0x00
    Push(c, 0x3F800000u);  // 001DC421 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 001DC426 push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 001DC42B push 0x3F800000
    Push(c, c.ecx);  // 001DC430 push ecx
    Push(c, c.edx);  // 001DC431 push edx
    Push(c, c.esi);  // 001DC432 push esi
    CallAt(c, R32(0x9225C8u), 0x001DC439);  // 001DC433 call [0x009225C8]
    c.eax = R32(0x8CF354u);  // 001DC439 mov eax, [0x008CF354]
    c.esp = c.esp + 0x18u;  // 001DC43E add esp, 0x18
    c.ecx = c.esp;  // 001DC441 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 001DC443 mov [esp+0x30], esp
    Push(c, 0x826A38u);  // 001DC447 push 0x826A38
    c.edi = c.eax;  // 001DC44C mov edi, eax
    c.ebp = c.eax;  // 001DC44E mov ebp, eax
    c.ebx = c.eax;  // 001DC450 mov ebx, eax
    CallAt(c, 0x0011EB50, 0x001DC457);  // 001DC452 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EC9Cu));  // 001DC457 movss xmm0, dword ptr [0x0083EC9C]
    Push(c, c.ecx);  // 001DC45F push ecx
    c.eax = c.esp;  // 001DC460 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DC462 movss [eax], xmm0
    W32(c.esp + 0x34u, c.esp);  // 001DC466 mov [esp+0x34], esp
    c.esp = c.esp - 0xCu;  // 001DC46A sub esp, 0x0C
    c.eax = c.esp;  // 001DC46D mov eax, esp
    W32(c.eax, c.edi);  // 001DC46F mov [eax], edi
    W32(c.eax + 0x4u, c.ebp);  // 001DC471 mov [eax+0x04], ebp
    Push(c, c.ecx);  // 001DC474 push ecx
    W32(c.eax + 0x8u, c.ebx);  // 001DC475 mov [eax+0x08], ebx
    c.eax = c.esp;  // 001DC478 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 001DC47A mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 001DC47E mov [eax], esi
    CallAt(c, 0x001C6EA0, 0x001DC485);  // 001DC480 call 0x001C6EA0
    c.ecx = R32(0x922EBCu);  // 001DC485 mov ecx, [0x00922EBC]
    c.esp = c.esp + 0x18u;  // 001DC48B add esp, 0x18
    Push(c, c.ecx);  // 001DC48E push ecx
    Push(c, c.ecx);  // 001DC48F push ecx
    c.eax = c.esp;  // 001DC490 mov eax, esp
    c.edx = c.esp + 0x54u;  // 001DC492 lea edx, [esp+0x54]
    W32(c.esp + 0x34u, c.esp);  // 001DC496 mov [esp+0x34], esp
    Push(c, c.edx);  // 001DC49A push edx
    W32(c.eax, c.esi);  // 001DC49B mov [eax], esi
    CallAt(c, 0x001C4360, 0x001DC4A2);  // 001DC49D call 0x001C4360
    c.ecx = R32(c.eax);  // 001DC4A2 mov ecx, [eax]
    c.esp = c.esp + 0xCu;  // 001DC4A4 add esp, 0x0C
    ua = c.ecx;
    Push(c, c.ecx);  // 001DC4A9 push ecx
    c.eax = c.esp;  // 001DC4AA mov eax, esp
    if (ua == 0) goto loc_001DC674;  // 001DC4AC jz 0x001DC674
    c.ecx = R32(0x922E84u);  // 001DC4B2 mov ecx, [0x00922E84]
    W32(c.esp + 0x30u, c.esp);  // 001DC4B8 mov [esp+0x30], esp
    Push(c, c.ecx);  // 001DC4BC push ecx
    W32(c.eax, c.ecx);  // 001DC4BD mov [eax], ecx
    c.ecx = c.esp;  // 001DC4BF mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001DC4C1 mov [esp+0x34], esp
    Push(c, 0x922E90u);  // 001DC4C5 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001DC4CF);  // 001DC4CA call 0x0011D5E0
    Push(c, c.ecx);  // 001DC4CF push ecx
    c.eax = c.esp;  // 001DC4D0 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001DC4D2 mov [esp+0x38], esp
    Push(c, c.ecx);  // 001DC4D6 push ecx
    W32(c.eax, 0x0u);  // 001DC4D7 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 001DC4DD mov eax, esp
    c.edx = c.esp + 0x44u;  // 001DC4DF lea edx, [esp+0x44]
    W32(c.esp + 0x3Cu, c.esp);  // 001DC4E3 mov [esp+0x3C], esp
    Push(c, c.edx);  // 001DC4E7 push edx
    W32(c.eax, c.esi);  // 001DC4E8 mov [eax], esi
    CallAt(c, 0x001D4A40, 0x001DC4EF);  // 001DC4EA call 0x001D4A40
    c.eax = R32(0x922EFCu);  // 001DC4EF mov eax, [0x00922EFC]
    c.ecx = R32(c.eax + 0x190u);  // 001DC4F4 mov ecx, [eax+0x190]
    c.esp = c.esp + 0x14u;  // 001DC4FA add esp, 0x14
    c.ecx = c.ecx + 1u;  // 001DC4FD inc ecx
    W32(c.eax + 0x190u, c.ecx);  // 001DC4FE mov [eax+0x190], ecx
    c.eax = R32(c.esp + 0x34u);  // 001DC504 mov eax, [esp+0x34]
    if (c.eax == 0) {  // 001DC50A jnz 0x001DC553
        LoadSS(c, 0, R32(0x83EBF8u));  // 001DC50C movss xmm0, dword ptr [0x0083EBF8]
        c.eax = R32(0x922EA4u);  // 001DC514 mov eax, [0x00922EA4]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 001DC519 movss [esp+0x38], xmm0
        c.ecx = R32(c.esp + 0x38u);  // 001DC51F mov ecx, [esp+0x38]
        Push(c, c.eax);  // 001DC523 push eax
        Push(c, c.ecx);  // 001DC524 push ecx
        CallAt(c, 0x0018C430, 0x001DC52A);  // 001DC525 call 0x0018C430
        c.esp = c.esp + 0x4u;  // 001DC52A add esp, 0x04
        c.eax = c.esp;  // 001DC52D mov eax, esp
        W32(c.eax, c.esi);  // 001DC52F mov [eax], esi
        CallAt(c, 0x001C5C60, 0x001DC536);  // 001DC531 call 0x001C5C60
        c.edx = R32(0x92379Cu);  // 001DC536 mov edx, [0x0092379C]
        c.eax = R32(0x9230ECu);  // 001DC53C mov eax, [0x009230EC]
        c.esp = c.esp + 0x4u;  // 001DC541 add esp, 0x04
        Push(c, c.edx);  // 001DC544 push edx
        Push(c, c.eax);  // 001DC545 push eax
        Push(c, c.ecx);  // 001DC546 push ecx
        c.eax = c.esp;  // 001DC547 mov eax, esp
        W32(c.eax, c.esi);  // 001DC549 mov [eax], esi
        CallAt(c, 0x001C5F20, 0x001DC550);  // 001DC54B call 0x001C5F20
        c.esp = c.esp + 0xCu;  // 001DC550 add esp, 0x0C
    }
    c.eax = R32(0x922EFCu);  // 001DC553 mov eax, [0x00922EFC]
    c.ecx = R32(c.eax + 0x190u);  // 001DC558 mov ecx, [eax+0x190]
    c.edx = 0u;  // 001DC55E xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(0xAu)) ? 1u : 0u);  // 001DC563 setnle dl
    c.ecx = c.edx;  // 001DC566 mov ecx, edx
    if (c.ecx != 0) {  // 001DC56A jz 0x001DC5B9
        Push(c, c.ecx);  // 001DC56C push ecx
        W32(c.eax + 0x190u, 0x0u);  // 001DC56D mov dword ptr [eax+0x190], 0x00
        c.ecx = R32(0x922E84u);  // 001DC577 mov ecx, [0x00922E84]
        W32(c.esp + 0x30u, c.esp);  // 001DC57D mov [esp+0x30], esp
        c.eax = c.esp;  // 001DC581 mov eax, esp
        Push(c, c.ecx);  // 001DC583 push ecx
        W32(c.eax, c.ecx);  // 001DC584 mov [eax], ecx
        c.ecx = c.esp;  // 001DC586 mov ecx, esp
        W32(c.esp + 0x34u, c.esp);  // 001DC588 mov [esp+0x34], esp
        Push(c, 0x922E90u);  // 001DC58C push 0x922E90
        CallAt(c, 0x0011D5E0, 0x001DC596);  // 001DC591 call 0x0011D5E0
        Push(c, c.ecx);  // 001DC596 push ecx
        c.eax = c.esp;  // 001DC597 mov eax, esp
        W32(c.esp + 0x38u, c.esp);  // 001DC599 mov [esp+0x38], esp
        Push(c, c.ecx);  // 001DC59D push ecx
        W32(c.eax, 0x0u);  // 001DC59E mov dword ptr [eax], 0x00
        c.eax = c.esp;  // 001DC5A4 mov eax, esp
        c.edx = c.esp + 0x38u;  // 001DC5A6 lea edx, [esp+0x38]
        W32(c.esp + 0x3Cu, c.esp);  // 001DC5AA mov [esp+0x3C], esp
        Push(c, c.edx);  // 001DC5AE push edx
        W32(c.eax, c.esi);  // 001DC5AF mov [eax], esi
        CallAt(c, 0x001D4A40, 0x001DC5B6);  // 001DC5B1 call 0x001D4A40
        c.esp = c.esp + 0x14u;  // 001DC5B6 add esp, 0x14
    }
    c.ecx = R32(c.esp + 0x54u);  // 001DC5B9 mov ecx, [esp+0x54]
    c.edx = R32(c.esp + 0x58u);  // 001DC5BD mov edx, [esp+0x58]
    c.esp = c.esp - 0xCu;  // 001DC5C1 sub esp, 0x0C
    c.eax = c.esp;  // 001DC5C4 mov eax, esp
    W32(c.eax, c.ecx);  // 001DC5C6 mov [eax], ecx
    c.ecx = R32(c.esp + 0x68u);  // 001DC5C8 mov ecx, [esp+0x68]
    W32(c.eax + 0x4u, c.edx);  // 001DC5CC mov [eax+0x04], edx
    c.edx = R32(0x922EA8u);  // 001DC5CF mov edx, [0x00922EA8]
    Push(c, c.edx);  // 001DC5D5 push edx
    Push(c, c.ecx);  // 001DC5D6 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 001DC5D7 mov [eax+0x08], ecx
    c.eax = c.esp;  // 001DC5DA mov eax, esp
    W32(c.eax, c.esi);  // 001DC5DC mov [eax], esi
    c.eax = c.esp + 0x3Cu;  // 001DC5DE lea eax, [esp+0x3C]
    W32(c.esp + 0x40u, c.esp);  // 001DC5E2 mov [esp+0x40], esp
    Push(c, c.eax);  // 001DC5E6 push eax
    CallAt(c, 0x001C9FC0, 0x001DC5EC);  // 001DC5E7 call 0x001C9FC0
    c.esp = c.esp + 0x18u;  // 001DC5EC add esp, 0x18
loc_001DC5EF:
    Push(c, c.esi);  // 001DC5EF push esi
    CallAt(c, R32(0x92271Cu), 0x001DC5F6);  // 001DC5F0 call [0x0092271C]
    c.esp = c.esp + 0x4u;  // 001DC5F6 add esp, 0x04
    if (c.eax == 0) goto loc_001DC1A0;  // 001DC5FB jz 0x001DC1A0
loc_001DC601:
    c.ecx = c.esp + 0x48u;  // 001DC601 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 001DC605 push ecx
    c.ecx = c.esp + 0x8Cu;  // 001DC606 lea ecx, [esp+0x8C]
    CallAt(c, 0x0011B2D0, 0x001DC612);  // 001DC60D call 0x0011B2D0
    c.ebp = R32(c.esp + 0x14u);  // 001DC612 mov ebp, [esp+0x14]
    Push(c, 0x83208Cu);  // 001DC616 push 0x83208C
    c.ebp = c.ebp | 0x1u;  // 001DC61B or ebp, 0x01
    Push(c, c.eax);  // 001DC61E push eax
    W8(c.esp + 0x88u, uint8_t(0x4u));  // 001DC61F mov byte ptr [esp+0x88], 0x04
    W32(c.esp + 0x1Cu, c.ebp);  // 001DC627 mov [esp+0x1C], ebp
    CallAt(c, 0x0011D7C0, 0x001DC630);  // 001DC62B call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001DC630 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001DC8E8;  // 001DC635 jz 0x001DC8E8
    Push(c, c.esi);  // 001DC63B push esi
    CallAt(c, R32(0x92271Cu), 0x001DC642);  // 001DC63C call [0x0092271C]
    c.esp = c.esp + 0x4u;  // 001DC642 add esp, 0x04
    if (c.eax != 0) goto loc_001DC8E8;  // 001DC647 jnz 0x001DC8E8
    Push(c, 0x3F800000u);  // 001DC64D push 0x3F800000
    CallAt(c, R32(0x922230u), 0x001DC658);  // 001DC652 call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 001DC658 fld [0x0083EB24]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 001DC65E fxch st1
    c.esp = c.esp + 0x4u;  // 001DC660 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001DC663 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001DC665 fstp st0
    if (!(da > db)) goto loc_001DC8E8;  // 001DC667 jbe 0x001DC8E8
    SetLow8(c.ebx, 0x1u);  // 001DC66D mov bl, 0x01
    goto loc_001DC8EA;  // 001DC66F jmp 0x001DC8EA
loc_001DC674:
    c.ecx = c.esp + 0x40u;  // 001DC674 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 001DC678 push ecx
    W32(c.eax, c.esi);  // 001DC679 mov [eax], esi
    CallAt(c, 0x001A1040, 0x001DC680);  // 001DC67B call 0x001A1040
    c.edx = R32(c.esp + 0x44u);  // 001DC680 mov edx, [esp+0x44]
    c.esp = c.esp + 0x8u;  // 001DC684 add esp, 0x08
    SetLow8(c.eax, (c.edx == 0x315AEFu) ? 1u : 0u);  // 001DC68D setz al
    if ((c.eax & 0xFF) == 0) goto loc_001DC5EF;  // 001DC692 jz 0x001DC5EF
    Push(c, 0x64u);  // 001DC698 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001DC6A0);  // 001DC69A call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001DC6A0 add esp, 0x04
    if (int32_t(c.eax) >= int32_t(0x46u)) goto loc_001DC5EF;  // 001DC6A6 jnl 0x001DC5EF
    Push(c, c.esi);  // 001DC6AC push esi
    CallAt(c, R32(0x922780u), 0x001DC6B3);  // 001DC6AD call [0x00922780]
    c.esp = c.esp + 0x4u;  // 001DC6B3 add esp, 0x04
    if (c.eax == 0) goto loc_001DC5EF;  // 001DC6B8 jz 0x001DC5EF
    Push(c, 0x826C00u);  // 001DC6BE push 0x826C00
    c.ecx = c.esp + 0x44u;  // 001DC6C3 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x001DC6CC);  // 001DC6C7 call 0x0011EB50
    Push(c, c.esi);  // 001DC6CC push esi
    W8(c.esp + 0x84u, uint8_t(0x3u));  // 001DC6CD mov byte ptr [esp+0x84], 0x03
    CallAt(c, 0x0011DB20, 0x001DC6DA);  // 001DC6D5 call 0x0011DB20
    c.edi = c.eax;  // 001DC6DA mov edi, eax
    c.esp = c.esp + 0x4u;  // 001DC6DC add esp, 0x04
    if (c.edi == 0) {  // 001DC6E1 jnz 0x001DC6E8
        c.edi = 0x922E94u;  // 001DC6E3 mov edi, 0x922E94
    }
    Push(c, 0x764918AEu);  // 001DC6E8 push 0x764918AE
    c.ecx = c.edi;  // 001DC6ED mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001DC6F4);  // 001DC6EF call 0x0011DB70
    if (c.eax == 0) {  // 001DC6F6 jnz 0x001DC70A
        c.eax = R32(0x922EB4u);  // 001DC6F8 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001DC6FD push eax
        Push(c, 0x764918AEu);  // 001DC6FE push 0x764918AE
        c.ecx = c.edi;  // 001DC703 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001DC70A);  // 001DC705 call 0x0011EA10
    }
    c.ecx = c.esp + 0x40u;  // 001DC70A lea ecx, [esp+0x40]
    W8(c.esp + 0x80u, uint8_t(0x0u));  // 001DC70E mov byte ptr [esp+0x80], 0x00
    CallAt(c, 0x0011D640, 0x001DC71B);  // 001DC716 call 0x0011D640
    goto loc_001DC720;  // 001DC71B jmp 0x001DC720
loc_001DC720:
    Push(c, c.esi);  // 001DC720 push esi
    CallAt(c, 0x0011DB20, 0x001DC726);  // 001DC721 call 0x0011DB20
    c.edi = c.eax;  // 001DC726 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001DC728 add esp, 0x04
    if (c.edi == 0) {  // 001DC72D jnz 0x001DC734
        c.edi = 0x922E94u;  // 001DC72F mov edi, 0x922E94
    }
    Push(c, 0xFEDDBEAu);  // 001DC734 push 0xFEDDBEA
    c.ecx = c.edi;  // 001DC739 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001DC740);  // 001DC73B call 0x0011DB70
    if (c.eax == 0) {  // 001DC742 jnz 0x001DC756
        c.eax = R32(0x922EC0u);  // 001DC744 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001DC749 push eax
        Push(c, 0xFEDDBEAu);  // 001DC74A push 0xFEDDBEA
        c.ecx = c.edi;  // 001DC74F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001DC756);  // 001DC751 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 001DC756 mov eax, [eax]
    c.edx = 0u;  // 001DC758 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 001DC75C setnle dl
    c.eax = c.edx;  // 001DC75F mov eax, edx
    if (c.eax == 0) goto loc_001DC5EF;  // 001DC763 jz 0x001DC5EF
    Push(c, c.ecx);  // 001DC769 push ecx
    c.ecx = c.esp;  // 001DC76A mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 001DC76C mov [esp+0x30], esp
    Push(c, 0x826BECu);  // 001DC770 push 0x826BEC
    CallAt(c, 0x0011EB50, 0x001DC77A);  // 001DC775 call 0x0011EB50
    Push(c, c.ecx);  // 001DC77A push ecx
    c.eax = c.esp;  // 001DC77B mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001DC77D mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 001DC781 mov [eax], esi
    CallAt(c, 0x001D5F70, 0x001DC788);  // 001DC783 call 0x001D5F70
    Push(c, 0x3F333333u);  // 001DC788 push 0x3F333333
    CallAt(c, R32(0x922230u), 0x001DC793);  // 001DC78D call [0x00922230]
    LoadSS(c, 0, R32(0x922EACu));  // 001DC793 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(0x922EA4u);  // 001DC79B mov ecx, [0x00922EA4]
    { uint32_t ea = (uint32_t)(0x83ECA0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 001DC7A1 fadd [0x0083ECA0]
    c.esp = c.esp + 0xCu;  // 001DC7A7 add esp, 0x0C
    W32(0x92379Cu, c.ecx);  // 001DC7AA mov [0x0092379C], ecx
    FstpF(c, c.esp + 0x44u);  // 001DC7B0 fstp [esp+0x44]
    c.eax = R32(c.esp + 0x44u);  // 001DC7B4 mov eax, [esp+0x44]
    W32(c.esp + 0x2Cu, c.eax);  // 001DC7B8 mov [esp+0x2C], eax
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 001DC7BC movss xmm1, dword ptr [esp+0x2C]
    c.edx = c.eax;  // 001DC7C2 mov edx, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001DC7C7 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(0x9230ECu, c.edx);  // 001DC7CB mov [0x009230EC], edx
    if (!EvenParity(ua & ub)) {  // 001DC7D1 jp 0x001DC7E9
        LoadSS(c, 1, R32(0x83EBF8u));  // 001DC7D3 movss xmm1, dword ptr [0x0083EBF8]
        W32(0x9230ECu, c.xmm[1].u[0]);  // 001DC7DB movss [0x009230EC], xmm1
        c.edx = R32(0x9230ECu);  // 001DC7E3 mov edx, [0x009230EC]
    }
    W32(c.esp + 0x2Cu, c.ecx);  // 001DC7E9 mov [esp+0x2C], ecx
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 001DC7ED movss xmm1, dword ptr [esp+0x2C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001DC7F6 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001DC846;  // 001DC7FA jp 0x001DC846
    LoadSS(c, 0, R32(0x83EBA8u));  // 001DC7FC movss xmm0, dword ptr [0x0083EBA8]
    W32(0x92379Cu, c.xmm[0].u[0]);  // 001DC804 movss [0x0092379C], xmm0
    c.eax = R32(0x92379Cu);  // 001DC80C mov eax, [0x0092379C]
    W32(c.esp + 0x2Cu, c.edx);  // 001DC811 mov [esp+0x2C], edx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 001DC815 movss xmm0, dword ptr [esp+0x2C]
    W32(c.esp + 0x28u, c.eax);  // 001DC81B mov [esp+0x28], eax
    if (c.xmm[0].f[0] > F(c.esp + 0x28u)) {  // 001DC824 jbe 0x001DC82D
        c.eax = 0x1u;  // 001DC826 mov eax, 0x01
        goto loc_001DC82F;  // 001DC82B jmp 0x001DC82F
    }
    c.eax = 0u;  // 001DC82D xor eax, eax
loc_001DC82F:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001DC82F cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001DC83A lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001DC846;  // 001DC83E jnp 0x001DC846
    W32(0x92379Cu, c.edx);  // 001DC840 mov [0x0092379C], edx
loc_001DC846:
    Push(c, c.ecx);  // 001DC846 push ecx
    c.eax = c.esp;  // 001DC847 mov eax, esp
    W32(c.eax, c.esi);  // 001DC849 mov [eax], esi
    CallAt(c, 0x001C5C60, 0x001DC850);  // 001DC84B call 0x001C5C60
    c.ecx = R32(0x92379Cu);  // 001DC850 mov ecx, [0x0092379C]
    c.edx = R32(0x9230ECu);  // 001DC856 mov edx, [0x009230EC]
    c.esp = c.esp + 0x4u;  // 001DC85C add esp, 0x04
    Push(c, c.ecx);  // 001DC85F push ecx
    Push(c, c.edx);  // 001DC860 push edx
    Push(c, c.ecx);  // 001DC861 push ecx
    c.eax = c.esp;  // 001DC862 mov eax, esp
    W32(c.eax, c.esi);  // 001DC864 mov [eax], esi
    CallAt(c, 0x001C5F20, 0x001DC86B);  // 001DC866 call 0x001C5F20
    c.ecx = R32(0x922E84u);  // 001DC86B mov ecx, [0x00922E84]
    c.esp = c.esp + 0x8u;  // 001DC871 add esp, 0x08
    W32(c.esp + 0x30u, c.esp);  // 001DC874 mov [esp+0x30], esp
    c.eax = c.esp;  // 001DC878 mov eax, esp
    Push(c, c.ecx);  // 001DC87A push ecx
    W32(c.eax, c.ecx);  // 001DC87B mov [eax], ecx
    c.ecx = c.esp;  // 001DC87D mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001DC87F mov [esp+0x34], esp
    Push(c, 0x922E90u);  // 001DC883 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001DC88D);  // 001DC888 call 0x0011D5E0
    Push(c, c.ecx);  // 001DC88D push ecx
    c.eax = c.esp;  // 001DC88E mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001DC890 mov [esp+0x38], esp
    Push(c, c.ecx);  // 001DC894 push ecx
    W32(c.eax, 0x0u);  // 001DC895 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 001DC89B mov eax, esp
    c.edx = c.esp + 0x38u;  // 001DC89D lea edx, [esp+0x38]
    W32(c.esp + 0x3Cu, c.esp);  // 001DC8A1 mov [esp+0x3C], esp
    Push(c, c.edx);  // 001DC8A5 push edx
    W32(c.eax, c.esi);  // 001DC8A6 mov [eax], esi
    CallAt(c, 0x001D4A40, 0x001DC8AD);  // 001DC8A8 call 0x001D4A40
    c.ecx = R32(c.esp + 0x68u);  // 001DC8AD mov ecx, [esp+0x68]
    c.edx = R32(c.esp + 0x6Cu);  // 001DC8B1 mov edx, [esp+0x6C]
    c.esp = c.esp + 0x8u;  // 001DC8B5 add esp, 0x08
    c.eax = c.esp;  // 001DC8B8 mov eax, esp
    W32(c.eax, c.ecx);  // 001DC8BA mov [eax], ecx
    c.ecx = R32(c.esp + 0x68u);  // 001DC8BC mov ecx, [esp+0x68]
    W32(c.eax + 0x4u, c.edx);  // 001DC8C0 mov [eax+0x04], edx
    c.edx = R32(0x922EA8u);  // 001DC8C3 mov edx, [0x00922EA8]
    Push(c, c.edx);  // 001DC8C9 push edx
    Push(c, c.ecx);  // 001DC8CA push ecx
    W32(c.eax + 0x8u, c.ecx);  // 001DC8CB mov [eax+0x08], ecx
    c.eax = c.esp;  // 001DC8CE mov eax, esp
    W32(c.eax, c.esi);  // 001DC8D0 mov [eax], esi
    c.eax = c.esp + 0x64u;  // 001DC8D2 lea eax, [esp+0x64]
    W32(c.esp + 0x40u, c.esp);  // 001DC8D6 mov [esp+0x40], esp
    Push(c, c.eax);  // 001DC8DA push eax
    CallAt(c, 0x001C9FC0, 0x001DC8E0);  // 001DC8DB call 0x001C9FC0
    c.esp = c.esp + 0x18u;  // 001DC8E0 add esp, 0x18
    goto loc_001DC720;  // 001DC8E3 jmp 0x001DC720
loc_001DC8E8:
    SetLow8(c.ebx, 0u);  // 001DC8E8 xor bl, bl
loc_001DC8EA:
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x1u;
    W32(c.esp + 0x80u, 0x0u);  // 001DC8EF mov dword ptr [esp+0x80], 0x00
    if ((ua & ub) != 0) {  // 001DC8FA jz 0x001DC910
        c.eax = R32(c.esp + 0x14u);  // 001DC8FC mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFFEu;  // 001DC900 and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0x48u;  // 001DC903 lea ecx, [esp+0x48]
        W32(c.esp + 0x14u, c.eax);  // 001DC907 mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x001DC910);  // 001DC90B call 0x0011D640
    }
    if ((c.ebx & 0xFF) != 0) {  // 001DC912 jz 0x001DC99C
        c.eax = R32(c.esp + 0x54u);  // 001DC918 mov eax, [esp+0x54]
        c.ecx = R32(c.esp + 0x58u);  // 001DC91C mov ecx, [esp+0x58]
        c.esp = c.esp - 0xCu;  // 001DC920 sub esp, 0x0C
        c.edx = c.esp;  // 001DC923 mov edx, esp
        W32(c.edx, c.eax);  // 001DC925 mov [edx], eax
        c.eax = R32(c.esp + 0x68u);  // 001DC927 mov eax, [esp+0x68]
        W32(c.edx + 0x4u, c.ecx);  // 001DC92B mov [edx+0x04], ecx
        c.ecx = R32(0x922EA8u);  // 001DC92E mov ecx, [0x00922EA8]
        Push(c, c.ecx);  // 001DC934 push ecx
        Push(c, c.ecx);  // 001DC935 push ecx
        W32(c.edx + 0x8u, c.eax);  // 001DC936 mov [edx+0x08], eax
        c.eax = c.esp;  // 001DC939 mov eax, esp
        c.edx = c.esp + 0x40u;  // 001DC93B lea edx, [esp+0x40]
        W32(c.esp + 0x64u, c.esp);  // 001DC93F mov [esp+0x64], esp
        Push(c, c.edx);  // 001DC943 push edx
        W32(c.eax, c.esi);  // 001DC944 mov [eax], esi
        CallAt(c, 0x001C9FC0, 0x001DC94B);  // 001DC946 call 0x001C9FC0
        Push(c, c.esi);  // 001DC94B push esi
        CallAt(c, R32(0x92271Cu), 0x001DC952);  // 001DC94C call [0x0092271C]
        c.esp = c.esp + 0x1Cu;  // 001DC952 add esp, 0x1C
        if (c.eax != 0) goto loc_001DC150;  // 001DC957 jnz 0x001DC150
        c.eax = R32(0x922EA8u);  // 001DC95D mov eax, [0x00922EA8]
        LoadSS(c, 0, R32(0x83ECA0u));  // 001DC962 movss xmm0, dword ptr [0x0083ECA0]
        Push(c, c.eax);  // 001DC96A push eax
        Push(c, c.ecx);  // 001DC96B push ecx
        c.eax = c.esp;  // 001DC96C mov eax, esp
        W32(c.esp + 0x58u, c.esp);  // 001DC96E mov [esp+0x58], esp
        Push(c, c.ecx);  // 001DC972 push ecx
        W32(c.eax, c.xmm[0].u[0]);  // 001DC973 movss [eax], xmm0
        c.eax = c.esp;  // 001DC977 mov eax, esp
        W32(c.esp + 0x5Cu, c.esp);  // 001DC979 mov [esp+0x5C], esp
        W32(c.eax, c.esi);  // 001DC97D mov [eax], esi
        CallAt(c, 0x001C99F0, 0x001DC984);  // 001DC97F call 0x001C99F0
        c.esp = c.esp + 0x8u;  // 001DC984 add esp, 0x08
        c.eax = c.esp;  // 001DC987 mov eax, esp
        W32(c.esp + 0x54u, c.esp);  // 001DC989 mov [esp+0x54], esp
        W32(c.eax, c.esi);  // 001DC98D mov [eax], esi
        CallAt(c, 0x001C98D0, 0x001DC994);  // 001DC98F call 0x001C98D0
        c.esp = c.esp + 0x4u;  // 001DC994 add esp, 0x04
        goto loc_001DC150;  // 001DC997 jmp 0x001DC150
    }
    Push(c, c.ecx);  // 001DC99C push ecx
    c.ecx = c.esp;  // 001DC99D mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 001DC99F mov [esp+0x54], esp
    Push(c, 0x826BD4u);  // 001DC9A3 push 0x826BD4
    CallAt(c, 0x0011EB50, 0x001DC9AD);  // 001DC9A8 call 0x0011EB50
    c.edx = R32(c.esp + 0x64u);  // 001DC9AD mov edx, [esp+0x64]
    c.eax = R32(c.esp + 0x68u);  // 001DC9B1 mov eax, [esp+0x68]
    c.esp = c.esp - 0xCu;  // 001DC9B5 sub esp, 0x0C
    c.ecx = c.esp;  // 001DC9B8 mov ecx, esp
    W32(c.ecx, c.edx);  // 001DC9BA mov [ecx], edx
    c.edx = R32(c.esp + 0x78u);  // 001DC9BC mov edx, [esp+0x78]
    W32(c.ecx + 0x4u, c.eax);  // 001DC9C0 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.edx);  // 001DC9C3 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x7Cu);  // 001DC9C6 mov ecx, [esp+0x7C]
    c.edx = R32(c.esp + 0x80u);  // 001DC9CA mov edx, [esp+0x80]
    c.esp = c.esp - 0xCu;  // 001DC9D1 sub esp, 0x0C
    c.eax = c.esp;  // 001DC9D4 mov eax, esp
    W32(c.eax, c.ecx);  // 001DC9D6 mov [eax], ecx
    c.ecx = R32(c.esp + 0x90u);  // 001DC9D8 mov ecx, [esp+0x90]
    W32(c.eax + 0x4u, c.edx);  // 001DC9DF mov [eax+0x04], edx
    Push(c, c.ecx);  // 001DC9E2 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 001DC9E3 mov [eax+0x08], ecx
    c.eax = c.esp;  // 001DC9E6 mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 001DC9E8 mov [esp+0x70], esp
    W32(c.eax, c.esi);  // 001DC9EC mov [eax], esi
    CallAt(c, 0x001D78A0, 0x001DC9F3);  // 001DC9EE call 0x001D78A0
    c.esp = c.esp + 0x20u;  // 001DC9F3 add esp, 0x20
    goto loc_001DC150;  // 001DC9F6 jmp 0x001DC150
}

// BroScr_CornerBCrouchRun2AlertRight (001D10D0): the arrival at a right corner in a crouch, second set of anims: the stop anim, the fields and pose set, a reload, a turn of 90 degrees, then the anims for hiding, looking or staying alert, by chance, combat and suppression
void BroScr_CornerBCrouchRun2AlertRight(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001D10D0 push 0xFFFFFFFF
    Push(c, 0x37187Bu);  // 001D10D2 push 0x37187B
    c.eax = R32(c.fs_base);  // 001D10D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001D10DD push eax
    W32(c.fs_base, c.esp);  // 001D10DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 001D10E5 sub esp, 0x08
    Push(c, c.ebx);  // 001D10E8 push ebx
    Push(c, c.ebp);  // 001D10E9 push ebp
    Push(c, c.esi);  // 001D10EA push esi
    Push(c, c.edi);  // 001D10EB push edi
    Push(c, 0x83ADFCu);  // 001D10EC push 0x83ADFC
    c.ecx = c.esp + 0x14u;  // 001D10F1 lea ecx, [esp+0x14]
    SetLow8(c.ebx, 0u);  // 001D10F5 xor bl, bl
    CallAt(c, 0x0011EB50, 0x001D10FC);  // 001D10F7 call 0x0011EB50
    c.ebp = R32(c.esp + 0x2Cu);  // 001D10FC mov ebp, [esp+0x2C]
    c.esi = R32(c.esp + 0x28u);  // 001D1100 mov esi, [esp+0x28]
    Push(c, 0x0u);  // 001D1104 push 0x00
    Push(c, c.ebp);  // 001D1106 push ebp
    c.eax = c.esp + 0x18u;  // 001D1107 lea eax, [esp+0x18]
    Push(c, c.eax);  // 001D110B push eax
    Push(c, c.esi);  // 001D110C push esi
    W32(c.esp + 0x30u, 0x0u);  // 001D110D mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x922740u), 0x001D111B);  // 001D1115 call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001D111B add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 001D111E lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 001D1122 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001D112F);  // 001D112A call 0x0011D640
    Push(c, c.esi);  // 001D112F push esi
    CallAt(c, 0x0011DB20, 0x001D1135);  // 001D1130 call 0x0011DB20
    c.edi = c.eax;  // 001D1135 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D1137 add esp, 0x04
    if (c.edi == 0) {  // 001D113C jnz 0x001D1143
        c.edi = 0x922E94u;  // 001D113E mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001D1143 push 0xCCEE5C1
    c.ecx = c.edi;  // 001D1148 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D114F);  // 001D114A call 0x0011DB70
    if (c.eax == 0) {  // 001D1151 jnz 0x001D1165
        c.eax = R32(0x922EB4u);  // 001D1153 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D1158 push eax
        Push(c, 0xCCEE5C1u);  // 001D1159 push 0xCCEE5C1
        c.ecx = c.edi;  // 001D115E mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D1165);  // 001D1160 call 0x0011EA10
    }
    if (R32(c.eax) != 0x385D90u) {  // 001D116B jz 0x001D1223
        Push(c, c.ecx);  // 001D1171 push ecx
        c.eax = c.esp;  // 001D1172 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 001D1174 mov [esp+0x30], esp
        W32(c.eax, c.esi);  // 001D1178 mov [eax], esi
        CallAt(c, 0x00196C70, 0x001D117F);  // 001D117A call 0x00196C70
        c.ecx = R32(c.eax);  // 001D117F mov ecx, [eax]
        c.eax = R32(0x8CD7DCu);  // 001D1181 mov eax, [0x008CD7DC]
        Push(c, 0x1u);  // 001D1186 push 0x01
        c.edx = c.ecx;  // 001D1188 mov edx, ecx
        Push(c, c.edx);  // 001D118A push edx
        Push(c, 0x3E800000u);  // 001D118B push 0x3E800000
        Push(c, 0x3F800000u);  // 001D1190 push 0x3F800000
        Push(c, c.eax);  // 001D1195 push eax
        W32(c.esp + 0x44u, c.ecx);  // 001D1196 mov [esp+0x44], ecx
        c.ecx = R32(0x8CE0B8u);  // 001D119A mov ecx, [0x008CE0B8]
        Push(c, c.ecx);  // 001D11A0 push ecx
        Push(c, 0x9A7145F5u);  // 001D11A1 push 0x9A7145F5
        Push(c, c.esi);  // 001D11A6 push esi
        CallAt(c, R32(0x9225E4u), 0x001D11AD);  // 001D11A7 call [0x009225E4]
        c.esp = c.esp + 0x20u;  // 001D11AD add esp, 0x20
        c.ecx = c.esp;  // 001D11B0 mov ecx, esp
        W32(c.esp + 0x30u, c.esp);  // 001D11B2 mov [esp+0x30], esp
        Push(c, 0x922E90u);  // 001D11B6 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x001D11C0);  // 001D11BB call 0x0011D5E0
        Push(c, 0x0u);  // 001D11C0 push 0x00
        c.eax = 0x9A7145F5u;  // 001D11C2 mov eax, 0x9A7145F5
        Push(c, c.eax);  // 001D11C7 push eax
        Push(c, c.ecx);  // 001D11C8 push ecx
        c.eax = c.esp;  // 001D11C9 mov eax, esp
        c.edx = c.esp + 0x3Cu;  // 001D11CB lea edx, [esp+0x3C]
        W32(c.esp + 0x20u, c.esp);  // 001D11CF mov [esp+0x20], esp
        Push(c, c.edx);  // 001D11D3 push edx
        W32(c.eax, c.esi);  // 001D11D4 mov [eax], esi
        CallAt(c, 0x001ADA20, 0x001D11DB);  // 001D11D6 call 0x001ADA20
        c.esp = c.esp + 0x14u;  // 001D11DB add esp, 0x14
        c.ecx = c.esp + 0x2Cu;  // 001D11DE lea ecx, [esp+0x2C]
        CallAt(c, 0x0011D640, 0x001D11E7);  // 001D11E2 call 0x0011D640
        Push(c, c.ecx);  // 001D11E7 push ecx
        c.eax = c.esp;  // 001D11E8 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 001D11EA mov [esp+0x30], esp
        W32(c.eax, c.esi);  // 001D11EE mov [eax], esi
        c.eax = c.esp + 0x30u;  // 001D11F0 lea eax, [esp+0x30]
        Push(c, c.eax);  // 001D11F4 push eax
        CallAt(c, 0x001A1510, 0x001D11FA);  // 001D11F5 call 0x001A1510
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001D11FA mov cl, byte ptr [eax]
        c.esp = c.esp + 0x8u;  // 001D11FC add esp, 0x08
        if ((c.ecx & 0xFF) == 0) {  // 001D1201 jnz 0x001D1221
            Push(c, c.ecx);  // 001D1203 push ecx
            c.eax = c.esp;  // 001D1204 mov eax, esp
            W32(c.esp + 0x30u, c.esp);  // 001D1206 mov [esp+0x30], esp
            Push(c, c.ecx);  // 001D120A push ecx
            W32(c.eax, 0x0u);  // 001D120B mov dword ptr [eax], 0x00
            c.eax = c.esp;  // 001D1211 mov eax, esp
            W32(c.esp + 0x34u, c.esp);  // 001D1213 mov [esp+0x34], esp
            W32(c.eax, c.esi);  // 001D1217 mov [eax], esi
            CallAt(c, 0x001A0DC0, 0x001D121E);  // 001D1219 call 0x001A0DC0
            c.esp = c.esp + 0x8u;  // 001D121E add esp, 0x08
        }
        SetLow8(c.ebx, 0x1u);  // 001D1221 mov bl, 0x01
    }
    Push(c, c.esi);  // 001D1223 push esi
    CallAt(c, 0x0011DB20, 0x001D1229);  // 001D1224 call 0x0011DB20
    c.edi = c.eax;  // 001D1229 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D122B add esp, 0x04
    if (c.edi == 0) {  // 001D1230 jnz 0x001D1237
        c.edi = 0x922E94u;  // 001D1232 mov edi, 0x922E94
    }
    Push(c, 0xBFC60F36u);  // 001D1237 push 0xBFC60F36
    c.ecx = c.edi;  // 001D123C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D1243);  // 001D123E call 0x0011DB70
    if (c.eax == 0) {  // 001D1245 jnz 0x001D1259
        c.eax = R32(0x922EB4u);  // 001D1247 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D124C push eax
        Push(c, 0xBFC60F36u);  // 001D124D push 0xBFC60F36
        c.ecx = c.edi;  // 001D1252 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D1259);  // 001D1254 call 0x0011EA10
    }
    Push(c, c.esi);  // 001D1259 push esi
    W32(c.eax, 0x62u);  // 001D125A mov dword ptr [eax], 0x62
    CallAt(c, 0x0011DB20, 0x001D1265);  // 001D1260 call 0x0011DB20
    c.edi = c.eax;  // 001D1265 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D1267 add esp, 0x04
    if (c.edi == 0) {  // 001D126C jnz 0x001D1273
        c.edi = 0x922E94u;  // 001D126E mov edi, 0x922E94
    }
    Push(c, 0x175567A8u);  // 001D1273 push 0x175567A8
    c.ecx = c.edi;  // 001D1278 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D127F);  // 001D127A call 0x0011DB70
    if (c.eax == 0) {  // 001D1281 jnz 0x001D1295
        c.eax = R32(0x922EB4u);  // 001D1283 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D1288 push eax
        Push(c, 0x175567A8u);  // 001D1289 push 0x175567A8
        c.ecx = c.edi;  // 001D128E mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D1295);  // 001D1290 call 0x0011EA10
    }
    Push(c, c.esi);  // 001D1295 push esi
    W32(c.eax, 0xA1CB941Du);  // 001D1296 mov dword ptr [eax], 0xA1CB941D
    CallAt(c, 0x0011DB20, 0x001D12A1);  // 001D129C call 0x0011DB20
    c.edi = c.eax;  // 001D12A1 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D12A3 add esp, 0x04
    if (c.edi == 0) {  // 001D12A8 jnz 0x001D12AF
        c.edi = 0x922E94u;  // 001D12AA mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001D12AF push 0xCCEE5C1
    c.ecx = c.edi;  // 001D12B4 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D12BB);  // 001D12B6 call 0x0011DB70
    if (c.eax == 0) {  // 001D12BD jnz 0x001D12D1
        c.eax = R32(0x922EB4u);  // 001D12BF mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D12C4 push eax
        Push(c, 0xCCEE5C1u);  // 001D12C5 push 0xCCEE5C1
        c.ecx = c.edi;  // 001D12CA mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D12D1);  // 001D12CC call 0x0011EA10
    }
    Push(c, 0x3F000000u);  // 001D12D1 push 0x3F000000
    Push(c, c.esi);  // 001D12D6 push esi
    W32(c.eax, 0x385D90u);  // 001D12D7 mov dword ptr [eax], 0x385D90
    CallAt(c, R32(0x9226B4u), 0x001D12E3);  // 001D12DD call [0x009226B4]
    Push(c, 0xC1165808u);  // 001D12E3 push 0xC1165808
    Push(c, c.esi);  // 001D12E8 push esi
    CallAt(c, R32(0x922DC4u), 0x001D12EF);  // 001D12E9 call [0x00922DC4]
    c.ecx = R32(0x8CF2A0u);  // 001D12EF mov ecx, [0x008CF2A0]
    LoadSS(c, 0, R32(0x83EB24u));  // 001D12F5 movss xmm0, dword ptr [0x0083EB24]
    c.esp = c.esp + 0x10u;  // 001D12FD add esp, 0x10
    Push(c, c.ecx);  // 001D1300 push ecx
    Push(c, c.ecx);  // 001D1301 push ecx
    c.eax = c.esp;  // 001D1302 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001D1304 mov [esp+0x34], esp
    Push(c, c.ecx);  // 001D1308 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001D1309 movss [eax], xmm0
    c.eax = c.esp;  // 001D130D mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001D130F mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 001D1313 mov [eax], esi
    CallAt(c, 0x001C99F0, 0x001D131A);  // 001D1315 call 0x001C99F0
    Push(c, c.esi);  // 001D131A push esi
    CallAt(c, 0x0011DB20, 0x001D1320);  // 001D131B call 0x0011DB20
    c.edi = c.eax;  // 001D1320 mov edi, eax
    c.esp = c.esp + 0x10u;  // 001D1322 add esp, 0x10
    if (c.edi == 0) {  // 001D1327 jnz 0x001D132E
        c.edi = 0x922E94u;  // 001D1329 mov edi, 0x922E94
    }
    Push(c, 0x602384D4u);  // 001D132E push 0x602384D4
    c.ecx = c.edi;  // 001D1333 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D133A);  // 001D1335 call 0x0011DB70
    if (c.eax == 0) {  // 001D133C jnz 0x001D1359
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 001D133E mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x2Cu, uint8_t((c.edx & 0xFF)));  // 001D1344 mov byte ptr [esp+0x2C], dl
        c.eax = R32(c.esp + 0x2Cu);  // 001D1348 mov eax, [esp+0x2C]
        Push(c, c.eax);  // 001D134C push eax
        Push(c, 0x602384D4u);  // 001D134D push 0x602384D4
        c.ecx = c.edi;  // 001D1352 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D1359);  // 001D1354 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_001D145E;  // 001D135C jz 0x001D145E
    Push(c, 0x83ADFCu);  // 001D1362 push 0x83ADFC
    c.ecx = c.esp + 0x2Cu;  // 001D1367 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x001D1370);  // 001D136B call 0x0011EB50
    W32(c.esp + 0x2Cu, c.ebp);  // 001D1370 mov [esp+0x2C], ebp
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 001D1374 fld [esp+0x2C]
    { uint32_t ea = (uint32_t)(0x83EB64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001D1378 fadd [0x0083EB64]
    Push(c, 0x0u);  // 001D137E push 0x00
    c.edx = c.esp + 0x2Cu;  // 001D1380 lea edx, [esp+0x2C]
    W32(c.esp + 0x24u, 0x1u);  // 001D1384 mov dword ptr [esp+0x24], 0x01
    FstpF(c, c.esp + 0x30u);  // 001D138C fstp [esp+0x30]
    c.ecx = R32(c.esp + 0x30u);  // 001D1390 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 001D1394 push ecx
    Push(c, c.edx);  // 001D1395 push edx
    Push(c, c.esi);  // 001D1396 push esi
    CallAt(c, R32(0x922740u), 0x001D139D);  // 001D1397 call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001D139D add esp, 0x10
    c.ecx = c.esp + 0x28u;  // 001D13A0 lea ecx, [esp+0x28]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 001D13A4 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001D13B1);  // 001D13AC call 0x0011D640
    Push(c, 0x64u);  // 001D13B1 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001D13B9);  // 001D13B3 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001D13B9 add esp, 0x04
    Push(c, c.ecx);  // 001D13BC push ecx
    ua = c.eax; ub = 0x5Au;
    c.eax = c.esp;  // 001D13C0 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D13C2 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D13C6 mov [eax], esi
    if (int32_t(ua) < int32_t(ub)) {  // 001D13C8 jnl 0x001D13F3
        CallAt(c, 0x00196C70, 0x001D13CF);  // 001D13CA call 0x00196C70
        c.eax = R32(c.eax);  // 001D13CF mov eax, [eax]
        c.edx = R32(0x8CD7DCu);  // 001D13D1 mov edx, [0x008CD7DC]
        Push(c, 0x1u);  // 001D13D7 push 0x01
        c.ecx = c.eax;  // 001D13D9 mov ecx, eax
        Push(c, c.ecx);  // 001D13DB push ecx
        Push(c, 0x3DCCCCCDu);  // 001D13DC push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001D13E1 push 0x3F800000
        W32(c.esp + 0x3Cu, c.eax);  // 001D13E6 mov [esp+0x3C], eax
        c.eax = R32(0x8CDA28u);  // 001D13EA mov eax, [0x008CDA28]
        Push(c, c.edx);  // 001D13EF push edx
        Push(c, c.eax);  // 001D13F0 push eax
        goto loc_001D141A;  // 001D13F1 jmp 0x001D141A
    }
    CallAt(c, 0x00196C70, 0x001D13F8);  // 001D13F3 call 0x00196C70
    c.ecx = R32(c.eax);  // 001D13F8 mov ecx, [eax]
    c.eax = R32(0x8CD7DCu);  // 001D13FA mov eax, [0x008CD7DC]
    Push(c, 0x1u);  // 001D13FF push 0x01
    c.edx = c.ecx;  // 001D1401 mov edx, ecx
    Push(c, c.edx);  // 001D1403 push edx
    Push(c, 0x3DCCCCCDu);  // 001D1404 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D1409 push 0x3F800000
    W32(c.esp + 0x3Cu, c.ecx);  // 001D140E mov [esp+0x3C], ecx
    c.ecx = R32(0x8CD9C8u);  // 001D1412 mov ecx, [0x008CD9C8]
    Push(c, c.eax);  // 001D1418 push eax
    Push(c, c.ecx);  // 001D1419 push ecx
loc_001D141A:
    Push(c, 0x9A7145F5u);  // 001D141A push 0x9A7145F5
    Push(c, c.esi);  // 001D141F push esi
    CallAt(c, R32(0x9225E4u), 0x001D1426);  // 001D1420 call [0x009225E4]
    c.esp = c.esp + 0x24u;  // 001D1426 add esp, 0x24
    Push(c, c.ecx);  // 001D1429 push ecx
    c.ecx = c.esp;  // 001D142A mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D142C mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 001D1430 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D143A);  // 001D1435 call 0x0011D5E0
    Push(c, 0x0u);  // 001D143A push 0x00
    c.eax = 0x9A7145F5u;  // 001D143C mov eax, 0x9A7145F5
    Push(c, c.eax);  // 001D1441 push eax
    Push(c, c.ecx);  // 001D1442 push ecx
    c.eax = c.esp;  // 001D1443 mov eax, esp
    c.edx = c.esp + 0x38u;  // 001D1445 lea edx, [esp+0x38]
    W32(c.esp + 0x3Cu, c.esp);  // 001D1449 mov [esp+0x3C], esp
    Push(c, c.edx);  // 001D144D push edx
    W32(c.eax, c.esi);  // 001D144E mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D1455);  // 001D1450 call 0x001ADA20
    c.ecx = c.esp + 0x3Cu;  // 001D1455 lea ecx, [esp+0x3C]
    goto loc_001D193B;  // 001D1459 jmp 0x001D193B
loc_001D145E:
    Push(c, c.ecx);  // 001D145E push ecx
    c.eax = c.esp;  // 001D145F mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001D1461 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 001D1465 mov [eax], esi
    c.eax = c.esp + 0x30u;  // 001D1467 lea eax, [esp+0x30]
    Push(c, c.eax);  // 001D146B push eax
    CallAt(c, 0x001A1510, 0x001D1471);  // 001D146C call 0x001A1510
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001D1471 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001D1473 add esp, 0x08
    ua = (c.ecx & 0xFF);
    Push(c, c.ecx);  // 001D1478 push ecx
    c.eax = c.esp;  // 001D1479 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001D147B mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 001D147F mov [eax], esi
    if (ua == 0) goto loc_001D1750;  // 001D1481 jz 0x001D1750
    CallAt(c, 0x00190070, 0x001D148C);  // 001D1487 call 0x00190070
    c.ecx = R32(c.eax);  // 001D148C mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001D148E add esp, 0x04
    if (c.ecx != 0xC028584Cu) goto loc_001D1520;  // 001D1497 jnz 0x001D1520
    if ((c.ebx & 0xFF) != 0) goto loc_001D1520;  // 001D149F jnz 0x001D1520
    Push(c, c.ecx);  // 001D14A1 push ecx
    c.eax = c.esp;  // 001D14A2 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001D14A4 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 001D14A8 mov [eax], esi
    CallAt(c, 0x00196C70, 0x001D14AF);  // 001D14AA call 0x00196C70
    c.ecx = R32(c.eax);  // 001D14AF mov ecx, [eax]
    c.eax = R32(0x8CD7DCu);  // 001D14B1 mov eax, [0x008CD7DC]
    c.edx = c.ecx;  // 001D14B6 mov edx, ecx
    Push(c, c.edx);  // 001D14B8 push edx
    Push(c, 0x3DCCCCCDu);  // 001D14B9 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D14BE push 0x3F800000
    Push(c, c.eax);  // 001D14C3 push eax
    W32(c.esp + 0x40u, c.ecx);  // 001D14C4 mov [esp+0x40], ecx
    c.ecx = R32(0x8CD9F8u);  // 001D14C8 mov ecx, [0x008CD9F8]
    Push(c, c.ecx);  // 001D14CE push ecx
    c.edx = c.esp + 0x28u;  // 001D14CF lea edx, [esp+0x28]
    Push(c, c.edx);  // 001D14D3 push edx
    c.eax = c.esp + 0x44u;  // 001D14D4 lea eax, [esp+0x44]
    Push(c, c.eax);  // 001D14D8 push eax
    W32(c.esp + 0x30u, 0x9B0142C5u);  // 001D14D9 mov dword ptr [esp+0x30], 0x9B0142C5
    CallAt(c, 0x0011A460, 0x001D14E6);  // 001D14E1 call 0x0011A460
    c.esp = c.esp + 0x1Cu;  // 001D14E6 add esp, 0x1C
    c.ecx = c.esp;  // 001D14E9 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D14EB mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 001D14EF push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D14F9);  // 001D14F4 call 0x0011D5E0
    Push(c, 0x0u);  // 001D14F9 push 0x00
    c.eax = 0x9B0142C5u;  // 001D14FB mov eax, 0x9B0142C5
    Push(c, c.eax);  // 001D1500 push eax
    Push(c, c.ecx);  // 001D1501 push ecx
    c.eax = c.esp;  // 001D1502 mov eax, esp
    c.ecx = c.esp + 0x38u;  // 001D1504 lea ecx, [esp+0x38]
    W32(c.esp + 0x3Cu, c.esp);  // 001D1508 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 001D150C push ecx
    W32(c.eax, c.esi);  // 001D150D mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D1514);  // 001D150F call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001D1514 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 001D1517 lea ecx, [esp+0x28]
    CallAt(c, 0x0011D640, 0x001D1520);  // 001D151B call 0x0011D640
loc_001D1520:
    Push(c, c.ecx);  // 001D1520 push ecx
    c.eax = c.esp;  // 001D1521 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D1523 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D1527 mov [eax], esi
    CallAt(c, 0x00190070, 0x001D152E);  // 001D1529 call 0x00190070
    W32(c.eax, 0x6279A34u);  // 001D152E mov dword ptr [eax], 0x6279A34
    c.eax = c.esp;  // 001D1534 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D1536 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D153A mov [eax], esi
    CallAt(c, 0x00196C70, 0x001D1541);  // 001D153C call 0x00196C70
    c.edx = R32(c.eax);  // 001D1541 mov edx, [eax]
    c.ecx = R32(0x8CD7DCu);  // 001D1543 mov ecx, [0x008CD7DC]
    Push(c, 0x0u);  // 001D1549 push 0x00
    c.eax = c.edx;  // 001D154B mov eax, edx
    Push(c, c.eax);  // 001D154D push eax
    Push(c, 0x3DCCCCCDu);  // 001D154E push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D1553 push 0x3F800000
    Push(c, c.ecx);  // 001D1558 push ecx
    W32(c.esp + 0x40u, c.edx);  // 001D1559 mov [esp+0x40], edx
    c.edx = R32(0x8CDFBCu);  // 001D155D mov edx, [0x008CDFBC]
    Push(c, c.edx);  // 001D1563 push edx
    Push(c, 0x9A7145F5u);  // 001D1564 push 0x9A7145F5
    Push(c, c.esi);  // 001D1569 push esi
    CallAt(c, R32(0x9225E4u), 0x001D1570);  // 001D156A call [0x009225E4]
    Push(c, 0x40800000u);  // 001D1570 push 0x40800000
    CallAt(c, R32(0x922230u), 0x001D157B);  // 001D1575 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001D157B fadd [0x0083EBA8]
    FstpF(c, c.esp + 0x50u);  // 001D1581 fstp [esp+0x50]
    c.eax = R32(c.esp + 0x50u);  // 001D1585 mov eax, [esp+0x50]
    Push(c, c.eax);  // 001D1589 push eax
    CallAt(c, 0x0011E4F0, 0x001D158F);  // 001D158A call 0x0011E4F0
    Push(c, 0x64u);  // 001D158F push 0x64
    CallAt(c, R32(0x92222Cu), 0x001D1597);  // 001D1591 call [0x0092222C]
    c.ecx = 0u;  // 001D1597 xor ecx, ecx
    c.esp = c.esp + 0x30u;  // 001D1599 add esp, 0x30
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x32u)) ? 1u : 0u);  // 001D159F setl cl
    c.eax = c.ecx;  // 001D15A2 mov eax, ecx
    Push(c, c.ecx);  // 001D15A4 push ecx
    ua = c.eax;
    c.eax = c.esp;  // 001D15A7 mov eax, esp
    W32(c.eax, c.esi);  // 001D15A9 mov [eax], esi
    if (ua != 0) {  // 001D15AB jz 0x001D16E2
        W32(c.esp + 0x30u, c.esp);  // 001D15B1 mov [esp+0x30], esp
        CallAt(c, 0x00196C70, 0x001D15BA);  // 001D15B5 call 0x00196C70
        c.edx = R32(c.eax);  // 001D15BA mov edx, [eax]
        c.ecx = R32(0x8CD7DCu);  // 001D15BC mov ecx, [0x008CD7DC]
        Push(c, 0x1u);  // 001D15C2 push 0x01
        c.eax = c.edx;  // 001D15C4 mov eax, edx
        Push(c, c.eax);  // 001D15C6 push eax
        Push(c, 0x3DCCCCCDu);  // 001D15C7 push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001D15CC push 0x3F800000
        Push(c, c.ecx);  // 001D15D1 push ecx
        W32(c.esp + 0x44u, c.edx);  // 001D15D2 mov [esp+0x44], edx
        c.edx = R32(0x8CDF8Cu);  // 001D15D6 mov edx, [0x008CDF8C]
        Push(c, c.edx);  // 001D15DC push edx
        Push(c, 0x9A7145F5u);  // 001D15DD push 0x9A7145F5
        Push(c, c.esi);  // 001D15E2 push esi
        CallAt(c, R32(0x9225E4u), 0x001D15E9);  // 001D15E3 call [0x009225E4]
        c.esp = c.esp + 0x20u;  // 001D15E9 add esp, 0x20
        c.ecx = c.esp;  // 001D15EC mov ecx, esp
        W32(c.esp + 0x30u, c.esp);  // 001D15EE mov [esp+0x30], esp
        Push(c, 0x922E90u);  // 001D15F2 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x001D15FC);  // 001D15F7 call 0x0011D5E0
        Push(c, 0x0u);  // 001D15FC push 0x00
        c.eax = 0x9A7145F5u;  // 001D15FE mov eax, 0x9A7145F5
        Push(c, c.eax);  // 001D1603 push eax
        Push(c, c.ecx);  // 001D1604 push ecx
        c.eax = c.esp;  // 001D1605 mov eax, esp
        W32(c.eax, c.esi);  // 001D1607 mov [eax], esi
        c.eax = c.esp + 0x3Cu;  // 001D1609 lea eax, [esp+0x3C]
        W32(c.esp + 0x20u, c.esp);  // 001D160D mov [esp+0x20], esp
        Push(c, c.eax);  // 001D1611 push eax
        CallAt(c, 0x001ADA20, 0x001D1617);  // 001D1612 call 0x001ADA20
        c.esp = c.esp + 0x14u;  // 001D1617 add esp, 0x14
        c.ecx = c.esp + 0x2Cu;  // 001D161A lea ecx, [esp+0x2C]
        CallAt(c, 0x0011D640, 0x001D1623);  // 001D161E call 0x0011D640
        c.ecx = R32(0x8CD7DCu);  // 001D1623 mov ecx, [0x008CD7DC]
        c.edx = R32(0x8CDF44u);  // 001D1629 mov edx, [0x008CDF44]
        Push(c, 0x1u);  // 001D162F push 0x01
        Push(c, 0x3F800000u);  // 001D1631 push 0x3F800000
        Push(c, 0x3DCCCCCDu);  // 001D1636 push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001D163B push 0x3F800000
        Push(c, c.ecx);  // 001D1640 push ecx
        Push(c, c.edx);  // 001D1641 push edx
        Push(c, 0x9A7145F5u);  // 001D1642 push 0x9A7145F5
        Push(c, c.esi);  // 001D1647 push esi
        CallAt(c, R32(0x9225E4u), 0x001D164E);  // 001D1648 call [0x009225E4]
        Push(c, 0x3F800000u);  // 001D164E push 0x3F800000
        CallAt(c, R32(0x922230u), 0x001D1659);  // 001D1653 call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001D1659 fadd [0x0083EBA8]
        FstpF(c, c.esp + 0x4Cu);  // 001D165F fstp [esp+0x4C]
        c.eax = R32(c.esp + 0x4Cu);  // 001D1663 mov eax, [esp+0x4C]
        Push(c, c.eax);  // 001D1667 push eax
        CallAt(c, 0x0011E4F0, 0x001D166D);  // 001D1668 call 0x0011E4F0
        c.esp = c.esp + 0x24u;  // 001D166D add esp, 0x24
        c.eax = c.esp;  // 001D1670 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 001D1672 mov [esp+0x2C], esp
        W32(c.eax, c.esi);  // 001D1676 mov [eax], esi
        CallAt(c, 0x00196C70, 0x001D167D);  // 001D1678 call 0x00196C70
        c.ecx = R32(c.eax);  // 001D167D mov ecx, [eax]
        c.eax = R32(0x8CD7DCu);  // 001D167F mov eax, [0x008CD7DC]
        Push(c, 0x1u);  // 001D1684 push 0x01
        c.edx = c.ecx;  // 001D1686 mov edx, ecx
        Push(c, c.edx);  // 001D1688 push edx
        Push(c, 0x3DCCCCCDu);  // 001D1689 push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001D168E push 0x3F800000
        Push(c, c.eax);  // 001D1693 push eax
        W32(c.esp + 0x40u, c.ecx);  // 001D1694 mov [esp+0x40], ecx
        c.ecx = R32(0x8CDEFCu);  // 001D1698 mov ecx, [0x008CDEFC]
        Push(c, c.ecx);  // 001D169E push ecx
        Push(c, 0x9A7145F5u);  // 001D169F push 0x9A7145F5
        Push(c, c.esi);  // 001D16A4 push esi
        CallAt(c, R32(0x9225E4u), 0x001D16AB);  // 001D16A5 call [0x009225E4]
        c.esp = c.esp + 0x20u;  // 001D16AB add esp, 0x20
        c.ecx = c.esp;  // 001D16AE mov ecx, esp
        W32(c.esp + 0x2Cu, c.esp);  // 001D16B0 mov [esp+0x2C], esp
        Push(c, 0x922E90u);  // 001D16B4 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x001D16BE);  // 001D16B9 call 0x0011D5E0
        Push(c, 0x0u);  // 001D16BE push 0x00
        c.eax = 0x9A7145F5u;  // 001D16C0 mov eax, 0x9A7145F5
        Push(c, c.eax);  // 001D16C5 push eax
        Push(c, c.ecx);  // 001D16C6 push ecx
        c.eax = c.esp;  // 001D16C7 mov eax, esp
        c.edx = c.esp + 0x38u;  // 001D16C9 lea edx, [esp+0x38]
        W32(c.esp + 0x3Cu, c.esp);  // 001D16CD mov [esp+0x3C], esp
        Push(c, c.edx);  // 001D16D1 push edx
        W32(c.eax, c.esi);  // 001D16D2 mov [eax], esi
        CallAt(c, 0x001ADA20, 0x001D16D9);  // 001D16D4 call 0x001ADA20
        c.ecx = c.esp + 0x3Cu;  // 001D16D9 lea ecx, [esp+0x3C]
        goto loc_001D193B;  // 001D16DD jmp 0x001D193B
    }
    W32(c.esp + 0x2Cu, c.esp);  // 001D16E2 mov [esp+0x2C], esp
    CallAt(c, 0x00196C70, 0x001D16EB);  // 001D16E6 call 0x00196C70
    c.eax = R32(c.eax);  // 001D16EB mov eax, [eax]
    c.edx = R32(0x8CD7DCu);  // 001D16ED mov edx, [0x008CD7DC]
    Push(c, 0x1u);  // 001D16F3 push 0x01
    c.ecx = c.eax;  // 001D16F5 mov ecx, eax
    Push(c, c.ecx);  // 001D16F7 push ecx
    Push(c, 0x3DCCCCCDu);  // 001D16F8 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D16FD push 0x3F800000
    Push(c, c.edx);  // 001D1702 push edx
    W32(c.esp + 0x40u, c.eax);  // 001D1703 mov [esp+0x40], eax
    c.eax = R32(0x8CDFE0u);  // 001D1707 mov eax, [0x008CDFE0]
    Push(c, c.eax);  // 001D170C push eax
    Push(c, 0x9A7145F5u);  // 001D170D push 0x9A7145F5
    Push(c, c.esi);  // 001D1712 push esi
    CallAt(c, R32(0x9225E4u), 0x001D1719);  // 001D1713 call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 001D1719 add esp, 0x20
    c.ecx = c.esp;  // 001D171C mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D171E mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 001D1722 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D172C);  // 001D1727 call 0x0011D5E0
    Push(c, 0x0u);  // 001D172C push 0x00
    c.eax = 0x9A7145F5u;  // 001D172E mov eax, 0x9A7145F5
    Push(c, c.eax);  // 001D1733 push eax
    Push(c, c.ecx);  // 001D1734 push ecx
    c.eax = c.esp;  // 001D1735 mov eax, esp
    c.ecx = c.esp + 0x38u;  // 001D1737 lea ecx, [esp+0x38]
    W32(c.esp + 0x3Cu, c.esp);  // 001D173B mov [esp+0x3C], esp
    Push(c, c.ecx);  // 001D173F push ecx
    W32(c.eax, c.esi);  // 001D1740 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D1747);  // 001D1742 call 0x001ADA20
    c.ecx = c.esp + 0x3Cu;  // 001D1747 lea ecx, [esp+0x3C]
    goto loc_001D193B;  // 001D174B jmp 0x001D193B
loc_001D1750:
    CallAt(c, 0x00190070, 0x001D1755);  // 001D1750 call 0x00190070
    c.ecx = R32(c.eax);  // 001D1755 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001D1757 add esp, 0x04
    if (c.ecx == 0xC028584Cu) {  // 001D1760 jnz 0x001D176A
        if ((c.ebx & 0xFF) == 0) goto loc_001D17F8;  // 001D1764 jz 0x001D17F8
    }
    Push(c, c.ecx);  // 001D176A push ecx
    c.eax = c.esp;  // 001D176B mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001D176D mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 001D1771 mov [eax], esi
    CallAt(c, 0x00196C70, 0x001D1778);  // 001D1773 call 0x00196C70
    c.edx = R32(c.eax);  // 001D1778 mov edx, [eax]
    c.ecx = R32(0x8CD7DCu);  // 001D177A mov ecx, [0x008CD7DC]
    Push(c, 0x1u);  // 001D1780 push 0x01
    c.eax = c.edx;  // 001D1782 mov eax, edx
    Push(c, c.eax);  // 001D1784 push eax
    Push(c, 0x3DCCCCCDu);  // 001D1785 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D178A push 0x3F800000
    Push(c, c.ecx);  // 001D178F push ecx
    W32(c.esp + 0x44u, c.edx);  // 001D1790 mov [esp+0x44], edx
    c.edx = R32(0x8CD9E0u);  // 001D1794 mov edx, [0x008CD9E0]
    Push(c, c.edx);  // 001D179A push edx
    Push(c, 0x9B0142C5u);  // 001D179B push 0x9B0142C5
    Push(c, c.esi);  // 001D17A0 push esi
    CallAt(c, R32(0x9225E4u), 0x001D17A7);  // 001D17A1 call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 001D17A7 add esp, 0x20
    c.ecx = c.esp;  // 001D17AA mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 001D17AC mov [esp+0x30], esp
    Push(c, 0x922E90u);  // 001D17B0 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D17BA);  // 001D17B5 call 0x0011D5E0
    Push(c, 0x0u);  // 001D17BA push 0x00
    c.eax = 0x9B0142C5u;  // 001D17BC mov eax, 0x9B0142C5
    Push(c, c.eax);  // 001D17C1 push eax
    Push(c, c.ecx);  // 001D17C2 push ecx
    c.eax = c.esp;  // 001D17C3 mov eax, esp
    W32(c.eax, c.esi);  // 001D17C5 mov [eax], esi
    c.eax = c.esp + 0x3Cu;  // 001D17C7 lea eax, [esp+0x3C]
    W32(c.esp + 0x20u, c.esp);  // 001D17CB mov [esp+0x20], esp
    Push(c, c.eax);  // 001D17CF push eax
    CallAt(c, 0x001ADA20, 0x001D17D5);  // 001D17D0 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001D17D5 add esp, 0x14
    c.ecx = c.esp + 0x2Cu;  // 001D17D8 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011D640, 0x001D17E1);  // 001D17DC call 0x0011D640
    Push(c, c.ecx);  // 001D17E1 push ecx
    c.eax = c.esp;  // 001D17E2 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001D17E4 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 001D17E8 mov [eax], esi
    CallAt(c, 0x00190070, 0x001D17EF);  // 001D17EA call 0x00190070
    c.esp = c.esp + 0x4u;  // 001D17EF add esp, 0x04
    W32(c.eax, 0xC028584Cu);  // 001D17F2 mov dword ptr [eax], 0xC028584C
loc_001D17F8:
    Push(c, 0x83ADFCu);  // 001D17F8 push 0x83ADFC
    c.ecx = c.esp + 0x30u;  // 001D17FD lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x001D1806);  // 001D1801 call 0x0011EB50
    W32(c.esp + 0x10u, c.ebp);  // 001D1806 mov [esp+0x10], ebp
    x87_push(c, double(F(c.esp + 0x10u)));  // 001D180A fld [esp+0x10]
    { uint32_t ea = (uint32_t)(0x83EB64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001D180E fadd [0x0083EB64]
    Push(c, 0x0u);  // 001D1814 push 0x00
    c.edx = c.esp + 0x30u;  // 001D1816 lea edx, [esp+0x30]
    W32(c.esp + 0x24u, 0x2u);  // 001D181A mov dword ptr [esp+0x24], 0x02
    FstpF(c, c.esp + 0x14u);  // 001D1822 fstp [esp+0x14]
    c.ecx = R32(c.esp + 0x14u);  // 001D1826 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 001D182A push ecx
    Push(c, c.edx);  // 001D182B push edx
    Push(c, c.esi);  // 001D182C push esi
    CallAt(c, R32(0x922740u), 0x001D1833);  // 001D182D call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001D1833 add esp, 0x10
    c.ecx = c.esp + 0x2Cu;  // 001D1836 lea ecx, [esp+0x2C]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 001D183A mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001D1847);  // 001D1842 call 0x0011D640
    Push(c, 0x64u);  // 001D1847 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001D184F);  // 001D1849 call [0x0092222C]
    c.ecx = 0u;  // 001D184F xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 001D1851 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x3Cu)) ? 1u : 0u);  // 001D1857 setl cl
    if (c.ecx != 0) {  // 001D185C jz 0x001D189F
        Push(c, c.ecx);  // 001D185E push ecx
        c.eax = c.esp;  // 001D185F mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 001D1861 mov [esp+0x2C], esp
        W32(c.eax, c.esi);  // 001D1865 mov [eax], esi
        CallAt(c, 0x00196C70, 0x001D186C);  // 001D1867 call 0x00196C70
        c.eax = R32(c.eax);  // 001D186C mov eax, [eax]
        c.edx = R32(0x8CD7DCu);  // 001D186E mov edx, [0x008CD7DC]
        Push(c, 0x1u);  // 001D1874 push 0x01
        c.ecx = c.eax;  // 001D1876 mov ecx, eax
        Push(c, c.ecx);  // 001D1878 push ecx
        Push(c, 0x3DCCCCCDu);  // 001D1879 push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001D187E push 0x3F800000
        Push(c, c.edx);  // 001D1883 push edx
        W32(c.esp + 0x40u, c.eax);  // 001D1884 mov [esp+0x40], eax
        c.eax = R32(0x8CDA28u);  // 001D1888 mov eax, [0x008CDA28]
        Push(c, c.eax);  // 001D188D push eax
        Push(c, 0x80BD2428u);  // 001D188E push 0x80BD2428
        Push(c, c.esi);  // 001D1893 push esi
        CallAt(c, R32(0x9225E4u), 0x001D189A);  // 001D1894 call [0x009225E4]
        c.esp = c.esp + 0x24u;  // 001D189A add esp, 0x24
        goto loc_001D190B;  // 001D189D jmp 0x001D190B
    }
    c.ecx = 0u;  // 001D189F xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x5Au)) ? 1u : 0u);  // 001D18A4 setl cl
    c.eax = c.ecx;  // 001D18A7 mov eax, ecx
    Push(c, c.ecx);  // 001D18A9 push ecx
    ua = c.eax;
    c.eax = c.esp;  // 001D18AC mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001D18AE mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 001D18B2 mov [eax], esi
    if (ua != 0) {  // 001D18B4 jz 0x001D18C9
        CallAt(c, 0x00196C70, 0x001D18BB);  // 001D18B6 call 0x00196C70
        c.edx = R32(c.eax);  // 001D18BB mov edx, [eax]
        W32(c.esp + 0x30u, c.edx);  // 001D18BD mov [esp+0x30], edx
        c.edx = R32(0x8CD9C8u);  // 001D18C1 mov edx, [0x008CD9C8]
        goto loc_001D18DA;  // 001D18C7 jmp 0x001D18DA
    }
    CallAt(c, 0x00196C70, 0x001D18CE);  // 001D18C9 call 0x00196C70
    c.edx = R32(c.eax);  // 001D18CE mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 001D18D0 mov [esp+0x30], edx
    c.edx = R32(0x8CDA10u);  // 001D18D4 mov edx, [0x008CDA10]
loc_001D18DA:
    c.eax = R32(c.esp + 0x30u);  // 001D18DA mov eax, [esp+0x30]
    c.ecx = R32(0x8CD7DCu);  // 001D18DE mov ecx, [0x008CD7DC]
    Push(c, c.eax);  // 001D18E4 push eax
    Push(c, 0x3DCCCCCDu);  // 001D18E5 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D18EA push 0x3F800000
    Push(c, c.ecx);  // 001D18EF push ecx
    Push(c, c.edx);  // 001D18F0 push edx
    c.eax = c.esp + 0x28u;  // 001D18F1 lea eax, [esp+0x28]
    c.ecx = c.esp + 0x40u;  // 001D18F5 lea ecx, [esp+0x40]
    Push(c, c.eax);  // 001D18F9 push eax
    Push(c, c.ecx);  // 001D18FA push ecx
    W32(c.esp + 0x30u, 0x80BD2428u);  // 001D18FB mov dword ptr [esp+0x30], 0x80BD2428
    CallAt(c, 0x0011A460, 0x001D1908);  // 001D1903 call 0x0011A460
    c.esp = c.esp + 0x20u;  // 001D1908 add esp, 0x20
loc_001D190B:
    Push(c, c.ecx);  // 001D190B push ecx
    c.ecx = c.esp;  // 001D190C mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D190E mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 001D1912 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D191C);  // 001D1917 call 0x0011D5E0
    Push(c, 0x0u);  // 001D191C push 0x00
    c.eax = 0x80BD2428u;  // 001D191E mov eax, 0x80BD2428
    Push(c, c.eax);  // 001D1923 push eax
    Push(c, c.ecx);  // 001D1924 push ecx
    c.eax = c.esp;  // 001D1925 mov eax, esp
    c.edx = c.esp + 0x24u;  // 001D1927 lea edx, [esp+0x24]
    W32(c.esp + 0x38u, c.esp);  // 001D192B mov [esp+0x38], esp
    Push(c, c.edx);  // 001D192F push edx
    W32(c.eax, c.esi);  // 001D1930 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D1937);  // 001D1932 call 0x001ADA20
    c.ecx = c.esp + 0x28u;  // 001D1937 lea ecx, [esp+0x28]
loc_001D193B:
    c.esp = c.esp + 0x14u;  // 001D193B add esp, 0x14
    CallAt(c, 0x0011D640, 0x001D1943);  // 001D193E call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 001D1943 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 001D1947 pop edi
    c.esi = Pop(c);  // 001D1948 pop esi
    c.ebp = Pop(c);  // 001D1949 pop ebp
    W32(c.fs_base, c.ecx);  // 001D194A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001D1951 pop ebx
    c.esp = c.esp + 0x14u;  // 001D1952 add esp, 0x14
    return Ret(c);  // 001D1955 ret
}

// Bro_combat__RangedCombat (001DE080): script thread of a fight at range: a reload, then the pose from which the enemy can be shot (stand first or crouch first), a side step for a clear view, shooting, a grenade; goes over to prone or to the hand to hand fight by the distance
void Bro_combat__RangedCombat(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 001DE080 push 0xFFFFFFFF
    Push(c, 0x371DF2u);  // 001DE082 push 0x371DF2
    c.eax = R32(c.fs_base);  // 001DE087 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001DE08D push eax
    W32(c.fs_base, c.esp);  // 001DE08E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x70u;  // 001DE095 sub esp, 0x70
    Push(c, c.ebx);  // 001DE098 push ebx
    Push(c, c.ebp);  // 001DE099 push ebp
    Push(c, c.esi);  // 001DE09A push esi
    Push(c, c.edi);  // 001DE09B push edi
    c.edi = 0u;  // 001DE09C xor edi, edi
    W32(c.esp + 0x20u, c.edi);  // 001DE09E mov [esp+0x20], edi
    c.esi = R32(c.esp + 0x90u);  // 001DE0A2 mov esi, [esp+0x90]
    Push(c, 0x7B4E7F7u);  // 001DE0A9 push 0x7B4E7F7
    Push(c, c.esi);  // 001DE0AE push esi
    W32(c.esp + 0x90u, c.edi);  // 001DE0AF mov [esp+0x90], edi
    CallAt(c, R32(0x922188u), 0x001DE0BC);  // 001DE0B6 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 001DE0BC add esp, 0x08
    Push(c, 0x826C88u);  // 001DE0BF push 0x826C88
    c.ecx = c.esp + 0x2Cu;  // 001DE0C4 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x001DE0CD);  // 001DE0C8 call 0x0011EB50
    c.ecx = c.esp + 0x28u;  // 001DE0CD lea ecx, [esp+0x28]
    CallAt(c, 0x0011D640, 0x001DE0D6);  // 001DE0D1 call 0x0011D640
    Push(c, 0x83ADC0u);  // 001DE0D6 push 0x83ADC0
    c.ecx = c.esp + 0x28u;  // 001DE0DB lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x001DE0E4);  // 001DE0DF call 0x0011EB50
    Push(c, c.edi);  // 001DE0E4 push edi
    Push(c, c.edi);  // 001DE0E5 push edi
    c.eax = c.esp + 0x2Cu;  // 001DE0E6 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 001DE0EA push eax
    Push(c, c.esi);  // 001DE0EB push esi
    W8(c.esp + 0x98u, uint8_t(0x1u));  // 001DE0EC mov byte ptr [esp+0x98], 0x01
    CallAt(c, R32(0x922740u), 0x001DE0FA);  // 001DE0F4 call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001DE0FA add esp, 0x10
    c.ecx = c.esp + 0x24u;  // 001DE0FD lea ecx, [esp+0x24]
    W8(c.esp + 0x88u, uint8_t(0x0u));  // 001DE101 mov byte ptr [esp+0x88], 0x00
    CallAt(c, 0x0011D640, 0x001DE10E);  // 001DE109 call 0x0011D640
    c.ebp = 0x385D90u;  // 001DE10E mov ebp, 0x385D90
loc_001DE113:
    Push(c, c.ebp);  // 001DE113 push ebp
    Push(c, c.ecx);  // 001DE114 push ecx
    c.eax = c.esp;  // 001DE115 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001DE117 mov [esp+0x38], esp
    Push(c, c.ecx);  // 001DE11B push ecx
    W32(c.eax, 0x0u);  // 001DE11C mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 001DE122 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001DE124 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 001DE128 mov [eax], esi
    CallAt(c, 0x001A00C0, 0x001DE12F);  // 001DE12A call 0x001A00C0
    c.ecx = R32(0x922EA8u);  // 001DE12F mov ecx, [0x00922EA8]
    c.xmm[0] = X86Xmm{};  // 001DE135 xorps xmm0, xmm0
    c.esp = c.esp + 0xCu;  // 001DE138 add esp, 0x0C
    Push(c, c.ecx);  // 001DE13B push ecx
    Push(c, c.ecx);  // 001DE13C push ecx
    c.eax = c.esp;  // 001DE13D mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001DE13F mov [esp+0x38], esp
    Push(c, c.ecx);  // 001DE143 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001DE144 movss [eax], xmm0
    c.eax = c.esp;  // 001DE148 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001DE14A mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 001DE14E mov [eax], esi
    CallAt(c, 0x001C99F0, 0x001DE155);  // 001DE150 call 0x001C99F0
    Push(c, c.esi);  // 001DE155 push esi
    CallAt(c, R32(0x922690u), 0x001DE15C);  // 001DE156 call [0x00922690]
    FstpF(c, c.esp + 0x2Cu);  // 001DE15C fstp [esp+0x2C]
    Push(c, c.esi);  // 001DE160 push esi
    CallAt(c, R32(0x922DC0u), 0x001DE167);  // 001DE161 call [0x00922DC0]
    ua = c.eax; ub = 0x70B89A4u;
    Push(c, c.esi);  // 001DE16C push esi
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 001DE16D setz bl
    CallAt(c, R32(0x922DC0u), 0x001DE176);  // 001DE170 call [0x00922DC0]
    c.edx = R32(c.esp + 0x34u);  // 001DE176 mov edx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 001DE17A add esp, 0x18
    W8(c.esp + 0x28u, uint8_t((c.eax == 0xC1165808u) ? 1u : 0u));  // 001DE182 setz byte ptr [esp+0x28]
    W32(c.esp + 0x2Cu, c.edx);  // 001DE187 mov [esp+0x2C], edx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 001DE18B movss xmm0, dword ptr [esp+0x2C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 001DE198 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.eax = R32(0x922EFCu);  // 001DE19C mov eax, [0x00922EFC]
    if (EvenParity(ua & ub)) goto loc_001DE1D7;  // 001DE1A1 jp 0x001DE1D7
    if ((c.ebx & 0xFF) != 0) {  // 001DE1A5 jz 0x001DE1B9
        LoadSS(c, 0, R32(c.eax + 0x198u));  // 001DE1A7 movss xmm0, dword ptr [eax+0x198]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);  // 001DE1AF subss xmm0, [0x0083EB20]
        goto loc_001DE1D1;  // 001DE1B7 jmp 0x001DE1D1
    }
    c.ecx = R32(c.eax + 0x198u);  // 001DE1B9 mov ecx, [eax+0x198]
    W32(c.esp + 0x2Cu, c.ecx);  // 001DE1BF mov [esp+0x2C], ecx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 001DE1C3 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB20u);  // 001DE1C9 addss xmm0, [0x0083EB20]
loc_001DE1D1:
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 001DE1D1 movss [esp+0x1C], xmm0
loc_001DE1D7:
    c.edx = R32(c.eax + 0x198u);  // 001DE1D7 mov edx, [eax+0x198]
    c.eax = R32(c.esp + 0x1Cu);  // 001DE1DD mov eax, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.edx);  // 001DE1E1 mov [esp+0x2C], edx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 001DE1E5 movss xmm0, dword ptr [esp+0x2C]
    W32(c.esp + 0x30u, c.eax);  // 001DE1EB mov [esp+0x30], eax
    if (c.xmm[0].f[0] > F(c.esp + 0x30u)) {  // 001DE1F4 jbe 0x001DE1FD
        c.eax = 0x1u;  // 001DE1F6 mov eax, 0x01
        goto loc_001DE1FF;  // 001DE1FB jmp 0x001DE1FF
    }
    c.eax = 0u;  // 001DE1FD xor eax, eax
loc_001DE1FF:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001DE1FF cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001DE20A lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001DE3FB;  // 001DE20E jnp 0x001DE3FB
    Push(c, 0x70B89A4u);  // 001DE214 push 0x70B89A4
    Push(c, c.esi);  // 001DE219 push esi
    CallAt(c, R32(0x922714u), 0x001DE220);  // 001DE21A call [0x00922714]
    c.eax = (c.eax & 0xFF);  // 001DE220 movzx eax, al
    c.esp = c.esp + 0x8u;  // 001DE223 add esp, 0x08
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 001DE228 setnz al
    if ((c.eax & 0xFF) != 0) {  // 001DE22D jz 0x001DE285
        Push(c, c.ecx);  // 001DE22F push ecx
        c.ecx = 0u;  // 001DE230 xor ecx, ecx
        SetLow8(c.ecx, ((c.ebx & 0xFF) == 0) ? 1u : 0u);  // 001DE234 setz cl
        c.eax = c.esp;  // 001DE237 mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 001DE239 mov [esp+0x34], esp
        c.esp = c.esp - 0xCu;  // 001DE23D sub esp, 0x0C
        c.edx = c.esp;  // 001DE240 mov edx, esp
        W32(c.eax, c.ecx);  // 001DE242 mov [eax], ecx
        c.ecx = R32(0x922EC4u);  // 001DE244 mov ecx, [0x00922EC4]
        W32(c.edx, c.ecx);  // 001DE24A mov [edx], ecx
        c.ecx = R32(0x922EC8u);  // 001DE24C mov ecx, [0x00922EC8]
        W32(c.edx + 0x4u, c.ecx);  // 001DE252 mov [edx+0x04], ecx
        c.ecx = R32(0x922ECCu);  // 001DE255 mov ecx, [0x00922ECC]
        c.eax = 0x70B89A4u;  // 001DE25B mov eax, 0x70B89A4
        Push(c, c.eax);  // 001DE260 push eax
        Push(c, c.ecx);  // 001DE261 push ecx
        W32(c.edx + 0x8u, c.ecx);  // 001DE262 mov [edx+0x08], ecx
        c.eax = c.esp;  // 001DE265 mov eax, esp
        c.edx = c.esp + 0x2Fu;  // 001DE267 lea edx, [esp+0x2F]
        W32(c.esp + 0x48u, c.esp);  // 001DE26B mov [esp+0x48], esp
        Push(c, c.edx);  // 001DE26F push edx
        W32(c.eax, c.esi);  // 001DE270 mov [eax], esi
        CallAt(c, 0x001BA990, 0x001DE277);  // 001DE272 call 0x001BA990
        c.eax = uint32_t(R8(c.eax));  // 001DE277 movzx eax, byte ptr [eax]
        c.esp = c.esp + 0x1Cu;  // 001DE27A add esp, 0x1C
        if (c.eax != 0) goto loc_001DE4DB;  // 001DE27F jnz 0x001DE4DB
    }
    Push(c, 0xC1165808u);  // 001DE285 push 0xC1165808
    Push(c, c.esi);  // 001DE28A push esi
    CallAt(c, R32(0x922714u), 0x001DE291);  // 001DE28B call [0x00922714]
    c.eax = (c.eax & 0xFF);  // 001DE291 movzx eax, al
    c.esp = c.esp + 0x8u;  // 001DE294 add esp, 0x08
    if (c.eax == 0) goto loc_001DE30F;  // 001DE299 jz 0x001DE30F
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x28u)));  // 001DE29B mov bl, byte ptr [esp+0x28]
    Push(c, c.ecx);  // 001DE29F push ecx
    c.ecx = 0u;  // 001DE2A0 xor ecx, ecx
    SetLow8(c.ecx, ((c.ebx & 0xFF) == 0) ? 1u : 0u);  // 001DE2A4 setz cl
    c.eax = c.esp;  // 001DE2A7 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001DE2A9 mov [esp+0x34], esp
    c.esp = c.esp - 0xCu;  // 001DE2AD sub esp, 0x0C
    c.edx = c.esp;  // 001DE2B0 mov edx, esp
    W32(c.eax, c.ecx);  // 001DE2B2 mov [eax], ecx
    c.ecx = R32(0x922EC4u);  // 001DE2B4 mov ecx, [0x00922EC4]
    W32(c.edx, c.ecx);  // 001DE2BA mov [edx], ecx
    c.ecx = R32(0x922EC8u);  // 001DE2BC mov ecx, [0x00922EC8]
    W32(c.edx + 0x4u, c.ecx);  // 001DE2C2 mov [edx+0x04], ecx
    c.ecx = R32(0x922ECCu);  // 001DE2C5 mov ecx, [0x00922ECC]
    c.eax = 0xC1165808u;  // 001DE2CB mov eax, 0xC1165808
    Push(c, c.eax);  // 001DE2D0 push eax
    Push(c, c.ecx);  // 001DE2D1 push ecx
    W32(c.edx + 0x8u, c.ecx);  // 001DE2D2 mov [edx+0x08], ecx
    c.eax = c.esp;  // 001DE2D5 mov eax, esp
    c.edx = c.esp + 0x30u;  // 001DE2D7 lea edx, [esp+0x30]
    W32(c.esp + 0x48u, c.esp);  // 001DE2DB mov [esp+0x48], esp
    Push(c, c.edx);  // 001DE2DF push edx
    W32(c.eax, c.esi);  // 001DE2E0 mov [eax], esi
    CallAt(c, 0x001BA990, 0x001DE2E7);  // 001DE2E2 call 0x001BA990
    c.edi = uint32_t(R8(c.eax));  // 001DE2E7 movzx edi, byte ptr [eax]
    c.esp = c.esp + 0x1Cu;  // 001DE2EA add esp, 0x1C
    if (c.edi != 0) goto loc_001DE35D;  // 001DE2EF jnz 0x001DE35D
loc_001DE2F1:
    c.eax = R32(c.esp + 0x1Cu);  // 001DE2F1 mov eax, [esp+0x1C]
    LoadSS(c, 0, R32(0x826E40u));  // 001DE2F5 movss xmm0, dword ptr [0x00826E40]
    W32(c.esp + 0x30u, c.eax);  // 001DE2FD mov [esp+0x30], eax
    if (!(c.xmm[0].f[0] > F(c.esp + 0x30u))) goto loc_001DE313;  // 001DE306 jbe 0x001DE313
    c.eax = 0x1u;  // 001DE308 mov eax, 0x01
    goto loc_001DE315;  // 001DE30D jmp 0x001DE315
loc_001DE30F:
    c.edi = 0u;  // 001DE30F xor edi, edi
    goto loc_001DE2F1;  // 001DE311 jmp 0x001DE2F1
loc_001DE313:
    c.eax = 0u;  // 001DE313 xor eax, eax
loc_001DE315:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001DE315 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001DE320 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001DE324 jnp 0x001DE355
        c.ecx = c.esp + 0x4Cu;  // 001DE326 lea ecx, [esp+0x4C]
        Push(c, c.esi);  // 001DE32A push esi
        Push(c, c.ecx);  // 001DE32B push ecx
        CallAt(c, R32(0x922E00u), 0x001DE332);  // 001DE32C call [0x00922E00]
        c.eax = R32(c.eax);  // 001DE332 mov eax, [eax]
        Push(c, 0x0u);  // 001DE334 push 0x00
        Push(c, c.eax);  // 001DE336 push eax
        Push(c, c.esi);  // 001DE337 push esi
        CallAt(c, R32(0x9226D8u), 0x001DE33E);  // 001DE338 call [0x009226D8]
        x87_push(c, double(F(0x83EAFCu)));  // 001DE33E fld [0x0083EAFC]
        c.esp = c.esp + 0x14u;  // 001DE344 add esp, 0x14
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001DE347 fucomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001DE349 fstp st0
        SetHigh8(c.eax, LahfOf(da, db));  // 001DE34B lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001DE4DB;  // 001DE34F jp 0x001DE4DB
    }
    if (c.edi == 0) goto loc_001DE658;  // 001DE357 jz 0x001DE658
loc_001DE35D:
    c.eax = 0x385D90u;  // 001DE35D mov eax, 0x385D90
    Push(c, c.eax);  // 001DE362 push eax
    c.ecx = 0xC1165808u;  // 001DE363 mov ecx, 0xC1165808
    Push(c, c.ecx);  // 001DE368 push ecx
    Push(c, c.ecx);  // 001DE369 push ecx
    c.eax = c.esp;  // 001DE36A mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001DE36C mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 001DE370 mov [eax], esi
    CallAt(c, 0x001A00C0, 0x001DE377);  // 001DE372 call 0x001A00C0
    c.eax = R32(0x922EA4u);  // 001DE377 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 001DE37C push eax
    Push(c, c.eax);  // 001DE37D push eax
    CallAt(c, 0x0018C430, 0x001DE383);  // 001DE37E call 0x0018C430
    c.esp = c.esp + 0x10u;  // 001DE383 add esp, 0x10
    c.eax = c.esp;  // 001DE386 mov eax, esp
    W32(c.eax, c.esi);  // 001DE388 mov [eax], esi
    CallAt(c, 0x001C5C60, 0x001DE38F);  // 001DE38A call 0x001C5C60
    c.ecx = R32(0x92379Cu);  // 001DE38F mov ecx, [0x0092379C]
    c.edx = R32(0x9230ECu);  // 001DE395 mov edx, [0x009230EC]
    c.esp = c.esp + 0x4u;  // 001DE39B add esp, 0x04
    Push(c, c.ecx);  // 001DE39E push ecx
    Push(c, c.edx);  // 001DE39F push edx
    Push(c, c.ecx);  // 001DE3A0 push ecx
    c.eax = c.esp;  // 001DE3A1 mov eax, esp
    W32(c.eax, c.esi);  // 001DE3A3 mov [eax], esi
    CallAt(c, 0x001C5F20, 0x001DE3AA);  // 001DE3A5 call 0x001C5F20
    c.ecx = R32(0x922E84u);  // 001DE3AA mov ecx, [0x00922E84]
    c.esp = c.esp + 0x8u;  // 001DE3B0 add esp, 0x08
    W32(c.esp + 0x34u, c.esp);  // 001DE3B3 mov [esp+0x34], esp
    c.eax = c.esp;  // 001DE3B7 mov eax, esp
    Push(c, c.ecx);  // 001DE3B9 push ecx
    W32(c.eax, c.ecx);  // 001DE3BA mov [eax], ecx
    c.ecx = c.esp;  // 001DE3BC mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 001DE3BE mov [esp+0x38], esp
    Push(c, 0x922E90u);  // 001DE3C2 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001DE3CC);  // 001DE3C7 call 0x0011D5E0
    Push(c, c.ecx);  // 001DE3CC push ecx
    c.eax = c.esp;  // 001DE3CD mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001DE3CF mov [esp+0x3C], esp
    Push(c, c.ecx);  // 001DE3D3 push ecx
    W32(c.eax, 0x0u);  // 001DE3D4 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 001DE3DA mov eax, esp
    c.edx = c.esp + 0x64u;  // 001DE3DC lea edx, [esp+0x64]
    W32(c.esp + 0x40u, c.esp);  // 001DE3E0 mov [esp+0x40], esp
    Push(c, c.edx);  // 001DE3E4 push edx
    W32(c.eax, c.esi);  // 001DE3E5 mov [eax], esi
    CallAt(c, 0x001D4A40, 0x001DE3EC);  // 001DE3E7 call 0x001D4A40
    Push(c, c.esi);  // 001DE3EC push esi
    CallAt(c, R32(0x9226A4u), 0x001DE3F3);  // 001DE3ED call [0x009226A4]
    c.esp = c.esp + 0x18u;  // 001DE3F3 add esp, 0x18
    goto loc_001DE743;  // 001DE3F6 jmp 0x001DE743
loc_001DE3FB:
    Push(c, 0xC1165808u);  // 001DE3FB push 0xC1165808
    Push(c, c.esi);  // 001DE400 push esi
    CallAt(c, R32(0x922714u), 0x001DE407);  // 001DE401 call [0x00922714]
    c.eax = (c.eax & 0xFF);  // 001DE407 movzx eax, al
    c.esp = c.esp + 0x8u;  // 001DE40A add esp, 0x08
    if (c.eax != 0) {  // 001DE40F jz 0x001DE46B
        Push(c, c.ecx);  // 001DE411 push ecx
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x2Cu)));  // 001DE412 mov cl, byte ptr [esp+0x2C]
        c.edx = 0u;  // 001DE416 xor edx, edx
        SetLow8(c.edx, ((c.ecx & 0xFF) == 0) ? 1u : 0u);  // 001DE41A setz dl
        c.eax = c.esp;  // 001DE41D mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 001DE41F mov [esp+0x34], esp
        c.esp = c.esp - 0xCu;  // 001DE423 sub esp, 0x0C
        c.ecx = c.esp;  // 001DE426 mov ecx, esp
        W32(c.eax, c.edx);  // 001DE428 mov [eax], edx
        c.edx = R32(0x922EC4u);  // 001DE42A mov edx, [0x00922EC4]
        W32(c.ecx, c.edx);  // 001DE430 mov [ecx], edx
        c.edx = R32(0x922EC8u);  // 001DE432 mov edx, [0x00922EC8]
        c.eax = 0xC1165808u;  // 001DE438 mov eax, 0xC1165808
        Push(c, c.eax);  // 001DE43D push eax
        W32(c.ecx + 0x4u, c.edx);  // 001DE43E mov [ecx+0x04], edx
        c.edx = R32(0x922ECCu);  // 001DE441 mov edx, [0x00922ECC]
        Push(c, c.ecx);  // 001DE447 push ecx
        c.eax = c.esp;  // 001DE448 mov eax, esp
        W32(c.eax, c.esi);  // 001DE44A mov [eax], esi
        c.eax = c.esp + 0x31u;  // 001DE44C lea eax, [esp+0x31]
        W32(c.esp + 0x48u, c.esp);  // 001DE450 mov [esp+0x48], esp
        Push(c, c.eax);  // 001DE454 push eax
        W32(c.ecx + 0x8u, c.edx);  // 001DE455 mov [ecx+0x08], edx
        CallAt(c, 0x001BA990, 0x001DE45D);  // 001DE458 call 0x001BA990
        c.eax = uint32_t(R8(c.eax));  // 001DE45D movzx eax, byte ptr [eax]
        c.esp = c.esp + 0x1Cu;  // 001DE460 add esp, 0x1C
        if (c.eax != 0) goto loc_001DE35D;  // 001DE465 jnz 0x001DE35D
    }
    Push(c, 0x70B89A4u);  // 001DE46B push 0x70B89A4
    Push(c, c.esi);  // 001DE470 push esi
    CallAt(c, R32(0x922714u), 0x001DE477);  // 001DE471 call [0x00922714]
    c.eax = (c.eax & 0xFF);  // 001DE477 movzx eax, al
    c.esp = c.esp + 0x8u;  // 001DE47A add esp, 0x08
    if (c.eax == 0) goto loc_001DE658;  // 001DE47F jz 0x001DE658
    Push(c, c.ecx);  // 001DE485 push ecx
    c.ecx = 0u;  // 001DE486 xor ecx, ecx
    SetLow8(c.ecx, ((c.ebx & 0xFF) == 0) ? 1u : 0u);  // 001DE48A setz cl
    c.eax = c.esp;  // 001DE48D mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001DE48F mov [esp+0x34], esp
    c.esp = c.esp - 0xCu;  // 001DE493 sub esp, 0x0C
    c.edx = c.esp;  // 001DE496 mov edx, esp
    W32(c.eax, c.ecx);  // 001DE498 mov [eax], ecx
    c.ecx = R32(0x922EC4u);  // 001DE49A mov ecx, [0x00922EC4]
    W32(c.edx, c.ecx);  // 001DE4A0 mov [edx], ecx
    c.ecx = R32(0x922EC8u);  // 001DE4A2 mov ecx, [0x00922EC8]
    W32(c.edx + 0x4u, c.ecx);  // 001DE4A8 mov [edx+0x04], ecx
    c.ecx = R32(0x922ECCu);  // 001DE4AB mov ecx, [0x00922ECC]
    c.eax = 0x70B89A4u;  // 001DE4B1 mov eax, 0x70B89A4
    Push(c, c.eax);  // 001DE4B6 push eax
    Push(c, c.ecx);  // 001DE4B7 push ecx
    W32(c.edx + 0x8u, c.ecx);  // 001DE4B8 mov [edx+0x08], ecx
    c.eax = c.esp;  // 001DE4BB mov eax, esp
    c.edx = c.esp + 0x32u;  // 001DE4BD lea edx, [esp+0x32]
    W32(c.esp + 0x48u, c.esp);  // 001DE4C1 mov [esp+0x48], esp
    Push(c, c.edx);  // 001DE4C5 push edx
    W32(c.eax, c.esi);  // 001DE4C6 mov [eax], esi
    CallAt(c, 0x001BA990, 0x001DE4CD);  // 001DE4C8 call 0x001BA990
    c.eax = uint32_t(R8(c.eax));  // 001DE4CD movzx eax, byte ptr [eax]
    c.esp = c.esp + 0x1Cu;  // 001DE4D0 add esp, 0x1C
    if (c.eax == 0) goto loc_001DE658;  // 001DE4D5 jz 0x001DE658
loc_001DE4DB:
    c.eax = 0x385D90u;  // 001DE4DB mov eax, 0x385D90
    Push(c, c.eax);  // 001DE4E0 push eax
    c.ecx = 0x70B89A4u;  // 001DE4E1 mov ecx, 0x70B89A4
    Push(c, c.ecx);  // 001DE4E6 push ecx
    Push(c, c.ecx);  // 001DE4E7 push ecx
    c.eax = c.esp;  // 001DE4E8 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001DE4EA mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 001DE4EE mov [eax], esi
    CallAt(c, 0x001A00C0, 0x001DE4F5);  // 001DE4F0 call 0x001A00C0
    c.eax = R32(0x922EA4u);  // 001DE4F5 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 001DE4FA push eax
    Push(c, c.eax);  // 001DE4FB push eax
    CallAt(c, 0x0018C430, 0x001DE501);  // 001DE4FC call 0x0018C430
    c.esp = c.esp + 0x10u;  // 001DE501 add esp, 0x10
    c.eax = c.esp;  // 001DE504 mov eax, esp
    W32(c.eax, c.esi);  // 001DE506 mov [eax], esi
    CallAt(c, 0x001C5C60, 0x001DE50D);  // 001DE508 call 0x001C5C60
    c.eax = R32(0x92379Cu);  // 001DE50D mov eax, [0x0092379C]
    c.ecx = R32(0x9230ECu);  // 001DE512 mov ecx, [0x009230EC]
    c.esp = c.esp + 0x4u;  // 001DE518 add esp, 0x04
    Push(c, c.eax);  // 001DE51B push eax
    Push(c, c.ecx);  // 001DE51C push ecx
    Push(c, c.ecx);  // 001DE51D push ecx
    c.eax = c.esp;  // 001DE51E mov eax, esp
    W32(c.eax, c.esi);  // 001DE520 mov [eax], esi
    CallAt(c, 0x001C5F20, 0x001DE527);  // 001DE522 call 0x001C5F20
    c.eax = R32(0x922EFCu);  // 001DE527 mov eax, [0x00922EFC]
    LoadSS(c, 0, R32(c.eax + 0x68u));  // 001DE52C movss xmm0, dword ptr [eax+0x68]
    LoadSS(c, 2, R32(c.eax + 0x9Cu));  // 001DE531 movss xmm2, dword ptr [eax+0x9C]
    c.xmm[1] = c.xmm[0];  // 001DE539 movaps xmm1, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x28u);  // 001DE53C subss xmm0, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 001DE542 add esp, 0x0C
    c.edx = c.esp + 0x38u;  // 001DE545 lea edx, [esp+0x38]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 001DE549 subss xmm1, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 001DE54D divss xmm0, xmm1
    Push(c, c.edx);  // 001DE551 push edx
    c.ecx = c.esp + 0x94u;  // 001DE552 lea ecx, [esp+0x94]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 001DE559 movss [esp+0x38], xmm0
    CallAt(c, 0x0011B2D0, 0x001DE564);  // 001DE55F call 0x0011B2D0
    c.ecx = R32(c.esp + 0x20u);  // 001DE564 mov ecx, [esp+0x20]
    c.ecx = c.ecx | 0x1u;  // 001DE568 or ecx, 0x01
    Push(c, 0x832084u);  // 001DE56B push 0x832084
    Push(c, c.eax);  // 001DE570 push eax
    W8(c.esp + 0x90u, uint8_t(0x2u));  // 001DE571 mov byte ptr [esp+0x90], 0x02
    W32(c.esp + 0x28u, c.ecx);  // 001DE579 mov [esp+0x28], ecx
    CallAt(c, 0x0011D7C0, 0x001DE582);  // 001DE57D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001DE582 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_001DE5C7;  // 001DE587 jnz 0x001DE5C7
    Push(c, 0x3F800000u);  // 001DE589 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x001DE594);  // 001DE58E call [0x00922230]
    c.eax = R32(c.esp + 0x38u);  // 001DE594 mov eax, [esp+0x38]
    W32(c.esp + 0x34u, c.eax);  // 001DE598 mov [esp+0x34], eax
    x87_push(c, double(F(c.esp + 0x34u)));  // 001DE59C fld [esp+0x34]
    c.esp = c.esp + 0x4u;  // 001DE5A0 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001DE5A3 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001DE5A5 fstp st0
    if (da > db) {  // 001DE5A7 jbe 0x001DE5B0
        c.eax = 0x1u;  // 001DE5A9 mov eax, 0x01
        goto loc_001DE5B2;  // 001DE5AE jmp 0x001DE5B2
    }
    c.eax = 0u;  // 001DE5B0 xor eax, eax
loc_001DE5B2:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001DE5B2 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001DE5BD lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001DE5C7;  // 001DE5C1 jnp 0x001DE5C7
    SetLow8(c.ebx, 0x1u);  // 001DE5C3 mov bl, 0x01
    goto loc_001DE5C9;  // 001DE5C5 jmp 0x001DE5C9
loc_001DE5C7:
    SetLow8(c.ebx, 0u);  // 001DE5C7 xor bl, bl
loc_001DE5C9:
    ua = uint32_t(R8(c.esp + 0x20u)); ub = 0x1u;
    W32(c.esp + 0x88u, 0x0u);  // 001DE5CE mov dword ptr [esp+0x88], 0x00
    if ((ua & ub) != 0) {  // 001DE5D9 jz 0x001DE5EF
        c.eax = R32(c.esp + 0x20u);  // 001DE5DB mov eax, [esp+0x20]
        c.eax = c.eax & 0xFFFFFFFEu;  // 001DE5DF and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0x38u;  // 001DE5E2 lea ecx, [esp+0x38]
        W32(c.esp + 0x20u, c.eax);  // 001DE5E6 mov [esp+0x20], eax
        CallAt(c, 0x0011D640, 0x001DE5EF);  // 001DE5EA call 0x0011D640
    }
    if ((c.ebx & 0xFF) != 0) {  // 001DE5F1 jz 0x001DE609
        Push(c, c.ecx);  // 001DE5F3 push ecx
        c.eax = c.esp;  // 001DE5F4 mov eax, esp
        c.ecx = c.esp + 0x30u;  // 001DE5F6 lea ecx, [esp+0x30]
        W32(c.esp + 0x34u, c.esp);  // 001DE5FA mov [esp+0x34], esp
        Push(c, c.ecx);  // 001DE5FE push ecx
        W32(c.eax, c.esi);  // 001DE5FF mov [eax], esi
        CallAt(c, 0x001CD080, 0x001DE606);  // 001DE601 call 0x001CD080
        c.esp = c.esp + 0x8u;  // 001DE606 add esp, 0x08
    }
    c.edx = R32(0x922E84u);  // 001DE609 mov edx, [0x00922E84]
    Push(c, c.ecx);  // 001DE60F push ecx
    W32(c.esp + 0x34u, c.esp);  // 001DE610 mov [esp+0x34], esp
    c.eax = c.esp;  // 001DE614 mov eax, esp
    Push(c, c.ecx);  // 001DE616 push ecx
    c.ecx = c.esp;  // 001DE617 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 001DE619 mov [esp+0x38], esp
    Push(c, 0x922E90u);  // 001DE61D push 0x922E90
    W32(c.eax, c.edx);  // 001DE622 mov [eax], edx
    CallAt(c, 0x0011D5E0, 0x001DE629);  // 001DE624 call 0x0011D5E0
    Push(c, c.ecx);  // 001DE629 push ecx
    c.eax = c.esp;  // 001DE62A mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001DE62C mov [esp+0x3C], esp
    Push(c, c.ecx);  // 001DE630 push ecx
    W32(c.eax, 0x0u);  // 001DE631 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 001DE637 mov eax, esp
    W32(c.eax, c.esi);  // 001DE639 mov [eax], esi
    c.eax = c.esp + 0x60u;  // 001DE63B lea eax, [esp+0x60]
    W32(c.esp + 0x40u, c.esp);  // 001DE63F mov [esp+0x40], esp
    Push(c, c.eax);  // 001DE643 push eax
    CallAt(c, 0x001D4A40, 0x001DE649);  // 001DE644 call 0x001D4A40
    Push(c, c.esi);  // 001DE649 push esi
    CallAt(c, R32(0x9226A4u), 0x001DE650);  // 001DE64A call [0x009226A4]
    c.esp = c.esp + 0x18u;  // 001DE650 add esp, 0x18
    goto loc_001DE743;  // 001DE653 jmp 0x001DE743
loc_001DE658:
    Push(c, c.ecx);  // 001DE658 push ecx
    c.eax = c.esp;  // 001DE659 mov eax, esp
    W32(c.eax, c.esi);  // 001DE65B mov [eax], esi
    c.eax = c.esp + 0x40u;  // 001DE65D lea eax, [esp+0x40]
    W32(c.esp + 0x34u, c.esp);  // 001DE661 mov [esp+0x34], esp
    Push(c, c.eax);  // 001DE665 push eax
    CallAt(c, 0x001CD080, 0x001DE66B);  // 001DE666 call 0x001CD080
    c.eax = R32(c.esp + 0x44u);  // 001DE66B mov eax, [esp+0x44]
    c.esp = c.esp + 0x8u;  // 001DE66F add esp, 0x08
    if (c.eax != 0) goto loc_001DE743;  // 001DE674 jnz 0x001DE743
    c.eax = 0x385D90u;  // 001DE67A mov eax, 0x385D90
    Push(c, c.eax);  // 001DE67F push eax
    Push(c, c.ecx);  // 001DE680 push ecx
    c.eax = c.esp;  // 001DE681 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001DE683 mov [esp+0x38], esp
    Push(c, c.ecx);  // 001DE687 push ecx
    W32(c.eax, 0x0u);  // 001DE688 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 001DE68E mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001DE690 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 001DE694 mov [eax], esi
    CallAt(c, 0x001A00C0, 0x001DE69B);  // 001DE696 call 0x001A00C0
    c.esp = c.esp + 0xCu;  // 001DE69B add esp, 0x0C
    Push(c, 0x826E04u);  // 001DE69E push 0x826E04
    c.ecx = c.esp + 0x44u;  // 001DE6A3 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x001DE6AC);  // 001DE6A7 call 0x0011EB50
    Push(c, c.esi);  // 001DE6AC push esi
    W8(c.esp + 0x8Cu, uint8_t(0x3u));  // 001DE6AD mov byte ptr [esp+0x8C], 0x03
    CallAt(c, 0x0011DB20, 0x001DE6BA);  // 001DE6B5 call 0x0011DB20
    c.edi = c.eax;  // 001DE6BA mov edi, eax
    c.esp = c.esp + 0x4u;  // 001DE6BC add esp, 0x04
    if (c.edi == 0) {  // 001DE6C1 jnz 0x001DE6C8
        c.edi = 0x922E94u;  // 001DE6C3 mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001DE6C8 push 0xCCEE5C1
    c.ecx = c.edi;  // 001DE6CD mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001DE6D4);  // 001DE6CF call 0x0011DB70
    if (c.eax == 0) {  // 001DE6D6 jnz 0x001DE6EA
        c.eax = R32(0x922EB4u);  // 001DE6D8 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001DE6DD push eax
        Push(c, 0xCCEE5C1u);  // 001DE6DE push 0xCCEE5C1
        c.ecx = c.edi;  // 001DE6E3 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001DE6EA);  // 001DE6E5 call 0x0011EA10
    }
    c.ecx = c.esp + 0x40u;  // 001DE6EA lea ecx, [esp+0x40]
    W8(c.esp + 0x88u, uint8_t(0x0u));  // 001DE6EE mov byte ptr [esp+0x88], 0x00
    CallAt(c, 0x0011D640, 0x001DE6FB);  // 001DE6F6 call 0x0011D640
    LoadSS(c, 0, R32(0x83EBF8u));  // 001DE6FB movss xmm0, dword ptr [0x0083EBF8]
    c.ecx = R32(0x922EA4u);  // 001DE703 mov ecx, [0x00922EA4]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 001DE709 movss [esp+0x44], xmm0
    c.edx = R32(c.esp + 0x44u);  // 001DE70F mov edx, [esp+0x44]
    Push(c, c.ecx);  // 001DE713 push ecx
    Push(c, c.edx);  // 001DE714 push edx
    CallAt(c, 0x0018C430, 0x001DE71A);  // 001DE715 call 0x0018C430
    c.esp = c.esp + 0x4u;  // 001DE71A add esp, 0x04
    c.eax = c.esp;  // 001DE71D mov eax, esp
    W32(c.eax, c.esi);  // 001DE71F mov [eax], esi
    CallAt(c, 0x001C5C60, 0x001DE726);  // 001DE721 call 0x001C5C60
    c.eax = R32(0x92379Cu);  // 001DE726 mov eax, [0x0092379C]
    c.ecx = R32(0x9230ECu);  // 001DE72B mov ecx, [0x009230EC]
    c.esp = c.esp + 0x4u;  // 001DE731 add esp, 0x04
    Push(c, c.eax);  // 001DE734 push eax
    Push(c, c.ecx);  // 001DE735 push ecx
    Push(c, c.ecx);  // 001DE736 push ecx
    c.eax = c.esp;  // 001DE737 mov eax, esp
    W32(c.eax, c.esi);  // 001DE739 mov [eax], esi
    CallAt(c, 0x001C5F20, 0x001DE740);  // 001DE73B call 0x001C5F20
    c.esp = c.esp + 0xCu;  // 001DE740 add esp, 0x0C
loc_001DE743:
    Push(c, c.esi);  // 001DE743 push esi
    CallAt(c, R32(0x922690u), 0x001DE74A);  // 001DE744 call [0x00922690]
    FstpF(c, c.esp + 0x28u);  // 001DE74A fstp [esp+0x28]
    c.edx = R32(c.esp + 0x28u);  // 001DE74E mov edx, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 001DE752 add esp, 0x04
    W32(c.esp + 0x30u, c.edx);  // 001DE755 mov [esp+0x30], edx
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 001DE759 movss xmm0, dword ptr [esp+0x30]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 001DE766 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001DE76A jp 0x001DE77A
        LoadSS(c, 0, R32(0x83EBECu));  // 001DE76C movss xmm0, dword ptr [0x0083EBEC]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 001DE774 movss [esp+0x24], xmm0
    }
    Push(c, c.esi);  // 001DE77A push esi
    CallAt(c, 0x0011DB20, 0x001DE780);  // 001DE77B call 0x0011DB20
    c.edi = c.eax;  // 001DE780 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001DE782 add esp, 0x04
    if (c.edi == 0) {  // 001DE787 jnz 0x001DE78E
        c.edi = 0x922E94u;  // 001DE789 mov edi, 0x922E94
    }
    Push(c, 0xA3B8E90Eu);  // 001DE78E push 0xA3B8E90E
    c.ecx = c.edi;  // 001DE793 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001DE79A);  // 001DE795 call 0x0011DB70
    if (c.eax == 0) {  // 001DE79C jnz 0x001DE7BD
        LoadSS(c, 0, R32(0x922EACu));  // 001DE79E movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 001DE7A6 movss [esp+0x48], xmm0
        c.eax = R32(c.esp + 0x48u);  // 001DE7AC mov eax, [esp+0x48]
        Push(c, c.eax);  // 001DE7B0 push eax
        Push(c, 0xA3B8E90Eu);  // 001DE7B1 push 0xA3B8E90E
        c.ecx = c.edi;  // 001DE7B6 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001DE7BD);  // 001DE7B8 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x24u);  // 001DE7BD mov ecx, [esp+0x24]
    c.edx = c.esp + 0x68u;  // 001DE7C1 lea edx, [esp+0x68]
    Push(c, c.esi);  // 001DE7C5 push esi
    Push(c, c.edx);  // 001DE7C6 push edx
    W32(c.eax, c.ecx);  // 001DE7C7 mov [eax], ecx
    CallAt(c, R32(0x922BA0u), 0x001DE7CF);  // 001DE7C9 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 001DE7CF mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001DE7D1 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001DE7D4 mov eax, [eax+0x08]
    c.esp = c.esp + 0x4u;  // 001DE7D7 add esp, 0x04
    W32(c.esp + 0x68u, c.eax);  // 001DE7DA mov [esp+0x68], eax
    c.eax = c.esp;  // 001DE7DE mov eax, esp
    W32(c.esp + 0x60u, c.ecx);  // 001DE7E0 mov [esp+0x60], ecx
    W32(c.esp + 0x34u, c.esp);  // 001DE7E4 mov [esp+0x34], esp
    c.ecx = c.esp + 0x78u;  // 001DE7E8 lea ecx, [esp+0x78]
    W32(c.esp + 0x64u, c.edx);  // 001DE7EC mov [esp+0x64], edx
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 001DE7F0 movss xmm0, dword ptr [esp+0x64]
    Push(c, c.esi);  // 001DE7F6 push esi
    Push(c, c.ecx);  // 001DE7F7 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001DE7F8 movss [eax], xmm0
    CallAt(c, R32(0x922B20u), 0x001DE802);  // 001DE7FC call [0x00922B20]
    Push(c, c.ecx);  // 001DE802 push ecx
    c.ecx = R32(c.eax);  // 001DE803 mov ecx, [eax]
    c.edx = c.esp;  // 001DE805 mov edx, esp
    W32(c.edx, c.ecx);  // 001DE807 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 001DE809 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001DE80C mov eax, [eax+0x08]
    Push(c, c.ecx);  // 001DE80F push ecx
    W32(c.edx + 0x4u, c.ecx);  // 001DE810 mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 001DE813 mov [edx+0x08], eax
    c.eax = c.esp;  // 001DE816 mov eax, esp
    c.ecx = c.esp + 0x6Cu;  // 001DE818 lea ecx, [esp+0x6C]
    W32(c.esp + 0x44u, c.esp);  // 001DE81C mov [esp+0x44], esp
    Push(c, c.ecx);  // 001DE820 push ecx
    W32(c.eax, c.esi);  // 001DE821 mov [eax], esi
    CallAt(c, 0x001C30E0, 0x001DE828);  // 001DE823 call 0x001C30E0
    c.ecx = R32(c.eax);  // 001DE828 mov ecx, [eax]
    c.esp = c.esp + 0x18u;  // 001DE82A add esp, 0x18
    if (c.ecx == 0) {  // 001DE82F jnz 0x001DE89C
        Push(c, c.ecx);  // 001DE831 push ecx
        c.eax = c.esp;  // 001DE832 mov eax, esp
        c.edx = c.esp + 0x1Fu;  // 001DE834 lea edx, [esp+0x1F]
        W32(c.esp + 0x34u, c.esp);  // 001DE838 mov [esp+0x34], esp
        Push(c, c.edx);  // 001DE83C push edx
        W32(c.eax, c.esi);  // 001DE83D mov [eax], esi
        CallAt(c, 0x001CDB60, 0x001DE844);  // 001DE83F call 0x001CDB60
        SetLow8(c.edx, uint32_t(R8(c.eax)));  // 001DE844 mov dl, byte ptr [eax]
        c.ecx = 0u;  // 001DE846 xor ecx, ecx
        c.esp = c.esp + 0x8u;  // 001DE848 add esp, 0x08
        SetLow8(c.ecx, ((c.edx & 0xFF) != 0) ? 1u : 0u);  // 001DE84D setnz cl
        c.eax = c.ecx;  // 001DE850 mov eax, ecx
        if (c.eax != 0) goto loc_001DE8C1;  // 001DE854 jnz 0x001DE8C1
        c.eax = R32(0x922EC4u);  // 001DE856 mov eax, [0x00922EC4]
        c.ecx = R32(0x922EC8u);  // 001DE85B mov ecx, [0x00922EC8]
        c.esp = c.esp - 0xCu;  // 001DE861 sub esp, 0x0C
        c.edx = c.esp;  // 001DE864 mov edx, esp
        W32(c.edx, c.eax);  // 001DE866 mov [edx], eax
        c.eax = R32(0x922ECCu);  // 001DE868 mov eax, [0x00922ECC]
        W32(c.edx + 0x4u, c.ecx);  // 001DE86D mov [edx+0x04], ecx
        c.ecx = R32(0x922EA8u);  // 001DE870 mov ecx, [0x00922EA8]
        Push(c, c.ecx);  // 001DE876 push ecx
        Push(c, c.ecx);  // 001DE877 push ecx
        W32(c.edx + 0x8u, c.eax);  // 001DE878 mov [edx+0x08], eax
        c.eax = c.esp;  // 001DE87B mov eax, esp
        c.edx = c.esp + 0x40u;  // 001DE87D lea edx, [esp+0x40]
        W32(c.esp + 0x44u, c.esp);  // 001DE881 mov [esp+0x44], esp
        Push(c, c.edx);  // 001DE885 push edx
        W32(c.eax, c.esi);  // 001DE886 mov [eax], esi
        CallAt(c, 0x001C9FC0, 0x001DE88D);  // 001DE888 call 0x001C9FC0
        Push(c, c.esi);  // 001DE88D push esi
        CallAt(c, R32(0x9226A4u), 0x001DE894);  // 001DE88E call [0x009226A4]
        c.esp = c.esp + 0x1Cu;  // 001DE894 add esp, 0x1C
        goto loc_001DE113;  // 001DE897 jmp 0x001DE113
    }
    Push(c, 0x826DECu);  // 001DE89C push 0x826DEC
    c.ecx = c.esp + 0x4Cu;  // 001DE8A1 lea ecx, [esp+0x4C]
    CallAt(c, 0x0011EB50, 0x001DE8AA);  // 001DE8A5 call 0x0011EB50
    Push(c, c.eax);  // 001DE8AA push eax
    Push(c, c.ecx);  // 001DE8AB push ecx
    W32(c.esp + 0x60u, c.esp);  // 001DE8AC mov [esp+0x60], esp
    c.eax = c.esp;  // 001DE8B0 mov eax, esp
    W8(c.esp + 0x90u, uint8_t(0x4u));  // 001DE8B2 mov byte ptr [esp+0x90], 0x04
    Push(c, 0x1DCD30u);  // 001DE8BA push 0x1DCD30
    goto loc_001DE8E4;  // 001DE8BF jmp 0x001DE8E4
loc_001DE8C1:
    Push(c, 0x826CC0u);  // 001DE8C1 push 0x826CC0
    c.ecx = c.esp + 0x4Cu;  // 001DE8C6 lea ecx, [esp+0x4C]
    CallAt(c, 0x0011EB50, 0x001DE8CF);  // 001DE8CA call 0x0011EB50
    Push(c, c.eax);  // 001DE8CF push eax
    Push(c, c.ecx);  // 001DE8D0 push ecx
    W32(c.esp + 0x60u, c.esp);  // 001DE8D1 mov [esp+0x60], esp
    c.eax = c.esp;  // 001DE8D5 mov eax, esp
    W8(c.esp + 0x90u, uint8_t(0x5u));  // 001DE8D7 mov byte ptr [esp+0x90], 0x05
    Push(c, 0x1DD8D0u);  // 001DE8DF push 0x1DD8D0
loc_001DE8E4:
    Push(c, 0x0u);  // 001DE8E4 push 0x00
    Push(c, 0x0u);  // 001DE8E6 push 0x00
    Push(c, 0x0u);  // 001DE8E8 push 0x00
    Push(c, 0x0u);  // 001DE8EA push 0x00
    W32(c.eax, c.esi);  // 001DE8EC mov [eax], esi
    CallAt(c, 0x0045B2B0, 0x001DE8F3);  // 001DE8EE call 0x0045B2B0
    c.ecx = c.esp + 0x64u;  // 001DE8F3 lea ecx, [esp+0x64]
    c.esp = c.esp + 0x1Cu;  // 001DE8F7 add esp, 0x1C
    W8(c.esp + 0x88u, uint8_t(0x0u));  // 001DE8FA mov byte ptr [esp+0x88], 0x00
    CallAt(c, 0x0011D640, 0x001DE907);  // 001DE902 call 0x0011D640
    c.ecx = c.esp + 0x94u;  // 001DE907 lea ecx, [esp+0x94]
    W32(c.esp + 0x88u, 0xFFFFFFFFu);  // 001DE90E mov dword ptr [esp+0x88], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001DE91E);  // 001DE919 call 0x0011D640
    c.ecx = R32(c.esp + 0x80u);  // 001DE91E mov ecx, [esp+0x80]
    c.edi = Pop(c);  // 001DE925 pop edi
    c.esi = Pop(c);  // 001DE926 pop esi
    c.ebp = Pop(c);  // 001DE927 pop ebp
    W32(c.fs_base, c.ecx);  // 001DE928 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001DE92F pop ebx
    c.esp = c.esp + 0x7Cu;  // 001DE930 add esp, 0x7C
    return Ret(c);  // 001DE933 ret
}

// BroScr_Exploder (001A9BF0): (a number) every part of the level with this script_exploder number set off: its effects, sound, damage radius, whole parts hidden, broken ones shown, chunks thrown, each in a thread of its own
void BroScr_Exploder(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001A9BF0 push 0xFFFFFFFF
    Push(c, 0x37077Au);  // 001A9BF2 push 0x37077A
    c.eax = R32(c.fs_base);  // 001A9BF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001A9BFD push eax
    W32(c.fs_base, c.esp);  // 001A9BFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 001A9C05 sub esp, 0x2C
    Push(c, c.ebx);  // 001A9C08 push ebx
    Push(c, c.ebp);  // 001A9C09 push ebp
    Push(c, c.esi);  // 001A9C0A push esi
    c.esi = 0u;  // 001A9C0B xor esi, esi
    W32(c.esp + 0x14u, c.esi);  // 001A9C0D mov [esp+0x14], esi
    Push(c, c.edi);  // 001A9C11 push edi
    W32(c.esp + 0x30u, c.esi);  // 001A9C12 mov [esp+0x30], esi
    W32(c.esp + 0x34u, c.esi);  // 001A9C16 mov [esp+0x34], esi
    W32(c.esp + 0x38u, c.esi);  // 001A9C1A mov [esp+0x38], esi
    c.eax = R32(c.esp + 0x50u);  // 001A9C1E mov eax, [esp+0x50]
    Push(c, 0x1u);  // 001A9C22 push 0x01
    Push(c, c.eax);  // 001A9C24 push eax
    W32(c.esp + 0x4Cu, c.esi);  // 001A9C25 mov [esp+0x4C], esi
    CallAt(c, R32(0x9223BCu), 0x001A9C2F);  // 001A9C29 call [0x009223BC]
    c.ecx = R32(0x922EF8u);  // 001A9C2F mov ecx, [0x00922EF8]
    c.eax = R32(c.ecx + 0x80u);  // 001A9C35 mov eax, [ecx+0x80]
    c.edx = 0u;  // 001A9C3B xor edx, edx
    c.esp = c.esp + 0x8u;  // 001A9C3D add esp, 0x08
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.esi)) ? 1u : 0u);  // 001A9C42 setnle dl
    c.eax = c.edx;  // 001A9C45 mov eax, edx
    if (c.eax == c.esi) goto loc_001A9CBB;  // 001A9C49 jz 0x001A9CBB
    c.ebp = 0u;  // 001A9C4B xor ebp, ebp
    c.esi = 0x1u;  // 001A9C4D mov esi, 0x01
loc_001A9C52:
    c.eax = R32(c.ecx + 0x80u);  // 001A9C52 mov eax, [ecx+0x80]
    c.edi = c.ecx + 0x78u;  // 001A9C58 lea edi, [ecx+0x78]
    c.ebx = c.esi - 0x1u;  // 001A9C5B lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 001A9C60 jb 0x001A9C6E
        c.eax = c.esi + 0x3u;  // 001A9C62 lea eax, [esi+0x03]
        Push(c, c.eax);  // 001A9C65 push eax
        Push(c, c.esi);  // 001A9C66 push esi
        c.ecx = c.edi;  // 001A9C67 mov ecx, edi
        CallAt(c, 0x00015A90, 0x001A9C6E);  // 001A9C69 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 001A9C6E mov edi, [edi]
    c.eax = R32(c.esp + 0x38u);  // 001A9C70 mov eax, [esp+0x38]
    c.edi = c.edi + c.ebp;  // 001A9C74 add edi, ebp
    if (c.ebx < c.eax) {  // 001A9C78 jnb 0x001A9C83
        c.ecx = R32(c.esp + 0x30u);  // 001A9C7A mov ecx, [esp+0x30]
        c.eax = c.ecx + c.ebp * 1;  // 001A9C7E lea eax, [ecx+ebp*1]
        goto loc_001A9C97;  // 001A9C81 jmp 0x001A9C97
    }
    c.edx = c.esi + 0x3u;  // 001A9C83 lea edx, [esi+0x03]
    Push(c, c.edx);  // 001A9C86 push edx
    Push(c, c.esi);  // 001A9C87 push esi
    c.ecx = c.esp + 0x38u;  // 001A9C88 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x001A9C91);  // 001A9C8C call 0x00015A90
    c.eax = R32(c.esp + 0x30u);  // 001A9C91 mov eax, [esp+0x30]
    c.eax = c.eax + c.ebp;  // 001A9C95 add eax, ebp
loc_001A9C97:
    c.ecx = R32(c.edi);  // 001A9C97 mov ecx, [edi]
    W32(c.eax, c.ecx);  // 001A9C99 mov [eax], ecx
    c.ecx = R32(0x922EF8u);  // 001A9C9B mov ecx, [0x00922EF8]
    c.eax = R32(c.ecx + 0x80u);  // 001A9CA1 mov eax, [ecx+0x80]
    c.esi = c.esi + 1u;  // 001A9CA7 inc esi
    c.ebx = 0u;  // 001A9CA8 xor ebx, ebx
    c.ebp = c.ebp + 0x4u;  // 001A9CAA add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 001A9CAD lea edx, [esi-0x01]
    SetLow8(c.ebx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 001A9CB2 setl bl
    c.eax = c.ebx;  // 001A9CB5 mov eax, ebx
    if (c.eax != 0) goto loc_001A9C52;  // 001A9CB9 jnz 0x001A9C52
loc_001A9CBB:
    c.edx = R32(c.esp + 0x38u);  // 001A9CBB mov edx, [esp+0x38]
    c.eax = 0u;  // 001A9CBF xor eax, eax
    c.esi = 0u;  // 001A9CC1 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 001A9CC5 setnle al
    if (c.eax == 0) goto loc_001AA37C;  // 001A9CCA jz 0x001AA37C
    c.ebx = c.edx;  // 001A9CD0 mov ebx, edx
loc_001A9CD2:
    if (c.esi >= c.ebx) {  // 001A9CD4 jb 0x001A9CEB
        c.ecx = c.esi + 0x4u;  // 001A9CD6 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 001A9CD9 push ecx
        c.edx = c.esi + 0x1u;  // 001A9CDA lea edx, [esi+0x01]
        Push(c, c.edx);  // 001A9CDD push edx
        c.ecx = c.esp + 0x38u;  // 001A9CDE lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x001A9CE7);  // 001A9CE2 call 0x00015A90
        c.ebx = R32(c.esp + 0x38u);  // 001A9CE7 mov ebx, [esp+0x38]
    }
    c.eax = R32(c.esp + 0x30u);  // 001A9CEB mov eax, [esp+0x30]
    c.ecx = R32(c.eax + c.esi * 4);  // 001A9CEF mov ecx, [eax+esi*4]
    c.edi = c.eax + c.esi * 4;  // 001A9CF2 lea edi, [eax+esi*4]
    Push(c, c.ecx);  // 001A9CF5 push ecx
    CallAt(c, R32(0x922214u), 0x001A9CFC);  // 001A9CF6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001A9CFC add esp, 0x04
    if (c.eax == 0) goto loc_001AA368;  // 001A9D01 jz 0x001AA368
    if (c.esi >= c.ebx) {  // 001A9D09 jb 0x001A9D27
        c.edx = c.esi + 0x4u;  // 001A9D0B lea edx, [esi+0x04]
        Push(c, c.edx);  // 001A9D0E push edx
        c.eax = c.esi + 0x1u;  // 001A9D0F lea eax, [esi+0x01]
        Push(c, c.eax);  // 001A9D12 push eax
        c.ecx = c.esp + 0x38u;  // 001A9D13 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x001A9D1C);  // 001A9D17 call 0x00015A90
        c.ecx = R32(c.esp + 0x30u);  // 001A9D1C mov ecx, [esp+0x30]
        c.ebx = R32(c.esp + 0x38u);  // 001A9D20 mov ebx, [esp+0x38]
        c.edi = c.ecx + c.esi * 4;  // 001A9D24 lea edi, [ecx+esi*4]
    }
    c.ebp = R32(c.edi);  // 001A9D27 mov ebp, [edi]
    Push(c, c.ebp);  // 001A9D29 push ebp
    CallAt(c, R32(0x922214u), 0x001A9D30);  // 001A9D2A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001A9D30 add esp, 0x04
    if (c.eax == 0) goto loc_001AA368;  // 001A9D35 jz 0x001AA368
    Push(c, c.ebp);  // 001A9D3B push ebp
    CallAt(c, 0x0011DB20, 0x001A9D41);  // 001A9D3C call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001A9D41 add esp, 0x04
    if (c.eax == 0) goto loc_001AA368;  // 001A9D46 jz 0x001AA368
    Push(c, 0xF3B8DCE5u);  // 001A9D4C push 0xF3B8DCE5
    c.ecx = c.eax;  // 001A9D51 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001A9D58);  // 001A9D53 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 001A9D5A mov ecx, [0x00922EC0]
    if (ua != 0) {  // 001A9D60 jz 0x001A9D66
        c.eax = R32(c.eax);  // 001A9D62 mov eax, [eax]
        goto loc_001A9D68;  // 001A9D64 jmp 0x001A9D68
    }
    c.eax = c.ecx;  // 001A9D66 mov eax, ecx
loc_001A9D68:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 001A9D6A setnz al
    if ((c.eax & 0xFF) == 0) goto loc_001AA368;  // 001A9D6F jz 0x001AA368
    if (c.esi >= c.ebx) {  // 001A9D77 jb 0x001A9D95
        c.edx = c.esi + 0x4u;  // 001A9D79 lea edx, [esi+0x04]
        Push(c, c.edx);  // 001A9D7C push edx
        c.eax = c.esi + 0x1u;  // 001A9D7D lea eax, [esi+0x01]
        Push(c, c.eax);  // 001A9D80 push eax
        c.ecx = c.esp + 0x38u;  // 001A9D81 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x001A9D8A);  // 001A9D85 call 0x00015A90
        c.ecx = R32(c.esp + 0x30u);  // 001A9D8A mov ecx, [esp+0x30]
        c.ebx = R32(c.esp + 0x38u);  // 001A9D8E mov ebx, [esp+0x38]
        c.edi = c.ecx + c.esi * 4;  // 001A9D92 lea edi, [ecx+esi*4]
    }
    c.eax = R32(c.edi);  // 001A9D95 mov eax, [edi]
    Push(c, c.eax);  // 001A9D97 push eax
    CallAt(c, 0x0011DB20, 0x001A9D9D);  // 001A9D98 call 0x0011DB20
    c.ebp = c.eax;  // 001A9D9D mov ebp, eax
    c.esp = c.esp + 0x4u;  // 001A9D9F add esp, 0x04
    if (c.ebp == 0) {  // 001A9DA4 jnz 0x001A9DAB
        c.ebp = 0x922E94u;  // 001A9DA6 mov ebp, 0x922E94
    }
    Push(c, 0xF3B8DCE5u);  // 001A9DAB push 0xF3B8DCE5
    c.ecx = c.ebp;  // 001A9DB0 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x001A9DB7);  // 001A9DB2 call 0x0011DB70
    if (c.eax == 0) {  // 001A9DB9 jnz 0x001A9DCD
        c.eax = R32(0x922EC0u);  // 001A9DBB mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001A9DC0 push eax
        Push(c, 0xF3B8DCE5u);  // 001A9DC1 push 0xF3B8DCE5
        c.ecx = c.ebp;  // 001A9DC6 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x001A9DCD);  // 001A9DC8 call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 001A9DCD mov edx, [eax]
    if (c.edx != R32(c.esp + 0x50u)) goto loc_001AA368;  // 001A9DD3 jnz 0x001AA368
    if (c.esi >= c.ebx) {  // 001A9DDB jb 0x001A9DF9
        c.eax = c.esi + 0x4u;  // 001A9DDD lea eax, [esi+0x04]
        Push(c, c.eax);  // 001A9DE0 push eax
        c.ecx = c.esi + 0x1u;  // 001A9DE1 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 001A9DE4 push ecx
        c.ecx = c.esp + 0x38u;  // 001A9DE5 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x001A9DEE);  // 001A9DE9 call 0x00015A90
        c.edx = R32(c.esp + 0x30u);  // 001A9DEE mov edx, [esp+0x30]
        c.ebx = R32(c.esp + 0x38u);  // 001A9DF2 mov ebx, [esp+0x38]
        c.edi = c.edx + c.esi * 4;  // 001A9DF6 lea edi, [edx+esi*4]
    }
    Push(c, c.ecx);  // 001A9DF9 push ecx
    c.eax = c.edi;  // 001A9DFA mov eax, edi
    c.eax = R32(c.eax);  // 001A9DFC mov eax, [eax]
    c.ecx = c.esp;  // 001A9DFE mov ecx, esp
    W32(c.ecx, c.eax);  // 001A9E00 mov [ecx], eax
    c.ecx = c.esp + 0x16u;  // 001A9E02 lea ecx, [esp+0x16]
    W32(c.esp + 0x30u, c.esp);  // 001A9E06 mov [esp+0x30], esp
    Push(c, c.ecx);  // 001A9E0A push ecx
    CallAt(c, 0x001907C0, 0x001A9E10);  // 001A9E0B call 0x001907C0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001A9E10 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001A9E12 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001A9E87;  // 001A9E17 jz 0x001A9E87
    c.eax = R32(0x922EF8u);  // 001A9E19 mov eax, [0x00922EF8]
    if (c.eax != 0) {  // 001A9E20 jz 0x001A9E27
        c.ebp = c.eax + 0x4u;  // 001A9E22 lea ebp, [eax+0x04]
        goto loc_001A9E29;  // 001A9E25 jmp 0x001A9E29
    }
    c.ebp = 0u;  // 001A9E27 xor ebp, ebp
loc_001A9E29:
    if (c.esi >= c.ebx) {  // 001A9E2B jb 0x001A9E45
        c.edx = c.esi + 0x4u;  // 001A9E2D lea edx, [esi+0x04]
        Push(c, c.edx);  // 001A9E30 push edx
        c.eax = c.esi + 0x1u;  // 001A9E31 lea eax, [esi+0x01]
        Push(c, c.eax);  // 001A9E34 push eax
        c.ecx = c.esp + 0x38u;  // 001A9E35 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x001A9E3E);  // 001A9E39 call 0x00015A90
        c.ecx = R32(c.esp + 0x30u);  // 001A9E3E mov ecx, [esp+0x30]
        c.edi = c.ecx + c.esi * 4;  // 001A9E42 lea edi, [ecx+esi*4]
    }
    c.ebp = R32(c.ebp);  // 001A9E45 mov ebp, [ebp]
    Push(c, 0x10u);  // 001A9E48 push 0x10
    CallAt(c, R32(0x922928u), 0x001A9E50);  // 001A9E4A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001A9E50 add esp, 0x04
    if (c.eax != 0) {  // 001A9E55 jz 0x001A9E6E
        W32(c.eax, 0x7F4A28u);  // 001A9E57 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x19C2C0u);  // 001A9E5D mov dword ptr [eax+0x04], 0x19C2C0
        W32(c.eax + 0x8u, c.ebp);  // 001A9E64 mov [eax+0x08], ebp
        c.edx = R32(c.edi);  // 001A9E67 mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 001A9E69 mov [eax+0x0C], edx
        goto loc_001A9E70;  // 001A9E6C jmp 0x001A9E70
    }
    c.eax = 0u;  // 001A9E6E xor eax, eax
loc_001A9E70:
    Push(c, 0x0u);  // 001A9E70 push 0x00
    Push(c, c.eax);  // 001A9E72 push eax
    Push(c, c.ebp);  // 001A9E73 push ebp
    Push(c, 0x0u);  // 001A9E74 push 0x00
    Push(c, 0x0u);  // 001A9E76 push 0x00
    Push(c, 0x0u);  // 001A9E78 push 0x00
    CallAt(c, R32(0x92216Cu), 0x001A9E80);  // 001A9E7A call [0x0092216C]
    c.ebx = R32(c.esp + 0x50u);  // 001A9E80 mov ebx, [esp+0x50]
    c.esp = c.esp + 0x18u;  // 001A9E84 add esp, 0x18
loc_001A9E87:
    if (c.esi >= c.ebx) {  // 001A9E89 jb 0x001A9EA7
        c.eax = c.esi + 0x4u;  // 001A9E8B lea eax, [esi+0x04]
        Push(c, c.eax);  // 001A9E8E push eax
        c.ecx = c.esi + 0x1u;  // 001A9E8F lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 001A9E92 push ecx
        c.ecx = c.esp + 0x38u;  // 001A9E93 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x001A9E9C);  // 001A9E97 call 0x00015A90
        c.edx = R32(c.esp + 0x30u);  // 001A9E9C mov edx, [esp+0x30]
        c.ebx = R32(c.esp + 0x38u);  // 001A9EA0 mov ebx, [esp+0x38]
        c.edi = c.edx + c.esi * 4;  // 001A9EA4 lea edi, [edx+esi*4]
    }
    Push(c, c.ecx);  // 001A9EA7 push ecx
    c.eax = c.edi;  // 001A9EA8 mov eax, edi
    c.eax = R32(c.eax);  // 001A9EAA mov eax, [eax]
    c.ecx = c.esp;  // 001A9EAC mov ecx, esp
    W32(c.ecx, c.eax);  // 001A9EAE mov [ecx], eax
    c.ecx = c.esp + 0x17u;  // 001A9EB0 lea ecx, [esp+0x17]
    W32(c.esp + 0x30u, c.esp);  // 001A9EB4 mov [esp+0x30], esp
    Push(c, c.ecx);  // 001A9EB8 push ecx
    CallAt(c, 0x00197550, 0x001A9EBE);  // 001A9EB9 call 0x00197550
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001A9EBE mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001A9EC0 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001A9F35;  // 001A9EC5 jz 0x001A9F35
    c.eax = R32(0x922EF8u);  // 001A9EC7 mov eax, [0x00922EF8]
    if (c.eax != 0) {  // 001A9ECE jz 0x001A9ED5
        c.ebp = c.eax + 0x4u;  // 001A9ED0 lea ebp, [eax+0x04]
        goto loc_001A9ED7;  // 001A9ED3 jmp 0x001A9ED7
    }
    c.ebp = 0u;  // 001A9ED5 xor ebp, ebp
loc_001A9ED7:
    if (c.esi >= c.ebx) {  // 001A9ED9 jb 0x001A9EF3
        c.edx = c.esi + 0x4u;  // 001A9EDB lea edx, [esi+0x04]
        Push(c, c.edx);  // 001A9EDE push edx
        c.eax = c.esi + 0x1u;  // 001A9EDF lea eax, [esi+0x01]
        Push(c, c.eax);  // 001A9EE2 push eax
        c.ecx = c.esp + 0x38u;  // 001A9EE3 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x001A9EEC);  // 001A9EE7 call 0x00015A90
        c.ecx = R32(c.esp + 0x30u);  // 001A9EEC mov ecx, [esp+0x30]
        c.edi = c.ecx + c.esi * 4;  // 001A9EF0 lea edi, [ecx+esi*4]
    }
    c.ebp = R32(c.ebp);  // 001A9EF3 mov ebp, [ebp]
    Push(c, 0x10u);  // 001A9EF6 push 0x10
    CallAt(c, R32(0x922928u), 0x001A9EFE);  // 001A9EF8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001A9EFE add esp, 0x04
    if (c.eax != 0) {  // 001A9F03 jz 0x001A9F1C
        W32(c.eax, 0x7F4A28u);  // 001A9F05 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x19BF80u);  // 001A9F0B mov dword ptr [eax+0x04], 0x19BF80
        W32(c.eax + 0x8u, c.ebp);  // 001A9F12 mov [eax+0x08], ebp
        c.edx = R32(c.edi);  // 001A9F15 mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 001A9F17 mov [eax+0x0C], edx
        goto loc_001A9F1E;  // 001A9F1A jmp 0x001A9F1E
    }
    c.eax = 0u;  // 001A9F1C xor eax, eax
loc_001A9F1E:
    Push(c, 0x0u);  // 001A9F1E push 0x00
    Push(c, c.eax);  // 001A9F20 push eax
    Push(c, c.ebp);  // 001A9F21 push ebp
    Push(c, 0x0u);  // 001A9F22 push 0x00
    Push(c, 0x0u);  // 001A9F24 push 0x00
    Push(c, 0x0u);  // 001A9F26 push 0x00
    CallAt(c, R32(0x92216Cu), 0x001A9F2E);  // 001A9F28 call [0x0092216C]
    c.ebx = R32(c.esp + 0x50u);  // 001A9F2E mov ebx, [esp+0x50]
    c.esp = c.esp + 0x18u;  // 001A9F32 add esp, 0x18
loc_001A9F35:
    if (c.esi >= c.ebx) {  // 001A9F37 jb 0x001A9F55
        c.eax = c.esi + 0x4u;  // 001A9F39 lea eax, [esi+0x04]
        Push(c, c.eax);  // 001A9F3C push eax
        c.ecx = c.esi + 0x1u;  // 001A9F3D lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 001A9F40 push ecx
        c.ecx = c.esp + 0x38u;  // 001A9F41 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x001A9F4A);  // 001A9F45 call 0x00015A90
        c.edx = R32(c.esp + 0x30u);  // 001A9F4A mov edx, [esp+0x30]
        c.ebx = R32(c.esp + 0x38u);  // 001A9F4E mov ebx, [esp+0x38]
        c.edi = c.edx + c.esi * 4;  // 001A9F52 lea edi, [edx+esi*4]
    }
    Push(c, c.ecx);  // 001A9F55 push ecx
    c.eax = c.edi;  // 001A9F56 mov eax, edi
    c.eax = R32(c.eax);  // 001A9F58 mov eax, [eax]
    c.ecx = c.esp;  // 001A9F5A mov ecx, esp
    W32(c.ecx, c.eax);  // 001A9F5C mov [ecx], eax
    c.ecx = c.esp + 0x18u;  // 001A9F5E lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.esp);  // 001A9F62 mov [esp+0x30], esp
    Push(c, c.ecx);  // 001A9F66 push ecx
    CallAt(c, 0x00192970, 0x001A9F6C);  // 001A9F67 call 0x00192970
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001A9F6C mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001A9F6E add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001A9FCF;  // 001A9F73 jz 0x001A9FCF
    if (c.esi >= c.ebx) {  // 001A9F77 jb 0x001A9F95
        c.edx = c.esi + 0x4u;  // 001A9F79 lea edx, [esi+0x04]
        Push(c, c.edx);  // 001A9F7C push edx
        c.eax = c.esi + 0x1u;  // 001A9F7D lea eax, [esi+0x01]
        Push(c, c.eax);  // 001A9F80 push eax
        c.ecx = c.esp + 0x38u;  // 001A9F81 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x001A9F8A);  // 001A9F85 call 0x00015A90
        c.ecx = R32(c.esp + 0x30u);  // 001A9F8A mov ecx, [esp+0x30]
        c.ebx = R32(c.esp + 0x38u);  // 001A9F8E mov ebx, [esp+0x38]
        c.edi = c.ecx + c.esi * 4;  // 001A9F92 lea edi, [ecx+esi*4]
    }
    c.eax = c.edi;  // 001A9F95 mov eax, edi
    c.ebp = R32(c.eax);  // 001A9F97 mov ebp, [eax]
    Push(c, 0xCu);  // 001A9F99 push 0x0C
    CallAt(c, R32(0x922928u), 0x001A9FA1);  // 001A9F9B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001A9FA1 add esp, 0x04
    if (c.eax != 0) {  // 001A9FA6 jz 0x001A9FBA
        W32(c.eax, 0x7F5BA0u);  // 001A9FA8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x19BD80u);  // 001A9FAE mov dword ptr [eax+0x04], 0x19BD80
        W32(c.eax + 0x8u, c.ebp);  // 001A9FB5 mov [eax+0x08], ebp
        goto loc_001A9FBC;  // 001A9FB8 jmp 0x001A9FBC
    }
    c.eax = 0u;  // 001A9FBA xor eax, eax
loc_001A9FBC:
    Push(c, 0x0u);  // 001A9FBC push 0x00
    Push(c, c.eax);  // 001A9FBE push eax
    Push(c, c.ebp);  // 001A9FBF push ebp
    Push(c, 0x0u);  // 001A9FC0 push 0x00
    Push(c, 0x0u);  // 001A9FC2 push 0x00
    Push(c, 0x0u);  // 001A9FC4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x001A9FCC);  // 001A9FC6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 001A9FCC add esp, 0x18
loc_001A9FCF:
    if (c.esi >= c.ebx) {  // 001A9FD1 jb 0x001A9FEF
        c.edx = c.esi + 0x4u;  // 001A9FD3 lea edx, [esi+0x04]
        Push(c, c.edx);  // 001A9FD6 push edx
        c.eax = c.esi + 0x1u;  // 001A9FD7 lea eax, [esi+0x01]
        Push(c, c.eax);  // 001A9FDA push eax
        c.ecx = c.esp + 0x38u;  // 001A9FDB lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x001A9FE4);  // 001A9FDF call 0x00015A90
        c.ecx = R32(c.esp + 0x30u);  // 001A9FE4 mov ecx, [esp+0x30]
        c.ebx = R32(c.esp + 0x38u);  // 001A9FE8 mov ebx, [esp+0x38]
        c.edi = c.ecx + c.esi * 4;  // 001A9FEC lea edi, [ecx+esi*4]
    }
    c.eax = c.edi;  // 001A9FEF mov eax, edi
    c.edx = R32(c.eax);  // 001A9FF1 mov edx, [eax]
    Push(c, c.ecx);  // 001A9FF3 push ecx
    c.ecx = c.esp;  // 001A9FF4 mov ecx, esp
    c.eax = c.esp + 0x19u;  // 001A9FF6 lea eax, [esp+0x19]
    W32(c.esp + 0x30u, c.esp);  // 001A9FFA mov [esp+0x30], esp
    Push(c, c.eax);  // 001A9FFE push eax
    W32(c.ecx, c.edx);  // 001A9FFF mov [ecx], edx
    CallAt(c, 0x00190730, 0x001AA006);  // 001AA001 call 0x00190730
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001AA006 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001AA008 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001AA069;  // 001AA00D jz 0x001AA069
    if (c.esi >= c.ebx) {  // 001AA011 jb 0x001AA02F
        c.ecx = c.esi + 0x4u;  // 001AA013 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 001AA016 push ecx
        c.edx = c.esi + 0x1u;  // 001AA017 lea edx, [esi+0x01]
        Push(c, c.edx);  // 001AA01A push edx
        c.ecx = c.esp + 0x38u;  // 001AA01B lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x001AA024);  // 001AA01F call 0x00015A90
        c.eax = R32(c.esp + 0x30u);  // 001AA024 mov eax, [esp+0x30]
        c.ebx = R32(c.esp + 0x38u);  // 001AA028 mov ebx, [esp+0x38]
        c.edi = c.eax + c.esi * 4;  // 001AA02C lea edi, [eax+esi*4]
    }
    c.eax = c.edi;  // 001AA02F mov eax, edi
    c.ebp = R32(c.eax);  // 001AA031 mov ebp, [eax]
    Push(c, 0xCu);  // 001AA033 push 0x0C
    CallAt(c, R32(0x922928u), 0x001AA03B);  // 001AA035 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001AA03B add esp, 0x04
    if (c.eax != 0) {  // 001AA040 jz 0x001AA054
        W32(c.eax, 0x7F5BA0u);  // 001AA042 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x19BEC0u);  // 001AA048 mov dword ptr [eax+0x04], 0x19BEC0
        W32(c.eax + 0x8u, c.ebp);  // 001AA04F mov [eax+0x08], ebp
        goto loc_001AA056;  // 001AA052 jmp 0x001AA056
    }
    c.eax = 0u;  // 001AA054 xor eax, eax
loc_001AA056:
    Push(c, 0x0u);  // 001AA056 push 0x00
    Push(c, c.eax);  // 001AA058 push eax
    Push(c, c.ebp);  // 001AA059 push ebp
    Push(c, 0x0u);  // 001AA05A push 0x00
    Push(c, 0x0u);  // 001AA05C push 0x00
    Push(c, 0x0u);  // 001AA05E push 0x00
    CallAt(c, R32(0x92216Cu), 0x001AA066);  // 001AA060 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 001AA066 add esp, 0x18
loc_001AA069:
    if (c.esi >= c.ebx) {  // 001AA06B jb 0x001AA085
        c.ecx = c.esi + 0x4u;  // 001AA06D lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 001AA070 push ecx
        c.edx = c.esi + 0x1u;  // 001AA071 lea edx, [esi+0x01]
        Push(c, c.edx);  // 001AA074 push edx
        c.ecx = c.esp + 0x38u;  // 001AA075 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x001AA07E);  // 001AA079 call 0x00015A90
        c.eax = R32(c.esp + 0x30u);  // 001AA07E mov eax, [esp+0x30]
        c.edi = c.eax + c.esi * 4;  // 001AA082 lea edi, [eax+esi*4]
    }
    c.ecx = c.esp + 0x1Cu;  // 001AA085 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 001AA089 push ecx
    c.ecx = c.edi;  // 001AA08A mov ecx, edi
    CallAt(c, 0x00119EF0, 0x001AA091);  // 001AA08C call 0x00119EF0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x1Cu;  // 001AA094 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 001AA098 setnz bl
    CallAt(c, 0x0011D640, 0x001AA0A0);  // 001AA09B call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.eax = R32(c.esp + 0x38u);  // 001AA0A2 mov eax, [esp+0x38]
    if (ua == 0) goto loc_001AA2D6;  // 001AA0A6 jz 0x001AA2D6
    if (c.esi >= c.eax) {  // 001AA0AE jb 0x001AA0C8
        c.edx = c.esi + 0x4u;  // 001AA0B0 lea edx, [esi+0x04]
        Push(c, c.edx);  // 001AA0B3 push edx
        c.eax = c.esi + 0x1u;  // 001AA0B4 lea eax, [esi+0x01]
        Push(c, c.eax);  // 001AA0B7 push eax
        c.ecx = c.esp + 0x38u;  // 001AA0B8 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x001AA0C1);  // 001AA0BC call 0x00015A90
        c.ecx = R32(c.esp + 0x30u);  // 001AA0C1 mov ecx, [esp+0x30]
        c.edi = c.ecx + c.esi * 4;  // 001AA0C5 lea edi, [ecx+esi*4]
    }
    c.edx = c.esp + 0x20u;  // 001AA0C8 lea edx, [esp+0x20]
    c.ecx = c.edi;  // 001AA0CC mov ecx, edi
    Push(c, c.edx);  // 001AA0CE push edx
    CallAt(c, 0x00119EF0, 0x001AA0D4);  // 001AA0CF call 0x00119EF0
    Push(c, 0x8246FCu);  // 001AA0D4 push 0x8246FC
    Push(c, c.eax);  // 001AA0D9 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 001AA0DA mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D7C0, 0x001AA0E4);  // 001AA0DF call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001AA0E4 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 001AA0E7 lea ecx, [esp+0x20]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001AA0EB mov bl, al
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 001AA0ED mov byte ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D640, 0x001AA0F7);  // 001AA0F2 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 001AA0F9 jz 0x001AA143
        if (c.esi >= R32(c.esp + 0x38u)) {  // 001AA0FF jb 0x001AA119
            c.eax = c.esi + 0x4u;  // 001AA101 lea eax, [esi+0x04]
            Push(c, c.eax);  // 001AA104 push eax
            c.ecx = c.esi + 0x1u;  // 001AA105 lea ecx, [esi+0x01]
            Push(c, c.ecx);  // 001AA108 push ecx
            c.ecx = c.esp + 0x38u;  // 001AA109 lea ecx, [esp+0x38]
            CallAt(c, 0x00015A90, 0x001AA112);  // 001AA10D call 0x00015A90
            c.edx = R32(c.esp + 0x30u);  // 001AA112 mov edx, [esp+0x30]
            c.edi = c.edx + c.esi * 4;  // 001AA116 lea edi, [edx+esi*4]
        }
        c.edi = R32(c.edi);  // 001AA119 mov edi, [edi]
        Push(c, 0xCu);  // 001AA11B push 0x0C
        CallAt(c, R32(0x922928u), 0x001AA123);  // 001AA11D call [0x00922928]
        c.esp = c.esp + 0x4u;  // 001AA123 add esp, 0x04
        if (c.eax == 0) goto loc_001AA353;  // 001AA128 jz 0x001AA353
        W32(c.eax, 0x7F5BA0u);  // 001AA12E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x19C6C0u);  // 001AA134 mov dword ptr [eax+0x04], 0x19C6C0
        W32(c.eax + 0x8u, c.edi);  // 001AA13B mov [eax+0x08], edi
        goto loc_001AA355;  // 001AA13E jmp 0x001AA355
    }
    c.ebp = R32(c.esp + 0x38u);  // 001AA143 mov ebp, [esp+0x38]
    if (c.esi >= c.ebp) {  // 001AA149 jb 0x001AA167
        c.eax = c.esi + 0x4u;  // 001AA14B lea eax, [esi+0x04]
        Push(c, c.eax);  // 001AA14E push eax
        c.ecx = c.esi + 0x1u;  // 001AA14F lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 001AA152 push ecx
        c.ecx = c.esp + 0x38u;  // 001AA153 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x001AA15C);  // 001AA157 call 0x00015A90
        c.edx = R32(c.esp + 0x30u);  // 001AA15C mov edx, [esp+0x30]
        c.ebp = R32(c.esp + 0x38u);  // 001AA160 mov ebp, [esp+0x38]
        c.edi = c.edx + c.esi * 4;  // 001AA164 lea edi, [edx+esi*4]
    }
    c.eax = c.esp + 0x28u;  // 001AA167 lea eax, [esp+0x28]
    c.ecx = c.edi;  // 001AA16B mov ecx, edi
    Push(c, c.eax);  // 001AA16D push eax
    CallAt(c, 0x00119EF0, 0x001AA173);  // 001AA16E call 0x00119EF0
    c.ebx = R32(c.esp + 0x18u);  // 001AA173 mov ebx, [esp+0x18]
    Push(c, 0x8246E0u);  // 001AA177 push 0x8246E0
    c.ebx = c.ebx | 0x1u;  // 001AA17C or ebx, 0x01
    Push(c, c.eax);  // 001AA17F push eax
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 001AA180 mov byte ptr [esp+0x4C], 0x02
    W32(c.esp + 0x20u, c.ebx);  // 001AA185 mov [esp+0x20], ebx
    CallAt(c, 0x0011D7C0, 0x001AA18E);  // 001AA189 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001AA18E add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 001AA193 jnz 0x001AA1E7
        if (c.esi >= c.ebp) {  // 001AA197 jb 0x001AA1B5
            c.ecx = c.esi + 0x4u;  // 001AA199 lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 001AA19C push ecx
            c.edx = c.esi + 0x1u;  // 001AA19D lea edx, [esi+0x01]
            Push(c, c.edx);  // 001AA1A0 push edx
            c.ecx = c.esp + 0x38u;  // 001AA1A1 lea ecx, [esp+0x38]
            CallAt(c, 0x00015A90, 0x001AA1AA);  // 001AA1A5 call 0x00015A90
            c.eax = R32(c.esp + 0x30u);  // 001AA1AA mov eax, [esp+0x30]
            c.ebp = R32(c.esp + 0x38u);  // 001AA1AE mov ebp, [esp+0x38]
            c.edi = c.eax + c.esi * 4;  // 001AA1B2 lea edi, [eax+esi*4]
        }
        c.edx = c.esp + 0x24u;  // 001AA1B5 lea edx, [esp+0x24]
        c.ecx = c.edi;  // 001AA1B9 mov ecx, edi
        Push(c, c.edx);  // 001AA1BB push edx
        CallAt(c, 0x00119EF0, 0x001AA1C1);  // 001AA1BC call 0x00119EF0
        Push(c, 0x8246C8u);  // 001AA1C1 push 0x8246C8
        c.ebx = c.ebx | 0x2u;  // 001AA1C6 or ebx, 0x02
        Push(c, c.eax);  // 001AA1C9 push eax
        W32(c.esp + 0x4Cu, 0x3u);  // 001AA1CA mov dword ptr [esp+0x4C], 0x03
        W32(c.esp + 0x20u, c.ebx);  // 001AA1D2 mov [esp+0x20], ebx
        CallAt(c, 0x0011D7C0, 0x001AA1DB);  // 001AA1D6 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 001AA1DB add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x11u, uint8_t(0x0u));  // 001AA1E0 mov byte ptr [esp+0x11], 0x00
        if (ua == 0) goto loc_001AA1EC;  // 001AA1E5 jz 0x001AA1EC
    }
    W8(c.esp + 0x11u, uint8_t(0x1u));  // 001AA1E7 mov byte ptr [esp+0x11], 0x01
loc_001AA1EC:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x44u, 0x2u);  // 001AA1EF mov dword ptr [esp+0x44], 0x02
    if ((ua & ub) != 0) {  // 001AA1F7 jz 0x001AA209
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 001AA1F9 and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x24u;  // 001AA1FC lea ecx, [esp+0x24]
        W32(c.esp + 0x18u, c.ebx);  // 001AA200 mov [esp+0x18], ebx
        CallAt(c, 0x0011D640, 0x001AA209);  // 001AA204 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x44u, 0x0u);  // 001AA20C mov dword ptr [esp+0x44], 0x00
    if ((ua & ub) != 0) {  // 001AA214 jz 0x001AA226
        c.ebx = c.ebx & 0xFFFFFFFEu;  // 001AA216 and ebx, 0xFFFFFFFE
        c.ecx = c.esp + 0x28u;  // 001AA219 lea ecx, [esp+0x28]
        W32(c.esp + 0x18u, c.ebx);  // 001AA21D mov [esp+0x18], ebx
        CallAt(c, 0x0011D640, 0x001AA226);  // 001AA221 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x11u)));  // 001AA226 mov al, byte ptr [esp+0x11]
    if ((c.eax & 0xFF) != 0) {  // 001AA22C jz 0x001AA26C
        if (c.esi >= c.ebp) {  // 001AA230 jb 0x001AA24A
            c.eax = c.esi + 0x4u;  // 001AA232 lea eax, [esi+0x04]
            Push(c, c.eax);  // 001AA235 push eax
            c.ecx = c.esi + 0x1u;  // 001AA236 lea ecx, [esi+0x01]
            Push(c, c.ecx);  // 001AA239 push ecx
            c.ecx = c.esp + 0x38u;  // 001AA23A lea ecx, [esp+0x38]
            CallAt(c, 0x00015A90, 0x001AA243);  // 001AA23E call 0x00015A90
            c.edx = R32(c.esp + 0x30u);  // 001AA243 mov edx, [esp+0x30]
            c.edi = c.edx + c.esi * 4;  // 001AA247 lea edi, [edx+esi*4]
        }
        Push(c, c.ecx);  // 001AA24A push ecx
        c.ecx = R32(c.edi);  // 001AA24B mov ecx, [edi]
        c.eax = c.esp;  // 001AA24D mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 001AA24F mov [esp+0x30], esp
        Push(c, 0x19C800u);  // 001AA253 push 0x19C800
        Push(c, 0x0u);  // 001AA258 push 0x00
        Push(c, 0x0u);  // 001AA25A push 0x00
        Push(c, 0x0u);  // 001AA25C push 0x00
        Push(c, 0x0u);  // 001AA25E push 0x00
        W32(c.eax, c.ecx);  // 001AA260 mov [eax], ecx
        CallAt(c, 0x0011A910, 0x001AA267);  // 001AA262 call 0x0011A910
        goto loc_001AA365;  // 001AA267 jmp 0x001AA365
    }
    if (c.esi >= c.ebp) {  // 001AA26E jb 0x001AA288
        c.edx = c.esi + 0x4u;  // 001AA270 lea edx, [esi+0x04]
        Push(c, c.edx);  // 001AA273 push edx
        c.eax = c.esi + 0x1u;  // 001AA274 lea eax, [esi+0x01]
        Push(c, c.eax);  // 001AA277 push eax
        c.ecx = c.esp + 0x38u;  // 001AA278 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x001AA281);  // 001AA27C call 0x00015A90
        c.ecx = R32(c.esp + 0x30u);  // 001AA281 mov ecx, [esp+0x30]
        c.edi = c.ecx + c.esi * 4;  // 001AA285 lea edi, [ecx+esi*4]
    }
    c.edx = R32(c.edi);  // 001AA288 mov edx, [edi]
    Push(c, c.ecx);  // 001AA28A push ecx
    c.eax = c.esp;  // 001AA28B mov eax, esp
    W32(c.eax, c.edx);  // 001AA28D mov [eax], edx
    c.eax = c.esp + 0x1Au;  // 001AA28F lea eax, [esp+0x1A]
    W32(c.esp + 0x30u, c.esp);  // 001AA293 mov [esp+0x30], esp
    Push(c, c.eax);  // 001AA297 push eax
    CallAt(c, 0x00197550, 0x001AA29D);  // 001AA298 call 0x00197550
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001AA29D mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001AA29F add esp, 0x08
    if ((c.ecx & 0xFF) != 0) goto loc_001AA368;  // 001AA2A4 jnz 0x001AA368
    Push(c, c.esi);  // 001AA2AA push esi
    c.ecx = c.esp + 0x34u;  // 001AA2AB lea ecx, [esp+0x34]
    CallAt(c, 0x0045CB70, 0x001AA2B4);  // 001AA2AF call 0x0045CB70
    c.edx = R32(c.eax);  // 001AA2B4 mov edx, [eax]
    Push(c, c.ecx);  // 001AA2B6 push ecx
    c.ecx = c.esp;  // 001AA2B7 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 001AA2B9 mov [esp+0x30], esp
    Push(c, 0x19C660u);  // 001AA2BD push 0x19C660
    Push(c, 0x0u);  // 001AA2C2 push 0x00
    Push(c, 0x0u);  // 001AA2C4 push 0x00
    Push(c, 0x0u);  // 001AA2C6 push 0x00
    Push(c, 0x0u);  // 001AA2C8 push 0x00
    W32(c.ecx, c.edx);  // 001AA2CA mov [ecx], edx
    CallAt(c, 0x0011A910, 0x001AA2D1);  // 001AA2CC call 0x0011A910
    goto loc_001AA365;  // 001AA2D1 jmp 0x001AA365
loc_001AA2D6:
    if (c.esi >= c.eax) {  // 001AA2D8 jb 0x001AA2F2
        c.eax = c.esi + 0x4u;  // 001AA2DA lea eax, [esi+0x04]
        Push(c, c.eax);  // 001AA2DD push eax
        c.ecx = c.esi + 0x1u;  // 001AA2DE lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 001AA2E1 push ecx
        c.ecx = c.esp + 0x38u;  // 001AA2E2 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x001AA2EB);  // 001AA2E6 call 0x00015A90
        c.edx = R32(c.esp + 0x30u);  // 001AA2EB mov edx, [esp+0x30]
        c.edi = c.edx + c.esi * 4;  // 001AA2EF lea edi, [edx+esi*4]
    }
    Push(c, c.ecx);  // 001AA2F2 push ecx
    c.eax = c.edi;  // 001AA2F3 mov eax, edi
    c.eax = R32(c.eax);  // 001AA2F5 mov eax, [eax]
    c.ecx = c.esp;  // 001AA2F7 mov ecx, esp
    W32(c.ecx, c.eax);  // 001AA2F9 mov [ecx], eax
    c.ecx = c.esp + 0x1Bu;  // 001AA2FB lea ecx, [esp+0x1B]
    W32(c.esp + 0x30u, c.esp);  // 001AA2FF mov [esp+0x30], esp
    Push(c, c.ecx);  // 001AA303 push ecx
    CallAt(c, 0x00197550, 0x001AA309);  // 001AA304 call 0x00197550
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001AA309 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001AA30B add esp, 0x08
    if ((c.ecx & 0xFF) != 0) goto loc_001AA368;  // 001AA310 jnz 0x001AA368
    if (c.esi >= R32(c.esp + 0x38u)) {  // 001AA316 jb 0x001AA330
        c.edx = c.esi + 0x4u;  // 001AA318 lea edx, [esi+0x04]
        Push(c, c.edx);  // 001AA31B push edx
        c.eax = c.esi + 0x1u;  // 001AA31C lea eax, [esi+0x01]
        Push(c, c.eax);  // 001AA31F push eax
        c.ecx = c.esp + 0x38u;  // 001AA320 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x001AA329);  // 001AA324 call 0x00015A90
        c.ecx = R32(c.esp + 0x30u);  // 001AA329 mov ecx, [esp+0x30]
        c.edi = c.ecx + c.esi * 4;  // 001AA32D lea edi, [ecx+esi*4]
    }
    c.edi = R32(c.edi);  // 001AA330 mov edi, [edi]
    Push(c, 0xCu);  // 001AA332 push 0x0C
    CallAt(c, R32(0x922928u), 0x001AA33A);  // 001AA334 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001AA33A add esp, 0x04
    if (c.eax == 0) goto loc_001AA353;  // 001AA33F jz 0x001AA353
    W32(c.eax, 0x7F5BA0u);  // 001AA341 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x19C660u);  // 001AA347 mov dword ptr [eax+0x04], 0x19C660
    W32(c.eax + 0x8u, c.edi);  // 001AA34E mov [eax+0x08], edi
    goto loc_001AA355;  // 001AA351 jmp 0x001AA355
loc_001AA353:
    c.eax = 0u;  // 001AA353 xor eax, eax
loc_001AA355:
    Push(c, 0x0u);  // 001AA355 push 0x00
    Push(c, c.eax);  // 001AA357 push eax
    Push(c, c.edi);  // 001AA358 push edi
    Push(c, 0x0u);  // 001AA359 push 0x00
    Push(c, 0x0u);  // 001AA35B push 0x00
    Push(c, 0x0u);  // 001AA35D push 0x00
    CallAt(c, R32(0x92216Cu), 0x001AA365);  // 001AA35F call [0x0092216C]
loc_001AA365:
    c.esp = c.esp + 0x18u;  // 001AA365 add esp, 0x18
loc_001AA368:
    c.ebx = R32(c.esp + 0x38u);  // 001AA368 mov ebx, [esp+0x38]
    c.esi = c.esi + 1u;  // 001AA36C inc esi
    c.eax = 0u;  // 001AA36D xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebx)) ? 1u : 0u);  // 001AA371 setl al
    if (c.eax != 0) goto loc_001A9CD2;  // 001AA376 jnz 0x001A9CD2
loc_001AA37C:
    c.eax = R32(c.esp + 0x30u);  // 001AA37C mov eax, [esp+0x30]
    ua = c.eax;
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 001AA382 mov dword ptr [esp+0x44], 0xFFFFFFFF
    if (ua != 0) {  // 001AA38A jz 0x001AA395
        Push(c, c.eax);  // 001AA38C push eax
        CallAt(c, 0x002F5E10, 0x001AA392);  // 001AA38D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001AA392 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 001AA395 mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 001AA399 pop edi
    c.esi = Pop(c);  // 001AA39A pop esi
    c.ebp = Pop(c);  // 001AA39B pop ebp
    W32(c.fs_base, c.ecx);  // 001AA39C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001AA3A3 pop ebx
    c.esp = c.esp + 0x38u;  // 001AA3A4 add esp, 0x38
    return Ret(c);  // 001AA3A7 ret
}

// BroScr_CornerBRun2AlertRight (001D00C0): the arrival at a right corner standing, second set of anims: the stop anim, the fields and pose set, a reload, a turn of 90 degrees, then the anims for hiding, looking or staying alert, by chance, combat and suppression
void BroScr_CornerBRun2AlertRight(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001D00C0 push 0xFFFFFFFF
    Push(c, 0x371847u);  // 001D00C2 push 0x371847
    c.eax = R32(c.fs_base);  // 001D00C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001D00CD push eax
    W32(c.fs_base, c.esp);  // 001D00CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 001D00D5 sub esp, 0x08
    Push(c, c.ebx);  // 001D00D8 push ebx
    Push(c, c.ebp);  // 001D00D9 push ebp
    Push(c, c.esi);  // 001D00DA push esi
    Push(c, c.edi);  // 001D00DB push edi
    Push(c, 0x83ADFCu);  // 001D00DC push 0x83ADFC
    c.ecx = c.esp + 0x14u;  // 001D00E1 lea ecx, [esp+0x14]
    SetLow8(c.ebx, 0u);  // 001D00E5 xor bl, bl
    CallAt(c, 0x0011EB50, 0x001D00EC);  // 001D00E7 call 0x0011EB50
    c.ebp = R32(c.esp + 0x2Cu);  // 001D00EC mov ebp, [esp+0x2C]
    c.esi = R32(c.esp + 0x28u);  // 001D00F0 mov esi, [esp+0x28]
    Push(c, 0x0u);  // 001D00F4 push 0x00
    Push(c, c.ebp);  // 001D00F6 push ebp
    c.eax = c.esp + 0x18u;  // 001D00F7 lea eax, [esp+0x18]
    Push(c, c.eax);  // 001D00FB push eax
    Push(c, c.esi);  // 001D00FC push esi
    W32(c.esp + 0x30u, 0x0u);  // 001D00FD mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x922740u), 0x001D010B);  // 001D0105 call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001D010B add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 001D010E lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 001D0112 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001D011F);  // 001D011A call 0x0011D640
    Push(c, c.esi);  // 001D011F push esi
    CallAt(c, 0x0011DB20, 0x001D0125);  // 001D0120 call 0x0011DB20
    c.edi = c.eax;  // 001D0125 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D0127 add esp, 0x04
    if (c.edi == 0) {  // 001D012C jnz 0x001D0133
        c.edi = 0x922E94u;  // 001D012E mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001D0133 push 0xCCEE5C1
    c.ecx = c.edi;  // 001D0138 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D013F);  // 001D013A call 0x0011DB70
    if (c.eax == 0) {  // 001D0141 jnz 0x001D0155
        c.eax = R32(0x922EB4u);  // 001D0143 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D0148 push eax
        Push(c, 0xCCEE5C1u);  // 001D0149 push 0xCCEE5C1
        c.ecx = c.edi;  // 001D014E mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D0155);  // 001D0150 call 0x0011EA10
    }
    if (R32(c.eax) != 0x385D90u) {  // 001D015B jz 0x001D0213
        Push(c, c.ecx);  // 001D0161 push ecx
        c.eax = c.esp;  // 001D0162 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 001D0164 mov [esp+0x30], esp
        W32(c.eax, c.esi);  // 001D0168 mov [eax], esi
        CallAt(c, 0x00196C70, 0x001D016F);  // 001D016A call 0x00196C70
        c.ecx = R32(c.eax);  // 001D016F mov ecx, [eax]
        c.eax = R32(0x8CD7DCu);  // 001D0171 mov eax, [0x008CD7DC]
        Push(c, 0x1u);  // 001D0176 push 0x01
        c.edx = c.ecx;  // 001D0178 mov edx, ecx
        Push(c, c.edx);  // 001D017A push edx
        Push(c, 0x3E800000u);  // 001D017B push 0x3E800000
        Push(c, 0x3F800000u);  // 001D0180 push 0x3F800000
        Push(c, c.eax);  // 001D0185 push eax
        W32(c.esp + 0x44u, c.ecx);  // 001D0186 mov [esp+0x44], ecx
        c.ecx = R32(0x8CE118u);  // 001D018A mov ecx, [0x008CE118]
        Push(c, c.ecx);  // 001D0190 push ecx
        Push(c, 0x9A7145F5u);  // 001D0191 push 0x9A7145F5
        Push(c, c.esi);  // 001D0196 push esi
        CallAt(c, R32(0x9225E4u), 0x001D019D);  // 001D0197 call [0x009225E4]
        c.esp = c.esp + 0x20u;  // 001D019D add esp, 0x20
        c.ecx = c.esp;  // 001D01A0 mov ecx, esp
        W32(c.esp + 0x30u, c.esp);  // 001D01A2 mov [esp+0x30], esp
        Push(c, 0x922E90u);  // 001D01A6 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x001D01B0);  // 001D01AB call 0x0011D5E0
        Push(c, 0x0u);  // 001D01B0 push 0x00
        c.eax = 0x9A7145F5u;  // 001D01B2 mov eax, 0x9A7145F5
        Push(c, c.eax);  // 001D01B7 push eax
        Push(c, c.ecx);  // 001D01B8 push ecx
        c.eax = c.esp;  // 001D01B9 mov eax, esp
        c.edx = c.esp + 0x3Cu;  // 001D01BB lea edx, [esp+0x3C]
        W32(c.esp + 0x20u, c.esp);  // 001D01BF mov [esp+0x20], esp
        Push(c, c.edx);  // 001D01C3 push edx
        W32(c.eax, c.esi);  // 001D01C4 mov [eax], esi
        CallAt(c, 0x001ADA20, 0x001D01CB);  // 001D01C6 call 0x001ADA20
        c.esp = c.esp + 0x14u;  // 001D01CB add esp, 0x14
        c.ecx = c.esp + 0x2Cu;  // 001D01CE lea ecx, [esp+0x2C]
        CallAt(c, 0x0011D640, 0x001D01D7);  // 001D01D2 call 0x0011D640
        Push(c, c.ecx);  // 001D01D7 push ecx
        c.eax = c.esp;  // 001D01D8 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 001D01DA mov [esp+0x30], esp
        W32(c.eax, c.esi);  // 001D01DE mov [eax], esi
        c.eax = c.esp + 0x30u;  // 001D01E0 lea eax, [esp+0x30]
        Push(c, c.eax);  // 001D01E4 push eax
        CallAt(c, 0x001A1510, 0x001D01EA);  // 001D01E5 call 0x001A1510
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001D01EA mov cl, byte ptr [eax]
        c.esp = c.esp + 0x8u;  // 001D01EC add esp, 0x08
        if ((c.ecx & 0xFF) == 0) {  // 001D01F1 jnz 0x001D0211
            Push(c, c.ecx);  // 001D01F3 push ecx
            c.eax = c.esp;  // 001D01F4 mov eax, esp
            W32(c.esp + 0x30u, c.esp);  // 001D01F6 mov [esp+0x30], esp
            Push(c, c.ecx);  // 001D01FA push ecx
            W32(c.eax, 0x0u);  // 001D01FB mov dword ptr [eax], 0x00
            c.eax = c.esp;  // 001D0201 mov eax, esp
            W32(c.esp + 0x34u, c.esp);  // 001D0203 mov [esp+0x34], esp
            W32(c.eax, c.esi);  // 001D0207 mov [eax], esi
            CallAt(c, 0x001A0DC0, 0x001D020E);  // 001D0209 call 0x001A0DC0
            c.esp = c.esp + 0x8u;  // 001D020E add esp, 0x08
        }
        SetLow8(c.ebx, 0x1u);  // 001D0211 mov bl, 0x01
    }
    Push(c, c.esi);  // 001D0213 push esi
    CallAt(c, 0x0011DB20, 0x001D0219);  // 001D0214 call 0x0011DB20
    c.edi = c.eax;  // 001D0219 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D021B add esp, 0x04
    if (c.edi == 0) {  // 001D0220 jnz 0x001D0227
        c.edi = 0x922E94u;  // 001D0222 mov edi, 0x922E94
    }
    Push(c, 0xBFC60F36u);  // 001D0227 push 0xBFC60F36
    c.ecx = c.edi;  // 001D022C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D0233);  // 001D022E call 0x0011DB70
    if (c.eax == 0) {  // 001D0235 jnz 0x001D0249
        c.eax = R32(0x922EB4u);  // 001D0237 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D023C push eax
        Push(c, 0xBFC60F36u);  // 001D023D push 0xBFC60F36
        c.ecx = c.edi;  // 001D0242 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D0249);  // 001D0244 call 0x0011EA10
    }
    Push(c, c.esi);  // 001D0249 push esi
    W32(c.eax, 0x62u);  // 001D024A mov dword ptr [eax], 0x62
    CallAt(c, 0x0011DB20, 0x001D0255);  // 001D0250 call 0x0011DB20
    c.edi = c.eax;  // 001D0255 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D0257 add esp, 0x04
    if (c.edi == 0) {  // 001D025C jnz 0x001D0263
        c.edi = 0x922E94u;  // 001D025E mov edi, 0x922E94
    }
    Push(c, 0x175567A8u);  // 001D0263 push 0x175567A8
    c.ecx = c.edi;  // 001D0268 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D026F);  // 001D026A call 0x0011DB70
    if (c.eax == 0) {  // 001D0271 jnz 0x001D0285
        c.eax = R32(0x922EB4u);  // 001D0273 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D0278 push eax
        Push(c, 0x175567A8u);  // 001D0279 push 0x175567A8
        c.ecx = c.edi;  // 001D027E mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D0285);  // 001D0280 call 0x0011EA10
    }
    Push(c, c.esi);  // 001D0285 push esi
    W32(c.eax, 0xA1CB941Du);  // 001D0286 mov dword ptr [eax], 0xA1CB941D
    CallAt(c, 0x0011DB20, 0x001D0291);  // 001D028C call 0x0011DB20
    c.edi = c.eax;  // 001D0291 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D0293 add esp, 0x04
    if (c.edi == 0) {  // 001D0298 jnz 0x001D029F
        c.edi = 0x922E94u;  // 001D029A mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001D029F push 0xCCEE5C1
    c.ecx = c.edi;  // 001D02A4 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D02AB);  // 001D02A6 call 0x0011DB70
    if (c.eax == 0) {  // 001D02AD jnz 0x001D02C1
        c.eax = R32(0x922EB4u);  // 001D02AF mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D02B4 push eax
        Push(c, 0xCCEE5C1u);  // 001D02B5 push 0xCCEE5C1
        c.ecx = c.edi;  // 001D02BA mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D02C1);  // 001D02BC call 0x0011EA10
    }
    Push(c, 0x3F000000u);  // 001D02C1 push 0x3F000000
    Push(c, c.esi);  // 001D02C6 push esi
    W32(c.eax, 0x385D90u);  // 001D02C7 mov dword ptr [eax], 0x385D90
    CallAt(c, R32(0x9226B4u), 0x001D02D3);  // 001D02CD call [0x009226B4]
    Push(c, 0x70B89A4u);  // 001D02D3 push 0x70B89A4
    Push(c, c.esi);  // 001D02D8 push esi
    CallAt(c, R32(0x922DC4u), 0x001D02DF);  // 001D02D9 call [0x00922DC4]
    c.ecx = R32(0x8CF2B8u);  // 001D02DF mov ecx, [0x008CF2B8]
    LoadSS(c, 0, R32(0x83EB24u));  // 001D02E5 movss xmm0, dword ptr [0x0083EB24]
    c.esp = c.esp + 0x10u;  // 001D02ED add esp, 0x10
    Push(c, c.ecx);  // 001D02F0 push ecx
    Push(c, c.ecx);  // 001D02F1 push ecx
    c.eax = c.esp;  // 001D02F2 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001D02F4 mov [esp+0x34], esp
    Push(c, c.ecx);  // 001D02F8 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001D02F9 movss [eax], xmm0
    c.eax = c.esp;  // 001D02FD mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001D02FF mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 001D0303 mov [eax], esi
    CallAt(c, 0x001C99F0, 0x001D030A);  // 001D0305 call 0x001C99F0
    Push(c, c.esi);  // 001D030A push esi
    CallAt(c, 0x0011DB20, 0x001D0310);  // 001D030B call 0x0011DB20
    c.edi = c.eax;  // 001D0310 mov edi, eax
    c.esp = c.esp + 0x10u;  // 001D0312 add esp, 0x10
    if (c.edi == 0) {  // 001D0317 jnz 0x001D031E
        c.edi = 0x922E94u;  // 001D0319 mov edi, 0x922E94
    }
    Push(c, 0x602384D4u);  // 001D031E push 0x602384D4
    c.ecx = c.edi;  // 001D0323 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D032A);  // 001D0325 call 0x0011DB70
    if (c.eax == 0) {  // 001D032C jnz 0x001D0349
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 001D032E mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x2Cu, uint8_t((c.edx & 0xFF)));  // 001D0334 mov byte ptr [esp+0x2C], dl
        c.eax = R32(c.esp + 0x2Cu);  // 001D0338 mov eax, [esp+0x2C]
        Push(c, c.eax);  // 001D033C push eax
        Push(c, 0x602384D4u);  // 001D033D push 0x602384D4
        c.ecx = c.edi;  // 001D0342 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D0349);  // 001D0344 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_001D044E;  // 001D034C jz 0x001D044E
    Push(c, 0x83ADFCu);  // 001D0352 push 0x83ADFC
    c.ecx = c.esp + 0x2Cu;  // 001D0357 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x001D0360);  // 001D035B call 0x0011EB50
    W32(c.esp + 0x2Cu, c.ebp);  // 001D0360 mov [esp+0x2C], ebp
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 001D0364 fld [esp+0x2C]
    { uint32_t ea = (uint32_t)(0x83EB64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001D0368 fadd [0x0083EB64]
    Push(c, 0x0u);  // 001D036E push 0x00
    c.edx = c.esp + 0x2Cu;  // 001D0370 lea edx, [esp+0x2C]
    W32(c.esp + 0x24u, 0x1u);  // 001D0374 mov dword ptr [esp+0x24], 0x01
    FstpF(c, c.esp + 0x30u);  // 001D037C fstp [esp+0x30]
    c.ecx = R32(c.esp + 0x30u);  // 001D0380 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 001D0384 push ecx
    Push(c, c.edx);  // 001D0385 push edx
    Push(c, c.esi);  // 001D0386 push esi
    CallAt(c, R32(0x922740u), 0x001D038D);  // 001D0387 call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001D038D add esp, 0x10
    c.ecx = c.esp + 0x28u;  // 001D0390 lea ecx, [esp+0x28]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 001D0394 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001D03A1);  // 001D039C call 0x0011D640
    Push(c, 0x64u);  // 001D03A1 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001D03A9);  // 001D03A3 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001D03A9 add esp, 0x04
    Push(c, c.ecx);  // 001D03AC push ecx
    ua = c.eax; ub = 0x5Au;
    c.eax = c.esp;  // 001D03B0 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D03B2 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D03B6 mov [eax], esi
    if (int32_t(ua) < int32_t(ub)) {  // 001D03B8 jnl 0x001D03E3
        CallAt(c, 0x00196C70, 0x001D03BF);  // 001D03BA call 0x00196C70
        c.eax = R32(c.eax);  // 001D03BF mov eax, [eax]
        c.edx = R32(0x8CD7DCu);  // 001D03C1 mov edx, [0x008CD7DC]
        Push(c, 0x1u);  // 001D03C7 push 0x01
        c.ecx = c.eax;  // 001D03C9 mov ecx, eax
        Push(c, c.ecx);  // 001D03CB push ecx
        Push(c, 0x3DCCCCCDu);  // 001D03CC push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001D03D1 push 0x3F800000
        W32(c.esp + 0x3Cu, c.eax);  // 001D03D6 mov [esp+0x3C], eax
        c.eax = R32(0x8CD938u);  // 001D03DA mov eax, [0x008CD938]
        Push(c, c.edx);  // 001D03DF push edx
        Push(c, c.eax);  // 001D03E0 push eax
        goto loc_001D040A;  // 001D03E1 jmp 0x001D040A
    }
    CallAt(c, 0x00196C70, 0x001D03E8);  // 001D03E3 call 0x00196C70
    c.ecx = R32(c.eax);  // 001D03E8 mov ecx, [eax]
    c.eax = R32(0x8CD7DCu);  // 001D03EA mov eax, [0x008CD7DC]
    Push(c, 0x1u);  // 001D03EF push 0x01
    c.edx = c.ecx;  // 001D03F1 mov edx, ecx
    Push(c, c.edx);  // 001D03F3 push edx
    Push(c, 0x3DCCCCCDu);  // 001D03F4 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D03F9 push 0x3F800000
    W32(c.esp + 0x3Cu, c.ecx);  // 001D03FE mov [esp+0x3C], ecx
    c.ecx = R32(0x8CD8D8u);  // 001D0402 mov ecx, [0x008CD8D8]
    Push(c, c.eax);  // 001D0408 push eax
    Push(c, c.ecx);  // 001D0409 push ecx
loc_001D040A:
    Push(c, 0x9A7145F5u);  // 001D040A push 0x9A7145F5
    Push(c, c.esi);  // 001D040F push esi
    CallAt(c, R32(0x9225E4u), 0x001D0416);  // 001D0410 call [0x009225E4]
    c.esp = c.esp + 0x24u;  // 001D0416 add esp, 0x24
    Push(c, c.ecx);  // 001D0419 push ecx
    c.ecx = c.esp;  // 001D041A mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D041C mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 001D0420 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D042A);  // 001D0425 call 0x0011D5E0
    Push(c, 0x0u);  // 001D042A push 0x00
    c.eax = 0x9A7145F5u;  // 001D042C mov eax, 0x9A7145F5
    Push(c, c.eax);  // 001D0431 push eax
    Push(c, c.ecx);  // 001D0432 push ecx
    c.eax = c.esp;  // 001D0433 mov eax, esp
    c.edx = c.esp + 0x38u;  // 001D0435 lea edx, [esp+0x38]
    W32(c.esp + 0x3Cu, c.esp);  // 001D0439 mov [esp+0x3C], esp
    Push(c, c.edx);  // 001D043D push edx
    W32(c.eax, c.esi);  // 001D043E mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D0445);  // 001D0440 call 0x001ADA20
    c.ecx = c.esp + 0x3Cu;  // 001D0445 lea ecx, [esp+0x3C]
    goto loc_001D0946;  // 001D0449 jmp 0x001D0946
loc_001D044E:
    Push(c, c.ecx);  // 001D044E push ecx
    c.eax = c.esp;  // 001D044F mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001D0451 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 001D0455 mov [eax], esi
    c.eax = c.esp + 0x30u;  // 001D0457 lea eax, [esp+0x30]
    Push(c, c.eax);  // 001D045B push eax
    CallAt(c, 0x001A1510, 0x001D0461);  // 001D045C call 0x001A1510
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001D0461 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001D0463 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001D0752;  // 001D0468 jz 0x001D0752
    Push(c, c.ecx);  // 001D046E push ecx
    c.eax = c.esp;  // 001D046F mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001D0471 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 001D0475 mov [eax], esi
    CallAt(c, 0x00190070, 0x001D047C);  // 001D0477 call 0x00190070
    c.ecx = R32(c.eax);  // 001D047C mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001D047E add esp, 0x04
    if (c.ecx != 0xC028584Cu) goto loc_001D0510;  // 001D0487 jnz 0x001D0510
    if ((c.ebx & 0xFF) != 0) goto loc_001D0510;  // 001D048F jnz 0x001D0510
    Push(c, c.ecx);  // 001D0491 push ecx
    c.eax = c.esp;  // 001D0492 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001D0494 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 001D0498 mov [eax], esi
    CallAt(c, 0x00196C70, 0x001D049F);  // 001D049A call 0x00196C70
    c.ecx = R32(c.eax);  // 001D049F mov ecx, [eax]
    c.eax = R32(0x8CD7DCu);  // 001D04A1 mov eax, [0x008CD7DC]
    c.edx = c.ecx;  // 001D04A6 mov edx, ecx
    Push(c, c.edx);  // 001D04A8 push edx
    Push(c, 0x3DCCCCCDu);  // 001D04A9 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D04AE push 0x3F800000
    Push(c, c.eax);  // 001D04B3 push eax
    W32(c.esp + 0x40u, c.ecx);  // 001D04B4 mov [esp+0x40], ecx
    c.ecx = R32(0x8CD908u);  // 001D04B8 mov ecx, [0x008CD908]
    Push(c, c.ecx);  // 001D04BE push ecx
    c.edx = c.esp + 0x28u;  // 001D04BF lea edx, [esp+0x28]
    Push(c, c.edx);  // 001D04C3 push edx
    c.eax = c.esp + 0x44u;  // 001D04C4 lea eax, [esp+0x44]
    Push(c, c.eax);  // 001D04C8 push eax
    W32(c.esp + 0x30u, 0x9B0142C5u);  // 001D04C9 mov dword ptr [esp+0x30], 0x9B0142C5
    CallAt(c, 0x0011A460, 0x001D04D6);  // 001D04D1 call 0x0011A460
    c.esp = c.esp + 0x1Cu;  // 001D04D6 add esp, 0x1C
    c.ecx = c.esp;  // 001D04D9 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D04DB mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 001D04DF push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D04E9);  // 001D04E4 call 0x0011D5E0
    Push(c, 0x0u);  // 001D04E9 push 0x00
    c.eax = 0x9B0142C5u;  // 001D04EB mov eax, 0x9B0142C5
    Push(c, c.eax);  // 001D04F0 push eax
    Push(c, c.ecx);  // 001D04F1 push ecx
    c.eax = c.esp;  // 001D04F2 mov eax, esp
    c.ecx = c.esp + 0x38u;  // 001D04F4 lea ecx, [esp+0x38]
    W32(c.esp + 0x3Cu, c.esp);  // 001D04F8 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 001D04FC push ecx
    W32(c.eax, c.esi);  // 001D04FD mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D0504);  // 001D04FF call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001D0504 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 001D0507 lea ecx, [esp+0x28]
    CallAt(c, 0x0011D640, 0x001D0510);  // 001D050B call 0x0011D640
loc_001D0510:
    Push(c, c.ecx);  // 001D0510 push ecx
    c.eax = c.esp;  // 001D0511 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D0513 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D0517 mov [eax], esi
    CallAt(c, 0x00190070, 0x001D051E);  // 001D0519 call 0x00190070
    W32(c.eax, 0x6279A34u);  // 001D051E mov dword ptr [eax], 0x6279A34
    c.eax = c.esp;  // 001D0524 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D0526 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D052A mov [eax], esi
    CallAt(c, 0x00196C70, 0x001D0531);  // 001D052C call 0x00196C70
    c.edx = R32(c.eax);  // 001D0531 mov edx, [eax]
    c.ecx = R32(0x8CD7DCu);  // 001D0533 mov ecx, [0x008CD7DC]
    Push(c, 0x0u);  // 001D0539 push 0x00
    c.eax = c.edx;  // 001D053B mov eax, edx
    Push(c, c.eax);  // 001D053D push eax
    Push(c, 0x3DCCCCCDu);  // 001D053E push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D0543 push 0x3F800000
    Push(c, c.ecx);  // 001D0548 push ecx
    W32(c.esp + 0x40u, c.edx);  // 001D0549 mov [esp+0x40], edx
    c.edx = R32(0x8CE220u);  // 001D054D mov edx, [0x008CE220]
    Push(c, c.edx);  // 001D0553 push edx
    Push(c, 0x9A7145F5u);  // 001D0554 push 0x9A7145F5
    Push(c, c.esi);  // 001D0559 push esi
    CallAt(c, R32(0x9225E4u), 0x001D0560);  // 001D055A call [0x009225E4]
    Push(c, 0x40800000u);  // 001D0560 push 0x40800000
    CallAt(c, R32(0x922230u), 0x001D056B);  // 001D0565 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001D056B fadd [0x0083EBA8]
    FstpF(c, c.esp + 0x50u);  // 001D0571 fstp [esp+0x50]
    c.eax = R32(c.esp + 0x50u);  // 001D0575 mov eax, [esp+0x50]
    Push(c, c.eax);  // 001D0579 push eax
    CallAt(c, 0x0011E4F0, 0x001D057F);  // 001D057A call 0x0011E4F0
    Push(c, 0x64u);  // 001D057F push 0x64
    CallAt(c, R32(0x92222Cu), 0x001D0587);  // 001D0581 call [0x0092222C]
    c.ecx = 0u;  // 001D0587 xor ecx, ecx
    c.esp = c.esp + 0x30u;  // 001D0589 add esp, 0x30
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x32u)) ? 1u : 0u);  // 001D058F setl cl
    c.eax = c.ecx;  // 001D0592 mov eax, ecx
    Push(c, c.ecx);  // 001D0594 push ecx
    ua = c.eax;
    c.eax = c.esp;  // 001D0597 mov eax, esp
    W32(c.eax, c.esi);  // 001D0599 mov [eax], esi
    if (ua != 0) {  // 001D059B jz 0x001D06E3
        W32(c.esp + 0x30u, c.esp);  // 001D05A1 mov [esp+0x30], esp
        CallAt(c, 0x00196C70, 0x001D05AA);  // 001D05A5 call 0x00196C70
        c.edx = R32(c.eax);  // 001D05AA mov edx, [eax]
        c.ecx = R32(0x8CD7DCu);  // 001D05AC mov ecx, [0x008CD7DC]
        Push(c, 0x1u);  // 001D05B2 push 0x01
        c.eax = c.edx;  // 001D05B4 mov eax, edx
        Push(c, c.eax);  // 001D05B6 push eax
        Push(c, 0x3DCCCCCDu);  // 001D05B7 push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001D05BC push 0x3F800000
        Push(c, c.ecx);  // 001D05C1 push ecx
        W32(c.esp + 0x44u, c.edx);  // 001D05C2 mov [esp+0x44], edx
        c.edx = R32(0x8CE1F0u);  // 001D05C6 mov edx, [0x008CE1F0]
        Push(c, c.edx);  // 001D05CC push edx
        Push(c, 0x9A7145F5u);  // 001D05CD push 0x9A7145F5
        Push(c, c.esi);  // 001D05D2 push esi
        CallAt(c, R32(0x9225E4u), 0x001D05D9);  // 001D05D3 call [0x009225E4]
        c.esp = c.esp + 0x20u;  // 001D05D9 add esp, 0x20
        c.ecx = c.esp;  // 001D05DC mov ecx, esp
        W32(c.esp + 0x30u, c.esp);  // 001D05DE mov [esp+0x30], esp
        Push(c, 0x922E90u);  // 001D05E2 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x001D05EC);  // 001D05E7 call 0x0011D5E0
        Push(c, 0x0u);  // 001D05EC push 0x00
        c.eax = 0x9A7145F5u;  // 001D05EE mov eax, 0x9A7145F5
        Push(c, c.eax);  // 001D05F3 push eax
        Push(c, c.ecx);  // 001D05F4 push ecx
        c.eax = c.esp;  // 001D05F5 mov eax, esp
        W32(c.eax, c.esi);  // 001D05F7 mov [eax], esi
        c.eax = c.esp + 0x3Cu;  // 001D05F9 lea eax, [esp+0x3C]
        W32(c.esp + 0x20u, c.esp);  // 001D05FD mov [esp+0x20], esp
        Push(c, c.eax);  // 001D0601 push eax
        CallAt(c, 0x001ADA20, 0x001D0607);  // 001D0602 call 0x001ADA20
        c.esp = c.esp + 0x14u;  // 001D0607 add esp, 0x14
        c.ecx = c.esp + 0x2Cu;  // 001D060A lea ecx, [esp+0x2C]
        CallAt(c, 0x0011D640, 0x001D0613);  // 001D060E call 0x0011D640
        Push(c, c.ecx);  // 001D0613 push ecx
        c.eax = c.esp;  // 001D0614 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 001D0616 mov [esp+0x30], esp
        W32(c.eax, c.esi);  // 001D061A mov [eax], esi
        CallAt(c, 0x00196C70, 0x001D0621);  // 001D061C call 0x00196C70
        c.ecx = R32(c.eax);  // 001D0621 mov ecx, [eax]
        c.eax = R32(0x8CD7DCu);  // 001D0623 mov eax, [0x008CD7DC]
        Push(c, 0x1u);  // 001D0628 push 0x01
        c.edx = c.ecx;  // 001D062A mov edx, ecx
        Push(c, c.edx);  // 001D062C push edx
        Push(c, 0x3DCCCCCDu);  // 001D062D push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001D0632 push 0x3F800000
        Push(c, c.eax);  // 001D0637 push eax
        W32(c.esp + 0x44u, c.ecx);  // 001D0638 mov [esp+0x44], ecx
        c.ecx = R32(0x8CE1A8u);  // 001D063C mov ecx, [0x008CE1A8]
        Push(c, c.ecx);  // 001D0642 push ecx
        Push(c, 0x9A7145F5u);  // 001D0643 push 0x9A7145F5
        Push(c, c.esi);  // 001D0648 push esi
        CallAt(c, R32(0x9225E4u), 0x001D064F);  // 001D0649 call [0x009225E4]
        Push(c, 0x3F800000u);  // 001D064F push 0x3F800000
        CallAt(c, R32(0x922230u), 0x001D065A);  // 001D0654 call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001D065A fadd [0x0083EBA8]
        FstpF(c, c.esp + 0x50u);  // 001D0660 fstp [esp+0x50]
        c.edx = R32(c.esp + 0x50u);  // 001D0664 mov edx, [esp+0x50]
        Push(c, c.edx);  // 001D0668 push edx
        CallAt(c, 0x0011E4F0, 0x001D066E);  // 001D0669 call 0x0011E4F0
        c.esp = c.esp + 0x28u;  // 001D066E add esp, 0x28
        c.eax = c.esp;  // 001D0671 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 001D0673 mov [esp+0x2C], esp
        W32(c.eax, c.esi);  // 001D0677 mov [eax], esi
        CallAt(c, 0x00196C70, 0x001D067E);  // 001D0679 call 0x00196C70
        c.eax = R32(c.eax);  // 001D067E mov eax, [eax]
        c.edx = R32(0x8CD7DCu);  // 001D0680 mov edx, [0x008CD7DC]
        Push(c, 0x1u);  // 001D0686 push 0x01
        c.ecx = c.eax;  // 001D0688 mov ecx, eax
        Push(c, c.ecx);  // 001D068A push ecx
        Push(c, 0x3DCCCCCDu);  // 001D068B push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001D0690 push 0x3F800000
        Push(c, c.edx);  // 001D0695 push edx
        W32(c.esp + 0x40u, c.eax);  // 001D0696 mov [esp+0x40], eax
        c.eax = R32(0x8CE160u);  // 001D069A mov eax, [0x008CE160]
        Push(c, c.eax);  // 001D069F push eax
        Push(c, 0x9A7145F5u);  // 001D06A0 push 0x9A7145F5
        Push(c, c.esi);  // 001D06A5 push esi
        CallAt(c, R32(0x9225E4u), 0x001D06AC);  // 001D06A6 call [0x009225E4]
        c.esp = c.esp + 0x20u;  // 001D06AC add esp, 0x20
        c.ecx = c.esp;  // 001D06AF mov ecx, esp
        W32(c.esp + 0x2Cu, c.esp);  // 001D06B1 mov [esp+0x2C], esp
        Push(c, 0x922E90u);  // 001D06B5 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x001D06BF);  // 001D06BA call 0x0011D5E0
        Push(c, 0x0u);  // 001D06BF push 0x00
        c.eax = 0x9A7145F5u;  // 001D06C1 mov eax, 0x9A7145F5
        Push(c, c.eax);  // 001D06C6 push eax
        Push(c, c.ecx);  // 001D06C7 push ecx
        c.eax = c.esp;  // 001D06C8 mov eax, esp
        c.ecx = c.esp + 0x38u;  // 001D06CA lea ecx, [esp+0x38]
        W32(c.esp + 0x3Cu, c.esp);  // 001D06CE mov [esp+0x3C], esp
        Push(c, c.ecx);  // 001D06D2 push ecx
        W32(c.eax, c.esi);  // 001D06D3 mov [eax], esi
        CallAt(c, 0x001ADA20, 0x001D06DA);  // 001D06D5 call 0x001ADA20
        c.ecx = c.esp + 0x3Cu;  // 001D06DA lea ecx, [esp+0x3C]
        goto loc_001D0946;  // 001D06DE jmp 0x001D0946
    }
    W32(c.esp + 0x2Cu, c.esp);  // 001D06E3 mov [esp+0x2C], esp
    CallAt(c, 0x00196C70, 0x001D06EC);  // 001D06E7 call 0x00196C70
    c.edx = R32(c.eax);  // 001D06EC mov edx, [eax]
    c.ecx = R32(0x8CD7DCu);  // 001D06EE mov ecx, [0x008CD7DC]
    Push(c, 0x1u);  // 001D06F4 push 0x01
    c.eax = c.edx;  // 001D06F6 mov eax, edx
    Push(c, c.eax);  // 001D06F8 push eax
    Push(c, 0x3DCCCCCDu);  // 001D06F9 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D06FE push 0x3F800000
    Push(c, c.ecx);  // 001D0703 push ecx
    W32(c.esp + 0x40u, c.edx);  // 001D0704 mov [esp+0x40], edx
    c.edx = R32(0x8CE238u);  // 001D0708 mov edx, [0x008CE238]
    Push(c, c.edx);  // 001D070E push edx
    Push(c, 0x9A7145F5u);  // 001D070F push 0x9A7145F5
    Push(c, c.esi);  // 001D0714 push esi
    CallAt(c, R32(0x9225E4u), 0x001D071B);  // 001D0715 call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 001D071B add esp, 0x20
    c.ecx = c.esp;  // 001D071E mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D0720 mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 001D0724 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D072E);  // 001D0729 call 0x0011D5E0
    Push(c, 0x0u);  // 001D072E push 0x00
    c.eax = 0x9A7145F5u;  // 001D0730 mov eax, 0x9A7145F5
    Push(c, c.eax);  // 001D0735 push eax
    Push(c, c.ecx);  // 001D0736 push ecx
    c.eax = c.esp;  // 001D0737 mov eax, esp
    W32(c.eax, c.esi);  // 001D0739 mov [eax], esi
    c.eax = c.esp + 0x38u;  // 001D073B lea eax, [esp+0x38]
    W32(c.esp + 0x3Cu, c.esp);  // 001D073F mov [esp+0x3C], esp
    Push(c, c.eax);  // 001D0743 push eax
    CallAt(c, 0x001ADA20, 0x001D0749);  // 001D0744 call 0x001ADA20
    c.ecx = c.esp + 0x3Cu;  // 001D0749 lea ecx, [esp+0x3C]
    goto loc_001D0946;  // 001D074D jmp 0x001D0946
loc_001D0752:
    Push(c, 0x83ADFCu);  // 001D0752 push 0x83ADFC
    c.ecx = c.esp + 0x30u;  // 001D0757 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x001D0760);  // 001D075B call 0x0011EB50
    W32(c.esp + 0x10u, c.ebp);  // 001D0760 mov [esp+0x10], ebp
    x87_push(c, double(F(c.esp + 0x10u)));  // 001D0764 fld [esp+0x10]
    { uint32_t ea = (uint32_t)(0x83EB64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001D0768 fadd [0x0083EB64]
    Push(c, 0x0u);  // 001D076E push 0x00
    c.edx = c.esp + 0x30u;  // 001D0770 lea edx, [esp+0x30]
    W32(c.esp + 0x24u, 0x2u);  // 001D0774 mov dword ptr [esp+0x24], 0x02
    FstpF(c, c.esp + 0x14u);  // 001D077C fstp [esp+0x14]
    c.ecx = R32(c.esp + 0x14u);  // 001D0780 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 001D0784 push ecx
    Push(c, c.edx);  // 001D0785 push edx
    Push(c, c.esi);  // 001D0786 push esi
    CallAt(c, R32(0x922740u), 0x001D078D);  // 001D0787 call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001D078D add esp, 0x10
    c.ecx = c.esp + 0x2Cu;  // 001D0790 lea ecx, [esp+0x2C]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 001D0794 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001D07A1);  // 001D079C call 0x0011D640
    Push(c, c.ecx);  // 001D07A1 push ecx
    c.eax = c.esp;  // 001D07A2 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001D07A4 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 001D07A8 mov [eax], esi
    CallAt(c, 0x00190070, 0x001D07AF);  // 001D07AA call 0x00190070
    c.ecx = R32(c.eax);  // 001D07AF mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001D07B1 add esp, 0x04
    if (c.ecx == 0xC028584Cu) {  // 001D07BA jnz 0x001D07C4
        if ((c.ebx & 0xFF) == 0) goto loc_001D0851;  // 001D07BE jz 0x001D0851
    }
    Push(c, c.ecx);  // 001D07C4 push ecx
    c.eax = c.esp;  // 001D07C5 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001D07C7 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 001D07CB mov [eax], esi
    CallAt(c, 0x00196C70, 0x001D07D2);  // 001D07CD call 0x00196C70
    c.eax = R32(c.eax);  // 001D07D2 mov eax, [eax]
    c.edx = R32(0x8CD7DCu);  // 001D07D4 mov edx, [0x008CD7DC]
    Push(c, 0x1u);  // 001D07DA push 0x01
    c.ecx = c.eax;  // 001D07DC mov ecx, eax
    Push(c, c.ecx);  // 001D07DE push ecx
    Push(c, 0x3DCCCCCDu);  // 001D07DF push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D07E4 push 0x3F800000
    Push(c, c.edx);  // 001D07E9 push edx
    W32(c.esp + 0x44u, c.eax);  // 001D07EA mov [esp+0x44], eax
    c.eax = R32(0x8CD8F0u);  // 001D07EE mov eax, [0x008CD8F0]
    Push(c, c.eax);  // 001D07F3 push eax
    Push(c, 0x9A7145F5u);  // 001D07F4 push 0x9A7145F5
    Push(c, c.esi);  // 001D07F9 push esi
    CallAt(c, R32(0x9225E4u), 0x001D0800);  // 001D07FA call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 001D0800 add esp, 0x20
    c.ecx = c.esp;  // 001D0803 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 001D0805 mov [esp+0x30], esp
    Push(c, 0x922E90u);  // 001D0809 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D0813);  // 001D080E call 0x0011D5E0
    Push(c, 0x0u);  // 001D0813 push 0x00
    c.eax = 0x9A7145F5u;  // 001D0815 mov eax, 0x9A7145F5
    Push(c, c.eax);  // 001D081A push eax
    Push(c, c.ecx);  // 001D081B push ecx
    c.eax = c.esp;  // 001D081C mov eax, esp
    c.ecx = c.esp + 0x3Cu;  // 001D081E lea ecx, [esp+0x3C]
    W32(c.esp + 0x20u, c.esp);  // 001D0822 mov [esp+0x20], esp
    Push(c, c.ecx);  // 001D0826 push ecx
    W32(c.eax, c.esi);  // 001D0827 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D082E);  // 001D0829 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001D082E add esp, 0x14
    c.ecx = c.esp + 0x2Cu;  // 001D0831 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011D640, 0x001D083A);  // 001D0835 call 0x0011D640
    Push(c, c.ecx);  // 001D083A push ecx
    c.eax = c.esp;  // 001D083B mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001D083D mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 001D0841 mov [eax], esi
    CallAt(c, 0x00190070, 0x001D0848);  // 001D0843 call 0x00190070
    c.esp = c.esp + 0x4u;  // 001D0848 add esp, 0x04
    W32(c.eax, 0xC028584Cu);  // 001D084B mov dword ptr [eax], 0xC028584C
loc_001D0851:
    Push(c, 0x64u);  // 001D0851 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001D0859);  // 001D0853 call [0x0092222C]
    c.ecx = 0u;  // 001D0859 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 001D085B add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x3Cu)) ? 1u : 0u);  // 001D0861 setl cl
    if (c.ecx != 0) {  // 001D0866 jz 0x001D08AA
        Push(c, c.ecx);  // 001D0868 push ecx
        c.eax = c.esp;  // 001D0869 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 001D086B mov [esp+0x2C], esp
        W32(c.eax, c.esi);  // 001D086F mov [eax], esi
        CallAt(c, 0x00196C70, 0x001D0876);  // 001D0871 call 0x00196C70
        c.edx = R32(c.eax);  // 001D0876 mov edx, [eax]
        c.ecx = R32(0x8CD7DCu);  // 001D0878 mov ecx, [0x008CD7DC]
        Push(c, 0x1u);  // 001D087E push 0x01
        c.eax = c.edx;  // 001D0880 mov eax, edx
        Push(c, c.eax);  // 001D0882 push eax
        Push(c, 0x3DCCCCCDu);  // 001D0883 push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001D0888 push 0x3F800000
        Push(c, c.ecx);  // 001D088D push ecx
        W32(c.esp + 0x40u, c.edx);  // 001D088E mov [esp+0x40], edx
        c.edx = R32(0x8CD938u);  // 001D0892 mov edx, [0x008CD938]
        Push(c, c.edx);  // 001D0898 push edx
        Push(c, 0x9A7145F5u);  // 001D0899 push 0x9A7145F5
        Push(c, c.esi);  // 001D089E push esi
        CallAt(c, R32(0x9225E4u), 0x001D08A5);  // 001D089F call [0x009225E4]
        c.esp = c.esp + 0x24u;  // 001D08A5 add esp, 0x24
        goto loc_001D0916;  // 001D08A8 jmp 0x001D0916
    }
    c.ecx = 0u;  // 001D08AA xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x5Au)) ? 1u : 0u);  // 001D08AF setl cl
    c.eax = c.ecx;  // 001D08B2 mov eax, ecx
    Push(c, c.ecx);  // 001D08B4 push ecx
    ua = c.eax;
    c.eax = c.esp;  // 001D08B7 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001D08B9 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 001D08BD mov [eax], esi
    if (ua != 0) {  // 001D08BF jz 0x001D08D4
        CallAt(c, 0x00196C70, 0x001D08C6);  // 001D08C1 call 0x00196C70
        c.edx = R32(c.eax);  // 001D08C6 mov edx, [eax]
        W32(c.esp + 0x30u, c.edx);  // 001D08C8 mov [esp+0x30], edx
        c.edx = R32(0x8CD8D8u);  // 001D08CC mov edx, [0x008CD8D8]
        goto loc_001D08E5;  // 001D08D2 jmp 0x001D08E5
    }
    CallAt(c, 0x00196C70, 0x001D08D9);  // 001D08D4 call 0x00196C70
    c.edx = R32(c.eax);  // 001D08D9 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 001D08DB mov [esp+0x30], edx
    c.edx = R32(0x8CD920u);  // 001D08DF mov edx, [0x008CD920]
loc_001D08E5:
    c.eax = R32(c.esp + 0x30u);  // 001D08E5 mov eax, [esp+0x30]
    c.ecx = R32(0x8CD7DCu);  // 001D08E9 mov ecx, [0x008CD7DC]
    Push(c, c.eax);  // 001D08EF push eax
    Push(c, 0x3DCCCCCDu);  // 001D08F0 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D08F5 push 0x3F800000
    Push(c, c.ecx);  // 001D08FA push ecx
    Push(c, c.edx);  // 001D08FB push edx
    c.eax = c.esp + 0x28u;  // 001D08FC lea eax, [esp+0x28]
    c.ecx = c.esp + 0x40u;  // 001D0900 lea ecx, [esp+0x40]
    Push(c, c.eax);  // 001D0904 push eax
    Push(c, c.ecx);  // 001D0905 push ecx
    W32(c.esp + 0x30u, 0x9A7145F5u);  // 001D0906 mov dword ptr [esp+0x30], 0x9A7145F5
    CallAt(c, 0x0011A460, 0x001D0913);  // 001D090E call 0x0011A460
    c.esp = c.esp + 0x20u;  // 001D0913 add esp, 0x20
loc_001D0916:
    Push(c, c.ecx);  // 001D0916 push ecx
    c.ecx = c.esp;  // 001D0917 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D0919 mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 001D091D push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D0927);  // 001D0922 call 0x0011D5E0
    Push(c, 0x0u);  // 001D0927 push 0x00
    c.eax = 0x9A7145F5u;  // 001D0929 mov eax, 0x9A7145F5
    Push(c, c.eax);  // 001D092E push eax
    Push(c, c.ecx);  // 001D092F push ecx
    c.eax = c.esp;  // 001D0930 mov eax, esp
    c.edx = c.esp + 0x24u;  // 001D0932 lea edx, [esp+0x24]
    W32(c.esp + 0x38u, c.esp);  // 001D0936 mov [esp+0x38], esp
    Push(c, c.edx);  // 001D093A push edx
    W32(c.eax, c.esi);  // 001D093B mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D0942);  // 001D093D call 0x001ADA20
    c.ecx = c.esp + 0x28u;  // 001D0942 lea ecx, [esp+0x28]
loc_001D0946:
    c.esp = c.esp + 0x14u;  // 001D0946 add esp, 0x14
    CallAt(c, 0x0011D640, 0x001D094E);  // 001D0949 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 001D094E mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 001D0952 pop edi
    c.esi = Pop(c);  // 001D0953 pop esi
    c.ebp = Pop(c);  // 001D0954 pop ebp
    W32(c.fs_base, c.ecx);  // 001D0955 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001D095C pop ebx
    c.esp = c.esp + 0x14u;  // 001D095D add esp, 0x14
    return Ret(c);  // 001D0960 ret
}

// BroScr_HeadLookThink (0019E5C0): (an actor) script thread: his head kept on its target (a sentient's eyes, an entity or a place) until its end time: the yaw and pitch to it eased by the speed, and the look anims' weights set from them
void BroScr_HeadLookThink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0019E5C0 push 0xFFFFFFFF
    Push(c, 0x36FF86u);  // 0019E5C2 push 0x36FF86
    c.eax = R32(c.fs_base);  // 0019E5C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0019E5CD push eax
    W32(c.fs_base, c.esp);  // 0019E5CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xF4u;  // 0019E5D5 sub esp, 0xF4
    Push(c, c.ebx);  // 0019E5DB push ebx
    Push(c, c.ebp);  // 0019E5DC push ebp
    Push(c, c.esi);  // 0019E5DD push esi
    Push(c, c.edi);  // 0019E5DE push edi
    c.edi = R32(c.esp + 0x114u);  // 0019E5DF mov edi, [esp+0x114]
    Push(c, 0x6730AE8u);  // 0019E5E6 push 0x6730AE8
    Push(c, c.edi);  // 0019E5EB push edi
    CallAt(c, R32(0x922188u), 0x0019E5F2);  // 0019E5EC call [0x00922188]
    Push(c, 0xE099BB44u);  // 0019E5F2 push 0xE099BB44
    Push(c, c.edi);  // 0019E5F7 push edi
    CallAt(c, R32(0x922188u), 0x0019E5FE);  // 0019E5F8 call [0x00922188]
    Push(c, 0x247AFC7Fu);  // 0019E5FE push 0x247AFC7F
    Push(c, c.edi);  // 0019E603 push edi
    CallAt(c, R32(0x922188u), 0x0019E60A);  // 0019E604 call [0x00922188]
    LoadSS(c, 0, R32(0x922EB8u));  // 0019E60A movss xmm0, dword ptr [0x00922EB8]
    c.ebp = 0u;  // 0019E612 xor ebp, ebp
    Push(c, c.edi);  // 0019E614 push edi
    W32(c.esp + 0x3Cu, c.ebp);  // 0019E615 mov [esp+0x3C], ebp
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0019E619 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0019E61F movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0019E625 movss [esp+0x38], xmm0
    CallAt(c, 0x0011DB20, 0x0019E630);  // 0019E62B call 0x0011DB20
    c.esi = c.eax;  // 0019E630 mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 0019E632 add esp, 0x1C
    if (c.esi == 0) {  // 0019E637 jnz 0x0019E63E
        c.esi = 0x922E94u;  // 0019E639 mov esi, 0x922E94
    }
    Push(c, 0x42F377F3u);  // 0019E63E push 0x42F377F3
    c.ecx = c.esi;  // 0019E643 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0019E64A);  // 0019E645 call 0x0011DB70
    if (c.eax == 0) {  // 0019E64C jnz 0x0019E660
        c.eax = R32(0x922EB4u);  // 0019E64E mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0019E653 push eax
        Push(c, 0x42F377F3u);  // 0019E654 push 0x42F377F3
        c.ecx = c.esi;  // 0019E659 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019E660);  // 0019E65B call 0x0011EA10
    }
    ua = R32(c.eax); ub = 0x9B751A35u;
    Push(c, c.edi);  // 0019E666 push edi
    if (ua == ub) {  // 0019E667 jnz 0x0019E6F9
        CallAt(c, 0x0011DB20, 0x0019E672);  // 0019E66D call 0x0011DB20
        c.esi = c.eax;  // 0019E672 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0019E674 add esp, 0x04
        if (c.esi == 0) {  // 0019E679 jnz 0x0019E680
            c.esi = 0x922E94u;  // 0019E67B mov esi, 0x922E94
        }
        Push(c, 0xEEADF3F2u);  // 0019E680 push 0xEEADF3F2
        c.ecx = c.esi;  // 0019E685 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0019E68C);  // 0019E687 call 0x0011DB70
        if (c.eax == 0) {  // 0019E68E jnz 0x0019E69D
            Push(c, c.eax);  // 0019E690 push eax
            Push(c, 0xEEADF3F2u);  // 0019E691 push 0xEEADF3F2
            c.ecx = c.esi;  // 0019E696 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0019E69D);  // 0019E698 call 0x0011EA10
        }
        c.esi = R32(c.eax);  // 0019E69D mov esi, [eax]
        Push(c, c.esi);  // 0019E69F push esi
        W32(c.esp + 0x24u, c.esi);  // 0019E6A0 mov [esp+0x24], esi
        CallAt(c, R32(0x922220u), 0x0019E6AA);  // 0019E6A4 call [0x00922220]
        c.esp = c.esp + 0x4u;  // 0019E6AA add esp, 0x04
        if (c.eax == 0) goto loc_0019F06B;  // 0019E6AF jz 0x0019F06B
        LoadSS(c, 0, R32(0x922EB8u));  // 0019E6B5 movss xmm0, dword ptr [0x00922EB8]
        c.eax = c.esp + 0x28u;  // 0019E6BD lea eax, [esp+0x28]
        Push(c, c.eax);  // 0019E6C1 push eax
        Push(c, c.esi);  // 0019E6C2 push esi
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0019E6C3 movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0019E6C9 movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0019E6CF movss [esp+0x38], xmm0
        CallAt(c, R32(0x922528u), 0x0019E6DB);  // 0019E6D5 call [0x00922528]
        c.ecx = R32(c.esp + 0x30u);  // 0019E6DB mov ecx, [esp+0x30]
        c.edx = R32(c.esp + 0x34u);  // 0019E6DF mov edx, [esp+0x34]
        c.eax = R32(c.esp + 0x38u);  // 0019E6E3 mov eax, [esp+0x38]
        c.esp = c.esp + 0x8u;  // 0019E6E7 add esp, 0x08
        W32(c.esp + 0x14u, c.ecx);  // 0019E6EA mov [esp+0x14], ecx
        W32(c.esp + 0x18u, c.edx);  // 0019E6EE mov [esp+0x18], edx
        c.ebp = c.esi;  // 0019E6F2 mov ebp, esi
        goto loc_0019E79C;  // 0019E6F4 jmp 0x0019E79C
    }
    CallAt(c, 0x0011DB20, 0x0019E6FE);  // 0019E6F9 call 0x0011DB20
    c.esi = c.eax;  // 0019E6FE mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019E700 add esp, 0x04
    if (c.esi == 0) {  // 0019E705 jnz 0x0019E70C
        c.esi = 0x922E94u;  // 0019E707 mov esi, 0x922E94
    }
    Push(c, 0x42F377F3u);  // 0019E70C push 0x42F377F3
    c.ecx = c.esi;  // 0019E711 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0019E718);  // 0019E713 call 0x0011DB70
    if (c.eax == 0) {  // 0019E71A jnz 0x0019E72E
        c.eax = R32(0x922EB4u);  // 0019E71C mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0019E721 push eax
        Push(c, 0x42F377F3u);  // 0019E722 push 0x42F377F3
        c.ecx = c.esi;  // 0019E727 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019E72E);  // 0019E729 call 0x0011EA10
    }
    ua = R32(c.eax); ub = 0xCCDBAAF9u;
    Push(c, c.ecx);  // 0019E734 push ecx
    c.eax = c.esp;  // 0019E735 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0019E737 mov [esp+0x38], esp
    W32(c.eax, c.edi);  // 0019E73B mov [eax], edi
    if (ua == ub) {  // 0019E73D jnz 0x0019E784
        CallAt(c, 0x00197200, 0x0019E744);  // 0019E73F call 0x00197200
        c.eax = R32(c.eax);  // 0019E744 mov eax, [eax]
        Push(c, c.eax);  // 0019E746 push eax
        W32(c.esp + 0x28u, c.eax);  // 0019E747 mov [esp+0x28], eax
        CallAt(c, R32(0x922214u), 0x0019E751);  // 0019E74B call [0x00922214]
        c.esp = c.esp + 0x8u;  // 0019E751 add esp, 0x08
        if (c.eax == 0) goto loc_0019F06B;  // 0019E756 jz 0x0019F06B
        c.ecx = c.esp + 0x78u;  // 0019E75C lea ecx, [esp+0x78]
        Push(c, c.ecx);  // 0019E760 push ecx
        c.ecx = c.esp + 0x24u;  // 0019E761 lea ecx, [esp+0x24]
        CallAt(c, 0x00119DA0, 0x0019E76A);  // 0019E765 call 0x00119DA0
        c.edx = R32(c.eax);  // 0019E76A mov edx, [eax]
        c.ebp = R32(c.esp + 0x20u);  // 0019E76C mov ebp, [esp+0x20]
        W32(c.esp + 0x14u, c.edx);  // 0019E770 mov [esp+0x14], edx
        c.ecx = R32(c.eax + 0x4u);  // 0019E774 mov ecx, [eax+0x04]
        W32(c.esp + 0x18u, c.ecx);  // 0019E777 mov [esp+0x18], ecx
        c.edx = R32(c.eax + 0x8u);  // 0019E77B mov edx, [eax+0x08]
        W32(c.esp + 0x1Cu, c.edx);  // 0019E77E mov [esp+0x1C], edx
        goto loc_0019E7A0;  // 0019E782 jmp 0x0019E7A0
    }
    CallAt(c, 0x001964E0, 0x0019E789);  // 0019E784 call 0x001964E0
    c.ecx = R32(c.eax);  // 0019E789 mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 0019E78B mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 0019E78F mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 0019E792 mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 0019E796 mov eax, [eax+0x08]
    c.esp = c.esp + 0x4u;  // 0019E799 add esp, 0x04
loc_0019E79C:
    W32(c.esp + 0x1Cu, c.eax);  // 0019E79C mov [esp+0x1C], eax
loc_0019E7A0:
    Push(c, c.edi);  // 0019E7A0 push edi
    CallAt(c, 0x0011DB20, 0x0019E7A6);  // 0019E7A1 call 0x0011DB20
    c.esi = c.eax;  // 0019E7A6 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019E7A8 add esp, 0x04
    if (c.esi == 0) {  // 0019E7AD jnz 0x0019E7B4
        c.esi = 0x922E94u;  // 0019E7AF mov esi, 0x922E94
    }
    Push(c, 0x5E1A2A0Cu);  // 0019E7B4 push 0x5E1A2A0C
    c.ecx = c.esi;  // 0019E7B9 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0019E7C0);  // 0019E7BB call 0x0011DB70
    if (c.eax == 0) {  // 0019E7C2 jnz 0x0019E7D6
        c.eax = R32(0x922EC0u);  // 0019E7C4 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019E7C9 push eax
        Push(c, 0x5E1A2A0Cu);  // 0019E7CA push 0x5E1A2A0C
        c.ecx = c.esi;  // 0019E7CF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019E7D6);  // 0019E7D1 call 0x0011EA10
    }
    c.xmm[0].f[0] = float(int32_t(R32(c.eax)));  // 0019E7D6 cvtsi2ss xmm0, [eax]
    Push(c, c.ecx);  // 0019E7DA push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 0019E7DB movss [esp], xmm0
    c.ecx = c.esp + 0x18u;  // 0019E7E0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0019E7E4 push ecx
    Push(c, c.edi);  // 0019E7E5 push edi
    CallAt(c, R32(0x9226C4u), 0x0019E7EC);  // 0019E7E6 call [0x009226C4]
    CallAt(c, R32(0x9223C4u), 0x0019E7F2);  // 0019E7EC call [0x009223C4]
    Push(c, c.edi);  // 0019E7F2 push edi
    c.ebx = c.eax;  // 0019E7F3 mov ebx, eax
    CallAt(c, 0x0011DB20, 0x0019E7FA);  // 0019E7F5 call 0x0011DB20
    c.esi = c.eax;  // 0019E7FA mov esi, eax
    c.esp = c.esp + 0x10u;  // 0019E7FC add esp, 0x10
    if (c.esi == 0) {  // 0019E801 jnz 0x0019E808
        c.esi = 0x922E94u;  // 0019E803 mov esi, 0x922E94
    }
    Push(c, 0x7B74EA2Fu);  // 0019E808 push 0x7B74EA2F
    c.ecx = c.esi;  // 0019E80D mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0019E814);  // 0019E80F call 0x0011DB70
    if (c.eax == 0) {  // 0019E816 jnz 0x0019E82A
        c.eax = R32(0x922EC0u);  // 0019E818 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019E81D push eax
        Push(c, 0x7B74EA2Fu);  // 0019E81E push 0x7B74EA2F
        c.ecx = c.esi;  // 0019E823 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019E82A);  // 0019E825 call 0x0011EA10
    }
    W32(c.eax, c.ebx);  // 0019E82A mov [eax], ebx
    CallAt(c, R32(0x9223C4u), 0x0019E832);  // 0019E82C call [0x009223C4]
    LoadSS(c, 0, R32(0x83EB20u));  // 0019E832 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0xF4u, c.eax);  // 0019E83A mov [esp+0xF4], eax
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 0019E841 movss [esp+0xE0], xmm0
    c.ebx = c.ebx;  // 0019E84A lea ebx, [ebx]
loc_0019E850:
    Push(c, c.edi);  // 0019E850 push edi
    CallAt(c, 0x0011DB20, 0x0019E856);  // 0019E851 call 0x0011DB20
    c.ebx = c.eax;  // 0019E856 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 0019E858 add esp, 0x04
    if (c.ebx == 0) {  // 0019E85D jnz 0x0019E864
        c.ebx = 0x922E94u;  // 0019E85F mov ebx, 0x922E94
    }
    Push(c, 0x644536D0u);  // 0019E864 push 0x644536D0
    c.ecx = c.ebx;  // 0019E869 mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x0019E870);  // 0019E86B call 0x0011DB70
    c.esi = c.eax;  // 0019E870 mov esi, eax
    if (c.esi == 0) {  // 0019E874 jnz 0x0019E88A
        c.eax = R32(0x922EC0u);  // 0019E876 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019E87B push eax
        Push(c, 0x644536D0u);  // 0019E87C push 0x644536D0
        c.ecx = c.ebx;  // 0019E881 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x0019E888);  // 0019E883 call 0x0011EA10
        c.esi = c.eax;  // 0019E888 mov esi, eax
    }
    CallAt(c, R32(0x9223C4u), 0x0019E890);  // 0019E88A call [0x009223C4]
    c.esi = R32(c.esi);  // 0019E890 mov esi, [esi]
    c.edx = 0u;  // 0019E892 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.esi)) ? 1u : 0u);  // 0019E896 setl dl
    c.eax = c.edx;  // 0019E899 mov eax, edx
    if (c.eax == 0) goto loc_0019F05A;  // 0019E89D jz 0x0019F05A
    Push(c, c.edi);  // 0019E8A3 push edi
    CallAt(c, 0x0011DB20, 0x0019E8A9);  // 0019E8A4 call 0x0011DB20
    c.esi = c.eax;  // 0019E8A9 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019E8AB add esp, 0x04
    if (c.esi == 0) {  // 0019E8B0 jnz 0x0019E8B7
        c.esi = 0x922E94u;  // 0019E8B2 mov esi, 0x922E94
    }
    Push(c, 0x42F377F3u);  // 0019E8B7 push 0x42F377F3
    c.ecx = c.esi;  // 0019E8BC mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0019E8C3);  // 0019E8BE call 0x0011DB70
    if (c.eax == 0) {  // 0019E8C5 jnz 0x0019E8D9
        c.eax = R32(0x922EB4u);  // 0019E8C7 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0019E8CC push eax
        Push(c, 0x42F377F3u);  // 0019E8CD push 0x42F377F3
        c.ecx = c.esi;  // 0019E8D2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019E8D9);  // 0019E8D4 call 0x0011EA10
    }
    if (R32(c.eax) == 0x9B751A35u) {  // 0019E8DF jnz 0x0019E93B
        Push(c, c.ebp);  // 0019E8E1 push ebp
        CallAt(c, R32(0x922210u), 0x0019E8E8);  // 0019E8E2 call [0x00922210]
        c.esp = c.esp + 0x4u;  // 0019E8E8 add esp, 0x04
        if (c.eax != 0) {  // 0019E8ED jz 0x0019E930
            LoadSS(c, 0, R32(0x922EB8u));  // 0019E8EF movss xmm0, dword ptr [0x00922EB8]
            c.eax = c.esp + 0x28u;  // 0019E8F7 lea eax, [esp+0x28]
            Push(c, c.eax);  // 0019E8FB push eax
            Push(c, c.ebp);  // 0019E8FC push ebp
            W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0019E8FD movss [esp+0x30], xmm0
            W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0019E903 movss [esp+0x34], xmm0
            W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0019E909 movss [esp+0x38], xmm0
            CallAt(c, R32(0x922528u), 0x0019E915);  // 0019E90F call [0x00922528]
            c.ecx = R32(c.esp + 0x30u);  // 0019E915 mov ecx, [esp+0x30]
            c.edx = R32(c.esp + 0x34u);  // 0019E919 mov edx, [esp+0x34]
            c.eax = R32(c.esp + 0x38u);  // 0019E91D mov eax, [esp+0x38]
            c.esp = c.esp + 0x8u;  // 0019E921 add esp, 0x08
            W32(c.esp + 0x14u, c.ecx);  // 0019E924 mov [esp+0x14], ecx
            W32(c.esp + 0x18u, c.edx);  // 0019E928 mov [esp+0x18], edx
            W32(c.esp + 0x1Cu, c.eax);  // 0019E92C mov [esp+0x1C], eax
        }
        Push(c, c.edi);  // 0019E930 push edi
        CallAt(c, 0x0011DB20, 0x0019E936);  // 0019E931 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0019E936 add esp, 0x04
        goto loc_0019E9A5;  // 0019E939 jmp 0x0019E9A5
    }
    Push(c, c.edi);  // 0019E93B push edi
    CallAt(c, 0x0011DB20, 0x0019E941);  // 0019E93C call 0x0011DB20
    c.esi = c.eax;  // 0019E941 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019E943 add esp, 0x04
    if (c.esi == 0) {  // 0019E948 jnz 0x0019E94F
        c.esi = 0x922E94u;  // 0019E94A mov esi, 0x922E94
    }
    Push(c, 0x42F377F3u);  // 0019E94F push 0x42F377F3
    c.ecx = c.esi;  // 0019E954 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0019E95B);  // 0019E956 call 0x0011DB70
    if (c.eax == 0) {  // 0019E95D jnz 0x0019E971
        c.eax = R32(0x922EB4u);  // 0019E95F mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0019E964 push eax
        Push(c, 0x42F377F3u);  // 0019E965 push 0x42F377F3
        c.ecx = c.esi;  // 0019E96A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019E971);  // 0019E96C call 0x0011EA10
    }
    if (R32(c.eax) != 0xCCDBAAF9u) goto loc_0019E9EB;  // 0019E977 jnz 0x0019E9EB
    c.edx = c.esp + 0xF8u;  // 0019E979 lea edx, [esp+0xF8]
    Push(c, c.ebp);  // 0019E980 push ebp
    Push(c, c.edx);  // 0019E981 push edx
    CallAt(c, R32(0x922B20u), 0x0019E988);  // 0019E982 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0019E988 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 0019E98A mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0019E98E mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 0019E991 mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 0019E995 mov eax, [eax+0x08]
    Push(c, c.edi);  // 0019E998 push edi
    W32(c.esp + 0x28u, c.eax);  // 0019E999 mov [esp+0x28], eax
    CallAt(c, 0x0011DB20, 0x0019E9A2);  // 0019E99D call 0x0011DB20
    c.esp = c.esp + 0xCu;  // 0019E9A2 add esp, 0x0C
loc_0019E9A5:
    c.esi = c.eax;  // 0019E9A5 mov esi, eax
    if (c.esi == 0) {  // 0019E9A9 jnz 0x0019E9B0
        c.esi = 0x922E94u;  // 0019E9AB mov esi, 0x922E94
    }
    c.ecx = c.esi;  // 0019E9B0 mov ecx, esi
    Push(c, 0x5E1A2A0Cu);  // 0019E9B2 push 0x5E1A2A0C
    CallAt(c, 0x0011DB70, 0x0019E9BC);  // 0019E9B7 call 0x0011DB70
    if (c.eax == 0) {  // 0019E9BE jnz 0x0019E9D2
        c.eax = R32(0x922EC0u);  // 0019E9C0 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019E9C5 push eax
        c.ecx = c.esi;  // 0019E9C6 mov ecx, esi
        Push(c, 0x5E1A2A0Cu);  // 0019E9C8 push 0x5E1A2A0C
        CallAt(c, 0x0011EA10, 0x0019E9D2);  // 0019E9CD call 0x0011EA10
    }
    c.xmm[0].f[0] = float(int32_t(R32(c.eax)));  // 0019E9D2 cvtsi2ss xmm0, [eax]
    Push(c, c.ecx);  // 0019E9D6 push ecx
    c.ecx = c.esp + 0x18u;  // 0019E9D7 lea ecx, [esp+0x18]
    W32(c.esp, c.xmm[0].u[0]);  // 0019E9DB movss [esp], xmm0
    Push(c, c.ecx);  // 0019E9E0 push ecx
    Push(c, c.edi);  // 0019E9E1 push edi
    CallAt(c, R32(0x9226C4u), 0x0019E9E8);  // 0019E9E2 call [0x009226C4]
    c.esp = c.esp + 0xCu;  // 0019E9E8 add esp, 0x0C
loc_0019E9EB:
    LoadSS(c, 0, R32(0x922EB8u));  // 0019E9EB movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0xA8u;  // 0019E9F3 lea edx, [esp+0xA8]
    Push(c, c.edx);  // 0019E9FA push edx
    Push(c, c.edi);  // 0019E9FB push edi
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 0019E9FC movss [esp+0xB0], xmm0
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 0019EA05 movss [esp+0xB4], xmm0
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 0019EA0E movss [esp+0xB8], xmm0
    CallAt(c, R32(0x922528u), 0x0019EA1D);  // 0019EA17 call [0x00922528]
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0019EA1D movss xmm0, dword ptr [esp+0x1C]
    c.eax = R32(c.esp + 0x120u);  // 0019EA23 mov eax, [esp+0x120]
    c.ecx = R32(0x922EB4u);  // 0019EA2A mov ecx, [0x00922EB4]
    c.esi = R32(c.esp + 0xB0u);  // 0019EA30 mov esi, [esp+0xB0]
    c.ebx = R32(c.esp + 0xB4u);  // 0019EA37 mov ebx, [esp+0xB4]
    c.ebp = R32(c.esp + 0xB8u);  // 0019EA3E mov ebp, [esp+0xB8]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0019EA45 movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0019EA4B movss xmm0, dword ptr [esp+0x20]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0019EA51 movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0019EA57 movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBA8u);  // 0019EA5D subss xmm0, [0x0083EBA8]
    c.esp = c.esp + 0x8u;  // 0019EA65 add esp, 0x08
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x6Cu, c.esi);  // 0019EA6A mov [esp+0x6C], esi
    W32(c.esp + 0x70u, c.ebx);  // 0019EA6E mov [esp+0x70], ebx
    W32(c.esp + 0x74u, c.ebp);  // 0019EA72 mov [esp+0x74], ebp
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0019EA76 movss [esp+0x5C], xmm0
    if (ua == ub) goto loc_0019EAC4;  // 0019EA7C jz 0x0019EAC4
    if (c.eax != 0xA3C65328u) goto loc_0019EAC4;  // 0019EA83 jnz 0x0019EAC4
    c.eax = c.esp + 0x10u;  // 0019EA85 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0019EA89 push eax
    Push(c, 0x8CCAA0u);  // 0019EA8A push 0x8CCAA0
    c.ecx = c.esp + 0x5Cu;  // 0019EA8F lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0019EA93 push ecx
    c.edx = c.esp + 0x78u;  // 0019EA94 lea edx, [esp+0x78]
    Push(c, c.edx);  // 0019EA98 push edx
    Push(c, c.ecx);  // 0019EA99 push ecx
    c.eax = c.esp;  // 0019EA9A mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0019EA9C mov [esp+0x38], esp
    Push(c, 0x184450u);  // 0019EAA0 push 0x184450
    Push(c, 0x0u);  // 0019EAA5 push 0x00
    Push(c, 0x0u);  // 0019EAA7 push 0x00
    Push(c, 0x0u);  // 0019EAA9 push 0x00
    Push(c, 0x0u);  // 0019EAAB push 0x00
    W32(c.esp + 0x38u, 0x2u);  // 0019EAAD mov dword ptr [esp+0x38], 0x02
    W32(c.eax, c.edi);  // 0019EAB5 mov [eax], edi
    CallAt(c, 0x001E52F0, 0x0019EABC);  // 0019EAB7 call 0x001E52F0
    c.esp = c.esp + 0x28u;  // 0019EABC add esp, 0x28
    goto loc_0019EB54;  // 0019EABF jmp 0x0019EB54
loc_0019EAC4:
    Push(c, 0x34u);  // 0019EAC4 push 0x34
    CallAt(c, R32(0x922928u), 0x0019EACC);  // 0019EAC6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0019EACC add esp, 0x04
    if (c.eax != 0) {  // 0019EAD1 jz 0x0019EB2B
        W32(c.eax, 0x825C38u);  // 0019EAD3 mov dword ptr [eax], 0x825C38
        W32(c.eax + 0x4u, 0x184450u);  // 0019EAD9 mov dword ptr [eax+0x04], 0x184450
        W32(c.eax + 0x8u, c.edi);  // 0019EAE0 mov [eax+0x08], edi
        c.ecx = c.eax + 0xCu;  // 0019EAE3 lea ecx, [eax+0x0C]
        W32(c.ecx, c.esi);  // 0019EAE6 mov [ecx], esi
        W32(c.ecx + 0x4u, c.ebx);  // 0019EAE8 mov [ecx+0x04], ebx
        W32(c.ecx + 0x8u, c.ebp);  // 0019EAEB mov [ecx+0x08], ebp
        c.ecx = R32(c.esp + 0x54u);  // 0019EAEE mov ecx, [esp+0x54]
        c.edx = c.eax + 0x18u;  // 0019EAF2 lea edx, [eax+0x18]
        W32(c.edx, c.ecx);  // 0019EAF5 mov [edx], ecx
        c.ecx = R32(c.esp + 0x58u);  // 0019EAF7 mov ecx, [esp+0x58]
        W32(c.edx + 0x4u, c.ecx);  // 0019EAFB mov [edx+0x04], ecx
        c.ecx = R32(c.esp + 0x5Cu);  // 0019EAFE mov ecx, [esp+0x5C]
        W32(c.edx + 0x8u, c.ecx);  // 0019EB02 mov [edx+0x08], ecx
        c.ecx = R32(0x8CCA64u);  // 0019EB05 mov ecx, [0x008CCA64]
        c.edx = c.eax + 0x24u;  // 0019EB0B lea edx, [eax+0x24]
        W32(c.edx, c.ecx);  // 0019EB0E mov [edx], ecx
        c.ecx = R32(0x8CCA68u);  // 0019EB10 mov ecx, [0x008CCA68]
        W32(c.edx + 0x4u, c.ecx);  // 0019EB16 mov [edx+0x04], ecx
        c.ecx = R32(0x8CCA6Cu);  // 0019EB19 mov ecx, [0x008CCA6C]
        W32(c.edx + 0x8u, c.ecx);  // 0019EB1F mov [edx+0x08], ecx
        W32(c.eax + 0x30u, 0x2u);  // 0019EB22 mov dword ptr [eax+0x30], 0x02
        goto loc_0019EB2D;  // 0019EB29 jmp 0x0019EB2D
    }
    c.eax = 0u;  // 0019EB2B xor eax, eax
loc_0019EB2D:
    Push(c, 0x0u);  // 0019EB2D push 0x00
    Push(c, c.eax);  // 0019EB2F push eax
    Push(c, c.edi);  // 0019EB30 push edi
    Push(c, 0x0u);  // 0019EB31 push 0x00
    Push(c, 0x0u);  // 0019EB33 push 0x00
    Push(c, 0x0u);  // 0019EB35 push 0x00
    CallAt(c, R32(0x922168u), 0x0019EB3D);  // 0019EB37 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 0019EB3D add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x0019EB46);  // 0019EB40 call [0x0092218C]
    if ((c.eax & 0xFF) == 0) goto loc_0019EB54;  // 0019EB48 jz 0x0019EB54
    Push(c, 0x0u);  // 0019EB4A push 0x00
    CallAt(c, 0x0011E540, 0x0019EB51);  // 0019EB4C call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0019EB51 add esp, 0x04
loc_0019EB54:
    LoadSS(c, 0, R32(0x922EB8u));  // 0019EB54 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x83C714u);  // 0019EB5C push 0x83C714
    c.ecx = c.esp + 0x3Cu;  // 0019EB61 lea ecx, [esp+0x3C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0019EB65 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0019EB6B movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0019EB71 movss [esp+0x48], xmm0
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 0019EB77 movss [esp+0xD0], xmm0
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 0019EB80 movss [esp+0xD4], xmm0
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 0019EB89 movss [esp+0xD8], xmm0
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 0019EB92 movss [esp+0xB8], xmm0
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 0019EB9B movss [esp+0xBC], xmm0
    W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 0019EBA4 movss [esp+0xC0], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0019EBAD movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0019EBB3 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0019EBB9 movss [esp+0x54], xmm0
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 0019EBBF movss [esp+0x88], xmm0
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0019EBC8 movss [esp+0x8C], xmm0
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 0019EBD1 movss [esp+0x90], xmm0
    CallAt(c, 0x0011EB50, 0x0019EBDF);  // 0019EBDA call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0019EBDF movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x38u;  // 0019EBE7 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0019EBEB push edx
    c.eax = c.esp + 0x64u;  // 0019EBEC lea eax, [esp+0x64]
    Push(c, c.eax);  // 0019EBF0 push eax
    Push(c, c.edi);  // 0019EBF1 push edi
    W32(c.esp + 0x118u, 0x0u);  // 0019EBF2 mov dword ptr [esp+0x118], 0x00
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0019EBFD movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0019EC03 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0019EC09 movss [esp+0x74], xmm0
    CallAt(c, R32(0x922620u), 0x0019EC15);  // 0019EC0F call [0x00922620]
    c.ecx = R32(c.esp + 0x6Cu);  // 0019EC15 mov ecx, [esp+0x6C]
    c.edx = R32(c.esp + 0x70u);  // 0019EC19 mov edx, [esp+0x70]
    c.eax = R32(c.esp + 0x74u);  // 0019EC1D mov eax, [esp+0x74]
    W32(c.esp + 0x48u, c.ecx);  // 0019EC21 mov [esp+0x48], ecx
    c.esp = c.esp + 0xCu;  // 0019EC25 add esp, 0x0C
    c.ecx = c.esp + 0x38u;  // 0019EC28 lea ecx, [esp+0x38]
    W32(c.esp + 0x40u, c.edx);  // 0019EC2C mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.eax);  // 0019EC30 mov [esp+0x44], eax
    W32(c.esp + 0x10Cu, 0xFFFFFFFFu);  // 0019EC34 mov dword ptr [esp+0x10C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0019EC44);  // 0019EC3F call 0x0011D640
    LoadSS(c, 0, R32(0x922EB8u));  // 0019EC44 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x3Cu;  // 0019EC4C lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0019EC50 push ecx
    c.edx = c.esp + 0x94u;  // 0019EC51 lea edx, [esp+0x94]
    Push(c, c.edx);  // 0019EC58 push edx
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 0019EC59 movss [esp+0x98], xmm0
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 0019EC62 movss [esp+0x9C], xmm0
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 0019EC6B movss [esp+0xA0], xmm0
    CallAt(c, R32(0x922288u), 0x0019EC7A);  // 0019EC74 call [0x00922288]
    c.eax = R32(c.esp + 0x98u);  // 0019EC7A mov eax, [esp+0x98]
    c.ecx = R32(c.esp + 0x9Cu);  // 0019EC81 mov ecx, [esp+0x9C]
    LoadSS(c, 0, R32(0x922EB8u));  // 0019EC88 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0xA0u);  // 0019EC90 mov edx, [esp+0xA0]
    W32(c.esp + 0xD4u, c.eax);  // 0019EC97 mov [esp+0xD4], eax
    c.eax = c.esp + 0x44u;  // 0019EC9E lea eax, [esp+0x44]
    W32(c.esp + 0xD8u, c.ecx);  // 0019ECA2 mov [esp+0xD8], ecx
    Push(c, c.eax);  // 0019ECA9 push eax
    c.ecx = c.esp + 0xCCu;  // 0019ECAA lea ecx, [esp+0xCC]
    Push(c, c.ecx);  // 0019ECB1 push ecx
    W32(c.esp + 0xE4u, c.edx);  // 0019ECB2 mov [esp+0xE4], edx
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 0019ECB9 movss [esp+0xD0], xmm0
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 0019ECC2 movss [esp+0xD4], xmm0
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 0019ECCB movss [esp+0xD8], xmm0
    CallAt(c, R32(0x92228Cu), 0x0019ECDA);  // 0019ECD4 call [0x0092228C]
    c.edx = R32(c.esp + 0xD0u);  // 0019ECDA mov edx, [esp+0xD0]
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 0019ECE1 movss xmm2, dword ptr [esp+0x24]
    c.eax = R32(c.esp + 0xD4u);  // 0019ECE7 mov eax, [esp+0xD4]
    c.ecx = R32(c.esp + 0xD8u);  // 0019ECEE mov ecx, [esp+0xD8]
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 0019ECF5 movss xmm0, dword ptr [esp+0x2C]
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 0019ECFB movss xmm1, dword ptr [esp+0x28]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x7Cu);  // 0019ED01 subss xmm2, [esp+0x7C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x84u);  // 0019ED07 subss xmm0, [esp+0x84]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x80u);  // 0019ED10 subss xmm1, [esp+0x80]
    W32(c.esp + 0xC4u, c.edx);  // 0019ED19 mov [esp+0xC4], edx
    W32(c.esp + 0x88u, c.xmm[2].u[0]);  // 0019ED20 movss [esp+0x88], xmm2
    c.edx = R32(c.esp + 0x88u);  // 0019ED29 mov edx, [esp+0x88]
    W32(c.esp + 0xC8u, c.eax);  // 0019ED30 mov [esp+0xC8], eax
    W32(c.esp + 0xCCu, c.ecx);  // 0019ED37 mov [esp+0xCC], ecx
    W32(c.esp + 0x8Cu, c.xmm[1].u[0]);  // 0019ED3E movss [esp+0x8C], xmm1
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 0019ED47 movss [esp+0x90], xmm0
    c.eax = R32(c.esp + 0x8Cu);  // 0019ED50 mov eax, [esp+0x8C]
    LoadSS(c, 0, R32(0x922EB8u));  // 0019ED57 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x90u);  // 0019ED5F mov ecx, [esp+0x90]
    W32(c.esp + 0x94u, c.edx);  // 0019ED66 mov [esp+0x94], edx
    c.edx = c.esp + 0x94u;  // 0019ED6D lea edx, [esp+0x94]
    W32(c.esp + 0x98u, c.eax);  // 0019ED74 mov [esp+0x98], eax
    Push(c, c.edx);  // 0019ED7B push edx
    c.eax = c.esp + 0xB0u;  // 0019ED7C lea eax, [esp+0xB0]
    Push(c, c.eax);  // 0019ED83 push eax
    W32(c.esp + 0xA4u, c.ecx);  // 0019ED84 mov [esp+0xA4], ecx
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 0019ED8B movss [esp+0xB4], xmm0
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 0019ED94 movss [esp+0xB8], xmm0
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 0019ED9D movss [esp+0xBC], xmm0
    CallAt(c, R32(0x922280u), 0x0019EDAC);  // 0019EDA6 call [0x00922280]
    c.ecx = R32(c.esp + 0xB4u);  // 0019EDAC mov ecx, [esp+0xB4]
    c.edx = R32(c.esp + 0xB8u);  // 0019EDB3 mov edx, [esp+0xB8]
    c.eax = R32(c.esp + 0xBCu);  // 0019EDBA mov eax, [esp+0xBC]
    W32(c.esp + 0x60u, c.ecx);  // 0019EDC1 mov [esp+0x60], ecx
    c.ecx = c.esp + 0x60u;  // 0019EDC5 lea ecx, [esp+0x60]
    W32(c.esp + 0x64u, c.edx);  // 0019EDC9 mov [esp+0x64], edx
    Push(c, c.ecx);  // 0019EDCD push ecx
    c.edx = c.esp + 0xD0u;  // 0019EDCE lea edx, [esp+0xD0]
    Push(c, c.edx);  // 0019EDD5 push edx
    W32(c.esp + 0x70u, c.eax);  // 0019EDD6 mov [esp+0x70], eax
    CallAt(c, R32(0x92227Cu), 0x0019EDE0);  // 0019EDDA call [0x0092227C]
    c.eax = c.esp + 0x68u;  // 0019EDE0 lea eax, [esp+0x68]
    Push(c, c.eax);  // 0019EDE4 push eax
    c.ecx = c.esp + 0xF0u;  // 0019EDE5 lea ecx, [esp+0xF0]
    FstpF(c, c.esp + 0x10Cu);  // 0019EDEC fstp [esp+0x10C]
    Push(c, c.ecx);  // 0019EDF3 push ecx
    CallAt(c, R32(0x92227Cu), 0x0019EDFA);  // 0019EDF4 call [0x0092227C]
    c.edx = R32(c.esp + 0x110u);  // 0019EDFA mov edx, [esp+0x110]
    FstpF(c, c.esp + 0x104u);  // 0019EE01 fstp [esp+0x104]
    Push(c, c.edx);  // 0019EE08 push edx
    CallAt(c, R32(0x92224Cu), 0x0019EE0F);  // 0019EE09 call [0x0092224C]
    FstpF(c, c.esp + 0x118u);  // 0019EE0F fstp [esp+0x118]
    c.eax = R32(c.esp + 0x108u);  // 0019EE16 mov eax, [esp+0x108]
    Push(c, c.eax);  // 0019EE1D push eax
    CallAt(c, R32(0x92224Cu), 0x0019EE24);  // 0019EE1E call [0x0092224C]
    FstpF(c, c.esp + 0x120u);  // 0019EE24 fstp [esp+0x120]
    LoadSS(c, 0, R32(c.esp + 0x120u));  // 0019EE2B movss xmm0, dword ptr [esp+0x120]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83F1F8u));  // 0019EE34 addss xmm0, [0x0083F1F8]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBA4u));  // 0019EE3C mulss xmm0, [0x0083EBA4]
    c.ecx = R32(c.esp + 0x11Cu);  // 0019EE44 mov ecx, [esp+0x11C]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0019EE4B movss [esp+0x64], xmm0
    W32(c.esp + 0x40u, c.ecx);  // 0019EE51 mov [esp+0x40], ecx
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 0019EE55 movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 0019EE5B mulss xmm0, [0x0083EB24]
    c.esp = c.esp + 0x30u;  // 0019EE63 add esp, 0x30
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 0019EE66 movss [esp+0xD8], xmm0
    CallAt(c, R32(0x9223C4u), 0x0019EE75);  // 0019EE6F call [0x009223C4]
    c.eax = c.eax - R32(c.esp + 0xF4u);  // 0019EE75 sub eax, [esp+0xF4]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0019EE7C cdq
    c.ecx = 0x1F4u;  // 0019EE7D mov ecx, 0x1F4
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x19EE82, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x19EE82, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x19EE82, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0019EE82 idiv ecx
    if (int32_t(c.edx) < int32_t(0x32u)) {  // 0019EE87 jnl 0x0019EF68
        c.edx = R32(c.esp + 0x118u);  // 0019EE8D mov edx, [esp+0x118]
        c.eax = R32(c.esp + 0xE0u);  // 0019EE94 mov eax, [esp+0xE0]
        Push(c, c.edx);  // 0019EE9B push edx
        Push(c, c.eax);  // 0019EE9C push eax
        Push(c, c.edi);  // 0019EE9D push edi
        CallAt(c, 0x0011DB20, 0x0019EEA3);  // 0019EE9E call 0x0011DB20
        c.esi = c.eax;  // 0019EEA3 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0019EEA5 add esp, 0x04
        if (c.esi == 0) {  // 0019EEAA jnz 0x0019EEB1
            c.esi = 0x922E94u;  // 0019EEAC mov esi, 0x922E94
        }
        Push(c, 0x175567A8u);  // 0019EEB1 push 0x175567A8
        c.ecx = c.esi;  // 0019EEB6 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0019EEBD);  // 0019EEB8 call 0x0011DB70
        if (c.eax == 0) {  // 0019EEBF jnz 0x0019EED3
            c.eax = R32(0x922EB4u);  // 0019EEC1 mov eax, [0x00922EB4]
            Push(c, c.eax);  // 0019EEC6 push eax
            Push(c, 0x175567A8u);  // 0019EEC7 push 0x175567A8
            c.ecx = c.esi;  // 0019EECC mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0019EED3);  // 0019EECE call 0x0011EA10
        }
        c.ecx = R32(c.eax);  // 0019EED3 mov ecx, [eax]
        Push(c, c.ecx);  // 0019EED5 push ecx
        Push(c, c.edi);  // 0019EED6 push edi
        CallAt(c, 0x0011DB20, 0x0019EEDC);  // 0019EED7 call 0x0011DB20
        c.esi = c.eax;  // 0019EEDC mov esi, eax
        c.esp = c.esp + 0x4u;  // 0019EEDE add esp, 0x04
        if (c.esi == 0) {  // 0019EEE3 jnz 0x0019EEEA
            c.esi = 0x922E94u;  // 0019EEE5 mov esi, 0x922E94
        }
        Push(c, 0x764918AEu);  // 0019EEEA push 0x764918AE
        c.ecx = c.esi;  // 0019EEEF mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0019EEF6);  // 0019EEF1 call 0x0011DB70
        if (c.eax == 0) {  // 0019EEF8 jnz 0x0019EF0C
            c.eax = R32(0x922EB4u);  // 0019EEFA mov eax, [0x00922EB4]
            Push(c, c.eax);  // 0019EEFF push eax
            Push(c, 0x764918AEu);  // 0019EF00 push 0x764918AE
            c.ecx = c.esi;  // 0019EF05 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0019EF0C);  // 0019EF07 call 0x0011EA10
        }
        c.edx = R32(c.eax);  // 0019EF0C mov edx, [eax]
        Push(c, c.edx);  // 0019EF0E push edx
        Push(c, c.edi);  // 0019EF0F push edi
        CallAt(c, 0x0011DB20, 0x0019EF15);  // 0019EF10 call 0x0011DB20
        c.esi = c.eax;  // 0019EF15 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0019EF17 add esp, 0x04
        if (c.esi == 0) {  // 0019EF1C jnz 0x0019EF23
            c.esi = 0x922E94u;  // 0019EF1E mov esi, 0x922E94
        }
        Push(c, 0xCCEE5C1u);  // 0019EF23 push 0xCCEE5C1
        c.ecx = c.esi;  // 0019EF28 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0019EF2F);  // 0019EF2A call 0x0011DB70
        c.ebx = c.eax;  // 0019EF2F mov ebx, eax
        if (c.ebx == 0) {  // 0019EF33 jnz 0x0019EF49
            c.eax = R32(0x922EB4u);  // 0019EF35 mov eax, [0x00922EB4]
            Push(c, c.eax);  // 0019EF3A push eax
            Push(c, 0xCCEE5C1u);  // 0019EF3B push 0xCCEE5C1
            c.ecx = c.esi;  // 0019EF40 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0019EF47);  // 0019EF42 call 0x0011EA10
            c.ebx = c.eax;  // 0019EF47 mov ebx, eax
        }
        Push(c, c.edi);  // 0019EF49 push edi
        CallAt(c, R32(0x922DC0u), 0x0019EF50);  // 0019EF4A call [0x00922DC0]
        c.ecx = R32(c.ebx);  // 0019EF50 mov ecx, [ebx]
        c.esp = c.esp + 0x4u;  // 0019EF52 add esp, 0x04
        Push(c, c.ecx);  // 0019EF55 push ecx
        Push(c, c.eax);  // 0019EF56 push eax
        Push(c, c.ecx);  // 0019EF57 push ecx
        c.eax = c.esp;  // 0019EF58 mov eax, esp
        W32(c.esp + 0x40u, c.esp);  // 0019EF5A mov [esp+0x40], esp
        W32(c.eax, c.edi);  // 0019EF5E mov [eax], edi
        CallAt(c, 0x0019E360, 0x0019EF65);  // 0019EF60 call 0x0019E360
        c.esp = c.esp + 0x1Cu;  // 0019EF65 add esp, 0x1C
    }
    LoadSS(c, 0, R32(0x83EE38u));  // 0019EF68 movss xmm0, dword ptr [0x0083EE38]
    c.edx = R32(c.esp + 0xD8u);  // 0019EF70 mov edx, [esp+0xD8]
    LoadSS(c, 1, R32(0x83EB34u));  // 0019EF77 movss xmm1, dword ptr [0x0083EB34]
    W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 0019EF7F movss [esp+0xE4], xmm0
    c.ecx = R32(c.esp + 0xE4u);  // 0019EF88 mov ecx, [esp+0xE4]
    W32(c.esp + 0x10u, c.ecx);  // 0019EF8F mov [esp+0x10], ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0019EF93 movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0019EF99 mulss xmm0, xmm1
    W32(c.esp + 0x10u, c.edx);  // 0019EF9D mov [esp+0x10], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) {  // 0019EFA6 jbe 0x0019EFAF
        c.eax = 0x1u;  // 0019EFA8 mov eax, 0x01
        goto loc_0019EFB1;  // 0019EFAD jmp 0x0019EFB1
    }
    c.eax = 0u;  // 0019EFAF xor eax, eax
loc_0019EFB1:
    c.xmm[2] = X86Xmm{};  // 0019EFB1 xorps xmm2, xmm2
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0019EFB4 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 0019EFBB lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0019EFBF jp 0x0019EFC9
        W32(c.esp + 0x24u, c.ecx);  // 0019EFC1 mov [esp+0x24], ecx
        W32(c.esp + 0x24u, c.edx);  // 0019EFC5 mov [esp+0x24], edx
    }
    c.edx = R32(c.esp + 0x34u);  // 0019EFC9 mov edx, [esp+0x34]
    W32(c.esp + 0x10u, c.ecx);  // 0019EFCD mov [esp+0x10], ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0019EFD1 movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0019EFD7 mulss xmm0, xmm1
    W32(c.esp + 0x10u, c.edx);  // 0019EFDB mov [esp+0x10], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) {  // 0019EFE4 jbe 0x0019EFED
        c.eax = 0x1u;  // 0019EFE6 mov eax, 0x01
        goto loc_0019EFEF;  // 0019EFEB jmp 0x0019EFEF
    }
    c.eax = 0u;  // 0019EFED xor eax, eax
loc_0019EFEF:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0019EFEF cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 0019EFF6 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0019EFFA jp 0x0019F004
        W32(c.esp + 0x24u, c.ecx);  // 0019EFFC mov [esp+0x24], ecx
        W32(c.esp + 0x24u, c.edx);  // 0019F000 mov [esp+0x24], edx
    }
    CallAt(c, R32(0x9223C4u), 0x0019F00A);  // 0019F004 call [0x009223C4]
    Push(c, c.edi);  // 0019F00A push edi
    c.ebx = c.eax;  // 0019F00B mov ebx, eax
    CallAt(c, 0x0011DB20, 0x0019F012);  // 0019F00D call 0x0011DB20
    c.esi = c.eax;  // 0019F012 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019F014 add esp, 0x04
    if (c.esi == 0) {  // 0019F019 jnz 0x0019F020
        c.esi = 0x922E94u;  // 0019F01B mov esi, 0x922E94
    }
    Push(c, 0x7B74EA2Fu);  // 0019F020 push 0x7B74EA2F
    c.ecx = c.esi;  // 0019F025 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0019F02C);  // 0019F027 call 0x0011DB70
    if (c.eax == 0) {  // 0019F02E jnz 0x0019F042
        c.eax = R32(0x922EC0u);  // 0019F030 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019F035 push eax
        Push(c, 0x7B74EA2Fu);  // 0019F036 push 0x7B74EA2F
        c.ecx = c.esi;  // 0019F03B mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019F042);  // 0019F03D call 0x0011EA10
    }
    Push(c, 0x3D4CCCCDu);  // 0019F042 push 0x3D4CCCCD
    W32(c.eax, c.ebx);  // 0019F047 mov [eax], ebx
    CallAt(c, 0x0011E4F0, 0x0019F04E);  // 0019F049 call 0x0011E4F0
    c.ebp = R32(c.esp + 0x24u);  // 0019F04E mov ebp, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 0019F052 add esp, 0x04
    goto loc_0019E850;  // 0019F055 jmp 0x0019E850
loc_0019F05A:
    Push(c, c.ecx);  // 0019F05A push ecx
    c.eax = c.esp;  // 0019F05B mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0019F05D mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 0019F061 mov [eax], edi
    CallAt(c, 0x0019E2D0, 0x0019F068);  // 0019F063 call 0x0019E2D0
    c.esp = c.esp + 0x4u;  // 0019F068 add esp, 0x04
loc_0019F06B:
    c.ecx = R32(c.esp + 0x104u);  // 0019F06B mov ecx, [esp+0x104]
    c.edi = Pop(c);  // 0019F072 pop edi
    c.esi = Pop(c);  // 0019F073 pop esi
    c.ebp = Pop(c);  // 0019F074 pop ebp
    W32(c.fs_base, c.ecx);  // 0019F075 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0019F07C pop ebx
    c.esp = c.esp + 0x100u;  // 0019F07D add esp, 0x100
    return Ret(c);  // 0019F083 ret
}

// BroScr_CornerBRun2AlertLeft (001D2160): the arrival at a left corner standing, second set of anims: the stop anim, the fields and pose set, a reload, a turn, then the anims for hiding, looking or staying alert, by chance, combat and suppression
void BroScr_CornerBRun2AlertLeft(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 001D2160 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 001D2166 push 0xFFFFFFFF
    Push(c, 0x3718AFu);  // 001D2168 push 0x3718AF
    Push(c, c.eax);  // 001D216D push eax
    W32(c.fs_base, c.esp);  // 001D216E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 001D2175 sub esp, 0x10
    Push(c, c.ebx);  // 001D2178 push ebx
    Push(c, c.esi);  // 001D2179 push esi
    c.esi = R32(c.esp + 0x28u);  // 001D217A mov esi, [esp+0x28]
    Push(c, c.edi);  // 001D217E push edi
    Push(c, c.esi);  // 001D217F push esi
    SetLow8(c.ebx, 0u);  // 001D2180 xor bl, bl
    CallAt(c, 0x0011DB20, 0x001D2187);  // 001D2182 call 0x0011DB20
    c.edi = c.eax;  // 001D2187 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D2189 add esp, 0x04
    if (c.edi == 0) {  // 001D218E jnz 0x001D2195
        c.edi = 0x922E94u;  // 001D2190 mov edi, 0x922E94
    }
    Push(c, 0xBFC60F36u);  // 001D2195 push 0xBFC60F36
    c.ecx = c.edi;  // 001D219A mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D21A1);  // 001D219C call 0x0011DB70
    if (c.eax == 0) {  // 001D21A3 jnz 0x001D21B7
        c.eax = R32(0x922EB4u);  // 001D21A5 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D21AA push eax
        Push(c, 0xBFC60F36u);  // 001D21AB push 0xBFC60F36
        c.ecx = c.edi;  // 001D21B0 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D21B7);  // 001D21B2 call 0x0011EA10
    }
    Push(c, c.esi);  // 001D21B7 push esi
    W32(c.eax, 0x62u);  // 001D21B8 mov dword ptr [eax], 0x62
    CallAt(c, 0x0011DB20, 0x001D21C3);  // 001D21BE call 0x0011DB20
    c.edi = c.eax;  // 001D21C3 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D21C5 add esp, 0x04
    if (c.edi == 0) {  // 001D21CA jnz 0x001D21D1
        c.edi = 0x922E94u;  // 001D21CC mov edi, 0x922E94
    }
    Push(c, 0x175567A8u);  // 001D21D1 push 0x175567A8
    c.ecx = c.edi;  // 001D21D6 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D21DD);  // 001D21D8 call 0x0011DB70
    if (c.eax == 0) {  // 001D21DF jnz 0x001D21F3
        c.eax = R32(0x922EB4u);  // 001D21E1 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D21E6 push eax
        Push(c, 0x175567A8u);  // 001D21E7 push 0x175567A8
        c.ecx = c.edi;  // 001D21EC mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D21F3);  // 001D21EE call 0x0011EA10
    }
    Push(c, 0x83ADFCu);  // 001D21F3 push 0x83ADFC
    c.ecx = c.esp + 0x14u;  // 001D21F8 lea ecx, [esp+0x14]
    W32(c.eax, 0x38948440u);  // 001D21FC mov dword ptr [eax], 0x38948440
    CallAt(c, 0x0011EB50, 0x001D2207);  // 001D2202 call 0x0011EB50
    c.eax = R32(c.esp + 0x30u);  // 001D2207 mov eax, [esp+0x30]
    Push(c, 0x0u);  // 001D220B push 0x00
    Push(c, c.eax);  // 001D220D push eax
    c.ecx = c.esp + 0x18u;  // 001D220E lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 001D2212 push ecx
    Push(c, c.esi);  // 001D2213 push esi
    W32(c.esp + 0x34u, 0x0u);  // 001D2214 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x922740u), 0x001D2222);  // 001D221C call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001D2222 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 001D2225 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 001D2229 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001D2236);  // 001D2231 call 0x0011D640
    Push(c, c.esi);  // 001D2236 push esi
    CallAt(c, 0x0011DB20, 0x001D223C);  // 001D2237 call 0x0011DB20
    c.edi = c.eax;  // 001D223C mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D223E add esp, 0x04
    if (c.edi == 0) {  // 001D2243 jnz 0x001D224A
        c.edi = 0x922E94u;  // 001D2245 mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001D224A push 0xCCEE5C1
    c.ecx = c.edi;  // 001D224F mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D2256);  // 001D2251 call 0x0011DB70
    if (c.eax == 0) {  // 001D2258 jnz 0x001D226C
        c.eax = R32(0x922EB4u);  // 001D225A mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D225F push eax
        Push(c, 0xCCEE5C1u);  // 001D2260 push 0xCCEE5C1
        c.ecx = c.edi;  // 001D2265 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D226C);  // 001D2267 call 0x0011EA10
    }
    if (R32(c.eax) != 0x385D90u) {  // 001D2272 jz 0x001D232B
        Push(c, c.ecx);  // 001D2278 push ecx
        c.eax = c.esp;  // 001D2279 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 001D227B mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 001D227F mov [eax], esi
        CallAt(c, 0x00196C70, 0x001D2286);  // 001D2281 call 0x00196C70
        c.edx = R32(c.eax);  // 001D2286 mov edx, [eax]
        c.ecx = R32(0x8CD7DCu);  // 001D2288 mov ecx, [0x008CD7DC]
        Push(c, 0x1u);  // 001D228E push 0x01
        c.eax = c.edx;  // 001D2290 mov eax, edx
        Push(c, c.eax);  // 001D2292 push eax
        Push(c, 0x3E800000u);  // 001D2293 push 0x3E800000
        Push(c, 0x3F800000u);  // 001D2298 push 0x3F800000
        Push(c, c.ecx);  // 001D229D push ecx
        W32(c.esp + 0x28u, c.edx);  // 001D229E mov [esp+0x28], edx
        c.edx = R32(0x8CE10Cu);  // 001D22A2 mov edx, [0x008CE10C]
        Push(c, c.edx);  // 001D22A8 push edx
        Push(c, 0x9A7145F5u);  // 001D22A9 push 0x9A7145F5
        Push(c, c.esi);  // 001D22AE push esi
        CallAt(c, R32(0x9225E4u), 0x001D22B5);  // 001D22AF call [0x009225E4]
        c.esp = c.esp + 0x20u;  // 001D22B5 add esp, 0x20
        c.ecx = c.esp;  // 001D22B8 mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 001D22BA mov [esp+0x14], esp
        Push(c, 0x922E90u);  // 001D22BE push 0x922E90
        CallAt(c, 0x0011D5E0, 0x001D22C8);  // 001D22C3 call 0x0011D5E0
        Push(c, 0x0u);  // 001D22C8 push 0x00
        c.eax = 0x9A7145F5u;  // 001D22CA mov eax, 0x9A7145F5
        Push(c, c.eax);  // 001D22CF push eax
        Push(c, c.ecx);  // 001D22D0 push ecx
        c.eax = c.esp;  // 001D22D1 mov eax, esp
        W32(c.eax, c.esi);  // 001D22D3 mov [eax], esi
        c.eax = c.esp + 0x20u;  // 001D22D5 lea eax, [esp+0x20]
        W32(c.esp + 0x28u, c.esp);  // 001D22D9 mov [esp+0x28], esp
        Push(c, c.eax);  // 001D22DD push eax
        CallAt(c, 0x001ADA20, 0x001D22E3);  // 001D22DE call 0x001ADA20
        c.esp = c.esp + 0x14u;  // 001D22E3 add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 001D22E6 lea ecx, [esp+0x10]
        CallAt(c, 0x0011D640, 0x001D22EF);  // 001D22EA call 0x0011D640
        Push(c, c.ecx);  // 001D22EF push ecx
        c.eax = c.esp;  // 001D22F0 mov eax, esp
        c.ecx = c.esp + 0x13u;  // 001D22F2 lea ecx, [esp+0x13]
        W32(c.esp + 0x1Cu, c.esp);  // 001D22F6 mov [esp+0x1C], esp
        Push(c, c.ecx);  // 001D22FA push ecx
        W32(c.eax, c.esi);  // 001D22FB mov [eax], esi
        CallAt(c, 0x001A1510, 0x001D2302);  // 001D22FD call 0x001A1510
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001D2302 mov cl, byte ptr [eax]
        c.esp = c.esp + 0x8u;  // 001D2304 add esp, 0x08
        if ((c.ecx & 0xFF) == 0) {  // 001D2309 jnz 0x001D2329
            Push(c, c.ecx);  // 001D230B push ecx
            c.eax = c.esp;  // 001D230C mov eax, esp
            W32(c.esp + 0x1Cu, c.esp);  // 001D230E mov [esp+0x1C], esp
            Push(c, c.ecx);  // 001D2312 push ecx
            W32(c.eax, 0x0u);  // 001D2313 mov dword ptr [eax], 0x00
            c.eax = c.esp;  // 001D2319 mov eax, esp
            W32(c.esp + 0x20u, c.esp);  // 001D231B mov [esp+0x20], esp
            W32(c.eax, c.esi);  // 001D231F mov [eax], esi
            CallAt(c, 0x001A0DC0, 0x001D2326);  // 001D2321 call 0x001A0DC0
            c.esp = c.esp + 0x8u;  // 001D2326 add esp, 0x08
        }
        SetLow8(c.ebx, 0x1u);  // 001D2329 mov bl, 0x01
    }
    Push(c, c.esi);  // 001D232B push esi
    CallAt(c, 0x0011DB20, 0x001D2331);  // 001D232C call 0x0011DB20
    c.edi = c.eax;  // 001D2331 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D2333 add esp, 0x04
    if (c.edi == 0) {  // 001D2338 jnz 0x001D233F
        c.edi = 0x922E94u;  // 001D233A mov edi, 0x922E94
    }
    Push(c, 0xBFC60F36u);  // 001D233F push 0xBFC60F36
    c.ecx = c.edi;  // 001D2344 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D234B);  // 001D2346 call 0x0011DB70
    if (c.eax == 0) {  // 001D234D jnz 0x001D2361
        c.eax = R32(0x922EB4u);  // 001D234F mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D2354 push eax
        Push(c, 0xBFC60F36u);  // 001D2355 push 0xBFC60F36
        c.ecx = c.edi;  // 001D235A mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D2361);  // 001D235C call 0x0011EA10
    }
    Push(c, c.esi);  // 001D2361 push esi
    W32(c.eax, 0x62u);  // 001D2362 mov dword ptr [eax], 0x62
    CallAt(c, 0x0011DB20, 0x001D236D);  // 001D2368 call 0x0011DB20
    c.edi = c.eax;  // 001D236D mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D236F add esp, 0x04
    if (c.edi == 0) {  // 001D2374 jnz 0x001D237B
        c.edi = 0x922E94u;  // 001D2376 mov edi, 0x922E94
    }
    Push(c, 0x175567A8u);  // 001D237B push 0x175567A8
    c.ecx = c.edi;  // 001D2380 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D2387);  // 001D2382 call 0x0011DB70
    if (c.eax == 0) {  // 001D2389 jnz 0x001D239D
        c.eax = R32(0x922EB4u);  // 001D238B mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D2390 push eax
        Push(c, 0x175567A8u);  // 001D2391 push 0x175567A8
        c.ecx = c.edi;  // 001D2396 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D239D);  // 001D2398 call 0x0011EA10
    }
    Push(c, c.esi);  // 001D239D push esi
    W32(c.eax, 0x38948440u);  // 001D239E mov dword ptr [eax], 0x38948440
    CallAt(c, 0x0011DB20, 0x001D23A9);  // 001D23A4 call 0x0011DB20
    c.edi = c.eax;  // 001D23A9 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D23AB add esp, 0x04
    if (c.edi == 0) {  // 001D23B0 jnz 0x001D23B7
        c.edi = 0x922E94u;  // 001D23B2 mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001D23B7 push 0xCCEE5C1
    c.ecx = c.edi;  // 001D23BC mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D23C3);  // 001D23BE call 0x0011DB70
    if (c.eax == 0) {  // 001D23C5 jnz 0x001D23D9
        c.eax = R32(0x922EB4u);  // 001D23C7 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D23CC push eax
        Push(c, 0xCCEE5C1u);  // 001D23CD push 0xCCEE5C1
        c.ecx = c.edi;  // 001D23D2 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D23D9);  // 001D23D4 call 0x0011EA10
    }
    Push(c, 0x3F000000u);  // 001D23D9 push 0x3F000000
    Push(c, c.esi);  // 001D23DE push esi
    W32(c.eax, 0x385D90u);  // 001D23DF mov dword ptr [eax], 0x385D90
    CallAt(c, R32(0x9226B4u), 0x001D23EB);  // 001D23E5 call [0x009226B4]
    Push(c, 0x70B89A4u);  // 001D23EB push 0x70B89A4
    Push(c, c.esi);  // 001D23F0 push esi
    CallAt(c, R32(0x922DC4u), 0x001D23F7);  // 001D23F1 call [0x00922DC4]
    c.edx = R32(0x8CF2ACu);  // 001D23F7 mov edx, [0x008CF2AC]
    LoadSS(c, 0, R32(0x83EB24u));  // 001D23FD movss xmm0, dword ptr [0x0083EB24]
    c.esp = c.esp + 0x10u;  // 001D2405 add esp, 0x10
    Push(c, c.edx);  // 001D2408 push edx
    Push(c, c.ecx);  // 001D2409 push ecx
    c.eax = c.esp;  // 001D240A mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001D240C mov [esp+0x20], esp
    Push(c, c.ecx);  // 001D2410 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001D2411 movss [eax], xmm0
    c.eax = c.esp;  // 001D2415 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001D2417 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001D241B mov [eax], esi
    CallAt(c, 0x001C99F0, 0x001D2422);  // 001D241D call 0x001C99F0
    Push(c, c.esi);  // 001D2422 push esi
    CallAt(c, 0x0011DB20, 0x001D2428);  // 001D2423 call 0x0011DB20
    c.edi = c.eax;  // 001D2428 mov edi, eax
    c.esp = c.esp + 0x10u;  // 001D242A add esp, 0x10
    if (c.edi == 0) {  // 001D242F jnz 0x001D2436
        c.edi = 0x922E94u;  // 001D2431 mov edi, 0x922E94
    }
    Push(c, 0x602384D4u);  // 001D2436 push 0x602384D4
    c.ecx = c.edi;  // 001D243B mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D2442);  // 001D243D call 0x0011DB70
    if (c.eax == 0) {  // 001D2444 jnz 0x001D2460
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 001D2446 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 001D244B mov byte ptr [esp+0x10], al
        c.ecx = R32(c.esp + 0x10u);  // 001D244F mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 001D2453 push ecx
        Push(c, 0x602384D4u);  // 001D2454 push 0x602384D4
        c.ecx = c.edi;  // 001D2459 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D2460);  // 001D245B call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_001D2562;  // 001D2463 jz 0x001D2562
    Push(c, 0x83ADFCu);  // 001D2469 push 0x83ADFC
    c.ecx = c.esp + 0x30u;  // 001D246E lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x001D2477);  // 001D2472 call 0x0011EB50
    x87_push(c, double(F(c.esp + 0x30u)));  // 001D2477 fld [esp+0x30]
    { uint32_t ea = (uint32_t)(0x83EB64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001D247B fsub [0x0083EB64]
    Push(c, 0x0u);  // 001D2481 push 0x00
    c.eax = c.esp + 0x30u;  // 001D2483 lea eax, [esp+0x30]
    W32(c.esp + 0x28u, 0x1u);  // 001D2487 mov dword ptr [esp+0x28], 0x01
    FstpF(c, c.esp + 0x34u);  // 001D248F fstp [esp+0x34]
    c.edx = R32(c.esp + 0x34u);  // 001D2493 mov edx, [esp+0x34]
    Push(c, c.edx);  // 001D2497 push edx
    Push(c, c.eax);  // 001D2498 push eax
    Push(c, c.esi);  // 001D2499 push esi
    CallAt(c, R32(0x922740u), 0x001D24A0);  // 001D249A call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001D24A0 add esp, 0x10
    c.ecx = c.esp + 0x2Cu;  // 001D24A3 lea ecx, [esp+0x2C]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 001D24A7 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001D24B4);  // 001D24AF call 0x0011D640
    Push(c, 0x64u);  // 001D24B4 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001D24BC);  // 001D24B6 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001D24BC add esp, 0x04
    Push(c, c.ecx);  // 001D24BF push ecx
    ua = c.eax; ub = 0x5Au;
    c.eax = c.esp;  // 001D24C3 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001D24C5 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 001D24C9 mov [eax], esi
    if (int32_t(ua) < int32_t(ub)) {  // 001D24CB jnl 0x001D24F6
        CallAt(c, 0x00196C70, 0x001D24D2);  // 001D24CD call 0x00196C70
        c.ecx = R32(c.eax);  // 001D24D2 mov ecx, [eax]
        c.eax = R32(0x8CD7DCu);  // 001D24D4 mov eax, [0x008CD7DC]
        Push(c, 0x1u);  // 001D24D9 push 0x01
        c.edx = c.ecx;  // 001D24DB mov edx, ecx
        Push(c, c.edx);  // 001D24DD push edx
        Push(c, 0x3DCCCCCDu);  // 001D24DE push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001D24E3 push 0x3F800000
        W32(c.esp + 0x40u, c.ecx);  // 001D24E8 mov [esp+0x40], ecx
        c.ecx = R32(0x8CD92Cu);  // 001D24EC mov ecx, [0x008CD92C]
        Push(c, c.eax);  // 001D24F2 push eax
        Push(c, c.ecx);  // 001D24F3 push ecx
        goto loc_001D251E;  // 001D24F4 jmp 0x001D251E
    }
    CallAt(c, 0x00196C70, 0x001D24FB);  // 001D24F6 call 0x00196C70
    c.edx = R32(c.eax);  // 001D24FB mov edx, [eax]
    c.ecx = R32(0x8CD7DCu);  // 001D24FD mov ecx, [0x008CD7DC]
    Push(c, 0x1u);  // 001D2503 push 0x01
    c.eax = c.edx;  // 001D2505 mov eax, edx
    Push(c, c.eax);  // 001D2507 push eax
    Push(c, 0x3DCCCCCDu);  // 001D2508 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D250D push 0x3F800000
    W32(c.esp + 0x40u, c.edx);  // 001D2512 mov [esp+0x40], edx
    c.edx = R32(0x8CD8CCu);  // 001D2516 mov edx, [0x008CD8CC]
    Push(c, c.ecx);  // 001D251C push ecx
    Push(c, c.edx);  // 001D251D push edx
loc_001D251E:
    Push(c, 0x9A7145F5u);  // 001D251E push 0x9A7145F5
    Push(c, c.esi);  // 001D2523 push esi
    CallAt(c, R32(0x9225E4u), 0x001D252A);  // 001D2524 call [0x009225E4]
    c.esp = c.esp + 0x24u;  // 001D252A add esp, 0x24
    Push(c, c.ecx);  // 001D252D push ecx
    c.ecx = c.esp;  // 001D252E mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 001D2530 mov [esp+0x30], esp
    Push(c, 0x922E90u);  // 001D2534 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D253E);  // 001D2539 call 0x0011D5E0
    Push(c, 0x0u);  // 001D253E push 0x00
    c.eax = 0x9A7145F5u;  // 001D2540 mov eax, 0x9A7145F5
    Push(c, c.eax);  // 001D2545 push eax
    Push(c, c.ecx);  // 001D2546 push ecx
    c.eax = c.esp;  // 001D2547 mov eax, esp
    W32(c.eax, c.esi);  // 001D2549 mov [eax], esi
    c.eax = c.esp + 0x3Cu;  // 001D254B lea eax, [esp+0x3C]
    W32(c.esp + 0x40u, c.esp);  // 001D254F mov [esp+0x40], esp
    Push(c, c.eax);  // 001D2553 push eax
    CallAt(c, 0x001ADA20, 0x001D2559);  // 001D2554 call 0x001ADA20
    c.ecx = c.esp + 0x40u;  // 001D2559 lea ecx, [esp+0x40]
    goto loc_001D2A58;  // 001D255D jmp 0x001D2A58
loc_001D2562:
    Push(c, c.ecx);  // 001D2562 push ecx
    c.eax = c.esp;  // 001D2563 mov eax, esp
    c.ecx = c.esp + 0x13u;  // 001D2565 lea ecx, [esp+0x13]
    W32(c.esp + 0x1Cu, c.esp);  // 001D2569 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 001D256D push ecx
    W32(c.eax, c.esi);  // 001D256E mov [eax], esi
    CallAt(c, 0x001A1510, 0x001D2575);  // 001D2570 call 0x001A1510
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001D2575 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001D2577 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001D2869;  // 001D257C jz 0x001D2869
    Push(c, c.ecx);  // 001D2582 push ecx
    c.eax = c.esp;  // 001D2583 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001D2585 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 001D2589 mov [eax], esi
    CallAt(c, 0x00190070, 0x001D2590);  // 001D258B call 0x00190070
    c.ecx = R32(c.eax);  // 001D2590 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001D2592 add esp, 0x04
    if (c.ecx != 0xC028584Cu) goto loc_001D2629;  // 001D259B jnz 0x001D2629
    if ((c.ebx & 0xFF) != 0) goto loc_001D2629;  // 001D25A3 jnz 0x001D2629
    Push(c, c.ecx);  // 001D25A9 push ecx
    c.eax = c.esp;  // 001D25AA mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001D25AC mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 001D25B0 mov [eax], esi
    CallAt(c, 0x00196C70, 0x001D25B7);  // 001D25B2 call 0x00196C70
    c.edx = R32(c.eax);  // 001D25B7 mov edx, [eax]
    c.ecx = R32(0x8CD7DCu);  // 001D25B9 mov ecx, [0x008CD7DC]
    c.eax = c.edx;  // 001D25BF mov eax, edx
    Push(c, c.eax);  // 001D25C1 push eax
    Push(c, 0x3DCCCCCDu);  // 001D25C2 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D25C7 push 0x3F800000
    Push(c, c.ecx);  // 001D25CC push ecx
    W32(c.esp + 0x44u, c.edx);  // 001D25CD mov [esp+0x44], edx
    c.edx = R32(0x8CD8FCu);  // 001D25D1 mov edx, [0x008CD8FC]
    Push(c, c.edx);  // 001D25D7 push edx
    c.eax = c.esp + 0x28u;  // 001D25D8 lea eax, [esp+0x28]
    Push(c, c.eax);  // 001D25DC push eax
    c.ecx = c.esp + 0x48u;  // 001D25DD lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 001D25E1 push ecx
    W32(c.esp + 0x30u, 0x9B0142C5u);  // 001D25E2 mov dword ptr [esp+0x30], 0x9B0142C5
    CallAt(c, 0x0011A460, 0x001D25EF);  // 001D25EA call 0x0011A460
    c.esp = c.esp + 0x1Cu;  // 001D25EF add esp, 0x1C
    c.ecx = c.esp;  // 001D25F2 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 001D25F4 mov [esp+0x30], esp
    Push(c, 0x922E90u);  // 001D25F8 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D2602);  // 001D25FD call 0x0011D5E0
    Push(c, 0x0u);  // 001D2602 push 0x00
    c.eax = 0x9B0142C5u;  // 001D2604 mov eax, 0x9B0142C5
    Push(c, c.eax);  // 001D2609 push eax
    Push(c, c.ecx);  // 001D260A push ecx
    c.eax = c.esp;  // 001D260B mov eax, esp
    c.edx = c.esp + 0x3Cu;  // 001D260D lea edx, [esp+0x3C]
    W32(c.esp + 0x40u, c.esp);  // 001D2611 mov [esp+0x40], esp
    Push(c, c.edx);  // 001D2615 push edx
    W32(c.eax, c.esi);  // 001D2616 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D261D);  // 001D2618 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001D261D add esp, 0x14
    c.ecx = c.esp + 0x2Cu;  // 001D2620 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011D640, 0x001D2629);  // 001D2624 call 0x0011D640
loc_001D2629:
    Push(c, c.ecx);  // 001D2629 push ecx
    c.eax = c.esp;  // 001D262A mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001D262C mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 001D2630 mov [eax], esi
    CallAt(c, 0x00190070, 0x001D2637);  // 001D2632 call 0x00190070
    W32(c.eax, 0x6279A34u);  // 001D2637 mov dword ptr [eax], 0x6279A34
    c.eax = c.esp;  // 001D263D mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001D263F mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 001D2643 mov [eax], esi
    CallAt(c, 0x00196C70, 0x001D264A);  // 001D2645 call 0x00196C70
    c.eax = R32(c.eax);  // 001D264A mov eax, [eax]
    c.edx = R32(0x8CD7DCu);  // 001D264C mov edx, [0x008CD7DC]
    Push(c, 0x0u);  // 001D2652 push 0x00
    c.ecx = c.eax;  // 001D2654 mov ecx, eax
    Push(c, c.ecx);  // 001D2656 push ecx
    Push(c, 0x3DCCCCCDu);  // 001D2657 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D265C push 0x3F800000
    Push(c, c.edx);  // 001D2661 push edx
    W32(c.esp + 0x44u, c.eax);  // 001D2662 mov [esp+0x44], eax
    c.eax = R32(0x8CE214u);  // 001D2666 mov eax, [0x008CE214]
    Push(c, c.eax);  // 001D266B push eax
    Push(c, 0x9A7145F5u);  // 001D266C push 0x9A7145F5
    Push(c, c.esi);  // 001D2671 push esi
    CallAt(c, R32(0x9225E4u), 0x001D2678);  // 001D2672 call [0x009225E4]
    Push(c, 0x40800000u);  // 001D2678 push 0x40800000
    CallAt(c, R32(0x922230u), 0x001D2683);  // 001D267D call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001D2683 fadd [0x0083EBA8]
    FstpF(c, c.esp + 0x54u);  // 001D2689 fstp [esp+0x54]
    c.ecx = R32(c.esp + 0x54u);  // 001D268D mov ecx, [esp+0x54]
    Push(c, c.ecx);  // 001D2691 push ecx
    CallAt(c, 0x0011E4F0, 0x001D2697);  // 001D2692 call 0x0011E4F0
    Push(c, 0x64u);  // 001D2697 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001D269F);  // 001D2699 call [0x0092222C]
    c.edx = 0u;  // 001D269F xor edx, edx
    c.esp = c.esp + 0x30u;  // 001D26A1 add esp, 0x30
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(0x32u)) ? 1u : 0u);  // 001D26A7 setl dl
    Push(c, c.ecx);  // 001D26AA push ecx
    c.eax = c.edx;  // 001D26AB mov eax, edx
    ua = c.eax;
    c.eax = c.esp;  // 001D26AF mov eax, esp
    W32(c.eax, c.esi);  // 001D26B1 mov [eax], esi
    if (ua != 0) {  // 001D26B3 jz 0x001D27FB
        W32(c.esp + 0x34u, c.esp);  // 001D26B9 mov [esp+0x34], esp
        CallAt(c, 0x00196C70, 0x001D26C2);  // 001D26BD call 0x00196C70
        c.eax = R32(c.eax);  // 001D26C2 mov eax, [eax]
        c.edx = R32(0x8CD7DCu);  // 001D26C4 mov edx, [0x008CD7DC]
        Push(c, 0x1u);  // 001D26CA push 0x01
        c.ecx = c.eax;  // 001D26CC mov ecx, eax
        Push(c, c.ecx);  // 001D26CE push ecx
        Push(c, 0x3DCCCCCDu);  // 001D26CF push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001D26D4 push 0x3F800000
        Push(c, c.edx);  // 001D26D9 push edx
        W32(c.esp + 0x48u, c.eax);  // 001D26DA mov [esp+0x48], eax
        c.eax = R32(0x8CE1CCu);  // 001D26DE mov eax, [0x008CE1CC]
        Push(c, c.eax);  // 001D26E3 push eax
        Push(c, 0x9A7145F5u);  // 001D26E4 push 0x9A7145F5
        Push(c, c.esi);  // 001D26E9 push esi
        CallAt(c, R32(0x9225E4u), 0x001D26F0);  // 001D26EA call [0x009225E4]
        c.esp = c.esp + 0x20u;  // 001D26F0 add esp, 0x20
        c.ecx = c.esp;  // 001D26F3 mov ecx, esp
        W32(c.esp + 0x34u, c.esp);  // 001D26F5 mov [esp+0x34], esp
        Push(c, 0x922E90u);  // 001D26F9 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x001D2703);  // 001D26FE call 0x0011D5E0
        Push(c, 0x0u);  // 001D2703 push 0x00
        c.eax = 0x9A7145F5u;  // 001D2705 mov eax, 0x9A7145F5
        Push(c, c.eax);  // 001D270A push eax
        Push(c, c.ecx);  // 001D270B push ecx
        c.eax = c.esp;  // 001D270C mov eax, esp
        c.ecx = c.esp + 0x40u;  // 001D270E lea ecx, [esp+0x40]
        W32(c.esp + 0x28u, c.esp);  // 001D2712 mov [esp+0x28], esp
        Push(c, c.ecx);  // 001D2716 push ecx
        W32(c.eax, c.esi);  // 001D2717 mov [eax], esi
        CallAt(c, 0x001ADA20, 0x001D271E);  // 001D2719 call 0x001ADA20
        c.esp = c.esp + 0x14u;  // 001D271E add esp, 0x14
        c.ecx = c.esp + 0x30u;  // 001D2721 lea ecx, [esp+0x30]
        CallAt(c, 0x0011D640, 0x001D272A);  // 001D2725 call 0x0011D640
        Push(c, c.ecx);  // 001D272A push ecx
        c.eax = c.esp;  // 001D272B mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 001D272D mov [esp+0x34], esp
        W32(c.eax, c.esi);  // 001D2731 mov [eax], esi
        CallAt(c, 0x00196C70, 0x001D2738);  // 001D2733 call 0x00196C70
        c.edx = R32(c.eax);  // 001D2738 mov edx, [eax]
        c.ecx = R32(0x8CD7DCu);  // 001D273A mov ecx, [0x008CD7DC]
        Push(c, 0x1u);  // 001D2740 push 0x01
        c.eax = c.edx;  // 001D2742 mov eax, edx
        Push(c, c.eax);  // 001D2744 push eax
        Push(c, 0x3DCCCCCDu);  // 001D2745 push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001D274A push 0x3F800000
        Push(c, c.ecx);  // 001D274F push ecx
        W32(c.esp + 0x48u, c.edx);  // 001D2750 mov [esp+0x48], edx
        c.edx = R32(0x8CE184u);  // 001D2754 mov edx, [0x008CE184]
        Push(c, c.edx);  // 001D275A push edx
        Push(c, 0x9A7145F5u);  // 001D275B push 0x9A7145F5
        Push(c, c.esi);  // 001D2760 push esi
        CallAt(c, R32(0x9225E4u), 0x001D2767);  // 001D2761 call [0x009225E4]
        Push(c, 0x3F800000u);  // 001D2767 push 0x3F800000
        CallAt(c, R32(0x922230u), 0x001D2772);  // 001D276C call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001D2772 fadd [0x0083EBA8]
        FstpF(c, c.esp + 0x54u);  // 001D2778 fstp [esp+0x54]
        c.eax = R32(c.esp + 0x54u);  // 001D277C mov eax, [esp+0x54]
        Push(c, c.eax);  // 001D2780 push eax
        CallAt(c, 0x0011E4F0, 0x001D2786);  // 001D2781 call 0x0011E4F0
        c.esp = c.esp + 0x28u;  // 001D2786 add esp, 0x28
        c.eax = c.esp;  // 001D2789 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 001D278B mov [esp+0x30], esp
        W32(c.eax, c.esi);  // 001D278F mov [eax], esi
        CallAt(c, 0x00196C70, 0x001D2796);  // 001D2791 call 0x00196C70
        c.ecx = R32(c.eax);  // 001D2796 mov ecx, [eax]
        c.eax = R32(0x8CD7DCu);  // 001D2798 mov eax, [0x008CD7DC]
        Push(c, 0x1u);  // 001D279D push 0x01
        c.edx = c.ecx;  // 001D279F mov edx, ecx
        Push(c, c.edx);  // 001D27A1 push edx
        Push(c, 0x3DCCCCCDu);  // 001D27A2 push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001D27A7 push 0x3F800000
        Push(c, c.eax);  // 001D27AC push eax
        W32(c.esp + 0x44u, c.ecx);  // 001D27AD mov [esp+0x44], ecx
        c.ecx = R32(0x8CE13Cu);  // 001D27B1 mov ecx, [0x008CE13C]
        Push(c, c.ecx);  // 001D27B7 push ecx
        Push(c, 0x9A7145F5u);  // 001D27B8 push 0x9A7145F5
        Push(c, c.esi);  // 001D27BD push esi
        CallAt(c, R32(0x9225E4u), 0x001D27C4);  // 001D27BE call [0x009225E4]
        c.esp = c.esp + 0x20u;  // 001D27C4 add esp, 0x20
        c.ecx = c.esp;  // 001D27C7 mov ecx, esp
        W32(c.esp + 0x30u, c.esp);  // 001D27C9 mov [esp+0x30], esp
        Push(c, 0x922E90u);  // 001D27CD push 0x922E90
        CallAt(c, 0x0011D5E0, 0x001D27D7);  // 001D27D2 call 0x0011D5E0
        Push(c, 0x0u);  // 001D27D7 push 0x00
        c.eax = 0x9A7145F5u;  // 001D27D9 mov eax, 0x9A7145F5
        Push(c, c.eax);  // 001D27DE push eax
        Push(c, c.ecx);  // 001D27DF push ecx
        c.eax = c.esp;  // 001D27E0 mov eax, esp
        c.edx = c.esp + 0x3Cu;  // 001D27E2 lea edx, [esp+0x3C]
        W32(c.esp + 0x40u, c.esp);  // 001D27E6 mov [esp+0x40], esp
        Push(c, c.edx);  // 001D27EA push edx
        W32(c.eax, c.esi);  // 001D27EB mov [eax], esi
        CallAt(c, 0x001ADA20, 0x001D27F2);  // 001D27ED call 0x001ADA20
        c.ecx = c.esp + 0x40u;  // 001D27F2 lea ecx, [esp+0x40]
        goto loc_001D2A58;  // 001D27F6 jmp 0x001D2A58
    }
    W32(c.esp + 0x30u, c.esp);  // 001D27FB mov [esp+0x30], esp
    CallAt(c, 0x00196C70, 0x001D2804);  // 001D27FF call 0x00196C70
    c.eax = R32(c.eax);  // 001D2804 mov eax, [eax]
    c.edx = R32(0x8CD7DCu);  // 001D2806 mov edx, [0x008CD7DC]
    Push(c, 0x1u);  // 001D280C push 0x01
    c.ecx = c.eax;  // 001D280E mov ecx, eax
    Push(c, c.ecx);  // 001D2810 push ecx
    Push(c, 0x3DCCCCCDu);  // 001D2811 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D2816 push 0x3F800000
    Push(c, c.edx);  // 001D281B push edx
    W32(c.esp + 0x44u, c.eax);  // 001D281C mov [esp+0x44], eax
    c.eax = R32(0x8CE22Cu);  // 001D2820 mov eax, [0x008CE22C]
    Push(c, c.eax);  // 001D2825 push eax
    Push(c, 0x9A7145F5u);  // 001D2826 push 0x9A7145F5
    Push(c, c.esi);  // 001D282B push esi
    CallAt(c, R32(0x9225E4u), 0x001D2832);  // 001D282C call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 001D2832 add esp, 0x20
    c.ecx = c.esp;  // 001D2835 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 001D2837 mov [esp+0x30], esp
    Push(c, 0x922E90u);  // 001D283B push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D2845);  // 001D2840 call 0x0011D5E0
    Push(c, 0x0u);  // 001D2845 push 0x00
    c.eax = 0x9A7145F5u;  // 001D2847 mov eax, 0x9A7145F5
    Push(c, c.eax);  // 001D284C push eax
    Push(c, c.ecx);  // 001D284D push ecx
    c.eax = c.esp;  // 001D284E mov eax, esp
    c.ecx = c.esp + 0x3Cu;  // 001D2850 lea ecx, [esp+0x3C]
    W32(c.esp + 0x40u, c.esp);  // 001D2854 mov [esp+0x40], esp
    Push(c, c.ecx);  // 001D2858 push ecx
    W32(c.eax, c.esi);  // 001D2859 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D2860);  // 001D285B call 0x001ADA20
    c.ecx = c.esp + 0x40u;  // 001D2860 lea ecx, [esp+0x40]
    goto loc_001D2A58;  // 001D2864 jmp 0x001D2A58
loc_001D2869:
    Push(c, 0x83ADFCu);  // 001D2869 push 0x83ADFC
    c.ecx = c.esp + 0x14u;  // 001D286E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x001D2877);  // 001D2872 call 0x0011EB50
    x87_push(c, double(F(c.esp + 0x30u)));  // 001D2877 fld [esp+0x30]
    { uint32_t ea = (uint32_t)(0x83EB64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001D287B fsub [0x0083EB64]
    Push(c, 0x0u);  // 001D2881 push 0x00
    c.eax = c.esp + 0x14u;  // 001D2883 lea eax, [esp+0x14]
    W32(c.esp + 0x28u, 0x2u);  // 001D2887 mov dword ptr [esp+0x28], 0x02
    FstpF(c, c.esp + 0x34u);  // 001D288F fstp [esp+0x34]
    c.edx = R32(c.esp + 0x34u);  // 001D2893 mov edx, [esp+0x34]
    Push(c, c.edx);  // 001D2897 push edx
    Push(c, c.eax);  // 001D2898 push eax
    Push(c, c.esi);  // 001D2899 push esi
    CallAt(c, R32(0x922740u), 0x001D28A0);  // 001D289A call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001D28A0 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 001D28A3 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 001D28A7 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001D28B4);  // 001D28AF call 0x0011D640
    Push(c, c.ecx);  // 001D28B4 push ecx
    c.eax = c.esp;  // 001D28B5 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001D28B7 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 001D28BB mov [eax], esi
    CallAt(c, 0x00190070, 0x001D28C2);  // 001D28BD call 0x00190070
    c.ecx = R32(c.eax);  // 001D28C2 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001D28C4 add esp, 0x04
    if (c.ecx == 0xC028584Cu) {  // 001D28CD jnz 0x001D28D7
        if ((c.ebx & 0xFF) == 0) goto loc_001D2964;  // 001D28D1 jz 0x001D2964
    }
    Push(c, c.ecx);  // 001D28D7 push ecx
    c.eax = c.esp;  // 001D28D8 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001D28DA mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 001D28DE mov [eax], esi
    CallAt(c, 0x00196C70, 0x001D28E5);  // 001D28E0 call 0x00196C70
    c.ecx = R32(c.eax);  // 001D28E5 mov ecx, [eax]
    c.eax = R32(0x8CD7DCu);  // 001D28E7 mov eax, [0x008CD7DC]
    Push(c, 0x1u);  // 001D28EC push 0x01
    c.edx = c.ecx;  // 001D28EE mov edx, ecx
    Push(c, c.edx);  // 001D28F0 push edx
    Push(c, 0x3DCCCCCDu);  // 001D28F1 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D28F6 push 0x3F800000
    Push(c, c.eax);  // 001D28FB push eax
    W32(c.esp + 0x48u, c.ecx);  // 001D28FC mov [esp+0x48], ecx
    c.ecx = R32(0x8CD8E4u);  // 001D2900 mov ecx, [0x008CD8E4]
    Push(c, c.ecx);  // 001D2906 push ecx
    Push(c, 0x9B0142C5u);  // 001D2907 push 0x9B0142C5
    Push(c, c.esi);  // 001D290C push esi
    CallAt(c, R32(0x9225E4u), 0x001D2913);  // 001D290D call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 001D2913 add esp, 0x20
    c.ecx = c.esp;  // 001D2916 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001D2918 mov [esp+0x34], esp
    Push(c, 0x922E90u);  // 001D291C push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D2926);  // 001D2921 call 0x0011D5E0
    Push(c, 0x0u);  // 001D2926 push 0x00
    c.eax = 0x9B0142C5u;  // 001D2928 mov eax, 0x9B0142C5
    Push(c, c.eax);  // 001D292D push eax
    Push(c, c.ecx);  // 001D292E push ecx
    c.eax = c.esp;  // 001D292F mov eax, esp
    c.edx = c.esp + 0x40u;  // 001D2931 lea edx, [esp+0x40]
    W32(c.esp + 0x28u, c.esp);  // 001D2935 mov [esp+0x28], esp
    Push(c, c.edx);  // 001D2939 push edx
    W32(c.eax, c.esi);  // 001D293A mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D2941);  // 001D293C call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001D2941 add esp, 0x14
    c.ecx = c.esp + 0x30u;  // 001D2944 lea ecx, [esp+0x30]
    CallAt(c, 0x0011D640, 0x001D294D);  // 001D2948 call 0x0011D640
    Push(c, c.ecx);  // 001D294D push ecx
    c.eax = c.esp;  // 001D294E mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001D2950 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 001D2954 mov [eax], esi
    CallAt(c, 0x00190070, 0x001D295B);  // 001D2956 call 0x00190070
    c.esp = c.esp + 0x4u;  // 001D295B add esp, 0x04
    W32(c.eax, 0xC028584Cu);  // 001D295E mov dword ptr [eax], 0xC028584C
loc_001D2964:
    Push(c, 0x64u);  // 001D2964 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001D296C);  // 001D2966 call [0x0092222C]
    c.ecx = 0u;  // 001D296C xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 001D296E add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x3Cu)) ? 1u : 0u);  // 001D2974 setl cl
    if (c.ecx != 0) {  // 001D2979 jz 0x001D29BC
        Push(c, c.ecx);  // 001D297B push ecx
        c.eax = c.esp;  // 001D297C mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 001D297E mov [esp+0x30], esp
        W32(c.eax, c.esi);  // 001D2982 mov [eax], esi
        CallAt(c, 0x00196C70, 0x001D2989);  // 001D2984 call 0x00196C70
        c.eax = R32(c.eax);  // 001D2989 mov eax, [eax]
        c.edx = R32(0x8CD7DCu);  // 001D298B mov edx, [0x008CD7DC]
        Push(c, 0x1u);  // 001D2991 push 0x01
        c.ecx = c.eax;  // 001D2993 mov ecx, eax
        Push(c, c.ecx);  // 001D2995 push ecx
        Push(c, 0x3DCCCCCDu);  // 001D2996 push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001D299B push 0x3F800000
        Push(c, c.edx);  // 001D29A0 push edx
        W32(c.esp + 0x44u, c.eax);  // 001D29A1 mov [esp+0x44], eax
        c.eax = R32(0x8CD92Cu);  // 001D29A5 mov eax, [0x008CD92C]
        Push(c, c.eax);  // 001D29AA push eax
        Push(c, 0x9A7145F5u);  // 001D29AB push 0x9A7145F5
        Push(c, c.esi);  // 001D29B0 push esi
        CallAt(c, R32(0x9225E4u), 0x001D29B7);  // 001D29B1 call [0x009225E4]
        c.esp = c.esp + 0x24u;  // 001D29B7 add esp, 0x24
        goto loc_001D2A28;  // 001D29BA jmp 0x001D2A28
    }
    c.ecx = 0u;  // 001D29BC xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x5Au)) ? 1u : 0u);  // 001D29C1 setl cl
    c.eax = c.ecx;  // 001D29C4 mov eax, ecx
    Push(c, c.ecx);  // 001D29C6 push ecx
    ua = c.eax;
    c.eax = c.esp;  // 001D29C9 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001D29CB mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 001D29CF mov [eax], esi
    if (ua != 0) {  // 001D29D1 jz 0x001D29E6
        CallAt(c, 0x00196C70, 0x001D29D8);  // 001D29D3 call 0x00196C70
        c.edx = R32(c.eax);  // 001D29D8 mov edx, [eax]
        W32(c.esp + 0x34u, c.edx);  // 001D29DA mov [esp+0x34], edx
        c.edx = R32(0x8CD8CCu);  // 001D29DE mov edx, [0x008CD8CC]
        goto loc_001D29F7;  // 001D29E4 jmp 0x001D29F7
    }
    CallAt(c, 0x00196C70, 0x001D29EB);  // 001D29E6 call 0x00196C70
    c.edx = R32(c.eax);  // 001D29EB mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 001D29ED mov [esp+0x34], edx
    c.edx = R32(0x8CD914u);  // 001D29F1 mov edx, [0x008CD914]
loc_001D29F7:
    c.eax = R32(c.esp + 0x34u);  // 001D29F7 mov eax, [esp+0x34]
    c.ecx = R32(0x8CD7DCu);  // 001D29FB mov ecx, [0x008CD7DC]
    Push(c, c.eax);  // 001D2A01 push eax
    Push(c, 0x3DCCCCCDu);  // 001D2A02 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D2A07 push 0x3F800000
    Push(c, c.ecx);  // 001D2A0C push ecx
    Push(c, c.edx);  // 001D2A0D push edx
    c.eax = c.esp + 0x28u;  // 001D2A0E lea eax, [esp+0x28]
    c.ecx = c.esp + 0x44u;  // 001D2A12 lea ecx, [esp+0x44]
    Push(c, c.eax);  // 001D2A16 push eax
    Push(c, c.ecx);  // 001D2A17 push ecx
    W32(c.esp + 0x30u, 0x9A7145F5u);  // 001D2A18 mov dword ptr [esp+0x30], 0x9A7145F5
    CallAt(c, 0x0011A460, 0x001D2A25);  // 001D2A20 call 0x0011A460
    c.esp = c.esp + 0x20u;  // 001D2A25 add esp, 0x20
loc_001D2A28:
    Push(c, c.ecx);  // 001D2A28 push ecx
    c.ecx = c.esp;  // 001D2A29 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 001D2A2B mov [esp+0x30], esp
    Push(c, 0x922E90u);  // 001D2A2F push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D2A39);  // 001D2A34 call 0x0011D5E0
    Push(c, 0x0u);  // 001D2A39 push 0x00
    c.eax = 0x9A7145F5u;  // 001D2A3B mov eax, 0x9A7145F5
    Push(c, c.eax);  // 001D2A40 push eax
    Push(c, c.ecx);  // 001D2A41 push ecx
    c.eax = c.esp;  // 001D2A42 mov eax, esp
    c.edx = c.esp + 0x24u;  // 001D2A44 lea edx, [esp+0x24]
    W32(c.esp + 0x3Cu, c.esp);  // 001D2A48 mov [esp+0x3C], esp
    Push(c, c.edx);  // 001D2A4C push edx
    W32(c.eax, c.esi);  // 001D2A4D mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D2A54);  // 001D2A4F call 0x001ADA20
    c.ecx = c.esp + 0x28u;  // 001D2A54 lea ecx, [esp+0x28]
loc_001D2A58:
    c.esp = c.esp + 0x14u;  // 001D2A58 add esp, 0x14
    CallAt(c, 0x0011D640, 0x001D2A60);  // 001D2A5B call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 001D2A60 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 001D2A64 pop edi
    c.esi = Pop(c);  // 001D2A65 pop esi
    W32(c.fs_base, c.ecx);  // 001D2A66 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001D2A6D pop ebx
    c.esp = c.esp + 0x1Cu;  // 001D2A6E add esp, 0x1C
    return Ret(c);  // 001D2A71 ret
}

// BroScr_MeleeCharge (001CDB60): (an actor) can he and does he charge: the enemy near enough, on the same height and to be reached; then the run at him with its anim until he is in reach, given up after a time or when he goes away
void BroScr_MeleeCharge(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xF8u;  // 001CDB60 sub esp, 0xF8
    Push(c, c.ebx);  // 001CDB66 push ebx
    Push(c, c.ebp);  // 001CDB67 push ebp
    Push(c, c.esi);  // 001CDB68 push esi
    c.esi = R32(c.esp + 0x10Cu);  // 001CDB69 mov esi, [esp+0x10C]
    Push(c, c.edi);  // 001CDB70 push edi
    c.eax = c.esp + 0x24u;  // 001CDB71 lea eax, [esp+0x24]
    Push(c, c.esi);  // 001CDB75 push esi
    Push(c, c.eax);  // 001CDB76 push eax
    CallAt(c, R32(0x922E00u), 0x001CDB7D);  // 001CDB77 call [0x00922E00]
    c.eax = R32(c.eax);  // 001CDB7D mov eax, [eax]
    Push(c, c.eax);  // 001CDB7F push eax
    CallAt(c, R32(0x922210u), 0x001CDB86);  // 001CDB80 call [0x00922210]
    c.esp = c.esp + 0xCu;  // 001CDB86 add esp, 0x0C
    if (c.eax == 0) goto loc_001CDD3E;  // 001CDB8B jz 0x001CDD3E
    Push(c, c.esi);  // 001CDB91 push esi
    CallAt(c, R32(0x922DC0u), 0x001CDB98);  // 001CDB92 call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001CDB98 add esp, 0x04
    if (c.eax != 0x70B89A4u) goto loc_001CDD3E;  // 001CDBA0 jnz 0x001CDD3E
    c.ecx = c.esp + 0x24u;  // 001CDBA6 lea ecx, [esp+0x24]
    Push(c, c.esi);  // 001CDBAA push esi
    Push(c, c.ecx);  // 001CDBAB push ecx
    CallAt(c, R32(0x922E00u), 0x001CDBB2);  // 001CDBAC call [0x00922E00]
    c.eax = R32(c.eax);  // 001CDBB2 mov eax, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 001CDBB4 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x54u;  // 001CDBBC lea edx, [esp+0x54]
    Push(c, c.edx);  // 001CDBC0 push edx
    Push(c, c.eax);  // 001CDBC1 push eax
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 001CDBC2 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 001CDBC8 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 001CDBCE movss [esp+0x64], xmm0
    CallAt(c, R32(0x922524u), 0x001CDBDA);  // 001CDBD4 call [0x00922524]
    c.eax = R32(c.esp + 0x5Cu);  // 001CDBDA mov eax, [esp+0x5C]
    LoadSS(c, 0, R32(0x922EB8u));  // 001CDBDE movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x60u);  // 001CDBE6 mov ecx, [esp+0x60]
    c.edx = R32(c.esp + 0x64u);  // 001CDBEA mov edx, [esp+0x64]
    W32(c.esp + 0x38u, c.eax);  // 001CDBEE mov [esp+0x38], eax
    c.eax = c.esp + 0xD4u;  // 001CDBF2 lea eax, [esp+0xD4]
    Push(c, c.esi);  // 001CDBF9 push esi
    Push(c, c.eax);  // 001CDBFA push eax
    W32(c.esp + 0x44u, c.ecx);  // 001CDBFB mov [esp+0x44], ecx
    W32(c.esp + 0x48u, c.edx);  // 001CDBFF mov [esp+0x48], edx
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 001CDC03 movss [esp+0x94], xmm0
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 001CDC0C movss [esp+0x98], xmm0
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 001CDC15 movss [esp+0x9C], xmm0
    CallAt(c, R32(0x922B20u), 0x001CDC24);  // 001CDC1E call [0x00922B20]
    c.ecx = R32(c.eax);  // 001CDC24 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001CDC26 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001CDC29 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.eax);  // 001CDC2C mov [esp+0x38], eax
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 001CDC30 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x48u);  // 001CDC36 subss xmm0, [esp+0x48]
    W32(c.esp + 0x30u, c.ecx);  // 001CDC3C mov [esp+0x30], ecx
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 001CDC40 movss xmm2, dword ptr [esp+0x30]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x40u);  // 001CDC46 subss xmm2, [esp+0x40]
    W32(c.esp + 0x34u, c.edx);  // 001CDC4C mov [esp+0x34], edx
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 001CDC50 movss xmm1, dword ptr [esp+0x34]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x44u);  // 001CDC56 subss xmm1, [esp+0x44]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 001CDC5C movss [esp+0x38], xmm0
    c.eax = R32(c.esp + 0x38u);  // 001CDC62 mov eax, [esp+0x38]
    c.esp = c.esp + 0x14u;  // 001CDC66 add esp, 0x14
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 001CDC69 movss [esp+0x1C], xmm2
    c.ecx = R32(c.esp + 0x1Cu);  // 001CDC6F mov ecx, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 001CDC73 movss [esp+0x20], xmm1
    c.edx = R32(c.esp + 0x20u);  // 001CDC79 mov edx, [esp+0x20]
    W32(c.esp + 0x88u, c.eax);  // 001CDC7D mov [esp+0x88], eax
    c.eax = c.esp;  // 001CDC84 mov eax, esp
    W32(c.esp + 0x80u, c.ecx);  // 001CDC86 mov [esp+0x80], ecx
    W32(c.esp + 0x84u, c.edx);  // 001CDC8D mov [esp+0x84], edx
    W32(c.esp + 0x28u, c.esp);  // 001CDC94 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001CDC98 mov [eax], esi
    CallAt(c, 0x00197650, 0x001CDC9F);  // 001CDC9A call 0x00197650
    c.ecx = c.esp + 0x80u;  // 001CDC9F lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 001CDCA6 push ecx
    c.edi = c.eax;  // 001CDCA7 mov edi, eax
    CallAt(c, R32(0x922274u), 0x001CDCAF);  // 001CDCA9 call [0x00922274]
    c.esp = c.esp + 0x4u;  // 001CDCAF add esp, 0x04
    c.eax = c.esp;  // 001CDCB2 mov eax, esp
    FstpF(c, c.edi);  // 001CDCB4 fstp [edi]
    W32(c.esp + 0x28u, c.esp);  // 001CDCB6 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001CDCBA mov [eax], esi
    CallAt(c, 0x00197650, 0x001CDCC1);  // 001CDCBC call 0x00197650
    c.edx = R32(0x922EFCu);  // 001CDCC1 mov edx, [0x00922EFC]
    LoadSS(c, 0, R32(c.eax));  // 001CDCC7 movss xmm0, dword ptr [eax]
    LoadSS(c, 1, R32(c.edx + 0x9Cu));  // 001CDCCB movss xmm1, dword ptr [edx+0x9C]
    c.esp = c.esp + 0x4u;  // 001CDCD3 add esp, 0x04
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) {  // 001CDCD9 jb 0x001CDCF0
        c.eax = R32(c.esp + 0x10Cu);  // 001CDCDB mov eax, [esp+0x10C]
        W8(c.eax, uint8_t(0x1u));  // 001CDCE2 mov byte ptr [eax], 0x01
        c.edi = Pop(c);  // 001CDCE5 pop edi
        c.esi = Pop(c);  // 001CDCE6 pop esi
        c.ebp = Pop(c);  // 001CDCE7 pop ebp
        c.ebx = Pop(c);  // 001CDCE8 pop ebx
        c.esp = c.esp + 0xF8u;  // 001CDCE9 add esp, 0xF8
        return Ret(c);  // 001CDCEF ret
    }
    Push(c, c.ecx);  // 001CDCF0 push ecx
    c.eax = c.esp;  // 001CDCF1 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001CDCF3 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001CDCF7 mov [eax], esi
    CallAt(c, 0x00197650, 0x001CDCFE);  // 001CDCF9 call 0x00197650
    c.ecx = R32(0x922EFCu);  // 001CDCFE mov ecx, [0x00922EFC]
    c.eax = R32(c.eax);  // 001CDD04 mov eax, [eax]
    c.edx = R32(c.ecx + 0x118u);  // 001CDD06 mov edx, [ecx+0x118]
    W32(c.esp + 0x38u, c.eax);  // 001CDD0C mov [esp+0x38], eax
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 001CDD10 movss xmm0, dword ptr [esp+0x38]
    c.esp = c.esp + 0x4u;  // 001CDD16 add esp, 0x04
    W32(c.esp + 0x48u, c.edx);  // 001CDD19 mov [esp+0x48], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x48u)) {  // 001CDD22 jbe 0x001CDD2B
        c.eax = 0x1u;  // 001CDD24 mov eax, 0x01
        goto loc_001CDD2D;  // 001CDD29 jmp 0x001CDD2D
    }
    c.eax = 0u;  // 001CDD2B xor eax, eax
loc_001CDD2D:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001CDD2D cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001CDD38 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001CDD53;  // 001CDD3C jnp 0x001CDD53
loc_001CDD3E:
    c.eax = R32(c.esp + 0x10Cu);  // 001CDD3E mov eax, [esp+0x10C]
    W8(c.eax, uint8_t(0x0u));  // 001CDD45 mov byte ptr [eax], 0x00
    c.edi = Pop(c);  // 001CDD48 pop edi
    c.esi = Pop(c);  // 001CDD49 pop esi
    c.ebp = Pop(c);  // 001CDD4A pop ebp
    c.ebx = Pop(c);  // 001CDD4B pop ebx
    c.esp = c.esp + 0xF8u;  // 001CDD4C add esp, 0xF8
    return Ret(c);  // 001CDD52 ret
loc_001CDD53:
    Push(c, c.ecx);  // 001CDD53 push ecx
    W32(c.esp + 0x28u, c.esp);  // 001CDD54 mov [esp+0x28], esp
    c.edi = c.esp;  // 001CDD58 mov edi, esp
    c.ecx = c.esp + 0x28u;  // 001CDD5A lea ecx, [esp+0x28]
    Push(c, c.esi);  // 001CDD5E push esi
    Push(c, c.ecx);  // 001CDD5F push ecx
    CallAt(c, R32(0x922E00u), 0x001CDD66);  // 001CDD60 call [0x00922E00]
    c.edx = R32(c.eax);  // 001CDD66 mov edx, [eax]
    c.esp = c.esp + 0x4u;  // 001CDD68 add esp, 0x04
    c.eax = c.esp;  // 001CDD6B mov eax, esp
    W32(c.edi, c.edx);  // 001CDD6D mov [edi], edx
    W32(c.eax, c.esi);  // 001CDD6F mov [eax], esi
    c.eax = c.esp + 0x3Cu;  // 001CDD71 lea eax, [esp+0x3C]
    W32(c.esp + 0x18u, c.esp);  // 001CDD75 mov [esp+0x18], esp
    Push(c, c.eax);  // 001CDD79 push eax
    CallAt(c, 0x001B2C80, 0x001CDD7F);  // 001CDD7A call 0x001B2C80
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x40u)));  // 001CDD7F mov al, byte ptr [esp+0x40]
    c.esp = c.esp + 0xCu;  // 001CDD83 add esp, 0x0C
    if ((c.eax & 0xFF) == 0) goto loc_001CE65A;  // 001CDD88 jz 0x001CE65A
    Push(c, c.ecx);  // 001CDD8E push ecx
    c.eax = c.esp;  // 001CDD8F mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001CDD91 mov [esp+0x28], esp
    Push(c, 0x1BFE70u);  // 001CDD95 push 0x1BFE70
    Push(c, 0x0u);  // 001CDD9A push 0x00
    Push(c, 0x0u);  // 001CDD9C push 0x00
    Push(c, 0x0u);  // 001CDD9E push 0x00
    Push(c, 0x0u);  // 001CDDA0 push 0x00
    W32(c.eax, c.esi);  // 001CDDA2 mov [eax], esi
    CallAt(c, 0x0011B4D0, 0x001CDDA9);  // 001CDDA4 call 0x0011B4D0
    c.ecx = R32(0x8CE9D0u);  // 001CDDA9 mov ecx, [0x008CE9D0]
    LoadSS(c, 0, R32(0x922EB8u));  // 001CDDAF movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x3F800000u);  // 001CDDB7 push 0x3F800000
    Push(c, 0x0u);  // 001CDDBC push 0x00
    Push(c, c.ecx);  // 001CDDBE push ecx
    c.edx = c.esp + 0xE8u;  // 001CDDBF lea edx, [esp+0xE8]
    Push(c, c.edx);  // 001CDDC6 push edx
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 001CDDC7 movss [esp+0xEC], xmm0
    W32(c.esp + 0xF0u, c.xmm[0].u[0]);  // 001CDDD0 movss [esp+0xF0], xmm0
    W32(c.esp + 0xF4u, c.xmm[0].u[0]);  // 001CDDD9 movss [esp+0xF4], xmm0
    CallAt(c, R32(0x922408u), 0x001CDDE8);  // 001CDDE2 call [0x00922408]
    LoadSS(c, 0, R32(0x83ECA0u));  // 001CDDE8 movss xmm0, dword ptr [0x0083ECA0]
    c.esp = c.esp + 0x24u;  // 001CDDF0 add esp, 0x24
    c.eax = c.esp;  // 001CDDF3 mov eax, esp
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 001CDDF5 movss [esp+0x14], xmm0
    W32(c.esp + 0x28u, c.esp);  // 001CDDFB mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001CDDFF mov [eax], esi
    CallAt(c, 0x00197650, 0x001CDE06);  // 001CDE01 call 0x00197650
    c.eax = R32(c.eax);  // 001CDE06 mov eax, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 001CDE08 movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x4u;  // 001CDE10 add esp, 0x04
    c.ecx = c.esp + 0x3Cu;  // 001CDE13 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 001CDE17 push ecx
    c.ecx = c.esp + 0x114u;  // 001CDE18 lea ecx, [esp+0x114]
    W32(c.esp + 0x4Cu, c.eax);  // 001CDE1F mov [esp+0x4C], eax
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 001CDE23 movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 001CDE29 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 001CDE2F movss [esp+0x70], xmm0
    CallAt(c, 0x00119DA0, 0x001CDE3A);  // 001CDE35 call 0x00119DA0
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 001CDE3A movss xmm2, dword ptr [esp+0x28]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax);  // 001CDE40 subss xmm2, [eax]
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 001CDE44 movss xmm1, dword ptr [esp+0x2C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x4u);  // 001CDE4A subss xmm1, [eax+0x04]
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 001CDE4F movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x8u);  // 001CDE55 subss xmm0, [eax+0x08]
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 001CDE5A movss [esp+0x18], xmm2
    c.edx = R32(c.esp + 0x18u);  // 001CDE60 mov edx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 001CDE64 movss [esp+0x1C], xmm1
    c.eax = R32(c.esp + 0x1Cu);  // 001CDE6A mov eax, [esp+0x1C]
    W32(c.esp + 0x64u, c.edx);  // 001CDE6E mov [esp+0x64], edx
    c.edx = c.esp + 0x64u;  // 001CDE72 lea edx, [esp+0x64]
    W32(c.esp + 0x68u, c.eax);  // 001CDE76 mov [esp+0x68], eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 001CDE7A movss [esp+0x20], xmm0
    c.ecx = R32(c.esp + 0x20u);  // 001CDE80 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 001CDE84 push edx
    c.eax = c.esp + 0x40u;  // 001CDE85 lea eax, [esp+0x40]
    Push(c, c.eax);  // 001CDE89 push eax
    W32(c.esp + 0x74u, c.ecx);  // 001CDE8A mov [esp+0x74], ecx
    CallAt(c, 0x0011B340, 0x001CDE93);  // 001CDE8E call 0x0011B340
    c.ecx = R32(c.eax);  // 001CDE93 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001CDE95 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001CDE98 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x83EEACu));  // 001CDE9B movss xmm0, dword ptr [0x0083EEAC]
    LoadSS(c, 5, R32(c.esp + 0x38u));  // 001CDEA3 movss xmm5, dword ptr [esp+0x38]
    W32(c.esp + 0x68u, c.eax);  // 001CDEA9 mov [esp+0x68], eax
    LoadSS(c, 1, R32(c.esp + 0x68u));  // 001CDEAD movss xmm1, dword ptr [esp+0x68]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 001CDEB3 mulss xmm1, xmm0
    W32(c.esp + 0x64u, c.edx);  // 001CDEB7 mov [esp+0x64], edx
    LoadSS(c, 2, R32(c.esp + 0x64u));  // 001CDEBB movss xmm2, dword ptr [esp+0x64]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 001CDEC1 mulss xmm2, xmm0
    c.xmm[4] = c.xmm[5];  // 001CDEC5 movaps xmm4, xmm5
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 001CDEC8 subss xmm4, xmm1
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 001CDECC movss xmm1, dword ptr [esp+0x34]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 001CDED2 subss xmm1, xmm2
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 001CDED6 movss xmm2, dword ptr [esp+0x30]
    W32(c.esp + 0x60u, c.ecx);  // 001CDEDC mov [esp+0x60], ecx
    LoadSS(c, 3, R32(c.esp + 0x60u));  // 001CDEE0 movss xmm3, dword ptr [esp+0x60]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 001CDEE6 mulss xmm3, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 001CDEEA subss xmm2, xmm3
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 001CDEEE movss [esp+0x20], xmm2
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 001CDEF4 movss [esp+0x24], xmm1
    c.ecx = R32(c.esp + 0x20u);  // 001CDEFA mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 001CDEFE mov edx, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[4].u[0]);  // 001CDF02 movss [esp+0x28], xmm4
    c.eax = R32(c.esp + 0x28u);  // 001CDF08 mov eax, [esp+0x28]
    W32(c.esp + 0x5Cu, c.eax);  // 001CDF0C mov [esp+0x5C], eax
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 001CDF10 addss xmm5, xmm0
    Push(c, c.esi);  // 001CDF14 push esi
    W32(c.esp + 0x58u, c.ecx);  // 001CDF15 mov [esp+0x58], ecx
    W32(c.esp + 0x5Cu, c.edx);  // 001CDF19 mov [esp+0x5C], edx
    W32(c.esp + 0x60u, c.xmm[5].u[0]);  // 001CDF1D movss [esp+0x60], xmm5
    CallAt(c, R32(0x922DF0u), 0x001CDF29);  // 001CDF23 call [0x00922DF0]
    FstpF(c, c.esp + 0x44u);  // 001CDF29 fstp [esp+0x44]
    LoadSS(c, 0, R32(0x7E5BF4u));  // 001CDF2D movss xmm0, dword ptr [0x007E5BF4]
    c.esp = c.esp + 0xCu;  // 001CDF35 add esp, 0x0C
    c.ecx = c.esp + 0x34u;  // 001CDF38 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 001CDF3C push ecx
    c.ecx = c.esp + 0x114u;  // 001CDF3D lea ecx, [esp+0x114]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 001CDF44 movss [esp+0x38], xmm0
    CallAt(c, 0x0011A290, 0x001CDF4F);  // 001CDF4A call 0x0011A290
    c.edx = c.esp + 0x4Cu;  // 001CDF4F lea edx, [esp+0x4C]
    Push(c, c.edx);  // 001CDF53 push edx
    Push(c, c.esi);  // 001CDF54 push esi
    CallAt(c, R32(0x9226F4u), 0x001CDF5B);  // 001CDF55 call [0x009226F4]
    c.eax = (c.eax & 0xFF);  // 001CDF5B movzx eax, al
    c.esp = c.esp + 0x8u;  // 001CDF5E add esp, 0x08
    ua = c.eax;
    c.eax = R32(c.esp + 0x38u);  // 001CDF63 mov eax, [esp+0x38]
    c.ecx = c.esp + 0x38u;  // 001CDF67 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 001CDF6B push ecx
    c.ecx = c.esp + 0x114u;  // 001CDF6C lea ecx, [esp+0x114]
    W8(c.esp + 0x38u, uint8_t((ua != 0) ? 1u : 0u));  // 001CDF73 setnz byte ptr [esp+0x38]
    W32(c.esp + 0x3Cu, c.eax);  // 001CDF78 mov [esp+0x3C], eax
    CallAt(c, 0x0011A290, 0x001CDF81);  // 001CDF7C call 0x0011A290
    c.ebp = R32(c.esp + 0x10u);  // 001CDF81 mov ebp, [esp+0x10]
    SetLow8(c.ebx, 0x1u);  // 001CDF85 mov bl, 0x01
    goto loc_001CDF90;  // 001CDF87 jmp 0x001CDF90
loc_001CDF90:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x34u)));  // 001CDF90 mov al, byte ptr [esp+0x34]
    if ((c.eax & 0xFF) == 0) goto loc_001CE4EB;  // 001CDF96 jz 0x001CE4EB
    Push(c, c.ecx);  // 001CDF9C push ecx
    c.eax = c.esp;  // 001CDF9D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001CDF9F mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001CDFA3 mov [eax], esi
    CallAt(c, 0x00197650, 0x001CDFAA);  // 001CDFA5 call 0x00197650
    c.edx = R32(0x922EFCu);  // 001CDFAA mov edx, [0x00922EFC]
    LoadSS(c, 0, R32(c.eax));  // 001CDFB0 movss xmm0, dword ptr [eax]
    LoadSS(c, 1, R32(c.edx + 0x118u));  // 001CDFB4 movss xmm1, dword ptr [edx+0x118]
    c.esp = c.esp + 0x4u;  // 001CDFBC add esp, 0x04
    if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_001CE4EB;  // 001CDFC2 jb 0x001CE4EB
    Push(c, c.ecx);  // 001CDFC8 push ecx
    c.eax = c.esp;  // 001CDFC9 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001CDFCB mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001CDFCF mov [eax], esi
    CallAt(c, 0x00197650, 0x001CDFD6);  // 001CDFD1 call 0x00197650
    c.ecx = R32(0x922EFCu);  // 001CDFD6 mov ecx, [0x00922EFC]
    c.edx = R32(c.eax);  // 001CDFDC mov edx, [eax]
    c.ecx = R32(c.ecx + 0x9Cu);  // 001CDFDE mov ecx, [ecx+0x9C]
    W32(c.esp + 0x14u, c.edx);  // 001CDFE4 mov [esp+0x14], edx
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 001CDFE8 movss xmm0, dword ptr [esp+0x14]
    c.esp = c.esp + 0x4u;  // 001CDFEE add esp, 0x04
    W32(c.esp + 0x38u, c.ecx);  // 001CDFF1 mov [esp+0x38], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x38u)) {  // 001CDFFA jbe 0x001CE003
        c.eax = 0x1u;  // 001CDFFC mov eax, 0x01
        goto loc_001CE005;  // 001CE001 jmp 0x001CE005
    }
    c.eax = 0u;  // 001CE003 xor eax, eax
loc_001CE005:
    c.xmm[1] = X86Xmm{};  // 001CE005 xorps xmm1, xmm1
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001CE008 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 001CE00F lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001CE4EB;  // 001CE013 jnp 0x001CE4EB
    c.eax = R32(c.esp + 0x48u);  // 001CE019 mov eax, [esp+0x48]
    W32(c.esp + 0x10u, c.eax);  // 001CE01D mov [esp+0x10], eax
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 001CE021 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x38u, c.ecx);  // 001CE027 mov [esp+0x38], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x38u)) {  // 001CE030 jbe 0x001CE039
        c.eax = 0x1u;  // 001CE032 mov eax, 0x01
        goto loc_001CE03B;  // 001CE037 jmp 0x001CE03B
    }
    c.eax = 0u;  // 001CE039 xor eax, eax
loc_001CE03B:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001CE03B cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 001CE042 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001CE4EB;  // 001CE046 jnp 0x001CE4EB
    if ((c.ebx & 0xFF) != 0) {  // 001CE04E jz 0x001CE0A0
        Push(c, c.ecx);  // 001CE050 push ecx
        c.ecx = c.esp;  // 001CE051 mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 001CE053 mov [esp+0x14], esp
        Push(c, 0x826908u);  // 001CE057 push 0x826908
        CallAt(c, 0x0011EB50, 0x001CE061);  // 001CE05C call 0x0011EB50
        Push(c, c.ecx);  // 001CE061 push ecx
        c.eax = c.esp;  // 001CE062 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 001CE064 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 001CE068 mov [eax], esi
        CallAt(c, 0x001C70A0, 0x001CE06F);  // 001CE06A call 0x001C70A0
        c.esp = c.esp + 0x4u;  // 001CE06F add esp, 0x04
        W32(c.esp + 0x14u, c.esp);  // 001CE072 mov [esp+0x14], esp
        c.edi = c.esp;  // 001CE076 mov edi, esp
        c.ecx = c.esp + 0xF0u;  // 001CE078 lea ecx, [esp+0xF0]
        Push(c, c.esi);  // 001CE07F push esi
        Push(c, c.ecx);  // 001CE080 push ecx
        CallAt(c, R32(0x922E00u), 0x001CE087);  // 001CE081 call [0x00922E00]
        c.edx = R32(c.eax);  // 001CE087 mov edx, [eax]
        c.esp = c.esp + 0x4u;  // 001CE089 add esp, 0x04
        c.eax = c.esp;  // 001CE08C mov eax, esp
        W32(c.edi, c.edx);  // 001CE08E mov [edi], edx
        W32(c.esp + 0x18u, c.esp);  // 001CE090 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 001CE094 mov [eax], esi
        CallAt(c, 0x001A19A0, 0x001CE09B);  // 001CE096 call 0x001A19A0
        c.esp = c.esp + 0x8u;  // 001CE09B add esp, 0x08
        SetLow8(c.ebx, 0u);  // 001CE09E xor bl, bl
    }
    c.eax = R32(0x8CD7DCu);  // 001CE0A0 mov eax, [0x008CD7DC]
    c.ecx = R32(0x8CE9C4u);  // 001CE0A5 mov ecx, [0x008CE9C4]
    Push(c, 0x0u);  // 001CE0AB push 0x00
    Push(c, 0x3F800000u);  // 001CE0AD push 0x3F800000
    Push(c, 0x3E19999Au);  // 001CE0B2 push 0x3E19999A
    Push(c, 0x3F800000u);  // 001CE0B7 push 0x3F800000
    Push(c, c.eax);  // 001CE0BC push eax
    Push(c, c.ecx);  // 001CE0BD push ecx
    Push(c, 0x486D3E59u);  // 001CE0BE push 0x486D3E59
    Push(c, c.esi);  // 001CE0C3 push esi
    CallAt(c, R32(0x9225E4u), 0x001CE0CA);  // 001CE0C4 call [0x009225E4]
    c.esp = c.esp + 0x1Cu;  // 001CE0CA add esp, 0x1C
    c.ecx = c.esp;  // 001CE0CD mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 001CE0CF mov [esp+0x14], esp
    Push(c, 0x922E90u);  // 001CE0D3 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001CE0DD);  // 001CE0D8 call 0x0011D5E0
    Push(c, 0x0u);  // 001CE0DD push 0x00
    c.eax = 0x486D3E59u;  // 001CE0DF mov eax, 0x486D3E59
    Push(c, c.eax);  // 001CE0E4 push eax
    Push(c, c.ebp);  // 001CE0E5 push ebp
    Push(c, c.ecx);  // 001CE0E6 push ecx
    c.eax = c.esp;  // 001CE0E7 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001CE0E9 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001CE0ED mov [eax], esi
    CallAt(c, 0x001AECA0, 0x001CE0F4);  // 001CE0EF call 0x001AECA0
    c.esp = c.esp + 0x10u;  // 001CE0F4 add esp, 0x10
    c.eax = c.esp;  // 001CE0F7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001CE0F9 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001CE0FD mov [eax], esi
    CallAt(c, 0x00190DD0, 0x001CE104);  // 001CE0FF call 0x00190DD0
    c.edx = c.esp + 0xECu;  // 001CE104 lea edx, [esp+0xEC]
    Push(c, c.esi);  // 001CE10B push esi
    Push(c, c.edx);  // 001CE10C push edx
    W32(c.eax, 0x1C6CEu);  // 001CE10D mov dword ptr [eax], 0x1C6CE
    CallAt(c, R32(0x922E00u), 0x001CE119);  // 001CE113 call [0x00922E00]
    c.eax = R32(c.eax);  // 001CE119 mov eax, [eax]
    Push(c, c.eax);  // 001CE11B push eax
    CallAt(c, R32(0x922210u), 0x001CE122);  // 001CE11C call [0x00922210]
    c.esp = c.esp + 0x10u;  // 001CE122 add esp, 0x10
    if (c.eax != 0) {  // 001CE127 jz 0x001CE4D0
        c.eax = c.esp + 0x14u;  // 001CE12D lea eax, [esp+0x14]
        Push(c, c.esi);  // 001CE131 push esi
        Push(c, c.eax);  // 001CE132 push eax
        CallAt(c, R32(0x922E00u), 0x001CE139);  // 001CE133 call [0x00922E00]
        LoadSS(c, 0, R32(0x922EB8u));  // 001CE139 movss xmm0, dword ptr [0x00922EB8]
        c.edx = R32(c.eax);  // 001CE141 mov edx, [eax]
        c.ecx = c.esp + 0x9Cu;  // 001CE143 lea ecx, [esp+0x9C]
        Push(c, c.ecx);  // 001CE14A push ecx
        Push(c, c.edx);  // 001CE14B push edx
        W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 001CE14C movss [esp+0xA4], xmm0
        W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 001CE155 movss [esp+0xA8], xmm0
        W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 001CE15E movss [esp+0xAC], xmm0
        CallAt(c, R32(0x922524u), 0x001CE16D);  // 001CE167 call [0x00922524]
        c.eax = R32(c.esp + 0xA4u);  // 001CE16D mov eax, [esp+0xA4]
        LoadSS(c, 0, R32(0x922EB8u));  // 001CE174 movss xmm0, dword ptr [0x00922EB8]
        c.ecx = R32(c.esp + 0xA8u);  // 001CE17C mov ecx, [esp+0xA8]
        c.edx = R32(c.esp + 0xACu);  // 001CE183 mov edx, [esp+0xAC]
        W32(c.esp + 0x38u, c.eax);  // 001CE18A mov [esp+0x38], eax
        c.eax = c.esp + 0x100u;  // 001CE18E lea eax, [esp+0x100]
        Push(c, c.esi);  // 001CE195 push esi
        Push(c, c.eax);  // 001CE196 push eax
        W32(c.esp + 0x44u, c.ecx);  // 001CE197 mov [esp+0x44], ecx
        W32(c.esp + 0x48u, c.edx);  // 001CE19B mov [esp+0x48], edx
        W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 001CE19F movss [esp+0x88], xmm0
        W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 001CE1A8 movss [esp+0x8C], xmm0
        W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 001CE1B1 movss [esp+0x90], xmm0
        CallAt(c, R32(0x922B20u), 0x001CE1C0);  // 001CE1BA call [0x00922B20]
        c.ecx = R32(c.eax);  // 001CE1C0 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 001CE1C2 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 001CE1C5 mov eax, [eax+0x08]
        W32(c.esp + 0xB8u, c.ecx);  // 001CE1C8 mov [esp+0xB8], ecx
        LoadSS(c, 0, R32(c.esp + 0xB8u));  // 001CE1CF movss xmm0, dword ptr [esp+0xB8]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);  // 001CE1D8 subss xmm0, [esp+0x40]
        W32(c.esp + 0xE8u, c.xmm[0].u[0]);  // 001CE1DE movss [esp+0xE8], xmm0
        c.ecx = R32(c.esp + 0xE8u);  // 001CE1E7 mov ecx, [esp+0xE8]
        W32(c.esp + 0xBCu, c.edx);  // 001CE1EE mov [esp+0xBC], edx
        LoadSS(c, 0, R32(c.esp + 0xBCu));  // 001CE1F5 movss xmm0, dword ptr [esp+0xBC]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x44u);  // 001CE1FE subss xmm0, [esp+0x44]
        W32(c.esp + 0xC0u, c.eax);  // 001CE204 mov [esp+0xC0], eax
        W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 001CE20B movss [esp+0xEC], xmm0
        LoadSS(c, 0, R32(c.esp + 0xC0u));  // 001CE214 movss xmm0, dword ptr [esp+0xC0]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x48u);  // 001CE21D subss xmm0, [esp+0x48]
        c.edx = R32(c.esp + 0xECu);  // 001CE223 mov edx, [esp+0xEC]
        W32(c.esp + 0xF0u, c.xmm[0].u[0]);  // 001CE22A movss [esp+0xF0], xmm0
        c.eax = R32(c.esp + 0xF0u);  // 001CE233 mov eax, [esp+0xF0]
        c.esp = c.esp + 0x14u;  // 001CE23A add esp, 0x14
        W32(c.esp + 0x7Cu, c.eax);  // 001CE23D mov [esp+0x7C], eax
        c.eax = c.esp;  // 001CE241 mov eax, esp
        W32(c.esp + 0x74u, c.ecx);  // 001CE243 mov [esp+0x74], ecx
        W32(c.esp + 0x78u, c.edx);  // 001CE247 mov [esp+0x78], edx
        W32(c.esp + 0x14u, c.esp);  // 001CE24B mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 001CE24F mov [eax], esi
        CallAt(c, 0x00197650, 0x001CE256);  // 001CE251 call 0x00197650
        c.ecx = c.esp + 0x74u;  // 001CE256 lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 001CE25A push ecx
        c.edi = c.eax;  // 001CE25B mov edi, eax
        CallAt(c, R32(0x922274u), 0x001CE263);  // 001CE25D call [0x00922274]
        c.edx = c.esp + 0x90u;  // 001CE263 lea edx, [esp+0x90]
        Push(c, c.edx);  // 001CE26A push edx
        c.eax = c.esp + 0xD0u;  // 001CE26B lea eax, [esp+0xD0]
        Push(c, c.eax);  // 001CE272 push eax
        FstpF(c, c.edi);  // 001CE273 fstp [edi]
        LoadSS(c, 0, R32(0x922EB8u));  // 001CE275 movss xmm0, dword ptr [0x00922EB8]
        Push(c, c.esi);  // 001CE27D push esi
        W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 001CE27E movss [esp+0x9C], xmm0
        W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 001CE287 movss [esp+0xA0], xmm0
        W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 001CE290 movss [esp+0xA4], xmm0
        CallAt(c, R32(0x92263Cu), 0x001CE29F);  // 001CE299 call [0x0092263C]
        LoadSS(c, 0, R32(c.esp + 0x9Cu));  // 001CE29F movss xmm0, dword ptr [esp+0x9C]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x3Cu);  // 001CE2A8 subss xmm0, [esp+0x3C]
        W32(c.esp + 0xF0u, c.xmm[0].u[0]);  // 001CE2AE movss [esp+0xF0], xmm0
        LoadSS(c, 0, R32(c.esp + 0xA0u));  // 001CE2B7 movss xmm0, dword ptr [esp+0xA0]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);  // 001CE2C0 subss xmm0, [esp+0x40]
        c.ecx = R32(c.esp + 0xF0u);  // 001CE2C6 mov ecx, [esp+0xF0]
        W32(c.esp + 0xF4u, c.xmm[0].u[0]);  // 001CE2CD movss [esp+0xF4], xmm0
        LoadSS(c, 0, R32(c.esp + 0xA4u));  // 001CE2D6 movss xmm0, dword ptr [esp+0xA4]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x44u);  // 001CE2DF subss xmm0, [esp+0x44]
        c.edx = R32(c.esp + 0xF4u);  // 001CE2E5 mov edx, [esp+0xF4]
        W32(c.esp + 0xF8u, c.xmm[0].u[0]);  // 001CE2EC movss [esp+0xF8], xmm0
        W32(c.esp + 0x84u, c.ecx);  // 001CE2F5 mov [esp+0x84], ecx
        c.eax = R32(c.esp + 0xF8u);  // 001CE2FC mov eax, [esp+0xF8]
        c.ecx = c.esp + 0x84u;  // 001CE303 lea ecx, [esp+0x84]
        Push(c, c.ecx);  // 001CE30A push ecx
        W32(c.esp + 0x8Cu, c.edx);  // 001CE30B mov [esp+0x8C], edx
        W32(c.esp + 0x90u, c.eax);  // 001CE312 mov [esp+0x90], eax
        CallAt(c, R32(0x922274u), 0x001CE31F);  // 001CE319 call [0x00922274]
        c.edx = c.esp + 0x114u;  // 001CE31F lea edx, [esp+0x114]
        Push(c, c.esi);  // 001CE326 push esi
        FstpF(c, c.esp + 0x64u);  // 001CE327 fstp [esp+0x64]
        Push(c, c.edx);  // 001CE32B push edx
        CallAt(c, R32(0x922B20u), 0x001CE332);  // 001CE32C call [0x00922B20]
        c.ecx = R32(c.eax);  // 001CE332 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 001CE334 mov edx, [eax+0x04]
        LoadSS(c, 0, R32(c.esp + 0x48u));  // 001CE337 movss xmm0, dword ptr [esp+0x48]
        c.eax = R32(c.eax + 0x8u);  // 001CE33D mov eax, [eax+0x08]
        W32(c.esp + 0xD8u, c.ecx);  // 001CE340 mov [esp+0xD8], ecx
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xD8u);  // 001CE347 subss xmm0, [esp+0xD8]
        W32(c.esp + 0xCCu, c.xmm[0].u[0]);  // 001CE350 movss [esp+0xCC], xmm0
        LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 001CE359 movss xmm0, dword ptr [esp+0x4C]
        c.ecx = R32(c.esp + 0xCCu);  // 001CE35F mov ecx, [esp+0xCC]
        W32(c.esp + 0xDCu, c.edx);  // 001CE366 mov [esp+0xDC], edx
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xDCu);  // 001CE36D subss xmm0, [esp+0xDC]
        W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 001CE376 movss [esp+0xD0], xmm0
        c.edx = R32(c.esp + 0xD0u);  // 001CE37F mov edx, [esp+0xD0]
        LoadSS(c, 0, R32(c.esp + 0x50u));  // 001CE386 movss xmm0, dword ptr [esp+0x50]
        W32(c.esp + 0xE0u, c.eax);  // 001CE38C mov [esp+0xE0], eax
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xE0u);  // 001CE393 subss xmm0, [esp+0xE0]
        W32(c.esp + 0x84u, c.ecx);  // 001CE39C mov [esp+0x84], ecx
        c.ecx = c.esp + 0x84u;  // 001CE3A3 lea ecx, [esp+0x84]
        W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 001CE3AA movss [esp+0xD4], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 001CE3B3 movss xmm0, dword ptr [0x00922EB8]
        c.eax = R32(c.esp + 0xD4u);  // 001CE3BB mov eax, [esp+0xD4]
        W32(c.esp + 0x88u, c.edx);  // 001CE3C2 mov [esp+0x88], edx
        Push(c, c.ecx);  // 001CE3C9 push ecx
        c.edx = c.esp + 0x3Cu;  // 001CE3CA lea edx, [esp+0x3C]
        Push(c, c.edx);  // 001CE3CE push edx
        W32(c.esp + 0x94u, c.eax);  // 001CE3CF mov [esp+0x94], eax
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 001CE3D6 movss [esp+0x40], xmm0
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 001CE3DC movss [esp+0x44], xmm0
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 001CE3E2 movss [esp+0x48], xmm0
        CallAt(c, R32(0x922280u), 0x001CE3EE);  // 001CE3E8 call [0x00922280]
        c.eax = R32(c.esp + 0x40u);  // 001CE3EE mov eax, [esp+0x40]
        LoadSS(c, 3, R32(0x83EEACu));  // 001CE3F2 movss xmm3, dword ptr [0x0083EEAC]
        c.ecx = R32(c.esp + 0x44u);  // 001CE3FA mov ecx, [esp+0x44]
        LoadSS(c, 4, R32(c.esp + 0x50u));  // 001CE3FE movss xmm4, dword ptr [esp+0x50]
        c.edx = R32(c.esp + 0x48u);  // 001CE404 mov edx, [esp+0x48]
        W32(c.esp + 0x80u, c.eax);  // 001CE408 mov [esp+0x80], eax
        LoadSS(c, 0, R32(c.esp + 0x80u));  // 001CE40F movss xmm0, dword ptr [esp+0x80]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 001CE418 mulss xmm0, xmm3
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 001CE41C subss xmm4, xmm0
        LoadSS(c, 0, R32(c.esp + 0x54u));  // 001CE420 movss xmm0, dword ptr [esp+0x54]
        W32(c.esp + 0x84u, c.ecx);  // 001CE426 mov [esp+0x84], ecx
        LoadSS(c, 1, R32(c.esp + 0x84u));  // 001CE42D movss xmm1, dword ptr [esp+0x84]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 001CE436 mulss xmm1, xmm3
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 001CE43A subss xmm0, xmm1
        W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 001CE43E movss [esp+0x68], xmm0
        LoadSS(c, 0, R32(c.esp + 0x58u));  // 001CE444 movss xmm0, dword ptr [esp+0x58]
        c.ecx = R32(c.esp + 0x68u);  // 001CE44A mov ecx, [esp+0x68]
        W32(c.esp + 0x88u, c.edx);  // 001CE44E mov [esp+0x88], edx
        LoadSS(c, 2, R32(c.esp + 0x88u));  // 001CE455 movss xmm2, dword ptr [esp+0x88]
        c.xmm[1] = c.xmm[0];  // 001CE45E movaps xmm1, xmm0
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 001CE461 mulss xmm2, xmm3
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 001CE465 subss xmm1, xmm2
        W32(c.esp + 0x6Cu, c.xmm[1].u[0]);  // 001CE469 movss [esp+0x6C], xmm1
        c.edx = R32(c.esp + 0x6Cu);  // 001CE46F mov edx, [esp+0x6C]
        W32(c.esp + 0x64u, c.xmm[4].u[0]);  // 001CE473 movss [esp+0x64], xmm4
        c.eax = R32(c.esp + 0x64u);  // 001CE479 mov eax, [esp+0x64]
        W32(c.esp + 0x7Cu, c.edx);  // 001CE47D mov [esp+0x7C], edx
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 001CE481 addss xmm0, xmm3
        Push(c, c.esi);  // 001CE485 push esi
        W32(c.esp + 0x78u, c.eax);  // 001CE486 mov [esp+0x78], eax
        W32(c.esp + 0x7Cu, c.ecx);  // 001CE48A mov [esp+0x7C], ecx
        W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 001CE48E movss [esp+0x80], xmm0
        CallAt(c, R32(0x922DF0u), 0x001CE49D);  // 001CE497 call [0x00922DF0]
        FstpF(c, c.esp + 0x50u);  // 001CE49D fstp [esp+0x50]
        Push(c, 0x42C00000u);  // 001CE4A1 push 0x42C00000
        Push(c, c.esi);  // 001CE4A6 push esi
        CallAt(c, R32(0x922DF4u), 0x001CE4AD);  // 001CE4A7 call [0x00922DF4]
        c.eax = c.esp + 0x80u;  // 001CE4AD lea eax, [esp+0x80]
        Push(c, c.eax);  // 001CE4B4 push eax
        Push(c, c.esi);  // 001CE4B5 push esi
        CallAt(c, R32(0x9226F4u), 0x001CE4BC);  // 001CE4B6 call [0x009226F4]
        c.ecx = R32(c.esp + 0x60u);  // 001CE4BC mov ecx, [esp+0x60]
        Push(c, c.ecx);  // 001CE4C0 push ecx
        Push(c, c.esi);  // 001CE4C1 push esi
        CallAt(c, R32(0x922DF4u), 0x001CE4C8);  // 001CE4C2 call [0x00922DF4]
        c.esp = c.esp + 0x44u;  // 001CE4C8 add esp, 0x44
        goto loc_001CDF90;  // 001CE4CB jmp 0x001CDF90
    }
    Push(c, 0x807E5A80u);  // 001CE4D0 push 0x807E5A80
    Push(c, c.esi);  // 001CE4D5 push esi
    CallAt(c, R32(0x9221A4u), 0x001CE4DC);  // 001CE4D6 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 001CE4DC add esp, 0x04
    c.edx = c.esp;  // 001CE4DF mov edx, esp
    W32(c.esp + 0x18u, c.esp);  // 001CE4E1 mov [esp+0x18], esp
    Push(c, c.edx);  // 001CE4E5 push edx
    goto loc_001CE6B4;  // 001CE4E6 jmp 0x001CE6B4
loc_001CE4EB:
    c.eax = R32(0x922EFCu);  // 001CE4EB mov eax, [0x00922EFC]
    LoadSS(c, 0, R32(c.eax + 0x9Cu));  // 001CE4F0 movss xmm0, dword ptr [eax+0x9C]
    if (!(c.xmm[0].f[0] >= F(c.esp + 0x48u))) goto loc_001CE635;  // 001CE4FD jb 0x001CE635
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x34u)));  // 001CE503 mov al, byte ptr [esp+0x34]
    if ((c.eax & 0xFF) == 0) goto loc_001CE635;  // 001CE509 jz 0x001CE635
    Push(c, c.ecx);  // 001CE50F push ecx
    c.eax = c.esp;  // 001CE510 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 001CE512 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 001CE516 mov [eax], esi
    CallAt(c, 0x00190DD0, 0x001CE51D);  // 001CE518 call 0x00190DD0
    c.ecx = R32(c.eax);  // 001CE51D mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001CE51F add esp, 0x04
    if (c.ecx != 0x1C6CEu) goto loc_001CE635;  // 001CE528 jnz 0x001CE635
    Push(c, c.ecx);  // 001CE52E push ecx
    c.eax = c.esp;  // 001CE52F mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 001CE531 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 001CE535 mov [eax], esi
    CallAt(c, 0x001C7AD0, 0x001CE53C);  // 001CE537 call 0x001C7AD0
    c.esp = c.esp + 0x4u;  // 001CE53C add esp, 0x04
    c.ecx = c.esp + 0xE8u;  // 001CE53F lea ecx, [esp+0xE8]
    Push(c, c.ecx);  // 001CE546 push ecx
    c.ecx = c.esp + 0x114u;  // 001CE547 lea ecx, [esp+0x114]
    CallAt(c, 0x001814C0, 0x001CE553);  // 001CE54E call 0x001814C0
    c.eax = R32(c.eax);  // 001CE553 mov eax, [eax]
    Push(c, c.eax);  // 001CE555 push eax
    CallAt(c, R32(0x922210u), 0x001CE55C);  // 001CE556 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 001CE55C add esp, 0x04
    if (c.eax == 0) goto loc_001CE69E;  // 001CE561 jz 0x001CE69E
    LoadSS(c, 0, R32(0x922EB8u));  // 001CE567 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x14u;  // 001CE56F lea edx, [esp+0x14]
    Push(c, c.edx);  // 001CE573 push edx
    c.ecx = c.esp + 0x114u;  // 001CE574 lea ecx, [esp+0x114]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 001CE57B movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 001CE581 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 001CE587 movss [esp+0x24], xmm0
    CallAt(c, 0x001814C0, 0x001CE592);  // 001CE58D call 0x001814C0
    Push(c, c.eax);  // 001CE592 push eax
    c.eax = c.esp + 0x100u;  // 001CE593 lea eax, [esp+0x100]
    Push(c, c.eax);  // 001CE59A push eax
    CallAt(c, 0x0011BA30, 0x001CE5A0);  // 001CE59B call 0x0011BA30
    c.ecx = R32(c.eax);  // 001CE5A0 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001CE5A2 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001CE5A5 mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.ecx);  // 001CE5A8 mov [esp+0x44], ecx
    c.esp = c.esp + 0x8u;  // 001CE5AC add esp, 0x08
    c.ecx = c.esp + 0xF0u;  // 001CE5AF lea ecx, [esp+0xF0]
    Push(c, c.ecx);  // 001CE5B6 push ecx
    c.ecx = c.esp + 0x114u;  // 001CE5B7 lea ecx, [esp+0x114]
    W32(c.esp + 0x44u, c.edx);  // 001CE5BE mov [esp+0x44], edx
    W32(c.esp + 0x48u, c.eax);  // 001CE5C2 mov [esp+0x48], eax
    CallAt(c, 0x00119DA0, 0x001CE5CB);  // 001CE5C6 call 0x00119DA0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 001CE5CB movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 001CE5D0 movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 2, R32(c.eax));  // 001CE5D5 movss xmm2, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x44u);  // 001CE5D9 subss xmm0, [esp+0x44]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x40u);  // 001CE5DF subss xmm1, [esp+0x40]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x3Cu);  // 001CE5E5 subss xmm2, [esp+0x3C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 001CE5EB movss [esp+0x44], xmm0
    c.ecx = R32(c.esp + 0x44u);  // 001CE5F1 mov ecx, [esp+0x44]
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 001CE5F5 movss [esp+0x40], xmm1
    c.eax = R32(c.esp + 0x40u);  // 001CE5FB mov eax, [esp+0x40]
    Push(c, c.ecx);  // 001CE5FF push ecx
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 001CE600 movss [esp+0x40], xmm2
    c.edx = R32(c.esp + 0x40u);  // 001CE606 mov edx, [esp+0x40]
    W32(c.esp + 0x20u, c.eax);  // 001CE60A mov [esp+0x20], eax
    c.eax = c.esp;  // 001CE60E mov eax, esp
    W32(c.esp + 0x1Cu, c.edx);  // 001CE610 mov [esp+0x1C], edx
    W32(c.esp + 0x24u, c.ecx);  // 001CE614 mov [esp+0x24], ecx
    W32(c.esp + 0x18u, c.esp);  // 001CE618 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 001CE61C mov [eax], esi
    CallAt(c, 0x00197650, 0x001CE623);  // 001CE61E call 0x00197650
    c.edx = c.esp + 0x1Cu;  // 001CE623 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001CE627 push edx
    c.edi = c.eax;  // 001CE628 mov edi, eax
    CallAt(c, R32(0x922274u), 0x001CE630);  // 001CE62A call [0x00922274]
    FstpF(c, c.edi);  // 001CE630 fstp [edi]
    c.esp = c.esp + 0x8u;  // 001CE632 add esp, 0x08
loc_001CE635:
    Push(c, c.ecx);  // 001CE635 push ecx
    c.ecx = c.esp;  // 001CE636 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 001CE638 mov [esp+0x18], esp
    Push(c, c.ecx);  // 001CE63C push ecx
    c.ecx = c.esp + 0x118u;  // 001CE63D lea ecx, [esp+0x118]
    CallAt(c, 0x001814C0, 0x001CE649);  // 001CE644 call 0x001814C0
    Push(c, c.ecx);  // 001CE649 push ecx
    c.eax = c.esp;  // 001CE64A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 001CE64C mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 001CE650 mov [eax], esi
    CallAt(c, 0x001A1AA0, 0x001CE657);  // 001CE652 call 0x001A1AA0
    c.esp = c.esp + 0x8u;  // 001CE657 add esp, 0x08
loc_001CE65A:
    c.edx = c.esp + 0x14u;  // 001CE65A lea edx, [esp+0x14]
    Push(c, c.esi);  // 001CE65E push esi
    Push(c, c.edx);  // 001CE65F push edx
    CallAt(c, R32(0x922E00u), 0x001CE666);  // 001CE660 call [0x00922E00]
    c.eax = R32(c.eax);  // 001CE666 mov eax, [eax]
    Push(c, c.eax);  // 001CE668 push eax
    CallAt(c, R32(0x922210u), 0x001CE66F);  // 001CE669 call [0x00922210]
    c.esp = c.esp + 0xCu;  // 001CE66F add esp, 0x0C
    if (c.eax == 0) goto loc_001CE6E6;  // 001CE674 jz 0x001CE6E6
    Push(c, c.ecx);  // 001CE676 push ecx
    c.eax = c.esp;  // 001CE677 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 001CE679 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 001CE67D mov [eax], esi
    CallAt(c, 0x00197650, 0x001CE684);  // 001CE67F call 0x00197650
    c.ecx = R32(0x922EFCu);  // 001CE684 mov ecx, [0x00922EFC]
    LoadSS(c, 0, R32(c.ecx + 0x9Cu));  // 001CE68A movss xmm0, dword ptr [ecx+0x9C]
    c.esp = c.esp + 0x4u;  // 001CE692 add esp, 0x04
    if (!(c.xmm[0].f[0] >= F(c.eax))) goto loc_001CE6E6;  // 001CE698 jb 0x001CE6E6
    SetLow8(c.ebx, 0x1u);  // 001CE69A mov bl, 0x01
    goto loc_001CE6E8;  // 001CE69C jmp 0x001CE6E8
loc_001CE69E:
    Push(c, 0x807E5A80u);  // 001CE69E push 0x807E5A80
    Push(c, c.esi);  // 001CE6A3 push esi
    CallAt(c, R32(0x9221A4u), 0x001CE6AA);  // 001CE6A4 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 001CE6AA add esp, 0x04
    c.eax = c.esp;  // 001CE6AD mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 001CE6AF mov [esp+0x18], esp
    Push(c, c.eax);  // 001CE6B3 push eax
loc_001CE6B4:
    c.ecx = c.esp + 0x118u;  // 001CE6B4 lea ecx, [esp+0x118]
    CallAt(c, 0x001814C0, 0x001CE6C0);  // 001CE6BB call 0x001814C0
    Push(c, c.ecx);  // 001CE6C0 push ecx
    c.eax = c.esp;  // 001CE6C1 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 001CE6C3 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 001CE6C7 mov [eax], esi
    CallAt(c, 0x001A1AA0, 0x001CE6CE);  // 001CE6C9 call 0x001A1AA0
    c.eax = R32(c.esp + 0x114u);  // 001CE6CE mov eax, [esp+0x114]
    W8(c.eax, uint8_t(0x0u));  // 001CE6D5 mov byte ptr [eax], 0x00
    c.esp = c.esp + 0x8u;  // 001CE6D8 add esp, 0x08
    c.edi = Pop(c);  // 001CE6DB pop edi
    c.esi = Pop(c);  // 001CE6DC pop esi
    c.ebp = Pop(c);  // 001CE6DD pop ebp
    c.ebx = Pop(c);  // 001CE6DE pop ebx
    c.esp = c.esp + 0xF8u;  // 001CE6DF add esp, 0xF8
    return Ret(c);  // 001CE6E5 ret
loc_001CE6E6:
    SetLow8(c.ebx, 0u);  // 001CE6E6 xor bl, bl
loc_001CE6E8:
    Push(c, 0x807E5A80u);  // 001CE6E8 push 0x807E5A80
    Push(c, c.esi);  // 001CE6ED push esi
    CallAt(c, R32(0x9221A4u), 0x001CE6F4);  // 001CE6EE call [0x009221A4]
    c.eax = R32(c.esp + 0x114u);  // 001CE6F4 mov eax, [esp+0x114]
    c.esp = c.esp + 0x8u;  // 001CE6FB add esp, 0x08
    c.edi = Pop(c);  // 001CE6FE pop edi
    c.esi = Pop(c);  // 001CE6FF pop esi
    c.ebp = Pop(c);  // 001CE700 pop ebp
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 001CE701 mov byte ptr [eax], bl
    c.ebx = Pop(c);  // 001CE703 pop ebx
    c.esp = c.esp + 0xF8u;  // 001CE704 add esp, 0xF8
    return Ret(c);  // 001CE70A ret
}

// BroScr_CoverShootBehavior (001D4A40): (an actor, the aim anims) shoots from cover by the weapon kind: bursts, single shots or one shot and the bolt, each while the enemy can be hit, with the pauses between, then the aim taken back
void BroScr_CoverShootBehavior(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001D4A40 push 0xFFFFFFFF
    Push(c, 0x371952u);  // 001D4A42 push 0x371952
    c.eax = R32(c.fs_base);  // 001D4A47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001D4A4D push eax
    W32(c.fs_base, c.esp);  // 001D4A4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 001D4A55 sub esp, 0x38
    Push(c, c.ebx);  // 001D4A58 push ebx
    Push(c, c.ebp);  // 001D4A59 push ebp
    Push(c, c.esi);  // 001D4A5A push esi
    Push(c, c.edi);  // 001D4A5B push edi
    c.esi = R32(c.esp + 0x5Cu);  // 001D4A5C mov esi, [esp+0x5C]
    Push(c, c.ecx);  // 001D4A60 push ecx
    c.eax = c.esp;  // 001D4A61 mov eax, esp
    W32(c.eax, c.esi);  // 001D4A63 mov [eax], esi
    c.eax = c.esp + 0x1Cu;  // 001D4A65 lea eax, [esp+0x1C]
    W32(c.esp + 0x30u, c.esp);  // 001D4A69 mov [esp+0x30], esp
    Push(c, c.eax);  // 001D4A6D push eax
    W32(c.esp + 0x58u, 0x0u);  // 001D4A6E mov dword ptr [esp+0x58], 0x00
    CallAt(c, 0x001A0F70, 0x001D4A7B);  // 001D4A76 call 0x001A0F70
    c.eax = R32(c.esp + 0x6Cu);  // 001D4A7B mov eax, [esp+0x6C]
    c.esp = c.esp + 0x8u;  // 001D4A7F add esp, 0x08
    if (c.eax == 0) {  // 001D4A84 jnz 0x001D4A94
        Push(c, 0x826938u);  // 001D4A86 push 0x826938
        c.ecx = c.esp + 0x68u;  // 001D4A8B lea ecx, [esp+0x68]
        CallAt(c, 0x0011DD20, 0x001D4A94);  // 001D4A8F call 0x0011DD20
    }
    Push(c, c.esi);  // 001D4A94 push esi
    CallAt(c, R32(0x922690u), 0x001D4A9B);  // 001D4A95 call [0x00922690]
    FstpF(c, c.esp + 0x18u);  // 001D4A9B fstp [esp+0x18]
    c.ecx = R32(c.esp + 0x18u);  // 001D4A9F mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 001D4AA3 add esp, 0x04
    W32(c.esp + 0x1Cu, c.ecx);  // 001D4AA6 mov [esp+0x1C], ecx
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 001D4AAA movss xmm0, dword ptr [esp+0x1C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 001D4AB7 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001D4ABB jp 0x001D4ACB
        LoadSS(c, 0, R32(0x83EBECu));  // 001D4ABD movss xmm0, dword ptr [0x0083EBEC]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 001D4AC5 movss [esp+0x14], xmm0
    }
    c.edx = R32(c.esp + 0x14u);  // 001D4ACB mov edx, [esp+0x14]
    c.eax = R32(0x922EFCu);  // 001D4ACF mov eax, [0x00922EFC]
    LoadSS(c, 0, R32(c.eax + 0x9Cu));  // 001D4AD4 movss xmm0, dword ptr [eax+0x9C]
    W32(c.esp + 0x1Cu, c.edx);  // 001D4ADC mov [esp+0x1C], edx
    if (c.xmm[0].f[0] >= F(c.esp + 0x1Cu)) {  // 001D4AE5 jb 0x001D4B01
        c.ecx = c.esp + 0x64u;  // 001D4AE7 lea ecx, [esp+0x64]
        Push(c, 0x7F63F0u);  // 001D4AEB push 0x7F63F0
        Push(c, c.ecx);  // 001D4AF0 push ecx
        CallAt(c, 0x0011D7C0, 0x001D4AF6);  // 001D4AF1 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 001D4AF6 add esp, 0x08
        if ((c.eax & 0xFF) == 0) goto loc_001D524F;  // 001D4AFB jz 0x001D524F
    }
    Push(c, c.esi);  // 001D4B01 push esi
    CallAt(c, 0x0011DB20, 0x001D4B07);  // 001D4B02 call 0x0011DB20
    c.edi = c.eax;  // 001D4B07 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D4B09 add esp, 0x04
    if (c.edi == 0) {  // 001D4B0E jnz 0x001D4B15
        c.edi = 0x922E94u;  // 001D4B10 mov edi, 0x922E94
    }
    Push(c, 0xFEDDBEAu);  // 001D4B15 push 0xFEDDBEA
    c.ecx = c.edi;  // 001D4B1A mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D4B21);  // 001D4B1C call 0x0011DB70
    if (c.eax == 0) {  // 001D4B23 jnz 0x001D4B37
        c.eax = R32(0x922EC0u);  // 001D4B25 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001D4B2A push eax
        Push(c, 0xFEDDBEAu);  // 001D4B2B push 0xFEDDBEA
        c.ecx = c.edi;  // 001D4B30 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D4B37);  // 001D4B32 call 0x0011EA10
    }
    if (int32_t(R32(c.eax)) <= int32_t(0x0u)) goto loc_001D524F;  // 001D4B3A jle 0x001D524F
    c.ebp = R32(c.esp + 0x18u);  // 001D4B40 mov ebp, [esp+0x18]
    if (c.ebp == 0x36B1A5u) goto loc_001D524F;  // 001D4B4A jz 0x001D524F
    c.edx = R32(c.esp + 0x68u);  // 001D4B50 mov edx, [esp+0x68]
    Push(c, c.ecx);  // 001D4B54 push ecx
    c.eax = c.esp;  // 001D4B55 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001D4B57 mov [esp+0x30], esp
    W32(c.eax, 0x0u);  // 001D4B5B mov dword ptr [eax], 0x00
    Push(c, c.ecx);  // 001D4B61 push ecx
    c.eax = c.esp;  // 001D4B62 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001D4B64 mov [esp+0x34], esp
    Push(c, c.ecx);  // 001D4B68 push ecx
    W32(c.eax, c.edx);  // 001D4B69 mov [eax], edx
    c.eax = c.esp;  // 001D4B6B mov eax, esp
    W32(c.eax, c.esi);  // 001D4B6D mov [eax], esi
    c.eax = c.esp + 0x1Fu;  // 001D4B6F lea eax, [esp+0x1F]
    W32(c.esp + 0x38u, c.esp);  // 001D4B73 mov [esp+0x38], esp
    Push(c, c.eax);  // 001D4B77 push eax
    CallAt(c, 0x001BA930, 0x001D4B7D);  // 001D4B78 call 0x001BA930
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001D4B7D mov cl, byte ptr [eax]
    c.esp = c.esp + 0x10u;  // 001D4B7F add esp, 0x10
    if ((c.ecx & 0xFF) == 0) goto loc_001D524F;  // 001D4B84 jz 0x001D524F
    Push(c, c.esi);  // 001D4B8A push esi
    CallAt(c, R32(0x922DC0u), 0x001D4B91);  // 001D4B8B call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001D4B91 add esp, 0x04
    if (c.eax == 0x70B89A4u) {  // 001D4B99 jnz 0x001D4BA8
        c.edi = R32(0x8CF510u);  // 001D4B9B mov edi, [0x008CF510]
        c.eax = R32(0x8CF504u);  // 001D4BA1 mov eax, [0x008CF504]
        goto loc_001D4BB3;  // 001D4BA6 jmp 0x001D4BB3
    }
    c.edi = R32(0x8CE604u);  // 001D4BA8 mov edi, [0x008CE604]
    c.eax = R32(0x8CE5F8u);  // 001D4BAE mov eax, [0x008CE5F8]
loc_001D4BB3:
    Push(c, c.ecx);  // 001D4BB3 push ecx
    W32(c.esp + 0x30u, c.esp);  // 001D4BB4 mov [esp+0x30], esp
    W32(c.esp + 0x18u, c.eax);  // 001D4BB8 mov [esp+0x18], eax
    W32(c.esp + 0x20u, c.eax);  // 001D4BBC mov [esp+0x20], eax
    c.eax = c.esp;  // 001D4BC0 mov eax, esp
    Push(c, 0x1BFE70u);  // 001D4BC2 push 0x1BFE70
    Push(c, 0x0u);  // 001D4BC7 push 0x00
    Push(c, 0x0u);  // 001D4BC9 push 0x00
    Push(c, 0x0u);  // 001D4BCB push 0x00
    Push(c, 0x0u);  // 001D4BCD push 0x00
    W32(c.eax, c.esi);  // 001D4BCF mov [eax], esi
    CallAt(c, 0x0011B4D0, 0x001D4BD6);  // 001D4BD1 call 0x0011B4D0
    c.ecx = R32(0x8CF318u);  // 001D4BD6 mov ecx, [0x008CF318]
    Push(c, 0x0u);  // 001D4BDC push 0x00
    Push(c, 0x3F800000u);  // 001D4BDE push 0x3F800000
    Push(c, 0x3E19999Au);  // 001D4BE3 push 0x3E19999A
    Push(c, 0x3F800000u);  // 001D4BE8 push 0x3F800000
    Push(c, c.ecx);  // 001D4BED push ecx
    Push(c, c.esi);  // 001D4BEE push esi
    CallAt(c, R32(0x9225D8u), 0x001D4BF5);  // 001D4BEF call [0x009225D8]
    c.esp = c.esp + 0x2Cu;  // 001D4BF5 add esp, 0x2C
    W32(c.esp + 0x30u, c.esp);  // 001D4BF8 mov [esp+0x30], esp
    c.eax = c.esp;  // 001D4BFC mov eax, esp
    c.edx = c.esp + 0x30u;  // 001D4BFE lea edx, [esp+0x30]
    Push(c, c.edx);  // 001D4C02 push edx
    W32(c.eax, c.esi);  // 001D4C03 mov [eax], esi
    CallAt(c, 0x0018C650, 0x001D4C0A);  // 001D4C05 call 0x0018C650
    c.esp = c.esp + 0x4u;  // 001D4C0A add esp, 0x04
    c.ebx = c.eax;  // 001D4C0D mov ebx, eax
    c.eax = c.esp;  // 001D4C0F mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D4C11 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D4C15 mov [eax], esi
    CallAt(c, 0x00197650, 0x001D4C1C);  // 001D4C17 call 0x00197650
    c.ecx = R32(c.ebx);  // 001D4C1C mov ecx, [ebx]
    W32(c.eax, c.ecx);  // 001D4C1E mov [eax], ecx
    c.eax = c.esp;  // 001D4C20 mov eax, esp
    c.edx = c.esp + 0x17u;  // 001D4C22 lea edx, [esp+0x17]
    W32(c.esp + 0x30u, c.esp);  // 001D4C26 mov [esp+0x30], esp
    Push(c, c.edx);  // 001D4C2A push edx
    W32(c.eax, c.esi);  // 001D4C2B mov [eax], esi
    CallAt(c, 0x001A2710, 0x001D4C32);  // 001D4C2D call 0x001A2710
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 001D4C32 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001D4C34 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 001D4C39 jz 0x001D4D76
        c.eax = R32(0x922EFCu);  // 001D4C3F mov eax, [0x00922EFC]
        c.eax = c.eax + 0x160u;  // 001D4C44 add eax, 0x160
        Push(c, c.eax);  // 001D4C49 push eax
        c.ecx = c.esp + 0x20u;  // 001D4C4A lea ecx, [esp+0x20]
        CallAt(c, 0x0011D5E0, 0x001D4C53);  // 001D4C4E call 0x0011D5E0
        c.ecx = c.esp + 0x1Cu;  // 001D4C53 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011D640, 0x001D4C5C);  // 001D4C57 call 0x0011D640
        Push(c, 0x0u);  // 001D4C5C push 0x00
        Push(c, 0x0u);  // 001D4C5E push 0x00
        Push(c, 0x3E19999Au);  // 001D4C60 push 0x3E19999A
        Push(c, 0x3F800000u);  // 001D4C65 push 0x3F800000
        Push(c, c.edi);  // 001D4C6A push edi
        Push(c, 0x54E3B2B6u);  // 001D4C6B push 0x54E3B2B6
        Push(c, c.esi);  // 001D4C70 push esi
        CallAt(c, R32(0x9225E0u), 0x001D4C77);  // 001D4C71 call [0x009225E0]
        Push(c, 0x3E4CCCCDu);  // 001D4C77 push 0x3E4CCCCD
        CallAt(c, 0x0011E4F0, 0x001D4C81);  // 001D4C7C call 0x0011E4F0
        c.esp = c.esp + 0x1Cu;  // 001D4C81 add esp, 0x1C
        W32(c.esp + 0x30u, c.esp);  // 001D4C84 mov [esp+0x30], esp
        c.eax = c.esp;  // 001D4C88 mov eax, esp
        c.ecx = c.esp + 0x30u;  // 001D4C8A lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 001D4C8E push ecx
        W32(c.eax, c.esi);  // 001D4C8F mov [eax], esi
        CallAt(c, 0x001A27D0, 0x001D4C96);  // 001D4C91 call 0x001A27D0
        c.eax = R32(c.eax);  // 001D4C96 mov eax, [eax]
        Push(c, c.eax);  // 001D4C98 push eax
        Push(c, 0x3D4CCCCDu);  // 001D4C99 push 0x3D4CCCCD
        Push(c, 0x3F800000u);  // 001D4C9E push 0x3F800000
        Push(c, c.edi);  // 001D4CA3 push edi
        c.edx = c.esp + 0x34u;  // 001D4CA4 lea edx, [esp+0x34]
        Push(c, c.edx);  // 001D4CA8 push edx
        c.eax = c.esp + 0x78u;  // 001D4CA9 lea eax, [esp+0x78]
        Push(c, c.eax);  // 001D4CAD push eax
        W32(c.esp + 0x3Cu, 0x1973C1FEu);  // 001D4CAE mov dword ptr [esp+0x3C], 0x1973C1FE
        CallAt(c, 0x0011F8A0, 0x001D4CBB);  // 001D4CB6 call 0x0011F8A0
        Push(c, 0x28u);  // 001D4CBB push 0x28
        CallAt(c, R32(0x92222Cu), 0x001D4CC3);  // 001D4CBD call [0x0092222C]
        c.edi = c.eax;  // 001D4CC3 mov edi, eax
        c.esp = c.esp + 0x20u;  // 001D4CC5 add esp, 0x20
        c.eax = c.esp;  // 001D4CC8 mov eax, esp
        c.edi = c.edi + 0x50u;  // 001D4CCA add edi, 0x50
        W32(c.esp + 0x60u, c.edi);  // 001D4CCD mov [esp+0x60], edi
        W32(c.esp + 0x30u, c.esp);  // 001D4CD1 mov [esp+0x30], esp
        W32(c.eax, c.esi);  // 001D4CD5 mov [eax], esi
        CallAt(c, 0x001905D0, 0x001D4CDC);  // 001D4CD7 call 0x001905D0
        c.eax = R32(c.eax);  // 001D4CDC mov eax, [eax]
        c.ecx = 0u;  // 001D4CDE xor ecx, ecx
        c.esp = c.esp + 0x4u;  // 001D4CE0 add esp, 0x04
        SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edi)) ? 1u : 0u);  // 001D4CE5 setl cl
        c.eax = c.ecx;  // 001D4CE8 mov eax, ecx
        if (c.eax != 0) {  // 001D4CEC jz 0x001D4D05
            Push(c, c.ecx);  // 001D4CEE push ecx
            c.eax = c.esp;  // 001D4CEF mov eax, esp
            W32(c.esp + 0x60u, c.esp);  // 001D4CF1 mov [esp+0x60], esp
            W32(c.eax, c.esi);  // 001D4CF5 mov [eax], esi
            CallAt(c, 0x001905D0, 0x001D4CFC);  // 001D4CF7 call 0x001905D0
            c.edx = R32(c.eax);  // 001D4CFC mov edx, [eax]
            c.esp = c.esp + 0x4u;  // 001D4CFE add esp, 0x04
            W32(c.esp + 0x5Cu, c.edx);  // 001D4D01 mov [esp+0x5C], edx
        }
        Push(c, 0x922E84u);  // 001D4D05 push 0x922E84
        Push(c, 0x922EBCu);  // 001D4D0A push 0x922EBC
        c.eax = c.esp + 0x6Cu;  // 001D4D0F lea eax, [esp+0x6C]
        Push(c, c.eax);  // 001D4D13 push eax
        c.ecx = c.esp + 0x68u;  // 001D4D14 lea ecx, [esp+0x68]
        Push(c, c.ecx);  // 001D4D18 push ecx
        c.edx = c.esp + 0x2Cu;  // 001D4D19 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 001D4D1D push edx
        Push(c, c.ecx);  // 001D4D1E push ecx
        c.eax = c.esp;  // 001D4D1F mov eax, esp
        W32(c.esp + 0x44u, c.esp);  // 001D4D21 mov [esp+0x44], esp
        Push(c, 0x1AB050u);  // 001D4D25 push 0x1AB050
        Push(c, 0x0u);  // 001D4D2A push 0x00
        Push(c, 0x0u);  // 001D4D2C push 0x00
        Push(c, 0x0u);  // 001D4D2E push 0x00
        Push(c, 0x0u);  // 001D4D30 push 0x00
        W32(c.esp + 0x48u, 0x3457A259u);  // 001D4D32 mov dword ptr [esp+0x48], 0x3457A259
        W32(c.eax, c.esi);  // 001D4D3A mov [eax], esi
        CallAt(c, 0x001E4D00, 0x001D4D41);  // 001D4D3C call 0x001E4D00
        c.esp = c.esp + 0x2Cu;  // 001D4D41 add esp, 0x2C
        c.eax = 0x3457A259u;  // 001D4D44 mov eax, 0x3457A259
        Push(c, c.eax);  // 001D4D49 push eax
        Push(c, c.ecx);  // 001D4D4A push ecx
        c.eax = c.esp;  // 001D4D4B mov eax, esp
        W32(c.esp + 0x64u, c.esp);  // 001D4D4D mov [esp+0x64], esp
        W32(c.eax, c.esi);  // 001D4D51 mov [eax], esi
        CallAt(c, 0x0011E570, 0x001D4D58);  // 001D4D53 call 0x0011E570
        Push(c, 0x3E99999Au);  // 001D4D58 push 0x3E99999A
        CallAt(c, 0x0011E4F0, 0x001D4D62);  // 001D4D5D call 0x0011E4F0
        Push(c, 0x933BE1F6u);  // 001D4D62 push 0x933BE1F6
        Push(c, c.esi);  // 001D4D67 push esi
        CallAt(c, R32(0x9221A4u), 0x001D4D6E);  // 001D4D68 call [0x009221A4]
        c.esp = c.esp + 0x14u;  // 001D4D6E add esp, 0x14
        goto loc_001D53AC;  // 001D4D71 jmp 0x001D53AC
    }
    Push(c, c.ecx);  // 001D4D76 push ecx
    c.eax = c.esp;  // 001D4D77 mov eax, esp
    W32(c.eax, c.esi);  // 001D4D79 mov [eax], esi
    c.eax = c.esp + 0x17u;  // 001D4D7B lea eax, [esp+0x17]
    W32(c.esp + 0x30u, c.esp);  // 001D4D7F mov [esp+0x30], esp
    Push(c, c.eax);  // 001D4D83 push eax
    CallAt(c, 0x001A2770, 0x001D4D89);  // 001D4D84 call 0x001A2770
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001D4D89 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001D4D8B add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 001D4D90 jz 0x001D4F2C
        c.ecx = R32(0x922EFCu);  // 001D4D96 mov ecx, [0x00922EFC]
        c.ecx = c.ecx + 0x160u;  // 001D4D9C add ecx, 0x160
        Push(c, c.ecx);  // 001D4DA2 push ecx
        c.ecx = c.esp + 0x20u;  // 001D4DA3 lea ecx, [esp+0x20]
        CallAt(c, 0x0011D5E0, 0x001D4DAC);  // 001D4DA7 call 0x0011D5E0
        c.ecx = c.esp + 0x1Cu;  // 001D4DAC lea ecx, [esp+0x1C]
        CallAt(c, 0x0011D640, 0x001D4DB5);  // 001D4DB0 call 0x0011D640
        Push(c, 0x0u);  // 001D4DB5 push 0x00
        Push(c, 0x3E19999Au);  // 001D4DB7 push 0x3E19999A
        Push(c, 0x3F800000u);  // 001D4DBC push 0x3F800000
        Push(c, c.edi);  // 001D4DC1 push edi
        c.edx = c.esp + 0x2Cu;  // 001D4DC2 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 001D4DC6 push edx
        c.eax = c.esp + 0x70u;  // 001D4DC7 lea eax, [esp+0x70]
        Push(c, c.eax);  // 001D4DCB push eax
        W32(c.esp + 0x34u, 0x54E3B2B6u);  // 001D4DCC mov dword ptr [esp+0x34], 0x54E3B2B6
        CallAt(c, 0x00181530, 0x001D4DD9);  // 001D4DD4 call 0x00181530
        Push(c, 0x3E4CCCCDu);  // 001D4DD9 push 0x3E4CCCCD
        CallAt(c, 0x0011E4F0, 0x001D4DE3);  // 001D4DDE call 0x0011E4F0
        c.esp = c.esp + 0x18u;  // 001D4DE3 add esp, 0x18
        W32(c.esp + 0x30u, c.esp);  // 001D4DE6 mov [esp+0x30], esp
        c.eax = c.esp;  // 001D4DEA mov eax, esp
        c.ecx = c.esp + 0x30u;  // 001D4DEC lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 001D4DF0 push ecx
        W32(c.eax, c.esi);  // 001D4DF1 mov [eax], esi
        CallAt(c, 0x001A27D0, 0x001D4DF8);  // 001D4DF3 call 0x001A27D0
        c.eax = R32(c.eax);  // 001D4DF8 mov eax, [eax]
        Push(c, c.eax);  // 001D4DFA push eax
        Push(c, 0x3D4CCCCDu);  // 001D4DFB push 0x3D4CCCCD
        Push(c, 0x3F800000u);  // 001D4E00 push 0x3F800000
        Push(c, c.edi);  // 001D4E05 push edi
        c.edx = c.esp + 0x34u;  // 001D4E06 lea edx, [esp+0x34]
        W32(c.esp + 0x30u, c.eax);  // 001D4E0A mov [esp+0x30], eax
        Push(c, c.edx);  // 001D4E0E push edx
        c.eax = c.esp + 0x78u;  // 001D4E0F lea eax, [esp+0x78]
        Push(c, c.eax);  // 001D4E13 push eax
        W32(c.esp + 0x3Cu, 0x1973C1FEu);  // 001D4E14 mov dword ptr [esp+0x3C], 0x1973C1FE
        CallAt(c, 0x0011F8A0, 0x001D4E21);  // 001D4E1C call 0x0011F8A0
        Push(c, 0x8u);  // 001D4E21 push 0x08
        CallAt(c, R32(0x92222Cu), 0x001D4E29);  // 001D4E23 call [0x0092222C]
        c.edi = c.eax;  // 001D4E29 mov edi, eax
        c.esp = c.esp + 0x20u;  // 001D4E2B add esp, 0x20
        c.eax = c.esp;  // 001D4E2E mov eax, esp
        c.edi = c.edi + 0x6u;  // 001D4E30 add edi, 0x06
        W32(c.esp + 0x60u, c.edi);  // 001D4E33 mov [esp+0x60], edi
        W32(c.esp + 0x30u, c.esp);  // 001D4E37 mov [esp+0x30], esp
        W32(c.eax, c.esi);  // 001D4E3B mov [eax], esi
        CallAt(c, 0x001905D0, 0x001D4E42);  // 001D4E3D call 0x001905D0
        c.eax = R32(c.eax);  // 001D4E42 mov eax, [eax]
        c.ecx = 0u;  // 001D4E44 xor ecx, ecx
        c.esp = c.esp + 0x4u;  // 001D4E46 add esp, 0x04
        SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edi)) ? 1u : 0u);  // 001D4E4B setl cl
        c.eax = c.ecx;  // 001D4E4E mov eax, ecx
        if (c.eax != 0) {  // 001D4E52 jz 0x001D4E6B
            Push(c, c.ecx);  // 001D4E54 push ecx
            c.eax = c.esp;  // 001D4E55 mov eax, esp
            W32(c.esp + 0x60u, c.esp);  // 001D4E57 mov [esp+0x60], esp
            W32(c.eax, c.esi);  // 001D4E5B mov [eax], esi
            CallAt(c, 0x001905D0, 0x001D4E62);  // 001D4E5D call 0x001905D0
            c.edi = R32(c.eax);  // 001D4E62 mov edi, [eax]
            c.esp = c.esp + 0x4u;  // 001D4E64 add esp, 0x04
            W32(c.esp + 0x5Cu, c.edi);  // 001D4E67 mov [esp+0x5C], edi
        }
        c.edx = c.esp + 0x1Cu;  // 001D4E6B lea edx, [esp+0x1C]
        Push(c, c.edx);  // 001D4E6F push edx
        c.eax = c.esp + 0x1Cu;  // 001D4E70 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 001D4E74 push eax
        Push(c, c.ecx);  // 001D4E75 push ecx
        c.eax = c.esp;  // 001D4E76 mov eax, esp
        W32(c.esp + 0x38u, c.esp);  // 001D4E78 mov [esp+0x38], esp
        Push(c, 0x18C6A0u);  // 001D4E7C push 0x18C6A0
        Push(c, 0x0u);  // 001D4E81 push 0x00
        Push(c, 0x0u);  // 001D4E83 push 0x00
        c.xmm[0].f[0] = float(int32_t(c.edi));  // 001D4E85 cvtsi2ss xmm0, edi
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBF8u);  // 001D4E89 mulss xmm0, [0x0083EBF8]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x30u);  // 001D4E91 divss xmm0, [esp+0x30]
        Push(c, 0x0u);  // 001D4E97 push 0x00
        c.edi = 0x36F77B94u;  // 001D4E99 mov edi, 0x36F77B94
        Push(c, 0x0u);  // 001D4E9E push 0x00
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 001D4EA0 movss [esp+0x3C], xmm0
        W32(c.esp + 0x38u, c.edi);  // 001D4EA6 mov [esp+0x38], edi
        W32(c.eax, c.esi);  // 001D4EAA mov [eax], esi
        CallAt(c, 0x001E4DC0, 0x001D4EB1);  // 001D4EAC call 0x001E4DC0
        c.esp = c.esp + 0x20u;  // 001D4EB1 add esp, 0x20
        Push(c, 0x922E84u);  // 001D4EB4 push 0x922E84
        Push(c, 0x922EBCu);  // 001D4EB9 push 0x922EBC
        c.ecx = c.esp + 0x6Cu;  // 001D4EBE lea ecx, [esp+0x6C]
        Push(c, c.ecx);  // 001D4EC2 push ecx
        c.edx = c.esp + 0x68u;  // 001D4EC3 lea edx, [esp+0x68]
        Push(c, c.edx);  // 001D4EC7 push edx
        c.eax = c.esp + 0x2Cu;  // 001D4EC8 lea eax, [esp+0x2C]
        Push(c, c.eax);  // 001D4ECC push eax
        Push(c, c.ecx);  // 001D4ECD push ecx
        c.eax = c.esp;  // 001D4ECE mov eax, esp
        W32(c.esp + 0x44u, c.esp);  // 001D4ED0 mov [esp+0x44], esp
        Push(c, 0x1AB530u);  // 001D4ED4 push 0x1AB530
        Push(c, 0x0u);  // 001D4ED9 push 0x00
        Push(c, 0x0u);  // 001D4EDB push 0x00
        Push(c, 0x0u);  // 001D4EDD push 0x00
        Push(c, 0x0u);  // 001D4EDF push 0x00
        W32(c.esp + 0x48u, c.edi);  // 001D4EE1 mov [esp+0x48], edi
        W32(c.eax, c.esi);  // 001D4EE5 mov [eax], esi
        CallAt(c, 0x001E4D00, 0x001D4EEC);  // 001D4EE7 call 0x001E4D00
        c.esp = c.esp + 0x2Cu;  // 001D4EEC add esp, 0x2C
        c.eax = c.edi;  // 001D4EEF mov eax, edi
        Push(c, c.eax);  // 001D4EF1 push eax
        Push(c, c.ecx);  // 001D4EF2 push ecx
        c.eax = c.esp;  // 001D4EF3 mov eax, esp
        W32(c.esp + 0x64u, c.esp);  // 001D4EF5 mov [esp+0x64], esp
        W32(c.eax, c.esi);  // 001D4EF9 mov [eax], esi
        CallAt(c, 0x0011E570, 0x001D4F00);  // 001D4EFB call 0x0011E570
        c.eax = R32(c.esp + 0x68u);  // 001D4F00 mov eax, [esp+0x68]
        c.esp = c.esp + 0x8u;  // 001D4F04 add esp, 0x08
        if (c.eax != 0) {  // 001D4F09 jz 0x001D4F18
            Push(c, 0x3E800000u);  // 001D4F0B push 0x3E800000
            CallAt(c, 0x0011E4F0, 0x001D4F15);  // 001D4F10 call 0x0011E4F0
            c.esp = c.esp + 0x4u;  // 001D4F15 add esp, 0x04
        }
        Push(c, 0x933BE1F6u);  // 001D4F18 push 0x933BE1F6
        Push(c, c.esi);  // 001D4F1D push esi
        CallAt(c, R32(0x9221A4u), 0x001D4F24);  // 001D4F1E call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 001D4F24 add esp, 0x08
        goto loc_001D53AC;  // 001D4F27 jmp 0x001D53AC
    }
    Push(c, c.ecx);  // 001D4F2C push ecx
    c.eax = c.esp;  // 001D4F2D mov eax, esp
    c.ecx = c.esp + 0x17u;  // 001D4F2F lea ecx, [esp+0x17]
    W32(c.esp + 0x30u, c.esp);  // 001D4F33 mov [esp+0x30], esp
    Push(c, c.ecx);  // 001D4F37 push ecx
    W32(c.eax, c.esi);  // 001D4F38 mov [eax], esi
    CallAt(c, 0x001A27A0, 0x001D4F3F);  // 001D4F3A call 0x001A27A0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001D4F3F mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001D4F41 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001D51F0;  // 001D4F46 jz 0x001D51F0
    c.edx = R32(0x922EFCu);  // 001D4F4C mov edx, [0x00922EFC]
    c.edx = c.edx + 0x194u;  // 001D4F52 add edx, 0x194
    Push(c, c.edx);  // 001D4F58 push edx
    c.ecx = c.esp + 0x20u;  // 001D4F59 lea ecx, [esp+0x20]
    CallAt(c, 0x0011D5E0, 0x001D4F62);  // 001D4F5D call 0x0011D5E0
    c.ecx = c.esp + 0x1Cu;  // 001D4F62 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D640, 0x001D4F6B);  // 001D4F66 call 0x0011D640
    c.eax = R32(c.esp + 0x14u);  // 001D4F6B mov eax, [esp+0x14]
    Push(c, 0x0u);  // 001D4F6F push 0x00
    Push(c, 0x3E19999Au);  // 001D4F71 push 0x3E19999A
    Push(c, 0x3F800000u);  // 001D4F76 push 0x3F800000
    Push(c, c.eax);  // 001D4F7B push eax
    c.ecx = c.esp + 0x6Cu;  // 001D4F7C lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 001D4F80 push ecx
    CallAt(c, 0x0011F840, 0x001D4F86);  // 001D4F81 call 0x0011F840
    Push(c, 0x3E4CCCCDu);  // 001D4F86 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x001D4F90);  // 001D4F8B call 0x0011E4F0
    Push(c, 0x2u);  // 001D4F90 push 0x02
    CallAt(c, R32(0x92222Cu), 0x001D4F98);  // 001D4F92 call [0x0092222C]
    c.eax = c.eax + 0x2u;  // 001D4F98 add eax, 0x02
    c.esp = c.esp + 0x1Cu;  // 001D4F9B add esp, 0x1C
    W32(c.esp + 0x1Cu, c.eax);  // 001D4F9E mov [esp+0x1C], eax
    c.ebp = 0u;  // 001D4FA2 xor ebp, ebp
loc_001D4FA4:
    c.edx = 0u;  // 001D4FA4 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ebp) < int32_t(c.eax)) ? 1u : 0u);  // 001D4FA8 setl dl
    c.eax = c.edx;  // 001D4FAB mov eax, edx
    if (c.eax == 0) goto loc_001D53AC;  // 001D4FAF jz 0x001D53AC
    Push(c, c.ecx);  // 001D4FB5 push ecx
    c.eax = c.esp;  // 001D4FB6 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001D4FB8 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 001D4FBC mov [eax], esi
    CallAt(c, 0x00197650, 0x001D4FC3);  // 001D4FBE call 0x00197650
    c.ecx = R32(0x922EFCu);  // 001D4FC3 mov ecx, [0x00922EFC]
    c.eax = R32(c.eax);  // 001D4FC9 mov eax, [eax]
    c.edx = R32(c.ecx + 0x9Cu);  // 001D4FCB mov edx, [ecx+0x9C]
    W32(c.esp + 0x1Cu, c.eax);  // 001D4FD1 mov [esp+0x1C], eax
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 001D4FD5 movss xmm0, dword ptr [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 001D4FDB add esp, 0x04
    W32(c.esp + 0x20u, c.edx);  // 001D4FDE mov [esp+0x20], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x20u)) {  // 001D4FE7 jbe 0x001D4FF0
        c.eax = 0x1u;  // 001D4FE9 mov eax, 0x01
        goto loc_001D4FF2;  // 001D4FEE jmp 0x001D4FF2
    }
    c.eax = 0u;  // 001D4FF0 xor eax, eax
loc_001D4FF2:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001D4FF2 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001D4FFD lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001D5001 jp 0x001D501D
        c.ecx = c.esp + 0x64u;  // 001D5003 lea ecx, [esp+0x64]
        Push(c, 0x7F63F0u);  // 001D5007 push 0x7F63F0
        Push(c, c.ecx);  // 001D500C push ecx
        CallAt(c, 0x0011D7C0, 0x001D5012);  // 001D500D call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 001D5012 add esp, 0x08
        if ((c.eax & 0xFF) == 0) goto loc_001D53AC;  // 001D5017 jz 0x001D53AC
    }
    Push(c, c.ecx);  // 001D501D push ecx
    c.eax = c.esp;  // 001D501E mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001D5020 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 001D5024 mov [eax], esi
    CallAt(c, 0x001905D0, 0x001D502B);  // 001D5026 call 0x001905D0
    c.eax = R32(c.eax);  // 001D502B mov eax, [eax]
    c.edx = 0u;  // 001D502D xor edx, edx
    c.esp = c.esp + 0x4u;  // 001D502F add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 001D5034 setnle dl
    c.eax = c.edx;  // 001D5037 mov eax, edx
    if (c.eax == 0) goto loc_001D53AC;  // 001D503B jz 0x001D53AC
    c.eax = R32(c.esp + 0x14u);  // 001D5041 mov eax, [esp+0x14]
    Push(c, 0x3F800000u);  // 001D5045 push 0x3F800000
    Push(c, 0x0u);  // 001D504A push 0x00
    Push(c, 0x3F800000u);  // 001D504C push 0x3F800000
    Push(c, c.eax);  // 001D5051 push eax
    c.ecx = c.esp + 0x30u;  // 001D5052 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 001D5056 push ecx
    c.edx = c.esp + 0x70u;  // 001D5057 lea edx, [esp+0x70]
    Push(c, c.edx);  // 001D505B push edx
    W32(c.esp + 0x38u, 0x1973C1FEu);  // 001D505C mov dword ptr [esp+0x38], 0x1973C1FE
    CallAt(c, 0x0011F8A0, 0x001D5069);  // 001D5064 call 0x0011F8A0
    c.eax = c.esp + 0x80u;  // 001D5069 lea eax, [esp+0x80]
    Push(c, c.eax);  // 001D5070 push eax
    CallAt(c, 0x0011A860, 0x001D5076);  // 001D5071 call 0x0011A860
    c.esp = c.esp + 0x1Cu;  // 001D5076 add esp, 0x1C
    if ((c.eax & 0xFF) != 0) {  // 001D507B jz 0x001D509D
        c.ecx = c.esp + 0x3Cu;  // 001D507D lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 001D5081 push ecx
        c.ecx = c.esp + 0x6Cu;  // 001D5082 lea ecx, [esp+0x6C]
        CallAt(c, 0x00119DA0, 0x001D508B);  // 001D5086 call 0x00119DA0
        Push(c, c.eax);  // 001D508B push eax
        Push(c, 0x3F800000u);  // 001D508C push 0x3F800000
        Push(c, c.esi);  // 001D5091 push esi
        CallAt(c, R32(0x922698u), 0x001D5098);  // 001D5092 call [0x00922698]
        c.esp = c.esp + 0xCu;  // 001D5098 add esp, 0x0C
        goto loc_001D50AC;  // 001D509B jmp 0x001D50AC
    }
    Push(c, 0x3F800000u);  // 001D509D push 0x3F800000
    Push(c, c.esi);  // 001D50A2 push esi
    CallAt(c, R32(0x92269Cu), 0x001D50A9);  // 001D50A3 call [0x0092269C]
    c.esp = c.esp + 0x8u;  // 001D50A9 add esp, 0x08
loc_001D50AC:
    Push(c, c.ecx);  // 001D50AC push ecx
    c.eax = c.esp;  // 001D50AD mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001D50AF mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 001D50B3 mov [eax], esi
    CallAt(c, 0x001905D0, 0x001D50BA);  // 001D50B5 call 0x001905D0
    c.edi = R32(c.eax);  // 001D50BA mov edi, [eax]
    c.eax = c.esp;  // 001D50BC mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001D50BE mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 001D50C2 mov [eax], esi
    CallAt(c, 0x001905D0, 0x001D50C9);  // 001D50C4 call 0x001905D0
    c.edi = c.edi - 1u;  // 001D50C9 dec edi
    W32(c.eax, c.edi);  // 001D50CA mov [eax], edi
    c.eax = c.esp;  // 001D50CC mov eax, esp
    c.edx = c.esp + 0x34u;  // 001D50CE lea edx, [esp+0x34]
    W32(c.esp + 0x30u, c.esp);  // 001D50D2 mov [esp+0x30], esp
    Push(c, c.edx);  // 001D50D6 push edx
    W32(c.eax, c.esi);  // 001D50D7 mov [eax], esi
    CallAt(c, 0x001A2840, 0x001D50DE);  // 001D50D9 call 0x001A2840
    LoadSS(c, 0, R32(0x83EC24u));  // 001D50DE movss xmm0, dword ptr [0x0083EC24]
    c.edi = R32(c.eax);  // 001D50E6 mov edi, [eax]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 001D50E8 movss [esp+0x2C], xmm0
    c.ebx = R32(c.esp + 0x2Cu);  // 001D50EE mov ebx, [esp+0x2C]
    c.eax = c.ebx;  // 001D50F2 mov eax, ebx
    Push(c, c.eax);  // 001D50F4 push eax
    W32(c.esp + 0x38u, c.edi);  // 001D50F5 mov [esp+0x38], edi
    W32(c.esp + 0x24u, c.eax);  // 001D50F9 mov [esp+0x24], eax
    CallAt(c, 0x0011E4F0, 0x001D5102);  // 001D50FD call 0x0011E4F0
    c.eax = R32(c.esp + 0x6Cu);  // 001D5102 mov eax, [esp+0x6C]
    c.esp = c.esp + 0xCu;  // 001D5106 add esp, 0x0C
    if (c.eax == 0) {  // 001D510B jnz 0x001D5123
        c.eax = R32(c.esp + 0x1Cu);  // 001D510D mov eax, [esp+0x1C]
        c.eax = c.eax - 1u;  // 001D5111 dec eax
        c.ecx = 0u;  // 001D5112 xor ecx, ecx
        SetLow8(c.ecx, (int32_t(c.ebp) < int32_t(c.eax)) ? 1u : 0u);  // 001D5116 setl cl
        c.eax = c.ecx;  // 001D5119 mov eax, ecx
        if (c.eax == 0) goto loc_001D51BA;  // 001D511D jz 0x001D51BA
    }
    Push(c, c.ecx);  // 001D5123 push ecx
    c.eax = c.esp;  // 001D5124 mov eax, esp
    c.edx = c.esp + 0x38u;  // 001D5126 lea edx, [esp+0x38]
    W32(c.esp + 0x2Cu, c.esp);  // 001D512A mov [esp+0x2C], esp
    Push(c, c.edx);  // 001D512E push edx
    W32(c.eax, c.esi);  // 001D512F mov [eax], esi
    CallAt(c, 0x0018C650, 0x001D5136);  // 001D5131 call 0x0018C650
    c.ecx = R32(0x922EFCu);  // 001D5136 mov ecx, [0x00922EFC]
    c.eax = R32(c.eax);  // 001D513C mov eax, [eax]
    c.edx = R32(c.ecx + 0x9Cu);  // 001D513E mov edx, [ecx+0x9C]
    W32(c.esp + 0x28u, c.eax);  // 001D5144 mov [esp+0x28], eax
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 001D5148 movss xmm0, dword ptr [esp+0x28]
    c.esp = c.esp + 0x8u;  // 001D514E add esp, 0x08
    W32(c.esp + 0x28u, c.edx);  // 001D5151 mov [esp+0x28], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x28u)) {  // 001D515A jbe 0x001D5163
        c.eax = 0x1u;  // 001D515C mov eax, 0x01
        goto loc_001D5165;  // 001D5161 jmp 0x001D5165
    }
    c.eax = 0u;  // 001D5163 xor eax, eax
loc_001D5165:
    c.xmm[1] = X86Xmm{};  // 001D5165 xorps xmm1, xmm1
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001D5168 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 001D516F lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001D51BA;  // 001D5173 jnp 0x001D51BA
    W32(c.esp + 0x28u, c.edi);  // 001D5175 mov [esp+0x28], edi
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 001D5179 movss xmm0, dword ptr [esp+0x28]
    W32(c.esp + 0x20u, c.ebx);  // 001D517F mov [esp+0x20], ebx
    if (c.xmm[0].f[0] > F(c.esp + 0x20u)) {  // 001D5188 jbe 0x001D5191
        c.eax = 0x1u;  // 001D518A mov eax, 0x01
        goto loc_001D5193;  // 001D518F jmp 0x001D5193
    }
    c.eax = 0u;  // 001D5191 xor eax, eax
loc_001D5193:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001D5193 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 001D519A lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001D51BA;  // 001D519E jnp 0x001D51BA
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 001D51A0 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x18u);  // 001D51A6 subss xmm0, [esp+0x18]
    Push(c, c.ecx);  // 001D51AC push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 001D51AD movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x001D51B7);  // 001D51B2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 001D51B7 add esp, 0x04
loc_001D51BA:
    Push(c, c.ecx);  // 001D51BA push ecx
    c.eax = c.esp;  // 001D51BB mov eax, esp
    c.ecx = c.esp + 0x3Cu;  // 001D51BD lea ecx, [esp+0x3C]
    W32(c.esp + 0x30u, c.esp);  // 001D51C1 mov [esp+0x30], esp
    Push(c, c.ecx);  // 001D51C5 push ecx
    W32(c.eax, c.esi);  // 001D51C6 mov [eax], esi
    CallAt(c, 0x0018C650, 0x001D51CD);  // 001D51C8 call 0x0018C650
    c.esp = c.esp + 0x4u;  // 001D51CD add esp, 0x04
    c.edi = c.eax;  // 001D51D0 mov edi, eax
    c.eax = c.esp;  // 001D51D2 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001D51D4 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 001D51D8 mov [eax], esi
    CallAt(c, 0x00197650, 0x001D51DF);  // 001D51DA call 0x00197650
    c.edx = R32(c.edi);  // 001D51DF mov edx, [edi]
    c.esp = c.esp + 0x4u;  // 001D51E1 add esp, 0x04
    W32(c.eax, c.edx);  // 001D51E4 mov [eax], edx
    c.eax = R32(c.esp + 0x1Cu);  // 001D51E6 mov eax, [esp+0x1C]
    c.ebp = c.ebp + 1u;  // 001D51EA inc ebp
    goto loc_001D4FA4;  // 001D51EB jmp 0x001D4FA4
loc_001D51F0:
    Push(c, c.ecx);  // 001D51F0 push ecx
    c.eax = c.esp;  // 001D51F1 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001D51F3 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 001D51F7 mov [eax], esi
    CallAt(c, 0x001C98D0, 0x001D51FE);  // 001D51F9 call 0x001C98D0
    c.eax = c.esp;  // 001D51FE mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001D5200 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 001D5204 mov [eax], esi
    c.eax = c.esp + 0x3Cu;  // 001D5206 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 001D520A push eax
    CallAt(c, 0x0018C650, 0x001D5210);  // 001D520B call 0x0018C650
    c.ecx = R32(0x922EFCu);  // 001D5210 mov ecx, [0x00922EFC]
    LoadSS(c, 0, R32(c.eax));  // 001D5216 movss xmm0, dword ptr [eax]
    LoadSS(c, 1, R32(c.ecx + 0x9Cu));  // 001D521A movss xmm1, dword ptr [ecx+0x9C]
    c.esp = c.esp + 0x8u;  // 001D5222 add esp, 0x08
    if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_001D525E;  // 001D5228 jb 0x001D525E
    c.edx = c.esp + 0x64u;  // 001D522A lea edx, [esp+0x64]
    Push(c, 0x7F63F0u);  // 001D522E push 0x7F63F0
    Push(c, c.edx);  // 001D5233 push edx
    CallAt(c, 0x0011D7C0, 0x001D5239);  // 001D5234 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001D5239 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_001D525E;  // 001D523E jnz 0x001D525E
    Push(c, 0x807E5A80u);  // 001D5240 push 0x807E5A80
    Push(c, c.esi);  // 001D5245 push esi
    CallAt(c, R32(0x9221A4u), 0x001D524C);  // 001D5246 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 001D524C add esp, 0x08
loc_001D524F:
    c.esi = R32(c.esp + 0x58u);  // 001D524F mov esi, [esp+0x58]
    W32(c.esi, 0x0u);  // 001D5253 mov dword ptr [esi], 0x00
    goto loc_001D53E1;  // 001D5259 jmp 0x001D53E1
loc_001D525E:
    c.eax = R32(0x922EFCu);  // 001D525E mov eax, [0x00922EFC]
    c.eax = c.eax + 0x194u;  // 001D5263 add eax, 0x194
    Push(c, c.eax);  // 001D5268 push eax
    c.ecx = c.esp + 0x30u;  // 001D5269 lea ecx, [esp+0x30]
    CallAt(c, 0x0011D5E0, 0x001D5272);  // 001D526D call 0x0011D5E0
    c.ecx = c.esp + 0x2Cu;  // 001D5272 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011D640, 0x001D527B);  // 001D5276 call 0x0011D640
    c.edi = R32(c.esp + 0x1Cu);  // 001D527B mov edi, [esp+0x1C]
    Push(c, 0x0u);  // 001D527F push 0x00
    Push(c, 0x3E19999Au);  // 001D5281 push 0x3E19999A
    Push(c, 0x3F800000u);  // 001D5286 push 0x3F800000
    c.ecx = c.esp + 0x68u;  // 001D528B lea ecx, [esp+0x68]
    Push(c, c.edi);  // 001D528F push edi
    Push(c, c.ecx);  // 001D5290 push ecx
    CallAt(c, 0x0011F840, 0x001D5296);  // 001D5291 call 0x0011F840
    c.esp = c.esp + 0x14u;  // 001D5296 add esp, 0x14
    if (c.ebp == 0xA39D17DDu) goto loc_001D52B8;  // 001D529F jz 0x001D52B8
    if (c.ebp == 0x318FBE80u) goto loc_001D52B8;  // 001D52A7 jz 0x001D52B8
    if (c.ebp == 0x45963119u) goto loc_001D52B8;  // 001D52AF jz 0x001D52B8
    Push(c, 0x3E4CCCCDu);  // 001D52B1 push 0x3E4CCCCD
    goto loc_001D52BD;  // 001D52B6 jmp 0x001D52BD
loc_001D52B8:
    Push(c, 0x3F000000u);  // 001D52B8 push 0x3F000000
loc_001D52BD:
    CallAt(c, 0x0011E4F0, 0x001D52C2);  // 001D52BD call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 001D52C2 add esp, 0x04
    Push(c, 0x3F800000u);  // 001D52C5 push 0x3F800000
    Push(c, 0x0u);  // 001D52CA push 0x00
    Push(c, 0x3F800000u);  // 001D52CC push 0x3F800000
    Push(c, c.edi);  // 001D52D1 push edi
    c.edx = c.esp + 0x3Cu;  // 001D52D2 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 001D52D6 push edx
    c.eax = c.esp + 0x70u;  // 001D52D7 lea eax, [esp+0x70]
    Push(c, c.eax);  // 001D52DB push eax
    W32(c.esp + 0x44u, 0x1973C1FEu);  // 001D52DC mov dword ptr [esp+0x44], 0x1973C1FE
    CallAt(c, 0x0011F8A0, 0x001D52E9);  // 001D52E4 call 0x0011F8A0
    c.ecx = c.esp + 0x80u;  // 001D52E9 lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 001D52F0 push ecx
    CallAt(c, 0x0011A860, 0x001D52F6);  // 001D52F1 call 0x0011A860
    c.esp = c.esp + 0x1Cu;  // 001D52F6 add esp, 0x1C
    if ((c.eax & 0xFF) != 0) {  // 001D52FB jz 0x001D531D
        c.edx = c.esp + 0x3Cu;  // 001D52FD lea edx, [esp+0x3C]
        Push(c, c.edx);  // 001D5301 push edx
        c.ecx = c.esp + 0x6Cu;  // 001D5302 lea ecx, [esp+0x6C]
        CallAt(c, 0x00119DA0, 0x001D530B);  // 001D5306 call 0x00119DA0
        Push(c, c.eax);  // 001D530B push eax
        Push(c, 0x3F800000u);  // 001D530C push 0x3F800000
        Push(c, c.esi);  // 001D5311 push esi
        CallAt(c, R32(0x922698u), 0x001D5318);  // 001D5312 call [0x00922698]
        c.esp = c.esp + 0xCu;  // 001D5318 add esp, 0x0C
        goto loc_001D532C;  // 001D531B jmp 0x001D532C
    }
    Push(c, 0x3F800000u);  // 001D531D push 0x3F800000
    Push(c, c.esi);  // 001D5322 push esi
    CallAt(c, R32(0x92269Cu), 0x001D5329);  // 001D5323 call [0x0092269C]
    c.esp = c.esp + 0x8u;  // 001D5329 add esp, 0x08
loc_001D532C:
    Push(c, c.ecx);  // 001D532C push ecx
    c.eax = c.esp;  // 001D532D mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 001D532F mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 001D5333 mov [eax], esi
    CallAt(c, 0x001957E0, 0x001D533A);  // 001D5335 call 0x001957E0
    W32(c.eax, 0x1u);  // 001D533A mov dword ptr [eax], 0x01
    c.eax = c.esp;  // 001D5340 mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 001D5342 mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 001D5346 mov [eax], esi
    CallAt(c, 0x001905D0, 0x001D534D);  // 001D5348 call 0x001905D0
    c.edi = R32(c.eax);  // 001D534D mov edi, [eax]
    c.eax = c.esp;  // 001D534F mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 001D5351 mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 001D5355 mov [eax], esi
    CallAt(c, 0x001905D0, 0x001D535C);  // 001D5357 call 0x001905D0
    c.edi = c.edi - 1u;  // 001D535C dec edi
    W32(c.eax, c.edi);  // 001D535D mov [eax], edi
    c.eax = c.esp;  // 001D535F mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 001D5361 mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 001D5365 mov [eax], esi
    c.eax = c.esp + 0x60u;  // 001D5367 lea eax, [esp+0x60]
    Push(c, c.eax);  // 001D536B push eax
    CallAt(c, 0x001A2840, 0x001D5371);  // 001D536C call 0x001A2840
    LoadSS(c, 0, R32(0x83EC24u));  // 001D5371 movss xmm0, dword ptr [0x0083EC24]
    c.eax = R32(c.eax);  // 001D5379 mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 001D537B add esp, 0x08
    ua = c.ebp; ub = 0xA39D17DDu;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 001D5384 movss [esp+0x18], xmm0
    if (ua == ub) goto loc_001D53A3;  // 001D538A jz 0x001D53A3
    if (c.ebp == 0x318FBE80u) goto loc_001D53A3;  // 001D5392 jz 0x001D53A3
    if (c.ebp == 0x45963119u) goto loc_001D53A3;  // 001D539A jz 0x001D53A3
    c.ecx = R32(c.esp + 0x18u);  // 001D539C mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 001D53A0 push ecx
    goto loc_001D53A4;  // 001D53A1 jmp 0x001D53A4
loc_001D53A3:
    Push(c, c.eax);  // 001D53A3 push eax
loc_001D53A4:
    CallAt(c, 0x0011E4F0, 0x001D53A9);  // 001D53A4 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 001D53A9 add esp, 0x04
loc_001D53AC:
    c.edx = R32(0x8CF318u);  // 001D53AC mov edx, [0x008CF318]
    Push(c, 0x0u);  // 001D53B2 push 0x00
    Push(c, 0x3F800000u);  // 001D53B4 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 001D53B9 push 0x3E4CCCCD
    Push(c, 0x0u);  // 001D53BE push 0x00
    Push(c, c.edx);  // 001D53C0 push edx
    Push(c, c.esi);  // 001D53C1 push esi
    CallAt(c, R32(0x9225DCu), 0x001D53C8);  // 001D53C2 call [0x009225DC]
    Push(c, 0x807E5A80u);  // 001D53C8 push 0x807E5A80
    Push(c, c.esi);  // 001D53CD push esi
    CallAt(c, R32(0x9221A4u), 0x001D53D4);  // 001D53CE call [0x009221A4]
    c.esi = R32(c.esp + 0x78u);  // 001D53D4 mov esi, [esp+0x78]
    c.esp = c.esp + 0x20u;  // 001D53D8 add esp, 0x20
    W32(c.esi, 0x1u);  // 001D53DB mov dword ptr [esi], 0x01
loc_001D53E1:
    c.ecx = c.esp + 0x64u;  // 001D53E1 lea ecx, [esp+0x64]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 001D53E5 mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001D53F2);  // 001D53ED call 0x0011D640
    c.ecx = R32(c.esp + 0x48u);  // 001D53F2 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 001D53F6 pop edi
    c.eax = c.esi;  // 001D53F7 mov eax, esi
    c.esi = Pop(c);  // 001D53F9 pop esi
    c.ebp = Pop(c);  // 001D53FA pop ebp
    W32(c.fs_base, c.ecx);  // 001D53FB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001D5402 pop ebx
    c.esp = c.esp + 0x44u;  // 001D5403 add esp, 0x44
    return Ret(c);  // 001D5406 ret
}

// BroScr_AnimScript_Pain (001C7BE0): the pain script: the anim picked by the place hit, the stance, the movement and the cover, chance among those left, played with its note tracks; then the actor's fields put back
void BroScr_AnimScript_Pain(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 001C7BE0 push 0xFFFFFFFF
    Push(c, 0x3716BCu);  // 001C7BE2 push 0x3716BC
    c.eax = R32(c.fs_base);  // 001C7BE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001C7BED push eax
    W32(c.fs_base, c.esp);  // 001C7BEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 001C7BF5 sub esp, 0x1C
    Push(c, c.ebx);  // 001C7BF8 push ebx
    Push(c, c.ebp);  // 001C7BF9 push ebp
    Push(c, c.esi);  // 001C7BFA push esi
    c.esi = R32(c.esp + 0x38u);  // 001C7BFB mov esi, [esp+0x38]
    Push(c, c.edi);  // 001C7BFF push edi
    Push(c, 0x7B4E7F7u);  // 001C7C00 push 0x7B4E7F7
    Push(c, c.esi);  // 001C7C05 push esi
    CallAt(c, R32(0x922188u), 0x001C7C0C);  // 001C7C06 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 001C7C0C add esp, 0x08
    c.eax = 0x39894Eu;  // 001C7C0F mov eax, 0x39894E
    Push(c, c.eax);  // 001C7C14 push eax
    Push(c, c.ecx);  // 001C7C15 push ecx
    c.eax = c.esp;  // 001C7C16 mov eax, esp
    W32(c.eax, c.esi);  // 001C7C18 mov [eax], esi
    CallAt(c, 0x001A1F50, 0x001C7C1F);  // 001C7C1A call 0x001A1F50
    c.esp = c.esp + 0x4u;  // 001C7C1F add esp, 0x04
    c.eax = c.esp;  // 001C7C22 mov eax, esp
    W32(c.eax, c.esi);  // 001C7C24 mov [eax], esi
    CallAt(c, 0x001A2260, 0x001C7C2B);  // 001C7C26 call 0x001A2260
    c.ecx = c.esp;  // 001C7C2B mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001C7C2D mov [esp+0x24], esp
    Push(c, 0x831F68u);  // 001C7C31 push 0x831F68
    CallAt(c, 0x0011EB50, 0x001C7C3B);  // 001C7C36 call 0x0011EB50
    Push(c, c.ecx);  // 001C7C3B push ecx
    c.eax = c.esp;  // 001C7C3C mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001C7C3E mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001C7C42 mov [eax], esi
    CallAt(c, 0x001C70A0, 0x001C7C49);  // 001C7C44 call 0x001C70A0
    c.esp = c.esp + 0x4u;  // 001C7C49 add esp, 0x04
    c.eax = c.esp;  // 001C7C4C mov eax, esp
    W32(c.eax, c.esi);  // 001C7C4E mov [eax], esi
    c.eax = c.esp + 0x17u;  // 001C7C50 lea eax, [esp+0x17]
    W32(c.esp + 0x24u, c.esp);  // 001C7C54 mov [esp+0x24], esp
    Push(c, c.eax);  // 001C7C58 push eax
    CallAt(c, 0x00195190, 0x001C7C5E);  // 001C7C59 call 0x00195190
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 001C7C5E mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001C7C60 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 001C7C65 jz 0x001C7CA6
        Push(c, c.esi);  // 001C7C67 push esi
        CallAt(c, 0x0011DB20, 0x001C7C6D);  // 001C7C68 call 0x0011DB20
        c.edi = c.eax;  // 001C7C6D mov edi, eax
        c.esp = c.esp + 0x4u;  // 001C7C6F add esp, 0x04
        if (c.edi == 0) {  // 001C7C74 jnz 0x001C7C7B
            c.edi = 0x922E94u;  // 001C7C76 mov edi, 0x922E94
        }
        Push(c, 0xAD6D6FD5u);  // 001C7C7B push 0xAD6D6FD5
        c.ecx = c.edi;  // 001C7C80 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001C7C87);  // 001C7C82 call 0x0011DB70
        if (c.eax == 0) {  // 001C7C89 jnz 0x001C7C9D
            c.eax = R32(0x922EC0u);  // 001C7C8B mov eax, [0x00922EC0]
            Push(c, c.eax);  // 001C7C90 push eax
            Push(c, 0xAD6D6FD5u);  // 001C7C91 push 0xAD6D6FD5
            c.ecx = c.edi;  // 001C7C96 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001C7C9D);  // 001C7C98 call 0x0011EA10
        }
        if (R32(c.eax) == 0x0u) goto loc_001C860D;  // 001C7CA0 jz 0x001C860D
    }
    Push(c, c.esi);  // 001C7CA6 push esi
    CallAt(c, R32(0x922CD0u), 0x001C7CAD);  // 001C7CA7 call [0x00922CD0]
    Push(c, c.esi);  // 001C7CAD push esi
    c.edi = c.eax;  // 001C7CAE mov edi, eax
    CallAt(c, R32(0x922CE8u), 0x001C7CB6);  // 001C7CB0 call [0x00922CE8]
    c.esp = c.esp + 0x8u;  // 001C7CB6 add esp, 0x08
    Push(c, c.edi);  // 001C7CB9 push edi
    Push(c, c.eax);  // 001C7CBA push eax
    Push(c, c.ecx);  // 001C7CBB push ecx
    c.eax = c.esp;  // 001C7CBC mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001C7CBE mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001C7CC2 mov [eax], esi
    CallAt(c, 0x0019FA40, 0x001C7CC9);  // 001C7CC4 call 0x0019FA40
    Push(c, c.esi);  // 001C7CC9 push esi
    CallAt(c, R32(0x922DC0u), 0x001C7CD0);  // 001C7CCA call [0x00922DC0]
    c.esp = c.esp + 0x10u;  // 001C7CD0 add esp, 0x10
    if (c.eax != 0x738B1A5u) {  // 001C7CD8 jz 0x001C7CFC
        c.ecx = R32(0x8CEB20u);  // 001C7CDA mov ecx, [0x008CEB20]
        Push(c, 0x0u);  // 001C7CE0 push 0x00
        Push(c, 0x3F800000u);  // 001C7CE2 push 0x3F800000
        Push(c, 0x3DCCCCCDu);  // 001C7CE7 push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001C7CEC push 0x3F800000
        Push(c, c.ecx);  // 001C7CF1 push ecx
        Push(c, c.esi);  // 001C7CF2 push esi
        CallAt(c, R32(0x9225D8u), 0x001C7CF9);  // 001C7CF3 call [0x009225D8]
        c.esp = c.esp + 0x18u;  // 001C7CF9 add esp, 0x18
    }
    Push(c, c.esi);  // 001C7CFC push esi
    CallAt(c, 0x0011DB20, 0x001C7D02);  // 001C7CFD call 0x0011DB20
    c.edi = c.eax;  // 001C7D02 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001C7D04 add esp, 0x04
    if (c.edi == 0) {  // 001C7D09 jnz 0x001C7D10
        c.edi = 0x922E94u;  // 001C7D0B mov edi, 0x922E94
    }
    Push(c, 0xD82F7174u);  // 001C7D10 push 0xD82F7174
    c.ecx = c.edi;  // 001C7D15 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001C7D1C);  // 001C7D17 call 0x0011DB70
    if (c.eax == 0) {  // 001C7D1E jnz 0x001C7D32
        c.eax = R32(0x922EB4u);  // 001C7D20 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001C7D25 push eax
        Push(c, 0xD82F7174u);  // 001C7D26 push 0xD82F7174
        c.ecx = c.edi;  // 001C7D2B mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001C7D32);  // 001C7D2D call 0x0011EA10
    }
    if (R32(c.eax) != 0x36B1A5u) {  // 001C7D38 jz 0x001C7D93
        Push(c, c.esi);  // 001C7D3A push esi
        CallAt(c, 0x0011DB20, 0x001C7D40);  // 001C7D3B call 0x0011DB20
        c.edi = c.eax;  // 001C7D40 mov edi, eax
        c.esp = c.esp + 0x4u;  // 001C7D42 add esp, 0x04
        if (c.edi == 0) {  // 001C7D47 jnz 0x001C7D4E
            c.edi = 0x922E94u;  // 001C7D49 mov edi, 0x922E94
        }
        Push(c, 0xD82F7174u);  // 001C7D4E push 0xD82F7174
        c.ecx = c.edi;  // 001C7D53 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001C7D5A);  // 001C7D55 call 0x0011DB70
        if (c.eax == 0) {  // 001C7D5C jnz 0x001C7D70
            c.eax = R32(0x922EB4u);  // 001C7D5E mov eax, [0x00922EB4]
            Push(c, c.eax);  // 001C7D63 push eax
            Push(c, 0xD82F7174u);  // 001C7D64 push 0xD82F7174
            c.ecx = c.edi;  // 001C7D69 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001C7D70);  // 001C7D6B call 0x0011EA10
        }
        c.edx = R32(c.eax);  // 001C7D70 mov edx, [eax]
        Push(c, c.edx);  // 001C7D72 push edx
        Push(c, c.ecx);  // 001C7D73 push ecx
        c.eax = c.esp;  // 001C7D74 mov eax, esp
        W32(c.eax, c.esi);  // 001C7D76 mov [eax], esi
        c.eax = c.esp + 0x1Bu;  // 001C7D78 lea eax, [esp+0x1B]
        W32(c.esp + 0x28u, c.esp);  // 001C7D7C mov [esp+0x28], esp
        Push(c, c.eax);  // 001C7D80 push eax
        CallAt(c, 0x001C29C0, 0x001C7D86);  // 001C7D81 call 0x001C29C0
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001C7D86 mov cl, byte ptr [eax]
        c.esp = c.esp + 0xCu;  // 001C7D88 add esp, 0x0C
        if ((c.ecx & 0xFF) != 0) goto loc_001C860D;  // 001C7D8D jnz 0x001C860D
    }
    c.ecx = c.esp + 0x13u;  // 001C7D93 lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 001C7D97 push ecx
    Push(c, c.ecx);  // 001C7D98 push ecx
    c.eax = c.esp;  // 001C7D99 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001C7D9B mov [esp+0x28], esp
    Push(c, 0x18DBC0u);  // 001C7D9F push 0x18DBC0
    Push(c, 0x0u);  // 001C7DA4 push 0x00
    Push(c, 0x0u);  // 001C7DA6 push 0x00
    Push(c, 0x0u);  // 001C7DA8 push 0x00
    Push(c, 0x0u);  // 001C7DAA push 0x00
    W8(c.esp + 0x2Fu, uint8_t(0x0u));  // 001C7DAC mov byte ptr [esp+0x2F], 0x00
    W32(c.eax, c.esi);  // 001C7DB1 mov [eax], esi
    CallAt(c, 0x0052CB60, 0x001C7DB8);  // 001C7DB3 call 0x0052CB60
    Push(c, c.esi);  // 001C7DB8 push esi
    CallAt(c, 0x0011DB20, 0x001C7DBE);  // 001C7DB9 call 0x0011DB20
    c.edi = c.eax;  // 001C7DBE mov edi, eax
    c.esp = c.esp + 0x20u;  // 001C7DC0 add esp, 0x20
    if (c.edi == 0) {  // 001C7DC5 jnz 0x001C7DCC
        c.edi = 0x922E94u;  // 001C7DC7 mov edi, 0x922E94
    }
    Push(c, 0xB7F3F874u);  // 001C7DCC push 0xB7F3F874
    c.ecx = c.edi;  // 001C7DD1 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001C7DD8);  // 001C7DD3 call 0x0011DB70
    if (c.eax == 0) {  // 001C7DDA jnz 0x001C7DEE
        c.eax = R32(0x922EB4u);  // 001C7DDC mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001C7DE1 push eax
        Push(c, 0xB7F3F874u);  // 001C7DE2 push 0xB7F3F874
        c.ecx = c.edi;  // 001C7DE7 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001C7DEE);  // 001C7DE9 call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 001C7DEE mov edx, [eax]
    Push(c, c.esi);  // 001C7DF0 push esi
    W32(c.esp + 0x18u, c.edx);  // 001C7DF1 mov [esp+0x18], edx
    c.ebp = 0x385D90u;  // 001C7DF5 mov ebp, 0x385D90
    CallAt(c, R32(0x922DC0u), 0x001C7E00);  // 001C7DFA call [0x00922DC0]
    Push(c, c.esi);  // 001C7E00 push esi
    c.edi = c.eax;  // 001C7E01 mov edi, eax
    CallAt(c, R32(0x922B90u), 0x001C7E09);  // 001C7E03 call [0x00922B90]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001C7E09 cvtsi2ss xmm0, eax
    Push(c, c.esi);  // 001C7E0D push esi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 001C7E0E movss [esp+0x24], xmm0
    CallAt(c, R32(0x922CD0u), 0x001C7E1A);  // 001C7E14 call [0x00922CD0]
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 001C7E1A movss xmm0, dword ptr [esp+0x24]
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 001C7E20 cvtsi2ss xmm1, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 001C7E24 divss xmm0, xmm1
    Push(c, c.esi);  // 001C7E28 push esi
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001C7E29 movss [esp+0x28], xmm0
    CallAt(c, 0x0011DB20, 0x001C7E34);  // 001C7E2F call 0x0011DB20
    c.ebx = c.eax;  // 001C7E34 mov ebx, eax
    c.esp = c.esp + 0x10u;  // 001C7E36 add esp, 0x10
    if (c.ebx == 0) {  // 001C7E3B jnz 0x001C7E42
        c.ebx = 0x922E94u;  // 001C7E3D mov ebx, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001C7E42 push 0xCCEE5C1
    c.ecx = c.ebx;  // 001C7E47 mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x001C7E4E);  // 001C7E49 call 0x0011DB70
    if (c.eax == 0) {  // 001C7E50 jnz 0x001C7E64
        c.eax = R32(0x922EB4u);  // 001C7E52 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001C7E57 push eax
        Push(c, 0xCCEE5C1u);  // 001C7E58 push 0xCCEE5C1
        c.ecx = c.ebx;  // 001C7E5D mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x001C7E64);  // 001C7E5F call 0x0011EA10
    }
    ua = R32(c.eax); ub = 0x1C6CEu;
    c.ebx = 0x94D3B23Du;  // 001C7E6A mov ebx, 0x94D3B23D
    if (ua != ub) goto loc_001C8007;  // 001C7E6F jnz 0x001C8007
    Push(c, c.esi);  // 001C7E75 push esi
    CallAt(c, R32(0x922744u), 0x001C7E7C);  // 001C7E76 call [0x00922744]
    x87_push(c, double(F(0x83EB3Cu)));  // 001C7E7C fld [0x0083EB3C]
    c.esp = c.esp + 0x4u;  // 001C7E82 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001C7E85 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001C7E87 fstp st0
    if (!(da > db)) goto loc_001C8007;  // 001C7E89 jbe 0x001C8007
    Push(c, c.esi);  // 001C7E8F push esi
    CallAt(c, R32(0x922744u), 0x001C7E96);  // 001C7E90 call [0x00922744]
    x87_push(c, double(F(0x83EE2Cu)));  // 001C7E96 fld [0x0083EE2C]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 001C7E9C fxch st1
    c.esp = c.esp + 0x4u;  // 001C7E9E add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001C7EA1 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001C7EA3 fstp st0
    if (!(da > db)) goto loc_001C8007;  // 001C7EA5 jbe 0x001C8007
    Push(c, c.esi);  // 001C7EAB push esi
    CallAt(c, R32(0x922DC0u), 0x001C7EB2);  // 001C7EAC call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001C7EB2 add esp, 0x04
    if (c.eax != 0x70B89A4u) {  // 001C7EBA jz 0x001C7ED1
        Push(c, c.esi);  // 001C7EBC push esi
        CallAt(c, R32(0x922DC0u), 0x001C7EC3);  // 001C7EBD call [0x00922DC0]
        c.esp = c.esp + 0x4u;  // 001C7EC3 add esp, 0x04
        if (c.eax != 0xC1165808u) goto loc_001C8007;  // 001C7ECB jnz 0x001C8007
    }
    c.ecx = R32(c.esp + 0x18u);  // 001C7ED1 mov ecx, [esp+0x18]
    LoadSS(c, 0, R32(0x83EB20u));  // 001C7ED5 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x1Cu, c.ecx);  // 001C7EDD mov [esp+0x1C], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x1Cu)) {  // 001C7EE6 jbe 0x001C7EEF
        c.eax = 0x1u;  // 001C7EE8 mov eax, 0x01
        goto loc_001C7EF1;  // 001C7EED jmp 0x001C7EF1
    }
    c.eax = 0u;  // 001C7EEF xor eax, eax
loc_001C7EF1:
    c.xmm[1] = X86Xmm{};  // 001C7EF1 xorps xmm1, xmm1
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001C7EF4 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 001C7EFB lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001C7EFF jnp 0x001C7F73
        Push(c, c.esi);  // 001C7F01 push esi
        CallAt(c, R32(0x922DC0u), 0x001C7F08);  // 001C7F02 call [0x00922DC0]
        c.esp = c.esp + 0x4u;  // 001C7F08 add esp, 0x04
        ua = c.eax; ub = 0xC1165808u;
        Push(c, 0x3F800000u);  // 001C7F10 push 0x3F800000
        Push(c, 0x3DCCCCCDu);  // 001C7F15 push 0x3DCCCCCD
        c.edx = c.esp + 0x44u;  // 001C7F1A lea edx, [esp+0x44]
        c.ecx = c.esp + 0x20u;  // 001C7F1E lea ecx, [esp+0x20]
        W32(c.esp + 0x20u, c.ebx);  // 001C7F22 mov [esp+0x20], ebx
        Push(c, 0x3F800000u);  // 001C7F26 push 0x3F800000
        if (ua == ub) {  // 001C7F2B jnz 0x001C7F4C
            c.eax = R32(0x8CE754u);  // 001C7F2D mov eax, [0x008CE754]
            Push(c, c.eax);  // 001C7F32 push eax
            Push(c, c.ecx);  // 001C7F33 push ecx
            Push(c, c.edx);  // 001C7F34 push edx
            CallAt(c, 0x00181530, 0x001C7F3A);  // 001C7F35 call 0x00181530
            c.esp = c.esp + 0x18u;  // 001C7F3A add esp, 0x18
            c.ebp = 0x385D90u;  // 001C7F3D mov ebp, 0x385D90
            c.edi = 0xC1165808u;  // 001C7F42 mov edi, 0xC1165808
            goto loc_001C8534;  // 001C7F47 jmp 0x001C8534
        }
        c.eax = R32(0x8CF30Cu);  // 001C7F4C mov eax, [0x008CF30C]
        Push(c, c.eax);  // 001C7F51 push eax
        Push(c, c.ecx);  // 001C7F52 push ecx
        Push(c, c.edx);  // 001C7F53 push edx
        CallAt(c, 0x00181530, 0x001C7F59);  // 001C7F54 call 0x00181530
        c.esp = c.esp + 0x18u;  // 001C7F59 add esp, 0x18
        c.ebp = 0x385D90u;  // 001C7F5C mov ebp, 0x385D90
        W32(c.esp + 0x14u, 0x6088A8Cu);  // 001C7F61 mov dword ptr [esp+0x14], 0x6088A8C
        c.edi = 0x19669CD9u;  // 001C7F69 mov edi, 0x19669CD9
        goto loc_001C8534;  // 001C7F6E jmp 0x001C8534
    }
    LoadSS(c, 0, R32(0x83EBA8u));  // 001C7F73 movss xmm0, dword ptr [0x0083EBA8]
    W32(c.esp + 0x1Cu, c.ecx);  // 001C7F7B mov [esp+0x1C], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x1Cu)) {  // 001C7F84 jbe 0x001C7F8D
        c.eax = 0x1u;  // 001C7F86 mov eax, 0x01
        goto loc_001C7F8F;  // 001C7F8B jmp 0x001C7F8F
    }
    c.eax = 0u;  // 001C7F8D xor eax, eax
loc_001C7F8F:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001C7F8F cvtsi2ss xmm0, eax
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    Push(c, 0x3F800000u);  // 001C7F96 push 0x3F800000
    SetHigh8(c.eax, LahfOf(fa, fb));  // 001C7F9B lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    Push(c, 0x3DCCCCCDu);  // 001C7F9F push 0x3DCCCCCD
    c.edx = c.esp + 0x44u;  // 001C7FA4 lea edx, [esp+0x44]
    Push(c, 0x3F800000u);  // 001C7FA8 push 0x3F800000
    if (EvenParity(ua & ub)) {  // 001C7FAD jnp 0x001C7FDE
        c.eax = R32(0x8CF30Cu);  // 001C7FAF mov eax, [0x008CF30C]
        Push(c, c.eax);  // 001C7FB4 push eax
        c.ecx = c.esp + 0x28u;  // 001C7FB5 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 001C7FB9 push ecx
        Push(c, c.edx);  // 001C7FBA push edx
        W32(c.esp + 0x30u, c.ebx);  // 001C7FBB mov [esp+0x30], ebx
        CallAt(c, 0x00181530, 0x001C7FC4);  // 001C7FBF call 0x00181530
        c.esp = c.esp + 0x18u;  // 001C7FC4 add esp, 0x18
        c.ebp = 0x3A09EBu;  // 001C7FC7 mov ebp, 0x3A09EB
        W32(c.esp + 0x14u, 0x6088A8Cu);  // 001C7FCC mov dword ptr [esp+0x14], 0x6088A8C
        c.edi = 0x19669CD9u;  // 001C7FD4 mov edi, 0x19669CD9
        goto loc_001C8534;  // 001C7FD9 jmp 0x001C8534
    }
    c.eax = R32(0x8CD7DCu);  // 001C7FDE mov eax, [0x008CD7DC]
    c.ecx = R32(0x8CF66Cu);  // 001C7FE3 mov ecx, [0x008CF66C]
    Push(c, c.eax);  // 001C7FE9 push eax
    Push(c, c.ecx);  // 001C7FEA push ecx
    Push(c, c.edx);  // 001C7FEB push edx
    CallAt(c, 0x0011D010, 0x001C7FF1);  // 001C7FEC call 0x0011D010
    c.esp = c.esp + 0x18u;  // 001C7FF1 add esp, 0x18
    c.ecx = R32(c.esp + 0x2Cu);  // 001C7FF4 mov ecx, [esp+0x2C]
    W32(c.fs_base, c.ecx);  // 001C7FF8 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 001C7FFF pop edi
    c.esi = Pop(c);  // 001C8000 pop esi
    c.ebp = Pop(c);  // 001C8001 pop ebp
    c.ebx = Pop(c);  // 001C8002 pop ebx
    c.esp = c.esp + 0x28u;  // 001C8003 add esp, 0x28
    return Ret(c);  // 001C8006 ret
loc_001C8007:
    Push(c, c.esi);  // 001C8007 push esi
    CallAt(c, R32(0x922DC0u), 0x001C800E);  // 001C8008 call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001C800E add esp, 0x04
    if (c.eax > 0x738B1A5u) goto loc_001C84A8;  // 001C8016 jnbe 0x001C84A8
    if (c.eax == 0x738B1A5u) goto loc_001C8449;  // 001C801C jz 0x001C8449
    if (c.eax == 0x30880Bu) goto loc_001C841F;  // 001C8027 jz 0x001C841F
    if (c.eax != 0x70B89A4u) goto loc_001C84B6;  // 001C8032 jnz 0x001C84B6
    Push(c, c.esi);  // 001C8038 push esi
    CallAt(c, R32(0x922CE8u), 0x001C803F);  // 001C8039 call [0x00922CE8]
    c.esp = c.esp + 0x4u;  // 001C803F add esp, 0x04
    if (c.eax <= 0x78B45D51u) {  // 001C8047 jnbe 0x001C809C
        if (c.eax == 0x78B45D51u) goto loc_001C8245;  // 001C8049 jz 0x001C8245
        if (c.eax <= 0x1BB2433Du) {  // 001C8054 jnbe 0x001C807C
            if (c.eax == 0x1BB2433Du) goto loc_001C820F;  // 001C8056 jz 0x001C820F
            if (c.eax == 0x359844u) goto loc_001C8245;  // 001C8061 jz 0x001C8245
            if (c.eax == 0x36980Bu) goto loc_001C8245;  // 001C806C jz 0x001C8245
            ua = c.eax; ub = 0x1A2DDF3Du;
            goto loc_001C811C;  // 001C8077 jmp 0x001C811C
        }
        if (c.eax == 0x3CB25FB7u) goto loc_001C820F;  // 001C8081 jz 0x001C820F
        if (c.eax == 0x3D2DC3B7u) goto loc_001C820F;  // 001C808C jz 0x001C820F
        ua = c.eax; ub = 0x6DC2DEA5u;
        goto loc_001C811C;  // 001C8097 jmp 0x001C811C
    }
    if (c.eax <= 0xBCB2520Du) {  // 001C80A1 jnbe 0x001C8101
        if (c.eax == 0xBCB2520Du) goto loc_001C83DF;  // 001C80A3 jz 0x001C83DF
        if (c.eax == 0x792BC151u) goto loc_001C8245;  // 001C80AE jz 0x001C8245
        if (c.eax != 0x9A2DD287u) {  // 001C80B9 jz 0x001C80C2
            if (c.eax != 0x9BB24E87u) goto loc_001C8122;  // 001C80C0 jnz 0x001C8122
        }
        c.eax = R32(0x8CF4C8u);  // 001C80C2 mov eax, [0x008CF4C8]
        Push(c, 0x3F800000u);  // 001C80C7 push 0x3F800000
        Push(c, 0x3DCCCCCDu);  // 001C80CC push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001C80D1 push 0x3F800000
        Push(c, c.eax);  // 001C80D6 push eax
        c.ecx = c.esp + 0x28u;  // 001C80D7 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 001C80DB push ecx
        c.edx = c.esp + 0x50u;  // 001C80DC lea edx, [esp+0x50]
        Push(c, c.edx);  // 001C80E0 push edx
        W32(c.esp + 0x30u, c.ebx);  // 001C80E1 mov [esp+0x30], ebx
        CallAt(c, 0x0011F8A0, 0x001C80EA);  // 001C80E5 call 0x0011F8A0
        c.esp = c.esp + 0x18u;  // 001C80EA add esp, 0x18
        c.eax = c.esp + 0x3Cu;  // 001C80ED lea eax, [esp+0x3C]
        Push(c, c.eax);  // 001C80F1 push eax
        Push(c, c.ecx);  // 001C80F2 push ecx
        c.edi = 0x70B89A4u;  // 001C80F3 mov edi, 0x70B89A4
        W32(c.esp + 0x20u, c.esp);  // 001C80F8 mov [esp+0x20], esp
        goto loc_001C8508;  // 001C80FC jmp 0x001C8508
    }
    if (c.eax == 0xBD2DCE0Du) goto loc_001C83DF;  // 001C8106 jz 0x001C83DF
    if (c.eax == 0xD667B8D4u) goto loc_001C8245;  // 001C8111 jz 0x001C8245
    ua = c.eax; ub = 0xEDCC9BB6u;
loc_001C811C:
    if (ua == ub) goto loc_001C820F;  // 001C811C jz 0x001C820F
loc_001C8122:
    Push(c, 0x64u);  // 001C8122 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001C812A);  // 001C8124 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001C812A add esp, 0x04
    c.ecx = 0u;  // 001C812D xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x19u)) ? 1u : 0u);  // 001C8132 setl cl
    Push(c, 0x3F800000u);  // 001C8135 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001C813A push 0x3DCCCCCD
    W32(c.esp + 0x20u, c.ebx);  // 001C813F mov [esp+0x20], ebx
    Push(c, 0x3F800000u);  // 001C8143 push 0x3F800000
    if (c.ecx != 0) {  // 001C814A jz 0x001C8179
        c.ecx = R32(0x8CF4C8u);  // 001C814C mov ecx, [0x008CF4C8]
        Push(c, c.ecx);  // 001C8152 push ecx
        c.edx = c.esp + 0x28u;  // 001C8153 lea edx, [esp+0x28]
        Push(c, c.edx);  // 001C8157 push edx
        c.eax = c.esp + 0x50u;  // 001C8158 lea eax, [esp+0x50]
        Push(c, c.eax);  // 001C815C push eax
        CallAt(c, 0x0011F8A0, 0x001C8162);  // 001C815D call 0x0011F8A0
        c.esp = c.esp + 0x18u;  // 001C8162 add esp, 0x18
        c.ecx = c.esp + 0x3Cu;  // 001C8165 lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 001C8169 push ecx
        Push(c, c.ecx);  // 001C816A push ecx
        c.edi = 0x70B89A4u;  // 001C816B mov edi, 0x70B89A4
        W32(c.esp + 0x20u, c.esp);  // 001C8170 mov [esp+0x20], esp
        goto loc_001C8508;  // 001C8174 jmp 0x001C8508
    }
    c.ecx = 0u;  // 001C8179 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x32u)) ? 1u : 0u);  // 001C817E setl cl
    if (c.ecx != 0) {  // 001C8183 jz 0x001C81B2
        c.edx = R32(0x8CF4D4u);  // 001C8185 mov edx, [0x008CF4D4]
        Push(c, c.edx);  // 001C818B push edx
        c.eax = c.esp + 0x28u;  // 001C818C lea eax, [esp+0x28]
        Push(c, c.eax);  // 001C8190 push eax
        c.ecx = c.esp + 0x50u;  // 001C8191 lea ecx, [esp+0x50]
        Push(c, c.ecx);  // 001C8195 push ecx
        CallAt(c, 0x0011F8A0, 0x001C819B);  // 001C8196 call 0x0011F8A0
        c.esp = c.esp + 0x18u;  // 001C819B add esp, 0x18
        c.edx = c.esp + 0x3Cu;  // 001C819E lea edx, [esp+0x3C]
        Push(c, c.edx);  // 001C81A2 push edx
        Push(c, c.ecx);  // 001C81A3 push ecx
        c.edi = 0x70B89A4u;  // 001C81A4 mov edi, 0x70B89A4
        W32(c.esp + 0x20u, c.esp);  // 001C81A9 mov [esp+0x20], esp
        goto loc_001C8508;  // 001C81AD jmp 0x001C8508
    }
    c.ecx = 0u;  // 001C81B2 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x4Bu)) ? 1u : 0u);  // 001C81B7 setl cl
    c.eax = c.ecx;  // 001C81BA mov eax, ecx
    if (c.eax != 0) {  // 001C81BE jz 0x001C81E8
        c.edx = R32(0x8CF4E0u);  // 001C81C0 mov edx, [0x008CF4E0]
        Push(c, c.edx);  // 001C81C6 push edx
        c.eax = c.esp + 0x28u;  // 001C81C7 lea eax, [esp+0x28]
        Push(c, c.eax);  // 001C81CB push eax
        c.ecx = c.esp + 0x50u;  // 001C81CC lea ecx, [esp+0x50]
        Push(c, c.ecx);  // 001C81D0 push ecx
        CallAt(c, 0x0011F8A0, 0x001C81D6);  // 001C81D1 call 0x0011F8A0
        c.esp = c.esp + 0x18u;  // 001C81D6 add esp, 0x18
        c.edx = c.esp + 0x3Cu;  // 001C81D9 lea edx, [esp+0x3C]
        Push(c, c.edx);  // 001C81DD push edx
        Push(c, c.ecx);  // 001C81DE push ecx
        W32(c.esp + 0x20u, c.esp);  // 001C81DF mov [esp+0x20], esp
        goto loc_001C8503;  // 001C81E3 jmp 0x001C8503
    }
    c.eax = R32(0x8CF4BCu);  // 001C81E8 mov eax, [0x008CF4BC]
    Push(c, c.eax);  // 001C81ED push eax
    c.ecx = c.esp + 0x28u;  // 001C81EE lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 001C81F2 push ecx
    c.edx = c.esp + 0x50u;  // 001C81F3 lea edx, [esp+0x50]
    Push(c, c.edx);  // 001C81F7 push edx
    CallAt(c, 0x0011F8A0, 0x001C81FD);  // 001C81F8 call 0x0011F8A0
    c.esp = c.esp + 0x18u;  // 001C81FD add esp, 0x18
    c.eax = c.esp + 0x3Cu;  // 001C8200 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 001C8204 push eax
    Push(c, c.ecx);  // 001C8205 push ecx
    W32(c.esp + 0x20u, c.esp);  // 001C8206 mov [esp+0x20], esp
    goto loc_001C8503;  // 001C820A jmp 0x001C8503
loc_001C820F:
    c.ecx = R32(0x8CF4ECu);  // 001C820F mov ecx, [0x008CF4EC]
    Push(c, 0x3F800000u);  // 001C8215 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001C821A push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001C821F push 0x3F800000
    Push(c, c.ecx);  // 001C8224 push ecx
    c.edx = c.esp + 0x28u;  // 001C8225 lea edx, [esp+0x28]
    Push(c, c.edx);  // 001C8229 push edx
    c.eax = c.esp + 0x50u;  // 001C822A lea eax, [esp+0x50]
    Push(c, c.eax);  // 001C822E push eax
    W32(c.esp + 0x30u, c.ebx);  // 001C822F mov [esp+0x30], ebx
    CallAt(c, 0x00181530, 0x001C8238);  // 001C8233 call 0x00181530
    c.esp = c.esp + 0x18u;  // 001C8238 add esp, 0x18
    c.edi = 0xC1165808u;  // 001C823B mov edi, 0xC1165808
    goto loc_001C8534;  // 001C8240 jmp 0x001C8534
loc_001C8245:
    c.ecx = R32(c.esp + 0x18u);  // 001C8245 mov ecx, [esp+0x18]
    LoadSS(c, 0, R32(0x83EB20u));  // 001C8249 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x1Cu, c.ecx);  // 001C8251 mov [esp+0x1C], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x1Cu)) {  // 001C825A jbe 0x001C8263
        c.eax = 0x1u;  // 001C825C mov eax, 0x01
        goto loc_001C8265;  // 001C8261 jmp 0x001C8265
    }
    c.eax = 0u;  // 001C8263 xor eax, eax
loc_001C8265:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001C8265 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001C8270 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001C835A;  // 001C8274 jnp 0x001C835A
    c.edx = R32(0x922EFCu);  // 001C827A mov edx, [0x00922EFC]
    c.eax = R32(c.edx + 0x9Cu);  // 001C8280 mov eax, [edx+0x9C]
    Push(c, c.ecx);  // 001C8286 push ecx
    W32(c.esp + 0x1Cu, c.eax);  // 001C8287 mov [esp+0x1C], eax
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 001C828B movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x7BD0C8u));  // 001C8291 mulss xmm0, [0x007BD0C8]
    c.eax = c.esp;  // 001C8299 mov eax, esp
    c.ecx = c.esp + 0x2Cu;  // 001C829B lea ecx, [esp+0x2C]
    W32(c.esp + 0x28u, c.esp);  // 001C829F mov [esp+0x28], esp
    Push(c, c.ecx);  // 001C82A3 push ecx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 001C82A4 movss [esp+0x20], xmm0
    W32(c.eax, c.esi);  // 001C82AA mov [eax], esi
    CallAt(c, 0x0018C650, 0x001C82B1);  // 001C82AC call 0x0018C650
    c.eax = R32(c.eax);  // 001C82B1 mov eax, [eax]
    c.edx = R32(c.esp + 0x20u);  // 001C82B3 mov edx, [esp+0x20]
    W32(c.esp + 0x24u, c.eax);  // 001C82B7 mov [esp+0x24], eax
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 001C82BB movss xmm0, dword ptr [esp+0x24]
    c.esp = c.esp + 0x8u;  // 001C82C1 add esp, 0x08
    W32(c.esp + 0x18u, c.edx);  // 001C82C4 mov [esp+0x18], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x18u)) {  // 001C82CD jbe 0x001C82D6
        c.eax = 0x1u;  // 001C82CF mov eax, 0x01
        goto loc_001C82D8;  // 001C82D4 jmp 0x001C82D8
    }
    c.eax = 0u;  // 001C82D6 xor eax, eax
loc_001C82D8:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001C82D8 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001C82E3 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001C835A;  // 001C82E7 jnp 0x001C835A
    Push(c, 0x64u);  // 001C82E9 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001C82F1);  // 001C82EB call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001C82F1 add esp, 0x04
    c.ecx = 0u;  // 001C82F4 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x32u)) ? 1u : 0u);  // 001C82F9 setl cl
    Push(c, 0x3F800000u);  // 001C82FC push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001C8301 push 0x3DCCCCCD
    W32(c.esp + 0x20u, c.ebx);  // 001C8306 mov [esp+0x20], ebx
    Push(c, 0x3F800000u);  // 001C830A push 0x3F800000
    c.eax = c.ecx;  // 001C830F mov eax, ecx
    if (c.eax != 0) {  // 001C8313 jz 0x001C8338
        c.edx = R32(0x8CF4E0u);  // 001C8315 mov edx, [0x008CF4E0]
        Push(c, c.edx);  // 001C831B push edx
        c.eax = c.esp + 0x28u;  // 001C831C lea eax, [esp+0x28]
        Push(c, c.eax);  // 001C8320 push eax
        c.ecx = c.esp + 0x50u;  // 001C8321 lea ecx, [esp+0x50]
        Push(c, c.ecx);  // 001C8325 push ecx
        CallAt(c, 0x0011F8A0, 0x001C832B);  // 001C8326 call 0x0011F8A0
        c.esp = c.esp + 0x18u;  // 001C832B add esp, 0x18
        c.edx = c.esp + 0x3Cu;  // 001C832E lea edx, [esp+0x3C]
        Push(c, c.edx);  // 001C8332 push edx
        goto loc_001C84FE;  // 001C8333 jmp 0x001C84FE
    }
    c.eax = R32(0x8CF4BCu);  // 001C8338 mov eax, [0x008CF4BC]
    Push(c, c.eax);  // 001C833D push eax
    c.ecx = c.esp + 0x28u;  // 001C833E lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 001C8342 push ecx
    c.edx = c.esp + 0x50u;  // 001C8343 lea edx, [esp+0x50]
    Push(c, c.edx);  // 001C8347 push edx
    CallAt(c, 0x0011F8A0, 0x001C834D);  // 001C8348 call 0x0011F8A0
    c.esp = c.esp + 0x18u;  // 001C834D add esp, 0x18
    c.eax = c.esp + 0x3Cu;  // 001C8350 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 001C8354 push eax
    goto loc_001C84FE;  // 001C8355 jmp 0x001C84FE
loc_001C835A:
    Push(c, 0x64u);  // 001C835A push 0x64
    CallAt(c, R32(0x92222Cu), 0x001C8362);  // 001C835C call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001C8362 add esp, 0x04
    c.ecx = 0u;  // 001C8365 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x32u)) ? 1u : 0u);  // 001C836A setnle cl
    Push(c, 0x3F800000u);  // 001C836D push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001C8372 push 0x3DCCCCCD
    W32(c.esp + 0x20u, c.ebx);  // 001C8377 mov [esp+0x20], ebx
    Push(c, 0x3F800000u);  // 001C837B push 0x3F800000
    c.eax = c.ecx;  // 001C8380 mov eax, ecx
    if (c.eax != 0) {  // 001C8384 jz 0x001C83B3
        c.edx = R32(0x8CF4C8u);  // 001C8386 mov edx, [0x008CF4C8]
        Push(c, c.edx);  // 001C838C push edx
        c.eax = c.esp + 0x28u;  // 001C838D lea eax, [esp+0x28]
        Push(c, c.eax);  // 001C8391 push eax
        c.ecx = c.esp + 0x50u;  // 001C8392 lea ecx, [esp+0x50]
        Push(c, c.ecx);  // 001C8396 push ecx
        CallAt(c, 0x0011F8A0, 0x001C839C);  // 001C8397 call 0x0011F8A0
        c.esp = c.esp + 0x18u;  // 001C839C add esp, 0x18
        c.edx = c.esp + 0x3Cu;  // 001C839F lea edx, [esp+0x3C]
        Push(c, c.edx);  // 001C83A3 push edx
        Push(c, c.ecx);  // 001C83A4 push ecx
        c.edi = 0x70B89A4u;  // 001C83A5 mov edi, 0x70B89A4
        W32(c.esp + 0x2Cu, c.esp);  // 001C83AA mov [esp+0x2C], esp
        goto loc_001C8508;  // 001C83AE jmp 0x001C8508
    }
    c.eax = R32(0x8CF4D4u);  // 001C83B3 mov eax, [0x008CF4D4]
    Push(c, c.eax);  // 001C83B8 push eax
    c.ecx = c.esp + 0x28u;  // 001C83B9 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 001C83BD push ecx
    c.edx = c.esp + 0x50u;  // 001C83BE lea edx, [esp+0x50]
    Push(c, c.edx);  // 001C83C2 push edx
    CallAt(c, 0x0011F8A0, 0x001C83C8);  // 001C83C3 call 0x0011F8A0
    c.esp = c.esp + 0x18u;  // 001C83C8 add esp, 0x18
    c.eax = c.esp + 0x3Cu;  // 001C83CB lea eax, [esp+0x3C]
    Push(c, c.eax);  // 001C83CF push eax
    Push(c, c.ecx);  // 001C83D0 push ecx
    c.edi = 0x70B89A4u;  // 001C83D1 mov edi, 0x70B89A4
    W32(c.esp + 0x2Cu, c.esp);  // 001C83D6 mov [esp+0x2C], esp
    goto loc_001C8508;  // 001C83DA jmp 0x001C8508
loc_001C83DF:
    c.ecx = R32(0x8CF4D4u);  // 001C83DF mov ecx, [0x008CF4D4]
    Push(c, 0x3F800000u);  // 001C83E5 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001C83EA push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001C83EF push 0x3F800000
    Push(c, c.ecx);  // 001C83F4 push ecx
    c.edx = c.esp + 0x28u;  // 001C83F5 lea edx, [esp+0x28]
    Push(c, c.edx);  // 001C83F9 push edx
    c.eax = c.esp + 0x50u;  // 001C83FA lea eax, [esp+0x50]
    Push(c, c.eax);  // 001C83FE push eax
    W32(c.esp + 0x30u, c.ebx);  // 001C83FF mov [esp+0x30], ebx
    CallAt(c, 0x0011F8A0, 0x001C8408);  // 001C8403 call 0x0011F8A0
    c.esp = c.esp + 0x18u;  // 001C8408 add esp, 0x18
    c.ecx = c.esp + 0x3Cu;  // 001C840B lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 001C840F push ecx
    Push(c, c.ecx);  // 001C8410 push ecx
    c.edi = 0x70B89A4u;  // 001C8411 mov edi, 0x70B89A4
    W32(c.esp + 0x2Cu, c.esp);  // 001C8416 mov [esp+0x2C], esp
    goto loc_001C8508;  // 001C841A jmp 0x001C8508
loc_001C841F:
    c.edx = R32(0x8CD7ACu);  // 001C841F mov edx, [0x008CD7AC]
    Push(c, 0x0u);  // 001C8425 push 0x00
    Push(c, 0x3F800000u);  // 001C8427 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001C842C push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001C8431 push 0x3F800000
    Push(c, c.edx);  // 001C8436 push edx
    Push(c, c.ebx);  // 001C8437 push ebx
    Push(c, c.esi);  // 001C8438 push esi
    CallAt(c, R32(0x9225E0u), 0x001C843F);  // 001C8439 call [0x009225E0]
    c.edi = 0xC1165808u;  // 001C843F mov edi, 0xC1165808
    goto loc_001C8531;  // 001C8444 jmp 0x001C8531
loc_001C8449:
    Push(c, 0x2u);  // 001C8449 push 0x02
    CallAt(c, R32(0x92222Cu), 0x001C8451);  // 001C844B call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001C8451 add esp, 0x04
    Push(c, 0x0u);  // 001C8454 push 0x00
    Push(c, 0x3F800000u);  // 001C8456 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001C845B push 0x3DCCCCCD
    ua = c.eax;
    c.eax = R32(0x8CF150u);  // 001C8462 mov eax, [0x008CF150]
    Push(c, 0x3F800000u);  // 001C8467 push 0x3F800000
    if (ua != 0) {  // 001C846C jz 0x001C8473
        c.eax = R32(0x8CF15Cu);  // 001C846E mov eax, [0x008CF15C]
    }
    Push(c, c.eax);  // 001C8473 push eax
    Push(c, c.ebx);  // 001C8474 push ebx
    Push(c, c.esi);  // 001C8475 push esi
    CallAt(c, R32(0x9225E0u), 0x001C847C);  // 001C8476 call [0x009225E0]
    c.ecx = R32(0x8CF1C8u);  // 001C847C mov ecx, [0x008CF1C8]
    c.edx = R32(0x8CF1D4u);  // 001C8482 mov edx, [0x008CF1D4]
    Push(c, 0x3F800000u);  // 001C8488 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001C848D push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001C8492 push 0x3F800000
    Push(c, c.ecx);  // 001C8497 push ecx
    Push(c, c.edx);  // 001C8498 push edx
    Push(c, c.esi);  // 001C8499 push esi
    CallAt(c, R32(0x9226BCu), 0x001C84A0);  // 001C849A call [0x009226BC]
    c.esp = c.esp + 0x34u;  // 001C84A0 add esp, 0x34
    goto loc_001C8534;  // 001C84A3 jmp 0x001C8534
loc_001C84A8:
    if (c.eax == 0x19669CD9u) goto loc_001C84CF;  // 001C84AD jz 0x001C84CF
    if (c.eax == 0xC1165808u) goto loc_001C84CF;  // 001C84B4 jz 0x001C84CF
loc_001C84B6:
    Push(c, 0x8267CCu);  // 001C84B6 push 0x8267CC
    c.ecx = c.esp + 0x24u;  // 001C84BB lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x001C84C4);  // 001C84BF call 0x0011EB50
    c.ecx = c.esp + 0x20u;  // 001C84C4 lea ecx, [esp+0x20]
    CallAt(c, 0x0011D640, 0x001C84CD);  // 001C84C8 call 0x0011D640
    goto loc_001C8534;  // 001C84CD jmp 0x001C8534
loc_001C84CF:
    Push(c, 0x2u);  // 001C84CF push 0x02
    CallAt(c, R32(0x92222Cu), 0x001C84D7);  // 001C84D1 call [0x0092222C]
    c.eax = R32(0x8CE5E0u);  // 001C84D7 mov eax, [0x008CE5E0]
    Push(c, 0x0u);  // 001C84DC push 0x00
    Push(c, 0x3F800000u);  // 001C84DE push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001C84E3 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001C84E8 push 0x3F800000
    Push(c, c.eax);  // 001C84ED push eax
    Push(c, c.ebx);  // 001C84EE push ebx
    Push(c, c.esi);  // 001C84EF push esi
    CallAt(c, R32(0x9225E0u), 0x001C84F6);  // 001C84F0 call [0x009225E0]
    c.esp = c.esp + 0x20u;  // 001C84F6 add esp, 0x20
    c.ecx = c.esp + 0x3Cu;  // 001C84F9 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 001C84FD push ecx
loc_001C84FE:
    Push(c, c.ecx);  // 001C84FE push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 001C84FF mov [esp+0x2C], esp
loc_001C8503:
    c.edi = 0xC1165808u;  // 001C8503 mov edi, 0xC1165808
loc_001C8508:
    LoadSS(c, 0, R32(0x83ECA0u));  // 001C8508 movss xmm0, dword ptr [0x0083ECA0]
    c.eax = c.esp;  // 001C8510 mov eax, esp
    Push(c, 0x19F9D0u);  // 001C8512 push 0x19F9D0
    Push(c, 0x0u);  // 001C8517 push 0x00
    Push(c, 0x0u);  // 001C8519 push 0x00
    Push(c, 0x0u);  // 001C851B push 0x00
    Push(c, 0x0u);  // 001C851D push 0x00
    W32(c.eax, c.esi);  // 001C851F mov [eax], esi
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 001C8521 movss [esp+0x58], xmm0
    c.ebp = 0x385D90u;  // 001C8527 mov ebp, 0x385D90
    CallAt(c, 0x001E5370, 0x001C8531);  // 001C852C call 0x001E5370
loc_001C8531:
    c.esp = c.esp + 0x1Cu;  // 001C8531 add esp, 0x1C
loc_001C8534:
    Push(c, 0x83ADECu);  // 001C8534 push 0x83ADEC
    c.ecx = c.esp + 0x40u;  // 001C8539 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x001C8542);  // 001C853D call 0x0011EB50
    Push(c, 0x0u);  // 001C8542 push 0x00
    Push(c, 0x0u);  // 001C8544 push 0x00
    c.edx = c.esp + 0x44u;  // 001C8546 lea edx, [esp+0x44]
    Push(c, c.edx);  // 001C854A push edx
    Push(c, c.esi);  // 001C854B push esi
    W32(c.esp + 0x44u, 0x0u);  // 001C854C mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x922740u), 0x001C855A);  // 001C8554 call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001C855A add esp, 0x10
    c.ecx = c.esp + 0x3Cu;  // 001C855D lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 001C8561 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001C856E);  // 001C8569 call 0x0011D640
    Push(c, c.ecx);  // 001C856E push ecx
    c.ecx = c.esp;  // 001C856F mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 001C8571 mov [esp+0x40], esp
    Push(c, 0x922E90u);  // 001C8575 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001C857F);  // 001C857A call 0x0011D5E0
    Push(c, 0x0u);  // 001C857F push 0x00
    c.eax = c.ebx;  // 001C8581 mov eax, ebx
    Push(c, c.eax);  // 001C8583 push eax
    Push(c, c.ecx);  // 001C8584 push ecx
    c.eax = c.esp;  // 001C8585 mov eax, esp
    W32(c.eax, c.esi);  // 001C8587 mov [eax], esi
    c.eax = c.esp + 0x4Cu;  // 001C8589 lea eax, [esp+0x4C]
    W32(c.esp + 0x38u, c.esp);  // 001C858D mov [esp+0x38], esp
    Push(c, c.eax);  // 001C8591 push eax
    CallAt(c, 0x001ADA20, 0x001C8597);  // 001C8592 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001C8597 add esp, 0x14
    c.ecx = c.esp + 0x3Cu;  // 001C859A lea ecx, [esp+0x3C]
    CallAt(c, 0x0011D640, 0x001C85A3);  // 001C859E call 0x0011D640
    Push(c, c.edi);  // 001C85A3 push edi
    Push(c, c.esi);  // 001C85A4 push esi
    CallAt(c, R32(0x922DC4u), 0x001C85AB);  // 001C85A5 call [0x00922DC4]
    c.esp = c.esp + 0x4u;  // 001C85AB add esp, 0x04
    c.eax = c.esp;  // 001C85AE mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001C85B0 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001C85B4 mov [eax], esi
    CallAt(c, 0x00190DD0, 0x001C85BB);  // 001C85B6 call 0x00190DD0
    W32(c.eax, c.ebp);  // 001C85BB mov [eax], ebp
    c.eax = c.esp;  // 001C85BD mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001C85BF mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001C85C3 mov [eax], esi
    CallAt(c, 0x00190960, 0x001C85CA);  // 001C85C5 call 0x00190960
    c.ecx = R32(c.esp + 0x18u);  // 001C85CA mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 001C85CE add esp, 0x04
    W32(c.eax, c.ecx);  // 001C85D1 mov [eax], ecx
    Push(c, 0x83ADDCu);  // 001C85D3 push 0x83ADDC
    c.ecx = c.esp + 0x20u;  // 001C85D8 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x001C85E1);  // 001C85DC call 0x0011EB50
    Push(c, 0x0u);  // 001C85E1 push 0x00
    Push(c, 0x0u);  // 001C85E3 push 0x00
    c.edx = c.esp + 0x24u;  // 001C85E5 lea edx, [esp+0x24]
    Push(c, c.edx);  // 001C85E9 push edx
    Push(c, c.esi);  // 001C85EA push esi
    W32(c.esp + 0x44u, 0x1u);  // 001C85EB mov dword ptr [esp+0x44], 0x01
    CallAt(c, R32(0x922740u), 0x001C85F9);  // 001C85F3 call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001C85F9 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 001C85FC lea ecx, [esp+0x1C]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 001C8600 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001C860D);  // 001C8608 call 0x0011D640
loc_001C860D:
    c.ecx = R32(c.esp + 0x2Cu);  // 001C860D mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 001C8611 pop edi
    c.esi = Pop(c);  // 001C8612 pop esi
    c.ebp = Pop(c);  // 001C8613 pop ebp
    W32(c.fs_base, c.ecx);  // 001C8614 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001C861B pop ebx
    c.esp = c.esp + 0x28u;  // 001C861C add esp, 0x28
    return Ret(c);  // 001C861F ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(001C6040) { decomp::Bro_combat__rechamber(ctx); }
DECOMP_FUNC(001D3210) { decomp::BroScr_CornerBCrouchRun2AlertLeft(ctx); }
DECOMP_FUNC(001C0460) { decomp::BroScr_StopCoverCrouchIdle(ctx); }
DECOMP_FUNC(001D2A80) { decomp::BroScr_CornerCrouchRun2AlertLeft(ctx); }
DECOMP_FUNC(001B3990) { decomp::BroScr_HangarChainUpdateLoop(ctx); }
DECOMP_FUNC(001D1960) { decomp::BroScr_CornerRun2AlertLeft(ctx); }
DECOMP_FUNC(001CF8B0) { decomp::BroScr_CornerRun2AlertRight(ctx); }
DECOMP_FUNC(001DC0C0) { decomp::Bro_cover_stand__cover_stand(ctx); }
DECOMP_FUNC(001D10D0) { decomp::BroScr_CornerBCrouchRun2AlertRight(ctx); }
DECOMP_FUNC(001DE080) { decomp::Bro_combat__RangedCombat(ctx); }
DECOMP_FUNC(001A9BF0) { decomp::BroScr_Exploder(ctx); }
DECOMP_FUNC(001D00C0) { decomp::BroScr_CornerBRun2AlertRight(ctx); }
DECOMP_FUNC(0019E5C0) { decomp::BroScr_HeadLookThink(ctx); }
DECOMP_FUNC(001D2160) { decomp::BroScr_CornerBRun2AlertLeft(ctx); }
DECOMP_FUNC(001CDB60) { decomp::BroScr_MeleeCharge(ctx); }
DECOMP_FUNC(001D4A40) { decomp::BroScr_CoverShootBehavior(ctx); }
DECOMP_FUNC(001C7BE0) { decomp::BroScr_AnimScript_Pain(ctx); }
