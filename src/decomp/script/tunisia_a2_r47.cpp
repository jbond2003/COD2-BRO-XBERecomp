// script / TUNISIA mission section, agent 2 round 47: tunisia level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_tunisia_PlayerStuart (004CDF50): calls the script interface's GScr_GetVehicleNode ("targetname", "dkramer_113"), the script interface's ScrVehNode_GetOrigin, the script interface's Player_Teleport, the script interface's GScr_FindZone ("tunisia_zone11"), the script interface's GScr_FindZone ("tunisia_zone12"), Scr_WaitOnObject (2 times), BroLvl_tunisia_CrossroadsInfantry, the script interface's GScr_GetEntArray ("player_tank"), the script interface's GScr_Delete, the script interface's ScrVehNode_GetOrigin ("stuart_tunisia", "player_tank", "v_stuart_mp"), the script interface's GScr_SpawnVehicle, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Ent_UseBy, the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject, Scr_WaitTill, Scr_Wait, BroLvl_tunisia_Event8Planes; sets to 1 the byte +0x54 of an object it holds (the level object for a notify); threads of BroScr_TunisiaPanzerIVInit; in an SEH frame, its script strings released
void BroLvl_tunisia_PlayerStuart(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004CDF50 push 0xFFFFFFFF
    Push(c, 0x344E74u);  // 004CDF52 push 0x344E74
    c.eax = R32(c.fs_base);  // 004CDF57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004CDF5D push eax
    W32(c.fs_base, c.esp);  // 004CDF5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 004CDF65 sub esp, 0x30
    Push(c, c.ebp);  // 004CDF68 push ebp
    Push(c, c.esi);  // 004CDF69 push esi
    Push(c, c.edi);  // 004CDF6A push edi
    Push(c, 0x82DDA8u);  // 004CDF6B push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004CDF70 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004CDF79);  // 004CDF74 call 0x0011EB50
    Push(c, 0x7FEC3Cu);  // 004CDF79 push 0x7FEC3C
    c.ecx = c.esp + 0x10u;  // 004CDF7E lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, 0x0u);  // 004CDF82 mov dword ptr [esp+0x48], 0x00
    CallAt(c, 0x0011EB50, 0x004CDF8F);  // 004CDF8A call 0x0011EB50
    Push(c, 0x0u);  // 004CDF8F push 0x00
    Push(c, 0x0u);  // 004CDF91 push 0x00
    c.eax = c.esp + 0x18u;  // 004CDF93 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004CDF97 push eax
    c.ecx = c.esp + 0x18u;  // 004CDF98 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004CDF9C push ecx
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 004CDF9D mov byte ptr [esp+0x54], 0x01
    CallAt(c, R32(0x9221D0u), 0x004CDFA8);  // 004CDFA2 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004CDFA8 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 004CDFAB lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 004CDFAF mov edi, eax
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 004CDFB1 mov byte ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D640, 0x004CDFBB);  // 004CDFB6 call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 004CDFBB or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 004CDFBE lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebp);  // 004CDFC2 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x004CDFCB);  // 004CDFC6 call 0x0011D640
    c.edx = c.esp + 0x24u;  // 004CDFCB lea edx, [esp+0x24]
    Push(c, c.edi);  // 004CDFCF push edi
    Push(c, c.edx);  // 004CDFD0 push edx
    CallAt(c, R32(0x922AF0u), 0x004CDFD7);  // 004CDFD1 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 004CDFD7 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 004CDFD9 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 004CDFDD mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 004CDFE0 mov [esp+0x24], edx
    c.edx = R32(0x921D88u);  // 004CDFE4 mov edx, [0x00921D88]
    c.eax = R32(c.eax + 0x8u);  // 004CDFEA mov eax, [eax+0x08]
    c.ecx = c.esp + 0x20u;  // 004CDFED lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004CDFF1 push ecx
    Push(c, c.edx);  // 004CDFF2 push edx
    W32(c.esp + 0x30u, c.eax);  // 004CDFF3 mov [esp+0x30], eax
    CallAt(c, R32(0x9227F4u), 0x004CDFFD);  // 004CDFF7 call [0x009227F4]
    c.esp = c.esp + 0x10u;  // 004CDFFD add esp, 0x10
    Push(c, 0x7FEC2Cu);  // 004CE000 push 0x7FEC2C
    c.ecx = c.esp + 0x14u;  // 004CE005 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004CE00E);  // 004CE009 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 004CE00E lea eax, [esp+0x10]
    Push(c, c.eax);  // 004CE012 push eax
    W32(c.esp + 0x48u, 0x2u);  // 004CE013 mov dword ptr [esp+0x48], 0x02
    CallAt(c, R32(0x922494u), 0x004CE021);  // 004CE01B call [0x00922494]
    c.ecx = R32(0x921D6Cu);  // 004CE021 mov ecx, [0x00921D6C]
    W32(c.ecx + 0x8D4u, c.eax);  // 004CE027 mov [ecx+0x8D4], eax
    c.esp = c.esp + 0x4u;  // 004CE02D add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 004CE030 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebp);  // 004CE034 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x004CE03D);  // 004CE038 call 0x0011D640
    Push(c, 0x7FEC1Cu);  // 004CE03D push 0x7FEC1C
    c.ecx = c.esp + 0x14u;  // 004CE042 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004CE04B);  // 004CE046 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 004CE04B lea edx, [esp+0x10]
    Push(c, c.edx);  // 004CE04F push edx
    W32(c.esp + 0x48u, 0x3u);  // 004CE050 mov dword ptr [esp+0x48], 0x03
    CallAt(c, R32(0x922494u), 0x004CE05E);  // 004CE058 call [0x00922494]
    c.ecx = R32(0x921D6Cu);  // 004CE05E mov ecx, [0x00921D6C]
    W32(c.ecx + 0x8A4u, c.eax);  // 004CE064 mov [ecx+0x8A4], eax
    c.esp = c.esp + 0x4u;  // 004CE06A add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 004CE06D lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebp);  // 004CE071 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x004CE07A);  // 004CE075 call 0x0011D640
    c.edx = R32(0x921D6Cu);  // 004CE07A mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x8D4u);  // 004CE080 mov eax, [edx+0x8D4]
    Push(c, c.eax);  // 004CE086 push eax
    CallAt(c, 0x0011E780, 0x004CE08C);  // 004CE087 call 0x0011E780
    c.ecx = R32(0x921D6Cu);  // 004CE08C mov ecx, [0x00921D6C]
    c.edx = R32(c.ecx + 0x8A4u);  // 004CE092 mov edx, [ecx+0x8A4]
    Push(c, c.edx);  // 004CE098 push edx
    CallAt(c, 0x0011E780, 0x004CE09E);  // 004CE099 call 0x0011E780
    c.ecx = R32(0x921D6Cu);  // 004CE09E mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004CE0A4 add esp, 0x08
    if (c.ecx != 0) {  // 004CE0A9 jz 0x004CE0B0
        c.ecx = c.ecx + 0x4u;  // 004CE0AB add ecx, 0x04
        goto loc_004CE0B2;  // 004CE0AE jmp 0x004CE0B2
    }
    c.ecx = 0u;  // 004CE0B0 xor ecx, ecx
