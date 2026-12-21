// script / EILEDORF mission section, agent 1 round 83: eiledorf level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_eiledorf_Wait_75B340 (0075B340): a piece of FUN_0075ac00 (+0x740); the texts targetname, cemetery_gate_chain, pgm58, pgm59, pgm61, cemetary_germans1, cemetery_e_chain, cemetary_germans2a, cemetery_se_obj_spot, cemetery_se_chain, cemetary_germans2, cemetary_sw_chain, cemetery_sw_obj_spot; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_7497F0, BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_749A00, Scr_WaitTill, FUN_0074ae00; the script interface's 0x922928, 0x92216C, 0x9221CC, 0x922618, 0x922B94, 0x922DF4, 0x922688, 0x922238, 0x922B20, 0x922B90, 0x922558, 0x9221A4, 0x92268C, 0x9221C4, 0x9222CC; an SEH frame
void BroLvl_eiledorf_Wait_75B340(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0075B340 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0075B346 push 0xFFFFFFFF
    Push(c, 0x3676AEu);  // 0075B348 push 0x3676AE
    Push(c, c.eax);  // 0075B34D push eax
    c.eax = R32(0x922030u);  // 0075B34E mov eax, [0x00922030]
    W32(c.fs_base, c.esp);  // 0075B353 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 0075B35A sub esp, 0x3C
    Push(c, c.ebx);  // 0075B35D push ebx
    Push(c, c.ebp);  // 0075B35E push ebp
    c.ebp = 0u;  // 0075B35F xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    Push(c, c.esi);  // 0075B363 push esi
    Push(c, c.edi);  // 0075B364 push edi
    if (ua != ub) {  // 0075B365 jz 0x0075B36C
        c.eax = c.eax + 0x4u;  // 0075B367 add eax, 0x04
        goto loc_0075B36E;  // 0075B36A jmp 0x0075B36E
    }
    c.eax = 0u;  // 0075B36C xor eax, eax
loc_0075B36E:
    c.esi = R32(c.eax);  // 0075B36E mov esi, [eax]
    Push(c, 0xCu);  // 0075B370 push 0x0C
    CallAt(c, R32(0x922928u), 0x0075B378);  // 0075B372 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075B378 add esp, 0x04
    if (c.eax != c.ebp) {  // 0075B37D jz 0x0075B391
        W32(c.eax, 0x7F5BA0u);  // 0075B37F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x75B270u);  // 0075B385 mov dword ptr [eax+0x04], 0x75B270
        W32(c.eax + 0x8u, c.esi);  // 0075B38C mov [eax+0x08], esi
        goto loc_0075B393;  // 0075B38F jmp 0x0075B393
    }
    c.eax = 0u;  // 0075B391 xor eax, eax
loc_0075B393:
    Push(c, c.ebp);  // 0075B393 push ebp
    Push(c, c.eax);  // 0075B394 push eax
    Push(c, c.esi);  // 0075B395 push esi
    Push(c, c.ebp);  // 0075B396 push ebp
    Push(c, c.ebp);  // 0075B397 push ebp
    Push(c, c.ebp);  // 0075B398 push ebp
    CallAt(c, R32(0x92216Cu), 0x0075B39F);  // 0075B399 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0075B39F add esp, 0x18
    Push(c, 0x82DDA8u);  // 0075B3A2 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0075B3A7 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075B3B0);  // 0075B3AB call 0x0011EB50
    Push(c, 0x8203F8u);  // 0075B3B0 push 0x8203F8
    c.ecx = c.esp + 0x18u;  // 0075B3B5 lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, c.ebp);  // 0075B3B9 mov [esp+0x58], ebp
    CallAt(c, 0x0011EB50, 0x0075B3C2);  // 0075B3BD call 0x0011EB50
    Push(c, c.ebp);  // 0075B3C2 push ebp
    Push(c, c.ebp);  // 0075B3C3 push ebp
    c.eax = c.esp + 0x20u;  // 0075B3C4 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0075B3C8 push eax
    c.ecx = c.esp + 0x20u;  // 0075B3C9 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0075B3CD push ecx
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 0075B3CE mov byte ptr [esp+0x64], 0x01
    CallAt(c, R32(0x9221CCu), 0x0075B3D9);  // 0075B3D3 call [0x009221CC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0075B3D9 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 0075B3DC add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x10u, c.eax);  // 0075B3E1 mov [esp+0x10], eax
    if (ua == ub) {  // 0075B3E5 jnz 0x0075B3EB
        W32(c.esp + 0x10u, c.ebp);  // 0075B3E7 mov [esp+0x10], ebp
    }
    c.eax = R32(0x922044u);  // 0075B3EB mov eax, [0x00922044]
    c.edx = c.esp + 0x10u;  // 0075B3F0 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0075B3F4 push edx
    Push(c, c.eax);  // 0075B3F5 push eax
    CallAt(c, R32(0x922618u), 0x0075B3FC);  // 0075B3F6 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0075B3FC add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0075B3FF lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x0u));  // 0075B403 mov byte ptr [esp+0x54], 0x00
    CallAt(c, 0x0011D640, 0x0075B40D);  // 0075B408 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0075B40D lea ecx, [esp+0x18]
    W32(c.esp + 0x54u, c.esi);  // 0075B411 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0075B41A);  // 0075B415 call 0x0011D640
    Push(c, 0x3F800000u);  // 0075B41A push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0075B424);  // 0075B41F call 0x0011E4F0
    c.ecx = R32(0x922030u);  // 0075B424 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x8CCu);  // 0075B42A mov edx, [ecx+0x8CC]
    Push(c, 0x1u);  // 0075B430 push 0x01
    Push(c, c.edx);  // 0075B432 push edx
    CallAt(c, R32(0x922B94u), 0x0075B439);  // 0075B433 call [0x00922B94]
    c.eax = R32(0x922030u);  // 0075B439 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x9ACu);  // 0075B43E mov ecx, [eax+0x9AC]
    Push(c, 0x1u);  // 0075B444 push 0x01
    Push(c, c.ecx);  // 0075B446 push ecx
    CallAt(c, R32(0x922B94u), 0x0075B44D);  // 0075B447 call [0x00922B94]
    c.edx = R32(0x922030u);  // 0075B44D mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x9A4u);  // 0075B453 mov eax, [edx+0x9A4]
    Push(c, 0x1u);  // 0075B459 push 0x01
    Push(c, c.eax);  // 0075B45B push eax
    CallAt(c, R32(0x922B94u), 0x0075B462);  // 0075B45C call [0x00922B94]
    c.ecx = R32(0x922030u);  // 0075B462 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x840u);  // 0075B468 mov edx, [ecx+0x840]
    Push(c, 0x1u);  // 0075B46E push 0x01
    Push(c, c.edx);  // 0075B470 push edx
    CallAt(c, R32(0x922B94u), 0x0075B477);  // 0075B471 call [0x00922B94]
    c.eax = R32(0x922030u);  // 0075B477 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x8CCu);  // 0075B47C mov ecx, [eax+0x8CC]
    Push(c, 0x42000000u);  // 0075B482 push 0x42000000
    Push(c, c.ecx);  // 0075B487 push ecx
    CallAt(c, R32(0x922DF4u), 0x0075B48E);  // 0075B488 call [0x00922DF4]
    c.edx = R32(0x922030u);  // 0075B48E mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x9ACu);  // 0075B494 mov eax, [edx+0x9AC]
    Push(c, 0x42000000u);  // 0075B49A push 0x42000000
    Push(c, c.eax);  // 0075B49F push eax
    CallAt(c, R32(0x922DF4u), 0x0075B4A6);  // 0075B4A0 call [0x00922DF4]
    c.ecx = R32(0x922030u);  // 0075B4A6 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x9A4u);  // 0075B4AC mov edx, [ecx+0x9A4]
    Push(c, 0x42000000u);  // 0075B4B2 push 0x42000000
    Push(c, c.edx);  // 0075B4B7 push edx
    CallAt(c, R32(0x922DF4u), 0x0075B4BE);  // 0075B4B8 call [0x00922DF4]
    c.eax = R32(0x922030u);  // 0075B4BE mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x840u);  // 0075B4C3 mov ecx, [eax+0x840]
    Push(c, 0x42000000u);  // 0075B4C9 push 0x42000000
    Push(c, c.ecx);  // 0075B4CE push ecx
    CallAt(c, R32(0x922DF4u), 0x0075B4D5);  // 0075B4CF call [0x00922DF4]
    c.esp = c.esp + 0x44u;  // 0075B4D5 add esp, 0x44
    Push(c, 0x82DDA8u);  // 0075B4D8 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0075B4DD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0075B4E6);  // 0075B4E1 call 0x0011EB50
    Push(c, 0x8203F0u);  // 0075B4E6 push 0x8203F0
    c.ecx = c.esp + 0x18u;  // 0075B4EB lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, 0x2u);  // 0075B4EF mov dword ptr [esp+0x58], 0x02
    CallAt(c, 0x0011EB50, 0x0075B4FC);  // 0075B4F7 call 0x0011EB50
    Push(c, c.ebp);  // 0075B4FC push ebp
    Push(c, c.ebp);  // 0075B4FD push ebp
    c.edx = c.esp + 0x18u;  // 0075B4FE lea edx, [esp+0x18]
    Push(c, c.edx);  // 0075B502 push edx
    c.eax = c.esp + 0x20u;  // 0075B503 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0075B507 push eax
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 0075B508 mov byte ptr [esp+0x64], 0x03
    CallAt(c, R32(0x9221CCu), 0x0075B513);  // 0075B50D call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0075B513 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0075B518 mov [esp+0x18], eax
    if (ua == ub) {  // 0075B51C jnz 0x0075B522
        W32(c.esp + 0x18u, c.ebp);  // 0075B51E mov [esp+0x18], ebp
    }
    c.ecx = R32(0x922030u);  // 0075B522 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x8CCu);  // 0075B528 mov eax, [ecx+0x8CC]
    c.edx = c.esp + 0x18u;  // 0075B52E lea edx, [esp+0x18]
    Push(c, c.edx);  // 0075B532 push edx
    Push(c, c.eax);  // 0075B533 push eax
    CallAt(c, R32(0x922688u), 0x0075B53A);  // 0075B534 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0075B53A add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0075B53D lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 0075B541 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x0075B54B);  // 0075B546 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0075B54B lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0075B54F mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0075B558);  // 0075B553 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0075B558 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0075B55D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0075B566);  // 0075B561 call 0x0011EB50
    Push(c, 0x8203E8u);  // 0075B566 push 0x8203E8
    c.ecx = c.esp + 0x18u;  // 0075B56B lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, 0x4u);  // 0075B56F mov dword ptr [esp+0x58], 0x04
    CallAt(c, 0x0011EB50, 0x0075B57C);  // 0075B577 call 0x0011EB50
    Push(c, c.ebp);  // 0075B57C push ebp
    Push(c, c.ebp);  // 0075B57D push ebp
    c.eax = c.esp + 0x18u;  // 0075B57E lea eax, [esp+0x18]
    Push(c, c.eax);  // 0075B582 push eax
    c.ecx = c.esp + 0x20u;  // 0075B583 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0075B587 push ecx
    W8(c.esp + 0x64u, uint8_t(0x5u));  // 0075B588 mov byte ptr [esp+0x64], 0x05
    CallAt(c, R32(0x9221CCu), 0x0075B593);  // 0075B58D call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0075B593 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0075B598 mov [esp+0x18], eax
    if (ua == ub) {  // 0075B59C jnz 0x0075B5A2
        W32(c.esp + 0x18u, c.ebp);  // 0075B59E mov [esp+0x18], ebp
    }
    c.edx = R32(0x922030u);  // 0075B5A2 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x9ACu);  // 0075B5A8 mov eax, [edx+0x9AC]
    c.ecx = c.esp + 0x18u;  // 0075B5AE lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0075B5B2 push ecx
    Push(c, c.eax);  // 0075B5B3 push eax
    CallAt(c, R32(0x922688u), 0x0075B5BA);  // 0075B5B4 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0075B5BA add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0075B5BD lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 0075B5C1 mov byte ptr [esp+0x54], 0x04
    CallAt(c, 0x0011D640, 0x0075B5CB);  // 0075B5C6 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0075B5CB lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0075B5CF mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0075B5D8);  // 0075B5D3 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0075B5D8 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0075B5DD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0075B5E6);  // 0075B5E1 call 0x0011EB50
    c.ebx = 0x6u;  // 0075B5E6 mov ebx, 0x06
    Push(c, 0x8203F0u);  // 0075B5EB push 0x8203F0
    c.ecx = c.esp + 0x18u;  // 0075B5F0 lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, c.ebx);  // 0075B5F4 mov [esp+0x58], ebx
    CallAt(c, 0x0011EB50, 0x0075B5FD);  // 0075B5F8 call 0x0011EB50
    Push(c, c.ebp);  // 0075B5FD push ebp
    Push(c, c.ebp);  // 0075B5FE push ebp
    c.edx = c.esp + 0x18u;  // 0075B5FF lea edx, [esp+0x18]
    Push(c, c.edx);  // 0075B603 push edx
    c.eax = c.esp + 0x20u;  // 0075B604 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0075B608 push eax
    W8(c.esp + 0x64u, uint8_t(0x7u));  // 0075B609 mov byte ptr [esp+0x64], 0x07
    CallAt(c, R32(0x9221CCu), 0x0075B614);  // 0075B60E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0075B614 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0075B619 mov [esp+0x18], eax
    if (ua == ub) {  // 0075B61D jnz 0x0075B623
        W32(c.esp + 0x18u, c.ebp);  // 0075B61F mov [esp+0x18], ebp
    }
    c.ecx = R32(0x922030u);  // 0075B623 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x9A4u);  // 0075B629 mov eax, [ecx+0x9A4]
    c.edx = c.esp + 0x18u;  // 0075B62F lea edx, [esp+0x18]
    Push(c, c.edx);  // 0075B633 push edx
    Push(c, c.eax);  // 0075B634 push eax
    CallAt(c, R32(0x922688u), 0x0075B63B);  // 0075B635 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0075B63B add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0075B63E lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0075B642 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x0075B64B);  // 0075B646 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0075B64B lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0075B64F mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0075B658);  // 0075B653 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0075B658 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0075B65D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0075B666);  // 0075B661 call 0x0011EB50
    c.ebx = 0x8u;  // 0075B666 mov ebx, 0x08
    Push(c, 0x8203E0u);  // 0075B66B push 0x8203E0
    c.ecx = c.esp + 0x18u;  // 0075B670 lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, c.ebx);  // 0075B674 mov [esp+0x58], ebx
    CallAt(c, 0x0011EB50, 0x0075B67D);  // 0075B678 call 0x0011EB50
    Push(c, c.ebp);  // 0075B67D push ebp
    Push(c, c.ebp);  // 0075B67E push ebp
    c.eax = c.esp + 0x18u;  // 0075B67F lea eax, [esp+0x18]
    Push(c, c.eax);  // 0075B683 push eax
    c.ecx = c.esp + 0x20u;  // 0075B684 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0075B688 push ecx
    W8(c.esp + 0x64u, uint8_t(0x9u));  // 0075B689 mov byte ptr [esp+0x64], 0x09
    CallAt(c, R32(0x9221CCu), 0x0075B694);  // 0075B68E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0075B694 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0075B699 mov [esp+0x18], eax
    if (ua == ub) {  // 0075B69D jnz 0x0075B6A3
        W32(c.esp + 0x18u, c.ebp);  // 0075B69F mov [esp+0x18], ebp
    }
    c.edx = R32(0x922030u);  // 0075B6A3 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x840u);  // 0075B6A9 mov eax, [edx+0x840]
    c.ecx = c.esp + 0x18u;  // 0075B6AF lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0075B6B3 push ecx
    Push(c, c.eax);  // 0075B6B4 push eax
    CallAt(c, R32(0x922688u), 0x0075B6BB);  // 0075B6B5 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0075B6BB add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0075B6BE lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0075B6C2 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x0075B6CB);  // 0075B6C6 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0075B6CB lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0075B6CF mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0075B6D8);  // 0075B6D3 call 0x0011D640
    Push(c, 0x3FB33333u);  // 0075B6D8 push 0x3FB33333
    Push(c, 0x3F800000u);  // 0075B6DD push 0x3F800000
    CallAt(c, R32(0x922238u), 0x0075B6E8);  // 0075B6E2 call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 0075B6E8 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 0075B6EC add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x0075B6F4);  // 0075B6EF call 0x0011E4F0
    c.edx = R32(0x922030u);  // 0075B6F4 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x8CCu);  // 0075B6FA mov eax, [edx+0x8CC]
    Push(c, c.eax);  // 0075B700 push eax
    c.ecx = c.esp + 0x3Cu;  // 0075B701 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0075B705 push ecx
    CallAt(c, R32(0x922B20u), 0x0075B70C);  // 0075B706 call [0x00922B20]
    c.edx = R32(c.eax);  // 0075B70C mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 0075B70E mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 0075B712 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 0075B715 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0075B719 mov edx, [eax+0x08]
    c.eax = R32(0x922030u);  // 0075B71C mov eax, [0x00922030]
    W32(c.esp + 0x30u, c.edx);  // 0075B721 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x8CCu);  // 0075B725 mov ecx, [eax+0x8CC]
    Push(c, c.ecx);  // 0075B72B push ecx
    CallAt(c, R32(0x922B90u), 0x0075B732);  // 0075B72C call [0x00922B90]
    c.edx = R32(0x922030u);  // 0075B732 mov edx, [0x00922030]
    c.eax = c.eax + 0x32u;  // 0075B738 add eax, 0x32
    W32(c.esp + 0x28u, c.eax);  // 0075B73B mov [esp+0x28], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0075B73F fild [esp+0x28]
    c.eax = R32(c.edx + 0x8CCu);  // 0075B743 mov eax, [edx+0x8CC]
    c.ecx = c.esp + 0x2Cu;  // 0075B749 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0075B74D push ecx
    FstpF(c, c.esp + 0x2Cu);  // 0075B74E fstp [esp+0x2C]
    c.edx = R32(c.esp + 0x2Cu);  // 0075B752 mov edx, [esp+0x2C]
    Push(c, c.edx);  // 0075B756 push edx
    Push(c, c.eax);  // 0075B757 push eax
    CallAt(c, R32(0x922558u), 0x0075B75E);  // 0075B758 call [0x00922558]
    Push(c, 0x3FB33333u);  // 0075B75E push 0x3FB33333
    Push(c, 0x3F800000u);  // 0075B763 push 0x3F800000
    CallAt(c, R32(0x922238u), 0x0075B76E);  // 0075B768 call [0x00922238]
    FstpF(c, c.esp + 0x20u);  // 0075B76E fstp [esp+0x20]
    c.esp = c.esp + 0x20u;  // 0075B772 add esp, 0x20
    CallAt(c, 0x0011E4F0, 0x0075B77A);  // 0075B775 call 0x0011E4F0
    c.eax = R32(0x922030u);  // 0075B77A mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x9A4u);  // 0075B77F mov ecx, [eax+0x9A4]
    Push(c, c.ecx);  // 0075B785 push ecx
    c.edx = c.esp + 0x3Cu;  // 0075B786 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0075B78A push edx
    CallAt(c, R32(0x922B20u), 0x0075B791);  // 0075B78B call [0x00922B20]
    c.ecx = R32(c.eax);  // 0075B791 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 0075B793 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0075B797 mov edx, [eax+0x04]
    c.ecx = R32(0x922030u);  // 0075B79A mov ecx, [0x00922030]
    W32(c.esp + 0x2Cu, c.edx);  // 0075B7A0 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 0075B7A4 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.eax);  // 0075B7A7 mov [esp+0x30], eax
    c.edx = R32(c.ecx + 0x9A4u);  // 0075B7AB mov edx, [ecx+0x9A4]
    Push(c, c.edx);  // 0075B7B1 push edx
    CallAt(c, R32(0x922B90u), 0x0075B7B8);  // 0075B7B2 call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 0075B7B8 add eax, 0x32
    W32(c.esp + 0x28u, c.eax);  // 0075B7BB mov [esp+0x28], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0075B7BF fild [esp+0x28]
    c.eax = R32(0x922030u);  // 0075B7C3 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x9A4u);  // 0075B7C8 mov eax, [eax+0x9A4]
    c.ecx = c.esp + 0x2Cu;  // 0075B7CE lea ecx, [esp+0x2C]
    FstpF(c, c.esp + 0x28u);  // 0075B7D2 fstp [esp+0x28]
    c.edx = R32(c.esp + 0x28u);  // 0075B7D6 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0075B7DA push ecx
    Push(c, c.edx);  // 0075B7DB push edx
    Push(c, c.eax);  // 0075B7DC push eax
    CallAt(c, R32(0x922558u), 0x0075B7E3);  // 0075B7DD call [0x00922558]
    Push(c, 0x3FB33333u);  // 0075B7E3 push 0x3FB33333
    Push(c, 0x3F800000u);  // 0075B7E8 push 0x3F800000
    CallAt(c, R32(0x922238u), 0x0075B7F3);  // 0075B7ED call [0x00922238]
    FstpF(c, c.esp + 0x20u);  // 0075B7F3 fstp [esp+0x20]
    c.esp = c.esp + 0x20u;  // 0075B7F7 add esp, 0x20
    CallAt(c, 0x0011E4F0, 0x0075B7FF);  // 0075B7FA call 0x0011E4F0
    c.eax = R32(0x922030u);  // 0075B7FF mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x9ACu);  // 0075B804 mov ecx, [eax+0x9AC]
    Push(c, c.ecx);  // 0075B80A push ecx
    c.edx = c.esp + 0x3Cu;  // 0075B80B lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0075B80F push edx
    CallAt(c, R32(0x922B20u), 0x0075B816);  // 0075B810 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0075B816 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 0075B818 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0075B81C mov edx, [eax+0x04]
    c.ecx = R32(0x922030u);  // 0075B81F mov ecx, [0x00922030]
    W32(c.esp + 0x2Cu, c.edx);  // 0075B825 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 0075B829 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.eax);  // 0075B82C mov [esp+0x30], eax
    c.edx = R32(c.ecx + 0x9ACu);  // 0075B830 mov edx, [ecx+0x9AC]
    Push(c, c.edx);  // 0075B836 push edx
    CallAt(c, R32(0x922B90u), 0x0075B83D);  // 0075B837 call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 0075B83D add eax, 0x32
    W32(c.esp + 0x28u, c.eax);  // 0075B840 mov [esp+0x28], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0075B844 fild [esp+0x28]
    c.eax = R32(0x922030u);  // 0075B848 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x9ACu);  // 0075B84D mov eax, [eax+0x9AC]
    c.ecx = c.esp + 0x2Cu;  // 0075B853 lea ecx, [esp+0x2C]
    FstpF(c, c.esp + 0x28u);  // 0075B857 fstp [esp+0x28]
    c.edx = R32(c.esp + 0x28u);  // 0075B85B mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0075B85F push ecx
    Push(c, c.edx);  // 0075B860 push edx
    Push(c, c.eax);  // 0075B861 push eax
    CallAt(c, R32(0x922558u), 0x0075B868);  // 0075B862 call [0x00922558]
    Push(c, 0x3FB33333u);  // 0075B868 push 0x3FB33333
    Push(c, 0x3F800000u);  // 0075B86D push 0x3F800000
    CallAt(c, R32(0x922238u), 0x0075B878);  // 0075B872 call [0x00922238]
    FstpF(c, c.esp + 0x20u);  // 0075B878 fstp [esp+0x20]
    c.esp = c.esp + 0x20u;  // 0075B87C add esp, 0x20
    CallAt(c, 0x0011E4F0, 0x0075B884);  // 0075B87F call 0x0011E4F0
    c.eax = R32(0x922030u);  // 0075B884 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x840u);  // 0075B889 mov ecx, [eax+0x840]
    Push(c, c.ecx);  // 0075B88F push ecx
    c.edx = c.esp + 0x3Cu;  // 0075B890 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0075B894 push edx
    CallAt(c, R32(0x922B20u), 0x0075B89B);  // 0075B895 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0075B89B mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 0075B89D mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0075B8A1 mov edx, [eax+0x04]
    c.ecx = R32(0x922030u);  // 0075B8A4 mov ecx, [0x00922030]
    W32(c.esp + 0x2Cu, c.edx);  // 0075B8AA mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 0075B8AE mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.eax);  // 0075B8B1 mov [esp+0x30], eax
    c.edx = R32(c.ecx + 0x840u);  // 0075B8B5 mov edx, [ecx+0x840]
    Push(c, c.edx);  // 0075B8BB push edx
    CallAt(c, R32(0x922B90u), 0x0075B8C2);  // 0075B8BC call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 0075B8C2 add eax, 0x32
    W32(c.esp + 0x28u, c.eax);  // 0075B8C5 mov [esp+0x28], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0075B8C9 fild [esp+0x28]
    c.eax = R32(0x922030u);  // 0075B8CD mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x840u);  // 0075B8D2 mov eax, [eax+0x840]
    c.ecx = c.esp + 0x2Cu;  // 0075B8D8 lea ecx, [esp+0x2C]
    FstpF(c, c.esp + 0x28u);  // 0075B8DC fstp [esp+0x28]
    c.edx = R32(c.esp + 0x28u);  // 0075B8E0 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0075B8E4 push ecx
    Push(c, c.edx);  // 0075B8E5 push edx
    Push(c, c.eax);  // 0075B8E6 push eax
    CallAt(c, R32(0x922558u), 0x0075B8ED);  // 0075B8E7 call [0x00922558]
    c.eax = R32(0x922030u);  // 0075B8ED mov eax, [0x00922030]
    c.esp = c.esp + 0x1Cu;  // 0075B8F2 add esp, 0x1C
    if (c.eax != c.ebp) {  // 0075B8F7 jz 0x0075B8FE
        c.edi = c.eax + 0x4u;  // 0075B8F9 lea edi, [eax+0x04]
        goto loc_0075B900;  // 0075B8FC jmp 0x0075B900
    }
    c.edi = 0u;  // 0075B8FE xor edi, edi
loc_0075B900:
    c.eax = 0xA8CDEE5u;  // 0075B900 mov eax, 0xA8CDEE5
    Push(c, c.eax);  // 0075B905 push eax
    Push(c, c.ecx);  // 0075B906 push ecx
    W32(c.esp + 0x20u, c.esp);  // 0075B907 mov [esp+0x20], esp
    c.eax = c.esp;  // 0075B90B mov eax, esp
    Push(c, c.ecx);  // 0075B90D push ecx
    c.ecx = c.esp;  // 0075B90E mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0075B910 mov [esp+0x24], esp
    Push(c, 0x81EEECu);  // 0075B914 push 0x81EEEC
    W32(c.eax, 0x4u);  // 0075B919 mov dword ptr [eax], 0x04
    CallAt(c, 0x0011EB50, 0x0075B924);  // 0075B91F call 0x0011EB50
    Push(c, c.ecx);  // 0075B924 push ecx
    c.ecx = R32(c.edi);  // 0075B925 mov ecx, [edi]
    c.eax = c.esp;  // 0075B927 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0075B929 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0075B92D mov [eax], ecx
    CallAt(c, 0x007497F0, 0x0075B934);  // 0075B92F call 0x007497F0
    c.eax = R32(0x922030u);  // 0075B934 mov eax, [0x00922030]
    c.esp = c.esp + 0x10u;  // 0075B939 add esp, 0x10
    if (c.eax != c.ebp) {  // 0075B93E jz 0x0075B945
        c.eax = c.eax + 0x4u;  // 0075B940 add eax, 0x04
        goto loc_0075B947;  // 0075B943 jmp 0x0075B947
    }
    c.eax = 0u;  // 0075B945 xor eax, eax
loc_0075B947:
    c.eax = R32(c.eax);  // 0075B947 mov eax, [eax]
    Push(c, 0x69A653DAu);  // 0075B949 push 0x69A653DA
    Push(c, c.eax);  // 0075B94E push eax
    CallAt(c, R32(0x9221A4u), 0x0075B955);  // 0075B94F call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0075B955 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0075B958 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0075B95D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0075B966);  // 0075B961 call 0x0011EB50
    c.ebx = 0xAu;  // 0075B966 mov ebx, 0x0A
    Push(c, 0x8203CCu);  // 0075B96B push 0x8203CC
    c.ecx = c.esp + 0x18u;  // 0075B970 lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, c.ebx);  // 0075B974 mov [esp+0x58], ebx
    CallAt(c, 0x0011EB50, 0x0075B97D);  // 0075B978 call 0x0011EB50
    Push(c, c.ebp);  // 0075B97D push ebp
    Push(c, c.ebp);  // 0075B97E push ebp
    c.edx = c.esp + 0x18u;  // 0075B97F lea edx, [esp+0x18]
    Push(c, c.edx);  // 0075B983 push edx
    c.eax = c.esp + 0x20u;  // 0075B984 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0075B988 push eax
    W8(c.esp + 0x64u, uint8_t(0xBu));  // 0075B989 mov byte ptr [esp+0x64], 0x0B
    CallAt(c, R32(0x9221CCu), 0x0075B994);  // 0075B98E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0075B994 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0075B999 mov [esp+0x18], eax
    if (ua == ub) {  // 0075B99D jnz 0x0075B9A3
        W32(c.esp + 0x18u, c.ebp);  // 0075B99F mov [esp+0x18], ebp
    }
    c.edx = R32(0x922044u);  // 0075B9A3 mov edx, [0x00922044]
    c.ecx = c.esp + 0x18u;  // 0075B9A9 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0075B9AD push ecx
    Push(c, c.edx);  // 0075B9AE push edx
    CallAt(c, R32(0x922618u), 0x0075B9B5);  // 0075B9AF call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0075B9B5 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0075B9B8 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0075B9BC mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x0075B9C5);  // 0075B9C0 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0075B9C5 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0075B9C9 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0075B9D2);  // 0075B9CD call 0x0011D640
    c.eax = R32(0x922030u);  // 0075B9D2 mov eax, [0x00922030]
    c.ecx = R32(0x922044u);  // 0075B9D7 mov ecx, [0x00922044]
    c.eax = R32(c.eax + 0x848u);  // 0075B9DD mov eax, [eax+0x848]
    Push(c, c.ecx);  // 0075B9E3 push ecx
    Push(c, c.eax);  // 0075B9E4 push eax
    CallAt(c, R32(0x92268Cu), 0x0075B9EB);  // 0075B9E5 call [0x0092268C]
    c.edx = R32(0x922030u);  // 0075B9EB mov edx, [0x00922030]
    c.ecx = R32(0x922044u);  // 0075B9F1 mov ecx, [0x00922044]
    c.eax = R32(c.edx + 0x908u);  // 0075B9F7 mov eax, [edx+0x908]
    Push(c, c.ecx);  // 0075B9FD push ecx
    Push(c, c.eax);  // 0075B9FE push eax
    CallAt(c, R32(0x92268Cu), 0x0075BA05);  // 0075B9FF call [0x0092268C]
    c.eax = R32(0x922030u);  // 0075BA05 mov eax, [0x00922030]
    c.esp = c.esp + 0x10u;  // 0075BA0A add esp, 0x10
    if (c.eax != c.ebp) {  // 0075BA0F jz 0x0075BA16
        c.edi = c.eax + 0x4u;  // 0075BA11 lea edi, [eax+0x04]
        goto loc_0075BA18;  // 0075BA14 jmp 0x0075BA18
    }
    c.edi = 0u;  // 0075BA16 xor edi, edi
loc_0075BA18:
    Push(c, c.ecx);  // 0075BA18 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0075BA19 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0075BA1D mov eax, esp
    Push(c, c.ecx);  // 0075BA1F push ecx
    c.ecx = c.esp;  // 0075BA20 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0075BA22 mov [esp+0x20], esp
    Push(c, 0x81EEECu);  // 0075BA26 push 0x81EEEC
    W32(c.eax, 0x2u);  // 0075BA2B mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x0075BA36);  // 0075BA31 call 0x0011EB50
    c.edx = R32(c.edi);  // 0075BA36 mov edx, [edi]
    Push(c, c.ecx);  // 0075BA38 push ecx
    c.eax = c.esp;  // 0075BA39 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0075BA3B mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 0075BA3F mov [eax], edx
    CallAt(c, 0x00749A00, 0x0075BA46);  // 0075BA41 call 0x00749A00
    c.eax = R32(0x922030u);  // 0075BA46 mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x88Cu)));  // 0075BA4B mov cl, byte ptr [eax+0x88C]
    c.esp = c.esp + 0xCu;  // 0075BA51 add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) {  // 0075BA56 jnz 0x0075BA77
        c.eax = R32(c.eax + 0x4u);  // 0075BA58 mov eax, [eax+0x04]
        c.ecx = 0x2D9DA94Fu;  // 0075BA5B mov ecx, 0x2D9DA94F
        Push(c, c.ecx);  // 0075BA60 push ecx
        Push(c, c.ecx);  // 0075BA61 push ecx
        c.ecx = c.esp;  // 0075BA62 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 0075BA64 mov [esp+0x20], esp
        W32(c.ecx, c.eax);  // 0075BA68 mov [ecx], eax
        CallAt(c, 0x0011E570, 0x0075BA6F);  // 0075BA6A call 0x0011E570
        c.eax = R32(0x922030u);  // 0075BA6F mov eax, [0x00922030]
        c.esp = c.esp + 0x8u;  // 0075BA74 add esp, 0x08
    }
    if (c.eax != c.ebp) {  // 0075BA79 jz 0x0075BA80
        c.edi = c.eax + 0x4u;  // 0075BA7B lea edi, [eax+0x04]
        goto loc_0075BA82;  // 0075BA7E jmp 0x0075BA82
    }
    c.edi = 0u;  // 0075BA80 xor edi, edi
