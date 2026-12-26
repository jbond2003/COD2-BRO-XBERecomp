// script / GELA mission section, agent 1 round 79: gela level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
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

// BroLvl_gela_Event11Wave3KickDoor_Wait_5BB290 (005BB290): the texts event11_wave3_kick_door, death_by_bazooka_crap, script_model, panzer_trail; calls ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x9221C4, 0x922B20, 0x922284, 0x9222F0, 0x922BA4, 0x922794, 0x9221DC, 0x922540; an SEH frame
void BroLvl_gela_Event11Wave3KickDoor_Wait_5BB290(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BB290 push 0xFFFFFFFF
    Push(c, 0x34ED4Cu);  // 005BB292 push 0x34ED4C
    c.eax = R32(c.fs_base);  // 005BB297 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BB29D push eax
    W32(c.fs_base, c.esp);  // 005BB29E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 005BB2A5 sub esp, 0x44
    Push(c, c.ebx);  // 005BB2A8 push ebx
    Push(c, c.esi);  // 005BB2A9 push esi
    Push(c, c.edi);  // 005BB2AA push edi
    Push(c, 0x808A04u);  // 005BB2AB push 0x808A04
    c.ecx = c.esp + 0x10u;  // 005BB2B0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005BB2B9);  // 005BB2B4 call 0x0011EB50
    Push(c, 0x0u);  // 005BB2B9 push 0x00
    Push(c, 0x0u);  // 005BB2BB push 0x00
    Push(c, 0x0u);  // 005BB2BD push 0x00
    c.eax = c.esp + 0x18u;  // 005BB2BF lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 005BB2C3 push 0xD786B4C
    Push(c, c.eax);  // 005BB2C8 push eax
    W32(c.esp + 0x6Cu, 0x0u);  // 005BB2C9 mov dword ptr [esp+0x6C], 0x00
    CallAt(c, R32(0x9221C4u), 0x005BB2D7);  // 005BB2D1 call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 005BB2D7 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005BB2DA add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005BB2DD lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 005BB2E1 mov esi, eax
    W32(c.esp + 0x58u, c.ebx);  // 005BB2E3 mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x005BB2EC);  // 005BB2E7 call 0x0011D640
    Push(c, 0x808B28u);  // 005BB2EC push 0x808B28
    c.ecx = c.esp + 0x10u;  // 005BB2F1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005BB2FA);  // 005BB2F5 call 0x0011EB50
    Push(c, 0x0u);  // 005BB2FA push 0x00
    Push(c, 0x0u);  // 005BB2FC push 0x00
    Push(c, 0x0u);  // 005BB2FE push 0x00
    c.ecx = c.esp + 0x18u;  // 005BB300 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 005BB304 push 0xD786B4C
    Push(c, c.ecx);  // 005BB309 push ecx
    W32(c.esp + 0x6Cu, 0x1u);  // 005BB30A mov dword ptr [esp+0x6C], 0x01
    CallAt(c, R32(0x9221C4u), 0x005BB318);  // 005BB312 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005BB318 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005BB31B lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 005BB31F mov edi, eax
    W32(c.esp + 0x58u, c.ebx);  // 005BB321 mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x005BB32A);  // 005BB325 call 0x0011D640
    c.edx = c.esp + 0x38u;  // 005BB32A lea edx, [esp+0x38]
    Push(c, c.esi);  // 005BB32E push esi
    Push(c, c.edx);  // 005BB32F push edx
    CallAt(c, R32(0x922B20u), 0x005BB336);  // 005BB330 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005BB336 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005BB338 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005BB33B mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 005BB33E mov [esp+0x28], ecx
    c.ecx = c.esp + 0x4Cu;  // 005BB342 lea ecx, [esp+0x4C]
    Push(c, c.edi);  // 005BB346 push edi
    Push(c, c.ecx);  // 005BB347 push ecx
    W32(c.esp + 0x34u, c.edx);  // 005BB348 mov [esp+0x34], edx
    W32(c.esp + 0x38u, c.eax);  // 005BB34C mov [esp+0x38], eax
    CallAt(c, R32(0x922B20u), 0x005BB356);  // 005BB350 call [0x00922B20]
    c.edx = R32(c.eax);  // 005BB356 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005BB358 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 005BB35B mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 005BB35F mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 005BB362 movss xmm2, dword ptr [esp+0x24]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x30u);  // 005BB368 subss xmm2, [esp+0x30]
    W32(c.esp + 0x28u, c.ecx);  // 005BB36E mov [esp+0x28], ecx
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 005BB372 movss xmm1, dword ptr [esp+0x28]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x34u);  // 005BB378 subss xmm1, [esp+0x34]
    W32(c.esp + 0x2Cu, c.edx);  // 005BB37E mov [esp+0x2C], edx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 005BB382 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x38u);  // 005BB388 subss xmm0, [esp+0x38]
    c.eax = c.esp + 0x3Cu;  // 005BB38E lea eax, [esp+0x3C]
    Push(c, c.eax);  // 005BB392 push eax
    c.ecx = c.esp + 0x28u;  // 005BB393 lea ecx, [esp+0x28]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005BB397 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 005BB39D movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 005BB3A5 push ecx
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 005BB3A6 movss [esp+0x44], xmm2
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 005BB3AC movss [esp+0x48], xmm1
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005BB3B2 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005BB3B8 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005BB3BE movss [esp+0x34], xmm0
    CallAt(c, R32(0x922284u), 0x005BB3CA);  // 005BB3C4 call [0x00922284]
    c.edx = R32(c.esp + 0x2Cu);  // 005BB3CA mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x30u);  // 005BB3CE mov eax, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 005BB3D2 add esp, 0x18
    W32(c.esp + 0x20u, c.edx);  // 005BB3D5 mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.eax);  // 005BB3D9 mov [esp+0x24], eax
    c.ecx = R32(c.esp + 0x1Cu);  // 005BB3DD mov ecx, [esp+0x1C]
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 005BB3E1 movss xmm2, dword ptr [esp+0x20]
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 005BB3E7 movss xmm1, dword ptr [esp+0x24]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83EFACu));  // 005BB3ED addss xmm2, [0x0083EFAC]
    W32(c.esp + 0x28u, c.ecx);  // 005BB3F5 mov [esp+0x28], ecx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 005BB3F9 movss xmm0, dword ptr [esp+0x28]
    Push(c, 0x83AB98u);  // 005BB3FF push 0x83AB98
    c.ecx = c.esp + 0x10u;  // 005BB404 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 005BB408 movss [esp+0x24], xmm2
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 005BB40E movss [esp+0x28], xmm1
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005BB414 movss [esp+0x2C], xmm0
    CallAt(c, 0x0011EB50, 0x005BB41F);  // 005BB41A call 0x0011EB50
    c.edx = c.esp + 0x44u;  // 005BB41F lea edx, [esp+0x44]
    Push(c, c.esi);  // 005BB423 push esi
    Push(c, c.edx);  // 005BB424 push edx
    W32(c.esp + 0x60u, 0x2u);  // 005BB425 mov dword ptr [esp+0x60], 0x02
    CallAt(c, R32(0x922B20u), 0x005BB433);  // 005BB42D call [0x00922B20]
    c.ecx = R32(c.eax);  // 005BB433 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 005BB435 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 005BB439 mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 005BB43C mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 005BB440 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 005BB443 push 0x00
    c.ecx = c.esp + 0x38u;  // 005BB445 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005BB449 push ecx
    c.edx = c.esp + 0x1Cu;  // 005BB44A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005BB44E push edx
    W32(c.esp + 0x48u, c.eax);  // 005BB44F mov [esp+0x48], eax
    CallAt(c, R32(0x9222F0u), 0x005BB459);  // 005BB453 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005BB459 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005BB45C lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 005BB460 mov esi, eax
    W32(c.esp + 0x58u, c.ebx);  // 005BB462 mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x005BB46B);  // 005BB466 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 005BB46B mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 005BB46F mov edx, [esp+0x24]
    c.esp = c.esp - 0xCu;  // 005BB473 sub esp, 0x0C
    c.eax = c.esp;  // 005BB476 mov eax, esp
    W32(c.eax, c.ecx);  // 005BB478 mov [eax], ecx
    c.ecx = R32(c.esp + 0x34u);  // 005BB47A mov ecx, [esp+0x34]
    W32(c.eax + 0x4u, c.edx);  // 005BB47E mov [eax+0x04], edx
    Push(c, c.esi);  // 005BB481 push esi
    W32(c.eax + 0x8u, c.ecx);  // 005BB482 mov [eax+0x08], ecx
    CallAt(c, R32(0x922BA4u), 0x005BB48B);  // 005BB485 call [0x00922BA4]
    c.edx = c.esp + 0x54u;  // 005BB48B lea edx, [esp+0x54]
    Push(c, c.edi);  // 005BB48F push edi
    Push(c, c.edx);  // 005BB490 push edx
    CallAt(c, R32(0x922B20u), 0x005BB497);  // 005BB491 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005BB497 mov ecx, [eax]
    Push(c, 0x0u);  // 005BB499 push 0x00
    W32(c.esp + 0x48u, c.ecx);  // 005BB49B mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 005BB49F mov edx, [eax+0x04]
    Push(c, 0x0u);  // 005BB4A2 push 0x00
    Push(c, 0x3F800000u);  // 005BB4A4 push 0x3F800000
    c.ecx = c.esp + 0x50u;  // 005BB4A9 lea ecx, [esp+0x50]
    W32(c.esp + 0x54u, c.edx);  // 005BB4AD mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 005BB4B1 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 005BB4B4 push ecx
    Push(c, c.esi);  // 005BB4B5 push esi
    W32(c.esp + 0x60u, c.eax);  // 005BB4B6 mov [esp+0x60], eax
    CallAt(c, R32(0x922794u), 0x005BB4C0);  // 005BB4BA call [0x00922794]
    c.esp = c.esp + 0x2Cu;  // 005BB4C0 add esp, 0x2C
    Push(c, 0x808B18u);  // 005BB4C3 push 0x808B18
    c.ecx = c.esp + 0x14u;  // 005BB4C8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005BB4D1);  // 005BB4CC call 0x0011EB50
    Push(c, 0x0u);  // 005BB4D1 push 0x00
    Push(c, 0x0u);  // 005BB4D3 push 0x00
    Push(c, 0x0u);  // 005BB4D5 push 0x00
    c.edx = c.esp + 0x1Cu;  // 005BB4D7 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005BB4DB push edx
    Push(c, c.esi);  // 005BB4DC push esi
    W32(c.esp + 0x6Cu, 0x3u);  // 005BB4DD mov dword ptr [esp+0x6C], 0x03
    CallAt(c, R32(0x9221DCu), 0x005BB4EB);  // 005BB4E5 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BB4EB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005BB4EE lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.ebx);  // 005BB4F2 mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x005BB4FB);  // 005BB4F6 call 0x0011D640
    Push(c, 0x3F800000u);  // 005BB4FB push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005BB505);  // 005BB500 call 0x0011E4F0
    Push(c, c.esi);  // 005BB505 push esi
    CallAt(c, R32(0x922540u), 0x005BB50C);  // 005BB506 call [0x00922540]
    c.ecx = R32(c.esp + 0x58u);  // 005BB50C mov ecx, [esp+0x58]
    c.esp = c.esp + 0x8u;  // 005BB510 add esp, 0x08
    c.edi = Pop(c);  // 005BB513 pop edi
    c.esi = Pop(c);  // 005BB514 pop esi
    W32(c.fs_base, c.ecx);  // 005BB515 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005BB51C pop ebx
    c.esp = c.esp + 0x50u;  // 005BB51D add esp, 0x50
    return Ret(c);  // 005BB520 ret
}

// BroLvl_gela_ShermanMg30calTurret_WaitLoop_5BB810 (005BB810): the texts mg30cal_sherman_tank, misc_turret, gela_weapons, v_gunturret, tag_gunhull; calls ScriptString_FromText, ScrNative_GetField2F68C7A5, ScriptString_Release, Scr_Wait; the script interface's 0x922188, 0x922300, 0x922494, 0x922548, 0x9224F4, 0x922BA0, 0x922BA4, 0x92222C, 0x922580, 0x922230; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_gela_ShermanMg30calTurret_WaitLoop_5BB810(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BB810 push 0xFFFFFFFF
    Push(c, 0x34EDAAu);  // 005BB812 push 0x34EDAA
    c.eax = R32(c.fs_base);  // 005BB817 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BB81D push eax
    W32(c.fs_base, c.esp);  // 005BB81E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 005BB825 sub esp, 0x2C
    Push(c, c.ebx);  // 005BB828 push ebx
    Push(c, c.ebp);  // 005BB829 push ebp
    Push(c, c.esi);  // 005BB82A push esi
    c.esi = R32(c.esp + 0x48u);  // 005BB82B mov esi, [esp+0x48]
    Push(c, c.edi);  // 005BB82F push edi
    Push(c, 0x6730AE8u);  // 005BB830 push 0x6730AE8
    Push(c, c.esi);  // 005BB835 push esi
    CallAt(c, R32(0x922188u), 0x005BB83C);  // 005BB836 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 005BB83C add esp, 0x08
    Push(c, 0x808B50u);  // 005BB83F push 0x808B50
    c.ecx = c.esp + 0x14u;  // 005BB844 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005BB84D);  // 005BB848 call 0x0011EB50
    Push(c, 0x839E8Cu);  // 005BB84D push 0x839E8C
    c.ecx = c.esp + 0x50u;  // 005BB852 lea ecx, [esp+0x50]
    W32(c.esp + 0x48u, 0x0u);  // 005BB856 mov dword ptr [esp+0x48], 0x00
    CallAt(c, 0x0011EB50, 0x005BB863);  // 005BB85E call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005BB863 xorps xmm0, xmm0
    Push(c, 0x0u);  // 005BB866 push 0x00
    c.eax = c.esp + 0x14u;  // 005BB868 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005BB86C push eax
    c.ecx = c.esp + 0x20u;  // 005BB86D lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005BB871 push ecx
    c.edx = c.esp + 0x58u;  // 005BB872 lea edx, [esp+0x58]
    Push(c, c.edx);  // 005BB876 push edx
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 005BB877 mov byte ptr [esp+0x54], 0x01
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005BB87C movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005BB882 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005BB888 movss [esp+0x30], xmm0
    CallAt(c, R32(0x922300u), 0x005BB894);  // 005BB88E call [0x00922300]
    c.esp = c.esp + 0xCu;  // 005BB894 add esp, 0x0C
    c.edi = c.eax;  // 005BB897 mov edi, eax
    c.eax = c.esp;  // 005BB899 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005BB89B mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 005BB89F mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005BB8A6);  // 005BB8A1 call 0x0012D8B0
    c.esp = c.esp + 0x4u;  // 005BB8A6 add esp, 0x04
    c.ecx = c.esp + 0x4Cu;  // 005BB8A9 lea ecx, [esp+0x4C]
    W32(c.eax, c.edi);  // 005BB8AD mov [eax], edi
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 005BB8AF mov byte ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D640, 0x005BB8B9);  // 005BB8B4 call 0x0011D640
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 005BB8B9 or ebx, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 005BB8BC lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebx);  // 005BB8C0 mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x005BB8C9);  // 005BB8C4 call 0x0011D640
    Push(c, 0x808B40u);  // 005BB8C9 push 0x808B40
    c.ecx = c.esp + 0x50u;  // 005BB8CE lea ecx, [esp+0x50]
    CallAt(c, 0x0011EB50, 0x005BB8D7);  // 005BB8D2 call 0x0011EB50
    c.eax = c.esp + 0x4Cu;  // 005BB8D7 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 005BB8DB push eax
    W32(c.esp + 0x48u, 0x2u);  // 005BB8DC mov dword ptr [esp+0x48], 0x02
    CallAt(c, R32(0x922494u), 0x005BB8EA);  // 005BB8E4 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 005BB8EA add esp, 0x04
    c.ecx = c.esp + 0x4Cu;  // 005BB8ED lea ecx, [esp+0x4C]
    c.edi = c.eax;  // 005BB8F1 mov edi, eax
    W32(c.esp + 0x44u, c.ebx);  // 005BB8F3 mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x005BB8FC);  // 005BB8F7 call 0x0011D640
    Push(c, 0x7F77E8u);  // 005BB8FC push 0x7F77E8
    c.ecx = c.esp + 0x50u;  // 005BB901 lea ecx, [esp+0x50]
    CallAt(c, 0x0011EB50, 0x005BB90A);  // 005BB905 call 0x0011EB50
    Push(c, c.ecx);  // 005BB90A push ecx
    c.eax = c.esp;  // 005BB90B mov eax, esp
    W32(c.esp + 0x48u, 0x3u);  // 005BB90D mov dword ptr [esp+0x48], 0x03
    W32(c.esp + 0x18u, c.esp);  // 005BB915 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 005BB919 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005BB920);  // 005BB91B call 0x0012D8B0
    c.eax = R32(c.eax);  // 005BB920 mov eax, [eax]
    Push(c, c.edi);  // 005BB922 push edi
    c.ecx = c.esp + 0x54u;  // 005BB923 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 005BB927 push ecx
    Push(c, c.eax);  // 005BB928 push eax
    CallAt(c, R32(0x922548u), 0x005BB92F);  // 005BB929 call [0x00922548]
    c.esp = c.esp + 0x10u;  // 005BB92F add esp, 0x10
    c.ecx = c.esp + 0x4Cu;  // 005BB932 lea ecx, [esp+0x4C]
    W32(c.esp + 0x44u, c.ebx);  // 005BB936 mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x005BB93F);  // 005BB93A call 0x0011D640
    Push(c, 0x7F77F4u);  // 005BB93F push 0x7F77F4
    c.ecx = c.esp + 0x50u;  // 005BB944 lea ecx, [esp+0x50]
    CallAt(c, 0x0011EB50, 0x005BB94D);  // 005BB948 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005BB94D xorps xmm0, xmm0
    Push(c, c.ecx);  // 005BB950 push ecx
    c.eax = c.esp;  // 005BB951 mov eax, esp
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005BB953 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005BB959 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005BB95F movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005BB965 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005BB96B movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005BB971 movss [esp+0x30], xmm0
    W32(c.esp + 0x48u, 0x4u);  // 005BB977 mov dword ptr [esp+0x48], 0x04
    W32(c.esp + 0x18u, c.esp);  // 005BB97F mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 005BB983 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005BB98A);  // 005BB985 call 0x0012D8B0
    c.eax = R32(c.eax);  // 005BB98A mov eax, [eax]
    Push(c, 0x0u);  // 005BB98C push 0x00
    c.edx = c.esp + 0x20u;  // 005BB98E lea edx, [esp+0x20]
    Push(c, c.edx);  // 005BB992 push edx
    c.ecx = c.esp + 0x30u;  // 005BB993 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 005BB997 push ecx
    c.edx = c.esp + 0x5Cu;  // 005BB998 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 005BB99C push edx
    Push(c, c.esi);  // 005BB99D push esi
    Push(c, c.eax);  // 005BB99E push eax
    CallAt(c, R32(0x9224F4u), 0x005BB9A5);  // 005BB99F call [0x009224F4]
    c.esp = c.esp + 0x1Cu;  // 005BB9A5 add esp, 0x1C
    c.ecx = c.esp + 0x4Cu;  // 005BB9A8 lea ecx, [esp+0x4C]
    W32(c.esp + 0x44u, c.ebx);  // 005BB9AC mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x005BB9B5);  // 005BB9B0 call 0x0011D640
    c.eax = c.esp + 0x30u;  // 005BB9B5 lea eax, [esp+0x30]
    Push(c, c.esi);  // 005BB9B9 push esi
    Push(c, c.eax);  // 005BB9BA push eax
    CallAt(c, R32(0x922BA0u), 0x005BB9C1);  // 005BB9BB call [0x00922BA0]
    c.edi = R32(c.eax);  // 005BB9C1 mov edi, [eax]
    c.ebp = R32(c.eax + 0x4u);  // 005BB9C3 mov ebp, [eax+0x04]
    c.ebx = R32(c.eax + 0x8u);  // 005BB9C6 mov ebx, [eax+0x08]
    c.esp = c.esp + 0x4u;  // 005BB9C9 add esp, 0x04
    c.eax = c.esp;  // 005BB9CC mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 005BB9CE mov [esp+0x50], esp
    W32(c.eax, c.esi);  // 005BB9D2 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005BB9D9);  // 005BB9D4 call 0x0012D8B0
    c.edx = R32(c.eax);  // 005BB9D9 mov edx, [eax]
    c.esp = c.esp - 0x8u;  // 005BB9DB sub esp, 0x08
    c.ecx = c.esp;  // 005BB9DE mov ecx, esp
    W32(c.ecx, c.edi);  // 005BB9E0 mov [ecx], edi
    W32(c.ecx + 0x4u, c.ebp);  // 005BB9E2 mov [ecx+0x04], ebp
    Push(c, c.edx);  // 005BB9E5 push edx
    W32(c.ecx + 0x8u, c.ebx);  // 005BB9E6 mov [ecx+0x08], ebx
    CallAt(c, R32(0x922BA4u), 0x005BB9EF);  // 005BB9E9 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 005BB9EF add esp, 0x10
loc_005BB9F2:
    Push(c, 0x6u);  // 005BB9F2 push 0x06
    CallAt(c, R32(0x92222Cu), 0x005BB9FA);  // 005BB9F4 call [0x0092222C]
    c.eax = c.eax + 0x6u;  // 005BB9FA add eax, 0x06
    c.esp = c.esp + 0x4u;  // 005BB9FD add esp, 0x04
    if (int32_t(c.eax) <= 0) goto loc_005BBA2F;  // 005BBA02 jle 0x005BBA2F
    c.edi = c.eax;  // 005BBA04 mov edi, eax
loc_005BBA06:
    Push(c, c.ecx);  // 005BBA06 push ecx
    c.eax = c.esp;  // 005BBA07 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 005BBA09 mov [esp+0x50], esp
    W32(c.eax, c.esi);  // 005BBA0D mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005BBA14);  // 005BBA0F call 0x0012D8B0
    c.eax = R32(c.eax);  // 005BBA14 mov eax, [eax]
    Push(c, 0x0u);  // 005BBA16 push 0x00
    Push(c, c.eax);  // 005BBA18 push eax
    CallAt(c, R32(0x922580u), 0x005BBA1F);  // 005BBA19 call [0x00922580]
    Push(c, 0x3E19999Au);  // 005BBA1F push 0x3E19999A
    CallAt(c, 0x0011E4F0, 0x005BBA29);  // 005BBA24 call 0x0011E4F0
    c.esp = c.esp + 0x10u;  // 005BBA29 add esp, 0x10
    c.edi = c.edi - 1u;  // 005BBA2C dec edi
    if (c.edi != 0) goto loc_005BBA06;  // 005BBA2D jnz 0x005BBA06
