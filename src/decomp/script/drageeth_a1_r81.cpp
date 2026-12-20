// script / DRAGEETH mission section, agent 1 round 81: drageeth level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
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

// BroLvl_drageeth_teeth_Flak88Death_WaitLoop_796730 (00796730): the texts vehicle_explode, flak88_d1, fire_fuel_area_medium_a; calls ScriptString_FromText, ScriptString_Release, ScrHandle_GetString2C18, DynArray_Resize, ScriptString_EqualsString, Scr_Wait, Scr_Free; the script interface's 0x9221A4, 0x9221DC, 0x922B20, 0x922444, 0x922428, 0x922B90, 0x922558, 0x9223D4, 0x922210, 0x922548; a loop; an SEH frame
void BroLvl_drageeth_teeth_Flak88Death_WaitLoop_796730(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00796730 push 0xFFFFFFFF
    Push(c, 0x36A41Eu);  // 00796732 push 0x36A41E
    c.eax = R32(c.fs_base);  // 00796737 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079673D push eax
    W32(c.fs_base, c.esp);  // 0079673E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 00796745 sub esp, 0x30
    Push(c, c.ebp);  // 00796748 push ebp
    c.ebp = R32(c.esp + 0x44u);  // 00796749 mov ebp, [esp+0x44]
    Push(c, c.esi);  // 0079674D push esi
    Push(c, c.edi);  // 0079674E push edi
    Push(c, 0xA79D83C5u);  // 0079674F push 0xA79D83C5
    Push(c, c.ebp);  // 00796754 push ebp
    CallAt(c, R32(0x9221A4u), 0x0079675B);  // 00796755 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0079675B add esp, 0x08
    Push(c, 0x7F4E40u);  // 0079675E push 0x7F4E40
    c.ecx = c.esp + 0x10u;  // 00796763 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0079676C);  // 00796767 call 0x0011EB50
    c.edi = 0u;  // 0079676C xor edi, edi
    Push(c, c.edi);  // 0079676E push edi
    Push(c, c.edi);  // 0079676F push edi
    Push(c, c.edi);  // 00796770 push edi
    c.eax = c.esp + 0x18u;  // 00796771 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00796775 push eax
    Push(c, c.ebp);  // 00796776 push ebp
    W32(c.esp + 0x58u, c.edi);  // 00796777 mov [esp+0x58], edi
    CallAt(c, R32(0x9221DCu), 0x00796781);  // 0079677B call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00796781 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00796784 lea ecx, [esp+0x0C]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00796788 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00796795);  // 00796790 call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 00796795 lea ecx, [esp+0x30]
    Push(c, c.ebp);  // 00796799 push ebp
    Push(c, c.ecx);  // 0079679A push ecx
    CallAt(c, R32(0x922B20u), 0x007967A1);  // 0079679B call [0x00922B20]
    c.edx = R32(c.eax);  // 007967A1 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 007967A3 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 007967A7 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 007967AA mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 007967AE mov edx, [eax+0x08]
    Push(c, 0x44BB8000u);  // 007967B1 push 0x44BB8000
    c.eax = c.esp + 0x30u;  // 007967B6 lea eax, [esp+0x30]
    Push(c, c.eax);  // 007967BA push eax
    Push(c, 0x40400000u);  // 007967BB push 0x40400000
    Push(c, 0x3ECCCCCDu);  // 007967C0 push 0x3ECCCCCD
    W32(c.esp + 0x44u, c.edx);  // 007967C5 mov [esp+0x44], edx
    CallAt(c, R32(0x922444u), 0x007967CF);  // 007967C9 call [0x00922444]
    c.ecx = c.esp + 0x48u;  // 007967CF lea ecx, [esp+0x48]
    Push(c, c.ebp);  // 007967D3 push ebp
    Push(c, c.ecx);  // 007967D4 push ecx
    CallAt(c, R32(0x922B20u), 0x007967DB);  // 007967D5 call [0x00922B20]
    c.edx = R32(c.eax);  // 007967DB mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 007967DD mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 007967E1 mov ecx, [eax+0x04]
    Push(c, 0x3F800000u);  // 007967E4 push 0x3F800000
    W32(c.esp + 0x4Cu, c.ecx);  // 007967E9 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 007967ED mov edx, [eax+0x08]
    Push(c, 0x43FA8000u);  // 007967F0 push 0x43FA8000
    c.eax = c.esp + 0x4Cu;  // 007967F5 lea eax, [esp+0x4C]
    Push(c, 0x43FA0000u);  // 007967F9 push 0x43FA0000
    Push(c, c.eax);  // 007967FE push eax
    W32(c.esp + 0x5Cu, c.edx);  // 007967FF mov [esp+0x5C], edx
    CallAt(c, R32(0x922428u), 0x00796809);  // 00796803 call [0x00922428]
    LoadSS(c, 0, R32(0x922EB8u));  // 00796809 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ebp);  // 00796811 push ebp
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00796812 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00796818 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0079681E movss [esp+0x60], xmm0
    CallAt(c, R32(0x922B90u), 0x0079682A);  // 00796824 call [0x00922B90]
    c.ecx = c.eax + c.eax * 1;  // 0079682A lea ecx, [eax+eax*1]
    W32(c.esp + 0x40u, c.ecx);  // 0079682D mov [esp+0x40], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00796831 fild [esp+0x40]
    c.edx = c.esp + 0x58u;  // 00796835 lea edx, [esp+0x58]
    Push(c, c.edx);  // 00796839 push edx
    FstpF(c, c.esp + 0x44u);  // 0079683A fstp [esp+0x44]
    c.eax = R32(c.esp + 0x44u);  // 0079683E mov eax, [esp+0x44]
    Push(c, c.eax);  // 00796842 push eax
    Push(c, c.ebp);  // 00796843 push ebp
    CallAt(c, R32(0x922558u), 0x0079684A);  // 00796844 call [0x00922558]
    c.esp = c.esp + 0x40u;  // 0079684A add esp, 0x40
    W32(c.esp + 0x18u, c.edi);  // 0079684D mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 00796851 mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 00796855 mov [esp+0x20], edi
    c.esi = 0x1u;  // 00796859 mov esi, 0x01
    W32(c.esp + 0x44u, c.esi);  // 0079685E mov [esp+0x44], esi
    c.ecx = c.esp + 0x18u;  // 00796862 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00796866 push ecx
    CallAt(c, R32(0x9223D4u), 0x0079686D);  // 00796867 call [0x009223D4]
    c.esp = c.esp + 0x4u;  // 0079686D add esp, 0x04
    W32(c.esp + 0x30u, c.edi);  // 00796870 mov [esp+0x30], edi
    W32(c.esp + 0x34u, c.edi);  // 00796874 mov [esp+0x34], edi
    W32(c.esp + 0x38u, c.edi);  // 00796878 mov [esp+0x38], edi
    c.edx = R32(c.esp + 0x20u);  // 0079687C mov edx, [esp+0x20]
    c.eax = 0u;  // 00796880 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.edi)) ? 1u : 0u);  // 00796884 setnle al
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 00796887 mov byte ptr [esp+0x44], 0x02
    if (c.eax == c.edi) goto loc_007969FF;  // 0079688E jz 0x007969FF
    Push(c, c.ebx);  // 00796894 push ebx
loc_00796895:
    c.edx = c.esp + 0x10u;  // 00796895 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00796899 push edx
    c.ecx = c.esp + 0x54u;  // 0079689A lea ecx, [esp+0x54]
    CallAt(c, 0x0011A030, 0x007968A3);  // 0079689E call 0x0011A030
    c.ebx = c.eax;  // 007968A3 mov ebx, eax
    c.ecx = R32(c.esp + 0x24u);  // 007968A5 mov ecx, [esp+0x24]
    c.eax = c.esi - 0x1u;  // 007968A9 lea eax, [esi-0x01]
    ua = c.eax; ub = c.ecx;
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 007968AE mov byte ptr [esp+0x48], 0x03
    if (ua < ub) {  // 007968B3 jnb 0x007968BE
        c.eax = R32(c.esp + 0x1Cu);  // 007968B5 mov eax, [esp+0x1C]
        c.ecx = c.edi + c.eax * 1;  // 007968B9 lea ecx, [edi+eax*1]
        goto loc_007968D3;  // 007968BC jmp 0x007968D3
    }
    c.ecx = c.esi + 0x3u;  // 007968BE lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 007968C1 push ecx
    Push(c, c.esi);  // 007968C2 push esi
    c.ecx = c.esp + 0x24u;  // 007968C3 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x007968CC);  // 007968C7 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 007968CC mov edx, [esp+0x1C]
    c.ecx = c.edi + c.edx * 1;  // 007968D0 lea ecx, [edi+edx*1]
loc_007968D3:
    c.eax = c.esp + 0x14u;  // 007968D3 lea eax, [esp+0x14]
    Push(c, c.eax);  // 007968D7 push eax
    CallAt(c, 0x0011A030, 0x007968DD);  // 007968D8 call 0x0011A030
    Push(c, c.ebx);  // 007968DD push ebx
    Push(c, c.eax);  // 007968DE push eax
    W8(c.esp + 0x50u, uint8_t(0x4u));  // 007968DF mov byte ptr [esp+0x50], 0x04
    CallAt(c, 0x0011D820, 0x007968E9);  // 007968E4 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 007968E9 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 007968EC lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 007968F0 mov bl, al
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 007968F2 mov byte ptr [esp+0x48], 0x03
    CallAt(c, 0x0011D640, 0x007968FC);  // 007968F7 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 007968FC lea ecx, [esp+0x10]
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 00796900 mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011D640, 0x0079690A);  // 00796905 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_007969E2;  // 0079690C jz 0x007969E2
    c.eax = R32(c.esp + 0x24u);  // 00796912 mov eax, [esp+0x24]
    c.ebx = c.esi - 0x1u;  // 00796916 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 0079691B jnb 0x00796926
        c.ecx = R32(c.esp + 0x1Cu);  // 0079691D mov ecx, [esp+0x1C]
        c.eax = c.edi + c.ecx * 1;  // 00796921 lea eax, [edi+ecx*1]
        goto loc_0079693A;  // 00796924 jmp 0x0079693A
    }
    c.edx = c.esi + 0x3u;  // 00796926 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00796929 push edx
    Push(c, c.esi);  // 0079692A push esi
    c.ecx = c.esp + 0x24u;  // 0079692B lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00796934);  // 0079692F call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 00796934 mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi;  // 00796938 add eax, edi
