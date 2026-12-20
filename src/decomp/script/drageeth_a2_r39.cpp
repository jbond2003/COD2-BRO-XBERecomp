// script / DRAGEETH mission section, agent 2 round 39: drageeth level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_dragons_teeth_ShermanFire_2 (00790810): calls Scr_Wait, the script interface's GScr_GetTagOrigin ("tag_flash"), the script interface's GScr_GetTagAngles ("tag_flash"), the script interface's GScr_Spawn ("script_origin") (2 times), the script interface's ScrEnt_SetOrigin, the script interface's ScrEnt_SetAngles, the script interface's GScr_PlaySound, Scr_Wait, the script interface's GScr_PlaySound ("artillery_snow"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake; in an SEH frame, its script strings released
void BroLvl_dragons_teeth_ShermanFire_2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00790810 push 0xFFFFFFFF
    Push(c, 0x369CC7u);  // 00790812 push 0x369CC7
    c.eax = R32(c.fs_base);  // 00790817 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079081D push eax
    W32(c.fs_base, c.esp);  // 0079081E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 00790825 sub esp, 0x40
    Push(c, c.ebx);  // 00790828 push ebx
    Push(c, c.esi);  // 00790829 push esi
    Push(c, c.edi);  // 0079082A push edi
    Push(c, 0x40A00000u);  // 0079082B push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00790835);  // 00790830 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00790835 add esp, 0x04
    Push(c, 0x8389C0u);  // 00790838 push 0x8389C0
    c.ecx = c.esp + 0x10u;  // 0079083D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00790846);  // 00790841 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 00790846 mov eax, [0x009220D8]
    LoadSS(c, 0, R32(0x922EB8u));  // 0079084B movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.eax + 0x8F8u);  // 00790853 mov eax, [eax+0x8F8]
    c.ecx = c.esp + 0xCu;  // 00790859 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0079085D push ecx
    c.edx = c.esp + 0x14u;  // 0079085E lea edx, [esp+0x14]
    Push(c, c.edx);  // 00790862 push edx
    Push(c, c.eax);  // 00790863 push eax
    W32(c.esp + 0x60u, 0x0u);  // 00790864 mov dword ptr [esp+0x60], 0x00
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0079086C movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00790872 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00790878 movss [esp+0x24], xmm0
    CallAt(c, R32(0x92261Cu), 0x00790884);  // 0079087E call [0x0092261C]
    c.ecx = R32(c.esp + 0x20u);  // 00790884 mov ecx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 00790888 mov eax, [esp+0x1C]
    c.edx = R32(c.esp + 0x24u);  // 0079088C mov edx, [esp+0x24]
    W32(c.esp + 0x2Cu, c.ecx);  // 00790890 mov [esp+0x2C], ecx
    c.edi = c.edi | 0xFFFFFFFFu;  // 00790894 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 00790897 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0079089A lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.eax);  // 0079089E mov [esp+0x1C], eax
    W32(c.esp + 0x24u, c.edx);  // 007908A2 mov [esp+0x24], edx
    W32(c.esp + 0x54u, c.edi);  // 007908A6 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x007908AF);  // 007908AA call 0x0011D640
    Push(c, 0x8389C0u);  // 007908AF push 0x8389C0
    c.ecx = c.esp + 0x10u;  // 007908B4 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007908BD);  // 007908B8 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 007908BD mov eax, [0x009220D8]
    LoadSS(c, 0, R32(0x922EB8u));  // 007908C2 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.eax + 0x8F8u);  // 007908CA mov eax, [eax+0x8F8]
    c.ecx = c.esp + 0xCu;  // 007908D0 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 007908D4 push ecx
    c.edx = c.esp + 0x14u;  // 007908D5 lea edx, [esp+0x14]
    Push(c, c.edx);  // 007908D9 push edx
    Push(c, c.eax);  // 007908DA push eax
    W32(c.esp + 0x60u, 0x1u);  // 007908DB mov dword ptr [esp+0x60], 0x01
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 007908E3 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 007908E9 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 007908EF movss [esp+0x24], xmm0
    CallAt(c, R32(0x922620u), 0x007908FB);  // 007908F5 call [0x00922620]
    c.esp = c.esp + 0xCu;  // 007908FB add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 007908FE lea ecx, [esp+0x0C]
    W32(c.esp + 0x54u, c.edi);  // 00790902 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x0079090B);  // 00790906 call 0x0011D640
    Push(c, 0x83AB88u);  // 0079090B push 0x83AB88
    c.ecx = c.esp + 0x10u;  // 00790910 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00790919);  // 00790914 call 0x0011EB50
    Push(c, 0x0u);  // 00790919 push 0x00
    c.eax = c.esp + 0x20u;  // 0079091B lea eax, [esp+0x20]
    Push(c, c.eax);  // 0079091F push eax
    c.ecx = c.esp + 0x14u;  // 00790920 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00790924 push ecx
    W32(c.esp + 0x60u, 0x2u);  // 00790925 mov dword ptr [esp+0x60], 0x02
    CallAt(c, R32(0x9222F0u), 0x00790933);  // 0079092D call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00790933 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00790936 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0079093A mov esi, eax
    W32(c.esp + 0x54u, c.edi);  // 0079093C mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00790945);  // 00790940 call 0x0011D640
    Push(c, 0x83AB88u);  // 00790945 push 0x83AB88
    c.ecx = c.esp + 0x10u;  // 0079094A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00790953);  // 0079094E call 0x0011EB50
    LoadSS(c, 0, R32(0x8222D8u));  // 00790953 movss xmm0, dword ptr [0x008222D8]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0079095B movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x8222D4u));  // 00790961 movss xmm0, dword ptr [0x008222D4]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00790969 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x8222C8u));  // 0079096F movss xmm0, dword ptr [0x008222C8]
    W32(c.esp + 0x54u, 0x3u);  // 00790977 mov dword ptr [esp+0x54], 0x03
    Push(c, 0x0u);  // 0079097F push 0x00
    c.edx = c.esp + 0x2Cu;  // 00790981 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00790985 push edx
    c.eax = c.esp + 0x14u;  // 00790986 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0079098A push eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0079098B movss [esp+0x3C], xmm0
    CallAt(c, R32(0x9222F0u), 0x00790997);  // 00790991 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00790997 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0079099A lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 0079099E mov ebx, eax
    W32(c.esp + 0x54u, c.edi);  // 007909A0 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x007909A9);  // 007909A4 call 0x0011D640
    c.edx = R32(c.esp + 0x1Cu);  // 007909A9 mov edx, [esp+0x1C]
    c.eax = R32(c.esp + 0x20u);  // 007909AD mov eax, [esp+0x20]
    c.esp = c.esp - 0xCu;  // 007909B1 sub esp, 0x0C
    c.ecx = c.esp;  // 007909B4 mov ecx, esp
    W32(c.ecx, c.edx);  // 007909B6 mov [ecx], edx
    c.edx = R32(c.esp + 0x30u);  // 007909B8 mov edx, [esp+0x30]
    W32(c.ecx + 0x4u, c.eax);  // 007909BC mov [ecx+0x04], eax
    Push(c, c.esi);  // 007909BF push esi
    W32(c.ecx + 0x8u, c.edx);  // 007909C0 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x007909C9);  // 007909C3 call [0x00922B24]
    c.ecx = R32(c.esp + 0x20u);  // 007909C9 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 007909CD mov edx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 007909D1 add esp, 0x04
    c.eax = c.esp;  // 007909D4 mov eax, esp
    W32(c.eax, c.ecx);  // 007909D6 mov [eax], ecx
    c.ecx = R32(c.esp + 0x24u);  // 007909D8 mov ecx, [esp+0x24]
    W32(c.eax + 0x4u, c.edx);  // 007909DC mov [eax+0x04], edx
    Push(c, c.esi);  // 007909DF push esi
    W32(c.eax + 0x8u, c.ecx);  // 007909E0 mov [eax+0x08], ecx
    CallAt(c, R32(0x922BA4u), 0x007909E9);  // 007909E3 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 007909E9 add esp, 0x10
    Push(c, 0x820748u);  // 007909EC push 0x820748
    c.ecx = c.esp + 0x10u;  // 007909F1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007909FA);  // 007909F5 call 0x0011EB50
    Push(c, 0x0u);  // 007909FA push 0x00
    Push(c, 0x0u);  // 007909FC push 0x00
    Push(c, 0x0u);  // 007909FE push 0x00
    c.edx = c.esp + 0x18u;  // 00790A00 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00790A04 push edx
    Push(c, c.esi);  // 00790A05 push esi
    W32(c.esp + 0x68u, 0x4u);  // 00790A06 mov dword ptr [esp+0x68], 0x04
    CallAt(c, R32(0x9221DCu), 0x00790A14);  // 00790A0E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00790A14 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00790A17 lea ecx, [esp+0x0C]
    W32(c.esp + 0x54u, c.edi);  // 00790A1B mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00790A24);  // 00790A1F call 0x0011D640
    Push(c, 0x3F800000u);  // 00790A24 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00790A2E);  // 00790A29 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00790A2E add esp, 0x04
    Push(c, 0x821284u);  // 00790A31 push 0x821284
    c.ecx = c.esp + 0x10u;  // 00790A36 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00790A3F);  // 00790A3A call 0x0011EB50
    Push(c, 0x0u);  // 00790A3F push 0x00
    Push(c, 0x0u);  // 00790A41 push 0x00
    Push(c, 0x0u);  // 00790A43 push 0x00
    c.eax = c.esp + 0x18u;  // 00790A45 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00790A49 push eax
    Push(c, c.ebx);  // 00790A4A push ebx
    W32(c.esp + 0x68u, 0x5u);  // 00790A4B mov dword ptr [esp+0x68], 0x05
    CallAt(c, R32(0x9221DCu), 0x00790A59);  // 00790A53 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00790A59 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00790A5C lea ecx, [esp+0x0C]
    W32(c.esp + 0x54u, c.edi);  // 00790A60 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00790A69);  // 00790A64 call 0x0011D640
    c.ecx = R32(0x9220ECu);  // 00790A69 mov ecx, [0x009220EC]
    Push(c, c.ecx);  // 00790A6F push ecx
    c.edx = c.esp + 0x44u;  // 00790A70 lea edx, [esp+0x44]
    Push(c, c.edx);  // 00790A74 push edx
    CallAt(c, R32(0x922B20u), 0x00790A7B);  // 00790A75 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00790A7B mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 00790A7D mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00790A81 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 00790A84 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 00790A88 mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.eax);  // 00790A8B mov [esp+0x44], eax
    Push(c, 0x44BB8000u);  // 00790A8F push 0x44BB8000
    c.ecx = c.esp + 0x40u;  // 00790A94 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00790A98 push ecx
    Push(c, 0x40400000u);  // 00790A99 push 0x40400000
    Push(c, 0x3ECCCCCDu);  // 00790A9E push 0x3ECCCCCD
    CallAt(c, R32(0x922444u), 0x00790AA9);  // 00790AA3 call [0x00922444]
    c.ecx = R32(c.esp + 0x64u);  // 00790AA9 mov ecx, [esp+0x64]
    c.esp = c.esp + 0x18u;  // 00790AAD add esp, 0x18
    c.edi = Pop(c);  // 00790AB0 pop edi
    c.esi = Pop(c);  // 00790AB1 pop esi
    W32(c.fs_base, c.ecx);  // 00790AB2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00790AB9 pop ebx
    c.esp = c.esp + 0x4Cu;  // 00790ABA add esp, 0x4C
    return Ret(c);  // 00790ABD ret
}

