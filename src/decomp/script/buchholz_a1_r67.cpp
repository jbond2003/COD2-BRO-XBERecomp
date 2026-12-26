// script / BUCHHOLZ mission section, agent 1 round 67: buchholz functions whose code is the same, instruction for
// instruction, as a mission script function already decompiled (only the addresses differ: the section's own
// callees, globals, keys and return addresses), generated from that function's body with every address moved
// to the copy's own and checked against the copy's listing line by line.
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
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_buchholz_AxisDefaultsGoal (00769EB0): the axis team's entities given goals from their fields 0x56AED3DA and 0xCC045C84; the texts axis; calls ScriptString_FromText, ScriptString_Release, DynArray_Resize, ScrField_Default_56AED3DA, ScrField_Default_CC045C84, Scr_Free; the script interface's 0x9223DC, 0x922B88, 0x922B20, 0x922B8C; an SEH frame (the same code as BroLvl_kasspass_AxisDefaultsGoal, 0x004FAA40, of KASSPASS)
void BroLvl_buchholz_AxisDefaultsGoal(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00769EB0 push 0xFFFFFFFF
    Push(c, 0x36813Au);  // 00769EB2 push 0x36813A
    c.eax = R32(c.fs_base);  // 00769EB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00769EBD push eax
    W32(c.fs_base, c.esp);  // 00769EBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00769EC5 sub esp, 0x1C
    Push(c, c.ebx);  // 00769EC8 push ebx
    Push(c, c.ebp);  // 00769EC9 push ebp
    c.eax = 0u;  // 00769ECA xor eax, eax
    Push(c, c.esi);  // 00769ECC push esi
    Push(c, c.edi);  // 00769ECD push edi
    W32(c.esp + 0x14u, c.eax);  // 00769ECE mov [esp+0x14], eax
    W32(c.esp + 0x18u, c.eax);  // 00769ED2 mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, c.eax);  // 00769ED6 mov [esp+0x1C], eax
    Push(c, 0x83208Cu);  // 00769EDA push 0x83208C
    c.ecx = c.esp + 0x14u;  // 00769EDF lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, c.eax);  // 00769EE3 mov [esp+0x38], eax
    CallAt(c, 0x0011EB50, 0x00769EEC);  // 00769EE7 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 00769EEC lea eax, [esp+0x10]
    Push(c, c.eax);  // 00769EF0 push eax
    c.ecx = c.esp + 0x18u;  // 00769EF1 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00769EF5 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 00769EF6 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9223DCu), 0x00769F01);  // 00769EFB call [0x009223DC]
    c.esp = c.esp + 0x8u;  // 00769F01 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00769F04 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 00769F08 mov byte ptr [esp+0x34], 0x00
    CallAt(c, 0x0011D640, 0x00769F12);  // 00769F0D call 0x0011D640
    c.edx = R32(0x922078u);  // 00769F12 mov edx, [0x00922078]
    c.esi = R32(c.edx + 0x324u);  // 00769F18 mov esi, [edx+0x324]
    if (c.esi >= R32(c.esp + 0x1Cu)) {  // 00769F22 jb 0x00769F35
        c.ecx = c.esi + 0x4u;  // 00769F24 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00769F27 push ecx
        c.edx = c.esi + 0x1u;  // 00769F28 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00769F2B push edx
        c.ecx = c.esp + 0x1Cu;  // 00769F2C lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x00769F35);  // 00769F30 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x14u);  // 00769F35 mov eax, [esp+0x14]
    c.eax = c.eax + c.esi * 4;  // 00769F39 lea eax, [eax+esi*4]
    c.esi = R32(c.eax);  // 00769F3C mov esi, [eax]
    Push(c, c.esi);  // 00769F3E push esi
    CallAt(c, R32(0x922B88u), 0x00769F45);  // 00769F3F call [0x00922B88]
    c.edi = c.eax;  // 00769F45 mov edi, eax
    c.eax = c.esp;  // 00769F47 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00769F49 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 00769F4D mov [eax], esi
    CallAt(c, 0x00129E30, 0x00769F54);  // 00769F4F call 0x00129E30
    c.ecx = c.esp + 0x24u;  // 00769F54 lea ecx, [esp+0x24]
    Push(c, c.esi);  // 00769F58 push esi
    Push(c, c.ecx);  // 00769F59 push ecx
    W32(c.eax, c.edi);  // 00769F5A mov [eax], edi
    CallAt(c, R32(0x922B20u), 0x00769F62);  // 00769F5C call [0x00922B20]
    c.edi = R32(c.eax);  // 00769F62 mov edi, [eax]
    c.ebp = R32(c.eax + 0x4u);  // 00769F64 mov ebp, [eax+0x04]
    c.ebx = R32(c.eax + 0x8u);  // 00769F67 mov ebx, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 00769F6A add esp, 0x08
    c.eax = c.esp;  // 00769F6D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00769F6F mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 00769F73 mov [eax], esi
    CallAt(c, 0x0012A2C0, 0x00769F7A);  // 00769F75 call 0x0012A2C0
    W32(c.eax, c.edi);  // 00769F7A mov [eax], edi
    Push(c, 0x1u);  // 00769F7C push 0x01
    W32(c.eax + 0x4u, c.ebp);  // 00769F7E mov [eax+0x04], ebp
    Push(c, c.esi);  // 00769F81 push esi
    W32(c.eax + 0x8u, c.ebx);  // 00769F82 mov [eax+0x08], ebx
    CallAt(c, R32(0x922B8Cu), 0x00769F8B);  // 00769F85 call [0x00922B8C]
    c.eax = R32(c.esp + 0x20u);  // 00769F8B mov eax, [esp+0x20]
    c.edi = R32(c.esp + 0x48u);  // 00769F8F mov edi, [esp+0x48]
    c.esp = c.esp + 0xCu;  // 00769F93 add esp, 0x0C
    ua = c.eax;
    W32(c.edi, c.esi);  // 00769F98 mov [edi], esi
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 00769F9A mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != 0) {  // 00769FA2 jz 0x00769FAD
        Push(c, c.eax);  // 00769FA4 push eax
        CallAt(c, 0x002F5E10, 0x00769FAA);  // 00769FA5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00769FAA add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 00769FAD mov ecx, [esp+0x2C]
    c.eax = c.edi;  // 00769FB1 mov eax, edi
    c.edi = Pop(c);  // 00769FB3 pop edi
    c.esi = Pop(c);  // 00769FB4 pop esi
    c.ebp = Pop(c);  // 00769FB5 pop ebp
    W32(c.fs_base, c.ecx);  // 00769FB6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00769FBD pop ebx
    c.esp = c.esp + 0x28u;  // 00769FBE add esp, 0x28
    return Ret(c);  // 00769FC1 ret
}

// BroLvl_buchholz_TankHatchSpawner_Tail (00769FD0): a piece of BroLvl_kasserine_pass_TankHatchSpawner (+0x510); 0x922B94 and a thread import; calls Scr_AddThreadImport; the script interface's 0x922B94 (the same code as BroLvl_kasspass_TankHatchSpawner_Tail, 0x004FB070, of KASSPASS)
void BroLvl_buchholz_TankHatchSpawner_Tail(X86Context& c) {
    Push(c, c.esi);  // 00769FD0 push esi
    c.esi = R32(c.esp + 0x8u);  // 00769FD1 mov esi, [esp+0x08]
    Push(c, 0x9C4u);  // 00769FD5 push 0x9C4
    Push(c, c.esi);  // 00769FDA push esi
    CallAt(c, R32(0x922B94u), 0x00769FE1);  // 00769FDB call [0x00922B94]
    c.esp = c.esp + 0x4u;  // 00769FE1 add esp, 0x04
    c.eax = c.esp;  // 00769FE4 mov eax, esp
    Push(c, 0x14D0A0u);  // 00769FE6 push 0x14D0A0
    Push(c, 0x0u);  // 00769FEB push 0x00
    Push(c, 0x0u);  // 00769FED push 0x00
    Push(c, 0x0u);  // 00769FEF push 0x00
    Push(c, 0x0u);  // 00769FF1 push 0x00
    W32(c.eax, c.esi);  // 00769FF3 mov [eax], esi
    CallAt(c, 0x0011A910, 0x00769FFA);  // 00769FF5 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00769FFA add esp, 0x18
    c.esi = Pop(c);  // 00769FFD pop esi
    return Ret(c);  // 00769FFE ret
}

// BroLvl_buchholz_Event9PanzerIV_Thread (0076C030): a piece of BroLvl_kasserine_pass_Event9PanzerIV (+0x630); a thread started with the entity's name; calls ScrHandle_GetString2B48, Scr_StartThread_ent_str_PROLOGUE, ScriptString_Release; an SEH frame (the same code as BroLvl_kasspass_Event9PanzerIV_Thread, 0x005060B0, of KASSPASS)
void BroLvl_buchholz_Event9PanzerIV_Thread(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0076C030 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0076C036 push 0xFFFFFFFF
    Push(c, 0x3683D5u);  // 0076C038 push 0x3683D5
    Push(c, c.eax);  // 0076C03D push eax
    c.eax = R32(0x922078u);  // 0076C03E mov eax, [0x00922078]
    W32(c.fs_base, c.esp);  // 0076C043 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0076C04A sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 0076C04F push esi
    if (ua != 0) {  // 0076C050 jz 0x0076C057
        c.esi = c.eax + 0x4u;  // 0076C052 lea esi, [eax+0x04]
        goto loc_0076C059;  // 0076C055 jmp 0x0076C059
    }
    c.esi = 0u;  // 0076C057 xor esi, esi
loc_0076C059:
    c.eax = c.esp + 0x4u;  // 0076C059 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0076C05D push eax
    c.ecx = c.esp + 0x20u;  // 0076C05E lea ecx, [esp+0x20]
    CallAt(c, 0x00119E50, 0x0076C067);  // 0076C062 call 0x00119E50
    Push(c, c.eax);  // 0076C067 push eax
    Push(c, c.ecx);  // 0076C068 push ecx
    c.ecx = R32(c.esi);  // 0076C069 mov ecx, [esi]
    c.eax = c.esp;  // 0076C06B mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0076C06D mov [esp+0x10], esp
    Push(c, 0x7688A0u);  // 0076C071 push 0x7688A0
    Push(c, 0x0u);  // 0076C076 push 0x00
    Push(c, 0x0u);  // 0076C078 push 0x00
    Push(c, 0x0u);  // 0076C07A push 0x00
    Push(c, 0x0u);  // 0076C07C push 0x00
    W32(c.esp + 0x30u, 0x0u);  // 0076C07E mov dword ptr [esp+0x30], 0x00
    W32(c.eax, c.ecx);  // 0076C086 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0076C08D);  // 0076C088 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0076C08D add esp, 0x1C
    c.ecx = c.esp + 0x4u;  // 0076C090 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0076C094 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076C0A1);  // 0076C09C call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0076C0A1 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0076C0A5 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0076C0AC pop esi
    c.esp = c.esp + 0x14u;  // 0076C0AD add esp, 0x14
    return Ret(c);  // 0076C0B0 ret
}

// BroLvl_buchholz_OpenBarnDoorsForTankB (0076CFB0): calls BroLvl_buchholz_OpenBarnDoorsForTank (the same code as BroLvl_buchholz_OpenBarnDoorsForTankB, 0x0076CD40, of BUCHHOLZ) (the same code as BroLvl_buchholz_OpenBarnDoorsForTankB, 0x0076CFB0, of BUCHHOLZ) (the same code as BroLvl_buchholz_OpenBarnDoorsForTankB, 0x0076CFB0, of BUCHHOLZ)
void BroLvl_buchholz_OpenBarnDoorsForTankB(X86Context& c) {
    Push(c, c.ecx);  // 0076CFB0 push ecx
    c.eax = c.esp;  // 0076CFB1 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 0076CFB3 mov byte ptr [eax], 0x01
    CallAt(c, 0x007696E0, 0x0076CFBB);  // 0076CFB6 call 0x007696E0
    c.ecx = Pop(c);  // 0076CFBB pop ecx
    return Ret(c);  // 0076CFBC ret
}

// BroLvl_buchholz_SetHealthThread (0076D0F0): BroScr_SetHealthByDifficulty_KASSPASS, then a thread import; calls BroScr_SetHealthByDifficulty_KASSPASS, Scr_AddThreadImport (the same code as BroLvl_kasspass_SetHealthThread, 0x005078B0, of KASSPASS)
void BroLvl_buchholz_SetHealthThread(X86Context& c) {
    Push(c, c.esi);  // 0076D0F0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0076D0F1 mov esi, [esp+0x08]
    Push(c, c.ecx);  // 0076D0F5 push ecx
    c.eax = c.esp;  // 0076D0F6 mov eax, esp
    W32(c.eax, c.esi);  // 0076D0F8 mov [eax], esi
    CallAt(c, 0x0076A350, 0x0076D0FF);  // 0076D0FA call 0x0076A350
    c.eax = c.esp;  // 0076D0FF mov eax, esp
    Push(c, 0x76A450u);  // 0076D101 push 0x76A450
    Push(c, 0x0u);  // 0076D106 push 0x00
    Push(c, 0x0u);  // 0076D108 push 0x00
    Push(c, 0x0u);  // 0076D10A push 0x00
    Push(c, 0x0u);  // 0076D10C push 0x00
    W32(c.eax, c.esi);  // 0076D10E mov [eax], esi
    CallAt(c, 0x0011A910, 0x0076D115);  // 0076D110 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 0076D115 add esp, 0x14
    c.eax = c.esp;  // 0076D118 mov eax, esp
    Push(c, 0x761B30u);  // 0076D11A push 0x761B30
    Push(c, 0x0u);  // 0076D11F push 0x00
    Push(c, 0x0u);  // 0076D121 push 0x00
    Push(c, 0x0u);  // 0076D123 push 0x00
    Push(c, 0x0u);  // 0076D125 push 0x00
    W32(c.eax, c.esi);  // 0076D127 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0076D12E);  // 0076D129 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0076D12E add esp, 0x18
    c.esi = Pop(c);  // 0076D131 pop esi
    return Ret(c);  // 0076D132 ret
}

// BroLvl_buchholz_ArrayCopyLoopB (0076D540): an array copied (PtrVector_Assign_PROLOGUE_45C270) and walked; calls DynArray_Resize, PtrVector_Assign_PROLOGUE_45C270, Scr_Free; a loop; an SEH frame (the same code as BroLvl_tunisia_ArrayCopyLoopB, 0x004C9850, of TUNISIA)
void BroLvl_buchholz_ArrayCopyLoopB(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0076D540 push 0xFFFFFFFF
    Push(c, 0x3684A4u);  // 0076D542 push 0x3684A4
    c.eax = R32(c.fs_base);  // 0076D547 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076D54D push eax
    W32(c.fs_base, c.esp);  // 0076D54E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0076D555 sub esp, 0x10
    Push(c, c.ebx);  // 0076D558 push ebx
    Push(c, c.ebp);  // 0076D559 push ebp
    Push(c, c.esi);  // 0076D55A push esi
    c.ebx = 0u;  // 0076D55B xor ebx, ebx
    Push(c, c.edi);  // 0076D55D push edi
    W32(c.esp + 0x10u, c.ebx);  // 0076D55E mov [esp+0x10], ebx
    W32(c.esp + 0x28u, 0x1u);  // 0076D562 mov dword ptr [esp+0x28], 0x01
    W32(c.esp + 0x14u, c.ebx);  // 0076D56A mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 0076D56E mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 0076D572 mov [esp+0x1C], ebx
    c.ebp = R32(c.esp + 0x3Cu);  // 0076D576 mov ebp, [esp+0x3C]
    c.edi = 0u;  // 0076D57A xor edi, edi
    ua = c.ebp; ub = 0x1u;
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 0076D57F mov byte ptr [esp+0x28], 0x02
    if (int32_t(ua) <= int32_t(ub)) goto loc_0076D670;  // 0076D584 jle 0x0076D670
    c.eax = 0u;  // 0076D58A xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(0x1u)) ? 1u : 0u);  // 0076D58F setnle al
    if (c.eax == c.ebx) goto loc_0076D5FB;  // 0076D594 jz 0x0076D5FB
    c.esi = 0x2u;  // 0076D596 mov esi, 0x02
    goto loc_0076D5A0;  // 0076D59B jmp 0x0076D5A0
loc_0076D5A0:
    c.ebx = c.esi - 0x1u;  // 0076D5A0 lea ebx, [esi-0x01]
    if (c.ebx >= c.ebp) {  // 0076D5A5 jb 0x0076D5B9
        c.eax = c.esi + 0x3u;  // 0076D5A7 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0076D5AA push eax
        Push(c, c.esi);  // 0076D5AB push esi
        c.ecx = c.esp + 0x3Cu;  // 0076D5AC lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0076D5B5);  // 0076D5B0 call 0x00015A90
        c.ebp = R32(c.esp + 0x3Cu);  // 0076D5B5 mov ebp, [esp+0x3C]
    }
    if (c.edi < R32(c.esp + 0x1Cu)) {  // 0076D5BD jnb 0x0076D5C8
        c.ecx = R32(c.esp + 0x14u);  // 0076D5BF mov ecx, [esp+0x14]
        c.eax = c.ecx + c.edi * 4;  // 0076D5C3 lea eax, [ecx+edi*4]
        goto loc_0076D5DD;  // 0076D5C6 jmp 0x0076D5DD
    }
    c.edx = c.esi + 0x2u;  // 0076D5C8 lea edx, [esi+0x02]
    Push(c, c.edx);  // 0076D5CB push edx
    Push(c, c.ebx);  // 0076D5CC push ebx
    c.ecx = c.esp + 0x1Cu;  // 0076D5CD lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0076D5D6);  // 0076D5D1 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 0076D5D6 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi * 4;  // 0076D5DA lea eax, [eax+edi*4]
loc_0076D5DD:
    c.ecx = R32(c.esp + 0x34u);  // 0076D5DD mov ecx, [esp+0x34]
    c.edx = R32(c.ecx + c.edi * 4 + 0x4u);  // 0076D5E1 mov edx, [ecx+edi*4+0x04]
    c.edi = c.edi + 1u;  // 0076D5E5 inc edi
    c.esi = c.esi + 1u;  // 0076D5E6 inc esi
    W32(c.eax, c.edx);  // 0076D5E7 mov [eax], edx
    c.ecx = 0u;  // 0076D5E9 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 0076D5EB lea eax, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.ebp)) ? 1u : 0u);  // 0076D5F0 setl cl
    c.eax = c.ecx;  // 0076D5F3 mov eax, ecx
    if (c.eax != 0) goto loc_0076D5A0;  // 0076D5F7 jnz 0x0076D5A0
    c.ebx = 0u;  // 0076D5F9 xor ebx, ebx
loc_0076D5FB:
    if (c.ebp <= c.ebx) {  // 0076D5FD jnbe 0x0076D60C
        Push(c, 0x4u);  // 0076D5FF push 0x04
        Push(c, 0x1u);  // 0076D601 push 0x01
        c.ecx = c.esp + 0x3Cu;  // 0076D603 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0076D60C);  // 0076D607 call 0x00015A90
    }
    if (c.edi >= R32(c.esp + 0x1Cu)) {  // 0076D610 jb 0x0076D623
        c.eax = c.edi + 0x4u;  // 0076D612 lea eax, [edi+0x04]
        Push(c, c.eax);  // 0076D615 push eax
        c.ecx = c.edi + 0x1u;  // 0076D616 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 0076D619 push ecx
        c.ecx = c.esp + 0x1Cu;  // 0076D61A lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x0076D623);  // 0076D61E call 0x00015A90
    }
    c.edx = R32(c.esp + 0x14u);  // 0076D623 mov edx, [esp+0x14]
    c.esi = R32(c.esp + 0x30u);  // 0076D627 mov esi, [esp+0x30]
    c.eax = c.edx + c.edi * 4;  // 0076D62B lea eax, [edx+edi*4]
    c.edi = R32(c.esp + 0x34u);  // 0076D62E mov edi, [esp+0x34]
    c.ecx = R32(c.edi);  // 0076D632 mov ecx, [edi]
    W32(c.eax, c.ecx);  // 0076D634 mov [eax], ecx
    c.edx = c.esp + 0x14u;  // 0076D636 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0076D63A push edx
    c.ecx = c.esi;  // 0076D63B mov ecx, esi
    W32(c.esi, c.ebx);  // 0076D63D mov [esi], ebx
    W32(c.esi + 0x4u, c.ebx);  // 0076D63F mov [esi+0x04], ebx
    W32(c.esi + 0x8u, c.ebx);  // 0076D642 mov [esi+0x08], ebx
    CallAt(c, 0x0045C270, 0x0076D64A);  // 0076D645 call 0x0045C270
    c.eax = R32(c.esp + 0x14u);  // 0076D64A mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x10u, 0x1u);  // 0076D650 mov dword ptr [esp+0x10], 0x01
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0076D658 mov byte ptr [esp+0x28], 0x01
    if (ua != ub) {  // 0076D65D jz 0x0076D668
        Push(c, c.eax);  // 0076D65F push eax
        CallAt(c, 0x002F5E10, 0x0076D665);  // 0076D660 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0076D665 add esp, 0x04
    }
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 0076D668 mov byte ptr [esp+0x28], 0x00
    Push(c, c.edi);  // 0076D66D push edi
    goto loc_0076D69E;  // 0076D66E jmp 0x0076D69E
loc_0076D670:
    c.esi = R32(c.esp + 0x30u);  // 0076D670 mov esi, [esp+0x30]
    c.eax = c.esp + 0x34u;  // 0076D674 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0076D678 push eax
    c.ecx = c.esi;  // 0076D679 mov ecx, esi
    W32(c.esi, c.ebx);  // 0076D67B mov [esi], ebx
    W32(c.esi + 0x4u, c.ebx);  // 0076D67D mov [esi+0x04], ebx
    W32(c.esi + 0x8u, c.ebx);  // 0076D680 mov [esi+0x08], ebx
    CallAt(c, 0x0045C270, 0x0076D688);  // 0076D683 call 0x0045C270
    c.eax = R32(c.esp + 0x34u);  // 0076D688 mov eax, [esp+0x34]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x10u, 0x1u);  // 0076D68E mov dword ptr [esp+0x10], 0x01
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 0076D696 mov byte ptr [esp+0x28], 0x00
    if (ua == ub) goto loc_0076D6A6;  // 0076D69B jz 0x0076D6A6
    Push(c, c.eax);  // 0076D69D push eax
loc_0076D69E:
    CallAt(c, 0x002F5E10, 0x0076D6A3);  // 0076D69E call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0076D6A3 add esp, 0x04
loc_0076D6A6:
    c.ecx = R32(c.esp + 0x20u);  // 0076D6A6 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 0076D6AA pop edi
    c.eax = c.esi;  // 0076D6AB mov eax, esi
    c.esi = Pop(c);  // 0076D6AD pop esi
    c.ebp = Pop(c);  // 0076D6AE pop ebp
    c.ebx = Pop(c);  // 0076D6AF pop ebx
    W32(c.fs_base, c.ecx);  // 0076D6B0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 0076D6B7 add esp, 0x1C
    return Ret(c);  // 0076D6BA ret
}

// BroLvl_buchholz_ArrayCopyLoopB_Loop (0076D59D): a piece of FUN_004c9850 (+0x5D); the loop of BroLvl_tunisia_ArrayCopyLoopB; calls DynArray_Resize, PtrVector_Assign_PROLOGUE_45C270, Scr_Free; a loop (the same code as BroLvl_tunisia_ArrayCopyLoopB_Loop, 0x004C98AD, of TUNISIA)
void BroLvl_buchholz_ArrayCopyLoopB_Loop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 0076D59D lea ecx, [ecx]
loc_0076D5A0:
    c.ebx = c.esi - 0x1u;  // 0076D5A0 lea ebx, [esi-0x01]
    if (c.ebx >= c.ebp) {  // 0076D5A5 jb 0x0076D5B9
        c.eax = c.esi + 0x3u;  // 0076D5A7 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0076D5AA push eax
        Push(c, c.esi);  // 0076D5AB push esi
        c.ecx = c.esp + 0x3Cu;  // 0076D5AC lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0076D5B5);  // 0076D5B0 call 0x00015A90
        c.ebp = R32(c.esp + 0x3Cu);  // 0076D5B5 mov ebp, [esp+0x3C]
    }
    if (c.edi < R32(c.esp + 0x1Cu)) {  // 0076D5BD jnb 0x0076D5C8
        c.ecx = R32(c.esp + 0x14u);  // 0076D5BF mov ecx, [esp+0x14]
        c.eax = c.ecx + c.edi * 4;  // 0076D5C3 lea eax, [ecx+edi*4]
        goto loc_0076D5DD;  // 0076D5C6 jmp 0x0076D5DD
    }
    c.edx = c.esi + 0x2u;  // 0076D5C8 lea edx, [esi+0x02]
    Push(c, c.edx);  // 0076D5CB push edx
    Push(c, c.ebx);  // 0076D5CC push ebx
    c.ecx = c.esp + 0x1Cu;  // 0076D5CD lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0076D5D6);  // 0076D5D1 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 0076D5D6 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi * 4;  // 0076D5DA lea eax, [eax+edi*4]
loc_0076D5DD:
    c.ecx = R32(c.esp + 0x34u);  // 0076D5DD mov ecx, [esp+0x34]
    c.edx = R32(c.ecx + c.edi * 4 + 0x4u);  // 0076D5E1 mov edx, [ecx+edi*4+0x04]
    c.edi = c.edi + 1u;  // 0076D5E5 inc edi
    c.esi = c.esi + 1u;  // 0076D5E6 inc esi
    W32(c.eax, c.edx);  // 0076D5E7 mov [eax], edx
    c.ecx = 0u;  // 0076D5E9 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 0076D5EB lea eax, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.ebp)) ? 1u : 0u);  // 0076D5F0 setl cl
    c.eax = c.ecx;  // 0076D5F3 mov eax, ecx
    if (c.eax != 0) goto loc_0076D5A0;  // 0076D5F7 jnz 0x0076D5A0
    c.ebx = 0u;  // 0076D5F9 xor ebx, ebx
    if (c.ebp <= c.ebx) {  // 0076D5FD jnbe 0x0076D60C
        Push(c, 0x4u);  // 0076D5FF push 0x04
        Push(c, 0x1u);  // 0076D601 push 0x01
        c.ecx = c.esp + 0x3Cu;  // 0076D603 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0076D60C);  // 0076D607 call 0x00015A90
    }
    if (c.edi >= R32(c.esp + 0x1Cu)) {  // 0076D610 jb 0x0076D623
        c.eax = c.edi + 0x4u;  // 0076D612 lea eax, [edi+0x04]
        Push(c, c.eax);  // 0076D615 push eax
        c.ecx = c.edi + 0x1u;  // 0076D616 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 0076D619 push ecx
        c.ecx = c.esp + 0x1Cu;  // 0076D61A lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x0076D623);  // 0076D61E call 0x00015A90
    }
    c.edx = R32(c.esp + 0x14u);  // 0076D623 mov edx, [esp+0x14]
    c.esi = R32(c.esp + 0x30u);  // 0076D627 mov esi, [esp+0x30]
    c.eax = c.edx + c.edi * 4;  // 0076D62B lea eax, [edx+edi*4]
    c.edi = R32(c.esp + 0x34u);  // 0076D62E mov edi, [esp+0x34]
    c.ecx = R32(c.edi);  // 0076D632 mov ecx, [edi]
    W32(c.eax, c.ecx);  // 0076D634 mov [eax], ecx
    c.edx = c.esp + 0x14u;  // 0076D636 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0076D63A push edx
    c.ecx = c.esi;  // 0076D63B mov ecx, esi
    W32(c.esi, c.ebx);  // 0076D63D mov [esi], ebx
    W32(c.esi + 0x4u, c.ebx);  // 0076D63F mov [esi+0x04], ebx
    W32(c.esi + 0x8u, c.ebx);  // 0076D642 mov [esi+0x08], ebx
    CallAt(c, 0x0045C270, 0x0076D64A);  // 0076D645 call 0x0045C270
    c.eax = R32(c.esp + 0x14u);  // 0076D64A mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x10u, 0x1u);  // 0076D650 mov dword ptr [esp+0x10], 0x01
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0076D658 mov byte ptr [esp+0x28], 0x01
    if (ua != ub) {  // 0076D65D jz 0x0076D668
        Push(c, c.eax);  // 0076D65F push eax
        CallAt(c, 0x002F5E10, 0x0076D665);  // 0076D660 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0076D665 add esp, 0x04
    }
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 0076D668 mov byte ptr [esp+0x28], 0x00
    Push(c, c.edi);  // 0076D66D push edi
    goto loc_0076D69E;  // 0076D66E jmp 0x0076D69E
loc_0076D69E:
    CallAt(c, 0x002F5E10, 0x0076D6A3);  // 0076D69E call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0076D6A3 add esp, 0x04
    c.ecx = R32(c.esp + 0x20u);  // 0076D6A6 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 0076D6AA pop edi
    c.eax = c.esi;  // 0076D6AB mov eax, esi
    c.esi = Pop(c);  // 0076D6AD pop esi
    c.ebp = Pop(c);  // 0076D6AE pop ebp
    c.ebx = Pop(c);  // 0076D6AF pop ebx
    W32(c.fs_base, c.ecx);  // 0076D6B0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 0076D6B7 add esp, 0x1C
    return Ret(c);  // 0076D6BA ret
}