loc_0075BA82:
    Push(c, c.ecx);  // 0075BA82 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0075BA83 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0075BA87 mov eax, esp
    Push(c, c.ecx);  // 0075BA89 push ecx
    c.ecx = c.esp;  // 0075BA8A mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0075BA8C mov [esp+0x20], esp
    Push(c, 0x81EEC4u);  // 0075BA90 push 0x81EEC4
    W32(c.eax, 0x2u);  // 0075BA95 mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x0075BAA0);  // 0075BA9B call 0x0011EB50
    Push(c, c.ecx);  // 0075BAA0 push ecx
    c.ecx = R32(c.edi);  // 0075BAA1 mov ecx, [edi]
    c.eax = c.esp;  // 0075BAA3 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0075BAA5 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0075BAA9 mov [eax], ecx
    CallAt(c, 0x00749A00, 0x0075BAB0);  // 0075BAAB call 0x00749A00
    c.esp = c.esp + 0xCu;  // 0075BAB0 add esp, 0x0C
    Push(c, 0x8203B4u);  // 0075BAB3 push 0x8203B4
    c.ecx = c.esp + 0x1Cu;  // 0075BAB8 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075BAC1);  // 0075BABC call 0x0011EB50
    Push(c, c.ebp);  // 0075BAC1 push ebp
    Push(c, c.ebp);  // 0075BAC2 push ebp
    Push(c, c.ebp);  // 0075BAC3 push ebp
    c.edx = c.esp + 0x24u;  // 0075BAC4 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0075BAC8 push 0xD786B4C
    Push(c, c.edx);  // 0075BACD push edx
    W32(c.esp + 0x68u, 0xCu);  // 0075BACE mov dword ptr [esp+0x68], 0x0C
    CallAt(c, R32(0x9221C4u), 0x0075BADC);  // 0075BAD6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0075BADC add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0075BADF lea ecx, [esp+0x18]
    c.edi = c.eax;  // 0075BAE3 mov edi, eax
    W32(c.esp + 0x54u, c.esi);  // 0075BAE5 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0075BAEE);  // 0075BAE9 call 0x0011D640
    c.eax = c.esp + 0x34u;  // 0075BAEE lea eax, [esp+0x34]
    Push(c, c.edi);  // 0075BAF2 push edi
    Push(c, c.eax);  // 0075BAF3 push eax
    CallAt(c, R32(0x922B20u), 0x0075BAFA);  // 0075BAF4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0075BAFA mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 0075BAFC mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 0075BB00 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x24u;  // 0075BB03 lea ecx, [esp+0x24]
    W32(c.esp + 0x28u, c.edx);  // 0075BB07 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0075BB0B mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0075BB0E push ecx
    Push(c, 0x2u);  // 0075BB0F push 0x02
    W32(c.esp + 0x34u, c.eax);  // 0075BB11 mov [esp+0x34], eax
    CallAt(c, R32(0x9222CCu), 0x0075BB1B);  // 0075BB15 call [0x009222CC]
    c.esp = c.esp + 0x10u;  // 0075BB1B add esp, 0x10
    Push(c, 0x82DDA8u);  // 0075BB1E push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0075BB23 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0075BB2C);  // 0075BB27 call 0x0011EB50
    c.ebx = 0xDu;  // 0075BB2C mov ebx, 0x0D
    Push(c, 0x8203A0u);  // 0075BB31 push 0x8203A0
    c.ecx = c.esp + 0x18u;  // 0075BB36 lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, c.ebx);  // 0075BB3A mov [esp+0x58], ebx
    CallAt(c, 0x0011EB50, 0x0075BB43);  // 0075BB3E call 0x0011EB50
    Push(c, c.ebp);  // 0075BB43 push ebp
    Push(c, c.ebp);  // 0075BB44 push ebp
    c.edx = c.esp + 0x18u;  // 0075BB45 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0075BB49 push edx
    c.eax = c.esp + 0x20u;  // 0075BB4A lea eax, [esp+0x20]
    Push(c, c.eax);  // 0075BB4E push eax
    W8(c.esp + 0x64u, uint8_t(0xEu));  // 0075BB4F mov byte ptr [esp+0x64], 0x0E
    CallAt(c, R32(0x9221CCu), 0x0075BB5A);  // 0075BB54 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0075BB5A add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0075BB5F mov [esp+0x18], eax
    if (ua == ub) {  // 0075BB63 jnz 0x0075BB69
        W32(c.esp + 0x18u, c.ebp);  // 0075BB65 mov [esp+0x18], ebp
    }
    c.edx = R32(0x922044u);  // 0075BB69 mov edx, [0x00922044]
    c.ecx = c.esp + 0x18u;  // 0075BB6F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0075BB73 push ecx
    Push(c, c.edx);  // 0075BB74 push edx
    CallAt(c, R32(0x922618u), 0x0075BB7B);  // 0075BB75 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0075BB7B add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0075BB7E lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0075BB82 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x0075BB8B);  // 0075BB86 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0075BB8B lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0075BB8F mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0075BB98);  // 0075BB93 call 0x0011D640
    Push(c, 0x3F000000u);  // 0075BB98 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0075BBA2);  // 0075BB9D call 0x0011E4F0
    c.eax = R32(0x922030u);  // 0075BBA2 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075BBA7 add esp, 0x04
    if (c.eax != c.ebp) {  // 0075BBAC jz 0x0075BBB3
        c.edi = c.eax + 0x4u;  // 0075BBAE lea edi, [eax+0x04]
        goto loc_0075BBB5;  // 0075BBB1 jmp 0x0075BBB5
    }
    c.edi = 0u;  // 0075BBB3 xor edi, edi
