// script / ORAN mission section, agent 1 round 71: oran level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_oran_LookupThreadInfoByHash (004861C0): a piece of FUN_00485f70 (+0x250); the level's script thread for a name hash: its function and arguments written through the out pointers (a search tree of compares); a loop
void BroLvl_oran_LookupThreadInfoByHash(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 004861C0 mov eax, [esp+0x04]
    if (c.eax > 0x80CAB64Fu) goto loc_0048711A;  // 004861C9 jnbe 0x0048711A
    if (c.eax == 0x80CAB64Fu) goto loc_0048634E;  // 004861CF jz 0x0048634E
    if (c.eax > 0x30248704u) goto loc_00486AA9;  // 004861DA jnbe 0x00486AA9
    if (c.eax == 0x30248704u) goto loc_004862B2;  // 004861E0 jz 0x004862B2
    if (c.eax > 0x1791F035u) goto loc_0048679B;  // 004861EB jnbe 0x0048679B
    if (c.eax == 0x1791F035u) goto loc_0048675E;  // 004861F1 jz 0x0048675E
    if (c.eax > 0x881AAD6u) goto loc_004864E7;  // 004861FC jnbe 0x004864E7
    if (c.eax == 0x881AAD6u) goto loc_0048634E;  // 00486202 jz 0x0048634E
    if (c.eax > 0x5374CC6u) goto loc_004863D3;  // 0048620D jnbe 0x004863D3
    if (c.eax == 0x5374CC6u) goto loc_00486C01;  // 00486213 jz 0x00486C01
    if (c.eax > 0x398AE8u) goto loc_00486328;  // 0048621E jnbe 0x00486328
    if (c.eax == 0x398AE8u) goto loc_004862EF;  // 00486224 jz 0x004862EF
    if (c.eax > 0x325B53u) goto loc_00486291;  // 0048622F jnbe 0x00486291
    if (c.eax == 0x325B53u) goto loc_00486254;  // 00486231 jz 0x00486254
    if (c.eax == 0x1B227u) goto loc_00486F5D;  // 00486238 jz 0x00486F5D
    if (c.eax == 0x1B6CDu) goto loc_0048634E;  // 00486243 jz 0x0048634E
    ua = c.eax; ub = 0x30B1C2u;  // 00486249 cmp eax, 0x30B1C2
loc_0048624E:
    if (ua != ub) goto loc_00486386;  // 0048624E jnz 0x00486386 (the zero flag of the cmp or test before each way in)
loc_00486254:
    c.eax = R32(c.esp + 0x8u);  // 00486254 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0048625A jz 0x00486262
        W32(c.eax, 0x0u);  // 0048625C mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00486262 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00486268 jz 0x00486270
        W32(c.eax, 0x45CFD0u);  // 0048626A mov dword ptr [eax], 0x45CFD0
    }
    c.eax = R32(c.esp + 0x10u);  // 00486270 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00486276 jz 0x0048627E
        W32(c.eax, 0x0u);  // 00486278 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0048627E mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00486386;  // 00486284 jz 0x00486386
    W32(c.eax, 0x45E330u);  // 0048628A mov dword ptr [eax], 0x45E330
    return Ret(c);  // 00486290 ret
loc_00486291:
    if (c.eax == 0x339844u) goto loc_00486389;  // 00486296 jz 0x00486389
    if (c.eax == 0x382B25u) goto loc_0048634E;  // 004862A1 jz 0x0048634E
    ua = c.eax; ub = 0x38B194u;  // 004862A7 cmp eax, 0x38B194
loc_004862AC:
    if (ua != ub) goto loc_00486386;  // 004862AC jnz 0x00486386 (the zero flag of the cmp or test before each way in)
loc_004862B2:
    c.eax = R32(c.esp + 0x8u);  // 004862B2 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 004862B8 jz 0x004862C0
        W32(c.eax, 0x0u);  // 004862BA mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 004862C0 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 004862C6 jz 0x004862CE
        W32(c.eax, 0x458F30u);  // 004862C8 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 004862CE mov eax, [esp+0x10]
    if (c.eax != 0) {  // 004862D4 jz 0x004862DC
        W32(c.eax, 0x0u);  // 004862D6 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 004862DC mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00486386;  // 004862E2 jz 0x00486386
    W32(c.eax, 0x458EC0u);  // 004862E8 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 004862EE ret
loc_004862EF:
    c.eax = R32(c.esp + 0x8u);  // 004862EF mov eax, [esp+0x08]
    if (c.eax != 0) {  // 004862F5 jz 0x004862FD
        W32(c.eax, 0x0u);  // 004862F7 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 004862FD mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00486303 jz 0x0048630B
        W32(c.eax, 0x458F30u);  // 00486305 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0048630B mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00486311 jz 0x00486319
        W32(c.eax, 0x0u);  // 00486313 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00486319 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00486386;  // 0048631F jz 0x00486386
    W32(c.eax, 0x458EC0u);  // 00486321 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00486327 ret
loc_00486328:
    if (c.eax > 0x2D62A20u) goto loc_004863C2;  // 0048632D jnbe 0x004863C2
    if (c.eax == 0x2D62A20u) goto loc_0048634E;  // 00486333 jz 0x0048634E
    if (c.eax == 0x3BEA65u) goto loc_00486389;  // 0048633A jz 0x00486389
    if (c.eax == 0x1757A0Eu) goto loc_00486499;  // 00486341 jz 0x00486499
    ua = c.eax; ub = 0x26E8E55u;  // 00486347 cmp eax, 0x26E8E55
loc_0048634C:
    if (ua != ub) goto loc_00486386;  // 0048634C jnz 0x00486386 (the zero flag of the cmp or test before each way in)
loc_0048634E:
    c.eax = R32(c.esp + 0x8u);  // 0048634E mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00486354 jz 0x0048635C
        W32(c.eax, 0x11DA60u);  // 00486356 mov dword ptr [eax], 0x11DA60
    }
    c.eax = R32(c.esp + 0xCu);  // 0048635C mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00486362 jz 0x0048636A
        W32(c.eax, 0x458F30u);  // 00486364 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0048636A mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00486370 jz 0x00486378
        W32(c.eax, 0x11DA70u);  // 00486372 mov dword ptr [eax], 0x11DA70
    }
    c.eax = R32(c.esp + 0x14u);  // 00486378 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00486386;  // 0048637E jz 0x00486386
    W32(c.eax, 0x458EC0u);  // 00486380 mov dword ptr [eax], 0x458EC0
loc_00486386:
    return Ret(c);  // 00486386 ret
loc_00486387:
    if (ua != ub) goto loc_00486386;  // 00486387 jnz 0x00486386 (the zero flag of the cmp or test before each way in)
loc_00486389:
    c.eax = R32(c.esp + 0x8u);  // 00486389 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0048638F jz 0x00486397
        W32(c.eax, 0x0u);  // 00486391 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00486397 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0048639D jz 0x004863A5
        W32(c.eax, 0x458E20u);  // 0048639F mov dword ptr [eax], 0x458E20
    }
    c.eax = R32(c.esp + 0x10u);  // 004863A5 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 004863AB jz 0x004863B3
        W32(c.eax, 0x0u);  // 004863AD mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 004863B3 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00486386;  // 004863B9 jz 0x00486386
    W32(c.eax, 0x458EC0u);  // 004863BB mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 004863C1 ret
loc_004863C2:
    if (c.eax == 0x2F1DFC6u) goto loc_0048634E;  // 004863C7 jz 0x0048634E
    ua = c.eax; ub = 0x3375C37u;  // 004863C9 cmp eax, 0x3375C37
    goto loc_0048634C;  // 004863CE jmp 0x0048634C
loc_004863D3:
    if (c.eax <= 0x62BEA65u) {  // 004863D8 jnbe 0x0048646A
        if (c.eax == 0x62BEA65u) goto loc_00486537;  // 004863DE jz 0x00486537
        if (c.eax <= 0x5C4CEB7u) {  // 004863E9 jnbe 0x0048644A
            if (c.eax == 0x5C4CEB7u) goto loc_00486254;  // 004863EB jz 0x00486254
            if (c.eax != 0x53FE992u) {  // 004863F6 jz 0x0048640D
                if (c.eax == 0x5903940u) goto loc_0048634E;  // 004863FD jz 0x0048634E
    ua = c.eax; ub = 0x5A82FEDu;  // 00486403 cmp eax, 0x5A82FED
                goto loc_0048634C;  // 00486408 jmp 0x0048634C
            }
            c.eax = R32(c.esp + 0x8u);  // 0048640D mov eax, [esp+0x08]
            if (c.eax != 0) {  // 00486413 jz 0x0048641B
                W32(c.eax, 0x0u);  // 00486415 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 0048641B mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 00486421 jz 0x00486429
                W32(c.eax, 0x45E600u);  // 00486423 mov dword ptr [eax], 0x45E600
            }
            c.eax = R32(c.esp + 0x10u);  // 00486429 mov eax, [esp+0x10]
            if (c.eax != 0) {  // 0048642F jz 0x00486437
                W32(c.eax, 0x0u);  // 00486431 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 00486437 mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_00486386;  // 0048643D jz 0x00486386
            W32(c.eax, 0x45E660u);  // 00486443 mov dword ptr [eax], 0x45E660
            return Ret(c);  // 00486449 ret
        }
        if (c.eax == 0x5D2529Au) goto loc_00486537;  // 0048644F jz 0x00486537
        if (c.eax == 0x605894Eu) goto loc_00486254;  // 0048645A jz 0x00486254
    ua = c.eax; ub = 0x627AAA5u;  // 00486460 cmp eax, 0x627AAA5
        goto loc_0048634C;  // 00486465 jmp 0x0048634C
    }
    if (c.eax > 0x718B2C3u) goto loc_004864D6;  // 0048646F jnbe 0x004864D6
    if (c.eax == 0x718B2C3u) goto loc_00486389;  // 00486471 jz 0x00486389
    if (c.eax == 0x6F63273u) goto loc_0048634E;  // 0048647C jz 0x0048634E
    if (c.eax == 0x70009E5u) goto loc_00486499;  // 00486487 jz 0x00486499
    ua = c.eax; ub = 0x70B8A34u;  // 00486489 cmp eax, 0x70B8A34
    goto loc_0048634C;  // 0048648E jmp 0x0048634C
loc_00486493:
    if (ua != ub) goto loc_00486386;  // 00486493 jnz 0x00486386 (the zero flag of the cmp or test before each way in)
loc_00486499:
    c.eax = R32(c.esp + 0x8u);  // 00486499 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0048649F jz 0x004864A7
        W32(c.eax, 0x11DA40u);  // 004864A1 mov dword ptr [eax], 0x11DA40
    }
    c.eax = R32(c.esp + 0xCu);  // 004864A7 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 004864AD jz 0x004864B5
        W32(c.eax, 0x458ED0u);  // 004864AF mov dword ptr [eax], 0x458ED0
    }
    c.eax = R32(c.esp + 0x10u);  // 004864B5 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 004864BB jz 0x004864C3
        W32(c.eax, 0x11DA90u);  // 004864BD mov dword ptr [eax], 0x11DA90
    }
    c.eax = R32(c.esp + 0x14u);  // 004864C3 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00486386;  // 004864C9 jz 0x00486386
    W32(c.eax, 0x458EC0u);  // 004864CF mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 004864D5 ret
loc_004864D6:
    if (c.eax == 0x7355C08u) goto loc_00486499;  // 004864DB jz 0x00486499
    ua = c.eax; ub = 0x86550BEu;  // 004864DD cmp eax, 0x86550BE
    goto loc_0048634C;  // 004864E2 jmp 0x0048634C
loc_004864E7:
    if (c.eax > 0xFEDDBEAu) goto loc_00486652;  // 004864EC jnbe 0x00486652
    if (c.eax == 0xFEDDBEAu) goto loc_0048634E;  // 004864F2 jz 0x0048634E
    if (c.eax > 0xCCEE5C1u) goto loc_004865D1;  // 004864FD jnbe 0x004865D1
    if (c.eax == 0xCCEE5C1u) goto loc_00486721;  // 00486503 jz 0x00486721
    if (c.eax > 0xBC3EFC4u) goto loc_004865B1;  // 0048650E jnbe 0x004865B1
    if (c.eax == 0xBC3EFC4u) goto loc_0048634E;  // 00486514 jz 0x0048634E
    if (c.eax == 0x95A5675u) goto loc_00486574;  // 0048651F jz 0x00486574
    if (c.eax == 0xAA8C328u) goto loc_00486389;  // 00486526 jz 0x00486389
    ua = c.eax; ub = 0xAEDCB08u;  // 0048652C cmp eax, 0xAEDCB08
loc_00486531:
    if (ua != ub) goto loc_00486386;  // 00486531 jnz 0x00486386 (the zero flag of the cmp or test before each way in)
loc_00486537:
    c.eax = R32(c.esp + 0x8u);  // 00486537 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0048653D jz 0x00486545
        W32(c.eax, 0x11EFC0u);  // 0048653F mov dword ptr [eax], 0x11EFC0
    }
    c.eax = R32(c.esp + 0xCu);  // 00486545 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0048654B jz 0x00486553
        W32(c.eax, 0x458E70u);  // 0048654D mov dword ptr [eax], 0x458E70
    }
    c.eax = R32(c.esp + 0x10u);  // 00486553 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00486559 jz 0x00486561
        W32(c.eax, 0x11DAC0u);  // 0048655B mov dword ptr [eax], 0x11DAC0
    }
    c.eax = R32(c.esp + 0x14u);  // 00486561 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00486386;  // 00486567 jz 0x00486386
    W32(c.eax, 0x45BC10u);  // 0048656D mov dword ptr [eax], 0x45BC10
    return Ret(c);  // 00486573 ret
loc_00486574:
    c.eax = R32(c.esp + 0x8u);  // 00486574 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0048657A jz 0x00486582
        W32(c.eax, 0x0u);  // 0048657C mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00486582 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00486588 jz 0x00486590
        W32(c.eax, 0x458F30u);  // 0048658A mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00486590 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00486596 jz 0x0048659E
        W32(c.eax, 0x0u);  // 00486598 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0048659E mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00486386;  // 004865A4 jz 0x00486386
    W32(c.eax, 0x458EC0u);  // 004865AA mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 004865B0 ret
loc_004865B1:
    if (c.eax == 0xBFD0E20u) goto loc_0048634E;  // 004865B6 jz 0x0048634E
    if (c.eax == 0xC4D3FA0u) goto loc_00486537;  // 004865C1 jz 0x00486537
    ua = c.eax; ub = 0xCA29C7Fu;  // 004865C7 cmp eax, 0xCA29C7F
    goto loc_0048671B;  // 004865CC jmp 0x0048671B
loc_004865D1:
    if (c.eax > 0xE625B35u) goto loc_0048663D;  // 004865D6 jnbe 0x0048663D
    if (c.eax == 0xE625B35u) goto loc_0048634E;  // 004865D8 jz 0x0048634E
    if (c.eax == 0xD60FB3Du) goto loc_00486600;  // 004865E3 jz 0x00486600
    if (c.eax == 0xE22C955u) goto loc_0048634E;  // 004865EA jz 0x0048634E
    ua = c.eax; ub = 0xE297820u;  // 004865F0 cmp eax, 0xE297820
    goto loc_0048634C;  // 004865F5 jmp 0x0048634C
loc_004865FA:
    if (ua != ub) goto loc_00486386;  // 004865FA jnz 0x00486386 (the zero flag of the cmp or test before each way in)
loc_00486600:
    c.eax = R32(c.esp + 0x8u);  // 00486600 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00486606 jz 0x0048660E
        W32(c.eax, 0x0u);  // 00486608 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0048660E mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00486614 jz 0x0048661C
        W32(c.eax, 0x458F30u);  // 00486616 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0048661C mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00486622 jz 0x0048662A
        W32(c.eax, 0x0u);  // 00486624 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0048662A mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00486386;  // 00486630 jz 0x00486386
    W32(c.eax, 0x458EC0u);  // 00486636 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0048663C ret
loc_0048663D:
    if (c.eax == 0xF865995u) goto loc_0048634E;  // 00486642 jz 0x0048634E
    ua = c.eax; ub = 0xFC14A52u;  // 00486648 cmp eax, 0xFC14A52
    goto loc_00486387;  // 0048664D jmp 0x00486387
loc_00486652:
    if (c.eax <= 0x16257847u) {  // 00486657 jnbe 0x004866DE
        if (c.eax == 0x16257847u) goto loc_00486389;  // 0048665D jz 0x00486389
        if (c.eax <= 0x147BEB00u) {  // 00486668 jnbe 0x004866C9
            if (c.eax == 0x147BEB00u) goto loc_0048634E;  // 0048666A jz 0x0048634E
            if (c.eax != 0x12993A44u) {  // 00486675 jz 0x0048668C
                if (c.eax == 0x14264808u) goto loc_00486499;  // 0048667C jz 0x00486499
    ua = c.eax; ub = 0x142A3D9Eu;  // 00486682 cmp eax, 0x142A3D9E
                goto loc_00486531;  // 00486687 jmp 0x00486531
            }
            c.eax = R32(c.esp + 0x8u);  // 0048668C mov eax, [esp+0x08]
            if (c.eax != 0) {  // 00486692 jz 0x0048669A
                W32(c.eax, 0x0u);  // 00486694 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 0048669A mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 004866A0 jz 0x004866A8
                W32(c.eax, 0x45BC20u);  // 004866A2 mov dword ptr [eax], 0x45BC20
            }
            c.eax = R32(c.esp + 0x10u);  // 004866A8 mov eax, [esp+0x10]
            if (c.eax != 0) {  // 004866AE jz 0x004866B6
                W32(c.eax, 0x0u);  // 004866B0 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 004866B6 mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_00486386;  // 004866BC jz 0x00486386
            W32(c.eax, 0x45BC80u);  // 004866C2 mov dword ptr [eax], 0x45BC80
            return Ret(c);  // 004866C8 ret
        }
        if (c.eax == 0x14B95ADAu) goto loc_00486389;  // 004866CE jz 0x00486389
    ua = c.eax; ub = 0x16246D58u;  // 004866D4 cmp eax, 0x16246D58
        goto loc_0048634C;  // 004866D9 jmp 0x0048634C
    }
    if (c.eax <= 0x17138232u) {  // 004866E3 jnbe 0x0048670B
        if (c.eax == 0x17138232u) goto loc_00486537;  // 004866E5 jz 0x00486537
        if (c.eax == 0x1666E7CFu) goto loc_00486499;  // 004866F0 jz 0x00486499
        if (c.eax == 0x166FE566u) goto loc_00486499;  // 004866FB jz 0x00486499
    ua = c.eax; ub = 0x16E6CF7Eu;  // 00486701 cmp eax, 0x16E6CF7E
        goto loc_00486531;  // 00486706 jmp 0x00486531
    }
    if (c.eax == 0x1751689Cu) goto loc_0048634E;  // 00486710 jz 0x0048634E
    ua = c.eax; ub = 0x175567A8u;  // 00486716 cmp eax, 0x175567A8
loc_0048671B:
    if (ua != ub) goto loc_00486386;  // 0048671B jnz 0x00486386 (the zero flag of the cmp or test before each way in)
loc_00486721:
    c.eax = R32(c.esp + 0x8u);  // 00486721 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00486727 jz 0x0048672F
        W32(c.eax, 0x0u);  // 00486729 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0048672F mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00486735 jz 0x0048673D
        W32(c.eax, 0x458F30u);  // 00486737 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0048673D mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00486743 jz 0x0048674B
        W32(c.eax, 0x0u);  // 00486745 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0048674B mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00486386;  // 00486751 jz 0x00486386
    W32(c.eax, 0x458EC0u);  // 00486757 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0048675D ret
loc_0048675E:
    c.eax = R32(c.esp + 0x8u);  // 0048675E mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00486764 jz 0x0048676C
        W32(c.eax, 0x0u);  // 00486766 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0048676C mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00486772 jz 0x0048677A
        W32(c.eax, 0x45E150u);  // 00486774 mov dword ptr [eax], 0x45E150
    }
    c.eax = R32(c.esp + 0x10u);  // 0048677A mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00486780 jz 0x00486788
        W32(c.eax, 0x0u);  // 00486782 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00486788 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00486386;  // 0048678E jz 0x00486386
    W32(c.eax, 0x45E330u);  // 00486794 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 0048679A ret
