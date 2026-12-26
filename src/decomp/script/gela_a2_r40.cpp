// script / GELA mission section, agent 2 round 40: gela level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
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

// BroLvl_gela_EndOn_GetOrigin_artillery_water (005BEA60): calls the script interface's Scr_EndOn, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_DistanceSquared, the script interface's ScrEnt_GetHealth, the script interface's GScr_PlayLoopSound, Scr_WaitTill, the script interface's GScr_StopSound, the script interface's GScr_PlaySound ("artillery_water"), the script interface's GScr_PlaySound ("vehicle_explode"), Mission_StartThread13D650, Scr_WaitFrames, the script interface's GScr_SetEntFlag400, the script interface's Scr_RandomInt, the script interface's GScr_PlaySoundWithNotify ("BAN_KEL_IthinkImgoingto"), the script interface's GScr_PlaySoundWithNotify ("BAN_DEN_DoIhavetodoever"), the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_MVT_01_GetTheLead"), Scr_Wait, the script interface's GScr_FreeSound, the script interface's Scr_QueueNotify, Scr_Wait (notify hashes 0xFFFFFFFF, 0x8989EF2C, 0xF69398C7, 0x3F800000, 0x3C23D70A); in an SEH frame, its script strings released
void BroLvl_gela_EndOn_GetOrigin_artillery_water(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 005BEA60 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005BEA66 push 0xFFFFFFFF
    Push(c, 0x34F087u);  // 005BEA68 push 0x34F087
    Push(c, c.eax);  // 005BEA6D push eax
    W32(c.fs_base, c.esp);  // 005BEA6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 005BEA75 sub esp, 0x48
    Push(c, c.ebx);  // 005BEA78 push ebx
    Push(c, c.esi);  // 005BEA79 push esi
    c.esi = R32(c.esp + 0x60u);  // 005BEA7A mov esi, [esp+0x60]
    Push(c, c.edi);  // 005BEA7E push edi
    Push(c, 0x8989EF2Cu);  // 005BEA7F push 0x8989EF2C
    Push(c, c.esi);  // 005BEA84 push esi
    CallAt(c, R32(0x922188u), 0x005BEA8B);  // 005BEA85 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 005BEA8B add esp, 0x08
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 005BEA8E or ebx, 0xFFFFFFFF
loc_005BEA91:
    c.eax = c.esp + 0x3Cu;  // 005BEA91 lea eax, [esp+0x3C]
    Push(c, c.esi);  // 005BEA95 push esi
    Push(c, c.eax);  // 005BEA96 push eax
    CallAt(c, R32(0x922B20u), 0x005BEA9D);  // 005BEA97 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005BEA9D mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 005BEA9F mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005BEAA3 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x70u);  // 005BEAA6 mov ecx, [esp+0x70]
    W32(c.esp + 0x30u, c.edx);  // 005BEAAA mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 005BEAAE mov eax, [eax+0x08]
    Push(c, c.ecx);  // 005BEAB1 push ecx
    c.edx = c.esp + 0x54u;  // 005BEAB2 lea edx, [esp+0x54]
    Push(c, c.edx);  // 005BEAB6 push edx
    W32(c.esp + 0x3Cu, c.eax);  // 005BEAB7 mov [esp+0x3C], eax
    CallAt(c, R32(0x922B20u), 0x005BEAC1);  // 005BEABB call [0x00922B20]
    c.ecx = R32(c.eax);  // 005BEAC1 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 005BEAC3 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 005BEAC7 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 005BEACA mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 005BEACE mov eax, [eax+0x08]
    c.ecx = c.esp + 0x34u;  // 005BEAD1 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005BEAD5 push ecx
    c.edx = c.esp + 0x44u;  // 005BEAD6 lea edx, [esp+0x44]
    Push(c, c.edx);  // 005BEADA push edx
    W32(c.esp + 0x50u, c.eax);  // 005BEADB mov [esp+0x50], eax
    CallAt(c, R32(0x92226Cu), 0x005BEAE5);  // 005BEADF call [0x0092226C]
    x87_push(c, double(F(0x808DE0u)));  // 005BEAE5 fld [0x00808DE0]
    c.esp = c.esp + 0x18u;  // 005BEAEB add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005BEAEE fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005BEAF0 fstp st0
    if (!(da > db)) goto loc_005BED49;  // 005BEAF2 jbe 0x005BED49
    Push(c, c.esi);  // 005BEAF8 push esi
    CallAt(c, R32(0x922B90u), 0x005BEAFF);  // 005BEAF9 call [0x00922B90]
    c.ecx = 0u;  // 005BEAFF xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 005BEB01 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x3E8u)) ? 1u : 0u);  // 005BEB09 setnle cl
    c.eax = c.ecx;  // 005BEB0C mov eax, ecx
    if (c.eax == 0) goto loc_005BED49;  // 005BEB10 jz 0x005BED49
    Push(c, 0x808DD0u);  // 005BEB16 push 0x808DD0
    c.ecx = c.esp + 0x68u;  // 005BEB1B lea ecx, [esp+0x68]
    CallAt(c, 0x0011EB50, 0x005BEB24);  // 005BEB1F call 0x0011EB50
    Push(c, 0x0u);  // 005BEB24 push 0x00
    Push(c, 0x0u);  // 005BEB26 push 0x00
    Push(c, 0xF69398C7u);  // 005BEB28 push 0xF69398C7
    c.edx = c.esp + 0x70u;  // 005BEB2D lea edx, [esp+0x70]
    Push(c, c.edx);  // 005BEB31 push edx
    Push(c, c.esi);  // 005BEB32 push esi
    W32(c.esp + 0x70u, 0x0u);  // 005BEB33 mov dword ptr [esp+0x70], 0x00
    CallAt(c, R32(0x9221E4u), 0x005BEB41);  // 005BEB3B call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 005BEB41 add esp, 0x14
    c.ecx = c.esp + 0x64u;  // 005BEB44 lea ecx, [esp+0x64]
    c.edi = c.eax;  // 005BEB48 mov edi, eax
    W32(c.esp + 0x5Cu, c.ebx);  // 005BEB4A mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x005BEB53);  // 005BEB4E call 0x0011D640
    c.eax = 0xF69398C7u;  // 005BEB53 mov eax, 0xF69398C7
    Push(c, c.eax);  // 005BEB58 push eax
    Push(c, c.ecx);  // 005BEB59 push ecx
    c.eax = c.esp;  // 005BEB5A mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005BEB5C mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 005BEB60 mov [eax], esi
    CallAt(c, 0x0011E570, 0x005BEB67);  // 005BEB62 call 0x0011E570
    Push(c, c.edi);  // 005BEB67 push edi
    CallAt(c, R32(0x9221ECu), 0x005BEB6E);  // 005BEB68 call [0x009221EC]
    c.esp = c.esp + 0xCu;  // 005BEB6E add esp, 0x0C
    Push(c, 0x7F7ABCu);  // 005BEB71 push 0x7F7ABC
    c.ecx = c.esp + 0x10u;  // 005BEB76 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005BEB7F);  // 005BEB7A call 0x0011EB50
    Push(c, 0x0u);  // 005BEB7F push 0x00
    Push(c, 0x0u);  // 005BEB81 push 0x00
    Push(c, 0x0u);  // 005BEB83 push 0x00
    c.eax = c.esp + 0x18u;  // 005BEB85 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005BEB89 push eax
    Push(c, c.esi);  // 005BEB8A push esi
    W32(c.esp + 0x70u, 0x1u);  // 005BEB8B mov dword ptr [esp+0x70], 0x01
    CallAt(c, R32(0x9221DCu), 0x005BEB99);  // 005BEB93 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BEB99 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005BEB9C lea ecx, [esp+0x0C]
    W32(c.esp + 0x5Cu, c.ebx);  // 005BEBA0 mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x005BEBA9);  // 005BEBA4 call 0x0011D640
    Push(c, 0x7F4E40u);  // 005BEBA9 push 0x7F4E40
    c.ecx = c.esp + 0x14u;  // 005BEBAE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005BEBB7);  // 005BEBB2 call 0x0011EB50
    Push(c, 0x0u);  // 005BEBB7 push 0x00
    Push(c, 0x0u);  // 005BEBB9 push 0x00
    Push(c, 0x0u);  // 005BEBBB push 0x00
    c.ecx = c.esp + 0x1Cu;  // 005BEBBD lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005BEBC1 push ecx
    Push(c, c.esi);  // 005BEBC2 push esi
    W32(c.esp + 0x70u, 0x2u);  // 005BEBC3 mov dword ptr [esp+0x70], 0x02
    CallAt(c, R32(0x9221DCu), 0x005BEBD1);  // 005BEBCB call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BEBD1 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005BEBD4 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005BEBD8 mov edi, eax
    W32(c.esp + 0x5Cu, c.ebx);  // 005BEBDA mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x005BEBE3);  // 005BEBDE call 0x0011D640
    Push(c, c.ecx);  // 005BEBE3 push ecx
    c.ecx = c.esp;  // 005BEBE4 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005BEBE6 mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 005BEBEA push 0x922E90
    CallAt(c, 0x0011D5E0, 0x005BEBF4);  // 005BEBEF call 0x0011D5E0
    Push(c, c.ecx);  // 005BEBF4 push ecx
    c.eax = c.esp;  // 005BEBF5 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005BEBF7 mov [esp+0x28], esp
    W32(c.eax, 0x1u);  // 005BEBFB mov dword ptr [eax], 0x01
    Push(c, c.ecx);  // 005BEC01 push ecx
    c.eax = c.esp;  // 005BEC02 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005BEC04 mov [esp+0x2C], esp
    W32(c.eax, 0x3Cu);  // 005BEC08 mov dword ptr [eax], 0x3C
    Push(c, c.ecx);  // 005BEC0E push ecx
    c.eax = c.esp;  // 005BEC0F mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005BEC11 mov [esp+0x30], esp
    Push(c, c.ecx);  // 005BEC15 push ecx
    W32(c.eax, 0x28u);  // 005BEC16 mov dword ptr [eax], 0x28
    c.eax = c.esp;  // 005BEC1C mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005BEC1E mov [esp+0x34], esp
    W32(c.eax, 0x64u);  // 005BEC22 mov dword ptr [eax], 0x64
    Push(c, c.ecx);  // 005BEC28 push ecx
    c.eax = c.esp;  // 005BEC29 mov eax, esp
    W32(c.eax, 0x2u);  // 005BEC2B mov dword ptr [eax], 0x02
    c.edx = R32(0x921EBCu);  // 005BEC31 mov edx, [0x00921EBC]
    W32(c.esp + 0x38u, c.esp);  // 005BEC37 mov [esp+0x38], esp
    Push(c, c.ecx);  // 005BEC3B push ecx
    c.ecx = R32(c.edx + 0x7F8u);  // 005BEC3C mov ecx, [edx+0x7F8]
    c.eax = c.esp;  // 005BEC42 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 005BEC44 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 005BEC48 mov [eax], ecx
    CallAt(c, 0x00145000, 0x005BEC4F);  // 005BEC4A call 0x00145000
    Push(c, 0x0u);  // 005BEC4F push 0x00
    CallAt(c, 0x0011E540, 0x005BEC56);  // 005BEC51 call 0x0011E540
    Push(c, c.esi);  // 005BEC56 push esi
    CallAt(c, R32(0x922568u), 0x005BEC5D);  // 005BEC57 call [0x00922568]
    Push(c, 0x7u);  // 005BEC5D push 0x07
    CallAt(c, R32(0x92222Cu), 0x005BEC65);  // 005BEC5F call [0x0092222C]
    c.esp = c.esp + 0x28u;  // 005BEC65 add esp, 0x28
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 005BEC68 sub eax, 0x00
    if (ua != ub) {  // 005BEC6B jz 0x005BECE7
        c.eax = c.eax - 1u;  // 005BEC6D dec eax
        if (c.eax != 0) {  // 005BEC6E jz 0x005BECAF
            c.eax = c.eax - 1u;  // 005BEC70 dec eax
            if (c.eax != 0) goto loc_005BED29;  // 005BEC71 jnz 0x005BED29
            Push(c, 0x808DB8u);  // 005BEC77 push 0x808DB8
            c.ecx = c.esp + 0x18u;  // 005BEC7C lea ecx, [esp+0x18]
            CallAt(c, 0x0011EB50, 0x005BEC85);  // 005BEC80 call 0x0011EB50
            c.edx = R32(0x921EBCu);  // 005BEC85 mov edx, [0x00921EBC]
            c.eax = R32(c.edx + 0x840u);  // 005BEC8B mov eax, [edx+0x840]
            Push(c, 0x0u);  // 005BEC91 push 0x00
            Push(c, 0x0u);  // 005BEC93 push 0x00
            c.ecx = c.esp + 0x1Cu;  // 005BEC95 lea ecx, [esp+0x1C]
            Push(c, c.ecx);  // 005BEC99 push ecx
            Push(c, c.eax);  // 005BEC9A push eax
            W32(c.esp + 0x6Cu, 0x5u);  // 005BEC9B mov dword ptr [esp+0x6C], 0x05
            CallAt(c, R32(0x92220Cu), 0x005BECA9);  // 005BECA3 call [0x0092220C]
            c.ecx = c.esp + 0x24u;  // 005BECA9 lea ecx, [esp+0x24]
            goto loc_005BED1D;  // 005BECAD jmp 0x005BED1D
        }
        Push(c, 0x80083Cu);  // 005BECAF push 0x80083C
        c.ecx = c.esp + 0x1Cu;  // 005BECB4 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x005BECBD);  // 005BECB8 call 0x0011EB50
        c.edx = R32(0x921EBCu);  // 005BECBD mov edx, [0x00921EBC]
        c.eax = R32(c.edx + 0x8B8u);  // 005BECC3 mov eax, [edx+0x8B8]
        Push(c, 0x0u);  // 005BECC9 push 0x00
        Push(c, 0x0u);  // 005BECCB push 0x00
        c.ecx = c.esp + 0x20u;  // 005BECCD lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 005BECD1 push ecx
        Push(c, c.eax);  // 005BECD2 push eax
        W32(c.esp + 0x6Cu, 0x4u);  // 005BECD3 mov dword ptr [esp+0x6C], 0x04
        CallAt(c, R32(0x92220Cu), 0x005BECE1);  // 005BECDB call [0x0092220C]
        c.ecx = c.esp + 0x28u;  // 005BECE1 lea ecx, [esp+0x28]
        goto loc_005BED1D;  // 005BECE5 jmp 0x005BED1D
    }
    Push(c, 0x808D9Cu);  // 005BECE7 push 0x808D9C
    c.ecx = c.esp + 0x20u;  // 005BECEC lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005BECF5);  // 005BECF0 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005BECF5 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005BECFB mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005BED01 push 0x00
    Push(c, 0x0u);  // 005BED03 push 0x00
    c.ecx = c.esp + 0x24u;  // 005BED05 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005BED09 push ecx
    Push(c, c.eax);  // 005BED0A push eax
    W32(c.esp + 0x6Cu, 0x3u);  // 005BED0B mov dword ptr [esp+0x6C], 0x03
    CallAt(c, R32(0x92220Cu), 0x005BED19);  // 005BED13 call [0x0092220C]
    c.ecx = c.esp + 0x2Cu;  // 005BED19 lea ecx, [esp+0x2C]
loc_005BED1D:
    c.esp = c.esp + 0x10u;  // 005BED1D add esp, 0x10
    W32(c.esp + 0x5Cu, c.ebx);  // 005BED20 mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x005BED29);  // 005BED24 call 0x0011D640
loc_005BED29:
    Push(c, 0x3F800000u);  // 005BED29 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005BED33);  // 005BED2E call 0x0011E4F0
    Push(c, c.edi);  // 005BED33 push edi
    CallAt(c, R32(0x9221F4u), 0x005BED3A);  // 005BED34 call [0x009221F4]
    Push(c, 0x8989EF2Cu);  // 005BED3A push 0x8989EF2C
    Push(c, c.esi);  // 005BED3F push esi
    CallAt(c, R32(0x9221A4u), 0x005BED46);  // 005BED40 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 005BED46 add esp, 0x10
loc_005BED49:
    Push(c, 0x3C23D70Au);  // 005BED49 push 0x3C23D70A
    CallAt(c, 0x0011E4F0, 0x005BED53);  // 005BED4E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005BED53 add esp, 0x04
    goto loc_005BEA91;  // 005BED56 jmp 0x005BEA91
}

// BroLvl_gela_script_delay_min_script_delay_max_start (005C4300): calls ScrField_script_delay_min, ScrField_script_delay_max, ScrField_script_burst_min, ScrField_script_burst_max, the script interface's GScr_GetTime ("start"), the script interface's GScr_IsAlive, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_Turret_GetFlag1, the script interface's GScr_GetTime, the script interface's ScrIface_Alloc ("fire", "fire"), the script interface's Scr_CreateThread, the script interface's Scr_RandomFloat, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's Scr_RandomFloat, the script interface's GScr_GetTime, the script interface's GScr_GetTime ("aim", "aim"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_IsAlive; threads of BroScr_Mg42ShootLoop_2, BroScr_TurretStateChangeWait; in an SEH frame, its script strings released
void BroLvl_gela_script_delay_min_script_delay_max_start(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005C4300 push 0xFFFFFFFF
    Push(c, 0x34F633u);  // 005C4302 push 0x34F633
    c.eax = R32(c.fs_base);  // 005C4307 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C430D push eax
    W32(c.fs_base, c.esp);  // 005C430E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 005C4315 sub esp, 0x20
    Push(c, c.ebx);  // 005C4318 push ebx
    Push(c, c.ebp);  // 005C4319 push ebp
    Push(c, c.esi);  // 005C431A push esi
    c.esi = R32(c.esp + 0x3Cu);  // 005C431B mov esi, [esp+0x3C]
    Push(c, c.edi);  // 005C431F push edi
    Push(c, c.ecx);  // 005C4320 push ecx
    c.eax = c.esp;  // 005C4321 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005C4323 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 005C4327 mov [eax], esi
    CallAt(c, 0x001904F0, 0x005C432E);  // 005C4329 call 0x001904F0
    c.ebp = R32(c.eax);  // 005C432E mov ebp, [eax]
    c.eax = c.esp;  // 005C4330 mov eax, esp
    W32(c.esp + 0x14u, c.ebp);  // 005C4332 mov [esp+0x14], ebp
    W32(c.esp + 0x30u, c.esp);  // 005C4336 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 005C433A mov [eax], esi
    CallAt(c, 0x0018FB10, 0x005C4341);  // 005C433C call 0x0018FB10
    LoadSS(c, 0, R32(c.eax));  // 005C4341 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 005C4345 subss xmm0, [esp+0x14]
    c.eax = c.esp;  // 005C434B mov eax, esp
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005C434D movss [esp+0x28], xmm0
    W32(c.esp + 0x30u, c.esp);  // 005C4353 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 005C4357 mov [eax], esi
    CallAt(c, 0x00194630, 0x005C435E);  // 005C4359 call 0x00194630
    c.eax = R32(c.eax);  // 005C435E mov eax, [eax]
    W32(c.esp + 0x14u, c.eax);  // 005C4360 mov [esp+0x14], eax
    c.eax = c.esp;  // 005C4364 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005C4366 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 005C436A mov [eax], esi
    CallAt(c, 0x00193310, 0x005C4371);  // 005C436C call 0x00193310
    LoadSS(c, 0, R32(c.eax));  // 005C4371 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 005C4375 subss xmm0, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 005C437B add esp, 0x04
    Push(c, 0x82C0E0u);  // 005C437E push 0x82C0E0
    c.ecx = c.esp + 0x44u;  // 005C4383 lea ecx, [esp+0x44]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005C4387 movss [esp+0x1C], xmm0
    CallAt(c, 0x0011EB50, 0x005C4392);  // 005C438D call 0x0011EB50
    W32(c.esp + 0x38u, 0x0u);  // 005C4392 mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x9223C4u), 0x005C43A0);  // 005C439A call [0x009223C4]
    c.ecx = R32(c.esp + 0x44u);  // 005C43A0 mov ecx, [esp+0x44]
    Push(c, c.ecx);  // 005C43A4 push ecx
    c.ebx = c.eax;  // 005C43A5 mov ebx, eax
    CallAt(c, R32(0x922210u), 0x005C43AD);  // 005C43A7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005C43AD add esp, 0x04
    if (c.eax == 0) goto loc_005C45CC;  // 005C43B2 jz 0x005C45CC
loc_005C43B8:
    Push(c, c.esi);  // 005C43B8 push esi
    CallAt(c, 0x0011DB20, 0x005C43BE);  // 005C43B9 call 0x0011DB20
    c.edi = c.eax;  // 005C43BE mov edi, eax
    c.esp = c.esp + 0x4u;  // 005C43C0 add esp, 0x04
    if (c.edi == 0) {  // 005C43C5 jnz 0x005C43CC
        c.edi = 0x922E94u;  // 005C43C7 mov edi, 0x922E94
    }
    Push(c, 0x33227998u);  // 005C43CC push 0x33227998
    c.ecx = c.edi;  // 005C43D1 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005C43D8);  // 005C43D3 call 0x0011DB70
    if (c.eax == 0) {  // 005C43DA jnz 0x005C43F7
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 005C43DC mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.edx & 0xFF)));  // 005C43E2 mov byte ptr [esp+0x14], dl
        c.eax = R32(c.esp + 0x14u);  // 005C43E6 mov eax, [esp+0x14]
        Push(c, c.eax);  // 005C43EA push eax
        Push(c, 0x33227998u);  // 005C43EB push 0x33227998
        c.ecx = c.edi;  // 005C43F0 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005C43F7);  // 005C43F2 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_005C45B6;  // 005C43FA jnz 0x005C45B6
    Push(c, c.esi);  // 005C4400 push esi
    CallAt(c, R32(0x922614u), 0x005C4407);  // 005C4401 call [0x00922614]
    c.esp = c.esp + 0x4u;  // 005C4407 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_005C4522;  // 005C440C jz 0x005C4522
    CallAt(c, R32(0x9223C4u), 0x005C4418);  // 005C4412 call [0x009223C4]
    if (int32_t(c.ebx) > int32_t(c.eax)) goto loc_005C4522;  // 005C441A jnle 0x005C4522
    c.ecx = c.esp + 0x40u;  // 005C4420 lea ecx, [esp+0x40]
    Push(c, 0x82C09Cu);  // 005C4424 push 0x82C09C
    Push(c, c.ecx);  // 005C4429 push ecx
    CallAt(c, 0x0011D7C0, 0x005C442F);  // 005C442A call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 005C442F add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_005C447A;  // 005C4434 jnz 0x005C447A
    Push(c, 0x82C09Cu);  // 005C4436 push 0x82C09C
    c.ecx = c.esp + 0x44u;  // 005C443B lea ecx, [esp+0x44]
    CallAt(c, 0x0011DD20, 0x005C4444);  // 005C443F call 0x0011DD20
    Push(c, 0xCu);  // 005C4444 push 0x0C
    CallAt(c, R32(0x922928u), 0x005C444C);  // 005C4446 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005C444C add esp, 0x04
    if (c.eax != 0) {  // 005C4451 jz 0x005C4465
        W32(c.eax, 0x7F5BA0u);  // 005C4453 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1818C0u);  // 005C4459 mov dword ptr [eax+0x04], 0x1818C0
        W32(c.eax + 0x8u, c.esi);  // 005C4460 mov [eax+0x08], esi
        goto loc_005C4467;  // 005C4463 jmp 0x005C4467
    }
    c.eax = 0u;  // 005C4465 xor eax, eax
loc_005C4467:
    Push(c, 0x0u);  // 005C4467 push 0x00
    Push(c, c.eax);  // 005C4469 push eax
    Push(c, c.esi);  // 005C446A push esi
    Push(c, 0x0u);  // 005C446B push 0x00
    Push(c, 0x0u);  // 005C446D push 0x00
    Push(c, 0x0u);  // 005C446F push 0x00
    CallAt(c, R32(0x92216Cu), 0x005C4477);  // 005C4471 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005C4477 add esp, 0x18
loc_005C447A:
    c.edx = R32(c.esp + 0x18u);  // 005C447A mov edx, [esp+0x18]
    Push(c, c.edx);  // 005C447E push edx
    CallAt(c, R32(0x922230u), 0x005C4485);  // 005C447F call [0x00922230]
    c.eax = R32(c.esp + 0x14u);  // 005C4485 mov eax, [esp+0x14]
    W32(c.esp + 0x20u, c.eax);  // 005C4489 mov [esp+0x20], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C448D fadd [esp+0x20]
    Push(c, 0x10u);  // 005C4491 push 0x10
    FstpF(c, c.esp + 0x28u);  // 005C4493 fstp [esp+0x28]
    CallAt(c, R32(0x922928u), 0x005C449D);  // 005C4497 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 005C449D add esp, 0x08
    if (c.eax != 0) {  // 005C44A2 jz 0x005C44BD
        c.ecx = R32(c.esp + 0x20u);  // 005C44A4 mov ecx, [esp+0x20]
        W32(c.eax, 0x7F4A70u);  // 005C44A8 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x181960u);  // 005C44AE mov dword ptr [eax+0x04], 0x181960
        W32(c.eax + 0x8u, c.esi);  // 005C44B5 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 005C44B8 mov [eax+0x0C], ecx
        goto loc_005C44BF;  // 005C44BB jmp 0x005C44BF
    }
    c.eax = 0u;  // 005C44BD xor eax, eax
loc_005C44BF:
    Push(c, 0x0u);  // 005C44BF push 0x00
    Push(c, c.eax);  // 005C44C1 push eax
    Push(c, c.esi);  // 005C44C2 push esi
    Push(c, 0x0u);  // 005C44C3 push 0x00
    Push(c, 0x0u);  // 005C44C5 push 0x00
    Push(c, 0x0u);  // 005C44C7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005C44CF);  // 005C44C9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005C44CF add esp, 0x18
    c.eax = 0xEB04625Eu;  // 005C44D2 mov eax, 0xEB04625E
    Push(c, c.eax);  // 005C44D7 push eax
    Push(c, c.ecx);  // 005C44D8 push ecx
    c.eax = c.esp;  // 005C44D9 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005C44DB mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 005C44DF mov [eax], esi
    CallAt(c, 0x0011E570, 0x005C44E6);  // 005C44E1 call 0x0011E570
    c.edx = R32(c.esp + 0x2Cu);  // 005C44E6 mov edx, [esp+0x2C]
    Push(c, c.edx);  // 005C44EA push edx
    CallAt(c, R32(0x922230u), 0x005C44F1);  // 005C44EB call [0x00922230]
    FstpF(c, c.esp + 0x28u);  // 005C44F1 fstp [esp+0x28]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 005C44F5 movss xmm0, dword ptr [esp+0x28]
    W32(c.esp + 0x34u, c.ebp);  // 005C44FB mov [esp+0x34], ebp
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x34u));  // 005C44FF addss xmm0, [esp+0x34]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 005C4505 mulss xmm0, [0x0083EB9C]
    c.esp = c.esp + 0xCu;  // 005C450D add esp, 0x0C
    c.edi = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 005C4510 cvttss2si edi, xmm0
    CallAt(c, R32(0x9223C4u), 0x005C451A);  // 005C4514 call [0x009223C4]
    c.ebx = c.eax + c.edi * 1;  // 005C451A lea ebx, [eax+edi*1]
    goto loc_005C45B6;  // 005C451D jmp 0x005C45B6
loc_005C4522:
    c.eax = c.esp + 0x40u;  // 005C4522 lea eax, [esp+0x40]
    Push(c, 0x802DA0u);  // 005C4526 push 0x802DA0
    Push(c, c.eax);  // 005C452B push eax
    CallAt(c, 0x0011D7C0, 0x005C4531);  // 005C452C call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 005C4531 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 005C4536 jnz 0x005C4546
        Push(c, 0x802DA0u);  // 005C4538 push 0x802DA0
        c.ecx = c.esp + 0x44u;  // 005C453D lea ecx, [esp+0x44]
        CallAt(c, 0x0011DD20, 0x005C4546);  // 005C4541 call 0x0011DD20
    }
    CallAt(c, R32(0x9223C4u), 0x005C454C);  // 005C4546 call [0x009223C4]
    c.ecx = c.ebx;  // 005C454C mov ecx, ebx
    c.ecx = c.ecx - c.eax;  // 005C454E sub ecx, eax
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 005C4550 cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB4Cu));  // 005C4554 mulss xmm0, [0x0083EB4C]
    Push(c, 0x10u);  // 005C455C push 0x10
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005C455E movss [esp+0x30], xmm0
    CallAt(c, R32(0x922928u), 0x005C456A);  // 005C4564 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005C456A add esp, 0x04
    if (c.eax != 0) {  // 005C456F jz 0x005C458A
        c.ecx = R32(c.esp + 0x2Cu);  // 005C4571 mov ecx, [esp+0x2C]
        W32(c.eax, 0x7F4A70u);  // 005C4575 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x181960u);  // 005C457B mov dword ptr [eax+0x04], 0x181960
        W32(c.eax + 0x8u, c.esi);  // 005C4582 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 005C4585 mov [eax+0x0C], ecx
        goto loc_005C458C;  // 005C4588 jmp 0x005C458C
    }
    c.eax = 0u;  // 005C458A xor eax, eax
loc_005C458C:
    Push(c, 0x0u);  // 005C458C push 0x00
    Push(c, c.eax);  // 005C458E push eax
    Push(c, c.esi);  // 005C458F push esi
    Push(c, 0x0u);  // 005C4590 push 0x00
    Push(c, 0x0u);  // 005C4592 push 0x00
    Push(c, 0x0u);  // 005C4594 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005C459C);  // 005C4596 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005C459C add esp, 0x18
    c.eax = 0xEB04625Eu;  // 005C459F mov eax, 0xEB04625E
    Push(c, c.eax);  // 005C45A4 push eax
    Push(c, c.ecx);  // 005C45A5 push ecx
    c.eax = c.esp;  // 005C45A6 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005C45A8 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 005C45AC mov [eax], esi
    CallAt(c, 0x0011E570, 0x005C45B3);  // 005C45AE call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005C45B3 add esp, 0x08
loc_005C45B6:
    c.edx = R32(c.esp + 0x44u);  // 005C45B6 mov edx, [esp+0x44]
    Push(c, c.edx);  // 005C45BA push edx
    CallAt(c, R32(0x922210u), 0x005C45C1);  // 005C45BB call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005C45C1 add esp, 0x04
    if (c.eax != 0) goto loc_005C43B8;  // 005C45C6 jnz 0x005C43B8
loc_005C45CC:
    c.ecx = c.esp + 0x40u;  // 005C45CC lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005C45D0 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C45DD);  // 005C45D8 call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 005C45DD mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 005C45E1 pop edi
    c.esi = Pop(c);  // 005C45E2 pop esi
    c.ebp = Pop(c);  // 005C45E3 pop ebp
    W32(c.fs_base, c.ecx);  // 005C45E4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005C45EB pop ebx
    c.esp = c.esp + 0x2Cu;  // 005C45EC add esp, 0x2C
    return Ret(c);  // 005C45EF ret
}

