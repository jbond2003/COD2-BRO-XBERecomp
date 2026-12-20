// script / DRAGEETH mission section, agent 1 round 80: drageeth level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_drageeth_teeth_anim_AtBridgeBase_WaitTillLoop_79B0E0 (0079B0E0): a piece of Bro_dragons_teeth_anim__AtBridgeBase (+0x120); the texts Sergeant, get over here!, dialogue, BUC_E18L02a_DEL_SergeantG; calls ScriptString_FromText, BroLvl_drageeth_PrintScriptMessageB, ScriptString_Release, Scr_WaitTill, Scr_Wait; the script interface's 0x922188, 0x9223A0, 0x922B20, 0x922284, 0x9226F8, 0x92220C, 0x922BA0, 0x9224C0; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_drageeth_teeth_anim_AtBridgeBase_WaitTillLoop_79B0E0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0079B0E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0079B0E6 push 0xFFFFFFFF
    Push(c, 0x36A8BEu);  // 0079B0E8 push 0x36A8BE
    Push(c, c.eax);  // 0079B0ED push eax
    c.eax = R32(0x9220D8u);  // 0079B0EE mov eax, [0x009220D8]
    W32(c.fs_base, c.esp);  // 0079B0F3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x90u;  // 0079B0FA sub esp, 0x90
    ua = c.eax;
    Push(c, c.ebx);  // 0079B102 push ebx
    Push(c, c.esi);  // 0079B103 push esi
    Push(c, c.edi);  // 0079B104 push edi
    if (ua != 0) {  // 0079B105 jz 0x0079B10C
        c.eax = c.eax + 0x4u;  // 0079B107 add eax, 0x04
        goto loc_0079B10E;  // 0079B10A jmp 0x0079B10E
    }
    c.eax = 0u;  // 0079B10C xor eax, eax
loc_0079B10E:
    c.eax = R32(c.eax);  // 0079B10E mov eax, [eax]
    Push(c, 0x9A7209DCu);  // 0079B110 push 0x9A7209DC
    Push(c, c.eax);  // 0079B115 push eax
    CallAt(c, R32(0x922188u), 0x0079B11C);  // 0079B116 call [0x00922188]
    c.eax = R32(0x9220D8u);  // 0079B11C mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 0079B121 add esp, 0x08
    W32(c.eax + 0x908u, 0x0u);  // 0079B124 mov dword ptr [eax+0x908], 0x00
    c.edi = 0xC569A492u;  // 0079B12E mov edi, 0xC569A492
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0079B133 or ebx, 0xFFFFFFFF
    goto loc_0079B140;  // 0079B136 jmp 0x0079B140