loc_005BBA2F:
    Push(c, 0x40000000u);  // 005BBA2F push 0x40000000
    CallAt(c, R32(0x922230u), 0x005BBA3A);  // 005BBA34 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83ED2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005BBA3A fadd [0x0083ED2C]
    FstpF(c, c.esp);  // 005BBA40 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005BBA48);  // 005BBA43 call 0x0011E4F0
    Push(c, 0x6u);  // 005BBA48 push 0x06
    CallAt(c, R32(0x92222Cu), 0x005BBA50);  // 005BBA4A call [0x0092222C]
    c.eax = c.eax + 0x6u;  // 005BBA50 add eax, 0x06
    c.esp = c.esp + 0x8u;  // 005BBA53 add esp, 0x08
    if (int32_t(c.eax) <= 0) goto loc_005BB9F2;  // 005BBA58 jle 0x005BB9F2
    c.edi = c.eax;  // 005BBA5A mov edi, eax
    c.esp = c.esp;  // 005BBA5C lea esp, [esp]
loc_005BBA60:
    Push(c, c.ecx);  // 005BBA60 push ecx
    c.eax = c.esp;  // 005BBA61 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 005BBA63 mov [esp+0x50], esp
    W32(c.eax, c.esi);  // 005BBA67 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005BBA6E);  // 005BBA69 call 0x0012D8B0
    c.ecx = R32(c.eax);  // 005BBA6E mov ecx, [eax]
    Push(c, 0x0u);  // 005BBA70 push 0x00
    Push(c, c.ecx);  // 005BBA72 push ecx
    CallAt(c, R32(0x922580u), 0x005BBA79);  // 005BBA73 call [0x00922580]
    Push(c, 0x3E19999Au);  // 005BBA79 push 0x3E19999A
    CallAt(c, 0x0011E4F0, 0x005BBA83);  // 005BBA7E call 0x0011E4F0
    c.esp = c.esp + 0x10u;  // 005BBA83 add esp, 0x10
    c.edi = c.edi - 1u;  // 005BBA86 dec edi
    if (c.edi != 0) goto loc_005BBA60;  // 005BBA87 jnz 0x005BBA60
    goto loc_005BB9F2;  // 005BBA89 jmp 0x005BB9F2
}

// BroLvl_gela_DroneMuzzleUntilEnd_WaitLoop_5BE600 (005BE600): the texts reached_end_node, movedone, tag_flash, script_origin, mf_cone_25_45_w; calls Scr_EndOnString, ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x922188, 0x92261C, 0x9222F0, 0x9224F4, 0x922238, 0x9221DC; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_gela_DroneMuzzleUntilEnd_WaitLoop_5BE600(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BE600 push 0xFFFFFFFF
    Push(c, 0x34F02Bu);  // 005BE602 push 0x34F02B
    c.eax = R32(c.fs_base);  // 005BE607 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BE60D push eax
    W32(c.fs_base, c.esp);  // 005BE60E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 005BE615 sub esp, 0x20
    Push(c, c.ebp);  // 005BE618 push ebp
    Push(c, c.esi);  // 005BE619 push esi
    Push(c, c.edi);  // 005BE61A push edi
    c.edi = R32(c.esp + 0x3Cu);  // 005BE61B mov edi, [esp+0x3C]
    Push(c, 0x83ABFCu);  // 005BE61F push 0x83ABFC
    Push(c, c.ecx);  // 005BE624 push ecx
    c.eax = c.esp;  // 005BE625 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005BE627 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005BE62B mov [eax], edi
    CallAt(c, 0x0011D930, 0x005BE632);  // 005BE62D call 0x0011D930
    c.esp = c.esp + 0x8u;  // 005BE632 add esp, 0x08
    Push(c, 0x83AC7Cu);  // 005BE635 push 0x83AC7C
    Push(c, c.ecx);  // 005BE63A push ecx
    c.eax = c.esp;  // 005BE63B mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 005BE63D mov [esp+0x44], esp
    W32(c.eax, c.edi);  // 005BE641 mov [eax], edi
    CallAt(c, 0x0011D930, 0x005BE648);  // 005BE643 call 0x0011D930
    Push(c, 0x3829ABu);  // 005BE648 push 0x3829AB
    Push(c, c.edi);  // 005BE64D push edi
    CallAt(c, R32(0x922188u), 0x005BE654);  // 005BE64E call [0x00922188]
    c.esp = c.esp + 0x10u;  // 005BE654 add esp, 0x10
    Push(c, 0x8389C0u);  // 005BE657 push 0x8389C0
    c.ecx = c.esp + 0x10u;  // 005BE65C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005BE665);  // 005BE660 call 0x0011EB50
    Push(c, 0x83AB88u);  // 005BE665 push 0x83AB88
    c.ecx = c.esp + 0x40u;  // 005BE66A lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, 0x0u);  // 005BE66E mov dword ptr [esp+0x38], 0x00
    CallAt(c, 0x0011EB50, 0x005BE67B);  // 005BE676 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 005BE67B movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0xCu;  // 005BE683 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005BE687 push eax
    c.ecx = c.esp + 0x18u;  // 005BE688 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005BE68C push ecx
    Push(c, c.edi);  // 005BE68D push edi
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 005BE68E mov byte ptr [esp+0x40], 0x01
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005BE693 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005BE699 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005BE69F movss [esp+0x28], xmm0
    CallAt(c, R32(0x92261Cu), 0x005BE6AB);  // 005BE6A5 call [0x0092261C]
    c.edx = R32(c.esp + 0x20u);  // 005BE6AB mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x24u);  // 005BE6AF mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x28u);  // 005BE6B3 mov ecx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.edx);  // 005BE6B7 mov [esp+0x2C], edx
    Push(c, 0x0u);  // 005BE6BB push 0x00
    c.edx = c.esp + 0x30u;  // 005BE6BD lea edx, [esp+0x30]
    W32(c.esp + 0x34u, c.eax);  // 005BE6C1 mov [esp+0x34], eax
    Push(c, c.edx);  // 005BE6C5 push edx
    c.eax = c.esp + 0x50u;  // 005BE6C6 lea eax, [esp+0x50]
    Push(c, c.eax);  // 005BE6CA push eax
    W32(c.esp + 0x40u, c.ecx);  // 005BE6CB mov [esp+0x40], ecx
    CallAt(c, R32(0x9222F0u), 0x005BE6D5);  // 005BE6CF call [0x009222F0]
    c.esp = c.esp + 0x18u;  // 005BE6D5 add esp, 0x18
    c.ecx = c.esp + 0x3Cu;  // 005BE6D8 lea ecx, [esp+0x3C]
    c.esi = c.eax;  // 005BE6DC mov esi, eax
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 005BE6DE mov byte ptr [esp+0x34], 0x00
    CallAt(c, 0x0011D640, 0x005BE6E8);  // 005BE6E3 call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 005BE6E8 or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0xCu;  // 005BE6EB lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, c.ebp);  // 005BE6EF mov [esp+0x34], ebp
    CallAt(c, 0x0011D640, 0x005BE6F8);  // 005BE6F3 call 0x0011D640
    Push(c, 0x8389C0u);  // 005BE6F8 push 0x8389C0
    c.ecx = c.esp + 0x40u;  // 005BE6FD lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x005BE706);  // 005BE701 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005BE706 xorps xmm0, xmm0
    Push(c, 0x0u);  // 005BE709 push 0x00
    c.ecx = c.esp + 0x24u;  // 005BE70B lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005BE70F push ecx
    c.edx = c.esp + 0x1Cu;  // 005BE710 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005BE714 push edx
    c.eax = c.esp + 0x48u;  // 005BE715 lea eax, [esp+0x48]
    W32(c.esp + 0x40u, 0x2u);  // 005BE719 mov dword ptr [esp+0x40], 0x02
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005BE721 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005BE727 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005BE72D movss [esp+0x34], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005BE733 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005BE739 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005BE73F movss [esp+0x28], xmm0
    Push(c, c.eax);  // 005BE745 push eax
    Push(c, c.edi);  // 005BE746 push edi
    Push(c, c.esi);  // 005BE747 push esi
    CallAt(c, R32(0x9224F4u), 0x005BE74E);  // 005BE748 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 005BE74E add esp, 0x18
    c.ecx = c.esp + 0x3Cu;  // 005BE751 lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, c.ebp);  // 005BE755 mov [esp+0x34], ebp
    CallAt(c, 0x0011D640, 0x005BE75E);  // 005BE759 call 0x0011D640
    c.edi = 0x5u;  // 005BE75E mov edi, 0x05
    goto loc_005BE770;  // 005BE763 jmp 0x005BE770
loc_005BE770:
    Push(c, 0x40A00000u);  // 005BE770 push 0x40A00000
    Push(c, 0x3FC00000u);  // 005BE775 push 0x3FC00000
    CallAt(c, R32(0x922238u), 0x005BE780);  // 005BE77A call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 005BE780 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 005BE784 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x005BE78C);  // 005BE787 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005BE78C add esp, 0x04
    Push(c, 0x808D3Cu);  // 005BE78F push 0x808D3C
    c.ecx = c.esp + 0x40u;  // 005BE794 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x005BE79D);  // 005BE798 call 0x0011EB50
    Push(c, 0x0u);  // 005BE79D push 0x00
    Push(c, 0x0u);  // 005BE79F push 0x00
    Push(c, 0x0u);  // 005BE7A1 push 0x00
    c.ecx = c.esp + 0x48u;  // 005BE7A3 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 005BE7A7 push ecx
    Push(c, c.esi);  // 005BE7A8 push esi
    W32(c.esp + 0x48u, 0x3u);  // 005BE7A9 mov dword ptr [esp+0x48], 0x03
    CallAt(c, R32(0x9221DCu), 0x005BE7B7);  // 005BE7B1 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BE7B7 add esp, 0x14
    c.ecx = c.esp + 0x3Cu;  // 005BE7BA lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, c.ebp);  // 005BE7BE mov [esp+0x34], ebp
    CallAt(c, 0x0011D640, 0x005BE7C7);  // 005BE7C2 call 0x0011D640
    Push(c, 0x3E051EB8u);  // 005BE7C7 push 0x3E051EB8
    CallAt(c, 0x0011E4F0, 0x005BE7D1);  // 005BE7CC call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005BE7D1 add esp, 0x04
    Push(c, 0x808D3Cu);  // 005BE7D4 push 0x808D3C
    c.ecx = c.esp + 0x10u;  // 005BE7D9 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005BE7E2);  // 005BE7DD call 0x0011EB50
    Push(c, 0x0u);  // 005BE7E2 push 0x00
    Push(c, 0x0u);  // 005BE7E4 push 0x00
    Push(c, 0x0u);  // 005BE7E6 push 0x00
    c.edx = c.esp + 0x18u;  // 005BE7E8 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005BE7EC push edx
    Push(c, c.esi);  // 005BE7ED push esi
    W32(c.esp + 0x48u, 0x4u);  // 005BE7EE mov dword ptr [esp+0x48], 0x04
    CallAt(c, R32(0x9221DCu), 0x005BE7FC);  // 005BE7F6 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BE7FC add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005BE7FF lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, c.ebp);  // 005BE803 mov [esp+0x34], ebp
    CallAt(c, 0x0011D640, 0x005BE80C);  // 005BE807 call 0x0011D640
    Push(c, 0x3E051EB8u);  // 005BE80C push 0x3E051EB8
    CallAt(c, 0x0011E4F0, 0x005BE816);  // 005BE811 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005BE816 add esp, 0x04
    Push(c, 0x808D3Cu);  // 005BE819 push 0x808D3C
    c.ecx = c.esp + 0x14u;  // 005BE81E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005BE827);  // 005BE822 call 0x0011EB50
    Push(c, 0x0u);  // 005BE827 push 0x00
    Push(c, 0x0u);  // 005BE829 push 0x00
    Push(c, 0x0u);  // 005BE82B push 0x00
    c.eax = c.esp + 0x1Cu;  // 005BE82D lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005BE831 push eax
    Push(c, c.esi);  // 005BE832 push esi
    W32(c.esp + 0x48u, c.edi);  // 005BE833 mov [esp+0x48], edi
    CallAt(c, R32(0x9221DCu), 0x005BE83D);  // 005BE837 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BE83D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005BE840 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.ebp);  // 005BE844 mov [esp+0x34], ebp
    CallAt(c, 0x0011D640, 0x005BE84D);  // 005BE848 call 0x0011D640
    goto loc_005BE770;  // 005BE84D jmp 0x005BE770
}