loc_0079693A:
    c.eax = R32(c.eax);  // 0079693A mov eax, [eax]
    Push(c, c.eax);  // 0079693C push eax
    CallAt(c, R32(0x922210u), 0x00796943);  // 0079693D call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00796943 add esp, 0x04
    if (c.eax == 0) goto loc_007969E2;  // 00796948 jz 0x007969E2
    LoadSS(c, 0, R32(0x922EB8u));  // 0079694E movss xmm0, dword ptr [0x00922EB8]
    ua = c.ebx; ub = R32(c.esp + 0x24u);
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0079695A movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00796960 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00796966 movss [esp+0x30], xmm0
    if (ua < ub) {  // 0079696C jnb 0x00796977
        c.ecx = R32(c.esp + 0x1Cu);  // 0079696E mov ecx, [esp+0x1C]
        c.eax = c.edi + c.ecx * 1;  // 00796972 lea eax, [edi+ecx*1]
        goto loc_0079698B;  // 00796975 jmp 0x0079698B
    }
    c.edx = c.esi + 0x3u;  // 00796977 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0079697A push edx
    Push(c, c.esi);  // 0079697B push esi
    c.ecx = c.esp + 0x24u;  // 0079697C lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00796985);  // 00796980 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 00796985 mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi;  // 00796989 add eax, edi
