// script / KASSRINE mission section, agent 2 round 44: kassrine level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_kasserine_Ev02Buddies (0053F700): calls DynArray_Resize, the script interface's GScr_GetEntArray ("ev02_buddy0"), DynArray_Resize (2 times), the script interface's GScr_ForceSpawn, DynArray_Resize (2 times), ScrWait_NotifyName ("finished spawning"), DynArray_Resize, the script interface's ScrEnt_SetHealth, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetNode ("targetname", "ev02_buddies_goto_node0"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetEntArray ("pvt_kelly"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's GScr_GetEntArray ("pvt_bloomfield"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's GScr_GetNode ("targetname", "ev02_kelly_goto_node"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "ev02_bloomfield_goto_node"), the script interface's GScr_SetGoalPosFromNode, the script interface's Ent_Set29C (2 times), DynArray_Resize, the script interface's ScrActor_SetInt_1308, DynArray_Resize, the script interface's ScrActor_SetInt_1308 (3 times), the script interface's Scr_QueueNotify, Scr_WaitTill, the script interface's GScr_GetEntArray ("ev02_cavalry"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's ScrEnt_SetHealth, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_GetHealth, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev02_cavalry_bazooker"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's ScrEnt_SetHealth, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_GetHealth, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x5BD86D7C); sets to 1 the byte +0x2C of an object it holds (the level object for a notify); threads of BroScr_MagicBulletShield; in an SEH frame, its script strings released
void BroLvl_kasserine_Ev02Buddies(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0053F700 push 0xFFFFFFFF
    Push(c, 0x34A512u);  // 0053F702 push 0x34A512
    c.eax = R32(c.fs_base);  // 0053F707 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053F70D push eax
    W32(c.fs_base, c.esp);  // 0053F70E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0053F715 sub esp, 0x14
    Push(c, c.ebx);  // 0053F718 push ebx
    Push(c, c.ebp);  // 0053F719 push ebp
    Push(c, c.esi);  // 0053F71A push esi
    c.ebx = 0u;  // 0053F71B xor ebx, ebx
    Push(c, c.edi);  // 0053F71D push edi
    W32(c.esp + 0x14u, c.ebx);  // 0053F71E mov [esp+0x14], ebx
    c.esi = 0u;  // 0053F722 xor esi, esi
loc_0053F724:
    c.ebp = R32(0x921E04u);  // 0053F724 mov ebp, [0x00921E04]
    c.eax = R32(c.ebp + 0x88Cu);  // 0053F72A mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 0053F730 add ebp, 0x884
    if (c.esi >= c.eax) {  // 0053F738 jb 0x0053F749
        c.eax = c.esi + 0x4u;  // 0053F73A lea eax, [esi+0x04]
        Push(c, c.eax);  // 0053F73D push eax
        c.ecx = c.esi + 0x1u;  // 0053F73E lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0053F741 push ecx
        c.ecx = c.ebp;  // 0053F742 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0053F749);  // 0053F744 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0053F749 mov eax, [ebp]
    c.edi = c.esi * 4;  // 0053F74C lea edi, [esi*4]
    c.edx = R32(c.eax + c.edi * 1);  // 0053F753 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0053F756 add eax, edi
    Push(c, c.edx);  // 0053F758 push edx
    CallAt(c, R32(0x922214u), 0x0053F75F);  // 0053F759 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0053F75F add esp, 0x04
    if (c.eax == 0) {  // 0053F764 jnz 0x0053F873
        Push(c, c.esi);  // 0053F76A push esi
        c.eax = c.esp + 0x20u;  // 0053F76B lea eax, [esp+0x20]
        Push(c, 0x803818u);  // 0053F76F push 0x803818
        Push(c, c.eax);  // 0053F774 push eax
        CallAt(c, 0x0011A7D0, 0x0053F77A);  // 0053F775 call 0x0011A7D0
        Push(c, c.ebx);  // 0053F77A push ebx
        Push(c, c.ebx);  // 0053F77B push ebx
        Push(c, c.ebx);  // 0053F77C push ebx
        Push(c, 0xD786B4Cu);  // 0053F77D push 0xD786B4C
        Push(c, c.eax);  // 0053F782 push eax
        W32(c.esp + 0x4Cu, c.ebx);  // 0053F783 mov [esp+0x4C], ebx
        CallAt(c, R32(0x9221C4u), 0x0053F78D);  // 0053F787 call [0x009221C4]
        c.ebp = R32(0x921E04u);  // 0053F78D mov ebp, [0x00921E04]
        c.ebp = c.ebp + 0x884u;  // 0053F793 add ebp, 0x884
        c.ebx = c.eax;  // 0053F799 mov ebx, eax
        c.eax = R32(c.ebp + 0x8u);  // 0053F79B mov eax, [ebp+0x08]
        c.esp = c.esp + 0x20u;  // 0053F79E add esp, 0x20
        if (c.esi >= c.eax) {  // 0053F7A3 jb 0x0053F7B4
            c.ecx = c.esi + 0x4u;  // 0053F7A5 lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 0053F7A8 push ecx
            c.edx = c.esi + 0x1u;  // 0053F7A9 lea edx, [esi+0x01]
            Push(c, c.edx);  // 0053F7AC push edx
            c.ecx = c.ebp;  // 0053F7AD mov ecx, ebp
            CallAt(c, 0x00015A90, 0x0053F7B4);  // 0053F7AF call 0x00015A90
        }
        c.eax = R32(c.ebp);  // 0053F7B4 mov eax, [ebp]
        c.eax = c.eax + c.edi;  // 0053F7B7 add eax, edi
        c.ecx = c.esp + 0x1Cu;  // 0053F7B9 lea ecx, [esp+0x1C]
        W32(c.eax, c.ebx);  // 0053F7BD mov [eax], ebx
        W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0053F7BF mov dword ptr [esp+0x2C], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0053F7CC);  // 0053F7C7 call 0x0011D640
        c.ebp = R32(0x921E04u);  // 0053F7CC mov ebp, [0x00921E04]
        c.eax = R32(c.ebp + 0x88Cu);  // 0053F7D2 mov eax, [ebp+0x88C]
        c.ebp = c.ebp + 0x884u;  // 0053F7D8 add ebp, 0x884
        if (c.esi >= c.eax) {  // 0053F7E0 jb 0x0053F7F1
            c.eax = c.esi + 0x4u;  // 0053F7E2 lea eax, [esi+0x04]
            Push(c, c.eax);  // 0053F7E5 push eax
            c.ecx = c.esi + 0x1u;  // 0053F7E6 lea ecx, [esi+0x01]
            Push(c, c.ecx);  // 0053F7E9 push ecx
            c.ecx = c.ebp;  // 0053F7EA mov ecx, ebp
            CallAt(c, 0x00015A90, 0x0053F7F1);  // 0053F7EC call 0x00015A90
        }
        c.eax = R32(c.ebp);  // 0053F7F1 mov eax, [ebp]
        c.eax = c.eax + c.edi;  // 0053F7F4 add eax, edi
        c.eax = R32(c.eax);  // 0053F7F6 mov eax, [eax]
        Push(c, 0x0u);  // 0053F7F8 push 0x00
        Push(c, c.eax);  // 0053F7FA push eax
        CallAt(c, R32(0x922520u), 0x0053F801);  // 0053F7FB call [0x00922520]
        c.ebp = R32(0x921E04u);  // 0053F801 mov ebp, [0x00921E04]
        c.ebp = c.ebp + 0x884u;  // 0053F807 add ebp, 0x884
        c.ebx = c.eax;  // 0053F80D mov ebx, eax
        c.eax = R32(c.ebp + 0x8u);  // 0053F80F mov eax, [ebp+0x08]
        c.esp = c.esp + 0x8u;  // 0053F812 add esp, 0x08
        if (c.esi >= c.eax) {  // 0053F817 jb 0x0053F828
            c.edx = c.esi + 0x4u;  // 0053F819 lea edx, [esi+0x04]
            Push(c, c.edx);  // 0053F81C push edx
            c.eax = c.esi + 0x1u;  // 0053F81D lea eax, [esi+0x01]
            Push(c, c.eax);  // 0053F820 push eax
            c.ecx = c.ebp;  // 0053F821 mov ecx, ebp
            CallAt(c, 0x00015A90, 0x0053F828);  // 0053F823 call 0x00015A90
        }
        c.eax = R32(c.ebp);  // 0053F828 mov eax, [ebp]
        c.eax = c.eax + c.edi;  // 0053F82B add eax, edi
        W32(c.eax, c.ebx);  // 0053F82D mov [eax], ebx
        c.ebp = R32(0x921E04u);  // 0053F82F mov ebp, [0x00921E04]
        c.eax = R32(c.ebp + 0x88Cu);  // 0053F835 mov eax, [ebp+0x88C]
        c.ebp = c.ebp + 0x884u;  // 0053F83B add ebp, 0x884
        if (c.esi >= c.eax) {  // 0053F843 jb 0x0053F854
            c.ecx = c.esi + 0x4u;  // 0053F845 lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 0053F848 push ecx
            c.edx = c.esi + 0x1u;  // 0053F849 lea edx, [esi+0x01]
            Push(c, c.edx);  // 0053F84C push edx
            c.ecx = c.ebp;  // 0053F84D mov ecx, ebp
            CallAt(c, 0x00015A90, 0x0053F854);  // 0053F84F call 0x00015A90
        }
        c.eax = R32(c.ebp);  // 0053F854 mov eax, [ebp]
        Push(c, 0x7F6000u);  // 0053F857 push 0x7F6000
        Push(c, c.ecx);  // 0053F85C push ecx
        c.eax = c.eax + c.edi;  // 0053F85D add eax, edi
        c.eax = R32(c.eax);  // 0053F85F mov eax, [eax]
        c.ecx = c.esp;  // 0053F861 mov ecx, esp
        W32(c.esp + 0x28u, c.esp);  // 0053F863 mov [esp+0x28], esp
        W32(c.ecx, c.eax);  // 0053F867 mov [ecx], eax
        CallAt(c, 0x0011E750, 0x0053F86E);  // 0053F869 call 0x0011E750
        c.esp = c.esp + 0x8u;  // 0053F86E add esp, 0x08
        c.ebx = 0u;  // 0053F871 xor ebx, ebx
    }
    c.ebp = R32(0x921E04u);  // 0053F873 mov ebp, [0x00921E04]
    c.eax = R32(c.ebp + 0x88Cu);  // 0053F879 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 0053F87F add ebp, 0x884
    if (c.esi >= c.eax) {  // 0053F887 jb 0x0053F898
        c.ecx = c.esi + 0x4u;  // 0053F889 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0053F88C push ecx
        c.edx = c.esi + 0x1u;  // 0053F88D lea edx, [esi+0x01]
        Push(c, c.edx);  // 0053F890 push edx
        c.ecx = c.ebp;  // 0053F891 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0053F898);  // 0053F893 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0053F898 mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 0053F89B add eax, edi
    c.eax = R32(c.eax);  // 0053F89D mov eax, [eax]
    Push(c, 0x3E8u);  // 0053F89F push 0x3E8
    Push(c, c.eax);  // 0053F8A4 push eax
    CallAt(c, R32(0x922B94u), 0x0053F8AB);  // 0053F8A5 call [0x00922B94]
    c.ebp = R32(0x921E04u);  // 0053F8AB mov ebp, [0x00921E04]
    c.eax = R32(c.ebp + 0x88Cu);  // 0053F8B1 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 0053F8B7 add ebp, 0x884
    c.esp = c.esp + 0x8u;  // 0053F8BD add esp, 0x08
    if (c.esi >= c.eax) {  // 0053F8C2 jb 0x0053F8D3
        c.ecx = c.esi + 0x4u;  // 0053F8C4 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0053F8C7 push ecx
        c.edx = c.esi + 0x1u;  // 0053F8C8 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0053F8CB push edx
        c.ecx = c.ebp;  // 0053F8CC mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0053F8D3);  // 0053F8CE call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0053F8D3 mov eax, [ebp]
    c.ebp = R32(c.eax + c.edi * 1);  // 0053F8D6 mov ebp, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0053F8D9 add eax, edi
    Push(c, 0xCu);  // 0053F8DB push 0x0C
    CallAt(c, R32(0x922928u), 0x0053F8E3);  // 0053F8DD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0053F8E3 add esp, 0x04
    if (c.eax != c.ebx) {  // 0053F8E8 jz 0x0053F8FC
        W32(c.eax, 0x7F5BA0u);  // 0053F8EA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x534240u);  // 0053F8F0 mov dword ptr [eax+0x04], 0x534240
        W32(c.eax + 0x8u, c.ebp);  // 0053F8F7 mov [eax+0x08], ebp
        goto loc_0053F8FE;  // 0053F8FA jmp 0x0053F8FE
    }
    c.eax = 0u;  // 0053F8FC xor eax, eax
loc_0053F8FE:
    Push(c, c.ebx);  // 0053F8FE push ebx
    Push(c, c.eax);  // 0053F8FF push eax
    Push(c, c.ebp);  // 0053F900 push ebp
    Push(c, c.ebx);  // 0053F901 push ebx
    Push(c, c.ebx);  // 0053F902 push ebx
    Push(c, c.ebx);  // 0053F903 push ebx
    CallAt(c, R32(0x92216Cu), 0x0053F90A);  // 0053F904 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0053F90A add esp, 0x18
    Push(c, 0x82DDA8u);  // 0053F90D push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0053F912 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0053F91B);  // 0053F916 call 0x0011EB50
    Push(c, c.esi);  // 0053F91B push esi
    c.eax = c.esp + 0x1Cu;  // 0053F91C lea eax, [esp+0x1C]
    Push(c, 0x803800u);  // 0053F920 push 0x803800
    Push(c, c.eax);  // 0053F925 push eax
    W32(c.esp + 0x38u, 0x1u);  // 0053F926 mov dword ptr [esp+0x38], 0x01
    CallAt(c, 0x0011A7D0, 0x0053F933);  // 0053F92E call 0x0011A7D0
    Push(c, c.ebx);  // 0053F933 push ebx
    Push(c, c.ebx);  // 0053F934 push ebx
    c.ecx = c.esp + 0x24u;  // 0053F935 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0053F939 push ecx
    Push(c, c.eax);  // 0053F93A push eax
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 0053F93B mov byte ptr [esp+0x48], 0x02
    CallAt(c, R32(0x9221CCu), 0x0053F946);  // 0053F940 call [0x009221CC]
    c.esp = c.esp + 0x1Cu;  // 0053F946 add esp, 0x1C
    zf = c.eax == 0xFFFFFFFFu;  // 0053F949 cmp eax, 0xFFFFFFFF
    if (zf) c.eax = c.ebx;  // 0053F94C cmovz eax, ebx
    c.ecx = c.esp + 0x18u;  // 0053F94F lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.eax);  // 0053F953 mov [esp+0x14], eax
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0053F957 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D640, 0x0053F961);  // 0053F95C call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0053F961 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0053F965 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0053F972);  // 0053F96D call 0x0011D640
    c.ebp = R32(0x921E04u);  // 0053F972 mov ebp, [0x00921E04]
    c.eax = R32(c.ebp + 0x88Cu);  // 0053F978 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 0053F97E add ebp, 0x884
    if (c.esi >= c.eax) {  // 0053F986 jb 0x0053F997
        c.edx = c.esi + 0x4u;  // 0053F988 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0053F98B push edx
        c.eax = c.esi + 0x1u;  // 0053F98C lea eax, [esi+0x01]
        Push(c, c.eax);  // 0053F98F push eax
        c.ecx = c.ebp;  // 0053F990 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0053F997);  // 0053F992 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0053F997 mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 0053F99A add eax, edi
    c.eax = R32(c.eax);  // 0053F99C mov eax, [eax]
    c.ecx = c.esp + 0x14u;  // 0053F99E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0053F9A2 push ecx
    Push(c, c.eax);  // 0053F9A3 push eax
    CallAt(c, R32(0x922688u), 0x0053F9AA);  // 0053F9A4 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0053F9AA add esp, 0x08
    c.esi = c.esi + 1u;  // 0053F9AD inc esi
    c.eax = 0u;  // 0053F9AE xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x2u)) ? 1u : 0u);  // 0053F9B3 setl al
    if (c.eax != c.ebx) goto loc_0053F724;  // 0053F9B8 jnz 0x0053F724
    c.edx = R32(0x921E04u);  // 0053F9BE mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x848u);  // 0053F9C4 mov eax, [edx+0x848]
    Push(c, c.eax);  // 0053F9CA push eax
    CallAt(c, R32(0x922214u), 0x0053F9D1);  // 0053F9CB call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0053F9D1 add esp, 0x04
    if (c.eax == 0) {  // 0053F9D6 jnz 0x0053FA6A
        Push(c, 0x803768u);  // 0053F9DC push 0x803768
        c.ecx = c.esp + 0x14u;  // 0053F9E1 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x0053F9EA);  // 0053F9E5 call 0x0011EB50
        Push(c, c.ebx);  // 0053F9EA push ebx
        Push(c, c.ebx);  // 0053F9EB push ebx
        Push(c, c.ebx);  // 0053F9EC push ebx
        c.ecx = c.esp + 0x1Cu;  // 0053F9ED lea ecx, [esp+0x1C]
        Push(c, 0xD786B4Cu);  // 0053F9F1 push 0xD786B4C
        Push(c, c.ecx);  // 0053F9F6 push ecx
        W32(c.esp + 0x40u, 0x3u);  // 0053F9F7 mov dword ptr [esp+0x40], 0x03
        CallAt(c, R32(0x9221C4u), 0x0053FA05);  // 0053F9FF call [0x009221C4]
        c.edx = R32(0x921E04u);  // 0053FA05 mov edx, [0x00921E04]
        c.ebp = c.ebp | 0xFFFFFFFFu;  // 0053FA0B or ebp, 0xFFFFFFFF
        c.esp = c.esp + 0x14u;  // 0053FA0E add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 0053FA11 lea ecx, [esp+0x10]
        W32(c.edx + 0x848u, c.eax);  // 0053FA15 mov [edx+0x848], eax
        W32(c.esp + 0x2Cu, c.ebp);  // 0053FA1B mov [esp+0x2C], ebp
        CallAt(c, 0x0011D640, 0x0053FA24);  // 0053FA1F call 0x0011D640
        c.eax = R32(0x921E04u);  // 0053FA24 mov eax, [0x00921E04]
        c.eax = R32(c.eax + 0x848u);  // 0053FA29 mov eax, [eax+0x848]
        Push(c, c.ebx);  // 0053FA2F push ebx
        Push(c, c.eax);  // 0053FA30 push eax
        CallAt(c, R32(0x922520u), 0x0053FA37);  // 0053FA31 call [0x00922520]
        c.ecx = R32(0x921E04u);  // 0053FA37 mov ecx, [0x00921E04]
        c.esp = c.esp + 0x8u;  // 0053FA3D add esp, 0x08
        W32(c.ecx + 0x848u, c.eax);  // 0053FA40 mov [ecx+0x848], eax
        c.edx = R32(0x921E04u);  // 0053FA46 mov edx, [0x00921E04]
        Push(c, 0x7F6000u);  // 0053FA4C push 0x7F6000
        Push(c, c.ecx);  // 0053FA51 push ecx
        c.ecx = R32(c.edx + 0x848u);  // 0053FA52 mov ecx, [edx+0x848]
        c.eax = c.esp;  // 0053FA58 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 0053FA5A mov [esp+0x28], esp
        W32(c.eax, c.ecx);  // 0053FA5E mov [eax], ecx
        CallAt(c, 0x0011E750, 0x0053FA65);  // 0053FA60 call 0x0011E750
        c.esp = c.esp + 0x8u;  // 0053FA65 add esp, 0x08
        goto loc_0053FA6D;  // 0053FA68 jmp 0x0053FA6D
    }
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0053FA6A or ebp, 0xFFFFFFFF
loc_0053FA6D:
    c.edx = R32(0x921E04u);  // 0053FA6D mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x860u);  // 0053FA73 mov eax, [edx+0x860]
    Push(c, c.eax);  // 0053FA79 push eax
    CallAt(c, R32(0x922214u), 0x0053FA80);  // 0053FA7A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0053FA80 add esp, 0x04
    if (c.eax == 0) {  // 0053FA85 jnz 0x0053FB14
        Push(c, 0x802BD0u);  // 0053FA8B push 0x802BD0
        c.ecx = c.esp + 0x14u;  // 0053FA90 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x0053FA99);  // 0053FA94 call 0x0011EB50
        Push(c, c.ebx);  // 0053FA99 push ebx
        Push(c, c.ebx);  // 0053FA9A push ebx
        Push(c, c.ebx);  // 0053FA9B push ebx
        c.ecx = c.esp + 0x1Cu;  // 0053FA9C lea ecx, [esp+0x1C]
        Push(c, 0xD786B4Cu);  // 0053FAA0 push 0xD786B4C
        Push(c, c.ecx);  // 0053FAA5 push ecx
        W32(c.esp + 0x40u, 0x4u);  // 0053FAA6 mov dword ptr [esp+0x40], 0x04
        CallAt(c, R32(0x9221C4u), 0x0053FAB4);  // 0053FAAE call [0x009221C4]
        c.edx = R32(0x921E04u);  // 0053FAB4 mov edx, [0x00921E04]
        c.esp = c.esp + 0x14u;  // 0053FABA add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 0053FABD lea ecx, [esp+0x10]
        W32(c.edx + 0x860u, c.eax);  // 0053FAC1 mov [edx+0x860], eax
        W32(c.esp + 0x2Cu, c.ebp);  // 0053FAC7 mov [esp+0x2C], ebp
        CallAt(c, 0x0011D640, 0x0053FAD0);  // 0053FACB call 0x0011D640
        c.eax = R32(0x921E04u);  // 0053FAD0 mov eax, [0x00921E04]
        c.eax = R32(c.eax + 0x860u);  // 0053FAD5 mov eax, [eax+0x860]
        Push(c, c.ebx);  // 0053FADB push ebx
        Push(c, c.eax);  // 0053FADC push eax
        CallAt(c, R32(0x922520u), 0x0053FAE3);  // 0053FADD call [0x00922520]
        c.ecx = R32(0x921E04u);  // 0053FAE3 mov ecx, [0x00921E04]
        c.esp = c.esp + 0x8u;  // 0053FAE9 add esp, 0x08
        W32(c.ecx + 0x860u, c.eax);  // 0053FAEC mov [ecx+0x860], eax
        c.edx = R32(0x921E04u);  // 0053FAF2 mov edx, [0x00921E04]
        Push(c, 0x7F6000u);  // 0053FAF8 push 0x7F6000
        Push(c, c.ecx);  // 0053FAFD push ecx
        c.ecx = R32(c.edx + 0x860u);  // 0053FAFE mov ecx, [edx+0x860]
        c.eax = c.esp;  // 0053FB04 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 0053FB06 mov [esp+0x28], esp
        W32(c.eax, c.ecx);  // 0053FB0A mov [eax], ecx
        CallAt(c, 0x0011E750, 0x0053FB11);  // 0053FB0C call 0x0011E750
        c.esp = c.esp + 0x8u;  // 0053FB11 add esp, 0x08
    }
    Push(c, 0x82DDA8u);  // 0053FB14 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0053FB19 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0053FB22);  // 0053FB1D call 0x0011EB50
    Push(c, 0x8037E8u);  // 0053FB22 push 0x8037E8
    c.ecx = c.esp + 0x1Cu;  // 0053FB27 lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, 0x5u);  // 0053FB2B mov dword ptr [esp+0x30], 0x05
    CallAt(c, 0x0011EB50, 0x0053FB38);  // 0053FB33 call 0x0011EB50
    Push(c, c.ebx);  // 0053FB38 push ebx
    Push(c, c.ebx);  // 0053FB39 push ebx
    c.edx = c.esp + 0x24u;  // 0053FB3A lea edx, [esp+0x24]
    Push(c, c.edx);  // 0053FB3E push edx
    c.eax = c.esp + 0x24u;  // 0053FB3F lea eax, [esp+0x24]
    Push(c, c.eax);  // 0053FB43 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x6u));  // 0053FB44 mov byte ptr [esp+0x3C], 0x06
    CallAt(c, R32(0x9221CCu), 0x0053FB4F);  // 0053FB49 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0053FB4F add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x10u, c.eax);  // 0053FB54 mov [esp+0x10], eax
    if (ua == ub) {  // 0053FB58 jnz 0x0053FB5E
        W32(c.esp + 0x10u, c.ebx);  // 0053FB5A mov [esp+0x10], ebx
    }
    c.ecx = R32(0x921E04u);  // 0053FB5E mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x848u);  // 0053FB64 mov eax, [ecx+0x848]
    c.edx = c.esp + 0x10u;  // 0053FB6A lea edx, [esp+0x10]
    Push(c, c.edx);  // 0053FB6E push edx
    Push(c, c.eax);  // 0053FB6F push eax
    CallAt(c, R32(0x922688u), 0x0053FB76);  // 0053FB70 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0053FB76 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0053FB79 lea ecx, [esp+0x18]
    W8(c.esp + 0x2Cu, uint8_t(0x5u));  // 0053FB7D mov byte ptr [esp+0x2C], 0x05
    CallAt(c, 0x0011D640, 0x0053FB87);  // 0053FB82 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0053FB87 lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.ebp);  // 0053FB8B mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0053FB94);  // 0053FB8F call 0x0011D640
    Push(c, 0x82DDA8u);  // 0053FB94 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0053FB99 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0053FBA2);  // 0053FB9D call 0x0011EB50
    c.ebx = 0x7u;  // 0053FBA2 mov ebx, 0x07
    Push(c, 0x8037CCu);  // 0053FBA7 push 0x8037CC
    c.ecx = c.esp + 0x1Cu;  // 0053FBAC lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, c.ebx);  // 0053FBB0 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x0053FBB9);  // 0053FBB4 call 0x0011EB50
    Push(c, 0x0u);  // 0053FBB9 push 0x00
    Push(c, 0x0u);  // 0053FBBB push 0x00
    c.eax = c.esp + 0x18u;  // 0053FBBD lea eax, [esp+0x18]
    Push(c, c.eax);  // 0053FBC1 push eax
    c.ecx = c.esp + 0x24u;  // 0053FBC2 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0053FBC6 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x8u));  // 0053FBC7 mov byte ptr [esp+0x3C], 0x08
    CallAt(c, R32(0x9221CCu), 0x0053FBD2);  // 0053FBCC call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0053FBD2 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x1Cu, c.eax);  // 0053FBD7 mov [esp+0x1C], eax
    if (ua == ub) {  // 0053FBDB jnz 0x0053FBE5
        W32(c.esp + 0x1Cu, 0x0u);  // 0053FBDD mov dword ptr [esp+0x1C], 0x00
    }
    c.edx = R32(0x921E04u);  // 0053FBE5 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x860u);  // 0053FBEB mov eax, [edx+0x860]
    c.ecx = c.esp + 0x1Cu;  // 0053FBF1 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0053FBF5 push ecx
    Push(c, c.eax);  // 0053FBF6 push eax
    CallAt(c, R32(0x922688u), 0x0053FBFD);  // 0053FBF7 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0053FBFD add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0053FC00 lea ecx, [esp+0x18]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0053FC04 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0053FC0D);  // 0053FC08 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0053FC0D lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebp);  // 0053FC11 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0053FC1A);  // 0053FC15 call 0x0011D640
    c.edx = R32(0x921E04u);  // 0053FC1A mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x848u);  // 0053FC20 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 0053FC26 push 0x00
    Push(c, c.eax);  // 0053FC28 push eax
    CallAt(c, R32(0x92255Cu), 0x0053FC2F);  // 0053FC29 call [0x0092255C]
    c.eax = R32(0x921E04u);  // 0053FC2F mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x860u);  // 0053FC34 mov eax, [eax+0x860]
    Push(c, 0x0u);  // 0053FC3A push 0x00
    Push(c, c.eax);  // 0053FC3C push eax
    CallAt(c, R32(0x92255Cu), 0x0053FC43);  // 0053FC3D call [0x0092255C]
    c.esi = R32(0x921E04u);  // 0053FC43 mov esi, [0x00921E04]
    c.eax = R32(c.esi + 0x88Cu);  // 0053FC49 mov eax, [esi+0x88C]
    c.esi = c.esi + 0x884u;  // 0053FC4F add esi, 0x884
    c.esp = c.esp + 0x10u;  // 0053FC55 add esp, 0x10
    if (int32_t(c.eax) == 0) {  // 0053FC5A jnbe 0x0053FC67
        Push(c, 0x4u);  // 0053FC5C push 0x04
        Push(c, 0x1u);  // 0053FC5E push 0x01
        c.ecx = c.esi;  // 0053FC60 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0053FC67);  // 0053FC62 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0053FC67 mov esi, [esi]
    c.ecx = R32(c.esi);  // 0053FC69 mov ecx, [esi]
    Push(c, 0x0u);  // 0053FC6B push 0x00
    Push(c, c.ecx);  // 0053FC6D push ecx
    CallAt(c, R32(0x922D24u), 0x0053FC74);  // 0053FC6E call [0x00922D24]
    c.esi = R32(0x921E04u);  // 0053FC74 mov esi, [0x00921E04]
    c.eax = R32(c.esi + 0x88Cu);  // 0053FC7A mov eax, [esi+0x88C]
    c.esi = c.esi + 0x884u;  // 0053FC80 add esi, 0x884
    c.esp = c.esp + 0x8u;  // 0053FC86 add esp, 0x08
    if (c.eax <= 0x1u) {  // 0053FC8C jnbe 0x0053FC99
        Push(c, 0x5u);  // 0053FC8E push 0x05
        Push(c, 0x2u);  // 0053FC90 push 0x02
        c.ecx = c.esi;  // 0053FC92 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0053FC99);  // 0053FC94 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0053FC99 mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 0053FC9B mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 0053FC9E add eax, 0x04
    Push(c, 0x0u);  // 0053FCA1 push 0x00
    Push(c, c.edx);  // 0053FCA3 push edx
    CallAt(c, R32(0x922D24u), 0x0053FCAA);  // 0053FCA4 call [0x00922D24]
    c.eax = R32(0x921E04u);  // 0053FCAA mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x860u);  // 0053FCAF mov ecx, [eax+0x860]
    Push(c, 0x0u);  // 0053FCB5 push 0x00
    Push(c, c.ecx);  // 0053FCB7 push ecx
    CallAt(c, R32(0x922D24u), 0x0053FCBE);  // 0053FCB8 call [0x00922D24]
    c.edx = R32(0x921E04u);  // 0053FCBE mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x848u);  // 0053FCC4 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 0053FCCA push 0x00
    Push(c, c.eax);  // 0053FCCC push eax
    CallAt(c, R32(0x922D24u), 0x0053FCD3);  // 0053FCCD call [0x00922D24]
    c.eax = R32(0x921E04u);  // 0053FCD3 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0053FCD8 add esp, 0x18
    if (c.eax != 0) {  // 0053FCDD jz 0x0053FCE4
        c.eax = c.eax + 0x4u;  // 0053FCDF add eax, 0x04
        goto loc_0053FCE6;  // 0053FCE2 jmp 0x0053FCE6
    }
    c.eax = 0u;  // 0053FCE4 xor eax, eax
loc_0053FCE6:
    c.eax = R32(c.eax);  // 0053FCE6 mov eax, [eax]
    Push(c, 0x5BD86D7Cu);  // 0053FCE8 push 0x5BD86D7C
    Push(c, c.eax);  // 0053FCED push eax
    CallAt(c, R32(0x9221A4u), 0x0053FCF4);  // 0053FCEE call [0x009221A4]
    c.ecx = R32(0x921E04u);  // 0053FCF4 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0053FCFA add esp, 0x08
    if (c.ecx != 0) {  // 0053FCFF jz 0x0053FD06
        c.ecx = c.ecx + 0x4u;  // 0053FD01 add ecx, 0x04
        goto loc_0053FD08;  // 0053FD04 jmp 0x0053FD08
    }
    c.ecx = 0u;  // 0053FD06 xor ecx, ecx
loc_0053FD08:
    c.eax = 0x2D105F2Cu;  // 0053FD08 mov eax, 0x2D105F2C
    Push(c, c.eax);  // 0053FD0D push eax
    Push(c, c.ecx);  // 0053FD0E push ecx
    c.ecx = R32(c.ecx);  // 0053FD0F mov ecx, [ecx]
    c.eax = c.esp;  // 0053FD11 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0053FD13 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0053FD17 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0053FD1E);  // 0053FD19 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0053FD1E add esp, 0x08
    Push(c, 0x8037BCu);  // 0053FD21 push 0x8037BC
    c.ecx = c.esp + 0x20u;  // 0053FD26 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0053FD2F);  // 0053FD2A call 0x0011EB50
    Push(c, 0x0u);  // 0053FD2F push 0x00
    Push(c, 0x0u);  // 0053FD31 push 0x00
    Push(c, 0x0u);  // 0053FD33 push 0x00
    c.edx = c.esp + 0x28u;  // 0053FD35 lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0053FD39 push 0xD786B4C
    Push(c, c.edx);  // 0053FD3E push edx
    W32(c.esp + 0x40u, 0x9u);  // 0053FD3F mov dword ptr [esp+0x40], 0x09
    CallAt(c, R32(0x9221C4u), 0x0053FD4D);  // 0053FD47 call [0x009221C4]
    c.ecx = R32(0x921E04u);  // 0053FD4D mov ecx, [0x00921E04]
    W32(c.ecx + 0x86Cu, c.eax);  // 0053FD53 mov [ecx+0x86C], eax
    c.esp = c.esp + 0x14u;  // 0053FD59 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0053FD5C lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.ebp);  // 0053FD60 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0053FD69);  // 0053FD64 call 0x0011D640
    c.edx = R32(0x921E04u);  // 0053FD69 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x86Cu);  // 0053FD6F mov eax, [edx+0x86C]
    Push(c, 0x0u);  // 0053FD75 push 0x00
    Push(c, c.eax);  // 0053FD77 push eax
    CallAt(c, R32(0x922520u), 0x0053FD7E);  // 0053FD78 call [0x00922520]
    c.ecx = R32(0x921E04u);  // 0053FD7E mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0053FD84 add esp, 0x08
    W32(c.ecx + 0x86Cu, c.eax);  // 0053FD87 mov [ecx+0x86C], eax
    c.edx = R32(0x921E04u);  // 0053FD8D mov edx, [0x00921E04]
    Push(c, 0x7F6000u);  // 0053FD93 push 0x7F6000
    Push(c, c.ecx);  // 0053FD98 push ecx
    c.ecx = R32(c.edx + 0x86Cu);  // 0053FD99 mov ecx, [edx+0x86C]
    c.eax = c.esp;  // 0053FD9F mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0053FDA1 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0053FDA5 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0053FDAC);  // 0053FDA7 call 0x0011E750
    c.edx = R32(0x921E04u);  // 0053FDAC mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x86Cu);  // 0053FDB2 mov eax, [edx+0x86C]
    Push(c, 0x3E8u);  // 0053FDB8 push 0x3E8
    Push(c, c.eax);  // 0053FDBD push eax
    CallAt(c, R32(0x922B94u), 0x0053FDC4);  // 0053FDBE call [0x00922B94]
    c.ecx = R32(0x921E04u);  // 0053FDC4 mov ecx, [0x00921E04]
    c.esi = R32(c.ecx + 0x86Cu);  // 0053FDCA mov esi, [ecx+0x86C]
    Push(c, 0xCu);  // 0053FDD0 push 0x0C
    CallAt(c, R32(0x922928u), 0x0053FDD8);  // 0053FDD2 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 0053FDD8 add esp, 0x14
    if (c.eax != 0) {  // 0053FDDD jz 0x0053FDF1
        W32(c.eax, 0x7F5BA0u);  // 0053FDDF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x534240u);  // 0053FDE5 mov dword ptr [eax+0x04], 0x534240
        W32(c.eax + 0x8u, c.esi);  // 0053FDEC mov [eax+0x08], esi
        goto loc_0053FDF3;  // 0053FDEF jmp 0x0053FDF3
    }
    c.eax = 0u;  // 0053FDF1 xor eax, eax
loc_0053FDF3:
    Push(c, 0x0u);  // 0053FDF3 push 0x00
    Push(c, c.eax);  // 0053FDF5 push eax
    Push(c, c.esi);  // 0053FDF6 push esi
    Push(c, 0x0u);  // 0053FDF7 push 0x00
    Push(c, 0x0u);  // 0053FDF9 push 0x00
    Push(c, 0x0u);  // 0053FDFB push 0x00
    CallAt(c, R32(0x92216Cu), 0x0053FE03);  // 0053FDFD call [0x0092216C]
    c.edx = R32(0x921E04u);  // 0053FE03 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x86Cu);  // 0053FE09 mov eax, [edx+0x86C]
    Push(c, c.eax);  // 0053FE0F push eax
    CallAt(c, R32(0x922B90u), 0x0053FE16);  // 0053FE10 call [0x00922B90]
    c.ecx = R32(0x921E04u);  // 0053FE16 mov ecx, [0x00921E04]
    LoadSS(c, 0, R32(0x83EB20u));  // 0053FE1C movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.ecx + 0x86Cu);  // 0053FE24 mov esi, [ecx+0x86C]
    Push(c, 0x1Cu);  // 0053FE2A push 0x1C
    c.edi = c.eax;  // 0053FE2C mov edi, eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0053FE2E movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922928u), 0x0053FE3A);  // 0053FE34 call [0x00922928]
    c.esp = c.esp + 0x20u;  // 0053FE3A add esp, 0x20
    ua = c.eax;
    c.ebx = 0x2710u;  // 0053FE3F mov ebx, 0x2710
    if (ua != 0) {  // 0053FE44 jz 0x0053FE6C
        c.edx = R32(c.esp + 0x1Cu);  // 0053FE46 mov edx, [esp+0x1C]
        W32(c.eax, 0x7F49F8u);  // 0053FE4A mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 0053FE50 mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.esi);  // 0053FE57 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 0053FE5A mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.edx);  // 0053FE5D mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.edi);  // 0053FE60 mov [eax+0x14], edi
        W32(c.eax + 0x18u, 0x1u);  // 0053FE63 mov dword ptr [eax+0x18], 0x01
        goto loc_0053FE6E;  // 0053FE6A jmp 0x0053FE6E
    }
    c.eax = 0u;  // 0053FE6C xor eax, eax
loc_0053FE6E:
    Push(c, 0x0u);  // 0053FE6E push 0x00
    Push(c, c.eax);  // 0053FE70 push eax
    Push(c, c.esi);  // 0053FE71 push esi
    Push(c, 0x0u);  // 0053FE72 push 0x00
    Push(c, 0x0u);  // 0053FE74 push 0x00
    Push(c, 0x0u);  // 0053FE76 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0053FE7E);  // 0053FE78 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0053FE7E mov eax, [0x00921E04]
    c.esi = R32(c.eax + 0x86Cu);  // 0053FE83 mov esi, [eax+0x86C]
    Push(c, 0xCu);  // 0053FE89 push 0x0C
    CallAt(c, R32(0x922928u), 0x0053FE91);  // 0053FE8B call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0053FE91 add esp, 0x1C
    if (c.eax != 0) {  // 0053FE96 jz 0x0053FEAA
        W32(c.eax, 0x7F5BA0u);  // 0053FE98 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x531FB0u);  // 0053FE9E mov dword ptr [eax+0x04], 0x531FB0
        W32(c.eax + 0x8u, c.esi);  // 0053FEA5 mov [eax+0x08], esi
        goto loc_0053FEAC;  // 0053FEA8 jmp 0x0053FEAC
    }
    c.eax = 0u;  // 0053FEAA xor eax, eax
loc_0053FEAC:
    Push(c, 0x0u);  // 0053FEAC push 0x00
    Push(c, c.eax);  // 0053FEAE push eax
    Push(c, c.esi);  // 0053FEAF push esi
    Push(c, 0x0u);  // 0053FEB0 push 0x00
    Push(c, 0x0u);  // 0053FEB2 push 0x00
    Push(c, 0x0u);  // 0053FEB4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0053FEBC);  // 0053FEB6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0053FEBC add esp, 0x18
    Push(c, 0x8037A4u);  // 0053FEBF push 0x8037A4
    c.ecx = c.esp + 0x20u;  // 0053FEC4 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0053FECD);  // 0053FEC8 call 0x0011EB50
    Push(c, 0x0u);  // 0053FECD push 0x00
    Push(c, 0x0u);  // 0053FECF push 0x00
    Push(c, 0x0u);  // 0053FED1 push 0x00
    c.ecx = c.esp + 0x28u;  // 0053FED3 lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0053FED7 push 0xD786B4C
    Push(c, c.ecx);  // 0053FEDC push ecx
    W32(c.esp + 0x40u, 0xAu);  // 0053FEDD mov dword ptr [esp+0x40], 0x0A
    CallAt(c, R32(0x9221C4u), 0x0053FEEB);  // 0053FEE5 call [0x009221C4]
    c.edx = R32(0x921E04u);  // 0053FEEB mov edx, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 0053FEF1 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0053FEF4 lea ecx, [esp+0x1C]
    W32(c.edx + 0x894u, c.eax);  // 0053FEF8 mov [edx+0x894], eax
    W32(c.esp + 0x2Cu, c.ebp);  // 0053FEFE mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0053FF07);  // 0053FF02 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0053FF07 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x894u);  // 0053FF0C mov eax, [eax+0x894]
    Push(c, 0x0u);  // 0053FF12 push 0x00
    Push(c, c.eax);  // 0053FF14 push eax
    CallAt(c, R32(0x922520u), 0x0053FF1B);  // 0053FF15 call [0x00922520]
    c.ecx = R32(0x921E04u);  // 0053FF1B mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0053FF21 add esp, 0x08
    W32(c.ecx + 0x894u, c.eax);  // 0053FF24 mov [ecx+0x894], eax
    c.edx = R32(0x921E04u);  // 0053FF2A mov edx, [0x00921E04]
    Push(c, 0x7F6000u);  // 0053FF30 push 0x7F6000
    Push(c, c.ecx);  // 0053FF35 push ecx
    c.ecx = R32(c.edx + 0x894u);  // 0053FF36 mov ecx, [edx+0x894]
    c.eax = c.esp;  // 0053FF3C mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0053FF3E mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0053FF42 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0053FF49);  // 0053FF44 call 0x0011E750
    c.edx = R32(0x921E04u);  // 0053FF49 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x894u);  // 0053FF4F mov eax, [edx+0x894]
    Push(c, 0x3E8u);  // 0053FF55 push 0x3E8
    Push(c, c.eax);  // 0053FF5A push eax
    CallAt(c, R32(0x922B94u), 0x0053FF61);  // 0053FF5B call [0x00922B94]
    c.ecx = R32(0x921E04u);  // 0053FF61 mov ecx, [0x00921E04]
    c.esi = R32(c.ecx + 0x894u);  // 0053FF67 mov esi, [ecx+0x894]
    Push(c, 0xCu);  // 0053FF6D push 0x0C
    CallAt(c, R32(0x922928u), 0x0053FF75);  // 0053FF6F call [0x00922928]
    c.esp = c.esp + 0x14u;  // 0053FF75 add esp, 0x14
    if (c.eax != 0) {  // 0053FF7A jz 0x0053FF8E
        W32(c.eax, 0x7F5BA0u);  // 0053FF7C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x534240u);  // 0053FF82 mov dword ptr [eax+0x04], 0x534240
        W32(c.eax + 0x8u, c.esi);  // 0053FF89 mov [eax+0x08], esi
        goto loc_0053FF90;  // 0053FF8C jmp 0x0053FF90
    }
    c.eax = 0u;  // 0053FF8E xor eax, eax
loc_0053FF90:
    Push(c, 0x0u);  // 0053FF90 push 0x00
    Push(c, c.eax);  // 0053FF92 push eax
    Push(c, c.esi);  // 0053FF93 push esi
    Push(c, 0x0u);  // 0053FF94 push 0x00
    Push(c, 0x0u);  // 0053FF96 push 0x00
    Push(c, 0x0u);  // 0053FF98 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0053FFA0);  // 0053FF9A call [0x0092216C]
    c.edx = R32(0x921E04u);  // 0053FFA0 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x894u);  // 0053FFA6 mov eax, [edx+0x894]
    Push(c, c.eax);  // 0053FFAC push eax
    CallAt(c, R32(0x922B90u), 0x0053FFB3);  // 0053FFAD call [0x00922B90]
    c.ecx = R32(0x921E04u);  // 0053FFB3 mov ecx, [0x00921E04]
    LoadSS(c, 0, R32(0x83EB20u));  // 0053FFB9 movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.ecx + 0x894u);  // 0053FFC1 mov esi, [ecx+0x894]
    Push(c, 0x1Cu);  // 0053FFC7 push 0x1C
    c.edi = c.eax;  // 0053FFC9 mov edi, eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0053FFCB movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922928u), 0x0053FFD7);  // 0053FFD1 call [0x00922928]
    c.esp = c.esp + 0x20u;  // 0053FFD7 add esp, 0x20
    if (c.eax != 0) {  // 0053FFDC jz 0x00540004
        c.edx = R32(c.esp + 0x1Cu);  // 0053FFDE mov edx, [esp+0x1C]
        W32(c.eax, 0x7F49F8u);  // 0053FFE2 mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 0053FFE8 mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.esi);  // 0053FFEF mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 0053FFF2 mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.edx);  // 0053FFF5 mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.edi);  // 0053FFF8 mov [eax+0x14], edi
        W32(c.eax + 0x18u, 0x1u);  // 0053FFFB mov dword ptr [eax+0x18], 0x01
        goto loc_00540006;  // 00540002 jmp 0x00540006
    }
    c.eax = 0u;  // 00540004 xor eax, eax
loc_00540006:
    Push(c, 0x0u);  // 00540006 push 0x00
    Push(c, c.eax);  // 00540008 push eax
    Push(c, c.esi);  // 00540009 push esi
    Push(c, 0x0u);  // 0054000A push 0x00
    Push(c, 0x0u);  // 0054000C push 0x00
    Push(c, 0x0u);  // 0054000E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00540016);  // 00540010 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00540016 mov eax, [0x00921E04]
    c.esi = R32(c.eax + 0x894u);  // 0054001B mov esi, [eax+0x894]
    Push(c, 0xCu);  // 00540021 push 0x0C
    CallAt(c, R32(0x922928u), 0x00540029);  // 00540023 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00540029 add esp, 0x1C
    if (c.eax != 0) {  // 0054002E jz 0x00540042
        W32(c.eax, 0x7F5BA0u);  // 00540030 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x531FB0u);  // 00540036 mov dword ptr [eax+0x04], 0x531FB0
        W32(c.eax + 0x8u, c.esi);  // 0054003D mov [eax+0x08], esi
        goto loc_00540044;  // 00540040 jmp 0x00540044
    }
    c.eax = 0u;  // 00540042 xor eax, eax
loc_00540044:
    Push(c, 0x0u);  // 00540044 push 0x00
    Push(c, c.eax);  // 00540046 push eax
    Push(c, c.esi);  // 00540047 push esi
    Push(c, 0x0u);  // 00540048 push 0x00
    Push(c, 0x0u);  // 0054004A push 0x00
    Push(c, 0x0u);  // 0054004C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00540054);  // 0054004E call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00540054 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00540059 add esp, 0x18
    if (c.eax != 0) {  // 0054005E jz 0x00540065
        c.eax = c.eax + 0x4u;  // 00540060 add eax, 0x04
        goto loc_00540067;  // 00540063 jmp 0x00540067
    }
    c.eax = 0u;  // 00540065 xor eax, eax
loc_00540067:
    c.ecx = R32(c.eax);  // 00540067 mov ecx, [eax]
    Push(c, 0x5BD86D7Cu);  // 00540069 push 0x5BD86D7C
    Push(c, c.ecx);  // 0054006E push ecx
    CallAt(c, R32(0x9221A4u), 0x00540075);  // 0054006F call [0x009221A4]
    c.ecx = R32(c.esp + 0x2Cu);  // 00540075 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 00540079 add esp, 0x08
    c.edi = Pop(c);  // 0054007C pop edi
    c.esi = Pop(c);  // 0054007D pop esi
    c.ebp = Pop(c);  // 0054007E pop ebp
    W32(c.fs_base, c.ecx);  // 0054007F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00540086 pop ebx
    c.esp = c.esp + 0x20u;  // 00540087 add esp, 0x20
    return Ret(c);  // 0054008A ret
}

// BroLvl_kasserine_Ev06TankGauntlet (00543EA0): calls the script interface's GScr_GetEntArray ("ev06_tanks_slow_down01"), Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_GetEntArray ("ev06_tank_target_gauntlet00"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_kasserine_WaitFramesLoop_5397B0, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToForward, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's Ent_PlaySoundWithNotify ("bldg_exp_a"), the script interface's GScr_PlaySound ("Building_explo"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev06_tank_gauntlet_shot02"), Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_GetEntArray ("ev06_blow_up_building_target"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_kasserine_WaitFramesLoop_5397B0, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToForward, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's Ent_PlaySoundWithNotify ("bldg_exp_b"), the script interface's GScr_PlaySound ("Building_explo"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroScr_Exploder; in an SEH frame, its script strings released
void BroLvl_kasserine_Ev06TankGauntlet(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00543EA0 push 0xFFFFFFFF
    Push(c, 0x34A8D2u);  // 00543EA2 push 0x34A8D2
    c.eax = R32(c.fs_base);  // 00543EA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00543EAD push eax
    W32(c.fs_base, c.esp);  // 00543EAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00543EB5 sub esp, 0x28
    Push(c, c.ebp);  // 00543EB8 push ebp
    Push(c, c.esi);  // 00543EB9 push esi
    Push(c, c.edi);  // 00543EBA push edi
    Push(c, 0x803C20u);  // 00543EBB push 0x803C20
    c.ecx = c.esp + 0x10u;  // 00543EC0 lea ecx, [esp+0x10]
    c.esi = 0u;  // 00543EC4 xor esi, esi
    CallAt(c, 0x0011EB50, 0x00543ECB);  // 00543EC6 call 0x0011EB50
    Push(c, c.esi);  // 00543ECB push esi
    Push(c, c.esi);  // 00543ECC push esi
    Push(c, c.esi);  // 00543ECD push esi
    c.eax = c.esp + 0x18u;  // 00543ECE lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00543ED2 push 0xD786B4C
    Push(c, c.eax);  // 00543ED7 push eax
    W32(c.esp + 0x50u, c.esi);  // 00543ED8 mov [esp+0x50], esi
    CallAt(c, R32(0x9221C4u), 0x00543EE2);  // 00543EDC call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00543EE2 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00543EE5 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00543EE8 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00543EEC mov edi, eax
    W32(c.esp + 0x3Cu, c.ebp);  // 00543EEE mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x00543EF7);  // 00543EF2 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 00543EF7 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00543EFC push eax
    Push(c, c.ecx);  // 00543EFD push ecx
    c.eax = c.esp;  // 00543EFE mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00543F00 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 00543F04 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00543F0B);  // 00543F06 call 0x0011E570
    c.ecx = R32(0x921E04u);  // 00543F0B mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x924u);  // 00543F11 mov eax, [ecx+0x924]
    Push(c, c.eax);  // 00543F17 push eax
    CallAt(c, 0x0011DB20, 0x00543F1D);  // 00543F18 call 0x0011DB20
    c.edi = c.eax;  // 00543F1D mov edi, eax
    c.esp = c.esp + 0xCu;  // 00543F1F add esp, 0x0C
    if (c.edi == 0) {  // 00543F24 jnz 0x00543F2B
        c.edi = 0x922E94u;  // 00543F26 mov edi, 0x922E94
    }
    Push(c, 0x744FCCC2u);  // 00543F2B push 0x744FCCC2
    c.ecx = c.edi;  // 00543F30 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00543F37);  // 00543F32 call 0x0011DB70
    if (c.eax == 0) {  // 00543F39 jnz 0x00543F56
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00543F3B mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.edx & 0xFF)));  // 00543F41 mov byte ptr [esp+0x0C], dl
        c.eax = R32(c.esp + 0xCu);  // 00543F45 mov eax, [esp+0x0C]
        Push(c, c.eax);  // 00543F49 push eax
        Push(c, 0x744FCCC2u);  // 00543F4A push 0x744FCCC2
        c.ecx = c.edi;  // 00543F4F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00543F56);  // 00543F51 call 0x0011EA10
    }
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00543F56 mov al, byte ptr [eax]
    if ((c.eax & 0xFF) != 0) goto loc_00543FE7;  // 00543F5A jnz 0x00543FE7
    Push(c, 0x803C04u);  // 00543F60 push 0x803C04
    c.ecx = c.esp + 0x10u;  // 00543F65 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00543F6E);  // 00543F69 call 0x0011EB50
    Push(c, 0x0u);  // 00543F6E push 0x00
    Push(c, 0x0u);  // 00543F70 push 0x00
    Push(c, 0x0u);  // 00543F72 push 0x00
    c.ecx = c.esp + 0x18u;  // 00543F74 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00543F78 push 0xD786B4C
    Push(c, c.ecx);  // 00543F7D push ecx
    W32(c.esp + 0x50u, 0x1u);  // 00543F7E mov dword ptr [esp+0x50], 0x01
    CallAt(c, R32(0x9221C4u), 0x00543F8C);  // 00543F86 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00543F8C add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00543F8F lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 00543F93 mov esi, eax
    W32(c.esp + 0x3Cu, c.ebp);  // 00543F95 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x00543F9E);  // 00543F99 call 0x0011D640
    c.edx = R32(0x921E04u);  // 00543F9E mov edx, [0x00921E04]
    c.edi = R32(c.edx + 0x924u);  // 00543FA4 mov edi, [edx+0x924]
    Push(c, 0x14u);  // 00543FAA push 0x14
    CallAt(c, R32(0x922928u), 0x00543FB2);  // 00543FAC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00543FB2 add esp, 0x04
    if (c.eax != 0) {  // 00543FB7 jz 0x00543FD2
        W32(c.eax, 0x802434u);  // 00543FB9 mov dword ptr [eax], 0x802434
        W32(c.eax + 0x4u, 0x539570u);  // 00543FBF mov dword ptr [eax+0x04], 0x539570
        W32(c.eax + 0x8u, c.edi);  // 00543FC6 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 00543FC9 mov [eax+0x0C], esi
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 00543FCC mov byte ptr [eax+0x10], 0x00
        goto loc_00543FD4;  // 00543FD0 jmp 0x00543FD4
    }
    c.eax = 0u;  // 00543FD2 xor eax, eax
loc_00543FD4:
    Push(c, 0x0u);  // 00543FD4 push 0x00
    Push(c, c.eax);  // 00543FD6 push eax
    Push(c, c.edi);  // 00543FD7 push edi
    Push(c, 0x0u);  // 00543FD8 push 0x00
    Push(c, 0x0u);  // 00543FDA push 0x00
    Push(c, 0x0u);  // 00543FDC push 0x00
    CallAt(c, R32(0x92216Cu), 0x00543FE4);  // 00543FDE call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00543FE4 add esp, 0x18
loc_00543FE7:
    Push(c, c.ecx);  // 00543FE7 push ecx
    c.ecx = R32(0x921E04u);  // 00543FE8 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x924u);  // 00543FEE mov edx, [ecx+0x924]
    c.eax = c.esp;  // 00543FF4 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00543FF6 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 00543FFA mov [eax], edx
    CallAt(c, 0x005397B0, 0x00544001);  // 00543FFC call 0x005397B0
    c.eax = R32(0x921E04u);  // 00544001 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x924u);  // 00544006 mov eax, [eax+0x924]
    Push(c, c.eax);  // 0054400C push eax
    CallAt(c, 0x0011DB20, 0x00544012);  // 0054400D call 0x0011DB20
    c.edi = c.eax;  // 00544012 mov edi, eax
    c.esp = c.esp + 0x8u;  // 00544014 add esp, 0x08
    if (c.edi == 0) {  // 00544019 jnz 0x00544020
        c.edi = 0x922E94u;  // 0054401B mov edi, 0x922E94
    }
    Push(c, 0x744FCCC2u);  // 00544020 push 0x744FCCC2
    c.ecx = c.edi;  // 00544025 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0054402C);  // 00544027 call 0x0011DB70
    if (c.eax == 0) {  // 0054402E jnz 0x0054404B
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00544030 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.ecx & 0xFF)));  // 00544036 mov byte ptr [esp+0x0C], cl
        c.edx = R32(c.esp + 0xCu);  // 0054403A mov edx, [esp+0x0C]
        Push(c, c.edx);  // 0054403E push edx
        Push(c, 0x744FCCC2u);  // 0054403F push 0x744FCCC2
        c.ecx = c.edi;  // 00544044 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0054404B);  // 00544046 call 0x0011EA10
    }
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0054404B mov al, byte ptr [eax]
    if ((c.eax & 0xFF) != 0) goto loc_00544254;  // 0054404F jnz 0x00544254
    c.eax = c.esp + 0x28u;  // 00544055 lea eax, [esp+0x28]
    Push(c, c.esi);  // 00544059 push esi
    Push(c, c.eax);  // 0054405A push eax
    CallAt(c, R32(0x922BA0u), 0x00544061);  // 0054405B call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00544061 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00544063 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x24u, c.ecx);  // 0054406B mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 0054406F mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 00544072 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 00544076 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x24u;  // 00544079 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0054407D push ecx
    c.edx = c.esp + 0x1Cu;  // 0054407E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00544082 push edx
    W32(c.esp + 0x34u, c.eax);  // 00544083 mov [esp+0x34], eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00544087 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0054408D movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00544093 movss [esp+0x28], xmm0
    CallAt(c, R32(0x922290u), 0x0054409F);  // 00544099 call [0x00922290]
    c.eax = c.esp + 0x38u;  // 0054409F lea eax, [esp+0x38]
    Push(c, c.esi);  // 005440A3 push esi
    Push(c, c.eax);  // 005440A4 push eax
    CallAt(c, R32(0x922B20u), 0x005440AB);  // 005440A5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005440AB mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 005440AD mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 005440B1 mov edx, [eax+0x04]
    Push(c, 0x450CA000u);  // 005440B4 push 0x450CA000
    c.ecx = c.esp + 0x38u;  // 005440B9 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005440BD push ecx
    W32(c.esp + 0x40u, c.edx);  // 005440BE mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 005440C2 mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 005440C5 push 0x40000000
    Push(c, 0x3EB851ECu);  // 005440CA push 0x3EB851EC
    W32(c.esp + 0x4Cu, c.eax);  // 005440CF mov [esp+0x4C], eax
    CallAt(c, R32(0x922444u), 0x005440D9);  // 005440D3 call [0x00922444]
    c.esp = c.esp + 0x28u;  // 005440D9 add esp, 0x28
    Push(c, 0x803B98u);  // 005440DC push 0x803B98
    c.ecx = c.esp + 0x10u;  // 005440E1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005440EA);  // 005440E5 call 0x0011EB50
    c.edx = R32(c.esp + 0x10u);  // 005440EA mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0x14u);  // 005440EE mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x18u);  // 005440F2 mov ecx, [esp+0x18]
    Push(c, 0x0u);  // 005440F6 push 0x00
    W32(c.esp + 0x20u, c.edx);  // 005440F8 mov [esp+0x20], edx
    Push(c, 0x0u);  // 005440FC push 0x00
    c.edx = c.esp + 0x24u;  // 005440FE lea edx, [esp+0x24]
    W32(c.esp + 0x28u, c.eax);  // 00544102 mov [esp+0x28], eax
    Push(c, c.edx);  // 00544106 push edx
    c.eax = c.esp + 0x18u;  // 00544107 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0054410B push eax
    Push(c, c.esi);  // 0054410C push esi
    W32(c.esp + 0x50u, 0x2u);  // 0054410D mov dword ptr [esp+0x50], 0x02
    W32(c.esp + 0x38u, c.ecx);  // 00544115 mov [esp+0x38], ecx
    CallAt(c, R32(0x9221E0u), 0x0054411F);  // 00544119 call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 0054411F add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00544122 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.ebp);  // 00544126 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x0054412F);  // 0054412A call 0x0011D640
    Push(c, 0x802C68u);  // 0054412F push 0x802C68
    c.ecx = c.esp + 0x10u;  // 00544134 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0054413D);  // 00544138 call 0x0011EB50
    Push(c, 0x0u);  // 0054413D push 0x00
    Push(c, 0x0u);  // 0054413F push 0x00
    Push(c, 0x0u);  // 00544141 push 0x00
    c.ecx = c.esp + 0x18u;  // 00544143 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00544147 push ecx
    Push(c, c.esi);  // 00544148 push esi
    W32(c.esp + 0x50u, 0x3u);  // 00544149 mov dword ptr [esp+0x50], 0x03
    CallAt(c, R32(0x9221DCu), 0x00544157);  // 00544151 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00544157 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0054415A lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.ebp);  // 0054415E mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x00544167);  // 00544162 call 0x0011D640
    c.eax = R32(0x921E04u);  // 00544167 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0054416E jz 0x00544175
        c.eax = c.eax + 0x4u;  // 00544170 add eax, 0x04
        goto loc_00544177;  // 00544173 jmp 0x00544177
    }
    c.eax = 0u;  // 00544175 xor eax, eax