loc_0075BBB5:
    c.eax = 0x88CDEE5u;  // 0075BBB5 mov eax, 0x88CDEE5
    Push(c, c.eax);  // 0075BBBA push eax
    Push(c, c.ecx);  // 0075BBBB push ecx
    W32(c.esp + 0x20u, c.esp);  // 0075BBBC mov [esp+0x20], esp
    c.eax = c.esp;  // 0075BBC0 mov eax, esp
    Push(c, c.ecx);  // 0075BBC2 push ecx
    c.ecx = c.esp;  // 0075BBC3 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0075BBC5 mov [esp+0x24], esp
    Push(c, 0x81EED8u);  // 0075BBC9 push 0x81EED8
    W32(c.eax, 0x3u);  // 0075BBCE mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x0075BBD9);  // 0075BBD4 call 0x0011EB50
    Push(c, c.ecx);  // 0075BBD9 push ecx
    c.ecx = R32(c.edi);  // 0075BBDA mov ecx, [edi]
    c.eax = c.esp;  // 0075BBDC mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0075BBDE mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0075BBE2 mov [eax], ecx
    CallAt(c, 0x007497F0, 0x0075BBE9);  // 0075BBE4 call 0x007497F0
    c.esp = c.esp + 0x10u;  // 0075BBE9 add esp, 0x10
    Push(c, 0x82DDA8u);  // 0075BBEC push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0075BBF1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0075BBFA);  // 0075BBF5 call 0x0011EB50
    c.ebx = 0xFu;  // 0075BBFA mov ebx, 0x0F
    Push(c, 0x82038Cu);  // 0075BBFF push 0x82038C
    c.ecx = c.esp + 0x18u;  // 0075BC04 lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, c.ebx);  // 0075BC08 mov [esp+0x58], ebx
    CallAt(c, 0x0011EB50, 0x0075BC11);  // 0075BC0C call 0x0011EB50
    Push(c, c.ebp);  // 0075BC11 push ebp
    Push(c, c.ebp);  // 0075BC12 push ebp
    c.edx = c.esp + 0x18u;  // 0075BC13 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0075BC17 push edx
    c.eax = c.esp + 0x20u;  // 0075BC18 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0075BC1C push eax
    W8(c.esp + 0x64u, uint8_t(0x10u));  // 0075BC1D mov byte ptr [esp+0x64], 0x10
    CallAt(c, R32(0x9221CCu), 0x0075BC28);  // 0075BC22 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0075BC28 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0075BC2D mov [esp+0x18], eax
    if (ua == ub) {  // 0075BC31 jnz 0x0075BC37
        W32(c.esp + 0x18u, c.ebp);  // 0075BC33 mov [esp+0x18], ebp
    }
    c.edx = R32(0x922044u);  // 0075BC37 mov edx, [0x00922044]
    c.ecx = c.esp + 0x18u;  // 0075BC3D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0075BC41 push ecx
    Push(c, c.edx);  // 0075BC42 push edx
    CallAt(c, R32(0x922618u), 0x0075BC49);  // 0075BC43 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0075BC49 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0075BC4C lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0075BC50 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x0075BC59);  // 0075BC54 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0075BC59 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0075BC5D mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0075BC66);  // 0075BC61 call 0x0011D640
    Push(c, 0x820338u);  // 0075BC66 push 0x820338
    c.ecx = c.esp + 0x1Cu;  // 0075BC6B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075BC74);  // 0075BC6F call 0x0011EB50
    Push(c, c.ebp);  // 0075BC74 push ebp
    Push(c, c.ebp);  // 0075BC75 push ebp
    Push(c, c.ebp);  // 0075BC76 push ebp
    c.eax = c.esp + 0x24u;  // 0075BC77 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0075BC7B push 0xD786B4C
    Push(c, c.eax);  // 0075BC80 push eax
    W32(c.esp + 0x68u, 0x11u);  // 0075BC81 mov dword ptr [esp+0x68], 0x11
    CallAt(c, R32(0x9221C4u), 0x0075BC8F);  // 0075BC89 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0075BC8F add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0075BC92 lea ecx, [esp+0x18]
    c.edi = c.eax;  // 0075BC96 mov edi, eax
    W32(c.esp + 0x54u, c.esi);  // 0075BC98 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0075BCA1);  // 0075BC9C call 0x0011D640
    c.ecx = c.esp + 0x40u;  // 0075BCA1 lea ecx, [esp+0x40]
    Push(c, c.edi);  // 0075BCA5 push edi
    Push(c, c.ecx);  // 0075BCA6 push ecx
    CallAt(c, R32(0x922B20u), 0x0075BCAD);  // 0075BCA7 call [0x00922B20]
    c.edx = R32(c.eax);  // 0075BCAD mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 0075BCAF mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 0075BCB3 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0075BCB6 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 0075BCBA mov edx, [eax+0x08]
    c.eax = c.esp + 0x30u;  // 0075BCBD lea eax, [esp+0x30]
    Push(c, c.eax);  // 0075BCC1 push eax
    Push(c, 0x2u);  // 0075BCC2 push 0x02
    W32(c.esp + 0x40u, c.edx);  // 0075BCC4 mov [esp+0x40], edx
    CallAt(c, R32(0x9222CCu), 0x0075BCCE);  // 0075BCC8 call [0x009222CC]
    c.eax = R32(0x922030u);  // 0075BCCE mov eax, [0x00922030]
    c.esp = c.esp + 0x10u;  // 0075BCD3 add esp, 0x10
    if (c.eax != c.ebp) {  // 0075BCD8 jz 0x0075BCDF
        c.eax = c.eax + 0x4u;  // 0075BCDA add eax, 0x04
        goto loc_0075BCE1;  // 0075BCDD jmp 0x0075BCE1
    }
    c.eax = 0u;  // 0075BCDF xor eax, eax
loc_0075BCE1:
    c.edx = R32(c.eax);  // 0075BCE1 mov edx, [eax]
    Push(c, c.ecx);  // 0075BCE3 push ecx
    c.ecx = c.esp;  // 0075BCE4 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0075BCE6 mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 0075BCEA mov [ecx], edx
    CallAt(c, 0x0074AE00, 0x0075BCF1);  // 0075BCEC call 0x0074AE00
    c.ecx = R32(c.esp + 0x50u);  // 0075BCF1 mov ecx, [esp+0x50]
    c.esp = c.esp + 0x4u;  // 0075BCF5 add esp, 0x04
    c.edi = Pop(c);  // 0075BCF8 pop edi
    c.esi = Pop(c);  // 0075BCF9 pop esi
    c.ebp = Pop(c);  // 0075BCFA pop ebp
    W32(c.fs_base, c.ecx);  // 0075BCFB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0075BD02 pop ebx
    c.esp = c.esp + 0x48u;  // 0075BD03 add esp, 0x48
    return Ret(c);  // 0075BD06 ret
}