// BroLvl_drageeth_DynArray_Resize_StartThread_ent_vec_vec_f_TROINA (00797C10): calls DynArray_Resize, Scr_StartThread_ent_vec_vec_f_TROINA, 0x794140, Scr_Free, DynArray_Resize, Scr_StartThread_ent_vec_vec_f_TROINA; in an SEH frame, its script strings released
void BroLvl_drageeth_DynArray_Resize_StartThread_ent_vec_vec_f_TROINA(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00797C10 push 0xFFFFFFFF
    Push(c, 0x36A4E6u);  // 00797C12 push 0x36A4E6
    c.eax = R32(c.fs_base);  // 00797C17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00797C1D push eax
    W32(c.fs_base, c.esp);  // 00797C1E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00797C25 push ecx
    Push(c, c.ebx);  // 00797C26 push ebx
    Push(c, c.esi);  // 00797C27 push esi
    Push(c, c.edi);  // 00797C28 push edi
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x3Cu)));  // 00797C29 mov al, byte ptr [esp+0x3C]
    ua = (c.eax & 0xFF); ub = uint32_t(R8(0x922ED0u));
    W32(c.esp + 0x18u, 0x0u);  // 00797C33 mov dword ptr [esp+0x18], 0x00
    if (ua != ub) goto loc_00797CE1;  // 00797C3B jnz 0x00797CE1
    c.eax = R32(c.esp + 0x44u);  // 00797C41 mov eax, [esp+0x44]
    c.esi = 0u;  // 00797C45 xor esi, esi
    ua = c.eax;
    W32(c.esp + 0x3Cu, c.esi);  // 00797C49 mov [esp+0x3C], esi
    if (ua != 0) goto loc_00797D68;  // 00797C4D jnz 0x00797D68
    c.ecx = R32(0x9220D8u);  // 00797C53 mov ecx, [0x009220D8]
    c.eax = R32(c.ecx + 0x904u);  // 00797C59 mov eax, [ecx+0x904]
    c.edx = 0u;  // 00797C5F xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00797C63 setnle dl
    c.eax = c.edx;  // 00797C66 mov eax, edx
    if (c.eax == 0) goto loc_00797CE1;  // 00797C6A jz 0x00797CE1
    c.esp = c.esp;  // 00797C6C lea esp, [esp]