// BroLvl_buchholz_FakeTarget (0076EE70): the texts fake_target, script_origin; calls ScrField_2E267BEB_IsDefined_TUNISIA, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrHandle_GetString2C28, ScrField_2E267BEB_TUNISIA, ScriptString_Equals, ScriptString_Release, ScrObj_GetString_B18, ScriptKeyTable_GetArray, PtrArray_RemoveValue, ScrField_IsSet_484FD687, ScrVec_Call22B20, ScrField_Default_484FD687; the script interface's 0x922210, 0x922268; a loop; an SEH frame (the same code as BroLvl_tunisia_FakeTarget, 0x004CB260, of TUNISIA)
void BroLvl_buchholz_FakeTarget(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 0076EE70 push 0xFFFFFFFF
    Push(c, 0x368652u);  // 0076EE72 push 0x368652
    c.eax = R32(c.fs_base);  // 0076EE77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076EE7D push eax
    W32(c.fs_base, c.esp);  // 0076EE7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 0076EE85 sub esp, 0x2C
    Push(c, c.ebx);  // 0076EE88 push ebx
    Push(c, c.esi);  // 0076EE89 push esi
    Push(c, c.edi);  // 0076EE8A push edi
    W32(c.esp + 0x10u, 0x0u);  // 0076EE8B mov dword ptr [esp+0x10], 0x00
    c.edi = R32(c.esp + 0x4Cu);  // 0076EE93 mov edi, [esp+0x4C]
    Push(c, c.ecx);  // 0076EE97 push ecx
    c.eax = c.esp;  // 0076EE98 mov eax, esp
    c.esi = c.esp + 0x13u;  // 0076EE9A lea esi, [esp+0x13]
    W32(c.esp + 0x1Cu, c.esp);  // 0076EE9E mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 0076EEA2 mov [eax], edi
    CallAt(c, 0x00763B10, 0x0076EEA9);  // 0076EEA4 call 0x00763B10
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0076EEA9 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0076EEAB add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0076F04F;  // 0076EEB0 jz 0x0076F04F
    c.eax = c.esp + 0x18u;  // 0076EEB6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0076EEBA push eax
    Push(c, c.edi);  // 0076EEBB push edi
    CallAt(c, 0x0011DB20, 0x0076EEC1);  // 0076EEBC call 0x0011DB20
    c.esi = c.eax;  // 0076EEC1 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0076EEC3 add esp, 0x04
    if (c.esi == 0) {  // 0076EEC8 jnz 0x0076EECF
        c.esi = 0x922E94u;  // 0076EECA mov esi, 0x922E94
    }
    Push(c, 0x2E267BEBu);  // 0076EECF push 0x2E267BEB
    c.ecx = c.esi;  // 0076EED4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0076EEDB);  // 0076EED6 call 0x0011DB70
    if (c.eax == 0) {  // 0076EEDD jnz 0x0076EEEC
        Push(c, c.eax);  // 0076EEDF push eax
        Push(c, 0x2E267BEBu);  // 0076EEE0 push 0x2E267BEB
        c.ecx = c.esi;  // 0076EEE5 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0076EEEC);  // 0076EEE7 call 0x0011EA10
    }
    c.ecx = c.eax;  // 0076EEEC mov ecx, eax
    CallAt(c, 0x0011A0D0, 0x0076EEF3);  // 0076EEEE call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ebx = 0x1u;  // 0076EEF6 mov ebx, 0x01
    W32(c.esp + 0x40u, 0x0u);  // 0076EEFB mov dword ptr [esp+0x40], 0x00
    W32(c.esp + 0x10u, c.ebx);  // 0076EF03 mov [esp+0x10], ebx
    if (ua != ub) {  // 0076EF07 jz 0x0076EF4A
        c.ecx = c.esp + 0x14u;  // 0076EF09 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0076EF0D push ecx
        Push(c, c.ecx);  // 0076EF0E push ecx
        c.eax = c.esp;  // 0076EF0F mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 0076EF11 mov [esp+0x24], esp
        W32(c.eax, c.edi);  // 0076EF15 mov [eax], edi
        CallAt(c, 0x00763AC0, 0x0076EF1C);  // 0076EF17 call 0x00763AC0
        c.esp = c.esp + 0x4u;  // 0076EF1C add esp, 0x04
        c.ecx = c.eax;  // 0076EF1F mov ecx, eax
        CallAt(c, 0x0011A0D0, 0x0076EF26);  // 0076EF21 call 0x0011A0D0
        W32(c.esp + 0x40u, c.ebx);  // 0076EF26 mov [esp+0x40], ebx
        Push(c, 0x7F7958u);  // 0076EF2A push 0x7F7958
        c.ebx = 0x3u;  // 0076EF2F mov ebx, 0x03
        Push(c, c.eax);  // 0076EF34 push eax
        W32(c.esp + 0x18u, c.ebx);  // 0076EF35 mov [esp+0x18], ebx
        CallAt(c, 0x0011D7C0, 0x0076EF3E);  // 0076EF39 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 0076EF3E add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0xFu, uint8_t(0x1u));  // 0076EF43 mov byte ptr [esp+0x0F], 0x01
        if (ua != 0) goto loc_0076EF4F;  // 0076EF48 jnz 0x0076EF4F
    }
    W8(c.esp + 0xFu, uint8_t(0x0u));  // 0076EF4A mov byte ptr [esp+0x0F], 0x00
loc_0076EF4F:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x40u, 0x0u);  // 0076EF52 mov dword ptr [esp+0x40], 0x00
    if ((ua & ub) != 0) {  // 0076EF5A jz 0x0076EF6C
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 0076EF5C and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x14u;  // 0076EF5F lea ecx, [esp+0x14]
        W32(c.esp + 0x10u, c.ebx);  // 0076EF63 mov [esp+0x10], ebx
        CallAt(c, 0x0011D640, 0x0076EF6C);  // 0076EF67 call 0x0011D640
    }
    c.esi = c.esi | 0xFFFFFFFFu;  // 0076EF6C or esi, 0xFFFFFFFF
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x40u, c.esi);  // 0076EF72 mov [esp+0x40], esi
    if ((ua & ub) != 0) {  // 0076EF76 jz 0x0076EF84
        c.ecx = c.esp + 0x18u;  // 0076EF78 lea ecx, [esp+0x18]
        c.ebx = c.ebx & 0xFFFFFFFEu;  // 0076EF7C and ebx, 0xFFFFFFFE
        CallAt(c, 0x0011D640, 0x0076EF84);  // 0076EF7F call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 0076EF84 mov al, byte ptr [esp+0x0F]
    if ((c.eax & 0xFF) != 0) goto loc_0076F0DD;  // 0076EF8A jnz 0x0076F0DD
    c.edx = c.esp + 0x18u;  // 0076EF90 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0076EF94 push edx
    Push(c, c.ecx);  // 0076EF95 push ecx
    c.eax = c.esp;  // 0076EF96 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0076EF98 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 0076EF9C mov [eax], edi
    CallAt(c, 0x00763AC0, 0x0076EFA3);  // 0076EF9E call 0x00763AC0
    c.esp = c.esp + 0x4u;  // 0076EFA3 add esp, 0x04
    c.ecx = c.eax;  // 0076EFA6 mov ecx, eax
    CallAt(c, 0x00119D00, 0x0076EFAD);  // 0076EFA8 call 0x00119D00
    Push(c, 0x83AB88u);  // 0076EFAD push 0x83AB88
    c.ebx = c.ebx | 0x4u;  // 0076EFB2 or ebx, 0x04
    Push(c, c.eax);  // 0076EFB5 push eax
    W32(c.esp + 0x48u, 0x2u);  // 0076EFB6 mov dword ptr [esp+0x48], 0x02
    W32(c.esp + 0x18u, c.ebx);  // 0076EFBE mov [esp+0x18], ebx
    CallAt(c, 0x0011D7C0, 0x0076EFC7);  // 0076EFC2 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0076EFC7 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 0076EFCC jnz 0x0076EFF1
        Push(c, c.ecx);  // 0076EFCE push ecx
        c.eax = c.esp;  // 0076EFCF mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 0076EFD1 mov [esp+0x20], esp
        W32(c.eax, c.edi);  // 0076EFD5 mov [eax], edi
        CallAt(c, 0x00763AC0, 0x0076EFDC);  // 0076EFD7 call 0x00763AC0
        c.eax = R32(c.eax);  // 0076EFDC mov eax, [eax]
        Push(c, c.eax);  // 0076EFDE push eax
        CallAt(c, R32(0x922210u), 0x0076EFE5);  // 0076EFDF call [0x00922210]
        c.esp = c.esp + 0x8u;  // 0076EFE5 add esp, 0x08
        ua = c.eax;
        W8(c.esp + 0xFu, uint8_t(0x1u));  // 0076EFEA mov byte ptr [esp+0x0F], 0x01
        if (ua == 0) goto loc_0076EFF6;  // 0076EFEF jz 0x0076EFF6
    }
    W8(c.esp + 0xFu, uint8_t(0x0u));  // 0076EFF1 mov byte ptr [esp+0x0F], 0x00
loc_0076EFF6:
    ua = (c.ebx & 0xFF); ub = 0x4u;
    W32(c.esp + 0x40u, c.esi);  // 0076EFF9 mov [esp+0x40], esi
    if ((ua & ub) != 0) {  // 0076EFFD jz 0x0076F008
        c.ecx = c.esp + 0x18u;  // 0076EFFF lea ecx, [esp+0x18]
        CallAt(c, 0x0011D640, 0x0076F008);  // 0076F003 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 0076F008 mov al, byte ptr [esp+0x0F]
    Push(c, c.ecx);  // 0076F00C push ecx
    ua = (c.eax & 0xFF);
    c.eax = c.esp;  // 0076F00F mov eax, esp
    W32(c.eax, c.edi);  // 0076F011 mov [eax], edi
    if (ua == 0) goto loc_0076F068;  // 0076F013 jz 0x0076F068
    W32(c.esp + 0x50u, c.esp);  // 0076F015 mov [esp+0x50], esp
    CallAt(c, 0x00763AC0, 0x0076F01E);  // 0076F019 call 0x00763AC0
    c.eax = R32(c.eax);  // 0076F01E mov eax, [eax]
    c.ecx = c.esp;  // 0076F020 mov ecx, esp
    W32(c.esp + 0x50u, c.esp);  // 0076F022 mov [esp+0x50], esp
    Push(c, c.edi);  // 0076F026 push edi
    W32(c.ecx, c.eax);  // 0076F027 mov [ecx], eax
    CallAt(c, 0x0011DB20, 0x0076F02E);  // 0076F029 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0076F02E add esp, 0x04
    if (c.eax == 0) {  // 0076F033 jnz 0x0076F03A
        c.eax = 0x922E94u;  // 0076F035 mov eax, 0x922E94
    }
    Push(c, 0xC5121AEEu);  // 0076F03A push 0xC5121AEE
    c.ecx = c.eax;  // 0076F03F mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0076F046);  // 0076F041 call 0x0045CD50
    Push(c, c.eax);  // 0076F046 push eax
    CallAt(c, 0x0019BA60, 0x0076F04C);  // 0076F047 call 0x0019BA60
    c.esp = c.esp + 0x8u;  // 0076F04C add esp, 0x08
loc_0076F04F:
    c.eax = R32(c.esp + 0x48u);  // 0076F04F mov eax, [esp+0x48]
    W8(c.eax, uint8_t(0x0u));  // 0076F053 mov byte ptr [eax], 0x00
    c.ecx = R32(c.esp + 0x38u);  // 0076F056 mov ecx, [esp+0x38]
    W32(c.fs_base, c.ecx);  // 0076F05A mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0076F061 pop edi
    c.esi = Pop(c);  // 0076F062 pop esi
    c.ebx = Pop(c);  // 0076F063 pop ebx
    c.esp = c.esp + 0x38u;  // 0076F064 add esp, 0x38
    return Ret(c);  // 0076F067 ret
loc_0076F068:
    c.ecx = c.esp + 0x13u;  // 0076F068 lea ecx, [esp+0x13]
    W32(c.esp + 0x20u, c.esp);  // 0076F06C mov [esp+0x20], esp
    Push(c, c.ecx);  // 0076F070 push ecx
    CallAt(c, 0x0012AB00, 0x0076F076);  // 0076F071 call 0x0012AB00
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0076F076 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0076F078 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0076F0DD;  // 0076F07D jz 0x0076F0DD
    c.edx = c.esp + 0x20u;  // 0076F07F lea edx, [esp+0x20]
    Push(c, c.edx);  // 0076F083 push edx
    Push(c, c.ecx);  // 0076F084 push ecx
    c.eax = c.esp;  // 0076F085 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0076F087 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 0076F08B mov [eax], edi
    CallAt(c, 0x00763AC0, 0x0076F092);  // 0076F08D call 0x00763AC0
    c.esi = c.eax;  // 0076F092 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0076F094 add esp, 0x04
    c.eax = c.esp + 0x30u;  // 0076F097 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0076F09B push eax
    c.ecx = c.esp + 0x54u;  // 0076F09C lea ecx, [esp+0x54]
    CallAt(c, 0x00119DA0, 0x0076F0A5);  // 0076F0A0 call 0x00119DA0
    c.ecx = c.esi;  // 0076F0A5 mov ecx, esi
    c.ebx = c.eax;  // 0076F0A7 mov ebx, eax
    CallAt(c, 0x00119DA0, 0x0076F0AE);  // 0076F0A9 call 0x00119DA0
    Push(c, c.ebx);  // 0076F0AE push ebx
    Push(c, c.eax);  // 0076F0AF push eax
    CallAt(c, R32(0x922268u), 0x0076F0B6);  // 0076F0B0 call [0x00922268]
    c.esp = c.esp + 0x4u;  // 0076F0B6 add esp, 0x04
    c.eax = c.esp;  // 0076F0B9 mov eax, esp
    FstpF(c, c.esp + 0x50u);  // 0076F0BB fstp [esp+0x50]
    W32(c.esp + 0x20u, c.esp);  // 0076F0BF mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 0076F0C3 mov [eax], edi
    CallAt(c, 0x0012AAC0, 0x0076F0CA);  // 0076F0C5 call 0x0012AAC0
    { uint32_t ea = (uint32_t)(c.eax); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0076F0CA fild [eax]
    x87_push(c, double(F(c.esp + 0x50u)));  // 0076F0CC fld [esp+0x50]
    c.esp = c.esp + 0x4u;  // 0076F0D0 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0076F0D3 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0076F0D5 fstp st0
    if (da >= db) goto loc_0076F04F;  // 0076F0D7 jnb 0x0076F04F
loc_0076F0DD:
    c.eax = R32(c.esp + 0x48u);  // 0076F0DD mov eax, [esp+0x48]
    c.ecx = R32(c.esp + 0x38u);  // 0076F0E1 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 0076F0E5 pop edi
    c.esi = Pop(c);  // 0076F0E6 pop esi
    W8(c.eax, uint8_t(0x1u));  // 0076F0E7 mov byte ptr [eax], 0x01
    W32(c.fs_base, c.ecx);  // 0076F0EA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0076F0F1 pop ebx
    c.esp = c.esp + 0x38u;  // 0076F0F2 add esp, 0x38
    return Ret(c);  // 0076F0F5 ret
}

// BroLvl_buchholz_KeyArrayGoal_Check (0076F2E0): a piece of FUN_004cb4f0 (+0x100); the field 0xB527D7F6 checked; calls ScrField_B527D7F6_IsDefined_TUNISIA (the same code as BroLvl_tunisia_KeyArrayGoal_Check, 0x004CB5F0, of TUNISIA)
void BroLvl_buchholz_KeyArrayGoal_Check(X86Context& c) {
    Push(c, c.esi);  // 0076F2E0 push esi
    Push(c, c.ecx);  // 0076F2E1 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 0076F2E2 mov ecx, [esp+0x10]
    c.eax = c.esp;  // 0076F2E6 mov eax, esp
    c.esi = c.esp + 0x10u;  // 0076F2E8 lea esi, [esp+0x10]
    W32(c.eax, c.ecx);  // 0076F2EC mov [eax], ecx
    CallAt(c, 0x0076DC50, 0x0076F2F3);  // 0076F2EE call 0x0076DC50
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0076F2F3 mov cl, byte ptr [eax]
    c.eax = R32(c.esp + 0xCu);  // 0076F2F5 mov eax, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0076F2F9 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 0076F2FE jz 0x0076F305
        W8(c.eax, uint8_t(0x1u));  // 0076F300 mov byte ptr [eax], 0x01
        c.esi = Pop(c);  // 0076F303 pop esi
        return Ret(c);  // 0076F304 ret
    }
    W8(c.eax, uint8_t(0x0u));  // 0076F305 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0076F308 pop esi
    return Ret(c);  // 0076F309 ret
}

// BroLvl_buchholz_FieldB527D7F6Remove (0076F870): a piece of FUN_004cb620 (+0x150); when the field 0xB527D7F6 is defined the entity removed from the key array (PtrArray_RemoveValue); calls ScrField_B527D7F6_IsDefined_TUNISIA, ScrIface_Jump9E8, ScriptKeyTable_GetArray, PtrArray_RemoveValue (the same code as BroLvl_tunisia_FieldB527D7F6Remove, 0x004CB770, of TUNISIA)
void BroLvl_buchholz_FieldB527D7F6Remove(X86Context& c) {
    Push(c, c.esi);  // 0076F870 push esi
    Push(c, c.edi);  // 0076F871 push edi
    c.edi = R32(c.esp + 0xCu);  // 0076F872 mov edi, [esp+0x0C]
    Push(c, c.ecx);  // 0076F876 push ecx
    c.eax = c.esp;  // 0076F877 mov eax, esp
    c.esi = c.esp + 0x10u;  // 0076F879 lea esi, [esp+0x10]
    W32(c.eax, c.edi);  // 0076F87D mov [eax], edi
    CallAt(c, 0x0076DC50, 0x0076F884);  // 0076F87F call 0x0076DC50
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0076F884 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0076F886 add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 0076F88B jz 0x0076F8BD
        Push(c, c.ecx);  // 0076F88D push ecx
        c.ecx = R32(c.esp + 0x14u);  // 0076F88E mov ecx, [esp+0x14]
        c.eax = c.esp;  // 0076F892 mov eax, esp
        Push(c, c.edi);  // 0076F894 push edi
        W32(c.eax, c.ecx);  // 0076F895 mov [eax], ecx
        CallAt(c, 0x0011DB20, 0x0076F89C);  // 0076F897 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0076F89C add esp, 0x04
        if (c.eax == 0) {  // 0076F8A1 jnz 0x0076F8A8
            c.eax = 0x922E94u;  // 0076F8A3 mov eax, 0x922E94
        }
        Push(c, 0xB527D7F6u);  // 0076F8A8 push 0xB527D7F6
        c.ecx = c.eax;  // 0076F8AD mov ecx, eax
        CallAt(c, 0x0045CD50, 0x0076F8B4);  // 0076F8AF call 0x0045CD50
        Push(c, c.eax);  // 0076F8B4 push eax
        CallAt(c, 0x0019BA60, 0x0076F8BA);  // 0076F8B5 call 0x0019BA60
        c.esp = c.esp + 0x8u;  // 0076F8BA add esp, 0x08
    }
    c.edi = Pop(c);  // 0076F8BD pop edi
    c.esi = Pop(c);  // 0076F8BE pop esi
    return Ret(c);  // 0076F8BF ret
}

// BroScr_SetWheelSmokeFxCall_BUCHHOLZ (00774D70): the texts day; calls HashMap_CopyCtor_PROLOGUE_6, HashMap_Dtor_PROLOGUE, StringMap_Index_PROLOGUE_461120, ScriptString_FromText, Scr_SetMenuStrings (the same code as BroScr_SetWheelSmokeFxCall_TUNISIA, 0x004D99D0, of TUNISIA)
void BroScr_SetWheelSmokeFxCall_BUCHHOLZ(X86Context& c) {
    c.esp = c.esp - 0x2Cu;  // 00774D70 sub esp, 0x2C
    c.eax = R32(0x922078u);  // 00774D73 mov eax, [0x00922078]
    c.eax = c.eax + 0x57Cu;  // 00774D78 add eax, 0x57C
    Push(c, c.eax);  // 00774D7D push eax
    c.ecx = c.esp + 0x8u;  // 00774D7E lea ecx, [esp+0x08]
    CallAt(c, 0x00460D40, 0x00774D87);  // 00774D82 call 0x00460D40
    c.ecx = c.esp + 0x4u;  // 00774D87 lea ecx, [esp+0x04]
    CallAt(c, 0x0045EBE0, 0x00774D90);  // 00774D8B call 0x0045EBE0
    c.ecx = R32(0x922078u);  // 00774D90 mov ecx, [0x00922078]
    c.eax = c.esp;  // 00774D96 lea eax, [esp]
    Push(c, c.eax);  // 00774D99 push eax
    c.ecx = c.ecx + 0x57Cu;  // 00774D9A add ecx, 0x57C
    W32(c.esp + 0x4u, 0x438C482Fu);  // 00774DA0 mov dword ptr [esp+0x04], 0x438C482F
    CallAt(c, 0x00461120, 0x00774DAD);  // 00774DA8 call 0x00461120
    if (R32(c.eax) == 0x0u) {  // 00774DB0 jnz 0x00774DD8
        Push(c, c.ecx);  // 00774DB2 push ecx
        c.ecx = c.esp;  // 00774DB3 mov ecx, esp
        W32(c.esp + 0x4u, c.esp);  // 00774DB5 mov [esp+0x04], esp
        Push(c, 0x7FF364u);  // 00774DB9 push 0x7FF364
        CallAt(c, 0x0011EB50, 0x00774DC3);  // 00774DBE call 0x0011EB50
        Push(c, c.ecx);  // 00774DC3 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 00774DC4 mov ecx, [esp+0x38]
        c.eax = c.esp;  // 00774DC8 mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 00774DCA mov [esp+0x08], esp
        W32(c.eax, c.ecx);  // 00774DCE mov [eax], ecx
        CallAt(c, 0x0015D170, 0x00774DD5);  // 00774DD0 call 0x0015D170
        c.esp = c.esp + 0x8u;  // 00774DD5 add esp, 0x08
    }
    c.esp = c.esp + 0x2Cu;  // 00774DD8 add esp, 0x2C
    return Ret(c);  // 00774DDB ret
}

// BroScr_SetWheelSmokeFxCall_BUCHHOLZ_774DE0 (00774DE0): the texts day; calls HashMap_CopyCtor_PROLOGUE_6, HashMap_Dtor_PROLOGUE, StringMap_Index_PROLOGUE_461120, ScriptString_FromText, Scr_SetMenuStrings (the same code as BroScr_SetWheelSmokeFxCall_TUNISIA, 0x004D99D0, of TUNISIA)
void BroScr_SetWheelSmokeFxCall_BUCHHOLZ_774DE0(X86Context& c) {
    c.esp = c.esp - 0x2Cu;  // 00774DE0 sub esp, 0x2C
    c.eax = R32(0x922078u);  // 00774DE3 mov eax, [0x00922078]
    c.eax = c.eax + 0x57Cu;  // 00774DE8 add eax, 0x57C
    Push(c, c.eax);  // 00774DED push eax
    c.ecx = c.esp + 0x8u;  // 00774DEE lea ecx, [esp+0x08]
    CallAt(c, 0x00460D40, 0x00774DF7);  // 00774DF2 call 0x00460D40
    c.ecx = c.esp + 0x4u;  // 00774DF7 lea ecx, [esp+0x04]
    CallAt(c, 0x0045EBE0, 0x00774E00);  // 00774DFB call 0x0045EBE0
    c.ecx = R32(0x922078u);  // 00774E00 mov ecx, [0x00922078]
    c.eax = c.esp;  // 00774E06 lea eax, [esp]
    Push(c, c.eax);  // 00774E09 push eax
    c.ecx = c.ecx + 0x57Cu;  // 00774E0A add ecx, 0x57C
    W32(c.esp + 0x4u, 0x438C482Fu);  // 00774E10 mov dword ptr [esp+0x04], 0x438C482F
    CallAt(c, 0x00461120, 0x00774E1D);  // 00774E18 call 0x00461120
    if (R32(c.eax) == 0x0u) {  // 00774E20 jnz 0x00774E48
        Push(c, c.ecx);  // 00774E22 push ecx
        c.ecx = c.esp;  // 00774E23 mov ecx, esp
        W32(c.esp + 0x4u, c.esp);  // 00774E25 mov [esp+0x04], esp
        Push(c, 0x7FF364u);  // 00774E29 push 0x7FF364
        CallAt(c, 0x0011EB50, 0x00774E33);  // 00774E2E call 0x0011EB50
        Push(c, c.ecx);  // 00774E33 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 00774E34 mov ecx, [esp+0x38]
        c.eax = c.esp;  // 00774E38 mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 00774E3A mov [esp+0x08], esp
        W32(c.eax, c.ecx);  // 00774E3E mov [eax], ecx
        CallAt(c, 0x0015D170, 0x00774E45);  // 00774E40 call 0x0015D170
        c.esp = c.esp + 0x8u;  // 00774E45 add esp, 0x08
    }
    c.esp = c.esp + 0x2Cu;  // 00774E48 add esp, 0x2C
    return Ret(c);  // 00774E4B ret
}