// BroLvl_gela_script_delay_min_script_delay_max_start_5C6580 (005C6580): calls ScrField_script_delay_min, ScrField_script_delay_max, ScrField_script_burst_min, ScrField_script_burst_max, the script interface's GScr_GetTime ("start"), the script interface's GScr_IsAlive, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_Turret_GetFlag1, the script interface's GScr_GetTime, the script interface's ScrIface_Alloc ("fire", "fire"), the script interface's Scr_CreateThread, the script interface's Scr_RandomFloat, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's Scr_RandomFloat, the script interface's GScr_GetTime, the script interface's GScr_GetTime ("aim", "aim"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_IsAlive; threads of BroScr_Mg42ShootLoop_2, BroScr_TurretStateChangeWait; in an SEH frame, its script strings released (the same code as BroLvl_gela_script_delay_min_script_delay_max_start, 0x005C4300, of GELA)
void BroLvl_gela_script_delay_min_script_delay_max_start_5C6580(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005C6580 push 0xFFFFFFFF
    Push(c, 0x34F887u);  // 005C6582 push 0x34F887
    c.eax = R32(c.fs_base);  // 005C6587 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C658D push eax
    W32(c.fs_base, c.esp);  // 005C658E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 005C6595 sub esp, 0x20
    Push(c, c.ebx);  // 005C6598 push ebx
    Push(c, c.ebp);  // 005C6599 push ebp
    Push(c, c.esi);  // 005C659A push esi
    c.esi = R32(c.esp + 0x3Cu);  // 005C659B mov esi, [esp+0x3C]
    Push(c, c.edi);  // 005C659F push edi
    Push(c, c.ecx);  // 005C65A0 push ecx
    c.eax = c.esp;  // 005C65A1 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005C65A3 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 005C65A7 mov [eax], esi
    CallAt(c, 0x001904F0, 0x005C65AE);  // 005C65A9 call 0x001904F0
    c.ebp = R32(c.eax);  // 005C65AE mov ebp, [eax]
    c.eax = c.esp;  // 005C65B0 mov eax, esp
    W32(c.esp + 0x14u, c.ebp);  // 005C65B2 mov [esp+0x14], ebp
    W32(c.esp + 0x30u, c.esp);  // 005C65B6 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 005C65BA mov [eax], esi
    CallAt(c, 0x0018FB10, 0x005C65C1);  // 005C65BC call 0x0018FB10
    LoadSS(c, 0, R32(c.eax));  // 005C65C1 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 005C65C5 subss xmm0, [esp+0x14]
    c.eax = c.esp;  // 005C65CB mov eax, esp
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005C65CD movss [esp+0x28], xmm0
    W32(c.esp + 0x30u, c.esp);  // 005C65D3 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 005C65D7 mov [eax], esi
    CallAt(c, 0x00194630, 0x005C65DE);  // 005C65D9 call 0x00194630
    c.eax = R32(c.eax);  // 005C65DE mov eax, [eax]
    W32(c.esp + 0x14u, c.eax);  // 005C65E0 mov [esp+0x14], eax
    c.eax = c.esp;  // 005C65E4 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005C65E6 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 005C65EA mov [eax], esi
    CallAt(c, 0x00193310, 0x005C65F1);  // 005C65EC call 0x00193310
    LoadSS(c, 0, R32(c.eax));  // 005C65F1 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 005C65F5 subss xmm0, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 005C65FB add esp, 0x04
    Push(c, 0x82C0E0u);  // 005C65FE push 0x82C0E0
    c.ecx = c.esp + 0x44u;  // 005C6603 lea ecx, [esp+0x44]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005C6607 movss [esp+0x1C], xmm0
    CallAt(c, 0x0011EB50, 0x005C6612);  // 005C660D call 0x0011EB50
    W32(c.esp + 0x38u, 0x0u);  // 005C6612 mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x9223C4u), 0x005C6620);  // 005C661A call [0x009223C4]
    c.ecx = R32(c.esp + 0x44u);  // 005C6620 mov ecx, [esp+0x44]
    Push(c, c.ecx);  // 005C6624 push ecx
    c.ebx = c.eax;  // 005C6625 mov ebx, eax
    CallAt(c, R32(0x922210u), 0x005C662D);  // 005C6627 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005C662D add esp, 0x04
    if (c.eax == 0) goto loc_005C684C;  // 005C6632 jz 0x005C684C
loc_005C6638:
    Push(c, c.esi);  // 005C6638 push esi
    CallAt(c, 0x0011DB20, 0x005C663E);  // 005C6639 call 0x0011DB20
    c.edi = c.eax;  // 005C663E mov edi, eax
    c.esp = c.esp + 0x4u;  // 005C6640 add esp, 0x04
    if (c.edi == 0) {  // 005C6645 jnz 0x005C664C
        c.edi = 0x922E94u;  // 005C6647 mov edi, 0x922E94
    }
    Push(c, 0x33227998u);  // 005C664C push 0x33227998
    c.ecx = c.edi;  // 005C6651 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005C6658);  // 005C6653 call 0x0011DB70
    if (c.eax == 0) {  // 005C665A jnz 0x005C6677
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 005C665C mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.edx & 0xFF)));  // 005C6662 mov byte ptr [esp+0x14], dl
        c.eax = R32(c.esp + 0x14u);  // 005C6666 mov eax, [esp+0x14]
        Push(c, c.eax);  // 005C666A push eax
        Push(c, 0x33227998u);  // 005C666B push 0x33227998
        c.ecx = c.edi;  // 005C6670 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005C6677);  // 005C6672 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_005C6836;  // 005C667A jnz 0x005C6836
    Push(c, c.esi);  // 005C6680 push esi
    CallAt(c, R32(0x922614u), 0x005C6687);  // 005C6681 call [0x00922614]
    c.esp = c.esp + 0x4u;  // 005C6687 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_005C67A2;  // 005C668C jz 0x005C67A2
    CallAt(c, R32(0x9223C4u), 0x005C6698);  // 005C6692 call [0x009223C4]
    if (int32_t(c.ebx) > int32_t(c.eax)) goto loc_005C67A2;  // 005C669A jnle 0x005C67A2
    c.ecx = c.esp + 0x40u;  // 005C66A0 lea ecx, [esp+0x40]
    Push(c, 0x82C09Cu);  // 005C66A4 push 0x82C09C
    Push(c, c.ecx);  // 005C66A9 push ecx
    CallAt(c, 0x0011D7C0, 0x005C66AF);  // 005C66AA call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 005C66AF add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_005C66FA;  // 005C66B4 jnz 0x005C66FA
    Push(c, 0x82C09Cu);  // 005C66B6 push 0x82C09C
    c.ecx = c.esp + 0x44u;  // 005C66BB lea ecx, [esp+0x44]
    CallAt(c, 0x0011DD20, 0x005C66C4);  // 005C66BF call 0x0011DD20
    Push(c, 0xCu);  // 005C66C4 push 0x0C
    CallAt(c, R32(0x922928u), 0x005C66CC);  // 005C66C6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005C66CC add esp, 0x04
    if (c.eax != 0) {  // 005C66D1 jz 0x005C66E5
        W32(c.eax, 0x7F5BA0u);  // 005C66D3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1818C0u);  // 005C66D9 mov dword ptr [eax+0x04], 0x1818C0
        W32(c.eax + 0x8u, c.esi);  // 005C66E0 mov [eax+0x08], esi
        goto loc_005C66E7;  // 005C66E3 jmp 0x005C66E7
    }
    c.eax = 0u;  // 005C66E5 xor eax, eax
loc_005C66E7:
    Push(c, 0x0u);  // 005C66E7 push 0x00
    Push(c, c.eax);  // 005C66E9 push eax
    Push(c, c.esi);  // 005C66EA push esi
    Push(c, 0x0u);  // 005C66EB push 0x00
    Push(c, 0x0u);  // 005C66ED push 0x00
    Push(c, 0x0u);  // 005C66EF push 0x00
    CallAt(c, R32(0x92216Cu), 0x005C66F7);  // 005C66F1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005C66F7 add esp, 0x18
loc_005C66FA:
    c.edx = R32(c.esp + 0x18u);  // 005C66FA mov edx, [esp+0x18]
    Push(c, c.edx);  // 005C66FE push edx
    CallAt(c, R32(0x922230u), 0x005C6705);  // 005C66FF call [0x00922230]
    c.eax = R32(c.esp + 0x14u);  // 005C6705 mov eax, [esp+0x14]
    W32(c.esp + 0x20u, c.eax);  // 005C6709 mov [esp+0x20], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C670D fadd [esp+0x20]
    Push(c, 0x10u);  // 005C6711 push 0x10
    FstpF(c, c.esp + 0x28u);  // 005C6713 fstp [esp+0x28]
    CallAt(c, R32(0x922928u), 0x005C671D);  // 005C6717 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 005C671D add esp, 0x08
    if (c.eax != 0) {  // 005C6722 jz 0x005C673D
        c.ecx = R32(c.esp + 0x20u);  // 005C6724 mov ecx, [esp+0x20]
        W32(c.eax, 0x7F4A70u);  // 005C6728 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x181960u);  // 005C672E mov dword ptr [eax+0x04], 0x181960
        W32(c.eax + 0x8u, c.esi);  // 005C6735 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 005C6738 mov [eax+0x0C], ecx
        goto loc_005C673F;  // 005C673B jmp 0x005C673F
    }
    c.eax = 0u;  // 005C673D xor eax, eax
loc_005C673F:
    Push(c, 0x0u);  // 005C673F push 0x00
    Push(c, c.eax);  // 005C6741 push eax
    Push(c, c.esi);  // 005C6742 push esi
    Push(c, 0x0u);  // 005C6743 push 0x00
    Push(c, 0x0u);  // 005C6745 push 0x00
    Push(c, 0x0u);  // 005C6747 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005C674F);  // 005C6749 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005C674F add esp, 0x18
    c.eax = 0xEB04625Eu;  // 005C6752 mov eax, 0xEB04625E
    Push(c, c.eax);  // 005C6757 push eax
    Push(c, c.ecx);  // 005C6758 push ecx
    c.eax = c.esp;  // 005C6759 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005C675B mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 005C675F mov [eax], esi
    CallAt(c, 0x0011E570, 0x005C6766);  // 005C6761 call 0x0011E570
    c.edx = R32(c.esp + 0x2Cu);  // 005C6766 mov edx, [esp+0x2C]
    Push(c, c.edx);  // 005C676A push edx
    CallAt(c, R32(0x922230u), 0x005C6771);  // 005C676B call [0x00922230]
    FstpF(c, c.esp + 0x28u);  // 005C6771 fstp [esp+0x28]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 005C6775 movss xmm0, dword ptr [esp+0x28]
    W32(c.esp + 0x34u, c.ebp);  // 005C677B mov [esp+0x34], ebp
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x34u));  // 005C677F addss xmm0, [esp+0x34]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 005C6785 mulss xmm0, [0x0083EB9C]
    c.esp = c.esp + 0xCu;  // 005C678D add esp, 0x0C
    c.edi = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 005C6790 cvttss2si edi, xmm0
    CallAt(c, R32(0x9223C4u), 0x005C679A);  // 005C6794 call [0x009223C4]
    c.ebx = c.eax + c.edi * 1;  // 005C679A lea ebx, [eax+edi*1]
    goto loc_005C6836;  // 005C679D jmp 0x005C6836
loc_005C67A2:
    c.eax = c.esp + 0x40u;  // 005C67A2 lea eax, [esp+0x40]
    Push(c, 0x802DA0u);  // 005C67A6 push 0x802DA0
    Push(c, c.eax);  // 005C67AB push eax
    CallAt(c, 0x0011D7C0, 0x005C67B1);  // 005C67AC call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 005C67B1 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 005C67B6 jnz 0x005C67C6
        Push(c, 0x802DA0u);  // 005C67B8 push 0x802DA0
        c.ecx = c.esp + 0x44u;  // 005C67BD lea ecx, [esp+0x44]
        CallAt(c, 0x0011DD20, 0x005C67C6);  // 005C67C1 call 0x0011DD20
    }
    CallAt(c, R32(0x9223C4u), 0x005C67CC);  // 005C67C6 call [0x009223C4]
    c.ecx = c.ebx;  // 005C67CC mov ecx, ebx
    c.ecx = c.ecx - c.eax;  // 005C67CE sub ecx, eax
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 005C67D0 cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB4Cu));  // 005C67D4 mulss xmm0, [0x0083EB4C]
    Push(c, 0x10u);  // 005C67DC push 0x10
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005C67DE movss [esp+0x30], xmm0
    CallAt(c, R32(0x922928u), 0x005C67EA);  // 005C67E4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005C67EA add esp, 0x04
    if (c.eax != 0) {  // 005C67EF jz 0x005C680A
        c.ecx = R32(c.esp + 0x2Cu);  // 005C67F1 mov ecx, [esp+0x2C]
        W32(c.eax, 0x7F4A70u);  // 005C67F5 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x181960u);  // 005C67FB mov dword ptr [eax+0x04], 0x181960
        W32(c.eax + 0x8u, c.esi);  // 005C6802 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 005C6805 mov [eax+0x0C], ecx
        goto loc_005C680C;  // 005C6808 jmp 0x005C680C
    }
    c.eax = 0u;  // 005C680A xor eax, eax
loc_005C680C:
    Push(c, 0x0u);  // 005C680C push 0x00
    Push(c, c.eax);  // 005C680E push eax
    Push(c, c.esi);  // 005C680F push esi
    Push(c, 0x0u);  // 005C6810 push 0x00
    Push(c, 0x0u);  // 005C6812 push 0x00
    Push(c, 0x0u);  // 005C6814 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005C681C);  // 005C6816 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005C681C add esp, 0x18
    c.eax = 0xEB04625Eu;  // 005C681F mov eax, 0xEB04625E
    Push(c, c.eax);  // 005C6824 push eax
    Push(c, c.ecx);  // 005C6825 push ecx
    c.eax = c.esp;  // 005C6826 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005C6828 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 005C682C mov [eax], esi
    CallAt(c, 0x0011E570, 0x005C6833);  // 005C682E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005C6833 add esp, 0x08
loc_005C6836:
    c.edx = R32(c.esp + 0x44u);  // 005C6836 mov edx, [esp+0x44]
    Push(c, c.edx);  // 005C683A push edx
    CallAt(c, R32(0x922210u), 0x005C6841);  // 005C683B call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005C6841 add esp, 0x04
    if (c.eax != 0) goto loc_005C6638;  // 005C6846 jnz 0x005C6638
loc_005C684C:
    c.ecx = c.esp + 0x40u;  // 005C684C lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005C6850 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C685D);  // 005C6858 call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 005C685D mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 005C6861 pop edi
    c.esi = Pop(c);  // 005C6862 pop esi
    c.ebp = Pop(c);  // 005C6863 pop ebp
    W32(c.fs_base, c.ecx);  // 005C6864 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005C686B pop ebx
    c.esp = c.esp + 0x2Cu;  // 005C686C add esp, 0x2C
    return Ret(c);  // 005C686F ret
}

// BroLvl_gela_RandomBoneHits_3 (005C7CA0): calls DynArray_ReserveString_PROLOGUE, DynArray_ReserveString_PROLOGUE ("Bip01 R Thigh"), DynArray_ReserveString_PROLOGUE ("Bip01 Head"), DynArray_ReserveString_PROLOGUE ("Bip01 L Thigh"), DynArray_ReserveString_PROLOGUE ("Bip01 Pelvis"), DynArray_ReserveString_PROLOGUE ("Bip01 R Forearm"), the script interface's Scr_RandomInt ("Bip01 L Clavicle"), the script interface's Scr_RandomInt, DynArray_ReserveString_PROLOGUE, the script interface's GScr_GetTagOrigin, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, Scr_Free; in an SEH frame, its script strings released
void BroLvl_gela_RandomBoneHits_3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005C7CA0 push 0xFFFFFFFF
    Push(c, 0x34F95Bu);  // 005C7CA2 push 0x34F95B
    c.eax = R32(c.fs_base);  // 005C7CA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C7CAD push eax
    W32(c.fs_base, c.esp);  // 005C7CAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 005C7CB5 sub esp, 0x18
    Push(c, c.ebx);  // 005C7CB8 push ebx
    Push(c, c.ebp);  // 005C7CB9 push ebp
    c.ebp = 0u;  // 005C7CBA xor ebp, ebp
    Push(c, c.esi);  // 005C7CBC push esi
    Push(c, c.edi);  // 005C7CBD push edi
    W32(c.esp + 0x10u, c.ebp);  // 005C7CBE mov [esp+0x10], ebp
    W32(c.esp + 0x14u, c.ebp);  // 005C7CC2 mov [esp+0x14], ebp
    W32(c.esp + 0x18u, c.ebp);  // 005C7CC6 mov [esp+0x18], ebp
    Push(c, 0x4u);  // 005C7CCA push 0x04
    Push(c, 0x1u);  // 005C7CCC push 0x01
    c.ecx = c.esp + 0x18u;  // 005C7CCE lea ecx, [esp+0x18]
    W32(c.esp + 0x38u, c.ebp);  // 005C7CD2 mov [esp+0x38], ebp
    CallAt(c, 0x0045C2E0, 0x005C7CDB);  // 005C7CD6 call 0x0045C2E0
    c.edi = R32(c.esp + 0x10u);  // 005C7CDB mov edi, [esp+0x10]
    Push(c, 0x83C69Cu);  // 005C7CDF push 0x83C69C
    c.ecx = c.edi;  // 005C7CE4 mov ecx, edi
    CallAt(c, 0x0011DD20, 0x005C7CEB);  // 005C7CE6 call 0x0011DD20
    if (R32(c.esp + 0x18u) <= 0x1u) {  // 005C7CF0 jnbe 0x005C7D03
        Push(c, 0x5u);  // 005C7CF2 push 0x05
        Push(c, 0x2u);  // 005C7CF4 push 0x02
        c.ecx = c.esp + 0x18u;  // 005C7CF6 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x005C7CFF);  // 005C7CFA call 0x0045C2E0
        c.edi = R32(c.esp + 0x10u);  // 005C7CFF mov edi, [esp+0x10]
    }
    c.ecx = c.edi + 0x4u;  // 005C7D03 lea ecx, [edi+0x04]
    Push(c, 0x83C714u);  // 005C7D06 push 0x83C714
    CallAt(c, 0x0011DD20, 0x005C7D10);  // 005C7D0B call 0x0011DD20
    if (R32(c.esp + 0x18u) <= 0x2u) {  // 005C7D15 jnbe 0x005C7D28
        Push(c, 0x6u);  // 005C7D17 push 0x06
        Push(c, 0x3u);  // 005C7D19 push 0x03
        c.ecx = c.esp + 0x18u;  // 005C7D1B lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x005C7D24);  // 005C7D1F call 0x0045C2E0
        c.edi = R32(c.esp + 0x10u);  // 005C7D24 mov edi, [esp+0x10]
    }
    c.ecx = c.edi + 0x8u;  // 005C7D28 lea ecx, [edi+0x08]
    Push(c, 0x83C6BCu);  // 005C7D2B push 0x83C6BC
    CallAt(c, 0x0011DD20, 0x005C7D35);  // 005C7D30 call 0x0011DD20
    if (R32(c.esp + 0x18u) <= 0x3u) {  // 005C7D3A jnbe 0x005C7D4D
        Push(c, 0x7u);  // 005C7D3C push 0x07
        Push(c, 0x4u);  // 005C7D3E push 0x04
        c.ecx = c.esp + 0x18u;  // 005C7D40 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x005C7D49);  // 005C7D44 call 0x0045C2E0
        c.edi = R32(c.esp + 0x10u);  // 005C7D49 mov edi, [esp+0x10]
    }
    c.ecx = c.edi + 0xCu;  // 005C7D4D lea ecx, [edi+0x0C]
    Push(c, 0x832A30u);  // 005C7D50 push 0x832A30
    CallAt(c, 0x0011DD20, 0x005C7D5A);  // 005C7D55 call 0x0011DD20
    if (R32(c.esp + 0x18u) <= 0x4u) {  // 005C7D5F jnbe 0x005C7D72
        Push(c, 0x8u);  // 005C7D61 push 0x08
        Push(c, 0x5u);  // 005C7D63 push 0x05
        c.ecx = c.esp + 0x18u;  // 005C7D65 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x005C7D6E);  // 005C7D69 call 0x0045C2E0
        c.edi = R32(c.esp + 0x10u);  // 005C7D6E mov edi, [esp+0x10]
    }
    c.ecx = c.edi + 0x10u;  // 005C7D72 lea ecx, [edi+0x10]
    Push(c, 0x83C6CCu);  // 005C7D75 push 0x83C6CC
    CallAt(c, 0x0011DD20, 0x005C7D7F);  // 005C7D7A call 0x0011DD20
    if (R32(c.esp + 0x18u) <= 0x5u) {  // 005C7D84 jnbe 0x005C7D97
        Push(c, 0x9u);  // 005C7D86 push 0x09
        Push(c, 0x6u);  // 005C7D88 push 0x06
        c.ecx = c.esp + 0x18u;  // 005C7D8A lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x005C7D93);  // 005C7D8E call 0x0045C2E0
        c.edi = R32(c.esp + 0x10u);  // 005C7D93 mov edi, [esp+0x10]
    }
    c.ecx = c.edi + 0x14u;  // 005C7D97 lea ecx, [edi+0x14]
    Push(c, 0x7F9D10u);  // 005C7D9A push 0x7F9D10
    CallAt(c, 0x0011DD20, 0x005C7DA4);  // 005C7D9F call 0x0011DD20
    c.eax = R32(c.esp + 0x3Cu);  // 005C7DA4 mov eax, [esp+0x3C]
    Push(c, c.eax);  // 005C7DA8 push eax
    CallAt(c, R32(0x92222Cu), 0x005C7DAF);  // 005C7DA9 call [0x0092222C]
    c.ebx = R32(c.esp + 0x3Cu);  // 005C7DAF mov ebx, [esp+0x3C]
    c.ecx = 0u;  // 005C7DB3 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 005C7DB5 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 005C7DBA setnle cl
    W32(c.esp + 0x3Cu, c.eax);  // 005C7DBD mov [esp+0x3C], eax
    c.eax = c.ecx;  // 005C7DC1 mov eax, ecx
    if (c.eax == c.ebp) goto loc_005C7E91;  // 005C7DC5 jz 0x005C7E91
    goto loc_005C7DD0;  // 005C7DCB jmp 0x005C7DD0
loc_005C7DD0:
    Push(c, 0x6u);  // 005C7DD0 push 0x06
    CallAt(c, R32(0x92222Cu), 0x005C7DD8);  // 005C7DD2 call [0x0092222C]
    c.esi = c.eax;  // 005C7DD8 mov esi, eax
    c.eax = R32(c.esp + 0x1Cu);  // 005C7DDA mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 005C7DDE add esp, 0x04
    if (c.esi >= c.eax) {  // 005C7DE3 jb 0x005C7DFA
        c.edx = c.esi + 0x4u;  // 005C7DE5 lea edx, [esi+0x04]
        Push(c, c.edx);  // 005C7DE8 push edx
        c.eax = c.esi + 0x1u;  // 005C7DE9 lea eax, [esi+0x01]
        Push(c, c.eax);  // 005C7DEC push eax
        c.ecx = c.esp + 0x18u;  // 005C7DED lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x005C7DF6);  // 005C7DF1 call 0x0045C2E0
        c.edi = R32(c.esp + 0x10u);  // 005C7DF6 mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 005C7DFA movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.edi + c.esi * 4;  // 005C7E02 lea eax, [edi+esi*4]
    Push(c, c.eax);  // 005C7E05 push eax
    c.ecx = c.esp + 0x20u;  // 005C7E06 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005C7E0A push ecx
    Push(c, c.ebx);  // 005C7E0B push ebx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005C7E0C movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005C7E12 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005C7E18 movss [esp+0x30], xmm0
    CallAt(c, R32(0x92261Cu), 0x005C7E24);  // 005C7E1E call [0x0092261C]
    Push(c, 0x18u);  // 005C7E24 push 0x18
    CallAt(c, R32(0x922928u), 0x005C7E2C);  // 005C7E26 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 005C7E2C add esp, 0x10
    if (c.eax != 0) {  // 005C7E31 jz 0x005C7E5C
        c.ecx = R32(c.esp + 0x1Cu);  // 005C7E33 mov ecx, [esp+0x1C]
        c.edx = c.eax + 0xCu;  // 005C7E37 lea edx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 005C7E3A mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x5BDAA0u);  // 005C7E40 mov dword ptr [eax+0x04], 0x5BDAA0
        W32(c.eax + 0x8u, c.ebx);  // 005C7E47 mov [eax+0x08], ebx
        W32(c.edx, c.ecx);  // 005C7E4A mov [edx], ecx
        c.ecx = R32(c.esp + 0x20u);  // 005C7E4C mov ecx, [esp+0x20]
        W32(c.edx + 0x4u, c.ecx);  // 005C7E50 mov [edx+0x04], ecx
        c.ecx = R32(c.esp + 0x24u);  // 005C7E53 mov ecx, [esp+0x24]
        W32(c.edx + 0x8u, c.ecx);  // 005C7E57 mov [edx+0x08], ecx
        goto loc_005C7E5E;  // 005C7E5A jmp 0x005C7E5E
    }
    c.eax = 0u;  // 005C7E5C xor eax, eax
loc_005C7E5E:
    Push(c, 0x0u);  // 005C7E5E push 0x00
    Push(c, c.eax);  // 005C7E60 push eax
    Push(c, c.ebx);  // 005C7E61 push ebx
    Push(c, 0x0u);  // 005C7E62 push 0x00
    Push(c, 0x0u);  // 005C7E64 push 0x00
    Push(c, 0x0u);  // 005C7E66 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005C7E6E);  // 005C7E68 call [0x0092216C]
    c.edx = R32(c.esp + 0x58u);  // 005C7E6E mov edx, [esp+0x58]
    Push(c, c.edx);  // 005C7E72 push edx
    CallAt(c, 0x0011E4F0, 0x005C7E78);  // 005C7E73 call 0x0011E4F0
    c.edx = R32(c.esp + 0x58u);  // 005C7E78 mov edx, [esp+0x58]
    c.esp = c.esp + 0x1Cu;  // 005C7E7C add esp, 0x1C
    c.ebp = c.ebp + 1u;  // 005C7E7F inc ebp
    c.eax = 0u;  // 005C7E80 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) < int32_t(c.edx)) ? 1u : 0u);  // 005C7E84 setl al
    if (c.eax != 0) goto loc_005C7DD0;  // 005C7E89 jnz 0x005C7DD0
    c.ebp = 0u;  // 005C7E8F xor ebp, ebp
loc_005C7E91:
    c.xmm[0] = X86Xmm{};  // 005C7E91 xorps xmm0, xmm0
    Push(c, c.ebx);  // 005C7E94 push ebx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005C7E95 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005C7E9B movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005C7EA1 movss [esp+0x28], xmm0
    CallAt(c, R32(0x922B90u), 0x005C7EAD);  // 005C7EA7 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 005C7EAD add eax, 0x64
    W32(c.esp + 0x40u, c.eax);  // 005C7EB0 mov [esp+0x40], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 005C7EB4 fild [esp+0x40]
    c.eax = c.esp + 0x20u;  // 005C7EB8 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005C7EBC push eax
    FstpF(c, c.esp + 0x44u);  // 005C7EBD fstp [esp+0x44]
    c.ecx = R32(c.esp + 0x44u);  // 005C7EC1 mov ecx, [esp+0x44]
    Push(c, c.ecx);  // 005C7EC5 push ecx
    Push(c, c.ebx);  // 005C7EC6 push ebx
    CallAt(c, R32(0x922558u), 0x005C7ECD);  // 005C7EC7 call [0x00922558]
    c.esp = c.esp + 0x10u;  // 005C7ECD add esp, 0x10
    ua = c.edi; ub = c.ebp;
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 005C7ED2 mov dword ptr [esp+0x30], 0xFFFFFFFF
    if (ua == ub) goto loc_005C7F07;  // 005C7EDA jz 0x005C7F07
    c.edx = R32(c.esp + 0x18u);  // 005C7EDC mov edx, [esp+0x18]
    c.ebx = c.edi + c.edx * 4;  // 005C7EE0 lea ebx, [edi+edx*4]
    ua = c.edi; ub = c.ebx;
    c.esi = c.edi;  // 005C7EE5 mov esi, edi
    if (ua == ub) goto loc_005C7EFE;  // 005C7EE7 jz 0x005C7EFE
    c.esp = c.esp;  // 005C7EE9 lea esp, [esp]
loc_005C7EF0:
    c.ecx = c.esi;  // 005C7EF0 mov ecx, esi
    CallAt(c, 0x0011D640, 0x005C7EF7);  // 005C7EF2 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 005C7EF7 add esi, 0x04
    if (c.esi != c.ebx) goto loc_005C7EF0;  // 005C7EFC jnz 0x005C7EF0
loc_005C7EFE:
    Push(c, c.edi);  // 005C7EFE push edi
    CallAt(c, 0x002F5E10, 0x005C7F04);  // 005C7EFF call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 005C7F04 add esp, 0x04
loc_005C7F07:
    c.ecx = R32(c.esp + 0x28u);  // 005C7F07 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 005C7F0B pop edi
    c.esi = Pop(c);  // 005C7F0C pop esi
    c.ebp = Pop(c);  // 005C7F0D pop ebp
    W32(c.fs_base, c.ecx);  // 005C7F0E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005C7F15 pop ebx
    c.esp = c.esp + 0x24u;  // 005C7F16 add esp, 0x24
    return Ret(c);  // 005C7F19 ret
}

// BroLvl_gela_DynArray_Resize_IsSentient_trig_evnt02_kcheck220 (005CAE2D): calls DynArray_Resize, the script interface's GScr_IsSentient, DynArray_ReserveInt0_PROLOGUE, DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, BroLvl_gela_DelayedTriggerOff_Wait_5C30F0 ("trig_evnt02_kcheck220"), the script interface's Scr_SetObjectiveState ("done"), Scr_HashName ("obj 1 - mg nest cleared"), the script interface's Scr_QueueNotify, BroLvl_gela_SetFriendlyChain, the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_ALC_05_ClearUp"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("BAN_BLO_DEN_HaDidjasee"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("BAN_DEN_BLO_Nevermissa"), Scr_Free (2 times) (notify hashes 0x9BCFE79F, 0xFFFFFFFF); sets to 1 the byte +0x38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_DynArray_Resize_IsSentient_trig_evnt02_kcheck220(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 005CAE2D lea ecx, [ecx]
loc_005CAE30:
    c.ecx = c.esi - 0x1u;  // 005CAE30 lea ecx, [esi-0x01]
    if (c.ecx < c.eax) {  // 005CAE35 jnb 0x005CAE3F
        c.eax = R32(c.esp + 0x18u);  // 005CAE37 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 005CAE3B add eax, edi
        goto loc_005CAE54;  // 005CAE3D jmp 0x005CAE54
    }
    c.ecx = c.esi + 0x3u;  // 005CAE3F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CAE42 push ecx
    Push(c, c.esi);  // 005CAE43 push esi
    c.ecx = c.esp + 0x20u;  // 005CAE44 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005CAE4D);  // 005CAE48 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 005CAE4D mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 005CAE51 lea eax, [edi+edx*1]
loc_005CAE54:
    c.eax = R32(c.eax);  // 005CAE54 mov eax, [eax]
    Push(c, c.eax);  // 005CAE56 push eax
    CallAt(c, R32(0x922220u), 0x005CAE5D);  // 005CAE57 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 005CAE5D add esp, 0x04
    if (c.eax == 0) goto loc_005CAEC4;  // 005CAE62 jz 0x005CAEC4
    c.ecx = R32(c.esp + 0x2Cu);  // 005CAE64 mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 005CAE68 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 005CAE6D jnb 0x005CAE78
        c.eax = R32(c.esp + 0x24u);  // 005CAE6F mov eax, [esp+0x24]
        c.ebp = c.edi + c.eax * 1;  // 005CAE73 lea ebp, [edi+eax*1]
        goto loc_005CAE8D;  // 005CAE76 jmp 0x005CAE8D
    }
    c.ecx = c.esi + 0x3u;  // 005CAE78 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CAE7B push ecx
    Push(c, c.esi);  // 005CAE7C push esi
    c.ecx = c.esp + 0x2Cu;  // 005CAE7D lea ecx, [esp+0x2C]
    CallAt(c, 0x0045D480, 0x005CAE86);  // 005CAE81 call 0x0045D480
    c.edx = R32(c.esp + 0x24u);  // 005CAE86 mov edx, [esp+0x24]
    c.ebp = c.edi + c.edx * 1;  // 005CAE8A lea ebp, [edi+edx*1]
loc_005CAE8D:
    c.ecx = R32(c.esp + 0x20u);  // 005CAE8D mov ecx, [esp+0x20]
    c.eax = c.esi - 0x1u;  // 005CAE91 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 005CAE96 jnb 0x005CAEA0
        c.eax = R32(c.esp + 0x18u);  // 005CAE98 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 005CAE9C add eax, edi
        goto loc_005CAEB5;  // 005CAE9E jmp 0x005CAEB5
    }
    c.ecx = c.esi + 0x3u;  // 005CAEA0 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CAEA3 push ecx
    Push(c, c.esi);  // 005CAEA4 push esi
    c.ecx = c.esp + 0x20u;  // 005CAEA5 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005CAEAE);  // 005CAEA9 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 005CAEAE mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 005CAEB2 lea eax, [edi+edx*1]
loc_005CAEB5:
    c.eax = R32(c.eax);  // 005CAEB5 mov eax, [eax]
    Push(c, c.ebp);  // 005CAEB7 push ebp
    Push(c, c.eax);  // 005CAEB8 push eax
    CallAt(c, R32(0x922688u), 0x005CAEBF);  // 005CAEB9 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005CAEBF add esp, 0x08
    c.ebp = 0u;  // 005CAEC2 xor ebp, ebp