loc_00544177:
    c.edi = R32(c.eax);  // 00544177 mov edi, [eax]
    Push(c, 0x10u);  // 00544179 push 0x10
    CallAt(c, R32(0x922928u), 0x00544181);  // 0054417B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00544181 add esp, 0x04
    if (c.eax != 0) {  // 00544186 jz 0x005441A1
        W32(c.eax, 0x7F4A1Cu);  // 00544188 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x1A9BF0u);  // 0054418E mov dword ptr [eax+0x04], 0x1A9BF0
        W32(c.eax + 0x8u, c.edi);  // 00544195 mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0xA0u);  // 00544198 mov dword ptr [eax+0x0C], 0xA0
        goto loc_005441A3;  // 0054419F jmp 0x005441A3
    }
    c.eax = 0u;  // 005441A1 xor eax, eax
loc_005441A3:
    Push(c, 0x0u);  // 005441A3 push 0x00
    Push(c, c.eax);  // 005441A5 push eax
    Push(c, c.edi);  // 005441A6 push edi
    Push(c, 0x0u);  // 005441A7 push 0x00
    Push(c, 0x0u);  // 005441A9 push 0x00
    Push(c, 0x0u);  // 005441AB push 0x00
    CallAt(c, R32(0x92216Cu), 0x005441B3);  // 005441AD call [0x0092216C]
    c.eax = R32(0x921E04u);  // 005441B3 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 005441B8 add esp, 0x18
    if (c.eax != 0) {  // 005441BD jz 0x005441C4
        c.eax = c.eax + 0x4u;  // 005441BF add eax, 0x04
        goto loc_005441C6;  // 005441C2 jmp 0x005441C6
    }
    c.eax = 0u;  // 005441C4 xor eax, eax
loc_005441C6:
    c.edi = R32(c.eax);  // 005441C6 mov edi, [eax]
    Push(c, 0x10u);  // 005441C8 push 0x10
    CallAt(c, R32(0x922928u), 0x005441D0);  // 005441CA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005441D0 add esp, 0x04
    if (c.eax != 0) {  // 005441D5 jz 0x005441F0
        W32(c.eax, 0x7F4A1Cu);  // 005441D7 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x1A9BF0u);  // 005441DD mov dword ptr [eax+0x04], 0x1A9BF0
        W32(c.eax + 0x8u, c.edi);  // 005441E4 mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0xA1u);  // 005441E7 mov dword ptr [eax+0x0C], 0xA1
        goto loc_005441F2;  // 005441EE jmp 0x005441F2
    }
    c.eax = 0u;  // 005441F0 xor eax, eax
loc_005441F2:
    Push(c, 0x0u);  // 005441F2 push 0x00
    Push(c, c.eax);  // 005441F4 push eax
    Push(c, c.edi);  // 005441F5 push edi
    Push(c, 0x0u);  // 005441F6 push 0x00
    Push(c, 0x0u);  // 005441F8 push 0x00
    Push(c, 0x0u);  // 005441FA push 0x00
    CallAt(c, R32(0x92216Cu), 0x00544202);  // 005441FC call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00544202 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00544207 add esp, 0x18
    if (c.eax != 0) {  // 0054420C jz 0x00544213
        c.eax = c.eax + 0x4u;  // 0054420E add eax, 0x04
        goto loc_00544215;  // 00544211 jmp 0x00544215
    }
    c.eax = 0u;  // 00544213 xor eax, eax
loc_00544215:
    c.edi = R32(c.eax);  // 00544215 mov edi, [eax]
    Push(c, 0x10u);  // 00544217 push 0x10
    CallAt(c, R32(0x922928u), 0x0054421F);  // 00544219 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0054421F add esp, 0x04
    if (c.eax != 0) {  // 00544224 jz 0x0054423F
        W32(c.eax, 0x7F4A1Cu);  // 00544226 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x1A9BF0u);  // 0054422C mov dword ptr [eax+0x04], 0x1A9BF0
        W32(c.eax + 0x8u, c.edi);  // 00544233 mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0xA2u);  // 00544236 mov dword ptr [eax+0x0C], 0xA2
        goto loc_00544241;  // 0054423D jmp 0x00544241
    }
    c.eax = 0u;  // 0054423F xor eax, eax
loc_00544241:
    Push(c, 0x0u);  // 00544241 push 0x00
    Push(c, c.eax);  // 00544243 push eax
    Push(c, c.edi);  // 00544244 push edi
    Push(c, 0x0u);  // 00544245 push 0x00
    Push(c, 0x0u);  // 00544247 push 0x00
    Push(c, 0x0u);  // 00544249 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00544251);  // 0054424B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00544251 add esp, 0x18
loc_00544254:
    Push(c, 0x803BE8u);  // 00544254 push 0x803BE8
    c.ecx = c.esp + 0x10u;  // 00544259 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00544262);  // 0054425D call 0x0011EB50
    Push(c, 0x0u);  // 00544262 push 0x00
    Push(c, 0x0u);  // 00544264 push 0x00
    Push(c, 0x0u);  // 00544266 push 0x00
    c.edx = c.esp + 0x18u;  // 00544268 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0054426C push 0xD786B4C
    Push(c, c.edx);  // 00544271 push edx
    W32(c.esp + 0x50u, 0x4u);  // 00544272 mov dword ptr [esp+0x50], 0x04
    CallAt(c, R32(0x9221C4u), 0x00544280);  // 0054427A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00544280 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00544283 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00544287 mov edi, eax
    W32(c.esp + 0x3Cu, c.ebp);  // 00544289 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x00544292);  // 0054428D call 0x0011D640
    c.eax = 0xE2A210CFu;  // 00544292 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00544297 push eax
    Push(c, c.ecx);  // 00544298 push ecx
    c.eax = c.esp;  // 00544299 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0054429B mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 0054429F mov [eax], edi
    CallAt(c, 0x0011E570, 0x005442A6);  // 005442A1 call 0x0011E570
    c.eax = R32(0x921E04u);  // 005442A6 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x924u);  // 005442AB mov eax, [eax+0x924]
    Push(c, c.eax);  // 005442B1 push eax
    CallAt(c, 0x0011DB20, 0x005442B7);  // 005442B2 call 0x0011DB20
    c.edi = c.eax;  // 005442B7 mov edi, eax
    c.esp = c.esp + 0xCu;  // 005442B9 add esp, 0x0C
    if (c.edi == 0) {  // 005442BE jnz 0x005442C5
        c.edi = 0x922E94u;  // 005442C0 mov edi, 0x922E94
    }
    Push(c, 0x744FCCC2u);  // 005442C5 push 0x744FCCC2
    c.ecx = c.edi;  // 005442CA mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005442D1);  // 005442CC call 0x0011DB70
    if (c.eax == 0) {  // 005442D3 jnz 0x005442F0
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005442D5 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.ecx & 0xFF)));  // 005442DB mov byte ptr [esp+0x0C], cl
        c.edx = R32(c.esp + 0xCu);  // 005442DF mov edx, [esp+0x0C]
        Push(c, c.edx);  // 005442E3 push edx
        Push(c, 0x744FCCC2u);  // 005442E4 push 0x744FCCC2
        c.ecx = c.edi;  // 005442E9 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005442F0);  // 005442EB call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_00544380;  // 005442F3 jnz 0x00544380
    Push(c, 0x803BC8u);  // 005442F9 push 0x803BC8
    c.ecx = c.esp + 0x10u;  // 005442FE lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00544307);  // 00544302 call 0x0011EB50
    Push(c, 0x0u);  // 00544307 push 0x00
    Push(c, 0x0u);  // 00544309 push 0x00
    Push(c, 0x0u);  // 0054430B push 0x00
    c.eax = c.esp + 0x18u;  // 0054430D lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00544311 push 0xD786B4C
    Push(c, c.eax);  // 00544316 push eax
    W32(c.esp + 0x50u, 0x5u);  // 00544317 mov dword ptr [esp+0x50], 0x05
    CallAt(c, R32(0x9221C4u), 0x00544325);  // 0054431F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00544325 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00544328 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0054432C mov esi, eax
    W32(c.esp + 0x3Cu, c.ebp);  // 0054432E mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x00544337);  // 00544332 call 0x0011D640
    c.ecx = R32(0x921E04u);  // 00544337 mov ecx, [0x00921E04]
    c.edi = R32(c.ecx + 0x924u);  // 0054433D mov edi, [ecx+0x924]
    Push(c, 0x14u);  // 00544343 push 0x14
    CallAt(c, R32(0x922928u), 0x0054434B);  // 00544345 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0054434B add esp, 0x04
    if (c.eax != 0) {  // 00544350 jz 0x0054436B
        W32(c.eax, 0x802434u);  // 00544352 mov dword ptr [eax], 0x802434
        W32(c.eax + 0x4u, 0x539570u);  // 00544358 mov dword ptr [eax+0x04], 0x539570
        W32(c.eax + 0x8u, c.edi);  // 0054435F mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 00544362 mov [eax+0x0C], esi
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 00544365 mov byte ptr [eax+0x10], 0x00
        goto loc_0054436D;  // 00544369 jmp 0x0054436D
    }
    c.eax = 0u;  // 0054436B xor eax, eax
loc_0054436D:
    Push(c, 0x0u);  // 0054436D push 0x00
    Push(c, c.eax);  // 0054436F push eax
    Push(c, c.edi);  // 00544370 push edi
    Push(c, 0x0u);  // 00544371 push 0x00
    Push(c, 0x0u);  // 00544373 push 0x00
    Push(c, 0x0u);  // 00544375 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054437D);  // 00544377 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0054437D add esp, 0x18
loc_00544380:
    c.edx = R32(0x921E04u);  // 00544380 mov edx, [0x00921E04]
    Push(c, c.ecx);  // 00544386 push ecx
    c.ecx = R32(c.edx + 0x924u);  // 00544387 mov ecx, [edx+0x924]
    c.eax = c.esp;  // 0054438D mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0054438F mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00544393 mov [eax], ecx
    CallAt(c, 0x005397B0, 0x0054439A);  // 00544395 call 0x005397B0
    c.edx = R32(0x921E04u);  // 0054439A mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x924u);  // 005443A0 mov eax, [edx+0x924]
    Push(c, c.eax);  // 005443A6 push eax
    CallAt(c, 0x0011DB20, 0x005443AC);  // 005443A7 call 0x0011DB20
    c.edi = c.eax;  // 005443AC mov edi, eax
    c.esp = c.esp + 0x8u;  // 005443AE add esp, 0x08
    if (c.edi == 0) {  // 005443B3 jnz 0x005443BA
        c.edi = 0x922E94u;  // 005443B5 mov edi, 0x922E94
    }
    Push(c, 0x744FCCC2u);  // 005443BA push 0x744FCCC2
    c.ecx = c.edi;  // 005443BF mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005443C6);  // 005443C1 call 0x0011DB70
    if (c.eax == 0) {  // 005443C8 jnz 0x005443E4
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005443CA mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.eax & 0xFF)));  // 005443CF mov byte ptr [esp+0x0C], al
        c.ecx = R32(c.esp + 0xCu);  // 005443D3 mov ecx, [esp+0x0C]
        Push(c, c.ecx);  // 005443D7 push ecx
        Push(c, 0x744FCCC2u);  // 005443D8 push 0x744FCCC2
        c.ecx = c.edi;  // 005443DD mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005443E4);  // 005443DF call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_005446C6;  // 005443E7 jnz 0x005446C6
    c.edx = c.esp + 0x28u;  // 005443ED lea edx, [esp+0x28]
    Push(c, c.esi);  // 005443F1 push esi
    Push(c, c.edx);  // 005443F2 push edx
    CallAt(c, R32(0x922BA0u), 0x005443F9);  // 005443F3 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 005443F9 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 005443FB movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x24u, c.ecx);  // 00544403 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00544407 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 0054440A mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0054440E mov eax, [eax+0x08]
    c.ecx = c.esp + 0x24u;  // 00544411 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00544415 push ecx
    c.edx = c.esp + 0x1Cu;  // 00544416 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0054441A push edx
    W32(c.esp + 0x34u, c.eax);  // 0054441B mov [esp+0x34], eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0054441F movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00544425 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0054442B movss [esp+0x28], xmm0
    CallAt(c, R32(0x922290u), 0x00544437);  // 00544431 call [0x00922290]
    c.eax = c.esp + 0x38u;  // 00544437 lea eax, [esp+0x38]
    Push(c, c.esi);  // 0054443B push esi
    Push(c, c.eax);  // 0054443C push eax
    CallAt(c, R32(0x922B20u), 0x00544443);  // 0054443D call [0x00922B20]
    c.ecx = R32(c.eax);  // 00544443 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 00544445 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 00544449 mov edx, [eax+0x04]
    Push(c, 0x450CA000u);  // 0054444C push 0x450CA000
    c.ecx = c.esp + 0x38u;  // 00544451 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00544455 push ecx
    W32(c.esp + 0x40u, c.edx);  // 00544456 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0054445A mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 0054445D push 0x40000000
    Push(c, 0x3EB851ECu);  // 00544462 push 0x3EB851EC
    W32(c.esp + 0x4Cu, c.eax);  // 00544467 mov [esp+0x4C], eax
    CallAt(c, R32(0x922444u), 0x00544471);  // 0054446B call [0x00922444]
    c.esp = c.esp + 0x28u;  // 00544471 add esp, 0x28
    Push(c, 0x802C78u);  // 00544474 push 0x802C78
    c.ecx = c.esp + 0x10u;  // 00544479 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00544482);  // 0054447D call 0x0011EB50
    c.edx = R32(c.esp + 0x10u);  // 00544482 mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0x14u);  // 00544486 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x18u);  // 0054448A mov ecx, [esp+0x18]
    Push(c, 0x0u);  // 0054448E push 0x00
    W32(c.esp + 0x20u, c.edx);  // 00544490 mov [esp+0x20], edx
    Push(c, 0x0u);  // 00544494 push 0x00
    c.edx = c.esp + 0x24u;  // 00544496 lea edx, [esp+0x24]
    W32(c.esp + 0x28u, c.eax);  // 0054449A mov [esp+0x28], eax
    Push(c, c.edx);  // 0054449E push edx
    c.eax = c.esp + 0x18u;  // 0054449F lea eax, [esp+0x18]
    Push(c, c.eax);  // 005444A3 push eax
    Push(c, c.esi);  // 005444A4 push esi
    W32(c.esp + 0x50u, 0x6u);  // 005444A5 mov dword ptr [esp+0x50], 0x06
    W32(c.esp + 0x38u, c.ecx);  // 005444AD mov [esp+0x38], ecx
    CallAt(c, R32(0x9221E0u), 0x005444B7);  // 005444B1 call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 005444B7 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005444BA lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.ebp);  // 005444BE mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005444C7);  // 005444C2 call 0x0011D640
    Push(c, 0x802C68u);  // 005444C7 push 0x802C68
    c.ecx = c.esp + 0x10u;  // 005444CC lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005444D5);  // 005444D0 call 0x0011EB50
    Push(c, 0x0u);  // 005444D5 push 0x00
    Push(c, 0x0u);  // 005444D7 push 0x00
    Push(c, 0x0u);  // 005444D9 push 0x00
    c.ecx = c.esp + 0x18u;  // 005444DB lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005444DF push ecx
    Push(c, c.esi);  // 005444E0 push esi
    W32(c.esp + 0x50u, 0x7u);  // 005444E1 mov dword ptr [esp+0x50], 0x07
    CallAt(c, R32(0x9221DCu), 0x005444EF);  // 005444E9 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005444EF add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005444F2 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.ebp);  // 005444F6 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005444FF);  // 005444FA call 0x0011D640
    c.eax = R32(0x921E04u);  // 005444FF mov eax, [0x00921E04]
    if (c.eax != 0) {  // 00544506 jz 0x0054450D
        c.eax = c.eax + 0x4u;  // 00544508 add eax, 0x04
        goto loc_0054450F;  // 0054450B jmp 0x0054450F
    }
    c.eax = 0u;  // 0054450D xor eax, eax