// BroLvl_eiledorf_Event6Cemetery_WaitTillLoop_75BD10 (0075BD10): the texts e6_cemetary_goodguy_1, targetname, cemetery_gate_chain, e6_cemetary_goodguy_2, CP1, e6_cemetary_goodguy_3, CP2, e6_cemetary_goodguy_4, CP4, e6_cemetary_badguy_1, e6_cemetary_badguy_2, e6_cemetary_badguy_3, e6_cemetary_badguy_4, e6_cemetary_badguy_5, e6_cemetary_badguy_6, stop magic bullet shield, done; calls ScriptString_FromText, ScriptString_Release, DynArray_PushBack, DynArray_Resize, Scr_WaitTill, Scr_HashName, Scr_Free; the script interface's 0x9221C4, 0x922520, 0x922DF4, 0x9221CC, 0x922688, 0x9223A0, 0x922928, 0x92216C, 0x9221A4, 0x9222BC, 0x922618; a loop; an SEH frame
void BroLvl_eiledorf_Event6Cemetery_WaitTillLoop_75BD10(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0075BD10 push 0xFFFFFFFF
    Push(c, 0x367768u);  // 0075BD12 push 0x367768
    c.eax = R32(c.fs_base);  // 0075BD17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0075BD1D push eax
    W32(c.fs_base, c.esp);  // 0075BD1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 0075BD25 sub esp, 0x18
    Push(c, c.ebx);  // 0075BD28 push ebx
    Push(c, c.ebp);  // 0075BD29 push ebp
    c.ebx = 0u;  // 0075BD2A xor ebx, ebx
    Push(c, c.esi);  // 0075BD2C push esi
    Push(c, c.edi);  // 0075BD2D push edi
    W32(c.esp + 0x1Cu, c.ebx);  // 0075BD2E mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 0075BD32 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 0075BD36 mov [esp+0x24], ebx
    Push(c, 0x8204F0u);  // 0075BD3A push 0x8204F0
    c.ecx = c.esp + 0x14u;  // 0075BD3F lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.ebx);  // 0075BD43 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0075BD4C);  // 0075BD47 call 0x0011EB50
    Push(c, c.ebx);  // 0075BD4C push ebx
    Push(c, c.ebx);  // 0075BD4D push ebx
    Push(c, c.ebx);  // 0075BD4E push ebx
    c.eax = c.esp + 0x1Cu;  // 0075BD4F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0075BD53 push 0xD786B4C
    Push(c, c.eax);  // 0075BD58 push eax
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 0075BD59 mov byte ptr [esp+0x44], 0x01
    CallAt(c, R32(0x9221C4u), 0x0075BD64);  // 0075BD5E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0075BD64 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0075BD67 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0075BD6B mov esi, eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0075BD6D mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0075BD76);  // 0075BD71 call 0x0011D640
    Push(c, c.ebx);  // 0075BD76 push ebx
    Push(c, c.esi);  // 0075BD77 push esi
    CallAt(c, R32(0x922520u), 0x0075BD7E);  // 0075BD78 call [0x00922520]
    c.ecx = R32(0x922030u);  // 0075BD7E mov ecx, [0x00922030]
    W32(c.ecx + 0x8CCu, c.eax);  // 0075BD84 mov [ecx+0x8CC], eax
    c.edx = R32(0x922030u);  // 0075BD8A mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x8CCu);  // 0075BD90 mov eax, [edx+0x8CC]
    Push(c, 0x42000000u);  // 0075BD96 push 0x42000000
    Push(c, c.eax);  // 0075BD9B push eax
    CallAt(c, R32(0x922DF4u), 0x0075BDA2);  // 0075BD9C call [0x00922DF4]
    c.esp = c.esp + 0x10u;  // 0075BDA2 add esp, 0x10
    Push(c, 0x82DDA8u);  // 0075BDA5 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0075BDAA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075BDB3);  // 0075BDAE call 0x0011EB50
    Push(c, 0x8203F8u);  // 0075BDB3 push 0x8203F8
    c.ecx = c.esp + 0x18u;  // 0075BDB8 lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 0075BDBC mov byte ptr [esp+0x34], 0x02
    CallAt(c, 0x0011EB50, 0x0075BDC6);  // 0075BDC1 call 0x0011EB50
    Push(c, c.ebx);  // 0075BDC6 push ebx
    Push(c, c.ebx);  // 0075BDC7 push ebx
    c.ecx = c.esp + 0x20u;  // 0075BDC8 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0075BDCC push ecx
    c.edx = c.esp + 0x20u;  // 0075BDCD lea edx, [esp+0x20]
    Push(c, c.edx);  // 0075BDD1 push edx
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 0075BDD2 mov byte ptr [esp+0x40], 0x03
    CallAt(c, R32(0x9221CCu), 0x0075BDDD);  // 0075BDD7 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0075BDDD add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 0075BDE3 mov [esp+0x10], eax
    if (ua == ub) {  // 0075BDE7 jnz 0x0075BDED
        W32(c.esp + 0x10u, c.ebx);  // 0075BDE9 mov [esp+0x10], ebx
    }
    c.eax = R32(0x922030u);  // 0075BDED mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x8CCu);  // 0075BDF2 mov eax, [eax+0x8CC]
    c.ecx = c.esp + 0x10u;  // 0075BDF8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0075BDFC push ecx
    Push(c, c.eax);  // 0075BDFD push eax
    CallAt(c, R32(0x922688u), 0x0075BE04);  // 0075BDFE call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0075BE04 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0075BE07 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 0075BE0B mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D640, 0x0075BE15);  // 0075BE10 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0075BE15 lea ecx, [esp+0x18]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0075BE19 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0075BE22);  // 0075BE1D call 0x0011D640
    c.eax = R32(0x922030u);  // 0075BE22 mov eax, [0x00922030]
    c.eax = c.eax + 0x8CCu;  // 0075BE27 add eax, 0x8CC
    Push(c, c.eax);  // 0075BE2C push eax
    c.ecx = c.esp + 0x20u;  // 0075BE2D lea ecx, [esp+0x20]
    CallAt(c, 0x00015B50, 0x0075BE36);  // 0075BE31 call 0x00015B50
    Push(c, 0x8204D8u);  // 0075BE36 push 0x8204D8
    c.ecx = c.esp + 0x1Cu;  // 0075BE3B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075BE44);  // 0075BE3F call 0x0011EB50
    Push(c, c.ebx);  // 0075BE44 push ebx
    Push(c, c.ebx);  // 0075BE45 push ebx
    Push(c, c.ebx);  // 0075BE46 push ebx
    c.edx = c.esp + 0x24u;  // 0075BE47 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0075BE4B push 0xD786B4C
    Push(c, c.edx);  // 0075BE50 push edx
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 0075BE51 mov byte ptr [esp+0x44], 0x04
    CallAt(c, R32(0x9221C4u), 0x0075BE5C);  // 0075BE56 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0075BE5C add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0075BE5F lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0075BE63 mov esi, eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0075BE65 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0075BE6E);  // 0075BE69 call 0x0011D640
    Push(c, c.ebx);  // 0075BE6E push ebx
    Push(c, c.esi);  // 0075BE6F push esi
    CallAt(c, R32(0x922520u), 0x0075BE76);  // 0075BE70 call [0x00922520]
    c.ecx = R32(0x922030u);  // 0075BE76 mov ecx, [0x00922030]
    W32(c.ecx + 0x9ACu, c.eax);  // 0075BE7C mov [ecx+0x9AC], eax
    c.edx = R32(0x922030u);  // 0075BE82 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x9ACu);  // 0075BE88 mov eax, [edx+0x9AC]
    Push(c, 0x42000000u);  // 0075BE8E push 0x42000000
    Push(c, c.eax);  // 0075BE93 push eax
    CallAt(c, R32(0x922DF4u), 0x0075BE9A);  // 0075BE94 call [0x00922DF4]
    c.esp = c.esp + 0x10u;  // 0075BE9A add esp, 0x10
    Push(c, 0x82DDA8u);  // 0075BE9D push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0075BEA2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0075BEAB);  // 0075BEA6 call 0x0011EB50
    Push(c, 0x8204D4u);  // 0075BEAB push 0x8204D4
    c.ecx = c.esp + 0x18u;  // 0075BEB0 lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t(0x5u));  // 0075BEB4 mov byte ptr [esp+0x34], 0x05
    CallAt(c, 0x0011EB50, 0x0075BEBE);  // 0075BEB9 call 0x0011EB50
    Push(c, c.ebx);  // 0075BEBE push ebx
    Push(c, c.ebx);  // 0075BEBF push ebx
    c.ecx = c.esp + 0x18u;  // 0075BEC0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0075BEC4 push ecx
    c.edx = c.esp + 0x20u;  // 0075BEC5 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0075BEC9 push edx
    W8(c.esp + 0x40u, uint8_t(0x6u));  // 0075BECA mov byte ptr [esp+0x40], 0x06
    CallAt(c, R32(0x9221CCu), 0x0075BED5);  // 0075BECF call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0075BED5 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 0075BEDB mov [esp+0x18], eax
    if (ua == ub) {  // 0075BEDF jnz 0x0075BEE5
        W32(c.esp + 0x18u, c.ebx);  // 0075BEE1 mov [esp+0x18], ebx
    }
    c.eax = R32(0x922030u);  // 0075BEE5 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x9ACu);  // 0075BEEA mov eax, [eax+0x9AC]
    c.ecx = c.esp + 0x18u;  // 0075BEF0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0075BEF4 push ecx
    Push(c, c.eax);  // 0075BEF5 push eax
    CallAt(c, R32(0x922688u), 0x0075BEFC);  // 0075BEF6 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0075BEFC add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0075BEFF lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x5u));  // 0075BF03 mov byte ptr [esp+0x30], 0x05
    CallAt(c, 0x0011D640, 0x0075BF0D);  // 0075BF08 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0075BF0D lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0075BF11 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0075BF1A);  // 0075BF15 call 0x0011D640
    c.eax = R32(0x922030u);  // 0075BF1A mov eax, [0x00922030]
    c.eax = c.eax + 0x9ACu;  // 0075BF1F add eax, 0x9AC
    Push(c, c.eax);  // 0075BF24 push eax
    c.ecx = c.esp + 0x20u;  // 0075BF25 lea ecx, [esp+0x20]
    CallAt(c, 0x00015B50, 0x0075BF2E);  // 0075BF29 call 0x00015B50
    Push(c, 0x8204BCu);  // 0075BF2E push 0x8204BC
    c.ecx = c.esp + 0x1Cu;  // 0075BF33 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075BF3C);  // 0075BF37 call 0x0011EB50
    Push(c, c.ebx);  // 0075BF3C push ebx
    Push(c, c.ebx);  // 0075BF3D push ebx
    Push(c, c.ebx);  // 0075BF3E push ebx
    c.edx = c.esp + 0x24u;  // 0075BF3F lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0075BF43 push 0xD786B4C
    Push(c, c.edx);  // 0075BF48 push edx
    W8(c.esp + 0x44u, uint8_t(0x7u));  // 0075BF49 mov byte ptr [esp+0x44], 0x07
    CallAt(c, R32(0x9221C4u), 0x0075BF54);  // 0075BF4E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0075BF54 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0075BF57 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0075BF5B mov esi, eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0075BF5D mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0075BF66);  // 0075BF61 call 0x0011D640
    Push(c, c.ebx);  // 0075BF66 push ebx
    Push(c, c.esi);  // 0075BF67 push esi
    CallAt(c, R32(0x922520u), 0x0075BF6E);  // 0075BF68 call [0x00922520]
    c.ecx = R32(0x922030u);  // 0075BF6E mov ecx, [0x00922030]
    W32(c.ecx + 0x9A4u, c.eax);  // 0075BF74 mov [ecx+0x9A4], eax
    c.edx = R32(0x922030u);  // 0075BF7A mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x9A4u);  // 0075BF80 mov eax, [edx+0x9A4]
    Push(c, 0x42000000u);  // 0075BF86 push 0x42000000
    Push(c, c.eax);  // 0075BF8B push eax
    CallAt(c, R32(0x922DF4u), 0x0075BF92);  // 0075BF8C call [0x00922DF4]
    c.esp = c.esp + 0x10u;  // 0075BF92 add esp, 0x10
    Push(c, 0x82DDA8u);  // 0075BF95 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0075BF9A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0075BFA3);  // 0075BF9E call 0x0011EB50
    Push(c, 0x8204B8u);  // 0075BFA3 push 0x8204B8
    c.ecx = c.esp + 0x18u;  // 0075BFA8 lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t(0x8u));  // 0075BFAC mov byte ptr [esp+0x34], 0x08
    CallAt(c, 0x0011EB50, 0x0075BFB6);  // 0075BFB1 call 0x0011EB50
    Push(c, c.ebx);  // 0075BFB6 push ebx
    Push(c, c.ebx);  // 0075BFB7 push ebx
    c.ecx = c.esp + 0x18u;  // 0075BFB8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0075BFBC push ecx
    c.edx = c.esp + 0x20u;  // 0075BFBD lea edx, [esp+0x20]
    Push(c, c.edx);  // 0075BFC1 push edx
    W8(c.esp + 0x40u, uint8_t(0x9u));  // 0075BFC2 mov byte ptr [esp+0x40], 0x09
    CallAt(c, R32(0x9221CCu), 0x0075BFCD);  // 0075BFC7 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0075BFCD add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 0075BFD3 mov [esp+0x18], eax
    if (ua == ub) {  // 0075BFD7 jnz 0x0075BFDD
        W32(c.esp + 0x18u, c.ebx);  // 0075BFD9 mov [esp+0x18], ebx
    }
    c.eax = R32(0x922030u);  // 0075BFDD mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x9A4u);  // 0075BFE2 mov eax, [eax+0x9A4]
    c.ecx = c.esp + 0x18u;  // 0075BFE8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0075BFEC push ecx
    Push(c, c.eax);  // 0075BFED push eax
    CallAt(c, R32(0x922688u), 0x0075BFF4);  // 0075BFEE call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0075BFF4 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0075BFF7 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x8u));  // 0075BFFB mov byte ptr [esp+0x30], 0x08
    CallAt(c, 0x0011D640, 0x0075C005);  // 0075C000 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0075C005 lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0075C009 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0075C012);  // 0075C00D call 0x0011D640
    c.eax = R32(0x922030u);  // 0075C012 mov eax, [0x00922030]
    c.eax = c.eax + 0x9A4u;  // 0075C017 add eax, 0x9A4
    Push(c, c.eax);  // 0075C01C push eax
    c.ecx = c.esp + 0x20u;  // 0075C01D lea ecx, [esp+0x20]
    CallAt(c, 0x00015B50, 0x0075C026);  // 0075C021 call 0x00015B50
    Push(c, 0x8204A0u);  // 0075C026 push 0x8204A0
    c.ecx = c.esp + 0x1Cu;  // 0075C02B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075C034);  // 0075C02F call 0x0011EB50
    Push(c, c.ebx);  // 0075C034 push ebx
    Push(c, c.ebx);  // 0075C035 push ebx
    Push(c, c.ebx);  // 0075C036 push ebx
    c.edx = c.esp + 0x24u;  // 0075C037 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0075C03B push 0xD786B4C
    Push(c, c.edx);  // 0075C040 push edx
    W8(c.esp + 0x44u, uint8_t(0xAu));  // 0075C041 mov byte ptr [esp+0x44], 0x0A
    CallAt(c, R32(0x9221C4u), 0x0075C04C);  // 0075C046 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0075C04C add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0075C04F lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0075C053 mov esi, eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0075C055 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0075C05E);  // 0075C059 call 0x0011D640
    Push(c, c.ebx);  // 0075C05E push ebx
    Push(c, c.esi);  // 0075C05F push esi
    CallAt(c, R32(0x922520u), 0x0075C066);  // 0075C060 call [0x00922520]
    c.ecx = R32(0x922030u);  // 0075C066 mov ecx, [0x00922030]
    W32(c.ecx + 0x840u, c.eax);  // 0075C06C mov [ecx+0x840], eax
    c.edx = R32(0x922030u);  // 0075C072 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x840u);  // 0075C078 mov eax, [edx+0x840]
    Push(c, 0x42000000u);  // 0075C07E push 0x42000000
    Push(c, c.eax);  // 0075C083 push eax
    CallAt(c, R32(0x922DF4u), 0x0075C08A);  // 0075C084 call [0x00922DF4]
    c.esp = c.esp + 0x10u;  // 0075C08A add esp, 0x10
    Push(c, 0x82DDA8u);  // 0075C08D push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0075C092 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0075C09B);  // 0075C096 call 0x0011EB50
    Push(c, 0x82049Cu);  // 0075C09B push 0x82049C
    c.ecx = c.esp + 0x18u;  // 0075C0A0 lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t(0xBu));  // 0075C0A4 mov byte ptr [esp+0x34], 0x0B
    CallAt(c, 0x0011EB50, 0x0075C0AE);  // 0075C0A9 call 0x0011EB50
    Push(c, c.ebx);  // 0075C0AE push ebx
    Push(c, c.ebx);  // 0075C0AF push ebx
    c.ecx = c.esp + 0x18u;  // 0075C0B0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0075C0B4 push ecx
    c.edx = c.esp + 0x20u;  // 0075C0B5 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0075C0B9 push edx
    W8(c.esp + 0x40u, uint8_t(0xCu));  // 0075C0BA mov byte ptr [esp+0x40], 0x0C
    CallAt(c, R32(0x9221CCu), 0x0075C0C5);  // 0075C0BF call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0075C0C5 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 0075C0CB mov [esp+0x18], eax
    if (ua == ub) {  // 0075C0CF jnz 0x0075C0D5
        W32(c.esp + 0x18u, c.ebx);  // 0075C0D1 mov [esp+0x18], ebx
    }
    c.eax = R32(0x922030u);  // 0075C0D5 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x840u);  // 0075C0DA mov eax, [eax+0x840]
    c.ecx = c.esp + 0x18u;  // 0075C0E0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0075C0E4 push ecx
    Push(c, c.eax);  // 0075C0E5 push eax
    CallAt(c, R32(0x922688u), 0x0075C0EC);  // 0075C0E6 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0075C0EC add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0075C0EF lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0xBu));  // 0075C0F3 mov byte ptr [esp+0x30], 0x0B
    CallAt(c, 0x0011D640, 0x0075C0FD);  // 0075C0F8 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0075C0FD lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0075C101 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0075C10A);  // 0075C105 call 0x0011D640
    c.eax = R32(0x922030u);  // 0075C10A mov eax, [0x00922030]
    c.eax = c.eax + 0x840u;  // 0075C10F add eax, 0x840
    Push(c, c.eax);  // 0075C114 push eax
    c.ecx = c.esp + 0x20u;  // 0075C115 lea ecx, [esp+0x20]
    CallAt(c, 0x00015B50, 0x0075C11E);  // 0075C119 call 0x00015B50
    c.edx = R32(0x922030u);  // 0075C11E mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x8CCu);  // 0075C124 mov eax, [edx+0x8CC]
    Push(c, c.ebx);  // 0075C12A push ebx
    Push(c, 0x1u);  // 0075C12B push 0x01
    Push(c, c.ebx);  // 0075C12D push ebx
    Push(c, c.eax);  // 0075C12E push eax
    CallAt(c, R32(0x9223A0u), 0x0075C135);  // 0075C12F call [0x009223A0]
    c.eax = R32(0x922030u);  // 0075C135 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x9ACu);  // 0075C13A mov eax, [eax+0x9AC]
    Push(c, c.ebx);  // 0075C140 push ebx
    Push(c, 0x1u);  // 0075C141 push 0x01
    Push(c, c.ebx);  // 0075C143 push ebx
    Push(c, c.eax);  // 0075C144 push eax
    CallAt(c, R32(0x9223A0u), 0x0075C14B);  // 0075C145 call [0x009223A0]
    c.ecx = R32(0x922030u);  // 0075C14B mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x9A4u);  // 0075C151 mov eax, [ecx+0x9A4]
    Push(c, c.ebx);  // 0075C157 push ebx
    Push(c, 0x1u);  // 0075C158 push 0x01
    Push(c, c.ebx);  // 0075C15A push ebx
    Push(c, c.eax);  // 0075C15B push eax
    CallAt(c, R32(0x9223A0u), 0x0075C162);  // 0075C15C call [0x009223A0]
    c.edx = R32(0x922030u);  // 0075C162 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x840u);  // 0075C168 mov eax, [edx+0x840]
    Push(c, c.ebx);  // 0075C16E push ebx
    Push(c, 0x1u);  // 0075C16F push 0x01
    Push(c, c.ebx);  // 0075C171 push ebx
    Push(c, c.eax);  // 0075C172 push eax
    CallAt(c, R32(0x9223A0u), 0x0075C179);  // 0075C173 call [0x009223A0]
    c.esp = c.esp + 0x40u;  // 0075C179 add esp, 0x40
    Push(c, 0x820484u);  // 0075C17C push 0x820484
    c.ecx = c.esp + 0x1Cu;  // 0075C181 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075C18A);  // 0075C185 call 0x0011EB50
    Push(c, c.ebx);  // 0075C18A push ebx
    Push(c, c.ebx);  // 0075C18B push ebx
    Push(c, c.ebx);  // 0075C18C push ebx
    c.eax = c.esp + 0x24u;  // 0075C18D lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0075C191 push 0xD786B4C
    Push(c, c.eax);  // 0075C196 push eax
    W8(c.esp + 0x44u, uint8_t(0xDu));  // 0075C197 mov byte ptr [esp+0x44], 0x0D
    CallAt(c, R32(0x9221C4u), 0x0075C1A2);  // 0075C19C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0075C1A2 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0075C1A5 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0075C1A9 mov esi, eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0075C1AB mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0075C1B4);  // 0075C1AF call 0x0011D640
    Push(c, c.ebx);  // 0075C1B4 push ebx
    Push(c, c.esi);  // 0075C1B5 push esi
    CallAt(c, R32(0x922520u), 0x0075C1BC);  // 0075C1B6 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0075C1BC add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0075C1BF lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0075C1C3 push ecx
    c.ecx = c.esp + 0x20u;  // 0075C1C4 lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, c.eax);  // 0075C1C8 mov [esp+0x14], eax
    CallAt(c, 0x00015B50, 0x0075C1D1);  // 0075C1CC call 0x00015B50
    Push(c, 0x82046Cu);  // 0075C1D1 push 0x82046C
    c.ecx = c.esp + 0x1Cu;  // 0075C1D6 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075C1DF);  // 0075C1DA call 0x0011EB50
    Push(c, c.ebx);  // 0075C1DF push ebx
    Push(c, c.ebx);  // 0075C1E0 push ebx
    W8(c.esp + 0x38u, uint8_t(0xEu));  // 0075C1E1 mov byte ptr [esp+0x38], 0x0E
    Push(c, c.ebx);  // 0075C1E6 push ebx
    c.edx = c.esp + 0x24u;  // 0075C1E7 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0075C1EB push 0xD786B4C
    Push(c, c.edx);  // 0075C1F0 push edx
    CallAt(c, R32(0x9221C4u), 0x0075C1F7);  // 0075C1F1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0075C1F7 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0075C1FA lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0075C1FE mov esi, eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0075C200 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0075C209);  // 0075C204 call 0x0011D640
    Push(c, c.ebx);  // 0075C209 push ebx
    Push(c, c.esi);  // 0075C20A push esi
    CallAt(c, R32(0x922520u), 0x0075C211);  // 0075C20B call [0x00922520]
    W32(c.esp + 0x18u, c.eax);  // 0075C211 mov [esp+0x18], eax
    c.esp = c.esp + 0x8u;  // 0075C215 add esp, 0x08
    c.eax = c.esp + 0x10u;  // 0075C218 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0075C21C push eax
    c.ecx = c.esp + 0x20u;  // 0075C21D lea ecx, [esp+0x20]
    CallAt(c, 0x00015B50, 0x0075C226);  // 0075C221 call 0x00015B50
    Push(c, 0x820454u);  // 0075C226 push 0x820454
    c.ecx = c.esp + 0x1Cu;  // 0075C22B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075C234);  // 0075C22F call 0x0011EB50
    Push(c, c.ebx);  // 0075C234 push ebx
    Push(c, c.ebx);  // 0075C235 push ebx
    Push(c, c.ebx);  // 0075C236 push ebx
    c.ecx = c.esp + 0x24u;  // 0075C237 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0075C23B push 0xD786B4C
    Push(c, c.ecx);  // 0075C240 push ecx
    W8(c.esp + 0x44u, uint8_t(0xFu));  // 0075C241 mov byte ptr [esp+0x44], 0x0F
    CallAt(c, R32(0x9221C4u), 0x0075C24C);  // 0075C246 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0075C24C add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0075C24F lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0075C253 mov esi, eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0075C255 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0075C25E);  // 0075C259 call 0x0011D640
    Push(c, c.ebx);  // 0075C25E push ebx
    Push(c, c.esi);  // 0075C25F push esi
    CallAt(c, R32(0x922520u), 0x0075C266);  // 0075C260 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0075C266 add esp, 0x08
    c.edx = c.esp + 0x10u;  // 0075C269 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0075C26D push edx
    c.ecx = c.esp + 0x20u;  // 0075C26E lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, c.eax);  // 0075C272 mov [esp+0x14], eax
    CallAt(c, 0x00015B50, 0x0075C27B);  // 0075C276 call 0x00015B50
    Push(c, 0x82043Cu);  // 0075C27B push 0x82043C
    c.ecx = c.esp + 0x1Cu;  // 0075C280 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075C289);  // 0075C284 call 0x0011EB50
    Push(c, c.ebx);  // 0075C289 push ebx
    Push(c, c.ebx);  // 0075C28A push ebx
    Push(c, c.ebx);  // 0075C28B push ebx
    c.eax = c.esp + 0x24u;  // 0075C28C lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0075C290 push 0xD786B4C
    Push(c, c.eax);  // 0075C295 push eax
    W8(c.esp + 0x44u, uint8_t(0x10u));  // 0075C296 mov byte ptr [esp+0x44], 0x10
    CallAt(c, R32(0x9221C4u), 0x0075C2A1);  // 0075C29B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0075C2A1 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0075C2A4 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0075C2A8 mov esi, eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0075C2AA mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0075C2B3);  // 0075C2AE call 0x0011D640
    Push(c, c.ebx);  // 0075C2B3 push ebx
    Push(c, c.esi);  // 0075C2B4 push esi
    CallAt(c, R32(0x922520u), 0x0075C2BB);  // 0075C2B5 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0075C2BB add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0075C2BE lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0075C2C2 push ecx
    c.ecx = c.esp + 0x20u;  // 0075C2C3 lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, c.eax);  // 0075C2C7 mov [esp+0x14], eax
    CallAt(c, 0x00015B50, 0x0075C2D0);  // 0075C2CB call 0x00015B50
    Push(c, 0x820424u);  // 0075C2D0 push 0x820424
    c.ecx = c.esp + 0x1Cu;  // 0075C2D5 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075C2DE);  // 0075C2D9 call 0x0011EB50
    Push(c, c.ebx);  // 0075C2DE push ebx
    Push(c, c.ebx);  // 0075C2DF push ebx
    Push(c, c.ebx);  // 0075C2E0 push ebx
    Push(c, 0xD786B4Cu);  // 0075C2E1 push 0xD786B4C
    c.edx = c.esp + 0x28u;  // 0075C2E6 lea edx, [esp+0x28]
    W8(c.esp + 0x40u, uint8_t(0x11u));  // 0075C2EA mov byte ptr [esp+0x40], 0x11
    Push(c, c.edx);  // 0075C2EF push edx
    CallAt(c, R32(0x9221C4u), 0x0075C2F6);  // 0075C2F0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0075C2F6 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0075C2F9 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0075C2FD mov esi, eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0075C2FF mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0075C308);  // 0075C303 call 0x0011D640
    Push(c, c.ebx);  // 0075C308 push ebx
    Push(c, c.esi);  // 0075C309 push esi
    CallAt(c, R32(0x922520u), 0x0075C310);  // 0075C30A call [0x00922520]
    W32(c.esp + 0x18u, c.eax);  // 0075C310 mov [esp+0x18], eax
    c.esp = c.esp + 0x8u;  // 0075C314 add esp, 0x08
    c.eax = c.esp + 0x10u;  // 0075C317 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0075C31B push eax
    c.ecx = c.esp + 0x20u;  // 0075C31C lea ecx, [esp+0x20]
    CallAt(c, 0x00015B50, 0x0075C325);  // 0075C320 call 0x00015B50
    Push(c, 0x82040Cu);  // 0075C325 push 0x82040C
    c.ecx = c.esp + 0x1Cu;  // 0075C32A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075C333);  // 0075C32E call 0x0011EB50
    Push(c, c.ebx);  // 0075C333 push ebx
    Push(c, c.ebx);  // 0075C334 push ebx
    Push(c, c.ebx);  // 0075C335 push ebx
    c.ecx = c.esp + 0x24u;  // 0075C336 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0075C33A push 0xD786B4C
    Push(c, c.ecx);  // 0075C33F push ecx
    W8(c.esp + 0x44u, uint8_t(0x12u));  // 0075C340 mov byte ptr [esp+0x44], 0x12
    CallAt(c, R32(0x9221C4u), 0x0075C34B);  // 0075C345 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0075C34B add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0075C34E lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0075C352 mov esi, eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0075C354 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0075C35D);  // 0075C358 call 0x0011D640
    Push(c, c.ebx);  // 0075C35D push ebx
    Push(c, c.esi);  // 0075C35E push esi
    CallAt(c, R32(0x922520u), 0x0075C365);  // 0075C35F call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0075C365 add esp, 0x08
    c.edx = c.esp + 0x10u;  // 0075C368 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0075C36C push edx
    c.ecx = c.esp + 0x20u;  // 0075C36D lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, c.eax);  // 0075C371 mov [esp+0x14], eax
    CallAt(c, 0x00015B50, 0x0075C37A);  // 0075C375 call 0x00015B50
    c.ecx = R32(0x922030u);  // 0075C37A mov ecx, [0x00922030]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x896u)));  // 0075C380 mov al, byte ptr [ecx+0x896]
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) goto loc_0075C490;  // 0075C388 jnz 0x0075C490
    c.ebp = R32(c.esp + 0x24u);  // 0075C38E mov ebp, [esp+0x24]
    c.eax = 0u;  // 0075C392 xor eax, eax
    c.esi = 0u;  // 0075C394 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(c.ebx)) ? 1u : 0u);  // 0075C398 setnle al
    if (c.eax == c.ebx) goto loc_0075C40F;  // 0075C39D jz 0x0075C40F
