// script / MONS1 mission section, agent 2 round 31: mons1 level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_mons1_FindZones (006D72A0): calls the script interface's GScr_FindZone ("mons1"), the script interface's GScr_FindZone ("mons1_characters"), the script interface's GScr_FindZone ("mons1_cs_intro"), the script interface's GScr_FindZone ("mons1_cs_mill"), the script interface's GScr_FindZone ("mons1_cs_end"), the script interface's GScr_FindZone ("mons1_dvehicle_mill"), the script interface's GScr_FindZone ("mons1_dvehicle_panzer"), the script interface's GScr_FindZone ("mons1_dvehicle_willys"), the script interface's GScr_FindZone ("mons1_dynamic1"), the script interface's GScr_FindZone ("mons1_zone01b"), the script interface's GScr_FindZone ("mons1_zone01c"), the script interface's GScr_FindZone ("mons1_dynamic2"), the script interface's GScr_FindZone ("mons1_dynamic3"), the script interface's GScr_FindZone ("mons1_zone04"), the script interface's GScr_FindZone ("mons1_zone05"), the script interface's GScr_FindZone ("mons1_zone06"), the script interface's GScr_FindZone ("mons1_zone06a"), the script interface's GScr_FindZone ("mons1_zone07"), the script interface's GScr_FindZone ("mons1_zone07a"), the script interface's GScr_FindZone ("mons1_zone07b"), the script interface's GScr_FindZone ("mons1_dynamic4"), the script interface's GScr_FindZone ("mons1_zone10a"), the script interface's GScr_FindZone ("mons1_zone10c"), the script interface's GScr_FindZone ("mons1_zone10d"), the script interface's GScr_FindZone ("mons1_zone10e"), the script interface's GScr_FindZone ("mons1_zone11"), the script interface's GScr_FindZone ("mons1_zone11a"), the script interface's GScr_FindZone ("mons1_weapons"), the script interface's GScr_FindZone ("mons1_zone09"); sets to 1 the byte +0x91C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_FindZones(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006D72A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006D72A6 push 0xFFFFFFFF
    Push(c, 0x35FD4Au);  // 006D72A8 push 0x35FD4A
    Push(c, c.eax);  // 006D72AD push eax
    c.eax = R32(0x921FDCu);  // 006D72AE mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 006D72B3 mov fs:[0x00000000], esp
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x91Cu)));  // 006D72BA mov cl, byte ptr [eax+0x91C]
    c.esp = c.esp - 0x8u;  // 006D72C0 sub esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 006D72C5 jnz 0x006D79C0
        Push(c, c.esi);  // 006D72CB push esi
        Push(c, 0x82BCB8u);  // 006D72CC push 0x82BCB8
        c.ecx = c.esp + 0x8u;  // 006D72D1 lea ecx, [esp+0x08]
        W8(c.eax + 0x91Cu, uint8_t(0x1u));  // 006D72D5 mov byte ptr [eax+0x91C], 0x01
        CallAt(c, 0x0011EB50, 0x006D72E1);  // 006D72DC call 0x0011EB50
        c.eax = c.esp + 0x4u;  // 006D72E1 lea eax, [esp+0x04]
        Push(c, c.eax);  // 006D72E5 push eax
        W32(c.esp + 0x18u, 0x0u);  // 006D72E6 mov dword ptr [esp+0x18], 0x00
        CallAt(c, R32(0x922494u), 0x006D72F4);  // 006D72EE call [0x00922494]
        c.ecx = R32(0x921FDCu);  // 006D72F4 mov ecx, [0x00921FDC]
        W32(c.ecx + 0x940u, c.eax);  // 006D72FA mov [ecx+0x940], eax
        c.esi = c.esi | 0xFFFFFFFFu;  // 006D7300 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x4u;  // 006D7303 add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006D7306 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006D730A mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006D7313);  // 006D730E call 0x0011D640
        Push(c, 0x81A250u);  // 006D7313 push 0x81A250
        c.ecx = c.esp + 0x8u;  // 006D7318 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006D7321);  // 006D731C call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 006D7321 lea edx, [esp+0x04]
        Push(c, c.edx);  // 006D7325 push edx
        W32(c.esp + 0x18u, 0x1u);  // 006D7326 mov dword ptr [esp+0x18], 0x01
        CallAt(c, R32(0x922494u), 0x006D7334);  // 006D732E call [0x00922494]
        c.ecx = R32(0x921FDCu);  // 006D7334 mov ecx, [0x00921FDC]
        W32(c.ecx + 0x9E8u, c.eax);  // 006D733A mov [ecx+0x9E8], eax
        c.esp = c.esp + 0x4u;  // 006D7340 add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006D7343 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006D7347 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006D7350);  // 006D734B call 0x0011D640
        Push(c, 0x81A240u);  // 006D7350 push 0x81A240
        c.ecx = c.esp + 0x8u;  // 006D7355 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006D735E);  // 006D7359 call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 006D735E lea edx, [esp+0x04]
        Push(c, c.edx);  // 006D7362 push edx
        W32(c.esp + 0x18u, 0x2u);  // 006D7363 mov dword ptr [esp+0x18], 0x02
        CallAt(c, R32(0x922494u), 0x006D7371);  // 006D736B call [0x00922494]
        c.ecx = R32(0x921FDCu);  // 006D7371 mov ecx, [0x00921FDC]
        W32(c.ecx + 0x958u, c.eax);  // 006D7377 mov [ecx+0x958], eax
        c.esp = c.esp + 0x4u;  // 006D737D add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006D7380 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006D7384 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006D738D);  // 006D7388 call 0x0011D640
        Push(c, 0x81A230u);  // 006D738D push 0x81A230
        c.ecx = c.esp + 0x8u;  // 006D7392 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006D739B);  // 006D7396 call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 006D739B lea edx, [esp+0x04]
        Push(c, c.edx);  // 006D739F push edx
        W32(c.esp + 0x18u, 0x3u);  // 006D73A0 mov dword ptr [esp+0x18], 0x03
        CallAt(c, R32(0x922494u), 0x006D73AE);  // 006D73A8 call [0x00922494]
        c.ecx = R32(0x921FDCu);  // 006D73AE mov ecx, [0x00921FDC]
        W32(c.ecx + 0x9D0u, c.eax);  // 006D73B4 mov [ecx+0x9D0], eax
        c.esp = c.esp + 0x4u;  // 006D73BA add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006D73BD lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006D73C1 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006D73CA);  // 006D73C5 call 0x0011D640
        Push(c, 0x81A220u);  // 006D73CA push 0x81A220
        c.ecx = c.esp + 0x8u;  // 006D73CF lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006D73D8);  // 006D73D3 call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 006D73D8 lea edx, [esp+0x04]
        Push(c, c.edx);  // 006D73DC push edx
        W32(c.esp + 0x18u, 0x4u);  // 006D73DD mov dword ptr [esp+0x18], 0x04
        CallAt(c, R32(0x922494u), 0x006D73EB);  // 006D73E5 call [0x00922494]
        c.ecx = R32(0x921FDCu);  // 006D73EB mov ecx, [0x00921FDC]
        W32(c.ecx + 0xA00u, c.eax);  // 006D73F1 mov [ecx+0xA00], eax
        c.esp = c.esp + 0x4u;  // 006D73F7 add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006D73FA lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006D73FE mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006D7407);  // 006D7402 call 0x0011D640
        Push(c, 0x81A20Cu);  // 006D7407 push 0x81A20C
        c.ecx = c.esp + 0x8u;  // 006D740C lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006D7415);  // 006D7410 call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 006D7415 lea edx, [esp+0x04]
        Push(c, c.edx);  // 006D7419 push edx
        W32(c.esp + 0x18u, 0x5u);  // 006D741A mov dword ptr [esp+0x18], 0x05
        CallAt(c, R32(0x922494u), 0x006D7428);  // 006D7422 call [0x00922494]
        c.ecx = R32(0x921FDCu);  // 006D7428 mov ecx, [0x00921FDC]
        W32(c.ecx + 0xA54u, c.eax);  // 006D742E mov [ecx+0xA54], eax
        c.esp = c.esp + 0x4u;  // 006D7434 add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006D7437 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006D743B mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006D7444);  // 006D743F call 0x0011D640
        Push(c, 0x81A1F4u);  // 006D7444 push 0x81A1F4
        c.ecx = c.esp + 0x8u;  // 006D7449 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006D7452);  // 006D744D call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 006D7452 lea edx, [esp+0x04]
        Push(c, c.edx);  // 006D7456 push edx
        W32(c.esp + 0x18u, 0x6u);  // 006D7457 mov dword ptr [esp+0x18], 0x06
        CallAt(c, R32(0x922494u), 0x006D7465);  // 006D745F call [0x00922494]
        c.ecx = R32(0x921FDCu);  // 006D7465 mov ecx, [0x00921FDC]
        W32(c.ecx + 0xA10u, c.eax);  // 006D746B mov [ecx+0xA10], eax
        c.esp = c.esp + 0x4u;  // 006D7471 add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006D7474 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006D7478 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006D7481);  // 006D747C call 0x0011D640
        Push(c, 0x81A1DCu);  // 006D7481 push 0x81A1DC
        c.ecx = c.esp + 0x8u;  // 006D7486 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006D748F);  // 006D748A call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 006D748F lea edx, [esp+0x04]
        Push(c, c.edx);  // 006D7493 push edx
        W32(c.esp + 0x18u, 0x7u);  // 006D7494 mov dword ptr [esp+0x18], 0x07
        CallAt(c, R32(0x922494u), 0x006D74A2);  // 006D749C call [0x00922494]
        c.ecx = R32(0x921FDCu);  // 006D74A2 mov ecx, [0x00921FDC]
        W32(c.ecx + 0x9E4u, c.eax);  // 006D74A8 mov [ecx+0x9E4], eax
        c.esp = c.esp + 0x4u;  // 006D74AE add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006D74B1 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006D74B5 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006D74BE);  // 006D74B9 call 0x0011D640
        Push(c, 0x81A1CCu);  // 006D74BE push 0x81A1CC
        c.ecx = c.esp + 0x8u;  // 006D74C3 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006D74CC);  // 006D74C7 call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 006D74CC lea edx, [esp+0x04]
        Push(c, c.edx);  // 006D74D0 push edx
        W32(c.esp + 0x18u, 0x8u);  // 006D74D1 mov dword ptr [esp+0x18], 0x08
        CallAt(c, R32(0x922494u), 0x006D74DF);  // 006D74D9 call [0x00922494]
        c.ecx = R32(0x921FDCu);  // 006D74DF mov ecx, [0x00921FDC]
        W32(c.ecx + 0x9F0u, c.eax);  // 006D74E5 mov [ecx+0x9F0], eax
        c.esp = c.esp + 0x4u;  // 006D74EB add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006D74EE lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006D74F2 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006D74FB);  // 006D74F6 call 0x0011D640
        Push(c, 0x81A1BCu);  // 006D74FB push 0x81A1BC
        c.ecx = c.esp + 0x8u;  // 006D7500 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006D7509);  // 006D7504 call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 006D7509 lea edx, [esp+0x04]
        Push(c, c.edx);  // 006D750D push edx
        W32(c.esp + 0x18u, 0x9u);  // 006D750E mov dword ptr [esp+0x18], 0x09
        CallAt(c, R32(0x922494u), 0x006D751C);  // 006D7516 call [0x00922494]
        c.ecx = R32(0x921FDCu);  // 006D751C mov ecx, [0x00921FDC]
        W32(c.ecx + 0x844u, c.eax);  // 006D7522 mov [ecx+0x844], eax
        c.esp = c.esp + 0x4u;  // 006D7528 add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006D752B lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006D752F mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006D7538);  // 006D7533 call 0x0011D640
        Push(c, 0x81A1ACu);  // 006D7538 push 0x81A1AC
        c.ecx = c.esp + 0x8u;  // 006D753D lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006D7546);  // 006D7541 call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 006D7546 lea edx, [esp+0x04]
        Push(c, c.edx);  // 006D754A push edx
        W32(c.esp + 0x18u, 0xAu);  // 006D754B mov dword ptr [esp+0x18], 0x0A
        CallAt(c, R32(0x922494u), 0x006D7559);  // 006D7553 call [0x00922494]
        c.ecx = R32(0x921FDCu);  // 006D7559 mov ecx, [0x00921FDC]
        W32(c.ecx + 0x998u, c.eax);  // 006D755F mov [ecx+0x998], eax
        c.esp = c.esp + 0x4u;  // 006D7565 add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006D7568 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006D756C mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006D7575);  // 006D7570 call 0x0011D640
        Push(c, 0x81A19Cu);  // 006D7575 push 0x81A19C
        c.ecx = c.esp + 0x8u;  // 006D757A lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006D7583);  // 006D757E call 0x0011EB50
        W32(c.esp + 0x14u, 0xBu);  // 006D7583 mov dword ptr [esp+0x14], 0x0B
        c.edx = c.esp + 0x4u;  // 006D758B lea edx, [esp+0x04]
        Push(c, c.edx);  // 006D758F push edx
        CallAt(c, R32(0x922494u), 0x006D7596);  // 006D7590 call [0x00922494]
        c.ecx = R32(0x921FDCu);  // 006D7596 mov ecx, [0x00921FDC]
        W32(c.ecx + 0xA40u, c.eax);  // 006D759C mov [ecx+0xA40], eax
        c.esp = c.esp + 0x4u;  // 006D75A2 add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006D75A5 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006D75A9 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006D75B2);  // 006D75AD call 0x0011D640
        Push(c, 0x81A18Cu);  // 006D75B2 push 0x81A18C
        c.ecx = c.esp + 0x8u;  // 006D75B7 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006D75C0);  // 006D75BB call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 006D75C0 lea edx, [esp+0x04]
        Push(c, c.edx);  // 006D75C4 push edx
        W32(c.esp + 0x18u, 0xCu);  // 006D75C5 mov dword ptr [esp+0x18], 0x0C
        CallAt(c, R32(0x922494u), 0x006D75D3);  // 006D75CD call [0x00922494]
        c.ecx = R32(0x921FDCu);  // 006D75D3 mov ecx, [0x00921FDC]
        W32(c.ecx + 0x86Cu, c.eax);  // 006D75D9 mov [ecx+0x86C], eax
        c.esp = c.esp + 0x4u;  // 006D75DF add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006D75E2 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006D75E6 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006D75EF);  // 006D75EA call 0x0011D640
        Push(c, 0x81A17Cu);  // 006D75EF push 0x81A17C
        c.ecx = c.esp + 0x8u;  // 006D75F4 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006D75FD);  // 006D75F8 call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 006D75FD lea edx, [esp+0x04]
        Push(c, c.edx);  // 006D7601 push edx
        W32(c.esp + 0x18u, 0xDu);  // 006D7602 mov dword ptr [esp+0x18], 0x0D
        CallAt(c, R32(0x922494u), 0x006D7610);  // 006D760A call [0x00922494]
        c.ecx = R32(0x921FDCu);  // 006D7610 mov ecx, [0x00921FDC]
        W32(c.ecx + 0x944u, c.eax);  // 006D7616 mov [ecx+0x944], eax
        c.esp = c.esp + 0x4u;  // 006D761C add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006D761F lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006D7623 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006D762C);  // 006D7627 call 0x0011D640
        Push(c, 0x81A16Cu);  // 006D762C push 0x81A16C
        c.ecx = c.esp + 0x8u;  // 006D7631 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006D763A);  // 006D7635 call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 006D763A lea edx, [esp+0x04]
        Push(c, c.edx);  // 006D763E push edx
        W32(c.esp + 0x18u, 0xEu);  // 006D763F mov dword ptr [esp+0x18], 0x0E
        CallAt(c, R32(0x922494u), 0x006D764D);  // 006D7647 call [0x00922494]
        c.ecx = R32(0x921FDCu);  // 006D764D mov ecx, [0x00921FDC]
        W32(c.ecx + 0x954u, c.eax);  // 006D7653 mov [ecx+0x954], eax
        c.esp = c.esp + 0x4u;  // 006D7659 add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006D765C lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006D7660 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006D7669);  // 006D7664 call 0x0011D640
        Push(c, 0x81A15Cu);  // 006D7669 push 0x81A15C
        c.ecx = c.esp + 0x8u;  // 006D766E lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006D7677);  // 006D7672 call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 006D7677 lea edx, [esp+0x04]
        Push(c, c.edx);  // 006D767B push edx
        W32(c.esp + 0x18u, 0xFu);  // 006D767C mov dword ptr [esp+0x18], 0x0F
        CallAt(c, R32(0x922494u), 0x006D768A);  // 006D7684 call [0x00922494]
        c.ecx = R32(0x921FDCu);  // 006D768A mov ecx, [0x00921FDC]
        W32(c.ecx + 0x978u, c.eax);  // 006D7690 mov [ecx+0x978], eax
        c.esp = c.esp + 0x4u;  // 006D7696 add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006D7699 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006D769D mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006D76A6);  // 006D76A1 call 0x0011D640
        Push(c, 0x81A14Cu);  // 006D76A6 push 0x81A14C
        c.ecx = c.esp + 0x8u;  // 006D76AB lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006D76B4);  // 006D76AF call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 006D76B4 lea edx, [esp+0x04]
        Push(c, c.edx);  // 006D76B8 push edx
        W32(c.esp + 0x18u, 0x10u);  // 006D76B9 mov dword ptr [esp+0x18], 0x10
        CallAt(c, R32(0x922494u), 0x006D76C7);  // 006D76C1 call [0x00922494]
        c.ecx = R32(0x921FDCu);  // 006D76C7 mov ecx, [0x00921FDC]
        W32(c.ecx + 0xA4Cu, c.eax);  // 006D76CD mov [ecx+0xA4C], eax
        c.esp = c.esp + 0x4u;  // 006D76D3 add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006D76D6 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006D76DA mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006D76E3);  // 006D76DE call 0x0011D640
        Push(c, 0x81A13Cu);  // 006D76E3 push 0x81A13C
        c.ecx = c.esp + 0x8u;  // 006D76E8 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006D76F1);  // 006D76EC call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 006D76F1 lea edx, [esp+0x04]
        Push(c, c.edx);  // 006D76F5 push edx
        W32(c.esp + 0x18u, 0x11u);  // 006D76F6 mov dword ptr [esp+0x18], 0x11
        CallAt(c, R32(0x922494u), 0x006D7704);  // 006D76FE call [0x00922494]
        c.ecx = R32(0x921FDCu);  // 006D7704 mov ecx, [0x00921FDC]
        W32(c.ecx + 0x9F8u, c.eax);  // 006D770A mov [ecx+0x9F8], eax
        c.esp = c.esp + 0x4u;  // 006D7710 add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006D7713 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006D7717 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006D7720);  // 006D771B call 0x0011D640
        Push(c, 0x81A12Cu);  // 006D7720 push 0x81A12C
        c.ecx = c.esp + 0x8u;  // 006D7725 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006D772E);  // 006D7729 call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 006D772E lea edx, [esp+0x04]
        Push(c, c.edx);  // 006D7732 push edx
        W32(c.esp + 0x18u, 0x12u);  // 006D7733 mov dword ptr [esp+0x18], 0x12
        CallAt(c, R32(0x922494u), 0x006D7741);  // 006D773B call [0x00922494]
        c.ecx = R32(0x921FDCu);  // 006D7741 mov ecx, [0x00921FDC]
        W32(c.ecx + 0x984u, c.eax);  // 006D7747 mov [ecx+0x984], eax
        c.esp = c.esp + 0x4u;  // 006D774D add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006D7750 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006D7754 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006D775D);  // 006D7758 call 0x0011D640
        Push(c, 0x81A11Cu);  // 006D775D push 0x81A11C
        c.ecx = c.esp + 0x8u;  // 006D7762 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006D776B);  // 006D7766 call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 006D776B lea edx, [esp+0x04]
        Push(c, c.edx);  // 006D776F push edx
        W32(c.esp + 0x18u, 0x13u);  // 006D7770 mov dword ptr [esp+0x18], 0x13
        CallAt(c, R32(0x922494u), 0x006D777E);  // 006D7778 call [0x00922494]
        c.ecx = R32(0x921FDCu);  // 006D777E mov ecx, [0x00921FDC]
        W32(c.ecx + 0xA50u, c.eax);  // 006D7784 mov [ecx+0xA50], eax
        c.esp = c.esp + 0x4u;  // 006D778A add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006D778D lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006D7791 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006D779A);  // 006D7795 call 0x0011D640
        Push(c, 0x81A10Cu);  // 006D779A push 0x81A10C
        c.ecx = c.esp + 0x8u;  // 006D779F lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006D77A8);  // 006D77A3 call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 006D77A8 lea edx, [esp+0x04]
        Push(c, c.edx);  // 006D77AC push edx
        W32(c.esp + 0x18u, 0x14u);  // 006D77AD mov dword ptr [esp+0x18], 0x14
        CallAt(c, R32(0x922494u), 0x006D77BB);  // 006D77B5 call [0x00922494]
        c.ecx = R32(0x921FDCu);  // 006D77BB mov ecx, [0x00921FDC]
        W32(c.ecx + 0x960u, c.eax);  // 006D77C1 mov [ecx+0x960], eax
        c.esp = c.esp + 0x4u;  // 006D77C7 add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006D77CA lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006D77CE mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006D77D7);  // 006D77D2 call 0x0011D640
        Push(c, 0x81A0FCu);  // 006D77D7 push 0x81A0FC
        c.ecx = c.esp + 0x8u;  // 006D77DC lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006D77E5);  // 006D77E0 call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 006D77E5 lea edx, [esp+0x04]
        Push(c, c.edx);  // 006D77E9 push edx
        W32(c.esp + 0x18u, 0x15u);  // 006D77EA mov dword ptr [esp+0x18], 0x15
        CallAt(c, R32(0x922494u), 0x006D77F8);  // 006D77F2 call [0x00922494]
        c.ecx = R32(0x921FDCu);  // 006D77F8 mov ecx, [0x00921FDC]
        W32(c.ecx + 0xAB4u, c.eax);  // 006D77FE mov [ecx+0xAB4], eax
        c.esp = c.esp + 0x4u;  // 006D7804 add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006D7807 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006D780B mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006D7814);  // 006D780F call 0x0011D640
        Push(c, 0x81A0ECu);  // 006D7814 push 0x81A0EC
        c.ecx = c.esp + 0x8u;  // 006D7819 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006D7822);  // 006D781D call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 006D7822 lea edx, [esp+0x04]
        Push(c, c.edx);  // 006D7826 push edx
        W32(c.esp + 0x18u, 0x16u);  // 006D7827 mov dword ptr [esp+0x18], 0x16
        CallAt(c, R32(0x922494u), 0x006D7835);  // 006D782F call [0x00922494]
        c.ecx = R32(0x921FDCu);  // 006D7835 mov ecx, [0x00921FDC]
        W32(c.ecx + 0x8A8u, c.eax);  // 006D783B mov [ecx+0x8A8], eax
        c.esp = c.esp + 0x4u;  // 006D7841 add esp, 0x04
        W32(c.esp + 0x14u, c.esi);  // 006D7844 mov [esp+0x14], esi
        c.ecx = c.esp + 0x4u;  // 006D7848 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x006D7851);  // 006D784C call 0x0011D640
        Push(c, 0x81A0DCu);  // 006D7851 push 0x81A0DC
        c.ecx = c.esp + 0x8u;  // 006D7856 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006D785F);  // 006D785A call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 006D785F lea edx, [esp+0x04]
        Push(c, c.edx);  // 006D7863 push edx
        W32(c.esp + 0x18u, 0x17u);  // 006D7864 mov dword ptr [esp+0x18], 0x17
        CallAt(c, R32(0x922494u), 0x006D7872);  // 006D786C call [0x00922494]
        c.ecx = R32(0x921FDCu);  // 006D7872 mov ecx, [0x00921FDC]
        W32(c.ecx + 0xA2Cu, c.eax);  // 006D7878 mov [ecx+0xA2C], eax
        c.esp = c.esp + 0x4u;  // 006D787E add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006D7881 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006D7885 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006D788E);  // 006D7889 call 0x0011D640
        Push(c, 0x81A0CCu);  // 006D788E push 0x81A0CC
        c.ecx = c.esp + 0x8u;  // 006D7893 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006D789C);  // 006D7897 call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 006D789C lea edx, [esp+0x04]
        Push(c, c.edx);  // 006D78A0 push edx
        W32(c.esp + 0x18u, 0x18u);  // 006D78A1 mov dword ptr [esp+0x18], 0x18
        CallAt(c, R32(0x922494u), 0x006D78AF);  // 006D78A9 call [0x00922494]
        c.ecx = R32(0x921FDCu);  // 006D78AF mov ecx, [0x00921FDC]
        W32(c.ecx + 0x97Cu, c.eax);  // 006D78B5 mov [ecx+0x97C], eax
        c.esp = c.esp + 0x4u;  // 006D78BB add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006D78BE lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006D78C2 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006D78CB);  // 006D78C6 call 0x0011D640
        Push(c, 0x81A0BCu);  // 006D78CB push 0x81A0BC
        c.ecx = c.esp + 0x8u;  // 006D78D0 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006D78D9);  // 006D78D4 call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 006D78D9 lea edx, [esp+0x04]
        Push(c, c.edx);  // 006D78DD push edx
        W32(c.esp + 0x18u, 0x19u);  // 006D78DE mov dword ptr [esp+0x18], 0x19
        CallAt(c, R32(0x922494u), 0x006D78EC);  // 006D78E6 call [0x00922494]
        c.ecx = R32(0x921FDCu);  // 006D78EC mov ecx, [0x00921FDC]
        W32(c.ecx + 0x9C0u, c.eax);  // 006D78F2 mov [ecx+0x9C0], eax
        c.esp = c.esp + 0x4u;  // 006D78F8 add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006D78FB lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006D78FF mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006D7908);  // 006D7903 call 0x0011D640
        Push(c, 0x81A0ACu);  // 006D7908 push 0x81A0AC
        c.ecx = c.esp + 0x8u;  // 006D790D lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006D7916);  // 006D7911 call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 006D7916 lea edx, [esp+0x04]
        Push(c, c.edx);  // 006D791A push edx
        W32(c.esp + 0x18u, 0x1Au);  // 006D791B mov dword ptr [esp+0x18], 0x1A
        CallAt(c, R32(0x922494u), 0x006D7929);  // 006D7923 call [0x00922494]
        c.ecx = R32(0x921FDCu);  // 006D7929 mov ecx, [0x00921FDC]
        W32(c.ecx + 0x908u, c.eax);  // 006D792F mov [ecx+0x908], eax
        c.esp = c.esp + 0x4u;  // 006D7935 add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006D7938 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006D793C mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006D7945);  // 006D7940 call 0x0011D640
        Push(c, 0x81A09Cu);  // 006D7945 push 0x81A09C
        c.ecx = c.esp + 0x8u;  // 006D794A lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006D7953);  // 006D794E call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 006D7953 lea edx, [esp+0x04]
        Push(c, c.edx);  // 006D7957 push edx
        W32(c.esp + 0x18u, 0x1Bu);  // 006D7958 mov dword ptr [esp+0x18], 0x1B
        CallAt(c, R32(0x922494u), 0x006D7966);  // 006D7960 call [0x00922494]
        c.ecx = R32(0x921FDCu);  // 006D7966 mov ecx, [0x00921FDC]
        W32(c.ecx + 0x990u, c.eax);  // 006D796C mov [ecx+0x990], eax
        c.esp = c.esp + 0x4u;  // 006D7972 add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006D7975 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006D7979 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006D7982);  // 006D797D call 0x0011D640
        Push(c, 0x81A08Cu);  // 006D7982 push 0x81A08C
        c.ecx = c.esp + 0xCu;  // 006D7987 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x006D7990);  // 006D798B call 0x0011EB50
        c.edx = c.esp + 0x8u;  // 006D7990 lea edx, [esp+0x08]
        Push(c, c.edx);  // 006D7994 push edx
        W32(c.esp + 0x18u, 0x1Cu);  // 006D7995 mov dword ptr [esp+0x18], 0x1C
        CallAt(c, R32(0x922494u), 0x006D79A3);  // 006D799D call [0x00922494]
        c.ecx = R32(0x921FDCu);  // 006D79A3 mov ecx, [0x00921FDC]
        c.esp = c.esp + 0x4u;  // 006D79A9 add esp, 0x04
        W32(c.ecx + 0x910u, c.eax);  // 006D79AC mov [ecx+0x910], eax
        c.ecx = c.esp + 0x8u;  // 006D79B2 lea ecx, [esp+0x08]
        W32(c.esp + 0x14u, c.esi);  // 006D79B6 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006D79BF);  // 006D79BA call 0x0011D640
        c.esi = Pop(c);  // 006D79BF pop esi
    }
    c.ecx = R32(c.esp + 0x8u);  // 006D79C0 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 006D79C4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 006D79CB add esp, 0x14
    return Ret(c);  // 006D79CE ret
}