// BroLvl_buchholz_FlakGunCrew_Threads (00779800): a piece of BroLvl_tunisia_FlakGunCrew (+0x280); the crew threads of BroLvl_tunisia_FlakGunCrew; calls ScrField_5E241A2A_IsDefined_TUNISIA, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Scr_StartThread_ent_ent_hash_PROLOGUE; a loop (the same code as BroLvl_tunisia_FlakGunCrew_Threads, 0x004DC320, of TUNISIA)
void BroLvl_buchholz_FlakGunCrew_Threads(X86Context& c) {
    Push(c, c.ecx);  // 00779800 push ecx
    Push(c, c.ebx);  // 00779801 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 00779802 mov ebx, [esp+0x0C]
    Push(c, c.esi);  // 00779806 push esi
    Push(c, c.edi);  // 00779807 push edi
    Push(c, c.ecx);  // 00779808 push ecx
    c.eax = c.esp;  // 00779809 mov eax, esp
    c.esi = c.esp + 0x13u;  // 0077980B lea esi, [esp+0x13]
    W32(c.eax, c.ebx);  // 0077980F mov [eax], ebx
    CallAt(c, 0x0076DB80, 0x00779816);  // 00779811 call 0x0076DB80
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00779816 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00779818 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_007798BF;  // 0077981D jz 0x007798BF
    c.esi = 0u;  // 00779823 xor esi, esi
loc_00779825:
    Push(c, c.ebx);  // 00779825 push ebx
    CallAt(c, 0x0011DB20, 0x0077982B);  // 00779826 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0077982B add esp, 0x04
    if (c.eax == 0) {  // 00779830 jnz 0x00779837
        c.eax = 0x922E94u;  // 00779832 mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 00779837 push 0x5E241A2A
    c.ecx = c.eax;  // 0077983C mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00779843);  // 0077983E call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 00779843 mov eax, [eax+0x08]
    c.ecx = 0u;  // 00779846 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 0077984A setl cl
    c.eax = c.ecx;  // 0077984D mov eax, ecx
    if (c.eax == 0) goto loc_007798BF;  // 00779851 jz 0x007798BF
    c.edx = c.esp + 0x18u;  // 00779853 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00779857 push edx
    c.eax = c.esp + 0x18u;  // 00779858 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0077985C push eax
    Push(c, c.ebx);  // 0077985D push ebx
    CallAt(c, 0x0011DB20, 0x00779863);  // 0077985E call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00779863 add esp, 0x04
    if (c.eax == 0) {  // 00779868 jnz 0x0077986F
        c.eax = 0x922E94u;  // 0077986A mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 0077986F push 0x5E241A2A
    c.ecx = c.eax;  // 00779874 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0077987B);  // 00779876 call 0x0045CD50
    c.edi = c.eax;  // 0077987B mov edi, eax
    if (c.esi < R32(c.edi + 0x8u)) {  // 00779880 jnb 0x00779889
        c.ecx = R32(c.edi);  // 00779882 mov ecx, [edi]
        c.eax = c.ecx + c.esi * 4;  // 00779884 lea eax, [ecx+esi*4]
        goto loc_0077989D;  // 00779887 jmp 0x0077989D
    }
    c.eax = c.esi + 0x1u;  // 00779889 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 0077988C lea edx, [eax+0x03]
    Push(c, c.edx);  // 0077988F push edx
    Push(c, c.eax);  // 00779890 push eax
    c.ecx = c.edi;  // 00779891 mov ecx, edi
    CallAt(c, 0x00015A90, 0x00779898);  // 00779893 call 0x00015A90
    c.eax = R32(c.edi);  // 00779898 mov eax, [edi]
    c.eax = c.eax + c.esi * 4;  // 0077989A lea eax, [eax+esi*4]
loc_0077989D:
    c.edx = R32(c.eax);  // 0077989D mov edx, [eax]
    Push(c, c.ecx);  // 0077989F push ecx
    c.ecx = c.esp;  // 007798A0 mov ecx, esp
    Push(c, 0x778DD0u);  // 007798A2 push 0x778DD0
    Push(c, 0x0u);  // 007798A7 push 0x00
    Push(c, 0x0u);  // 007798A9 push 0x00
    Push(c, 0x0u);  // 007798AB push 0x00
    Push(c, 0x0u);  // 007798AD push 0x00
    W32(c.ecx, c.edx);  // 007798AF mov [ecx], edx
    CallAt(c, 0x0045A9D0, 0x007798B6);  // 007798B1 call 0x0045A9D0
    c.esp = c.esp + 0x20u;  // 007798B6 add esp, 0x20
    c.esi = c.esi + 1u;  // 007798B9 inc esi
    goto loc_00779825;  // 007798BA jmp 0x00779825
loc_007798BF:
    c.edi = Pop(c);  // 007798BF pop edi
    c.esi = Pop(c);  // 007798C0 pop esi
    c.ebx = Pop(c);  // 007798C1 pop ebx
    c.ecx = Pop(c);  // 007798C2 pop ecx
    return Ret(c);  // 007798C3 ret
}

// LevelScript_buchholz_ModuleEntry (0078A010): the level module's entry: the engine's interface table (the second argument) called to register it, the script interface slots (0x922140) and the object callbacks set (Scr_SetObjectCallbacks), the level's functions stored in the table and the anim names (anim_main_*) registered (the same code as LevelScript_prologue_ModuleEntry, 0x004588D0, of PROLOGUE)
void LevelScript_buchholz_ModuleEntry(X86Context& c) {
    Push(c, c.esi);  // 0078A010 push esi
    c.esi = R32(c.esp + 0xCu);  // 0078A011 mov esi, [esp+0x0C]
    CallAt(c, R32(c.esi + 0x90u), 0x0078A01B);  // 0078A015 call [esi+0x90]
    c.eax = R32(c.esp + 0x8u);  // 0078A01B mov eax, [esp+0x08]
    Push(c, 0x9Cu);  // 0078A01F push 0x9C
    W32(c.eax, 0x922140u);  // 0078A024 mov dword ptr [eax], 0x922140
    Push(c, 0xD1Cu);  // 0078A02A push 0xD1C
    W8(0x922164u, uint8_t(0x0u));  // 0078A02F mov byte ptr [0x00922164], 0x00
    CallAt(c, R32(c.esi), 0x0078A038);  // 0078A036 call [esi]
    Push(c, c.esi);  // 0078A038 push esi
    W32(0x922E70u, 0x7755E0u);  // 0078A039 mov dword ptr [0x00922E70], 0x7755E0
    CallAt(c, 0x0011F180, 0x0078A048);  // 0078A043 call 0x0011F180
    Push(c, c.esi);  // 0078A048 push esi
    CallAt(c, 0x0077E870, 0x0078A04E);  // 0078A049 call 0x0077E870
    Push(c, 0x1DCCA0u);  // 0078A04E push 0x1DCCA0
    Push(c, 0x83A884u);  // 0078A053 push 0x83A884
    W32(c.esi + 0x74u, 0x760020u);  // 0078A058 mov dword ptr [esi+0x74], 0x760020
    W32(c.esi + 0x58u, 0x763ED0u);  // 0078A05F mov dword ptr [esi+0x58], 0x763ED0
    W32(c.esi + 0x5Cu, 0x760040u);  // 0078A066 mov dword ptr [esi+0x5C], 0x760040
    W32(c.esi + 0x60u, 0x760050u);  // 0078A06D mov dword ptr [esi+0x60], 0x760050
    W32(c.esi + 0x54u, 0x763390u);  // 0078A074 mov dword ptr [esi+0x54], 0x763390
    W32(c.esi + 0x68u, 0x7600F0u);  // 0078A07B mov dword ptr [esi+0x68], 0x7600F0
    W32(c.esi + 0x64u, 0x760100u);  // 0078A082 mov dword ptr [esi+0x64], 0x760100
    W32(c.esi + 0x6Cu, 0x763F00u);  // 0078A089 mov dword ptr [esi+0x6C], 0x763F00
    W32(c.esi + 0x70u, 0x760030u);  // 0078A090 mov dword ptr [esi+0x70], 0x760030
    W32(c.esi + 0x88u, 0x760110u);  // 0078A097 mov dword ptr [esi+0x88], 0x760110
    W32(c.esi + 0x8Cu, 0x77F650u);  // 0078A0A1 mov dword ptr [esi+0x8C], 0x77F650
    W32(c.esi + 0x84u, 0x1ACC10u);  // 0078A0AB mov dword ptr [esi+0x84], 0x1ACC10
    W32(c.esi + 0x80u, 0x7851F0u);  // 0078A0B5 mov dword ptr [esi+0x80], 0x7851F0
    CallAt(c, R32(c.esi + 0x94u), 0x0078A0C5);  // 0078A0BF call [esi+0x94]
    Push(c, 0x1DD850u);  // 0078A0C5 push 0x1DD850
    Push(c, 0x83A870u);  // 0078A0CA push 0x83A870
    CallAt(c, R32(c.esi + 0x94u), 0x0078A0D5);  // 0078A0CF call [esi+0x94]
    Push(c, 0x1DCCD0u);  // 0078A0D5 push 0x1DCCD0
    Push(c, 0x83A850u);  // 0078A0DA push 0x83A850
    CallAt(c, R32(c.esi + 0x94u), 0x0078A0E5);  // 0078A0DF call [esi+0x94]
    Push(c, 0x1DE940u);  // 0078A0E5 push 0x1DE940
    Push(c, 0x83A834u);  // 0078A0EA push 0x83A834
    CallAt(c, R32(c.esi + 0x94u), 0x0078A0F5);  // 0078A0EF call [esi+0x94]
    Push(c, 0x1D96D0u);  // 0078A0F5 push 0x1D96D0
    Push(c, 0x83A818u);  // 0078A0FA push 0x83A818
    CallAt(c, R32(c.esi + 0x94u), 0x0078A105);  // 0078A0FF call [esi+0x94]
    Push(c, 0x1DCCF0u);  // 0078A105 push 0x1DCCF0
    Push(c, 0x83A800u);  // 0078A10A push 0x83A800
    CallAt(c, R32(c.esi + 0x94u), 0x0078A115);  // 0078A10F call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 0078A115 add esp, 0x40
    Push(c, 0x1DD870u);  // 0078A118 push 0x1DD870
    Push(c, 0x83A7E8u);  // 0078A11D push 0x83A7E8
    CallAt(c, R32(c.esi + 0x94u), 0x0078A128);  // 0078A122 call [esi+0x94]
    Push(c, 0x1DE960u);  // 0078A128 push 0x1DE960
    Push(c, 0x83A7D0u);  // 0078A12D push 0x83A7D0
    CallAt(c, R32(c.esi + 0x94u), 0x0078A138);  // 0078A132 call [esi+0x94]
    Push(c, 0x1DD890u);  // 0078A138 push 0x1DD890
    Push(c, 0x83A7B8u);  // 0078A13D push 0x83A7B8
    CallAt(c, R32(c.esi + 0x94u), 0x0078A148);  // 0078A142 call [esi+0x94]
    Push(c, 0x1DD8B0u);  // 0078A148 push 0x1DD8B0
    Push(c, 0x83A7A0u);  // 0078A14D push 0x83A7A0
    CallAt(c, R32(c.esi + 0x94u), 0x0078A158);  // 0078A152 call [esi+0x94]
    Push(c, 0x1D96F0u);  // 0078A158 push 0x1D96F0
    Push(c, 0x83A784u);  // 0078A15D push 0x83A784
    CallAt(c, R32(c.esi + 0x94u), 0x0078A168);  // 0078A162 call [esi+0x94]
    Push(c, 0x1D9710u);  // 0078A168 push 0x1D9710
    Push(c, 0x83A768u);  // 0078A16D push 0x83A768
    CallAt(c, R32(c.esi + 0x94u), 0x0078A178);  // 0078A172 call [esi+0x94]
    Push(c, 0x1D9730u);  // 0078A178 push 0x1D9730
    Push(c, 0x83A758u);  // 0078A17D push 0x83A758
    CallAt(c, R32(c.esi + 0x94u), 0x0078A188);  // 0078A182 call [esi+0x94]
    Push(c, 0x1C79E0u);  // 0078A188 push 0x1C79E0
    Push(c, 0x83A738u);  // 0078A18D push 0x83A738
    CallAt(c, R32(c.esi + 0x94u), 0x0078A198);  // 0078A192 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 0078A198 add esp, 0x40
    Push(c, 0x1CDB10u);  // 0078A19B push 0x1CDB10
    Push(c, 0x83A728u);  // 0078A1A0 push 0x83A728
    CallAt(c, R32(c.esi + 0x94u), 0x0078A1AB);  // 0078A1A5 call [esi+0x94]
    Push(c, 0x1E3DA0u);  // 0078A1AB push 0x1E3DA0
    Push(c, 0x83A714u);  // 0078A1B0 push 0x83A714
    CallAt(c, R32(c.esi + 0x94u), 0x0078A1BB);  // 0078A1B5 call [esi+0x94]
    Push(c, 0x1E3C60u);  // 0078A1BB push 0x1E3C60
    Push(c, 0x83A704u);  // 0078A1C0 push 0x83A704
    CallAt(c, R32(c.esi + 0x94u), 0x0078A1CB);  // 0078A1C5 call [esi+0x94]
    Push(c, 0x1DCD10u);  // 0078A1CB push 0x1DCD10
    Push(c, 0x83A6F4u);  // 0078A1D0 push 0x83A6F4
    CallAt(c, R32(c.esi + 0x94u), 0x0078A1DB);  // 0078A1D5 call [esi+0x94]
    Push(c, 0x1CDB30u);  // 0078A1DB push 0x1CDB30
    Push(c, 0x83A6E0u);  // 0078A1E0 push 0x83A6E0
    CallAt(c, R32(c.esi + 0x94u), 0x0078A1EB);  // 0078A1E5 call [esi+0x94]
    Push(c, 0x1C25F0u);  // 0078A1EB push 0x1C25F0
    Push(c, 0x83A6C8u);  // 0078A1F0 push 0x83A6C8
    CallAt(c, R32(c.esi + 0x94u), 0x0078A1FB);  // 0078A1F5 call [esi+0x94]
    Push(c, 0x1ACAC0u);  // 0078A1FB push 0x1ACAC0
    Push(c, 0x83A6ACu);  // 0078A200 push 0x83A6AC
    CallAt(c, R32(c.esi + 0x94u), 0x0078A20B);  // 0078A205 call [esi+0x94]
    Push(c, 0x1C7A00u);  // 0078A20B push 0x1C7A00
    Push(c, 0x83A69Cu);  // 0078A210 push 0x83A69C
    CallAt(c, R32(c.esi + 0x94u), 0x0078A21B);  // 0078A215 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 0078A21B add esp, 0x40
    Push(c, 0x1C7A40u);  // 0078A21E push 0x1C7A40
    Push(c, 0x7F8C78u);  // 0078A223 push 0x7F8C78
    CallAt(c, R32(c.esi + 0x94u), 0x0078A22E);  // 0078A228 call [esi+0x94]
    Push(c, 0x1C7A70u);  // 0078A22E push 0x1C7A70
    Push(c, 0x7F8C6Cu);  // 0078A233 push 0x7F8C6C
    CallAt(c, R32(c.esi + 0x94u), 0x0078A23E);  // 0078A238 call [esi+0x94]
    Push(c, 0x1C2610u);  // 0078A23E push 0x1C2610
    Push(c, 0x7F8C5Cu);  // 0078A243 push 0x7F8C5C
    CallAt(c, R32(c.esi + 0x94u), 0x0078A24E);  // 0078A248 call [esi+0x94]
    Push(c, 0x1C2640u);  // 0078A24E push 0x1C2640
    Push(c, 0x7F8C4Cu);  // 0078A253 push 0x7F8C4C
    CallAt(c, R32(c.esi + 0x94u), 0x0078A25E);  // 0078A258 call [esi+0x94]
    Push(c, 0x1C7AA0u);  // 0078A25E push 0x1C7AA0
    Push(c, 0x7F8C3Cu);  // 0078A263 push 0x7F8C3C
    CallAt(c, R32(c.esi + 0x94u), 0x0078A26E);  // 0078A268 call [esi+0x94]
    Push(c, 0x1836A0u);  // 0078A26E push 0x1836A0
    Push(c, 0x83A5F0u);  // 0078A273 push 0x83A5F0
    CallAt(c, R32(c.esi + 0x94u), 0x0078A27E);  // 0078A278 call [esi+0x94]
    Push(c, 0x1836C0u);  // 0078A27E push 0x1836C0
    Push(c, 0x83A5C0u);  // 0078A283 push 0x83A5C0
    CallAt(c, R32(c.esi + 0x94u), 0x0078A28E);  // 0078A288 call [esi+0x94]
    Push(c, 0x1836E0u);  // 0078A28E push 0x1836E0
    Push(c, 0x83A4FCu);  // 0078A293 push 0x83A4FC
    CallAt(c, R32(c.esi + 0x94u), 0x0078A29E);  // 0078A298 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 0078A29E add esp, 0x40
    Push(c, 0x1B8D80u);  // 0078A2A1 push 0x1B8D80
    Push(c, 0x7F8C30u);  // 0078A2A6 push 0x7F8C30
    CallAt(c, R32(c.esi + 0x94u), 0x0078A2B1);  // 0078A2AB call [esi+0x94]
    Push(c, 0x1B8D60u);  // 0078A2B1 push 0x1B8D60
    Push(c, 0x7F8C24u);  // 0078A2B6 push 0x7F8C24
    CallAt(c, R32(c.esi + 0x94u), 0x0078A2C1);  // 0078A2BB call [esi+0x94]
    Push(c, 0x1B8C80u);  // 0078A2C1 push 0x1B8C80
    Push(c, 0x7F8C18u);  // 0078A2C6 push 0x7F8C18
    CallAt(c, R32(c.esi + 0x94u), 0x0078A2D1);  // 0078A2CB call [esi+0x94]
    Push(c, 0x1B8CA0u);  // 0078A2D1 push 0x1B8CA0
    Push(c, 0x7F8C08u);  // 0078A2D6 push 0x7F8C08
    CallAt(c, R32(c.esi + 0x94u), 0x0078A2E1);  // 0078A2DB call [esi+0x94]
    Push(c, 0x1B8D00u);  // 0078A2E1 push 0x1B8D00
    Push(c, 0x7F8BFCu);  // 0078A2E6 push 0x7F8BFC
    CallAt(c, R32(c.esi + 0x94u), 0x0078A2F1);  // 0078A2EB call [esi+0x94]
    Push(c, 0x1B8D00u);  // 0078A2F1 push 0x1B8D00
    Push(c, 0x7F8BECu);  // 0078A2F6 push 0x7F8BEC
    CallAt(c, R32(c.esi + 0x94u), 0x0078A301);  // 0078A2FB call [esi+0x94]
    Push(c, 0x1B8D20u);  // 0078A301 push 0x1B8D20
    Push(c, 0x7F8BDCu);  // 0078A306 push 0x7F8BDC
    CallAt(c, R32(c.esi + 0x94u), 0x0078A311);  // 0078A30B call [esi+0x94]
    Push(c, 0x1B8D40u);  // 0078A311 push 0x1B8D40
    Push(c, 0x7F8BC8u);  // 0078A316 push 0x7F8BC8
    CallAt(c, R32(c.esi + 0x94u), 0x0078A321);  // 0078A31B call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 0078A321 add esp, 0x40
    Push(c, 0x1B8E00u);  // 0078A324 push 0x1B8E00
    Push(c, 0x7F8BBCu);  // 0078A329 push 0x7F8BBC
    CallAt(c, R32(c.esi + 0x94u), 0x0078A334);  // 0078A32E call [esi+0x94]
    Push(c, 0x1B8C60u);  // 0078A334 push 0x1B8C60
    Push(c, 0x7F8BACu);  // 0078A339 push 0x7F8BAC
    CallAt(c, R32(c.esi + 0x94u), 0x0078A344);  // 0078A33E call [esi+0x94]
    Push(c, 0x1B8E80u);  // 0078A344 push 0x1B8E80
    Push(c, 0x7F8BA0u);  // 0078A349 push 0x7F8BA0
    CallAt(c, R32(c.esi + 0x94u), 0x0078A354);  // 0078A34E call [esi+0x94]
    Push(c, 0x1B8CC0u);  // 0078A354 push 0x1B8CC0
    Push(c, 0x7F8B90u);  // 0078A359 push 0x7F8B90
    CallAt(c, R32(c.esi + 0x94u), 0x0078A364);  // 0078A35E call [esi+0x94]
    Push(c, 0x1B8CE0u);  // 0078A364 push 0x1B8CE0
    Push(c, 0x7F8B80u);  // 0078A369 push 0x7F8B80
    CallAt(c, R32(c.esi + 0x94u), 0x0078A374);  // 0078A36E call [esi+0x94]
    Push(c, 0x1B8DC0u);  // 0078A374 push 0x1B8DC0
    Push(c, 0x7F8B74u);  // 0078A379 push 0x7F8B74
    CallAt(c, R32(c.esi + 0x94u), 0x0078A384);  // 0078A37E call [esi+0x94]
    Push(c, 0x1B8DE0u);  // 0078A384 push 0x1B8DE0
    Push(c, 0x7F8B68u);  // 0078A389 push 0x7F8B68
    CallAt(c, R32(c.esi + 0x94u), 0x0078A394);  // 0078A38E call [esi+0x94]
    Push(c, 0x1B8E60u);  // 0078A394 push 0x1B8E60
    Push(c, 0x7F8B5Cu);  // 0078A399 push 0x7F8B5C
    CallAt(c, R32(c.esi + 0x94u), 0x0078A3A4);  // 0078A39E call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 0078A3A4 add esp, 0x40
    Push(c, 0x1B8E20u);  // 0078A3A7 push 0x1B8E20
    Push(c, 0x7F8B54u);  // 0078A3AC push 0x7F8B54
    CallAt(c, R32(c.esi + 0x94u), 0x0078A3B7);  // 0078A3B1 call [esi+0x94]
    Push(c, 0x1B8DA0u);  // 0078A3B7 push 0x1B8DA0
    Push(c, 0x7F8B44u);  // 0078A3BC push 0x7F8B44
    CallAt(c, R32(c.esi + 0x94u), 0x0078A3C7);  // 0078A3C1 call [esi+0x94]
    Push(c, 0x1B8E40u);  // 0078A3C7 push 0x1B8E40
    Push(c, 0x7F8B38u);  // 0078A3CC push 0x7F8B38
    CallAt(c, R32(c.esi + 0x94u), 0x0078A3D7);  // 0078A3D1 call [esi+0x94]
    Push(c, 0x1B8EA0u);  // 0078A3D7 push 0x1B8EA0
    Push(c, 0x7F8B2Cu);  // 0078A3DC push 0x7F8B2C
    CallAt(c, R32(c.esi + 0x94u), 0x0078A3E7);  // 0078A3E1 call [esi+0x94]
    c.esp = c.esp + 0x20u;  // 0078A3E7 add esp, 0x20
    c.eax = 0x789ED0u;  // 0078A3EA mov eax, 0x789ED0
    c.esi = Pop(c);  // 0078A3EF pop esi
    return Ret(c);  // 0078A3F0 ret
}

// AeThreadFunctor5_ent_ent_f_f_b_Invoke_BUCHHOLZ (0078A810): calls a call through [ecx+0x04] (the same code as AeThreadFunctor5_ent_ent_f_f_b_Invoke_MONS1, 0x0073A810, of MONS1) (the same code as AeThreadFunctor5_ent_ent_f_f_b_Invoke_BUCHHOLZ, 0x0078A810, of BUCHHOLZ) (the same code as AeThreadFunctor5_ent_ent_f_f_b_Invoke_BUCHHOLZ, 0x0078A810, of BUCHHOLZ)
void AeThreadFunctor5_ent_ent_f_f_b_Invoke_BUCHHOLZ(X86Context& c) {
    c.edx = R32(c.ecx + 0x14u);  // 0078A810 mov edx, [ecx+0x14]
    c.eax = 0u;  // 0078A813 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x18u)));  // 0078A815 mov al, byte ptr [ecx+0x18]
    Push(c, c.eax);  // 0078A818 push eax
    c.eax = R32(c.ecx + 0x10u);  // 0078A819 mov eax, [ecx+0x10]
    Push(c, c.edx);  // 0078A81C push edx
    c.edx = R32(c.ecx + 0xCu);  // 0078A81D mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 0078A820 push eax
    Push(c, c.ecx);  // 0078A821 push ecx
    c.eax = c.esp;  // 0078A822 mov eax, esp
    W32(c.eax, c.edx);  // 0078A824 mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 0078A826 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0078A829 push ecx
    c.eax = c.esp;  // 0078A82A mov eax, esp
    W32(c.eax, c.edx);  // 0078A82C mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0078A831);  // 0078A82E call [ecx+0x04]
    c.esp = c.esp + 0x14u;  // 0078A831 add esp, 0x14
    return Ret(c);  // 0078A834 ret
}

// AeThreadFunctor6_ent_str_str_f_b_str_BUCHHOLZ_Dtor (0078AC10): calls ; sets the level object's byte +0x10; in an SEH frame, its script strings released (the same code as AeThreadFunctor6_ent_str_str_f_b_str_MONS1_Dtor, 0x0073B3F0, of MONS1) (the same code as AeThreadFunctor6_ent_str_str_f_b_str_BUCHHOLZ_Dtor, 0x0078AC10, of BUCHHOLZ) (the same code as AeThreadFunctor6_ent_str_str_f_b_str_BUCHHOLZ_Dtor, 0x0078AC10, of BUCHHOLZ)
void AeThreadFunctor6_ent_str_str_f_b_str_BUCHHOLZ_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0078AC10 push 0xFFFFFFFF
    Push(c, 0x36794Eu);  // 0078AC12 push 0x36794E
    c.eax = R32(c.fs_base);  // 0078AC17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078AC1D push eax
    W32(c.fs_base, c.esp);  // 0078AC1E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078AC25 push ecx
    Push(c, c.esi);  // 0078AC26 push esi
    c.esi = c.ecx;  // 0078AC27 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0078AC29 mov [esp+0x04], esi
    c.ecx = c.esi + 0x1Cu;  // 0078AC2D lea ecx, [esi+0x1C]
    W32(c.esp + 0x10u, 0x2u);  // 0078AC30 mov dword ptr [esp+0x10], 0x02
    CallAt(c, 0x0011D640, 0x0078AC3D);  // 0078AC38 call 0x0011D640
    c.ecx = c.esi + 0x10u;  // 0078AC3D lea ecx, [esi+0x10]
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 0078AC40 mov byte ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x0078AC4A);  // 0078AC45 call 0x0011D640
    c.ecx = c.esi + 0xCu;  // 0078AC4A lea ecx, [esi+0x0C]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0078AC4D mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0078AC57);  // 0078AC52 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0078AC57 mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0078AC5B mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0078AC61 pop esi
    W32(c.fs_base, c.ecx);  // 0078AC62 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0078AC69 add esp, 0x10
    return Ret(c);  // 0078AC6C ret
}

// BroLvl_liberator_AssignVec3Array_BUCHHOLZ (0078B000): a vector array reassigned (FUN_005b4350); calls FUN_005b4350, Scr_Free; a loop; ret 0x4 (the same code as BroLvl_liberator_AssignVec3Array, 0x005B4CD0, of LIBEATOR)
void BroLvl_liberator_AssignVec3Array_BUCHHOLZ(X86Context& c) {
    Push(c, c.ecx);  // 0078B000 push ecx
    Push(c, c.esi);  // 0078B001 push esi
    c.esi = c.ecx;  // 0078B002 mov esi, ecx
    c.eax = R32(c.esi + 0x8u);  // 0078B004 mov eax, [esi+0x08]
    if (c.eax < R32(c.esi + 0x4u)) goto loc_0078B06D;  // 0078B00A jb 0x0078B06D
    Push(c, c.ebx);  // 0078B00C push ebx
    c.ebx = c.eax + 0x4u;  // 0078B00D lea ebx, [eax+0x04]
    Push(c, c.edi);  // 0078B010 push edi
    c.eax = c.eax + 1u;  // 0078B011 inc eax
    Push(c, c.eax);  // 0078B012 push eax
    Push(c, c.ebx);  // 0078B013 push ebx
    c.ecx = c.esi;  // 0078B014 mov ecx, esi
    W32(c.esp + 0x14u, c.ebx);  // 0078B016 mov [esp+0x14], ebx
    CallAt(c, 0x0078AD10, 0x0078B01F);  // 0078B01A call 0x0078AD10
    c.edi = c.eax;  // 0078B01F mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 0078B021 mov eax, [esi+0x08]
    c.ecx = 0u;  // 0078B024 xor ecx, ecx
    if (int32_t(c.eax) == 0) goto loc_0078B057;  // 0078B028 jbe 0x0078B057
    c.eax = 0u;  // 0078B02A xor eax, eax
    Push(c, c.ebp);  // 0078B02C push ebp
    c.ecx = c.ecx;  // 0078B02D lea ecx, [ecx]
loc_0078B030:
    c.edx = R32(c.esi);  // 0078B030 mov edx, [esi]
    c.edx = c.edx + c.eax;  // 0078B032 add edx, eax
    c.ebp = R32(c.edx);  // 0078B034 mov ebp, [edx]
    c.ebx = c.eax + c.edi * 1;  // 0078B036 lea ebx, [eax+edi*1]
    W32(c.ebx, c.ebp);  // 0078B039 mov [ebx], ebp
    c.ebp = R32(c.edx + 0x4u);  // 0078B03B mov ebp, [edx+0x04]
    W32(c.ebx + 0x4u, c.ebp);  // 0078B03E mov [ebx+0x04], ebp
    c.edx = R32(c.edx + 0x8u);  // 0078B041 mov edx, [edx+0x08]
    W32(c.ebx + 0x8u, c.edx);  // 0078B044 mov [ebx+0x08], edx
    c.edx = R32(c.esi + 0x8u);  // 0078B047 mov edx, [esi+0x08]
    c.ecx = c.ecx + 1u;  // 0078B04A inc ecx
    c.eax = c.eax + 0xCu;  // 0078B04B add eax, 0x0C
    if (c.ecx < c.edx) goto loc_0078B030;  // 0078B050 jb 0x0078B030
    c.ebx = R32(c.esp + 0x10u);  // 0078B052 mov ebx, [esp+0x10]
    c.ebp = Pop(c);  // 0078B056 pop ebp
loc_0078B057:
    c.eax = R32(c.esi);  // 0078B057 mov eax, [esi]
    if (c.eax != 0) {  // 0078B05B jz 0x0078B066
        Push(c, c.eax);  // 0078B05D push eax
        CallAt(c, 0x002F5E10, 0x0078B063);  // 0078B05E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0078B063 add esp, 0x04
    }
    W32(c.esi, c.edi);  // 0078B066 mov [esi], edi
    c.edi = Pop(c);  // 0078B068 pop edi
    W32(c.esi + 0x4u, c.ebx);  // 0078B069 mov [esi+0x04], ebx
    c.ebx = Pop(c);  // 0078B06C pop ebx
loc_0078B06D:
    c.eax = R32(c.esi + 0x8u);  // 0078B06D mov eax, [esi+0x08]
    c.ecx = R32(c.esi);  // 0078B070 mov ecx, [esi]
    c.eax = c.eax + c.eax * 2;  // 0078B072 lea eax, [eax+eax*2]
    c.edx = c.ecx + c.eax * 4;  // 0078B075 lea edx, [ecx+eax*4]
    c.eax = R32(c.esp + 0xCu);  // 0078B078 mov eax, [esp+0x0C]
    c.ecx = R32(c.eax);  // 0078B07C mov ecx, [eax]
    W32(c.edx, c.ecx);  // 0078B07E mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0078B080 mov ecx, [eax+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 0078B083 mov [edx+0x04], ecx
    c.eax = R32(c.eax + 0x8u);  // 0078B086 mov eax, [eax+0x08]
    W32(c.edx + 0x8u, c.eax);  // 0078B089 mov [edx+0x08], eax
    W32(c.esi + 0x8u, R32(c.esi + 0x8u) + 1u);  // 0078B08C inc [esi+0x08]
    c.esi = Pop(c);  // 0078B08F pop esi
    c.ecx = Pop(c);  // 0078B090 pop ecx
    return Ret(c, 0x4);  // 0078B091 ret 0x04
}

// HashMap_LowerBound_BUCHHOLZ (0078B560): (ecx map, out, key; ret 8) the first node of the key's bucket whose key is not less than key, or the end (the same code as HashMap_LowerBound_PROLOGUE, 0x0045E450, of PROLOGUE)
void HashMap_LowerBound_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0078B560 push ecx
    c.eax = R32(c.esp + 0xCu);  // 0078B561 mov eax, [esp+0x0C]
    c.edx = R32(c.ecx + 0x20u);  // 0078B565 mov edx, [ecx+0x20]
    Push(c, c.esi);  // 0078B568 push esi
    c.esi = R32(c.eax);  // 0078B569 mov esi, [eax]
    c.eax = c.esi;  // 0078B56B mov eax, esi
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0078B56D xor eax, 0xDEADBEEF
    Push(c, c.edi);  // 0078B572 push edi
    c.edi = R32(c.ecx + 0x24u);  // 0078B573 mov edi, [ecx+0x24]
    c.eax = c.eax & c.edx;  // 0078B576 and eax, edx
    if (c.edi <= c.eax) {  // 0078B57A jnbe 0x0078B585
        c.edx = c.edx >> 1u;  // 0078B57C shr edx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 0078B57E or edi, 0xFFFFFFFF
        c.edi = c.edi - c.edx;  // 0078B581 sub edi, edx
        c.eax = c.eax + c.edi;  // 0078B583 add eax, edi
    }
    c.edx = R32(c.ecx + 0x14u);  // 0078B585 mov edx, [ecx+0x14]
    c.edi = R32(c.edx + c.eax * 4 + 0x4u);  // 0078B588 mov edi, [edx+eax*4+0x04]
    c.edx = c.edx + c.eax * 4;  // 0078B58C lea edx, [edx+eax*4]
    c.eax = R32(c.edx);  // 0078B58F mov eax, [edx]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.eax);  // 0078B593 mov [esp+0x14], eax
    if (ua == ub) goto loc_0078B5AF;  // 0078B597 jz 0x0078B5AF
    c.edx = c.edi;  // 0078B599 mov edx, edi
    goto loc_0078B5A0;  // 0078B59B jmp 0x0078B5A0
loc_0078B5A0:
    if (int32_t(R32(c.eax + 0x8u)) >= int32_t(c.esi)) goto loc_0078B5BE;  // 0078B5A3 jnl 0x0078B5BE
    c.eax = R32(c.eax);  // 0078B5A5 mov eax, [eax]
    if (c.eax != c.edx) goto loc_0078B5A0;  // 0078B5A9 jnz 0x0078B5A0
    W32(c.esp + 0x14u, c.eax);  // 0078B5AB mov [esp+0x14], eax
loc_0078B5AF:
    c.edx = R32(c.ecx + 0x8u);  // 0078B5AF mov edx, [ecx+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0078B5B2 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0078B5B6 pop edi
    W32(c.eax, c.edx);  // 0078B5B7 mov [eax], edx
    c.esi = Pop(c);  // 0078B5B9 pop esi
    c.ecx = Pop(c);  // 0078B5BA pop ecx
    return Ret(c, 0x8);  // 0078B5BB ret 0x08
loc_0078B5BE:
    ua = c.esi; ub = R32(c.eax + 0x8u);
    W32(c.esp + 0x14u, c.eax);  // 0078B5C1 mov [esp+0x14], eax
    if (int32_t(ua) < int32_t(ub)) {  // 0078B5C5 jnl 0x0078B5E0
        c.eax = R32(c.ecx + 0x8u);  // 0078B5C7 mov eax, [ecx+0x08]
        W32(c.esp + 0x8u, c.eax);  // 0078B5CA mov [esp+0x08], eax
        c.eax = c.esp + 0x8u;  // 0078B5CE lea eax, [esp+0x08]
        c.ecx = R32(c.eax);  // 0078B5D2 mov ecx, [eax]
        c.eax = R32(c.esp + 0x10u);  // 0078B5D4 mov eax, [esp+0x10]
        c.edi = Pop(c);  // 0078B5D8 pop edi
        W32(c.eax, c.ecx);  // 0078B5D9 mov [eax], ecx
        c.esi = Pop(c);  // 0078B5DB pop esi
        c.ecx = Pop(c);  // 0078B5DC pop ecx
        return Ret(c, 0x8);  // 0078B5DD ret 0x08
    }
    c.eax = c.esp + 0x14u;  // 0078B5E0 lea eax, [esp+0x14]
    c.ecx = R32(c.eax);  // 0078B5E4 mov ecx, [eax]
    c.eax = R32(c.esp + 0x10u);  // 0078B5E6 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0078B5EA pop edi
    W32(c.eax, c.ecx);  // 0078B5EB mov [eax], ecx
    c.esi = Pop(c);  // 0078B5ED pop esi
    c.ecx = Pop(c);  // 0078B5EE pop ecx
    return Ret(c, 0x8);  // 0078B5EF ret 0x08
}

// HashMap_LowerBound_BUCHHOLZ_Loop (0078B59D): the loop of HashMap_LowerBound_PROLOGUE: the bucket's nodes walked while their key is less than esi (the same code as HashMap_LowerBound_PROLOGUE_Loop, 0x0045E48D, of PROLOGUE)
void HashMap_LowerBound_BUCHHOLZ_Loop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 0078B59D lea ecx, [ecx]
loc_0078B5A0:
    if (int32_t(R32(c.eax + 0x8u)) < int32_t(c.esi)) {  // 0078B5A3 jnl 0x0078B5BE
        c.eax = R32(c.eax);  // 0078B5A5 mov eax, [eax]
        if (c.eax != c.edx) goto loc_0078B5A0;  // 0078B5A9 jnz 0x0078B5A0
        W32(c.esp + 0x14u, c.eax);  // 0078B5AB mov [esp+0x14], eax
        c.edx = R32(c.ecx + 0x8u);  // 0078B5AF mov edx, [ecx+0x08]
        c.eax = R32(c.esp + 0x10u);  // 0078B5B2 mov eax, [esp+0x10]
        c.edi = Pop(c);  // 0078B5B6 pop edi
        W32(c.eax, c.edx);  // 0078B5B7 mov [eax], edx
        c.esi = Pop(c);  // 0078B5B9 pop esi
        c.ecx = Pop(c);  // 0078B5BA pop ecx
        return Ret(c, 0x8);  // 0078B5BB ret 0x08
    }
    ua = c.esi; ub = R32(c.eax + 0x8u);
    W32(c.esp + 0x14u, c.eax);  // 0078B5C1 mov [esp+0x14], eax
    if (int32_t(ua) < int32_t(ub)) {  // 0078B5C5 jnl 0x0078B5E0
        c.eax = R32(c.ecx + 0x8u);  // 0078B5C7 mov eax, [ecx+0x08]
        W32(c.esp + 0x8u, c.eax);  // 0078B5CA mov [esp+0x08], eax
        c.eax = c.esp + 0x8u;  // 0078B5CE lea eax, [esp+0x08]
        c.ecx = R32(c.eax);  // 0078B5D2 mov ecx, [eax]
        c.eax = R32(c.esp + 0x10u);  // 0078B5D4 mov eax, [esp+0x10]
        c.edi = Pop(c);  // 0078B5D8 pop edi
        W32(c.eax, c.ecx);  // 0078B5D9 mov [eax], ecx
        c.esi = Pop(c);  // 0078B5DB pop esi
        c.ecx = Pop(c);  // 0078B5DC pop ecx
        return Ret(c, 0x8);  // 0078B5DD ret 0x08
    }
    c.eax = c.esp + 0x14u;  // 0078B5E0 lea eax, [esp+0x14]
    c.ecx = R32(c.eax);  // 0078B5E4 mov ecx, [eax]
    c.eax = R32(c.esp + 0x10u);  // 0078B5E6 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0078B5EA pop edi
    W32(c.eax, c.ecx);  // 0078B5EB mov [eax], ecx
    c.esi = Pop(c);  // 0078B5ED pop esi
    c.ecx = Pop(c);  // 0078B5EE pop ecx
    return Ret(c, 0x8);  // 0078B5EF ret 0x08
}

// HashMap_Find_BUCHHOLZ (0078B600): (ecx map, out, key; ret 8) the node holding key, or the end when there is none (the same code as HashMap_Find_PROLOGUE, 0x0045E6D0, of PROLOGUE)
void HashMap_Find_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0078B600 push ecx
    c.eax = R32(c.esp + 0xCu);  // 0078B601 mov eax, [esp+0x0C]
    c.edx = R32(c.ecx + 0x20u);  // 0078B605 mov edx, [ecx+0x20]
    Push(c, c.esi);  // 0078B608 push esi
    c.esi = R32(c.eax);  // 0078B609 mov esi, [eax]
    c.eax = c.esi;  // 0078B60B mov eax, esi
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0078B60D xor eax, 0xDEADBEEF
    Push(c, c.edi);  // 0078B612 push edi
    c.edi = R32(c.ecx + 0x24u);  // 0078B613 mov edi, [ecx+0x24]
    c.eax = c.eax & c.edx;  // 0078B616 and eax, edx
    if (c.edi <= c.eax) {  // 0078B61A jnbe 0x0078B625
        c.edx = c.edx >> 1u;  // 0078B61C shr edx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 0078B61E or edi, 0xFFFFFFFF
        c.edi = c.edi - c.edx;  // 0078B621 sub edi, edx
        c.eax = c.eax + c.edi;  // 0078B623 add eax, edi
    }
    c.edx = R32(c.ecx + 0x14u);  // 0078B625 mov edx, [ecx+0x14]
    c.edi = R32(c.edx + c.eax * 4 + 0x4u);  // 0078B628 mov edi, [edx+eax*4+0x04]
    c.edx = c.edx + c.eax * 4;  // 0078B62C lea edx, [edx+eax*4]
    c.eax = R32(c.edx);  // 0078B62F mov eax, [edx]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.eax);  // 0078B633 mov [esp+0x14], eax
    if (ua == ub) goto loc_0078B64F;  // 0078B637 jz 0x0078B64F
    c.edx = c.edi;  // 0078B639 mov edx, edi
    goto loc_0078B640;  // 0078B63B jmp 0x0078B640
loc_0078B640:
    if (R32(c.eax + 0x8u) >= c.esi) goto loc_0078B65E;  // 0078B643 jnb 0x0078B65E
    c.eax = R32(c.eax);  // 0078B645 mov eax, [eax]
    if (c.eax != c.edx) goto loc_0078B640;  // 0078B649 jnz 0x0078B640
    W32(c.esp + 0x14u, c.eax);  // 0078B64B mov [esp+0x14], eax
loc_0078B64F:
    c.edx = R32(c.ecx + 0x8u);  // 0078B64F mov edx, [ecx+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0078B652 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0078B656 pop edi
    W32(c.eax, c.edx);  // 0078B657 mov [eax], edx
    c.esi = Pop(c);  // 0078B659 pop esi
    c.ecx = Pop(c);  // 0078B65A pop ecx
    return Ret(c, 0x8);  // 0078B65B ret 0x08
loc_0078B65E:
    ua = c.esi; ub = R32(c.eax + 0x8u);
    W32(c.esp + 0x14u, c.eax);  // 0078B661 mov [esp+0x14], eax
    if (ua < ub) {  // 0078B665 jnb 0x0078B680
        c.eax = R32(c.ecx + 0x8u);  // 0078B667 mov eax, [ecx+0x08]
        W32(c.esp + 0x8u, c.eax);  // 0078B66A mov [esp+0x08], eax
        c.eax = c.esp + 0x8u;  // 0078B66E lea eax, [esp+0x08]
        c.ecx = R32(c.eax);  // 0078B672 mov ecx, [eax]
        c.eax = R32(c.esp + 0x10u);  // 0078B674 mov eax, [esp+0x10]
        c.edi = Pop(c);  // 0078B678 pop edi
        W32(c.eax, c.ecx);  // 0078B679 mov [eax], ecx
        c.esi = Pop(c);  // 0078B67B pop esi
        c.ecx = Pop(c);  // 0078B67C pop ecx
        return Ret(c, 0x8);  // 0078B67D ret 0x08
    }
    c.eax = c.esp + 0x14u;  // 0078B680 lea eax, [esp+0x14]
    c.ecx = R32(c.eax);  // 0078B684 mov ecx, [eax]
    c.eax = R32(c.esp + 0x10u);  // 0078B686 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0078B68A pop edi
    W32(c.eax, c.ecx);  // 0078B68B mov [eax], ecx
    c.esi = Pop(c);  // 0078B68D pop esi
    c.ecx = Pop(c);  // 0078B68E pop ecx
    return Ret(c, 0x8);  // 0078B68F ret 0x08
}