loc_0079B140:
    c.ecx = R32(0x9220D8u);  // 0079B140 mov ecx, [0x009220D8]
    c.eax = R32(c.ecx + 0x914u);  // 0079B146 mov eax, [ecx+0x914]
    Push(c, 0x0u);  // 0079B14C push 0x00
    Push(c, 0x1u);  // 0079B14E push 0x01
    Push(c, 0x1u);  // 0079B150 push 0x01
    Push(c, c.eax);  // 0079B152 push eax
    CallAt(c, R32(0x9223A0u), 0x0079B159);  // 0079B153 call [0x009223A0]
    c.edx = R32(0x9220ECu);  // 0079B159 mov edx, [0x009220EC]
    Push(c, c.edx);  // 0079B15F push edx
    c.eax = c.esp + 0x80u;  // 0079B160 lea eax, [esp+0x80]
    Push(c, c.eax);  // 0079B167 push eax
    CallAt(c, R32(0x922B20u), 0x0079B16E);  // 0079B168 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0079B16E mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0079B170 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0079B173 mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.ecx);  // 0079B176 mov [esp+0x48], ecx
    c.ecx = R32(0x9220D8u);  // 0079B17A mov ecx, [0x009220D8]
    W32(c.esp + 0x4Cu, c.edx);  // 0079B180 mov [esp+0x4C], edx
    c.edx = R32(c.ecx + 0x914u);  // 0079B184 mov edx, [ecx+0x914]
    W32(c.esp + 0x50u, c.eax);  // 0079B18A mov [esp+0x50], eax
    Push(c, c.edx);  // 0079B18E push edx
    c.eax = c.esp + 0xA0u;  // 0079B18F lea eax, [esp+0xA0]
    Push(c, c.eax);  // 0079B196 push eax
    CallAt(c, R32(0x922B20u), 0x0079B19D);  // 0079B197 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0079B19D mov ecx, [eax]
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 0079B19F movss xmm0, dword ptr [esp+0x58]
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 0079B1A5 movss xmm1, dword ptr [esp+0x54]
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 0079B1AB movss xmm2, dword ptr [esp+0x50]
    W32(c.esp + 0x40u, c.ecx);  // 0079B1B1 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 0079B1B5 mov edx, [eax+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x40u);  // 0079B1B8 subss xmm2, [esp+0x40]
    W32(c.esp + 0x44u, c.edx);  // 0079B1BE mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 0079B1C2 mov eax, [eax+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x44u);  // 0079B1C5 subss xmm1, [esp+0x44]
    c.ecx = c.esp + 0x5Cu;  // 0079B1CB lea ecx, [esp+0x5C]
    W32(c.esp + 0x48u, c.eax);  // 0079B1CF mov [esp+0x48], eax
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x48u);  // 0079B1D3 subss xmm0, [esp+0x48]
    Push(c, c.ecx);  // 0079B1D9 push ecx
    c.edx = c.esp + 0x38u;  // 0079B1DA lea edx, [esp+0x38]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0079B1DE movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0079B1E4 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 0079B1EC push edx
    W32(c.esp + 0x64u, c.xmm[2].u[0]);  // 0079B1ED movss [esp+0x64], xmm2
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 0079B1F3 movss [esp+0x68], xmm1
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0079B1F9 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0079B1FF movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0079B205 movss [esp+0x44], xmm0
    CallAt(c, R32(0x922284u), 0x0079B211);  // 0079B20B call [0x00922284]
    c.ecx = R32(c.esp + 0x40u);  // 0079B211 mov ecx, [esp+0x40]
    c.eax = R32(c.esp + 0x3Cu);  // 0079B215 mov eax, [esp+0x3C]
    c.edx = R32(c.esp + 0x44u);  // 0079B219 mov edx, [esp+0x44]
    W32(c.esp + 0x80u, c.ecx);  // 0079B21D mov [esp+0x80], ecx
    Push(c, 0x0u);  // 0079B224 push 0x00
    W32(c.esp + 0x80u, c.eax);  // 0079B226 mov [esp+0x80], eax
    c.eax = R32(0x9220D8u);  // 0079B22D mov eax, [0x009220D8]
    W32(c.esp + 0x88u, c.edx);  // 0079B232 mov [esp+0x88], edx
    c.eax = R32(c.eax + 0x914u);  // 0079B239 mov eax, [eax+0x914]
    c.ecx = c.esp + 0x80u;  // 0079B23F lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 0079B246 push ecx
    c.edx = c.esp + 0x50u;  // 0079B247 lea edx, [esp+0x50]
    Push(c, c.edx);  // 0079B24B push edx
    Push(c, c.eax);  // 0079B24C push eax
    CallAt(c, R32(0x9226F8u), 0x0079B253);  // 0079B24D call [0x009226F8]
    LoadSS(c, 0, R32(0x83EBA8u));  // 0079B253 movss xmm0, dword ptr [0x0083EBA8]
    c.esp = c.esp + 0x34u;  // 0079B25B add esp, 0x34
    W32(c.esp + 0x30u, c.esp);  // 0079B25E mov [esp+0x30], esp
    c.eax = c.esp;  // 0079B262 mov eax, esp
    Push(c, c.ecx);  // 0079B264 push ecx
    c.ecx = c.esp;  // 0079B265 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0079B267 mov [esp+0x34], esp
    Push(c, 0x822D1Cu);  // 0079B26B push 0x822D1C
    W32(c.eax, c.xmm[0].u[0]);  // 0079B270 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0079B279);  // 0079B274 call 0x0011EB50
    Push(c, c.ecx);  // 0079B279 push ecx
    c.ecx = c.esp;  // 0079B27A mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0079B27C mov [esp+0x18], esp
    Push(c, 0x81093Cu);  // 0079B280 push 0x81093C
    W32(c.esp + 0xB4u, 0x0u);  // 0079B285 mov dword ptr [esp+0xB4], 0x00
    CallAt(c, 0x0011EB50, 0x0079B295);  // 0079B290 call 0x0011EB50
    Push(c, c.ecx);  // 0079B295 push ecx
    c.ecx = R32(0x9220D8u);  // 0079B296 mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x914u);  // 0079B29C mov edx, [ecx+0x914]
    c.eax = c.esp;  // 0079B2A2 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0079B2A4 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0079B2A8 mov [eax], edx
    W32(c.esp + 0xB4u, c.ebx);  // 0079B2AA mov [esp+0xB4], ebx
    CallAt(c, 0x00797F50, 0x0079B2B6);  // 0079B2B1 call 0x00797F50
    c.esp = c.esp + 0x10u;  // 0079B2B6 add esp, 0x10
    Push(c, 0x822D00u);  // 0079B2B9 push 0x822D00
    c.ecx = c.esp + 0x14u;  // 0079B2BE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0079B2C7);  // 0079B2C2 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 0079B2C7 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x914u);  // 0079B2CC mov eax, [eax+0x914]
    Push(c, 0x0u);  // 0079B2D2 push 0x00
    Push(c, 0xC569A492u);  // 0079B2D4 push 0xC569A492
    c.ecx = c.esp + 0x18u;  // 0079B2D9 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0079B2DD push ecx
    Push(c, c.eax);  // 0079B2DE push eax
    W32(c.esp + 0xB4u, 0x1u);  // 0079B2DF mov dword ptr [esp+0xB4], 0x01
    CallAt(c, R32(0x92220Cu), 0x0079B2F0);  // 0079B2EA call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0079B2F0 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0079B2F3 lea ecx, [esp+0x10]
    W32(c.esp + 0xA4u, c.ebx);  // 0079B2F7 mov [esp+0xA4], ebx
    CallAt(c, 0x0011D640, 0x0079B303);  // 0079B2FE call 0x0011D640
    c.edx = R32(0x9220D8u);  // 0079B303 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x914u);  // 0079B309 mov eax, [edx+0x914]
    c.esi = R32(0x8CC9B8u);  // 0079B30F mov esi, [0x008CC9B8]
    Push(c, c.eax);  // 0079B315 push eax
    c.ecx = c.esp + 0x7Cu;  // 0079B316 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 0079B31A push ecx
    CallAt(c, R32(0x922BA0u), 0x0079B321);  // 0079B31B call [0x00922BA0]
    c.edx = R32(c.eax);  // 0079B321 mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 0079B323 mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 0079B327 mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 0079B32A mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 0079B32E mov edx, [eax+0x08]
    c.eax = R32(0x9220D8u);  // 0079B331 mov eax, [0x009220D8]
    W32(c.esp + 0x58u, c.edx);  // 0079B336 mov [esp+0x58], edx
    c.ecx = R32(c.eax + 0x914u);  // 0079B33A mov ecx, [eax+0x914]
    Push(c, c.ecx);  // 0079B340 push ecx
    c.edx = c.esp + 0x9Cu;  // 0079B341 lea edx, [esp+0x9C]
    Push(c, c.edx);  // 0079B348 push edx
    CallAt(c, R32(0x922B20u), 0x0079B34F);  // 0079B349 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0079B34F mov ecx, [eax]
    W32(c.esp + 0x70u, c.ecx);  // 0079B351 mov [esp+0x70], ecx
    c.edx = R32(c.eax + 0x4u);  // 0079B355 mov edx, [eax+0x04]
    c.ecx = R32(0x9220D8u);  // 0079B358 mov ecx, [0x009220D8]
    W32(c.esp + 0x74u, c.edx);  // 0079B35E mov [esp+0x74], edx
    c.eax = R32(c.eax + 0x8u);  // 0079B362 mov eax, [eax+0x08]
    Push(c, c.esi);  // 0079B365 push esi
    W32(c.esp + 0x7Cu, c.eax);  // 0079B366 mov [esp+0x7C], eax
    c.eax = R32(c.ecx + 0x914u);  // 0079B36A mov eax, [ecx+0x914]
    c.edx = c.esp + 0x5Cu;  // 0079B370 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0079B374 push edx
    c.ecx = c.esp + 0x78u;  // 0079B375 lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 0079B379 push ecx
    Push(c, 0xD8F46512u);  // 0079B37A push 0xD8F46512
    Push(c, c.eax);  // 0079B37F push eax
    CallAt(c, R32(0x9224C0u), 0x0079B386);  // 0079B380 call [0x009224C0]
    c.edx = R32(0x9220D8u);  // 0079B386 mov edx, [0x009220D8]
    c.esp = c.esp + 0x24u;  // 0079B38C add esp, 0x24
    Push(c, c.edi);  // 0079B38F push edi
    Push(c, c.ecx);  // 0079B390 push ecx
    c.ecx = R32(c.edx + 0x914u);  // 0079B391 mov ecx, [edx+0x914]
    c.eax = c.esp;  // 0079B397 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0079B399 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0079B39D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0079B3A4);  // 0079B39F call 0x0011E570
    c.edx = R32(0x9220D8u);  // 0079B3A4 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x914u);  // 0079B3AA mov eax, [edx+0x914]
    Push(c, 0x0u);  // 0079B3B0 push 0x00
    Push(c, 0x0u);  // 0079B3B2 push 0x00
    Push(c, 0x0u);  // 0079B3B4 push 0x00
    Push(c, c.eax);  // 0079B3B6 push eax
    CallAt(c, R32(0x9223A0u), 0x0079B3BD);  // 0079B3B7 call [0x009223A0]
    Push(c, 0x41700000u);  // 0079B3BD push 0x41700000
    CallAt(c, 0x0011E4F0, 0x0079B3C7);  // 0079B3C2 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0079B3C7 add esp, 0x1C
    goto loc_0079B140;  // 0079B3CA jmp 0x0079B140
}