loc_0079698B:
    c.ecx = R32(c.eax);  // 0079698B mov ecx, [eax]
    Push(c, c.ecx);  // 0079698D push ecx
    CallAt(c, R32(0x922B90u), 0x00796994);  // 0079698E call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 00796994 add eax, 0x64
    W32(c.esp + 0x1Cu, c.eax);  // 00796997 mov [esp+0x1C], eax
    c.eax = R32(c.esp + 0x28u);  // 0079699B mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 0079699F add esp, 0x04
    if (c.ebx < c.eax) {  // 007969A4 jnb 0x007969AF
        c.edx = R32(c.esp + 0x1Cu);  // 007969A6 mov edx, [esp+0x1C]
        c.eax = c.edi + c.edx * 1;  // 007969AA lea eax, [edi+edx*1]
        goto loc_007969C4;  // 007969AD jmp 0x007969C4
    }
    c.eax = c.esi + 0x3u;  // 007969AF lea eax, [esi+0x03]
    Push(c, c.eax);  // 007969B2 push eax
    Push(c, c.esi);  // 007969B3 push esi
    c.ecx = c.esp + 0x24u;  // 007969B4 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x007969BD);  // 007969B8 call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 007969BD mov ecx, [esp+0x1C]
    c.eax = c.edi + c.ecx * 1;  // 007969C1 lea eax, [edi+ecx*1]
loc_007969C4:
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 007969C4 fild [esp+0x18]
    c.eax = R32(c.eax);  // 007969C8 mov eax, [eax]
    c.edx = c.esp + 0x28u;  // 007969CA lea edx, [esp+0x28]
    Push(c, c.edx);  // 007969CE push edx
    FstpF(c, c.esp + 0x1Cu);  // 007969CF fstp [esp+0x1C]
    c.ecx = R32(c.esp + 0x1Cu);  // 007969D3 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007969D7 push ecx
    Push(c, c.eax);  // 007969D8 push eax
    CallAt(c, R32(0x922558u), 0x007969DF);  // 007969D9 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 007969DF add esp, 0x0C
loc_007969E2:
    c.ebx = R32(c.esp + 0x24u);  // 007969E2 mov ebx, [esp+0x24]
    c.esi = c.esi + 1u;  // 007969E6 inc esi
    c.eax = 0u;  // 007969E7 xor eax, eax
    c.edi = c.edi + 0x4u;  // 007969E9 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 007969EC lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ebx)) ? 1u : 0u);  // 007969F1 setl al
    if (c.eax != 0) goto loc_00796895;  // 007969F6 jnz 0x00796895
    c.edi = 0u;  // 007969FC xor edi, edi
    c.ebx = Pop(c);  // 007969FE pop ebx