loc_00797C70:
    c.eax = R32(c.ecx + 0x904u);  // 00797C70 mov eax, [ecx+0x904]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x8FCu;  // 00797C78 lea edi, [ecx+0x8FC]
    if (ua >= ub) {  // 00797C7E jb 0x00797C8F
        c.ecx = c.esi + 0x4u;  // 00797C80 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00797C83 push ecx
        c.edx = c.esi + 0x1u;  // 00797C84 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00797C87 push edx
        c.ecx = c.edi;  // 00797C88 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00797C8F);  // 00797C8A call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00797C8F mov eax, [edi]
    c.ecx = c.eax + c.esi * 4;  // 00797C91 lea ecx, [eax+esi*4]
    c.edx = c.esp + 0x3Cu;  // 00797C94 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00797C98 push edx
    c.eax = c.esp + 0x34u;  // 00797C99 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00797C9D push eax
    c.edx = c.esp + 0x2Cu;  // 00797C9E lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00797CA2 push edx
    Push(c, c.ecx);  // 00797CA3 push ecx
    c.ecx = R32(c.ecx);  // 00797CA4 mov ecx, [ecx]
    c.eax = c.esp;  // 00797CA6 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00797CA8 mov [esp+0x1C], esp
    Push(c, 0x794140u);  // 00797CAC push 0x794140
    Push(c, 0x0u);  // 00797CB1 push 0x00
    Push(c, 0x0u);  // 00797CB3 push 0x00
    Push(c, 0x0u);  // 00797CB5 push 0x00
    Push(c, 0x0u);  // 00797CB7 push 0x00
    W32(c.eax, c.ecx);  // 00797CB9 mov [eax], ecx
    CallAt(c, 0x00690B90, 0x00797CC0);  // 00797CBB call 0x00690B90
    c.ecx = R32(0x9220D8u);  // 00797CC0 mov ecx, [0x009220D8]
    c.eax = R32(c.ecx + 0x904u);  // 00797CC6 mov eax, [ecx+0x904]
    c.esp = c.esp + 0x24u;  // 00797CCC add esp, 0x24
    c.esi = c.esi + 1u;  // 00797CCF inc esi
    c.edx = 0u;  // 00797CD0 xor edx, edx
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 00797CD4 setl dl
    W32(c.esp + 0x3Cu, c.esi);  // 00797CD7 mov [esp+0x3C], esi
    c.eax = c.edx;  // 00797CDB mov eax, edx
    if (c.eax != 0) goto loc_00797C70;  // 00797CDF jnz 0x00797C70
loc_00797CE1:
    c.ebx = R32(c.esp + 0x40u);  // 00797CE1 mov ebx, [esp+0x40]
loc_00797CE5:
    c.edx = R32(c.esp + 0x34u);  // 00797CE5 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 00797CE9 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 00797CEA mov ecx, [esp+0x34]
    c.eax = c.esp;  // 00797CEE mov eax, esp
    W32(c.eax, 0x0u);  // 00797CF0 mov dword ptr [eax], 0x00
    W32(c.esp + 0x40u, c.esp);  // 00797CF6 mov [esp+0x40], esp
    c.esp = c.esp - 0xCu;  // 00797CFA sub esp, 0x0C
    c.eax = c.esp;  // 00797CFD mov eax, esp
    W32(c.eax, c.ecx);  // 00797CFF mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 00797D01 mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 00797D05 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 00797D08 mov [eax+0x08], ecx
    c.eax = R32(c.esp + 0x34u);  // 00797D0B mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 00797D0F mov ecx, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 00797D13 sub esp, 0x0C
    c.edx = c.esp;  // 00797D16 mov edx, esp
    W32(c.edx, c.eax);  // 00797D18 mov [edx], eax
    c.eax = R32(c.esp + 0x48u);  // 00797D1A mov eax, [esp+0x48]
    W32(c.edx + 0x4u, c.ecx);  // 00797D1E mov [edx+0x04], ecx
    Push(c, c.ecx);  // 00797D21 push ecx
    c.ecx = R32(0x9220D8u);  // 00797D22 mov ecx, [0x009220D8]
    W32(c.edx + 0x8u, c.eax);  // 00797D28 mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0x7F8u);  // 00797D2B mov edx, [ecx+0x7F8]
    c.eax = c.esp;  // 00797D31 mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 00797D33 mov [esp+0x5C], esp
    W32(c.eax, c.edx);  // 00797D37 mov [eax], edx
    CallAt(c, 0x00794140, 0x00797D3E);  // 00797D39 call 0x00794140
    c.esp = c.esp + 0x20u;  // 00797D3E add esp, 0x20
    ua = c.ebx;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00797D43 mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 00797D4B jz 0x00797D56
        Push(c, c.ebx);  // 00797D4D push ebx
        CallAt(c, 0x002F5E10, 0x00797D53);  // 00797D4E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00797D53 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 00797D56 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 00797D5A pop edi
    c.esi = Pop(c);  // 00797D5B pop esi
    W32(c.fs_base, c.ecx);  // 00797D5C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00797D63 pop ebx
    c.esp = c.esp + 0x10u;  // 00797D64 add esp, 0x10
    return Ret(c);  // 00797D67 ret
loc_00797D68:
    c.edi = R32(c.esp + 0x48u);  // 00797D68 mov edi, [esp+0x48]
    c.eax = 0u;  // 00797D6C xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 00797D70 setnle al
    if (c.eax == 0) goto loc_00797CE1;  // 00797D75 jz 0x00797CE1
    c.ebx = R32(c.esp + 0x40u);  // 00797D7B mov ebx, [esp+0x40]
loc_00797D80:
    if (c.esi >= c.edi) {  // 00797D82 jb 0x00797D9D
        c.eax = c.esi + 0x4u;  // 00797D84 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00797D87 push eax
        c.ecx = c.esi + 0x1u;  // 00797D88 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00797D8B push ecx
        c.ecx = c.esp + 0x48u;  // 00797D8C lea ecx, [esp+0x48]
        CallAt(c, 0x00015A90, 0x00797D95);  // 00797D90 call 0x00015A90
        c.ebx = R32(c.esp + 0x40u);  // 00797D95 mov ebx, [esp+0x40]
        c.edi = R32(c.esp + 0x48u);  // 00797D99 mov edi, [esp+0x48]
    }
    c.edx = c.esp + 0x3Cu;  // 00797D9D lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00797DA1 push edx
    c.edx = R32(c.ebx + c.esi * 4);  // 00797DA2 mov edx, [ebx+esi*4]
    c.eax = c.esp + 0x34u;  // 00797DA5 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00797DA9 push eax
    c.ecx = c.esp + 0x2Cu;  // 00797DAA lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00797DAE push ecx
    Push(c, c.ecx);  // 00797DAF push ecx
    c.eax = c.esp;  // 00797DB0 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00797DB2 mov [esp+0x1C], esp
    Push(c, 0x794140u);  // 00797DB6 push 0x794140
    Push(c, 0x0u);  // 00797DBB push 0x00
    Push(c, 0x0u);  // 00797DBD push 0x00
    Push(c, 0x0u);  // 00797DBF push 0x00
    Push(c, 0x0u);  // 00797DC1 push 0x00
    W32(c.eax, c.edx);  // 00797DC3 mov [eax], edx
    CallAt(c, 0x00690B90, 0x00797DCA);  // 00797DC5 call 0x00690B90
    c.esp = c.esp + 0x24u;  // 00797DCA add esp, 0x24
    c.esi = c.esi + 1u;  // 00797DCD inc esi
    c.eax = 0u;  // 00797DCE xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 00797DD2 setl al
    W32(c.esp + 0x3Cu, c.esi);  // 00797DD5 mov [esp+0x3C], esi
    if (c.eax != 0) goto loc_00797D80;  // 00797DDB jnz 0x00797D80
    goto loc_00797CE5;  // 00797DDD jmp 0x00797CE5
}