// HashMap_Find_BUCHHOLZ_Loop (0078B63D): the loop of HashMap_Find_PROLOGUE: the bucket's nodes walked while their key is less than esi, then the key checked (the same code as HashMap_Find_PROLOGUE_Loop, 0x0045E70D, of PROLOGUE)
void HashMap_Find_BUCHHOLZ_Loop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 0078B63D lea ecx, [ecx]
loc_0078B640:
    if (R32(c.eax + 0x8u) < c.esi) {  // 0078B643 jnb 0x0078B65E
        c.eax = R32(c.eax);  // 0078B645 mov eax, [eax]
        if (c.eax != c.edx) goto loc_0078B640;  // 0078B649 jnz 0x0078B640
        W32(c.esp + 0x14u, c.eax);  // 0078B64B mov [esp+0x14], eax
        c.edx = R32(c.ecx + 0x8u);  // 0078B64F mov edx, [ecx+0x08]
        c.eax = R32(c.esp + 0x10u);  // 0078B652 mov eax, [esp+0x10]
        c.edi = Pop(c);  // 0078B656 pop edi
        W32(c.eax, c.edx);  // 0078B657 mov [eax], edx
        c.esi = Pop(c);  // 0078B659 pop esi
        c.ecx = Pop(c);  // 0078B65A pop ecx
        return Ret(c, 0x8);  // 0078B65B ret 0x08
    }
    ua = c.esi; ub = R32(c.eax + 0x8u);
    W32(c.esp + 0x14u, c.eax);  // 0078B661 mov [esp+0x14], eax
    if (ua < ub) {  // 0078B665 jnb 0x0078B680
        c.eax = R32(c.ecx + 0x8u);  // 0078B667 mov eax, [ecx+0x08]
        W32(c.esp + 0x8u, c.eax);  // 0078B66A mov [esp+0x08], eax
        c.eax = c.esp + 0x8u;  // 0078B66E lea eax, [esp+0x08]
        c.ecx = R32(c.eax);  // 0078B672 mov ecx, [eax]
        c.eax = R32(c.esp + 0x10u);  // 0078B674 mov eax, [esp+0x10]
        c.edi = Pop(c);  // 0078B678 pop edi
        W32(c.eax, c.ecx);  // 0078B679 mov [eax], ecx
        c.esi = Pop(c);  // 0078B67B pop esi
        c.ecx = Pop(c);  // 0078B67C pop ecx
        return Ret(c, 0x8);  // 0078B67D ret 0x08
    }
    c.eax = c.esp + 0x14u;  // 0078B680 lea eax, [esp+0x14]
    c.ecx = R32(c.eax);  // 0078B684 mov ecx, [eax]
    c.eax = R32(c.esp + 0x10u);  // 0078B686 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0078B68A pop edi
    W32(c.eax, c.ecx);  // 0078B68B mov [eax], ecx
    c.esi = Pop(c);  // 0078B68D pop esi
    c.ecx = Pop(c);  // 0078B68E pop ecx
    return Ret(c, 0x8);  // 0078B68F ret 0x08
}

// BroLvl_buchholz_ScriptChainThread (0077A590): a piece of FUN_005158c0 (+0x70); a thread on the entity's script_chain; calls ScrHandle_GetString2C28, ScrField_script_chain, Scr_StartThread_ent_str_str_PROLOGUE, ScriptString_Release; an SEH frame (the same code as BroLvl_kasspass_ScriptChainThread, 0x00515930, of KASSPASS)
void BroLvl_buchholz_ScriptChainThread(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0077A590 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0077A596 push 0xFFFFFFFF
    Push(c, 0x368C6Eu);  // 0077A598 push 0x368C6E
    Push(c, c.eax);  // 0077A59D push eax
    c.eax = R32(0x922078u);  // 0077A59E mov eax, [0x00922078]
    W32(c.fs_base, c.esp);  // 0077A5A3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0077A5AA sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 0077A5AF push esi
    Push(c, c.edi);  // 0077A5B0 push edi
    if (ua != 0) {  // 0077A5B1 jz 0x0077A5B8
        c.edi = c.eax + 0x4u;  // 0077A5B3 lea edi, [eax+0x04]
        goto loc_0077A5BA;  // 0077A5B6 jmp 0x0077A5BA
    }
    c.edi = 0u;  // 0077A5B8 xor edi, edi
loc_0077A5BA:
    c.eax = c.esp + 0x8u;  // 0077A5BA lea eax, [esp+0x08]
    Push(c, c.eax);  // 0077A5BE push eax
    c.ecx = c.esp + 0x24u;  // 0077A5BF lea ecx, [esp+0x24]
    CallAt(c, 0x00119E50, 0x0077A5C8);  // 0077A5C3 call 0x00119E50
    c.esi = c.eax;  // 0077A5C8 mov esi, eax
    Push(c, c.ecx);  // 0077A5CA push ecx
    c.ecx = R32(c.esp + 0x24u);  // 0077A5CB mov ecx, [esp+0x24]
    c.eax = c.esp;  // 0077A5CF mov eax, esp
    W32(c.esp + 0x1Cu, 0x0u);  // 0077A5D1 mov dword ptr [esp+0x1C], 0x00
    W32(c.esp + 0x10u, c.esp);  // 0077A5D9 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0077A5DD mov [eax], ecx
    CallAt(c, 0x0018E790, 0x0077A5E4);  // 0077A5DF call 0x0018E790
    c.edx = R32(c.edi);  // 0077A5E4 mov edx, [edi]
    c.esp = c.esp + 0x4u;  // 0077A5E6 add esp, 0x04
    Push(c, c.eax);  // 0077A5E9 push eax
    Push(c, c.esi);  // 0077A5EA push esi
    Push(c, c.ecx);  // 0077A5EB push ecx
    c.eax = c.esp;  // 0077A5EC mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0077A5EE mov [esp+0x2C], esp
    Push(c, 0x779E00u);  // 0077A5F2 push 0x779E00
    Push(c, 0x0u);  // 0077A5F7 push 0x00
    Push(c, 0x0u);  // 0077A5F9 push 0x00
    Push(c, 0x0u);  // 0077A5FB push 0x00
    Push(c, 0x0u);  // 0077A5FD push 0x00
    W32(c.eax, c.edx);  // 0077A5FF mov [eax], edx
    CallAt(c, 0x0045AFF0, 0x0077A606);  // 0077A601 call 0x0045AFF0
    c.esp = c.esp + 0x20u;  // 0077A606 add esp, 0x20
    c.ecx = c.esp + 0x8u;  // 0077A609 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0077A60D mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0077A61A);  // 0077A615 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0077A61A mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0077A61E pop edi
    W32(c.fs_base, c.ecx);  // 0077A61F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0077A626 pop esi
    c.esp = c.esp + 0x14u;  // 0077A627 add esp, 0x14
    return Ret(c);  // 0077A62A ret
}

// std_list_BuyNodeKeyArray_Catch_BUCHHOLZ (0078B8BE): a catch block of std_list_BuyNodeKeyArray_PROLOGUE: the node freed (Scr_Free) and the exception thrown on (the same code as std_list_BuyNodeKeyArray_Catch, 0x0045EAAE, of PROLOGUE)
void std_list_BuyNodeKeyArray_Catch_BUCHHOLZ(X86Context& c) {
    c.edx = R32(c.ebp - 0x14u);  // 0078B8BE mov edx, [ebp-0x14]
    Push(c, c.edx);  // 0078B8C1 push edx
    CallAt(c, 0x002F5E10, 0x0078B8C7);  // 0078B8C2 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0078B8C7 add esp, 0x04
    c.edx = 0u;  // 0078B8CA xor edx, edx
    Push(c, c.edx);  // 0078B8CC push edx
    Push(c, c.edx);  // 0078B8CD push edx
    CallAt(c, 0x001F2302, 0x0078B8D3);  // 0078B8CE call 0x001F2302
    x86_trap(c, 0x78B8D3, "int3");  // 0078B8D3 int3
}

// std_vector_InsertN4_BUCHHOLZ (0078BAE0): (ecx vector of words, where, n, value*; ret 0xC) n copies of the value inserted at where, the block regrown when needed (std_vector_Xlen_PROLOGUE past the maximum) (the same code as std_vector_InsertN4_PROLOGUE, 0x0045ECC0, of PROLOGUE)
void std_vector_InsertN4_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0078BAE0 push ebp
    c.ebp = c.esp;  // 0078BAE1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0078BAE3 push 0xFFFFFFFF
    Push(c, 0x369720u);  // 0078BAE5 push 0x369720
    c.eax = R32(c.fs_base);  // 0078BAEA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078BAF0 push eax
    W32(c.fs_base, c.esp);  // 0078BAF1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0078BAF8 sub esp, 0x0C
    c.eax = R32(c.ebp + 0x10u);  // 0078BAFB mov eax, [ebp+0x10]
    Push(c, c.ebx);  // 0078BAFE push ebx
    Push(c, c.esi);  // 0078BAFF push esi
    c.esi = c.ecx;  // 0078BB00 mov esi, ecx
    c.edx = R32(c.esi + 0x4u);  // 0078BB02 mov edx, [esi+0x04]
    ua = c.edx;
    c.ecx = R32(c.eax);  // 0078BB07 mov ecx, [eax]
    Push(c, c.edi);  // 0078BB09 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0078BB0A mov [ebp-0x10], esp
    W32(c.ebp + 0x10u, c.ecx);  // 0078BB0D mov [ebp+0x10], ecx
    if (ua == 0) {  // 0078BB10 jnz 0x0078BB16
        c.eax = 0u;  // 0078BB12 xor eax, eax
        goto loc_0078BB1E;  // 0078BB14 jmp 0x0078BB1E
    }
    c.eax = R32(c.esi + 0xCu);  // 0078BB16 mov eax, [esi+0x0C]
    c.eax = c.eax - c.edx;  // 0078BB19 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0078BB1B sar eax, 0x02
loc_0078BB1E:
    c.ebx = R32(c.ebp + 0xCu);  // 0078BB1E mov ebx, [ebp+0x0C]
    if (c.ebx == 0) goto loc_0078BD13;  // 0078BB23 jz 0x0078BD13
    if (c.edx == 0) {  // 0078BB2B jnz 0x0078BB31
        c.ecx = 0u;  // 0078BB2D xor ecx, ecx
        goto loc_0078BB39;  // 0078BB2F jmp 0x0078BB39
    }
    c.ecx = R32(c.esi + 0x8u);  // 0078BB31 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0078BB34 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0078BB36 sar ecx, 0x02
loc_0078BB39:
    c.edi = 0x3FFFFFFFu;  // 0078BB39 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 0078BB3E sub edi, ecx
    if (c.edi < c.ebx) {  // 0078BB42 jnb 0x0078BB4B
        c.ecx = c.esi;  // 0078BB44 mov ecx, esi
        CallAt(c, 0x0045EB70, 0x0078BB4B);  // 0078BB46 call 0x0045EB70
    }
    if (c.edx == 0) {  // 0078BB4D jnz 0x0078BB53
        c.ecx = 0u;  // 0078BB4F xor ecx, ecx
        goto loc_0078BB5B;  // 0078BB51 jmp 0x0078BB5B
    }
    c.ecx = R32(c.esi + 0x8u);  // 0078BB53 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0078BB56 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0078BB58 sar ecx, 0x02
loc_0078BB5B:
    c.ecx = c.ecx + c.ebx;  // 0078BB5B add ecx, ebx
    if (c.eax >= c.ecx) goto loc_0078BC66;  // 0078BB5F jnb 0x0078BC66
    c.ecx = c.eax;  // 0078BB65 mov ecx, eax
    c.ecx = c.ecx >> 1u;  // 0078BB67 shr ecx, 0x01
    c.edi = 0x3FFFFFFFu;  // 0078BB69 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 0078BB6E sub edi, ecx
    if (c.edi < c.eax) {  // 0078BB72 jnb 0x0078BB78
        c.eax = 0u;  // 0078BB74 xor eax, eax
        goto loc_0078BB7A;  // 0078BB76 jmp 0x0078BB7A
    }
    c.eax = c.eax + c.ecx;  // 0078BB78 add eax, ecx
loc_0078BB7A:
    if (c.edx == 0) {  // 0078BB7C jnz 0x0078BB82
        c.ecx = 0u;  // 0078BB7E xor ecx, ecx
        goto loc_0078BB8A;  // 0078BB80 jmp 0x0078BB8A
    }
    c.ecx = R32(c.esi + 0x8u);  // 0078BB82 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0078BB85 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0078BB87 sar ecx, 0x02
loc_0078BB8A:
    c.ecx = c.ecx + c.ebx;  // 0078BB8A add ecx, ebx
    if (c.eax >= c.ecx) goto loc_0078BBA2;  // 0078BB8E jnb 0x0078BBA2
    if (c.edx == 0) {  // 0078BB92 jnz 0x0078BB98
        c.eax = 0u;  // 0078BB94 xor eax, eax
        goto loc_0078BBA0;  // 0078BB96 jmp 0x0078BBA0
    }
    c.eax = R32(c.esi + 0x8u);  // 0078BB98 mov eax, [esi+0x08]
    c.eax = c.eax - c.edx;  // 0078BB9B sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0078BB9D sar eax, 0x02
loc_0078BBA0:
    c.eax = c.eax + c.ebx;  // 0078BBA0 add eax, ebx
loc_0078BBA2:
    c.eax = c.eax << 2u;  // 0078BBA2 shl eax, 0x02
    Push(c, 0x4u);  // 0078BBA5 push 0x04
    Push(c, c.eax);  // 0078BBA7 push eax
    W32(c.ebp - 0x14u, c.eax);  // 0078BBA8 mov [ebp-0x14], eax
    CallAt(c, 0x002FB3D0, 0x0078BBB0);  // 0078BBAB call 0x002FB3D0
    c.edx = R32(c.ebp + 0x8u);  // 0078BBB0 mov edx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0x8u);  // 0078BBB3 mov ecx, [ebp+0x08]
    Push(c, c.edx);  // 0078BBB6 push edx
    c.edi = c.eax;  // 0078BBB7 mov edi, eax
    c.eax = R32(c.esi + 0x4u);  // 0078BBB9 mov eax, [esi+0x04]
    Push(c, c.esi);  // 0078BBBC push esi
    Push(c, c.edi);  // 0078BBBD push edi
    Push(c, c.ecx);  // 0078BBBE push ecx
    Push(c, c.eax);  // 0078BBBF push eax
    W32(c.ebp - 0x18u, c.edi);  // 0078BBC0 mov [ebp-0x18], edi
    W32(c.ebp - 0x4u, 0x0u);  // 0078BBC3 mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x0078ADB0, 0x0078BBCF);  // 0078BBCA call 0x0078ADB0
    c.edx = R32(c.ebp + 0x8u);  // 0078BBCF mov edx, [ebp+0x08]
    c.esp = c.esp + 0x1Cu;  // 0078BBD2 add esp, 0x1C
    Push(c, c.edx);  // 0078BBD5 push edx
    Push(c, c.esi);  // 0078BBD6 push esi
    c.ecx = c.ebp + 0x10u;  // 0078BBD7 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0078BBDA push ecx
    Push(c, c.ebx);  // 0078BBDB push ebx
    Push(c, c.eax);  // 0078BBDC push eax
    W32(c.ebp + 0xCu, c.eax);  // 0078BBDD mov [ebp+0x0C], eax
    CallAt(c, 0x0045D6E0, 0x0078BBE5);  // 0078BBE0 call 0x0045D6E0
    c.edx = R32(c.ebp + 0xCu);  // 0078BBE5 mov edx, [ebp+0x0C]
    c.ecx = R32(c.esi + 0x8u);  // 0078BBE8 mov ecx, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 0078BBEB add esp, 0x14
    c.eax = c.edx + c.ebx * 4;  // 0078BBEE lea eax, [edx+ebx*4]
    c.edx = R32(c.ebp + 0x8u);  // 0078BBF1 mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0078BBF4 push edx
    Push(c, c.esi);  // 0078BBF5 push esi
    Push(c, c.eax);  // 0078BBF6 push eax
    c.eax = R32(c.ebp + 0x8u);  // 0078BBF7 mov eax, [ebp+0x08]
    Push(c, c.ecx);  // 0078BBFA push ecx
    Push(c, c.eax);  // 0078BBFB push eax
    CallAt(c, 0x0078ADB0, 0x0078BC01);  // 0078BBFC call 0x0078ADB0
    c.ecx = R32(c.esi + 0x4u);  // 0078BC01 mov ecx, [esi+0x04]
    c.esp = c.esp + 0x14u;  // 0078BC04 add esp, 0x14
    ua = c.ecx;
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 0078BC09 mov dword ptr [ebp-0x04], 0xFFFFFFFF
    if (ua == 0) {  // 0078BC10 jnz 0x0078BC16
        c.eax = 0u;  // 0078BC12 xor eax, eax
        goto loc_0078BC1E;  // 0078BC14 jmp 0x0078BC1E
    }
    c.eax = R32(c.esi + 0x8u);  // 0078BC16 mov eax, [esi+0x08]
    c.eax = c.eax - c.ecx;  // 0078BC19 sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0078BC1B sar eax, 0x02
loc_0078BC1E:
    c.ebx = c.ebx + c.eax;  // 0078BC1E add ebx, eax
    if (c.ecx != 0) {  // 0078BC22 jz 0x0078BC2D
        Push(c, c.ecx);  // 0078BC24 push ecx
        CallAt(c, 0x002F5E10, 0x0078BC2A);  // 0078BC25 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0078BC2A add esp, 0x04
    }
    c.ecx = R32(c.ebp - 0x14u);  // 0078BC2D mov ecx, [ebp-0x14]
    c.ecx = c.ecx + c.edi;  // 0078BC30 add ecx, edi
    c.edx = c.edi + c.ebx * 4;  // 0078BC32 lea edx, [edi+ebx*4]
    W32(c.esi + 0xCu, c.ecx);  // 0078BC35 mov [esi+0x0C], ecx
    W32(c.esi + 0x8u, c.edx);  // 0078BC38 mov [esi+0x08], edx
    W32(c.esi + 0x4u, c.edi);  // 0078BC3B mov [esi+0x04], edi
    c.ecx = R32(c.ebp - 0xCu);  // 0078BC3E mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 0078BC41 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0078BC48 pop edi
    c.esi = Pop(c);  // 0078BC49 pop esi
    c.ebx = Pop(c);  // 0078BC4A pop ebx
    c.esp = c.ebp;  // 0078BC4B mov esp, ebp
    c.ebp = Pop(c);  // 0078BC4D pop ebp
    return Ret(c, 0xC);  // 0078BC4E ret 0x0C
loc_0078BC66:
    c.eax = R32(c.esi + 0x8u);  // 0078BC66 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 0078BC69 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 0078BC6C mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 0078BC6E sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0078BC70 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 0078BC75 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 0078BC7C mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 0078BC7F mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0078BC82 push edx
    W32(c.ebp + 0xCu, c.eax);  // 0078BC83 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 0078BC86 push esi
    if (ua < ub) {  // 0078BC87 jnb 0x0078BCE6
        c.ecx = c.ecx + c.edi;  // 0078BC89 add ecx, edi
        Push(c, c.ecx);  // 0078BC8B push ecx
        Push(c, c.eax);  // 0078BC8C push eax
        Push(c, c.edi);  // 0078BC8D push edi
        CallAt(c, 0x0078ADB0, 0x0078BC93);  // 0078BC8E call 0x0078ADB0
        c.eax = R32(c.esi + 0x8u);  // 0078BC93 mov eax, [esi+0x08]
        c.edx = c.eax;  // 0078BC96 mov edx, eax
        c.esp = c.esp + 0x14u;  // 0078BC98 add esp, 0x14
        c.edx = c.edx - c.edi;  // 0078BC9B sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 0078BC9D lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 0078BCA0 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 0078BCA1 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 0078BCA4 sub ebx, edx
        Push(c, c.ebx);  // 0078BCA6 push ebx
        Push(c, c.eax);  // 0078BCA7 push eax
        c.ecx = c.esi;  // 0078BCA8 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 0078BCAA mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x0045E5D0, 0x0078BCB6);  // 0078BCB1 call 0x0045E5D0
        c.ebx = R32(c.esi + 0x8u);  // 0078BCB6 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 0078BCB9 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 0078BCBC add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 0078BCBE mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 0078BCC1 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 0078BCC4 mov esi, ebx
        Push(c, c.ecx);  // 0078BCC6 push ecx
        c.esi = c.esi - c.eax;  // 0078BCC7 sub esi, eax
        Push(c, c.esi);  // 0078BCC9 push esi
        Push(c, c.edi);  // 0078BCCA push edi
        CallAt(c, 0x0078A400, 0x0078BCD0);  // 0078BCCB call 0x0078A400
        c.esp = c.esp + 0xCu;  // 0078BCD0 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 0078BCD3 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 0078BCD6 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0078BCDD pop edi
        c.esi = Pop(c);  // 0078BCDE pop esi
        c.ebx = Pop(c);  // 0078BCDF pop ebx
        c.esp = c.ebp;  // 0078BCE0 mov esp, ebp
        c.ebp = Pop(c);  // 0078BCE2 pop ebp
        return Ret(c, 0xC);  // 0078BCE3 ret 0x0C
    }
    Push(c, c.eax);  // 0078BCE6 push eax
    c.ebx = c.eax;  // 0078BCE7 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 0078BCE9 sub ebx, ecx
    Push(c, c.eax);  // 0078BCEB push eax
    Push(c, c.ebx);  // 0078BCEC push ebx
    CallAt(c, 0x0078ADB0, 0x0078BCF2);  // 0078BCED call 0x0078ADB0
    W32(c.esi + 0x8u, c.eax);  // 0078BCF2 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 0078BCF5 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 0078BCF8 push eax
    Push(c, c.ebx);  // 0078BCF9 push ebx
    Push(c, c.edi);  // 0078BCFA push edi
    CallAt(c, 0x0078ABC0, 0x0078BD00);  // 0078BCFB call 0x0078ABC0
    c.edx = R32(c.ebp + 0x8u);  // 0078BD00 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 0078BD03 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0078BD06 push ecx
    c.edx = c.edx + c.edi;  // 0078BD07 add edx, edi
    Push(c, c.edx);  // 0078BD09 push edx
    Push(c, c.edi);  // 0078BD0A push edi
    CallAt(c, 0x0078A400, 0x0078BD10);  // 0078BD0B call 0x0078A400
    c.esp = c.esp + 0x2Cu;  // 0078BD10 add esp, 0x2C
loc_0078BD13:
    c.ecx = R32(c.ebp - 0xCu);  // 0078BD13 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0078BD16 pop edi
    c.esi = Pop(c);  // 0078BD17 pop esi
    W32(c.fs_base, c.ecx);  // 0078BD18 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0078BD1F pop ebx
    c.esp = c.ebp;  // 0078BD20 mov esp, ebp
    c.ebp = Pop(c);  // 0078BD22 pop ebp
    return Ret(c, 0xC);  // 0078BD23 ret 0x0C
}

// std_vector_InsertN4_Catch_BUCHHOLZ (0078BC51): a catch block of std_vector_InsertN4_PROLOGUE: the new block freed (Scr_Free) (the same code as std_vector_InsertN4_Catch, 0x0045EE31, of PROLOGUE)
void std_vector_InsertN4_Catch_BUCHHOLZ(X86Context& c) {
    c.eax = R32(c.ebp - 0x18u);  // 0078BC51 mov eax, [ebp-0x18]
    Push(c, c.eax);  // 0078BC54 push eax
    CallAt(c, 0x002F5E10, 0x0078BC5A);  // 0078BC55 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0078BC5A add esp, 0x04
    return Jump(c, 0x0078BC5D);  // 0078BC5A runs on into 0078BC5D
}

// std_vector_InsertN4_BUCHHOLZ_InPlace (0078BC5D): the part of std_vector_InsertN4_PROLOGUE that inserts within the capacity: the tail moved (std_copy_backward_u32, std_uninitialized_copy_u32) and the gap filled (std_fill_u32, BroLvl_prologue_UninitFillN); ret 0xC (the same code as std_vector_InsertN4_PROLOGUE_InPlace, 0x0045EE3D, of PROLOGUE)
void std_vector_InsertN4_BUCHHOLZ_InPlace(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 0078BC5D push 0x00
    Push(c, 0x0u);  // 0078BC5F push 0x00
    CallAt(c, 0x001F2302, 0x0078BC66);  // 0078BC61 call 0x001F2302
    c.eax = R32(c.esi + 0x8u);  // 0078BC66 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 0078BC69 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 0078BC6C mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 0078BC6E sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0078BC70 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 0078BC75 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 0078BC7C mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 0078BC7F mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0078BC82 push edx
    W32(c.ebp + 0xCu, c.eax);  // 0078BC83 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 0078BC86 push esi
    if (ua < ub) {  // 0078BC87 jnb 0x0078BCE6
        c.ecx = c.ecx + c.edi;  // 0078BC89 add ecx, edi
        Push(c, c.ecx);  // 0078BC8B push ecx
        Push(c, c.eax);  // 0078BC8C push eax
        Push(c, c.edi);  // 0078BC8D push edi
        CallAt(c, 0x0078ADB0, 0x0078BC93);  // 0078BC8E call 0x0078ADB0
        c.eax = R32(c.esi + 0x8u);  // 0078BC93 mov eax, [esi+0x08]
        c.edx = c.eax;  // 0078BC96 mov edx, eax
        c.esp = c.esp + 0x14u;  // 0078BC98 add esp, 0x14
        c.edx = c.edx - c.edi;  // 0078BC9B sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 0078BC9D lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 0078BCA0 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 0078BCA1 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 0078BCA4 sub ebx, edx
        Push(c, c.ebx);  // 0078BCA6 push ebx
        Push(c, c.eax);  // 0078BCA7 push eax
        c.ecx = c.esi;  // 0078BCA8 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 0078BCAA mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x0045E5D0, 0x0078BCB6);  // 0078BCB1 call 0x0045E5D0
        c.ebx = R32(c.esi + 0x8u);  // 0078BCB6 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 0078BCB9 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 0078BCBC add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 0078BCBE mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 0078BCC1 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 0078BCC4 mov esi, ebx
        Push(c, c.ecx);  // 0078BCC6 push ecx
        c.esi = c.esi - c.eax;  // 0078BCC7 sub esi, eax
        Push(c, c.esi);  // 0078BCC9 push esi
        Push(c, c.edi);  // 0078BCCA push edi
        CallAt(c, 0x0078A400, 0x0078BCD0);  // 0078BCCB call 0x0078A400
        c.esp = c.esp + 0xCu;  // 0078BCD0 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 0078BCD3 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 0078BCD6 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0078BCDD pop edi
        c.esi = Pop(c);  // 0078BCDE pop esi
        c.ebx = Pop(c);  // 0078BCDF pop ebx
        c.esp = c.ebp;  // 0078BCE0 mov esp, ebp
        c.ebp = Pop(c);  // 0078BCE2 pop ebp
        return Ret(c, 0xC);  // 0078BCE3 ret 0x0C
    }
    Push(c, c.eax);  // 0078BCE6 push eax
    c.ebx = c.eax;  // 0078BCE7 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 0078BCE9 sub ebx, ecx
    Push(c, c.eax);  // 0078BCEB push eax
    Push(c, c.ebx);  // 0078BCEC push ebx
    CallAt(c, 0x0078ADB0, 0x0078BCF2);  // 0078BCED call 0x0078ADB0
    W32(c.esi + 0x8u, c.eax);  // 0078BCF2 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 0078BCF5 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 0078BCF8 push eax
    Push(c, c.ebx);  // 0078BCF9 push ebx
    Push(c, c.edi);  // 0078BCFA push edi
    CallAt(c, 0x0078ABC0, 0x0078BD00);  // 0078BCFB call 0x0078ABC0
    c.edx = R32(c.ebp + 0x8u);  // 0078BD00 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 0078BD03 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0078BD06 push ecx
    c.edx = c.edx + c.edi;  // 0078BD07 add edx, edi
    Push(c, c.edx);  // 0078BD09 push edx
    Push(c, c.edi);  // 0078BD0A push edi
    CallAt(c, 0x0078A400, 0x0078BD10);  // 0078BD0B call 0x0078A400
    c.esp = c.esp + 0x2Cu;  // 0078BD10 add esp, 0x2C
    c.ecx = R32(c.ebp - 0xCu);  // 0078BD13 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0078BD16 pop edi
    c.esi = Pop(c);  // 0078BD17 pop esi
    W32(c.fs_base, c.ecx);  // 0078BD18 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0078BD1F pop ebx
    c.esp = c.ebp;  // 0078BD20 mov esp, ebp
    c.ebp = Pop(c);  // 0078BD22 pop ebp
    return Ret(c, 0xC);  // 0078BD23 ret 0x0C
}