loc_0054450F:
    c.esi = R32(c.eax);  // 0054450F mov esi, [eax]
    Push(c, 0x10u);  // 00544511 push 0x10
    CallAt(c, R32(0x922928u), 0x00544519);  // 00544513 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00544519 add esp, 0x04
    ua = c.eax;
    c.edi = 0x1A9BF0u;  // 0054451E mov edi, 0x1A9BF0
    if (ua != 0) {  // 00544523 jz 0x0054453A
        W32(c.eax, 0x7F4A1Cu);  // 00544525 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 0054452B mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0054452E mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x64u);  // 00544531 mov dword ptr [eax+0x0C], 0x64
        goto loc_0054453C;  // 00544538 jmp 0x0054453C
    }
    c.eax = 0u;  // 0054453A xor eax, eax
loc_0054453C:
    Push(c, 0x0u);  // 0054453C push 0x00
    Push(c, c.eax);  // 0054453E push eax
    Push(c, c.esi);  // 0054453F push esi
    Push(c, 0x0u);  // 00544540 push 0x00
    Push(c, 0x0u);  // 00544542 push 0x00
    Push(c, 0x0u);  // 00544544 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054454C);  // 00544546 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0054454C mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00544551 add esp, 0x18
    if (c.eax != 0) {  // 00544556 jz 0x0054455D
        c.eax = c.eax + 0x4u;  // 00544558 add eax, 0x04
        goto loc_0054455F;  // 0054455B jmp 0x0054455F
    }
    c.eax = 0u;  // 0054455D xor eax, eax
loc_0054455F:
    c.esi = R32(c.eax);  // 0054455F mov esi, [eax]
    Push(c, 0x10u);  // 00544561 push 0x10
    CallAt(c, R32(0x922928u), 0x00544569);  // 00544563 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00544569 add esp, 0x04
    if (c.eax != 0) {  // 0054456E jz 0x00544585
        W32(c.eax, 0x7F4A1Cu);  // 00544570 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 00544576 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00544579 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x65u);  // 0054457C mov dword ptr [eax+0x0C], 0x65
        goto loc_00544587;  // 00544583 jmp 0x00544587
    }
    c.eax = 0u;  // 00544585 xor eax, eax
loc_00544587:
    Push(c, 0x0u);  // 00544587 push 0x00
    Push(c, c.eax);  // 00544589 push eax
    Push(c, c.esi);  // 0054458A push esi
    Push(c, 0x0u);  // 0054458B push 0x00
    Push(c, 0x0u);  // 0054458D push 0x00
    Push(c, 0x0u);  // 0054458F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00544597);  // 00544591 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00544597 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0054459C add esp, 0x18
    if (c.eax != 0) {  // 005445A1 jz 0x005445A8
        c.eax = c.eax + 0x4u;  // 005445A3 add eax, 0x04
        goto loc_005445AA;  // 005445A6 jmp 0x005445AA
    }
    c.eax = 0u;  // 005445A8 xor eax, eax
loc_005445AA:
    c.esi = R32(c.eax);  // 005445AA mov esi, [eax]
    Push(c, 0x10u);  // 005445AC push 0x10
    CallAt(c, R32(0x922928u), 0x005445B4);  // 005445AE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005445B4 add esp, 0x04
    if (c.eax != 0) {  // 005445B9 jz 0x005445D0
        W32(c.eax, 0x7F4A1Cu);  // 005445BB mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 005445C1 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 005445C4 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x66u);  // 005445C7 mov dword ptr [eax+0x0C], 0x66
        goto loc_005445D2;  // 005445CE jmp 0x005445D2
    }
    c.eax = 0u;  // 005445D0 xor eax, eax
loc_005445D2:
    Push(c, 0x0u);  // 005445D2 push 0x00
    Push(c, c.eax);  // 005445D4 push eax
    Push(c, c.esi);  // 005445D5 push esi
    Push(c, 0x0u);  // 005445D6 push 0x00
    Push(c, 0x0u);  // 005445D8 push 0x00
    Push(c, 0x0u);  // 005445DA push 0x00
    CallAt(c, R32(0x92216Cu), 0x005445E2);  // 005445DC call [0x0092216C]
    c.eax = R32(0x921E04u);  // 005445E2 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 005445E7 add esp, 0x18
    if (c.eax != 0) {  // 005445EC jz 0x005445F3
        c.eax = c.eax + 0x4u;  // 005445EE add eax, 0x04
        goto loc_005445F5;  // 005445F1 jmp 0x005445F5
    }
    c.eax = 0u;  // 005445F3 xor eax, eax
loc_005445F5:
    c.esi = R32(c.eax);  // 005445F5 mov esi, [eax]
    Push(c, 0x10u);  // 005445F7 push 0x10
    CallAt(c, R32(0x922928u), 0x005445FF);  // 005445F9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005445FF add esp, 0x04
    if (c.eax != 0) {  // 00544604 jz 0x0054461B
        W32(c.eax, 0x7F4A1Cu);  // 00544606 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 0054460C mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0054460F mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x67u);  // 00544612 mov dword ptr [eax+0x0C], 0x67
        goto loc_0054461D;  // 00544619 jmp 0x0054461D
    }
    c.eax = 0u;  // 0054461B xor eax, eax
loc_0054461D:
    Push(c, 0x0u);  // 0054461D push 0x00
    Push(c, c.eax);  // 0054461F push eax
    Push(c, c.esi);  // 00544620 push esi
    Push(c, 0x0u);  // 00544621 push 0x00
    Push(c, 0x0u);  // 00544623 push 0x00
    Push(c, 0x0u);  // 00544625 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054462D);  // 00544627 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0054462D mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00544632 add esp, 0x18
    if (c.eax != 0) {  // 00544637 jz 0x0054463E
        c.eax = c.eax + 0x4u;  // 00544639 add eax, 0x04
        goto loc_00544640;  // 0054463C jmp 0x00544640
    }
    c.eax = 0u;  // 0054463E xor eax, eax
loc_00544640:
    c.esi = R32(c.eax);  // 00544640 mov esi, [eax]
    Push(c, 0x10u);  // 00544642 push 0x10
    CallAt(c, R32(0x922928u), 0x0054464A);  // 00544644 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0054464A add esp, 0x04
    if (c.eax != 0) {  // 0054464F jz 0x00544666
        W32(c.eax, 0x7F4A1Cu);  // 00544651 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 00544657 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0054465A mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x68u);  // 0054465D mov dword ptr [eax+0x0C], 0x68
        goto loc_00544668;  // 00544664 jmp 0x00544668
    }
    c.eax = 0u;  // 00544666 xor eax, eax
loc_00544668:
    Push(c, 0x0u);  // 00544668 push 0x00
    Push(c, c.eax);  // 0054466A push eax
    Push(c, c.esi);  // 0054466B push esi
    Push(c, 0x0u);  // 0054466C push 0x00
    Push(c, 0x0u);  // 0054466E push 0x00
    Push(c, 0x0u);  // 00544670 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00544678);  // 00544672 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00544678 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0054467D add esp, 0x18
    if (c.eax != 0) {  // 00544682 jz 0x00544689
        c.eax = c.eax + 0x4u;  // 00544684 add eax, 0x04
        goto loc_0054468B;  // 00544687 jmp 0x0054468B
    }
    c.eax = 0u;  // 00544689 xor eax, eax
loc_0054468B:
    c.esi = R32(c.eax);  // 0054468B mov esi, [eax]
    Push(c, 0x10u);  // 0054468D push 0x10
    CallAt(c, R32(0x922928u), 0x00544695);  // 0054468F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00544695 add esp, 0x04
    if (c.eax != 0) {  // 0054469A jz 0x005446B1
        W32(c.eax, 0x7F4A1Cu);  // 0054469C mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 005446A2 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 005446A5 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x69u);  // 005446A8 mov dword ptr [eax+0x0C], 0x69
        goto loc_005446B3;  // 005446AF jmp 0x005446B3
    }
    c.eax = 0u;  // 005446B1 xor eax, eax
loc_005446B3:
    Push(c, 0x0u);  // 005446B3 push 0x00
    Push(c, c.eax);  // 005446B5 push eax
    Push(c, c.esi);  // 005446B6 push esi
    Push(c, 0x0u);  // 005446B7 push 0x00
    Push(c, 0x0u);  // 005446B9 push 0x00
    Push(c, 0x0u);  // 005446BB push 0x00
    CallAt(c, R32(0x92216Cu), 0x005446C3);  // 005446BD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005446C3 add esp, 0x18
loc_005446C6:
    c.ecx = R32(c.esp + 0x34u);  // 005446C6 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 005446CA pop edi
    c.esi = Pop(c);  // 005446CB pop esi
    W32(c.fs_base, c.ecx);  // 005446CC mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 005446D3 pop ebp
    c.esp = c.esp + 0x34u;  // 005446D4 add esp, 0x34
    return Ret(c);  // 005446D7 ret
}

// BroLvl_kasserine_Ev07PlayerClimbIntoHalftrack (00545720): calls the script interface's GScr_GetEntArray ("ev07_player_climb_into_halftrack"), the script interface's GScr_PlayerSetInt_58c, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_GetAngles, DynArray_Reserve12_PROLOGUE, the script interface's Scr_AnglesToForward, DynArray_Reserve12_PROLOGUE (13 times), the script interface's GScr_GetTagOrigin ("tag_passenger2"), DynArray_Reserve12_PROLOGUE, the script interface's GScr_GetTagAngles ("tag_passenger2"), the script interface's Scr_AnglesToForward, the script interface's GScr_GetTagOrigin ("tag_passenger2"), DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_Unlink, the script interface's GScr_LinkTo, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_GetOrigin, the script interface's Scr_Distance, DynArray_Reserve12_PROLOGUE (2 times), the script interface's Scr_VectorToAngles, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Reserve12_PROLOGUE, the script interface's GScr_MoveTo, Scr_WaitTill, Scr_Wait, the script interface's GScr_GetTagOrigin ("tag_passenger2"), the script interface's Player_Teleport, the script interface's GScr_Unlink, the script interface's Ent_AttachToTagWithOffset ("tag_passenger2"), the script interface's GScr_PlayerSetInt_58c, Scr_Free (2 times); sets to 1 the bytes +0x10, +0x90 of an object it holds (the level object for a notify); threads of BroScr_LetterboxFadeOn, BroScr_LerpPlayerAngles_2; in an SEH frame, its script strings released
void BroLvl_kasserine_Ev07PlayerClimbIntoHalftrack(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00545720 push 0xFFFFFFFF
    Push(c, 0x34AA68u);  // 00545722 push 0x34AA68
    c.eax = R32(c.fs_base);  // 00545727 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0054572D push eax
    W32(c.fs_base, c.esp);  // 0054572E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x78u;  // 00545735 sub esp, 0x78
    Push(c, c.ebx);  // 00545738 push ebx
    Push(c, c.ebp);  // 00545739 push ebp
    Push(c, c.esi);  // 0054573A push esi
    Push(c, c.edi);  // 0054573B push edi
    Push(c, 0x803D30u);  // 0054573C push 0x803D30
    c.ecx = c.esp + 0x14u;  // 00545741 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0054574A);  // 00545745 call 0x0011EB50
    c.edi = 0u;  // 0054574A xor edi, edi
    Push(c, c.edi);  // 0054574C push edi
    Push(c, c.edi);  // 0054574D push edi
    Push(c, c.edi);  // 0054574E push edi
    c.eax = c.esp + 0x1Cu;  // 0054574F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00545753 push 0xD786B4C
    Push(c, c.eax);  // 00545758 push eax
    W32(c.esp + 0xA4u, c.edi);  // 00545759 mov [esp+0xA4], edi
    CallAt(c, R32(0x9221C4u), 0x00545766);  // 00545760 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00545766 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00545769 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0054576D mov esi, eax
    W32(c.esp + 0x90u, 0xFFFFFFFFu);  // 0054576F mov dword ptr [esp+0x90], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0054577F);  // 0054577A call 0x0011D640
    c.ecx = R32(0x921E04u);  // 0054577F mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x7F8u);  // 00545785 mov eax, [ecx+0x7F8]
    Push(c, 0x1u);  // 0054578B push 0x01
    Push(c, c.eax);  // 0054578D push eax
    CallAt(c, R32(0x922844u), 0x00545794);  // 0054578E call [0x00922844]
    W32(c.esp + 0x30u, c.edi);  // 00545794 mov [esp+0x30], edi
    W32(c.esp + 0x34u, c.edi);  // 00545798 mov [esp+0x34], edi
    W32(c.esp + 0x38u, c.edi);  // 0054579C mov [esp+0x38], edi
    W32(c.esp + 0x98u, 0x1u);  // 005457A0 mov dword ptr [esp+0x98], 0x01
    W32(c.esp + 0x3Cu, c.edi);  // 005457AB mov [esp+0x3C], edi
    W32(c.esp + 0x40u, c.edi);  // 005457AF mov [esp+0x40], edi
    W32(c.esp + 0x44u, c.edi);  // 005457B3 mov [esp+0x44], edi
    LoadSS(c, 0, R32(0x922EB8u));  // 005457B7 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x78u;  // 005457BF lea edx, [esp+0x78]
    Push(c, c.esi);  // 005457C3 push esi
    Push(c, c.edx);  // 005457C4 push edx
    W8(c.esp + 0xA0u, uint8_t(0x2u));  // 005457C5 mov byte ptr [esp+0xA0], 0x02
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 005457CD movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 005457D3 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 005457D9 movss [esp+0x64], xmm0
    CallAt(c, R32(0x922B20u), 0x005457E5);  // 005457DF call [0x00922B20]
    c.edi = R32(c.eax);  // 005457E5 mov edi, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 005457E7 mov ebx, [eax+0x04]
    c.ebp = R32(c.eax + 0x8u);  // 005457EA mov ebp, [eax+0x08]
    c.eax = c.esp + 0x80u;  // 005457ED lea eax, [esp+0x80]
    Push(c, c.esi);  // 005457F4 push esi
    Push(c, c.eax);  // 005457F5 push eax
    W32(c.esp + 0x7Cu, c.edi);  // 005457F6 mov [esp+0x7C], edi
    W32(c.esp + 0x80u, c.ebx);  // 005457FA mov [esp+0x80], ebx
    W32(c.esp + 0x84u, c.ebp);  // 00545801 mov [esp+0x84], ebp
    CallAt(c, R32(0x922BA0u), 0x0054580E);  // 00545808 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0054580E mov ecx, [eax]
    W32(c.esp + 0x64u, c.ecx);  // 00545810 mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x4u);  // 00545814 mov edx, [eax+0x04]
    c.esp = c.esp + 0x18u;  // 00545817 add esp, 0x18
    W32(c.esp + 0x50u, c.edx);  // 0054581A mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 0054581E mov eax, [eax+0x08]
    Push(c, 0x4u);  // 00545821 push 0x04
    Push(c, 0x1u);  // 00545823 push 0x01
    c.ecx = c.esp + 0x30u;  // 00545825 lea ecx, [esp+0x30]
    W32(c.esp + 0x5Cu, c.eax);  // 00545829 mov [esp+0x5C], eax
    CallAt(c, 0x0045CDE0, 0x00545832);  // 0054582D call 0x0045CDE0
    c.esi = R32(c.esp + 0x28u);  // 00545832 mov esi, [esp+0x28]
    c.ecx = c.esi;  // 00545836 mov ecx, esi
    W32(c.ecx, c.edi);  // 00545838 mov [ecx], edi
    W32(c.ecx + 0x4u, c.ebx);  // 0054583A mov [ecx+0x04], ebx
    c.edx = c.esp + 0x4Cu;  // 0054583D lea edx, [esp+0x4C]
    Push(c, c.edx);  // 00545841 push edx
    c.eax = c.esp + 0x5Cu;  // 00545842 lea eax, [esp+0x5C]
    W32(c.ecx + 0x8u, c.ebp);  // 00545846 mov [ecx+0x08], ebp
    LoadSS(c, 0, R32(0x922EB8u));  // 00545849 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 00545851 push eax
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00545852 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00545858 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0054585E movss [esp+0x68], xmm0
    CallAt(c, R32(0x922290u), 0x0054586A);  // 00545864 call [0x00922290]
    c.esp = c.esp + 0x8u;  // 0054586A add esp, 0x08
    c.ecx = R32(c.esp + 0x58u);  // 0054586D mov ecx, [esp+0x58]
    c.edx = R32(c.esp + 0x5Cu);  // 00545871 mov edx, [esp+0x5C]
    c.eax = R32(c.esp + 0x60u);  // 00545875 mov eax, [esp+0x60]
    LoadSS(c, 1, R32(0x83EBECu));  // 00545879 movss xmm1, dword ptr [0x0083EBEC]
    W32(c.esp + 0x40u, c.ecx);  // 00545881 mov [esp+0x40], ecx
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 00545885 movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0054588B mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x64u));  // 0054588F addss xmm0, [esp+0x64]
    W32(c.esp + 0x44u, c.edx);  // 00545895 mov [esp+0x44], edx
    LoadSS(c, 3, R32(c.esp + 0x44u));  // 00545899 movss xmm3, dword ptr [esp+0x44]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 0054589F mulss xmm3, xmm1
    W32(c.esp + 0x48u, c.eax);  // 005458A3 mov [esp+0x48], eax
    LoadSS(c, 2, R32(c.esp + 0x48u));  // 005458A7 movss xmm2, dword ptr [esp+0x48]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 005458AD mulss xmm2, xmm1
    LoadSS(c, 1, R32(c.esp + 0x6Cu));  // 005458B1 movss xmm1, dword ptr [esp+0x6C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 005458B7 addss xmm1, xmm2
    LoadSS(c, 2, R32(c.esp + 0x68u));  // 005458BB movss xmm2, dword ptr [esp+0x68]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x83EB3Cu));  // 005458C1 addss xmm1, [0x0083EB3C]
    Push(c, 0x4u);  // 005458C9 push 0x04
    c.ebx = 0x1u;  // 005458CB mov ebx, 0x01
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 005458D0 addss xmm2, xmm3
    Push(c, c.ebx);  // 005458D4 push ebx
    c.ecx = c.esp + 0x3Cu;  // 005458D5 lea ecx, [esp+0x3C]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 005458D9 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[2].u[0]);  // 005458DF movss [esp+0x70], xmm2
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 005458E5 movss [esp+0x74], xmm1
    CallAt(c, 0x0045CDE0, 0x005458F0);  // 005458EB call 0x0045CDE0
    c.ebp = R32(c.esp + 0x34u);  // 005458F0 mov ebp, [esp+0x34]
    c.edx = R32(c.esp + 0x64u);  // 005458F4 mov edx, [esp+0x64]
    c.eax = R32(c.esp + 0x68u);  // 005458F8 mov eax, [esp+0x68]
    c.ecx = c.ebp;  // 005458FC mov ecx, ebp
    W32(c.ecx, c.edx);  // 005458FE mov [ecx], edx
    c.edx = R32(c.esp + 0x6Cu);  // 00545900 mov edx, [esp+0x6C]
    W32(c.ecx + 0x4u, c.eax);  // 00545904 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x30u);  // 00545907 mov eax, [esp+0x30]
    ua = c.eax;
    W32(c.ecx + 0x8u, c.edx);  // 0054590D mov [ecx+0x08], edx
    if (int32_t(ua) == 0) {  // 00545910 jnbe 0x00545922
        Push(c, 0x4u);  // 00545912 push 0x04
        Push(c, c.ebx);  // 00545914 push ebx
        c.ecx = c.esp + 0x30u;  // 00545915 lea ecx, [esp+0x30]
        CallAt(c, 0x0045CDE0, 0x0054591E);  // 00545919 call 0x0045CDE0
        c.esi = R32(c.esp + 0x28u);  // 0054591E mov esi, [esp+0x28]
    }
    ua = R32(c.esp + 0x30u); ub = c.ebx;
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 00545926 movss xmm0, dword ptr [esi+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7F4D98u));  // 0054592B addss xmm0, [0x007F4D98]
    LoadSS(c, 1, R32(c.esi + 0x4u));  // 00545933 movss xmm1, dword ptr [esi+0x04]
    LoadSS(c, 2, R32(c.esi));  // 00545938 movss xmm2, dword ptr [esi]
    W32(c.esp + 0x64u, c.xmm[2].u[0]);  // 0054593C movss [esp+0x64], xmm2
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 00545942 movss [esp+0x68], xmm1
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00545948 movss [esp+0x6C], xmm0
    if (ua > ub) {  // 0054594E jbe 0x00545955
        c.edi = c.esi + 0xCu;  // 00545950 lea edi, [esi+0x0C]
        goto loc_00545969;  // 00545953 jmp 0x00545969
    }
    Push(c, 0x5u);  // 00545955 push 0x05
    Push(c, 0x2u);  // 00545957 push 0x02
    c.ecx = c.esp + 0x30u;  // 00545959 lea ecx, [esp+0x30]
    CallAt(c, 0x0045CDE0, 0x00545962);  // 0054595D call 0x0045CDE0
    c.edi = R32(c.esp + 0x28u);  // 00545962 mov edi, [esp+0x28]
    c.edi = c.edi + 0xCu;  // 00545966 add edi, 0x0C
loc_00545969:
    c.ecx = R32(c.esp + 0x64u);  // 00545969 mov ecx, [esp+0x64]
    c.edx = R32(c.esp + 0x68u);  // 0054596D mov edx, [esp+0x68]
    c.eax = c.edi;  // 00545971 mov eax, edi
    W32(c.eax, c.ecx);  // 00545973 mov [eax], ecx
    c.ecx = R32(c.esp + 0x6Cu);  // 00545975 mov ecx, [esp+0x6C]
    W32(c.eax + 0x4u, c.edx);  // 00545979 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 0054597C mov [eax+0x08], ecx
    c.eax = R32(c.esp + 0x3Cu);  // 0054597F mov eax, [esp+0x3C]
    if (int32_t(c.eax) == 0) {  // 00545985 jnbe 0x00545997
        Push(c, 0x4u);  // 00545987 push 0x04
        Push(c, c.ebx);  // 00545989 push ebx
        c.ecx = c.esp + 0x3Cu;  // 0054598A lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x00545993);  // 0054598E call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 00545993 mov ebp, [esp+0x34]
    }
    ua = R32(c.esp + 0x3Cu); ub = c.ebx;
    LoadSS(c, 0, R32(c.ebp + 0x8u));  // 0054599B movss xmm0, dword ptr [ebp+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7F4D98u));  // 005459A0 addss xmm0, [0x007F4D98]
    LoadSS(c, 1, R32(c.ebp + 0x4u));  // 005459A8 movss xmm1, dword ptr [ebp+0x04]
    LoadSS(c, 2, R32(c.ebp));  // 005459AD movss xmm2, dword ptr [ebp]
    W32(c.esp + 0x64u, c.xmm[2].u[0]);  // 005459B2 movss [esp+0x64], xmm2
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 005459B8 movss [esp+0x68], xmm1
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 005459BE movss [esp+0x6C], xmm0
    if (ua > ub) {  // 005459C4 jbe 0x005459CB
        c.esi = c.ebp + 0xCu;  // 005459C6 lea esi, [ebp+0x0C]
        goto loc_005459E3;  // 005459C9 jmp 0x005459E3
    }
    Push(c, 0x5u);  // 005459CB push 0x05
    Push(c, 0x2u);  // 005459CD push 0x02
    c.ecx = c.esp + 0x3Cu;  // 005459CF lea ecx, [esp+0x3C]
    CallAt(c, 0x0045CDE0, 0x005459D8);  // 005459D3 call 0x0045CDE0
    c.esi = R32(c.esp + 0x34u);  // 005459D8 mov esi, [esp+0x34]
    c.ebp = R32(c.esp + 0x34u);  // 005459DC mov ebp, [esp+0x34]
    c.esi = c.esi + 0xCu;  // 005459E0 add esi, 0x0C
loc_005459E3:
    c.edx = R32(c.esp + 0x64u);  // 005459E3 mov edx, [esp+0x64]
    c.ecx = R32(c.esp + 0x68u);  // 005459E7 mov ecx, [esp+0x68]
    c.eax = c.esi;  // 005459EB mov eax, esi
    W32(c.eax, c.edx);  // 005459ED mov [eax], edx
    c.edx = R32(c.esp + 0x6Cu);  // 005459EF mov edx, [esp+0x6C]
    W32(c.eax + 0x4u, c.ecx);  // 005459F3 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.edx);  // 005459F6 mov [eax+0x08], edx
    if (R32(c.esp + 0x30u) > 0x1u) {  // 005459FE jbe 0x00545A04
        c.eax = c.edi;  // 00545A00 mov eax, edi
        goto loc_00545A18;  // 00545A02 jmp 0x00545A18
    }
    Push(c, 0x5u);  // 00545A04 push 0x05
    Push(c, 0x2u);  // 00545A06 push 0x02
    c.ecx = c.esp + 0x30u;  // 00545A08 lea ecx, [esp+0x30]
    CallAt(c, 0x0045CDE0, 0x00545A11);  // 00545A0C call 0x0045CDE0
    c.eax = R32(c.esp + 0x28u);  // 00545A11 mov eax, [esp+0x28]
    c.eax = c.eax + 0xCu;  // 00545A15 add eax, 0x0C
loc_00545A18:
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00545A18 movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 00545A1D movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 2, R32(c.eax));  // 00545A22 movss xmm2, dword ptr [eax]
    ua = R32(c.esp + 0x30u); ub = 0x2u;
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7F4D98u));  // 00545A2B addss xmm0, [0x007F4D98]
    W32(c.esp + 0x64u, c.xmm[2].u[0]);  // 00545A33 movss [esp+0x64], xmm2
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 00545A39 movss [esp+0x68], xmm1
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00545A3F movss [esp+0x6C], xmm0
    if (ua <= ub) {  // 00545A45 jnbe 0x00545A54
        Push(c, 0x6u);  // 00545A47 push 0x06
        Push(c, 0x3u);  // 00545A49 push 0x03
        c.ecx = c.esp + 0x30u;  // 00545A4B lea ecx, [esp+0x30]
        CallAt(c, 0x0045CDE0, 0x00545A54);  // 00545A4F call 0x0045CDE0
    }
    c.ebx = R32(c.esp + 0x28u);  // 00545A54 mov ebx, [esp+0x28]
    c.ecx = R32(c.esp + 0x64u);  // 00545A58 mov ecx, [esp+0x64]
    c.edx = R32(c.esp + 0x68u);  // 00545A5C mov edx, [esp+0x68]
    c.ebx = c.ebx + 0x18u;  // 00545A60 add ebx, 0x18
    c.eax = c.ebx;  // 00545A63 mov eax, ebx
    W32(c.eax, c.ecx);  // 00545A65 mov [eax], ecx
    c.ecx = R32(c.esp + 0x6Cu);  // 00545A67 mov ecx, [esp+0x6C]
    W32(c.eax + 0x4u, c.edx);  // 00545A6B mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 00545A6E mov [eax+0x08], ecx
    if (R32(c.esp + 0x3Cu) > 0x1u) {  // 00545A76 jbe 0x00545A81
        c.eax = c.esi;  // 00545A78 mov eax, esi
        c.esi = 0x2u;  // 00545A7A mov esi, 0x02
        goto loc_00545A9D;  // 00545A7F jmp 0x00545A9D
    }
    Push(c, 0x5u);  // 00545A81 push 0x05
    c.esi = 0x2u;  // 00545A83 mov esi, 0x02
    Push(c, c.esi);  // 00545A88 push esi
    c.ecx = c.esp + 0x3Cu;  // 00545A89 lea ecx, [esp+0x3C]
    CallAt(c, 0x0045CDE0, 0x00545A92);  // 00545A8D call 0x0045CDE0
    c.eax = R32(c.esp + 0x34u);  // 00545A92 mov eax, [esp+0x34]
    c.ebp = R32(c.esp + 0x34u);  // 00545A96 mov ebp, [esp+0x34]
    c.eax = c.eax + 0xCu;  // 00545A9A add eax, 0x0C
loc_00545A9D:
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00545A9D movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 00545AA2 movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 2, R32(c.eax));  // 00545AA7 movss xmm2, dword ptr [eax]
    ua = R32(c.esp + 0x3Cu); ub = c.esi;
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7F4D98u));  // 00545AAF addss xmm0, [0x007F4D98]
    W32(c.esp + 0x64u, c.xmm[2].u[0]);  // 00545AB7 movss [esp+0x64], xmm2
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 00545ABD movss [esp+0x68], xmm1
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00545AC3 movss [esp+0x6C], xmm0
    if (ua > ub) {  // 00545AC9 jbe 0x00545AD0
        c.edi = c.ebp + 0x18u;  // 00545ACB lea edi, [ebp+0x18]
        goto loc_00545AE8;  // 00545ACE jmp 0x00545AE8
    }
    Push(c, 0x6u);  // 00545AD0 push 0x06
    Push(c, 0x3u);  // 00545AD2 push 0x03
    c.ecx = c.esp + 0x3Cu;  // 00545AD4 lea ecx, [esp+0x3C]
    CallAt(c, 0x0045CDE0, 0x00545ADD);  // 00545AD8 call 0x0045CDE0
    c.edi = R32(c.esp + 0x34u);  // 00545ADD mov edi, [esp+0x34]
    c.ebp = R32(c.esp + 0x34u);  // 00545AE1 mov ebp, [esp+0x34]
    c.edi = c.edi + 0x18u;  // 00545AE5 add edi, 0x18
loc_00545AE8:
    c.edx = R32(c.esp + 0x64u);  // 00545AE8 mov edx, [esp+0x64]
    c.ecx = R32(c.esp + 0x68u);  // 00545AEC mov ecx, [esp+0x68]
    c.eax = c.edi;  // 00545AF0 mov eax, edi
    W32(c.eax, c.edx);  // 00545AF2 mov [eax], edx
    c.edx = R32(c.esp + 0x6Cu);  // 00545AF4 mov edx, [esp+0x6C]
    W32(c.eax + 0x4u, c.ecx);  // 00545AF8 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.edx);  // 00545AFB mov [eax+0x08], edx
    if (R32(c.esp + 0x30u) > c.esi) {  // 00545B02 jbe 0x00545B08
        c.eax = c.ebx;  // 00545B04 mov eax, ebx
        goto loc_00545B1C;  // 00545B06 jmp 0x00545B1C
    }
    Push(c, 0x6u);  // 00545B08 push 0x06
    Push(c, 0x3u);  // 00545B0A push 0x03
    c.ecx = c.esp + 0x30u;  // 00545B0C lea ecx, [esp+0x30]
    CallAt(c, 0x0045CDE0, 0x00545B15);  // 00545B10 call 0x0045CDE0
    c.eax = R32(c.esp + 0x28u);  // 00545B15 mov eax, [esp+0x28]
    c.eax = c.eax + 0x18u;  // 00545B19 add eax, 0x18
loc_00545B1C:
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00545B1C movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 00545B21 movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 2, R32(c.eax));  // 00545B26 movss xmm2, dword ptr [eax]
    c.eax = R32(c.esp + 0x30u);  // 00545B2A mov eax, [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7F4D98u));  // 00545B2E addss xmm0, [0x007F4D98]
    c.ebx = 0x3u;  // 00545B36 mov ebx, 0x03
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x64u, c.xmm[2].u[0]);  // 00545B3D movss [esp+0x64], xmm2
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 00545B43 movss [esp+0x68], xmm1
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00545B49 movss [esp+0x6C], xmm0
    if (ua <= ub) {  // 00545B4F jnbe 0x00545B5E
        Push(c, 0x7u);  // 00545B51 push 0x07
        Push(c, 0x4u);  // 00545B53 push 0x04
        c.ecx = c.esp + 0x30u;  // 00545B55 lea ecx, [esp+0x30]
        CallAt(c, 0x0045CDE0, 0x00545B5E);  // 00545B59 call 0x0045CDE0
    }
    c.eax = R32(c.esp + 0x28u);  // 00545B5E mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x64u);  // 00545B62 mov ecx, [esp+0x64]
    c.edx = R32(c.esp + 0x68u);  // 00545B66 mov edx, [esp+0x68]
    c.eax = c.eax + 0x24u;  // 00545B6A add eax, 0x24
    W32(c.eax, c.ecx);  // 00545B6D mov [eax], ecx
    c.ecx = R32(c.esp + 0x6Cu);  // 00545B6F mov ecx, [esp+0x6C]
    W32(c.eax + 0x4u, c.edx);  // 00545B73 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 00545B76 mov [eax+0x08], ecx
    if (R32(c.esp + 0x3Cu) > c.esi) {  // 00545B7D jbe 0x00545B83
        c.eax = c.edi;  // 00545B7F mov eax, edi
        goto loc_00545B9A;  // 00545B81 jmp 0x00545B9A
    }
    Push(c, 0x6u);  // 00545B83 push 0x06
    Push(c, c.ebx);  // 00545B85 push ebx
    c.ecx = c.esp + 0x3Cu;  // 00545B86 lea ecx, [esp+0x3C]
    CallAt(c, 0x0045CDE0, 0x00545B8F);  // 00545B8A call 0x0045CDE0
    c.eax = R32(c.esp + 0x34u);  // 00545B8F mov eax, [esp+0x34]
    c.ebp = R32(c.esp + 0x34u);  // 00545B93 mov ebp, [esp+0x34]
    c.eax = c.eax + 0x18u;  // 00545B97 add eax, 0x18
