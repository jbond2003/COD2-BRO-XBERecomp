// script / TROINA mission section, agent 2 round 25: troina level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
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

// BroLvl_troina_SetupFriendlyWaveActor (00662250): calls the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetInt_7b0, the script interface's ScrActor_SetInt_7b4, the script interface's ScrEnt_SetGroupname ("friendly_wave"), the script interface's GScr_SetGoalEntity, the script interface's Ent_SetSightFlags, the script interface's GScr_IsAlive (2 times); in an SEH frame, its script strings released
void BroLvl_troina_SetupFriendlyWaveActor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00662250 push 0xFFFFFFFF
    Push(c, 0x3589D8u);  // 00662252 push 0x3589D8
    c.eax = R32(c.fs_base);  // 00662257 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066225D push eax
    W32(c.fs_base, c.esp);  // 0066225E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00662265 sub esp, 0x08
    Push(c, c.esi);  // 00662268 push esi
    c.esi = R32(c.esp + 0x20u);  // 00662269 mov esi, [esp+0x20]
    Push(c, 0x42000000u);  // 0066226D push 0x42000000
    Push(c, c.esi);  // 00662272 push esi
    CallAt(c, R32(0x922DF4u), 0x00662279);  // 00662273 call [0x00922DF4]
    Push(c, 0xFFFFFFFEu);  // 00662279 push 0xFFFFFFFE
    Push(c, c.esi);  // 0066227B push esi
    CallAt(c, R32(0x922CA4u), 0x00662282);  // 0066227C call [0x00922CA4]
    Push(c, 0x2u);  // 00662282 push 0x02
    Push(c, c.esi);  // 00662284 push esi
    CallAt(c, R32(0x922CACu), 0x0066228B);  // 00662285 call [0x00922CAC]
    c.esp = c.esp + 0x18u;  // 0066228B add esp, 0x18
    Push(c, 0x81351Cu);  // 0066228E push 0x81351C
    c.ecx = c.esp + 0x8u;  // 00662293 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0066229C);  // 00662297 call 0x0011EB50
    Push(c, c.ecx);  // 0066229C push ecx
    c.eax = c.esp + 0x8u;  // 0066229D lea eax, [esp+0x08]
    c.ecx = c.esp;  // 006622A1 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 006622A3 mov [esp+0x0C], esp
    Push(c, c.eax);  // 006622A7 push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 006622A8 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D5E0, 0x006622B5);  // 006622B0 call 0x0011D5E0
    Push(c, c.esi);  // 006622B5 push esi
    CallAt(c, R32(0x922C1Cu), 0x006622BC);  // 006622B6 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 006622BC add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 006622BF lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006622C3 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006622D0);  // 006622CB call 0x0011D640
    c.ecx = R32(0x921F4Cu);  // 006622D0 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x8E8u);  // 006622D6 mov edx, [ecx+0x8E8]
    Push(c, c.edx);  // 006622DC push edx
    Push(c, c.esi);  // 006622DD push esi
    CallAt(c, R32(0x92268Cu), 0x006622E4);  // 006622DE call [0x0092268C]
    Push(c, 0x0u);  // 006622E4 push 0x00
    Push(c, 0x1u);  // 006622E6 push 0x01
    Push(c, 0x0u);  // 006622E8 push 0x00
    Push(c, c.esi);  // 006622EA push esi
    CallAt(c, R32(0x9223A0u), 0x006622F1);  // 006622EB call [0x009223A0]
    c.eax = R32(0x921F4Cu);  // 006622F1 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x900u);  // 006622F6 mov eax, [eax+0x900]
    Push(c, c.eax);  // 006622FC push eax
    CallAt(c, R32(0x922210u), 0x00662303);  // 006622FD call [0x00922210]
    c.esp = c.esp + 0x1Cu;  // 00662303 add esp, 0x1C
    if (c.eax == 0) {  // 00662308 jnz 0x00662326
        c.ecx = R32(0x921F4Cu);  // 0066230A mov ecx, [0x00921F4C]
        W32(c.ecx + 0x900u, c.esi);  // 00662310 mov [ecx+0x900], esi
        c.ecx = R32(c.esp + 0xCu);  // 00662316 mov ecx, [esp+0x0C]
        W32(c.fs_base, c.ecx);  // 0066231A mov fs:[0x00000000], ecx
        c.esi = Pop(c);  // 00662321 pop esi
        c.esp = c.esp + 0x14u;  // 00662322 add esp, 0x14
        return Ret(c);  // 00662325 ret
    }
    c.edx = R32(0x921F4Cu);  // 00662326 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8BCu);  // 0066232C mov eax, [edx+0x8BC]
    Push(c, c.eax);  // 00662332 push eax
    CallAt(c, R32(0x922210u), 0x00662339);  // 00662333 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00662339 add esp, 0x04
    if (c.eax != 0) goto loc_00662354;  // 0066233E jnz 0x00662354
    c.eax = R32(0x921F4Cu);  // 00662340 mov eax, [0x00921F4C]
    if (uint32_t(R8(c.eax + 0x8F0u)) != 0x1u) goto loc_00662354;  // 0066234C jnz 0x00662354
    W32(c.eax + 0x8BCu, c.esi);  // 0066234E mov [eax+0x8BC], esi
loc_00662354:
    c.ecx = R32(c.esp + 0xCu);  // 00662354 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 00662358 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0066235F pop esi
    c.esp = c.esp + 0x14u;  // 00662360 add esp, 0x14
    return Ret(c);  // 00662363 ret
}

// BroLvl_troina_ClearLevelState (00662370): the level object's (0x921F4C) bytes +0x964 and +0x89F and words +0x8C0 and +0x948 cleared
void BroLvl_troina_ClearLevelState(X86Context& c) {
    c.ecx = R32(0x921F4Cu);  // 00662370 mov ecx, [0x00921F4C]
    c.eax = 0u;  // 00662376 xor eax, eax
    W8(c.ecx + 0x964u, uint8_t((c.eax & 0xFF)));  // 00662378 mov byte ptr [ecx+0x964], al
    c.edx = R32(0x921F4Cu);  // 0066237E mov edx, [0x00921F4C]
    W8(c.edx + 0x89Fu, uint8_t((c.eax & 0xFF)));  // 00662384 mov byte ptr [edx+0x89F], al
    c.ecx = R32(0x921F4Cu);  // 0066238A mov ecx, [0x00921F4C]
    W32(c.ecx + 0x8C0u, c.eax);  // 00662390 mov [ecx+0x8C0], eax
    c.edx = R32(0x921F4Cu);  // 00662396 mov edx, [0x00921F4C]
    W32(c.edx + 0x948u, c.eax);  // 0066239C mov [edx+0x948], eax
    return Ret(c);  // 006623A2 ret
}

// BroLvl_troina_InitZones (006623B0): calls the script interface's GScr_FindZone ("Troina_zone01"), the script interface's GScr_FindZone ("Troina_zone01a"), the script interface's GScr_FindZone ("Troina_zone02"), the script interface's GScr_FindZone ("Troina_zone02a"), the script interface's GScr_FindZone ("Troina_zone02b"), the script interface's GScr_FindZone ("Troina_zone03"), the script interface's GScr_FindZone ("Troina_zone03a"), the script interface's GScr_FindZone ("Troina_zone03b"), the script interface's GScr_FindZone ("Troina_zone04"), the script interface's GScr_FindZone ("Troina_zone04a"), the script interface's GScr_FindZone ("Troina_zone05"), the script interface's GScr_FindZone ("Troina_zone05b"), the script interface's GScr_FindZone ("Troina_zone06"), the script interface's GScr_FindZone ("Troina_zone06a"), the script interface's GScr_FindZone ("Troina_zone06b"); sets the level object's byte +0x87D; in an SEH frame, its script strings released
void BroLvl_troina_InitZones(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006623B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006623B6 push 0xFFFFFFFF
    Push(c, 0x358A5Au);  // 006623B8 push 0x358A5A
    Push(c, c.eax);  // 006623BD push eax
    c.eax = R32(0x921F4Cu);  // 006623BE mov eax, [0x00921F4C]
    W32(c.fs_base, c.esp);  // 006623C3 mov fs:[0x00000000], esp
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x87Du)));  // 006623CA mov cl, byte ptr [eax+0x87D]
    c.esp = c.esp - 0x8u;  // 006623D0 sub esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 006623D5 jnz 0x0066277A
        Push(c, c.esi);  // 006623DB push esi
        Push(c, 0x81360Cu);  // 006623DC push 0x81360C
        c.ecx = c.esp + 0x8u;  // 006623E1 lea ecx, [esp+0x08]
        W8(c.eax + 0x87Du, uint8_t(0x1u));  // 006623E5 mov byte ptr [eax+0x87D], 0x01
        CallAt(c, 0x0011EB50, 0x006623F1);  // 006623EC call 0x0011EB50
        c.eax = c.esp + 0x4u;  // 006623F1 lea eax, [esp+0x04]
        Push(c, c.eax);  // 006623F5 push eax
        W32(c.esp + 0x18u, 0x0u);  // 006623F6 mov dword ptr [esp+0x18], 0x00
        CallAt(c, R32(0x922494u), 0x00662404);  // 006623FE call [0x00922494]
        c.ecx = R32(0x921F4Cu);  // 00662404 mov ecx, [0x00921F4C]
        W32(c.ecx + 0x8A0u, c.eax);  // 0066240A mov [ecx+0x8A0], eax
        c.esi = c.esi | 0xFFFFFFFFu;  // 00662410 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x4u;  // 00662413 add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 00662416 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 0066241A mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00662423);  // 0066241E call 0x0011D640
        Push(c, 0x8135FCu);  // 00662423 push 0x8135FC
        c.ecx = c.esp + 0x8u;  // 00662428 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00662431);  // 0066242C call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 00662431 lea edx, [esp+0x04]
        Push(c, c.edx);  // 00662435 push edx
        W32(c.esp + 0x18u, 0x1u);  // 00662436 mov dword ptr [esp+0x18], 0x01
        CallAt(c, R32(0x922494u), 0x00662444);  // 0066243E call [0x00922494]
        c.ecx = R32(0x921F4Cu);  // 00662444 mov ecx, [0x00921F4C]
        W32(c.ecx + 0x920u, c.eax);  // 0066244A mov [ecx+0x920], eax
        c.esp = c.esp + 0x4u;  // 00662450 add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 00662453 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 00662457 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00662460);  // 0066245B call 0x0011D640
        Push(c, 0x8135ECu);  // 00662460 push 0x8135EC
        c.ecx = c.esp + 0x8u;  // 00662465 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0066246E);  // 00662469 call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 0066246E lea edx, [esp+0x04]
        Push(c, c.edx);  // 00662472 push edx
        W32(c.esp + 0x18u, 0x2u);  // 00662473 mov dword ptr [esp+0x18], 0x02
        CallAt(c, R32(0x922494u), 0x00662481);  // 0066247B call [0x00922494]
        c.ecx = R32(0x921F4Cu);  // 00662481 mov ecx, [0x00921F4C]
        W32(c.ecx + 0x8E4u, c.eax);  // 00662487 mov [ecx+0x8E4], eax
        c.esp = c.esp + 0x4u;  // 0066248D add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 00662490 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 00662494 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x0066249D);  // 00662498 call 0x0011D640
        Push(c, 0x8135DCu);  // 0066249D push 0x8135DC
        c.ecx = c.esp + 0x8u;  // 006624A2 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006624AB);  // 006624A6 call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 006624AB lea edx, [esp+0x04]
        Push(c, c.edx);  // 006624AF push edx
        W32(c.esp + 0x18u, 0x3u);  // 006624B0 mov dword ptr [esp+0x18], 0x03
        CallAt(c, R32(0x922494u), 0x006624BE);  // 006624B8 call [0x00922494]
        c.ecx = R32(0x921F4Cu);  // 006624BE mov ecx, [0x00921F4C]
        W32(c.ecx + 0x90Cu, c.eax);  // 006624C4 mov [ecx+0x90C], eax
        c.esp = c.esp + 0x4u;  // 006624CA add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006624CD lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006624D1 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006624DA);  // 006624D5 call 0x0011D640
        Push(c, 0x8135CCu);  // 006624DA push 0x8135CC
        c.ecx = c.esp + 0x8u;  // 006624DF lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006624E8);  // 006624E3 call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 006624E8 lea edx, [esp+0x04]
        Push(c, c.edx);  // 006624EC push edx
        W32(c.esp + 0x18u, 0x4u);  // 006624ED mov dword ptr [esp+0x18], 0x04
        CallAt(c, R32(0x922494u), 0x006624FB);  // 006624F5 call [0x00922494]
        c.ecx = R32(0x921F4Cu);  // 006624FB mov ecx, [0x00921F4C]
        W32(c.ecx + 0x960u, c.eax);  // 00662501 mov [ecx+0x960], eax
        c.esp = c.esp + 0x4u;  // 00662507 add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 0066250A lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 0066250E mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00662517);  // 00662512 call 0x0011D640
        Push(c, 0x8135BCu);  // 00662517 push 0x8135BC
        c.ecx = c.esp + 0x8u;  // 0066251C lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00662525);  // 00662520 call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 00662525 lea edx, [esp+0x04]
        Push(c, c.edx);  // 00662529 push edx
        W32(c.esp + 0x18u, 0x5u);  // 0066252A mov dword ptr [esp+0x18], 0x05
        CallAt(c, R32(0x922494u), 0x00662538);  // 00662532 call [0x00922494]
        c.ecx = R32(0x921F4Cu);  // 00662538 mov ecx, [0x00921F4C]
        W32(c.ecx + 0x958u, c.eax);  // 0066253E mov [ecx+0x958], eax
        c.esp = c.esp + 0x4u;  // 00662544 add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 00662547 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 0066254B mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00662554);  // 0066254F call 0x0011D640
        Push(c, 0x8135ACu);  // 00662554 push 0x8135AC
        c.ecx = c.esp + 0x8u;  // 00662559 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00662562);  // 0066255D call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 00662562 lea edx, [esp+0x04]
        Push(c, c.edx);  // 00662566 push edx
        W32(c.esp + 0x18u, 0x6u);  // 00662567 mov dword ptr [esp+0x18], 0x06
        CallAt(c, R32(0x922494u), 0x00662575);  // 0066256F call [0x00922494]
        c.ecx = R32(0x921F4Cu);  // 00662575 mov ecx, [0x00921F4C]
        W32(c.ecx + 0x8C8u, c.eax);  // 0066257B mov [ecx+0x8C8], eax
        c.esp = c.esp + 0x4u;  // 00662581 add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 00662584 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 00662588 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00662591);  // 0066258C call 0x0011D640
        Push(c, 0x81359Cu);  // 00662591 push 0x81359C
        c.ecx = c.esp + 0x8u;  // 00662596 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0066259F);  // 0066259A call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 0066259F lea edx, [esp+0x04]
        Push(c, c.edx);  // 006625A3 push edx
        W32(c.esp + 0x18u, 0x7u);  // 006625A4 mov dword ptr [esp+0x18], 0x07
        CallAt(c, R32(0x922494u), 0x006625B2);  // 006625AC call [0x00922494]
        c.ecx = R32(0x921F4Cu);  // 006625B2 mov ecx, [0x00921F4C]
        W32(c.ecx + 0x8D4u, c.eax);  // 006625B8 mov [ecx+0x8D4], eax
        c.esp = c.esp + 0x4u;  // 006625BE add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006625C1 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006625C5 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006625CE);  // 006625C9 call 0x0011D640
        Push(c, 0x81358Cu);  // 006625CE push 0x81358C
        c.ecx = c.esp + 0x8u;  // 006625D3 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006625DC);  // 006625D7 call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 006625DC lea edx, [esp+0x04]
        Push(c, c.edx);  // 006625E0 push edx
        W32(c.esp + 0x18u, 0x8u);  // 006625E1 mov dword ptr [esp+0x18], 0x08
        CallAt(c, R32(0x922494u), 0x006625EF);  // 006625E9 call [0x00922494]
        c.ecx = R32(0x921F4Cu);  // 006625EF mov ecx, [0x00921F4C]
        W32(c.ecx + 0x878u, c.eax);  // 006625F5 mov [ecx+0x878], eax
        c.esp = c.esp + 0x4u;  // 006625FB add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006625FE lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 00662602 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x0066260B);  // 00662606 call 0x0011D640
        Push(c, 0x81357Cu);  // 0066260B push 0x81357C
        c.ecx = c.esp + 0x8u;  // 00662610 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00662619);  // 00662614 call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 00662619 lea edx, [esp+0x04]
        Push(c, c.edx);  // 0066261D push edx
        W32(c.esp + 0x18u, 0x9u);  // 0066261E mov dword ptr [esp+0x18], 0x09
        CallAt(c, R32(0x922494u), 0x0066262C);  // 00662626 call [0x00922494]
        c.ecx = R32(0x921F4Cu);  // 0066262C mov ecx, [0x00921F4C]
        W32(c.ecx + 0x84Cu, c.eax);  // 00662632 mov [ecx+0x84C], eax
        c.esp = c.esp + 0x4u;  // 00662638 add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 0066263B lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 0066263F mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00662648);  // 00662643 call 0x0011D640
        Push(c, 0x81356Cu);  // 00662648 push 0x81356C
        c.ecx = c.esp + 0x8u;  // 0066264D lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00662656);  // 00662651 call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 00662656 lea edx, [esp+0x04]
        Push(c, c.edx);  // 0066265A push edx
        W32(c.esp + 0x18u, 0xAu);  // 0066265B mov dword ptr [esp+0x18], 0x0A
        CallAt(c, R32(0x922494u), 0x00662669);  // 00662663 call [0x00922494]
        c.ecx = R32(0x921F4Cu);  // 00662669 mov ecx, [0x00921F4C]
        W32(c.ecx + 0x8ACu, c.eax);  // 0066266F mov [ecx+0x8AC], eax
        c.esp = c.esp + 0x4u;  // 00662675 add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 00662678 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 0066267C mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00662685);  // 00662680 call 0x0011D640
        Push(c, 0x81355Cu);  // 00662685 push 0x81355C
        c.ecx = c.esp + 0x8u;  // 0066268A lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00662693);  // 0066268E call 0x0011EB50
        W32(c.esp + 0x14u, 0xBu);  // 00662693 mov dword ptr [esp+0x14], 0x0B
        c.edx = c.esp + 0x4u;  // 0066269B lea edx, [esp+0x04]
        Push(c, c.edx);  // 0066269F push edx
        CallAt(c, R32(0x922494u), 0x006626A6);  // 006626A0 call [0x00922494]
        c.ecx = R32(0x921F4Cu);  // 006626A6 mov ecx, [0x00921F4C]
        W32(c.ecx + 0x88Cu, c.eax);  // 006626AC mov [ecx+0x88C], eax
        c.esp = c.esp + 0x4u;  // 006626B2 add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006626B5 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006626B9 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006626C2);  // 006626BD call 0x0011D640
        Push(c, 0x81354Cu);  // 006626C2 push 0x81354C
        c.ecx = c.esp + 0x8u;  // 006626C7 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006626D0);  // 006626CB call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 006626D0 lea edx, [esp+0x04]
        Push(c, c.edx);  // 006626D4 push edx
        W32(c.esp + 0x18u, 0xCu);  // 006626D5 mov dword ptr [esp+0x18], 0x0C
        CallAt(c, R32(0x922494u), 0x006626E3);  // 006626DD call [0x00922494]
        c.ecx = R32(0x921F4Cu);  // 006626E3 mov ecx, [0x00921F4C]
        W32(c.ecx + 0x8F4u, c.eax);  // 006626E9 mov [ecx+0x8F4], eax
        c.esp = c.esp + 0x4u;  // 006626EF add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 006626F2 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 006626F6 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x006626FF);  // 006626FA call 0x0011D640
        Push(c, 0x81353Cu);  // 006626FF push 0x81353C
        c.ecx = c.esp + 0x8u;  // 00662704 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0066270D);  // 00662708 call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 0066270D lea edx, [esp+0x04]
        Push(c, c.edx);  // 00662711 push edx
        W32(c.esp + 0x18u, 0xDu);  // 00662712 mov dword ptr [esp+0x18], 0x0D
        CallAt(c, R32(0x922494u), 0x00662720);  // 0066271A call [0x00922494]
        c.ecx = R32(0x921F4Cu);  // 00662720 mov ecx, [0x00921F4C]
        W32(c.ecx + 0x8ECu, c.eax);  // 00662726 mov [ecx+0x8EC], eax
        c.esp = c.esp + 0x4u;  // 0066272C add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 0066272F lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 00662733 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x0066273C);  // 00662737 call 0x0011D640
        Push(c, 0x81352Cu);  // 0066273C push 0x81352C
        c.ecx = c.esp + 0xCu;  // 00662741 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x0066274A);  // 00662745 call 0x0011EB50
        c.edx = c.esp + 0x8u;  // 0066274A lea edx, [esp+0x08]
        Push(c, c.edx);  // 0066274E push edx
        W32(c.esp + 0x18u, 0xEu);  // 0066274F mov dword ptr [esp+0x18], 0x0E
        CallAt(c, R32(0x922494u), 0x0066275D);  // 00662757 call [0x00922494]
        c.ecx = R32(0x921F4Cu);  // 0066275D mov ecx, [0x00921F4C]
        W32(c.ecx + 0x914u, c.eax);  // 00662763 mov [ecx+0x914], eax
        c.esp = c.esp + 0x4u;  // 00662769 add esp, 0x04
        c.ecx = c.esp + 0x8u;  // 0066276C lea ecx, [esp+0x08]
        W32(c.esp + 0x14u, c.esi);  // 00662770 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00662779);  // 00662774 call 0x0011D640
        c.esi = Pop(c);  // 00662779 pop esi
    }
    c.ecx = R32(c.esp + 0x8u);  // 0066277A mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0066277E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00662785 add esp, 0x14
    return Ret(c);  // 00662788 ret
}

// BroLvl_troina_HouseFires (00662810): calls the script interface's GScr_GetEntArray ("event1_bunker_fire"), the script interface's GScr_PlaySound ("fire_fuel_plume_xxlg_a"), the script interface's GScr_GetEntArray ("event1_house_fire1"), the script interface's GScr_PlaySound ("fire_fuel_plume_xlg_a"), the script interface's GScr_GetEntArray ("event2_house_fire1"), the script interface's GScr_PlaySound ("fire_fuel_plume_lg_a"), the script interface's GScr_GetEntArray ("event3_house_fire1"), the script interface's GScr_PlaySound ("fire_fuel_plume_lg_a"), the script interface's GScr_GetEntArray ("event3_house_fire2"), the script interface's GScr_PlaySound ("fire_fuel_plume_sm_a"), the script interface's GScr_GetEntArray ("event4_house_fire1"), the script interface's GScr_PlaySound ("fire_fuel_plume_xxsm_a"), the script interface's GScr_GetEntArray ("event4_house_fire2"), the script interface's GScr_PlaySound ("fire_fuel_plume_xxsm_a"); in an SEH frame, its script strings released
void BroLvl_troina_HouseFires(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00662810 push 0xFFFFFFFF
    Push(c, 0x358AE6u);  // 00662812 push 0x358AE6
    c.eax = R32(c.fs_base);  // 00662817 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066281D push eax
    W32(c.fs_base, c.esp);  // 0066281E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00662825 sub esp, 0x08
    Push(c, c.esi);  // 00662828 push esi
    Push(c, c.edi);  // 00662829 push edi
    Push(c, 0x813704u);  // 0066282A push 0x813704
    c.ecx = c.esp + 0xCu;  // 0066282F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00662838);  // 00662833 call 0x0011EB50
    Push(c, 0x0u);  // 00662838 push 0x00
    Push(c, 0x0u);  // 0066283A push 0x00
    Push(c, 0x0u);  // 0066283C push 0x00
    c.eax = c.esp + 0x14u;  // 0066283E lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00662842 push 0xD786B4C
    Push(c, c.eax);  // 00662847 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00662848 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00662856);  // 00662850 call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00662856 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00662859 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0066285C lea ecx, [esp+0x08]
    c.edi = c.eax;  // 00662860 mov edi, eax
    W32(c.esp + 0x18u, c.esi);  // 00662862 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x0066286B);  // 00662866 call 0x0011D640
    Push(c, 0x8136ECu);  // 0066286B push 0x8136EC
    c.ecx = c.esp + 0xCu;  // 00662870 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00662879);  // 00662874 call 0x0011EB50
    Push(c, 0x0u);  // 00662879 push 0x00
    Push(c, 0x0u);  // 0066287B push 0x00
    Push(c, 0x0u);  // 0066287D push 0x00
    c.ecx = c.esp + 0x14u;  // 0066287F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00662883 push ecx
    Push(c, c.edi);  // 00662884 push edi
    W32(c.esp + 0x2Cu, 0x1u);  // 00662885 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221DCu), 0x00662893);  // 0066288D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00662893 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00662896 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 0066289A mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006628A3);  // 0066289E call 0x0011D640
    Push(c, 0x8136D8u);  // 006628A3 push 0x8136D8
    c.ecx = c.esp + 0xCu;  // 006628A8 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006628B1);  // 006628AC call 0x0011EB50
    Push(c, 0x0u);  // 006628B1 push 0x00
    Push(c, 0x0u);  // 006628B3 push 0x00
    Push(c, 0x0u);  // 006628B5 push 0x00
    c.edx = c.esp + 0x14u;  // 006628B7 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 006628BB push 0xD786B4C
    Push(c, c.edx);  // 006628C0 push edx
    W32(c.esp + 0x2Cu, 0x2u);  // 006628C1 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221C4u), 0x006628CF);  // 006628C9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006628CF add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006628D2 lea ecx, [esp+0x08]
    c.edi = c.eax;  // 006628D6 mov edi, eax
    W32(c.esp + 0x18u, c.esi);  // 006628D8 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006628E1);  // 006628DC call 0x0011D640
    Push(c, 0x80B4B8u);  // 006628E1 push 0x80B4B8
    c.ecx = c.esp + 0xCu;  // 006628E6 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006628EF);  // 006628EA call 0x0011EB50
    Push(c, 0x0u);  // 006628EF push 0x00
    Push(c, 0x0u);  // 006628F1 push 0x00
    Push(c, 0x0u);  // 006628F3 push 0x00
    c.eax = c.esp + 0x14u;  // 006628F5 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006628F9 push eax
    Push(c, c.edi);  // 006628FA push edi
    W32(c.esp + 0x2Cu, 0x3u);  // 006628FB mov dword ptr [esp+0x2C], 0x03
    CallAt(c, R32(0x9221DCu), 0x00662909);  // 00662903 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00662909 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0066290C lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 00662910 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00662919);  // 00662914 call 0x0011D640
    Push(c, 0x8136C4u);  // 00662919 push 0x8136C4
    c.ecx = c.esp + 0xCu;  // 0066291E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00662927);  // 00662922 call 0x0011EB50
    Push(c, 0x0u);  // 00662927 push 0x00
    Push(c, 0x0u);  // 00662929 push 0x00
    Push(c, 0x0u);  // 0066292B push 0x00
    c.ecx = c.esp + 0x14u;  // 0066292D lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00662931 push 0xD786B4C
    Push(c, c.ecx);  // 00662936 push ecx
    W32(c.esp + 0x2Cu, 0x4u);  // 00662937 mov dword ptr [esp+0x2C], 0x04
    CallAt(c, R32(0x9221C4u), 0x00662945);  // 0066293F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00662945 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00662948 lea ecx, [esp+0x08]
    c.edi = c.eax;  // 0066294C mov edi, eax
    W32(c.esp + 0x18u, c.esi);  // 0066294E mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00662957);  // 00662952 call 0x0011D640
    Push(c, 0x8136ACu);  // 00662957 push 0x8136AC
    c.ecx = c.esp + 0xCu;  // 0066295C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00662965);  // 00662960 call 0x0011EB50
    Push(c, 0x0u);  // 00662965 push 0x00
    Push(c, 0x0u);  // 00662967 push 0x00
    Push(c, 0x0u);  // 00662969 push 0x00
    c.edx = c.esp + 0x14u;  // 0066296B lea edx, [esp+0x14]
    Push(c, c.edx);  // 0066296F push edx
    Push(c, c.edi);  // 00662970 push edi
    W32(c.esp + 0x2Cu, 0x5u);  // 00662971 mov dword ptr [esp+0x2C], 0x05
    CallAt(c, R32(0x9221DCu), 0x0066297F);  // 00662979 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0066297F add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00662982 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 00662986 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x0066298F);  // 0066298A call 0x0011D640
    Push(c, 0x813698u);  // 0066298F push 0x813698
    c.ecx = c.esp + 0xCu;  // 00662994 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0066299D);  // 00662998 call 0x0011EB50
    Push(c, 0x0u);  // 0066299D push 0x00
    Push(c, 0x0u);  // 0066299F push 0x00
    Push(c, 0x0u);  // 006629A1 push 0x00
    c.eax = c.esp + 0x14u;  // 006629A3 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 006629A7 push 0xD786B4C
    Push(c, c.eax);  // 006629AC push eax
    W32(c.esp + 0x2Cu, 0x6u);  // 006629AD mov dword ptr [esp+0x2C], 0x06
    CallAt(c, R32(0x9221C4u), 0x006629BB);  // 006629B5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006629BB add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006629BE lea ecx, [esp+0x08]
    c.edi = c.eax;  // 006629C2 mov edi, eax
    W32(c.esp + 0x18u, c.esi);  // 006629C4 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006629CD);  // 006629C8 call 0x0011D640
    Push(c, 0x8136ACu);  // 006629CD push 0x8136AC
    c.ecx = c.esp + 0xCu;  // 006629D2 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006629DB);  // 006629D6 call 0x0011EB50
    Push(c, 0x0u);  // 006629DB push 0x00
    Push(c, 0x0u);  // 006629DD push 0x00
    Push(c, 0x0u);  // 006629DF push 0x00
    c.ecx = c.esp + 0x14u;  // 006629E1 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006629E5 push ecx
    Push(c, c.edi);  // 006629E6 push edi
    W32(c.esp + 0x2Cu, 0x7u);  // 006629E7 mov dword ptr [esp+0x2C], 0x07
    CallAt(c, R32(0x9221DCu), 0x006629F5);  // 006629EF call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006629F5 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006629F8 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 006629FC mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00662A05);  // 00662A00 call 0x0011D640
    Push(c, 0x813684u);  // 00662A05 push 0x813684
    c.ecx = c.esp + 0xCu;  // 00662A0A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00662A13);  // 00662A0E call 0x0011EB50
    Push(c, 0x0u);  // 00662A13 push 0x00
    Push(c, 0x0u);  // 00662A15 push 0x00
    Push(c, 0x0u);  // 00662A17 push 0x00
    c.edx = c.esp + 0x14u;  // 00662A19 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00662A1D push 0xD786B4C
    Push(c, c.edx);  // 00662A22 push edx
    W32(c.esp + 0x2Cu, 0x8u);  // 00662A23 mov dword ptr [esp+0x2C], 0x08
    CallAt(c, R32(0x9221C4u), 0x00662A31);  // 00662A2B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00662A31 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00662A34 lea ecx, [esp+0x08]
    c.edi = c.eax;  // 00662A38 mov edi, eax
    W32(c.esp + 0x18u, c.esi);  // 00662A3A mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00662A43);  // 00662A3E call 0x0011D640
    Push(c, 0x81366Cu);  // 00662A43 push 0x81366C
    c.ecx = c.esp + 0xCu;  // 00662A48 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00662A51);  // 00662A4C call 0x0011EB50
    Push(c, 0x0u);  // 00662A51 push 0x00
    Push(c, 0x0u);  // 00662A53 push 0x00
    Push(c, 0x0u);  // 00662A55 push 0x00
    c.eax = c.esp + 0x14u;  // 00662A57 lea eax, [esp+0x14]
    W32(c.esp + 0x24u, 0x9u);  // 00662A5B mov dword ptr [esp+0x24], 0x09
    Push(c, c.eax);  // 00662A63 push eax
    Push(c, c.edi);  // 00662A64 push edi
    CallAt(c, R32(0x9221DCu), 0x00662A6B);  // 00662A65 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00662A6B add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00662A6E lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 00662A72 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00662A7B);  // 00662A76 call 0x0011D640
    Push(c, 0x813658u);  // 00662A7B push 0x813658
    c.ecx = c.esp + 0xCu;  // 00662A80 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00662A89);  // 00662A84 call 0x0011EB50
    Push(c, 0x0u);  // 00662A89 push 0x00
    Push(c, 0x0u);  // 00662A8B push 0x00
    Push(c, 0x0u);  // 00662A8D push 0x00
    c.ecx = c.esp + 0x14u;  // 00662A8F lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00662A93 push 0xD786B4C
    Push(c, c.ecx);  // 00662A98 push ecx
    W32(c.esp + 0x2Cu, 0xAu);  // 00662A99 mov dword ptr [esp+0x2C], 0x0A
    CallAt(c, R32(0x9221C4u), 0x00662AA7);  // 00662AA1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00662AA7 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00662AAA lea ecx, [esp+0x08]
    c.edi = c.eax;  // 00662AAE mov edi, eax
    W32(c.esp + 0x18u, c.esi);  // 00662AB0 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00662AB9);  // 00662AB4 call 0x0011D640
    Push(c, 0x813640u);  // 00662AB9 push 0x813640
    c.ecx = c.esp + 0xCu;  // 00662ABE lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00662AC7);  // 00662AC2 call 0x0011EB50
    Push(c, 0x0u);  // 00662AC7 push 0x00
    Push(c, 0x0u);  // 00662AC9 push 0x00
    Push(c, 0x0u);  // 00662ACB push 0x00
    c.edx = c.esp + 0x14u;  // 00662ACD lea edx, [esp+0x14]
    Push(c, c.edx);  // 00662AD1 push edx
    Push(c, c.edi);  // 00662AD2 push edi
    W32(c.esp + 0x2Cu, 0xBu);  // 00662AD3 mov dword ptr [esp+0x2C], 0x0B
    CallAt(c, R32(0x9221DCu), 0x00662AE1);  // 00662ADB call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00662AE1 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00662AE4 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 00662AE8 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00662AF1);  // 00662AEC call 0x0011D640
    Push(c, 0x81362Cu);  // 00662AF1 push 0x81362C
    c.ecx = c.esp + 0xCu;  // 00662AF6 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00662AFF);  // 00662AFA call 0x0011EB50
    Push(c, 0x0u);  // 00662AFF push 0x00
    Push(c, 0x0u);  // 00662B01 push 0x00
    Push(c, 0x0u);  // 00662B03 push 0x00
    c.eax = c.esp + 0x14u;  // 00662B05 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00662B09 push 0xD786B4C
    Push(c, c.eax);  // 00662B0E push eax
    W32(c.esp + 0x2Cu, 0xCu);  // 00662B0F mov dword ptr [esp+0x2C], 0x0C
    CallAt(c, R32(0x9221C4u), 0x00662B1D);  // 00662B17 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00662B1D add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00662B20 lea ecx, [esp+0x08]
    c.edi = c.eax;  // 00662B24 mov edi, eax
    W32(c.esp + 0x18u, c.esi);  // 00662B26 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00662B2F);  // 00662B2A call 0x0011D640
    Push(c, 0x813640u);  // 00662B2F push 0x813640
    c.ecx = c.esp + 0x10u;  // 00662B34 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00662B3D);  // 00662B38 call 0x0011EB50
    Push(c, 0x0u);  // 00662B3D push 0x00
    Push(c, 0x0u);  // 00662B3F push 0x00
    Push(c, 0x0u);  // 00662B41 push 0x00
    c.ecx = c.esp + 0x18u;  // 00662B43 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00662B47 push ecx
    Push(c, c.edi);  // 00662B48 push edi
    W32(c.esp + 0x2Cu, 0xDu);  // 00662B49 mov dword ptr [esp+0x2C], 0x0D
    CallAt(c, R32(0x9221DCu), 0x00662B57);  // 00662B51 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00662B57 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00662B5A lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.esi);  // 00662B5E mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00662B67);  // 00662B62 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00662B67 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 00662B6B pop edi
    c.esi = Pop(c);  // 00662B6C pop esi
    W32(c.fs_base, c.ecx);  // 00662B6D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00662B74 add esp, 0x14
    return Ret(c);  // 00662B77 ret
}

// BroLvl_troina_StartShermansPathB (00663D70): calls the script interface's GScr_GetVehicleNode ("targetname", "event1_shermans_path_b"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, the script interface's GScr_Vehicle_SetSpeed; sets the level object's byte +0x28; in an SEH frame, its script strings released
void BroLvl_troina_StartShermansPathB(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00663D70 push 0xFFFFFFFF
    Push(c, 0x358C00u);  // 00663D72 push 0x358C00
    c.eax = R32(c.fs_base);  // 00663D77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00663D7D push eax
    W32(c.fs_base, c.esp);  // 00663D7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00663D85 sub esp, 0x0C
    Push(c, c.esi);  // 00663D88 push esi
    Push(c, 0x82DDA8u);  // 00663D89 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 00663D8E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00663D97);  // 00663D92 call 0x0011EB50
    Push(c, 0x813898u);  // 00663D97 push 0x813898
    c.ecx = c.esp + 0x8u;  // 00663D9C lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, 0x0u);  // 00663DA0 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011EB50, 0x00663DAD);  // 00663DA8 call 0x0011EB50
    Push(c, 0x0u);  // 00663DAD push 0x00
    Push(c, 0x0u);  // 00663DAF push 0x00
    c.eax = c.esp + 0x10u;  // 00663DB1 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00663DB5 push eax
    c.ecx = c.esp + 0x10u;  // 00663DB6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00663DBA push ecx
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 00663DBB mov byte ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221D0u), 0x00663DC6);  // 00663DC0 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00663DC6 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00663DC9 lea ecx, [esp+0x04]
    W32(c.esp + 0xCu, c.eax);  // 00663DCD mov [esp+0x0C], eax
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 00663DD1 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x00663DDB);  // 00663DD6 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 00663DDB lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00663DDF mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00663DEC);  // 00663DE7 call 0x0011D640
    c.esi = R32(c.esp + 0x20u);  // 00663DEC mov esi, [esp+0x20]
    c.edx = c.esp + 0xCu;  // 00663DF0 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00663DF4 push edx
    Push(c, c.esi);  // 00663DF5 push esi
    CallAt(c, R32(0x92287Cu), 0x00663DFC);  // 00663DF6 call [0x0092287C]
    Push(c, c.esi);  // 00663DFC push esi
    CallAt(c, R32(0x922880u), 0x00663E03);  // 00663DFD call [0x00922880]
    Push(c, 0x41F00000u);  // 00663E03 push 0x41F00000
    Push(c, 0x40DCCCCDu);  // 00663E08 push 0x40DCCCCD
    Push(c, c.esi);  // 00663E0D push esi
    CallAt(c, R32(0x922890u), 0x00663E14);  // 00663E0E call [0x00922890]
    c.ecx = R32(c.esp + 0x28u);  // 00663E14 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 00663E18 add esp, 0x18
    c.esi = Pop(c);  // 00663E1B pop esi
    W32(c.fs_base, c.ecx);  // 00663E1C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 00663E23 add esp, 0x18
    return Ret(c);  // 00663E26 ret
}

// BroLvl_troina_SquadLod2Models (00664360): calls the script interface's GScr_SetModel ("c_kellysic1_lod2"), the script interface's GScr_SetModel ("c_brooksic1_lod2"), the script interface's GScr_SetModel ("c_hawksic1_lod2"), the script interface's GScr_SetModel ("c_vicsic1_lod2"), the script interface's GScr_FindZone ("Troina_LOD0_Characters"), the script interface's GameApi_SetFloat34AndBump; in an SEH frame, its script strings released
void BroLvl_troina_SquadLod2Models(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00664360 push 0xFFFFFFFF
    Push(c, 0x358CB8u);  // 00664362 push 0x358CB8
    c.eax = R32(c.fs_base);  // 00664367 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066436D push eax
    W32(c.fs_base, c.esp);  // 0066436E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00664375 sub esp, 0x08
    Push(c, c.esi);  // 00664378 push esi
    Push(c, 0x80D004u);  // 00664379 push 0x80D004
    c.ecx = c.esp + 0x8u;  // 0066437E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00664387);  // 00664382 call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 00664387 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x840u);  // 0066438C mov eax, [eax+0x840]
    Push(c, 0x0u);  // 00664392 push 0x00
    c.ecx = c.esp + 0x8u;  // 00664394 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00664398 push ecx
    Push(c, c.eax);  // 00664399 push eax
    W32(c.esp + 0x20u, 0x0u);  // 0066439A mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x922548u), 0x006643A8);  // 006643A2 call [0x00922548]
    c.esi = c.esi | 0xFFFFFFFFu;  // 006643A8 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 006643AB add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 006643AE lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 006643B2 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006643BB);  // 006643B6 call 0x0011D640
    Push(c, 0x80D018u);  // 006643BB push 0x80D018
    c.ecx = c.esp + 0x8u;  // 006643C0 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006643C9);  // 006643C4 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 006643C9 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x854u);  // 006643CF mov eax, [edx+0x854]
    Push(c, 0x0u);  // 006643D5 push 0x00
    c.ecx = c.esp + 0x8u;  // 006643D7 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006643DB push ecx
    Push(c, c.eax);  // 006643DC push eax
    W32(c.esp + 0x20u, 0x1u);  // 006643DD mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x922548u), 0x006643EB);  // 006643E5 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006643EB add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 006643EE lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 006643F2 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006643FB);  // 006643F6 call 0x0011D640
    Push(c, 0x80B9B4u);  // 006643FB push 0x80B9B4
    c.ecx = c.esp + 0x8u;  // 00664400 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00664409);  // 00664404 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 00664409 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 0066440F mov eax, [edx+0x8E8]
    Push(c, 0x0u);  // 00664415 push 0x00
    c.ecx = c.esp + 0x8u;  // 00664417 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0066441B push ecx
    Push(c, c.eax);  // 0066441C push eax
    W32(c.esp + 0x20u, 0x2u);  // 0066441D mov dword ptr [esp+0x20], 0x02
    CallAt(c, R32(0x922548u), 0x0066442B);  // 00664425 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0066442B add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 0066442E lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00664432 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0066443B);  // 00664436 call 0x0011D640
    Push(c, 0x80B910u);  // 0066443B push 0x80B910
    c.ecx = c.esp + 0x8u;  // 00664440 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00664449);  // 00664444 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 00664449 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x898u);  // 0066444F mov eax, [edx+0x898]
    Push(c, 0x0u);  // 00664455 push 0x00
    c.ecx = c.esp + 0x8u;  // 00664457 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0066445B push ecx
    Push(c, c.eax);  // 0066445C push eax
    W32(c.esp + 0x20u, 0x3u);  // 0066445D mov dword ptr [esp+0x20], 0x03
    CallAt(c, R32(0x922548u), 0x0066446B);  // 00664465 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0066446B add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 0066446E lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00664472 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0066447B);  // 00664476 call 0x0011D640
    Push(c, 0x8138FCu);  // 0066447B push 0x8138FC
    c.ecx = c.esp + 0xCu;  // 00664480 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00664489);  // 00664484 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 00664489 lea edx, [esp+0x08]
    Push(c, c.edx);  // 0066448D push edx
    W32(c.esp + 0x18u, 0x4u);  // 0066448E mov dword ptr [esp+0x18], 0x04
    CallAt(c, R32(0x922494u), 0x0066449C);  // 00664496 call [0x00922494]
    Push(c, 0xBF800000u);  // 0066449C push 0xBF800000
    Push(c, c.eax);  // 006644A1 push eax
    CallAt(c, R32(0x9224A4u), 0x006644A8);  // 006644A2 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 006644A8 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 006644AB lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.esi);  // 006644AF mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006644B8);  // 006644B3 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 006644B8 mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 006644BC pop esi
    W32(c.fs_base, c.ecx);  // 006644BD mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 006644C4 add esp, 0x14
    return Ret(c);  // 006644C7 ret
}

// BroLvl_troina_BazookaTrailFx (006647C0): calls the script interface's Scr_EndOn, the script interface's GScr_PlaySound ("trail_bazooka"); in an SEH frame, its script strings released
void BroLvl_troina_BazookaTrailFx(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006647C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006647C6 push 0xFFFFFFFF
    Push(c, 0x358CEEu);  // 006647C8 push 0x358CEE
    Push(c, c.eax);  // 006647CD push eax
    W32(c.fs_base, c.esp);  // 006647CE mov fs:[0x00000000], esp
    Push(c, c.esi);  // 006647D5 push esi
    c.esi = R32(c.esp + 0x14u);  // 006647D6 mov esi, [esp+0x14]
    Push(c, 0x2A63B2D6u);  // 006647DA push 0x2A63B2D6
    Push(c, c.esi);  // 006647DF push esi
    CallAt(c, R32(0x922188u), 0x006647E6);  // 006647E0 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 006647E6 add esp, 0x08
    Push(c, 0x7FA48Cu);  // 006647E9 push 0x7FA48C
    c.ecx = c.esp + 0x18u;  // 006647EE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006647F7);  // 006647F2 call 0x0011EB50
    Push(c, 0x0u);  // 006647F7 push 0x00
    Push(c, 0x0u);  // 006647F9 push 0x00
    Push(c, 0x0u);  // 006647FB push 0x00
    c.eax = c.esp + 0x20u;  // 006647FD lea eax, [esp+0x20]
    Push(c, c.eax);  // 00664801 push eax
    Push(c, c.esi);  // 00664802 push esi
    W32(c.esp + 0x20u, 0x0u);  // 00664803 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9221DCu), 0x00664811);  // 0066480B call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00664811 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00664814 lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00664818 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00664825);  // 00664820 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00664825 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00664829 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00664830 pop esi
    c.esp = c.esp + 0xCu;  // 00664831 add esp, 0x0C
    return Ret(c);  // 00664834 ret
}

// BroLvl_troina_BalconyGerman1 (00664840): calls the script interface's GScr_GetEntArray ("balcony_german_1"), the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetTargetname ("event2_axis_2_guy"), the script interface's ScrEnt_SetGroupname ("event2_axis_2"), the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetFloat_d4, the script interface's GScr_PlaySoundWithNotify ("SQD_DEN_SIT_15_ThirdFloor"); in an SEH frame, its script strings released
void BroLvl_troina_BalconyGerman1(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00664840 push 0xFFFFFFFF
    Push(c, 0x358D18u);  // 00664842 push 0x358D18
    c.eax = R32(c.fs_base);  // 00664847 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066484D push eax
    W32(c.fs_base, c.esp);  // 0066484E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00664855 sub esp, 0x0C
    Push(c, c.esi);  // 00664858 push esi
    Push(c, c.edi);  // 00664859 push edi
    Push(c, 0x813954u);  // 0066485A push 0x813954
    c.ecx = c.esp + 0xCu;  // 0066485F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00664868);  // 00664863 call 0x0011EB50
    Push(c, 0x0u);  // 00664868 push 0x00
    Push(c, 0x0u);  // 0066486A push 0x00
    Push(c, 0x0u);  // 0066486C push 0x00
    c.eax = c.esp + 0x14u;  // 0066486E lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00664872 push 0xD786B4C
    Push(c, c.eax);  // 00664877 push eax
    W32(c.esp + 0x30u, 0x0u);  // 00664878 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x00664886);  // 00664880 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00664886 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00664889 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0066488C lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00664890 mov esi, eax
    W32(c.esp + 0x1Cu, c.edi);  // 00664892 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0066489B);  // 00664896 call 0x0011D640
    Push(c, 0x0u);  // 0066489B push 0x00
    Push(c, c.esi);  // 0066489D push esi
    CallAt(c, R32(0x922520u), 0x006648A4);  // 0066489E call [0x00922520]
    c.esp = c.esp + 0x8u;  // 006648A4 add esp, 0x08
    Push(c, 0x813940u);  // 006648A7 push 0x813940
    c.ecx = c.esp + 0xCu;  // 006648AC lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 006648B0 mov esi, eax
    CallAt(c, 0x0011EB50, 0x006648B7);  // 006648B2 call 0x0011EB50
    Push(c, c.ecx);  // 006648B7 push ecx
    c.edx = c.esp + 0xCu;  // 006648B8 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 006648BC mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006648BE mov [esp+0x14], esp
    Push(c, c.edx);  // 006648C2 push edx
    W32(c.esp + 0x24u, 0x1u);  // 006648C3 mov dword ptr [esp+0x24], 0x01
    CallAt(c, 0x0011D5E0, 0x006648D0);  // 006648CB call 0x0011D5E0
    Push(c, c.esi);  // 006648D0 push esi
    CallAt(c, R32(0x922B54u), 0x006648D7);  // 006648D1 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 006648D7 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 006648DA lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.edi);  // 006648DE mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x006648E7);  // 006648E2 call 0x0011D640
    Push(c, 0x813930u);  // 006648E7 push 0x813930
    c.ecx = c.esp + 0xCu;  // 006648EC lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006648F5);  // 006648F0 call 0x0011EB50
    Push(c, c.ecx);  // 006648F5 push ecx
    c.eax = c.esp + 0xCu;  // 006648F6 lea eax, [esp+0x0C]
    c.ecx = c.esp;  // 006648FA mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006648FC mov [esp+0x14], esp
    Push(c, c.eax);  // 00664900 push eax
    W32(c.esp + 0x24u, 0x2u);  // 00664901 mov dword ptr [esp+0x24], 0x02
    CallAt(c, 0x0011D5E0, 0x0066490E);  // 00664909 call 0x0011D5E0
    Push(c, c.esi);  // 0066490E push esi
    CallAt(c, R32(0x922C1Cu), 0x00664915);  // 0066490F call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 00664915 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00664918 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.edi);  // 0066491C mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x00664925);  // 00664920 call 0x0011D640
    Push(c, 0x0u);  // 00664925 push 0x00
    Push(c, c.esi);  // 00664927 push esi
    CallAt(c, R32(0x922D24u), 0x0066492E);  // 00664928 call [0x00922D24]
    Push(c, 0x3F400000u);  // 0066492E push 0x3F400000
    Push(c, c.esi);  // 00664933 push esi
    CallAt(c, R32(0x922C5Cu), 0x0066493A);  // 00664934 call [0x00922C5C]
    c.esp = c.esp + 0x10u;  // 0066493A add esp, 0x10
    Push(c, 0x813914u);  // 0066493D push 0x813914
    c.ecx = c.esp + 0x10u;  // 00664942 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0066494B);  // 00664946 call 0x0011EB50
    c.ecx = R32(0x921F4Cu);  // 0066494B mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x898u);  // 00664951 mov eax, [ecx+0x898]
    Push(c, 0x0u);  // 00664957 push 0x00
    Push(c, 0x3A873F32u);  // 00664959 push 0x3A873F32
    c.edx = c.esp + 0x14u;  // 0066495E lea edx, [esp+0x14]
    Push(c, c.edx);  // 00664962 push edx
    Push(c, c.eax);  // 00664963 push eax
    W32(c.esp + 0x2Cu, 0x3u);  // 00664964 mov dword ptr [esp+0x2C], 0x03
    CallAt(c, R32(0x92220Cu), 0x00664972);  // 0066496C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00664972 add esp, 0x10
    W32(c.esp + 0x1Cu, c.edi);  // 00664975 mov [esp+0x1C], edi
    c.ecx = c.esp + 0xCu;  // 00664979 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D640, 0x00664982);  // 0066497D call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00664982 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 00664986 pop edi
    W32(c.fs_base, c.ecx);  // 00664987 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0066498E pop esi
    c.esp = c.esp + 0x18u;  // 0066498F add esp, 0x18
    return Ret(c);  // 00664992 ret
}

// BroLvl_troina_BalconyGerman2 (006649A0): calls the script interface's GScr_GetEntArray ("balcony_german_2"), the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetTargetname ("event2_axis_3_guy"), the script interface's ScrEnt_SetGroupname ("event2_axis_3"), the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetFloat_d4; in an SEH frame, its script strings released
void BroLvl_troina_BalconyGerman2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006649A0 push 0xFFFFFFFF
    Push(c, 0x358D3Au);  // 006649A2 push 0x358D3A
    c.eax = R32(c.fs_base);  // 006649A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006649AD push eax
    W32(c.fs_base, c.esp);  // 006649AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006649B5 sub esp, 0x0C
    Push(c, c.esi);  // 006649B8 push esi
    Push(c, 0x81398Cu);  // 006649B9 push 0x81398C
    c.ecx = c.esp + 0x8u;  // 006649BE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006649C7);  // 006649C2 call 0x0011EB50
    Push(c, 0x0u);  // 006649C7 push 0x00
    Push(c, 0x0u);  // 006649C9 push 0x00
    Push(c, 0x0u);  // 006649CB push 0x00
    c.eax = c.esp + 0x10u;  // 006649CD lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 006649D1 push 0xD786B4C
    Push(c, c.eax);  // 006649D6 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 006649D7 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x006649E5);  // 006649DF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006649E5 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 006649E8 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 006649EC mov esi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006649EE mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006649FB);  // 006649F6 call 0x0011D640
    Push(c, 0x0u);  // 006649FB push 0x00
    Push(c, c.esi);  // 006649FD push esi
    CallAt(c, R32(0x922520u), 0x00664A04);  // 006649FE call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00664A04 add esp, 0x08
    Push(c, 0x813978u);  // 00664A07 push 0x813978
    c.ecx = c.esp + 0x8u;  // 00664A0C lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00664A10 mov esi, eax
    CallAt(c, 0x0011EB50, 0x00664A17);  // 00664A12 call 0x0011EB50
    Push(c, c.ecx);  // 00664A17 push ecx
    c.edx = c.esp + 0x8u;  // 00664A18 lea edx, [esp+0x08]
    c.ecx = c.esp;  // 00664A1C mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00664A1E mov [esp+0x10], esp
    Push(c, c.edx);  // 00664A22 push edx
    W32(c.esp + 0x20u, 0x1u);  // 00664A23 mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D5E0, 0x00664A30);  // 00664A2B call 0x0011D5E0
    Push(c, c.esi);  // 00664A30 push esi
    CallAt(c, R32(0x922B54u), 0x00664A37);  // 00664A31 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00664A37 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00664A3A lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00664A3E mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00664A4B);  // 00664A46 call 0x0011D640
    Push(c, 0x813968u);  // 00664A4B push 0x813968
    c.ecx = c.esp + 0xCu;  // 00664A50 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00664A59);  // 00664A54 call 0x0011EB50
    Push(c, c.ecx);  // 00664A59 push ecx
    c.eax = c.esp + 0xCu;  // 00664A5A lea eax, [esp+0x0C]
    c.ecx = c.esp;  // 00664A5E mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00664A60 mov [esp+0x10], esp
    Push(c, c.eax);  // 00664A64 push eax
    W32(c.esp + 0x20u, 0x2u);  // 00664A65 mov dword ptr [esp+0x20], 0x02
    CallAt(c, 0x0011D5E0, 0x00664A72);  // 00664A6D call 0x0011D5E0
    Push(c, c.esi);  // 00664A72 push esi
    CallAt(c, R32(0x922C1Cu), 0x00664A79);  // 00664A73 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 00664A79 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00664A7C lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00664A80 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00664A8D);  // 00664A88 call 0x0011D640
    Push(c, 0x0u);  // 00664A8D push 0x00
    Push(c, c.esi);  // 00664A8F push esi
    CallAt(c, R32(0x922D24u), 0x00664A96);  // 00664A90 call [0x00922D24]
    Push(c, 0x3F400000u);  // 00664A96 push 0x3F400000
    Push(c, c.esi);  // 00664A9B push esi
    CallAt(c, R32(0x922C5Cu), 0x00664AA2);  // 00664A9C call [0x00922C5C]
    c.ecx = R32(c.esp + 0x20u);  // 00664AA2 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x10u;  // 00664AA6 add esp, 0x10
    W32(c.fs_base, c.ecx);  // 00664AA9 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00664AB0 pop esi
    c.esp = c.esp + 0x18u;  // 00664AB1 add esp, 0x18
    return Ret(c);  // 00664AB4 ret
}

// BroLvl_troina_Notify6F2CF251_Flag8F9 (00664AC0): calls a tail jump to the script interface's Scr_QueueNotify (notify hash 0x6F2CF251); sets the level object's byte +0x8F9
void BroLvl_troina_Notify6F2CF251_Flag8F9(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00664AC0 mov eax, [0x00921F4C]
    W8(c.eax + 0x8F9u, uint8_t(0x1u));  // 00664AC5 mov byte ptr [eax+0x8F9], 0x01
    c.ecx = R32(0x921F4Cu);  // 00664ACC mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x4u);  // 00664AD2 mov edx, [ecx+0x04]
    W32(c.esp + 0x8u, 0x6F2CF251u);  // 00664AD5 mov dword ptr [esp+0x08], 0x6F2CF251
    W32(c.esp + 0x4u, c.edx);  // 00664ADD mov [esp+0x04], edx
    return Jump(c, R32(0x9221A4u));  // 00664AE1 jmp [0x009221A4]
}

// BroLvl_troina_Notify6F2CF250_Flag8B0 (00664AF0): calls a tail jump to the script interface's Scr_QueueNotify (notify hash 0x6F2CF250); sets the level object's byte +0x8B0
void BroLvl_troina_Notify6F2CF250_Flag8B0(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00664AF0 mov eax, [0x00921F4C]
    W8(c.eax + 0x8B0u, uint8_t(0x1u));  // 00664AF5 mov byte ptr [eax+0x8B0], 0x01
    c.ecx = R32(0x921F4Cu);  // 00664AFC mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x4u);  // 00664B02 mov edx, [ecx+0x04]
    W32(c.esp + 0x8u, 0x6F2CF250u);  // 00664B05 mov dword ptr [esp+0x08], 0x6F2CF250
    W32(c.esp + 0x4u, c.edx);  // 00664B0D mov [esp+0x04], edx
    return Jump(c, R32(0x9221A4u));  // 00664B11 jmp [0x009221A4]
}

// BroLvl_troina_Notify35D5D3DC_Flag848 (00664B20): calls a tail jump to the script interface's Scr_QueueNotify (notify hash 0x35D5D3DC); sets the level object's byte +0x848
void BroLvl_troina_Notify35D5D3DC_Flag848(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00664B20 mov eax, [0x00921F4C]
    W8(c.eax + 0x848u, uint8_t(0x1u));  // 00664B25 mov byte ptr [eax+0x848], 0x01
    c.ecx = R32(0x921F4Cu);  // 00664B2C mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x4u);  // 00664B32 mov edx, [ecx+0x04]
    W32(c.esp + 0x8u, 0x35D5D3DCu);  // 00664B35 mov dword ptr [esp+0x08], 0x35D5D3DC
    W32(c.esp + 0x4u, c.edx);  // 00664B3D mov [esp+0x04], edx
    return Jump(c, R32(0x9221A4u));  // 00664B41 jmp [0x009221A4]
}

// BroLvl_troina_Notify6F2CF253_Flag8A4 (00664B50): calls a tail jump to the script interface's Scr_QueueNotify (notify hash 0x6F2CF253); sets the level object's byte +0x8A4
void BroLvl_troina_Notify6F2CF253_Flag8A4(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00664B50 mov eax, [0x00921F4C]
    W8(c.eax + 0x8A4u, uint8_t(0x1u));  // 00664B55 mov byte ptr [eax+0x8A4], 0x01
    c.ecx = R32(0x921F4Cu);  // 00664B5C mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x4u);  // 00664B62 mov edx, [ecx+0x04]
    W32(c.esp + 0x8u, 0x6F2CF253u);  // 00664B65 mov dword ptr [esp+0x08], 0x6F2CF253
    W32(c.esp + 0x4u, c.edx);  // 00664B6D mov [esp+0x04], edx
    return Jump(c, R32(0x9221A4u));  // 00664B71 jmp [0x009221A4]
}

// BroLvl_troina_Notify6F2CF252_Flag8F8 (00664B80): calls a tail jump to the script interface's Scr_QueueNotify (notify hash 0x6F2CF252); sets the level object's byte +0x8F8
void BroLvl_troina_Notify6F2CF252_Flag8F8(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00664B80 mov eax, [0x00921F4C]
    W8(c.eax + 0x8F8u, uint8_t(0x1u));  // 00664B85 mov byte ptr [eax+0x8F8], 0x01
    c.ecx = R32(0x921F4Cu);  // 00664B8C mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x4u);  // 00664B92 mov edx, [ecx+0x04]
    W32(c.esp + 0x8u, 0x6F2CF252u);  // 00664B95 mov dword ptr [esp+0x08], 0x6F2CF252
    W32(c.esp + 0x4u, c.edx);  // 00664B9D mov [esp+0x04], edx
    return Jump(c, R32(0x9221A4u));  // 00664BA1 jmp [0x009221A4]
}

// Bro_troina_e2__trig_balcony_german_1 (00664BB0): calls Scr_HashName ("troina_e2::trig_balcony_german_1"), the script interface's GScr_GetEntVar, BroLvl_troina_BalconyGerman1 (2 times)
void Bro_troina_e2__trig_balcony_german_1(X86Context& c) {
    Push(c, c.ecx);  // 00664BB0 push ecx
    c.eax = c.esp;  // 00664BB1 lea eax, [esp]
    Push(c, 0x8139A0u);  // 00664BB4 push 0x8139A0
    Push(c, c.eax);  // 00664BB9 push eax
    CallAt(c, 0x0011D890, 0x00664BBF);  // 00664BBA call 0x0011D890
    c.eax = R32(c.eax);  // 00664BBF mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 00664BC1 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 00664BC5 push eax
    Push(c, 0xE2A210CFu);  // 00664BC6 push 0xE2A210CF
    Push(c, c.ecx);  // 00664BCB push ecx
    CallAt(c, R32(0x9221C0u), 0x00664BD2);  // 00664BCC call [0x009221C0]
    c.eax = R32(0x921F4Cu);  // 00664BD2 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x14u;  // 00664BD7 add esp, 0x14
    if (c.eax != 0) {  // 00664BDC jz 0x00664BF2
        c.edx = R32(c.eax + 0x4u);  // 00664BDE mov edx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 00664BE1 add eax, 0x04
        Push(c, c.ecx);  // 00664BE4 push ecx
        c.ecx = c.esp;  // 00664BE5 mov ecx, esp
        W32(c.ecx, c.edx);  // 00664BE7 mov [ecx], edx
        CallAt(c, 0x00664840, 0x00664BEE);  // 00664BE9 call 0x00664840
        c.esp = c.esp + 0x8u;  // 00664BEE add esp, 0x08
        return Ret(c);  // 00664BF1 ret
    }
    c.eax = 0u;  // 00664BF2 xor eax, eax
    c.edx = R32(c.eax);  // 00664BF4 mov edx, [eax]
    Push(c, c.ecx);  // 00664BF6 push ecx
    c.ecx = c.esp;  // 00664BF7 mov ecx, esp
    W32(c.ecx, c.edx);  // 00664BF9 mov [ecx], edx
    CallAt(c, 0x00664840, 0x00664C00);  // 00664BFB call 0x00664840
    c.esp = c.esp + 0x8u;  // 00664C00 add esp, 0x08
    return Ret(c);  // 00664C03 ret
}

// BroLvl_troina_Event3SquadMg42s (00664CB0): calls the script interface's GScr_GetNode ("targetname", "event3_mg42_hawkins"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "event3_mg42_denley"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "event3_mg42_bloomfield"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "event3_mg42_kelly"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "event3_mg42_redshirt"), the script interface's GScr_IsAlive, the script interface's GScr_SetGoalPosFromNode; sets the level object's byte +0x30; in an SEH frame, its script strings released
void BroLvl_troina_Event3SquadMg42s(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00664CB0 push 0xFFFFFFFF
    Push(c, 0x358D94u);  // 00664CB2 push 0x358D94
    c.eax = R32(c.fs_base);  // 00664CB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00664CBD push eax
    W32(c.fs_base, c.esp);  // 00664CBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00664CC5 sub esp, 0x14
    Push(c, c.esi);  // 00664CC8 push esi
    Push(c, 0x82DDA8u);  // 00664CC9 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00664CCE lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, 0x0u);  // 00664CD2 mov dword ptr [esp+0x08], 0x00
    CallAt(c, 0x0011EB50, 0x00664CDF);  // 00664CDA call 0x0011EB50
    Push(c, 0x813A40u);  // 00664CDF push 0x813A40
    c.ecx = c.esp + 0xCu;  // 00664CE4 lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, 0x0u);  // 00664CE8 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x00664CF5);  // 00664CF0 call 0x0011EB50
    Push(c, 0x0u);  // 00664CF5 push 0x00
    Push(c, 0x0u);  // 00664CF7 push 0x00
    c.eax = c.esp + 0x14u;  // 00664CF9 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00664CFD push eax
    c.ecx = c.esp + 0x14u;  // 00664CFE lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00664D02 push ecx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00664D03 mov byte ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221CCu), 0x00664D0E);  // 00664D08 call [0x009221CC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00664D0E or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00664D11 add esp, 0x10
    if (c.eax == c.esi) {  // 00664D16 jnz 0x00664D1A
        c.eax = 0u;  // 00664D18 xor eax, eax
    }
    c.ecx = c.esp + 0x8u;  // 00664D1A lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, c.eax);  // 00664D1E mov [esp+0x04], eax
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 00664D22 mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x00664D2C);  // 00664D27 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00664D2C lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.esi);  // 00664D30 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x00664D39);  // 00664D34 call 0x0011D640
    c.eax = R32(c.esp + 0x4u);  // 00664D39 mov eax, [esp+0x04]
    if (c.eax == 0) goto loc_00664D60;  // 00664D3F jz 0x00664D60
    if (c.eax == c.esi) goto loc_00664D60;  // 00664D43 jz 0x00664D60
    c.edx = R32(0x921F4Cu);  // 00664D45 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 00664D4B mov eax, [edx+0x8E8]
    c.ecx = c.esp + 0x4u;  // 00664D51 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00664D55 push ecx
    Push(c, c.eax);  // 00664D56 push eax
    CallAt(c, R32(0x922688u), 0x00664D5D);  // 00664D57 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00664D5D add esp, 0x08
loc_00664D60:
    Push(c, c.ebx);  // 00664D60 push ebx
    Push(c, 0x82DDA8u);  // 00664D61 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00664D66 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00664D6F);  // 00664D6A call 0x0011EB50
    c.ebx = 0x2u;  // 00664D6F mov ebx, 0x02
    Push(c, 0x813A2Cu);  // 00664D74 push 0x813A2C
    c.ecx = c.esp + 0x14u;  // 00664D79 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.ebx);  // 00664D7D mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x00664D86);  // 00664D81 call 0x0011EB50
    Push(c, 0x0u);  // 00664D86 push 0x00
    Push(c, 0x0u);  // 00664D88 push 0x00
    c.edx = c.esp + 0x14u;  // 00664D8A lea edx, [esp+0x14]
    Push(c, c.edx);  // 00664D8E push edx
    c.eax = c.esp + 0x1Cu;  // 00664D8F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00664D93 push eax
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 00664D94 mov byte ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9221CCu), 0x00664D9F);  // 00664D99 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00664D9F add esp, 0x10
    if (c.eax == c.esi) {  // 00664DA4 jnz 0x00664DA8
        c.eax = 0u;  // 00664DA6 xor eax, eax
    }
    c.ecx = c.esp + 0x10u;  // 00664DA8 lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 00664DAC mov [esp+0x08], eax
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 00664DB0 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x00664DB9);  // 00664DB4 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00664DB9 lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.esi);  // 00664DBD mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00664DC6);  // 00664DC1 call 0x0011D640
    c.eax = R32(c.esp + 0x8u);  // 00664DC6 mov eax, [esp+0x08]
    if (c.eax == 0) goto loc_00664DED;  // 00664DCC jz 0x00664DED
    if (c.eax == c.esi) goto loc_00664DED;  // 00664DD0 jz 0x00664DED
    c.ecx = R32(0x921F4Cu);  // 00664DD2 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x898u);  // 00664DD8 mov eax, [ecx+0x898]
    c.edx = c.esp + 0x8u;  // 00664DDE lea edx, [esp+0x08]
    Push(c, c.edx);  // 00664DE2 push edx
    Push(c, c.eax);  // 00664DE3 push eax
    CallAt(c, R32(0x922688u), 0x00664DEA);  // 00664DE4 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00664DEA add esp, 0x08
loc_00664DED:
    Push(c, 0x82DDA8u);  // 00664DED push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00664DF2 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00664DFB);  // 00664DF6 call 0x0011EB50
    c.ebx = 0x4u;  // 00664DFB mov ebx, 0x04
    Push(c, 0x813A14u);  // 00664E00 push 0x813A14
    c.ecx = c.esp + 0x14u;  // 00664E05 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.ebx);  // 00664E09 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x00664E12);  // 00664E0D call 0x0011EB50
    Push(c, 0x0u);  // 00664E12 push 0x00
    Push(c, 0x0u);  // 00664E14 push 0x00
    c.eax = c.esp + 0x14u;  // 00664E16 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00664E1A push eax
    c.ecx = c.esp + 0x1Cu;  // 00664E1B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00664E1F push ecx
    W8(c.esp + 0x34u, uint8_t(0x5u));  // 00664E20 mov byte ptr [esp+0x34], 0x05
    CallAt(c, R32(0x9221CCu), 0x00664E2B);  // 00664E25 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00664E2B add esp, 0x10
    if (c.eax == c.esi) {  // 00664E30 jnz 0x00664E34
        c.eax = 0u;  // 00664E32 xor eax, eax
    }
    c.ecx = c.esp + 0x10u;  // 00664E34 lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 00664E38 mov [esp+0x08], eax
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 00664E3C mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x00664E45);  // 00664E40 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00664E45 lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.esi);  // 00664E49 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00664E52);  // 00664E4D call 0x0011D640
    c.eax = R32(c.esp + 0x8u);  // 00664E52 mov eax, [esp+0x08]
    if (c.eax == 0) goto loc_00664E79;  // 00664E58 jz 0x00664E79
    if (c.eax == c.esi) goto loc_00664E79;  // 00664E5C jz 0x00664E79
    c.edx = R32(0x921F4Cu);  // 00664E5E mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x854u);  // 00664E64 mov eax, [edx+0x854]
    c.ecx = c.esp + 0x8u;  // 00664E6A lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00664E6E push ecx
    Push(c, c.eax);  // 00664E6F push eax
    CallAt(c, R32(0x922688u), 0x00664E76);  // 00664E70 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00664E76 add esp, 0x08
loc_00664E79:
    Push(c, 0x82DDA8u);  // 00664E79 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00664E7E lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00664E87);  // 00664E82 call 0x0011EB50
    c.ebx = 0x6u;  // 00664E87 mov ebx, 0x06
    Push(c, 0x813A00u);  // 00664E8C push 0x813A00
    c.ecx = c.esp + 0x14u;  // 00664E91 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.ebx);  // 00664E95 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x00664E9E);  // 00664E99 call 0x0011EB50
    Push(c, 0x0u);  // 00664E9E push 0x00
    Push(c, 0x0u);  // 00664EA0 push 0x00
    c.edx = c.esp + 0x14u;  // 00664EA2 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00664EA6 push edx
    c.eax = c.esp + 0x1Cu;  // 00664EA7 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00664EAB push eax
    W8(c.esp + 0x34u, uint8_t(0x7u));  // 00664EAC mov byte ptr [esp+0x34], 0x07
    CallAt(c, R32(0x9221CCu), 0x00664EB7);  // 00664EB1 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00664EB7 add esp, 0x10
    if (c.eax == c.esi) {  // 00664EBC jnz 0x00664EC0
        c.eax = 0u;  // 00664EBE xor eax, eax
    }
    c.ecx = c.esp + 0x10u;  // 00664EC0 lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 00664EC4 mov [esp+0x08], eax
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 00664EC8 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x00664ED1);  // 00664ECC call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00664ED1 lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.esi);  // 00664ED5 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00664EDE);  // 00664ED9 call 0x0011D640
    c.eax = R32(c.esp + 0x8u);  // 00664EDE mov eax, [esp+0x08]
    if (c.eax == 0) goto loc_00664F05;  // 00664EE4 jz 0x00664F05
    if (c.eax == c.esi) goto loc_00664F05;  // 00664EE8 jz 0x00664F05
    c.ecx = R32(0x921F4Cu);  // 00664EEA mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x840u);  // 00664EF0 mov eax, [ecx+0x840]
    c.edx = c.esp + 0x8u;  // 00664EF6 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00664EFA push edx
    Push(c, c.eax);  // 00664EFB push eax
    CallAt(c, R32(0x922688u), 0x00664F02);  // 00664EFC call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00664F02 add esp, 0x08
loc_00664F05:
    Push(c, 0x82DDA8u);  // 00664F05 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00664F0A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00664F13);  // 00664F0E call 0x0011EB50
    c.ebx = 0x8u;  // 00664F13 mov ebx, 0x08
    Push(c, 0x8139E8u);  // 00664F18 push 0x8139E8
    c.ecx = c.esp + 0x18u;  // 00664F1D lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.ebx);  // 00664F21 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x00664F2A);  // 00664F25 call 0x0011EB50
    Push(c, 0x0u);  // 00664F2A push 0x00
    Push(c, 0x0u);  // 00664F2C push 0x00
    c.eax = c.esp + 0x20u;  // 00664F2E lea eax, [esp+0x20]
    Push(c, c.eax);  // 00664F32 push eax
    c.ecx = c.esp + 0x20u;  // 00664F33 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00664F37 push ecx
    W8(c.esp + 0x34u, uint8_t(0x9u));  // 00664F38 mov byte ptr [esp+0x34], 0x09
    CallAt(c, R32(0x9221CCu), 0x00664F43);  // 00664F3D call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00664F43 add esp, 0x10
    if (c.eax == c.esi) {  // 00664F48 jnz 0x00664F4C
        c.eax = 0u;  // 00664F4A xor eax, eax
    }
    c.ecx = c.esp + 0x14u;  // 00664F4C lea ecx, [esp+0x14]
    W32(c.esp + 0x8u, c.eax);  // 00664F50 mov [esp+0x08], eax
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 00664F54 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x00664F5D);  // 00664F58 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00664F5D lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, c.esi);  // 00664F61 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00664F6A);  // 00664F65 call 0x0011D640
    c.eax = R32(c.esp + 0x8u);  // 00664F6A mov eax, [esp+0x08]
    ua = c.eax;
    c.ebx = Pop(c);  // 00664F70 pop ebx
    if (ua == 0) goto loc_00664FAC;  // 00664F71 jz 0x00664FAC
    if (c.eax == c.esi) goto loc_00664FAC;  // 00664F75 jz 0x00664FAC
    c.edx = R32(0x921F4Cu);  // 00664F77 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x900u);  // 00664F7D mov eax, [edx+0x900]
    Push(c, c.eax);  // 00664F83 push eax
    CallAt(c, R32(0x922210u), 0x00664F8A);  // 00664F84 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00664F8A add esp, 0x04
    if (c.eax == 0) goto loc_00664FAC;  // 00664F8F jz 0x00664FAC
    c.ecx = R32(0x921F4Cu);  // 00664F91 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x900u);  // 00664F97 mov edx, [ecx+0x900]
    c.eax = c.esp + 0x4u;  // 00664F9D lea eax, [esp+0x04]
    Push(c, c.eax);  // 00664FA1 push eax
    Push(c, c.edx);  // 00664FA2 push edx
    CallAt(c, R32(0x922688u), 0x00664FA9);  // 00664FA3 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00664FA9 add esp, 0x08
loc_00664FAC:
    c.ecx = R32(c.esp + 0x18u);  // 00664FAC mov ecx, [esp+0x18]
    c.esi = Pop(c);  // 00664FB0 pop esi
    W32(c.fs_base, c.ecx);  // 00664FB1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 00664FB8 add esp, 0x20
    return Ret(c);  // 00664FBB ret
}

// BroLvl_troina_SetMgBurstTimesA (006650B0): calls ScrField_script_burst_max, ScrField_script_burst_min, ScrField_script_delay_max, ScrField_script_delay_min
void BroLvl_troina_SetMgBurstTimesA(X86Context& c) {
    Push(c, c.esi);  // 006650B0 push esi
    Push(c, c.ecx);  // 006650B1 push ecx
    c.ecx = R32(0x921F4Cu);  // 006650B2 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x968u);  // 006650B8 mov edx, [ecx+0x968]
    c.eax = c.esp;  // 006650BE mov eax, esp
    W32(c.eax, c.edx);  // 006650C0 mov [eax], edx
    CallAt(c, 0x00193310, 0x006650C7);  // 006650C2 call 0x00193310
    c.esi = R32(c.esp + 0x10u);  // 006650C7 mov esi, [esp+0x10]
    W32(c.eax, c.esi);  // 006650CB mov [eax], esi
    c.ecx = R32(0x921F4Cu);  // 006650CD mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x968u);  // 006650D3 mov edx, [ecx+0x968]
    c.eax = c.esp;  // 006650D9 mov eax, esp
    W32(c.eax, c.edx);  // 006650DB mov [eax], edx
    CallAt(c, 0x00194630, 0x006650E2);  // 006650DD call 0x00194630
    W32(c.eax, c.esi);  // 006650E2 mov [eax], esi
    c.ecx = R32(0x921F4Cu);  // 006650E4 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x968u);  // 006650EA mov edx, [ecx+0x968]
    c.eax = c.esp;  // 006650F0 mov eax, esp
    W32(c.eax, c.edx);  // 006650F2 mov [eax], edx
    CallAt(c, 0x0018FB10, 0x006650F9);  // 006650F4 call 0x0018FB10
    c.xmm[0] = X86Xmm{};  // 006650F9 xorps xmm0, xmm0
    W32(c.eax, c.xmm[0].u[0]);  // 006650FC movss [eax], xmm0
    c.ecx = R32(0x921F4Cu);  // 00665100 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x968u);  // 00665106 mov edx, [ecx+0x968]
    c.eax = c.esp;  // 0066510C mov eax, esp
    W32(c.eax, c.edx);  // 0066510E mov [eax], edx
    CallAt(c, 0x001904F0, 0x00665115);  // 00665110 call 0x001904F0
    c.xmm[0] = X86Xmm{};  // 00665115 xorps xmm0, xmm0
    c.esp = c.esp + 0x4u;  // 00665118 add esp, 0x04
    W32(c.eax, c.xmm[0].u[0]);  // 0066511B movss [eax], xmm0
    c.esi = Pop(c);  // 0066511F pop esi
    return Ret(c);  // 00665120 ret
}

// BroLvl_troina_SetMgBurstTimesB (00665130): calls ScrField_script_burst_max, ScrField_script_burst_min, ScrField_script_delay_max, ScrField_script_delay_min
void BroLvl_troina_SetMgBurstTimesB(X86Context& c) {
    Push(c, c.ecx);  // 00665130 push ecx
    c.ecx = R32(0x921F4Cu);  // 00665131 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x968u);  // 00665137 mov edx, [ecx+0x968]
    c.eax = c.esp;  // 0066513D mov eax, esp
    W32(c.eax, c.edx);  // 0066513F mov [eax], edx
    CallAt(c, 0x00193310, 0x00665146);  // 00665141 call 0x00193310
    c.xmm[0] = X86Xmm{};  // 00665146 xorps xmm0, xmm0
    W32(c.eax, c.xmm[0].u[0]);  // 00665149 movss [eax], xmm0
    c.ecx = R32(0x921F4Cu);  // 0066514D mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x968u);  // 00665153 mov edx, [ecx+0x968]
    c.eax = c.esp;  // 00665159 mov eax, esp
    W32(c.eax, c.edx);  // 0066515B mov [eax], edx
    CallAt(c, 0x00194630, 0x00665162);  // 0066515D call 0x00194630
    c.xmm[0] = X86Xmm{};  // 00665162 xorps xmm0, xmm0
    W32(c.eax, c.xmm[0].u[0]);  // 00665165 movss [eax], xmm0
    c.ecx = R32(0x921F4Cu);  // 00665169 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x968u);  // 0066516F mov edx, [ecx+0x968]
    c.eax = c.esp;  // 00665175 mov eax, esp
    W32(c.eax, c.edx);  // 00665177 mov [eax], edx
    CallAt(c, 0x0018FB10, 0x0066517E);  // 00665179 call 0x0018FB10
    LoadSS(c, 0, R32(0x83EB24u));  // 0066517E movss xmm0, dword ptr [0x0083EB24]
    W32(c.eax, c.xmm[0].u[0]);  // 00665186 movss [eax], xmm0
    c.ecx = R32(0x921F4Cu);  // 0066518A mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x968u);  // 00665190 mov edx, [ecx+0x968]
    c.eax = c.esp;  // 00665196 mov eax, esp
    W32(c.eax, c.edx);  // 00665198 mov [eax], edx
    CallAt(c, 0x001904F0, 0x0066519F);  // 0066519A call 0x001904F0
    LoadSS(c, 0, R32(0x83EB24u));  // 0066519F movss xmm0, dword ptr [0x0083EB24]
    c.esp = c.esp + 0x4u;  // 006651A7 add esp, 0x04
    W32(c.eax, c.xmm[0].u[0]);  // 006651AA movss [eax], xmm0
    return Ret(c);  // 006651AE ret
}

// BroLvl_troina_DestroyGermanRadio (00665540): calls the script interface's GScr_SetModel ("Radio_German_d"), the script interface's GScr_PlaySound ("Radio_Explode"); in an SEH frame, its script strings released
void BroLvl_troina_DestroyGermanRadio(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00665540 push 0xFFFFFFFF
    Push(c, 0x358DFCu);  // 00665542 push 0x358DFC
    c.eax = R32(c.fs_base);  // 00665547 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066554D push eax
    W32(c.fs_base, c.esp);  // 0066554E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00665555 sub esp, 0x08
    Push(c, c.esi);  // 00665558 push esi
    Push(c, 0x813A7Cu);  // 00665559 push 0x813A7C
    c.ecx = c.esp + 0x8u;  // 0066555E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00665567);  // 00665562 call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 00665567 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x960u);  // 0066556C mov eax, [eax+0x960]
    c.esi = R32(c.esp + 0x20u);  // 00665572 mov esi, [esp+0x20]
    Push(c, c.eax);  // 00665576 push eax
    c.ecx = c.esp + 0x8u;  // 00665577 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0066557B push ecx
    Push(c, c.esi);  // 0066557C push esi
    W32(c.esp + 0x20u, 0x0u);  // 0066557D mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x922548u), 0x0066558B);  // 00665585 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0066558B add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 0066558E lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00665592 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0066559F);  // 0066559A call 0x0011D640
    Push(c, 0x813A6Cu);  // 0066559F push 0x813A6C
    c.ecx = c.esp + 0xCu;  // 006655A4 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006655AD);  // 006655A8 call 0x0011EB50
    Push(c, 0x0u);  // 006655AD push 0x00
    Push(c, 0x0u);  // 006655AF push 0x00
    Push(c, 0x0u);  // 006655B1 push 0x00
    c.edx = c.esp + 0x14u;  // 006655B3 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006655B7 push edx
    Push(c, c.esi);  // 006655B8 push esi
    W32(c.esp + 0x28u, 0x1u);  // 006655B9 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221DCu), 0x006655C7);  // 006655C1 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006655C7 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006655CA lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006655CE mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006655DB);  // 006655D6 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 006655DB mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 006655DF pop esi
    W32(c.fs_base, c.ecx);  // 006655E0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 006655E7 add esp, 0x14
    return Ret(c);  // 006655EA ret
}

// BroLvl_troina_NotifyFEF5FC68 (006655F0): calls a tail jump to the script interface's Scr_QueueNotify (notify hash 0xFEF5FC68)
void BroLvl_troina_NotifyFEF5FC68(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 006655F0 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 006655F7 jz 0x006655FE
        c.eax = c.eax + 0x4u;  // 006655F9 add eax, 0x04
        goto loc_00665600;  // 006655FC jmp 0x00665600
    }
    c.eax = 0u;  // 006655FE xor eax, eax
loc_00665600:
    c.eax = R32(c.eax);  // 00665600 mov eax, [eax]
    W32(c.esp + 0x8u, 0xFEF5FC68u);  // 00665602 mov dword ptr [esp+0x08], 0xFEF5FC68
    W32(c.esp + 0x4u, c.eax);  // 0066560A mov [esp+0x04], eax
    return Jump(c, R32(0x9221A4u));  // 0066560E jmp [0x009221A4]
}

// BroLvl_troina_Notify173E5E95_Flag884 (006656B0): calls the script interface's Scr_QueueNotify (notify hash 0x173E5E95); sets the level object's byte +0x884
void BroLvl_troina_Notify173E5E95_Flag884(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 006656B0 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 006656B7 jz 0x006656BE
        c.eax = c.eax + 0x4u;  // 006656B9 add eax, 0x04
        goto loc_006656C0;  // 006656BC jmp 0x006656C0
    }
    c.eax = 0u;  // 006656BE xor eax, eax
loc_006656C0:
    c.eax = R32(c.eax);  // 006656C0 mov eax, [eax]
    Push(c, 0x173E5E95u);  // 006656C2 push 0x173E5E95
    Push(c, c.eax);  // 006656C7 push eax
    CallAt(c, R32(0x9221A4u), 0x006656CE);  // 006656C8 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 006656CE mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 006656D4 add esp, 0x08
    W8(c.ecx + 0x884u, uint8_t(0x1u));  // 006656D7 mov byte ptr [ecx+0x884], 0x01
    return Ret(c);  // 006656DE ret
}

// BroLvl_troina_NotifyE245CED5_Flag89D (00665710): calls the script interface's Scr_QueueNotify (notify hash 0xE245CED5); sets the level object's byte +0x89D
void BroLvl_troina_NotifyE245CED5_Flag89D(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00665710 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00665717 jz 0x0066571E
        c.eax = c.eax + 0x4u;  // 00665719 add eax, 0x04
        goto loc_00665720;  // 0066571C jmp 0x00665720
    }
    c.eax = 0u;  // 0066571E xor eax, eax
loc_00665720:
    c.eax = R32(c.eax);  // 00665720 mov eax, [eax]
    Push(c, 0xE245CED5u);  // 00665722 push 0xE245CED5
    Push(c, c.eax);  // 00665727 push eax
    CallAt(c, R32(0x9221A4u), 0x0066572E);  // 00665728 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 0066572E mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00665734 add esp, 0x08
    W8(c.ecx + 0x89Du, uint8_t(0x1u));  // 00665737 mov byte ptr [ecx+0x89D], 0x01
    return Ret(c);  // 0066573E ret
}

// BroLvl_troina_NotifyE245CED6_Flag8B4 (00665740): calls the script interface's Scr_QueueNotify (notify hash 0xE245CED6); sets the level object's byte +0x8B4
void BroLvl_troina_NotifyE245CED6_Flag8B4(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00665740 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00665747 jz 0x0066574E
        c.eax = c.eax + 0x4u;  // 00665749 add eax, 0x04
        goto loc_00665750;  // 0066574C jmp 0x00665750
    }
    c.eax = 0u;  // 0066574E xor eax, eax
loc_00665750:
    c.eax = R32(c.eax);  // 00665750 mov eax, [eax]
    Push(c, 0xE245CED6u);  // 00665752 push 0xE245CED6
    Push(c, c.eax);  // 00665757 push eax
    CallAt(c, R32(0x9221A4u), 0x0066575E);  // 00665758 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 0066575E mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00665764 add esp, 0x08
    W8(c.ecx + 0x8B4u, uint8_t(0x1u));  // 00665767 mov byte ptr [ecx+0x8B4], 0x01
    return Ret(c);  // 0066576E ret
}

// BroLvl_troina_Notify173B505B_Flag858 (00665770): calls the script interface's Scr_QueueNotify (notify hash 0x173B505B); sets the level object's byte +0x858
void BroLvl_troina_Notify173B505B_Flag858(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00665770 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00665777 jz 0x0066577E
        c.eax = c.eax + 0x4u;  // 00665779 add eax, 0x04
        goto loc_00665780;  // 0066577C jmp 0x00665780
    }
    c.eax = 0u;  // 0066577E xor eax, eax
loc_00665780:
    c.eax = R32(c.eax);  // 00665780 mov eax, [eax]
    Push(c, 0x173B505Bu);  // 00665782 push 0x173B505B
    Push(c, c.eax);  // 00665787 push eax
    CallAt(c, R32(0x9221A4u), 0x0066578E);  // 00665788 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 0066578E mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00665794 add esp, 0x08
    W8(c.ecx + 0x858u, uint8_t(0x1u));  // 00665797 mov byte ptr [ecx+0x858], 0x01
    return Ret(c);  // 0066579E ret
}

// BroLvl_troina_NotifyE245CED7_Flag910 (006657A0): calls the script interface's Scr_QueueNotify (notify hash 0xE245CED7); sets the level object's byte +0x910
void BroLvl_troina_NotifyE245CED7_Flag910(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 006657A0 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 006657A7 jz 0x006657AE
        c.eax = c.eax + 0x4u;  // 006657A9 add eax, 0x04
        goto loc_006657B0;  // 006657AC jmp 0x006657B0
    }
    c.eax = 0u;  // 006657AE xor eax, eax
loc_006657B0:
    c.eax = R32(c.eax);  // 006657B0 mov eax, [eax]
    Push(c, 0xE245CED7u);  // 006657B2 push 0xE245CED7
    Push(c, c.eax);  // 006657B7 push eax
    CallAt(c, R32(0x9221A4u), 0x006657BE);  // 006657B8 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 006657BE mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 006657C4 add esp, 0x08
    W8(c.ecx + 0x910u, uint8_t(0x1u));  // 006657C7 mov byte ptr [ecx+0x910], 0x01
    return Ret(c);  // 006657CE ret
}

// BroLvl_troina_NotifyE245CED0_Flag93C (006657D0): calls the script interface's Scr_QueueNotify (notify hash 0xE245CED0); sets the level object's byte +0x93C
void BroLvl_troina_NotifyE245CED0_Flag93C(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 006657D0 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 006657D7 jz 0x006657DE
        c.eax = c.eax + 0x4u;  // 006657D9 add eax, 0x04
        goto loc_006657E0;  // 006657DC jmp 0x006657E0
    }
    c.eax = 0u;  // 006657DE xor eax, eax
loc_006657E0:
    c.eax = R32(c.eax);  // 006657E0 mov eax, [eax]
    Push(c, 0xE245CED0u);  // 006657E2 push 0xE245CED0
    Push(c, c.eax);  // 006657E7 push eax
    CallAt(c, R32(0x9221A4u), 0x006657EE);  // 006657E8 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 006657EE mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 006657F4 add esp, 0x08
    W8(c.ecx + 0x93Cu, uint8_t(0x1u));  // 006657F7 mov byte ptr [ecx+0x93C], 0x01
    return Ret(c);  // 006657FE ret
}

// BroLvl_troina_NotifyE245CED1_Flag894 (00665800): calls the script interface's Scr_QueueNotify (notify hash 0xE245CED1); sets the level object's byte +0x894
void BroLvl_troina_NotifyE245CED1_Flag894(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00665800 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00665807 jz 0x0066580E
        c.eax = c.eax + 0x4u;  // 00665809 add eax, 0x04
        goto loc_00665810;  // 0066580C jmp 0x00665810
    }
    c.eax = 0u;  // 0066580E xor eax, eax
loc_00665810:
    c.eax = R32(c.eax);  // 00665810 mov eax, [eax]
    Push(c, 0xE245CED1u);  // 00665812 push 0xE245CED1
    Push(c, c.eax);  // 00665817 push eax
    CallAt(c, R32(0x9221A4u), 0x0066581E);  // 00665818 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 0066581E mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00665824 add esp, 0x08
    W8(c.ecx + 0x894u, uint8_t(0x1u));  // 00665827 mov byte ptr [ecx+0x894], 0x01
    return Ret(c);  // 0066582E ret
}

// BroLvl_troina_NotifyE245CED3_Flag925 (00665830): calls the script interface's Scr_QueueNotify (notify hash 0xE245CED3); sets the level object's byte +0x925
void BroLvl_troina_NotifyE245CED3_Flag925(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00665830 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00665837 jz 0x0066583E
        c.eax = c.eax + 0x4u;  // 00665839 add eax, 0x04
        goto loc_00665840;  // 0066583C jmp 0x00665840
    }
    c.eax = 0u;  // 0066583E xor eax, eax
loc_00665840:
    c.eax = R32(c.eax);  // 00665840 mov eax, [eax]
    Push(c, 0xE245CED3u);  // 00665842 push 0xE245CED3
    Push(c, c.eax);  // 00665847 push eax
    CallAt(c, R32(0x9221A4u), 0x0066584E);  // 00665848 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 0066584E mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00665854 add esp, 0x08
    W8(c.ecx + 0x925u, uint8_t(0x1u));  // 00665857 mov byte ptr [ecx+0x925], 0x01
    return Ret(c);  // 0066585E ret
}

// Bro_troina_e3__ev3_radio_damage (00665890): calls Scr_HashName ("troina_e3::ev3_radio_damage"), the script interface's GScr_GetEntVar, the script interface's GScr_GetEntArray ("day_860"), 0x665540; sets the level object's byte +0x87E; in an SEH frame, its script strings released
void Bro_troina_e3__ev3_radio_damage(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00665890 push 0xFFFFFFFF
    Push(c, 0x358E0Eu);  // 00665892 push 0x358E0E
    c.eax = R32(c.fs_base);  // 00665897 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066589D push eax
    W32(c.fs_base, c.esp);  // 0066589E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006658A5 sub esp, 0x08
    Push(c, c.esi);  // 006658A8 push esi
    c.eax = c.esp + 0x8u;  // 006658A9 lea eax, [esp+0x08]
    Push(c, 0x813A94u);  // 006658AD push 0x813A94
    Push(c, c.eax);  // 006658B2 push eax
    CallAt(c, 0x0011D890, 0x006658B8);  // 006658B3 call 0x0011D890
    c.eax = R32(c.eax);  // 006658B8 mov eax, [eax]
    c.ecx = R32(c.esp + 0x24u);  // 006658BA mov ecx, [esp+0x24]
    Push(c, c.eax);  // 006658BE push eax
    Push(c, 0xE2A210CFu);  // 006658BF push 0xE2A210CF
    Push(c, c.ecx);  // 006658C4 push ecx
    CallAt(c, R32(0x9221C0u), 0x006658CB);  // 006658C5 call [0x009221C0]
    c.edx = R32(0x921F4Cu);  // 006658CB mov edx, [0x00921F4C]
    c.esp = c.esp + 0x14u;  // 006658D1 add esp, 0x14
    Push(c, 0x813A8Cu);  // 006658D4 push 0x813A8C
    c.ecx = c.esp + 0x8u;  // 006658D9 lea ecx, [esp+0x08]
    W8(c.edx + 0x87Eu, uint8_t(0x1u));  // 006658DD mov byte ptr [edx+0x87E], 0x01
    CallAt(c, 0x0011EB50, 0x006658E9);  // 006658E4 call 0x0011EB50
    Push(c, 0x0u);  // 006658E9 push 0x00
    Push(c, 0x0u);  // 006658EB push 0x00
    Push(c, 0x0u);  // 006658ED push 0x00
    c.eax = c.esp + 0x10u;  // 006658EF lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 006658F3 push 0xD786B4C
    Push(c, c.eax);  // 006658F8 push eax
    W32(c.esp + 0x28u, 0x0u);  // 006658F9 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x00665907);  // 00665901 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00665907 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0066590A lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0066590E mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00665910 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0066591D);  // 00665918 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0066591D mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00665924 jz 0x0066592B
        c.ecx = c.eax + 0x4u;  // 00665926 lea ecx, [eax+0x04]
        goto loc_0066592D;  // 00665929 jmp 0x0066592D
    }
    c.ecx = 0u;  // 0066592B xor ecx, ecx
loc_0066592D:
    Push(c, c.ecx);  // 0066592D push ecx
    c.eax = c.esp;  // 0066592E mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00665930 mov [esp+0x0C], esp
    Push(c, c.ecx);  // 00665934 push ecx
    W32(c.eax, c.esi);  // 00665935 mov [eax], esi
    c.ecx = R32(c.ecx);  // 00665937 mov ecx, [ecx]
    c.eax = c.esp;  // 00665939 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0066593B mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0066593F mov [eax], ecx
    CallAt(c, 0x00665540, 0x00665946);  // 00665941 call 0x00665540
    c.ecx = R32(c.esp + 0x14u);  // 00665946 mov ecx, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 0066594A add esp, 0x08
    W32(c.fs_base, c.ecx);  // 0066594D mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00665954 pop esi
    c.esp = c.esp + 0x14u;  // 00665955 add esp, 0x14
    return Ret(c);  // 00665958 ret
}

// BroLvl_troina_NotifyA4B188FE_Flag93E (00665960): calls a tail jump to the script interface's Scr_QueueNotify (notify hash 0xA4B188FE); sets the level object's byte +0x93E
void BroLvl_troina_NotifyA4B188FE_Flag93E(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00665960 mov eax, [0x00921F4C]
    W8(c.eax + 0x93Eu, uint8_t(0x1u));  // 00665965 mov byte ptr [eax+0x93E], 0x01
    c.ecx = R32(0x921F4Cu);  // 0066596C mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x4u);  // 00665972 mov edx, [ecx+0x04]
    W32(c.esp + 0x8u, 0xA4B188FEu);  // 00665975 mov dword ptr [esp+0x08], 0xA4B188FE
    W32(c.esp + 0x4u, c.edx);  // 0066597D mov [esp+0x04], edx
    return Jump(c, R32(0x9221A4u));  // 00665981 jmp [0x009221A4]
}

// BroLvl_troina_Notify65920EAA_Flag909 (00666FC0): calls the script interface's Scr_QueueNotify (notify hash 0x65920EAA); sets the level object's byte +0x909
void BroLvl_troina_Notify65920EAA_Flag909(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00666FC0 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00666FC7 jz 0x00666FCE
        c.eax = c.eax + 0x4u;  // 00666FC9 add eax, 0x04
        goto loc_00666FD0;  // 00666FCC jmp 0x00666FD0
    }
    c.eax = 0u;  // 00666FCE xor eax, eax
loc_00666FD0:
    c.eax = R32(c.eax);  // 00666FD0 mov eax, [eax]
    Push(c, 0x65920EAAu);  // 00666FD2 push 0x65920EAA
    Push(c, c.eax);  // 00666FD7 push eax
    CallAt(c, R32(0x9221A4u), 0x00666FDE);  // 00666FD8 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 00666FDE mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00666FE4 add esp, 0x08
    W8(c.ecx + 0x909u, uint8_t(0x1u));  // 00666FE7 mov byte ptr [ecx+0x909], 0x01
    return Ret(c);  // 00666FEE ret
}

// BroLvl_troina_Notify80A30FB5_Flag904 (006670B0): calls the script interface's Scr_QueueNotify (notify hash 0x80A30FB5); sets the level object's byte +0x904
void BroLvl_troina_Notify80A30FB5_Flag904(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 006670B0 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 006670B7 jz 0x006670BE
        c.eax = c.eax + 0x4u;  // 006670B9 add eax, 0x04
        goto loc_006670C0;  // 006670BC jmp 0x006670C0
    }
    c.eax = 0u;  // 006670BE xor eax, eax
loc_006670C0:
    c.eax = R32(c.eax);  // 006670C0 mov eax, [eax]
    Push(c, 0x80A30FB5u);  // 006670C2 push 0x80A30FB5
    Push(c, c.eax);  // 006670C7 push eax
    CallAt(c, R32(0x9221A4u), 0x006670CE);  // 006670C8 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 006670CE mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 006670D4 add esp, 0x08
    W8(c.ecx + 0x904u, uint8_t(0x1u));  // 006670D7 mov byte ptr [ecx+0x904], 0x01
    return Ret(c);  // 006670DE ret
}

// BroLvl_troina_PlaySoundWithNotify_SQD_HAW_MVT_08_MoveMove (006673A0): calls the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_MVT_08_MoveMove"); in an SEH frame, its script strings released
void BroLvl_troina_PlaySoundWithNotify_SQD_HAW_MVT_08_MoveMove(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006673A0 push 0xFFFFFFFF
    Push(c, 0x358F72u);  // 006673A2 push 0x358F72
    c.eax = R32(c.fs_base);  // 006673A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006673AD push eax
    W32(c.fs_base, c.esp);  // 006673AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006673B5 push ecx
    Push(c, 0x80ADF8u);  // 006673B6 push 0x80ADF8
    c.ecx = c.esp + 0x4u;  // 006673BB lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x006673C4);  // 006673BF call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 006673C4 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x8E8u);  // 006673C9 mov eax, [eax+0x8E8]
    Push(c, 0x0u);  // 006673CF push 0x00
    Push(c, 0x3A873F32u);  // 006673D1 push 0x3A873F32
    c.ecx = c.esp + 0x8u;  // 006673D6 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006673DA push ecx
    Push(c, c.eax);  // 006673DB push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 006673DC mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x92220Cu), 0x006673EA);  // 006673E4 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006673EA add esp, 0x10
    c.ecx = c.esp;  // 006673ED lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006673F0 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006673FD);  // 006673F8 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 006673FD mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00667401 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00667408 add esp, 0x10
    return Ret(c);  // 0066740B ret
}

// BroLvl_troina_NotifyDDE343DE_Flag87F (00667410): calls the script interface's Scr_QueueNotify (notify hash 0xDDE343DE); sets the level object's byte +0x87F
void BroLvl_troina_NotifyDDE343DE_Flag87F(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00667410 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00667417 jz 0x0066741E
        c.eax = c.eax + 0x4u;  // 00667419 add eax, 0x04
        goto loc_00667420;  // 0066741C jmp 0x00667420
    }
    c.eax = 0u;  // 0066741E xor eax, eax
loc_00667420:
    c.eax = R32(c.eax);  // 00667420 mov eax, [eax]
    Push(c, 0xDDE343DEu);  // 00667422 push 0xDDE343DE
    Push(c, c.eax);  // 00667427 push eax
    CallAt(c, R32(0x9221A4u), 0x0066742E);  // 00667428 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 0066742E mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00667434 add esp, 0x08
    W8(c.ecx + 0x87Fu, uint8_t(0x1u));  // 00667437 mov byte ptr [ecx+0x87F], 0x01
    return Ret(c);  // 0066743E ret
}

// BroLvl_troina_NotifyDDE343DD_Flag906 (00667440): calls the script interface's Scr_QueueNotify (notify hash 0xDDE343DD); sets the level object's byte +0x906
void BroLvl_troina_NotifyDDE343DD_Flag906(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00667440 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00667447 jz 0x0066744E
        c.eax = c.eax + 0x4u;  // 00667449 add eax, 0x04
        goto loc_00667450;  // 0066744C jmp 0x00667450
    }
    c.eax = 0u;  // 0066744E xor eax, eax
loc_00667450:
    c.eax = R32(c.eax);  // 00667450 mov eax, [eax]
    Push(c, 0xDDE343DDu);  // 00667452 push 0xDDE343DD
    Push(c, c.eax);  // 00667457 push eax
    CallAt(c, R32(0x9221A4u), 0x0066745E);  // 00667458 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 0066745E mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00667464 add esp, 0x08
    W8(c.ecx + 0x906u, uint8_t(0x1u));  // 00667467 mov byte ptr [ecx+0x906], 0x01
    return Ret(c);  // 0066746E ret
}

// BroLvl_troina_NotifyDDE343DC_Flag94E (00667470): calls the script interface's Scr_QueueNotify (notify hash 0xDDE343DC); sets the level object's byte +0x94E
void BroLvl_troina_NotifyDDE343DC_Flag94E(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00667470 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00667477 jz 0x0066747E
        c.eax = c.eax + 0x4u;  // 00667479 add eax, 0x04
        goto loc_00667480;  // 0066747C jmp 0x00667480
    }
    c.eax = 0u;  // 0066747E xor eax, eax
loc_00667480:
    c.eax = R32(c.eax);  // 00667480 mov eax, [eax]
    Push(c, 0xDDE343DCu);  // 00667482 push 0xDDE343DC
    Push(c, c.eax);  // 00667487 push eax
    CallAt(c, R32(0x9221A4u), 0x0066748E);  // 00667488 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 0066748E mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00667494 add esp, 0x08
    W8(c.ecx + 0x94Eu, uint8_t(0x1u));  // 00667497 mov byte ptr [ecx+0x94E], 0x01
    return Ret(c);  // 0066749E ret
}

// BroLvl_troina_NotifyDDE343DB_Flag876 (006674A0): calls the script interface's Scr_QueueNotify (notify hash 0xDDE343DB); sets the level object's byte +0x876
void BroLvl_troina_NotifyDDE343DB_Flag876(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 006674A0 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 006674A7 jz 0x006674AE
        c.eax = c.eax + 0x4u;  // 006674A9 add eax, 0x04
        goto loc_006674B0;  // 006674AC jmp 0x006674B0
    }
    c.eax = 0u;  // 006674AE xor eax, eax
loc_006674B0:
    c.eax = R32(c.eax);  // 006674B0 mov eax, [eax]
    Push(c, 0xDDE343DBu);  // 006674B2 push 0xDDE343DB
    Push(c, c.eax);  // 006674B7 push eax
    CallAt(c, R32(0x9221A4u), 0x006674BE);  // 006674B8 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 006674BE mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 006674C4 add esp, 0x08
    W8(c.ecx + 0x876u, uint8_t(0x1u));  // 006674C7 mov byte ptr [ecx+0x876], 0x01
    return Ret(c);  // 006674CE ret
}

// BroLvl_troina_NotifyCF2DF61C_Flag8B2 (006674D0): calls the script interface's Scr_QueueNotify (notify hash 0xCF2DF61C); sets the level object's byte +0x8B2
void BroLvl_troina_NotifyCF2DF61C_Flag8B2(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 006674D0 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 006674D7 jz 0x006674DE
        c.eax = c.eax + 0x4u;  // 006674D9 add eax, 0x04
        goto loc_006674E0;  // 006674DC jmp 0x006674E0
    }
    c.eax = 0u;  // 006674DE xor eax, eax
loc_006674E0:
    c.eax = R32(c.eax);  // 006674E0 mov eax, [eax]
    Push(c, 0xCF2DF61Cu);  // 006674E2 push 0xCF2DF61C
    Push(c, c.eax);  // 006674E7 push eax
    CallAt(c, R32(0x9221A4u), 0x006674EE);  // 006674E8 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 006674EE mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 006674F4 add esp, 0x08
    W8(c.ecx + 0x8B2u, uint8_t(0x1u));  // 006674F7 mov byte ptr [ecx+0x8B2], 0x01
    return Ret(c);  // 006674FE ret
}

// BroLvl_troina_NotifyCB42FB7E_Flag912 (00667500): calls the script interface's Scr_QueueNotify (notify hash 0xCB42FB7E); sets the level object's byte +0x912
void BroLvl_troina_NotifyCB42FB7E_Flag912(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00667500 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00667507 jz 0x0066750E
        c.eax = c.eax + 0x4u;  // 00667509 add eax, 0x04
        goto loc_00667510;  // 0066750C jmp 0x00667510
    }
    c.eax = 0u;  // 0066750E xor eax, eax
loc_00667510:
    c.eax = R32(c.eax);  // 00667510 mov eax, [eax]
    Push(c, 0xCB42FB7Eu);  // 00667512 push 0xCB42FB7E
    Push(c, c.eax);  // 00667517 push eax
    CallAt(c, R32(0x9221A4u), 0x0066751E);  // 00667518 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 0066751E mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00667524 add esp, 0x08
    W8(c.ecx + 0x912u, uint8_t(0x1u));  // 00667527 mov byte ptr [ecx+0x912], 0x01
    return Ret(c);  // 0066752E ret
}

// BroLvl_troina_NotifyCF2DF61F_Flag907 (00667530): calls the script interface's Scr_QueueNotify (notify hash 0xCF2DF61F); sets the level object's byte +0x907
void BroLvl_troina_NotifyCF2DF61F_Flag907(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00667530 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00667537 jz 0x0066753E
        c.eax = c.eax + 0x4u;  // 00667539 add eax, 0x04
        goto loc_00667540;  // 0066753C jmp 0x00667540
    }
    c.eax = 0u;  // 0066753E xor eax, eax
loc_00667540:
    c.eax = R32(c.eax);  // 00667540 mov eax, [eax]
    Push(c, 0xCF2DF61Fu);  // 00667542 push 0xCF2DF61F
    Push(c, c.eax);  // 00667547 push eax
    CallAt(c, R32(0x9221A4u), 0x0066754E);  // 00667548 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 0066754E mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00667554 add esp, 0x08
    W8(c.ecx + 0x907u, uint8_t(0x1u));  // 00667557 mov byte ptr [ecx+0x907], 0x01
    return Ret(c);  // 0066755E ret
}

// BroLvl_troina_NotifyDD60B77B_Flag942 (00667560): calls the script interface's Scr_QueueNotify (notify hash 0xDD60B77B); sets the level object's byte +0x942
void BroLvl_troina_NotifyDD60B77B_Flag942(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00667560 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00667567 jz 0x0066756E
        c.eax = c.eax + 0x4u;  // 00667569 add eax, 0x04
        goto loc_00667570;  // 0066756C jmp 0x00667570
    }
    c.eax = 0u;  // 0066756E xor eax, eax
loc_00667570:
    c.eax = R32(c.eax);  // 00667570 mov eax, [eax]
    Push(c, 0xDD60B77Bu);  // 00667572 push 0xDD60B77B
    Push(c, c.eax);  // 00667577 push eax
    CallAt(c, R32(0x9221A4u), 0x0066757E);  // 00667578 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 0066757E mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00667584 add esp, 0x08
    W8(c.ecx + 0x942u, uint8_t(0x1u));  // 00667587 mov byte ptr [ecx+0x942], 0x01
    return Ret(c);  // 0066758E ret
}

// BroLvl_troina_Notify8B8A4B93_Flag8F1 (00667590): calls the script interface's Scr_QueueNotify (notify hash 0x8B8A4B93); sets the level object's byte +0x8F1
void BroLvl_troina_Notify8B8A4B93_Flag8F1(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00667590 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00667597 jz 0x0066759E
        c.eax = c.eax + 0x4u;  // 00667599 add eax, 0x04
        goto loc_006675A0;  // 0066759C jmp 0x006675A0
    }
    c.eax = 0u;  // 0066759E xor eax, eax
loc_006675A0:
    c.eax = R32(c.eax);  // 006675A0 mov eax, [eax]
    Push(c, 0x8B8A4B93u);  // 006675A2 push 0x8B8A4B93
    Push(c, c.eax);  // 006675A7 push eax
    CallAt(c, R32(0x9221A4u), 0x006675AE);  // 006675A8 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 006675AE mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 006675B4 add esp, 0x08
    W8(c.ecx + 0x8F1u, uint8_t(0x1u));  // 006675B7 mov byte ptr [ecx+0x8F1], 0x01
    return Ret(c);  // 006675BE ret
}

// BroLvl_troina_Notify82388976_Flag8B3 (006675C0): calls the script interface's Scr_QueueNotify (notify hash 0x82388976); sets the level object's byte +0x8B3
void BroLvl_troina_Notify82388976_Flag8B3(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 006675C0 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 006675C7 jz 0x006675CE
        c.eax = c.eax + 0x4u;  // 006675C9 add eax, 0x04
        goto loc_006675D0;  // 006675CC jmp 0x006675D0
    }
    c.eax = 0u;  // 006675CE xor eax, eax
loc_006675D0:
    c.eax = R32(c.eax);  // 006675D0 mov eax, [eax]
    Push(c, 0x82388976u);  // 006675D2 push 0x82388976
    Push(c, c.eax);  // 006675D7 push eax
    CallAt(c, R32(0x9221A4u), 0x006675DE);  // 006675D8 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 006675DE mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 006675E4 add esp, 0x08
    W8(c.ecx + 0x8B3u, uint8_t(0x1u));  // 006675E7 mov byte ptr [ecx+0x8B3], 0x01
    return Ret(c);  // 006675EE ret
}

// BroLvl_troina_Notify1FDD6F2A_Flag886 (006675F0): calls the script interface's Scr_QueueNotify (notify hash 0x1FDD6F2A); sets the level object's byte +0x886
void BroLvl_troina_Notify1FDD6F2A_Flag886(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 006675F0 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 006675F7 jz 0x006675FE
        c.eax = c.eax + 0x4u;  // 006675F9 add eax, 0x04
        goto loc_00667600;  // 006675FC jmp 0x00667600
    }
    c.eax = 0u;  // 006675FE xor eax, eax
loc_00667600:
    c.eax = R32(c.eax);  // 00667600 mov eax, [eax]
    Push(c, 0x1FDD6F2Au);  // 00667602 push 0x1FDD6F2A
    Push(c, c.eax);  // 00667607 push eax
    CallAt(c, R32(0x9221A4u), 0x0066760E);  // 00667608 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 0066760E mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00667614 add esp, 0x08
    W8(c.ecx + 0x886u, uint8_t(0x1u));  // 00667617 mov byte ptr [ecx+0x886], 0x01
    return Ret(c);  // 0066761E ret
}

// BroLvl_troina_NotifyFDEB6703 (00667620): calls the script interface's Scr_QueueNotify, a tail jump to the script interface's Scr_QueueNotify (notify hashes 0xFDEB6703, 0xD046AA82)
void BroLvl_troina_NotifyFDEB6703(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00667620 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00667627 jz 0x0066762E
        c.eax = c.eax + 0x4u;  // 00667629 add eax, 0x04
        goto loc_00667630;  // 0066762C jmp 0x00667630
    }
    c.eax = 0u;  // 0066762E xor eax, eax
loc_00667630:
    c.eax = R32(c.eax);  // 00667630 mov eax, [eax]
    Push(c, 0xFDEB6703u);  // 00667632 push 0xFDEB6703
    Push(c, c.eax);  // 00667637 push eax
    CallAt(c, R32(0x9221A4u), 0x0066763E);  // 00667638 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 0066763E mov ecx, [0x00921F4C]
    SetLow8(c.eax, 0x1u);  // 00667644 mov al, 0x01
    W8(c.ecx + 0x8B7u, uint8_t((c.eax & 0xFF)));  // 00667646 mov byte ptr [ecx+0x8B7], al
    c.edx = R32(0x921F4Cu);  // 0066764C mov edx, [0x00921F4C]
    W8(c.edx + 0x874u, uint8_t((c.eax & 0xFF)));  // 00667652 mov byte ptr [edx+0x874], al
    c.eax = R32(0x921F4Cu);  // 00667658 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x4u);  // 0066765D mov ecx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 00667660 add esp, 0x08
    W32(c.esp + 0x8u, 0xD046AA82u);  // 00667663 mov dword ptr [esp+0x08], 0xD046AA82
    W32(c.esp + 0x4u, c.ecx);  // 0066766B mov [esp+0x04], ecx
    return Jump(c, R32(0x9221A4u));  // 0066766F jmp [0x009221A4]
}

// BroLvl_troina_Notify50D1E13A_Flag861 (00668210): calls the script interface's Scr_QueueNotify (notify hash 0x50D1E13A); sets the level object's byte +0x861
void BroLvl_troina_Notify50D1E13A_Flag861(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00668210 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00668217 jz 0x0066821E
        c.eax = c.eax + 0x4u;  // 00668219 add eax, 0x04
        goto loc_00668220;  // 0066821C jmp 0x00668220
    }
    c.eax = 0u;  // 0066821E xor eax, eax
loc_00668220:
    c.eax = R32(c.eax);  // 00668220 mov eax, [eax]
    Push(c, 0x50D1E13Au);  // 00668222 push 0x50D1E13A
    Push(c, c.eax);  // 00668227 push eax
    CallAt(c, R32(0x9221A4u), 0x0066822E);  // 00668228 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 0066822E mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00668234 add esp, 0x08
    W8(c.ecx + 0x861u, uint8_t(0x1u));  // 00668237 mov byte ptr [ecx+0x861], 0x01
    return Ret(c);  // 0066823E ret
}

// BroLvl_troina_Notify4784E291_Flag8C5 (00668240): calls the script interface's Scr_QueueNotify (notify hash 0x4784E291); sets the level object's byte +0x8C5
void BroLvl_troina_Notify4784E291_Flag8C5(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00668240 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00668247 jz 0x0066824E
        c.eax = c.eax + 0x4u;  // 00668249 add eax, 0x04
        goto loc_00668250;  // 0066824C jmp 0x00668250
    }
    c.eax = 0u;  // 0066824E xor eax, eax
loc_00668250:
    c.eax = R32(c.eax);  // 00668250 mov eax, [eax]
    Push(c, 0x4784E291u);  // 00668252 push 0x4784E291
    Push(c, c.eax);  // 00668257 push eax
    CallAt(c, R32(0x9221A4u), 0x0066825E);  // 00668258 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 0066825E mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00668264 add esp, 0x08
    W8(c.ecx + 0x8C5u, uint8_t(0x1u));  // 00668267 mov byte ptr [ecx+0x8C5], 0x01
    return Ret(c);  // 0066826E ret
}

// BroLvl_troina_Notify473E5E95_Flag955 (00668270): calls the script interface's Scr_QueueNotify (notify hash 0x473E5E95); sets the level object's byte +0x955
void BroLvl_troina_Notify473E5E95_Flag955(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00668270 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00668277 jz 0x0066827E
        c.eax = c.eax + 0x4u;  // 00668279 add eax, 0x04
        goto loc_00668280;  // 0066827C jmp 0x00668280
    }
    c.eax = 0u;  // 0066827E xor eax, eax
loc_00668280:
    c.eax = R32(c.eax);  // 00668280 mov eax, [eax]
    Push(c, 0x473E5E95u);  // 00668282 push 0x473E5E95
    Push(c, c.eax);  // 00668287 push eax
    CallAt(c, R32(0x9221A4u), 0x0066828E);  // 00668288 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 0066828E mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00668294 add esp, 0x08
    W8(c.ecx + 0x955u, uint8_t(0x1u));  // 00668297 mov byte ptr [ecx+0x955], 0x01
    return Ret(c);  // 0066829E ret
}

// BroLvl_troina_Notify473E5E96_Flag869 (006682A0): calls the script interface's Scr_QueueNotify (notify hash 0x473E5E96); sets the level object's byte +0x869
void BroLvl_troina_Notify473E5E96_Flag869(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 006682A0 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 006682A7 jz 0x006682AE
        c.eax = c.eax + 0x4u;  // 006682A9 add eax, 0x04
        goto loc_006682B0;  // 006682AC jmp 0x006682B0
    }
    c.eax = 0u;  // 006682AE xor eax, eax
loc_006682B0:
    c.eax = R32(c.eax);  // 006682B0 mov eax, [eax]
    Push(c, 0x473E5E96u);  // 006682B2 push 0x473E5E96
    Push(c, c.eax);  // 006682B7 push eax
    CallAt(c, R32(0x9221A4u), 0x006682BE);  // 006682B8 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 006682BE mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 006682C4 add esp, 0x08
    W8(c.ecx + 0x869u, uint8_t(0x1u));  // 006682C7 mov byte ptr [ecx+0x869], 0x01
    return Ret(c);  // 006682CE ret
}

// BroLvl_troina_Notify37DF3724_Flag84A (006682D0): calls the script interface's Scr_QueueNotify (notify hash 0x37DF3724); sets the level object's byte +0x84A
void BroLvl_troina_Notify37DF3724_Flag84A(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 006682D0 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 006682D7 jz 0x006682DE
        c.eax = c.eax + 0x4u;  // 006682D9 add eax, 0x04
        goto loc_006682E0;  // 006682DC jmp 0x006682E0
    }
    c.eax = 0u;  // 006682DE xor eax, eax
loc_006682E0:
    c.eax = R32(c.eax);  // 006682E0 mov eax, [eax]
    Push(c, 0x37DF3724u);  // 006682E2 push 0x37DF3724
    Push(c, c.eax);  // 006682E7 push eax
    CallAt(c, R32(0x9221A4u), 0x006682EE);  // 006682E8 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 006682EE mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 006682F4 add esp, 0x08
    W8(c.ecx + 0x84Au, uint8_t(0x1u));  // 006682F7 mov byte ptr [ecx+0x84A], 0x01
    return Ret(c);  // 006682FE ret
}

// BroLvl_troina_Notify473E5E90_Flag954 (00668300): calls the script interface's Scr_QueueNotify (notify hash 0x473E5E90); sets the level object's byte +0x954
void BroLvl_troina_Notify473E5E90_Flag954(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00668300 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00668307 jz 0x0066830E
        c.eax = c.eax + 0x4u;  // 00668309 add eax, 0x04
        goto loc_00668310;  // 0066830C jmp 0x00668310
    }
    c.eax = 0u;  // 0066830E xor eax, eax
loc_00668310:
    c.eax = R32(c.eax);  // 00668310 mov eax, [eax]
    Push(c, 0x473E5E90u);  // 00668312 push 0x473E5E90
    Push(c, c.eax);  // 00668317 push eax
    CallAt(c, R32(0x9221A4u), 0x0066831E);  // 00668318 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 0066831E mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00668324 add esp, 0x08
    W8(c.ecx + 0x954u, uint8_t(0x1u));  // 00668327 mov byte ptr [ecx+0x954], 0x01
    return Ret(c);  // 0066832E ret
}

// BroLvl_troina_Notify473E5E91_Flag8DA (00668330): calls the script interface's Scr_QueueNotify, BroScr_Exploder (notify hash 0x473E5E91); sets the level object's byte +0x8DA
void BroLvl_troina_Notify473E5E91_Flag8DA(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00668330 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00668337 jz 0x0066833E
        c.eax = c.eax + 0x4u;  // 00668339 add eax, 0x04
        goto loc_00668340;  // 0066833C jmp 0x00668340
    }
    c.eax = 0u;  // 0066833E xor eax, eax
loc_00668340:
    c.eax = R32(c.eax);  // 00668340 mov eax, [eax]
    Push(c, 0x473E5E91u);  // 00668342 push 0x473E5E91
    Push(c, c.eax);  // 00668347 push eax
    CallAt(c, R32(0x9221A4u), 0x0066834E);  // 00668348 call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 0066834E mov eax, [0x00921F4C]
    W8(c.eax + 0x8DAu, uint8_t(0x1u));  // 00668353 mov byte ptr [eax+0x8DA], 0x01
    c.eax = R32(0x921F4Cu);  // 0066835A mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0066835F add esp, 0x08
    if (c.eax != 0) {  // 00668364 jz 0x0066836B
        c.eax = c.eax + 0x4u;  // 00668366 add eax, 0x04
        goto loc_0066836D;  // 00668369 jmp 0x0066836D
    }
    c.eax = 0u;  // 0066836B xor eax, eax
loc_0066836D:
    Push(c, c.ecx);  // 0066836D push ecx
    c.ecx = c.esp;  // 0066836E mov ecx, esp
    W32(c.ecx, 0xEu);  // 00668370 mov dword ptr [ecx], 0x0E
    c.edx = R32(c.eax);  // 00668376 mov edx, [eax]
    Push(c, c.ecx);  // 00668378 push ecx
    c.ecx = c.esp;  // 00668379 mov ecx, esp
    W32(c.ecx, c.edx);  // 0066837B mov [ecx], edx
    CallAt(c, 0x001A9BF0, 0x00668382);  // 0066837D call 0x001A9BF0
    c.esp = c.esp + 0x8u;  // 00668382 add esp, 0x08
    return Ret(c);  // 00668385 ret
}

// Bro_troina_e6__e6_church_front_1 (00668390): calls the script interface's Scr_QueueNotify (notify hash 0x87B1517E); sets the level object's byte +0x93D
void Bro_troina_e6__e6_church_front_1(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00668390 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00668397 jz 0x0066839E
        c.eax = c.eax + 0x4u;  // 00668399 add eax, 0x04
        goto loc_006683A0;  // 0066839C jmp 0x006683A0
    }
    c.eax = 0u;  // 0066839E xor eax, eax
loc_006683A0:
    c.eax = R32(c.eax);  // 006683A0 mov eax, [eax]
    Push(c, 0x87B1517Eu);  // 006683A2 push 0x87B1517E
    Push(c, c.eax);  // 006683A7 push eax
    CallAt(c, R32(0x9221A4u), 0x006683AE);  // 006683A8 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 006683AE mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 006683B4 add esp, 0x08
    W8(c.ecx + 0x93Du, uint8_t(0x1u));  // 006683B7 mov byte ptr [ecx+0x93D], 0x01
    return Ret(c);  // 006683BE ret
}

// BroLvl_troina_Notify87B1517D_Flag850 (006683C0): calls the script interface's Scr_QueueNotify (notify hash 0x87B1517D); sets the level object's byte +0x850
void BroLvl_troina_Notify87B1517D_Flag850(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 006683C0 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 006683C7 jz 0x006683CE
        c.eax = c.eax + 0x4u;  // 006683C9 add eax, 0x04
        goto loc_006683D0;  // 006683CC jmp 0x006683D0
    }
    c.eax = 0u;  // 006683CE xor eax, eax
loc_006683D0:
    c.eax = R32(c.eax);  // 006683D0 mov eax, [eax]
    Push(c, 0x87B1517Du);  // 006683D2 push 0x87B1517D
    Push(c, c.eax);  // 006683D7 push eax
    CallAt(c, R32(0x9221A4u), 0x006683DE);  // 006683D8 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 006683DE mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 006683E4 add esp, 0x08
    W8(c.ecx + 0x850u, uint8_t(0x1u));  // 006683E7 mov byte ptr [ecx+0x850], 0x01
    return Ret(c);  // 006683EE ret
}

// BroLvl_troina_NotifyE7CBD229_Flag911 (006683F0): calls the script interface's Scr_QueueNotify (notify hash 0xE7CBD229); sets the level object's byte +0x911
void BroLvl_troina_NotifyE7CBD229_Flag911(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 006683F0 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 006683F7 jz 0x006683FE
        c.eax = c.eax + 0x4u;  // 006683F9 add eax, 0x04
        goto loc_00668400;  // 006683FC jmp 0x00668400
    }
    c.eax = 0u;  // 006683FE xor eax, eax
loc_00668400:
    c.eax = R32(c.eax);  // 00668400 mov eax, [eax]
    Push(c, 0xE7CBD229u);  // 00668402 push 0xE7CBD229
    Push(c, c.eax);  // 00668407 push eax
    CallAt(c, R32(0x9221A4u), 0x0066840E);  // 00668408 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 0066840E mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00668414 add esp, 0x08
    W8(c.ecx + 0x911u, uint8_t(0x1u));  // 00668417 mov byte ptr [ecx+0x911], 0x01
    return Ret(c);  // 0066841E ret
}

// BroLvl_troina_QueueNotify (00668420): calls the script interface's Scr_QueueNotify; sets the level object's byte +0x8D8
void BroLvl_troina_QueueNotify(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00668420 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00668427 jz 0x0066842E
        c.eax = c.eax + 0x4u;  // 00668429 add eax, 0x04
        goto loc_00668430;  // 0066842C jmp 0x00668430
    }
    c.eax = 0u;  // 0066842E xor eax, eax
loc_00668430:
    c.eax = R32(c.eax);  // 00668430 mov eax, [eax]
    Push(c, 0x526FE2Bu);  // 00668432 push 0x526FE2B
    Push(c, c.eax);  // 00668437 push eax
    CallAt(c, R32(0x9221A4u), 0x0066843E);  // 00668438 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 0066843E mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00668444 add esp, 0x08
    W8(c.ecx + 0x8D8u, uint8_t(0x1u));  // 00668447 mov byte ptr [ecx+0x8D8], 0x01
    return Ret(c);  // 0066844E ret
}

// BroLvl_troina_QueueNotify_668450 (00668450): calls the script interface's Scr_QueueNotify; sets the level object's byte +0x885
void BroLvl_troina_QueueNotify_668450(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00668450 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00668457 jz 0x0066845E
        c.eax = c.eax + 0x4u;  // 00668459 add eax, 0x04
        goto loc_00668460;  // 0066845C jmp 0x00668460
    }
    c.eax = 0u;  // 0066845E xor eax, eax
loc_00668460:
    c.eax = R32(c.eax);  // 00668460 mov eax, [eax]
    Push(c, 0x526FE2Au);  // 00668462 push 0x526FE2A
    Push(c, c.eax);  // 00668467 push eax
    CallAt(c, R32(0x9221A4u), 0x0066846E);  // 00668468 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 0066846E mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00668474 add esp, 0x08
    W8(c.ecx + 0x885u, uint8_t(0x1u));  // 00668477 mov byte ptr [ecx+0x885], 0x01
    return Ret(c);  // 0066847E ret
}

// BroLvl_troina_Notify460BA9B9_Flag928 (00668480): calls the script interface's Scr_QueueNotify, a tail jump to the script interface's Scr_QueueNotify (notify hash 0x460BA9B9); sets the level object's byte +0x928
void BroLvl_troina_Notify460BA9B9_Flag928(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00668480 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00668487 jz 0x0066848E
        c.eax = c.eax + 0x4u;  // 00668489 add eax, 0x04
        goto loc_00668490;  // 0066848C jmp 0x00668490
    }
    c.eax = 0u;  // 0066848E xor eax, eax
loc_00668490:
    c.eax = R32(c.eax);  // 00668490 mov eax, [eax]
    Push(c, 0x460BA9B9u);  // 00668492 push 0x460BA9B9
    Push(c, c.eax);  // 00668497 push eax
    CallAt(c, R32(0x9221A4u), 0x0066849E);  // 00668498 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 0066849E mov ecx, [0x00921F4C]
    W8(c.ecx + 0x928u, uint8_t(0x1u));  // 006684A4 mov byte ptr [ecx+0x928], 0x01
    c.edx = R32(0x921F4Cu);  // 006684AB mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x4u);  // 006684B1 mov eax, [edx+0x04]
    c.esp = c.esp + 0x8u;  // 006684B4 add esp, 0x08
    W32(c.esp + 0x8u, 0x526FE2Du);  // 006684B7 mov dword ptr [esp+0x08], 0x526FE2D
    W32(c.esp + 0x4u, c.eax);  // 006684BF mov [esp+0x04], eax
    return Jump(c, R32(0x9221A4u));  // 006684C3 jmp [0x009221A4]
}

// BroLvl_troina_Notify460BA9BA_Flag868 (006684D0): calls the script interface's Scr_QueueNotify (notify hash 0x460BA9BA); sets the level object's byte +0x868
void BroLvl_troina_Notify460BA9BA_Flag868(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 006684D0 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 006684D7 jz 0x006684DE
        c.eax = c.eax + 0x4u;  // 006684D9 add eax, 0x04
        goto loc_006684E0;  // 006684DC jmp 0x006684E0
    }
    c.eax = 0u;  // 006684DE xor eax, eax
loc_006684E0:
    c.eax = R32(c.eax);  // 006684E0 mov eax, [eax]
    Push(c, 0x460BA9BAu);  // 006684E2 push 0x460BA9BA
    Push(c, c.eax);  // 006684E7 push eax
    CallAt(c, R32(0x9221A4u), 0x006684EE);  // 006684E8 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 006684EE mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 006684F4 add esp, 0x08
    W8(c.ecx + 0x868u, uint8_t(0x1u));  // 006684F7 mov byte ptr [ecx+0x868], 0x01
    return Ret(c);  // 006684FE ret
}

// BroLvl_troina_Notify460BA9BB_Flag905 (00668500): calls the script interface's Scr_QueueNotify (notify hash 0x460BA9BB); sets the level object's byte +0x905
void BroLvl_troina_Notify460BA9BB_Flag905(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00668500 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00668507 jz 0x0066850E
        c.eax = c.eax + 0x4u;  // 00668509 add eax, 0x04
        goto loc_00668510;  // 0066850C jmp 0x00668510
    }
    c.eax = 0u;  // 0066850E xor eax, eax
loc_00668510:
    c.eax = R32(c.eax);  // 00668510 mov eax, [eax]
    Push(c, 0x460BA9BBu);  // 00668512 push 0x460BA9BB
    Push(c, c.eax);  // 00668517 push eax
    CallAt(c, R32(0x9221A4u), 0x0066851E);  // 00668518 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 0066851E mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00668524 add esp, 0x08
    W8(c.ecx + 0x905u, uint8_t(0x1u));  // 00668527 mov byte ptr [ecx+0x905], 0x01
    return Ret(c);  // 0066852E ret
}

// Bro_troina_e6__bomb_use_trig (00668530): calls the script interface's Scr_QueueNotify (notify hash 0x19F3D9F5); sets the level object's byte +0x908
void Bro_troina_e6__bomb_use_trig(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00668530 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00668537 jz 0x0066853E
        c.eax = c.eax + 0x4u;  // 00668539 add eax, 0x04
        goto loc_00668540;  // 0066853C jmp 0x00668540
    }
    c.eax = 0u;  // 0066853E xor eax, eax
loc_00668540:
    c.eax = R32(c.eax);  // 00668540 mov eax, [eax]
    Push(c, 0x19F3D9F5u);  // 00668542 push 0x19F3D9F5
    Push(c, c.eax);  // 00668547 push eax
    CallAt(c, R32(0x9221A4u), 0x0066854E);  // 00668548 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 0066854E mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00668554 add esp, 0x08
    W8(c.ecx + 0x908u, uint8_t(0x1u));  // 00668557 mov byte ptr [ecx+0x908], 0x01
    return Ret(c);  // 0066855E ret
}

// Bro_troina_e6__final_cut_scene (00668560): calls Scr_HashName ("troina_e6::final_cut_scene"), the script interface's GScr_GetEntVar, the script interface's Scr_QueueNotify (notify hashes 0xE2A210CF, 0x683B8044); sets the level object's byte +0x926
void Bro_troina_e6__final_cut_scene(X86Context& c) {
    Push(c, c.ecx);  // 00668560 push ecx
    c.eax = R32(0x921F4Cu);  // 00668561 mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x924u)));  // 00668566 mov cl, byte ptr [eax+0x924]
    if ((c.ecx & 0xFF) == 0) goto loc_006685C2;  // 0066856E jz 0x006685C2
    c.ecx = c.esp;  // 00668570 lea ecx, [esp]
    Push(c, 0x813C88u);  // 00668573 push 0x813C88
    Push(c, c.ecx);  // 00668578 push ecx
    CallAt(c, 0x0011D890, 0x0066857E);  // 00668579 call 0x0011D890
    c.eax = R32(c.eax);  // 0066857E mov eax, [eax]
    c.edx = R32(c.esp + 0x10u);  // 00668580 mov edx, [esp+0x10]
    Push(c, c.eax);  // 00668584 push eax
    Push(c, 0xE2A210CFu);  // 00668585 push 0xE2A210CF
    Push(c, c.edx);  // 0066858A push edx
    CallAt(c, R32(0x9221C0u), 0x00668591);  // 0066858B call [0x009221C0]
    c.eax = R32(0x921F4Cu);  // 00668591 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x14u;  // 00668596 add esp, 0x14
    if (c.eax != 0) {  // 0066859B jz 0x006685A2
        c.eax = c.eax + 0x4u;  // 0066859D add eax, 0x04
        goto loc_006685A4;  // 006685A0 jmp 0x006685A4
    }
    c.eax = 0u;  // 006685A2 xor eax, eax
loc_006685A4:
    c.eax = R32(c.eax);  // 006685A4 mov eax, [eax]
    Push(c, 0x683B8044u);  // 006685A6 push 0x683B8044
    Push(c, c.eax);  // 006685AB push eax
    CallAt(c, R32(0x9221A4u), 0x006685B2);  // 006685AC call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 006685B2 mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 006685B8 add esp, 0x08
    W8(c.ecx + 0x926u, uint8_t(0x1u));  // 006685BB mov byte ptr [ecx+0x926], 0x01
loc_006685C2:
    c.ecx = Pop(c);  // 006685C2 pop ecx
    return Ret(c);  // 006685C3 ret
}

// BroLvl_troina_NotifyCA61D10E_Flag8E0 (006685D0): calls the script interface's Scr_QueueNotify (notify hash 0xCA61D10E); sets the level object's byte +0x8E0
void BroLvl_troina_NotifyCA61D10E_Flag8E0(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 006685D0 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 006685D7 jz 0x006685DE
        c.eax = c.eax + 0x4u;  // 006685D9 add eax, 0x04
        goto loc_006685E0;  // 006685DC jmp 0x006685E0
    }
    c.eax = 0u;  // 006685DE xor eax, eax
loc_006685E0:
    c.eax = R32(c.eax);  // 006685E0 mov eax, [eax]
    Push(c, 0xCA61D10Eu);  // 006685E2 push 0xCA61D10E
    Push(c, c.eax);  // 006685E7 push eax
    CallAt(c, R32(0x9221A4u), 0x006685EE);  // 006685E8 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 006685EE mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 006685F4 add esp, 0x08
    W8(c.ecx + 0x8E0u, uint8_t(0x1u));  // 006685F7 mov byte ptr [ecx+0x8E0], 0x01
    return Ret(c);  // 006685FE ret
}

// BroLvl_troina_NotifyD1D040B7_Flag927 (00668750): calls the script interface's Scr_QueueNotify (notify hash 0xD1D040B7); sets the level object's byte +0x927
void BroLvl_troina_NotifyD1D040B7_Flag927(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00668750 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00668757 jz 0x0066875E
        c.eax = c.eax + 0x4u;  // 00668759 add eax, 0x04
        goto loc_00668760;  // 0066875C jmp 0x00668760
    }
    c.eax = 0u;  // 0066875E xor eax, eax
loc_00668760:
    c.eax = R32(c.eax);  // 00668760 mov eax, [eax]
    Push(c, 0xD1D040B7u);  // 00668762 push 0xD1D040B7
    Push(c, c.eax);  // 00668767 push eax
    CallAt(c, R32(0x9221A4u), 0x0066876E);  // 00668768 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 0066876E mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00668774 add esp, 0x08
    W8(c.ecx + 0x927u, uint8_t(0x1u));  // 00668777 mov byte ptr [ecx+0x927], 0x01
    return Ret(c);  // 0066877E ret
}

// BroLvl_troina_RotateChurchDoor (00668780): calls the script interface's GScr_GetEntArray ("church_door"), the script interface's Ent_RotateYaw; in an SEH frame, its script strings released
void BroLvl_troina_RotateChurchDoor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00668780 push 0xFFFFFFFF
    Push(c, 0x3590B6u);  // 00668782 push 0x3590B6
    c.eax = R32(c.fs_base);  // 00668787 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066878D push eax
    W32(c.fs_base, c.esp);  // 0066878E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00668795 push ecx
    Push(c, c.esi);  // 00668796 push esi
    Push(c, 0x813CB8u);  // 00668797 push 0x813CB8
    c.ecx = c.esp + 0x8u;  // 0066879C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006687A5);  // 006687A0 call 0x0011EB50
    Push(c, 0x0u);  // 006687A5 push 0x00
    Push(c, 0x0u);  // 006687A7 push 0x00
    Push(c, 0x0u);  // 006687A9 push 0x00
    c.eax = c.esp + 0x10u;  // 006687AB lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 006687AF push 0xD786B4C
    Push(c, c.eax);  // 006687B4 push eax
    W32(c.esp + 0x24u, 0x0u);  // 006687B5 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x006687C3);  // 006687BD call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006687C3 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 006687C6 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 006687CA mov esi, eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006687CC mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006687D9);  // 006687D4 call 0x0011D640
    Push(c, 0x0u);  // 006687D9 push 0x00
    Push(c, 0x0u);  // 006687DB push 0x00
    Push(c, 0x3F400000u);  // 006687DD push 0x3F400000
    Push(c, 0xC2B40000u);  // 006687E2 push 0xC2B40000
    Push(c, c.esi);  // 006687E7 push esi
    CallAt(c, R32(0x9227B0u), 0x006687EE);  // 006687E8 call [0x009227B0]
    c.ecx = R32(c.esp + 0x1Cu);  // 006687EE mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x14u;  // 006687F2 add esp, 0x14
    c.esi = Pop(c);  // 006687F5 pop esi
    W32(c.fs_base, c.ecx);  // 006687F6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006687FD add esp, 0x10
    return Ret(c);  // 00668800 ret
}

// BroLvl_troina_PhysicsLaunchAway (00669150): calls the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_VectorNormalize, the script interface's GScr_PhysicsLaunch
void BroLvl_troina_PhysicsLaunchAway(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x48u;  // 00669150 sub esp, 0x48
    Push(c, c.esi);  // 00669153 push esi
    c.esi = R32(c.esp + 0x50u);  // 00669154 mov esi, [esp+0x50]
    c.eax = c.esp + 0x34u;  // 00669158 lea eax, [esp+0x34]
    Push(c, c.esi);  // 0066915C push esi
    Push(c, c.eax);  // 0066915D push eax
    CallAt(c, R32(0x922B20u), 0x00669164);  // 0066915E call [0x00922B20]
    c.ecx = R32(c.eax);  // 00669164 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00669166 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00669169 mov eax, [eax+0x08]
    W32(c.esp + 0x18u, c.ecx);  // 0066916C mov [esp+0x18], ecx
    c.ecx = R32(c.esp + 0x5Cu);  // 00669170 mov ecx, [esp+0x5C]
    W32(c.esp + 0x1Cu, c.edx);  // 00669174 mov [esp+0x1C], edx
    Push(c, c.ecx);  // 00669178 push ecx
    c.edx = c.esp + 0x4Cu;  // 00669179 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0066917D push edx
    W32(c.esp + 0x28u, c.eax);  // 0066917E mov [esp+0x28], eax
    CallAt(c, R32(0x922B20u), 0x00669188);  // 00669182 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00669188 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0066918A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0066918D mov eax, [eax+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 00669190 mov [esp+0x14], ecx
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00669194 movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x20u);  // 0066919A subss xmm0, [esp+0x20]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006691A0 movss [esp+0x38], xmm0
    W32(c.esp + 0x18u, c.edx);  // 006691A6 mov [esp+0x18], edx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 006691AA movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x24u);  // 006691B0 subss xmm0, [esp+0x24]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006691B6 movss [esp+0x3C], xmm0
    W32(c.esp + 0x1Cu, c.eax);  // 006691BC mov [esp+0x1C], eax
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 006691C0 movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x28u);  // 006691C6 subss xmm0, [esp+0x28]
    c.ecx = c.esp + 0x38u;  // 006691CC lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006691D0 push ecx
    c.edx = c.esp + 0x18u;  // 006691D1 lea edx, [esp+0x18]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006691D5 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 006691DB movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 006691E3 push edx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006691E4 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006691EA movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006691F0 movss [esp+0x24], xmm0
    CallAt(c, R32(0x922280u), 0x006691FC);  // 006691F6 call [0x00922280]
    c.eax = R32(c.esp + 0x1Cu);  // 006691FC mov eax, [esp+0x1C]
    LoadSS(c, 1, R32(c.esp + 0x74u));  // 00669200 movss xmm1, dword ptr [esp+0x74]
    LoadSS(c, 0, R32(0x922EB8u));  // 00669206 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x20u);  // 0066920E mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 00669212 mov edx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 00669216 add esp, 0x18
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x1Cu, c.eax);  // 0066921C mov [esp+0x1C], eax
    SetHigh8(c.eax, LahfOf(fa, fb));  // 00669220 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x20u, c.ecx);  // 00669224 mov [esp+0x20], ecx
    W32(c.esp + 0x24u, c.edx);  // 00669228 mov [esp+0x24], edx
    if (EvenParity(ua & ub)) goto loc_0066924C;  // 0066922C jp 0x0066924C
    LoadSS(c, 1, R32(c.esp + 0x60u));  // 0066922E movss xmm1, dword ptr [esp+0x60]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00669237 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0066924C;  // 0066923B jp 0x0066924C
    LoadSS(c, 1, R32(c.esp + 0x64u));  // 0066923D movss xmm1, dword ptr [esp+0x64]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00669246 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00669252;  // 0066924A jnp 0x00669252
loc_0066924C:
    c.edx = c.esp + 0x5Cu;  // 0066924C lea edx, [esp+0x5C]
    goto loc_0066926B;  // 00669250 jmp 0x0066926B
loc_00669252:
    c.xmm[0] = X86Xmm{};  // 00669252 xorps xmm0, xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00669255 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0066925B movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00669261 movss [esp+0x30], xmm0
    c.edx = c.esp + 0x28u;  // 00669267 lea edx, [esp+0x28]
loc_0066926B:
    c.eax = R32(c.esp + 0x58u);  // 0066926B mov eax, [esp+0x58]
    Push(c, 0x0u);  // 0066926F push 0x00
    Push(c, c.eax);  // 00669271 push eax
    c.ecx = c.esp + 0x24u;  // 00669272 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00669276 push ecx
    Push(c, c.edx);  // 00669277 push edx
    Push(c, c.esi);  // 00669278 push esi
    CallAt(c, R32(0x9228DCu), 0x0066927F);  // 00669279 call [0x009228DC]
    c.esp = c.esp + 0x14u;  // 0066927F add esp, 0x14
    c.esi = Pop(c);  // 00669282 pop esi
    c.esp = c.esp + 0x48u;  // 00669283 add esp, 0x48
    return Ret(c);  // 00669286 ret
}

// BroLvl_troina_SetGoalNodeIfAlive (00669390): calls the script interface's GScr_GetNode ("targetname"), the script interface's GScr_IsAlive, the script interface's GScr_SetGoalPosFromNode; sets the level object's byte +0x20; in an SEH frame, its script strings released
void BroLvl_troina_SetGoalNodeIfAlive(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00669390 push 0xFFFFFFFF
    Push(c, 0x35915Cu);  // 00669392 push 0x35915C
    c.eax = R32(c.fs_base);  // 00669397 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066939D push eax
    W32(c.fs_base, c.esp);  // 0066939E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006693A5 sub esp, 0x08
    Push(c, 0x82DDA8u);  // 006693A8 push 0x82DDA8
    c.ecx = c.esp + 0x8u;  // 006693AD lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0x0u);  // 006693B1 mov dword ptr [esp+0x14], 0x00
    W32(c.esp + 0x4u, 0x0u);  // 006693B9 mov dword ptr [esp+0x04], 0x00
    CallAt(c, 0x0011EB50, 0x006693C6);  // 006693C1 call 0x0011EB50
    Push(c, 0x0u);  // 006693C6 push 0x00
    Push(c, 0x0u);  // 006693C8 push 0x00
    c.eax = c.esp + 0xCu;  // 006693CA lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006693CE push eax
    c.ecx = c.esp + 0x2Cu;  // 006693CF lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006693D3 push ecx
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 006693D4 mov byte ptr [esp+0x20], 0x01
    CallAt(c, R32(0x9221CCu), 0x006693DF);  // 006693D9 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006693DF add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 006693E5 jnz 0x006693E9
        c.eax = 0u;  // 006693E7 xor eax, eax
    }
    Push(c, c.esi);  // 006693E9 push esi
    c.ecx = c.esp + 0x8u;  // 006693EA lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, c.eax);  // 006693EE mov [esp+0x04], eax
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 006693F2 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x006693FC);  // 006693F7 call 0x0011D640
    c.eax = R32(c.esp + 0x4u);  // 006693FC mov eax, [esp+0x04]
    if (c.eax == 0) goto loc_0066941B;  // 00669402 jz 0x0066941B
    if (c.eax == 0xFFFFFFFFu) goto loc_0066941B;  // 00669407 jz 0x0066941B
    c.esi = R32(c.esp + 0x20u);  // 00669409 mov esi, [esp+0x20]
    Push(c, c.esi);  // 0066940D push esi
    CallAt(c, R32(0x922210u), 0x00669414);  // 0066940E call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00669414 add esp, 0x04
    if (c.eax != 0) goto loc_00669424;  // 00669419 jnz 0x00669424
loc_0066941B:
    c.esi = R32(c.esp + 0x1Cu);  // 0066941B mov esi, [esp+0x1C]
    W8(c.esi, uint8_t(0x0u));  // 0066941F mov byte ptr [esi], 0x00
    goto loc_0066943A;  // 00669422 jmp 0x0066943A
loc_00669424:
    c.edx = c.esp + 0x4u;  // 00669424 lea edx, [esp+0x04]
    Push(c, c.edx);  // 00669428 push edx
    Push(c, c.esi);  // 00669429 push esi
    CallAt(c, R32(0x922688u), 0x00669430);  // 0066942A call [0x00922688]
    c.esi = R32(c.esp + 0x24u);  // 00669430 mov esi, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 00669434 add esp, 0x08
    W8(c.esi, uint8_t(0x1u));  // 00669437 mov byte ptr [esi], 0x01
loc_0066943A:
    c.ecx = c.esp + 0x24u;  // 0066943A lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0066943E mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0066944B);  // 00669446 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0066944B mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0066944F mov eax, esi
    c.esi = Pop(c);  // 00669451 pop esi
    W32(c.fs_base, c.ecx);  // 00669452 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00669459 add esp, 0x14
    return Ret(c);  // 0066945C ret
}

// LevelScript_troina_AnimHandle_GetSet (00669C70): calls BroScr_AnimHandle_GetSet, a tail jump to LevelScript_troina_AnimHandles_troina_drones, a tail jump to 0x669610
void LevelScript_troina_AnimHandle_GetSet(X86Context& c) {
    Push(c, c.ebx);  // 00669C70 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 00669C71 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 00669C75 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00669C76 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00669C7A push esi
    c.esi = R32(c.esp + 0x18u);  // 00669C7B mov esi, [esp+0x18]
    Push(c, c.edi);  // 00669C7F push edi
    c.edi = R32(c.esp + 0x20u);  // 00669C80 mov edi, [esp+0x20]
    Push(c, c.edi);  // 00669C84 push edi
    Push(c, c.esi);  // 00669C85 push esi
    Push(c, c.ebx);  // 00669C86 push ebx
    Push(c, c.ebp);  // 00669C87 push ebp
    CallAt(c, 0x00124AB0, 0x00669C8D);  // 00669C88 call 0x00124AB0
    c.esp = c.esp + 0x10u;  // 00669C8D add esp, 0x10
    if (c.eax != 0) {  // 00669C92 jz 0x00669C9E
        c.edi = Pop(c);  // 00669C94 pop edi
        c.esi = Pop(c);  // 00669C95 pop esi
        c.ebp = Pop(c);  // 00669C96 pop ebp
        c.eax = 0x1u;  // 00669C97 mov eax, 0x01
        c.ebx = Pop(c);  // 00669C9C pop ebx
        return Ret(c);  // 00669C9D ret
    }
    if (c.ebp == 0x3B8FE918u) goto loc_00669CF6;  // 00669CA4 jz 0x00669CF6
    if (c.ebp != 0x3DC099A7u) {  // 00669CAC jz 0x00669CC5
        if (c.ebp != 0x77A779CBu) goto loc_00669CCD;  // 00669CB4 jnz 0x00669CCD
        c.edx = c.edi;  // 00669CB6 mov edx, edi
        c.edi = Pop(c);  // 00669CB8 pop edi
        c.eax = c.esi;  // 00669CB9 mov eax, esi
        c.esi = Pop(c);  // 00669CBB pop esi
        c.ebp = Pop(c);  // 00669CBC pop ebp
        c.ecx = c.ebx;  // 00669CBD mov ecx, ebx
        c.ebx = Pop(c);  // 00669CBF pop ebx
        return Jump(c, 0x00669B60);  // 00669CC0 jmp 0x00669B60
    }
    if (c.ebx == 0x3BD74874u) goto loc_00669CD4;  // 00669CCB jz 0x00669CD4
loc_00669CCD:
    c.edi = Pop(c);  // 00669CCD pop edi
    c.esi = Pop(c);  // 00669CCE pop esi
    c.ebp = Pop(c);  // 00669CCF pop ebp
    c.eax = 0u;  // 00669CD0 xor eax, eax
    c.ebx = Pop(c);  // 00669CD2 pop ebx
    return Ret(c);  // 00669CD3 ret
loc_00669CD4:
    if (c.esi != 0) {  // 00669CD6 jz 0x00669CE9
        c.eax = R32(0x8CA6A8u);  // 00669CD8 mov eax, [0x008CA6A8]
        c.edi = Pop(c);  // 00669CDD pop edi
        W32(c.esi, c.eax);  // 00669CDE mov [esi], eax
        c.eax = R32(0x8CA6A8u);  // 00669CE0 mov eax, [0x008CA6A8]
        c.esi = Pop(c);  // 00669CE5 pop esi
        c.ebp = Pop(c);  // 00669CE6 pop ebp
        c.ebx = Pop(c);  // 00669CE7 pop ebx
        return Ret(c);  // 00669CE8 ret
    }
    W32(0x8CA6A8u, c.edi);  // 00669CE9 mov [0x008CA6A8], edi
    c.eax = c.edi;  // 00669CEF mov eax, edi
    c.edi = Pop(c);  // 00669CF1 pop edi
    c.esi = Pop(c);  // 00669CF2 pop esi
    c.ebp = Pop(c);  // 00669CF3 pop ebp
    c.ebx = Pop(c);  // 00669CF4 pop ebx
    return Ret(c);  // 00669CF5 ret
loc_00669CF6:
    c.edx = c.edi;  // 00669CF6 mov edx, edi
    c.edi = Pop(c);  // 00669CF8 pop edi
    c.eax = c.esi;  // 00669CF9 mov eax, esi
    c.esi = Pop(c);  // 00669CFB pop esi
    c.ebp = Pop(c);  // 00669CFC pop ebp
    c.ecx = c.ebx;  // 00669CFD mov ecx, ebx
    c.ebx = Pop(c);  // 00669CFF pop ebx
    return Jump(c, 0x00669610);  // 00669D00 jmp 0x00669610
}

// LevelScript_troina_AnimHandle_Lookup (00669D10): calls BroScr_AnimHandle_Lookup, LevelScript_troina_AnimHandles_troina_drones, 0x669610
void LevelScript_troina_AnimHandle_Lookup(X86Context& c) {
    Push(c, c.ecx);  // 00669D10 push ecx
    Push(c, c.esi);  // 00669D11 push esi
    c.esi = R32(c.esp + 0xCu);  // 00669D12 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 00669D16 push edi
    c.edi = R32(c.esp + 0x14u);  // 00669D17 mov edi, [esp+0x14]
    Push(c, c.edi);  // 00669D1B push edi
    Push(c, c.esi);  // 00669D1C push esi
    CallAt(c, 0x00124BE0, 0x00669D22);  // 00669D1D call 0x00124BE0
    c.esp = c.esp + 0x8u;  // 00669D22 add esp, 0x08
    if (c.eax == 0) {  // 00669D27 jnz 0x00669D7B
        if (c.esi != 0x3B8FE918u) {  // 00669D2F jz 0x00669D6E
            if (c.esi != 0x3DC099A7u) {  // 00669D37 jz 0x00669D56
                if (c.esi != 0x77A779CBu) {  // 00669D3F jz 0x00669D45
                    c.edi = Pop(c);  // 00669D41 pop edi
                    c.esi = Pop(c);  // 00669D42 pop esi
                    c.ecx = Pop(c);  // 00669D43 pop ecx
                    return Ret(c);  // 00669D44 ret
                }
                c.edx = 0u;  // 00669D45 xor edx, edx
                c.eax = c.esp + 0x8u;  // 00669D47 lea eax, [esp+0x08]
                c.ecx = c.edi;  // 00669D4B mov ecx, edi
                CallAt(c, 0x00669B60, 0x00669D52);  // 00669D4D call 0x00669B60
                c.edi = Pop(c);  // 00669D52 pop edi
                c.esi = Pop(c);  // 00669D53 pop esi
                c.ecx = Pop(c);  // 00669D54 pop ecx
                return Ret(c);  // 00669D55 ret
            }
            c.ecx = R32(0x8CA6A8u);  // 00669D56 mov ecx, [0x008CA6A8]
            c.eax = 0u;  // 00669D5C xor eax, eax
            SetLow8(c.eax, (c.edi != 0x3BD74874u) ? 1u : 0u);  // 00669D64 setnz al
            c.edi = Pop(c);  // 00669D67 pop edi
            c.esi = Pop(c);  // 00669D68 pop esi
            c.eax = c.eax - 1u;  // 00669D69 dec eax
            c.eax = c.eax & c.ecx;  // 00669D6A and eax, ecx
            c.ecx = Pop(c);  // 00669D6C pop ecx
            return Ret(c);  // 00669D6D ret
        }
        c.edx = 0u;  // 00669D6E xor edx, edx
        c.eax = c.esp + 0x8u;  // 00669D70 lea eax, [esp+0x08]
        c.ecx = c.edi;  // 00669D74 mov ecx, edi
        CallAt(c, 0x00669610, 0x00669D7B);  // 00669D76 call 0x00669610
    }
    c.edi = Pop(c);  // 00669D7B pop edi
    c.esi = Pop(c);  // 00669D7C pop esi
    c.ecx = Pop(c);  // 00669D7D pop ecx
    return Ret(c);  // 00669D7E ret
}

// BroLvl_troina_Event6ApproachHawkins (0066D440): calls Scr_StartThread_ent_str_f_f_TUNISIA_4E95F0 ("day_488", "ev6_approach_hawkins_b"), the script interface's GScr_GetNode ("targetname", "day_488"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "day_489"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "day_413"), the script interface's GScr_IsAlive, the script interface's GScr_SetGoalPosFromNode; sets the level object's byte +0x50; in an SEH frame, its script strings released
void BroLvl_troina_Event6ApproachHawkins(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0066D440 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0066D446 push 0xFFFFFFFF
    Push(c, 0x35957Cu);  // 0066D448 push 0x35957C
    Push(c, c.eax);  // 0066D44D push eax
    c.eax = R32(0x921F4Cu);  // 0066D44E mov eax, [0x00921F4C]
    W32(c.fs_base, c.esp);  // 0066D453 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0066D45A sub esp, 0x1C
    ua = c.eax;
    Push(c, c.esi);  // 0066D45F push esi
    Push(c, c.edi);  // 0066D460 push edi
    if (ua != 0) {  // 0066D461 jz 0x0066D468
        c.edi = c.eax + 0x4u;  // 0066D463 lea edi, [eax+0x04]
        goto loc_0066D46A;  // 0066D466 jmp 0x0066D46A
    }
    c.edi = 0u;  // 0066D468 xor edi, edi
loc_0066D46A:
    Push(c, 0x813F10u);  // 0066D46A push 0x813F10
    c.ecx = c.esp + 0x20u;  // 0066D46F lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0066D478);  // 0066D473 call 0x0011EB50
    c.esi = c.eax;  // 0066D478 mov esi, eax
    Push(c, 0x813EF8u);  // 0066D47A push 0x813EF8
    c.ecx = c.esp + 0x10u;  // 0066D47F lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, 0x0u);  // 0066D483 mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x0011EB50, 0x0066D490);  // 0066D48B call 0x0011EB50
    c.edx = R32(c.edi);  // 0066D490 mov edx, [edi]
    LoadSS(c, 0, R32(0x83EBA8u));  // 0066D492 movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = c.esp + 0x10u;  // 0066D49A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0066D49E push ecx
    Push(c, c.esi);  // 0066D49F push esi
    Push(c, c.eax);  // 0066D4A0 push eax
    Push(c, c.ecx);  // 0066D4A1 push ecx
    c.eax = c.esp;  // 0066D4A2 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0066D4A4 mov [esp+0x30], esp
    Push(c, 0x6676E0u);  // 0066D4A8 push 0x6676E0
    Push(c, 0x0u);  // 0066D4AD push 0x00
    Push(c, 0x0u);  // 0066D4AF push 0x00
    Push(c, 0x0u);  // 0066D4B1 push 0x00
    Push(c, 0x0u);  // 0066D4B3 push 0x00
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 0066D4B5 mov byte ptr [esp+0x50], 0x01
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0066D4BA movss [esp+0x34], xmm0
    W32(c.eax, c.edx);  // 0066D4C0 mov [eax], edx
    CallAt(c, 0x004E95F0, 0x0066D4C7);  // 0066D4C2 call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 0066D4C7 add esp, 0x24
    c.ecx = c.esp + 0xCu;  // 0066D4CA lea ecx, [esp+0x0C]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 0066D4CE mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x0066D4D8);  // 0066D4D3 call 0x0011D640
    c.esi = c.esi | 0xFFFFFFFFu;  // 0066D4D8 or esi, 0xFFFFFFFF
    c.ecx = c.esp + 0x1Cu;  // 0066D4DB lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.esi);  // 0066D4DF mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0066D4E8);  // 0066D4E3 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0066D4E8 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0066D4ED lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0066D4F6);  // 0066D4F1 call 0x0011EB50
    Push(c, 0x813F10u);  // 0066D4F6 push 0x813F10
    c.ecx = c.esp + 0x10u;  // 0066D4FB lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, 0x2u);  // 0066D4FF mov dword ptr [esp+0x30], 0x02
    CallAt(c, 0x0011EB50, 0x0066D50C);  // 0066D507 call 0x0011EB50
    Push(c, 0x0u);  // 0066D50C push 0x00
    Push(c, 0x0u);  // 0066D50E push 0x00
    c.eax = c.esp + 0x18u;  // 0066D510 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0066D514 push eax
    c.ecx = c.esp + 0x18u;  // 0066D515 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0066D519 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 0066D51A mov byte ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x9221CCu), 0x0066D525);  // 0066D51F call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0066D525 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x8u, c.eax);  // 0066D52A mov [esp+0x08], eax
    if (ua == ub) {  // 0066D52E jnz 0x0066D538
        W32(c.esp + 0x8u, 0x0u);  // 0066D530 mov dword ptr [esp+0x08], 0x00
    }
    c.ecx = c.esp + 0xCu;  // 0066D538 lea ecx, [esp+0x0C]
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 0066D53C mov byte ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011D640, 0x0066D546);  // 0066D541 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0066D546 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.esi);  // 0066D54A mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0066D553);  // 0066D54E call 0x0011D640
    c.edx = R32(0x921F4Cu);  // 0066D553 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x840u);  // 0066D559 mov eax, [edx+0x840]
    c.ecx = c.esp + 0x8u;  // 0066D55F lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0066D563 push ecx
    Push(c, c.eax);  // 0066D564 push eax
    CallAt(c, R32(0x922688u), 0x0066D56B);  // 0066D565 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0066D56B add esp, 0x08
    Push(c, 0x82DDA8u);  // 0066D56E push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0066D573 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0066D57C);  // 0066D577 call 0x0011EB50
    Push(c, 0x813C48u);  // 0066D57C push 0x813C48
    c.ecx = c.esp + 0x14u;  // 0066D581 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, 0x4u);  // 0066D585 mov dword ptr [esp+0x30], 0x04
    CallAt(c, 0x0011EB50, 0x0066D592);  // 0066D58D call 0x0011EB50
    Push(c, 0x0u);  // 0066D592 push 0x00
    Push(c, 0x0u);  // 0066D594 push 0x00
    c.edx = c.esp + 0x14u;  // 0066D596 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0066D59A push edx
    c.eax = c.esp + 0x1Cu;  // 0066D59B lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0066D59F push eax
    W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 0066D5A0 mov byte ptr [esp+0x3C], 0x05
    CallAt(c, R32(0x9221CCu), 0x0066D5AB);  // 0066D5A5 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0066D5AB add esp, 0x10
    if (c.eax == c.esi) {  // 0066D5B0 jnz 0x0066D5B4
        c.eax = 0u;  // 0066D5B2 xor eax, eax
    }
    c.ecx = c.esp + 0x10u;  // 0066D5B4 lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 0066D5B8 mov [esp+0x08], eax
    W8(c.esp + 0x2Cu, uint8_t(0x4u));  // 0066D5BC mov byte ptr [esp+0x2C], 0x04
    CallAt(c, 0x0011D640, 0x0066D5C6);  // 0066D5C1 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0066D5C6 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 0066D5CA mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0066D5D3);  // 0066D5CE call 0x0011D640
    c.ecx = R32(0x921F4Cu);  // 0066D5D3 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x854u);  // 0066D5D9 mov eax, [ecx+0x854]
    c.edx = c.esp + 0x8u;  // 0066D5DF lea edx, [esp+0x08]
    Push(c, c.edx);  // 0066D5E3 push edx
    Push(c, c.eax);  // 0066D5E4 push eax
    CallAt(c, R32(0x922688u), 0x0066D5EB);  // 0066D5E5 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0066D5EB add esp, 0x08
    Push(c, 0x82DDA8u);  // 0066D5EE push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0066D5F3 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0066D5FC);  // 0066D5F7 call 0x0011EB50
    Push(c, 0x813EF0u);  // 0066D5FC push 0x813EF0
    c.ecx = c.esp + 0x18u;  // 0066D601 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, 0x6u);  // 0066D605 mov dword ptr [esp+0x30], 0x06
    CallAt(c, 0x0011EB50, 0x0066D612);  // 0066D60D call 0x0011EB50
    Push(c, 0x0u);  // 0066D612 push 0x00
    Push(c, 0x0u);  // 0066D614 push 0x00
    c.eax = c.esp + 0x20u;  // 0066D616 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0066D61A push eax
    c.ecx = c.esp + 0x20u;  // 0066D61B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0066D61F push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x7u));  // 0066D620 mov byte ptr [esp+0x3C], 0x07
    CallAt(c, R32(0x9221CCu), 0x0066D62B);  // 0066D625 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0066D62B add esp, 0x10
    if (c.eax == c.esi) {  // 0066D630 jnz 0x0066D634
        c.eax = 0u;  // 0066D632 xor eax, eax
    }
    c.ecx = c.esp + 0x14u;  // 0066D634 lea ecx, [esp+0x14]
    W32(c.esp + 0x8u, c.eax);  // 0066D638 mov [esp+0x08], eax
    W8(c.esp + 0x2Cu, uint8_t(0x6u));  // 0066D63C mov byte ptr [esp+0x2C], 0x06
    CallAt(c, 0x0011D640, 0x0066D646);  // 0066D641 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0066D646 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.esi);  // 0066D64A mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0066D653);  // 0066D64E call 0x0011D640
    c.edx = R32(0x921F4Cu);  // 0066D653 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x900u);  // 0066D659 mov eax, [edx+0x900]
    Push(c, c.eax);  // 0066D65F push eax
    CallAt(c, R32(0x922210u), 0x0066D666);  // 0066D660 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0066D666 add esp, 0x04
    if (c.eax != 0) {  // 0066D66B jz 0x0066D688
        c.ecx = R32(0x921F4Cu);  // 0066D66D mov ecx, [0x00921F4C]
        c.edx = R32(c.ecx + 0x900u);  // 0066D673 mov edx, [ecx+0x900]
        c.eax = c.esp + 0x8u;  // 0066D679 lea eax, [esp+0x08]
        Push(c, c.eax);  // 0066D67D push eax
        Push(c, c.edx);  // 0066D67E push edx
        CallAt(c, R32(0x922688u), 0x0066D685);  // 0066D67F call [0x00922688]
        c.esp = c.esp + 0x8u;  // 0066D685 add esp, 0x08
    }
    c.ecx = R32(c.esp + 0x24u);  // 0066D688 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 0066D68C pop edi
    W32(c.fs_base, c.ecx);  // 0066D68D mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0066D694 pop esi
    c.esp = c.esp + 0x28u;  // 0066D695 add esp, 0x28
    return Ret(c);  // 0066D698 ret
}

// BroLvl_troina_SetupScriptedActor (0066D810): calls Scr_EndOnString ("death"), BroScr_PutGunInHand, the script interface's ScrActor_SetFloat_82c, the script interface's ScrActor_SetInt_7e8, the script interface's ScrSentient_SetInt_30, the script interface's ScrEnt_SetHealth, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_GetString, the script interface's GScr_Unlink, ScrCall_ScrEnt_GetTarget, ScrCall_ScrEnt_GetTarget ("targetname"), the script interface's GScr_GetNode, the script interface's GScr_SetGoalPosFromNode, BroScr_IsValidHandle, BroScr_GetNodeRadius, the script interface's ScrSentient_SetFloat_18 (3 times), the script interface's ScrEnt_GetOrigin, the script interface's GScr_SetGoalPos; sets the level object's byte +0x48; in an SEH frame, its script strings released
void BroLvl_troina_SetupScriptedActor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0066D810 push 0xFFFFFFFF
    Push(c, 0x3595B0u);  // 0066D812 push 0x3595B0
    c.eax = R32(c.fs_base);  // 0066D817 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066D81D push eax
    W32(c.fs_base, c.esp);  // 0066D81E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 0066D825 sub esp, 0x24
    Push(c, c.ebx);  // 0066D828 push ebx
    Push(c, c.esi);  // 0066D829 push esi
    c.esi = R32(c.esp + 0x3Cu);  // 0066D82A mov esi, [esp+0x3C]
    Push(c, c.edi);  // 0066D82E push edi
    Push(c, 0x831F60u);  // 0066D82F push 0x831F60
    Push(c, c.ecx);  // 0066D834 push ecx
    c.eax = c.esp;  // 0066D835 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0066D837 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0066D83B mov [eax], esi
    CallAt(c, 0x0011D930, 0x0066D842);  // 0066D83D call 0x0011D930
    c.esp = c.esp + 0x8u;  // 0066D842 add esp, 0x08
    c.eax = 0x7151174u;  // 0066D845 mov eax, 0x7151174
    Push(c, c.eax);  // 0066D84A push eax
    Push(c, c.ecx);  // 0066D84B push ecx
    c.eax = c.esp;  // 0066D84C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0066D84E mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0066D852 mov [eax], esi
    CallAt(c, 0x001AD3F0, 0x0066D859);  // 0066D854 call 0x001AD3F0
    Push(c, 0x495BBA00u);  // 0066D859 push 0x495BBA00
    Push(c, c.esi);  // 0066D85E push esi
    CallAt(c, R32(0x922C8Cu), 0x0066D865);  // 0066D85F call [0x00922C8C]
    Push(c, 0x0u);  // 0066D865 push 0x00
    Push(c, c.esi);  // 0066D867 push esi
    CallAt(c, R32(0x922D14u), 0x0066D86E);  // 0066D868 call [0x00922D14]
    Push(c, 0x0u);  // 0066D86E push 0x00
    Push(c, c.esi);  // 0066D870 push esi
    CallAt(c, R32(0x922E0Cu), 0x0066D877);  // 0066D871 call [0x00922E0C]
    Push(c, 0x19u);  // 0066D877 push 0x19
    Push(c, c.esi);  // 0066D879 push esi
    CallAt(c, R32(0x922B94u), 0x0066D880);  // 0066D87A call [0x00922B94]
    Push(c, c.esi);  // 0066D880 push esi
    CallAt(c, 0x0011DB20, 0x0066D886);  // 0066D881 call 0x0011DB20
    c.edi = c.eax;  // 0066D886 mov edi, eax
    c.esp = c.esp + 0x2Cu;  // 0066D888 add esp, 0x2C
    if (c.edi == 0) {  // 0066D88D jnz 0x0066D894
        c.edi = 0x922E94u;  // 0066D88F mov edi, 0x922E94
    }
    Push(c, 0x32BC4Bu);  // 0066D894 push 0x32BC4B
    c.ecx = c.edi;  // 0066D899 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0066D8A0);  // 0066D89B call 0x0011DB70
    if (c.eax == 0) {  // 0066D8A2 jnz 0x0066D8B1
        Push(c, c.eax);  // 0066D8A4 push eax
        Push(c, 0x32BC4Bu);  // 0066D8A5 push 0x32BC4B
        c.ecx = c.edi;  // 0066D8AA mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0066D8B1);  // 0066D8AC call 0x0011EA10
    }
    c.ecx = R32(0x922E84u);  // 0066D8B1 mov ecx, [0x00922E84]
    Push(c, 0x922E90u);  // 0066D8B7 push 0x922E90
    Push(c, c.esi);  // 0066D8BC push esi
    W32(c.eax, c.ecx);  // 0066D8BD mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x0066D8C4);  // 0066D8BF call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0066D8C4 add esp, 0x04
    if (c.eax == 0) {  // 0066D8C9 jnz 0x0066D8D0
        c.eax = 0x922E94u;  // 0066D8CB mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 0066D8D0 push 0x1B231515
    c.ecx = c.eax;  // 0066D8D5 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0066D8DC);  // 0066D8D7 call 0x00458DA0
    c.ecx = c.eax;  // 0066D8DC mov ecx, eax
    CallAt(c, 0x0011D600, 0x0066D8E3);  // 0066D8DE call 0x0011D600
    Push(c, c.esi);  // 0066D8E3 push esi
    CallAt(c, R32(0x92250Cu), 0x0066D8EA);  // 0066D8E4 call [0x0092250C]
    c.esp = c.esp + 0x4u;  // 0066D8EA add esp, 0x04
    c.edx = c.esp + 0x10u;  // 0066D8ED lea edx, [esp+0x10]
    Push(c, c.edx);  // 0066D8F1 push edx
    c.ecx = c.esp + 0x44u;  // 0066D8F2 lea ecx, [esp+0x44]
    CallAt(c, 0x00119E50, 0x0066D8FB);  // 0066D8F6 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x10u;  // 0066D8FE lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0066D902 setnz bl
    CallAt(c, 0x0011D640, 0x0066D90A);  // 0066D905 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0066D90C jz 0x0066DA06
        Push(c, 0x82DDA8u);  // 0066D912 push 0x82DDA8
        c.ecx = c.esp + 0x14u;  // 0066D917 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x0066D920);  // 0066D91B call 0x0011EB50
        c.eax = c.esp + 0x14u;  // 0066D920 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0066D924 push eax
        c.ecx = c.esp + 0x44u;  // 0066D925 lea ecx, [esp+0x44]
        W32(c.esp + 0x3Cu, 0x0u);  // 0066D929 mov dword ptr [esp+0x3C], 0x00
        CallAt(c, 0x00119E50, 0x0066D936);  // 0066D931 call 0x00119E50
        Push(c, 0x0u);  // 0066D936 push 0x00
        Push(c, 0x0u);  // 0066D938 push 0x00
        c.ecx = c.esp + 0x18u;  // 0066D93A lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0066D93E push ecx
        Push(c, c.eax);  // 0066D93F push eax
        W8(c.esp + 0x48u, uint8_t(0x1u));  // 0066D940 mov byte ptr [esp+0x48], 0x01
        CallAt(c, R32(0x9221CCu), 0x0066D94B);  // 0066D945 call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 0066D94B add esp, 0x10
        ua = c.eax; ub = 0xFFFFFFFFu;
        W32(c.esp + 0xCu, c.eax);  // 0066D951 mov [esp+0x0C], eax
        if (ua == ub) {  // 0066D955 jnz 0x0066D95F
            W32(c.esp + 0xCu, 0x0u);  // 0066D957 mov dword ptr [esp+0x0C], 0x00
        }
        c.ecx = c.esp + 0x14u;  // 0066D95F lea ecx, [esp+0x14]
        W8(c.esp + 0x38u, uint8_t(0x0u));  // 0066D963 mov byte ptr [esp+0x38], 0x00
        CallAt(c, 0x0011D640, 0x0066D96D);  // 0066D968 call 0x0011D640
        c.ecx = c.esp + 0x10u;  // 0066D96D lea ecx, [esp+0x10]
        W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0066D971 mov dword ptr [esp+0x38], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0066D97E);  // 0066D979 call 0x0011D640
        c.eax = R32(c.esp + 0xCu);  // 0066D97E mov eax, [esp+0x0C]
        if (c.eax == 0) goto loc_0066DA41;  // 0066D984 jz 0x0066DA41
        if (c.eax == 0xFFFFFFFFu) goto loc_0066DA41;  // 0066D98D jz 0x0066DA41
        c.edx = c.esp + 0xCu;  // 0066D993 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0066D997 push edx
        Push(c, c.esi);  // 0066D998 push esi
        CallAt(c, R32(0x922688u), 0x0066D99F);  // 0066D999 call [0x00922688]
        c.eax = R32(c.esp + 0x14u);  // 0066D99F mov eax, [esp+0x14]
        Push(c, c.eax);  // 0066D9A3 push eax
        c.ecx = c.esp + 0x4Cu;  // 0066D9A4 lea ecx, [esp+0x4C]
        Push(c, c.ecx);  // 0066D9A8 push ecx
        CallAt(c, 0x0018B200, 0x0066D9AE);  // 0066D9A9 call 0x0018B200
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0066D9AE mov cl, byte ptr [eax]
        c.esp = c.esp + 0x10u;  // 0066D9B0 add esp, 0x10
        if ((c.ecx & 0xFF) != 0) {  // 0066D9B5 jz 0x0066D9E5
            c.edx = R32(c.esp + 0xCu);  // 0066D9B7 mov edx, [esp+0x0C]
            Push(c, c.edx);  // 0066D9BB push edx
            c.eax = c.esp + 0x44u;  // 0066D9BC lea eax, [esp+0x44]
            Push(c, c.eax);  // 0066D9C0 push eax
            CallAt(c, 0x0018B1E0, 0x0066D9C6);  // 0066D9C1 call 0x0018B1E0
            c.ecx = R32(c.eax);  // 0066D9C6 mov ecx, [eax]
            Push(c, c.ecx);  // 0066D9C8 push ecx
            Push(c, c.esi);  // 0066D9C9 push esi
            CallAt(c, R32(0x922DF4u), 0x0066D9D0);  // 0066D9CA call [0x00922DF4]
            c.esp = c.esp + 0x10u;  // 0066D9D0 add esp, 0x10
            c.ecx = R32(c.esp + 0x30u);  // 0066D9D3 mov ecx, [esp+0x30]
            W32(c.fs_base, c.ecx);  // 0066D9D7 mov fs:[0x00000000], ecx
            c.edi = Pop(c);  // 0066D9DE pop edi
            c.esi = Pop(c);  // 0066D9DF pop esi
            c.ebx = Pop(c);  // 0066D9E0 pop ebx
            c.esp = c.esp + 0x30u;  // 0066D9E1 add esp, 0x30
            return Ret(c);  // 0066D9E4 ret
        }
        Push(c, 0x43000000u);  // 0066D9E5 push 0x43000000
        Push(c, c.esi);  // 0066D9EA push esi
        CallAt(c, R32(0x922DF4u), 0x0066D9F1);  // 0066D9EB call [0x00922DF4]
        c.esp = c.esp + 0x8u;  // 0066D9F1 add esp, 0x08
        c.ecx = R32(c.esp + 0x30u);  // 0066D9F4 mov ecx, [esp+0x30]
        W32(c.fs_base, c.ecx);  // 0066D9F8 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0066D9FF pop edi
        c.esi = Pop(c);  // 0066DA00 pop esi
        c.ebx = Pop(c);  // 0066DA01 pop ebx
        c.esp = c.esp + 0x30u;  // 0066DA02 add esp, 0x30
        return Ret(c);  // 0066DA05 ret
    }
    Push(c, 0x43800000u);  // 0066DA06 push 0x43800000
    Push(c, c.esi);  // 0066DA0B push esi
    CallAt(c, R32(0x922DF4u), 0x0066DA12);  // 0066DA0C call [0x00922DF4]
    c.edx = c.esp + 0x2Cu;  // 0066DA12 lea edx, [esp+0x2C]
    Push(c, c.esi);  // 0066DA16 push esi
    Push(c, c.edx);  // 0066DA17 push edx
    CallAt(c, R32(0x922B20u), 0x0066DA1E);  // 0066DA18 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0066DA1E mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 0066DA20 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0066DA24 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x28u;  // 0066DA27 lea ecx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.edx);  // 0066DA2B mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 0066DA2F mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0066DA32 push ecx
    Push(c, c.esi);  // 0066DA33 push esi
    W32(c.esp + 0x38u, c.eax);  // 0066DA34 mov [esp+0x38], eax
    CallAt(c, R32(0x922684u), 0x0066DA3E);  // 0066DA38 call [0x00922684]
    c.esp = c.esp + 0x18u;  // 0066DA3E add esp, 0x18
loc_0066DA41:
    c.ecx = R32(c.esp + 0x30u);  // 0066DA41 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 0066DA45 pop edi
    c.esi = Pop(c);  // 0066DA46 pop esi
    W32(c.fs_base, c.ecx);  // 0066DA47 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0066DA4E pop ebx
    c.esp = c.esp + 0x30u;  // 0066DA4F add esp, 0x30
    return Ret(c);  // 0066DA52 ret
}

// BroLvl_troina_GetEvent4Rubble (0066E220): calls Scr_GetEntArray ("event4_rubble"); sets the level object's byte +0x2C; in an SEH frame, its script strings released
void BroLvl_troina_GetEvent4Rubble(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0066E220 push 0xFFFFFFFF
    Push(c, 0x35967Au);  // 0066E222 push 0x35967A
    c.eax = R32(c.fs_base);  // 0066E227 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066E22D push eax
    W32(c.fs_base, c.esp);  // 0066E22E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0066E235 sub esp, 0x10
    Push(c, c.ebx);  // 0066E238 push ebx
    c.ebx = 0u;  // 0066E239 xor ebx, ebx
    W32(c.esp + 0x8u, c.ebx);  // 0066E23B mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 0066E23F mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0066E243 mov [esp+0x10], ebx
    Push(c, 0x813B94u);  // 0066E247 push 0x813B94
    c.ecx = c.esp + 0x8u;  // 0066E24C lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, c.ebx);  // 0066E250 mov [esp+0x20], ebx
    CallAt(c, 0x0011EB50, 0x0066E259);  // 0066E254 call 0x0011EB50
    c.ecx = R32(0x921F4Cu);  // 0066E259 mov ecx, [0x00921F4C]
    Push(c, c.ebx);  // 0066E25F push ebx
    c.ecx = c.ecx + 0x930u;  // 0066E260 add ecx, 0x930
    Push(c, c.ecx);  // 0066E266 push ecx
    c.eax = 0x2D36ED4Eu;  // 0066E267 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0066E26C push eax
    c.edx = c.esp + 0x10u;  // 0066E26D lea edx, [esp+0x10]
    Push(c, c.edx);  // 0066E271 push edx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0066E272 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011F5D0, 0x0066E27C);  // 0066E277 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0066E27C add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0066E27F lea ecx, [esp+0x04]
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 0066E283 mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x0066E28C);  // 0066E287 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0066E28C mov ecx, [esp+0x14]
    c.ebx = Pop(c);  // 0066E290 pop ebx
    W32(c.fs_base, c.ecx);  // 0066E291 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 0066E298 add esp, 0x1C
    return Ret(c);  // 0066E29B ret
}

// BroLvl_troina_SpawnRedShirts1 (0066E2A0): calls Scr_GetEntArray ("red_shirts_1"), DynArray_Resize, the script interface's GScr_ForceSpawn, DynArray_Resize, Scr_Free; sets the level object's byte +0x2C; in an SEH frame, its script strings released
void BroLvl_troina_SpawnRedShirts1(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0066E2A0 push 0xFFFFFFFF
    Push(c, 0x359694u);  // 0066E2A2 push 0x359694
    c.eax = R32(c.fs_base);  // 0066E2A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066E2AD push eax
    W32(c.fs_base, c.esp);  // 0066E2AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0066E2B5 sub esp, 0x10
    Push(c, c.ebp);  // 0066E2B8 push ebp
    c.ebp = 0u;  // 0066E2B9 xor ebp, ebp
    W32(c.esp + 0x8u, c.ebp);  // 0066E2BB mov [esp+0x08], ebp
    W32(c.esp + 0xCu, c.ebp);  // 0066E2BF mov [esp+0x0C], ebp
    W32(c.esp + 0x10u, c.ebp);  // 0066E2C3 mov [esp+0x10], ebp
    Push(c, 0x813F7Cu);  // 0066E2C7 push 0x813F7C
    c.ecx = c.esp + 0x8u;  // 0066E2CC lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, c.ebp);  // 0066E2D0 mov [esp+0x20], ebp
    CallAt(c, 0x0011EB50, 0x0066E2D9);  // 0066E2D4 call 0x0011EB50
    Push(c, c.ebp);  // 0066E2D9 push ebp
    c.ecx = c.esp + 0xCu;  // 0066E2DA lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0066E2DE push ecx
    c.eax = 0x2D36ED4Eu;  // 0066E2DF mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0066E2E4 push eax
    c.edx = c.esp + 0x10u;  // 0066E2E5 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0066E2E9 push edx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0066E2EA mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011F5D0, 0x0066E2F4);  // 0066E2EF call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0066E2F4 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0066E2F7 lea ecx, [esp+0x04]
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 0066E2FB mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x0066E305);  // 0066E300 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0066E305 mov ecx, [esp+0x10]
    c.eax = 0u;  // 0066E309 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 0066E30D setnle al
    if (c.eax == c.ebp) goto loc_0066E398;  // 0066E312 jz 0x0066E398
    Push(c, c.ebx);  // 0066E318 push ebx
    Push(c, c.esi);  // 0066E319 push esi
    Push(c, c.edi);  // 0066E31A push edi
    c.esi = 0x1u;  // 0066E31B mov esi, 0x01
loc_0066E320:
    c.eax = c.esi - 0x1u;  // 0066E320 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 0066E325 jnb 0x0066E32F
        c.eax = R32(c.esp + 0x14u);  // 0066E327 mov eax, [esp+0x14]
        c.eax = c.eax + c.ebp;  // 0066E32B add eax, ebp
        goto loc_0066E344;  // 0066E32D jmp 0x0066E344
    }
    c.ecx = c.esi + 0x3u;  // 0066E32F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0066E332 push ecx
    Push(c, c.esi);  // 0066E333 push esi
    c.ecx = c.esp + 0x1Cu;  // 0066E334 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0066E33D);  // 0066E338 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 0066E33D mov edx, [esp+0x14]
    c.eax = c.edx + c.ebp * 1;  // 0066E341 lea eax, [edx+ebp*1]
loc_0066E344:
    c.eax = R32(c.eax);  // 0066E344 mov eax, [eax]
    Push(c, 0x0u);  // 0066E346 push 0x00
    Push(c, c.eax);  // 0066E348 push eax
    CallAt(c, R32(0x922520u), 0x0066E34F);  // 0066E349 call [0x00922520]
    c.edi = R32(0x921F4Cu);  // 0066E34F mov edi, [0x00921F4C]
    c.ecx = R32(c.edi + 0x500u);  // 0066E355 mov ecx, [edi+0x500]
    c.edi = c.edi + 0x4F8u;  // 0066E35B add edi, 0x4F8
    c.ebx = c.eax;  // 0066E361 mov ebx, eax
    c.eax = c.esi - 0x1u;  // 0066E363 lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 0066E366 add esp, 0x08
    if (c.eax >= c.ecx) {  // 0066E36B jb 0x0066E379
        c.eax = c.esi + 0x3u;  // 0066E36D lea eax, [esi+0x03]
        Push(c, c.eax);  // 0066E370 push eax
        Push(c, c.esi);  // 0066E371 push esi
        c.ecx = c.edi;  // 0066E372 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0066E379);  // 0066E374 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0066E379 mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 0066E37B add eax, ebp
    c.esi = c.esi + 1u;  // 0066E37D inc esi
    W32(c.eax, c.ebx);  // 0066E37E mov [eax], ebx
    c.ecx = R32(c.esp + 0x1Cu);  // 0066E380 mov ecx, [esp+0x1C]
    c.eax = 0u;  // 0066E384 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 0066E386 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 0066E389 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0066E38E setl al
    if (c.eax != 0) goto loc_0066E320;  // 0066E393 jnz 0x0066E320
    c.edi = Pop(c);  // 0066E395 pop edi
    c.esi = Pop(c);  // 0066E396 pop esi
    c.ebx = Pop(c);  // 0066E397 pop ebx
loc_0066E398:
    c.eax = R32(c.esp + 0x8u);  // 0066E398 mov eax, [esp+0x08]
    ua = c.eax;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0066E39E mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebp = Pop(c);  // 0066E3A6 pop ebp
    if (ua != 0) {  // 0066E3A7 jz 0x0066E3B2
        Push(c, c.eax);  // 0066E3A9 push eax
        CallAt(c, 0x002F5E10, 0x0066E3AF);  // 0066E3AA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0066E3AF add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 0066E3B2 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0066E3B6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 0066E3BD add esp, 0x1C
    return Ret(c);  // 0066E3C0 ret
}

// BroLvl_troina_DeleteLevelEnts (00670610): calls DynArray_Resize (2 times), the script interface's GScr_Delete (4 times), a tail jump to the script interface's GScr_Delete
void BroLvl_troina_DeleteLevelEnts(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00670610 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x500u);  // 00670615 mov ecx, [eax+0x500]
    if (int32_t(c.ecx) <= 0) goto loc_006706AD;  // 0067061D jle 0x006706AD
    Push(c, c.ebx);  // 00670623 push ebx
    Push(c, c.ebp);  // 00670624 push ebp
    Push(c, c.esi);  // 00670625 push esi
    Push(c, c.edi);  // 00670626 push edi
    c.ebx = 0u;  // 00670627 xor ebx, ebx
    c.esi = 0x1u;  // 00670629 mov esi, 0x01
    c.edi = c.edi;  // 0067062E mov edi, edi
loc_00670630:
    c.edi = c.eax + 0x4F8u;  // 00670630 lea edi, [eax+0x4F8]
    c.eax = R32(c.edi + 0x8u);  // 00670636 mov eax, [edi+0x08]
    c.ebp = c.esi - 0x1u;  // 00670639 lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 0067063E jb 0x0067064C
        c.eax = c.esi + 0x3u;  // 00670640 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00670643 push eax
        Push(c, c.esi);  // 00670644 push esi
        c.ecx = c.edi;  // 00670645 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0067064C);  // 00670647 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0067064C mov eax, [edi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 0067064E mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00670651 add eax, ebx
    Push(c, c.ecx);  // 00670653 push ecx
    CallAt(c, R32(0x922214u), 0x0067065A);  // 00670654 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0067065A add esp, 0x04
    if (c.eax != 0) {  // 0067065F jz 0x00670693
        c.edi = R32(0x921F4Cu);  // 00670661 mov edi, [0x00921F4C]
        c.eax = R32(c.edi + 0x500u);  // 00670667 mov eax, [edi+0x500]
        c.edi = c.edi + 0x4F8u;  // 0067066D add edi, 0x4F8
        if (c.ebp >= c.eax) {  // 00670675 jb 0x00670683
            c.edx = c.esi + 0x3u;  // 00670677 lea edx, [esi+0x03]
            Push(c, c.edx);  // 0067067A push edx
            Push(c, c.esi);  // 0067067B push esi
            c.ecx = c.edi;  // 0067067C mov ecx, edi
            CallAt(c, 0x00015A90, 0x00670683);  // 0067067E call 0x00015A90
        }
        c.eax = R32(c.edi);  // 00670683 mov eax, [edi]
        c.eax = c.eax + c.ebx;  // 00670685 add eax, ebx
        c.eax = R32(c.eax);  // 00670687 mov eax, [eax]
        Push(c, c.eax);  // 00670689 push eax
        CallAt(c, R32(0x922540u), 0x00670690);  // 0067068A call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00670690 add esp, 0x04
    }
    c.eax = R32(0x921F4Cu);  // 00670693 mov eax, [0x00921F4C]
    c.edx = R32(c.eax + 0x500u);  // 00670698 mov edx, [eax+0x500]
    c.esi = c.esi + 1u;  // 0067069E inc esi
    c.ecx = c.esi - 0x1u;  // 0067069F lea ecx, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 006706A2 add ebx, 0x04
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_00670630;  // 006706A7 jl 0x00670630
    c.edi = Pop(c);  // 006706A9 pop edi
    c.esi = Pop(c);  // 006706AA pop esi
    c.ebp = Pop(c);  // 006706AB pop ebp
    c.ebx = Pop(c);  // 006706AC pop ebx
loc_006706AD:
    c.edx = R32(c.eax + 0x86Cu);  // 006706AD mov edx, [eax+0x86C]
    Push(c, c.edx);  // 006706B3 push edx
    CallAt(c, R32(0x922214u), 0x006706BA);  // 006706B4 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006706BA add esp, 0x04
    if (c.eax != 0) {  // 006706BF jz 0x006706D6
        c.eax = R32(0x921F4Cu);  // 006706C1 mov eax, [0x00921F4C]
        c.ecx = R32(c.eax + 0x86Cu);  // 006706C6 mov ecx, [eax+0x86C]
        Push(c, c.ecx);  // 006706CC push ecx
        CallAt(c, R32(0x922540u), 0x006706D3);  // 006706CD call [0x00922540]
        c.esp = c.esp + 0x4u;  // 006706D3 add esp, 0x04
    }
    c.edx = R32(0x921F4Cu);  // 006706D6 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x950u);  // 006706DC mov eax, [edx+0x950]
    Push(c, c.eax);  // 006706E2 push eax
    CallAt(c, R32(0x922214u), 0x006706E9);  // 006706E3 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006706E9 add esp, 0x04
    if (c.eax != 0) {  // 006706EE jz 0x00670706
        c.ecx = R32(0x921F4Cu);  // 006706F0 mov ecx, [0x00921F4C]
        c.edx = R32(c.ecx + 0x950u);  // 006706F6 mov edx, [ecx+0x950]
        Push(c, c.edx);  // 006706FC push edx
        CallAt(c, R32(0x922540u), 0x00670703);  // 006706FD call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00670703 add esp, 0x04
    }
    c.eax = R32(0x921F4Cu);  // 00670706 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8DCu);  // 0067070B mov ecx, [eax+0x8DC]
    Push(c, c.ecx);  // 00670711 push ecx
    CallAt(c, R32(0x922214u), 0x00670718);  // 00670712 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00670718 add esp, 0x04
    if (c.eax != 0) {  // 0067071D jz 0x00670735
        c.edx = R32(0x921F4Cu);  // 0067071F mov edx, [0x00921F4C]
        c.eax = R32(c.edx + 0x8DCu);  // 00670725 mov eax, [edx+0x8DC]
        Push(c, c.eax);  // 0067072B push eax
        CallAt(c, R32(0x922540u), 0x00670732);  // 0067072C call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00670732 add esp, 0x04
    }
    c.ecx = R32(0x921F4Cu);  // 00670735 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x880u);  // 0067073B mov edx, [ecx+0x880]
    Push(c, c.edx);  // 00670741 push edx
    CallAt(c, R32(0x922214u), 0x00670748);  // 00670742 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00670748 add esp, 0x04
    if (c.eax != 0) {  // 0067074D jz 0x00670764
        c.eax = R32(0x921F4Cu);  // 0067074F mov eax, [0x00921F4C]
        c.ecx = R32(c.eax + 0x880u);  // 00670754 mov ecx, [eax+0x880]
        W32(c.esp + 0x4u, c.ecx);  // 0067075A mov [esp+0x04], ecx
        return Jump(c, R32(0x922540u));  // 0067075E jmp [0x00922540]
    }
    return Ret(c);  // 00670764 ret
}

// BroLvl_troina_DeleteBlockadeGermans (00670F30): calls Scr_GetEntArray ("blockade_germans"), DynArray_Resize, the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("backdoor_axis"), the script interface's GScr_Delete, Scr_Free; sets the level object's byte +0x30; in an SEH frame, its script strings released
void BroLvl_troina_DeleteBlockadeGermans(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00670F30 push 0xFFFFFFFF
    Push(c, 0x3599A6u);  // 00670F32 push 0x3599A6
    c.eax = R32(c.fs_base);  // 00670F37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00670F3D push eax
    W32(c.fs_base, c.esp);  // 00670F3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00670F45 sub esp, 0x10
    Push(c, c.ebx);  // 00670F48 push ebx
    c.ebx = 0u;  // 00670F49 xor ebx, ebx
    Push(c, c.esi);  // 00670F4B push esi
    W32(c.esp + 0xCu, c.ebx);  // 00670F4C mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00670F50 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00670F54 mov [esp+0x14], ebx
    Push(c, 0x814254u);  // 00670F58 push 0x814254
    c.ecx = c.esp + 0xCu;  // 00670F5D lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 00670F61 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x00670F6A);  // 00670F65 call 0x0011EB50
    Push(c, c.ebx);  // 00670F6A push ebx
    c.ecx = c.esp + 0x10u;  // 00670F6B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00670F6F push ecx
    c.eax = 0x2D36ED4Eu;  // 00670F70 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00670F75 push eax
    c.edx = c.esp + 0x14u;  // 00670F76 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00670F7A push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00670F7B mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x00670F85);  // 00670F80 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00670F85 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00670F88 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00670F8C mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x00670F95);  // 00670F90 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00670F95 mov ecx, [esp+0x14]
    c.eax = 0u;  // 00670F99 xor eax, eax
    c.esi = 0u;  // 00670F9B xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00670F9F setnle al
    if (c.eax == c.ebx) goto loc_00670FE7;  // 00670FA4 jz 0x00670FE7
loc_00670FA6:
    if (c.esi < c.ecx) {  // 00670FA8 jnb 0x00670FB3
        c.eax = R32(c.esp + 0xCu);  // 00670FAA mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 00670FAE lea eax, [eax+esi*4]
        goto loc_00670FCB;  // 00670FB1 jmp 0x00670FCB
    }
    c.eax = c.esi + 0x1u;  // 00670FB3 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00670FB6 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00670FB9 push ecx
    Push(c, c.eax);  // 00670FBA push eax
    c.ecx = c.esp + 0x14u;  // 00670FBB lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x00670FC4);  // 00670FBF call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 00670FC4 mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 00670FC8 lea eax, [edx+esi*4]
loc_00670FCB:
    c.eax = R32(c.eax);  // 00670FCB mov eax, [eax]
    Push(c, c.eax);  // 00670FCD push eax
    CallAt(c, R32(0x922540u), 0x00670FD4);  // 00670FCE call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 00670FD4 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 00670FD8 add esp, 0x04
    c.esi = c.esi + 1u;  // 00670FDB inc esi
    c.eax = 0u;  // 00670FDC xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00670FE0 setl al
    if (c.eax != c.ebx) goto loc_00670FA6;  // 00670FE5 jnz 0x00670FA6
loc_00670FE7:
    Push(c, 0x8142D8u);  // 00670FE7 push 0x8142D8
    c.ecx = c.esp + 0xCu;  // 00670FEC lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00670FF5);  // 00670FF0 call 0x0011EB50
    Push(c, 0x1u);  // 00670FF5 push 0x01
    Push(c, c.ebx);  // 00670FF7 push ebx
    Push(c, c.ebx);  // 00670FF8 push ebx
    c.eax = c.esp + 0x14u;  // 00670FF9 lea eax, [esp+0x14]
    Push(c, 0x2D36ED4Eu);  // 00670FFD push 0x2D36ED4E
    Push(c, c.eax);  // 00671002 push eax
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 00671003 mov byte ptr [esp+0x34], 0x02
    CallAt(c, R32(0x9221C4u), 0x0067100E);  // 00671008 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0067100E add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00671011 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00671015 mov esi, eax
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00671017 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x00671020);  // 0067101B call 0x0011D640
    Push(c, c.esi);  // 00671020 push esi
    CallAt(c, R32(0x922214u), 0x00671027);  // 00671021 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00671027 add esp, 0x04
    if (c.eax != 0) {  // 0067102C jz 0x00671038
        Push(c, c.esi);  // 0067102E push esi
        CallAt(c, R32(0x922540u), 0x00671035);  // 0067102F call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00671035 add esp, 0x04
    }
    c.eax = R32(c.esp + 0xCu);  // 00671038 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 0067103C pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0067103F mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00671047 pop ebx
    if (ua != ub) {  // 00671048 jz 0x00671053
        Push(c, c.eax);  // 0067104A push eax
        CallAt(c, 0x002F5E10, 0x00671050);  // 0067104B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00671050 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 00671053 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00671057 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 0067105E add esp, 0x1C
    return Ret(c);  // 00671061 ret
}

// BroLvl_troina_Event5Wave1 (00672210): calls Scr_GetEntArray ("event5_wave1a_guys"), DynArray_Resize, the script interface's GScr_Delete, Scr_GetEntArray ("event5_wave1b_guys"), DynArray_Resize, the script interface's GScr_Delete, Scr_GetEntArray ("event5_wave1c_guys"), DynArray_Resize, the script interface's GScr_Delete, Scr_Free; sets the level object's byte +0x30; in an SEH frame, its script strings released
void BroLvl_troina_Event5Wave1(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00672210 push 0xFFFFFFFF
    Push(c, 0x359AF6u);  // 00672212 push 0x359AF6
    c.eax = R32(c.fs_base);  // 00672217 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067221D push eax
    W32(c.fs_base, c.esp);  // 0067221E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00672225 sub esp, 0x10
    Push(c, c.ebx);  // 00672228 push ebx
    c.ebx = 0u;  // 00672229 xor ebx, ebx
    Push(c, c.esi);  // 0067222B push esi
    W32(c.esp + 0xCu, c.ebx);  // 0067222C mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00672230 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00672234 mov [esp+0x14], ebx
    Push(c, 0x8144F0u);  // 00672238 push 0x8144F0
    c.ecx = c.esp + 0xCu;  // 0067223D lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 00672241 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x0067224A);  // 00672245 call 0x0011EB50
    Push(c, c.ebx);  // 0067224A push ebx
    c.ecx = c.esp + 0x10u;  // 0067224B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0067224F push ecx
    c.eax = 0x2D36ED4Eu;  // 00672250 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00672255 push eax
    c.edx = c.esp + 0x14u;  // 00672256 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0067225A push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0067225B mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x00672265);  // 00672260 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00672265 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00672268 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0067226C mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x00672275);  // 00672270 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00672275 mov ecx, [esp+0x14]
    c.eax = 0u;  // 00672279 xor eax, eax
    c.esi = 0u;  // 0067227B xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0067227F setnle al
    if (c.eax == c.ebx) goto loc_006722C7;  // 00672284 jz 0x006722C7
loc_00672286:
    if (c.esi < c.ecx) {  // 00672288 jnb 0x00672293
        c.eax = R32(c.esp + 0xCu);  // 0067228A mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 0067228E lea eax, [eax+esi*4]
        goto loc_006722AB;  // 00672291 jmp 0x006722AB
    }
    c.eax = c.esi + 0x1u;  // 00672293 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00672296 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00672299 push ecx
    Push(c, c.eax);  // 0067229A push eax
    c.ecx = c.esp + 0x14u;  // 0067229B lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x006722A4);  // 0067229F call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 006722A4 mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 006722A8 lea eax, [edx+esi*4]
loc_006722AB:
    c.eax = R32(c.eax);  // 006722AB mov eax, [eax]
    Push(c, c.eax);  // 006722AD push eax
    CallAt(c, R32(0x922540u), 0x006722B4);  // 006722AE call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 006722B4 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 006722B8 add esp, 0x04
    c.esi = c.esi + 1u;  // 006722BB inc esi
    c.eax = 0u;  // 006722BC xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006722C0 setl al
    if (c.eax != c.ebx) goto loc_00672286;  // 006722C5 jnz 0x00672286
loc_006722C7:
    Push(c, 0x8144DCu);  // 006722C7 push 0x8144DC
    c.ecx = c.esp + 0xCu;  // 006722CC lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006722D5);  // 006722D0 call 0x0011EB50
    Push(c, c.ebx);  // 006722D5 push ebx
    c.ecx = c.esp + 0x10u;  // 006722D6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006722DA push ecx
    c.eax = 0x2D36ED4Eu;  // 006722DB mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006722E0 push eax
    c.edx = c.esp + 0x14u;  // 006722E1 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006722E5 push edx
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 006722E6 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011F5D0, 0x006722F0);  // 006722EB call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006722F0 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006722F3 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006722F7 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x00672300);  // 006722FB call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00672300 mov ecx, [esp+0x14]
    c.eax = 0u;  // 00672304 xor eax, eax
    c.esi = 0u;  // 00672306 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0067230A setnle al
    if (c.eax == c.ebx) goto loc_00672352;  // 0067230F jz 0x00672352
loc_00672311:
    if (c.esi < c.ecx) {  // 00672313 jnb 0x0067231E
        c.eax = R32(c.esp + 0xCu);  // 00672315 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 00672319 lea eax, [eax+esi*4]
        goto loc_00672336;  // 0067231C jmp 0x00672336
    }
    c.eax = c.esi + 0x1u;  // 0067231E lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00672321 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00672324 push ecx
    Push(c, c.eax);  // 00672325 push eax
    c.ecx = c.esp + 0x14u;  // 00672326 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x0067232F);  // 0067232A call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 0067232F mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 00672333 lea eax, [edx+esi*4]
loc_00672336:
    c.eax = R32(c.eax);  // 00672336 mov eax, [eax]
    Push(c, c.eax);  // 00672338 push eax
    CallAt(c, R32(0x922540u), 0x0067233F);  // 00672339 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 0067233F mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 00672343 add esp, 0x04
    c.esi = c.esi + 1u;  // 00672346 inc esi
    c.eax = 0u;  // 00672347 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0067234B setl al
    if (c.eax != c.ebx) goto loc_00672311;  // 00672350 jnz 0x00672311
loc_00672352:
    Push(c, 0x8144C8u);  // 00672352 push 0x8144C8
    c.ecx = c.esp + 0xCu;  // 00672357 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00672360);  // 0067235B call 0x0011EB50
    Push(c, c.ebx);  // 00672360 push ebx
    c.ecx = c.esp + 0x10u;  // 00672361 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00672365 push ecx
    c.eax = 0x2D36ED4Eu;  // 00672366 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0067236B push eax
    c.edx = c.esp + 0x14u;  // 0067236C lea edx, [esp+0x14]
    Push(c, c.edx);  // 00672370 push edx
    W8(c.esp + 0x30u, uint8_t(0x3u));  // 00672371 mov byte ptr [esp+0x30], 0x03
    CallAt(c, 0x0011F5D0, 0x0067237B);  // 00672376 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0067237B add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0067237E lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00672382 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x0067238B);  // 00672386 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0067238B mov ecx, [esp+0x14]
    c.eax = 0u;  // 0067238F xor eax, eax
    c.esi = 0u;  // 00672391 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00672395 setnle al
    if (c.eax == c.ebx) goto loc_006723E1;  // 0067239A jz 0x006723E1
    c.esp = c.esp;  // 0067239C lea esp, [esp]
loc_006723A0:
    if (c.esi < c.ecx) {  // 006723A2 jnb 0x006723AD
        c.eax = R32(c.esp + 0xCu);  // 006723A4 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 006723A8 lea eax, [eax+esi*4]
        goto loc_006723C5;  // 006723AB jmp 0x006723C5
    }
    c.eax = c.esi + 0x1u;  // 006723AD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006723B0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006723B3 push ecx
    Push(c, c.eax);  // 006723B4 push eax
    c.ecx = c.esp + 0x14u;  // 006723B5 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x006723BE);  // 006723B9 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 006723BE mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 006723C2 lea eax, [edx+esi*4]
loc_006723C5:
    c.eax = R32(c.eax);  // 006723C5 mov eax, [eax]
    Push(c, c.eax);  // 006723C7 push eax
    CallAt(c, R32(0x922540u), 0x006723CE);  // 006723C8 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 006723CE mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 006723D2 add esp, 0x04
    c.esi = c.esi + 1u;  // 006723D5 inc esi
    c.eax = 0u;  // 006723D6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006723DA setl al
    if (c.eax != c.ebx) goto loc_006723A0;  // 006723DF jnz 0x006723A0
loc_006723E1:
    c.eax = R32(c.esp + 0xCu);  // 006723E1 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 006723E5 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006723E8 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 006723F0 pop ebx
    if (ua != ub) {  // 006723F1 jz 0x006723FC
        Push(c, c.eax);  // 006723F3 push eax
        CallAt(c, 0x002F5E10, 0x006723F9);  // 006723F4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006723F9 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 006723FC mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00672400 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00672407 add esp, 0x1C
    return Ret(c);  // 0067240A ret
}

// BroLvl_troina_Notify560BC909_Flag93F (00672410): calls the script interface's Scr_QueueNotify, BroLvl_troina_Event5Wave1 (notify hash 0x560BC909); sets the level object's byte +0x93F
void BroLvl_troina_Notify560BC909_Flag93F(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00672410 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00672417 jz 0x0067241E
        c.eax = c.eax + 0x4u;  // 00672419 add eax, 0x04
        goto loc_00672420;  // 0067241C jmp 0x00672420
    }
    c.eax = 0u;  // 0067241E xor eax, eax
loc_00672420:
    c.eax = R32(c.eax);  // 00672420 mov eax, [eax]
    Push(c, 0x560BC909u);  // 00672422 push 0x560BC909
    Push(c, c.eax);  // 00672427 push eax
    CallAt(c, R32(0x9221A4u), 0x0067242E);  // 00672428 call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 0067242E mov ecx, [0x00921F4C]
    W8(c.ecx + 0x93Fu, uint8_t(0x1u));  // 00672434 mov byte ptr [ecx+0x93F], 0x01
    c.edx = R32(0x921F4Cu);  // 0067243B mov edx, [0x00921F4C]
    c.ecx = R32(c.edx + 0x4u);  // 00672441 mov ecx, [edx+0x04]
    c.esp = c.esp + 0x4u;  // 00672444 add esp, 0x04
    c.eax = c.esp;  // 00672447 mov eax, esp
    W32(c.eax, c.ecx);  // 00672449 mov [eax], ecx
    CallAt(c, 0x00672210, 0x00672450);  // 0067244B call 0x00672210
    c.ecx = Pop(c);  // 00672450 pop ecx
    return Ret(c);  // 00672451 ret
}

// BroLvl_troina_AlliesFriendlyWave (006725D0): calls the script interface's GScr_GetAI ("allies"), DynArray_Resize, ScrField_hed6f4ccc, DynArray_Resize, ScrField_hed6f4ccc, DynArray_Resize, 0x662250, DynArray_Resize, the script interface's GScr_SetGoalEntity, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free (2 times); sets the level object's bytes +0x30, +0x2C; threads of BroLvl_troina_DenleyShot; in an SEH frame, its script strings released
void BroLvl_troina_AlliesFriendlyWave(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006725D0 push 0xFFFFFFFF
    Push(c, 0x359B3Au);  // 006725D2 push 0x359B3A
    c.eax = R32(c.fs_base);  // 006725D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006725DD push eax
    W32(c.fs_base, c.esp);  // 006725DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006725E5 sub esp, 0x14
    Push(c, c.ebx);  // 006725E8 push ebx
    Push(c, c.ebp);  // 006725E9 push ebp
    Push(c, c.esi);  // 006725EA push esi
    Push(c, c.edi);  // 006725EB push edi
    c.edi = 0u;  // 006725EC xor edi, edi
    W32(c.esp + 0x2Cu, c.edi);  // 006725EE mov [esp+0x2C], edi
    W32(c.esp + 0x18u, c.edi);  // 006725F2 mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 006725F6 mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 006725FA mov [esp+0x20], edi
    c.eax = R32(0x921F4Cu);  // 006725FE mov eax, [0x00921F4C]
    Push(c, 0x832084u);  // 00672603 push 0x832084
    c.ecx = c.esp + 0x14u;  // 00672608 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0067260C mov byte ptr [esp+0x30], 0x01
    W32(c.eax + 0xF8u, c.edi);  // 00672611 mov [eax+0xF8], edi
    CallAt(c, 0x0011EB50, 0x0067261C);  // 00672617 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 0067261C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00672620 push ecx
    c.edx = c.esp + 0x1Cu;  // 00672621 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00672625 push edx
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 00672626 mov byte ptr [esp+0x34], 0x02
    CallAt(c, R32(0x9223D0u), 0x00672631);  // 0067262B call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 00672631 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00672634 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 00672638 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D640, 0x00672642);  // 0067263D call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 00672642 mov eax, [esp+0x20]
    c.ecx = 0u;  // 00672646 xor ecx, ecx
    c.esi = 0u;  // 00672648 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 0067264C setnle cl
    if (c.ecx == c.edi) goto loc_006726AC;  // 00672651 jz 0x006726AC
loc_00672653:
    if (c.esi < c.eax) {  // 00672655 jnb 0x00672660
        c.eax = R32(c.esp + 0x18u);  // 00672657 mov eax, [esp+0x18]
        c.eax = c.eax + c.esi * 4;  // 0067265B lea eax, [eax+esi*4]
        goto loc_00672678;  // 0067265E jmp 0x00672678
    }
    c.eax = c.esi + 0x1u;  // 00672660 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00672663 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00672666 push ecx
    Push(c, c.eax);  // 00672667 push eax
    c.ecx = c.esp + 0x20u;  // 00672668 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00672671);  // 0067266C call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00672671 mov edx, [esp+0x18]
    c.eax = c.edx + c.esi * 4;  // 00672675 lea eax, [edx+esi*4]
loc_00672678:
    c.eax = R32(c.eax);  // 00672678 mov eax, [eax]
    Push(c, c.ecx);  // 0067267A push ecx
    c.ecx = c.esp;  // 0067267B mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0067267D mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 00672681 mov [ecx], eax
    CallAt(c, 0x001929D0, 0x00672688);  // 00672683 call 0x001929D0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00672688 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0067268A add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 0067268F jz 0x0067269C
        c.eax = R32(0x921F4Cu);  // 00672691 mov eax, [0x00921F4C]
        W32(c.eax + 0xF8u, R32(c.eax + 0xF8u) + 1u);  // 00672696 inc [eax+0xF8]
    }
    c.eax = R32(c.esp + 0x20u);  // 0067269C mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 006726A0 inc esi
    c.ecx = 0u;  // 006726A1 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 006726A5 setl cl
    if (c.ecx != c.edi) goto loc_00672653;  // 006726AA jnz 0x00672653
loc_006726AC:
    c.ebx = R32(c.esp + 0x40u);  // 006726AC mov ebx, [esp+0x40]
    c.eax = 0u;  // 006726B0 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(c.edi)) ? 1u : 0u);  // 006726B4 setnle al
    if (c.eax == c.edi) goto loc_00672864;  // 006726B9 jz 0x00672864
    c.ebp = 0u;  // 006726BF xor ebp, ebp
    c.esi = 0x1u;  // 006726C1 mov esi, 0x01
    goto loc_006726D0;  // 006726C6 jmp 0x006726D0
loc_006726D0:
    c.ecx = R32(0x921F4Cu);  // 006726D0 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x158u);  // 006726D6 mov eax, [ecx+0x158]
    c.eax = c.eax - R32(c.ecx + 0xF8u);  // 006726DC sub eax, [ecx+0xF8]
    c.ecx = 0u;  // 006726E2 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 006726E6 setnle cl
    if (c.ecx == c.edi) goto loc_006727CF;  // 006726EB jz 0x006727CF
    c.eax = c.esi - 0x1u;  // 006726F1 lea eax, [esi-0x01]
    if (c.eax < c.ebx) {  // 006726F6 jnb 0x00672701
        c.ecx = R32(c.esp + 0x38u);  // 006726F8 mov ecx, [esp+0x38]
        c.edi = c.ecx + c.ebp * 1;  // 006726FC lea edi, [ecx+ebp*1]
        goto loc_00672716;  // 006726FF jmp 0x00672716
    }
    c.edx = c.esi + 0x3u;  // 00672701 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00672704 push edx
    Push(c, c.esi);  // 00672705 push esi
    c.ecx = c.esp + 0x40u;  // 00672706 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x0067270F);  // 0067270A call 0x00015A90
    c.eax = R32(c.esp + 0x38u);  // 0067270F mov eax, [esp+0x38]
    c.edi = c.eax + c.ebp * 1;  // 00672713 lea edi, [eax+ebp*1]
loc_00672716:
    Push(c, c.ecx);  // 00672716 push ecx
    c.eax = c.edi;  // 00672717 mov eax, edi
    c.edx = R32(c.eax);  // 00672719 mov edx, [eax]
    c.ecx = c.esp;  // 0067271B mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0067271D mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 00672721 mov [ecx], edx
    CallAt(c, 0x001929D0, 0x00672728);  // 00672723 call 0x001929D0
    W8(c.eax, uint8_t(0x1u));  // 00672728 mov byte ptr [eax], 0x01
    c.eax = R32(0x921F4Cu);  // 0067272B mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 00672730 add esp, 0x04
    if (c.eax != 0) {  // 00672735 jz 0x0067273C
        c.ebx = c.eax + 0x4u;  // 00672737 lea ebx, [eax+0x04]
        goto loc_0067273E;  // 0067273A jmp 0x0067273E
    }
    c.ebx = 0u;  // 0067273C xor ebx, ebx
loc_0067273E:
    c.ecx = R32(c.esp + 0x40u);  // 0067273E mov ecx, [esp+0x40]
    c.eax = c.esi - 0x1u;  // 00672742 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00672747 jb 0x0067275E
        c.eax = c.esi + 0x3u;  // 00672749 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0067274C push eax
        Push(c, c.esi);  // 0067274D push esi
        c.ecx = c.esp + 0x40u;  // 0067274E lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x00672757);  // 00672752 call 0x00015A90
        c.ecx = R32(c.esp + 0x38u);  // 00672757 mov ecx, [esp+0x38]
        c.edi = c.ecx + c.ebp * 1;  // 0067275B lea edi, [ecx+ebp*1]
    }
    Push(c, c.ecx);  // 0067275E push ecx
    c.eax = c.edi;  // 0067275F mov eax, edi
    c.edx = R32(c.eax);  // 00672761 mov edx, [eax]
    c.ecx = c.esp;  // 00672763 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00672765 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00672769 push ecx
    W32(c.ecx, c.edx);  // 0067276A mov [ecx], edx
    c.ecx = R32(c.ebx);  // 0067276C mov ecx, [ebx]
    c.eax = c.esp;  // 0067276E mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00672770 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00672774 mov [eax], ecx
    CallAt(c, 0x00662250, 0x0067277B);  // 00672776 call 0x00662250
    c.ecx = R32(c.esp + 0x48u);  // 0067277B mov ecx, [esp+0x48]
    c.eax = c.esi - 0x1u;  // 0067277F lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 00672782 add esp, 0x08
    if (c.eax >= c.ecx) {  // 00672787 jb 0x0067279E
        c.edx = c.esi + 0x3u;  // 00672789 lea edx, [esi+0x03]
        Push(c, c.edx);  // 0067278C push edx
        Push(c, c.esi);  // 0067278D push esi
        c.ecx = c.esp + 0x40u;  // 0067278E lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x00672797);  // 00672792 call 0x00015A90
        c.eax = R32(c.esp + 0x38u);  // 00672797 mov eax, [esp+0x38]
        c.edi = c.eax + c.ebp * 1;  // 0067279B lea edi, [eax+ebp*1]
    }
    c.ecx = R32(0x921F4Cu);  // 0067279E mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x8E8u);  // 006727A4 mov eax, [ecx+0x8E8]
    c.edi = R32(c.edi);  // 006727AA mov edi, [edi]
    Push(c, c.eax);  // 006727AC push eax
    Push(c, c.edi);  // 006727AD push edi
    CallAt(c, R32(0x92268Cu), 0x006727B4);  // 006727AE call [0x0092268C]
    c.eax = R32(0x921F4Cu);  // 006727B4 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0xF8u);  // 006727B9 mov ecx, [eax+0xF8]
    c.ebx = R32(c.esp + 0x48u);  // 006727BF mov ebx, [esp+0x48]
    c.esp = c.esp + 0x8u;  // 006727C3 add esp, 0x08
    c.ecx = c.ecx + 1u;  // 006727C6 inc ecx
    W32(c.eax + 0xF8u, c.ecx);  // 006727C7 mov [eax+0xF8], ecx
    goto loc_0067284C;  // 006727CD jmp 0x0067284C
loc_006727CF:
    c.ecx = c.esi;  // 006727CF mov ecx, esi
    c.ecx = c.ecx - c.eax;  // 006727D1 sub ecx, eax
    c.edx = c.esi - 0x1u;  // 006727D3 lea edx, [esi-0x01]
    ua = c.edx; ub = c.ebx;
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 006727D8 cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB98u));  // 006727DC mulss xmm0, [0x0083EB98]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006727E4 movss [esp+0x10], xmm0
    if (ua < ub) {  // 006727EA jnb 0x006727F4
        c.eax = R32(c.esp + 0x38u);  // 006727EC mov eax, [esp+0x38]
        c.eax = c.eax + c.ebp;  // 006727F0 add eax, ebp
        goto loc_0067280D;  // 006727F2 jmp 0x0067280D
    }
    c.ecx = c.esi + 0x3u;  // 006727F4 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006727F7 push ecx
    Push(c, c.esi);  // 006727F8 push esi
    c.ecx = c.esp + 0x40u;  // 006727F9 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x00672802);  // 006727FD call 0x00015A90
    c.edx = R32(c.esp + 0x38u);  // 00672802 mov edx, [esp+0x38]
    c.ebx = R32(c.esp + 0x40u);  // 00672806 mov ebx, [esp+0x40]
    c.eax = c.edx + c.ebp * 1;  // 0067280A lea eax, [edx+ebp*1]
loc_0067280D:
    c.edi = R32(c.eax);  // 0067280D mov edi, [eax]
    Push(c, 0x10u);  // 0067280F push 0x10
    CallAt(c, R32(0x922928u), 0x00672817);  // 00672811 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00672817 add esp, 0x04
    if (c.eax != 0) {  // 0067281C jz 0x00672837
        c.ecx = R32(c.esp + 0x10u);  // 0067281E mov ecx, [esp+0x10]
        W32(c.eax, 0x7F4A70u);  // 00672822 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x667AB0u);  // 00672828 mov dword ptr [eax+0x04], 0x667AB0
        W32(c.eax + 0x8u, c.edi);  // 0067282F mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 00672832 mov [eax+0x0C], ecx
        goto loc_00672839;  // 00672835 jmp 0x00672839
    }
    c.eax = 0u;  // 00672837 xor eax, eax
loc_00672839:
    Push(c, 0x0u);  // 00672839 push 0x00
    Push(c, c.eax);  // 0067283B push eax
    Push(c, c.edi);  // 0067283C push edi
    Push(c, 0x0u);  // 0067283D push 0x00
    Push(c, 0x0u);  // 0067283F push 0x00
    Push(c, 0x0u);  // 00672841 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00672849);  // 00672843 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00672849 add esp, 0x18
loc_0067284C:
    c.esi = c.esi + 1u;  // 0067284C inc esi
    c.eax = 0u;  // 0067284D xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 0067284F add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 00672852 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ebx)) ? 1u : 0u);  // 00672857 setl al
    c.edi = 0u;  // 0067285A xor edi, edi
    if (c.eax != 0) goto loc_006726D0;  // 0067285E jnz 0x006726D0
loc_00672864:
    c.eax = R32(c.esp + 0x18u);  // 00672864 mov eax, [esp+0x18]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 0067286A mov byte ptr [esp+0x2C], 0x00
    if (ua != ub) {  // 0067286F jz 0x0067287A
        Push(c, c.eax);  // 00672871 push eax
        CallAt(c, 0x002F5E10, 0x00672877);  // 00672872 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00672877 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x38u);  // 0067287A mov eax, [esp+0x38]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00672880 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != ub) {  // 00672888 jz 0x00672893
        Push(c, c.eax);  // 0067288A push eax
        CallAt(c, 0x002F5E10, 0x00672890);  // 0067288B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00672890 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 00672893 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 00672897 pop edi
    c.esi = Pop(c);  // 00672898 pop esi
    c.ebp = Pop(c);  // 00672899 pop ebp
    W32(c.fs_base, c.ecx);  // 0067289A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006728A1 pop ebx
    c.esp = c.esp + 0x20u;  // 006728A2 add esp, 0x20
    return Ret(c);  // 006728A5 ret
}

// BroLvl_troina_AlliesFriendlyWaveLoop (006726C8): calls DynArray_Resize, ScrField_hed6f4ccc, DynArray_Resize, 0x662250, DynArray_Resize, the script interface's GScr_SetGoalEntity, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free (2 times); threads of BroLvl_troina_DenleyShot; in an SEH frame, its script strings released
void BroLvl_troina_AlliesFriendlyWaveLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 006726C8 lea esp, [esp]
loc_006726D0:
    c.ecx = R32(0x921F4Cu);  // 006726D0 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x158u);  // 006726D6 mov eax, [ecx+0x158]
    c.eax = c.eax - R32(c.ecx + 0xF8u);  // 006726DC sub eax, [ecx+0xF8]
    c.ecx = 0u;  // 006726E2 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 006726E6 setnle cl
    if (c.ecx == c.edi) goto loc_006727CF;  // 006726EB jz 0x006727CF
    c.eax = c.esi - 0x1u;  // 006726F1 lea eax, [esi-0x01]
    if (c.eax < c.ebx) {  // 006726F6 jnb 0x00672701
        c.ecx = R32(c.esp + 0x38u);  // 006726F8 mov ecx, [esp+0x38]
        c.edi = c.ecx + c.ebp * 1;  // 006726FC lea edi, [ecx+ebp*1]
        goto loc_00672716;  // 006726FF jmp 0x00672716
    }
    c.edx = c.esi + 0x3u;  // 00672701 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00672704 push edx
    Push(c, c.esi);  // 00672705 push esi
    c.ecx = c.esp + 0x40u;  // 00672706 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x0067270F);  // 0067270A call 0x00015A90
    c.eax = R32(c.esp + 0x38u);  // 0067270F mov eax, [esp+0x38]
    c.edi = c.eax + c.ebp * 1;  // 00672713 lea edi, [eax+ebp*1]
loc_00672716:
    Push(c, c.ecx);  // 00672716 push ecx
    c.eax = c.edi;  // 00672717 mov eax, edi
    c.edx = R32(c.eax);  // 00672719 mov edx, [eax]
    c.ecx = c.esp;  // 0067271B mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0067271D mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 00672721 mov [ecx], edx
    CallAt(c, 0x001929D0, 0x00672728);  // 00672723 call 0x001929D0
    W8(c.eax, uint8_t(0x1u));  // 00672728 mov byte ptr [eax], 0x01
    c.eax = R32(0x921F4Cu);  // 0067272B mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 00672730 add esp, 0x04
    if (c.eax != 0) {  // 00672735 jz 0x0067273C
        c.ebx = c.eax + 0x4u;  // 00672737 lea ebx, [eax+0x04]
        goto loc_0067273E;  // 0067273A jmp 0x0067273E
    }
    c.ebx = 0u;  // 0067273C xor ebx, ebx
loc_0067273E:
    c.ecx = R32(c.esp + 0x40u);  // 0067273E mov ecx, [esp+0x40]
    c.eax = c.esi - 0x1u;  // 00672742 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00672747 jb 0x0067275E
        c.eax = c.esi + 0x3u;  // 00672749 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0067274C push eax
        Push(c, c.esi);  // 0067274D push esi
        c.ecx = c.esp + 0x40u;  // 0067274E lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x00672757);  // 00672752 call 0x00015A90
        c.ecx = R32(c.esp + 0x38u);  // 00672757 mov ecx, [esp+0x38]
        c.edi = c.ecx + c.ebp * 1;  // 0067275B lea edi, [ecx+ebp*1]
    }
    Push(c, c.ecx);  // 0067275E push ecx
    c.eax = c.edi;  // 0067275F mov eax, edi
    c.edx = R32(c.eax);  // 00672761 mov edx, [eax]
    c.ecx = c.esp;  // 00672763 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00672765 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00672769 push ecx
    W32(c.ecx, c.edx);  // 0067276A mov [ecx], edx
    c.ecx = R32(c.ebx);  // 0067276C mov ecx, [ebx]
    c.eax = c.esp;  // 0067276E mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00672770 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00672774 mov [eax], ecx
    CallAt(c, 0x00662250, 0x0067277B);  // 00672776 call 0x00662250
    c.ecx = R32(c.esp + 0x48u);  // 0067277B mov ecx, [esp+0x48]
    c.eax = c.esi - 0x1u;  // 0067277F lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 00672782 add esp, 0x08
    if (c.eax >= c.ecx) {  // 00672787 jb 0x0067279E
        c.edx = c.esi + 0x3u;  // 00672789 lea edx, [esi+0x03]
        Push(c, c.edx);  // 0067278C push edx
        Push(c, c.esi);  // 0067278D push esi
        c.ecx = c.esp + 0x40u;  // 0067278E lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x00672797);  // 00672792 call 0x00015A90
        c.eax = R32(c.esp + 0x38u);  // 00672797 mov eax, [esp+0x38]
        c.edi = c.eax + c.ebp * 1;  // 0067279B lea edi, [eax+ebp*1]
    }
    c.ecx = R32(0x921F4Cu);  // 0067279E mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x8E8u);  // 006727A4 mov eax, [ecx+0x8E8]
    c.edi = R32(c.edi);  // 006727AA mov edi, [edi]
    Push(c, c.eax);  // 006727AC push eax
    Push(c, c.edi);  // 006727AD push edi
    CallAt(c, R32(0x92268Cu), 0x006727B4);  // 006727AE call [0x0092268C]
    c.eax = R32(0x921F4Cu);  // 006727B4 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0xF8u);  // 006727B9 mov ecx, [eax+0xF8]
    c.ebx = R32(c.esp + 0x48u);  // 006727BF mov ebx, [esp+0x48]
    c.esp = c.esp + 0x8u;  // 006727C3 add esp, 0x08
    c.ecx = c.ecx + 1u;  // 006727C6 inc ecx
    W32(c.eax + 0xF8u, c.ecx);  // 006727C7 mov [eax+0xF8], ecx
    goto loc_0067284C;  // 006727CD jmp 0x0067284C
loc_006727CF:
    c.ecx = c.esi;  // 006727CF mov ecx, esi
    c.ecx = c.ecx - c.eax;  // 006727D1 sub ecx, eax
    c.edx = c.esi - 0x1u;  // 006727D3 lea edx, [esi-0x01]
    ua = c.edx; ub = c.ebx;
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 006727D8 cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB98u));  // 006727DC mulss xmm0, [0x0083EB98]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006727E4 movss [esp+0x10], xmm0
    if (ua < ub) {  // 006727EA jnb 0x006727F4
        c.eax = R32(c.esp + 0x38u);  // 006727EC mov eax, [esp+0x38]
        c.eax = c.eax + c.ebp;  // 006727F0 add eax, ebp
        goto loc_0067280D;  // 006727F2 jmp 0x0067280D
    }
    c.ecx = c.esi + 0x3u;  // 006727F4 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006727F7 push ecx
    Push(c, c.esi);  // 006727F8 push esi
    c.ecx = c.esp + 0x40u;  // 006727F9 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x00672802);  // 006727FD call 0x00015A90
    c.edx = R32(c.esp + 0x38u);  // 00672802 mov edx, [esp+0x38]
    c.ebx = R32(c.esp + 0x40u);  // 00672806 mov ebx, [esp+0x40]
    c.eax = c.edx + c.ebp * 1;  // 0067280A lea eax, [edx+ebp*1]
loc_0067280D:
    c.edi = R32(c.eax);  // 0067280D mov edi, [eax]
    Push(c, 0x10u);  // 0067280F push 0x10
    CallAt(c, R32(0x922928u), 0x00672817);  // 00672811 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00672817 add esp, 0x04
    if (c.eax != 0) {  // 0067281C jz 0x00672837
        c.ecx = R32(c.esp + 0x10u);  // 0067281E mov ecx, [esp+0x10]
        W32(c.eax, 0x7F4A70u);  // 00672822 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x667AB0u);  // 00672828 mov dword ptr [eax+0x04], 0x667AB0
        W32(c.eax + 0x8u, c.edi);  // 0067282F mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 00672832 mov [eax+0x0C], ecx
        goto loc_00672839;  // 00672835 jmp 0x00672839
    }
    c.eax = 0u;  // 00672837 xor eax, eax
loc_00672839:
    Push(c, 0x0u);  // 00672839 push 0x00
    Push(c, c.eax);  // 0067283B push eax
    Push(c, c.edi);  // 0067283C push edi
    Push(c, 0x0u);  // 0067283D push 0x00
    Push(c, 0x0u);  // 0067283F push 0x00
    Push(c, 0x0u);  // 00672841 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00672849);  // 00672843 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00672849 add esp, 0x18
loc_0067284C:
    c.esi = c.esi + 1u;  // 0067284C inc esi
    c.eax = 0u;  // 0067284D xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 0067284F add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 00672852 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ebx)) ? 1u : 0u);  // 00672857 setl al
    c.edi = 0u;  // 0067285A xor edi, edi
    if (c.eax != 0) goto loc_006726D0;  // 0067285E jnz 0x006726D0
    c.eax = R32(c.esp + 0x18u);  // 00672864 mov eax, [esp+0x18]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 0067286A mov byte ptr [esp+0x2C], 0x00
    if (ua != ub) {  // 0067286F jz 0x0067287A
        Push(c, c.eax);  // 00672871 push eax
        CallAt(c, 0x002F5E10, 0x00672877);  // 00672872 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00672877 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x38u);  // 0067287A mov eax, [esp+0x38]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00672880 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != ub) {  // 00672888 jz 0x00672893
        Push(c, c.eax);  // 0067288A push eax
        CallAt(c, 0x002F5E10, 0x00672890);  // 0067288B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00672890 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 00672893 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 00672897 pop edi
    c.esi = Pop(c);  // 00672898 pop esi
    c.ebp = Pop(c);  // 00672899 pop ebp
    W32(c.fs_base, c.ecx);  // 0067289A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006728A1 pop ebx
    c.esp = c.esp + 0x20u;  // 006728A2 add esp, 0x20
    return Ret(c);  // 006728A5 ret
}

// BroLvl_troina_DamageAliveInArray (00673420): calls Scr_GetEntArray, DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_Free; sets the level object's byte +0x44; in an SEH frame, its script strings released
void BroLvl_troina_DamageAliveInArray(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00673420 push 0xFFFFFFFF
    Push(c, 0x359C26u);  // 00673422 push 0x359C26
    c.eax = R32(c.fs_base);  // 00673427 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067342D push eax
    W32(c.fs_base, c.esp);  // 0067342E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00673435 sub esp, 0x28
    Push(c, c.ebx);  // 00673438 push ebx
    c.ebx = 0u;  // 00673439 xor ebx, ebx
    W32(c.esp + 0x34u, c.ebx);  // 0067343B mov [esp+0x34], ebx
    W32(c.esp + 0x8u, c.ebx);  // 0067343F mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 00673443 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00673447 mov [esp+0x10], ebx
    Push(c, c.ebx);  // 0067344B push ebx
    c.ecx = c.esp + 0xCu;  // 0067344C lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00673450 push ecx
    c.eax = 0x2D36ED4Eu;  // 00673451 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00673456 push eax
    c.edx = c.esp + 0x48u;  // 00673457 lea edx, [esp+0x48]
    Push(c, c.edx);  // 0067345B push edx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 0067345C mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011F5D0, 0x00673466);  // 00673461 call 0x0011F5D0
    c.ecx = R32(c.esp + 0x20u);  // 00673466 mov ecx, [esp+0x20]
    c.eax = 0u;  // 0067346A xor eax, eax
    c.esp = c.esp + 0x10u;  // 0067346C add esp, 0x10
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00673471 setnle al
    if (c.eax == c.ebx) goto loc_006735D6;  // 00673476 jz 0x006735D6
    Push(c, c.ebp);  // 0067347C push ebp
    Push(c, c.esi);  // 0067347D push esi
    Push(c, c.edi);  // 0067347E push edi
    c.edi = 0u;  // 0067347F xor edi, edi
    c.esi = 0x1u;  // 00673481 mov esi, 0x01
loc_00673486:
    c.ebp = c.esi - 0x1u;  // 00673486 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 0067348B jnb 0x00673495
        c.eax = R32(c.esp + 0x14u);  // 0067348D mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 00673491 add eax, edi
        goto loc_006734AA;  // 00673493 jmp 0x006734AA
    }
    c.ecx = c.esi + 0x3u;  // 00673495 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00673498 push ecx
    Push(c, c.esi);  // 00673499 push esi
    c.ecx = c.esp + 0x1Cu;  // 0067349A lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006734A3);  // 0067349E call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 006734A3 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 006734A7 lea eax, [edi+edx*1]
loc_006734AA:
    c.eax = R32(c.eax);  // 006734AA mov eax, [eax]
    Push(c, c.eax);  // 006734AC push eax
    CallAt(c, R32(0x922214u), 0x006734B3);  // 006734AD call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006734B3 add esp, 0x04
    if (c.eax == 0) goto loc_006735B9;  // 006734B8 jz 0x006735B9
    if (c.ebp < R32(c.esp + 0x1Cu)) {  // 006734C2 jnb 0x006734CD
        c.ecx = R32(c.esp + 0x14u);  // 006734C4 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 006734C8 lea eax, [edi+ecx*1]
        goto loc_006734E1;  // 006734CB jmp 0x006734E1
    }
    c.edx = c.esi + 0x3u;  // 006734CD lea edx, [esi+0x03]
    Push(c, c.edx);  // 006734D0 push edx
    Push(c, c.esi);  // 006734D1 push esi
    c.ecx = c.esp + 0x1Cu;  // 006734D2 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006734DB);  // 006734D6 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 006734DB mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 006734DF add eax, edi
loc_006734E1:
    c.eax = R32(c.eax);  // 006734E1 mov eax, [eax]
    Push(c, c.eax);  // 006734E3 push eax
    CallAt(c, R32(0x922210u), 0x006734EA);  // 006734E4 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006734EA add esp, 0x04
    if (c.eax == 0) goto loc_006735B9;  // 006734EF jz 0x006735B9
    if (c.ebp < R32(c.esp + 0x1Cu)) {  // 006734F9 jnb 0x00673504
        c.ecx = R32(c.esp + 0x14u);  // 006734FB mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 006734FF lea eax, [edi+ecx*1]
        goto loc_00673518;  // 00673502 jmp 0x00673518
    }
    c.edx = c.esi + 0x3u;  // 00673504 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00673507 push edx
    Push(c, c.esi);  // 00673508 push esi
    c.ecx = c.esp + 0x1Cu;  // 00673509 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00673512);  // 0067350D call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 00673512 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 00673516 add eax, edi
loc_00673518:
    c.ecx = R32(c.eax);  // 00673518 mov ecx, [eax]
    Push(c, c.ecx);  // 0067351A push ecx
    c.edx = c.esp + 0x30u;  // 0067351B lea edx, [esp+0x30]
    Push(c, c.edx);  // 0067351F push edx
    CallAt(c, R32(0x922B20u), 0x00673526);  // 00673520 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00673526 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 00673528 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0067352C mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 0067352F mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 00673533 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.eax);  // 00673536 mov [esp+0x30], eax
    c.eax = R32(c.esp + 0x24u);  // 0067353A mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 0067353E add esp, 0x08
    if (c.ebp < c.eax) {  // 00673543 jnb 0x0067354E
        c.ecx = R32(c.esp + 0x14u);  // 00673545 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 00673549 lea eax, [edi+ecx*1]
        goto loc_00673562;  // 0067354C jmp 0x00673562
    }
    c.edx = c.esi + 0x3u;  // 0067354E lea edx, [esi+0x03]
    Push(c, c.edx);  // 00673551 push edx
    Push(c, c.esi);  // 00673552 push esi
    c.ecx = c.esp + 0x1Cu;  // 00673553 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0067355C);  // 00673557 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 0067355C mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 00673560 add eax, edi
loc_00673562:
    c.ecx = R32(c.eax);  // 00673562 mov ecx, [eax]
    Push(c, c.ecx);  // 00673564 push ecx
    CallAt(c, R32(0x922B90u), 0x0067356B);  // 00673565 call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 0067356B add eax, 0x32
    W32(c.esp + 0x14u, c.eax);  // 0067356E mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x20u);  // 00673572 mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 00673576 add esp, 0x04
    if (c.ebp < c.eax) {  // 0067357B jnb 0x00673586
        c.edx = R32(c.esp + 0x14u);  // 0067357D mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 00673581 lea eax, [edi+edx*1]
        goto loc_0067359B;  // 00673584 jmp 0x0067359B
    }
    c.eax = c.esi + 0x3u;  // 00673586 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00673589 push eax
    Push(c, c.esi);  // 0067358A push esi
    c.ecx = c.esp + 0x1Cu;  // 0067358B lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00673594);  // 0067358F call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 00673594 mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 00673598 lea eax, [edi+ecx*1]
loc_0067359B:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0067359B fild [esp+0x10]
    c.eax = R32(c.eax);  // 0067359F mov eax, [eax]
    c.edx = c.esp + 0x20u;  // 006735A1 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006735A5 push edx
    FstpF(c, c.esp + 0x14u);  // 006735A6 fstp [esp+0x14]
    c.ecx = R32(c.esp + 0x14u);  // 006735AA mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 006735AE push ecx
    Push(c, c.eax);  // 006735AF push eax
    CallAt(c, R32(0x922558u), 0x006735B6);  // 006735B0 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 006735B6 add esp, 0x0C
loc_006735B9:
    c.ecx = R32(c.esp + 0x1Cu);  // 006735B9 mov ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 006735BD inc esi
    c.eax = 0u;  // 006735BE xor eax, eax
    c.edi = c.edi + 0x4u;  // 006735C0 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006735C3 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006735C8 setl al
    if (c.eax != c.ebx) goto loc_00673486;  // 006735CD jnz 0x00673486
    c.edi = Pop(c);  // 006735D3 pop edi
    c.esi = Pop(c);  // 006735D4 pop esi
    c.ebp = Pop(c);  // 006735D5 pop ebp
loc_006735D6:
    c.eax = R32(c.esp + 0x8u);  // 006735D6 mov eax, [esp+0x08]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 006735DA mov byte ptr [esp+0x34], bl
    ua = c.eax; ub = c.ebx;
    c.ebx = Pop(c);  // 006735E0 pop ebx
    if (ua != ub) {  // 006735E1 jz 0x006735EC
        Push(c, c.eax);  // 006735E3 push eax
        CallAt(c, 0x002F5E10, 0x006735E9);  // 006735E4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006735E9 add esp, 0x04
    }
    c.ecx = c.esp + 0x38u;  // 006735EC lea ecx, [esp+0x38]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 006735F0 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006735FD);  // 006735F8 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 006735FD mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 00673601 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 00673608 add esp, 0x34
    return Ret(c);  // 0067360B ret
}

// BroLvl_troina_CoverDustFx (00674710): calls Scr_GetEntArray ("cover_dust_sm"), Scr_GetEntArray ("cover_dust_md"), Scr_GetEntArray ("cover_dust_lg"), the script interface's Scr_RandomIntRange, DynArray_Resize ("dust_ceiling_sm"), the script interface's GScr_PlaySound, the script interface's Scr_RandomIntRange, DynArray_Resize ("dust_ceiling_md"), the script interface's GScr_PlaySound, the script interface's Scr_RandomIntRange, DynArray_Resize ("dust_ceiling_lg"), the script interface's GScr_PlaySound, Scr_Free (3 times); sets the level object's byte +0x38; in an SEH frame, its script strings released
void BroLvl_troina_CoverDustFx(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00674710 push 0xFFFFFFFF
    Push(c, 0x359D66u);  // 00674712 push 0x359D66
    c.eax = R32(c.fs_base);  // 00674717 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067471D push eax
    W32(c.fs_base, c.esp);  // 0067471E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00674725 sub esp, 0x28
    Push(c, c.ebx);  // 00674728 push ebx
    c.ebx = 0u;  // 00674729 xor ebx, ebx
    Push(c, c.esi);  // 0067472B push esi
    W32(c.esp + 0x24u, c.ebx);  // 0067472C mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00674730 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00674734 mov [esp+0x2C], ebx
    W32(c.esp + 0x38u, c.ebx);  // 00674738 mov [esp+0x38], ebx
    W32(c.esp + 0x18u, c.ebx);  // 0067473C mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00674740 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 00674744 mov [esp+0x20], ebx
    W32(c.esp + 0xCu, c.ebx);  // 00674748 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0067474C mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00674750 mov [esp+0x14], ebx
    Push(c, 0x81472Cu);  // 00674754 push 0x81472C
    c.ecx = c.esp + 0xCu;  // 00674759 lea ecx, [esp+0x0C]
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 0067475D mov byte ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011EB50, 0x00674767);  // 00674762 call 0x0011EB50
    Push(c, c.ebx);  // 00674767 push ebx
    c.ecx = c.esp + 0x28u;  // 00674768 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0067476C push ecx
    c.eax = 0xD786B4Cu;  // 0067476D mov eax, 0xD786B4C
    Push(c, c.eax);  // 00674772 push eax
    c.edx = c.esp + 0x14u;  // 00674773 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00674777 push edx
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 00674778 mov byte ptr [esp+0x48], 0x03
    CallAt(c, 0x0011F5D0, 0x00674782);  // 0067477D call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00674782 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00674785 lea ecx, [esp+0x08]
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 00674789 mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D640, 0x00674793);  // 0067478E call 0x0011D640
    Push(c, 0x81471Cu);  // 00674793 push 0x81471C
    c.ecx = c.esp + 0xCu;  // 00674798 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006747A1);  // 0067479C call 0x0011EB50
    Push(c, c.ebx);  // 006747A1 push ebx
    c.ecx = c.esp + 0x1Cu;  // 006747A2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006747A6 push ecx
    c.eax = 0xD786B4Cu;  // 006747A7 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006747AC push eax
    c.edx = c.esp + 0x14u;  // 006747AD lea edx, [esp+0x14]
    Push(c, c.edx);  // 006747B1 push edx
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 006747B2 mov byte ptr [esp+0x48], 0x04
    CallAt(c, 0x0011F5D0, 0x006747BC);  // 006747B7 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006747BC add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006747BF lea ecx, [esp+0x08]
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 006747C3 mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D640, 0x006747CD);  // 006747C8 call 0x0011D640
    Push(c, 0x81470Cu);  // 006747CD push 0x81470C
    c.ecx = c.esp + 0xCu;  // 006747D2 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006747DB);  // 006747D6 call 0x0011EB50
    Push(c, c.ebx);  // 006747DB push ebx
    c.ecx = c.esp + 0x10u;  // 006747DC lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006747E0 push ecx
    c.eax = 0xD786B4Cu;  // 006747E1 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006747E6 push eax
    c.edx = c.esp + 0x14u;  // 006747E7 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006747EB push edx
    W8(c.esp + 0x48u, uint8_t(0x5u));  // 006747EC mov byte ptr [esp+0x48], 0x05
    CallAt(c, 0x0011F5D0, 0x006747F6);  // 006747F1 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006747F6 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006747F9 lea ecx, [esp+0x08]
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 006747FD mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D640, 0x00674807);  // 00674802 call 0x0011D640
    c.eax = R32(c.esp + 0x2Cu);  // 00674807 mov eax, [esp+0x2C]
    Push(c, c.eax);  // 0067480B push eax
    Push(c, c.ebx);  // 0067480C push ebx
    CallAt(c, R32(0x922234u), 0x00674813);  // 0067480D call [0x00922234]
    c.esp = c.esp + 0x8u;  // 00674813 add esp, 0x08
    Push(c, 0x7F6114u);  // 00674816 push 0x7F6114
    c.ecx = c.esp + 0xCu;  // 0067481B lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0067481F mov esi, eax
    CallAt(c, 0x0011EB50, 0x00674826);  // 00674821 call 0x0011EB50
    c.eax = R32(c.esp + 0x2Cu);  // 00674826 mov eax, [esp+0x2C]
    W8(c.esp + 0x38u, uint8_t(0x6u));  // 0067482A mov byte ptr [esp+0x38], 0x06
    if (c.esi >= c.eax) {  // 00674831 jb 0x00674844
        c.edx = c.esi + 0x4u;  // 00674833 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00674836 push edx
        c.eax = c.esi + 0x1u;  // 00674837 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0067483A push eax
        c.ecx = c.esp + 0x2Cu;  // 0067483B lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00674844);  // 0067483F call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x24u);  // 00674844 mov ecx, [esp+0x24]
    Push(c, c.ebx);  // 00674848 push ebx
    Push(c, c.ebx);  // 00674849 push ebx
    c.eax = c.ecx + c.esi * 4;  // 0067484A lea eax, [ecx+esi*4]
    c.eax = R32(c.eax);  // 0067484D mov eax, [eax]
    Push(c, c.ebx);  // 0067484F push ebx
    c.edx = c.esp + 0x14u;  // 00674850 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00674854 push edx
    Push(c, c.eax);  // 00674855 push eax
    CallAt(c, R32(0x9221DCu), 0x0067485C);  // 00674856 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0067485C add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0067485F lea ecx, [esp+0x08]
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 00674863 mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D640, 0x0067486D);  // 00674868 call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 0067486D mov eax, [esp+0x20]
    Push(c, c.eax);  // 00674871 push eax
    Push(c, c.ebx);  // 00674872 push ebx
    CallAt(c, R32(0x922234u), 0x00674879);  // 00674873 call [0x00922234]
    c.esp = c.esp + 0x8u;  // 00674879 add esp, 0x08
    Push(c, 0x7F6124u);  // 0067487C push 0x7F6124
    c.ecx = c.esp + 0xCu;  // 00674881 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 00674885 mov esi, eax
    CallAt(c, 0x0011EB50, 0x0067488C);  // 00674887 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x20u);
    W8(c.esp + 0x38u, uint8_t(0x7u));  // 00674890 mov byte ptr [esp+0x38], 0x07
    if (ua >= ub) {  // 00674895 jb 0x006748A8
        c.edx = c.esi + 0x4u;  // 00674897 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0067489A push edx
        c.eax = c.esi + 0x1u;  // 0067489B lea eax, [esi+0x01]
        Push(c, c.eax);  // 0067489E push eax
        c.ecx = c.esp + 0x20u;  // 0067489F lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006748A8);  // 006748A3 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x18u);  // 006748A8 mov ecx, [esp+0x18]
    Push(c, c.ebx);  // 006748AC push ebx
    Push(c, c.ebx);  // 006748AD push ebx
    c.eax = c.ecx + c.esi * 4;  // 006748AE lea eax, [ecx+esi*4]
    c.eax = R32(c.eax);  // 006748B1 mov eax, [eax]
    Push(c, c.ebx);  // 006748B3 push ebx
    c.edx = c.esp + 0x14u;  // 006748B4 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006748B8 push edx
    Push(c, c.eax);  // 006748B9 push eax
    CallAt(c, R32(0x9221DCu), 0x006748C0);  // 006748BA call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006748C0 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006748C3 lea ecx, [esp+0x08]
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 006748C7 mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D640, 0x006748D1);  // 006748CC call 0x0011D640
    c.eax = R32(c.esp + 0x14u);  // 006748D1 mov eax, [esp+0x14]
    Push(c, c.eax);  // 006748D5 push eax
    Push(c, c.ebx);  // 006748D6 push ebx
    CallAt(c, R32(0x922234u), 0x006748DD);  // 006748D7 call [0x00922234]
    c.esp = c.esp + 0x8u;  // 006748DD add esp, 0x08
    Push(c, 0x7F6134u);  // 006748E0 push 0x7F6134
    c.ecx = c.esp + 0xCu;  // 006748E5 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 006748E9 mov esi, eax
    CallAt(c, 0x0011EB50, 0x006748F0);  // 006748EB call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x14u);
    W8(c.esp + 0x38u, uint8_t(0x8u));  // 006748F4 mov byte ptr [esp+0x38], 0x08
    if (ua >= ub) {  // 006748F9 jb 0x0067490C
        c.edx = c.esi + 0x4u;  // 006748FB lea edx, [esi+0x04]
        Push(c, c.edx);  // 006748FE push edx
        c.eax = c.esi + 0x1u;  // 006748FF lea eax, [esi+0x01]
        Push(c, c.eax);  // 00674902 push eax
        c.ecx = c.esp + 0x14u;  // 00674903 lea ecx, [esp+0x14]
        CallAt(c, 0x00015A90, 0x0067490C);  // 00674907 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0xCu);  // 0067490C mov ecx, [esp+0x0C]
    Push(c, c.ebx);  // 00674910 push ebx
    Push(c, c.ebx);  // 00674911 push ebx
    c.eax = c.ecx + c.esi * 4;  // 00674912 lea eax, [ecx+esi*4]
    c.eax = R32(c.eax);  // 00674915 mov eax, [eax]
    Push(c, c.ebx);  // 00674917 push ebx
    c.edx = c.esp + 0x14u;  // 00674918 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0067491C push edx
    Push(c, c.eax);  // 0067491D push eax
    CallAt(c, R32(0x9221DCu), 0x00674924);  // 0067491E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00674924 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00674927 lea ecx, [esp+0x08]
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 0067492B mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D640, 0x00674935);  // 00674930 call 0x0011D640
    c.eax = R32(c.esp + 0xCu);  // 00674935 mov eax, [esp+0x0C]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 0067493B mov byte ptr [esp+0x38], 0x01
    if (ua != ub) {  // 00674940 jz 0x0067494B
        Push(c, c.eax);  // 00674942 push eax
        CallAt(c, 0x002F5E10, 0x00674948);  // 00674943 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00674948 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 0067494B mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00674951 mov byte ptr [esp+0x38], bl
    if (ua != ub) {  // 00674955 jz 0x00674960
        Push(c, c.eax);  // 00674957 push eax
        CallAt(c, 0x002F5E10, 0x0067495D);  // 00674958 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0067495D add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 00674960 mov eax, [esp+0x24]
    c.esi = Pop(c);  // 00674964 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 00674967 mov dword ptr [esp+0x34], 0xFFFFFFFF
    c.ebx = Pop(c);  // 0067496F pop ebx
    if (ua != ub) {  // 00674970 jz 0x0067497B
        Push(c, c.eax);  // 00674972 push eax
        CallAt(c, 0x002F5E10, 0x00674978);  // 00674973 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00674978 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 0067497B mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 0067497F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 00674986 add esp, 0x34
    return Ret(c);  // 00674989 ret
}

// BroLvl_troina_CoverDustFx_2 (00674990): calls Scr_GetEntArray ("cover_dust_sm"), Scr_GetEntArray ("cover_dust_md"), Scr_GetEntArray ("cover_dust_lg"), DynArray_Resize ("dust_ceiling_sm"), the script interface's GScr_PlaySound, DynArray_Resize ("dust_ceiling_md"), the script interface's GScr_PlaySound, DynArray_Resize ("dust_ceiling_lg"), the script interface's GScr_PlaySound, Scr_Free (3 times); sets the level object's byte +0x38; in an SEH frame, its script strings released
void BroLvl_troina_CoverDustFx_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00674990 push 0xFFFFFFFF
    Push(c, 0x359DB8u);  // 00674992 push 0x359DB8
    c.eax = R32(c.fs_base);  // 00674997 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067499D push eax
    W32(c.fs_base, c.esp);  // 0067499E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 006749A5 sub esp, 0x28
    Push(c, c.ebx);  // 006749A8 push ebx
    c.ebx = 0u;  // 006749A9 xor ebx, ebx
    Push(c, c.esi);  // 006749AB push esi
    W32(c.esp + 0x24u, c.ebx);  // 006749AC mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 006749B0 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 006749B4 mov [esp+0x2C], ebx
    W32(c.esp + 0x38u, c.ebx);  // 006749B8 mov [esp+0x38], ebx
    W32(c.esp + 0x18u, c.ebx);  // 006749BC mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 006749C0 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 006749C4 mov [esp+0x20], ebx
    W32(c.esp + 0xCu, c.ebx);  // 006749C8 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 006749CC mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 006749D0 mov [esp+0x14], ebx
    Push(c, 0x81472Cu);  // 006749D4 push 0x81472C
    c.ecx = c.esp + 0xCu;  // 006749D9 lea ecx, [esp+0x0C]
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 006749DD mov byte ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011EB50, 0x006749E7);  // 006749E2 call 0x0011EB50
    Push(c, c.ebx);  // 006749E7 push ebx
    c.ecx = c.esp + 0x28u;  // 006749E8 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006749EC push ecx
    c.eax = 0xD786B4Cu;  // 006749ED mov eax, 0xD786B4C
    Push(c, c.eax);  // 006749F2 push eax
    c.edx = c.esp + 0x14u;  // 006749F3 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006749F7 push edx
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 006749F8 mov byte ptr [esp+0x48], 0x03
    CallAt(c, 0x0011F5D0, 0x00674A02);  // 006749FD call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00674A02 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00674A05 lea ecx, [esp+0x08]
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 00674A09 mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D640, 0x00674A13);  // 00674A0E call 0x0011D640
    Push(c, 0x81471Cu);  // 00674A13 push 0x81471C
    c.ecx = c.esp + 0xCu;  // 00674A18 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00674A21);  // 00674A1C call 0x0011EB50
    Push(c, c.ebx);  // 00674A21 push ebx
    c.ecx = c.esp + 0x1Cu;  // 00674A22 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00674A26 push ecx
    c.eax = 0xD786B4Cu;  // 00674A27 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00674A2C push eax
    c.edx = c.esp + 0x14u;  // 00674A2D lea edx, [esp+0x14]
    Push(c, c.edx);  // 00674A31 push edx
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 00674A32 mov byte ptr [esp+0x48], 0x04
    CallAt(c, 0x0011F5D0, 0x00674A3C);  // 00674A37 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00674A3C add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00674A3F lea ecx, [esp+0x08]
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 00674A43 mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D640, 0x00674A4D);  // 00674A48 call 0x0011D640
    Push(c, 0x81470Cu);  // 00674A4D push 0x81470C
    c.ecx = c.esp + 0xCu;  // 00674A52 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00674A5B);  // 00674A56 call 0x0011EB50
    Push(c, c.ebx);  // 00674A5B push ebx
    c.ecx = c.esp + 0x10u;  // 00674A5C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00674A60 push ecx
    c.eax = 0xD786B4Cu;  // 00674A61 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00674A66 push eax
    c.edx = c.esp + 0x14u;  // 00674A67 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00674A6B push edx
    W8(c.esp + 0x48u, uint8_t(0x5u));  // 00674A6C mov byte ptr [esp+0x48], 0x05
    CallAt(c, 0x0011F5D0, 0x00674A76);  // 00674A71 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00674A76 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00674A79 lea ecx, [esp+0x08]
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 00674A7D mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D640, 0x00674A87);  // 00674A82 call 0x0011D640
    c.edx = R32(c.esp + 0x2Cu);  // 00674A87 mov edx, [esp+0x2C]
    c.eax = 0u;  // 00674A8B xor eax, eax
    c.esi = 0u;  // 00674A8D xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 00674A91 setnle al
    if (c.eax == c.ebx) goto loc_00674B0C;  // 00674A96 jz 0x00674B0C
    goto loc_00674AA0;  // 00674A98 jmp 0x00674AA0
loc_00674AA0:
    Push(c, 0x7F6114u);  // 00674AA0 push 0x7F6114
    c.ecx = c.esp + 0xCu;  // 00674AA5 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00674AAE);  // 00674AA9 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x2Cu);
    W8(c.esp + 0x38u, uint8_t(0x6u));  // 00674AB2 mov byte ptr [esp+0x38], 0x06
    if (ua < ub) {  // 00674AB7 jnb 0x00674AC2
        c.eax = R32(c.esp + 0x24u);  // 00674AB9 mov eax, [esp+0x24]
        c.eax = c.eax + c.esi * 4;  // 00674ABD lea eax, [eax+esi*4]
        goto loc_00674ADA;  // 00674AC0 jmp 0x00674ADA
    }
    c.eax = c.esi + 0x1u;  // 00674AC2 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00674AC5 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00674AC8 push ecx
    Push(c, c.eax);  // 00674AC9 push eax
    c.ecx = c.esp + 0x2Cu;  // 00674ACA lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00674AD3);  // 00674ACE call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 00674AD3 mov edx, [esp+0x24]
    c.eax = c.edx + c.esi * 4;  // 00674AD7 lea eax, [edx+esi*4]
loc_00674ADA:
    c.eax = R32(c.eax);  // 00674ADA mov eax, [eax]
    Push(c, c.ebx);  // 00674ADC push ebx
    Push(c, c.ebx);  // 00674ADD push ebx
    Push(c, c.ebx);  // 00674ADE push ebx
    c.ecx = c.esp + 0x14u;  // 00674ADF lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00674AE3 push ecx
    Push(c, c.eax);  // 00674AE4 push eax
    CallAt(c, R32(0x9221DCu), 0x00674AEB);  // 00674AE5 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00674AEB add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00674AEE lea ecx, [esp+0x08]
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 00674AF2 mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D640, 0x00674AFC);  // 00674AF7 call 0x0011D640
    c.edx = R32(c.esp + 0x2Cu);  // 00674AFC mov edx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 00674B00 inc esi
    c.eax = 0u;  // 00674B01 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 00674B05 setl al
    if (c.eax != c.ebx) goto loc_00674AA0;  // 00674B0A jnz 0x00674AA0
loc_00674B0C:
    c.edx = R32(c.esp + 0x20u);  // 00674B0C mov edx, [esp+0x20]
    c.eax = 0u;  // 00674B10 xor eax, eax
    c.esi = 0u;  // 00674B12 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 00674B16 setnle al
    if (c.eax == c.ebx) goto loc_00674B83;  // 00674B1B jz 0x00674B83
    c.ecx = c.ecx;  // 00674B1D lea ecx, [ecx]
loc_00674B20:
    Push(c, 0x7F6124u);  // 00674B20 push 0x7F6124
    c.ecx = c.esp + 0xCu;  // 00674B25 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00674B2E);  // 00674B29 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x20u);
    W8(c.esp + 0x38u, uint8_t(0x7u));  // 00674B32 mov byte ptr [esp+0x38], 0x07
    if (ua >= ub) {  // 00674B37 jb 0x00674B4A
        c.eax = c.esi + 0x1u;  // 00674B39 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00674B3C lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00674B3F push ecx
        Push(c, c.eax);  // 00674B40 push eax
        c.ecx = c.esp + 0x20u;  // 00674B41 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x00674B4A);  // 00674B45 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x18u);  // 00674B4A mov edx, [esp+0x18]
    Push(c, c.ebx);  // 00674B4E push ebx
    Push(c, c.ebx);  // 00674B4F push ebx
    c.eax = c.edx + c.esi * 4;  // 00674B50 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 00674B53 mov eax, [eax]
    Push(c, c.ebx);  // 00674B55 push ebx
    c.ecx = c.esp + 0x14u;  // 00674B56 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00674B5A push ecx
    Push(c, c.eax);  // 00674B5B push eax
    CallAt(c, R32(0x9221DCu), 0x00674B62);  // 00674B5C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00674B62 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00674B65 lea ecx, [esp+0x08]
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 00674B69 mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D640, 0x00674B73);  // 00674B6E call 0x0011D640
    c.edx = R32(c.esp + 0x20u);  // 00674B73 mov edx, [esp+0x20]
    c.esi = c.esi + 1u;  // 00674B77 inc esi
    c.eax = 0u;  // 00674B78 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 00674B7C setl al
    if (c.eax != c.ebx) goto loc_00674B20;  // 00674B81 jnz 0x00674B20
loc_00674B83:
    c.edx = R32(c.esp + 0x14u);  // 00674B83 mov edx, [esp+0x14]
    c.eax = 0u;  // 00674B87 xor eax, eax
    c.esi = 0u;  // 00674B89 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 00674B8D setnle al
    if (c.eax == c.ebx) goto loc_00674C03;  // 00674B92 jz 0x00674C03
    goto loc_00674BA0;  // 00674B94 jmp 0x00674BA0
loc_00674BA0:
    Push(c, 0x7F6134u);  // 00674BA0 push 0x7F6134
    c.ecx = c.esp + 0xCu;  // 00674BA5 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00674BAE);  // 00674BA9 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x14u);
    W8(c.esp + 0x38u, uint8_t(0x8u));  // 00674BB2 mov byte ptr [esp+0x38], 0x08
    if (ua >= ub) {  // 00674BB7 jb 0x00674BCA
        c.eax = c.esi + 0x1u;  // 00674BB9 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00674BBC lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00674BBF push ecx
        Push(c, c.eax);  // 00674BC0 push eax
        c.ecx = c.esp + 0x14u;  // 00674BC1 lea ecx, [esp+0x14]
        CallAt(c, 0x00015A90, 0x00674BCA);  // 00674BC5 call 0x00015A90
    }
    c.edx = R32(c.esp + 0xCu);  // 00674BCA mov edx, [esp+0x0C]
    Push(c, c.ebx);  // 00674BCE push ebx
    Push(c, c.ebx);  // 00674BCF push ebx
    c.eax = c.edx + c.esi * 4;  // 00674BD0 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 00674BD3 mov eax, [eax]
    Push(c, c.ebx);  // 00674BD5 push ebx
    c.ecx = c.esp + 0x14u;  // 00674BD6 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00674BDA push ecx
    Push(c, c.eax);  // 00674BDB push eax
    CallAt(c, R32(0x9221DCu), 0x00674BE2);  // 00674BDC call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00674BE2 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00674BE5 lea ecx, [esp+0x08]
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 00674BE9 mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D640, 0x00674BF3);  // 00674BEE call 0x0011D640
    c.edx = R32(c.esp + 0x14u);  // 00674BF3 mov edx, [esp+0x14]
    c.esi = c.esi + 1u;  // 00674BF7 inc esi
    c.eax = 0u;  // 00674BF8 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 00674BFC setl al
    if (c.eax != c.ebx) goto loc_00674BA0;  // 00674C01 jnz 0x00674BA0
loc_00674C03:
    c.eax = R32(c.esp + 0xCu);  // 00674C03 mov eax, [esp+0x0C]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 00674C09 mov byte ptr [esp+0x38], 0x01
    if (ua != ub) {  // 00674C0E jz 0x00674C19
        Push(c, c.eax);  // 00674C10 push eax
        CallAt(c, 0x002F5E10, 0x00674C16);  // 00674C11 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00674C16 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 00674C19 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00674C1F mov byte ptr [esp+0x38], bl
    if (ua != ub) {  // 00674C23 jz 0x00674C2E
        Push(c, c.eax);  // 00674C25 push eax
        CallAt(c, 0x002F5E10, 0x00674C2B);  // 00674C26 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00674C2B add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 00674C2E mov eax, [esp+0x24]
    c.esi = Pop(c);  // 00674C32 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 00674C35 mov dword ptr [esp+0x34], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00674C3D pop ebx
    if (ua != ub) {  // 00674C3E jz 0x00674C49
        Push(c, c.eax);  // 00674C40 push eax
        CallAt(c, 0x002F5E10, 0x00674C46);  // 00674C41 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00674C46 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 00674C49 mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 00674C4D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 00674C54 add esp, 0x34
    return Ret(c);  // 00674C57 ret
}

// BroLvl_troina_CeilingDustFxLoopSm (00674A9A): calls DynArray_Resize ("dust_ceiling_sm"), the script interface's GScr_PlaySound, DynArray_Resize ("dust_ceiling_md"), the script interface's GScr_PlaySound, DynArray_Resize ("dust_ceiling_lg"), the script interface's GScr_PlaySound, Scr_Free (3 times); sets the level object's byte +0x38; in an SEH frame, its script strings released
void BroLvl_troina_CeilingDustFxLoopSm(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ebx = c.ebx;  // 00674A9A lea ebx, [ebx]
loc_00674AA0:
    Push(c, 0x7F6114u);  // 00674AA0 push 0x7F6114
    c.ecx = c.esp + 0xCu;  // 00674AA5 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00674AAE);  // 00674AA9 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x2Cu);
    W8(c.esp + 0x38u, uint8_t(0x6u));  // 00674AB2 mov byte ptr [esp+0x38], 0x06
    if (ua < ub) {  // 00674AB7 jnb 0x00674AC2
        c.eax = R32(c.esp + 0x24u);  // 00674AB9 mov eax, [esp+0x24]
        c.eax = c.eax + c.esi * 4;  // 00674ABD lea eax, [eax+esi*4]
        goto loc_00674ADA;  // 00674AC0 jmp 0x00674ADA
    }
    c.eax = c.esi + 0x1u;  // 00674AC2 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00674AC5 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00674AC8 push ecx
    Push(c, c.eax);  // 00674AC9 push eax
    c.ecx = c.esp + 0x2Cu;  // 00674ACA lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00674AD3);  // 00674ACE call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 00674AD3 mov edx, [esp+0x24]
    c.eax = c.edx + c.esi * 4;  // 00674AD7 lea eax, [edx+esi*4]
loc_00674ADA:
    c.eax = R32(c.eax);  // 00674ADA mov eax, [eax]
    Push(c, c.ebx);  // 00674ADC push ebx
    Push(c, c.ebx);  // 00674ADD push ebx
    Push(c, c.ebx);  // 00674ADE push ebx
    c.ecx = c.esp + 0x14u;  // 00674ADF lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00674AE3 push ecx
    Push(c, c.eax);  // 00674AE4 push eax
    CallAt(c, R32(0x9221DCu), 0x00674AEB);  // 00674AE5 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00674AEB add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00674AEE lea ecx, [esp+0x08]
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 00674AF2 mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D640, 0x00674AFC);  // 00674AF7 call 0x0011D640
    c.edx = R32(c.esp + 0x2Cu);  // 00674AFC mov edx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 00674B00 inc esi
    c.eax = 0u;  // 00674B01 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 00674B05 setl al
    if (c.eax != c.ebx) goto loc_00674AA0;  // 00674B0A jnz 0x00674AA0
    c.edx = R32(c.esp + 0x20u);  // 00674B0C mov edx, [esp+0x20]
    c.eax = 0u;  // 00674B10 xor eax, eax
    c.esi = 0u;  // 00674B12 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 00674B16 setnle al
    if (c.eax == c.ebx) goto loc_00674B83;  // 00674B1B jz 0x00674B83
    c.ecx = c.ecx;  // 00674B1D lea ecx, [ecx]
loc_00674B20:
    Push(c, 0x7F6124u);  // 00674B20 push 0x7F6124
    c.ecx = c.esp + 0xCu;  // 00674B25 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00674B2E);  // 00674B29 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x20u);
    W8(c.esp + 0x38u, uint8_t(0x7u));  // 00674B32 mov byte ptr [esp+0x38], 0x07
    if (ua >= ub) {  // 00674B37 jb 0x00674B4A
        c.eax = c.esi + 0x1u;  // 00674B39 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00674B3C lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00674B3F push ecx
        Push(c, c.eax);  // 00674B40 push eax
        c.ecx = c.esp + 0x20u;  // 00674B41 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x00674B4A);  // 00674B45 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x18u);  // 00674B4A mov edx, [esp+0x18]
    Push(c, c.ebx);  // 00674B4E push ebx
    Push(c, c.ebx);  // 00674B4F push ebx
    c.eax = c.edx + c.esi * 4;  // 00674B50 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 00674B53 mov eax, [eax]
    Push(c, c.ebx);  // 00674B55 push ebx
    c.ecx = c.esp + 0x14u;  // 00674B56 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00674B5A push ecx
    Push(c, c.eax);  // 00674B5B push eax
    CallAt(c, R32(0x9221DCu), 0x00674B62);  // 00674B5C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00674B62 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00674B65 lea ecx, [esp+0x08]
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 00674B69 mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D640, 0x00674B73);  // 00674B6E call 0x0011D640
    c.edx = R32(c.esp + 0x20u);  // 00674B73 mov edx, [esp+0x20]
    c.esi = c.esi + 1u;  // 00674B77 inc esi
    c.eax = 0u;  // 00674B78 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 00674B7C setl al
    if (c.eax != c.ebx) goto loc_00674B20;  // 00674B81 jnz 0x00674B20
loc_00674B83:
    c.edx = R32(c.esp + 0x14u);  // 00674B83 mov edx, [esp+0x14]
    c.eax = 0u;  // 00674B87 xor eax, eax
    c.esi = 0u;  // 00674B89 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 00674B8D setnle al
    if (c.eax == c.ebx) goto loc_00674C03;  // 00674B92 jz 0x00674C03
    goto loc_00674BA0;  // 00674B94 jmp 0x00674BA0
loc_00674BA0:
    Push(c, 0x7F6134u);  // 00674BA0 push 0x7F6134
    c.ecx = c.esp + 0xCu;  // 00674BA5 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00674BAE);  // 00674BA9 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x14u);
    W8(c.esp + 0x38u, uint8_t(0x8u));  // 00674BB2 mov byte ptr [esp+0x38], 0x08
    if (ua >= ub) {  // 00674BB7 jb 0x00674BCA
        c.eax = c.esi + 0x1u;  // 00674BB9 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00674BBC lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00674BBF push ecx
        Push(c, c.eax);  // 00674BC0 push eax
        c.ecx = c.esp + 0x14u;  // 00674BC1 lea ecx, [esp+0x14]
        CallAt(c, 0x00015A90, 0x00674BCA);  // 00674BC5 call 0x00015A90
    }
    c.edx = R32(c.esp + 0xCu);  // 00674BCA mov edx, [esp+0x0C]
    Push(c, c.ebx);  // 00674BCE push ebx
    Push(c, c.ebx);  // 00674BCF push ebx
    c.eax = c.edx + c.esi * 4;  // 00674BD0 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 00674BD3 mov eax, [eax]
    Push(c, c.ebx);  // 00674BD5 push ebx
    c.ecx = c.esp + 0x14u;  // 00674BD6 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00674BDA push ecx
    Push(c, c.eax);  // 00674BDB push eax
    CallAt(c, R32(0x9221DCu), 0x00674BE2);  // 00674BDC call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00674BE2 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00674BE5 lea ecx, [esp+0x08]
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 00674BE9 mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D640, 0x00674BF3);  // 00674BEE call 0x0011D640
    c.edx = R32(c.esp + 0x14u);  // 00674BF3 mov edx, [esp+0x14]
    c.esi = c.esi + 1u;  // 00674BF7 inc esi
    c.eax = 0u;  // 00674BF8 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 00674BFC setl al
    if (c.eax != c.ebx) goto loc_00674BA0;  // 00674C01 jnz 0x00674BA0
loc_00674C03:
    c.eax = R32(c.esp + 0xCu);  // 00674C03 mov eax, [esp+0x0C]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 00674C09 mov byte ptr [esp+0x38], 0x01
    if (ua != ub) {  // 00674C0E jz 0x00674C19
        Push(c, c.eax);  // 00674C10 push eax
        CallAt(c, 0x002F5E10, 0x00674C16);  // 00674C11 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00674C16 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 00674C19 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00674C1F mov byte ptr [esp+0x38], bl
    if (ua != ub) {  // 00674C23 jz 0x00674C2E
        Push(c, c.eax);  // 00674C25 push eax
        CallAt(c, 0x002F5E10, 0x00674C2B);  // 00674C26 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00674C2B add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 00674C2E mov eax, [esp+0x24]
    c.esi = Pop(c);  // 00674C32 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 00674C35 mov dword ptr [esp+0x34], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00674C3D pop ebx
    if (ua != ub) {  // 00674C3E jz 0x00674C49
        Push(c, c.eax);  // 00674C40 push eax
        CallAt(c, 0x002F5E10, 0x00674C46);  // 00674C41 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00674C46 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 00674C49 mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 00674C4D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 00674C54 add esp, 0x34
    return Ret(c);  // 00674C57 ret
}

// BroLvl_troina_CeilingDustFxLoopLg (00674B96): calls DynArray_Resize ("dust_ceiling_lg"), the script interface's GScr_PlaySound, Scr_Free (3 times); sets the level object's byte +0x38; in an SEH frame, its script strings released
void BroLvl_troina_CeilingDustFxLoopLg(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 00674B96 lea esp, [esp]
    c.ecx = c.ecx;  // 00674B9D lea ecx, [ecx]
loc_00674BA0:
    Push(c, 0x7F6134u);  // 00674BA0 push 0x7F6134
    c.ecx = c.esp + 0xCu;  // 00674BA5 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00674BAE);  // 00674BA9 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x14u);
    W8(c.esp + 0x38u, uint8_t(0x8u));  // 00674BB2 mov byte ptr [esp+0x38], 0x08
    if (ua >= ub) {  // 00674BB7 jb 0x00674BCA
        c.eax = c.esi + 0x1u;  // 00674BB9 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00674BBC lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00674BBF push ecx
        Push(c, c.eax);  // 00674BC0 push eax
        c.ecx = c.esp + 0x14u;  // 00674BC1 lea ecx, [esp+0x14]
        CallAt(c, 0x00015A90, 0x00674BCA);  // 00674BC5 call 0x00015A90
    }
    c.edx = R32(c.esp + 0xCu);  // 00674BCA mov edx, [esp+0x0C]
    Push(c, c.ebx);  // 00674BCE push ebx
    Push(c, c.ebx);  // 00674BCF push ebx
    c.eax = c.edx + c.esi * 4;  // 00674BD0 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 00674BD3 mov eax, [eax]
    Push(c, c.ebx);  // 00674BD5 push ebx
    c.ecx = c.esp + 0x14u;  // 00674BD6 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00674BDA push ecx
    Push(c, c.eax);  // 00674BDB push eax
    CallAt(c, R32(0x9221DCu), 0x00674BE2);  // 00674BDC call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00674BE2 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00674BE5 lea ecx, [esp+0x08]
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 00674BE9 mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D640, 0x00674BF3);  // 00674BEE call 0x0011D640
    c.edx = R32(c.esp + 0x14u);  // 00674BF3 mov edx, [esp+0x14]
    c.esi = c.esi + 1u;  // 00674BF7 inc esi
    c.eax = 0u;  // 00674BF8 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 00674BFC setl al
    if (c.eax != c.ebx) goto loc_00674BA0;  // 00674C01 jnz 0x00674BA0
    c.eax = R32(c.esp + 0xCu);  // 00674C03 mov eax, [esp+0x0C]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 00674C09 mov byte ptr [esp+0x38], 0x01
    if (ua != ub) {  // 00674C0E jz 0x00674C19
        Push(c, c.eax);  // 00674C10 push eax
        CallAt(c, 0x002F5E10, 0x00674C16);  // 00674C11 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00674C16 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 00674C19 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00674C1F mov byte ptr [esp+0x38], bl
    if (ua != ub) {  // 00674C23 jz 0x00674C2E
        Push(c, c.eax);  // 00674C25 push eax
        CallAt(c, 0x002F5E10, 0x00674C2B);  // 00674C26 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00674C2B add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 00674C2E mov eax, [esp+0x24]
    c.esi = Pop(c);  // 00674C32 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 00674C35 mov dword ptr [esp+0x34], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00674C3D pop ebx
    if (ua != ub) {  // 00674C3E jz 0x00674C49
        Push(c, c.eax);  // 00674C40 push eax
        CallAt(c, 0x002F5E10, 0x00674C46);  // 00674C41 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00674C46 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 00674C49 mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 00674C4D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 00674C54 add esp, 0x34
    return Ret(c);  // 00674C57 ret
}

// BroLvl_troina_CountAliveSentients (00675620): calls DynArray_Resize (2 times), the script interface's GScr_IsSentient, DynArray_Resize, the script interface's GScr_IsAlive, Scr_Free; in an SEH frame, its script strings released
void BroLvl_troina_CountAliveSentients(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00675620 push 0xFFFFFFFF
    Push(c, 0x359EF2u);  // 00675622 push 0x359EF2
    c.eax = R32(c.fs_base);  // 00675627 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067562D push eax
    W32(c.fs_base, c.esp);  // 0067562E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00675635 push ecx
    Push(c, c.ebx);  // 00675636 push ebx
    Push(c, c.ebp);  // 00675637 push ebp
    Push(c, c.esi);  // 00675638 push esi
    c.edx = R32(c.esp + 0x2Cu);  // 00675639 mov edx, [esp+0x2C]
    c.ebp = R32(c.esp + 0x24u);  // 0067563D mov ebp, [esp+0x24]
    c.ebx = 0u;  // 00675641 xor ebx, ebx
    c.eax = 0u;  // 00675643 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 00675647 setnle al
    W32(c.esp + 0x18u, c.ebx);  // 0067564A mov [esp+0x18], ebx
    W32(c.esp + 0xCu, c.ebx);  // 0067564E mov [esp+0x0C], ebx
    if (c.eax == c.ebx) goto loc_00675713;  // 00675654 jz 0x00675713
    c.esi = 0x1u;  // 0067565A mov esi, 0x01
    Push(c, c.edi);  // 0067565F push edi
loc_00675660:
    c.ecx = R32(c.esp + 0x30u);  // 00675660 mov ecx, [esp+0x30]
    c.eax = c.esi - 0x1u;  // 00675664 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00675669 jb 0x0067567D
        c.eax = c.esi + 0x3u;  // 0067566B lea eax, [esi+0x03]
        Push(c, c.eax);  // 0067566E push eax
        Push(c, c.esi);  // 0067566F push esi
        c.ecx = c.esp + 0x30u;  // 00675670 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x00675679);  // 00675674 call 0x00015A90
        c.ebp = R32(c.esp + 0x28u);  // 00675679 mov ebp, [esp+0x28]
    }
    c.edi = c.ebx + c.ebp * 1;  // 0067567D lea edi, [ebx+ebp*1]
    c.eax = c.edi;  // 00675680 mov eax, edi
    c.ecx = R32(c.eax);  // 00675682 mov ecx, [eax]
    Push(c, c.ecx);  // 00675684 push ecx
    CallAt(c, R32(0x922214u), 0x0067568B);  // 00675685 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0067568B add esp, 0x04
    if (c.eax == 0) goto loc_006756F8;  // 00675690 jz 0x006756F8
    c.ecx = R32(c.esp + 0x30u);  // 00675692 mov ecx, [esp+0x30]
    c.eax = c.esi - 0x1u;  // 00675696 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 0067569B jb 0x006756B2
        c.edx = c.esi + 0x3u;  // 0067569D lea edx, [esi+0x03]
        Push(c, c.edx);  // 006756A0 push edx
        Push(c, c.esi);  // 006756A1 push esi
        c.ecx = c.esp + 0x30u;  // 006756A2 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x006756AB);  // 006756A6 call 0x00015A90
        c.ebp = R32(c.esp + 0x28u);  // 006756AB mov ebp, [esp+0x28]
        c.edi = c.ebx + c.ebp * 1;  // 006756AF lea edi, [ebx+ebp*1]
    }
    c.eax = c.edi;  // 006756B2 mov eax, edi
    c.eax = R32(c.eax);  // 006756B4 mov eax, [eax]
    Push(c, c.eax);  // 006756B6 push eax
    CallAt(c, R32(0x922220u), 0x006756BD);  // 006756B7 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 006756BD add esp, 0x04
    if (c.eax == 0) goto loc_006756F8;  // 006756C2 jz 0x006756F8
    c.ecx = R32(c.esp + 0x30u);  // 006756C4 mov ecx, [esp+0x30]
    c.eax = c.esi - 0x1u;  // 006756C8 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 006756CD jb 0x006756E4
        c.eax = c.esi + 0x3u;  // 006756CF lea eax, [esi+0x03]
        Push(c, c.eax);  // 006756D2 push eax
        Push(c, c.esi);  // 006756D3 push esi
        c.ecx = c.esp + 0x30u;  // 006756D4 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x006756DD);  // 006756D8 call 0x00015A90
        c.ebp = R32(c.esp + 0x28u);  // 006756DD mov ebp, [esp+0x28]
        c.edi = c.ebx + c.ebp * 1;  // 006756E1 lea edi, [ebx+ebp*1]
    }
    c.edi = R32(c.edi);  // 006756E4 mov edi, [edi]
    Push(c, c.edi);  // 006756E6 push edi
    CallAt(c, R32(0x922210u), 0x006756ED);  // 006756E7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006756ED add esp, 0x04
    if (c.eax == 0) goto loc_006756F8;  // 006756F2 jz 0x006756F8
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) + 1u);  // 006756F4 inc [esp+0x10]
loc_006756F8:
    c.edx = R32(c.esp + 0x30u);  // 006756F8 mov edx, [esp+0x30]
    c.esi = c.esi + 1u;  // 006756FC inc esi
    c.eax = 0u;  // 006756FD xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 006756FF add ebx, 0x04
    c.ecx = c.esi - 0x1u;  // 00675702 lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edx)) ? 1u : 0u);  // 00675707 setl al
    if (c.eax != 0) goto loc_00675660;  // 0067570C jnz 0x00675660
    c.edi = Pop(c);  // 00675712 pop edi
loc_00675713:
    ua = c.ebp;
    c.esi = R32(c.esp + 0x20u);  // 00675715 mov esi, [esp+0x20]
    c.edx = R32(c.esp + 0xCu);  // 00675719 mov edx, [esp+0x0C]
    W32(c.esi, c.edx);  // 0067571D mov [esi], edx
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0067571F mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 00675727 jz 0x00675732
        Push(c, c.ebp);  // 00675729 push ebp
        CallAt(c, 0x002F5E10, 0x0067572F);  // 0067572A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0067572F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 00675732 mov ecx, [esp+0x10]
    c.eax = c.esi;  // 00675736 mov eax, esi
    c.esi = Pop(c);  // 00675738 pop esi
    c.ebp = Pop(c);  // 00675739 pop ebp
    c.ebx = Pop(c);  // 0067573A pop ebx
    W32(c.fs_base, c.ecx);  // 0067573B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00675742 add esp, 0x10
    return Ret(c);  // 00675745 ret
}

// BroLvl_troina_Event4MortarDrones (00677150): calls Scr_GetEntArray ("event4_mortar_drones"), Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE ("axis_drones"), Scr_Free; sets the level object's bytes +0x44, +0x3B; threads of BroScr_DronePathsStartAllCall_6; in an SEH frame, its script strings released
void BroLvl_troina_Event4MortarDrones(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00677150 push 0xFFFFFFFF
    Push(c, 0x35A066u);  // 00677152 push 0x35A066
    c.eax = R32(c.fs_base);  // 00677157 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067715D push eax
    W32(c.fs_base, c.esp);  // 0067715E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00677165 sub esp, 0x24
    Push(c, c.ebx);  // 00677168 push ebx
    c.ebx = 0u;  // 00677169 xor ebx, ebx
    Push(c, c.esi);  // 0067716B push esi
    W32(c.esp + 0x20u, c.ebx);  // 0067716C mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 00677170 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00677174 mov [esp+0x28], ebx
    Push(c, 0x814904u);  // 00677178 push 0x814904
    c.ecx = c.esp + 0x10u;  // 0067717D lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.ebx);  // 00677181 mov [esp+0x38], ebx
    CallAt(c, 0x0011EB50, 0x0067718A);  // 00677185 call 0x0011EB50
    Push(c, c.ebx);  // 0067718A push ebx
    c.ecx = c.esp + 0x24u;  // 0067718B lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0067718F push ecx
    c.eax = 0xD786B4Cu;  // 00677190 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00677195 push eax
    c.edx = c.esp + 0x18u;  // 00677196 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0067719A push edx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 0067719B mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011F5D0, 0x006771A5);  // 006771A0 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006771A5 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006771A8 lea ecx, [esp+0x0C]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 006771AC mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x006771B5);  // 006771B0 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 006771B5 mov eax, [0x00921F4C]
    if (c.eax != c.ebx) {  // 006771BC jz 0x006771C3
        c.esi = c.eax + 0x4u;  // 006771BE lea esi, [eax+0x04]
        goto loc_006771C5;  // 006771C1 jmp 0x006771C5
    }
    c.esi = 0u;  // 006771C3 xor esi, esi
loc_006771C5:
    Push(c, 0x8148F8u);  // 006771C5 push 0x8148F8
    c.ecx = c.esp + 0x1Cu;  // 006771CA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006771D3);  // 006771CE call 0x0011EB50
    LoadSS(c, 0, R32(0x83ECD0u));  // 006771D3 movss xmm0, dword ptr [0x0083ECD0]
    c.ecx = c.esp + 0xBu;  // 006771DB lea ecx, [esp+0x0B]
    Push(c, c.ecx);  // 006771DF push ecx
    c.edx = c.esp + 0x10u;  // 006771E0 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006771E4 push edx
    c.ecx = c.esp + 0x18u;  // 006771E5 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006771E9 push ecx
    c.edx = c.esp + 0x20u;  // 006771EA lea edx, [esp+0x20]
    Push(c, c.edx);  // 006771EE push edx
    Push(c, c.eax);  // 006771EF push eax
    c.eax = c.esp + 0x34u;  // 006771F0 lea eax, [esp+0x34]
    Push(c, c.eax);  // 006771F4 push eax
    Push(c, c.ecx);  // 006771F5 push ecx
    c.ecx = R32(c.esi);  // 006771F6 mov ecx, [esi]
    c.eax = c.esp;  // 006771F8 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006771FA mov [esp+0x38], esp
    Push(c, 0x173710u);  // 006771FE push 0x173710
    Push(c, c.ebx);  // 00677203 push ebx
    Push(c, c.ebx);  // 00677204 push ebx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00677205 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0067720B movss xmm0, dword ptr [0x0083EC9C]
    Push(c, c.ebx);  // 00677213 push ebx
    Push(c, c.ebx);  // 00677214 push ebx
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 00677215 mov byte ptr [esp+0x64], 0x02
    W8(c.esp + 0x3Bu, uint8_t(0x1u));  // 0067721A mov byte ptr [esp+0x3B], 0x01
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0067721F movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, 0x1Eu);  // 00677225 mov dword ptr [esp+0x44], 0x1E
    W32(c.eax, c.ecx);  // 0067722D mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x00677234);  // 0067722F call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 00677234 add esp, 0x30
    c.ecx = c.esp + 0x18u;  // 00677237 lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 0067723B mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00677244);  // 0067723F call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 00677244 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 0067724A mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != ub) {  // 00677252 jz 0x0067725D
        Push(c, c.eax);  // 00677254 push eax
        CallAt(c, 0x002F5E10, 0x0067725A);  // 00677255 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0067725A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 0067725D mov ecx, [esp+0x2C]
    c.esi = Pop(c);  // 00677261 pop esi
    W32(c.fs_base, c.ecx);  // 00677262 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00677269 pop ebx
    c.esp = c.esp + 0x30u;  // 0067726A add esp, 0x30
    return Ret(c);  // 0067726D ret
}

// BroLvl_troina_Event5AmbushDamage (00678760): calls the script interface's Scr_QueueNotify, 0x673420 ("event5_ambush1_axis"), 0x673420 ("event5_ambush2_axis") (notify hash 0xCA15993C)
void BroLvl_troina_Event5AmbushDamage(X86Context& c) {
    Push(c, c.ecx);  // 00678760 push ecx
    c.eax = R32(0x921F4Cu);  // 00678761 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00678768 jz 0x0067876F
        c.eax = c.eax + 0x4u;  // 0067876A add eax, 0x04
        goto loc_00678771;  // 0067876D jmp 0x00678771
    }
    c.eax = 0u;  // 0067876F xor eax, eax
loc_00678771:
    c.eax = R32(c.eax);  // 00678771 mov eax, [eax]
    Push(c, 0xCA15993Cu);  // 00678773 push 0xCA15993C
    Push(c, c.eax);  // 00678778 push eax
    CallAt(c, R32(0x9221A4u), 0x0067877F);  // 00678779 call [0x009221A4]
    c.edx = R32(0x921F4Cu);  // 0067877F mov edx, [0x00921F4C]
    SetLow8(c.ecx, 0x1u);  // 00678785 mov cl, 0x01
    W8(c.edx + 0x8B8u, uint8_t((c.ecx & 0xFF)));  // 00678787 mov byte ptr [edx+0x8B8], cl
    c.eax = R32(0x921F4Cu);  // 0067878D mov eax, [0x00921F4C]
    W8(c.eax + 0x874u, uint8_t(0x0u));  // 00678792 mov byte ptr [eax+0x874], 0x00
    c.eax = R32(0x921F4Cu);  // 00678799 mov eax, [0x00921F4C]
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x8B5u)));  // 0067879E mov dl, byte ptr [eax+0x8B5]
    c.esp = c.esp + 0x8u;  // 006787A4 add esp, 0x08
    if ((c.edx & 0xFF) == 0) {  // 006787A9 jnz 0x006787DF
        Push(c, c.ecx);  // 006787AB push ecx
        W8(c.eax + 0x8B5u, uint8_t((c.ecx & 0xFF)));  // 006787AC mov byte ptr [eax+0x8B5], cl
        c.ecx = c.esp;  // 006787B2 mov ecx, esp
        W32(c.esp + 0x4u, c.esp);  // 006787B4 mov [esp+0x04], esp
        Push(c, 0x814A44u);  // 006787B8 push 0x814A44
        CallAt(c, 0x0011EB50, 0x006787C2);  // 006787BD call 0x0011EB50
        CallAt(c, 0x00673420, 0x006787C7);  // 006787C2 call 0x00673420
        c.ecx = c.esp;  // 006787C7 mov ecx, esp
        W32(c.esp + 0x4u, c.esp);  // 006787C9 mov [esp+0x04], esp
        Push(c, 0x814A30u);  // 006787CD push 0x814A30
        CallAt(c, 0x0011EB50, 0x006787D7);  // 006787D2 call 0x0011EB50
        CallAt(c, 0x00673420, 0x006787DC);  // 006787D7 call 0x00673420
        c.esp = c.esp + 0x4u;  // 006787DC add esp, 0x04
    }
    c.ecx = Pop(c);  // 006787DF pop ecx
    return Ret(c);  // 006787E0 ret
}

// BroLvl_troina_Call684C10Then684D70 (006850A0): calls 0x684C10, then a tail jump to 0x684D70
void BroLvl_troina_Call684C10Then684D70(X86Context& c) {
    CallAt(c, 0x00684C10, 0x006850A5);  // 006850A0 call 0x00684C10
    return Jump(c, 0x00684D70);  // 006850A5 jmp 0x00684D70
}

// BroLvl_troina_StartLevelThreads686A60 (00686A60): calls Scr_StartThreadFunctor1 (2 times); sets the level object's byte +0x89F
void BroLvl_troina_StartLevelThreads686A60(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00686A60 mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x89Fu)));  // 00686A65 mov cl, byte ptr [eax+0x89F]
    Push(c, c.ebx);  // 00686A6B push ebx
    c.ebx = 0u;  // 00686A6C xor ebx, ebx
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_00686BD0;  // 00686A70 jnz 0x00686BD0
    W8(c.eax + 0x89Fu, uint8_t(0x1u));  // 00686A76 mov byte ptr [eax+0x89F], 0x01
    c.eax = R32(0x921F4Cu);  // 00686A7D mov eax, [0x00921F4C]
    W8(c.eax + 0x861u, uint8_t((c.ebx & 0xFF)));  // 00686A82 mov byte ptr [eax+0x861], bl
    c.ecx = R32(0x921F4Cu);  // 00686A88 mov ecx, [0x00921F4C]
    W8(c.ecx + 0x8C5u, uint8_t((c.ebx & 0xFF)));  // 00686A8E mov byte ptr [ecx+0x8C5], bl
    c.edx = R32(0x921F4Cu);  // 00686A94 mov edx, [0x00921F4C]
    W8(c.edx + 0x955u, uint8_t((c.ebx & 0xFF)));  // 00686A9A mov byte ptr [edx+0x955], bl
    c.eax = R32(0x921F4Cu);  // 00686AA0 mov eax, [0x00921F4C]
    W8(c.eax + 0x869u, uint8_t((c.ebx & 0xFF)));  // 00686AA5 mov byte ptr [eax+0x869], bl
    c.ecx = R32(0x921F4Cu);  // 00686AAB mov ecx, [0x00921F4C]
    W8(c.ecx + 0x84Au, uint8_t((c.ebx & 0xFF)));  // 00686AB1 mov byte ptr [ecx+0x84A], bl
    c.edx = R32(0x921F4Cu);  // 00686AB7 mov edx, [0x00921F4C]
    W8(c.edx + 0x89Eu, uint8_t((c.ebx & 0xFF)));  // 00686ABD mov byte ptr [edx+0x89E], bl
    c.eax = R32(0x921F4Cu);  // 00686AC3 mov eax, [0x00921F4C]
    W8(c.eax + 0x954u, uint8_t((c.ebx & 0xFF)));  // 00686AC8 mov byte ptr [eax+0x954], bl
    c.ecx = R32(0x921F4Cu);  // 00686ACE mov ecx, [0x00921F4C]
    W8(c.ecx + 0x8DAu, uint8_t((c.ebx & 0xFF)));  // 00686AD4 mov byte ptr [ecx+0x8DA], bl
    c.edx = R32(0x921F4Cu);  // 00686ADA mov edx, [0x00921F4C]
    W8(c.edx + 0x911u, uint8_t((c.ebx & 0xFF)));  // 00686AE0 mov byte ptr [edx+0x911], bl
    c.eax = R32(0x921F4Cu);  // 00686AE6 mov eax, [0x00921F4C]
    W8(c.eax + 0x8D8u, uint8_t((c.ebx & 0xFF)));  // 00686AEB mov byte ptr [eax+0x8D8], bl
    c.ecx = R32(0x921F4Cu);  // 00686AF1 mov ecx, [0x00921F4C]
    W8(c.ecx + 0x885u, uint8_t((c.ebx & 0xFF)));  // 00686AF7 mov byte ptr [ecx+0x885], bl
    c.edx = R32(0x921F4Cu);  // 00686AFD mov edx, [0x00921F4C]
    W8(c.edx + 0x928u, uint8_t((c.ebx & 0xFF)));  // 00686B03 mov byte ptr [edx+0x928], bl
    c.eax = R32(0x921F4Cu);  // 00686B09 mov eax, [0x00921F4C]
    W8(c.eax + 0x868u, uint8_t((c.ebx & 0xFF)));  // 00686B0E mov byte ptr [eax+0x868], bl
    c.ecx = R32(0x921F4Cu);  // 00686B14 mov ecx, [0x00921F4C]
    W8(c.ecx + 0x905u, uint8_t((c.ebx & 0xFF)));  // 00686B1A mov byte ptr [ecx+0x905], bl
    c.edx = R32(0x921F4Cu);  // 00686B20 mov edx, [0x00921F4C]
    W8(c.edx + 0x908u, uint8_t((c.ebx & 0xFF)));  // 00686B26 mov byte ptr [edx+0x908], bl
    c.eax = R32(0x921F4Cu);  // 00686B2C mov eax, [0x00921F4C]
    W8(c.eax + 0x926u, uint8_t((c.ebx & 0xFF)));  // 00686B31 mov byte ptr [eax+0x926], bl
    c.ecx = R32(0x921F4Cu);  // 00686B37 mov ecx, [0x00921F4C]
    W8(c.ecx + 0x93Du, uint8_t((c.ebx & 0xFF)));  // 00686B3D mov byte ptr [ecx+0x93D], bl
    c.edx = R32(0x921F4Cu);  // 00686B43 mov edx, [0x00921F4C]
    W8(c.edx + 0x850u, uint8_t((c.ebx & 0xFF)));  // 00686B49 mov byte ptr [edx+0x850], bl
    c.eax = R32(0x921F4Cu);  // 00686B4F mov eax, [0x00921F4C]
    W8(c.eax + 0x8E0u, uint8_t((c.ebx & 0xFF)));  // 00686B54 mov byte ptr [eax+0x8E0], bl
    c.ecx = R32(0x921F4Cu);  // 00686B5A mov ecx, [0x00921F4C]
    W8(c.ecx + 0x927u, uint8_t((c.ebx & 0xFF)));  // 00686B60 mov byte ptr [ecx+0x927], bl
    c.edx = R32(0x921F4Cu);  // 00686B66 mov edx, [0x00921F4C]
    W8(c.edx + 0x875u, uint8_t((c.ebx & 0xFF)));  // 00686B6C mov byte ptr [edx+0x875], bl
    c.eax = R32(0x921F4Cu);  // 00686B72 mov eax, [0x00921F4C]
    W8(c.eax + 0x862u, uint8_t((c.ebx & 0xFF)));  // 00686B77 mov byte ptr [eax+0x862], bl
    c.ecx = R32(0x921F4Cu);  // 00686B7D mov ecx, [0x00921F4C]
    Push(c, c.ecx);  // 00686B83 push ecx
    c.eax = c.esp;  // 00686B84 mov eax, esp
    Push(c, 0x67DA30u);  // 00686B86 push 0x67DA30
    Push(c, c.ebx);  // 00686B8B push ebx
    W32(c.ecx + 0x844u, c.ebx);  // 00686B8C mov [ecx+0x844], ebx
    c.edx = R32(0x921F4Cu);  // 00686B92 mov edx, [0x00921F4C]
    c.ecx = R32(c.edx + 0x4u);  // 00686B98 mov ecx, [edx+0x04]
    Push(c, c.ebx);  // 00686B9B push ebx
    Push(c, c.ebx);  // 00686B9C push ebx
    Push(c, c.ebx);  // 00686B9D push ebx
    W32(c.eax, c.ecx);  // 00686B9E mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00686BA5);  // 00686BA0 call 0x0011A910
    c.eax = R32(0x921F4Cu);  // 00686BA5 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 00686BAA add esp, 0x18
    if (c.eax != c.ebx) {  // 00686BAF jz 0x00686BB6
        c.eax = c.eax + 0x4u;  // 00686BB1 add eax, 0x04
        goto loc_00686BB8;  // 00686BB4 jmp 0x00686BB8
    }
    c.eax = 0u;  // 00686BB6 xor eax, eax
loc_00686BB8:
    c.edx = R32(c.eax);  // 00686BB8 mov edx, [eax]
    Push(c, c.ecx);  // 00686BBA push ecx
    c.ecx = c.esp;  // 00686BBB mov ecx, esp
    Push(c, 0x685430u);  // 00686BBD push 0x685430
    Push(c, c.ebx);  // 00686BC2 push ebx
    Push(c, c.ebx);  // 00686BC3 push ebx
    Push(c, c.ebx);  // 00686BC4 push ebx
    Push(c, c.ebx);  // 00686BC5 push ebx
    W32(c.ecx, c.edx);  // 00686BC6 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x00686BCD);  // 00686BC8 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00686BCD add esp, 0x18
loc_00686BD0:
    c.ebx = Pop(c);  // 00686BD0 pop ebx
    return Ret(c);  // 00686BD1 ret
}

// BroLvl_troina_Event5EndDialog (00686CF0): calls Scr_HashName ("troina_e5::event5_end_dialog"), the script interface's GScr_GetEntVar, the script interface's Scr_QueueNotify, 0x686A60 (notify hashes 0xE2A210CF, 0x5537592B); sets the level object's byte +0x965
void BroLvl_troina_Event5EndDialog(X86Context& c) {
    Push(c, c.ecx);  // 00686CF0 push ecx
    c.eax = c.esp;  // 00686CF1 lea eax, [esp]
    Push(c, 0x815568u);  // 00686CF4 push 0x815568
    Push(c, c.eax);  // 00686CF9 push eax
    CallAt(c, 0x0011D890, 0x00686CFF);  // 00686CFA call 0x0011D890
    c.eax = R32(c.eax);  // 00686CFF mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 00686D01 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 00686D05 push eax
    Push(c, 0xE2A210CFu);  // 00686D06 push 0xE2A210CF
    Push(c, c.ecx);  // 00686D0B push ecx
    CallAt(c, R32(0x9221C0u), 0x00686D12);  // 00686D0C call [0x009221C0]
    c.eax = R32(0x921F4Cu);  // 00686D12 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x14u;  // 00686D17 add esp, 0x14
    if (c.eax != 0) {  // 00686D1C jz 0x00686D23
        c.eax = c.eax + 0x4u;  // 00686D1E add eax, 0x04
        goto loc_00686D25;  // 00686D21 jmp 0x00686D25
    }
    c.eax = 0u;  // 00686D23 xor eax, eax
loc_00686D25:
    c.edx = R32(c.eax);  // 00686D25 mov edx, [eax]
    Push(c, 0x5537592Bu);  // 00686D27 push 0x5537592B
    Push(c, c.edx);  // 00686D2C push edx
    CallAt(c, R32(0x9221A4u), 0x00686D33);  // 00686D2D call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 00686D33 mov eax, [0x00921F4C]
    W8(c.eax + 0x965u, uint8_t(0x1u));  // 00686D38 mov byte ptr [eax+0x965], 0x01
    c.ecx = R32(0x921F4Cu);  // 00686D3F mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x4u);  // 00686D45 mov edx, [ecx+0x04]
    c.esp = c.esp + 0x4u;  // 00686D48 add esp, 0x04
    c.eax = c.esp;  // 00686D4B mov eax, esp
    W32(c.eax, c.edx);  // 00686D4D mov [eax], edx
    CallAt(c, 0x00686A60, 0x00686D54);  // 00686D4F call 0x00686A60
    c.esp = c.esp + 0x8u;  // 00686D54 add esp, 0x08
    return Ret(c);  // 00686D57 ret
}

// BroLvl_troina_Start_Event5Ambush (00689240): calls Scr_StartThreadFunctor1 (2 times); threads of BroLvl_troina_Event5Ambush
void BroLvl_troina_Start_Event5Ambush(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00689240 mov eax, [0x00921F4C]
    Push(c, c.ebx);  // 00689245 push ebx
    c.ebx = 0u;  // 00689246 xor ebx, ebx
    W8(c.eax + 0x8B2u, uint8_t((c.ebx & 0xFF)));  // 00689248 mov byte ptr [eax+0x8B2], bl
    c.ecx = R32(0x921F4Cu);  // 0068924E mov ecx, [0x00921F4C]
    W8(c.ecx + 0x907u, uint8_t((c.ebx & 0xFF)));  // 00689254 mov byte ptr [ecx+0x907], bl
    c.edx = R32(0x921F4Cu);  // 0068925A mov edx, [0x00921F4C]
    W8(c.edx + 0x912u, uint8_t((c.ebx & 0xFF)));  // 00689260 mov byte ptr [edx+0x912], bl
    c.eax = R32(0x921F4Cu);  // 00689266 mov eax, [0x00921F4C]
    W8(c.eax + 0x942u, uint8_t((c.ebx & 0xFF)));  // 0068926B mov byte ptr [eax+0x942], bl
    c.ecx = R32(0x921F4Cu);  // 00689271 mov ecx, [0x00921F4C]
    W8(c.ecx + 0x8F1u, uint8_t((c.ebx & 0xFF)));  // 00689277 mov byte ptr [ecx+0x8F1], bl
    c.edx = R32(0x921F4Cu);  // 0068927D mov edx, [0x00921F4C]
    W8(c.edx + 0x8B8u, uint8_t((c.ebx & 0xFF)));  // 00689283 mov byte ptr [edx+0x8B8], bl
    c.eax = R32(0x921F4Cu);  // 00689289 mov eax, [0x00921F4C]
    W8(c.eax + 0x8B3u, uint8_t((c.ebx & 0xFF)));  // 0068928E mov byte ptr [eax+0x8B3], bl
    c.ecx = R32(0x921F4Cu);  // 00689294 mov ecx, [0x00921F4C]
    W8(c.ecx + 0x886u, uint8_t((c.ebx & 0xFF)));  // 0068929A mov byte ptr [ecx+0x886], bl
    c.edx = R32(0x921F4Cu);  // 006892A0 mov edx, [0x00921F4C]
    W8(c.edx + 0x965u, uint8_t((c.ebx & 0xFF)));  // 006892A6 mov byte ptr [edx+0x965], bl
    c.eax = R32(0x921F4Cu);  // 006892AC mov eax, [0x00921F4C]
    W8(c.eax + 0x8B7u, uint8_t((c.ebx & 0xFF)));  // 006892B1 mov byte ptr [eax+0x8B7], bl
    c.ecx = R32(0x921F4Cu);  // 006892B7 mov ecx, [0x00921F4C]
    W8(c.ecx + 0x860u, uint8_t((c.ebx & 0xFF)));  // 006892BD mov byte ptr [ecx+0x860], bl
    c.edx = R32(0x921F4Cu);  // 006892C3 mov edx, [0x00921F4C]
    W8(c.edx + 0x8B1u, uint8_t((c.ebx & 0xFF)));  // 006892C9 mov byte ptr [edx+0x8B1], bl
    c.eax = R32(0x921F4Cu);  // 006892CF mov eax, [0x00921F4C]
    W8(c.eax + 0x93Fu, uint8_t((c.ebx & 0xFF)));  // 006892D4 mov byte ptr [eax+0x93F], bl
    c.ecx = R32(0x921F4Cu);  // 006892DA mov ecx, [0x00921F4C]
    W8(c.ecx + 0x87Fu, uint8_t((c.ebx & 0xFF)));  // 006892E0 mov byte ptr [ecx+0x87F], bl
    c.edx = R32(0x921F4Cu);  // 006892E6 mov edx, [0x00921F4C]
    W8(c.edx + 0x906u, uint8_t((c.ebx & 0xFF)));  // 006892EC mov byte ptr [edx+0x906], bl
    c.eax = R32(0x921F4Cu);  // 006892F2 mov eax, [0x00921F4C]
    W8(c.eax + 0x94Eu, uint8_t((c.ebx & 0xFF)));  // 006892F7 mov byte ptr [eax+0x94E], bl
    c.ecx = R32(0x921F4Cu);  // 006892FD mov ecx, [0x00921F4C]
    W8(c.ecx + 0x876u, uint8_t((c.ebx & 0xFF)));  // 00689303 mov byte ptr [ecx+0x876], bl
    c.edx = R32(0x921F4Cu);  // 00689309 mov edx, [0x00921F4C]
    W8(c.edx + 0x874u, uint8_t((c.ebx & 0xFF)));  // 0068930F mov byte ptr [edx+0x874], bl
    c.eax = R32(0x921F4Cu);  // 00689315 mov eax, [0x00921F4C]
    Push(c, c.ecx);  // 0068931A push ecx
    W8(c.eax + 0x8B5u, uint8_t((c.ebx & 0xFF)));  // 0068931B mov byte ptr [eax+0x8B5], bl
    c.ecx = R32(0x921F4Cu);  // 00689321 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x4u);  // 00689327 mov edx, [ecx+0x04]
    c.eax = c.esp;  // 0068932A mov eax, esp
    Push(c, 0x688650u);  // 0068932C push 0x688650
    Push(c, c.ebx);  // 00689331 push ebx
    Push(c, c.ebx);  // 00689332 push ebx
    Push(c, c.ebx);  // 00689333 push ebx
    Push(c, c.ebx);  // 00689334 push ebx
    W32(c.eax, c.edx);  // 00689335 mov [eax], edx
    CallAt(c, 0x0011A910, 0x0068933C);  // 00689337 call 0x0011A910
    c.eax = R32(0x921F4Cu);  // 0068933C mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 00689341 add esp, 0x18
    if (c.eax != c.ebx) {  // 00689346 jz 0x0068934D
        c.eax = c.eax + 0x4u;  // 00689348 add eax, 0x04
        goto loc_0068934F;  // 0068934B jmp 0x0068934F
    }
    c.eax = 0u;  // 0068934D xor eax, eax
loc_0068934F:
    c.eax = R32(c.eax);  // 0068934F mov eax, [eax]
    Push(c, c.ecx);  // 00689351 push ecx
    c.ecx = c.esp;  // 00689352 mov ecx, esp
    Push(c, 0x67FDB0u);  // 00689354 push 0x67FDB0
    Push(c, c.ebx);  // 00689359 push ebx
    Push(c, c.ebx);  // 0068935A push ebx
    Push(c, c.ebx);  // 0068935B push ebx
    Push(c, c.ebx);  // 0068935C push ebx
    W32(c.ecx, c.eax);  // 0068935D mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00689364);  // 0068935F call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00689364 add esp, 0x18
    c.ebx = Pop(c);  // 00689367 pop ebx
    return Ret(c);  // 00689368 ret
}

// BroLvl_troina_Start_Checkpoint3_Etc (00689EC0): calls Scr_StartThreadFunctor1 (4 times); threads of BroLvl_troina_Checkpoint3, BroLvl_troina_Event4Mortars
void BroLvl_troina_Start_Checkpoint3_Etc(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00689EC0 mov eax, [0x00921F4C]
    Push(c, c.ebx);  // 00689EC5 push ebx
    c.ebx = 0u;  // 00689EC6 xor ebx, ebx
    W8(c.eax + 0x904u, uint8_t((c.ebx & 0xFF)));  // 00689EC8 mov byte ptr [eax+0x904], bl
    c.ecx = R32(0x921F4Cu);  // 00689ECE mov ecx, [0x00921F4C]
    W8(c.ecx + 0x909u, uint8_t((c.ebx & 0xFF)));  // 00689ED4 mov byte ptr [ecx+0x909], bl
    c.edx = R32(0x921F4Cu);  // 00689EDA mov edx, [0x00921F4C]
    W8(c.edx + 0x8CDu, uint8_t((c.ebx & 0xFF)));  // 00689EE0 mov byte ptr [edx+0x8CD], bl
    c.eax = R32(0x921F4Cu);  // 00689EE6 mov eax, [0x00921F4C]
    W32(c.eax + 0x864u, 0x1u);  // 00689EEB mov dword ptr [eax+0x864], 0x01
    c.ecx = R32(0x921F4Cu);  // 00689EF5 mov ecx, [0x00921F4C]
    Push(c, c.ecx);  // 00689EFB push ecx
    c.eax = c.esp;  // 00689EFC mov eax, esp
    Push(c, 0x670610u);  // 00689EFE push 0x670610
    Push(c, c.ebx);  // 00689F03 push ebx
    W8(c.ecx + 0x8E1u, uint8_t((c.ebx & 0xFF)));  // 00689F04 mov byte ptr [ecx+0x8E1], bl
    c.edx = R32(0x921F4Cu);  // 00689F0A mov edx, [0x00921F4C]
    c.ecx = R32(c.edx + 0x4u);  // 00689F10 mov ecx, [edx+0x04]
    Push(c, c.ebx);  // 00689F13 push ebx
    Push(c, c.ebx);  // 00689F14 push ebx
    Push(c, c.ebx);  // 00689F15 push ebx
    W32(c.eax, c.ecx);  // 00689F16 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00689F1D);  // 00689F18 call 0x0011A910
    c.eax = R32(0x921F4Cu);  // 00689F1D mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 00689F22 add esp, 0x18
    if (c.eax != c.ebx) {  // 00689F27 jz 0x00689F2E
        c.ecx = c.eax + 0x4u;  // 00689F29 lea ecx, [eax+0x04]
        goto loc_00689F30;  // 00689F2C jmp 0x00689F30
    }
    c.ecx = 0u;  // 00689F2E xor ecx, ecx
loc_00689F30:
    c.edx = R32(c.ecx);  // 00689F30 mov edx, [ecx]
    Push(c, c.ecx);  // 00689F32 push ecx
    c.eax = c.esp;  // 00689F33 mov eax, esp
    Push(c, 0x682FB0u);  // 00689F35 push 0x682FB0
    Push(c, c.ebx);  // 00689F3A push ebx
    Push(c, c.ebx);  // 00689F3B push ebx
    Push(c, c.ebx);  // 00689F3C push ebx
    Push(c, c.ebx);  // 00689F3D push ebx
    W32(c.eax, c.edx);  // 00689F3E mov [eax], edx
    CallAt(c, 0x0011A910, 0x00689F45);  // 00689F40 call 0x0011A910
    c.eax = R32(0x921F4Cu);  // 00689F45 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 00689F4A add esp, 0x18
    if (c.eax != c.ebx) {  // 00689F4F jz 0x00689F56
        c.ecx = c.eax + 0x4u;  // 00689F51 lea ecx, [eax+0x04]
        goto loc_00689F58;  // 00689F54 jmp 0x00689F58
    }
    c.ecx = 0u;  // 00689F56 xor ecx, ecx
loc_00689F58:
    Push(c, c.ecx);  // 00689F58 push ecx
    c.ecx = R32(c.ecx);  // 00689F59 mov ecx, [ecx]
    c.eax = c.esp;  // 00689F5B mov eax, esp
    Push(c, 0x689A90u);  // 00689F5D push 0x689A90
    Push(c, c.ebx);  // 00689F62 push ebx
    Push(c, c.ebx);  // 00689F63 push ebx
    Push(c, c.ebx);  // 00689F64 push ebx
    Push(c, c.ebx);  // 00689F65 push ebx
    W32(c.eax, c.ecx);  // 00689F66 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00689F6D);  // 00689F68 call 0x0011A910
    c.eax = R32(0x921F4Cu);  // 00689F6D mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 00689F72 add esp, 0x18
    if (c.eax != c.ebx) {  // 00689F77 jz 0x00689F7E
        c.eax = c.eax + 0x4u;  // 00689F79 add eax, 0x04
        goto loc_00689F80;  // 00689F7C jmp 0x00689F80
    }
    c.eax = 0u;  // 00689F7E xor eax, eax
loc_00689F80:
    c.edx = R32(c.eax);  // 00689F80 mov edx, [eax]
    Push(c, c.ecx);  // 00689F82 push ecx
    c.ecx = c.esp;  // 00689F83 mov ecx, esp
    Push(c, 0x676AA0u);  // 00689F85 push 0x676AA0
    Push(c, c.ebx);  // 00689F8A push ebx
    Push(c, c.ebx);  // 00689F8B push ebx
    Push(c, c.ebx);  // 00689F8C push ebx
    Push(c, c.ebx);  // 00689F8D push ebx
    W32(c.ecx, c.edx);  // 00689F8E mov [ecx], edx
    CallAt(c, 0x0011A910, 0x00689F95);  // 00689F90 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00689F95 add esp, 0x18
    c.ebx = Pop(c);  // 00689F98 pop ebx
    return Ret(c);  // 00689F99 ret
}

// BroLvl_troina_Notify4BEBA305 (00689FA0): calls the script interface's Scr_QueueNotify, 0x689EC0 (2 times) (notify hash 0x4BEBA305)
void BroLvl_troina_Notify4BEBA305(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00689FA0 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00689FA7 jz 0x00689FAE
        c.eax = c.eax + 0x4u;  // 00689FA9 add eax, 0x04
        goto loc_00689FB0;  // 00689FAC jmp 0x00689FB0
    }
    c.eax = 0u;  // 00689FAE xor eax, eax
loc_00689FB0:
    c.eax = R32(c.eax);  // 00689FB0 mov eax, [eax]
    Push(c, 0x4BEBA305u);  // 00689FB2 push 0x4BEBA305
    Push(c, c.eax);  // 00689FB7 push eax
    CallAt(c, R32(0x9221A4u), 0x00689FBE);  // 00689FB8 call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 00689FBE mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00689FC3 add esp, 0x08
    if (c.eax != 0) {  // 00689FC8 jz 0x00689FDC
        c.edx = R32(c.eax + 0x4u);  // 00689FCA mov edx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 00689FCD add eax, 0x04
        Push(c, c.ecx);  // 00689FD0 push ecx
        c.ecx = c.esp;  // 00689FD1 mov ecx, esp
        W32(c.ecx, c.edx);  // 00689FD3 mov [ecx], edx
        CallAt(c, 0x00689EC0, 0x00689FDA);  // 00689FD5 call 0x00689EC0
        c.ecx = Pop(c);  // 00689FDA pop ecx
        return Ret(c);  // 00689FDB ret
    }
    c.eax = 0u;  // 00689FDC xor eax, eax
    c.edx = R32(c.eax);  // 00689FDE mov edx, [eax]
    Push(c, c.ecx);  // 00689FE0 push ecx
    c.ecx = c.esp;  // 00689FE1 mov ecx, esp
    W32(c.ecx, c.edx);  // 00689FE3 mov [ecx], edx
    CallAt(c, 0x00689EC0, 0x00689FEA);  // 00689FE5 call 0x00689EC0
    c.ecx = Pop(c);  // 00689FEA pop ecx
    return Ret(c);  // 00689FEB ret
}

// BroLvl_troina_Start_Event3MgNest_Etc (0068B650): calls Scr_StartThreadFunctor1 (5 times); threads of BroLvl_troina_Event3MgNest, BroLvl_troina_Event3NestAllies, BroLvl_troina_KellySidePath
void BroLvl_troina_Start_Event3MgNest_Etc(X86Context& c) {
    c.ecx = R32(0x921F4Cu);  // 0068B650 mov ecx, [0x00921F4C]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x964u)));  // 0068B656 mov al, byte ptr [ecx+0x964]
    Push(c, c.ebx);  // 0068B65C push ebx
    c.ebx = 0u;  // 0068B65D xor ebx, ebx
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) goto loc_0068B7E2;  // 0068B661 jnz 0x0068B7E2
    Push(c, c.ecx);  // 0068B667 push ecx
    c.ecx = R32(c.ecx + 0x4u);  // 0068B668 mov ecx, [ecx+0x04]
    c.eax = c.esp;  // 0068B66B mov eax, esp
    Push(c, 0x676750u);  // 0068B66D push 0x676750
    Push(c, c.ebx);  // 0068B672 push ebx
    Push(c, c.ebx);  // 0068B673 push ebx
    Push(c, c.ebx);  // 0068B674 push ebx
    Push(c, c.ebx);  // 0068B675 push ebx
    W32(c.eax, c.ecx);  // 0068B676 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0068B67D);  // 0068B678 call 0x0011A910
    c.eax = R32(0x921F4Cu);  // 0068B67D mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 0068B682 add esp, 0x18
    if (c.eax != c.ebx) {  // 0068B687 jz 0x0068B68E
        c.ecx = c.eax + 0x4u;  // 0068B689 lea ecx, [eax+0x04]
        goto loc_0068B690;  // 0068B68C jmp 0x0068B690
    }
    c.ecx = 0u;  // 0068B68E xor ecx, ecx
loc_0068B690:
    c.edx = R32(c.ecx);  // 0068B690 mov edx, [ecx]
    Push(c, c.ecx);  // 0068B692 push ecx
    c.eax = c.esp;  // 0068B693 mov eax, esp
    Push(c, 0x68A7C0u);  // 0068B695 push 0x68A7C0
    Push(c, c.ebx);  // 0068B69A push ebx
    Push(c, c.ebx);  // 0068B69B push ebx
    Push(c, c.ebx);  // 0068B69C push ebx
    Push(c, c.ebx);  // 0068B69D push ebx
    W32(c.eax, c.edx);  // 0068B69E mov [eax], edx
    CallAt(c, 0x0011A910, 0x0068B6A5);  // 0068B6A0 call 0x0011A910
    c.eax = R32(0x921F4Cu);  // 0068B6A5 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 0068B6AA add esp, 0x18
    if (c.eax != c.ebx) {  // 0068B6AF jz 0x0068B6B6
        c.ecx = c.eax + 0x4u;  // 0068B6B1 lea ecx, [eax+0x04]
        goto loc_0068B6B8;  // 0068B6B4 jmp 0x0068B6B8
    }
    c.ecx = 0u;  // 0068B6B6 xor ecx, ecx
loc_0068B6B8:
    Push(c, c.ecx);  // 0068B6B8 push ecx
    c.ecx = R32(c.ecx);  // 0068B6B9 mov ecx, [ecx]
    c.eax = c.esp;  // 0068B6BB mov eax, esp
    Push(c, 0x67A940u);  // 0068B6BD push 0x67A940
    Push(c, c.ebx);  // 0068B6C2 push ebx
    Push(c, c.ebx);  // 0068B6C3 push ebx
    Push(c, c.ebx);  // 0068B6C4 push ebx
    Push(c, c.ebx);  // 0068B6C5 push ebx
    W32(c.eax, c.ecx);  // 0068B6C6 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0068B6CD);  // 0068B6C8 call 0x0011A910
    c.eax = R32(0x921F4Cu);  // 0068B6CD mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 0068B6D2 add esp, 0x18
    if (c.eax != c.ebx) {  // 0068B6D7 jz 0x0068B6DE
        c.ecx = c.eax + 0x4u;  // 0068B6D9 lea ecx, [eax+0x04]
        goto loc_0068B6E0;  // 0068B6DC jmp 0x0068B6E0
    }
    c.ecx = 0u;  // 0068B6DE xor ecx, ecx
loc_0068B6E0:
    c.edx = R32(c.ecx);  // 0068B6E0 mov edx, [ecx]
    Push(c, c.ecx);  // 0068B6E2 push ecx
    c.eax = c.esp;  // 0068B6E3 mov eax, esp
    Push(c, 0x66B870u);  // 0068B6E5 push 0x66B870
    Push(c, c.ebx);  // 0068B6EA push ebx
    Push(c, c.ebx);  // 0068B6EB push ebx
    Push(c, c.ebx);  // 0068B6EC push ebx
    Push(c, c.ebx);  // 0068B6ED push ebx
    W32(c.eax, c.edx);  // 0068B6EE mov [eax], edx
    CallAt(c, 0x0011A910, 0x0068B6F5);  // 0068B6F0 call 0x0011A910
    c.eax = R32(0x921F4Cu);  // 0068B6F5 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 0068B6FA add esp, 0x18
    if (c.eax != c.ebx) {  // 0068B6FF jz 0x0068B706
        c.ecx = c.eax + 0x4u;  // 0068B701 lea ecx, [eax+0x04]
        goto loc_0068B708;  // 0068B704 jmp 0x0068B708
    }
    c.ecx = 0u;  // 0068B706 xor ecx, ecx
loc_0068B708:
    Push(c, c.ecx);  // 0068B708 push ecx
    c.ecx = R32(c.ecx);  // 0068B709 mov ecx, [ecx]
    c.eax = c.esp;  // 0068B70B mov eax, esp
    Push(c, 0x6653C0u);  // 0068B70D push 0x6653C0
    Push(c, c.ebx);  // 0068B712 push ebx
    Push(c, c.ebx);  // 0068B713 push ebx
    Push(c, c.ebx);  // 0068B714 push ebx
    Push(c, c.ebx);  // 0068B715 push ebx
    W32(c.eax, c.ecx);  // 0068B716 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0068B71D);  // 0068B718 call 0x0011A910
    c.edx = R32(0x921F4Cu);  // 0068B71D mov edx, [0x00921F4C]
    SetLow8(c.eax, 0x1u);  // 0068B723 mov al, 0x01
    W8(c.edx + 0x964u, uint8_t((c.eax & 0xFF)));  // 0068B725 mov byte ptr [edx+0x964], al
    c.ecx = R32(0x921F4Cu);  // 0068B72B mov ecx, [0x00921F4C]
    W8(c.ecx + 0x89Du, uint8_t((c.ebx & 0xFF)));  // 0068B731 mov byte ptr [ecx+0x89D], bl
    c.edx = R32(0x921F4Cu);  // 0068B737 mov edx, [0x00921F4C]
    W8(c.edx + 0x8B4u, uint8_t((c.ebx & 0xFF)));  // 0068B73D mov byte ptr [edx+0x8B4], bl
    c.ecx = R32(0x921F4Cu);  // 0068B743 mov ecx, [0x00921F4C]
    W8(c.ecx + 0x858u, uint8_t((c.ebx & 0xFF)));  // 0068B749 mov byte ptr [ecx+0x858], bl
    c.edx = R32(0x921F4Cu);  // 0068B74F mov edx, [0x00921F4C]
    W8(c.edx + 0x910u, uint8_t((c.ebx & 0xFF)));  // 0068B755 mov byte ptr [edx+0x910], bl
    c.ecx = R32(0x921F4Cu);  // 0068B75B mov ecx, [0x00921F4C]
    W8(c.ecx + 0x93Cu, uint8_t((c.ebx & 0xFF)));  // 0068B761 mov byte ptr [ecx+0x93C], bl
    c.edx = R32(0x921F4Cu);  // 0068B767 mov edx, [0x00921F4C]
    W8(c.edx + 0x894u, uint8_t((c.ebx & 0xFF)));  // 0068B76D mov byte ptr [edx+0x894], bl
    c.ecx = R32(0x921F4Cu);  // 0068B773 mov ecx, [0x00921F4C]
    W8(c.ecx + 0x8C4u, uint8_t((c.ebx & 0xFF)));  // 0068B779 mov byte ptr [ecx+0x8C4], bl
    c.edx = R32(0x921F4Cu);  // 0068B77F mov edx, [0x00921F4C]
    W8(c.edx + 0x925u, uint8_t((c.ebx & 0xFF)));  // 0068B785 mov byte ptr [edx+0x925], bl
    c.ecx = R32(0x921F4Cu);  // 0068B78B mov ecx, [0x00921F4C]
    W8(c.ecx + 0x8CCu, uint8_t((c.ebx & 0xFF)));  // 0068B791 mov byte ptr [ecx+0x8CC], bl
    c.edx = R32(0x921F4Cu);  // 0068B797 mov edx, [0x00921F4C]
    W8(c.edx + 0x941u, uint8_t((c.ebx & 0xFF)));  // 0068B79D mov byte ptr [edx+0x941], bl
    c.ecx = R32(0x921F4Cu);  // 0068B7A3 mov ecx, [0x00921F4C]
    W8(c.ecx + 0x940u, uint8_t((c.ebx & 0xFF)));  // 0068B7A9 mov byte ptr [ecx+0x940], bl
    c.edx = R32(0x921F4Cu);  // 0068B7AF mov edx, [0x00921F4C]
    W8(c.edx + 0x87Eu, uint8_t((c.ebx & 0xFF)));  // 0068B7B5 mov byte ptr [edx+0x87E], bl
    c.ecx = R32(0x921F4Cu);  // 0068B7BB mov ecx, [0x00921F4C]
    W8(c.ecx + 0x884u, uint8_t((c.ebx & 0xFF)));  // 0068B7C1 mov byte ptr [ecx+0x884], bl
    c.edx = R32(0x921F4Cu);  // 0068B7C7 mov edx, [0x00921F4C]
    W8(c.edx + 0x8D9u, uint8_t((c.ebx & 0xFF)));  // 0068B7CD mov byte ptr [edx+0x8D9], bl
    c.ecx = R32(0x921F4Cu);  // 0068B7D3 mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 0068B7D9 add esp, 0x18
    W8(c.ecx + 0x89Cu, uint8_t((c.eax & 0xFF)));  // 0068B7DC mov byte ptr [ecx+0x89C], al
loc_0068B7E2:
    c.ebx = Pop(c);  // 0068B7E2 pop ebx
    return Ret(c);  // 0068B7E3 ret
}

// Bro_troina_e3__event3_mg_nest_spawn (0068B7F0): calls Scr_HashName ("troina_e3::event3_mg_nest_spawn"), the script interface's GScr_GetEntVar, the script interface's Scr_QueueNotify, 0x68B650 (notify hash 0xE2A210CF); sets the level object's byte +0x8CC
void Bro_troina_e3__event3_mg_nest_spawn(X86Context& c) {
    Push(c, c.ecx);  // 0068B7F0 push ecx
    c.eax = c.esp;  // 0068B7F1 lea eax, [esp]
    Push(c, 0x81580Cu);  // 0068B7F4 push 0x81580C
    Push(c, c.eax);  // 0068B7F9 push eax
    CallAt(c, 0x0011D890, 0x0068B7FF);  // 0068B7FA call 0x0011D890
    c.eax = R32(c.eax);  // 0068B7FF mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0068B801 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0068B805 push eax
    Push(c, 0xE2A210CFu);  // 0068B806 push 0xE2A210CF
    Push(c, c.ecx);  // 0068B80B push ecx
    CallAt(c, R32(0x9221C0u), 0x0068B812);  // 0068B80C call [0x009221C0]
    c.eax = R32(0x921F4Cu);  // 0068B812 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x14u;  // 0068B817 add esp, 0x14
    if (c.eax != 0) {  // 0068B81C jz 0x0068B823
        c.eax = c.eax + 0x4u;  // 0068B81E add eax, 0x04
        goto loc_0068B825;  // 0068B821 jmp 0x0068B825
    }
    c.eax = 0u;  // 0068B823 xor eax, eax
loc_0068B825:
    c.edx = R32(c.eax);  // 0068B825 mov edx, [eax]
    Push(c, 0xF358040u);  // 0068B827 push 0xF358040
    Push(c, c.edx);  // 0068B82C push edx
    CallAt(c, R32(0x9221A4u), 0x0068B833);  // 0068B82D call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 0068B833 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0068B838 add esp, 0x08
    if (c.eax != 0) {  // 0068B83D jz 0x0068B844
        c.eax = c.eax + 0x4u;  // 0068B83F add eax, 0x04
        goto loc_0068B846;  // 0068B842 jmp 0x0068B846
    }
    c.eax = 0u;  // 0068B844 xor eax, eax
loc_0068B846:
    c.eax = R32(c.eax);  // 0068B846 mov eax, [eax]
    Push(c, c.ecx);  // 0068B848 push ecx
    c.ecx = c.esp;  // 0068B849 mov ecx, esp
    W32(c.ecx, c.eax);  // 0068B84B mov [ecx], eax
    CallAt(c, 0x0068B650, 0x0068B852);  // 0068B84D call 0x0068B650
    c.ecx = R32(0x921F4Cu);  // 0068B852 mov ecx, [0x00921F4C]
    W8(c.ecx + 0x8CCu, uint8_t(0x1u));  // 0068B858 mov byte ptr [ecx+0x8CC], 0x01
    c.esp = c.esp + 0x8u;  // 0068B85F add esp, 0x08
    return Ret(c);  // 0068B862 ret
}

// BroLvl_troina_Notify4BEB8305 (0068C3F0): calls 0x68B650, the script interface's Scr_QueueNotify (2 times) (notify hash 0x4BEB8305)
void BroLvl_troina_Notify4BEB8305(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 0068C3F0 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0068C3F7 jz 0x0068C3FE
        c.ecx = c.eax + 0x4u;  // 0068C3F9 lea ecx, [eax+0x04]
        goto loc_0068C400;  // 0068C3FC jmp 0x0068C400
    }
    c.ecx = 0u;  // 0068C3FE xor ecx, ecx
loc_0068C400:
    Push(c, c.ecx);  // 0068C400 push ecx
    c.ecx = R32(c.ecx);  // 0068C401 mov ecx, [ecx]
    c.eax = c.esp;  // 0068C403 mov eax, esp
    W32(c.eax, c.ecx);  // 0068C405 mov [eax], ecx
    CallAt(c, 0x0068B650, 0x0068C40C);  // 0068C407 call 0x0068B650
    c.eax = R32(0x921F4Cu);  // 0068C40C mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0068C411 add esp, 0x04
    if (c.eax != 0) {  // 0068C416 jz 0x0068C42E
        c.edx = R32(c.eax + 0x4u);  // 0068C418 mov edx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 0068C41B add eax, 0x04
        Push(c, 0x4BEB8305u);  // 0068C41E push 0x4BEB8305
        Push(c, c.edx);  // 0068C423 push edx
        CallAt(c, R32(0x9221A4u), 0x0068C42A);  // 0068C424 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 0068C42A add esp, 0x08
        return Ret(c);  // 0068C42D ret
    }
    c.eax = 0u;  // 0068C42E xor eax, eax
    c.edx = R32(c.eax);  // 0068C430 mov edx, [eax]
    Push(c, 0x4BEB8305u);  // 0068C432 push 0x4BEB8305
    Push(c, c.edx);  // 0068C437 push edx
    CallAt(c, R32(0x9221A4u), 0x0068C43E);  // 0068C438 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0068C43E add esp, 0x08
    return Ret(c);  // 0068C441 ret
}

// BroLvl_troina_Start_Event2AxisGuys (0068DD90): calls Scr_StartThreadFunctor1 (2 times); threads of BroLvl_troina_Event2AxisGuys
void BroLvl_troina_Start_Event2AxisGuys(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 0068DD90 mov eax, [0x00921F4C]
    Push(c, c.ebx);  // 0068DD95 push ebx
    c.ebx = 0u;  // 0068DD96 xor ebx, ebx
    W32(c.eax + 0x890u, c.ebx);  // 0068DD98 mov [eax+0x890], ebx
    c.ecx = R32(0x921F4Cu);  // 0068DD9E mov ecx, [0x00921F4C]
    W8(c.ecx + 0x848u, uint8_t((c.ebx & 0xFF)));  // 0068DDA4 mov byte ptr [ecx+0x848], bl
    c.edx = R32(0x921F4Cu);  // 0068DDAA mov edx, [0x00921F4C]
    W8(c.edx + 0x8F9u, uint8_t((c.ebx & 0xFF)));  // 0068DDB0 mov byte ptr [edx+0x8F9], bl
    c.eax = R32(0x921F4Cu);  // 0068DDB6 mov eax, [0x00921F4C]
    W8(c.eax + 0x8B0u, uint8_t((c.ebx & 0xFF)));  // 0068DDBB mov byte ptr [eax+0x8B0], bl
    c.ecx = R32(0x921F4Cu);  // 0068DDC1 mov ecx, [0x00921F4C]
    W8(c.ecx + 0x8A4u, uint8_t((c.ebx & 0xFF)));  // 0068DDC7 mov byte ptr [ecx+0x8A4], bl
    c.edx = R32(0x921F4Cu);  // 0068DDCD mov edx, [0x00921F4C]
    W8(c.edx + 0x8F8u, uint8_t((c.ebx & 0xFF)));  // 0068DDD3 mov byte ptr [edx+0x8F8], bl
    c.eax = R32(0x921F4Cu);  // 0068DDD9 mov eax, [0x00921F4C]
    W8(c.eax + 0x94Du, uint8_t((c.ebx & 0xFF)));  // 0068DDDE mov byte ptr [eax+0x94D], bl
    c.ecx = R32(0x921F4Cu);  // 0068DDE4 mov ecx, [0x00921F4C]
    W8(c.ecx + 0x87Cu, uint8_t((c.ebx & 0xFF)));  // 0068DDEA mov byte ptr [ecx+0x87C], bl
    c.edx = R32(0x921F4Cu);  // 0068DDF0 mov edx, [0x00921F4C]
    W8(c.edx + 0x863u, uint8_t((c.ebx & 0xFF)));  // 0068DDF6 mov byte ptr [edx+0x863], bl
    c.eax = R32(0x921F4Cu);  // 0068DDFC mov eax, [0x00921F4C]
    Push(c, c.ecx);  // 0068DE01 push ecx
    W8(c.eax + 0x86Au, uint8_t((c.ebx & 0xFF)));  // 0068DE02 mov byte ptr [eax+0x86A], bl
    c.ecx = R32(0x921F4Cu);  // 0068DE08 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x4u);  // 0068DE0E mov edx, [ecx+0x04]
    c.eax = c.esp;  // 0068DE11 mov eax, esp
    Push(c, 0x66FB90u);  // 0068DE13 push 0x66FB90
    Push(c, c.ebx);  // 0068DE18 push ebx
    Push(c, c.ebx);  // 0068DE19 push ebx
    Push(c, c.ebx);  // 0068DE1A push ebx
    Push(c, c.ebx);  // 0068DE1B push ebx
    W32(c.eax, c.edx);  // 0068DE1C mov [eax], edx
    CallAt(c, 0x0011A910, 0x0068DE23);  // 0068DE1E call 0x0011A910
    c.eax = R32(0x921F4Cu);  // 0068DE23 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 0068DE28 add esp, 0x18
    if (c.eax != c.ebx) {  // 0068DE2D jz 0x0068DE34
        c.eax = c.eax + 0x4u;  // 0068DE2F add eax, 0x04
        goto loc_0068DE36;  // 0068DE32 jmp 0x0068DE36
    }
    c.eax = 0u;  // 0068DE34 xor eax, eax
loc_0068DE36:
    c.eax = R32(c.eax);  // 0068DE36 mov eax, [eax]
    Push(c, c.ecx);  // 0068DE38 push ecx
    c.ecx = c.esp;  // 0068DE39 mov ecx, esp
    Push(c, 0x68C450u);  // 0068DE3B push 0x68C450
    Push(c, c.ebx);  // 0068DE40 push ebx
    Push(c, c.ebx);  // 0068DE41 push ebx
    Push(c, c.ebx);  // 0068DE42 push ebx
    Push(c, c.ebx);  // 0068DE43 push ebx
    W32(c.ecx, c.eax);  // 0068DE44 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0068DE4B);  // 0068DE46 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0068DE4B add esp, 0x18
    c.ebx = Pop(c);  // 0068DE4E pop ebx
    return Ret(c);  // 0068DE4F ret
}

// BroLvl_troina_Event1PlayerBlockOn (0068DE80): calls the script interface's GScr_GetEntArray ("event1_playerblock"), BroScr_TriggerOn, the script interface's ScriptEnt_SetSolid, the script interface's Scr_QueueNotify, 0x68DD90 (notify hashes 0xFFFFFFFF, 0xC05D5504); in an SEH frame, its script strings released
void BroLvl_troina_Event1PlayerBlockOn(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0068DE80 push 0xFFFFFFFF
    Push(c, 0x35B2E1u);  // 0068DE82 push 0x35B2E1
    c.eax = R32(c.fs_base);  // 0068DE87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0068DE8D push eax
    W32(c.fs_base, c.esp);  // 0068DE8E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0068DE95 push ecx
    Push(c, c.esi);  // 0068DE96 push esi
    Push(c, 0x815930u);  // 0068DE97 push 0x815930
    c.ecx = c.esp + 0x8u;  // 0068DE9C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0068DEA5);  // 0068DEA0 call 0x0011EB50
    Push(c, 0x0u);  // 0068DEA5 push 0x00
    Push(c, 0x0u);  // 0068DEA7 push 0x00
    Push(c, 0x0u);  // 0068DEA9 push 0x00
    c.eax = c.esp + 0x10u;  // 0068DEAB lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0068DEAF push 0xD786B4C
    Push(c, c.eax);  // 0068DEB4 push eax
    W32(c.esp + 0x24u, 0x0u);  // 0068DEB5 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x0068DEC3);  // 0068DEBD call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0068DEC3 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0068DEC6 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0068DECA mov esi, eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0068DECC mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0068DED9);  // 0068DED4 call 0x0011D640
    Push(c, c.ecx);  // 0068DED9 push ecx
    c.eax = c.esp;  // 0068DEDA mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0068DEDC mov [esp+0x08], esp
    W32(c.eax, c.esi);  // 0068DEE0 mov [eax], esi
    CallAt(c, 0x0019B940, 0x0068DEE7);  // 0068DEE2 call 0x0019B940
    Push(c, c.esi);  // 0068DEE7 push esi
    CallAt(c, R32(0x9227BCu), 0x0068DEEE);  // 0068DEE8 call [0x009227BC]
    c.eax = R32(0x921F4Cu);  // 0068DEEE mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0068DEF3 add esp, 0x08
    if (c.eax != 0) {  // 0068DEF8 jz 0x0068DEFF
        c.eax = c.eax + 0x4u;  // 0068DEFA add eax, 0x04
        goto loc_0068DF01;  // 0068DEFD jmp 0x0068DF01
    }
    c.eax = 0u;  // 0068DEFF xor eax, eax
loc_0068DF01:
    c.ecx = R32(c.eax);  // 0068DF01 mov ecx, [eax]
    Push(c, 0xC05D5504u);  // 0068DF03 push 0xC05D5504
    Push(c, c.ecx);  // 0068DF08 push ecx
    CallAt(c, R32(0x9221A4u), 0x0068DF0F);  // 0068DF09 call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 0068DF0F mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0068DF14 add esp, 0x08
    if (c.eax != 0) {  // 0068DF19 jz 0x0068DF20
        c.eax = c.eax + 0x4u;  // 0068DF1B add eax, 0x04
        goto loc_0068DF22;  // 0068DF1E jmp 0x0068DF22
    }
    c.eax = 0u;  // 0068DF20 xor eax, eax
loc_0068DF22:
    c.edx = R32(c.eax);  // 0068DF22 mov edx, [eax]
    Push(c, c.ecx);  // 0068DF24 push ecx
    c.ecx = c.esp;  // 0068DF25 mov ecx, esp
    W32(c.ecx, c.edx);  // 0068DF27 mov [ecx], edx
    CallAt(c, 0x0068DD90, 0x0068DF2E);  // 0068DF29 call 0x0068DD90
    c.ecx = R32(c.esp + 0xCu);  // 0068DF2E mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0068DF32 add esp, 0x04
    W32(c.fs_base, c.ecx);  // 0068DF35 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0068DF3C pop esi
    c.esp = c.esp + 0x10u;  // 0068DF3D add esp, 0x10
    return Ret(c);  // 0068DF40 ret
}

// BroLvl_troina_StartThreadsAndSetFlag (0068F950): calls Scr_StartThreadFunctor1 (2 times), a tail jump to the script interface's GameApi_SetFlag927314
void BroLvl_troina_StartThreadsAndSetFlag(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 0068F950 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0068F957 jz 0x0068F95E
        c.ecx = c.eax + 0x4u;  // 0068F959 lea ecx, [eax+0x04]
        goto loc_0068F960;  // 0068F95C jmp 0x0068F960
    }
    c.ecx = 0u;  // 0068F95E xor ecx, ecx
loc_0068F960:
    Push(c, c.ecx);  // 0068F960 push ecx
    c.ecx = R32(c.ecx);  // 0068F961 mov ecx, [ecx]
    c.eax = c.esp;  // 0068F963 mov eax, esp
    Push(c, 0x662B80u);  // 0068F965 push 0x662B80
    Push(c, 0x0u);  // 0068F96A push 0x00
    Push(c, 0x0u);  // 0068F96C push 0x00
    Push(c, 0x0u);  // 0068F96E push 0x00
    Push(c, 0x0u);  // 0068F970 push 0x00
    W32(c.eax, c.ecx);  // 0068F972 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0068F979);  // 0068F974 call 0x0011A910
    c.eax = R32(0x921F4Cu);  // 0068F979 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 0068F97E add esp, 0x18
    if (c.eax != 0) {  // 0068F983 jz 0x0068F98A
        c.eax = c.eax + 0x4u;  // 0068F985 add eax, 0x04
        goto loc_0068F98C;  // 0068F988 jmp 0x0068F98C
    }
    c.eax = 0u;  // 0068F98A xor eax, eax
loc_0068F98C:
    c.edx = R32(c.eax);  // 0068F98C mov edx, [eax]
    Push(c, c.ecx);  // 0068F98E push ecx
    c.ecx = c.esp;  // 0068F98F mov ecx, esp
    Push(c, 0x68F920u);  // 0068F991 push 0x68F920
    Push(c, 0x0u);  // 0068F996 push 0x00
    Push(c, 0x0u);  // 0068F998 push 0x00
    Push(c, 0x0u);  // 0068F99A push 0x00
    Push(c, 0x0u);  // 0068F99C push 0x00
    W32(c.ecx, c.edx);  // 0068F99E mov [ecx], edx
    CallAt(c, 0x0011A910, 0x0068F9A5);  // 0068F9A0 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0068F9A5 add esp, 0x18
    W32(c.esp + 0x4u, 0x0u);  // 0068F9A8 mov dword ptr [esp+0x04], 0x00
    return Jump(c, R32(0x922848u));  // 0068F9B0 jmp [0x00922848]
}

// LevelScript_troina_Main (00690200): calls Scr_Alloc, 0x691F10, Scr_Alloc, anim_wad_Anim_Ctor_PROLOGUE, the script interface's GScr_GetLevelEnt8Handle, the script interface's GScr_GetPlayerHandle, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread ("InternalMain", "entrypoint.inl"); threads of LevelScript_troina_InternalMain; in an SEH frame, its script strings released
void LevelScript_troina_Main(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00690200 push 0xFFFFFFFF
    Push(c, 0x35B4BFu);  // 00690202 push 0x35B4BF
    c.eax = R32(c.fs_base);  // 00690207 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069020D push eax
    W32(c.fs_base, c.esp);  // 0069020E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00690215 push ecx
    Push(c, 0x4u);  // 00690216 push 0x04
    Push(c, 0x96Cu);  // 00690218 push 0x96C
    CallAt(c, 0x002FB3D0, 0x00690222);  // 0069021D call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 00690222 add esp, 0x08
    W32(c.esp, c.eax);  // 00690225 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0069022A mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 00690232 jz 0x0069023D
        c.ecx = c.eax;  // 00690234 mov ecx, eax
        CallAt(c, 0x00691F10, 0x0069023B);  // 00690236 call 0x00691F10
        goto loc_0069023F;  // 0069023B jmp 0x0069023F
    }
    c.eax = 0u;  // 0069023D xor eax, eax
loc_0069023F:
    Push(c, c.esi);  // 0069023F push esi
    Push(c, 0x4u);  // 00690240 push 0x04
    Push(c, 0x19Cu);  // 00690242 push 0x19C
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00690247 mov dword ptr [esp+0x18], 0xFFFFFFFF
    W32(0x921F54u, c.eax);  // 0069024F mov [0x00921F54], eax
    W32(0x921F4Cu, c.eax);  // 00690254 mov [0x00921F4C], eax
    W32(0x922EF8u, c.eax);  // 00690259 mov [0x00922EF8], eax
    W32(0x922EE0u, c.eax);  // 0069025E mov [0x00922EE0], eax
    CallAt(c, 0x002FB3D0, 0x00690268);  // 00690263 call 0x002FB3D0
    c.esi = c.eax;  // 00690268 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0069026A add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 0069026D mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x1u);  // 00690273 mov dword ptr [esp+0x10], 0x01
    if (ua != 0) {  // 0069027B jz 0x0069028E
        c.ecx = c.esi;  // 0069027D mov ecx, esi
        CallAt(c, 0x0045D710, 0x00690284);  // 0069027F call 0x0045D710
        W32(c.esi, 0x814DC4u);  // 00690284 mov dword ptr [esi], 0x814DC4
        c.eax = c.esi;  // 0069028A mov eax, esi
        goto loc_00690290;  // 0069028C jmp 0x00690290
    }
    c.eax = 0u;  // 0069028E xor eax, eax
loc_00690290:
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00690290 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921F58u, c.eax);  // 00690298 mov [0x00921F58], eax
    W32(0x921F50u, c.eax);  // 0069029D mov [0x00921F50], eax
    W32(0x922EFCu, c.eax);  // 006902A2 mov [0x00922EFC], eax
    W32(0x922EE4u, c.eax);  // 006902A7 mov [0x00922EE4], eax
    CallAt(c, R32(0x9229ECu), 0x006902B2);  // 006902AC call [0x009229EC]
    c.ecx = R32(0x921F54u);  // 006902B2 mov ecx, [0x00921F54]
    W32(c.ecx + 0x4u, c.eax);  // 006902B8 mov [ecx+0x04], eax
    CallAt(c, R32(0x9229F0u), 0x006902C1);  // 006902BB call [0x009229F0]
    Push(c, 0xCu);  // 006902C1 push 0x0C
    W32(0x922EECu, c.eax);  // 006902C3 mov [0x00922EEC], eax
    W32(0x9236DCu, c.eax);  // 006902C8 mov [0x009236DC], eax
    W32(0x921F60u, c.eax);  // 006902CD mov [0x00921F60], eax
    CallAt(c, R32(0x922928u), 0x006902D8);  // 006902D2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006902D8 add esp, 0x04
    ua = c.eax;
    c.esi = Pop(c);  // 006902DD pop esi
    if (ua == 0) goto loc_00690305;  // 006902DE jz 0x00690305
    c.ecx = R32(0x921F54u);  // 006902E0 mov ecx, [0x00921F54]
    if (c.ecx != 0) {  // 006902E8 jz 0x006902EF
        c.ecx = c.ecx + 0x4u;  // 006902EA add ecx, 0x04
        goto loc_006902F1;  // 006902ED jmp 0x006902F1
    }
    c.ecx = 0u;  // 006902EF xor ecx, ecx
loc_006902F1:
    W32(c.eax, 0x7F5BA0u);  // 006902F1 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x6901F0u);  // 006902F7 mov dword ptr [eax+0x04], 0x6901F0
    c.edx = R32(c.ecx);  // 006902FE mov edx, [ecx]
    W32(c.eax + 0x8u, c.edx);  // 00690300 mov [eax+0x08], edx
    goto loc_00690307;  // 00690303 jmp 0x00690307
loc_00690305:
    c.eax = 0u;  // 00690305 xor eax, eax
loc_00690307:
    c.ecx = R32(0x921F54u);  // 00690307 mov ecx, [0x00921F54]
    c.ecx = R32(c.ecx + 0x4u);  // 0069030D mov ecx, [ecx+0x04]
    Push(c, 0x1u);  // 00690310 push 0x01
    Push(c, c.eax);  // 00690312 push eax
    Push(c, c.ecx);  // 00690313 push ecx
    Push(c, 0x7F8B1Cu);  // 00690314 push 0x7F8B1C
    Push(c, 0x0u);  // 00690319 push 0x00
    Push(c, 0x7F8B0Cu);  // 0069031B push 0x7F8B0C
    CallAt(c, R32(0x92216Cu), 0x00690326);  // 00690320 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 00690326 mov ecx, [esp+0x1C]
    W32(0x9229D8u, c.eax);  // 0069032A mov [0x009229D8], eax
    W32(c.fs_base, c.ecx);  // 0069032F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00690336 add esp, 0x28
    return Ret(c);  // 00690339 ret
}

// AeThreadFunctor4_ent_f_b_b_Invoke_TROINA (00690780): calls a call through [ecx+0x04]
void AeThreadFunctor4_ent_f_b_b_Invoke_TROINA(X86Context& c) {
    c.eax = 0u;  // 00690780 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x11u)));  // 00690782 mov al, byte ptr [ecx+0x11]
    c.edx = 0u;  // 00690785 xor edx, edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x10u)));  // 00690787 mov dl, byte ptr [ecx+0x10]
    Push(c, c.eax);  // 0069078A push eax
    c.eax = R32(c.ecx + 0xCu);  // 0069078B mov eax, [ecx+0x0C]
    Push(c, c.edx);  // 0069078E push edx
    c.edx = R32(c.ecx + 0x8u);  // 0069078F mov edx, [ecx+0x08]
    Push(c, c.eax);  // 00690792 push eax
    Push(c, c.ecx);  // 00690793 push ecx
    c.eax = c.esp;  // 00690794 mov eax, esp
    W32(c.eax, c.edx);  // 00690796 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0069079B);  // 00690798 call [ecx+0x04]
    c.esp = c.esp + 0x10u;  // 0069079B add esp, 0x10
    return Ret(c);  // 0069079E ret
}

// AeThreadFunctor5_ent_ent_str_anim_b_TROINA_Ctor (006907A0): only script string and memory bookkeeping: ScriptString_Copy; in an SEH frame, its script strings released (ret 0x18)
void AeThreadFunctor5_ent_ent_str_anim_b_TROINA_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006907A0 push 0xFFFFFFFF
    Push(c, 0x35B548u);  // 006907A2 push 0x35B548
    c.eax = R32(c.fs_base);  // 006907A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006907AD push eax
    W32(c.fs_base, c.esp);  // 006907AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006907B5 push ecx
    Push(c, c.esi);  // 006907B6 push esi
    c.esi = c.ecx;  // 006907B7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 006907B9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 006907BD mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 006907C1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 006907C5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 006907C8 mov eax, [esp+0x20]
    W32(c.esi, 0x8134E4u);  // 006907CC mov dword ptr [esi], 0x8134E4
    c.edx = R32(c.ecx);  // 006907D2 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 006907D4 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 006907D7 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 006907D9 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 006907DD mov [esi+0x0C], ecx
    Push(c, c.edx);  // 006907E0 push edx
    c.ecx = c.esi + 0x10u;  // 006907E1 lea ecx, [esi+0x10]
    W32(c.esp + 0x14u, 0x0u);  // 006907E4 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x006907F1);  // 006907EC call 0x0011D5E0
    c.eax = R32(c.esp + 0x28u);  // 006907F1 mov eax, [esp+0x28]
    c.ecx = R32(c.eax);  // 006907F5 mov ecx, [eax]
    c.edx = R32(c.esp + 0x2Cu);  // 006907F7 mov edx, [esp+0x2C]
    W32(c.esi + 0x14u, c.ecx);  // 006907FB mov [esi+0x14], ecx
    SetLow8(c.eax, uint32_t(R8(c.edx)));  // 006907FE mov al, byte ptr [edx]
    c.ecx = R32(c.esp + 0x8u);  // 00690800 mov ecx, [esp+0x08]
    W8(c.esi + 0x18u, uint8_t((c.eax & 0xFF)));  // 00690804 mov byte ptr [esi+0x18], al
    c.eax = c.esi;  // 00690807 mov eax, esi
    c.esi = Pop(c);  // 00690809 pop esi
    W32(c.fs_base, c.ecx);  // 0069080A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00690811 add esp, 0x10
    return Ret(c, 0x18);  // 00690814 ret 0x18
}

// AeThreadFunctor5_ent_ent_str_anim_b_Invoke_TROINA (00690820): calls a call through [esi+0x04]
void AeThreadFunctor5_ent_ent_str_anim_b_Invoke_TROINA(X86Context& c) {
    Push(c, c.ecx);  // 00690820 push ecx
    Push(c, c.esi);  // 00690821 push esi
    c.esi = c.ecx;  // 00690822 mov esi, ecx
    c.ecx = R32(c.esi + 0x14u);  // 00690824 mov ecx, [esi+0x14]
    c.eax = 0u;  // 00690827 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x18u)));  // 00690829 mov al, byte ptr [esi+0x18]
    c.edx = c.esi + 0x10u;  // 0069082C lea edx, [esi+0x10]
    Push(c, c.eax);  // 0069082F push eax
    Push(c, c.ecx);  // 00690830 push ecx
    Push(c, c.ecx);  // 00690831 push ecx
    c.ecx = c.esp;  // 00690832 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00690834 mov [esp+0x10], esp
    Push(c, c.edx);  // 00690838 push edx
    CallAt(c, 0x0011D5E0, 0x0069083E);  // 00690839 call 0x0011D5E0
    Push(c, c.ecx);  // 0069083E push ecx
    c.ecx = R32(c.esi + 0xCu);  // 0069083F mov ecx, [esi+0x0C]
    c.eax = c.esp;  // 00690842 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00690844 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00690848 mov [eax], ecx
    c.edx = R32(c.esi + 0x8u);  // 0069084A mov edx, [esi+0x08]
    Push(c, c.ecx);  // 0069084D push ecx
    c.eax = c.esp;  // 0069084E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00690850 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00690854 mov [eax], edx
    CallAt(c, R32(c.esi + 0x4u), 0x00690859);  // 00690856 call [esi+0x04]
    c.esp = c.esp + 0x14u;  // 00690859 add esp, 0x14
    c.esi = Pop(c);  // 0069085C pop esi
    c.ecx = Pop(c);  // 0069085D pop ecx
    return Ret(c);  // 0069085E ret
}

// AeThreadFunctor5_ent_ent_str_anim_str_TROINA_Ctor (00690860): calls ; sets the level object's byte +0x14; in an SEH frame, its script strings released (ret 0x18)
void AeThreadFunctor5_ent_ent_str_anim_str_TROINA_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00690860 push 0xFFFFFFFF
    Push(c, 0x35B503u);  // 00690862 push 0x35B503
    c.eax = R32(c.fs_base);  // 00690867 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069086D push eax
    W32(c.fs_base, c.esp);  // 0069086E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00690875 push ecx
    Push(c, c.esi);  // 00690876 push esi
    c.esi = c.ecx;  // 00690877 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00690879 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0069087D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00690881 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 00690885 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 00690888 mov eax, [esp+0x20]
    W32(c.esi, 0x8134F0u);  // 0069088C mov dword ptr [esi], 0x8134F0
    c.edx = R32(c.ecx);  // 00690892 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 00690894 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 00690897 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 00690899 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 0069089D mov [esi+0x0C], ecx
    Push(c, c.edx);  // 006908A0 push edx
    c.ecx = c.esi + 0x10u;  // 006908A1 lea ecx, [esi+0x10]
    W32(c.esp + 0x14u, 0x0u);  // 006908A4 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x006908B1);  // 006908AC call 0x0011D5E0
    c.eax = R32(c.esp + 0x28u);  // 006908B1 mov eax, [esp+0x28]
    c.ecx = R32(c.eax);  // 006908B5 mov ecx, [eax]
    c.edx = R32(c.esp + 0x2Cu);  // 006908B7 mov edx, [esp+0x2C]
    W32(c.esi + 0x14u, c.ecx);  // 006908BB mov [esi+0x14], ecx
    Push(c, c.edx);  // 006908BE push edx
    c.ecx = c.esi + 0x18u;  // 006908BF lea ecx, [esi+0x18]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 006908C2 mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D5E0, 0x006908CC);  // 006908C7 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 006908CC mov ecx, [esp+0x08]
    c.eax = c.esi;  // 006908D0 mov eax, esi
    c.esi = Pop(c);  // 006908D2 pop esi
    W32(c.fs_base, c.ecx);  // 006908D3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006908DA add esp, 0x10
    return Ret(c, 0x18);  // 006908DD ret 0x18
}

// AeThreadFunctor5_ent_ent_str_anim_str_TROINA_Invoke (006908E0): calls a call through [esi+0x04]; in an SEH frame, its script strings released
void AeThreadFunctor5_ent_ent_str_anim_str_TROINA_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006908E0 push 0xFFFFFFFF
    Push(c, 0x358998u);  // 006908E2 push 0x358998
    c.eax = R32(c.fs_base);  // 006908E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006908ED push eax
    W32(c.fs_base, c.esp);  // 006908EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006908F5 sub esp, 0x08
    Push(c, c.esi);  // 006908F8 push esi
    c.esi = c.ecx;  // 006908F9 mov esi, ecx
    Push(c, c.ecx);  // 006908FB push ecx
    c.eax = c.esi + 0x18u;  // 006908FC lea eax, [esi+0x18]
    c.ecx = c.esp;  // 006908FF mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00690901 mov [esp+0x08], esp
    Push(c, c.eax);  // 00690905 push eax
    CallAt(c, 0x0011D5E0, 0x0069090B);  // 00690906 call 0x0011D5E0
    c.ecx = R32(c.esi + 0x14u);  // 0069090B mov ecx, [esi+0x14]
    Push(c, c.ecx);  // 0069090E push ecx
    Push(c, c.ecx);  // 0069090F push ecx
    c.edx = c.esi + 0x10u;  // 00690910 lea edx, [esi+0x10]
    c.ecx = c.esp;  // 00690913 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00690915 mov [esp+0x14], esp
    Push(c, c.edx);  // 00690919 push edx
    W32(c.esp + 0x24u, 0x0u);  // 0069091A mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5E0, 0x00690927);  // 00690922 call 0x0011D5E0
    Push(c, c.ecx);  // 00690927 push ecx
    c.ecx = R32(c.esi + 0xCu);  // 00690928 mov ecx, [esi+0x0C]
    c.eax = c.esp;  // 0069092B mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0069092D mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00690931 mov [eax], ecx
    c.edx = R32(c.esi + 0x8u);  // 00690933 mov edx, [esi+0x08]
    Push(c, c.ecx);  // 00690936 push ecx
    c.eax = c.esp;  // 00690937 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00690939 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0069093D mov [eax], edx
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0069093F mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x0069094A);  // 00690947 call [esi+0x04]
    c.ecx = R32(c.esp + 0x20u);  // 0069094A mov ecx, [esp+0x20]
    c.esp = c.esp + 0x14u;  // 0069094E add esp, 0x14
    W32(c.fs_base, c.ecx);  // 00690951 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00690958 pop esi
    c.esp = c.esp + 0x14u;  // 00690959 add esp, 0x14
    return Ret(c);  // 0069095C ret
}

// AeThreadFunctor5_ent_str_str_str_i_TROINA_Ctor (00690960): calls ; sets the level object's byte +0x14; in an SEH frame, its script strings released (ret 0x18)
void AeThreadFunctor5_ent_str_str_str_i_TROINA_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00690960 push 0xFFFFFFFF
    Push(c, 0x35B52Eu);  // 00690962 push 0x35B52E
    c.eax = R32(c.fs_base);  // 00690967 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069096D push eax
    W32(c.fs_base, c.esp);  // 0069096E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00690975 push ecx
    Push(c, c.esi);  // 00690976 push esi
    c.esi = c.ecx;  // 00690977 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00690979 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0069097D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00690981 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 00690985 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 00690988 mov eax, [esp+0x20]
    W32(c.esi, 0x8134FCu);  // 0069098C mov dword ptr [esi], 0x8134FC
    c.edx = R32(c.ecx);  // 00690992 mov edx, [ecx]
    Push(c, c.eax);  // 00690994 push eax
    c.ecx = c.esi + 0xCu;  // 00690995 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 00690998 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 006909A0 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x006909A8);  // 006909A3 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 006909A8 mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 006909AC push ecx
    c.ecx = c.esi + 0x10u;  // 006909AD lea ecx, [esi+0x10]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 006909B0 mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D5E0, 0x006909BA);  // 006909B5 call 0x0011D5E0
    c.edx = R32(c.esp + 0x28u);  // 006909BA mov edx, [esp+0x28]
    Push(c, c.edx);  // 006909BE push edx
    c.ecx = c.esi + 0x14u;  // 006909BF lea ecx, [esi+0x14]
    W8(c.esp + 0x14u, uint8_t(0x2u));  // 006909C2 mov byte ptr [esp+0x14], 0x02
    CallAt(c, 0x0011D5E0, 0x006909CC);  // 006909C7 call 0x0011D5E0
    c.eax = R32(c.esp + 0x2Cu);  // 006909CC mov eax, [esp+0x2C]
    c.ecx = R32(c.eax);  // 006909D0 mov ecx, [eax]
    W32(c.esi + 0x18u, c.ecx);  // 006909D2 mov [esi+0x18], ecx
    c.ecx = R32(c.esp + 0x8u);  // 006909D5 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 006909D9 mov eax, esi
    c.esi = Pop(c);  // 006909DB pop esi
    W32(c.fs_base, c.ecx);  // 006909DC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006909E3 add esp, 0x10
    return Ret(c, 0x18);  // 006909E6 ret 0x18
}

// AeThreadFunctor5_ent_str_str_str_i_TROINA_Invoke (006909F0): calls a call through [esi+0x04]; sets the level object's byte +0x2C; in an SEH frame, its script strings released
void AeThreadFunctor5_ent_str_str_str_i_TROINA_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006909F0 push 0xFFFFFFFF
    Push(c, 0x3589C0u);  // 006909F2 push 0x3589C0
    c.eax = R32(c.fs_base);  // 006909F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006909FD push eax
    W32(c.fs_base, c.esp);  // 006909FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00690A05 sub esp, 0x0C
    Push(c, c.esi);  // 00690A08 push esi
    c.esi = c.ecx;  // 00690A09 mov esi, ecx
    c.eax = R32(c.esi + 0x18u);  // 00690A0B mov eax, [esi+0x18]
    Push(c, c.eax);  // 00690A0E push eax
    Push(c, c.ecx);  // 00690A0F push ecx
    c.edx = c.esi + 0x14u;  // 00690A10 lea edx, [esi+0x14]
    c.ecx = c.esp;  // 00690A13 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00690A15 mov [esp+0x0C], esp
    Push(c, c.edx);  // 00690A19 push edx
    CallAt(c, 0x0011D5E0, 0x00690A1F);  // 00690A1A call 0x0011D5E0
    Push(c, c.ecx);  // 00690A1F push ecx
    c.eax = c.esi + 0x10u;  // 00690A20 lea eax, [esi+0x10]
    c.ecx = c.esp;  // 00690A23 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00690A25 mov [esp+0x14], esp
    Push(c, c.eax);  // 00690A29 push eax
    W32(c.esp + 0x28u, 0x0u);  // 00690A2A mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D5E0, 0x00690A37);  // 00690A32 call 0x0011D5E0
    Push(c, c.ecx);  // 00690A37 push ecx
    c.edx = c.esi + 0xCu;  // 00690A38 lea edx, [esi+0x0C]
    c.ecx = c.esp;  // 00690A3B mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00690A3D mov [esp+0x1C], esp
    Push(c, c.edx);  // 00690A41 push edx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 00690A42 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D5E0, 0x00690A4C);  // 00690A47 call 0x0011D5E0
    Push(c, c.ecx);  // 00690A4C push ecx
    c.ecx = R32(c.esi + 0x8u);  // 00690A4D mov ecx, [esi+0x08]
    c.eax = c.esp;  // 00690A50 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00690A52 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00690A56 mov [eax], ecx
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00690A58 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x00690A63);  // 00690A60 call [esi+0x04]
    c.ecx = R32(c.esp + 0x24u);  // 00690A63 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x14u;  // 00690A67 add esp, 0x14
    W32(c.fs_base, c.ecx);  // 00690A6A mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00690A71 pop esi
    c.esp = c.esp + 0x18u;  // 00690A72 add esp, 0x18
    return Ret(c);  // 00690A75 ret
}

// AeThreadFunctor4_ent_anim_b_vec_Invoke_TROINA (00690A80): calls a call through [ecx+0x04]
void AeThreadFunctor4_ent_anim_b_vec_Invoke_TROINA(X86Context& c) {
    Push(c, c.esi);  // 00690A80 push esi
    c.esp = c.esp - 0xCu;  // 00690A81 sub esp, 0x0C
    c.eax = c.ecx + 0x14u;  // 00690A84 lea eax, [ecx+0x14]
    c.esi = R32(c.eax);  // 00690A87 mov esi, [eax]
    c.edx = c.esp;  // 00690A89 mov edx, esp
    W32(c.edx, c.esi);  // 00690A8B mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 00690A8D mov esi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00690A90 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.esi);  // 00690A93 mov [edx+0x04], esi
    W32(c.edx + 0x8u, c.eax);  // 00690A96 mov [edx+0x08], eax
    c.eax = R32(c.ecx + 0xCu);  // 00690A99 mov eax, [ecx+0x0C]
    c.edx = 0u;  // 00690A9C xor edx, edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x10u)));  // 00690A9E mov dl, byte ptr [ecx+0x10]
    Push(c, c.edx);  // 00690AA1 push edx
    c.edx = R32(c.ecx + 0x8u);  // 00690AA2 mov edx, [ecx+0x08]
    Push(c, c.eax);  // 00690AA5 push eax
    Push(c, c.ecx);  // 00690AA6 push ecx
    c.eax = c.esp;  // 00690AA7 mov eax, esp
    W32(c.eax, c.edx);  // 00690AA9 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x00690AAE);  // 00690AAB call [ecx+0x04]
    c.esp = c.esp + 0x18u;  // 00690AAE add esp, 0x18
    c.esi = Pop(c);  // 00690AB1 pop esi
    return Ret(c);  // 00690AB2 ret
}

// AeThreadFunctor5_ent_ent_ent_f_str_TROINA_Ctor (00690AC0): only script string and memory bookkeeping: ScriptString_Copy; in an SEH frame, its script strings released (ret 0x18)
void AeThreadFunctor5_ent_ent_ent_f_str_TROINA_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00690AC0 push 0xFFFFFFFF
    Push(c, 0x35B548u);  // 00690AC2 push 0x35B548
    c.eax = R32(c.fs_base);  // 00690AC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00690ACD push eax
    W32(c.fs_base, c.esp);  // 00690ACE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00690AD5 push ecx
    Push(c, c.esi);  // 00690AD6 push esi
    c.esi = c.ecx;  // 00690AD7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00690AD9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 00690ADD mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00690AE1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 00690AE5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 00690AE8 mov eax, [esp+0x20]
    W32(c.esi, 0x813514u);  // 00690AEC mov dword ptr [esi], 0x813514
    c.edx = R32(c.ecx);  // 00690AF2 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 00690AF4 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 00690AF7 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 00690AF9 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 00690AFD mov [esi+0x0C], ecx
    c.eax = R32(c.edx);  // 00690B00 mov eax, [edx]
    c.ecx = R32(c.esp + 0x28u);  // 00690B02 mov ecx, [esp+0x28]
    W32(c.esi + 0x10u, c.eax);  // 00690B06 mov [esi+0x10], eax
    c.edx = R32(c.ecx);  // 00690B09 mov edx, [ecx]
    c.eax = R32(c.esp + 0x2Cu);  // 00690B0B mov eax, [esp+0x2C]
    Push(c, c.eax);  // 00690B0F push eax
    c.ecx = c.esi + 0x18u;  // 00690B10 lea ecx, [esi+0x18]
    W32(c.esp + 0x14u, 0x0u);  // 00690B13 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x14u, c.edx);  // 00690B1B mov [esi+0x14], edx
    CallAt(c, 0x0011D5E0, 0x00690B23);  // 00690B1E call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 00690B23 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 00690B27 mov eax, esi
    c.esi = Pop(c);  // 00690B29 pop esi
    W32(c.fs_base, c.ecx);  // 00690B2A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00690B31 add esp, 0x10
    return Ret(c, 0x18);  // 00690B34 ret 0x18
}

// AeThreadFunctor5_ent_ent_ent_f_str_Invoke_TROINA (00690B40): calls a call through [esi+0x04]
void AeThreadFunctor5_ent_ent_ent_f_str_Invoke_TROINA(X86Context& c) {
    Push(c, c.ecx);  // 00690B40 push ecx
    Push(c, c.esi);  // 00690B41 push esi
    c.esi = c.ecx;  // 00690B42 mov esi, ecx
    Push(c, c.ecx);  // 00690B44 push ecx
    c.eax = c.esi + 0x18u;  // 00690B45 lea eax, [esi+0x18]
    c.ecx = c.esp;  // 00690B48 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00690B4A mov [esp+0x08], esp
    Push(c, c.eax);  // 00690B4E push eax
    CallAt(c, 0x0011D5E0, 0x00690B54);  // 00690B4F call 0x0011D5E0
    c.ecx = R32(c.esi + 0x14u);  // 00690B54 mov ecx, [esi+0x14]
    c.edx = R32(c.esi + 0x10u);  // 00690B57 mov edx, [esi+0x10]
    Push(c, c.ecx);  // 00690B5A push ecx
    Push(c, c.ecx);  // 00690B5B push ecx
    c.eax = c.esp;  // 00690B5C mov eax, esp
    W32(c.eax, c.edx);  // 00690B5E mov [eax], edx
    W32(c.esp + 0x10u, c.esp);  // 00690B60 mov [esp+0x10], esp
    Push(c, c.ecx);  // 00690B64 push ecx
    c.ecx = R32(c.esi + 0xCu);  // 00690B65 mov ecx, [esi+0x0C]
    c.eax = c.esp;  // 00690B68 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00690B6A mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00690B6E mov [eax], ecx
    c.edx = R32(c.esi + 0x8u);  // 00690B70 mov edx, [esi+0x08]
    Push(c, c.ecx);  // 00690B73 push ecx
    c.eax = c.esp;  // 00690B74 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00690B76 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00690B7A mov [eax], edx
    CallAt(c, R32(c.esi + 0x4u), 0x00690B7F);  // 00690B7C call [esi+0x04]
    c.esp = c.esp + 0x14u;  // 00690B7F add esp, 0x14
    c.esi = Pop(c);  // 00690B82 pop esi
    c.ecx = Pop(c);  // 00690B83 pop ecx
    return Ret(c);  // 00690B84 ret
}

// Scr_StartThread_ent_f_b_b_TROINA (00690C20): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread
void Scr_StartThread_ent_f_b_b_TROINA(X86Context& c) {
    Push(c, 0x14u);  // 00690C20 push 0x14
    CallAt(c, R32(0x922928u), 0x00690C28);  // 00690C22 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 00690C28 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 00690C2C add esp, 0x04
    if (c.eax != 0) {  // 00690C31 jz 0x00690C60
        c.edx = R32(c.esp + 0x14u);  // 00690C33 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 00690C37 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 00690C3A mov edx, [esp+0x1C]
        W32(c.eax, 0x8134D8u);  // 00690C3E mov dword ptr [eax], 0x8134D8
        W32(c.eax + 0x8u, c.ecx);  // 00690C44 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 00690C47 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 00690C49 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 00690C4C mov edx, [esp+0x20]
        SetLow8(c.edx, uint32_t(R8(c.edx)));  // 00690C50 mov dl, byte ptr [edx]
        W8(c.eax + 0x10u, uint8_t((c.edx & 0xFF)));  // 00690C52 mov byte ptr [eax+0x10], dl
        c.edx = R32(c.esp + 0x24u);  // 00690C55 mov edx, [esp+0x24]
        SetLow8(c.edx, uint32_t(R8(c.edx)));  // 00690C59 mov dl, byte ptr [edx]
        W8(c.eax + 0x11u, uint8_t((c.edx & 0xFF)));  // 00690C5B mov byte ptr [eax+0x11], dl
        goto loc_00690C62;  // 00690C5E jmp 0x00690C62
    }
    c.eax = 0u;  // 00690C60 xor eax, eax
loc_00690C62:
    c.edx = R32(c.esp + 0x4u);  // 00690C62 mov edx, [esp+0x04]
    Push(c, c.edx);  // 00690C66 push edx
    c.edx = R32(c.esp + 0xCu);  // 00690C67 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 00690C6B push eax
    c.eax = R32(c.esp + 0x18u);  // 00690C6C mov eax, [esp+0x18]
    Push(c, c.ecx);  // 00690C70 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 00690C71 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 00690C75 push eax
    Push(c, c.ecx);  // 00690C76 push ecx
    Push(c, c.edx);  // 00690C77 push edx
    CallAt(c, R32(0x92216Cu), 0x00690C7E);  // 00690C78 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00690C7E add esp, 0x18
    return Ret(c);  // 00690C81 ret
}

// Scr_StartThread_ent_anim_b_vec_TROINA (00690E40): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread
void Scr_StartThread_ent_anim_b_vec_TROINA(X86Context& c) {
    Push(c, 0x20u);  // 00690E40 push 0x20
    CallAt(c, R32(0x922928u), 0x00690E48);  // 00690E42 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 00690E48 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 00690E4C add esp, 0x04
    if (c.eax != 0) {  // 00690E51 jz 0x00690E92
        c.edx = R32(c.esp + 0x14u);  // 00690E53 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 00690E57 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 00690E5A mov edx, [esp+0x1C]
        W32(c.eax, 0x813508u);  // 00690E5E mov dword ptr [eax], 0x813508
        W32(c.eax + 0x8u, c.ecx);  // 00690E64 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 00690E67 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 00690E69 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 00690E6C mov edx, [esp+0x20]
        SetLow8(c.edx, uint32_t(R8(c.edx)));  // 00690E70 mov dl, byte ptr [edx]
        Push(c, c.esi);  // 00690E72 push esi
        c.esi = R32(c.esp + 0x28u);  // 00690E73 mov esi, [esp+0x28]
        W8(c.eax + 0x10u, uint8_t((c.edx & 0xFF)));  // 00690E77 mov byte ptr [eax+0x10], dl
        Push(c, c.edi);  // 00690E7A push edi
        c.edi = R32(c.esi);  // 00690E7B mov edi, [esi]
        c.edx = c.eax + 0x14u;  // 00690E7D lea edx, [eax+0x14]
        W32(c.edx, c.edi);  // 00690E80 mov [edx], edi
        c.edi = R32(c.esi + 0x4u);  // 00690E82 mov edi, [esi+0x04]
        W32(c.edx + 0x4u, c.edi);  // 00690E85 mov [edx+0x04], edi
        c.esi = R32(c.esi + 0x8u);  // 00690E88 mov esi, [esi+0x08]
        c.edi = Pop(c);  // 00690E8B pop edi
        W32(c.edx + 0x8u, c.esi);  // 00690E8C mov [edx+0x08], esi
        c.esi = Pop(c);  // 00690E8F pop esi
        goto loc_00690E94;  // 00690E90 jmp 0x00690E94
    }
    c.eax = 0u;  // 00690E92 xor eax, eax
loc_00690E94:
    c.edx = R32(c.esp + 0x4u);  // 00690E94 mov edx, [esp+0x04]
    Push(c, c.edx);  // 00690E98 push edx
    c.edx = R32(c.esp + 0xCu);  // 00690E99 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 00690E9D push eax
    c.eax = R32(c.esp + 0x18u);  // 00690E9E mov eax, [esp+0x18]
    Push(c, c.ecx);  // 00690EA2 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 00690EA3 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 00690EA7 push eax
    Push(c, c.ecx);  // 00690EA8 push ecx
    Push(c, c.edx);  // 00690EA9 push edx
    CallAt(c, R32(0x92216Cu), 0x00690EB0);  // 00690EAA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00690EB0 add esp, 0x18
    return Ret(c);  // 00690EB3 ret
}

// AeThreadFunctor5_ent_ent_str_anim_str_TROINA_Dtor (00691010): only script string and memory bookkeeping: ScriptString_Release; in an SEH frame, its script strings released
void AeThreadFunctor5_ent_ent_str_anim_str_TROINA_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00691010 push 0xFFFFFFFF
    Push(c, 0x35B503u);  // 00691012 push 0x35B503
    c.eax = R32(c.fs_base);  // 00691017 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069101D push eax
    W32(c.fs_base, c.esp);  // 0069101E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00691025 push ecx
    Push(c, c.esi);  // 00691026 push esi
    c.esi = c.ecx;  // 00691027 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00691029 mov [esp+0x04], esi
    c.ecx = c.esi + 0x18u;  // 0069102D lea ecx, [esi+0x18]
    W32(c.esp + 0x10u, 0x1u);  // 00691030 mov dword ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x0069103D);  // 00691038 call 0x0011D640
    c.ecx = c.esi + 0x10u;  // 0069103D lea ecx, [esi+0x10]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 00691040 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0069104A);  // 00691045 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0069104A mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0069104E mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 00691054 pop esi
    W32(c.fs_base, c.ecx);  // 00691055 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0069105C add esp, 0x10
    return Ret(c);  // 0069105F ret
}

// AeThreadFunctor5_ent_str_str_str_i_TROINA_Dtor (00691080): calls ; sets the level object's byte +0x10; in an SEH frame, its script strings released
void AeThreadFunctor5_ent_str_str_str_i_TROINA_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00691080 push 0xFFFFFFFF
    Push(c, 0x35B52Eu);  // 00691082 push 0x35B52E
    c.eax = R32(c.fs_base);  // 00691087 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069108D push eax
    W32(c.fs_base, c.esp);  // 0069108E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00691095 push ecx
    Push(c, c.esi);  // 00691096 push esi
    c.esi = c.ecx;  // 00691097 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00691099 mov [esp+0x04], esi
    c.ecx = c.esi + 0x14u;  // 0069109D lea ecx, [esi+0x14]
    W32(c.esp + 0x10u, 0x2u);  // 006910A0 mov dword ptr [esp+0x10], 0x02
    CallAt(c, 0x0011D640, 0x006910AD);  // 006910A8 call 0x0011D640
    c.ecx = c.esi + 0x10u;  // 006910AD lea ecx, [esi+0x10]
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 006910B0 mov byte ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x006910BA);  // 006910B5 call 0x0011D640
    c.ecx = c.esi + 0xCu;  // 006910BA lea ecx, [esi+0x0C]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 006910BD mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x006910C7);  // 006910C2 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 006910C7 mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 006910CB mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 006910D1 pop esi
    W32(c.fs_base, c.ecx);  // 006910D2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006910D9 add esp, 0x10
    return Ret(c);  // 006910DC ret
}

// BroLvl_troina_Level_Ctor (00691F10): calls util_wad_Level_Ctor_PROLOGUE
void BroLvl_troina_Level_Ctor(X86Context& c) {
    Push(c, c.esi);  // 00691F10 push esi
    c.esi = c.ecx;  // 00691F11 mov esi, ecx
    CallAt(c, 0x00465BD0, 0x00691F18);  // 00691F13 call 0x00465BD0
    W32(c.esi, 0x815830u);  // 00691F18 mov dword ptr [esi], 0x815830
    c.eax = 0u;  // 00691F1E xor eax, eax
    W32(c.esi + 0x840u, c.eax);  // 00691F20 mov [esi+0x840], eax
    c.ecx = R32(0x922EC0u);  // 00691F26 mov ecx, [0x00922EC0]
    W32(c.esi + 0x844u, c.ecx);  // 00691F2C mov [esi+0x844], ecx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00691F32 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x848u, uint8_t((c.edx & 0xFF)));  // 00691F38 mov byte ptr [esi+0x848], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00691F3E mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x849u, uint8_t((c.ecx & 0xFF)));  // 00691F44 mov byte ptr [esi+0x849], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00691F4A mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x84Au, uint8_t((c.edx & 0xFF)));  // 00691F50 mov byte ptr [esi+0x84A], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00691F56 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x850u, uint8_t((c.ecx & 0xFF)));  // 00691F5C mov byte ptr [esi+0x850], cl
    W32(c.esi + 0x854u, c.eax);  // 00691F62 mov [esi+0x854], eax
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00691F68 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x858u, uint8_t((c.edx & 0xFF)));  // 00691F6E mov byte ptr [esi+0x858], dl
    c.ecx = R32(0x922EC0u);  // 00691F74 mov ecx, [0x00922EC0]
    W32(c.esi + 0x85Cu, c.ecx);  // 00691F7A mov [esi+0x85C], ecx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00691F80 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x860u, uint8_t((c.edx & 0xFF)));  // 00691F86 mov byte ptr [esi+0x860], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00691F8C mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x861u, uint8_t((c.ecx & 0xFF)));  // 00691F92 mov byte ptr [esi+0x861], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00691F98 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x862u, uint8_t((c.edx & 0xFF)));  // 00691F9E mov byte ptr [esi+0x862], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00691FA4 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x863u, uint8_t((c.ecx & 0xFF)));  // 00691FAA mov byte ptr [esi+0x863], cl
    c.edx = R32(0x922EC0u);  // 00691FB0 mov edx, [0x00922EC0]
    W32(c.esi + 0x864u, c.edx);  // 00691FB6 mov [esi+0x864], edx
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00691FBC mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x868u, uint8_t((c.ecx & 0xFF)));  // 00691FC2 mov byte ptr [esi+0x868], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00691FC8 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x869u, uint8_t((c.edx & 0xFF)));  // 00691FCE mov byte ptr [esi+0x869], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00691FD4 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x86Au, uint8_t((c.ecx & 0xFF)));  // 00691FDA mov byte ptr [esi+0x86A], cl
    W32(c.esi + 0x86Cu, c.eax);  // 00691FE0 mov [esi+0x86C], eax
    c.edx = R32(0x922EC0u);  // 00691FE6 mov edx, [0x00922EC0]
    W32(c.esi + 0x870u, c.edx);  // 00691FEC mov [esi+0x870], edx
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00691FF2 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x874u, uint8_t((c.ecx & 0xFF)));  // 00691FF8 mov byte ptr [esi+0x874], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00691FFE mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x875u, uint8_t((c.edx & 0xFF)));  // 00692004 mov byte ptr [esi+0x875], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0069200A mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x876u, uint8_t((c.ecx & 0xFF)));  // 00692010 mov byte ptr [esi+0x876], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00692016 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x87Cu, uint8_t((c.edx & 0xFF)));  // 0069201C mov byte ptr [esi+0x87C], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00692022 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x87Du, uint8_t((c.ecx & 0xFF)));  // 00692028 mov byte ptr [esi+0x87D], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0069202E mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x87Eu, uint8_t((c.edx & 0xFF)));  // 00692034 mov byte ptr [esi+0x87E], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0069203A mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x87Fu, uint8_t((c.ecx & 0xFF)));  // 00692040 mov byte ptr [esi+0x87F], cl
    W32(c.esi + 0x880u, c.eax);  // 00692046 mov [esi+0x880], eax
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0069204C mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x884u, uint8_t((c.edx & 0xFF)));  // 00692052 mov byte ptr [esi+0x884], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00692058 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x885u, uint8_t((c.ecx & 0xFF)));  // 0069205E mov byte ptr [esi+0x885], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00692064 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x886u, uint8_t((c.edx & 0xFF)));  // 0069206A mov byte ptr [esi+0x886], dl
    W32(c.esi + 0x888u, c.eax);  // 00692070 mov [esi+0x888], eax
    c.ecx = R32(0x922EC0u);  // 00692076 mov ecx, [0x00922EC0]
    W32(c.esi + 0x890u, c.ecx);  // 0069207C mov [esi+0x890], ecx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00692082 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x894u, uint8_t((c.edx & 0xFF)));  // 00692088 mov byte ptr [esi+0x894], dl
    W32(c.esi + 0x898u, c.eax);  // 0069208E mov [esi+0x898], eax
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00692094 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x89Cu, uint8_t((c.ecx & 0xFF)));  // 0069209A mov byte ptr [esi+0x89C], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 006920A0 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x89Du, uint8_t((c.edx & 0xFF)));  // 006920A6 mov byte ptr [esi+0x89D], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 006920AC mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x89Eu, uint8_t((c.ecx & 0xFF)));  // 006920B2 mov byte ptr [esi+0x89E], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 006920B8 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x89Fu, uint8_t((c.edx & 0xFF)));  // 006920BE mov byte ptr [esi+0x89F], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 006920C4 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8A4u, uint8_t((c.ecx & 0xFF)));  // 006920CA mov byte ptr [esi+0x8A4], cl
    W32(c.esi + 0x8A8u, c.eax);  // 006920D0 mov [esi+0x8A8], eax
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 006920D6 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8B0u, uint8_t((c.edx & 0xFF)));  // 006920DC mov byte ptr [esi+0x8B0], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 006920E2 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8B1u, uint8_t((c.ecx & 0xFF)));  // 006920E8 mov byte ptr [esi+0x8B1], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 006920EE mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8B2u, uint8_t((c.edx & 0xFF)));  // 006920F4 mov byte ptr [esi+0x8B2], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 006920FA mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8B3u, uint8_t((c.ecx & 0xFF)));  // 00692100 mov byte ptr [esi+0x8B3], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00692106 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8B4u, uint8_t((c.edx & 0xFF)));  // 0069210C mov byte ptr [esi+0x8B4], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00692112 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8B5u, uint8_t((c.ecx & 0xFF)));  // 00692118 mov byte ptr [esi+0x8B5], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0069211E mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8B6u, uint8_t((c.edx & 0xFF)));  // 00692124 mov byte ptr [esi+0x8B6], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0069212A mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8B7u, uint8_t((c.ecx & 0xFF)));  // 00692130 mov byte ptr [esi+0x8B7], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00692136 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8B8u, uint8_t((c.edx & 0xFF)));  // 0069213C mov byte ptr [esi+0x8B8], dl
    W32(c.esi + 0x8BCu, c.eax);  // 00692142 mov [esi+0x8BC], eax
    c.ecx = R32(0x922EC0u);  // 00692148 mov ecx, [0x00922EC0]
    W32(c.esi + 0x8C0u, c.ecx);  // 0069214E mov [esi+0x8C0], ecx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00692154 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8C4u, uint8_t((c.edx & 0xFF)));  // 0069215A mov byte ptr [esi+0x8C4], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00692160 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8C5u, uint8_t((c.ecx & 0xFF)));  // 00692166 mov byte ptr [esi+0x8C5], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0069216C mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8CCu, uint8_t((c.edx & 0xFF)));  // 00692172 mov byte ptr [esi+0x8CC], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00692178 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8CDu, uint8_t((c.ecx & 0xFF)));  // 0069217E mov byte ptr [esi+0x8CD], cl
    W32(c.esi + 0x8D0u, c.eax);  // 00692184 mov [esi+0x8D0], eax
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0069218A mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8D8u, uint8_t((c.edx & 0xFF)));  // 00692190 mov byte ptr [esi+0x8D8], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00692196 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8D9u, uint8_t((c.ecx & 0xFF)));  // 0069219C mov byte ptr [esi+0x8D9], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 006921A2 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8DAu, uint8_t((c.edx & 0xFF)));  // 006921A8 mov byte ptr [esi+0x8DA], dl
    W32(c.esi + 0x8DCu, c.eax);  // 006921AE mov [esi+0x8DC], eax
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 006921B4 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8E0u, uint8_t((c.ecx & 0xFF)));  // 006921BA mov byte ptr [esi+0x8E0], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 006921C0 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8E1u, uint8_t((c.edx & 0xFF)));  // 006921C6 mov byte ptr [esi+0x8E1], dl
    W32(c.esi + 0x8E8u, c.eax);  // 006921CC mov [esi+0x8E8], eax
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 006921D2 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8F0u, uint8_t((c.ecx & 0xFF)));  // 006921D8 mov byte ptr [esi+0x8F0], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 006921DE mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8F1u, uint8_t((c.edx & 0xFF)));  // 006921E4 mov byte ptr [esi+0x8F1], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 006921EA mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8F8u, uint8_t((c.ecx & 0xFF)));  // 006921F0 mov byte ptr [esi+0x8F8], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 006921F6 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8F9u, uint8_t((c.edx & 0xFF)));  // 006921FC mov byte ptr [esi+0x8F9], dl
    W32(c.esi + 0x8FCu, c.eax);  // 00692202 mov [esi+0x8FC], eax
    W32(c.esi + 0x900u, c.eax);  // 00692208 mov [esi+0x900], eax
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0069220E mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x904u, uint8_t((c.ecx & 0xFF)));  // 00692214 mov byte ptr [esi+0x904], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0069221A mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x905u, uint8_t((c.edx & 0xFF)));  // 00692220 mov byte ptr [esi+0x905], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00692226 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x906u, uint8_t((c.ecx & 0xFF)));  // 0069222C mov byte ptr [esi+0x906], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00692232 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x907u, uint8_t((c.edx & 0xFF)));  // 00692238 mov byte ptr [esi+0x907], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0069223E mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x908u, uint8_t((c.ecx & 0xFF)));  // 00692244 mov byte ptr [esi+0x908], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0069224A mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x909u, uint8_t((c.edx & 0xFF)));  // 00692250 mov byte ptr [esi+0x909], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00692256 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x910u, uint8_t((c.ecx & 0xFF)));  // 0069225C mov byte ptr [esi+0x910], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00692262 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x911u, uint8_t((c.edx & 0xFF)));  // 00692268 mov byte ptr [esi+0x911], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0069226E mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x912u, uint8_t((c.ecx & 0xFF)));  // 00692274 mov byte ptr [esi+0x912], cl
    W32(c.esi + 0x918u, c.eax);  // 0069227A mov [esi+0x918], eax
    c.edx = R32(0x922EC0u);  // 00692280 mov edx, [0x00922EC0]
    W32(c.esi + 0x91Cu, c.edx);  // 00692286 mov [esi+0x91C], edx
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0069228C mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x924u, uint8_t((c.ecx & 0xFF)));  // 00692292 mov byte ptr [esi+0x924], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00692298 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x925u, uint8_t((c.edx & 0xFF)));  // 0069229E mov byte ptr [esi+0x925], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 006922A4 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x926u, uint8_t((c.ecx & 0xFF)));  // 006922AA mov byte ptr [esi+0x926], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 006922B0 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x927u, uint8_t((c.edx & 0xFF)));  // 006922B6 mov byte ptr [esi+0x927], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 006922BC mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x928u, uint8_t((c.ecx & 0xFF)));  // 006922C2 mov byte ptr [esi+0x928], cl
    c.edx = R32(0x922EC0u);  // 006922C8 mov edx, [0x00922EC0]
    W32(c.esi + 0x92Cu, c.edx);  // 006922CE mov [esi+0x92C], edx
    W32(c.esi + 0x930u, c.eax);  // 006922D4 mov [esi+0x930], eax
    W32(c.esi + 0x934u, c.eax);  // 006922DA mov [esi+0x934], eax
    W32(c.esi + 0x938u, c.eax);  // 006922E0 mov [esi+0x938], eax
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 006922E6 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x93Cu, uint8_t((c.ecx & 0xFF)));  // 006922EC mov byte ptr [esi+0x93C], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 006922F2 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x93Du, uint8_t((c.edx & 0xFF)));  // 006922F8 mov byte ptr [esi+0x93D], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 006922FE mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x93Eu, uint8_t((c.ecx & 0xFF)));  // 00692304 mov byte ptr [esi+0x93E], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0069230A mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x93Fu, uint8_t((c.edx & 0xFF)));  // 00692310 mov byte ptr [esi+0x93F], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00692316 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x940u, uint8_t((c.ecx & 0xFF)));  // 0069231C mov byte ptr [esi+0x940], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00692322 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x941u, uint8_t((c.edx & 0xFF)));  // 00692328 mov byte ptr [esi+0x941], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0069232E mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x942u, uint8_t((c.ecx & 0xFF)));  // 00692334 mov byte ptr [esi+0x942], cl
    W32(c.esi + 0x944u, c.eax);  // 0069233A mov [esi+0x944], eax
    c.edx = R32(0x922EC0u);  // 00692340 mov edx, [0x00922EC0]
    W32(c.esi + 0x948u, c.edx);  // 00692346 mov [esi+0x948], edx
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0069234C mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x94Cu, uint8_t((c.ecx & 0xFF)));  // 00692352 mov byte ptr [esi+0x94C], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00692358 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x94Du, uint8_t((c.edx & 0xFF)));  // 0069235E mov byte ptr [esi+0x94D], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00692364 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x94Eu, uint8_t((c.ecx & 0xFF)));  // 0069236A mov byte ptr [esi+0x94E], cl
    W32(c.esi + 0x950u, c.eax);  // 00692370 mov [esi+0x950], eax
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00692376 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x954u, uint8_t((c.edx & 0xFF)));  // 0069237C mov byte ptr [esi+0x954], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00692382 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x955u, uint8_t((c.ecx & 0xFF)));  // 00692388 mov byte ptr [esi+0x955], cl
    c.edx = R32(0x922EC0u);  // 0069238E mov edx, [0x00922EC0]
    W32(c.esi + 0x95Cu, c.edx);  // 00692394 mov [esi+0x95C], edx
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0069239A mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x964u, uint8_t((c.ecx & 0xFF)));  // 006923A0 mov byte ptr [esi+0x964], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 006923A6 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x965u, uint8_t((c.edx & 0xFF)));  // 006923AC mov byte ptr [esi+0x965], dl
    W32(c.esi + 0x968u, c.eax);  // 006923B2 mov [esi+0x968], eax
    c.eax = c.esi;  // 006923B8 mov eax, esi
    c.esi = Pop(c);  // 006923BA pop esi
    return Ret(c);  // 006923BB ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00662250) { decomp::BroLvl_troina_SetupFriendlyWaveActor(ctx); }
DECOMP_FUNC(00662370) { decomp::BroLvl_troina_ClearLevelState(ctx); }
DECOMP_FUNC(006623B0) { decomp::BroLvl_troina_InitZones(ctx); }
DECOMP_FUNC(00662810) { decomp::BroLvl_troina_HouseFires(ctx); }
DECOMP_FUNC(00663D70) { decomp::BroLvl_troina_StartShermansPathB(ctx); }
DECOMP_FUNC(00664360) { decomp::BroLvl_troina_SquadLod2Models(ctx); }
DECOMP_FUNC(006647C0) { decomp::BroLvl_troina_BazookaTrailFx(ctx); }
DECOMP_FUNC(00664840) { decomp::BroLvl_troina_BalconyGerman1(ctx); }
DECOMP_FUNC(006649A0) { decomp::BroLvl_troina_BalconyGerman2(ctx); }
DECOMP_FUNC(00664AC0) { decomp::BroLvl_troina_Notify6F2CF251_Flag8F9(ctx); }
DECOMP_FUNC(00664AF0) { decomp::BroLvl_troina_Notify6F2CF250_Flag8B0(ctx); }
DECOMP_FUNC(00664B20) { decomp::BroLvl_troina_Notify35D5D3DC_Flag848(ctx); }
DECOMP_FUNC(00664B50) { decomp::BroLvl_troina_Notify6F2CF253_Flag8A4(ctx); }
DECOMP_FUNC(00664B80) { decomp::BroLvl_troina_Notify6F2CF252_Flag8F8(ctx); }
DECOMP_FUNC(00664BB0) { decomp::Bro_troina_e2__trig_balcony_german_1(ctx); }
DECOMP_FUNC(00664CB0) { decomp::BroLvl_troina_Event3SquadMg42s(ctx); }
DECOMP_FUNC(006650B0) { decomp::BroLvl_troina_SetMgBurstTimesA(ctx); }
DECOMP_FUNC(00665130) { decomp::BroLvl_troina_SetMgBurstTimesB(ctx); }
DECOMP_FUNC(00665540) { decomp::BroLvl_troina_DestroyGermanRadio(ctx); }
DECOMP_FUNC(006655F0) { decomp::BroLvl_troina_NotifyFEF5FC68(ctx); }
DECOMP_FUNC(006656B0) { decomp::BroLvl_troina_Notify173E5E95_Flag884(ctx); }
DECOMP_FUNC(00665710) { decomp::BroLvl_troina_NotifyE245CED5_Flag89D(ctx); }
DECOMP_FUNC(00665740) { decomp::BroLvl_troina_NotifyE245CED6_Flag8B4(ctx); }
DECOMP_FUNC(00665770) { decomp::BroLvl_troina_Notify173B505B_Flag858(ctx); }
DECOMP_FUNC(006657A0) { decomp::BroLvl_troina_NotifyE245CED7_Flag910(ctx); }
DECOMP_FUNC(006657D0) { decomp::BroLvl_troina_NotifyE245CED0_Flag93C(ctx); }
DECOMP_FUNC(00665800) { decomp::BroLvl_troina_NotifyE245CED1_Flag894(ctx); }
DECOMP_FUNC(00665830) { decomp::BroLvl_troina_NotifyE245CED3_Flag925(ctx); }
DECOMP_FUNC(00665890) { decomp::Bro_troina_e3__ev3_radio_damage(ctx); }
DECOMP_FUNC(00665960) { decomp::BroLvl_troina_NotifyA4B188FE_Flag93E(ctx); }
DECOMP_FUNC(00666FC0) { decomp::BroLvl_troina_Notify65920EAA_Flag909(ctx); }
DECOMP_FUNC(006670B0) { decomp::BroLvl_troina_Notify80A30FB5_Flag904(ctx); }
DECOMP_FUNC(006673A0) { decomp::BroLvl_troina_PlaySoundWithNotify_SQD_HAW_MVT_08_MoveMove(ctx); }
DECOMP_FUNC(00667410) { decomp::BroLvl_troina_NotifyDDE343DE_Flag87F(ctx); }
DECOMP_FUNC(00667440) { decomp::BroLvl_troina_NotifyDDE343DD_Flag906(ctx); }
DECOMP_FUNC(00667470) { decomp::BroLvl_troina_NotifyDDE343DC_Flag94E(ctx); }
DECOMP_FUNC(006674A0) { decomp::BroLvl_troina_NotifyDDE343DB_Flag876(ctx); }
DECOMP_FUNC(006674D0) { decomp::BroLvl_troina_NotifyCF2DF61C_Flag8B2(ctx); }
DECOMP_FUNC(00667500) { decomp::BroLvl_troina_NotifyCB42FB7E_Flag912(ctx); }
DECOMP_FUNC(00667530) { decomp::BroLvl_troina_NotifyCF2DF61F_Flag907(ctx); }
DECOMP_FUNC(00667560) { decomp::BroLvl_troina_NotifyDD60B77B_Flag942(ctx); }
DECOMP_FUNC(00667590) { decomp::BroLvl_troina_Notify8B8A4B93_Flag8F1(ctx); }
DECOMP_FUNC(006675C0) { decomp::BroLvl_troina_Notify82388976_Flag8B3(ctx); }
DECOMP_FUNC(006675F0) { decomp::BroLvl_troina_Notify1FDD6F2A_Flag886(ctx); }
DECOMP_FUNC(00667620) { decomp::BroLvl_troina_NotifyFDEB6703(ctx); }
DECOMP_FUNC(00668210) { decomp::BroLvl_troina_Notify50D1E13A_Flag861(ctx); }
DECOMP_FUNC(00668240) { decomp::BroLvl_troina_Notify4784E291_Flag8C5(ctx); }
DECOMP_FUNC(00668270) { decomp::BroLvl_troina_Notify473E5E95_Flag955(ctx); }
DECOMP_FUNC(006682A0) { decomp::BroLvl_troina_Notify473E5E96_Flag869(ctx); }
DECOMP_FUNC(006682D0) { decomp::BroLvl_troina_Notify37DF3724_Flag84A(ctx); }
DECOMP_FUNC(00668300) { decomp::BroLvl_troina_Notify473E5E90_Flag954(ctx); }
DECOMP_FUNC(00668330) { decomp::BroLvl_troina_Notify473E5E91_Flag8DA(ctx); }
DECOMP_FUNC(00668390) { decomp::Bro_troina_e6__e6_church_front_1(ctx); }
DECOMP_FUNC(006683C0) { decomp::BroLvl_troina_Notify87B1517D_Flag850(ctx); }
DECOMP_FUNC(006683F0) { decomp::BroLvl_troina_NotifyE7CBD229_Flag911(ctx); }
DECOMP_FUNC(00668420) { decomp::BroLvl_troina_QueueNotify(ctx); }
DECOMP_FUNC(00668450) { decomp::BroLvl_troina_QueueNotify_668450(ctx); }
DECOMP_FUNC(00668480) { decomp::BroLvl_troina_Notify460BA9B9_Flag928(ctx); }
DECOMP_FUNC(006684D0) { decomp::BroLvl_troina_Notify460BA9BA_Flag868(ctx); }
DECOMP_FUNC(00668500) { decomp::BroLvl_troina_Notify460BA9BB_Flag905(ctx); }
DECOMP_FUNC(00668530) { decomp::Bro_troina_e6__bomb_use_trig(ctx); }
DECOMP_FUNC(00668560) { decomp::Bro_troina_e6__final_cut_scene(ctx); }
DECOMP_FUNC(006685D0) { decomp::BroLvl_troina_NotifyCA61D10E_Flag8E0(ctx); }
DECOMP_FUNC(00668750) { decomp::BroLvl_troina_NotifyD1D040B7_Flag927(ctx); }
DECOMP_FUNC(00668780) { decomp::BroLvl_troina_RotateChurchDoor(ctx); }
DECOMP_FUNC(00669150) { decomp::BroLvl_troina_PhysicsLaunchAway(ctx); }
DECOMP_FUNC(00669390) { decomp::BroLvl_troina_SetGoalNodeIfAlive(ctx); }
DECOMP_FUNC(00669C70) { decomp::LevelScript_troina_AnimHandle_GetSet(ctx); }
DECOMP_FUNC(00669D10) { decomp::LevelScript_troina_AnimHandle_Lookup(ctx); }
DECOMP_FUNC(0066D440) { decomp::BroLvl_troina_Event6ApproachHawkins(ctx); }
DECOMP_FUNC(0066D810) { decomp::BroLvl_troina_SetupScriptedActor(ctx); }
DECOMP_FUNC(0066E220) { decomp::BroLvl_troina_GetEvent4Rubble(ctx); }
DECOMP_FUNC(0066E2A0) { decomp::BroLvl_troina_SpawnRedShirts1(ctx); }
DECOMP_FUNC(00670610) { decomp::BroLvl_troina_DeleteLevelEnts(ctx); }
DECOMP_FUNC(00670F30) { decomp::BroLvl_troina_DeleteBlockadeGermans(ctx); }
DECOMP_FUNC(00672210) { decomp::BroLvl_troina_Event5Wave1(ctx); }
DECOMP_FUNC(00672410) { decomp::BroLvl_troina_Notify560BC909_Flag93F(ctx); }
DECOMP_FUNC(006725D0) { decomp::BroLvl_troina_AlliesFriendlyWave(ctx); }
DECOMP_FUNC(006726C8) { decomp::BroLvl_troina_AlliesFriendlyWaveLoop(ctx); }
DECOMP_FUNC(00673420) { decomp::BroLvl_troina_DamageAliveInArray(ctx); }
DECOMP_FUNC(00674710) { decomp::BroLvl_troina_CoverDustFx(ctx); }
DECOMP_FUNC(00674990) { decomp::BroLvl_troina_CoverDustFx_2(ctx); }
DECOMP_FUNC(00674A9A) { decomp::BroLvl_troina_CeilingDustFxLoopSm(ctx); }
DECOMP_FUNC(00674B96) { decomp::BroLvl_troina_CeilingDustFxLoopLg(ctx); }
DECOMP_FUNC(00675620) { decomp::BroLvl_troina_CountAliveSentients(ctx); }
DECOMP_FUNC(00677150) { decomp::BroLvl_troina_Event4MortarDrones(ctx); }
DECOMP_FUNC(00678760) { decomp::BroLvl_troina_Event5AmbushDamage(ctx); }
DECOMP_FUNC(006850A0) { decomp::BroLvl_troina_Call684C10Then684D70(ctx); }
DECOMP_FUNC(00686A60) { decomp::BroLvl_troina_StartLevelThreads686A60(ctx); }
DECOMP_FUNC(00686CF0) { decomp::BroLvl_troina_Event5EndDialog(ctx); }
DECOMP_FUNC(00689240) { decomp::BroLvl_troina_Start_Event5Ambush(ctx); }
DECOMP_FUNC(00689EC0) { decomp::BroLvl_troina_Start_Checkpoint3_Etc(ctx); }
DECOMP_FUNC(00689FA0) { decomp::BroLvl_troina_Notify4BEBA305(ctx); }
DECOMP_FUNC(0068B650) { decomp::BroLvl_troina_Start_Event3MgNest_Etc(ctx); }
DECOMP_FUNC(0068B7F0) { decomp::Bro_troina_e3__event3_mg_nest_spawn(ctx); }
DECOMP_FUNC(0068C3F0) { decomp::BroLvl_troina_Notify4BEB8305(ctx); }
DECOMP_FUNC(0068DD90) { decomp::BroLvl_troina_Start_Event2AxisGuys(ctx); }
DECOMP_FUNC(0068DE80) { decomp::BroLvl_troina_Event1PlayerBlockOn(ctx); }
DECOMP_FUNC(0068F950) { decomp::BroLvl_troina_StartThreadsAndSetFlag(ctx); }
DECOMP_FUNC(00690200) { decomp::LevelScript_troina_Main(ctx); }
DECOMP_FUNC(00690780) { decomp::AeThreadFunctor4_ent_f_b_b_Invoke_TROINA(ctx); }
DECOMP_FUNC(006907A0) { decomp::AeThreadFunctor5_ent_ent_str_anim_b_TROINA_Ctor(ctx); }
DECOMP_FUNC(00690820) { decomp::AeThreadFunctor5_ent_ent_str_anim_b_Invoke_TROINA(ctx); }
DECOMP_FUNC(00690860) { decomp::AeThreadFunctor5_ent_ent_str_anim_str_TROINA_Ctor(ctx); }
DECOMP_FUNC(006908E0) { decomp::AeThreadFunctor5_ent_ent_str_anim_str_TROINA_Invoke(ctx); }
DECOMP_FUNC(00690960) { decomp::AeThreadFunctor5_ent_str_str_str_i_TROINA_Ctor(ctx); }
DECOMP_FUNC(006909F0) { decomp::AeThreadFunctor5_ent_str_str_str_i_TROINA_Invoke(ctx); }
DECOMP_FUNC(00690A80) { decomp::AeThreadFunctor4_ent_anim_b_vec_Invoke_TROINA(ctx); }
DECOMP_FUNC(00690AC0) { decomp::AeThreadFunctor5_ent_ent_ent_f_str_TROINA_Ctor(ctx); }
DECOMP_FUNC(00690B40) { decomp::AeThreadFunctor5_ent_ent_ent_f_str_Invoke_TROINA(ctx); }
DECOMP_FUNC(00690C20) { decomp::Scr_StartThread_ent_f_b_b_TROINA(ctx); }
DECOMP_FUNC(00690E40) { decomp::Scr_StartThread_ent_anim_b_vec_TROINA(ctx); }
DECOMP_FUNC(00691010) { decomp::AeThreadFunctor5_ent_ent_str_anim_str_TROINA_Dtor(ctx); }
DECOMP_FUNC(00691080) { decomp::AeThreadFunctor5_ent_str_str_str_i_TROINA_Dtor(ctx); }
DECOMP_FUNC(00691F10) { decomp::BroLvl_troina_Level_Ctor(ctx); }
