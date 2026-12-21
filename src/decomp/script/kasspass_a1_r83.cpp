// script / KASSPASS mission section, agent 1 round 83: kasspass level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_kasserine_pass_Wait_50B0E0 (0050B0E0): a piece of FUN_0050a2e0 (+0xE00); the texts event8_skipto_playerstart, the_springfield, script_origin, done_spawning_kelly, done_spawning_obryant, targetname, e8_hawkins_exit_node, pvt_kelly_exit_goal, pvt_obryant_exit_goal, checkpoint_6; calls BroLvl_kasspass_LoadVehicleSets, ScriptString_FromText, ScriptString_Release, BroLvl_kasserine_pass_Wait_4EBAF0, BroLvl_kasserine_pass_WaitOnObject_4FB4F0, Scr_Wait, ScrWait_NotifyName, BroScr_TriggerOn; the script interface's 0x922928, 0x92216C, 0x9221C4, 0x9226F8, 0x922564, 0x9222F0, 0x9221CC, 0x922AC0, 0x922AB8, 0x92268C; an SEH frame
void BroLvl_kasserine_pass_Wait_50B0E0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0050B0E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0050B0E6 push 0xFFFFFFFF
    Push(c, 0x347B09u);  // 0050B0E8 push 0x347B09
    Push(c, c.eax);  // 0050B0ED push eax
    W32(c.fs_base, c.esp);  // 0050B0EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 0050B0F5 sub esp, 0x34
    Push(c, c.ebx);  // 0050B0F8 push ebx
    Push(c, c.ebp);  // 0050B0F9 push ebp
    Push(c, c.esi);  // 0050B0FA push esi
    Push(c, c.edi);  // 0050B0FB push edi
    Push(c, 0xCu);  // 0050B0FC push 0x0C
    CallAt(c, R32(0x922928u), 0x0050B104);  // 0050B0FE call [0x00922928]
    c.ebp = R32(c.esp + 0x58u);  // 0050B104 mov ebp, [esp+0x58]
    c.esp = c.esp + 0x4u;  // 0050B108 add esp, 0x04
    if (c.eax != 0) {  // 0050B10D jz 0x0050B121
        W32(c.eax, 0x7F5BA0u);  // 0050B10F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EB8E0u);  // 0050B115 mov dword ptr [eax+0x04], 0x4EB8E0
        W32(c.eax + 0x8u, c.ebp);  // 0050B11C mov [eax+0x08], ebp
        goto loc_0050B123;  // 0050B11F jmp 0x0050B123
    }
    c.eax = 0u;  // 0050B121 xor eax, eax
loc_0050B123:
    Push(c, 0x0u);  // 0050B123 push 0x00
    Push(c, c.eax);  // 0050B125 push eax
    Push(c, c.ebp);  // 0050B126 push ebp
    Push(c, 0x0u);  // 0050B127 push 0x00
    Push(c, 0x0u);  // 0050B129 push 0x00
    Push(c, 0x0u);  // 0050B12B push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050B133);  // 0050B12D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0050B133 add esp, 0x18
    CallAt(c, 0x004FB580, 0x0050B13B);  // 0050B136 call 0x004FB580
    Push(c, 0x801558u);  // 0050B13B push 0x801558
    c.ecx = c.esp + 0x58u;  // 0050B140 lea ecx, [esp+0x58]
    CallAt(c, 0x0011EB50, 0x0050B149);  // 0050B144 call 0x0011EB50
    Push(c, 0x0u);  // 0050B149 push 0x00
    Push(c, 0x0u);  // 0050B14B push 0x00
    Push(c, 0x0u);  // 0050B14D push 0x00
    c.eax = c.esp + 0x60u;  // 0050B14F lea eax, [esp+0x60]
    Push(c, 0xD786B4Cu);  // 0050B153 push 0xD786B4C
    Push(c, c.eax);  // 0050B158 push eax
    W32(c.esp + 0x60u, 0x0u);  // 0050B159 mov dword ptr [esp+0x60], 0x00
    CallAt(c, R32(0x9221C4u), 0x0050B167);  // 0050B161 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0050B167 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0050B16A add esp, 0x14
    c.ecx = c.esp + 0x54u;  // 0050B16D lea ecx, [esp+0x54]
    c.esi = c.eax;  // 0050B171 mov esi, eax
    W32(c.esp + 0x4Cu, c.edi);  // 0050B173 mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x0050B17C);  // 0050B177 call 0x0011D640
    Push(c, c.ecx);  // 0050B17C push ecx
    c.eax = c.esp;  // 0050B17D mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 0050B17F mov [esp+0x58], esp
    W32(c.eax, c.esi);  // 0050B183 mov [eax], esi
    CallAt(c, 0x004EBAF0, 0x0050B18A);  // 0050B185 call 0x004EBAF0
    c.xmm[0] = X86Xmm{};  // 0050B18A xorps xmm0, xmm0
    c.ecx = R32(0x921DBCu);  // 0050B18D mov ecx, [0x00921DBC]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0050B193 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0050B199 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0050B19F movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x801554u));  // 0050B1A5 movss xmm0, dword ptr [0x00801554]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0050B1AD movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x801550u));  // 0050B1B3 movss xmm0, dword ptr [0x00801550]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0050B1BB movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x7D1534u));  // 0050B1C1 movss xmm0, dword ptr [0x007D1534]
    Push(c, 0x1u);  // 0050B1C9 push 0x01
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0050B1CB movss [esp+0x30], xmm0
    c.eax = R32(c.ecx + 0x974u);  // 0050B1D1 mov eax, [ecx+0x974]
    c.edx = c.esp + 0x1Cu;  // 0050B1D7 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0050B1DB push edx
    c.ecx = c.esp + 0x2Cu;  // 0050B1DC lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0050B1E0 push ecx
    Push(c, c.eax);  // 0050B1E1 push eax
    CallAt(c, R32(0x9226F8u), 0x0050B1E8);  // 0050B1E2 call [0x009226F8]
    c.esp = c.esp + 0x14u;  // 0050B1E8 add esp, 0x14
    Push(c, 0x8014C8u);  // 0050B1EB push 0x8014C8
    c.ecx = c.esp + 0x58u;  // 0050B1F0 lea ecx, [esp+0x58]
    CallAt(c, 0x0011EB50, 0x0050B1F9);  // 0050B1F4 call 0x0011EB50
    Push(c, 0x0u);  // 0050B1F9 push 0x00
    Push(c, 0x0u);  // 0050B1FB push 0x00
    Push(c, 0x0u);  // 0050B1FD push 0x00
    c.edx = c.esp + 0x60u;  // 0050B1FF lea edx, [esp+0x60]
    Push(c, 0xD786B4Cu);  // 0050B203 push 0xD786B4C
    Push(c, c.edx);  // 0050B208 push edx
    W32(c.esp + 0x60u, 0x1u);  // 0050B209 mov dword ptr [esp+0x60], 0x01
    CallAt(c, R32(0x9221C4u), 0x0050B217);  // 0050B211 call [0x009221C4]
    Push(c, c.eax);  // 0050B217 push eax
    CallAt(c, R32(0x922564u), 0x0050B21E);  // 0050B218 call [0x00922564]
    c.esp = c.esp + 0x18u;  // 0050B21E add esp, 0x18
    c.ecx = c.esp + 0x54u;  // 0050B221 lea ecx, [esp+0x54]
    W32(c.esp + 0x4Cu, c.edi);  // 0050B225 mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x0050B22E);  // 0050B229 call 0x0011D640
    Push(c, c.ecx);  // 0050B22E push ecx
    c.eax = 0x2u;  // 0050B22F mov eax, 0x02
    c.ecx = c.esp;  // 0050B234 mov ecx, esp
    Push(c, c.eax);  // 0050B236 push eax
    W8(c.ecx, uint8_t(0x0u));  // 0050B237 mov byte ptr [ecx], 0x00
    CallAt(c, 0x004FB4F0, 0x0050B23F);  // 0050B23A call 0x004FB4F0
    Push(c, 0x0u);  // 0050B23F push 0x00
    CallAt(c, 0x0011E4F0, 0x0050B246);  // 0050B241 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0050B246 add esp, 0x0C
    Push(c, 0x83AB88u);  // 0050B249 push 0x83AB88
    c.ecx = c.esp + 0x58u;  // 0050B24E lea ecx, [esp+0x58]
    CallAt(c, 0x0011EB50, 0x0050B257);  // 0050B252 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0050B257 xorps xmm0, xmm0
    Push(c, 0x0u);  // 0050B25A push 0x00
    c.eax = c.esp + 0x24u;  // 0050B25C lea eax, [esp+0x24]
    Push(c, c.eax);  // 0050B260 push eax
    c.ecx = c.esp + 0x5Cu;  // 0050B261 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0050B265 push ecx
    W32(c.esp + 0x58u, 0x2u);  // 0050B266 mov dword ptr [esp+0x58], 0x02
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0050B26E movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0050B274 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0050B27A movss [esp+0x34], xmm0
    CallAt(c, R32(0x9222F0u), 0x0050B286);  // 0050B280 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0050B286 add esp, 0x0C
    c.ecx = c.esp + 0x54u;  // 0050B289 lea ecx, [esp+0x54]
    c.esi = c.eax;  // 0050B28D mov esi, eax
    W32(c.esp + 0x4Cu, c.edi);  // 0050B28F mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x0050B298);  // 0050B293 call 0x0011D640
    Push(c, 0xCu);  // 0050B298 push 0x0C
    CallAt(c, R32(0x922928u), 0x0050B2A0);  // 0050B29A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050B2A0 add esp, 0x04
    if (c.eax != 0) {  // 0050B2A5 jz 0x0050B2B9
        W32(c.eax, 0x7F5BA0u);  // 0050B2A7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x503600u);  // 0050B2AD mov dword ptr [eax+0x04], 0x503600
        W32(c.eax + 0x8u, c.esi);  // 0050B2B4 mov [eax+0x08], esi
        goto loc_0050B2BB;  // 0050B2B7 jmp 0x0050B2BB
    }
    c.eax = 0u;  // 0050B2B9 xor eax, eax
loc_0050B2BB:
    Push(c, 0x0u);  // 0050B2BB push 0x00
    Push(c, c.eax);  // 0050B2BD push eax
    Push(c, c.esi);  // 0050B2BE push esi
    Push(c, 0x0u);  // 0050B2BF push 0x00
    Push(c, 0x0u);  // 0050B2C1 push 0x00
    Push(c, 0x0u);  // 0050B2C3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050B2CB);  // 0050B2C5 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 0050B2CB mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0050B2D0 add esp, 0x18
    if (c.eax != 0) {  // 0050B2D5 jz 0x0050B2DC
        c.eax = c.eax + 0x4u;  // 0050B2D7 add eax, 0x04
        goto loc_0050B2DE;  // 0050B2DA jmp 0x0050B2DE
    }
    c.eax = 0u;  // 0050B2DC xor eax, eax
loc_0050B2DE:
    c.esi = R32(c.eax);  // 0050B2DE mov esi, [eax]
    Push(c, 0xCu);  // 0050B2E0 push 0x0C
    CallAt(c, R32(0x922928u), 0x0050B2E8);  // 0050B2E2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050B2E8 add esp, 0x04
    if (c.eax != 0) {  // 0050B2ED jz 0x0050B301
        W32(c.eax, 0x7F5BA0u);  // 0050B2EF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x504270u);  // 0050B2F5 mov dword ptr [eax+0x04], 0x504270
        W32(c.eax + 0x8u, c.esi);  // 0050B2FC mov [eax+0x08], esi
        goto loc_0050B303;  // 0050B2FF jmp 0x0050B303
    }
    c.eax = 0u;  // 0050B301 xor eax, eax
loc_0050B303:
    Push(c, 0x0u);  // 0050B303 push 0x00
    Push(c, c.eax);  // 0050B305 push eax
    Push(c, c.esi);  // 0050B306 push esi
    Push(c, 0x0u);  // 0050B307 push 0x00
    Push(c, 0x0u);  // 0050B309 push 0x00
    Push(c, 0x0u);  // 0050B30B push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050B313);  // 0050B30D call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 0050B313 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0050B318 add esp, 0x18
    if (c.eax != 0) {  // 0050B31D jz 0x0050B324
        c.ecx = c.eax + 0x4u;  // 0050B31F lea ecx, [eax+0x04]
        goto loc_0050B326;  // 0050B322 jmp 0x0050B326
    }
    c.ecx = 0u;  // 0050B324 xor ecx, ecx
loc_0050B326:
    c.edx = R32(c.ecx);  // 0050B326 mov edx, [ecx]
    Push(c, 0x801034u);  // 0050B328 push 0x801034
    Push(c, c.ecx);  // 0050B32D push ecx
    c.eax = c.esp;  // 0050B32E mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 0050B330 mov [esp+0x5C], esp
    W32(c.eax, c.edx);  // 0050B334 mov [eax], edx
    CallAt(c, 0x0011E750, 0x0050B33B);  // 0050B336 call 0x0011E750
    c.eax = R32(0x921DBCu);  // 0050B33B mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 0050B340 add esp, 0x08
    if (c.eax != 0) {  // 0050B345 jz 0x0050B34C
        c.eax = c.eax + 0x4u;  // 0050B347 add eax, 0x04
        goto loc_0050B34E;  // 0050B34A jmp 0x0050B34E
    }
    c.eax = 0u;  // 0050B34C xor eax, eax
loc_0050B34E:
    c.esi = R32(c.eax);  // 0050B34E mov esi, [eax]
    Push(c, 0xCu);  // 0050B350 push 0x0C
    CallAt(c, R32(0x922928u), 0x0050B358);  // 0050B352 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050B358 add esp, 0x04
    if (c.eax != 0) {  // 0050B35D jz 0x0050B371
        W32(c.eax, 0x7F5BA0u);  // 0050B35F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5043A0u);  // 0050B365 mov dword ptr [eax+0x04], 0x5043A0
        W32(c.eax + 0x8u, c.esi);  // 0050B36C mov [eax+0x08], esi
        goto loc_0050B373;  // 0050B36F jmp 0x0050B373
    }
    c.eax = 0u;  // 0050B371 xor eax, eax
loc_0050B373:
    Push(c, 0x0u);  // 0050B373 push 0x00
    Push(c, c.eax);  // 0050B375 push eax
    Push(c, c.esi);  // 0050B376 push esi
    Push(c, 0x0u);  // 0050B377 push 0x00
    Push(c, 0x0u);  // 0050B379 push 0x00
    Push(c, 0x0u);  // 0050B37B push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050B383);  // 0050B37D call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 0050B383 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0050B388 add esp, 0x18
    if (c.eax != 0) {  // 0050B38D jz 0x0050B394
        c.ecx = c.eax + 0x4u;  // 0050B38F lea ecx, [eax+0x04]
        goto loc_0050B396;  // 0050B392 jmp 0x0050B396
    }
    c.ecx = 0u;  // 0050B394 xor ecx, ecx
loc_0050B396:
    Push(c, 0x801048u);  // 0050B396 push 0x801048
    Push(c, c.ecx);  // 0050B39B push ecx
    c.ecx = R32(c.ecx);  // 0050B39C mov ecx, [ecx]
    c.eax = c.esp;  // 0050B39E mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 0050B3A0 mov [esp+0x5C], esp
    W32(c.eax, c.ecx);  // 0050B3A4 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0050B3AB);  // 0050B3A6 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0050B3AB add esp, 0x08
    Push(c, 0x82DDA8u);  // 0050B3AE push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0050B3B3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0050B3BC);  // 0050B3B7 call 0x0011EB50
    c.ebx = 0x3u;  // 0050B3BC mov ebx, 0x03
    Push(c, 0x801538u);  // 0050B3C1 push 0x801538
    c.ecx = c.esp + 0x58u;  // 0050B3C6 lea ecx, [esp+0x58]
    W32(c.esp + 0x50u, c.ebx);  // 0050B3CA mov [esp+0x50], ebx
    CallAt(c, 0x0011EB50, 0x0050B3D3);  // 0050B3CE call 0x0011EB50
    Push(c, 0x0u);  // 0050B3D3 push 0x00
    Push(c, 0x0u);  // 0050B3D5 push 0x00
    c.edx = c.esp + 0x18u;  // 0050B3D7 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0050B3DB push edx
    c.eax = c.esp + 0x60u;  // 0050B3DC lea eax, [esp+0x60]
    Push(c, c.eax);  // 0050B3E0 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 0050B3E1 mov byte ptr [esp+0x5C], 0x04
    CallAt(c, R32(0x9221CCu), 0x0050B3EC);  // 0050B3E6 call [0x009221CC]
    c.esi = c.eax;  // 0050B3EC mov esi, eax
    c.esp = c.esp + 0x10u;  // 0050B3EE add esp, 0x10
    if (c.esi == c.edi) {  // 0050B3F3 jnz 0x0050B3F7
        c.esi = 0u;  // 0050B3F5 xor esi, esi
    }
    c.ecx = c.esp + 0x54u;  // 0050B3F7 lea ecx, [esp+0x54]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0050B3FB mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x0050B404);  // 0050B3FF call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0050B404 lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, c.edi);  // 0050B408 mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x0050B411);  // 0050B40C call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 0050B411 lea ecx, [esp+0x2C]
    Push(c, c.esi);  // 0050B415 push esi
    Push(c, c.ecx);  // 0050B416 push ecx
    CallAt(c, R32(0x922AC0u), 0x0050B41D);  // 0050B417 call [0x00922AC0]
    c.edx = R32(c.eax);  // 0050B41D mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 0050B41F mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 0050B423 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 0050B426 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0050B42A mov edx, [eax+0x08]
    c.eax = c.esp + 0x40u;  // 0050B42D lea eax, [esp+0x40]
    Push(c, c.esi);  // 0050B431 push esi
    Push(c, c.eax);  // 0050B432 push eax
    W32(c.esp + 0x38u, c.edx);  // 0050B433 mov [esp+0x38], edx
    CallAt(c, R32(0x922AB8u), 0x0050B43D);  // 0050B437 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0050B43D mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 0050B43F mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 0050B443 mov edx, [eax+0x04]
    c.ecx = R32(0x921DBCu);  // 0050B446 mov ecx, [0x00921DBC]
    W32(c.esp + 0x28u, c.edx);  // 0050B44C mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0050B450 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0050B453 push 0x01
    W32(c.esp + 0x30u, c.eax);  // 0050B455 mov [esp+0x30], eax
    c.eax = R32(c.ecx + 0x880u);  // 0050B459 mov eax, [ecx+0x880]
    c.edx = c.esp + 0x34u;  // 0050B45F lea edx, [esp+0x34]
    Push(c, c.edx);  // 0050B463 push edx
    c.ecx = c.esp + 0x2Cu;  // 0050B464 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0050B468 push ecx
    Push(c, c.eax);  // 0050B469 push eax
    CallAt(c, R32(0x9226F8u), 0x0050B470);  // 0050B46A call [0x009226F8]
    c.esp = c.esp + 0x20u;  // 0050B470 add esp, 0x20
    Push(c, 0x82DDA8u);  // 0050B473 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0050B478 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0050B481);  // 0050B47C call 0x0011EB50
    c.ebx = 0x5u;  // 0050B481 mov ebx, 0x05
    Push(c, 0x801524u);  // 0050B486 push 0x801524
    c.ecx = c.esp + 0x58u;  // 0050B48B lea ecx, [esp+0x58]
    W32(c.esp + 0x50u, c.ebx);  // 0050B48F mov [esp+0x50], ebx
    CallAt(c, 0x0011EB50, 0x0050B498);  // 0050B493 call 0x0011EB50
    Push(c, 0x0u);  // 0050B498 push 0x00
    Push(c, 0x0u);  // 0050B49A push 0x00
    c.edx = c.esp + 0x18u;  // 0050B49C lea edx, [esp+0x18]
    Push(c, c.edx);  // 0050B4A0 push edx
    c.eax = c.esp + 0x60u;  // 0050B4A1 lea eax, [esp+0x60]
    Push(c, c.eax);  // 0050B4A5 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x6u));  // 0050B4A6 mov byte ptr [esp+0x5C], 0x06
    CallAt(c, R32(0x9221CCu), 0x0050B4B1);  // 0050B4AB call [0x009221CC]
    c.esi = c.eax;  // 0050B4B1 mov esi, eax
    c.esp = c.esp + 0x10u;  // 0050B4B3 add esp, 0x10
    if (c.esi == c.edi) {  // 0050B4B8 jnz 0x0050B4BC
        c.esi = 0u;  // 0050B4BA xor esi, esi
    }
    c.ecx = c.esp + 0x54u;  // 0050B4BC lea ecx, [esp+0x54]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0050B4C0 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x0050B4C9);  // 0050B4C4 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0050B4C9 lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, c.edi);  // 0050B4CD mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x0050B4D6);  // 0050B4D1 call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 0050B4D6 lea ecx, [esp+0x38]
    Push(c, c.esi);  // 0050B4DA push esi
    Push(c, c.ecx);  // 0050B4DB push ecx
    CallAt(c, R32(0x922AC0u), 0x0050B4E2);  // 0050B4DC call [0x00922AC0]
    c.edx = R32(c.eax);  // 0050B4E2 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 0050B4E4 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 0050B4E8 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 0050B4EB mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0050B4EF mov edx, [eax+0x08]
    c.eax = c.esp + 0x34u;  // 0050B4F2 lea eax, [esp+0x34]
    Push(c, c.esi);  // 0050B4F6 push esi
    Push(c, c.eax);  // 0050B4F7 push eax
    W32(c.esp + 0x38u, c.edx);  // 0050B4F8 mov [esp+0x38], edx
    CallAt(c, R32(0x922AB8u), 0x0050B502);  // 0050B4FC call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0050B502 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 0050B504 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 0050B508 mov edx, [eax+0x04]
    c.ecx = R32(0x921DBCu);  // 0050B50B mov ecx, [0x00921DBC]
    W32(c.esp + 0x28u, c.edx);  // 0050B511 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0050B515 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0050B518 push 0x01
    W32(c.esp + 0x30u, c.eax);  // 0050B51A mov [esp+0x30], eax
    c.eax = R32(c.ecx + 0x840u);  // 0050B51E mov eax, [ecx+0x840]
    c.edx = c.esp + 0x34u;  // 0050B524 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0050B528 push edx
    c.ecx = c.esp + 0x2Cu;  // 0050B529 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0050B52D push ecx
    Push(c, c.eax);  // 0050B52E push eax
    CallAt(c, R32(0x9226F8u), 0x0050B535);  // 0050B52F call [0x009226F8]
    c.esp = c.esp + 0x20u;  // 0050B535 add esp, 0x20
    Push(c, 0x82DDA8u);  // 0050B538 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0050B53D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0050B546);  // 0050B541 call 0x0011EB50
    c.ebx = 0x7u;  // 0050B546 mov ebx, 0x07
    Push(c, 0x80150Cu);  // 0050B54B push 0x80150C
    c.ecx = c.esp + 0x58u;  // 0050B550 lea ecx, [esp+0x58]
    W32(c.esp + 0x50u, c.ebx);  // 0050B554 mov [esp+0x50], ebx
    CallAt(c, 0x0011EB50, 0x0050B55D);  // 0050B558 call 0x0011EB50
    Push(c, 0x0u);  // 0050B55D push 0x00
    Push(c, 0x0u);  // 0050B55F push 0x00
    c.edx = c.esp + 0x18u;  // 0050B561 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0050B565 push edx
    c.eax = c.esp + 0x60u;  // 0050B566 lea eax, [esp+0x60]
    Push(c, c.eax);  // 0050B56A push eax
    W8(c.esp + 0x5Cu, uint8_t(0x8u));  // 0050B56B mov byte ptr [esp+0x5C], 0x08
    CallAt(c, R32(0x9221CCu), 0x0050B576);  // 0050B570 call [0x009221CC]
    c.esi = c.eax;  // 0050B576 mov esi, eax
    c.esp = c.esp + 0x10u;  // 0050B578 add esp, 0x10
    if (c.esi == c.edi) {  // 0050B57D jnz 0x0050B581
        c.esi = 0u;  // 0050B57F xor esi, esi
    }
    c.ecx = c.esp + 0x54u;  // 0050B581 lea ecx, [esp+0x54]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0050B585 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x0050B58E);  // 0050B589 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0050B58E lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, c.edi);  // 0050B592 mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x0050B59B);  // 0050B596 call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 0050B59B lea ecx, [esp+0x38]
    Push(c, c.esi);  // 0050B59F push esi
    Push(c, c.ecx);  // 0050B5A0 push ecx
    CallAt(c, R32(0x922AC0u), 0x0050B5A7);  // 0050B5A1 call [0x00922AC0]
    c.edx = R32(c.eax);  // 0050B5A7 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 0050B5A9 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 0050B5AD mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 0050B5B0 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0050B5B4 mov edx, [eax+0x08]
    c.eax = c.esp + 0x34u;  // 0050B5B7 lea eax, [esp+0x34]
    Push(c, c.esi);  // 0050B5BB push esi
    Push(c, c.eax);  // 0050B5BC push eax
    W32(c.esp + 0x38u, c.edx);  // 0050B5BD mov [esp+0x38], edx
    CallAt(c, R32(0x922AB8u), 0x0050B5C7);  // 0050B5C1 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0050B5C7 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 0050B5C9 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 0050B5CD mov edx, [eax+0x04]
    c.ecx = R32(0x921DBCu);  // 0050B5D0 mov ecx, [0x00921DBC]
    W32(c.esp + 0x28u, c.edx);  // 0050B5D6 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0050B5DA mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0050B5DD push 0x01
    W32(c.esp + 0x30u, c.eax);  // 0050B5DF mov [esp+0x30], eax
    c.eax = R32(c.ecx + 0x9E8u);  // 0050B5E3 mov eax, [ecx+0x9E8]
    c.edx = c.esp + 0x34u;  // 0050B5E9 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0050B5ED push edx
    c.ecx = c.esp + 0x2Cu;  // 0050B5EE lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0050B5F2 push ecx
    Push(c, c.eax);  // 0050B5F3 push eax
    CallAt(c, R32(0x9226F8u), 0x0050B5FA);  // 0050B5F4 call [0x009226F8]
    c.edx = R32(0x921DBCu);  // 0050B5FA mov edx, [0x00921DBC]
    c.ecx = R32(0x921DD0u);  // 0050B600 mov ecx, [0x00921DD0]
    c.eax = R32(c.edx + 0x840u);  // 0050B606 mov eax, [edx+0x840]
    Push(c, c.ecx);  // 0050B60C push ecx
    Push(c, c.eax);  // 0050B60D push eax
    CallAt(c, R32(0x92268Cu), 0x0050B614);  // 0050B60E call [0x0092268C]
    c.edx = R32(0x921DBCu);  // 0050B614 mov edx, [0x00921DBC]
    c.ecx = R32(0x921DD0u);  // 0050B61A mov ecx, [0x00921DD0]
    c.eax = R32(c.edx + 0x974u);  // 0050B620 mov eax, [edx+0x974]
    Push(c, c.ecx);  // 0050B626 push ecx
    Push(c, c.eax);  // 0050B627 push eax
    CallAt(c, R32(0x92268Cu), 0x0050B62E);  // 0050B628 call [0x0092268C]
    c.edx = R32(0x921DBCu);  // 0050B62E mov edx, [0x00921DBC]
    c.ecx = R32(0x921DD0u);  // 0050B634 mov ecx, [0x00921DD0]
    c.eax = R32(c.edx + 0x9E8u);  // 0050B63A mov eax, [edx+0x9E8]
    Push(c, c.ecx);  // 0050B640 push ecx
    Push(c, c.eax);  // 0050B641 push eax
    CallAt(c, R32(0x92268Cu), 0x0050B648);  // 0050B642 call [0x0092268C]
    c.esp = c.esp + 0x38u;  // 0050B648 add esp, 0x38
    Push(c, 0x8014FCu);  // 0050B64B push 0x8014FC
    c.ecx = c.esp + 0x58u;  // 0050B650 lea ecx, [esp+0x58]
    CallAt(c, 0x0011EB50, 0x0050B659);  // 0050B654 call 0x0011EB50
    Push(c, c.ecx);  // 0050B659 push ecx
    W32(c.esp + 0x14u, c.esp);  // 0050B65A mov [esp+0x14], esp
    c.esi = c.esp;  // 0050B65E mov esi, esp
    Push(c, 0x0u);  // 0050B660 push 0x00
    Push(c, 0x0u);  // 0050B662 push 0x00
    Push(c, 0x0u);  // 0050B664 push 0x00
    c.edx = c.esp + 0x64u;  // 0050B666 lea edx, [esp+0x64]
    Push(c, 0x93C97595u);  // 0050B66A push 0x93C97595
    Push(c, c.edx);  // 0050B66F push edx
    W32(c.esp + 0x64u, 0x9u);  // 0050B670 mov dword ptr [esp+0x64], 0x09
    CallAt(c, R32(0x9221C4u), 0x0050B67E);  // 0050B678 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0050B67E add esp, 0x14
    W32(c.esi, c.eax);  // 0050B681 mov [esi], eax
    CallAt(c, 0x0019B940, 0x0050B688);  // 0050B683 call 0x0019B940
    c.esp = c.esp + 0x4u;  // 0050B688 add esp, 0x04
    c.ecx = c.esp + 0x54u;  // 0050B68B lea ecx, [esp+0x54]
    W32(c.esp + 0x4Cu, c.edi);  // 0050B68F mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x0050B698);  // 0050B693 call 0x0011D640
    Push(c, 0xCu);  // 0050B698 push 0x0C
    CallAt(c, R32(0x922928u), 0x0050B6A0);  // 0050B69A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050B6A0 add esp, 0x04
    if (c.eax != 0) {  // 0050B6A5 jz 0x0050B6B9
        W32(c.eax, 0x7F5BA0u);  // 0050B6A7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDD90u);  // 0050B6AD mov dword ptr [eax+0x04], 0x4EDD90
        W32(c.eax + 0x8u, c.ebp);  // 0050B6B4 mov [eax+0x08], ebp
        goto loc_0050B6BB;  // 0050B6B7 jmp 0x0050B6BB
    }
    c.eax = 0u;  // 0050B6B9 xor eax, eax
loc_0050B6BB:
    Push(c, 0x0u);  // 0050B6BB push 0x00
    Push(c, c.eax);  // 0050B6BD push eax
    Push(c, c.ebp);  // 0050B6BE push ebp
    Push(c, 0x0u);  // 0050B6BF push 0x00
    Push(c, 0x0u);  // 0050B6C1 push 0x00
    Push(c, 0x0u);  // 0050B6C3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050B6CB);  // 0050B6C5 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 0050B6CB mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0050B6D0 add esp, 0x18
    if (c.eax != 0) {  // 0050B6D5 jz 0x0050B6DC
        c.eax = c.eax + 0x4u;  // 0050B6D7 add eax, 0x04
        goto loc_0050B6DE;  // 0050B6DA jmp 0x0050B6DE
    }
    c.eax = 0u;  // 0050B6DC xor eax, eax
loc_0050B6DE:
    c.esi = R32(c.eax);  // 0050B6DE mov esi, [eax]
    Push(c, 0xCu);  // 0050B6E0 push 0x0C
    CallAt(c, R32(0x922928u), 0x0050B6E8);  // 0050B6E2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050B6E8 add esp, 0x04
    if (c.eax != 0) {  // 0050B6ED jz 0x0050B701
        W32(c.eax, 0x7F5BA0u);  // 0050B6EF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F2240u);  // 0050B6F5 mov dword ptr [eax+0x04], 0x4F2240
        W32(c.eax + 0x8u, c.esi);  // 0050B6FC mov [eax+0x08], esi
        goto loc_0050B703;  // 0050B6FF jmp 0x0050B703
    }
    c.eax = 0u;  // 0050B701 xor eax, eax
loc_0050B703:
    Push(c, 0x0u);  // 0050B703 push 0x00
    Push(c, c.eax);  // 0050B705 push eax
    Push(c, c.esi);  // 0050B706 push esi
    Push(c, 0x0u);  // 0050B707 push 0x00
    Push(c, 0x0u);  // 0050B709 push 0x00
    Push(c, 0x0u);  // 0050B70B push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050B713);  // 0050B70D call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 0050B713 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0050B718 add esp, 0x18
    if (c.eax != 0) {  // 0050B71D jz 0x0050B724
        c.eax = c.eax + 0x4u;  // 0050B71F add eax, 0x04
        goto loc_0050B726;  // 0050B722 jmp 0x0050B726
    }
    c.eax = 0u;  // 0050B724 xor eax, eax
loc_0050B726:
    c.esi = R32(c.eax);  // 0050B726 mov esi, [eax]
    Push(c, 0xCu);  // 0050B728 push 0x0C
    CallAt(c, R32(0x922928u), 0x0050B730);  // 0050B72A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050B730 add esp, 0x04
    if (c.eax != 0) {  // 0050B735 jz 0x0050B749
        W32(c.eax, 0x7F5BA0u);  // 0050B737 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5044D0u);  // 0050B73D mov dword ptr [eax+0x04], 0x5044D0
        W32(c.eax + 0x8u, c.esi);  // 0050B744 mov [eax+0x08], esi
        goto loc_0050B74B;  // 0050B747 jmp 0x0050B74B
    }
    c.eax = 0u;  // 0050B749 xor eax, eax
loc_0050B74B:
    Push(c, 0x0u);  // 0050B74B push 0x00
    Push(c, c.eax);  // 0050B74D push eax
    Push(c, c.esi);  // 0050B74E push esi
    Push(c, 0x0u);  // 0050B74F push 0x00
    Push(c, 0x0u);  // 0050B751 push 0x00
    Push(c, 0x0u);  // 0050B753 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050B75B);  // 0050B755 call [0x0092216C]
    c.ecx = R32(c.esp + 0x5Cu);  // 0050B75B mov ecx, [esp+0x5C]
    c.esp = c.esp + 0x18u;  // 0050B75F add esp, 0x18
    c.edi = Pop(c);  // 0050B762 pop edi
    c.esi = Pop(c);  // 0050B763 pop esi
    c.ebp = Pop(c);  // 0050B764 pop ebp
    W32(c.fs_base, c.ecx);  // 0050B765 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0050B76C pop ebx
    c.esp = c.esp + 0x40u;  // 0050B76D add esp, 0x40
    return Ret(c);  // 0050B770 ret
}

// BroLvl_kasserine_pass_Event1RoadGuy_WaitLoop_50C420 (0050C420): a piece of BroLvl_kasserine_pass_Event1RoadGuy (+0x170); the texts destroyme_halftrack, script_origin, vehicle_explode, v_M3A1_Halftrack_75mm_d1, e1_halftrack_redshirts, targetname, e1_halftrack_redshirts_goal, finished spawning, goal, Bip01 Spine, done scripted targetting; calls DynArray_Resize, FUN_004f95e0, Scr_Wait, ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, Scr_Alloc, Scr_Free, Mission_Call128430_EntPos, PtrVector_Assign_PROLOGUE_45C270, Scr_HashName; the script interface's 0x9221C4, 0x922B20, 0x9222F0, 0x922BA0, 0x922BA4, 0x9221DC, 0x922548, 0x92289C, 0x9221CC, 0x922B88, 0x922520, 0x922688, 0x922DF4, 0x922210, 0x9221A4; a loop; an SEH frame
void BroLvl_kasserine_pass_Event1RoadGuy_WaitLoop_50C420(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0050C420 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0050C426 push 0xFFFFFFFF
    Push(c, 0x347BC1u);  // 0050C428 push 0x347BC1
    Push(c, c.eax);  // 0050C42D push eax
    W32(c.fs_base, c.esp);  // 0050C42E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 0050C435 sub esp, 0x2C
    Push(c, c.ebx);  // 0050C438 push ebx
    Push(c, c.ebp);  // 0050C439 push ebp
    Push(c, c.esi);  // 0050C43A push esi
    c.esi = R32(0x921DBCu);  // 0050C43B mov esi, [0x00921DBC]
    c.eax = R32(c.esi + 0x858u);  // 0050C441 mov eax, [esi+0x858]
    c.esi = c.esi + 0x850u;  // 0050C447 add esi, 0x850
    ua = c.eax;
    Push(c, c.edi);  // 0050C44F push edi
    if (int32_t(ua) == 0) {  // 0050C450 jnbe 0x0050C45D
        Push(c, 0x4u);  // 0050C452 push 0x04
        Push(c, 0x1u);  // 0050C454 push 0x01
        c.ecx = c.esi;  // 0050C456 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0050C45D);  // 0050C458 call 0x00015A90
    }
    c.edi = R32(0x921DBCu);  // 0050C45D mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x890u);  // 0050C463 mov eax, [edi+0x890]
    c.esi = R32(c.esi);  // 0050C469 mov esi, [esi]
    c.esi = R32(c.esi);  // 0050C46B mov esi, [esi]
    c.edi = c.edi + 0x888u;  // 0050C46D add edi, 0x888
    if (int32_t(c.eax) == 0) {  // 0050C475 jnbe 0x0050C482
        Push(c, 0x4u);  // 0050C477 push 0x04
        Push(c, 0x1u);  // 0050C479 push 0x01
        c.ecx = c.edi;  // 0050C47B mov ecx, edi
        CallAt(c, 0x00015A90, 0x0050C482);  // 0050C47D call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0050C482 mov eax, [edi]
    c.eax = R32(c.eax);  // 0050C484 mov eax, [eax]
    Push(c, c.ecx);  // 0050C486 push ecx
    c.ecx = c.esp;  // 0050C487 mov ecx, esp
    Push(c, c.ecx);  // 0050C489 push ecx
    W32(c.ecx, 0x1u);  // 0050C48A mov dword ptr [ecx], 0x01
    c.ecx = c.esp;  // 0050C490 mov ecx, esp
    W8(c.ecx, uint8_t(0x0u));  // 0050C492 mov byte ptr [ecx], 0x00
    LoadSS(c, 0, R32(0x922EACu));  // 0050C495 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0050C49D movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 0050C4A3 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0050C4A7 push ecx
    Push(c, c.ecx);  // 0050C4A8 push ecx
    c.ecx = c.esp;  // 0050C4A9 mov ecx, esp
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 0050C4AB mov byte ptr [esp+0x20], 0x01
    c.edx = R32(c.esp + 0x20u);  // 0050C4B0 mov edx, [esp+0x20]
    Push(c, c.edx);  // 0050C4B4 push edx
    W8(c.ecx, uint8_t(0x0u));  // 0050C4B5 mov byte ptr [ecx], 0x00
    Push(c, c.ecx);  // 0050C4B8 push ecx
    c.ecx = c.esp;  // 0050C4B9 mov ecx, esp
    W32(c.ecx, c.esi);  // 0050C4BB mov [ecx], esi
    Push(c, c.ecx);  // 0050C4BD push ecx
    c.ecx = c.esp;  // 0050C4BE mov ecx, esp
    W32(c.ecx, c.eax);  // 0050C4C0 mov [ecx], eax
    CallAt(c, 0x004F95E0, 0x0050C4C7);  // 0050C4C2 call 0x004F95E0
    Push(c, 0x3F800000u);  // 0050C4C7 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0050C4D1);  // 0050C4CC call 0x0011E4F0
    c.esp = c.esp + 0x20u;  // 0050C4D1 add esp, 0x20
    Push(c, 0x800150u);  // 0050C4D4 push 0x800150
    c.ecx = c.esp + 0x14u;  // 0050C4D9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0050C4E2);  // 0050C4DD call 0x0011EB50
    Push(c, 0x0u);  // 0050C4E2 push 0x00
    Push(c, 0x0u);  // 0050C4E4 push 0x00
    Push(c, 0x0u);  // 0050C4E6 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0050C4E8 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0050C4EC push 0xD786B4C
    Push(c, c.eax);  // 0050C4F1 push eax
    W32(c.esp + 0x58u, 0x0u);  // 0050C4F2 mov dword ptr [esp+0x58], 0x00
    CallAt(c, R32(0x9221C4u), 0x0050C500);  // 0050C4FA call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0050C500 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0050C503 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0050C506 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0050C50A mov esi, eax
    W32(c.esp + 0x44u, c.ebx);  // 0050C50C mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x0050C515);  // 0050C510 call 0x0011D640
    c.edi = R32(0x921DBCu);  // 0050C515 mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x890u);  // 0050C51B mov eax, [edi+0x890]
    c.edi = c.edi + 0x888u;  // 0050C521 add edi, 0x888
    c.ebp = 0x2u;  // 0050C527 mov ebp, 0x02
    if (c.eax <= c.ebp) {  // 0050C52E jnbe 0x0050C53B
        Push(c, 0x6u);  // 0050C530 push 0x06
        Push(c, 0x3u);  // 0050C532 push 0x03
        c.ecx = c.edi;  // 0050C534 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0050C53B);  // 0050C536 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 0050C53B mov edi, [edi]
    Push(c, c.ecx);  // 0050C53D push ecx
    c.eax = c.esp;  // 0050C53E mov eax, esp
    Push(c, c.ecx);  // 0050C540 push ecx
    c.edi = c.edi + 0x8u;  // 0050C541 add edi, 0x08
    c.edi = R32(c.edi);  // 0050C544 mov edi, [edi]
    W32(c.eax, 0x1u);  // 0050C546 mov dword ptr [eax], 0x01
    c.eax = c.esp;  // 0050C54C mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 0050C54E mov byte ptr [eax], 0x00
    LoadSS(c, 0, R32(0x922EACu));  // 0050C551 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0050C559 movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 0050C55F mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0050C563 push ecx
    Push(c, c.ecx);  // 0050C564 push ecx
    c.eax = c.esp;  // 0050C565 mov eax, esp
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 0050C567 mov byte ptr [esp+0x20], 0x01
    c.edx = R32(c.esp + 0x20u);  // 0050C56C mov edx, [esp+0x20]
    Push(c, c.edx);  // 0050C570 push edx
    W8(c.eax, uint8_t(0x0u));  // 0050C571 mov byte ptr [eax], 0x00
    Push(c, c.ecx);  // 0050C574 push ecx
    c.eax = c.esp;  // 0050C575 mov eax, esp
    W32(c.eax, c.esi);  // 0050C577 mov [eax], esi
    Push(c, c.ecx);  // 0050C579 push ecx
    c.eax = c.esp;  // 0050C57A mov eax, esp
    W32(c.eax, c.edi);  // 0050C57C mov [eax], edi
    CallAt(c, 0x004F95E0, 0x0050C583);  // 0050C57E call 0x004F95E0
    c.esp = c.esp + 0x1Cu;  // 0050C583 add esp, 0x1C
    Push(c, 0x83AB88u);  // 0050C586 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 0050C58B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0050C594);  // 0050C58F call 0x0011EB50
    c.eax = c.esp + 0x24u;  // 0050C594 lea eax, [esp+0x24]
    Push(c, c.esi);  // 0050C598 push esi
    Push(c, c.eax);  // 0050C599 push eax
    W32(c.esp + 0x4Cu, 0x1u);  // 0050C59A mov dword ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x922B20u), 0x0050C5A8);  // 0050C5A2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0050C5A8 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0050C5AA mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0050C5AE mov edx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 0050C5B1 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0050C5B5 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0050C5B8 push 0x00
    c.ecx = c.esp + 0x3Cu;  // 0050C5BA lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0050C5BE push ecx
    c.edx = c.esp + 0x20u;  // 0050C5BF lea edx, [esp+0x20]
    Push(c, c.edx);  // 0050C5C3 push edx
    W32(c.esp + 0x4Cu, c.eax);  // 0050C5C4 mov [esp+0x4C], eax
    CallAt(c, R32(0x9222F0u), 0x0050C5CE);  // 0050C5C8 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0050C5CE add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0050C5D1 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0050C5D5 mov edi, eax
    W32(c.esp + 0x44u, c.ebx);  // 0050C5D7 mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x0050C5E0);  // 0050C5DB call 0x0011D640
    c.eax = c.esp + 0x30u;  // 0050C5E0 lea eax, [esp+0x30]
    Push(c, c.esi);  // 0050C5E4 push esi
    Push(c, c.eax);  // 0050C5E5 push eax
    CallAt(c, R32(0x922BA0u), 0x0050C5EC);  // 0050C5E6 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0050C5EC mov edx, [eax]
    Push(c, c.ecx);  // 0050C5EE push ecx
    c.ecx = c.esp;  // 0050C5EF mov ecx, esp
    W32(c.ecx, c.edx);  // 0050C5F1 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0050C5F3 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0050C5F6 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0050C5F9 mov [ecx+0x04], edx
    Push(c, c.edi);  // 0050C5FC push edi
    W32(c.ecx + 0x8u, c.eax);  // 0050C5FD mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0050C606);  // 0050C600 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0050C606 add esp, 0x10
    Push(c, 0x7F4E40u);  // 0050C609 push 0x7F4E40
    c.ecx = c.esp + 0x14u;  // 0050C60E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0050C617);  // 0050C612 call 0x0011EB50
    W32(c.esp + 0x44u, c.ebp);  // 0050C617 mov [esp+0x44], ebp
    c.ebp = 0u;  // 0050C61B xor ebp, ebp
    Push(c, c.ebp);  // 0050C61D push ebp
    Push(c, c.ebp);  // 0050C61E push ebp
    Push(c, c.ebp);  // 0050C61F push ebp
    c.ecx = c.esp + 0x1Cu;  // 0050C620 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0050C624 push ecx
    Push(c, c.edi);  // 0050C625 push edi
    CallAt(c, R32(0x9221DCu), 0x0050C62C);  // 0050C626 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0050C62C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0050C62F lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebx);  // 0050C633 mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x0050C63C);  // 0050C637 call 0x0011D640
    Push(c, 0x7FA26Cu);  // 0050C63C push 0x7FA26C
    c.ecx = c.esp + 0x14u;  // 0050C641 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0050C64A);  // 0050C645 call 0x0011EB50
    Push(c, c.ebp);  // 0050C64A push ebp
    c.edx = c.esp + 0x14u;  // 0050C64B lea edx, [esp+0x14]
    Push(c, c.edx);  // 0050C64F push edx
    Push(c, c.esi);  // 0050C650 push esi
    W32(c.esp + 0x50u, 0x3u);  // 0050C651 mov dword ptr [esp+0x50], 0x03
    CallAt(c, R32(0x922548u), 0x0050C65F);  // 0050C659 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0050C65F add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0050C662 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebx);  // 0050C666 mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x0050C66F);  // 0050C66A call 0x0011D640
    Push(c, c.esi);  // 0050C66F push esi
    CallAt(c, R32(0x92289Cu), 0x0050C676);  // 0050C670 call [0x0092289C]
    c.esp = c.esp + 0x4u;  // 0050C676 add esp, 0x04
    Push(c, 0x8015D0u);  // 0050C679 push 0x8015D0
    c.ecx = c.esp + 0x14u;  // 0050C67E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0050C687);  // 0050C682 call 0x0011EB50
    Push(c, c.ebp);  // 0050C687 push ebp
    Push(c, c.ebp);  // 0050C688 push ebp
    Push(c, c.ebp);  // 0050C689 push ebp
    c.eax = c.esp + 0x1Cu;  // 0050C68A lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0050C68E push 0xD786B4C
    Push(c, c.eax);  // 0050C693 push eax
    W32(c.esp + 0x58u, 0x4u);  // 0050C694 mov dword ptr [esp+0x58], 0x04
    CallAt(c, R32(0x9221C4u), 0x0050C6A2);  // 0050C69C call [0x009221C4]
    c.edi = c.eax;  // 0050C6A2 mov edi, eax
    c.esp = c.esp + 0x14u;  // 0050C6A4 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0050C6A7 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.edi);  // 0050C6AB mov [esp+0x1C], edi
    W32(c.esp + 0x44u, c.ebx);  // 0050C6AF mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x0050C6B8);  // 0050C6B3 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0050C6B8 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0050C6BD lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0050C6C6);  // 0050C6C1 call 0x0011EB50
    Push(c, 0x8015B4u);  // 0050C6C6 push 0x8015B4
    c.ecx = c.esp + 0x14u;  // 0050C6CB lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, 0x5u);  // 0050C6CF mov dword ptr [esp+0x48], 0x05
    CallAt(c, 0x0011EB50, 0x0050C6DC);  // 0050C6D7 call 0x0011EB50
    Push(c, c.ebp);  // 0050C6DC push ebp
    Push(c, c.ebp);  // 0050C6DD push ebp
    c.ecx = c.esp + 0x1Cu;  // 0050C6DE lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0050C6E2 push ecx
    c.edx = c.esp + 0x1Cu;  // 0050C6E3 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0050C6E7 push edx
    W8(c.esp + 0x54u, uint8_t(0x6u));  // 0050C6E8 mov byte ptr [esp+0x54], 0x06
    CallAt(c, R32(0x9221CCu), 0x0050C6F3);  // 0050C6ED call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0050C6F3 add esp, 0x10
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x18u, c.eax);  // 0050C6F8 mov [esp+0x18], eax
    if (ua == ub) {  // 0050C6FC jnz 0x0050C702
        W32(c.esp + 0x18u, c.ebp);  // 0050C6FE mov [esp+0x18], ebp
    }
    c.ecx = c.esp + 0x10u;  // 0050C702 lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t(0x5u));  // 0050C706 mov byte ptr [esp+0x44], 0x05
    CallAt(c, 0x0011D640, 0x0050C710);  // 0050C70B call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0050C710 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.ebx);  // 0050C714 mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x0050C71D);  // 0050C718 call 0x0011D640
    c.esi = 0u;  // 0050C71D xor esi, esi
    W32(c.esp + 0x24u, c.ebp);  // 0050C71F mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 0050C723 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.esi);  // 0050C727 mov [esp+0x2C], esi
    Push(c, c.edi);  // 0050C72B push edi
    W32(c.esp + 0x48u, 0x7u);  // 0050C72C mov dword ptr [esp+0x48], 0x07
    CallAt(c, R32(0x922B88u), 0x0050C73A);  // 0050C734 call [0x00922B88]
    c.ecx = 0u;  // 0050C73A xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0050C73C add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0050C741 setnle cl
    c.eax = c.ecx;  // 0050C744 mov eax, ecx
    if (c.eax == 0) goto loc_0050C82B;  // 0050C748 jz 0x0050C82B
    c.edi = c.edi;  // 0050C74E mov edi, edi
loc_0050C750:
    Push(c, 0x0u);  // 0050C750 push 0x00
    Push(c, c.edi);  // 0050C752 push edi
    CallAt(c, R32(0x922520u), 0x0050C759);  // 0050C753 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0050C759 add esp, 0x08
    Push(c, 0x7F6000u);  // 0050C75C push 0x7F6000
    Push(c, c.ecx);  // 0050C761 push ecx
    c.ebx = c.eax;  // 0050C762 mov ebx, eax
    c.eax = c.esp;  // 0050C764 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0050C766 mov [esp+0x28], esp
    W32(c.eax, c.ebx);  // 0050C76A mov [eax], ebx
    CallAt(c, 0x0011E750, 0x0050C771);  // 0050C76C call 0x0011E750
    c.edx = c.esp + 0x20u;  // 0050C771 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0050C775 push edx
    Push(c, c.ebx);  // 0050C776 push ebx
    CallAt(c, R32(0x922688u), 0x0050C77D);  // 0050C777 call [0x00922688]
    Push(c, 0x42900000u);  // 0050C77D push 0x42900000
    Push(c, c.ebx);  // 0050C782 push ebx
    CallAt(c, R32(0x922DF4u), 0x0050C789);  // 0050C783 call [0x00922DF4]
    c.esp = c.esp + 0x18u;  // 0050C789 add esp, 0x18
    if (c.esi < c.ebp) goto loc_0050C7FD;  // 0050C78E jb 0x0050C7FD
    c.eax = c.esi + 0x4u;  // 0050C790 lea eax, [esi+0x04]
    c.ebp = c.eax * 4;  // 0050C793 lea ebp, [eax*4]
    Push(c, 0x4u);  // 0050C79A push 0x04
    Push(c, c.ebp);  // 0050C79C push ebp
    CallAt(c, 0x002FB3D0, 0x0050C7A2);  // 0050C79D call 0x002FB3D0
    c.edi = c.eax;  // 0050C7A2 mov edi, eax
    c.ebp = c.ebp + c.edi;  // 0050C7A4 add ebp, edi
    c.esp = c.esp + 0x8u;  // 0050C7A6 add esp, 0x08
    if (c.edi == c.ebp) goto loc_0050C7C1;  // 0050C7AB jz 0x0050C7C1
    c.ecx = c.ecx;  // 0050C7AD lea ecx, [ecx]
loc_0050C7B0:
    if (c.eax != 0) {  // 0050C7B2 jz 0x0050C7BA
        W32(c.eax, 0x0u);  // 0050C7B4 mov dword ptr [eax], 0x00
    }
    c.eax = c.eax + 0x4u;  // 0050C7BA add eax, 0x04
    if (c.eax != c.ebp) goto loc_0050C7B0;  // 0050C7BF jnz 0x0050C7B0
loc_0050C7C1:
    if (int32_t(c.esi) == 0) goto loc_0050C7DB;  // 0050C7C3 jbe 0x0050C7DB
    c.ecx = R32(c.esp + 0x24u);  // 0050C7C5 mov ecx, [esp+0x24]
    c.eax = c.edi;  // 0050C7C9 mov eax, edi
    c.ecx = c.ecx - c.edi;  // 0050C7CB sub ecx, edi
    c.edx = c.esi;  // 0050C7CD mov edx, esi
loc_0050C7D0:
    c.ebp = R32(c.ecx + c.eax * 1);  // 0050C7D0 mov ebp, [ecx+eax*1]
    W32(c.eax, c.ebp);  // 0050C7D3 mov [eax], ebp
    c.eax = c.eax + 0x4u;  // 0050C7D5 add eax, 0x04
    c.edx = c.edx - 1u;  // 0050C7D8 dec edx
    if (c.edx != 0) goto loc_0050C7D0;  // 0050C7D9 jnz 0x0050C7D0
loc_0050C7DB:
    c.eax = R32(c.esp + 0x24u);  // 0050C7DB mov eax, [esp+0x24]
    if (c.eax != 0) {  // 0050C7E1 jz 0x0050C7EC
        Push(c, c.eax);  // 0050C7E3 push eax
        CallAt(c, 0x002F5E10, 0x0050C7E9);  // 0050C7E4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0050C7E9 add esp, 0x04
    }
    c.eax = c.esi + 0x4u;  // 0050C7EC lea eax, [esi+0x04]
    c.ebp = c.eax;  // 0050C7EF mov ebp, eax
    W32(c.esp + 0x24u, c.edi);  // 0050C7F1 mov [esp+0x24], edi
    c.edi = R32(c.esp + 0x1Cu);  // 0050C7F5 mov edi, [esp+0x1C]
    W32(c.esp + 0x28u, c.ebp);  // 0050C7F9 mov [esp+0x28], ebp
loc_0050C7FD:
    c.eax = R32(c.esp + 0x24u);  // 0050C7FD mov eax, [esp+0x24]
    W32(c.eax + c.esi * 4, c.ebx);  // 0050C801 mov [eax+esi*4], ebx
    c.esi = c.esi + 1u;  // 0050C804 inc esi
    Push(c, c.edi);  // 0050C805 push edi
    W32(c.esp + 0x30u, c.esi);  // 0050C806 mov [esp+0x30], esi
    CallAt(c, R32(0x922B88u), 0x0050C810);  // 0050C80A call [0x00922B88]
    c.ecx = 0u;  // 0050C810 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0050C812 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0050C817 setnle cl
    c.eax = c.ecx;  // 0050C81A mov eax, ecx
    if (c.eax != 0) goto loc_0050C750;  // 0050C81E jnz 0x0050C750
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0050C824 or ebx, 0xFFFFFFFF
    if (int32_t(c.esi) != 0) goto loc_0050C83C;  // 0050C829 jnbe 0x0050C83C
loc_0050C82B:
    Push(c, 0x4u);  // 0050C82B push 0x04
    Push(c, 0x1u);  // 0050C82D push 0x01
    c.ecx = c.esp + 0x2Cu;  // 0050C82F lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0050C838);  // 0050C833 call 0x00015A90
    c.esi = R32(c.esp + 0x2Cu);  // 0050C838 mov esi, [esp+0x2C]
loc_0050C83C:
    c.edi = R32(c.esp + 0x24u);  // 0050C83C mov edi, [esp+0x24]
    c.edx = R32(c.edi);  // 0050C840 mov edx, [edi]
    Push(c, 0x83AD18u);  // 0050C842 push 0x83AD18
    Push(c, c.ecx);  // 0050C847 push ecx
    c.eax = c.esp;  // 0050C848 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0050C84A mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 0050C84E mov [eax], edx
    CallAt(c, 0x0011E750, 0x0050C855);  // 0050C850 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0050C855 add esp, 0x08
    ua = c.esi; ub = 0x1u;
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 0050C85B mov byte ptr [esp+0x1C], 0x00
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 0050C860 mov byte ptr [esp+0x20], 0x00
    if (ua > ub) {  // 0050C865 jbe 0x0050C86C
        c.eax = c.edi + 0x4u;  // 0050C867 lea eax, [edi+0x04]
        goto loc_0050C884;  // 0050C86A jmp 0x0050C884
    }
    Push(c, 0x5u);  // 0050C86C push 0x05
    Push(c, 0x2u);  // 0050C86E push 0x02
    c.ecx = c.esp + 0x2Cu;  // 0050C870 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0050C879);  // 0050C874 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 0050C879 mov eax, [esp+0x24]
    c.esi = R32(c.esp + 0x2Cu);  // 0050C87D mov esi, [esp+0x2C]
    c.eax = c.eax + 0x4u;  // 0050C881 add eax, 0x04
loc_0050C884:
    c.edi = R32(0x921DBCu);  // 0050C884 mov edi, [0x00921DBC]
    c.ebp = R32(c.eax);  // 0050C88A mov ebp, [eax]
    c.edi = c.edi + 0x888u;  // 0050C88C add edi, 0x888
    W32(c.esp + 0x14u, c.eax);  // 0050C892 mov [esp+0x14], eax
    c.eax = R32(c.edi + 0x8u);  // 0050C896 mov eax, [edi+0x08]
    if (int32_t(c.eax) == 0) {  // 0050C89B jnbe 0x0050C8A8
        Push(c, 0x4u);  // 0050C89D push 0x04
        Push(c, 0x1u);  // 0050C89F push 0x01
        c.ecx = c.edi;  // 0050C8A1 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0050C8A8);  // 0050C8A3 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 0050C8A8 mov edi, [edi]
    c.eax = R32(c.edi);  // 0050C8AA mov eax, [edi]
    Push(c, c.ecx);  // 0050C8AC push ecx
    c.ecx = c.esp;  // 0050C8AD mov ecx, esp
    W32(c.ecx, 0x1u);  // 0050C8AF mov dword ptr [ecx], 0x01
    LoadSS(c, 0, R32(0x922EACu));  // 0050C8B5 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(c.esp + 0x20u);  // 0050C8BD mov ecx, [esp+0x20]
    Push(c, c.ecx);  // 0050C8C1 push ecx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0050C8C2 movss [esp+0x18], xmm0
    c.edx = R32(c.esp + 0x18u);  // 0050C8C8 mov edx, [esp+0x18]
    Push(c, c.edx);  // 0050C8CC push edx
    Push(c, c.ecx);  // 0050C8CD push ecx
    c.ecx = c.esp;  // 0050C8CE mov ecx, esp
    W8(c.ecx, uint8_t(0x0u));  // 0050C8D0 mov byte ptr [ecx], 0x00
    c.ecx = R32(c.esp + 0x30u);  // 0050C8D3 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 0050C8D7 push ecx
    Push(c, c.ecx);  // 0050C8D8 push ecx
    c.ecx = c.esp;  // 0050C8D9 mov ecx, esp
    W32(c.ecx, c.ebp);  // 0050C8DB mov [ecx], ebp
    Push(c, c.ecx);  // 0050C8DD push ecx
    c.ecx = c.esp;  // 0050C8DE mov ecx, esp
    W32(c.ecx, c.eax);  // 0050C8E0 mov [ecx], eax
    CallAt(c, 0x004F95E0, 0x0050C8E7);  // 0050C8E2 call 0x004F95E0
    c.esp = c.esp + 0x1Cu;  // 0050C8E7 add esp, 0x1C
    if (c.esi > 0x1u) {  // 0050C8ED jbe 0x0050C8F5
        c.eax = R32(c.esp + 0x14u);  // 0050C8EF mov eax, [esp+0x14]
        goto loc_0050C90D;  // 0050C8F3 jmp 0x0050C90D
    }
    Push(c, 0x5u);  // 0050C8F5 push 0x05
    Push(c, 0x2u);  // 0050C8F7 push 0x02
    c.ecx = c.esp + 0x2Cu;  // 0050C8F9 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0050C902);  // 0050C8FD call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 0050C902 mov eax, [esp+0x24]
    c.esi = R32(c.esp + 0x2Cu);  // 0050C906 mov esi, [esp+0x2C]
    c.eax = c.eax + 0x4u;  // 0050C90A add eax, 0x04
loc_0050C90D:
    c.edx = R32(c.eax);  // 0050C90D mov edx, [eax]
    Push(c, c.edx);  // 0050C90F push edx
    c.eax = c.esp + 0x34u;  // 0050C910 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0050C914 push eax
    CallAt(c, R32(0x922B20u), 0x0050C91B);  // 0050C915 call [0x00922B20]
    c.eax = 0u;  // 0050C91B xor eax, eax
    c.edi = 0u;  // 0050C91D xor edi, edi
    c.esp = c.esp + 0x8u;  // 0050C91F add esp, 0x08
    SetLow8(c.eax, (int32_t(c.esi) > int32_t(c.edi)) ? 1u : 0u);  // 0050C924 setnle al
    if (c.eax == c.edi) goto loc_0050CA29;  // 0050C929 jz 0x0050CA29
    c.ebx = 0u;  // 0050C92F xor ebx, ebx
    c.edi = 0x1u;  // 0050C931 mov edi, 0x01
loc_0050C936:
    c.eax = c.edi - 0x1u;  // 0050C936 lea eax, [edi-0x01]
    if (c.eax < c.esi) {  // 0050C93B jnb 0x0050C946
        c.ecx = R32(c.esp + 0x24u);  // 0050C93D mov ecx, [esp+0x24]
        c.ebp = c.ebx + c.ecx * 1;  // 0050C941 lea ebp, [ebx+ecx*1]
        goto loc_0050C95F;  // 0050C944 jmp 0x0050C95F
    }
    c.edx = c.edi + 0x3u;  // 0050C946 lea edx, [edi+0x03]
    Push(c, c.edx);  // 0050C949 push edx
    Push(c, c.edi);  // 0050C94A push edi
    c.ecx = c.esp + 0x2Cu;  // 0050C94B lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0050C954);  // 0050C94F call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 0050C954 mov eax, [esp+0x24]
    c.esi = R32(c.esp + 0x2Cu);  // 0050C958 mov esi, [esp+0x2C]
    c.ebp = c.ebx + c.eax * 1;  // 0050C95C lea ebp, [ebx+eax*1]
loc_0050C95F:
    c.eax = R32(c.ebp);  // 0050C95F mov eax, [ebp]
    Push(c, c.eax);  // 0050C962 push eax
    CallAt(c, R32(0x922210u), 0x0050C969);  // 0050C963 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0050C969 add esp, 0x04
    if (c.eax != 0) {  // 0050C96E jz 0x0050CA0C
        Push(c, c.ecx);  // 0050C974 push ecx
        c.ecx = c.esp;  // 0050C975 mov ecx, esp
        W32(c.esp + 0x24u, c.esp);  // 0050C977 mov [esp+0x24], esp
        Push(c, 0x7F6478u);  // 0050C97B push 0x7F6478
        CallAt(c, 0x0011EB50, 0x0050C985);  // 0050C980 call 0x0011EB50
        LoadSS(c, 0, R32(0x83EF08u));  // 0050C985 movss xmm0, dword ptr [0x0083EF08]
        Push(c, c.ecx);  // 0050C98D push ecx
        c.eax = c.esp;  // 0050C98E mov eax, esp
        W32(c.eax, c.xmm[0].u[0]);  // 0050C990 movss [eax], xmm0
        LoadSS(c, 0, R32(0x83EBC4u));  // 0050C994 movss xmm0, dword ptr [0x0083EBC4]
        c.eax = c.edi - 0x1u;  // 0050C99C lea eax, [edi-0x01]
        ua = c.eax; ub = c.esi;
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0050C9A1 movss [esp+0x38], xmm0
        c.xmm[0] = X86Xmm{};  // 0050C9A7 xorps xmm0, xmm0
        W8(c.esp + 0x4Cu, uint8_t(0x8u));  // 0050C9AA mov byte ptr [esp+0x4C], 0x08
        W32(c.esp + 0x24u, c.esp);  // 0050C9AF mov [esp+0x24], esp
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0050C9B3 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0050C9B9 movss [esp+0x40], xmm0
        if (ua >= ub) {  // 0050C9BF jb 0x0050C9DA
            c.ecx = c.edi + 0x3u;  // 0050C9C1 lea ecx, [edi+0x03]
            Push(c, c.ecx);  // 0050C9C4 push ecx
            Push(c, c.edi);  // 0050C9C5 push edi
            c.ecx = c.esp + 0x34u;  // 0050C9C6 lea ecx, [esp+0x34]
            CallAt(c, 0x00015A90, 0x0050C9CF);  // 0050C9CA call 0x00015A90
            c.edx = R32(c.esp + 0x2Cu);  // 0050C9CF mov edx, [esp+0x2C]
            c.esi = R32(c.esp + 0x34u);  // 0050C9D3 mov esi, [esp+0x34]
            c.ebp = c.ebx + c.edx * 1;  // 0050C9D7 lea ebp, [ebx+edx*1]
        }
        c.ecx = R32(c.esp + 0x38u);  // 0050C9DA mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x3Cu);  // 0050C9DE mov edx, [esp+0x3C]
        c.esp = c.esp - 0xCu;  // 0050C9E2 sub esp, 0x0C
        c.eax = c.esp;  // 0050C9E5 mov eax, esp
        W32(c.eax, c.ecx);  // 0050C9E7 mov [eax], ecx
        c.ecx = R32(c.esp + 0x4Cu);  // 0050C9E9 mov ecx, [esp+0x4C]
        W32(c.eax + 0x4u, c.edx);  // 0050C9ED mov [eax+0x04], edx
        c.edx = R32(c.ebp);  // 0050C9F0 mov edx, [ebp]
        Push(c, c.ecx);  // 0050C9F3 push ecx
        W32(c.eax + 0x8u, c.ecx);  // 0050C9F4 mov [eax+0x08], ecx
        c.eax = c.esp;  // 0050C9F7 mov eax, esp
        W32(c.esp + 0x38u, c.esp);  // 0050C9F9 mov [esp+0x38], esp
        W32(c.eax, c.edx);  // 0050C9FD mov [eax], edx
        W8(c.esp + 0x5Cu, uint8_t(0x7u));  // 0050C9FF mov byte ptr [esp+0x5C], 0x07
        CallAt(c, 0x00132BB0, 0x0050CA09);  // 0050CA04 call 0x00132BB0
        c.esp = c.esp + 0x18u;  // 0050CA09 add esp, 0x18
    }
    c.edi = c.edi + 1u;  // 0050CA0C inc edi
    c.ecx = 0u;  // 0050CA0D xor ecx, ecx
    c.eax = c.edi - 0x1u;  // 0050CA0F lea eax, [edi-0x01]
    c.ebx = c.ebx + 0x4u;  // 0050CA12 add ebx, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.esi)) ? 1u : 0u);  // 0050CA17 setl cl
    c.eax = c.ecx;  // 0050CA1A mov eax, ecx
    if (c.eax != 0) goto loc_0050C936;  // 0050CA1E jnz 0x0050C936
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0050CA24 or ebx, 0xFFFFFFFF
    c.edi = 0u;  // 0050CA27 xor edi, edi
loc_0050CA29:
    W32(c.esp + 0x30u, c.edi);  // 0050CA29 mov [esp+0x30], edi
    W32(c.esp + 0x34u, c.edi);  // 0050CA2D mov [esp+0x34], edi
    W32(c.esp + 0x38u, c.edi);  // 0050CA31 mov [esp+0x38], edi
    c.ecx = R32(0x921DBCu);  // 0050CA35 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x30u;  // 0050CA3B lea edx, [esp+0x30]
    Push(c, c.edx);  // 0050CA3F push edx
    c.ecx = c.ecx + 0x850u;  // 0050CA40 add ecx, 0x850
    W8(c.esp + 0x48u, uint8_t(0x9u));  // 0050CA46 mov byte ptr [esp+0x48], 0x09
    CallAt(c, 0x0045C270, 0x0050CA50);  // 0050CA4B call 0x0045C270
    c.eax = R32(0x921DBCu);  // 0050CA50 mov eax, [0x00921DBC]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x44u, uint8_t(0x7u));  // 0050CA57 mov byte ptr [esp+0x44], 0x07
    if (ua != ub) {  // 0050CA5C jz 0x0050CA63
        c.esi = c.eax + 0x4u;  // 0050CA5E lea esi, [eax+0x04]
        goto loc_0050CA65;  // 0050CA61 jmp 0x0050CA65
    }
    c.esi = 0u;  // 0050CA63 xor esi, esi
loc_0050CA65:
    c.eax = c.esp + 0x20u;  // 0050CA65 lea eax, [esp+0x20]
    Push(c, 0x801598u);  // 0050CA69 push 0x801598
    Push(c, c.eax);  // 0050CA6E push eax
    CallAt(c, 0x0011D890, 0x0050CA74);  // 0050CA6F call 0x0011D890
    c.eax = R32(c.eax);  // 0050CA74 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0050CA76 mov ecx, [esi]
    Push(c, c.eax);  // 0050CA78 push eax
    Push(c, c.ecx);  // 0050CA79 push ecx
    CallAt(c, R32(0x9221A4u), 0x0050CA80);  // 0050CA7A call [0x009221A4]
    c.eax = R32(c.esp + 0x34u);  // 0050CA80 mov eax, [esp+0x34]
    c.esp = c.esp + 0x10u;  // 0050CA84 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x44u, c.ebx);  // 0050CA89 mov [esp+0x44], ebx
    if (ua != ub) {  // 0050CA8D jz 0x0050CA98
        Push(c, c.eax);  // 0050CA8F push eax
        CallAt(c, 0x002F5E10, 0x0050CA95);  // 0050CA90 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0050CA95 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 0050CA98 mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 0050CA9C pop edi
    c.esi = Pop(c);  // 0050CA9D pop esi
    c.ebp = Pop(c);  // 0050CA9E pop ebp
    W32(c.fs_base, c.ecx);  // 0050CA9F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0050CAA6 pop ebx
    c.esp = c.esp + 0x38u;  // 0050CAA7 add esp, 0x38
    return Ret(c);  // 0050CAAA ret
}

// BroLvl_kasserine_pass_Event9HawkinsJeep_WaitNotify_51F760 (0051F760): the texts hawkins2, finished spawning, sound_reference_left_event9, sound_reference_right_event9, KPAEvt9, targetname, e9_hawkins_jeep, willyjeep_nogun, jeep1, v_willysjeep_ng_desert, tag_driver, KPA_Final_jeep_rail, conclusion_kelly_node, conclusion_denley_node, KPA_E09_L, KPA_E09_R, Kelly, hawkins, kasserine; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, ScrField_hasweapon, BroScr_PutGunInHand, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, BroLvl_kasserine_pass_SetCharacterModelsLod0, BroLvl_kasserine_pass_KellyLodModel, Scr_WaitTill, Scr_Wait, BroLvl_kasspass_CheckWeaponFlash, Scr_StartThread_ent_str_f_f_KASSPASS_52C9B0, BroScr_GetNodeRadius, ScriptString_Copy; the script interface's 0x9221C4, 0x922520, 0x92255C, 0x922A30, 0x9221D0, 0x922AF8, 0x922AF0, 0x9222FC, 0x922928, 0x92216C, 0x9221E4, 0x92287C, 0x922880, 0x9221EC, 0x9221CC, 0x922DF4, 0x922688, 0x9224C8, 0x922C44, 0x9221A4, 0x922A34, 0x922434; an SEH frame
void BroLvl_kasserine_pass_Event9HawkinsJeep_WaitNotify_51F760(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0051F760 push 0xFFFFFFFF
    Push(c, 0x3488C8u);  // 0051F762 push 0x3488C8
    c.eax = R32(c.fs_base);  // 0051F767 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0051F76D push eax
    W32(c.fs_base, c.esp);  // 0051F76E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 0051F775 sub esp, 0x58
    Push(c, c.ebx);  // 0051F778 push ebx
    Push(c, c.ebp);  // 0051F779 push ebp
    Push(c, c.esi);  // 0051F77A push esi
    Push(c, c.edi);  // 0051F77B push edi
    Push(c, 0x801E74u);  // 0051F77C push 0x801E74
    c.ecx = c.esp + 0x20u;  // 0051F781 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0051F78A);  // 0051F785 call 0x0011EB50
    c.ebp = 0u;  // 0051F78A xor ebp, ebp
    Push(c, c.ebp);  // 0051F78C push ebp
    Push(c, c.ebp);  // 0051F78D push ebp
    Push(c, c.ebp);  // 0051F78E push ebp
    c.eax = c.esp + 0x28u;  // 0051F78F lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0051F793 push 0xD786B4C
    Push(c, c.eax);  // 0051F798 push eax
    W32(c.esp + 0x84u, c.ebp);  // 0051F799 mov [esp+0x84], ebp
    CallAt(c, R32(0x9221C4u), 0x0051F7A6);  // 0051F7A0 call [0x009221C4]
    Push(c, c.ebp);  // 0051F7A6 push ebp
    Push(c, c.eax);  // 0051F7A7 push eax
    CallAt(c, R32(0x922520u), 0x0051F7AE);  // 0051F7A8 call [0x00922520]
    c.ecx = R32(0x921DBCu);  // 0051F7AE mov ecx, [0x00921DBC]
    W32(c.ecx + 0x880u, c.eax);  // 0051F7B4 mov [ecx+0x880], eax
    c.edi = c.edi | 0xFFFFFFFFu;  // 0051F7BA or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x1Cu;  // 0051F7BD add esp, 0x1C
    c.ecx = c.esp + 0x1Cu;  // 0051F7C0 lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.edi);  // 0051F7C4 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0051F7CD);  // 0051F7C8 call 0x0011D640
    c.edx = R32(0x921DBCu);  // 0051F7CD mov edx, [0x00921DBC]
    Push(c, 0x7F6000u);  // 0051F7D3 push 0x7F6000
    Push(c, c.ecx);  // 0051F7D8 push ecx
    c.ecx = R32(c.edx + 0x880u);  // 0051F7D9 mov ecx, [edx+0x880]
    c.eax = c.esp;  // 0051F7DF mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0051F7E1 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 0051F7E5 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0051F7EC);  // 0051F7E7 call 0x0011E750
    c.edx = R32(0x921DBCu);  // 0051F7EC mov edx, [0x00921DBC]
    c.ecx = R32(c.edx + 0x9E8u);  // 0051F7F2 mov ecx, [edx+0x9E8]
    c.esp = c.esp + 0x4u;  // 0051F7F8 add esp, 0x04
    c.eax = c.esp;  // 0051F7FB mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0051F7FD mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 0051F801 mov [eax], ecx
    CallAt(c, 0x001951F0, 0x0051F808);  // 0051F803 call 0x001951F0
    W32(c.eax, c.ebp);  // 0051F808 mov [eax], ebp
    c.edx = R32(0x921DBCu);  // 0051F80A mov edx, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 0051F810 add esp, 0x04
    c.eax = 0x36B1A5u;  // 0051F813 mov eax, 0x36B1A5
    Push(c, c.eax);  // 0051F818 push eax
    Push(c, c.ecx);  // 0051F819 push ecx
    c.ecx = R32(c.edx + 0x880u);  // 0051F81A mov ecx, [edx+0x880]
    c.eax = c.esp;  // 0051F820 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0051F822 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 0051F826 mov [eax], ecx
    CallAt(c, 0x001AD3F0, 0x0051F82D);  // 0051F828 call 0x001AD3F0
    c.edx = R32(0x921DBCu);  // 0051F82D mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x880u);  // 0051F833 mov eax, [edx+0x880]
    Push(c, c.ebp);  // 0051F839 push ebp
    Push(c, c.eax);  // 0051F83A push eax
    CallAt(c, R32(0x92255Cu), 0x0051F841);  // 0051F83B call [0x0092255C]
    c.eax = R32(0x921DBCu);  // 0051F841 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x880u);  // 0051F846 mov eax, [eax+0x880]
    Push(c, c.eax);  // 0051F84C push eax
    CallAt(c, 0x0011DB20, 0x0051F852);  // 0051F84D call 0x0011DB20
    c.esi = c.eax;  // 0051F852 mov esi, eax
    c.esp = c.esp + 0x14u;  // 0051F854 add esp, 0x14
    if (c.esi == c.ebp) {  // 0051F859 jnz 0x0051F860
        c.esi = 0x922E94u;  // 0051F85B mov esi, 0x922E94
    }
    Push(c, 0x801B0287u);  // 0051F860 push 0x801B0287
    c.ecx = c.esi;  // 0051F865 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0051F86C);  // 0051F867 call 0x0011DB70
    if (c.eax == c.ebp) {  // 0051F86E jnz 0x0051F88B
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0051F870 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x28u, uint8_t((c.ecx & 0xFF)));  // 0051F876 mov byte ptr [esp+0x28], cl
        c.edx = R32(c.esp + 0x28u);  // 0051F87A mov edx, [esp+0x28]
        Push(c, c.edx);  // 0051F87E push edx
        Push(c, 0x801B0287u);  // 0051F87F push 0x801B0287
        c.ecx = c.esi;  // 0051F884 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0051F88B);  // 0051F886 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 0051F88B mov byte ptr [eax], 0x00
    c.eax = R32(0x921DBCu);  // 0051F88E mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x880u);  // 0051F893 mov eax, [eax+0x880]
    Push(c, c.eax);  // 0051F899 push eax
    CallAt(c, 0x0011DB20, 0x0051F89F);  // 0051F89A call 0x0011DB20
    c.esi = c.eax;  // 0051F89F mov esi, eax
    c.esp = c.esp + 0x4u;  // 0051F8A1 add esp, 0x04
    if (c.esi == c.ebp) {  // 0051F8A6 jnz 0x0051F8AD
        c.esi = 0x922E94u;  // 0051F8A8 mov esi, 0x922E94
    }
    Push(c, 0xC5DC77E2u);  // 0051F8AD push 0xC5DC77E2
    c.ecx = c.esi;  // 0051F8B2 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0051F8B9);  // 0051F8B4 call 0x0011DB70
    if (c.eax == c.ebp) {  // 0051F8BB jnz 0x0051F8D8
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0051F8BD mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x28u, uint8_t((c.ecx & 0xFF)));  // 0051F8C3 mov byte ptr [esp+0x28], cl
        c.edx = R32(c.esp + 0x28u);  // 0051F8C7 mov edx, [esp+0x28]
        Push(c, c.edx);  // 0051F8CB push edx
        Push(c, 0xC5DC77E2u);  // 0051F8CC push 0xC5DC77E2
        c.ecx = c.esi;  // 0051F8D1 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0051F8D8);  // 0051F8D3 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 0051F8D8 mov byte ptr [eax], 0x00
    CallAt(c, 0x004EE5A0, 0x0051F8E0);  // 0051F8DB call 0x004EE5A0
    CallAt(c, 0x004EE7A0, 0x0051F8E5);  // 0051F8E0 call 0x004EE7A0
    Push(c, 0x801E58u);  // 0051F8E5 push 0x801E58
    c.ecx = c.esp + 0x20u;  // 0051F8EA lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0051F8F3);  // 0051F8EE call 0x0011EB50
    Push(c, c.ebp);  // 0051F8F3 push ebp
    Push(c, c.ebp);  // 0051F8F4 push ebp
    Push(c, c.ebp);  // 0051F8F5 push ebp
    c.eax = c.esp + 0x28u;  // 0051F8F6 lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0051F8FA push 0xD786B4C
    Push(c, c.eax);  // 0051F8FF push eax
    W32(c.esp + 0x84u, 0x1u);  // 0051F900 mov dword ptr [esp+0x84], 0x01
    CallAt(c, R32(0x9221C4u), 0x0051F911);  // 0051F90B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0051F911 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0051F914 lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, c.eax);  // 0051F918 mov [esp+0x30], eax
    W32(c.esp + 0x70u, c.edi);  // 0051F91C mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0051F925);  // 0051F920 call 0x0011D640
    Push(c, 0x801E38u);  // 0051F925 push 0x801E38
    c.ecx = c.esp + 0x20u;  // 0051F92A lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0051F933);  // 0051F92E call 0x0011EB50
    Push(c, c.ebp);  // 0051F933 push ebp
    Push(c, c.ebp);  // 0051F934 push ebp
    Push(c, c.ebp);  // 0051F935 push ebp
    c.ecx = c.esp + 0x28u;  // 0051F936 lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0051F93A push 0xD786B4C
    Push(c, c.ecx);  // 0051F93F push ecx
    W32(c.esp + 0x84u, 0x2u);  // 0051F940 mov dword ptr [esp+0x84], 0x02
    CallAt(c, R32(0x9221C4u), 0x0051F951);  // 0051F94B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0051F951 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0051F954 lea ecx, [esp+0x1C]
    W32(c.esp + 0x28u, c.eax);  // 0051F958 mov [esp+0x28], eax
    W32(c.esp + 0x70u, c.edi);  // 0051F95C mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0051F965);  // 0051F960 call 0x0011D640
    Push(c, 0x801E30u);  // 0051F965 push 0x801E30
    c.ecx = c.esp + 0x20u;  // 0051F96A lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0051F973);  // 0051F96E call 0x0011EB50
    c.eax = R32(c.esp + 0x1Cu);  // 0051F973 mov eax, [esp+0x1C]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x70u, 0x3u);  // 0051F979 mov dword ptr [esp+0x70], 0x03
    if (ua != ub) {  // 0051F981 jz 0x0051F988
        c.eax = c.eax + 0x6u;  // 0051F983 add eax, 0x06
        goto loc_0051F98A;  // 0051F986 jmp 0x0051F98A
    }
    c.eax = 0u;  // 0051F988 xor eax, eax
loc_0051F98A:
    Push(c, 0x1u);  // 0051F98A push 0x01
    Push(c, 0x3F000000u);  // 0051F98C push 0x3F000000
    Push(c, 0x3F000000u);  // 0051F991 push 0x3F000000
    Push(c, 0x5B1AF321u);  // 0051F996 push 0x5B1AF321
    Push(c, c.eax);  // 0051F99B push eax
    CallAt(c, R32(0x922A30u), 0x0051F9A2);  // 0051F99C call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 0051F9A2 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0051F9A5 lea ecx, [esp+0x1C]
    W32(c.esp + 0x34u, c.eax);  // 0051F9A9 mov [esp+0x34], eax
    W32(c.esp + 0x70u, c.edi);  // 0051F9AD mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0051F9B6);  // 0051F9B1 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 0051F9B6 mov ecx, [0x00921DBC]
    if (c.ecx != c.ebp) {  // 0051F9BE jz 0x0051F9C5
        c.ecx = c.ecx + 0x4u;  // 0051F9C0 add ecx, 0x04
        goto loc_0051F9C7;  // 0051F9C3 jmp 0x0051F9C7
    }
    c.ecx = 0u;  // 0051F9C5 xor ecx, ecx
loc_0051F9C7:
    c.edx = R32(c.ecx);  // 0051F9C7 mov edx, [ecx]
    c.eax = 0x5B1AF321u;  // 0051F9C9 mov eax, 0x5B1AF321
    Push(c, c.eax);  // 0051F9CE push eax
    Push(c, c.ecx);  // 0051F9CF push ecx
    c.eax = c.esp;  // 0051F9D0 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0051F9D2 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 0051F9D6 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0051F9DD);  // 0051F9D8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0051F9DD add esp, 0x08
    Push(c, 0x82DDA8u);  // 0051F9E0 push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 0051F9E5 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0051F9EE);  // 0051F9E9 call 0x0011EB50
    c.ebx = 0x4u;  // 0051F9EE mov ebx, 0x04
    Push(c, 0x801E20u);  // 0051F9F3 push 0x801E20
    c.ecx = c.esp + 0x20u;  // 0051F9F8 lea ecx, [esp+0x20]
    W32(c.esp + 0x74u, c.ebx);  // 0051F9FC mov [esp+0x74], ebx
    CallAt(c, 0x0011EB50, 0x0051FA05);  // 0051FA00 call 0x0011EB50
    Push(c, c.ebp);  // 0051FA05 push ebp
    Push(c, c.ebp);  // 0051FA06 push ebp
    c.eax = c.esp + 0x28u;  // 0051FA07 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0051FA0B push eax
    c.ecx = c.esp + 0x28u;  // 0051FA0C lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0051FA10 push ecx
    W8(c.esp + 0x80u, uint8_t(0x5u));  // 0051FA11 mov byte ptr [esp+0x80], 0x05
    CallAt(c, R32(0x9221D0u), 0x0051FA1F);  // 0051FA19 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0051FA1F add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 0051FA22 lea ecx, [esp+0x1C]
    W32(c.esp + 0x18u, c.eax);  // 0051FA26 mov [esp+0x18], eax
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0051FA2A mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0051FA33);  // 0051FA2E call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0051FA33 lea ecx, [esp+0x20]
    W32(c.esp + 0x70u, c.edi);  // 0051FA37 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0051FA40);  // 0051FA3B call 0x0011D640
    Push(c, 0x800910u);  // 0051FA40 push 0x800910
    c.ecx = c.esp + 0x28u;  // 0051FA45 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0051FA4E);  // 0051FA49 call 0x0011EB50
    Push(c, 0x800908u);  // 0051FA4E push 0x800908
    c.ecx = c.esp + 0x20u;  // 0051FA53 lea ecx, [esp+0x20]
    W32(c.esp + 0x74u, 0x6u);  // 0051FA57 mov dword ptr [esp+0x74], 0x06
    CallAt(c, 0x0011EB50, 0x0051FA64);  // 0051FA5F call 0x0011EB50
    SetLow8(c.ebx, 0x7u);  // 0051FA64 mov bl, 0x07
    Push(c, 0x8008F0u);  // 0051FA66 push 0x8008F0
    c.ecx = c.esp + 0x24u;  // 0051FA6B lea ecx, [esp+0x24]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0051FA6F mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011EB50, 0x0051FA78);  // 0051FA73 call 0x0011EB50
    c.edx = R32(c.esp + 0x18u);  // 0051FA78 mov edx, [esp+0x18]
    Push(c, c.edx);  // 0051FA7C push edx
    c.eax = c.esp + 0x54u;  // 0051FA7D lea eax, [esp+0x54]
    Push(c, c.eax);  // 0051FA81 push eax
    W8(c.esp + 0x78u, uint8_t(0x8u));  // 0051FA82 mov byte ptr [esp+0x78], 0x08
    CallAt(c, R32(0x922AF8u), 0x0051FA8D);  // 0051FA87 call [0x00922AF8]
    c.ecx = R32(c.eax);  // 0051FA8D mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 0051FA8F mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 0051FA93 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x20u);  // 0051FA96 mov ecx, [esp+0x20]
    W32(c.esp + 0x44u, c.edx);  // 0051FA9A mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 0051FA9E mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0051FAA1 push ecx
    c.edx = c.esp + 0x68u;  // 0051FAA2 lea edx, [esp+0x68]
    Push(c, c.edx);  // 0051FAA6 push edx
    W32(c.esp + 0x50u, c.eax);  // 0051FAA7 mov [esp+0x50], eax
    CallAt(c, R32(0x922AF0u), 0x0051FAB1);  // 0051FAAB call [0x00922AF0]
    c.ecx = R32(c.eax);  // 0051FAB1 mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 0051FAB3 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 0051FAB7 mov edx, [eax+0x04]
    Push(c, c.ebp);  // 0051FABA push ebp
    W32(c.esp + 0x5Cu, c.edx);  // 0051FABB mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x8u);  // 0051FABF mov eax, [eax+0x08]
    c.ecx = c.esp + 0x4Cu;  // 0051FAC2 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0051FAC6 push ecx
    c.edx = c.esp + 0x5Cu;  // 0051FAC7 lea edx, [esp+0x5C]
    W32(c.esp + 0x64u, c.eax);  // 0051FACB mov [esp+0x64], eax
    Push(c, c.edx);  // 0051FACF push edx
    c.eax = c.esp + 0x40u;  // 0051FAD0 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0051FAD4 push eax
    c.ecx = c.esp + 0x3Cu;  // 0051FAD5 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0051FAD9 push ecx
    c.edx = c.esp + 0x44u;  // 0051FADA lea edx, [esp+0x44]
    Push(c, c.edx);  // 0051FADE push edx
    CallAt(c, R32(0x9222FCu), 0x0051FAE5);  // 0051FADF call [0x009222FC]
    c.ecx = R32(0x921DBCu);  // 0051FAE5 mov ecx, [0x00921DBC]
    W32(c.ecx + 0x898u, c.eax);  // 0051FAEB mov [ecx+0x898], eax
    c.esp = c.esp + 0x28u;  // 0051FAF1 add esp, 0x28
    c.ecx = c.esp + 0x20u;  // 0051FAF4 lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0051FAF8 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0051FB01);  // 0051FAFC call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0051FB01 lea ecx, [esp+0x1C]
    W8(c.esp + 0x70u, uint8_t(0x6u));  // 0051FB05 mov byte ptr [esp+0x70], 0x06
    CallAt(c, 0x0011D640, 0x0051FB0F);  // 0051FB0A call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0051FB0F lea ecx, [esp+0x24]
    W32(c.esp + 0x70u, c.edi);  // 0051FB13 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0051FB1C);  // 0051FB17 call 0x0011D640
    Push(c, c.ebp);  // 0051FB1C push ebp
    CallAt(c, 0x0011E4F0, 0x0051FB22);  // 0051FB1D call 0x0011E4F0
    c.edx = R32(0x921DBCu);  // 0051FB22 mov edx, [0x00921DBC]
    c.esi = R32(c.edx + 0x898u);  // 0051FB28 mov esi, [edx+0x898]
    Push(c, 0xCu);  // 0051FB2E push 0x0C
    CallAt(c, R32(0x922928u), 0x0051FB36);  // 0051FB30 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 0051FB36 add esp, 0x08
    if (c.eax != c.ebp) {  // 0051FB3B jz 0x0051FB4F
        W32(c.eax, 0x7F5BA0u);  // 0051FB3D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x153ED0u);  // 0051FB43 mov dword ptr [eax+0x04], 0x153ED0
        W32(c.eax + 0x8u, c.esi);  // 0051FB4A mov [eax+0x08], esi
        goto loc_0051FB51;  // 0051FB4D jmp 0x0051FB51
    }
    c.eax = 0u;  // 0051FB4F xor eax, eax
loc_0051FB51:
    Push(c, c.ebp);  // 0051FB51 push ebp
    Push(c, c.eax);  // 0051FB52 push eax
    Push(c, c.esi);  // 0051FB53 push esi
    Push(c, c.ebp);  // 0051FB54 push ebp
    Push(c, c.ebp);  // 0051FB55 push ebp
    Push(c, c.ebp);  // 0051FB56 push ebp
    CallAt(c, R32(0x92216Cu), 0x0051FB5D);  // 0051FB57 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 0051FB5D mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x880u);  // 0051FB62 mov eax, [eax+0x880]
    Push(c, c.eax);  // 0051FB68 push eax
    CallAt(c, 0x0011DB20, 0x0051FB6E);  // 0051FB69 call 0x0011DB20
    c.esi = c.eax;  // 0051FB6E mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 0051FB70 add esp, 0x1C
    if (c.esi == c.ebp) {  // 0051FB75 jnz 0x0051FB7C
        c.esi = 0x922E94u;  // 0051FB77 mov esi, 0x922E94
    }
    Push(c, 0x65A4B507u);  // 0051FB7C push 0x65A4B507
    c.ecx = c.esi;  // 0051FB81 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0051FB88);  // 0051FB83 call 0x0011DB70
    if (c.eax == c.ebp) {  // 0051FB8A jnz 0x0051FB9E
        c.eax = R32(0x922EB4u);  // 0051FB8C mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0051FB91 push eax
        Push(c, 0x65A4B507u);  // 0051FB92 push 0x65A4B507
        c.ecx = c.esi;  // 0051FB97 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0051FB9E);  // 0051FB99 call 0x0011EA10
    }
    W32(c.eax, 0xB1319281u);  // 0051FB9E mov dword ptr [eax], 0xB1319281
    c.ecx = R32(0x921DBCu);  // 0051FBA4 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x898u);  // 0051FBAA mov eax, [ecx+0x898]
    Push(c, c.eax);  // 0051FBB0 push eax
    CallAt(c, 0x0011DB20, 0x0051FBB6);  // 0051FBB1 call 0x0011DB20
    c.esi = c.eax;  // 0051FBB6 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0051FBB8 add esp, 0x04
    if (c.esi == c.ebp) {  // 0051FBBD jnz 0x0051FBC4
        c.esi = 0x922E94u;  // 0051FBBF mov esi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 0051FBC4 push 0xF895A04C
    c.ecx = c.esi;  // 0051FBC9 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0051FBD0);  // 0051FBCB call 0x0011DB70
    if (c.eax == c.ebp) {  // 0051FBD2 jnz 0x0051FBE6
        c.eax = R32(0x922EB4u);  // 0051FBD4 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0051FBD9 push eax
        Push(c, 0xF895A04Cu);  // 0051FBDA push 0xF895A04C
        c.ecx = c.esi;  // 0051FBDF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0051FBE6);  // 0051FBE1 call 0x0011EA10
    }
    Push(c, c.ecx);  // 0051FBE6 push ecx
    c.ecx = c.esp;  // 0051FBE7 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0051FBE9 mov [esp+0x28], esp
    Push(c, 0x7F5C28u);  // 0051FBED push 0x7F5C28
    W32(c.eax, 0x351DE5u);  // 0051FBF2 mov dword ptr [eax], 0x351DE5
    CallAt(c, 0x0011EB50, 0x0051FBFD);  // 0051FBF8 call 0x0011EB50
    c.edx = R32(0x921DBCu);  // 0051FBFD mov edx, [0x00921DBC]
    Push(c, c.ecx);  // 0051FC03 push ecx
    c.ecx = R32(c.edx + 0x898u);  // 0051FC04 mov ecx, [edx+0x898]
    c.eax = c.esp;  // 0051FC0A mov eax, esp
    W32(c.eax, c.ecx);  // 0051FC0C mov [eax], ecx
    c.edx = R32(0x921DBCu);  // 0051FC0E mov edx, [0x00921DBC]
    W32(c.esp + 0x2Cu, c.esp);  // 0051FC14 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 0051FC18 push ecx
    c.ecx = R32(c.edx + 0x880u);  // 0051FC19 mov ecx, [edx+0x880]
    c.eax = c.esp;  // 0051FC1F mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0051FC21 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 0051FC25 mov [eax], ecx
    CallAt(c, 0x004EB0E0, 0x0051FC2C);  // 0051FC27 call 0x004EB0E0
    c.esp = c.esp + 0xCu;  // 0051FC2C add esp, 0x0C
    Push(c, 0x7F5C28u);  // 0051FC2F push 0x7F5C28
    c.ecx = c.esp + 0x28u;  // 0051FC34 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0051FC3D);  // 0051FC38 call 0x0011EB50
    c.edx = c.esp + 0x13u;  // 0051FC3D lea edx, [esp+0x13]
    Push(c, c.edx);  // 0051FC41 push edx
    Push(c, c.eax);  // 0051FC42 push eax
    c.eax = R32(0x921DBCu);  // 0051FC43 mov eax, [0x00921DBC]
    c.edx = R32(c.eax + 0x880u);  // 0051FC48 mov edx, [eax+0x880]
    c.ecx = c.eax + 0x898u;  // 0051FC4E lea ecx, [eax+0x898]
    Push(c, c.ecx);  // 0051FC54 push ecx
    Push(c, c.ecx);  // 0051FC55 push ecx
    c.ecx = c.esp;  // 0051FC56 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0051FC58 mov [esp+0x30], esp
    Push(c, 0x51CD30u);  // 0051FC5C push 0x51CD30
    Push(c, c.ebp);  // 0051FC61 push ebp
    Push(c, c.ebp);  // 0051FC62 push ebp
    Push(c, c.ebp);  // 0051FC63 push ebp
    Push(c, c.ebp);  // 0051FC64 push ebp
    W32(c.esp + 0x94u, 0x9u);  // 0051FC65 mov dword ptr [esp+0x94], 0x09
    W8(c.esp + 0x37u, uint8_t(0x0u));  // 0051FC70 mov byte ptr [esp+0x37], 0x00
    W32(c.ecx, c.edx);  // 0051FC75 mov [ecx], edx
    CallAt(c, 0x0052C9B0, 0x0051FC7C);  // 0051FC77 call 0x0052C9B0
    c.esp = c.esp + 0x24u;  // 0051FC7C add esp, 0x24
    c.ecx = c.esp + 0x24u;  // 0051FC7F lea ecx, [esp+0x24]
    W32(c.esp + 0x70u, c.edi);  // 0051FC83 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0051FC8C);  // 0051FC87 call 0x0011D640
    Push(c, 0x801E0Cu);  // 0051FC8C push 0x801E0C
    c.ecx = c.esp + 0x28u;  // 0051FC91 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0051FC9A);  // 0051FC95 call 0x0011EB50
    c.eax = R32(0x921DBCu);  // 0051FC9A mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x898u);  // 0051FC9F mov eax, [eax+0x898]
    Push(c, c.ebp);  // 0051FCA5 push ebp
    Push(c, c.ebp);  // 0051FCA6 push ebp
    Push(c, 0x1D5195F3u);  // 0051FCA7 push 0x1D5195F3
    c.ecx = c.esp + 0x30u;  // 0051FCAC lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0051FCB0 push ecx
    Push(c, c.eax);  // 0051FCB1 push eax
    W32(c.esp + 0x84u, 0xAu);  // 0051FCB2 mov dword ptr [esp+0x84], 0x0A
    CallAt(c, R32(0x9221E4u), 0x0051FCC3);  // 0051FCBD call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0051FCC3 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 0051FCC6 lea ecx, [esp+0x24]
    c.esi = c.eax;  // 0051FCCA mov esi, eax
    W32(c.esp + 0x70u, c.edi);  // 0051FCCC mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0051FCD5);  // 0051FCD0 call 0x0011D640
    c.edx = R32(0x921DBCu);  // 0051FCD5 mov edx, [0x00921DBC]
    c.eax = 0x1D5195F3u;  // 0051FCDB mov eax, 0x1D5195F3
    Push(c, c.eax);  // 0051FCE0 push eax
    Push(c, c.ecx);  // 0051FCE1 push ecx
    c.ecx = R32(c.edx + 0x898u);  // 0051FCE2 mov ecx, [edx+0x898]
    c.eax = c.esp;  // 0051FCE8 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0051FCEA mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 0051FCEE mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0051FCF5);  // 0051FCF0 call 0x0011E570
    c.edx = R32(0x921DBCu);  // 0051FCF5 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x898u);  // 0051FCFB mov eax, [edx+0x898]
    c.ecx = c.esp + 0x20u;  // 0051FD01 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0051FD05 push ecx
    Push(c, c.eax);  // 0051FD06 push eax
    CallAt(c, R32(0x92287Cu), 0x0051FD0D);  // 0051FD07 call [0x0092287C]
    Push(c, 0x3F800000u);  // 0051FD0D push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0051FD17);  // 0051FD12 call 0x0011E4F0
    c.edx = R32(0x921DBCu);  // 0051FD17 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x898u);  // 0051FD1D mov eax, [edx+0x898]
    Push(c, c.eax);  // 0051FD23 push eax
    CallAt(c, R32(0x922880u), 0x0051FD2A);  // 0051FD24 call [0x00922880]
    Push(c, c.esi);  // 0051FD2A push esi
    CallAt(c, R32(0x9221ECu), 0x0051FD31);  // 0051FD2B call [0x009221EC]
    c.eax = R32(0x921DBCu);  // 0051FD31 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x1Cu;  // 0051FD36 add esp, 0x1C
    if (c.eax != c.ebp) {  // 0051FD3B jz 0x0051FD42
        c.eax = c.eax + 0x4u;  // 0051FD3D add eax, 0x04
        goto loc_0051FD44;  // 0051FD40 jmp 0x0051FD44
    }
    c.eax = 0u;  // 0051FD42 xor eax, eax
loc_0051FD44:
    c.esi = R32(c.eax);  // 0051FD44 mov esi, [eax]
    Push(c, 0x14u);  // 0051FD46 push 0x14
    CallAt(c, R32(0x922928u), 0x0051FD4E);  // 0051FD48 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0051FD4E add esp, 0x04
    if (c.eax != c.ebp) {  // 0051FD53 jz 0x0051FD75
        W32(c.eax, 0x7FFC08u);  // 0051FD55 mov dword ptr [eax], 0x7FFC08
        W32(c.eax + 0x4u, 0x4F28D0u);  // 0051FD5B mov dword ptr [eax+0x04], 0x4F28D0
        W32(c.eax + 0x8u, c.esi);  // 0051FD62 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x8u);  // 0051FD65 mov dword ptr [eax+0x0C], 0x08
        W32(c.eax + 0x10u, 0xA2A7881Cu);  // 0051FD6C mov dword ptr [eax+0x10], 0xA2A7881C
        goto loc_0051FD77;  // 0051FD73 jmp 0x0051FD77
    }
    c.eax = 0u;  // 0051FD75 xor eax, eax
loc_0051FD77:
    Push(c, c.ebp);  // 0051FD77 push ebp
    Push(c, c.eax);  // 0051FD78 push eax
    Push(c, c.esi);  // 0051FD79 push esi
    Push(c, c.ebp);  // 0051FD7A push ebp
    Push(c, c.ebp);  // 0051FD7B push ebp
    Push(c, c.ebp);  // 0051FD7C push ebp
    CallAt(c, R32(0x92216Cu), 0x0051FD83);  // 0051FD7D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0051FD83 add esp, 0x18
    Push(c, 0x82DDA8u);  // 0051FD86 push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 0051FD8B lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0051FD94);  // 0051FD8F call 0x0011EB50
    c.ebx = 0xBu;  // 0051FD94 mov ebx, 0x0B
    Push(c, 0x801DF4u);  // 0051FD99 push 0x801DF4
    c.ecx = c.esp + 0x28u;  // 0051FD9E lea ecx, [esp+0x28]
    W32(c.esp + 0x74u, c.ebx);  // 0051FDA2 mov [esp+0x74], ebx
    CallAt(c, 0x0011EB50, 0x0051FDAB);  // 0051FDA6 call 0x0011EB50
    Push(c, c.ebp);  // 0051FDAB push ebp
    Push(c, c.ebp);  // 0051FDAC push ebp
    c.eax = c.esp + 0x28u;  // 0051FDAD lea eax, [esp+0x28]
    Push(c, c.eax);  // 0051FDB1 push eax
    c.ecx = c.esp + 0x30u;  // 0051FDB2 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0051FDB6 push ecx
    W8(c.esp + 0x80u, uint8_t(0xCu));  // 0051FDB7 mov byte ptr [esp+0x80], 0x0C
    CallAt(c, R32(0x9221CCu), 0x0051FDC5);  // 0051FDBF call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0051FDC5 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.eax);  // 0051FDCA mov [esp+0x14], eax
    if (ua == ub) {  // 0051FDCE jnz 0x0051FDD4
        W32(c.esp + 0x14u, c.ebp);  // 0051FDD0 mov [esp+0x14], ebp
    }
    c.ecx = c.esp + 0x24u;  // 0051FDD4 lea ecx, [esp+0x24]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0051FDD8 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0051FDE1);  // 0051FDDC call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0051FDE1 lea ecx, [esp+0x20]
    W32(c.esp + 0x70u, c.edi);  // 0051FDE5 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0051FDEE);  // 0051FDE9 call 0x0011D640
    c.edx = R32(0x921DBCu);  // 0051FDEE mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x840u);  // 0051FDF4 mov eax, [edx+0x840]
    Push(c, 0x3F800000u);  // 0051FDFA push 0x3F800000
    Push(c, c.eax);  // 0051FDFF push eax
    CallAt(c, R32(0x922DF4u), 0x0051FE06);  // 0051FE00 call [0x00922DF4]
    c.ecx = R32(c.esp + 0x1Cu);  // 0051FE06 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0051FE0A push ecx
    c.edx = c.esp + 0x30u;  // 0051FE0B lea edx, [esp+0x30]
    Push(c, c.edx);  // 0051FE0F push edx
    CallAt(c, 0x0018B1E0, 0x0051FE15);  // 0051FE10 call 0x0018B1E0
    LoadSS(c, 0, R32(0x83EB20u));  // 0051FE15 movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax, c.xmm[0].u[0]);  // 0051FE1D movss [eax], xmm0
    c.eax = R32(0x921DBCu);  // 0051FE21 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x840u);  // 0051FE26 mov eax, [eax+0x840]
    c.ecx = c.esp + 0x24u;  // 0051FE2C lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0051FE30 push ecx
    Push(c, c.eax);  // 0051FE31 push eax
    CallAt(c, R32(0x922688u), 0x0051FE38);  // 0051FE32 call [0x00922688]
    c.esp = c.esp + 0x18u;  // 0051FE38 add esp, 0x18
    Push(c, 0x82DDA8u);  // 0051FE3B push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 0051FE40 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0051FE49);  // 0051FE44 call 0x0011EB50
    c.ebx = 0xDu;  // 0051FE49 mov ebx, 0x0D
    Push(c, 0x801DDCu);  // 0051FE4E push 0x801DDC
    c.ecx = c.esp + 0x28u;  // 0051FE53 lea ecx, [esp+0x28]
    W32(c.esp + 0x74u, c.ebx);  // 0051FE57 mov [esp+0x74], ebx
    CallAt(c, 0x0011EB50, 0x0051FE60);  // 0051FE5B call 0x0011EB50
    Push(c, c.ebp);  // 0051FE60 push ebp
    Push(c, c.ebp);  // 0051FE61 push ebp
    c.edx = c.esp + 0x28u;  // 0051FE62 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0051FE66 push edx
    c.eax = c.esp + 0x30u;  // 0051FE67 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0051FE6B push eax
    W8(c.esp + 0x80u, uint8_t(0xEu));  // 0051FE6C mov byte ptr [esp+0x80], 0x0E
    CallAt(c, R32(0x9221CCu), 0x0051FE7A);  // 0051FE74 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0051FE7A add esp, 0x10
    if (c.eax == c.edi) c.eax = c.ebp;  // 0051FE7F cmovz eax, ebp (flags of 0051FE7D cmp eax, edi)
    c.ecx = c.esp + 0x24u;  // 0051FE82 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, c.eax);  // 0051FE86 mov [esp+0x14], eax
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0051FE8A mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0051FE93);  // 0051FE8E call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0051FE93 lea ecx, [esp+0x20]
    W32(c.esp + 0x70u, c.edi);  // 0051FE97 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0051FEA0);  // 0051FE9B call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 0051FEA0 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 0051FEA6 mov edx, [ecx+0x974]
    Push(c, 0x3F800000u);  // 0051FEAC push 0x3F800000
    Push(c, c.edx);  // 0051FEB1 push edx
    CallAt(c, R32(0x922DF4u), 0x0051FEB8);  // 0051FEB2 call [0x00922DF4]
    c.eax = R32(c.esp + 0x1Cu);  // 0051FEB8 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 0051FEBC push eax
    c.ecx = c.esp + 0x30u;  // 0051FEBD lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0051FEC1 push ecx
    CallAt(c, 0x0018B1E0, 0x0051FEC7);  // 0051FEC2 call 0x0018B1E0
    LoadSS(c, 0, R32(0x83EB20u));  // 0051FEC7 movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax, c.xmm[0].u[0]);  // 0051FECF movss [eax], xmm0
    c.edx = R32(0x921DBCu);  // 0051FED3 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x974u);  // 0051FED9 mov eax, [edx+0x974]
    c.ecx = c.esp + 0x24u;  // 0051FEDF lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0051FEE3 push ecx
    Push(c, c.eax);  // 0051FEE4 push eax
    CallAt(c, R32(0x922688u), 0x0051FEEB);  // 0051FEE5 call [0x00922688]
    c.eax = R32(0x921DBCu);  // 0051FEEB mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0051FEF0 add esp, 0x18
    if (c.eax != c.ebp) {  // 0051FEF5 jz 0x0051FEFC
        c.eax = c.eax + 0x4u;  // 0051FEF7 add eax, 0x04
        goto loc_0051FEFE;  // 0051FEFA jmp 0x0051FEFE
    }
    c.eax = 0u;  // 0051FEFC xor eax, eax
loc_0051FEFE:
    c.esi = R32(c.eax);  // 0051FEFE mov esi, [eax]
    Push(c, 0xCu);  // 0051FF00 push 0x0C
    CallAt(c, R32(0x922928u), 0x0051FF08);  // 0051FF02 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0051FF08 add esp, 0x04
    if (c.eax != c.ebp) {  // 0051FF0D jz 0x0051FF21
        W32(c.eax, 0x7F5BA0u);  // 0051FF0F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EAFC0u);  // 0051FF15 mov dword ptr [eax+0x04], 0x4EAFC0
        W32(c.eax + 0x8u, c.esi);  // 0051FF1C mov [eax+0x08], esi
        goto loc_0051FF23;  // 0051FF1F jmp 0x0051FF23
    }
    c.eax = 0u;  // 0051FF21 xor eax, eax
loc_0051FF23:
    Push(c, c.ebp);  // 0051FF23 push ebp
    Push(c, c.eax);  // 0051FF24 push eax
    Push(c, c.esi);  // 0051FF25 push esi
    Push(c, c.ebp);  // 0051FF26 push ebp
    Push(c, c.ebp);  // 0051FF27 push ebp
    Push(c, c.ebp);  // 0051FF28 push ebp
    CallAt(c, R32(0x92216Cu), 0x0051FF2F);  // 0051FF29 call [0x0092216C]
    c.edx = R32(0x921DBCu);  // 0051FF2F mov edx, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0051FF35 add esp, 0x18
    c.eax = 0x485DE552u;  // 0051FF38 mov eax, 0x485DE552
    Push(c, c.eax);  // 0051FF3D push eax
    Push(c, c.ecx);  // 0051FF3E push ecx
    c.ecx = R32(c.edx + 0x898u);  // 0051FF3F mov ecx, [edx+0x898]
    c.eax = c.esp;  // 0051FF45 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0051FF47 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 0051FF4B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0051FF52);  // 0051FF4D call 0x0011E570
    c.edx = R32(0x921DBCu);  // 0051FF52 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x898u);  // 0051FF58 mov eax, [edx+0x898]
    Push(c, c.eax);  // 0051FF5E push eax
    CallAt(c, R32(0x9224C8u), 0x0051FF65);  // 0051FF5F call [0x009224C8]
    c.esp = c.esp + 0xCu;  // 0051FF65 add esp, 0x0C
    Push(c, 0x801DD0u);  // 0051FF68 push 0x801DD0
    c.ecx = c.esp + 0x28u;  // 0051FF6D lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0051FF76);  // 0051FF71 call 0x0011EB50
    c.esi = R32(c.esp + 0x30u);  // 0051FF76 mov esi, [esp+0x30]
    Push(c, c.ebp);  // 0051FF7A push ebp
    Push(c, c.ebp);  // 0051FF7B push ebp
    Push(c, 0xAC6B7235u);  // 0051FF7C push 0xAC6B7235
    c.eax = c.esp + 0x30u;  // 0051FF81 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0051FF85 push eax
    Push(c, c.esi);  // 0051FF86 push esi
    W32(c.esp + 0x84u, 0xFu);  // 0051FF87 mov dword ptr [esp+0x84], 0x0F
    CallAt(c, R32(0x9221E4u), 0x0051FF98);  // 0051FF92 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0051FF98 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 0051FF9B lea ecx, [esp+0x24]
    c.ebx = c.eax;  // 0051FF9F mov ebx, eax
    W32(c.esp + 0x70u, c.edi);  // 0051FFA1 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0051FFAA);  // 0051FFA5 call 0x0011D640
    c.eax = 0xAC6B7235u;  // 0051FFAA mov eax, 0xAC6B7235
    Push(c, c.eax);  // 0051FFAF push eax
    Push(c, c.ecx);  // 0051FFB0 push ecx
    c.eax = c.esp;  // 0051FFB1 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0051FFB3 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 0051FFB7 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0051FFBE);  // 0051FFB9 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0051FFBE add esp, 0x08
    Push(c, 0x801DC4u);  // 0051FFC1 push 0x801DC4
    c.ecx = c.esp + 0x28u;  // 0051FFC6 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0051FFCF);  // 0051FFCA call 0x0011EB50
    c.edx = R32(c.esp + 0x28u);  // 0051FFCF mov edx, [esp+0x28]
    Push(c, c.ebp);  // 0051FFD3 push ebp
    Push(c, c.ebp);  // 0051FFD4 push ebp
    Push(c, 0xAC6B7236u);  // 0051FFD5 push 0xAC6B7236
    c.ecx = c.esp + 0x30u;  // 0051FFDA lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0051FFDE push ecx
    Push(c, c.edx);  // 0051FFDF push edx
    W32(c.esp + 0x84u, 0x10u);  // 0051FFE0 mov dword ptr [esp+0x84], 0x10
    CallAt(c, R32(0x9221E4u), 0x0051FFF1);  // 0051FFEB call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0051FFF1 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 0051FFF4 lea ecx, [esp+0x24]
    c.ebp = c.eax;  // 0051FFF8 mov ebp, eax
    W32(c.esp + 0x70u, c.edi);  // 0051FFFA mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x00520003);  // 0051FFFE call 0x0011D640
    c.eax = 0xAC6B7236u;  // 00520003 mov eax, 0xAC6B7236
    Push(c, c.eax);  // 00520008 push eax
    Push(c, c.ecx);  // 00520009 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 0052000A mov ecx, [esp+0x30]
    c.eax = c.esp;  // 0052000E mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00520010 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 00520014 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0052001B);  // 00520016 call 0x0011E570
    c.edx = R32(0x921DBCu);  // 0052001B mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x898u);  // 00520021 mov eax, [edx+0x898]
    Push(c, c.eax);  // 00520027 push eax
    CallAt(c, 0x0011DB20, 0x0052002D);  // 00520028 call 0x0011DB20
    c.esi = c.eax;  // 0052002D mov esi, eax
    c.esp = c.esp + 0xCu;  // 0052002F add esp, 0x0C
    if (c.esi == 0) {  // 00520034 jnz 0x0052003B
        c.esi = 0x922E94u;  // 00520036 mov esi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 0052003B push 0xF895A04C
    c.ecx = c.esi;  // 00520040 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00520047);  // 00520042 call 0x0011DB70
    if (c.eax == 0) {  // 00520049 jnz 0x0052005D
        c.eax = R32(0x922EB4u);  // 0052004B mov eax, [0x00922EB4]
        Push(c, c.eax);  // 00520050 push eax
        Push(c, 0xF895A04Cu);  // 00520051 push 0xF895A04C
        c.ecx = c.esi;  // 00520056 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0052005D);  // 00520058 call 0x0011EA10
    }
    W32(c.eax, 0x351DE5u);  // 0052005D mov dword ptr [eax], 0x351DE5
    c.eax = R32(0x921DBCu);  // 00520063 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 0052006A jz 0x00520071
        c.eax = c.eax + 0x4u;  // 0052006C add eax, 0x04
        goto loc_00520073;  // 0052006F jmp 0x00520073
    }
    c.eax = 0u;  // 00520071 xor eax, eax
loc_00520073:
    c.esi = R32(c.eax);  // 00520073 mov esi, [eax]
    Push(c, 0xCu);  // 00520075 push 0x0C
    CallAt(c, R32(0x922928u), 0x0052007D);  // 00520077 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052007D add esp, 0x04
    if (c.eax != 0) {  // 00520082 jz 0x00520096
        W32(c.eax, 0x7F5BA0u);  // 00520084 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F2900u);  // 0052008A mov dword ptr [eax+0x04], 0x4F2900
        W32(c.eax + 0x8u, c.esi);  // 00520091 mov [eax+0x08], esi
        goto loc_00520098;  // 00520094 jmp 0x00520098
    }
    c.eax = 0u;  // 00520096 xor eax, eax
loc_00520098:
    Push(c, 0x0u);  // 00520098 push 0x00
    Push(c, c.eax);  // 0052009A push eax
    Push(c, c.esi);  // 0052009B push esi
    Push(c, 0x0u);  // 0052009C push 0x00
    Push(c, 0x0u);  // 0052009E push 0x00
    Push(c, 0x0u);  // 005200A0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005200A8);  // 005200A2 call [0x0092216C]
    c.ecx = R32(0x921DBCu);  // 005200A8 mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 005200AE add esp, 0x18
    if (c.ecx != 0) {  // 005200B3 jz 0x005200BA
        c.ecx = c.ecx + 0x4u;  // 005200B5 add ecx, 0x04
        goto loc_005200BC;  // 005200B8 jmp 0x005200BC
    }
    c.ecx = 0u;  // 005200BA xor ecx, ecx
loc_005200BC:
    c.eax = 0x39333578u;  // 005200BC mov eax, 0x39333578
    Push(c, c.eax);  // 005200C1 push eax
    Push(c, c.ecx);  // 005200C2 push ecx
    c.ecx = R32(c.ecx);  // 005200C3 mov ecx, [ecx]
    c.eax = c.esp;  // 005200C5 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 005200C7 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 005200CB mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005200D2);  // 005200CD call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005200D2 add esp, 0x08
    Push(c, 0x83D3C0u);  // 005200D5 push 0x83D3C0
    c.ecx = c.esp + 0x2Cu;  // 005200DA lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x005200E3);  // 005200DE call 0x0011EB50
    c.esi = R32(0x921DBCu);  // 005200E3 mov esi, [0x00921DBC]
    Push(c, c.ecx);  // 005200E9 push ecx
    c.edx = c.esp + 0x2Cu;  // 005200EA lea edx, [esp+0x2C]
    c.ecx = c.esp;  // 005200EE mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 005200F0 mov [esp+0x34], esp
    Push(c, c.edx);  // 005200F4 push edx
    W32(c.esp + 0x78u, 0x11u);  // 005200F5 mov dword ptr [esp+0x78], 0x11
    c.esi = c.esi + 0x840u;  // 005200FD add esi, 0x840
    CallAt(c, 0x0011D5E0, 0x00520108);  // 00520103 call 0x0011D5E0
    c.eax = R32(c.esi);  // 00520108 mov eax, [esi]
    Push(c, c.eax);  // 0052010A push eax
    CallAt(c, R32(0x922C44u), 0x00520111);  // 0052010B call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00520111 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 00520114 lea ecx, [esp+0x28]
    W32(c.esp + 0x70u, c.edi);  // 00520118 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x00520121);  // 0052011C call 0x0011D640
    Push(c, 0x7F96D8u);  // 00520121 push 0x7F96D8
    c.ecx = c.esp + 0x2Cu;  // 00520126 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0052012F);  // 0052012A call 0x0011EB50
    c.esi = R32(0x921DBCu);  // 0052012F mov esi, [0x00921DBC]
    Push(c, c.ecx);  // 00520135 push ecx
    c.edx = c.esp + 0x2Cu;  // 00520136 lea edx, [esp+0x2C]
    c.ecx = c.esp;  // 0052013A mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0052013C mov [esp+0x34], esp
    Push(c, c.edx);  // 00520140 push edx
    W32(c.esp + 0x78u, 0x12u);  // 00520141 mov dword ptr [esp+0x78], 0x12
    c.esi = c.esi + 0x880u;  // 00520149 add esi, 0x880
    CallAt(c, 0x0011D5E0, 0x00520154);  // 0052014F call 0x0011D5E0
    c.eax = R32(c.esi);  // 00520154 mov eax, [esi]
    Push(c, c.eax);  // 00520156 push eax
    CallAt(c, R32(0x922C44u), 0x0052015D);  // 00520157 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0052015D add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 00520160 lea ecx, [esp+0x28]
    W32(c.esp + 0x70u, c.edi);  // 00520164 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0052016D);  // 00520168 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 0052016D mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x898u);  // 00520173 mov eax, [ecx+0x898]
    Push(c, 0xD3832135u);  // 00520179 push 0xD3832135
    Push(c, c.eax);  // 0052017E push eax
    CallAt(c, R32(0x9221A4u), 0x00520185);  // 0052017F call [0x009221A4]
    c.edx = R32(0x921DBCu);  // 00520185 mov edx, [0x00921DBC]
    c.esi = R32(c.edx + 0x880u);  // 0052018B mov esi, [edx+0x880]
    Push(c, 0xCu);  // 00520191 push 0x0C
    CallAt(c, R32(0x922928u), 0x00520199);  // 00520193 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00520199 add esp, 0x0C
    if (c.eax != 0) {  // 0052019E jz 0x005201B2
        W32(c.eax, 0x7F5BA0u);  // 005201A0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F2830u);  // 005201A6 mov dword ptr [eax+0x04], 0x4F2830
        W32(c.eax + 0x8u, c.esi);  // 005201AD mov [eax+0x08], esi
        goto loc_005201B4;  // 005201B0 jmp 0x005201B4
    }
    c.eax = 0u;  // 005201B2 xor eax, eax
loc_005201B4:
    Push(c, 0x0u);  // 005201B4 push 0x00
    Push(c, c.eax);  // 005201B6 push eax
    Push(c, c.esi);  // 005201B7 push esi
    Push(c, 0x0u);  // 005201B8 push 0x00
    Push(c, 0x0u);  // 005201BA push 0x00
    Push(c, 0x0u);  // 005201BC push 0x00
    CallAt(c, R32(0x92216Cu), 0x005201C4);  // 005201BE call [0x0092216C]
    Push(c, c.ebx);  // 005201C4 push ebx
    CallAt(c, R32(0x9221ECu), 0x005201CB);  // 005201C5 call [0x009221EC]
    Push(c, c.ebp);  // 005201CB push ebp
    CallAt(c, R32(0x9221ECu), 0x005201D2);  // 005201CC call [0x009221EC]
    c.eax = R32(c.esp + 0x54u);  // 005201D2 mov eax, [esp+0x54]
    Push(c, 0x0u);  // 005201D6 push 0x00
    Push(c, 0xF95C2FCFu);  // 005201D8 push 0xF95C2FCF
    Push(c, c.eax);  // 005201DD push eax
    CallAt(c, R32(0x922A34u), 0x005201E4);  // 005201DE call [0x00922A34]
    c.eax = R32(0x921DBCu);  // 005201E4 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x2Cu;  // 005201E9 add esp, 0x2C
    if (c.eax != 0) {  // 005201EE jz 0x005201F5
        c.ecx = c.eax + 0x4u;  // 005201F0 lea ecx, [eax+0x04]
        goto loc_005201F7;  // 005201F3 jmp 0x005201F7
    }
    c.ecx = 0u;  // 005201F5 xor ecx, ecx
loc_005201F7:
    c.eax = 0xF95C2FCFu;  // 005201F7 mov eax, 0xF95C2FCF
    Push(c, c.eax);  // 005201FC push eax
    Push(c, c.ecx);  // 005201FD push ecx
    c.ecx = R32(c.ecx);  // 005201FE mov ecx, [ecx]
    c.eax = c.esp;  // 00520200 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00520202 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 00520206 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0052020D);  // 00520208 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0052020D add esp, 0x08
    Push(c, 0x82BC3Cu);  // 00520210 push 0x82BC3C
    c.ecx = c.esp + 0x30u;  // 00520215 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0052021E);  // 00520219 call 0x0011EB50
    c.edx = c.esp + 0x2Cu;  // 0052021E lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00520222 push edx
    W32(c.esp + 0x74u, 0x13u);  // 00520223 mov dword ptr [esp+0x74], 0x13
    CallAt(c, R32(0x922434u), 0x00520231);  // 0052022B call [0x00922434]
    c.esp = c.esp + 0x4u;  // 00520231 add esp, 0x04
    c.ecx = c.esp + 0x2Cu;  // 00520234 lea ecx, [esp+0x2C]
    W32(c.esp + 0x70u, c.edi);  // 00520238 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x00520241);  // 0052023C call 0x0011D640
    c.ecx = R32(c.esp + 0x68u);  // 00520241 mov ecx, [esp+0x68]
    c.edi = Pop(c);  // 00520245 pop edi
    c.esi = Pop(c);  // 00520246 pop esi
    c.ebp = Pop(c);  // 00520247 pop ebp
    W32(c.fs_base, c.ecx);  // 00520248 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0052024F pop ebx
    c.esp = c.esp + 0x64u;  // 00520250 add esp, 0x64
    return Ret(c);  // 00520253 ret
}

// BroLvl_kasserine_pass_Event9Lines_WaitLoop_5211B0 (005211B0): the texts targetname, KPA_E09L07_KEL_HereTheyCo, KPA_E09L06_DEN_Yeeeehaaaa; calls ScrField_FD2768EA_IsSet_KASSPASS, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, DynArray_ReserveIntNeg1_PROLOGUE, ScrHandle_GetString2AE8, ScriptString_Release, ScriptString_FromText, Scr_Wait, ScrHandle_GetString2B10, Scr_HashScriptString, Scr_WaitTill, ScrValue_InitFromArg, Anim_GetFloat_807116C4, BroLvl_kasserine_pass_WaitTill_4EDF30, BroLvl_kasspass_Iface428AtEntOrigin, BroLvl_kasserine_pass_Scr_CallThread_ent_hash_hash_hash_KASSPASS_WaitFrames_52C8A0, ScrField_0B74E4E8_KASSPASS, BroLvl_prologue_DynArray_At_Resize, Scr_StartThread_ent_ent_PROLOGUE, ScrField_drive_state_KASSPASS, ScriptString_FromRep, BroLvl_prologue_DynArrayIntNeg1_At, Anim_HasFloat_807116C4, Scr_StartThread_ent_i_f_f_f_f_i_i_i_KASSPASS, BroLvl_kasserine_pass_RunOn_4FBB80, ScrField_Default_70C2E5BB, Scr_AddThreadImport, Scr_Free; the script interface's 0x922188, 0x9221D0, 0x922888, 0x9221A4, 0x922928, 0x922170; a loop; an SEH frame
void BroLvl_kasserine_pass_Event9Lines_WaitLoop_5211B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005211B0 push 0xFFFFFFFF
    Push(c, 0x348944u);  // 005211B2 push 0x348944
    c.eax = R32(c.fs_base);  // 005211B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005211BD push eax
    W32(c.fs_base, c.esp);  // 005211BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x68u;  // 005211C5 sub esp, 0x68
    Push(c, c.ebx);  // 005211C8 push ebx
    Push(c, c.ebp);  // 005211C9 push ebp
    c.ebp = R32(c.esp + 0x80u);  // 005211CA mov ebp, [esp+0x80]
    Push(c, c.esi);  // 005211D1 push esi
    Push(c, c.edi);  // 005211D2 push edi
    Push(c, 0xA44F8D6Bu);  // 005211D3 push 0xA44F8D6B
    Push(c, c.ebp);  // 005211D8 push ebp
    CallAt(c, R32(0x922188u), 0x005211DF);  // 005211D9 call [0x00922188]
    c.esp = c.esp + 0x4u;  // 005211DF add esp, 0x04
    c.eax = c.esp;  // 005211E2 mov eax, esp
    c.esi = c.esp + 0x17u;  // 005211E4 lea esi, [esp+0x17]
    W32(c.esp + 0x5Cu, c.esp);  // 005211E8 mov [esp+0x5C], esp
    W32(c.eax, c.ebp);  // 005211EC mov [eax], ebp
    CallAt(c, 0x004F3120, 0x005211F3);  // 005211EE call 0x004F3120
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 005211F3 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 005211F5 add esp, 0x04
    c.edi = 0u;  // 005211F8 xor edi, edi
    if ((c.eax & 0xFF) == 0) goto loc_00521B74;  // 005211FC jz 0x00521B74
    Push(c, c.ebp);  // 00521202 push ebp
    CallAt(c, 0x0011DB20, 0x00521208);  // 00521203 call 0x0011DB20
    c.esi = c.eax;  // 00521208 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0052120A add esp, 0x04
    if (c.esi == c.edi) {  // 0052120F jnz 0x00521216
        c.esi = 0x922E94u;  // 00521211 mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 00521216 push 0xFD2768EA
    c.ecx = c.esi;  // 0052121B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00521222);  // 0052121D call 0x0011DB70
    if (c.eax == c.edi) {  // 00521224 jnz 0x00521234
        Push(c, 0xFFFFFFFFu);  // 00521226 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 00521228 push 0xFD2768EA
        c.ecx = c.esi;  // 0052122D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00521234);  // 0052122F call 0x0011EA10
    }
    c.esi = R32(c.eax);  // 00521234 mov esi, [eax]
    W32(c.esp + 0x18u, c.esi);  // 00521236 mov [esp+0x18], esi
    W32(c.esp + 0x6Cu, c.edi);  // 0052123A mov [esp+0x6C], edi
    W32(c.esp + 0x70u, c.edi);  // 0052123E mov [esp+0x70], edi
    W32(c.esp + 0x74u, c.edi);  // 00521242 mov [esp+0x74], edi
    ua = c.esi; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x80u, c.edi);  // 00521249 mov [esp+0x80], edi
    if (ua == ub) goto loc_00521326;  // 00521250 jz 0x00521326
    c.ebp = 0u;  // 00521256 xor ebp, ebp
    c.edi = 0x1u;  // 00521258 mov edi, 0x01
    c.ecx = c.ecx;  // 0052125D lea ecx, [ecx]
loc_00521260:
    c.ecx = R32(c.esp + 0x74u);  // 00521260 mov ecx, [esp+0x74]
    c.eax = c.edi - 0x1u;  // 00521264 lea eax, [edi-0x01]
    if (c.eax < c.ecx) {  // 00521269 jnb 0x00521274
        c.ecx = R32(c.esp + 0x6Cu);  // 0052126B mov ecx, [esp+0x6C]
        c.eax = c.ecx + c.ebp * 1;  // 0052126F lea eax, [ecx+ebp*1]
        goto loc_00521288;  // 00521272 jmp 0x00521288
    }
    c.edx = c.edi + 0x3u;  // 00521274 lea edx, [edi+0x03]
    Push(c, c.edx);  // 00521277 push edx
    Push(c, c.edi);  // 00521278 push edi
    c.ecx = c.esp + 0x74u;  // 00521279 lea ecx, [esp+0x74]
    CallAt(c, 0x0045C4A0, 0x00521282);  // 0052127D call 0x0045C4A0
    c.eax = R32(c.esp + 0x6Cu);  // 00521282 mov eax, [esp+0x6C]
    c.eax = c.eax + c.ebp;  // 00521286 add eax, ebp
loc_00521288:
    c.ecx = c.esp + 0x20u;  // 00521288 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0052128C push ecx
    c.ecx = c.esp + 0x1Cu;  // 0052128D lea ecx, [esp+0x1C]
    W32(c.eax, c.esi);  // 00521291 mov [eax], esi
    c.edi = c.edi + 1u;  // 00521293 inc edi
    c.ebp = c.ebp + 0x4u;  // 00521294 add ebp, 0x04
    CallAt(c, 0x00119BE0, 0x0052129C);  // 00521297 call 0x00119BE0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x20u;  // 0052129F lea ecx, [esp+0x20]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 005212A3 setnz bl
    CallAt(c, 0x0011D640, 0x005212AB);  // 005212A6 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 005212AD jz 0x0052131F
        Push(c, 0x82DDA8u);  // 005212AF push 0x82DDA8
        c.ecx = c.esp + 0x18u;  // 005212B4 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x005212BD);  // 005212B8 call 0x0011EB50
        c.edx = c.esp + 0x1Cu;  // 005212BD lea edx, [esp+0x1C]
        Push(c, c.edx);  // 005212C1 push edx
        c.ecx = c.esp + 0x1Cu;  // 005212C2 lea ecx, [esp+0x1C]
        W8(c.esp + 0x84u, uint8_t(0x1u));  // 005212C6 mov byte ptr [esp+0x84], 0x01
        CallAt(c, 0x00119BE0, 0x005212D3);  // 005212CE call 0x00119BE0
        Push(c, 0x0u);  // 005212D3 push 0x00
        Push(c, 0x0u);  // 005212D5 push 0x00
        c.ecx = c.esp + 0x1Cu;  // 005212D7 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 005212DB push ecx
        Push(c, c.eax);  // 005212DC push eax
        W8(c.esp + 0x90u, uint8_t(0x2u));  // 005212DD mov byte ptr [esp+0x90], 0x02
        CallAt(c, R32(0x9221D0u), 0x005212EB);  // 005212E5 call [0x009221D0]
        c.esi = c.eax;  // 005212EB mov esi, eax
        c.esp = c.esp + 0x10u;  // 005212ED add esp, 0x10
        c.ecx = c.esp + 0x1Cu;  // 005212F0 lea ecx, [esp+0x1C]
        W32(c.esp + 0x18u, c.esi);  // 005212F4 mov [esp+0x18], esi
        W8(c.esp + 0x80u, uint8_t(0x1u));  // 005212F8 mov byte ptr [esp+0x80], 0x01
        CallAt(c, 0x0011D640, 0x00521305);  // 00521300 call 0x0011D640
        c.ecx = c.esp + 0x14u;  // 00521305 lea ecx, [esp+0x14]
        W8(c.esp + 0x80u, uint8_t(0x0u));  // 00521309 mov byte ptr [esp+0x80], 0x00
        CallAt(c, 0x0011D640, 0x00521316);  // 00521311 call 0x0011D640
        if (c.esi != 0xFFFFFFFFu) goto loc_00521260;  // 00521319 jnz 0x00521260
    }
    c.ebp = R32(c.esp + 0x88u);  // 0052131F mov ebp, [esp+0x88]
loc_00521326:
    c.edx = R32(c.esp + 0x74u);  // 00521326 mov edx, [esp+0x74]
    c.eax = 0u;  // 0052132A xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 0052132E setnle al
    if (c.eax == 0) goto loc_00521B11;  // 00521333 jz 0x00521B11
    c.esi = 0u;  // 00521339 xor esi, esi
    c.ebx = 0x1u;  // 0052133B mov ebx, 0x01
    W32(c.esp + 0x14u, c.esi);  // 00521340 mov [esp+0x14], esi
    W32(c.esp + 0x18u, c.ebx);  // 00521344 mov [esp+0x18], ebx
    goto loc_00521352;  // 00521348 jmp 0x00521352
loc_0052134A:
    c.ebx = R32(c.esp + 0x18u);  // 0052134A mov ebx, [esp+0x18]
    c.esi = R32(c.esp + 0x14u);  // 0052134E mov esi, [esp+0x14]
loc_00521352:
    Push(c, 0x0u);  // 00521352 push 0x00
    CallAt(c, 0x0011E4F0, 0x00521359);  // 00521354 call 0x0011E4F0
    c.eax = R32(c.esp + 0x78u);  // 00521359 mov eax, [esp+0x78]
    c.edi = c.ebx - 0x1u;  // 0052135D lea edi, [ebx-0x01]
    c.esp = c.esp + 0x4u;  // 00521360 add esp, 0x04
    if (c.edi < c.eax) {  // 00521365 jnb 0x0052136F
        c.edx = R32(c.esp + 0x6Cu);  // 00521367 mov edx, [esp+0x6C]
        c.esi = c.esi + c.edx;  // 0052136B add esi, edx
        goto loc_00521383;  // 0052136D jmp 0x00521383
    }
    c.eax = c.ebx + 0x3u;  // 0052136F lea eax, [ebx+0x03]
    Push(c, c.eax);  // 00521372 push eax
    Push(c, c.ebx);  // 00521373 push ebx
    c.ecx = c.esp + 0x74u;  // 00521374 lea ecx, [esp+0x74]
    CallAt(c, 0x0045C4A0, 0x0052137D);  // 00521378 call 0x0045C4A0
    c.ecx = R32(c.esp + 0x6Cu);  // 0052137D mov ecx, [esp+0x6C]
    c.esi = c.esi + c.ecx;  // 00521381 add esi, ecx
loc_00521383:
    c.edx = c.esp + 0x24u;  // 00521383 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00521387 push edx
    c.ecx = c.esi;  // 00521388 mov ecx, esi
    CallAt(c, 0x00119C90, 0x0052138F);  // 0052138A call 0x00119C90
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x24u;  // 00521392 lea ecx, [esp+0x24]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00521396 setnz bl
    CallAt(c, 0x0011D640, 0x0052139E);  // 00521399 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00521AE7;  // 005213A0 jz 0x00521AE7
    ua = c.edi; ub = R32(c.esp + 0x74u);
    c.ebx = R32(c.esp + 0x18u);  // 005213AA mov ebx, [esp+0x18]
    if (ua >= ub) {  // 005213AE jb 0x005213C9
        c.eax = c.ebx + 0x3u;  // 005213B0 lea eax, [ebx+0x03]
        Push(c, c.eax);  // 005213B3 push eax
        Push(c, c.ebx);  // 005213B4 push ebx
        c.ecx = c.esp + 0x74u;  // 005213B5 lea ecx, [esp+0x74]
        CallAt(c, 0x0045C4A0, 0x005213BE);  // 005213B9 call 0x0045C4A0
        c.ecx = R32(c.esp + 0x6Cu);  // 005213BE mov ecx, [esp+0x6C]
        c.edx = R32(c.esp + 0x14u);  // 005213C2 mov edx, [esp+0x14]
        c.esi = c.edx + c.ecx * 1;  // 005213C6 lea esi, [edx+ecx*1]
    }
    c.eax = c.esp + 0x28u;  // 005213C9 lea eax, [esp+0x28]
    Push(c, c.eax);  // 005213CD push eax
    c.ecx = c.esi;  // 005213CE mov ecx, esi
    CallAt(c, 0x00119C90, 0x005213D5);  // 005213D0 call 0x00119C90
    Push(c, c.eax);  // 005213D5 push eax
    c.ecx = c.esp + 0x30u;  // 005213D6 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 005213DA push ecx
    W8(c.esp + 0x88u, uint8_t(0x3u));  // 005213DB mov byte ptr [esp+0x88], 0x03
    CallAt(c, 0x0011D8B0, 0x005213E8);  // 005213E3 call 0x0011D8B0
    c.esp = c.esp + 0x8u;  // 005213E8 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 005213EB lea ecx, [esp+0x28]
    W8(c.esp + 0x80u, uint8_t(0x0u));  // 005213EF mov byte ptr [esp+0x80], 0x00
    CallAt(c, 0x0011D640, 0x005213FC);  // 005213F7 call 0x0011D640
    if (c.edi >= R32(c.esp + 0x74u)) {  // 00521400 jb 0x0052141B
        c.edx = c.ebx + 0x3u;  // 00521402 lea edx, [ebx+0x03]
        Push(c, c.edx);  // 00521405 push edx
        Push(c, c.ebx);  // 00521406 push ebx
        c.ecx = c.esp + 0x74u;  // 00521407 lea ecx, [esp+0x74]
        CallAt(c, 0x0045C4A0, 0x00521410);  // 0052140B call 0x0045C4A0
        c.eax = R32(c.esp + 0x6Cu);  // 00521410 mov eax, [esp+0x6C]
        c.ecx = R32(c.esp + 0x14u);  // 00521414 mov ecx, [esp+0x14]
        c.esi = c.ecx + c.eax * 1;  // 00521418 lea esi, [ecx+eax*1]
    }
    Push(c, c.esi);  // 0052141B push esi
    Push(c, c.ebp);  // 0052141C push ebp
    CallAt(c, R32(0x922888u), 0x00521423);  // 0052141D call [0x00922888]
    c.esp = c.esp + 0x8u;  // 00521423 add esp, 0x08
    c.eax = 0x1EAC1477u;  // 00521426 mov eax, 0x1EAC1477
    Push(c, c.eax);  // 0052142B push eax
    Push(c, c.ecx);  // 0052142C push ecx
    c.eax = c.esp;  // 0052142D mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 0052142F mov [esp+0x5C], esp
    W32(c.eax, c.ebp);  // 00521433 mov [eax], ebp
    CallAt(c, 0x0011E570, 0x0052143A);  // 00521435 call 0x0011E570
    c.eax = R32(c.esp + 0x34u);  // 0052143A mov eax, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 0052143E add esp, 0x08
    if (c.eax == 0xADC6C4F7u) {  // 00521446 jnz 0x005214F3
        if (c.edi >= R32(c.esp + 0x74u)) {  // 00521450 jb 0x0052146B
            c.edx = c.ebx + 0x3u;  // 00521452 lea edx, [ebx+0x03]
            Push(c, c.edx);  // 00521455 push edx
            Push(c, c.ebx);  // 00521456 push ebx
            c.ecx = c.esp + 0x74u;  // 00521457 lea ecx, [esp+0x74]
            CallAt(c, 0x0045C4A0, 0x00521460);  // 0052145B call 0x0045C4A0
            c.eax = R32(c.esp + 0x6Cu);  // 00521460 mov eax, [esp+0x6C]
            c.ecx = R32(c.esp + 0x14u);  // 00521464 mov ecx, [esp+0x14]
            c.esi = c.ecx + c.eax * 1;  // 00521468 lea esi, [ecx+eax*1]
        }
        c.edx = R32(c.esi);  // 0052146B mov edx, [esi]
        Push(c, c.edx);  // 0052146D push edx
        c.eax = c.esp + 0x20u;  // 0052146E lea eax, [esp+0x20]
        Push(c, c.eax);  // 00521472 push eax
        CallAt(c, 0x0018B650, 0x00521478);  // 00521473 call 0x0018B650
        c.esp = c.esp + 0x8u;  // 00521478 add esp, 0x08
        ua = c.edi; ub = R32(c.esp + 0x74u);
        W8(c.esp + 0x80u, uint8_t(0xEu));  // 0052147F mov byte ptr [esp+0x80], 0x0E
        if (ua >= ub) {  // 00521487 jb 0x005214A2
            c.ecx = c.ebx + 0x3u;  // 00521489 lea ecx, [ebx+0x03]
            Push(c, c.ecx);  // 0052148C push ecx
            Push(c, c.ebx);  // 0052148D push ebx
            c.ecx = c.esp + 0x74u;  // 0052148E lea ecx, [esp+0x74]
            CallAt(c, 0x0045C4A0, 0x00521497);  // 00521492 call 0x0045C4A0
            c.edx = R32(c.esp + 0x6Cu);  // 00521497 mov edx, [esp+0x6C]
            c.eax = R32(c.esp + 0x14u);  // 0052149B mov eax, [esp+0x14]
            c.esi = c.eax + c.edx * 1;  // 0052149F lea esi, [eax+edx*1]
        }
        c.ecx = R32(c.esi);  // 005214A2 mov ecx, [esi]
        Push(c, c.ecx);  // 005214A4 push ecx
        c.edx = c.esp + 0x34u;  // 005214A5 lea edx, [esp+0x34]
        Push(c, c.edx);  // 005214A9 push edx
        CallAt(c, 0x0018B540, 0x005214AF);  // 005214AA call 0x0018B540
        c.eax = R32(c.esp + 0x38u);  // 005214AF mov eax, [esp+0x38]
        c.esp = c.esp + 0x8u;  // 005214B3 add esp, 0x08
        Push(c, c.eax);  // 005214B6 push eax
        c.ecx = c.esp + 0x20u;  // 005214B7 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 005214BB push ecx
        c.edx = c.esp + 0x64u;  // 005214BC lea edx, [esp+0x64]
        Push(c, c.edx);  // 005214C0 push edx
        CallAt(c, 0x0011D8B0, 0x005214C6);  // 005214C1 call 0x0011D8B0
        c.eax = R32(c.eax);  // 005214C6 mov eax, [eax]
        c.esp = c.esp + 0x8u;  // 005214C8 add esp, 0x08
        Push(c, c.eax);  // 005214CB push eax
        Push(c, c.ecx);  // 005214CC push ecx
        c.eax = c.esp;  // 005214CD mov eax, esp
        W32(c.esp + 0x60u, c.esp);  // 005214CF mov [esp+0x60], esp
        W32(c.eax, c.ebp);  // 005214D3 mov [eax], ebp
        CallAt(c, 0x004EDF30, 0x005214DA);  // 005214D5 call 0x004EDF30
        c.esp = c.esp + 0xCu;  // 005214DA add esp, 0x0C
        c.ecx = c.esp + 0x1Cu;  // 005214DD lea ecx, [esp+0x1C]
        W8(c.esp + 0x80u, uint8_t(0x0u));  // 005214E1 mov byte ptr [esp+0x80], 0x00
        CallAt(c, 0x0011D640, 0x005214EE);  // 005214E9 call 0x0011D640
        goto loc_00521AE7;  // 005214EE jmp 0x00521AE7
    }
    if (c.eax == 0x955C038Eu) {  // 005214F8 jnz 0x005215A5
        if (c.edi >= R32(c.esp + 0x74u)) {  // 00521502 jb 0x0052151D
            c.ecx = c.ebx + 0x3u;  // 00521504 lea ecx, [ebx+0x03]
            Push(c, c.ecx);  // 00521507 push ecx
            Push(c, c.ebx);  // 00521508 push ebx
            c.ecx = c.esp + 0x74u;  // 00521509 lea ecx, [esp+0x74]
            CallAt(c, 0x0045C4A0, 0x00521512);  // 0052150D call 0x0045C4A0
            c.edx = R32(c.esp + 0x6Cu);  // 00521512 mov edx, [esp+0x6C]
            c.eax = R32(c.esp + 0x14u);  // 00521516 mov eax, [esp+0x14]
            c.esi = c.eax + c.edx * 1;  // 0052151A lea esi, [eax+edx*1]
        }
        c.ecx = R32(c.esi);  // 0052151D mov ecx, [esi]
        Push(c, c.ecx);  // 0052151F push ecx
        c.edx = c.esp + 0x24u;  // 00521520 lea edx, [esp+0x24]
        Push(c, c.edx);  // 00521524 push edx
        CallAt(c, 0x0018B650, 0x0052152A);  // 00521525 call 0x0018B650
        c.esp = c.esp + 0x8u;  // 0052152A add esp, 0x08
        ua = c.edi; ub = R32(c.esp + 0x74u);
        W8(c.esp + 0x80u, uint8_t(0xFu));  // 00521531 mov byte ptr [esp+0x80], 0x0F
        if (ua >= ub) {  // 00521539 jb 0x00521554
            c.eax = c.ebx + 0x3u;  // 0052153B lea eax, [ebx+0x03]
            Push(c, c.eax);  // 0052153E push eax
            Push(c, c.ebx);  // 0052153F push ebx
            c.ecx = c.esp + 0x74u;  // 00521540 lea ecx, [esp+0x74]
            CallAt(c, 0x0045C4A0, 0x00521549);  // 00521544 call 0x0045C4A0
            c.ecx = R32(c.esp + 0x6Cu);  // 00521549 mov ecx, [esp+0x6C]
            c.edx = R32(c.esp + 0x14u);  // 0052154D mov edx, [esp+0x14]
            c.esi = c.edx + c.ecx * 1;  // 00521551 lea esi, [edx+ecx*1]
        }
        c.eax = R32(c.esi);  // 00521554 mov eax, [esi]
        Push(c, c.eax);  // 00521556 push eax
        c.ecx = c.esp + 0x38u;  // 00521557 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 0052155B push ecx
        CallAt(c, 0x0018B540, 0x00521561);  // 0052155C call 0x0018B540
        c.edx = R32(c.esp + 0x3Cu);  // 00521561 mov edx, [esp+0x3C]
        c.esp = c.esp + 0x8u;  // 00521565 add esp, 0x08
        Push(c, c.edx);  // 00521568 push edx
        c.eax = c.esp + 0x24u;  // 00521569 lea eax, [esp+0x24]
        Push(c, c.eax);  // 0052156D push eax
        c.ecx = c.esp + 0x68u;  // 0052156E lea ecx, [esp+0x68]
        Push(c, c.ecx);  // 00521572 push ecx
        CallAt(c, 0x0011D8B0, 0x00521578);  // 00521573 call 0x0011D8B0
        c.edx = R32(c.eax);  // 00521578 mov edx, [eax]
        c.esp = c.esp + 0x8u;  // 0052157A add esp, 0x08
        Push(c, c.edx);  // 0052157D push edx
        Push(c, c.ecx);  // 0052157E push ecx
        c.eax = c.esp;  // 0052157F mov eax, esp
        W32(c.esp + 0x60u, c.esp);  // 00521581 mov [esp+0x60], esp
        W32(c.eax, c.ebp);  // 00521585 mov [eax], ebp
        CallAt(c, 0x004EDF30, 0x0052158C);  // 00521587 call 0x004EDF30
        c.esp = c.esp + 0xCu;  // 0052158C add esp, 0x0C
        c.ecx = c.esp + 0x20u;  // 0052158F lea ecx, [esp+0x20]
        W8(c.esp + 0x80u, uint8_t(0x0u));  // 00521593 mov byte ptr [esp+0x80], 0x00
        CallAt(c, 0x0011D640, 0x005215A0);  // 0052159B call 0x0011D640
        goto loc_00521AE7;  // 005215A0 jmp 0x00521AE7
    }
    if (c.eax == 0x4520E6Du) {  // 005215AA jnz 0x005215C2
        Push(c, c.ecx);  // 005215AC push ecx
        c.eax = c.esp;  // 005215AD mov eax, esp
        W32(c.esp + 0x58u, c.esp);  // 005215AF mov [esp+0x58], esp
        W32(c.eax, c.ebp);  // 005215B3 mov [eax], ebp
        CallAt(c, 0x004EDEB0, 0x005215BA);  // 005215B5 call 0x004EDEB0
        c.esp = c.esp + 0x4u;  // 005215BA add esp, 0x04
        goto loc_00521AE7;  // 005215BD jmp 0x00521AE7
    }
    if (c.eax != 0xB8758C91u) goto loc_005215EF;  // 005215C7 jnz 0x005215EF
    c.eax = R32(0x921DBCu);  // 005215C9 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 005215D0 jz 0x005215D7
        c.eax = c.eax + 0x4u;  // 005215D2 add eax, 0x04
        goto loc_005215D9;  // 005215D5 jmp 0x005215D9
    }
    c.eax = 0u;  // 005215D7 xor eax, eax
loc_005215D9:
    c.eax = R32(c.eax);  // 005215D9 mov eax, [eax]
    Push(c, 0xD54B3B42u);  // 005215DB push 0xD54B3B42
    Push(c, c.eax);  // 005215E0 push eax
    CallAt(c, R32(0x9221A4u), 0x005215E7);  // 005215E1 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 005215E7 add esp, 0x08
    goto loc_00521AE7;  // 005215EA jmp 0x00521AE7
loc_005215EF:
    if (c.eax != 0xE8055CDu) goto loc_005216AD;  // 005215F4 jnz 0x005216AD
    c.esi = 0xA2D7B169u;  // 005215FA mov esi, 0xA2D7B169
    c.ebx = 0xED16BD53u;  // 005215FF mov ebx, 0xED16BD53
    W32(c.esp + 0x38u, c.esi);  // 00521604 mov [esp+0x38], esi
    c.edi = 0x77B45ACu;  // 00521608 mov edi, 0x77B45AC
    W32(c.esp + 0x40u, c.ebx);  // 0052160D mov [esp+0x40], ebx
    c.eax = c.esp + 0x38u;  // 00521611 lea eax, [esp+0x38]
    c.edx = c.esp + 0x40u;  // 00521615 lea edx, [esp+0x40]
loc_00521619:
    Push(c, c.eax);  // 00521619 push eax
    c.ecx = c.esp + 0x40u;  // 0052161A lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0052161E push ecx
    Push(c, c.edx);  // 0052161F push edx
    Push(c, c.ecx);  // 00521620 push ecx
    c.ecx = R32(0x921DBCu);  // 00521621 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x880u);  // 00521627 mov edx, [ecx+0x880]
    c.eax = c.esp;  // 0052162D mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 0052162F mov [esp+0x64], esp
    Push(c, 0x51D320u);  // 00521633 push 0x51D320
    Push(c, 0x0u);  // 00521638 push 0x00
    Push(c, 0x0u);  // 0052163A push 0x00
    Push(c, 0x0u);  // 0052163C push 0x00
    Push(c, 0x0u);  // 0052163E push 0x00
    W32(c.esp + 0x60u, c.edi);  // 00521640 mov [esp+0x60], edi
    W32(c.eax, c.edx);  // 00521644 mov [eax], edx
    CallAt(c, 0x0052C8A0, 0x0052164B);  // 00521646 call 0x0052C8A0
    Push(c, 0x0u);  // 0052164B push 0x00
    CallAt(c, 0x0011E4F0, 0x00521652);  // 0052164D call 0x0011E4F0
    Push(c, 0x0u);  // 00521652 push 0x00
    CallAt(c, 0x0011E4F0, 0x00521659);  // 00521654 call 0x0011E4F0
    Push(c, 0x0u);  // 00521659 push 0x00
    CallAt(c, 0x0011E4F0, 0x00521660);  // 0052165B call 0x0011E4F0
    c.esp = c.esp + 0x30u;  // 00521660 add esp, 0x30
    c.eax = c.esp + 0x40u;  // 00521663 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00521667 push eax
    c.ecx = c.esp + 0x40u;  // 00521668 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0052166C push ecx
    c.edx = c.esp + 0x40u;  // 0052166D lea edx, [esp+0x40]
    Push(c, c.edx);  // 00521671 push edx
    Push(c, c.ecx);  // 00521672 push ecx
    c.ecx = R32(0x921DBCu);  // 00521673 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 00521679 mov edx, [ecx+0x974]
    c.eax = c.esp;  // 0052167F mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 00521681 mov [esp+0x64], esp
    Push(c, 0x51D320u);  // 00521685 push 0x51D320
    Push(c, 0x0u);  // 0052168A push 0x00
    Push(c, 0x0u);  // 0052168C push 0x00
    Push(c, 0x0u);  // 0052168E push 0x00
    Push(c, 0x0u);  // 00521690 push 0x00
    W32(c.esp + 0x64u, c.esi);  // 00521692 mov [esp+0x64], esi
    W32(c.esp + 0x60u, c.edi);  // 00521696 mov [esp+0x60], edi
    W32(c.esp + 0x5Cu, c.ebx);  // 0052169A mov [esp+0x5C], ebx
    W32(c.eax, c.edx);  // 0052169E mov [eax], edx
    CallAt(c, 0x0052C8A0, 0x005216A5);  // 005216A0 call 0x0052C8A0
    c.esp = c.esp + 0x24u;  // 005216A5 add esp, 0x24
    goto loc_00521AE7;  // 005216A8 jmp 0x00521AE7
loc_005216AD:
    if (c.eax == 0x84B9EA40u) {  // 005216B2 jnz 0x005216D8
        c.esi = 0xA2D8B169u;  // 005216B4 mov esi, 0xA2D8B169
        c.ebx = 0xED16C553u;  // 005216B9 mov ebx, 0xED16C553
        W32(c.esp + 0x40u, c.esi);  // 005216BE mov [esp+0x40], esi
        c.edi = 0x77B45B2u;  // 005216C2 mov edi, 0x77B45B2
        W32(c.esp + 0x38u, c.ebx);  // 005216C7 mov [esp+0x38], ebx
        c.eax = c.esp + 0x40u;  // 005216CB lea eax, [esp+0x40]
        c.edx = c.esp + 0x38u;  // 005216CF lea edx, [esp+0x38]
        goto loc_00521619;  // 005216D3 jmp 0x00521619
    }
    if (c.eax == 0x64845C4Bu) {  // 005216DD jnz 0x00521702
        Push(c, c.eax);  // 005216DF push eax
        Push(c, c.ebp);  // 005216E0 push ebp
        CallAt(c, R32(0x9221A4u), 0x005216E7);  // 005216E1 call [0x009221A4]
        c.esp = c.esp + 0x4u;  // 005216E7 add esp, 0x04
        c.eax = c.esp;  // 005216EA mov eax, esp
        W32(c.esp + 0x58u, c.esp);  // 005216EC mov [esp+0x58], esp
        W32(c.eax, c.ebp);  // 005216F0 mov [eax], ebp
        CallAt(c, 0x004F3290, 0x005216F7);  // 005216F2 call 0x004F3290
        c.esp = c.esp + 0x4u;  // 005216F7 add esp, 0x04
        W8(c.eax, uint8_t(0x1u));  // 005216FA mov byte ptr [eax], 0x01
        goto loc_00521AE7;  // 005216FD jmp 0x00521AE7
    }
    if (c.eax == 0x24F76131u) {  // 00521707 jnz 0x0052172C
        Push(c, c.eax);  // 00521709 push eax
        Push(c, c.ebp);  // 0052170A push ebp
        CallAt(c, R32(0x9221A4u), 0x00521711);  // 0052170B call [0x009221A4]
        c.esp = c.esp + 0x4u;  // 00521711 add esp, 0x04
        c.eax = c.esp;  // 00521714 mov eax, esp
        W32(c.esp + 0x58u, c.esp);  // 00521716 mov [esp+0x58], esp
        W32(c.eax, c.ebp);  // 0052171A mov [eax], ebp
        CallAt(c, 0x004F3290, 0x00521721);  // 0052171C call 0x004F3290
        c.esp = c.esp + 0x4u;  // 00521721 add esp, 0x04
        W8(c.eax, uint8_t(0x0u));  // 00521724 mov byte ptr [eax], 0x00
        goto loc_00521AE7;  // 00521727 jmp 0x00521AE7
    }
    if (c.eax == 0x890CBBA2u) {  // 00521731 jnz 0x0052176C
        c.ecx = R32(0x921DBCu);  // 00521733 mov ecx, [0x00921DBC]
        if (c.ecx != 0) {  // 0052173B jz 0x00521755
            c.ecx = c.ecx + 0x4u;  // 0052173D add ecx, 0x04
            Push(c, c.ecx);  // 00521740 push ecx
            c.ecx = R32(c.ecx);  // 00521741 mov ecx, [ecx]
            c.eax = c.esp;  // 00521743 mov eax, esp
            W32(c.esp + 0x58u, c.esp);  // 00521745 mov [esp+0x58], esp
            W32(c.eax, c.ecx);  // 00521749 mov [eax], ecx
            Push(c, 0x4FFCA0u);  // 0052174B push 0x4FFCA0
            goto loc_00521AD7;  // 00521750 jmp 0x00521AD7
        }
        c.ecx = 0u;  // 00521755 xor ecx, ecx
        Push(c, c.ecx);  // 00521757 push ecx
        c.ecx = R32(c.ecx);  // 00521758 mov ecx, [ecx]
        c.eax = c.esp;  // 0052175A mov eax, esp
        W32(c.esp + 0x58u, c.esp);  // 0052175C mov [esp+0x58], esp
        W32(c.eax, c.ecx);  // 00521760 mov [eax], ecx
        Push(c, 0x4FFCA0u);  // 00521762 push 0x4FFCA0
        goto loc_00521AD7;  // 00521767 jmp 0x00521AD7
    }
    if (c.eax == 0x671C2954u) {  // 00521771 jnz 0x005217B1
        c.eax = R32(0x921DBCu);  // 00521773 mov eax, [0x00921DBC]
        c.edx = c.eax + 0x9B4u;  // 00521778 lea edx, [eax+0x9B4]
        Push(c, c.edx);  // 0052177E push edx
        Push(c, 0x1u);  // 0052177F push 0x01
        c.ecx = c.eax + 0x960u;  // 00521781 lea ecx, [eax+0x960]
        CallAt(c, 0x0045CB70, 0x0052178C);  // 00521787 call 0x0045CB70
        c.eax = R32(c.eax);  // 0052178C mov eax, [eax]
        Push(c, c.ecx);  // 0052178E push ecx
        c.ecx = c.esp;  // 0052178F mov ecx, esp
        W32(c.esp + 0x5Cu, c.esp);  // 00521791 mov [esp+0x5C], esp
        Push(c, 0x520500u);  // 00521795 push 0x520500
        Push(c, 0x0u);  // 0052179A push 0x00
        Push(c, 0x0u);  // 0052179C push 0x00
        Push(c, 0x0u);  // 0052179E push 0x00
        Push(c, 0x0u);  // 005217A0 push 0x00
        W32(c.ecx, c.eax);  // 005217A2 mov [ecx], eax
        CallAt(c, 0x0045A6D0, 0x005217A9);  // 005217A4 call 0x0045A6D0
        c.esp = c.esp + 0x1Cu;  // 005217A9 add esp, 0x1C
        goto loc_00521AE7;  // 005217AC jmp 0x00521AE7
    }
    if (c.eax == 0xA5C834A1u) {  // 005217B6 jnz 0x005217D4
        Push(c, c.ecx);  // 005217B8 push ecx
        c.eax = c.esp;  // 005217B9 mov eax, esp
        W32(c.esp + 0x58u, c.esp);  // 005217BB mov [esp+0x58], esp
        W32(c.eax, c.ebp);  // 005217BF mov [eax], ebp
        CallAt(c, 0x004F2D60, 0x005217C6);  // 005217C1 call 0x004F2D60
        c.esp = c.esp + 0x4u;  // 005217C6 add esp, 0x04
        W32(c.eax, 0x385D90u);  // 005217C9 mov dword ptr [eax], 0x385D90
        goto loc_00521AE7;  // 005217CF jmp 0x00521AE7
    }
    if (c.eax == 0x1FE16027u) {  // 005217D9 jnz 0x005217EE
        Push(c, c.ecx);  // 005217DB push ecx
        c.eax = c.esp;  // 005217DC mov eax, esp
        W32(c.esp + 0x58u, c.esp);  // 005217DE mov [esp+0x58], esp
        W32(c.eax, c.ebp);  // 005217E2 mov [eax], ebp
        Push(c, 0x4FF600u);  // 005217E4 push 0x4FF600
        goto loc_00521AD7;  // 005217E9 jmp 0x00521AD7
    }
    if (c.eax == 0x6C63D922u) {  // 005217F3 jnz 0x00521808
        Push(c, c.ecx);  // 005217F5 push ecx
        c.eax = c.esp;  // 005217F6 mov eax, esp
        W32(c.esp + 0x58u, c.esp);  // 005217F8 mov [esp+0x58], esp
        W32(c.eax, c.ebp);  // 005217FC mov [eax], ebp
        Push(c, 0x4F9ED0u);  // 005217FE push 0x4F9ED0
        goto loc_00521AD7;  // 00521803 jmp 0x00521AD7
    }
    if (c.eax == 0x929299A9u) {  // 0052180D jnz 0x00521822
        Push(c, c.ecx);  // 0052180F push ecx
        c.eax = c.esp;  // 00521810 mov eax, esp
        W32(c.esp + 0x58u, c.esp);  // 00521812 mov [esp+0x58], esp
        W32(c.eax, c.ebp);  // 00521816 mov [eax], ebp
        Push(c, 0x509D80u);  // 00521818 push 0x509D80
        goto loc_00521AD7;  // 0052181D jmp 0x00521AD7
    }
    if (c.eax == 0x514601FBu) {  // 00521827 jnz 0x0052183C
        Push(c, c.ecx);  // 00521829 push ecx
        c.eax = c.esp;  // 0052182A mov eax, esp
        W32(c.esp + 0x58u, c.esp);  // 0052182C mov [esp+0x58], esp
        W32(c.eax, c.ebp);  // 00521830 mov [eax], ebp
        Push(c, 0x520F50u);  // 00521832 push 0x520F50
        goto loc_00521AD7;  // 00521837 jmp 0x00521AD7
    }
    if (c.eax == 0x65AE2D48u) {  // 00521841 jnz 0x00521856
        Push(c, c.ecx);  // 00521843 push ecx
        c.eax = c.esp;  // 00521844 mov eax, esp
        W32(c.esp + 0x58u, c.esp);  // 00521846 mov [esp+0x58], esp
        W32(c.eax, c.ebp);  // 0052184A mov [eax], ebp
        Push(c, 0x4F2500u);  // 0052184C push 0x4F2500
        goto loc_00521AD7;  // 00521851 jmp 0x00521AD7
    }
    if (c.eax != 0x6AAE3D17u) goto loc_005219FF;  // 0052185B jnz 0x005219FF
    Push(c, 0x0u);  // 00521861 push 0x00
    c.ecx = c.esp + 0x5Cu;  // 00521863 lea ecx, [esp+0x5C]
    CallAt(c, 0x0011D5D0, 0x0052186C);  // 00521867 call 0x0011D5D0
    Push(c, c.edi);  // 0052186C push edi
    c.ecx = c.esp + 0x70u;  // 0052186D lea ecx, [esp+0x70]
    W8(c.esp + 0x84u, uint8_t(0x10u));  // 00521871 mov byte ptr [esp+0x84], 0x10
    CallAt(c, 0x0045CEE0, 0x0052187E);  // 00521879 call 0x0045CEE0
    c.ecx = R32(c.eax);  // 0052187E mov ecx, [eax]
    Push(c, c.ecx);  // 00521880 push ecx
    c.edx = c.esp + 0x8Cu;  // 00521881 lea edx, [esp+0x8C]
    Push(c, c.edx);  // 00521888 push edx
    CallAt(c, 0x00198BF0, 0x0052188E);  // 00521889 call 0x00198BF0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0052188E mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00521890 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_005218CF;  // 00521895 jz 0x005218CF
    Push(c, c.edi);  // 00521897 push edi
    c.ecx = c.esp + 0x70u;  // 00521898 lea ecx, [esp+0x70]
    CallAt(c, 0x0045CEE0, 0x005218A1);  // 0052189C call 0x0045CEE0
    c.eax = R32(c.eax);  // 005218A1 mov eax, [eax]
    Push(c, c.eax);  // 005218A3 push eax
    c.ecx = c.esp + 0x68u;  // 005218A4 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 005218A8 push ecx
    CallAt(c, 0x0018B540, 0x005218AE);  // 005218A9 call 0x0018B540
    c.eax = R32(c.eax);  // 005218AE mov eax, [eax]
    W32(c.esp + 0x48u, c.eax);  // 005218B0 mov [esp+0x48], eax
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 005218B4 movss xmm0, dword ptr [esp+0x48]
    c.esp = c.esp + 0x8u;  // 005218BA add esp, 0x08
    if (!(c.xmm[0].f[0] >= F(0x83EAFCu))) goto loc_005218CF;  // 005218C4 jb 0x005218CF
    Push(c, c.eax);  // 005218C6 push eax
    CallAt(c, 0x0011E4F0, 0x005218CC);  // 005218C7 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005218CC add esp, 0x04
loc_005218CF:
    LoadSS(c, 0, R32(0x7C4DA0u));  // 005218CF movss xmm0, dword ptr [0x007C4DA0]
    c.eax = 0x3E8u;  // 005218D7 mov eax, 0x3E8
    W32(c.esp + 0x3Cu, c.eax);  // 005218DC mov [esp+0x3C], eax
    W32(c.esp + 0x38u, c.eax);  // 005218E0 mov [esp+0x38], eax
    c.edx = c.esp + 0x40u;  // 005218E4 lea edx, [esp+0x40]
    Push(c, c.edx);  // 005218E8 push edx
    c.eax = c.esp + 0x40u;  // 005218E9 lea eax, [esp+0x40]
    Push(c, c.eax);  // 005218ED push eax
    c.ecx = c.esp + 0x40u;  // 005218EE lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 005218F2 push ecx
    c.edx = c.esp + 0x50u;  // 005218F3 lea edx, [esp+0x50]
    Push(c, c.edx);  // 005218F7 push edx
    c.eax = c.esp + 0x58u;  // 005218F8 lea eax, [esp+0x58]
    Push(c, c.eax);  // 005218FC push eax
    c.ecx = c.esp + 0x60u;  // 005218FD lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 00521901 push ecx
    c.edx = c.esp + 0x68u;  // 00521902 lea edx, [esp+0x68]
    Push(c, c.edx);  // 00521906 push edx
    c.eax = c.esp + 0x70u;  // 00521907 lea eax, [esp+0x70]
    Push(c, c.eax);  // 0052190B push eax
    Push(c, c.ecx);  // 0052190C push ecx
    c.eax = c.esp;  // 0052190D mov eax, esp
    W32(c.esp + 0x8Cu, c.esp);  // 0052190F mov [esp+0x8C], esp
    Push(c, 0x50BB60u);  // 00521916 push 0x50BB60
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0052191B movss [esp+0x78], xmm0
    LoadSS(c, 0, R32(0x83EDC8u));  // 00521921 movss xmm0, dword ptr [0x0083EDC8]
    Push(c, 0x0u);  // 00521929 push 0x00
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0052192B movss [esp+0x70], xmm0
    LoadSS(c, 0, R32(0x801EF4u));  // 00521931 movss xmm0, dword ptr [0x00801EF4]
    Push(c, 0x0u);  // 00521939 push 0x00
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0052193B movss [esp+0x78], xmm0
    c.xmm[0] = X86Xmm{};  // 00521941 xorps xmm0, xmm0
    Push(c, 0x0u);  // 00521944 push 0x00
    Push(c, 0x0u);  // 00521946 push 0x00
    W32(c.esp + 0x78u, 0xC8u);  // 00521948 mov dword ptr [esp+0x78], 0xC8
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 00521950 movss [esp+0x84], xmm0
    W32(c.esp + 0x8Cu, 0xAu);  // 00521959 mov dword ptr [esp+0x8C], 0x0A
    W32(c.eax, c.ebp);  // 00521964 mov [eax], ebp
    CallAt(c, 0x0052C920, 0x0052196B);  // 00521966 call 0x0052C920
    c.eax = R32(0x921DBCu);  // 0052196B mov eax, [0x00921DBC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x85Cu)));  // 00521970 mov cl, byte ptr [eax+0x85C]
    c.esp = c.esp + 0x38u;  // 00521976 add esp, 0x38
    if ((c.ecx & 0xFF) == 0) {  // 0052197B jnz 0x005219E9
        Push(c, c.ecx);  // 0052197D push ecx
        c.ecx = c.esp;  // 0052197E mov ecx, esp
        W32(c.esp + 0x6Cu, c.esp);  // 00521980 mov [esp+0x6C], esp
        Push(c, 0x801ED8u);  // 00521984 push 0x801ED8
        W8(c.eax + 0x85Cu, uint8_t(0x1u));  // 00521989 mov byte ptr [eax+0x85C], 0x01
        CallAt(c, 0x0011EB50, 0x00521995);  // 00521990 call 0x0011EB50
        Push(c, c.ecx);  // 00521995 push ecx
        c.ecx = R32(0x921DBCu);  // 00521996 mov ecx, [0x00921DBC]
        c.edx = R32(c.ecx + 0x840u);  // 0052199C mov edx, [ecx+0x840]
        c.eax = c.esp;  // 005219A2 mov eax, esp
        W32(c.esp + 0x70u, c.esp);  // 005219A4 mov [esp+0x70], esp
        W32(c.eax, c.edx);  // 005219A8 mov [eax], edx
        CallAt(c, 0x004FBB80, 0x005219AF);  // 005219AA call 0x004FBB80
        Push(c, 0x40000000u);  // 005219AF push 0x40000000
        CallAt(c, 0x0011E4F0, 0x005219B9);  // 005219B4 call 0x0011E4F0
        c.esp = c.esp + 0x8u;  // 005219B9 add esp, 0x08
        c.ecx = c.esp;  // 005219BC mov ecx, esp
        W32(c.esp + 0x6Cu, c.esp);  // 005219BE mov [esp+0x6C], esp
        Push(c, 0x801EBCu);  // 005219C2 push 0x801EBC
        CallAt(c, 0x0011EB50, 0x005219CC);  // 005219C7 call 0x0011EB50
        Push(c, c.ecx);  // 005219CC push ecx
        c.ecx = R32(0x921DBCu);  // 005219CD mov ecx, [0x00921DBC]
        c.edx = R32(c.ecx + 0x974u);  // 005219D3 mov edx, [ecx+0x974]
        c.eax = c.esp;  // 005219D9 mov eax, esp
        W32(c.esp + 0x70u, c.esp);  // 005219DB mov [esp+0x70], esp
        W32(c.eax, c.edx);  // 005219DF mov [eax], edx
        CallAt(c, 0x004FBB80, 0x005219E6);  // 005219E1 call 0x004FBB80
        c.esp = c.esp + 0x8u;  // 005219E6 add esp, 0x08
    }
    c.ecx = c.esp + 0x58u;  // 005219E9 lea ecx, [esp+0x58]
    W8(c.esp + 0x80u, uint8_t(0x0u));  // 005219ED mov byte ptr [esp+0x80], 0x00
    CallAt(c, 0x0011D640, 0x005219FA);  // 005219F5 call 0x0011D640
    goto loc_00521AE7;  // 005219FA jmp 0x00521AE7
loc_005219FF:
    if (c.eax == 0x14C03AC9u) {  // 00521A04 jnz 0x00521A17
        c.eax = R32(0x921DBCu);  // 00521A06 mov eax, [0x00921DBC]
        W8(c.eax + 0x9C8u, uint8_t(0x1u));  // 00521A0B mov byte ptr [eax+0x9C8], 0x01
        goto loc_00521AE7;  // 00521A12 jmp 0x00521AE7
    }
    if (c.eax == 0xDBE9B134u) {  // 00521A1C jnz 0x00521A30
        c.ecx = R32(0x921DBCu);  // 00521A1E mov ecx, [0x00921DBC]
        W8(c.ecx + 0x9C8u, uint8_t(0x0u));  // 00521A24 mov byte ptr [ecx+0x9C8], 0x00
        goto loc_00521AE7;  // 00521A2B jmp 0x00521AE7
    }
    if (c.eax == 0x6E4DDBF8u) {  // 00521A35 jnz 0x00521A53
        Push(c, c.ecx);  // 00521A37 push ecx
        c.eax = c.esp;  // 00521A38 mov eax, esp
        W32(c.esp + 0x6Cu, c.esp);  // 00521A3A mov [esp+0x6C], esp
        W32(c.eax, c.ebp);  // 00521A3E mov [eax], ebp
        CallAt(c, 0x0012B360, 0x00521A45);  // 00521A40 call 0x0012B360
        c.esp = c.esp + 0x4u;  // 00521A45 add esp, 0x04
        W32(c.eax, 0x1u);  // 00521A48 mov dword ptr [eax], 0x01
        goto loc_00521AE7;  // 00521A4E jmp 0x00521AE7
    }
    if (c.eax == 0x6E288938u) {  // 00521A58 jnz 0x00521A7F
        Push(c, c.ecx);  // 00521A5A push ecx
        c.eax = c.esp;  // 00521A5B mov eax, esp
        W32(c.esp + 0x6Cu, c.esp);  // 00521A5D mov [esp+0x6C], esp
        W32(c.eax, c.ebp);  // 00521A61 mov [eax], ebp
        CallAt(c, 0x0012B360, 0x00521A68);  // 00521A63 call 0x0012B360
        Push(c, 0x6B6FE7FAu);  // 00521A68 push 0x6B6FE7FA
        Push(c, c.ebp);  // 00521A6D push ebp
        W32(c.eax, 0x0u);  // 00521A6E mov dword ptr [eax], 0x00
        CallAt(c, R32(0x9221A4u), 0x00521A7A);  // 00521A74 call [0x009221A4]
        c.esp = c.esp + 0xCu;  // 00521A7A add esp, 0x0C
        goto loc_00521AE7;  // 00521A7D jmp 0x00521AE7
    }
    if (c.eax == 0xE304EFE7u) {  // 00521A84 jnz 0x00521AB6
        c.ecx = R32(0x921DBCu);  // 00521A86 mov ecx, [0x00921DBC]
        if (c.ecx != 0) {  // 00521A8E jz 0x00521AA4
            c.edx = R32(c.ecx + 0x4u);  // 00521A90 mov edx, [ecx+0x04]
            c.ecx = c.ecx + 0x4u;  // 00521A93 add ecx, 0x04
            Push(c, c.ecx);  // 00521A96 push ecx
            W32(c.esp + 0x6Cu, c.esp);  // 00521A97 mov [esp+0x6C], esp
            c.eax = c.esp;  // 00521A9B mov eax, esp
            Push(c, 0x503E50u);  // 00521A9D push 0x503E50
            goto loc_00521AD5;  // 00521AA2 jmp 0x00521AD5
        }
        c.ecx = 0u;  // 00521AA4 xor ecx, ecx
        c.edx = R32(c.ecx);  // 00521AA6 mov edx, [ecx]
        Push(c, c.ecx);  // 00521AA8 push ecx
        W32(c.esp + 0x6Cu, c.esp);  // 00521AA9 mov [esp+0x6C], esp
        c.eax = c.esp;  // 00521AAD mov eax, esp
        Push(c, 0x503E50u);  // 00521AAF push 0x503E50
        goto loc_00521AD5;  // 00521AB4 jmp 0x00521AD5
    }
    if (c.eax != 0xEE8AA5DDu) goto loc_00521AE7;  // 00521ABB jnz 0x00521AE7
    Push(c, c.ecx);  // 00521ABD push ecx
    c.ecx = R32(0x921DBCu);  // 00521ABE mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x898u);  // 00521AC4 mov edx, [ecx+0x898]
    W32(c.esp + 0x6Cu, c.esp);  // 00521ACA mov [esp+0x6C], esp
    c.eax = c.esp;  // 00521ACE mov eax, esp
    Push(c, 0x4F4330u);  // 00521AD0 push 0x4F4330
loc_00521AD5:
    W32(c.eax, c.edx);  // 00521AD5 mov [eax], edx
loc_00521AD7:
    Push(c, 0x0u);  // 00521AD7 push 0x00
    Push(c, 0x0u);  // 00521AD9 push 0x00
    Push(c, 0x0u);  // 00521ADB push 0x00
    Push(c, 0x0u);  // 00521ADD push 0x00
    CallAt(c, 0x0011A910, 0x00521AE4);  // 00521ADF call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00521AE4 add esp, 0x18
loc_00521AE7:
    c.eax = R32(c.esp + 0x18u);  // 00521AE7 mov eax, [esp+0x18]
    c.esi = R32(c.esp + 0x14u);  // 00521AEB mov esi, [esp+0x14]
    c.edx = R32(c.esp + 0x74u);  // 00521AEF mov edx, [esp+0x74]
    c.eax = c.eax + 1u;  // 00521AF3 inc eax
    c.esi = c.esi + 0x4u;  // 00521AF4 add esi, 0x04
    W32(c.esp + 0x18u, c.eax);  // 00521AF7 mov [esp+0x18], eax
    c.eax = c.eax - 1u;  // 00521AFB dec eax
    c.ecx = 0u;  // 00521AFC xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 00521B00 setl cl
    W32(c.esp + 0x14u, c.esi);  // 00521B03 mov [esp+0x14], esi
    c.eax = c.ecx;  // 00521B07 mov eax, ecx
    if (c.eax != 0) goto loc_0052134A;  // 00521B0B jnz 0x0052134A
loc_00521B11:
    Push(c, 0x10u);  // 00521B11 push 0x10
    CallAt(c, R32(0x922928u), 0x00521B19);  // 00521B13 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00521B19 add esp, 0x04
    if (c.eax != 0) {  // 00521B1E jz 0x00521B3C
        SetLow8(c.edx, uint32_t(R8(c.esp + 0x8Cu)));  // 00521B20 mov dl, byte ptr [esp+0x8C]
        W32(c.eax, 0x7F4ADCu);  // 00521B27 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x4EDF00u);  // 00521B2D mov dword ptr [eax+0x04], 0x4EDF00
        W32(c.eax + 0x8u, c.ebp);  // 00521B34 mov [eax+0x08], ebp
        W8(c.eax + 0xCu, uint8_t((c.edx & 0xFF)));  // 00521B37 mov byte ptr [eax+0x0C], dl
        goto loc_00521B3E;  // 00521B3A jmp 0x00521B3E
    }
    c.eax = 0u;  // 00521B3C xor eax, eax
loc_00521B3E:
    Push(c, c.eax);  // 00521B3E push eax
    Push(c, 0x485DE552u);  // 00521B3F push 0x485DE552
    Push(c, c.ebp);  // 00521B44 push ebp
    Push(c, c.ebp);  // 00521B45 push ebp
    Push(c, 0x0u);  // 00521B46 push 0x00
    Push(c, 0x0u);  // 00521B48 push 0x00
    Push(c, 0x0u);  // 00521B4A push 0x00
    CallAt(c, R32(0x922170u), 0x00521B52);  // 00521B4C call [0x00922170]
    c.eax = R32(c.esp + 0x88u);  // 00521B52 mov eax, [esp+0x88]
    c.esp = c.esp + 0x1Cu;  // 00521B59 add esp, 0x1C
    ua = c.eax;
    W32(c.esp + 0x80u, 0xFFFFFFFFu);  // 00521B5E mov dword ptr [esp+0x80], 0xFFFFFFFF
    if (ua == 0) goto loc_00521B74;  // 00521B69 jz 0x00521B74
    Push(c, c.eax);  // 00521B6B push eax
    CallAt(c, 0x002F5E10, 0x00521B71);  // 00521B6C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00521B71 add esp, 0x04
loc_00521B74:
    c.ecx = R32(c.esp + 0x78u);  // 00521B74 mov ecx, [esp+0x78]
    c.edi = Pop(c);  // 00521B78 pop edi
    c.esi = Pop(c);  // 00521B79 pop esi
    c.ebp = Pop(c);  // 00521B7A pop ebp
    W32(c.fs_base, c.ecx);  // 00521B7B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00521B82 pop ebx
    c.esp = c.esp + 0x74u;  // 00521B83 add esp, 0x74
    return Ret(c);  // 00521B86 ret
}

// BroLvl_kasserine_pass_Event7ConvoyVehicles_WaitTillLoop_525910 (00525910): the texts stuart5, e7_convoy_0, e7_convoy_1, e7_convoy_1_convoy_vehicle_1, e7_convoy_0_convoy_vehicle_1, e7_convoy_1_convoy_vehicle_0, e7_convoy_0_convoy_vehicle_0, targetname, stuart; calls DynArray_ReserveString_PROLOGUE, ScriptString_SetText, ScriptString_FromText, Scr_StartThread_vt00801758_KASSPASS, ScriptString_Release, Scr_WaitTill, PtrVector_Assign_PROLOGUE_45C270, DynArray_PushBack, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrHandle_GetString2C28, ScriptString_Equals, ScrField_Default_2F68C7A5, ScrField_ha22fa6ba, Scr_Free; the script interface's 0x9221C4, 0x9221D0, 0x922928, 0x92216C, 0x922B94; a loop; an SEH frame
void BroLvl_kasserine_pass_Event7ConvoyVehicles_WaitTillLoop_525910(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00525910 push 0xFFFFFFFF
    Push(c, 0x348D08u);  // 00525912 push 0x348D08
    c.eax = R32(c.fs_base);  // 00525917 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052591D push eax
    W32(c.fs_base, c.esp);  // 0052591E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 00525925 sub esp, 0x30
    c.eax = R32(0x921DBCu);  // 00525928 mov eax, [0x00921DBC]
    Push(c, c.ebx);  // 0052592D push ebx
    Push(c, c.ebp);  // 0052592E push ebp
    Push(c, c.esi);  // 0052592F push esi
    W8(c.eax + 0x924u, uint8_t(0x0u));  // 00525930 mov byte ptr [eax+0x924], 0x00
    c.ecx = R32(0x921DBCu);  // 00525937 mov ecx, [0x00921DBC]
    Push(c, c.edi);  // 0052593D push edi
    c.edi = 0u;  // 0052593E xor edi, edi
    W8(c.ecx + 0x87Cu, uint8_t(0x1u));  // 00525940 mov byte ptr [ecx+0x87C], 0x01
    W32(c.esp + 0x28u, c.edi);  // 00525947 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 0052594B mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 0052594F mov [esp+0x30], edi
    W32(c.esp + 0x48u, c.edi);  // 00525953 mov [esp+0x48], edi
    W32(c.esp + 0x1Cu, c.edi);  // 00525957 mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 0052595B mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 0052595F mov [esp+0x24], edi
    Push(c, 0x4u);  // 00525963 push 0x04
    c.ebx = 0x1u;  // 00525965 mov ebx, 0x01
    Push(c, c.ebx);  // 0052596A push ebx
    c.ecx = c.esp + 0x30u;  // 0052596B lea ecx, [esp+0x30]
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 0052596F mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0045C2E0, 0x00525979);  // 00525974 call 0x0045C2E0
    c.esi = R32(c.esp + 0x28u);  // 00525979 mov esi, [esp+0x28]
    Push(c, 0x801A54u);  // 0052597D push 0x801A54
    c.ecx = c.esi;  // 00525982 mov ecx, esi
    CallAt(c, 0x0011DD20, 0x00525989);  // 00525984 call 0x0011DD20
    if (R32(c.esp + 0x30u) > c.ebx) {  // 0052598D jbe 0x00525994
        c.ecx = c.esi + 0x4u;  // 0052598F lea ecx, [esi+0x04]
        goto loc_005259A8;  // 00525992 jmp 0x005259A8
    }
    Push(c, 0x5u);  // 00525994 push 0x05
    Push(c, 0x2u);  // 00525996 push 0x02
    c.ecx = c.esp + 0x30u;  // 00525998 lea ecx, [esp+0x30]
    CallAt(c, 0x0045C2E0, 0x005259A1);  // 0052599C call 0x0045C2E0
    c.ecx = R32(c.esp + 0x28u);  // 005259A1 mov ecx, [esp+0x28]
    c.ecx = c.ecx + 0x4u;  // 005259A5 add ecx, 0x04
loc_005259A8:
    Push(c, 0x801A54u);  // 005259A8 push 0x801A54
    CallAt(c, 0x0011DD20, 0x005259B2);  // 005259AD call 0x0011DD20
    Push(c, 0x4u);  // 005259B2 push 0x04
    Push(c, c.ebx);  // 005259B4 push ebx
    c.ecx = c.esp + 0x24u;  // 005259B5 lea ecx, [esp+0x24]
    CallAt(c, 0x0045C2E0, 0x005259BE);  // 005259B9 call 0x0045C2E0
    c.esi = R32(c.esp + 0x1Cu);  // 005259BE mov esi, [esp+0x1C]
    Push(c, 0x801A54u);  // 005259C2 push 0x801A54
    c.ecx = c.esi;  // 005259C7 mov ecx, esi
    CallAt(c, 0x0011DD20, 0x005259CE);  // 005259C9 call 0x0011DD20
    if (R32(c.esp + 0x24u) > c.ebx) {  // 005259D2 jbe 0x005259D9
        c.ecx = c.esi + 0x4u;  // 005259D4 lea ecx, [esi+0x04]
        goto loc_005259ED;  // 005259D7 jmp 0x005259ED
    }
    Push(c, 0x5u);  // 005259D9 push 0x05
    Push(c, 0x2u);  // 005259DB push 0x02
    c.ecx = c.esp + 0x24u;  // 005259DD lea ecx, [esp+0x24]
    CallAt(c, 0x0045C2E0, 0x005259E6);  // 005259E1 call 0x0045C2E0
    c.ecx = R32(c.esp + 0x1Cu);  // 005259E6 mov ecx, [esp+0x1C]
    c.ecx = c.ecx + 0x4u;  // 005259EA add ecx, 0x04
loc_005259ED:
    Push(c, 0x801A54u);  // 005259ED push 0x801A54
    CallAt(c, 0x0011DD20, 0x005259F7);  // 005259F2 call 0x0011DD20
    c.eax = R32(0x921DBCu);  // 005259F7 mov eax, [0x00921DBC]
    if (c.eax != c.edi) {  // 005259FE jz 0x00525A05
        c.esi = c.eax + 0x4u;  // 00525A00 lea esi, [eax+0x04]
        goto loc_00525A07;  // 00525A03 jmp 0x00525A07
    }
    c.esi = 0u;  // 00525A05 xor esi, esi
loc_00525A07:
    Push(c, 0x8017F4u);  // 00525A07 push 0x8017F4
    c.ecx = c.esp + 0x1Cu;  // 00525A0C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00525A15);  // 00525A10 call 0x0011EB50
    c.ecx = R32(0x921DBCu);  // 00525A15 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x13u;  // 00525A1B lea edx, [esp+0x13]
    Push(c, c.edx);  // 00525A1F push edx
    c.edx = c.ecx + 0x844u;  // 00525A20 lea edx, [ecx+0x844]
    Push(c, c.edx);  // 00525A26 push edx
    Push(c, c.eax);  // 00525A27 push eax
    c.eax = c.esp + 0x34u;  // 00525A28 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00525A2C push eax
    c.ecx = c.ecx + 0x8C8u;  // 00525A2D add ecx, 0x8C8
    Push(c, c.ecx);  // 00525A33 push ecx
    Push(c, c.ecx);  // 00525A34 push ecx
    c.ecx = R32(c.esi);  // 00525A35 mov ecx, [esi]
    c.eax = c.esp;  // 00525A37 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00525A39 mov [esp+0x2C], esp
    Push(c, 0x514FB0u);  // 00525A3D push 0x514FB0
    Push(c, c.edi);  // 00525A42 push edi
    Push(c, c.edi);  // 00525A43 push edi
    Push(c, c.edi);  // 00525A44 push edi
    Push(c, c.edi);  // 00525A45 push edi
    W8(c.esp + 0x74u, uint8_t(0x2u));  // 00525A46 mov byte ptr [esp+0x74], 0x02
    W8(c.esp + 0x3Fu, uint8_t(0x1u));  // 00525A4B mov byte ptr [esp+0x3F], 0x01
    W32(c.eax, c.ecx);  // 00525A50 mov [eax], ecx
    CallAt(c, 0x0052FD10, 0x00525A57);  // 00525A52 call 0x0052FD10
    c.esp = c.esp + 0x2Cu;  // 00525A57 add esp, 0x2C
    c.ecx = c.esp + 0x18u;  // 00525A5A lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 00525A5E mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x00525A68);  // 00525A63 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 00525A68 mov eax, [0x00921DBC]
    if (c.eax != c.edi) {  // 00525A6F jz 0x00525A76
        c.ecx = c.eax + 0x4u;  // 00525A71 lea ecx, [eax+0x04]
        goto loc_00525A78;  // 00525A74 jmp 0x00525A78
    }
    c.ecx = 0u;  // 00525A76 xor ecx, ecx
loc_00525A78:
    c.edx = R32(c.ecx);  // 00525A78 mov edx, [ecx]
    c.eax = 0xE8FD47E0u;  // 00525A7A mov eax, 0xE8FD47E0
    Push(c, c.eax);  // 00525A7F push eax
    Push(c, c.ecx);  // 00525A80 push ecx
    c.eax = c.esp;  // 00525A81 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00525A83 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 00525A87 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00525A8E);  // 00525A89 call 0x0011E570
    c.eax = R32(0x921DBCu);  // 00525A8E mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 00525A93 add esp, 0x08
    if (c.eax != c.edi) {  // 00525A98 jz 0x00525A9F
        c.esi = c.eax + 0x4u;  // 00525A9A lea esi, [eax+0x04]
        goto loc_00525AA1;  // 00525A9D jmp 0x00525AA1
    }
    c.esi = 0u;  // 00525A9F xor esi, esi
loc_00525AA1:
    Push(c, 0x8017E8u);  // 00525AA1 push 0x8017E8
    c.ecx = c.esp + 0x1Cu;  // 00525AA6 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00525AAF);  // 00525AAA call 0x0011EB50
    c.ecx = c.esp + 0x13u;  // 00525AAF lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 00525AB3 push ecx
    c.ecx = R32(0x921DBCu);  // 00525AB4 mov ecx, [0x00921DBC]
    c.edx = c.ecx + 0x844u;  // 00525ABA lea edx, [ecx+0x844]
    Push(c, c.edx);  // 00525AC0 push edx
    Push(c, c.eax);  // 00525AC1 push eax
    c.eax = c.esp + 0x28u;  // 00525AC2 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00525AC6 push eax
    c.ecx = c.ecx + 0x8C8u;  // 00525AC7 add ecx, 0x8C8
    Push(c, c.ecx);  // 00525ACD push ecx
    Push(c, c.ecx);  // 00525ACE push ecx
    c.ecx = R32(c.esi);  // 00525ACF mov ecx, [esi]
    c.eax = c.esp;  // 00525AD1 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00525AD3 mov [esp+0x2C], esp
    Push(c, 0x514FB0u);  // 00525AD7 push 0x514FB0
    Push(c, c.edi);  // 00525ADC push edi
    Push(c, c.edi);  // 00525ADD push edi
    Push(c, c.edi);  // 00525ADE push edi
    Push(c, c.edi);  // 00525ADF push edi
    W8(c.esp + 0x74u, uint8_t(0x3u));  // 00525AE0 mov byte ptr [esp+0x74], 0x03
    W8(c.esp + 0x3Fu, uint8_t(0x1u));  // 00525AE5 mov byte ptr [esp+0x3F], 0x01
    W32(c.eax, c.ecx);  // 00525AEA mov [eax], ecx
    CallAt(c, 0x0052FD10, 0x00525AF1);  // 00525AEC call 0x0052FD10
    c.esp = c.esp + 0x2Cu;  // 00525AF1 add esp, 0x2C
    c.ecx = c.esp + 0x18u;  // 00525AF4 lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 00525AF8 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x00525B02);  // 00525AFD call 0x0011D640
    c.eax = R32(0x921DBCu);  // 00525B02 mov eax, [0x00921DBC]
    if (c.eax != c.edi) {  // 00525B09 jz 0x00525B10
        c.ecx = c.eax + 0x4u;  // 00525B0B lea ecx, [eax+0x04]
        goto loc_00525B12;  // 00525B0E jmp 0x00525B12
    }
    c.ecx = 0u;  // 00525B10 xor ecx, ecx
loc_00525B12:
    c.edx = R32(c.ecx);  // 00525B12 mov edx, [ecx]
    c.eax = 0xE8FD47E0u;  // 00525B14 mov eax, 0xE8FD47E0
    Push(c, c.eax);  // 00525B19 push eax
    Push(c, c.ecx);  // 00525B1A push ecx
    c.eax = c.esp;  // 00525B1B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00525B1D mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 00525B21 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00525B28);  // 00525B23 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00525B28 add esp, 0x08
    W32(c.esp + 0x34u, c.edi);  // 00525B2B mov [esp+0x34], edi
    W32(c.esp + 0x38u, c.edi);  // 00525B2F mov [esp+0x38], edi
    W32(c.esp + 0x3Cu, c.edi);  // 00525B33 mov [esp+0x3C], edi
    c.ecx = R32(0x921DBCu);  // 00525B37 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x34u;  // 00525B3D lea eax, [esp+0x34]
    Push(c, c.eax);  // 00525B41 push eax
    c.ecx = c.ecx + 0x960u;  // 00525B42 add ecx, 0x960
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 00525B48 mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0045C270, 0x00525B52);  // 00525B4D call 0x0045C270
    Push(c, 0x802134u);  // 00525B52 push 0x802134
    c.ecx = c.esp + 0x1Cu;  // 00525B57 lea ecx, [esp+0x1C]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 00525B5B mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011EB50, 0x00525B65);  // 00525B60 call 0x0011EB50
    Push(c, c.edi);  // 00525B65 push edi
    Push(c, c.edi);  // 00525B66 push edi
    Push(c, c.edi);  // 00525B67 push edi
    c.ecx = c.esp + 0x24u;  // 00525B68 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00525B6C push 0xD786B4C
    Push(c, c.ecx);  // 00525B71 push ecx
    W8(c.esp + 0x5Cu, uint8_t(0x5u));  // 00525B72 mov byte ptr [esp+0x5C], 0x05
    CallAt(c, R32(0x9221C4u), 0x00525B7D);  // 00525B77 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00525B7D add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00525B80 lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.eax);  // 00525B84 mov [esp+0x14], eax
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 00525B88 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x00525B92);  // 00525B8D call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 00525B92 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x14u;  // 00525B98 lea edx, [esp+0x14]
    c.ecx = c.ecx + 0x960u;  // 00525B9C add ecx, 0x960
    Push(c, c.edx);  // 00525BA2 push edx
    CallAt(c, 0x00015B50, 0x00525BA8);  // 00525BA3 call 0x00015B50
    Push(c, 0x802114u);  // 00525BA8 push 0x802114
    c.ecx = c.esp + 0x1Cu;  // 00525BAD lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00525BB6);  // 00525BB1 call 0x0011EB50
    Push(c, c.edi);  // 00525BB6 push edi
    Push(c, c.edi);  // 00525BB7 push edi
    Push(c, c.edi);  // 00525BB8 push edi
    c.eax = c.esp + 0x24u;  // 00525BB9 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00525BBD push 0xD786B4C
    Push(c, c.eax);  // 00525BC2 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x6u));  // 00525BC3 mov byte ptr [esp+0x5C], 0x06
    CallAt(c, R32(0x9221C4u), 0x00525BCE);  // 00525BC8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00525BCE add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00525BD1 lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.eax);  // 00525BD5 mov [esp+0x14], eax
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 00525BD9 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x00525BE3);  // 00525BDE call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 00525BE3 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x14u;  // 00525BE9 lea edx, [esp+0x14]
    c.ecx = c.ecx + 0x960u;  // 00525BED add ecx, 0x960
    Push(c, c.edx);  // 00525BF3 push edx
    CallAt(c, 0x00015B50, 0x00525BF9);  // 00525BF4 call 0x00015B50
    Push(c, 0x8020F4u);  // 00525BF9 push 0x8020F4
    c.ecx = c.esp + 0x1Cu;  // 00525BFE lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00525C07);  // 00525C02 call 0x0011EB50
    Push(c, c.edi);  // 00525C07 push edi
    Push(c, c.edi);  // 00525C08 push edi
    Push(c, c.edi);  // 00525C09 push edi
    c.eax = c.esp + 0x24u;  // 00525C0A lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00525C0E push 0xD786B4C
    Push(c, c.eax);  // 00525C13 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x7u));  // 00525C14 mov byte ptr [esp+0x5C], 0x07
    CallAt(c, R32(0x9221C4u), 0x00525C1F);  // 00525C19 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00525C1F add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00525C22 lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.eax);  // 00525C26 mov [esp+0x14], eax
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 00525C2A mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x00525C34);  // 00525C2F call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 00525C34 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x14u;  // 00525C3A lea edx, [esp+0x14]
    c.ecx = c.ecx + 0x960u;  // 00525C3E add ecx, 0x960
    Push(c, c.edx);  // 00525C44 push edx
    CallAt(c, 0x00015B50, 0x00525C4A);  // 00525C45 call 0x00015B50
    Push(c, 0x8020D4u);  // 00525C4A push 0x8020D4
    c.ecx = c.esp + 0x1Cu;  // 00525C4F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00525C58);  // 00525C53 call 0x0011EB50
    Push(c, c.edi);  // 00525C58 push edi
    Push(c, c.edi);  // 00525C59 push edi
    Push(c, c.edi);  // 00525C5A push edi
    c.eax = c.esp + 0x24u;  // 00525C5B lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00525C5F push 0xD786B4C
    Push(c, c.eax);  // 00525C64 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x8u));  // 00525C65 mov byte ptr [esp+0x5C], 0x08
    CallAt(c, R32(0x9221C4u), 0x00525C70);  // 00525C6A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00525C70 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00525C73 lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.eax);  // 00525C77 mov [esp+0x14], eax
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 00525C7B mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x00525C85);  // 00525C80 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 00525C85 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x14u;  // 00525C8B lea edx, [esp+0x14]
    c.ecx = c.ecx + 0x960u;  // 00525C8F add ecx, 0x960
    Push(c, c.edx);  // 00525C95 push edx
    CallAt(c, 0x00015B50, 0x00525C9B);  // 00525C96 call 0x00015B50
    Push(c, 0x82DDA8u);  // 00525C9B push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00525CA0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00525CA9);  // 00525CA4 call 0x0011EB50
    SetLow8(c.ebx, 0x9u);  // 00525CA9 mov bl, 0x09
    Push(c, 0x8017E8u);  // 00525CAB push 0x8017E8
    c.ecx = c.esp + 0x1Cu;  // 00525CB0 lea ecx, [esp+0x1C]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00525CB4 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011EB50, 0x00525CBD);  // 00525CB8 call 0x0011EB50
    Push(c, c.edi);  // 00525CBD push edi
    Push(c, c.edi);  // 00525CBE push edi
    c.eax = c.esp + 0x1Cu;  // 00525CBF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00525CC3 push eax
    c.ecx = c.esp + 0x24u;  // 00525CC4 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00525CC8 push ecx
    W8(c.esp + 0x58u, uint8_t(0xAu));  // 00525CC9 mov byte ptr [esp+0x58], 0x0A
    CallAt(c, R32(0x9221D0u), 0x00525CD4);  // 00525CCE call [0x009221D0]
    c.esi = R32(0x921DBCu);  // 00525CD4 mov esi, [0x00921DBC]
    c.esi = c.esi + 0x960u;  // 00525CDA add esi, 0x960
    c.ebp = c.eax;  // 00525CE0 mov ebp, eax
    c.eax = R32(c.esi + 0x8u);  // 00525CE2 mov eax, [esi+0x08]
    c.esp = c.esp + 0x10u;  // 00525CE5 add esp, 0x10
    if (c.eax <= c.edi) {  // 00525CEA jnbe 0x00525CF7
        Push(c, 0x4u);  // 00525CEC push 0x04
        Push(c, 0x1u);  // 00525CEE push 0x01
        c.ecx = c.esi;  // 00525CF0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00525CF7);  // 00525CF2 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00525CF7 mov esi, [esi]
    c.esi = R32(c.esi);  // 00525CF9 mov esi, [esi]
    Push(c, c.esi);  // 00525CFB push esi
    CallAt(c, 0x0011DB20, 0x00525D01);  // 00525CFC call 0x0011DB20
    c.esi = c.eax;  // 00525D01 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00525D03 add esp, 0x04
    if (c.esi == c.edi) {  // 00525D08 jnz 0x00525D0F
        c.esi = 0x922E94u;  // 00525D0A mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 00525D0F push 0xFD2768EA
    c.ecx = c.esi;  // 00525D14 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00525D1B);  // 00525D16 call 0x0011DB70
    if (c.eax == c.edi) {  // 00525D1D jnz 0x00525D2D
        Push(c, 0xFFFFFFFFu);  // 00525D1F push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 00525D21 push 0xFD2768EA
        c.ecx = c.esi;  // 00525D26 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00525D2D);  // 00525D28 call 0x0011EA10
    }
    c.ecx = c.esp + 0x18u;  // 00525D2D lea ecx, [esp+0x18]
    W32(c.eax, c.ebp);  // 00525D31 mov [eax], ebp
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 00525D33 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x00525D3C);  // 00525D37 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00525D3C lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 00525D40 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x00525D4A);  // 00525D45 call 0x0011D640
    c.esi = R32(0x921DBCu);  // 00525D4A mov esi, [0x00921DBC]
    c.eax = R32(c.esi + 0x968u);  // 00525D50 mov eax, [esi+0x968]
    c.esi = c.esi + 0x960u;  // 00525D56 add esi, 0x960
    if (c.eax <= c.edi) {  // 00525D5E jnbe 0x00525D6B
        Push(c, 0x4u);  // 00525D60 push 0x04
        Push(c, 0x1u);  // 00525D62 push 0x01
        c.ecx = c.esi;  // 00525D64 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00525D6B);  // 00525D66 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00525D6B mov esi, [esi]
    c.esi = R32(c.esi);  // 00525D6D mov esi, [esi]
    Push(c, 0x10u);  // 00525D6F push 0x10
    CallAt(c, R32(0x922928u), 0x00525D77);  // 00525D71 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00525D77 add esp, 0x04
    if (c.eax != c.edi) {  // 00525D7C jz 0x00525D94
        W32(c.eax, 0x7F4ADCu);  // 00525D7E mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x5211B0u);  // 00525D84 mov dword ptr [eax+0x04], 0x5211B0
        W32(c.eax + 0x8u, c.esi);  // 00525D8B mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 00525D8E mov byte ptr [eax+0x0C], 0x00
        goto loc_00525D96;  // 00525D92 jmp 0x00525D96
    }
    c.eax = 0u;  // 00525D94 xor eax, eax
loc_00525D96:
    Push(c, c.edi);  // 00525D96 push edi
    Push(c, c.eax);  // 00525D97 push eax
    Push(c, c.esi);  // 00525D98 push esi
    Push(c, c.edi);  // 00525D99 push edi
    Push(c, c.edi);  // 00525D9A push edi
    Push(c, c.edi);  // 00525D9B push edi
    CallAt(c, R32(0x92216Cu), 0x00525DA2);  // 00525D9C call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00525DA2 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x968u);  // 00525DA7 mov ecx, [eax+0x968]
    c.edx = 0u;  // 00525DAD xor edx, edx
    c.esp = c.esp + 0x18u;  // 00525DAF add esp, 0x18
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 00525DB4 setnle dl
    c.ecx = c.edx;  // 00525DB7 mov ecx, edx
    if (c.ecx == c.edi) goto loc_00525F50;  // 00525DBB jz 0x00525F50
    c.esi = 0x1u;  // 00525DC1 mov esi, 0x01
    goto loc_00525DD0;  // 00525DC6 jmp 0x00525DD0
loc_00525DD0:
    c.ecx = R32(c.eax + 0x968u);  // 00525DD0 mov ecx, [eax+0x968]
    c.ebp = c.eax + 0x960u;  // 00525DD6 lea ebp, [eax+0x960]
    c.eax = c.esi - 0x1u;  // 00525DDC lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00525DE1 jb 0x00525DEF
        c.eax = c.esi + 0x3u;  // 00525DE3 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00525DE6 push eax
        Push(c, c.esi);  // 00525DE7 push esi
        c.ecx = c.ebp;  // 00525DE8 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x00525DEF);  // 00525DEA call 0x00015A90
    }
    c.ecx = R32(c.ebp);  // 00525DEF mov ecx, [ebp]
    c.edx = c.esp + 0x18u;  // 00525DF2 lea edx, [esp+0x18]
    c.ecx = c.ecx + c.edi;  // 00525DF6 add ecx, edi
    Push(c, c.edx);  // 00525DF8 push edx
    CallAt(c, 0x0011A0D0, 0x00525DFE);  // 00525DF9 call 0x0011A0D0
    Push(c, 0x800940u);  // 00525DFE push 0x800940
    Push(c, c.eax);  // 00525E03 push eax
    W8(c.esp + 0x50u, uint8_t(0xBu));  // 00525E04 mov byte ptr [esp+0x50], 0x0B
    CallAt(c, 0x0011D7C0, 0x00525E0E);  // 00525E09 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00525E0E add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00525E11 lea ecx, [esp+0x18]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00525E15 mov bl, al
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 00525E17 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x00525E21);  // 00525E1C call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00525E23 jz 0x00525F2B
        c.ebp = R32(0x921DBCu);  // 00525E29 mov ebp, [0x00921DBC]
        c.eax = R32(c.ebp + 0x968u);  // 00525E2F mov eax, [ebp+0x968]
        c.ebp = c.ebp + 0x960u;  // 00525E35 add ebp, 0x960
        c.ebx = c.esi - 0x1u;  // 00525E3B lea ebx, [esi-0x01]
        if (c.ebx >= c.eax) {  // 00525E40 jb 0x00525E4E
            c.eax = c.esi + 0x3u;  // 00525E42 lea eax, [esi+0x03]
            Push(c, c.eax);  // 00525E45 push eax
            Push(c, c.esi);  // 00525E46 push esi
            c.ecx = c.ebp;  // 00525E47 mov ecx, ebp
            CallAt(c, 0x00015A90, 0x00525E4E);  // 00525E49 call 0x00015A90
        }
        c.eax = R32(c.ebp);  // 00525E4E mov eax, [ebp]
        c.ecx = R32(c.eax + c.edi * 1);  // 00525E51 mov ecx, [eax+edi*1]
        c.eax = c.eax + c.edi;  // 00525E54 add eax, edi
        Push(c, 0xF4240u);  // 00525E56 push 0xF4240
        Push(c, c.ecx);  // 00525E5B push ecx
        CallAt(c, R32(0x922B94u), 0x00525E62);  // 00525E5C call [0x00922B94]
        c.ecx = R32(0x921DBCu);  // 00525E62 mov ecx, [0x00921DBC]
        c.eax = R32(c.ecx + 0x980u);  // 00525E68 mov eax, [ecx+0x980]
        c.esp = c.esp + 0x8u;  // 00525E6E add esp, 0x08
        if (int32_t(c.eax) < int32_t(0x2u)) {  // 00525E74 jnl 0x00525EAF
            c.eax = R32(c.ecx + 0x968u);  // 00525E76 mov eax, [ecx+0x968]
            ua = c.ebx; ub = c.eax;
            c.ebp = c.ecx + 0x960u;  // 00525E7E lea ebp, [ecx+0x960]
            if (ua >= ub) {  // 00525E84 jb 0x00525E98
                c.edx = c.esi + 0x3u;  // 00525E86 lea edx, [esi+0x03]
                Push(c, c.edx);  // 00525E89 push edx
                Push(c, c.esi);  // 00525E8A push esi
                c.ecx = c.ebp;  // 00525E8B mov ecx, ebp
                CallAt(c, 0x00015A90, 0x00525E92);  // 00525E8D call 0x00015A90
                c.ecx = R32(0x921DBCu);  // 00525E92 mov ecx, [0x00921DBC]
            }
            c.eax = R32(c.ebp);  // 00525E98 mov eax, [ebp]
            c.eax = c.eax + c.edi;  // 00525E9B add eax, edi
            c.ecx = c.ecx + 0x978u;  // 00525E9D add ecx, 0x978
            Push(c, c.eax);  // 00525EA3 push eax
            CallAt(c, 0x00015B50, 0x00525EA9);  // 00525EA4 call 0x00015B50
            c.ecx = R32(0x921DBCu);  // 00525EA9 mov ecx, [0x00921DBC]
        }
        c.eax = R32(c.ecx + 0x968u);  // 00525EAF mov eax, [ecx+0x968]
        ua = c.ebx; ub = c.eax;
        c.ebp = c.ecx + 0x960u;  // 00525EB7 lea ebp, [ecx+0x960]
        if (ua >= ub) {  // 00525EBD jb 0x00525ECB
            c.eax = c.esi + 0x3u;  // 00525EBF lea eax, [esi+0x03]
            Push(c, c.eax);  // 00525EC2 push eax
            Push(c, c.esi);  // 00525EC3 push esi
            c.ecx = c.ebp;  // 00525EC4 mov ecx, ebp
            CallAt(c, 0x00015A90, 0x00525ECB);  // 00525EC6 call 0x00015A90
        }
        c.eax = R32(c.ebp);  // 00525ECB mov eax, [ebp]
        c.edx = R32(c.eax + c.edi * 1);  // 00525ECE mov edx, [eax+edi*1]
        Push(c, c.ecx);  // 00525ED1 push ecx
        c.eax = c.eax + c.edi;  // 00525ED2 add eax, edi
        c.ecx = c.esp;  // 00525ED4 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00525ED6 mov [esp+0x18], esp
        W32(c.ecx, c.edx);  // 00525EDA mov [ecx], edx
        CallAt(c, 0x00134E60, 0x00525EE1);  // 00525EDC call 0x00134E60
        c.ebp = R32(0x921DBCu);  // 00525EE1 mov ebp, [0x00921DBC]
        c.eax = R32(c.ebp + 0x968u);  // 00525EE7 mov eax, [ebp+0x968]
        c.ebp = c.ebp + 0x960u;  // 00525EED add ebp, 0x960
        c.esp = c.esp + 0x4u;  // 00525EF3 add esp, 0x04
        if (c.ebx >= c.eax) {  // 00525EF8 jb 0x00525F06
            c.eax = c.esi + 0x3u;  // 00525EFA lea eax, [esi+0x03]
            Push(c, c.eax);  // 00525EFD push eax
            Push(c, c.esi);  // 00525EFE push esi
            c.ecx = c.ebp;  // 00525EFF mov ecx, ebp
            CallAt(c, 0x00015A90, 0x00525F06);  // 00525F01 call 0x00015A90
        }
        c.eax = R32(c.ebp);  // 00525F06 mov eax, [ebp]
        c.edx = R32(c.eax + c.edi * 1);  // 00525F09 mov edx, [eax+edi*1]
        Push(c, c.ecx);  // 00525F0C push ecx
        c.eax = c.eax + c.edi;  // 00525F0D add eax, edi
        c.ecx = c.esp;  // 00525F0F mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00525F11 mov [esp+0x18], esp
        W32(c.ecx, c.edx);  // 00525F15 mov [ecx], edx
        CallAt(c, 0x00129ED0, 0x00525F1C);  // 00525F17 call 0x00129ED0
        LoadSS(c, 0, R32(0x83EBECu));  // 00525F1C movss xmm0, dword ptr [0x0083EBEC]
        c.esp = c.esp + 0x4u;  // 00525F24 add esp, 0x04
        W32(c.eax, c.xmm[0].u[0]);  // 00525F27 movss [eax], xmm0
    }
    c.eax = R32(0x921DBCu);  // 00525F2B mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x968u);  // 00525F30 mov ecx, [eax+0x968]
    c.esi = c.esi + 1u;  // 00525F36 inc esi
    c.ebx = 0u;  // 00525F37 xor ebx, ebx
    c.edi = c.edi + 0x4u;  // 00525F39 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00525F3C lea edx, [esi-0x01]
    SetLow8(c.ebx, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00525F41 setl bl
    c.ecx = c.ebx;  // 00525F44 mov ecx, ebx
    if (c.ecx != 0) goto loc_00525DD0;  // 00525F48 jnz 0x00525DD0
    c.edi = 0u;  // 00525F4E xor edi, edi
loc_00525F50:
    c.esi = R32(c.eax + 0x4u);  // 00525F50 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 00525F53 push 0x0C
    CallAt(c, R32(0x922928u), 0x00525F5B);  // 00525F55 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00525F5B add esp, 0x04
    if (c.eax != c.edi) {  // 00525F60 jz 0x00525F74
        W32(c.eax, 0x7F5BA0u);  // 00525F62 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x522D10u);  // 00525F68 mov dword ptr [eax+0x04], 0x522D10
        W32(c.eax + 0x8u, c.esi);  // 00525F6F mov [eax+0x08], esi
        goto loc_00525F76;  // 00525F72 jmp 0x00525F76
    }
    c.eax = 0u;  // 00525F74 xor eax, eax
loc_00525F76:
    Push(c, c.edi);  // 00525F76 push edi
    Push(c, c.eax);  // 00525F77 push eax
    Push(c, c.esi);  // 00525F78 push esi
    Push(c, c.edi);  // 00525F79 push edi
    Push(c, c.edi);  // 00525F7A push edi
    Push(c, c.edi);  // 00525F7B push edi
    CallAt(c, R32(0x92216Cu), 0x00525F82);  // 00525F7C call [0x0092216C]
    c.ebx = R32(c.esp + 0x34u);  // 00525F82 mov ebx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 00525F86 add esp, 0x18
    ua = c.ebx; ub = c.edi;
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 00525F8B mov byte ptr [esp+0x48], 0x00
    if (ua == ub) goto loc_00525FB7;  // 00525F90 jz 0x00525FB7
    c.eax = R32(c.esp + 0x24u);  // 00525F92 mov eax, [esp+0x24]
    c.ebp = c.ebx + c.eax * 4;  // 00525F96 lea ebp, [ebx+eax*4]
    ua = c.ebx; ub = c.ebp;
    c.esi = c.ebx;  // 00525F9B mov esi, ebx
    if (ua == ub) goto loc_00525FAE;  // 00525F9D jz 0x00525FAE
loc_00525FA0:
    c.ecx = c.esi;  // 00525FA0 mov ecx, esi
    CallAt(c, 0x0011D640, 0x00525FA7);  // 00525FA2 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 00525FA7 add esi, 0x04
    if (c.esi != c.ebp) goto loc_00525FA0;  // 00525FAC jnz 0x00525FA0
loc_00525FAE:
    Push(c, c.ebx);  // 00525FAE push ebx
    CallAt(c, 0x002F5E10, 0x00525FB4);  // 00525FAF call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00525FB4 add esp, 0x04
loc_00525FB7:
    c.ebx = R32(c.esp + 0x28u);  // 00525FB7 mov ebx, [esp+0x28]
    ua = c.ebx; ub = c.edi;
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 00525FBD mov dword ptr [esp+0x48], 0xFFFFFFFF
    if (ua == ub) goto loc_00525FEB;  // 00525FC5 jz 0x00525FEB
    c.ecx = R32(c.esp + 0x30u);  // 00525FC7 mov ecx, [esp+0x30]
    c.edi = c.ebx + c.ecx * 4;  // 00525FCB lea edi, [ebx+ecx*4]
    ua = c.ebx; ub = c.edi;
    c.esi = c.ebx;  // 00525FD0 mov esi, ebx
    if (ua == ub) goto loc_00525FE2;  // 00525FD2 jz 0x00525FE2
loc_00525FD4:
    c.ecx = c.esi;  // 00525FD4 mov ecx, esi
    CallAt(c, 0x0011D640, 0x00525FDB);  // 00525FD6 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 00525FDB add esi, 0x04
    if (c.esi != c.edi) goto loc_00525FD4;  // 00525FE0 jnz 0x00525FD4
loc_00525FE2:
    Push(c, c.ebx);  // 00525FE2 push ebx
    CallAt(c, 0x002F5E10, 0x00525FE8);  // 00525FE3 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00525FE8 add esp, 0x04
loc_00525FEB:
    c.ecx = R32(c.esp + 0x40u);  // 00525FEB mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 00525FEF pop edi
    c.esi = Pop(c);  // 00525FF0 pop esi
    c.ebp = Pop(c);  // 00525FF1 pop ebp
    W32(c.fs_base, c.ecx);  // 00525FF2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00525FF9 pop ebx
    c.esp = c.esp + 0x3Cu;  // 00525FFA add esp, 0x3C
    return Ret(c);  // 00525FFD ret
}

// BroLvl_kasserine_pass_Event3TankBattle_WaitTillLoop_526840 (00526840): the texts targetname, wait_node, wait_node_and_fire, event3_co_spot, event3_denley_spot, KPA_E02L01_HAW_ManThatGun, destroyme_stuart, destroyme_halftrack, v_M3A1_Halftrack_75mm_d1; calls BroLvl_kasserine_pass_WaitOnObject_4FB4F0, BroLvl_kasserine_pass_SpawnLevelJeep, BroLvl_kasserine_pass_SpawnDestroyMeVehicles, BroLvl_kasserine_pass_SpawnEvent2Panzer, Scr_WaitTill, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrHandle_GetString2AE8, ScriptString_Release, ScriptString_FromText, ScrHandle_GetString2B10, ScriptString_Equals, Scr_Wait, ScrField_Slot_D6EAFAD9, ScriptString_SetText, BroLvl_kasserine_pass_ActivateDestroyTanksObjective; the script interface's 0x922928, 0x92216C, 0x9221D0, 0x9221A4, 0x92287C, 0x922880, 0x922570, 0x922DF4, 0x9221CC, 0x922688, 0x92220C, 0x9221C4, 0x9228B0, 0x922548; a loop; an SEH frame
void BroLvl_kasserine_pass_Event3TankBattle_WaitTillLoop_526840(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00526840 push 0xFFFFFFFF
    Push(c, 0x348E09u);  // 00526842 push 0x348E09
    c.eax = R32(c.fs_base);  // 00526847 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052684D push eax
    W32(c.fs_base, c.esp);  // 0052684E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 00526855 sub esp, 0x30
    Push(c, c.ebx);  // 00526858 push ebx
    Push(c, c.ebp);  // 00526859 push ebp
    W32(c.esp + 0x10u, 0x0u);  // 0052685A mov dword ptr [esp+0x10], 0x00
    c.eax = R32(0x921DBCu);  // 00526862 mov eax, [0x00921DBC]
    ua = c.eax;
    Push(c, c.esi);  // 00526869 push esi
    Push(c, c.edi);  // 0052686A push edi
    if (ua != 0) {  // 0052686B jz 0x00526872
        c.eax = c.eax + 0x4u;  // 0052686D add eax, 0x04
        goto loc_00526874;  // 00526870 jmp 0x00526874
    }
    c.eax = 0u;  // 00526872 xor eax, eax
loc_00526874:
    c.esi = R32(c.eax);  // 00526874 mov esi, [eax]
    Push(c, 0xCu);  // 00526876 push 0x0C
    CallAt(c, R32(0x922928u), 0x0052687E);  // 00526878 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052687E add esp, 0x04
    if (c.eax != 0) {  // 00526883 jz 0x00526897
        W32(c.eax, 0x7F5BA0u);  // 00526885 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EF1E0u);  // 0052688B mov dword ptr [eax+0x04], 0x4EF1E0
        W32(c.eax + 0x8u, c.esi);  // 00526892 mov [eax+0x08], esi
        goto loc_00526899;  // 00526895 jmp 0x00526899
    }
    c.eax = 0u;  // 00526897 xor eax, eax
loc_00526899:
    Push(c, 0x0u);  // 00526899 push 0x00
    Push(c, c.eax);  // 0052689B push eax
    Push(c, c.esi);  // 0052689C push esi
    Push(c, 0x0u);  // 0052689D push 0x00
    Push(c, 0x0u);  // 0052689F push 0x00
    Push(c, 0x0u);  // 005268A1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005268A9);  // 005268A3 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 005268A9 add esp, 0x14
    c.eax = c.esp;  // 005268AC mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 005268AE mov [esp+0x40], esp
    Push(c, c.ecx);  // 005268B2 push ecx
    W8(c.eax, uint8_t(0x1u));  // 005268B3 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 005268B6 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 005268B8 mov [esp+0x44], esp
    W32(c.eax, 0x1u);  // 005268BC mov dword ptr [eax], 0x01
    CallAt(c, 0x004FB4F0, 0x005268C7);  // 005268C2 call 0x004FB4F0
    c.esp = c.esp + 0x8u;  // 005268C7 add esp, 0x08
    CallAt(c, 0x004FC1D0, 0x005268CF);  // 005268CA call 0x004FC1D0
    c.eax = R32(0x921DBCu);  // 005268CF mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 005268D6 jz 0x005268DD
        c.ecx = c.eax + 0x4u;  // 005268D8 lea ecx, [eax+0x04]
        goto loc_005268DF;  // 005268DB jmp 0x005268DF
    }
    c.ecx = 0u;  // 005268DD xor ecx, ecx
loc_005268DF:
    Push(c, c.ecx);  // 005268DF push ecx
    c.ecx = R32(c.ecx);  // 005268E0 mov ecx, [ecx]
    c.eax = c.esp;  // 005268E2 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 005268E4 mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 005268E8 mov [eax], ecx
    CallAt(c, 0x004F3EB0, 0x005268EF);  // 005268EA call 0x004F3EB0
    c.eax = R32(0x921DBCu);  // 005268EF mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 005268F4 add esp, 0x04
    if (c.eax != 0) {  // 005268F9 jz 0x00526900
        c.ecx = c.eax + 0x4u;  // 005268FB lea ecx, [eax+0x04]
        goto loc_00526902;  // 005268FE jmp 0x00526902
    }
    c.ecx = 0u;  // 00526900 xor ecx, ecx
loc_00526902:
    c.edx = R32(c.ecx);  // 00526902 mov edx, [ecx]
    Push(c, c.ecx);  // 00526904 push ecx
    c.eax = c.esp;  // 00526905 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00526907 mov [esp+0x40], esp
    W32(c.eax, c.edx);  // 0052690B mov [eax], edx
    CallAt(c, 0x004FF1D0, 0x00526912);  // 0052690D call 0x004FF1D0
    c.eax = R32(0x921DBCu);  // 00526912 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 00526917 add esp, 0x04
    if (c.eax != 0) {  // 0052691C jz 0x00526923
        c.eax = c.eax + 0x4u;  // 0052691E add eax, 0x04
        goto loc_00526925;  // 00526921 jmp 0x00526925
    }
    c.eax = 0u;  // 00526923 xor eax, eax
loc_00526925:
    c.esi = R32(c.eax);  // 00526925 mov esi, [eax]
    Push(c, 0xCu);  // 00526927 push 0x0C
    CallAt(c, R32(0x922928u), 0x0052692F);  // 00526929 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052692F add esp, 0x04
    if (c.eax != 0) {  // 00526934 jz 0x00526948
        W32(c.eax, 0x7F5BA0u);  // 00526936 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EF470u);  // 0052693C mov dword ptr [eax+0x04], 0x4EF470
        W32(c.eax + 0x8u, c.esi);  // 00526943 mov [eax+0x08], esi
        goto loc_0052694A;  // 00526946 jmp 0x0052694A
    }
    c.eax = 0u;  // 00526948 xor eax, eax
loc_0052694A:
    Push(c, 0x0u);  // 0052694A push 0x00
    Push(c, c.eax);  // 0052694C push eax
    Push(c, c.esi);  // 0052694D push esi
    Push(c, 0x0u);  // 0052694E push 0x00
    Push(c, 0x0u);  // 00526950 push 0x00
    Push(c, 0x0u);  // 00526952 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0052695A);  // 00526954 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 0052695A mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0052695F add esp, 0x18
    if (c.eax != 0) {  // 00526964 jz 0x0052696B
        c.eax = c.eax + 0x4u;  // 00526966 add eax, 0x04
        goto loc_0052696D;  // 00526969 jmp 0x0052696D
    }
    c.eax = 0u;  // 0052696B xor eax, eax
loc_0052696D:
    c.esi = R32(c.eax);  // 0052696D mov esi, [eax]
    Push(c, 0x10u);  // 0052696F push 0x10
    CallAt(c, R32(0x922928u), 0x00526977);  // 00526971 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00526977 add esp, 0x04
    if (c.eax != 0) {  // 0052697C jz 0x00526994
        W32(c.eax, 0x7F4ADCu);  // 0052697E mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x5251F0u);  // 00526984 mov dword ptr [eax+0x04], 0x5251F0
        W32(c.eax + 0x8u, c.esi);  // 0052698B mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 0052698E mov byte ptr [eax+0x0C], 0x00
        goto loc_00526996;  // 00526992 jmp 0x00526996
    }
    c.eax = 0u;  // 00526994 xor eax, eax
loc_00526996:
    Push(c, 0x0u);  // 00526996 push 0x00
    Push(c, c.eax);  // 00526998 push eax
    Push(c, c.esi);  // 00526999 push esi
    Push(c, 0x0u);  // 0052699A push 0x00
    Push(c, 0x0u);  // 0052699C push 0x00
    Push(c, 0x0u);  // 0052699E push 0x00
    CallAt(c, R32(0x92216Cu), 0x005269A6);  // 005269A0 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 005269A6 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 005269AB add esp, 0x18
    if (c.eax != 0) {  // 005269B0 jz 0x005269B7
        c.ecx = c.eax + 0x4u;  // 005269B2 lea ecx, [eax+0x04]
        goto loc_005269B9;  // 005269B5 jmp 0x005269B9
    }
    c.ecx = 0u;  // 005269B7 xor ecx, ecx
loc_005269B9:
    c.eax = 0x4EF39652u;  // 005269B9 mov eax, 0x4EF39652
    Push(c, c.eax);  // 005269BE push eax
    Push(c, c.ecx);  // 005269BF push ecx
    c.ecx = R32(c.ecx);  // 005269C0 mov ecx, [ecx]
    c.eax = c.esp;  // 005269C2 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 005269C4 mov [esp+0x44], esp
    W32(c.eax, c.ecx);  // 005269C8 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005269CF);  // 005269CA call 0x0011E570
    c.ecx = R32(0x921DBCu);  // 005269CF mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x890u);  // 005269D5 mov eax, [ecx+0x890]
    c.edx = 0u;  // 005269DB xor edx, edx
    c.esp = c.esp + 0x8u;  // 005269DD add esp, 0x08
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005269E2 setnle dl
    c.eax = c.edx;  // 005269E5 mov eax, edx
    if (c.eax == 0) goto loc_00526E2D;  // 005269E9 jz 0x00526E2D
    W32(c.esp + 0x1Cu, 0x0u);  // 005269EF mov dword ptr [esp+0x1C], 0x00
    c.ebp = 0x1u;  // 005269F7 mov ebp, 0x01
    c.esp = c.esp;  // 005269FC lea esp, [esp]
loc_00526A00:
    c.esi = c.ecx + 0x888u;  // 00526A00 lea esi, [ecx+0x888]
    c.ecx = R32(c.esi + 0x8u);  // 00526A06 mov ecx, [esi+0x08]
    c.eax = c.ebp - 0x1u;  // 00526A09 lea eax, [ebp-0x01]
    if (c.eax >= c.ecx) {  // 00526A0E jb 0x00526A1C
        c.eax = c.ebp + 0x3u;  // 00526A10 lea eax, [ebp+0x03]
        Push(c, c.eax);  // 00526A13 push eax
        Push(c, c.ebp);  // 00526A14 push ebp
        c.ecx = c.esi;  // 00526A15 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00526A1C);  // 00526A17 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00526A1C mov eax, [esi]
    c.eax = c.eax + R32(c.esp + 0x1Cu);  // 00526A1E add eax, [esp+0x1C]
    c.eax = R32(c.eax);  // 00526A22 mov eax, [eax]
    Push(c, c.eax);  // 00526A24 push eax
    CallAt(c, 0x0011DB20, 0x00526A2A);  // 00526A25 call 0x0011DB20
    c.esi = c.eax;  // 00526A2A mov esi, eax
    c.esp = c.esp + 0x4u;  // 00526A2C add esp, 0x04
    if (c.esi == 0) {  // 00526A31 jnz 0x00526A38
        c.esi = 0x922E94u;  // 00526A33 mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 00526A38 push 0xFD2768EA
    c.ecx = c.esi;  // 00526A3D mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00526A44);  // 00526A3F call 0x0011DB70
    if (c.eax == 0) {  // 00526A46 jnz 0x00526A56
        Push(c, 0xFFFFFFFFu);  // 00526A48 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 00526A4A push 0xFD2768EA
        c.ecx = c.esi;  // 00526A4F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00526A56);  // 00526A51 call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 00526A56 mov ecx, [eax]
    c.edx = c.esp + 0x20u;  // 00526A58 lea edx, [esp+0x20]
    W32(c.esp + 0x14u, c.ecx);  // 00526A5C mov [esp+0x14], ecx
    Push(c, c.edx);  // 00526A60 push edx
    c.ecx = c.esp + 0x18u;  // 00526A61 lea ecx, [esp+0x18]
    CallAt(c, 0x00119BE0, 0x00526A6A);  // 00526A65 call 0x00119BE0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x20u;  // 00526A6D lea ecx, [esp+0x20]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00526A71 setnz bl
    CallAt(c, 0x0011D640, 0x00526A79);  // 00526A74 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00526E01;  // 00526A7B jz 0x00526E01
    c.edi = c.edi | 0xFFFFFFFFu;  // 00526A81 or edi, 0xFFFFFFFF
    c.esi = 0x2u;  // 00526A84 mov esi, 0x02
    c.esp = c.esp;  // 00526A89 lea esp, [esp]
loc_00526A90:
    Push(c, 0x82DDA8u);  // 00526A90 push 0x82DDA8
    c.ecx = c.esp + 0x28u;  // 00526A95 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00526A9E);  // 00526A99 call 0x0011EB50
    c.eax = c.esp + 0x2Cu;  // 00526A9E lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00526AA2 push eax
    c.ecx = c.esp + 0x18u;  // 00526AA3 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, 0x0u);  // 00526AA7 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, 0x00119BE0, 0x00526AB4);  // 00526AAF call 0x00119BE0
    Push(c, 0x0u);  // 00526AB4 push 0x00
    Push(c, 0x0u);  // 00526AB6 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 00526AB8 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00526ABC push ecx
    Push(c, c.eax);  // 00526ABD push eax
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 00526ABE mov byte ptr [esp+0x58], 0x01
    CallAt(c, R32(0x9221D0u), 0x00526AC9);  // 00526AC3 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00526AC9 add esp, 0x10
    c.ecx = c.esp + 0x2Cu;  // 00526ACC lea ecx, [esp+0x2C]
    W32(c.esp + 0x14u, c.eax);  // 00526AD0 mov [esp+0x14], eax
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 00526AD4 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x00526ADE);  // 00526AD9 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 00526ADE lea ecx, [esp+0x24]
    W32(c.esp + 0x48u, c.edi);  // 00526AE2 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x00526AEB);  // 00526AE6 call 0x0011D640
    c.edx = c.esp + 0x38u;  // 00526AEB lea edx, [esp+0x38]
    Push(c, c.edx);  // 00526AEF push edx
    c.ecx = c.esp + 0x18u;  // 00526AF0 lea ecx, [esp+0x18]
    CallAt(c, 0x00119C90, 0x00526AF9);  // 00526AF4 call 0x00119C90
    c.ebx = R32(c.esp + 0x18u);  // 00526AF9 mov ebx, [esp+0x18]
    c.ecx = R32(c.eax);  // 00526AFD mov ecx, [eax]
    c.ebx = c.ebx | 0x1u;  // 00526AFF or ebx, 0x01
    ua = c.ecx;
    W32(c.esp + 0x48u, c.esi);  // 00526B04 mov [esp+0x48], esi
    W32(c.esp + 0x18u, c.ebx);  // 00526B08 mov [esp+0x18], ebx
    if (ua == 0) goto loc_00526B72;  // 00526B0C jz 0x00526B72
    c.eax = c.esp + 0x34u;  // 00526B0E lea eax, [esp+0x34]
    Push(c, c.eax);  // 00526B12 push eax
    c.ecx = c.esp + 0x18u;  // 00526B13 lea ecx, [esp+0x18]
    CallAt(c, 0x00119C90, 0x00526B1C);  // 00526B17 call 0x00119C90
    Push(c, 0x802168u);  // 00526B1C push 0x802168
    c.ebx = c.ebx | c.esi;  // 00526B21 or ebx, esi
    Push(c, c.eax);  // 00526B23 push eax
    W32(c.esp + 0x50u, 0x3u);  // 00526B24 mov dword ptr [esp+0x50], 0x03
    W32(c.esp + 0x20u, c.ebx);  // 00526B2C mov [esp+0x20], ebx
    CallAt(c, 0x0011D7C0, 0x00526B35);  // 00526B30 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00526B35 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 00526B3A jnz 0x00526B6B
        c.ecx = c.esp + 0x30u;  // 00526B3C lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 00526B40 push ecx
        c.ecx = c.esp + 0x18u;  // 00526B41 lea ecx, [esp+0x18]
        CallAt(c, 0x00119C90, 0x00526B4A);  // 00526B45 call 0x00119C90
        Push(c, 0x802154u);  // 00526B4A push 0x802154
        c.ebx = c.ebx | 0x4u;  // 00526B4F or ebx, 0x04
        Push(c, c.eax);  // 00526B52 push eax
        W32(c.esp + 0x50u, 0x4u);  // 00526B53 mov dword ptr [esp+0x50], 0x04
        W32(c.esp + 0x20u, c.ebx);  // 00526B5B mov [esp+0x20], ebx
        CallAt(c, 0x0011D7C0, 0x00526B64);  // 00526B5F call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 00526B64 add esp, 0x08
        if ((c.eax & 0xFF) == 0) goto loc_00526B72;  // 00526B69 jz 0x00526B72
    }
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 00526B6B mov byte ptr [esp+0x13], 0x01
    goto loc_00526B77;  // 00526B70 jmp 0x00526B77
loc_00526B72:
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 00526B72 mov byte ptr [esp+0x13], 0x00
loc_00526B77:
    ua = (c.ebx & 0xFF); ub = 0x4u;
    W32(c.esp + 0x48u, 0x3u);  // 00526B7A mov dword ptr [esp+0x48], 0x03
    if ((ua & ub) != 0) {  // 00526B82 jz 0x00526B94
        c.ebx = c.ebx & 0xFFFFFFFBu;  // 00526B84 and ebx, 0xFFFFFFFB
        c.ecx = c.esp + 0x30u;  // 00526B87 lea ecx, [esp+0x30]
        W32(c.esp + 0x18u, c.ebx);  // 00526B8B mov [esp+0x18], ebx
        CallAt(c, 0x0011D640, 0x00526B94);  // 00526B8F call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x48u, c.esi);  // 00526B97 mov [esp+0x48], esi
    if ((ua & ub) != 0) {  // 00526B9B jz 0x00526BAD
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 00526B9D and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x34u;  // 00526BA0 lea ecx, [esp+0x34]
        W32(c.esp + 0x18u, c.ebx);  // 00526BA4 mov [esp+0x18], ebx
        CallAt(c, 0x0011D640, 0x00526BAD);  // 00526BA8 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x48u, c.edi);  // 00526BB0 mov [esp+0x48], edi
    if ((ua & ub) != 0) {  // 00526BB4 jz 0x00526BC6
        c.ebx = c.ebx & 0xFFFFFFFEu;  // 00526BB6 and ebx, 0xFFFFFFFE
        c.ecx = c.esp + 0x38u;  // 00526BB9 lea ecx, [esp+0x38]
        W32(c.esp + 0x18u, c.ebx);  // 00526BBD mov [esp+0x18], ebx
        CallAt(c, 0x0011D640, 0x00526BC6);  // 00526BC1 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 00526BC6 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) {  // 00526BCC jnz 0x00526BF8
        c.edx = c.esp + 0x20u;  // 00526BCE lea edx, [esp+0x20]
        Push(c, c.edx);  // 00526BD2 push edx
        c.ecx = c.esp + 0x18u;  // 00526BD3 lea ecx, [esp+0x18]
        CallAt(c, 0x00119BE0, 0x00526BDC);  // 00526BD7 call 0x00119BE0
        ua = R32(c.eax); ub = 0x0u;
        c.ecx = c.esp + 0x20u;  // 00526BDF lea ecx, [esp+0x20]
        SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00526BE3 setnz bl
        CallAt(c, 0x0011D640, 0x00526BEB);  // 00526BE6 call 0x0011D640
        if ((c.ebx & 0xFF) != 0) goto loc_00526A90;  // 00526BED jnz 0x00526A90
        goto loc_00526E01;  // 00526BF3 jmp 0x00526E01
    }
    Push(c, 0x82DDA8u);  // 00526BF8 push 0x82DDA8
    c.ecx = c.esp + 0x2Cu;  // 00526BFD lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00526C06);  // 00526C01 call 0x0011EB50
    c.eax = c.esp + 0x3Cu;  // 00526C06 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00526C0A push eax
    c.ecx = c.esp + 0x18u;  // 00526C0B lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, 0x5u);  // 00526C0F mov dword ptr [esp+0x4C], 0x05
    CallAt(c, 0x00119BE0, 0x00526C1C);  // 00526C17 call 0x00119BE0
    Push(c, 0x0u);  // 00526C1C push 0x00
    Push(c, 0x0u);  // 00526C1E push 0x00
    c.ecx = c.esp + 0x30u;  // 00526C20 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00526C24 push ecx
    Push(c, c.eax);  // 00526C25 push eax
    W8(c.esp + 0x58u, uint8_t(0x6u));  // 00526C26 mov byte ptr [esp+0x58], 0x06
    CallAt(c, R32(0x9221D0u), 0x00526C31);  // 00526C2B call [0x009221D0]
    c.esi = R32(0x921DBCu);  // 00526C31 mov esi, [0x00921DBC]
    c.ecx = R32(c.esi + 0x890u);  // 00526C37 mov ecx, [esi+0x890]
    c.esi = c.esi + 0x888u;  // 00526C3D add esi, 0x888
    c.edi = c.eax;  // 00526C43 mov edi, eax
    c.eax = c.ebp - 0x1u;  // 00526C45 lea eax, [ebp-0x01]
    c.esp = c.esp + 0x10u;  // 00526C48 add esp, 0x10
    if (c.eax >= c.ecx) {  // 00526C4D jb 0x00526C5B
        c.edx = c.ebp + 0x3u;  // 00526C4F lea edx, [ebp+0x03]
        Push(c, c.edx);  // 00526C52 push edx
        Push(c, c.ebp);  // 00526C53 push ebp
        c.ecx = c.esi;  // 00526C54 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00526C5B);  // 00526C56 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00526C5B mov esi, [esi]
    c.ebx = R32(c.esp + 0x1Cu);  // 00526C5D mov ebx, [esp+0x1C]
    c.esi = c.esi + c.ebx;  // 00526C61 add esi, ebx
    c.esi = R32(c.esi);  // 00526C63 mov esi, [esi]
    Push(c, c.esi);  // 00526C65 push esi
    CallAt(c, 0x0011DB20, 0x00526C6B);  // 00526C66 call 0x0011DB20
    c.esi = c.eax;  // 00526C6B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00526C6D add esp, 0x04
    if (c.esi == 0) {  // 00526C72 jnz 0x00526C79
        c.esi = 0x922E94u;  // 00526C74 mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 00526C79 push 0xFD2768EA
    c.ecx = c.esi;  // 00526C7E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00526C85);  // 00526C80 call 0x0011DB70
    if (c.eax == 0) {  // 00526C87 jnz 0x00526C97
        Push(c, 0xFFFFFFFFu);  // 00526C89 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 00526C8B push 0xFD2768EA
        c.ecx = c.esi;  // 00526C90 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00526C97);  // 00526C92 call 0x0011EA10
    }
    c.ecx = c.esp + 0x3Cu;  // 00526C97 lea ecx, [esp+0x3C]
    W32(c.eax, c.edi);  // 00526C9B mov [eax], edi
    W8(c.esp + 0x48u, uint8_t(0x5u));  // 00526C9D mov byte ptr [esp+0x48], 0x05
    CallAt(c, 0x0011D640, 0x00526CA7);  // 00526CA2 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 00526CA7 lea ecx, [esp+0x28]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 00526CAB mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00526CB8);  // 00526CB3 call 0x0011D640
    c.esi = R32(0x921DBCu);  // 00526CB8 mov esi, [0x00921DBC]
    c.ecx = R32(c.esi + 0x890u);  // 00526CBE mov ecx, [esi+0x890]
    c.esi = c.esi + 0x888u;  // 00526CC4 add esi, 0x888
    c.eax = c.ebp - 0x1u;  // 00526CCA lea eax, [ebp-0x01]
    if (c.eax >= c.ecx) {  // 00526CCF jb 0x00526CDD
        c.eax = c.ebp + 0x3u;  // 00526CD1 lea eax, [ebp+0x03]
        Push(c, c.eax);  // 00526CD4 push eax
        Push(c, c.ebp);  // 00526CD5 push ebp
        c.ecx = c.esi;  // 00526CD6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00526CDD);  // 00526CD8 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00526CDD mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 00526CDF add eax, ebx
    c.eax = R32(c.eax);  // 00526CE1 mov eax, [eax]
    Push(c, 0xA44F8D6Bu);  // 00526CE3 push 0xA44F8D6B
    Push(c, c.eax);  // 00526CE8 push eax
    CallAt(c, R32(0x9221A4u), 0x00526CEF);  // 00526CE9 call [0x009221A4]
    Push(c, 0x0u);  // 00526CEF push 0x00
    CallAt(c, 0x0011E4F0, 0x00526CF6);  // 00526CF1 call 0x0011E4F0
    c.esi = R32(0x921DBCu);  // 00526CF6 mov esi, [0x00921DBC]
    c.eax = R32(c.esi + 0x890u);  // 00526CFC mov eax, [esi+0x890]
    c.esi = c.esi + 0x888u;  // 00526D02 add esi, 0x888
    c.edi = c.ebp - 0x1u;  // 00526D08 lea edi, [ebp-0x01]
    c.esp = c.esp + 0xCu;  // 00526D0B add esp, 0x0C
    if (c.edi >= c.eax) {  // 00526D10 jb 0x00526D1E
        c.ecx = c.ebp + 0x3u;  // 00526D12 lea ecx, [ebp+0x03]
        Push(c, c.ecx);  // 00526D15 push ecx
        Push(c, c.ebp);  // 00526D16 push ebp
        c.ecx = c.esi;  // 00526D17 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00526D1E);  // 00526D19 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00526D1E mov eax, [esi]
    c.esi = R32(c.eax + c.ebx * 1);  // 00526D20 mov esi, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00526D23 add eax, ebx
    Push(c, 0x10u);  // 00526D25 push 0x10
    CallAt(c, R32(0x922928u), 0x00526D2D);  // 00526D27 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00526D2D add esp, 0x04
    if (c.eax != 0) {  // 00526D32 jz 0x00526D4A
        W32(c.eax, 0x7F4ADCu);  // 00526D34 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x5211B0u);  // 00526D3A mov dword ptr [eax+0x04], 0x5211B0
        W32(c.eax + 0x8u, c.esi);  // 00526D41 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 00526D44 mov byte ptr [eax+0x0C], 0x00
        goto loc_00526D4C;  // 00526D48 jmp 0x00526D4C
    }
    c.eax = 0u;  // 00526D4A xor eax, eax
loc_00526D4C:
    Push(c, 0x0u);  // 00526D4C push 0x00
    Push(c, c.eax);  // 00526D4E push eax
    Push(c, c.esi);  // 00526D4F push esi
    Push(c, 0x0u);  // 00526D50 push 0x00
    Push(c, 0x0u);  // 00526D52 push 0x00
    Push(c, 0x0u);  // 00526D54 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00526D5C);  // 00526D56 call [0x0092216C]
    c.esi = R32(0x921DBCu);  // 00526D5C mov esi, [0x00921DBC]
    c.eax = R32(c.esi + 0x890u);  // 00526D62 mov eax, [esi+0x890]
    c.esi = c.esi + 0x888u;  // 00526D68 add esi, 0x888
    c.esp = c.esp + 0x18u;  // 00526D6E add esp, 0x18
    if (c.edi >= c.eax) {  // 00526D73 jb 0x00526D81
        c.edx = c.ebp + 0x3u;  // 00526D75 lea edx, [ebp+0x03]
        Push(c, c.edx);  // 00526D78 push edx
        Push(c, c.ebp);  // 00526D79 push ebp
        c.ecx = c.esi;  // 00526D7A mov ecx, esi
        CallAt(c, 0x00015A90, 0x00526D81);  // 00526D7C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00526D81 mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 00526D83 add eax, ebx
    c.eax = R32(c.eax);  // 00526D85 mov eax, [eax]
    c.ecx = c.esp + 0x14u;  // 00526D87 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00526D8B push ecx
    Push(c, c.eax);  // 00526D8C push eax
    CallAt(c, R32(0x92287Cu), 0x00526D93);  // 00526D8D call [0x0092287C]
    Push(c, 0x0u);  // 00526D93 push 0x00
    CallAt(c, 0x0011E4F0, 0x00526D9A);  // 00526D95 call 0x0011E4F0
    c.esi = R32(0x921DBCu);  // 00526D9A mov esi, [0x00921DBC]
    c.eax = R32(c.esi + 0x890u);  // 00526DA0 mov eax, [esi+0x890]
    c.esi = c.esi + 0x888u;  // 00526DA6 add esi, 0x888
    c.esp = c.esp + 0xCu;  // 00526DAC add esp, 0x0C
    if (c.edi >= c.eax) {  // 00526DB1 jb 0x00526DBF
        c.edx = c.ebp + 0x3u;  // 00526DB3 lea edx, [ebp+0x03]
        Push(c, c.edx);  // 00526DB6 push edx
        Push(c, c.ebp);  // 00526DB7 push ebp
        c.ecx = c.esi;  // 00526DB8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00526DBF);  // 00526DBA call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00526DBF mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 00526DC1 add eax, ebx
    c.eax = R32(c.eax);  // 00526DC3 mov eax, [eax]
    Push(c, c.eax);  // 00526DC5 push eax
    CallAt(c, R32(0x922880u), 0x00526DCC);  // 00526DC6 call [0x00922880]
    c.esi = R32(0x921DBCu);  // 00526DCC mov esi, [0x00921DBC]
    c.eax = R32(c.esi + 0x890u);  // 00526DD2 mov eax, [esi+0x890]
    c.esi = c.esi + 0x888u;  // 00526DD8 add esi, 0x888
    c.esp = c.esp + 0x4u;  // 00526DDE add esp, 0x04
    if (c.edi >= c.eax) {  // 00526DE3 jb 0x00526DF1
        c.eax = c.ebp + 0x3u;  // 00526DE5 lea eax, [ebp+0x03]
        Push(c, c.eax);  // 00526DE8 push eax
        Push(c, c.ebp);  // 00526DE9 push ebp
        c.ecx = c.esi;  // 00526DEA mov ecx, esi
        CallAt(c, 0x00015A90, 0x00526DF1);  // 00526DEC call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00526DF1 mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 00526DF3 add eax, ebx
    c.eax = R32(c.eax);  // 00526DF5 mov eax, [eax]
    Push(c, c.eax);  // 00526DF7 push eax
    CallAt(c, R32(0x922570u), 0x00526DFE);  // 00526DF8 call [0x00922570]
    c.esp = c.esp + 0x4u;  // 00526DFE add esp, 0x04
loc_00526E01:
    c.edi = R32(c.esp + 0x1Cu);  // 00526E01 mov edi, [esp+0x1C]
    c.ecx = R32(0x921DBCu);  // 00526E05 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x890u);  // 00526E0B mov eax, [ecx+0x890]
    c.ebp = c.ebp + 1u;  // 00526E11 inc ebp
    c.ebx = 0u;  // 00526E12 xor ebx, ebx
    c.edi = c.edi + 0x4u;  // 00526E14 add edi, 0x04
    c.edx = c.ebp - 0x1u;  // 00526E17 lea edx, [ebp-0x01]
    SetLow8(c.ebx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 00526E1C setl bl
    W32(c.esp + 0x1Cu, c.edi);  // 00526E1F mov [esp+0x1C], edi
    c.eax = c.ebx;  // 00526E23 mov eax, ebx
    if (c.eax != 0) goto loc_00526A00;  // 00526E27 jnz 0x00526A00
loc_00526E2D:
    c.esi = R32(c.ecx + 0x4u);  // 00526E2D mov esi, [ecx+0x04]
    Push(c, 0xCu);  // 00526E30 push 0x0C
    CallAt(c, R32(0x922928u), 0x00526E38);  // 00526E32 call [0x00922928]
    c.edi = 0u;  // 00526E38 xor edi, edi
    c.esp = c.esp + 0x4u;  // 00526E3A add esp, 0x04
    if (c.eax != c.edi) {  // 00526E3F jz 0x00526E53
        W32(c.eax, 0x7F5BA0u);  // 00526E41 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F5170u);  // 00526E47 mov dword ptr [eax+0x04], 0x4F5170
        W32(c.eax + 0x8u, c.esi);  // 00526E4E mov [eax+0x08], esi
        goto loc_00526E55;  // 00526E51 jmp 0x00526E55
    }
    c.eax = 0u;  // 00526E53 xor eax, eax
loc_00526E55:
    Push(c, c.edi);  // 00526E55 push edi
    Push(c, c.eax);  // 00526E56 push eax
    Push(c, c.esi);  // 00526E57 push esi
    Push(c, c.edi);  // 00526E58 push edi
    Push(c, c.edi);  // 00526E59 push edi
    Push(c, c.edi);  // 00526E5A push edi
    CallAt(c, R32(0x92216Cu), 0x00526E61);  // 00526E5B call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00526E61 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00526E66 add esp, 0x18
    if (c.eax != c.edi) {  // 00526E6B jz 0x00526E72
        c.eax = c.eax + 0x4u;  // 00526E6D add eax, 0x04
        goto loc_00526E74;  // 00526E70 jmp 0x00526E74
    }
    c.eax = 0u;  // 00526E72 xor eax, eax
loc_00526E74:
    c.esi = R32(c.eax);  // 00526E74 mov esi, [eax]
    Push(c, 0xCu);  // 00526E76 push 0x0C
    CallAt(c, R32(0x922928u), 0x00526E7E);  // 00526E78 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00526E7E add esp, 0x04
    if (c.eax != c.edi) {  // 00526E83 jz 0x00526E97
        W32(c.eax, 0x7F5BA0u);  // 00526E85 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x50CB90u);  // 00526E8B mov dword ptr [eax+0x04], 0x50CB90
        W32(c.eax + 0x8u, c.esi);  // 00526E92 mov [eax+0x08], esi
        goto loc_00526E99;  // 00526E95 jmp 0x00526E99
    }
    c.eax = 0u;  // 00526E97 xor eax, eax
loc_00526E99:
    Push(c, c.edi);  // 00526E99 push edi
    Push(c, c.eax);  // 00526E9A push eax
    Push(c, c.esi);  // 00526E9B push esi
    Push(c, c.edi);  // 00526E9C push edi
    Push(c, c.edi);  // 00526E9D push edi
    Push(c, c.edi);  // 00526E9E push edi
    CallAt(c, R32(0x92216Cu), 0x00526EA5);  // 00526E9F call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00526EA5 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x974u);  // 00526EAA mov ecx, [eax+0x974]
    Push(c, 0x41200000u);  // 00526EB0 push 0x41200000
    Push(c, c.ecx);  // 00526EB5 push ecx
    CallAt(c, R32(0x922DF4u), 0x00526EBC);  // 00526EB6 call [0x00922DF4]
    c.edx = R32(0x921DBCu);  // 00526EBC mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x880u);  // 00526EC2 mov eax, [edx+0x880]
    Push(c, 0x41200000u);  // 00526EC8 push 0x41200000
    Push(c, c.eax);  // 00526ECD push eax
    CallAt(c, R32(0x922DF4u), 0x00526ED4);  // 00526ECE call [0x00922DF4]
    c.esp = c.esp + 0x28u;  // 00526ED4 add esp, 0x28
    Push(c, 0x82DDA8u);  // 00526ED7 push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 00526EDC lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00526EE5);  // 00526EE0 call 0x0011EB50
    c.ebx = 0x7u;  // 00526EE5 mov ebx, 0x07
    Push(c, 0x8017C0u);  // 00526EEA push 0x8017C0
    c.ecx = c.esp + 0x28u;  // 00526EEF lea ecx, [esp+0x28]
    W32(c.esp + 0x4Cu, c.ebx);  // 00526EF3 mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x00526EFC);  // 00526EF7 call 0x0011EB50
    Push(c, c.edi);  // 00526EFC push edi
    Push(c, c.edi);  // 00526EFD push edi
    c.ecx = c.esp + 0x28u;  // 00526EFE lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00526F02 push ecx
    c.edx = c.esp + 0x30u;  // 00526F03 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00526F07 push edx
    W8(c.esp + 0x58u, uint8_t(0x8u));  // 00526F08 mov byte ptr [esp+0x58], 0x08
    CallAt(c, R32(0x9221CCu), 0x00526F13);  // 00526F0D call [0x009221CC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00526F13 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00526F16 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x28u, c.eax);  // 00526F1B mov [esp+0x28], eax
    if (ua == ub) {  // 00526F1F jnz 0x00526F25
        W32(c.esp + 0x28u, c.edi);  // 00526F21 mov [esp+0x28], edi
    }
    c.eax = R32(0x921DBCu);  // 00526F25 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x880u);  // 00526F2A mov eax, [eax+0x880]
    c.ecx = c.esp + 0x28u;  // 00526F30 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00526F34 push ecx
    Push(c, c.eax);  // 00526F35 push eax
    CallAt(c, R32(0x922688u), 0x00526F3C);  // 00526F36 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00526F3C add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 00526F3F lea ecx, [esp+0x24]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 00526F43 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x00526F4C);  // 00526F47 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 00526F4C lea ecx, [esp+0x20]
    W32(c.esp + 0x48u, c.esi);  // 00526F50 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x00526F59);  // 00526F54 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00526F59 push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 00526F5E lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00526F67);  // 00526F62 call 0x0011EB50
    c.ebx = 0x9u;  // 00526F67 mov ebx, 0x09
    Push(c, 0x801CF8u);  // 00526F6C push 0x801CF8
    c.ecx = c.esp + 0x28u;  // 00526F71 lea ecx, [esp+0x28]
    W32(c.esp + 0x4Cu, c.ebx);  // 00526F75 mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x00526F7E);  // 00526F79 call 0x0011EB50
    Push(c, c.edi);  // 00526F7E push edi
    Push(c, c.edi);  // 00526F7F push edi
    c.edx = c.esp + 0x28u;  // 00526F80 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00526F84 push edx
    c.eax = c.esp + 0x30u;  // 00526F85 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00526F89 push eax
    W8(c.esp + 0x58u, uint8_t(0xAu));  // 00526F8A mov byte ptr [esp+0x58], 0x0A
    CallAt(c, R32(0x9221CCu), 0x00526F95);  // 00526F8F call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00526F95 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x28u, c.eax);  // 00526F9A mov [esp+0x28], eax
    if (ua == ub) {  // 00526F9E jnz 0x00526FA4
        W32(c.esp + 0x28u, c.edi);  // 00526FA0 mov [esp+0x28], edi
    }
    c.ecx = R32(0x921DBCu);  // 00526FA4 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x974u);  // 00526FAA mov eax, [ecx+0x974]
    c.edx = c.esp + 0x28u;  // 00526FB0 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00526FB4 push edx
    Push(c, c.eax);  // 00526FB5 push eax
    CallAt(c, R32(0x922688u), 0x00526FBC);  // 00526FB6 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00526FBC add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 00526FBF lea ecx, [esp+0x24]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 00526FC3 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x00526FCC);  // 00526FC7 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 00526FCC lea ecx, [esp+0x20]
    W32(c.esp + 0x48u, c.esi);  // 00526FD0 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x00526FD9);  // 00526FD4 call 0x0011D640
    Push(c, c.edi);  // 00526FD9 push edi
    CallAt(c, 0x0011E4F0, 0x00526FDF);  // 00526FDA call 0x0011E4F0
    c.ecx = R32(0x921DBCu);  // 00526FDF mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x890u);  // 00526FE5 mov eax, [ecx+0x890]
    c.edx = 0u;  // 00526FEB xor edx, edx
    c.esp = c.esp + 0x4u;  // 00526FED add esp, 0x04
    c.esi = 0u;  // 00526FF0 xor esi, esi
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 00526FF4 setnle dl
    c.eax = c.edx;  // 00526FF7 mov eax, edx
    if (c.eax == c.edi) goto loc_005270BE;  // 00526FFB jz 0x005270BE
    LoadSS(c, 0, R32(0x83EAF4u));  // 00527001 movss xmm0, dword ptr [0x0083EAF4]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00527009 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 0052700F movss xmm0, dword ptr [0x0083EB24]
    c.ebp = R32(c.esp + 0x3Cu);  // 00527017 mov ebp, [esp+0x3C]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0052701B movss [esp+0x38], xmm0
    c.ebx = R32(c.esp + 0x38u);  // 00527021 mov ebx, [esp+0x38]
    goto loc_00527030;  // 00527025 jmp 0x00527030
loc_00527030:
    c.eax = R32(c.ecx + 0x890u);  // 00527030 mov eax, [ecx+0x890]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x888u;  // 00527038 lea edi, [ecx+0x888]
    if (ua < ub) {  // 0052703E jnb 0x00527047
        c.eax = R32(c.edi);  // 00527040 mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 00527042 lea eax, [eax+esi*4]
        goto loc_0052705B;  // 00527045 jmp 0x0052705B
    }
    c.eax = c.esi + 0x1u;  // 00527047 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0052704A lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0052704D push ecx
    Push(c, c.eax);  // 0052704E push eax
    c.ecx = c.edi;  // 0052704F mov ecx, edi
    CallAt(c, 0x00015A90, 0x00527056);  // 00527051 call 0x00015A90
    c.edx = R32(c.edi);  // 00527056 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 00527058 lea eax, [edx+esi*4]
loc_0052705B:
    c.edi = R32(c.eax);  // 0052705B mov edi, [eax]
    Push(c, 0x14u);  // 0052705D push 0x14
    CallAt(c, R32(0x922928u), 0x00527065);  // 0052705F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00527065 add esp, 0x04
    if (c.eax != 0) {  // 0052706A jz 0x00527084
        W32(c.eax, 0x7F4A64u);  // 0052706C mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x13F550u);  // 00527072 mov dword ptr [eax+0x04], 0x13F550
        W32(c.eax + 0x8u, c.edi);  // 00527079 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 0052707C mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.ebp);  // 0052707F mov [eax+0x10], ebp
        goto loc_00527086;  // 00527082 jmp 0x00527086
    }
    c.eax = 0u;  // 00527084 xor eax, eax
loc_00527086:
    Push(c, 0x0u);  // 00527086 push 0x00
    Push(c, c.eax);  // 00527088 push eax
    Push(c, c.edi);  // 00527089 push edi
    Push(c, 0x0u);  // 0052708A push 0x00
    Push(c, 0x0u);  // 0052708C push 0x00
    Push(c, 0x0u);  // 0052708E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00527096);  // 00527090 call [0x0092216C]
    Push(c, 0x0u);  // 00527096 push 0x00
    CallAt(c, 0x0011E4F0, 0x0052709D);  // 00527098 call 0x0011E4F0
    c.ecx = R32(0x921DBCu);  // 0052709D mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x890u);  // 005270A3 mov eax, [ecx+0x890]
    c.esp = c.esp + 0x1Cu;  // 005270A9 add esp, 0x1C
    c.edx = 0u;  // 005270AC xor edx, edx
    c.esi = c.esi + 1u;  // 005270AE inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005270B1 setl dl
    c.eax = c.edx;  // 005270B4 mov eax, edx
    if (c.eax != 0) goto loc_00527030;  // 005270B8 jnz 0x00527030
loc_005270BE:
    Push(c, 0x801D0Cu);  // 005270BE push 0x801D0C
    c.ecx = c.esp + 0x2Cu;  // 005270C3 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x005270CC);  // 005270C7 call 0x0011EB50
    c.eax = R32(0x921DBCu);  // 005270CC mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x880u);  // 005270D1 mov eax, [eax+0x880]
    Push(c, 0x0u);  // 005270D7 push 0x00
    Push(c, 0xF7458E42u);  // 005270D9 push 0xF7458E42
    c.ecx = c.esp + 0x30u;  // 005270DE lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 005270E2 push ecx
    Push(c, c.eax);  // 005270E3 push eax
    W32(c.esp + 0x58u, 0xBu);  // 005270E4 mov dword ptr [esp+0x58], 0x0B
    CallAt(c, R32(0x92220Cu), 0x005270F2);  // 005270EC call [0x0092220C]
    c.edi = c.edi | 0xFFFFFFFFu;  // 005270F2 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005270F5 add esp, 0x10
    c.ecx = c.esp + 0x28u;  // 005270F8 lea ecx, [esp+0x28]
    W32(c.esp + 0x48u, c.edi);  // 005270FC mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x00527105);  // 00527100 call 0x0011D640
    Push(c, 0x800120u);  // 00527105 push 0x800120
    c.ecx = c.esp + 0x2Cu;  // 0052710A lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00527113);  // 0052710E call 0x0011EB50
    Push(c, 0x0u);  // 00527113 push 0x00
    Push(c, 0x0u);  // 00527115 push 0x00
    Push(c, 0x0u);  // 00527117 push 0x00
    c.edx = c.esp + 0x34u;  // 00527119 lea edx, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 0052711D push 0xD786B4C
    Push(c, c.edx);  // 00527122 push edx
    W32(c.esp + 0x5Cu, 0xCu);  // 00527123 mov dword ptr [esp+0x5C], 0x0C
    CallAt(c, R32(0x9221C4u), 0x00527131);  // 0052712B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00527131 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 00527134 lea ecx, [esp+0x28]
    c.esi = c.eax;  // 00527138 mov esi, eax
    W32(c.esp + 0x48u, c.edi);  // 0052713A mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x00527143);  // 0052713E call 0x0011D640
    Push(c, 0xCu);  // 00527143 push 0x0C
    CallAt(c, R32(0x922928u), 0x0052714B);  // 00527145 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052714B add esp, 0x04
    if (c.eax != 0) {  // 00527150 jz 0x00527164
        W32(c.eax, 0x7F5BA0u);  // 00527152 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x500850u);  // 00527158 mov dword ptr [eax+0x04], 0x500850
        W32(c.eax + 0x8u, c.esi);  // 0052715F mov [eax+0x08], esi
        goto loc_00527166;  // 00527162 jmp 0x00527166
    }
    c.eax = 0u;  // 00527164 xor eax, eax
loc_00527166:
    Push(c, 0x0u);  // 00527166 push 0x00
    Push(c, c.eax);  // 00527168 push eax
    Push(c, c.esi);  // 00527169 push esi
    Push(c, 0x0u);  // 0052716A push 0x00
    Push(c, 0x0u);  // 0052716C push 0x00
    Push(c, 0x0u);  // 0052716E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00527176);  // 00527170 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00527176 add esp, 0x18
    Push(c, 0x800150u);  // 00527179 push 0x800150
    c.ecx = c.esp + 0x20u;  // 0052717E lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00527187);  // 00527182 call 0x0011EB50
    Push(c, 0x0u);  // 00527187 push 0x00
    Push(c, 0x0u);  // 00527189 push 0x00
    Push(c, 0x0u);  // 0052718B push 0x00
    c.eax = c.esp + 0x28u;  // 0052718D lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 00527191 push 0xD786B4C
    Push(c, c.eax);  // 00527196 push eax
    W32(c.esp + 0x5Cu, 0xDu);  // 00527197 mov dword ptr [esp+0x5C], 0x0D
    CallAt(c, R32(0x9221C4u), 0x005271A5);  // 0052719F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005271A5 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 005271A8 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 005271AC mov esi, eax
    W32(c.esp + 0x48u, c.edi);  // 005271AE mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x005271B7);  // 005271B2 call 0x0011D640
    Push(c, c.esi);  // 005271B7 push esi
    CallAt(c, R32(0x9228B0u), 0x005271BE);  // 005271B8 call [0x009228B0]
    c.esp = c.esp + 0x4u;  // 005271BE add esp, 0x04
    Push(c, 0x7FA26Cu);  // 005271C1 push 0x7FA26C
    Push(c, c.ecx);  // 005271C6 push ecx
    c.eax = c.esp;  // 005271C7 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 005271C9 mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 005271CD mov [eax], esi
    CallAt(c, 0x0012CF80, 0x005271D4);  // 005271CF call 0x0012CF80
    c.esp = c.esp + 0x4u;  // 005271D4 add esp, 0x04
    c.ecx = c.eax;  // 005271D7 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005271DE);  // 005271D9 call 0x0011DD20
    Push(c, c.ecx);  // 005271DE push ecx
    c.eax = c.esp;  // 005271DF mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 005271E1 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 005271E5 mov [eax], esi
    CallAt(c, 0x0012CF80, 0x005271EC);  // 005271E7 call 0x0012CF80
    Push(c, 0x0u);  // 005271EC push 0x00
    Push(c, c.eax);  // 005271EE push eax
    Push(c, c.esi);  // 005271EF push esi
    CallAt(c, R32(0x922548u), 0x005271F6);  // 005271F0 call [0x00922548]
    c.eax = R32(0x921DBCu);  // 005271F6 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x10u;  // 005271FB add esp, 0x10
    if (c.eax != 0) {  // 00527200 jz 0x00527207
        c.eax = c.eax + 0x4u;  // 00527202 add eax, 0x04
        goto loc_00527209;  // 00527205 jmp 0x00527209
    }
    c.eax = 0u;  // 00527207 xor eax, eax
loc_00527209:
    c.edx = R32(c.eax);  // 00527209 mov edx, [eax]
    Push(c, c.ecx);  // 0052720B push ecx
    c.ecx = c.esp;  // 0052720C mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 0052720E mov [esp+0x40], esp
    W32(c.ecx, c.edx);  // 00527212 mov [ecx], edx
    CallAt(c, 0x004EE9D0, 0x00527219);  // 00527214 call 0x004EE9D0
    c.ecx = R32(c.esp + 0x44u);  // 00527219 mov ecx, [esp+0x44]
    c.esp = c.esp + 0x4u;  // 0052721D add esp, 0x04
    c.edi = Pop(c);  // 00527220 pop edi
    c.esi = Pop(c);  // 00527221 pop esi
    c.ebp = Pop(c);  // 00527222 pop ebp
    W32(c.fs_base, c.ecx);  // 00527223 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0052722A pop ebx
    c.esp = c.esp + 0x3Cu;  // 0052722B add esp, 0x3C
    return Ret(c);  // 0052722E ret
}

// BroLvl_kasserine_pass_HandleSkipto_Wait_5286E0 (005286E0): the texts skipto, event1, event2, event3, event4, event4.2, event4.3, event5, event6, event7, pre-event8, pooevent8, event8, event9; calls Scr_Wait, ScrValue_GetString22D8, ScriptString_Equals, ScriptString_Release; the script interface's 0x922928, 0x92216C; an SEH frame
void BroLvl_kasserine_pass_HandleSkipto_Wait_5286E0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005286E0 push 0xFFFFFFFF
    Push(c, 0x348F4Bu);  // 005286E2 push 0x348F4B
    c.eax = R32(c.fs_base);  // 005286E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005286ED push eax
    W32(c.fs_base, c.esp);  // 005286EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005286F5 push ecx
    c.eax = R32(0x921DBCu);  // 005286F6 mov eax, [0x00921DBC]
    Push(c, c.ebx);  // 005286FB push ebx
    Push(c, c.esi);  // 005286FC push esi
    Push(c, c.edi);  // 005286FD push edi
    Push(c, 0x3F000000u);  // 005286FE push 0x3F000000
    W8(c.eax + 0x9D4u, uint8_t(0x0u));  // 00528703 mov byte ptr [eax+0x9D4], 0x00
    CallAt(c, 0x0011E4F0, 0x0052870F);  // 0052870A call 0x0011E4F0
    c.ecx = c.esp + 0x10u;  // 0052870F lea ecx, [esp+0x10]
    Push(c, 0x7F4CCCu);  // 00528713 push 0x7F4CCC
    Push(c, c.ecx);  // 00528718 push ecx
    CallAt(c, 0x0011A6B0, 0x0052871E);  // 00528719 call 0x0011A6B0
    Push(c, 0x7FC0E4u);  // 0052871E push 0x7FC0E4
    Push(c, c.eax);  // 00528723 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00528724 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D7C0, 0x00528731);  // 0052872C call 0x0011D7C0
    c.edi = c.edi | 0xFFFFFFFFu;  // 00528731 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00528734 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00528737 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0052873B mov bl, al
    W32(c.esp + 0x18u, c.edi);  // 0052873D mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00528746);  // 00528741 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0052879F;  // 00528748 jz 0x0052879F
    c.edx = R32(0x921DBCu);  // 0052874A mov edx, [0x00921DBC]
    W8(c.edx + 0x9D4u, uint8_t(0x1u));  // 00528750 mov byte ptr [edx+0x9D4], 0x01
    c.eax = R32(0x921DBCu);  // 00528757 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 0052875E jz 0x00528765
        c.eax = c.eax + 0x4u;  // 00528760 add eax, 0x04
        goto loc_00528767;  // 00528763 jmp 0x00528767
    }
    c.eax = 0u;  // 00528765 xor eax, eax
loc_00528767:
    c.esi = R32(c.eax);  // 00528767 mov esi, [eax]
    Push(c, 0xCu);  // 00528769 push 0x0C
    CallAt(c, R32(0x922928u), 0x00528771);  // 0052876B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00528771 add esp, 0x04
    if (c.eax != 0) {  // 00528776 jz 0x0052878A
        W32(c.eax, 0x7F5BA0u);  // 00528778 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5277E0u);  // 0052877E mov dword ptr [eax+0x04], 0x5277E0
        W32(c.eax + 0x8u, c.esi);  // 00528785 mov [eax+0x08], esi
        goto loc_0052878C;  // 00528788 jmp 0x0052878C
    }
    c.eax = 0u;  // 0052878A xor eax, eax
loc_0052878C:
    Push(c, 0x0u);  // 0052878C push 0x00
    Push(c, c.eax);  // 0052878E push eax
    Push(c, c.esi);  // 0052878F push esi
    Push(c, 0x0u);  // 00528790 push 0x00
    Push(c, 0x0u);  // 00528792 push 0x00
    Push(c, 0x0u);  // 00528794 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0052879C);  // 00528796 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0052879C add esp, 0x18
loc_0052879F:
    c.eax = c.esp + 0xCu;  // 0052879F lea eax, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 005287A3 push 0x7F4CCC
    Push(c, c.eax);  // 005287A8 push eax
    CallAt(c, 0x0011A6B0, 0x005287AE);  // 005287A9 call 0x0011A6B0
    Push(c, 0x7F8A20u);  // 005287AE push 0x7F8A20
    Push(c, c.eax);  // 005287B3 push eax
    W32(c.esp + 0x28u, 0x1u);  // 005287B4 mov dword ptr [esp+0x28], 0x01
    CallAt(c, 0x0011D7C0, 0x005287C1);  // 005287BC call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 005287C1 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005287C4 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005287C8 mov bl, al
    W32(c.esp + 0x18u, c.edi);  // 005287CA mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x005287D3);  // 005287CE call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0052882C;  // 005287D5 jz 0x0052882C
    c.ecx = R32(0x921DBCu);  // 005287D7 mov ecx, [0x00921DBC]
    W8(c.ecx + 0x9D4u, uint8_t(0x1u));  // 005287DD mov byte ptr [ecx+0x9D4], 0x01
    c.eax = R32(0x921DBCu);  // 005287E4 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 005287EB jz 0x005287F2
        c.eax = c.eax + 0x4u;  // 005287ED add eax, 0x04
        goto loc_005287F4;  // 005287F0 jmp 0x005287F4
    }
    c.eax = 0u;  // 005287F2 xor eax, eax
loc_005287F4:
    c.esi = R32(c.eax);  // 005287F4 mov esi, [eax]
    Push(c, 0xCu);  // 005287F6 push 0x0C
    CallAt(c, R32(0x922928u), 0x005287FE);  // 005287F8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005287FE add esp, 0x04
    if (c.eax != 0) {  // 00528803 jz 0x00528817
        W32(c.eax, 0x7F5BA0u);  // 00528805 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x511520u);  // 0052880B mov dword ptr [eax+0x04], 0x511520
        W32(c.eax + 0x8u, c.esi);  // 00528812 mov [eax+0x08], esi
        goto loc_00528819;  // 00528815 jmp 0x00528819
    }
    c.eax = 0u;  // 00528817 xor eax, eax
loc_00528819:
    Push(c, 0x0u);  // 00528819 push 0x00
    Push(c, c.eax);  // 0052881B push eax
    Push(c, c.esi);  // 0052881C push esi
    Push(c, 0x0u);  // 0052881D push 0x00
    Push(c, 0x0u);  // 0052881F push 0x00
    Push(c, 0x0u);  // 00528821 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00528829);  // 00528823 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00528829 add esp, 0x18
loc_0052882C:
    c.edx = c.esp + 0xCu;  // 0052882C lea edx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 00528830 push 0x7F4CCC
    Push(c, c.edx);  // 00528835 push edx
    CallAt(c, 0x0011A6B0, 0x0052883B);  // 00528836 call 0x0011A6B0
    Push(c, 0x7FCF48u);  // 0052883B push 0x7FCF48
    Push(c, c.eax);  // 00528840 push eax
    W32(c.esp + 0x28u, 0x2u);  // 00528841 mov dword ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D7C0, 0x0052884E);  // 00528849 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0052884E add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00528851 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00528855 mov bl, al
    W32(c.esp + 0x18u, c.edi);  // 00528857 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00528860);  // 0052885B call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_005288B8;  // 00528862 jz 0x005288B8
    c.eax = R32(0x921DBCu);  // 00528864 mov eax, [0x00921DBC]
    W8(c.eax + 0x9D4u, uint8_t(0x1u));  // 00528869 mov byte ptr [eax+0x9D4], 0x01
    c.eax = R32(0x921DBCu);  // 00528870 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00528877 jz 0x0052887E
        c.eax = c.eax + 0x4u;  // 00528879 add eax, 0x04
        goto loc_00528880;  // 0052887C jmp 0x00528880
    }
    c.eax = 0u;  // 0052887E xor eax, eax
loc_00528880:
    c.esi = R32(c.eax);  // 00528880 mov esi, [eax]
    Push(c, 0xCu);  // 00528882 push 0x0C
    CallAt(c, R32(0x922928u), 0x0052888A);  // 00528884 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052888A add esp, 0x04
    if (c.eax != 0) {  // 0052888F jz 0x005288A3
        W32(c.eax, 0x7F5BA0u);  // 00528891 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EB3B0u);  // 00528897 mov dword ptr [eax+0x04], 0x4EB3B0
        W32(c.eax + 0x8u, c.esi);  // 0052889E mov [eax+0x08], esi
        goto loc_005288A5;  // 005288A1 jmp 0x005288A5
    }
    c.eax = 0u;  // 005288A3 xor eax, eax
loc_005288A5:
    Push(c, 0x0u);  // 005288A5 push 0x00
    Push(c, c.eax);  // 005288A7 push eax
    Push(c, c.esi);  // 005288A8 push esi
    Push(c, 0x0u);  // 005288A9 push 0x00
    Push(c, 0x0u);  // 005288AB push 0x00
    Push(c, 0x0u);  // 005288AD push 0x00
    CallAt(c, R32(0x92216Cu), 0x005288B5);  // 005288AF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005288B5 add esp, 0x18
loc_005288B8:
    c.ecx = c.esp + 0xCu;  // 005288B8 lea ecx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 005288BC push 0x7F4CCC
    Push(c, c.ecx);  // 005288C1 push ecx
    CallAt(c, 0x0011A6B0, 0x005288C7);  // 005288C2 call 0x0011A6B0
    Push(c, 0x802230u);  // 005288C7 push 0x802230
    Push(c, c.eax);  // 005288CC push eax
    W32(c.esp + 0x28u, 0x3u);  // 005288CD mov dword ptr [esp+0x28], 0x03
    CallAt(c, 0x0011D7C0, 0x005288DA);  // 005288D5 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 005288DA add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005288DD lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005288E1 mov bl, al
    W32(c.esp + 0x18u, c.edi);  // 005288E3 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x005288EC);  // 005288E7 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00528945;  // 005288EE jz 0x00528945
    c.edx = R32(0x921DBCu);  // 005288F0 mov edx, [0x00921DBC]
    W8(c.edx + 0x9D4u, uint8_t(0x1u));  // 005288F6 mov byte ptr [edx+0x9D4], 0x01
    c.eax = R32(0x921DBCu);  // 005288FD mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00528904 jz 0x0052890B
        c.eax = c.eax + 0x4u;  // 00528906 add eax, 0x04
        goto loc_0052890D;  // 00528909 jmp 0x0052890D
    }
    c.eax = 0u;  // 0052890B xor eax, eax
loc_0052890D:
    c.esi = R32(c.eax);  // 0052890D mov esi, [eax]
    Push(c, 0xCu);  // 0052890F push 0x0C
    CallAt(c, R32(0x922928u), 0x00528917);  // 00528911 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00528917 add esp, 0x04
    if (c.eax != 0) {  // 0052891C jz 0x00528930
        W32(c.eax, 0x7F5BA0u);  // 0052891E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x517C30u);  // 00528924 mov dword ptr [eax+0x04], 0x517C30
        W32(c.eax + 0x8u, c.esi);  // 0052892B mov [eax+0x08], esi
        goto loc_00528932;  // 0052892E jmp 0x00528932
    }
    c.eax = 0u;  // 00528930 xor eax, eax
loc_00528932:
    Push(c, 0x0u);  // 00528932 push 0x00
    Push(c, c.eax);  // 00528934 push eax
    Push(c, c.esi);  // 00528935 push esi
    Push(c, 0x0u);  // 00528936 push 0x00
    Push(c, 0x0u);  // 00528938 push 0x00
    Push(c, 0x0u);  // 0052893A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00528942);  // 0052893C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00528942 add esp, 0x18
loc_00528945:
    c.eax = c.esp + 0xCu;  // 00528945 lea eax, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 00528949 push 0x7F4CCC
    Push(c, c.eax);  // 0052894E push eax
    CallAt(c, 0x0011A6B0, 0x00528954);  // 0052894F call 0x0011A6B0
    Push(c, 0x802224u);  // 00528954 push 0x802224
    Push(c, c.eax);  // 00528959 push eax
    W32(c.esp + 0x28u, 0x4u);  // 0052895A mov dword ptr [esp+0x28], 0x04
    CallAt(c, 0x0011D7C0, 0x00528967);  // 00528962 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00528967 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0052896A lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0052896E mov bl, al
    W32(c.esp + 0x18u, c.edi);  // 00528970 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00528979);  // 00528974 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_005289D2;  // 0052897B jz 0x005289D2
    c.ecx = R32(0x921DBCu);  // 0052897D mov ecx, [0x00921DBC]
    W8(c.ecx + 0x9D4u, uint8_t(0x1u));  // 00528983 mov byte ptr [ecx+0x9D4], 0x01
    c.eax = R32(0x921DBCu);  // 0052898A mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00528991 jz 0x00528998
        c.eax = c.eax + 0x4u;  // 00528993 add eax, 0x04
        goto loc_0052899A;  // 00528996 jmp 0x0052899A
    }
    c.eax = 0u;  // 00528998 xor eax, eax
loc_0052899A:
    c.esi = R32(c.eax);  // 0052899A mov esi, [eax]
    Push(c, 0xCu);  // 0052899C push 0x0C
    CallAt(c, R32(0x922928u), 0x005289A4);  // 0052899E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005289A4 add esp, 0x04
    if (c.eax != 0) {  // 005289A9 jz 0x005289BD
        W32(c.eax, 0x7F5BA0u);  // 005289AB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x50A840u);  // 005289B1 mov dword ptr [eax+0x04], 0x50A840
        W32(c.eax + 0x8u, c.esi);  // 005289B8 mov [eax+0x08], esi
        goto loc_005289BF;  // 005289BB jmp 0x005289BF
    }
    c.eax = 0u;  // 005289BD xor eax, eax
loc_005289BF:
    Push(c, 0x0u);  // 005289BF push 0x00
    Push(c, c.eax);  // 005289C1 push eax
    Push(c, c.esi);  // 005289C2 push esi
    Push(c, 0x0u);  // 005289C3 push 0x00
    Push(c, 0x0u);  // 005289C5 push 0x00
    Push(c, 0x0u);  // 005289C7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005289CF);  // 005289C9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005289CF add esp, 0x18
loc_005289D2:
    c.edx = c.esp + 0xCu;  // 005289D2 lea edx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 005289D6 push 0x7F4CCC
    Push(c, c.edx);  // 005289DB push edx
    CallAt(c, 0x0011A6B0, 0x005289E1);  // 005289DC call 0x0011A6B0
    Push(c, 0x802218u);  // 005289E1 push 0x802218
    Push(c, c.eax);  // 005289E6 push eax
    W32(c.esp + 0x28u, 0x5u);  // 005289E7 mov dword ptr [esp+0x28], 0x05
    CallAt(c, 0x0011D7C0, 0x005289F4);  // 005289EF call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 005289F4 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005289F7 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005289FB mov bl, al
    W32(c.esp + 0x18u, c.edi);  // 005289FD mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00528A06);  // 00528A01 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00528A5E;  // 00528A08 jz 0x00528A5E
    c.eax = R32(0x921DBCu);  // 00528A0A mov eax, [0x00921DBC]
    W8(c.eax + 0x9D4u, uint8_t(0x1u));  // 00528A0F mov byte ptr [eax+0x9D4], 0x01
    c.eax = R32(0x921DBCu);  // 00528A16 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00528A1D jz 0x00528A24
        c.eax = c.eax + 0x4u;  // 00528A1F add eax, 0x04
        goto loc_00528A26;  // 00528A22 jmp 0x00528A26
    }
    c.eax = 0u;  // 00528A24 xor eax, eax
loc_00528A26:
    c.esi = R32(c.eax);  // 00528A26 mov esi, [eax]
    Push(c, 0xCu);  // 00528A28 push 0x0C
    CallAt(c, R32(0x922928u), 0x00528A30);  // 00528A2A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00528A30 add esp, 0x04
    if (c.eax != 0) {  // 00528A35 jz 0x00528A49
        W32(c.eax, 0x7F5BA0u);  // 00528A37 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x507070u);  // 00528A3D mov dword ptr [eax+0x04], 0x507070
        W32(c.eax + 0x8u, c.esi);  // 00528A44 mov [eax+0x08], esi
        goto loc_00528A4B;  // 00528A47 jmp 0x00528A4B
    }
    c.eax = 0u;  // 00528A49 xor eax, eax
loc_00528A4B:
    Push(c, 0x0u);  // 00528A4B push 0x00
    Push(c, c.eax);  // 00528A4D push eax
    Push(c, c.esi);  // 00528A4E push esi
    Push(c, 0x0u);  // 00528A4F push 0x00
    Push(c, 0x0u);  // 00528A51 push 0x00
    Push(c, 0x0u);  // 00528A53 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00528A5B);  // 00528A55 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00528A5B add esp, 0x18
loc_00528A5E:
    c.ecx = c.esp + 0xCu;  // 00528A5E lea ecx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 00528A62 push 0x7F4CCC
    Push(c, c.ecx);  // 00528A67 push ecx
    CallAt(c, 0x0011A6B0, 0x00528A6D);  // 00528A68 call 0x0011A6B0
    Push(c, 0x802210u);  // 00528A6D push 0x802210
    Push(c, c.eax);  // 00528A72 push eax
    W32(c.esp + 0x28u, 0x6u);  // 00528A73 mov dword ptr [esp+0x28], 0x06
    CallAt(c, 0x0011D7C0, 0x00528A80);  // 00528A7B call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00528A80 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00528A83 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00528A87 mov bl, al
    W32(c.esp + 0x18u, c.edi);  // 00528A89 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00528A92);  // 00528A8D call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00528AEB;  // 00528A94 jz 0x00528AEB
    c.edx = R32(0x921DBCu);  // 00528A96 mov edx, [0x00921DBC]
    W8(c.edx + 0x9D4u, uint8_t(0x1u));  // 00528A9C mov byte ptr [edx+0x9D4], 0x01
    c.eax = R32(0x921DBCu);  // 00528AA3 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00528AAA jz 0x00528AB1
        c.eax = c.eax + 0x4u;  // 00528AAC add eax, 0x04
        goto loc_00528AB3;  // 00528AAF jmp 0x00528AB3
    }
    c.eax = 0u;  // 00528AB1 xor eax, eax
loc_00528AB3:
    c.esi = R32(c.eax);  // 00528AB3 mov esi, [eax]
    Push(c, 0xCu);  // 00528AB5 push 0x0C
    CallAt(c, R32(0x922928u), 0x00528ABD);  // 00528AB7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00528ABD add esp, 0x04
    if (c.eax != 0) {  // 00528AC2 jz 0x00528AD6
        W32(c.eax, 0x7F5BA0u);  // 00528AC4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x524110u);  // 00528ACA mov dword ptr [eax+0x04], 0x524110
        W32(c.eax + 0x8u, c.esi);  // 00528AD1 mov [eax+0x08], esi
        goto loc_00528AD8;  // 00528AD4 jmp 0x00528AD8
    }
    c.eax = 0u;  // 00528AD6 xor eax, eax
loc_00528AD8:
    Push(c, 0x0u);  // 00528AD8 push 0x00
    Push(c, c.eax);  // 00528ADA push eax
    Push(c, c.esi);  // 00528ADB push esi
    Push(c, 0x0u);  // 00528ADC push 0x00
    Push(c, 0x0u);  // 00528ADE push 0x00
    Push(c, 0x0u);  // 00528AE0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00528AE8);  // 00528AE2 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00528AE8 add esp, 0x18
loc_00528AEB:
    c.eax = c.esp + 0xCu;  // 00528AEB lea eax, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 00528AEF push 0x7F4CCC
    Push(c, c.eax);  // 00528AF4 push eax
    CallAt(c, 0x0011A6B0, 0x00528AFA);  // 00528AF5 call 0x0011A6B0
    Push(c, 0x7FCF40u);  // 00528AFA push 0x7FCF40
    Push(c, c.eax);  // 00528AFF push eax
    W32(c.esp + 0x28u, 0x7u);  // 00528B00 mov dword ptr [esp+0x28], 0x07
    CallAt(c, 0x0011D7C0, 0x00528B0D);  // 00528B08 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00528B0D add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00528B10 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00528B14 mov bl, al
    W32(c.esp + 0x18u, c.edi);  // 00528B16 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00528B1F);  // 00528B1A call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00528B78;  // 00528B21 jz 0x00528B78
    c.ecx = R32(0x921DBCu);  // 00528B23 mov ecx, [0x00921DBC]
    W8(c.ecx + 0x9D4u, uint8_t(0x1u));  // 00528B29 mov byte ptr [ecx+0x9D4], 0x01
    c.eax = R32(0x921DBCu);  // 00528B30 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00528B37 jz 0x00528B3E
        c.eax = c.eax + 0x4u;  // 00528B39 add eax, 0x04
        goto loc_00528B40;  // 00528B3C jmp 0x00528B40
    }
    c.eax = 0u;  // 00528B3E xor eax, eax
loc_00528B40:
    c.esi = R32(c.eax);  // 00528B40 mov esi, [eax]
    Push(c, 0xCu);  // 00528B42 push 0x0C
    CallAt(c, R32(0x922928u), 0x00528B4A);  // 00528B44 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00528B4A add esp, 0x04
    if (c.eax != 0) {  // 00528B4F jz 0x00528B63
        W32(c.eax, 0x7F5BA0u);  // 00528B51 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x50AC60u);  // 00528B57 mov dword ptr [eax+0x04], 0x50AC60
        W32(c.eax + 0x8u, c.esi);  // 00528B5E mov [eax+0x08], esi
        goto loc_00528B65;  // 00528B61 jmp 0x00528B65
    }
    c.eax = 0u;  // 00528B63 xor eax, eax
loc_00528B65:
    Push(c, 0x0u);  // 00528B65 push 0x00
    Push(c, c.eax);  // 00528B67 push eax
    Push(c, c.esi);  // 00528B68 push esi
    Push(c, 0x0u);  // 00528B69 push 0x00
    Push(c, 0x0u);  // 00528B6B push 0x00
    Push(c, 0x0u);  // 00528B6D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00528B75);  // 00528B6F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00528B75 add esp, 0x18
loc_00528B78:
    c.edx = c.esp + 0xCu;  // 00528B78 lea edx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 00528B7C push 0x7F4CCC
    Push(c, c.edx);  // 00528B81 push edx
    CallAt(c, 0x0011A6B0, 0x00528B87);  // 00528B82 call 0x0011A6B0
    Push(c, 0x7FAF88u);  // 00528B87 push 0x7FAF88
    Push(c, c.eax);  // 00528B8C push eax
    W32(c.esp + 0x28u, 0x8u);  // 00528B8D mov dword ptr [esp+0x28], 0x08
    CallAt(c, 0x0011D7C0, 0x00528B9A);  // 00528B95 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00528B9A add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00528B9D lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00528BA1 mov bl, al
    W32(c.esp + 0x18u, c.edi);  // 00528BA3 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00528BAC);  // 00528BA7 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00528C04;  // 00528BAE jz 0x00528C04
    c.eax = R32(0x921DBCu);  // 00528BB0 mov eax, [0x00921DBC]
    W8(c.eax + 0x9D4u, uint8_t(0x1u));  // 00528BB5 mov byte ptr [eax+0x9D4], 0x01
    c.eax = R32(0x921DBCu);  // 00528BBC mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00528BC3 jz 0x00528BCA
        c.eax = c.eax + 0x4u;  // 00528BC5 add eax, 0x04
        goto loc_00528BCC;  // 00528BC8 jmp 0x00528BCC
    }
    c.eax = 0u;  // 00528BCA xor eax, eax
loc_00528BCC:
    c.esi = R32(c.eax);  // 00528BCC mov esi, [eax]
    Push(c, 0xCu);  // 00528BCE push 0x0C
    CallAt(c, R32(0x922928u), 0x00528BD6);  // 00528BD0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00528BD6 add esp, 0x04
    if (c.eax != 0) {  // 00528BDB jz 0x00528BEF
        W32(c.eax, 0x7F5BA0u);  // 00528BDD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x527E60u);  // 00528BE3 mov dword ptr [eax+0x04], 0x527E60
        W32(c.eax + 0x8u, c.esi);  // 00528BEA mov [eax+0x08], esi
        goto loc_00528BF1;  // 00528BED jmp 0x00528BF1
    }
    c.eax = 0u;  // 00528BEF xor eax, eax
loc_00528BF1:
    Push(c, 0x0u);  // 00528BF1 push 0x00
    Push(c, c.eax);  // 00528BF3 push eax
    Push(c, c.esi);  // 00528BF4 push esi
    Push(c, 0x0u);  // 00528BF5 push 0x00
    Push(c, 0x0u);  // 00528BF7 push 0x00
    Push(c, 0x0u);  // 00528BF9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00528C01);  // 00528BFB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00528C01 add esp, 0x18
loc_00528C04:
    c.ecx = c.esp + 0xCu;  // 00528C04 lea ecx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 00528C08 push 0x7F4CCC
    Push(c, c.ecx);  // 00528C0D push ecx
    CallAt(c, 0x0011A6B0, 0x00528C13);  // 00528C0E call 0x0011A6B0
    Push(c, 0x802204u);  // 00528C13 push 0x802204
    Push(c, c.eax);  // 00528C18 push eax
    W32(c.esp + 0x28u, 0x9u);  // 00528C19 mov dword ptr [esp+0x28], 0x09
    CallAt(c, 0x0011D7C0, 0x00528C26);  // 00528C21 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00528C26 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00528C29 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00528C2D mov bl, al
    W32(c.esp + 0x18u, c.edi);  // 00528C2F mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00528C38);  // 00528C33 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00528C91;  // 00528C3A jz 0x00528C91
    c.edx = R32(0x921DBCu);  // 00528C3C mov edx, [0x00921DBC]
    W8(c.edx + 0x9D4u, uint8_t(0x1u));  // 00528C42 mov byte ptr [edx+0x9D4], 0x01
    c.eax = R32(0x921DBCu);  // 00528C49 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00528C50 jz 0x00528C57
        c.eax = c.eax + 0x4u;  // 00528C52 add eax, 0x04
        goto loc_00528C59;  // 00528C55 jmp 0x00528C59
    }
    c.eax = 0u;  // 00528C57 xor eax, eax
loc_00528C59:
    c.esi = R32(c.eax);  // 00528C59 mov esi, [eax]
    Push(c, 0xCu);  // 00528C5B push 0x0C
    CallAt(c, R32(0x922928u), 0x00528C63);  // 00528C5D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00528C63 add esp, 0x04
    if (c.eax != 0) {  // 00528C68 jz 0x00528C7C
        W32(c.eax, 0x7F5BA0u);  // 00528C6A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x526280u);  // 00528C70 mov dword ptr [eax+0x04], 0x526280
        W32(c.eax + 0x8u, c.esi);  // 00528C77 mov [eax+0x08], esi
        goto loc_00528C7E;  // 00528C7A jmp 0x00528C7E
    }
    c.eax = 0u;  // 00528C7C xor eax, eax
loc_00528C7E:
    Push(c, 0x0u);  // 00528C7E push 0x00
    Push(c, c.eax);  // 00528C80 push eax
    Push(c, c.esi);  // 00528C81 push esi
    Push(c, 0x0u);  // 00528C82 push 0x00
    Push(c, 0x0u);  // 00528C84 push 0x00
    Push(c, 0x0u);  // 00528C86 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00528C8E);  // 00528C88 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00528C8E add esp, 0x18
loc_00528C91:
    c.eax = c.esp + 0xCu;  // 00528C91 lea eax, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 00528C95 push 0x7F4CCC
    Push(c, c.eax);  // 00528C9A push eax
    CallAt(c, 0x0011A6B0, 0x00528CA0);  // 00528C9B call 0x0011A6B0
    Push(c, 0x8021F8u);  // 00528CA0 push 0x8021F8
    Push(c, c.eax);  // 00528CA5 push eax
    W32(c.esp + 0x28u, 0xAu);  // 00528CA6 mov dword ptr [esp+0x28], 0x0A
    CallAt(c, 0x0011D7C0, 0x00528CB3);  // 00528CAE call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00528CB3 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00528CB6 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00528CBA mov bl, al
    W32(c.esp + 0x18u, c.edi);  // 00528CBC mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00528CC5);  // 00528CC0 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00528D1E;  // 00528CC7 jz 0x00528D1E
    c.ecx = R32(0x921DBCu);  // 00528CC9 mov ecx, [0x00921DBC]
    W8(c.ecx + 0x9D4u, uint8_t(0x1u));  // 00528CCF mov byte ptr [ecx+0x9D4], 0x01
    c.eax = R32(0x921DBCu);  // 00528CD6 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00528CDD jz 0x00528CE4
        c.eax = c.eax + 0x4u;  // 00528CDF add eax, 0x04
        goto loc_00528CE6;  // 00528CE2 jmp 0x00528CE6
    }
    c.eax = 0u;  // 00528CE4 xor eax, eax
loc_00528CE6:
    c.esi = R32(c.eax);  // 00528CE6 mov esi, [eax]
    Push(c, 0xCu);  // 00528CE8 push 0x0C
    CallAt(c, R32(0x922928u), 0x00528CF0);  // 00528CEA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00528CF0 add esp, 0x04
    if (c.eax != 0) {  // 00528CF5 jz 0x00528D09
        W32(c.eax, 0x7F5BA0u);  // 00528CF7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x520850u);  // 00528CFD mov dword ptr [eax+0x04], 0x520850
        W32(c.eax + 0x8u, c.esi);  // 00528D04 mov [eax+0x08], esi
        goto loc_00528D0B;  // 00528D07 jmp 0x00528D0B
    }
    c.eax = 0u;  // 00528D09 xor eax, eax
loc_00528D0B:
    Push(c, 0x0u);  // 00528D0B push 0x00
    Push(c, c.eax);  // 00528D0D push eax
    Push(c, c.esi);  // 00528D0E push esi
    Push(c, 0x0u);  // 00528D0F push 0x00
    Push(c, 0x0u);  // 00528D11 push 0x00
    Push(c, 0x0u);  // 00528D13 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00528D1B);  // 00528D15 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00528D1B add esp, 0x18
loc_00528D1E:
    c.edx = c.esp + 0xCu;  // 00528D1E lea edx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 00528D22 push 0x7F4CCC
    Push(c, c.edx);  // 00528D27 push edx
    CallAt(c, 0x0011A6B0, 0x00528D2D);  // 00528D28 call 0x0011A6B0
    Push(c, 0x7FCF38u);  // 00528D2D push 0x7FCF38
    Push(c, c.eax);  // 00528D32 push eax
    W32(c.esp + 0x28u, 0xBu);  // 00528D33 mov dword ptr [esp+0x28], 0x0B
    CallAt(c, 0x0011D7C0, 0x00528D40);  // 00528D3B call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00528D40 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00528D43 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00528D47 mov bl, al
    W32(c.esp + 0x18u, c.edi);  // 00528D49 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00528D52);  // 00528D4D call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00528DAA;  // 00528D54 jz 0x00528DAA
    c.eax = R32(0x921DBCu);  // 00528D56 mov eax, [0x00921DBC]
    W8(c.eax + 0x9D4u, uint8_t(0x1u));  // 00528D5B mov byte ptr [eax+0x9D4], 0x01
    c.eax = R32(0x921DBCu);  // 00528D62 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00528D69 jz 0x00528D70
        c.eax = c.eax + 0x4u;  // 00528D6B add eax, 0x04
        goto loc_00528D72;  // 00528D6E jmp 0x00528D72
    }
    c.eax = 0u;  // 00528D70 xor eax, eax
loc_00528D72:
    c.esi = R32(c.eax);  // 00528D72 mov esi, [eax]
    Push(c, 0xCu);  // 00528D74 push 0x0C
    CallAt(c, R32(0x922928u), 0x00528D7C);  // 00528D76 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00528D7C add esp, 0x04
    if (c.eax != 0) {  // 00528D81 jz 0x00528D95
        W32(c.eax, 0x7F5BA0u);  // 00528D83 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x50B0E0u);  // 00528D89 mov dword ptr [eax+0x04], 0x50B0E0
        W32(c.eax + 0x8u, c.esi);  // 00528D90 mov [eax+0x08], esi
        goto loc_00528D97;  // 00528D93 jmp 0x00528D97
    }
    c.eax = 0u;  // 00528D95 xor eax, eax
loc_00528D97:
    Push(c, 0x0u);  // 00528D97 push 0x00
    Push(c, c.eax);  // 00528D99 push eax
    Push(c, c.esi);  // 00528D9A push esi
    Push(c, 0x0u);  // 00528D9B push 0x00
    Push(c, 0x0u);  // 00528D9D push 0x00
    Push(c, 0x0u);  // 00528D9F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00528DA7);  // 00528DA1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00528DA7 add esp, 0x18
loc_00528DAA:
    c.ecx = c.esp + 0xCu;  // 00528DAA lea ecx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 00528DAE push 0x7F4CCC
    Push(c, c.ecx);  // 00528DB3 push ecx
    CallAt(c, 0x0011A6B0, 0x00528DB9);  // 00528DB4 call 0x0011A6B0
    Push(c, 0x8021F0u);  // 00528DB9 push 0x8021F0
    Push(c, c.eax);  // 00528DBE push eax
    W32(c.esp + 0x28u, 0xCu);  // 00528DBF mov dword ptr [esp+0x28], 0x0C
    CallAt(c, 0x0011D7C0, 0x00528DCC);  // 00528DC7 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00528DCC add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00528DCF lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00528DD3 mov bl, al
    W32(c.esp + 0x18u, c.edi);  // 00528DD5 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00528DDE);  // 00528DD9 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00528E2D;  // 00528DE0 jz 0x00528E2D
    c.edx = R32(0x921DBCu);  // 00528DE2 mov edx, [0x00921DBC]
    W8(c.edx + 0x9D4u, uint8_t(0x1u));  // 00528DE8 mov byte ptr [edx+0x9D4], 0x01
    c.eax = R32(0x921DBCu);  // 00528DEF mov eax, [0x00921DBC]
    c.esi = R32(c.eax + 0x4u);  // 00528DF4 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 00528DF7 push 0x0C
    CallAt(c, R32(0x922928u), 0x00528DFF);  // 00528DF9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00528DFF add esp, 0x04
    if (c.eax != 0) {  // 00528E04 jz 0x00528E18
        W32(c.eax, 0x7F5BA0u);  // 00528E06 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x507420u);  // 00528E0C mov dword ptr [eax+0x04], 0x507420
        W32(c.eax + 0x8u, c.esi);  // 00528E13 mov [eax+0x08], esi
        goto loc_00528E1A;  // 00528E16 jmp 0x00528E1A
    }
    c.eax = 0u;  // 00528E18 xor eax, eax
loc_00528E1A:
    Push(c, 0x0u);  // 00528E1A push 0x00
    Push(c, c.eax);  // 00528E1C push eax
    Push(c, c.esi);  // 00528E1D push esi
    Push(c, 0x0u);  // 00528E1E push 0x00
    Push(c, 0x0u);  // 00528E20 push 0x00
    Push(c, 0x0u);  // 00528E22 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00528E2A);  // 00528E24 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00528E2A add esp, 0x18
loc_00528E2D:
    c.ecx = R32(c.esp + 0x10u);  // 00528E2D mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 00528E31 pop edi
    c.esi = Pop(c);  // 00528E32 pop esi
    c.ebx = Pop(c);  // 00528E33 pop ebx
    W32(c.fs_base, c.ecx);  // 00528E34 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00528E3B add esp, 0x10
    return Ret(c);  // 00528E3E ret
}

// BroLvl_kasserine_pass_Event6SniperJeep_WaitTill_529820 (00529820): the texts KPA_E06_L, KPA_E06_R, Sniper_fire, e6_sniper, finished spawning, targetname, e6_sniper_jeep_path, willyjeep, sniper_jeep, v_willysjeep_desert, script_origin, KPA_Jeep_Crash, tag_driver, driver, tag_passenger, e7_theresourarmor_trigger, script_model; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, ScrWait_NotifyName, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_Wait, BroScr_SpawnDrone, BroLvl_kasspass_CheckWeaponFlash, Scr_StartThread_ent_str_f_f_KASSPASS_52C9B0, BroScr_TriggerOff, Scr_WaitFrames, Scr_CallThread_ent_i_i_KASSPASS_52CED0, BroLvl_kasserine_pass_Scr_CallThread_ent_hash_hash_hash_KASSPASS_WaitFrames_52CF50; the script interface's 0x9221C4, 0x9221E4, 0x922520, 0x922928, 0x92216C, 0x922DF4, 0x922D14, 0x922E0C, 0x9221D0, 0x922AF8, 0x922AF0, 0x9222FC, 0x922B20, 0x9222F0, 0x9224FC, 0x92261C, 0x9224E0, 0x922BA0, 0x922BA4, 0x9224F4, 0x92287C, 0x922880, 0x9221EC, 0x922820, 0x9221A4, 0x9222F4, 0x922548, 0x922540, 0x922168, 0x92218C; an SEH frame
void BroLvl_kasserine_pass_Event6SniperJeep_WaitTill_529820(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00529820 push 0xFFFFFFFF
    Push(c, 0x349079u);  // 00529822 push 0x349079
    c.eax = R32(c.fs_base);  // 00529827 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052982D push eax
    W32(c.fs_base, c.esp);  // 0052982E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 00529835 sub esp, 0x5C
    Push(c, c.ebx);  // 00529838 push ebx
    Push(c, c.ebp);  // 00529839 push ebp
    Push(c, c.esi);  // 0052983A push esi
    Push(c, c.edi);  // 0052983B push edi
    Push(c, 0x802288u);  // 0052983C push 0x802288
    c.ecx = c.esp + 0x18u;  // 00529841 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0052984A);  // 00529845 call 0x0011EB50
    Push(c, 0x0u);  // 0052984A push 0x00
    Push(c, 0x0u);  // 0052984C push 0x00
    Push(c, 0x0u);  // 0052984E push 0x00
    c.eax = c.esp + 0x20u;  // 00529850 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00529854 push 0xD786B4C
    Push(c, c.eax);  // 00529859 push eax
    W32(c.esp + 0x88u, 0x0u);  // 0052985A mov dword ptr [esp+0x88], 0x00
    CallAt(c, R32(0x9221C4u), 0x0052986B);  // 00529865 call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0052986B or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0052986E add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00529871 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00529875 mov esi, eax
    W32(c.esp + 0x74u, c.ebp);  // 00529877 mov [esp+0x74], ebp
    CallAt(c, 0x0011D640, 0x00529880);  // 0052987B call 0x0011D640
    Push(c, 0x80227Cu);  // 00529880 push 0x80227C
    c.ecx = c.esp + 0x18u;  // 00529885 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0052988E);  // 00529889 call 0x0011EB50
    Push(c, 0x0u);  // 0052988E push 0x00
    Push(c, 0x0u);  // 00529890 push 0x00
    Push(c, 0x0u);  // 00529892 push 0x00
    c.ecx = c.esp + 0x20u;  // 00529894 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00529898 push 0xD786B4C
    Push(c, c.ecx);  // 0052989D push ecx
    W32(c.esp + 0x88u, 0x1u);  // 0052989E mov dword ptr [esp+0x88], 0x01
    CallAt(c, R32(0x9221C4u), 0x005298AF);  // 005298A9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005298AF add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005298B2 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 005298B6 mov edi, eax
    W32(c.esp + 0x74u, c.ebp);  // 005298B8 mov [esp+0x74], ebp
    CallAt(c, 0x0011D640, 0x005298C1);  // 005298BC call 0x0011D640
    Push(c, 0x802288u);  // 005298C1 push 0x802288
    c.ecx = c.esp + 0x18u;  // 005298C6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005298CF);  // 005298CA call 0x0011EB50
    Push(c, 0x0u);  // 005298CF push 0x00
    Push(c, 0x0u);  // 005298D1 push 0x00
    Push(c, 0xAC6B7235u);  // 005298D3 push 0xAC6B7235
    c.edx = c.esp + 0x20u;  // 005298D8 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005298DC push edx
    Push(c, c.esi);  // 005298DD push esi
    W32(c.esp + 0x88u, 0x2u);  // 005298DE mov dword ptr [esp+0x88], 0x02
    CallAt(c, R32(0x9221E4u), 0x005298EF);  // 005298E9 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 005298EF add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005298F2 lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.eax);  // 005298F6 mov [esp+0x34], eax
    W32(c.esp + 0x74u, c.ebp);  // 005298FA mov [esp+0x74], ebp
    CallAt(c, 0x0011D640, 0x00529903);  // 005298FE call 0x0011D640
    c.eax = 0xAC6B7235u;  // 00529903 mov eax, 0xAC6B7235
    Push(c, c.eax);  // 00529908 push eax
    Push(c, c.ecx);  // 00529909 push ecx
    c.eax = c.esp;  // 0052990A mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0052990C mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 00529910 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00529917);  // 00529912 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00529917 add esp, 0x08
    Push(c, 0x80227Cu);  // 0052991A push 0x80227C
    c.ecx = c.esp + 0x18u;  // 0052991F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00529928);  // 00529923 call 0x0011EB50
    Push(c, 0x0u);  // 00529928 push 0x00
    Push(c, 0x0u);  // 0052992A push 0x00
    Push(c, 0xAC6B7236u);  // 0052992C push 0xAC6B7236
    c.eax = c.esp + 0x20u;  // 00529931 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00529935 push eax
    Push(c, c.edi);  // 00529936 push edi
    W32(c.esp + 0x88u, 0x3u);  // 00529937 mov dword ptr [esp+0x88], 0x03
    CallAt(c, R32(0x9221E4u), 0x00529948);  // 00529942 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 00529948 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0052994B lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.eax);  // 0052994F mov [esp+0x30], eax
    W32(c.esp + 0x74u, c.ebp);  // 00529953 mov [esp+0x74], ebp
    CallAt(c, 0x0011D640, 0x0052995C);  // 00529957 call 0x0011D640
    c.eax = 0xAC6B7236u;  // 0052995C mov eax, 0xAC6B7236
    Push(c, c.eax);  // 00529961 push eax
    Push(c, c.ecx);  // 00529962 push ecx
    c.eax = c.esp;  // 00529963 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00529965 mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 00529969 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00529970);  // 0052996B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00529970 add esp, 0x08
    Push(c, 0x800024u);  // 00529973 push 0x800024
    c.ecx = c.esp + 0x18u;  // 00529978 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00529981);  // 0052997C call 0x0011EB50
    c.edx = R32(0x921DD0u);  // 00529981 mov edx, [0x00921DD0]
    Push(c, 0x0u);  // 00529987 push 0x00
    Push(c, 0x0u);  // 00529989 push 0x00
    Push(c, 0xED34C1BCu);  // 0052998B push 0xED34C1BC
    c.ecx = c.esp + 0x20u;  // 00529990 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00529994 push ecx
    Push(c, c.edx);  // 00529995 push edx
    W32(c.esp + 0x88u, 0x4u);  // 00529996 mov dword ptr [esp+0x88], 0x04
    CallAt(c, R32(0x9221E4u), 0x005299A7);  // 005299A1 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 005299A7 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005299AA lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.eax);  // 005299AE mov [esp+0x2C], eax
    W32(c.esp + 0x74u, c.ebp);  // 005299B2 mov [esp+0x74], ebp
    CallAt(c, 0x0011D640, 0x005299BB);  // 005299B6 call 0x0011D640
    c.eax = 0xED34C1BCu;  // 005299BB mov eax, 0xED34C1BC
    Push(c, c.eax);  // 005299C0 push eax
    Push(c, c.ecx);  // 005299C1 push ecx
    c.ecx = R32(0x921DD0u);  // 005299C2 mov ecx, [0x00921DD0]
    c.eax = c.esp;  // 005299C8 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005299CA mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 005299CE mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005299D5);  // 005299D0 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005299D5 add esp, 0x08
    Push(c, 0x802270u);  // 005299D8 push 0x802270
    c.ecx = c.esp + 0x18u;  // 005299DD lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005299E6);  // 005299E1 call 0x0011EB50
    Push(c, 0x0u);  // 005299E6 push 0x00
    Push(c, 0x0u);  // 005299E8 push 0x00
    Push(c, 0x0u);  // 005299EA push 0x00
    c.edx = c.esp + 0x20u;  // 005299EC lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005299F0 push 0xD786B4C
    Push(c, c.edx);  // 005299F5 push edx
    W32(c.esp + 0x88u, 0x5u);  // 005299F6 mov dword ptr [esp+0x88], 0x05
    CallAt(c, R32(0x9221C4u), 0x00529A07);  // 00529A01 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00529A07 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00529A0A lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00529A0E mov esi, eax
    W32(c.esp + 0x74u, c.ebp);  // 00529A10 mov [esp+0x74], ebp
    CallAt(c, 0x0011D640, 0x00529A19);  // 00529A14 call 0x0011D640
    Push(c, 0x0u);  // 00529A19 push 0x00
    Push(c, c.esi);  // 00529A1B push esi
    CallAt(c, R32(0x922520u), 0x00529A22);  // 00529A1C call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00529A22 add esp, 0x08
    c.edi = c.eax;  // 00529A25 mov edi, eax
    Push(c, 0x7F6000u);  // 00529A27 push 0x7F6000
    Push(c, c.ecx);  // 00529A2C push ecx
    c.eax = c.esp;  // 00529A2D mov eax, esp
    W32(c.esp + 0x2Cu, c.edi);  // 00529A2F mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.esp);  // 00529A33 mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 00529A37 mov [eax], edi
    CallAt(c, 0x0011E750, 0x00529A3E);  // 00529A39 call 0x0011E750
    Push(c, 0xCu);  // 00529A3E push 0x0C
    CallAt(c, R32(0x922928u), 0x00529A46);  // 00529A40 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00529A46 add esp, 0x0C
    if (c.eax != 0) {  // 00529A4B jz 0x00529A5F
        W32(c.eax, 0x7F5BA0u);  // 00529A4D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 00529A53 mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.edi);  // 00529A5A mov [eax+0x08], edi
        goto loc_00529A61;  // 00529A5D jmp 0x00529A61
    }
    c.eax = 0u;  // 00529A5F xor eax, eax
loc_00529A61:
    Push(c, 0x0u);  // 00529A61 push 0x00
    Push(c, c.eax);  // 00529A63 push eax
    Push(c, c.edi);  // 00529A64 push edi
    Push(c, 0x0u);  // 00529A65 push 0x00
    Push(c, 0x0u);  // 00529A67 push 0x00
    Push(c, 0x0u);  // 00529A69 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00529A71);  // 00529A6B call [0x0092216C]
    Push(c, 0x3F800000u);  // 00529A71 push 0x3F800000
    Push(c, c.edi);  // 00529A76 push edi
    CallAt(c, R32(0x922DF4u), 0x00529A7D);  // 00529A77 call [0x00922DF4]
    Push(c, 0x1u);  // 00529A7D push 0x01
    Push(c, c.edi);  // 00529A7F push edi
    CallAt(c, R32(0x922D14u), 0x00529A86);  // 00529A80 call [0x00922D14]
    Push(c, 0x1u);  // 00529A86 push 0x01
    Push(c, c.edi);  // 00529A88 push edi
    CallAt(c, R32(0x922E0Cu), 0x00529A8F);  // 00529A89 call [0x00922E0C]
    Push(c, c.edi);  // 00529A8F push edi
    CallAt(c, 0x0011DB20, 0x00529A95);  // 00529A90 call 0x0011DB20
    c.esi = c.eax;  // 00529A95 mov esi, eax
    c.esp = c.esp + 0x34u;  // 00529A97 add esp, 0x34
    if (c.esi == 0) {  // 00529A9C jnz 0x00529AA3
        c.esi = 0x922E94u;  // 00529A9E mov esi, 0x922E94
    }
    Push(c, 0x65A4B507u);  // 00529AA3 push 0x65A4B507
    c.ecx = c.esi;  // 00529AA8 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00529AAF);  // 00529AAA call 0x0011DB70
    if (c.eax == 0) {  // 00529AB1 jnz 0x00529AC5
        c.eax = R32(0x922EB4u);  // 00529AB3 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 00529AB8 push eax
        Push(c, 0x65A4B507u);  // 00529AB9 push 0x65A4B507
        c.ecx = c.esi;  // 00529ABE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00529AC5);  // 00529AC0 call 0x0011EA10
    }
    Push(c, 0x82DDA8u);  // 00529AC5 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 00529ACA lea ecx, [esp+0x20]
    W32(c.eax, 0x434F5CD4u);  // 00529ACE mov dword ptr [eax], 0x434F5CD4
    CallAt(c, 0x0011EB50, 0x00529AD9);  // 00529AD4 call 0x0011EB50
    c.ebx = 0x6u;  // 00529AD9 mov ebx, 0x06
    Push(c, 0x80225Cu);  // 00529ADE push 0x80225C
    c.ecx = c.esp + 0x18u;  // 00529AE3 lea ecx, [esp+0x18]
    W32(c.esp + 0x78u, c.ebx);  // 00529AE7 mov [esp+0x78], ebx
    CallAt(c, 0x0011EB50, 0x00529AF0);  // 00529AEB call 0x0011EB50
    Push(c, 0x0u);  // 00529AF0 push 0x00
    Push(c, 0x0u);  // 00529AF2 push 0x00
    c.eax = c.esp + 0x24u;  // 00529AF4 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00529AF8 push eax
    c.ecx = c.esp + 0x20u;  // 00529AF9 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00529AFD push ecx
    W8(c.esp + 0x84u, uint8_t(0x7u));  // 00529AFE mov byte ptr [esp+0x84], 0x07
    CallAt(c, R32(0x9221D0u), 0x00529B0C);  // 00529B06 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00529B0C add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00529B0F lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.eax);  // 00529B13 mov [esp+0x18], eax
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 00529B17 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x00529B20);  // 00529B1B call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00529B20 lea ecx, [esp+0x1C]
    W32(c.esp + 0x74u, c.ebp);  // 00529B24 mov [esp+0x74], ebp
    CallAt(c, 0x0011D640, 0x00529B2D);  // 00529B28 call 0x0011D640
    Push(c, 0x7F4948u);  // 00529B2D push 0x7F4948
    c.ecx = c.esp + 0x24u;  // 00529B32 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00529B3B);  // 00529B36 call 0x0011EB50
    Push(c, 0x8009B0u);  // 00529B3B push 0x8009B0
    c.ecx = c.esp + 0x18u;  // 00529B40 lea ecx, [esp+0x18]
    W32(c.esp + 0x78u, 0x8u);  // 00529B44 mov dword ptr [esp+0x78], 0x08
    CallAt(c, 0x0011EB50, 0x00529B51);  // 00529B4C call 0x0011EB50
    SetLow8(c.ebx, 0x9u);  // 00529B51 mov bl, 0x09
    Push(c, 0x80099Cu);  // 00529B53 push 0x80099C
    c.ecx = c.esp + 0x20u;  // 00529B58 lea ecx, [esp+0x20]
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 00529B5C mov byte ptr [esp+0x78], bl
    CallAt(c, 0x0011EB50, 0x00529B65);  // 00529B60 call 0x0011EB50
    c.edx = R32(c.esp + 0x18u);  // 00529B65 mov edx, [esp+0x18]
    Push(c, c.edx);  // 00529B69 push edx
    c.eax = c.esp + 0x58u;  // 00529B6A lea eax, [esp+0x58]
    Push(c, c.eax);  // 00529B6E push eax
    W8(c.esp + 0x7Cu, uint8_t(0xAu));  // 00529B6F mov byte ptr [esp+0x7C], 0x0A
    CallAt(c, R32(0x922AF8u), 0x00529B7A);  // 00529B74 call [0x00922AF8]
    c.ecx = R32(c.eax);  // 00529B7A mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 00529B7C mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 00529B80 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x20u);  // 00529B83 mov ecx, [esp+0x20]
    W32(c.esp + 0x48u, c.edx);  // 00529B87 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 00529B8B mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00529B8E push ecx
    c.edx = c.esp + 0x6Cu;  // 00529B8F lea edx, [esp+0x6C]
    Push(c, c.edx);  // 00529B93 push edx
    W32(c.esp + 0x54u, c.eax);  // 00529B94 mov [esp+0x54], eax
    CallAt(c, R32(0x922AF0u), 0x00529B9E);  // 00529B98 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 00529B9E mov ecx, [eax]
    W32(c.esp + 0x58u, c.ecx);  // 00529BA0 mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x4u);  // 00529BA4 mov edx, [eax+0x04]
    c.ecx = R32(0x921DBCu);  // 00529BA7 mov ecx, [0x00921DBC]
    W32(c.esp + 0x5Cu, c.edx);  // 00529BAD mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x8u);  // 00529BB1 mov eax, [eax+0x08]
    W32(c.esp + 0x60u, c.eax);  // 00529BB4 mov [esp+0x60], eax
    c.eax = R32(c.ecx + 0x844u);  // 00529BB8 mov eax, [ecx+0x844]
    Push(c, c.eax);  // 00529BBE push eax
    c.edx = c.esp + 0x50u;  // 00529BBF lea edx, [esp+0x50]
    Push(c, c.edx);  // 00529BC3 push edx
    c.eax = c.esp + 0x60u;  // 00529BC4 lea eax, [esp+0x60]
    Push(c, c.eax);  // 00529BC8 push eax
    c.ecx = c.esp + 0x3Cu;  // 00529BC9 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00529BCD push ecx
    c.edx = c.esp + 0x34u;  // 00529BCE lea edx, [esp+0x34]
    Push(c, c.edx);  // 00529BD2 push edx
    c.eax = c.esp + 0x40u;  // 00529BD3 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00529BD7 push eax
    CallAt(c, R32(0x9222FCu), 0x00529BDE);  // 00529BD8 call [0x009222FC]
    c.esp = c.esp + 0x28u;  // 00529BDE add esp, 0x28
    c.esi = c.eax;  // 00529BE1 mov esi, eax
    c.ecx = c.esp + 0x1Cu;  // 00529BE3 lea ecx, [esp+0x1C]
    W32(c.esp + 0x28u, c.esi);  // 00529BE7 mov [esp+0x28], esi
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 00529BEB mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x00529BF4);  // 00529BEF call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00529BF4 lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t(0x8u));  // 00529BF8 mov byte ptr [esp+0x74], 0x08
    CallAt(c, 0x0011D640, 0x00529C02);  // 00529BFD call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 00529C02 lea ecx, [esp+0x20]
    W32(c.esp + 0x74u, c.ebp);  // 00529C06 mov [esp+0x74], ebp
    CallAt(c, 0x0011D640, 0x00529C0F);  // 00529C0A call 0x0011D640
    Push(c, 0x0u);  // 00529C0F push 0x00
    CallAt(c, 0x0011E4F0, 0x00529C16);  // 00529C11 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00529C16 add esp, 0x04
    Push(c, 0x83AB88u);  // 00529C19 push 0x83AB88
    c.ecx = c.esp + 0x24u;  // 00529C1E lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00529C27);  // 00529C22 call 0x0011EB50
    c.ecx = c.esp + 0x60u;  // 00529C27 lea ecx, [esp+0x60]
    Push(c, c.esi);  // 00529C2B push esi
    Push(c, c.ecx);  // 00529C2C push ecx
    W32(c.esp + 0x7Cu, 0xBu);  // 00529C2D mov dword ptr [esp+0x7C], 0x0B
    CallAt(c, R32(0x922B20u), 0x00529C3B);  // 00529C35 call [0x00922B20]
    c.edx = R32(c.eax);  // 00529C3B mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 00529C3D mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 00529C41 mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 00529C44 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 00529C48 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 00529C4B push 0x00
    c.eax = c.esp + 0x54u;  // 00529C4D lea eax, [esp+0x54]
    Push(c, c.eax);  // 00529C51 push eax
    c.ecx = c.esp + 0x30u;  // 00529C52 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00529C56 push ecx
    W32(c.esp + 0x64u, c.edx);  // 00529C57 mov [esp+0x64], edx
    CallAt(c, R32(0x9222F0u), 0x00529C61);  // 00529C5B call [0x009222F0]
    c.edx = R32(0x921DBCu);  // 00529C61 mov edx, [0x00921DBC]
    c.esp = c.esp + 0x14u;  // 00529C67 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 00529C6A lea ecx, [esp+0x20]
    W32(c.edx + 0x998u, c.eax);  // 00529C6E mov [edx+0x998], eax
    W32(c.esp + 0x74u, c.ebp);  // 00529C74 mov [esp+0x74], ebp
    CallAt(c, 0x0011D640, 0x00529C7D);  // 00529C78 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 00529C7D mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x998u);  // 00529C82 mov eax, [eax+0x998]
    Push(c, c.esi);  // 00529C88 push esi
    Push(c, c.eax);  // 00529C89 push eax
    CallAt(c, R32(0x9224FCu), 0x00529C90);  // 00529C8A call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 00529C90 add esp, 0x08
    Push(c, 0x80224Cu);  // 00529C93 push 0x80224C
    c.ecx = c.esp + 0x24u;  // 00529C98 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00529CA1);  // 00529C9C call 0x0011EB50
    c.ecx = R32(0x921DBCu);  // 00529CA1 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x998u);  // 00529CA7 mov eax, [ecx+0x998]
    Push(c, 0x0u);  // 00529CAD push 0x00
    Push(c, 0x0u);  // 00529CAF push 0x00
    Push(c, 0x25635B90u);  // 00529CB1 push 0x25635B90
    c.edx = c.esp + 0x2Cu;  // 00529CB6 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00529CBA push edx
    Push(c, c.eax);  // 00529CBB push eax
    W32(c.esp + 0x88u, 0xCu);  // 00529CBC mov dword ptr [esp+0x88], 0x0C
    CallAt(c, R32(0x9221E4u), 0x00529CCD);  // 00529CC7 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 00529CCD add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 00529CD0 lea ecx, [esp+0x20]
    W32(c.esp + 0x1Cu, c.eax);  // 00529CD4 mov [esp+0x1C], eax
    W32(c.esp + 0x74u, c.ebp);  // 00529CD8 mov [esp+0x74], ebp
    CallAt(c, 0x0011D640, 0x00529CE1);  // 00529CDC call 0x0011D640
    c.eax = 0x25635B90u;  // 00529CE1 mov eax, 0x25635B90
    Push(c, c.eax);  // 00529CE6 push eax
    Push(c, c.ecx);  // 00529CE7 push ecx
    c.ecx = R32(0x921DBCu);  // 00529CE8 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x998u);  // 00529CEE mov edx, [ecx+0x998]
    c.eax = c.esp;  // 00529CF4 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00529CF6 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00529CFA mov [eax], edx
    CallAt(c, 0x0011E570, 0x00529D01);  // 00529CFC call 0x0011E570
    Push(c, c.esi);  // 00529D01 push esi
    CallAt(c, 0x0011DB20, 0x00529D07);  // 00529D02 call 0x0011DB20
    c.ebx = c.eax;  // 00529D07 mov ebx, eax
    c.esp = c.esp + 0xCu;  // 00529D09 add esp, 0x0C
    if (c.ebx == 0) {  // 00529D0E jnz 0x00529D15
        c.ebx = 0x922E94u;  // 00529D10 mov ebx, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 00529D15 push 0xF895A04C
    c.ecx = c.ebx;  // 00529D1A mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x00529D21);  // 00529D1C call 0x0011DB70
    if (c.eax == 0) {  // 00529D23 jnz 0x00529D37
        c.eax = R32(0x922EB4u);  // 00529D25 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 00529D2A push eax
        Push(c, 0xF895A04Cu);  // 00529D2B push 0xF895A04C
        c.ecx = c.ebx;  // 00529D30 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x00529D37);  // 00529D32 call 0x0011EA10
    }
    Push(c, 0x7F5C28u);  // 00529D37 push 0x7F5C28
    c.ecx = c.esp + 0x24u;  // 00529D3C lea ecx, [esp+0x24]
    W32(c.eax, 0xE2AAA9BEu);  // 00529D40 mov dword ptr [eax], 0xE2AAA9BE
    CallAt(c, 0x0011EB50, 0x00529D4B);  // 00529D46 call 0x0011EB50
    c.eax = R32(0x922EC0u);  // 00529D4B mov eax, [0x00922EC0]
    Push(c, c.eax);  // 00529D50 push eax
    Push(c, c.ecx);  // 00529D51 push ecx
    c.ecx = c.esp;  // 00529D52 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00529D54 mov [esp+0x1C], esp
    c.ebx = 0xDu;  // 00529D58 mov ebx, 0x0D
    Push(c, 0x7FC068u);  // 00529D5D push 0x7FC068
    W32(c.esp + 0x80u, c.ebx);  // 00529D62 mov [esp+0x80], ebx
    CallAt(c, 0x0011EB50, 0x00529D6E);  // 00529D69 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00529D6E movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x28u;  // 00529D76 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00529D7A push ecx
    c.edx = c.esp + 0x48u;  // 00529D7B lea edx, [esp+0x48]
    Push(c, c.edx);  // 00529D7F push edx
    Push(c, c.esi);  // 00529D80 push esi
    W8(c.esp + 0x88u, uint8_t(0xEu));  // 00529D81 mov byte ptr [esp+0x88], 0x0E
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00529D89 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00529D8F movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00529D95 movss [esp+0x58], xmm0
    CallAt(c, R32(0x92261Cu), 0x00529DA1);  // 00529D9B call [0x0092261C]
    c.ecx = R32(c.esp + 0x50u);  // 00529DA1 mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x54u);  // 00529DA5 mov edx, [esp+0x54]
    c.eax = c.esp;  // 00529DA9 mov eax, esp
    W32(c.eax, c.ecx);  // 00529DAB mov [eax], ecx
    c.ecx = R32(c.esp + 0x58u);  // 00529DAD mov ecx, [esp+0x58]
    W32(c.eax + 0x4u, c.edx);  // 00529DB1 mov [eax+0x04], edx
    c.edx = c.esp + 0x4Cu;  // 00529DB4 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 00529DB8 push edx
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 00529DB9 mov byte ptr [esp+0x8C], bl
    W32(c.eax + 0x8u, c.ecx);  // 00529DC0 mov [eax+0x08], ecx
    CallAt(c, 0x00169810, 0x00529DC8);  // 00529DC3 call 0x00169810
    c.ebx = R32(c.eax);  // 00529DC8 mov ebx, [eax]
    c.esp = c.esp + 0x18u;  // 00529DCA add esp, 0x18
    c.ecx = c.esp + 0x20u;  // 00529DCD lea ecx, [esp+0x20]
    W32(c.esp + 0x74u, c.ebp);  // 00529DD1 mov [esp+0x74], ebp
    CallAt(c, 0x0011D640, 0x00529DDA);  // 00529DD5 call 0x0011D640
    Push(c, c.ebx);  // 00529DDA push ebx
    CallAt(c, 0x0011DB20, 0x00529DE0);  // 00529DDB call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00529DE0 add esp, 0x04
    ua = c.eax;
    W32(c.esp + 0x14u, c.eax);  // 00529DE5 mov [esp+0x14], eax
    if (ua == 0) {  // 00529DE9 jnz 0x00529DF7
        W32(c.esp + 0x14u, 0x922E94u);  // 00529DEB mov dword ptr [esp+0x14], 0x922E94
        c.eax = R32(c.esp + 0x14u);  // 00529DF3 mov eax, [esp+0x14]
    }
    Push(c, 0x65A4B507u);  // 00529DF7 push 0x65A4B507
    c.ecx = c.eax;  // 00529DFC mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00529E03);  // 00529DFE call 0x0011DB70
    if (c.eax == 0) {  // 00529E05 jnz 0x00529E1B
        c.eax = R32(0x922EB4u);  // 00529E07 mov eax, [0x00922EB4]
        c.ecx = R32(c.esp + 0x14u);  // 00529E0C mov ecx, [esp+0x14]
        Push(c, c.eax);  // 00529E10 push eax
        Push(c, 0x65A4B507u);  // 00529E11 push 0x65A4B507
        CallAt(c, 0x0011EA10, 0x00529E1B);  // 00529E16 call 0x0011EA10
    }
    Push(c, c.ebx);  // 00529E1B push ebx
    W32(c.eax, 0xCF1554D2u);  // 00529E1C mov dword ptr [eax], 0xCF1554D2
    CallAt(c, R32(0x9224E0u), 0x00529E28);  // 00529E22 call [0x009224E0]
    c.eax = c.esp + 0x64u;  // 00529E28 lea eax, [esp+0x64]
    Push(c, c.esi);  // 00529E2C push esi
    Push(c, c.eax);  // 00529E2D push eax
    CallAt(c, R32(0x922BA0u), 0x00529E34);  // 00529E2E call [0x00922BA0]
    c.edx = R32(c.eax);  // 00529E34 mov edx, [eax]
    c.ecx = c.esp;  // 00529E36 mov ecx, esp
    W32(c.ecx, c.edx);  // 00529E38 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00529E3A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00529E3D mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00529E40 mov [ecx+0x04], edx
    Push(c, c.ebx);  // 00529E43 push ebx
    W32(c.ecx + 0x8u, c.eax);  // 00529E44 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x00529E4D);  // 00529E47 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 00529E4D add esp, 0x10
    Push(c, 0x7F5C28u);  // 00529E50 push 0x7F5C28
    c.ecx = c.esp + 0x24u;  // 00529E55 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00529E5E);  // 00529E59 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00529E5E xorps xmm0, xmm0
    Push(c, 0x0u);  // 00529E61 push 0x00
    c.ecx = c.esp + 0x4Cu;  // 00529E63 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00529E67 push ecx
    c.edx = c.esp + 0x44u;  // 00529E68 lea edx, [esp+0x44]
    Push(c, c.edx);  // 00529E6C push edx
    c.eax = c.esp + 0x2Cu;  // 00529E6D lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00529E71 push eax
    Push(c, c.esi);  // 00529E72 push esi
    Push(c, c.ebx);  // 00529E73 push ebx
    W32(c.esp + 0x8Cu, 0xFu);  // 00529E74 mov dword ptr [esp+0x8C], 0x0F
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00529E7F movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00529E85 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00529E8B movss [esp+0x68], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00529E91 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00529E97 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00529E9D movss [esp+0x5C], xmm0
    CallAt(c, R32(0x9224F4u), 0x00529EA9);  // 00529EA3 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 00529EA9 add esp, 0x18
    c.ecx = c.esp + 0x20u;  // 00529EAC lea ecx, [esp+0x20]
    W32(c.esp + 0x74u, c.ebp);  // 00529EB0 mov [esp+0x74], ebp
    CallAt(c, 0x0011D640, 0x00529EB9);  // 00529EB4 call 0x0011D640
    Push(c, c.ecx);  // 00529EB9 push ecx
    c.ecx = c.esp;  // 00529EBA mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00529EBC mov [esp+0x3C], esp
    Push(c, 0x7F5C18u);  // 00529EC0 push 0x7F5C18
    CallAt(c, 0x0011EB50, 0x00529ECA);  // 00529EC5 call 0x0011EB50
    Push(c, c.ecx);  // 00529ECA push ecx
    c.eax = c.esp;  // 00529ECB mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00529ECD mov [esp+0x40], esp
    Push(c, c.ecx);  // 00529ED1 push ecx
    W32(c.eax, c.esi);  // 00529ED2 mov [eax], esi
    c.eax = c.esp;  // 00529ED4 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 00529ED6 mov [esp+0x44], esp
    W32(c.eax, c.edi);  // 00529EDA mov [eax], edi
    CallAt(c, 0x004EB0E0, 0x00529EE1);  // 00529EDC call 0x004EB0E0
    c.esp = c.esp + 0xCu;  // 00529EE1 add esp, 0x0C
    Push(c, 0x7F5C18u);  // 00529EE4 push 0x7F5C18
    c.ecx = c.esp + 0x24u;  // 00529EE9 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00529EF2);  // 00529EED call 0x0011EB50
    c.ecx = c.esp + 0x13u;  // 00529EF2 lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 00529EF6 push ecx
    Push(c, c.eax);  // 00529EF7 push eax
    c.edx = c.esp + 0x30u;  // 00529EF8 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00529EFC push edx
    Push(c, c.ecx);  // 00529EFD push ecx
    c.eax = c.esp;  // 00529EFE mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00529F00 mov [esp+0x48], esp
    Push(c, 0x51CD30u);  // 00529F04 push 0x51CD30
    Push(c, 0x0u);  // 00529F09 push 0x00
    Push(c, 0x0u);  // 00529F0B push 0x00
    Push(c, 0x0u);  // 00529F0D push 0x00
    Push(c, 0x0u);  // 00529F0F push 0x00
    W32(c.esp + 0x98u, 0x10u);  // 00529F11 mov dword ptr [esp+0x98], 0x10
    W8(c.esp + 0x37u, uint8_t(0x1u));  // 00529F1C mov byte ptr [esp+0x37], 0x01
    W32(c.eax, c.edi);  // 00529F21 mov [eax], edi
    CallAt(c, 0x0052C9B0, 0x00529F28);  // 00529F23 call 0x0052C9B0
    c.esp = c.esp + 0x24u;  // 00529F28 add esp, 0x24
    W32(c.esp + 0x74u, c.ebp);  // 00529F2B mov [esp+0x74], ebp
    c.ecx = c.esp + 0x20u;  // 00529F2F lea ecx, [esp+0x20]
    CallAt(c, 0x0011D640, 0x00529F38);  // 00529F33 call 0x0011D640
    Push(c, 0x10u);  // 00529F38 push 0x10
    CallAt(c, R32(0x922928u), 0x00529F40);  // 00529F3A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00529F40 add esp, 0x04
    if (c.eax != 0) {  // 00529F45 jz 0x00529F5C
        W32(c.eax, 0x7F4A28u);  // 00529F47 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x4F18C0u);  // 00529F4D mov dword ptr [eax+0x04], 0x4F18C0
        W32(c.eax + 0x8u, c.ebx);  // 00529F54 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.esi);  // 00529F57 mov [eax+0x0C], esi
        goto loc_00529F5E;  // 00529F5A jmp 0x00529F5E
    }
    c.eax = 0u;  // 00529F5C xor eax, eax
loc_00529F5E:
    Push(c, 0x0u);  // 00529F5E push 0x00
    Push(c, c.eax);  // 00529F60 push eax
    Push(c, c.ebx);  // 00529F61 push ebx
    Push(c, 0x0u);  // 00529F62 push 0x00
    Push(c, 0x0u);  // 00529F64 push 0x00
    Push(c, 0x0u);  // 00529F66 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00529F6E);  // 00529F68 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00529F6E add esp, 0x18
    Push(c, 0x80147Cu);  // 00529F71 push 0x80147C
    c.ecx = c.esp + 0x24u;  // 00529F76 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00529F7F);  // 00529F7A call 0x0011EB50
    Push(c, 0x0u);  // 00529F7F push 0x00
    Push(c, 0x0u);  // 00529F81 push 0x00
    Push(c, 0x0u);  // 00529F83 push 0x00
    c.eax = c.esp + 0x2Cu;  // 00529F85 lea eax, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 00529F89 push 0xD786B4C
    Push(c, c.eax);  // 00529F8E push eax
    W32(c.esp + 0x88u, 0x11u);  // 00529F8F mov dword ptr [esp+0x88], 0x11
    CallAt(c, R32(0x9221C4u), 0x00529FA0);  // 00529F9A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00529FA0 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 00529FA3 lea ecx, [esp+0x20]
    c.edi = c.eax;  // 00529FA7 mov edi, eax
    W32(c.esp + 0x74u, c.ebp);  // 00529FA9 mov [esp+0x74], ebp
    CallAt(c, 0x0011D640, 0x00529FB2);  // 00529FAD call 0x0011D640
    Push(c, c.ecx);  // 00529FB2 push ecx
    c.eax = c.esp;  // 00529FB3 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00529FB5 mov [esp+0x3C], esp
    W32(c.eax, c.edi);  // 00529FB9 mov [eax], edi
    CallAt(c, 0x0019B830, 0x00529FC0);  // 00529FBB call 0x0019B830
    c.ecx = c.esp + 0x1Cu;  // 00529FC0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00529FC4 push ecx
    Push(c, c.esi);  // 00529FC5 push esi
    CallAt(c, R32(0x92287Cu), 0x00529FCC);  // 00529FC6 call [0x0092287C]
    Push(c, 0x0u);  // 00529FCC push 0x00
    CallAt(c, 0x0011E4F0, 0x00529FD3);  // 00529FCE call 0x0011E4F0
    Push(c, c.esi);  // 00529FD3 push esi
    CallAt(c, R32(0x922880u), 0x00529FDA);  // 00529FD4 call [0x00922880]
    c.edx = R32(c.esp + 0x30u);  // 00529FDA mov edx, [esp+0x30]
    Push(c, c.edx);  // 00529FDE push edx
    CallAt(c, R32(0x9221ECu), 0x00529FE5);  // 00529FDF call [0x009221EC]
    c.eax = R32(0x921DBCu);  // 00529FE5 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00529FEA add esp, 0x18
    if (c.eax != 0) {  // 00529FEF jz 0x00529FF6
        c.eax = c.eax + 0x4u;  // 00529FF1 add eax, 0x04
        goto loc_00529FF8;  // 00529FF4 jmp 0x00529FF8
    }
    c.eax = 0u;  // 00529FF6 xor eax, eax
loc_00529FF8:
    LoadSS(c, 0, R32(0x83EC24u));  // 00529FF8 movss xmm0, dword ptr [0x0083EC24]
    c.edi = R32(c.eax);  // 0052A000 mov edi, [eax]
    Push(c, 0x10u);  // 0052A002 push 0x10
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0052A004 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922928u), 0x0052A010);  // 0052A00A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052A010 add esp, 0x04
    if (c.eax != 0) {  // 0052A015 jz 0x0052A030
        c.ecx = R32(c.esp + 0x28u);  // 0052A017 mov ecx, [esp+0x28]
        W32(c.eax, 0x7F4A70u);  // 0052A01B mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x4F4090u);  // 0052A021 mov dword ptr [eax+0x04], 0x4F4090
        W32(c.eax + 0x8u, c.edi);  // 0052A028 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 0052A02B mov [eax+0x0C], ecx
        goto loc_0052A032;  // 0052A02E jmp 0x0052A032
    }
    c.eax = 0u;  // 0052A030 xor eax, eax
loc_0052A032:
    Push(c, 0x0u);  // 0052A032 push 0x00
    Push(c, c.eax);  // 0052A034 push eax
    Push(c, c.edi);  // 0052A035 push edi
    Push(c, 0x0u);  // 0052A036 push 0x00
    Push(c, 0x0u);  // 0052A038 push 0x00
    Push(c, 0x0u);  // 0052A03A push 0x00
    CallAt(c, R32(0x92216Cu), 0x0052A042);  // 0052A03C call [0x0092216C]
    c.edx = R32(0x921DD0u);  // 0052A042 mov edx, [0x00921DD0]
    Push(c, 0x0u);  // 0052A048 push 0x00
    Push(c, c.edx);  // 0052A04A push edx
    CallAt(c, R32(0x922820u), 0x0052A051);  // 0052A04B call [0x00922820]
    c.esp = c.esp + 0x20u;  // 0052A051 add esp, 0x20
    c.eax = 0x485DE552u;  // 0052A054 mov eax, 0x485DE552
    Push(c, c.eax);  // 0052A059 push eax
    Push(c, c.ecx);  // 0052A05A push ecx
    c.eax = c.esp;  // 0052A05B mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0052A05D mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 0052A061 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0052A068);  // 0052A063 call 0x0011E570
    Push(c, 0x6088A08u);  // 0052A068 push 0x6088A08
    Push(c, c.ebx);  // 0052A06D push ebx
    CallAt(c, R32(0x9221A4u), 0x0052A074);  // 0052A06E call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0052A074 add esp, 0x10
    Push(c, 0x83AB98u);  // 0052A077 push 0x83AB98
    c.ecx = c.esp + 0x24u;  // 0052A07C lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0052A085);  // 0052A080 call 0x0011EB50
    c.eax = R32(c.esp + 0x7Cu);  // 0052A085 mov eax, [esp+0x7C]
    Push(c, c.eax);  // 0052A089 push eax
    c.ecx = c.esp + 0x64u;  // 0052A08A lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 0052A08E push ecx
    W32(c.esp + 0x7Cu, 0x12u);  // 0052A08F mov dword ptr [esp+0x7C], 0x12
    CallAt(c, R32(0x922B20u), 0x0052A09D);  // 0052A097 call [0x00922B20]
    c.edx = R32(c.eax);  // 0052A09D mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 0052A09F mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 0052A0A3 mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 0052A0A6 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 0052A0AA mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0052A0AD push 0x00
    Push(c, 0x0u);  // 0052A0AF push 0x00
    c.eax = c.esp + 0x58u;  // 0052A0B1 lea eax, [esp+0x58]
    Push(c, c.eax);  // 0052A0B5 push eax
    c.ecx = c.esp + 0x34u;  // 0052A0B6 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0052A0BA push ecx
    W32(c.esp + 0x68u, c.edx);  // 0052A0BB mov [esp+0x68], edx
    CallAt(c, R32(0x9222F4u), 0x0052A0C5);  // 0052A0BF call [0x009222F4]
    c.edi = c.eax;  // 0052A0C5 mov edi, eax
    c.esp = c.esp + 0x18u;  // 0052A0C7 add esp, 0x18
    c.ecx = c.esp + 0x20u;  // 0052A0CA lea ecx, [esp+0x20]
    W32(c.esp + 0x1Cu, c.edi);  // 0052A0CE mov [esp+0x1C], edi
    W32(c.esp + 0x74u, c.ebp);  // 0052A0D2 mov [esp+0x74], ebp
    CallAt(c, 0x0011D640, 0x0052A0DB);  // 0052A0D6 call 0x0011D640
    c.edx = R32(c.esp + 0x7Cu);  // 0052A0DB mov edx, [esp+0x7C]
    Push(c, c.edx);  // 0052A0DF push edx
    c.eax = c.esp + 0x64u;  // 0052A0E0 lea eax, [esp+0x64]
    Push(c, c.eax);  // 0052A0E4 push eax
    CallAt(c, R32(0x922BA0u), 0x0052A0EB);  // 0052A0E5 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0052A0EB mov edx, [eax]
    Push(c, c.ecx);  // 0052A0ED push ecx
    c.ecx = c.esp;  // 0052A0EE mov ecx, esp
    W32(c.ecx, c.edx);  // 0052A0F0 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0052A0F2 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0052A0F5 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0052A0F8 mov [ecx+0x04], edx
    Push(c, c.edi);  // 0052A0FB push edi
    W32(c.ecx + 0x8u, c.eax);  // 0052A0FC mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0052A105);  // 0052A0FF call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0052A105 add esp, 0x10
    Push(c, 0x80099Cu);  // 0052A108 push 0x80099C
    c.ecx = c.esp + 0x24u;  // 0052A10D lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0052A116);  // 0052A111 call 0x0011EB50
    c.ecx = R32(0x921DBCu);  // 0052A116 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x844u);  // 0052A11C mov eax, [ecx+0x844]
    Push(c, c.eax);  // 0052A122 push eax
    c.edx = c.esp + 0x24u;  // 0052A123 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0052A127 push edx
    Push(c, c.edi);  // 0052A128 push edi
    W32(c.esp + 0x80u, 0x13u);  // 0052A129 mov dword ptr [esp+0x80], 0x13
    CallAt(c, R32(0x922548u), 0x0052A13A);  // 0052A134 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0052A13A add esp, 0x0C
    c.ecx = c.esp + 0x20u;  // 0052A13D lea ecx, [esp+0x20]
    W32(c.esp + 0x74u, c.ebp);  // 0052A141 mov [esp+0x74], ebp
    CallAt(c, 0x0011D640, 0x0052A14A);  // 0052A145 call 0x0011D640
    Push(c, c.ecx);  // 0052A14A push ecx
    c.ecx = c.esp;  // 0052A14B mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0052A14D mov [esp+0x3C], esp
    Push(c, 0x7F5C18u);  // 0052A151 push 0x7F5C18
    CallAt(c, 0x0011EB50, 0x0052A15B);  // 0052A156 call 0x0011EB50
    Push(c, c.ecx);  // 0052A15B push ecx
    c.eax = c.esp;  // 0052A15C mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0052A15E mov [esp+0x40], esp
    Push(c, c.ecx);  // 0052A162 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 0052A163 mov ecx, [esp+0x30]
    W32(c.eax, c.edi);  // 0052A167 mov [eax], edi
    c.eax = c.esp;  // 0052A169 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0052A16B mov [esp+0x44], esp
    W32(c.eax, c.ecx);  // 0052A16F mov [eax], ecx
    CallAt(c, 0x004EB0E0, 0x0052A176);  // 0052A171 call 0x004EB0E0
    c.esp = c.esp + 0xCu;  // 0052A176 add esp, 0x0C
    Push(c, 0x7F5C28u);  // 0052A179 push 0x7F5C28
    c.ecx = c.esp + 0x24u;  // 0052A17E lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0052A187);  // 0052A182 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0052A187 xorps xmm0, xmm0
    Push(c, 0x0u);  // 0052A18A push 0x00
    c.edx = c.esp + 0x4Cu;  // 0052A18C lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0052A190 push edx
    c.eax = c.esp + 0x44u;  // 0052A191 lea eax, [esp+0x44]
    Push(c, c.eax);  // 0052A195 push eax
    c.ecx = c.esp + 0x2Cu;  // 0052A196 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0052A19A push ecx
    Push(c, c.edi);  // 0052A19B push edi
    Push(c, c.ebx);  // 0052A19C push ebx
    W32(c.esp + 0x8Cu, 0x14u);  // 0052A19D mov dword ptr [esp+0x8C], 0x14
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0052A1A8 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0052A1AE movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0052A1B4 movss [esp+0x68], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0052A1BA movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0052A1C0 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0052A1C6 movss [esp+0x5C], xmm0
    CallAt(c, R32(0x9224F4u), 0x0052A1D2);  // 0052A1CC call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 0052A1D2 add esp, 0x18
    c.ecx = c.esp + 0x20u;  // 0052A1D5 lea ecx, [esp+0x20]
    W32(c.esp + 0x74u, c.ebp);  // 0052A1D9 mov [esp+0x74], ebp
    CallAt(c, 0x0011D640, 0x0052A1E2);  // 0052A1DD call 0x0011D640
    c.edx = R32(0x921DBCu);  // 0052A1E2 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x998u);  // 0052A1E8 mov eax, [edx+0x998]
    Push(c, c.edi);  // 0052A1EE push edi
    Push(c, c.eax);  // 0052A1EF push eax
    CallAt(c, R32(0x9224FCu), 0x0052A1F6);  // 0052A1F0 call [0x009224FC]
    Push(c, c.esi);  // 0052A1F6 push esi
    CallAt(c, R32(0x922540u), 0x0052A1FD);  // 0052A1F7 call [0x00922540]
    Push(c, 0xCu);  // 0052A1FD push 0x0C
    CallAt(c, R32(0x922928u), 0x0052A205);  // 0052A1FF call [0x00922928]
    c.esp = c.esp + 0x10u;  // 0052A205 add esp, 0x10
    if (c.eax != 0) {  // 0052A20A jz 0x0052A21E
        W32(c.eax, 0x7F5BA0u);  // 0052A20C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x509C10u);  // 0052A212 mov dword ptr [eax+0x04], 0x509C10
        W32(c.eax + 0x8u, c.edi);  // 0052A219 mov [eax+0x08], edi
        goto loc_0052A220;  // 0052A21C jmp 0x0052A220
    }
    c.eax = 0u;  // 0052A21E xor eax, eax
loc_0052A220:
    Push(c, 0x0u);  // 0052A220 push 0x00
    Push(c, c.eax);  // 0052A222 push eax
    Push(c, c.edi);  // 0052A223 push edi
    Push(c, 0x0u);  // 0052A224 push 0x00
    Push(c, 0x0u);  // 0052A226 push 0x00
    Push(c, 0x0u);  // 0052A228 push 0x00
    CallAt(c, R32(0x922168u), 0x0052A230);  // 0052A22A call [0x00922168]
    c.esp = c.esp + 0x18u;  // 0052A230 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x0052A239);  // 0052A233 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 0052A23B jz 0x0052A247
        Push(c, 0x0u);  // 0052A23D push 0x00
        CallAt(c, 0x0011E540, 0x0052A244);  // 0052A23F call 0x0011E540
        c.esp = c.esp + 0x4u;  // 0052A244 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 0052A247 mov eax, [esp+0x2C]
    c.ecx = c.esp + 0x2Cu;  // 0052A24B lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0052A24F push ecx
    c.edx = c.esp + 0x20u;  // 0052A250 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0052A254 push edx
    Push(c, c.ecx);  // 0052A255 push ecx
    W32(c.esp + 0x44u, c.esp);  // 0052A256 mov [esp+0x44], esp
    W32(c.esp + 0x38u, c.eax);  // 0052A25A mov [esp+0x38], eax
    c.eax = c.esp;  // 0052A25E mov eax, esp
    Push(c, 0x4F1A30u);  // 0052A260 push 0x4F1A30
    Push(c, 0x0u);  // 0052A265 push 0x00
    Push(c, 0x0u);  // 0052A267 push 0x00
    Push(c, 0x0u);  // 0052A269 push 0x00
    Push(c, 0x0u);  // 0052A26B push 0x00
    W32(c.eax, c.ebx);  // 0052A26D mov [eax], ebx
    CallAt(c, 0x0052CED0, 0x0052A274);  // 0052A26F call 0x0052CED0
    c.eax = R32(c.esp + 0x50u);  // 0052A274 mov eax, [esp+0x50]
    c.ecx = R32(c.esp + 0x54u);  // 0052A278 mov ecx, [esp+0x54]
    c.esp = c.esp + 0x20u;  // 0052A27C add esp, 0x20
    W32(c.esp + 0x30u, c.eax);  // 0052A27F mov [esp+0x30], eax
    c.edx = c.esp + 0x30u;  // 0052A283 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0052A287 push edx
    c.edx = R32(c.esp + 0x28u);  // 0052A288 mov edx, [esp+0x28]
    c.eax = c.esp + 0x38u;  // 0052A28C lea eax, [esp+0x38]
    Push(c, c.eax);  // 0052A290 push eax
    W32(c.esp + 0x3Cu, c.ecx);  // 0052A291 mov [esp+0x3C], ecx
    c.ecx = c.esp + 0x24u;  // 0052A295 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0052A299 push ecx
    Push(c, c.ecx);  // 0052A29A push ecx
    c.eax = c.esp;  // 0052A29B mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0052A29D mov [esp+0x48], esp
    Push(c, 0x5291F0u);  // 0052A2A1 push 0x5291F0
    Push(c, 0x0u);  // 0052A2A6 push 0x00
    Push(c, 0x0u);  // 0052A2A8 push 0x00
    Push(c, 0x0u);  // 0052A2AA push 0x00
    Push(c, 0x0u);  // 0052A2AC push 0x00
    W32(c.eax, c.edx);  // 0052A2AE mov [eax], edx
    CallAt(c, 0x0052CF50, 0x0052A2B5);  // 0052A2B0 call 0x0052CF50
    c.ecx = R32(c.esp + 0x90u);  // 0052A2B5 mov ecx, [esp+0x90]
    c.esp = c.esp + 0x24u;  // 0052A2BC add esp, 0x24
    c.edi = Pop(c);  // 0052A2BF pop edi
    c.esi = Pop(c);  // 0052A2C0 pop esi
    c.ebp = Pop(c);  // 0052A2C1 pop ebp
    W32(c.fs_base, c.ecx);  // 0052A2C2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0052A2C9 pop ebx
    c.esp = c.esp + 0x68u;  // 0052A2CA add esp, 0x68
    return Ret(c);  // 0052A2CD ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0050B0E0) { decomp::BroLvl_kasserine_pass_Wait_50B0E0(ctx); }
DECOMP_FUNC(0050C420) { decomp::BroLvl_kasserine_pass_Event1RoadGuy_WaitLoop_50C420(ctx); }
DECOMP_FUNC(0051F760) { decomp::BroLvl_kasserine_pass_Event9HawkinsJeep_WaitNotify_51F760(ctx); }
DECOMP_FUNC(005211B0) { decomp::BroLvl_kasserine_pass_Event9Lines_WaitLoop_5211B0(ctx); }
DECOMP_FUNC(00525910) { decomp::BroLvl_kasserine_pass_Event7ConvoyVehicles_WaitTillLoop_525910(ctx); }
DECOMP_FUNC(00526840) { decomp::BroLvl_kasserine_pass_Event3TankBattle_WaitTillLoop_526840(ctx); }
DECOMP_FUNC(005286E0) { decomp::BroLvl_kasserine_pass_HandleSkipto_Wait_5286E0(ctx); }
DECOMP_FUNC(00529820) { decomp::BroLvl_kasserine_pass_Event6SniperJeep_WaitTill_529820(ctx); }