loc_00545B9A:
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00545B9A movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 00545B9F movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 2, R32(c.eax));  // 00545BA4 movss xmm2, dword ptr [eax]
    ua = R32(c.esp + 0x3Cu); ub = c.ebx;
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7F4D98u));  // 00545BAC addss xmm0, [0x007F4D98]
    W32(c.esp + 0x64u, c.xmm[2].u[0]);  // 00545BB4 movss [esp+0x64], xmm2
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 00545BBA movss [esp+0x68], xmm1
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00545BC0 movss [esp+0x6C], xmm0
    if (ua > ub) {  // 00545BC6 jbe 0x00545BCD
        c.eax = c.ebp + 0x24u;  // 00545BC8 lea eax, [ebp+0x24]
        goto loc_00545BE5;  // 00545BCB jmp 0x00545BE5
    }
    Push(c, 0x7u);  // 00545BCD push 0x07
    Push(c, 0x4u);  // 00545BCF push 0x04
    c.ecx = c.esp + 0x3Cu;  // 00545BD1 lea ecx, [esp+0x3C]
    CallAt(c, 0x0045CDE0, 0x00545BDA);  // 00545BD5 call 0x0045CDE0
    c.eax = R32(c.esp + 0x34u);  // 00545BDA mov eax, [esp+0x34]
    c.ebp = R32(c.esp + 0x34u);  // 00545BDE mov ebp, [esp+0x34]
    c.eax = c.eax + 0x24u;  // 00545BE2 add eax, 0x24
loc_00545BE5:
    c.edx = R32(c.esp + 0x64u);  // 00545BE5 mov edx, [esp+0x64]
    c.ecx = R32(c.esp + 0x68u);  // 00545BE9 mov ecx, [esp+0x68]
    W32(c.eax, c.edx);  // 00545BED mov [eax], edx
    c.edx = R32(c.esp + 0x6Cu);  // 00545BEF mov edx, [esp+0x6C]
    W32(c.eax + 0x4u, c.ecx);  // 00545BF3 mov [eax+0x04], ecx
    Push(c, 0x7F5C08u);  // 00545BF6 push 0x7F5C08
    c.ecx = c.esp + 0x14u;  // 00545BFB lea ecx, [esp+0x14]
    W32(c.eax + 0x8u, c.edx);  // 00545BFF mov [eax+0x08], edx
    CallAt(c, 0x0011EB50, 0x00545C07);  // 00545C02 call 0x0011EB50
    c.eax = R32(0x921E04u);  // 00545C07 mov eax, [0x00921E04]
    LoadSS(c, 0, R32(0x922EB8u));  // 00545C0C movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.eax + 0x898u);  // 00545C14 mov eax, [eax+0x898]
    c.ecx = c.esp + 0x10u;  // 00545C1A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00545C1E push ecx
    c.edx = c.esp + 0x5Cu;  // 00545C1F lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00545C23 push edx
    Push(c, c.eax);  // 00545C24 push eax
    W8(c.esp + 0x9Cu, uint8_t(0x3u));  // 00545C25 mov byte ptr [esp+0x9C], 0x03
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00545C2D movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00545C33 movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00545C39 movss [esp+0x6C], xmm0
    CallAt(c, R32(0x92261Cu), 0x00545C45);  // 00545C3F call [0x0092261C]
    c.eax = R32(c.esp + 0x64u);  // 00545C45 mov eax, [esp+0x64]
    c.edx = R32(c.esp + 0x6Cu);  // 00545C49 mov edx, [esp+0x6C]
    c.ecx = R32(c.esp + 0x68u);  // 00545C4D mov ecx, [esp+0x68]
    W32(c.esp + 0x70u, c.eax);  // 00545C51 mov [esp+0x70], eax
    c.eax = R32(c.esp + 0x3Cu);  // 00545C55 mov eax, [esp+0x3C]
    LoadSS(c, 2, R32(c.esp + 0x70u));  // 00545C59 movss xmm2, dword ptr [esp+0x70]
    W32(c.esp + 0x78u, c.edx);  // 00545C5F mov [esp+0x78], edx
    LoadSS(c, 0, R32(c.esp + 0x78u));  // 00545C63 movss xmm0, dword ptr [esp+0x78]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EF04u);  // 00545C69 subss xmm0, [0x0083EF04]
    W32(c.esp + 0x74u, c.ecx);  // 00545C71 mov [esp+0x74], ecx
    LoadSS(c, 1, R32(c.esp + 0x74u));  // 00545C75 movss xmm1, dword ptr [esp+0x74]
    c.esi = 0x4u;  // 00545C7B mov esi, 0x04
    c.esp = c.esp + 0xCu;  // 00545C80 add esp, 0x0C
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x64u, c.xmm[2].u[0]);  // 00545C85 movss [esp+0x64], xmm2
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 00545C8B movss [esp+0x68], xmm1
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00545C91 movss [esp+0x6C], xmm0
    if (ua <= ub) {  // 00545C97 jnbe 0x00545CA6
        Push(c, 0x8u);  // 00545C99 push 0x08
        Push(c, 0x5u);  // 00545C9B push 0x05
        c.ecx = c.esp + 0x30u;  // 00545C9D lea ecx, [esp+0x30]
        CallAt(c, 0x0045CDE0, 0x00545CA6);  // 00545CA1 call 0x0045CDE0
    }
    c.eax = R32(c.esp + 0x28u);  // 00545CA6 mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x64u);  // 00545CAA mov ecx, [esp+0x64]
    c.edx = R32(c.esp + 0x68u);  // 00545CAE mov edx, [esp+0x68]
    c.eax = c.eax + 0x30u;  // 00545CB2 add eax, 0x30
    W32(c.eax, c.ecx);  // 00545CB5 mov [eax], ecx
    c.ecx = R32(c.esp + 0x6Cu);  // 00545CB7 mov ecx, [esp+0x6C]
    W32(c.eax + 0x4u, c.edx);  // 00545CBB mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 00545CBE mov [eax+0x08], ecx
    c.ecx = c.esp + 0x10u;  // 00545CC1 lea ecx, [esp+0x10]
    W8(c.esp + 0x90u, uint8_t(0x2u));  // 00545CC5 mov byte ptr [esp+0x90], 0x02
    CallAt(c, 0x0011D640, 0x00545CD2);  // 00545CCD call 0x0011D640
    Push(c, 0x7F5C08u);  // 00545CD2 push 0x7F5C08
    c.ecx = c.esp + 0x14u;  // 00545CD7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00545CE0);  // 00545CDB call 0x0011EB50
    c.edx = R32(0x921E04u);  // 00545CE0 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x898u);  // 00545CE6 mov eax, [edx+0x898]
    LoadSS(c, 0, R32(0x922EB8u));  // 00545CEC movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x10u;  // 00545CF4 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00545CF8 push ecx
    c.edx = c.esp + 0x5Cu;  // 00545CF9 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00545CFD push edx
    Push(c, c.eax);  // 00545CFE push eax
    W8(c.esp + 0x9Cu, uint8_t(0x4u));  // 00545CFF mov byte ptr [esp+0x9C], 0x04
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00545D07 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00545D0D movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00545D13 movss [esp+0x6C], xmm0
    CallAt(c, R32(0x922620u), 0x00545D1F);  // 00545D19 call [0x00922620]
    c.eax = R32(c.esp + 0x64u);  // 00545D1F mov eax, [esp+0x64]
    c.ecx = R32(c.esp + 0x68u);  // 00545D23 mov ecx, [esp+0x68]
    LoadSS(c, 0, R32(0x922EB8u));  // 00545D27 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x6Cu);  // 00545D2F mov edx, [esp+0x6C]
    W32(c.esp + 0x7Cu, c.eax);  // 00545D33 mov [esp+0x7C], eax
    c.eax = c.esp + 0x7Cu;  // 00545D37 lea eax, [esp+0x7C]
    W32(c.esp + 0x80u, c.ecx);  // 00545D3B mov [esp+0x80], ecx
    Push(c, c.eax);  // 00545D42 push eax
    c.ecx = c.esp + 0x74u;  // 00545D43 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 00545D47 push ecx
    W32(c.esp + 0x8Cu, c.edx);  // 00545D48 mov [esp+0x8C], edx
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00545D4F movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 00545D55 movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 00545D5B movss [esp+0x80], xmm0
    CallAt(c, R32(0x922290u), 0x00545D6A);  // 00545D64 call [0x00922290]
    c.ecx = R32(c.esp + 0x80u);  // 00545D6A mov ecx, [esp+0x80]
    c.edx = R32(c.esp + 0x78u);  // 00545D71 mov edx, [esp+0x78]
    c.eax = R32(c.esp + 0x7Cu);  // 00545D75 mov eax, [esp+0x7C]
    W32(c.esp + 0x5Cu, c.ecx);  // 00545D79 mov [esp+0x5C], ecx
    c.esp = c.esp + 0x14u;  // 00545D7D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00545D80 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.edx);  // 00545D84 mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.eax);  // 00545D88 mov [esp+0x44], eax
    W8(c.esp + 0x90u, uint8_t(0x2u));  // 00545D8C mov byte ptr [esp+0x90], 0x02
    CallAt(c, 0x0011D640, 0x00545D99);  // 00545D94 call 0x0011D640
    Push(c, 0x7F5C08u);  // 00545D99 push 0x7F5C08
    c.ecx = c.esp + 0x14u;  // 00545D9E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00545DA7);  // 00545DA2 call 0x0011EB50
    LoadSS(c, 1, R32(0x83EBECu));  // 00545DA7 movss xmm1, dword ptr [0x0083EBEC]
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 00545DAF movss xmm0, dword ptr [esp+0x48]
    c.edx = R32(0x921E04u);  // 00545DB5 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x898u);  // 00545DBB mov eax, [edx+0x898]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00545DC1 mulss xmm0, xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00545DC5 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 00545DCB movss xmm0, dword ptr [esp+0x44]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00545DD1 mulss xmm0, xmm1
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00545DD5 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 00545DDB movss xmm0, dword ptr [esp+0x40]
    c.ecx = c.esp + 0x10u;  // 00545DE1 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00545DE5 push ecx
    c.edx = c.esp + 0x68u;  // 00545DE6 lea edx, [esp+0x68]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00545DEA mulss xmm0, xmm1
    Push(c, c.edx);  // 00545DEE push edx
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00545DEF movss [esp+0x78], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00545DF5 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 00545DFD push eax
    W8(c.esp + 0x9Cu, uint8_t(0x5u));  // 00545DFE mov byte ptr [esp+0x9C], 0x05
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00545E06 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00545E0C movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00545E12 movss [esp+0x78], xmm0
    CallAt(c, R32(0x92261Cu), 0x00545E1E);  // 00545E18 call [0x0092261C]
    c.esp = c.esp + 0xCu;  // 00545E1E add esp, 0x0C
    c.eax = R32(c.esp + 0x64u);  // 00545E21 mov eax, [esp+0x64]
    c.edx = R32(c.esp + 0x6Cu);  // 00545E25 mov edx, [esp+0x6C]
    c.ecx = R32(c.esp + 0x68u);  // 00545E29 mov ecx, [esp+0x68]
    W32(c.esp + 0x58u, c.eax);  // 00545E2D mov [esp+0x58], eax
    LoadSS(c, 2, R32(c.esp + 0x58u));  // 00545E31 movss xmm2, dword ptr [esp+0x58]
    ua = R32(c.esp + 0x3Cu); ub = c.esi;
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x70u));  // 00545E3B addss xmm2, [esp+0x70]
    W32(c.esp + 0x60u, c.edx);  // 00545E41 mov [esp+0x60], edx
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 00545E45 movss xmm0, dword ptr [esp+0x60]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 00545E4B addss xmm0, [esp+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EE38u));  // 00545E51 addss xmm0, [0x0083EE38]
    W32(c.esp + 0x5Cu, c.ecx);  // 00545E59 mov [esp+0x5C], ecx
    LoadSS(c, 1, R32(c.esp + 0x5Cu));  // 00545E5D movss xmm1, dword ptr [esp+0x5C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x18u));  // 00545E63 addss xmm1, [esp+0x18]
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 00545E69 movss [esp+0x58], xmm2
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 00545E6F movss [esp+0x5C], xmm1
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00545E75 movss [esp+0x60], xmm0
    if (ua > ub) {  // 00545E7B jbe 0x00545E82
        c.eax = c.ebp + 0x30u;  // 00545E7D lea eax, [ebp+0x30]
        goto loc_00545E9A;  // 00545E80 jmp 0x00545E9A
    }
    Push(c, 0x8u);  // 00545E82 push 0x08
    Push(c, 0x5u);  // 00545E84 push 0x05
    c.ecx = c.esp + 0x3Cu;  // 00545E86 lea ecx, [esp+0x3C]
    CallAt(c, 0x0045CDE0, 0x00545E8F);  // 00545E8A call 0x0045CDE0
    c.eax = R32(c.esp + 0x34u);  // 00545E8F mov eax, [esp+0x34]
    c.ebp = R32(c.esp + 0x34u);  // 00545E93 mov ebp, [esp+0x34]
    c.eax = c.eax + 0x30u;  // 00545E97 add eax, 0x30
loc_00545E9A:
    c.ecx = R32(c.esp + 0x58u);  // 00545E9A mov ecx, [esp+0x58]
    c.edx = R32(c.esp + 0x5Cu);  // 00545E9E mov edx, [esp+0x5C]
    W32(c.eax, c.ecx);  // 00545EA2 mov [eax], ecx
    c.ecx = R32(c.esp + 0x60u);  // 00545EA4 mov ecx, [esp+0x60]
    W32(c.eax + 0x4u, c.edx);  // 00545EA8 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 00545EAB mov [eax+0x08], ecx
    c.ecx = c.esp + 0x10u;  // 00545EAE lea ecx, [esp+0x10]
    W8(c.esp + 0x90u, uint8_t(0x2u));  // 00545EB2 mov byte ptr [esp+0x90], 0x02
    CallAt(c, 0x0011D640, 0x00545EBF);  // 00545EBA call 0x0011D640
    Push(c, 0x83AB88u);  // 00545EBF push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00545EC4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00545ECD);  // 00545EC8 call 0x0011EB50
    c.edx = R32(0x921E18u);  // 00545ECD mov edx, [0x00921E18]
    Push(c, c.edx);  // 00545ED3 push edx
    c.eax = c.esp + 0x68u;  // 00545ED4 lea eax, [esp+0x68]
    Push(c, c.eax);  // 00545ED8 push eax
    W8(c.esp + 0x98u, uint8_t(0x6u));  // 00545ED9 mov byte ptr [esp+0x98], 0x06
    CallAt(c, R32(0x922B20u), 0x00545EE7);  // 00545EE1 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00545EE7 mov ecx, [eax]
    W32(c.esp + 0x78u, c.ecx);  // 00545EE9 mov [esp+0x78], ecx
    c.edx = R32(c.eax + 0x4u);  // 00545EED mov edx, [eax+0x04]
    W32(c.esp + 0x7Cu, c.edx);  // 00545EF0 mov [esp+0x7C], edx
    c.eax = R32(c.eax + 0x8u);  // 00545EF4 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00545EF7 push 0x00
    c.ecx = c.esp + 0x7Cu;  // 00545EF9 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 00545EFD push ecx
    c.edx = c.esp + 0x20u;  // 00545EFE lea edx, [esp+0x20]
    Push(c, c.edx);  // 00545F02 push edx
    W32(c.esp + 0x8Cu, c.eax);  // 00545F03 mov [esp+0x8C], eax
    CallAt(c, R32(0x9222F0u), 0x00545F10);  // 00545F0A call [0x009222F0]
    c.esi = c.eax;  // 00545F10 mov esi, eax
    c.esp = c.esp + 0x14u;  // 00545F12 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00545F15 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.esi);  // 00545F19 mov [esp+0x20], esi
    W8(c.esp + 0x90u, uint8_t(0x2u));  // 00545F1D mov byte ptr [esp+0x90], 0x02
    CallAt(c, 0x0011D640, 0x00545F2A);  // 00545F25 call 0x0011D640
    c.eax = R32(0x921E18u);  // 00545F2A mov eax, [0x00921E18]
    Push(c, c.eax);  // 00545F2F push eax
    CallAt(c, R32(0x92250Cu), 0x00545F36);  // 00545F30 call [0x0092250C]
    c.ecx = R32(0x921E18u);  // 00545F36 mov ecx, [0x00921E18]
    Push(c, c.esi);  // 00545F3C push esi
    Push(c, c.ecx);  // 00545F3D push ecx
    CallAt(c, R32(0x9224FCu), 0x00545F44);  // 00545F3E call [0x009224FC]
    c.edx = R32(c.esp + 0x3Cu);  // 00545F44 mov edx, [esp+0x3C]
    c.eax = 0u;  // 00545F48 xor eax, eax
    c.esp = c.esp + 0xCu;  // 00545F4A add esp, 0x0C
    c.esi = 0u;  // 00545F4D xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 00545F51 setnle al
    if (c.eax == 0) goto loc_005461C2;  // 00545F56 jz 0x005461C2
    c.esp = c.esp;  // 00545F5C lea esp, [esp]
loc_00545F60:
    if (c.esi != 0x1u) goto loc_00545FC1;  // 00545F63 jnz 0x00545FC1
    c.eax = R32(0x921E04u);  // 00545F65 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 00545F6C jz 0x00545F73
        c.eax = c.eax + 0x4u;  // 00545F6E add eax, 0x04
        goto loc_00545F75;  // 00545F71 jmp 0x00545F75
    }
    c.eax = 0u;  // 00545F73 xor eax, eax
loc_00545F75:
    c.xmm[0] = X86Xmm{};  // 00545F75 xorps xmm0, xmm0
    c.edi = R32(c.eax);  // 00545F78 mov edi, [eax]
    Push(c, 0x14u);  // 00545F7A push 0x14
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00545F7C movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922928u), 0x00545F88);  // 00545F82 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00545F88 add esp, 0x04
    if (c.eax != 0) {  // 00545F8D jz 0x00545FAC
        c.edx = R32(c.esp + 0x18u);  // 00545F8F mov edx, [esp+0x18]
        W32(c.eax, 0x7F4BE4u);  // 00545F93 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 00545F99 mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.edi);  // 00545FA0 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.edx);  // 00545FA3 mov [eax+0x0C], edx
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 00545FA6 mov byte ptr [eax+0x10], 0x01
        goto loc_00545FAE;  // 00545FAA jmp 0x00545FAE
    }
    c.eax = 0u;  // 00545FAC xor eax, eax
loc_00545FAE:
    Push(c, 0x0u);  // 00545FAE push 0x00
    Push(c, c.eax);  // 00545FB0 push eax
    Push(c, c.edi);  // 00545FB1 push edi
    Push(c, 0x0u);  // 00545FB2 push 0x00
    Push(c, 0x0u);  // 00545FB4 push 0x00
    Push(c, 0x0u);  // 00545FB6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00545FBE);  // 00545FB8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00545FBE add esp, 0x18