// BroLvl_gela_Wait_5C0180 (005C0180): a piece of FUN_005c00f0 (+0x90); the texts BAN_BLO_HAW_Getdown, BAN_HAW_BLO_Watchout, SQD_KEL_ENE_11_ThereTheyA, SQD_HAW_SUP_08_PourItOn, SQD_BLO_TAC_02_ActionRigh, SQD_KEL_SUP_01_DontLetUp; calls ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x922188, 0x92220C, 0x922230; an SEH frame
void BroLvl_gela_Wait_5C0180(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005C0180 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005C0186 push 0xFFFFFFFF
    Push(c, 0x34F259u);  // 005C0188 push 0x34F259
    Push(c, c.eax);  // 005C018D push eax
    c.eax = R32(0x921EBCu);  // 005C018E mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005C0193 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005C019A sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 005C019F push esi
    if (ua != 0) {  // 005C01A0 jz 0x005C01A7
        c.eax = c.eax + 0x4u;  // 005C01A2 add eax, 0x04
        goto loc_005C01A9;  // 005C01A5 jmp 0x005C01A9
    }
    c.eax = 0u;  // 005C01A7 xor eax, eax
loc_005C01A9:
    c.eax = R32(c.eax);  // 005C01A9 mov eax, [eax]
    Push(c, 0xF56DD690u);  // 005C01AB push 0xF56DD690
    Push(c, c.eax);  // 005C01B0 push eax
    CallAt(c, R32(0x922188u), 0x005C01B7);  // 005C01B1 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 005C01B7 add esp, 0x08
    Push(c, 0x8090E8u);  // 005C01BA push 0x8090E8
    c.ecx = c.esp + 0x8u;  // 005C01BF lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C01C8);  // 005C01C3 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005C01C8 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x848u);  // 005C01CD mov eax, [eax+0x848]
    Push(c, 0x0u);  // 005C01D3 push 0x00
    Push(c, 0x0u);  // 005C01D5 push 0x00
    c.ecx = c.esp + 0xCu;  // 005C01D7 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C01DB push ecx
    Push(c, c.eax);  // 005C01DC push eax
    W32(c.esp + 0x24u, 0x0u);  // 005C01DD mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x92220Cu), 0x005C01EB);  // 005C01E5 call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 005C01EB or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005C01EE add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005C01F1 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005C01F5 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C01FE);  // 005C01F9 call 0x0011D640
    Push(c, 0x3F800000u);  // 005C01FE push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005C0209);  // 005C0203 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C0209 fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005C020F fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005C0217);  // 005C0212 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C0217 add esp, 0x04
    Push(c, 0x808868u);  // 005C021A push 0x808868
    c.ecx = c.esp + 0x8u;  // 005C021F lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C0228);  // 005C0223 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C0228 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005C022E mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005C0234 push 0x00
    Push(c, 0x0u);  // 005C0236 push 0x00
    c.ecx = c.esp + 0xCu;  // 005C0238 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C023C push ecx
    Push(c, c.eax);  // 005C023D push eax
    W32(c.esp + 0x24u, 0x1u);  // 005C023E mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92220Cu), 0x005C024C);  // 005C0246 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C024C add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005C024F lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005C0253 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C025C);  // 005C0257 call 0x0011D640
    Push(c, 0x3F800000u);  // 005C025C push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005C0267);  // 005C0261 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x8090E4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C0267 fadd [0x008090E4]
    FstpF(c, c.esp);  // 005C026D fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005C0275);  // 005C0270 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C0275 add esp, 0x04
    Push(c, 0x8090C8u);  // 005C0278 push 0x8090C8
    c.ecx = c.esp + 0x8u;  // 005C027D lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C0286);  // 005C0281 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C0286 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005C028C mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005C0292 push 0x00
    Push(c, 0x0u);  // 005C0294 push 0x00
    c.ecx = c.esp + 0xCu;  // 005C0296 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C029A push ecx
    Push(c, c.eax);  // 005C029B push eax
    W32(c.esp + 0x24u, 0x2u);  // 005C029C mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x92220Cu), 0x005C02AA);  // 005C02A4 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C02AA add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005C02AD lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005C02B1 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C02BA);  // 005C02B5 call 0x0011D640
    Push(c, 0x3F800000u);  // 005C02BA push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005C02C5);  // 005C02BF call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C02C5 fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005C02CB fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005C02D3);  // 005C02CE call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C02D3 add esp, 0x04
    Push(c, 0x8090B0u);  // 005C02D6 push 0x8090B0
    c.ecx = c.esp + 0x8u;  // 005C02DB lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C02E4);  // 005C02DF call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C02E4 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005C02EA mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005C02F0 push 0x00
    Push(c, 0x0u);  // 005C02F2 push 0x00
    c.ecx = c.esp + 0xCu;  // 005C02F4 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C02F8 push ecx
    Push(c, c.eax);  // 005C02F9 push eax
    W32(c.esp + 0x24u, 0x3u);  // 005C02FA mov dword ptr [esp+0x24], 0x03
    CallAt(c, R32(0x92220Cu), 0x005C0308);  // 005C0302 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C0308 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005C030B lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005C030F mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C0318);  // 005C0313 call 0x0011D640
    Push(c, 0x3F800000u);  // 005C0318 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005C0323);  // 005C031D call [0x00922230]
    { uint32_t ea = (uint32_t)(0x8090E4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C0323 fadd [0x008090E4]
    FstpF(c, c.esp);  // 005C0329 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005C0331);  // 005C032C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C0331 add esp, 0x04
    Push(c, 0x8089E8u);  // 005C0334 push 0x8089E8
    c.ecx = c.esp + 0x8u;  // 005C0339 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C0342);  // 005C033D call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C0342 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005C0348 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 005C034E push 0x00
    Push(c, 0x0u);  // 005C0350 push 0x00
    c.ecx = c.esp + 0xCu;  // 005C0352 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C0356 push ecx
    Push(c, c.eax);  // 005C0357 push eax
    W32(c.esp + 0x24u, 0x4u);  // 005C0358 mov dword ptr [esp+0x24], 0x04
    CallAt(c, R32(0x92220Cu), 0x005C0366);  // 005C0360 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C0366 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005C0369 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005C036D mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C0376);  // 005C0371 call 0x0011D640
    Push(c, 0x3F800000u);  // 005C0376 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005C0381);  // 005C037B call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C0381 fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005C0387 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005C038F);  // 005C038A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C038F add esp, 0x04
    Push(c, 0x809094u);  // 005C0392 push 0x809094
    c.ecx = c.esp + 0x8u;  // 005C0397 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C03A0);  // 005C039B call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C03A0 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005C03A6 mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005C03AC push 0x00
    Push(c, 0x0u);  // 005C03AE push 0x00
    c.ecx = c.esp + 0xCu;  // 005C03B0 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C03B4 push ecx
    Push(c, c.eax);  // 005C03B5 push eax
    W32(c.esp + 0x24u, 0x5u);  // 005C03B6 mov dword ptr [esp+0x24], 0x05
    CallAt(c, R32(0x92220Cu), 0x005C03C4);  // 005C03BE call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C03C4 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005C03C7 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005C03CB mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C03D4);  // 005C03CF call 0x0011D640
    Push(c, 0x3F800000u);  // 005C03D4 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005C03DF);  // 005C03D9 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x8090E4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C03DF fadd [0x008090E4]
    FstpF(c, c.esp);  // 005C03E5 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005C03ED);  // 005C03E8 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C03ED add esp, 0x04
    Push(c, 0x8089E8u);  // 005C03F0 push 0x8089E8
    c.ecx = c.esp + 0xCu;  // 005C03F5 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005C03FE);  // 005C03F9 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C03FE mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005C0404 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005C040A push 0x00
    Push(c, 0x0u);  // 005C040C push 0x00
    c.ecx = c.esp + 0x10u;  // 005C040E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005C0412 push ecx
    W32(c.esp + 0x20u, 0x6u);  // 005C0413 mov dword ptr [esp+0x20], 0x06
    Push(c, c.eax);  // 005C041B push eax
    CallAt(c, R32(0x92220Cu), 0x005C0422);  // 005C041C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C0422 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005C0425 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.esi);  // 005C0429 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C0432);  // 005C042D call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 005C0432 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 005C0436 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005C043D pop esi
    c.esp = c.esp + 0x14u;  // 005C043E add esp, 0x14
    return Ret(c);  // 005C0441 ret
}

// BroLvl_gela_Scr_StartThread_ent_GELA_4_Wait_5C9000 (005C9000): a piece of Scr_StartThread_ent_GELA_4 (+0x110); the texts entDukw_evnt01_C, artillery_water, vehicle_explode, movedone, gela_dukw_prop, pos_event01_dukwC; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, Scr_HashName, Scr_WaitFrames, ScrWait_NotifyName; the script interface's 0x922928, 0x92216C, 0x9221C4, 0x9221DC, 0x9221A4, 0x9225F0, 0x9225E4, 0x922B20, 0x922794, 0x922540; an SEH frame
void BroLvl_gela_Scr_StartThread_ent_GELA_4_Wait_5C9000(X86Context& c) {
    c.eax = R32(c.fs_base);  // 005C9000 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005C9006 push 0xFFFFFFFF
    Push(c, 0x34FAFFu);  // 005C9008 push 0x34FAFF
    Push(c, c.eax);  // 005C900D push eax
    c.eax = R32(c.esp + 0x14u);  // 005C900E mov eax, [esp+0x14]
    W32(c.fs_base, c.esp);  // 005C9012 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 005C9019 sub esp, 0x1C
    Push(c, c.ebx);  // 005C901C push ebx
    Push(c, c.esi);  // 005C901D push esi
    Push(c, c.edi);  // 005C901E push edi
    Push(c, c.eax);  // 005C901F push eax
    CallAt(c, 0x0011E4F0, 0x005C9025);  // 005C9020 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005C9025 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005C902A add esp, 0x04
    if (c.eax != 0) {  // 005C902F jz 0x005C9036
        c.eax = c.eax + 0x4u;  // 005C9031 add eax, 0x04
        goto loc_005C9038;  // 005C9034 jmp 0x005C9038
    }
    c.eax = 0u;  // 005C9036 xor eax, eax
loc_005C9038:
    c.esi = R32(c.eax);  // 005C9038 mov esi, [eax]
    Push(c, 0xCu);  // 005C903A push 0x0C
    CallAt(c, R32(0x922928u), 0x005C9042);  // 005C903C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005C9042 add esp, 0x04
    if (c.eax != 0) {  // 005C9047 jz 0x005C905B
        W32(c.eax, 0x7F5BA0u);  // 005C9049 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BE900u);  // 005C904F mov dword ptr [eax+0x04], 0x5BE900
        W32(c.eax + 0x8u, c.esi);  // 005C9056 mov [eax+0x08], esi
        goto loc_005C905D;  // 005C9059 jmp 0x005C905D
    }
    c.eax = 0u;  // 005C905B xor eax, eax
loc_005C905D:
    Push(c, 0x0u);  // 005C905D push 0x00
    Push(c, c.eax);  // 005C905F push eax
    Push(c, c.esi);  // 005C9060 push esi
    Push(c, 0x0u);  // 005C9061 push 0x00
    Push(c, 0x0u);  // 005C9063 push 0x00
    Push(c, 0x0u);  // 005C9065 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005C906D);  // 005C9067 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005C906D add esp, 0x18
    Push(c, 0x80A418u);  // 005C9070 push 0x80A418
    c.ecx = c.esp + 0x10u;  // 005C9075 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005C907E);  // 005C9079 call 0x0011EB50
    Push(c, 0x0u);  // 005C907E push 0x00
    Push(c, 0x0u);  // 005C9080 push 0x00
    Push(c, 0x0u);  // 005C9082 push 0x00
    c.ecx = c.esp + 0x18u;  // 005C9084 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 005C9088 push 0xD786B4C
    Push(c, c.ecx);  // 005C908D push ecx
    W32(c.esp + 0x44u, 0x0u);  // 005C908E mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x9221C4u), 0x005C909C);  // 005C9096 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 005C909C or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005C909F add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005C90A2 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 005C90A6 mov esi, eax
    W32(c.esp + 0x30u, c.edi);  // 005C90A8 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x005C90B1);  // 005C90AC call 0x0011D640
    Push(c, 0x7F7ABCu);  // 005C90B1 push 0x7F7ABC
    c.ecx = c.esp + 0x10u;  // 005C90B6 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005C90BF);  // 005C90BA call 0x0011EB50
    Push(c, 0x0u);  // 005C90BF push 0x00
    Push(c, 0x0u);  // 005C90C1 push 0x00
    Push(c, 0x0u);  // 005C90C3 push 0x00
    c.edx = c.esp + 0x18u;  // 005C90C5 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005C90C9 push edx
    Push(c, c.esi);  // 005C90CA push esi
    W32(c.esp + 0x44u, 0x1u);  // 005C90CB mov dword ptr [esp+0x44], 0x01
    CallAt(c, R32(0x9221DCu), 0x005C90D9);  // 005C90D3 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005C90D9 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005C90DC lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.edi);  // 005C90E0 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x005C90E9);  // 005C90E4 call 0x0011D640
    Push(c, 0x7F4E40u);  // 005C90E9 push 0x7F4E40
    c.ecx = c.esp + 0x10u;  // 005C90EE lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005C90F7);  // 005C90F2 call 0x0011EB50
    Push(c, 0x0u);  // 005C90F7 push 0x00
    Push(c, 0x0u);  // 005C90F9 push 0x00
    Push(c, 0x0u);  // 005C90FB push 0x00
    c.eax = c.esp + 0x18u;  // 005C90FD lea eax, [esp+0x18]
    Push(c, c.eax);  // 005C9101 push eax
    Push(c, c.esi);  // 005C9102 push esi
    W32(c.esp + 0x44u, 0x2u);  // 005C9103 mov dword ptr [esp+0x44], 0x02
    CallAt(c, R32(0x9221DCu), 0x005C9111);  // 005C910B call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005C9111 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005C9114 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.edi);  // 005C9118 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x005C9121);  // 005C911C call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 005C9121 lea ecx, [esp+0x0C]
    Push(c, 0x83AC7Cu);  // 005C9125 push 0x83AC7C
    Push(c, c.ecx);  // 005C912A push ecx
    CallAt(c, 0x0011D890, 0x005C9130);  // 005C912B call 0x0011D890
    c.eax = R32(c.eax);  // 005C9130 mov eax, [eax]
    Push(c, c.eax);  // 005C9132 push eax
    Push(c, c.esi);  // 005C9133 push esi
    CallAt(c, R32(0x9221A4u), 0x005C913A);  // 005C9134 call [0x009221A4]
    Push(c, 0x3829ABu);  // 005C913A push 0x3829AB
    Push(c, c.esi);  // 005C913F push esi
    CallAt(c, R32(0x9221A4u), 0x005C9146);  // 005C9140 call [0x009221A4]
    Push(c, 0x0u);  // 005C9146 push 0x00
    CallAt(c, 0x0011E540, 0x005C914D);  // 005C9148 call 0x0011E540
    c.esp = c.esp + 0x1Cu;  // 005C914D add esp, 0x1C
    Push(c, 0x808B8Cu);  // 005C9150 push 0x808B8C
    c.ecx = c.esp + 0x10u;  // 005C9155 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005C915E);  // 005C9159 call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 005C915E lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005C9162 push edx
    Push(c, c.esi);  // 005C9163 push esi
    W32(c.esp + 0x38u, 0x3u);  // 005C9164 mov dword ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9225F0u), 0x005C9172);  // 005C916C call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 005C9172 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 005C9175 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.edi);  // 005C9179 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x005C9182);  // 005C917D call 0x0011D640
    c.eax = R32(0x8C95F0u);  // 005C9182 mov eax, [0x008C95F0]
    c.ecx = R32(0x8C95FCu);  // 005C9187 mov ecx, [0x008C95FC]
    Push(c, 0x1u);  // 005C918D push 0x01
    Push(c, 0x3F800000u);  // 005C918F push 0x3F800000
    Push(c, 0x3F800000u);  // 005C9194 push 0x3F800000
    Push(c, 0x3F800000u);  // 005C9199 push 0x3F800000
    Push(c, c.eax);  // 005C919E push eax
    Push(c, c.ecx);  // 005C919F push ecx
    Push(c, 0xADC1542Du);  // 005C91A0 push 0xADC1542D
    Push(c, c.esi);  // 005C91A5 push esi
    CallAt(c, R32(0x9225E4u), 0x005C91AC);  // 005C91A6 call [0x009225E4]
    Push(c, 0x0u);  // 005C91AC push 0x00
    CallAt(c, 0x0011E540, 0x005C91B3);  // 005C91AE call 0x0011E540
    c.esp = c.esp + 0x24u;  // 005C91B3 add esp, 0x24
    Push(c, 0x80A404u);  // 005C91B6 push 0x80A404
    c.ecx = c.esp + 0x10u;  // 005C91BB lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005C91C4);  // 005C91BF call 0x0011EB50
    Push(c, 0x0u);  // 005C91C4 push 0x00
    Push(c, 0x0u);  // 005C91C6 push 0x00
    Push(c, 0x0u);  // 005C91C8 push 0x00
    c.edx = c.esp + 0x18u;  // 005C91CA lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 005C91CE push 0xD786B4C
    Push(c, c.edx);  // 005C91D3 push edx
    W32(c.esp + 0x44u, 0x4u);  // 005C91D4 mov dword ptr [esp+0x44], 0x04
    CallAt(c, R32(0x9221C4u), 0x005C91E2);  // 005C91DC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005C91E2 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005C91E5 lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 005C91E9 mov ebx, eax
    W32(c.esp + 0x30u, c.edi);  // 005C91EB mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x005C91F4);  // 005C91EF call 0x0011D640
    c.eax = c.esp + 0x1Cu;  // 005C91F4 lea eax, [esp+0x1C]
    Push(c, c.ebx);  // 005C91F8 push ebx
    Push(c, c.eax);  // 005C91F9 push eax
    CallAt(c, R32(0x922B20u), 0x005C9200);  // 005C91FA call [0x00922B20]
    c.ecx = R32(c.eax);  // 005C9200 mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 005C9202 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 005C9206 mov edx, [eax+0x04]
    Push(c, 0x0u);  // 005C9209 push 0x00
    Push(c, 0x0u);  // 005C920B push 0x00
    W32(c.esp + 0x24u, c.edx);  // 005C920D mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 005C9211 mov eax, [eax+0x08]
    Push(c, 0x41200000u);  // 005C9214 push 0x41200000
    c.ecx = c.esp + 0x24u;  // 005C9219 lea ecx, [esp+0x24]
    W32(c.esp + 0x2Cu, c.eax);  // 005C921D mov [esp+0x2C], eax
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 005C9221 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBE8u);  // 005C9227 subss xmm0, [0x0083EBE8]
    Push(c, c.ecx);  // 005C922F push ecx
    Push(c, c.esi);  // 005C9230 push esi
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005C9231 movss [esp+0x34], xmm0
    CallAt(c, R32(0x922794u), 0x005C923D);  // 005C9237 call [0x00922794]
    Push(c, 0x0u);  // 005C923D push 0x00
    CallAt(c, 0x0011E540, 0x005C9244);  // 005C923F call 0x0011E540
    c.esp = c.esp + 0x20u;  // 005C9244 add esp, 0x20
    Push(c, 0x83AC7Cu);  // 005C9247 push 0x83AC7C
    Push(c, c.ecx);  // 005C924C push ecx
    c.eax = c.esp;  // 005C924D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005C924F mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 005C9253 mov [eax], esi
    CallAt(c, 0x0011E750, 0x005C925A);  // 005C9255 call 0x0011E750
    Push(c, c.esi);  // 005C925A push esi
    CallAt(c, R32(0x922540u), 0x005C9261);  // 005C925B call [0x00922540]
    c.ecx = R32(c.esp + 0x34u);  // 005C9261 mov ecx, [esp+0x34]
    c.esp = c.esp + 0xCu;  // 005C9265 add esp, 0x0C
    c.edi = Pop(c);  // 005C9268 pop edi
    c.esi = Pop(c);  // 005C9269 pop esi
    W32(c.fs_base, c.ecx);  // 005C926A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005C9271 pop ebx
    c.esp = c.esp + 0x28u;  // 005C9272 add esp, 0x28
    return Ret(c);  // 005C9275 ret
}

// BroLvl_gela_Event3BunkerBPipeWall_RunOnLoop_5CDA60 (005CDA60): the texts gela_zone08, trig_evnt03_bunkerB_wall_pipe_check, axis, ent_evnt03_bunkerB_pipes_wall, ent_evnt03_bunkerB_pipes_wall_d; calls ScriptString_FromText, BroLvl_gela_WaitOnZone_WaitOnObject_5BD7B0, BroLvl_gela_WaitTriggerOff, ScriptString_Release, DynArray_Resize, Scr_Free; the script interface's 0x9223D0, 0x922210, 0x922928, 0x92216C, 0x9221C4, 0x922568, 0x922564, 0x922570; a loop; an SEH frame
void BroLvl_gela_Event3BunkerBPipeWall_RunOnLoop_5CDA60(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005CDA60 push 0xFFFFFFFF
    Push(c, 0x350013u);  // 005CDA62 push 0x350013
    c.eax = R32(c.fs_base);  // 005CDA67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005CDA6D push eax
    W32(c.fs_base, c.esp);  // 005CDA6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 005CDA75 sub esp, 0x14
    Push(c, c.ebx);  // 005CDA78 push ebx
    Push(c, c.ebp);  // 005CDA79 push ebp
    Push(c, c.esi);  // 005CDA7A push esi
    Push(c, c.edi);  // 005CDA7B push edi
    Push(c, c.ecx);  // 005CDA7C push ecx
    c.ecx = c.esp;  // 005CDA7D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005CDA7F mov [esp+0x18], esp
    Push(c, 0x808FC4u);  // 005CDA83 push 0x808FC4
    CallAt(c, 0x0011EB50, 0x005CDA8D);  // 005CDA88 call 0x0011EB50
    CallAt(c, 0x005BD7B0, 0x005CDA92);  // 005CDA8D call 0x005BD7B0
    c.ecx = c.esp;  // 005CDA92 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005CDA94 mov [esp+0x18], esp
    Push(c, 0x80ABACu);  // 005CDA98 push 0x80ABAC
    CallAt(c, 0x0011EB50, 0x005CDAA2);  // 005CDA9D call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005CDAA7);  // 005CDAA2 call 0x005BD600
    c.ebx = 0u;  // 005CDAA7 xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 005CDAA9 add esp, 0x04
    W32(c.esp + 0x18u, c.ebx);  // 005CDAAC mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 005CDAB0 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 005CDAB4 mov [esp+0x20], ebx
    Push(c, 0x83208Cu);  // 005CDAB8 push 0x83208C
    c.ecx = c.esp + 0x14u;  // 005CDABD lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.ebx);  // 005CDAC1 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x005CDACA);  // 005CDAC5 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 005CDACA lea eax, [esp+0x10]
    Push(c, c.eax);  // 005CDACE push eax
    c.ecx = c.esp + 0x1Cu;  // 005CDACF lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005CDAD3 push ecx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 005CDAD4 mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9223D0u), 0x005CDADF);  // 005CDAD9 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 005CDADF add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005CDAE2 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 005CDAE6 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x005CDAEF);  // 005CDAEA call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 005CDAEF mov ecx, [esp+0x20]
    c.eax = 0u;  // 005CDAF3 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005CDAF7 setnle al
    if (c.eax == c.ebx) goto loc_005CDBD5;  // 005CDAFC jz 0x005CDBD5
    c.ebp = 0u;  // 005CDB02 xor ebp, ebp
    c.esi = 0x1u;  // 005CDB04 mov esi, 0x01
    c.esp = c.esp;  // 005CDB09 lea esp, [esp]
loc_005CDB10:
    c.edi = c.esi - 0x1u;  // 005CDB10 lea edi, [esi-0x01]
    if (c.edi < c.ecx) {  // 005CDB15 jnb 0x005CDB20
        c.edx = R32(c.esp + 0x18u);  // 005CDB17 mov edx, [esp+0x18]
        c.eax = c.edx + c.ebp * 1;  // 005CDB1B lea eax, [edx+ebp*1]
        goto loc_005CDB35;  // 005CDB1E jmp 0x005CDB35
    }
    c.eax = c.esi + 0x3u;  // 005CDB20 lea eax, [esi+0x03]
    Push(c, c.eax);  // 005CDB23 push eax
    Push(c, c.esi);  // 005CDB24 push esi
    c.ecx = c.esp + 0x20u;  // 005CDB25 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005CDB2E);  // 005CDB29 call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 005CDB2E mov ecx, [esp+0x18]
    c.eax = c.ecx + c.ebp * 1;  // 005CDB32 lea eax, [ecx+ebp*1]
loc_005CDB35:
    c.eax = R32(c.eax);  // 005CDB35 mov eax, [eax]
    Push(c, c.eax);  // 005CDB37 push eax
    CallAt(c, R32(0x922210u), 0x005CDB3E);  // 005CDB38 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005CDB3E add esp, 0x04
    if (c.eax == 0) goto loc_005CDBB9;  // 005CDB43 jz 0x005CDBB9
    ua = c.edi; ub = R32(c.esp + 0x20u);
    LoadSS(c, 0, R32(0x83EBF8u));  // 005CDB49 movss xmm0, dword ptr [0x0083EBF8]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005CDB51 movss [esp+0x10], xmm0
    if (ua < ub) {  // 005CDB57 jnb 0x005CDB62
        c.edx = R32(c.esp + 0x18u);  // 005CDB59 mov edx, [esp+0x18]
        c.eax = c.edx + c.ebp * 1;  // 005CDB5D lea eax, [edx+ebp*1]
        goto loc_005CDB77;  // 005CDB60 jmp 0x005CDB77
    }
    c.eax = c.esi + 0x3u;  // 005CDB62 lea eax, [esi+0x03]
    Push(c, c.eax);  // 005CDB65 push eax
    Push(c, c.esi);  // 005CDB66 push esi
    c.ecx = c.esp + 0x20u;  // 005CDB67 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005CDB70);  // 005CDB6B call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 005CDB70 mov ecx, [esp+0x18]
    c.eax = c.ecx + c.ebp * 1;  // 005CDB74 lea eax, [ecx+ebp*1]
loc_005CDB77:
    c.edi = R32(c.eax);  // 005CDB77 mov edi, [eax]
    Push(c, 0x14u);  // 005CDB79 push 0x14
    CallAt(c, R32(0x922928u), 0x005CDB81);  // 005CDB7B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005CDB81 add esp, 0x04
    if (c.eax != c.ebx) {  // 005CDB86 jz 0x005CDBA8
        c.edx = R32(c.esp + 0x10u);  // 005CDB88 mov edx, [esp+0x10]
        W32(c.eax, 0x7F49ECu);  // 005CDB8C mov dword ptr [eax], 0x7F49EC
        W32(c.eax + 0x4u, 0x5C7CA0u);  // 005CDB92 mov dword ptr [eax+0x04], 0x5C7CA0
        W32(c.eax + 0x8u, c.edi);  // 005CDB99 mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x3u);  // 005CDB9C mov dword ptr [eax+0x0C], 0x03
        W32(c.eax + 0x10u, c.edx);  // 005CDBA3 mov [eax+0x10], edx
        goto loc_005CDBAA;  // 005CDBA6 jmp 0x005CDBAA
    }
    c.eax = 0u;  // 005CDBA8 xor eax, eax
loc_005CDBAA:
    Push(c, c.ebx);  // 005CDBAA push ebx
    Push(c, c.eax);  // 005CDBAB push eax
    Push(c, c.edi);  // 005CDBAC push edi
    Push(c, c.ebx);  // 005CDBAD push ebx
    Push(c, c.ebx);  // 005CDBAE push ebx
    Push(c, c.ebx);  // 005CDBAF push ebx
    CallAt(c, R32(0x92216Cu), 0x005CDBB6);  // 005CDBB0 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005CDBB6 add esp, 0x18
loc_005CDBB9:
    c.ecx = R32(c.esp + 0x20u);  // 005CDBB9 mov ecx, [esp+0x20]
    c.esi = c.esi + 1u;  // 005CDBBD inc esi
    c.edx = 0u;  // 005CDBBE xor edx, edx
    c.eax = c.esi - 0x1u;  // 005CDBC0 lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 005CDBC3 add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 005CDBC8 setl dl
    c.eax = c.edx;  // 005CDBCB mov eax, edx
    if (c.eax != c.ebx) goto loc_005CDB10;  // 005CDBCF jnz 0x005CDB10
loc_005CDBD5:
    Push(c, 0x80AB8Cu);  // 005CDBD5 push 0x80AB8C
    c.ecx = c.esp + 0x14u;  // 005CDBDA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CDBE3);  // 005CDBDE call 0x0011EB50
    Push(c, c.ebx);  // 005CDBE3 push ebx
    Push(c, c.ebx);  // 005CDBE4 push ebx
    Push(c, c.ebx);  // 005CDBE5 push ebx
    c.eax = c.esp + 0x1Cu;  // 005CDBE6 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005CDBEA push 0xD786B4C
    Push(c, c.eax);  // 005CDBEF push eax
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 005CDBF0 mov byte ptr [esp+0x40], 0x02
    CallAt(c, R32(0x9221C4u), 0x005CDBFB);  // 005CDBF5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005CDBFB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005CDBFE lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005CDC02 mov esi, eax
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 005CDC04 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x005CDC0D);  // 005CDC08 call 0x0011D640
    Push(c, 0x80AB6Cu);  // 005CDC0D push 0x80AB6C
    c.ecx = c.esp + 0x14u;  // 005CDC12 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CDC1B);  // 005CDC16 call 0x0011EB50
    Push(c, c.ebx);  // 005CDC1B push ebx
    Push(c, c.ebx);  // 005CDC1C push ebx
    Push(c, c.ebx);  // 005CDC1D push ebx
    c.ecx = c.esp + 0x1Cu;  // 005CDC1E lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005CDC22 push 0xD786B4C
    Push(c, c.ecx);  // 005CDC27 push ecx
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 005CDC28 mov byte ptr [esp+0x40], 0x03
    CallAt(c, R32(0x9221C4u), 0x005CDC33);  // 005CDC2D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005CDC33 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005CDC36 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005CDC3A mov edi, eax
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 005CDC3C mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x005CDC45);  // 005CDC40 call 0x0011D640
    Push(c, c.edi);  // 005CDC45 push edi
    CallAt(c, R32(0x922568u), 0x005CDC4C);  // 005CDC46 call [0x00922568]
    Push(c, c.esi);  // 005CDC4C push esi
    CallAt(c, R32(0x922564u), 0x005CDC53);  // 005CDC4D call [0x00922564]
    Push(c, c.esi);  // 005CDC53 push esi
    CallAt(c, R32(0x922570u), 0x005CDC5A);  // 005CDC54 call [0x00922570]
    Push(c, c.edi);  // 005CDC5A push edi
    CallAt(c, R32(0x922570u), 0x005CDC61);  // 005CDC5B call [0x00922570]
    c.eax = R32(c.esp + 0x28u);  // 005CDC61 mov eax, [esp+0x28]
    c.esp = c.esp + 0x10u;  // 005CDC65 add esp, 0x10
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 005CDC6A mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != ub) {  // 005CDC72 jz 0x005CDC7D
        Push(c, c.eax);  // 005CDC74 push eax
        CallAt(c, 0x002F5E10, 0x005CDC7A);  // 005CDC75 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005CDC7A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 005CDC7D mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 005CDC81 pop edi
    c.esi = Pop(c);  // 005CDC82 pop esi
    c.ebp = Pop(c);  // 005CDC83 pop ebp
    W32(c.fs_base, c.ecx);  // 005CDC84 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005CDC8B pop ebx
    c.esp = c.esp + 0x20u;  // 005CDC8C add esp, 0x20
    return Ret(c);  // 005CDC8F ret
}