// BroLvl_mons1_Event5MillAssaultSetup (006E8AA0): calls the script interface's GScr_GetEntArray ("event5_setup_mill_assault"), DynArray_Resize, the script interface's GScr_GetEntArray ("event5_kill_mill_guys"), DynArray_Resize, the script interface's GScr_GetEntArray ("event5_bridgeRunners_trigger"), DynArray_Resize, the script interface's GScr_GetEntArray ("event5_headtomill"), DynArray_Resize, the script interface's GScr_GetEntArray ("event5_mill_sniperFloodSpawn"), DynArray_Resize, the script interface's GScr_GetEntArray ("event5_spot7_check"), DynArray_Resize, the script interface's GScr_GetEntArray ("event5_mortarRun_checkPlayerAdvance"), DynArray_Resize, the script interface's GScr_GetEntArray ("event5_bridgeRunners_trigger"), DynArray_Resize, the script interface's GScr_GetEntArray ("event5_mill_assault"), DynArray_Resize, the script interface's GScr_GetEntArray ("event5_deadCow_trigger"), DynArray_Resize (2 times), the script interface's GScr_Delete, Scr_Free; sets to 1 the byte +0x40 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_Event5MillAssaultSetup(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006E8AA0 push 0xFFFFFFFF
    Push(c, 0x360CEAu);  // 006E8AA2 push 0x360CEA
    c.eax = R32(c.fs_base);  // 006E8AA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E8AAD push eax
    W32(c.fs_base, c.esp);  // 006E8AAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006E8AB5 sub esp, 0x14
    Push(c, c.ebx);  // 006E8AB8 push ebx
    Push(c, c.ebp);  // 006E8AB9 push ebp
    c.ebx = 0u;  // 006E8ABA xor ebx, ebx
    Push(c, c.esi);  // 006E8ABC push esi
    Push(c, c.edi);  // 006E8ABD push edi
    W32(c.esp + 0x18u, c.ebx);  // 006E8ABE mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 006E8AC2 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 006E8AC6 mov [esp+0x20], ebx
    Push(c, 0x81A708u);  // 006E8ACA push 0x81A708
    c.ecx = c.esp + 0x14u;  // 006E8ACF lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.ebx);  // 006E8AD3 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x006E8ADC);  // 006E8AD7 call 0x0011EB50
    Push(c, c.ebx);  // 006E8ADC push ebx
    Push(c, c.ebx);  // 006E8ADD push ebx
    Push(c, c.ebx);  // 006E8ADE push ebx
    c.eax = c.esp + 0x1Cu;  // 006E8ADF lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006E8AE3 push 0xD786B4C
    Push(c, c.eax);  // 006E8AE8 push eax
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 006E8AE9 mov byte ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221C4u), 0x006E8AF4);  // 006E8AEE call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006E8AF4 add esp, 0x14
    Push(c, 0x4u);  // 006E8AF7 push 0x04
    Push(c, 0x1u);  // 006E8AF9 push 0x01
    c.ecx = c.esp + 0x20u;  // 006E8AFB lea ecx, [esp+0x20]
    c.esi = c.eax;  // 006E8AFF mov esi, eax
    CallAt(c, 0x00015A90, 0x006E8B06);  // 006E8B01 call 0x00015A90
    c.ebp = R32(c.esp + 0x18u);  // 006E8B06 mov ebp, [esp+0x18]
    c.ecx = c.esp + 0x10u;  // 006E8B0A lea ecx, [esp+0x10]
    W32(c.ebp, c.esi);  // 006E8B0E mov [ebp], esi
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006E8B11 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006E8B1A);  // 006E8B15 call 0x0011D640
    Push(c, 0x81AEB4u);  // 006E8B1A push 0x81AEB4
    c.ecx = c.esp + 0x14u;  // 006E8B1F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006E8B28);  // 006E8B23 call 0x0011EB50
    Push(c, c.ebx);  // 006E8B28 push ebx
    Push(c, c.ebx);  // 006E8B29 push ebx
    Push(c, c.ebx);  // 006E8B2A push ebx
    c.ecx = c.esp + 0x1Cu;  // 006E8B2B lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006E8B2F push 0xD786B4C
    Push(c, c.ecx);  // 006E8B34 push ecx
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 006E8B35 mov byte ptr [esp+0x40], 0x02
    CallAt(c, R32(0x9221C4u), 0x006E8B40);  // 006E8B3A call [0x009221C4]
    c.esi = R32(c.esp + 0x34u);  // 006E8B40 mov esi, [esp+0x34]
    c.esp = c.esp + 0x14u;  // 006E8B44 add esp, 0x14
    ua = c.esi; ub = 0x1u;
    c.edi = c.eax;  // 006E8B4A mov edi, eax
    if (ua <= ub) {  // 006E8B4C jnbe 0x006E8B63
        Push(c, 0x5u);  // 006E8B4E push 0x05
        Push(c, 0x2u);  // 006E8B50 push 0x02
        c.ecx = c.esp + 0x20u;  // 006E8B52 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006E8B5B);  // 006E8B56 call 0x00015A90
        c.ebp = R32(c.esp + 0x18u);  // 006E8B5B mov ebp, [esp+0x18]
        c.esi = R32(c.esp + 0x20u);  // 006E8B5F mov esi, [esp+0x20]
    }
    c.ecx = c.esp + 0x10u;  // 006E8B63 lea ecx, [esp+0x10]
    W32(c.ebp + 0x4u, c.edi);  // 006E8B67 mov [ebp+0x04], edi
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006E8B6A mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006E8B73);  // 006E8B6E call 0x0011D640
    Push(c, 0x81AE94u);  // 006E8B73 push 0x81AE94
    c.ecx = c.esp + 0x14u;  // 006E8B78 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006E8B81);  // 006E8B7C call 0x0011EB50
    Push(c, c.ebx);  // 006E8B81 push ebx
    Push(c, c.ebx);  // 006E8B82 push ebx
    Push(c, c.ebx);  // 006E8B83 push ebx
    c.edx = c.esp + 0x1Cu;  // 006E8B84 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006E8B88 push 0xD786B4C
    Push(c, c.edx);  // 006E8B8D push edx
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 006E8B8E mov byte ptr [esp+0x40], 0x03
    CallAt(c, R32(0x9221C4u), 0x006E8B99);  // 006E8B93 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006E8B99 add esp, 0x14
    ua = c.esi; ub = 0x2u;
    c.edi = c.eax;  // 006E8B9F mov edi, eax
    if (ua <= ub) {  // 006E8BA1 jnbe 0x006E8BB8
        Push(c, 0x6u);  // 006E8BA3 push 0x06
        Push(c, 0x3u);  // 006E8BA5 push 0x03
        c.ecx = c.esp + 0x20u;  // 006E8BA7 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006E8BB0);  // 006E8BAB call 0x00015A90
        c.ebp = R32(c.esp + 0x18u);  // 006E8BB0 mov ebp, [esp+0x18]
        c.esi = R32(c.esp + 0x20u);  // 006E8BB4 mov esi, [esp+0x20]
    }
    c.ecx = c.esp + 0x10u;  // 006E8BB8 lea ecx, [esp+0x10]
    W32(c.ebp + 0x8u, c.edi);  // 006E8BBC mov [ebp+0x08], edi
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006E8BBF mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006E8BC8);  // 006E8BC3 call 0x0011D640
    Push(c, 0x81AE80u);  // 006E8BC8 push 0x81AE80
    c.ecx = c.esp + 0x14u;  // 006E8BCD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006E8BD6);  // 006E8BD1 call 0x0011EB50
    Push(c, c.ebx);  // 006E8BD6 push ebx
    Push(c, c.ebx);  // 006E8BD7 push ebx
    Push(c, c.ebx);  // 006E8BD8 push ebx
    c.eax = c.esp + 0x1Cu;  // 006E8BD9 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006E8BDD push 0xD786B4C
    Push(c, c.eax);  // 006E8BE2 push eax
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 006E8BE3 mov byte ptr [esp+0x40], 0x04
    CallAt(c, R32(0x9221C4u), 0x006E8BEE);  // 006E8BE8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006E8BEE add esp, 0x14
    ua = c.esi; ub = 0x3u;
    c.edi = c.eax;  // 006E8BF4 mov edi, eax
    if (ua <= ub) {  // 006E8BF6 jnbe 0x006E8C0D
        Push(c, 0x7u);  // 006E8BF8 push 0x07
        Push(c, 0x4u);  // 006E8BFA push 0x04
        c.ecx = c.esp + 0x20u;  // 006E8BFC lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006E8C05);  // 006E8C00 call 0x00015A90
        c.ebp = R32(c.esp + 0x18u);  // 006E8C05 mov ebp, [esp+0x18]
        c.esi = R32(c.esp + 0x20u);  // 006E8C09 mov esi, [esp+0x20]
    }
    c.ecx = c.esp + 0x10u;  // 006E8C0D lea ecx, [esp+0x10]
    W32(c.ebp + 0xCu, c.edi);  // 006E8C11 mov [ebp+0x0C], edi
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006E8C14 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006E8C1D);  // 006E8C18 call 0x0011D640
    Push(c, 0x81AE60u);  // 006E8C1D push 0x81AE60
    c.ecx = c.esp + 0x14u;  // 006E8C22 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006E8C2B);  // 006E8C26 call 0x0011EB50
    Push(c, c.ebx);  // 006E8C2B push ebx
    Push(c, c.ebx);  // 006E8C2C push ebx
    Push(c, c.ebx);  // 006E8C2D push ebx
    c.ecx = c.esp + 0x1Cu;  // 006E8C2E lea ecx, [esp+0x1C]
    Push(c, 0x93C97595u);  // 006E8C32 push 0x93C97595
    Push(c, c.ecx);  // 006E8C37 push ecx
    W8(c.esp + 0x40u, uint8_t(0x5u));  // 006E8C38 mov byte ptr [esp+0x40], 0x05
    CallAt(c, R32(0x9221C4u), 0x006E8C43);  // 006E8C3D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006E8C43 add esp, 0x14
    ua = c.esi; ub = 0x4u;
    c.edi = c.eax;  // 006E8C49 mov edi, eax
    if (ua <= ub) {  // 006E8C4B jnbe 0x006E8C62
        Push(c, 0x8u);  // 006E8C4D push 0x08
        Push(c, 0x5u);  // 006E8C4F push 0x05
        c.ecx = c.esp + 0x20u;  // 006E8C51 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006E8C5A);  // 006E8C55 call 0x00015A90
        c.ebp = R32(c.esp + 0x18u);  // 006E8C5A mov ebp, [esp+0x18]
        c.esi = R32(c.esp + 0x20u);  // 006E8C5E mov esi, [esp+0x20]
    }
    c.ecx = c.esp + 0x10u;  // 006E8C62 lea ecx, [esp+0x10]
    W32(c.ebp + 0x10u, c.edi);  // 006E8C66 mov [ebp+0x10], edi
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006E8C69 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006E8C72);  // 006E8C6D call 0x0011D640
    Push(c, 0x81AE4Cu);  // 006E8C72 push 0x81AE4C
    c.ecx = c.esp + 0x14u;  // 006E8C77 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006E8C80);  // 006E8C7B call 0x0011EB50
    Push(c, c.ebx);  // 006E8C80 push ebx
    Push(c, c.ebx);  // 006E8C81 push ebx
    Push(c, c.ebx);  // 006E8C82 push ebx
    c.edx = c.esp + 0x1Cu;  // 006E8C83 lea edx, [esp+0x1C]
    Push(c, 0x93C97595u);  // 006E8C87 push 0x93C97595
    Push(c, c.edx);  // 006E8C8C push edx
    W8(c.esp + 0x40u, uint8_t(0x6u));  // 006E8C8D mov byte ptr [esp+0x40], 0x06
    CallAt(c, R32(0x9221C4u), 0x006E8C98);  // 006E8C92 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006E8C98 add esp, 0x14
    ua = c.esi; ub = 0x5u;
    c.edi = c.eax;  // 006E8C9E mov edi, eax
    if (ua <= ub) {  // 006E8CA0 jnbe 0x006E8CB7
        Push(c, 0x9u);  // 006E8CA2 push 0x09
        Push(c, 0x6u);  // 006E8CA4 push 0x06
        c.ecx = c.esp + 0x20u;  // 006E8CA6 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006E8CAF);  // 006E8CAA call 0x00015A90
        c.ebp = R32(c.esp + 0x18u);  // 006E8CAF mov ebp, [esp+0x18]
        c.esi = R32(c.esp + 0x20u);  // 006E8CB3 mov esi, [esp+0x20]
    }
    c.ecx = c.esp + 0x10u;  // 006E8CB7 lea ecx, [esp+0x10]
    W32(c.ebp + 0x14u, c.edi);  // 006E8CBB mov [ebp+0x14], edi
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006E8CBE mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006E8CC7);  // 006E8CC2 call 0x0011D640
    Push(c, 0x81A640u);  // 006E8CC7 push 0x81A640
    c.ecx = c.esp + 0x14u;  // 006E8CCC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006E8CD5);  // 006E8CD0 call 0x0011EB50
    Push(c, c.ebx);  // 006E8CD5 push ebx
    Push(c, c.ebx);  // 006E8CD6 push ebx
    Push(c, c.ebx);  // 006E8CD7 push ebx
    c.eax = c.esp + 0x1Cu;  // 006E8CD8 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006E8CDC push 0xD786B4C
    Push(c, c.eax);  // 006E8CE1 push eax
    W8(c.esp + 0x40u, uint8_t(0x7u));  // 006E8CE2 mov byte ptr [esp+0x40], 0x07
    CallAt(c, R32(0x9221C4u), 0x006E8CED);  // 006E8CE7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006E8CED add esp, 0x14
    ua = c.esi; ub = 0x6u;
    c.edi = c.eax;  // 006E8CF3 mov edi, eax
    if (ua <= ub) {  // 006E8CF5 jnbe 0x006E8D0C
        Push(c, 0xAu);  // 006E8CF7 push 0x0A
        Push(c, 0x7u);  // 006E8CF9 push 0x07
        c.ecx = c.esp + 0x20u;  // 006E8CFB lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006E8D04);  // 006E8CFF call 0x00015A90
        c.ebp = R32(c.esp + 0x18u);  // 006E8D04 mov ebp, [esp+0x18]
        c.esi = R32(c.esp + 0x20u);  // 006E8D08 mov esi, [esp+0x20]
    }
    c.ecx = c.esp + 0x10u;  // 006E8D0C lea ecx, [esp+0x10]
    W32(c.ebp + 0x18u, c.edi);  // 006E8D10 mov [ebp+0x18], edi
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006E8D13 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006E8D1C);  // 006E8D17 call 0x0011D640
    Push(c, 0x81AE94u);  // 006E8D1C push 0x81AE94
    c.ecx = c.esp + 0x14u;  // 006E8D21 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006E8D2A);  // 006E8D25 call 0x0011EB50
    Push(c, c.ebx);  // 006E8D2A push ebx
    Push(c, c.ebx);  // 006E8D2B push ebx
    Push(c, c.ebx);  // 006E8D2C push ebx
    c.ecx = c.esp + 0x1Cu;  // 006E8D2D lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006E8D31 push 0xD786B4C
    Push(c, c.ecx);  // 006E8D36 push ecx
    W8(c.esp + 0x40u, uint8_t(0x8u));  // 006E8D37 mov byte ptr [esp+0x40], 0x08
    CallAt(c, R32(0x9221C4u), 0x006E8D42);  // 006E8D3C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006E8D42 add esp, 0x14
    ua = c.esi; ub = 0x7u;
    c.edi = c.eax;  // 006E8D48 mov edi, eax
    if (ua <= ub) {  // 006E8D4A jnbe 0x006E8D61
        Push(c, 0xBu);  // 006E8D4C push 0x0B
        Push(c, 0x8u);  // 006E8D4E push 0x08
        c.ecx = c.esp + 0x20u;  // 006E8D50 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006E8D59);  // 006E8D54 call 0x00015A90
        c.ebp = R32(c.esp + 0x18u);  // 006E8D59 mov ebp, [esp+0x18]
        c.esi = R32(c.esp + 0x20u);  // 006E8D5D mov esi, [esp+0x20]
    }
    c.ecx = c.esp + 0x10u;  // 006E8D61 lea ecx, [esp+0x10]
    W32(c.ebp + 0x1Cu, c.edi);  // 006E8D65 mov [ebp+0x1C], edi
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006E8D68 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006E8D71);  // 006E8D6C call 0x0011D640
    Push(c, 0x81AE38u);  // 006E8D71 push 0x81AE38
    c.ecx = c.esp + 0x14u;  // 006E8D76 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006E8D7F);  // 006E8D7A call 0x0011EB50
    Push(c, c.ebx);  // 006E8D7F push ebx
    Push(c, c.ebx);  // 006E8D80 push ebx
    Push(c, c.ebx);  // 006E8D81 push ebx
    c.edx = c.esp + 0x1Cu;  // 006E8D82 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006E8D86 push 0xD786B4C
    Push(c, c.edx);  // 006E8D8B push edx
    W8(c.esp + 0x40u, uint8_t(0x9u));  // 006E8D8C mov byte ptr [esp+0x40], 0x09
    CallAt(c, R32(0x9221C4u), 0x006E8D97);  // 006E8D91 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006E8D97 add esp, 0x14
    ua = c.esi; ub = 0x8u;
    c.edi = c.eax;  // 006E8D9D mov edi, eax
    if (ua <= ub) {  // 006E8D9F jnbe 0x006E8DB6
        Push(c, 0xCu);  // 006E8DA1 push 0x0C
        Push(c, 0x9u);  // 006E8DA3 push 0x09
        c.ecx = c.esp + 0x20u;  // 006E8DA5 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006E8DAE);  // 006E8DA9 call 0x00015A90
        c.ebp = R32(c.esp + 0x18u);  // 006E8DAE mov ebp, [esp+0x18]
        c.esi = R32(c.esp + 0x20u);  // 006E8DB2 mov esi, [esp+0x20]
    }
    c.ecx = c.esp + 0x10u;  // 006E8DB6 lea ecx, [esp+0x10]
    W32(c.ebp + 0x20u, c.edi);  // 006E8DBA mov [ebp+0x20], edi
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006E8DBD mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006E8DC6);  // 006E8DC1 call 0x0011D640
    Push(c, 0x81AE20u);  // 006E8DC6 push 0x81AE20
    c.ecx = c.esp + 0x14u;  // 006E8DCB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006E8DD4);  // 006E8DCF call 0x0011EB50
    Push(c, c.ebx);  // 006E8DD4 push ebx
    Push(c, c.ebx);  // 006E8DD5 push ebx
    Push(c, c.ebx);  // 006E8DD6 push ebx
    c.eax = c.esp + 0x1Cu;  // 006E8DD7 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006E8DDB push 0xD786B4C
    Push(c, c.eax);  // 006E8DE0 push eax
    W8(c.esp + 0x40u, uint8_t(0xAu));  // 006E8DE1 mov byte ptr [esp+0x40], 0x0A
    CallAt(c, R32(0x9221C4u), 0x006E8DEC);  // 006E8DE6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006E8DEC add esp, 0x14
    ua = c.esi; ub = 0x9u;
    c.edi = c.eax;  // 006E8DF2 mov edi, eax
    if (ua <= ub) {  // 006E8DF4 jnbe 0x006E8E0B
        Push(c, 0xDu);  // 006E8DF6 push 0x0D
        Push(c, 0xAu);  // 006E8DF8 push 0x0A
        c.ecx = c.esp + 0x20u;  // 006E8DFA lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006E8E03);  // 006E8DFE call 0x00015A90
        c.ebp = R32(c.esp + 0x18u);  // 006E8E03 mov ebp, [esp+0x18]
        c.esi = R32(c.esp + 0x20u);  // 006E8E07 mov esi, [esp+0x20]
    }
    c.ecx = c.esp + 0x10u;  // 006E8E0B lea ecx, [esp+0x10]
    W32(c.ebp + 0x24u, c.edi);  // 006E8E0F mov [ebp+0x24], edi
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006E8E12 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006E8E1B);  // 006E8E16 call 0x0011D640
    c.eax = 0u;  // 006E8E1B xor eax, eax
    c.edi = 0u;  // 006E8E1D xor edi, edi
    SetLow8(c.eax, (int32_t(c.esi) > int32_t(c.ebx)) ? 1u : 0u);  // 006E8E21 setnle al
    if (c.eax == c.ebx) goto loc_006E8E75;  // 006E8E26 jz 0x006E8E75
loc_006E8E28:
    if (c.edi >= c.esi) {  // 006E8E2A jb 0x006E8E45
        c.eax = c.edi + 0x1u;  // 006E8E2C lea eax, [edi+0x01]
        c.ecx = c.eax + 0x3u;  // 006E8E2F lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 006E8E32 push ecx
        Push(c, c.eax);  // 006E8E33 push eax
        c.ecx = c.esp + 0x20u;  // 006E8E34 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006E8E3D);  // 006E8E38 call 0x00015A90
        c.ebp = R32(c.esp + 0x18u);  // 006E8E3D mov ebp, [esp+0x18]
        c.esi = R32(c.esp + 0x20u);  // 006E8E41 mov esi, [esp+0x20]
    }
    c.eax = R32(c.ebp + c.edi * 4);  // 006E8E45 mov eax, [ebp+edi*4]
    Push(c, c.eax);  // 006E8E49 push eax
    W32(c.esp + 0x18u, c.eax);  // 006E8E4A mov [esp+0x18], eax
    CallAt(c, R32(0x922214u), 0x006E8E54);  // 006E8E4E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E8E54 add esp, 0x04
    if (c.eax != 0) {  // 006E8E59 jz 0x006E8E69
        c.edx = R32(c.esp + 0x14u);  // 006E8E5B mov edx, [esp+0x14]
        Push(c, c.edx);  // 006E8E5F push edx
        CallAt(c, R32(0x922540u), 0x006E8E66);  // 006E8E60 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 006E8E66 add esp, 0x04
    }
    c.edi = c.edi + 1u;  // 006E8E69 inc edi
    c.eax = 0u;  // 006E8E6A xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.esi)) ? 1u : 0u);  // 006E8E6E setl al
    if (c.eax != c.ebx) goto loc_006E8E28;  // 006E8E73 jnz 0x006E8E28
loc_006E8E75:
    ua = c.ebp; ub = c.ebx;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 006E8E77 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != ub) {  // 006E8E7F jz 0x006E8E8A
        Push(c, c.ebp);  // 006E8E81 push ebp
        CallAt(c, 0x002F5E10, 0x006E8E87);  // 006E8E82 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006E8E87 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 006E8E8A mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 006E8E8E pop edi
    c.esi = Pop(c);  // 006E8E8F pop esi
    c.ebp = Pop(c);  // 006E8E90 pop ebp
    c.ebx = Pop(c);  // 006E8E91 pop ebx
    W32(c.fs_base, c.ecx);  // 006E8E92 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 006E8E99 add esp, 0x20
    return Ret(c);  // 006E8E9C ret
}

// BroLvl_mons1_DelaneyMclaughlinSetup (006EC8C0): calls DynArray_Resize, ScrCall_ScrEnt_GetTargetname, DynArray_Resize ("delaney"), the script interface's ScrActor_SetFloat_7e4, DynArray_Resize, the script interface's ScrActor_SetFloat_130c, DynArray_Resize, the script interface's ScrActor_SetInt_1308, DynArray_Resize, the script interface's ScrEnt_SetHealth, DynArray_Resize, the script interface's ScrActor_SetFloat_d4, DynArray_Resize, the script interface's ScrActor_SetInt_7e8, DynArray_Resize, the script interface's ScrActor_SetInt_7e8, DynArray_Resize, ScrCall_ScrEnt_GetTargetname, DynArray_Resize ("mclaughlin"), the script interface's ScrActor_SetInt_7b4, DynArray_Resize, the script interface's ScrActor_SetInt_7b0, DynArray_Resize, the script interface's ScrActor_SetFloat_7e4, DynArray_Resize, the script interface's ScrActor_SetFloat_130c, DynArray_Resize, the script interface's ScrActor_SetInt_1308, DynArray_Resize, the script interface's ScrEnt_SetHealth, DynArray_Resize, the script interface's ScrActor_SetFloat_d4, DynArray_Resize (2 times), the script interface's ScrActor_SetInt_7e8, DynArray_Resize, the script interface's ScrSentient_SetFloat_18, PtrArray_RemoveValue (2 times), the script interface's GScr_Delete; sets to 1 the bytes +0x14, +0x18 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_DelaneyMclaughlinSetup(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006EC8C0 push 0xFFFFFFFF
    Push(c, 0x360FC7u);  // 006EC8C2 push 0x360FC7
    c.eax = R32(c.fs_base);  // 006EC8C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006EC8CD push eax
    W32(c.fs_base, c.esp);  // 006EC8CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006EC8D5 sub esp, 0x14
    c.eax = R32(0x921FDCu);  // 006EC8D8 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0xA6Cu);  // 006EC8DD mov ecx, [eax+0xA6C]
    c.edx = 0u;  // 006EC8E3 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 006EC8E7 setnle dl
    Push(c, c.ebx);  // 006EC8EA push ebx
    Push(c, c.ebp);  // 006EC8EB push ebp
    Push(c, c.esi);  // 006EC8EC push esi
    Push(c, c.edi);  // 006EC8ED push edi
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 006EC8EE mov byte ptr [esp+0x14], 0x00
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 006EC8F3 mov byte ptr [esp+0x18], 0x00
    c.ecx = c.edx;  // 006EC8F8 mov ecx, edx
    if (c.ecx == 0) goto loc_006ECDE3;  // 006EC8FC jz 0x006ECDE3
    c.edi = 0u;  // 006EC902 xor edi, edi
    c.esi = 0x1u;  // 006EC904 mov esi, 0x01
    c.esp = c.esp;  // 006EC909 lea esp, [esp]