loc_0048679B:
    if (c.eax <= 0x2297B461u) {  // 004867A0 jnbe 0x004868F5
        if (c.eax == 0x2297B461u) goto loc_00486499;  // 004867A6 jz 0x00486499
        if (c.eax <= 0x1E0D2E88u) {  // 004867B1 jnbe 0x00486859
            if (c.eax == 0x1E0D2E88u) goto loc_00486537;  // 004867B7 jz 0x00486537
            if (c.eax <= 0x1A7E7545u) {  // 004867C2 jnbe 0x00486817
                if (c.eax == 0x1A7E7545u) goto loc_00486537;  // 004867C4 jz 0x00486537
                if (c.eax <= 0x18CD6AF8u) {  // 004867CF jnbe 0x004867F7
                    if (c.eax == 0x18CD6AF8u) goto loc_0048634E;  // 004867D1 jz 0x0048634E
                    if (c.eax == 0x185CAC5Bu) goto loc_0048634E;  // 004867DC jz 0x0048634E
                    if (c.eax == 0x185DADCAu) goto loc_00486389;  // 004867E7 jz 0x00486389
    ua = c.eax; ub = 0x18B0887Bu;  // 004867ED cmp eax, 0x18B0887B
                    goto loc_00486387;  // 004867F2 jmp 0x00486387
                }
                if (c.eax == 0x19738AF8u) goto loc_00486389;  // 004867FC jz 0x00486389
                if (c.eax == 0x19A3D654u) goto loc_00486389;  // 00486807 jz 0x00486389
    ua = c.eax; ub = 0x19C98AF3u;  // 0048680D cmp eax, 0x19C98AF3
                goto loc_00486387;  // 00486812 jmp 0x00486387
            }
            if (c.eax <= 0x1CCAAAF3u) {  // 0048681C jnbe 0x00486844
                if (c.eax == 0x1CCAAAF3u) goto loc_0048634E;  // 0048681E jz 0x0048634E
                if (c.eax == 0x1AA720D8u) goto loc_0048634E;  // 00486829 jz 0x0048634E
                if (c.eax == 0x1CC418A4u) goto loc_00486537;  // 00486834 jz 0x00486537
    ua = c.eax; ub = 0x1CC76848u;  // 0048683A cmp eax, 0x1CC76848
                goto loc_00486531;  // 0048683F jmp 0x00486531
            }
            if (c.eax == 0x1DE0C645u) goto loc_00486721;  // 00486849 jz 0x00486721
    ua = c.eax; ub = 0x1E04C0EBu;  // 0048684F cmp eax, 0x1E04C0EB
            goto loc_004865FA;  // 00486854 jmp 0x004865FA
        }
        if (c.eax <= 0x217D7784u) {  // 0048685E jnbe 0x004868B3
            if (c.eax == 0x217D7784u) goto loc_00486389;  // 00486860 jz 0x00486389
            if (c.eax <= 0x1EF653F9u) {  // 0048686B jnbe 0x00486893
                if (c.eax == 0x1EF653F9u) goto loc_00486600;  // 0048686D jz 0x00486600
                if (c.eax == 0x1E46F957u) goto loc_00486389;  // 00486878 jz 0x00486389
                if (c.eax == 0x1EA97196u) goto loc_00486389;  // 00486883 jz 0x00486389
    ua = c.eax; ub = 0x1EE3F374u;  // 00486889 cmp eax, 0x1EE3F374
                goto loc_0048634C;  // 0048688E jmp 0x0048634C
            }
            if (c.eax == 0x1FBF2135u) goto loc_00486537;  // 00486898 jz 0x00486537
            if (c.eax == 0x20B11EFCu) goto loc_0048634E;  // 004868A3 jz 0x0048634E
    ua = c.eax; ub = 0x210B183Cu;  // 004868A9 cmp eax, 0x210B183C
            goto loc_00486531;  // 004868AE jmp 0x00486531
        }
        if (c.eax <= 0x2266F963u) {  // 004868B8 jnbe 0x004868E0
            if (c.eax == 0x2266F963u) goto loc_0048634E;  // 004868BA jz 0x0048634E
            if (c.eax == 0x2181000Bu) goto loc_00486721;  // 004868C5 jz 0x00486721
            if (c.eax == 0x22282CA0u) goto loc_00486537;  // 004868D0 jz 0x00486537
    ua = c.eax; ub = 0x2263CE3Du;  // 004868D6 cmp eax, 0x2263CE3D
            goto loc_0048634C;  // 004868DB jmp 0x0048634C
        }
        if (c.eax == 0x227464A0u) goto loc_0048634E;  // 004868E5 jz 0x0048634E
    ua = c.eax; ub = 0x22950D34u;  // 004868EB cmp eax, 0x22950D34
        goto loc_00486531;  // 004868F0 jmp 0x00486531
    }
    if (c.eax <= 0x2AFA5406u) {  // 004868FA jnbe 0x004869A2
        if (c.eax == 0x2AFA5406u) goto loc_00486721;  // 00486900 jz 0x00486721
        if (c.eax <= 0x27CC2178u) {  // 0048690B jnbe 0x00486960
            if (c.eax == 0x27CC2178u) goto loc_00486600;  // 0048690D jz 0x00486600
            if (c.eax <= 0x257ACBA4u) {  // 00486918 jnbe 0x00486940
                if (c.eax == 0x257ACBA4u) goto loc_0048634E;  // 0048691A jz 0x0048634E
                if (c.eax == 0x22CB4CDDu) goto loc_00486537;  // 00486925 jz 0x00486537
                if (c.eax == 0x230139DEu) goto loc_004862B2;  // 00486930 jz 0x004862B2
    ua = c.eax; ub = 0x236FC839u;  // 00486936 cmp eax, 0x236FC839
                goto loc_004865FA;  // 0048693B jmp 0x004865FA
            }
            if (c.eax == 0x25BF26C6u) goto loc_00486499;  // 00486945 jz 0x00486499
            if (c.eax == 0x262B2A4Bu) goto loc_00486389;  // 00486950 jz 0x00486389
    ua = c.eax; ub = 0x2663B762u;  // 00486956 cmp eax, 0x2663B762
            goto loc_0048634C;  // 0048695B jmp 0x0048634C
        }
        if (c.eax <= 0x28667A5Bu) {  // 00486965 jnbe 0x0048698D
            if (c.eax == 0x28667A5Bu) goto loc_00486600;  // 00486967 jz 0x00486600
            if (c.eax == 0x27ED5A85u) goto loc_0048634E;  // 00486972 jz 0x0048634E
            if (c.eax == 0x27F6BBD8u) goto loc_0048634E;  // 0048697D jz 0x0048634E
    ua = c.eax; ub = 0x2861269Au;  // 00486983 cmp eax, 0x2861269A
            goto loc_0048634C;  // 00486988 jmp 0x0048634C
        }
        if (c.eax == 0x28CE30A6u) goto loc_00486537;  // 00486992 jz 0x00486537
    ua = c.eax; ub = 0x2A11980Eu;  // 00486998 cmp eax, 0x2A11980E
        goto loc_00486531;  // 0048699D jmp 0x00486531
    }
    if (c.eax <= 0x2DF5BA35u) {  // 004869A7 jnbe 0x00486A2E
        if (c.eax == 0x2DF5BA35u) goto loc_0048634E;  // 004869AD jz 0x0048634E
        if (c.eax <= 0x2D7DB3F6u) {  // 004869B8 jnbe 0x00486A19
            if (c.eax == 0x2D7DB3F6u) goto loc_004862B2;  // 004869BA jz 0x004862B2
            if (c.eax != 0x2CD69A2Au) {  // 004869C5 jz 0x004869DC
                if (c.eax == 0x2CDBAAD4u) goto loc_00486389;  // 004869CC jz 0x00486389
    ua = c.eax; ub = 0x2D4A70B5u;  // 004869D2 cmp eax, 0x2D4A70B5
                goto loc_00486493;  // 004869D7 jmp 0x00486493
            }
            c.eax = R32(c.esp + 0x8u);  // 004869DC mov eax, [esp+0x08]
            if (c.eax != 0) {  // 004869E2 jz 0x004869EA
                W32(c.eax, 0x0u);  // 004869E4 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 004869EA mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 004869F0 jz 0x004869F8
                W32(c.eax, 0x45E270u);  // 004869F2 mov dword ptr [eax], 0x45E270
            }
            c.eax = R32(c.esp + 0x10u);  // 004869F8 mov eax, [esp+0x10]
            if (c.eax != 0) {  // 004869FE jz 0x00486A06
                W32(c.eax, 0x0u);  // 00486A00 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 00486A06 mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_00486386;  // 00486A0C jz 0x00486386
            W32(c.eax, 0x45E330u);  // 00486A12 mov dword ptr [eax], 0x45E330
            return Ret(c);  // 00486A18 ret
        }
        if (c.eax == 0x2DAE9972u) goto loc_00486537;  // 00486A1E jz 0x00486537
    ua = c.eax; ub = 0x2DEF95A4u;  // 00486A24 cmp eax, 0x2DEF95A4
        goto loc_00486387;  // 00486A29 jmp 0x00486387
    }
    if (c.eax <= 0x2F31323Bu) {  // 00486A33 jnbe 0x00486A94
        if (c.eax != 0x2F31323Bu) {  // 00486A35 jz 0x00486A57
            if (c.eax == 0x2EBDBC24u) goto loc_0048634E;  // 00486A3C jz 0x0048634E
            if (c.eax == 0x2EECEFB8u) goto loc_00486389;  // 00486A47 jz 0x00486389
    ua = c.eax; ub = 0x2F2D9764u;  // 00486A4D cmp eax, 0x2F2D9764
            goto loc_0048634C;  // 00486A52 jmp 0x0048634C
        }
        c.eax = R32(c.esp + 0x8u);  // 00486A57 mov eax, [esp+0x08]
        if (c.eax != 0) {  // 00486A5D jz 0x00486A65
            W32(c.eax, 0x0u);  // 00486A5F mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 00486A65 mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 00486A6B jz 0x00486A73
            W32(c.eax, 0x458F30u);  // 00486A6D mov dword ptr [eax], 0x458F30
        }
        c.eax = R32(c.esp + 0x10u);  // 00486A73 mov eax, [esp+0x10]
        if (c.eax != 0) {  // 00486A79 jz 0x00486A81
            W32(c.eax, 0x0u);  // 00486A7B mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 00486A81 mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_00486386;  // 00486A87 jz 0x00486386
        W32(c.eax, 0x458EC0u);  // 00486A8D mov dword ptr [eax], 0x458EC0
        return Ret(c);  // 00486A93 ret
    }
    if (c.eax == 0x2F66B4D8u) goto loc_0048634E;  // 00486A99 jz 0x0048634E
    ua = c.eax; ub = 0x2F68C7A5u;  // 00486A9F cmp eax, 0x2F68C7A5
    goto loc_004865FA;  // 00486AA4 jmp 0x004865FA
loc_00486AA9:
    if (c.eax > 0x644536D0u) goto loc_00486E07;  // 00486AAE jnbe 0x00486E07
    if (c.eax == 0x644536D0u) goto loc_0048634E;  // 00486AB4 jz 0x0048634E
    if (c.eax > 0x4C7E3571u) goto loc_00486C53;  // 00486ABF jnbe 0x00486C53
    if (c.eax == 0x4C7E3571u) goto loc_0048634E;  // 00486AC5 jz 0x0048634E
    if (c.eax <= 0x3DBA7DEAu) {  // 00486AD0 jnbe 0x00486B7E
        if (c.eax == 0x3DBA7DEAu) goto loc_00486499;  // 00486AD6 jz 0x00486499
        if (c.eax <= 0x35EE66AFu) {  // 00486AE1 jnbe 0x00486B36
            if (c.eax == 0x35EE66AFu) goto loc_00486499;  // 00486AE3 jz 0x00486499
            if (c.eax <= 0x33197128u) {  // 00486AEE jnbe 0x00486B16
                if (c.eax == 0x33197128u) goto loc_00486537;  // 00486AF0 jz 0x00486537
                if (c.eax == 0x31AAF853u) goto loc_00486600;  // 00486AFB jz 0x00486600
                if (c.eax == 0x32222D6Eu) goto loc_0048634E;  // 00486B06 jz 0x0048634E
    ua = c.eax; ub = 0x32292CF8u;  // 00486B0C cmp eax, 0x32292CF8
                goto loc_0048634C;  // 00486B11 jmp 0x0048634C
            }
            if (c.eax == 0x33A4EA6Cu) goto loc_0048634E;  // 00486B1B jz 0x0048634E
            if (c.eax == 0x34314719u) goto loc_00486389;  // 00486B26 jz 0x00486389
    ua = c.eax; ub = 0x358AD77Bu;  // 00486B2C cmp eax, 0x358AD77B
            goto loc_0048671B;  // 00486B31 jmp 0x0048671B
        }
        if (c.eax <= 0x3873520Au) {  // 00486B3B jnbe 0x00486B69
            if (c.eax == 0x3873520Au) goto loc_00486499;  // 00486B3D jz 0x00486499
            if (c.eax == 0x35F3ABC6u) goto loc_00486537;  // 00486B48 jz 0x00486537
            if (c.eax == 0x380A75C4u) goto loc_0048634E;  // 00486B53 jz 0x0048634E
            if (c.eax != 0x384AD510u) goto loc_00486386;  // 00486B5E jnz 0x00486386
            goto loc_00486574;  // 00486B64 jmp 0x00486574
        }
        if (c.eax == 0x3BFCF651u) goto loc_00486537;  // 00486B6E jz 0x00486537
    ua = c.eax; ub = 0x3D130364u;  // 00486B74 cmp eax, 0x3D130364
        goto loc_004862AC;  // 00486B79 jmp 0x004862AC
    }
    if (c.eax <= 0x46861906u) {  // 00486B83 jnbe 0x00486BD8
        if (c.eax == 0x46861906u) goto loc_00486537;  // 00486B85 jz 0x00486537
        if (c.eax <= 0x4225D5C5u) {  // 00486B90 jnbe 0x00486BB8
            if (c.eax == 0x4225D5C5u) goto loc_00486600;  // 00486B92 jz 0x00486600
            if (c.eax == 0x3FD9BE84u) goto loc_00486721;  // 00486B9D jz 0x00486721
            if (c.eax == 0x41A569D7u) goto loc_00486499;  // 00486BA8 jz 0x00486499
    ua = c.eax; ub = 0x41A849D7u;  // 00486BAE cmp eax, 0x41A849D7
            goto loc_00486531;  // 00486BB3 jmp 0x00486531
        }
        if (c.eax == 0x42F377F3u) goto loc_00486721;  // 00486BBD jz 0x00486721
        if (c.eax == 0x44AF95A3u) goto loc_00486389;  // 00486BC8 jz 0x00486389
    ua = c.eax; ub = 0x460BF109u;  // 00486BCE cmp eax, 0x460BF109
        goto loc_0048634C;  // 00486BD3 jmp 0x0048634C
    }
    if (c.eax > 0x4AF51227u) goto loc_00486C3E;  // 00486BDD jnbe 0x00486C3E
    if (c.eax == 0x4AF51227u) goto loc_0048634E;  // 00486BDF jz 0x0048634E
    if (c.eax == 0x474F5086u) goto loc_00486C01;  // 00486BEA jz 0x00486C01
    if (c.eax == 0x484FD687u) goto loc_0048634E;  // 00486BF1 jz 0x0048634E
    ua = c.eax; ub = 0x4A3B5A6Cu;  // 00486BF7 cmp eax, 0x4A3B5A6C
    goto loc_0048634C;  // 00486BFC jmp 0x0048634C
loc_00486C01:
    c.eax = R32(c.esp + 0x8u);  // 00486C01 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00486C07 jz 0x00486C0F
        W32(c.eax, 0x0u);  // 00486C09 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00486C0F mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00486C15 jz 0x00486C1D
        W32(c.eax, 0x458F30u);  // 00486C17 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00486C1D mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00486C23 jz 0x00486C2B
        W32(c.eax, 0x0u);  // 00486C25 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00486C2B mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00486386;  // 00486C31 jz 0x00486386
    W32(c.eax, 0x458EC0u);  // 00486C37 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00486C3D ret
loc_00486C3E:
    if (c.eax == 0x4B1FAFE5u) goto loc_0048634E;  // 00486C43 jz 0x0048634E
    ua = c.eax; ub = 0x4C5A47B9u;  // 00486C49 cmp eax, 0x4C5A47B9
    goto loc_0048634C;  // 00486C4E jmp 0x0048634C
loc_00486C53:
    if (c.eax > 0x56AED3DAu) goto loc_00486D76;  // 00486C58 jnbe 0x00486D76
    if (c.eax == 0x56AED3DAu) goto loc_0048634E;  // 00486C5E jz 0x0048634E
    if (c.eax > 0x521B4BF0u) goto loc_00486D34;  // 00486C69 jnbe 0x00486D34
    if (c.eax == 0x521B4BF0u) goto loc_0048634E;  // 00486C6F jz 0x0048634E
    if (c.eax <= 0x4DE32B74u) {  // 00486C7A jnbe 0x00486CA2
        if (c.eax == 0x4DE32B74u) goto loc_00486721;  // 00486C7C jz 0x00486721
        if (c.eax == 0x4C9E9556u) goto loc_00486600;  // 00486C87 jz 0x00486600
        if (c.eax == 0x4CED49F6u) goto loc_00486254;  // 00486C92 jz 0x00486254
    ua = c.eax; ub = 0x4D917BA7u;  // 00486C98 cmp eax, 0x4D917BA7
        goto loc_0048634C;  // 00486C9D jmp 0x0048634C
    }
    if (c.eax == 0x4F7C0A56u) goto loc_00486CF7;  // 00486CA7 jz 0x00486CF7
    if (c.eax == 0x512D9463u) goto loc_00486CBA;  // 00486CAE jz 0x00486CBA
    ua = c.eax; ub = 0x515816FAu;  // 00486CB0 cmp eax, 0x515816FA
    goto loc_00486493;  // 00486CB5 jmp 0x00486493
loc_00486CBA:
    c.eax = R32(c.esp + 0x8u);  // 00486CBA mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00486CC0 jz 0x00486CC8
        W32(c.eax, 0x0u);  // 00486CC2 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00486CC8 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00486CCE jz 0x00486CD6
        W32(c.eax, 0x45E1B0u);  // 00486CD0 mov dword ptr [eax], 0x45E1B0
    }
    c.eax = R32(c.esp + 0x10u);  // 00486CD6 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00486CDC jz 0x00486CE4
        W32(c.eax, 0x0u);  // 00486CDE mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00486CE4 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00486386;  // 00486CEA jz 0x00486386
    W32(c.eax, 0x45E330u);  // 00486CF0 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 00486CF6 ret
loc_00486CF7:
    c.eax = R32(c.esp + 0x8u);  // 00486CF7 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00486CFD jz 0x00486D05
        W32(c.eax, 0x0u);  // 00486CFF mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00486D05 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00486D0B jz 0x00486D13
        W32(c.eax, 0x45D030u);  // 00486D0D mov dword ptr [eax], 0x45D030
    }
    c.eax = R32(c.esp + 0x10u);  // 00486D13 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00486D19 jz 0x00486D21
        W32(c.eax, 0x0u);  // 00486D1B mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00486D21 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00486386;  // 00486D27 jz 0x00486386
    W32(c.eax, 0x45E330u);  // 00486D2D mov dword ptr [eax], 0x45E330
    return Ret(c);  // 00486D33 ret
loc_00486D34:
    if (c.eax <= 0x5553515Du) {  // 00486D39 jnbe 0x00486D61
        if (c.eax == 0x5553515Du) goto loc_00486600;  // 00486D3B jz 0x00486600
        if (c.eax == 0x54E90118u) goto loc_0048634E;  // 00486D46 jz 0x0048634E
        if (c.eax == 0x552CFCABu) goto loc_00486389;  // 00486D51 jz 0x00486389
    ua = c.eax; ub = 0x553B0140u;  // 00486D57 cmp eax, 0x553B0140
        goto loc_0048634C;  // 00486D5C jmp 0x0048634C
    }
    if (c.eax == 0x555635D6u) goto loc_00486537;  // 00486D66 jz 0x00486537
    ua = c.eax; ub = 0x55576ED6u;  // 00486D6C cmp eax, 0x55576ED6
    goto loc_00486531;  // 00486D71 jmp 0x00486531