loc_00545FC1:
    if (c.esi >= R32(c.esp + 0x30u)) {  // 00545FC5 jb 0x00545FD8
        c.ecx = c.esi + 0x4u;  // 00545FC7 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00545FCA push ecx
        c.edx = c.esi + 0x1u;  // 00545FCB lea edx, [esi+0x01]
        Push(c, c.edx);  // 00545FCE push edx
        c.ecx = c.esp + 0x30u;  // 00545FCF lea ecx, [esp+0x30]
        CallAt(c, 0x0045CDE0, 0x00545FD8);  // 00545FD3 call 0x0045CDE0
    }
    c.ecx = R32(0x921E18u);  // 00545FD8 mov ecx, [0x00921E18]
    c.eax = R32(c.esp + 0x28u);  // 00545FDE mov eax, [esp+0x28]
    c.edi = c.esi + c.esi * 2;  // 00545FE2 lea edi, [esi+esi*2]
    Push(c, c.ecx);  // 00545FE5 push ecx
    c.edx = c.esp + 0x80u;  // 00545FE6 lea edx, [esp+0x80]
    c.edi = c.edi << 2u;  // 00545FED shl edi, 0x02
    Push(c, c.edx);  // 00545FF0 push edx
    c.ebp = c.edi + c.eax * 1;  // 00545FF1 lea ebp, [edi+eax*1]
    CallAt(c, R32(0x922B20u), 0x00545FFA);  // 00545FF4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00545FFA mov ecx, [eax]
    W32(c.esp + 0x78u, c.ecx);  // 00545FFC mov [esp+0x78], ecx
    c.edx = R32(c.eax + 0x4u);  // 00546000 mov edx, [eax+0x04]
    W32(c.esp + 0x7Cu, c.edx);  // 00546003 mov [esp+0x7C], edx
    c.eax = R32(c.eax + 0x8u);  // 00546007 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x78u;  // 0054600A lea ecx, [esp+0x78]
    Push(c, c.ebp);  // 0054600E push ebp
    Push(c, c.ecx);  // 0054600F push ecx
    W32(c.esp + 0x88u, c.eax);  // 00546010 mov [esp+0x88], eax
    CallAt(c, R32(0x922268u), 0x0054601D);  // 00546017 call [0x00922268]
    { uint32_t ea = (uint32_t)(0x83EF7Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0054601D fmul [0x0083EF7C]
    c.eax = R32(c.esp + 0x40u);  // 00546023 mov eax, [esp+0x40]
    c.esp = c.esp + 0x10u;  // 00546027 add esp, 0x10
    ua = c.esi; ub = c.eax;
    FstpF(c, c.esp + 0x10u);  // 0054602C fstp [esp+0x10]
    if (ua >= ub) {  // 00546030 jb 0x0054604A
        c.edx = c.esi + 0x4u;  // 00546032 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00546035 push edx
        c.eax = c.esi + 0x1u;  // 00546036 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00546039 push eax
        c.ecx = c.esp + 0x30u;  // 0054603A lea ecx, [esp+0x30]
        CallAt(c, 0x0045CDE0, 0x00546043);  // 0054603E call 0x0045CDE0
        c.ecx = R32(c.esp + 0x28u);  // 00546043 mov ecx, [esp+0x28]
        c.ebp = c.edi + c.ecx * 1;  // 00546047 lea ebp, [edi+ecx*1]
    }
    LoadSS(c, 0, R32(c.ebp + 0x4u));  // 0054604A movss xmm0, dword ptr [ebp+0x04]
    ua = c.esi; ub = R32(c.esp + 0x3Cu);
    LoadSS(c, 1, R32(c.ebp + 0x8u));  // 00546053 movss xmm1, dword ptr [ebp+0x08]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x83EB3Cu));  // 00546058 addss xmm1, [0x0083EB3C]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00546060 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.ebp));  // 00546066 movss xmm0, dword ptr [ebp]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0054606B movss [esp+0x14], xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00546071 movss [esp+0x40], xmm0
    if (ua >= ub) {  // 00546077 jb 0x00546090
        c.eax = c.esi + 0x4u;  // 00546079 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0054607C push eax
        c.ecx = c.esi + 0x1u;  // 0054607D lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00546080 push ecx
        c.ecx = c.esp + 0x3Cu;  // 00546081 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0054608A);  // 00546085 call 0x0045CDE0
        LoadSS(c, 1, R32(c.esp + 0x14u));  // 0054608A movss xmm1, dword ptr [esp+0x14]
    }
    c.edx = R32(c.esp + 0x34u);  // 00546090 mov edx, [esp+0x34]
    LoadSS(c, 0, R32(c.edi + c.edx * 1 + 0x8u));  // 00546094 movss xmm0, dword ptr [edi+edx*1+0x08]
    LoadSS(c, 2, R32(c.edi + c.edx * 1));  // 0054609A movss xmm2, dword ptr [edi+edx*1]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x40u);  // 0054609F subss xmm2, [esp+0x40]
    c.eax = c.edi + c.edx * 1;  // 005460A5 lea eax, [edi+edx*1]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 005460A8 subss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 005460AC movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x1Cu);  // 005460B1 subss xmm1, [esp+0x1C]
    c.eax = c.esp + 0x58u;  // 005460B7 lea eax, [esp+0x58]
    Push(c, c.eax);  // 005460BB push eax
    c.ecx = c.esp + 0x68u;  // 005460BC lea ecx, [esp+0x68]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 005460C0 movss [esp+0x64], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 005460C6 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 005460CE push ecx
    W32(c.esp + 0x60u, c.xmm[2].u[0]);  // 005460CF movss [esp+0x60], xmm2
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 005460D5 movss [esp+0x64], xmm1
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 005460DB movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 005460E1 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 005460E7 movss [esp+0x74], xmm0
    CallAt(c, R32(0x922284u), 0x005460F3);  // 005460ED call [0x00922284]
    c.ebx = R32(0x921E18u);  // 005460F3 mov ebx, [0x00921E18]
    Push(c, 0x20u);  // 005460F9 push 0x20
    CallAt(c, R32(0x922928u), 0x00546101);  // 005460FB call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00546101 add esp, 0x0C
    if (c.eax != 0) {  // 00546106 jz 0x0054613C
        c.ecx = R32(c.esp + 0x64u);  // 00546108 mov ecx, [esp+0x64]
        c.edx = c.eax + 0xCu;  // 0054610C lea edx, [eax+0x0C]
        W32(c.eax, 0x7F4C08u);  // 0054610F mov dword ptr [eax], 0x7F4C08
        W32(c.eax + 0x4u, 0x123900u);  // 00546115 mov dword ptr [eax+0x04], 0x123900
        W32(c.eax + 0x8u, c.ebx);  // 0054611C mov [eax+0x08], ebx
        W32(c.edx, c.ecx);  // 0054611F mov [edx], ecx
        c.ecx = R32(c.esp + 0x68u);  // 00546121 mov ecx, [esp+0x68]
        W32(c.edx + 0x4u, c.ecx);  // 00546125 mov [edx+0x04], ecx
        c.ecx = R32(c.esp + 0x6Cu);  // 00546128 mov ecx, [esp+0x6C]
        W32(c.edx + 0x8u, c.ecx);  // 0054612C mov [edx+0x08], ecx
        c.edx = R32(c.esp + 0x10u);  // 0054612F mov edx, [esp+0x10]
        W32(c.eax + 0x18u, c.edx);  // 00546133 mov [eax+0x18], edx
        W8(c.eax + 0x1Cu, uint8_t(0x0u));  // 00546136 mov byte ptr [eax+0x1C], 0x00
        goto loc_0054613E;  // 0054613A jmp 0x0054613E
    }
    c.eax = 0u;  // 0054613C xor eax, eax
loc_0054613E:
    Push(c, 0x0u);  // 0054613E push 0x00
    Push(c, c.eax);  // 00546140 push eax
    Push(c, c.ebx);  // 00546141 push ebx
    Push(c, 0x0u);  // 00546142 push 0x00
    Push(c, 0x0u);  // 00546144 push 0x00
    Push(c, 0x0u);  // 00546146 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054614E);  // 00546148 call [0x0092216C]
    c.eax = R32(c.esp + 0x48u);  // 0054614E mov eax, [esp+0x48]
    c.esp = c.esp + 0x18u;  // 00546152 add esp, 0x18
    if (c.esi >= c.eax) {  // 00546157 jb 0x00546171
        c.eax = c.esi + 0x4u;  // 00546159 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0054615C push eax
        c.ecx = c.esi + 0x1u;  // 0054615D lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00546160 push ecx
        c.ecx = c.esp + 0x30u;  // 00546161 lea ecx, [esp+0x30]
        CallAt(c, 0x0045CDE0, 0x0054616A);  // 00546165 call 0x0045CDE0
        c.edx = R32(c.esp + 0x28u);  // 0054616A mov edx, [esp+0x28]
        c.ebp = c.edi + c.edx * 1;  // 0054616E lea ebp, [edi+edx*1]
    }
    c.eax = R32(c.esp + 0x10u);  // 00546171 mov eax, [esp+0x10]
    c.edi = R32(c.esp + 0x20u);  // 00546175 mov edi, [esp+0x20]
    Push(c, 0x0u);  // 00546179 push 0x00
    Push(c, 0x0u);  // 0054617B push 0x00
    Push(c, c.eax);  // 0054617D push eax
    Push(c, c.ebp);  // 0054617E push ebp
    Push(c, c.edi);  // 0054617F push edi
    CallAt(c, R32(0x922794u), 0x00546186);  // 00546180 call [0x00922794]
    c.esp = c.esp + 0x14u;  // 00546186 add esp, 0x14
    c.eax = 0x2A63B2D6u;  // 00546189 mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 0054618E push eax
    Push(c, c.ecx);  // 0054618F push ecx
    c.eax = c.esp;  // 00546190 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00546192 mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 00546196 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0054619D);  // 00546198 call 0x0011E570
    Push(c, 0x3E800000u);  // 0054619D push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x005461A7);  // 005461A2 call 0x0011E4F0
    c.edx = R32(c.esp + 0x3Cu);  // 005461A7 mov edx, [esp+0x3C]
    c.esp = c.esp + 0xCu;  // 005461AB add esp, 0x0C
    c.esi = c.esi + 1u;  // 005461AE inc esi
    c.eax = 0u;  // 005461AF xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 005461B3 setl al
    if (c.eax != 0) goto loc_00545F60;  // 005461B8 jnz 0x00545F60
    c.ebp = R32(c.esp + 0x34u);  // 005461BE mov ebp, [esp+0x34]
loc_005461C2:
    Push(c, 0x7F5C08u);  // 005461C2 push 0x7F5C08
    c.ecx = c.esp + 0x14u;  // 005461C7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005461D0);  // 005461CB call 0x0011EB50
    c.ecx = R32(0x921E04u);  // 005461D0 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x898u);  // 005461D6 mov eax, [ecx+0x898]
    LoadSS(c, 0, R32(0x922EB8u));  // 005461DC movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x10u;  // 005461E4 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005461E8 push edx
    c.ecx = c.esp + 0x68u;  // 005461E9 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 005461ED push ecx
    Push(c, c.eax);  // 005461EE push eax
    W8(c.esp + 0x9Cu, uint8_t(0x7u));  // 005461EF mov byte ptr [esp+0x9C], 0x07
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 005461F7 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 005461FD movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00546203 movss [esp+0x78], xmm0
    CallAt(c, R32(0x92261Cu), 0x0054620F);  // 00546209 call [0x0092261C]
    c.ecx = R32(c.esp + 0x78u);  // 0054620F mov ecx, [esp+0x78]
    c.edx = R32(c.esp + 0x70u);  // 00546213 mov edx, [esp+0x70]
    c.eax = R32(c.esp + 0x74u);  // 00546217 mov eax, [esp+0x74]
    W32(c.esp + 0x6Cu, c.ecx);  // 0054621B mov [esp+0x6C], ecx
    c.esp = c.esp + 0xCu;  // 0054621F add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00546222 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.edx);  // 00546226 mov [esp+0x58], edx
    W32(c.esp + 0x5Cu, c.eax);  // 0054622A mov [esp+0x5C], eax
    W8(c.esp + 0x90u, uint8_t(0x2u));  // 0054622E mov byte ptr [esp+0x90], 0x02
    CallAt(c, 0x0011D640, 0x0054623B);  // 00546236 call 0x0011D640
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 0054623B movss xmm0, dword ptr [esp+0x60]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EF04u);  // 00546241 subss xmm0, [0x0083EF04]
    LoadSS(c, 1, R32(c.esp + 0x5Cu));  // 00546249 movss xmm1, dword ptr [esp+0x5C]
    LoadSS(c, 2, R32(c.esp + 0x58u));  // 0054624F movss xmm2, dword ptr [esp+0x58]
    c.edx = R32(0x921E04u);  // 00546255 mov edx, [0x00921E04]
    c.ecx = c.esp + 0x70u;  // 0054625B lea ecx, [esp+0x70]
    W32(c.esp + 0x70u, c.xmm[2].u[0]);  // 0054625F movss [esp+0x70], xmm2
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 00546265 movss [esp+0x74], xmm1
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0054626B movss [esp+0x78], xmm0
    c.eax = R32(c.edx + 0x7F8u);  // 00546271 mov eax, [edx+0x7F8]
    Push(c, c.ecx);  // 00546277 push ecx
    Push(c, c.eax);  // 00546278 push eax
    CallAt(c, R32(0x9227F4u), 0x0054627F);  // 00546279 call [0x009227F4]
    c.edx = R32(0x921E18u);  // 0054627F mov edx, [0x00921E18]
    Push(c, c.edx);  // 00546285 push edx
    CallAt(c, R32(0x92250Cu), 0x0054628C);  // 00546286 call [0x0092250C]
    c.esp = c.esp + 0xCu;  // 0054628C add esp, 0x0C
    Push(c, 0x7F5C08u);  // 0054628F push 0x7F5C08
    c.ecx = c.esp + 0x18u;  // 00546294 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0054629D);  // 00546298 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0054629D xorps xmm0, xmm0
    c.eax = R32(0x921E04u);  // 005462A0 mov eax, [0x00921E04]
    c.edx = c.esp + 0x70u;  // 005462A5 lea edx, [esp+0x70]
    Push(c, c.edx);  // 005462A9 push edx
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 005462AA movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 005462B0 movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 005462B6 movss [esp+0x7C], xmm0
    c.ecx = R32(c.eax + 0x898u);  // 005462BC mov ecx, [eax+0x898]
    c.eax = R32(c.eax + 0x7F8u);  // 005462C2 mov eax, [eax+0x7F8]
    c.edx = c.esp + 0x18u;  // 005462C8 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005462CC push edx
    Push(c, c.ecx);  // 005462CD push ecx
    Push(c, c.eax);  // 005462CE push eax
    W8(c.esp + 0xA0u, uint8_t(0x8u));  // 005462CF mov byte ptr [esp+0xA0], 0x08
    CallAt(c, R32(0x922500u), 0x005462DD);  // 005462D7 call [0x00922500]
    c.esp = c.esp + 0x10u;  // 005462DD add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005462E0 lea ecx, [esp+0x14]
    W8(c.esp + 0x90u, uint8_t(0x2u));  // 005462E4 mov byte ptr [esp+0x90], 0x02
    CallAt(c, 0x0011D640, 0x005462F1);  // 005462EC call 0x0011D640
    c.eax = R32(0x921E04u);  // 005462F1 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x7F8u);  // 005462F6 mov eax, [eax+0x7F8]
    Push(c, 0x0u);  // 005462FC push 0x00
    Push(c, c.eax);  // 005462FE push eax
    CallAt(c, R32(0x922844u), 0x00546305);  // 005462FF call [0x00922844]
    c.esp = c.esp + 0x8u;  // 00546305 add esp, 0x08
    ua = c.ebp;
    W8(c.esp + 0x90u, uint8_t(0x1u));  // 0054630A mov byte ptr [esp+0x90], 0x01
    if (ua != 0) {  // 00546312 jz 0x0054631D
        Push(c, c.ebp);  // 00546314 push ebp
        CallAt(c, 0x002F5E10, 0x0054631A);  // 00546315 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0054631A add esp, 0x04
    }
    c.eax = R32(c.esp + 0x28u);  // 0054631D mov eax, [esp+0x28]
    ua = c.eax;
    W32(c.esp + 0x90u, 0xFFFFFFFFu);  // 00546323 mov dword ptr [esp+0x90], 0xFFFFFFFF
    if (ua != 0) {  // 0054632E jz 0x00546339
        Push(c, c.eax);  // 00546330 push eax
        CallAt(c, 0x002F5E10, 0x00546336);  // 00546331 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00546336 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x88u);  // 00546339 mov ecx, [esp+0x88]
    c.edi = Pop(c);  // 00546340 pop edi
    c.esi = Pop(c);  // 00546341 pop esi
    c.ebp = Pop(c);  // 00546342 pop ebp
    W32(c.fs_base, c.ecx);  // 00546343 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0054634A pop ebx
    c.esp = c.esp + 0x84u;  // 0054634B add esp, 0x84
    return Ret(c);  // 00546351 ret
}

// BroLvl_kassrine_ScrIface_Jump9E8_ScriptKeyTable_Find_bldg_exp_a (005478F8): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Vehicle_SetTurretTargetVec, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_DistanceSquared, _ftol, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrEnt_GetOrigin, the script interface's GScr_LocationalTraceSurface, a tail jump to 0x5473F1, the script interface's GScr_Vehicle_SetSpeed, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrEnt_GetOrigin, the script interface's Scr_QueueNotify, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Vehicle_SetTurretTargetVec, the script interface's ScrIface_Alloc, a tail jump to 0x5476E0, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_QueueNotify, the script interface's Vehicle_GetSpeedMph, _ftol, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_Vehicle_SetSpeed, a tail jump to 0x547446, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_Vehicle_FireWeapon, the script interface's ScrEnt_GetOrigin, the script interface's GScr_LocationalTraceSurface, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_SetOrigin, the script interface's GScr_PlaySound ("bldg_exp_a"), the script interface's GScr_PlaySound ("Building_explo"), Scr_Wait, the script interface's ScrEnt_GetMaxhealth, the script interface's GScr_DoDamage, a tail jump to 0x5478A1, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Vehicle_SetTurretTargetVec, Scr_Wait, the script interface's GScr_Vehicle_FireWeapon, the script interface's Scr_RandomFloatRange, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_DistanceSquared, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Vehicle_SetTurretTargetVec, Scr_Wait, the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToForward, the script interface's ScrEnt_GetOrigin (2 times), Scr_Wait, the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToForward, the script interface's ScrEnt_GetOrigin (2 times), Scr_Wait, a tail jump to 0x5471A0, the script interface's GScr_MissionFailed (notify hashes 0x4A61E3FB, 0x744FCCC2, 0x40A00000, 0x5597AE36, 0x62B73B4D, 0xEB04625E, 0x41C80000, 0x3E99999A, 0x450CA000, 0x40000000, 0x3EB851EC, 0x3F000000, 0x40C00000, 0x40600000, 0x3DCCCCCD, 0xFFFFFFFF); in an SEH frame, its script strings released
void BroLvl_kassrine_ScrIface_Jump9E8_ScriptKeyTable_Find_bldg_exp_a(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    goto loc_005478F8;
loc_005471A0:
    Push(c, c.esi);  // 005471A0 push esi
    CallAt(c, 0x0011DB20, 0x005471A6);  // 005471A1 call 0x0011DB20
    c.edi = c.eax;  // 005471A6 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005471A8 add esp, 0x04
    if (c.edi == 0) {  // 005471AD jnz 0x005471B4
        c.edi = 0x922E94u;  // 005471AF mov edi, 0x922E94
    }
    Push(c, 0x4A61E3FBu);  // 005471B4 push 0x4A61E3FB
    c.ecx = c.edi;  // 005471B9 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005471C0);  // 005471BB call 0x0011DB70
    if (c.eax == 0) {  // 005471C2 jnz 0x005471E5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005471C4 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0xBCu, uint8_t((c.ecx & 0xFF)));  // 005471CA mov byte ptr [esp+0xBC], cl
        c.edx = R32(c.esp + 0xBCu);  // 005471D1 mov edx, [esp+0xBC]
        Push(c, c.edx);  // 005471D8 push edx
        Push(c, 0x4A61E3FBu);  // 005471D9 push 0x4A61E3FB
        c.ecx = c.edi;  // 005471DE mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005471E5);  // 005471E0 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) {  // 005471E8 jz 0x00547233
        c.eax = R32(0x921E04u);  // 005471EA mov eax, [0x00921E04]
        c.ecx = R32(c.eax + 0x7F8u);  // 005471EF mov ecx, [eax+0x7F8]
        Push(c, c.ecx);  // 005471F5 push ecx
        c.edx = c.esp + 0x23Cu;  // 005471F6 lea edx, [esp+0x23C]
        Push(c, c.edx);  // 005471FD push edx
        CallAt(c, R32(0x922B20u), 0x00547204);  // 005471FE call [0x00922B20]
        c.ecx = R32(c.eax);  // 00547204 mov ecx, [eax]
        W32(c.esp + 0x198u, c.ecx);  // 00547206 mov [esp+0x198], ecx
        c.edx = R32(c.eax + 0x4u);  // 0054720D mov edx, [eax+0x04]
        c.ecx = c.esp + 0x198u;  // 00547210 lea ecx, [esp+0x198]
        W32(c.esp + 0x19Cu, c.edx);  // 00547217 mov [esp+0x19C], edx
        c.eax = R32(c.eax + 0x8u);  // 0054721E mov eax, [eax+0x08]
        Push(c, c.ecx);  // 00547221 push ecx
        Push(c, c.esi);  // 00547222 push esi
        W32(c.esp + 0x1A8u, c.eax);  // 00547223 mov [esp+0x1A8], eax
        CallAt(c, R32(0x9228C8u), 0x00547230);  // 0054722A call [0x009228C8]
        c.esp = c.esp + 0x10u;  // 00547230 add esp, 0x10
    }
    c.edx = R32(0x921E04u);  // 00547233 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x7F8u);  // 00547239 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 0054723F push eax
    c.ecx = c.esp + 0x290u;  // 00547240 lea ecx, [esp+0x290]
    Push(c, c.ecx);  // 00547247 push ecx
    CallAt(c, R32(0x922B20u), 0x0054724E);  // 00547248 call [0x00922B20]
    c.edx = R32(c.eax);  // 0054724E mov edx, [eax]
    W32(c.esp + 0x120u, c.edx);  // 00547250 mov [esp+0x120], edx
    c.ecx = R32(c.eax + 0x4u);  // 00547257 mov ecx, [eax+0x04]
    W32(c.esp + 0x124u, c.ecx);  // 0054725A mov [esp+0x124], ecx
    c.edx = R32(c.eax + 0x8u);  // 00547261 mov edx, [eax+0x08]
    c.eax = c.esp + 0x288u;  // 00547264 lea eax, [esp+0x288]
    Push(c, c.esi);  // 0054726B push esi
    Push(c, c.eax);  // 0054726C push eax
    W32(c.esp + 0x130u, c.edx);  // 0054726D mov [esp+0x130], edx
    CallAt(c, R32(0x922B20u), 0x0054727A);  // 00547274 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0054727A mov ecx, [eax]
    W32(c.esp + 0x17Cu, c.ecx);  // 0054727C mov [esp+0x17C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00547283 mov edx, [eax+0x04]
    W32(c.esp + 0x180u, c.edx);  // 00547286 mov [esp+0x180], edx
    c.eax = R32(c.eax + 0x8u);  // 0054728D mov eax, [eax+0x08]
    c.ecx = c.esp + 0x128u;  // 00547290 lea ecx, [esp+0x128]
    Push(c, c.ecx);  // 00547297 push ecx
    c.edx = c.esp + 0x180u;  // 00547298 lea edx, [esp+0x180]
    Push(c, c.edx);  // 0054729F push edx
    W32(c.esp + 0x18Cu, c.eax);  // 005472A0 mov [esp+0x18C], eax
    CallAt(c, R32(0x92226Cu), 0x005472AD);  // 005472A7 call [0x0092226C]
    CallAt(c, 0x001F0BF4, 0x005472B2);  // 005472AD call 0x001F0BF4
    c.ebx = c.eax;  // 005472B2 mov ebx, eax
    Push(c, c.esi);  // 005472B4 push esi
    W32(c.esp + 0x28u, c.ebx);  // 005472B5 mov [esp+0x28], ebx
    CallAt(c, 0x0011DB20, 0x005472BE);  // 005472B9 call 0x0011DB20
    c.edi = c.eax;  // 005472BE mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 005472C0 add esp, 0x1C
    if (c.edi == 0) {  // 005472C5 jnz 0x005472CC
        c.edi = 0x922E94u;  // 005472C7 mov edi, 0x922E94
    }
    Push(c, 0x744FCCC2u);  // 005472CC push 0x744FCCC2
    c.ecx = c.edi;  // 005472D1 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005472D8);  // 005472D3 call 0x0011DB70
    if (c.eax == 0) {  // 005472DA jnz 0x005472FC
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005472DC mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0xACu, uint8_t((c.eax & 0xFF)));  // 005472E1 mov byte ptr [esp+0xAC], al
        c.ecx = R32(c.esp + 0xACu);  // 005472E8 mov ecx, [esp+0xAC]
        Push(c, c.ecx);  // 005472EF push ecx
        Push(c, 0x744FCCC2u);  // 005472F0 push 0x744FCCC2
        c.ecx = c.edi;  // 005472F5 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005472FC);  // 005472F7 call 0x0011EA10
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005472FC mov cl, byte ptr [eax]
    c.eax = 0u;  // 005472FE xor eax, eax
    if ((c.ecx & 0xFF) == 0) goto loc_005475BC;  // 00547302 jz 0x005475BC
    c.edx = R32(c.esp + 0xCu);  // 00547308 mov edx, [esp+0x0C]
    SetLow8(c.ebx, 0u);  // 0054730C xor bl, bl
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(0x15F900u)) ? 1u : 0u);  // 00547314 setnle al
    if (c.eax != 0) {  // 00547319 jz 0x00547365
        Push(c, c.esi);  // 0054731B push esi
        CallAt(c, 0x0011DB20, 0x00547321);  // 0054731C call 0x0011DB20
        c.edi = c.eax;  // 00547321 mov edi, eax
        c.esp = c.esp + 0x4u;  // 00547323 add esp, 0x04
        if (c.edi == 0) {  // 00547328 jnz 0x0054732F
            c.edi = 0x922E94u;  // 0054732A mov edi, 0x922E94
        }
        Push(c, 0x744FCCC2u);  // 0054732F push 0x744FCCC2
        c.ecx = c.edi;  // 00547334 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x0054733B);  // 00547336 call 0x0011DB70
        if (c.eax == 0) {  // 0054733D jnz 0x00547360
            SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0054733F mov dl, byte ptr [0x00922ED0]
            W8(c.esp + 0xDCu, uint8_t((c.edx & 0xFF)));  // 00547345 mov byte ptr [esp+0xDC], dl
            c.eax = R32(c.esp + 0xDCu);  // 0054734C mov eax, [esp+0xDC]
            Push(c, c.eax);  // 00547353 push eax
            Push(c, 0x744FCCC2u);  // 00547354 push 0x744FCCC2
            c.ecx = c.edi;  // 00547359 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x00547360);  // 0054735B call 0x0011EA10
        }
        W8(c.eax, uint8_t(0x0u));  // 00547360 mov byte ptr [eax], 0x00
        SetLow8(c.ebx, 0x1u);  // 00547363 mov bl, 0x01
    }
    c.ecx = R32(c.esp + 0x48u);  // 00547365 mov ecx, [esp+0x48]
    Push(c, c.ecx);  // 00547369 push ecx
    c.edx = c.esp + 0x1DCu;  // 0054736A lea edx, [esp+0x1DC]
    Push(c, c.edx);  // 00547371 push edx
    CallAt(c, R32(0x922B20u), 0x00547378);  // 00547372 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00547378 mov ecx, [eax]
    W32(c.esp + 0x1B0u, c.ecx);  // 0054737A mov [esp+0x1B0], ecx
    c.edx = R32(c.eax + 0x4u);  // 00547381 mov edx, [eax+0x04]
    Push(c, c.esi);  // 00547384 push esi
    W32(c.esp + 0x1B8u, c.edx);  // 00547385 mov [esp+0x1B8], edx
    c.eax = R32(c.eax + 0x8u);  // 0054738C mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0054738F push 0x00
    c.ecx = c.esp + 0x1B8u;  // 00547391 lea ecx, [esp+0x1B8]
    Push(c, c.ecx);  // 00547398 push ecx
    c.edx = c.esp + 0x64u;  // 00547399 lea edx, [esp+0x64]
    W32(c.esp + 0x1C4u, c.eax);  // 0054739D mov [esp+0x1C4], eax
    Push(c, c.edx);  // 005473A4 push edx
    c.eax = c.esp + 0x10Cu;  // 005473A5 lea eax, [esp+0x10C]
    Push(c, c.eax);  // 005473AC push eax
    CallAt(c, R32(0x922414u), 0x005473B3);  // 005473AD call [0x00922414]
    LoadSS(c, 0, R32(0x83EB20u));  // 005473B3 movss xmm0, dword ptr [0x0083EB20]
    c.esp = c.esp + 0x1Cu;  // 005473BB add esp, 0x1C
    if (!(c.xmm[0].f[0] > F(c.esp + 0xF4u))) {  // 005473C6 jnbe 0x005473CC
        if ((c.ebx & 0xFF) == 0) goto loc_00547442;  // 005473CA jz 0x00547442
    }
    c.ecx = R32(c.esp + 0x28u);  // 005473CC mov ecx, [esp+0x28]
    ua = c.ecx; ub = R32(0x922EC0u);
    Push(c, 0x40A00000u);  // 005473D6 push 0x40A00000
    if (ua != ub) {  // 005473DB jz 0x005473EC
        { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 005473DD fild [esp+0x2C]
        FstpF(c, c.esp + 0x14u);  // 005473E1 fstp [esp+0x14]
        c.edx = R32(c.esp + 0x14u);  // 005473E5 mov edx, [esp+0x14]
        Push(c, c.edx);  // 005473E9 push edx
        goto loc_005473F1;  // 005473EA jmp 0x005473F1
    }
    Push(c, 0x40A00000u);  // 005473EC push 0x40A00000
loc_005473F1:
    Push(c, c.esi);  // 005473F1 push esi
    CallAt(c, R32(0x922890u), 0x005473F8);  // 005473F2 call [0x00922890]
    c.esp = c.esp + 0xCu;  // 005473F8 add esp, 0x0C
    Push(c, c.esi);  // 005473FB push esi
    CallAt(c, 0x0011DB20, 0x00547401);  // 005473FC call 0x0011DB20
    c.edi = c.eax;  // 00547401 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00547403 add esp, 0x04
    if (c.edi == 0) {  // 00547408 jnz 0x0054740F
        c.edi = 0x922E94u;  // 0054740A mov edi, 0x922E94
    }
    Push(c, 0x5597AE36u);  // 0054740F push 0x5597AE36
    c.ecx = c.edi;  // 00547414 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0054741B);  // 00547416 call 0x0011DB70
    if (c.eax == 0) {  // 0054741D jnz 0x0054743F
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0054741F mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0xECu, uint8_t((c.eax & 0xFF)));  // 00547424 mov byte ptr [esp+0xEC], al
        c.ecx = R32(c.esp + 0xECu);  // 0054742B mov ecx, [esp+0xEC]
        Push(c, c.ecx);  // 00547432 push ecx
        Push(c, 0x5597AE36u);  // 00547433 push 0x5597AE36
        c.ecx = c.edi;  // 00547438 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0054743F);  // 0054743A call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 0054743F mov byte ptr [eax], 0x00
loc_00547442:
    c.ebx = R32(c.esp + 0xCu);  // 00547442 mov ebx, [esp+0x0C]
loc_00547446:
    Push(c, c.esi);  // 00547446 push esi
    CallAt(c, 0x0011DB20, 0x0054744C);  // 00547447 call 0x0011DB20
    c.edi = c.eax;  // 0054744C mov edi, eax
    c.esp = c.esp + 0x4u;  // 0054744E add esp, 0x04
    if (c.edi == 0) {  // 00547453 jnz 0x0054745A
        c.edi = 0x922E94u;  // 00547455 mov edi, 0x922E94
    }
    Push(c, 0x744FCCC2u);  // 0054745A push 0x744FCCC2
    c.ecx = c.edi;  // 0054745F mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00547466);  // 00547461 call 0x0011DB70
    if (c.eax == 0) {  // 00547468 jnz 0x0054748A
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0054746A mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0xCCu, uint8_t((c.eax & 0xFF)));  // 0054746F mov byte ptr [esp+0xCC], al
        c.ecx = R32(c.esp + 0xCCu);  // 00547476 mov ecx, [esp+0xCC]
        Push(c, c.ecx);  // 0054747D push ecx
        Push(c, 0x744FCCC2u);  // 0054747E push 0x744FCCC2
        c.ecx = c.edi;  // 00547483 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0054748A);  // 00547485 call 0x0011EA10
    }
    ua = uint32_t(R8(c.eax)); ub = 0x0u;
    c.edx = R32(0x921E04u);  // 0054748D mov edx, [0x00921E04]
    if (ua == ub) goto loc_005479A1;  // 00547493 jz 0x005479A1
    c.eax = R32(c.edx + 0x7F8u);  // 00547499 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 0054749F push eax
    c.ecx = c.esp + 0x1B8u;  // 005474A0 lea ecx, [esp+0x1B8]
    Push(c, c.ecx);  // 005474A7 push ecx
    CallAt(c, R32(0x922B20u), 0x005474AE);  // 005474A8 call [0x00922B20]
    c.edx = R32(c.eax);  // 005474AE mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005474B0 mov ecx, [eax+0x04]
    W32(c.esp + 0x80u, c.edx);  // 005474B3 mov [esp+0x80], edx
    c.edx = R32(c.eax + 0x8u);  // 005474BA mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x80u));  // 005474BD movss xmm2, dword ptr [esp+0x80]
    W32(c.esp + 0x88u, c.edx);  // 005474C6 mov [esp+0x88], edx
    LoadSS(c, 0, R32(c.esp + 0x88u));  // 005474CD movss xmm0, dword ptr [esp+0x88]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB3Cu));  // 005474D6 addss xmm0, [0x0083EB3C]
    W32(c.esp + 0x84u, c.ecx);  // 005474DE mov [esp+0x84], ecx
    LoadSS(c, 1, R32(c.esp + 0x84u));  // 005474E5 movss xmm1, dword ptr [esp+0x84]
    W32(c.esp + 0x8Cu, c.xmm[2].u[0]);  // 005474EE movss [esp+0x8C], xmm2
    c.eax = R32(c.esp + 0x8Cu);  // 005474F7 mov eax, [esp+0x8C]
    W32(c.esp + 0x90u, c.xmm[1].u[0]);  // 005474FE movss [esp+0x90], xmm1
    c.ecx = R32(c.esp + 0x90u);  // 00547507 mov ecx, [esp+0x90]
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0054750E movss [esp+0x94], xmm0
    c.edx = R32(c.esp + 0x94u);  // 00547517 mov edx, [esp+0x94]
    Push(c, 0x744FCCC2u);  // 0054751E push 0x744FCCC2
    Push(c, c.esi);  // 00547523 push esi
    W32(c.esp + 0x60u, c.eax);  // 00547524 mov [esp+0x60], eax
    W32(c.esp + 0x64u, c.ecx);  // 00547528 mov [esp+0x64], ecx
    W32(c.esp + 0x68u, c.edx);  // 0054752C mov [esp+0x68], edx
    CallAt(c, R32(0x9221A4u), 0x00547536);  // 00547530 call [0x009221A4]
    c.eax = R32(0x921E04u);  // 00547536 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0054753B mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 00547541 push ecx
    c.edx = c.esp + 0x204u;  // 00547542 lea edx, [esp+0x204]
    Push(c, c.edx);  // 00547549 push edx
    CallAt(c, R32(0x922B20u), 0x00547550);  // 0054754A call [0x00922B20]
    c.ecx = R32(c.eax);  // 00547550 mov ecx, [eax]
    W32(c.esp + 0x154u, c.ecx);  // 00547552 mov [esp+0x154], ecx
    c.edx = R32(c.eax + 0x4u);  // 00547559 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x154u;  // 0054755C lea ecx, [esp+0x154]
    W32(c.esp + 0x158u, c.edx);  // 00547563 mov [esp+0x158], edx
    c.eax = R32(c.eax + 0x8u);  // 0054756A mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0054756D push ecx
    Push(c, c.esi);  // 0054756E push esi
    W32(c.esp + 0x164u, c.eax);  // 0054756F mov [esp+0x164], eax
    CallAt(c, R32(0x9228C8u), 0x0054757C);  // 00547576 call [0x009228C8]
    LoadSS(c, 0, R32(0x83EBA8u));  // 0054757C movss xmm0, dword ptr [0x0083EBA8]
    Push(c, 0x10u);  // 00547584 push 0x10
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 00547586 movss [esp+0x98], xmm0
    CallAt(c, R32(0x922928u), 0x00547595);  // 0054758F call [0x00922928]
    c.esp = c.esp + 0x24u;  // 00547595 add esp, 0x24
    if (c.eax == 0) goto loc_005476DE;  // 0054759A jz 0x005476DE
    c.edx = R32(c.esp + 0x74u);  // 005475A0 mov edx, [esp+0x74]
    W32(c.eax, 0x7F4A70u);  // 005475A4 mov dword ptr [eax], 0x7F4A70
    W32(c.eax + 0x4u, 0x53BA70u);  // 005475AA mov dword ptr [eax+0x04], 0x53BA70
    W32(c.eax + 0x8u, c.esi);  // 005475B1 mov [eax+0x08], esi
    W32(c.eax + 0xCu, c.edx);  // 005475B4 mov [eax+0x0C], edx
    goto loc_005476E0;  // 005475B7 jmp 0x005476E0
loc_005475BC:
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(0xC5C10u)) ? 1u : 0u);  // 005475C2 setl al
    if (c.eax == 0) goto loc_00547446;  // 005475C7 jz 0x00547446
    Push(c, c.esi);  // 005475CD push esi
    CallAt(c, 0x0011DB20, 0x005475D3);  // 005475CE call 0x0011DB20
    c.edi = c.eax;  // 005475D3 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005475D5 add esp, 0x04
    if (c.edi == 0) {  // 005475DA jnz 0x005475E1
        c.edi = 0x922E94u;  // 005475DC mov edi, 0x922E94
    }
    Push(c, 0x744FCCC2u);  // 005475E1 push 0x744FCCC2
    c.ecx = c.edi;  // 005475E6 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005475ED);  // 005475E8 call 0x0011DB70
    if (c.eax == 0) {  // 005475EF jnz 0x00547612
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 005475F1 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0xE0u, uint8_t((c.edx & 0xFF)));  // 005475F7 mov byte ptr [esp+0xE0], dl
        c.eax = R32(c.esp + 0xE0u);  // 005475FE mov eax, [esp+0xE0]
        Push(c, c.eax);  // 00547605 push eax
        Push(c, 0x744FCCC2u);  // 00547606 push 0x744FCCC2
        c.ecx = c.edi;  // 0054760B mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00547612);  // 0054760D call 0x0011EA10
    }
    Push(c, c.esi);  // 00547612 push esi
    W8(c.eax, uint8_t(0x1u));  // 00547613 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011DB20, 0x0054761B);  // 00547616 call 0x0011DB20
    c.edi = c.eax;  // 0054761B mov edi, eax
    c.esp = c.esp + 0x4u;  // 0054761D add esp, 0x04
    if (c.edi == 0) {  // 00547622 jnz 0x00547629
        c.edi = 0x922E94u;  // 00547624 mov edi, 0x922E94
    }
    Push(c, 0x62B73B4Du);  // 00547629 push 0x62B73B4D
    c.ecx = c.edi;  // 0054762E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00547635);  // 00547630 call 0x0011DB70
    if (c.eax == 0) {  // 00547637 jnz 0x0054765A
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00547639 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0xE8u, uint8_t((c.ecx & 0xFF)));  // 0054763F mov byte ptr [esp+0xE8], cl
        c.edx = R32(c.esp + 0xE8u);  // 00547646 mov edx, [esp+0xE8]
        Push(c, c.edx);  // 0054764D push edx
        Push(c, 0x62B73B4Du);  // 0054764E push 0x62B73B4D
        c.ecx = c.edi;  // 00547653 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0054765A);  // 00547655 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 0054765A mov byte ptr [eax], 0x00
    c.eax = R32(c.esp + 0x2ACu);  // 0054765D mov eax, [esp+0x2AC]
    Push(c, 0xEB04625Eu);  // 00547664 push 0xEB04625E
    Push(c, c.eax);  // 00547669 push eax
    CallAt(c, R32(0x9221A4u), 0x00547670);  // 0054766A call [0x009221A4]
    Push(c, c.esi);  // 00547670 push esi
    CallAt(c, R32(0x9228A4u), 0x00547677);  // 00547671 call [0x009228A4]
    CallAt(c, 0x001F0BF4, 0x0054767C);  // 00547677 call 0x001F0BF4
    Push(c, c.esi);  // 0054767C push esi
    W32(c.esp + 0x38u, c.eax);  // 0054767D mov [esp+0x38], eax
    CallAt(c, 0x0011DB20, 0x00547686);  // 00547681 call 0x0011DB20
    c.edi = c.eax;  // 00547686 mov edi, eax
    c.esp = c.esp + 0x10u;  // 00547688 add esp, 0x10
    if (c.edi == 0) {  // 0054768D jnz 0x00547694
        c.edi = 0x922E94u;  // 0054768F mov edi, 0x922E94
    }
    Push(c, 0x5597AE36u);  // 00547694 push 0x5597AE36
    c.ecx = c.edi;  // 00547699 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005476A0);  // 0054769B call 0x0011DB70
    if (c.eax == 0) {  // 005476A2 jnz 0x005476C5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005476A4 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0xF0u, uint8_t((c.ecx & 0xFF)));  // 005476AA mov byte ptr [esp+0xF0], cl
        c.edx = R32(c.esp + 0xF0u);  // 005476B1 mov edx, [esp+0xF0]
        Push(c, c.edx);  // 005476B8 push edx
        Push(c, 0x5597AE36u);  // 005476B9 push 0x5597AE36
        c.ecx = c.edi;  // 005476BE mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005476C5);  // 005476C0 call 0x0011EA10
    }
    Push(c, 0x41C80000u);  // 005476C5 push 0x41C80000
    Push(c, 0x0u);  // 005476CA push 0x00
    Push(c, c.esi);  // 005476CC push esi
    W8(c.eax, uint8_t(0x1u));  // 005476CD mov byte ptr [eax], 0x01
    CallAt(c, R32(0x922890u), 0x005476D6);  // 005476D0 call [0x00922890]
    c.esp = c.esp + 0xCu;  // 005476D6 add esp, 0x0C
    goto loc_00547446;  // 005476D9 jmp 0x00547446
loc_005476DE:
    c.eax = 0u;  // 005476DE xor eax, eax
loc_005476E0:
    Push(c, 0x0u);  // 005476E0 push 0x00
    Push(c, c.eax);  // 005476E2 push eax
    Push(c, c.esi);  // 005476E3 push esi
    Push(c, 0x0u);  // 005476E4 push 0x00
    Push(c, 0x0u);  // 005476E6 push 0x00
    Push(c, 0x0u);  // 005476E8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005476F0);  // 005476EA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005476F0 add esp, 0x18
    c.eax = 0x9D0B017Du;  // 005476F3 mov eax, 0x9D0B017D
    Push(c, c.eax);  // 005476F8 push eax
    Push(c, c.ecx);  // 005476F9 push ecx
    c.eax = c.esp;  // 005476FA mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005476FC mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 00547700 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00547707);  // 00547702 call 0x0011E570
    Push(c, c.esi);  // 00547707 push esi
    CallAt(c, R32(0x9228D4u), 0x0054770E);  // 00547708 call [0x009228D4]
    c.eax = R32(c.esp + 0x54u);  // 0054770E mov eax, [esp+0x54]
    Push(c, c.eax);  // 00547712 push eax
    c.ecx = c.esp + 0x278u;  // 00547713 lea ecx, [esp+0x278]
    Push(c, c.ecx);  // 0054771A push ecx
    CallAt(c, R32(0x922B20u), 0x00547721);  // 0054771B call [0x00922B20]
    c.edx = R32(c.eax);  // 00547721 mov edx, [eax]
    W32(c.esp + 0x1B0u, c.edx);  // 00547723 mov [esp+0x1B0], edx
    c.ecx = R32(c.eax + 0x4u);  // 0054772A mov ecx, [eax+0x04]
    Push(c, c.esi);  // 0054772D push esi
    W32(c.esp + 0x1B8u, c.ecx);  // 0054772E mov [esp+0x1B8], ecx
    c.edx = R32(c.eax + 0x8u);  // 00547735 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 00547738 push 0x00
    c.eax = c.esp + 0x1B8u;  // 0054773A lea eax, [esp+0x1B8]
    Push(c, c.eax);  // 00547741 push eax
    c.ecx = c.esp + 0x70u;  // 00547742 lea ecx, [esp+0x70]
    W32(c.esp + 0x1C4u, c.edx);  // 00547746 mov [esp+0x1C4], edx
    Push(c, c.ecx);  // 0054774D push ecx
    c.edx = c.esp + 0x118u;  // 0054774E lea edx, [esp+0x118]
    Push(c, c.edx);  // 00547755 push edx
    CallAt(c, R32(0x922414u), 0x0054775C);  // 00547756 call [0x00922414]
    LoadSS(c, 0, R32(c.esp + 0x11Cu));  // 0054775C movss xmm0, dword ptr [esp+0x11C]
    c.esp = c.esp + 0x28u;  // 00547765 add esp, 0x28
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 0054776F lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00547773 jp 0x0054789D
        c.eax = R32(0x921E04u);  // 00547779 mov eax, [0x00921E04]
        c.ecx = R32(c.eax + 0x7F8u);  // 0054777E mov ecx, [eax+0x7F8]
        Push(c, c.ecx);  // 00547784 push ecx
        c.edx = c.esp + 0x20Cu;  // 00547785 lea edx, [esp+0x20C]
        Push(c, c.edx);  // 0054778C push edx
        CallAt(c, R32(0x922B20u), 0x00547793);  // 0054778D call [0x00922B20]
        c.edx = R32(c.eax);  // 00547793 mov edx, [eax]
        c.edi = R32(c.esp + 0x4Cu);  // 00547795 mov edi, [esp+0x4C]
        Push(c, c.ecx);  // 00547799 push ecx
        c.ecx = c.esp;  // 0054779A mov ecx, esp
        W32(c.ecx, c.edx);  // 0054779C mov [ecx], edx
        c.edx = R32(c.eax + 0x4u);  // 0054779E mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 005477A1 mov eax, [eax+0x08]
        W32(c.ecx + 0x4u, c.edx);  // 005477A4 mov [ecx+0x04], edx
        Push(c, c.edi);  // 005477A7 push edi
        W32(c.ecx + 0x8u, c.eax);  // 005477A8 mov [ecx+0x08], eax
        CallAt(c, R32(0x922B24u), 0x005477B1);  // 005477AB call [0x00922B24]
        c.esp = c.esp + 0x10u;  // 005477B1 add esp, 0x10
        Push(c, 0x803B98u);  // 005477B4 push 0x803B98
        c.ecx = c.esp + 0x50u;  // 005477B9 lea ecx, [esp+0x50]
        CallAt(c, 0x0011EB50, 0x005477C2);  // 005477BD call 0x0011EB50
        Push(c, 0x0u);  // 005477C2 push 0x00
        Push(c, 0x0u);  // 005477C4 push 0x00
        Push(c, 0x0u);  // 005477C6 push 0x00
        c.ecx = c.esp + 0x58u;  // 005477C8 lea ecx, [esp+0x58]
        Push(c, c.ecx);  // 005477CC push ecx
        Push(c, c.edi);  // 005477CD push edi
        W8(c.esp + 0x2B4u, uint8_t(0x4u));  // 005477CE mov byte ptr [esp+0x2B4], 0x04
        CallAt(c, R32(0x9221DCu), 0x005477DC);  // 005477D6 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 005477DC add esp, 0x14
        c.ecx = c.esp + 0x4Cu;  // 005477DF lea ecx, [esp+0x4C]
        W8(c.esp + 0x2A0u, uint8_t(0x2u));  // 005477E3 mov byte ptr [esp+0x2A0], 0x02
        CallAt(c, 0x0011D640, 0x005477F0);  // 005477EB call 0x0011D640
        Push(c, 0x802C68u);  // 005477F0 push 0x802C68
        c.ecx = c.esp + 0x18u;  // 005477F5 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x005477FE);  // 005477F9 call 0x0011EB50
        Push(c, 0x0u);  // 005477FE push 0x00
        Push(c, 0x0u);  // 00547800 push 0x00
        Push(c, 0x0u);  // 00547802 push 0x00
        c.edx = c.esp + 0x20u;  // 00547804 lea edx, [esp+0x20]
        Push(c, c.edx);  // 00547808 push edx
        Push(c, c.edi);  // 00547809 push edi
        W8(c.esp + 0x2B4u, uint8_t(0x5u));  // 0054780A mov byte ptr [esp+0x2B4], 0x05
        CallAt(c, R32(0x9221DCu), 0x00547818);  // 00547812 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 00547818 add esp, 0x14
        c.ecx = c.esp + 0x14u;  // 0054781B lea ecx, [esp+0x14]
        W8(c.esp + 0x2A0u, uint8_t(0x2u));  // 0054781F mov byte ptr [esp+0x2A0], 0x02
        CallAt(c, 0x0011D640, 0x0054782C);  // 00547827 call 0x0011D640
        Push(c, 0x3E99999Au);  // 0054782C push 0x3E99999A
        CallAt(c, 0x0011E4F0, 0x00547836);  // 00547831 call 0x0011E4F0
        c.xmm[0] = X86Xmm{};  // 00547836 xorps xmm0, xmm0
        c.eax = R32(0x921E04u);  // 00547839 mov eax, [0x00921E04]
        W32(c.esp + 0x158u, c.xmm[0].u[0]);  // 0054783E movss [esp+0x158], xmm0
        W32(c.esp + 0x15Cu, c.xmm[0].u[0]);  // 00547847 movss [esp+0x15C], xmm0
        W32(c.esp + 0x160u, c.xmm[0].u[0]);  // 00547850 movss [esp+0x160], xmm0
        c.ecx = R32(c.eax + 0x7F8u);  // 00547859 mov ecx, [eax+0x7F8]
        Push(c, c.ecx);  // 0054785F push ecx
        CallAt(c, R32(0x922C30u), 0x00547866);  // 00547860 call [0x00922C30]
        c.edx = R32(0x921E04u);  // 00547866 mov edx, [0x00921E04]
        W32(c.esp + 0x18u, c.eax);  // 0054786C mov [esp+0x18], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00547870 fild [esp+0x18]
        c.eax = R32(c.edx + 0x7F8u);  // 00547874 mov eax, [edx+0x7F8]
        c.ecx = c.esp + 0x15Cu;  // 0054787A lea ecx, [esp+0x15C]
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00547881 fmul [0x0083EB24]
        Push(c, c.ecx);  // 00547887 push ecx
        FstpF(c, c.esp + 0x1Cu);  // 00547888 fstp [esp+0x1C]
        c.edx = R32(c.esp + 0x1Cu);  // 0054788C mov edx, [esp+0x1C]
        Push(c, c.edx);  // 00547890 push edx
        Push(c, c.eax);  // 00547891 push eax
        CallAt(c, R32(0x922558u), 0x00547898);  // 00547892 call [0x00922558]
        c.esp = c.esp + 0x14u;  // 00547898 add esp, 0x14
        goto loc_005478A1;  // 0054789B jmp 0x005478A1
    }
    c.edi = R32(c.esp + 0x44u);  // 0054789D mov edi, [esp+0x44]
loc_005478A1:
    c.eax = c.esp + 0x250u;  // 005478A1 lea eax, [esp+0x250]
    Push(c, c.edi);  // 005478A8 push edi
    Push(c, c.eax);  // 005478A9 push eax
    CallAt(c, R32(0x922B20u), 0x005478B0);  // 005478AA call [0x00922B20]
    c.ecx = R32(c.eax);  // 005478B0 mov ecx, [eax]
    W32(c.esp + 0x18Cu, c.ecx);  // 005478B2 mov [esp+0x18C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005478B9 mov edx, [eax+0x04]
    Push(c, 0x450CA000u);  // 005478BC push 0x450CA000
    c.ecx = c.esp + 0x190u;  // 005478C1 lea ecx, [esp+0x190]
    Push(c, c.ecx);  // 005478C8 push ecx
    W32(c.esp + 0x198u, c.edx);  // 005478C9 mov [esp+0x198], edx
    c.eax = R32(c.eax + 0x8u);  // 005478D0 mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 005478D3 push 0x40000000
    Push(c, 0x3EB851ECu);  // 005478D8 push 0x3EB851EC
    W32(c.esp + 0x1A4u, c.eax);  // 005478DD mov [esp+0x1A4], eax
    CallAt(c, R32(0x922444u), 0x005478EA);  // 005478E4 call [0x00922444]
    c.xmm[0] = X86Xmm{};  // 005478EA xorps xmm0, xmm0
    c.esp = c.esp + 0x18u;  // 005478ED add esp, 0x18
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005478F0 movss [esp+0x18], xmm0
    goto loc_00547900;  // 005478F6 jmp 0x00547900
loc_005478F8:
    c.esp = c.esp;  // 005478F8 lea esp, [esp]
loc_00547900:
    c.edx = R32(c.esp + 0x18u);  // 00547900 mov edx, [esp+0x18]
    LoadSS(c, 0, R32(0x83EAF8u));  // 00547904 movss xmm0, dword ptr [0x0083EAF8]
    W32(c.esp + 0x10u, c.edx);  // 0054790C mov [esp+0x10], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) {  // 00547915 jbe 0x0054791E
        c.eax = 0x1u;  // 00547917 mov eax, 0x01
        goto loc_00547920;  // 0054791C jmp 0x00547920
    }
    c.eax = 0u;  // 0054791E xor eax, eax
loc_00547920:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00547920 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0054792B lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00547B79;  // 0054792F jnp 0x00547B79
    c.eax = R32(0x921E04u);  // 00547935 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0054793A mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 00547940 push ecx
    c.edx = c.esp + 0x224u;  // 00547941 lea edx, [esp+0x224]
    Push(c, c.edx);  // 00547948 push edx
    CallAt(c, R32(0x922B20u), 0x0054794F);  // 00547949 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0054794F mov ecx, [eax]
    W32(c.esp + 0x12Cu, c.ecx);  // 00547951 mov [esp+0x12C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00547958 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x12Cu;  // 0054795B lea ecx, [esp+0x12C]
    W32(c.esp + 0x130u, c.edx);  // 00547962 mov [esp+0x130], edx
    c.eax = R32(c.eax + 0x8u);  // 00547969 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0054796C push ecx
    Push(c, c.esi);  // 0054796D push esi
    W32(c.esp + 0x13Cu, c.eax);  // 0054796E mov [esp+0x13C], eax
    CallAt(c, R32(0x9228C8u), 0x0054797B);  // 00547975 call [0x009228C8]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0054797B movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB24u));  // 00547981 addss xmm0, [0x0083EB24]
    Push(c, 0x3F000000u);  // 00547989 push 0x3F000000
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0054798E movss [esp+0x2C], xmm0
    CallAt(c, 0x0011E4F0, 0x00547999);  // 00547994 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00547999 add esp, 0x14
    goto loc_00547900;  // 0054799C jmp 0x00547900