// BroLvl_gela_Event6BunkerGate_RunOn_5DB820 (005DB820): the texts event6_gate_left, event6_gate_right, gela_zone08, event6_bunker_gate_position_checker; calls ScriptString_FromText, ScriptString_Release, DynArray_Resize, PtrVector_Assign_PROLOGUE_45C270, BroLvl_gela_PtrVector_Assign_PROLOGUE_45C270_Free_5D5690, Scr_Free; the script interface's 0x9221C4, 0x922494, 0x9224A8, 0x9227A8; an SEH frame
void BroLvl_gela_Event6BunkerGate_RunOn_5DB820(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005DB820 push 0xFFFFFFFF
    Push(c, 0x350FD6u);  // 005DB822 push 0x350FD6
    c.eax = R32(c.fs_base);  // 005DB827 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DB82D push eax
    W32(c.fs_base, c.esp);  // 005DB82E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 005DB835 sub esp, 0x20
    Push(c, c.ebx);  // 005DB838 push ebx
    Push(c, c.ebp);  // 005DB839 push ebp
    Push(c, c.esi);  // 005DB83A push esi
    Push(c, c.edi);  // 005DB83B push edi
    Push(c, 0x80C024u);  // 005DB83C push 0x80C024
    c.ecx = c.esp + 0x14u;  // 005DB841 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005DB84A);  // 005DB845 call 0x0011EB50
    c.edi = 0u;  // 005DB84A xor edi, edi
    Push(c, c.edi);  // 005DB84C push edi
    Push(c, c.edi);  // 005DB84D push edi
    Push(c, c.edi);  // 005DB84E push edi
    c.eax = c.esp + 0x1Cu;  // 005DB84F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005DB853 push 0xD786B4C
    Push(c, c.eax);  // 005DB858 push eax
    W32(c.esp + 0x4Cu, c.edi);  // 005DB859 mov [esp+0x4C], edi
    CallAt(c, R32(0x9221C4u), 0x005DB863);  // 005DB85D call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 005DB863 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005DB866 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005DB869 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 005DB86D mov ebp, eax
    W32(c.esp + 0x38u, c.esi);  // 005DB86F mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x005DB878);  // 005DB873 call 0x0011D640
    Push(c, 0x80C010u);  // 005DB878 push 0x80C010
    c.ecx = c.esp + 0x14u;  // 005DB87D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005DB886);  // 005DB881 call 0x0011EB50
    Push(c, c.edi);  // 005DB886 push edi
    Push(c, c.edi);  // 005DB887 push edi
    Push(c, c.edi);  // 005DB888 push edi
    c.ecx = c.esp + 0x1Cu;  // 005DB889 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005DB88D push 0xD786B4C
    Push(c, c.ecx);  // 005DB892 push ecx
    W32(c.esp + 0x4Cu, 0x1u);  // 005DB893 mov dword ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x9221C4u), 0x005DB8A1);  // 005DB89B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005DB8A1 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005DB8A4 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 005DB8A8 mov ebx, eax
    W32(c.esp + 0x38u, c.esi);  // 005DB8AA mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x005DB8B3);  // 005DB8AE call 0x0011D640
    Push(c, 0x808FC4u);  // 005DB8B3 push 0x808FC4
    c.ecx = c.esp + 0x14u;  // 005DB8B8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005DB8C1);  // 005DB8BC call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 005DB8C1 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005DB8C5 push edx
    W32(c.esp + 0x3Cu, 0x2u);  // 005DB8C6 mov dword ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x922494u), 0x005DB8D4);  // 005DB8CE call [0x00922494]
    Push(c, c.eax);  // 005DB8D4 push eax
    CallAt(c, R32(0x9224A8u), 0x005DB8DB);  // 005DB8D5 call [0x009224A8]
    c.esp = c.esp + 0x8u;  // 005DB8DB add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005DB8DE lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 005DB8E2 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x005DB8EB);  // 005DB8E6 call 0x0011D640
    W32(c.esp + 0x18u, c.edi);  // 005DB8EB mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 005DB8EF mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 005DB8F3 mov [esp+0x20], edi
    Push(c, 0x4u);  // 005DB8F7 push 0x04
    Push(c, 0x1u);  // 005DB8F9 push 0x01
    c.ecx = c.esp + 0x20u;  // 005DB8FB lea ecx, [esp+0x20]
    W32(c.esp + 0x40u, 0x3u);  // 005DB8FF mov dword ptr [esp+0x40], 0x03
    CallAt(c, 0x00015A90, 0x005DB90C);  // 005DB907 call 0x00015A90
    c.eax = R32(0x921EBCu);  // 005DB90C mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x864u);  // 005DB911 mov ecx, [eax+0x864]
    ua = R32(c.esp + 0x20u); ub = 0x1u;
    c.esi = R32(c.esp + 0x18u);  // 005DB91C mov esi, [esp+0x18]
    W32(c.esi, c.ecx);  // 005DB920 mov [esi], ecx
    if (ua <= ub) {  // 005DB922 jnbe 0x005DB935
        Push(c, 0x5u);  // 005DB924 push 0x05
        Push(c, 0x2u);  // 005DB926 push 0x02
        c.ecx = c.esp + 0x20u;  // 005DB928 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005DB931);  // 005DB92C call 0x00015A90
        c.esi = R32(c.esp + 0x18u);  // 005DB931 mov esi, [esp+0x18]
    }
    c.edx = R32(0x921EBCu);  // 005DB935 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x7F8u);  // 005DB93B mov eax, [edx+0x7F8]
    W32(c.esi + 0x4u, c.eax);  // 005DB941 mov [esi+0x04], eax
    if (R32(c.esp + 0x20u) <= 0x2u) {  // 005DB949 jnbe 0x005DB95C
        Push(c, 0x6u);  // 005DB94B push 0x06
        Push(c, 0x3u);  // 005DB94D push 0x03
        c.ecx = c.esp + 0x20u;  // 005DB94F lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005DB958);  // 005DB953 call 0x00015A90
        c.esi = R32(c.esp + 0x18u);  // 005DB958 mov esi, [esp+0x18]
    }
    c.ecx = R32(0x921EBCu);  // 005DB95C mov ecx, [0x00921EBC]
    ua = R32(c.esp + 0x20u); ub = 0x3u;
    c.edx = R32(c.ecx + 0x848u);  // 005DB967 mov edx, [ecx+0x848]
    W32(c.esi + 0x8u, c.edx);  // 005DB96D mov [esi+0x08], edx
    if (ua <= ub) {  // 005DB970 jnbe 0x005DB983
        Push(c, 0x7u);  // 005DB972 push 0x07
        Push(c, 0x4u);  // 005DB974 push 0x04
        c.ecx = c.esp + 0x20u;  // 005DB976 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005DB97F);  // 005DB97A call 0x00015A90
        c.esi = R32(c.esp + 0x18u);  // 005DB97F mov esi, [esp+0x18]
    }
    c.eax = R32(0x921EBCu);  // 005DB983 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x840u);  // 005DB988 mov ecx, [eax+0x840]
    ua = R32(c.esp + 0x20u); ub = 0x4u;
    W32(c.esi + 0xCu, c.ecx);  // 005DB993 mov [esi+0x0C], ecx
    if (ua <= ub) {  // 005DB996 jnbe 0x005DB9A9
        Push(c, 0x8u);  // 005DB998 push 0x08
        Push(c, 0x5u);  // 005DB99A push 0x05
        c.ecx = c.esp + 0x20u;  // 005DB99C lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005DB9A5);  // 005DB9A0 call 0x00015A90
        c.esi = R32(c.esp + 0x18u);  // 005DB9A5 mov esi, [esp+0x18]
    }
    c.edx = R32(0x921EBCu);  // 005DB9A9 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x88Cu);  // 005DB9AF mov eax, [edx+0x88C]
    c.esp = c.esp - 0xCu;  // 005DB9B5 sub esp, 0x0C
    c.ecx = c.esp;  // 005DB9B8 mov ecx, esp
    W32(c.esi + 0x10u, c.eax);  // 005DB9BA mov [esi+0x10], eax
    c.edx = c.esp + 0x24u;  // 005DB9BD lea edx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.esp);  // 005DB9C1 mov [esp+0x1C], esp
    Push(c, c.edx);  // 005DB9C5 push edx
    W32(c.ecx, c.edi);  // 005DB9C6 mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 005DB9C8 mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 005DB9CB mov [ecx+0x08], edi
    CallAt(c, 0x0045C270, 0x005DB9D3);  // 005DB9CE call 0x0045C270
    Push(c, c.ecx);  // 005DB9D3 push ecx
    c.ecx = c.esp;  // 005DB9D4 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005DB9D6 mov [esp+0x24], esp
    Push(c, 0x80BFECu);  // 005DB9DA push 0x80BFEC
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 005DB9DF mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011EB50, 0x005DB9E9);  // 005DB9E4 call 0x0011EB50
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 005DB9E9 mov byte ptr [esp+0x48], 0x03
    CallAt(c, 0x005D5690, 0x005DB9F3);  // 005DB9EE call 0x005D5690
    c.esp = c.esp + 0x10u;  // 005DB9F3 add esp, 0x10
    Push(c, 0x808FC4u);  // 005DB9F6 push 0x808FC4
    c.ecx = c.esp + 0x14u;  // 005DB9FB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005DBA04);  // 005DB9FF call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 005DBA04 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005DBA08 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 005DBA09 mov byte ptr [esp+0x3C], 0x05
    CallAt(c, R32(0x922494u), 0x005DBA14);  // 005DBA0E call [0x00922494]
    Push(c, c.eax);  // 005DBA14 push eax
    CallAt(c, R32(0x9224A8u), 0x005DBA1B);  // 005DBA15 call [0x009224A8]
    c.esp = c.esp + 0x8u;  // 005DBA1B add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005DBA1E lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 005DBA22 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x005DBA2C);  // 005DBA27 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 005DBA2C xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x7FCDC0u));  // 005DBA2F movss xmm1, dword ptr [0x007FCDC0]
    Push(c, 0x3E99999Au);  // 005DBA37 push 0x3E99999A
    Push(c, 0x3E99999Au);  // 005DBA3C push 0x3E99999A
    Push(c, 0x3F19999Au);  // 005DBA41 push 0x3F19999A
    c.ecx = c.esp + 0x30u;  // 005DBA46 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 005DBA4A push ecx
    Push(c, c.ebp);  // 005DBA4B push ebp
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005DBA4C movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 005DBA52 movss [esp+0x3C], xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005DBA58 movss [esp+0x40], xmm0
    CallAt(c, R32(0x9227A8u), 0x005DBA64);  // 005DBA5E call [0x009227A8]
    c.xmm[0] = X86Xmm{};  // 005DBA64 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EF10u));  // 005DBA67 movss xmm1, dword ptr [0x0083EF10]
    Push(c, 0x3E99999Au);  // 005DBA6F push 0x3E99999A
    Push(c, 0x3E99999Au);  // 005DBA74 push 0x3E99999A
    Push(c, 0x3F19999Au);  // 005DBA79 push 0x3F19999A
    c.edx = c.esp + 0x44u;  // 005DBA7E lea edx, [esp+0x44]
    Push(c, c.edx);  // 005DBA82 push edx
    Push(c, c.ebx);  // 005DBA83 push ebx
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005DBA84 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 005DBA8A movss [esp+0x50], xmm1
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005DBA90 movss [esp+0x54], xmm0
    CallAt(c, R32(0x9227A8u), 0x005DBA9C);  // 005DBA96 call [0x009227A8]
    c.esp = c.esp + 0x28u;  // 005DBA9C add esp, 0x28
    ua = c.esi; ub = c.edi;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005DBAA1 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 005DBAA9 jz 0x005DBAB4
        Push(c, c.esi);  // 005DBAAB push esi
        CallAt(c, 0x002F5E10, 0x005DBAB1);  // 005DBAAC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005DBAB1 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 005DBAB4 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 005DBAB8 pop edi
    c.esi = Pop(c);  // 005DBAB9 pop esi
    c.ebp = Pop(c);  // 005DBABA pop ebp
    W32(c.fs_base, c.ecx);  // 005DBABB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005DBAC2 pop ebx
    c.esp = c.esp + 0x2Cu;  // 005DBAC3 add esp, 0x2C
    return Ret(c);  // 005DBAC6 ret
}

// BroLvl_gela_Event8Tunnel_Wait_5DC2C0 (005DC2C0): the texts trig_evnt08_tunnel, event8_salad2, 840, trig_evnt08_kchecktunnel, 850; calls ScriptString_FromText, BroLvl_gela_WaitTriggerOff, ScriptString_Release, BroLvl_gela_SetFriendlyChain, Scr_Wait, BroLvl_gela_DelayedTriggerOff_Wait_5C30F0; the script interface's 0x9221C4, 0x922928, 0x92216C, 0x922188, 0x922B20, 0x922794, 0x922574; an SEH frame
void BroLvl_gela_Event8Tunnel_Wait_5DC2C0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005DC2C0 push 0xFFFFFFFF
    Push(c, 0x35108Eu);  // 005DC2C2 push 0x35108E
    c.eax = R32(c.fs_base);  // 005DC2C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DC2CD push eax
    W32(c.fs_base, c.esp);  // 005DC2CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 005DC2D5 sub esp, 0x28
    Push(c, c.esi);  // 005DC2D8 push esi
    Push(c, c.ecx);  // 005DC2D9 push ecx
    c.ecx = c.esp;  // 005DC2DA mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005DC2DC mov [esp+0x08], esp
    Push(c, 0x80C09Cu);  // 005DC2E0 push 0x80C09C
    CallAt(c, 0x0011EB50, 0x005DC2EA);  // 005DC2E5 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005DC2EF);  // 005DC2EA call 0x005BD600
    c.eax = R32(0x921EBCu);  // 005DC2EF mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005DC2F4 add esp, 0x04
    Push(c, 0x80C08Cu);  // 005DC2F7 push 0x80C08C
    c.ecx = c.esp + 0x8u;  // 005DC2FC lea ecx, [esp+0x08]
    W8(c.eax + 0x89Cu, uint8_t(0x0u));  // 005DC300 mov byte ptr [eax+0x89C], 0x00
    CallAt(c, 0x0011EB50, 0x005DC30C);  // 005DC307 call 0x0011EB50
    Push(c, 0x0u);  // 005DC30C push 0x00
    Push(c, 0x0u);  // 005DC30E push 0x00
    Push(c, 0x0u);  // 005DC310 push 0x00
    c.ecx = c.esp + 0x10u;  // 005DC312 lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 005DC316 push 0xD786B4C
    Push(c, c.ecx);  // 005DC31B push ecx
    W32(c.esp + 0x48u, 0x0u);  // 005DC31C mov dword ptr [esp+0x48], 0x00
    CallAt(c, R32(0x9221C4u), 0x005DC32A);  // 005DC324 call [0x009221C4]
    c.edx = R32(0x921EBCu);  // 005DC32A mov edx, [0x00921EBC]
    c.esp = c.esp + 0x14u;  // 005DC330 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 005DC333 lea ecx, [esp+0x04]
    W32(c.edx + 0x8CCu, c.eax);  // 005DC337 mov [edx+0x8CC], eax
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 005DC33D mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005DC34A);  // 005DC345 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005DC34A mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005DC351 jz 0x005DC358
        c.eax = c.eax + 0x4u;  // 005DC353 add eax, 0x04
        goto loc_005DC35A;  // 005DC356 jmp 0x005DC35A
    }
    c.eax = 0u;  // 005DC358 xor eax, eax
loc_005DC35A:
    c.esi = R32(c.eax);  // 005DC35A mov esi, [eax]
    Push(c, 0xCu);  // 005DC35C push 0x0C
    CallAt(c, R32(0x922928u), 0x005DC364);  // 005DC35E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DC364 add esp, 0x04
    if (c.eax != 0) {  // 005DC369 jz 0x005DC37D
        W32(c.eax, 0x7F5BA0u);  // 005DC36B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D1940u);  // 005DC371 mov dword ptr [eax+0x04], 0x5D1940
        W32(c.eax + 0x8u, c.esi);  // 005DC378 mov [eax+0x08], esi
        goto loc_005DC37F;  // 005DC37B jmp 0x005DC37F
    }
    c.eax = 0u;  // 005DC37D xor eax, eax
loc_005DC37F:
    Push(c, 0x0u);  // 005DC37F push 0x00
    Push(c, c.eax);  // 005DC381 push eax
    Push(c, c.esi);  // 005DC382 push esi
    Push(c, 0x0u);  // 005DC383 push 0x00
    Push(c, 0x0u);  // 005DC385 push 0x00
    Push(c, 0x0u);  // 005DC387 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DC38F);  // 005DC389 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005DC38F mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005DC394 add esp, 0x18
    if (c.eax != 0) {  // 005DC399 jz 0x005DC3A0
        c.eax = c.eax + 0x4u;  // 005DC39B add eax, 0x04
        goto loc_005DC3A2;  // 005DC39E jmp 0x005DC3A2
    }
    c.eax = 0u;  // 005DC3A0 xor eax, eax
loc_005DC3A2:
    c.esi = R32(c.eax);  // 005DC3A2 mov esi, [eax]
    Push(c, 0xCu);  // 005DC3A4 push 0x0C
    CallAt(c, R32(0x922928u), 0x005DC3AC);  // 005DC3A6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DC3AC add esp, 0x04
    if (c.eax != 0) {  // 005DC3B1 jz 0x005DC3C5
        W32(c.eax, 0x7F5BA0u);  // 005DC3B3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C14E0u);  // 005DC3B9 mov dword ptr [eax+0x04], 0x5C14E0
        W32(c.eax + 0x8u, c.esi);  // 005DC3C0 mov [eax+0x08], esi
        goto loc_005DC3C7;  // 005DC3C3 jmp 0x005DC3C7
    }
    c.eax = 0u;  // 005DC3C5 xor eax, eax
loc_005DC3C7:
    Push(c, 0x0u);  // 005DC3C7 push 0x00
    Push(c, c.eax);  // 005DC3C9 push eax
    Push(c, c.esi);  // 005DC3CA push esi
    Push(c, 0x0u);  // 005DC3CB push 0x00
    Push(c, 0x0u);  // 005DC3CD push 0x00
    Push(c, 0x0u);  // 005DC3CF push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DC3D7);  // 005DC3D1 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005DC3D7 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005DC3DC add esp, 0x18
    if (c.eax != 0) {  // 005DC3E1 jz 0x005DC3E8
        c.eax = c.eax + 0x4u;  // 005DC3E3 add eax, 0x04
        goto loc_005DC3EA;  // 005DC3E6 jmp 0x005DC3EA
    }
    c.eax = 0u;  // 005DC3E8 xor eax, eax
loc_005DC3EA:
    c.eax = R32(c.eax);  // 005DC3EA mov eax, [eax]
    Push(c, 0xA93EF4D9u);  // 005DC3EC push 0xA93EF4D9
    Push(c, c.eax);  // 005DC3F1 push eax
    CallAt(c, R32(0x922188u), 0x005DC3F8);  // 005DC3F2 call [0x00922188]
    c.esp = c.esp + 0x4u;  // 005DC3F8 add esp, 0x04
    c.ecx = c.esp;  // 005DC3FB mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005DC3FD mov [esp+0x08], esp
    Push(c, 0x80C088u);  // 005DC401 push 0x80C088
    CallAt(c, 0x0011EB50, 0x005DC40B);  // 005DC406 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005DC410);  // 005DC40B call 0x005BD570
    Push(c, 0x4121999Au);  // 005DC410 push 0x4121999A
    CallAt(c, 0x0011E4F0, 0x005DC41A);  // 005DC415 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005DC41A add esp, 0x04
    c.ecx = c.esp;  // 005DC41D mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005DC41F mov [esp+0x08], esp
    Push(c, 0x80C06Cu);  // 005DC423 push 0x80C06C
    CallAt(c, 0x0011EB50, 0x005DC42D);  // 005DC428 call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005DC432);  // 005DC42D call 0x005C30F0
    c.eax = R32(0x921EBCu);  // 005DC432 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8CCu);  // 005DC437 mov ecx, [eax+0x8CC]
    Push(c, c.ecx);  // 005DC43D push ecx
    c.edx = c.esp + 0x28u;  // 005DC43E lea edx, [esp+0x28]
    Push(c, c.edx);  // 005DC442 push edx
    CallAt(c, R32(0x922B20u), 0x005DC449);  // 005DC443 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005DC449 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005DC44B mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005DC44E mov eax, [eax+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 005DC451 mov [esp+0x14], ecx
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 005DC455 movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005DC45B movss [esp+0x20], xmm0
    Push(c, 0x0u);  // 005DC461 push 0x00
    W32(c.esp + 0x1Cu, c.edx);  // 005DC463 mov [esp+0x1C], edx
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 005DC467 movss xmm0, dword ptr [esp+0x1C]
    c.edx = R32(0x921EBCu);  // 005DC46D mov edx, [0x00921EBC]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005DC473 movss [esp+0x28], xmm0
    W32(c.esp + 0x20u, c.eax);  // 005DC479 mov [esp+0x20], eax
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 005DC47D movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EC28u);  // 005DC483 subss xmm0, [0x0083EC28]
    Push(c, 0x0u);  // 005DC48B push 0x00
    Push(c, 0x3A83126Fu);  // 005DC48D push 0x3A83126F
    c.ecx = c.esp + 0x2Cu;  // 005DC492 lea ecx, [esp+0x2C]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005DC496 movss [esp+0x34], xmm0
    c.eax = R32(c.edx + 0x8CCu);  // 005DC49C mov eax, [edx+0x8CC]
    Push(c, c.ecx);  // 005DC4A2 push ecx
    Push(c, c.eax);  // 005DC4A3 push eax
    CallAt(c, R32(0x922794u), 0x005DC4AA);  // 005DC4A4 call [0x00922794]
    c.ecx = R32(0x921EBCu);  // 005DC4AA mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x8CCu);  // 005DC4B0 mov edx, [ecx+0x8CC]
    Push(c, c.edx);  // 005DC4B6 push edx
    CallAt(c, R32(0x922574u), 0x005DC4BD);  // 005DC4B7 call [0x00922574]
    c.esp = c.esp + 0x20u;  // 005DC4BD add esp, 0x20
    c.ecx = c.esp;  // 005DC4C0 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005DC4C2 mov [esp+0x08], esp
    Push(c, 0x809384u);  // 005DC4C6 push 0x809384
    CallAt(c, 0x0011EB50, 0x005DC4D0);  // 005DC4CB call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005DC4D5);  // 005DC4D0 call 0x005BD570
    c.ecx = R32(c.esp + 0x30u);  // 005DC4D5 mov ecx, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 005DC4D9 add esp, 0x04
    W32(c.fs_base, c.ecx);  // 005DC4DC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005DC4E3 pop esi
    c.esp = c.esp + 0x34u;  // 005DC4E4 add esp, 0x34
    return Ret(c);  // 005DC4E7 ret
}