loc_00486D76:
    if (c.eax <= 0x60046515u) {  // 00486D7B jnbe 0x00486DC5
        if (c.eax == 0x60046515u) goto loc_0048634E;  // 00486D7D jz 0x0048634E
        if (c.eax <= 0x5CD3D8B8u) {  // 00486D88 jnbe 0x00486DB0
            if (c.eax == 0x5CD3D8B8u) goto loc_0048634E;  // 00486D8A jz 0x0048634E
            if (c.eax == 0x58489939u) goto loc_00486537;  // 00486D95 jz 0x00486537
            if (c.eax == 0x599FDCF6u) goto loc_0048634E;  // 00486DA0 jz 0x0048634E
    ua = c.eax; ub = 0x59CB9DD1u;  // 00486DA6 cmp eax, 0x59CB9DD1
            goto loc_0048671B;  // 00486DAB jmp 0x0048671B
        }
        if (c.eax == 0x5E1A2A0Cu) goto loc_0048634E;  // 00486DB5 jz 0x0048634E
    ua = c.eax; ub = 0x5F01D656u;  // 00486DBB cmp eax, 0x5F01D656
        goto loc_0048634C;  // 00486DC0 jmp 0x0048634C
    }
    if (c.eax <= 0x60D7DF22u) {  // 00486DCA jnbe 0x00486DF2
        if (c.eax == 0x60D7DF22u) goto loc_0048634E;  // 00486DCC jz 0x0048634E
        if (c.eax == 0x602384D4u) goto loc_00486389;  // 00486DD7 jz 0x00486389
        if (c.eax == 0x6067ECE3u) goto loc_0048634E;  // 00486DE2 jz 0x0048634E
    ua = c.eax; ub = 0x60A41C54u;  // 00486DE8 cmp eax, 0x60A41C54
        goto loc_0048634C;  // 00486DED jmp 0x0048634C
    }
    if (c.eax == 0x62271501u) goto loc_0048634E;  // 00486DF7 jz 0x0048634E
    ua = c.eax; ub = 0x629AFC27u;  // 00486DFD cmp eax, 0x629AFC27
    goto loc_0048634C;  // 00486E02 jmp 0x0048634C
loc_00486E07:
    if (c.eax > 0x7599373Du) goto loc_00486FDC;  // 00486E0C jnbe 0x00486FDC
    if (c.eax == 0x7599373Du) goto loc_0048634E;  // 00486E12 jz 0x0048634E
    if (c.eax <= 0x6D482943u) {  // 00486E1D jnbe 0x00486F09
        if (c.eax == 0x6D482943u) goto loc_00486537;  // 00486E23 jz 0x00486537
        if (c.eax <= 0x682EA6E9u) {  // 00486E2E jnbe 0x00486E89
            if (c.eax == 0x682EA6E9u) goto loc_004862B2;  // 00486E30 jz 0x004862B2
            if (c.eax <= 0x66973BEEu) {  // 00486E3B jnbe 0x00486E63
                if (c.eax == 0x66973BEEu) goto loc_004862B2;  // 00486E3D jz 0x004862B2
                if (c.eax == 0x64D387A6u) goto loc_00486537;  // 00486E48 jz 0x00486537
                if (c.eax == 0x65637EE2u) goto loc_00487509;  // 00486E53 jz 0x00487509
    ua = c.eax; ub = 0x6671D055u;  // 00486E59 cmp eax, 0x6671D055
                goto loc_004865FA;  // 00486E5E jmp 0x004865FA
            }
            if (c.eax == 0x66A44409u) goto loc_004862B2;  // 00486E68 jz 0x004862B2
            if (c.eax == 0x66DB43F0u) goto loc_00486499;  // 00486E73 jz 0x00486499
            if (c.eax != 0x677E856Bu) goto loc_00486386;  // 00486E7E jnz 0x00486386
            goto loc_00486CBA;  // 00486E84 jmp 0x00486CBA
        }
        if (c.eax <= 0x6C663E5Fu) {  // 00486E8E jnbe 0x00486EF4
            if (c.eax == 0x6C663E5Fu) goto loc_00486499;  // 00486E90 jz 0x00486499
            if (c.eax == 0x6937C3B9u) goto loc_00486499;  // 00486E9B jz 0x00486499
            if (c.eax == 0x6A80EC39u) goto loc_00486499;  // 00486EA6 jz 0x00486499
            if (c.eax != 0x6BD99ABBu) goto loc_00486386;  // 00486EB1 jnz 0x00486386
            c.eax = R32(c.esp + 0x8u);  // 00486EB7 mov eax, [esp+0x08]
            if (c.eax != 0) {  // 00486EBD jz 0x00486EC5
                W32(c.eax, 0x0u);  // 00486EBF mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 00486EC5 mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 00486ECB jz 0x00486ED3
                W32(c.eax, 0x458F30u);  // 00486ECD mov dword ptr [eax], 0x458F30
            }
            c.eax = R32(c.esp + 0x10u);  // 00486ED3 mov eax, [esp+0x10]
            if (c.eax != 0) {  // 00486ED9 jz 0x00486EE1
                W32(c.eax, 0x0u);  // 00486EDB mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 00486EE1 mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_00486386;  // 00486EE7 jz 0x00486386
            W32(c.eax, 0x458EC0u);  // 00486EED mov dword ptr [eax], 0x458EC0
            return Ret(c);  // 00486EF3 ret
        }
        if (c.eax == 0x6C663F49u) goto loc_00486499;  // 00486EF9 jz 0x00486499
    ua = c.eax; ub = 0x6CFAD87Au;  // 00486EFF cmp eax, 0x6CFAD87A
        goto loc_00486531;  // 00486F04 jmp 0x00486531
    }
    if (c.eax > 0x70C2E5BBu) goto loc_00486F9A;  // 00486F0E jnbe 0x00486F9A
    if (c.eax == 0x70C2E5BBu) goto loc_0048634E;  // 00486F14 jz 0x0048634E
    if (c.eax <= 0x6E688ECDu) {  // 00486F1F jnbe 0x00486F47
        if (c.eax == 0x6E688ECDu) goto loc_00486600;  // 00486F21 jz 0x00486600
        if (c.eax == 0x6DCB7C56u) goto loc_00486C01;  // 00486F2C jz 0x00486C01
        if (c.eax == 0x6E4EE086u) goto loc_00486389;  // 00486F37 jz 0x00486389
    ua = c.eax; ub = 0x6E62EEDDu;  // 00486F3D cmp eax, 0x6E62EEDD
        goto loc_00486493;  // 00486F42 jmp 0x00486493
    }
    if (c.eax == 0x6F631B0Eu) goto loc_00486721;  // 00486F4C jz 0x00486721
    ua = c.eax; ub = 0x6FF72745u;  // 00486F52 cmp eax, 0x6FF72745
loc_00486F57:
    if (ua != ub) goto loc_00486386;  // 00486F57 jnz 0x00486386 (the zero flag of the cmp or test before each way in)
loc_00486F5D:
    c.eax = R32(c.esp + 0x8u);  // 00486F5D mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00486F63 jz 0x00486F6B
        W32(c.eax, 0x0u);  // 00486F65 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00486F6B mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00486F71 jz 0x00486F79
        W32(c.eax, 0x458E40u);  // 00486F73 mov dword ptr [eax], 0x458E40
    }
    c.eax = R32(c.esp + 0x10u);  // 00486F79 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00486F7F jz 0x00486F87
        W32(c.eax, 0x0u);  // 00486F81 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00486F87 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00486386;  // 00486F8D jz 0x00486386
    W32(c.eax, 0x458F20u);  // 00486F93 mov dword ptr [eax], 0x458F20
    return Ret(c);  // 00486F99 ret
loc_00486F9A:
    if (c.eax <= 0x73623F0Du) {  // 00486F9F jnbe 0x00486FC7
        if (c.eax == 0x73623F0Du) goto loc_0048634E;  // 00486FA1 jz 0x0048634E
        if (c.eax == 0x7212D405u) goto loc_0048634E;  // 00486FAC jz 0x0048634E
        if (c.eax == 0x7212D513u) goto loc_0048634E;  // 00486FB7 jz 0x0048634E
    ua = c.eax; ub = 0x72E59FFDu;  // 00486FBD cmp eax, 0x72E59FFD
        goto loc_0048671B;  // 00486FC2 jmp 0x0048671B
    }
    if (c.eax == 0x747CDE6Cu) goto loc_0048634E;  // 00486FCC jz 0x0048634E
    ua = c.eax; ub = 0x75545F54u;  // 00486FD2 cmp eax, 0x75545F54
    goto loc_00486531;  // 00486FD7 jmp 0x00486531
loc_00486FDC:
    if (c.eax <= 0x7AEB941Au) {  // 00486FE1 jnbe 0x00487089
        if (c.eax == 0x7AEB941Au) goto loc_00486F5D;  // 00486FE7 jz 0x00486F5D
        if (c.eax <= 0x7790B9A1u) {  // 00486FF2 jnbe 0x00487047
            if (c.eax == 0x7790B9A1u) goto loc_0048634E;  // 00486FF4 jz 0x0048634E
            if (c.eax <= 0x766FE577u) {  // 00486FFF jnbe 0x00487027
                if (c.eax == 0x766FE577u) goto loc_00486499;  // 00487001 jz 0x00486499
                if (c.eax == 0x75C85F71u) goto loc_00486389;  // 0048700C jz 0x00486389
                if (c.eax == 0x75F8CAEAu) goto loc_00486537;  // 00487017 jz 0x00486537
    ua = c.eax; ub = 0x764918AEu;  // 0048701D cmp eax, 0x764918AE
                goto loc_0048671B;  // 00487022 jmp 0x0048671B
            }
            if (c.eax == 0x77123C0Fu) goto loc_0048634E;  // 0048702C jz 0x0048634E
            if (c.eax == 0x77123D19u) goto loc_0048634E;  // 00487037 jz 0x0048634E
    ua = c.eax; ub = 0x77749BE9u;  // 0048703D cmp eax, 0x77749BE9
            goto loc_0048634C;  // 00487042 jmp 0x0048634C
        }
        if (c.eax <= 0x7954A99Eu) {  // 0048704C jnbe 0x00487074
            if (c.eax == 0x7954A99Eu) goto loc_0048634E;  // 0048704E jz 0x0048634E
            if (c.eax == 0x77F1E6FAu) goto loc_0048634E;  // 00487059 jz 0x0048634E
            if (c.eax == 0x78063481u) goto loc_0048634E;  // 00487064 jz 0x0048634E
    ua = c.eax; ub = 0x788065EBu;  // 0048706A cmp eax, 0x788065EB
            goto loc_00486387;  // 0048706F jmp 0x00486387
        }
        if (c.eax == 0x7A6BF1DDu) goto loc_00486537;  // 00487079 jz 0x00486537
    ua = c.eax; ub = 0x7AB1FDF4u;  // 0048707F cmp eax, 0x7AB1FDF4
        goto loc_0048634C;  // 00487084 jmp 0x0048634C
    }
    if (c.eax <= 0x7FA1FC35u) {  // 0048708E jnbe 0x004870D8
        if (c.eax == 0x7FA1FC35u) goto loc_0048634E;  // 00487090 jz 0x0048634E
        if (c.eax <= 0x7C52AC8Eu) {  // 0048709B jnbe 0x004870C3
            if (c.eax == 0x7C52AC8Eu) goto loc_00486537;  // 0048709D jz 0x00486537
            if (c.eax == 0x7B1E85BAu) goto loc_0048634E;  // 004870A8 jz 0x0048634E
            if (c.eax == 0x7B74EA2Fu) goto loc_0048634E;  // 004870B3 jz 0x0048634E
    ua = c.eax; ub = 0x7BC62F6Eu;  // 004870B9 cmp eax, 0x7BC62F6E
            goto loc_0048671B;  // 004870BE jmp 0x0048671B
        }
        if (c.eax == 0x7D9F2C49u) goto loc_00486600;  // 004870C8 jz 0x00486600
    ua = c.eax; ub = 0x7F3C9F90u;  // 004870CE cmp eax, 0x7F3C9F90
        goto loc_0048634C;  // 004870D3 jmp 0x0048634C
    }
    if (c.eax <= 0x80658B23u) {  // 004870DD jnbe 0x00487105
        if (c.eax == 0x80658B23u) goto loc_0048634E;  // 004870DF jz 0x0048634E
        if (c.eax == 0x8007A3D3u) goto loc_00486537;  // 004870EA jz 0x00486537
        if (c.eax == 0x8035694Du) goto loc_00486537;  // 004870F5 jz 0x00486537
    ua = c.eax; ub = 0x8064B64Fu;  // 004870FB cmp eax, 0x8064B64F
        goto loc_00486531;  // 00487100 jmp 0x00486531
    }
    if (c.eax == 0x807116C4u) goto loc_00486499;  // 0048710A jz 0x00486499
    ua = c.eax; ub = 0x80BDB846u;  // 00487110 cmp eax, 0x80BDB846
    goto loc_00486387;  // 00487115 jmp 0x00486387