loc_005479A1:
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x96Cu)));  // 005479A1 mov al, byte ptr [edx+0x96C]
    if ((c.eax & 0xFF) == 0) goto loc_00547B79;  // 005479A9 jz 0x00547B79
    c.eax = 0u;  // 005479AF xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(0x371590u)) ? 1u : 0u);  // 005479B7 setl al
    if (c.eax == 0) goto loc_00547B79;  // 005479BC jz 0x00547B79
    Push(c, c.esi);  // 005479C2 push esi
    CallAt(c, R32(0x9228D4u), 0x005479C9);  // 005479C3 call [0x009228D4]
    c.xmm[0] = X86Xmm{};  // 005479C9 xorps xmm0, xmm0
    Push(c, 0x40C00000u);  // 005479CC push 0x40C00000
    Push(c, 0x40600000u);  // 005479D1 push 0x40600000
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005479D6 movss [esp+0x24], xmm0
    CallAt(c, R32(0x922238u), 0x005479E2);  // 005479DC call [0x00922238]
    FstpF(c, c.esp + 0x9Cu);  // 005479E2 fstp [esp+0x9C]
    c.eax = R32(c.esp + 0x9Cu);  // 005479E9 mov eax, [esp+0x9C]
    c.esp = c.esp + 0xCu;  // 005479F0 add esp, 0x0C
    W32(c.esp + 0x10u, c.eax);  // 005479F3 mov [esp+0x10], eax
    goto loc_00547A00;  // 005479F7 jmp 0x00547A00
loc_00547A00:
    c.ecx = R32(c.esp + 0x18u);  // 00547A00 mov ecx, [esp+0x18]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00547A04 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0xCu, c.ecx);  // 00547A0A mov [esp+0x0C], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0xCu)) {  // 00547A13 jbe 0x00547A1C
        c.eax = 0x1u;  // 00547A15 mov eax, 0x01
        goto loc_00547A1E;  // 00547A1A jmp 0x00547A1E
    }
    c.eax = 0u;  // 00547A1C xor eax, eax
loc_00547A1E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00547A1E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00547A29 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00547B79;  // 00547A2D jnp 0x00547B79
    Push(c, c.esi);  // 00547A33 push esi
    CallAt(c, 0x0011DB20, 0x00547A39);  // 00547A34 call 0x0011DB20
    c.edi = c.eax;  // 00547A39 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00547A3B add esp, 0x04
    if (c.edi == 0) {  // 00547A40 jnz 0x00547A47
        c.edi = 0x922E94u;  // 00547A42 mov edi, 0x922E94
    }
    Push(c, 0x4A61E3FBu);  // 00547A47 push 0x4A61E3FB
    c.ecx = c.edi;  // 00547A4C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00547A53);  // 00547A4E call 0x0011DB70
    if (c.eax == 0) {  // 00547A55 jnz 0x00547A78
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00547A57 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0xE4u, uint8_t((c.edx & 0xFF)));  // 00547A5D mov byte ptr [esp+0xE4], dl
        c.eax = R32(c.esp + 0xE4u);  // 00547A64 mov eax, [esp+0xE4]
        Push(c, c.eax);  // 00547A6B push eax
        Push(c, 0x4A61E3FBu);  // 00547A6C push 0x4A61E3FB
        c.ecx = c.edi;  // 00547A71 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00547A78);  // 00547A73 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_00547B79;  // 00547A7B jz 0x00547B79
    c.ecx = R32(0x921E04u);  // 00547A81 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x7F8u);  // 00547A87 mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 00547A8D push edx
    c.eax = c.esp + 0x1C4u;  // 00547A8E lea eax, [esp+0x1C4]
    Push(c, c.eax);  // 00547A95 push eax
    CallAt(c, R32(0x922B20u), 0x00547A9C);  // 00547A96 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00547A9C mov ecx, [eax]
    W32(c.esp + 0x138u, c.ecx);  // 00547A9E mov [esp+0x138], ecx
    c.edx = R32(c.eax + 0x4u);  // 00547AA5 mov edx, [eax+0x04]
    W32(c.esp + 0x13Cu, c.edx);  // 00547AA8 mov [esp+0x13C], edx
    c.eax = R32(c.eax + 0x8u);  // 00547AAF mov eax, [eax+0x08]
    c.ecx = c.esp + 0x1D4u;  // 00547AB2 lea ecx, [esp+0x1D4]
    Push(c, c.esi);  // 00547AB9 push esi
    Push(c, c.ecx);  // 00547ABA push ecx
    W32(c.esp + 0x148u, c.eax);  // 00547ABB mov [esp+0x148], eax
    CallAt(c, R32(0x922B20u), 0x00547AC8);  // 00547AC2 call [0x00922B20]
    c.edx = R32(c.eax);  // 00547AC8 mov edx, [eax]
    W32(c.esp + 0x158u, c.edx);  // 00547ACA mov [esp+0x158], edx
    c.ecx = R32(c.eax + 0x4u);  // 00547AD1 mov ecx, [eax+0x04]
    W32(c.esp + 0x15Cu, c.ecx);  // 00547AD4 mov [esp+0x15C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00547ADB mov edx, [eax+0x08]
    c.eax = c.esp + 0x140u;  // 00547ADE lea eax, [esp+0x140]
    Push(c, c.eax);  // 00547AE5 push eax
    c.ecx = c.esp + 0x15Cu;  // 00547AE6 lea ecx, [esp+0x15C]
    Push(c, c.ecx);  // 00547AED push ecx
    W32(c.esp + 0x168u, c.edx);  // 00547AEE mov [esp+0x168], edx
    CallAt(c, R32(0x92226Cu), 0x00547AFB);  // 00547AF5 call [0x0092226C]
    x87_push(c, double(F(0x803D70u)));  // 00547AFB fld [0x00803D70]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00547B01 fxch st1
    c.esp = c.esp + 0x18u;  // 00547B03 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00547B06 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00547B08 fstp st0
    if (!(da > db)) goto loc_00547B79;  // 00547B0A jbe 0x00547B79
    c.edx = R32(0x921E04u);  // 00547B0C mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x7F8u);  // 00547B12 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 00547B18 push eax
    c.ecx = c.esp + 0x1E8u;  // 00547B19 lea ecx, [esp+0x1E8]
    Push(c, c.ecx);  // 00547B20 push ecx
    CallAt(c, R32(0x922B20u), 0x00547B27);  // 00547B21 call [0x00922B20]
    c.edx = R32(c.eax);  // 00547B27 mov edx, [eax]
    W32(c.esp + 0x168u, c.edx);  // 00547B29 mov [esp+0x168], edx
    c.ecx = R32(c.eax + 0x4u);  // 00547B30 mov ecx, [eax+0x04]
    W32(c.esp + 0x16Cu, c.ecx);  // 00547B33 mov [esp+0x16C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00547B3A mov edx, [eax+0x08]
    c.eax = c.esp + 0x168u;  // 00547B3D lea eax, [esp+0x168]
    Push(c, c.eax);  // 00547B44 push eax
    Push(c, c.esi);  // 00547B45 push esi
    W32(c.esp + 0x178u, c.edx);  // 00547B46 mov [esp+0x178], edx
    CallAt(c, R32(0x9228C8u), 0x00547B53);  // 00547B4D call [0x009228C8]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00547B53 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB24u));  // 00547B59 addss xmm0, [0x0083EB24]
    Push(c, 0x3F000000u);  // 00547B61 push 0x3F000000
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00547B66 movss [esp+0x2C], xmm0
    CallAt(c, 0x0011E4F0, 0x00547B71);  // 00547B6C call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00547B71 add esp, 0x14
    goto loc_00547A00;  // 00547B74 jmp 0x00547A00
loc_00547B79:
    c.eax = 0u;  // 00547B79 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(0x1DE840u)) ? 1u : 0u);  // 00547B81 setl al
    if (c.eax == 0) goto loc_00547E70;  // 00547B86 jz 0x00547E70
    c.ecx = c.esp + 0x1FCu;  // 00547B8C lea ecx, [esp+0x1FC]
    Push(c, c.esi);  // 00547B93 push esi
    Push(c, c.ecx);  // 00547B94 push ecx
    CallAt(c, R32(0x922BA0u), 0x00547B9B);  // 00547B95 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00547B9B mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00547B9D movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x180u, c.edx);  // 00547BA5 mov [esp+0x180], edx
    c.ecx = R32(c.eax + 0x4u);  // 00547BAC mov ecx, [eax+0x04]
    W32(c.esp + 0x184u, c.ecx);  // 00547BAF mov [esp+0x184], ecx
    c.edx = R32(c.eax + 0x8u);  // 00547BB6 mov edx, [eax+0x08]
    c.eax = c.esp + 0x180u;  // 00547BB9 lea eax, [esp+0x180]
    Push(c, c.eax);  // 00547BC0 push eax
    c.ecx = c.esp + 0x74u;  // 00547BC1 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 00547BC5 push ecx
    W32(c.esp + 0x190u, c.edx);  // 00547BC6 mov [esp+0x190], edx
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00547BCD movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 00547BD3 movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 00547BD9 movss [esp+0x80], xmm0
    CallAt(c, R32(0x922290u), 0x00547BE8);  // 00547BE2 call [0x00922290]
    c.edx = R32(c.esp + 0x78u);  // 00547BE8 mov edx, [esp+0x78]
    c.eax = R32(c.esp + 0x7Cu);  // 00547BEC mov eax, [esp+0x7C]
    c.ecx = R32(c.esp + 0x80u);  // 00547BF0 mov ecx, [esp+0x80]
    W32(c.esp + 0x3Cu, c.edx);  // 00547BF7 mov [esp+0x3C], edx
    c.edx = c.esp + 0x224u;  // 00547BFB lea edx, [esp+0x224]
    Push(c, c.esi);  // 00547C02 push esi
    Push(c, c.edx);  // 00547C03 push edx
    W32(c.esp + 0x48u, c.eax);  // 00547C04 mov [esp+0x48], eax
    W32(c.esp + 0x4Cu, c.ecx);  // 00547C08 mov [esp+0x4C], ecx
    CallAt(c, R32(0x922B20u), 0x00547C12);  // 00547C0C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00547C12 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00547C14 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00547C17 mov eax, [eax+0x08]
    W32(c.esp + 0xC8u, c.ecx);  // 00547C1A mov [esp+0xC8], ecx
    c.ecx = R32(0x921E04u);  // 00547C21 mov ecx, [0x00921E04]
    W32(c.esp + 0xCCu, c.edx);  // 00547C27 mov [esp+0xCC], edx
    c.edx = R32(c.ecx + 0x7F8u);  // 00547C2E mov edx, [ecx+0x7F8]
    W32(c.esp + 0xD0u, c.eax);  // 00547C34 mov [esp+0xD0], eax
    Push(c, c.edx);  // 00547C3B push edx
    c.eax = c.esp + 0x248u;  // 00547C3C lea eax, [esp+0x248]
    Push(c, c.eax);  // 00547C43 push eax
    CallAt(c, R32(0x922B20u), 0x00547C4A);  // 00547C44 call [0x00922B20]
    c.edx = R32(c.eax + 0x4u);  // 00547C4A mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 00547C4D mov ecx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 00547C4F mov eax, [eax+0x08]
    LoadSS(c, 3, R32(c.esp + 0x50u));  // 00547C52 movss xmm3, dword ptr [esp+0x50]
    W32(c.esp + 0xC4u, c.edx);  // 00547C58 mov [esp+0xC4], edx
    LoadSS(c, 2, R32(c.esp + 0xC4u));  // 00547C5F movss xmm2, dword ptr [esp+0xC4]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0xD4u);  // 00547C68 subss xmm2, [esp+0xD4]
    W32(c.esp + 0xC0u, c.ecx);  // 00547C71 mov [esp+0xC0], ecx
    LoadSS(c, 0, R32(c.esp + 0xC0u));  // 00547C78 movss xmm0, dword ptr [esp+0xC0]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xD0u);  // 00547C81 subss xmm0, [esp+0xD0]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x4Cu));  // 00547C8A mulss xmm0, [esp+0x4C]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00547C90 mulss xmm3, xmm2
    LoadSS(c, 2, R32(c.esp + 0x54u));  // 00547C94 movss xmm2, dword ptr [esp+0x54]
    W32(c.esp + 0xC8u, c.eax);  // 00547C9A mov [esp+0xC8], eax
    LoadSS(c, 1, R32(c.esp + 0xC8u));  // 00547CA1 movss xmm1, dword ptr [esp+0xC8]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0xD8u);  // 00547CAA subss xmm1, [esp+0xD8]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00547CB3 mulss xmm2, xmm1
    c.xmm[1] = X86Xmm{};  // 00547CB7 xorps xmm1, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00547CBA addss xmm0, xmm3
    c.esp = c.esp + 0x20u;  // 00547CBE add esp, 0x20
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00547CC1 addss xmm0, xmm2
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00547CC8 jbe 0x00547CD1
        c.eax = 0x1u;  // 00547CCA mov eax, 0x01
        goto loc_00547CD3;  // 00547CCF jmp 0x00547CD3
    }
    c.eax = 0u;  // 00547CD1 xor eax, eax
loc_00547CD3:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00547CD3 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 00547CDA lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00547E70;  // 00547CDE jnp 0x00547E70
    Push(c, 0x40000000u);  // 00547CE4 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00547CEE);  // 00547CE9 call 0x0011E4F0
    c.ecx = c.esp + 0x248u;  // 00547CEE lea ecx, [esp+0x248]
    Push(c, c.esi);  // 00547CF5 push esi
    Push(c, c.ecx);  // 00547CF6 push ecx
    CallAt(c, R32(0x922BA0u), 0x00547CFD);  // 00547CF7 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00547CFD mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00547CFF movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0xA0u, c.edx);  // 00547D07 mov [esp+0xA0], edx
    c.ecx = R32(c.eax + 0x4u);  // 00547D0E mov ecx, [eax+0x04]
    W32(c.esp + 0xA4u, c.ecx);  // 00547D11 mov [esp+0xA4], ecx
    c.edx = R32(c.eax + 0x8u);  // 00547D18 mov edx, [eax+0x08]
    c.eax = c.esp + 0xA0u;  // 00547D1B lea eax, [esp+0xA0]
    Push(c, c.eax);  // 00547D22 push eax
    c.ecx = c.esp + 0x6Cu;  // 00547D23 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 00547D27 push ecx
    W32(c.esp + 0xB0u, c.edx);  // 00547D28 mov [esp+0xB0], edx
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00547D2F movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00547D35 movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00547D3B movss [esp+0x78], xmm0
    CallAt(c, R32(0x922290u), 0x00547D47);  // 00547D41 call [0x00922290]
    c.edx = R32(c.esp + 0x70u);  // 00547D47 mov edx, [esp+0x70]
    c.eax = R32(c.esp + 0x74u);  // 00547D4B mov eax, [esp+0x74]
    c.ecx = R32(c.esp + 0x78u);  // 00547D4F mov ecx, [esp+0x78]
    W32(c.esp + 0x40u, c.edx);  // 00547D53 mov [esp+0x40], edx
    c.edx = c.esp + 0x270u;  // 00547D57 lea edx, [esp+0x270]
    Push(c, c.esi);  // 00547D5E push esi
    Push(c, c.edx);  // 00547D5F push edx
    W32(c.esp + 0x4Cu, c.eax);  // 00547D60 mov [esp+0x4C], eax
    W32(c.esp + 0x50u, c.ecx);  // 00547D64 mov [esp+0x50], ecx
    CallAt(c, R32(0x922B20u), 0x00547D6E);  // 00547D68 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00547D6E mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00547D70 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00547D73 mov eax, [eax+0x08]
    W32(c.esp + 0xECu, c.ecx);  // 00547D76 mov [esp+0xEC], ecx
    c.ecx = R32(0x921E04u);  // 00547D7D mov ecx, [0x00921E04]
    W32(c.esp + 0xF0u, c.edx);  // 00547D83 mov [esp+0xF0], edx
    c.edx = R32(c.ecx + 0x7F8u);  // 00547D8A mov edx, [ecx+0x7F8]
    W32(c.esp + 0xF4u, c.eax);  // 00547D90 mov [esp+0xF4], eax
    Push(c, c.edx);  // 00547D97 push edx
    c.eax = c.esp + 0x294u;  // 00547D98 lea eax, [esp+0x294]
    Push(c, c.eax);  // 00547D9F push eax
    CallAt(c, R32(0x922B20u), 0x00547DA6);  // 00547DA0 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00547DA6 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00547DA8 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00547DAB mov eax, [eax+0x08]
    W32(c.esp + 0xE4u, c.ecx);  // 00547DAE mov [esp+0xE4], ecx
    LoadSS(c, 2, R32(c.esp + 0xE4u));  // 00547DB5 movss xmm2, dword ptr [esp+0xE4]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0xF4u);  // 00547DBE subss xmm2, [esp+0xF4]
    W32(c.esp + 0xECu, c.eax);  // 00547DC7 mov [esp+0xEC], eax
    LoadSS(c, 0, R32(c.esp + 0xECu));  // 00547DCE movss xmm0, dword ptr [esp+0xEC]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xFCu);  // 00547DD7 subss xmm0, [esp+0xFC]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00547DE0 movss [esp+0x64], xmm0
    c.eax = R32(c.esp + 0x64u);  // 00547DE6 mov eax, [esp+0x64]
    W32(c.esp + 0xE8u, c.edx);  // 00547DEA mov [esp+0xE8], edx
    LoadSS(c, 1, R32(c.esp + 0xE8u));  // 00547DF1 movss xmm1, dword ptr [esp+0xE8]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0xF8u);  // 00547DFA subss xmm1, [esp+0xF8]
    W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 00547E03 movss [esp+0x60], xmm1
    LoadSS(c, 1, R32(c.esp + 0x58u));  // 00547E09 movss xmm1, dword ptr [esp+0x58]
    c.edx = R32(c.esp + 0x60u);  // 00547E0F mov edx, [esp+0x60]
    W32(c.esp + 0x5Cu, c.xmm[2].u[0]);  // 00547E13 movss [esp+0x5C], xmm2
    c.ecx = R32(c.esp + 0x5Cu);  // 00547E19 mov ecx, [esp+0x5C]
    W32(c.esp + 0x40u, c.ecx);  // 00547E1D mov [esp+0x40], ecx
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 00547E21 movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x50u));  // 00547E27 mulss xmm0, [esp+0x50]
    W32(c.esp + 0x48u, c.eax);  // 00547E2D mov [esp+0x48], eax
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x48u));  // 00547E31 mulss xmm1, [esp+0x48]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00547E37 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 00547E3B movss xmm1, dword ptr [esp+0x54]
    W32(c.esp + 0x44u, c.edx);  // 00547E41 mov [esp+0x44], edx
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x44u));  // 00547E45 mulss xmm1, [esp+0x44]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00547E4B addss xmm0, xmm1
    c.xmm[1] = X86Xmm{};  // 00547E4F xorps xmm1, xmm1
    c.esp = c.esp + 0x24u;  // 00547E52 add esp, 0x24
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00547E58 jbe 0x00547E61
        c.eax = 0x1u;  // 00547E5A mov eax, 0x01
        goto loc_00547E63;  // 00547E5F jmp 0x00547E63
    }
    c.eax = 0u;  // 00547E61 xor eax, eax
loc_00547E63:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00547E63 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 00547E6A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00547E82;  // 00547E6E jp 0x00547E82
loc_00547E70:
    Push(c, 0x3DCCCCCDu);  // 00547E70 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00547E7A);  // 00547E75 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00547E7A add esp, 0x04
    goto loc_005471A0;  // 00547E7D jmp 0x005471A0
loc_00547E82:
    Push(c, 0x803D54u);  // 00547E82 push 0x803D54
    c.ecx = c.esp + 0x18u;  // 00547E87 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00547E90);  // 00547E8B call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 00547E90 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00547E94 push ecx
    W8(c.esp + 0x2A4u, uint8_t(0x6u));  // 00547E95 mov byte ptr [esp+0x2A4], 0x06
    CallAt(c, R32(0x922438u), 0x00547EA3);  // 00547E9D call [0x00922438]
    c.esp = c.esp + 0x4u;  // 00547EA3 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 00547EA6 lea ecx, [esp+0x14]
    W8(c.esp + 0x2A0u, uint8_t(0x2u));  // 00547EAA mov byte ptr [esp+0x2A0], 0x02
    CallAt(c, 0x0011D640, 0x00547EB7);  // 00547EB2 call 0x0011D640
    c.ecx = c.esp + 0x114u;  // 00547EB7 lea ecx, [esp+0x114]
    W32(c.esp + 0x2A0u, 0xFFFFFFFFu);  // 00547EBE mov dword ptr [esp+0x2A0], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00547ECE);  // 00547EC9 call 0x0011D640
    c.ecx = R32(c.esp + 0x298u);  // 00547ECE mov ecx, [esp+0x298]
    c.edi = Pop(c);  // 00547ED5 pop edi
    c.esi = Pop(c);  // 00547ED6 pop esi
    W32(c.fs_base, c.ecx);  // 00547ED7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00547EDE pop ebx
    c.esp = c.esp + 0x298u;  // 00547EDF add esp, 0x298
    return Ret(c);  // 00547EE5 ret
}

// BroLvl_kassrine_ScrIface_Alloc_CreateThread_targetname (0054ACB0): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetNode ("targetname", "ev06_pre_tank_yappy_hawkins_node"), the script interface's GScr_GetNode ("targetname", "ev06_pre_tank_yappy_kelly_node"), the script interface's GScr_GetNode ("targetname", "ev06_pre_tank_yappy_denley_node"), the script interface's GScr_GetNode ("targetname", "ev06_pre_tank_yappy_bloomfield_node"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, Scr_Wait, the script interface's GScr_SpawnVehicle ("panzeriv", "ev06_panzer00", "v_panzeriv"), BroLvl_kasserine_TankInitField629AFC27, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_GetEntArray ("ev06_tanks_shoot_mg_buddies"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's G_CreateCodNote ("event5"), Scr_WaitTill, the script interface's G_StartCodNote, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Actor_SetAllowedStances (4 times); sets to 1 the bytes +0x64, +0x8F4 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kassrine_ScrIface_Alloc_CreateThread_targetname(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0054ACB0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0054ACB6 push 0xFFFFFFFF
    Push(c, 0x34ADB7u);  // 0054ACB8 push 0x34ADB7
    Push(c, c.eax);  // 0054ACBD push eax
    c.eax = R32(0x921E04u);  // 0054ACBE mov eax, [0x00921E04]
    W32(c.fs_base, c.esp);  // 0054ACC3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 0054ACCA sub esp, 0x3C
    Push(c, c.ebx);  // 0054ACCD push ebx
    Push(c, c.ebp);  // 0054ACCE push ebp
    Push(c, c.esi);  // 0054ACCF push esi
    Push(c, c.edi);  // 0054ACD0 push edi
    c.edi = 0u;  // 0054ACD1 xor edi, edi
    if (c.eax != c.edi) {  // 0054ACD5 jz 0x0054ACDC
        c.eax = c.eax + 0x4u;  // 0054ACD7 add eax, 0x04
        goto loc_0054ACDE;  // 0054ACDA jmp 0x0054ACDE
    }
    c.eax = 0u;  // 0054ACDC xor eax, eax
loc_0054ACDE:
    c.esi = R32(c.eax);  // 0054ACDE mov esi, [eax]
    Push(c, 0xCu);  // 0054ACE0 push 0x0C
    CallAt(c, R32(0x922928u), 0x0054ACE8);  // 0054ACE2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0054ACE8 add esp, 0x04
    if (c.eax != c.edi) {  // 0054ACED jz 0x0054AD01
        W32(c.eax, 0x7F5BA0u);  // 0054ACEF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x536500u);  // 0054ACF5 mov dword ptr [eax+0x04], 0x536500
        W32(c.eax + 0x8u, c.esi);  // 0054ACFC mov [eax+0x08], esi
        goto loc_0054AD03;  // 0054ACFF jmp 0x0054AD03
    }
    c.eax = 0u;  // 0054AD01 xor eax, eax
loc_0054AD03:
    Push(c, c.edi);  // 0054AD03 push edi
    Push(c, c.eax);  // 0054AD04 push eax
    Push(c, c.esi);  // 0054AD05 push esi
    Push(c, c.edi);  // 0054AD06 push edi
    Push(c, c.edi);  // 0054AD07 push edi
    Push(c, c.edi);  // 0054AD08 push edi
    CallAt(c, R32(0x92216Cu), 0x0054AD0F);  // 0054AD09 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0054AD0F mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0054AD14 add esp, 0x18
    if (c.eax != c.edi) {  // 0054AD19 jz 0x0054AD20
        c.eax = c.eax + 0x4u;  // 0054AD1B add eax, 0x04
        goto loc_0054AD22;  // 0054AD1E jmp 0x0054AD22
    }
    c.eax = 0u;  // 0054AD20 xor eax, eax
loc_0054AD22:
    c.esi = R32(c.eax);  // 0054AD22 mov esi, [eax]
    Push(c, 0xCu);  // 0054AD24 push 0x0C
    CallAt(c, R32(0x922928u), 0x0054AD2C);  // 0054AD26 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0054AD2C add esp, 0x04
    if (c.eax != c.edi) {  // 0054AD31 jz 0x0054AD45
        W32(c.eax, 0x7F5BA0u);  // 0054AD33 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x539FB0u);  // 0054AD39 mov dword ptr [eax+0x04], 0x539FB0
        W32(c.eax + 0x8u, c.esi);  // 0054AD40 mov [eax+0x08], esi
        goto loc_0054AD47;  // 0054AD43 jmp 0x0054AD47
    }
    c.eax = 0u;  // 0054AD45 xor eax, eax
loc_0054AD47:
    Push(c, c.edi);  // 0054AD47 push edi
    Push(c, c.eax);  // 0054AD48 push eax
    Push(c, c.esi);  // 0054AD49 push esi
    Push(c, c.edi);  // 0054AD4A push edi
    Push(c, c.edi);  // 0054AD4B push edi
    Push(c, c.edi);  // 0054AD4C push edi
    CallAt(c, R32(0x92216Cu), 0x0054AD53);  // 0054AD4D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0054AD53 add esp, 0x18
    Push(c, 0x82DDA8u);  // 0054AD56 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0054AD5B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0054AD64);  // 0054AD5F call 0x0011EB50
    Push(c, 0x804060u);  // 0054AD64 push 0x804060
    c.ecx = c.esp + 0x14u;  // 0054AD69 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.edi);  // 0054AD6D mov [esp+0x58], edi
    CallAt(c, 0x0011EB50, 0x0054AD76);  // 0054AD71 call 0x0011EB50
    Push(c, c.edi);  // 0054AD76 push edi
    Push(c, c.edi);  // 0054AD77 push edi
    c.eax = c.esp + 0x1Cu;  // 0054AD78 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0054AD7C push eax
    c.ecx = c.esp + 0x1Cu;  // 0054AD7D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0054AD81 push ecx
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 0054AD82 mov byte ptr [esp+0x64], 0x01
    CallAt(c, R32(0x9221CCu), 0x0054AD8D);  // 0054AD87 call [0x009221CC]
    c.ebx = c.eax;  // 0054AD8D mov ebx, eax
    c.esp = c.esp + 0x10u;  // 0054AD8F add esp, 0x10
    c.esi = c.esi | 0xFFFFFFFFu;  // 0054AD92 or esi, 0xFFFFFFFF
    zf = c.ebx == c.esi;  // 0054AD95 cmp ebx, esi
    c.ecx = c.esp + 0x10u;  // 0054AD97 lea ecx, [esp+0x10]
    if (zf) c.ebx = c.edi;  // 0054AD9B cmovz ebx, edi
    W8(c.esp + 0x54u, uint8_t(0x0u));  // 0054AD9E mov byte ptr [esp+0x54], 0x00
    CallAt(c, 0x0011D640, 0x0054ADA8);  // 0054ADA3 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0054ADA8 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.esi);  // 0054ADAC mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0054ADB5);  // 0054ADB0 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0054ADB5 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0054ADBA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0054ADC3);  // 0054ADBE call 0x0011EB50
    Push(c, 0x804040u);  // 0054ADC3 push 0x804040
    c.ecx = c.esp + 0x18u;  // 0054ADC8 lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, 0x2u);  // 0054ADCC mov dword ptr [esp+0x58], 0x02
    CallAt(c, 0x0011EB50, 0x0054ADD9);  // 0054ADD4 call 0x0011EB50
    Push(c, c.edi);  // 0054ADD9 push edi
    Push(c, c.edi);  // 0054ADDA push edi
    c.edx = c.esp + 0x20u;  // 0054ADDB lea edx, [esp+0x20]
    Push(c, c.edx);  // 0054ADDF push edx
    c.eax = c.esp + 0x20u;  // 0054ADE0 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0054ADE4 push eax
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 0054ADE5 mov byte ptr [esp+0x64], 0x03
    CallAt(c, R32(0x9221CCu), 0x0054ADF0);  // 0054ADEA call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0054ADF0 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x10u, c.eax);  // 0054ADF5 mov [esp+0x10], eax
    if (ua == ub) {  // 0054ADF9 jnz 0x0054ADFF
        W32(c.esp + 0x10u, c.edi);  // 0054ADFB mov [esp+0x10], edi
    }
    c.ecx = c.esp + 0x14u;  // 0054ADFF lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 0054AE03 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x0054AE0D);  // 0054AE08 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0054AE0D lea ecx, [esp+0x18]
    W32(c.esp + 0x54u, c.esi);  // 0054AE11 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0054AE1A);  // 0054AE15 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0054AE1A push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0054AE1F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0054AE28);  // 0054AE23 call 0x0011EB50
    Push(c, 0x804020u);  // 0054AE28 push 0x804020
    c.ecx = c.esp + 0x1Cu;  // 0054AE2D lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, 0x4u);  // 0054AE31 mov dword ptr [esp+0x58], 0x04
    CallAt(c, 0x0011EB50, 0x0054AE3E);  // 0054AE39 call 0x0011EB50
    Push(c, c.edi);  // 0054AE3E push edi
    Push(c, c.edi);  // 0054AE3F push edi
    c.ecx = c.esp + 0x1Cu;  // 0054AE40 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0054AE44 push ecx
    c.edx = c.esp + 0x24u;  // 0054AE45 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0054AE49 push edx
    W8(c.esp + 0x64u, uint8_t(0x5u));  // 0054AE4A mov byte ptr [esp+0x64], 0x05
    CallAt(c, R32(0x9221CCu), 0x0054AE55);  // 0054AE4F call [0x009221CC]
    c.ebp = c.eax;  // 0054AE55 mov ebp, eax
    c.esp = c.esp + 0x10u;  // 0054AE57 add esp, 0x10
    zf = c.ebp == c.esi;  // 0054AE5A cmp ebp, esi
    c.ecx = c.esp + 0x18u;  // 0054AE5C lea ecx, [esp+0x18]
    if (zf) c.ebp = c.edi;  // 0054AE60 cmovz ebp, edi
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 0054AE63 mov byte ptr [esp+0x54], 0x04
    CallAt(c, 0x0011D640, 0x0054AE6D);  // 0054AE68 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0054AE6D lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.esi);  // 0054AE71 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0054AE7A);  // 0054AE75 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0054AE7A push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0054AE7F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0054AE88);  // 0054AE83 call 0x0011EB50
    Push(c, 0x803FFCu);  // 0054AE88 push 0x803FFC
    c.ecx = c.esp + 0x1Cu;  // 0054AE8D lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, 0x6u);  // 0054AE91 mov dword ptr [esp+0x58], 0x06
    CallAt(c, 0x0011EB50, 0x0054AE9E);  // 0054AE99 call 0x0011EB50
    Push(c, c.edi);  // 0054AE9E push edi
    Push(c, c.edi);  // 0054AE9F push edi
    c.eax = c.esp + 0x1Cu;  // 0054AEA0 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0054AEA4 push eax
    c.ecx = c.esp + 0x24u;  // 0054AEA5 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0054AEA9 push ecx
    W8(c.esp + 0x64u, uint8_t(0x7u));  // 0054AEAA mov byte ptr [esp+0x64], 0x07
    CallAt(c, R32(0x9221CCu), 0x0054AEB5);  // 0054AEAF call [0x009221CC]
    c.edi = c.eax;  // 0054AEB5 mov edi, eax
    c.esp = c.esp + 0x10u;  // 0054AEB7 add esp, 0x10
    if (c.edi == c.esi) {  // 0054AEBC jnz 0x0054AEC0
        c.edi = 0u;  // 0054AEBE xor edi, edi
    }
    c.ecx = c.esp + 0x18u;  // 0054AEC0 lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t(0x6u));  // 0054AEC4 mov byte ptr [esp+0x54], 0x06
    CallAt(c, 0x0011D640, 0x0054AECE);  // 0054AEC9 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0054AECE lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.esi);  // 0054AED2 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0054AEDB);  // 0054AED6 call 0x0011D640
    c.edx = R32(0x921E04u);  // 0054AEDB mov edx, [0x00921E04]
    W32(c.edx + 0x95Cu, 0x0u);  // 0054AEE1 mov dword ptr [edx+0x95C], 0x00
    c.eax = R32(0x921E04u);  // 0054AEEB mov eax, [0x00921E04]
    c.esi = R32(c.eax + 0x890u);  // 0054AEF0 mov esi, [eax+0x890]
    Push(c, 0x14u);  // 0054AEF6 push 0x14
    CallAt(c, R32(0x922928u), 0x0054AEFE);  // 0054AEF8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0054AEFE add esp, 0x04
    if (c.eax != 0) {  // 0054AF03 jz 0x0054AF21
        W32(c.eax, 0x8023BCu);  // 0054AF05 mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x53A070u);  // 0054AF0B mov dword ptr [eax+0x04], 0x53A070
        W32(c.eax + 0x8u, c.esi);  // 0054AF12 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 0054AF15 mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, 0x400u);  // 0054AF18 mov dword ptr [eax+0x10], 0x400
        goto loc_0054AF23;  // 0054AF1F jmp 0x0054AF23
    }
    c.eax = 0u;  // 0054AF21 xor eax, eax
loc_0054AF23:
    Push(c, 0x0u);  // 0054AF23 push 0x00
    Push(c, c.eax);  // 0054AF25 push eax
    Push(c, c.esi);  // 0054AF26 push esi
    Push(c, 0x0u);  // 0054AF27 push 0x00
    Push(c, 0x0u);  // 0054AF29 push 0x00
    Push(c, 0x0u);  // 0054AF2B push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054AF33);  // 0054AF2D call [0x0092216C]
    c.ecx = R32(0x921E04u);  // 0054AF33 mov ecx, [0x00921E04]
    c.esi = R32(c.ecx + 0x848u);  // 0054AF39 mov esi, [ecx+0x848]
    Push(c, 0x14u);  // 0054AF3F push 0x14
    CallAt(c, R32(0x922928u), 0x0054AF47);  // 0054AF41 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0054AF47 add esp, 0x1C
    if (c.eax != 0) {  // 0054AF4C jz 0x0054AF6E
        c.edx = R32(c.esp + 0x10u);  // 0054AF4E mov edx, [esp+0x10]
        W32(c.eax, 0x8023BCu);  // 0054AF52 mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x53A070u);  // 0054AF58 mov dword ptr [eax+0x04], 0x53A070
        W32(c.eax + 0x8u, c.esi);  // 0054AF5F mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 0054AF62 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, 0x400u);  // 0054AF65 mov dword ptr [eax+0x10], 0x400
        goto loc_0054AF70;  // 0054AF6C jmp 0x0054AF70
    }
    c.eax = 0u;  // 0054AF6E xor eax, eax
loc_0054AF70:
    Push(c, 0x0u);  // 0054AF70 push 0x00
    Push(c, c.eax);  // 0054AF72 push eax
    Push(c, c.esi);  // 0054AF73 push esi
    Push(c, 0x0u);  // 0054AF74 push 0x00
    Push(c, 0x0u);  // 0054AF76 push 0x00
    Push(c, 0x0u);  // 0054AF78 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054AF80);  // 0054AF7A call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0054AF80 mov eax, [0x00921E04]
    c.esi = R32(c.eax + 0x934u);  // 0054AF85 mov esi, [eax+0x934]
    Push(c, 0x14u);  // 0054AF8B push 0x14
    CallAt(c, R32(0x922928u), 0x0054AF93);  // 0054AF8D call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0054AF93 add esp, 0x1C
    if (c.eax != 0) {  // 0054AF98 jz 0x0054AFB6
        W32(c.eax, 0x8023BCu);  // 0054AF9A mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x53A070u);  // 0054AFA0 mov dword ptr [eax+0x04], 0x53A070
        W32(c.eax + 0x8u, c.esi);  // 0054AFA7 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 0054AFAA mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, 0x400u);  // 0054AFAD mov dword ptr [eax+0x10], 0x400
        goto loc_0054AFB8;  // 0054AFB4 jmp 0x0054AFB8
    }
    c.eax = 0u;  // 0054AFB6 xor eax, eax