// BroLvl_gela_WaitLoop_5DD460 (005DD460): calls ScrField_tank_firing_IsDefined_GELA, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_Wait, ScrField_tank_targets_IsDefined_GELA, ScriptKeyTable_GetArray, IntArray_SwapPairs, DynArray_Resize, BroLvl_gela_TankTurretFire; the script interface's 0x922188; a loop; no return of its own (runs on or jumps on)
void BroLvl_gela_WaitLoop_5DD460(X86Context& c) {
    Push(c, c.ebx);  // 005DD460 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 005DD461 mov ebx, [esp+0x08]
    Push(c, c.ebp);  // 005DD465 push ebp
    Push(c, c.esi);  // 005DD466 push esi
    Push(c, c.edi);  // 005DD467 push edi
    Push(c, 0x6730AE8u);  // 005DD468 push 0x6730AE8
    Push(c, c.ebx);  // 005DD46D push ebx
    CallAt(c, R32(0x922188u), 0x005DD474);  // 005DD46E call [0x00922188]
    Push(c, 0x318562C7u);  // 005DD474 push 0x318562C7
    Push(c, c.ebx);  // 005DD479 push ebx
    CallAt(c, R32(0x922188u), 0x005DD480);  // 005DD47A call [0x00922188]
    c.esp = c.esp + 0xCu;  // 005DD480 add esp, 0x0C
    c.eax = c.esp;  // 005DD483 mov eax, esp
    c.esi = c.esp + 0x18u;  // 005DD485 lea esi, [esp+0x18]
    W32(c.eax, c.ebx);  // 005DD489 mov [eax], ebx
    CallAt(c, 0x005C2900, 0x005DD490);  // 005DD48B call 0x005C2900
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 005DD490 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 005DD492 add esp, 0x04
    if ((c.eax & 0xFF) == 0) {  // 005DD497 jnz 0x005DD4D5
        Push(c, c.ebx);  // 005DD499 push ebx
        CallAt(c, 0x0011DB20, 0x005DD49F);  // 005DD49A call 0x0011DB20
        c.esi = c.eax;  // 005DD49F mov esi, eax
        c.esp = c.esp + 0x4u;  // 005DD4A1 add esp, 0x04
        if (c.esi == 0) {  // 005DD4A6 jnz 0x005DD4AD
            c.esi = 0x922E94u;  // 005DD4A8 mov esi, 0x922E94
        }
        Push(c, 0xB74E4E8u);  // 005DD4AD push 0xB74E4E8
        c.ecx = c.esi;  // 005DD4B2 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x005DD4B9);  // 005DD4B4 call 0x0011DB70
        if (c.eax == 0) {  // 005DD4BB jnz 0x005DD4CF
            c.eax = R32(0x922EC0u);  // 005DD4BD mov eax, [0x00922EC0]
            Push(c, c.eax);  // 005DD4C2 push eax
            Push(c, 0xB74E4E8u);  // 005DD4C3 push 0xB74E4E8
            c.ecx = c.esi;  // 005DD4C8 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x005DD4CF);  // 005DD4CA call 0x0011EA10
        }
        W32(c.eax, 0x1u);  // 005DD4CF mov dword ptr [eax], 0x01
    }
    c.ebp = R32(c.esp + 0x1Cu);  // 005DD4D5 mov ebp, [esp+0x1C]
    c.esp = c.esp;  // 005DD4D9 lea esp, [esp]
loc_005DD4E0:
    Push(c, c.ebx);  // 005DD4E0 push ebx
    CallAt(c, 0x0011DB20, 0x005DD4E6);  // 005DD4E1 call 0x0011DB20
    c.esi = c.eax;  // 005DD4E6 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005DD4E8 add esp, 0x04
    if (c.esi == 0) {  // 005DD4ED jnz 0x005DD4F4
        c.esi = 0x922E94u;  // 005DD4EF mov esi, 0x922E94
    }
    Push(c, 0xB74E4E8u);  // 005DD4F4 push 0xB74E4E8
    c.ecx = c.esi;  // 005DD4F9 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005DD500);  // 005DD4FB call 0x0011DB70
    if (c.eax == 0) {  // 005DD502 jnz 0x005DD516
        c.eax = R32(0x922EC0u);  // 005DD504 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005DD509 push eax
        Push(c, 0xB74E4E8u);  // 005DD50A push 0xB74E4E8
        c.ecx = c.esi;  // 005DD50F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005DD516);  // 005DD511 call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) {  // 005DD519 jnz 0x005DD52A
        Push(c, 0x3E800000u);  // 005DD51B push 0x3E800000
        CallAt(c, 0x0011E4F0, 0x005DD525);  // 005DD520 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 005DD525 add esp, 0x04
        goto loc_005DD4E0;  // 005DD528 jmp 0x005DD4E0
    }
    Push(c, c.ecx);  // 005DD52A push ecx
    c.eax = c.esp;  // 005DD52B mov eax, esp
    c.esi = c.esp + 0x18u;  // 005DD52D lea esi, [esp+0x18]
    W32(c.eax, c.ebx);  // 005DD531 mov [eax], ebx
    CallAt(c, 0x005D54C0, 0x005DD538);  // 005DD533 call 0x005D54C0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005DD538 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 005DD53A add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 005DD53F jz 0x005DD55F
        Push(c, c.ebx);  // 005DD541 push ebx
        CallAt(c, 0x0011DB20, 0x005DD547);  // 005DD542 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 005DD547 add esp, 0x04
        if (c.eax == 0) {  // 005DD54C jnz 0x005DD553
            c.eax = 0x922E94u;  // 005DD54E mov eax, 0x922E94
        }
        Push(c, 0xFE9BB316u);  // 005DD553 push 0xFE9BB316
        c.ecx = c.eax;  // 005DD558 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x005DD55F);  // 005DD55A call 0x0045CD50
    }
    Push(c, c.ebx);  // 005DD55F push ebx
    CallAt(c, 0x0011DB20, 0x005DD565);  // 005DD560 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005DD565 add esp, 0x04
    if (c.eax == 0) {  // 005DD56A jnz 0x005DD571
        c.eax = 0x922E94u;  // 005DD56C mov eax, 0x922E94
    }
    Push(c, 0xFE9BB316u);  // 005DD571 push 0xFE9BB316
    c.ecx = c.eax;  // 005DD576 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x005DD57D);  // 005DD578 call 0x0045CD50
    Push(c, c.eax);  // 005DD57D push eax
    CallAt(c, 0x001A95E0, 0x005DD583);  // 005DD57E call 0x001A95E0
    c.esp = c.esp + 0x4u;  // 005DD583 add esp, 0x04
    c.edi = 0u;  // 005DD586 xor edi, edi
loc_005DD588:
    Push(c, c.ebx);  // 005DD588 push ebx
    CallAt(c, 0x0011DB20, 0x005DD58E);  // 005DD589 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005DD58E add esp, 0x04
    if (c.eax == 0) {  // 005DD593 jnz 0x005DD59A
        c.eax = 0x922E94u;  // 005DD595 mov eax, 0x922E94
    }
    Push(c, 0xFE9BB316u);  // 005DD59A push 0xFE9BB316
    c.ecx = c.eax;  // 005DD59F mov ecx, eax
    CallAt(c, 0x0045CD50, 0x005DD5A6);  // 005DD5A1 call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 005DD5A6 mov eax, [eax+0x08]
    c.ecx = 0u;  // 005DD5A9 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 005DD5AD setl cl
    c.eax = c.ecx;  // 005DD5B0 mov eax, ecx
    if (c.eax == 0) goto loc_005DD4E0;  // 005DD5B4 jz 0x005DD4E0
    Push(c, c.ebx);  // 005DD5BA push ebx
    CallAt(c, 0x0011DB20, 0x005DD5C0);  // 005DD5BB call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005DD5C0 add esp, 0x04
    if (c.eax == 0) {  // 005DD5C5 jnz 0x005DD5CC
        c.eax = 0x922E94u;  // 005DD5C7 mov eax, 0x922E94
    }
    Push(c, 0xFE9BB316u);  // 005DD5CC push 0xFE9BB316
    c.ecx = c.eax;  // 005DD5D1 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x005DD5D8);  // 005DD5D3 call 0x0045CD50
    c.esi = c.eax;  // 005DD5D8 mov esi, eax
    if (c.edi >= R32(c.esi + 0x8u)) {  // 005DD5DD jb 0x005DD5EE
        c.eax = c.edi + 0x1u;  // 005DD5DF lea eax, [edi+0x01]
        c.ecx = c.eax + 0x3u;  // 005DD5E2 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 005DD5E5 push ecx
        Push(c, c.eax);  // 005DD5E6 push eax
        c.ecx = c.esi;  // 005DD5E7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005DD5EE);  // 005DD5E9 call 0x00015A90
    }
    LoadSS(c, 0, R32(0x922EACu));  // 005DD5EE movss xmm0, dword ptr [0x00922EAC]
    c.edx = R32(c.esi);  // 005DD5F6 mov edx, [esi]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005DD5F8 movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 005DD5FE mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005DD602 push ecx
    c.eax = c.edx + c.edi * 4;  // 005DD603 lea eax, [edx+edi*4]
    c.edx = R32(c.esp + 0x1Cu);  // 005DD606 mov edx, [esp+0x1C]
    c.eax = R32(c.eax);  // 005DD60A mov eax, [eax]
    Push(c, c.ebp);  // 005DD60C push ebp
    Push(c, c.edx);  // 005DD60D push edx
    Push(c, c.ecx);  // 005DD60E push ecx
    c.ecx = c.esp;  // 005DD60F mov ecx, esp
    W32(c.ecx, c.eax);  // 005DD611 mov [ecx], eax
    Push(c, c.ecx);  // 005DD613 push ecx
    c.eax = c.esp;  // 005DD614 mov eax, esp
    W32(c.eax, c.ebx);  // 005DD616 mov [eax], ebx
    CallAt(c, 0x005C1EC0, 0x005DD61D);  // 005DD618 call 0x005C1EC0
    c.esp = c.esp + 0x14u;  // 005DD61D add esp, 0x14
loc_005DD620:
    Push(c, c.ebx);  // 005DD620 push ebx
    CallAt(c, 0x0011DB20, 0x005DD626);  // 005DD621 call 0x0011DB20
    c.esi = c.eax;  // 005DD626 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005DD628 add esp, 0x04
    if (c.esi == 0) {  // 005DD62D jnz 0x005DD634
        c.esi = 0x922E94u;  // 005DD62F mov esi, 0x922E94
    }
    Push(c, 0xB74E4E8u);  // 005DD634 push 0xB74E4E8
    c.ecx = c.esi;  // 005DD639 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005DD640);  // 005DD63B call 0x0011DB70
    if (c.eax == 0) {  // 005DD642 jnz 0x005DD656
        c.eax = R32(0x922EC0u);  // 005DD644 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005DD649 push eax
        Push(c, 0xB74E4E8u);  // 005DD64A push 0xB74E4E8
        c.ecx = c.esi;  // 005DD64F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005DD656);  // 005DD651 call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) {  // 005DD659 jnz 0x005DD66A
        Push(c, 0x3E800000u);  // 005DD65B push 0x3E800000
        CallAt(c, 0x0011E4F0, 0x005DD665);  // 005DD660 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 005DD665 add esp, 0x04
        goto loc_005DD620;  // 005DD668 jmp 0x005DD620
    }
    c.edi = c.edi + 1u;  // 005DD66A inc edi
    goto loc_005DD588;  // 005DD66B jmp 0x005DD588
}

// BroLvl_gela_Event11Halftrack_WaitFrames_5E13F0 (005E13F0): the texts gela_dyn_vehicles3, Halftrack, event11_italy_h1, v_hanomag, ev11_hanomag_spawner, targetname, event11_halftrack_path1; calls ScriptString_FromText, BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800, ScriptString_Release, Scr_StartThread_ent_str_PROLOGUE, Scr_WaitFrames, Scr_Wait; the script interface's 0x9222FC, 0x922B94, 0x922928, 0x92216C, 0x9221D0, 0x92287C, 0x922890, 0x922880, 0x922570; an SEH frame
void BroLvl_gela_Event11Halftrack_WaitFrames_5E13F0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005E13F0 push 0xFFFFFFFF
    Push(c, 0x35153Bu);  // 005E13F2 push 0x35153B
    c.eax = R32(c.fs_base);  // 005E13F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E13FD push eax
    W32(c.fs_base, c.esp);  // 005E13FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 005E1405 sub esp, 0x30
    Push(c, c.esi);  // 005E1408 push esi
    Push(c, c.ecx);  // 005E1409 push ecx
    c.ecx = c.esp;  // 005E140A mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005E140C mov [esp+0x1C], esp
    Push(c, 0x80B56Cu);  // 005E1410 push 0x80B56C
    CallAt(c, 0x0011EB50, 0x005E141A);  // 005E1415 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005E141F);  // 005E141A call 0x005BD800
    c.esp = c.esp + 0x4u;  // 005E141F add esp, 0x04
    Push(c, 0x80C828u);  // 005E1422 push 0x80C828
    c.ecx = c.esp + 0x10u;  // 005E1427 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005E142B mov esi, eax
    CallAt(c, 0x0011EB50, 0x005E1432);  // 005E142D call 0x0011EB50
    Push(c, 0x80C814u);  // 005E1432 push 0x80C814
    c.ecx = c.esp + 0xCu;  // 005E1437 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, 0x0u);  // 005E143B mov dword ptr [esp+0x40], 0x00
    CallAt(c, 0x0011EB50, 0x005E1448);  // 005E1443 call 0x0011EB50
    Push(c, 0x80C808u);  // 005E1448 push 0x80C808
    c.ecx = c.esp + 0x8u;  // 005E144D lea ecx, [esp+0x08]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 005E1451 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011EB50, 0x005E145B);  // 005E1456 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005E145B xorps xmm0, xmm0
    Push(c, c.esi);  // 005E145E push esi
    c.eax = c.esp + 0x20u;  // 005E145F lea eax, [esp+0x20]
    Push(c, c.eax);  // 005E1463 push eax
    c.ecx = c.esp + 0x30u;  // 005E1464 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 005E1468 push ecx
    c.edx = c.esp + 0x18u;  // 005E1469 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005E146D push edx
    c.eax = c.esp + 0x18u;  // 005E146E lea eax, [esp+0x18]
    Push(c, c.eax);  // 005E1472 push eax
    c.ecx = c.esp + 0x18u;  // 005E1473 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005E1477 push ecx
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 005E1478 mov byte ptr [esp+0x54], 0x02
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005E147D movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005E1483 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005E1489 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005E148F movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005E1495 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005E149B movss [esp+0x48], xmm0
    CallAt(c, R32(0x9222FCu), 0x005E14A7);  // 005E14A1 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 005E14A7 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 005E14AA lea ecx, [esp+0x04]
    c.esi = c.eax;  // 005E14AE mov esi, eax
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 005E14B0 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x005E14BA);  // 005E14B5 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 005E14BA lea ecx, [esp+0x08]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 005E14BE mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x005E14C8);  // 005E14C3 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 005E14C8 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 005E14CC mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005E14D9);  // 005E14D4 call 0x0011D640
    Push(c, 0x5DCu);  // 005E14D9 push 0x5DC
    Push(c, c.esi);  // 005E14DE push esi
    CallAt(c, R32(0x922B94u), 0x005E14E5);  // 005E14DF call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 005E14E5 add esp, 0x08
    Push(c, 0x80C7F0u);  // 005E14E8 push 0x80C7F0
    c.ecx = c.esp + 0x10u;  // 005E14ED lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005E14F6);  // 005E14F1 call 0x0011EB50
    Push(c, c.eax);  // 005E14F6 push eax
    Push(c, c.ecx);  // 005E14F7 push ecx
    c.eax = c.esp;  // 005E14F8 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005E14FA mov [esp+0x10], esp
    Push(c, 0x5DCAE0u);  // 005E14FE push 0x5DCAE0
    Push(c, 0x0u);  // 005E1503 push 0x00
    Push(c, 0x0u);  // 005E1505 push 0x00
    Push(c, 0x0u);  // 005E1507 push 0x00
    Push(c, 0x0u);  // 005E1509 push 0x00
    W32(c.esp + 0x58u, 0x3u);  // 005E150B mov dword ptr [esp+0x58], 0x03
    W32(c.eax, c.esi);  // 005E1513 mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x005E151A);  // 005E1515 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 005E151A add esp, 0x1C
    c.ecx = c.esp + 0xCu;  // 005E151D lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 005E1521 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005E152E);  // 005E1529 call 0x0011D640
    Push(c, 0x3u);  // 005E152E push 0x03
    CallAt(c, 0x0011E540, 0x005E1535);  // 005E1530 call 0x0011E540
    Push(c, 0x10u);  // 005E1535 push 0x10
    CallAt(c, R32(0x922928u), 0x005E153D);  // 005E1537 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 005E153D add esp, 0x08
    if (c.eax != 0) {  // 005E1542 jz 0x005E155D
        W32(c.eax, 0x7F4A1Cu);  // 005E1544 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x5BA7C0u);  // 005E154A mov dword ptr [eax+0x04], 0x5BA7C0
        W32(c.eax + 0x8u, c.esi);  // 005E1551 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x2u);  // 005E1554 mov dword ptr [eax+0x0C], 0x02
        goto loc_005E155F;  // 005E155B jmp 0x005E155F
    }
    c.eax = 0u;  // 005E155D xor eax, eax
loc_005E155F:
    Push(c, 0x0u);  // 005E155F push 0x00
    Push(c, c.eax);  // 005E1561 push eax
    Push(c, c.esi);  // 005E1562 push esi
    Push(c, 0x0u);  // 005E1563 push 0x00
    Push(c, 0x0u);  // 005E1565 push 0x00
    Push(c, 0x0u);  // 005E1567 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E156F);  // 005E1569 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005E156F add esp, 0x18
    Push(c, 0x82DDA8u);  // 005E1572 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005E1577 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005E1580);  // 005E157B call 0x0011EB50
    Push(c, 0x80C7D8u);  // 005E1580 push 0x80C7D8
    c.ecx = c.esp + 0x14u;  // 005E1585 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, 0x4u);  // 005E1589 mov dword ptr [esp+0x40], 0x04
    CallAt(c, 0x0011EB50, 0x005E1596);  // 005E1591 call 0x0011EB50
    Push(c, 0x0u);  // 005E1596 push 0x00
    Push(c, 0x0u);  // 005E1598 push 0x00
    c.edx = c.esp + 0x1Cu;  // 005E159A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005E159E push edx
    c.eax = c.esp + 0x1Cu;  // 005E159F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005E15A3 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 005E15A4 mov byte ptr [esp+0x4C], 0x05
    CallAt(c, R32(0x9221D0u), 0x005E15AF);  // 005E15A9 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 005E15AF add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005E15B2 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 005E15B6 mov [esp+0x18], eax
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 005E15BA mov byte ptr [esp+0x3C], 0x04
    CallAt(c, 0x0011D640, 0x005E15C4);  // 005E15BF call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005E15C4 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 005E15C8 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005E15D5);  // 005E15D0 call 0x0011D640
    Push(c, 0x40400000u);  // 005E15D5 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005E15DF);  // 005E15DA call 0x0011E4F0
    c.ecx = c.esp + 0x1Cu;  // 005E15DF lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005E15E3 push ecx
    Push(c, c.esi);  // 005E15E4 push esi
    CallAt(c, R32(0x92287Cu), 0x005E15EB);  // 005E15E5 call [0x0092287C]
    Push(c, 0x461C4000u);  // 005E15EB push 0x461C4000
    Push(c, 0x40800000u);  // 005E15F0 push 0x40800000
    Push(c, c.esi);  // 005E15F5 push esi
    CallAt(c, R32(0x922890u), 0x005E15FC);  // 005E15F6 call [0x00922890]
    Push(c, c.esi);  // 005E15FC push esi
    CallAt(c, R32(0x922880u), 0x005E1603);  // 005E15FD call [0x00922880]
    Push(c, c.esi);  // 005E1603 push esi
    CallAt(c, R32(0x922570u), 0x005E160A);  // 005E1604 call [0x00922570]
    c.ecx = R32(c.esp + 0x54u);  // 005E160A mov ecx, [esp+0x54]
    c.esp = c.esp + 0x20u;  // 005E160E add esp, 0x20
    W32(c.fs_base, c.ecx);  // 005E1611 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005E1618 pop esi
    c.esp = c.esp + 0x3Cu;  // 005E1619 add esp, 0x3C
    return Ret(c);  // 005E161C ret
}