loc_0048711A:
    if (c.eax > 0xB9F3D493u) goto loc_00487719;  // 0048711F jnbe 0x00487719
    if (c.eax == 0xB9F3D493u) goto loc_00486389;  // 00487125 jz 0x00486389
    if (c.eax <= 0x9EF08B23u) {  // 00487130 jnbe 0x00487411
        if (c.eax != 0x9EF08B23u) {  // 00487136 jz 0x004873D4
            if (c.eax <= 0x916AA46Cu) {  // 00487141 jnbe 0x00487296
                if (c.eax == 0x916AA46Cu) goto loc_0048634E;  // 00487147 jz 0x0048634E
                if (c.eax <= 0x85644AAAu) {  // 00487152 jnbe 0x004871FA
                    if (c.eax == 0x85644AAAu) goto loc_00486CF7;  // 00487158 jz 0x00486CF7
                    if (c.eax <= 0x81F1FDCBu) {  // 00487163 jnbe 0x004871B8
                        if (c.eax == 0x81F1FDCBu) goto loc_00486721;  // 00487165 jz 0x00486721
                        if (c.eax <= 0x8135A338u) {  // 00487170 jnbe 0x00487198
                            if (c.eax == 0x8135A338u) goto loc_0048634E;  // 00487172 jz 0x0048634E
                            if (c.eax == 0x81047339u) goto loc_00486537;  // 0048717D jz 0x00486537
                            if (c.eax == 0x8109A0A9u) goto loc_0048634E;  // 00487188 jz 0x0048634E
    ua = c.eax; ub = 0x810BB259u;  // 0048718E cmp eax, 0x810BB259
                            goto loc_0048634C;  // 00487193 jmp 0x0048634C
                        }
                        if (c.eax == 0x8166D37Cu) goto loc_00486499;  // 0048719D jz 0x00486499
                        if (c.eax == 0x8177124Fu) goto loc_0048634E;  // 004871A8 jz 0x0048634E
    ua = c.eax; ub = 0x81EA0DD3u;  // 004871AE cmp eax, 0x81EA0DD3
                        goto loc_00486531;  // 004871B3 jmp 0x00486531
                    }
                    if (c.eax <= 0x846E35F4u) {  // 004871BD jnbe 0x004871E5
                        if (c.eax == 0x846E35F4u) goto loc_0048634E;  // 004871BF jz 0x0048634E
                        if (c.eax == 0x83048760u) goto loc_00486537;  // 004871CA jz 0x00486537
                        if (c.eax == 0x838D6A89u) goto loc_00486499;  // 004871D5 jz 0x00486499
    ua = c.eax; ub = 0x83CCAF2Au;  // 004871DB cmp eax, 0x83CCAF2A
                        goto loc_00486387;  // 004871E0 jmp 0x00486387
                    }
                    if (c.eax == 0x846E4EEAu) goto loc_00486F5D;  // 004871EA jz 0x00486F5D
    ua = c.eax; ub = 0x8473DD9Du;  // 004871F0 cmp eax, 0x8473DD9D
                    goto loc_0048634C;  // 004871F5 jmp 0x0048634C
                }
                if (c.eax <= 0x8BBE4822u) {  // 004871FF jnbe 0x00487254
                    if (c.eax == 0x8BBE4822u) goto loc_0048634E;  // 00487201 jz 0x0048634E
                    if (c.eax <= 0x88C31FB5u) {  // 0048720C jnbe 0x00487234
                        if (c.eax == 0x88C31FB5u) goto loc_0048634E;  // 0048720E jz 0x0048634E
                        if (c.eax == 0x85AE1DDCu) goto loc_0048634E;  // 00487219 jz 0x0048634E
                        if (c.eax == 0x872C50BFu) goto loc_0048634E;  // 00487224 jz 0x0048634E
    ua = c.eax; ub = 0x88260B0Du;  // 0048722A cmp eax, 0x88260B0D
                        goto loc_00486387;  // 0048722F jmp 0x00486387
                    }
                    if (c.eax == 0x8903EF3Cu) goto loc_00486389;  // 00487239 jz 0x00486389
                    if (c.eax == 0x8969D6D6u) goto loc_00486254;  // 00487244 jz 0x00486254
    ua = c.eax; ub = 0x8B05303Fu;  // 0048724A cmp eax, 0x8B05303F
                    goto loc_00486F57;  // 0048724F jmp 0x00486F57
                }
                if (c.eax <= 0x8EF2AD7Cu) {  // 00487259 jnbe 0x00487281
                    if (c.eax == 0x8EF2AD7Cu) goto loc_0048634E;  // 0048725B jz 0x0048634E
                    if (c.eax == 0x8BBF13FEu) goto loc_0048634E;  // 00487266 jz 0x0048634E
                    if (c.eax == 0x8C05EF86u) goto loc_0048634E;  // 00487271 jz 0x0048634E
    ua = c.eax; ub = 0x8CB5047Au;  // 00487277 cmp eax, 0x8CB5047A
                    goto loc_0048671B;  // 0048727C jmp 0x0048671B
                }
                if (c.eax == 0x900ED884u) goto loc_0048634E;  // 00487286 jz 0x0048634E
    ua = c.eax; ub = 0x90E6CDC7u;  // 0048728C cmp eax, 0x90E6CDC7
                goto loc_004865FA;  // 00487291 jmp 0x004865FA
            }
            if (c.eax <= 0x99CA82D7u) {  // 0048729B jnbe 0x00487343
                if (c.eax == 0x99CA82D7u) goto loc_00486537;  // 004872A1 jz 0x00486537
                if (c.eax <= 0x95EC6A8Du) {  // 004872AC jnbe 0x00487301
                    if (c.eax == 0x95EC6A8Du) goto loc_0048634E;  // 004872AE jz 0x0048634E
                    if (c.eax <= 0x93C3CF6Cu) {  // 004872B9 jnbe 0x004872E1
                        if (c.eax == 0x93C3CF6Cu) goto loc_0048634E;  // 004872BB jz 0x0048634E
                        if (c.eax == 0x93348A05u) goto loc_004862B2;  // 004872C6 jz 0x004862B2
                        if (c.eax == 0x93572AC3u) goto loc_00486537;  // 004872D1 jz 0x00486537
    ua = c.eax; ub = 0x93655872u;  // 004872D7 cmp eax, 0x93655872
                        goto loc_00486493;  // 004872DC jmp 0x00486493
                    }
                    if (c.eax == 0x94CE1DDCu) goto loc_0048634E;  // 004872E6 jz 0x0048634E
                    if (c.eax == 0x94CE2DCBu) goto loc_0048634E;  // 004872F1 jz 0x0048634E
    ua = c.eax; ub = 0x95B9EDC3u;  // 004872F7 cmp eax, 0x95B9EDC3
                    goto loc_0048634C;  // 004872FC jmp 0x0048634C
                }
                if (c.eax <= 0x97C82B3Du) {  // 00487306 jnbe 0x0048732E
                    if (c.eax == 0x97C82B3Du) goto loc_0048634E;  // 00487308 jz 0x0048634E
                    if (c.eax == 0x96F9883Fu) goto loc_0048634E;  // 00487313 jz 0x0048634E
                    if (c.eax == 0x976440C4u) goto loc_00486537;  // 0048731E jz 0x00486537
    ua = c.eax; ub = 0x97C730FDu;  // 00487324 cmp eax, 0x97C730FD
                    goto loc_0048671B;  // 00487329 jmp 0x0048671B
                }
                if (c.eax == 0x98B54D9Fu) goto loc_00486499;  // 00487333 jz 0x00486499
    ua = c.eax; ub = 0x98D8D171u;  // 00487339 cmp eax, 0x98D8D171
                goto loc_00486387;  // 0048733E jmp 0x00486387
            }
            if (c.eax <= 0x9AF3E4C4u) {  // 00487348 jnbe 0x00487392
                if (c.eax == 0x9AF3E4C4u) goto loc_004862B2;  // 0048734A jz 0x004862B2
                if (c.eax <= 0x9A652FCDu) {  // 00487355 jnbe 0x0048737D
                    if (c.eax == 0x9A652FCDu) goto loc_0048634E;  // 00487357 jz 0x0048634E
                    if (c.eax == 0x99CB8902u) goto loc_0048634E;  // 00487362 jz 0x0048634E
                    if (c.eax == 0x99CCF0CCu) goto loc_0048634E;  // 0048736D jz 0x0048634E
    ua = c.eax; ub = 0x9A44DF1Eu;  // 00487373 cmp eax, 0x9A44DF1E
                    goto loc_00486493;  // 00487378 jmp 0x00486493
                }
                if (c.eax == 0x9A7145F5u) goto loc_004862B2;  // 00487382 jz 0x004862B2
    ua = c.eax; ub = 0x9AEC9C1Au;  // 00487388 cmp eax, 0x9AEC9C1A
                goto loc_0048634C;  // 0048738D jmp 0x0048634C
            }
            if (c.eax <= 0x9DC74345u) {  // 00487397 jnbe 0x004873BF
                if (c.eax == 0x9DC74345u) goto loc_004862B2;  // 00487399 jz 0x004862B2
                if (c.eax == 0x9C0E3C3Du) goto loc_0048634E;  // 004873A4 jz 0x0048634E
                if (c.eax == 0x9C1519ACu) goto loc_00486537;  // 004873AF jz 0x00486537
    ua = c.eax; ub = 0x9CAD0B77u;  // 004873B5 cmp eax, 0x9CAD0B77
                goto loc_0048634C;  // 004873BA jmp 0x0048634C
            }
            if (c.eax == 0x9E8B61C4u) goto loc_00486537;  // 004873C4 jz 0x00486537
    ua = c.eax; ub = 0x9ECCE58Au;  // 004873CA cmp eax, 0x9ECCE58A
            goto loc_0048624E;  // 004873CF jmp 0x0048624E
        }
        c.eax = R32(c.esp + 0x8u);  // 004873D4 mov eax, [esp+0x08]
        if (c.eax != 0) {  // 004873DA jz 0x004873E2
            W32(c.eax, 0x0u);  // 004873DC mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 004873E2 mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 004873E8 jz 0x004873F0
            W32(c.eax, 0x45E1B0u);  // 004873EA mov dword ptr [eax], 0x45E1B0
        }
        c.eax = R32(c.esp + 0x10u);  // 004873F0 mov eax, [esp+0x10]
        if (c.eax != 0) {  // 004873F6 jz 0x004873FE
            W32(c.eax, 0x0u);  // 004873F8 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 004873FE mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_00486386;  // 00487404 jz 0x00486386
        W32(c.eax, 0x45E330u);  // 0048740A mov dword ptr [eax], 0x45E330
        return Ret(c);  // 00487410 ret
    }
    if (c.eax > 0xAEB1527Du) goto loc_004875DB;  // 00487416 jnbe 0x004875DB
    if (c.eax == 0xAEB1527Du) goto loc_004862B2;  // 0048741C jz 0x004862B2
    if (c.eax <= 0xA3E9607Cu) {  // 00487427 jnbe 0x004874CF
        if (c.eax == 0xA3E9607Cu) goto loc_00486389;  // 0048742D jz 0x00486389
        if (c.eax <= 0xA22FA6BAu) {  // 00487438 jnbe 0x0048748D
            if (c.eax == 0xA22FA6BAu) goto loc_00486499;  // 0048743A jz 0x00486499
            if (c.eax <= 0xA0A79061u) {  // 00487445 jnbe 0x0048746D
                if (c.eax == 0xA0A79061u) goto loc_0048634E;  // 00487447 jz 0x0048634E
                if (c.eax == 0x9F19950Cu) goto loc_00486537;  // 00487452 jz 0x00486537
                if (c.eax == 0xA027AABFu) goto loc_0048634E;  // 0048745D jz 0x0048634E
    ua = c.eax; ub = 0xA066A2F6u;  // 00487463 cmp eax, 0xA066A2F6
                goto loc_00486531;  // 00487468 jmp 0x00486531
            }
            if (c.eax == 0xA171373Fu) goto loc_00486499;  // 00487472 jz 0x00486499
            if (c.eax == 0xA1763CC1u) goto loc_00486537;  // 0048747D jz 0x00486537
    ua = c.eax; ub = 0xA1930943u;  // 00487483 cmp eax, 0xA1930943
            goto loc_0048634C;  // 00487488 jmp 0x0048634C
        }
        if (c.eax <= 0xA33A251Du) {  // 00487492 jnbe 0x004874BA
            if (c.eax == 0xA33A251Du) goto loc_00486C01;  // 00487494 jz 0x00486C01
            if (c.eax == 0xA264FBF5u) goto loc_00486537;  // 0048749F jz 0x00486537
            if (c.eax == 0xA287DC52u) goto loc_00486389;  // 004874AA jz 0x00486389
    ua = c.eax; ub = 0xA31C116Eu;  // 004874B0 cmp eax, 0xA31C116E
            goto loc_0048634C;  // 004874B5 jmp 0x0048634C
        }
        if (c.eax == 0xA3B8E90Eu) goto loc_00486499;  // 004874BF jz 0x00486499
    ua = c.eax; ub = 0xA3D681E3u;  // 004874C5 cmp eax, 0xA3D681E3
        goto loc_00486531;  // 004874CA jmp 0x00486531
    }
    if (c.eax > 0xAA7E54B7u) goto loc_0048755B;  // 004874D4 jnbe 0x0048755B
    if (c.eax == 0xAA7E54B7u) goto loc_0048634E;  // 004874DA jz 0x0048634E
    if (c.eax > 0xA8CE4655u) goto loc_00487546;  // 004874E5 jnbe 0x00487546
    if (c.eax == 0xA8CE4655u) goto loc_0048634E;  // 004874E7 jz 0x0048634E
    if (c.eax == 0xA78B2C24u) goto loc_00487509;  // 004874F2 jz 0x00487509
    if (c.eax == 0xA7AD4A18u) goto loc_0048634E;  // 004874F9 jz 0x0048634E
    ua = c.eax; ub = 0xA8CD6CB7u;  // 004874FF cmp eax, 0xA8CD6CB7
    goto loc_0048634C;  // 00487504 jmp 0x0048634C
loc_00487509:
    c.eax = R32(c.esp + 0x8u);  // 00487509 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0048750F jz 0x00487517
        W32(c.eax, 0x0u);  // 00487511 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00487517 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0048751D jz 0x00487525
        W32(c.eax, 0x458F30u);  // 0048751F mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00487525 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0048752B jz 0x00487533
        W32(c.eax, 0x0u);  // 0048752D mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00487533 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00486386;  // 00487539 jz 0x00486386
    W32(c.eax, 0x458EC0u);  // 0048753F mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00487545 ret
loc_00487546:
    if (c.eax == 0xAA35A0B5u) goto loc_0048634E;  // 0048754B jz 0x0048634E
    ua = c.eax; ub = 0xAA3CDDDEu;  // 00487551 cmp eax, 0xAA3CDDDE
    goto loc_00486387;  // 00487556 jmp 0x00486387
loc_0048755B:
    if (c.eax <= 0xAD6D6FD5u) {  // 00487560 jnbe 0x00487588
        if (c.eax == 0xAD6D6FD5u) goto loc_0048634E;  // 00487562 jz 0x0048634E
        if (c.eax == 0xABC1DF0Au) goto loc_0048634E;  // 0048756D jz 0x0048634E
        if (c.eax == 0xAC835695u) goto loc_00486389;  // 00487578 jz 0x00486389
    ua = c.eax; ub = 0xAC91E5FBu;  // 0048757E cmp eax, 0xAC91E5FB
        goto loc_0048634C;  // 00487583 jmp 0x0048634C
    }
    if (c.eax == 0xAD8F34A0u) goto loc_0048634E;  // 0048758D jz 0x0048634E
    if (c.eax != 0xAEAE4E0Bu) goto loc_00486386;  // 00487598 jnz 0x00486386
    c.eax = R32(c.esp + 0x8u);  // 0048759E mov eax, [esp+0x08]
    if (c.eax != 0) {  // 004875A4 jz 0x004875AC
        W32(c.eax, 0x0u);  // 004875A6 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 004875AC mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 004875B2 jz 0x004875BA
        W32(c.eax, 0x45E2D0u);  // 004875B4 mov dword ptr [eax], 0x45E2D0
    }
    c.eax = R32(c.esp + 0x10u);  // 004875BA mov eax, [esp+0x10]
    if (c.eax != 0) {  // 004875C0 jz 0x004875C8
        W32(c.eax, 0x0u);  // 004875C2 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 004875C8 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00486386;  // 004875CE jz 0x00486386
    W32(c.eax, 0x45E330u);  // 004875D4 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 004875DA ret
loc_004875DB:
    if (c.eax <= 0xB5B3A1F8u) {  // 004875E0 jnbe 0x00487688
        if (c.eax == 0xB5B3A1F8u) goto loc_0048634E;  // 004875E6 jz 0x0048634E
        if (c.eax <= 0xB1812439u) {  // 004875F1 jnbe 0x00487646
            if (c.eax == 0xB1812439u) goto loc_004862B2;  // 004875F3 jz 0x004862B2
            if (c.eax <= 0xAFF32D79u) {  // 004875FE jnbe 0x00487626
                if (c.eax == 0xAFF32D79u) goto loc_00486537;  // 00487600 jz 0x00486537
                if (c.eax == 0xAEE44119u) goto loc_00487509;  // 0048760B jz 0x00487509
                if (c.eax == 0xAEE61F94u) goto loc_00486537;  // 00487616 jz 0x00486537
    ua = c.eax; ub = 0xAF6FD78Fu;  // 0048761C cmp eax, 0xAF6FD78F
                goto loc_004865FA;  // 00487621 jmp 0x004865FA
            }
            if (c.eax == 0xAFF9C3B8u) goto loc_00486499;  // 0048762B jz 0x00486499
            if (c.eax == 0xB0996BDCu) goto loc_00486254;  // 00487636 jz 0x00486254
    ua = c.eax; ub = 0xB13F0C5Eu;  // 0048763C cmp eax, 0xB13F0C5E
            goto loc_00486531;  // 00487641 jmp 0x00486531
        }
        if (c.eax <= 0xB330B301u) {  // 0048764B jnbe 0x00487673
            if (c.eax == 0xB330B301u) goto loc_0048634E;  // 0048764D jz 0x0048634E
            if (c.eax == 0xB217897Fu) goto loc_00486F5D;  // 00487658 jz 0x00486F5D
            if (c.eax == 0xB2F8556Fu) goto loc_00486389;  // 00487663 jz 0x00486389
    ua = c.eax; ub = 0xB31E91B0u;  // 00487669 cmp eax, 0xB31E91B0
            goto loc_0048634C;  // 0048766E jmp 0x0048634C
        }
        if (c.eax == 0xB3845CC4u) goto loc_00486499;  // 00487678 jz 0x00486499
    ua = c.eax; ub = 0xB42C3B83u;  // 0048767E cmp eax, 0xB42C3B83
        goto loc_0048634C;  // 00487683 jmp 0x0048634C
    }
    if (c.eax <= 0xB873524Fu) {  // 0048768D jnbe 0x004876D7
        if (c.eax == 0xB873524Fu) goto loc_00486499;  // 0048768F jz 0x00486499
        if (c.eax <= 0xB66101F1u) {  // 0048769A jnbe 0x004876C2
            if (c.eax == 0xB66101F1u) goto loc_0048634E;  // 0048769C jz 0x0048634E
            if (c.eax == 0xB5EA7CDFu) goto loc_0048634E;  // 004876A7 jz 0x0048634E
            if (c.eax == 0xB5EF42C3u) goto loc_0048634E;  // 004876B2 jz 0x0048634E
    ua = c.eax; ub = 0xB61A7388u;  // 004876B8 cmp eax, 0xB61A7388
            goto loc_0048634C;  // 004876BD jmp 0x0048634C
        }
        if (c.eax == 0xB6ABDC5Eu) goto loc_00486537;  // 004876C7 jz 0x00486537
    ua = c.eax; ub = 0xB7F3F874u;  // 004876CD cmp eax, 0xB7F3F874
        goto loc_0048671B;  // 004876D2 jmp 0x0048671B
    }
    if (c.eax <= 0xB8EAFADDu) {  // 004876DC jnbe 0x00487704
        if (c.eax == 0xB8EAFADDu) goto loc_00486537;  // 004876DE jz 0x00486537
        if (c.eax == 0xB8826C68u) goto loc_0048634E;  // 004876E9 jz 0x0048634E
        if (c.eax == 0xB89AEC99u) goto loc_00486CF7;  // 004876F4 jz 0x00486CF7
    ua = c.eax; ub = 0xB8E86881u;  // 004876FA cmp eax, 0xB8E86881
        goto loc_004862AC;  // 004876FF jmp 0x004862AC
    }
    if (c.eax == 0xB904680Bu) goto loc_0048634E;  // 00487709 jz 0x0048634E
    ua = c.eax; ub = 0xB9766E80u;  // 0048770F cmp eax, 0xB9766E80
    goto loc_00486F57;  // 00487714 jmp 0x00486F57
loc_00487719:
    if (c.eax <= 0xDDFA2C42u) {  // 0048771E jnbe 0x00487A38
        if (c.eax == 0xDDFA2C42u) goto loc_00486389;  // 00487724 jz 0x00486389
        if (c.eax <= 0xCAEBA6A6u) {  // 0048772F jnbe 0x004878FA
            if (c.eax == 0xCAEBA6A6u) goto loc_00486721;  // 00487735 jz 0x00486721
            if (c.eax <= 0xC0F54BD4u) {  // 00487740 jnbe 0x004877E8
                if (c.eax == 0xC0F54BD4u) goto loc_00486389;  // 00487746 jz 0x00486389
                if (c.eax <= 0xBF9DC6E4u) {  // 00487751 jnbe 0x004877A6
                    if (c.eax == 0xBF9DC6E4u) goto loc_0048634E;  // 00487753 jz 0x0048634E
                    if (c.eax <= 0xBE149B8Cu) {  // 0048775E jnbe 0x00487786
                        if (c.eax == 0xBE149B8Cu) goto loc_00486499;  // 00487760 jz 0x00486499
                        if (c.eax == 0xBAD1EF6Du) goto loc_00486721;  // 0048776B jz 0x00486721
                        if (c.eax == 0xBB50E708u) goto loc_00486721;  // 00487776 jz 0x00486721
    ua = c.eax; ub = 0xBB86CAB1u;  // 0048777C cmp eax, 0xBB86CAB1
                        goto loc_0048634C;  // 00487781 jmp 0x0048634C
                    }
                    if (c.eax == 0xBE5F9A9Fu) goto loc_0048634E;  // 0048778B jz 0x0048634E
                    if (c.eax == 0xBE944753u) goto loc_00486389;  // 00487796 jz 0x00486389
    ua = c.eax; ub = 0xBF1ECAAAu;  // 0048779C cmp eax, 0xBF1ECAAA
                    goto loc_00486531;  // 004877A1 jmp 0x00486531
                }
                if (c.eax <= 0xC0F54BD1u) {  // 004877AB jnbe 0x004877D3
                    if (c.eax == 0xC0F54BD1u) goto loc_00486389;  // 004877AD jz 0x00486389
                    if (c.eax == 0xBFC60F36u) goto loc_00486721;  // 004877B8 jz 0x00486721
                    if (c.eax == 0xC07C63AAu) goto loc_0048634E;  // 004877C3 jz 0x0048634E
    ua = c.eax; ub = 0xC0BB2676u;  // 004877C9 cmp eax, 0xC0BB2676
                    goto loc_00486387;  // 004877CE jmp 0x00486387
                }
                if (c.eax == 0xC0F54BD2u) goto loc_00486389;  // 004877D8 jz 0x00486389
    ua = c.eax; ub = 0xC0F54BD3u;  // 004877DE cmp eax, 0xC0F54BD3
                goto loc_00486387;  // 004877E3 jmp 0x00486387
            }
            if (c.eax <= 0xC548BCB7u) {  // 004877ED jnbe 0x004878B8
                if (c.eax == 0xC548BCB7u) goto loc_00486254;  // 004877F3 jz 0x00486254
                if (c.eax <= 0xC4813666u) {  // 004877FE jnbe 0x0048785F
                    if (c.eax != 0xC4813666u) {  // 00487800 jz 0x00487822
                        if (c.eax == 0xC25F482Cu) goto loc_00486537;  // 00487807 jz 0x00486537
                        if (c.eax == 0xC271A9CFu) goto loc_00486537;  // 00487812 jz 0x00486537
    ua = c.eax; ub = 0xC3F4BDFCu;  // 00487818 cmp eax, 0xC3F4BDFC
                        goto loc_00487CF8;  // 0048781D jmp 0x00487CF8
                    }
                    c.eax = R32(c.esp + 0x8u);  // 00487822 mov eax, [esp+0x08]
                    if (c.eax != 0) {  // 00487828 jz 0x00487830
                        W32(c.eax, 0x0u);  // 0048782A mov dword ptr [eax], 0x00
                    }
                    c.eax = R32(c.esp + 0xCu);  // 00487830 mov eax, [esp+0x0C]
                    if (c.eax != 0) {  // 00487836 jz 0x0048783E
                        W32(c.eax, 0x458EF0u);  // 00487838 mov dword ptr [eax], 0x458EF0
                    }
                    c.eax = R32(c.esp + 0x10u);  // 0048783E mov eax, [esp+0x10]
                    if (c.eax != 0) {  // 00487844 jz 0x0048784C
                        W32(c.eax, 0x0u);  // 00487846 mov dword ptr [eax], 0x00
                    }
                    c.eax = R32(c.esp + 0x14u);  // 0048784C mov eax, [esp+0x14]
                    if (c.eax == 0) goto loc_00486386;  // 00487852 jz 0x00486386
                    W32(c.eax, 0x458F20u);  // 00487858 mov dword ptr [eax], 0x458F20
                    return Ret(c);  // 0048785E ret
                }
                if (c.eax == 0xC4DEF844u) goto loc_00486389;  // 00487864 jz 0x00486389
                if (c.eax != 0xC511E266u) {  // 0048786F jz 0x0048787B
    ua = c.eax; ub = 0xC51219A9u;  // 00487871 cmp eax, 0xC51219A9
                    goto loc_004865FA;  // 00487876 jmp 0x004865FA
                }
                c.eax = R32(c.esp + 0x8u);  // 0048787B mov eax, [esp+0x08]
                if (c.eax != 0) {  // 00487881 jz 0x00487889
                    W32(c.eax, 0x0u);  // 00487883 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 00487889 mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 0048788F jz 0x00487897
                    W32(c.eax, 0x458F30u);  // 00487891 mov dword ptr [eax], 0x458F30
                }
                c.eax = R32(c.esp + 0x10u);  // 00487897 mov eax, [esp+0x10]
                if (c.eax != 0) {  // 0048789D jz 0x004878A5
                    W32(c.eax, 0x0u);  // 0048789F mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 004878A5 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_00486386;  // 004878AB jz 0x00486386
                W32(c.eax, 0x458EC0u);  // 004878B1 mov dword ptr [eax], 0x458EC0
                return Ret(c);  // 004878B7 ret
            }
            if (c.eax <= 0xC8B638D8u) {  // 004878BD jnbe 0x004878E5
                if (c.eax == 0xC8B638D8u) goto loc_00486499;  // 004878BF jz 0x00486499
                if (c.eax == 0xC54B0523u) goto loc_00486389;  // 004878CA jz 0x00486389
                if (c.eax == 0xC6C08C3Fu) goto loc_0048634E;  // 004878D5 jz 0x0048634E
    ua = c.eax; ub = 0xC786FA48u;  // 004878DB cmp eax, 0xC786FA48
                goto loc_0048634C;  // 004878E0 jmp 0x0048634C
            }
            if (c.eax == 0xC8B639CEu) goto loc_00486499;  // 004878EA jz 0x00486499
    ua = c.eax; ub = 0xC904BB71u;  // 004878F0 cmp eax, 0xC904BB71
            goto loc_0048634C;  // 004878F5 jmp 0x0048634C
        }
        if (c.eax <= 0xD66DCF8Cu) {  // 004878FF jnbe 0x004879A7
            if (c.eax == 0xD66DCF8Cu) goto loc_0048634E;  // 00487905 jz 0x0048634E
            if (c.eax <= 0xCE8A66F4u) {  // 00487910 jnbe 0x00487965
                if (c.eax == 0xCE8A66F4u) goto loc_00486499;  // 00487912 jz 0x00486499
                if (c.eax <= 0xCC045C84u) {  // 0048791D jnbe 0x00487945
                    if (c.eax == 0xCC045C84u) goto loc_00486F5D;  // 0048791F jz 0x00486F5D
                    if (c.eax == 0xCBFBA6D8u) goto loc_0048634E;  // 0048792A jz 0x0048634E
                    if (c.eax == 0xCBFFAC0Du) goto loc_00486721;  // 00487935 jz 0x00486721
    ua = c.eax; ub = 0xCC043125u;  // 0048793B cmp eax, 0xCC043125
                    goto loc_004865FA;  // 00487940 jmp 0x004865FA
                }
                if (c.eax == 0xCC2BACA1u) goto loc_00486537;  // 0048794A jz 0x00486537
                if (c.eax == 0xCD84C908u) goto loc_0048634E;  // 00487955 jz 0x0048634E
    ua = c.eax; ub = 0xCE29C482u;  // 0048795B cmp eax, 0xCE29C482
                goto loc_0048634C;  // 00487960 jmp 0x0048634C
            }
            if (c.eax <= 0xD553F35Au) {  // 0048796A jnbe 0x00487992
                if (c.eax == 0xD553F35Au) goto loc_0048634E;  // 0048796C jz 0x0048634E
                if (c.eax == 0xCF1E52A5u) goto loc_00486600;  // 00487977 jz 0x00486600
                if (c.eax == 0xD1C52A4Fu) goto loc_00486537;  // 00487982 jz 0x00486537
    ua = c.eax; ub = 0xD4133AF2u;  // 00487988 cmp eax, 0xD4133AF2
                goto loc_0048634C;  // 0048798D jmp 0x0048634C
            }
            if (c.eax == 0xD57E151Du) goto loc_00486389;  // 00487997 jz 0x00486389
    ua = c.eax; ub = 0xD5C6FAD0u;  // 0048799D cmp eax, 0xD5C6FAD0
            goto loc_00486531;  // 004879A2 jmp 0x00486531
        }
        if (c.eax <= 0xD91B375Du) {  // 004879AC jnbe 0x004879F6
            if (c.eax == 0xD91B375Du) goto loc_00486F5D;  // 004879AE jz 0x00486F5D
            if (c.eax <= 0xD850F89Eu) {  // 004879B9 jnbe 0x004879E1
                if (c.eax == 0xD850F89Eu) goto loc_00487509;  // 004879BB jz 0x00487509
                if (c.eax == 0xD6EAFAD9u) goto loc_00486537;  // 004879C6 jz 0x00486537
                if (c.eax == 0xD70ABFB1u) goto loc_00486537;  // 004879D1 jz 0x00486537
    ua = c.eax; ub = 0xD82F7174u;  // 004879D7 cmp eax, 0xD82F7174
                goto loc_0048671B;  // 004879DC jmp 0x0048671B
            }
            if (c.eax == 0xD8DBB2BBu) goto loc_00486537;  // 004879E6 jz 0x00486537
    ua = c.eax; ub = 0xD8E13E71u;  // 004879EC cmp eax, 0xD8E13E71
            goto loc_00486387;  // 004879F1 jmp 0x00486387
        }
        if (c.eax <= 0xDBCF23C0u) {  // 004879FB jnbe 0x00487A23
            if (c.eax == 0xDBCF23C0u) goto loc_00486389;  // 004879FD jz 0x00486389
            if (c.eax == 0xD91E5C5Bu) goto loc_00486537;  // 00487A08 jz 0x00486537
            if (c.eax == 0xD952B5CFu) goto loc_00486600;  // 00487A13 jz 0x00486600
    ua = c.eax; ub = 0xDA24DBE7u;  // 00487A19 cmp eax, 0xDA24DBE7
            goto loc_004865FA;  // 00487A1E jmp 0x004865FA
        }
        if (c.eax == 0xDCE273FBu) goto loc_00486721;  // 00487A28 jz 0x00486721
    ua = c.eax; ub = 0xDD7E1820u;  // 00487A2E cmp eax, 0xDD7E1820
        goto loc_0048634C;  // 00487A33 jmp 0x0048634C
    }
    if (c.eax <= 0xEC05B8E0u) {  // 00487A3D jnbe 0x00487C01
        if (c.eax == 0xEC05B8E0u) goto loc_00486537;  // 00487A43 jz 0x00486537
        if (c.eax <= 0xE2C9CCDDu) {  // 00487A4E jnbe 0x00487B33
            if (c.eax == 0xE2C9CCDDu) goto loc_0048634E;  // 00487A54 jz 0x0048634E
            if (c.eax <= 0xE0B632E2u) {  // 00487A5F jnbe 0x00487AF1
                if (c.eax == 0xE0B632E2u) goto loc_004862B2;  // 00487A65 jz 0x004862B2
                if (c.eax <= 0xDF09FD77u) {  // 00487A70 jnbe 0x00487A98
                    if (c.eax == 0xDF09FD77u) goto loc_00486499;  // 00487A72 jz 0x00486499
                    if (c.eax == 0xDE065107u) goto loc_0048634E;  // 00487A7D jz 0x0048634E
                    if (c.eax == 0xDECA7F50u) goto loc_00486254;  // 00487A88 jz 0x00486254
    ua = c.eax; ub = 0xDEDBF624u;  // 00487A8E cmp eax, 0xDEDBF624
                    goto loc_00486387;  // 00487A93 jmp 0x00486387
                }
                if (c.eax == 0xDFE2186Cu) goto loc_00486537;  // 00487A9D jz 0x00486537
                if (c.eax != 0xE057503Bu) {  // 00487AA8 jz 0x00487AB4
    ua = c.eax; ub = 0xE0B632E1u;  // 00487AAA cmp eax, 0xE0B632E1
                    goto loc_004862AC;  // 00487AAF jmp 0x004862AC
                }
                c.eax = R32(c.esp + 0x8u);  // 00487AB4 mov eax, [esp+0x08]
                if (c.eax != 0) {  // 00487ABA jz 0x00487AC2
                    W32(c.eax, 0x0u);  // 00487ABC mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 00487AC2 mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 00487AC8 jz 0x00487AD0
                    W32(c.eax, 0x458F30u);  // 00487ACA mov dword ptr [eax], 0x458F30
                }
                c.eax = R32(c.esp + 0x10u);  // 00487AD0 mov eax, [esp+0x10]
                if (c.eax != 0) {  // 00487AD6 jz 0x00487ADE
                    W32(c.eax, 0x0u);  // 00487AD8 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 00487ADE mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_00486386;  // 00487AE4 jz 0x00486386
                W32(c.eax, 0x458EC0u);  // 00487AEA mov dword ptr [eax], 0x458EC0
                return Ret(c);  // 00487AF0 ret
            }
            if (c.eax <= 0xE223C6AAu) {  // 00487AF6 jnbe 0x00487B1E
                if (c.eax == 0xE223C6AAu) goto loc_00486499;  // 00487AF8 jz 0x00486499
                if (c.eax == 0xE0E46B1Du) goto loc_00486537;  // 00487B03 jz 0x00486537
                if (c.eax == 0xE104FD5Cu) goto loc_00486254;  // 00487B0E jz 0x00486254
    ua = c.eax; ub = 0xE223AAD3u;  // 00487B14 cmp eax, 0xE223AAD3
                goto loc_0048634C;  // 00487B19 jmp 0x0048634C
            }
            if (c.eax == 0xE29137E5u) goto loc_00486389;  // 00487B23 jz 0x00486389
    ua = c.eax; ub = 0xE2A39A33u;  // 00487B29 cmp eax, 0xE2A39A33
            goto loc_0048624E;  // 00487B2E jmp 0x0048624E
        }
        if (c.eax <= 0xE5F891D2u) {  // 00487B38 jnbe 0x00487BBF
            if (c.eax == 0xE5F891D2u) goto loc_0048634E;  // 00487B3E jz 0x0048634E
            if (c.eax <= 0xE3889522u) {  // 00487B49 jnbe 0x00487BAA
                if (c.eax == 0xE3889522u) goto loc_00486389;  // 00487B4B jz 0x00486389
                if (c.eax == 0xE2E8D8A5u) goto loc_00486F5D;  // 00487B56 jz 0x00486F5D
                if (c.eax != 0xE337F297u) {  // 00487B61 jz 0x00487B6D
    ua = c.eax; ub = 0xE33CB884u;  // 00487B63 cmp eax, 0xE33CB884
                    goto loc_00486531;  // 00487B68 jmp 0x00486531
                }
                c.eax = R32(c.esp + 0x8u);  // 00487B6D mov eax, [esp+0x08]
                if (c.eax != 0) {  // 00487B73 jz 0x00487B7B
                    W32(c.eax, 0x0u);  // 00487B75 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 00487B7B mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 00487B81 jz 0x00487B89
                    W32(c.eax, 0x45E210u);  // 00487B83 mov dword ptr [eax], 0x45E210
                }
                c.eax = R32(c.esp + 0x10u);  // 00487B89 mov eax, [esp+0x10]
                if (c.eax != 0) {  // 00487B8F jz 0x00487B97
                    W32(c.eax, 0x0u);  // 00487B91 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 00487B97 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_00486386;  // 00487B9D jz 0x00486386
                W32(c.eax, 0x45E330u);  // 00487BA3 mov dword ptr [eax], 0x45E330
                return Ret(c);  // 00487BA9 ret
            }
            if (c.eax == 0xE5D3774Fu) goto loc_00486537;  // 00487BAF jz 0x00486537
    ua = c.eax; ub = 0xE5D3A68Du;  // 00487BB5 cmp eax, 0xE5D3A68D
            goto loc_00486531;  // 00487BBA jmp 0x00486531
        }
        if (c.eax <= 0xE86F599Au) {  // 00487BC4 jnbe 0x00487BEC
            if (c.eax == 0xE86F599Au) goto loc_00486537;  // 00487BC6 jz 0x00486537
            if (c.eax == 0xE6F61FA4u) goto loc_00486537;  // 00487BD1 jz 0x00486537
            if (c.eax == 0xE6F61FA7u) goto loc_00486537;  // 00487BDC jz 0x00486537
    ua = c.eax; ub = 0xE78A2512u;  // 00487BE2 cmp eax, 0xE78A2512
            goto loc_00486387;  // 00487BE7 jmp 0x00486387
        }
        if (c.eax == 0xEA4A313Au) goto loc_0048634E;  // 00487BF1 jz 0x0048634E
    ua = c.eax; ub = 0xEC02FC10u;  // 00487BF7 cmp eax, 0xEC02FC10
        goto loc_00486531;  // 00487BFC jmp 0x00486531
    }
    if (c.eax <= 0xEF260D98u) {  // 00487C06 jnbe 0x00487CAE
        if (c.eax == 0xEF260D98u) goto loc_00486254;  // 00487C0C jz 0x00486254
        if (c.eax <= 0xEC5D0F65u) {  // 00487C17 jnbe 0x00487C6C
            if (c.eax == 0xEC5D0F65u) goto loc_0048634E;  // 00487C19 jz 0x0048634E
            if (c.eax <= 0xEC0B8919u) {  // 00487C24 jnbe 0x00487C4C
                if (c.eax == 0xEC0B8919u) goto loc_00486537;  // 00487C26 jz 0x00486537
                if (c.eax == 0xEC070BE6u) goto loc_0048634E;  // 00487C31 jz 0x0048634E
                if (c.eax == 0xEC099BBCu) goto loc_00486537;  // 00487C3C jz 0x00486537
    ua = c.eax; ub = 0xEC0A1800u;  // 00487C42 cmp eax, 0xEC0A1800
                goto loc_00486493;  // 00487C47 jmp 0x00486493
            }
            if (c.eax == 0xEC0BD591u) goto loc_00486537;  // 00487C51 jz 0x00486537
            if (c.eax == 0xEC299128u) goto loc_00486389;  // 00487C5C jz 0x00486389
    ua = c.eax; ub = 0xEC2BCFDDu;  // 00487C62 cmp eax, 0xEC2BCFDD
            goto loc_00486531;  // 00487C67 jmp 0x00486531
        }
        if (c.eax <= 0xEE885A52u) {  // 00487C71 jnbe 0x00487C99
            if (c.eax == 0xEE885A52u) goto loc_0048634E;  // 00487C73 jz 0x0048634E
            if (c.eax == 0xED6F4CCCu) goto loc_00486389;  // 00487C7E jz 0x00486389
            if (c.eax == 0xEDC6DDD3u) goto loc_004862EF;  // 00487C89 jz 0x004862EF
    ua = c.eax; ub = 0xEE367AFAu;  // 00487C8F cmp eax, 0xEE367AFA
            goto loc_0048634C;  // 00487C94 jmp 0x0048634C
        }
        if (c.eax == 0xEEAD8089u) goto loc_00486600;  // 00487C9E jz 0x00486600
    ua = c.eax; ub = 0xEEADF3F2u;  // 00487CA4 cmp eax, 0xEEADF3F2
        goto loc_004865FA;  // 00487CA9 jmp 0x004865FA
    }
    if (c.eax > 0xF8CB7452u) goto loc_00487D03;  // 00487CB3 jnbe 0x00487D03
    if (c.eax == 0xF8CB7452u) goto loc_00486537;  // 00487CB5 jz 0x00486537
    if (c.eax <= 0xF56955A1u) {  // 00487CC0 jnbe 0x00487CE8
        if (c.eax == 0xF56955A1u) goto loc_0048634E;  // 00487CC2 jz 0x0048634E
        if (c.eax == 0xEF6522F9u) goto loc_00486600;  // 00487CCD jz 0x00486600
        if (c.eax == 0xF203DF5Eu) goto loc_00486537;  // 00487CD8 jz 0x00486537
    ua = c.eax; ub = 0xF3B8DCE5u;  // 00487CDE cmp eax, 0xF3B8DCE5
        goto loc_0048634C;  // 00487CE3 jmp 0x0048634C
    }
    if (c.eax == 0xF827C716u) goto loc_0048634E;  // 00487CED jz 0x0048634E
    ua = c.eax; ub = 0xF8B8E073u;  // 00487CF3 cmp eax, 0xF8B8E073
loc_00487CF8:
    if (ua != ub) goto loc_00486386;  // 00487CF8 jnz 0x00486386 (the zero flag of the cmp or test before each way in)
    goto loc_00487509;  // 00487CFE jmp 0x00487509
loc_00487D03:
    if (c.eax <= 0xFD2768EAu) {  // 00487D08 jnbe 0x00487D30
        if (c.eax == 0xFD2768EAu) goto loc_004862EF;  // 00487D0A jz 0x004862EF
        if (c.eax == 0xFA79D674u) goto loc_00486721;  // 00487D15 jz 0x00486721
        if (c.eax == 0xFA9A8384u) goto loc_0048634E;  // 00487D20 jz 0x0048634E
    ua = c.eax; ub = 0xFBAC8485u;  // 00487D26 cmp eax, 0xFBAC8485
        goto loc_0048634C;  // 00487D2B jmp 0x0048634C
    }
    if (c.eax == 0xFD6181BDu) goto loc_0048634E;  // 00487D35 jz 0x0048634E
    ua = c.eax; ub = 0xFF7C2A57u;  // 00487D3B cmp eax, 0xFF7C2A57
    goto loc_00486531;  // 00487D40 jmp 0x00486531
}

// BroLvl_oran_Event7StrafePlanes (004885B0): the texts targetname, event7_strafe_planes_, no_crash_path, event7_strafe_crash_path, event7_planes_, event7_crash_path, event7_exit_planes_, event7_exit_crash_path; calls ScriptString_FromText, ScrString_AppendInt, ScrArray_AppendList, ScriptString_Release, DynArray_ReserveIntNeg1_PROLOGUE, BroLvl_oran_ReserveEntries24, ScrHandle_GetString2B10, ScriptString_Equals, BroLvl_oran_Call47C050_Str, ScriptString_Copy, BroLvl_oran_FollowCrashPath, DynArray_Resize, ScrField_Default_E29137E5, Scr_Free; the script interface's 0x92222C, 0x922928, 0x92216C, 0x922214, 0x922210; a loop; an SEH frame
void BroLvl_oran_Event7StrafePlanes(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004885B0 push 0xFFFFFFFF
    Push(c, 0x3412D2u);  // 004885B2 push 0x3412D2
    c.eax = R32(c.fs_base);  // 004885B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004885BD push eax
    W32(c.fs_base, c.esp);  // 004885BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 004885C5 sub esp, 0x34
    c.eax = R32(0x921D04u);  // 004885C8 mov eax, [0x00921D04]
    Push(c, c.ebx);  // 004885CD push ebx
    Push(c, c.ebp);  // 004885CE push ebp
    Push(c, c.esi);  // 004885CF push esi
    c.esi = 0u;  // 004885D0 xor esi, esi
    W32(c.eax + 0x8BCu, 0x7u);  // 004885D2 mov dword ptr [eax+0x8BC], 0x07
    Push(c, c.edi);  // 004885DC push edi
    W32(c.esp + 0x38u, c.esi);  // 004885DD mov [esp+0x38], esi
    W32(c.esp + 0x3Cu, c.esi);  // 004885E1 mov [esp+0x3C], esi
    W32(c.esp + 0x40u, c.esi);  // 004885E5 mov [esp+0x40], esi
    Push(c, 0x82DDA8u);  // 004885E9 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 004885EE lea ecx, [esp+0x20]
    W32(c.esp + 0x50u, c.esi);  // 004885F2 mov [esp+0x50], esi
    CallAt(c, 0x0011EB50, 0x004885FB);  // 004885F6 call 0x0011EB50
    Push(c, c.esi);  // 004885FB push esi
    c.ecx = c.esp + 0x28u;  // 004885FC lea ecx, [esp+0x28]
    Push(c, 0x7FABB8u);  // 00488600 push 0x7FABB8
    Push(c, c.ecx);  // 00488605 push ecx
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 00488606 mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011A7D0, 0x00488610);  // 0048860B call 0x0011A7D0
    c.edx = c.esp + 0x44u;  // 00488610 lea edx, [esp+0x44]
    Push(c, c.edx);  // 00488614 push edx
    c.ecx = c.esp + 0x2Cu;  // 00488615 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00488619 push ecx
    Push(c, c.eax);  // 0048861A push eax
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 0048861B mov byte ptr [esp+0x64], 0x02
    CallAt(c, 0x0011F320, 0x00488625);  // 00488620 call 0x0011F320
    c.esp = c.esp + 0x18u;  // 00488625 add esp, 0x18
    c.ecx = c.esp + 0x24u;  // 00488628 lea ecx, [esp+0x24]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 0048862C mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x00488636);  // 00488631 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00488636 lea ecx, [esp+0x1C]
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 0048863A mov byte ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011D640, 0x00488644);  // 0048863F call 0x0011D640
    c.eax = R32(c.esp + 0x40u);  // 00488644 mov eax, [esp+0x40]
    if (c.eax == c.esi) goto loc_004888B3;  // 0048864A jz 0x004888B3
loc_00488650:
    c.ecx = 0u;  // 00488650 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00488654 setnle cl
    if (c.ecx == 0) goto loc_004887DA;  // 00488659 jz 0x004887DA
    c.ecx = c.esi + c.esi * 2;  // 0048865F lea ecx, [esi+esi*2]
    c.ecx = c.ecx << 3u;  // 00488662 shl ecx, 0x03
    W32(c.esp + 0x20u, c.ecx);  // 00488665 mov [esp+0x20], ecx
    W32(c.esp + 0x18u, 0x0u);  // 00488669 mov dword ptr [esp+0x18], 0x00
    c.ebp = 0x1u;  // 00488671 mov ebp, 0x01
loc_00488676:
    c.ecx = c.ebp - 0x1u;  // 00488676 lea ecx, [ebp-0x01]
    if (c.ecx >= c.eax) {  // 0048867B jb 0x0048868B
        c.ecx = c.ebp + 0x3u;  // 0048867D lea ecx, [ebp+0x03]
        Push(c, c.ecx);  // 00488680 push ecx
        Push(c, c.ebp);  // 00488681 push ebp
        c.ecx = c.esp + 0x40u;  // 00488682 lea ecx, [esp+0x40]
        CallAt(c, 0x0045C4A0, 0x0048868B);  // 00488686 call 0x0045C4A0
    }
    c.ebx = R32(c.esp + 0x18u);  // 0048868B mov ebx, [esp+0x18]
    c.edx = R32(c.esp + 0x38u);  // 0048868F mov edx, [esp+0x38]
    c.edi = R32(0x921D04u);  // 00488693 mov edi, [0x00921D04]
    c.eax = c.ebx + c.edx * 1;  // 00488699 lea eax, [ebx+edx*1]
    c.edi = c.edi + 0x8E4u;  // 0048869C add edi, 0x8E4
    W32(c.esp + 0x28u, c.eax);  // 004886A2 mov [esp+0x28], eax
    if (c.esi >= R32(c.edi + 0x8u)) {  // 004886A9 jb 0x004886BA
        c.ecx = c.esi + 0x4u;  // 004886AB lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 004886AE push ecx
        c.edx = c.esi + 0x1u;  // 004886AF lea edx, [esi+0x01]
        Push(c, c.edx);  // 004886B2 push edx
        c.ecx = c.edi;  // 004886B3 mov ecx, edi
        CallAt(c, 0x004B1AD0, 0x004886BA);  // 004886B5 call 0x004B1AD0
    }
    c.eax = R32(c.esp + 0x20u);  // 004886BA mov eax, [esp+0x20]
    c.edi = R32(c.edi);  // 004886BE mov edi, [edi]
    c.ecx = R32(c.edi + c.eax * 1 + 0x8u);  // 004886C0 mov ecx, [edi+eax*1+0x08]
    c.edi = c.edi + c.eax;  // 004886C4 add edi, eax
    c.eax = c.ebp - 0x1u;  // 004886C6 lea eax, [ebp-0x01]
    if (c.eax >= c.ecx) {  // 004886CB jb 0x004886D9
        c.eax = c.ebp + 0x3u;  // 004886CD lea eax, [ebp+0x03]
        Push(c, c.eax);  // 004886D0 push eax
        Push(c, c.ebp);  // 004886D1 push ebp
        c.ecx = c.edi;  // 004886D2 mov ecx, edi
        CallAt(c, 0x0045C4A0, 0x004886D9);  // 004886D4 call 0x0045C4A0
    }
    c.edi = R32(c.edi);  // 004886D9 mov edi, [edi]
    c.ecx = R32(c.esp + 0x28u);  // 004886DB mov ecx, [esp+0x28]
    c.edx = R32(c.ecx);  // 004886DF mov edx, [ecx]
    c.edi = c.edi + c.ebx;  // 004886E1 add edi, ebx
    W32(c.edi, c.edx);  // 004886E3 mov [edi], edx
    c.ecx = R32(c.esp + 0x40u);  // 004886E5 mov ecx, [esp+0x40]
    c.eax = c.ebp - 0x1u;  // 004886E9 lea eax, [ebp-0x01]
    if (c.eax < c.ecx) {  // 004886EE jnb 0x004886F9
        c.eax = R32(c.esp + 0x38u);  // 004886F0 mov eax, [esp+0x38]
        c.ecx = c.ebx + c.eax * 1;  // 004886F4 lea ecx, [ebx+eax*1]
        goto loc_0048870E;  // 004886F7 jmp 0x0048870E
    }
    c.ecx = c.ebp + 0x3u;  // 004886F9 lea ecx, [ebp+0x03]
    Push(c, c.ecx);  // 004886FC push ecx
    Push(c, c.ebp);  // 004886FD push ebp
    c.ecx = c.esp + 0x40u;  // 004886FE lea ecx, [esp+0x40]
    CallAt(c, 0x0045C4A0, 0x00488707);  // 00488702 call 0x0045C4A0
    c.edx = R32(c.esp + 0x38u);  // 00488707 mov edx, [esp+0x38]
    c.ecx = c.ebx + c.edx * 1;  // 0048870B lea ecx, [ebx+edx*1]
loc_0048870E:
    c.eax = c.esp + 0x2Cu;  // 0048870E lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00488712 push eax
    CallAt(c, 0x00119C90, 0x00488718);  // 00488713 call 0x00119C90
    Push(c, 0x7FABA8u);  // 00488718 push 0x7FABA8
    Push(c, c.eax);  // 0048871D push eax
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 0048871E mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011D7C0, 0x00488728);  // 00488723 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00488728 add esp, 0x08
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0048872B mov bl, al
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 0048872D neg bl
    SetLow8(c.ebx, (c.ebx & 0xFF) != 0 ? 0xFFu : 0u);  // 0048872F sbb bl, bl (the carry of the neg: bl was not 0)
    c.ecx = c.esp + 0x2Cu;  // 00488731 lea ecx, [esp+0x2C]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 00488735 inc bl
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 00488737 mov byte ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011D640, 0x00488741);  // 0048873C call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00488743 jz 0x004887B8
        Push(c, c.ecx);  // 00488745 push ecx
        c.ecx = c.esp;  // 00488746 mov ecx, esp
        W32(c.esp + 0x38u, c.esp);  // 00488748 mov [esp+0x38], esp
        Push(c, 0x7FAB8Cu);  // 0048874C push 0x7FAB8C
        CallAt(c, 0x0011EB50, 0x00488756);  // 00488751 call 0x0011EB50
        c.edi = R32(0x921D04u);  // 00488756 mov edi, [0x00921D04]
        c.eax = R32(c.edi + 0x8ECu);  // 0048875C mov eax, [edi+0x8EC]
        c.edi = c.edi + 0x8E4u;  // 00488762 add edi, 0x8E4
        ua = c.esi; ub = c.eax;
        W8(c.esp + 0x50u, uint8_t(0x4u));  // 0048876A mov byte ptr [esp+0x50], 0x04
        if (ua >= ub) {  // 0048876F jb 0x00488780
            c.ecx = c.esi + 0x4u;  // 00488771 lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 00488774 push ecx
            c.edx = c.esi + 0x1u;  // 00488775 lea edx, [esi+0x01]
            Push(c, c.edx);  // 00488778 push edx
            c.ecx = c.edi;  // 00488779 mov ecx, edi
            CallAt(c, 0x004B1AD0, 0x00488780);  // 0048877B call 0x004B1AD0
        }
        c.eax = R32(c.esp + 0x24u);  // 00488780 mov eax, [esp+0x24]
        c.edi = R32(c.edi);  // 00488784 mov edi, [edi]
        c.ecx = R32(c.edi + c.eax * 1 + 0x8u);  // 00488786 mov ecx, [edi+eax*1+0x08]
        c.edi = c.edi + c.eax;  // 0048878A add edi, eax
        c.eax = c.ebp - 0x1u;  // 0048878C lea eax, [ebp-0x01]
        if (c.eax >= c.ecx) {  // 00488791 jb 0x0048879F
            c.eax = c.ebp + 0x3u;  // 00488793 lea eax, [ebp+0x03]
            Push(c, c.eax);  // 00488796 push eax
            Push(c, c.ebp);  // 00488797 push ebp
            c.ecx = c.edi;  // 00488798 mov ecx, edi
            CallAt(c, 0x0045C4A0, 0x0048879F);  // 0048879A call 0x0045C4A0
        }
        c.edi = R32(c.edi);  // 0048879F mov edi, [edi]
        c.eax = R32(c.esp + 0x1Cu);  // 004887A1 mov eax, [esp+0x1C]
        c.ecx = R32(c.edi + c.eax * 1);  // 004887A5 mov ecx, [edi+eax*1]
        c.edi = c.edi + c.eax;  // 004887A8 add edi, eax
        Push(c, c.ecx);  // 004887AA push ecx
        W8(c.esp + 0x54u, uint8_t(0x0u));  // 004887AB mov byte ptr [esp+0x54], 0x00
        CallAt(c, 0x00481E00, 0x004887B5);  // 004887B0 call 0x00481E00
        c.esp = c.esp + 0x8u;  // 004887B5 add esp, 0x08
    }
    c.ebx = R32(c.esp + 0x18u);  // 004887B8 mov ebx, [esp+0x18]
    c.eax = R32(c.esp + 0x40u);  // 004887BC mov eax, [esp+0x40]
    c.ebp = c.ebp + 1u;  // 004887C0 inc ebp
    c.ebx = c.ebx + 0x4u;  // 004887C1 add ebx, 0x04
    c.ecx = 0u;  // 004887C4 xor ecx, ecx
    c.edx = c.ebp - 0x1u;  // 004887C6 lea edx, [ebp-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 004887CB setl cl
    W32(c.esp + 0x18u, c.ebx);  // 004887CE mov [esp+0x18], ebx
    if (c.ecx != 0) goto loc_00488676;  // 004887D4 jnz 0x00488676