loc_004CE0B2:
    Push(c, c.ecx);  // 004CE0B2 push ecx
    c.ecx = R32(c.ecx);  // 004CE0B3 mov ecx, [ecx]
    c.eax = c.esp;  // 004CE0B5 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004CE0B7 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 004CE0BB mov [eax], ecx
    CallAt(c, 0x004C0310, 0x004CE0C2);  // 004CE0BD call 0x004C0310
    c.esp = c.esp + 0x4u;  // 004CE0C2 add esp, 0x04
    Push(c, 0x82DD9Cu);  // 004CE0C5 push 0x82DD9C
    c.ecx = c.esp + 0x14u;  // 004CE0CA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004CE0D3);  // 004CE0CE call 0x0011EB50
    Push(c, 0x0u);  // 004CE0D3 push 0x00
    Push(c, 0x0u);  // 004CE0D5 push 0x00
    Push(c, 0x0u);  // 004CE0D7 push 0x00
    c.edx = c.esp + 0x1Cu;  // 004CE0D9 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004CE0DD push 0xD786B4C
    Push(c, c.edx);  // 004CE0E2 push edx
    W32(c.esp + 0x58u, 0x4u);  // 004CE0E3 mov dword ptr [esp+0x58], 0x04
    CallAt(c, R32(0x9221C4u), 0x004CE0F1);  // 004CE0EB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004CE0F1 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004CE0F4 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 004CE0F8 mov esi, eax
    W32(c.esp + 0x44u, c.ebp);  // 004CE0FA mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x004CE103);  // 004CE0FE call 0x0011D640
    Push(c, c.esi);  // 004CE103 push esi
    CallAt(c, R32(0x922540u), 0x004CE10A);  // 004CE104 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 004CE10A add esp, 0x04
    Push(c, 0x7FEC0Cu);  // 004CE10D push 0x7FEC0C
    c.ecx = c.esp + 0x18u;  // 004CE112 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004CE11B);  // 004CE116 call 0x0011EB50
    Push(c, 0x82DD9Cu);  // 004CE11B push 0x82DD9C
    c.ecx = c.esp + 0x10u;  // 004CE120 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, 0x5u);  // 004CE124 mov dword ptr [esp+0x48], 0x05
    CallAt(c, 0x0011EB50, 0x004CE131);  // 004CE12C call 0x0011EB50
    Push(c, 0x7FEC00u);  // 004CE131 push 0x7FEC00
    c.ecx = c.esp + 0x14u;  // 004CE136 lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x6u));  // 004CE13A mov byte ptr [esp+0x48], 0x06
    CallAt(c, 0x0011EB50, 0x004CE144);  // 004CE13F call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 004CE144 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EFCCu));  // 004CE147 movss xmm1, dword ptr [0x0083EFCC]
    c.eax = c.esp + 0x30u;  // 004CE14F lea eax, [esp+0x30]
    Push(c, c.edi);  // 004CE153 push edi
    Push(c, c.eax);  // 004CE154 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x7u));  // 004CE155 mov byte ptr [esp+0x4C], 0x07
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004CE15A movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 004CE160 movss [esp+0x24], xmm1
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004CE166 movss [esp+0x28], xmm0
    CallAt(c, R32(0x922AF0u), 0x004CE172);  // 004CE16C call [0x00922AF0]
    c.ecx = R32(c.eax);  // 004CE172 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 004CE174 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004CE178 mov edx, [eax+0x04]
    Push(c, 0x0u);  // 004CE17B push 0x00
    W32(c.esp + 0x34u, c.edx);  // 004CE17D mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 004CE181 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x24u;  // 004CE184 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004CE188 push ecx
    c.edx = c.esp + 0x34u;  // 004CE189 lea edx, [esp+0x34]
    Push(c, c.edx);  // 004CE18D push edx
    W32(c.esp + 0x40u, c.eax);  // 004CE18E mov [esp+0x40], eax
    c.eax = c.esp + 0x28u;  // 004CE192 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004CE196 push eax
    c.ecx = c.esp + 0x24u;  // 004CE197 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004CE19B push ecx
    c.edx = c.esp + 0x2Cu;  // 004CE19C lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004CE1A0 push edx
    CallAt(c, R32(0x9222FCu), 0x004CE1A7);  // 004CE1A1 call [0x009222FC]
    c.esp = c.esp + 0x20u;  // 004CE1A7 add esp, 0x20
    c.ecx = c.esp + 0x10u;  // 004CE1AA lea ecx, [esp+0x10]
    c.esi = c.eax;  // 004CE1AE mov esi, eax
    W8(c.esp + 0x44u, uint8_t(0x6u));  // 004CE1B0 mov byte ptr [esp+0x44], 0x06
    CallAt(c, 0x0011D640, 0x004CE1BA);  // 004CE1B5 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004CE1BA lea ecx, [esp+0x0C]
    W8(c.esp + 0x44u, uint8_t(0x5u));  // 004CE1BE mov byte ptr [esp+0x44], 0x05
    CallAt(c, 0x0011D640, 0x004CE1C8);  // 004CE1C3 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004CE1C8 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.ebp);  // 004CE1CC mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x004CE1D5);  // 004CE1D0 call 0x0011D640
    Push(c, 0xCu);  // 004CE1D5 push 0x0C
    CallAt(c, R32(0x922928u), 0x004CE1DD);  // 004CE1D7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004CE1DD add esp, 0x04
    if (c.eax != 0) {  // 004CE1E2 jz 0x004CE1F6
        W32(c.eax, 0x7F5BA0u);  // 004CE1E4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1579D0u);  // 004CE1EA mov dword ptr [eax+0x04], 0x1579D0
        W32(c.eax + 0x8u, c.esi);  // 004CE1F1 mov [eax+0x08], esi
        goto loc_004CE1F8;  // 004CE1F4 jmp 0x004CE1F8
    }
    c.eax = 0u;  // 004CE1F6 xor eax, eax