loc_0054AFB8:
    Push(c, 0x0u);  // 0054AFB8 push 0x00
    Push(c, c.eax);  // 0054AFBA push eax
    Push(c, c.esi);  // 0054AFBB push esi
    Push(c, 0x0u);  // 0054AFBC push 0x00
    Push(c, 0x0u);  // 0054AFBE push 0x00
    Push(c, 0x0u);  // 0054AFC0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054AFC8);  // 0054AFC2 call [0x0092216C]
    c.ecx = R32(0x921E04u);  // 0054AFC8 mov ecx, [0x00921E04]
    c.esi = R32(c.ecx + 0x860u);  // 0054AFCE mov esi, [ecx+0x860]
    Push(c, 0x14u);  // 0054AFD4 push 0x14
    CallAt(c, R32(0x922928u), 0x0054AFDC);  // 0054AFD6 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0054AFDC add esp, 0x1C
    if (c.eax != 0) {  // 0054AFE1 jz 0x0054AFFF
        W32(c.eax, 0x8023BCu);  // 0054AFE3 mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x53A070u);  // 0054AFE9 mov dword ptr [eax+0x04], 0x53A070
        W32(c.eax + 0x8u, c.esi);  // 0054AFF0 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0054AFF3 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, 0x400u);  // 0054AFF6 mov dword ptr [eax+0x10], 0x400
        goto loc_0054B001;  // 0054AFFD jmp 0x0054B001
    }
    c.eax = 0u;  // 0054AFFF xor eax, eax
loc_0054B001:
    Push(c, 0x0u);  // 0054B001 push 0x00
    Push(c, c.eax);  // 0054B003 push eax
    Push(c, c.esi);  // 0054B004 push esi
    Push(c, 0x0u);  // 0054B005 push 0x00
    Push(c, 0x0u);  // 0054B007 push 0x00
    Push(c, 0x0u);  // 0054B009 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054B011);  // 0054B00B call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0054B011 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x95Cu);  // 0054B016 mov ecx, [eax+0x95C]
    c.edx = 0u;  // 0054B01C xor edx, edx
    c.esp = c.esp + 0x18u;  // 0054B01E add esp, 0x18
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(0x4u)) ? 1u : 0u);  // 0054B024 setl dl
    c.ecx = c.edx;  // 0054B027 mov ecx, edx
    if (c.ecx == 0) goto loc_0054B064;  // 0054B02B jz 0x0054B064
    c.ecx = c.ecx;  // 0054B02D lea ecx, [ecx]
loc_0054B030:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x908u)));  // 0054B030 mov cl, byte ptr [eax+0x908]
    if ((c.ecx & 0xFF) != 0) goto loc_0054B1F9;  // 0054B038 jnz 0x0054B1F9
    Push(c, 0x3E4CCCCDu);  // 0054B03E push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x0054B048);  // 0054B043 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0054B048 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x95Cu);  // 0054B04D mov ecx, [eax+0x95C]
    c.edx = 0u;  // 0054B053 xor edx, edx
    c.esp = c.esp + 0x4u;  // 0054B055 add esp, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(0x4u)) ? 1u : 0u);  // 0054B05B setl dl
    c.ecx = c.edx;  // 0054B05E mov ecx, edx
    if (c.ecx != 0) goto loc_0054B030;  // 0054B062 jnz 0x0054B030
loc_0054B064:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x908u)));  // 0054B064 mov cl, byte ptr [eax+0x908]
    if ((c.ecx & 0xFF) != 0) goto loc_0054B1F9;  // 0054B06C jnz 0x0054B1F9
    c.eax = c.esp + 0x34u;  // 0054B072 lea eax, [esp+0x34]
    Push(c, c.ebx);  // 0054B076 push ebx
    Push(c, c.eax);  // 0054B077 push eax
    CallAt(c, R32(0x922AC0u), 0x0054B07E);  // 0054B078 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 0054B07E mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 0054B080 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 0054B084 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 0054B087 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0054B08B mov eax, [eax+0x08]
    c.ecx = c.esp + 0x48u;  // 0054B08E lea ecx, [esp+0x48]
    Push(c, c.ebx);  // 0054B092 push ebx
    Push(c, c.ecx);  // 0054B093 push ecx
    W32(c.esp + 0x34u, c.eax);  // 0054B094 mov [esp+0x34], eax
    CallAt(c, R32(0x922AB8u), 0x0054B09E);  // 0054B098 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0054B09E mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 0054B0A0 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 0054B0A4 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 0054B0A7 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0054B0AB mov edx, [eax+0x08]
    c.eax = R32(0x921E04u);  // 0054B0AE mov eax, [0x00921E04]
    Push(c, 0x1u);  // 0054B0B3 push 0x01
    W32(c.esp + 0x44u, c.edx);  // 0054B0B5 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x890u);  // 0054B0B9 mov eax, [eax+0x890]
    c.ecx = c.esp + 0x30u;  // 0054B0BF lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0054B0C3 push ecx
    c.edx = c.esp + 0x40u;  // 0054B0C4 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0054B0C8 push edx
    Push(c, c.eax);  // 0054B0C9 push eax
    CallAt(c, R32(0x9226F8u), 0x0054B0D0);  // 0054B0CA call [0x009226F8]
    c.esi = R32(c.esp + 0x30u);  // 0054B0D0 mov esi, [esp+0x30]
    c.eax = c.esp + 0x60u;  // 0054B0D4 lea eax, [esp+0x60]
    Push(c, c.esi);  // 0054B0D8 push esi
    Push(c, c.eax);  // 0054B0D9 push eax
    CallAt(c, R32(0x922AC0u), 0x0054B0E0);  // 0054B0DA call [0x00922AC0]
    c.ecx = R32(c.eax);  // 0054B0E0 mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 0054B0E2 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x4u);  // 0054B0E6 mov edx, [eax+0x04]
    W32(c.esp + 0x54u, c.edx);  // 0054B0E9 mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 0054B0ED mov eax, [eax+0x08]
    c.ecx = c.esp + 0x5Cu;  // 0054B0F0 lea ecx, [esp+0x5C]
    Push(c, c.esi);  // 0054B0F4 push esi
    Push(c, c.ecx);  // 0054B0F5 push ecx
    W32(c.esp + 0x60u, c.eax);  // 0054B0F6 mov [esp+0x60], eax
    CallAt(c, R32(0x922AB8u), 0x0054B100);  // 0054B0FA call [0x00922AB8]
    c.edx = R32(c.eax);  // 0054B100 mov edx, [eax]
    W32(c.esp + 0x4Cu, c.edx);  // 0054B102 mov [esp+0x4C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0054B106 mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.ecx);  // 0054B109 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x8u);  // 0054B10D mov edx, [eax+0x08]
    c.eax = R32(0x921E04u);  // 0054B110 mov eax, [0x00921E04]
    Push(c, 0x1u);  // 0054B115 push 0x01
    W32(c.esp + 0x58u, c.edx);  // 0054B117 mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x848u);  // 0054B11B mov eax, [eax+0x848]
    c.ecx = c.esp + 0x5Cu;  // 0054B121 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0054B125 push ecx
    c.edx = c.esp + 0x54u;  // 0054B126 lea edx, [esp+0x54]
    Push(c, c.edx);  // 0054B12A push edx
    Push(c, c.eax);  // 0054B12B push eax
    CallAt(c, R32(0x9226F8u), 0x0054B132);  // 0054B12C call [0x009226F8]
    c.esp = c.esp + 0x40u;  // 0054B132 add esp, 0x40
    c.eax = c.esp + 0x40u;  // 0054B135 lea eax, [esp+0x40]
    Push(c, c.ebp);  // 0054B139 push ebp
    Push(c, c.eax);  // 0054B13A push eax
    CallAt(c, R32(0x922AC0u), 0x0054B141);  // 0054B13B call [0x00922AC0]
    c.ecx = R32(c.eax);  // 0054B141 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 0054B143 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 0054B147 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0054B14A mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 0054B14E mov eax, [eax+0x08]
    c.ecx = c.esp + 0x3Cu;  // 0054B151 lea ecx, [esp+0x3C]
    Push(c, c.ebp);  // 0054B155 push ebp
    Push(c, c.ecx);  // 0054B156 push ecx
    W32(c.esp + 0x40u, c.eax);  // 0054B157 mov [esp+0x40], eax
    CallAt(c, R32(0x922AB8u), 0x0054B161);  // 0054B15B call [0x00922AB8]
    c.edx = R32(c.eax);  // 0054B161 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 0054B163 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0054B167 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 0054B16A mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 0054B16E mov edx, [eax+0x08]
    c.eax = R32(0x921E04u);  // 0054B171 mov eax, [0x00921E04]
    W32(c.esp + 0x34u, c.edx);  // 0054B176 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x934u);  // 0054B17A mov eax, [eax+0x934]
    Push(c, 0x1u);  // 0054B180 push 0x01
    c.ecx = c.esp + 0x3Cu;  // 0054B182 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0054B186 push ecx
    c.edx = c.esp + 0x34u;  // 0054B187 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0054B18B push edx
    Push(c, c.eax);  // 0054B18C push eax
    CallAt(c, R32(0x9226F8u), 0x0054B193);  // 0054B18D call [0x009226F8]
    c.eax = c.esp + 0x60u;  // 0054B193 lea eax, [esp+0x60]
    Push(c, c.edi);  // 0054B197 push edi
    Push(c, c.eax);  // 0054B198 push eax
    CallAt(c, R32(0x922AC0u), 0x0054B19F);  // 0054B199 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 0054B19F mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 0054B1A1 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x4u);  // 0054B1A5 mov edx, [eax+0x04]
    W32(c.esp + 0x54u, c.edx);  // 0054B1A8 mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 0054B1AC mov eax, [eax+0x08]
    c.ecx = c.esp + 0x5Cu;  // 0054B1AF lea ecx, [esp+0x5C]
    Push(c, c.edi);  // 0054B1B3 push edi
    Push(c, c.ecx);  // 0054B1B4 push ecx
    W32(c.esp + 0x60u, c.eax);  // 0054B1B5 mov [esp+0x60], eax
    CallAt(c, R32(0x922AB8u), 0x0054B1BF);  // 0054B1B9 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0054B1BF mov edx, [eax]
    W32(c.esp + 0x4Cu, c.edx);  // 0054B1C1 mov [esp+0x4C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0054B1C5 mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.ecx);  // 0054B1C8 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x8u);  // 0054B1CC mov edx, [eax+0x08]
    c.eax = R32(0x921E04u);  // 0054B1CF mov eax, [0x00921E04]
    Push(c, 0x1u);  // 0054B1D4 push 0x01
    W32(c.esp + 0x58u, c.edx);  // 0054B1D6 mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x860u);  // 0054B1DA mov eax, [eax+0x860]
    c.ecx = c.esp + 0x5Cu;  // 0054B1E0 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0054B1E4 push ecx
    c.edx = c.esp + 0x54u;  // 0054B1E5 lea edx, [esp+0x54]
    Push(c, c.edx);  // 0054B1E9 push edx
    Push(c, c.eax);  // 0054B1EA push eax
    CallAt(c, R32(0x9226F8u), 0x0054B1F1);  // 0054B1EB call [0x009226F8]
    c.eax = R32(0x921E04u);  // 0054B1F1 mov eax, [0x00921E04]
    c.esp = c.esp + 0x40u;  // 0054B1F6 add esp, 0x40
loc_0054B1F9:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x871u)));  // 0054B1F9 mov cl, byte ptr [eax+0x871]
    if ((c.ecx & 0xFF) != 0) goto loc_0054B21F;  // 0054B201 jnz 0x0054B21F
loc_0054B203:
    Push(c, 0x3DCCCCCDu);  // 0054B203 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0054B20D);  // 0054B208 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0054B20D mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x871u)));  // 0054B212 mov cl, byte ptr [eax+0x871]
    c.esp = c.esp + 0x4u;  // 0054B218 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0054B203;  // 0054B21D jz 0x0054B203
loc_0054B21F:
    Push(c, 0x7F755Cu);  // 0054B21F push 0x7F755C
    c.ecx = c.esp + 0x14u;  // 0054B224 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0054B22D);  // 0054B228 call 0x0011EB50
    Push(c, 0x803FECu);  // 0054B22D push 0x803FEC
    c.ecx = c.esp + 0x18u;  // 0054B232 lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, 0x8u);  // 0054B236 mov dword ptr [esp+0x58], 0x08
    CallAt(c, 0x0011EB50, 0x0054B243);  // 0054B23E call 0x0011EB50
    SetLow8(c.ebx, 0x9u);  // 0054B243 mov bl, 0x09
    Push(c, 0x7F782Cu);  // 0054B245 push 0x7F782C
    c.ecx = c.esp + 0x1Cu;  // 0054B24A lea ecx, [esp+0x1C]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 0054B24E mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011EB50, 0x0054B257);  // 0054B252 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0054B257 xorps xmm0, xmm0
    c.ecx = R32(0x921E04u);  // 0054B25A mov ecx, [0x00921E04]
    LoadSS(c, 1, R32(0x83EB60u));  // 0054B260 movss xmm1, dword ptr [0x0083EB60]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0054B268 movss [esp+0x28], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0054B26E movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x803FE8u));  // 0054B274 movss xmm0, dword ptr [0x00803FE8]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0054B27C movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x803FE4u));  // 0054B282 movss xmm0, dword ptr [0x00803FE4]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0054B28A movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83F0A8u));  // 0054B290 movss xmm0, dword ptr [0x0083F0A8]
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0054B298 movss [esp+0x2C], xmm1
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0054B29E movss [esp+0x24], xmm0
    c.eax = R32(c.ecx + 0x854u);  // 0054B2A4 mov eax, [ecx+0x854]
    Push(c, c.eax);  // 0054B2AA push eax
    c.edx = c.esp + 0x2Cu;  // 0054B2AB lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0054B2AF push edx
    c.eax = c.esp + 0x24u;  // 0054B2B0 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0054B2B4 push eax
    c.ecx = c.esp + 0x1Cu;  // 0054B2B5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0054B2B9 push ecx
    c.edx = c.esp + 0x24u;  // 0054B2BA lea edx, [esp+0x24]
    Push(c, c.edx);  // 0054B2BE push edx
    c.eax = c.esp + 0x2Cu;  // 0054B2BF lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0054B2C3 push eax
    W8(c.esp + 0x6Cu, uint8_t(0xAu));  // 0054B2C4 mov byte ptr [esp+0x6C], 0x0A
    CallAt(c, R32(0x9222FCu), 0x0054B2CF);  // 0054B2C9 call [0x009222FC]
    c.ecx = R32(0x921E04u);  // 0054B2CF mov ecx, [0x00921E04]
    W32(c.ecx + 0x924u, c.eax);  // 0054B2D5 mov [ecx+0x924], eax
    c.esp = c.esp + 0x18u;  // 0054B2DB add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 0054B2DE lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0054B2E2 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x0054B2EB);  // 0054B2E6 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0054B2EB lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x8u));  // 0054B2EF mov byte ptr [esp+0x54], 0x08
    CallAt(c, 0x0011D640, 0x0054B2F9);  // 0054B2F4 call 0x0011D640
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0054B2F9 or ebx, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 0054B2FC lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.ebx);  // 0054B300 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x0054B309);  // 0054B304 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 0054B309 xorps xmm0, xmm0
    Push(c, c.ecx);  // 0054B30C push ecx
    c.eax = c.esp;  // 0054B30D mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0054B30F movss [eax], xmm0
    W32(c.esp + 0x1Cu, c.esp);  // 0054B313 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0054B317 push ecx
    c.eax = c.esp;  // 0054B318 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 0054B31A mov byte ptr [eax], 0x01
    c.edx = R32(0x921E04u);  // 0054B31D mov edx, [0x00921E04]
    W32(c.esp + 0x20u, c.esp);  // 0054B323 mov [esp+0x20], esp
    Push(c, c.ecx);  // 0054B327 push ecx
    c.ecx = R32(c.edx + 0x924u);  // 0054B328 mov ecx, [edx+0x924]
    c.eax = c.esp;  // 0054B32E mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0054B330 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0054B334 mov [eax], ecx
    CallAt(c, 0x00549E00, 0x0054B33B);  // 0054B336 call 0x00549E00
    c.edx = R32(0x921E04u);  // 0054B33B mov edx, [0x00921E04]
    W8(c.edx + 0x8F4u, uint8_t(0x1u));  // 0054B341 mov byte ptr [edx+0x8F4], 0x01
    c.eax = R32(0x921E04u);  // 0054B348 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x924u);  // 0054B34D mov eax, [eax+0x924]
    Push(c, c.eax);  // 0054B353 push eax
    CallAt(c, 0x0011DB20, 0x0054B359);  // 0054B354 call 0x0011DB20
    c.esi = c.eax;  // 0054B359 mov esi, eax
    c.esp = c.esp + 0x10u;  // 0054B35B add esp, 0x10
    if (c.esi == 0) {  // 0054B360 jnz 0x0054B367
        c.esi = 0x922E94u;  // 0054B362 mov esi, 0x922E94
    }
    Push(c, 0x62B73B4Du);  // 0054B367 push 0x62B73B4D
    c.ecx = c.esi;  // 0054B36C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0054B373);  // 0054B36E call 0x0011DB70
    if (c.eax == 0) {  // 0054B375 jnz 0x0054B392
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0054B377 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x18u, uint8_t((c.ecx & 0xFF)));  // 0054B37D mov byte ptr [esp+0x18], cl
        c.edx = R32(c.esp + 0x18u);  // 0054B381 mov edx, [esp+0x18]
        Push(c, c.edx);  // 0054B385 push edx
        Push(c, 0x62B73B4Du);  // 0054B386 push 0x62B73B4D
        c.ecx = c.esi;  // 0054B38B mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0054B392);  // 0054B38D call 0x0011EA10
    }
    Push(c, 0x802BA0u);  // 0054B392 push 0x802BA0
    c.ecx = c.esp + 0x1Cu;  // 0054B397 lea ecx, [esp+0x1C]
    W8(c.eax, uint8_t(0x1u));  // 0054B39B mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0054B3A3);  // 0054B39E call 0x0011EB50
    Push(c, 0x0u);  // 0054B3A3 push 0x00
    Push(c, 0x0u);  // 0054B3A5 push 0x00
    Push(c, 0x0u);  // 0054B3A7 push 0x00
    c.eax = c.esp + 0x24u;  // 0054B3A9 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0054B3AD push 0xD786B4C
    Push(c, c.eax);  // 0054B3B2 push eax
    W32(c.esp + 0x68u, 0xBu);  // 0054B3B3 mov dword ptr [esp+0x68], 0x0B
    CallAt(c, R32(0x9221C4u), 0x0054B3C1);  // 0054B3BB call [0x009221C4]
    Push(c, 0xCu);  // 0054B3C1 push 0x0C
    c.esi = c.eax;  // 0054B3C3 mov esi, eax
    CallAt(c, R32(0x922928u), 0x0054B3CB);  // 0054B3C5 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0054B3CB add esp, 0x18
    if (c.eax != 0) {  // 0054B3D0 jz 0x0054B3E4
        W32(c.eax, 0x7F5BA0u);  // 0054B3D2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x549740u);  // 0054B3D8 mov dword ptr [eax+0x04], 0x549740
        W32(c.eax + 0x8u, c.esi);  // 0054B3DF mov [eax+0x08], esi
        goto loc_0054B3E6;  // 0054B3E2 jmp 0x0054B3E6
    }
    c.eax = 0u;  // 0054B3E4 xor eax, eax
loc_0054B3E6:
    Push(c, 0x0u);  // 0054B3E6 push 0x00
    Push(c, c.eax);  // 0054B3E8 push eax
    Push(c, c.esi);  // 0054B3E9 push esi
    Push(c, 0x0u);  // 0054B3EA push 0x00
    Push(c, 0x0u);  // 0054B3EC push 0x00
    Push(c, 0x0u);  // 0054B3EE push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054B3F6);  // 0054B3F0 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0054B3F6 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 0054B3F9 lea ecx, [esp+0x18]
    W32(c.esp + 0x54u, c.ebx);  // 0054B3FD mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x0054B406);  // 0054B401 call 0x0011D640
    c.ecx = R32(0x921E04u);  // 0054B406 mov ecx, [0x00921E04]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x908u)));  // 0054B40C mov al, byte ptr [ecx+0x908]
    if ((c.eax & 0xFF) != 0) goto loc_0054B64C;  // 0054B414 jnz 0x0054B64C
    Push(c, 0x802210u);  // 0054B41A push 0x802210
    c.ecx = c.esp + 0x1Cu;  // 0054B41F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0054B428);  // 0054B423 call 0x0011EB50
    c.eax = R32(c.esp + 0x18u);  // 0054B428 mov eax, [esp+0x18]
    ua = c.eax;
    W32(c.esp + 0x54u, 0xCu);  // 0054B42E mov dword ptr [esp+0x54], 0x0C
    if (ua != 0) {  // 0054B436 jz 0x0054B43D
        c.eax = c.eax + 0x6u;  // 0054B438 add eax, 0x06
        goto loc_0054B43F;  // 0054B43B jmp 0x0054B43F
    }
    c.eax = 0u;  // 0054B43D xor eax, eax
loc_0054B43F:
    Push(c, 0x1u);  // 0054B43F push 0x01
    Push(c, 0x3F000000u);  // 0054B441 push 0x3F000000
    Push(c, 0x3F000000u);  // 0054B446 push 0x3F000000
    Push(c, 0x5B1AF321u);  // 0054B44B push 0x5B1AF321
    Push(c, c.eax);  // 0054B450 push eax
    CallAt(c, R32(0x922A30u), 0x0054B457);  // 0054B451 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 0054B457 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0054B45A lea ecx, [esp+0x18]
    c.edi = c.eax;  // 0054B45E mov edi, eax
    W32(c.esp + 0x54u, c.ebx);  // 0054B460 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x0054B469);  // 0054B464 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0054B469 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0054B470 jz 0x0054B477
        c.ecx = c.eax + 0x4u;  // 0054B472 lea ecx, [eax+0x04]
        goto loc_0054B479;  // 0054B475 jmp 0x0054B479
    }
    c.ecx = 0u;  // 0054B477 xor ecx, ecx
loc_0054B479:
    c.edx = R32(c.ecx);  // 0054B479 mov edx, [ecx]
    c.eax = 0x5B1AF321u;  // 0054B47B mov eax, 0x5B1AF321
    Push(c, c.eax);  // 0054B480 push eax
    Push(c, c.ecx);  // 0054B481 push ecx
    c.eax = c.esp;  // 0054B482 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0054B484 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 0054B488 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0054B48F);  // 0054B48A call 0x0011E570
    Push(c, 0x0u);  // 0054B48F push 0x00
    Push(c, 0xF95C2FCFu);  // 0054B491 push 0xF95C2FCF
    Push(c, c.edi);  // 0054B496 push edi
    CallAt(c, R32(0x922A34u), 0x0054B49D);  // 0054B497 call [0x00922A34]
    c.eax = R32(0x921E04u);  // 0054B49D mov eax, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 0054B4A2 add esp, 0x14
    if (c.eax != 0) {  // 0054B4A7 jz 0x0054B4AE
        c.eax = c.eax + 0x4u;  // 0054B4A9 add eax, 0x04
        goto loc_0054B4B0;  // 0054B4AC jmp 0x0054B4B0
    }
    c.eax = 0u;  // 0054B4AE xor eax, eax
loc_0054B4B0:
    c.esi = R32(c.eax);  // 0054B4B0 mov esi, [eax]
    Push(c, 0xCu);  // 0054B4B2 push 0x0C
    CallAt(c, R32(0x922928u), 0x0054B4BA);  // 0054B4B4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0054B4BA add esp, 0x04
    if (c.eax != 0) {  // 0054B4BF jz 0x0054B4D3
        W32(c.eax, 0x7F5BA0u);  // 0054B4C1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x536060u);  // 0054B4C7 mov dword ptr [eax+0x04], 0x536060
        W32(c.eax + 0x8u, c.esi);  // 0054B4CE mov [eax+0x08], esi
        goto loc_0054B4D5;  // 0054B4D1 jmp 0x0054B4D5
    }
    c.eax = 0u;  // 0054B4D3 xor eax, eax
loc_0054B4D5:
    Push(c, 0x0u);  // 0054B4D5 push 0x00
    Push(c, c.eax);  // 0054B4D7 push eax
    Push(c, c.esi);  // 0054B4D8 push esi
    Push(c, 0x0u);  // 0054B4D9 push 0x00
    Push(c, 0x0u);  // 0054B4DB push 0x00
    Push(c, 0x0u);  // 0054B4DD push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054B4E5);  // 0054B4DF call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0054B4E5 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0054B4EA add esp, 0x18
    if (c.eax != 0) {  // 0054B4EF jz 0x0054B4F6
        c.eax = c.eax + 0x4u;  // 0054B4F1 add eax, 0x04
        goto loc_0054B4F8;  // 0054B4F4 jmp 0x0054B4F8
    }
    c.eax = 0u;  // 0054B4F6 xor eax, eax
loc_0054B4F8:
    c.esi = R32(c.eax);  // 0054B4F8 mov esi, [eax]
    Push(c, 0x10u);  // 0054B4FA push 0x10
    CallAt(c, R32(0x922928u), 0x0054B502);  // 0054B4FC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0054B502 add esp, 0x04
    if (c.eax != 0) {  // 0054B507 jz 0x0054B51E
        W32(c.eax, 0x7F4A1Cu);  // 0054B509 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x5362D0u);  // 0054B50F mov dword ptr [eax+0x04], 0x5362D0
        W32(c.eax + 0x8u, c.esi);  // 0054B516 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0054B519 mov [eax+0x0C], edi
        goto loc_0054B520;  // 0054B51C jmp 0x0054B520
    }
    c.eax = 0u;  // 0054B51E xor eax, eax
loc_0054B520:
    Push(c, 0x0u);  // 0054B520 push 0x00
    Push(c, c.eax);  // 0054B522 push eax
    Push(c, c.esi);  // 0054B523 push esi
    Push(c, 0x0u);  // 0054B524 push 0x00
    Push(c, 0x0u);  // 0054B526 push 0x00
    Push(c, 0x0u);  // 0054B528 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054B530);  // 0054B52A call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0054B530 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0054B535 add esp, 0x18
    if (c.eax != 0) {  // 0054B53A jz 0x0054B541
        c.eax = c.eax + 0x4u;  // 0054B53C add eax, 0x04
        goto loc_0054B543;  // 0054B53F jmp 0x0054B543
    }
    c.eax = 0u;  // 0054B541 xor eax, eax
loc_0054B543:
    c.esi = R32(c.eax);  // 0054B543 mov esi, [eax]
    Push(c, 0xCu);  // 0054B545 push 0x0C
    CallAt(c, R32(0x922928u), 0x0054B54D);  // 0054B547 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0054B54D add esp, 0x04
    if (c.eax != 0) {  // 0054B552 jz 0x0054B566
        W32(c.eax, 0x7F5BA0u);  // 0054B554 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x536330u);  // 0054B55A mov dword ptr [eax+0x04], 0x536330
        W32(c.eax + 0x8u, c.esi);  // 0054B561 mov [eax+0x08], esi
        goto loc_0054B568;  // 0054B564 jmp 0x0054B568
    }
    c.eax = 0u;  // 0054B566 xor eax, eax
loc_0054B568:
    Push(c, 0x0u);  // 0054B568 push 0x00
    Push(c, c.eax);  // 0054B56A push eax
    Push(c, c.esi);  // 0054B56B push esi
    Push(c, 0x0u);  // 0054B56C push 0x00
    Push(c, 0x0u);  // 0054B56E push 0x00
    Push(c, 0x0u);  // 0054B570 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054B578);  // 0054B572 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0054B578 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0054B57D add esp, 0x18
    if (c.eax != 0) {  // 0054B582 jz 0x0054B589
        c.eax = c.eax + 0x4u;  // 0054B584 add eax, 0x04
        goto loc_0054B58B;  // 0054B587 jmp 0x0054B58B
    }
    c.eax = 0u;  // 0054B589 xor eax, eax
loc_0054B58B:
    c.esi = R32(c.eax);  // 0054B58B mov esi, [eax]
    Push(c, 0xCu);  // 0054B58D push 0x0C
    CallAt(c, R32(0x922928u), 0x0054B595);  // 0054B58F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0054B595 add esp, 0x04
    if (c.eax != 0) {  // 0054B59A jz 0x0054B5AE
        W32(c.eax, 0x7F5BA0u);  // 0054B59C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5364B0u);  // 0054B5A2 mov dword ptr [eax+0x04], 0x5364B0
        W32(c.eax + 0x8u, c.esi);  // 0054B5A9 mov [eax+0x08], esi
        goto loc_0054B5B0;  // 0054B5AC jmp 0x0054B5B0
    }
    c.eax = 0u;  // 0054B5AE xor eax, eax
loc_0054B5B0:
    Push(c, 0x0u);  // 0054B5B0 push 0x00
    Push(c, c.eax);  // 0054B5B2 push eax
    Push(c, c.esi);  // 0054B5B3 push esi
    Push(c, 0x0u);  // 0054B5B4 push 0x00
    Push(c, 0x0u);  // 0054B5B6 push 0x00
    Push(c, 0x0u);  // 0054B5B8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054B5C0);  // 0054B5BA call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0054B5C0 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x890u);  // 0054B5C5 mov ecx, [eax+0x890]
    Push(c, 0x70B89A4u);  // 0054B5CB push 0x70B89A4
    Push(c, 0x70B89A4u);  // 0054B5D0 push 0x70B89A4
    Push(c, 0x70B89A4u);  // 0054B5D5 push 0x70B89A4
    Push(c, c.ecx);  // 0054B5DA push ecx
    CallAt(c, R32(0x922710u), 0x0054B5E1);  // 0054B5DB call [0x00922710]
    c.edx = R32(0x921E04u);  // 0054B5E1 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x848u);  // 0054B5E7 mov eax, [edx+0x848]
    Push(c, 0x70B89A4u);  // 0054B5ED push 0x70B89A4
    Push(c, 0x70B89A4u);  // 0054B5F2 push 0x70B89A4
    Push(c, 0x70B89A4u);  // 0054B5F7 push 0x70B89A4
    Push(c, c.eax);  // 0054B5FC push eax
    CallAt(c, R32(0x922710u), 0x0054B603);  // 0054B5FD call [0x00922710]
    c.ecx = R32(0x921E04u);  // 0054B603 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x934u);  // 0054B609 mov edx, [ecx+0x934]
    Push(c, 0x70B89A4u);  // 0054B60F push 0x70B89A4
    Push(c, 0x70B89A4u);  // 0054B614 push 0x70B89A4
    Push(c, 0x70B89A4u);  // 0054B619 push 0x70B89A4
    Push(c, c.edx);  // 0054B61E push edx
    CallAt(c, R32(0x922710u), 0x0054B625);  // 0054B61F call [0x00922710]
    c.eax = R32(0x921E04u);  // 0054B625 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x860u);  // 0054B62A mov ecx, [eax+0x860]
    c.esp = c.esp + 0x48u;  // 0054B630 add esp, 0x48
    Push(c, 0x70B89A4u);  // 0054B633 push 0x70B89A4
    Push(c, 0x70B89A4u);  // 0054B638 push 0x70B89A4
    Push(c, 0x70B89A4u);  // 0054B63D push 0x70B89A4
    Push(c, c.ecx);  // 0054B642 push ecx
    CallAt(c, R32(0x922710u), 0x0054B649);  // 0054B643 call [0x00922710]
    c.esp = c.esp + 0x10u;  // 0054B649 add esp, 0x10
loc_0054B64C:
    c.ecx = R32(c.esp + 0x4Cu);  // 0054B64C mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 0054B650 pop edi
    c.esi = Pop(c);  // 0054B651 pop esi
    c.ebp = Pop(c);  // 0054B652 pop ebp
    W32(c.fs_base, c.ecx);  // 0054B653 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0054B65A pop ebx
    c.esp = c.esp + 0x48u;  // 0054B65B add esp, 0x48
    return Ret(c);  // 0054B65E ret
}