loc_007969FF:
    Push(c, 0x3E800000u);  // 007969FF push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x00796A09);  // 00796A04 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00796A09 add esp, 0x04
    Push(c, 0x7FDE28u);  // 00796A0C push 0x7FDE28
    c.ecx = c.esp + 0x10u;  // 00796A11 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00796A1A);  // 00796A15 call 0x0011EB50
    Push(c, c.edi);  // 00796A1A push edi
    c.eax = c.esp + 0x10u;  // 00796A1B lea eax, [esp+0x10]
    Push(c, c.eax);  // 00796A1F push eax
    Push(c, c.ebp);  // 00796A20 push ebp
    W8(c.esp + 0x50u, uint8_t(0x5u));  // 00796A21 mov byte ptr [esp+0x50], 0x05
    CallAt(c, R32(0x922548u), 0x00796A2C);  // 00796A26 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00796A2C add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00796A2F lea ecx, [esp+0x0C]
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 00796A33 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x00796A3D);  // 00796A38 call 0x0011D640
    Push(c, 0x8222DCu);  // 00796A3D push 0x8222DC
    c.ecx = c.esp + 0x14u;  // 00796A42 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00796A4B);  // 00796A46 call 0x0011EB50
    Push(c, c.edi);  // 00796A4B push edi
    Push(c, c.edi);  // 00796A4C push edi
    Push(c, c.edi);  // 00796A4D push edi
    c.ecx = c.esp + 0x1Cu;  // 00796A4E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00796A52 push ecx
    Push(c, c.ebp);  // 00796A53 push ebp
    W8(c.esp + 0x58u, uint8_t(0x6u));  // 00796A54 mov byte ptr [esp+0x58], 0x06
    CallAt(c, R32(0x9221DCu), 0x00796A5F);  // 00796A59 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00796A5F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00796A62 lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 00796A66 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x00796A70);  // 00796A6B call 0x0011D640
    c.eax = R32(c.esp + 0x18u);  // 00796A70 mov eax, [esp+0x18]
    ua = c.eax; ub = c.edi;
    c.edi = Pop(c);  // 00796A76 pop edi
    c.esi = Pop(c);  // 00796A77 pop esi
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 00796A78 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    c.ebp = Pop(c);  // 00796A80 pop ebp
    if (ua != ub) {  // 00796A81 jz 0x00796A8C
        Push(c, c.eax);  // 00796A83 push eax
        CallAt(c, 0x002F5E10, 0x00796A89);  // 00796A84 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00796A89 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 00796A8C mov ecx, [esp+0x30]
    W32(c.fs_base, c.ecx);  // 00796A90 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x3Cu;  // 00796A97 add esp, 0x3C
    return Ret(c);  // 00796A9A ret
}