// BroLvl_dragons_teeth_BunkerBust (00798530): calls BroLvl_drageeth_GetEntArrayFirst ("bunkerexploder"), Scr_WaitTill, the script interface's GScr_PlaySound ("bunker_bust"), Mission_StartThread13D650, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, 0x7980C0 ("ev16_enemies"), Scr_HashName ("objective_16_complete"), the script interface's Scr_QueueNotify (notify hash 0xFFFFFFFF); in an SEH frame, its script strings released
void BroLvl_dragons_teeth_BunkerBust(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00798530 push 0xFFFFFFFF
    Push(c, 0x36A5D3u);  // 00798532 push 0x36A5D3
    c.eax = R32(c.fs_base);  // 00798537 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079853D push eax
    W32(c.fs_base, c.esp);  // 0079853E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00798545 sub esp, 0x0C
    Push(c, c.esi);  // 00798548 push esi
    Push(c, c.ecx);  // 00798549 push ecx
    c.ecx = c.esp;  // 0079854A mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079854C mov [esp+0x08], esp
    Push(c, 0x82280Cu);  // 00798550 push 0x82280C
    CallAt(c, 0x0011EB50, 0x0079855A);  // 00798555 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0079855A lea eax, [esp+0x08]
    Push(c, c.eax);  // 0079855E push eax
    CallAt(c, 0x007942F0, 0x00798564);  // 0079855F call 0x007942F0
    c.esp = c.esp + 0x8u;  // 00798564 add esp, 0x08
    c.eax = 0xE2A210CFu;  // 00798567 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0079856C push eax
    Push(c, c.ecx);  // 0079856D push ecx
    c.ecx = R32(c.esp + 0xCu);  // 0079856E mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 00798572 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00798574 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00798578 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0079857F);  // 0079857A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0079857F add esp, 0x08
    Push(c, 0x810FB8u);  // 00798582 push 0x810FB8
    c.ecx = c.esp + 0x8u;  // 00798587 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00798590);  // 0079858B call 0x0011EB50
    c.eax = R32(0x9220ECu);  // 00798590 mov eax, [0x009220EC]
    Push(c, 0x0u);  // 00798595 push 0x00
    Push(c, 0x0u);  // 00798597 push 0x00
    Push(c, 0x0u);  // 00798599 push 0x00
    c.edx = c.esp + 0x10u;  // 0079859B lea edx, [esp+0x10]
    Push(c, c.edx);  // 0079859F push edx
    Push(c, c.eax);  // 007985A0 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 007985A1 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221DCu), 0x007985AF);  // 007985A9 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007985AF add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 007985B2 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 007985B6 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007985C3);  // 007985BE call 0x0011D640
    Push(c, c.ecx);  // 007985C3 push ecx
    c.ecx = c.esp;  // 007985C4 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 007985C6 mov [esp+0x0C], esp
    Push(c, 0x922E90u);  // 007985CA push 0x922E90
    CallAt(c, 0x0011D5E0, 0x007985D4);  // 007985CF call 0x0011D5E0
    Push(c, c.ecx);  // 007985D4 push ecx
    c.eax = c.esp;  // 007985D5 mov eax, esp
    W32(c.eax, 0x0u);  // 007985D7 mov dword ptr [eax], 0x00
    W32(c.esp + 0x10u, c.esp);  // 007985DD mov [esp+0x10], esp
    Push(c, c.ecx);  // 007985E1 push ecx
    c.eax = c.esp;  // 007985E2 mov eax, esp
    W32(c.eax, 0x0u);  // 007985E4 mov dword ptr [eax], 0x00
    W32(c.esp + 0x14u, c.esp);  // 007985EA mov [esp+0x14], esp
    Push(c, c.ecx);  // 007985EE push ecx
    c.eax = c.esp;  // 007985EF mov eax, esp
    W32(c.eax, 0x1u);  // 007985F1 mov dword ptr [eax], 0x01
    W32(c.esp + 0x18u, c.esp);  // 007985F7 mov [esp+0x18], esp
    Push(c, c.ecx);  // 007985FB push ecx
    c.eax = c.esp;  // 007985FC mov eax, esp
    W32(c.eax, 0x1u);  // 007985FE mov dword ptr [eax], 0x01
    W32(c.esp + 0x1Cu, c.esp);  // 00798604 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 00798608 push ecx
    c.eax = c.esp;  // 00798609 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0079860B mov [esp+0x20], esp
    Push(c, c.ecx);  // 0079860F push ecx
    W32(c.eax, 0x5u);  // 00798610 mov dword ptr [eax], 0x05
    c.ecx = R32(0x9220ECu);  // 00798616 mov ecx, [0x009220EC]
    c.eax = c.esp;  // 0079861C mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0079861E mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00798622 mov [eax], ecx
    CallAt(c, 0x00145000, 0x00798629);  // 00798624 call 0x00145000
    c.eax = R32(0x9220D8u);  // 00798629 mov eax, [0x009220D8]
    c.esp = c.esp + 0x1Cu;  // 0079862E add esp, 0x1C
    if (c.eax != 0) {  // 00798633 jz 0x0079863A
        c.eax = c.eax + 0x4u;  // 00798635 add eax, 0x04
        goto loc_0079863C;  // 00798638 jmp 0x0079863C
    }
    c.eax = 0u;  // 0079863A xor eax, eax
loc_0079863C:
    c.esi = R32(c.eax);  // 0079863C mov esi, [eax]
    Push(c, 0xCu);  // 0079863E push 0x0C
    CallAt(c, R32(0x922928u), 0x00798646);  // 00798640 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00798646 add esp, 0x04
    if (c.eax != 0) {  // 0079864B jz 0x0079865F
        W32(c.eax, 0x7F5BA0u);  // 0079864D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x795580u);  // 00798653 mov dword ptr [eax+0x04], 0x795580
        W32(c.eax + 0x8u, c.esi);  // 0079865A mov [eax+0x08], esi
        goto loc_00798661;  // 0079865D jmp 0x00798661
    }
    c.eax = 0u;  // 0079865F xor eax, eax
loc_00798661:
    Push(c, 0x0u);  // 00798661 push 0x00
    Push(c, c.eax);  // 00798663 push eax
    Push(c, c.esi);  // 00798664 push esi
    Push(c, 0x0u);  // 00798665 push 0x00
    Push(c, 0x0u);  // 00798667 push 0x00
    Push(c, 0x0u);  // 00798669 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00798671);  // 0079866B call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 00798671 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 00798676 add esp, 0x18
    if (c.eax != 0) {  // 0079867B jz 0x00798682
        c.esi = c.eax + 0x4u;  // 0079867D lea esi, [eax+0x04]
        goto loc_00798684;  // 00798680 jmp 0x00798684
    }
    c.esi = 0u;  // 00798682 xor esi, esi
loc_00798684:
    Push(c, c.ecx);  // 00798684 push ecx
    c.eax = c.esp;  // 00798685 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00798687 mov [esp+0x0C], esp
    W8(c.eax, uint8_t(0x0u));  // 0079868B mov byte ptr [eax], 0x00
    c.edx = R32(0x922EBCu);  // 0079868E mov edx, [0x00922EBC]
    Push(c, c.edx);  // 00798694 push edx
    Push(c, c.ecx);  // 00798695 push ecx
    c.ecx = c.esp;  // 00798696 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00798698 mov [esp+0x14], esp
    Push(c, 0x8225A4u);  // 0079869C push 0x8225A4
    CallAt(c, 0x0011EB50, 0x007986A6);  // 007986A1 call 0x0011EB50
    Push(c, c.ecx);  // 007986A6 push ecx
    c.ecx = c.esp;  // 007986A7 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007986A9 mov [esp+0x14], esp
    Push(c, 0x922E90u);  // 007986AD push 0x922E90
    W32(c.esp + 0x2Cu, 0x1u);  // 007986B2 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D5E0, 0x007986BF);  // 007986BA call 0x0011D5E0
    Push(c, c.ecx);  // 007986BF push ecx
    c.ecx = R32(c.esi);  // 007986C0 mov ecx, [esi]
    c.eax = c.esp;  // 007986C2 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007986C4 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 007986C8 mov [eax], ecx
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 007986CA mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x007980C0, 0x007986D7);  // 007986D2 call 0x007980C0
    c.eax = R32(0x9220D8u);  // 007986D7 mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 007986DC add esp, 0x14
    if (c.eax != 0) {  // 007986E1 jz 0x007986E8
        c.esi = c.eax + 0x4u;  // 007986E3 lea esi, [eax+0x04]
        goto loc_007986EA;  // 007986E6 jmp 0x007986EA
    }
    c.esi = 0u;  // 007986E8 xor esi, esi