// std_vector_InsertN4_BUCHHOLZ_78C150 (0078C150): (ecx vector of words, where, n, value*; ret 0xC) n copies of the value inserted at where, the block regrown when needed (std_vector_Xlen_PROLOGUE past the maximum) (the same code as std_vector_InsertN4_PROLOGUE, 0x0045ECC0, of PROLOGUE)
void std_vector_InsertN4_BUCHHOLZ_78C150(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0078C150 push ebp
    c.ebp = c.esp;  // 0078C151 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0078C153 push 0xFFFFFFFF
    Push(c, 0x3697E0u);  // 0078C155 push 0x3697E0
    c.eax = R32(c.fs_base);  // 0078C15A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078C160 push eax
    W32(c.fs_base, c.esp);  // 0078C161 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0078C168 sub esp, 0x0C
    c.eax = R32(c.ebp + 0x10u);  // 0078C16B mov eax, [ebp+0x10]
    Push(c, c.ebx);  // 0078C16E push ebx
    Push(c, c.esi);  // 0078C16F push esi
    c.esi = c.ecx;  // 0078C170 mov esi, ecx
    c.edx = R32(c.esi + 0x4u);  // 0078C172 mov edx, [esi+0x04]
    ua = c.edx;
    c.ecx = R32(c.eax);  // 0078C177 mov ecx, [eax]
    Push(c, c.edi);  // 0078C179 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0078C17A mov [ebp-0x10], esp
    W32(c.ebp + 0x10u, c.ecx);  // 0078C17D mov [ebp+0x10], ecx
    if (ua == 0) {  // 0078C180 jnz 0x0078C186
        c.eax = 0u;  // 0078C182 xor eax, eax
        goto loc_0078C18E;  // 0078C184 jmp 0x0078C18E
    }
    c.eax = R32(c.esi + 0xCu);  // 0078C186 mov eax, [esi+0x0C]
    c.eax = c.eax - c.edx;  // 0078C189 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0078C18B sar eax, 0x02
loc_0078C18E:
    c.ebx = R32(c.ebp + 0xCu);  // 0078C18E mov ebx, [ebp+0x0C]
    if (c.ebx == 0) goto loc_0078C383;  // 0078C193 jz 0x0078C383
    if (c.edx == 0) {  // 0078C19B jnz 0x0078C1A1
        c.ecx = 0u;  // 0078C19D xor ecx, ecx
        goto loc_0078C1A9;  // 0078C19F jmp 0x0078C1A9
    }
    c.ecx = R32(c.esi + 0x8u);  // 0078C1A1 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0078C1A4 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0078C1A6 sar ecx, 0x02
loc_0078C1A9:
    c.edi = 0x3FFFFFFFu;  // 0078C1A9 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 0078C1AE sub edi, ecx
    if (c.edi < c.ebx) {  // 0078C1B2 jnb 0x0078C1BB
        c.ecx = c.esi;  // 0078C1B4 mov ecx, esi
        CallAt(c, 0x0078B910, 0x0078C1BB);  // 0078C1B6 call 0x0078B910
    }
    if (c.edx == 0) {  // 0078C1BD jnz 0x0078C1C3
        c.ecx = 0u;  // 0078C1BF xor ecx, ecx
        goto loc_0078C1CB;  // 0078C1C1 jmp 0x0078C1CB
    }
    c.ecx = R32(c.esi + 0x8u);  // 0078C1C3 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0078C1C6 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0078C1C8 sar ecx, 0x02
loc_0078C1CB:
    c.ecx = c.ecx + c.ebx;  // 0078C1CB add ecx, ebx
    if (c.eax >= c.ecx) goto loc_0078C2D6;  // 0078C1CF jnb 0x0078C2D6
    c.ecx = c.eax;  // 0078C1D5 mov ecx, eax
    c.ecx = c.ecx >> 1u;  // 0078C1D7 shr ecx, 0x01
    c.edi = 0x3FFFFFFFu;  // 0078C1D9 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 0078C1DE sub edi, ecx
    if (c.edi < c.eax) {  // 0078C1E2 jnb 0x0078C1E8
        c.eax = 0u;  // 0078C1E4 xor eax, eax
        goto loc_0078C1EA;  // 0078C1E6 jmp 0x0078C1EA
    }
    c.eax = c.eax + c.ecx;  // 0078C1E8 add eax, ecx
loc_0078C1EA:
    if (c.edx == 0) {  // 0078C1EC jnz 0x0078C1F2
        c.ecx = 0u;  // 0078C1EE xor ecx, ecx
        goto loc_0078C1FA;  // 0078C1F0 jmp 0x0078C1FA
    }
    c.ecx = R32(c.esi + 0x8u);  // 0078C1F2 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0078C1F5 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0078C1F7 sar ecx, 0x02
loc_0078C1FA:
    c.ecx = c.ecx + c.ebx;  // 0078C1FA add ecx, ebx
    if (c.eax >= c.ecx) goto loc_0078C212;  // 0078C1FE jnb 0x0078C212
    if (c.edx == 0) {  // 0078C202 jnz 0x0078C208
        c.eax = 0u;  // 0078C204 xor eax, eax
        goto loc_0078C210;  // 0078C206 jmp 0x0078C210
    }
    c.eax = R32(c.esi + 0x8u);  // 0078C208 mov eax, [esi+0x08]
    c.eax = c.eax - c.edx;  // 0078C20B sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0078C20D sar eax, 0x02
loc_0078C210:
    c.eax = c.eax + c.ebx;  // 0078C210 add eax, ebx
loc_0078C212:
    c.eax = c.eax << 2u;  // 0078C212 shl eax, 0x02
    Push(c, 0x4u);  // 0078C215 push 0x04
    Push(c, c.eax);  // 0078C217 push eax
    W32(c.ebp - 0x14u, c.eax);  // 0078C218 mov [ebp-0x14], eax
    CallAt(c, 0x002FB3D0, 0x0078C220);  // 0078C21B call 0x002FB3D0
    c.edx = R32(c.ebp + 0x8u);  // 0078C220 mov edx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0x8u);  // 0078C223 mov ecx, [ebp+0x08]
    Push(c, c.edx);  // 0078C226 push edx
    c.edi = c.eax;  // 0078C227 mov edi, eax
    c.eax = R32(c.esi + 0x4u);  // 0078C229 mov eax, [esi+0x04]
    Push(c, c.esi);  // 0078C22C push esi
    Push(c, c.edi);  // 0078C22D push edi
    Push(c, c.ecx);  // 0078C22E push ecx
    Push(c, c.eax);  // 0078C22F push eax
    W32(c.ebp - 0x18u, c.edi);  // 0078C230 mov [ebp-0x18], edi
    W32(c.ebp - 0x4u, 0x0u);  // 0078C233 mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x0078ADB0, 0x0078C23F);  // 0078C23A call 0x0078ADB0
    c.edx = R32(c.ebp + 0x8u);  // 0078C23F mov edx, [ebp+0x08]
    c.esp = c.esp + 0x1Cu;  // 0078C242 add esp, 0x1C
    Push(c, c.edx);  // 0078C245 push edx
    Push(c, c.esi);  // 0078C246 push esi
    c.ecx = c.ebp + 0x10u;  // 0078C247 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0078C24A push ecx
    Push(c, c.ebx);  // 0078C24B push ebx
    Push(c, c.eax);  // 0078C24C push eax
    W32(c.ebp + 0xCu, c.eax);  // 0078C24D mov [ebp+0x0C], eax
    CallAt(c, 0x0078B130, 0x0078C255);  // 0078C250 call 0x0078B130
    c.edx = R32(c.ebp + 0xCu);  // 0078C255 mov edx, [ebp+0x0C]
    c.ecx = R32(c.esi + 0x8u);  // 0078C258 mov ecx, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 0078C25B add esp, 0x14
    c.eax = c.edx + c.ebx * 4;  // 0078C25E lea eax, [edx+ebx*4]
    c.edx = R32(c.ebp + 0x8u);  // 0078C261 mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0078C264 push edx
    Push(c, c.esi);  // 0078C265 push esi
    Push(c, c.eax);  // 0078C266 push eax
    c.eax = R32(c.ebp + 0x8u);  // 0078C267 mov eax, [ebp+0x08]
    Push(c, c.ecx);  // 0078C26A push ecx
    Push(c, c.eax);  // 0078C26B push eax
    CallAt(c, 0x0078ADB0, 0x0078C271);  // 0078C26C call 0x0078ADB0
    c.ecx = R32(c.esi + 0x4u);  // 0078C271 mov ecx, [esi+0x04]
    c.esp = c.esp + 0x14u;  // 0078C274 add esp, 0x14
    ua = c.ecx;
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 0078C279 mov dword ptr [ebp-0x04], 0xFFFFFFFF
    if (ua == 0) {  // 0078C280 jnz 0x0078C286
        c.eax = 0u;  // 0078C282 xor eax, eax
        goto loc_0078C28E;  // 0078C284 jmp 0x0078C28E
    }
    c.eax = R32(c.esi + 0x8u);  // 0078C286 mov eax, [esi+0x08]
    c.eax = c.eax - c.ecx;  // 0078C289 sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0078C28B sar eax, 0x02
loc_0078C28E:
    c.ebx = c.ebx + c.eax;  // 0078C28E add ebx, eax
    if (c.ecx != 0) {  // 0078C292 jz 0x0078C29D
        Push(c, c.ecx);  // 0078C294 push ecx
        CallAt(c, 0x002F5E10, 0x0078C29A);  // 0078C295 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0078C29A add esp, 0x04
    }
    c.ecx = R32(c.ebp - 0x14u);  // 0078C29D mov ecx, [ebp-0x14]
    c.ecx = c.ecx + c.edi;  // 0078C2A0 add ecx, edi
    c.edx = c.edi + c.ebx * 4;  // 0078C2A2 lea edx, [edi+ebx*4]
    W32(c.esi + 0xCu, c.ecx);  // 0078C2A5 mov [esi+0x0C], ecx
    W32(c.esi + 0x8u, c.edx);  // 0078C2A8 mov [esi+0x08], edx
    W32(c.esi + 0x4u, c.edi);  // 0078C2AB mov [esi+0x04], edi
    c.ecx = R32(c.ebp - 0xCu);  // 0078C2AE mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 0078C2B1 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0078C2B8 pop edi
    c.esi = Pop(c);  // 0078C2B9 pop esi
    c.ebx = Pop(c);  // 0078C2BA pop ebx
    c.esp = c.ebp;  // 0078C2BB mov esp, ebp
    c.ebp = Pop(c);  // 0078C2BD pop ebp
    return Ret(c, 0xC);  // 0078C2BE ret 0x0C
loc_0078C2D6:
    c.eax = R32(c.esi + 0x8u);  // 0078C2D6 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 0078C2D9 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 0078C2DC mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 0078C2DE sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0078C2E0 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 0078C2E5 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 0078C2EC mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 0078C2EF mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0078C2F2 push edx
    W32(c.ebp + 0xCu, c.eax);  // 0078C2F3 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 0078C2F6 push esi
    if (ua < ub) {  // 0078C2F7 jnb 0x0078C356
        c.ecx = c.ecx + c.edi;  // 0078C2F9 add ecx, edi
        Push(c, c.ecx);  // 0078C2FB push ecx
        Push(c, c.eax);  // 0078C2FC push eax
        Push(c, c.edi);  // 0078C2FD push edi
        CallAt(c, 0x0078ADB0, 0x0078C303);  // 0078C2FE call 0x0078ADB0
        c.eax = R32(c.esi + 0x8u);  // 0078C303 mov eax, [esi+0x08]
        c.edx = c.eax;  // 0078C306 mov edx, eax
        c.esp = c.esp + 0x14u;  // 0078C308 add esp, 0x14
        c.edx = c.edx - c.edi;  // 0078C30B sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 0078C30D lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 0078C310 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 0078C311 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 0078C314 sub ebx, edx
        Push(c, c.ebx);  // 0078C316 push ebx
        Push(c, c.eax);  // 0078C317 push eax
        c.ecx = c.esi;  // 0078C318 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 0078C31A mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x0078B6A0, 0x0078C326);  // 0078C321 call 0x0078B6A0
        c.ebx = R32(c.esi + 0x8u);  // 0078C326 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 0078C329 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 0078C32C add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 0078C32E mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 0078C331 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 0078C334 mov esi, ebx
        Push(c, c.ecx);  // 0078C336 push ecx
        c.esi = c.esi - c.eax;  // 0078C337 sub esi, eax
        Push(c, c.esi);  // 0078C339 push esi
        Push(c, c.edi);  // 0078C33A push edi
        CallAt(c, 0x0078A400, 0x0078C340);  // 0078C33B call 0x0078A400
        c.esp = c.esp + 0xCu;  // 0078C340 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 0078C343 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 0078C346 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0078C34D pop edi
        c.esi = Pop(c);  // 0078C34E pop esi
        c.ebx = Pop(c);  // 0078C34F pop ebx
        c.esp = c.ebp;  // 0078C350 mov esp, ebp
        c.ebp = Pop(c);  // 0078C352 pop ebp
        return Ret(c, 0xC);  // 0078C353 ret 0x0C
    }
    Push(c, c.eax);  // 0078C356 push eax
    c.ebx = c.eax;  // 0078C357 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 0078C359 sub ebx, ecx
    Push(c, c.eax);  // 0078C35B push eax
    Push(c, c.ebx);  // 0078C35C push ebx
    CallAt(c, 0x0078ADB0, 0x0078C362);  // 0078C35D call 0x0078ADB0
    W32(c.esi + 0x8u, c.eax);  // 0078C362 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 0078C365 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 0078C368 push eax
    Push(c, c.ebx);  // 0078C369 push ebx
    Push(c, c.edi);  // 0078C36A push edi
    CallAt(c, 0x0078ABC0, 0x0078C370);  // 0078C36B call 0x0078ABC0
    c.edx = R32(c.ebp + 0x8u);  // 0078C370 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 0078C373 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0078C376 push ecx
    c.edx = c.edx + c.edi;  // 0078C377 add edx, edi
    Push(c, c.edx);  // 0078C379 push edx
    Push(c, c.edi);  // 0078C37A push edi
    CallAt(c, 0x0078A400, 0x0078C380);  // 0078C37B call 0x0078A400
    c.esp = c.esp + 0x2Cu;  // 0078C380 add esp, 0x2C
loc_0078C383:
    c.ecx = R32(c.ebp - 0xCu);  // 0078C383 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0078C386 pop edi
    c.esi = Pop(c);  // 0078C387 pop esi
    W32(c.fs_base, c.ecx);  // 0078C388 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0078C38F pop ebx
    c.esp = c.ebp;  // 0078C390 mov esp, ebp
    c.ebp = Pop(c);  // 0078C392 pop ebp
    return Ret(c, 0xC);  // 0078C393 ret 0x0C
}

// std_vector_InsertN4_Catch_BUCHHOLZ_78C2C1 (0078C2C1): a catch block of std_vector_InsertN4_PROLOGUE: the new block freed (Scr_Free) (the same code as std_vector_InsertN4_Catch, 0x0045EE31, of PROLOGUE)
void std_vector_InsertN4_Catch_BUCHHOLZ_78C2C1(X86Context& c) {
    c.eax = R32(c.ebp - 0x18u);  // 0078C2C1 mov eax, [ebp-0x18]
    Push(c, c.eax);  // 0078C2C4 push eax
    CallAt(c, 0x002F5E10, 0x0078C2CA);  // 0078C2C5 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0078C2CA add esp, 0x04
    return Jump(c, 0x0078C2CD);  // 0078C2CA runs on into 0078C2CD
}

// std_vector_InsertN4_BUCHHOLZ_InPlace_78C2CD (0078C2CD): the part of std_vector_InsertN4_PROLOGUE that inserts within the capacity: the tail moved (std_copy_backward_u32, std_uninitialized_copy_u32) and the gap filled (std_fill_u32, BroLvl_prologue_UninitFillN); ret 0xC (the same code as std_vector_InsertN4_PROLOGUE_InPlace, 0x0045EE3D, of PROLOGUE)
void std_vector_InsertN4_BUCHHOLZ_InPlace_78C2CD(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 0078C2CD push 0x00
    Push(c, 0x0u);  // 0078C2CF push 0x00
    CallAt(c, 0x001F2302, 0x0078C2D6);  // 0078C2D1 call 0x001F2302
    c.eax = R32(c.esi + 0x8u);  // 0078C2D6 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 0078C2D9 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 0078C2DC mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 0078C2DE sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0078C2E0 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 0078C2E5 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 0078C2EC mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 0078C2EF mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0078C2F2 push edx
    W32(c.ebp + 0xCu, c.eax);  // 0078C2F3 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 0078C2F6 push esi
    if (ua < ub) {  // 0078C2F7 jnb 0x0078C356
        c.ecx = c.ecx + c.edi;  // 0078C2F9 add ecx, edi
        Push(c, c.ecx);  // 0078C2FB push ecx
        Push(c, c.eax);  // 0078C2FC push eax
        Push(c, c.edi);  // 0078C2FD push edi
        CallAt(c, 0x0078ADB0, 0x0078C303);  // 0078C2FE call 0x0078ADB0
        c.eax = R32(c.esi + 0x8u);  // 0078C303 mov eax, [esi+0x08]
        c.edx = c.eax;  // 0078C306 mov edx, eax
        c.esp = c.esp + 0x14u;  // 0078C308 add esp, 0x14
        c.edx = c.edx - c.edi;  // 0078C30B sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 0078C30D lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 0078C310 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 0078C311 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 0078C314 sub ebx, edx
        Push(c, c.ebx);  // 0078C316 push ebx
        Push(c, c.eax);  // 0078C317 push eax
        c.ecx = c.esi;  // 0078C318 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 0078C31A mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x0078B6A0, 0x0078C326);  // 0078C321 call 0x0078B6A0
        c.ebx = R32(c.esi + 0x8u);  // 0078C326 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 0078C329 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 0078C32C add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 0078C32E mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 0078C331 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 0078C334 mov esi, ebx
        Push(c, c.ecx);  // 0078C336 push ecx
        c.esi = c.esi - c.eax;  // 0078C337 sub esi, eax
        Push(c, c.esi);  // 0078C339 push esi
        Push(c, c.edi);  // 0078C33A push edi
        CallAt(c, 0x0078A400, 0x0078C340);  // 0078C33B call 0x0078A400
        c.esp = c.esp + 0xCu;  // 0078C340 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 0078C343 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 0078C346 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0078C34D pop edi
        c.esi = Pop(c);  // 0078C34E pop esi
        c.ebx = Pop(c);  // 0078C34F pop ebx
        c.esp = c.ebp;  // 0078C350 mov esp, ebp
        c.ebp = Pop(c);  // 0078C352 pop ebp
        return Ret(c, 0xC);  // 0078C353 ret 0x0C
    }
    Push(c, c.eax);  // 0078C356 push eax
    c.ebx = c.eax;  // 0078C357 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 0078C359 sub ebx, ecx
    Push(c, c.eax);  // 0078C35B push eax
    Push(c, c.ebx);  // 0078C35C push ebx
    CallAt(c, 0x0078ADB0, 0x0078C362);  // 0078C35D call 0x0078ADB0
    W32(c.esi + 0x8u, c.eax);  // 0078C362 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 0078C365 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 0078C368 push eax
    Push(c, c.ebx);  // 0078C369 push ebx
    Push(c, c.edi);  // 0078C36A push edi
    CallAt(c, 0x0078ABC0, 0x0078C370);  // 0078C36B call 0x0078ABC0
    c.edx = R32(c.ebp + 0x8u);  // 0078C370 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 0078C373 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0078C376 push ecx
    c.edx = c.edx + c.edi;  // 0078C377 add edx, edi
    Push(c, c.edx);  // 0078C379 push edx
    Push(c, c.edi);  // 0078C37A push edi
    CallAt(c, 0x0078A400, 0x0078C380);  // 0078C37B call 0x0078A400
    c.esp = c.esp + 0x2Cu;  // 0078C380 add esp, 0x2C
    c.ecx = R32(c.ebp - 0xCu);  // 0078C383 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0078C386 pop edi
    c.esi = Pop(c);  // 0078C387 pop esi
    W32(c.fs_base, c.ecx);  // 0078C388 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0078C38F pop ebx
    c.esp = c.ebp;  // 0078C390 mov esp, ebp
    c.ebp = Pop(c);  // 0078C392 pop ebp
    return Ret(c, 0xC);  // 0078C393 ret 0x0C
}

// std_vector_ConstructN4_Catch_BUCHHOLZ (0078C409): a catch block of std_vector_ConstructN4_PROLOGUE: the vector cleared (BroLvl_prologue_DynArray_Clear) and the exception thrown on (the same code as std_vector_ConstructN4_Catch, 0x0045F329, of PROLOGUE)
void std_vector_ConstructN4_Catch_BUCHHOLZ(X86Context& c) {
    c.ecx = R32(c.ebp - 0x14u);  // 0078C409 mov ecx, [ebp-0x14]
    CallAt(c, 0x0078B8E0, 0x0078C411);  // 0078C40C call 0x0078B8E0
    Push(c, 0x0u);  // 0078C411 push 0x00
    Push(c, 0x0u);  // 0078C413 push 0x00
    CallAt(c, 0x001F2302, 0x0078C41A);  // 0078C415 call 0x001F2302
    x86_trap(c, 0x78C41A, "int3");  // 0078C41A int3
}

// std_vector_ConstructN4_Catch_BUCHHOLZ_78C489 (0078C489): a catch block of std_vector_ConstructN4_PROLOGUE: the vector cleared (BroLvl_prologue_DynArray_Clear) and the exception thrown on (the same code as std_vector_ConstructN4_Catch, 0x0045F329, of PROLOGUE)
void std_vector_ConstructN4_Catch_BUCHHOLZ_78C489(X86Context& c) {
    c.ecx = R32(c.ebp - 0x14u);  // 0078C489 mov ecx, [ebp-0x14]
    CallAt(c, 0x0045E780, 0x0078C491);  // 0078C48C call 0x0045E780
    Push(c, 0x0u);  // 0078C491 push 0x00
    Push(c, 0x0u);  // 0078C493 push 0x00
    CallAt(c, 0x001F2302, 0x0078C49A);  // 0078C495 call 0x001F2302
    x86_trap(c, 0x78C49A, "int3");  // 0078C49A int3
}

// std_list_InsertRange_BUCHHOLZ_78C4D0 (0078C4D0): (ecx list, where, first, last, ?; ret 0x10) each node from first up to last: a new node holding its value (+8) linked before where (BroLvl_prologue_NewPairNode), the size raised (std_list_IncSize_PROLOGUE) and the links fixed, in an SEH try frame (the same code as std_list_InsertRange_PROLOGUE_45F490, 0x0045F490, of PROLOGUE)
void std_list_InsertRange_BUCHHOLZ_78C4D0(X86Context& c) {
    Push(c, c.ebp);  // 0078C4D0 push ebp
    c.ebp = c.esp;  // 0078C4D1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0078C4D3 push 0xFFFFFFFF
    Push(c, 0x369860u);  // 0078C4D5 push 0x369860
    c.eax = R32(c.fs_base);  // 0078C4DA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078C4E0 push eax
    W32(c.fs_base, c.esp);  // 0078C4E1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0078C4E8 sub esp, 0x0C
    Push(c, c.ebx);  // 0078C4EB push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0078C4EC mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0078C4EF push esi
    c.esi = R32(c.ebp + 0xCu);  // 0078C4F0 mov esi, [ebp+0x0C]
    Push(c, c.edi);  // 0078C4F3 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0078C4F4 mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.ecx);  // 0078C4F7 mov [ebp-0x14], ecx
    W32(c.ebp - 0x18u, c.esi);  // 0078C4FA mov [ebp-0x18], esi
    W32(c.ebp - 0x4u, 0x0u);  // 0078C4FD mov dword ptr [ebp-0x04], 0x00
loc_0078C504:
    if (c.esi != R32(c.ebp + 0x10u)) {  // 0078C507 jz 0x0078C563
        c.ecx = R32(c.ebp - 0x14u);  // 0078C509 mov ecx, [ebp-0x14]
        c.eax = c.esi + 0x8u;  // 0078C50C lea eax, [esi+0x08]
        Push(c, c.eax);  // 0078C50F push eax
        c.eax = R32(c.ebx + 0x4u);  // 0078C510 mov eax, [ebx+0x04]
        Push(c, c.eax);  // 0078C513 push eax
        Push(c, c.ebx);  // 0078C514 push ebx
        CallAt(c, 0x0078AEC0, 0x0078C51A);  // 0078C515 call 0x0078AEC0
        c.ecx = R32(c.ebp - 0x14u);  // 0078C51A mov ecx, [ebp-0x14]
        Push(c, 0x1u);  // 0078C51D push 0x01
        c.edi = c.eax;  // 0078C51F mov edi, eax
        CallAt(c, 0x0078BD30, 0x0078C526);  // 0078C521 call 0x0078BD30
        W32(c.ebx + 0x4u, c.edi);  // 0078C526 mov [ebx+0x04], edi
        c.ecx = R32(c.edi + 0x4u);  // 0078C529 mov ecx, [edi+0x04]
        W32(c.ecx, c.edi);  // 0078C52C mov [ecx], edi
        c.esi = R32(c.esi);  // 0078C52E mov esi, [esi]
        W32(c.ebp + 0xCu, c.esi);  // 0078C530 mov [ebp+0x0C], esi
        goto loc_0078C504;  // 0078C533 jmp 0x0078C504
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0078C563 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0078C566 pop edi
    c.esi = Pop(c);  // 0078C567 pop esi
    W32(c.fs_base, c.ecx);  // 0078C568 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0078C56F pop ebx
    c.esp = c.ebp;  // 0078C570 mov esp, ebp
    c.ebp = Pop(c);  // 0078C572 pop ebp
    return Ret(c, 0x10);  // 0078C573 ret 0x10
}

// std_list_InsertRange_Catch_BUCHHOLZ (0078C535): a catch block of std_list_InsertRange_PROLOGUE: the nodes inserted so far erased (BroLvl_prologue_StringList_Erase) and the exception thrown on; ret 0x10 (the same code as std_list_InsertRange_Catch, 0x0045F445, of PROLOGUE)
void std_list_InsertRange_Catch_BUCHHOLZ(X86Context& c) {
    c.esi = R32(c.ebp - 0x18u);  // 0078C535 mov esi, [ebp-0x18]
    c.edi = R32(c.ebp + 0xCu);  // 0078C538 mov edi, [ebp+0x0C]
    if (c.esi == c.edi) goto loc_0078C55A;  // 0078C53D jz 0x0078C55A
    c.ebx = R32(c.ebp - 0x14u);  // 0078C53F mov ebx, [ebp-0x14]
loc_0078C542:
    c.edx = R32(c.ebp + 0x8u);  // 0078C542 mov edx, [ebp+0x08]
    c.eax = R32(c.edx + 0x4u);  // 0078C545 mov eax, [edx+0x04]
    Push(c, c.eax);  // 0078C548 push eax
    c.eax = c.ebp + 0xCu;  // 0078C549 lea eax, [ebp+0x0C]
    Push(c, c.eax);  // 0078C54C push eax
    c.ecx = c.ebx;  // 0078C54D mov ecx, ebx
    CallAt(c, 0x0078AEF0, 0x0078C554);  // 0078C54F call 0x0078AEF0
    c.esi = R32(c.esi);  // 0078C554 mov esi, [esi]
    if (c.esi != c.edi) goto loc_0078C542;  // 0078C558 jnz 0x0078C542
loc_0078C55A:
    Push(c, 0x0u);  // 0078C55A push 0x00
    Push(c, 0x0u);  // 0078C55C push 0x00
    CallAt(c, 0x001F2302, 0x0078C563);  // 0078C55E call 0x001F2302
    c.ecx = R32(c.ebp - 0xCu);  // 0078C563 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0078C566 pop edi
    c.esi = Pop(c);  // 0078C567 pop esi
    W32(c.fs_base, c.ecx);  // 0078C568 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0078C56F pop ebx
    c.esp = c.ebp;  // 0078C570 mov esp, ebp
    c.ebp = Pop(c);  // 0078C572 pop ebp
    return Ret(c, 0x10);  // 0078C573 ret 0x10
}

// std_list_InsertRange_BUCHHOLZ_78C580 (0078C580): (ecx list, where, first, last, ?; ret 0x10) each node from first up to last: a new node holding its value (+8) linked before where (BroLvl_prologue_NewPairNode), the size raised (std_list_IncSize_PROLOGUE) and the links fixed, in an SEH try frame (the same code as std_list_InsertRange_PROLOGUE_45F490, 0x0045F490, of PROLOGUE)
void std_list_InsertRange_BUCHHOLZ_78C580(X86Context& c) {
    Push(c, c.ebp);  // 0078C580 push ebp
    c.ebp = c.esp;  // 0078C581 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0078C583 push 0xFFFFFFFF
    Push(c, 0x369870u);  // 0078C585 push 0x369870
    c.eax = R32(c.fs_base);  // 0078C58A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078C590 push eax
    W32(c.fs_base, c.esp);  // 0078C591 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0078C598 sub esp, 0x0C
    Push(c, c.ebx);  // 0078C59B push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0078C59C mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0078C59F push esi
    c.esi = R32(c.ebp + 0xCu);  // 0078C5A0 mov esi, [ebp+0x0C]
    Push(c, c.edi);  // 0078C5A3 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0078C5A4 mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.ecx);  // 0078C5A7 mov [ebp-0x14], ecx
    W32(c.ebp - 0x18u, c.esi);  // 0078C5AA mov [ebp-0x18], esi
    W32(c.ebp - 0x4u, 0x0u);  // 0078C5AD mov dword ptr [ebp-0x04], 0x00
loc_0078C5B4:
    if (c.esi != R32(c.ebp + 0x10u)) {  // 0078C5B7 jz 0x0078C613
        c.ecx = R32(c.ebp - 0x14u);  // 0078C5B9 mov ecx, [ebp-0x14]
        c.eax = c.esi + 0x8u;  // 0078C5BC lea eax, [esi+0x08]
        Push(c, c.eax);  // 0078C5BF push eax
        c.eax = R32(c.ebx + 0x4u);  // 0078C5C0 mov eax, [ebx+0x04]
        Push(c, c.eax);  // 0078C5C3 push eax
        Push(c, c.ebx);  // 0078C5C4 push ebx
        CallAt(c, 0x0078B840, 0x0078C5CA);  // 0078C5C5 call 0x0078B840
        c.ecx = R32(c.ebp - 0x14u);  // 0078C5CA mov ecx, [ebp-0x14]
        Push(c, 0x1u);  // 0078C5CD push 0x01
        c.edi = c.eax;  // 0078C5CF mov edi, eax
        CallAt(c, 0x0078BE70, 0x0078C5D6);  // 0078C5D1 call 0x0078BE70
        W32(c.ebx + 0x4u, c.edi);  // 0078C5D6 mov [ebx+0x04], edi
        c.ecx = R32(c.edi + 0x4u);  // 0078C5D9 mov ecx, [edi+0x04]
        W32(c.ecx, c.edi);  // 0078C5DC mov [ecx], edi
        c.esi = R32(c.esi);  // 0078C5DE mov esi, [esi]
        W32(c.ebp + 0xCu, c.esi);  // 0078C5E0 mov [ebp+0x0C], esi
        goto loc_0078C5B4;  // 0078C5E3 jmp 0x0078C5B4
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0078C613 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0078C616 pop edi
    c.esi = Pop(c);  // 0078C617 pop esi
    W32(c.fs_base, c.ecx);  // 0078C618 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0078C61F pop ebx
    c.esp = c.ebp;  // 0078C620 mov esp, ebp
    c.ebp = Pop(c);  // 0078C622 pop ebp
    return Ret(c, 0x10);  // 0078C623 ret 0x10
}

// std_list_InsertRange_Catch_BUCHHOLZ_78C5E5 (0078C5E5): a catch block of std_list_InsertRange_PROLOGUE: the nodes inserted so far erased (BroLvl_prologue_StringList_Erase) and the exception thrown on; ret 0x10 (the same code as std_list_InsertRange_Catch, 0x0045F445, of PROLOGUE)
void std_list_InsertRange_Catch_BUCHHOLZ_78C5E5(X86Context& c) {
    c.esi = R32(c.ebp - 0x18u);  // 0078C5E5 mov esi, [ebp-0x18]
    c.edi = R32(c.ebp + 0xCu);  // 0078C5E8 mov edi, [ebp+0x0C]
    if (c.esi == c.edi) goto loc_0078C60A;  // 0078C5ED jz 0x0078C60A
    c.ebx = R32(c.ebp - 0x14u);  // 0078C5EF mov ebx, [ebp-0x14]
loc_0078C5F2:
    c.edx = R32(c.ebp + 0x8u);  // 0078C5F2 mov edx, [ebp+0x08]
    c.eax = R32(c.edx + 0x4u);  // 0078C5F5 mov eax, [edx+0x04]
    Push(c, c.eax);  // 0078C5F8 push eax
    c.eax = c.ebp + 0xCu;  // 0078C5F9 lea eax, [ebp+0x0C]
    Push(c, c.eax);  // 0078C5FC push eax
    c.ecx = c.ebx;  // 0078C5FD mov ecx, ebx
    CallAt(c, 0x0078B980, 0x0078C604);  // 0078C5FF call 0x0078B980
    c.esi = R32(c.esi);  // 0078C604 mov esi, [esi]
    if (c.esi != c.edi) goto loc_0078C5F2;  // 0078C608 jnz 0x0078C5F2
loc_0078C60A:
    Push(c, 0x0u);  // 0078C60A push 0x00
    Push(c, 0x0u);  // 0078C60C push 0x00
    CallAt(c, 0x001F2302, 0x0078C613);  // 0078C60E call 0x001F2302
    c.ecx = R32(c.ebp - 0xCu);  // 0078C613 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0078C616 pop edi
    c.esi = Pop(c);  // 0078C617 pop esi
    W32(c.fs_base, c.ecx);  // 0078C618 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0078C61F pop ebx
    c.esp = c.ebp;  // 0078C620 mov esp, ebp
    c.ebp = Pop(c);  // 0078C622 pop ebp
    return Ret(c, 0x10);  // 0078C623 ret 0x10
}

// HashMap_CopyFrom_BUCHHOLZ (0078C7A0): (ecx map, other; ret 4) other's bucket vector size, traits and list copied (WordVector_Resize_PROLOGUE, std_list_InsertRange_PROLOGUE) and the buckets pointed at the copied nodes (the same code as HashMap_CopyFrom_PROLOGUE, 0x0045F650, of PROLOGUE)
void HashMap_CopyFrom_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0078C7A0 push ebp
    c.ebp = c.esp;  // 0078C7A1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0078C7A3 push 0xFFFFFFFF
    Push(c, 0x369890u);  // 0078C7A5 push 0x369890
    c.eax = R32(c.fs_base);  // 0078C7AA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078C7B0 push eax
    W32(c.fs_base, c.esp);  // 0078C7B1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0078C7B8 sub esp, 0x08
    Push(c, c.ebx);  // 0078C7BB push ebx
    Push(c, c.esi);  // 0078C7BC push esi
    Push(c, c.edi);  // 0078C7BD push edi
    c.edi = R32(c.ebp + 0x8u);  // 0078C7BE mov edi, [ebp+0x08]
    c.esi = c.ecx;  // 0078C7C1 mov esi, ecx
    c.ecx = R32(c.edi + 0x14u);  // 0078C7C3 mov ecx, [edi+0x14]
    ua = c.ecx;
    c.edx = R32(c.esi + 0x8u);  // 0078C7C8 mov edx, [esi+0x08]
    W32(c.ebp - 0x10u, c.esp);  // 0078C7CB mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.esi);  // 0078C7CE mov [ebp-0x14], esi
    if (ua == 0) {  // 0078C7D1 jnz 0x0078C7D7
        c.eax = 0u;  // 0078C7D3 xor eax, eax
        goto loc_0078C7DF;  // 0078C7D5 jmp 0x0078C7DF
    }
    c.eax = R32(c.edi + 0x18u);  // 0078C7D7 mov eax, [edi+0x18]
    c.eax = c.eax - c.ecx;  // 0078C7DA sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0078C7DC sar eax, 0x02
loc_0078C7DF:
    Push(c, c.edx);  // 0078C7DF push edx
    c.ecx = c.esi + 0x10u;  // 0078C7E0 lea ecx, [esi+0x10]
    Push(c, c.eax);  // 0078C7E3 push eax
    CallAt(c, 0x0078C630, 0x0078C7E9);  // 0078C7E4 call 0x0078C630
    c.eax = R32(c.edi + 0x20u);  // 0078C7E9 mov eax, [edi+0x20]
    W32(c.esi + 0x20u, c.eax);  // 0078C7EC mov [esi+0x20], eax
    c.ecx = R32(c.edi + 0x24u);  // 0078C7EF mov ecx, [edi+0x24]
    W32(c.esi + 0x24u, c.ecx);  // 0078C7F2 mov [esi+0x24], ecx
    c.ebx = c.esi + 0x4u;  // 0078C7F5 lea ebx, [esi+0x04]
    c.ecx = c.ebx;  // 0078C7F8 mov ecx, ebx
    CallAt(c, 0x0078ADE0, 0x0078C7FF);  // 0078C7FA call 0x0078ADE0
    c.eax = R32(c.edi + 0x8u);  // 0078C7FF mov eax, [edi+0x08]
    c.edx = R32(c.ebp + 0x8u);  // 0078C802 mov edx, [ebp+0x08]
    c.ecx = R32(c.eax);  // 0078C805 mov ecx, [eax]
    Push(c, c.edx);  // 0078C807 push edx
    Push(c, c.eax);  // 0078C808 push eax
    c.eax = R32(c.esi + 0x8u);  // 0078C809 mov eax, [esi+0x08]
    Push(c, c.ecx);  // 0078C80C push ecx
    Push(c, c.eax);  // 0078C80D push eax
    c.ecx = c.ebx;  // 0078C80E mov ecx, ebx
    W32(c.ebp - 0x4u, 0x0u);  // 0078C810 mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x0078C4D0, 0x0078C81C);  // 0078C817 call 0x0078C4D0
    SetLow8(c.eax, uint32_t(R8(c.edi)));  // 0078C81C mov al, byte ptr [edi]
    c.ecx = R32(c.esi + 0x8u);  // 0078C81E mov ecx, [esi+0x08]
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0078C821 mov byte ptr [esi], al
    c.edx = R32(c.ecx);  // 0078C823 mov edx, [ecx]
    c.eax = R32(c.edi + 0x8u);  // 0078C825 mov eax, [edi+0x08]
    c.ebx = R32(c.eax);  // 0078C828 mov ebx, [eax]
    W32(c.ebp + 0x8u, c.edx);  // 0078C82A mov [ebp+0x08], edx
    c.edx = 0u;  // 0078C82D xor edx, edx
loc_0078C830:
    c.ecx = R32(c.esi + 0x14u);  // 0078C830 mov ecx, [esi+0x14]
    if (c.ecx == 0) goto loc_0078C89A;  // 0078C835 jz 0x0078C89A
    c.eax = R32(c.esi + 0x18u);  // 0078C837 mov eax, [esi+0x18]
    c.eax = c.eax - c.ecx;  // 0078C83A sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0078C83C sar eax, 0x02
    if (c.edx >= c.eax) goto loc_0078C89A;  // 0078C841 jnb 0x0078C89A
    c.eax = R32(c.edi + 0x14u);  // 0078C843 mov eax, [edi+0x14]
    c.ecx = c.edx * 4;  // 0078C846 lea ecx, [edx*4]
    c.eax = c.eax + c.ecx;  // 0078C84D add eax, ecx
    if (c.ebx == R32(c.eax)) {  // 0078C851 jnz 0x0078C860
        c.eax = R32(c.esi + 0x14u);  // 0078C853 mov eax, [esi+0x14]
        c.eax = c.eax + c.ecx;  // 0078C856 add eax, ecx
        c.ecx = R32(c.ebp + 0x8u);  // 0078C858 mov ecx, [ebp+0x08]
        W32(c.eax, c.ecx);  // 0078C85B mov [eax], ecx
        c.edx = c.edx + 1u;  // 0078C85D inc edx
        goto loc_0078C830;  // 0078C85E jmp 0x0078C830
    }
    c.eax = R32(c.ebp + 0x8u);  // 0078C860 mov eax, [ebp+0x08]
    c.ecx = R32(c.eax);  // 0078C863 mov ecx, [eax]
    c.ebx = R32(c.ebx);  // 0078C865 mov ebx, [ebx]
    W32(c.ebp + 0x8u, c.ecx);  // 0078C867 mov [ebp+0x08], ecx
    goto loc_0078C830;  // 0078C86A jmp 0x0078C830
loc_0078C89A:
    c.ecx = R32(c.ebp - 0xCu);  // 0078C89A mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0078C89D pop edi
    c.esi = Pop(c);  // 0078C89E pop esi
    W32(c.fs_base, c.ecx);  // 0078C89F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0078C8A6 pop ebx
    c.esp = c.ebp;  // 0078C8A7 mov esp, ebp
    c.ebp = Pop(c);  // 0078C8A9 pop ebp
    return Ret(c, 0x4);  // 0078C8AA ret 0x04
}

// HashMap_CopyFrom_Catch_BUCHHOLZ (0078C86C): a catch block of HashMap_CopyFrom_PROLOGUE: the list cleared (std_list_Clear_PROLOGUE_45E540), the buckets reset (std_fill_u32_PROLOGUE) and the exception thrown on; ret 4 (the same code as HashMap_CopyFrom_Catch, 0x0045F71C, of PROLOGUE)
void HashMap_CopyFrom_Catch_BUCHHOLZ(X86Context& c) {
    c.esi = R32(c.ebp - 0x14u);  // 0078C86C mov esi, [ebp-0x14]
    c.ecx = c.esi + 0x4u;  // 0078C86F lea ecx, [esi+0x04]
    CallAt(c, 0x0078ADE0, 0x0078C877);  // 0078C872 call 0x0078ADE0
    c.eax = R32(c.esi + 0x18u);  // 0078C877 mov eax, [esi+0x18]
    c.edx = R32(c.esi + 0x8u);  // 0078C87A mov edx, [esi+0x08]
    c.esi = R32(c.esi + 0x14u);  // 0078C87D mov esi, [esi+0x14]
    c.ecx = c.ebp + 0x8u;  // 0078C880 lea ecx, [ebp+0x08]
    Push(c, c.ecx);  // 0078C883 push ecx
    Push(c, c.eax);  // 0078C884 push eax
    Push(c, c.esi);  // 0078C885 push esi
    W32(c.ebp + 0x8u, c.edx);  // 0078C886 mov [ebp+0x08], edx
    CallAt(c, 0x0078A400, 0x0078C88E);  // 0078C889 call 0x0078A400
    c.esp = c.esp + 0xCu;  // 0078C88E add esp, 0x0C
    Push(c, 0x0u);  // 0078C891 push 0x00
    Push(c, 0x0u);  // 0078C893 push 0x00
    CallAt(c, 0x001F2302, 0x0078C89A);  // 0078C895 call 0x001F2302
    c.ecx = R32(c.ebp - 0xCu);  // 0078C89A mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0078C89D pop edi
    c.esi = Pop(c);  // 0078C89E pop esi
    W32(c.fs_base, c.ecx);  // 0078C89F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0078C8A6 pop ebx
    c.esp = c.ebp;  // 0078C8A7 mov esp, ebp
    c.ebp = Pop(c);  // 0078C8A9 pop ebp
    return Ret(c, 0x4);  // 0078C8AA ret 0x04
}

// HashMap_CopyFrom_BUCHHOLZ_78CA20 (0078CA20): (ecx map, other; ret 4) other's bucket vector size, traits and list copied (WordVector_Resize_PROLOGUE, std_list_InsertRange_PROLOGUE) and the buckets pointed at the copied nodes (the same code as HashMap_CopyFrom_PROLOGUE, 0x0045F650, of PROLOGUE)
void HashMap_CopyFrom_BUCHHOLZ_78CA20(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0078CA20 push ebp
    c.ebp = c.esp;  // 0078CA21 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0078CA23 push 0xFFFFFFFF
    Push(c, 0x369900u);  // 0078CA25 push 0x369900
    c.eax = R32(c.fs_base);  // 0078CA2A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078CA30 push eax
    W32(c.fs_base, c.esp);  // 0078CA31 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0078CA38 sub esp, 0x08
    Push(c, c.ebx);  // 0078CA3B push ebx
    Push(c, c.esi);  // 0078CA3C push esi
    Push(c, c.edi);  // 0078CA3D push edi
    c.edi = R32(c.ebp + 0x8u);  // 0078CA3E mov edi, [ebp+0x08]
    c.esi = c.ecx;  // 0078CA41 mov esi, ecx
    c.ecx = R32(c.edi + 0x14u);  // 0078CA43 mov ecx, [edi+0x14]
    ua = c.ecx;
    c.edx = R32(c.esi + 0x8u);  // 0078CA48 mov edx, [esi+0x08]
    W32(c.ebp - 0x10u, c.esp);  // 0078CA4B mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.esi);  // 0078CA4E mov [ebp-0x14], esi
    if (ua == 0) {  // 0078CA51 jnz 0x0078CA57
        c.eax = 0u;  // 0078CA53 xor eax, eax
        goto loc_0078CA5F;  // 0078CA55 jmp 0x0078CA5F
    }
    c.eax = R32(c.edi + 0x18u);  // 0078CA57 mov eax, [edi+0x18]
    c.eax = c.eax - c.ecx;  // 0078CA5A sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0078CA5C sar eax, 0x02
loc_0078CA5F:
    Push(c, c.edx);  // 0078CA5F push edx
    c.ecx = c.esi + 0x10u;  // 0078CA60 lea ecx, [esi+0x10]
    Push(c, c.eax);  // 0078CA63 push eax
    CallAt(c, 0x0078C630, 0x0078CA69);  // 0078CA64 call 0x0078C630
    c.eax = R32(c.edi + 0x20u);  // 0078CA69 mov eax, [edi+0x20]
    W32(c.esi + 0x20u, c.eax);  // 0078CA6C mov [esi+0x20], eax
    c.ecx = R32(c.edi + 0x24u);  // 0078CA6F mov ecx, [edi+0x24]
    W32(c.esi + 0x24u, c.ecx);  // 0078CA72 mov [esi+0x24], ecx
    c.ebx = c.esi + 0x4u;  // 0078CA75 lea ebx, [esi+0x04]
    c.ecx = c.ebx;  // 0078CA78 mov ecx, ebx
    CallAt(c, 0x0045F110, 0x0078CA7F);  // 0078CA7A call 0x0045F110
    c.eax = R32(c.edi + 0x8u);  // 0078CA7F mov eax, [edi+0x08]
    c.edx = R32(c.ebp + 0x8u);  // 0078CA82 mov edx, [ebp+0x08]
    c.ecx = R32(c.eax);  // 0078CA85 mov ecx, [eax]
    Push(c, c.edx);  // 0078CA87 push edx
    Push(c, c.eax);  // 0078CA88 push eax
    c.eax = R32(c.esi + 0x8u);  // 0078CA89 mov eax, [esi+0x08]
    Push(c, c.ecx);  // 0078CA8C push ecx
    Push(c, c.eax);  // 0078CA8D push eax
    c.ecx = c.ebx;  // 0078CA8E mov ecx, ebx
    W32(c.ebp - 0x4u, 0x0u);  // 0078CA90 mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x0078C580, 0x0078CA9C);  // 0078CA97 call 0x0078C580
    SetLow8(c.eax, uint32_t(R8(c.edi)));  // 0078CA9C mov al, byte ptr [edi]
    c.ecx = R32(c.esi + 0x8u);  // 0078CA9E mov ecx, [esi+0x08]
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0078CAA1 mov byte ptr [esi], al
    c.edx = R32(c.ecx);  // 0078CAA3 mov edx, [ecx]
    c.eax = R32(c.edi + 0x8u);  // 0078CAA5 mov eax, [edi+0x08]
    c.ebx = R32(c.eax);  // 0078CAA8 mov ebx, [eax]
    W32(c.ebp + 0x8u, c.edx);  // 0078CAAA mov [ebp+0x08], edx
    c.edx = 0u;  // 0078CAAD xor edx, edx
loc_0078CAB0:
    c.ecx = R32(c.esi + 0x14u);  // 0078CAB0 mov ecx, [esi+0x14]
    if (c.ecx == 0) goto loc_0078CB1A;  // 0078CAB5 jz 0x0078CB1A
    c.eax = R32(c.esi + 0x18u);  // 0078CAB7 mov eax, [esi+0x18]
    c.eax = c.eax - c.ecx;  // 0078CABA sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0078CABC sar eax, 0x02
    if (c.edx >= c.eax) goto loc_0078CB1A;  // 0078CAC1 jnb 0x0078CB1A
    c.eax = R32(c.edi + 0x14u);  // 0078CAC3 mov eax, [edi+0x14]
    c.ecx = c.edx * 4;  // 0078CAC6 lea ecx, [edx*4]
    c.eax = c.eax + c.ecx;  // 0078CACD add eax, ecx
    if (c.ebx == R32(c.eax)) {  // 0078CAD1 jnz 0x0078CAE0
        c.eax = R32(c.esi + 0x14u);  // 0078CAD3 mov eax, [esi+0x14]
        c.eax = c.eax + c.ecx;  // 0078CAD6 add eax, ecx
        c.ecx = R32(c.ebp + 0x8u);  // 0078CAD8 mov ecx, [ebp+0x08]
        W32(c.eax, c.ecx);  // 0078CADB mov [eax], ecx
        c.edx = c.edx + 1u;  // 0078CADD inc edx
        goto loc_0078CAB0;  // 0078CADE jmp 0x0078CAB0
    }
    c.eax = R32(c.ebp + 0x8u);  // 0078CAE0 mov eax, [ebp+0x08]
    c.ecx = R32(c.eax);  // 0078CAE3 mov ecx, [eax]
    c.ebx = R32(c.ebx);  // 0078CAE5 mov ebx, [ebx]
    W32(c.ebp + 0x8u, c.ecx);  // 0078CAE7 mov [ebp+0x08], ecx
    goto loc_0078CAB0;  // 0078CAEA jmp 0x0078CAB0
loc_0078CB1A:
    c.ecx = R32(c.ebp - 0xCu);  // 0078CB1A mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0078CB1D pop edi
    c.esi = Pop(c);  // 0078CB1E pop esi
    W32(c.fs_base, c.ecx);  // 0078CB1F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0078CB26 pop ebx
    c.esp = c.ebp;  // 0078CB27 mov esp, ebp
    c.ebp = Pop(c);  // 0078CB29 pop ebp
    return Ret(c, 0x4);  // 0078CB2A ret 0x04
}

// HashMap_CopyFrom_Catch_BUCHHOLZ_78CAEC (0078CAEC): a catch block of HashMap_CopyFrom_PROLOGUE: the list cleared (std_list_Clear_PROLOGUE_45E540), the buckets reset (std_fill_u32_PROLOGUE) and the exception thrown on; ret 4 (the same code as HashMap_CopyFrom_Catch, 0x0045F71C, of PROLOGUE)
void HashMap_CopyFrom_Catch_BUCHHOLZ_78CAEC(X86Context& c) {
    c.esi = R32(c.ebp - 0x14u);  // 0078CAEC mov esi, [ebp-0x14]
    c.ecx = c.esi + 0x4u;  // 0078CAEF lea ecx, [esi+0x04]
    CallAt(c, 0x0045F110, 0x0078CAF7);  // 0078CAF2 call 0x0045F110
    c.eax = R32(c.esi + 0x18u);  // 0078CAF7 mov eax, [esi+0x18]
    c.edx = R32(c.esi + 0x8u);  // 0078CAFA mov edx, [esi+0x08]
    c.esi = R32(c.esi + 0x14u);  // 0078CAFD mov esi, [esi+0x14]
    c.ecx = c.ebp + 0x8u;  // 0078CB00 lea ecx, [ebp+0x08]
    Push(c, c.ecx);  // 0078CB03 push ecx
    Push(c, c.eax);  // 0078CB04 push eax
    Push(c, c.esi);  // 0078CB05 push esi
    W32(c.ebp + 0x8u, c.edx);  // 0078CB06 mov [ebp+0x08], edx
    CallAt(c, 0x0078A400, 0x0078CB0E);  // 0078CB09 call 0x0078A400
    c.esp = c.esp + 0xCu;  // 0078CB0E add esp, 0x0C
    Push(c, 0x0u);  // 0078CB11 push 0x00
    Push(c, 0x0u);  // 0078CB13 push 0x00
    CallAt(c, 0x001F2302, 0x0078CB1A);  // 0078CB15 call 0x001F2302
    c.ecx = R32(c.ebp - 0xCu);  // 0078CB1A mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0078CB1D pop edi
    c.esi = Pop(c);  // 0078CB1E pop esi
    W32(c.fs_base, c.ecx);  // 0078CB1F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0078CB26 pop ebx
    c.esp = c.ebp;  // 0078CB27 mov esp, ebp
    c.ebp = Pop(c);  // 0078CB29 pop ebp
    return Ret(c, 0x4);  // 0078CB2A ret 0x04
}

// HashMap_InsertSigned_BUCHHOLZ (0078D040): (ecx map, out, value; ret 8) as HashMap_Insert_PROLOGUE with signed key compares: the node found or inserted, out = {node, inserted} (the same code as HashMap_InsertSigned_PROLOGUE, 0x00460650, of PROLOGUE)
void HashMap_InsertSigned_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0078D040 push ecx
    Push(c, c.ebx);  // 0078D041 push ebx
    Push(c, c.ebp);  // 0078D042 push ebp
    Push(c, c.esi);  // 0078D043 push esi
    c.esi = c.ecx;  // 0078D044 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 0078D046 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 0078D049 push edi
    c.edi = R32(c.esi + 0x24u);  // 0078D04A mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 0078D04D shr eax, 0x02
    if (c.edi > c.eax) goto loc_0078D1A9;  // 0078D052 jnbe 0x0078D1A9
    c.edx = R32(c.esi + 0x14u);  // 0078D058 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 0078D05D lea ecx, [esi+0x10]
    if (ua == 0) {  // 0078D060 jnz 0x0078D066
        c.eax = 0u;  // 0078D062 xor eax, eax
        goto loc_0078D06E;  // 0078D064 jmp 0x0078D06E
    }
    c.eax = R32(c.ecx + 0x8u);  // 0078D066 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0078D069 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0078D06B sar eax, 0x02
loc_0078D06E:
    c.eax = c.eax - 1u;  // 0078D06E dec eax
    if (c.eax > c.edi) goto loc_0078D09C;  // 0078D071 jnbe 0x0078D09C
    c.edx = R32(c.ecx + 0x4u);  // 0078D073 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 0078D078 jnz 0x0078D07E
        c.eax = 0u;  // 0078D07A xor eax, eax
        goto loc_0078D086;  // 0078D07C jmp 0x0078D086
    }
    c.eax = R32(c.ecx + 0x8u);  // 0078D07E mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0078D081 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0078D083 sar eax, 0x02