// BroLvl_drageeth_teeth_PillboxDoorsAndChains_2_RunOn_79B640 (0079B640): the texts pillbox1_doortrig, pillbox2_doortrig, FirstMortarLookat, e15_mortar_attack_stop, chk1, friendlychain0, friendlychain0b, friendlychain1, friendlychain2, friendlychain3, friendlychain3b, friendlychain4, friendlychain5, friendlychain_pillbox2, friendlychain6, friendlychain7, friendlychain8, friendlychain9, pillbox1_door, pillbox2_door, pillboxfence, BG_Drag_Hot_Action, dragons_teeth_zone5; calls ScriptString_FromText, BroLvl_drageeth_GetEntArrayFirst, ScriptString_Release, BroLvl_drageeth_GetEntArrayFirst_CallThread_ent_i_i_KASSPASS, BroScr_PlayLevelMusic; the script interface's 0x922540, 0x9221C4, 0x922574, 0x922928, 0x92216C, 0x922494, 0x9224A4; an SEH frame
void BroLvl_drageeth_teeth_PillboxDoorsAndChains_2_RunOn_79B640(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0079B640 push 0xFFFFFFFF
    Push(c, 0x36A91Cu);  // 0079B642 push 0x36A91C
    c.eax = R32(c.fs_base);  // 0079B647 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079B64D push eax
    W32(c.fs_base, c.esp);  // 0079B64E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0079B655 sub esp, 0x08
    Push(c, c.esi);  // 0079B658 push esi
    Push(c, c.ecx);  // 0079B659 push ecx
    c.ecx = c.esp;  // 0079B65A mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079B65C mov [esp+0x08], esp
    Push(c, 0x822E8Cu);  // 0079B660 push 0x822E8C
    CallAt(c, 0x0011EB50, 0x0079B66A);  // 0079B665 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0079B66A lea eax, [esp+0x08]
    Push(c, c.eax);  // 0079B66E push eax
    CallAt(c, 0x007942F0, 0x0079B674);  // 0079B66F call 0x007942F0
    c.eax = R32(c.eax);  // 0079B674 mov eax, [eax]
    Push(c, c.eax);  // 0079B676 push eax
    CallAt(c, R32(0x922540u), 0x0079B67D);  // 0079B677 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 0079B67D add esp, 0x08
    c.ecx = c.esp;  // 0079B680 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079B682 mov [esp+0x08], esp
    Push(c, 0x822604u);  // 0079B686 push 0x822604
    CallAt(c, 0x0011EB50, 0x0079B690);  // 0079B68B call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 0079B690 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0079B694 push ecx
    CallAt(c, 0x007942F0, 0x0079B69A);  // 0079B695 call 0x007942F0
    c.eax = R32(c.eax);  // 0079B69A mov eax, [eax]
    Push(c, c.eax);  // 0079B69C push eax
    CallAt(c, R32(0x922540u), 0x0079B6A3);  // 0079B69D call [0x00922540]
    c.esp = c.esp + 0x8u;  // 0079B6A3 add esp, 0x08
    c.ecx = c.esp;  // 0079B6A6 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079B6A8 mov [esp+0x08], esp
    Push(c, 0x822E78u);  // 0079B6AC push 0x822E78
    CallAt(c, 0x0011EB50, 0x0079B6B6);  // 0079B6B1 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 0079B6B6 lea edx, [esp+0x08]
    Push(c, c.edx);  // 0079B6BA push edx
    CallAt(c, 0x007942F0, 0x0079B6C0);  // 0079B6BB call 0x007942F0
    c.eax = R32(c.eax);  // 0079B6C0 mov eax, [eax]
    Push(c, c.eax);  // 0079B6C2 push eax
    CallAt(c, R32(0x922540u), 0x0079B6C9);  // 0079B6C3 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 0079B6C9 add esp, 0x08
    c.ecx = c.esp;  // 0079B6CC mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079B6CE mov [esp+0x08], esp
    Push(c, 0x822E60u);  // 0079B6D2 push 0x822E60
    CallAt(c, 0x0011EB50, 0x0079B6DC);  // 0079B6D7 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0079B6DC lea eax, [esp+0x08]
    Push(c, c.eax);  // 0079B6E0 push eax
    CallAt(c, 0x007942F0, 0x0079B6E6);  // 0079B6E1 call 0x007942F0
    c.eax = R32(c.eax);  // 0079B6E6 mov eax, [eax]
    Push(c, c.eax);  // 0079B6E8 push eax
    CallAt(c, R32(0x922540u), 0x0079B6EF);  // 0079B6E9 call [0x00922540]
    c.esp = c.esp + 0xCu;  // 0079B6EF add esp, 0x0C
    Push(c, 0x801CF0u);  // 0079B6F2 push 0x801CF0
    c.ecx = c.esp + 0x8u;  // 0079B6F7 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0079B700);  // 0079B6FB call 0x0011EB50
    Push(c, 0x0u);  // 0079B700 push 0x00
    Push(c, 0x0u);  // 0079B702 push 0x00
    Push(c, 0x0u);  // 0079B704 push 0x00
    c.ecx = c.esp + 0x10u;  // 0079B706 lea ecx, [esp+0x10]
    Push(c, 0xEE2890D4u);  // 0079B70A push 0xEE2890D4
    Push(c, c.ecx);  // 0079B70F push ecx
    W32(c.esp + 0x28u, 0x0u);  // 0079B710 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x0079B71E);  // 0079B718 call [0x009221C4]
    Push(c, c.eax);  // 0079B71E push eax
    CallAt(c, R32(0x922540u), 0x0079B725);  // 0079B71F call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0079B725 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 0079B728 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0079B72C mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0079B739);  // 0079B734 call 0x0011D640
    Push(c, c.ecx);  // 0079B739 push ecx
    c.ecx = c.esp;  // 0079B73A mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079B73C mov [esp+0x08], esp
    Push(c, 0x822E50u);  // 0079B740 push 0x822E50
    CallAt(c, 0x0011EB50, 0x0079B74A);  // 0079B745 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 0079B74A lea edx, [esp+0x08]
    Push(c, c.edx);  // 0079B74E push edx
    CallAt(c, 0x007942F0, 0x0079B754);  // 0079B74F call 0x007942F0
    c.eax = R32(c.eax);  // 0079B754 mov eax, [eax]
    Push(c, c.eax);  // 0079B756 push eax
    CallAt(c, R32(0x922540u), 0x0079B75D);  // 0079B757 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 0079B75D add esp, 0x08
    c.ecx = c.esp;  // 0079B760 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079B762 mov [esp+0x08], esp
    Push(c, 0x822E40u);  // 0079B766 push 0x822E40
    CallAt(c, 0x0011EB50, 0x0079B770);  // 0079B76B call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0079B770 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0079B774 push eax
    CallAt(c, 0x007942F0, 0x0079B77A);  // 0079B775 call 0x007942F0
    c.eax = R32(c.eax);  // 0079B77A mov eax, [eax]
    Push(c, c.eax);  // 0079B77C push eax
    CallAt(c, R32(0x922540u), 0x0079B783);  // 0079B77D call [0x00922540]
    c.esp = c.esp + 0x8u;  // 0079B783 add esp, 0x08
    c.ecx = c.esp;  // 0079B786 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079B788 mov [esp+0x08], esp
    Push(c, 0x822E30u);  // 0079B78C push 0x822E30
    CallAt(c, 0x0011EB50, 0x0079B796);  // 0079B791 call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 0079B796 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0079B79A push ecx
    CallAt(c, 0x007942F0, 0x0079B7A0);  // 0079B79B call 0x007942F0
    c.eax = R32(c.eax);  // 0079B7A0 mov eax, [eax]
    Push(c, c.eax);  // 0079B7A2 push eax
    CallAt(c, R32(0x922540u), 0x0079B7A9);  // 0079B7A3 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 0079B7A9 add esp, 0x08
    c.ecx = c.esp;  // 0079B7AC mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079B7AE mov [esp+0x08], esp
    Push(c, 0x822E20u);  // 0079B7B2 push 0x822E20
    CallAt(c, 0x0011EB50, 0x0079B7BC);  // 0079B7B7 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 0079B7BC lea edx, [esp+0x08]
    Push(c, c.edx);  // 0079B7C0 push edx
    CallAt(c, 0x007942F0, 0x0079B7C6);  // 0079B7C1 call 0x007942F0
    c.eax = R32(c.eax);  // 0079B7C6 mov eax, [eax]
    Push(c, c.eax);  // 0079B7C8 push eax
    CallAt(c, R32(0x922540u), 0x0079B7CF);  // 0079B7C9 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 0079B7CF add esp, 0x08
    c.ecx = c.esp;  // 0079B7D2 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079B7D4 mov [esp+0x08], esp
    Push(c, 0x822E10u);  // 0079B7D8 push 0x822E10
    CallAt(c, 0x0011EB50, 0x0079B7E2);  // 0079B7DD call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0079B7E2 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0079B7E6 push eax
    CallAt(c, 0x007942F0, 0x0079B7EC);  // 0079B7E7 call 0x007942F0
    c.eax = R32(c.eax);  // 0079B7EC mov eax, [eax]
    Push(c, c.eax);  // 0079B7EE push eax
    CallAt(c, R32(0x922540u), 0x0079B7F5);  // 0079B7EF call [0x00922540]
    c.esp = c.esp + 0x8u;  // 0079B7F5 add esp, 0x08
    c.ecx = c.esp;  // 0079B7F8 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079B7FA mov [esp+0x08], esp
    Push(c, 0x822E00u);  // 0079B7FE push 0x822E00
    CallAt(c, 0x0011EB50, 0x0079B808);  // 0079B803 call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 0079B808 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0079B80C push ecx
    CallAt(c, 0x007942F0, 0x0079B812);  // 0079B80D call 0x007942F0
    c.eax = R32(c.eax);  // 0079B812 mov eax, [eax]
    Push(c, c.eax);  // 0079B814 push eax
    CallAt(c, R32(0x922540u), 0x0079B81B);  // 0079B815 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 0079B81B add esp, 0x08
    c.ecx = c.esp;  // 0079B81E mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079B820 mov [esp+0x08], esp
    Push(c, 0x822DF0u);  // 0079B824 push 0x822DF0
    CallAt(c, 0x0011EB50, 0x0079B82E);  // 0079B829 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 0079B82E lea edx, [esp+0x08]
    Push(c, c.edx);  // 0079B832 push edx
    CallAt(c, 0x007942F0, 0x0079B838);  // 0079B833 call 0x007942F0
    c.eax = R32(c.eax);  // 0079B838 mov eax, [eax]
    Push(c, c.eax);  // 0079B83A push eax
    CallAt(c, R32(0x922540u), 0x0079B841);  // 0079B83B call [0x00922540]
    c.esp = c.esp + 0x8u;  // 0079B841 add esp, 0x08
    c.ecx = c.esp;  // 0079B844 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079B846 mov [esp+0x08], esp
    Push(c, 0x8225F4u);  // 0079B84A push 0x8225F4
    CallAt(c, 0x0011EB50, 0x0079B854);  // 0079B84F call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0079B854 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0079B858 push eax
    CallAt(c, 0x007942F0, 0x0079B85E);  // 0079B859 call 0x007942F0
    c.eax = R32(c.eax);  // 0079B85E mov eax, [eax]
    Push(c, c.eax);  // 0079B860 push eax
    CallAt(c, R32(0x922540u), 0x0079B867);  // 0079B861 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 0079B867 add esp, 0x08
    c.ecx = c.esp;  // 0079B86A mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079B86C mov [esp+0x08], esp
    Push(c, 0x822DD8u);  // 0079B870 push 0x822DD8
    CallAt(c, 0x0011EB50, 0x0079B87A);  // 0079B875 call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 0079B87A lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0079B87E push ecx
    CallAt(c, 0x007942F0, 0x0079B884);  // 0079B87F call 0x007942F0
    c.eax = R32(c.eax);  // 0079B884 mov eax, [eax]
    Push(c, c.eax);  // 0079B886 push eax
    CallAt(c, R32(0x922540u), 0x0079B88D);  // 0079B887 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 0079B88D add esp, 0x08
    c.ecx = c.esp;  // 0079B890 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079B892 mov [esp+0x08], esp
    Push(c, 0x822DC8u);  // 0079B896 push 0x822DC8
    CallAt(c, 0x0011EB50, 0x0079B8A0);  // 0079B89B call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 0079B8A0 lea edx, [esp+0x08]
    Push(c, c.edx);  // 0079B8A4 push edx
    CallAt(c, 0x007942F0, 0x0079B8AA);  // 0079B8A5 call 0x007942F0
    c.eax = R32(c.eax);  // 0079B8AA mov eax, [eax]
    Push(c, c.eax);  // 0079B8AC push eax
    CallAt(c, R32(0x922540u), 0x0079B8B3);  // 0079B8AD call [0x00922540]
    c.esp = c.esp + 0x8u;  // 0079B8B3 add esp, 0x08
    c.ecx = c.esp;  // 0079B8B6 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079B8B8 mov [esp+0x08], esp
    Push(c, 0x822DB8u);  // 0079B8BC push 0x822DB8
    CallAt(c, 0x0011EB50, 0x0079B8C6);  // 0079B8C1 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0079B8C6 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0079B8CA push eax
    CallAt(c, 0x007942F0, 0x0079B8D0);  // 0079B8CB call 0x007942F0
    c.eax = R32(c.eax);  // 0079B8D0 mov eax, [eax]
    Push(c, c.eax);  // 0079B8D2 push eax
    CallAt(c, R32(0x922540u), 0x0079B8D9);  // 0079B8D3 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 0079B8D9 add esp, 0x08
    c.ecx = c.esp;  // 0079B8DC mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079B8DE mov [esp+0x08], esp
    Push(c, 0x822DA8u);  // 0079B8E2 push 0x822DA8
    CallAt(c, 0x0011EB50, 0x0079B8EC);  // 0079B8E7 call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 0079B8EC lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0079B8F0 push ecx
    CallAt(c, 0x007942F0, 0x0079B8F6);  // 0079B8F1 call 0x007942F0
    c.eax = R32(c.eax);  // 0079B8F6 mov eax, [eax]
    Push(c, c.eax);  // 0079B8F8 push eax
    CallAt(c, R32(0x922540u), 0x0079B8FF);  // 0079B8F9 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 0079B8FF add esp, 0x08
    c.ecx = c.esp;  // 0079B902 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079B904 mov [esp+0x08], esp
    Push(c, 0x822D98u);  // 0079B908 push 0x822D98
    CallAt(c, 0x0011EB50, 0x0079B912);  // 0079B90D call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 0079B912 lea edx, [esp+0x08]
    Push(c, c.edx);  // 0079B916 push edx
    CallAt(c, 0x007942F0, 0x0079B91C);  // 0079B917 call 0x007942F0
    c.eax = R32(c.eax);  // 0079B91C mov eax, [eax]
    Push(c, c.eax);  // 0079B91E push eax
    CallAt(c, R32(0x922540u), 0x0079B925);  // 0079B91F call [0x00922540]
    c.esp = c.esp + 0x8u;  // 0079B925 add esp, 0x08
    W32(c.esp + 0x8u, c.esp);  // 0079B928 mov [esp+0x08], esp
    c.eax = c.esp;  // 0079B92C mov eax, esp
    Push(c, c.ecx);  // 0079B92E push ecx
    c.ecx = c.esp;  // 0079B92F mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0079B931 mov [esp+0x0C], esp
    Push(c, 0x822D88u);  // 0079B935 push 0x822D88
    W32(c.eax, 0x1u);  // 0079B93A mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0079B945);  // 0079B940 call 0x0011EB50
    CallAt(c, 0x007950B0, 0x0079B94A);  // 0079B945 call 0x007950B0
    c.esp = c.esp + 0x4u;  // 0079B94A add esp, 0x04
    W32(c.esp + 0x8u, c.esp);  // 0079B94D mov [esp+0x08], esp
    c.eax = c.esp;  // 0079B951 mov eax, esp
    Push(c, c.ecx);  // 0079B953 push ecx
    c.ecx = c.esp;  // 0079B954 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0079B956 mov [esp+0x0C], esp
    Push(c, 0x822D78u);  // 0079B95A push 0x822D78
    W32(c.eax, 0x1u);  // 0079B95F mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0079B96A);  // 0079B965 call 0x0011EB50
    CallAt(c, 0x007950B0, 0x0079B96F);  // 0079B96A call 0x007950B0
    c.eax = R32(0x9220D8u);  // 0079B96F mov eax, [0x009220D8]
    c.esp = c.esp + 0x4u;  // 0079B974 add esp, 0x04
    c.ecx = c.esp;  // 0079B977 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079B979 mov [esp+0x08], esp
    Push(c, 0x822618u);  // 0079B97D push 0x822618
    W32(c.eax + 0x910u, 0x1u);  // 0079B982 mov dword ptr [eax+0x910], 0x01
    CallAt(c, 0x0011EB50, 0x0079B991);  // 0079B98C call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 0079B991 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0079B995 push ecx
    CallAt(c, 0x007942F0, 0x0079B99B);  // 0079B996 call 0x007942F0
    c.esi = R32(c.esp + 0xCu);  // 0079B99B mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0079B99F push esi
    CallAt(c, R32(0x922574u), 0x0079B9A6);  // 0079B9A0 call [0x00922574]
    Push(c, c.esi);  // 0079B9A6 push esi
    CallAt(c, R32(0x922540u), 0x0079B9AD);  // 0079B9A7 call [0x00922540]
    c.esp = c.esp + 0x10u;  // 0079B9AD add esp, 0x10
    c.eax = R32(0x9220D8u);  // 0079B9B0 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 0079B9B7 jz 0x0079B9BE
        c.eax = c.eax + 0x4u;  // 0079B9B9 add eax, 0x04
        goto loc_0079B9C0;  // 0079B9BC jmp 0x0079B9C0
    }
    c.eax = 0u;  // 0079B9BE xor eax, eax