// BroLvl_gela_IntroGunnerDie_Wait_5EDEB0 (005EDEB0): the texts dukw_gunner, GEL_Event1_Gunner_Die, tag_gunner, ^2Intro igc finished, skipto; calls ScriptString_FromText, ScriptString_Release, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, Scr_Wait, ScrCall_SendGameMessageBoldCStr_GELA, Scr_WaitTill; the script interface's 0x9221C4, 0x9221DC, 0x922620, 0x92261C, 0x9224C0, 0x9222E8, 0x9221A4, 0x922928, 0x92216C; an SEH frame
void BroLvl_gela_IntroGunnerDie_Wait_5EDEB0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005EDEB0 push 0xFFFFFFFF
    Push(c, 0x351F6Bu);  // 005EDEB2 push 0x351F6B
    c.eax = R32(c.fs_base);  // 005EDEB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005EDEBD push eax
    W32(c.fs_base, c.esp);  // 005EDEBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 005EDEC5 sub esp, 0x40
    Push(c, c.ebp);  // 005EDEC8 push ebp
    Push(c, c.esi);  // 005EDEC9 push esi
    Push(c, c.edi);  // 005EDECA push edi
    Push(c, 0x80CFC0u);  // 005EDECB push 0x80CFC0
    c.ecx = c.esp + 0x10u;  // 005EDED0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005EDED9);  // 005EDED4 call 0x0011EB50
    Push(c, 0x0u);  // 005EDED9 push 0x00
    Push(c, 0x0u);  // 005EDEDB push 0x00
    Push(c, 0x0u);  // 005EDEDD push 0x00
    c.eax = c.esp + 0x18u;  // 005EDEDF lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 005EDEE3 push 0xD786B4C
    Push(c, c.eax);  // 005EDEE8 push eax
    W32(c.esp + 0x68u, 0x0u);  // 005EDEE9 mov dword ptr [esp+0x68], 0x00
    CallAt(c, R32(0x9221C4u), 0x005EDEF7);  // 005EDEF1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005EDEF7 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005EDEFA lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 005EDEFE mov edi, eax
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 005EDF00 mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005EDF0D);  // 005EDF08 call 0x0011D640
    Push(c, 0x80C594u);  // 005EDF0D push 0x80C594
    c.ecx = c.esp + 0x10u;  // 005EDF12 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005EDF1B);  // 005EDF16 call 0x0011EB50
    Push(c, 0x0u);  // 005EDF1B push 0x00
    Push(c, 0x0u);  // 005EDF1D push 0x00
    Push(c, 0x0u);  // 005EDF1F push 0x00
    c.ecx = c.esp + 0x18u;  // 005EDF21 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005EDF25 push ecx
    Push(c, c.edi);  // 005EDF26 push edi
    W32(c.esp + 0x68u, 0x1u);  // 005EDF27 mov dword ptr [esp+0x68], 0x01
    CallAt(c, R32(0x9221DCu), 0x005EDF35);  // 005EDF2F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005EDF35 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005EDF38 lea ecx, [esp+0x0C]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 005EDF3C mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005EDF49);  // 005EDF44 call 0x0011D640
    Push(c, 0x7FA47Cu);  // 005EDF49 push 0x7FA47C
    c.ecx = c.esp + 0x14u;  // 005EDF4E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005EDF57);  // 005EDF52 call 0x0011EB50
    Push(c, 0x7FA47Cu);  // 005EDF57 push 0x7FA47C
    c.ecx = c.esp + 0x10u;  // 005EDF5C lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, 0x2u);  // 005EDF60 mov dword ptr [esp+0x58], 0x02
    CallAt(c, 0x0011EB50, 0x005EDF6D);  // 005EDF68 call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005EDF6D mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x14u;  // 005EDF73 lea edx, [esp+0x14]
    c.ebp = 0x7DAD15F6u;  // 005EDF77 mov ebp, 0x7DAD15F6
    Push(c, c.edx);  // 005EDF7C push edx
    c.ecx = c.ecx + 0x19Cu;  // 005EDF7D add ecx, 0x19C
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 005EDF83 mov byte ptr [esp+0x58], 0x03
    W32(c.esp + 0x20u, c.ebp);  // 005EDF88 mov [esp+0x20], ebp
    W32(c.esp + 0x18u, 0x8F87C7Du);  // 005EDF8C mov dword ptr [esp+0x18], 0x8F87C7D
    CallAt(c, 0x004641E0, 0x005EDF99);  // 005EDF94 call 0x004641E0
    c.esi = c.eax;  // 005EDF99 mov esi, eax
    c.eax = c.esp + 0x1Cu;  // 005EDF9B lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005EDF9F push eax
    c.ecx = c.esp + 0x18u;  // 005EDFA0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005EDFA4 push ecx
    c.ecx = c.esi;  // 005EDFA5 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005EDFAC);  // 005EDFA7 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005EDFAC mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 005EDFAF mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 005EDFB5 jnz 0x005EDFD6
        c.edx = c.esp + 0x1Cu;  // 005EDFB7 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 005EDFBB push edx
        c.eax = c.esp + 0x18u;  // 005EDFBC lea eax, [esp+0x18]
        Push(c, c.eax);  // 005EDFC0 push eax
        c.ecx = c.esi;  // 005EDFC1 mov ecx, esi
        W32(c.esp + 0x24u, c.ebp);  // 005EDFC3 mov [esp+0x24], ebp
        W32(c.esp + 0x28u, 0x0u);  // 005EDFC7 mov dword ptr [esp+0x28], 0x00
        CallAt(c, 0x004608A0, 0x005EDFD4);  // 005EDFCF call 0x004608A0
        c.eax = R32(c.eax);  // 005EDFD4 mov eax, [eax]
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 005EDFD6 movss xmm0, dword ptr [0x00922EB8]
    c.ebp = R32(c.esp + 0x5Cu);  // 005EDFDE mov ebp, [esp+0x5C]
    c.esi = R32(c.eax + 0xCu);  // 005EDFE2 mov esi, [eax+0x0C]
    c.ecx = c.esp + 0x10u;  // 005EDFE5 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005EDFE9 push ecx
    c.edx = c.esp + 0x20u;  // 005EDFEA lea edx, [esp+0x20]
    Push(c, c.edx);  // 005EDFEE push edx
    Push(c, c.ebp);  // 005EDFEF push ebp
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005EDFF0 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005EDFF6 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005EDFFC movss [esp+0x30], xmm0
    CallAt(c, R32(0x922620u), 0x005EE008);  // 005EE002 call [0x00922620]
    c.eax = R32(c.esp + 0x28u);  // 005EE008 mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x2Cu);  // 005EE00C mov ecx, [esp+0x2C]
    LoadSS(c, 0, R32(0x922EB8u));  // 005EE010 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x30u);  // 005EE018 mov edx, [esp+0x30]
    W32(c.esp + 0x40u, c.eax);  // 005EE01C mov [esp+0x40], eax
    c.eax = c.esp + 0x18u;  // 005EE020 lea eax, [esp+0x18]
    W32(c.esp + 0x44u, c.ecx);  // 005EE024 mov [esp+0x44], ecx
    Push(c, c.eax);  // 005EE028 push eax
    c.ecx = c.esp + 0x38u;  // 005EE029 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005EE02D push ecx
    Push(c, c.ebp);  // 005EE02E push ebp
    W32(c.esp + 0x54u, c.edx);  // 005EE02F mov [esp+0x54], edx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005EE033 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005EE039 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005EE03F movss [esp+0x48], xmm0
    CallAt(c, R32(0x92261Cu), 0x005EE04B);  // 005EE045 call [0x0092261C]
    c.edx = R32(c.esp + 0x40u);  // 005EE04B mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 005EE04F mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 005EE053 mov ecx, [esp+0x48]
    Push(c, c.esi);  // 005EE057 push esi
    W32(c.esp + 0x5Cu, c.edx);  // 005EE058 mov [esp+0x5C], edx
    c.edx = c.esp + 0x50u;  // 005EE05C lea edx, [esp+0x50]
    Push(c, c.edx);  // 005EE060 push edx
    W32(c.esp + 0x64u, c.eax);  // 005EE061 mov [esp+0x64], eax
    c.eax = c.esp + 0x60u;  // 005EE065 lea eax, [esp+0x60]
    Push(c, c.eax);  // 005EE069 push eax
    Push(c, 0x54E3B2B6u);  // 005EE06A push 0x54E3B2B6
    Push(c, c.edi);  // 005EE06F push edi
    W32(c.esp + 0x74u, c.ecx);  // 005EE070 mov [esp+0x74], ecx
    CallAt(c, R32(0x9224C0u), 0x005EE07A);  // 005EE074 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 005EE07A add esp, 0x2C
    c.ecx = c.esp + 0xCu;  // 005EE07D lea ecx, [esp+0x0C]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 005EE081 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x005EE08B);  // 005EE086 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005EE08B lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 005EE08F mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005EE09C);  // 005EE097 call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 005EE09C push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x005EE0A6);  // 005EE0A1 call 0x0011E4F0
    Push(c, 0x40600000u);  // 005EE0A6 push 0x40600000
    CallAt(c, 0x0011E4F0, 0x005EE0B0);  // 005EE0AB call 0x0011E4F0
    Push(c, 0x80CFCCu);  // 005EE0B0 push 0x80CFCC
    CallAt(c, 0x006025B0, 0x005EE0BA);  // 005EE0B5 call 0x006025B0
    Push(c, 0x1u);  // 005EE0BA push 0x01
    Push(c, 0x7F4CCCu);  // 005EE0BC push 0x7F4CCC
    CallAt(c, R32(0x9222E8u), 0x005EE0C7);  // 005EE0C1 call [0x009222E8]
    c.eax = R32(0x921EBCu);  // 005EE0C7 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x14u;  // 005EE0CC add esp, 0x14
    if (c.eax != 0) {  // 005EE0D1 jz 0x005EE0D8
        c.eax = c.eax + 0x4u;  // 005EE0D3 add eax, 0x04
        goto loc_005EE0DA;  // 005EE0D6 jmp 0x005EE0DA
    }
    c.eax = 0u;  // 005EE0D8 xor eax, eax
loc_005EE0DA:
    c.eax = R32(c.eax);  // 005EE0DA mov eax, [eax]
    Push(c, 0x2EC03440u);  // 005EE0DC push 0x2EC03440
    Push(c, c.eax);  // 005EE0E1 push eax
    CallAt(c, R32(0x9221A4u), 0x005EE0E8);  // 005EE0E2 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 005EE0E8 add esp, 0x08
    c.eax = 0x54E3B2B6u;  // 005EE0EB mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005EE0F0 push eax
    Push(c, c.ecx);  // 005EE0F1 push ecx
    c.eax = c.esp;  // 005EE0F2 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 005EE0F4 mov [esp+0x64], esp
    W32(c.eax, c.edi);  // 005EE0F8 mov [eax], edi
    CallAt(c, 0x0011E570, 0x005EE0FF);  // 005EE0FA call 0x0011E570
    Push(c, 0xCu);  // 005EE0FF push 0x0C
    CallAt(c, R32(0x922928u), 0x005EE107);  // 005EE101 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 005EE107 add esp, 0x0C
    if (c.eax != 0) {  // 005EE10C jz 0x005EE120
        W32(c.eax, 0x7F5BA0u);  // 005EE10E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5ED310u);  // 005EE114 mov dword ptr [eax+0x04], 0x5ED310
        W32(c.eax + 0x8u, c.ebp);  // 005EE11B mov [eax+0x08], ebp
        goto loc_005EE122;  // 005EE11E jmp 0x005EE122
    }
    c.eax = 0u;  // 005EE120 xor eax, eax
loc_005EE122:
    Push(c, 0x0u);  // 005EE122 push 0x00
    Push(c, c.eax);  // 005EE124 push eax
    Push(c, c.ebp);  // 005EE125 push ebp
    Push(c, 0x0u);  // 005EE126 push 0x00
    Push(c, 0x0u);  // 005EE128 push 0x00
    Push(c, 0x0u);  // 005EE12A push 0x00
    CallAt(c, R32(0x92216Cu), 0x005EE132);  // 005EE12C call [0x0092216C]
    c.ecx = R32(c.esp + 0x64u);  // 005EE132 mov ecx, [esp+0x64]
    c.esp = c.esp + 0x18u;  // 005EE136 add esp, 0x18
    c.edi = Pop(c);  // 005EE139 pop edi
    c.esi = Pop(c);  // 005EE13A pop esi
    W32(c.fs_base, c.ecx);  // 005EE13B mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 005EE142 pop ebp
    c.esp = c.esp + 0x4Cu;  // 005EE143 add esp, 0x4C
    return Ret(c);  // 005EE146 ret
}

// BroLvl_gela_DroneMuzzleFlash_WaitTillLoop_5F00C0 (005F00C0): the texts gela_drone, tag_flash, script_origin, mf_star_10_30_w; calls ScriptString_FromText, ScriptString_Release, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, Scr_WaitTill; the script interface's 0x9225F0, 0x92261C, 0x9222F0, 0x9224FC, 0x922BA0, 0x922B20, 0x9224C0, 0x9221DC, 0x92222C, 0x922540; a loop; an SEH frame
void BroLvl_gela_DroneMuzzleFlash_WaitTillLoop_5F00C0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005F00C0 push 0xFFFFFFFF
    Push(c, 0x352077u);  // 005F00C2 push 0x352077
    c.eax = R32(c.fs_base);  // 005F00C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F00CD push eax
    W32(c.fs_base, c.esp);  // 005F00CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 005F00D5 sub esp, 0x40
    Push(c, c.ebx);  // 005F00D8 push ebx
    Push(c, c.ebp);  // 005F00D9 push ebp
    Push(c, c.esi);  // 005F00DA push esi
    Push(c, c.edi);  // 005F00DB push edi
    Push(c, 0x808BA8u);  // 005F00DC push 0x808BA8
    c.ecx = c.esp + 0x14u;  // 005F00E1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F00EA);  // 005F00E5 call 0x0011EB50
    c.esi = R32(c.esp + 0x60u);  // 005F00EA mov esi, [esp+0x60]
    c.eax = c.esp + 0x10u;  // 005F00EE lea eax, [esp+0x10]
    Push(c, c.eax);  // 005F00F2 push eax
    Push(c, c.esi);  // 005F00F3 push esi
    W32(c.esp + 0x60u, 0x0u);  // 005F00F4 mov dword ptr [esp+0x60], 0x00
    CallAt(c, R32(0x9225F0u), 0x005F0102);  // 005F00FC call [0x009225F0]
    c.edi = c.edi | 0xFFFFFFFFu;  // 005F0102 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 005F0105 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005F0108 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.edi);  // 005F010C mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x005F0115);  // 005F0110 call 0x0011D640
    Push(c, 0x8389C0u);  // 005F0115 push 0x8389C0
    c.ecx = c.esp + 0x18u;  // 005F011A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005F0123);  // 005F011E call 0x0011EB50
    Push(c, 0x83AB88u);  // 005F0123 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 005F0128 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, 0x1u);  // 005F012C mov dword ptr [esp+0x5C], 0x01
    CallAt(c, 0x0011EB50, 0x005F0139);  // 005F0134 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 005F0139 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x14u;  // 005F0141 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005F0145 push ecx
    c.edx = c.esp + 0x24u;  // 005F0146 lea edx, [esp+0x24]
    Push(c, c.edx);  // 005F014A push edx
    Push(c, c.esi);  // 005F014B push esi
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 005F014C mov byte ptr [esp+0x64], 0x02
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005F0151 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005F0157 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005F015D movss [esp+0x34], xmm0
    CallAt(c, R32(0x92261Cu), 0x005F0169);  // 005F0163 call [0x0092261C]
    c.eax = R32(c.esp + 0x2Cu);  // 005F0169 mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x30u);  // 005F016D mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 005F0171 mov edx, [esp+0x34]
    W32(c.esp + 0x38u, c.eax);  // 005F0175 mov [esp+0x38], eax
    Push(c, 0x0u);  // 005F0179 push 0x00
    c.eax = c.esp + 0x3Cu;  // 005F017B lea eax, [esp+0x3C]
    W32(c.esp + 0x40u, c.ecx);  // 005F017F mov [esp+0x40], ecx
    Push(c, c.eax);  // 005F0183 push eax
    c.ecx = c.esp + 0x24u;  // 005F0184 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005F0188 push ecx
    W32(c.esp + 0x4Cu, c.edx);  // 005F0189 mov [esp+0x4C], edx
    CallAt(c, R32(0x9222F0u), 0x005F0193);  // 005F018D call [0x009222F0]
    c.esp = c.esp + 0x18u;  // 005F0193 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 005F0196 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 005F019A mov ebx, eax
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 005F019C mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011D640, 0x005F01A6);  // 005F01A1 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005F01A6 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.edi);  // 005F01AA mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x005F01B3);  // 005F01AE call 0x0011D640
    Push(c, c.esi);  // 005F01B3 push esi
    Push(c, c.ebx);  // 005F01B4 push ebx
    CallAt(c, R32(0x9224FCu), 0x005F01BB);  // 005F01B5 call [0x009224FC]
    c.ebp = R32(c.esp + 0x6Cu);  // 005F01BB mov ebp, [esp+0x6C]
    c.esp = c.esp + 0x8u;  // 005F01BF add esp, 0x08
    W32(c.esp + 0x14u, 0x919AF2E8u);  // 005F01C2 mov dword ptr [esp+0x14], 0x919AF2E8
    W32(c.esp + 0x10u, 0x79A7FE81u);  // 005F01CA mov dword ptr [esp+0x10], 0x79A7FE81
loc_005F01D2:
    c.ecx = R32(0x921EBCu);  // 005F01D2 mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x14u;  // 005F01D8 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005F01DC push edx
    c.eax = c.esp + 0x14u;  // 005F01DD lea eax, [esp+0x14]
    Push(c, c.eax);  // 005F01E1 push eax
    c.ecx = c.ecx + 0x744u;  // 005F01E2 add ecx, 0x744
    CallAt(c, 0x00464380, 0x005F01ED);  // 005F01E8 call 0x00464380
    c.ecx = c.eax;  // 005F01ED mov ecx, eax
    CallAt(c, 0x004612F0, 0x005F01F4);  // 005F01EF call 0x004612F0
    c.edi = c.eax;  // 005F01F4 mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 005F01F6 mov eax, [edi+0x08]
    if (int32_t(c.eax) == 0) {  // 005F01FB jnbe 0x005F0208
        Push(c, 0x4u);  // 005F01FD push 0x04
        Push(c, 0x1u);  // 005F01FF push 0x01
        c.ecx = c.edi;  // 005F0201 mov ecx, edi
        CallAt(c, 0x0045D480, 0x005F0208);  // 005F0203 call 0x0045D480
    }
    c.eax = R32(c.edi);  // 005F0208 mov eax, [edi]
    c.edi = R32(c.eax);  // 005F020A mov edi, [eax]
    c.ecx = c.esp + 0x38u;  // 005F020C lea ecx, [esp+0x38]
    Push(c, c.ebp);  // 005F0210 push ebp
    Push(c, c.ecx);  // 005F0211 push ecx
    CallAt(c, R32(0x922BA0u), 0x005F0218);  // 005F0212 call [0x00922BA0]
    c.edx = R32(c.eax);  // 005F0218 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 005F021A mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 005F021E mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 005F0221 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 005F0225 mov edx, [eax+0x08]
    c.eax = c.esp + 0x4Cu;  // 005F0228 lea eax, [esp+0x4C]
    Push(c, c.ebp);  // 005F022C push ebp
    Push(c, c.eax);  // 005F022D push eax
    W32(c.esp + 0x44u, c.edx);  // 005F022E mov [esp+0x44], edx
    CallAt(c, R32(0x922B20u), 0x005F0238);  // 005F0232 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005F0238 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 005F023A mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F023E mov edx, [eax+0x04]
    Push(c, c.edi);  // 005F0241 push edi
    W32(c.esp + 0x38u, c.edx);  // 005F0242 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 005F0246 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x40u;  // 005F0249 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 005F024D push ecx
    c.edx = c.esp + 0x38u;  // 005F024E lea edx, [esp+0x38]
    Push(c, c.edx);  // 005F0252 push edx
    Push(c, 0x54E3B2B6u);  // 005F0253 push 0x54E3B2B6
    Push(c, c.esi);  // 005F0258 push esi
    W32(c.esp + 0x4Cu, c.eax);  // 005F0259 mov [esp+0x4C], eax
    CallAt(c, R32(0x9224C0u), 0x005F0263);  // 005F025D call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 005F0263 add esp, 0x24
    Push(c, 0x808CD8u);  // 005F0266 push 0x808CD8
    c.ecx = c.esp + 0x1Cu;  // 005F026B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005F0274);  // 005F026F call 0x0011EB50
    Push(c, 0x0u);  // 005F0274 push 0x00
    Push(c, 0x0u);  // 005F0276 push 0x00
    Push(c, 0x0u);  // 005F0278 push 0x00
    c.eax = c.esp + 0x24u;  // 005F027A lea eax, [esp+0x24]
    Push(c, c.eax);  // 005F027E push eax
    Push(c, c.ebx);  // 005F027F push ebx
    W32(c.esp + 0x6Cu, 0x3u);  // 005F0280 mov dword ptr [esp+0x6C], 0x03
    CallAt(c, R32(0x9221DCu), 0x005F028E);  // 005F0288 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005F028E add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 005F0291 lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 005F0295 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F02A2);  // 005F029D call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 005F02A2 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005F02A7 push eax
    Push(c, c.ecx);  // 005F02A8 push ecx
    c.eax = c.esp;  // 005F02A9 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005F02AB mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 005F02AF mov [eax], esi
    CallAt(c, 0x0011E570, 0x005F02B6);  // 005F02B1 call 0x0011E570
    Push(c, 0x2u);  // 005F02B6 push 0x02
    CallAt(c, R32(0x92222Cu), 0x005F02BE);  // 005F02B8 call [0x0092222C]
    c.esp = c.esp + 0xCu;  // 005F02BE add esp, 0x0C
    if (c.eax != 0) goto loc_005F01D2;  // 005F02C3 jnz 0x005F01D2
    Push(c, c.ebx);  // 005F02C9 push ebx
    CallAt(c, R32(0x922540u), 0x005F02D0);  // 005F02CA call [0x00922540]
    c.ecx = R32(c.esp + 0x54u);  // 005F02D0 mov ecx, [esp+0x54]
    c.esp = c.esp + 0x4u;  // 005F02D4 add esp, 0x04
    c.edi = Pop(c);  // 005F02D7 pop edi
    c.esi = Pop(c);  // 005F02D8 pop esi
    c.ebp = Pop(c);  // 005F02D9 pop ebp
    W32(c.fs_base, c.ecx);  // 005F02DA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005F02E1 pop ebx
    c.esp = c.esp + 0x4Cu;  // 005F02E2 add esp, 0x4C
    return Ret(c);  // 005F02E5 ret
}