loc_005CAEC4:
    c.eax = R32(c.esp + 0x20u);  // 005CAEC4 mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 005CAEC8 inc esi
    c.edx = 0u;  // 005CAEC9 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 005CAECB lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005CAECE add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 005CAED3 setl dl
    c.ecx = c.edx;  // 005CAED6 mov ecx, edx
    if (c.ecx != c.ebp) goto loc_005CAE30;  // 005CAEDA jnz 0x005CAE30
    Push(c, c.ecx);  // 005CAEE0 push ecx
    c.ecx = c.esp;  // 005CAEE1 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005CAEE3 mov [esp+0x18], esp
    Push(c, 0x80A720u);  // 005CAEE7 push 0x80A720
    CallAt(c, 0x0011EB50, 0x005CAEF1);  // 005CAEEC call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005CAEF6);  // 005CAEF1 call 0x005C30F0
    c.esp = c.esp + 0x4u;  // 005CAEF6 add esp, 0x04
    Push(c, 0x83AE34u);  // 005CAEF9 push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 005CAEFE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CAF07);  // 005CAF02 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 005CAF07 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005CAF0B push eax
    Push(c, 0x4u);  // 005CAF0C push 0x04
    W8(c.esp + 0x40u, uint8_t(0x6u));  // 005CAF0E mov byte ptr [esp+0x40], 0x06
    CallAt(c, R32(0x9222BCu), 0x005CAF19);  // 005CAF13 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 005CAF19 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005CAF1C lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005CAF20 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x005CAF29);  // 005CAF24 call 0x0011D640
    c.esi = R32(0x921EBCu);  // 005CAF29 mov esi, [0x00921EBC]
    if (c.esi != c.ebp) {  // 005CAF31 jz 0x005CAF38
        c.esi = c.esi + 0x4u;  // 005CAF33 add esi, 0x04
        goto loc_005CAF3A;  // 005CAF36 jmp 0x005CAF3A
    }
    c.esi = 0u;  // 005CAF38 xor esi, esi
loc_005CAF3A:
    c.ecx = c.esp + 0x14u;  // 005CAF3A lea ecx, [esp+0x14]
    Push(c, 0x808C88u);  // 005CAF3E push 0x808C88
    Push(c, c.ecx);  // 005CAF43 push ecx
    CallAt(c, 0x0011D890, 0x005CAF49);  // 005CAF44 call 0x0011D890
    c.eax = R32(c.eax);  // 005CAF49 mov eax, [eax]
    c.ecx = R32(c.esi);  // 005CAF4B mov ecx, [esi]
    Push(c, c.eax);  // 005CAF4D push eax
    Push(c, c.ecx);  // 005CAF4E push ecx
    CallAt(c, R32(0x9221A4u), 0x005CAF55);  // 005CAF4F call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 005CAF55 add esp, 0x0C
    c.ecx = c.esp;  // 005CAF58 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005CAF5A mov [esp+0x18], esp
    Push(c, 0x834B14u);  // 005CAF5E push 0x834B14
    CallAt(c, 0x0011EB50, 0x005CAF68);  // 005CAF63 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005CAF6D);  // 005CAF68 call 0x005BD570
    c.esp = c.esp + 0x4u;  // 005CAF6D add esp, 0x04
    Push(c, 0x80A708u);  // 005CAF70 push 0x80A708
    c.ecx = c.esp + 0x18u;  // 005CAF75 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CAF7E);  // 005CAF79 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005CAF7E mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005CAF84 mov eax, [edx+0x864]
    Push(c, c.ebp);  // 005CAF8A push ebp
    Push(c, 0x9BCFE79Fu);  // 005CAF8B push 0x9BCFE79F
    c.ecx = c.esp + 0x1Cu;  // 005CAF90 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005CAF94 push ecx
    Push(c, c.eax);  // 005CAF95 push eax
    W8(c.esp + 0x48u, uint8_t(0x7u));  // 005CAF96 mov byte ptr [esp+0x48], 0x07
    CallAt(c, R32(0x92220Cu), 0x005CAFA1);  // 005CAF9B call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CAFA1 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005CAFA4 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005CAFA8 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x005CAFB1);  // 005CAFAC call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005CAFB1 mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005CAFB7 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CAFBC push eax
    Push(c, c.ecx);  // 005CAFBD push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005CAFBE mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005CAFC4 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CAFC6 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005CAFCA mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005CAFD1);  // 005CAFCC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005CAFD1 add esp, 0x08
    Push(c, 0x80A6F0u);  // 005CAFD4 push 0x80A6F0
    c.ecx = c.esp + 0x18u;  // 005CAFD9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CAFE2);  // 005CAFDD call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005CAFE2 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005CAFE8 mov eax, [edx+0x848]
    Push(c, c.ebp);  // 005CAFEE push ebp
    Push(c, 0x9BCFE79Fu);  // 005CAFEF push 0x9BCFE79F
    c.ecx = c.esp + 0x1Cu;  // 005CAFF4 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005CAFF8 push ecx
    Push(c, c.eax);  // 005CAFF9 push eax
    W8(c.esp + 0x48u, uint8_t(0x8u));  // 005CAFFA mov byte ptr [esp+0x48], 0x08
    CallAt(c, R32(0x92220Cu), 0x005CB005);  // 005CAFFF call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CB005 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005CB008 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005CB00C mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x005CB015);  // 005CB010 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005CB015 mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005CB01B mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CB020 push eax
    Push(c, c.ecx);  // 005CB021 push ecx
    c.ecx = R32(c.edx + 0x848u);  // 005CB022 mov ecx, [edx+0x848]
    c.eax = c.esp;  // 005CB028 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CB02A mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005CB02E mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005CB035);  // 005CB030 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005CB035 add esp, 0x08
    Push(c, 0x80A6D8u);  // 005CB038 push 0x80A6D8
    c.ecx = c.esp + 0x18u;  // 005CB03D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CB046);  // 005CB041 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005CB046 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x8B8u);  // 005CB04C mov eax, [edx+0x8B8]
    Push(c, c.ebp);  // 005CB052 push ebp
    Push(c, 0x9BCFE79Fu);  // 005CB053 push 0x9BCFE79F
    c.ecx = c.esp + 0x1Cu;  // 005CB058 lea ecx, [esp+0x1C]
    W8(c.esp + 0x40u, uint8_t(0x9u));  // 005CB05C mov byte ptr [esp+0x40], 0x09
    Push(c, c.ecx);  // 005CB061 push ecx
    Push(c, c.eax);  // 005CB062 push eax
    CallAt(c, R32(0x92220Cu), 0x005CB069);  // 005CB063 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CB069 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005CB06C lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005CB070 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x005CB079);  // 005CB074 call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 005CB079 mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 005CB07F mov byte ptr [esp+0x38], 0x01
    if (ua != ub) {  // 005CB084 jz 0x005CB08F
        Push(c, c.eax);  // 005CB086 push eax
        CallAt(c, 0x002F5E10, 0x005CB08C);  // 005CB087 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005CB08C add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 005CB08F mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005CB095 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 005CB09D jz 0x005CB0A8
        Push(c, c.eax);  // 005CB09F push eax
        CallAt(c, 0x002F5E10, 0x005CB0A5);  // 005CB0A0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005CB0A5 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 005CB0A8 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 005CB0AC pop edi
    c.esi = Pop(c);  // 005CB0AD pop esi
    c.ebp = Pop(c);  // 005CB0AE pop ebp
    W32(c.fs_base, c.ecx);  // 005CB0AF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005CB0B6 pop ebx
    c.esp = c.esp + 0x2Cu;  // 005CB0B7 add esp, 0x2C
    return Ret(c);  // 005CB0BA ret
}

// BroLvl_gela_DynArray_Resize_IsAI_trig_evnt02_kcheck250 (005CC68D): calls DynArray_Resize, the script interface's GScr_IsAI, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Mission_StartThread13D650, BroLvl_gela_SetFriendlyChain, DynArray_Resize, the script interface's Ent_SetSightFlags, BroLvl_gela_DelayedTriggerOff_Wait_5C30F0 ("trig_evnt02_kcheck250"), the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_MVT_04_LetsGo"), Scr_WaitTill, BroLvl_gela_ObjectiveThread, BroLvl_gela_SetFriendlyChain, Scr_Free; sets to 1 the byte +0x8D0 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_DynArray_Resize_IsAI_trig_evnt02_kcheck250(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 005CC68D lea ecx, [ecx]
loc_005CC690:
    c.ebp = c.esi - 0x1u;  // 005CC690 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 005CC695 jnb 0x005CC69F
        c.eax = R32(c.esp + 0x1Cu);  // 005CC697 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 005CC69B add eax, edi
        goto loc_005CC6B4;  // 005CC69D jmp 0x005CC6B4
    }
    c.ecx = c.esi + 0x3u;  // 005CC69F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CC6A2 push ecx
    Push(c, c.esi);  // 005CC6A3 push esi
    c.ecx = c.esp + 0x24u;  // 005CC6A4 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005CC6AD);  // 005CC6A8 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 005CC6AD mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 005CC6B1 lea eax, [edi+edx*1]
loc_005CC6B4:
    c.eax = R32(c.eax);  // 005CC6B4 mov eax, [eax]
    Push(c, c.eax);  // 005CC6B6 push eax
    CallAt(c, R32(0x92221Cu), 0x005CC6BD);  // 005CC6B7 call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 005CC6BD add esp, 0x04
    if (c.eax == 0) goto loc_005CC754;  // 005CC6C2 jz 0x005CC754
    c.xmm[0] = X86Xmm{};  // 005CC6C8 xorps xmm0, xmm0
    ua = c.ebp; ub = R32(c.esp + 0x24u);
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005CC6CF movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005CC6D5 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005CC6DB movss [esp+0x3C], xmm0
    if (ua < ub) {  // 005CC6E1 jnb 0x005CC6EB
        c.eax = R32(c.esp + 0x1Cu);  // 005CC6E3 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 005CC6E7 add eax, edi
        goto loc_005CC700;  // 005CC6E9 jmp 0x005CC700
    }
    c.ecx = c.esi + 0x3u;  // 005CC6EB lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CC6EE push ecx
    Push(c, c.esi);  // 005CC6EF push esi
    c.ecx = c.esp + 0x24u;  // 005CC6F0 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005CC6F9);  // 005CC6F4 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 005CC6F9 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 005CC6FD lea eax, [edi+edx*1]
loc_005CC700:
    c.eax = R32(c.eax);  // 005CC700 mov eax, [eax]
    Push(c, c.eax);  // 005CC702 push eax
    CallAt(c, R32(0x922B90u), 0x005CC709);  // 005CC703 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 005CC709 add eax, 0x64
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005CC70C cvtsi2ss xmm0, eax
    c.eax = R32(c.esp + 0x28u);  // 005CC710 mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 005CC714 add esp, 0x04
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005CC719 movss [esp+0x18], xmm0
    if (ua < ub) {  // 005CC71F jnb 0x005CC72A
        c.ecx = R32(c.esp + 0x1Cu);  // 005CC721 mov ecx, [esp+0x1C]
        c.eax = c.edi + c.ecx * 1;  // 005CC725 lea eax, [edi+ecx*1]
        goto loc_005CC73E;  // 005CC728 jmp 0x005CC73E
    }
    c.edx = c.esi + 0x3u;  // 005CC72A lea edx, [esi+0x03]
    Push(c, c.edx);  // 005CC72D push edx
    Push(c, c.esi);  // 005CC72E push esi
    c.ecx = c.esp + 0x24u;  // 005CC72F lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005CC738);  // 005CC733 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 005CC738 mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi;  // 005CC73C add eax, edi
loc_005CC73E:
    c.edx = R32(c.esp + 0x18u);  // 005CC73E mov edx, [esp+0x18]
    c.eax = R32(c.eax);  // 005CC742 mov eax, [eax]
    c.ecx = c.esp + 0x34u;  // 005CC744 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005CC748 push ecx
    Push(c, c.edx);  // 005CC749 push edx
    Push(c, c.eax);  // 005CC74A push eax
    CallAt(c, R32(0x922558u), 0x005CC751);  // 005CC74B call [0x00922558]
    c.esp = c.esp + 0xCu;  // 005CC751 add esp, 0x0C
loc_005CC754:
    c.ecx = R32(c.esp + 0x24u);  // 005CC754 mov ecx, [esp+0x24]
    c.esi = c.esi + 1u;  // 005CC758 inc esi
    c.edx = 0u;  // 005CC759 xor edx, edx
    c.eax = c.esi - 0x1u;  // 005CC75B lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005CC75E add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 005CC763 setl dl
    c.eax = c.edx;  // 005CC766 mov eax, edx
    if (c.eax != 0) goto loc_005CC690;  // 005CC76A jnz 0x005CC690
    c.ebp = 0u;  // 005CC770 xor ebp, ebp
    Push(c, c.ecx);  // 005CC772 push ecx
    c.ecx = c.esp;  // 005CC773 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CC775 mov [esp+0x1C], esp
    Push(c, 0x922E90u);  // 005CC779 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x005CC783);  // 005CC77E call 0x0011D5E0
    Push(c, c.ecx);  // 005CC783 push ecx
    c.eax = c.esp;  // 005CC784 mov eax, esp
    W32(c.eax, 0x1u);  // 005CC786 mov dword ptr [eax], 0x01
    W32(c.esp + 0x20u, c.esp);  // 005CC78C mov [esp+0x20], esp
    Push(c, c.ecx);  // 005CC790 push ecx
    c.eax = c.esp;  // 005CC791 mov eax, esp
    W32(c.eax, 0x1u);  // 005CC793 mov dword ptr [eax], 0x01
    W32(c.esp + 0x24u, c.esp);  // 005CC799 mov [esp+0x24], esp
    Push(c, c.ecx);  // 005CC79D push ecx
    c.eax = c.esp;  // 005CC79E mov eax, esp
    W32(c.eax, 0x2u);  // 005CC7A0 mov dword ptr [eax], 0x02
    W32(c.esp + 0x28u, c.esp);  // 005CC7A6 mov [esp+0x28], esp
    Push(c, c.ecx);  // 005CC7AA push ecx
    c.eax = c.esp;  // 005CC7AB mov eax, esp
    W32(c.eax, 0x1u);  // 005CC7AD mov dword ptr [eax], 0x01
    W32(c.esp + 0x2Cu, c.esp);  // 005CC7B3 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 005CC7B7 push ecx
    c.eax = c.esp;  // 005CC7B8 mov eax, esp
    W32(c.eax, 0x3u);  // 005CC7BA mov dword ptr [eax], 0x03
    W32(c.esp + 0x30u, c.esp);  // 005CC7C0 mov [esp+0x30], esp
    Push(c, c.ecx);  // 005CC7C4 push ecx
    c.ecx = R32(0x921EBCu);  // 005CC7C5 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x7F8u);  // 005CC7CB mov edx, [ecx+0x7F8]
    c.eax = c.esp;  // 005CC7D1 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005CC7D3 mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 005CC7D7 mov [eax], edx
    CallAt(c, 0x00145000, 0x005CC7DE);  // 005CC7D9 call 0x00145000
    c.esp = c.esp + 0x18u;  // 005CC7DE add esp, 0x18
    c.ecx = c.esp;  // 005CC7E1 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CC7E3 mov [esp+0x1C], esp
    Push(c, 0x834AE8u);  // 005CC7E7 push 0x834AE8
    CallAt(c, 0x0011EB50, 0x005CC7F1);  // 005CC7EC call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005CC7F6);  // 005CC7F1 call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005CC7F6 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005CC7FB mov ecx, [eax+0x8B4]
    c.edx = 0u;  // 005CC801 xor edx, edx
    c.esp = c.esp + 0x4u;  // 005CC803 add esp, 0x04
    c.esi = 0u;  // 005CC806 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 005CC80A setnle dl
    c.ecx = c.edx;  // 005CC80D mov ecx, edx
    if (c.ecx == c.ebp) goto loc_005CC862;  // 005CC811 jz 0x005CC862
loc_005CC813:
    c.edi = c.eax + 0x8ACu;  // 005CC813 lea edi, [eax+0x8AC]
    if (c.esi < R32(c.edi + 0x8u)) {  // 005CC81C jnb 0x005CC825
        c.eax = R32(c.edi);  // 005CC81E mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005CC820 lea eax, [eax+esi*4]
        goto loc_005CC839;  // 005CC823 jmp 0x005CC839
    }
    c.eax = c.esi + 0x1u;  // 005CC825 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005CC828 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005CC82B push ecx
    Push(c, c.eax);  // 005CC82C push eax
    c.ecx = c.edi;  // 005CC82D mov ecx, edi
    CallAt(c, 0x00015A90, 0x005CC834);  // 005CC82F call 0x00015A90
    c.edx = R32(c.edi);  // 005CC834 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005CC836 lea eax, [edx+esi*4]
loc_005CC839:
    c.eax = R32(c.eax);  // 005CC839 mov eax, [eax]
    Push(c, c.ebp);  // 005CC83B push ebp
    Push(c, 0x1u);  // 005CC83C push 0x01
    Push(c, c.ebp);  // 005CC83E push ebp
    Push(c, c.eax);  // 005CC83F push eax
    CallAt(c, R32(0x9223A0u), 0x005CC846);  // 005CC840 call [0x009223A0]
    c.eax = R32(0x921EBCu);  // 005CC846 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005CC84B mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x10u;  // 005CC851 add esp, 0x10
    c.edx = 0u;  // 005CC854 xor edx, edx
    c.esi = c.esi + 1u;  // 005CC856 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005CC859 setl dl
    c.ecx = c.edx;  // 005CC85C mov ecx, edx
    if (c.ecx != c.ebp) goto loc_005CC813;  // 005CC860 jnz 0x005CC813
loc_005CC862:
    Push(c, c.ecx);  // 005CC862 push ecx
    c.ecx = c.esp;  // 005CC863 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CC865 mov [esp+0x1C], esp
    Push(c, 0x80A93Cu);  // 005CC869 push 0x80A93C
    CallAt(c, 0x0011EB50, 0x005CC873);  // 005CC86E call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005CC878);  // 005CC873 call 0x005C30F0
    c.esp = c.esp + 0x4u;  // 005CC878 add esp, 0x04
    Push(c, 0x80A924u);  // 005CC87B push 0x80A924
    c.ecx = c.esp + 0x1Cu;  // 005CC880 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005CC889);  // 005CC884 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005CC889 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005CC88E mov eax, [eax+0x864]
    Push(c, c.ebp);  // 005CC894 push ebp
    Push(c, 0x9BCFE79Fu);  // 005CC895 push 0x9BCFE79F
    c.ecx = c.esp + 0x20u;  // 005CC89A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005CC89E push ecx
    Push(c, c.eax);  // 005CC89F push eax
    W8(c.esp + 0x64u, uint8_t(0x6u));  // 005CC8A0 mov byte ptr [esp+0x64], 0x06
    CallAt(c, R32(0x92220Cu), 0x005CC8AB);  // 005CC8A5 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CC8AB add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005CC8AE lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 005CC8B2 mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011D640, 0x005CC8BC);  // 005CC8B7 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005CC8BC mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005CC8C2 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CC8C7 push eax
    Push(c, c.ecx);  // 005CC8C8 push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005CC8C9 mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005CC8CF mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CC8D1 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005CC8D5 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005CC8DC);  // 005CC8D7 call 0x0011E570
    c.edx = R32(0x921EBCu);  // 005CC8DC mov edx, [0x00921EBC]
    W8(c.edx + 0x8D0u, uint8_t(0x1u));  // 005CC8E2 mov byte ptr [edx+0x8D0], 0x01
    c.eax = R32(0x921EBCu);  // 005CC8E9 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005CC8EE add esp, 0x08
    if (c.eax != c.ebp) {  // 005CC8F3 jz 0x005CC8FA
        c.ecx = c.eax + 0x4u;  // 005CC8F5 lea ecx, [eax+0x04]
        goto loc_005CC8FC;  // 005CC8F8 jmp 0x005CC8FC
    }
    c.ecx = 0u;  // 005CC8FA xor ecx, ecx
loc_005CC8FC:
    Push(c, c.ecx);  // 005CC8FC push ecx
    c.eax = c.esp;  // 005CC8FD mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005CC8FF mov [esp+0x18], esp
    Push(c, c.ecx);  // 005CC903 push ecx
    W32(c.eax, 0x4u);  // 005CC904 mov dword ptr [eax], 0x04
    c.ecx = R32(c.ecx);  // 005CC90A mov ecx, [ecx]
    c.eax = c.esp;  // 005CC90C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CC90E mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005CC912 mov [eax], ecx
    CallAt(c, 0x005BCA20, 0x005CC919);  // 005CC914 call 0x005BCA20
    c.esp = c.esp + 0x4u;  // 005CC919 add esp, 0x04
    c.ecx = c.esp;  // 005CC91C mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005CC91E mov [esp+0x18], esp
    Push(c, 0x809390u);  // 005CC922 push 0x809390
    CallAt(c, 0x0011EB50, 0x005CC92C);  // 005CC927 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005CC931);  // 005CC92C call 0x005BD570
    c.eax = R32(c.esp + 0x20u);  // 005CC931 mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 005CC935 add esp, 0x04
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 005CC93A mov dword ptr [esp+0x54], 0xFFFFFFFF
    if (ua != ub) {  // 005CC942 jz 0x005CC94D
        Push(c, c.eax);  // 005CC944 push eax
        CallAt(c, 0x002F5E10, 0x005CC94A);  // 005CC945 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005CC94A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 005CC94D mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 005CC951 pop edi
    c.esi = Pop(c);  // 005CC952 pop esi
    c.ebp = Pop(c);  // 005CC953 pop ebp
    W32(c.fs_base, c.ecx);  // 005CC954 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005CC95B pop ebx
    c.esp = c.esp + 0x48u;  // 005CC95C add esp, 0x48
    return Ret(c);  // 005CC95F ret
}

// BroLvl_gela_EndOnString_GetEntArray_stop_gliders (005CEA20): calls Scr_EndOnString ("stop gliders"), the script interface's GScr_GetEntArray ("pos_event4_glider_begin_"), DynArray_Resize, the script interface's GScr_GetEntArray ("pos_event4_glider_end_"), DynArray_Resize, the script interface's GScr_FindZone ("gela_dyn_vehicles2"), the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject, the script interface's Scr_RandomIntRange, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait; sets to 1 the bytes +0x38, +0x38, +0x38, +0x38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_EndOnString_GetEntArray_stop_gliders(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005CEA20 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005CEA26 push 0xFFFFFFFF
    Push(c, 0x350129u);  // 005CEA28 push 0x350129
    Push(c, c.eax);  // 005CEA2D push eax
    c.eax = R32(0x921EBCu);  // 005CEA2E mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005CEA33 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 005CEA3A sub esp, 0x20
    Push(c, c.ebx);  // 005CEA3D push ebx
    Push(c, c.ebp);  // 005CEA3E push ebp
    Push(c, c.esi);  // 005CEA3F push esi
    Push(c, c.edi);  // 005CEA40 push edi
    c.edi = 0u;  // 005CEA41 xor edi, edi
    if (c.eax != c.edi) {  // 005CEA45 jz 0x005CEA4C
        c.ecx = c.eax + 0x4u;  // 005CEA47 lea ecx, [eax+0x04]
        goto loc_005CEA4E;  // 005CEA4A jmp 0x005CEA4E
    }
    c.ecx = 0u;  // 005CEA4C xor ecx, ecx
loc_005CEA4E:
    Push(c, 0x80ADE8u);  // 005CEA4E push 0x80ADE8
    Push(c, c.ecx);  // 005CEA53 push ecx
    c.ecx = R32(c.ecx);  // 005CEA54 mov ecx, [ecx]
    c.eax = c.esp;  // 005CEA56 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CEA58 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005CEA5C mov [eax], ecx
    CallAt(c, 0x0011D930, 0x005CEA63);  // 005CEA5E call 0x0011D930
    c.ebx = 0u;  // 005CEA63 xor ebx, ebx
    c.esp = c.esp + 0x8u;  // 005CEA65 add esp, 0x08
    W32(c.esp + 0x24u, c.ebx);  // 005CEA68 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.edi);  // 005CEA6C mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 005CEA70 mov [esp+0x2C], edi
    c.ebp = 0u;  // 005CEA74 xor ebp, ebp
    W32(c.esp + 0x38u, c.edi);  // 005CEA76 mov [esp+0x38], edi
    W32(c.esp + 0x18u, c.ebp);  // 005CEA7A mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 005CEA7E mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 005CEA82 mov [esp+0x20], edi
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 005CEA86 mov byte ptr [esp+0x38], 0x01
    c.esi = 0u;  // 005CEA8B xor esi, esi
    goto loc_005CEA91;  // 005CEA8D jmp 0x005CEA91
loc_005CEA8F:
    c.edi = 0u;  // 005CEA8F xor edi, edi
loc_005CEA91:
    Push(c, c.esi);  // 005CEA91 push esi
    c.edx = c.esp + 0x14u;  // 005CEA92 lea edx, [esp+0x14]
    Push(c, 0x80ADCCu);  // 005CEA96 push 0x80ADCC
    Push(c, c.edx);  // 005CEA9B push edx
    CallAt(c, 0x0011A7D0, 0x005CEAA1);  // 005CEA9C call 0x0011A7D0
    Push(c, c.edi);  // 005CEAA1 push edi
    Push(c, c.edi);  // 005CEAA2 push edi
    Push(c, c.edi);  // 005CEAA3 push edi
    Push(c, 0xD786B4Cu);  // 005CEAA4 push 0xD786B4C
    Push(c, c.eax);  // 005CEAA9 push eax
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 005CEAAA mov byte ptr [esp+0x58], 0x02
    CallAt(c, R32(0x9221C4u), 0x005CEAB5);  // 005CEAAF call [0x009221C4]
    c.edi = c.eax;  // 005CEAB5 mov edi, eax
    c.eax = R32(c.esp + 0x4Cu);  // 005CEAB7 mov eax, [esp+0x4C]
    c.esp = c.esp + 0x20u;  // 005CEABB add esp, 0x20
    if (c.esi >= c.eax) {  // 005CEAC0 jb 0x005CEAD7
        c.eax = c.esi + 0x4u;  // 005CEAC2 lea eax, [esi+0x04]
        Push(c, c.eax);  // 005CEAC5 push eax
        c.ecx = c.esi + 0x1u;  // 005CEAC6 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 005CEAC9 push ecx
        c.ecx = c.esp + 0x2Cu;  // 005CEACA lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005CEAD3);  // 005CEACE call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 005CEAD3 mov ebx, [esp+0x24]
    }
    c.ecx = c.esp + 0x10u;  // 005CEAD7 lea ecx, [esp+0x10]
    W32(c.ebx + c.esi * 4, c.edi);  // 005CEADB mov [ebx+esi*4], edi
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 005CEADE mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x005CEAE8);  // 005CEAE3 call 0x0011D640
    Push(c, c.esi);  // 005CEAE8 push esi
    c.edx = c.esp + 0x18u;  // 005CEAE9 lea edx, [esp+0x18]
    Push(c, 0x80ADB4u);  // 005CEAED push 0x80ADB4
    Push(c, c.edx);  // 005CEAF2 push edx
    CallAt(c, 0x0011A7D0, 0x005CEAF8);  // 005CEAF3 call 0x0011A7D0
    Push(c, 0x0u);  // 005CEAF8 push 0x00
    Push(c, 0x0u);  // 005CEAFA push 0x00
    Push(c, 0x0u);  // 005CEAFC push 0x00
    Push(c, 0xD786B4Cu);  // 005CEAFE push 0xD786B4C
    Push(c, c.eax);  // 005CEB03 push eax
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 005CEB04 mov byte ptr [esp+0x58], 0x03
    CallAt(c, R32(0x9221C4u), 0x005CEB0F);  // 005CEB09 call [0x009221C4]
    c.edi = c.eax;  // 005CEB0F mov edi, eax
    c.eax = R32(c.esp + 0x40u);  // 005CEB11 mov eax, [esp+0x40]
    c.esp = c.esp + 0x20u;  // 005CEB15 add esp, 0x20
    if (c.esi >= c.eax) {  // 005CEB1A jb 0x005CEB31
        c.eax = c.esi + 0x4u;  // 005CEB1C lea eax, [esi+0x04]
        Push(c, c.eax);  // 005CEB1F push eax
        c.ecx = c.esi + 0x1u;  // 005CEB20 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 005CEB23 push ecx
        c.ecx = c.esp + 0x20u;  // 005CEB24 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005CEB2D);  // 005CEB28 call 0x00015A90
        c.ebp = R32(c.esp + 0x18u);  // 005CEB2D mov ebp, [esp+0x18]
    }
    c.ecx = c.esp + 0x14u;  // 005CEB31 lea ecx, [esp+0x14]
    W32(c.ebp + c.esi * 4, c.edi);  // 005CEB35 mov [ebp+esi*4], edi
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 005CEB39 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x005CEB43);  // 005CEB3E call 0x0011D640
    c.esi = c.esi + 1u;  // 005CEB43 inc esi
    c.eax = 0u;  // 005CEB44 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x3u)) ? 1u : 0u);  // 005CEB49 setl al
    if (c.eax != 0) goto loc_005CEA8F;  // 005CEB4E jnz 0x005CEA8F
    goto loc_005CEB60;  // 005CEB54 jmp 0x005CEB60