loc_0075C3A0:
    if (c.esi < c.ebp) {  // 0075C3A2 jnb 0x0075C3AD
        c.eax = R32(c.esp + 0x1Cu);  // 0075C3A4 mov eax, [esp+0x1C]
        c.eax = c.eax + c.esi * 4;  // 0075C3A8 lea eax, [eax+esi*4]
        goto loc_0075C3C9;  // 0075C3AB jmp 0x0075C3C9
    }
    c.eax = c.esi + 0x1u;  // 0075C3AD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0075C3B0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0075C3B3 push ecx
    Push(c, c.eax);  // 0075C3B4 push eax
    c.ecx = c.esp + 0x24u;  // 0075C3B5 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x0075C3BE);  // 0075C3B9 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 0075C3BE mov edx, [esp+0x1C]
    c.ebp = R32(c.esp + 0x24u);  // 0075C3C2 mov ebp, [esp+0x24]
    c.eax = c.edx + c.esi * 4;  // 0075C3C6 lea eax, [edx+esi*4]
loc_0075C3C9:
    c.edi = R32(c.eax);  // 0075C3C9 mov edi, [eax]
    Push(c, 0xCu);  // 0075C3CB push 0x0C
    CallAt(c, R32(0x922928u), 0x0075C3D3);  // 0075C3CD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075C3D3 add esp, 0x04
    if (c.eax != c.ebx) {  // 0075C3D8 jz 0x0075C3EC
        W32(c.eax, 0x7F5BA0u);  // 0075C3DA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 0075C3E0 mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.edi);  // 0075C3E7 mov [eax+0x08], edi
        goto loc_0075C3EE;  // 0075C3EA jmp 0x0075C3EE
    }
    c.eax = 0u;  // 0075C3EC xor eax, eax
loc_0075C3EE:
    Push(c, c.ebx);  // 0075C3EE push ebx
    Push(c, c.eax);  // 0075C3EF push eax
    Push(c, c.edi);  // 0075C3F0 push edi
    Push(c, c.ebx);  // 0075C3F1 push ebx
    Push(c, c.ebx);  // 0075C3F2 push ebx
    Push(c, c.ebx);  // 0075C3F3 push ebx
    CallAt(c, R32(0x92216Cu), 0x0075C3FA);  // 0075C3F4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0075C3FA add esp, 0x18
    c.esi = c.esi + 1u;  // 0075C3FD inc esi
    c.eax = 0u;  // 0075C3FE xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebp)) ? 1u : 0u);  // 0075C402 setl al
    if (c.eax != c.ebx) goto loc_0075C3A0;  // 0075C407 jnz 0x0075C3A0
    c.ecx = R32(0x922030u);  // 0075C409 mov ecx, [0x00922030]
loc_0075C40F:
    if (c.ecx != c.ebx) {  // 0075C411 jz 0x0075C418
        c.ecx = c.ecx + 0x4u;  // 0075C413 add ecx, 0x04
        goto loc_0075C41A;  // 0075C416 jmp 0x0075C41A
    }
    c.ecx = 0u;  // 0075C418 xor ecx, ecx
loc_0075C41A:
    c.eax = 0xD5B228BAu;  // 0075C41A mov eax, 0xD5B228BA
    Push(c, c.eax);  // 0075C41F push eax
    Push(c, c.ecx);  // 0075C420 push ecx
    c.ecx = R32(c.ecx);  // 0075C421 mov ecx, [ecx]
    c.eax = c.esp;  // 0075C423 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0075C425 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0075C429 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0075C430);  // 0075C42B call 0x0011E570
    c.eax = 0u;  // 0075C430 xor eax, eax
    c.esp = c.esp + 0x8u;  // 0075C432 add esp, 0x08
    c.esi = 0u;  // 0075C435 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(c.ebx)) ? 1u : 0u);  // 0075C439 setnle al
    if (c.eax == c.ebx) goto loc_0075C48A;  // 0075C43E jz 0x0075C48A
loc_0075C440:
    if (c.esi >= c.ebp) {  // 0075C442 jb 0x0075C459
        c.eax = c.esi + 0x1u;  // 0075C444 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0075C447 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0075C44A push ecx
        Push(c, c.eax);  // 0075C44B push eax
        c.ecx = c.esp + 0x24u;  // 0075C44C lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x0075C455);  // 0075C450 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 0075C455 mov ebp, [esp+0x24]
    }
    c.edx = R32(c.esp + 0x1Cu);  // 0075C459 mov edx, [esp+0x1C]
    c.eax = c.esp + 0x18u;  // 0075C45D lea eax, [esp+0x18]
    Push(c, 0x7F64F4u);  // 0075C461 push 0x7F64F4
    Push(c, c.eax);  // 0075C466 push eax
    c.edi = c.edx + c.esi * 4;  // 0075C467 lea edi, [edx+esi*4]
    CallAt(c, 0x0011D890, 0x0075C46F);  // 0075C46A call 0x0011D890
    c.eax = R32(c.eax);  // 0075C46F mov eax, [eax]
    c.ecx = R32(c.edi);  // 0075C471 mov ecx, [edi]
    Push(c, c.eax);  // 0075C473 push eax
    Push(c, c.ecx);  // 0075C474 push ecx
    CallAt(c, R32(0x9221A4u), 0x0075C47B);  // 0075C475 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0075C47B add esp, 0x10
    c.esi = c.esi + 1u;  // 0075C47E inc esi
    c.eax = 0u;  // 0075C47F xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebp)) ? 1u : 0u);  // 0075C483 setl al
    if (c.eax != c.ebx) goto loc_0075C440;  // 0075C488 jnz 0x0075C440
loc_0075C48A:
    c.ecx = R32(0x922030u);  // 0075C48A mov ecx, [0x00922030]
loc_0075C490:
    if (c.ecx != c.ebx) {  // 0075C492 jz 0x0075C499
        c.ecx = c.ecx + 0x4u;  // 0075C494 add ecx, 0x04
        goto loc_0075C49B;  // 0075C497 jmp 0x0075C49B
    }
    c.ecx = 0u;  // 0075C499 xor ecx, ecx
loc_0075C49B:
    c.esi = R32(c.ecx);  // 0075C49B mov esi, [ecx]
    Push(c, 0xCu);  // 0075C49D push 0x0C
    CallAt(c, R32(0x922928u), 0x0075C4A5);  // 0075C49F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075C4A5 add esp, 0x04
    if (c.eax != c.ebx) {  // 0075C4AA jz 0x0075C4BE
        W32(c.eax, 0x7F5BA0u);  // 0075C4AC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x75B340u);  // 0075C4B2 mov dword ptr [eax+0x04], 0x75B340
        W32(c.eax + 0x8u, c.esi);  // 0075C4B9 mov [eax+0x08], esi
        goto loc_0075C4C0;  // 0075C4BC jmp 0x0075C4C0
    }
    c.eax = 0u;  // 0075C4BE xor eax, eax
loc_0075C4C0:
    Push(c, c.ebx);  // 0075C4C0 push ebx
    Push(c, c.eax);  // 0075C4C1 push eax
    Push(c, c.esi);  // 0075C4C2 push esi
    Push(c, c.ebx);  // 0075C4C3 push ebx
    Push(c, c.ebx);  // 0075C4C4 push ebx
    Push(c, c.ebx);  // 0075C4C5 push ebx
    CallAt(c, R32(0x92216Cu), 0x0075C4CC);  // 0075C4C6 call [0x0092216C]
    c.eax = R32(0x922030u);  // 0075C4CC mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 0075C4D1 add esp, 0x18
    if (c.eax != c.ebx) {  // 0075C4D6 jz 0x0075C4DD
        c.eax = c.eax + 0x4u;  // 0075C4D8 add eax, 0x04
        goto loc_0075C4DF;  // 0075C4DB jmp 0x0075C4DF
    }
    c.eax = 0u;  // 0075C4DD xor eax, eax
loc_0075C4DF:
    c.esi = R32(c.eax);  // 0075C4DF mov esi, [eax]
    Push(c, 0xCu);  // 0075C4E1 push 0x0C
    CallAt(c, R32(0x922928u), 0x0075C4E9);  // 0075C4E3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075C4E9 add esp, 0x04
    if (c.eax != c.ebx) {  // 0075C4EE jz 0x0075C502
        W32(c.eax, 0x7F5BA0u);  // 0075C4F0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x74F270u);  // 0075C4F6 mov dword ptr [eax+0x04], 0x74F270
        W32(c.eax + 0x8u, c.esi);  // 0075C4FD mov [eax+0x08], esi
        goto loc_0075C504;  // 0075C500 jmp 0x0075C504
    }
    c.eax = 0u;  // 0075C502 xor eax, eax