loc_004CE1F8:
    Push(c, 0x0u);  // 004CE1F8 push 0x00
    Push(c, c.eax);  // 004CE1FA push eax
    Push(c, c.esi);  // 004CE1FB push esi
    Push(c, 0x0u);  // 004CE1FC push 0x00
    Push(c, 0x0u);  // 004CE1FE push 0x00
    Push(c, 0x0u);  // 004CE200 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004CE208);  // 004CE202 call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004CE208 mov eax, [0x00921D6C]
    W32(c.eax + 0x6ECu, c.esi);  // 004CE20D mov [eax+0x6EC], esi
    c.ecx = R32(0x921D6Cu);  // 004CE213 mov ecx, [0x00921D6C]
    c.eax = R32(c.ecx + 0x7F8u);  // 004CE219 mov eax, [ecx+0x7F8]
    Push(c, c.eax);  // 004CE21F push eax
    Push(c, c.esi);  // 004CE220 push esi
    CallAt(c, R32(0x92252Cu), 0x004CE227);  // 004CE221 call [0x0092252C]
    c.edx = R32(0x921D6Cu);  // 004CE227 mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x898u);  // 004CE22D mov eax, [edx+0x898]
    Push(c, 0x0u);  // 004CE233 push 0x00
    Push(c, c.eax);  // 004CE235 push eax
    CallAt(c, R32(0x9224A4u), 0x004CE23C);  // 004CE236 call [0x009224A4]
    c.eax = R32(0x921D6Cu);  // 004CE23C mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x898u);  // 004CE241 mov ecx, [eax+0x898]
    Push(c, c.ecx);  // 004CE247 push ecx
    CallAt(c, 0x0011E780, 0x004CE24D);  // 004CE248 call 0x0011E780
    c.edx = R32(0x921D6Cu);  // 004CE24D mov edx, [0x00921D6C]
    W8(c.edx + 0x260u, uint8_t(0x0u));  // 004CE253 mov byte ptr [edx+0x260], 0x00
    c.eax = R32(0x921D6Cu);  // 004CE25A mov eax, [0x00921D6C]
    c.esp = c.esp + 0x2Cu;  // 004CE25F add esp, 0x2C
    if (c.eax != 0) {  // 004CE264 jz 0x004CE26B
        c.ecx = c.eax + 0x4u;  // 004CE266 lea ecx, [eax+0x04]
        goto loc_004CE26D;  // 004CE269 jmp 0x004CE26D
    }
    c.ecx = 0u;  // 004CE26B xor ecx, ecx