loc_005CEB60:
    Push(c, 0x808F34u);  // 005CEB60 push 0x808F34
    c.ecx = c.esp + 0x14u;  // 005CEB65 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CEB6E);  // 005CEB69 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 005CEB6E lea edx, [esp+0x10]
    Push(c, c.edx);  // 005CEB72 push edx
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 005CEB73 mov byte ptr [esp+0x3C], 0x04
    CallAt(c, R32(0x922494u), 0x005CEB7E);  // 005CEB78 call [0x00922494]
    c.edi = c.eax;  // 005CEB7E mov edi, eax
    Push(c, 0x0u);  // 005CEB80 push 0x00
    Push(c, c.edi);  // 005CEB82 push edi
    CallAt(c, R32(0x9224A4u), 0x005CEB89);  // 005CEB83 call [0x009224A4]
    Push(c, c.edi);  // 005CEB89 push edi
    CallAt(c, 0x0011E780, 0x005CEB8F);  // 005CEB8A call 0x0011E780
    c.esp = c.esp + 0x10u;  // 005CEB8F add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CEB92 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 005CEB96 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x005CEBA0);  // 005CEB9B call 0x0011D640
    c.eax = R32(c.esp + 0x48u);  // 005CEBA0 mov eax, [esp+0x48]
    c.ecx = R32(c.esp + 0x44u);  // 005CEBA4 mov ecx, [esp+0x44]
    Push(c, c.eax);  // 005CEBA8 push eax
    Push(c, c.ecx);  // 005CEBA9 push ecx
    CallAt(c, R32(0x922234u), 0x005CEBB0);  // 005CEBAA call [0x00922234]
    c.esp = c.esp + 0x8u;  // 005CEBB0 add esp, 0x08
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 005CEBB3 sub eax, 0x00
    if (ua != ub) {  // 005CEBB6 jz 0x005CEC91
        c.eax = c.eax - 1u;  // 005CEBBC dec eax
        if (c.eax != 0) {  // 005CEBBD jz 0x005CEC2F
            c.eax = c.eax - 1u;  // 005CEBBF dec eax
            if (c.eax != 0) goto loc_005CED04;  // 005CEBC0 jnz 0x005CED04
            c.eax = R32(c.esp + 0x20u);  // 005CEBC6 mov eax, [esp+0x20]
            c.esi = 0x2u;  // 005CEBCA mov esi, 0x02
            if (c.eax <= c.esi) {  // 005CEBD1 jnbe 0x005CEBE4
                Push(c, 0x6u);  // 005CEBD3 push 0x06
                Push(c, 0x3u);  // 005CEBD5 push 0x03
                c.ecx = c.esp + 0x20u;  // 005CEBD7 lea ecx, [esp+0x20]
                CallAt(c, 0x00015A90, 0x005CEBE0);  // 005CEBDB call 0x00015A90
                c.ebp = R32(c.esp + 0x18u);  // 005CEBE0 mov ebp, [esp+0x18]
            }
            if (R32(c.esp + 0x2Cu) <= c.esi) {  // 005CEBE8 jnbe 0x005CEBFB
                Push(c, 0x6u);  // 005CEBEA push 0x06
                Push(c, 0x3u);  // 005CEBEC push 0x03
                c.ecx = c.esp + 0x2Cu;  // 005CEBEE lea ecx, [esp+0x2C]
                CallAt(c, 0x00015A90, 0x005CEBF7);  // 005CEBF2 call 0x00015A90
                c.ebx = R32(c.esp + 0x24u);  // 005CEBF7 mov ebx, [esp+0x24]
            }
            c.esi = R32(c.ebx + 0x8u);  // 005CEBFB mov esi, [ebx+0x08]
            Push(c, 0x14u);  // 005CEBFE push 0x14
            CallAt(c, R32(0x922928u), 0x005CEC06);  // 005CEC00 call [0x00922928]
            c.esp = c.esp + 0x4u;  // 005CEC06 add esp, 0x04
            if (c.eax == 0) goto loc_005CECEF;  // 005CEC0B jz 0x005CECEF
            W32(c.eax, 0x808BE8u);  // 005CEC11 mov dword ptr [eax], 0x808BE8
            W32(c.eax + 0x4u, 0x5BFE40u);  // 005CEC17 mov dword ptr [eax+0x04], 0x5BFE40
            W32(c.eax + 0x8u, c.esi);  // 005CEC1E mov [eax+0x08], esi
            c.edx = R32(c.ebp + 0x8u);  // 005CEC21 mov edx, [ebp+0x08]
            W32(c.eax + 0xCu, c.edx);  // 005CEC24 mov [eax+0x0C], edx
            W32(c.eax + 0x10u, c.edi);  // 005CEC27 mov [eax+0x10], edi
            goto loc_005CECF1;  // 005CEC2A jmp 0x005CECF1
        }
        c.eax = R32(c.esp + 0x20u);  // 005CEC2F mov eax, [esp+0x20]
        c.esi = 0x1u;  // 005CEC33 mov esi, 0x01
        if (c.eax <= c.esi) {  // 005CEC3A jnbe 0x005CEC4D
            Push(c, 0x5u);  // 005CEC3C push 0x05
            Push(c, 0x2u);  // 005CEC3E push 0x02
            c.ecx = c.esp + 0x20u;  // 005CEC40 lea ecx, [esp+0x20]
            CallAt(c, 0x00015A90, 0x005CEC49);  // 005CEC44 call 0x00015A90
            c.ebp = R32(c.esp + 0x18u);  // 005CEC49 mov ebp, [esp+0x18]
        }
        if (R32(c.esp + 0x2Cu) <= c.esi) {  // 005CEC51 jnbe 0x005CEC64
            Push(c, 0x5u);  // 005CEC53 push 0x05
            Push(c, 0x2u);  // 005CEC55 push 0x02
            c.ecx = c.esp + 0x2Cu;  // 005CEC57 lea ecx, [esp+0x2C]
            CallAt(c, 0x00015A90, 0x005CEC60);  // 005CEC5B call 0x00015A90
            c.ebx = R32(c.esp + 0x24u);  // 005CEC60 mov ebx, [esp+0x24]
        }
        c.esi = R32(c.ebx + 0x4u);  // 005CEC64 mov esi, [ebx+0x04]
        Push(c, 0x14u);  // 005CEC67 push 0x14
        CallAt(c, R32(0x922928u), 0x005CEC6F);  // 005CEC69 call [0x00922928]
        c.esp = c.esp + 0x4u;  // 005CEC6F add esp, 0x04
        if (c.eax == 0) goto loc_005CECEF;  // 005CEC74 jz 0x005CECEF
        W32(c.eax, 0x808BE8u);  // 005CEC76 mov dword ptr [eax], 0x808BE8
        W32(c.eax + 0x4u, 0x5BFE40u);  // 005CEC7C mov dword ptr [eax+0x04], 0x5BFE40
        W32(c.eax + 0x8u, c.esi);  // 005CEC83 mov [eax+0x08], esi
        c.ecx = R32(c.ebp + 0x4u);  // 005CEC86 mov ecx, [ebp+0x04]
        W32(c.eax + 0xCu, c.ecx);  // 005CEC89 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edi);  // 005CEC8C mov [eax+0x10], edi
        goto loc_005CECF1;  // 005CEC8F jmp 0x005CECF1
    }
    c.eax = R32(c.esp + 0x20u);  // 005CEC91 mov eax, [esp+0x20]
    if (int32_t(c.eax) == 0) {  // 005CEC97 jnbe 0x005CECAA
        Push(c, 0x4u);  // 005CEC99 push 0x04
        Push(c, 0x1u);  // 005CEC9B push 0x01
        c.ecx = c.esp + 0x20u;  // 005CEC9D lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005CECA6);  // 005CECA1 call 0x00015A90
        c.ebp = R32(c.esp + 0x18u);  // 005CECA6 mov ebp, [esp+0x18]
    }
    c.eax = R32(c.esp + 0x2Cu);  // 005CECAA mov eax, [esp+0x2C]
    if (int32_t(c.eax) == 0) {  // 005CECB0 jnbe 0x005CECC3
        Push(c, 0x4u);  // 005CECB2 push 0x04
        Push(c, 0x1u);  // 005CECB4 push 0x01
        c.ecx = c.esp + 0x2Cu;  // 005CECB6 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005CECBF);  // 005CECBA call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 005CECBF mov ebx, [esp+0x24]
    }
    c.esi = R32(c.ebx);  // 005CECC3 mov esi, [ebx]
    Push(c, 0x14u);  // 005CECC5 push 0x14
    CallAt(c, R32(0x922928u), 0x005CECCD);  // 005CECC7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005CECCD add esp, 0x04
    if (c.eax == 0) goto loc_005CECEF;  // 005CECD2 jz 0x005CECEF
    W32(c.eax, 0x808BE8u);  // 005CECD4 mov dword ptr [eax], 0x808BE8
    W32(c.eax + 0x4u, 0x5BFE40u);  // 005CECDA mov dword ptr [eax+0x04], 0x5BFE40
    W32(c.eax + 0x8u, c.esi);  // 005CECE1 mov [eax+0x08], esi
    c.edx = R32(c.ebp);  // 005CECE4 mov edx, [ebp]
    W32(c.eax + 0xCu, c.edx);  // 005CECE7 mov [eax+0x0C], edx
    W32(c.eax + 0x10u, c.edi);  // 005CECEA mov [eax+0x10], edi
    goto loc_005CECF1;  // 005CECED jmp 0x005CECF1
loc_005CECEF:
    c.eax = 0u;  // 005CECEF xor eax, eax
loc_005CECF1:
    Push(c, 0x0u);  // 005CECF1 push 0x00
    Push(c, c.eax);  // 005CECF3 push eax
    Push(c, c.esi);  // 005CECF4 push esi
    Push(c, 0x0u);  // 005CECF5 push 0x00
    Push(c, 0x0u);  // 005CECF7 push 0x00
    Push(c, 0x0u);  // 005CECF9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005CED01);  // 005CECFB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005CED01 add esp, 0x18
loc_005CED04:
    c.eax = R32(c.esp + 0x4Cu);  // 005CED04 mov eax, [esp+0x4C]
    Push(c, c.eax);  // 005CED08 push eax
    CallAt(c, 0x0011E4F0, 0x005CED0E);  // 005CED09 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005CED0E add esp, 0x04
    goto loc_005CEB60;  // 005CED11 jmp 0x005CEB60
}

// BroLvl_gela_Event8SideBattle (005D0DF0): calls Scr_GetEntArray ("event8_side_battle"), DynArray_Resize, the script interface's GScr_ForceSpawn, DynArray_Resize (2 times), the script interface's ScrEnt_SetHealth, DynArray_Resize, the script interface's GScr_IsAI, DynArray_Resize, ScrWait_NotifyName ("finished spawning"), DynArray_Resize, ScrCall_ScrEnt_GetTargetname, Scr_Free ("event8_side_allies"), Scr_Free; sets to 1 the byte +0x48 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_Event8SideBattle(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D0DF0 push 0xFFFFFFFF
    Push(c, 0x350473u);  // 005D0DF2 push 0x350473
    c.eax = R32(c.fs_base);  // 005D0DF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D0DFD push eax
    W32(c.fs_base, c.esp);  // 005D0DFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 005D0E05 sub esp, 0x20
    Push(c, c.ebx);  // 005D0E08 push ebx
    Push(c, c.ebp);  // 005D0E09 push ebp
    c.ebp = 0u;  // 005D0E0A xor ebp, ebp
    Push(c, c.esi);  // 005D0E0C push esi
    Push(c, c.edi);  // 005D0E0D push edi
    W32(c.esp + 0x24u, c.ebp);  // 005D0E0E mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 005D0E12 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 005D0E16 mov [esp+0x2C], ebp
    Push(c, 0x80B21Cu);  // 005D0E1A push 0x80B21C
    c.ecx = c.esp + 0x14u;  // 005D0E1F lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.ebp);  // 005D0E23 mov [esp+0x3C], ebp
    CallAt(c, 0x0011EB50, 0x005D0E2C);  // 005D0E27 call 0x0011EB50
    Push(c, c.ebp);  // 005D0E2C push ebp
    c.ecx = c.esp + 0x28u;  // 005D0E2D lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005D0E31 push ecx
    c.eax = 0x2D36ED4Eu;  // 005D0E32 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005D0E37 push eax
    c.edx = c.esp + 0x1Cu;  // 005D0E38 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005D0E3C push edx
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 005D0E3D mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011F5D0, 0x005D0E47);  // 005D0E42 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D0E47 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005D0E4A lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 005D0E4E mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x005D0E58);  // 005D0E53 call 0x0011D640
    c.ebx = 0u;  // 005D0E58 xor ebx, ebx
    W32(c.esp + 0x18u, c.ebx);  // 005D0E5A mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebp);  // 005D0E5E mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 005D0E62 mov [esp+0x20], ebp
    c.ecx = R32(c.esp + 0x2Cu);  // 005D0E66 mov ecx, [esp+0x2C]
    c.eax = 0u;  // 005D0E6A xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 005D0E6E setnle al
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 005D0E71 mov byte ptr [esp+0x38], 0x02
    if (c.eax == c.ebp) goto loc_005D0FEE;  // 005D0E78 jz 0x005D0FEE
    c.esi = 0x1u;  // 005D0E7E mov esi, 0x01
loc_005D0E83:
    c.edi = c.esi - 0x1u;  // 005D0E83 lea edi, [esi-0x01]
    if (c.edi < c.ecx) {  // 005D0E88 jnb 0x005D0E92
        c.eax = R32(c.esp + 0x24u);  // 005D0E8A mov eax, [esp+0x24]
        c.eax = c.eax + c.ebp;  // 005D0E8E add eax, ebp
        goto loc_005D0EA7;  // 005D0E90 jmp 0x005D0EA7
    }
    c.ecx = c.esi + 0x3u;  // 005D0E92 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005D0E95 push ecx
    Push(c, c.esi);  // 005D0E96 push esi
    c.ecx = c.esp + 0x2Cu;  // 005D0E97 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x005D0EA0);  // 005D0E9B call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 005D0EA0 mov edx, [esp+0x24]
    c.eax = c.edx + c.ebp * 1;  // 005D0EA4 lea eax, [edx+ebp*1]
loc_005D0EA7:
    c.eax = R32(c.eax);  // 005D0EA7 mov eax, [eax]
    Push(c, 0x0u);  // 005D0EA9 push 0x00
    Push(c, c.eax);  // 005D0EAB push eax
    CallAt(c, R32(0x922520u), 0x005D0EB2);  // 005D0EAC call [0x00922520]
    W32(c.esp + 0x18u, c.eax);  // 005D0EB2 mov [esp+0x18], eax
    c.eax = R32(c.esp + 0x28u);  // 005D0EB6 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 005D0EBA add esp, 0x08
    if (c.edi >= c.eax) {  // 005D0EBF jb 0x005D0ED3
        c.eax = c.esi + 0x3u;  // 005D0EC1 lea eax, [esi+0x03]
        Push(c, c.eax);  // 005D0EC4 push eax
        Push(c, c.esi);  // 005D0EC5 push esi
        c.ecx = c.esp + 0x20u;  // 005D0EC6 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005D0ECF);  // 005D0ECA call 0x00015A90
        c.ebx = R32(c.esp + 0x18u);  // 005D0ECF mov ebx, [esp+0x18]
    }
    c.ecx = R32(c.esp + 0x10u);  // 005D0ED3 mov ecx, [esp+0x10]
    c.edi = c.ebx + c.ebp * 1;  // 005D0ED7 lea edi, [ebx+ebp*1]
    c.eax = c.edi;  // 005D0EDA mov eax, edi
    W32(c.eax, c.ecx);  // 005D0EDC mov [eax], ecx
    c.ecx = R32(c.esp + 0x20u);  // 005D0EDE mov ecx, [esp+0x20]
    c.eax = c.esi - 0x1u;  // 005D0EE2 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 005D0EE7 jb 0x005D0EFE
        c.edx = c.esi + 0x3u;  // 005D0EE9 lea edx, [esi+0x03]
        Push(c, c.edx);  // 005D0EEC push edx
        Push(c, c.esi);  // 005D0EED push esi
        c.ecx = c.esp + 0x20u;  // 005D0EEE lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005D0EF7);  // 005D0EF2 call 0x00015A90
        c.ebx = R32(c.esp + 0x18u);  // 005D0EF7 mov ebx, [esp+0x18]
        c.edi = c.ebx + c.ebp * 1;  // 005D0EFB lea edi, [ebx+ebp*1]
    }
    c.eax = c.edi;  // 005D0EFE mov eax, edi
    c.eax = R32(c.eax);  // 005D0F00 mov eax, [eax]
    Push(c, 0x258u);  // 005D0F02 push 0x258
    Push(c, c.eax);  // 005D0F07 push eax
    CallAt(c, R32(0x922B94u), 0x005D0F0E);  // 005D0F08 call [0x00922B94]
    c.ecx = R32(c.esp + 0x28u);  // 005D0F0E mov ecx, [esp+0x28]
    c.eax = c.esi - 0x1u;  // 005D0F12 lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 005D0F15 add esp, 0x08
    if (c.eax >= c.ecx) {  // 005D0F1A jb 0x005D0F31
        c.ecx = c.esi + 0x3u;  // 005D0F1C lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 005D0F1F push ecx
        Push(c, c.esi);  // 005D0F20 push esi
        c.ecx = c.esp + 0x20u;  // 005D0F21 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005D0F2A);  // 005D0F25 call 0x00015A90
        c.ebx = R32(c.esp + 0x18u);  // 005D0F2A mov ebx, [esp+0x18]
        c.edi = c.ebx + c.ebp * 1;  // 005D0F2E lea edi, [ebx+ebp*1]
    }
    c.eax = c.edi;  // 005D0F31 mov eax, edi
    c.eax = R32(c.eax);  // 005D0F33 mov eax, [eax]
    Push(c, c.eax);  // 005D0F35 push eax
    CallAt(c, R32(0x92221Cu), 0x005D0F3C);  // 005D0F36 call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 005D0F3C add esp, 0x04
    if (c.eax == 0) goto loc_005D0FD0;  // 005D0F41 jz 0x005D0FD0
    c.ecx = R32(c.esp + 0x20u);  // 005D0F47 mov ecx, [esp+0x20]
    c.eax = c.esi - 0x1u;  // 005D0F4B lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 005D0F50 jb 0x005D0F67
        c.edx = c.esi + 0x3u;  // 005D0F52 lea edx, [esi+0x03]
        Push(c, c.edx);  // 005D0F55 push edx
        Push(c, c.esi);  // 005D0F56 push esi
        c.ecx = c.esp + 0x20u;  // 005D0F57 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005D0F60);  // 005D0F5B call 0x00015A90
        c.ebx = R32(c.esp + 0x18u);  // 005D0F60 mov ebx, [esp+0x18]
        c.edi = c.ebx + c.ebp * 1;  // 005D0F64 lea edi, [ebx+ebp*1]
    }
    Push(c, 0x7F6000u);  // 005D0F67 push 0x7F6000
    Push(c, c.ecx);  // 005D0F6C push ecx
    c.eax = c.edi;  // 005D0F6D mov eax, edi
    c.eax = R32(c.eax);  // 005D0F6F mov eax, [eax]
    c.ecx = c.esp;  // 005D0F71 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005D0F73 mov [esp+0x18], esp
    W32(c.ecx, c.eax);  // 005D0F77 mov [ecx], eax
    CallAt(c, 0x0011E750, 0x005D0F7E);  // 005D0F79 call 0x0011E750
    c.ecx = R32(c.esp + 0x28u);  // 005D0F7E mov ecx, [esp+0x28]
    c.eax = c.esi - 0x1u;  // 005D0F82 lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 005D0F85 add esp, 0x08
    if (c.eax < c.ecx) {  // 005D0F8A jnb 0x005D0F90
        c.ecx = c.edi;  // 005D0F8C mov ecx, edi
        goto loc_005D0FA5;  // 005D0F8E jmp 0x005D0FA5
    }
    c.ecx = c.esi + 0x3u;  // 005D0F90 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005D0F93 push ecx
    Push(c, c.esi);  // 005D0F94 push esi
    c.ecx = c.esp + 0x20u;  // 005D0F95 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005D0F9E);  // 005D0F99 call 0x00015A90
    c.ebx = R32(c.esp + 0x18u);  // 005D0F9E mov ebx, [esp+0x18]
    c.ecx = c.ebx + c.ebp * 1;  // 005D0FA2 lea ecx, [ebx+ebp*1]
loc_005D0FA5:
    c.edx = c.esp + 0x14u;  // 005D0FA5 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005D0FA9 push edx
    CallAt(c, 0x00119EF0, 0x005D0FAF);  // 005D0FAA call 0x00119EF0
    Push(c, 0x80B208u);  // 005D0FAF push 0x80B208
    Push(c, c.eax);  // 005D0FB4 push eax
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 005D0FB5 mov byte ptr [esp+0x40], 0x03
    CallAt(c, 0x0011D7C0, 0x005D0FBF);  // 005D0FBA call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 005D0FBF add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005D0FC2 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 005D0FC6 mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D640, 0x005D0FD0);  // 005D0FCB call 0x0011D640
loc_005D0FD0:
    c.ecx = R32(c.esp + 0x2Cu);  // 005D0FD0 mov ecx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 005D0FD4 inc esi
    c.edx = 0u;  // 005D0FD5 xor edx, edx
    c.eax = c.esi - 0x1u;  // 005D0FD7 lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 005D0FDA add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 005D0FDF setl dl
    c.eax = c.edx;  // 005D0FE2 mov eax, edx
    if (c.eax != 0) goto loc_005D0E83;  // 005D0FE6 jnz 0x005D0E83
    c.ebp = 0u;  // 005D0FEC xor ebp, ebp
loc_005D0FEE:
    ua = c.ebx; ub = c.ebp;
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 005D0FF0 mov byte ptr [esp+0x38], 0x00
    if (ua != ub) {  // 005D0FF5 jz 0x005D1000
        Push(c, c.ebx);  // 005D0FF7 push ebx
        CallAt(c, 0x002F5E10, 0x005D0FFD);  // 005D0FF8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D0FFD add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 005D1000 mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005D1006 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 005D100E jz 0x005D1019
        Push(c, c.eax);  // 005D1010 push eax
        CallAt(c, 0x002F5E10, 0x005D1016);  // 005D1011 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D1016 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 005D1019 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 005D101D pop edi
    c.esi = Pop(c);  // 005D101E pop esi
    c.ebp = Pop(c);  // 005D101F pop ebp
    W32(c.fs_base, c.ecx);  // 005D1020 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D1027 pop ebx
    c.esp = c.esp + 0x2Cu;  // 005D1028 add esp, 0x2C
    return Ret(c);  // 005D102B ret
}

// BroLvl_gela_Event3TrenchA (005D9B60): calls BroLvl_gela_DelayedTriggerOff_Wait_5C30F0 ("trig_evnt03_kcheck310"), BroLvl_gela_WaitTriggerOff ("trig_evnt03_pillboxA"), BroLvl_gela_SetFriendlyChain, BroLvl_gela_AnimGuysCall ("trig_evnt03_trenchA_pos_check2"), the script interface's GScr_PlaySoundWithNotify ("GEL_ADDL03_HAW_BrooklynPu"), Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "node_event03_trenchA_grenade"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, the script interface's GScr_GetEntArray ("pos_event03_grenade_start"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrWait_NotifyName ("detach"), Scr_Wait, the script interface's GScr_GetEntArray ("grenade_bounce", "pos_evnt03_trench_A_grenade"), the script interface's GScr_PlaySound; sets to 1 the byte +0x58 of an object it holds (the level object for a notify); threads of BroLvl_gela_AttachGrenadeModel; in an SEH frame, its script strings released
void BroLvl_gela_Event3TrenchA(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D9B60 push 0xFFFFFFFF
    Push(c, 0x350DD9u);  // 005D9B62 push 0x350DD9
    c.eax = R32(c.fs_base);  // 005D9B67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D9B6D push eax
    W32(c.fs_base, c.esp);  // 005D9B6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 005D9B75 sub esp, 0x44
    Push(c, c.ebp);  // 005D9B78 push ebp
    Push(c, c.esi);  // 005D9B79 push esi
    Push(c, c.edi);  // 005D9B7A push edi
    Push(c, c.ecx);  // 005D9B7B push ecx
    c.ecx = c.esp;  // 005D9B7C mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005D9B7E mov [esp+0x18], esp
    Push(c, 0x80BCBCu);  // 005D9B82 push 0x80BCBC
    CallAt(c, 0x0011EB50, 0x005D9B8C);  // 005D9B87 call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005D9B91);  // 005D9B8C call 0x005C30F0
    c.ecx = c.esp;  // 005D9B91 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005D9B93 mov [esp+0x18], esp
    Push(c, 0x80BCA4u);  // 005D9B97 push 0x80BCA4
    CallAt(c, 0x0011EB50, 0x005D9BA1);  // 005D9B9C call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005D9BA6);  // 005D9BA1 call 0x005BD600
    c.ecx = c.esp;  // 005D9BA6 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005D9BA8 mov [esp+0x18], esp
    Push(c, 0x80BCA0u);  // 005D9BAC push 0x80BCA0
    CallAt(c, 0x0011EB50, 0x005D9BB6);  // 005D9BB1 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005D9BBB);  // 005D9BB6 call 0x005BD570
    c.ecx = c.esp;  // 005D9BBB mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005D9BBD mov [esp+0x18], esp
    Push(c, 0x80BC80u);  // 005D9BC1 push 0x80BC80
    CallAt(c, 0x0011EB50, 0x005D9BCB);  // 005D9BC6 call 0x0011EB50
    CallAt(c, 0x005D5570, 0x005D9BD0);  // 005D9BCB call 0x005D5570
    c.esp = c.esp + 0x4u;  // 005D9BD0 add esp, 0x04
    Push(c, 0x80BC64u);  // 005D9BD3 push 0x80BC64
    c.ecx = c.esp + 0x10u;  // 005D9BD8 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005D9BE1);  // 005D9BDC call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005D9BE1 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005D9BE6 mov eax, [eax+0x864]
    c.esi = 0u;  // 005D9BEC xor esi, esi
    Push(c, c.esi);  // 005D9BEE push esi
    Push(c, 0x9BCFE79Fu);  // 005D9BEF push 0x9BCFE79F
    c.ecx = c.esp + 0x14u;  // 005D9BF4 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005D9BF8 push ecx
    Push(c, c.eax);  // 005D9BF9 push eax
    W32(c.esp + 0x68u, c.esi);  // 005D9BFA mov [esp+0x68], esi
    CallAt(c, R32(0x92220Cu), 0x005D9C04);  // 005D9BFE call [0x0092220C]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 005D9C04 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005D9C07 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005D9C0A lea ecx, [esp+0x0C]
    W32(c.esp + 0x58u, c.ebp);  // 005D9C0E mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x005D9C17);  // 005D9C12 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005D9C17 mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005D9C1D mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005D9C22 push eax
    Push(c, c.ecx);  // 005D9C23 push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005D9C24 mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005D9C2A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D9C2C mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005D9C30 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005D9C37);  // 005D9C32 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005D9C37 add esp, 0x08
    Push(c, 0x82DDA8u);  // 005D9C3A push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005D9C3F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005D9C48);  // 005D9C43 call 0x0011EB50
    Push(c, 0x80BC44u);  // 005D9C48 push 0x80BC44
    c.ecx = c.esp + 0x14u;  // 005D9C4D lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, 0x1u);  // 005D9C51 mov dword ptr [esp+0x5C], 0x01
    CallAt(c, 0x0011EB50, 0x005D9C5E);  // 005D9C59 call 0x0011EB50
    Push(c, c.esi);  // 005D9C5E push esi
    Push(c, c.esi);  // 005D9C5F push esi
    c.edx = c.esp + 0x1Cu;  // 005D9C60 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005D9C64 push edx
    c.eax = c.esp + 0x1Cu;  // 005D9C65 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005D9C69 push eax
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 005D9C6A mov byte ptr [esp+0x68], 0x02
    CallAt(c, R32(0x9221CCu), 0x005D9C75);  // 005D9C6F call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005D9C75 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0xCu, c.eax);  // 005D9C7A mov [esp+0x0C], eax
    if (ua == ub) {  // 005D9C7E jnz 0x005D9C84
        W32(c.esp + 0xCu, c.esi);  // 005D9C80 mov [esp+0x0C], esi
    }
    c.ecx = R32(0x921EBCu);  // 005D9C84 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x848u);  // 005D9C8A mov eax, [ecx+0x848]
    c.edx = c.esp + 0xCu;  // 005D9C90 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005D9C94 push edx
    Push(c, c.eax);  // 005D9C95 push eax
    CallAt(c, R32(0x922688u), 0x005D9C9C);  // 005D9C96 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005D9C9C add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005D9C9F lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 005D9CA3 mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011D640, 0x005D9CAD);  // 005D9CA8 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005D9CAD lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.ebp);  // 005D9CB1 mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x005D9CBA);  // 005D9CB5 call 0x0011D640
    c.eax = 0x32304Cu;  // 005D9CBA mov eax, 0x32304C
    Push(c, c.eax);  // 005D9CBF push eax
    Push(c, c.ecx);  // 005D9CC0 push ecx
    c.ecx = R32(0x921EBCu);  // 005D9CC1 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x848u);  // 005D9CC7 mov edx, [ecx+0x848]
    c.eax = c.esp;  // 005D9CCD mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D9CCF mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 005D9CD3 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005D9CDA);  // 005D9CD5 call 0x0011E570
    c.edi = R32(0x8C9908u);  // 005D9CDA mov edi, [0x008C9908]
    c.esp = c.esp + 0x8u;  // 005D9CE0 add esp, 0x08
    Push(c, 0x80BC28u);  // 005D9CE3 push 0x80BC28
    c.ecx = c.esp + 0x18u;  // 005D9CE8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005D9CF1);  // 005D9CEC call 0x0011EB50
    Push(c, c.esi);  // 005D9CF1 push esi
    Push(c, c.esi);  // 005D9CF2 push esi
    Push(c, c.esi);  // 005D9CF3 push esi
    c.eax = c.esp + 0x20u;  // 005D9CF4 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005D9CF8 push 0xD786B4C
    Push(c, c.eax);  // 005D9CFD push eax
    W32(c.esp + 0x6Cu, 0x3u);  // 005D9CFE mov dword ptr [esp+0x6C], 0x03
    CallAt(c, R32(0x9221C4u), 0x005D9D0C);  // 005D9D06 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D9D0C add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005D9D0F lea ecx, [esp+0x14]
    c.esi = c.eax;  // 005D9D13 mov esi, eax
    W32(c.esp + 0x58u, c.ebp);  // 005D9D15 mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x005D9D1E);  // 005D9D19 call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 005D9D1E lea ecx, [esp+0x38]
    Push(c, c.esi);  // 005D9D22 push esi
    Push(c, c.ecx);  // 005D9D23 push ecx
    CallAt(c, R32(0x922BA0u), 0x005D9D2A);  // 005D9D24 call [0x00922BA0]
    c.edx = R32(c.eax);  // 005D9D2A mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 005D9D2C mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 005D9D30 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 005D9D33 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 005D9D37 mov edx, [eax+0x08]
    c.eax = c.esp + 0x4Cu;  // 005D9D3A lea eax, [esp+0x4C]
    Push(c, c.esi);  // 005D9D3E push esi
    Push(c, c.eax);  // 005D9D3F push eax
    W32(c.esp + 0x38u, c.edx);  // 005D9D40 mov [esp+0x38], edx
    CallAt(c, R32(0x922B20u), 0x005D9D4A);  // 005D9D44 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005D9D4A mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 005D9D4C mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005D9D50 mov edx, [eax+0x04]
    c.ecx = R32(0x921EBCu);  // 005D9D53 mov ecx, [0x00921EBC]
    W32(c.esp + 0x40u, c.edx);  // 005D9D59 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 005D9D5D mov eax, [eax+0x08]
    Push(c, c.edi);  // 005D9D60 push edi
    W32(c.esp + 0x48u, c.eax);  // 005D9D61 mov [esp+0x48], eax
    c.eax = R32(c.ecx + 0x848u);  // 005D9D65 mov eax, [ecx+0x848]
    c.edx = c.esp + 0x34u;  // 005D9D6B lea edx, [esp+0x34]
    Push(c, c.edx);  // 005D9D6F push edx
    c.ecx = c.esp + 0x44u;  // 005D9D70 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 005D9D74 push ecx
    Push(c, 0x54E3B2B6u);  // 005D9D75 push 0x54E3B2B6
    Push(c, c.eax);  // 005D9D7A push eax
    CallAt(c, R32(0x9224C0u), 0x005D9D81);  // 005D9D7B call [0x009224C0]
    c.eax = R32(0x921EBCu);  // 005D9D81 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x24u;  // 005D9D86 add esp, 0x24
    if (c.eax != 0) {  // 005D9D8B jz 0x005D9D92
        c.eax = c.eax + 0x4u;  // 005D9D8D add eax, 0x04
        goto loc_005D9D94;  // 005D9D90 jmp 0x005D9D94
    }
    c.eax = 0u;  // 005D9D92 xor eax, eax
loc_005D9D94:
    c.esi = R32(c.eax);  // 005D9D94 mov esi, [eax]
    Push(c, 0xCu);  // 005D9D96 push 0x0C
    CallAt(c, R32(0x922928u), 0x005D9D9E);  // 005D9D98 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D9D9E add esp, 0x04
    if (c.eax != 0) {  // 005D9DA3 jz 0x005D9DB7
        W32(c.eax, 0x7F5BA0u);  // 005D9DA5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BF3E0u);  // 005D9DAB mov dword ptr [eax+0x04], 0x5BF3E0
        W32(c.eax + 0x8u, c.esi);  // 005D9DB2 mov [eax+0x08], esi
        goto loc_005D9DB9;  // 005D9DB5 jmp 0x005D9DB9
    }
    c.eax = 0u;  // 005D9DB7 xor eax, eax
loc_005D9DB9:
    Push(c, 0x0u);  // 005D9DB9 push 0x00
    Push(c, c.eax);  // 005D9DBB push eax
    Push(c, c.esi);  // 005D9DBC push esi
    Push(c, 0x0u);  // 005D9DBD push 0x00
    Push(c, 0x0u);  // 005D9DBF push 0x00
    Push(c, 0x0u);  // 005D9DC1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D9DC9);  // 005D9DC3 call [0x0092216C]
    c.edx = R32(0x921EBCu);  // 005D9DC9 mov edx, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005D9DCF add esp, 0x18
    Push(c, 0x800B1Cu);  // 005D9DD2 push 0x800B1C
    Push(c, c.ecx);  // 005D9DD7 push ecx
    c.ecx = R32(c.edx + 0x848u);  // 005D9DD8 mov ecx, [edx+0x848]
    c.eax = c.esp;  // 005D9DDE mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D9DE0 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005D9DE4 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x005D9DEB);  // 005D9DE6 call 0x0011E750
    Push(c, 0x3F400000u);  // 005D9DEB push 0x3F400000
    CallAt(c, 0x0011E4F0, 0x005D9DF5);  // 005D9DF0 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 005D9DF5 add esp, 0x0C
    Push(c, 0x80BC18u);  // 005D9DF8 push 0x80BC18
    c.ecx = c.esp + 0x20u;  // 005D9DFD lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005D9E06);  // 005D9E01 call 0x0011EB50
    Push(c, 0x80BBFCu);  // 005D9E06 push 0x80BBFC
    c.ecx = c.esp + 0x1Cu;  // 005D9E0B lea ecx, [esp+0x1C]
    W32(c.esp + 0x5Cu, 0x4u);  // 005D9E0F mov dword ptr [esp+0x5C], 0x04
    CallAt(c, 0x0011EB50, 0x005D9E1C);  // 005D9E17 call 0x0011EB50
    Push(c, 0x0u);  // 005D9E1C push 0x00
    Push(c, 0x0u);  // 005D9E1E push 0x00
    Push(c, 0x0u);  // 005D9E20 push 0x00
    c.edx = c.esp + 0x24u;  // 005D9E22 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 005D9E26 push 0xD786B4C
    Push(c, c.edx);  // 005D9E2B push edx
    W8(c.esp + 0x6Cu, uint8_t(0x5u));  // 005D9E2C mov byte ptr [esp+0x6C], 0x05
    CallAt(c, R32(0x9221C4u), 0x005D9E37);  // 005D9E31 call [0x009221C4]
    Push(c, 0x0u);  // 005D9E37 push 0x00
    Push(c, 0x0u);  // 005D9E39 push 0x00
    Push(c, 0x0u);  // 005D9E3B push 0x00
    c.ecx = c.esp + 0x3Cu;  // 005D9E3D lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005D9E41 push ecx
    Push(c, c.eax);  // 005D9E42 push eax
    CallAt(c, R32(0x9221DCu), 0x005D9E49);  // 005D9E43 call [0x009221DC]
    c.esp = c.esp + 0x28u;  // 005D9E49 add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 005D9E4C lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t(0x4u));  // 005D9E50 mov byte ptr [esp+0x58], 0x04
    CallAt(c, 0x0011D640, 0x005D9E5A);  // 005D9E55 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 005D9E5A lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, c.ebp);  // 005D9E5E mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x005D9E67);  // 005D9E62 call 0x0011D640
    c.ecx = R32(c.esp + 0x50u);  // 005D9E67 mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 005D9E6B pop edi
    c.esi = Pop(c);  // 005D9E6C pop esi
    W32(c.fs_base, c.ecx);  // 005D9E6D mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 005D9E74 pop ebp
    c.esp = c.esp + 0x50u;  // 005D9E75 add esp, 0x50
    return Ret(c);  // 005D9E78 ret
}