loc_0075C504:
    Push(c, c.ebx);  // 0075C504 push ebx
    Push(c, c.eax);  // 0075C505 push eax
    Push(c, c.esi);  // 0075C506 push esi
    Push(c, c.ebx);  // 0075C507 push ebx
    Push(c, c.ebx);  // 0075C508 push ebx
    Push(c, c.ebx);  // 0075C509 push ebx
    CallAt(c, R32(0x92216Cu), 0x0075C510);  // 0075C50A call [0x0092216C]
    c.eax = R32(0x922030u);  // 0075C510 mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 0075C515 add esp, 0x18
    if (c.eax != c.ebx) {  // 0075C51A jz 0x0075C521
        c.eax = c.eax + 0x4u;  // 0075C51C add eax, 0x04
        goto loc_0075C523;  // 0075C51F jmp 0x0075C523
    }
    c.eax = 0u;  // 0075C521 xor eax, eax
loc_0075C523:
    c.eax = R32(c.eax);  // 0075C523 mov eax, [eax]
    Push(c, 0x4BEBE305u);  // 0075C525 push 0x4BEBE305
    Push(c, c.eax);  // 0075C52A push eax
    CallAt(c, R32(0x9221A4u), 0x0075C531);  // 0075C52B call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0075C531 add esp, 0x08
    Push(c, 0x83AE34u);  // 0075C534 push 0x83AE34
    c.ecx = c.esp + 0x1Cu;  // 0075C539 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075C542);  // 0075C53D call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 0075C542 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0075C546 push ecx
    Push(c, 0x1u);  // 0075C547 push 0x01
    W8(c.esp + 0x38u, uint8_t(0x13u));  // 0075C549 mov byte ptr [esp+0x38], 0x13
    CallAt(c, R32(0x9222BCu), 0x0075C554);  // 0075C54E call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 0075C554 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0075C557 lea ecx, [esp+0x18]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0075C55B mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0075C564);  // 0075C55F call 0x0011D640
    c.eax = R32(0x922030u);  // 0075C564 mov eax, [0x00922030]
    if (c.eax != c.ebx) {  // 0075C56B jz 0x0075C572
        c.eax = c.eax + 0x4u;  // 0075C56D add eax, 0x04
        goto loc_0075C574;  // 0075C570 jmp 0x0075C574
    }
    c.eax = 0u;  // 0075C572 xor eax, eax
loc_0075C574:
    c.eax = R32(c.eax);  // 0075C574 mov eax, [eax]
    Push(c, 0x799F38C6u);  // 0075C576 push 0x799F38C6
    Push(c, c.eax);  // 0075C57B push eax
    CallAt(c, R32(0x9221A4u), 0x0075C582);  // 0075C57C call [0x009221A4]
    c.edx = R32(0x922030u);  // 0075C582 mov edx, [0x00922030]
    c.xmm[0] = X86Xmm{};  // 0075C588 xorps xmm0, xmm0
    c.esp = c.esp + 0x8u;  // 0075C58B add esp, 0x08
    Push(c, 0x82DDA8u);  // 0075C58E push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0075C593 lea ecx, [esp+0x14]
    W32(c.edx + 0x950u, c.xmm[0].u[0]);  // 0075C597 movss [edx+0x950], xmm0
    CallAt(c, 0x0011EB50, 0x0075C5A4);  // 0075C59F call 0x0011EB50
    Push(c, 0x8203F8u);  // 0075C5A4 push 0x8203F8
    c.ecx = c.esp + 0x18u;  // 0075C5A9 lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t(0x14u));  // 0075C5AD mov byte ptr [esp+0x34], 0x14
    CallAt(c, 0x0011EB50, 0x0075C5B7);  // 0075C5B2 call 0x0011EB50
    Push(c, c.ebx);  // 0075C5B7 push ebx
    Push(c, c.ebx);  // 0075C5B8 push ebx
    c.eax = c.esp + 0x18u;  // 0075C5B9 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0075C5BD push eax
    c.ecx = c.esp + 0x20u;  // 0075C5BE lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0075C5C2 push ecx
    W8(c.esp + 0x40u, uint8_t(0x15u));  // 0075C5C3 mov byte ptr [esp+0x40], 0x15
    CallAt(c, R32(0x9221CCu), 0x0075C5CE);  // 0075C5C8 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0075C5CE add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 0075C5D4 mov [esp+0x18], eax
    if (ua == ub) {  // 0075C5D8 jnz 0x0075C5DE
        W32(c.esp + 0x18u, c.ebx);  // 0075C5DA mov [esp+0x18], ebx
    }
    c.eax = R32(0x922044u);  // 0075C5DE mov eax, [0x00922044]
    c.edx = c.esp + 0x18u;  // 0075C5E3 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0075C5E7 push edx
    Push(c, c.eax);  // 0075C5E8 push eax
    CallAt(c, R32(0x922618u), 0x0075C5EF);  // 0075C5E9 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0075C5EF add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0075C5F2 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x14u));  // 0075C5F6 mov byte ptr [esp+0x30], 0x14
    CallAt(c, 0x0011D640, 0x0075C600);  // 0075C5FB call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0075C600 lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0075C604 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0075C60D);  // 0075C608 call 0x0011D640
    c.eax = R32(0x922030u);  // 0075C60D mov eax, [0x00922030]
    if (c.eax != c.ebx) {  // 0075C614 jz 0x0075C61B
        c.eax = c.eax + 0x4u;  // 0075C616 add eax, 0x04
        goto loc_0075C61D;  // 0075C619 jmp 0x0075C61D
    }
    c.eax = 0u;  // 0075C61B xor eax, eax
loc_0075C61D:
    c.esi = R32(c.eax);  // 0075C61D mov esi, [eax]
    Push(c, 0xCu);  // 0075C61F push 0x0C
    CallAt(c, R32(0x922928u), 0x0075C627);  // 0075C621 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075C627 add esp, 0x04
    if (c.eax != c.ebx) {  // 0075C62C jz 0x0075C640
        W32(c.eax, 0x7F5BA0u);  // 0075C62E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x73DCF0u);  // 0075C634 mov dword ptr [eax+0x04], 0x73DCF0
        W32(c.eax + 0x8u, c.esi);  // 0075C63B mov [eax+0x08], esi
        goto loc_0075C642;  // 0075C63E jmp 0x0075C642
    }
    c.eax = 0u;  // 0075C640 xor eax, eax
loc_0075C642:
    Push(c, c.ebx);  // 0075C642 push ebx
    Push(c, c.eax);  // 0075C643 push eax
    Push(c, c.esi);  // 0075C644 push esi
    Push(c, c.ebx);  // 0075C645 push ebx
    Push(c, c.ebx);  // 0075C646 push ebx
    Push(c, c.ebx);  // 0075C647 push ebx
    CallAt(c, R32(0x92216Cu), 0x0075C64E);  // 0075C648 call [0x0092216C]
    c.eax = R32(c.esp + 0x34u);  // 0075C64E mov eax, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 0075C652 add esp, 0x18
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 0075C657 mov dword ptr [esp+0x30], 0xFFFFFFFF
    if (ua != ub) {  // 0075C65F jz 0x0075C66A
        Push(c, c.eax);  // 0075C661 push eax
        CallAt(c, 0x002F5E10, 0x0075C667);  // 0075C662 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0075C667 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 0075C66A mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 0075C66E pop edi
    c.esi = Pop(c);  // 0075C66F pop esi
    c.ebp = Pop(c);  // 0075C670 pop ebp
    W32(c.fs_base, c.ecx);  // 0075C671 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0075C678 pop ebx
    c.esp = c.esp + 0x24u;  // 0075C679 add esp, 0x24
    return Ret(c);  // 0075C67C ret
}

// BroLvl_eiledorf_RunOn_75CFE0 (0075CFE0): the texts checkpoint, skipto, e10, e10a, e11, e12, e13; calls ScrValue_GetString22D8, ScriptString_Equals, ScriptString_Release, BroLvl_eilendorf_IntroSquadSpots, BroLvl_eiledorf_ThreadImport7439A0, BroLvl_eilendorf_Event4SquadSpots, BroLvl_eiledorf_StartThreads7406C0, FUN_0075ac00, BroLvl_eiledorf_StartThreads740850, BroLvl_eilendorf_EnteringFv1, BroLvl_eiledorf_StartFv1TriggerThreads, BroLvl_eilendorf_PreCommChain_2, BroLvl_eilendorf_PreCommChain, BroLvl_eiledorf_StartThreads7410C0, BroLvl_eilendorf_NorthTrenchChain8, BroLvl_eilendorf_LastBunkerChain4; the script interface's 0x922928, 0x92216C; an SEH frame
void BroLvl_eiledorf_RunOn_75CFE0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0075CFE0 push 0xFFFFFFFF
    Push(c, 0x3677FEu);  // 0075CFE2 push 0x3677FE
    c.eax = R32(c.fs_base);  // 0075CFE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0075CFED push eax
    W32(c.fs_base, c.esp);  // 0075CFEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0075CFF5 sub esp, 0x0C
    Push(c, c.ebx);  // 0075CFF8 push ebx
    Push(c, c.esi);  // 0075CFF9 push esi
    c.eax = c.esp + 0x8u;  // 0075CFFA lea eax, [esp+0x08]
    Push(c, 0x8353B8u);  // 0075CFFE push 0x8353B8
    Push(c, c.eax);  // 0075D003 push eax
    CallAt(c, 0x0011A6B0, 0x0075D009);  // 0075D004 call 0x0011A6B0
    c.esp = c.esp + 0x8u;  // 0075D009 add esp, 0x08
    c.eax = R32(c.esp + 0x8u);  // 0075D00C mov eax, [esp+0x08]
    ua = c.eax;
    W32(c.esp + 0x1Cu, 0x0u);  // 0075D012 mov dword ptr [esp+0x1C], 0x00
    if (ua != 0) {  // 0075D01A jz 0x0075D036
        c.ecx = c.esp + 0x8u;  // 0075D01C lea ecx, [esp+0x08]
        Push(c, 0x82E098u);  // 0075D020 push 0x82E098
        Push(c, c.ecx);  // 0075D025 push ecx
        CallAt(c, 0x0011D7C0, 0x0075D02B);  // 0075D026 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 0075D02B add esp, 0x08
        if ((c.eax & 0xFF) == 0) goto loc_0075D799;  // 0075D030 jz 0x0075D799
    }
    c.edx = c.esp + 0xCu;  // 0075D036 lea edx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 0075D03A push 0x7F4CCC
    Push(c, c.edx);  // 0075D03F push edx
    CallAt(c, 0x0011A6B0, 0x0075D045);  // 0075D040 call 0x0011A6B0
    Push(c, 0x82052Cu);  // 0075D045 push 0x82052C
    Push(c, c.eax);  // 0075D04A push eax
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0075D04B mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D7C0, 0x0075D055);  // 0075D050 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0075D055 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0075D058 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0075D05C mov bl, al
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 0075D05E mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x0075D068);  // 0075D063 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0075D113;  // 0075D06A jz 0x0075D113
    c.eax = R32(0x922030u);  // 0075D070 mov eax, [0x00922030]
    if (c.eax != 0) {  // 0075D077 jz 0x0075D07E
        c.eax = c.eax + 0x4u;  // 0075D079 add eax, 0x04
        goto loc_0075D080;  // 0075D07C jmp 0x0075D080
    }
    c.eax = 0u;  // 0075D07E xor eax, eax
loc_0075D080:
    c.esi = R32(c.eax);  // 0075D080 mov esi, [eax]
    Push(c, 0xCu);  // 0075D082 push 0x0C
    CallAt(c, R32(0x922928u), 0x0075D08A);  // 0075D084 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075D08A add esp, 0x04
    if (c.eax != 0) {  // 0075D08F jz 0x0075D0A3
        W32(c.eax, 0x7F5BA0u);  // 0075D091 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x73FCF0u);  // 0075D097 mov dword ptr [eax+0x04], 0x73FCF0
        W32(c.eax + 0x8u, c.esi);  // 0075D09E mov [eax+0x08], esi
        goto loc_0075D0A5;  // 0075D0A1 jmp 0x0075D0A5
    }
    c.eax = 0u;  // 0075D0A3 xor eax, eax
loc_0075D0A5:
    Push(c, 0x0u);  // 0075D0A5 push 0x00
    Push(c, c.eax);  // 0075D0A7 push eax
    Push(c, c.esi);  // 0075D0A8 push esi
    Push(c, 0x0u);  // 0075D0A9 push 0x00
    Push(c, 0x0u);  // 0075D0AB push 0x00
    Push(c, 0x0u);  // 0075D0AD push 0x00
    CallAt(c, R32(0x92216Cu), 0x0075D0B5);  // 0075D0AF call [0x0092216C]
    c.eax = R32(0x922030u);  // 0075D0B5 mov eax, [0x00922030]
    W32(c.eax + 0x938u, 0x0u);  // 0075D0BA mov dword ptr [eax+0x938], 0x00
    c.eax = R32(0x922030u);  // 0075D0C4 mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 0075D0C9 add esp, 0x18
    if (c.eax != 0) {  // 0075D0CE jz 0x0075D0F2
        c.ecx = c.eax + 0x4u;  // 0075D0D0 lea ecx, [eax+0x04]
        Push(c, c.ecx);  // 0075D0D3 push ecx
        c.ecx = R32(c.ecx);  // 0075D0D4 mov ecx, [ecx]
        c.eax = c.esp;  // 0075D0D6 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0075D0D8 mov [esp+0x14], esp
        W32(c.eax, c.ecx);  // 0075D0DC mov [eax], ecx
        CallAt(c, 0x0075A5D0, 0x0075D0E3);  // 0075D0DE call 0x0075A5D0
        c.esi = R32(c.esp + 0x28u);  // 0075D0E3 mov esi, [esp+0x28]
        c.esp = c.esp + 0x4u;  // 0075D0E7 add esp, 0x04
        W8(c.esi, uint8_t(0x1u));  // 0075D0EA mov byte ptr [esi], 0x01
        goto loc_0075D7A0;  // 0075D0ED jmp 0x0075D7A0
    }
    c.ecx = 0u;  // 0075D0F2 xor ecx, ecx
    Push(c, c.ecx);  // 0075D0F4 push ecx
    c.ecx = R32(c.ecx);  // 0075D0F5 mov ecx, [ecx]
    c.eax = c.esp;  // 0075D0F7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D0F9 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0075D0FD mov [eax], ecx
    CallAt(c, 0x0075A5D0, 0x0075D104);  // 0075D0FF call 0x0075A5D0
    c.esi = R32(c.esp + 0x28u);  // 0075D104 mov esi, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 0075D108 add esp, 0x04
    W8(c.esi, uint8_t(0x1u));  // 0075D10B mov byte ptr [esi], 0x01
    goto loc_0075D7A0;  // 0075D10E jmp 0x0075D7A0
loc_0075D113:
    c.edx = c.esp + 0xCu;  // 0075D113 lea edx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 0075D117 push 0x7F4CCC
    Push(c, c.edx);  // 0075D11C push edx
    CallAt(c, 0x0011A6B0, 0x0075D122);  // 0075D11D call 0x0011A6B0
    Push(c, 0x820528u);  // 0075D122 push 0x820528
    Push(c, c.eax);  // 0075D127 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 0075D128 mov byte ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011D7C0, 0x0075D132);  // 0075D12D call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0075D132 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0075D135 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0075D139 mov bl, al
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 0075D13B mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x0075D145);  // 0075D140 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0075D1AA;  // 0075D147 jz 0x0075D1AA
    c.eax = R32(0x922030u);  // 0075D149 mov eax, [0x00922030]
    if (c.eax != 0) {  // 0075D150 jz 0x0075D157
        c.ecx = c.eax + 0x4u;  // 0075D152 lea ecx, [eax+0x04]
        goto loc_0075D159;  // 0075D155 jmp 0x0075D159
    }
    c.ecx = 0u;  // 0075D157 xor ecx, ecx
loc_0075D159:
    Push(c, c.ecx);  // 0075D159 push ecx
    c.ecx = R32(c.ecx);  // 0075D15A mov ecx, [ecx]
    c.eax = c.esp;  // 0075D15C mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D15E mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0075D162 mov [eax], ecx
    CallAt(c, 0x007439A0, 0x0075D169);  // 0075D164 call 0x007439A0
    c.eax = R32(0x922030u);  // 0075D169 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075D16E add esp, 0x04
    if (c.eax != 0) {  // 0075D173 jz 0x0075D17A
        c.ecx = c.eax + 0x4u;  // 0075D175 lea ecx, [eax+0x04]
        goto loc_0075D17C;  // 0075D178 jmp 0x0075D17C
    }
    c.ecx = 0u;  // 0075D17A xor ecx, ecx