// BroLvl_gela_SpawnDukwPropCovered_2_RunOn_5F1E80 (005F1E80): the texts gela_dyn_vehicles1, script_model, v_dukw_prop_covered; calls ScriptString_FromText, BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800, ScriptString_Release; the script interface's 0x922B20, 0x9222F0, 0x922548, 0x922BA4, 0x922928, 0x92216C, 0x922794; an SEH frame
void BroLvl_gela_SpawnDukwPropCovered_2_RunOn_5F1E80(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005F1E80 push 0xFFFFFFFF
    Push(c, 0x35223Fu);  // 005F1E82 push 0x35223F
    c.eax = R32(c.fs_base);  // 005F1E87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F1E8D push eax
    W32(c.fs_base, c.esp);  // 005F1E8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 005F1E95 sub esp, 0x1C
    Push(c, c.esi);  // 005F1E98 push esi
    Push(c, c.edi);  // 005F1E99 push edi
    Push(c, c.ecx);  // 005F1E9A push ecx
    c.ecx = c.esp;  // 005F1E9B mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005F1E9D mov [esp+0x0C], esp
    Push(c, 0x808F48u);  // 005F1EA1 push 0x808F48
    CallAt(c, 0x0011EB50, 0x005F1EAB);  // 005F1EA6 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005F1EB0);  // 005F1EAB call 0x005BD800
    c.esp = c.esp + 0x4u;  // 005F1EB0 add esp, 0x04
    Push(c, 0x83AB98u);  // 005F1EB3 push 0x83AB98
    c.ecx = c.esp + 0xCu;  // 005F1EB8 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 005F1EBC mov edi, eax
    CallAt(c, 0x0011EB50, 0x005F1EC3);  // 005F1EBE call 0x0011EB50
    c.eax = R32(c.esp + 0x34u);  // 005F1EC3 mov eax, [esp+0x34]
    Push(c, c.eax);  // 005F1EC7 push eax
    c.ecx = c.esp + 0x1Cu;  // 005F1EC8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005F1ECC push ecx
    W32(c.esp + 0x34u, 0x0u);  // 005F1ECD mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x922B20u), 0x005F1EDB);  // 005F1ED5 call [0x00922B20]
    c.edx = R32(c.eax);  // 005F1EDB mov edx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 005F1EDD mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x4u);  // 005F1EE1 mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.ecx);  // 005F1EE4 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x8u);  // 005F1EE8 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 005F1EEB push 0x00
    c.eax = c.esp + 0x18u;  // 005F1EED lea eax, [esp+0x18]
    Push(c, c.eax);  // 005F1EF1 push eax
    c.ecx = c.esp + 0x18u;  // 005F1EF2 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005F1EF6 push ecx
    W32(c.esp + 0x28u, c.edx);  // 005F1EF7 mov [esp+0x28], edx
    CallAt(c, R32(0x9222F0u), 0x005F1F01);  // 005F1EFB call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005F1F01 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005F1F04 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 005F1F08 mov esi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 005F1F0A mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F1F17);  // 005F1F12 call 0x0011D640
    Push(c, 0x80A378u);  // 005F1F17 push 0x80A378
    c.ecx = c.esp + 0xCu;  // 005F1F1C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005F1F25);  // 005F1F20 call 0x0011EB50
    Push(c, c.edi);  // 005F1F25 push edi
    c.edx = c.esp + 0xCu;  // 005F1F26 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005F1F2A push edx
    Push(c, c.esi);  // 005F1F2B push esi
    W32(c.esp + 0x38u, 0x1u);  // 005F1F2C mov dword ptr [esp+0x38], 0x01
    CallAt(c, R32(0x922548u), 0x005F1F3A);  // 005F1F34 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005F1F3A add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 005F1F3D lea ecx, [esp+0x08]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 005F1F41 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F1F4E);  // 005F1F49 call 0x0011D640
    c.ecx = R32(c.esp + 0x40u);  // 005F1F4E mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 005F1F52 mov edx, [esp+0x44]
    c.esp = c.esp - 0xCu;  // 005F1F56 sub esp, 0x0C
    c.eax = c.esp;  // 005F1F59 mov eax, esp
    W32(c.eax, c.ecx);  // 005F1F5B mov [eax], ecx
    c.ecx = R32(c.esp + 0x54u);  // 005F1F5D mov ecx, [esp+0x54]
    W32(c.eax + 0x4u, c.edx);  // 005F1F61 mov [eax+0x04], edx
    Push(c, c.esi);  // 005F1F64 push esi
    W32(c.eax + 0x8u, c.ecx);  // 005F1F65 mov [eax+0x08], ecx
    CallAt(c, R32(0x922BA4u), 0x005F1F6E);  // 005F1F68 call [0x00922BA4]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x5Cu)));  // 005F1F6E mov al, byte ptr [esp+0x5C]
    c.esp = c.esp + 0x10u;  // 005F1F72 add esp, 0x10
    if ((c.eax & 0xFF) == 0) goto loc_005F1FAF;  // 005F1F77 jz 0x005F1FAF
    Push(c, 0xCu);  // 005F1F79 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F1F81);  // 005F1F7B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F1F81 add esp, 0x04
    if (c.eax != 0) {  // 005F1F86 jz 0x005F1F9A
        W32(c.eax, 0x7F5BA0u);  // 005F1F88 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5F1AC0u);  // 005F1F8E mov dword ptr [eax+0x04], 0x5F1AC0
        W32(c.eax + 0x8u, c.esi);  // 005F1F95 mov [eax+0x08], esi
        goto loc_005F1F9C;  // 005F1F98 jmp 0x005F1F9C
    }
    c.eax = 0u;  // 005F1F9A xor eax, eax
loc_005F1F9C:
    Push(c, 0x0u);  // 005F1F9C push 0x00
    Push(c, c.eax);  // 005F1F9E push eax
    Push(c, c.esi);  // 005F1F9F push esi
    Push(c, 0x0u);  // 005F1FA0 push 0x00
    Push(c, 0x0u);  // 005F1FA2 push 0x00
    Push(c, 0x0u);  // 005F1FA4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F1FAC);  // 005F1FA6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005F1FAC add esp, 0x18
loc_005F1FAF:
    Push(c, 0xCu);  // 005F1FAF push 0x0C
    CallAt(c, R32(0x922928u), 0x005F1FB7);  // 005F1FB1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F1FB7 add esp, 0x04
    if (c.eax != 0) {  // 005F1FBC jz 0x005F1FD0
        W32(c.eax, 0x7F5BA0u);  // 005F1FBE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D63A0u);  // 005F1FC4 mov dword ptr [eax+0x04], 0x5D63A0
        W32(c.eax + 0x8u, c.esi);  // 005F1FCB mov [eax+0x08], esi
        goto loc_005F1FD2;  // 005F1FCE jmp 0x005F1FD2
    }
    c.eax = 0u;  // 005F1FD0 xor eax, eax
loc_005F1FD2:
    Push(c, 0x0u);  // 005F1FD2 push 0x00
    Push(c, c.eax);  // 005F1FD4 push eax
    Push(c, c.esi);  // 005F1FD5 push esi
    Push(c, 0x0u);  // 005F1FD6 push 0x00
    Push(c, 0x0u);  // 005F1FD8 push 0x00
    Push(c, 0x0u);  // 005F1FDA push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F1FE2);  // 005F1FDC call [0x0092216C]
    Push(c, 0xCu);  // 005F1FE2 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F1FEA);  // 005F1FE4 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005F1FEA add esp, 0x1C
    if (c.eax != 0) {  // 005F1FEF jz 0x005F2003
        W32(c.eax, 0x7F5BA0u);  // 005F1FF1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BE600u);  // 005F1FF7 mov dword ptr [eax+0x04], 0x5BE600
        W32(c.eax + 0x8u, c.esi);  // 005F1FFE mov [eax+0x08], esi
        goto loc_005F2005;  // 005F2001 jmp 0x005F2005
    }
    c.eax = 0u;  // 005F2003 xor eax, eax
loc_005F2005:
    Push(c, 0x0u);  // 005F2005 push 0x00
    Push(c, c.eax);  // 005F2007 push eax
    Push(c, c.esi);  // 005F2008 push esi
    Push(c, 0x0u);  // 005F2009 push 0x00
    Push(c, 0x0u);  // 005F200B push 0x00
    Push(c, 0x0u);  // 005F200D push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F2015);  // 005F200F call [0x0092216C]
    c.edx = R32(c.esp + 0x50u);  // 005F2015 mov edx, [esp+0x50]
    Push(c, c.edx);  // 005F2019 push edx
    c.eax = c.esp + 0x34u;  // 005F201A lea eax, [esp+0x34]
    Push(c, c.eax);  // 005F201E push eax
    CallAt(c, R32(0x922B20u), 0x005F2025);  // 005F201F call [0x00922B20]
    c.ecx = R32(c.eax);  // 005F2025 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 005F2027 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F202B mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x5Cu);  // 005F202E mov ecx, [esp+0x5C]
    Push(c, 0x0u);  // 005F2032 push 0x00
    Push(c, 0x0u);  // 005F2034 push 0x00
    W32(c.esp + 0x38u, c.edx);  // 005F2036 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 005F203A mov eax, [eax+0x08]
    Push(c, c.ecx);  // 005F203D push ecx
    c.edx = c.esp + 0x38u;  // 005F203E lea edx, [esp+0x38]
    Push(c, c.edx);  // 005F2042 push edx
    Push(c, c.esi);  // 005F2043 push esi
    W32(c.esp + 0x48u, c.eax);  // 005F2044 mov [esp+0x48], eax
    CallAt(c, R32(0x922794u), 0x005F204E);  // 005F2048 call [0x00922794]
    Push(c, 0xCu);  // 005F204E push 0x0C
    CallAt(c, R32(0x922928u), 0x005F2056);  // 005F2050 call [0x00922928]
    c.esp = c.esp + 0x38u;  // 005F2056 add esp, 0x38
    if (c.eax != 0) {  // 005F205B jz 0x005F206F
        W32(c.eax, 0x7F5BA0u);  // 005F205D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BEF20u);  // 005F2063 mov dword ptr [eax+0x04], 0x5BEF20
        W32(c.eax + 0x8u, c.esi);  // 005F206A mov [eax+0x08], esi
        goto loc_005F2071;  // 005F206D jmp 0x005F2071
    }
    c.eax = 0u;  // 005F206F xor eax, eax
loc_005F2071:
    Push(c, 0x0u);  // 005F2071 push 0x00
    Push(c, c.eax);  // 005F2073 push eax
    Push(c, c.esi);  // 005F2074 push esi
    Push(c, 0x0u);  // 005F2075 push 0x00
    Push(c, 0x0u);  // 005F2077 push 0x00
    Push(c, 0x0u);  // 005F2079 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F2081);  // 005F207B call [0x0092216C]
    c.ecx = R32(c.esp + 0x3Cu);  // 005F2081 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 005F2085 add esp, 0x18
    c.edi = Pop(c);  // 005F2088 pop edi
    W32(c.fs_base, c.ecx);  // 005F2089 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005F2090 pop esi
    c.esp = c.esp + 0x28u;  // 005F2091 add esp, 0x28
    return Ret(c);  // 005F2094 ret
}

// BroLvl_gela_Event8EncounterB_WaitFrames_5F4300 (005F4300): the texts trig_evnt08_encounterB_guys_stopper, trig_evnt08_encounterB_guys, 830, SQD_HAW_MVT_02_HustleItUp, event08_encounterb_chain; calls ScriptString_FromText, BroLvl_gela_WaitTriggerOff, Scr_StartThread_ent_str_PROLOGUE, ScriptString_Release, BroLvl_gela_SetFriendlyChain, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, Scr_WaitFrames, BroLvl_gela_Call; the script interface's 0x9221A4, 0x922794, 0x922574, 0x92220C, 0x9221C4, 0x922540; an SEH frame
void BroLvl_gela_Event8EncounterB_WaitFrames_5F4300(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005F4300 push 0xFFFFFFFF
    Push(c, 0x35244Du);  // 005F4302 push 0x35244D
    c.eax = R32(c.fs_base);  // 005F4307 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F430D push eax
    W32(c.fs_base, c.esp);  // 005F430E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 005F4315 sub esp, 0x18
    Push(c, c.esi);  // 005F4318 push esi
    Push(c, c.ecx);  // 005F4319 push ecx
    c.ecx = c.esp;  // 005F431A mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005F431C mov [esp+0x14], esp
    Push(c, 0x80D2F8u);  // 005F4320 push 0x80D2F8
    CallAt(c, 0x0011EB50, 0x005F432A);  // 005F4325 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005F432F);  // 005F432A call 0x005BD600
    c.eax = R32(0x921EBCu);  // 005F432F mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005F4334 add esp, 0x04
    if (c.eax != 0) {  // 005F4339 jz 0x005F4340
        c.eax = c.eax + 0x4u;  // 005F433B add eax, 0x04
        goto loc_005F4342;  // 005F433E jmp 0x005F4342
    }
    c.eax = 0u;  // 005F4340 xor eax, eax
loc_005F4342:
    c.eax = R32(c.eax);  // 005F4342 mov eax, [eax]
    Push(c, 0x91BCA81Au);  // 005F4344 push 0x91BCA81A
    Push(c, c.eax);  // 005F4349 push eax
    CallAt(c, R32(0x9221A4u), 0x005F4350);  // 005F434A call [0x009221A4]
    c.xmm[0] = X86Xmm{};  // 005F4350 xorps xmm0, xmm0
    c.eax = R32(0x921EBCu);  // 005F4353 mov eax, [0x00921EBC]
    Push(c, 0x0u);  // 005F4358 push 0x00
    Push(c, 0x0u);  // 005F435A push 0x00
    Push(c, 0x3F800000u);  // 005F435C push 0x3F800000
    c.ecx = c.esp + 0x24u;  // 005F4361 lea ecx, [esp+0x24]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005F4365 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005F436B movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005F4371 movss [esp+0x2C], xmm0
    c.eax = R32(c.eax + 0x87Cu);  // 005F4377 mov eax, [eax+0x87C]
    Push(c, c.ecx);  // 005F437D push ecx
    Push(c, c.eax);  // 005F437E push eax
    CallAt(c, R32(0x922794u), 0x005F4385);  // 005F437F call [0x00922794]
    c.edx = R32(0x921EBCu);  // 005F4385 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x87Cu);  // 005F438B mov eax, [edx+0x87C]
    Push(c, c.eax);  // 005F4391 push eax
    CallAt(c, R32(0x922574u), 0x005F4398);  // 005F4392 call [0x00922574]
    c.eax = R32(0x921EBCu);  // 005F4398 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x20u;  // 005F439D add esp, 0x20
    if (c.eax != 0) {  // 005F43A2 jz 0x005F43A9
        c.esi = c.eax + 0x4u;  // 005F43A4 lea esi, [eax+0x04]
        goto loc_005F43AB;  // 005F43A7 jmp 0x005F43AB
    }
    c.esi = 0u;  // 005F43A9 xor esi, esi
loc_005F43AB:
    Push(c, 0x80D2DCu);  // 005F43AB push 0x80D2DC
    c.ecx = c.esp + 0x8u;  // 005F43B0 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005F43B9);  // 005F43B4 call 0x0011EB50
    Push(c, c.eax);  // 005F43B9 push eax
    Push(c, c.ecx);  // 005F43BA push ecx
    c.ecx = R32(c.esi);  // 005F43BB mov ecx, [esi]
    c.eax = c.esp;  // 005F43BD mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005F43BF mov [esp+0x18], esp
    Push(c, 0x13C0D0u);  // 005F43C3 push 0x13C0D0
    Push(c, 0x0u);  // 005F43C8 push 0x00
    Push(c, 0x0u);  // 005F43CA push 0x00
    Push(c, 0x0u);  // 005F43CC push 0x00
    Push(c, 0x0u);  // 005F43CE push 0x00
    W32(c.esp + 0x40u, 0x0u);  // 005F43D0 mov dword ptr [esp+0x40], 0x00
    W32(c.eax, c.ecx);  // 005F43D8 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x005F43DF);  // 005F43DA call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 005F43DF add esp, 0x1C
    c.ecx = c.esp + 0x4u;  // 005F43E2 lea ecx, [esp+0x04]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 005F43E6 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F43F3);  // 005F43EE call 0x0011D640
    Push(c, c.ecx);  // 005F43F3 push ecx
    c.ecx = c.esp;  // 005F43F4 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005F43F6 mov [esp+0x14], esp
    Push(c, 0x80C3A8u);  // 005F43FA push 0x80C3A8
    CallAt(c, 0x0011EB50, 0x005F4404);  // 005F43FF call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005F4409);  // 005F4404 call 0x005BD570
    c.esp = c.esp + 0x4u;  // 005F4409 add esp, 0x04
    Push(c, 0x80889Cu);  // 005F440C push 0x80889C
    c.ecx = c.esp + 0x8u;  // 005F4411 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005F441A);  // 005F4415 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005F441A mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005F4420 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005F4426 push 0x00
    Push(c, 0x0u);  // 005F4428 push 0x00
    c.ecx = c.esp + 0xCu;  // 005F442A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005F442E push ecx
    Push(c, c.eax);  // 005F442F push eax
    W32(c.esp + 0x34u, 0x1u);  // 005F4430 mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x92220Cu), 0x005F443E);  // 005F4438 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005F443E add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005F4441 lea ecx, [esp+0x04]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 005F4445 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F4452);  // 005F444D call 0x0011D640
    c.ecx = R32(0x921EBCu);  // 005F4452 mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x4u;  // 005F4458 lea edx, [esp+0x04]
    Push(c, c.edx);  // 005F445C push edx
    c.ecx = c.ecx + 0x19Cu;  // 005F445D add ecx, 0x19C
    W32(c.esp + 0x14u, 0x73629B4u);  // 005F4463 mov dword ptr [esp+0x14], 0x73629B4
    W32(c.esp + 0x8u, 0xC54429A9u);  // 005F446B mov dword ptr [esp+0x08], 0xC54429A9
    CallAt(c, 0x004641E0, 0x005F4478);  // 005F4473 call 0x004641E0
    c.esi = c.eax;  // 005F4478 mov esi, eax
    c.eax = c.esp + 0x10u;  // 005F447A lea eax, [esp+0x10]
    Push(c, c.eax);  // 005F447E push eax
    c.ecx = c.esp + 0x10u;  // 005F447F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005F4483 push ecx
    c.ecx = c.esi;  // 005F4484 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005F448B);  // 005F4486 call 0x0045E6D0
    c.eax = R32(c.esi + 0x8u);  // 005F448B mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0xCu);  // 005F448E mov ecx, [esp+0x0C]
    if (c.ecx == c.eax) {  // 005F4494 jnz 0x005F44B9
        c.edx = c.esp + 0x10u;  // 005F4496 lea edx, [esp+0x10]
        Push(c, c.edx);  // 005F449A push edx
        c.eax = c.esp + 0x8u;  // 005F449B lea eax, [esp+0x08]
        Push(c, c.eax);  // 005F449F push eax
        c.ecx = c.esi;  // 005F44A0 mov ecx, esi
        W32(c.esp + 0x18u, 0x73629B4u);  // 005F44A2 mov dword ptr [esp+0x18], 0x73629B4
        W32(c.esp + 0x1Cu, 0x0u);  // 005F44AA mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x005F44B7);  // 005F44B2 call 0x004608A0
        c.ecx = R32(c.eax);  // 005F44B7 mov ecx, [eax]
    }
    c.edx = R32(0x8C98B4u);  // 005F44B9 mov edx, [0x008C98B4]
    Push(c, 0x1u);  // 005F44BF push 0x01
    W32(c.ecx + 0xCu, c.edx);  // 005F44C1 mov [ecx+0x0C], edx
    CallAt(c, 0x0011E540, 0x005F44C9);  // 005F44C4 call 0x0011E540
    c.ecx = R32(0x921EBCu);  // 005F44C9 mov ecx, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005F44CF add esp, 0x04
    if (c.ecx != 0) {  // 005F44D4 jz 0x005F44DB
        c.edx = c.ecx + 0x4u;  // 005F44D6 lea edx, [ecx+0x04]
        goto loc_005F44DD;  // 005F44D9 jmp 0x005F44DD
    }
    c.edx = 0u;  // 005F44DB xor edx, edx
loc_005F44DD:
    c.eax = 0x73629B4u;  // 005F44DD mov eax, 0x73629B4
    Push(c, c.eax);  // 005F44E2 push eax
    Push(c, c.ecx);  // 005F44E3 push ecx
    c.ecx = R32(c.ecx + 0x864u);  // 005F44E4 mov ecx, [ecx+0x864]
    c.eax = c.esp;  // 005F44EA mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005F44EC mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 005F44F0 mov [eax], ecx
    c.edx = R32(c.edx);  // 005F44F2 mov edx, [edx]
    Push(c, c.ecx);  // 005F44F4 push ecx
    c.eax = c.esp;  // 005F44F5 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005F44F7 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 005F44FB mov [eax], edx
    CallAt(c, 0x005DBD90, 0x005F4502);  // 005F44FD call 0x005DBD90
    c.esp = c.esp + 0xCu;  // 005F4502 add esp, 0x0C
    Push(c, 0x80D2C0u);  // 005F4505 push 0x80D2C0
    c.ecx = c.esp + 0x10u;  // 005F450A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005F4513);  // 005F450E call 0x0011EB50
    Push(c, 0x0u);  // 005F4513 push 0x00
    Push(c, 0x0u);  // 005F4515 push 0x00
    Push(c, 0x0u);  // 005F4517 push 0x00
    c.eax = c.esp + 0x18u;  // 005F4519 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 005F451D push 0xD786B4C
    Push(c, c.eax);  // 005F4522 push eax
    W32(c.esp + 0x38u, 0x2u);  // 005F4523 mov dword ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221C4u), 0x005F4531);  // 005F452B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005F4531 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005F4534 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 005F4538 mov esi, eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 005F453A mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F4547);  // 005F4542 call 0x0011D640
    Push(c, c.esi);  // 005F4547 push esi
    CallAt(c, R32(0x922540u), 0x005F454E);  // 005F4548 call [0x00922540]
    c.ecx = R32(c.esp + 0x20u);  // 005F454E mov ecx, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 005F4552 add esp, 0x04
    W32(c.fs_base, c.ecx);  // 005F4555 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005F455C pop esi
    c.esp = c.esp + 0x24u;  // 005F455D add esp, 0x24
    return Ret(c);  // 005F4560 ret
}