// BroLvl_gela_Event6SideBattle (005DBAD0): calls Scr_GetEntArray ("event6_side_battle"), DynArray_Resize, the script interface's GScr_ForceSpawn, DynArray_Resize (2 times), the script interface's GScr_IsAI, DynArray_Resize, ScrWait_NotifyName ("finished spawning"), DynArray_Resize, ScrCall_ScrEnt_GetTargetname, DynArray_Resize ("event6_side_allies"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free (2 times); sets to 1 the byte +0x48 of an object it holds (the level object for a notify); threads of BroScr_MagicBulletShieldDefault, BroLvl_gela_Event6SideGuys; in an SEH frame, its script strings released
void BroLvl_gela_Event6SideBattle(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005DBAD0 push 0xFFFFFFFF
    Push(c, 0x351000u);  // 005DBAD2 push 0x351000
    c.eax = R32(c.fs_base);  // 005DBAD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DBADD push eax
    W32(c.fs_base, c.esp);  // 005DBADE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 005DBAE5 sub esp, 0x20
    Push(c, c.ebx);  // 005DBAE8 push ebx
    Push(c, c.ebp);  // 005DBAE9 push ebp
    Push(c, c.esi);  // 005DBAEA push esi
    c.esi = 0u;  // 005DBAEB xor esi, esi
    Push(c, c.edi);  // 005DBAED push edi
    W32(c.esp + 0x24u, c.esi);  // 005DBAEE mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.esi);  // 005DBAF2 mov [esp+0x28], esi
    W32(c.esp + 0x2Cu, c.esi);  // 005DBAF6 mov [esp+0x2C], esi
    Push(c, 0x80B0C8u);  // 005DBAFA push 0x80B0C8
    c.ecx = c.esp + 0x14u;  // 005DBAFF lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.esi);  // 005DBB03 mov [esp+0x3C], esi
    CallAt(c, 0x0011EB50, 0x005DBB0C);  // 005DBB07 call 0x0011EB50
    Push(c, c.esi);  // 005DBB0C push esi
    c.ecx = c.esp + 0x28u;  // 005DBB0D lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005DBB11 push ecx
    c.eax = 0x2D36ED4Eu;  // 005DBB12 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005DBB17 push eax
    c.edx = c.esp + 0x1Cu;  // 005DBB18 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005DBB1C push edx
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 005DBB1D mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011F5D0, 0x005DBB27);  // 005DBB22 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005DBB27 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005DBB2A lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 005DBB2E mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x005DBB38);  // 005DBB33 call 0x0011D640
    c.edx = 0u;  // 005DBB38 xor edx, edx
    W32(c.esp + 0x18u, c.edx);  // 005DBB3A mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.esi);  // 005DBB3E mov [esp+0x1C], esi
    W32(c.esp + 0x20u, c.esi);  // 005DBB42 mov [esp+0x20], esi
    c.ecx = R32(c.esp + 0x2Cu);  // 005DBB46 mov ecx, [esp+0x2C]
    c.eax = 0u;  // 005DBB4A xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);  // 005DBB4E setnle al
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 005DBB51 mov byte ptr [esp+0x38], 0x02
    if (c.eax == c.esi) goto loc_005DBD4E;  // 005DBB58 jz 0x005DBD4E
    c.ebp = 0u;  // 005DBB5E xor ebp, ebp
    c.edi = 0x1u;  // 005DBB60 mov edi, 0x01
loc_005DBB65:
    c.ebx = c.edi - 0x1u;  // 005DBB65 lea ebx, [edi-0x01]
    if (c.ebx < c.ecx) {  // 005DBB6A jnb 0x005DBB74
        c.eax = R32(c.esp + 0x24u);  // 005DBB6C mov eax, [esp+0x24]
        c.eax = c.eax + c.ebp;  // 005DBB70 add eax, ebp
        goto loc_005DBB89;  // 005DBB72 jmp 0x005DBB89
    }
    c.ecx = c.edi + 0x3u;  // 005DBB74 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 005DBB77 push ecx
    Push(c, c.edi);  // 005DBB78 push edi
    c.ecx = c.esp + 0x2Cu;  // 005DBB79 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x005DBB82);  // 005DBB7D call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 005DBB82 mov edx, [esp+0x24]
    c.eax = c.edx + c.ebp * 1;  // 005DBB86 lea eax, [edx+ebp*1]
loc_005DBB89:
    c.eax = R32(c.eax);  // 005DBB89 mov eax, [eax]
    Push(c, c.esi);  // 005DBB8B push esi
    Push(c, c.eax);  // 005DBB8C push eax
    CallAt(c, R32(0x922520u), 0x005DBB93);  // 005DBB8D call [0x00922520]
    W32(c.esp + 0x18u, c.eax);  // 005DBB93 mov [esp+0x18], eax
    c.eax = R32(c.esp + 0x28u);  // 005DBB97 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 005DBB9B add esp, 0x08
    if (c.ebx < c.eax) {  // 005DBBA0 jnb 0x005DBBAB
        c.eax = R32(c.esp + 0x18u);  // 005DBBA2 mov eax, [esp+0x18]
        c.esi = c.eax + c.ebp * 1;  // 005DBBA6 lea esi, [eax+ebp*1]
        goto loc_005DBBC0;  // 005DBBA9 jmp 0x005DBBC0
    }
    c.ecx = c.edi + 0x3u;  // 005DBBAB lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 005DBBAE push ecx
    Push(c, c.edi);  // 005DBBAF push edi
    c.ecx = c.esp + 0x20u;  // 005DBBB0 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005DBBB9);  // 005DBBB4 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 005DBBB9 mov edx, [esp+0x18]
    c.esi = c.edx + c.ebp * 1;  // 005DBBBD lea esi, [edx+ebp*1]
loc_005DBBC0:
    c.eax = R32(c.esp + 0x10u);  // 005DBBC0 mov eax, [esp+0x10]
    W32(c.esi, c.eax);  // 005DBBC4 mov [esi], eax
    if (c.ebx >= R32(c.esp + 0x20u)) {  // 005DBBCA jb 0x005DBBE1
        c.ecx = c.edi + 0x3u;  // 005DBBCC lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 005DBBCF push ecx
        Push(c, c.edi);  // 005DBBD0 push edi
        c.ecx = c.esp + 0x20u;  // 005DBBD1 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005DBBDA);  // 005DBBD5 call 0x00015A90
        c.edx = R32(c.esp + 0x18u);  // 005DBBDA mov edx, [esp+0x18]
        c.esi = c.edx + c.ebp * 1;  // 005DBBDE lea esi, [edx+ebp*1]
    }
    c.eax = R32(c.esi);  // 005DBBE1 mov eax, [esi]
    Push(c, c.eax);  // 005DBBE3 push eax
    CallAt(c, R32(0x92221Cu), 0x005DBBEA);  // 005DBBE4 call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 005DBBEA add esp, 0x04
    if (c.eax == 0) goto loc_005DBD2E;  // 005DBBEF jz 0x005DBD2E
    if (c.ebx >= R32(c.esp + 0x20u)) {  // 005DBBF9 jb 0x005DBC10
        c.eax = c.edi + 0x3u;  // 005DBBFB lea eax, [edi+0x03]
        Push(c, c.eax);  // 005DBBFE push eax
        Push(c, c.edi);  // 005DBBFF push edi
        c.ecx = c.esp + 0x20u;  // 005DBC00 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005DBC09);  // 005DBC04 call 0x00015A90
        c.ecx = R32(c.esp + 0x18u);  // 005DBC09 mov ecx, [esp+0x18]
        c.esi = c.ecx + c.ebp * 1;  // 005DBC0D lea esi, [ecx+ebp*1]
    }
    c.edx = R32(c.esi);  // 005DBC10 mov edx, [esi]
    Push(c, 0x7F6000u);  // 005DBC12 push 0x7F6000
    Push(c, c.ecx);  // 005DBC17 push ecx
    c.eax = c.esp;  // 005DBC18 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005DBC1A mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 005DBC1E mov [eax], edx
    CallAt(c, 0x0011E750, 0x005DBC25);  // 005DBC20 call 0x0011E750
    c.eax = R32(c.esp + 0x28u);  // 005DBC25 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 005DBC29 add esp, 0x08
    if (c.ebx >= c.eax) {  // 005DBC2E jb 0x005DBC45
        c.eax = c.edi + 0x3u;  // 005DBC30 lea eax, [edi+0x03]
        Push(c, c.eax);  // 005DBC33 push eax
        Push(c, c.edi);  // 005DBC34 push edi
        c.ecx = c.esp + 0x20u;  // 005DBC35 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005DBC3E);  // 005DBC39 call 0x00015A90
        c.ecx = R32(c.esp + 0x18u);  // 005DBC3E mov ecx, [esp+0x18]
        c.esi = c.ecx + c.ebp * 1;  // 005DBC42 lea esi, [ecx+ebp*1]
    }
    c.edx = c.esp + 0x14u;  // 005DBC45 lea edx, [esp+0x14]
    c.ecx = c.esi;  // 005DBC49 mov ecx, esi
    Push(c, c.edx);  // 005DBC4B push edx
    CallAt(c, 0x00119EF0, 0x005DBC51);  // 005DBC4C call 0x00119EF0
    Push(c, 0x80C038u);  // 005DBC51 push 0x80C038
    Push(c, c.eax);  // 005DBC56 push eax
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 005DBC57 mov byte ptr [esp+0x40], 0x03
    CallAt(c, 0x0011D7C0, 0x005DBC61);  // 005DBC5C call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 005DBC61 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005DBC64 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005DBC68 mov bl, al
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 005DBC6A mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D640, 0x005DBC74);  // 005DBC6F call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_005DBD2E;  // 005DBC76 jz 0x005DBD2E
    c.ecx = R32(c.esp + 0x20u);  // 005DBC7C mov ecx, [esp+0x20]
    c.eax = c.edi - 0x1u;  // 005DBC80 lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 005DBC85 jb 0x005DBC9C
        c.eax = c.edi + 0x3u;  // 005DBC87 lea eax, [edi+0x03]
        Push(c, c.eax);  // 005DBC8A push eax
        Push(c, c.edi);  // 005DBC8B push edi
        c.ecx = c.esp + 0x20u;  // 005DBC8C lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005DBC95);  // 005DBC90 call 0x00015A90
        c.ecx = R32(c.esp + 0x18u);  // 005DBC95 mov ecx, [esp+0x18]
        c.esi = c.ecx + c.ebp * 1;  // 005DBC99 lea esi, [ecx+ebp*1]
    }
    c.eax = c.esi;  // 005DBC9C mov eax, esi
    c.ebx = R32(c.eax);  // 005DBC9E mov ebx, [eax]
    Push(c, 0xCu);  // 005DBCA0 push 0x0C
    CallAt(c, R32(0x922928u), 0x005DBCA8);  // 005DBCA2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DBCA8 add esp, 0x04
    if (c.eax != 0) {  // 005DBCAD jz 0x005DBCC1
        W32(c.eax, 0x7F5BA0u);  // 005DBCAF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 005DBCB5 mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.ebx);  // 005DBCBC mov [eax+0x08], ebx
        goto loc_005DBCC3;  // 005DBCBF jmp 0x005DBCC3
    }
    c.eax = 0u;  // 005DBCC1 xor eax, eax
loc_005DBCC3:
    Push(c, 0x0u);  // 005DBCC3 push 0x00
    Push(c, c.eax);  // 005DBCC5 push eax
    Push(c, c.ebx);  // 005DBCC6 push ebx
    Push(c, 0x0u);  // 005DBCC7 push 0x00
    Push(c, 0x0u);  // 005DBCC9 push 0x00
    Push(c, 0x0u);  // 005DBCCB push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DBCD3);  // 005DBCCD call [0x0092216C]
    c.ecx = R32(c.esp + 0x38u);  // 005DBCD3 mov ecx, [esp+0x38]
    c.eax = c.edi - 0x1u;  // 005DBCD7 lea eax, [edi-0x01]
    c.esp = c.esp + 0x18u;  // 005DBCDA add esp, 0x18
    if (c.eax >= c.ecx) {  // 005DBCDF jb 0x005DBCF6
        c.edx = c.edi + 0x3u;  // 005DBCE1 lea edx, [edi+0x03]
        Push(c, c.edx);  // 005DBCE4 push edx
        Push(c, c.edi);  // 005DBCE5 push edi
        c.ecx = c.esp + 0x20u;  // 005DBCE6 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005DBCEF);  // 005DBCEA call 0x00015A90
        c.eax = R32(c.esp + 0x18u);  // 005DBCEF mov eax, [esp+0x18]
        c.esi = c.eax + c.ebp * 1;  // 005DBCF3 lea esi, [eax+ebp*1]
    }
    c.esi = R32(c.esi);  // 005DBCF6 mov esi, [esi]
    Push(c, 0xCu);  // 005DBCF8 push 0x0C
    CallAt(c, R32(0x922928u), 0x005DBD00);  // 005DBCFA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DBD00 add esp, 0x04
    if (c.eax != 0) {  // 005DBD05 jz 0x005DBD19
        W32(c.eax, 0x7F5BA0u);  // 005DBD07 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5CF8E0u);  // 005DBD0D mov dword ptr [eax+0x04], 0x5CF8E0
        W32(c.eax + 0x8u, c.esi);  // 005DBD14 mov [eax+0x08], esi
        goto loc_005DBD1B;  // 005DBD17 jmp 0x005DBD1B
    }
    c.eax = 0u;  // 005DBD19 xor eax, eax
loc_005DBD1B:
    Push(c, 0x0u);  // 005DBD1B push 0x00
    Push(c, c.eax);  // 005DBD1D push eax
    Push(c, c.esi);  // 005DBD1E push esi
    Push(c, 0x0u);  // 005DBD1F push 0x00
    Push(c, 0x0u);  // 005DBD21 push 0x00
    Push(c, 0x0u);  // 005DBD23 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DBD2B);  // 005DBD25 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005DBD2B add esp, 0x18
loc_005DBD2E:
    c.ecx = R32(c.esp + 0x2Cu);  // 005DBD2E mov ecx, [esp+0x2C]
    c.edi = c.edi + 1u;  // 005DBD32 inc edi
    c.eax = 0u;  // 005DBD33 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 005DBD35 add ebp, 0x04
    c.edx = c.edi - 0x1u;  // 005DBD38 lea edx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 005DBD3D setl al
    c.esi = 0u;  // 005DBD40 xor esi, esi
    if (c.eax != 0) goto loc_005DBB65;  // 005DBD44 jnz 0x005DBB65
    c.edx = R32(c.esp + 0x18u);  // 005DBD4A mov edx, [esp+0x18]
loc_005DBD4E:
    ua = c.edx; ub = c.esi;
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 005DBD50 mov byte ptr [esp+0x38], 0x00
    if (ua != ub) {  // 005DBD55 jz 0x005DBD60
        Push(c, c.edx);  // 005DBD57 push edx
        CallAt(c, 0x002F5E10, 0x005DBD5D);  // 005DBD58 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005DBD5D add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 005DBD60 mov eax, [esp+0x24]
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005DBD66 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 005DBD6E jz 0x005DBD79
        Push(c, c.eax);  // 005DBD70 push eax
        CallAt(c, 0x002F5E10, 0x005DBD76);  // 005DBD71 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005DBD76 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 005DBD79 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 005DBD7D pop edi
    c.esi = Pop(c);  // 005DBD7E pop esi
    c.ebp = Pop(c);  // 005DBD7F pop ebp
    W32(c.fs_base, c.ecx);  // 005DBD80 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005DBD87 pop ebx
    c.esp = c.esp + 0x2Cu;  // 005DBD88 add esp, 0x2C
    return Ret(c);  // 005DBD8B ret
}

// BroLvl_gela_FriendlyFireLines (005DC7E0): calls the script interface's GScr_PlaySoundWithNotify ("SQD_BLO_FRF_04_FriendlyFi"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_KEL_FRF_01_CeaseFire"), the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_FRF_02_CeaseFirin"), Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitFrames, ScrCall_SendGameMessageBoldCStr_LIBEATOR, Scr_Wait, ScrCall_SendGameMessageBoldCStr_GELA, Scr_Wait, ScrCall_SendGameMessageBoldCStr_GELA, Scr_Wait, ScrCall_SendGameMessageBoldCStr_LIBEATOR, Scr_Wait, ScrCall_SendGameMessageBoldCStr_LIBEATOR, Scr_Wait, ScrCall_SendGameMessageBoldCStr_GELA, Scr_Wait, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Unlink (notify hashes 0xFFFFFFFF, 0x3F000000, 0x40000000, 0x40A00000, 0x41000000, 0x8C577AEA); sets to 1 the byte +0x10 of an object it holds (the level object for a notify); threads of BroLvl_gela_Event9cScene, BroScr_LetterboxFadeOn; in an SEH frame, its script strings released
void BroLvl_gela_FriendlyFireLines(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005DC7E0 push 0xFFFFFFFF
    Push(c, 0x3510ECu);  // 005DC7E2 push 0x3510EC
    c.eax = R32(c.fs_base);  // 005DC7E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DC7ED push eax
    W32(c.fs_base, c.esp);  // 005DC7EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005DC7F5 push ecx
    Push(c, c.esi);  // 005DC7F6 push esi
    Push(c, 0x7F59CCu);  // 005DC7F7 push 0x7F59CC
    c.ecx = c.esp + 0x8u;  // 005DC7FC lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005DC805);  // 005DC800 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005DC805 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x848u);  // 005DC80A mov eax, [eax+0x848]
    Push(c, 0x0u);  // 005DC810 push 0x00
    Push(c, 0x0u);  // 005DC812 push 0x00
    c.ecx = c.esp + 0xCu;  // 005DC814 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005DC818 push ecx
    Push(c, c.eax);  // 005DC819 push eax
    W32(c.esp + 0x20u, 0x0u);  // 005DC81A mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x92220Cu), 0x005DC828);  // 005DC822 call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 005DC828 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005DC82B add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005DC82E lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, c.esi);  // 005DC832 mov [esp+0x10], esi
    CallAt(c, 0x0011D640, 0x005DC83B);  // 005DC836 call 0x0011D640
    Push(c, 0x3F000000u);  // 005DC83B push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x005DC845);  // 005DC840 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005DC845 add esp, 0x04
    Push(c, 0x80C318u);  // 005DC848 push 0x80C318
    c.ecx = c.esp + 0x8u;  // 005DC84D lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005DC856);  // 005DC851 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005DC856 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005DC85C mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005DC862 push 0x00
    Push(c, 0x0u);  // 005DC864 push 0x00
    c.ecx = c.esp + 0xCu;  // 005DC866 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005DC86A push ecx
    Push(c, c.eax);  // 005DC86B push eax
    W32(c.esp + 0x20u, 0x1u);  // 005DC86C mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x92220Cu), 0x005DC87A);  // 005DC874 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005DC87A add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005DC87D lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, c.esi);  // 005DC881 mov [esp+0x10], esi
    CallAt(c, 0x0011D640, 0x005DC88A);  // 005DC885 call 0x0011D640
    Push(c, 0x40000000u);  // 005DC88A push 0x40000000
    CallAt(c, R32(0x922230u), 0x005DC895);  // 005DC88F call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005DC895 fadd [0x0083EB24]
    FstpF(c, c.esp);  // 005DC89B fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005DC8A3);  // 005DC89E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005DC8A3 add esp, 0x04
    Push(c, 0x80C2FCu);  // 005DC8A6 push 0x80C2FC
    c.ecx = c.esp + 0x8u;  // 005DC8AB lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005DC8B4);  // 005DC8AF call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005DC8B4 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005DC8BA mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005DC8C0 push 0x00
    Push(c, 0x0u);  // 005DC8C2 push 0x00
    c.ecx = c.esp + 0xCu;  // 005DC8C4 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005DC8C8 push ecx
    Push(c, c.eax);  // 005DC8C9 push eax
    W32(c.esp + 0x20u, 0x2u);  // 005DC8CA mov dword ptr [esp+0x20], 0x02
    CallAt(c, R32(0x92220Cu), 0x005DC8D8);  // 005DC8D2 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005DC8D8 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005DC8DB lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, c.esi);  // 005DC8DF mov [esp+0x10], esi
    CallAt(c, 0x0011D640, 0x005DC8E8);  // 005DC8E3 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005DC8E8 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005DC8EF jz 0x005DC8F6
        c.ecx = c.eax + 0x4u;  // 005DC8F1 lea ecx, [eax+0x04]
        goto loc_005DC8F8;  // 005DC8F4 jmp 0x005DC8F8
    }
    c.ecx = 0u;  // 005DC8F6 xor ecx, ecx
loc_005DC8F8:
    c.edx = R32(c.ecx);  // 005DC8F8 mov edx, [ecx]
    c.eax = 0x79828D77u;  // 005DC8FA mov eax, 0x79828D77
    Push(c, c.eax);  // 005DC8FF push eax
    Push(c, c.ecx);  // 005DC900 push ecx
    c.eax = c.esp;  // 005DC901 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005DC903 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 005DC907 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005DC90E);  // 005DC909 call 0x0011E570
    c.eax = R32(0x921EBCu);  // 005DC90E mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005DC913 add esp, 0x08
    if (c.eax != 0) {  // 005DC918 jz 0x005DC91F
        c.eax = c.eax + 0x4u;  // 005DC91A add eax, 0x04
        goto loc_005DC921;  // 005DC91D jmp 0x005DC921
    }
    c.eax = 0u;  // 005DC91F xor eax, eax
loc_005DC921:
    c.esi = R32(c.eax);  // 005DC921 mov esi, [eax]
    Push(c, 0xCu);  // 005DC923 push 0x0C
    CallAt(c, R32(0x922928u), 0x005DC92B);  // 005DC925 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DC92B add esp, 0x04
    if (c.eax != 0) {  // 005DC930 jz 0x005DC944
        W32(c.eax, 0x7F5BA0u);  // 005DC932 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D3040u);  // 005DC938 mov dword ptr [eax+0x04], 0x5D3040
        W32(c.eax + 0x8u, c.esi);  // 005DC93F mov [eax+0x08], esi
        goto loc_005DC946;  // 005DC942 jmp 0x005DC946
    }
    c.eax = 0u;  // 005DC944 xor eax, eax
loc_005DC946:
    Push(c, 0x0u);  // 005DC946 push 0x00
    Push(c, c.eax);  // 005DC948 push eax
    Push(c, c.esi);  // 005DC949 push esi
    Push(c, 0x0u);  // 005DC94A push 0x00
    Push(c, 0x0u);  // 005DC94C push 0x00
    Push(c, 0x0u);  // 005DC94E push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DC956);  // 005DC950 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005DC956 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005DC95B add esp, 0x18
    if (c.eax != 0) {  // 005DC960 jz 0x005DC967
        c.eax = c.eax + 0x4u;  // 005DC962 add eax, 0x04
        goto loc_005DC969;  // 005DC965 jmp 0x005DC969
    }
    c.eax = 0u;  // 005DC967 xor eax, eax
loc_005DC969:
    c.xmm[0] = X86Xmm{};  // 005DC969 xorps xmm0, xmm0
    c.esi = R32(c.eax);  // 005DC96C mov esi, [eax]
    Push(c, 0x14u);  // 005DC96E push 0x14
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 005DC970 movss [esp+0x08], xmm0
    CallAt(c, R32(0x922928u), 0x005DC97C);  // 005DC976 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DC97C add esp, 0x04
    if (c.eax != 0) {  // 005DC981 jz 0x005DC9A0
        c.ecx = R32(c.esp + 0x4u);  // 005DC983 mov ecx, [esp+0x04]
        W32(c.eax, 0x7F4BE4u);  // 005DC987 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 005DC98D mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 005DC994 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 005DC997 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 005DC99A mov byte ptr [eax+0x10], 0x01
        goto loc_005DC9A2;  // 005DC99E jmp 0x005DC9A2
    }
    c.eax = 0u;  // 005DC9A0 xor eax, eax
loc_005DC9A2:
    Push(c, 0x0u);  // 005DC9A2 push 0x00
    Push(c, c.eax);  // 005DC9A4 push eax
    Push(c, c.esi);  // 005DC9A5 push esi
    Push(c, 0x0u);  // 005DC9A6 push 0x00
    Push(c, 0x0u);  // 005DC9A8 push 0x00
    Push(c, 0x0u);  // 005DC9AA push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DC9B2);  // 005DC9AC call [0x0092216C]
    Push(c, 0x1u);  // 005DC9B2 push 0x01
    CallAt(c, 0x0011E540, 0x005DC9B9);  // 005DC9B4 call 0x0011E540
    Push(c, 0x80C2D8u);  // 005DC9B9 push 0x80C2D8
    CallAt(c, 0x005B45B0, 0x005DC9C3);  // 005DC9BE call 0x005B45B0
    Push(c, 0x40A00000u);  // 005DC9C3 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005DC9CD);  // 005DC9C8 call 0x0011E4F0
    Push(c, 0x80C2ACu);  // 005DC9CD push 0x80C2AC
    CallAt(c, 0x006025B0, 0x005DC9D7);  // 005DC9D2 call 0x006025B0
    Push(c, 0x40A00000u);  // 005DC9D7 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005DC9E1);  // 005DC9DC call 0x0011E4F0
    Push(c, 0x80C198u);  // 005DC9E1 push 0x80C198
    CallAt(c, 0x006025B0, 0x005DC9EB);  // 005DC9E6 call 0x006025B0
    Push(c, 0x41000000u);  // 005DC9EB push 0x41000000
    CallAt(c, 0x0011E4F0, 0x005DC9F5);  // 005DC9F0 call 0x0011E4F0
    Push(c, 0x80C17Cu);  // 005DC9F5 push 0x80C17C
    CallAt(c, 0x005B45B0, 0x005DC9FF);  // 005DC9FA call 0x005B45B0
    Push(c, 0x40A00000u);  // 005DC9FF push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005DCA09);  // 005DCA04 call 0x0011E4F0
    Push(c, 0x80C14Cu);  // 005DCA09 push 0x80C14C
    CallAt(c, 0x005B45B0, 0x005DCA13);  // 005DCA0E call 0x005B45B0
    c.esp = c.esp + 0x40u;  // 005DCA13 add esp, 0x40
    Push(c, 0x40A00000u);  // 005DCA16 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005DCA20);  // 005DCA1B call 0x0011E4F0
    Push(c, 0x80C0E8u);  // 005DCA20 push 0x80C0E8
    CallAt(c, 0x006025B0, 0x005DCA2A);  // 005DCA25 call 0x006025B0
    Push(c, 0x40A00000u);  // 005DCA2A push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005DCA34);  // 005DCA2F call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005DCA34 mov eax, [0x00921EBC]
    c.esp = c.esp + 0xCu;  // 005DCA39 add esp, 0x0C
    if (c.eax != 0) {  // 005DCA3E jz 0x005DCA45
        c.eax = c.eax + 0x4u;  // 005DCA40 add eax, 0x04
        goto loc_005DCA47;  // 005DCA43 jmp 0x005DCA47
    }
    c.eax = 0u;  // 005DCA45 xor eax, eax
loc_005DCA47:
    c.edx = R32(c.eax);  // 005DCA47 mov edx, [eax]
    Push(c, 0x8C577AEAu);  // 005DCA49 push 0x8C577AEA
    Push(c, c.edx);  // 005DCA4E push edx
    CallAt(c, R32(0x9221A4u), 0x005DCA55);  // 005DCA4F call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005DCA55 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005DCA5A add esp, 0x08
    if (c.eax != 0) {  // 005DCA5F jz 0x005DCA66
        c.eax = c.eax + 0x4u;  // 005DCA61 add eax, 0x04
        goto loc_005DCA68;  // 005DCA64 jmp 0x005DCA68
    }
    c.eax = 0u;  // 005DCA66 xor eax, eax
loc_005DCA68:
    c.xmm[0] = X86Xmm{};  // 005DCA68 xorps xmm0, xmm0
    c.esi = R32(c.eax);  // 005DCA6B mov esi, [eax]
    Push(c, 0x14u);  // 005DCA6D push 0x14
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 005DCA6F movss [esp+0x08], xmm0
    CallAt(c, R32(0x922928u), 0x005DCA7B);  // 005DCA75 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DCA7B add esp, 0x04
    if (c.eax != 0) {  // 005DCA80 jz 0x005DCA9F
        c.ecx = R32(c.esp + 0x4u);  // 005DCA82 mov ecx, [esp+0x04]
        W32(c.eax, 0x7F4BE4u);  // 005DCA86 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 005DCA8C mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 005DCA93 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 005DCA96 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 005DCA99 mov byte ptr [eax+0x10], 0x00
        goto loc_005DCAA1;  // 005DCA9D jmp 0x005DCAA1
    }
    c.eax = 0u;  // 005DCA9F xor eax, eax
loc_005DCAA1:
    Push(c, 0x0u);  // 005DCAA1 push 0x00
    Push(c, c.eax);  // 005DCAA3 push eax
    Push(c, c.esi);  // 005DCAA4 push esi
    Push(c, 0x0u);  // 005DCAA5 push 0x00
    Push(c, 0x0u);  // 005DCAA7 push 0x00
    Push(c, 0x0u);  // 005DCAA9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DCAB1);  // 005DCAAB call [0x0092216C]
    c.edx = R32(0x921EBCu);  // 005DCAB1 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x7F8u);  // 005DCAB7 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 005DCABD push eax
    CallAt(c, R32(0x92250Cu), 0x005DCAC4);  // 005DCABE call [0x0092250C]
    c.ecx = R32(c.esp + 0x24u);  // 005DCAC4 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x1Cu;  // 005DCAC8 add esp, 0x1C
    W32(c.fs_base, c.ecx);  // 005DCACB mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005DCAD2 pop esi
    c.esp = c.esp + 0x10u;  // 005DCAD3 add esp, 0x10
    return Ret(c);  // 005DCAD6 ret
}