loc_0075D17C:
    c.edx = R32(c.ecx);  // 0075D17C mov edx, [ecx]
    Push(c, c.ecx);  // 0075D17E push ecx
    c.eax = c.esp;  // 0075D17F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D181 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0075D185 mov [eax], edx
    CallAt(c, 0x0075C680, 0x0075D18C);  // 0075D187 call 0x0075C680
    c.eax = R32(0x922030u);  // 0075D18C mov eax, [0x00922030]
    c.esi = R32(c.esp + 0x28u);  // 0075D191 mov esi, [esp+0x28]
    W32(c.eax + 0x938u, 0x4u);  // 0075D195 mov dword ptr [eax+0x938], 0x04
    c.esp = c.esp + 0x4u;  // 0075D19F add esp, 0x04
    W8(c.esi, uint8_t(0x1u));  // 0075D1A2 mov byte ptr [esi], 0x01
    goto loc_0075D7A0;  // 0075D1A5 jmp 0x0075D7A0
loc_0075D1AA:
    c.ecx = c.esp + 0xCu;  // 0075D1AA lea ecx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 0075D1AE push 0x7F4CCC
    Push(c, c.ecx);  // 0075D1B3 push ecx
    CallAt(c, 0x0011A6B0, 0x0075D1B9);  // 0075D1B4 call 0x0011A6B0
    Push(c, 0x820524u);  // 0075D1B9 push 0x820524
    Push(c, c.eax);  // 0075D1BE push eax
    W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 0075D1BF mov byte ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011D7C0, 0x0075D1C9);  // 0075D1C4 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0075D1C9 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0075D1CC lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0075D1D0 mov bl, al
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 0075D1D2 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x0075D1DC);  // 0075D1D7 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0075D268;  // 0075D1DE jz 0x0075D268
    c.eax = R32(0x922030u);  // 0075D1E4 mov eax, [0x00922030]
    if (c.eax != 0) {  // 0075D1EB jz 0x0075D1F2
        c.ecx = c.eax + 0x4u;  // 0075D1ED lea ecx, [eax+0x04]
        goto loc_0075D1F4;  // 0075D1F0 jmp 0x0075D1F4
    }
    c.ecx = 0u;  // 0075D1F2 xor ecx, ecx
loc_0075D1F4:
    c.edx = R32(c.ecx);  // 0075D1F4 mov edx, [ecx]
    Push(c, c.ecx);  // 0075D1F6 push ecx
    c.eax = c.esp;  // 0075D1F7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D1F9 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0075D1FD mov [eax], edx
    CallAt(c, 0x007439A0, 0x0075D204);  // 0075D1FF call 0x007439A0
    c.eax = R32(0x922030u);  // 0075D204 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075D209 add esp, 0x04
    if (c.eax != 0) {  // 0075D20E jz 0x0075D215
        c.ecx = c.eax + 0x4u;  // 0075D210 lea ecx, [eax+0x04]
        goto loc_0075D217;  // 0075D213 jmp 0x0075D217
    }
    c.ecx = 0u;  // 0075D215 xor ecx, ecx
loc_0075D217:
    Push(c, c.ecx);  // 0075D217 push ecx
    c.ecx = R32(c.ecx);  // 0075D218 mov ecx, [ecx]
    c.eax = c.esp;  // 0075D21A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D21C mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0075D220 mov [eax], ecx
    CallAt(c, 0x00743A30, 0x0075D227);  // 0075D222 call 0x00743A30
    c.eax = R32(0x922030u);  // 0075D227 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075D22C add esp, 0x04
    if (c.eax != 0) {  // 0075D231 jz 0x0075D238
        c.ecx = c.eax + 0x4u;  // 0075D233 lea ecx, [eax+0x04]
        goto loc_0075D23A;  // 0075D236 jmp 0x0075D23A
    }
    c.ecx = 0u;  // 0075D238 xor ecx, ecx
loc_0075D23A:
    c.edx = R32(c.ecx);  // 0075D23A mov edx, [ecx]
    Push(c, c.ecx);  // 0075D23C push ecx
    c.eax = c.esp;  // 0075D23D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D23F mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0075D243 mov [eax], edx
    CallAt(c, 0x0075AC00, 0x0075D24A);  // 0075D245 call 0x0075AC00
    c.eax = R32(0x922030u);  // 0075D24A mov eax, [0x00922030]
    c.esi = R32(c.esp + 0x28u);  // 0075D24F mov esi, [esp+0x28]
    W32(c.eax + 0x938u, 0x7u);  // 0075D253 mov dword ptr [eax+0x938], 0x07
    c.esp = c.esp + 0x4u;  // 0075D25D add esp, 0x04
    W8(c.esi, uint8_t(0x1u));  // 0075D260 mov byte ptr [esi], 0x01
    goto loc_0075D7A0;  // 0075D263 jmp 0x0075D7A0
loc_0075D268:
    c.ecx = c.esp + 0xCu;  // 0075D268 lea ecx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 0075D26C push 0x7F4CCC
    Push(c, c.ecx);  // 0075D271 push ecx
    CallAt(c, 0x0011A6B0, 0x0075D277);  // 0075D272 call 0x0011A6B0
    Push(c, 0x820520u);  // 0075D277 push 0x820520
    Push(c, c.eax);  // 0075D27C push eax
    W8(c.esp + 0x2Cu, uint8_t(0x4u));  // 0075D27D mov byte ptr [esp+0x2C], 0x04
    CallAt(c, 0x0011D7C0, 0x0075D287);  // 0075D282 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0075D287 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0075D28A lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0075D28E mov bl, al
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 0075D290 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x0075D29A);  // 0075D295 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0075D34A;  // 0075D29C jz 0x0075D34A
    c.eax = R32(0x922030u);  // 0075D2A2 mov eax, [0x00922030]
    if (c.eax != 0) {  // 0075D2A9 jz 0x0075D2B0
        c.ecx = c.eax + 0x4u;  // 0075D2AB lea ecx, [eax+0x04]
        goto loc_0075D2B2;  // 0075D2AE jmp 0x0075D2B2
    }
    c.ecx = 0u;  // 0075D2B0 xor ecx, ecx
loc_0075D2B2:
    c.edx = R32(c.ecx);  // 0075D2B2 mov edx, [ecx]
    Push(c, c.ecx);  // 0075D2B4 push ecx
    c.eax = c.esp;  // 0075D2B5 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D2B7 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0075D2BB mov [eax], edx
    CallAt(c, 0x007439A0, 0x0075D2C2);  // 0075D2BD call 0x007439A0
    c.eax = R32(0x922030u);  // 0075D2C2 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075D2C7 add esp, 0x04
    if (c.eax != 0) {  // 0075D2CC jz 0x0075D2D3
        c.ecx = c.eax + 0x4u;  // 0075D2CE lea ecx, [eax+0x04]
        goto loc_0075D2D5;  // 0075D2D1 jmp 0x0075D2D5
    }
    c.ecx = 0u;  // 0075D2D3 xor ecx, ecx
loc_0075D2D5:
    Push(c, c.ecx);  // 0075D2D5 push ecx
    c.ecx = R32(c.ecx);  // 0075D2D6 mov ecx, [ecx]
    c.eax = c.esp;  // 0075D2D8 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D2DA mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0075D2DE mov [eax], ecx
    CallAt(c, 0x00743A30, 0x0075D2E5);  // 0075D2E0 call 0x00743A30
    c.eax = R32(0x922030u);  // 0075D2E5 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075D2EA add esp, 0x04
    if (c.eax != 0) {  // 0075D2EF jz 0x0075D2F6
        c.ecx = c.eax + 0x4u;  // 0075D2F1 lea ecx, [eax+0x04]
        goto loc_0075D2F8;  // 0075D2F4 jmp 0x0075D2F8
    }
    c.ecx = 0u;  // 0075D2F6 xor ecx, ecx
loc_0075D2F8:
    c.edx = R32(c.ecx);  // 0075D2F8 mov edx, [ecx]
    Push(c, c.ecx);  // 0075D2FA push ecx
    c.eax = c.esp;  // 0075D2FB mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D2FD mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0075D301 mov [eax], edx
    CallAt(c, 0x00743A90, 0x0075D308);  // 0075D303 call 0x00743A90
    c.eax = R32(0x922030u);  // 0075D308 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075D30D add esp, 0x04
    if (c.eax != 0) {  // 0075D312 jz 0x0075D319
        c.ecx = c.eax + 0x4u;  // 0075D314 lea ecx, [eax+0x04]
        goto loc_0075D31B;  // 0075D317 jmp 0x0075D31B
    }
    c.ecx = 0u;  // 0075D319 xor ecx, ecx
loc_0075D31B:
    Push(c, c.ecx);  // 0075D31B push ecx
    c.ecx = R32(c.ecx);  // 0075D31C mov ecx, [ecx]
    c.eax = c.esp;  // 0075D31E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D320 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0075D324 mov [eax], ecx
    CallAt(c, 0x00758330, 0x0075D32B);  // 0075D326 call 0x00758330
    c.edx = R32(0x922030u);  // 0075D32B mov edx, [0x00922030]
    c.esi = R32(c.esp + 0x28u);  // 0075D331 mov esi, [esp+0x28]
    W32(c.edx + 0x938u, 0xAu);  // 0075D335 mov dword ptr [edx+0x938], 0x0A
    c.esp = c.esp + 0x4u;  // 0075D33F add esp, 0x04
    W8(c.esi, uint8_t(0x1u));  // 0075D342 mov byte ptr [esi], 0x01
    goto loc_0075D7A0;  // 0075D345 jmp 0x0075D7A0
loc_0075D34A:
    c.eax = c.esp + 0xCu;  // 0075D34A lea eax, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 0075D34E push 0x7F4CCC
    Push(c, c.eax);  // 0075D353 push eax
    CallAt(c, 0x0011A6B0, 0x0075D359);  // 0075D354 call 0x0011A6B0
    Push(c, 0x820518u);  // 0075D359 push 0x820518
    Push(c, c.eax);  // 0075D35E push eax
    W8(c.esp + 0x2Cu, uint8_t(0x5u));  // 0075D35F mov byte ptr [esp+0x2C], 0x05
    CallAt(c, 0x0011D7C0, 0x0075D369);  // 0075D364 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0075D369 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0075D36C lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0075D370 mov bl, al
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 0075D372 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x0075D37C);  // 0075D377 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0075D448;  // 0075D37E jz 0x0075D448
    c.eax = R32(0x922030u);  // 0075D384 mov eax, [0x00922030]
    if (c.eax != 0) {  // 0075D38B jz 0x0075D392
        c.ecx = c.eax + 0x4u;  // 0075D38D lea ecx, [eax+0x04]
        goto loc_0075D394;  // 0075D390 jmp 0x0075D394
    }
    c.ecx = 0u;  // 0075D392 xor ecx, ecx
loc_0075D394:
    Push(c, c.ecx);  // 0075D394 push ecx
    c.ecx = R32(c.ecx);  // 0075D395 mov ecx, [ecx]
    c.eax = c.esp;  // 0075D397 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D399 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0075D39D mov [eax], ecx
    CallAt(c, 0x007439A0, 0x0075D3A4);  // 0075D39F call 0x007439A0
    c.eax = R32(0x922030u);  // 0075D3A4 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075D3A9 add esp, 0x04
    if (c.eax != 0) {  // 0075D3AE jz 0x0075D3B5
        c.ecx = c.eax + 0x4u;  // 0075D3B0 lea ecx, [eax+0x04]
        goto loc_0075D3B7;  // 0075D3B3 jmp 0x0075D3B7
    }
    c.ecx = 0u;  // 0075D3B5 xor ecx, ecx
loc_0075D3B7:
    c.edx = R32(c.ecx);  // 0075D3B7 mov edx, [ecx]
    Push(c, c.ecx);  // 0075D3B9 push ecx
    c.eax = c.esp;  // 0075D3BA mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D3BC mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0075D3C0 mov [eax], edx
    CallAt(c, 0x00743A30, 0x0075D3C7);  // 0075D3C2 call 0x00743A30
    c.eax = R32(0x922030u);  // 0075D3C7 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075D3CC add esp, 0x04
    if (c.eax != 0) {  // 0075D3D1 jz 0x0075D3D8
        c.ecx = c.eax + 0x4u;  // 0075D3D3 lea ecx, [eax+0x04]
        goto loc_0075D3DA;  // 0075D3D6 jmp 0x0075D3DA
    }
    c.ecx = 0u;  // 0075D3D8 xor ecx, ecx
loc_0075D3DA:
    Push(c, c.ecx);  // 0075D3DA push ecx
    c.ecx = R32(c.ecx);  // 0075D3DB mov ecx, [ecx]
    c.eax = c.esp;  // 0075D3DD mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D3DF mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0075D3E3 mov [eax], ecx
    CallAt(c, 0x00743A90, 0x0075D3EA);  // 0075D3E5 call 0x00743A90
    c.eax = R32(0x922030u);  // 0075D3EA mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075D3EF add esp, 0x04
    if (c.eax != 0) {  // 0075D3F4 jz 0x0075D3FB
        c.ecx = c.eax + 0x4u;  // 0075D3F6 lea ecx, [eax+0x04]
        goto loc_0075D3FD;  // 0075D3F9 jmp 0x0075D3FD
    }
    c.ecx = 0u;  // 0075D3FB xor ecx, ecx
loc_0075D3FD:
    c.edx = R32(c.ecx);  // 0075D3FD mov edx, [ecx]
    Push(c, c.ecx);  // 0075D3FF push ecx
    c.eax = c.esp;  // 0075D400 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D402 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0075D406 mov [eax], edx
    CallAt(c, 0x00743AF0, 0x0075D40D);  // 0075D408 call 0x00743AF0
    c.eax = R32(0x922030u);  // 0075D40D mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075D412 add esp, 0x04
    if (c.eax != 0) {  // 0075D417 jz 0x0075D431
        c.ecx = c.eax + 0x4u;  // 0075D419 lea ecx, [eax+0x04]
        Push(c, c.ecx);  // 0075D41C push ecx
        c.ecx = R32(c.ecx);  // 0075D41D mov ecx, [ecx]
        c.eax = c.esp;  // 0075D41F mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0075D421 mov [esp+0x14], esp
        W32(c.eax, c.ecx);  // 0075D425 mov [eax], ecx
        CallAt(c, 0x00756030, 0x0075D42C);  // 0075D427 call 0x00756030
        goto loc_0075D52E;  // 0075D42C jmp 0x0075D52E
    }
    c.ecx = 0u;  // 0075D431 xor ecx, ecx
    Push(c, c.ecx);  // 0075D433 push ecx
    c.ecx = R32(c.ecx);  // 0075D434 mov ecx, [ecx]
    c.eax = c.esp;  // 0075D436 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D438 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0075D43C mov [eax], ecx
    CallAt(c, 0x00756030, 0x0075D443);  // 0075D43E call 0x00756030
    goto loc_0075D52E;  // 0075D443 jmp 0x0075D52E
loc_0075D448:
    c.eax = c.esp + 0xCu;  // 0075D448 lea eax, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 0075D44C push 0x7F4CCC
    Push(c, c.eax);  // 0075D451 push eax
    CallAt(c, 0x0011A6B0, 0x0075D457);  // 0075D452 call 0x0011A6B0
    Push(c, 0x820514u);  // 0075D457 push 0x820514
    Push(c, c.eax);  // 0075D45C push eax
    W8(c.esp + 0x2Cu, uint8_t(0x6u));  // 0075D45D mov byte ptr [esp+0x2C], 0x06
    CallAt(c, 0x0011D7C0, 0x0075D467);  // 0075D462 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0075D467 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0075D46A lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0075D46E mov bl, al
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 0075D470 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x0075D47A);  // 0075D475 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0075D54D;  // 0075D47C jz 0x0075D54D
    c.eax = R32(0x922030u);  // 0075D482 mov eax, [0x00922030]
    if (c.eax != 0) {  // 0075D489 jz 0x0075D490
        c.ecx = c.eax + 0x4u;  // 0075D48B lea ecx, [eax+0x04]
        goto loc_0075D492;  // 0075D48E jmp 0x0075D492
    }
    c.ecx = 0u;  // 0075D490 xor ecx, ecx
loc_0075D492:
    Push(c, c.ecx);  // 0075D492 push ecx
    c.ecx = R32(c.ecx);  // 0075D493 mov ecx, [ecx]
    c.eax = c.esp;  // 0075D495 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D497 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0075D49B mov [eax], ecx
    CallAt(c, 0x007439A0, 0x0075D4A2);  // 0075D49D call 0x007439A0
    c.eax = R32(0x922030u);  // 0075D4A2 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075D4A7 add esp, 0x04
    if (c.eax != 0) {  // 0075D4AC jz 0x0075D4B3
        c.ecx = c.eax + 0x4u;  // 0075D4AE lea ecx, [eax+0x04]
        goto loc_0075D4B5;  // 0075D4B1 jmp 0x0075D4B5
    }
    c.ecx = 0u;  // 0075D4B3 xor ecx, ecx