loc_0079B9C0:
    c.esi = R32(c.eax);  // 0079B9C0 mov esi, [eax]
    Push(c, 0xCu);  // 0079B9C2 push 0x0C
    CallAt(c, R32(0x922928u), 0x0079B9CA);  // 0079B9C4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0079B9CA add esp, 0x04
    if (c.eax != 0) {  // 0079B9CF jz 0x0079B9E3
        W32(c.eax, 0x7F5BA0u);  // 0079B9D1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x798810u);  // 0079B9D7 mov dword ptr [eax+0x04], 0x798810
        W32(c.eax + 0x8u, c.esi);  // 0079B9DE mov [eax+0x08], esi
        goto loc_0079B9E5;  // 0079B9E1 jmp 0x0079B9E5
    }
    c.eax = 0u;  // 0079B9E3 xor eax, eax
loc_0079B9E5:
    Push(c, 0x0u);  // 0079B9E5 push 0x00
    Push(c, c.eax);  // 0079B9E7 push eax
    Push(c, c.esi);  // 0079B9E8 push esi
    Push(c, 0x0u);  // 0079B9E9 push 0x00
    Push(c, 0x0u);  // 0079B9EB push 0x00
    Push(c, 0x0u);  // 0079B9ED push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079B9F5);  // 0079B9EF call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 0079B9F5 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 0079B9FA add esp, 0x18
    if (c.eax != 0) {  // 0079B9FF jz 0x0079BA06
        c.eax = c.eax + 0x4u;  // 0079BA01 add eax, 0x04
        goto loc_0079BA08;  // 0079BA04 jmp 0x0079BA08
    }
    c.eax = 0u;  // 0079BA06 xor eax, eax