loc_007986EA:
    c.edx = c.esp + 0xCu;  // 007986EA lea edx, [esp+0x0C]
    Push(c, 0x8227F4u);  // 007986EE push 0x8227F4
    Push(c, c.edx);  // 007986F3 push edx
    CallAt(c, 0x0011D890, 0x007986F9);  // 007986F4 call 0x0011D890
    c.eax = R32(c.eax);  // 007986F9 mov eax, [eax]
    c.ecx = R32(c.esi);  // 007986FB mov ecx, [esi]
    Push(c, c.eax);  // 007986FD push eax
    Push(c, c.ecx);  // 007986FE push ecx
    CallAt(c, R32(0x9221A4u), 0x00798705);  // 007986FF call [0x009221A4]
    c.ecx = R32(c.esp + 0x20u);  // 00798705 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x10u;  // 00798709 add esp, 0x10
    W32(c.fs_base, c.ecx);  // 0079870C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00798713 pop esi
    c.esp = c.esp + 0x18u;  // 00798714 add esp, 0x18
    return Ret(c);  // 00798717 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00790810) { decomp::BroLvl_dragons_teeth_ShermanFire_2(ctx); }
DECOMP_FUNC(00797C10) { decomp::BroLvl_drageeth_DynArray_Resize_StartThread_ent_vec_vec_f_TROINA(ctx); }
DECOMP_FUNC(00798530) { decomp::BroLvl_dragons_teeth_BunkerBust(ctx); }