loc_004887DA:
    Push(c, 0x2u);  // 004887DA push 0x02
    CallAt(c, R32(0x92222Cu), 0x004887E2);  // 004887DC call [0x0092222C]
    c.ebp = R32(0x921D04u);  // 004887E2 mov ebp, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 004887E8 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.ebp + 0x8ECu);  // 004887ED mov eax, [ebp+0x8EC]
    SetLow8(c.ebx, (ua != 0) ? 1u : 0u);  // 004887F3 setnz bl
    c.ebp = c.ebp + 0x8E4u;  // 004887F6 add ebp, 0x8E4
    if (c.esi >= c.eax) {  // 004887FE jb 0x0048880F
        c.eax = c.esi + 0x4u;  // 00488800 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00488803 push eax
        c.ecx = c.esi + 0x1u;  // 00488804 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00488807 push ecx
        c.ecx = c.ebp;  // 00488808 mov ecx, ebp
        CallAt(c, 0x004B1AD0, 0x0048880F);  // 0048880A call 0x004B1AD0
    }
    c.eax = R32(c.ebp);  // 0048880F mov eax, [ebp]
    c.edi = c.esi + c.esi * 2;  // 00488812 lea edi, [esi+esi*2]
    c.edi = c.edi << 3u;  // 00488815 shl edi, 0x03
    c.eax = c.eax + c.edi;  // 00488818 add eax, edi
    W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 0048881A mov byte ptr [eax+0x0C], bl
    c.ebx = R32(0x921D04u);  // 0048881D mov ebx, [0x00921D04]
    c.eax = R32(c.ebx + 0x8ECu);  // 00488823 mov eax, [ebx+0x8EC]
    c.ebx = c.ebx + 0x8E4u;  // 00488829 add ebx, 0x8E4
    if (c.esi >= c.eax) {  // 00488831 jb 0x00488842
        c.edx = c.esi + 0x4u;  // 00488833 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00488836 push edx
        c.eax = c.esi + 0x1u;  // 00488837 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0048883A push eax
        c.ecx = c.ebx;  // 0048883B mov ecx, ebx
        CallAt(c, 0x004B1AD0, 0x00488842);  // 0048883D call 0x004B1AD0
    }
    c.eax = R32(c.ebx);  // 00488842 mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 00488844 add eax, edi
    Push(c, 0x82DDA8u);  // 00488846 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0048884B lea ecx, [esp+0x20]
    W32(c.eax + 0x10u, 0x0u);  // 0048884F mov dword ptr [eax+0x10], 0x00
    c.esi = c.esi + 1u;  // 00488856 inc esi
    CallAt(c, 0x0011EB50, 0x0048885C);  // 00488857 call 0x0011EB50
    Push(c, c.esi);  // 0048885C push esi
    c.ecx = c.esp + 0x28u;  // 0048885D lea ecx, [esp+0x28]
    Push(c, 0x7FABB8u);  // 00488861 push 0x7FABB8
    Push(c, c.ecx);  // 00488866 push ecx
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 00488867 mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011A7D0, 0x00488871);  // 0048886C call 0x0011A7D0
    c.edx = c.esp + 0x44u;  // 00488871 lea edx, [esp+0x44]
    Push(c, c.edx);  // 00488875 push edx
    c.ecx = c.esp + 0x2Cu;  // 00488876 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0048887A push ecx
    Push(c, c.eax);  // 0048887B push eax
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 0048887C mov byte ptr [esp+0x64], 0x02
    CallAt(c, 0x0011F320, 0x00488886);  // 00488881 call 0x0011F320
    c.esp = c.esp + 0x18u;  // 00488886 add esp, 0x18
    c.ecx = c.esp + 0x24u;  // 00488889 lea ecx, [esp+0x24]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 0048888D mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x00488897);  // 00488892 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00488897 lea ecx, [esp+0x1C]
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 0048889B mov byte ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011D640, 0x004888A5);  // 004888A0 call 0x0011D640
    c.eax = R32(c.esp + 0x40u);  // 004888A5 mov eax, [esp+0x40]
    if (c.eax != 0) goto loc_00488650;  // 004888AB jnz 0x00488650
    c.esi = 0u;  // 004888B1 xor esi, esi