loc_0078D086:
    c.edx = R32(c.esi + 0x8u);  // 0078D086 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 0078D089 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 0078D08D mov [esi+0x20], eax
    Push(c, c.edx);  // 0078D090 push edx
    c.eax = c.eax + 0x2u;  // 0078D091 add eax, 0x02
    Push(c, c.eax);  // 0078D094 push eax
    CallAt(c, 0x0078C630, 0x0078D09A);  // 0078D095 call 0x0078C630
    goto loc_0078D0AA;  // 0078D09A jmp 0x0078D0AA
loc_0078D09C:
    c.eax = R32(c.esi + 0x20u);  // 0078D09C mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_0078D0AA;  // 0078D0A1 jnb 0x0078D0AA
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 0078D0A3 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 0078D0A7 mov [esi+0x20], ecx
loc_0078D0AA:
    c.eax = R32(c.esi + 0x20u);  // 0078D0AA mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 0078D0AD mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 0078D0B0 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 0078D0B3 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 0078D0B5 sub edx, eax
    c.edx = c.edx - 1u;  // 0078D0B7 dec edx
    c.ebx = c.edx * 4;  // 0078D0B8 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 0078D0BF mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 0078D0C2 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 0078D0C8 mov [esp+0x10], edx
    if (ua == ub) goto loc_0078D1A6;  // 0078D0CC jz 0x0078D1A6
loc_0078D0D2:
    c.eax = R32(c.edi + 0x8u);  // 0078D0D2 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 0078D0D5 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0078D0D8 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 0078D0DD and eax, ebp
    if (c.eax == c.edx) {  // 0078D0E1 jnz 0x0078D0EA
        c.edi = R32(c.edi);  // 0078D0E3 mov edi, [edi]
        goto loc_0078D18C;  // 0078D0E5 jmp 0x0078D18C
    }
    c.ebp = R32(c.edi);  // 0078D0EA mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0078D162;  // 0078D0EF jz 0x0078D162
    c.ecx = R32(c.esi + 0x14u);  // 0078D0F1 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 0078D0F4 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 0078D0F8 mov eax, edx
    if (ua != ub) goto loc_0078D11A;  // 0078D0FA jnz 0x0078D11A
    c.esp = c.esp;  // 0078D0FC lea esp, [esp]
loc_0078D100:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 0078D102 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 0078D105 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 0078D108 mov [ecx], ebp
    if (ua == 0) goto loc_0078D11A;  // 0078D10A jz 0x0078D11A
    c.ecx = R32(c.esi + 0x14u);  // 0078D10C mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 0078D10F dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 0078D110 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 0078D115 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_0078D100;  // 0078D118 jz 0x0078D100
loc_0078D11A:
    c.ebx = R32(c.esi + 0x8u);  // 0078D11A mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 0078D11D lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 0078D122 jz 0x0078D12F
        Push(c, 0x0u);  // 0078D124 push 0x00
        CallAt(c, 0x0078BD30, 0x0078D12B);  // 0078D126 call 0x0078BD30
        c.edx = R32(c.esp + 0x10u);  // 0078D12B mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 0078D12F mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 0078D132 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 0078D134 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 0078D137 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 0078D139 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 0078D13C mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 0078D13E mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 0078D141 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 0078D144 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 0078D147 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 0078D14A mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 0078D14D mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 0078D150 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 0078D153 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 0078D156 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 0078D159 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 0078D15C lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 0078D160 mov [ecx], eax
loc_0078D162:
    c.eax = R32(c.esi + 0x24u);  // 0078D162 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_0078D185;  // 0078D167 jnb 0x0078D185
    c.esp = c.esp;  // 0078D169 lea esp, [esp]
loc_0078D170:
    c.ecx = R32(c.esi + 0x14u);  // 0078D170 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 0078D173 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 0078D179 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_0078D185;  // 0078D17C jnz 0x0078D185
    c.eax = c.eax - 1u;  // 0078D17E dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 0078D181 mov [ecx], edi
    if (ua < ub) goto loc_0078D170;  // 0078D183 jb 0x0078D170
loc_0078D185:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0078D1A6;  // 0078D188 jz 0x0078D1A6
    c.edi = c.ebp;  // 0078D18A mov edi, ebp
loc_0078D18C:
    c.eax = R32(c.esi + 0x14u);  // 0078D18C mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 0078D18F lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 0078D196 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 0078D19C lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_0078D0D2;  // 0078D1A0 jnz 0x0078D0D2
loc_0078D1A6:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 0078D1A6 inc [esi+0x24]
loc_0078D1A9:
    c.ebp = R32(c.esp + 0x1Cu);  // 0078D1A9 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 0078D1AD mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 0078D1B0 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 0078D1B3 mov edi, [esi+0x24]
    c.eax = c.edx;  // 0078D1B6 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0078D1B8 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 0078D1BD and eax, ecx
    if (c.edi <= c.eax) {  // 0078D1C1 jnbe 0x0078D1CC
        c.ecx = c.ecx >> 1u;  // 0078D1C3 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 0078D1C5 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 0078D1C8 sub edi, ecx
        c.eax = c.eax + c.edi;  // 0078D1CA add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 0078D1CC mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 0078D1CF lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 0078D1D6 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 0078D1DA mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 0078D1DE lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_0078D1F9;  // 0078D1E3 jz 0x0078D1F9
loc_0078D1E5:
    c.edi = R32(c.edi + 0x4u);  // 0078D1E5 mov edi, [edi+0x04]
    if (int32_t(R32(c.edi + 0x8u)) <= int32_t(c.edx)) goto loc_0078D269;  // 0078D1EB jle 0x0078D269
    c.eax = R32(c.esi + 0x14u);  // 0078D1ED mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 0078D1F0 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0078D1F3 add eax, ebx
    if (c.edi != c.ecx) goto loc_0078D1E5;  // 0078D1F7 jnz 0x0078D1E5
loc_0078D1F9:
    c.edx = R32(c.edi + 0x4u);  // 0078D1F9 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 0078D1FC push ebp
    Push(c, c.edx);  // 0078D1FD push edx
    c.ecx = c.esi + 0x4u;  // 0078D1FE lea ecx, [esi+0x04]
    Push(c, c.edi);  // 0078D201 push edi
    CallAt(c, 0x0078AEC0, 0x0078D207);  // 0078D202 call 0x0078AEC0
    Push(c, 0x1u);  // 0078D207 push 0x01
    c.ecx = c.esi + 0x4u;  // 0078D209 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 0078D20C mov ebp, eax
    CallAt(c, 0x0078BD30, 0x0078D213);  // 0078D20E call 0x0078BD30
    W32(c.edi + 0x4u, c.ebp);  // 0078D213 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 0078D216 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 0078D219 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 0078D21B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0078D21E mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 0078D221 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 0078D224 add eax, ebx
    if (c.edi != c.edx) goto loc_0078D257;  // 0078D228 jnz 0x0078D257
    c.ebx = c.ebx;  // 0078D22A lea ebx, [ebx]
loc_0078D230:
    c.eax = R32(c.esi + 0x14u);  // 0078D230 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 0078D233 add eax, ebx
    W32(c.eax, c.ecx);  // 0078D235 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 0078D237 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_0078D257;  // 0078D23D jz 0x0078D257
    c.eax = c.eax - 1u;  // 0078D23F dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 0078D240 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 0078D244 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 0078D24B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0078D24E mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0078D251 add eax, ebx
    if (c.edi == c.edx) goto loc_0078D230;  // 0078D255 jz 0x0078D230
loc_0078D257:
    c.eax = R32(c.esp + 0x18u);  // 0078D257 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 0078D25B pop edi
    c.esi = Pop(c);  // 0078D25C pop esi
    c.ebp = Pop(c);  // 0078D25D pop ebp
    W32(c.eax, c.ecx);  // 0078D25E mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 0078D260 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 0078D264 pop ebx
    c.ecx = Pop(c);  // 0078D265 pop ecx
    return Ret(c, 0x8);  // 0078D266 ret 0x08
loc_0078D269:
    if (int32_t(R32(c.edi+0x08u)) >= int32_t(c.edx)) goto loc_0078D26F;  // 0078D269 jnl 0x0078D26F (reached only from 0078D1EB jle 0x0078D269 after cmp [edi+0x08], edx)
    c.edi = R32(c.edi);  // 0078D26B mov edi, [edi]
    goto loc_0078D1F9;  // 0078D26D jmp 0x0078D1F9
loc_0078D26F:
    c.eax = R32(c.esp + 0x18u);  // 0078D26F mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 0078D273 mov [eax], edi
    c.edi = Pop(c);  // 0078D275 pop edi
    c.esi = Pop(c);  // 0078D276 pop esi
    c.ebp = Pop(c);  // 0078D277 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 0078D278 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 0078D27C pop ebx
    c.ecx = Pop(c);  // 0078D27D pop ecx
    return Ret(c, 0x8);  // 0078D27E ret 0x08
}

// AllocAndConstruct_Catch_BUCHHOLZ (0078D6F8): a catch block of FUN_0045d3b0: the block freed (Scr_Free) and the exception thrown on (_CxxThrowException) (the same code as AllocAndConstruct_Catch, 0x0045D428, of PROLOGUE)
void AllocAndConstruct_Catch_BUCHHOLZ(X86Context& c) {
    c.eax = R32(c.ebp - 0x14u);  // 0078D6F8 mov eax, [ebp-0x14]
    Push(c, c.eax);  // 0078D6FB push eax
    CallAt(c, 0x002F5E10, 0x0078D701);  // 0078D6FC call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0078D701 add esp, 0x04
    Push(c, 0x0u);  // 0078D704 push 0x00
    Push(c, 0x0u);  // 0078D706 push 0x00
    CallAt(c, 0x001F2302, 0x0078D70D);  // 0078D708 call 0x001F2302
    x86_trap(c, 0x78D70D, "int3");  // 0078D70D int3
}

// AllocAndConstruct_Catch_BUCHHOLZ_78D788 (0078D788): a catch block of FUN_0045d3b0: the block freed (Scr_Free) and the exception thrown on (_CxxThrowException) (the same code as AllocAndConstruct_Catch, 0x0045D428, of PROLOGUE)
void AllocAndConstruct_Catch_BUCHHOLZ_78D788(X86Context& c) {
    c.eax = R32(c.ebp - 0x14u);  // 0078D788 mov eax, [ebp-0x14]
    Push(c, c.eax);  // 0078D78B push eax
    CallAt(c, 0x002F5E10, 0x0078D791);  // 0078D78C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0078D791 add esp, 0x04
    Push(c, 0x0u);  // 0078D794 push 0x00
    Push(c, 0x0u);  // 0078D796 push 0x00
    CallAt(c, 0x001F2302, 0x0078D79D);  // 0078D798 call 0x001F2302
    x86_trap(c, 0x78D79D, "int3");  // 0078D79D int3
}

// AllocAndConstruct_Catch_BUCHHOLZ_78D818 (0078D818): a catch block of FUN_0045d3b0: the block freed (Scr_Free) and the exception thrown on (_CxxThrowException) (the same code as AllocAndConstruct_Catch, 0x0045D428, of PROLOGUE)
void AllocAndConstruct_Catch_BUCHHOLZ_78D818(X86Context& c) {
    c.eax = R32(c.ebp - 0x14u);  // 0078D818 mov eax, [ebp-0x14]
    Push(c, c.eax);  // 0078D81B push eax
    CallAt(c, 0x002F5E10, 0x0078D821);  // 0078D81C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0078D821 add esp, 0x04
    Push(c, 0x0u);  // 0078D824 push 0x00
    Push(c, 0x0u);  // 0078D826 push 0x00
    CallAt(c, 0x001F2302, 0x0078D82D);  // 0078D828 call 0x001F2302
    x86_trap(c, 0x78D82D, "int3");  // 0078D82D int3
}

// AllocAndConstruct_Catch_BUCHHOLZ_78DB78 (0078DB78): a catch block of FUN_0045d3b0: the block freed (Scr_Free) and the exception thrown on (_CxxThrowException) (the same code as AllocAndConstruct_Catch, 0x0045D428, of PROLOGUE)
void AllocAndConstruct_Catch_BUCHHOLZ_78DB78(X86Context& c) {
    c.eax = R32(c.ebp - 0x14u);  // 0078DB78 mov eax, [ebp-0x14]
    Push(c, c.eax);  // 0078DB7B push eax
    CallAt(c, 0x002F5E10, 0x0078DB81);  // 0078DB7C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0078DB81 add esp, 0x04
    Push(c, 0x0u);  // 0078DB84 push 0x00
    Push(c, 0x0u);  // 0078DB86 push 0x00
    CallAt(c, 0x001F2302, 0x0078DB8D);  // 0078DB88 call 0x001F2302
    x86_trap(c, 0x78DB8D, "int3");  // 0078DB8D int3
}

// HashMap_Insert_BUCHHOLZ (0078DDE0): (ecx map, out, value; ret 8) the value's key looked up in its bucket and a node inserted when absent (std_list_BuyNodeScrString_PROLOGUE, std_list_IncSize_PROLOGUE), the buckets grown (WordVector_Resize_PROLOGUE) past the load; out = {node, inserted} (the same code as HashMap_Insert_PROLOGUE, 0x00460400, of PROLOGUE)
void HashMap_Insert_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0078DDE0 push ecx
    Push(c, c.ebx);  // 0078DDE1 push ebx
    Push(c, c.ebp);  // 0078DDE2 push ebp
    Push(c, c.esi);  // 0078DDE3 push esi
    c.esi = c.ecx;  // 0078DDE4 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 0078DDE6 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 0078DDE9 push edi
    c.edi = R32(c.esi + 0x24u);  // 0078DDEA mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 0078DDED shr eax, 0x02
    if (c.edi > c.eax) goto loc_0078DF49;  // 0078DDF2 jnbe 0x0078DF49
    c.edx = R32(c.esi + 0x14u);  // 0078DDF8 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 0078DDFD lea ecx, [esi+0x10]
    if (ua == 0) {  // 0078DE00 jnz 0x0078DE06
        c.eax = 0u;  // 0078DE02 xor eax, eax
        goto loc_0078DE0E;  // 0078DE04 jmp 0x0078DE0E
    }
    c.eax = R32(c.ecx + 0x8u);  // 0078DE06 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0078DE09 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0078DE0B sar eax, 0x02
loc_0078DE0E:
    c.eax = c.eax - 1u;  // 0078DE0E dec eax
    if (c.eax > c.edi) goto loc_0078DE3C;  // 0078DE11 jnbe 0x0078DE3C
    c.edx = R32(c.ecx + 0x4u);  // 0078DE13 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 0078DE18 jnz 0x0078DE1E
        c.eax = 0u;  // 0078DE1A xor eax, eax
        goto loc_0078DE26;  // 0078DE1C jmp 0x0078DE26
    }
    c.eax = R32(c.ecx + 0x8u);  // 0078DE1E mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0078DE21 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0078DE23 sar eax, 0x02
loc_0078DE26:
    c.edx = R32(c.esi + 0x8u);  // 0078DE26 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 0078DE29 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 0078DE2D mov [esi+0x20], eax
    Push(c, c.edx);  // 0078DE30 push edx
    c.eax = c.eax + 0x2u;  // 0078DE31 add eax, 0x02
    Push(c, c.eax);  // 0078DE34 push eax
    CallAt(c, 0x0078C630, 0x0078DE3A);  // 0078DE35 call 0x0078C630
    goto loc_0078DE4A;  // 0078DE3A jmp 0x0078DE4A
loc_0078DE3C:
    c.eax = R32(c.esi + 0x20u);  // 0078DE3C mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_0078DE4A;  // 0078DE41 jnb 0x0078DE4A
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 0078DE43 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 0078DE47 mov [esi+0x20], ecx
loc_0078DE4A:
    c.eax = R32(c.esi + 0x20u);  // 0078DE4A mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 0078DE4D mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 0078DE50 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 0078DE53 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 0078DE55 sub edx, eax
    c.edx = c.edx - 1u;  // 0078DE57 dec edx
    c.ebx = c.edx * 4;  // 0078DE58 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 0078DE5F mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 0078DE62 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 0078DE68 mov [esp+0x10], edx
    if (ua == ub) goto loc_0078DF46;  // 0078DE6C jz 0x0078DF46
loc_0078DE72:
    c.eax = R32(c.edi + 0x8u);  // 0078DE72 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 0078DE75 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0078DE78 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 0078DE7D and eax, ebp
    if (c.eax == c.edx) {  // 0078DE81 jnz 0x0078DE8A
        c.edi = R32(c.edi);  // 0078DE83 mov edi, [edi]
        goto loc_0078DF2C;  // 0078DE85 jmp 0x0078DF2C
    }
    c.ebp = R32(c.edi);  // 0078DE8A mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0078DF02;  // 0078DE8F jz 0x0078DF02
    c.ecx = R32(c.esi + 0x14u);  // 0078DE91 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 0078DE94 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 0078DE98 mov eax, edx
    if (ua != ub) goto loc_0078DEBA;  // 0078DE9A jnz 0x0078DEBA
    c.esp = c.esp;  // 0078DE9C lea esp, [esp]
loc_0078DEA0:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 0078DEA2 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 0078DEA5 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 0078DEA8 mov [ecx], ebp
    if (ua == 0) goto loc_0078DEBA;  // 0078DEAA jz 0x0078DEBA
    c.ecx = R32(c.esi + 0x14u);  // 0078DEAC mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 0078DEAF dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 0078DEB0 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 0078DEB5 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_0078DEA0;  // 0078DEB8 jz 0x0078DEA0