loc_0075D4B5:
    c.edx = R32(c.ecx);  // 0075D4B5 mov edx, [ecx]
    Push(c, c.ecx);  // 0075D4B7 push ecx
    c.eax = c.esp;  // 0075D4B8 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D4BA mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0075D4BE mov [eax], edx
    CallAt(c, 0x00743A30, 0x0075D4C5);  // 0075D4C0 call 0x00743A30
    c.eax = R32(0x922030u);  // 0075D4C5 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075D4CA add esp, 0x04
    if (c.eax != 0) {  // 0075D4CF jz 0x0075D4D6
        c.ecx = c.eax + 0x4u;  // 0075D4D1 lea ecx, [eax+0x04]
        goto loc_0075D4D8;  // 0075D4D4 jmp 0x0075D4D8
    }
    c.ecx = 0u;  // 0075D4D6 xor ecx, ecx
loc_0075D4D8:
    Push(c, c.ecx);  // 0075D4D8 push ecx
    c.ecx = R32(c.ecx);  // 0075D4D9 mov ecx, [ecx]
    c.eax = c.esp;  // 0075D4DB mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D4DD mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0075D4E1 mov [eax], ecx
    CallAt(c, 0x00743A90, 0x0075D4E8);  // 0075D4E3 call 0x00743A90
    c.eax = R32(0x922030u);  // 0075D4E8 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075D4ED add esp, 0x04
    if (c.eax != 0) {  // 0075D4F2 jz 0x0075D4F9
        c.ecx = c.eax + 0x4u;  // 0075D4F4 lea ecx, [eax+0x04]
        goto loc_0075D4FB;  // 0075D4F7 jmp 0x0075D4FB
    }
    c.ecx = 0u;  // 0075D4F9 xor ecx, ecx
loc_0075D4FB:
    c.edx = R32(c.ecx);  // 0075D4FB mov edx, [ecx]
    Push(c, c.ecx);  // 0075D4FD push ecx
    c.eax = c.esp;  // 0075D4FE mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D500 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0075D504 mov [eax], edx
    CallAt(c, 0x00743AF0, 0x0075D50B);  // 0075D506 call 0x00743AF0
    c.eax = R32(0x922030u);  // 0075D50B mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075D510 add esp, 0x04
    if (c.eax != 0) {  // 0075D515 jz 0x0075D51C
        c.ecx = c.eax + 0x4u;  // 0075D517 lea ecx, [eax+0x04]
        goto loc_0075D51E;  // 0075D51A jmp 0x0075D51E
    }
    c.ecx = 0u;  // 0075D51C xor ecx, ecx
loc_0075D51E:
    Push(c, c.ecx);  // 0075D51E push ecx
    c.ecx = R32(c.ecx);  // 0075D51F mov ecx, [ecx]
    c.eax = c.esp;  // 0075D521 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D523 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0075D527 mov [eax], ecx
    CallAt(c, 0x007555D0, 0x0075D52E);  // 0075D529 call 0x007555D0
loc_0075D52E:
    c.edx = R32(0x922030u);  // 0075D52E mov edx, [0x00922030]
    c.esi = R32(c.esp + 0x28u);  // 0075D534 mov esi, [esp+0x28]
    W32(c.edx + 0x938u, 0xBu);  // 0075D538 mov dword ptr [edx+0x938], 0x0B
    c.esp = c.esp + 0x4u;  // 0075D542 add esp, 0x04
    W8(c.esi, uint8_t(0x1u));  // 0075D545 mov byte ptr [esi], 0x01
    goto loc_0075D7A0;  // 0075D548 jmp 0x0075D7A0
loc_0075D54D:
    c.eax = c.esp + 0xCu;  // 0075D54D lea eax, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 0075D551 push 0x7F4CCC
    Push(c, c.eax);  // 0075D556 push eax
    CallAt(c, 0x0011A6B0, 0x0075D55C);  // 0075D557 call 0x0011A6B0
    Push(c, 0x820510u);  // 0075D55C push 0x820510
    Push(c, c.eax);  // 0075D561 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x7u));  // 0075D562 mov byte ptr [esp+0x2C], 0x07
    CallAt(c, 0x0011D7C0, 0x0075D56C);  // 0075D567 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0075D56C add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0075D56F lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0075D573 mov bl, al
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 0075D575 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x0075D57F);  // 0075D57A call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0075D674;  // 0075D581 jz 0x0075D674
    c.eax = R32(0x922030u);  // 0075D587 mov eax, [0x00922030]
    if (c.eax != 0) {  // 0075D58E jz 0x0075D595
        c.ecx = c.eax + 0x4u;  // 0075D590 lea ecx, [eax+0x04]
        goto loc_0075D597;  // 0075D593 jmp 0x0075D597
    }
    c.ecx = 0u;  // 0075D595 xor ecx, ecx
loc_0075D597:
    Push(c, c.ecx);  // 0075D597 push ecx
    c.ecx = R32(c.ecx);  // 0075D598 mov ecx, [ecx]
    c.eax = c.esp;  // 0075D59A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D59C mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0075D5A0 mov [eax], ecx
    CallAt(c, 0x007439A0, 0x0075D5A7);  // 0075D5A2 call 0x007439A0
    c.eax = R32(0x922030u);  // 0075D5A7 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075D5AC add esp, 0x04
    if (c.eax != 0) {  // 0075D5B1 jz 0x0075D5B8
        c.ecx = c.eax + 0x4u;  // 0075D5B3 lea ecx, [eax+0x04]
        goto loc_0075D5BA;  // 0075D5B6 jmp 0x0075D5BA
    }
    c.ecx = 0u;  // 0075D5B8 xor ecx, ecx
loc_0075D5BA:
    c.edx = R32(c.ecx);  // 0075D5BA mov edx, [ecx]
    Push(c, c.ecx);  // 0075D5BC push ecx
    c.eax = c.esp;  // 0075D5BD mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D5BF mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0075D5C3 mov [eax], edx
    CallAt(c, 0x00743A30, 0x0075D5CA);  // 0075D5C5 call 0x00743A30
    c.eax = R32(0x922030u);  // 0075D5CA mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075D5CF add esp, 0x04
    if (c.eax != 0) {  // 0075D5D4 jz 0x0075D5DB
        c.ecx = c.eax + 0x4u;  // 0075D5D6 lea ecx, [eax+0x04]
        goto loc_0075D5DD;  // 0075D5D9 jmp 0x0075D5DD
    }
    c.ecx = 0u;  // 0075D5DB xor ecx, ecx
loc_0075D5DD:
    Push(c, c.ecx);  // 0075D5DD push ecx
    c.ecx = R32(c.ecx);  // 0075D5DE mov ecx, [ecx]
    c.eax = c.esp;  // 0075D5E0 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D5E2 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0075D5E6 mov [eax], ecx
    CallAt(c, 0x00743A90, 0x0075D5ED);  // 0075D5E8 call 0x00743A90
    c.eax = R32(0x922030u);  // 0075D5ED mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075D5F2 add esp, 0x04
    if (c.eax != 0) {  // 0075D5F7 jz 0x0075D5FE
        c.ecx = c.eax + 0x4u;  // 0075D5F9 lea ecx, [eax+0x04]
        goto loc_0075D600;  // 0075D5FC jmp 0x0075D600
    }
    c.ecx = 0u;  // 0075D5FE xor ecx, ecx
loc_0075D600:
    c.edx = R32(c.ecx);  // 0075D600 mov edx, [ecx]
    Push(c, c.ecx);  // 0075D602 push ecx
    c.eax = c.esp;  // 0075D603 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D605 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0075D609 mov [eax], edx
    CallAt(c, 0x00743AF0, 0x0075D610);  // 0075D60B call 0x00743AF0
    c.eax = R32(0x922030u);  // 0075D610 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075D615 add esp, 0x04
    if (c.eax != 0) {  // 0075D61A jz 0x0075D621
        c.ecx = c.eax + 0x4u;  // 0075D61C lea ecx, [eax+0x04]
        goto loc_0075D623;  // 0075D61F jmp 0x0075D623
    }
    c.ecx = 0u;  // 0075D621 xor ecx, ecx
loc_0075D623:
    Push(c, c.ecx);  // 0075D623 push ecx
    c.ecx = R32(c.ecx);  // 0075D624 mov ecx, [ecx]
    c.eax = c.esp;  // 0075D626 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D628 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0075D62C mov [eax], ecx
    CallAt(c, 0x00743B70, 0x0075D633);  // 0075D62E call 0x00743B70
    c.eax = R32(0x922030u);  // 0075D633 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075D638 add esp, 0x04
    if (c.eax != 0) {  // 0075D63D jz 0x0075D644
        c.ecx = c.eax + 0x4u;  // 0075D63F lea ecx, [eax+0x04]
        goto loc_0075D646;  // 0075D642 jmp 0x0075D646
    }
    c.ecx = 0u;  // 0075D644 xor ecx, ecx
loc_0075D646:
    c.edx = R32(c.ecx);  // 0075D646 mov edx, [ecx]
    Push(c, c.ecx);  // 0075D648 push ecx
    c.eax = c.esp;  // 0075D649 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D64B mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0075D64F mov [eax], edx
    CallAt(c, 0x00753A50, 0x0075D656);  // 0075D651 call 0x00753A50
    c.eax = R32(0x922030u);  // 0075D656 mov eax, [0x00922030]
    c.esi = R32(c.esp + 0x28u);  // 0075D65B mov esi, [esp+0x28]
    W32(c.eax + 0x938u, 0xCu);  // 0075D65F mov dword ptr [eax+0x938], 0x0C
    c.esp = c.esp + 0x4u;  // 0075D669 add esp, 0x04
    W8(c.esi, uint8_t(0x1u));  // 0075D66C mov byte ptr [esi], 0x01
    goto loc_0075D7A0;  // 0075D66F jmp 0x0075D7A0
loc_0075D674:
    c.ecx = c.esp + 0xCu;  // 0075D674 lea ecx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 0075D678 push 0x7F4CCC
    Push(c, c.ecx);  // 0075D67D push ecx
    CallAt(c, 0x0011A6B0, 0x0075D683);  // 0075D67E call 0x0011A6B0
    Push(c, 0x82050Cu);  // 0075D683 push 0x82050C
    Push(c, c.eax);  // 0075D688 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x8u));  // 0075D689 mov byte ptr [esp+0x2C], 0x08
    CallAt(c, 0x0011D7C0, 0x0075D693);  // 0075D68E call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0075D693 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0075D696 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0075D69A mov bl, al
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 0075D69C mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x0075D6A6);  // 0075D6A1 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0075D799;  // 0075D6A8 jz 0x0075D799
    c.eax = R32(0x922030u);  // 0075D6AE mov eax, [0x00922030]
    if (c.eax != 0) {  // 0075D6B5 jz 0x0075D6BC
        c.ecx = c.eax + 0x4u;  // 0075D6B7 lea ecx, [eax+0x04]
        goto loc_0075D6BE;  // 0075D6BA jmp 0x0075D6BE
    }
    c.ecx = 0u;  // 0075D6BC xor ecx, ecx
loc_0075D6BE:
    c.edx = R32(c.ecx);  // 0075D6BE mov edx, [ecx]
    Push(c, c.ecx);  // 0075D6C0 push ecx
    c.eax = c.esp;  // 0075D6C1 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D6C3 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0075D6C7 mov [eax], edx
    CallAt(c, 0x007439A0, 0x0075D6CE);  // 0075D6C9 call 0x007439A0
    c.eax = R32(0x922030u);  // 0075D6CE mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075D6D3 add esp, 0x04
    if (c.eax != 0) {  // 0075D6D8 jz 0x0075D6DF
        c.ecx = c.eax + 0x4u;  // 0075D6DA lea ecx, [eax+0x04]
        goto loc_0075D6E1;  // 0075D6DD jmp 0x0075D6E1
    }
    c.ecx = 0u;  // 0075D6DF xor ecx, ecx
loc_0075D6E1:
    Push(c, c.ecx);  // 0075D6E1 push ecx
    c.ecx = R32(c.ecx);  // 0075D6E2 mov ecx, [ecx]
    c.eax = c.esp;  // 0075D6E4 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D6E6 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0075D6EA mov [eax], ecx
    CallAt(c, 0x00743A30, 0x0075D6F1);  // 0075D6EC call 0x00743A30
    c.eax = R32(0x922030u);  // 0075D6F1 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075D6F6 add esp, 0x04
    if (c.eax != 0) {  // 0075D6FB jz 0x0075D702
        c.ecx = c.eax + 0x4u;  // 0075D6FD lea ecx, [eax+0x04]
        goto loc_0075D704;  // 0075D700 jmp 0x0075D704
    }
    c.ecx = 0u;  // 0075D702 xor ecx, ecx
loc_0075D704:
    c.edx = R32(c.ecx);  // 0075D704 mov edx, [ecx]
    Push(c, c.ecx);  // 0075D706 push ecx
    c.eax = c.esp;  // 0075D707 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D709 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0075D70D mov [eax], edx
    CallAt(c, 0x00743A90, 0x0075D714);  // 0075D70F call 0x00743A90
    c.eax = R32(0x922030u);  // 0075D714 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075D719 add esp, 0x04
    if (c.eax != 0) {  // 0075D71E jz 0x0075D725
        c.ecx = c.eax + 0x4u;  // 0075D720 lea ecx, [eax+0x04]
        goto loc_0075D727;  // 0075D723 jmp 0x0075D727
    }
    c.ecx = 0u;  // 0075D725 xor ecx, ecx
loc_0075D727:
    Push(c, c.ecx);  // 0075D727 push ecx
    c.ecx = R32(c.ecx);  // 0075D728 mov ecx, [ecx]
    c.eax = c.esp;  // 0075D72A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D72C mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0075D730 mov [eax], ecx
    CallAt(c, 0x00743AF0, 0x0075D737);  // 0075D732 call 0x00743AF0
    c.eax = R32(0x922030u);  // 0075D737 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075D73C add esp, 0x04
    if (c.eax != 0) {  // 0075D741 jz 0x0075D748
        c.ecx = c.eax + 0x4u;  // 0075D743 lea ecx, [eax+0x04]
        goto loc_0075D74A;  // 0075D746 jmp 0x0075D74A
    }
    c.ecx = 0u;  // 0075D748 xor ecx, ecx
loc_0075D74A:
    c.edx = R32(c.ecx);  // 0075D74A mov edx, [ecx]
    Push(c, c.ecx);  // 0075D74C push ecx
    c.eax = c.esp;  // 0075D74D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D74F mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0075D753 mov [eax], edx
    CallAt(c, 0x00743B70, 0x0075D75A);  // 0075D755 call 0x00743B70
    c.eax = R32(0x922030u);  // 0075D75A mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075D75F add esp, 0x04
    if (c.eax != 0) {  // 0075D764 jz 0x0075D76B
        c.ecx = c.eax + 0x4u;  // 0075D766 lea ecx, [eax+0x04]
        goto loc_0075D76D;  // 0075D769 jmp 0x0075D76D
    }
    c.ecx = 0u;  // 0075D76B xor ecx, ecx
loc_0075D76D:
    Push(c, c.ecx);  // 0075D76D push ecx
    c.ecx = R32(c.ecx);  // 0075D76E mov ecx, [ecx]
    c.eax = c.esp;  // 0075D770 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075D772 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0075D776 mov [eax], ecx
    CallAt(c, 0x00752A90, 0x0075D77D);  // 0075D778 call 0x00752A90
    c.edx = R32(0x922030u);  // 0075D77D mov edx, [0x00922030]
    c.esi = R32(c.esp + 0x28u);  // 0075D783 mov esi, [esp+0x28]
    W32(c.edx + 0x938u, 0xDu);  // 0075D787 mov dword ptr [edx+0x938], 0x0D
    c.esp = c.esp + 0x4u;  // 0075D791 add esp, 0x04
    W8(c.esi, uint8_t(0x1u));  // 0075D794 mov byte ptr [esi], 0x01
    goto loc_0075D7A0;  // 0075D797 jmp 0x0075D7A0
loc_0075D799:
    c.esi = R32(c.esp + 0x24u);  // 0075D799 mov esi, [esp+0x24]
    W8(c.esi, uint8_t(0x0u));  // 0075D79D mov byte ptr [esi], 0x00
loc_0075D7A0:
    c.ecx = c.esp + 0x8u;  // 0075D7A0 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0075D7A4 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0075D7B1);  // 0075D7AC call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0075D7B1 mov ecx, [esp+0x14]
    c.eax = c.esi;  // 0075D7B5 mov eax, esi
    c.esi = Pop(c);  // 0075D7B7 pop esi
    W32(c.fs_base, c.ecx);  // 0075D7B8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0075D7BF pop ebx
    c.esp = c.esp + 0x18u;  // 0075D7C0 add esp, 0x18
    return Ret(c);  // 0075D7C3 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0075B340) { decomp::BroLvl_eiledorf_Wait_75B340(ctx); }
DECOMP_FUNC(0075BD10) { decomp::BroLvl_eiledorf_Event6Cemetery_WaitTillLoop_75BD10(ctx); }
DECOMP_FUNC(0075CFE0) { decomp::BroLvl_eiledorf_RunOn_75CFE0(ctx); }