// BroLvl_kasserine_Ev06RunningAway (00555EA0): calls the script interface's GScr_GetEntArray ("ev06_running_away_enemy_spawn02"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev06_tanks_start_moving"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev06_second_exit_through_window_stupid_clip"), BroScr_TriggerOn, the script interface's GScr_DisconnectPaths, the script interface's GScr_GetEntArray ("ev06_running_away_enemy_spawn03"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, Scr_GetEntArray ("ev07_triggers"), DynArray_Resize, BroScr_TriggerOn, DynArray_Resize, ScrCall_ScrEnt_GetTarget, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrWait_NotifyName ("ev06_second_exit_blocked"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev06_last_run_baddie_trigger00"), BroScr_TriggerOn, Scr_WaitTill, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free (notify hashes 0xFFFFFFFF, 0x5B5BA628, 0x1D76E920); threads of BroScr_FloodSpawnerTriggerThink, BroLvl_kasserine_Event2Dialogue, BroLvl_kasserine_Event6TankTargetByExit, BroLvl_kasserine_Ev06PanzerPath, BroLvl_kasserine_Ev06TankGauntlet, BroLvl_kasserine_Event6Hanomag, BroLvl_kasserine_Event6DestroySecondExit; in an SEH frame, its script strings released
void BroLvl_kasserine_Ev06RunningAway(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00555EA0 push 0xFFFFFFFF
    Push(c, 0x34B41Fu);  // 00555EA2 push 0x34B41F
    c.eax = R32(c.fs_base);  // 00555EA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00555EAD push eax
    W32(c.fs_base, c.esp);  // 00555EAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00555EB5 sub esp, 0x14
    Push(c, c.ebx);  // 00555EB8 push ebx
    Push(c, c.ebp);  // 00555EB9 push ebp
    Push(c, c.esi);  // 00555EBA push esi
    Push(c, c.edi);  // 00555EBB push edi
    Push(c, 0x804674u);  // 00555EBC push 0x804674
    c.ecx = c.esp + 0x14u;  // 00555EC1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00555ECA);  // 00555EC5 call 0x0011EB50
    c.ebp = 0u;  // 00555ECA xor ebp, ebp
    Push(c, c.ebp);  // 00555ECC push ebp
    Push(c, c.ebp);  // 00555ECD push ebp
    Push(c, c.ebp);  // 00555ECE push ebp
    c.eax = c.esp + 0x1Cu;  // 00555ECF lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00555ED3 push 0xD786B4C
    Push(c, c.eax);  // 00555ED8 push eax
    W32(c.esp + 0x40u, c.ebp);  // 00555ED9 mov [esp+0x40], ebp
    CallAt(c, R32(0x9221C4u), 0x00555EE3);  // 00555EDD call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00555EE3 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00555EE6 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00555EEA mov esi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00555EEC mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00555EF9);  // 00555EF4 call 0x0011D640
    Push(c, 0xCu);  // 00555EF9 push 0x0C
    CallAt(c, R32(0x922928u), 0x00555F01);  // 00555EFB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00555F01 add esp, 0x04
    if (c.eax != c.ebp) {  // 00555F06 jz 0x00555F1A
        W32(c.eax, 0x7F5BA0u);  // 00555F08 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1B4E40u);  // 00555F0E mov dword ptr [eax+0x04], 0x1B4E40
        W32(c.eax + 0x8u, c.esi);  // 00555F15 mov [eax+0x08], esi
        goto loc_00555F1C;  // 00555F18 jmp 0x00555F1C
    }
    c.eax = 0u;  // 00555F1A xor eax, eax
loc_00555F1C:
    Push(c, c.ebp);  // 00555F1C push ebp
    Push(c, c.eax);  // 00555F1D push eax
    Push(c, c.esi);  // 00555F1E push esi
    Push(c, c.ebp);  // 00555F1F push ebp
    Push(c, c.ebp);  // 00555F20 push ebp
    Push(c, c.ebp);  // 00555F21 push ebp
    CallAt(c, R32(0x92216Cu), 0x00555F28);  // 00555F22 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00555F28 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00555F2D add esp, 0x18
    if (c.eax != c.ebp) {  // 00555F32 jz 0x00555F39
        c.ecx = c.eax + 0x4u;  // 00555F34 lea ecx, [eax+0x04]
        goto loc_00555F3B;  // 00555F37 jmp 0x00555F3B
    }
    c.ecx = 0u;  // 00555F39 xor ecx, ecx
loc_00555F3B:
    LoadSS(c, 0, R32(0x83EB20u));  // 00555F3B movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.ecx);  // 00555F43 mov esi, [ecx]
    Push(c, 0x18u);  // 00555F45 push 0x18
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00555F47 movss [esp+0x14], xmm0
    c.edi = c.eax + 0x8C0u;  // 00555F4D lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x00555F59);  // 00555F53 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00555F59 add esp, 0x04
    if (c.eax != c.ebp) {  // 00555F5E jz 0x00555F85
        c.edx = R32(c.esp + 0x10u);  // 00555F60 mov edx, [esp+0x10]
        W32(c.eax, 0x8023D4u);  // 00555F64 mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 00555F6A mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 00555F71 mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 00555F74 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 00555F76 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x8u);  // 00555F79 mov dword ptr [eax+0x10], 0x08
        W32(c.eax + 0x14u, c.edx);  // 00555F80 mov [eax+0x14], edx
        goto loc_00555F87;  // 00555F83 jmp 0x00555F87
    }
    c.eax = 0u;  // 00555F85 xor eax, eax
loc_00555F87:
    Push(c, c.ebp);  // 00555F87 push ebp
    Push(c, c.eax);  // 00555F88 push eax
    Push(c, c.esi);  // 00555F89 push esi
    Push(c, c.ebp);  // 00555F8A push ebp
    Push(c, c.ebp);  // 00555F8B push ebp
    Push(c, c.ebp);  // 00555F8C push ebp
    CallAt(c, R32(0x92216Cu), 0x00555F93);  // 00555F8D call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00555F93 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00555F98 add esp, 0x18
    if (c.eax != c.ebp) {  // 00555F9D jz 0x00555FA4
        c.eax = c.eax + 0x4u;  // 00555F9F add eax, 0x04
        goto loc_00555FA6;  // 00555FA2 jmp 0x00555FA6
    }
    c.eax = 0u;  // 00555FA4 xor eax, eax
loc_00555FA6:
    c.esi = R32(c.eax);  // 00555FA6 mov esi, [eax]
    Push(c, 0xCu);  // 00555FA8 push 0x0C
    CallAt(c, R32(0x922928u), 0x00555FB0);  // 00555FAA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00555FB0 add esp, 0x04
    if (c.eax != c.ebp) {  // 00555FB5 jz 0x00555FC9
        W32(c.eax, 0x7F5BA0u);  // 00555FB7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x543B70u);  // 00555FBD mov dword ptr [eax+0x04], 0x543B70
        W32(c.eax + 0x8u, c.esi);  // 00555FC4 mov [eax+0x08], esi
        goto loc_00555FCB;  // 00555FC7 jmp 0x00555FCB
    }
    c.eax = 0u;  // 00555FC9 xor eax, eax
loc_00555FCB:
    Push(c, c.ebp);  // 00555FCB push ebp
    Push(c, c.eax);  // 00555FCC push eax
    Push(c, c.esi);  // 00555FCD push esi
    Push(c, c.ebp);  // 00555FCE push ebp
    Push(c, c.ebp);  // 00555FCF push ebp
    Push(c, c.ebp);  // 00555FD0 push ebp
    CallAt(c, R32(0x92216Cu), 0x00555FD7);  // 00555FD1 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00555FD7 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00555FDC add esp, 0x18
    if (c.eax != c.ebp) {  // 00555FE1 jz 0x00555FE8
        c.eax = c.eax + 0x4u;  // 00555FE3 add eax, 0x04
        goto loc_00555FEA;  // 00555FE6 jmp 0x00555FEA
    }
    c.eax = 0u;  // 00555FE8 xor eax, eax
loc_00555FEA:
    c.esi = R32(c.eax);  // 00555FEA mov esi, [eax]
    Push(c, 0xCu);  // 00555FEC push 0x0C
    CallAt(c, R32(0x922928u), 0x00555FF4);  // 00555FEE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00555FF4 add esp, 0x04
    if (c.eax != c.ebp) {  // 00555FF9 jz 0x0055600D
        W32(c.eax, 0x7F5BA0u);  // 00555FFB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x54A4A0u);  // 00556001 mov dword ptr [eax+0x04], 0x54A4A0
        W32(c.eax + 0x8u, c.esi);  // 00556008 mov [eax+0x08], esi
        goto loc_0055600F;  // 0055600B jmp 0x0055600F
    }
    c.eax = 0u;  // 0055600D xor eax, eax
loc_0055600F:
    Push(c, c.ebp);  // 0055600F push ebp
    Push(c, c.eax);  // 00556010 push eax
    Push(c, c.esi);  // 00556011 push esi
    Push(c, c.ebp);  // 00556012 push ebp
    Push(c, c.ebp);  // 00556013 push ebp
    Push(c, c.ebp);  // 00556014 push ebp
    CallAt(c, R32(0x92216Cu), 0x0055601B);  // 00556015 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055601B add esp, 0x18
    Push(c, 0x80465Cu);  // 0055601E push 0x80465C
    c.ecx = c.esp + 0x14u;  // 00556023 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0055602C);  // 00556027 call 0x0011EB50
    Push(c, c.ebp);  // 0055602C push ebp
    Push(c, c.ebp);  // 0055602D push ebp
    Push(c, c.ebp);  // 0055602E push ebp
    c.eax = c.esp + 0x1Cu;  // 0055602F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00556033 push 0xD786B4C
    c.ebx = 0x1u;  // 00556038 mov ebx, 0x01
    Push(c, c.eax);  // 0055603D push eax
    W32(c.esp + 0x40u, c.ebx);  // 0055603E mov [esp+0x40], ebx
    CallAt(c, R32(0x9221C4u), 0x00556048);  // 00556042 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00556048 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0055604B lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0055604F mov edi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00556051 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0055605E);  // 00556059 call 0x0011D640
    Push(c, 0x10u);  // 0055605E push 0x10
    CallAt(c, R32(0x922928u), 0x00556066);  // 00556060 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00556066 add esp, 0x04
    if (c.eax != c.ebp) {  // 0055606B jz 0x00556086
        W32(c.eax, 0x7F4A1Cu);  // 0055606D mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x5433E0u);  // 00556073 mov dword ptr [eax+0x04], 0x5433E0
        W32(c.eax + 0x8u, c.edi);  // 0055607A mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x1Cu);  // 0055607D mov dword ptr [eax+0x0C], 0x1C
        goto loc_00556088;  // 00556084 jmp 0x00556088
    }
    c.eax = 0u;  // 00556086 xor eax, eax
loc_00556088:
    Push(c, c.ebp);  // 00556088 push ebp
    Push(c, c.eax);  // 00556089 push eax
    Push(c, c.edi);  // 0055608A push edi
    Push(c, c.ebp);  // 0055608B push ebp
    Push(c, c.ebp);  // 0055608C push ebp
    Push(c, c.ebp);  // 0055608D push ebp
    CallAt(c, R32(0x92216Cu), 0x00556094);  // 0055608E call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00556094 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00556099 add esp, 0x18
    if (c.eax != c.ebp) {  // 0055609E jz 0x005560A5
        c.ecx = c.eax + 0x4u;  // 005560A0 lea ecx, [eax+0x04]
        goto loc_005560A7;  // 005560A3 jmp 0x005560A7
    }
    c.ecx = 0u;  // 005560A5 xor ecx, ecx
loc_005560A7:
    c.eax = 0x83DB64C4u;  // 005560A7 mov eax, 0x83DB64C4
    Push(c, c.eax);  // 005560AC push eax
    Push(c, c.ecx);  // 005560AD push ecx
    c.ecx = R32(c.ecx);  // 005560AE mov ecx, [ecx]
    c.eax = c.esp;  // 005560B0 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005560B2 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 005560B6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005560BD);  // 005560B8 call 0x0011E570
    c.edx = R32(0x921E04u);  // 005560BD mov edx, [0x00921E04]
    c.edi = R32(c.edx + 0x924u);  // 005560C3 mov edi, [edx+0x924]
    Push(c, 0x14u);  // 005560C9 push 0x14
    CallAt(c, R32(0x922928u), 0x005560D1);  // 005560CB call [0x00922928]
    c.esp = c.esp + 0xCu;  // 005560D1 add esp, 0x0C
    if (c.eax != c.ebp) {  // 005560D6 jz 0x005560F0
        W32(c.eax, 0x7FFB9Cu);  // 005560D8 mov dword ptr [eax], 0x7FFB9C
        W32(c.eax + 0x4u, 0x5446E0u);  // 005560DE mov dword ptr [eax+0x04], 0x5446E0
        W32(c.eax + 0x8u, c.edi);  // 005560E5 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebp);  // 005560E8 mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.ebx);  // 005560EB mov [eax+0x10], ebx
        goto loc_005560F2;  // 005560EE jmp 0x005560F2
    }
    c.eax = 0u;  // 005560F0 xor eax, eax
loc_005560F2:
    Push(c, c.ebp);  // 005560F2 push ebp
    Push(c, c.eax);  // 005560F3 push eax
    Push(c, c.edi);  // 005560F4 push edi
    Push(c, c.ebp);  // 005560F5 push ebp
    Push(c, c.ebp);  // 005560F6 push ebp
    Push(c, c.ebp);  // 005560F7 push ebp
    CallAt(c, R32(0x92216Cu), 0x005560FE);  // 005560F8 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 005560FE mov eax, [0x00921E04]
    W8(c.eax + 0x923u, uint8_t(0x0u));  // 00556103 mov byte ptr [eax+0x923], 0x00
    c.eax = R32(0x921E04u);  // 0055610A mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0055610F add esp, 0x18
    if (c.eax != c.ebp) {  // 00556114 jz 0x0055611B
        c.eax = c.eax + 0x4u;  // 00556116 add eax, 0x04
        goto loc_0055611D;  // 00556119 jmp 0x0055611D
    }
    c.eax = 0u;  // 0055611B xor eax, eax
loc_0055611D:
    c.edi = R32(c.eax);  // 0055611D mov edi, [eax]
    Push(c, 0x10u);  // 0055611F push 0x10
    CallAt(c, R32(0x922928u), 0x00556127);  // 00556121 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00556127 add esp, 0x04
    ua = c.eax; ub = c.ebp;
    c.esi = 0x5449D0u;  // 0055612C mov esi, 0x5449D0
    if (ua != ub) {  // 00556131 jz 0x00556144
        W32(c.eax, 0x7F4A1Cu);  // 00556133 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.esi);  // 00556139 mov [eax+0x04], esi
        W32(c.eax + 0x8u, c.edi);  // 0055613C mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 0055613F mov [eax+0x0C], ebx
        goto loc_00556146;  // 00556142 jmp 0x00556146
    }
    c.eax = 0u;  // 00556144 xor eax, eax
loc_00556146:
    Push(c, c.ebp);  // 00556146 push ebp
    Push(c, c.eax);  // 00556147 push eax
    Push(c, c.edi);  // 00556148 push edi
    Push(c, c.ebp);  // 00556149 push ebp
    Push(c, c.ebp);  // 0055614A push ebp
    Push(c, c.ebp);  // 0055614B push ebp
    CallAt(c, R32(0x92216Cu), 0x00556152);  // 0055614C call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00556152 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00556157 add esp, 0x18
    if (c.eax != c.ebp) {  // 0055615C jz 0x00556163
        c.eax = c.eax + 0x4u;  // 0055615E add eax, 0x04
        goto loc_00556165;  // 00556161 jmp 0x00556165
    }
    c.eax = 0u;  // 00556163 xor eax, eax
loc_00556165:
    c.edi = R32(c.eax);  // 00556165 mov edi, [eax]
    Push(c, 0x10u);  // 00556167 push 0x10
    CallAt(c, R32(0x922928u), 0x0055616F);  // 00556169 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055616F add esp, 0x04
    ua = c.eax; ub = c.ebp;
    c.ebx = 0x2u;  // 00556174 mov ebx, 0x02
    if (ua != ub) {  // 00556179 jz 0x0055618C
        W32(c.eax, 0x7F4A1Cu);  // 0055617B mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.esi);  // 00556181 mov [eax+0x04], esi
        W32(c.eax + 0x8u, c.edi);  // 00556184 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 00556187 mov [eax+0x0C], ebx
        goto loc_0055618E;  // 0055618A jmp 0x0055618E
    }
    c.eax = 0u;  // 0055618C xor eax, eax
loc_0055618E:
    Push(c, c.ebp);  // 0055618E push ebp
    Push(c, c.eax);  // 0055618F push eax
    Push(c, c.edi);  // 00556190 push edi
    Push(c, c.ebp);  // 00556191 push ebp
    Push(c, c.ebp);  // 00556192 push ebp
    Push(c, c.ebp);  // 00556193 push ebp
    CallAt(c, R32(0x92216Cu), 0x0055619A);  // 00556194 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0055619A mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0055619F add esp, 0x18
    if (c.eax != c.ebp) {  // 005561A4 jz 0x005561AB
        c.eax = c.eax + 0x4u;  // 005561A6 add eax, 0x04
        goto loc_005561AD;  // 005561A9 jmp 0x005561AD
    }
    c.eax = 0u;  // 005561AB xor eax, eax
loc_005561AD:
    c.edi = R32(c.eax);  // 005561AD mov edi, [eax]
    Push(c, 0xCu);  // 005561AF push 0x0C
    CallAt(c, R32(0x922928u), 0x005561B7);  // 005561B1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005561B7 add esp, 0x04
    if (c.eax != c.ebp) {  // 005561BC jz 0x005561D0
        W32(c.eax, 0x7F5BA0u);  // 005561BE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x543EA0u);  // 005561C4 mov dword ptr [eax+0x04], 0x543EA0
        W32(c.eax + 0x8u, c.edi);  // 005561CB mov [eax+0x08], edi
        goto loc_005561D2;  // 005561CE jmp 0x005561D2
    }
    c.eax = 0u;  // 005561D0 xor eax, eax
loc_005561D2:
    Push(c, c.ebp);  // 005561D2 push ebp
    Push(c, c.eax);  // 005561D3 push eax
    Push(c, c.edi);  // 005561D4 push edi
    Push(c, c.ebp);  // 005561D5 push ebp
    Push(c, c.ebp);  // 005561D6 push ebp
    Push(c, c.ebp);  // 005561D7 push ebp
    CallAt(c, R32(0x92216Cu), 0x005561DE);  // 005561D8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005561DE add esp, 0x18
    Push(c, 0x804630u);  // 005561E1 push 0x804630
    c.ecx = c.esp + 0x14u;  // 005561E6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005561EF);  // 005561EA call 0x0011EB50
    Push(c, c.ebp);  // 005561EF push ebp
    Push(c, c.ebp);  // 005561F0 push ebp
    Push(c, c.ebp);  // 005561F1 push ebp
    c.ecx = c.esp + 0x1Cu;  // 005561F2 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005561F6 push 0xD786B4C
    Push(c, c.ecx);  // 005561FB push ecx
    W32(c.esp + 0x40u, c.ebx);  // 005561FC mov [esp+0x40], ebx
    CallAt(c, R32(0x9221C4u), 0x00556206);  // 00556200 call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00556206 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00556209 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0055620C lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00556210 mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 00556212 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0055621B);  // 00556216 call 0x0011D640
    Push(c, c.ecx);  // 0055621B push ecx
    c.eax = c.esp;  // 0055621C mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0055621E mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 00556222 mov [eax], edi
    CallAt(c, 0x0019B940, 0x00556229);  // 00556224 call 0x0019B940
    Push(c, c.edi);  // 00556229 push edi
    CallAt(c, R32(0x922570u), 0x00556230);  // 0055622A call [0x00922570]
    c.esp = c.esp + 0x8u;  // 00556230 add esp, 0x08
    Push(c, 0x804610u);  // 00556233 push 0x804610
    c.ecx = c.esp + 0x14u;  // 00556238 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00556241);  // 0055623C call 0x0011EB50
    Push(c, c.ebp);  // 00556241 push ebp
    Push(c, c.ebp);  // 00556242 push ebp
    Push(c, c.ebp);  // 00556243 push ebp
    c.edx = c.esp + 0x1Cu;  // 00556244 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00556248 push 0xD786B4C
    Push(c, c.edx);  // 0055624D push edx
    W32(c.esp + 0x40u, 0x3u);  // 0055624E mov dword ptr [esp+0x40], 0x03
    CallAt(c, R32(0x9221C4u), 0x0055625C);  // 00556256 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055625C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0055625F lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00556263 mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 00556265 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0055626E);  // 00556269 call 0x0011D640
    Push(c, 0xCu);  // 0055626E push 0x0C
    CallAt(c, R32(0x922928u), 0x00556276);  // 00556270 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00556276 add esp, 0x04
    if (c.eax != c.ebp) {  // 0055627B jz 0x0055628F
        W32(c.eax, 0x7F5BA0u);  // 0055627D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1B4E40u);  // 00556283 mov dword ptr [eax+0x04], 0x1B4E40
        W32(c.eax + 0x8u, c.edi);  // 0055628A mov [eax+0x08], edi
        goto loc_00556291;  // 0055628D jmp 0x00556291
    }
    c.eax = 0u;  // 0055628F xor eax, eax
loc_00556291:
    Push(c, c.ebp);  // 00556291 push ebp
    Push(c, c.eax);  // 00556292 push eax
    Push(c, c.edi);  // 00556293 push edi
    Push(c, c.ebp);  // 00556294 push ebp
    Push(c, c.ebp);  // 00556295 push ebp
    Push(c, c.ebp);  // 00556296 push ebp
    CallAt(c, R32(0x92216Cu), 0x0055629D);  // 00556297 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055629D add esp, 0x18
    c.eax = 0xE2A210CFu;  // 005562A0 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 005562A5 push eax
    Push(c, c.ecx);  // 005562A6 push ecx
    c.eax = c.esp;  // 005562A7 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005562A9 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 005562AD mov [eax], edi
    CallAt(c, 0x0011E570, 0x005562B4);  // 005562AF call 0x0011E570
    c.eax = R32(0x921E04u);  // 005562B4 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 005562B9 add esp, 0x08
    if (c.eax != c.ebp) {  // 005562BE jz 0x005562C5
        c.eax = c.eax + 0x4u;  // 005562C0 add eax, 0x04
        goto loc_005562C7;  // 005562C3 jmp 0x005562C7
    }
    c.eax = 0u;  // 005562C5 xor eax, eax
loc_005562C7:
    c.edi = R32(c.eax);  // 005562C7 mov edi, [eax]
    Push(c, 0xCu);  // 005562C9 push 0x0C
    CallAt(c, R32(0x922928u), 0x005562D1);  // 005562CB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005562D1 add esp, 0x04
    if (c.eax != c.ebp) {  // 005562D6 jz 0x005562EA
        W32(c.eax, 0x7F5BA0u);  // 005562D8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x544B50u);  // 005562DE mov dword ptr [eax+0x04], 0x544B50
        W32(c.eax + 0x8u, c.edi);  // 005562E5 mov [eax+0x08], edi
        goto loc_005562EC;  // 005562E8 jmp 0x005562EC
    }
    c.eax = 0u;  // 005562EA xor eax, eax
loc_005562EC:
    Push(c, c.ebp);  // 005562EC push ebp
    Push(c, c.eax);  // 005562ED push eax
    Push(c, c.edi);  // 005562EE push edi
    Push(c, c.ebp);  // 005562EF push ebp
    Push(c, c.ebp);  // 005562F0 push ebp
    Push(c, c.ebp);  // 005562F1 push ebp
    CallAt(c, R32(0x92216Cu), 0x005562F8);  // 005562F2 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 005562F8 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 005562FD add esp, 0x18
    if (c.eax != c.ebp) {  // 00556302 jz 0x00556309
        c.ecx = c.eax + 0x4u;  // 00556304 lea ecx, [eax+0x04]
        goto loc_0055630B;  // 00556307 jmp 0x0055630B
    }
    c.ecx = 0u;  // 00556309 xor ecx, ecx
loc_0055630B:
    LoadSS(c, 0, R32(0x800B10u));  // 0055630B movss xmm0, dword ptr [0x00800B10]
    c.edi = R32(c.ecx);  // 00556313 mov edi, [ecx]
    Push(c, 0x18u);  // 00556315 push 0x18
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00556317 movss [esp+0x14], xmm0
    c.ebx = c.eax + 0x8C0u;  // 0055631D lea ebx, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x00556329);  // 00556323 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00556329 add esp, 0x04
    if (c.eax != c.ebp) {  // 0055632E jz 0x00556355
        c.edx = R32(c.esp + 0x10u);  // 00556330 mov edx, [esp+0x10]
        W32(c.eax, 0x8023D4u);  // 00556334 mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 0055633A mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.edi);  // 00556341 mov [eax+0x08], edi
        c.ecx = R32(c.ebx);  // 00556344 mov ecx, [ebx]
        W32(c.eax + 0xCu, c.ecx);  // 00556346 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x9u);  // 00556349 mov dword ptr [eax+0x10], 0x09
        W32(c.eax + 0x14u, c.edx);  // 00556350 mov [eax+0x14], edx
        goto loc_00556357;  // 00556353 jmp 0x00556357
    }
    c.eax = 0u;  // 00556355 xor eax, eax
loc_00556357:
    Push(c, c.ebp);  // 00556357 push ebp
    Push(c, c.eax);  // 00556358 push eax
    Push(c, c.edi);  // 00556359 push edi
    Push(c, c.ebp);  // 0055635A push ebp
    Push(c, c.ebp);  // 0055635B push ebp
    Push(c, c.ebp);  // 0055635C push ebp
    CallAt(c, R32(0x92216Cu), 0x00556363);  // 0055635D call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00556363 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00556368 add esp, 0x18
    if (c.eax != c.ebp) {  // 0055636D jz 0x00556374
        c.eax = c.eax + 0x4u;  // 0055636F add eax, 0x04
        goto loc_00556376;  // 00556372 jmp 0x00556376
    }
    c.eax = 0u;  // 00556374 xor eax, eax
loc_00556376:
    c.eax = R32(c.eax);  // 00556376 mov eax, [eax]
    Push(c, 0x5B5BA628u);  // 00556378 push 0x5B5BA628
    Push(c, c.eax);  // 0055637D push eax
    CallAt(c, R32(0x9221A4u), 0x00556384);  // 0055637E call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00556384 add esp, 0x08
    W32(c.esp + 0x18u, c.ebp);  // 00556387 mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 0055638B mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 0055638F mov [esp+0x20], ebp
    Push(c, 0x804600u);  // 00556393 push 0x804600
    c.ecx = c.esp + 0x14u;  // 00556398 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, 0x4u);  // 0055639C mov dword ptr [esp+0x30], 0x04
    CallAt(c, 0x0011EB50, 0x005563A9);  // 005563A4 call 0x0011EB50
    Push(c, c.ebp);  // 005563A9 push ebp
    c.ecx = c.esp + 0x1Cu;  // 005563AA lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005563AE push ecx
    c.eax = 0x2D36ED4Eu;  // 005563AF mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005563B4 push eax
    c.edx = c.esp + 0x1Cu;  // 005563B5 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005563B9 push edx
    W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 005563BA mov byte ptr [esp+0x3C], 0x05
    CallAt(c, 0x0011F5D0, 0x005563C4);  // 005563BF call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005563C4 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005563C7 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x4u));  // 005563CB mov byte ptr [esp+0x2C], 0x04
    CallAt(c, 0x0011D640, 0x005563D5);  // 005563D0 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 005563D5 mov ecx, [esp+0x20]
    c.eax = 0u;  // 005563D9 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 005563DD setnle al
    if (c.eax == c.ebp) goto loc_005564E0;  // 005563E2 jz 0x005564E0
    c.edi = 0u;  // 005563E8 xor edi, edi
    c.esi = 0x1u;  // 005563EA mov esi, 0x01
loc_005563F0:
    c.ebp = c.esi - 0x1u;  // 005563F0 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 005563F5 jnb 0x005563FF
        c.eax = R32(c.esp + 0x18u);  // 005563F7 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 005563FB add eax, edi
        goto loc_00556414;  // 005563FD jmp 0x00556414
    }
    c.ecx = c.esi + 0x3u;  // 005563FF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00556402 push ecx
    Push(c, c.esi);  // 00556403 push esi
    c.ecx = c.esp + 0x20u;  // 00556404 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0055640D);  // 00556408 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 0055640D mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 00556411 lea eax, [edi+edx*1]
loc_00556414:
    c.eax = R32(c.eax);  // 00556414 mov eax, [eax]
    Push(c, c.ecx);  // 00556416 push ecx
    c.ecx = c.esp;  // 00556417 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00556419 mov [esp+0x18], esp
    W32(c.ecx, c.eax);  // 0055641D mov [ecx], eax
    CallAt(c, 0x0019B940, 0x00556424);  // 0055641F call 0x0019B940
    c.eax = R32(c.esp + 0x24u);  // 00556424 mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 00556428 add esp, 0x04
    if (c.ebp < c.eax) {  // 0055642D jnb 0x00556437
        c.ecx = R32(c.esp + 0x18u);  // 0055642F mov ecx, [esp+0x18]
        c.ecx = c.ecx + c.edi;  // 00556433 add ecx, edi
        goto loc_0055644C;  // 00556435 jmp 0x0055644C
    }
    c.edx = c.esi + 0x3u;  // 00556437 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0055643A push edx
    Push(c, c.esi);  // 0055643B push esi
    c.ecx = c.esp + 0x20u;  // 0055643C lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00556445);  // 00556440 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 00556445 mov eax, [esp+0x18]
    c.ecx = c.edi + c.eax * 1;  // 00556449 lea ecx, [edi+eax*1]
loc_0055644C:
    c.edx = c.esp + 0x10u;  // 0055644C lea edx, [esp+0x10]
    Push(c, c.edx);  // 00556450 push edx
    CallAt(c, 0x00119E50, 0x00556456);  // 00556451 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x10u;  // 00556459 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0055645D setnz bl
    CallAt(c, 0x0011D640, 0x00556465);  // 00556460 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_005564C4;  // 00556467 jz 0x005564C4
    if (c.ebp < R32(c.esp + 0x20u)) {  // 0055646D jnb 0x00556477
        c.eax = R32(c.esp + 0x18u);  // 0055646F mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 00556473 add eax, edi
        goto loc_0055648C;  // 00556475 jmp 0x0055648C
    }
    c.ecx = c.esi + 0x3u;  // 00556477 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0055647A push ecx
    Push(c, c.esi);  // 0055647B push esi
    c.ecx = c.esp + 0x20u;  // 0055647C lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00556485);  // 00556480 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00556485 mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 00556489 lea eax, [edi+edx*1]
loc_0055648C:
    c.ebp = R32(c.eax);  // 0055648C mov ebp, [eax]
    Push(c, 0xCu);  // 0055648E push 0x0C
    CallAt(c, R32(0x922928u), 0x00556496);  // 00556490 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00556496 add esp, 0x04
    if (c.eax != 0) {  // 0055649B jz 0x005564AF
        W32(c.eax, 0x7F5BA0u);  // 0055649D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1B4E40u);  // 005564A3 mov dword ptr [eax+0x04], 0x1B4E40
        W32(c.eax + 0x8u, c.ebp);  // 005564AA mov [eax+0x08], ebp
        goto loc_005564B1;  // 005564AD jmp 0x005564B1
    }
    c.eax = 0u;  // 005564AF xor eax, eax
loc_005564B1:
    Push(c, 0x0u);  // 005564B1 push 0x00
    Push(c, c.eax);  // 005564B3 push eax
    Push(c, c.ebp);  // 005564B4 push ebp
    Push(c, 0x0u);  // 005564B5 push 0x00
    Push(c, 0x0u);  // 005564B7 push 0x00
    Push(c, 0x0u);  // 005564B9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005564C1);  // 005564BB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005564C1 add esp, 0x18
loc_005564C4:
    c.ecx = R32(c.esp + 0x20u);  // 005564C4 mov ecx, [esp+0x20]
    c.esi = c.esi + 1u;  // 005564C8 inc esi
    c.edx = 0u;  // 005564C9 xor edx, edx
    c.eax = c.esi - 0x1u;  // 005564CB lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005564CE add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 005564D3 setl dl
    c.eax = c.edx;  // 005564D6 mov eax, edx
    if (c.eax != 0) goto loc_005563F0;  // 005564DA jnz 0x005563F0
loc_005564E0:
    c.eax = R32(0x921E04u);  // 005564E0 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 005564E7 jz 0x005564EE
        c.eax = c.eax + 0x4u;  // 005564E9 add eax, 0x04
        goto loc_005564F0;  // 005564EC jmp 0x005564F0
    }
    c.eax = 0u;  // 005564EE xor eax, eax
loc_005564F0:
    c.esi = R32(c.eax);  // 005564F0 mov esi, [eax]
    Push(c, 0xCu);  // 005564F2 push 0x0C
    CallAt(c, R32(0x922928u), 0x005564FA);  // 005564F4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005564FA add esp, 0x04
    if (c.eax != 0) {  // 005564FF jz 0x00556513
        W32(c.eax, 0x7F5BA0u);  // 00556501 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x54A6F0u);  // 00556507 mov dword ptr [eax+0x04], 0x54A6F0
        W32(c.eax + 0x8u, c.esi);  // 0055650E mov [eax+0x08], esi
        goto loc_00556515;  // 00556511 jmp 0x00556515
    }
    c.eax = 0u;  // 00556513 xor eax, eax
loc_00556515:
    Push(c, 0x0u);  // 00556515 push 0x00
    Push(c, c.eax);  // 00556517 push eax
    Push(c, c.esi);  // 00556518 push esi
    Push(c, 0x0u);  // 00556519 push 0x00
    Push(c, 0x0u);  // 0055651B push 0x00
    Push(c, 0x0u);  // 0055651D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00556525);  // 0055651F call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00556525 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0055652A add esp, 0x18
    if (c.eax != 0) {  // 0055652F jz 0x00556536
        c.ecx = c.eax + 0x4u;  // 00556531 lea ecx, [eax+0x04]
        goto loc_00556538;  // 00556534 jmp 0x00556538
    }
    c.ecx = 0u;  // 00556536 xor ecx, ecx
loc_00556538:
    Push(c, 0x803F44u);  // 00556538 push 0x803F44
    Push(c, c.ecx);  // 0055653D push ecx
    c.ecx = R32(c.ecx);  // 0055653E mov ecx, [ecx]
    c.eax = c.esp;  // 00556540 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00556542 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00556546 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0055654D);  // 00556548 call 0x0011E750
    c.eax = R32(0x921E04u);  // 0055654D mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00556552 add esp, 0x08
    if (c.eax != 0) {  // 00556557 jz 0x0055655E
        c.ecx = c.eax + 0x4u;  // 00556559 lea ecx, [eax+0x04]
        goto loc_00556560;  // 0055655C jmp 0x00556560
    }
    c.ecx = 0u;  // 0055655E xor ecx, ecx
loc_00556560:
    c.xmm[0] = X86Xmm{};  // 00556560 xorps xmm0, xmm0
    c.esi = R32(c.ecx);  // 00556563 mov esi, [ecx]
    Push(c, 0x18u);  // 00556565 push 0x18
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00556567 movss [esp+0x14], xmm0
    c.edi = c.eax + 0x8C0u;  // 0055656D lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x00556579);  // 00556573 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00556579 add esp, 0x04
    if (c.eax != 0) {  // 0055657E jz 0x005565A5
        c.ecx = R32(c.esp + 0x10u);  // 00556580 mov ecx, [esp+0x10]
        W32(c.eax, 0x8023D4u);  // 00556584 mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 0055658A mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 00556591 mov [eax+0x08], esi
        c.edx = R32(c.edi);  // 00556594 mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 00556596 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, 0xAu);  // 00556599 mov dword ptr [eax+0x10], 0x0A
        W32(c.eax + 0x14u, c.ecx);  // 005565A0 mov [eax+0x14], ecx
        goto loc_005565A7;  // 005565A3 jmp 0x005565A7
    }
    c.eax = 0u;  // 005565A5 xor eax, eax
loc_005565A7:
    Push(c, 0x0u);  // 005565A7 push 0x00
    Push(c, c.eax);  // 005565A9 push eax
    Push(c, c.esi);  // 005565AA push esi
    Push(c, 0x0u);  // 005565AB push 0x00
    Push(c, 0x0u);  // 005565AD push 0x00
    Push(c, 0x0u);  // 005565AF push 0x00
    CallAt(c, R32(0x92216Cu), 0x005565B7);  // 005565B1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005565B7 add esp, 0x18
    Push(c, 0x8045E0u);  // 005565BA push 0x8045E0
    c.ecx = c.esp + 0x14u;  // 005565BF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005565C8);  // 005565C3 call 0x0011EB50
    Push(c, 0x0u);  // 005565C8 push 0x00
    Push(c, 0x0u);  // 005565CA push 0x00
    Push(c, 0x0u);  // 005565CC push 0x00
    c.edx = c.esp + 0x1Cu;  // 005565CE lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005565D2 push 0xD786B4C
    Push(c, c.edx);  // 005565D7 push edx
    W8(c.esp + 0x40u, uint8_t(0x6u));  // 005565D8 mov byte ptr [esp+0x40], 0x06
    CallAt(c, R32(0x9221C4u), 0x005565E3);  // 005565DD call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005565E3 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005565E6 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005565EA mov esi, eax
    W8(c.esp + 0x2Cu, uint8_t(0x4u));  // 005565EC mov byte ptr [esp+0x2C], 0x04
    CallAt(c, 0x0011D640, 0x005565F6);  // 005565F1 call 0x0011D640
    Push(c, c.ecx);  // 005565F6 push ecx
    c.eax = c.esp;  // 005565F7 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005565F9 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 005565FD mov [eax], esi
    CallAt(c, 0x0019B940, 0x00556604);  // 005565FF call 0x0019B940
    c.esp = c.esp + 0x4u;  // 00556604 add esp, 0x04
    c.eax = 0xE2A210CFu;  // 00556607 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0055660C push eax
    Push(c, c.ecx);  // 0055660D push ecx
    c.eax = c.esp;  // 0055660E mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00556610 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00556614 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0055661B);  // 00556616 call 0x0011E570
    c.eax = R32(0x921E04u);  // 0055661B mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00556620 add esp, 0x08
    if (c.eax != 0) {  // 00556625 jz 0x0055662C
        c.eax = c.eax + 0x4u;  // 00556627 add eax, 0x04
        goto loc_0055662E;  // 0055662A jmp 0x0055662E
    }
    c.eax = 0u;  // 0055662C xor eax, eax
loc_0055662E:
    c.eax = R32(c.eax);  // 0055662E mov eax, [eax]
    Push(c, 0x1D76E920u);  // 00556630 push 0x1D76E920
    Push(c, c.eax);  // 00556635 push eax
    CallAt(c, R32(0x9221A4u), 0x0055663C);  // 00556636 call [0x009221A4]
    c.eax = R32(0x921E04u);  // 0055663C mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00556641 add esp, 0x08
    if (c.eax != 0) {  // 00556646 jz 0x0055664D
        c.eax = c.eax + 0x4u;  // 00556648 add eax, 0x04
        goto loc_0055664F;  // 0055664B jmp 0x0055664F
    }
    c.eax = 0u;  // 0055664D xor eax, eax
loc_0055664F:
    c.esi = R32(c.eax);  // 0055664F mov esi, [eax]
    Push(c, 0xCu);  // 00556651 push 0x0C
    CallAt(c, R32(0x922928u), 0x00556659);  // 00556653 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00556659 add esp, 0x04
    if (c.eax != 0) {  // 0055665E jz 0x00556672
        W32(c.eax, 0x7F5BA0u);  // 00556660 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x555E60u);  // 00556666 mov dword ptr [eax+0x04], 0x555E60
        W32(c.eax + 0x8u, c.esi);  // 0055666D mov [eax+0x08], esi
        goto loc_00556674;  // 00556670 jmp 0x00556674
    }
    c.eax = 0u;  // 00556672 xor eax, eax
loc_00556674:
    Push(c, 0x0u);  // 00556674 push 0x00
    Push(c, c.eax);  // 00556676 push eax
    Push(c, c.esi);  // 00556677 push esi
    Push(c, 0x0u);  // 00556678 push 0x00
    Push(c, 0x0u);  // 0055667A push 0x00
    Push(c, 0x0u);  // 0055667C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00556684);  // 0055667E call [0x0092216C]
    c.eax = R32(c.esp + 0x30u);  // 00556684 mov eax, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 00556688 add esp, 0x18
    ua = c.eax;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0055668D mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != 0) {  // 00556695 jz 0x005566A0
        Push(c, c.eax);  // 00556697 push eax
        CallAt(c, 0x002F5E10, 0x0055669D);  // 00556698 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0055669D add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 005566A0 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 005566A4 pop edi
    c.esi = Pop(c);  // 005566A5 pop esi
    c.ebp = Pop(c);  // 005566A6 pop ebp
    W32(c.fs_base, c.ecx);  // 005566A7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005566AE pop ebx
    c.esp = c.esp + 0x20u;  // 005566AF add esp, 0x20
    return Ret(c);  // 005566B2 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0053F700) { decomp::BroLvl_kasserine_Ev02Buddies(ctx); }
DECOMP_FUNC(00543EA0) { decomp::BroLvl_kasserine_Ev06TankGauntlet(ctx); }
DECOMP_FUNC(00545720) { decomp::BroLvl_kasserine_Ev07PlayerClimbIntoHalftrack(ctx); }
DECOMP_FUNC(005478F8) { decomp::BroLvl_kassrine_ScrIface_Jump9E8_ScriptKeyTable_Find_bldg_exp_a(ctx); }
DECOMP_FUNC(0054ACB0) { decomp::BroLvl_kassrine_ScrIface_Alloc_CreateThread_targetname(ctx); }
DECOMP_FUNC(00555EA0) { decomp::BroLvl_kasserine_Ev06RunningAway(ctx); }