loc_004CE26D:
    c.eax = 0xD06E3679u;  // 004CE26D mov eax, 0xD06E3679
    Push(c, c.eax);  // 004CE272 push eax
    Push(c, c.ecx);  // 004CE273 push ecx
    c.ecx = R32(c.ecx);  // 004CE274 mov ecx, [ecx]
    c.eax = c.esp;  // 004CE276 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004CE278 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 004CE27C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004CE283);  // 004CE27E call 0x0011E570
    Push(c, 0x40A00000u);  // 004CE283 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x004CE28D);  // 004CE288 call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004CE28D mov eax, [0x00921D6C]
    c.esp = c.esp + 0xCu;  // 004CE292 add esp, 0x0C
    if (c.eax != 0) {  // 004CE297 jz 0x004CE29E
        c.eax = c.eax + 0x4u;  // 004CE299 add eax, 0x04
        goto loc_004CE2A0;  // 004CE29C jmp 0x004CE2A0
    }
    c.eax = 0u;  // 004CE29E xor eax, eax
loc_004CE2A0:
    c.edx = R32(c.eax);  // 004CE2A0 mov edx, [eax]
    Push(c, c.ecx);  // 004CE2A2 push ecx
    c.ecx = c.esp;  // 004CE2A3 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004CE2A5 mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 004CE2A9 mov [ecx], edx
    CallAt(c, 0x004CA580, 0x004CE2B0);  // 004CE2AB call 0x004CA580
    c.ecx = R32(c.esp + 0x40u);  // 004CE2B0 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x4u;  // 004CE2B4 add esp, 0x04
    c.edi = Pop(c);  // 004CE2B7 pop edi
    c.esi = Pop(c);  // 004CE2B8 pop esi
    W32(c.fs_base, c.ecx);  // 004CE2B9 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 004CE2C0 pop ebp
    c.esp = c.esp + 0x3Cu;  // 004CE2C1 add esp, 0x3C
    return Ret(c);  // 004CE2C4 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004CDF50) { decomp::BroLvl_tunisia_PlayerStuart(ctx); }