loc_004888B3:
    Push(c, 0x82DDA8u);  // 004888B3 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 004888B8 lea ecx, [esp+0x20]
    c.edi = 0u;  // 004888BC xor edi, edi
    CallAt(c, 0x0011EB50, 0x004888C3);  // 004888BE call 0x0011EB50
    Push(c, c.edi);  // 004888C3 push edi
    c.edx = c.esp + 0x28u;  // 004888C4 lea edx, [esp+0x28]
    Push(c, 0x7FAB7Cu);  // 004888C8 push 0x7FAB7C
    Push(c, c.edx);  // 004888CD push edx
    W8(c.esp + 0x58u, uint8_t(0x5u));  // 004888CE mov byte ptr [esp+0x58], 0x05
    CallAt(c, 0x0011A7D0, 0x004888D8);  // 004888D3 call 0x0011A7D0
    c.ecx = c.esp + 0x44u;  // 004888D8 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 004888DC push ecx
    c.edx = c.esp + 0x2Cu;  // 004888DD lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004888E1 push edx
    Push(c, c.eax);  // 004888E2 push eax
    W8(c.esp + 0x64u, uint8_t(0x6u));  // 004888E3 mov byte ptr [esp+0x64], 0x06
    CallAt(c, 0x0011F320, 0x004888ED);  // 004888E8 call 0x0011F320
    c.esp = c.esp + 0x18u;  // 004888ED add esp, 0x18
    c.ecx = c.esp + 0x24u;  // 004888F0 lea ecx, [esp+0x24]
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 004888F4 mov byte ptr [esp+0x4C], 0x05
    CallAt(c, 0x0011D640, 0x004888FE);  // 004888F9 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004888FE lea ecx, [esp+0x1C]
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 00488902 mov byte ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011D640, 0x0048890C);  // 00488907 call 0x0011D640
    c.eax = R32(c.esp + 0x40u);  // 0048890C mov eax, [esp+0x40]
    if (c.eax == c.esi) goto loc_00488BAC;  // 00488912 jz 0x00488BAC
loc_00488918:
    c.ecx = 0u;  // 00488918 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0048891C setnle cl
    if (c.ecx == 0) goto loc_00488AD5;  // 00488921 jz 0x00488AD5
    c.ecx = c.edi + c.edi * 2;  // 00488927 lea ecx, [edi+edi*2]
    c.ecx = c.ecx << 3u;  // 0048892A shl ecx, 0x03
    W32(c.esp + 0x20u, c.ecx);  // 0048892D mov [esp+0x20], ecx
    W32(c.esp + 0x18u, 0x0u);  // 00488931 mov dword ptr [esp+0x18], 0x00
    c.ebp = 0x1u;  // 00488939 mov ebp, 0x01
    c.edi = c.edi;  // 0048893E mov edi, edi
loc_00488940:
    c.ecx = c.ebp - 0x1u;  // 00488940 lea ecx, [ebp-0x01]
    if (c.ecx >= c.eax) {  // 00488945 jb 0x00488955
        c.edx = c.ebp + 0x3u;  // 00488947 lea edx, [ebp+0x03]
        Push(c, c.edx);  // 0048894A push edx
        Push(c, c.ebp);  // 0048894B push ebp
        c.ecx = c.esp + 0x40u;  // 0048894C lea ecx, [esp+0x40]
        CallAt(c, 0x0045C4A0, 0x00488955);  // 00488950 call 0x0045C4A0
    }
    c.eax = R32(c.esp + 0x38u);  // 00488955 mov eax, [esp+0x38]
    c.esi = R32(0x921D04u);  // 00488959 mov esi, [0x00921D04]
    c.ebx = R32(c.esp + 0x18u);  // 0048895F mov ebx, [esp+0x18]
    c.esi = c.esi + 0x974u;  // 00488963 add esi, 0x974
    c.ecx = c.ebx + c.eax * 1;  // 00488969 lea ecx, [ebx+eax*1]
    ua = c.edi; ub = R32(c.esi + 0x8u);
    W32(c.esp + 0x28u, c.ecx);  // 0048896F mov [esp+0x28], ecx
    if (ua >= ub) {  // 00488973 jb 0x00488984
        c.edx = c.edi + 0x4u;  // 00488975 lea edx, [edi+0x04]
        Push(c, c.edx);  // 00488978 push edx
        c.eax = c.edi + 0x1u;  // 00488979 lea eax, [edi+0x01]
        Push(c, c.eax);  // 0048897C push eax
        c.ecx = c.esi;  // 0048897D mov ecx, esi
        CallAt(c, 0x004B1AD0, 0x00488984);  // 0048897F call 0x004B1AD0
    }
    c.eax = R32(c.esp + 0x20u);  // 00488984 mov eax, [esp+0x20]
    c.esi = R32(c.esi);  // 00488988 mov esi, [esi]
    c.ecx = R32(c.esi + c.eax * 1 + 0x8u);  // 0048898A mov ecx, [esi+eax*1+0x08]
    c.esi = c.esi + c.eax;  // 0048898E add esi, eax
    c.eax = c.ebp - 0x1u;  // 00488990 lea eax, [ebp-0x01]
    if (c.eax >= c.ecx) {  // 00488995 jb 0x004889A3
        c.ecx = c.ebp + 0x3u;  // 00488997 lea ecx, [ebp+0x03]
        Push(c, c.ecx);  // 0048899A push ecx
        Push(c, c.ebp);  // 0048899B push ebp
        c.ecx = c.esi;  // 0048899C mov ecx, esi
        CallAt(c, 0x0045C4A0, 0x004889A3);  // 0048899E call 0x0045C4A0
    }
    c.esi = R32(c.esi);  // 004889A3 mov esi, [esi]
    c.edx = R32(c.esp + 0x28u);  // 004889A5 mov edx, [esp+0x28]
    c.eax = R32(c.edx);  // 004889A9 mov eax, [edx]
    c.esi = c.esi + c.ebx;  // 004889AB add esi, ebx
    W32(c.esi, c.eax);  // 004889AD mov [esi], eax
    c.ecx = R32(c.esp + 0x40u);  // 004889AF mov ecx, [esp+0x40]
    c.eax = c.ebp - 0x1u;  // 004889B3 lea eax, [ebp-0x01]
    if (c.eax < c.ecx) {  // 004889B8 jnb 0x004889C2
        c.ecx = R32(c.esp + 0x38u);  // 004889BA mov ecx, [esp+0x38]
        c.ecx = c.ecx + c.ebx;  // 004889BE add ecx, ebx
        goto loc_004889D7;  // 004889C0 jmp 0x004889D7
    }
    c.edx = c.ebp + 0x3u;  // 004889C2 lea edx, [ebp+0x03]
    Push(c, c.edx);  // 004889C5 push edx
    Push(c, c.ebp);  // 004889C6 push ebp
    c.ecx = c.esp + 0x40u;  // 004889C7 lea ecx, [esp+0x40]
    CallAt(c, 0x0045C4A0, 0x004889D0);  // 004889CB call 0x0045C4A0
    c.eax = R32(c.esp + 0x38u);  // 004889D0 mov eax, [esp+0x38]
    c.ecx = c.ebx + c.eax * 1;  // 004889D4 lea ecx, [ebx+eax*1]