loc_0078DEBA:
    c.ebx = R32(c.esi + 0x8u);  // 0078DEBA mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 0078DEBD lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 0078DEC2 jz 0x0078DECF
        Push(c, 0x0u);  // 0078DEC4 push 0x00
        CallAt(c, 0x0078BA40, 0x0078DECB);  // 0078DEC6 call 0x0078BA40
        c.edx = R32(c.esp + 0x10u);  // 0078DECB mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 0078DECF mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 0078DED2 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 0078DED4 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 0078DED7 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 0078DED9 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 0078DEDC mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 0078DEDE mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 0078DEE1 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 0078DEE4 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 0078DEE7 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 0078DEEA mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 0078DEED mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 0078DEF0 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 0078DEF3 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 0078DEF6 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 0078DEF9 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 0078DEFC lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 0078DF00 mov [ecx], eax
loc_0078DF02:
    c.eax = R32(c.esi + 0x24u);  // 0078DF02 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_0078DF25;  // 0078DF07 jnb 0x0078DF25
    c.esp = c.esp;  // 0078DF09 lea esp, [esp]
loc_0078DF10:
    c.ecx = R32(c.esi + 0x14u);  // 0078DF10 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 0078DF13 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 0078DF19 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_0078DF25;  // 0078DF1C jnz 0x0078DF25
    c.eax = c.eax - 1u;  // 0078DF1E dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 0078DF21 mov [ecx], edi
    if (ua < ub) goto loc_0078DF10;  // 0078DF23 jb 0x0078DF10
loc_0078DF25:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0078DF46;  // 0078DF28 jz 0x0078DF46
    c.edi = c.ebp;  // 0078DF2A mov edi, ebp
loc_0078DF2C:
    c.eax = R32(c.esi + 0x14u);  // 0078DF2C mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 0078DF2F lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 0078DF36 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 0078DF3C lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_0078DE72;  // 0078DF40 jnz 0x0078DE72
loc_0078DF46:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 0078DF46 inc [esi+0x24]
loc_0078DF49:
    c.ebp = R32(c.esp + 0x1Cu);  // 0078DF49 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 0078DF4D mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 0078DF50 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 0078DF53 mov edi, [esi+0x24]
    c.eax = c.edx;  // 0078DF56 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0078DF58 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 0078DF5D and eax, ecx
    if (c.edi <= c.eax) {  // 0078DF61 jnbe 0x0078DF6C
        c.ecx = c.ecx >> 1u;  // 0078DF63 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 0078DF65 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 0078DF68 sub edi, ecx
        c.eax = c.eax + c.edi;  // 0078DF6A add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 0078DF6C mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 0078DF6F lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 0078DF76 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 0078DF7A mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 0078DF7E lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_0078DF99;  // 0078DF83 jz 0x0078DF99
loc_0078DF85:
    c.edi = R32(c.edi + 0x4u);  // 0078DF85 mov edi, [edi+0x04]
    if (R32(c.edi + 0x8u) <= c.edx) goto loc_0078E009;  // 0078DF8B jbe 0x0078E009
    c.eax = R32(c.esi + 0x14u);  // 0078DF8D mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 0078DF90 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0078DF93 add eax, ebx
    if (c.edi != c.ecx) goto loc_0078DF85;  // 0078DF97 jnz 0x0078DF85
loc_0078DF99:
    c.edx = R32(c.edi + 0x4u);  // 0078DF99 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 0078DF9C push ebp
    Push(c, c.edx);  // 0078DF9D push edx
    c.ecx = c.esi + 0x4u;  // 0078DF9E lea ecx, [esi+0x04]
    Push(c, c.edi);  // 0078DFA1 push edi
    CallAt(c, 0x0078D710, 0x0078DFA7);  // 0078DFA2 call 0x0078D710
    Push(c, 0x1u);  // 0078DFA7 push 0x01
    c.ecx = c.esi + 0x4u;  // 0078DFA9 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 0078DFAC mov ebp, eax
    CallAt(c, 0x0078BA40, 0x0078DFB3);  // 0078DFAE call 0x0078BA40
    W32(c.edi + 0x4u, c.ebp);  // 0078DFB3 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 0078DFB6 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 0078DFB9 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 0078DFBB mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0078DFBE mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 0078DFC1 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 0078DFC4 add eax, ebx
    if (c.edi != c.edx) goto loc_0078DFF7;  // 0078DFC8 jnz 0x0078DFF7
    c.ebx = c.ebx;  // 0078DFCA lea ebx, [ebx]
loc_0078DFD0:
    c.eax = R32(c.esi + 0x14u);  // 0078DFD0 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 0078DFD3 add eax, ebx
    W32(c.eax, c.ecx);  // 0078DFD5 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 0078DFD7 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_0078DFF7;  // 0078DFDD jz 0x0078DFF7
    c.eax = c.eax - 1u;  // 0078DFDF dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 0078DFE0 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 0078DFE4 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 0078DFEB mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0078DFEE mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0078DFF1 add eax, ebx
    if (c.edi == c.edx) goto loc_0078DFD0;  // 0078DFF5 jz 0x0078DFD0
loc_0078DFF7:
    c.eax = R32(c.esp + 0x18u);  // 0078DFF7 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 0078DFFB pop edi
    c.esi = Pop(c);  // 0078DFFC pop esi
    c.ebp = Pop(c);  // 0078DFFD pop ebp
    W32(c.eax, c.ecx);  // 0078DFFE mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 0078E000 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 0078E004 pop ebx
    c.ecx = Pop(c);  // 0078E005 pop ecx
    return Ret(c, 0x8);  // 0078E006 ret 0x08
loc_0078E009:
    if (R32(c.edi+0x08u) >= c.edx) goto loc_0078E00F;  // 0078E009 jnb 0x0078E00F (reached only from 0078DF8B jbe 0x0078E009 after cmp [edi+0x08], edx)
    c.edi = R32(c.edi);  // 0078E00B mov edi, [edi]
    goto loc_0078DF99;  // 0078E00D jmp 0x0078DF99
loc_0078E00F:
    c.eax = R32(c.esp + 0x18u);  // 0078E00F mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 0078E013 mov [eax], edi
    c.edi = Pop(c);  // 0078E015 pop edi
    c.esi = Pop(c);  // 0078E016 pop esi
    c.ebp = Pop(c);  // 0078E017 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 0078E018 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 0078E01C pop ebx
    c.ecx = Pop(c);  // 0078E01D pop ecx
    return Ret(c, 0x8);  // 0078E01E ret 0x08
}

// HashMap_Insert_BUCHHOLZ_78E030 (0078E030): (ecx map, out, value; ret 8) the value's key looked up in its bucket and a node inserted when absent (std_list_BuyNodeScrString_PROLOGUE, std_list_IncSize_PROLOGUE), the buckets grown (WordVector_Resize_PROLOGUE) past the load; out = {node, inserted} (the same code as HashMap_Insert_PROLOGUE, 0x00460400, of PROLOGUE)
void HashMap_Insert_BUCHHOLZ_78E030(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0078E030 push ecx
    Push(c, c.ebx);  // 0078E031 push ebx
    Push(c, c.ebp);  // 0078E032 push ebp
    Push(c, c.esi);  // 0078E033 push esi
    c.esi = c.ecx;  // 0078E034 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 0078E036 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 0078E039 push edi
    c.edi = R32(c.esi + 0x24u);  // 0078E03A mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 0078E03D shr eax, 0x02
    if (c.edi > c.eax) goto loc_0078E199;  // 0078E042 jnbe 0x0078E199
    c.edx = R32(c.esi + 0x14u);  // 0078E048 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 0078E04D lea ecx, [esi+0x10]
    if (ua == 0) {  // 0078E050 jnz 0x0078E056
        c.eax = 0u;  // 0078E052 xor eax, eax
        goto loc_0078E05E;  // 0078E054 jmp 0x0078E05E
    }
    c.eax = R32(c.ecx + 0x8u);  // 0078E056 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0078E059 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0078E05B sar eax, 0x02
loc_0078E05E:
    c.eax = c.eax - 1u;  // 0078E05E dec eax
    if (c.eax > c.edi) goto loc_0078E08C;  // 0078E061 jnbe 0x0078E08C
    c.edx = R32(c.ecx + 0x4u);  // 0078E063 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 0078E068 jnz 0x0078E06E
        c.eax = 0u;  // 0078E06A xor eax, eax
        goto loc_0078E076;  // 0078E06C jmp 0x0078E076
    }
    c.eax = R32(c.ecx + 0x8u);  // 0078E06E mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0078E071 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0078E073 sar eax, 0x02
loc_0078E076:
    c.edx = R32(c.esi + 0x8u);  // 0078E076 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 0078E079 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 0078E07D mov [esi+0x20], eax
    Push(c, c.edx);  // 0078E080 push edx
    c.eax = c.eax + 0x2u;  // 0078E081 add eax, 0x02
    Push(c, c.eax);  // 0078E084 push eax
    CallAt(c, 0x0078C630, 0x0078E08A);  // 0078E085 call 0x0078C630
    goto loc_0078E09A;  // 0078E08A jmp 0x0078E09A
loc_0078E08C:
    c.eax = R32(c.esi + 0x20u);  // 0078E08C mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_0078E09A;  // 0078E091 jnb 0x0078E09A
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 0078E093 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 0078E097 mov [esi+0x20], ecx
loc_0078E09A:
    c.eax = R32(c.esi + 0x20u);  // 0078E09A mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 0078E09D mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 0078E0A0 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 0078E0A3 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 0078E0A5 sub edx, eax
    c.edx = c.edx - 1u;  // 0078E0A7 dec edx
    c.ebx = c.edx * 4;  // 0078E0A8 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 0078E0AF mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 0078E0B2 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 0078E0B8 mov [esp+0x10], edx
    if (ua == ub) goto loc_0078E196;  // 0078E0BC jz 0x0078E196
loc_0078E0C2:
    c.eax = R32(c.edi + 0x8u);  // 0078E0C2 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 0078E0C5 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0078E0C8 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 0078E0CD and eax, ebp
    if (c.eax == c.edx) {  // 0078E0D1 jnz 0x0078E0DA
        c.edi = R32(c.edi);  // 0078E0D3 mov edi, [edi]
        goto loc_0078E17C;  // 0078E0D5 jmp 0x0078E17C
    }
    c.ebp = R32(c.edi);  // 0078E0DA mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0078E152;  // 0078E0DF jz 0x0078E152
    c.ecx = R32(c.esi + 0x14u);  // 0078E0E1 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 0078E0E4 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 0078E0E8 mov eax, edx
    if (ua != ub) goto loc_0078E10A;  // 0078E0EA jnz 0x0078E10A
    c.esp = c.esp;  // 0078E0EC lea esp, [esp]
loc_0078E0F0:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 0078E0F2 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 0078E0F5 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 0078E0F8 mov [ecx], ebp
    if (ua == 0) goto loc_0078E10A;  // 0078E0FA jz 0x0078E10A
    c.ecx = R32(c.esi + 0x14u);  // 0078E0FC mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 0078E0FF dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 0078E100 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 0078E105 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_0078E0F0;  // 0078E108 jz 0x0078E0F0
loc_0078E10A:
    c.ebx = R32(c.esi + 0x8u);  // 0078E10A mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 0078E10D lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 0078E112 jz 0x0078E11F
        Push(c, 0x0u);  // 0078E114 push 0x00
        CallAt(c, 0x0078BF10, 0x0078E11B);  // 0078E116 call 0x0078BF10
        c.edx = R32(c.esp + 0x10u);  // 0078E11B mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 0078E11F mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 0078E122 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 0078E124 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 0078E127 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 0078E129 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 0078E12C mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 0078E12E mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 0078E131 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 0078E134 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 0078E137 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 0078E13A mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 0078E13D mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 0078E140 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 0078E143 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 0078E146 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 0078E149 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 0078E14C lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 0078E150 mov [ecx], eax
loc_0078E152:
    c.eax = R32(c.esi + 0x24u);  // 0078E152 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_0078E175;  // 0078E157 jnb 0x0078E175
    c.esp = c.esp;  // 0078E159 lea esp, [esp]
loc_0078E160:
    c.ecx = R32(c.esi + 0x14u);  // 0078E160 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 0078E163 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 0078E169 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_0078E175;  // 0078E16C jnz 0x0078E175
    c.eax = c.eax - 1u;  // 0078E16E dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 0078E171 mov [ecx], edi
    if (ua < ub) goto loc_0078E160;  // 0078E173 jb 0x0078E160
loc_0078E175:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0078E196;  // 0078E178 jz 0x0078E196
    c.edi = c.ebp;  // 0078E17A mov edi, ebp
loc_0078E17C:
    c.eax = R32(c.esi + 0x14u);  // 0078E17C mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 0078E17F lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 0078E186 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 0078E18C lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_0078E0C2;  // 0078E190 jnz 0x0078E0C2
loc_0078E196:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 0078E196 inc [esi+0x24]
loc_0078E199:
    c.ebp = R32(c.esp + 0x1Cu);  // 0078E199 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 0078E19D mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 0078E1A0 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 0078E1A3 mov edi, [esi+0x24]
    c.eax = c.edx;  // 0078E1A6 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0078E1A8 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 0078E1AD and eax, ecx
    if (c.edi <= c.eax) {  // 0078E1B1 jnbe 0x0078E1BC
        c.ecx = c.ecx >> 1u;  // 0078E1B3 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 0078E1B5 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 0078E1B8 sub edi, ecx
        c.eax = c.eax + c.edi;  // 0078E1BA add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 0078E1BC mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 0078E1BF lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 0078E1C6 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 0078E1CA mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 0078E1CE lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_0078E1E9;  // 0078E1D3 jz 0x0078E1E9
loc_0078E1D5:
    c.edi = R32(c.edi + 0x4u);  // 0078E1D5 mov edi, [edi+0x04]
    if (R32(c.edi + 0x8u) <= c.edx) goto loc_0078E259;  // 0078E1DB jbe 0x0078E259
    c.eax = R32(c.esi + 0x14u);  // 0078E1DD mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 0078E1E0 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0078E1E3 add eax, ebx
    if (c.edi != c.ecx) goto loc_0078E1D5;  // 0078E1E7 jnz 0x0078E1D5
loc_0078E1E9:
    c.edx = R32(c.edi + 0x4u);  // 0078E1E9 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 0078E1EC push ebp
    Push(c, c.edx);  // 0078E1ED push edx
    c.ecx = c.esi + 0x4u;  // 0078E1EE lea ecx, [esi+0x04]
    Push(c, c.edi);  // 0078E1F1 push edi
    CallAt(c, 0x0078D7A0, 0x0078E1F7);  // 0078E1F2 call 0x0078D7A0
    Push(c, 0x1u);  // 0078E1F7 push 0x01
    c.ecx = c.esi + 0x4u;  // 0078E1F9 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 0078E1FC mov ebp, eax
    CallAt(c, 0x0078BF10, 0x0078E203);  // 0078E1FE call 0x0078BF10
    W32(c.edi + 0x4u, c.ebp);  // 0078E203 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 0078E206 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 0078E209 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 0078E20B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0078E20E mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 0078E211 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 0078E214 add eax, ebx
    if (c.edi != c.edx) goto loc_0078E247;  // 0078E218 jnz 0x0078E247
    c.ebx = c.ebx;  // 0078E21A lea ebx, [ebx]
loc_0078E220:
    c.eax = R32(c.esi + 0x14u);  // 0078E220 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 0078E223 add eax, ebx
    W32(c.eax, c.ecx);  // 0078E225 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 0078E227 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_0078E247;  // 0078E22D jz 0x0078E247
    c.eax = c.eax - 1u;  // 0078E22F dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 0078E230 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 0078E234 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 0078E23B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0078E23E mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0078E241 add eax, ebx
    if (c.edi == c.edx) goto loc_0078E220;  // 0078E245 jz 0x0078E220
loc_0078E247:
    c.eax = R32(c.esp + 0x18u);  // 0078E247 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 0078E24B pop edi
    c.esi = Pop(c);  // 0078E24C pop esi
    c.ebp = Pop(c);  // 0078E24D pop ebp
    W32(c.eax, c.ecx);  // 0078E24E mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 0078E250 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 0078E254 pop ebx
    c.ecx = Pop(c);  // 0078E255 pop ecx
    return Ret(c, 0x8);  // 0078E256 ret 0x08
loc_0078E259:
    if (R32(c.edi+0x08u) >= c.edx) goto loc_0078E25F;  // 0078E259 jnb 0x0078E25F (reached only from 0078E1DB jbe 0x0078E259 after cmp [edi+0x08], edx)
    c.edi = R32(c.edi);  // 0078E25B mov edi, [edi]
    goto loc_0078E1E9;  // 0078E25D jmp 0x0078E1E9
loc_0078E25F:
    c.eax = R32(c.esp + 0x18u);  // 0078E25F mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 0078E263 mov [eax], edi
    c.edi = Pop(c);  // 0078E265 pop edi
    c.esi = Pop(c);  // 0078E266 pop esi
    c.ebp = Pop(c);  // 0078E267 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 0078E268 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 0078E26C pop ebx
    c.ecx = Pop(c);  // 0078E26D pop ecx
    return Ret(c, 0x8);  // 0078E26E ret 0x08
}

// BroLvl_buchholz_SetGoalFromDefaults (0075FFA0): a piece of FUN_004ed830 (+0x310); the entity's fields 0x56AED3DA and 0xCC045C84 passed to 0x922B8C and 0x922B24; calls ScrField_Default_56AED3DA, ScrField_Default_CC045C84; the script interface's 0x922B8C, 0x922B24 (the same code as BroLvl_kasspass_SetGoalFromDefaults, 0x004EDB40, of KASSPASS)
void BroLvl_buchholz_SetGoalFromDefaults(X86Context& c) {
    Push(c, c.esi);  // 0075FFA0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0075FFA1 mov esi, [esp+0x08]
    Push(c, c.ecx);  // 0075FFA5 push ecx
    c.eax = c.esp;  // 0075FFA6 mov eax, esp
    W32(c.eax, c.esi);  // 0075FFA8 mov [eax], esi
    CallAt(c, 0x00129E30, 0x0075FFAF);  // 0075FFAA call 0x00129E30
    c.eax = R32(c.eax);  // 0075FFAF mov eax, [eax]
    Push(c, c.eax);  // 0075FFB1 push eax
    Push(c, c.esi);  // 0075FFB2 push esi
    CallAt(c, R32(0x922B8Cu), 0x0075FFB9);  // 0075FFB3 call [0x00922B8C]
    c.esp = c.esp + 0x8u;  // 0075FFB9 add esp, 0x08
    c.eax = c.esp;  // 0075FFBC mov eax, esp
    W32(c.eax, c.esi);  // 0075FFBE mov [eax], esi
    CallAt(c, 0x0012A2C0, 0x0075FFC5);  // 0075FFC0 call 0x0012A2C0
    c.edx = R32(c.eax);  // 0075FFC5 mov edx, [eax]
    c.esp = c.esp - 0x8u;  // 0075FFC7 sub esp, 0x08
    c.ecx = c.esp;  // 0075FFCA mov ecx, esp
    W32(c.ecx, c.edx);  // 0075FFCC mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0075FFCE mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0075FFD1 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0075FFD4 mov [ecx+0x04], edx
    Push(c, c.esi);  // 0075FFD7 push esi
    W32(c.ecx + 0x8u, c.eax);  // 0075FFD8 mov [ecx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x0075FFE1);  // 0075FFDB call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 0075FFE1 add esp, 0x10
    c.esi = Pop(c);  // 0075FFE4 pop esi
    return Ret(c);  // 0075FFE5 ret
}

// BroLvl_buchholz_MuzzleFlashShot (00761410): random checks (0x922188), the fx at tag_flash (0x92261C) and a shot from the tag's position (0x922B20, 0x922414, 0x922268); the texts tag_flash; calls ScriptString_FromText, ScriptString_Release, ScriptString_FromRep; the script interface's 0x922188, 0x92261C, 0x922B20, 0x922414, 0x922268; an SEH frame (the same code as BroLvl_tunisia_MuzzleFlashShot, 0x004B69F0, of TUNISIA)
void BroLvl_buchholz_MuzzleFlashShot(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 00761410 push 0xFFFFFFFF
    Push(c, 0x367AB6u);  // 00761412 push 0x367AB6
    c.eax = R32(c.fs_base);  // 00761417 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076141D push eax
    W32(c.fs_base, c.esp);  // 0076141E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 00761425 sub esp, 0x60
    Push(c, c.ebx);  // 00761428 push ebx
    Push(c, c.esi);  // 00761429 push esi
    Push(c, c.edi);  // 0076142A push edi
    c.esi = R32(c.esp + 0x80u);  // 0076142B mov esi, [esp+0x80]
    Push(c, 0x6730AE8u);  // 00761432 push 0x6730AE8
    c.ebx = 0u;  // 00761437 xor ebx, ebx
    Push(c, c.esi);  // 00761439 push esi
    W32(c.esp + 0x7Cu, c.ebx);  // 0076143A mov [esp+0x7C], ebx
    CallAt(c, R32(0x922188u), 0x00761444);  // 0076143E call [0x00922188]
    Push(c, 0xA79D83C5u);  // 00761444 push 0xA79D83C5
    Push(c, c.esi);  // 00761449 push esi
    CallAt(c, R32(0x922188u), 0x00761450);  // 0076144A call [0x00922188]
    LoadSS(c, 0, R32(0x922EB8u));  // 00761450 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x98u);  // 00761458 mov eax, [esp+0x98]
    c.esp = c.esp + 0x10u;  // 0076145F add esp, 0x10
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00761464 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0076146A movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00761470 movss [esp+0x20], xmm0
    if (ua != ub) {  // 00761476 jz 0x007614BB
        c.eax = c.esp + 0x88u;  // 00761478 lea eax, [esp+0x88]
        Push(c, c.eax);  // 0076147F push eax
        c.ecx = c.esp + 0x28u;  // 00761480 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 00761484 push ecx
        Push(c, c.esi);  // 00761485 push esi
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00761486 movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0076148C movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00761492 movss [esp+0x38], xmm0
        CallAt(c, R32(0x92261Cu), 0x0076149E);  // 00761498 call [0x0092261C]
        c.edx = R32(c.esp + 0x30u);  // 0076149E mov edx, [esp+0x30]
        c.eax = R32(c.esp + 0x34u);  // 007614A2 mov eax, [esp+0x34]
        c.ecx = R32(c.esp + 0x38u);  // 007614A6 mov ecx, [esp+0x38]
        c.esp = c.esp + 0xCu;  // 007614AA add esp, 0x0C
        W32(c.esp + 0x18u, c.edx);  // 007614AD mov [esp+0x18], edx
        W32(c.esp + 0x1Cu, c.eax);  // 007614B1 mov [esp+0x1C], eax
        W32(c.esp + 0x20u, c.ecx);  // 007614B5 mov [esp+0x20], ecx
        goto loc_0076152D;  // 007614B9 jmp 0x0076152D
    }
    Push(c, 0x838A28u);  // 007614BB push 0x838A28
    c.ecx = c.esp + 0x84u;  // 007614C0 lea ecx, [esp+0x84]
    CallAt(c, 0x0011EB50, 0x007614CC);  // 007614C7 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 007614CC movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x80u;  // 007614D4 lea edx, [esp+0x80]
    Push(c, c.edx);  // 007614DB push edx
    c.eax = c.esp + 0x28u;  // 007614DC lea eax, [esp+0x28]
    Push(c, c.eax);  // 007614E0 push eax
    Push(c, c.esi);  // 007614E1 push esi
    W8(c.esp + 0x80u, uint8_t(0x1u));  // 007614E2 mov byte ptr [esp+0x80], 0x01
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 007614EA movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 007614F0 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 007614F6 movss [esp+0x38], xmm0
    CallAt(c, R32(0x92261Cu), 0x00761502);  // 007614FC call [0x0092261C]
    c.ecx = R32(c.esp + 0x30u);  // 00761502 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 00761506 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 0076150A mov eax, [esp+0x38]
    W32(c.esp + 0x24u, c.ecx);  // 0076150E mov [esp+0x24], ecx
    c.esp = c.esp + 0xCu;  // 00761512 add esp, 0x0C
    c.ecx = c.esp + 0x80u;  // 00761515 lea ecx, [esp+0x80]
    W32(c.esp + 0x1Cu, c.edx);  // 0076151C mov [esp+0x1C], edx
    W32(c.esp + 0x20u, c.eax);  // 00761520 mov [esp+0x20], eax
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 00761524 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0076152D);  // 00761528 call 0x0011D640
loc_0076152D:
    LoadSS(c, 0, R32(0x922EB8u));  // 0076152D movss xmm0, dword ptr [0x00922EB8]
    LoadSS(c, 1, R32(c.esp + 0x8Cu));  // 00761535 movss xmm1, dword ptr [esp+0x8C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00761541 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00761545 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0076154B movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00761551 movss [esp+0x14], xmm0
    if (EvenParity(ua & ub)) goto loc_00761581;  // 00761557 jp 0x00761581
    LoadSS(c, 1, R32(c.esp + 0x90u));  // 00761559 movss xmm1, dword ptr [esp+0x90]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00761565 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00761581;  // 00761569 jp 0x00761581
    LoadSS(c, 1, R32(c.esp + 0x94u));  // 0076156B movss xmm1, dword ptr [esp+0x94]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00761577 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00761613;  // 0076157B jnp 0x00761613
loc_00761581:
    c.edi = R32(c.esp + 0x84u);  // 00761581 mov edi, [esp+0x84]
    c.ecx = c.esp + 0x3Cu;  // 00761588 lea ecx, [esp+0x3C]
    Push(c, c.edi);  // 0076158C push edi
    Push(c, c.ecx);  // 0076158D push ecx
    CallAt(c, R32(0x922B20u), 0x00761594);  // 0076158E call [0x00922B20]
    c.edx = R32(c.eax);  // 00761594 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00761596 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 00761599 mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x8u);  // 0076159D mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 007615A0 movss xmm2, dword ptr [esp+0x2C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x94u));  // 007615A6 addss xmm2, [esp+0x94]
    W32(c.esp + 0x30u, c.ecx);  // 007615AF mov [esp+0x30], ecx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 007615B3 movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x98u));  // 007615B9 addss xmm1, [esp+0x98]
    W32(c.esp + 0x34u, c.edx);  // 007615C2 mov [esp+0x34], edx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 007615C6 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x9Cu));  // 007615CC addss xmm0, [esp+0x9C]
    W32(c.esp + 0x94u, c.xmm[2].u[0]);  // 007615D5 movss [esp+0x94], xmm2
    c.eax = R32(c.esp + 0x94u);  // 007615DE mov eax, [esp+0x94]
    W32(c.esp + 0x98u, c.xmm[1].u[0]);  // 007615E5 movss [esp+0x98], xmm1
    c.ecx = R32(c.esp + 0x98u);  // 007615EE mov ecx, [esp+0x98]
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 007615F5 movss [esp+0x9C], xmm0
    c.edx = R32(c.esp + 0x9Cu);  // 007615FE mov edx, [esp+0x9C]
    W32(c.esp + 0x14u, c.eax);  // 00761605 mov [esp+0x14], eax
    W32(c.esp + 0x18u, c.ecx);  // 00761609 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 0076160D mov [esp+0x1C], edx
    goto loc_0076163D;  // 00761611 jmp 0x0076163D
loc_00761613:
    c.edi = R32(c.esp + 0x84u);  // 00761613 mov edi, [esp+0x84]
    c.eax = c.esp + 0x8Cu;  // 0076161A lea eax, [esp+0x8C]
    Push(c, c.edi);  // 00761621 push edi
    Push(c, c.eax);  // 00761622 push eax
    CallAt(c, R32(0x922B20u), 0x00761629);  // 00761623 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00761629 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 0076162B mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 0076162F mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 00761632 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 00761636 mov eax, [eax+0x08]
    W32(c.esp + 0x1Cu, c.eax);  // 00761639 mov [esp+0x1C], eax
loc_0076163D:
    LoadSS(c, 0, R32(0x922EB8u));  // 0076163D movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x8u;  // 00761645 add esp, 0x08
    Push(c, c.ebx);  // 00761648 push ebx
    c.ecx = c.esp + 0x6Cu;  // 00761649 lea ecx, [esp+0x6C]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0076164D movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00761653 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00761659 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.ebx);  // 0076165F mov [esp+0x5C], ebx
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00761663 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00761669 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0076166F movss [esp+0x68], xmm0
    CallAt(c, 0x0011D5D0, 0x0076167A);  // 00761675 call 0x0011D5D0
    Push(c, c.esi);  // 0076167A push esi
    Push(c, c.ebx);  // 0076167B push ebx
    c.ecx = c.esp + 0x14u;  // 0076167C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00761680 push ecx
    c.edx = c.esp + 0x24u;  // 00761681 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00761685 push edx
    c.eax = c.esp + 0x58u;  // 00761686 lea eax, [esp+0x58]
    Push(c, c.eax);  // 0076168A push eax
    W8(c.esp + 0x88u, uint8_t(0x2u));  // 0076168B mov byte ptr [esp+0x88], 0x02
    CallAt(c, R32(0x922414u), 0x00761699);  // 00761693 call [0x00922414]
    c.ecx = R32(c.esp + 0x60u);  // 00761699 mov ecx, [esp+0x60]
    c.edx = R32(c.esp + 0x64u);  // 0076169D mov edx, [esp+0x64]
    c.eax = R32(c.esp + 0x68u);  // 007616A1 mov eax, [esp+0x68]
    W32(c.esp + 0x44u, c.ecx);  // 007616A5 mov [esp+0x44], ecx
    c.ecx = c.esp + 0x50u;  // 007616A9 lea ecx, [esp+0x50]
    Push(c, c.edi);  // 007616AD push edi
    Push(c, c.ecx);  // 007616AE push ecx
    W32(c.esp + 0x50u, c.edx);  // 007616AF mov [esp+0x50], edx
    W32(c.esp + 0x54u, c.eax);  // 007616B3 mov [esp+0x54], eax
    CallAt(c, R32(0x922B20u), 0x007616BD);  // 007616B7 call [0x00922B20]
    c.edx = R32(c.eax);  // 007616BD mov edx, [eax]
    W32(c.esp + 0xA8u, c.edx);  // 007616BF mov [esp+0xA8], edx
    c.ecx = R32(c.eax + 0x4u);  // 007616C6 mov ecx, [eax+0x04]
    W32(c.esp + 0xACu, c.ecx);  // 007616C9 mov [esp+0xAC], ecx
    c.edx = R32(c.eax + 0x8u);  // 007616D0 mov edx, [eax+0x08]
    c.eax = c.esp + 0xA8u;  // 007616D3 lea eax, [esp+0xA8]
    Push(c, c.eax);  // 007616DA push eax
    c.ecx = c.esp + 0x50u;  // 007616DB lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 007616DF push ecx
    W32(c.esp + 0xB8u, c.edx);  // 007616E0 mov [esp+0xB8], edx
    CallAt(c, R32(0x922268u), 0x007616ED);  // 007616E7 call [0x00922268]
    x87_push(c, double(F(0x83ED04u)));  // 007616ED fld [0x0083ED04]
    c.esi = R32(c.esp + 0xA0u);  // 007616F3 mov esi, [esp+0xA0]
    c.esp = c.esp + 0x24u;  // 007616FA add esp, 0x24
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 007616FD fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 007616FF fstp st0
    c.ecx = c.esp + 0x68u;  // 00761701 lea ecx, [esp+0x68]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 00761705 mov byte ptr [esp+0x74], bl
    if (da > db) {  // 00761709 jbe 0x00761710
        W8(c.esi, uint8_t(0x1u));  // 0076170B mov byte ptr [esi], 0x01
        goto loc_00761712;  // 0076170E jmp 0x00761712
    }
    W8(c.esi, uint8_t((c.ebx & 0xFF)));  // 00761710 mov byte ptr [esi], bl
loc_00761712:
    CallAt(c, 0x0011D640, 0x00761717);  // 00761712 call 0x0011D640
    c.ecx = c.esp + 0x88u;  // 00761717 lea ecx, [esp+0x88]
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 0076171E mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076172B);  // 00761726 call 0x0011D640
    c.ecx = R32(c.esp + 0x6Cu);  // 0076172B mov ecx, [esp+0x6C]
    c.edi = Pop(c);  // 0076172F pop edi
    c.eax = c.esi;  // 00761730 mov eax, esi
    c.esi = Pop(c);  // 00761732 pop esi
    W32(c.fs_base, c.ecx);  // 00761733 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0076173A pop ebx
    c.esp = c.esp + 0x6Cu;  // 0076173B add esp, 0x6C
    return Ret(c);  // 0076173E ret
}

// BroLvl_buchholz_SetGoalAndCall9228D4 (00761B10): 0x922B90 and 0x9228D4 on the entity; the script interface's 0x922B90, 0x9228D4 (the same code as BroLvl_kasspass_SetGoalAndCall9228D4, 0x004ED830, of KASSPASS)
void BroLvl_buchholz_SetGoalAndCall9228D4(X86Context& c) {
    Push(c, c.esi);  // 00761B10 push esi
    c.esi = R32(c.esp + 0x8u);  // 00761B11 mov esi, [esp+0x08]
    Push(c, c.esi);  // 00761B15 push esi
    CallAt(c, R32(0x922B90u), 0x00761B1C);  // 00761B16 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 00761B1C add esp, 0x04
    if (int32_t(c.eax) > 0) {  // 00761B21 jle 0x00761B2D
        Push(c, c.esi);  // 00761B23 push esi
        CallAt(c, R32(0x9228D4u), 0x00761B2A);  // 00761B24 call [0x009228D4]
        c.esp = c.esp + 0x4u;  // 00761B2A add esp, 0x04
    }
    c.esi = Pop(c);  // 00761B2D pop esi
    return Ret(c);  // 00761B2E ret
}