// BroLvl_drageeth_BroScr_SetWheelSmokeFxCall_DRAGEETH_2_RunOnLoop_7A2A90 (007A2A90): a piece of BroScr_SetWheelSmokeFxCall_TUNISIA_2 (+0x2190); the texts end; calls ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptKeyTable_Find, KeyTable_Set, ScriptKeyTable_GetString, ScriptString_FromRep, BroLvl_oran_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0, ScriptString_Equals, ScriptString_Release; the script interface's 0x922188, 0x922620, 0x92261C, 0x9224C0, 0x922D7C, 0x9221A4; a loop; an SEH frame (the same code as BroLvl_tunisia_BroScr_SetWheelSmokeFxCall_TUNISIA_2_RunOnLoop_4DBBD0, 0x004DBBD0, of TUNISIA)
void BroLvl_drageeth_BroScr_SetWheelSmokeFxCall_DRAGEETH_2_RunOnLoop_7A2A90(X86Context& c) {
    c.eax = R32(c.fs_base);  // 007A2A90 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 007A2A96 push 0xFFFFFFFF
    Push(c, 0x36AC76u);  // 007A2A98 push 0x36AC76
    Push(c, c.eax);  // 007A2A9D push eax
    c.eax = R32(c.esp + 0x14u);  // 007A2A9E mov eax, [esp+0x14]
    W32(c.fs_base, c.esp);  // 007A2AA2 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 007A2AA9 sub esp, 0x38
    Push(c, c.ebx);  // 007A2AAC push ebx
    Push(c, c.esi);  // 007A2AAD push esi
    Push(c, c.edi);  // 007A2AAE push edi
    Push(c, 0xA79D83C5u);  // 007A2AAF push 0xA79D83C5
    Push(c, c.eax);  // 007A2AB4 push eax
    CallAt(c, R32(0x922188u), 0x007A2ABB);  // 007A2AB5 call [0x00922188]
    c.esi = R32(c.esp + 0x5Cu);  // 007A2ABB mov esi, [esp+0x5C]
    Push(c, 0x6730AE8u);  // 007A2ABF push 0x6730AE8
    Push(c, c.esi);  // 007A2AC4 push esi
    CallAt(c, R32(0x922188u), 0x007A2ACB);  // 007A2AC5 call [0x00922188]
    Push(c, c.esi);  // 007A2ACB push esi
    CallAt(c, 0x0011DB20, 0x007A2AD1);  // 007A2ACC call 0x0011DB20
    c.esp = c.esp + 0x14u;  // 007A2AD1 add esp, 0x14
    if (c.eax == 0) {  // 007A2AD6 jnz 0x007A2ADD
        c.eax = 0x922E94u;  // 007A2AD8 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 007A2ADD push 0xCBA2ABE2
    c.ecx = c.eax;  // 007A2AE2 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x007A2AE9);  // 007A2AE4 call 0x004E9B30
    c.ecx = c.esp + 0x5Cu;  // 007A2AE9 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 007A2AED push ecx
    c.edi = c.eax;  // 007A2AEE mov edi, eax
    c.edx = c.esp + 0x58u;  // 007A2AF0 lea edx, [esp+0x58]
    Push(c, c.edx);  // 007A2AF4 push edx
    c.ecx = c.edi;  // 007A2AF5 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x007A2AFC);  // 007A2AF7 call 0x0045E6D0
    c.eax = R32(c.edi + 0x8u);  // 007A2AFC mov eax, [edi+0x08]
    c.ebx = R32(c.esp + 0x54u);  // 007A2AFF mov ebx, [esp+0x54]
    if (c.ebx == c.eax) {  // 007A2B05 jnz 0x007A2B2A
        c.eax = R32(c.esp + 0x5Cu);  // 007A2B07 mov eax, [esp+0x5C]
        c.ecx = c.esp + 0x10u;  // 007A2B0B lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 007A2B0F push ecx
        c.edx = c.esp + 0x1Cu;  // 007A2B10 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 007A2B14 push edx
        c.ecx = c.edi;  // 007A2B15 mov ecx, edi
        W32(c.esp + 0x18u, c.eax);  // 007A2B17 mov [esp+0x18], eax
        W32(c.esp + 0x1Cu, 0x0u);  // 007A2B1B mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x007A2B28);  // 007A2B23 call 0x004608A0
        c.ebx = R32(c.eax);  // 007A2B28 mov ebx, [eax]
    }
    Push(c, c.esi);  // 007A2B2A push esi
    CallAt(c, 0x0011DB20, 0x007A2B30);  // 007A2B2B call 0x0011DB20
    c.edi = c.eax;  // 007A2B30 mov edi, eax
    c.esp = c.esp + 0x4u;  // 007A2B32 add esp, 0x04
    if (c.edi == 0) {  // 007A2B37 jnz 0x007A2B3E
        c.edi = 0x922E94u;  // 007A2B39 mov edi, 0x922E94
    }
    Push(c, 0x9AF3E4C4u);  // 007A2B3E push 0x9AF3E4C4
    c.ecx = c.edi;  // 007A2B43 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x007A2B4A);  // 007A2B45 call 0x0011DB70
    if (c.eax == 0) {  // 007A2B4C jnz 0x007A2B5B
        Push(c, c.eax);  // 007A2B4E push eax
        Push(c, 0x9AF3E4C4u);  // 007A2B4F push 0x9AF3E4C4
        c.ecx = c.edi;  // 007A2B54 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x007A2B5B);  // 007A2B56 call 0x0011EA10
    }
    c.ecx = R32(c.ebx + 0xCu);  // 007A2B5B mov ecx, [ebx+0x0C]
    Push(c, c.esi);  // 007A2B5E push esi
    W32(c.eax, c.ecx);  // 007A2B5F mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x007A2B66);  // 007A2B61 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007A2B66 add esp, 0x04
    if (c.eax == 0) {  // 007A2B6B jnz 0x007A2B72
        c.eax = 0x922E94u;  // 007A2B6D mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 007A2B72 push 0x1B231515
    c.ecx = c.eax;  // 007A2B77 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x007A2B7E);  // 007A2B79 call 0x00458DA0
    LoadSS(c, 0, R32(0x922EB8u));  // 007A2B7E movss xmm0, dword ptr [0x00922EB8]
    c.ebx = R32(c.esp + 0x58u);  // 007A2B86 mov ebx, [esp+0x58]
    Push(c, c.eax);  // 007A2B8A push eax
    c.edx = c.esp + 0x1Cu;  // 007A2B8B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 007A2B8F push edx
    Push(c, c.ebx);  // 007A2B90 push ebx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 007A2B91 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 007A2B97 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 007A2B9D movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x007A2BA9);  // 007A2BA3 call [0x00922620]
    c.eax = R32(c.esp + 0x24u);  // 007A2BA9 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x28u);  // 007A2BAD mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 007A2BB1 mov edx, [esp+0x2C]
    Push(c, c.esi);  // 007A2BB5 push esi
    W32(c.esp + 0x3Cu, c.eax);  // 007A2BB6 mov [esp+0x3C], eax
    W32(c.esp + 0x40u, c.ecx);  // 007A2BBA mov [esp+0x40], ecx
    W32(c.esp + 0x44u, c.edx);  // 007A2BBE mov [esp+0x44], edx
    CallAt(c, 0x0011DB20, 0x007A2BC7);  // 007A2BC2 call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 007A2BC7 add esp, 0x10
    if (c.eax == 0) {  // 007A2BCC jnz 0x007A2BD3
        c.eax = 0x922E94u;  // 007A2BCE mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 007A2BD3 push 0x1B231515
    c.ecx = c.eax;  // 007A2BD8 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x007A2BDF);  // 007A2BDA call 0x00458DA0
    LoadSS(c, 0, R32(0x922EB8u));  // 007A2BDF movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 007A2BE7 push eax
    c.eax = c.esp + 0x1Cu;  // 007A2BE8 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 007A2BEC push eax
    Push(c, c.ebx);  // 007A2BED push ebx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 007A2BEE movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 007A2BF4 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 007A2BFA movss [esp+0x2C], xmm0
    CallAt(c, R32(0x92261Cu), 0x007A2C06);  // 007A2C00 call [0x0092261C]
    c.ecx = R32(c.esp + 0x24u);  // 007A2C06 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 007A2C0A mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 007A2C0E mov eax, [esp+0x2C]
    Push(c, c.esi);  // 007A2C12 push esi
    W32(c.esp + 0x48u, c.ecx);  // 007A2C13 mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 007A2C17 mov [esp+0x4C], edx
    W32(c.esp + 0x50u, c.eax);  // 007A2C1B mov [esp+0x50], eax
    CallAt(c, 0x0011DB20, 0x007A2C24);  // 007A2C1F call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 007A2C24 add esp, 0x10
    if (c.eax == 0) {  // 007A2C29 jnz 0x007A2C30
        c.eax = 0x922E94u;  // 007A2C2B mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 007A2C30 push 0xCBA2ABE2
    c.ecx = c.eax;  // 007A2C35 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x007A2C3C);  // 007A2C37 call 0x004E9B30
    c.ecx = c.esp + 0x5Cu;  // 007A2C3C lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 007A2C40 push ecx
    c.edi = c.eax;  // 007A2C41 mov edi, eax
    c.edx = c.esp + 0x5Cu;  // 007A2C43 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 007A2C47 push edx
    c.ecx = c.edi;  // 007A2C48 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x007A2C4F);  // 007A2C4A call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 007A2C4F mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x58u);  // 007A2C52 mov eax, [esp+0x58]
    if (c.eax == c.ecx) {  // 007A2C58 jnz 0x007A2C7D
        c.eax = R32(c.esp + 0x5Cu);  // 007A2C5A mov eax, [esp+0x5C]
        c.ecx = c.esp + 0x10u;  // 007A2C5E lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 007A2C62 push ecx
        c.edx = c.esp + 0x28u;  // 007A2C63 lea edx, [esp+0x28]
        Push(c, c.edx);  // 007A2C67 push edx
        c.ecx = c.edi;  // 007A2C68 mov ecx, edi
        W32(c.esp + 0x18u, c.eax);  // 007A2C6A mov [esp+0x18], eax
        W32(c.esp + 0x1Cu, 0x0u);  // 007A2C6E mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x007A2C7B);  // 007A2C76 call 0x004608A0
        c.eax = R32(c.eax);  // 007A2C7B mov eax, [eax]
    }
    c.eax = R32(c.eax + 0xCu);  // 007A2C7D mov eax, [eax+0x0C]
    Push(c, c.eax);  // 007A2C80 push eax
    c.eax = c.esp + 0x30u;  // 007A2C81 lea eax, [esp+0x30]
    Push(c, c.eax);  // 007A2C85 push eax
    c.ecx = c.esp + 0x40u;  // 007A2C86 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 007A2C8A push ecx
    Push(c, 0x54E3B2B6u);  // 007A2C8B push 0x54E3B2B6
    Push(c, c.esi);  // 007A2C90 push esi
    CallAt(c, R32(0x9224C0u), 0x007A2C97);  // 007A2C91 call [0x009224C0]
    Push(c, 0x1u);  // 007A2C97 push 0x01
    Push(c, c.esi);  // 007A2C99 push esi
    CallAt(c, R32(0x922D7Cu), 0x007A2CA0);  // 007A2C9A call [0x00922D7C]
    c.esp = c.esp + 0x1Cu;  // 007A2CA0 add esp, 0x1C
    Push(c, 0x0u);  // 007A2CA3 push 0x00
    c.ecx = c.esp + 0x10u;  // 007A2CA5 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D5D0, 0x007A2CAE);  // 007A2CA9 call 0x0011D5D0
    W32(c.esp + 0x4Cu, 0x0u);  // 007A2CAE mov dword ptr [esp+0x4C], 0x00
    c.edi = 0x54E3B2B6u;  // 007A2CB6 mov edi, 0x54E3B2B6
    goto loc_007A2CC0;  // 007A2CBB jmp 0x007A2CC0
loc_007A2CC0:
    c.edx = c.esp + 0xCu;  // 007A2CC0 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 007A2CC4 push edx
    Push(c, c.edi);  // 007A2CC5 push edi
    Push(c, c.ecx);  // 007A2CC6 push ecx
    c.eax = c.esp;  // 007A2CC7 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 007A2CC9 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 007A2CCD mov [eax], esi
    CallAt(c, 0x004B14F0, 0x007A2CD4);  // 007A2CCF call 0x004B14F0
    c.eax = c.esp + 0x18u;  // 007A2CD4 lea eax, [esp+0x18]
    Push(c, 0x832B28u);  // 007A2CD8 push 0x832B28
    Push(c, c.eax);  // 007A2CDD push eax
    CallAt(c, 0x0011D7C0, 0x007A2CE3);  // 007A2CDE call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 007A2CE3 add esp, 0x14
    if ((c.eax & 0xFF) == 0) goto loc_007A2CC0;  // 007A2CE8 jz 0x007A2CC0
    Push(c, 0x6EE43305u);  // 007A2CEA push 0x6EE43305
    Push(c, c.ebx);  // 007A2CEF push ebx
    CallAt(c, R32(0x9221A4u), 0x007A2CF6);  // 007A2CF0 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 007A2CF6 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 007A2CF9 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 007A2CFD mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007A2D0A);  // 007A2D05 call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 007A2D0A mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 007A2D0E pop edi
    c.esi = Pop(c);  // 007A2D0F pop esi
    W32(c.fs_base, c.ecx);  // 007A2D10 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007A2D17 pop ebx
    c.esp = c.esp + 0x44u;  // 007A2D18 add esp, 0x44
    return Ret(c);  // 007A2D1B ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0079B0E0) { decomp::BroLvl_drageeth_teeth_anim_AtBridgeBase_WaitTillLoop_79B0E0(ctx); }
DECOMP_FUNC(007A2A90) { decomp::BroLvl_drageeth_BroScr_SetWheelSmokeFxCall_DRAGEETH_2_RunOnLoop_7A2A90(ctx); }