loc_006EC910:
    c.ebp = c.eax + 0xA64u;  // 006EC910 lea ebp, [eax+0xA64]
    c.eax = R32(c.ebp + 0x8u);  // 006EC916 mov eax, [ebp+0x08]
    c.ebx = c.esi - 0x1u;  // 006EC919 lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 006EC91E jb 0x006EC92C
        c.eax = c.esi + 0x3u;  // 006EC920 lea eax, [esi+0x03]
        Push(c, c.eax);  // 006EC923 push eax
        Push(c, c.esi);  // 006EC924 push esi
        c.ecx = c.ebp;  // 006EC925 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006EC92C);  // 006EC927 call 0x00015A90
    }
    c.ecx = R32(c.ebp);  // 006EC92C mov ecx, [ebp]
    c.edx = c.esp + 0x1Cu;  // 006EC92F lea edx, [esp+0x1C]
    c.ecx = c.ecx + c.edi;  // 006EC933 add ecx, edi
    Push(c, c.edx);  // 006EC935 push edx
    CallAt(c, 0x00119EF0, 0x006EC93B);  // 006EC936 call 0x00119EF0
    Push(c, 0x7F5FB4u);  // 006EC93B push 0x7F5FB4
    Push(c, c.eax);  // 006EC940 push eax
    W32(c.esp + 0x34u, 0x0u);  // 006EC941 mov dword ptr [esp+0x34], 0x00
    CallAt(c, 0x0011D7C0, 0x006EC94E);  // 006EC949 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006EC94E add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 006EC951 lea ecx, [esp+0x1C]
    W8(c.esp + 0x13u, uint8_t((c.eax & 0xFF)));  // 006EC955 mov byte ptr [esp+0x13], al
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 006EC959 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006EC966);  // 006EC961 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 006EC966 mov al, byte ptr [esp+0x13]
    c.ebp = R32(0x921FDCu);  // 006EC96A mov ebp, [0x00921FDC]
    c.ebp = c.ebp + 0xA64u;  // 006EC970 add ebp, 0xA64
    ua = (c.eax & 0xFF);
    c.eax = R32(c.ebp + 0x8u);  // 006EC978 mov eax, [ebp+0x08]
    if (ua != 0) {  // 006EC97B jz 0x006ECAEF
        ua = c.ebx; ub = c.eax;
        W8(c.esp + 0x14u, uint8_t(0x1u));  // 006EC983 mov byte ptr [esp+0x14], 0x01
        if (ua >= ub) {  // 006EC988 jb 0x006EC996
            c.eax = c.esi + 0x3u;  // 006EC98A lea eax, [esi+0x03]
            Push(c, c.eax);  // 006EC98D push eax
            Push(c, c.esi);  // 006EC98E push esi
            c.ecx = c.ebp;  // 006EC98F mov ecx, ebp
            CallAt(c, 0x00015A90, 0x006EC996);  // 006EC991 call 0x00015A90
        }
        c.eax = R32(c.ebp);  // 006EC996 mov eax, [ebp]
        c.ecx = R32(c.eax + c.edi * 1);  // 006EC999 mov ecx, [eax+edi*1]
        c.eax = c.eax + c.edi;  // 006EC99C add eax, edi
        Push(c, 0x42C80000u);  // 006EC99E push 0x42C80000
        Push(c, c.ecx);  // 006EC9A3 push ecx
        CallAt(c, R32(0x922D0Cu), 0x006EC9AA);  // 006EC9A4 call [0x00922D0C]
        c.ebp = R32(0x921FDCu);  // 006EC9AA mov ebp, [0x00921FDC]
        c.eax = R32(c.ebp + 0xA6Cu);  // 006EC9B0 mov eax, [ebp+0xA6C]
        c.ebp = c.ebp + 0xA64u;  // 006EC9B6 add ebp, 0xA64
        c.esp = c.esp + 0x8u;  // 006EC9BC add esp, 0x08
        if (c.ebx >= c.eax) {  // 006EC9C1 jb 0x006EC9CF
            c.edx = c.esi + 0x3u;  // 006EC9C3 lea edx, [esi+0x03]
            Push(c, c.edx);  // 006EC9C6 push edx
            Push(c, c.esi);  // 006EC9C7 push esi
            c.ecx = c.ebp;  // 006EC9C8 mov ecx, ebp
            CallAt(c, 0x00015A90, 0x006EC9CF);  // 006EC9CA call 0x00015A90
        }
        c.eax = R32(c.ebp);  // 006EC9CF mov eax, [ebp]
        c.eax = c.eax + c.edi;  // 006EC9D2 add eax, edi
        c.eax = R32(c.eax);  // 006EC9D4 mov eax, [eax]
        Push(c, 0x3F800000u);  // 006EC9D6 push 0x3F800000
        Push(c, c.eax);  // 006EC9DB push eax
        CallAt(c, R32(0x922D54u), 0x006EC9E2);  // 006EC9DC call [0x00922D54]
        c.ebp = R32(0x921FDCu);  // 006EC9E2 mov ebp, [0x00921FDC]
        c.eax = R32(c.ebp + 0xA6Cu);  // 006EC9E8 mov eax, [ebp+0xA6C]
        c.ebp = c.ebp + 0xA64u;  // 006EC9EE add ebp, 0xA64
        c.esp = c.esp + 0x8u;  // 006EC9F4 add esp, 0x08
        if (c.ebx >= c.eax) {  // 006EC9F9 jb 0x006ECA07
            c.ecx = c.esi + 0x3u;  // 006EC9FB lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 006EC9FE push ecx
            Push(c, c.esi);  // 006EC9FF push esi
            c.ecx = c.ebp;  // 006ECA00 mov ecx, ebp
            CallAt(c, 0x00015A90, 0x006ECA07);  // 006ECA02 call 0x00015A90
        }
        c.eax = R32(c.ebp);  // 006ECA07 mov eax, [ebp]
        c.edx = R32(c.eax + c.edi * 1);  // 006ECA0A mov edx, [eax+edi*1]
        c.eax = c.eax + c.edi;  // 006ECA0D add eax, edi
        Push(c, 0x1u);  // 006ECA0F push 0x01
        Push(c, c.edx);  // 006ECA11 push edx
        CallAt(c, R32(0x922D24u), 0x006ECA18);  // 006ECA12 call [0x00922D24]
        c.ebp = R32(0x921FDCu);  // 006ECA18 mov ebp, [0x00921FDC]
        c.eax = R32(c.ebp + 0xA6Cu);  // 006ECA1E mov eax, [ebp+0xA6C]
        c.ebp = c.ebp + 0xA64u;  // 006ECA24 add ebp, 0xA64
        c.esp = c.esp + 0x8u;  // 006ECA2A add esp, 0x08
        if (c.ebx >= c.eax) {  // 006ECA2F jb 0x006ECA3D
            c.eax = c.esi + 0x3u;  // 006ECA31 lea eax, [esi+0x03]
            Push(c, c.eax);  // 006ECA34 push eax
            Push(c, c.esi);  // 006ECA35 push esi
            c.ecx = c.ebp;  // 006ECA36 mov ecx, ebp
            CallAt(c, 0x00015A90, 0x006ECA3D);  // 006ECA38 call 0x00015A90
        }
        c.eax = R32(c.ebp);  // 006ECA3D mov eax, [ebp]
        c.ecx = R32(c.eax + c.edi * 1);  // 006ECA40 mov ecx, [eax+edi*1]
        c.eax = c.eax + c.edi;  // 006ECA43 add eax, edi
        Push(c, 0x2710u);  // 006ECA45 push 0x2710
        Push(c, c.ecx);  // 006ECA4A push ecx
        CallAt(c, R32(0x922B94u), 0x006ECA51);  // 006ECA4B call [0x00922B94]
        c.ebp = R32(0x921FDCu);  // 006ECA51 mov ebp, [0x00921FDC]
        c.eax = R32(c.ebp + 0xA6Cu);  // 006ECA57 mov eax, [ebp+0xA6C]
        c.ebp = c.ebp + 0xA64u;  // 006ECA5D add ebp, 0xA64
        c.esp = c.esp + 0x8u;  // 006ECA63 add esp, 0x08
        if (c.ebx >= c.eax) {  // 006ECA68 jb 0x006ECA76
            c.edx = c.esi + 0x3u;  // 006ECA6A lea edx, [esi+0x03]
            Push(c, c.edx);  // 006ECA6D push edx
            Push(c, c.esi);  // 006ECA6E push esi
            c.ecx = c.ebp;  // 006ECA6F mov ecx, ebp
            CallAt(c, 0x00015A90, 0x006ECA76);  // 006ECA71 call 0x00015A90
        }
        c.eax = R32(c.ebp);  // 006ECA76 mov eax, [ebp]
        c.eax = c.eax + c.edi;  // 006ECA79 add eax, edi
        c.eax = R32(c.eax);  // 006ECA7B mov eax, [eax]
        Push(c, 0x3DCCCCCDu);  // 006ECA7D push 0x3DCCCCCD
        Push(c, c.eax);  // 006ECA82 push eax
        CallAt(c, R32(0x922C5Cu), 0x006ECA89);  // 006ECA83 call [0x00922C5C]
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x3Cu)));  // 006ECA89 mov al, byte ptr [esp+0x3C]
        c.ebp = R32(0x921FDCu);  // 006ECA8D mov ebp, [0x00921FDC]
        c.ebp = c.ebp + 0xA64u;  // 006ECA93 add ebp, 0xA64
        c.esp = c.esp + 0x8u;  // 006ECA99 add esp, 0x08
        ua = (c.eax & 0xFF);
        c.eax = R32(c.ebp + 0x8u);  // 006ECA9E mov eax, [ebp+0x08]
        if (ua != 0) {  // 006ECAA1 jz 0x006ECAC9
            if (c.ebx >= c.eax) {  // 006ECAA5 jb 0x006ECAB3
                c.ecx = c.esi + 0x3u;  // 006ECAA7 lea ecx, [esi+0x03]
                Push(c, c.ecx);  // 006ECAAA push ecx
                Push(c, c.esi);  // 006ECAAB push esi
                c.ecx = c.ebp;  // 006ECAAC mov ecx, ebp
                CallAt(c, 0x00015A90, 0x006ECAB3);  // 006ECAAE call 0x00015A90
            }
            c.eax = R32(c.ebp);  // 006ECAB3 mov eax, [ebp]
            c.edx = R32(c.eax + c.edi * 1);  // 006ECAB6 mov edx, [eax+edi*1]
            c.eax = c.eax + c.edi;  // 006ECAB9 add eax, edi
            Push(c, 0x1u);  // 006ECABB push 0x01
            Push(c, c.edx);  // 006ECABD push edx
            CallAt(c, R32(0x922D14u), 0x006ECAC4);  // 006ECABE call [0x00922D14]
            goto loc_006ECD5C;  // 006ECAC4 jmp 0x006ECD5C
        }
        if (c.ebx >= c.eax) {  // 006ECACB jb 0x006ECAD9
            c.eax = c.esi + 0x3u;  // 006ECACD lea eax, [esi+0x03]
            Push(c, c.eax);  // 006ECAD0 push eax
            Push(c, c.esi);  // 006ECAD1 push esi
            c.ecx = c.ebp;  // 006ECAD2 mov ecx, ebp
            CallAt(c, 0x00015A90, 0x006ECAD9);  // 006ECAD4 call 0x00015A90
        }
        c.eax = R32(c.ebp);  // 006ECAD9 mov eax, [ebp]
        c.ecx = R32(c.eax + c.edi * 1);  // 006ECADC mov ecx, [eax+edi*1]
        c.eax = c.eax + c.edi;  // 006ECADF add eax, edi
        Push(c, 0x0u);  // 006ECAE1 push 0x00
        Push(c, c.ecx);  // 006ECAE3 push ecx
        CallAt(c, R32(0x922D14u), 0x006ECAEA);  // 006ECAE4 call [0x00922D14]
        goto loc_006ECD5C;  // 006ECAEA jmp 0x006ECD5C
    }
    if (c.ebx >= c.eax) {  // 006ECAF1 jb 0x006ECAFF
        c.edx = c.esi + 0x3u;  // 006ECAF3 lea edx, [esi+0x03]
        Push(c, c.edx);  // 006ECAF6 push edx
        Push(c, c.esi);  // 006ECAF7 push esi
        c.ecx = c.ebp;  // 006ECAF8 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006ECAFF);  // 006ECAFA call 0x00015A90
    }
    c.ecx = R32(c.ebp);  // 006ECAFF mov ecx, [ebp]
    c.eax = c.esp + 0x20u;  // 006ECB02 lea eax, [esp+0x20]
    c.ecx = c.ecx + c.edi;  // 006ECB06 add ecx, edi
    Push(c, c.eax);  // 006ECB08 push eax
    CallAt(c, 0x00119EF0, 0x006ECB0E);  // 006ECB09 call 0x00119EF0
    Push(c, 0x81AA0Cu);  // 006ECB0E push 0x81AA0C
    Push(c, c.eax);  // 006ECB13 push eax
    W32(c.esp + 0x34u, 0x1u);  // 006ECB14 mov dword ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D7C0, 0x006ECB21);  // 006ECB1C call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006ECB21 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 006ECB24 lea ecx, [esp+0x20]
    W8(c.esp + 0x13u, uint8_t((c.eax & 0xFF)));  // 006ECB28 mov byte ptr [esp+0x13], al
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 006ECB2C mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006ECB39);  // 006ECB34 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 006ECB39 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) != 0) {  // 006ECB3F jz 0x006ECB4B
        W8(c.esp + 0x18u, uint8_t(0x1u));  // 006ECB41 mov byte ptr [esp+0x18], 0x01
        goto loc_006ECD5F;  // 006ECB46 jmp 0x006ECD5F
    }
    c.ebp = R32(0x921FDCu);  // 006ECB4B mov ebp, [0x00921FDC]
    c.eax = R32(c.ebp + 0xA6Cu);  // 006ECB51 mov eax, [ebp+0xA6C]
    c.ebp = c.ebp + 0xA64u;  // 006ECB57 add ebp, 0xA64
    if (c.ebx >= c.eax) {  // 006ECB5F jb 0x006ECB6D
        c.ecx = c.esi + 0x3u;  // 006ECB61 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006ECB64 push ecx
        Push(c, c.esi);  // 006ECB65 push esi
        c.ecx = c.ebp;  // 006ECB66 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006ECB6D);  // 006ECB68 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006ECB6D mov eax, [ebp]
    c.edx = R32(c.eax + c.edi * 1);  // 006ECB70 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 006ECB73 add eax, edi
    Push(c, 0x3u);  // 006ECB75 push 0x03
    Push(c, c.edx);  // 006ECB77 push edx
    CallAt(c, R32(0x922CACu), 0x006ECB7E);  // 006ECB78 call [0x00922CAC]
    c.ebp = R32(0x921FDCu);  // 006ECB7E mov ebp, [0x00921FDC]
    c.eax = R32(c.ebp + 0xA6Cu);  // 006ECB84 mov eax, [ebp+0xA6C]
    c.ebp = c.ebp + 0xA64u;  // 006ECB8A add ebp, 0xA64
    c.esp = c.esp + 0x8u;  // 006ECB90 add esp, 0x08
    if (c.ebx >= c.eax) {  // 006ECB95 jb 0x006ECBA3
        c.eax = c.esi + 0x3u;  // 006ECB97 lea eax, [esi+0x03]
        Push(c, c.eax);  // 006ECB9A push eax
        Push(c, c.esi);  // 006ECB9B push esi
        c.ecx = c.ebp;  // 006ECB9C mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006ECBA3);  // 006ECB9E call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006ECBA3 mov eax, [ebp]
    c.ecx = R32(c.eax + c.edi * 1);  // 006ECBA6 mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 006ECBA9 add eax, edi
    Push(c, 0x1u);  // 006ECBAB push 0x01
    Push(c, c.ecx);  // 006ECBAD push ecx
    CallAt(c, R32(0x922CA4u), 0x006ECBB4);  // 006ECBAE call [0x00922CA4]
    c.ebp = R32(0x921FDCu);  // 006ECBB4 mov ebp, [0x00921FDC]
    c.eax = R32(c.ebp + 0xA6Cu);  // 006ECBBA mov eax, [ebp+0xA6C]
    c.ebp = c.ebp + 0xA64u;  // 006ECBC0 add ebp, 0xA64
    c.esp = c.esp + 0x8u;  // 006ECBC6 add esp, 0x08
    if (c.ebx >= c.eax) {  // 006ECBCB jb 0x006ECBD9
        c.edx = c.esi + 0x3u;  // 006ECBCD lea edx, [esi+0x03]
        Push(c, c.edx);  // 006ECBD0 push edx
        Push(c, c.esi);  // 006ECBD1 push esi
        c.ecx = c.ebp;  // 006ECBD2 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006ECBD9);  // 006ECBD4 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006ECBD9 mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 006ECBDC add eax, edi
    c.eax = R32(c.eax);  // 006ECBDE mov eax, [eax]
    Push(c, 0x40C00000u);  // 006ECBE0 push 0x40C00000
    Push(c, c.eax);  // 006ECBE5 push eax
    CallAt(c, R32(0x922D0Cu), 0x006ECBEC);  // 006ECBE6 call [0x00922D0C]
    c.ebp = R32(0x921FDCu);  // 006ECBEC mov ebp, [0x00921FDC]
    c.eax = R32(c.ebp + 0xA6Cu);  // 006ECBF2 mov eax, [ebp+0xA6C]
    c.ebp = c.ebp + 0xA64u;  // 006ECBF8 add ebp, 0xA64
    c.esp = c.esp + 0x8u;  // 006ECBFE add esp, 0x08
    if (c.ebx >= c.eax) {  // 006ECC03 jb 0x006ECC11
        c.ecx = c.esi + 0x3u;  // 006ECC05 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006ECC08 push ecx
        Push(c, c.esi);  // 006ECC09 push esi
        c.ecx = c.ebp;  // 006ECC0A mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006ECC11);  // 006ECC0C call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006ECC11 mov eax, [ebp]
    c.edx = R32(c.eax + c.edi * 1);  // 006ECC14 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 006ECC17 add eax, edi
    Push(c, 0x3F800000u);  // 006ECC19 push 0x3F800000
    Push(c, c.edx);  // 006ECC1E push edx
    CallAt(c, R32(0x922D54u), 0x006ECC25);  // 006ECC1F call [0x00922D54]
    c.ebp = R32(0x921FDCu);  // 006ECC25 mov ebp, [0x00921FDC]
    c.eax = R32(c.ebp + 0xA6Cu);  // 006ECC2B mov eax, [ebp+0xA6C]
    c.ebp = c.ebp + 0xA64u;  // 006ECC31 add ebp, 0xA64
    c.esp = c.esp + 0x8u;  // 006ECC37 add esp, 0x08
    if (c.ebx >= c.eax) {  // 006ECC3C jb 0x006ECC4A
        c.eax = c.esi + 0x3u;  // 006ECC3E lea eax, [esi+0x03]
        Push(c, c.eax);  // 006ECC41 push eax
        Push(c, c.esi);  // 006ECC42 push esi
        c.ecx = c.ebp;  // 006ECC43 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006ECC4A);  // 006ECC45 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006ECC4A mov eax, [ebp]
    c.ecx = R32(c.eax + c.edi * 1);  // 006ECC4D mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 006ECC50 add eax, edi
    Push(c, 0x1u);  // 006ECC52 push 0x01
    Push(c, c.ecx);  // 006ECC54 push ecx
    CallAt(c, R32(0x922D24u), 0x006ECC5B);  // 006ECC55 call [0x00922D24]
    c.ebp = R32(0x921FDCu);  // 006ECC5B mov ebp, [0x00921FDC]
    c.eax = R32(c.ebp + 0xA6Cu);  // 006ECC61 mov eax, [ebp+0xA6C]
    c.ebp = c.ebp + 0xA64u;  // 006ECC67 add ebp, 0xA64
    c.esp = c.esp + 0x8u;  // 006ECC6D add esp, 0x08
    if (c.ebx >= c.eax) {  // 006ECC72 jb 0x006ECC80
        c.edx = c.esi + 0x3u;  // 006ECC74 lea edx, [esi+0x03]
        Push(c, c.edx);  // 006ECC77 push edx
        Push(c, c.esi);  // 006ECC78 push esi
        c.ecx = c.ebp;  // 006ECC79 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006ECC80);  // 006ECC7B call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006ECC80 mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 006ECC83 add eax, edi
    c.eax = R32(c.eax);  // 006ECC85 mov eax, [eax]
    Push(c, 0x2710u);  // 006ECC87 push 0x2710
    Push(c, c.eax);  // 006ECC8C push eax
    CallAt(c, R32(0x922B94u), 0x006ECC93);  // 006ECC8D call [0x00922B94]
    c.ebp = R32(0x921FDCu);  // 006ECC93 mov ebp, [0x00921FDC]
    c.eax = R32(c.ebp + 0xA6Cu);  // 006ECC99 mov eax, [ebp+0xA6C]
    c.ebp = c.ebp + 0xA64u;  // 006ECC9F add ebp, 0xA64
    c.esp = c.esp + 0x8u;  // 006ECCA5 add esp, 0x08
    if (c.ebx >= c.eax) {  // 006ECCAA jb 0x006ECCB8
        c.ecx = c.esi + 0x3u;  // 006ECCAC lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006ECCAF push ecx
        Push(c, c.esi);  // 006ECCB0 push esi
        c.ecx = c.ebp;  // 006ECCB1 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006ECCB8);  // 006ECCB3 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006ECCB8 mov eax, [ebp]
    c.edx = R32(c.eax + c.edi * 1);  // 006ECCBB mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 006ECCBE add eax, edi
    Push(c, 0x3DB851ECu);  // 006ECCC0 push 0x3DB851EC
    Push(c, c.edx);  // 006ECCC5 push edx
    CallAt(c, R32(0x922C5Cu), 0x006ECCCC);  // 006ECCC6 call [0x00922C5C]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x3Cu)));  // 006ECCCC mov al, byte ptr [esp+0x3C]
    c.ebp = R32(0x921FDCu);  // 006ECCD0 mov ebp, [0x00921FDC]
    c.ebp = c.ebp + 0xA64u;  // 006ECCD6 add ebp, 0xA64
    c.esp = c.esp + 0x8u;  // 006ECCDC add esp, 0x08
    ua = (c.eax & 0xFF);
    c.eax = R32(c.ebp + 0x8u);  // 006ECCE1 mov eax, [ebp+0x08]
    if (ua != 0) {  // 006ECCE4 jz 0x006ECD03
        if (c.ebx >= c.eax) {  // 006ECCE8 jb 0x006ECCF6
            c.eax = c.esi + 0x3u;  // 006ECCEA lea eax, [esi+0x03]
            Push(c, c.eax);  // 006ECCED push eax
            Push(c, c.esi);  // 006ECCEE push esi
            c.ecx = c.ebp;  // 006ECCEF mov ecx, ebp
            CallAt(c, 0x00015A90, 0x006ECCF6);  // 006ECCF1 call 0x00015A90
        }
        c.eax = R32(c.ebp);  // 006ECCF6 mov eax, [ebp]
        c.ecx = R32(c.eax + c.edi * 1);  // 006ECCF9 mov ecx, [eax+edi*1]
        c.eax = c.eax + c.edi;  // 006ECCFC add eax, edi
        Push(c, 0x1u);  // 006ECCFE push 0x01
        Push(c, c.ecx);  // 006ECD00 push ecx
        goto loc_006ECD1D;  // 006ECD01 jmp 0x006ECD1D
    }
    if (c.ebx >= c.eax) {  // 006ECD05 jb 0x006ECD13
        c.edx = c.esi + 0x3u;  // 006ECD07 lea edx, [esi+0x03]
        Push(c, c.edx);  // 006ECD0A push edx
        Push(c, c.esi);  // 006ECD0B push esi
        c.ecx = c.ebp;  // 006ECD0C mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006ECD13);  // 006ECD0E call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006ECD13 mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 006ECD16 add eax, edi
    c.eax = R32(c.eax);  // 006ECD18 mov eax, [eax]
    Push(c, 0x0u);  // 006ECD1A push 0x00
    Push(c, c.eax);  // 006ECD1C push eax
loc_006ECD1D:
    CallAt(c, R32(0x922D14u), 0x006ECD23);  // 006ECD1D call [0x00922D14]
    c.ebp = R32(0x921FDCu);  // 006ECD23 mov ebp, [0x00921FDC]
    c.eax = R32(c.ebp + 0xA6Cu);  // 006ECD29 mov eax, [ebp+0xA6C]
    c.ebp = c.ebp + 0xA64u;  // 006ECD2F add ebp, 0xA64
    c.esp = c.esp + 0x8u;  // 006ECD35 add esp, 0x08
    if (c.ebx >= c.eax) {  // 006ECD3A jb 0x006ECD48
        c.ecx = c.esi + 0x3u;  // 006ECD3C lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006ECD3F push ecx
        Push(c, c.esi);  // 006ECD40 push esi
        c.ecx = c.ebp;  // 006ECD41 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006ECD48);  // 006ECD43 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006ECD48 mov eax, [ebp]
    c.edx = R32(c.eax + c.edi * 1);  // 006ECD4B mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 006ECD4E add eax, edi
    Push(c, 0x40800000u);  // 006ECD50 push 0x40800000
    Push(c, c.edx);  // 006ECD55 push edx
    CallAt(c, R32(0x922DF4u), 0x006ECD5C);  // 006ECD56 call [0x00922DF4]
loc_006ECD5C:
    c.esp = c.esp + 0x8u;  // 006ECD5C add esp, 0x08
loc_006ECD5F:
    c.eax = R32(0x921FDCu);  // 006ECD5F mov eax, [0x00921FDC]
    c.edx = R32(c.eax + 0xA6Cu);  // 006ECD64 mov edx, [eax+0xA6C]
    c.esi = c.esi + 1u;  // 006ECD6A inc esi
    c.ecx = c.esi - 0x1u;  // 006ECD6B lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006ECD6E add edi, 0x04
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_006EC910;  // 006ECD73 jl 0x006EC910
    if (uint32_t(R8(c.esp + 0x14u)) == 0x1u) {  // 006ECD7E jnz 0x006ECDA7
        c.edx = R32(c.eax + 0xA78u);  // 006ECD80 mov edx, [eax+0xA78]
        Push(c, c.ecx);  // 006ECD86 push ecx
        c.ecx = c.esp;  // 006ECD87 mov ecx, esp
        W32(c.ecx, c.edx);  // 006ECD89 mov [ecx], edx
        c.eax = R32(0x921FDCu);  // 006ECD8B mov eax, [0x00921FDC]
        c.eax = c.eax + 0xA64u;  // 006ECD90 add eax, 0xA64
        W32(c.esp + 0x20u, c.esp);  // 006ECD95 mov [esp+0x20], esp
        Push(c, c.eax);  // 006ECD99 push eax
        CallAt(c, 0x0019BA60, 0x006ECD9F);  // 006ECD9A call 0x0019BA60
        c.eax = R32(0x921FDCu);  // 006ECD9F mov eax, [0x00921FDC]
        c.esp = c.esp + 0x8u;  // 006ECDA4 add esp, 0x08
    }
    if (uint32_t(R8(c.esp + 0x18u)) != 0x1u) goto loc_006ECDE3;  // 006ECDAC jnz 0x006ECDE3
    c.edx = R32(c.eax + 0xA60u);  // 006ECDAE mov edx, [eax+0xA60]
    Push(c, c.ecx);  // 006ECDB4 push ecx
    c.ecx = c.esp;  // 006ECDB5 mov ecx, esp
    W32(c.ecx, c.edx);  // 006ECDB7 mov [ecx], edx
    c.eax = R32(0x921FDCu);  // 006ECDB9 mov eax, [0x00921FDC]
    c.eax = c.eax + 0xA64u;  // 006ECDBE add eax, 0xA64
    W32(c.esp + 0x20u, c.esp);  // 006ECDC3 mov [esp+0x20], esp
    Push(c, c.eax);  // 006ECDC7 push eax
    CallAt(c, 0x0019BA60, 0x006ECDCD);  // 006ECDC8 call 0x0019BA60
    c.ecx = R32(0x921FDCu);  // 006ECDCD mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0xA60u);  // 006ECDD3 mov edx, [ecx+0xA60]
    Push(c, c.edx);  // 006ECDD9 push edx
    CallAt(c, R32(0x922540u), 0x006ECDE0);  // 006ECDDA call [0x00922540]
    c.esp = c.esp + 0xCu;  // 006ECDE0 add esp, 0x0C
loc_006ECDE3:
    c.ecx = R32(c.esp + 0x24u);  // 006ECDE3 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 006ECDE7 pop edi
    c.esi = Pop(c);  // 006ECDE8 pop esi
    c.ebp = Pop(c);  // 006ECDE9 pop ebp
    W32(c.fs_base, c.ecx);  // 006ECDEA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006ECDF1 pop ebx
    c.esp = c.esp + 0x20u;  // 006ECDF2 add esp, 0x20
    return Ret(c);  // 006ECDF5 ret
}

// BroLvl_mons1_CleanupRail (006F7BB0): calls Scr_HashName ("cleanup rail"), the script interface's Scr_QueueNotify, ScrIface_Jump9E8, ScriptKeyTable_GetArray, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_IsSentient, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_Delete, ScrIface_Jump9E8, ScriptKeyTable_GetArray, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_IsSentient, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_Delete, ScrIface_Jump9E8, ScriptKeyTable_GetArray, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_IsSentient, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_Delete, ScrIface_Jump9E8, ScriptKeyTable_GetArray, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_IsSentient, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_Delete (2 times) (notify hash 0x2D315AF3)
void BroLvl_mons1_CleanupRail(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 006F7BB0 push ecx
    Push(c, c.ebx);  // 006F7BB1 push ebx
    Push(c, c.ebp);  // 006F7BB2 push ebp
    Push(c, c.esi);  // 006F7BB3 push esi
    c.esi = R32(0x921FDCu);  // 006F7BB4 mov esi, [0x00921FDC]
    ua = c.esi;
    Push(c, c.edi);  // 006F7BBC push edi
    if (ua != 0) {  // 006F7BBD jz 0x006F7BC4
        c.esi = c.esi + 0x4u;  // 006F7BBF add esi, 0x04
        goto loc_006F7BC6;  // 006F7BC2 jmp 0x006F7BC6
    }
    c.esi = 0u;  // 006F7BC4 xor esi, esi
loc_006F7BC6:
    c.eax = c.esp + 0x10u;  // 006F7BC6 lea eax, [esp+0x10]
    Push(c, 0x81B92Cu);  // 006F7BCA push 0x81B92C
    Push(c, c.eax);  // 006F7BCF push eax
    CallAt(c, 0x0011D890, 0x006F7BD5);  // 006F7BD0 call 0x0011D890
    c.ecx = R32(c.eax);  // 006F7BD5 mov ecx, [eax]
    c.edx = R32(c.esi);  // 006F7BD7 mov edx, [esi]
    Push(c, c.ecx);  // 006F7BD9 push ecx
    Push(c, c.edx);  // 006F7BDA push edx
    CallAt(c, R32(0x9221A4u), 0x006F7BE1);  // 006F7BDB call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 006F7BE1 add esp, 0x10
    c.ebx = 0u;  // 006F7BE4 xor ebx, ebx
    c.edi = 0x1u;  // 006F7BE6 mov edi, 0x01
    goto loc_006F7BF0;  // 006F7BEB jmp 0x006F7BF0
loc_006F7BF0:
    c.eax = R32(0x921FDCu);  // 006F7BF0 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA3Cu);  // 006F7BF5 mov eax, [eax+0xA3C]
    Push(c, c.eax);  // 006F7BFB push eax
    CallAt(c, 0x0011DB20, 0x006F7C01);  // 006F7BFC call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F7C01 add esp, 0x04
    if (c.eax == 0) {  // 006F7C06 jnz 0x006F7C0D
        c.eax = 0x922E94u;  // 006F7C08 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F7C0D push 0x2D315AF3
    c.ecx = c.eax;  // 006F7C12 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F7C19);  // 006F7C14 call 0x0045CD50
    c.edx = R32(c.eax + 0x8u);  // 006F7C19 mov edx, [eax+0x08]
    c.ecx = c.edi - 0x1u;  // 006F7C1C lea ecx, [edi-0x01]
    if (int32_t(c.ecx) >= int32_t(c.edx)) goto loc_006F7D29;  // 006F7C21 jnl 0x006F7D29
    c.edx = R32(0x921FDCu);  // 006F7C27 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA3Cu);  // 006F7C2D mov eax, [edx+0xA3C]
    Push(c, c.eax);  // 006F7C33 push eax
    CallAt(c, 0x0011DB20, 0x006F7C39);  // 006F7C34 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F7C39 add esp, 0x04
    if (c.eax == 0) {  // 006F7C3E jnz 0x006F7C45
        c.eax = 0x922E94u;  // 006F7C40 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F7C45 push 0x2D315AF3
    c.ecx = c.eax;  // 006F7C4A mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F7C51);  // 006F7C4C call 0x0045CD50
    c.esi = c.eax;  // 006F7C51 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 006F7C53 mov eax, [esi+0x08]
    c.ebp = c.edi - 0x1u;  // 006F7C56 lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 006F7C5B jb 0x006F7C69
        c.eax = c.edi + 0x3u;  // 006F7C5D lea eax, [edi+0x03]
        Push(c, c.eax);  // 006F7C60 push eax
        Push(c, c.edi);  // 006F7C61 push edi
        c.ecx = c.esi;  // 006F7C62 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F7C69);  // 006F7C64 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F7C69 mov eax, [esi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 006F7C6B mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 006F7C6E add eax, ebx
    Push(c, c.ecx);  // 006F7C70 push ecx
    CallAt(c, R32(0x922214u), 0x006F7C77);  // 006F7C71 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F7C77 add esp, 0x04
    if (c.eax == 0) goto loc_006F7D20;  // 006F7C7C jz 0x006F7D20
    c.edx = R32(0x921FDCu);  // 006F7C82 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA3Cu);  // 006F7C88 mov eax, [edx+0xA3C]
    Push(c, c.eax);  // 006F7C8E push eax
    CallAt(c, 0x0011DB20, 0x006F7C94);  // 006F7C8F call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F7C94 add esp, 0x04
    if (c.eax == 0) {  // 006F7C99 jnz 0x006F7CA0
        c.eax = 0x922E94u;  // 006F7C9B mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F7CA0 push 0x2D315AF3
    c.ecx = c.eax;  // 006F7CA5 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F7CAC);  // 006F7CA7 call 0x0045CD50
    c.esi = c.eax;  // 006F7CAC mov esi, eax
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 006F7CB1 jb 0x006F7CBF
        c.eax = c.edi + 0x3u;  // 006F7CB3 lea eax, [edi+0x03]
        Push(c, c.eax);  // 006F7CB6 push eax
        Push(c, c.edi);  // 006F7CB7 push edi
        c.ecx = c.esi;  // 006F7CB8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F7CBF);  // 006F7CBA call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F7CBF mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 006F7CC1 add eax, ebx
    c.eax = R32(c.eax);  // 006F7CC3 mov eax, [eax]
    Push(c, c.eax);  // 006F7CC5 push eax
    CallAt(c, R32(0x922220u), 0x006F7CCC);  // 006F7CC6 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 006F7CCC add esp, 0x04
    if (c.eax != 0) goto loc_006F7D20;  // 006F7CD1 jnz 0x006F7D20
    c.ecx = R32(0x921FDCu);  // 006F7CD3 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA3Cu);  // 006F7CD9 mov eax, [ecx+0xA3C]
    Push(c, c.eax);  // 006F7CDF push eax
    CallAt(c, 0x0011DB20, 0x006F7CE5);  // 006F7CE0 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F7CE5 add esp, 0x04
    if (c.eax == 0) {  // 006F7CEA jnz 0x006F7CF1
        c.eax = 0x922E94u;  // 006F7CEC mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F7CF1 push 0x2D315AF3
    c.ecx = c.eax;  // 006F7CF6 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F7CFD);  // 006F7CF8 call 0x0045CD50
    c.esi = c.eax;  // 006F7CFD mov esi, eax
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 006F7D02 jb 0x006F7D10
        c.edx = c.edi + 0x3u;  // 006F7D04 lea edx, [edi+0x03]
        Push(c, c.edx);  // 006F7D07 push edx
        Push(c, c.edi);  // 006F7D08 push edi
        c.ecx = c.esi;  // 006F7D09 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F7D10);  // 006F7D0B call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F7D10 mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 006F7D12 add eax, ebx
    c.eax = R32(c.eax);  // 006F7D14 mov eax, [eax]
    Push(c, c.eax);  // 006F7D16 push eax
    CallAt(c, R32(0x922540u), 0x006F7D1D);  // 006F7D17 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006F7D1D add esp, 0x04
loc_006F7D20:
    c.edi = c.edi + 1u;  // 006F7D20 inc edi
    c.ebx = c.ebx + 0x4u;  // 006F7D21 add ebx, 0x04
    goto loc_006F7BF0;  // 006F7D24 jmp 0x006F7BF0
loc_006F7D29:
    c.ebx = 0u;  // 006F7D29 xor ebx, ebx
    c.edi = 0x1u;  // 006F7D2B mov edi, 0x01
loc_006F7D30:
    c.ecx = R32(0x921FDCu);  // 006F7D30 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x9CCu);  // 006F7D36 mov eax, [ecx+0x9CC]
    Push(c, c.eax);  // 006F7D3C push eax
    CallAt(c, 0x0011DB20, 0x006F7D42);  // 006F7D3D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F7D42 add esp, 0x04
    if (c.eax == 0) {  // 006F7D47 jnz 0x006F7D4E
        c.eax = 0x922E94u;  // 006F7D49 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F7D4E push 0x2D315AF3
    c.ecx = c.eax;  // 006F7D53 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F7D5A);  // 006F7D55 call 0x0045CD50
    c.ecx = R32(c.eax + 0x8u);  // 006F7D5A mov ecx, [eax+0x08]
    c.edx = c.edi - 0x1u;  // 006F7D5D lea edx, [edi-0x01]
    if (int32_t(c.edx) >= int32_t(c.ecx)) goto loc_006F7E69;  // 006F7D62 jnl 0x006F7E69
    c.eax = R32(0x921FDCu);  // 006F7D68 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9CCu);  // 006F7D6D mov eax, [eax+0x9CC]
    Push(c, c.eax);  // 006F7D73 push eax
    CallAt(c, 0x0011DB20, 0x006F7D79);  // 006F7D74 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F7D79 add esp, 0x04
    if (c.eax == 0) {  // 006F7D7E jnz 0x006F7D85
        c.eax = 0x922E94u;  // 006F7D80 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F7D85 push 0x2D315AF3
    c.ecx = c.eax;  // 006F7D8A mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F7D91);  // 006F7D8C call 0x0045CD50
    c.esi = c.eax;  // 006F7D91 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 006F7D93 mov eax, [esi+0x08]
    c.ebp = c.edi - 0x1u;  // 006F7D96 lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 006F7D9B jb 0x006F7DA9
        c.ecx = c.edi + 0x3u;  // 006F7D9D lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 006F7DA0 push ecx
        Push(c, c.edi);  // 006F7DA1 push edi
        c.ecx = c.esi;  // 006F7DA2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F7DA9);  // 006F7DA4 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F7DA9 mov eax, [esi]
    c.edx = R32(c.eax + c.ebx * 1);  // 006F7DAB mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 006F7DAE add eax, ebx
    Push(c, c.edx);  // 006F7DB0 push edx
    CallAt(c, R32(0x922214u), 0x006F7DB7);  // 006F7DB1 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F7DB7 add esp, 0x04
    if (c.eax == 0) goto loc_006F7E60;  // 006F7DBC jz 0x006F7E60
    c.eax = R32(0x921FDCu);  // 006F7DC2 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9CCu);  // 006F7DC7 mov eax, [eax+0x9CC]
    Push(c, c.eax);  // 006F7DCD push eax
    CallAt(c, 0x0011DB20, 0x006F7DD3);  // 006F7DCE call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F7DD3 add esp, 0x04
    if (c.eax == 0) {  // 006F7DD8 jnz 0x006F7DDF
        c.eax = 0x922E94u;  // 006F7DDA mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F7DDF push 0x2D315AF3
    c.ecx = c.eax;  // 006F7DE4 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F7DEB);  // 006F7DE6 call 0x0045CD50
    c.esi = c.eax;  // 006F7DEB mov esi, eax
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 006F7DF0 jb 0x006F7DFE
        c.ecx = c.edi + 0x3u;  // 006F7DF2 lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 006F7DF5 push ecx
        Push(c, c.edi);  // 006F7DF6 push edi
        c.ecx = c.esi;  // 006F7DF7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F7DFE);  // 006F7DF9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F7DFE mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 006F7E00 add eax, ebx
    c.eax = R32(c.eax);  // 006F7E02 mov eax, [eax]
    Push(c, c.eax);  // 006F7E04 push eax
    CallAt(c, R32(0x922220u), 0x006F7E0B);  // 006F7E05 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 006F7E0B add esp, 0x04
    if (c.eax != 0) goto loc_006F7E60;  // 006F7E10 jnz 0x006F7E60
    c.edx = R32(0x921FDCu);  // 006F7E12 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9CCu);  // 006F7E18 mov eax, [edx+0x9CC]
    Push(c, c.eax);  // 006F7E1E push eax
    CallAt(c, 0x0011DB20, 0x006F7E24);  // 006F7E1F call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F7E24 add esp, 0x04
    if (c.eax == 0) {  // 006F7E29 jnz 0x006F7E30
        c.eax = 0x922E94u;  // 006F7E2B mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F7E30 push 0x2D315AF3
    c.ecx = c.eax;  // 006F7E35 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F7E3C);  // 006F7E37 call 0x0045CD50
    c.esi = c.eax;  // 006F7E3C mov esi, eax
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 006F7E41 jb 0x006F7E4F
        c.eax = c.edi + 0x3u;  // 006F7E43 lea eax, [edi+0x03]
        Push(c, c.eax);  // 006F7E46 push eax
        Push(c, c.edi);  // 006F7E47 push edi
        c.ecx = c.esi;  // 006F7E48 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F7E4F);  // 006F7E4A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F7E4F mov eax, [esi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 006F7E51 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 006F7E54 add eax, ebx
    Push(c, c.ecx);  // 006F7E56 push ecx
    CallAt(c, R32(0x922540u), 0x006F7E5D);  // 006F7E57 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006F7E5D add esp, 0x04
loc_006F7E60:
    c.edi = c.edi + 1u;  // 006F7E60 inc edi
    c.ebx = c.ebx + 0x4u;  // 006F7E61 add ebx, 0x04
    goto loc_006F7D30;  // 006F7E64 jmp 0x006F7D30
loc_006F7E69:
    c.ebp = 0u;  // 006F7E69 xor ebp, ebp
    c.edi = 0x1u;  // 006F7E6B mov edi, 0x01
loc_006F7E70:
    c.edx = R32(0x921FDCu);  // 006F7E70 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x88Cu);  // 006F7E76 mov eax, [edx+0x88C]
    Push(c, c.eax);  // 006F7E7C push eax
    CallAt(c, 0x0011DB20, 0x006F7E82);  // 006F7E7D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F7E82 add esp, 0x04
    if (c.eax == 0) {  // 006F7E87 jnz 0x006F7E8E
        c.eax = 0x922E94u;  // 006F7E89 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F7E8E push 0x2D315AF3
    c.ecx = c.eax;  // 006F7E93 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F7E9A);  // 006F7E95 call 0x0045CD50
    c.edx = R32(c.eax + 0x8u);  // 006F7E9A mov edx, [eax+0x08]
    c.ecx = c.edi - 0x1u;  // 006F7E9D lea ecx, [edi-0x01]
    if (int32_t(c.ecx) >= int32_t(c.edx)) goto loc_006F7FB2;  // 006F7EA2 jnl 0x006F7FB2
    if (c.ecx == 0x2u) goto loc_006F7FA9;  // 006F7EAB jz 0x006F7FA9
    c.eax = R32(0x921FDCu);  // 006F7EB1 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x88Cu);  // 006F7EB6 mov eax, [eax+0x88C]
    Push(c, c.eax);  // 006F7EBC push eax
    CallAt(c, 0x0011DB20, 0x006F7EC2);  // 006F7EBD call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F7EC2 add esp, 0x04
    if (c.eax == 0) {  // 006F7EC7 jnz 0x006F7ECE
        c.eax = 0x922E94u;  // 006F7EC9 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F7ECE push 0x2D315AF3
    c.ecx = c.eax;  // 006F7ED3 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F7EDA);  // 006F7ED5 call 0x0045CD50
    c.esi = c.eax;  // 006F7EDA mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 006F7EDC mov eax, [esi+0x08]
    c.ebx = c.edi - 0x1u;  // 006F7EDF lea ebx, [edi-0x01]
    if (c.ebx >= c.eax) {  // 006F7EE4 jb 0x006F7EF2
        c.ecx = c.edi + 0x3u;  // 006F7EE6 lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 006F7EE9 push ecx
        Push(c, c.edi);  // 006F7EEA push edi
        c.ecx = c.esi;  // 006F7EEB mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F7EF2);  // 006F7EED call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F7EF2 mov eax, [esi]
    c.edx = R32(c.eax + c.ebp * 1);  // 006F7EF4 mov edx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 006F7EF7 add eax, ebp
    Push(c, c.edx);  // 006F7EF9 push edx
    CallAt(c, R32(0x922214u), 0x006F7F00);  // 006F7EFA call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F7F00 add esp, 0x04
    if (c.eax == 0) goto loc_006F7FA9;  // 006F7F05 jz 0x006F7FA9
    c.eax = R32(0x921FDCu);  // 006F7F0B mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x88Cu);  // 006F7F10 mov eax, [eax+0x88C]
    Push(c, c.eax);  // 006F7F16 push eax
    CallAt(c, 0x0011DB20, 0x006F7F1C);  // 006F7F17 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F7F1C add esp, 0x04
    if (c.eax == 0) {  // 006F7F21 jnz 0x006F7F28
        c.eax = 0x922E94u;  // 006F7F23 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F7F28 push 0x2D315AF3
    c.ecx = c.eax;  // 006F7F2D mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F7F34);  // 006F7F2F call 0x0045CD50
    c.esi = c.eax;  // 006F7F34 mov esi, eax
    if (c.ebx >= R32(c.esi + 0x8u)) {  // 006F7F39 jb 0x006F7F47
        c.ecx = c.edi + 0x3u;  // 006F7F3B lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 006F7F3E push ecx
        Push(c, c.edi);  // 006F7F3F push edi
        c.ecx = c.esi;  // 006F7F40 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F7F47);  // 006F7F42 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F7F47 mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 006F7F49 add eax, ebp
    c.eax = R32(c.eax);  // 006F7F4B mov eax, [eax]
    Push(c, c.eax);  // 006F7F4D push eax
    CallAt(c, R32(0x922220u), 0x006F7F54);  // 006F7F4E call [0x00922220]
    c.esp = c.esp + 0x4u;  // 006F7F54 add esp, 0x04
    if (c.eax != 0) goto loc_006F7FA9;  // 006F7F59 jnz 0x006F7FA9
    c.edx = R32(0x921FDCu);  // 006F7F5B mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x88Cu);  // 006F7F61 mov eax, [edx+0x88C]
    Push(c, c.eax);  // 006F7F67 push eax
    CallAt(c, 0x0011DB20, 0x006F7F6D);  // 006F7F68 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F7F6D add esp, 0x04
    if (c.eax == 0) {  // 006F7F72 jnz 0x006F7F79
        c.eax = 0x922E94u;  // 006F7F74 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F7F79 push 0x2D315AF3
    c.ecx = c.eax;  // 006F7F7E mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F7F85);  // 006F7F80 call 0x0045CD50
    c.esi = c.eax;  // 006F7F85 mov esi, eax
    if (c.ebx >= R32(c.esi + 0x8u)) {  // 006F7F8A jb 0x006F7F98
        c.eax = c.edi + 0x3u;  // 006F7F8C lea eax, [edi+0x03]
        Push(c, c.eax);  // 006F7F8F push eax
        Push(c, c.edi);  // 006F7F90 push edi
        c.ecx = c.esi;  // 006F7F91 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F7F98);  // 006F7F93 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F7F98 mov eax, [esi]
    c.ecx = R32(c.eax + c.ebp * 1);  // 006F7F9A mov ecx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 006F7F9D add eax, ebp
    Push(c, c.ecx);  // 006F7F9F push ecx
    CallAt(c, R32(0x922540u), 0x006F7FA6);  // 006F7FA0 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006F7FA6 add esp, 0x04
loc_006F7FA9:
    c.edi = c.edi + 1u;  // 006F7FA9 inc edi
    c.ebp = c.ebp + 0x4u;  // 006F7FAA add ebp, 0x04
    goto loc_006F7E70;  // 006F7FAD jmp 0x006F7E70
loc_006F7FB2:
    c.edx = R32(0x921FDCu);  // 006F7FB2 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA8Cu);  // 006F7FB8 mov eax, [edx+0xA8C]
    Push(c, c.eax);  // 006F7FBE push eax
    CallAt(c, R32(0x922214u), 0x006F7FC5);  // 006F7FBF call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F7FC5 add esp, 0x04
    if (c.eax == 0) goto loc_006F8119;  // 006F7FCA jz 0x006F8119
    c.ebx = 0u;  // 006F7FD0 xor ebx, ebx
    c.edi = 0x1u;  // 006F7FD2 mov edi, 0x01
    goto loc_006F7FE0;  // 006F7FD7 jmp 0x006F7FE0
loc_006F7FE0:
    c.ecx = R32(0x921FDCu);  // 006F7FE0 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA3Cu);  // 006F7FE6 mov eax, [ecx+0xA3C]
    Push(c, c.eax);  // 006F7FEC push eax
    CallAt(c, 0x0011DB20, 0x006F7FF2);  // 006F7FED call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F7FF2 add esp, 0x04
    if (c.eax == 0) {  // 006F7FF7 jnz 0x006F7FFE
        c.eax = 0x922E94u;  // 006F7FF9 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F7FFE push 0x2D315AF3
    c.ecx = c.eax;  // 006F8003 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F800A);  // 006F8005 call 0x0045CD50
    c.ecx = R32(c.eax + 0x8u);  // 006F800A mov ecx, [eax+0x08]
    c.edx = c.edi - 0x1u;  // 006F800D lea edx, [edi-0x01]
    if (int32_t(c.edx) >= int32_t(c.ecx)) goto loc_006F8119;  // 006F8012 jnl 0x006F8119
    c.eax = R32(0x921FDCu);  // 006F8018 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA3Cu);  // 006F801D mov eax, [eax+0xA3C]
    Push(c, c.eax);  // 006F8023 push eax
    CallAt(c, 0x0011DB20, 0x006F8029);  // 006F8024 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F8029 add esp, 0x04
    if (c.eax == 0) {  // 006F802E jnz 0x006F8035
        c.eax = 0x922E94u;  // 006F8030 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F8035 push 0x2D315AF3
    c.ecx = c.eax;  // 006F803A mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F8041);  // 006F803C call 0x0045CD50
    c.esi = c.eax;  // 006F8041 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 006F8043 mov eax, [esi+0x08]
    c.ebp = c.edi - 0x1u;  // 006F8046 lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 006F804B jb 0x006F8059
        c.ecx = c.edi + 0x3u;  // 006F804D lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 006F8050 push ecx
        Push(c, c.edi);  // 006F8051 push edi
        c.ecx = c.esi;  // 006F8052 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F8059);  // 006F8054 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F8059 mov eax, [esi]
    c.edx = R32(c.eax + c.ebx * 1);  // 006F805B mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 006F805E add eax, ebx
    Push(c, c.edx);  // 006F8060 push edx
    CallAt(c, R32(0x922214u), 0x006F8067);  // 006F8061 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F8067 add esp, 0x04
    if (c.eax == 0) goto loc_006F8110;  // 006F806C jz 0x006F8110
    c.eax = R32(0x921FDCu);  // 006F8072 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA3Cu);  // 006F8077 mov eax, [eax+0xA3C]
    Push(c, c.eax);  // 006F807D push eax
    CallAt(c, 0x0011DB20, 0x006F8083);  // 006F807E call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F8083 add esp, 0x04
    if (c.eax == 0) {  // 006F8088 jnz 0x006F808F
        c.eax = 0x922E94u;  // 006F808A mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F808F push 0x2D315AF3
    c.ecx = c.eax;  // 006F8094 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F809B);  // 006F8096 call 0x0045CD50
    c.esi = c.eax;  // 006F809B mov esi, eax
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 006F80A0 jb 0x006F80AE
        c.ecx = c.edi + 0x3u;  // 006F80A2 lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 006F80A5 push ecx
        Push(c, c.edi);  // 006F80A6 push edi
        c.ecx = c.esi;  // 006F80A7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F80AE);  // 006F80A9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F80AE mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 006F80B0 add eax, ebx
    c.eax = R32(c.eax);  // 006F80B2 mov eax, [eax]
    Push(c, c.eax);  // 006F80B4 push eax
    CallAt(c, R32(0x922220u), 0x006F80BB);  // 006F80B5 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 006F80BB add esp, 0x04
    if (c.eax != 0) goto loc_006F8110;  // 006F80C0 jnz 0x006F8110
    c.edx = R32(0x921FDCu);  // 006F80C2 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA3Cu);  // 006F80C8 mov eax, [edx+0xA3C]
    Push(c, c.eax);  // 006F80CE push eax
    CallAt(c, 0x0011DB20, 0x006F80D4);  // 006F80CF call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F80D4 add esp, 0x04
    if (c.eax == 0) {  // 006F80D9 jnz 0x006F80E0
        c.eax = 0x922E94u;  // 006F80DB mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F80E0 push 0x2D315AF3
    c.ecx = c.eax;  // 006F80E5 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F80EC);  // 006F80E7 call 0x0045CD50
    c.esi = c.eax;  // 006F80EC mov esi, eax
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 006F80F1 jb 0x006F80FF
        c.eax = c.edi + 0x3u;  // 006F80F3 lea eax, [edi+0x03]
        Push(c, c.eax);  // 006F80F6 push eax
        Push(c, c.edi);  // 006F80F7 push edi
        c.ecx = c.esi;  // 006F80F8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F80FF);  // 006F80FA call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F80FF mov eax, [esi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 006F8101 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 006F8104 add eax, ebx
    Push(c, c.ecx);  // 006F8106 push ecx
    CallAt(c, R32(0x922540u), 0x006F810D);  // 006F8107 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006F810D add esp, 0x04
loc_006F8110:
    c.edi = c.edi + 1u;  // 006F8110 inc edi
    c.ebx = c.ebx + 0x4u;  // 006F8111 add ebx, 0x04
    goto loc_006F7FE0;  // 006F8114 jmp 0x006F7FE0
loc_006F8119:
    c.edx = R32(0x921FDCu);  // 006F8119 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x974u);  // 006F811F mov eax, [edx+0x974]
    Push(c, c.eax);  // 006F8125 push eax
    CallAt(c, R32(0x922540u), 0x006F812C);  // 006F8126 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006F812C add esp, 0x04
    c.edi = Pop(c);  // 006F812F pop edi
    c.esi = Pop(c);  // 006F8130 pop esi
    c.ebp = Pop(c);  // 006F8131 pop ebp
    c.ebx = Pop(c);  // 006F8132 pop ebx
    c.ecx = Pop(c);  // 006F8133 pop ecx
    return Ret(c);  // 006F8134 ret
}

// BroLvl_mons1_Start_JeepCrashFlash (006FE9D0): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_SetHealth, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's Scr_EntSetModel ("c_1stInffall_Multi_4M"), the script interface's ScrEnt_SetAnimname ("driver"), ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, the script interface's GScr_UseAnimTree, the script interface's GScr_LinkToTagWithOffset ("tag_driver"), the script interface's ScrEnt_SetAnimname ("ai_passenger"), the script interface's GScr_GetTagOrigin ("tag_passenger"), the script interface's GScr_GetTagAngles ("tag_passenger"), the script interface's GScr_LinkToTagWithOffset ("tag_passenger"), the script interface's GScr_SetEntFlag4000000, the script interface's Scr_EntSetModel ("c_1stInffall_Multi_4M"), the script interface's ScrEnt_SetAnimname ("gunner"), ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, the script interface's GScr_UseAnimTree, the script interface's GScr_LinkToTagWithOffset ("tag_passenger2"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_mons1_JeepCrashFlash; in an SEH frame, its script strings released
void BroLvl_mons1_Start_JeepCrashFlash(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006FE9D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006FE9D6 push 0xFFFFFFFF
    Push(c, 0x3622C0u);  // 006FE9D8 push 0x3622C0
    Push(c, c.eax);  // 006FE9DD push eax
    c.eax = R32(0x921FDCu);  // 006FE9DE mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 006FE9E3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 006FE9EA sub esp, 0x28
    Push(c, c.ebx);  // 006FE9ED push ebx
    Push(c, c.ebp);  // 006FE9EE push ebp
    Push(c, c.esi);  // 006FE9EF push esi
    c.esi = R32(c.eax + 0x88Cu);  // 006FE9F0 mov esi, [eax+0x88C]
    Push(c, c.edi);  // 006FE9F6 push edi
    Push(c, 0xCu);  // 006FE9F7 push 0x0C
    CallAt(c, R32(0x922928u), 0x006FE9FF);  // 006FE9F9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006FE9FF add esp, 0x04
    if (c.eax != 0) {  // 006FEA04 jz 0x006FEA18
        W32(c.eax, 0x7F5BA0u);  // 006FEA06 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D4220u);  // 006FEA0C mov dword ptr [eax+0x04], 0x6D4220
        W32(c.eax + 0x8u, c.esi);  // 006FEA13 mov [eax+0x08], esi
        goto loc_006FEA1A;  // 006FEA16 jmp 0x006FEA1A
    }
    c.eax = 0u;  // 006FEA18 xor eax, eax
loc_006FEA1A:
    Push(c, 0x0u);  // 006FEA1A push 0x00
    Push(c, c.eax);  // 006FEA1C push eax
    Push(c, c.esi);  // 006FEA1D push esi
    Push(c, 0x0u);  // 006FEA1E push 0x00
    Push(c, 0x0u);  // 006FEA20 push 0x00
    Push(c, 0x0u);  // 006FEA22 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006FEA2A);  // 006FEA24 call [0x0092216C]
    c.ecx = R32(0x921FDCu);  // 006FEA2A mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x88Cu);  // 006FEA30 mov edx, [ecx+0x88C]
    Push(c, 0x989680u);  // 006FEA36 push 0x989680
    Push(c, c.edx);  // 006FEA3B push edx
    CallAt(c, R32(0x922B94u), 0x006FEA42);  // 006FEA3C call [0x00922B94]
    c.eax = R32(0x921FDCu);  // 006FEA42 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x88Cu);  // 006FEA47 mov eax, [eax+0x88C]
    Push(c, c.eax);  // 006FEA4D push eax
    CallAt(c, 0x0011DB20, 0x006FEA53);  // 006FEA4E call 0x0011DB20
    c.esp = c.esp + 0x24u;  // 006FEA53 add esp, 0x24
    if (c.eax == 0) {  // 006FEA58 jnz 0x006FEA5F
        c.eax = 0x922E94u;  // 006FEA5A mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006FEA5F push 0x2D315AF3
    c.ecx = c.eax;  // 006FEA64 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006FEA6B);  // 006FEA66 call 0x0045CD50
    c.esi = c.eax;  // 006FEA6B mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 006FEA6D mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 006FEA72 jnbe 0x006FEA7F
        Push(c, 0x4u);  // 006FEA74 push 0x04
        Push(c, 0x1u);  // 006FEA76 push 0x01
        c.ecx = c.esi;  // 006FEA78 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006FEA7F);  // 006FEA7A call 0x00015A90
    }
    c.ecx = R32(0x921FDCu);  // 006FEA7F mov ecx, [0x00921FDC]
    c.esi = R32(c.esi);  // 006FEA85 mov esi, [esi]
    c.eax = R32(c.ecx + 0x88Cu);  // 006FEA87 mov eax, [ecx+0x88C]
    c.ebx = R32(c.esi);  // 006FEA8D mov ebx, [esi]
    Push(c, c.eax);  // 006FEA8F push eax
    W32(c.esp + 0x18u, c.ebx);  // 006FEA90 mov [esp+0x18], ebx
    CallAt(c, 0x0011DB20, 0x006FEA99);  // 006FEA94 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006FEA99 add esp, 0x04
    if (c.eax == 0) {  // 006FEA9E jnz 0x006FEAA5
        c.eax = 0x922E94u;  // 006FEAA0 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006FEAA5 push 0x2D315AF3
    c.ecx = c.eax;  // 006FEAAA mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006FEAB1);  // 006FEAAC call 0x0045CD50
    c.esi = c.eax;  // 006FEAB1 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 006FEAB7 jnbe 0x006FEAC4
        Push(c, 0x5u);  // 006FEAB9 push 0x05
        Push(c, 0x2u);  // 006FEABB push 0x02
        c.ecx = c.esi;  // 006FEABD mov ecx, esi
        CallAt(c, 0x00015A90, 0x006FEAC4);  // 006FEABF call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006FEAC4 mov eax, [esi]
    c.edx = R32(0x921FDCu);  // 006FEAC6 mov edx, [0x00921FDC]
    c.ebp = R32(c.eax + 0x4u);  // 006FEACC mov ebp, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 006FEACF add eax, 0x04
    c.eax = R32(c.edx + 0x88Cu);  // 006FEAD2 mov eax, [edx+0x88C]
    Push(c, c.eax);  // 006FEAD8 push eax
    CallAt(c, 0x0011DB20, 0x006FEADE);  // 006FEAD9 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006FEADE add esp, 0x04
    if (c.eax == 0) {  // 006FEAE3 jnz 0x006FEAEA
        c.eax = 0x922E94u;  // 006FEAE5 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006FEAEA push 0x2D315AF3
    c.ecx = c.eax;  // 006FEAEF mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006FEAF6);  // 006FEAF1 call 0x0045CD50
    c.esi = c.eax;  // 006FEAF6 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 006FEAFC jnbe 0x006FEB09
        Push(c, 0x6u);  // 006FEAFE push 0x06
        Push(c, 0x3u);  // 006FEB00 push 0x03
        c.ecx = c.esi;  // 006FEB02 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006FEB09);  // 006FEB04 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006FEB09 mov eax, [esi]
    c.esi = R32(c.eax + 0x8u);  // 006FEB0B mov esi, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 006FEB0E add eax, 0x08
    c.eax = R32(0x921FDCu);  // 006FEB11 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x88Cu);  // 006FEB16 mov ecx, [eax+0x88C]
    Push(c, c.ecx);  // 006FEB1C push ecx
    c.edx = c.esp + 0x30u;  // 006FEB1D lea edx, [esp+0x30]
    Push(c, c.edx);  // 006FEB21 push edx
    W32(c.esp + 0x20u, c.esi);  // 006FEB22 mov [esp+0x20], esi
    CallAt(c, R32(0x922BA0u), 0x006FEB2C);  // 006FEB26 call [0x00922BA0]
    c.edx = R32(c.eax);  // 006FEB2C mov edx, [eax]
    Push(c, c.ecx);  // 006FEB2E push ecx
    c.ecx = c.esp;  // 006FEB2F mov ecx, esp
    W32(c.ecx, c.edx);  // 006FEB31 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 006FEB33 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006FEB36 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 006FEB39 mov [ecx+0x04], edx
    Push(c, c.ebx);  // 006FEB3C push ebx
    W32(c.ecx + 0x8u, c.eax);  // 006FEB3D mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x006FEB46);  // 006FEB40 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 006FEB46 add esp, 0x10
    Push(c, 0x81BE5Cu);  // 006FEB49 push 0x81BE5C
    c.ecx = c.esp + 0x14u;  // 006FEB4E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FEB57);  // 006FEB52 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 006FEB57 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006FEB5B push ecx
    Push(c, c.ebx);  // 006FEB5C push ebx
    W32(c.esp + 0x48u, 0x0u);  // 006FEB5D mov dword ptr [esp+0x48], 0x00
    CallAt(c, R32(0x922674u), 0x006FEB6B);  // 006FEB65 call [0x00922674]
    c.edi = c.edi | 0xFFFFFFFFu;  // 006FEB6B or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 006FEB6E add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006FEB71 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.edi);  // 006FEB75 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x006FEB7E);  // 006FEB79 call 0x0011D640
    Push(c, 0x7FC068u);  // 006FEB7E push 0x7FC068
    c.ecx = c.esp + 0x14u;  // 006FEB83 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FEB8C);  // 006FEB87 call 0x0011EB50
    Push(c, c.ecx);  // 006FEB8C push ecx
    c.edx = c.esp + 0x14u;  // 006FEB8D lea edx, [esp+0x14]
    c.ecx = c.esp;  // 006FEB91 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 006FEB93 mov [esp+0x20], esp
    Push(c, c.edx);  // 006FEB97 push edx
    W32(c.esp + 0x48u, 0x1u);  // 006FEB98 mov dword ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D5E0, 0x006FEBA5);  // 006FEBA0 call 0x0011D5E0
    Push(c, c.ebx);  // 006FEBA5 push ebx
    CallAt(c, R32(0x922C44u), 0x006FEBAC);  // 006FEBA6 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006FEBAC add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006FEBAF lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.edi);  // 006FEBB3 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x006FEBBC);  // 006FEBB7 call 0x0011D640
    c.eax = c.esp + 0x10u;  // 006FEBBC lea eax, [esp+0x10]
    Push(c, c.eax);  // 006FEBC0 push eax
    c.ecx = c.esp + 0x18u;  // 006FEBC1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011A170, 0x006FEBCA);  // 006FEBC5 call 0x0011A170
    Push(c, c.eax);  // 006FEBCA push eax
    c.ecx = c.esp + 0x20u;  // 006FEBCB lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006FEBCF push ecx
    W32(c.esp + 0x48u, 0x2u);  // 006FEBD0 mov dword ptr [esp+0x48], 0x02
    CallAt(c, 0x0011D8B0, 0x006FEBDD);  // 006FEBD8 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 006FEBDD mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006FEBE3 add esp, 0x08
    Push(c, c.eax);  // 006FEBE6 push eax
    c.ecx = c.ecx + 0x238u;  // 006FEBE7 add ecx, 0x238
    CallAt(c, 0x00461120, 0x006FEBF2);  // 006FEBED call 0x00461120
    Push(c, c.eax);  // 006FEBF2 push eax
    Push(c, c.ebx);  // 006FEBF3 push ebx
    CallAt(c, R32(0x9225F0u), 0x006FEBFA);  // 006FEBF4 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006FEBFA add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006FEBFD lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.edi);  // 006FEC01 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x006FEC0A);  // 006FEC05 call 0x0011D640
    Push(c, 0x7F5C28u);  // 006FEC0A push 0x7F5C28
    c.ecx = c.esp + 0x14u;  // 006FEC0F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FEC18);  // 006FEC13 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006FEC18 xorps xmm0, xmm0
    W32(c.esp + 0x40u, 0x3u);  // 006FEC1B mov dword ptr [esp+0x40], 0x03
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006FEC23 movss [esp+0x20], xmm0
    c.edx = R32(0x921FDCu);  // 006FEC29 mov edx, [0x00921FDC]
    Push(c, 0x0u);  // 006FEC2F push 0x00
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006FEC31 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006FEC37 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006FEC3D movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006FEC43 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006FEC49 movss [esp+0x38], xmm0
    c.eax = R32(c.edx + 0x88Cu);  // 006FEC4F mov eax, [edx+0x88C]
    c.ecx = c.esp + 0x24u;  // 006FEC55 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006FEC59 push ecx
    c.edx = c.esp + 0x34u;  // 006FEC5A lea edx, [esp+0x34]
    Push(c, c.edx);  // 006FEC5E push edx
    c.ecx = c.esp + 0x1Cu;  // 006FEC5F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006FEC63 push ecx
    Push(c, c.eax);  // 006FEC64 push eax
    Push(c, c.ebx);  // 006FEC65 push ebx
    CallAt(c, R32(0x9224F4u), 0x006FEC6C);  // 006FEC66 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006FEC6C add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006FEC6F lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.edi);  // 006FEC73 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x006FEC7C);  // 006FEC77 call 0x0011D640
    Push(c, 0x812E54u);  // 006FEC7C push 0x812E54
    c.ecx = c.esp + 0x14u;  // 006FEC81 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FEC8A);  // 006FEC85 call 0x0011EB50
    Push(c, c.ecx);  // 006FEC8A push ecx
    c.edx = c.esp + 0x14u;  // 006FEC8B lea edx, [esp+0x14]
    c.ecx = c.esp;  // 006FEC8F mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 006FEC91 mov [esp+0x20], esp
    Push(c, c.edx);  // 006FEC95 push edx
    W32(c.esp + 0x48u, 0x4u);  // 006FEC96 mov dword ptr [esp+0x48], 0x04
    CallAt(c, 0x0011D5E0, 0x006FECA3);  // 006FEC9E call 0x0011D5E0
    Push(c, c.ebp);  // 006FECA3 push ebp
    CallAt(c, R32(0x922C44u), 0x006FECAA);  // 006FECA4 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006FECAA add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006FECAD lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.edi);  // 006FECB1 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x006FECBA);  // 006FECB5 call 0x0011D640
    Push(c, 0x7F5C18u);  // 006FECBA push 0x7F5C18
    c.ecx = c.esp + 0x14u;  // 006FECBF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FECC8);  // 006FECC3 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006FECC8 mov eax, [0x00921FDC]
    LoadSS(c, 0, R32(0x922EB8u));  // 006FECCD movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.eax + 0x88Cu);  // 006FECD5 mov eax, [eax+0x88C]
    c.ecx = c.esp + 0x10u;  // 006FECDB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006FECDF push ecx
    c.edx = c.esp + 0x30u;  // 006FECE0 lea edx, [esp+0x30]
    Push(c, c.edx);  // 006FECE4 push edx
    Push(c, c.eax);  // 006FECE5 push eax
    W32(c.esp + 0x4Cu, 0x5u);  // 006FECE6 mov dword ptr [esp+0x4C], 0x05
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006FECEE movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006FECF4 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006FECFA movss [esp+0x40], xmm0
    CallAt(c, R32(0x92261Cu), 0x006FED06);  // 006FED00 call [0x0092261C]
    c.esp = c.esp + 0xCu;  // 006FED06 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 006FED09 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.edi);  // 006FED0D mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x006FED16);  // 006FED11 call 0x0011D640
    Push(c, 0x7F5C18u);  // 006FED16 push 0x7F5C18
    c.ecx = c.esp + 0x14u;  // 006FED1B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FED24);  // 006FED1F call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006FED24 mov eax, [0x00921FDC]
    LoadSS(c, 0, R32(0x922EB8u));  // 006FED29 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.eax + 0x88Cu);  // 006FED31 mov eax, [eax+0x88C]
    c.ecx = c.esp + 0x10u;  // 006FED37 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006FED3B push ecx
    c.edx = c.esp + 0x30u;  // 006FED3C lea edx, [esp+0x30]
    Push(c, c.edx);  // 006FED40 push edx
    Push(c, c.eax);  // 006FED41 push eax
    W32(c.esp + 0x4Cu, 0x6u);  // 006FED42 mov dword ptr [esp+0x4C], 0x06
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006FED4A movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006FED50 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006FED56 movss [esp+0x40], xmm0
    CallAt(c, R32(0x922620u), 0x006FED62);  // 006FED5C call [0x00922620]
    c.esp = c.esp + 0xCu;  // 006FED62 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 006FED65 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.edi);  // 006FED69 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x006FED72);  // 006FED6D call 0x0011D640
    Push(c, 0x7F5C18u);  // 006FED72 push 0x7F5C18
    c.ecx = c.esp + 0x14u;  // 006FED77 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FED80);  // 006FED7B call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006FED80 xorps xmm0, xmm0
    c.eax = R32(0x921FDCu);  // 006FED83 mov eax, [0x00921FDC]
    Push(c, 0x0u);  // 006FED88 push 0x00
    c.ecx = c.esp + 0x30u;  // 006FED8A lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006FED8E push ecx
    c.edx = c.esp + 0x28u;  // 006FED8F lea edx, [esp+0x28]
    Push(c, c.edx);  // 006FED93 push edx
    c.ecx = c.esp + 0x1Cu;  // 006FED94 lea ecx, [esp+0x1C]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006FED98 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006FED9E movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006FEDA4 movss [esp+0x40], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006FEDAA movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006FEDB0 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006FEDB6 movss [esp+0x34], xmm0
    c.eax = R32(c.eax + 0x88Cu);  // 006FEDBC mov eax, [eax+0x88C]
    Push(c, c.ecx);  // 006FEDC2 push ecx
    Push(c, c.eax);  // 006FEDC3 push eax
    Push(c, c.ebp);  // 006FEDC4 push ebp
    W32(c.esp + 0x58u, 0x7u);  // 006FEDC5 mov dword ptr [esp+0x58], 0x07
    CallAt(c, R32(0x9224F4u), 0x006FEDD3);  // 006FEDCD call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006FEDD3 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006FEDD6 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.edi);  // 006FEDDA mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x006FEDE3);  // 006FEDDE call 0x0011D640
    Push(c, c.ebp);  // 006FEDE3 push ebp
    CallAt(c, R32(0x922A40u), 0x006FEDEA);  // 006FEDE4 call [0x00922A40]
    c.esp = c.esp + 0x4u;  // 006FEDEA add esp, 0x04
    Push(c, 0x81BE5Cu);  // 006FEDED push 0x81BE5C
    c.ecx = c.esp + 0x14u;  // 006FEDF2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FEDFB);  // 006FEDF6 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 006FEDFB lea edx, [esp+0x10]
    Push(c, c.edx);  // 006FEDFF push edx
    Push(c, c.esi);  // 006FEE00 push esi
    W32(c.esp + 0x48u, 0x8u);  // 006FEE01 mov dword ptr [esp+0x48], 0x08
    CallAt(c, R32(0x922674u), 0x006FEE0F);  // 006FEE09 call [0x00922674]
    c.esp = c.esp + 0x8u;  // 006FEE0F add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006FEE12 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.edi);  // 006FEE16 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x006FEE1F);  // 006FEE1A call 0x0011D640
    Push(c, 0x7FC050u);  // 006FEE1F push 0x7FC050
    c.ecx = c.esp + 0x14u;  // 006FEE24 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FEE2D);  // 006FEE28 call 0x0011EB50
    Push(c, c.ecx);  // 006FEE2D push ecx
    c.eax = c.esp + 0x14u;  // 006FEE2E lea eax, [esp+0x14]
    c.ecx = c.esp;  // 006FEE32 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 006FEE34 mov [esp+0x20], esp
    Push(c, c.eax);  // 006FEE38 push eax
    W32(c.esp + 0x48u, 0x9u);  // 006FEE39 mov dword ptr [esp+0x48], 0x09
    CallAt(c, 0x0011D5E0, 0x006FEE46);  // 006FEE41 call 0x0011D5E0
    Push(c, c.esi);  // 006FEE46 push esi
    CallAt(c, R32(0x922C44u), 0x006FEE4D);  // 006FEE47 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006FEE4D add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006FEE50 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.edi);  // 006FEE54 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x006FEE5D);  // 006FEE58 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006FEE5D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006FEE61 push ecx
    c.ecx = c.esp + 0x1Cu;  // 006FEE62 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011A170, 0x006FEE6B);  // 006FEE66 call 0x0011A170
    Push(c, c.eax);  // 006FEE6B push eax
    c.edx = c.esp + 0x20u;  // 006FEE6C lea edx, [esp+0x20]
    Push(c, c.edx);  // 006FEE70 push edx
    W32(c.esp + 0x48u, 0xAu);  // 006FEE71 mov dword ptr [esp+0x48], 0x0A
    CallAt(c, 0x0011D8B0, 0x006FEE7E);  // 006FEE79 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 006FEE7E mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006FEE84 add esp, 0x08
    Push(c, c.eax);  // 006FEE87 push eax
    c.ecx = c.ecx + 0x238u;  // 006FEE88 add ecx, 0x238
    CallAt(c, 0x00461120, 0x006FEE93);  // 006FEE8E call 0x00461120
    Push(c, c.eax);  // 006FEE93 push eax
    Push(c, c.esi);  // 006FEE94 push esi
    CallAt(c, R32(0x9225F0u), 0x006FEE9B);  // 006FEE95 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006FEE9B add esp, 0x08
    W32(c.esp + 0x40u, c.edi);  // 006FEE9E mov [esp+0x40], edi
    c.ecx = c.esp + 0x14u;  // 006FEEA2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x006FEEAB);  // 006FEEA6 call 0x0011D640
    Push(c, 0x7F5C08u);  // 006FEEAB push 0x7F5C08
    c.ecx = c.esp + 0x14u;  // 006FEEB0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FEEB9);  // 006FEEB4 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006FEEB9 xorps xmm0, xmm0
    c.eax = R32(0x921FDCu);  // 006FEEBC mov eax, [0x00921FDC]
    Push(c, 0x0u);  // 006FEEC1 push 0x00
    c.ecx = c.esp + 0x30u;  // 006FEEC3 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006FEEC7 push ecx
    c.edx = c.esp + 0x28u;  // 006FEEC8 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006FEECC push edx
    c.ecx = c.esp + 0x1Cu;  // 006FEECD lea ecx, [esp+0x1C]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006FEED1 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006FEED7 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006FEEDD movss [esp+0x40], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006FEEE3 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006FEEE9 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006FEEEF movss [esp+0x34], xmm0
    c.eax = R32(c.eax + 0x88Cu);  // 006FEEF5 mov eax, [eax+0x88C]
    Push(c, c.ecx);  // 006FEEFB push ecx
    Push(c, c.eax);  // 006FEEFC push eax
    Push(c, c.esi);  // 006FEEFD push esi
    W32(c.esp + 0x58u, 0xBu);  // 006FEEFE mov dword ptr [esp+0x58], 0x0B
    CallAt(c, R32(0x9224F4u), 0x006FEF0C);  // 006FEF06 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006FEF0C add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006FEF0F lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.edi);  // 006FEF13 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x006FEF1C);  // 006FEF17 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006FEF1C mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x88Cu);  // 006FEF22 mov eax, [edx+0x88C]
    Push(c, c.eax);  // 006FEF28 push eax
    c.ecx = c.esp + 0x30u;  // 006FEF29 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006FEF2D push ecx
    CallAt(c, R32(0x922BA0u), 0x006FEF34);  // 006FEF2E call [0x00922BA0]
    Push(c, c.ecx);  // 006FEF34 push ecx
    c.ecx = R32(c.eax);  // 006FEF35 mov ecx, [eax]
    c.edx = c.esp;  // 006FEF37 mov edx, esp
    W32(c.edx, c.ecx);  // 006FEF39 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 006FEF3B mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006FEF3E mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 006FEF41 mov [edx+0x04], ecx
    Push(c, c.esi);  // 006FEF44 push esi
    W32(c.edx + 0x8u, c.eax);  // 006FEF45 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x006FEF4E);  // 006FEF48 call [0x00922BA4]
    Push(c, 0xCu);  // 006FEF4E push 0x0C
    CallAt(c, R32(0x922928u), 0x006FEF56);  // 006FEF50 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 006FEF56 add esp, 0x14
    ua = c.eax;
    c.edi = 0x6EB7B0u;  // 006FEF5B mov edi, 0x6EB7B0
    if (ua != 0) {  // 006FEF60 jz 0x006FEF70
        W32(c.eax, 0x7F5BA0u);  // 006FEF62 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 006FEF68 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.ebp);  // 006FEF6B mov [eax+0x08], ebp
        goto loc_006FEF72;  // 006FEF6E jmp 0x006FEF72
    }
    c.eax = 0u;  // 006FEF70 xor eax, eax
loc_006FEF72:
    Push(c, 0x0u);  // 006FEF72 push 0x00
    Push(c, c.eax);  // 006FEF74 push eax
    Push(c, c.ebp);  // 006FEF75 push ebp
    Push(c, 0x0u);  // 006FEF76 push 0x00
    Push(c, 0x0u);  // 006FEF78 push 0x00
    Push(c, 0x0u);  // 006FEF7A push 0x00
    CallAt(c, R32(0x92216Cu), 0x006FEF82);  // 006FEF7C call [0x0092216C]
    Push(c, 0xCu);  // 006FEF82 push 0x0C
    CallAt(c, R32(0x922928u), 0x006FEF8A);  // 006FEF84 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006FEF8A add esp, 0x1C
    if (c.eax != 0) {  // 006FEF8F jz 0x006FEF9F
        W32(c.eax, 0x7F5BA0u);  // 006FEF91 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 006FEF97 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 006FEF9A mov [eax+0x08], esi
        goto loc_006FEFA1;  // 006FEF9D jmp 0x006FEFA1
    }
    c.eax = 0u;  // 006FEF9F xor eax, eax
loc_006FEFA1:
    Push(c, 0x0u);  // 006FEFA1 push 0x00
    Push(c, c.eax);  // 006FEFA3 push eax
    Push(c, c.esi);  // 006FEFA4 push esi
    Push(c, 0x0u);  // 006FEFA5 push 0x00
    Push(c, 0x0u);  // 006FEFA7 push 0x00
    Push(c, 0x0u);  // 006FEFA9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006FEFB1);  // 006FEFAB call [0x0092216C]
    c.ecx = R32(c.esp + 0x50u);  // 006FEFB1 mov ecx, [esp+0x50]
    c.esp = c.esp + 0x18u;  // 006FEFB5 add esp, 0x18
    c.edi = Pop(c);  // 006FEFB8 pop edi
    c.esi = Pop(c);  // 006FEFB9 pop esi
    c.ebp = Pop(c);  // 006FEFBA pop ebp
    W32(c.fs_base, c.ecx);  // 006FEFBB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006FEFC2 pop ebx
    c.esp = c.esp + 0x34u;  // 006FEFC3 add esp, 0x34
    return Ret(c);  // 006FEFC6 ret
}

// BroLvl_mons1_StartJeepCrewThreads (006FEFD0): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_SetHealth, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's Scr_EntSetModel ("c_1stInffall_Multi_4M"), the script interface's ScrEnt_SetAnimname ("driver"), ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, the script interface's GScr_UseAnimTree, the script interface's GScr_LinkToTagWithOffset ("tag_driver"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's Scr_EntSetModel ("c_1stInffall_Multi_4M"), the script interface's ScrEnt_SetAnimname ("passenger"), ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, the script interface's GScr_UseAnimTree, the script interface's GScr_LinkToTagWithOffset ("tag_passenger"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's Scr_EntSetModel ("c_1stInffall_Multi_4M"), the script interface's ScrEnt_SetAnimname ("gunner"), ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, the script interface's GScr_UseAnimTree, the script interface's GScr_LinkToTagWithOffset ("tag_passenger2"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_mons1_JeepCrashFlash; in an SEH frame, its script strings released
void BroLvl_mons1_StartJeepCrewThreads(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006FEFD0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006FEFD6 push 0xFFFFFFFF
    Push(c, 0x36232Au);  // 006FEFD8 push 0x36232A
    Push(c, c.eax);  // 006FEFDD push eax
    c.eax = R32(0x921FDCu);  // 006FEFDE mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 006FEFE3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 006FEFEA sub esp, 0x2C
    Push(c, c.ebx);  // 006FEFED push ebx
    Push(c, c.ebp);  // 006FEFEE push ebp
    Push(c, c.esi);  // 006FEFEF push esi
    c.esi = R32(c.eax + 0xA8Cu);  // 006FEFF0 mov esi, [eax+0xA8C]
    Push(c, c.edi);  // 006FEFF6 push edi
    Push(c, 0xCu);  // 006FEFF7 push 0x0C
    CallAt(c, R32(0x922928u), 0x006FEFFF);  // 006FEFF9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006FEFFF add esp, 0x04
    if (c.eax != 0) {  // 006FF004 jz 0x006FF018
        W32(c.eax, 0x7F5BA0u);  // 006FF006 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D4220u);  // 006FF00C mov dword ptr [eax+0x04], 0x6D4220
        W32(c.eax + 0x8u, c.esi);  // 006FF013 mov [eax+0x08], esi
        goto loc_006FF01A;  // 006FF016 jmp 0x006FF01A
    }
    c.eax = 0u;  // 006FF018 xor eax, eax
loc_006FF01A:
    Push(c, 0x0u);  // 006FF01A push 0x00
    Push(c, c.eax);  // 006FF01C push eax
    Push(c, c.esi);  // 006FF01D push esi
    Push(c, 0x0u);  // 006FF01E push 0x00
    Push(c, 0x0u);  // 006FF020 push 0x00
    Push(c, 0x0u);  // 006FF022 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006FF02A);  // 006FF024 call [0x0092216C]
    c.ecx = R32(0x921FDCu);  // 006FF02A mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0xA8Cu);  // 006FF030 mov edx, [ecx+0xA8C]
    Push(c, 0x989680u);  // 006FF036 push 0x989680
    Push(c, c.edx);  // 006FF03B push edx
    CallAt(c, R32(0x922B94u), 0x006FF042);  // 006FF03C call [0x00922B94]
    c.eax = R32(0x921FDCu);  // 006FF042 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA8Cu);  // 006FF047 mov eax, [eax+0xA8C]
    Push(c, c.eax);  // 006FF04D push eax
    CallAt(c, 0x0011DB20, 0x006FF053);  // 006FF04E call 0x0011DB20
    c.esp = c.esp + 0x24u;  // 006FF053 add esp, 0x24
    if (c.eax == 0) {  // 006FF058 jnz 0x006FF05F
        c.eax = 0x922E94u;  // 006FF05A mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006FF05F push 0x2D315AF3
    c.ecx = c.eax;  // 006FF064 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006FF06B);  // 006FF066 call 0x0045CD50
    c.esi = c.eax;  // 006FF06B mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 006FF06D mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 006FF072 jnbe 0x006FF07F
        Push(c, 0x4u);  // 006FF074 push 0x04
        Push(c, 0x1u);  // 006FF076 push 0x01
        c.ecx = c.esi;  // 006FF078 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006FF07F);  // 006FF07A call 0x00015A90
    }
    c.ecx = R32(0x921FDCu);  // 006FF07F mov ecx, [0x00921FDC]
    c.esi = R32(c.esi);  // 006FF085 mov esi, [esi]
    c.eax = R32(c.ecx + 0xA8Cu);  // 006FF087 mov eax, [ecx+0xA8C]
    c.ebp = R32(c.esi);  // 006FF08D mov ebp, [esi]
    Push(c, c.eax);  // 006FF08F push eax
    W32(c.esp + 0x18u, c.ebp);  // 006FF090 mov [esp+0x18], ebp
    CallAt(c, 0x0011DB20, 0x006FF099);  // 006FF094 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006FF099 add esp, 0x04
    if (c.eax == 0) {  // 006FF09E jnz 0x006FF0A5
        c.eax = 0x922E94u;  // 006FF0A0 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006FF0A5 push 0x2D315AF3
    c.ecx = c.eax;  // 006FF0AA mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006FF0B1);  // 006FF0AC call 0x0045CD50
    c.esi = c.eax;  // 006FF0B1 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 006FF0B7 jnbe 0x006FF0C4
        Push(c, 0x5u);  // 006FF0B9 push 0x05
        Push(c, 0x2u);  // 006FF0BB push 0x02
        c.ecx = c.esi;  // 006FF0BD mov ecx, esi
        CallAt(c, 0x00015A90, 0x006FF0C4);  // 006FF0BF call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006FF0C4 mov eax, [esi]
    c.ebx = R32(c.eax + 0x4u);  // 006FF0C6 mov ebx, [eax+0x04]
    c.edx = R32(0x921FDCu);  // 006FF0C9 mov edx, [0x00921FDC]
    c.eax = c.eax + 0x4u;  // 006FF0CF add eax, 0x04
    c.eax = R32(c.edx + 0xA8Cu);  // 006FF0D2 mov eax, [edx+0xA8C]
    Push(c, c.eax);  // 006FF0D8 push eax
    W32(c.esp + 0x1Cu, c.ebx);  // 006FF0D9 mov [esp+0x1C], ebx
    CallAt(c, 0x0011DB20, 0x006FF0E2);  // 006FF0DD call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006FF0E2 add esp, 0x04
    if (c.eax == 0) {  // 006FF0E7 jnz 0x006FF0EE
        c.eax = 0x922E94u;  // 006FF0E9 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006FF0EE push 0x2D315AF3
    c.ecx = c.eax;  // 006FF0F3 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006FF0FA);  // 006FF0F5 call 0x0045CD50
    c.esi = c.eax;  // 006FF0FA mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 006FF100 jnbe 0x006FF10D
        Push(c, 0x6u);  // 006FF102 push 0x06
        Push(c, 0x3u);  // 006FF104 push 0x03
        c.ecx = c.esi;  // 006FF106 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006FF10D);  // 006FF108 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006FF10D mov eax, [esi]
    c.esi = R32(c.eax + 0x8u);  // 006FF10F mov esi, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 006FF112 add eax, 0x08
    c.eax = R32(0x921FDCu);  // 006FF115 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0xA8Cu);  // 006FF11A mov ecx, [eax+0xA8C]
    Push(c, c.ecx);  // 006FF120 push ecx
    c.edx = c.esp + 0x34u;  // 006FF121 lea edx, [esp+0x34]
    Push(c, c.edx);  // 006FF125 push edx
    W32(c.esp + 0x24u, c.esi);  // 006FF126 mov [esp+0x24], esi
    CallAt(c, R32(0x922BA0u), 0x006FF130);  // 006FF12A call [0x00922BA0]
    c.edx = R32(c.eax);  // 006FF130 mov edx, [eax]
    Push(c, c.ecx);  // 006FF132 push ecx
    c.ecx = c.esp;  // 006FF133 mov ecx, esp
    W32(c.ecx, c.edx);  // 006FF135 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 006FF137 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006FF13A mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 006FF13D mov [ecx+0x04], edx
    Push(c, c.ebp);  // 006FF140 push ebp
    W32(c.ecx + 0x8u, c.eax);  // 006FF141 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x006FF14A);  // 006FF144 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 006FF14A add esp, 0x10
    Push(c, 0x81BE5Cu);  // 006FF14D push 0x81BE5C
    c.ecx = c.esp + 0x14u;  // 006FF152 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FF15B);  // 006FF156 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 006FF15B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006FF15F push ecx
    Push(c, c.ebp);  // 006FF160 push ebp
    W32(c.esp + 0x4Cu, 0x0u);  // 006FF161 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, R32(0x922674u), 0x006FF16F);  // 006FF169 call [0x00922674]
    c.edi = c.edi | 0xFFFFFFFFu;  // 006FF16F or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 006FF172 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006FF175 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.edi);  // 006FF179 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006FF182);  // 006FF17D call 0x0011D640
    Push(c, 0x7FC068u);  // 006FF182 push 0x7FC068
    c.ecx = c.esp + 0x14u;  // 006FF187 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FF190);  // 006FF18B call 0x0011EB50
    Push(c, c.ecx);  // 006FF190 push ecx
    c.edx = c.esp + 0x14u;  // 006FF191 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 006FF195 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006FF197 mov [esp+0x24], esp
    Push(c, c.edx);  // 006FF19B push edx
    W32(c.esp + 0x4Cu, 0x1u);  // 006FF19C mov dword ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D5E0, 0x006FF1A9);  // 006FF1A4 call 0x0011D5E0
    Push(c, c.ebp);  // 006FF1A9 push ebp
    CallAt(c, R32(0x922C44u), 0x006FF1B0);  // 006FF1AA call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006FF1B0 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006FF1B3 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.edi);  // 006FF1B7 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006FF1C0);  // 006FF1BB call 0x0011D640
    c.eax = c.esp + 0x10u;  // 006FF1C0 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006FF1C4 push eax
    c.ecx = c.esp + 0x18u;  // 006FF1C5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011A170, 0x006FF1CE);  // 006FF1C9 call 0x0011A170
    Push(c, c.eax);  // 006FF1CE push eax
    c.ecx = c.esp + 0x24u;  // 006FF1CF lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006FF1D3 push ecx
    W32(c.esp + 0x4Cu, 0x2u);  // 006FF1D4 mov dword ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011D8B0, 0x006FF1E1);  // 006FF1DC call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 006FF1E1 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006FF1E7 add esp, 0x08
    Push(c, c.eax);  // 006FF1EA push eax
    c.ecx = c.ecx + 0x238u;  // 006FF1EB add ecx, 0x238
    CallAt(c, 0x00461120, 0x006FF1F6);  // 006FF1F1 call 0x00461120
    Push(c, c.eax);  // 006FF1F6 push eax
    Push(c, c.ebp);  // 006FF1F7 push ebp
    CallAt(c, R32(0x9225F0u), 0x006FF1FE);  // 006FF1F8 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006FF1FE add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006FF201 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.edi);  // 006FF205 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006FF20E);  // 006FF209 call 0x0011D640
    Push(c, 0x7F5C28u);  // 006FF20E push 0x7F5C28
    c.ecx = c.esp + 0x14u;  // 006FF213 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FF21C);  // 006FF217 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006FF21C xorps xmm0, xmm0
    W32(c.esp + 0x44u, 0x3u);  // 006FF21F mov dword ptr [esp+0x44], 0x03
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006FF227 movss [esp+0x24], xmm0
    c.edx = R32(0x921FDCu);  // 006FF22D mov edx, [0x00921FDC]
    Push(c, 0x0u);  // 006FF233 push 0x00
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006FF235 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006FF23B movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006FF241 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006FF247 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006FF24D movss [esp+0x3C], xmm0
    c.eax = R32(c.edx + 0xA8Cu);  // 006FF253 mov eax, [edx+0xA8C]
    c.ecx = c.esp + 0x28u;  // 006FF259 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006FF25D push ecx
    c.edx = c.esp + 0x38u;  // 006FF25E lea edx, [esp+0x38]
    Push(c, c.edx);  // 006FF262 push edx
    c.ecx = c.esp + 0x1Cu;  // 006FF263 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006FF267 push ecx
    Push(c, c.eax);  // 006FF268 push eax
    Push(c, c.ebp);  // 006FF269 push ebp
    CallAt(c, R32(0x9224F4u), 0x006FF270);  // 006FF26A call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006FF270 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006FF273 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.edi);  // 006FF277 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006FF280);  // 006FF27B call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006FF280 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA8Cu);  // 006FF286 mov eax, [edx+0xA8C]
    Push(c, c.eax);  // 006FF28C push eax
    c.ecx = c.esp + 0x34u;  // 006FF28D lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006FF291 push ecx
    CallAt(c, R32(0x922BA0u), 0x006FF298);  // 006FF292 call [0x00922BA0]
    Push(c, c.ecx);  // 006FF298 push ecx
    c.ecx = R32(c.eax);  // 006FF299 mov ecx, [eax]
    c.edx = c.esp;  // 006FF29B mov edx, esp
    W32(c.edx, c.ecx);  // 006FF29D mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 006FF29F mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006FF2A2 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 006FF2A5 mov [edx+0x04], ecx
    Push(c, c.ebx);  // 006FF2A8 push ebx
    W32(c.edx + 0x8u, c.eax);  // 006FF2A9 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x006FF2B2);  // 006FF2AC call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 006FF2B2 add esp, 0x10
    Push(c, 0x81BE5Cu);  // 006FF2B5 push 0x81BE5C
    c.ecx = c.esp + 0x14u;  // 006FF2BA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FF2C3);  // 006FF2BE call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 006FF2C3 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006FF2C7 push ecx
    Push(c, c.ebx);  // 006FF2C8 push ebx
    W32(c.esp + 0x4Cu, 0x4u);  // 006FF2C9 mov dword ptr [esp+0x4C], 0x04
    CallAt(c, R32(0x922674u), 0x006FF2D7);  // 006FF2D1 call [0x00922674]
    c.esp = c.esp + 0x8u;  // 006FF2D7 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006FF2DA lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.edi);  // 006FF2DE mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006FF2E7);  // 006FF2E2 call 0x0011D640
    Push(c, 0x7FB8B4u);  // 006FF2E7 push 0x7FB8B4
    c.ecx = c.esp + 0x14u;  // 006FF2EC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FF2F5);  // 006FF2F0 call 0x0011EB50
    Push(c, c.ecx);  // 006FF2F5 push ecx
    c.edx = c.esp + 0x14u;  // 006FF2F6 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 006FF2FA mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006FF2FC mov [esp+0x24], esp
    Push(c, c.edx);  // 006FF300 push edx
    W32(c.esp + 0x4Cu, 0x5u);  // 006FF301 mov dword ptr [esp+0x4C], 0x05
    CallAt(c, 0x0011D5E0, 0x006FF30E);  // 006FF309 call 0x0011D5E0
    Push(c, c.ebx);  // 006FF30E push ebx
    CallAt(c, R32(0x922C44u), 0x006FF315);  // 006FF30F call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006FF315 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006FF318 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.edi);  // 006FF31C mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006FF325);  // 006FF320 call 0x0011D640
    c.eax = c.esp + 0x14u;  // 006FF325 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006FF329 push eax
    c.ecx = c.esp + 0x1Cu;  // 006FF32A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011A170, 0x006FF333);  // 006FF32E call 0x0011A170
    Push(c, c.eax);  // 006FF333 push eax
    c.ecx = c.esp + 0x24u;  // 006FF334 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006FF338 push ecx
    W32(c.esp + 0x4Cu, 0x6u);  // 006FF339 mov dword ptr [esp+0x4C], 0x06
    CallAt(c, 0x0011D8B0, 0x006FF346);  // 006FF341 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 006FF346 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006FF34C add esp, 0x08
    Push(c, c.eax);  // 006FF34F push eax
    c.ecx = c.ecx + 0x238u;  // 006FF350 add ecx, 0x238
    CallAt(c, 0x00461120, 0x006FF35B);  // 006FF356 call 0x00461120
    Push(c, c.eax);  // 006FF35B push eax
    Push(c, c.ebx);  // 006FF35C push ebx
    CallAt(c, R32(0x9225F0u), 0x006FF363);  // 006FF35D call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006FF363 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006FF366 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.edi);  // 006FF36A mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006FF373);  // 006FF36E call 0x0011D640
    Push(c, 0x7F5C18u);  // 006FF373 push 0x7F5C18
    c.ecx = c.esp + 0x14u;  // 006FF378 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FF381);  // 006FF37C call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006FF381 xorps xmm0, xmm0
    c.edx = R32(0x921FDCu);  // 006FF384 mov edx, [0x00921FDC]
    Push(c, 0x0u);  // 006FF38A push 0x00
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006FF38C movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006FF392 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006FF398 movss [esp+0x3C], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006FF39E movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006FF3A4 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006FF3AA movss [esp+0x30], xmm0
    c.eax = R32(c.edx + 0xA8Cu);  // 006FF3B0 mov eax, [edx+0xA8C]
    c.ecx = c.esp + 0x34u;  // 006FF3B6 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006FF3BA push ecx
    c.edx = c.esp + 0x2Cu;  // 006FF3BB lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006FF3BF push edx
    c.ecx = c.esp + 0x1Cu;  // 006FF3C0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006FF3C4 push ecx
    Push(c, c.eax);  // 006FF3C5 push eax
    Push(c, c.ebx);  // 006FF3C6 push ebx
    W32(c.esp + 0x5Cu, 0x7u);  // 006FF3C7 mov dword ptr [esp+0x5C], 0x07
    CallAt(c, R32(0x9224F4u), 0x006FF3D5);  // 006FF3CF call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006FF3D5 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006FF3D8 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.edi);  // 006FF3DC mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006FF3E5);  // 006FF3E0 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006FF3E5 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA8Cu);  // 006FF3EB mov eax, [edx+0xA8C]
    Push(c, c.eax);  // 006FF3F1 push eax
    c.ecx = c.esp + 0x34u;  // 006FF3F2 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006FF3F6 push ecx
    CallAt(c, R32(0x922BA0u), 0x006FF3FD);  // 006FF3F7 call [0x00922BA0]
    Push(c, c.ecx);  // 006FF3FD push ecx
    c.ecx = R32(c.eax);  // 006FF3FE mov ecx, [eax]
    c.edx = c.esp;  // 006FF400 mov edx, esp
    W32(c.edx, c.ecx);  // 006FF402 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 006FF404 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006FF407 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 006FF40A mov [edx+0x04], ecx
    Push(c, c.esi);  // 006FF40D push esi
    W32(c.edx + 0x8u, c.eax);  // 006FF40E mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x006FF417);  // 006FF411 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 006FF417 add esp, 0x10
    Push(c, 0x81BE5Cu);  // 006FF41A push 0x81BE5C
    c.ecx = c.esp + 0x14u;  // 006FF41F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FF428);  // 006FF423 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 006FF428 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006FF42C push ecx
    Push(c, c.esi);  // 006FF42D push esi
    W32(c.esp + 0x4Cu, 0x8u);  // 006FF42E mov dword ptr [esp+0x4C], 0x08
    CallAt(c, R32(0x922674u), 0x006FF43C);  // 006FF436 call [0x00922674]
    c.esp = c.esp + 0x8u;  // 006FF43C add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006FF43F lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.edi);  // 006FF443 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006FF44C);  // 006FF447 call 0x0011D640
    Push(c, 0x7FC050u);  // 006FF44C push 0x7FC050
    c.ecx = c.esp + 0x14u;  // 006FF451 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FF45A);  // 006FF455 call 0x0011EB50
    Push(c, c.ecx);  // 006FF45A push ecx
    c.edx = c.esp + 0x14u;  // 006FF45B lea edx, [esp+0x14]
    c.ecx = c.esp;  // 006FF45F mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006FF461 mov [esp+0x24], esp
    Push(c, c.edx);  // 006FF465 push edx
    W32(c.esp + 0x4Cu, 0x9u);  // 006FF466 mov dword ptr [esp+0x4C], 0x09
    CallAt(c, 0x0011D5E0, 0x006FF473);  // 006FF46E call 0x0011D5E0
    Push(c, c.esi);  // 006FF473 push esi
    CallAt(c, R32(0x922C44u), 0x006FF47A);  // 006FF474 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006FF47A add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006FF47D lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.edi);  // 006FF481 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006FF48A);  // 006FF485 call 0x0011D640
    c.eax = c.esp + 0x18u;  // 006FF48A lea eax, [esp+0x18]
    Push(c, c.eax);  // 006FF48E push eax
    c.ecx = c.esp + 0x20u;  // 006FF48F lea ecx, [esp+0x20]
    CallAt(c, 0x0011A170, 0x006FF498);  // 006FF493 call 0x0011A170
    Push(c, c.eax);  // 006FF498 push eax
    c.ecx = c.esp + 0x24u;  // 006FF499 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006FF49D push ecx
    W32(c.esp + 0x4Cu, 0xAu);  // 006FF49E mov dword ptr [esp+0x4C], 0x0A
    CallAt(c, 0x0011D8B0, 0x006FF4AB);  // 006FF4A6 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 006FF4AB mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006FF4B1 add esp, 0x08
    Push(c, c.eax);  // 006FF4B4 push eax
    c.ecx = c.ecx + 0x238u;  // 006FF4B5 add ecx, 0x238
    CallAt(c, 0x00461120, 0x006FF4C0);  // 006FF4BB call 0x00461120
    Push(c, c.eax);  // 006FF4C0 push eax
    Push(c, c.esi);  // 006FF4C1 push esi
    CallAt(c, R32(0x9225F0u), 0x006FF4C8);  // 006FF4C2 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006FF4C8 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 006FF4CB lea ecx, [esp+0x18]
    W32(c.esp + 0x44u, c.edi);  // 006FF4CF mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006FF4D8);  // 006FF4D3 call 0x0011D640
    Push(c, 0x7F5C08u);  // 006FF4D8 push 0x7F5C08
    c.ecx = c.esp + 0x14u;  // 006FF4DD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FF4E6);  // 006FF4E1 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006FF4E6 xorps xmm0, xmm0
    c.edx = R32(0x921FDCu);  // 006FF4E9 mov edx, [0x00921FDC]
    Push(c, 0x0u);  // 006FF4EF push 0x00
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006FF4F1 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006FF4F7 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006FF4FD movss [esp+0x3C], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006FF503 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006FF509 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006FF50F movss [esp+0x30], xmm0
    c.eax = R32(c.edx + 0xA8Cu);  // 006FF515 mov eax, [edx+0xA8C]
    c.ecx = c.esp + 0x34u;  // 006FF51B lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006FF51F push ecx
    c.edx = c.esp + 0x2Cu;  // 006FF520 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006FF524 push edx
    c.ecx = c.esp + 0x1Cu;  // 006FF525 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006FF529 push ecx
    Push(c, c.eax);  // 006FF52A push eax
    Push(c, c.esi);  // 006FF52B push esi
    W32(c.esp + 0x5Cu, 0xBu);  // 006FF52C mov dword ptr [esp+0x5C], 0x0B
    CallAt(c, R32(0x9224F4u), 0x006FF53A);  // 006FF534 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006FF53A add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006FF53D lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.edi);  // 006FF541 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006FF54A);  // 006FF545 call 0x0011D640
    Push(c, 0xCu);  // 006FF54A push 0x0C
    CallAt(c, R32(0x922928u), 0x006FF552);  // 006FF54C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006FF552 add esp, 0x04
    ua = c.eax;
    c.edi = 0x6EB7B0u;  // 006FF557 mov edi, 0x6EB7B0
    if (ua != 0) {  // 006FF55C jz 0x006FF56C
        W32(c.eax, 0x7F5BA0u);  // 006FF55E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 006FF564 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.ebx);  // 006FF567 mov [eax+0x08], ebx
        goto loc_006FF56E;  // 006FF56A jmp 0x006FF56E
    }
    c.eax = 0u;  // 006FF56C xor eax, eax
loc_006FF56E:
    Push(c, 0x0u);  // 006FF56E push 0x00
    Push(c, c.eax);  // 006FF570 push eax
    Push(c, c.ebx);  // 006FF571 push ebx
    Push(c, 0x0u);  // 006FF572 push 0x00
    Push(c, 0x0u);  // 006FF574 push 0x00
    Push(c, 0x0u);  // 006FF576 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006FF57E);  // 006FF578 call [0x0092216C]
    Push(c, 0xCu);  // 006FF57E push 0x0C
    CallAt(c, R32(0x922928u), 0x006FF586);  // 006FF580 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006FF586 add esp, 0x1C
    if (c.eax != 0) {  // 006FF58B jz 0x006FF59B
        W32(c.eax, 0x7F5BA0u);  // 006FF58D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 006FF593 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 006FF596 mov [eax+0x08], esi
        goto loc_006FF59D;  // 006FF599 jmp 0x006FF59D
    }
    c.eax = 0u;  // 006FF59B xor eax, eax
loc_006FF59D:
    Push(c, 0x0u);  // 006FF59D push 0x00
    Push(c, c.eax);  // 006FF59F push eax
    Push(c, c.esi);  // 006FF5A0 push esi
    Push(c, 0x0u);  // 006FF5A1 push 0x00
    Push(c, 0x0u);  // 006FF5A3 push 0x00
    Push(c, 0x0u);  // 006FF5A5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006FF5AD);  // 006FF5A7 call [0x0092216C]
    c.ecx = R32(c.esp + 0x54u);  // 006FF5AD mov ecx, [esp+0x54]
    c.esp = c.esp + 0x18u;  // 006FF5B1 add esp, 0x18
    c.edi = Pop(c);  // 006FF5B4 pop edi
    c.esi = Pop(c);  // 006FF5B5 pop esi
    c.ebp = Pop(c);  // 006FF5B6 pop ebp
    W32(c.fs_base, c.ecx);  // 006FF5B7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006FF5BE pop ebx
    c.esp = c.esp + 0x38u;  // 006FF5BF add esp, 0x38
    return Ret(c);  // 006FF5C2 ret
}

// LevelScript_mons1_CallFunctionByHash (00700420): calls Scr_StartThreadFunctor1, Scr_StartThread_ent_ent_i_PROLOGUE, Scr_StartThreadFunctor1 (5 times), Scr_StartThread_ent_i_ent_PROLOGUE, Scr_StartThreadFunctor1 (3 times), Scr_StartThread_ent_ent_PROLOGUE, Scr_StartThreadFunctor1 (3 times); threads of Bro__treefall_callbacked__treefall, Bro__spawner_gmi__KillFriends_MissionFail_OnDamage, BroScr_SetupStackers, Bro__spawner_gmi__KillFriends_Damage_Think, BroScr_WindowBreakSetup, Bro__window_gmi__new_window_break, Bro__spawner_gmi__Allies_Death, BroScr_AiSpawnInit, Bro_mons1_flakgun__GuyPain, Bro__util__Switch_Music, BroScr_SetupSpawnerTriggers, BroScr_SetupExploders, Bro_mons1_rail__event3_reactionDialogue, Bro__spawner_gmi__KillFriends_MissionFail_OnDeath, BroScr_PanzerfaustAmmoBox, BroScr_MgUserGoToNode, BroScr_EmptyFunc, Bro__spawner_gmi__tanksquish, BroScr_SetupStackers_2, Bro_mons1_rail__event3_endRail_fx, Bro_mons1_ss_88s__Event11_ChargeFriendlyChain, Bro__spawner_gmi__friendly_wave_callback, Bro_mons1_flakgun__GuyDeath, Bro__spawner_gmi__Axis_Death, BroLvl_mons1_Waterwheel, BroScr_DeleteEnt, BroScr_GetGameSkill, Bro_mons1_mill__Event5_HeadToMill_KillBridgeRunners
void LevelScript_mons1_CallFunctionByHash(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00700420 mov eax, [esp+0x04]
    if (c.eax <= 0x9537FF97u) {  // 00700429 jnbe 0x007006C8
        if (c.eax != 0x9537FF97u) {  // 0070042F jz 0x007006A7
            if (c.eax <= 0x4D100B0Fu) {  // 0070043A jnbe 0x00700594
                if (c.eax != 0x4D100B0Fu) {  // 00700440 jz 0x00700573
                    if (c.eax <= 0x242E6BF7u) {  // 0070044B jnbe 0x007004D8
                        if (c.eax != 0x242E6BF7u) {  // 00700451 jz 0x007004CB
                            if (c.eax <= 0x515C11Cu) {  // 00700458 jnbe 0x0070049F
                                if (c.eax != 0x515C11Cu) {  // 0070045A jz 0x00700492
                                    if (c.eax != 0x24380Au) {  // 00700461 jz 0x00700480
                                        if (c.eax != 0x3305D88u) goto loc_007008D2;  // 00700468 jnz 0x007008D2
                                        c.eax = c.esp + 0xCu;  // 0070046E lea eax, [esp+0x0C]
                                        Push(c, c.eax);  // 00700472 push eax
                                        Push(c, c.ecx);  // 00700473 push ecx
                                        c.eax = c.esp;  // 00700474 mov eax, esp
                                        Push(c, 0x1288E0u);  // 00700476 push 0x1288E0
                                        goto loc_00700872;  // 0070047B jmp 0x00700872
                                    }
                                    c.edx = c.esp + 0xCu;  // 00700480 lea edx, [esp+0x0C]
                                    Push(c, c.edx);  // 00700484 push edx
                                    Push(c, c.ecx);  // 00700485 push ecx
                                    c.eax = c.esp;  // 00700486 mov eax, esp
                                    Push(c, 0x19B6B0u);  // 00700488 push 0x19B6B0
                                    goto loc_00700872;  // 0070048D jmp 0x00700872
                                }
                                Push(c, c.ecx);  // 00700492 push ecx
                                c.eax = c.esp;  // 00700493 mov eax, esp
                                Push(c, 0x14F560u);  // 00700495 push 0x14F560
                                goto loc_00700908;  // 0070049A jmp 0x00700908
                            }
                            if (c.eax != 0xBC95135u) goto loc_007008D2;  // 007004A4 jnz 0x007008D2
                            c.eax = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 007004AA cvttss2si eax, [esp+0x14]
                            c.ecx = c.esp + 0xCu;  // 007004B0 lea ecx, [esp+0x0C]
                            Push(c, c.ecx);  // 007004B4 push ecx
                            c.edx = c.esp + 0x8u;  // 007004B5 lea edx, [esp+0x08]
                            Push(c, c.edx);  // 007004B9 push edx
                            Push(c, c.ecx);  // 007004BA push ecx
                            W32(c.esp + 0x10u, c.eax);  // 007004BB mov [esp+0x10], eax
                            c.eax = c.esp;  // 007004BF mov eax, esp
                            Push(c, 0x19B540u);  // 007004C1 push 0x19B540
                            goto loc_0070072E;  // 007004C6 jmp 0x0070072E
                        }
                        Push(c, c.ecx);  // 007004CB push ecx
                        c.eax = c.esp;  // 007004CC mov eax, esp
                        Push(c, 0x700300u);  // 007004CE push 0x700300
                        goto loc_00700908;  // 007004D3 jmp 0x00700908
                    }
                    if (c.eax <= 0x3A523A33u) {  // 007004DD jnbe 0x0070055B
                        if (c.eax != 0x3A523A33u) {  // 007004DF jz 0x00700549
                            if (c.eax != 0x3628E4EBu) {  // 007004E6 jz 0x00700514
                                if (c.eax != 0x37332270u) goto loc_007008D2;  // 007004ED jnz 0x007008D2
                                Push(c, c.ecx);  // 007004F3 push ecx
                                c.ecx = R32(c.esp + 0xCu);  // 007004F4 mov ecx, [esp+0x0C]
                                c.eax = c.esp;  // 007004F8 mov eax, esp
                                Push(c, 0x128FF0u);  // 007004FA push 0x128FF0
                                Push(c, 0x0u);  // 007004FF push 0x00
                                Push(c, 0x0u);  // 00700501 push 0x00
                                Push(c, 0x0u);  // 00700503 push 0x00
                                Push(c, 0x0u);  // 00700505 push 0x00
                                W32(c.eax, c.ecx);  // 00700507 mov [eax], ecx
                                CallAt(c, 0x0011A910, 0x0070050E);  // 00700509 call 0x0011A910
                                c.esp = c.esp + 0x18u;  // 0070050E add esp, 0x18
                                SetLow8(c.eax, 0x1u);  // 00700511 mov al, 0x01
                                return Ret(c);  // 00700513 ret
                            }
                            c.edx = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 00700514 cvttss2si edx, [esp+0x14]
                            c.eax = c.esp + 0x4u;  // 0070051A lea eax, [esp+0x04]
                            Push(c, c.eax);  // 0070051E push eax
                            c.ecx = c.esp + 0x10u;  // 0070051F lea ecx, [esp+0x10]
                            Push(c, c.ecx);  // 00700523 push ecx
                            Push(c, c.ecx);  // 00700524 push ecx
                            c.eax = c.esp;  // 00700525 mov eax, esp
                            Push(c, 0x123C00u);  // 00700527 push 0x123C00
                            Push(c, 0x0u);  // 0070052C push 0x00
                            Push(c, 0x0u);  // 0070052E push 0x00
                            W32(c.esp + 0x1Cu, c.edx);  // 00700530 mov [esp+0x1C], edx
                            c.edx = R32(c.esp + 0x20u);  // 00700534 mov edx, [esp+0x20]
                            Push(c, 0x0u);  // 00700538 push 0x00
                            Push(c, 0x0u);  // 0070053A push 0x00
                            W32(c.eax, c.edx);  // 0070053C mov [eax], edx
                            CallAt(c, 0x0045AD90, 0x00700543);  // 0070053E call 0x0045AD90
                            c.esp = c.esp + 0x20u;  // 00700543 add esp, 0x20
                            SetLow8(c.eax, 0x1u);  // 00700546 mov al, 0x01
                            return Ret(c);  // 00700548 ret
                        }
                        c.eax = c.esp + 0xCu;  // 00700549 lea eax, [esp+0x0C]
                        Push(c, c.eax);  // 0070054D push eax
                        Push(c, c.ecx);  // 0070054E push ecx
                        c.eax = c.esp;  // 0070054F mov eax, esp
                        Push(c, 0x19B440u);  // 00700551 push 0x19B440
                        goto loc_00700872;  // 00700556 jmp 0x00700872
                    }
                    if (c.eax != 0x46AB6056u) goto loc_007008D2;  // 00700560 jnz 0x007008D2
                    Push(c, c.ecx);  // 00700566 push ecx
                    c.eax = c.esp;  // 00700567 mov eax, esp
                    Push(c, 0x6D6BD0u);  // 00700569 push 0x6D6BD0
                    goto loc_00700908;  // 0070056E jmp 0x00700908
                }
                Push(c, c.ecx);  // 00700573 push ecx
                c.ecx = R32(c.esp + 0xCu);  // 00700574 mov ecx, [esp+0x0C]
                c.eax = c.esp;  // 00700578 mov eax, esp
                Push(c, 0x130B50u);  // 0070057A push 0x130B50
                Push(c, 0x0u);  // 0070057F push 0x00
                Push(c, 0x0u);  // 00700581 push 0x00
                Push(c, 0x0u);  // 00700583 push 0x00
                Push(c, 0x0u);  // 00700585 push 0x00
                W32(c.eax, c.ecx);  // 00700587 mov [eax], ecx
                CallAt(c, 0x0011A910, 0x0070058E);  // 00700589 call 0x0011A910
                c.esp = c.esp + 0x18u;  // 0070058E add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 00700591 mov al, 0x01
                return Ret(c);  // 00700593 ret
            }
            if (c.eax <= 0x765214B9u) {  // 00700599 jnbe 0x00700634
                if (c.eax != 0x765214B9u) {  // 0070059F jz 0x00700627
                    if (c.eax <= 0x6E3830C1u) {  // 007005AA jnbe 0x007005FB
                        if (c.eax != 0x6E3830C1u) {  // 007005AC jz 0x007005EE
                            if (c.eax != 0x526D4537u) {  // 007005B3 jz 0x007005CD
                                if (c.eax != 0x658C8585u) goto loc_007008D2;  // 007005BA jnz 0x007008D2
                                Push(c, c.ecx);  // 007005C0 push ecx
                                c.eax = c.esp;  // 007005C1 mov eax, esp
                                Push(c, 0x6FA660u);  // 007005C3 push 0x6FA660
                                goto loc_00700908;  // 007005C8 jmp 0x00700908
                            }
                            Push(c, c.ecx);  // 007005CD push ecx
                            c.ecx = R32(c.esp + 0xCu);  // 007005CE mov ecx, [esp+0x0C]
                            c.eax = c.esp;  // 007005D2 mov eax, esp
                            Push(c, 0x18C190u);  // 007005D4 push 0x18C190
                            Push(c, 0x0u);  // 007005D9 push 0x00
                            Push(c, 0x0u);  // 007005DB push 0x00
                            Push(c, 0x0u);  // 007005DD push 0x00
                            Push(c, 0x0u);  // 007005DF push 0x00
                            W32(c.eax, c.ecx);  // 007005E1 mov [eax], ecx
                            CallAt(c, 0x0011A910, 0x007005E8);  // 007005E3 call 0x0011A910
                            c.esp = c.esp + 0x18u;  // 007005E8 add esp, 0x18
                            SetLow8(c.eax, 0x1u);  // 007005EB mov al, 0x01
                            return Ret(c);  // 007005ED ret
                        }
                        Push(c, c.ecx);  // 007005EE push ecx
                        c.eax = c.esp;  // 007005EF mov eax, esp
                        Push(c, 0x154990u);  // 007005F1 push 0x154990
                        goto loc_00700908;  // 007005F6 jmp 0x00700908
                    }
                    if (c.eax != 0x75B21E35u) goto loc_007008D2;  // 00700600 jnz 0x007008D2
                    Push(c, c.ecx);  // 00700606 push ecx
                    c.ecx = R32(c.esp + 0xCu);  // 00700607 mov ecx, [esp+0x0C]
                    c.eax = c.esp;  // 0070060B mov eax, esp
                    Push(c, 0x137D60u);  // 0070060D push 0x137D60
                    Push(c, 0x0u);  // 00700612 push 0x00
                    Push(c, 0x0u);  // 00700614 push 0x00
                    Push(c, 0x0u);  // 00700616 push 0x00
                    Push(c, 0x0u);  // 00700618 push 0x00
                    W32(c.eax, c.ecx);  // 0070061A mov [eax], ecx
                    CallAt(c, 0x0011A910, 0x00700621);  // 0070061C call 0x0011A910
                    c.esp = c.esp + 0x18u;  // 00700621 add esp, 0x18
                    SetLow8(c.eax, 0x1u);  // 00700624 mov al, 0x01
                    return Ret(c);  // 00700626 ret
                }
                Push(c, c.ecx);  // 00700627 push ecx
                c.eax = c.esp;  // 00700628 mov eax, esp
                Push(c, 0x6F7960u);  // 0070062A push 0x6F7960
                goto loc_00700908;  // 0070062F jmp 0x00700908
            }
            if (c.eax <= 0x7BDB8BFDu) {  // 00700639 jnbe 0x0070068F
                if (c.eax != 0x7BDB8BFDu) {  // 0070063B jz 0x0070066E
                    if (c.eax != 0x77E24DFCu) {  // 00700642 jz 0x00700661
                        if (c.eax != 0x7803136Cu) goto loc_007008D2;  // 00700649 jnz 0x007008D2
                        c.eax = c.esp + 0xCu;  // 0070064F lea eax, [esp+0x0C]
                        Push(c, c.eax);  // 00700653 push eax
                        Push(c, c.ecx);  // 00700654 push ecx
                        c.eax = c.esp;  // 00700655 mov eax, esp
                        Push(c, 0x19B760u);  // 00700657 push 0x19B760
                        goto loc_00700872;  // 0070065C jmp 0x00700872
                    }
                    Push(c, c.ecx);  // 00700661 push ecx
                    c.eax = c.esp;  // 00700662 mov eax, esp
                    Push(c, 0x6E6540u);  // 00700664 push 0x6E6540
                    goto loc_00700908;  // 00700669 jmp 0x00700908
                }
                Push(c, c.ecx);  // 0070066E push ecx
                c.ecx = R32(c.esp + 0xCu);  // 0070066F mov ecx, [esp+0x0C]
                c.eax = c.esp;  // 00700673 mov eax, esp
                Push(c, 0x138BA0u);  // 00700675 push 0x138BA0
                Push(c, 0x0u);  // 0070067A push 0x00
                Push(c, 0x0u);  // 0070067C push 0x00
                Push(c, 0x0u);  // 0070067E push 0x00
                Push(c, 0x0u);  // 00700680 push 0x00
                W32(c.eax, c.ecx);  // 00700682 mov [eax], ecx
                CallAt(c, 0x0011A910, 0x00700689);  // 00700684 call 0x0011A910
                c.esp = c.esp + 0x18u;  // 00700689 add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 0070068C mov al, 0x01
                return Ret(c);  // 0070068E ret
            }
            if (c.eax != 0x82A4A831u) goto loc_007008D2;  // 00700694 jnz 0x007008D2
            Push(c, c.ecx);  // 0070069A push ecx
            c.eax = c.esp;  // 0070069B mov eax, esp
            Push(c, 0x1BE170u);  // 0070069D push 0x1BE170
            goto loc_00700908;  // 007006A2 jmp 0x00700908
        }
        Push(c, c.ecx);  // 007006A7 push ecx
        c.ecx = R32(c.esp + 0xCu);  // 007006A8 mov ecx, [esp+0x0C]
        c.eax = c.esp;  // 007006AC mov eax, esp
        Push(c, 0x120E40u);  // 007006AE push 0x120E40
        Push(c, 0x0u);  // 007006B3 push 0x00
        Push(c, 0x0u);  // 007006B5 push 0x00
        Push(c, 0x0u);  // 007006B7 push 0x00
        Push(c, 0x0u);  // 007006B9 push 0x00
        W32(c.eax, c.ecx);  // 007006BB mov [eax], ecx
        CallAt(c, 0x0011A910, 0x007006C2);  // 007006BD call 0x0011A910
        c.esp = c.esp + 0x18u;  // 007006C2 add esp, 0x18
        SetLow8(c.eax, 0x1u);  // 007006C5 mov al, 0x01
        return Ret(c);  // 007006C7 ret
    }
    if (c.eax > 0xB0D29384u) goto loc_00700821;  // 007006CD jnbe 0x00700821
    if (c.eax == 0xB0D29384u) goto loc_00700800;  // 007006D3 jz 0x00700800
    if (c.eax > 0x9EECE3FEu) goto loc_0070078D;  // 007006DE jnbe 0x0070078D
    if (c.eax == 0x9EECE3FEu) goto loc_00700780;  // 007006E4 jz 0x00700780
    if (c.eax > 0x9BFA0373u) goto loc_00700754;  // 007006EF jnbe 0x00700754
    if (c.eax == 0x9BFA0373u) goto loc_00700747;  // 007006F1 jz 0x00700747
    if (c.eax != 0x9AF90F54u) {  // 007006F8 jz 0x00700712
        if (c.eax != 0x9BFA0370u) goto loc_007008D2;  // 007006FF jnz 0x007008D2
        Push(c, c.ecx);  // 00700705 push ecx
        c.eax = c.esp;  // 00700706 mov eax, esp
        Push(c, 0x6E76A0u);  // 00700708 push 0x6E76A0
        goto loc_00700908;  // 0070070D jmp 0x00700908
    }
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 00700712 cvttss2si eax, [esp+0x14]
    c.ecx = c.esp + 0xCu;  // 00700718 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0070071C push ecx
    c.edx = c.esp + 0x8u;  // 0070071D lea edx, [esp+0x08]
    Push(c, c.edx);  // 00700721 push edx
    Push(c, c.ecx);  // 00700722 push ecx
    W32(c.esp + 0x10u, c.eax);  // 00700723 mov [esp+0x10], eax
    c.eax = c.esp;  // 00700727 mov eax, esp
    Push(c, 0x19B390u);  // 00700729 push 0x19B390
loc_0070072E:
    c.ecx = R32(c.esp + 0x18u);  // 0070072E mov ecx, [esp+0x18]
    Push(c, 0x0u);  // 00700732 push 0x00
    Push(c, 0x0u);  // 00700734 push 0x00
    Push(c, 0x0u);  // 00700736 push 0x00
    Push(c, 0x0u);  // 00700738 push 0x00
    W32(c.eax, c.ecx);  // 0070073A mov [eax], ecx
    CallAt(c, 0x0045BBB0, 0x00700741);  // 0070073C call 0x0045BBB0
    c.esp = c.esp + 0x20u;  // 00700741 add esp, 0x20
    SetLow8(c.eax, 0x1u);  // 00700744 mov al, 0x01
    return Ret(c);  // 00700746 ret
loc_00700747:
    Push(c, c.ecx);  // 00700747 push ecx
    c.eax = c.esp;  // 00700748 mov eax, esp
    Push(c, 0x6E7730u);  // 0070074A push 0x6E7730
    goto loc_00700908;  // 0070074F jmp 0x00700908
loc_00700754:
    if (c.eax != 0x9C8D2A20u) goto loc_007008D2;  // 00700759 jnz 0x007008D2
    Push(c, c.ecx);  // 0070075F push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00700760 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 00700764 mov eax, esp
    Push(c, 0x6E78A0u);  // 00700766 push 0x6E78A0
    Push(c, 0x0u);  // 0070076B push 0x00
    Push(c, 0x0u);  // 0070076D push 0x00
    Push(c, 0x0u);  // 0070076F push 0x00
    Push(c, 0x0u);  // 00700771 push 0x00
    W32(c.eax, c.ecx);  // 00700773 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0070077A);  // 00700775 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0070077A add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 0070077D mov al, 0x01
    return Ret(c);  // 0070077F ret
loc_00700780:
    Push(c, c.ecx);  // 00700780 push ecx
    c.eax = c.esp;  // 00700781 mov eax, esp
    Push(c, 0x14F000u);  // 00700783 push 0x14F000
    goto loc_00700908;  // 00700788 jmp 0x00700908
loc_0070078D:
    if (c.eax <= 0xADBE0D94u) {  // 00700792 jnbe 0x007007E8
        if (c.eax != 0xADBE0D94u) {  // 00700794 jz 0x007007D6
            if (c.eax != 0xA0793C80u) {  // 0070079B jz 0x007007C9
                if (c.eax != 0xA093B68Fu) goto loc_007008D2;  // 007007A2 jnz 0x007008D2
                Push(c, c.ecx);  // 007007A8 push ecx
                c.ecx = R32(c.esp + 0xCu);  // 007007A9 mov ecx, [esp+0x0C]
                c.eax = c.esp;  // 007007AD mov eax, esp
                Push(c, 0x6D3F00u);  // 007007AF push 0x6D3F00
                Push(c, 0x0u);  // 007007B4 push 0x00
                Push(c, 0x0u);  // 007007B6 push 0x00
                Push(c, 0x0u);  // 007007B8 push 0x00
                Push(c, 0x0u);  // 007007BA push 0x00
                W32(c.eax, c.ecx);  // 007007BC mov [eax], ecx
                CallAt(c, 0x0011A910, 0x007007C3);  // 007007BE call 0x0011A910
                c.esp = c.esp + 0x18u;  // 007007C3 add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 007007C6 mov al, 0x01
                return Ret(c);  // 007007C8 ret
            }
            Push(c, c.ecx);  // 007007C9 push ecx
            c.eax = c.esp;  // 007007CA mov eax, esp
            Push(c, 0x6F84C0u);  // 007007CC push 0x6F84C0
            goto loc_00700908;  // 007007D1 jmp 0x00700908
        }
        c.eax = c.esp + 0xCu;  // 007007D6 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 007007DA push eax
        Push(c, c.ecx);  // 007007DB push ecx
        c.eax = c.esp;  // 007007DC mov eax, esp
        Push(c, 0x181CF0u);  // 007007DE push 0x181CF0
        goto loc_00700872;  // 007007E3 jmp 0x00700872
    }
    if (c.eax != 0xB0956A12u) goto loc_007008D2;  // 007007ED jnz 0x007008D2
    Push(c, c.ecx);  // 007007F3 push ecx
    c.eax = c.esp;  // 007007F4 mov eax, esp
    Push(c, 0x6E7960u);  // 007007F6 push 0x6E7960
    goto loc_00700908;  // 007007FB jmp 0x00700908
loc_00700800:
    Push(c, c.ecx);  // 00700800 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00700801 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 00700805 mov eax, esp
    Push(c, 0x6DB020u);  // 00700807 push 0x6DB020
    Push(c, 0x0u);  // 0070080C push 0x00
    Push(c, 0x0u);  // 0070080E push 0x00
    Push(c, 0x0u);  // 00700810 push 0x00
    Push(c, 0x0u);  // 00700812 push 0x00
    W32(c.eax, c.ecx);  // 00700814 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0070081B);  // 00700816 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0070081B add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 0070081E mov al, 0x01
    return Ret(c);  // 00700820 ret
loc_00700821:
    if (c.eax > 0xE41B3CBDu) goto loc_007008BD;  // 00700826 jnbe 0x007008BD
    if (c.eax == 0xE41B3CBDu) goto loc_0070089C;  // 0070082C jz 0x0070089C
    if (c.eax > 0xC3A3968Au) goto loc_0070088B;  // 00700833 jnbe 0x0070088B
    if (c.eax != 0xC3A3968Au) {  // 00700835 jz 0x00700865
        if (c.eax != 0xB6956A69u) {  // 0070083C jz 0x00700858
            if (c.eax != 0xB90AB388u) goto loc_007008D2;  // 00700843 jnz 0x007008D2
            c.edx = c.esp + 0xCu;  // 00700849 lea edx, [esp+0x0C]
            Push(c, c.edx);  // 0070084D push edx
            Push(c, c.ecx);  // 0070084E push ecx
            c.eax = c.esp;  // 0070084F mov eax, esp
            Push(c, 0x6D4FF0u);  // 00700851 push 0x6D4FF0
            goto loc_00700872;  // 00700856 jmp 0x00700872
        }
        Push(c, c.ecx);  // 00700858 push ecx
        c.eax = c.esp;  // 00700859 mov eax, esp
        Push(c, 0x6E7A20u);  // 0070085B push 0x6E7A20
        goto loc_00700908;  // 00700860 jmp 0x00700908
    }
    c.eax = c.esp + 0xCu;  // 00700865 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00700869 push eax
    Push(c, c.ecx);  // 0070086A push ecx
    c.eax = c.esp;  // 0070086B mov eax, esp
    Push(c, 0x18C0B0u);  // 0070086D push 0x18C0B0
loc_00700872:
    c.ecx = R32(c.esp + 0x14u);  // 00700872 mov ecx, [esp+0x14]
    Push(c, 0x0u);  // 00700876 push 0x00
    Push(c, 0x0u);  // 00700878 push 0x00
    Push(c, 0x0u);  // 0070087A push 0x00
    Push(c, 0x0u);  // 0070087C push 0x00
    W32(c.eax, c.ecx);  // 0070087E mov [eax], ecx
    CallAt(c, 0x0045A6D0, 0x00700885);  // 00700880 call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 00700885 add esp, 0x1C
    SetLow8(c.eax, 0x1u);  // 00700888 mov al, 0x01
    return Ret(c);  // 0070088A ret
loc_0070088B:
    if (c.eax != 0xCF6C64D8u) goto loc_007008D2;  // 00700890 jnz 0x007008D2
    Push(c, c.ecx);  // 00700892 push ecx
    c.eax = c.esp;  // 00700893 mov eax, esp
    Push(c, 0x7001D0u);  // 00700895 push 0x7001D0
    goto loc_00700908;  // 0070089A jmp 0x00700908
loc_0070089C:
    Push(c, c.ecx);  // 0070089C push ecx
    c.ecx = R32(c.esp + 0xCu);  // 0070089D mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 007008A1 mov eax, esp
    Push(c, 0x6E77C0u);  // 007008A3 push 0x6E77C0
    Push(c, 0x0u);  // 007008A8 push 0x00
    Push(c, 0x0u);  // 007008AA push 0x00
    Push(c, 0x0u);  // 007008AC push 0x00
    Push(c, 0x0u);  // 007008AE push 0x00
    W32(c.eax, c.ecx);  // 007008B0 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x007008B7);  // 007008B2 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 007008B7 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 007008BA mov al, 0x01
    return Ret(c);  // 007008BC ret
loc_007008BD:
    if (c.eax == 0xE7D1FB8Bu) goto loc_00700900;  // 007008C2 jz 0x00700900
    if (c.eax == 0xFEB3A855u) goto loc_007008DF;  // 007008C9 jz 0x007008DF
    if (c.eax == 0xFF04651Eu) goto loc_007008D5;  // 007008D0 jz 0x007008D5
loc_007008D2:
    SetLow8(c.eax, 0u);  // 007008D2 xor al, al
    return Ret(c);  // 007008D4 ret
loc_007008D5:
    Push(c, c.ecx);  // 007008D5 push ecx
    c.eax = c.esp;  // 007008D6 mov eax, esp
    Push(c, 0x122CF0u);  // 007008D8 push 0x122CF0
    goto loc_00700908;  // 007008DD jmp 0x00700908
loc_007008DF:
    Push(c, c.ecx);  // 007008DF push ecx
    c.ecx = R32(c.esp + 0xCu);  // 007008E0 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 007008E4 mov eax, esp
    Push(c, 0x120B00u);  // 007008E6 push 0x120B00
    Push(c, 0x0u);  // 007008EB push 0x00
    Push(c, 0x0u);  // 007008ED push 0x00
    Push(c, 0x0u);  // 007008EF push 0x00
    Push(c, 0x0u);  // 007008F1 push 0x00
    W32(c.eax, c.ecx);  // 007008F3 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x007008FA);  // 007008F5 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 007008FA add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 007008FD mov al, 0x01
    return Ret(c);  // 007008FF ret
loc_00700900:
    Push(c, c.ecx);  // 00700900 push ecx
    c.eax = c.esp;  // 00700901 mov eax, esp
    Push(c, 0x6EFEA0u);  // 00700903 push 0x6EFEA0
loc_00700908:
    c.edx = R32(c.esp + 0x10u);  // 00700908 mov edx, [esp+0x10]
    Push(c, 0x0u);  // 0070090C push 0x00
    Push(c, 0x0u);  // 0070090E push 0x00
    Push(c, 0x0u);  // 00700910 push 0x00
    Push(c, 0x0u);  // 00700912 push 0x00
    W32(c.eax, c.edx);  // 00700914 mov [eax], edx
    CallAt(c, 0x0011A910, 0x0070091B);  // 00700916 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0070091B add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 0070091E mov al, 0x01
    return Ret(c);  // 00700920 ret
}

// BroLvl_mons1_AttachEjecterLoaderPasser (00702B30): calls ScrIface_Jump9E8 ("tag_leader"), ScriptKeyTable_GetString, ScrField_Slot_62BEA65 ("ejecter"), ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Index_PROLOGUE_13, ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Index_PROLOGUE_13, ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Index_PROLOGUE_13, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, ScrIface_Jump9E8, ScriptKeyTable_GetString, the script interface's GScr_LinkToTagWithOffset, ScrIface_Jump9E8 ("tag_loader"), ScriptKeyTable_GetString, ScrField_Slot_62BEA65 ("loader"), ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Index_PROLOGUE_13, ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Index_PROLOGUE_13, ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Index_PROLOGUE_13, ScrIface_Jump9E8 ("tag_passer"), ScriptKeyTable_GetString, ScrField_Slot_62BEA65 ("passer"), ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Index_PROLOGUE_13, ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Index_PROLOGUE_13, ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Index_PROLOGUE_13, ScrIface_Jump9E8, ScriptKeyTable_GetString, the script interface's GScr_LinkToTagWithOffset
void BroLvl_mons1_AttachEjecterLoaderPasser(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0xCu);  // 00702B30 mov eax, [esp+0x0C]
    c.esp = c.esp - 0x18u;  // 00702B34 sub esp, 0x18
    ua = c.eax;
    Push(c, c.ebx);  // 00702B39 push ebx
    Push(c, c.esi);  // 00702B3A push esi
    Push(c, c.edi);  // 00702B3B push edi
    if (ua == 0) {  // 00702B3C jnz 0x00702CDA
        c.esi = R32(c.esp + 0x28u);  // 00702B42 mov esi, [esp+0x28]
        Push(c, 0x7FF398u);  // 00702B46 push 0x7FF398
        Push(c, c.esi);  // 00702B4B push esi
        CallAt(c, 0x0011DB20, 0x00702B51);  // 00702B4C call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00702B51 add esp, 0x04
        if (c.eax == 0) {  // 00702B56 jnz 0x00702B5D
            c.eax = 0x922E94u;  // 00702B58 mov eax, 0x922E94
        }
        Push(c, 0x1B231515u);  // 00702B5D push 0x1B231515
        c.ecx = c.eax;  // 00702B62 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x00702B69);  // 00702B64 call 0x00458DA0
        c.ecx = c.eax;  // 00702B69 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x00702B70);  // 00702B6B call 0x0011DD20
        Push(c, 0x7FF390u);  // 00702B70 push 0x7FF390
        Push(c, c.ecx);  // 00702B75 push ecx
        c.eax = c.esp;  // 00702B76 mov eax, esp
        W32(c.eax, c.esi);  // 00702B78 mov [eax], esi
        CallAt(c, 0x0012C840, 0x00702B7F);  // 00702B7A call 0x0012C840
        c.esp = c.esp + 0x4u;  // 00702B7F add esp, 0x04
        c.ecx = c.eax;  // 00702B82 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x00702B89);  // 00702B84 call 0x0011DD20
        c.eax = c.esp + 0x30u;  // 00702B89 lea eax, [esp+0x30]
        Push(c, c.eax);  // 00702B8D push eax
        Push(c, c.esi);  // 00702B8E push esi
        W32(c.esp + 0x38u, 0x32AA25u);  // 00702B8F mov dword ptr [esp+0x38], 0x32AA25
        CallAt(c, 0x0011DB20, 0x00702B9C);  // 00702B97 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00702B9C add esp, 0x04
        if (c.eax == 0) {  // 00702BA1 jnz 0x00702BA8
            c.eax = 0x922E94u;  // 00702BA3 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 00702BA8 push 0xCBA2ABE2
        c.ecx = c.eax;  // 00702BAD mov ecx, eax
        CallAt(c, 0x004E9B30, 0x00702BB4);  // 00702BAF call 0x004E9B30
        c.ecx = c.eax;  // 00702BB4 mov ecx, eax
        CallAt(c, 0x00461030, 0x00702BBB);  // 00702BB6 call 0x00461030
        c.ecx = R32(0x8CD23Cu);  // 00702BBB mov ecx, [0x008CD23C]
        c.edx = c.esp + 0x30u;  // 00702BC1 lea edx, [esp+0x30]
        Push(c, c.edx);  // 00702BC5 push edx
        Push(c, c.esi);  // 00702BC6 push esi
        W32(c.eax, c.ecx);  // 00702BC7 mov [eax], ecx
        W32(c.esp + 0x38u, 0x351DE5u);  // 00702BC9 mov dword ptr [esp+0x38], 0x351DE5
        CallAt(c, 0x0011DB20, 0x00702BD6);  // 00702BD1 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00702BD6 add esp, 0x04
        if (c.eax == 0) {  // 00702BDB jnz 0x00702BE2
            c.eax = 0x922E94u;  // 00702BDD mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 00702BE2 push 0xCBA2ABE2
        c.ecx = c.eax;  // 00702BE7 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x00702BEE);  // 00702BE9 call 0x004E9B30
        c.ecx = c.eax;  // 00702BEE mov ecx, eax
        CallAt(c, 0x00461030, 0x00702BF5);  // 00702BF0 call 0x00461030
        c.ecx = R32(0x8CD254u);  // 00702BF5 mov ecx, [0x008CD254]
        c.edx = c.esp + 0x30u;  // 00702BFB lea edx, [esp+0x30]
        Push(c, c.edx);  // 00702BFF push edx
        Push(c, c.esi);  // 00702C00 push esi
        W32(c.eax, c.ecx);  // 00702C01 mov [eax], ecx
        W32(c.esp + 0x38u, 0xEF455C08u);  // 00702C03 mov dword ptr [esp+0x38], 0xEF455C08
        CallAt(c, 0x0011DB20, 0x00702C10);  // 00702C0B call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00702C10 add esp, 0x04
        if (c.eax == 0) {  // 00702C15 jnz 0x00702C1C
            c.eax = 0x922E94u;  // 00702C17 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 00702C1C push 0xCBA2ABE2
        c.ecx = c.eax;  // 00702C21 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x00702C28);  // 00702C23 call 0x004E9B30
        c.ecx = c.eax;  // 00702C28 mov ecx, eax
        CallAt(c, 0x00461030, 0x00702C2F);  // 00702C2A call 0x00461030
        c.ecx = R32(0x8CD290u);  // 00702C2F mov ecx, [0x008CD290]
        c.ebx = R32(c.esp + 0x2Cu);  // 00702C35 mov ebx, [esp+0x2C]
        Push(c, c.ebx);  // 00702C39 push ebx
        W32(c.eax, c.ecx);  // 00702C3A mov [eax], ecx
        CallAt(c, 0x0011DB20, 0x00702C41);  // 00702C3C call 0x0011DB20
        c.edi = c.eax;  // 00702C41 mov edi, eax
        c.esp = c.esp + 0x4u;  // 00702C43 add esp, 0x04
        if (c.edi == 0) {  // 00702C48 jnz 0x00702C4F
            c.edi = 0x922E94u;  // 00702C4A mov edi, 0x922E94
        }
        Push(c, 0xCC9734DCu);  // 00702C4F push 0xCC9734DC
        c.ecx = c.edi;  // 00702C54 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x00702C5B);  // 00702C56 call 0x0011DB70
        if (c.eax == 0) {  // 00702C5D jnz 0x00702C74
            c.edx = c.esp + 0x30u;  // 00702C5F lea edx, [esp+0x30]
            Push(c, c.edx);  // 00702C63 push edx
            Push(c, 0xCC9734DCu);  // 00702C64 push 0xCC9734DC
            c.ecx = c.edi;  // 00702C69 mov ecx, edi
            W32(c.esp + 0x38u, c.eax);  // 00702C6B mov [esp+0x38], eax
            CallAt(c, 0x00458E10, 0x00702C74);  // 00702C6F call 0x00458E10
        }
        c.xmm[0] = X86Xmm{};  // 00702C74 xorps xmm0, xmm0
        Push(c, c.esi);  // 00702C77 push esi
        W32(c.eax, c.esi);  // 00702C78 mov [eax], esi
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00702C7A movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00702C80 movss [esp+0x14], xmm0
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00702C86 movss [esp+0x18], xmm0
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00702C8C movss [esp+0x1C], xmm0
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00702C92 movss [esp+0x20], xmm0
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00702C98 movss [esp+0x24], xmm0
        CallAt(c, 0x0011DB20, 0x00702CA3);  // 00702C9E call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00702CA3 add esp, 0x04
        if (c.eax == 0) {  // 00702CA8 jnz 0x00702CAF
            c.eax = 0x922E94u;  // 00702CAA mov eax, 0x922E94
        }
        Push(c, 0x1B231515u);  // 00702CAF push 0x1B231515
        c.ecx = c.eax;  // 00702CB4 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x00702CBB);  // 00702CB6 call 0x00458DA0
        Push(c, 0x0u);  // 00702CBB push 0x00
        c.ecx = c.esp + 0x10u;  // 00702CBD lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00702CC1 push ecx
        c.edx = c.esp + 0x20u;  // 00702CC2 lea edx, [esp+0x20]
        Push(c, c.edx);  // 00702CC6 push edx
        Push(c, c.eax);  // 00702CC7 push eax
        Push(c, c.ebx);  // 00702CC8 push ebx
        Push(c, c.esi);  // 00702CC9 push esi
        CallAt(c, R32(0x9224F4u), 0x00702CD0);  // 00702CCA call [0x009224F4]
        c.esp = c.esp + 0x18u;  // 00702CD0 add esp, 0x18
        c.edi = Pop(c);  // 00702CD3 pop edi
        c.esi = Pop(c);  // 00702CD4 pop esi
        c.ebx = Pop(c);  // 00702CD5 pop ebx
        c.esp = c.esp + 0x18u;  // 00702CD6 add esp, 0x18
        return Ret(c);  // 00702CD9 ret
    }
    if (c.eax == 0x1u) {  // 00702CDD jnz 0x00702DDB
        c.esi = R32(c.esp + 0x28u);  // 00702CE3 mov esi, [esp+0x28]
        Push(c, 0x7FF384u);  // 00702CE7 push 0x7FF384
        Push(c, c.esi);  // 00702CEC push esi
        CallAt(c, 0x0011DB20, 0x00702CF2);  // 00702CED call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00702CF2 add esp, 0x04
        if (c.eax == 0) {  // 00702CF7 jnz 0x00702CFE
            c.eax = 0x922E94u;  // 00702CF9 mov eax, 0x922E94
        }
        Push(c, 0x1B231515u);  // 00702CFE push 0x1B231515
        c.ecx = c.eax;  // 00702D03 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x00702D0A);  // 00702D05 call 0x00458DA0
        c.ecx = c.eax;  // 00702D0A mov ecx, eax
        CallAt(c, 0x0011DD20, 0x00702D11);  // 00702D0C call 0x0011DD20
        Push(c, 0x7FF37Cu);  // 00702D11 push 0x7FF37C
        Push(c, c.ecx);  // 00702D16 push ecx
        c.eax = c.esp;  // 00702D17 mov eax, esp
        W32(c.eax, c.esi);  // 00702D19 mov [eax], esi
        CallAt(c, 0x0012C840, 0x00702D20);  // 00702D1B call 0x0012C840
        c.esp = c.esp + 0x4u;  // 00702D20 add esp, 0x04
        c.ecx = c.eax;  // 00702D23 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x00702D2A);  // 00702D25 call 0x0011DD20
        c.eax = c.esp + 0x30u;  // 00702D2A lea eax, [esp+0x30]
        Push(c, c.eax);  // 00702D2E push eax
        Push(c, c.esi);  // 00702D2F push esi
        W32(c.esp + 0x38u, 0x32AA25u);  // 00702D30 mov dword ptr [esp+0x38], 0x32AA25
        CallAt(c, 0x0011DB20, 0x00702D3D);  // 00702D38 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00702D3D add esp, 0x04
        if (c.eax == 0) {  // 00702D42 jnz 0x00702D49
            c.eax = 0x922E94u;  // 00702D44 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 00702D49 push 0xCBA2ABE2
        c.ecx = c.eax;  // 00702D4E mov ecx, eax
        CallAt(c, 0x004E9B30, 0x00702D55);  // 00702D50 call 0x004E9B30
        c.ecx = c.eax;  // 00702D55 mov ecx, eax
        CallAt(c, 0x00461030, 0x00702D5C);  // 00702D57 call 0x00461030
        c.ecx = R32(0x8CD2F0u);  // 00702D5C mov ecx, [0x008CD2F0]
        c.edx = c.esp + 0x30u;  // 00702D62 lea edx, [esp+0x30]
        Push(c, c.edx);  // 00702D66 push edx
        Push(c, c.esi);  // 00702D67 push esi
        W32(c.eax, c.ecx);  // 00702D68 mov [eax], ecx
        W32(c.esp + 0x38u, 0x351DE5u);  // 00702D6A mov dword ptr [esp+0x38], 0x351DE5
        CallAt(c, 0x0011DB20, 0x00702D77);  // 00702D72 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00702D77 add esp, 0x04
        if (c.eax == 0) {  // 00702D7C jnz 0x00702D83
            c.eax = 0x922E94u;  // 00702D7E mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 00702D83 push 0xCBA2ABE2
        c.ecx = c.eax;  // 00702D88 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x00702D8F);  // 00702D8A call 0x004E9B30
        c.ecx = c.eax;  // 00702D8F mov ecx, eax
        CallAt(c, 0x00461030, 0x00702D96);  // 00702D91 call 0x00461030
        c.ecx = R32(0x8CD308u);  // 00702D96 mov ecx, [0x008CD308]
        c.edx = c.esp + 0x30u;  // 00702D9C lea edx, [esp+0x30]
        Push(c, c.edx);  // 00702DA0 push edx
        Push(c, c.esi);  // 00702DA1 push esi
        W32(c.eax, c.ecx);  // 00702DA2 mov [eax], ecx
        W32(c.esp + 0x38u, 0xEF455C08u);  // 00702DA4 mov dword ptr [esp+0x38], 0xEF455C08
        CallAt(c, 0x0011DB20, 0x00702DB1);  // 00702DAC call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00702DB1 add esp, 0x04
        if (c.eax == 0) {  // 00702DB6 jnz 0x00702DBD
            c.eax = 0x922E94u;  // 00702DB8 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 00702DBD push 0xCBA2ABE2
        c.ecx = c.eax;  // 00702DC2 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x00702DC9);  // 00702DC4 call 0x004E9B30
        c.ecx = c.eax;  // 00702DC9 mov ecx, eax
        CallAt(c, 0x00461030, 0x00702DD0);  // 00702DCB call 0x00461030
        c.ecx = R32(0x8CD344u);  // 00702DD0 mov ecx, [0x008CD344]
        goto loc_00702ED7;  // 00702DD6 jmp 0x00702ED7
    }
    if (c.eax != 0x2u) goto loc_00702F3A;  // 00702DDE jnz 0x00702F3A
    c.esi = R32(c.esp + 0x28u);  // 00702DE4 mov esi, [esp+0x28]
    Push(c, 0x7FF370u);  // 00702DE8 push 0x7FF370
    Push(c, c.esi);  // 00702DED push esi
    CallAt(c, 0x0011DB20, 0x00702DF3);  // 00702DEE call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00702DF3 add esp, 0x04
    if (c.eax == 0) {  // 00702DF8 jnz 0x00702DFF
        c.eax = 0x922E94u;  // 00702DFA mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 00702DFF push 0x1B231515
    c.ecx = c.eax;  // 00702E04 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00702E0B);  // 00702E06 call 0x00458DA0
    c.ecx = c.eax;  // 00702E0B mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00702E12);  // 00702E0D call 0x0011DD20
    Push(c, 0x7FF368u);  // 00702E12 push 0x7FF368
    Push(c, c.ecx);  // 00702E17 push ecx
    c.eax = c.esp;  // 00702E18 mov eax, esp
    W32(c.eax, c.esi);  // 00702E1A mov [eax], esi
    CallAt(c, 0x0012C840, 0x00702E21);  // 00702E1C call 0x0012C840
    c.esp = c.esp + 0x4u;  // 00702E21 add esp, 0x04
    c.ecx = c.eax;  // 00702E24 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00702E2B);  // 00702E26 call 0x0011DD20
    c.eax = c.esp + 0x30u;  // 00702E2B lea eax, [esp+0x30]
    Push(c, c.eax);  // 00702E2F push eax
    Push(c, c.esi);  // 00702E30 push esi
    W32(c.esp + 0x38u, 0x32AA25u);  // 00702E31 mov dword ptr [esp+0x38], 0x32AA25
    CallAt(c, 0x0011DB20, 0x00702E3E);  // 00702E39 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00702E3E add esp, 0x04
    if (c.eax == 0) {  // 00702E43 jnz 0x00702E4A
        c.eax = 0x922E94u;  // 00702E45 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 00702E4A push 0xCBA2ABE2
    c.ecx = c.eax;  // 00702E4F mov ecx, eax
    CallAt(c, 0x004E9B30, 0x00702E56);  // 00702E51 call 0x004E9B30
    c.ecx = c.eax;  // 00702E56 mov ecx, eax
    CallAt(c, 0x00461030, 0x00702E5D);  // 00702E58 call 0x00461030
    c.ecx = R32(0x8CD350u);  // 00702E5D mov ecx, [0x008CD350]
    c.edx = c.esp + 0x30u;  // 00702E63 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00702E67 push edx
    Push(c, c.esi);  // 00702E68 push esi
    W32(c.eax, c.ecx);  // 00702E69 mov [eax], ecx
    W32(c.esp + 0x38u, 0x351DE5u);  // 00702E6B mov dword ptr [esp+0x38], 0x351DE5
    CallAt(c, 0x0011DB20, 0x00702E78);  // 00702E73 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00702E78 add esp, 0x04
    if (c.eax == 0) {  // 00702E7D jnz 0x00702E84
        c.eax = 0x922E94u;  // 00702E7F mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 00702E84 push 0xCBA2ABE2
    c.ecx = c.eax;  // 00702E89 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x00702E90);  // 00702E8B call 0x004E9B30
    c.ecx = c.eax;  // 00702E90 mov ecx, eax
    CallAt(c, 0x00461030, 0x00702E97);  // 00702E92 call 0x00461030
    c.ecx = R32(0x8CD35Cu);  // 00702E97 mov ecx, [0x008CD35C]
    c.edx = c.esp + 0x30u;  // 00702E9D lea edx, [esp+0x30]
    Push(c, c.edx);  // 00702EA1 push edx
    Push(c, c.esi);  // 00702EA2 push esi
    W32(c.eax, c.ecx);  // 00702EA3 mov [eax], ecx
    W32(c.esp + 0x38u, 0xEF455C08u);  // 00702EA5 mov dword ptr [esp+0x38], 0xEF455C08
    CallAt(c, 0x0011DB20, 0x00702EB2);  // 00702EAD call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00702EB2 add esp, 0x04
    if (c.eax == 0) {  // 00702EB7 jnz 0x00702EBE
        c.eax = 0x922E94u;  // 00702EB9 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 00702EBE push 0xCBA2ABE2
    c.ecx = c.eax;  // 00702EC3 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x00702ECA);  // 00702EC5 call 0x004E9B30
    c.ecx = c.eax;  // 00702ECA mov ecx, eax
    CallAt(c, 0x00461030, 0x00702ED1);  // 00702ECC call 0x00461030
    c.ecx = R32(0x8CD380u);  // 00702ED1 mov ecx, [0x008CD380]
loc_00702ED7:
    c.xmm[0] = X86Xmm{};  // 00702ED7 xorps xmm0, xmm0
    Push(c, c.esi);  // 00702EDA push esi
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00702EDB movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00702EE1 movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00702EE7 movss [esp+0x10], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00702EED movss [esp+0x24], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00702EF3 movss [esp+0x20], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00702EF9 movss [esp+0x1C], xmm0
    W32(c.eax, c.ecx);  // 00702EFF mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x00702F06);  // 00702F01 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00702F06 add esp, 0x04
    if (c.eax == 0) {  // 00702F0B jnz 0x00702F12
        c.eax = 0x922E94u;  // 00702F0D mov eax, 0x922E94
    }
    c.ecx = c.eax;  // 00702F12 mov ecx, eax
    Push(c, 0x1B231515u);  // 00702F14 push 0x1B231515
    CallAt(c, 0x00458DA0, 0x00702F1E);  // 00702F19 call 0x00458DA0
    Push(c, 0x0u);  // 00702F1E push 0x00
    c.edx = c.esp + 0x1Cu;  // 00702F20 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00702F24 push edx
    c.edx = R32(c.esp + 0x34u);  // 00702F25 mov edx, [esp+0x34]
    c.ecx = c.esp + 0x14u;  // 00702F29 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00702F2D push ecx
    Push(c, c.eax);  // 00702F2E push eax
    Push(c, c.edx);  // 00702F2F push edx
    Push(c, c.esi);  // 00702F30 push esi
    CallAt(c, R32(0x9224F4u), 0x00702F37);  // 00702F31 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 00702F37 add esp, 0x18
loc_00702F3A:
    c.edi = Pop(c);  // 00702F3A pop edi
    c.esi = Pop(c);  // 00702F3B pop esi
    c.ebx = Pop(c);  // 00702F3C pop ebx
    c.esp = c.esp + 0x18u;  // 00702F3D add esp, 0x18
    return Ret(c);  // 00702F40 ret
}

// BroLvl_mons1_InitDialogue (00708F00): calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_464110 ("MON_E05L05_HAW_BehindUsRe"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_464110 ("MON_E02L15_DEL_AmbushGetm"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_464110 ("MON_E05L07_HAW_KeepMoving"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_464110 ("MON_E05L09_HAW_GrabThatKr"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_464110 ("MON_E06L18_DEL_Brooklyngo"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_464110 ("MON_E06L12_HAW_DamnGrabTh"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_464110 ("MON_E05L04_HAW_KrautsGetO"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_464110 ("MON_E06L03_HAW_GrabAWindo"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_464110 ("MON_E05L07_HAW_KeepMoving"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_464110 ("MON_E05L08_HAW_TakeOutTha"), StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE
void BroLvl_mons1_InitDialogue(X86Context& c) {
    Push(c, c.ebp);  // 00708F00 push ebp
    c.ebp = c.esp;  // 00708F01 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 00708F03 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 00708F06 sub esp, 0x10
    c.ecx = R32(0x921FDCu);  // 00708F09 mov ecx, [0x00921FDC]
    Push(c, c.ebx);  // 00708F0F push ebx
    Push(c, c.ebp);  // 00708F10 push ebp
    Push(c, c.esi);  // 00708F11 push esi
    Push(c, c.edi);  // 00708F12 push edi
    c.eax = c.esp + 0x10u;  // 00708F13 lea eax, [esp+0x10]
    c.ebx = 0x7E3EFF51u;  // 00708F17 mov ebx, 0x7E3EFF51
    c.esi = 0xC54429A9u;  // 00708F1C mov esi, 0xC54429A9
    Push(c, c.eax);  // 00708F21 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00708F22 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 00708F28 mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.esi);  // 00708F2C mov [esp+0x14], esi
    CallAt(c, 0x004641E0, 0x00708F35);  // 00708F30 call 0x004641E0
    c.ecx = c.esp + 0x18u;  // 00708F35 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00708F39 push ecx
    c.edi = c.eax;  // 00708F3A mov edi, eax
    c.edx = c.esp + 0x14u;  // 00708F3C lea edx, [esp+0x14]
    Push(c, c.edx);  // 00708F40 push edx
    c.ecx = c.edi;  // 00708F41 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x00708F48);  // 00708F43 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 00708F48 mov eax, [esp+0x10]
    c.ecx = R32(c.edi + 0x8u);  // 00708F4C mov ecx, [edi+0x08]
    c.ebp = 0u;  // 00708F4F xor ebp, ebp
    if (c.eax == c.ecx) {  // 00708F53 jnz 0x00708F70
        c.eax = c.esp + 0x18u;  // 00708F55 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00708F59 push eax
        c.ecx = c.esp + 0x14u;  // 00708F5A lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00708F5E push ecx
        c.ecx = c.edi;  // 00708F5F mov ecx, edi
        W32(c.esp + 0x20u, c.ebx);  // 00708F61 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00708F65 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00708F6E);  // 00708F69 call 0x004608A0
        c.eax = R32(c.eax);  // 00708F6E mov eax, [eax]
    }
    c.edx = R32(0x8CBA20u);  // 00708F70 mov edx, [0x008CBA20]
    W32(c.eax + 0xCu, c.edx);  // 00708F76 mov [eax+0x0C], edx
    Push(c, 0x81C538u);  // 00708F79 push 0x81C538
    c.eax = c.esp + 0x1Cu;  // 00708F7E lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00708F82 push eax
    c.ecx = c.esp + 0x18u;  // 00708F83 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00708F87 push ecx
    c.ecx = R32(0x921FDCu);  // 00708F88 mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x124u;  // 00708F8E add ecx, 0x124
    W32(c.esp + 0x24u, 0x7A410782u);  // 00708F94 mov dword ptr [esp+0x24], 0x7A410782
    W32(c.esp + 0x1Cu, c.esi);  // 00708F9C mov [esp+0x1C], esi
    CallAt(c, 0x00464110, 0x00708FA5);  // 00708FA0 call 0x00464110
    c.ecx = c.eax;  // 00708FA5 mov ecx, eax
    CallAt(c, 0x00461120, 0x00708FAC);  // 00708FA7 call 0x00461120
    c.ecx = c.eax;  // 00708FAC mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00708FB3);  // 00708FAE call 0x0011DD20
    c.ecx = R32(0x921FDCu);  // 00708FB3 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 00708FB9 lea edx, [esp+0x18]
    c.ebx = 0x52DBE3EEu;  // 00708FBD mov ebx, 0x52DBE3EE
    Push(c, c.edx);  // 00708FC2 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00708FC3 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00708FC9 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.esi);  // 00708FCD mov [esp+0x1C], esi
    CallAt(c, 0x004641E0, 0x00708FD6);  // 00708FD1 call 0x004641E0
    c.edi = c.eax;  // 00708FD6 mov edi, eax
    c.eax = c.esp + 0x10u;  // 00708FD8 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00708FDC push eax
    c.ecx = c.esp + 0x1Cu;  // 00708FDD lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00708FE1 push ecx
    c.ecx = c.edi;  // 00708FE2 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x00708FE9);  // 00708FE4 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00708FE9 mov eax, [esp+0x18]
    if (c.eax == R32(c.edi + 0x8u)) {  // 00708FF0 jnz 0x0070900D
        c.edx = c.esp + 0x18u;  // 00708FF2 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00708FF6 push edx
        c.eax = c.esp + 0x14u;  // 00708FF7 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00708FFB push eax
        c.ecx = c.edi;  // 00708FFC mov ecx, edi
        W32(c.esp + 0x20u, c.ebx);  // 00708FFE mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00709002 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070900B);  // 00709006 call 0x004608A0
        c.eax = R32(c.eax);  // 0070900B mov eax, [eax]
    }
    c.ecx = R32(0x8CBD5Cu);  // 0070900D mov ecx, [0x008CBD5C]
    W32(c.eax + 0xCu, c.ecx);  // 00709013 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 00709016 mov ecx, [0x00921FDC]
    Push(c, 0x81C51Cu);  // 0070901C push 0x81C51C
    c.edx = c.esp + 0x1Cu;  // 00709021 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00709025 push edx
    c.eax = c.esp + 0x18u;  // 00709026 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070902A push eax
    c.ecx = c.ecx + 0x124u;  // 0070902B add ecx, 0x124
    W32(c.esp + 0x24u, c.ebx);  // 00709031 mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.esi);  // 00709035 mov [esp+0x1C], esi
    CallAt(c, 0x00464110, 0x0070903E);  // 00709039 call 0x00464110
    c.ecx = c.eax;  // 0070903E mov ecx, eax
    CallAt(c, 0x00461120, 0x00709045);  // 00709040 call 0x00461120
    c.ecx = c.eax;  // 00709045 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0070904C);  // 00709047 call 0x0011DD20
    c.ecx = c.esp + 0x18u;  // 0070904C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00709050 push ecx
    c.ecx = R32(0x921FDCu);  // 00709051 mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x1D8u;  // 00709057 add ecx, 0x1D8
    W32(c.esp + 0x14u, c.ebx);  // 0070905D mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.esi);  // 00709061 mov [esp+0x1C], esi
    CallAt(c, 0x004641E0, 0x0070906A);  // 00709065 call 0x004641E0
    c.edi = c.eax;  // 0070906A mov edi, eax
    c.edx = c.esp + 0x10u;  // 0070906C lea edx, [esp+0x10]
    Push(c, c.edx);  // 00709070 push edx
    c.eax = c.esp + 0x1Cu;  // 00709071 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00709075 push eax
    c.ecx = c.edi;  // 00709076 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0070907D);  // 00709078 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070907D mov eax, [esp+0x18]
    if (c.eax == R32(c.edi + 0x8u)) {  // 00709084 jnz 0x007090A1
        c.ecx = c.esp + 0x18u;  // 00709086 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0070908A push ecx
        c.edx = c.esp + 0x14u;  // 0070908B lea edx, [esp+0x14]
        Push(c, c.edx);  // 0070908F push edx
        c.ecx = c.edi;  // 00709090 mov ecx, edi
        W32(c.esp + 0x20u, c.ebx);  // 00709092 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00709096 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070909F);  // 0070909A call 0x004608A0
        c.eax = R32(c.eax);  // 0070909F mov eax, [eax]
    }
    c.ecx = R32(0x8CBDECu);  // 007090A1 mov ecx, [0x008CBDEC]
    W32(c.eax + 0xCu, c.ecx);  // 007090A7 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 007090AA mov ecx, [0x00921FDC]
    Push(c, 0x81C500u);  // 007090B0 push 0x81C500
    c.edx = c.esp + 0x1Cu;  // 007090B5 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 007090B9 push edx
    c.eax = c.esp + 0x18u;  // 007090BA lea eax, [esp+0x18]
    Push(c, c.eax);  // 007090BE push eax
    c.ecx = c.ecx + 0x124u;  // 007090BF add ecx, 0x124
    W32(c.esp + 0x24u, 0xC6A2B6E1u);  // 007090C5 mov dword ptr [esp+0x24], 0xC6A2B6E1
    W32(c.esp + 0x1Cu, c.esi);  // 007090CD mov [esp+0x1C], esi
    CallAt(c, 0x00464110, 0x007090D6);  // 007090D1 call 0x00464110
    c.ecx = c.eax;  // 007090D6 mov ecx, eax
    CallAt(c, 0x00461120, 0x007090DD);  // 007090D8 call 0x00461120
    c.ecx = c.eax;  // 007090DD mov ecx, eax
    CallAt(c, 0x0011DD20, 0x007090E4);  // 007090DF call 0x0011DD20
    Push(c, 0x81C4E4u);  // 007090E4 push 0x81C4E4
    c.ecx = c.esp + 0x1Cu;  // 007090E9 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007090ED push ecx
    c.ecx = R32(0x921FDCu);  // 007090EE mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 007090F4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 007090F8 push edx
    c.ecx = c.ecx + 0x124u;  // 007090F9 add ecx, 0x124
    W32(c.esp + 0x24u, 0x57D972BEu);  // 007090FF mov dword ptr [esp+0x24], 0x57D972BE
    W32(c.esp + 0x1Cu, c.esi);  // 00709107 mov [esp+0x1C], esi
    CallAt(c, 0x00464110, 0x00709110);  // 0070910B call 0x00464110
    c.ecx = c.eax;  // 00709110 mov ecx, eax
    CallAt(c, 0x00461120, 0x00709117);  // 00709112 call 0x00461120
    c.ecx = c.eax;  // 00709117 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0070911E);  // 00709119 call 0x0011DD20
    c.ecx = R32(0x921FDCu);  // 0070911E mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 00709124 lea eax, [esp+0x18]
    c.ebx = 0x2A9B3197u;  // 00709128 mov ebx, 0x2A9B3197
    Push(c, c.eax);  // 0070912D push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070912E add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00709134 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.esi);  // 00709138 mov [esp+0x1C], esi
    CallAt(c, 0x004641E0, 0x00709141);  // 0070913C call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00709141 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00709145 push ecx
    c.edi = c.eax;  // 00709146 mov edi, eax
    c.edx = c.esp + 0x1Cu;  // 00709148 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070914C push edx
    c.ecx = c.edi;  // 0070914D mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x00709154);  // 0070914F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00709154 mov eax, [esp+0x18]
    if (c.eax == R32(c.edi + 0x8u)) {  // 0070915B jnz 0x00709178
        c.eax = c.esp + 0x18u;  // 0070915D lea eax, [esp+0x18]
        Push(c, c.eax);  // 00709161 push eax
        c.ecx = c.esp + 0x14u;  // 00709162 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00709166 push ecx
        c.ecx = c.edi;  // 00709167 mov ecx, edi
        W32(c.esp + 0x20u, c.ebx);  // 00709169 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070916D mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00709176);  // 00709171 call 0x004608A0
        c.eax = R32(c.eax);  // 00709176 mov eax, [eax]
    }
    c.edx = R32(0x8CBD68u);  // 00709178 mov edx, [0x008CBD68]
    W32(c.eax + 0xCu, c.edx);  // 0070917E mov [eax+0x0C], edx
    Push(c, 0x81C4C8u);  // 00709181 push 0x81C4C8
    c.eax = c.esp + 0x1Cu;  // 00709186 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0070918A push eax
    c.ecx = c.esp + 0x18u;  // 0070918B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0070918F push ecx
    c.ecx = R32(0x921FDCu);  // 00709190 mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x124u;  // 00709196 add ecx, 0x124
    W32(c.esp + 0x24u, c.ebx);  // 0070919C mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.esi);  // 007091A0 mov [esp+0x1C], esi
    CallAt(c, 0x00464110, 0x007091A9);  // 007091A4 call 0x00464110
    c.ecx = c.eax;  // 007091A9 mov ecx, eax
    CallAt(c, 0x00461120, 0x007091B0);  // 007091AB call 0x00461120
    c.ecx = c.eax;  // 007091B0 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x007091B7);  // 007091B2 call 0x0011DD20
    c.ecx = R32(0x921FDCu);  // 007091B7 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 007091BD lea edx, [esp+0x18]
    Push(c, c.edx);  // 007091C1 push edx
    c.ecx = c.ecx + 0x1D8u;  // 007091C2 add ecx, 0x1D8
    W32(c.esp + 0x14u, c.ebx);  // 007091C8 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.esi);  // 007091CC mov [esp+0x1C], esi
    CallAt(c, 0x004641E0, 0x007091D5);  // 007091D0 call 0x004641E0
    c.edi = c.eax;  // 007091D5 mov edi, eax
    c.eax = c.esp + 0x10u;  // 007091D7 lea eax, [esp+0x10]
    Push(c, c.eax);  // 007091DB push eax
    c.ecx = c.esp + 0x1Cu;  // 007091DC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007091E0 push ecx
    c.ecx = c.edi;  // 007091E1 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x007091E8);  // 007091E3 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 007091E8 mov eax, [esp+0x18]
    if (c.eax == R32(c.edi + 0x8u)) {  // 007091EF jnz 0x0070920C
        c.edx = c.esp + 0x18u;  // 007091F1 lea edx, [esp+0x18]
        Push(c, c.edx);  // 007091F5 push edx
        c.eax = c.esp + 0x14u;  // 007091F6 lea eax, [esp+0x14]
        Push(c, c.eax);  // 007091FA push eax
        c.ecx = c.edi;  // 007091FB mov ecx, edi
        W32(c.esp + 0x20u, c.ebx);  // 007091FD mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00709201 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070920A);  // 00709205 call 0x004608A0
        c.eax = R32(c.eax);  // 0070920A mov eax, [eax]
    }
    c.ecx = R32(0x8CBDF8u);  // 0070920C mov ecx, [0x008CBDF8]
    W32(c.eax + 0xCu, c.ecx);  // 00709212 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 00709215 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070921B lea edx, [esp+0x18]
    c.ebx = 0x82F10DCBu;  // 0070921F mov ebx, 0x82F10DCB
    Push(c, c.edx);  // 00709224 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00709225 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070922B mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.esi);  // 0070922F mov [esp+0x1C], esi
    CallAt(c, 0x004641E0, 0x00709238);  // 00709233 call 0x004641E0
    c.edi = c.eax;  // 00709238 mov edi, eax
    c.eax = c.esp + 0x10u;  // 0070923A lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070923E push eax
    c.ecx = c.esp + 0x1Cu;  // 0070923F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00709243 push ecx
    c.ecx = c.edi;  // 00709244 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0070924B);  // 00709246 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070924B mov eax, [esp+0x18]
    if (c.eax == R32(c.edi + 0x8u)) {  // 00709252 jnz 0x0070926F
        c.edx = c.esp + 0x18u;  // 00709254 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00709258 push edx
        c.eax = c.esp + 0x14u;  // 00709259 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070925D push eax
        c.ecx = c.edi;  // 0070925E mov ecx, edi
        W32(c.esp + 0x20u, c.ebx);  // 00709260 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00709264 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070926D);  // 00709268 call 0x004608A0
        c.eax = R32(c.eax);  // 0070926D mov eax, [eax]
    }
    c.ecx = R32(0x8CBD74u);  // 0070926F mov ecx, [0x008CBD74]
    W32(c.eax + 0xCu, c.ecx);  // 00709275 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 00709278 mov ecx, [0x00921FDC]
    Push(c, 0x81C4ACu);  // 0070927E push 0x81C4AC
    c.edx = c.esp + 0x1Cu;  // 00709283 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00709287 push edx
    c.eax = c.esp + 0x18u;  // 00709288 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070928C push eax
    c.ecx = c.ecx + 0x124u;  // 0070928D add ecx, 0x124
    W32(c.esp + 0x24u, c.ebx);  // 00709293 mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.esi);  // 00709297 mov [esp+0x1C], esi
    CallAt(c, 0x00464110, 0x007092A0);  // 0070929B call 0x00464110
    c.ecx = c.eax;  // 007092A0 mov ecx, eax
    CallAt(c, 0x00461120, 0x007092A7);  // 007092A2 call 0x00461120
    c.ecx = c.eax;  // 007092A7 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x007092AE);  // 007092A9 call 0x0011DD20
    c.ecx = c.esp + 0x18u;  // 007092AE lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 007092B2 push ecx
    c.ecx = R32(0x921FDCu);  // 007092B3 mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x1D8u;  // 007092B9 add ecx, 0x1D8
    W32(c.esp + 0x14u, c.ebx);  // 007092BF mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.esi);  // 007092C3 mov [esp+0x1C], esi
    CallAt(c, 0x004641E0, 0x007092CC);  // 007092C7 call 0x004641E0
    c.edi = c.eax;  // 007092CC mov edi, eax
    c.edx = c.esp + 0x10u;  // 007092CE lea edx, [esp+0x10]
    Push(c, c.edx);  // 007092D2 push edx
    c.eax = c.esp + 0x1Cu;  // 007092D3 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 007092D7 push eax
    c.ecx = c.edi;  // 007092D8 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x007092DF);  // 007092DA call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 007092DF mov eax, [esp+0x18]
    if (c.eax == R32(c.edi + 0x8u)) {  // 007092E6 jnz 0x00709303
        c.ecx = c.esp + 0x18u;  // 007092E8 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 007092EC push ecx
        c.edx = c.esp + 0x14u;  // 007092ED lea edx, [esp+0x14]
        Push(c, c.edx);  // 007092F1 push edx
        c.ecx = c.edi;  // 007092F2 mov ecx, edi
        W32(c.esp + 0x20u, c.ebx);  // 007092F4 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 007092F8 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00709301);  // 007092FC call 0x004608A0
        c.eax = R32(c.eax);  // 00709301 mov eax, [eax]
    }
    c.ecx = R32(0x8CBE04u);  // 00709303 mov ecx, [0x008CBE04]
    W32(c.eax + 0xCu, c.ecx);  // 00709309 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070930C mov ecx, [0x00921FDC]
    Push(c, 0x81C490u);  // 00709312 push 0x81C490
    c.edx = c.esp + 0x1Cu;  // 00709317 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070931B push edx
    c.eax = c.esp + 0x18u;  // 0070931C lea eax, [esp+0x18]
    c.ebx = 0x24ECFA5Bu;  // 00709320 mov ebx, 0x24ECFA5B
    Push(c, c.eax);  // 00709325 push eax
    c.ecx = c.ecx + 0x124u;  // 00709326 add ecx, 0x124
    W32(c.esp + 0x24u, c.ebx);  // 0070932C mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.esi);  // 00709330 mov [esp+0x1C], esi
    CallAt(c, 0x00464110, 0x00709339);  // 00709334 call 0x00464110
    c.ecx = c.eax;  // 00709339 mov ecx, eax
    CallAt(c, 0x00461120, 0x00709340);  // 0070933B call 0x00461120
    c.ecx = c.eax;  // 00709340 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00709347);  // 00709342 call 0x0011DD20
    c.ecx = c.esp + 0x18u;  // 00709347 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0070934B push ecx
    c.ecx = R32(0x921FDCu);  // 0070934C mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x19Cu;  // 00709352 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00709358 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.esi);  // 0070935C mov [esp+0x1C], esi
    CallAt(c, 0x004641E0, 0x00709365);  // 00709360 call 0x004641E0
    c.edi = c.eax;  // 00709365 mov edi, eax
    c.edx = c.esp + 0x10u;  // 00709367 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0070936B push edx
    c.eax = c.esp + 0x1Cu;  // 0070936C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00709370 push eax
    c.ecx = c.edi;  // 00709371 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x00709378);  // 00709373 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00709378 mov eax, [esp+0x18]
    if (c.eax == R32(c.edi + 0x8u)) {  // 0070937F jnz 0x0070939C
        c.ecx = c.esp + 0x18u;  // 00709381 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00709385 push ecx
        c.edx = c.esp + 0x14u;  // 00709386 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0070938A push edx
        c.ecx = c.edi;  // 0070938B mov ecx, edi
        W32(c.esp + 0x20u, c.ebx);  // 0070938D mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00709391 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070939A);  // 00709395 call 0x004608A0
        c.eax = R32(c.eax);  // 0070939A mov eax, [eax]
    }
    c.ecx = R32(0x8CBDD4u);  // 0070939C mov ecx, [0x008CBDD4]
    W32(c.eax + 0xCu, c.ecx);  // 007093A2 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 007093A5 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 007093AB lea edx, [esp+0x18]
    c.ebx = 0xEAD40C38u;  // 007093AF mov ebx, 0xEAD40C38
    Push(c, c.edx);  // 007093B4 push edx
    c.ecx = c.ecx + 0x19Cu;  // 007093B5 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 007093BB mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.esi);  // 007093BF mov [esp+0x1C], esi
    CallAt(c, 0x004641E0, 0x007093C8);  // 007093C3 call 0x004641E0
    c.edi = c.eax;  // 007093C8 mov edi, eax
    c.eax = c.esp + 0x10u;  // 007093CA lea eax, [esp+0x10]
    Push(c, c.eax);  // 007093CE push eax
    c.ecx = c.esp + 0x1Cu;  // 007093CF lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007093D3 push ecx
    c.ecx = c.edi;  // 007093D4 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x007093DB);  // 007093D6 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 007093DB mov eax, [esp+0x18]
    if (c.eax == R32(c.edi + 0x8u)) {  // 007093E2 jnz 0x007093FF
        c.edx = c.esp + 0x18u;  // 007093E4 lea edx, [esp+0x18]
        Push(c, c.edx);  // 007093E8 push edx
        c.eax = c.esp + 0x14u;  // 007093E9 lea eax, [esp+0x14]
        Push(c, c.eax);  // 007093ED push eax
        c.ecx = c.edi;  // 007093EE mov ecx, edi
        W32(c.esp + 0x20u, c.ebx);  // 007093F0 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 007093F4 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x007093FD);  // 007093F8 call 0x004608A0
        c.eax = R32(c.eax);  // 007093FD mov eax, [eax]
    }
    c.ecx = R32(0x8CBD80u);  // 007093FF mov ecx, [0x008CBD80]
    W32(c.eax + 0xCu, c.ecx);  // 00709405 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 00709408 mov ecx, [0x00921FDC]
    Push(c, 0x81C474u);  // 0070940E push 0x81C474
    c.edx = c.esp + 0x1Cu;  // 00709413 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00709417 push edx
    c.eax = c.esp + 0x18u;  // 00709418 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070941C push eax
    c.ecx = c.ecx + 0x124u;  // 0070941D add ecx, 0x124
    W32(c.esp + 0x24u, c.ebx);  // 00709423 mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.esi);  // 00709427 mov [esp+0x1C], esi
    CallAt(c, 0x00464110, 0x00709430);  // 0070942B call 0x00464110
    c.ecx = c.eax;  // 00709430 mov ecx, eax
    CallAt(c, 0x00461120, 0x00709437);  // 00709432 call 0x00461120
    c.ecx = c.eax;  // 00709437 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0070943E);  // 00709439 call 0x0011DD20
    Push(c, 0x81C500u);  // 0070943E push 0x81C500
    c.ecx = c.esp + 0x1Cu;  // 00709443 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00709447 push ecx
    c.ecx = R32(0x921FDCu);  // 00709448 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070944E lea edx, [esp+0x18]
    Push(c, c.edx);  // 00709452 push edx
    c.ecx = c.ecx + 0x124u;  // 00709453 add ecx, 0x124
    W32(c.esp + 0x24u, 0x42AECC20u);  // 00709459 mov dword ptr [esp+0x24], 0x42AECC20
    W32(c.esp + 0x1Cu, c.esi);  // 00709461 mov [esp+0x1C], esi
    CallAt(c, 0x00464110, 0x0070946A);  // 00709465 call 0x00464110
    c.ecx = c.eax;  // 0070946A mov ecx, eax
    CallAt(c, 0x00461120, 0x00709471);  // 0070946C call 0x00461120
    c.ecx = c.eax;  // 00709471 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00709478);  // 00709473 call 0x0011DD20
    Push(c, 0x81C458u);  // 00709478 push 0x81C458
    c.eax = c.esp + 0x1Cu;  // 0070947D lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00709481 push eax
    c.ecx = c.esp + 0x18u;  // 00709482 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00709486 push ecx
    c.ecx = R32(0x921FDCu);  // 00709487 mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x124u;  // 0070948D add ecx, 0x124
    W32(c.esp + 0x24u, 0xC90BE20Bu);  // 00709493 mov dword ptr [esp+0x24], 0xC90BE20B
    W32(c.esp + 0x1Cu, c.esi);  // 0070949B mov [esp+0x1C], esi
    CallAt(c, 0x00464110, 0x007094A4);  // 0070949F call 0x00464110
    c.ecx = c.eax;  // 007094A4 mov ecx, eax
    CallAt(c, 0x00461120, 0x007094AB);  // 007094A6 call 0x00461120
    c.ecx = c.eax;  // 007094AB mov ecx, eax
    CallAt(c, 0x0011DD20, 0x007094B2);  // 007094AD call 0x0011DD20
    c.ecx = R32(0x921FDCu);  // 007094B2 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 007094B8 lea edx, [esp+0x18]
    c.edi = 0x80F26E57u;  // 007094BC mov edi, 0x80F26E57
    Push(c, c.edx);  // 007094C1 push edx
    c.ecx = c.ecx + 0x19Cu;  // 007094C2 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 007094C8 mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.esi);  // 007094CC mov [esp+0x1C], esi
    CallAt(c, 0x004641E0, 0x007094D5);  // 007094D0 call 0x004641E0
    c.esi = c.eax;  // 007094D5 mov esi, eax
    c.eax = c.esp + 0x10u;  // 007094D7 lea eax, [esp+0x10]
    Push(c, c.eax);  // 007094DB push eax
    c.ecx = c.esp + 0x1Cu;  // 007094DC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007094E0 push ecx
    c.ecx = c.esi;  // 007094E1 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x007094E8);  // 007094E3 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 007094E8 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 007094EF jnz 0x0070951D
        c.edx = c.esp + 0x18u;  // 007094F1 lea edx, [esp+0x18]
        Push(c, c.edx);  // 007094F5 push edx
        c.eax = c.esp + 0x14u;  // 007094F6 lea eax, [esp+0x14]
        Push(c, c.eax);  // 007094FA push eax
        c.ecx = c.esi;  // 007094FB mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 007094FD mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 00709501 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070950A);  // 00709505 call 0x004608A0
        c.eax = R32(c.eax);  // 0070950A mov eax, [eax]
        c.ecx = R32(0x8CBA14u);  // 0070950C mov ecx, [0x008CBA14]
        W32(c.eax + 0xCu, c.ecx);  // 00709512 mov [eax+0x0C], ecx
        c.edi = Pop(c);  // 00709515 pop edi
        c.esi = Pop(c);  // 00709516 pop esi
        c.ebp = Pop(c);  // 00709517 pop ebp
        c.ebx = Pop(c);  // 00709518 pop ebx
        c.esp = c.ebp;  // 00709519 mov esp, ebp
        c.ebp = Pop(c);  // 0070951B pop ebp
        return Ret(c);  // 0070951C ret
    }
    c.edx = R32(0x8CBA14u);  // 0070951D mov edx, [0x008CBA14]
    c.edi = Pop(c);  // 00709523 pop edi
    W32(c.eax + 0xCu, c.edx);  // 00709524 mov [eax+0x0C], edx
    c.esi = Pop(c);  // 00709527 pop esi
    c.ebp = Pop(c);  // 00709528 pop ebp
    c.ebx = Pop(c);  // 00709529 pop ebx
    c.esp = c.ebp;  // 0070952A mov esp, ebp
    c.ebp = Pop(c);  // 0070952C pop ebp
    return Ret(c);  // 0070952D ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006D72A0) { decomp::BroLvl_mons1_FindZones(ctx); }
DECOMP_FUNC(006E8AA0) { decomp::BroLvl_mons1_Event5MillAssaultSetup(ctx); }
DECOMP_FUNC(006EC8C0) { decomp::BroLvl_mons1_DelaneyMclaughlinSetup(ctx); }
DECOMP_FUNC(006F7BB0) { decomp::BroLvl_mons1_CleanupRail(ctx); }
DECOMP_FUNC(006FE9D0) { decomp::BroLvl_mons1_Start_JeepCrashFlash(ctx); }
DECOMP_FUNC(006FEFD0) { decomp::BroLvl_mons1_StartJeepCrewThreads(ctx); }
DECOMP_FUNC(00700420) { decomp::LevelScript_mons1_CallFunctionByHash(ctx); }
DECOMP_FUNC(00702B30) { decomp::BroLvl_mons1_AttachEjecterLoaderPasser(ctx); }
DECOMP_FUNC(00708F00) { decomp::BroLvl_mons1_InitDialogue(ctx); }