// BroLvl_buchholz_SetEntFlag4000000 (00761DD0): calls the script interface's GScr_SetEntFlag4000000 (5 times) (the same code as BroLvl_buchholz_SetEntFlag4000000, 0x00761D60, of BUCHHOLZ) (the same code as BroLvl_buchholz_SetEntFlag4000000, 0x00761DD0, of BUCHHOLZ) (the same code as BroLvl_buchholz_SetEntFlag4000000, 0x00761DD0, of BUCHHOLZ)
void BroLvl_buchholz_SetEntFlag4000000(X86Context& c) {
    c.eax = R32(0x922078u);  // 00761DD0 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x870u);  // 00761DD5 mov ecx, [eax+0x870]
    Push(c, c.ecx);  // 00761DDB push ecx
    CallAt(c, R32(0x922A44u), 0x00761DE2);  // 00761DDC call [0x00922A44]
    c.edx = R32(0x922078u);  // 00761DE2 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x874u);  // 00761DE8 mov eax, [edx+0x874]
    Push(c, c.eax);  // 00761DEE push eax
    CallAt(c, R32(0x922A44u), 0x00761DF5);  // 00761DEF call [0x00922A44]
    c.ecx = R32(0x922078u);  // 00761DF5 mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x8D0u);  // 00761DFB mov edx, [ecx+0x8D0]
    Push(c, c.edx);  // 00761E01 push edx
    CallAt(c, R32(0x922A44u), 0x00761E08);  // 00761E02 call [0x00922A44]
    c.eax = R32(0x922078u);  // 00761E08 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x930u);  // 00761E0D mov ecx, [eax+0x930]
    Push(c, c.ecx);  // 00761E13 push ecx
    CallAt(c, R32(0x922A44u), 0x00761E1A);  // 00761E14 call [0x00922A44]
    c.edx = R32(0x922078u);  // 00761E1A mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x868u);  // 00761E20 mov eax, [edx+0x868]
    Push(c, c.eax);  // 00761E26 push eax
    CallAt(c, R32(0x922A44u), 0x00761E2D);  // 00761E27 call [0x00922A44]
    c.esp = c.esp + 0x14u;  // 00761E2D add esp, 0x14
    return Ret(c);  // 00761E30 ret
}

// BroLvl_buchholz_LocationalTraceSurface (00761E70): calls the script interface's GScr_LocationalTraceSurface; in an SEH frame, its script strings released (the same code as BroLvl_omaheach_LocationalTraceSurface, 0x00699EE0, of OMAHEACH) (the same code as BroLvl_buchholz_LocationalTraceSurface, 0x00761E70, of BUCHHOLZ) (the same code as BroLvl_buchholz_LocationalTraceSurface, 0x00761E70, of BUCHHOLZ)
void BroLvl_buchholz_LocationalTraceSurface(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00761E70 push 0xFFFFFFFF
    Push(c, 0x367B66u);  // 00761E72 push 0x367B66
    c.eax = R32(c.fs_base);  // 00761E77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00761E7D push eax
    W32(c.fs_base, c.esp);  // 00761E7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 00761E85 sub esp, 0x30
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 00761E88 movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EEACu));  // 00761E8E addss xmm0, [0x0083EEAC]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EC28u);  // 00761E96 subss xmm0, [0x0083EC28]
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 00761E9E movss xmm1, dword ptr [esp+0x48]
    LoadSS(c, 2, R32(c.esp + 0x44u));  // 00761EA4 movss xmm2, dword ptr [esp+0x44]
    Push(c, c.esi);  // 00761EAA push esi
    c.esi = 0u;  // 00761EAB xor esi, esi
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00761EAD movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00761EB3 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 00761EBB push esi
    c.ecx = c.esp + 0x34u;  // 00761EBC lea ecx, [esp+0x34]
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 00761EC0 movss [esp+0x08], xmm2
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 00761EC6 movss [esp+0x0C], xmm1
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00761ECC movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00761ED2 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00761ED8 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.esi);  // 00761EDE mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00761EE2 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00761EE8 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00761EEE movss [esp+0x30], xmm0
    CallAt(c, 0x0011D5D0, 0x00761EF9);  // 00761EF4 call 0x0011D5D0
    Push(c, c.esi);  // 00761EF9 push esi
    Push(c, c.esi);  // 00761EFA push esi
    c.eax = c.esp + 0xCu;  // 00761EFB lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00761EFF push eax
    c.ecx = c.esp + 0x54u;  // 00761F00 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 00761F04 push ecx
    c.edx = c.esp + 0x20u;  // 00761F05 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00761F09 push edx
    W32(c.esp + 0x50u, c.esi);  // 00761F0A mov [esp+0x50], esi
    CallAt(c, R32(0x922414u), 0x00761F14);  // 00761F0E call [0x00922414]
    c.esi = R32(c.esp + 0x58u);  // 00761F14 mov esi, [esp+0x58]
    c.ecx = R32(c.esp + 0x28u);  // 00761F18 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 00761F1C mov edx, [esp+0x2C]
    c.eax = c.esi;  // 00761F20 mov eax, esi
    W32(c.eax, c.ecx);  // 00761F22 mov [eax], ecx
    c.ecx = R32(c.esp + 0x30u);  // 00761F24 mov ecx, [esp+0x30]
    W32(c.eax + 0x4u, c.edx);  // 00761F28 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 00761F2B mov [eax+0x08], ecx
    c.esp = c.esp + 0x14u;  // 00761F2E add esp, 0x14
    c.ecx = c.esp + 0x30u;  // 00761F31 lea ecx, [esp+0x30]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 00761F35 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00761F42);  // 00761F3D call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 00761F42 mov ecx, [esp+0x34]
    c.eax = c.esi;  // 00761F46 mov eax, esi
    c.esi = Pop(c);  // 00761F48 pop esi
    W32(c.fs_base, c.ecx);  // 00761F49 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x3Cu;  // 00761F50 add esp, 0x3C
    return Ret(c);  // 00761F53 ret
}

// LevelScript_kasserine_pass_AnimHandles_buchholz_e9_drones (007630C0): (key in ecx, out* in eax, value in edx) the kasspass_e9_drones anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_kasspass_e9_drones, 0x004ECDC0, of KASSPASS)
void LevelScript_kasserine_pass_AnimHandles_buchholz_e9_drones(X86Context& c) {
    if (c.ecx <= 0xC33EA50Cu) {  // 007630C6 jnbe 0x007631A6
        if (c.ecx != 0xC33EA50Cu) {  // 007630CC jz 0x0076318B
            if (c.ecx <= 0x5BB240B0u) {  // 007630D8 jnbe 0x00763141
                if (c.ecx != 0x5BB240B0u) {  // 007630DA jz 0x00763126
                    if (c.ecx != 0x48873823u) {  // 007630E2 jz 0x0076310B
                        if (c.ecx != 0x53A82C30u) goto loc_00763219;  // 007630EA jnz 0x00763219
                        if (c.eax != 0) {  // 007630F2 jz 0x00763102
                            c.ecx = R32(0x8CC860u);  // 007630F4 mov ecx, [0x008CC860]
                            W32(c.eax, c.ecx);  // 007630FA mov [eax], ecx
                            c.eax = R32(0x8CC860u);  // 007630FC mov eax, [0x008CC860]
                            return Ret(c);  // 00763101 ret
                        }
                        W32(0x8CC860u, c.edx);  // 00763102 mov [0x008CC860], edx
                        c.eax = c.edx;  // 00763108 mov eax, edx
                        return Ret(c);  // 0076310A ret
                    }
                    if (c.eax != 0) {  // 0076310D jz 0x0076311D
                        c.edx = R32(0x8CC884u);  // 0076310F mov edx, [0x008CC884]
                        W32(c.eax, c.edx);  // 00763115 mov [eax], edx
                        c.eax = R32(0x8CC884u);  // 00763117 mov eax, [0x008CC884]
                        return Ret(c);  // 0076311C ret
                    }
                    W32(0x8CC884u, c.edx);  // 0076311D mov [0x008CC884], edx
                    c.eax = c.edx;  // 00763123 mov eax, edx
                    return Ret(c);  // 00763125 ret
                }
                if (c.eax != 0) {  // 00763128 jz 0x00763138
                    c.ecx = R32(0x8CC86Cu);  // 0076312A mov ecx, [0x008CC86C]
                    W32(c.eax, c.ecx);  // 00763130 mov [eax], ecx
                    c.eax = R32(0x8CC86Cu);  // 00763132 mov eax, [0x008CC86C]
                    return Ret(c);  // 00763137 ret
                }
                W32(0x8CC86Cu, c.edx);  // 00763138 mov [0x008CC86C], edx
                c.eax = c.edx;  // 0076313E mov eax, edx
                return Ret(c);  // 00763140 ret
            }
            if (c.ecx != 0x657409D5u) {  // 00763147 jz 0x00763170
                if (c.ecx != 0x6FF18F05u) goto loc_00763219;  // 0076314F jnz 0x00763219
                if (c.eax != 0) {  // 00763157 jz 0x00763167
                    c.edx = R32(0x8CC83Cu);  // 00763159 mov edx, [0x008CC83C]
                    W32(c.eax, c.edx);  // 0076315F mov [eax], edx
                    c.eax = R32(0x8CC83Cu);  // 00763161 mov eax, [0x008CC83C]
                    return Ret(c);  // 00763166 ret
                }
                W32(0x8CC83Cu, c.edx);  // 00763167 mov [0x008CC83C], edx
                c.eax = c.edx;  // 0076316D mov eax, edx
                return Ret(c);  // 0076316F ret
            }
            if (c.eax != 0) {  // 00763172 jz 0x00763182
                c.ecx = R32(0x8CC878u);  // 00763174 mov ecx, [0x008CC878]
                W32(c.eax, c.ecx);  // 0076317A mov [eax], ecx
                c.eax = R32(0x8CC878u);  // 0076317C mov eax, [0x008CC878]
                return Ret(c);  // 00763181 ret
            }
            W32(0x8CC878u, c.edx);  // 00763182 mov [0x008CC878], edx
            c.eax = c.edx;  // 00763188 mov eax, edx
            return Ret(c);  // 0076318A ret
        }
        if (c.eax != 0) {  // 0076318D jz 0x0076319D
            c.edx = R32(0x8CC854u);  // 0076318F mov edx, [0x008CC854]
            W32(c.eax, c.edx);  // 00763195 mov [eax], edx
            c.eax = R32(0x8CC854u);  // 00763197 mov eax, [0x008CC854]
            return Ret(c);  // 0076319C ret
        }
        W32(0x8CC854u, c.edx);  // 0076319D mov [0x008CC854], edx
        c.eax = c.edx;  // 007631A3 mov eax, edx
        return Ret(c);  // 007631A5 ret
    }
    if (c.ecx <= 0xF66FEAC6u) {  // 007631AC jnbe 0x00763211
        if (c.ecx != 0xF66FEAC6u) {  // 007631AE jz 0x007631F6
            if (c.ecx != 0xD12710F5u) {  // 007631B6 jz 0x007631DB
                if (c.ecx != 0xE85066F7u) goto loc_00763219;  // 007631BE jnz 0x00763219
                if (c.eax != 0) {  // 007631C2 jz 0x007631D2
                    c.ecx = R32(0x8CC89Cu);  // 007631C4 mov ecx, [0x008CC89C]
                    W32(c.eax, c.ecx);  // 007631CA mov [eax], ecx
                    c.eax = R32(0x8CC89Cu);  // 007631CC mov eax, [0x008CC89C]
                    return Ret(c);  // 007631D1 ret
                }
                W32(0x8CC89Cu, c.edx);  // 007631D2 mov [0x008CC89C], edx
                c.eax = c.edx;  // 007631D8 mov eax, edx
                return Ret(c);  // 007631DA ret
            }
            if (c.eax != 0) {  // 007631DD jz 0x007631ED
                c.edx = R32(0x8CC890u);  // 007631DF mov edx, [0x008CC890]
                W32(c.eax, c.edx);  // 007631E5 mov [eax], edx
                c.eax = R32(0x8CC890u);  // 007631E7 mov eax, [0x008CC890]
                return Ret(c);  // 007631EC ret
            }
            W32(0x8CC890u, c.edx);  // 007631ED mov [0x008CC890], edx
            c.eax = c.edx;  // 007631F3 mov eax, edx
            return Ret(c);  // 007631F5 ret
        }
        if (c.eax != 0) {  // 007631F8 jz 0x00763208
            c.ecx = R32(0x8CC848u);  // 007631FA mov ecx, [0x008CC848]
            W32(c.eax, c.ecx);  // 00763200 mov [eax], ecx
            c.eax = R32(0x8CC848u);  // 00763202 mov eax, [0x008CC848]
            return Ret(c);  // 00763207 ret
        }
        W32(0x8CC848u, c.edx);  // 00763208 mov [0x008CC848], edx
        c.eax = c.edx;  // 0076320E mov eax, edx
        return Ret(c);  // 00763210 ret
    }
    if (c.ecx == 0xF77F71A3u) goto loc_0076321C;  // 00763217 jz 0x0076321C
loc_00763219:
    c.eax = 0u;  // 00763219 xor eax, eax
    return Ret(c);  // 0076321B ret
loc_0076321C:
    if (c.eax != 0) {  // 0076321E jz 0x0076322E
        c.edx = R32(0x8CC830u);  // 00763220 mov edx, [0x008CC830]
        W32(c.eax, c.edx);  // 00763226 mov [eax], edx
        c.eax = R32(0x8CC830u);  // 00763228 mov eax, [0x008CC830]
        return Ret(c);  // 0076322D ret
    }
    W32(0x8CC830u, c.edx);  // 0076322E mov [0x008CC830], edx
    c.eax = c.edx;  // 00763234 mov eax, edx
    return Ret(c);  // 00763236 ret
}

// LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_BUCHHOLZ (007632E0): (key in ecx, out* in eax, value in edx) the howitzer_m2a1 anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1, 0x004ED000, of KASSPASS)
void LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_BUCHHOLZ(X86Context& c) {
    if (c.ecx != 0x3BD74874u) {  // 007632E6 jz 0x007632EB
        c.eax = 0u;  // 007632E8 xor eax, eax
        return Ret(c);  // 007632EA ret
    }
    if (c.eax != 0) {  // 007632ED jz 0x007632FD
        c.ecx = R32(0x8CC8D8u);  // 007632EF mov ecx, [0x008CC8D8]
        W32(c.eax, c.ecx);  // 007632F5 mov [eax], ecx
        c.eax = R32(0x8CC8D8u);  // 007632F7 mov eax, [0x008CC8D8]
        return Ret(c);  // 007632FC ret
    }
    W32(0x8CC8D8u, c.edx);  // 007632FD mov [0x008CC8D8], edx
    c.eax = c.edx;  // 00763303 mov eax, edx
    return Ret(c);  // 00763305 ret
}

// ScrField_h226a4d8b_BUCHHOLZ (00763630): the entity's key table field 0x9A6E4D8A set to a vector; calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetVector (the same code as ScrField_h226a4d8b_LIBEATOR, 0x0056ADA0, of LIBEATOR)
void ScrField_h226a4d8b_BUCHHOLZ(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00763630 mov eax, [esp+0x04]
    c.esp = c.esp - 0xCu;  // 00763634 sub esp, 0x0C
    Push(c, c.esi);  // 00763637 push esi
    Push(c, c.eax);  // 00763638 push eax
    CallAt(c, 0x0011DB20, 0x0076363E);  // 00763639 call 0x0011DB20
    c.esi = c.eax;  // 0076363E mov esi, eax
    c.esp = c.esp + 0x4u;  // 00763640 add esp, 0x04
    if (c.esi == 0) {  // 00763645 jnz 0x0076364C
        c.esi = 0x922E94u;  // 00763647 mov esi, 0x922E94
    }
    Push(c, 0x9A6E4D8Au);  // 0076364C push 0x9A6E4D8A
    c.ecx = c.esi;  // 00763651 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00763658);  // 00763653 call 0x0011DB70
    if (c.eax == 0) {  // 0076365A jnz 0x00763687
        LoadSS(c, 0, R32(0x922EB8u));  // 0076365C movss xmm0, dword ptr [0x00922EB8]
        c.ecx = c.esp + 0x4u;  // 00763664 lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 00763668 push ecx
        Push(c, 0x9A6E4D8Au);  // 00763669 push 0x9A6E4D8A
        c.ecx = c.esi;  // 0076366E mov ecx, esi
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00763670 movss [esp+0x0C], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00763676 movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0076367C movss [esp+0x14], xmm0
        CallAt(c, 0x005B41B0, 0x00763687);  // 00763682 call 0x005B41B0
    }
    c.eax = R32(c.eax);  // 00763687 mov eax, [eax]
    c.esi = Pop(c);  // 00763689 pop esi
    c.esp = c.esp + 0xCu;  // 0076368A add esp, 0x0C
    return Ret(c);  // 0076368D ret
}

// ScrField_hefb05f93_BUCHHOLZ (00763770): the entity's key table field 0xD83409 set; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as ScrField_hefb05f93_TUNISIA, 0x004BABD0, of TUNISIA)
void ScrField_hefb05f93_BUCHHOLZ(X86Context& c) {
    Push(c, c.ecx);  // 00763770 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00763771 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00763775 push esi
    Push(c, c.eax);  // 00763776 push eax
    CallAt(c, 0x0011DB20, 0x0076377C);  // 00763777 call 0x0011DB20
    c.esi = c.eax;  // 0076377C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0076377E add esp, 0x04
    if (c.esi == 0) {  // 00763783 jnz 0x0076378A
        c.esi = 0x922E94u;  // 00763785 mov esi, 0x922E94
    }
    Push(c, 0xD83409u);  // 0076378A push 0xD83409
    c.ecx = c.esi;  // 0076378F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00763796);  // 00763791 call 0x0011DB70
    if (c.eax == 0) {  // 00763798 jnz 0x007637B9
        LoadSS(c, 0, R32(0x922EACu));  // 0076379A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 007637A2 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 007637A8 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 007637AC push ecx
        Push(c, 0xD83409u);  // 007637AD push 0xD83409
        c.ecx = c.esi;  // 007637B2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x007637B9);  // 007637B4 call 0x0011EA10
    }
    c.esi = Pop(c);  // 007637B9 pop esi
    c.ecx = Pop(c);  // 007637BA pop ecx
    return Ret(c);  // 007637BB ret
}

// ScrField_fire_sound_IsDefined_BUCHHOLZ (00763CB0): calls ScrIface_Jump9E8, ScriptKeyTable_GetStringCopy, ScriptString_Release; the script interface's 0x922214 (the same code as ScrField_fire_sound_IsDefined_KASSPASS, 0x004F31B0, of KASSPASS)
void ScrField_fire_sound_IsDefined_BUCHHOLZ(X86Context& c) {
    Push(c, c.ecx);  // 00763CB0 push ecx
    Push(c, c.edi);  // 00763CB1 push edi
    c.edi = R32(c.esp + 0xCu);  // 00763CB2 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 00763CB6 push edi
    CallAt(c, R32(0x922214u), 0x00763CBD);  // 00763CB7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00763CBD add esp, 0x04
    if (c.eax != 0) {  // 00763CC2 jz 0x00763CD1
        Push(c, c.edi);  // 00763CC4 push edi
        CallAt(c, 0x0011DB20, 0x00763CCA);  // 00763CC5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00763CCA add esp, 0x04
        if (c.eax != 0) goto loc_00763CD9;  // 00763CCF jnz 0x00763CD9
    }
    W8(c.esi, uint8_t(0x0u));  // 00763CD1 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 00763CD4 mov eax, esi
    c.edi = Pop(c);  // 00763CD6 pop edi
    c.ecx = Pop(c);  // 00763CD7 pop ecx
    return Ret(c);  // 00763CD8 ret
loc_00763CD9:
    Push(c, 0x3D396AD0u);  // 00763CD9 push 0x3D396AD0
    c.ecx = c.esp + 0x8u;  // 00763CDE lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00763CE2 push ecx
    c.ecx = c.eax;  // 00763CE3 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x00763CEA);  // 00763CE5 call 0x0052BD10
    SetLow8(c.edx, (R32(c.eax) != 0x0u) ? 1u : 0u);  // 00763CED setnz dl
    c.ecx = c.esp + 0x4u;  // 00763CF0 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 00763CF4 mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00763CFB);  // 00763CF6 call 0x0011D640
    c.eax = c.esi;  // 00763CFB mov eax, esi
    c.edi = Pop(c);  // 00763CFD pop edi
    c.ecx = Pop(c);  // 00763CFE pop ecx
    return Ret(c);  // 00763CFF ret
}

// ScrField_h226a4d8b_BUCHHOLZ_763D00 (00763D00): the entity's key table field 0x4DEF1E4 set to a vector; calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetVector (the same code as ScrField_h226a4d8b_LIBEATOR, 0x0056ADA0, of LIBEATOR)
void ScrField_h226a4d8b_BUCHHOLZ_763D00(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00763D00 mov eax, [esp+0x04]
    c.esp = c.esp - 0xCu;  // 00763D04 sub esp, 0x0C
    Push(c, c.esi);  // 00763D07 push esi
    Push(c, c.eax);  // 00763D08 push eax
    CallAt(c, 0x0011DB20, 0x00763D0E);  // 00763D09 call 0x0011DB20
    c.esi = c.eax;  // 00763D0E mov esi, eax
    c.esp = c.esp + 0x4u;  // 00763D10 add esp, 0x04
    if (c.esi == 0) {  // 00763D15 jnz 0x00763D1C
        c.esi = 0x922E94u;  // 00763D17 mov esi, 0x922E94
    }
    Push(c, 0x4DEF1E4u);  // 00763D1C push 0x4DEF1E4
    c.ecx = c.esi;  // 00763D21 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00763D28);  // 00763D23 call 0x0011DB70
    if (c.eax == 0) {  // 00763D2A jnz 0x00763D57
        LoadSS(c, 0, R32(0x922EB8u));  // 00763D2C movss xmm0, dword ptr [0x00922EB8]
        c.ecx = c.esp + 0x4u;  // 00763D34 lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 00763D38 push ecx
        Push(c, 0x4DEF1E4u);  // 00763D39 push 0x4DEF1E4
        c.ecx = c.esi;  // 00763D3E mov ecx, esi
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00763D40 movss [esp+0x0C], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00763D46 movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00763D4C movss [esp+0x14], xmm0
        CallAt(c, 0x005B41B0, 0x00763D57);  // 00763D52 call 0x005B41B0
    }
    c.eax = R32(c.eax);  // 00763D57 mov eax, [eax]
    c.esi = Pop(c);  // 00763D59 pop esi
    c.esp = c.esp + 0xCu;  // 00763D5A add esp, 0x0C
    return Ret(c);  // 00763D5D ret
}

// BroLvl_buchholz_AnimCallByNames (00763F00): (a, b) both names hashed (Scr_HashName) and passed with 0 to BroLvl_prologue_AnimCallByType; the result made a mask (-1 when it is not 0) and anded with the first hash (the same code as BroLvl_prologue_AnimCallByNames, 0x0041BA00, of PROLOGUE)
void BroLvl_buchholz_AnimCallByNames(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00763F00 sub esp, 0x08
    c.eax = R32(c.esp + 0xCu);  // 00763F03 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 00763F07 push esi
    Push(c, c.eax);  // 00763F08 push eax
    c.ecx = c.esp + 0xCu;  // 00763F09 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00763F0D push ecx
    W32(c.esp + 0xCu, 0x0u);  // 00763F0E mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D890, 0x00763F1B);  // 00763F16 call 0x0011D890
    c.edx = R32(c.esp + 0x1Cu);  // 00763F1B mov edx, [esp+0x1C]
    c.esi = R32(c.eax);  // 00763F1F mov esi, [eax]
    Push(c, c.edx);  // 00763F21 push edx
    c.eax = c.esp + 0x14u;  // 00763F22 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00763F26 push eax
    CallAt(c, 0x0011D890, 0x00763F2C);  // 00763F27 call 0x0011D890
    c.eax = R32(c.eax);  // 00763F2C mov eax, [eax]
    Push(c, 0x0u);  // 00763F2E push 0x00
    c.ecx = c.esp + 0x18u;  // 00763F30 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00763F34 push ecx
    Push(c, c.eax);  // 00763F35 push eax
    Push(c, c.esi);  // 00763F36 push esi
    CallAt(c, 0x00763310, 0x00763F3C);  // 00763F37 call 0x00763310
    c.ecx = R32(c.esp + 0x24u);  // 00763F3C mov ecx, [esp+0x24]
    c.esp = c.esp + 0x20u;  // 00763F40 add esp, 0x20
    c.eax = 0u - c.eax;  // 00763F43 neg eax
    c.eax = c.eax != 0 ? 0xFFFFFFFFu : 0u;  // 00763F45 sbb eax, eax (the carry of the neg: the value was not 0)
    c.eax = c.eax & c.ecx;  // 00763F47 and eax, ecx
    c.esi = Pop(c);  // 00763F49 pop esi
    c.esp = c.esp + 0x8u;  // 00763F4A add esp, 0x08
    return Ret(c);  // 00763F4D ret
}

// BroLvl_buchholz_SetKeyField_BEE60 (00765F50): a piece of FUN_004bed20 (+0x140); a key table field of the entity set (ScriptKeyTable_Find, KeyTable_Set); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as BroLvl_tunisia_SetKeyField_BEE60, 0x004BEE60, of TUNISIA)
void BroLvl_buchholz_SetKeyField_BEE60(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00765F50 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00765F54 push esi
    Push(c, c.eax);  // 00765F55 push eax
    CallAt(c, 0x0011DB20, 0x00765F5B);  // 00765F56 call 0x0011DB20
    c.esi = c.eax;  // 00765F5B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00765F5D add esp, 0x04
    if (c.esi == 0) {  // 00765F62 jnz 0x00765F69
        c.esi = 0x922E94u;  // 00765F64 mov esi, 0x922E94
    }
    Push(c, 0x9AF3E4C4u);  // 00765F69 push 0x9AF3E4C4
    c.ecx = c.esi;  // 00765F6E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00765F75);  // 00765F70 call 0x0011DB70
    if (c.eax == 0) {  // 00765F77 jnz 0x00765F86
        Push(c, c.eax);  // 00765F79 push eax
        Push(c, 0x9AF3E4C4u);  // 00765F7A push 0x9AF3E4C4
        c.ecx = c.esi;  // 00765F7F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00765F86);  // 00765F81 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00765F86 pop esi
    return Ret(c);  // 00765F87 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00769EB0) { decomp::BroLvl_buchholz_AxisDefaultsGoal(ctx); }
DECOMP_FUNC(00769FD0) { decomp::BroLvl_buchholz_TankHatchSpawner_Tail(ctx); }
DECOMP_FUNC(0076C030) { decomp::BroLvl_buchholz_Event9PanzerIV_Thread(ctx); }
DECOMP_FUNC(0076CFB0) { decomp::BroLvl_buchholz_OpenBarnDoorsForTankB(ctx); }
DECOMP_FUNC(0076D0F0) { decomp::BroLvl_buchholz_SetHealthThread(ctx); }
DECOMP_FUNC(0076D540) { decomp::BroLvl_buchholz_ArrayCopyLoopB(ctx); }
DECOMP_FUNC(0076D59D) { decomp::BroLvl_buchholz_ArrayCopyLoopB_Loop(ctx); }
DECOMP_FUNC(0076EE70) { decomp::BroLvl_buchholz_FakeTarget(ctx); }
DECOMP_FUNC(0076F2E0) { decomp::BroLvl_buchholz_KeyArrayGoal_Check(ctx); }
DECOMP_FUNC(0076F870) { decomp::BroLvl_buchholz_FieldB527D7F6Remove(ctx); }
DECOMP_FUNC(00774D70) { decomp::BroScr_SetWheelSmokeFxCall_BUCHHOLZ(ctx); }
DECOMP_FUNC(00774DE0) { decomp::BroScr_SetWheelSmokeFxCall_BUCHHOLZ_774DE0(ctx); }
DECOMP_FUNC(00779800) { decomp::BroLvl_buchholz_FlakGunCrew_Threads(ctx); }
DECOMP_FUNC(0078A010) { decomp::LevelScript_buchholz_ModuleEntry(ctx); }
DECOMP_FUNC(0078A810) { decomp::AeThreadFunctor5_ent_ent_f_f_b_Invoke_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078AC10) { decomp::AeThreadFunctor6_ent_str_str_f_b_str_BUCHHOLZ_Dtor(ctx); }
DECOMP_FUNC(0078B000) { decomp::BroLvl_liberator_AssignVec3Array_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078B560) { decomp::HashMap_LowerBound_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078B59D) { decomp::HashMap_LowerBound_BUCHHOLZ_Loop(ctx); }
DECOMP_FUNC(0078B600) { decomp::HashMap_Find_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078B63D) { decomp::HashMap_Find_BUCHHOLZ_Loop(ctx); }
DECOMP_FUNC(0077A590) { decomp::BroLvl_buchholz_ScriptChainThread(ctx); }
DECOMP_FUNC(0078B8BE) { decomp::std_list_BuyNodeKeyArray_Catch_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078BAE0) { decomp::std_vector_InsertN4_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078BC51) { decomp::std_vector_InsertN4_Catch_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078BC5D) { decomp::std_vector_InsertN4_BUCHHOLZ_InPlace(ctx); }
DECOMP_FUNC(0078C150) { decomp::std_vector_InsertN4_BUCHHOLZ_78C150(ctx); }
DECOMP_FUNC(0078C2C1) { decomp::std_vector_InsertN4_Catch_BUCHHOLZ_78C2C1(ctx); }
DECOMP_FUNC(0078C2CD) { decomp::std_vector_InsertN4_BUCHHOLZ_InPlace_78C2CD(ctx); }
DECOMP_FUNC(0078C409) { decomp::std_vector_ConstructN4_Catch_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078C489) { decomp::std_vector_ConstructN4_Catch_BUCHHOLZ_78C489(ctx); }
DECOMP_FUNC(0078C4D0) { decomp::std_list_InsertRange_BUCHHOLZ_78C4D0(ctx); }
DECOMP_FUNC(0078C535) { decomp::std_list_InsertRange_Catch_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078C580) { decomp::std_list_InsertRange_BUCHHOLZ_78C580(ctx); }
DECOMP_FUNC(0078C5E5) { decomp::std_list_InsertRange_Catch_BUCHHOLZ_78C5E5(ctx); }
DECOMP_FUNC(0078C7A0) { decomp::HashMap_CopyFrom_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078C86C) { decomp::HashMap_CopyFrom_Catch_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078CA20) { decomp::HashMap_CopyFrom_BUCHHOLZ_78CA20(ctx); }
DECOMP_FUNC(0078CAEC) { decomp::HashMap_CopyFrom_Catch_BUCHHOLZ_78CAEC(ctx); }
DECOMP_FUNC(0078D040) { decomp::HashMap_InsertSigned_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078D6F8) { decomp::AllocAndConstruct_Catch_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078D788) { decomp::AllocAndConstruct_Catch_BUCHHOLZ_78D788(ctx); }
DECOMP_FUNC(0078D818) { decomp::AllocAndConstruct_Catch_BUCHHOLZ_78D818(ctx); }
DECOMP_FUNC(0078DB78) { decomp::AllocAndConstruct_Catch_BUCHHOLZ_78DB78(ctx); }
DECOMP_FUNC(0078DDE0) { decomp::HashMap_Insert_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078E030) { decomp::HashMap_Insert_BUCHHOLZ_78E030(ctx); }
DECOMP_FUNC(0075FFA0) { decomp::BroLvl_buchholz_SetGoalFromDefaults(ctx); }
DECOMP_FUNC(00761410) { decomp::BroLvl_buchholz_MuzzleFlashShot(ctx); }
DECOMP_FUNC(00761B10) { decomp::BroLvl_buchholz_SetGoalAndCall9228D4(ctx); }
DECOMP_FUNC(00761DD0) { decomp::BroLvl_buchholz_SetEntFlag4000000(ctx); }
DECOMP_FUNC(00761E70) { decomp::BroLvl_buchholz_LocationalTraceSurface(ctx); }
DECOMP_FUNC(007630C0) { decomp::LevelScript_kasserine_pass_AnimHandles_buchholz_e9_drones(ctx); }
DECOMP_FUNC(007632E0) { decomp::LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_BUCHHOLZ(ctx); }
DECOMP_FUNC(00763630) { decomp::ScrField_h226a4d8b_BUCHHOLZ(ctx); }
DECOMP_FUNC(00763770) { decomp::ScrField_hefb05f93_BUCHHOLZ(ctx); }
DECOMP_FUNC(00763CB0) { decomp::ScrField_fire_sound_IsDefined_BUCHHOLZ(ctx); }
DECOMP_FUNC(00763D00) { decomp::ScrField_h226a4d8b_BUCHHOLZ_763D00(ctx); }
DECOMP_FUNC(00763F00) { decomp::BroLvl_buchholz_AnimCallByNames(ctx); }
DECOMP_FUNC(00765F50) { decomp::BroLvl_buchholz_SetKeyField_BEE60(ctx); }