// BroLvl_gela_StartThreadFunctor1_ScrIface_Jump9E8 (005DD6A0): calls Scr_StartThreadFunctor1, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_GetOrigin, the script interface's Scr_Distance, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_SetOrigin, Scr_Wait (4 times)
void BroLvl_gela_StartThreadFunctor1_ScrIface_Jump9E8(X86Context& c) {
    c.esp = c.esp - 0x3Cu;  // 005DD6A0 sub esp, 0x3C
    LoadSS(c, 0, R32(0x922EACu));  // 005DD6A3 movss xmm0, dword ptr [0x00922EAC]
    Push(c, c.ebx);  // 005DD6AB push ebx
    Push(c, c.ebp);  // 005DD6AC push ebp
    Push(c, c.esi);  // 005DD6AD push esi
    c.esi = R32(c.esp + 0x4Cu);  // 005DD6AE mov esi, [esp+0x4C]
    Push(c, c.edi);  // 005DD6B2 push edi
    Push(c, c.ecx);  // 005DD6B3 push ecx
    c.eax = c.esp;  // 005DD6B4 mov eax, esp
    Push(c, 0x5BDB70u);  // 005DD6B6 push 0x5BDB70
    Push(c, 0x0u);  // 005DD6BB push 0x00
    Push(c, 0x0u);  // 005DD6BD push 0x00
    Push(c, 0x0u);  // 005DD6BF push 0x00
    Push(c, 0x0u);  // 005DD6C1 push 0x00
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005DD6C3 movss [esp+0x30], xmm0
    W32(c.eax, c.esi);  // 005DD6C9 mov [eax], esi
    CallAt(c, 0x0011A910, 0x005DD6D0);  // 005DD6CB call 0x0011A910
    LoadSS(c, 0, R32(0x922EB8u));  // 005DD6D0 movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x18u;  // 005DD6D8 add esp, 0x18
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005DD6DB movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005DD6E1 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005DD6E7 movss [esp+0x30], xmm0
    c.ecx = c.ecx;  // 005DD6ED lea ecx, [ecx]
loc_005DD6F0:
    LoadSS(c, 0, R32(0x83F010u));  // 005DD6F0 movss xmm0, dword ptr [0x0083F010]
    c.ebx = 0u;  // 005DD6F8 xor ebx, ebx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005DD6FA movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.ebx);  // 005DD700 mov [esp+0x10], ebx
    c.edi = 0x1u;  // 005DD704 mov edi, 0x01
    c.esp = c.esp;  // 005DD709 lea esp, [esp]
loc_005DD710:
    Push(c, c.esi);  // 005DD710 push esi
    CallAt(c, 0x0011DB20, 0x005DD716);  // 005DD711 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005DD716 add esp, 0x04
    if (c.eax == 0) {  // 005DD71B jnz 0x005DD722
        c.eax = 0x922E94u;  // 005DD71D mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005DD722 push 0x1CD93
    c.ecx = c.eax;  // 005DD727 mov ecx, eax
    CallAt(c, 0x00602A40, 0x005DD72E);  // 005DD729 call 0x00602A40
    c.edx = R32(c.eax + 0x8u);  // 005DD72E mov edx, [eax+0x08]
    c.ecx = c.edi - 0x1u;  // 005DD731 lea ecx, [edi-0x01]
    if (int32_t(c.ecx) >= int32_t(c.edx)) goto loc_005DD856;  // 005DD736 jnl 0x005DD856
    Push(c, c.esi);  // 005DD73C push esi
    CallAt(c, 0x0011DB20, 0x005DD742);  // 005DD73D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005DD742 add esp, 0x04
    if (c.eax == 0) {  // 005DD747 jnz 0x005DD74E
        c.eax = 0x922E94u;  // 005DD749 mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005DD74E push 0x1CD93
    c.ecx = c.eax;  // 005DD753 mov ecx, eax
    CallAt(c, 0x00602A40, 0x005DD75A);  // 005DD755 call 0x00602A40
    c.esi = c.eax;  // 005DD75A mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 005DD75C mov eax, [esi+0x08]
    c.ebp = c.edi - 0x1u;  // 005DD75F lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 005DD764 jb 0x005DD772
        c.edx = c.edi + 0x3u;  // 005DD766 lea edx, [edi+0x03]
        Push(c, c.edx);  // 005DD769 push edx
        Push(c, c.edi);  // 005DD76A push edi
        c.ecx = c.esi;  // 005DD76B mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x005DD772);  // 005DD76D call 0x0045CDE0
    }
    c.eax = R32(0x921ED0u);  // 005DD772 mov eax, [0x00921ED0]
    c.esi = R32(c.esi);  // 005DD777 mov esi, [esi]
    Push(c, c.eax);  // 005DD779 push eax
    c.ecx = c.esp + 0x44u;  // 005DD77A lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 005DD77E push ecx
    c.esi = c.esi + c.ebx;  // 005DD77F add esi, ebx
    CallAt(c, R32(0x922B20u), 0x005DD787);  // 005DD781 call [0x00922B20]
    c.edx = R32(c.eax);  // 005DD787 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 005DD789 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 005DD78D mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 005DD790 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 005DD794 mov edx, [eax+0x08]
    c.eax = c.esp + 0x3Cu;  // 005DD797 lea eax, [esp+0x3C]
    Push(c, c.esi);  // 005DD79B push esi
    Push(c, c.eax);  // 005DD79C push eax
    W32(c.esp + 0x4Cu, c.edx);  // 005DD79D mov [esp+0x4C], edx
    CallAt(c, R32(0x922268u), 0x005DD7A7);  // 005DD7A1 call [0x00922268]
    c.ecx = R32(c.esp + 0x24u);  // 005DD7A7 mov ecx, [esp+0x24]
    FstpF(c, c.esp + 0x2Cu);  // 005DD7AB fstp [esp+0x2C]
    c.ebx = R32(c.esp + 0x2Cu);  // 005DD7AF mov ebx, [esp+0x2C]
    W32(c.esp + 0x30u, c.ecx);  // 005DD7B3 mov [esp+0x30], ecx
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 005DD7B7 movss xmm0, dword ptr [esp+0x30]
    c.esp = c.esp + 0x10u;  // 005DD7BD add esp, 0x10
    W32(c.esp + 0x24u, c.ebx);  // 005DD7C0 mov [esp+0x24], ebx
    if (c.xmm[0].f[0] > F(c.esp + 0x24u)) {  // 005DD7C9 jbe 0x005DD7D2
        c.eax = 0x1u;  // 005DD7CB mov eax, 0x01
        goto loc_005DD7D4;  // 005DD7D0 jmp 0x005DD7D4
    }
    c.eax = 0u;  // 005DD7D2 xor eax, eax
loc_005DD7D4:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005DD7D4 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 005DD7DF lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 005DD7E3 jnp 0x005DD83F
        c.edx = R32(c.esp + 0x50u);  // 005DD7E5 mov edx, [esp+0x50]
        Push(c, c.edx);  // 005DD7E9 push edx
        CallAt(c, 0x0011DB20, 0x005DD7EF);  // 005DD7EA call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 005DD7EF add esp, 0x04
        if (c.eax == 0) {  // 005DD7F4 jnz 0x005DD7FB
            c.eax = 0x922E94u;  // 005DD7F6 mov eax, 0x922E94
        }
        Push(c, 0x1CD93u);  // 005DD7FB push 0x1CD93
        c.ecx = c.eax;  // 005DD800 mov ecx, eax
        CallAt(c, 0x00602A40, 0x005DD807);  // 005DD802 call 0x00602A40
        c.esi = c.eax;  // 005DD807 mov esi, eax
        if (c.ebp >= R32(c.esi + 0x8u)) {  // 005DD80C jb 0x005DD81A
            c.eax = c.edi + 0x3u;  // 005DD80E lea eax, [edi+0x03]
            Push(c, c.eax);  // 005DD811 push eax
            Push(c, c.edi);  // 005DD812 push edi
            c.ecx = c.esi;  // 005DD813 mov ecx, esi
            CallAt(c, 0x0045CDE0, 0x005DD81A);  // 005DD815 call 0x0045CDE0
        }
        c.ecx = R32(c.esp + 0x10u);  // 005DD81A mov ecx, [esp+0x10]
        c.eax = R32(c.esi);  // 005DD81E mov eax, [esi]
        c.edx = R32(c.eax + c.ecx * 1 + 0x4u);  // 005DD820 mov edx, [eax+ecx*1+0x04]
        c.eax = c.eax + c.ecx;  // 005DD824 add eax, ecx
        c.ecx = R32(c.eax);  // 005DD826 mov ecx, [eax]
        c.eax = R32(c.eax + 0x8u);  // 005DD828 mov eax, [eax+0x08]
        W32(c.esp + 0x28u, c.ecx);  // 005DD82B mov [esp+0x28], ecx
        W32(c.esp + 0x2Cu, c.edx);  // 005DD82F mov [esp+0x2C], edx
        W32(c.esp + 0x30u, c.eax);  // 005DD833 mov [esp+0x30], eax
        W32(c.esp + 0x14u, c.ebx);  // 005DD837 mov [esp+0x14], ebx
        W32(c.esp + 0x18u, c.ebx);  // 005DD83B mov [esp+0x18], ebx
    }
    c.eax = R32(c.esp + 0x10u);  // 005DD83F mov eax, [esp+0x10]
    c.esi = R32(c.esp + 0x50u);  // 005DD843 mov esi, [esp+0x50]
    c.edi = c.edi + 1u;  // 005DD847 inc edi
    c.eax = c.eax + 0xCu;  // 005DD848 add eax, 0x0C
    W32(c.esp + 0x10u, c.eax);  // 005DD84B mov [esp+0x10], eax
    c.ebx = c.eax;  // 005DD84F mov ebx, eax
    goto loc_005DD710;  // 005DD851 jmp 0x005DD710
loc_005DD856:
    LoadSS(c, 0, R32(0x922EB8u));  // 005DD856 movss xmm0, dword ptr [0x00922EB8]
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 005DD85E movss xmm1, dword ptr [esp+0x28]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 005DD867 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_005DD88F;  // 005DD86B jp 0x005DD88F
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 005DD86D movss xmm1, dword ptr [esp+0x2C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 005DD876 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_005DD88F;  // 005DD87A jp 0x005DD88F
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 005DD87C movss xmm1, dword ptr [esp+0x30]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 005DD885 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_005DD941;  // 005DD889 jnp 0x005DD941
loc_005DD88F:
    c.edx = R32(c.esp + 0x28u);  // 005DD88F mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 005DD893 mov eax, [esp+0x2C]
    c.esp = c.esp - 0xCu;  // 005DD897 sub esp, 0x0C
    c.ecx = c.esp;  // 005DD89A mov ecx, esp
    W32(c.ecx, c.edx);  // 005DD89C mov [ecx], edx
    c.edx = R32(c.esp + 0x3Cu);  // 005DD89E mov edx, [esp+0x3C]
    W32(c.ecx + 0x4u, c.eax);  // 005DD8A2 mov [ecx+0x04], eax
    Push(c, c.esi);  // 005DD8A5 push esi
    W32(c.ecx + 0x8u, c.edx);  // 005DD8A6 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x005DD8AF);  // 005DD8A9 call [0x00922B24]
    c.ecx = R32(c.esp + 0x28u);  // 005DD8AF mov ecx, [esp+0x28]
    W32(c.esp + 0x34u, c.ecx);  // 005DD8B3 mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 005DD8B7 movss xmm0, dword ptr [esp+0x34]
    c.esp = c.esp + 0x10u;  // 005DD8BD add esp, 0x10
    if (c.xmm[0].f[0] > F(0x83EFF8u)) {  // 005DD8C7 jbe 0x005DD8D0
        c.eax = 0x1u;  // 005DD8C9 mov eax, 0x01
        goto loc_005DD8D2;  // 005DD8CE jmp 0x005DD8D2
    }
    c.eax = 0u;  // 005DD8D0 xor eax, eax
loc_005DD8D2:
    c.xmm[0] = X86Xmm{};  // 005DD8D2 xorps xmm0, xmm0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 005DD8D5 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 005DD8DC lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 005DD8E0 jnp 0x005DD8F4
        Push(c, 0x40000000u);  // 005DD8E2 push 0x40000000
        CallAt(c, 0x0011E4F0, 0x005DD8EC);  // 005DD8E7 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 005DD8EC add esp, 0x04
        goto loc_005DD6F0;  // 005DD8EF jmp 0x005DD6F0
    }
    W32(c.esp + 0x24u, c.ecx);  // 005DD8F4 mov [esp+0x24], ecx
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 005DD8F8 movss xmm1, dword ptr [esp+0x24]
    if (c.xmm[1].f[0] > F(0x83EBF4u)) {  // 005DD905 jbe 0x005DD90E
        c.eax = 0x1u;  // 005DD907 mov eax, 0x01
        goto loc_005DD910;  // 005DD90C jmp 0x005DD910
    }
    c.eax = 0u;  // 005DD90E xor eax, eax
loc_005DD910:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 005DD910 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 005DD917 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 005DD91B jnp 0x005DD92F
        Push(c, 0x3F800000u);  // 005DD91D push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x005DD927);  // 005DD922 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 005DD927 add esp, 0x04
        goto loc_005DD6F0;  // 005DD92A jmp 0x005DD6F0
    }
    Push(c, 0x3F000000u);  // 005DD92F push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x005DD939);  // 005DD934 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005DD939 add esp, 0x04
    goto loc_005DD6F0;  // 005DD93C jmp 0x005DD6F0
loc_005DD941:
    Push(c, 0x40400000u);  // 005DD941 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005DD94B);  // 005DD946 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005DD94B add esp, 0x04
    goto loc_005DD6F0;  // 005DD94E jmp 0x005DD6F0
}