loc_004889D7:
    c.edx = c.esp + 0x30u;  // 004889D7 lea edx, [esp+0x30]
    Push(c, c.edx);  // 004889DB push edx
    CallAt(c, 0x00119C90, 0x004889E1);  // 004889DC call 0x00119C90
    Push(c, 0x7FABA8u);  // 004889E1 push 0x7FABA8
    Push(c, c.eax);  // 004889E6 push eax
    W8(c.esp + 0x54u, uint8_t(0x7u));  // 004889E7 mov byte ptr [esp+0x54], 0x07
    CallAt(c, 0x0011D7C0, 0x004889F1);  // 004889EC call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004889F1 add esp, 0x08
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004889F4 mov bl, al
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 004889F6 neg bl
    SetLow8(c.ebx, (c.ebx & 0xFF) != 0 ? 0xFFu : 0u);  // 004889F8 sbb bl, bl (the carry of the neg: bl was not 0)
    c.ecx = c.esp + 0x30u;  // 004889FA lea ecx, [esp+0x30]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 004889FE inc bl
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 00488A00 mov byte ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011D640, 0x00488A0A);  // 00488A05 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00488A0C jz 0x00488AB1
        Push(c, 0x7FAB68u);  // 00488A12 push 0x7FAB68
        c.ecx = c.esp + 0x30u;  // 00488A17 lea ecx, [esp+0x30]
        CallAt(c, 0x0011EB50, 0x00488A20);  // 00488A1B call 0x0011EB50
        c.esi = R32(0x921D04u);  // 00488A20 mov esi, [0x00921D04]
        c.eax = R32(c.esi + 0x97Cu);  // 00488A26 mov eax, [esi+0x97C]
        c.esi = c.esi + 0x974u;  // 00488A2C add esi, 0x974
        ua = c.edi; ub = c.eax;
        W8(c.esp + 0x4Cu, uint8_t(0x8u));  // 00488A34 mov byte ptr [esp+0x4C], 0x08
        if (ua >= ub) {  // 00488A39 jb 0x00488A4A
            c.eax = c.edi + 0x4u;  // 00488A3B lea eax, [edi+0x04]
            Push(c, c.eax);  // 00488A3E push eax
            c.ecx = c.edi + 0x1u;  // 00488A3F lea ecx, [edi+0x01]
            Push(c, c.ecx);  // 00488A42 push ecx
            c.ecx = c.esi;  // 00488A43 mov ecx, esi
            CallAt(c, 0x004B1AD0, 0x00488A4A);  // 00488A45 call 0x004B1AD0
        }
        c.eax = R32(c.esp + 0x20u);  // 00488A4A mov eax, [esp+0x20]
        c.esi = R32(c.esi);  // 00488A4E mov esi, [esi]
        c.ecx = R32(c.esi + c.eax * 1 + 0x8u);  // 00488A50 mov ecx, [esi+eax*1+0x08]
        c.esi = c.esi + c.eax;  // 00488A54 add esi, eax
        c.eax = c.ebp - 0x1u;  // 00488A56 lea eax, [ebp-0x01]
        if (c.eax >= c.ecx) {  // 00488A5B jb 0x00488A69
            c.edx = c.ebp + 0x3u;  // 00488A5D lea edx, [ebp+0x03]
            Push(c, c.edx);  // 00488A60 push edx
            Push(c, c.ebp);  // 00488A61 push ebp
            c.ecx = c.esi;  // 00488A62 mov ecx, esi
            CallAt(c, 0x0045C4A0, 0x00488A69);  // 00488A64 call 0x0045C4A0
        }
        c.esi = R32(c.esi);  // 00488A69 mov esi, [esi]
        c.esi = c.esi + R32(c.esp + 0x18u);  // 00488A6B add esi, [esp+0x18]
        c.esi = R32(c.esi);  // 00488A6F mov esi, [esi]
        LoadSS(c, 0, R32(0x922EACu));  // 00488A71 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00488A79 movss [esp+0x34], xmm0
        c.eax = R32(c.esp + 0x34u);  // 00488A7F mov eax, [esp+0x34]
        Push(c, c.eax);  // 00488A83 push eax
        Push(c, c.ecx);  // 00488A84 push ecx
        c.edx = c.esp + 0x34u;  // 00488A85 lea edx, [esp+0x34]
        c.ecx = c.esp;  // 00488A89 mov ecx, esp
        W32(c.esp + 0x30u, c.esp);  // 00488A8B mov [esp+0x30], esp
        Push(c, c.edx);  // 00488A8F push edx
        W8(c.esp + 0x58u, uint8_t(0x9u));  // 00488A90 mov byte ptr [esp+0x58], 0x09
        CallAt(c, 0x0011D5E0, 0x00488A9A);  // 00488A95 call 0x0011D5E0
        Push(c, c.esi);  // 00488A9A push esi
        CallAt(c, 0x0047C050, 0x00488AA0);  // 00488A9B call 0x0047C050
        c.esp = c.esp + 0xCu;  // 00488AA0 add esp, 0x0C
        c.ecx = c.esp + 0x2Cu;  // 00488AA3 lea ecx, [esp+0x2C]
        W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 00488AA7 mov byte ptr [esp+0x4C], 0x00
        CallAt(c, 0x0011D640, 0x00488AB1);  // 00488AAC call 0x0011D640
    }
    c.ebx = R32(c.esp + 0x18u);  // 00488AB1 mov ebx, [esp+0x18]
    c.eax = R32(c.esp + 0x40u);  // 00488AB5 mov eax, [esp+0x40]
    c.ebp = c.ebp + 1u;  // 00488AB9 inc ebp
    c.edx = 0u;  // 00488ABA xor edx, edx
    c.ebx = c.ebx + 0x4u;  // 00488ABC add ebx, 0x04
    c.ecx = c.ebp - 0x1u;  // 00488ABF lea ecx, [ebp-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 00488AC4 setl dl
    W32(c.esp + 0x18u, c.ebx);  // 00488AC7 mov [esp+0x18], ebx
    c.ecx = c.edx;  // 00488ACB mov ecx, edx
    if (c.ecx != 0) goto loc_00488940;  // 00488ACF jnz 0x00488940
loc_00488AD5:
    Push(c, 0x2u);  // 00488AD5 push 0x02
    CallAt(c, R32(0x92222Cu), 0x00488ADD);  // 00488AD7 call [0x0092222C]
    c.ebp = R32(0x921D04u);  // 00488ADD mov ebp, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 00488AE3 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.ebp + 0x97Cu);  // 00488AE8 mov eax, [ebp+0x97C]
    SetLow8(c.ebx, (ua != 0) ? 1u : 0u);  // 00488AEE setnz bl
    c.ebp = c.ebp + 0x974u;  // 00488AF1 add ebp, 0x974
    if (c.edi >= c.eax) {  // 00488AF9 jb 0x00488B0A
        c.eax = c.edi + 0x4u;  // 00488AFB lea eax, [edi+0x04]
        Push(c, c.eax);  // 00488AFE push eax
        c.ecx = c.edi + 0x1u;  // 00488AFF lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 00488B02 push ecx
        c.ecx = c.ebp;  // 00488B03 mov ecx, ebp
        CallAt(c, 0x004B1AD0, 0x00488B0A);  // 00488B05 call 0x004B1AD0
    }
    c.eax = R32(c.ebp);  // 00488B0A mov eax, [ebp]
    c.esi = c.edi + c.edi * 2;  // 00488B0D lea esi, [edi+edi*2]
    c.esi = c.esi << 3u;  // 00488B10 shl esi, 0x03
    c.eax = c.eax + c.esi;  // 00488B13 add eax, esi
    W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 00488B15 mov byte ptr [eax+0x0C], bl
    c.ebx = R32(0x921D04u);  // 00488B18 mov ebx, [0x00921D04]
    c.eax = R32(c.ebx + 0x97Cu);  // 00488B1E mov eax, [ebx+0x97C]
    c.ebx = c.ebx + 0x974u;  // 00488B24 add ebx, 0x974
    if (c.edi >= c.eax) {  // 00488B2C jb 0x00488B3D
        c.edx = c.edi + 0x4u;  // 00488B2E lea edx, [edi+0x04]
        Push(c, c.edx);  // 00488B31 push edx
        c.eax = c.edi + 0x1u;  // 00488B32 lea eax, [edi+0x01]
        Push(c, c.eax);  // 00488B35 push eax
        c.ecx = c.ebx;  // 00488B36 mov ecx, ebx
        CallAt(c, 0x004B1AD0, 0x00488B3D);  // 00488B38 call 0x004B1AD0
    }
    c.eax = R32(c.ebx);  // 00488B3D mov eax, [ebx]
    c.eax = c.eax + c.esi;  // 00488B3F add eax, esi
    Push(c, 0x82DDA8u);  // 00488B41 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 00488B46 lea ecx, [esp+0x20]
    W32(c.eax + 0x10u, 0x0u);  // 00488B4A mov dword ptr [eax+0x10], 0x00
    c.edi = c.edi + 1u;  // 00488B51 inc edi
    CallAt(c, 0x0011EB50, 0x00488B57);  // 00488B52 call 0x0011EB50
    Push(c, c.edi);  // 00488B57 push edi
    c.ecx = c.esp + 0x28u;  // 00488B58 lea ecx, [esp+0x28]
    Push(c, 0x7FAB7Cu);  // 00488B5C push 0x7FAB7C
    Push(c, c.ecx);  // 00488B61 push ecx
    W8(c.esp + 0x58u, uint8_t(0x5u));  // 00488B62 mov byte ptr [esp+0x58], 0x05
    CallAt(c, 0x0011A7D0, 0x00488B6C);  // 00488B67 call 0x0011A7D0
    c.edx = c.esp + 0x44u;  // 00488B6C lea edx, [esp+0x44]
    Push(c, c.edx);  // 00488B70 push edx
    c.ecx = c.esp + 0x2Cu;  // 00488B71 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00488B75 push ecx
    Push(c, c.eax);  // 00488B76 push eax
    W8(c.esp + 0x64u, uint8_t(0x6u));  // 00488B77 mov byte ptr [esp+0x64], 0x06
    CallAt(c, 0x0011F320, 0x00488B81);  // 00488B7C call 0x0011F320
    c.esp = c.esp + 0x18u;  // 00488B81 add esp, 0x18
    c.ecx = c.esp + 0x24u;  // 00488B84 lea ecx, [esp+0x24]
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 00488B88 mov byte ptr [esp+0x4C], 0x05
    CallAt(c, 0x0011D640, 0x00488B92);  // 00488B8D call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00488B92 lea ecx, [esp+0x1C]
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 00488B96 mov byte ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011D640, 0x00488BA0);  // 00488B9B call 0x0011D640
    c.eax = R32(c.esp + 0x40u);  // 00488BA0 mov eax, [esp+0x40]
    if (c.eax != 0) goto loc_00488918;  // 00488BA6 jnz 0x00488918
loc_00488BAC:
    Push(c, 0x82DDA8u);  // 00488BAC push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 00488BB1 lea ecx, [esp+0x20]
    c.edi = 0u;  // 00488BB5 xor edi, edi
    CallAt(c, 0x0011EB50, 0x00488BBC);  // 00488BB7 call 0x0011EB50
    Push(c, c.edi);  // 00488BBC push edi
    c.edx = c.esp + 0x28u;  // 00488BBD lea edx, [esp+0x28]
    Push(c, 0x7FAB54u);  // 00488BC1 push 0x7FAB54
    Push(c, c.edx);  // 00488BC6 push edx
    W8(c.esp + 0x58u, uint8_t(0xAu));  // 00488BC7 mov byte ptr [esp+0x58], 0x0A
    CallAt(c, 0x0011A7D0, 0x00488BD1);  // 00488BCC call 0x0011A7D0
    c.ecx = c.esp + 0x44u;  // 00488BD1 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00488BD5 push ecx
    c.edx = c.esp + 0x2Cu;  // 00488BD6 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00488BDA push edx
    Push(c, c.eax);  // 00488BDB push eax
    W8(c.esp + 0x64u, uint8_t(0xBu));  // 00488BDC mov byte ptr [esp+0x64], 0x0B
    CallAt(c, 0x0011F320, 0x00488BE6);  // 00488BE1 call 0x0011F320
    c.esp = c.esp + 0x18u;  // 00488BE6 add esp, 0x18
    c.ecx = c.esp + 0x24u;  // 00488BE9 lea ecx, [esp+0x24]
    W8(c.esp + 0x4Cu, uint8_t(0xAu));  // 00488BED mov byte ptr [esp+0x4C], 0x0A
    CallAt(c, 0x0011D640, 0x00488BF7);  // 00488BF2 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00488BF7 lea ecx, [esp+0x1C]
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 00488BFB mov byte ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011D640, 0x00488C05);  // 00488C00 call 0x0011D640
    c.eax = R32(c.esp + 0x40u);  // 00488C05 mov eax, [esp+0x40]
    if (c.eax == 0) goto loc_00488EA3;  // 00488C0B jz 0x00488EA3
loc_00488C11:
    c.ecx = 0u;  // 00488C11 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00488C15 setnle cl
    if (c.ecx == 0) goto loc_00488DCC;  // 00488C1A jz 0x00488DCC
    c.ecx = c.edi + c.edi * 2;  // 00488C20 lea ecx, [edi+edi*2]
    c.ecx = c.ecx << 3u;  // 00488C23 shl ecx, 0x03
    W32(c.esp + 0x20u, c.ecx);  // 00488C26 mov [esp+0x20], ecx
    W32(c.esp + 0x18u, 0x0u);  // 00488C2A mov dword ptr [esp+0x18], 0x00
    c.ebp = 0x1u;  // 00488C32 mov ebp, 0x01
loc_00488C37:
    c.ecx = c.ebp - 0x1u;  // 00488C37 lea ecx, [ebp-0x01]
    if (c.ecx >= c.eax) {  // 00488C3C jb 0x00488C4C
        c.edx = c.ebp + 0x3u;  // 00488C3E lea edx, [ebp+0x03]
        Push(c, c.edx);  // 00488C41 push edx
        Push(c, c.ebp);  // 00488C42 push ebp
        c.ecx = c.esp + 0x40u;  // 00488C43 lea ecx, [esp+0x40]
        CallAt(c, 0x0045C4A0, 0x00488C4C);  // 00488C47 call 0x0045C4A0
    }
    c.eax = R32(c.esp + 0x38u);  // 00488C4C mov eax, [esp+0x38]
    c.esi = R32(0x921D04u);  // 00488C50 mov esi, [0x00921D04]
    c.ebx = R32(c.esp + 0x18u);  // 00488C56 mov ebx, [esp+0x18]
    c.esi = c.esi + 0x930u;  // 00488C5A add esi, 0x930
    c.ecx = c.ebx + c.eax * 1;  // 00488C60 lea ecx, [ebx+eax*1]
    ua = c.edi; ub = R32(c.esi + 0x8u);
    W32(c.esp + 0x2Cu, c.ecx);  // 00488C66 mov [esp+0x2C], ecx
    if (ua >= ub) {  // 00488C6A jb 0x00488C7B
        c.edx = c.edi + 0x4u;  // 00488C6C lea edx, [edi+0x04]
        Push(c, c.edx);  // 00488C6F push edx
        c.eax = c.edi + 0x1u;  // 00488C70 lea eax, [edi+0x01]
        Push(c, c.eax);  // 00488C73 push eax
        c.ecx = c.esi;  // 00488C74 mov ecx, esi
        CallAt(c, 0x004B1AD0, 0x00488C7B);  // 00488C76 call 0x004B1AD0
    }
    c.eax = R32(c.esp + 0x20u);  // 00488C7B mov eax, [esp+0x20]
    c.esi = R32(c.esi);  // 00488C7F mov esi, [esi]
    c.ecx = R32(c.esi + c.eax * 1 + 0x8u);  // 00488C81 mov ecx, [esi+eax*1+0x08]
    c.esi = c.esi + c.eax;  // 00488C85 add esi, eax
    c.eax = c.ebp - 0x1u;  // 00488C87 lea eax, [ebp-0x01]
    if (c.eax >= c.ecx) {  // 00488C8C jb 0x00488C9A
        c.ecx = c.ebp + 0x3u;  // 00488C8E lea ecx, [ebp+0x03]
        Push(c, c.ecx);  // 00488C91 push ecx
        Push(c, c.ebp);  // 00488C92 push ebp
        c.ecx = c.esi;  // 00488C93 mov ecx, esi
        CallAt(c, 0x0045C4A0, 0x00488C9A);  // 00488C95 call 0x0045C4A0
    }
    c.esi = R32(c.esi);  // 00488C9A mov esi, [esi]
    c.edx = R32(c.esp + 0x2Cu);  // 00488C9C mov edx, [esp+0x2C]
    c.eax = R32(c.edx);  // 00488CA0 mov eax, [edx]
    c.esi = c.esi + c.ebx;  // 00488CA2 add esi, ebx
    W32(c.esi, c.eax);  // 00488CA4 mov [esi], eax
    c.ecx = R32(c.esp + 0x40u);  // 00488CA6 mov ecx, [esp+0x40]
    c.eax = c.ebp - 0x1u;  // 00488CAA lea eax, [ebp-0x01]
    if (c.eax < c.ecx) {  // 00488CAF jnb 0x00488CB9
        c.ecx = R32(c.esp + 0x38u);  // 00488CB1 mov ecx, [esp+0x38]
        c.ecx = c.ecx + c.ebx;  // 00488CB5 add ecx, ebx
        goto loc_00488CCE;  // 00488CB7 jmp 0x00488CCE
    }
    c.edx = c.ebp + 0x3u;  // 00488CB9 lea edx, [ebp+0x03]
    Push(c, c.edx);  // 00488CBC push edx
    Push(c, c.ebp);  // 00488CBD push ebp
    c.ecx = c.esp + 0x40u;  // 00488CBE lea ecx, [esp+0x40]
    CallAt(c, 0x0045C4A0, 0x00488CC7);  // 00488CC2 call 0x0045C4A0
    c.eax = R32(c.esp + 0x38u);  // 00488CC7 mov eax, [esp+0x38]
    c.ecx = c.ebx + c.eax * 1;  // 00488CCB lea ecx, [ebx+eax*1]