loc_0079BA08:
    c.esi = R32(c.eax);  // 0079BA08 mov esi, [eax]
    Push(c, 0xCu);  // 0079BA0A push 0x0C
    CallAt(c, R32(0x922928u), 0x0079BA12);  // 0079BA0C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0079BA12 add esp, 0x04
    if (c.eax != 0) {  // 0079BA17 jz 0x0079BA2B
        W32(c.eax, 0x7F5BA0u);  // 0079BA19 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7979A0u);  // 0079BA1F mov dword ptr [eax+0x04], 0x7979A0
        W32(c.eax + 0x8u, c.esi);  // 0079BA26 mov [eax+0x08], esi
        goto loc_0079BA2D;  // 0079BA29 jmp 0x0079BA2D
    }
    c.eax = 0u;  // 0079BA2B xor eax, eax
loc_0079BA2D:
    Push(c, 0x0u);  // 0079BA2D push 0x00
    Push(c, c.eax);  // 0079BA2F push eax
    Push(c, c.esi);  // 0079BA30 push esi
    Push(c, 0x0u);  // 0079BA31 push 0x00
    Push(c, 0x0u);  // 0079BA33 push 0x00
    Push(c, 0x0u);  // 0079BA35 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079BA3D);  // 0079BA37 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0079BA3D add esp, 0x14
    c.ecx = c.esp;  // 0079BA40 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079BA42 mov [esp+0x08], esp
    Push(c, 0x8224E0u);  // 0079BA46 push 0x8224E0
    CallAt(c, 0x0011EB50, 0x0079BA50);  // 0079BA4B call 0x0011EB50
    CallAt(c, 0x00182670, 0x0079BA55);  // 0079BA50 call 0x00182670
    c.esp = c.esp + 0x4u;  // 0079BA55 add esp, 0x04
    Push(c, 0x8226CCu);  // 0079BA58 push 0x8226CC
    c.ecx = c.esp + 0xCu;  // 0079BA5D lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0079BA66);  // 0079BA61 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 0079BA66 lea edx, [esp+0x08]
    Push(c, c.edx);  // 0079BA6A push edx
    W32(c.esp + 0x18u, 0x1u);  // 0079BA6B mov dword ptr [esp+0x18], 0x01
    CallAt(c, R32(0x922494u), 0x0079BA79);  // 0079BA73 call [0x00922494]
    Push(c, 0xBF800000u);  // 0079BA79 push 0xBF800000
    Push(c, c.eax);  // 0079BA7E push eax
    CallAt(c, R32(0x9224A4u), 0x0079BA85);  // 0079BA7F call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0079BA85 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 0079BA88 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0079BA8C mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0079BA99);  // 0079BA94 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0079BA99 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0079BA9D mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0079BAA4 pop esi
    c.esp = c.esp + 0x14u;  // 0079BAA5 add esp, 0x14
    return Ret(c);  // 0079BAA8 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00796730) { decomp::BroLvl_drageeth_teeth_Flak88Death_WaitLoop_796730(ctx); }
DECOMP_FUNC(0079B640) { decomp::BroLvl_drageeth_teeth_PillboxDoorsAndChains_2_RunOn_79B640(ctx); }