// BroLvl_gela_CheckpointTownEntrance (005DE520): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_SetCvarInt ("r_zfar"), the script interface's GScr_GetEntArray ("pos_checkpoint_town_entrance"), Scr_WaitFrames, BroLvl_gela_PositionArray, Scr_WaitFrames, the script interface's GScr_Delete (2 times), Scr_WaitFrames, Scr_GetEntArray ("clear_squad_array"), Scr_WaitFrames, DynArray_Resize (3 times), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_bunkers", "gela_zone15"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_dyn_vehicles1", "gela_dyn_vehicles2"), BroLvl_gela_SetFriendlyChain, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_gela_Event8TunnelRunBy, BroLvl_gela_Event8Tunnel; in an SEH frame, its script strings released
void BroLvl_gela_CheckpointTownEntrance(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005DE520 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005DE526 push 0xFFFFFFFF
    Push(c, 0x3512C0u);  // 005DE528 push 0x3512C0
    Push(c, c.eax);  // 005DE52D push eax
    c.eax = R32(0x921EBCu);  // 005DE52E mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005DE533 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 005DE53A sub esp, 0x0C
    ua = c.eax;
    Push(c, c.ebx);  // 005DE53F push ebx
    Push(c, c.esi);  // 005DE540 push esi
    if (ua != 0) {  // 005DE541 jz 0x005DE548
        c.eax = c.eax + 0x4u;  // 005DE543 add eax, 0x04
        goto loc_005DE54A;  // 005DE546 jmp 0x005DE54A
    }
    c.eax = 0u;  // 005DE548 xor eax, eax
loc_005DE54A:
    c.esi = R32(c.eax);  // 005DE54A mov esi, [eax]
    Push(c, 0xCu);  // 005DE54C push 0x0C
    CallAt(c, R32(0x922928u), 0x005DE554);  // 005DE54E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DE554 add esp, 0x04
    if (c.eax != 0) {  // 005DE559 jz 0x005DE56D
        W32(c.eax, 0x7F5BA0u);  // 005DE55B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D1490u);  // 005DE561 mov dword ptr [eax+0x04], 0x5D1490
        W32(c.eax + 0x8u, c.esi);  // 005DE568 mov [eax+0x08], esi
        goto loc_005DE56F;  // 005DE56B jmp 0x005DE56F
    }
    c.eax = 0u;  // 005DE56D xor eax, eax
loc_005DE56F:
    Push(c, 0x0u);  // 005DE56F push 0x00
    Push(c, c.eax);  // 005DE571 push eax
    Push(c, c.esi);  // 005DE572 push esi
    Push(c, 0x0u);  // 005DE573 push 0x00
    Push(c, 0x0u);  // 005DE575 push 0x00
    Push(c, 0x0u);  // 005DE577 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DE57F);  // 005DE579 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005DE57F mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005DE584 add esp, 0x18
    if (c.eax != 0) {  // 005DE589 jz 0x005DE590
        c.eax = c.eax + 0x4u;  // 005DE58B add eax, 0x04
        goto loc_005DE592;  // 005DE58E jmp 0x005DE592
    }
    c.eax = 0u;  // 005DE590 xor eax, eax
loc_005DE592:
    c.esi = R32(c.eax);  // 005DE592 mov esi, [eax]
    Push(c, 0xCu);  // 005DE594 push 0x0C
    CallAt(c, R32(0x922928u), 0x005DE59C);  // 005DE596 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DE59C add esp, 0x04
    if (c.eax != 0) {  // 005DE5A1 jz 0x005DE5B5
        W32(c.eax, 0x7F5BA0u);  // 005DE5A3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5DC2C0u);  // 005DE5A9 mov dword ptr [eax+0x04], 0x5DC2C0
        W32(c.eax + 0x8u, c.esi);  // 005DE5B0 mov [eax+0x08], esi
        goto loc_005DE5B7;  // 005DE5B3 jmp 0x005DE5B7
    }
    c.eax = 0u;  // 005DE5B5 xor eax, eax
loc_005DE5B7:
    Push(c, 0x0u);  // 005DE5B7 push 0x00
    Push(c, c.eax);  // 005DE5B9 push eax
    Push(c, c.esi);  // 005DE5BA push esi
    Push(c, 0x0u);  // 005DE5BB push 0x00
    Push(c, 0x0u);  // 005DE5BD push 0x00
    Push(c, 0x0u);  // 005DE5BF push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DE5C7);  // 005DE5C1 call [0x0092216C]
    Push(c, 0x2000u);  // 005DE5C7 push 0x2000
    Push(c, 0x83C34Cu);  // 005DE5CC push 0x83C34C
    CallAt(c, R32(0x9222E8u), 0x005DE5D7);  // 005DE5D1 call [0x009222E8]
    c.esp = c.esp + 0x20u;  // 005DE5D7 add esp, 0x20
    Push(c, 0x80C3ACu);  // 005DE5DA push 0x80C3AC
    c.ecx = c.esp + 0xCu;  // 005DE5DF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005DE5E8);  // 005DE5E3 call 0x0011EB50
    Push(c, 0x0u);  // 005DE5E8 push 0x00
    Push(c, 0x0u);  // 005DE5EA push 0x00
    Push(c, 0x0u);  // 005DE5EC push 0x00
    c.eax = c.esp + 0x14u;  // 005DE5EE lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 005DE5F2 push 0xD786B4C
    Push(c, c.eax);  // 005DE5F7 push eax
    W32(c.esp + 0x30u, 0x0u);  // 005DE5F8 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x005DE606);  // 005DE600 call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 005DE606 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005DE609 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005DE60C lea ecx, [esp+0x08]
    c.esi = c.eax;  // 005DE610 mov esi, eax
    W32(c.esp + 0x1Cu, c.ebx);  // 005DE612 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x005DE61B);  // 005DE616 call 0x0011D640
    Push(c, 0x0u);  // 005DE61B push 0x00
    CallAt(c, 0x0011E540, 0x005DE622);  // 005DE61D call 0x0011E540
    LoadSS(c, 0, R32(0x922EACu));  // 005DE622 movss xmm0, dword ptr [0x00922EAC]
    c.esp = c.esp + 0x4u;  // 005DE62A add esp, 0x04
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 005DE62D movss [esp+0x08], xmm0
    c.ecx = R32(c.esp + 0x8u);  // 005DE633 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 005DE637 push ecx
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005DE638 movss [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 005DE63E mov edx, [esp+0x10]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005DE642 movss [esp+0x14], xmm0
    c.eax = R32(c.esp + 0x14u);  // 005DE648 mov eax, [esp+0x14]
    Push(c, c.edx);  // 005DE64C push edx
    Push(c, c.eax);  // 005DE64D push eax
    Push(c, c.ecx);  // 005DE64E push ecx
    c.eax = c.esp;  // 005DE64F mov eax, esp
    W32(c.eax, c.esi);  // 005DE651 mov [eax], esi
    CallAt(c, 0x005C7440, 0x005DE658);  // 005DE653 call 0x005C7440
    Push(c, 0x0u);  // 005DE658 push 0x00
    CallAt(c, 0x0011E540, 0x005DE65F);  // 005DE65A call 0x0011E540
    c.ecx = R32(0x921EBCu);  // 005DE65F mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B8u);  // 005DE665 mov eax, [ecx+0x8B8]
    Push(c, c.eax);  // 005DE66B push eax
    CallAt(c, R32(0x922540u), 0x005DE672);  // 005DE66C call [0x00922540]
    c.edx = R32(0x921EBCu);  // 005DE672 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x8A4u);  // 005DE678 mov eax, [edx+0x8A4]
    Push(c, c.eax);  // 005DE67E push eax
    CallAt(c, R32(0x922540u), 0x005DE685);  // 005DE67F call [0x00922540]
    Push(c, 0x0u);  // 005DE685 push 0x00
    CallAt(c, 0x0011E540, 0x005DE68C);  // 005DE687 call 0x0011E540
    c.esp = c.esp + 0x20u;  // 005DE68C add esp, 0x20
    Push(c, 0x80A2ECu);  // 005DE68F push 0x80A2EC
    c.ecx = c.esp + 0xCu;  // 005DE694 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005DE69D);  // 005DE698 call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005DE69D mov ecx, [0x00921EBC]
    Push(c, 0x0u);  // 005DE6A3 push 0x00
    c.ecx = c.ecx + 0x8ACu;  // 005DE6A5 add ecx, 0x8AC
    Push(c, c.ecx);  // 005DE6AB push ecx
    c.eax = 0x2D36ED4Eu;  // 005DE6AC mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005DE6B1 push eax
    c.edx = c.esp + 0x14u;  // 005DE6B2 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005DE6B6 push edx
    W32(c.esp + 0x2Cu, 0x1u);  // 005DE6B7 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011F5D0, 0x005DE6C4);  // 005DE6BF call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005DE6C4 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005DE6C7 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.ebx);  // 005DE6CB mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x005DE6D4);  // 005DE6CF call 0x0011D640
    Push(c, 0x0u);  // 005DE6D4 push 0x00
    CallAt(c, 0x0011E540, 0x005DE6DB);  // 005DE6D6 call 0x0011E540
    c.esi = R32(0x921EBCu);  // 005DE6DB mov esi, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005DE6E1 add esp, 0x04
    c.eax = R32(c.esi + 0x8B4u);  // 005DE6E4 mov eax, [esi+0x8B4]
    c.esi = c.esi + 0x8ACu;  // 005DE6EA add esi, 0x8AC
    if (int32_t(c.eax) == 0) {  // 005DE6F2 jnbe 0x005DE6FF
        Push(c, 0x4u);  // 005DE6F4 push 0x04
        Push(c, 0x1u);  // 005DE6F6 push 0x01
        c.ecx = c.esi;  // 005DE6F8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005DE6FF);  // 005DE6FA call 0x00015A90
    }
    c.eax = R32(0x921EBCu);  // 005DE6FF mov eax, [0x00921EBC]
    c.esi = R32(c.esi);  // 005DE704 mov esi, [esi]
    c.ecx = R32(c.eax + 0x864u);  // 005DE706 mov ecx, [eax+0x864]
    W32(c.esi, c.ecx);  // 005DE70C mov [esi], ecx
    c.esi = R32(0x921EBCu);  // 005DE70E mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x8B4u);  // 005DE714 mov eax, [esi+0x8B4]
    c.esi = c.esi + 0x8ACu;  // 005DE71A add esi, 0x8AC
    if (c.eax <= 0x1u) {  // 005DE723 jnbe 0x005DE730
        Push(c, 0x5u);  // 005DE725 push 0x05
        Push(c, 0x2u);  // 005DE727 push 0x02
        c.ecx = c.esi;  // 005DE729 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005DE730);  // 005DE72B call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005DE730 mov eax, [esi]
    c.edx = R32(0x921EBCu);  // 005DE732 mov edx, [0x00921EBC]
    c.ecx = R32(c.edx + 0x848u);  // 005DE738 mov ecx, [edx+0x848]
    c.eax = c.eax + 0x4u;  // 005DE73E add eax, 0x04
    W32(c.eax, c.ecx);  // 005DE741 mov [eax], ecx
    c.esi = R32(0x921EBCu);  // 005DE743 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x8B4u);  // 005DE749 mov eax, [esi+0x8B4]
    c.esi = c.esi + 0x8ACu;  // 005DE74F add esi, 0x8AC
    if (c.eax <= 0x2u) {  // 005DE758 jnbe 0x005DE765
        Push(c, 0x6u);  // 005DE75A push 0x06
        Push(c, 0x3u);  // 005DE75C push 0x03
        c.ecx = c.esi;  // 005DE75E mov ecx, esi
        CallAt(c, 0x00015A90, 0x005DE765);  // 005DE760 call 0x00015A90
    }
    c.edx = R32(0x921EBCu);  // 005DE765 mov edx, [0x00921EBC]
    c.eax = R32(c.esi);  // 005DE76B mov eax, [esi]
    c.ecx = R32(c.edx + 0x840u);  // 005DE76D mov ecx, [edx+0x840]
    Push(c, c.ecx);  // 005DE773 push ecx
    c.eax = c.eax + 0x8u;  // 005DE774 add eax, 0x08
    W32(c.eax, c.ecx);  // 005DE777 mov [eax], ecx
    c.ecx = c.esp;  // 005DE779 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005DE77B mov [esp+0x14], esp
    Push(c, 0x80A3B0u);  // 005DE77F push 0x80A3B0
    CallAt(c, 0x0011EB50, 0x005DE789);  // 005DE784 call 0x0011EB50
    Push(c, c.ecx);  // 005DE789 push ecx
    c.ecx = c.esp;  // 005DE78A mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005DE78C mov [esp+0x14], esp
    Push(c, 0x809218u);  // 005DE790 push 0x809218
    W32(c.esp + 0x28u, 0x2u);  // 005DE795 mov dword ptr [esp+0x28], 0x02
    CallAt(c, 0x0011EB50, 0x005DE7A2);  // 005DE79D call 0x0011EB50
    W32(c.esp + 0x24u, c.ebx);  // 005DE7A2 mov [esp+0x24], ebx
    CallAt(c, 0x005BD8D0, 0x005DE7AB);  // 005DE7A6 call 0x005BD8D0
    c.esp = c.esp + 0x4u;  // 005DE7AB add esp, 0x04
    c.ecx = c.esp;  // 005DE7AE mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005DE7B0 mov [esp+0x14], esp
    Push(c, 0x808F48u);  // 005DE7B4 push 0x808F48
    CallAt(c, 0x0011EB50, 0x005DE7BE);  // 005DE7B9 call 0x0011EB50
    Push(c, c.ecx);  // 005DE7BE push ecx
    c.ecx = c.esp;  // 005DE7BF mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005DE7C1 mov [esp+0x14], esp
    Push(c, 0x808F34u);  // 005DE7C5 push 0x808F34
    W32(c.esp + 0x28u, 0x3u);  // 005DE7CA mov dword ptr [esp+0x28], 0x03
    CallAt(c, 0x0011EB50, 0x005DE7D7);  // 005DE7D2 call 0x0011EB50
    W32(c.esp + 0x24u, c.ebx);  // 005DE7D7 mov [esp+0x24], ebx
    CallAt(c, 0x005BD8D0, 0x005DE7E0);  // 005DE7DB call 0x005BD8D0
    c.esp = c.esp + 0x4u;  // 005DE7E0 add esp, 0x04
    c.ecx = c.esp;  // 005DE7E3 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005DE7E5 mov [esp+0x14], esp
    Push(c, 0x80C3A8u);  // 005DE7E9 push 0x80C3A8
    CallAt(c, 0x0011EB50, 0x005DE7F3);  // 005DE7EE call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005DE7F8);  // 005DE7F3 call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005DE7F8 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005DE7FD add esp, 0x04
    if (c.eax != 0) {  // 005DE802 jz 0x005DE809
        c.eax = c.eax + 0x4u;  // 005DE804 add eax, 0x04
        goto loc_005DE80B;  // 005DE807 jmp 0x005DE80B
    }
    c.eax = 0u;  // 005DE809 xor eax, eax
loc_005DE80B:
    c.esi = R32(c.eax);  // 005DE80B mov esi, [eax]
    Push(c, 0xCu);  // 005DE80D push 0x0C
    CallAt(c, R32(0x922928u), 0x005DE815);  // 005DE80F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DE815 add esp, 0x04
    if (c.eax != 0) {  // 005DE81A jz 0x005DE82E
        W32(c.eax, 0x7F5BA0u);  // 005DE81C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BE2C0u);  // 005DE822 mov dword ptr [eax+0x04], 0x5BE2C0
        W32(c.eax + 0x8u, c.esi);  // 005DE829 mov [eax+0x08], esi
        goto loc_005DE830;  // 005DE82C jmp 0x005DE830
    }
    c.eax = 0u;  // 005DE82E xor eax, eax
loc_005DE830:
    Push(c, 0x0u);  // 005DE830 push 0x00
    Push(c, c.eax);  // 005DE832 push eax
    Push(c, c.esi);  // 005DE833 push esi
    Push(c, 0x0u);  // 005DE834 push 0x00
    Push(c, 0x0u);  // 005DE836 push 0x00
    Push(c, 0x0u);  // 005DE838 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DE840);  // 005DE83A call [0x0092216C]
    c.ecx = R32(c.esp + 0x2Cu);  // 005DE840 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 005DE844 add esp, 0x18
    c.esi = Pop(c);  // 005DE847 pop esi
    W32(c.fs_base, c.ecx);  // 005DE848 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005DE84F pop ebx
    c.esp = c.esp + 0x18u;  // 005DE850 add esp, 0x18
    return Ret(c);  // 005DE853 ret
}

// BroLvl_gela_DynArray_Resize_Ent_SetSightFlags_trig_evnt02_mg_nest_start (005DEB88): calls DynArray_Resize, the script interface's Ent_SetSightFlags, BroLvl_gela_WaitNotify_5BD690 ("trig_evnt02_mg_nest_start"), the script interface's GScr_PlaySoundWithNotify ("BAN_BLO_DEN_Watchthatf"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_gela_DelayedTriggerOff_Wait_5C30F0 ("trig_evnt02_kcheck200"), the script interface's GScr_PlaySoundWithNotify ("BAN_DEN_Nowyallmademema"), BroLvl_gela_SetFriendlyChain, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_gela_Event2MgNest1, BroLvl_gela_Event2MgNest2, BroLvl_gela_Event2Igc, BroLvl_gela_Event2MgNest3; in an SEH frame, its script strings released
void BroLvl_gela_DynArray_Resize_Ent_SetSightFlags_trig_evnt02_mg_nest_start(X86Context& c) {
    c.esp = c.esp;  // 005DEB88 lea esp, [esp]
loc_005DEB90:
    c.edi = c.eax + 0x870u;  // 005DEB90 lea edi, [eax+0x870]
    if (c.esi < R32(c.edi + 0x8u)) {  // 005DEB99 jnb 0x005DEBA2
        c.eax = R32(c.edi);  // 005DEB9B mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005DEB9D lea eax, [eax+esi*4]
        goto loc_005DEBB6;  // 005DEBA0 jmp 0x005DEBB6
    }
    c.eax = c.esi + 0x1u;  // 005DEBA2 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005DEBA5 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005DEBA8 push ecx
    Push(c, c.eax);  // 005DEBA9 push eax
    c.ecx = c.edi;  // 005DEBAA mov ecx, edi
    CallAt(c, 0x00015A90, 0x005DEBB1);  // 005DEBAC call 0x00015A90
    c.edx = R32(c.edi);  // 005DEBB1 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005DEBB3 lea eax, [edx+esi*4]
loc_005DEBB6:
    c.eax = R32(c.eax);  // 005DEBB6 mov eax, [eax]
    Push(c, 0x0u);  // 005DEBB8 push 0x00
    Push(c, 0x1u);  // 005DEBBA push 0x01
    Push(c, 0x0u);  // 005DEBBC push 0x00
    Push(c, c.eax);  // 005DEBBE push eax
    CallAt(c, R32(0x9223A0u), 0x005DEBC5);  // 005DEBBF call [0x009223A0]
    c.eax = R32(0x921EBCu);  // 005DEBC5 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x878u);  // 005DEBCA mov ecx, [eax+0x878]
    c.esp = c.esp + 0x10u;  // 005DEBD0 add esp, 0x10
    c.edx = 0u;  // 005DEBD3 xor edx, edx
    c.esi = c.esi + 1u;  // 005DEBD5 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005DEBD8 setl dl
    c.ecx = c.edx;  // 005DEBDB mov ecx, edx
    if (c.ecx != 0) goto loc_005DEB90;  // 005DEBDF jnz 0x005DEB90
    c.eax = 0x93C97595u;  // 005DEBE1 mov eax, 0x93C97595
    Push(c, c.eax);  // 005DEBE6 push eax
    Push(c, c.ecx);  // 005DEBE7 push ecx
    c.ecx = c.esp;  // 005DEBE8 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005DEBEA mov [esp+0x10], esp
    Push(c, 0x80C40Cu);  // 005DEBEE push 0x80C40C
    CallAt(c, 0x0011EB50, 0x005DEBF8);  // 005DEBF3 call 0x0011EB50
    CallAt(c, 0x005BD690, 0x005DEBFD);  // 005DEBF8 call 0x005BD690
    c.esp = c.esp + 0x8u;  // 005DEBFD add esp, 0x08
    Push(c, 0x80C3F4u);  // 005DEC00 push 0x80C3F4
    c.ecx = c.esp + 0xCu;  // 005DEC05 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005DEC0E);  // 005DEC09 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005DEC0E mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x848u);  // 005DEC13 mov eax, [eax+0x848]
    Push(c, 0x0u);  // 005DEC19 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005DEC1B push 0x9BCFE79F
    c.ecx = c.esp + 0x10u;  // 005DEC20 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005DEC24 push ecx
    Push(c, c.eax);  // 005DEC25 push eax
    W32(c.esp + 0x24u, 0x0u);  // 005DEC26 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x92220Cu), 0x005DEC34);  // 005DEC2E call [0x0092220C]
    c.edi = c.edi | 0xFFFFFFFFu;  // 005DEC34 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005DEC37 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005DEC3A lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.edi);  // 005DEC3E mov [esp+0x14], edi
    CallAt(c, 0x0011D640, 0x005DEC47);  // 005DEC42 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005DEC47 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005DEC4E jz 0x005DEC55
        c.eax = c.eax + 0x4u;  // 005DEC50 add eax, 0x04
        goto loc_005DEC57;  // 005DEC53 jmp 0x005DEC57
    }
    c.eax = 0u;  // 005DEC55 xor eax, eax
loc_005DEC57:
    c.esi = R32(c.eax);  // 005DEC57 mov esi, [eax]
    Push(c, 0xCu);  // 005DEC59 push 0x0C
    CallAt(c, R32(0x922928u), 0x005DEC61);  // 005DEC5B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DEC61 add esp, 0x04
    if (c.eax != 0) {  // 005DEC66 jz 0x005DEC7A
        W32(c.eax, 0x7F5BA0u);  // 005DEC68 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5CA700u);  // 005DEC6E mov dword ptr [eax+0x04], 0x5CA700
        W32(c.eax + 0x8u, c.esi);  // 005DEC75 mov [eax+0x08], esi
        goto loc_005DEC7C;  // 005DEC78 jmp 0x005DEC7C
    }
    c.eax = 0u;  // 005DEC7A xor eax, eax
loc_005DEC7C:
    Push(c, 0x0u);  // 005DEC7C push 0x00
    Push(c, c.eax);  // 005DEC7E push eax
    Push(c, c.esi);  // 005DEC7F push esi
    Push(c, 0x0u);  // 005DEC80 push 0x00
    Push(c, 0x0u);  // 005DEC82 push 0x00
    Push(c, 0x0u);  // 005DEC84 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DEC8C);  // 005DEC86 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005DEC8C mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005DEC91 add esp, 0x18
    if (c.eax != 0) {  // 005DEC96 jz 0x005DEC9D
        c.eax = c.eax + 0x4u;  // 005DEC98 add eax, 0x04
        goto loc_005DEC9F;  // 005DEC9B jmp 0x005DEC9F
    }
    c.eax = 0u;  // 005DEC9D xor eax, eax
loc_005DEC9F:
    c.esi = R32(c.eax);  // 005DEC9F mov esi, [eax]
    Push(c, 0xCu);  // 005DECA1 push 0x0C
    CallAt(c, R32(0x922928u), 0x005DECA9);  // 005DECA3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DECA9 add esp, 0x04
    if (c.eax != 0) {  // 005DECAE jz 0x005DECC2
        W32(c.eax, 0x7F5BA0u);  // 005DECB0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5CAC20u);  // 005DECB6 mov dword ptr [eax+0x04], 0x5CAC20
        W32(c.eax + 0x8u, c.esi);  // 005DECBD mov [eax+0x08], esi
        goto loc_005DECC4;  // 005DECC0 jmp 0x005DECC4
    }
    c.eax = 0u;  // 005DECC2 xor eax, eax
loc_005DECC4:
    Push(c, 0x0u);  // 005DECC4 push 0x00
    Push(c, c.eax);  // 005DECC6 push eax
    Push(c, c.esi);  // 005DECC7 push esi
    Push(c, 0x0u);  // 005DECC8 push 0x00
    Push(c, 0x0u);  // 005DECCA push 0x00
    Push(c, 0x0u);  // 005DECCC push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DECD4);  // 005DECCE call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005DECD4 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005DECD9 add esp, 0x18
    if (c.eax != 0) {  // 005DECDE jz 0x005DECE5
        c.eax = c.eax + 0x4u;  // 005DECE0 add eax, 0x04
        goto loc_005DECE7;  // 005DECE3 jmp 0x005DECE7
    }
    c.eax = 0u;  // 005DECE5 xor eax, eax
loc_005DECE7:
    c.esi = R32(c.eax);  // 005DECE7 mov esi, [eax]
    Push(c, 0xCu);  // 005DECE9 push 0x0C
    CallAt(c, R32(0x922928u), 0x005DECF1);  // 005DECEB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DECF1 add esp, 0x04
    if (c.eax != 0) {  // 005DECF6 jz 0x005DED0A
        W32(c.eax, 0x7F5BA0u);  // 005DECF8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5CB0C0u);  // 005DECFE mov dword ptr [eax+0x04], 0x5CB0C0
        W32(c.eax + 0x8u, c.esi);  // 005DED05 mov [eax+0x08], esi
        goto loc_005DED0C;  // 005DED08 jmp 0x005DED0C
    }
    c.eax = 0u;  // 005DED0A xor eax, eax
loc_005DED0C:
    Push(c, 0x0u);  // 005DED0C push 0x00
    Push(c, c.eax);  // 005DED0E push eax
    Push(c, c.esi);  // 005DED0F push esi
    Push(c, 0x0u);  // 005DED10 push 0x00
    Push(c, 0x0u);  // 005DED12 push 0x00
    Push(c, 0x0u);  // 005DED14 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DED1C);  // 005DED16 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 005DED1C add esp, 0x14
    c.ecx = c.esp;  // 005DED1F mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005DED21 mov [esp+0x0C], esp
    Push(c, 0x80C3DCu);  // 005DED25 push 0x80C3DC
    CallAt(c, 0x0011EB50, 0x005DED2F);  // 005DED2A call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005DED34);  // 005DED2F call 0x005C30F0
    c.esp = c.esp + 0x4u;  // 005DED34 add esp, 0x04
    Push(c, 0x800888u);  // 005DED37 push 0x800888
    c.ecx = c.esp + 0xCu;  // 005DED3C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005DED45);  // 005DED40 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005DED45 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x8B8u);  // 005DED4B mov eax, [edx+0x8B8]
    Push(c, 0x0u);  // 005DED51 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005DED53 push 0x9BCFE79F
    c.ecx = c.esp + 0x10u;  // 005DED58 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005DED5C push ecx
    Push(c, c.eax);  // 005DED5D push eax
    W32(c.esp + 0x24u, 0x1u);  // 005DED5E mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92220Cu), 0x005DED6C);  // 005DED66 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005DED6C add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005DED6F lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.edi);  // 005DED73 mov [esp+0x14], edi
    CallAt(c, 0x0011D640, 0x005DED7C);  // 005DED77 call 0x0011D640
    Push(c, c.ecx);  // 005DED7C push ecx
    c.ecx = c.esp;  // 005DED7D mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005DED7F mov [esp+0x0C], esp
    Push(c, 0x80C428u);  // 005DED83 push 0x80C428
    CallAt(c, 0x0011EB50, 0x005DED8D);  // 005DED88 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005DED92);  // 005DED8D call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005DED92 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005DED97 add esp, 0x04
    if (c.eax != 0) {  // 005DED9C jz 0x005DEDA3
        c.eax = c.eax + 0x4u;  // 005DED9E add eax, 0x04
        goto loc_005DEDA5;  // 005DEDA1 jmp 0x005DEDA5
    }
    c.eax = 0u;  // 005DEDA3 xor eax, eax
loc_005DEDA5:
    c.esi = R32(c.eax);  // 005DEDA5 mov esi, [eax]
    Push(c, 0xCu);  // 005DEDA7 push 0x0C
    CallAt(c, R32(0x922928u), 0x005DEDAF);  // 005DEDA9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DEDAF add esp, 0x04
    if (c.eax != 0) {  // 005DEDB4 jz 0x005DEDC8
        W32(c.eax, 0x7F5BA0u);  // 005DEDB6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D7680u);  // 005DEDBC mov dword ptr [eax+0x04], 0x5D7680
        W32(c.eax + 0x8u, c.esi);  // 005DEDC3 mov [eax+0x08], esi
        goto loc_005DEDCA;  // 005DEDC6 jmp 0x005DEDCA
    }
    c.eax = 0u;  // 005DEDC8 xor eax, eax
loc_005DEDCA:
    Push(c, 0x0u);  // 005DEDCA push 0x00
    Push(c, c.eax);  // 005DEDCC push eax
    Push(c, c.esi);  // 005DEDCD push esi
    Push(c, 0x0u);  // 005DEDCE push 0x00
    Push(c, 0x0u);  // 005DEDD0 push 0x00
    Push(c, 0x0u);  // 005DEDD2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DEDDA);  // 005DEDD4 call [0x0092216C]
    c.ecx = R32(c.esp + 0x24u);  // 005DEDDA mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 005DEDDE add esp, 0x18
    c.edi = Pop(c);  // 005DEDE1 pop edi
    W32(c.fs_base, c.ecx);  // 005DEDE2 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005DEDE9 pop esi
    c.esp = c.esp + 0x10u;  // 005DEDEA add esp, 0x10
    return Ret(c);  // 005DEDED ret
}

// BroLvl_gela_Event8TankBridge (005E5AC0): calls BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_dyn_vehicles2"), the script interface's GScr_SpawnVehicle ("m1340", "event8_tank_bridge", "v_m13"), Scr_StartThread_ent_str_PROLOGUE ("no_turret"), the script interface's ScrEnt_SetHealth, the script interface's GScr_GetVehicleNode ("targetname", "event8_tank_bridge1"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, the script interface's GScr_Vehicle_SetSpeed, Scr_GetEntArray ("event8_ital2_targets1"), PtrVector_Assign_PROLOGUE_45C270, BroLvl_gela_AddToKeyArray, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrWait_NotifyName ("reached_end_node"), the script interface's GScr_Delete, Scr_Free; sets to 1 the bytes +0x4C, +0x48 of an object it holds (the level object for a notify); threads of BroScr_TankGunHull_5; in an SEH frame, its script strings released
void BroLvl_gela_Event8TankBridge(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005E5AC0 push 0xFFFFFFFF
    Push(c, 0x351894u);  // 005E5AC2 push 0x351894
    c.eax = R32(c.fs_base);  // 005E5AC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E5ACD push eax
    W32(c.fs_base, c.esp);  // 005E5ACE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 005E5AD5 sub esp, 0x34
    Push(c, c.ebx);  // 005E5AD8 push ebx
    Push(c, c.esi);  // 005E5AD9 push esi
    Push(c, c.edi);  // 005E5ADA push edi
    Push(c, c.ecx);  // 005E5ADB push ecx
    c.ecx = c.esp;  // 005E5ADC mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005E5ADE mov [esp+0x1C], esp
    Push(c, 0x808F34u);  // 005E5AE2 push 0x808F34
    CallAt(c, 0x0011EB50, 0x005E5AEC);  // 005E5AE7 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005E5AF1);  // 005E5AEC call 0x005BD800
    c.esp = c.esp + 0x4u;  // 005E5AF1 add esp, 0x04
    Push(c, 0x7FECD8u);  // 005E5AF4 push 0x7FECD8
    c.ecx = c.esp + 0x18u;  // 005E5AF9 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 005E5AFD mov esi, eax
    CallAt(c, 0x0011EB50, 0x005E5B04);  // 005E5AFF call 0x0011EB50
    c.ebx = 0u;  // 005E5B04 xor ebx, ebx
    Push(c, 0x80CA94u);  // 005E5B06 push 0x80CA94
    c.ecx = c.esp + 0x14u;  // 005E5B0B lea ecx, [esp+0x14]
    W32(c.esp + 0x4Cu, c.ebx);  // 005E5B0F mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x005E5B18);  // 005E5B13 call 0x0011EB50
    Push(c, 0x7FECC0u);  // 005E5B18 push 0x7FECC0
    c.ecx = c.esp + 0x10u;  // 005E5B1D lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005E5B21 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011EB50, 0x005E5B2B);  // 005E5B26 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005E5B2B xorps xmm0, xmm0
    Push(c, c.esi);  // 005E5B2E push esi
    c.eax = c.esp + 0x2Cu;  // 005E5B2F lea eax, [esp+0x2C]
    Push(c, c.eax);  // 005E5B33 push eax
    c.ecx = c.esp + 0x3Cu;  // 005E5B34 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005E5B38 push ecx
    c.edx = c.esp + 0x20u;  // 005E5B39 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005E5B3D push edx
    c.eax = c.esp + 0x20u;  // 005E5B3E lea eax, [esp+0x20]
    Push(c, c.eax);  // 005E5B42 push eax
    c.ecx = c.esp + 0x20u;  // 005E5B43 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005E5B47 push ecx
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 005E5B48 mov byte ptr [esp+0x60], 0x02
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005E5B4D movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005E5B53 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005E5B59 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005E5B5F movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005E5B65 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005E5B6B movss [esp+0x54], xmm0
    CallAt(c, R32(0x9222FCu), 0x005E5B77);  // 005E5B71 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 005E5B77 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 005E5B7A lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 005E5B7E mov esi, eax
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 005E5B80 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x005E5B8A);  // 005E5B85 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005E5B8A lea ecx, [esp+0x10]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 005E5B8E mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x005E5B97);  // 005E5B92 call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 005E5B97 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 005E5B9A lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.edi);  // 005E5B9E mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x005E5BA7);  // 005E5BA2 call 0x0011D640
    Push(c, 0x7F7820u);  // 005E5BA7 push 0x7F7820
    c.ecx = c.esp + 0x18u;  // 005E5BAC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005E5BB5);  // 005E5BB0 call 0x0011EB50
    Push(c, c.eax);  // 005E5BB5 push eax
    Push(c, c.ecx);  // 005E5BB6 push ecx
    c.eax = c.esp;  // 005E5BB7 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005E5BB9 mov [esp+0x18], esp
    Push(c, 0x168350u);  // 005E5BBD push 0x168350
    Push(c, c.ebx);  // 005E5BC2 push ebx
    Push(c, c.ebx);  // 005E5BC3 push ebx
    Push(c, c.ebx);  // 005E5BC4 push ebx
    Push(c, c.ebx);  // 005E5BC5 push ebx
    W32(c.esp + 0x64u, 0x3u);  // 005E5BC6 mov dword ptr [esp+0x64], 0x03
    W32(c.eax, c.esi);  // 005E5BCE mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x005E5BD5);  // 005E5BD0 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 005E5BD5 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 005E5BD8 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.edi);  // 005E5BDC mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x005E5BE5);  // 005E5BE0 call 0x0011D640
    Push(c, 0xBB8u);  // 005E5BE5 push 0xBB8
    Push(c, c.esi);  // 005E5BEA push esi
    CallAt(c, R32(0x922B94u), 0x005E5BF1);  // 005E5BEB call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 005E5BF1 add esp, 0x08
    Push(c, 0x82DDA8u);  // 005E5BF4 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 005E5BF9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E5C02);  // 005E5BFD call 0x0011EB50
    Push(c, 0x80CA80u);  // 005E5C02 push 0x80CA80
    c.ecx = c.esp + 0x18u;  // 005E5C07 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, 0x4u);  // 005E5C0B mov dword ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011EB50, 0x005E5C18);  // 005E5C13 call 0x0011EB50
    Push(c, c.ebx);  // 005E5C18 push ebx
    Push(c, c.ebx);  // 005E5C19 push ebx
    c.edx = c.esp + 0x18u;  // 005E5C1A lea edx, [esp+0x18]
    Push(c, c.edx);  // 005E5C1E push edx
    c.eax = c.esp + 0x20u;  // 005E5C1F lea eax, [esp+0x20]
    Push(c, c.eax);  // 005E5C23 push eax
    W8(c.esp + 0x58u, uint8_t(0x5u));  // 005E5C24 mov byte ptr [esp+0x58], 0x05
    CallAt(c, R32(0x9221D0u), 0x005E5C2F);  // 005E5C29 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 005E5C2F add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005E5C32 lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.eax);  // 005E5C36 mov [esp+0x18], eax
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 005E5C3A mov byte ptr [esp+0x48], 0x04
    CallAt(c, 0x0011D640, 0x005E5C44);  // 005E5C3F call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005E5C44 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.edi);  // 005E5C48 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x005E5C51);  // 005E5C4C call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005E5C51 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005E5C55 push ecx
    Push(c, c.esi);  // 005E5C56 push esi
    CallAt(c, R32(0x92287Cu), 0x005E5C5D);  // 005E5C57 call [0x0092287C]
    Push(c, c.esi);  // 005E5C5D push esi
    CallAt(c, R32(0x922880u), 0x005E5C64);  // 005E5C5E call [0x00922880]
    Push(c, 0x461C4000u);  // 005E5C64 push 0x461C4000
    Push(c, 0x3F800000u);  // 005E5C69 push 0x3F800000
    Push(c, c.esi);  // 005E5C6E push esi
    CallAt(c, R32(0x922890u), 0x005E5C75);  // 005E5C6F call [0x00922890]
    c.esp = c.esp + 0x18u;  // 005E5C75 add esp, 0x18
    W32(c.esp + 0x1Cu, c.ebx);  // 005E5C78 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 005E5C7C mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 005E5C80 mov [esp+0x24], ebx
    Push(c, 0x80C9A4u);  // 005E5C84 push 0x80C9A4
    c.ecx = c.esp + 0x18u;  // 005E5C89 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, 0x6u);  // 005E5C8D mov dword ptr [esp+0x4C], 0x06
    CallAt(c, 0x0011EB50, 0x005E5C9A);  // 005E5C95 call 0x0011EB50
    Push(c, c.ebx);  // 005E5C9A push ebx
    c.edx = c.esp + 0x20u;  // 005E5C9B lea edx, [esp+0x20]
    Push(c, c.edx);  // 005E5C9F push edx
    c.eax = 0xD786B4Cu;  // 005E5CA0 mov eax, 0xD786B4C
    Push(c, c.eax);  // 005E5CA5 push eax
    c.eax = c.esp + 0x20u;  // 005E5CA6 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005E5CAA push eax
    W8(c.esp + 0x58u, uint8_t(0x7u));  // 005E5CAB mov byte ptr [esp+0x58], 0x07
    CallAt(c, 0x0011F5D0, 0x005E5CB5);  // 005E5CB0 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005E5CB5 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005E5CB8 lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x6u));  // 005E5CBC mov byte ptr [esp+0x48], 0x06
    CallAt(c, 0x0011D640, 0x005E5CC6);  // 005E5CC1 call 0x0011D640
    c.esp = c.esp - 0xCu;  // 005E5CC6 sub esp, 0x0C
    c.ecx = c.esp;  // 005E5CC9 mov ecx, esp
    c.edx = c.esp + 0x28u;  // 005E5CCB lea edx, [esp+0x28]
    W32(c.esp + 0x20u, c.esp);  // 005E5CCF mov [esp+0x20], esp
    Push(c, c.edx);  // 005E5CD3 push edx
    W32(c.ecx, c.ebx);  // 005E5CD4 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 005E5CD6 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 005E5CD9 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x005E5CE1);  // 005E5CDC call 0x0045C270
    Push(c, c.ecx);  // 005E5CE1 push ecx
    c.eax = c.esp;  // 005E5CE2 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005E5CE4 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 005E5CE8 mov [eax], esi
    CallAt(c, 0x005E1DD0, 0x005E5CEF);  // 005E5CEA call 0x005E1DD0
    LoadSS(c, 0, R32(0x7BD0C8u));  // 005E5CEF movss xmm0, dword ptr [0x007BD0C8]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005E5CF7 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 005E5CFD movss xmm0, dword ptr [0x0083EBA8]
    Push(c, 0x14u);  // 005E5D05 push 0x14
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005E5D07 movss [esp+0x28], xmm0
    CallAt(c, R32(0x922928u), 0x005E5D13);  // 005E5D0D call [0x00922928]
    c.esp = c.esp + 0x14u;  // 005E5D13 add esp, 0x14
    if (c.eax != c.ebx) {  // 005E5D18 jz 0x005E5D3A
        c.ecx = R32(c.esp + 0x14u);  // 005E5D1A mov ecx, [esp+0x14]
        c.edx = R32(c.esp + 0x10u);  // 005E5D1E mov edx, [esp+0x10]
        W32(c.eax, 0x7F4A64u);  // 005E5D22 mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x5DD460u);  // 005E5D28 mov dword ptr [eax+0x04], 0x5DD460
        W32(c.eax + 0x8u, c.esi);  // 005E5D2F mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 005E5D32 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 005E5D35 mov [eax+0x10], edx
        goto loc_005E5D3C;  // 005E5D38 jmp 0x005E5D3C
    }
    c.eax = 0u;  // 005E5D3A xor eax, eax
loc_005E5D3C:
    Push(c, c.ebx);  // 005E5D3C push ebx
    Push(c, c.eax);  // 005E5D3D push eax
    Push(c, c.esi);  // 005E5D3E push esi
    Push(c, c.ebx);  // 005E5D3F push ebx
    Push(c, c.ebx);  // 005E5D40 push ebx
    Push(c, c.ebx);  // 005E5D41 push ebx
    CallAt(c, R32(0x92216Cu), 0x005E5D48);  // 005E5D42 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005E5D48 add esp, 0x18
    Push(c, 0x83ABFCu);  // 005E5D4B push 0x83ABFC
    Push(c, c.ecx);  // 005E5D50 push ecx
    c.eax = c.esp;  // 005E5D51 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005E5D53 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 005E5D57 mov [eax], esi
    CallAt(c, 0x0011E750, 0x005E5D5E);  // 005E5D59 call 0x0011E750
    Push(c, c.esi);  // 005E5D5E push esi
    CallAt(c, R32(0x922540u), 0x005E5D65);  // 005E5D5F call [0x00922540]
    c.eax = R32(c.esp + 0x28u);  // 005E5D65 mov eax, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 005E5D69 add esp, 0x0C
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x48u, c.edi);  // 005E5D6E mov [esp+0x48], edi
    if (ua != ub) {  // 005E5D72 jz 0x005E5D7D
        Push(c, c.eax);  // 005E5D74 push eax
        CallAt(c, 0x002F5E10, 0x005E5D7A);  // 005E5D75 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005E5D7A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x40u);  // 005E5D7D mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 005E5D81 pop edi
    c.esi = Pop(c);  // 005E5D82 pop esi
    W32(c.fs_base, c.ecx);  // 005E5D83 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005E5D8A pop ebx
    c.esp = c.esp + 0x40u;  // 005E5D8B add esp, 0x40
    return Ret(c);  // 005E5D8E ret
}

// BroLvl_gela_Event3ShrimpBeach (005E80C0): calls BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_zone02"), BroLvl_gela_Event0WaterMortars, BroLvl_gela_Event2Mortars, BroLvl_gela_Event0WaterMortars, BroScr_SpawnEventDronesCall_1 ("path_event03_shrimp_beach_"), the script interface's GScr_FindZone ("gela_dyn_vehicles1"), the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject, the script interface's GScr_GetEntArray ("pos_event3_higgins_drone_A"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("v_higgins_lcvp_intro"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_gela_Event3ShrimpBeach(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005E80C0 push 0xFFFFFFFF
    Push(c, 0x351B23u);  // 005E80C2 push 0x351B23
    c.eax = R32(c.fs_base);  // 005E80C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E80CD push eax
    W32(c.fs_base, c.esp);  // 005E80CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 005E80D5 sub esp, 0x20
    Push(c, c.ebx);  // 005E80D8 push ebx
    Push(c, c.ebp);  // 005E80D9 push ebp
    Push(c, c.esi);  // 005E80DA push esi
    Push(c, c.edi);  // 005E80DB push edi
    Push(c, c.ecx);  // 005E80DC push ecx
    c.ecx = c.esp;  // 005E80DD mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005E80DF mov [esp+0x14], esp
    Push(c, 0x80B920u);  // 005E80E3 push 0x80B920
    CallAt(c, 0x0011EB50, 0x005E80ED);  // 005E80E8 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005E80F2);  // 005E80ED call 0x005BD800
    LoadSS(c, 0, R32(0x83EB5Cu));  // 005E80F2 movss xmm0, dword ptr [0x0083EB5C]
    c.eax = c.esp;  // 005E80FA mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005E80FC mov [esp+0x14], esp
    W32(c.eax, c.xmm[0].u[0]);  // 005E8100 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB98u));  // 005E8104 movss xmm0, dword ptr [0x0083EB98]
    Push(c, c.ecx);  // 005E810C push ecx
    c.eax = c.esp;  // 005E810D mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005E810F mov [esp+0x18], esp
    W32(c.eax, c.xmm[0].u[0]);  // 005E8113 movss [eax], xmm0
    CallAt(c, 0x005E7720, 0x005E811C);  // 005E8117 call 0x005E7720
    LoadSS(c, 0, R32(0x83ED78u));  // 005E811C movss xmm0, dword ptr [0x0083ED78]
    c.esp = c.esp + 0x4u;  // 005E8124 add esp, 0x04
    c.eax = c.esp;  // 005E8127 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005E8129 mov [esp+0x14], esp
    W32(c.eax, c.xmm[0].u[0]);  // 005E812D movss [eax], xmm0
    LoadSS(c, 0, R32(0x83ECE8u));  // 005E8131 movss xmm0, dword ptr [0x0083ECE8]
    Push(c, c.ecx);  // 005E8139 push ecx
    c.eax = c.esp;  // 005E813A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005E813C mov [esp+0x18], esp
    W32(c.eax, c.xmm[0].u[0]);  // 005E8140 movss [eax], xmm0
    CallAt(c, 0x005E7A60, 0x005E8149);  // 005E8144 call 0x005E7A60
    LoadSS(c, 0, R32(0x83EB98u));  // 005E8149 movss xmm0, dword ptr [0x0083EB98]
    c.esp = c.esp + 0x4u;  // 005E8151 add esp, 0x04
    c.eax = c.esp;  // 005E8154 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005E8156 mov [esp+0x14], esp
    W32(c.eax, c.xmm[0].u[0]);  // 005E815A movss [eax], xmm0
    LoadSS(c, 0, R32(0x83ECE8u));  // 005E815E movss xmm0, dword ptr [0x0083ECE8]
    Push(c, c.ecx);  // 005E8166 push ecx
    c.eax = c.esp;  // 005E8167 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005E8169 mov [esp+0x18], esp
    W32(c.eax, c.xmm[0].u[0]);  // 005E816D movss [eax], xmm0
    CallAt(c, 0x005E7D80, 0x005E8176);  // 005E8171 call 0x005E7D80
    c.esp = c.esp + 0x8u;  // 005E8176 add esp, 0x08
    c.ebx = 0u;  // 005E8179 xor ebx, ebx
    c.esi = 0u;  // 005E817B xor esi, esi
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 005E817D or ebp, 0xFFFFFFFF
loc_005E8180:
    c.edi = R32(0x921EBCu);  // 005E8180 mov edi, [0x00921EBC]
    if (c.edi != c.ebx) {  // 005E8188 jz 0x005E818F
        c.edi = c.edi + 0x4u;  // 005E818A add edi, 0x04
        goto loc_005E8191;  // 005E818D jmp 0x005E8191
    }
    c.edi = 0u;  // 005E818F xor edi, edi
loc_005E8191:
    Push(c, c.esi);  // 005E8191 push esi
    c.eax = c.esp + 0x14u;  // 005E8192 lea eax, [esp+0x14]
    Push(c, 0x808EC8u);  // 005E8196 push 0x808EC8
    Push(c, c.eax);  // 005E819B push eax
    CallAt(c, 0x0011A7D0, 0x005E81A1);  // 005E819C call 0x0011A7D0
    c.esp = c.esp + 0x8u;  // 005E81A1 add esp, 0x08
    c.ecx = c.esp;  // 005E81A4 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005E81A6 mov [esp+0x18], esp
    Push(c, c.eax);  // 005E81AA push eax
    W32(c.esp + 0x40u, c.ebx);  // 005E81AB mov [esp+0x40], ebx
    CallAt(c, 0x0011D5E0, 0x005E81B4);  // 005E81AF call 0x0011D5E0
    Push(c, c.ecx);  // 005E81B4 push ecx
    c.ecx = R32(c.edi);  // 005E81B5 mov ecx, [edi]
    c.eax = c.esp;  // 005E81B7 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005E81B9 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005E81BD mov [eax], ecx
    CallAt(c, 0x00174F60, 0x005E81C4);  // 005E81BF call 0x00174F60
    c.esp = c.esp + 0x8u;  // 005E81C4 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005E81C7 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.ebp);  // 005E81CB mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x005E81D4);  // 005E81CF call 0x0011D640
    c.esi = c.esi + 1u;  // 005E81D4 inc esi
    c.eax = 0u;  // 005E81D5 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x6u)) ? 1u : 0u);  // 005E81DA setl al
    if (c.eax != c.ebx) goto loc_005E8180;  // 005E81DF jnz 0x005E8180
    Push(c, 0x808F48u);  // 005E81E1 push 0x808F48
    c.ecx = c.esp + 0x14u;  // 005E81E6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E81EF);  // 005E81EA call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 005E81EF lea edx, [esp+0x10]
    Push(c, c.edx);  // 005E81F3 push edx
    W32(c.esp + 0x3Cu, 0x1u);  // 005E81F4 mov dword ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x922494u), 0x005E8202);  // 005E81FC call [0x00922494]
    c.esi = c.eax;  // 005E8202 mov esi, eax
    Push(c, c.ebx);  // 005E8204 push ebx
    Push(c, c.esi);  // 005E8205 push esi
    CallAt(c, R32(0x9224A4u), 0x005E820C);  // 005E8206 call [0x009224A4]
    Push(c, c.esi);  // 005E820C push esi
    CallAt(c, 0x0011E780, 0x005E8212);  // 005E820D call 0x0011E780
    c.esp = c.esp + 0x10u;  // 005E8212 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005E8215 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.ebp);  // 005E8219 mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x005E8222);  // 005E821D call 0x0011D640
    Push(c, 0x80CC14u);  // 005E8222 push 0x80CC14
    c.ecx = c.esp + 0x14u;  // 005E8227 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E8230);  // 005E822B call 0x0011EB50
    Push(c, c.ebx);  // 005E8230 push ebx
    Push(c, c.ebx);  // 005E8231 push ebx
    Push(c, c.ebx);  // 005E8232 push ebx
    c.eax = c.esp + 0x1Cu;  // 005E8233 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005E8237 push 0xD786B4C
    Push(c, c.eax);  // 005E823C push eax
    W32(c.esp + 0x4Cu, 0x2u);  // 005E823D mov dword ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x9221C4u), 0x005E824B);  // 005E8245 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005E824B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005E824E lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 005E8252 mov ebx, eax
    W32(c.esp + 0x38u, c.ebp);  // 005E8254 mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x005E825D);  // 005E8258 call 0x0011D640
    Push(c, 0x83AB98u);  // 005E825D push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 005E8262 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E826B);  // 005E8266 call 0x0011EB50
    c.ecx = c.esp + 0x24u;  // 005E826B lea ecx, [esp+0x24]
    Push(c, c.ebx);  // 005E826F push ebx
    Push(c, c.ecx);  // 005E8270 push ecx
    W32(c.esp + 0x40u, 0x3u);  // 005E8271 mov dword ptr [esp+0x40], 0x03
    CallAt(c, R32(0x922B20u), 0x005E827F);  // 005E8279 call [0x00922B20]
    c.edx = R32(c.eax);  // 005E827F mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 005E8281 mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 005E8285 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 005E8288 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 005E828C mov edx, [eax+0x08]
    Push(c, 0x0u);  // 005E828F push 0x00
    c.eax = c.esp + 0x24u;  // 005E8291 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005E8295 push eax
    c.ecx = c.esp + 0x20u;  // 005E8296 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005E829A push ecx
    W32(c.esp + 0x34u, c.edx);  // 005E829B mov [esp+0x34], edx
    CallAt(c, R32(0x9222F0u), 0x005E82A5);  // 005E829F call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005E82A5 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005E82A8 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005E82AC mov edi, eax
    W32(c.esp + 0x38u, c.ebp);  // 005E82AE mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x005E82B7);  // 005E82B2 call 0x0011D640
    Push(c, 0x80A38Cu);  // 005E82B7 push 0x80A38C
    c.ecx = c.esp + 0x14u;  // 005E82BC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E82C5);  // 005E82C0 call 0x0011EB50
    Push(c, c.esi);  // 005E82C5 push esi
    c.edx = c.esp + 0x14u;  // 005E82C6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005E82CA push edx
    Push(c, c.edi);  // 005E82CB push edi
    W32(c.esp + 0x44u, 0x4u);  // 005E82CC mov dword ptr [esp+0x44], 0x04
    CallAt(c, R32(0x922548u), 0x005E82DA);  // 005E82D4 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005E82DA add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 005E82DD lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.ebp);  // 005E82E1 mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x005E82EA);  // 005E82E5 call 0x0011D640
    c.eax = c.esp + 0x24u;  // 005E82EA lea eax, [esp+0x24]
    Push(c, c.ebx);  // 005E82EE push ebx
    Push(c, c.eax);  // 005E82EF push eax
    CallAt(c, R32(0x922BA0u), 0x005E82F6);  // 005E82F0 call [0x00922BA0]
    Push(c, c.ecx);  // 005E82F6 push ecx
    c.ecx = c.esp;  // 005E82F7 mov ecx, esp
    c.edx = R32(c.eax);  // 005E82F9 mov edx, [eax]
    W32(c.ecx, c.edx);  // 005E82FB mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 005E82FD mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005E8300 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 005E8303 mov [ecx+0x04], edx
    Push(c, c.edi);  // 005E8306 push edi
    W32(c.ecx + 0x8u, c.eax);  // 005E8307 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x005E8310);  // 005E830A call [0x00922BA4]
    Push(c, 0xCu);  // 005E8310 push 0x0C
    CallAt(c, R32(0x922928u), 0x005E8318);  // 005E8312 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 005E8318 add esp, 0x14
    if (c.eax != 0) {  // 005E831D jz 0x005E8331
        W32(c.eax, 0x7F5BA0u);  // 005E831F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BEF20u);  // 005E8325 mov dword ptr [eax+0x04], 0x5BEF20
        W32(c.eax + 0x8u, c.edi);  // 005E832C mov [eax+0x08], edi
        goto loc_005E8333;  // 005E832F jmp 0x005E8333
    }
    c.eax = 0u;  // 005E8331 xor eax, eax