loc_00488CCE:
    c.edx = c.esp + 0x34u;  // 00488CCE lea edx, [esp+0x34]
    Push(c, c.edx);  // 00488CD2 push edx
    CallAt(c, 0x00119C90, 0x00488CD8);  // 00488CD3 call 0x00119C90
    Push(c, 0x7FABA8u);  // 00488CD8 push 0x7FABA8
    Push(c, c.eax);  // 00488CDD push eax
    W8(c.esp + 0x54u, uint8_t(0xCu));  // 00488CDE mov byte ptr [esp+0x54], 0x0C
    CallAt(c, 0x0011D7C0, 0x00488CE8);  // 00488CE3 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00488CE8 add esp, 0x08
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00488CEB mov bl, al
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 00488CED neg bl
    SetLow8(c.ebx, (c.ebx & 0xFF) != 0 ? 0xFFu : 0u);  // 00488CEF sbb bl, bl (the carry of the neg: bl was not 0)
    c.ecx = c.esp + 0x34u;  // 00488CF1 lea ecx, [esp+0x34]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 00488CF5 inc bl
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 00488CF7 mov byte ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011D640, 0x00488D01);  // 00488CFC call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00488D03 jz 0x00488DA8
        Push(c, 0x7FAB3Cu);  // 00488D09 push 0x7FAB3C
        c.ecx = c.esp + 0x2Cu;  // 00488D0E lea ecx, [esp+0x2C]
        CallAt(c, 0x0011EB50, 0x00488D17);  // 00488D12 call 0x0011EB50
        c.esi = R32(0x921D04u);  // 00488D17 mov esi, [0x00921D04]
        c.eax = R32(c.esi + 0x938u);  // 00488D1D mov eax, [esi+0x938]
        c.esi = c.esi + 0x930u;  // 00488D23 add esi, 0x930
        ua = c.edi; ub = c.eax;
        W8(c.esp + 0x4Cu, uint8_t(0xDu));  // 00488D2B mov byte ptr [esp+0x4C], 0x0D
        if (ua >= ub) {  // 00488D30 jb 0x00488D41
            c.eax = c.edi + 0x4u;  // 00488D32 lea eax, [edi+0x04]
            Push(c, c.eax);  // 00488D35 push eax
            c.ecx = c.edi + 0x1u;  // 00488D36 lea ecx, [edi+0x01]
            Push(c, c.ecx);  // 00488D39 push ecx
            c.ecx = c.esi;  // 00488D3A mov ecx, esi
            CallAt(c, 0x004B1AD0, 0x00488D41);  // 00488D3C call 0x004B1AD0
        }
        c.eax = R32(c.esp + 0x20u);  // 00488D41 mov eax, [esp+0x20]
        c.esi = R32(c.esi);  // 00488D45 mov esi, [esi]
        c.ecx = R32(c.esi + c.eax * 1 + 0x8u);  // 00488D47 mov ecx, [esi+eax*1+0x08]
        c.esi = c.esi + c.eax;  // 00488D4B add esi, eax
        c.eax = c.ebp - 0x1u;  // 00488D4D lea eax, [ebp-0x01]
        if (c.eax >= c.ecx) {  // 00488D52 jb 0x00488D60
            c.edx = c.ebp + 0x3u;  // 00488D54 lea edx, [ebp+0x03]
            Push(c, c.edx);  // 00488D57 push edx
            Push(c, c.ebp);  // 00488D58 push ebp
            c.ecx = c.esi;  // 00488D59 mov ecx, esi
            CallAt(c, 0x0045C4A0, 0x00488D60);  // 00488D5B call 0x0045C4A0
        }
        c.esi = R32(c.esi);  // 00488D60 mov esi, [esi]
        c.esi = c.esi + R32(c.esp + 0x18u);  // 00488D62 add esi, [esp+0x18]
        c.esi = R32(c.esi);  // 00488D66 mov esi, [esi]
        LoadSS(c, 0, R32(0x922EACu));  // 00488D68 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00488D70 movss [esp+0x30], xmm0
        c.eax = R32(c.esp + 0x30u);  // 00488D76 mov eax, [esp+0x30]
        Push(c, c.eax);  // 00488D7A push eax
        Push(c, c.ecx);  // 00488D7B push ecx
        c.edx = c.esp + 0x30u;  // 00488D7C lea edx, [esp+0x30]
        c.ecx = c.esp;  // 00488D80 mov ecx, esp
        W32(c.esp + 0x34u, c.esp);  // 00488D82 mov [esp+0x34], esp
        Push(c, c.edx);  // 00488D86 push edx
        W8(c.esp + 0x58u, uint8_t(0xEu));  // 00488D87 mov byte ptr [esp+0x58], 0x0E
        CallAt(c, 0x0011D5E0, 0x00488D91);  // 00488D8C call 0x0011D5E0
        Push(c, c.esi);  // 00488D91 push esi
        CallAt(c, 0x0047C050, 0x00488D97);  // 00488D92 call 0x0047C050
        c.esp = c.esp + 0xCu;  // 00488D97 add esp, 0x0C
        c.ecx = c.esp + 0x28u;  // 00488D9A lea ecx, [esp+0x28]
        W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 00488D9E mov byte ptr [esp+0x4C], 0x00
        CallAt(c, 0x0011D640, 0x00488DA8);  // 00488DA3 call 0x0011D640
    }
    c.ebx = R32(c.esp + 0x18u);  // 00488DA8 mov ebx, [esp+0x18]
    c.eax = R32(c.esp + 0x40u);  // 00488DAC mov eax, [esp+0x40]
    c.ebp = c.ebp + 1u;  // 00488DB0 inc ebp
    c.edx = 0u;  // 00488DB1 xor edx, edx
    c.ebx = c.ebx + 0x4u;  // 00488DB3 add ebx, 0x04
    c.ecx = c.ebp - 0x1u;  // 00488DB6 lea ecx, [ebp-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 00488DBB setl dl
    W32(c.esp + 0x18u, c.ebx);  // 00488DBE mov [esp+0x18], ebx
    c.ecx = c.edx;  // 00488DC2 mov ecx, edx
    if (c.ecx != 0) goto loc_00488C37;  // 00488DC6 jnz 0x00488C37
loc_00488DCC:
    Push(c, 0x2u);  // 00488DCC push 0x02
    CallAt(c, R32(0x92222Cu), 0x00488DD4);  // 00488DCE call [0x0092222C]
    c.ebp = R32(0x921D04u);  // 00488DD4 mov ebp, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 00488DDA add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.ebp + 0x938u);  // 00488DDF mov eax, [ebp+0x938]
    SetLow8(c.ebx, (ua != 0) ? 1u : 0u);  // 00488DE5 setnz bl
    c.ebp = c.ebp + 0x930u;  // 00488DE8 add ebp, 0x930
    if (c.edi >= c.eax) {  // 00488DF0 jb 0x00488E01
        c.eax = c.edi + 0x4u;  // 00488DF2 lea eax, [edi+0x04]
        Push(c, c.eax);  // 00488DF5 push eax
        c.ecx = c.edi + 0x1u;  // 00488DF6 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 00488DF9 push ecx
        c.ecx = c.ebp;  // 00488DFA mov ecx, ebp
        CallAt(c, 0x004B1AD0, 0x00488E01);  // 00488DFC call 0x004B1AD0
    }
    c.eax = R32(c.ebp);  // 00488E01 mov eax, [ebp]
    c.esi = c.edi + c.edi * 2;  // 00488E04 lea esi, [edi+edi*2]
    c.esi = c.esi << 3u;  // 00488E07 shl esi, 0x03
    c.eax = c.eax + c.esi;  // 00488E0A add eax, esi
    W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 00488E0C mov byte ptr [eax+0x0C], bl
    c.ebx = R32(0x921D04u);  // 00488E0F mov ebx, [0x00921D04]
    c.eax = R32(c.ebx + 0x938u);  // 00488E15 mov eax, [ebx+0x938]
    c.ebx = c.ebx + 0x930u;  // 00488E1B add ebx, 0x930
    if (c.edi >= c.eax) {  // 00488E23 jb 0x00488E34
        c.edx = c.edi + 0x4u;  // 00488E25 lea edx, [edi+0x04]
        Push(c, c.edx);  // 00488E28 push edx
        c.eax = c.edi + 0x1u;  // 00488E29 lea eax, [edi+0x01]
        Push(c, c.eax);  // 00488E2C push eax
        c.ecx = c.ebx;  // 00488E2D mov ecx, ebx
        CallAt(c, 0x004B1AD0, 0x00488E34);  // 00488E2F call 0x004B1AD0
    }
    c.eax = R32(c.ebx);  // 00488E34 mov eax, [ebx]
    c.eax = c.eax + c.esi;  // 00488E36 add eax, esi
    Push(c, 0x82DDA8u);  // 00488E38 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 00488E3D lea ecx, [esp+0x20]
    W32(c.eax + 0x10u, 0x0u);  // 00488E41 mov dword ptr [eax+0x10], 0x00
    c.edi = c.edi + 1u;  // 00488E48 inc edi
    CallAt(c, 0x0011EB50, 0x00488E4E);  // 00488E49 call 0x0011EB50
    Push(c, c.edi);  // 00488E4E push edi
    c.ecx = c.esp + 0x28u;  // 00488E4F lea ecx, [esp+0x28]
    Push(c, 0x7FAB54u);  // 00488E53 push 0x7FAB54
    Push(c, c.ecx);  // 00488E58 push ecx
    W8(c.esp + 0x58u, uint8_t(0xAu));  // 00488E59 mov byte ptr [esp+0x58], 0x0A
    CallAt(c, 0x0011A7D0, 0x00488E63);  // 00488E5E call 0x0011A7D0
    c.edx = c.esp + 0x44u;  // 00488E63 lea edx, [esp+0x44]
    Push(c, c.edx);  // 00488E67 push edx
    c.ecx = c.esp + 0x2Cu;  // 00488E68 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00488E6C push ecx
    Push(c, c.eax);  // 00488E6D push eax
    W8(c.esp + 0x64u, uint8_t(0xBu));  // 00488E6E mov byte ptr [esp+0x64], 0x0B
    CallAt(c, 0x0011F320, 0x00488E78);  // 00488E73 call 0x0011F320
    c.esp = c.esp + 0x18u;  // 00488E78 add esp, 0x18
    c.ecx = c.esp + 0x24u;  // 00488E7B lea ecx, [esp+0x24]
    W8(c.esp + 0x4Cu, uint8_t(0xAu));  // 00488E7F mov byte ptr [esp+0x4C], 0x0A
    CallAt(c, 0x0011D640, 0x00488E89);  // 00488E84 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00488E89 lea ecx, [esp+0x1C]
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 00488E8D mov byte ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011D640, 0x00488E97);  // 00488E92 call 0x0011D640
    c.eax = R32(c.esp + 0x40u);  // 00488E97 mov eax, [esp+0x40]
    if (c.eax != 0) goto loc_00488C11;  // 00488E9D jnz 0x00488C11
loc_00488EA3:
    c.eax = R32(0x921D04u);  // 00488EA3 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 00488EAA jz 0x00488EB1
        c.eax = c.eax + 0x4u;  // 00488EAC add eax, 0x04
        goto loc_00488EB3;  // 00488EAF jmp 0x00488EB3
    }
    c.eax = 0u;  // 00488EB1 xor eax, eax
loc_00488EB3:
    c.esi = R32(c.eax);  // 00488EB3 mov esi, [eax]
    Push(c, 0xCu);  // 00488EB5 push 0x0C
    CallAt(c, R32(0x922928u), 0x00488EBD);  // 00488EB7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00488EBD add esp, 0x04
    if (c.eax != 0) {  // 00488EC2 jz 0x00488ED6
        W32(c.eax, 0x7F5BA0u);  // 00488EC4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x46BC90u);  // 00488ECA mov dword ptr [eax+0x04], 0x46BC90
        W32(c.eax + 0x8u, c.esi);  // 00488ED1 mov [eax+0x08], esi
        goto loc_00488ED8;  // 00488ED4 jmp 0x00488ED8
    }
    c.eax = 0u;  // 00488ED6 xor eax, eax
loc_00488ED8:
    Push(c, 0x0u);  // 00488ED8 push 0x00
    Push(c, c.eax);  // 00488EDA push eax
    Push(c, c.esi);  // 00488EDB push esi
    Push(c, 0x0u);  // 00488EDC push 0x00
    Push(c, 0x0u);  // 00488EDE push 0x00
    Push(c, 0x0u);  // 00488EE0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00488EE8);  // 00488EE2 call [0x0092216C]
    c.eax = R32(0x921D04u);  // 00488EE8 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x944u);  // 00488EED mov ecx, [eax+0x944]
    c.edx = 0u;  // 00488EF3 xor edx, edx
    c.esp = c.esp + 0x18u;  // 00488EF5 add esp, 0x18
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 00488EFA setnle dl
    c.ecx = c.edx;  // 00488EFD mov ecx, edx
    if (c.ecx == 0) goto loc_00488FD2;  // 00488F01 jz 0x00488FD2
    c.edi = 0u;  // 00488F07 xor edi, edi
    c.esi = 0x1u;  // 00488F09 mov esi, 0x01
    c.edi = c.edi;  // 00488F0E mov edi, edi
loc_00488F10:
    c.ebx = c.eax + 0x93Cu;  // 00488F10 lea ebx, [eax+0x93C]
    c.eax = R32(c.ebx + 0x8u);  // 00488F16 mov eax, [ebx+0x08]
    c.ebp = c.esi - 0x1u;  // 00488F19 lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 00488F1E jb 0x00488F2C
        c.eax = c.esi + 0x3u;  // 00488F20 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00488F23 push eax
        Push(c, c.esi);  // 00488F24 push esi
        c.ecx = c.ebx;  // 00488F25 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00488F2C);  // 00488F27 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00488F2C mov eax, [ebx]
    c.ecx = R32(c.eax + c.edi * 1);  // 00488F2E mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 00488F31 add eax, edi
    Push(c, c.ecx);  // 00488F33 push ecx
    CallAt(c, R32(0x922214u), 0x00488F3A);  // 00488F34 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00488F3A add esp, 0x04
    if (c.eax == 0) goto loc_00488FAF;  // 00488F3F jz 0x00488FAF
    c.ebx = R32(0x921D04u);  // 00488F41 mov ebx, [0x00921D04]
    c.eax = R32(c.ebx + 0x944u);  // 00488F47 mov eax, [ebx+0x944]
    c.ebx = c.ebx + 0x93Cu;  // 00488F4D add ebx, 0x93C
    if (c.ebp >= c.eax) {  // 00488F55 jb 0x00488F63
        c.edx = c.esi + 0x3u;  // 00488F57 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00488F5A push edx
        Push(c, c.esi);  // 00488F5B push esi
        c.ecx = c.ebx;  // 00488F5C mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00488F63);  // 00488F5E call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00488F63 mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 00488F65 add eax, edi
    c.eax = R32(c.eax);  // 00488F67 mov eax, [eax]
    Push(c, c.eax);  // 00488F69 push eax
    CallAt(c, R32(0x922210u), 0x00488F70);  // 00488F6A call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00488F70 add esp, 0x04
    if (c.eax == 0) goto loc_00488FAF;  // 00488F75 jz 0x00488FAF
    c.ebx = R32(0x921D04u);  // 00488F77 mov ebx, [0x00921D04]
    c.eax = R32(c.ebx + 0x944u);  // 00488F7D mov eax, [ebx+0x944]
    c.ebx = c.ebx + 0x93Cu;  // 00488F83 add ebx, 0x93C
    if (c.ebp >= c.eax) {  // 00488F8B jb 0x00488F99
        c.eax = c.esi + 0x3u;  // 00488F8D lea eax, [esi+0x03]
        Push(c, c.eax);  // 00488F90 push eax
        Push(c, c.esi);  // 00488F91 push esi
        c.ecx = c.ebx;  // 00488F92 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00488F99);  // 00488F94 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00488F99 mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 00488F9B add eax, edi
    c.eax = R32(c.eax);  // 00488F9D mov eax, [eax]
    Push(c, c.ecx);  // 00488F9F push ecx
    c.ecx = c.esp;  // 00488FA0 mov ecx, esp
    W32(c.ecx, c.eax);  // 00488FA2 mov [ecx], eax
    CallAt(c, 0x0012EF10, 0x00488FA9);  // 00488FA4 call 0x0012EF10
    c.esp = c.esp + 0x4u;  // 00488FA9 add esp, 0x04
    W8(c.eax, uint8_t(0x1u));  // 00488FAC mov byte ptr [eax], 0x01
loc_00488FAF:
    c.eax = R32(0x921D04u);  // 00488FAF mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x944u);  // 00488FB4 mov ecx, [eax+0x944]
    c.esi = c.esi + 1u;  // 00488FBA inc esi
    c.ebx = 0u;  // 00488FBB xor ebx, ebx
    c.edi = c.edi + 0x4u;  // 00488FBD add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00488FC0 lea edx, [esi-0x01]
    SetLow8(c.ebx, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00488FC5 setl bl
    c.ecx = c.ebx;  // 00488FC8 mov ecx, ebx
    if (c.ecx != 0) goto loc_00488F10;  // 00488FCC jnz 0x00488F10
loc_00488FD2:
    c.ecx = R32(c.eax + 0x9B4u);  // 00488FD2 mov ecx, [eax+0x9B4]
    c.edx = 0u;  // 00488FD8 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 00488FDC setnle dl
    c.ecx = c.edx;  // 00488FDF mov ecx, edx
    if (c.ecx == 0) goto loc_004890B6;  // 00488FE3 jz 0x004890B6
    c.edi = 0u;  // 00488FE9 xor edi, edi
    c.esi = 0x1u;  // 00488FEB mov esi, 0x01
loc_00488FF0:
    c.ebx = c.eax + 0x9ACu;  // 00488FF0 lea ebx, [eax+0x9AC]
    c.eax = R32(c.ebx + 0x8u);  // 00488FF6 mov eax, [ebx+0x08]
    c.ebp = c.esi - 0x1u;  // 00488FF9 lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 00488FFE jb 0x0048900C
        c.eax = c.esi + 0x3u;  // 00489000 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00489003 push eax
        Push(c, c.esi);  // 00489004 push esi
        c.ecx = c.ebx;  // 00489005 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0048900C);  // 00489007 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0048900C mov eax, [ebx]
    c.ecx = R32(c.eax + c.edi * 1);  // 0048900E mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 00489011 add eax, edi
    Push(c, c.ecx);  // 00489013 push ecx
    CallAt(c, R32(0x922214u), 0x0048901A);  // 00489014 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0048901A add esp, 0x04
    if (c.eax == 0) goto loc_00489093;  // 0048901F jz 0x00489093
    c.ebx = R32(0x921D04u);  // 00489025 mov ebx, [0x00921D04]
    c.eax = R32(c.ebx + 0x9B4u);  // 0048902B mov eax, [ebx+0x9B4]
    c.ebx = c.ebx + 0x9ACu;  // 00489031 add ebx, 0x9AC
    if (c.ebp >= c.eax) {  // 00489039 jb 0x00489047
        c.edx = c.esi + 0x3u;  // 0048903B lea edx, [esi+0x03]
        Push(c, c.edx);  // 0048903E push edx
        Push(c, c.esi);  // 0048903F push esi
        c.ecx = c.ebx;  // 00489040 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00489047);  // 00489042 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00489047 mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 00489049 add eax, edi
    c.eax = R32(c.eax);  // 0048904B mov eax, [eax]
    Push(c, c.eax);  // 0048904D push eax
    CallAt(c, R32(0x922210u), 0x00489054);  // 0048904E call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00489054 add esp, 0x04
    if (c.eax == 0) goto loc_00489093;  // 00489059 jz 0x00489093
    c.ebx = R32(0x921D04u);  // 0048905B mov ebx, [0x00921D04]
    c.eax = R32(c.ebx + 0x9B4u);  // 00489061 mov eax, [ebx+0x9B4]
    c.ebx = c.ebx + 0x9ACu;  // 00489067 add ebx, 0x9AC
    if (c.ebp >= c.eax) {  // 0048906F jb 0x0048907D
        c.eax = c.esi + 0x3u;  // 00489071 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00489074 push eax
        Push(c, c.esi);  // 00489075 push esi
        c.ecx = c.ebx;  // 00489076 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0048907D);  // 00489078 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0048907D mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 0048907F add eax, edi
    c.eax = R32(c.eax);  // 00489081 mov eax, [eax]
    Push(c, c.ecx);  // 00489083 push ecx
    c.ecx = c.esp;  // 00489084 mov ecx, esp
    W32(c.ecx, c.eax);  // 00489086 mov [ecx], eax
    CallAt(c, 0x0012EF10, 0x0048908D);  // 00489088 call 0x0012EF10
    c.esp = c.esp + 0x4u;  // 0048908D add esp, 0x04
    W8(c.eax, uint8_t(0x1u));  // 00489090 mov byte ptr [eax], 0x01
loc_00489093:
    c.eax = R32(0x921D04u);  // 00489093 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x9B4u);  // 00489098 mov ecx, [eax+0x9B4]
    c.esi = c.esi + 1u;  // 0048909E inc esi
    c.ebx = 0u;  // 0048909F xor ebx, ebx
    c.edi = c.edi + 0x4u;  // 004890A1 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 004890A4 lea edx, [esi-0x01]
    SetLow8(c.ebx, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 004890A9 setl bl
    c.ecx = c.ebx;  // 004890AC mov ecx, ebx
    if (c.ecx != 0) goto loc_00488FF0;  // 004890B0 jnz 0x00488FF0
loc_004890B6:
    c.eax = R32(c.esp + 0x38u);  // 004890B6 mov eax, [esp+0x38]
    ua = c.eax;
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 004890BC mov dword ptr [esp+0x4C], 0xFFFFFFFF
    if (ua != 0) {  // 004890C4 jz 0x004890CF
        Push(c, c.eax);  // 004890C6 push eax
        CallAt(c, 0x002F5E10, 0x004890CC);  // 004890C7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004890CC add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x44u);  // 004890CF mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 004890D3 pop edi
    c.esi = Pop(c);  // 004890D4 pop esi
    c.ebp = Pop(c);  // 004890D5 pop ebp
    W32(c.fs_base, c.ecx);  // 004890D6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004890DD pop ebx
    c.esp = c.esp + 0x40u;  // 004890DE add esp, 0x40
    return Ret(c);  // 004890E1 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004861C0) { decomp::BroLvl_oran_LookupThreadInfoByHash(ctx); }
DECOMP_FUNC(004885B0) { decomp::BroLvl_oran_Event7StrafePlanes(ctx); }