// BroLvl_gela_WaitLoop_5F9E90 (005F9E90): the texts event9_wounded; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, ScrField_hce29c482, Scr_Wait, Scr_WaitTill, Scr_Free; the script interface's 0x922928, 0x92216C, 0x922540; a loop; an SEH frame
void BroLvl_gela_WaitLoop_5F9E90(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005F9E90 push 0xFFFFFFFF
    Push(c, 0x3529CFu);  // 005F9E92 push 0x3529CF
    c.eax = R32(c.fs_base);  // 005F9E97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F9E9D push eax
    W32(c.fs_base, c.esp);  // 005F9E9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005F9EA5 sub esp, 0x10
    Push(c, c.ebx);  // 005F9EA8 push ebx
    Push(c, c.ebp);  // 005F9EA9 push ebp
    c.ebp = 0u;  // 005F9EAA xor ebp, ebp
    Push(c, c.esi);  // 005F9EAC push esi
    Push(c, c.edi);  // 005F9EAD push edi
    W32(c.esp + 0x14u, c.ebp);  // 005F9EAE mov [esp+0x14], ebp
    W32(c.esp + 0x18u, c.ebp);  // 005F9EB2 mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 005F9EB6 mov [esp+0x1C], ebp
    Push(c, 0x80D700u);  // 005F9EBA push 0x80D700
    c.ecx = c.esp + 0x14u;  // 005F9EBF lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ebp);  // 005F9EC3 mov [esp+0x2C], ebp
    CallAt(c, 0x0011EB50, 0x005F9ECC);  // 005F9EC7 call 0x0011EB50
    Push(c, c.ebp);  // 005F9ECC push ebp
    c.ecx = c.esp + 0x18u;  // 005F9ECD lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005F9ED1 push ecx
    c.eax = 0xD786B4Cu;  // 005F9ED2 mov eax, 0xD786B4C
    Push(c, c.eax);  // 005F9ED7 push eax
    c.edx = c.esp + 0x1Cu;  // 005F9ED8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005F9EDC push edx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 005F9EDD mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011F5D0, 0x005F9EE7);  // 005F9EE2 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005F9EE7 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005F9EEA lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 005F9EEE mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x005F9EF8);  // 005F9EF3 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 005F9EF8 mov ecx, [esp+0x1C]
    c.eax = 0u;  // 005F9EFC xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 005F9F00 setnle al
    if (c.eax == c.ebp) goto loc_005F9FD1;  // 005F9F05 jz 0x005F9FD1
    c.esi = 0x1u;  // 005F9F0B mov esi, 0x01
loc_005F9F10:
    c.edi = c.esi - 0x1u;  // 005F9F10 lea edi, [esi-0x01]
    if (c.edi < c.ecx) {  // 005F9F15 jnb 0x005F9F1F
        c.eax = R32(c.esp + 0x14u);  // 005F9F17 mov eax, [esp+0x14]
        c.eax = c.eax + c.ebp;  // 005F9F1B add eax, ebp
        goto loc_005F9F34;  // 005F9F1D jmp 0x005F9F34
    }
    c.ecx = c.esi + 0x3u;  // 005F9F1F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005F9F22 push ecx
    Push(c, c.esi);  // 005F9F23 push esi
    c.ecx = c.esp + 0x1Cu;  // 005F9F24 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005F9F2D);  // 005F9F28 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 005F9F2D mov edx, [esp+0x14]
    c.eax = c.edx + c.ebp * 1;  // 005F9F31 lea eax, [edx+ebp*1]
loc_005F9F34:
    c.eax = R32(c.eax);  // 005F9F34 mov eax, [eax]
    Push(c, c.ecx);  // 005F9F36 push ecx
    c.ecx = c.esp;  // 005F9F37 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005F9F39 mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 005F9F3D mov [ecx], eax
    CallAt(c, 0x0018F890, 0x005F9F44);  // 005F9F3F call 0x0018F890
    c.ebx = c.eax;  // 005F9F44 mov ebx, eax
    c.eax = R32(c.esp + 0x20u);  // 005F9F46 mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 005F9F4A add esp, 0x04
    if (c.edi < c.eax) {  // 005F9F4F jnb 0x005F9F5A
        c.ecx = R32(c.esp + 0x14u);  // 005F9F51 mov ecx, [esp+0x14]
        c.eax = c.ecx + c.ebp * 1;  // 005F9F55 lea eax, [ecx+ebp*1]
        goto loc_005F9F6E;  // 005F9F58 jmp 0x005F9F6E
    }
    c.edx = c.esi + 0x3u;  // 005F9F5A lea edx, [esi+0x03]
    Push(c, c.edx);  // 005F9F5D push edx
    Push(c, c.esi);  // 005F9F5E push esi
    c.ecx = c.esp + 0x1Cu;  // 005F9F5F lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005F9F68);  // 005F9F63 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 005F9F68 mov eax, [esp+0x14]
    c.eax = c.eax + c.ebp;  // 005F9F6C add eax, ebp
loc_005F9F6E:
    c.edi = R32(c.eax);  // 005F9F6E mov edi, [eax]
    Push(c, 0x10u);  // 005F9F70 push 0x10
    CallAt(c, R32(0x922928u), 0x005F9F78);  // 005F9F72 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F9F78 add esp, 0x04
    if (c.eax != 0) {  // 005F9F7D jz 0x005F9F96
        W32(c.eax, 0x7F4A1Cu);  // 005F9F7F mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x5F5800u);  // 005F9F85 mov dword ptr [eax+0x04], 0x5F5800
        W32(c.eax + 0x8u, c.edi);  // 005F9F8C mov [eax+0x08], edi
        c.ecx = R32(c.ebx);  // 005F9F8F mov ecx, [ebx]
        W32(c.eax + 0xCu, c.ecx);  // 005F9F91 mov [eax+0x0C], ecx
        goto loc_005F9F98;  // 005F9F94 jmp 0x005F9F98
    }
    c.eax = 0u;  // 005F9F96 xor eax, eax
loc_005F9F98:
    Push(c, 0x0u);  // 005F9F98 push 0x00
    Push(c, c.eax);  // 005F9F9A push eax
    Push(c, c.edi);  // 005F9F9B push edi
    Push(c, 0x0u);  // 005F9F9C push 0x00
    Push(c, 0x0u);  // 005F9F9E push 0x00
    Push(c, 0x0u);  // 005F9FA0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F9FA8);  // 005F9FA2 call [0x0092216C]
    Push(c, 0x3F000000u);  // 005F9FA8 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x005F9FB2);  // 005F9FAD call 0x0011E4F0
    c.ecx = R32(c.esp + 0x38u);  // 005F9FB2 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x1Cu;  // 005F9FB6 add esp, 0x1C
    c.esi = c.esi + 1u;  // 005F9FB9 inc esi
    c.eax = 0u;  // 005F9FBA xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 005F9FBC add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 005F9FBF lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 005F9FC4 setl al
    if (c.eax != 0) goto loc_005F9F10;  // 005F9FC9 jnz 0x005F9F10
    c.ebp = 0u;  // 005F9FCF xor ebp, ebp
loc_005F9FD1:
    c.ecx = R32(0x921EBCu);  // 005F9FD1 mov ecx, [0x00921EBC]
    if (c.ecx != c.ebp) {  // 005F9FD9 jz 0x005F9FE0
        c.ecx = c.ecx + 0x4u;  // 005F9FDB add ecx, 0x04
        goto loc_005F9FE2;  // 005F9FDE jmp 0x005F9FE2
    }
    c.ecx = 0u;  // 005F9FE0 xor ecx, ecx
loc_005F9FE2:
    c.eax = 0x305ECE7Eu;  // 005F9FE2 mov eax, 0x305ECE7E
    Push(c, c.eax);  // 005F9FE7 push eax
    Push(c, c.ecx);  // 005F9FE8 push ecx
    c.ecx = R32(c.ecx);  // 005F9FE9 mov ecx, [ecx]
    c.eax = c.esp;  // 005F9FEB mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005F9FED mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 005F9FF1 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005F9FF8);  // 005F9FF3 call 0x0011E570
    c.ecx = R32(c.esp + 0x24u);  // 005F9FF8 mov ecx, [esp+0x24]
    c.eax = 0u;  // 005F9FFC xor eax, eax
    c.esp = c.esp + 0x8u;  // 005F9FFE add esp, 0x08
    c.esi = 0u;  // 005FA001 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 005FA005 setnle al
    if (c.eax == c.ebp) goto loc_005FA052;  // 005FA00A jz 0x005FA052
    c.esp = c.esp;  // 005FA00C lea esp, [esp]
loc_005FA010:
    if (c.esi >= c.ecx) {  // 005FA012 jb 0x005FA025
        c.eax = c.esi + 0x1u;  // 005FA014 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 005FA017 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 005FA01A push ecx
        Push(c, c.eax);  // 005FA01B push eax
        c.ecx = c.esp + 0x1Cu;  // 005FA01C lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x005FA025);  // 005FA020 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x14u);  // 005FA025 mov edx, [esp+0x14]
    c.eax = c.edx + c.esi * 4;  // 005FA029 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 005FA02C mov eax, [eax]
    Push(c, c.eax);  // 005FA02E push eax
    CallAt(c, R32(0x922540u), 0x005FA035);  // 005FA02F call [0x00922540]
    Push(c, 0x3F000000u);  // 005FA035 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x005FA03F);  // 005FA03A call 0x0011E4F0
    c.ecx = R32(c.esp + 0x24u);  // 005FA03F mov ecx, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 005FA043 add esp, 0x08
    c.esi = c.esi + 1u;  // 005FA046 inc esi
    c.eax = 0u;  // 005FA047 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005FA04B setl al
    if (c.eax != c.ebp) goto loc_005FA010;  // 005FA050 jnz 0x005FA010
loc_005FA052:
    c.eax = R32(c.esp + 0x14u);  // 005FA052 mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 005FA058 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != ub) {  // 005FA060 jz 0x005FA06B
        Push(c, c.eax);  // 005FA062 push eax
        CallAt(c, 0x002F5E10, 0x005FA068);  // 005FA063 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005FA068 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 005FA06B mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 005FA06F pop edi
    c.esi = Pop(c);  // 005FA070 pop esi
    c.ebp = Pop(c);  // 005FA071 pop ebp
    W32(c.fs_base, c.ecx);  // 005FA072 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005FA079 pop ebx
    c.esp = c.esp + 0x1Cu;  // 005FA07A add esp, 0x1C
    return Ret(c);  // 005FA07D ret
}

// BroLvl_gela_SpawnDukwPropCovered_2_RunOn_5F20A0 (005F20A0): the texts gela_dyn_vehicles1, script_model, v_dukw_prop_covered; calls ScriptString_FromText, BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800, ScriptString_Release; the script interface's 0x922B20, 0x9222F0, 0x922548, 0x922BA4, 0x922928, 0x92216C, 0x922794; an SEH frame (the same code as BroLvl_gela_SpawnDukwPropCovered_2_RunOn_5F1E80, 0x005F1E80, of GELA)
void BroLvl_gela_SpawnDukwPropCovered_2_RunOn_5F20A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005F20A0 push 0xFFFFFFFF
    Push(c, 0x352259u);  // 005F20A2 push 0x352259
    c.eax = R32(c.fs_base);  // 005F20A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F20AD push eax
    W32(c.fs_base, c.esp);  // 005F20AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 005F20B5 sub esp, 0x1C
    Push(c, c.esi);  // 005F20B8 push esi
    Push(c, c.edi);  // 005F20B9 push edi
    Push(c, c.ecx);  // 005F20BA push ecx
    c.ecx = c.esp;  // 005F20BB mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005F20BD mov [esp+0x0C], esp
    Push(c, 0x808F48u);  // 005F20C1 push 0x808F48
    CallAt(c, 0x0011EB50, 0x005F20CB);  // 005F20C6 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005F20D0);  // 005F20CB call 0x005BD800
    c.esp = c.esp + 0x4u;  // 005F20D0 add esp, 0x04
    Push(c, 0x83AB98u);  // 005F20D3 push 0x83AB98
    c.ecx = c.esp + 0xCu;  // 005F20D8 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 005F20DC mov edi, eax
    CallAt(c, 0x0011EB50, 0x005F20E3);  // 005F20DE call 0x0011EB50
    c.eax = R32(c.esp + 0x34u);  // 005F20E3 mov eax, [esp+0x34]
    Push(c, c.eax);  // 005F20E7 push eax
    c.ecx = c.esp + 0x1Cu;  // 005F20E8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005F20EC push ecx
    W32(c.esp + 0x34u, 0x0u);  // 005F20ED mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x922B20u), 0x005F20FB);  // 005F20F5 call [0x00922B20]
    c.edx = R32(c.eax);  // 005F20FB mov edx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 005F20FD mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x4u);  // 005F2101 mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.ecx);  // 005F2104 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x8u);  // 005F2108 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 005F210B push 0x00
    c.eax = c.esp + 0x18u;  // 005F210D lea eax, [esp+0x18]
    Push(c, c.eax);  // 005F2111 push eax
    c.ecx = c.esp + 0x18u;  // 005F2112 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005F2116 push ecx
    W32(c.esp + 0x28u, c.edx);  // 005F2117 mov [esp+0x28], edx
    CallAt(c, R32(0x9222F0u), 0x005F2121);  // 005F211B call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005F2121 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005F2124 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 005F2128 mov esi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 005F212A mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F2137);  // 005F2132 call 0x0011D640
    Push(c, 0x80A38Cu);  // 005F2137 push 0x80A38C
    c.ecx = c.esp + 0xCu;  // 005F213C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005F2145);  // 005F2140 call 0x0011EB50
    Push(c, c.edi);  // 005F2145 push edi
    c.edx = c.esp + 0xCu;  // 005F2146 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005F214A push edx
    Push(c, c.esi);  // 005F214B push esi
    W32(c.esp + 0x38u, 0x1u);  // 005F214C mov dword ptr [esp+0x38], 0x01
    CallAt(c, R32(0x922548u), 0x005F215A);  // 005F2154 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005F215A add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 005F215D lea ecx, [esp+0x08]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 005F2161 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F216E);  // 005F2169 call 0x0011D640
    c.ecx = R32(c.esp + 0x40u);  // 005F216E mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 005F2172 mov edx, [esp+0x44]
    c.esp = c.esp - 0xCu;  // 005F2176 sub esp, 0x0C
    c.eax = c.esp;  // 005F2179 mov eax, esp
    W32(c.eax, c.ecx);  // 005F217B mov [eax], ecx
    c.ecx = R32(c.esp + 0x54u);  // 005F217D mov ecx, [esp+0x54]
    W32(c.eax + 0x4u, c.edx);  // 005F2181 mov [eax+0x04], edx
    Push(c, c.esi);  // 005F2184 push esi
    W32(c.eax + 0x8u, c.ecx);  // 005F2185 mov [eax+0x08], ecx
    CallAt(c, R32(0x922BA4u), 0x005F218E);  // 005F2188 call [0x00922BA4]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x5Cu)));  // 005F218E mov al, byte ptr [esp+0x5C]
    c.esp = c.esp + 0x10u;  // 005F2192 add esp, 0x10
    if ((c.eax & 0xFF) == 0) goto loc_005F21CF;  // 005F2197 jz 0x005F21CF
    Push(c, 0xCu);  // 005F2199 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F21A1);  // 005F219B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F21A1 add esp, 0x04
    if (c.eax != 0) {  // 005F21A6 jz 0x005F21BA
        W32(c.eax, 0x7F5BA0u);  // 005F21A8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5F1CA0u);  // 005F21AE mov dword ptr [eax+0x04], 0x5F1CA0
        W32(c.eax + 0x8u, c.esi);  // 005F21B5 mov [eax+0x08], esi
        goto loc_005F21BC;  // 005F21B8 jmp 0x005F21BC
    }
    c.eax = 0u;  // 005F21BA xor eax, eax
loc_005F21BC:
    Push(c, 0x0u);  // 005F21BC push 0x00
    Push(c, c.eax);  // 005F21BE push eax
    Push(c, c.esi);  // 005F21BF push esi
    Push(c, 0x0u);  // 005F21C0 push 0x00
    Push(c, 0x0u);  // 005F21C2 push 0x00
    Push(c, 0x0u);  // 005F21C4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F21CC);  // 005F21C6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005F21CC add esp, 0x18
loc_005F21CF:
    Push(c, 0xCu);  // 005F21CF push 0x0C
    CallAt(c, R32(0x922928u), 0x005F21D7);  // 005F21D1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F21D7 add esp, 0x04
    if (c.eax != 0) {  // 005F21DC jz 0x005F21F0
        W32(c.eax, 0x7F5BA0u);  // 005F21DE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D64E0u);  // 005F21E4 mov dword ptr [eax+0x04], 0x5D64E0
        W32(c.eax + 0x8u, c.esi);  // 005F21EB mov [eax+0x08], esi
        goto loc_005F21F2;  // 005F21EE jmp 0x005F21F2
    }
    c.eax = 0u;  // 005F21F0 xor eax, eax
loc_005F21F2:
    Push(c, 0x0u);  // 005F21F2 push 0x00
    Push(c, c.eax);  // 005F21F4 push eax
    Push(c, c.esi);  // 005F21F5 push esi
    Push(c, 0x0u);  // 005F21F6 push 0x00
    Push(c, 0x0u);  // 005F21F8 push 0x00
    Push(c, 0x0u);  // 005F21FA push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F2202);  // 005F21FC call [0x0092216C]
    Push(c, 0xCu);  // 005F2202 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F220A);  // 005F2204 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005F220A add esp, 0x1C
    if (c.eax != 0) {  // 005F220F jz 0x005F2223
        W32(c.eax, 0x7F5BA0u);  // 005F2211 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BE600u);  // 005F2217 mov dword ptr [eax+0x04], 0x5BE600
        W32(c.eax + 0x8u, c.esi);  // 005F221E mov [eax+0x08], esi
        goto loc_005F2225;  // 005F2221 jmp 0x005F2225
    }
    c.eax = 0u;  // 005F2223 xor eax, eax
loc_005F2225:
    Push(c, 0x0u);  // 005F2225 push 0x00
    Push(c, c.eax);  // 005F2227 push eax
    Push(c, c.esi);  // 005F2228 push esi
    Push(c, 0x0u);  // 005F2229 push 0x00
    Push(c, 0x0u);  // 005F222B push 0x00
    Push(c, 0x0u);  // 005F222D push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F2235);  // 005F222F call [0x0092216C]
    c.edx = R32(c.esp + 0x50u);  // 005F2235 mov edx, [esp+0x50]
    Push(c, c.edx);  // 005F2239 push edx
    c.eax = c.esp + 0x34u;  // 005F223A lea eax, [esp+0x34]
    Push(c, c.eax);  // 005F223E push eax
    CallAt(c, R32(0x922B20u), 0x005F2245);  // 005F223F call [0x00922B20]
    c.ecx = R32(c.eax);  // 005F2245 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 005F2247 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F224B mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x5Cu);  // 005F224E mov ecx, [esp+0x5C]
    Push(c, 0x0u);  // 005F2252 push 0x00
    Push(c, 0x0u);  // 005F2254 push 0x00
    W32(c.esp + 0x38u, c.edx);  // 005F2256 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 005F225A mov eax, [eax+0x08]
    Push(c, c.ecx);  // 005F225D push ecx
    c.edx = c.esp + 0x38u;  // 005F225E lea edx, [esp+0x38]
    Push(c, c.edx);  // 005F2262 push edx
    Push(c, c.esi);  // 005F2263 push esi
    W32(c.esp + 0x48u, c.eax);  // 005F2264 mov [esp+0x48], eax
    CallAt(c, R32(0x922794u), 0x005F226E);  // 005F2268 call [0x00922794]
    Push(c, 0xCu);  // 005F226E push 0x0C
    CallAt(c, R32(0x922928u), 0x005F2276);  // 005F2270 call [0x00922928]
    c.esp = c.esp + 0x38u;  // 005F2276 add esp, 0x38
    if (c.eax != 0) {  // 005F227B jz 0x005F228F
        W32(c.eax, 0x7F5BA0u);  // 005F227D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BEF20u);  // 005F2283 mov dword ptr [eax+0x04], 0x5BEF20
        W32(c.eax + 0x8u, c.esi);  // 005F228A mov [eax+0x08], esi
        goto loc_005F2291;  // 005F228D jmp 0x005F2291
    }
    c.eax = 0u;  // 005F228F xor eax, eax
loc_005F2291:
    Push(c, 0x0u);  // 005F2291 push 0x00
    Push(c, c.eax);  // 005F2293 push eax
    Push(c, c.esi);  // 005F2294 push esi
    Push(c, 0x0u);  // 005F2295 push 0x00
    Push(c, 0x0u);  // 005F2297 push 0x00
    Push(c, 0x0u);  // 005F2299 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F22A1);  // 005F229B call [0x0092216C]
    c.ecx = R32(c.esp + 0x3Cu);  // 005F22A1 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 005F22A5 add esp, 0x18
    c.edi = Pop(c);  // 005F22A8 pop edi
    W32(c.fs_base, c.ecx);  // 005F22A9 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005F22B0 pop esi
    c.esp = c.esp + 0x28u;  // 005F22B1 add esp, 0x28
    return Ret(c);  // 005F22B4 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005BB290) { decomp::BroLvl_gela_Event11Wave3KickDoor_Wait_5BB290(ctx); }
DECOMP_FUNC(005BB810) { decomp::BroLvl_gela_ShermanMg30calTurret_WaitLoop_5BB810(ctx); }
DECOMP_FUNC(005BE600) { decomp::BroLvl_gela_DroneMuzzleUntilEnd_WaitLoop_5BE600(ctx); }
DECOMP_FUNC(005C0180) { decomp::BroLvl_gela_Wait_5C0180(ctx); }
DECOMP_FUNC(005C9000) { decomp::BroLvl_gela_Scr_StartThread_ent_GELA_4_Wait_5C9000(ctx); }
DECOMP_FUNC(005CDA60) { decomp::BroLvl_gela_Event3BunkerBPipeWall_RunOnLoop_5CDA60(ctx); }
DECOMP_FUNC(005DB820) { decomp::BroLvl_gela_Event6BunkerGate_RunOn_5DB820(ctx); }
DECOMP_FUNC(005DC2C0) { decomp::BroLvl_gela_Event8Tunnel_Wait_5DC2C0(ctx); }
DECOMP_FUNC(005DD460) { decomp::BroLvl_gela_WaitLoop_5DD460(ctx); }
DECOMP_FUNC(005E13F0) { decomp::BroLvl_gela_Event11Halftrack_WaitFrames_5E13F0(ctx); }
DECOMP_FUNC(005EDEB0) { decomp::BroLvl_gela_IntroGunnerDie_Wait_5EDEB0(ctx); }
DECOMP_FUNC(005F00C0) { decomp::BroLvl_gela_DroneMuzzleFlash_WaitTillLoop_5F00C0(ctx); }
DECOMP_FUNC(005F1E80) { decomp::BroLvl_gela_SpawnDukwPropCovered_2_RunOn_5F1E80(ctx); }
DECOMP_FUNC(005F4300) { decomp::BroLvl_gela_Event8EncounterB_WaitFrames_5F4300(ctx); }
DECOMP_FUNC(005F9E90) { decomp::BroLvl_gela_WaitLoop_5F9E90(ctx); }
DECOMP_FUNC(005F20A0) { decomp::BroLvl_gela_SpawnDukwPropCovered_2_RunOn_5F20A0(ctx); }