loc_005E8333:
    Push(c, 0x0u);  // 005E8333 push 0x00
    Push(c, c.eax);  // 005E8335 push eax
    Push(c, c.edi);  // 005E8336 push edi
    Push(c, 0x0u);  // 005E8337 push 0x00
    Push(c, 0x0u);  // 005E8339 push 0x00
    Push(c, 0x0u);  // 005E833B push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E8343);  // 005E833D call [0x0092216C]
    c.ecx = R32(c.esp + 0x48u);  // 005E8343 mov ecx, [esp+0x48]
    c.esp = c.esp + 0x18u;  // 005E8347 add esp, 0x18
    c.edi = Pop(c);  // 005E834A pop edi
    c.esi = Pop(c);  // 005E834B pop esi
    c.ebp = Pop(c);  // 005E834C pop ebp
    W32(c.fs_base, c.ecx);  // 005E834D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005E8354 pop ebx
    c.esp = c.esp + 0x2Cu;  // 005E8355 add esp, 0x2C
    return Ret(c);  // 005E8358 ret
}

// BroLvl_gela_HashMap_Index_PROLOGUE_4641E0_HashMap_Find_PROLOGUE (005F5550): calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_Wait, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_Wait, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_Wait, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_Wait
void BroLvl_gela_HashMap_Index_PROLOGUE_4641E0_HashMap_Find_PROLOGUE(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 005F5550 sub esp, 0x30
    c.ecx = R32(0x921EBCu);  // 005F5553 mov ecx, [0x00921EBC]
    Push(c, c.esi);  // 005F5559 push esi
    c.eax = c.esp + 0x4u;  // 005F555A lea eax, [esp+0x04]
    Push(c, c.eax);  // 005F555E push eax
    c.ecx = c.ecx + 0x19Cu;  // 005F555F add ecx, 0x19C
    W32(c.esp + 0x14u, 0x7713D51u);  // 005F5565 mov dword ptr [esp+0x14], 0x7713D51
    W32(c.esp + 0x8u, 0x3F132652u);  // 005F556D mov dword ptr [esp+0x08], 0x3F132652
    CallAt(c, 0x004641E0, 0x005F557A);  // 005F5575 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 005F557A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005F557E push ecx
    c.esi = c.eax;  // 005F557F mov esi, eax
    c.edx = c.esp + 0x8u;  // 005F5581 lea edx, [esp+0x08]
    Push(c, c.edx);  // 005F5585 push edx
    c.ecx = c.esi;  // 005F5586 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005F558D);  // 005F5588 call 0x0045E6D0
    c.eax = R32(c.esp + 0x4u);  // 005F558D mov eax, [esp+0x04]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005F5594 jnz 0x005F55B9
        c.eax = c.esp + 0x10u;  // 005F5596 lea eax, [esp+0x10]
        Push(c, c.eax);  // 005F559A push eax
        c.ecx = c.esp + 0x8u;  // 005F559B lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 005F559F push ecx
        c.ecx = c.esi;  // 005F55A0 mov ecx, esi
        W32(c.esp + 0x18u, 0x7713D51u);  // 005F55A2 mov dword ptr [esp+0x18], 0x7713D51
        W32(c.esp + 0x1Cu, 0x0u);  // 005F55AA mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x005F55B7);  // 005F55B2 call 0x004608A0
        c.eax = R32(c.eax);  // 005F55B7 mov eax, [eax]
    }
    c.edx = R32(0x8C98FCu);  // 005F55B9 mov edx, [0x008C98FC]
    W32(c.eax + 0xCu, c.edx);  // 005F55BF mov [eax+0x0C], edx
    c.eax = R32(0x921EBCu);  // 005F55C2 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8BCu);  // 005F55C7 mov ecx, [eax+0x8BC]
    Push(c, c.ecx);  // 005F55CD push ecx
    c.edx = c.esp + 0x20u;  // 005F55CE lea edx, [esp+0x20]
    Push(c, c.edx);  // 005F55D2 push edx
    CallAt(c, R32(0x922BA0u), 0x005F55D9);  // 005F55D3 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 005F55D9 mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 005F55DB mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F55DF mov edx, [eax+0x04]
    c.ecx = R32(0x921EBCu);  // 005F55E2 mov ecx, [0x00921EBC]
    W32(c.esp + 0x1Cu, c.edx);  // 005F55E8 mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 005F55EC mov eax, [eax+0x08]
    W32(c.esp + 0x20u, c.eax);  // 005F55EF mov [esp+0x20], eax
    c.edx = R32(c.ecx + 0x8BCu);  // 005F55F3 mov edx, [ecx+0x8BC]
    Push(c, c.edx);  // 005F55F9 push edx
    c.eax = c.esp + 0x34u;  // 005F55FA lea eax, [esp+0x34]
    Push(c, c.eax);  // 005F55FE push eax
    CallAt(c, R32(0x922B20u), 0x005F5605);  // 005F55FF call [0x00922B20]
    c.ecx = R32(c.eax);  // 005F5605 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 005F5607 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F560B mov edx, [eax+0x04]
    c.ecx = R32(0x8C98FCu);  // 005F560E mov ecx, [0x008C98FC]
    W32(c.esp + 0x18u, c.edx);  // 005F5614 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 005F5618 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 005F561B push ecx
    c.ecx = R32(0x921EBCu);  // 005F561C mov ecx, [0x00921EBC]
    W32(c.esp + 0x20u, c.eax);  // 005F5622 mov [esp+0x20], eax
    c.edx = c.esp + 0x24u;  // 005F5626 lea edx, [esp+0x24]
    Push(c, c.edx);  // 005F562A push edx
    c.edx = R32(c.ecx + 0x8BCu);  // 005F562B mov edx, [ecx+0x8BC]
    c.eax = c.esp + 0x1Cu;  // 005F5631 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005F5635 push eax
    Push(c, 0x3CD7EE2Cu);  // 005F5636 push 0x3CD7EE2C
    Push(c, c.edx);  // 005F563B push edx
    CallAt(c, R32(0x9224C0u), 0x005F5642);  // 005F563C call [0x009224C0]
    Push(c, 0x40400000u);  // 005F5642 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005F564C);  // 005F5647 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005F564C mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8BCu);  // 005F5651 mov ecx, [eax+0x8BC]
    Push(c, c.ecx);  // 005F5657 push ecx
    c.edx = c.esp + 0x54u;  // 005F5658 lea edx, [esp+0x54]
    Push(c, c.edx);  // 005F565C push edx
    CallAt(c, R32(0x922BA0u), 0x005F5663);  // 005F565D call [0x00922BA0]
    c.ecx = R32(c.eax);  // 005F5663 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 005F5665 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F5669 mov edx, [eax+0x04]
    c.ecx = R32(0x921EBCu);  // 005F566C mov ecx, [0x00921EBC]
    W32(c.esp + 0x44u, c.edx);  // 005F5672 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 005F5676 mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.eax);  // 005F5679 mov [esp+0x48], eax
    c.edx = R32(c.ecx + 0x8BCu);  // 005F567D mov edx, [ecx+0x8BC]
    Push(c, c.edx);  // 005F5683 push edx
    c.eax = c.esp + 0x50u;  // 005F5684 lea eax, [esp+0x50]
    Push(c, c.eax);  // 005F5688 push eax
    CallAt(c, R32(0x922B20u), 0x005F568F);  // 005F5689 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005F568F mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 005F5691 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F5695 mov edx, [eax+0x04]
    c.ecx = R32(0x8C98FCu);  // 005F5698 mov ecx, [0x008C98FC]
    W32(c.esp + 0x40u, c.edx);  // 005F569E mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 005F56A2 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 005F56A5 push ecx
    c.ecx = R32(0x921EBCu);  // 005F56A6 mov ecx, [0x00921EBC]
    W32(c.esp + 0x48u, c.eax);  // 005F56AC mov [esp+0x48], eax
    c.edx = c.esp + 0x4Cu;  // 005F56B0 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 005F56B4 push edx
    c.edx = R32(c.ecx + 0x8BCu);  // 005F56B5 mov edx, [ecx+0x8BC]
    c.eax = c.esp + 0x44u;  // 005F56BB lea eax, [esp+0x44]
    Push(c, c.eax);  // 005F56BF push eax
    Push(c, 0x3CD7EE2Cu);  // 005F56C0 push 0x3CD7EE2C
    Push(c, c.edx);  // 005F56C5 push edx
    CallAt(c, R32(0x9224C0u), 0x005F56CC);  // 005F56C6 call [0x009224C0]
    c.esp = c.esp + 0x4Cu;  // 005F56CC add esp, 0x4C
    Push(c, 0x40400000u);  // 005F56CF push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005F56D9);  // 005F56D4 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005F56D9 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8BCu);  // 005F56DE mov ecx, [eax+0x8BC]
    Push(c, c.ecx);  // 005F56E4 push ecx
    c.edx = c.esp + 0x30u;  // 005F56E5 lea edx, [esp+0x30]
    Push(c, c.edx);  // 005F56E9 push edx
    CallAt(c, R32(0x922BA0u), 0x005F56F0);  // 005F56EA call [0x00922BA0]
    c.ecx = R32(c.eax);  // 005F56F0 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 005F56F2 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F56F6 mov edx, [eax+0x04]
    c.ecx = R32(0x921EBCu);  // 005F56F9 mov ecx, [0x00921EBC]
    W32(c.esp + 0x20u, c.edx);  // 005F56FF mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 005F5703 mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.eax);  // 005F5706 mov [esp+0x24], eax
    c.edx = R32(c.ecx + 0x8BCu);  // 005F570A mov edx, [ecx+0x8BC]
    Push(c, c.edx);  // 005F5710 push edx
    c.eax = c.esp + 0x2Cu;  // 005F5711 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 005F5715 push eax
    CallAt(c, R32(0x922B20u), 0x005F571C);  // 005F5716 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005F571C mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 005F571E mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F5722 mov edx, [eax+0x04]
    c.ecx = R32(0x8C98FCu);  // 005F5725 mov ecx, [0x008C98FC]
    W32(c.esp + 0x1Cu, c.edx);  // 005F572B mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 005F572F mov eax, [eax+0x08]
    Push(c, c.ecx);  // 005F5732 push ecx
    c.ecx = R32(0x921EBCu);  // 005F5733 mov ecx, [0x00921EBC]
    W32(c.esp + 0x24u, c.eax);  // 005F5739 mov [esp+0x24], eax
    c.edx = c.esp + 0x28u;  // 005F573D lea edx, [esp+0x28]
    Push(c, c.edx);  // 005F5741 push edx
    c.edx = R32(c.ecx + 0x8BCu);  // 005F5742 mov edx, [ecx+0x8BC]
    c.eax = c.esp + 0x20u;  // 005F5748 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005F574C push eax
    Push(c, 0x3CD7EE2Cu);  // 005F574D push 0x3CD7EE2C
    Push(c, c.edx);  // 005F5752 push edx
    CallAt(c, R32(0x9224C0u), 0x005F5759);  // 005F5753 call [0x009224C0]
    Push(c, 0x40400000u);  // 005F5759 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005F5763);  // 005F575E call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005F5763 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8BCu);  // 005F5768 mov ecx, [eax+0x8BC]
    Push(c, c.ecx);  // 005F576E push ecx
    c.edx = c.esp + 0x58u;  // 005F576F lea edx, [esp+0x58]
    Push(c, c.edx);  // 005F5773 push edx
    CallAt(c, R32(0x922BA0u), 0x005F577A);  // 005F5774 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 005F577A mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 005F577C mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F5780 mov edx, [eax+0x04]
    c.ecx = R32(0x921EBCu);  // 005F5783 mov ecx, [0x00921EBC]
    W32(c.esp + 0x48u, c.edx);  // 005F5789 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 005F578D mov eax, [eax+0x08]
    W32(c.esp + 0x4Cu, c.eax);  // 005F5790 mov [esp+0x4C], eax
    c.edx = R32(c.ecx + 0x8BCu);  // 005F5794 mov edx, [ecx+0x8BC]
    Push(c, c.edx);  // 005F579A push edx
    c.eax = c.esp + 0x54u;  // 005F579B lea eax, [esp+0x54]
    Push(c, c.eax);  // 005F579F push eax
    CallAt(c, R32(0x922B20u), 0x005F57A6);  // 005F57A0 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005F57A6 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 005F57A8 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F57AC mov edx, [eax+0x04]
    c.ecx = R32(0x8C98FCu);  // 005F57AF mov ecx, [0x008C98FC]
    W32(c.esp + 0x44u, c.edx);  // 005F57B5 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 005F57B9 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 005F57BC push ecx
    c.ecx = R32(0x921EBCu);  // 005F57BD mov ecx, [0x00921EBC]
    W32(c.esp + 0x4Cu, c.eax);  // 005F57C3 mov [esp+0x4C], eax
    c.edx = c.esp + 0x50u;  // 005F57C7 lea edx, [esp+0x50]
    Push(c, c.edx);  // 005F57CB push edx
    c.edx = R32(c.ecx + 0x8BCu);  // 005F57CC mov edx, [ecx+0x8BC]
    c.eax = c.esp + 0x48u;  // 005F57D2 lea eax, [esp+0x48]
    Push(c, c.eax);  // 005F57D6 push eax
    Push(c, 0x3CD7EE2Cu);  // 005F57D7 push 0x3CD7EE2C
    Push(c, c.edx);  // 005F57DC push edx
    CallAt(c, R32(0x9224C0u), 0x005F57E3);  // 005F57DD call [0x009224C0]
    c.esp = c.esp + 0x50u;  // 005F57E3 add esp, 0x50
    Push(c, 0x40400000u);  // 005F57E6 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005F57F0);  // 005F57EB call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005F57F0 add esp, 0x04
    c.esi = Pop(c);  // 005F57F3 pop esi
    c.esp = c.esp + 0x30u;  // 005F57F4 add esp, 0x30
    return Ret(c);  // 005F57F7 ret
}

// BroLvl_gela_WaitTill_Wait_targetname (005F8870): calls Scr_WaitTill, Scr_Wait, the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetInt_7e8, the script interface's GScr_GetNode ("targetname", "event6_parker_death"), the script interface's GScr_SetGoalPosFromNode, ScrWait_NotifyName ("goal"), the script interface's Scr_RandomFloat, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, Scr_Wait, the script interface's Scr_QueueNotify, Scr_HashName ("stop magic bullet shield"), the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, BroScr_DeathPhysicsLaunchNoForce, the script interface's ScrEnt_GetOrigin, the script interface's GScr_DoDamage, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x40200000, 0x40A00000, 0x3FA66666, 0x2D88A3C8, 0x40400000, 0xF11A9E12, 0x461C4000, 0xA4BF3D99); sets to 1 the byte +0x64 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_WaitTill_Wait_targetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005F8870 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005F8876 push 0xFFFFFFFF
    Push(c, 0x35280Du);  // 005F8878 push 0x35280D
    Push(c, c.eax);  // 005F887D push eax
    c.eax = R32(0x921EBCu);  // 005F887E mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005F8883 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 005F888A sub esp, 0x48
    ua = c.eax;
    Push(c, c.esi);  // 005F888F push esi
    if (ua != 0) {  // 005F8890 jz 0x005F8897
        c.ecx = c.eax + 0x4u;  // 005F8892 lea ecx, [eax+0x04]
        goto loc_005F8899;  // 005F8895 jmp 0x005F8899
    }
    c.ecx = 0u;  // 005F8897 xor ecx, ecx
loc_005F8899:
    c.eax = 0x64BD5E8Eu;  // 005F8899 mov eax, 0x64BD5E8E
    Push(c, c.eax);  // 005F889E push eax
    Push(c, c.ecx);  // 005F889F push ecx
    W32(c.esp + 0x14u, c.esp);  // 005F88A0 mov [esp+0x14], esp
    c.ecx = R32(c.ecx);  // 005F88A4 mov ecx, [ecx]
    c.eax = c.esp;  // 005F88A6 mov eax, esp
    W32(c.eax, c.ecx);  // 005F88A8 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005F88AF);  // 005F88AA call 0x0011E570
    Push(c, 0x40200000u);  // 005F88AF push 0x40200000
    CallAt(c, 0x0011E4F0, 0x005F88B9);  // 005F88B4 call 0x0011E4F0
    c.edx = R32(0x921EBCu);  // 005F88B9 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x88Cu);  // 005F88BF mov eax, [edx+0x88C]
    Push(c, 0x40A00000u);  // 005F88C5 push 0x40A00000
    Push(c, c.eax);  // 005F88CA push eax
    CallAt(c, R32(0x922DF4u), 0x005F88D1);  // 005F88CB call [0x00922DF4]
    c.ecx = R32(0x921EBCu);  // 005F88D1 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x88Cu);  // 005F88D7 mov edx, [ecx+0x88C]
    Push(c, 0x1u);  // 005F88DD push 0x01
    Push(c, c.edx);  // 005F88DF push edx
    CallAt(c, R32(0x922D14u), 0x005F88E6);  // 005F88E0 call [0x00922D14]
    c.esp = c.esp + 0x1Cu;  // 005F88E6 add esp, 0x1C
    Push(c, 0x82DDA8u);  // 005F88E9 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 005F88EE lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005F88F7);  // 005F88F2 call 0x0011EB50
    Push(c, 0x80D5C4u);  // 005F88F7 push 0x80D5C4
    c.ecx = c.esp + 0x8u;  // 005F88FC lea ecx, [esp+0x08]
    W32(c.esp + 0x58u, 0x0u);  // 005F8900 mov dword ptr [esp+0x58], 0x00
    CallAt(c, 0x0011EB50, 0x005F890D);  // 005F8908 call 0x0011EB50
    Push(c, 0x0u);  // 005F890D push 0x00
    Push(c, 0x0u);  // 005F890F push 0x00
    c.eax = c.esp + 0x10u;  // 005F8911 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005F8915 push eax
    c.ecx = c.esp + 0x10u;  // 005F8916 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005F891A push ecx
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 005F891B mov byte ptr [esp+0x64], 0x01
    CallAt(c, R32(0x9221CCu), 0x005F8926);  // 005F8920 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005F8926 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0xCu, c.eax);  // 005F892C mov [esp+0x0C], eax
    if (ua == ub) {  // 005F8930 jnz 0x005F893A
        W32(c.esp + 0xCu, 0x0u);  // 005F8932 mov dword ptr [esp+0x0C], 0x00
    }
    c.ecx = c.esp + 0x4u;  // 005F893A lea ecx, [esp+0x04]
    W8(c.esp + 0x54u, uint8_t(0x0u));  // 005F893E mov byte ptr [esp+0x54], 0x00
    CallAt(c, 0x0011D640, 0x005F8948);  // 005F8943 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 005F8948 lea ecx, [esp+0x08]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 005F894C mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F8959);  // 005F8954 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005F8959 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x88Cu);  // 005F895F mov eax, [edx+0x88C]
    c.ecx = c.esp + 0xCu;  // 005F8965 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005F8969 push ecx
    Push(c, c.eax);  // 005F896A push eax
    CallAt(c, R32(0x922688u), 0x005F8971);  // 005F896B call [0x00922688]
    c.edx = R32(0x921EBCu);  // 005F8971 mov edx, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005F8977 add esp, 0x08
    Push(c, 0x83AD18u);  // 005F897A push 0x83AD18
    Push(c, c.ecx);  // 005F897F push ecx
    c.ecx = R32(c.edx + 0x88Cu);  // 005F8980 mov ecx, [edx+0x88C]
    c.eax = c.esp;  // 005F8986 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005F8988 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 005F898C mov [eax], ecx
    CallAt(c, 0x0011E750, 0x005F8993);  // 005F898E call 0x0011E750
    Push(c, 0x3FA66666u);  // 005F8993 push 0x3FA66666
    CallAt(c, R32(0x922230u), 0x005F899E);  // 005F8998 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005F899E fadd [0x0083EBA8]
    c.esp = c.esp + 0x8u;  // 005F89A4 add esp, 0x08
    FstpF(c, c.esp);  // 005F89A7 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005F89AF);  // 005F89AA call 0x0011E4F0
    c.edx = R32(0x921EBCu);  // 005F89AF mov edx, [0x00921EBC]
    c.esi = R32(c.edx + 0x88Cu);  // 005F89B5 mov esi, [edx+0x88C]
    Push(c, 0xCu);  // 005F89BB push 0x0C
    CallAt(c, R32(0x922928u), 0x005F89C3);  // 005F89BD call [0x00922928]
    c.esp = c.esp + 0x8u;  // 005F89C3 add esp, 0x08
    if (c.eax != 0) {  // 005F89C8 jz 0x005F89DC
        W32(c.eax, 0x7F5BA0u);  // 005F89CA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5F3A90u);  // 005F89D0 mov dword ptr [eax+0x04], 0x5F3A90
        W32(c.eax + 0x8u, c.esi);  // 005F89D7 mov [eax+0x08], esi
        goto loc_005F89DE;  // 005F89DA jmp 0x005F89DE
    }
    c.eax = 0u;  // 005F89DC xor eax, eax
loc_005F89DE:
    Push(c, 0x0u);  // 005F89DE push 0x00
    Push(c, c.eax);  // 005F89E0 push eax
    Push(c, c.esi);  // 005F89E1 push esi
    Push(c, 0x0u);  // 005F89E2 push 0x00
    Push(c, 0x0u);  // 005F89E4 push 0x00
    Push(c, 0x0u);  // 005F89E6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F89EE);  // 005F89E8 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005F89EE mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005F89F3 add esp, 0x18
    if (c.eax != 0) {  // 005F89F8 jz 0x005F89FF
        c.eax = c.eax + 0x4u;  // 005F89FA add eax, 0x04
        goto loc_005F8A01;  // 005F89FD jmp 0x005F8A01
    }
    c.eax = 0u;  // 005F89FF xor eax, eax
loc_005F8A01:
    c.eax = R32(c.eax);  // 005F8A01 mov eax, [eax]
    Push(c, 0x2D88A3C8u);  // 005F8A03 push 0x2D88A3C8
    Push(c, c.eax);  // 005F8A08 push eax
    CallAt(c, R32(0x9221A4u), 0x005F8A0F);  // 005F8A09 call [0x009221A4]
    Push(c, 0x40400000u);  // 005F8A0F push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005F8A19);  // 005F8A14 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005F8A19 mov eax, [0x00921EBC]
    c.esp = c.esp + 0xCu;  // 005F8A1E add esp, 0x0C
    if (c.eax != 0) {  // 005F8A23 jz 0x005F8A2A
        c.eax = c.eax + 0x4u;  // 005F8A25 add eax, 0x04
        goto loc_005F8A2C;  // 005F8A28 jmp 0x005F8A2C
    }
    c.eax = 0u;  // 005F8A2A xor eax, eax
loc_005F8A2C:
    c.eax = R32(c.eax);  // 005F8A2C mov eax, [eax]
    Push(c, 0xF11A9E12u);  // 005F8A2E push 0xF11A9E12
    Push(c, c.eax);  // 005F8A33 push eax
    CallAt(c, R32(0x9221A4u), 0x005F8A3A);  // 005F8A34 call [0x009221A4]
    c.esi = R32(0x921EBCu);  // 005F8A3A mov esi, [0x00921EBC]
    c.eax = c.esp + 0x10u;  // 005F8A40 lea eax, [esp+0x10]
    Push(c, 0x7F64F4u);  // 005F8A44 push 0x7F64F4
    Push(c, c.eax);  // 005F8A49 push eax
    c.esi = c.esi + 0x88Cu;  // 005F8A4A add esi, 0x88C
    CallAt(c, 0x0011D890, 0x005F8A55);  // 005F8A50 call 0x0011D890
    c.eax = R32(c.eax);  // 005F8A55 mov eax, [eax]
    c.esi = R32(c.esi);  // 005F8A57 mov esi, [esi]
    Push(c, c.eax);  // 005F8A59 push eax
    Push(c, c.esi);  // 005F8A5A push esi
    CallAt(c, R32(0x9221A4u), 0x005F8A61);  // 005F8A5B call [0x009221A4]
    Push(c, 0x2u);  // 005F8A61 push 0x02
    CallAt(c, 0x0011E540, 0x005F8A68);  // 005F8A63 call 0x0011E540
    c.esp = c.esp + 0x1Cu;  // 005F8A68 add esp, 0x1C
    Push(c, 0x83AB88u);  // 005F8A6B push 0x83AB88
    c.ecx = c.esp + 0xCu;  // 005F8A70 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005F8A79);  // 005F8A74 call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005F8A79 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x88Cu);  // 005F8A7F mov edx, [ecx+0x88C]
    Push(c, c.edx);  // 005F8A85 push edx
    c.eax = c.esp + 0x38u;  // 005F8A86 lea eax, [esp+0x38]
    Push(c, c.eax);  // 005F8A8A push eax
    W32(c.esp + 0x5Cu, 0x2u);  // 005F8A8B mov dword ptr [esp+0x5C], 0x02
    CallAt(c, R32(0x922B20u), 0x005F8A99);  // 005F8A93 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005F8A99 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005F8A9B mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005F8A9E mov eax, [eax+0x08]
    W32(c.esp + 0x18u, c.ecx);  // 005F8AA1 mov [esp+0x18], ecx
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 005F8AA5 movss xmm2, dword ptr [esp+0x18]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83EBA0u));  // 005F8AAB addss xmm2, [0x0083EBA0]
    W32(c.esp + 0x1Cu, c.edx);  // 005F8AB3 mov [esp+0x1C], edx
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 005F8AB7 movss xmm1, dword ptr [esp+0x1C]
    Push(c, 0x0u);  // 005F8ABD push 0x00
    c.ecx = c.esp + 0x28u;  // 005F8ABF lea ecx, [esp+0x28]
    W32(c.esp + 0x24u, c.eax);  // 005F8AC3 mov [esp+0x24], eax
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 005F8AC7 movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83F11Cu));  // 005F8ACD addss xmm0, [0x0083F11C]
    Push(c, c.ecx);  // 005F8AD5 push ecx
    c.edx = c.esp + 0x18u;  // 005F8AD6 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005F8ADA push edx
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 005F8ADB movss [esp+0x30], xmm2
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 005F8AE1 movss [esp+0x34], xmm1
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005F8AE7 movss [esp+0x38], xmm0
    CallAt(c, R32(0x9222F0u), 0x005F8AF3);  // 005F8AED call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005F8AF3 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005F8AF6 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 005F8AFA mov esi, eax
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 005F8AFC mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F8B09);  // 005F8B04 call 0x0011D640
    LoadSS(c, 0, R32(0x83ED04u));  // 005F8B09 movss xmm0, dword ptr [0x0083ED04]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 005F8B11 movss [esp+0x08], xmm0
    c.eax = R32(c.esp + 0x8u);  // 005F8B17 mov eax, [esp+0x08]
    Push(c, c.eax);  // 005F8B1B push eax
    Push(c, c.ecx);  // 005F8B1C push ecx
    c.eax = c.esp;  // 005F8B1D mov eax, esp
    W32(c.eax, c.esi);  // 005F8B1F mov [eax], esi
    W32(c.esp + 0x10u, c.esp);  // 005F8B21 mov [esp+0x10], esp
    Push(c, c.ecx);  // 005F8B25 push ecx
    c.ecx = R32(0x921EBCu);  // 005F8B26 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x88Cu);  // 005F8B2C mov edx, [ecx+0x88C]
    c.eax = c.esp;  // 005F8B32 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005F8B34 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 005F8B38 mov [eax], edx
    CallAt(c, 0x001285E0, 0x005F8B3F);  // 005F8B3A call 0x001285E0
    c.eax = R32(0x921EBCu);  // 005F8B3F mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x88Cu);  // 005F8B44 mov ecx, [eax+0x88C]
    Push(c, c.ecx);  // 005F8B4A push ecx
    c.edx = c.esp + 0x50u;  // 005F8B4B lea edx, [esp+0x50]
    Push(c, c.edx);  // 005F8B4F push edx
    CallAt(c, R32(0x922B20u), 0x005F8B56);  // 005F8B50 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005F8B56 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 005F8B58 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F8B5C mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 005F8B5F mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 005F8B63 mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.eax);  // 005F8B66 mov [esp+0x44], eax
    c.edx = R32(0x921EBCu);  // 005F8B6A mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x88Cu);  // 005F8B70 mov eax, [edx+0x88C]
    c.ecx = c.esp + 0x3Cu;  // 005F8B76 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005F8B7A push ecx
    Push(c, 0x461C4000u);  // 005F8B7B push 0x461C4000
    Push(c, c.eax);  // 005F8B80 push eax
    CallAt(c, R32(0x922558u), 0x005F8B87);  // 005F8B81 call [0x00922558]
    c.eax = R32(0x921EBCu);  // 005F8B87 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x20u;  // 005F8B8C add esp, 0x20
    if (c.eax != 0) {  // 005F8B91 jz 0x005F8B98
        c.eax = c.eax + 0x4u;  // 005F8B93 add eax, 0x04
        goto loc_005F8B9A;  // 005F8B96 jmp 0x005F8B9A
    }
    c.eax = 0u;  // 005F8B98 xor eax, eax
loc_005F8B9A:
    c.ecx = R32(c.eax);  // 005F8B9A mov ecx, [eax]
    Push(c, 0xA4BF3D99u);  // 005F8B9C push 0xA4BF3D99
    Push(c, c.ecx);  // 005F8BA1 push ecx
    CallAt(c, R32(0x9221A4u), 0x005F8BA8);  // 005F8BA2 call [0x009221A4]
    c.ecx = R32(c.esp + 0x54u);  // 005F8BA8 mov ecx, [esp+0x54]
    c.esp = c.esp + 0x8u;  // 005F8BAC add esp, 0x08
    W32(c.fs_base, c.ecx);  // 005F8BAF mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005F8BB6 pop esi
    c.esp = c.esp + 0x54u;  // 005F8BB7 add esp, 0x54
    return Ret(c);  // 005F8BBA ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005BEA60) { decomp::BroLvl_gela_EndOn_GetOrigin_artillery_water(ctx); }
DECOMP_FUNC(005C4300) { decomp::BroLvl_gela_script_delay_min_script_delay_max_start(ctx); }
DECOMP_FUNC(005C6580) { decomp::BroLvl_gela_script_delay_min_script_delay_max_start_5C6580(ctx); }
DECOMP_FUNC(005C7CA0) { decomp::BroLvl_gela_RandomBoneHits_3(ctx); }
DECOMP_FUNC(005CAE2D) { decomp::BroLvl_gela_DynArray_Resize_IsSentient_trig_evnt02_kcheck220(ctx); }
DECOMP_FUNC(005CC68D) { decomp::BroLvl_gela_DynArray_Resize_IsAI_trig_evnt02_kcheck250(ctx); }
DECOMP_FUNC(005CEA20) { decomp::BroLvl_gela_EndOnString_GetEntArray_stop_gliders(ctx); }
DECOMP_FUNC(005D0DF0) { decomp::BroLvl_gela_Event8SideBattle(ctx); }
DECOMP_FUNC(005D9B60) { decomp::BroLvl_gela_Event3TrenchA(ctx); }
DECOMP_FUNC(005DBAD0) { decomp::BroLvl_gela_Event6SideBattle(ctx); }
DECOMP_FUNC(005DC7E0) { decomp::BroLvl_gela_FriendlyFireLines(ctx); }
DECOMP_FUNC(005DD6A0) { decomp::BroLvl_gela_StartThreadFunctor1_ScrIface_Jump9E8(ctx); }
DECOMP_FUNC(005DE520) { decomp::BroLvl_gela_CheckpointTownEntrance(ctx); }
DECOMP_FUNC(005DEB88) { decomp::BroLvl_gela_DynArray_Resize_Ent_SetSightFlags_trig_evnt02_mg_nest_start(ctx); }
DECOMP_FUNC(005E5AC0) { decomp::BroLvl_gela_Event8TankBridge(ctx); }
DECOMP_FUNC(005E80C0) { decomp::BroLvl_gela_Event3ShrimpBeach(ctx); }
DECOMP_FUNC(005F5550) { decomp::BroLvl_gela_HashMap_Index_PROLOGUE_4641E0_HashMap_Find_PROLOGUE(ctx); }
DECOMP_FUNC(005F8870) { decomp::BroLvl_gela_WaitTill_Wait_targetname(ctx); }
