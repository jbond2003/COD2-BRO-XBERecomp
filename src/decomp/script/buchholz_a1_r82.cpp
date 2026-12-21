// script / BUCHHOLZ mission section, agent 1 round 82: buchholz level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_buchholz_Ev4TankPushCars_WaitOnObjectLoop_76C770 (0076C770): the texts buchholz_zone03, buchholz_zone04, event3_dead_vehicle2, event3_dead_vehicle1, ev4_sound_push_cars, BUC_TANK_PUSH_JEEPS; calls ScriptString_FromText, ScriptString_Release, Scr_WaitOnObject, BroLvl_buchholz_GetEntArrayFirst, DynArray_Resize, ScrField_h226a4d8b_BUCHHOLZ, ScrField_h226a4d8b_BUCHHOLZ_763D00, ScrHandle_GetString2B48, Scr_WaitTill, PtrVector_Assign_PROLOGUE_45C270, FUN_00768bd0, Scr_Free; the script interface's 0x922494, 0x9224FC, 0x9221E4; a loop; an SEH frame
void BroLvl_buchholz_Ev4TankPushCars_WaitOnObjectLoop_76C770(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0076C770 push 0xFFFFFFFF
    Push(c, 0x36843Bu);  // 0076C772 push 0x36843B
    c.eax = R32(c.fs_base);  // 0076C777 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076C77D push eax
    W32(c.fs_base, c.esp);  // 0076C77E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 0076C785 sub esp, 0x34
    Push(c, c.ebx);  // 0076C788 push ebx
    Push(c, c.ebp);  // 0076C789 push ebp
    Push(c, c.esi);  // 0076C78A push esi
    Push(c, c.edi);  // 0076C78B push edi
    Push(c, 0x8209CCu);  // 0076C78C push 0x8209CC
    c.ecx = c.esp + 0x18u;  // 0076C791 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0076C79A);  // 0076C795 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 0076C79A lea eax, [esp+0x14]
    c.ebp = 0u;  // 0076C79E xor ebp, ebp
    Push(c, c.eax);  // 0076C7A0 push eax
    W32(c.esp + 0x50u, c.ebp);  // 0076C7A1 mov [esp+0x50], ebp
    CallAt(c, R32(0x922494u), 0x0076C7AB);  // 0076C7A5 call [0x00922494]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0076C7AB or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 0076C7AE add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 0076C7B1 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0076C7B5 mov esi, eax
    W32(c.esp + 0x4Cu, c.edi);  // 0076C7B7 mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x0076C7C0);  // 0076C7BB call 0x0011D640
    Push(c, c.esi);  // 0076C7C0 push esi
    CallAt(c, 0x0011E780, 0x0076C7C6);  // 0076C7C1 call 0x0011E780
    c.esp = c.esp + 0x4u;  // 0076C7C6 add esp, 0x04
    Push(c, 0x820CD8u);  // 0076C7C9 push 0x820CD8
    c.ecx = c.esp + 0x18u;  // 0076C7CE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0076C7D7);  // 0076C7D2 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 0076C7D7 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0076C7DB push ecx
    W32(c.esp + 0x50u, 0x1u);  // 0076C7DC mov dword ptr [esp+0x50], 0x01
    CallAt(c, R32(0x922494u), 0x0076C7EA);  // 0076C7E4 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 0076C7EA add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 0076C7ED lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0076C7F1 mov esi, eax
    W32(c.esp + 0x4Cu, c.edi);  // 0076C7F3 mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x0076C7FC);  // 0076C7F7 call 0x0011D640
    Push(c, c.esi);  // 0076C7FC push esi
    CallAt(c, 0x0011E780, 0x0076C802);  // 0076C7FD call 0x0011E780
    W32(c.esp + 0x24u, c.ebp);  // 0076C802 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 0076C806 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 0076C80A mov [esp+0x2C], ebp
    c.edi = 0u;  // 0076C80E xor edi, edi
    W32(c.esp + 0x50u, 0x2u);  // 0076C810 mov dword ptr [esp+0x50], 0x02
    W32(c.esp + 0x30u, c.edi);  // 0076C818 mov [esp+0x30], edi
    W32(c.esp + 0x34u, c.ebp);  // 0076C81C mov [esp+0x34], ebp
    W32(c.esp + 0x38u, c.ebp);  // 0076C820 mov [esp+0x38], ebp
    c.ecx = c.esp;  // 0076C824 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0076C826 mov [esp+0x1C], esp
    Push(c, 0x820CC0u);  // 0076C82A push 0x820CC0
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 0076C82F mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011EB50, 0x0076C839);  // 0076C834 call 0x0011EB50
    c.edx = c.esp + 0x1Cu;  // 0076C839 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0076C83D push edx
    CallAt(c, 0x00764E40, 0x0076C843);  // 0076C83E call 0x00764E40
    c.esp = c.esp + 0x8u;  // 0076C843 add esp, 0x08
    Push(c, 0x5u);  // 0076C846 push 0x05
    Push(c, 0x2u);  // 0076C848 push 0x02
    c.ecx = c.esp + 0x28u;  // 0076C84A lea ecx, [esp+0x28]
    c.ebx = c.eax;  // 0076C84E mov ebx, eax
    CallAt(c, 0x00015A90, 0x0076C855);  // 0076C850 call 0x00015A90
    LoadSS(c, 0, R32(0x820CBCu));  // 0076C855 movss xmm0, dword ptr [0x00820CBC]
    c.eax = R32(c.ebx);  // 0076C85D mov eax, [ebx]
    c.esi = R32(c.esp + 0x20u);  // 0076C85F mov esi, [esp+0x20]
    c.ebx = R32(c.esp + 0x28u);  // 0076C863 mov ebx, [esp+0x28]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0076C867 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x820CB8u));  // 0076C86D movss xmm0, dword ptr [0x00820CB8]
    c.esi = c.esi + 0x4u;  // 0076C875 add esi, 0x04
    ua = c.ebx; ub = 0x1u;
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0076C87B movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83ECD8u));  // 0076C881 movss xmm0, dword ptr [0x0083ECD8]
    W32(c.esi, c.eax);  // 0076C889 mov [esi], eax
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0076C88B movss [esp+0x40], xmm0
    if (ua <= ub) {  // 0076C891 jnbe 0x0076C8AB
        Push(c, 0x5u);  // 0076C893 push 0x05
        Push(c, 0x2u);  // 0076C895 push 0x02
        c.ecx = c.esp + 0x28u;  // 0076C897 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x0076C8A0);  // 0076C89B call 0x00015A90
        c.esi = R32(c.esp + 0x20u);  // 0076C8A0 mov esi, [esp+0x20]
        c.ebx = R32(c.esp + 0x28u);  // 0076C8A4 mov ebx, [esp+0x28]
        c.esi = c.esi + 0x4u;  // 0076C8A8 add esi, 0x04
    }
    Push(c, c.ecx);  // 0076C8AB push ecx
    c.eax = c.esi;  // 0076C8AC mov eax, esi
    c.edx = R32(c.eax);  // 0076C8AE mov edx, [eax]
    c.ecx = c.esp;  // 0076C8B0 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0076C8B2 mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 0076C8B6 mov [ecx], edx
    CallAt(c, 0x00763630, 0x0076C8BD);  // 0076C8B8 call 0x00763630
    c.ecx = R32(c.esp + 0x3Cu);  // 0076C8BD mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 0076C8C1 mov edx, [esp+0x40]
    c.xmm[0] = X86Xmm{};  // 0076C8C5 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EF10u));  // 0076C8C8 movss xmm1, dword ptr [0x0083EF10]
    W32(c.eax, c.ecx);  // 0076C8D0 mov [eax], ecx
    c.ecx = R32(c.esp + 0x44u);  // 0076C8D2 mov ecx, [esp+0x44]
    c.esp = c.esp + 0x4u;  // 0076C8D6 add esp, 0x04
    ua = c.ebx; ub = 0x1u;
    W32(c.eax + 0x4u, c.edx);  // 0076C8DC mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 0076C8DF mov [eax+0x08], ecx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0076C8E2 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 0076C8E8 movss [esp+0x3C], xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0076C8EE movss [esp+0x40], xmm0
    if (ua <= ub) {  // 0076C8F4 jnbe 0x0076C90E
        Push(c, 0x5u);  // 0076C8F6 push 0x05
        Push(c, 0x2u);  // 0076C8F8 push 0x02
        c.ecx = c.esp + 0x28u;  // 0076C8FA lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x0076C903);  // 0076C8FE call 0x00015A90
        c.esi = R32(c.esp + 0x20u);  // 0076C903 mov esi, [esp+0x20]
        c.ebx = R32(c.esp + 0x28u);  // 0076C907 mov ebx, [esp+0x28]
        c.esi = c.esi + 0x4u;  // 0076C90B add esi, 0x04
    }
    c.edx = R32(c.esi);  // 0076C90E mov edx, [esi]
    Push(c, c.ecx);  // 0076C910 push ecx
    c.eax = c.esp;  // 0076C911 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0076C913 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0076C917 mov [eax], edx
    CallAt(c, 0x00763D00, 0x0076C91E);  // 0076C919 call 0x00763D00
    c.ecx = R32(c.esp + 0x3Cu);  // 0076C91E mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 0076C922 mov edx, [esp+0x40]
    W32(c.eax, c.ecx);  // 0076C926 mov [eax], ecx
    c.ecx = R32(c.esp + 0x44u);  // 0076C928 mov ecx, [esp+0x44]
    W32(c.eax + 0x4u, c.edx);  // 0076C92C mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 0076C92F mov [eax+0x08], ecx
    c.ecx = c.esp;  // 0076C932 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0076C934 mov [esp+0x1C], esp
    Push(c, 0x820CA0u);  // 0076C938 push 0x820CA0
    CallAt(c, 0x0011EB50, 0x0076C942);  // 0076C93D call 0x0011EB50
    c.edx = c.esp + 0x1Cu;  // 0076C942 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0076C946 push edx
    CallAt(c, 0x00764E40, 0x0076C94C);  // 0076C947 call 0x00764E40
    c.esp = c.esp + 0x8u;  // 0076C94C add esp, 0x08
    ua = c.ebx; ub = c.ebp;
    c.esi = c.eax;  // 0076C951 mov esi, eax
    if (ua <= ub) {  // 0076C953 jnbe 0x0076C966
        Push(c, 0x4u);  // 0076C955 push 0x04
        Push(c, 0x1u);  // 0076C957 push 0x01
        c.ecx = c.esp + 0x28u;  // 0076C959 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x0076C962);  // 0076C95D call 0x00015A90
        c.ebx = R32(c.esp + 0x28u);  // 0076C962 mov ebx, [esp+0x28]
    }
    ua = c.ebx; ub = c.ebp;
    LoadSS(c, 0, R32(0x820C9Cu));  // 0076C968 movss xmm0, dword ptr [0x00820C9C]
    c.eax = R32(c.esi);  // 0076C970 mov eax, [esi]
    c.ecx = R32(c.esp + 0x20u);  // 0076C972 mov ecx, [esp+0x20]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0076C976 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x820C98u));  // 0076C97C movss xmm0, dword ptr [0x00820C98]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0076C984 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83ECD8u));  // 0076C98A movss xmm0, dword ptr [0x0083ECD8]
    W32(c.ecx, c.eax);  // 0076C992 mov [ecx], eax
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0076C994 movss [esp+0x40], xmm0
    if (ua <= ub) {  // 0076C99A jnbe 0x0076C9AD
        Push(c, 0x4u);  // 0076C99C push 0x04
        Push(c, 0x1u);  // 0076C99E push 0x01
        c.ecx = c.esp + 0x28u;  // 0076C9A0 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x0076C9A9);  // 0076C9A4 call 0x00015A90
        c.ebx = R32(c.esp + 0x28u);  // 0076C9A9 mov ebx, [esp+0x28]
    }
    c.edx = R32(c.esp + 0x20u);  // 0076C9AD mov edx, [esp+0x20]
    Push(c, c.ecx);  // 0076C9B1 push ecx
    c.ecx = R32(c.edx);  // 0076C9B2 mov ecx, [edx]
    c.eax = c.esp;  // 0076C9B4 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0076C9B6 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0076C9BA mov [eax], ecx
    CallAt(c, 0x00763630, 0x0076C9C1);  // 0076C9BC call 0x00763630
    c.edx = R32(c.esp + 0x3Cu);  // 0076C9C1 mov edx, [esp+0x3C]
    c.ecx = R32(c.esp + 0x40u);  // 0076C9C5 mov ecx, [esp+0x40]
    c.xmm[0] = X86Xmm{};  // 0076C9C9 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x820C94u));  // 0076C9CC movss xmm1, dword ptr [0x00820C94]
    W32(c.eax, c.edx);  // 0076C9D4 mov [eax], edx
    c.edx = R32(c.esp + 0x44u);  // 0076C9D6 mov edx, [esp+0x44]
    c.esp = c.esp + 0x4u;  // 0076C9DA add esp, 0x04
    ua = c.ebx; ub = c.ebp;
    W32(c.eax + 0x4u, c.ecx);  // 0076C9DF mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.edx);  // 0076C9E2 mov [eax+0x08], edx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0076C9E5 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 0076C9EB movss [esp+0x3C], xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0076C9F1 movss [esp+0x40], xmm0
    if (ua <= ub) {  // 0076C9F7 jnbe 0x0076CA0A
        Push(c, 0x4u);  // 0076C9F9 push 0x04
        Push(c, 0x1u);  // 0076C9FB push 0x01
        c.ecx = c.esp + 0x28u;  // 0076C9FD lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x0076CA06);  // 0076CA01 call 0x00015A90
        c.ebx = R32(c.esp + 0x28u);  // 0076CA06 mov ebx, [esp+0x28]
    }
    Push(c, c.ecx);  // 0076CA0A push ecx
    c.ecx = R32(c.esp + 0x24u);  // 0076CA0B mov ecx, [esp+0x24]
    c.edx = R32(c.ecx);  // 0076CA0F mov edx, [ecx]
    c.eax = c.esp;  // 0076CA11 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0076CA13 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0076CA17 mov [eax], edx
    CallAt(c, 0x00763D00, 0x0076CA1E);  // 0076CA19 call 0x00763D00
    c.ecx = R32(c.esp + 0x3Cu);  // 0076CA1E mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 0076CA22 mov edx, [esp+0x40]
    W32(c.eax, c.ecx);  // 0076CA26 mov [eax], ecx
    c.ecx = R32(c.esp + 0x44u);  // 0076CA28 mov ecx, [esp+0x44]
    W32(c.eax + 0x4u, c.edx);  // 0076CA2C mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 0076CA2F mov [eax+0x08], ecx
    c.eax = 0u;  // 0076CA32 xor eax, eax
    c.esp = c.esp + 0x4u;  // 0076CA34 add esp, 0x04
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(c.ebp)) ? 1u : 0u);  // 0076CA39 setnle al
    if (c.eax == c.ebp) goto loc_0076CB62;  // 0076CA3E jz 0x0076CB62
    c.esi = 0x1u;  // 0076CA44 mov esi, 0x01
    c.esp = c.esp;  // 0076CA49 lea esp, [esp]
loc_0076CA50:
    c.eax = c.esi - 0x1u;  // 0076CA50 lea eax, [esi-0x01]
    if (c.eax < c.ebx) {  // 0076CA55 jnb 0x0076CA60
        c.edx = R32(c.esp + 0x20u);  // 0076CA57 mov edx, [esp+0x20]
        c.edi = c.edx + c.ebp * 1;  // 0076CA5B lea edi, [edx+ebp*1]
        goto loc_0076CA79;  // 0076CA5E jmp 0x0076CA79
    }
    c.eax = c.esi + 0x3u;  // 0076CA60 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0076CA63 push eax
    Push(c, c.esi);  // 0076CA64 push esi
    c.ecx = c.esp + 0x28u;  // 0076CA65 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x0076CA6E);  // 0076CA69 call 0x00015A90
    c.ecx = R32(c.esp + 0x20u);  // 0076CA6E mov ecx, [esp+0x20]
    c.ebx = R32(c.esp + 0x28u);  // 0076CA72 mov ebx, [esp+0x28]
    c.edi = c.ecx + c.ebp * 1;  // 0076CA76 lea edi, [ecx+ebp*1]
loc_0076CA79:
    c.edx = c.esp + 0x18u;  // 0076CA79 lea edx, [esp+0x18]
    c.ecx = c.edi;  // 0076CA7D mov ecx, edi
    Push(c, c.edx);  // 0076CA7F push edx
    CallAt(c, 0x00119E50, 0x0076CA85);  // 0076CA80 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x18u;  // 0076CA88 lea ecx, [esp+0x18]
    W8(c.esp + 0x13u, uint8_t((ua != ub) ? 1u : 0u));  // 0076CA8C setnz byte ptr [esp+0x13]
    CallAt(c, 0x0011D640, 0x0076CA96);  // 0076CA91 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 0076CA96 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) goto loc_0076CB44;  // 0076CA9C jz 0x0076CB44
    c.eax = c.esi - 0x1u;  // 0076CAA2 lea eax, [esi-0x01]
    if (c.eax >= c.ebx) {  // 0076CAA7 jb 0x0076CAC2
        c.eax = c.esi + 0x3u;  // 0076CAA9 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0076CAAC push eax
        Push(c, c.esi);  // 0076CAAD push esi
        c.ecx = c.esp + 0x28u;  // 0076CAAE lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x0076CAB7);  // 0076CAB2 call 0x00015A90
        c.ecx = R32(c.esp + 0x20u);  // 0076CAB7 mov ecx, [esp+0x20]
        c.ebx = R32(c.esp + 0x28u);  // 0076CABB mov ebx, [esp+0x28]
        c.edi = c.ecx + c.ebp * 1;  // 0076CABF lea edi, [ecx+ebp*1]
    }
    c.ecx = c.edi;  // 0076CAC2 mov ecx, edi
    Push(c, c.ecx);  // 0076CAC4 push ecx
    c.edx = c.esp;  // 0076CAC5 mov edx, esp
    W32(c.esp + 0x18u, c.esp);  // 0076CAC7 mov [esp+0x18], esp
    Push(c, c.edx);  // 0076CACB push edx
    CallAt(c, 0x00119E50, 0x0076CAD1);  // 0076CACC call 0x00119E50
    c.eax = c.esp + 0x20u;  // 0076CAD1 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0076CAD5 push eax
    CallAt(c, 0x00764E40, 0x0076CADB);  // 0076CAD6 call 0x00764E40
    c.ecx = R32(c.eax);  // 0076CADB mov ecx, [eax]
    c.eax = c.esi - 0x1u;  // 0076CADD lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 0076CAE0 add esp, 0x08
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x14u, c.ecx);  // 0076CAE5 mov [esp+0x14], ecx
    if (ua >= ub) {  // 0076CAE9 jb 0x0076CB04
        c.edx = c.esi + 0x3u;  // 0076CAEB lea edx, [esi+0x03]
        Push(c, c.edx);  // 0076CAEE push edx
        Push(c, c.esi);  // 0076CAEF push esi
        c.ecx = c.esp + 0x28u;  // 0076CAF0 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x0076CAF9);  // 0076CAF4 call 0x00015A90
        c.eax = R32(c.esp + 0x20u);  // 0076CAF9 mov eax, [esp+0x20]
        c.ebx = R32(c.esp + 0x28u);  // 0076CAFD mov ebx, [esp+0x28]
        c.edi = c.eax + c.ebp * 1;  // 0076CB01 lea edi, [eax+ebp*1]
    }
    c.edi = R32(c.edi);  // 0076CB04 mov edi, [edi]
    c.ecx = R32(c.esp + 0x14u);  // 0076CB06 mov ecx, [esp+0x14]
    Push(c, c.edi);  // 0076CB0A push edi
    Push(c, c.ecx);  // 0076CB0B push ecx
    CallAt(c, R32(0x9224FCu), 0x0076CB12);  // 0076CB0C call [0x009224FC]
    c.ecx = R32(c.esp + 0x3Cu);  // 0076CB12 mov ecx, [esp+0x3C]
    c.eax = c.esi - 0x1u;  // 0076CB16 lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 0076CB19 add esp, 0x08
    if (c.eax < c.ecx) {  // 0076CB1E jnb 0x0076CB29
        c.edx = R32(c.esp + 0x2Cu);  // 0076CB20 mov edx, [esp+0x2C]
        c.eax = c.edx + c.ebp * 1;  // 0076CB24 lea eax, [edx+ebp*1]
        goto loc_0076CB3E;  // 0076CB27 jmp 0x0076CB3E
    }
    c.eax = c.esi + 0x3u;  // 0076CB29 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0076CB2C push eax
    Push(c, c.esi);  // 0076CB2D push esi
    c.ecx = c.esp + 0x34u;  // 0076CB2E lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x0076CB37);  // 0076CB32 call 0x00015A90
    c.ecx = R32(c.esp + 0x2Cu);  // 0076CB37 mov ecx, [esp+0x2C]
    c.eax = c.ecx + c.ebp * 1;  // 0076CB3B lea eax, [ecx+ebp*1]
loc_0076CB3E:
    c.edx = R32(c.esp + 0x14u);  // 0076CB3E mov edx, [esp+0x14]
    W32(c.eax, c.edx);  // 0076CB42 mov [eax], edx
loc_0076CB44:
    c.esi = c.esi + 1u;  // 0076CB44 inc esi
    c.ecx = 0u;  // 0076CB45 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 0076CB47 lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 0076CB4A add ebp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 0076CB4F setl cl
    c.eax = c.ecx;  // 0076CB52 mov eax, ecx
    if (c.eax != 0) goto loc_0076CA50;  // 0076CB56 jnz 0x0076CA50
    c.edi = R32(c.esp + 0x2Cu);  // 0076CB5C mov edi, [esp+0x2C]
    c.ebp = 0u;  // 0076CB60 xor ebp, ebp
loc_0076CB62:
    Push(c, c.ecx);  // 0076CB62 push ecx
    c.ecx = c.esp;  // 0076CB63 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0076CB65 mov [esp+0x20], esp
    Push(c, 0x820C80u);  // 0076CB69 push 0x820C80
    CallAt(c, 0x0011EB50, 0x0076CB73);  // 0076CB6E call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 0076CB73 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0076CB77 push edx
    CallAt(c, 0x00764E40, 0x0076CB7D);  // 0076CB78 call 0x00764E40
    c.esp = c.esp + 0x8u;  // 0076CB7D add esp, 0x08
    Push(c, 0x820C6Cu);  // 0076CB80 push 0x820C6C
    c.ecx = c.esp + 0x1Cu;  // 0076CB85 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0076CB8E);  // 0076CB89 call 0x0011EB50
    c.esi = R32(c.esp + 0x14u);  // 0076CB8E mov esi, [esp+0x14]
    Push(c, c.ebp);  // 0076CB92 push ebp
    Push(c, c.ebp);  // 0076CB93 push ebp
    Push(c, 0x25635B90u);  // 0076CB94 push 0x25635B90
    c.eax = c.esp + 0x24u;  // 0076CB99 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0076CB9D push eax
    Push(c, c.esi);  // 0076CB9E push esi
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 0076CB9F mov byte ptr [esp+0x60], 0x04
    CallAt(c, R32(0x9221E4u), 0x0076CBAA);  // 0076CBA4 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0076CBAA add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0076CBAD lea ecx, [esp+0x18]
    c.ebx = c.eax;  // 0076CBB1 mov ebx, eax
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 0076CBB3 mov byte ptr [esp+0x4C], 0x03
    CallAt(c, 0x0011D640, 0x0076CBBD);  // 0076CBB8 call 0x0011D640
    c.eax = 0x25635B90u;  // 0076CBBD mov eax, 0x25635B90
    Push(c, c.eax);  // 0076CBC2 push eax
    Push(c, c.ecx);  // 0076CBC3 push ecx
    c.eax = c.esp;  // 0076CBC4 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0076CBC6 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0076CBCA mov [eax], esi
    CallAt(c, 0x0011E570, 0x0076CBD1);  // 0076CBCC call 0x0011E570
    c.eax = R32(0x922078u);  // 0076CBD1 mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 0076CBD6 add esp, 0x08
    if (c.eax != c.ebp) {  // 0076CBDB jz 0x0076CBE2
        c.ecx = c.eax + 0x4u;  // 0076CBDD lea ecx, [eax+0x04]
        goto loc_0076CBE4;  // 0076CBE0 jmp 0x0076CBE4
    }
    c.ecx = 0u;  // 0076CBE2 xor ecx, ecx
loc_0076CBE4:
    c.eax = 0xD81186CCu;  // 0076CBE4 mov eax, 0xD81186CC
    Push(c, c.eax);  // 0076CBE9 push eax
    Push(c, c.ecx);  // 0076CBEA push ecx
    c.ecx = R32(c.ecx);  // 0076CBEB mov ecx, [ecx]
    c.eax = c.esp;  // 0076CBED mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0076CBEF mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0076CBF3 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0076CBFA);  // 0076CBF5 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0076CBFA add esp, 0x08
    Push(c, c.ebx);  // 0076CBFD push ebx
    c.esp = c.esp - 0xCu;  // 0076CBFE sub esp, 0x0C
    c.ecx = c.esp;  // 0076CC01 mov ecx, esp
    c.edx = c.esp + 0x3Cu;  // 0076CC03 lea edx, [esp+0x3C]
    W32(c.esp + 0x2Cu, c.esp);  // 0076CC07 mov [esp+0x2C], esp
    Push(c, c.edx);  // 0076CC0B push edx
    W32(c.ecx, c.ebp);  // 0076CC0C mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 0076CC0E mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 0076CC11 mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x0076CC19);  // 0076CC14 call 0x0045C270
    c.esp = c.esp - 0xCu;  // 0076CC19 sub esp, 0x0C
    c.ecx = c.esp;  // 0076CC1C mov ecx, esp
    c.eax = c.esp + 0x3Cu;  // 0076CC1E lea eax, [esp+0x3C]
    W32(c.esp + 0x30u, c.esp);  // 0076CC22 mov [esp+0x30], esp
    Push(c, c.eax);  // 0076CC26 push eax
    W8(c.esp + 0x6Cu, uint8_t(0x5u));  // 0076CC27 mov byte ptr [esp+0x6C], 0x05
    W32(c.ecx, c.ebp);  // 0076CC2C mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 0076CC2E mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 0076CC31 mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x0076CC39);  // 0076CC34 call 0x0045C270
    W8(c.esp + 0x68u, uint8_t(0x3u));  // 0076CC39 mov byte ptr [esp+0x68], 0x03
    CallAt(c, 0x00768BD0, 0x0076CC43);  // 0076CC3E call 0x00768BD0
    c.esp = c.esp + 0x1Cu;  // 0076CC43 add esp, 0x1C
    ua = c.edi; ub = c.ebp;
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 0076CC48 mov byte ptr [esp+0x4C], 0x02
    if (ua != ub) {  // 0076CC4D jz 0x0076CC58
        Push(c, c.edi);  // 0076CC4F push edi
        CallAt(c, 0x002F5E10, 0x0076CC55);  // 0076CC50 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0076CC55 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 0076CC58 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 0076CC5E mov dword ptr [esp+0x4C], 0xFFFFFFFF
    if (ua != ub) {  // 0076CC66 jz 0x0076CC71
        Push(c, c.eax);  // 0076CC68 push eax
        CallAt(c, 0x002F5E10, 0x0076CC6E);  // 0076CC69 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0076CC6E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x44u);  // 0076CC71 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 0076CC75 pop edi
    c.esi = Pop(c);  // 0076CC76 pop esi
    c.ebp = Pop(c);  // 0076CC77 pop ebp
    W32(c.fs_base, c.ecx);  // 0076CC78 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0076CC7F pop ebx
    c.esp = c.esp + 0x40u;  // 0076CC80 add esp, 0x40
    return Ret(c);  // 0076CC83 ret
}

// BroLvl_buchholz_SoldierKickDoor_RunOn_76DDC0 (0076DDC0): the texts soldier, kick_door, kick, single_anim, Door_Kick_wood; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, DynArray_Resize, ScrHandle_GetString2C40, ScriptKeyTable_GetString, ScriptString_Assign, ScriptString_Release, ScriptString_FromText, ScriptString_Copy, PtrVector_Assign_PROLOGUE_45C270, Array_SetFlag1, Scr_HashName, BroLvl_buchholz_RunOn_76B990, Array_SetFlag0, Scr_StartThread_ent_arrent_str_i_f_f_b_BUCHHOLZ, Scr_WaitTillArgs, Scr_Free; the script interface's 0x922188, 0x922C44, 0x9221A4, 0x922574, 0x9227B0, 0x9221DC; an SEH frame
void BroLvl_buchholz_SoldierKickDoor_RunOn_76DDC0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0076DDC0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0076DDC6 push 0xFFFFFFFF
    Push(c, 0x36859Fu);  // 0076DDC8 push 0x36859F
    Push(c, c.eax);  // 0076DDCD push eax
    W32(c.fs_base, c.esp);  // 0076DDCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0076DDD5 sub esp, 0x1C
    Push(c, c.ebx);  // 0076DDD8 push ebx
    Push(c, c.ebp);  // 0076DDD9 push ebp
    Push(c, c.esi);  // 0076DDDA push esi
    Push(c, c.edi);  // 0076DDDB push edi
    c.edi = R32(c.esp + 0x40u);  // 0076DDDC mov edi, [esp+0x40]
    Push(c, 0x6730AE8u);  // 0076DDE0 push 0x6730AE8
    Push(c, c.edi);  // 0076DDE5 push edi
    CallAt(c, R32(0x922188u), 0x0076DDEC);  // 0076DDE6 call [0x00922188]
    Push(c, c.edi);  // 0076DDEC push edi
    CallAt(c, 0x0011DB20, 0x0076DDF2);  // 0076DDED call 0x0011DB20
    c.esi = c.eax;  // 0076DDF2 mov esi, eax
    c.ebx = 0u;  // 0076DDF4 xor ebx, ebx
    c.esp = c.esp + 0xCu;  // 0076DDF6 add esp, 0x0C
    if (c.esi == c.ebx) {  // 0076DDFB jnz 0x0076DE02
        c.esi = 0x922E94u;  // 0076DDFD mov esi, 0x922E94
    }
    Push(c, 0x4C202FDEu);  // 0076DE02 push 0x4C202FDE
    c.ecx = c.esi;  // 0076DE07 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0076DE0E);  // 0076DE09 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0076DE10 jnz 0x0076DE2C
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0076DE12 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 0076DE17 mov byte ptr [esp+0x14], al
        c.ecx = R32(c.esp + 0x14u);  // 0076DE1B mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 0076DE1F push ecx
        Push(c, 0x4C202FDEu);  // 0076DE20 push 0x4C202FDE
        c.ecx = c.esi;  // 0076DE25 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0076DE2C);  // 0076DE27 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x1u));  // 0076DE2C mov byte ptr [eax], 0x01
    W32(c.esp + 0x20u, c.ebx);  // 0076DE2F mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 0076DE33 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 0076DE37 mov [esp+0x28], ebx
    Push(c, 0x4u);  // 0076DE3B push 0x04
    Push(c, 0x1u);  // 0076DE3D push 0x01
    c.ecx = c.esp + 0x28u;  // 0076DE3F lea ecx, [esp+0x28]
    W32(c.esp + 0x3Cu, c.ebx);  // 0076DE43 mov [esp+0x3C], ebx
    CallAt(c, 0x00015A90, 0x0076DE4C);  // 0076DE47 call 0x00015A90
    ua = R32(c.esp + 0x28u); ub = c.ebx;
    c.ebp = R32(c.esp + 0x20u);  // 0076DE50 mov ebp, [esp+0x20]
    W32(c.ebp, c.edi);  // 0076DE54 mov [ebp], edi
    if (ua <= ub) {  // 0076DE57 jnbe 0x0076DE6A
        Push(c, 0x4u);  // 0076DE59 push 0x04
        Push(c, 0x1u);  // 0076DE5B push 0x01
        c.ecx = c.esp + 0x28u;  // 0076DE5D lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x0076DE66);  // 0076DE61 call 0x00015A90
        c.ebp = R32(c.esp + 0x20u);  // 0076DE66 mov ebp, [esp+0x20]
    }
    c.edx = c.esp + 0x14u;  // 0076DE6A lea edx, [esp+0x14]
    Push(c, c.edx);  // 0076DE6E push edx
    c.ecx = c.ebp;  // 0076DE6F mov ecx, ebp
    CallAt(c, 0x0011A170, 0x0076DE76);  // 0076DE71 call 0x0011A170
    c.esi = c.eax;  // 0076DE76 mov esi, eax
    ua = R32(c.esp + 0x28u); ub = c.ebx;
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 0076DE7C mov byte ptr [esp+0x34], 0x01
    if (ua <= ub) {  // 0076DE81 jnbe 0x0076DE94
        Push(c, 0x4u);  // 0076DE83 push 0x04
        Push(c, 0x1u);  // 0076DE85 push 0x01
        c.ecx = c.esp + 0x28u;  // 0076DE87 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x0076DE90);  // 0076DE8B call 0x00015A90
        c.ebp = R32(c.esp + 0x20u);  // 0076DE90 mov ebp, [esp+0x20]
    }
    c.eax = R32(c.ebp);  // 0076DE94 mov eax, [ebp]
    Push(c, c.esi);  // 0076DE97 push esi
    Push(c, c.eax);  // 0076DE98 push eax
    CallAt(c, 0x0011DB20, 0x0076DE9E);  // 0076DE99 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0076DE9E add esp, 0x04
    if (c.eax == c.ebx) {  // 0076DEA3 jnz 0x0076DEAA
        c.eax = 0x922E94u;  // 0076DEA5 mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 0076DEAA push 0x555635D6
    c.ecx = c.eax;  // 0076DEAF mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0076DEB6);  // 0076DEB1 call 0x00458DA0
    c.ecx = c.eax;  // 0076DEB6 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0076DEBD);  // 0076DEB8 call 0x0011D600
    c.ecx = c.esp + 0x14u;  // 0076DEBD lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 0076DEC1 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x0076DECA);  // 0076DEC5 call 0x0011D640
    Push(c, 0x7FA40Cu);  // 0076DECA push 0x7FA40C
    c.ecx = c.esp + 0x18u;  // 0076DECF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0076DED8);  // 0076DED3 call 0x0011EB50
    ua = R32(c.esp + 0x28u); ub = c.ebx;
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 0076DEDC mov byte ptr [esp+0x34], 0x02
    if (ua <= ub) {  // 0076DEE1 jnbe 0x0076DEF4
        Push(c, 0x4u);  // 0076DEE3 push 0x04
        Push(c, 0x1u);  // 0076DEE5 push 0x01
        c.ecx = c.esp + 0x28u;  // 0076DEE7 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x0076DEF0);  // 0076DEEB call 0x00015A90
        c.ebp = R32(c.esp + 0x20u);  // 0076DEF0 mov ebp, [esp+0x20]
    }
    Push(c, c.ecx);  // 0076DEF4 push ecx
    c.eax = c.esp + 0x18u;  // 0076DEF5 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 0076DEF9 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0076DEFB mov [esp+0x1C], esp
    Push(c, c.eax);  // 0076DEFF push eax
    CallAt(c, 0x0011D5E0, 0x0076DF05);  // 0076DF00 call 0x0011D5E0
    c.ecx = R32(c.ebp);  // 0076DF05 mov ecx, [ebp]
    Push(c, c.ecx);  // 0076DF08 push ecx
    CallAt(c, R32(0x922C44u), 0x0076DF0F);  // 0076DF09 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0076DF0F add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0076DF12 lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 0076DF16 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x0076DF1F);  // 0076DF1A call 0x0011D640
    c.esp = c.esp - 0xCu;  // 0076DF1F sub esp, 0x0C
    c.ecx = c.esp;  // 0076DF22 mov ecx, esp
    c.edx = c.esp + 0x2Cu;  // 0076DF24 lea edx, [esp+0x2C]
    W32(c.esp + 0x24u, c.esp);  // 0076DF28 mov [esp+0x24], esp
    Push(c, c.edx);  // 0076DF2C push edx
    W32(c.ecx, c.ebx);  // 0076DF2D mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0076DF2F mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0076DF32 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x0076DF3A);  // 0076DF35 call 0x0045C270
    CallAt(c, 0x00135590, 0x0076DF3F);  // 0076DF3A call 0x00135590
    c.eax = R32(0x922078u);  // 0076DF3F mov eax, [0x00922078]
    c.esp = c.esp + 0xCu;  // 0076DF44 add esp, 0x0C
    if (c.eax != c.ebx) {  // 0076DF49 jz 0x0076DF50
        c.esi = c.eax + 0x4u;  // 0076DF4B lea esi, [eax+0x04]
        goto loc_0076DF52;  // 0076DF4E jmp 0x0076DF52
    }
    c.esi = 0u;  // 0076DF50 xor esi, esi
loc_0076DF52:
    c.edx = R32(c.esp + 0x44u);  // 0076DF52 mov edx, [esp+0x44]
    Push(c, c.ecx);  // 0076DF56 push ecx
    c.ecx = R32(0x922E84u);  // 0076DF57 mov ecx, [0x00922E84]
    W32(c.esp + 0x1Cu, c.esp);  // 0076DF5D mov [esp+0x1C], esp
    c.eax = c.esp;  // 0076DF61 mov eax, esp
    Push(c, c.edx);  // 0076DF63 push edx
    Push(c, c.ecx);  // 0076DF64 push ecx
    W32(c.eax, c.ecx);  // 0076DF65 mov [eax], ecx
    c.ecx = c.esp;  // 0076DF67 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0076DF69 mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 0076DF6D push 0x922E90
    CallAt(c, 0x0011D5E0, 0x0076DF77);  // 0076DF72 call 0x0011D5E0
    c.eax = c.esp + 0x20u;  // 0076DF77 lea eax, [esp+0x20]
    Push(c, 0x81BE24u);  // 0076DF7B push 0x81BE24
    Push(c, c.eax);  // 0076DF80 push eax
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 0076DF81 mov byte ptr [esp+0x48], 0x03
    CallAt(c, 0x0011D890, 0x0076DF8B);  // 0076DF86 call 0x0011D890
    c.ecx = R32(c.eax);  // 0076DF8B mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 0076DF8D add esp, 0x08
    Push(c, c.ecx);  // 0076DF90 push ecx
    c.esp = c.esp - 0xCu;  // 0076DF91 sub esp, 0x0C
    c.ecx = c.esp;  // 0076DF94 mov ecx, esp
    c.edx = c.esp + 0x3Cu;  // 0076DF96 lea edx, [esp+0x3C]
    W32(c.esp + 0x38u, c.esp);  // 0076DF9A mov [esp+0x38], esp
    Push(c, c.edx);  // 0076DF9E push edx
    W32(c.ecx, c.ebx);  // 0076DF9F mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0076DFA1 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0076DFA4 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x0076DFAC);  // 0076DFA7 call 0x0045C270
    Push(c, c.ecx);  // 0076DFAC push ecx
    c.ecx = R32(c.esi);  // 0076DFAD mov ecx, [esi]
    c.eax = c.esp;  // 0076DFAF mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0076DFB1 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 0076DFB5 mov [eax], ecx
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0076DFB7 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0076B990, 0x0076DFC0);  // 0076DFBB call 0x0076B990
    c.esp = c.esp + 0x14u;  // 0076DFC0 add esp, 0x14
    c.ecx = c.esp;  // 0076DFC3 mov ecx, esp
    c.edx = c.esp + 0x2Cu;  // 0076DFC5 lea edx, [esp+0x2C]
    W32(c.esp + 0x28u, c.esp);  // 0076DFC9 mov [esp+0x28], esp
    Push(c, c.edx);  // 0076DFCD push edx
    W32(c.ecx, c.ebx);  // 0076DFCE mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0076DFD0 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0076DFD3 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x0076DFDB);  // 0076DFD6 call 0x0045C270
    CallAt(c, 0x001354F0, 0x0076DFE0);  // 0076DFDB call 0x001354F0
    c.eax = R32(0x922078u);  // 0076DFE0 mov eax, [0x00922078]
    c.esp = c.esp + 0xCu;  // 0076DFE5 add esp, 0x0C
    if (c.eax != c.ebx) {  // 0076DFEA jz 0x0076DFF1
        c.esi = c.eax + 0x4u;  // 0076DFEC lea esi, [eax+0x04]
        goto loc_0076DFF3;  // 0076DFEF jmp 0x0076DFF3
    }
    c.esi = 0u;  // 0076DFF1 xor esi, esi
loc_0076DFF3:
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0076DFF3 mov al, byte ptr [0x00922ED0]
    c.ecx = c.esp + 0x13u;  // 0076DFF8 lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 0076DFFC push ecx
    Push(c, 0x922E84u);  // 0076DFFD push 0x922E84
    c.edx = c.esp + 0x4Cu;  // 0076E002 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0076E006 push edx
    Push(c, 0x922E90u);  // 0076E007 push 0x922E90
    W8(c.esp + 0x23u, uint8_t((c.eax & 0xFF)));  // 0076E00C mov byte ptr [esp+0x23], al
    c.eax = c.esp + 0x2Cu;  // 0076E010 lea eax, [esp+0x2C]
    Push(c, 0x81BE24u);  // 0076E014 push 0x81BE24
    Push(c, c.eax);  // 0076E019 push eax
    CallAt(c, 0x0011D890, 0x0076E01F);  // 0076E01A call 0x0011D890
    c.edx = R32(c.esi);  // 0076E01F mov edx, [esi]
    c.esp = c.esp + 0x8u;  // 0076E021 add esp, 0x08
    Push(c, c.eax);  // 0076E024 push eax
    c.ecx = c.esp + 0x34u;  // 0076E025 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0076E029 push ecx
    Push(c, c.ecx);  // 0076E02A push ecx
    c.eax = c.esp;  // 0076E02B mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0076E02D mov [esp+0x34], esp
    Push(c, 0x767770u);  // 0076E031 push 0x767770
    Push(c, c.ebx);  // 0076E036 push ebx
    Push(c, c.ebx);  // 0076E037 push ebx
    Push(c, c.ebx);  // 0076E038 push ebx
    Push(c, c.ebx);  // 0076E039 push ebx
    W32(c.eax, c.edx);  // 0076E03A mov [eax], edx
    CallAt(c, 0x0078B6D0, 0x0076E041);  // 0076E03C call 0x0078B6D0
    c.esp = c.esp + 0x2Cu;  // 0076E041 add esp, 0x2C
    c.eax = c.esp;  // 0076E044 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0076E046 mov [esp+0x48], esp
    W32(c.eax, c.ebx);  // 0076E04A mov [eax], ebx
    Push(c, c.ecx);  // 0076E04C push ecx
    c.eax = c.esp;  // 0076E04D mov eax, esp
    W32(c.eax, c.ebx);  // 0076E04F mov [eax], ebx
    ua = R32(c.esp + 0x30u); ub = c.ebx;
    W32(c.esp + 0x4Cu, c.esp);  // 0076E055 mov [esp+0x4C], esp
    if (ua <= ub) {  // 0076E059 jnbe 0x0076E06C
        Push(c, 0x4u);  // 0076E05B push 0x04
        Push(c, 0x1u);  // 0076E05D push 0x01
        c.ecx = c.esp + 0x30u;  // 0076E05F lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0076E068);  // 0076E063 call 0x00015A90
        c.ebp = R32(c.esp + 0x28u);  // 0076E068 mov ebp, [esp+0x28]
    }
    c.eax = c.esp + 0x24u;  // 0076E06C lea eax, [esp+0x24]
    Push(c, 0x7FADECu);  // 0076E070 push 0x7FADEC
    Push(c, c.eax);  // 0076E075 push eax
    CallAt(c, 0x0011D890, 0x0076E07B);  // 0076E076 call 0x0011D890
    c.ecx = R32(c.eax);  // 0076E07B mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 0076E07D add esp, 0x08
    Push(c, c.ecx);  // 0076E080 push ecx
    c.edx = c.esp + 0x24u;  // 0076E081 lea edx, [esp+0x24]
    Push(c, 0x83CE88u);  // 0076E085 push 0x83CE88
    Push(c, c.edx);  // 0076E08A push edx
    CallAt(c, 0x0011D890, 0x0076E090);  // 0076E08B call 0x0011D890
    c.eax = R32(c.eax);  // 0076E090 mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 0076E092 add esp, 0x08
    Push(c, c.eax);  // 0076E095 push eax
    Push(c, c.ecx);  // 0076E096 push ecx
    c.ecx = R32(c.ebp);  // 0076E097 mov ecx, [ebp]
    c.eax = c.esp;  // 0076E09A mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 0076E09C mov [esp+0x58], esp
    W32(c.eax, c.ecx);  // 0076E0A0 mov [eax], ecx
    CallAt(c, 0x0011E650, 0x0076E0A7);  // 0076E0A2 call 0x0011E650
    c.eax = R32(0x922078u);  // 0076E0A7 mov eax, [0x00922078]
    c.esp = c.esp + 0x14u;  // 0076E0AC add esp, 0x14
    if (c.eax != c.ebx) {  // 0076E0B1 jz 0x0076E0B8
        c.eax = c.eax + 0x4u;  // 0076E0B3 add eax, 0x04
        goto loc_0076E0BA;  // 0076E0B6 jmp 0x0076E0BA
    }
    c.eax = 0u;  // 0076E0B8 xor eax, eax
loc_0076E0BA:
    c.eax = R32(c.eax);  // 0076E0BA mov eax, [eax]
    Push(c, 0x7FEBB9C1u);  // 0076E0BC push 0x7FEBB9C1
    Push(c, c.eax);  // 0076E0C1 push eax
    CallAt(c, R32(0x9221A4u), 0x0076E0C8);  // 0076E0C2 call [0x009221A4]
    c.esi = R32(c.esp + 0x54u);  // 0076E0C8 mov esi, [esp+0x54]
    Push(c, c.esi);  // 0076E0CC push esi
    CallAt(c, R32(0x922574u), 0x0076E0D3);  // 0076E0CD call [0x00922574]
    c.edi = R32(c.esp + 0x5Cu);  // 0076E0D3 mov edi, [esp+0x5C]
    Push(c, c.edi);  // 0076E0D7 push edi
    CallAt(c, R32(0x922574u), 0x0076E0DE);  // 0076E0D8 call [0x00922574]
    Push(c, c.ebx);  // 0076E0DE push ebx
    Push(c, c.ebx);  // 0076E0DF push ebx
    Push(c, 0x3F800000u);  // 0076E0E0 push 0x3F800000
    Push(c, 0xC2B40000u);  // 0076E0E5 push 0xC2B40000
    Push(c, c.esi);  // 0076E0EA push esi
    CallAt(c, R32(0x9227B0u), 0x0076E0F1);  // 0076E0EB call [0x009227B0]
    Push(c, c.ebx);  // 0076E0F1 push ebx
    Push(c, c.ebx);  // 0076E0F2 push ebx
    Push(c, 0x3F800000u);  // 0076E0F3 push 0x3F800000
    Push(c, 0x42B40000u);  // 0076E0F8 push 0x42B40000
    Push(c, c.edi);  // 0076E0FD push edi
    CallAt(c, R32(0x9227B0u), 0x0076E104);  // 0076E0FE call [0x009227B0]
    c.esp = c.esp + 0x38u;  // 0076E104 add esp, 0x38
    Push(c, 0x7F62BCu);  // 0076E107 push 0x7F62BC
    c.ecx = c.esp + 0x48u;  // 0076E10C lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x0076E115);  // 0076E110 call 0x0011EB50
    Push(c, c.ebx);  // 0076E115 push ebx
    Push(c, c.ebx);  // 0076E116 push ebx
    Push(c, c.ebx);  // 0076E117 push ebx
    c.edx = c.esp + 0x50u;  // 0076E118 lea edx, [esp+0x50]
    Push(c, c.edx);  // 0076E11C push edx
    Push(c, c.esi);  // 0076E11D push esi
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 0076E11E mov byte ptr [esp+0x48], 0x04
    CallAt(c, R32(0x9221DCu), 0x0076E129);  // 0076E123 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0076E129 add esp, 0x14
    c.ecx = c.esp + 0x44u;  // 0076E12C lea ecx, [esp+0x44]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 0076E130 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x0076E139);  // 0076E134 call 0x0011D640
    Push(c, 0x7F62BCu);  // 0076E139 push 0x7F62BC
    c.ecx = c.esp + 0x48u;  // 0076E13E lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x0076E147);  // 0076E142 call 0x0011EB50
    Push(c, c.ebx);  // 0076E147 push ebx
    Push(c, c.ebx);  // 0076E148 push ebx
    Push(c, c.ebx);  // 0076E149 push ebx
    c.eax = c.esp + 0x50u;  // 0076E14A lea eax, [esp+0x50]
    Push(c, c.eax);  // 0076E14E push eax
    Push(c, c.edi);  // 0076E14F push edi
    W8(c.esp + 0x48u, uint8_t(0x5u));  // 0076E150 mov byte ptr [esp+0x48], 0x05
    CallAt(c, R32(0x9221DCu), 0x0076E15B);  // 0076E155 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0076E15B add esp, 0x14
    c.ecx = c.esp + 0x44u;  // 0076E15E lea ecx, [esp+0x44]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 0076E162 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x0076E16B);  // 0076E166 call 0x0011D640
    c.ecx = R32(c.esp + 0x48u);  // 0076E16B mov ecx, [esp+0x48]
    Push(c, 0x144597B5u);  // 0076E16F push 0x144597B5
    Push(c, c.ecx);  // 0076E174 push ecx
    CallAt(c, R32(0x9221A4u), 0x0076E17B);  // 0076E175 call [0x009221A4]
    c.eax = R32(0x922078u);  // 0076E17B mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 0076E180 add esp, 0x08
    if (c.eax != c.ebx) {  // 0076E185 jz 0x0076E18C
        c.eax = c.eax + 0x4u;  // 0076E187 add eax, 0x04
        goto loc_0076E18E;  // 0076E18A jmp 0x0076E18E
    }
    c.eax = 0u;  // 0076E18C xor eax, eax
loc_0076E18E:
    c.eax = R32(c.eax);  // 0076E18E mov eax, [eax]
    Push(c, 0xE3C64F9Bu);  // 0076E190 push 0xE3C64F9B
    Push(c, c.eax);  // 0076E195 push eax
    CallAt(c, R32(0x9221A4u), 0x0076E19C);  // 0076E196 call [0x009221A4]
    c.eax = R32(c.esp + 0x30u);  // 0076E19C mov eax, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 0076E1A0 add esp, 0x08
    if (c.eax <= c.ebx) {  // 0076E1A5 jnbe 0x0076E1B8
        Push(c, 0x4u);  // 0076E1A7 push 0x04
        Push(c, 0x1u);  // 0076E1A9 push 0x01
        c.ecx = c.esp + 0x28u;  // 0076E1AB lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x0076E1B4);  // 0076E1AF call 0x00015A90
        c.ebp = R32(c.esp + 0x20u);  // 0076E1B4 mov ebp, [esp+0x20]
    }
    c.eax = R32(c.ebp);  // 0076E1B8 mov eax, [ebp]
    Push(c, c.eax);  // 0076E1BB push eax
    CallAt(c, 0x0011DB20, 0x0076E1C1);  // 0076E1BC call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0076E1C1 add esp, 0x04
    if (c.eax == c.ebx) {  // 0076E1C6 jnz 0x0076E1CD
        c.eax = 0x922E94u;  // 0076E1C8 mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 0076E1CD push 0x555635D6
    c.ecx = c.eax;  // 0076E1D2 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0076E1D9);  // 0076E1D4 call 0x00458DA0
    c.esi = c.eax;  // 0076E1D9 mov esi, eax
    if (R32(c.esp + 0x28u) <= c.ebx) {  // 0076E1DF jnbe 0x0076E1F2
        Push(c, 0x4u);  // 0076E1E1 push 0x04
        Push(c, 0x1u);  // 0076E1E3 push 0x01
        c.ecx = c.esp + 0x28u;  // 0076E1E5 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x0076E1EE);  // 0076E1E9 call 0x00015A90
        c.ebp = R32(c.esp + 0x20u);  // 0076E1EE mov ebp, [esp+0x20]
    }
    Push(c, c.ecx);  // 0076E1F2 push ecx
    c.ecx = c.esp;  // 0076E1F3 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0076E1F5 mov [esp+0x48], esp
    Push(c, c.esi);  // 0076E1F9 push esi
    CallAt(c, 0x0011D5E0, 0x0076E1FF);  // 0076E1FA call 0x0011D5E0
    c.edx = R32(c.ebp);  // 0076E1FF mov edx, [ebp]
    Push(c, c.edx);  // 0076E202 push edx
    CallAt(c, R32(0x922C44u), 0x0076E209);  // 0076E203 call [0x00922C44]
    c.eax = R32(c.esp + 0x48u);  // 0076E209 mov eax, [esp+0x48]
    Push(c, c.eax);  // 0076E20D push eax
    CallAt(c, 0x0011DB20, 0x0076E213);  // 0076E20E call 0x0011DB20
    c.esi = c.eax;  // 0076E213 mov esi, eax
    c.esp = c.esp + 0xCu;  // 0076E215 add esp, 0x0C
    if (c.esi == c.ebx) {  // 0076E21A jnz 0x0076E221
        c.esi = 0x922E94u;  // 0076E21C mov esi, 0x922E94
    }
    Push(c, 0x4C202FDEu);  // 0076E221 push 0x4C202FDE
    c.ecx = c.esi;  // 0076E226 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0076E22D);  // 0076E228 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0076E22F jnz 0x0076E24C
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0076E231 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x44u, uint8_t((c.ecx & 0xFF)));  // 0076E237 mov byte ptr [esp+0x44], cl
        c.edx = R32(c.esp + 0x44u);  // 0076E23B mov edx, [esp+0x44]
        Push(c, c.edx);  // 0076E23F push edx
        Push(c, 0x4C202FDEu);  // 0076E240 push 0x4C202FDE
        c.ecx = c.esi;  // 0076E245 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0076E24C);  // 0076E247 call 0x0011EA10
    }
    Push(c, c.ebp);  // 0076E24C push ebp
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 0076E24D mov byte ptr [eax], bl
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0076E24F mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x002F5E10, 0x0076E25C);  // 0076E257 call 0x002F5E10
    c.ecx = R32(c.esp + 0x30u);  // 0076E25C mov ecx, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 0076E260 add esp, 0x04
    c.edi = Pop(c);  // 0076E263 pop edi
    c.esi = Pop(c);  // 0076E264 pop esi
    c.ebp = Pop(c);  // 0076E265 pop ebp
    W32(c.fs_base, c.ecx);  // 0076E266 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0076E26D pop ebx
    c.esp = c.esp + 0x28u;  // 0076E26E add esp, 0x28
    return Ret(c);  // 0076E271 ret
}

// BroLvl_buchholz_Ev3HouseChunks_WaitOnObjectLoop_7717B0 (007717B0): the texts buchholz_zone02, ev3_house_chunks, house6_door; calls ScriptString_FromText, Scr_WaitOnObject, ScriptString_Release, BroLvl_buchholz_CopyEntArrayByName, DynArray_Resize, ScrField_hce29c482, ScrIface_GetVec3_328, Scr_StartThread_ent_i_f_f_BUCHHOLZ_2, Scr_Free; the script interface's 0x922494, 0x922328, 0x922794, 0x9227A8, 0x922928, 0x922170; a loop; an SEH frame
void BroLvl_buchholz_Ev3HouseChunks_WaitOnObjectLoop_7717B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 007717B0 push 0xFFFFFFFF
    Push(c, 0x368829u);  // 007717B2 push 0x368829
    c.eax = R32(c.fs_base);  // 007717B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007717BD push eax
    W32(c.fs_base, c.esp);  // 007717BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xBCu;  // 007717C5 sub esp, 0xBC
    Push(c, c.ebx);  // 007717CB push ebx
    Push(c, c.ebp);  // 007717CC push ebp
    Push(c, c.esi);  // 007717CD push esi
    Push(c, c.edi);  // 007717CE push edi
    Push(c, 0x820EB4u);  // 007717CF push 0x820EB4
    c.ecx = c.esp + 0x24u;  // 007717D4 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x007717DD);  // 007717D8 call 0x0011EB50
    c.eax = c.esp + 0x20u;  // 007717DD lea eax, [esp+0x20]
    Push(c, c.eax);  // 007717E1 push eax
    W32(c.esp + 0xD8u, 0x0u);  // 007717E2 mov dword ptr [esp+0xD8], 0x00
    CallAt(c, R32(0x922494u), 0x007717F3);  // 007717ED call [0x00922494]
    Push(c, c.eax);  // 007717F3 push eax
    CallAt(c, 0x0011E780, 0x007717F9);  // 007717F4 call 0x0011E780
    c.esp = c.esp + 0x8u;  // 007717F9 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 007717FC lea ecx, [esp+0x20]
    W32(c.esp + 0xD4u, 0xFFFFFFFFu);  // 00771800 mov dword ptr [esp+0xD4], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00771810);  // 0077180B call 0x0011D640
    Push(c, c.ecx);  // 00771810 push ecx
    c.ecx = c.esp;  // 00771811 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00771813 mov [esp+0x24], esp
    Push(c, 0x820EA0u);  // 00771817 push 0x820EA0
    CallAt(c, 0x0011EB50, 0x00771821);  // 0077181C call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 00771821 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00771825 push ecx
    CallAt(c, 0x0076F8C0, 0x0077182B);  // 00771826 call 0x0076F8C0
    c.esp = c.esp + 0x8u;  // 0077182B add esp, 0x08
    c.ecx = R32(c.esp + 0x18u);  // 0077182E mov ecx, [esp+0x18]
    c.eax = 0u;  // 00771832 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 00771836 setnle al
    c.esi = 0x1u;  // 00771839 mov esi, 0x01
    W32(c.esp + 0xD4u, c.esi);  // 0077183E mov [esp+0xD4], esi
    W32(c.esp + 0x20u, c.ecx);  // 00771845 mov [esp+0x20], ecx
    if (c.eax == 0) goto loc_00771C99;  // 0077184B jz 0x00771C99
    c.edi = 0u;  // 00771851 xor edi, edi
    goto loc_00771860;  // 00771853 jmp 0x00771860
loc_00771855:
    c.ecx = R32(c.esp + 0x18u);  // 00771855 mov ecx, [esp+0x18]
    c.esp = c.esp;  // 00771859 lea esp, [esp]
loc_00771860:
    c.ebp = c.esi - 0x1u;  // 00771860 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 00771865 jnb 0x00771870
        c.edx = R32(c.esp + 0x10u);  // 00771867 mov edx, [esp+0x10]
        c.eax = c.edi + c.edx * 1;  // 0077186B lea eax, [edi+edx*1]
        goto loc_00771885;  // 0077186E jmp 0x00771885
    }
    c.eax = c.esi + 0x3u;  // 00771870 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00771873 push eax
    Push(c, c.esi);  // 00771874 push esi
    c.ecx = c.esp + 0x18u;  // 00771875 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x0077187E);  // 00771879 call 0x00015A90
    c.ecx = R32(c.esp + 0x10u);  // 0077187E mov ecx, [esp+0x10]
    c.eax = c.edi + c.ecx * 1;  // 00771882 lea eax, [edi+ecx*1]
loc_00771885:
    c.edx = R32(c.eax);  // 00771885 mov edx, [eax]
    Push(c, c.ecx);  // 00771887 push ecx
    c.ecx = c.esp;  // 00771888 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0077188A mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 0077188E mov [ecx], edx
    CallAt(c, 0x0018F890, 0x00771895);  // 00771890 call 0x0018F890
    c.ecx = R32(c.eax);  // 00771895 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00771897 add esp, 0x04
    if (c.ecx != 0x1u) goto loc_00771977;  // 0077189D jnz 0x00771977
    c.eax = c.esp + 0x84u;  // 007718A3 lea eax, [esp+0x84]
    Push(c, 0x6545E59u);  // 007718AA push 0x6545E59
    Push(c, c.eax);  // 007718AF push eax
    CallAt(c, R32(0x922328u), 0x007718B6);  // 007718B0 call [0x00922328]
    c.ecx = R32(c.eax);  // 007718B6 mov ecx, [eax]
    W32(c.esp + 0x68u, c.ecx);  // 007718B8 mov [esp+0x68], ecx
    c.edx = R32(c.eax + 0x4u);  // 007718BC mov edx, [eax+0x04]
    W32(c.esp + 0x6Cu, c.edx);  // 007718BF mov [esp+0x6C], edx
    c.eax = R32(c.eax + 0x8u);  // 007718C3 mov eax, [eax+0x08]
    W32(c.esp + 0x70u, c.eax);  // 007718C6 mov [esp+0x70], eax
    c.eax = R32(c.esp + 0x20u);  // 007718CA mov eax, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 007718CE add esp, 0x08
    if (c.ebp < c.eax) {  // 007718D3 jnb 0x007718DE
        c.ecx = R32(c.esp + 0x10u);  // 007718D5 mov ecx, [esp+0x10]
        c.eax = c.edi + c.ecx * 1;  // 007718D9 lea eax, [edi+ecx*1]
        goto loc_007718F2;  // 007718DC jmp 0x007718F2
    }
    c.edx = c.esi + 0x3u;  // 007718DE lea edx, [esi+0x03]
    Push(c, c.edx);  // 007718E1 push edx
    Push(c, c.esi);  // 007718E2 push esi
    c.ecx = c.esp + 0x18u;  // 007718E3 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x007718EC);  // 007718E7 call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 007718EC mov eax, [esp+0x10]
    c.eax = c.eax + c.edi;  // 007718F0 add eax, edi
loc_007718F2:
    c.eax = R32(c.eax);  // 007718F2 mov eax, [eax]
    Push(c, 0x0u);  // 007718F4 push 0x00
    Push(c, 0x0u);  // 007718F6 push 0x00
    Push(c, 0x3DCCCCCDu);  // 007718F8 push 0x3DCCCCCD
    c.ecx = c.esp + 0x6Cu;  // 007718FD lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 00771901 push ecx
    Push(c, c.eax);  // 00771902 push eax
    CallAt(c, R32(0x922794u), 0x00771909);  // 00771903 call [0x00922794]
    c.edx = c.esp + 0x80u;  // 00771909 lea edx, [esp+0x80]
    Push(c, 0x6541A6Du);  // 00771910 push 0x6541A6D
    Push(c, c.edx);  // 00771915 push edx
    CallAt(c, R32(0x922328u), 0x0077191C);  // 00771916 call [0x00922328]
    c.ecx = R32(c.eax);  // 0077191C mov ecx, [eax]
    W32(c.esp + 0x58u, c.ecx);  // 0077191E mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x4u);  // 00771922 mov edx, [eax+0x04]
    W32(c.esp + 0x5Cu, c.edx);  // 00771925 mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x8u);  // 00771929 mov eax, [eax+0x08]
    W32(c.esp + 0x60u, c.eax);  // 0077192C mov [esp+0x60], eax
    c.eax = R32(c.esp + 0x34u);  // 00771930 mov eax, [esp+0x34]
    c.esp = c.esp + 0x1Cu;  // 00771934 add esp, 0x1C
    if (c.ebp < c.eax) {  // 00771939 jnb 0x00771944
        c.ecx = R32(c.esp + 0x10u);  // 0077193B mov ecx, [esp+0x10]
        c.eax = c.edi + c.ecx * 1;  // 0077193F lea eax, [edi+ecx*1]
        goto loc_00771958;  // 00771942 jmp 0x00771958
    }
    c.edx = c.esi + 0x3u;  // 00771944 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00771947 push edx
    Push(c, c.esi);  // 00771948 push esi
    c.ecx = c.esp + 0x18u;  // 00771949 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00771952);  // 0077194D call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 00771952 mov eax, [esp+0x10]
    c.eax = c.eax + c.edi;  // 00771956 add eax, edi
loc_00771958:
    c.eax = R32(c.eax);  // 00771958 mov eax, [eax]
    Push(c, 0x0u);  // 0077195A push 0x00
    Push(c, 0x0u);  // 0077195C push 0x00
    Push(c, 0x3DCCCCCDu);  // 0077195E push 0x3DCCCCCD
    c.ecx = c.esp + 0x48u;  // 00771963 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00771967 push ecx
    Push(c, c.eax);  // 00771968 push eax
    CallAt(c, R32(0x9227A8u), 0x0077196F);  // 00771969 call [0x009227A8]
    c.esp = c.esp + 0x14u;  // 0077196F add esp, 0x14
    goto loc_00771C7F;  // 00771972 jmp 0x00771C7F
loc_00771977:
    if (c.ebp < R32(c.esp + 0x18u)) {  // 0077197B jnb 0x00771986
        c.edx = R32(c.esp + 0x10u);  // 0077197D mov edx, [esp+0x10]
        c.eax = c.edi + c.edx * 1;  // 00771981 lea eax, [edi+edx*1]
        goto loc_0077199B;  // 00771984 jmp 0x0077199B
    }
    c.eax = c.esi + 0x3u;  // 00771986 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00771989 push eax
    Push(c, c.esi);  // 0077198A push esi
    c.ecx = c.esp + 0x18u;  // 0077198B lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00771994);  // 0077198F call 0x00015A90
    c.ecx = R32(c.esp + 0x10u);  // 00771994 mov ecx, [esp+0x10]
    c.eax = c.edi + c.ecx * 1;  // 00771998 lea eax, [edi+ecx*1]
loc_0077199B:
    c.edx = R32(c.eax);  // 0077199B mov edx, [eax]
    Push(c, c.ecx);  // 0077199D push ecx
    c.ecx = c.esp;  // 0077199E mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 007719A0 mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 007719A4 mov [ecx], edx
    CallAt(c, 0x0018F890, 0x007719AB);  // 007719A6 call 0x0018F890
    c.ecx = R32(c.eax);  // 007719AB mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 007719AD add esp, 0x04
    if (c.ecx != 0x2u) goto loc_00771A8D;  // 007719B3 jnz 0x00771A8D
    c.eax = c.esp + 0xB4u;  // 007719B9 lea eax, [esp+0xB4]
    Push(c, 0x6645E59u);  // 007719C0 push 0x6645E59
    Push(c, c.eax);  // 007719C5 push eax
    CallAt(c, R32(0x922328u), 0x007719CC);  // 007719C6 call [0x00922328]
    c.ecx = R32(c.eax);  // 007719CC mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 007719CE mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 007719D2 mov edx, [eax+0x04]
    W32(c.esp + 0x60u, c.edx);  // 007719D5 mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 007719D9 mov eax, [eax+0x08]
    W32(c.esp + 0x64u, c.eax);  // 007719DC mov [esp+0x64], eax
    c.eax = R32(c.esp + 0x20u);  // 007719E0 mov eax, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 007719E4 add esp, 0x08
    if (c.ebp < c.eax) {  // 007719E9 jnb 0x007719F4
        c.ecx = R32(c.esp + 0x10u);  // 007719EB mov ecx, [esp+0x10]
        c.eax = c.edi + c.ecx * 1;  // 007719EF lea eax, [edi+ecx*1]
        goto loc_00771A08;  // 007719F2 jmp 0x00771A08
    }
    c.edx = c.esi + 0x3u;  // 007719F4 lea edx, [esi+0x03]
    Push(c, c.edx);  // 007719F7 push edx
    Push(c, c.esi);  // 007719F8 push esi
    c.ecx = c.esp + 0x18u;  // 007719F9 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00771A02);  // 007719FD call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 00771A02 mov eax, [esp+0x10]
    c.eax = c.eax + c.edi;  // 00771A06 add eax, edi
loc_00771A08:
    c.eax = R32(c.eax);  // 00771A08 mov eax, [eax]
    Push(c, 0x0u);  // 00771A0A push 0x00
    Push(c, 0x0u);  // 00771A0C push 0x00
    Push(c, 0x3DCCCCCDu);  // 00771A0E push 0x3DCCCCCD
    c.ecx = c.esp + 0x60u;  // 00771A13 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 00771A17 push ecx
    Push(c, c.eax);  // 00771A18 push eax
    CallAt(c, R32(0x922794u), 0x00771A1F);  // 00771A19 call [0x00922794]
    c.edx = c.esp + 0xB0u;  // 00771A1F lea edx, [esp+0xB0]
    Push(c, 0x6641A6Du);  // 00771A26 push 0x6641A6D
    Push(c, c.edx);  // 00771A2B push edx
    CallAt(c, R32(0x922328u), 0x00771A32);  // 00771A2C call [0x00922328]
    c.ecx = R32(c.eax);  // 00771A32 mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 00771A34 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00771A38 mov edx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 00771A3B mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 00771A3F mov eax, [eax+0x08]
    W32(c.esp + 0x54u, c.eax);  // 00771A42 mov [esp+0x54], eax
    c.eax = R32(c.esp + 0x34u);  // 00771A46 mov eax, [esp+0x34]
    c.esp = c.esp + 0x1Cu;  // 00771A4A add esp, 0x1C
    if (c.ebp < c.eax) {  // 00771A4F jnb 0x00771A5A
        c.ecx = R32(c.esp + 0x10u);  // 00771A51 mov ecx, [esp+0x10]
        c.eax = c.edi + c.ecx * 1;  // 00771A55 lea eax, [edi+ecx*1]
        goto loc_00771A6E;  // 00771A58 jmp 0x00771A6E
    }
    c.edx = c.esi + 0x3u;  // 00771A5A lea edx, [esi+0x03]
    Push(c, c.edx);  // 00771A5D push edx
    Push(c, c.esi);  // 00771A5E push esi
    c.ecx = c.esp + 0x18u;  // 00771A5F lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00771A68);  // 00771A63 call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 00771A68 mov eax, [esp+0x10]
    c.eax = c.eax + c.edi;  // 00771A6C add eax, edi
loc_00771A6E:
    c.eax = R32(c.eax);  // 00771A6E mov eax, [eax]
    Push(c, 0x0u);  // 00771A70 push 0x00
    Push(c, 0x0u);  // 00771A72 push 0x00
    Push(c, 0x3DCCCCCDu);  // 00771A74 push 0x3DCCCCCD
    c.ecx = c.esp + 0x3Cu;  // 00771A79 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00771A7D push ecx
    Push(c, c.eax);  // 00771A7E push eax
    CallAt(c, R32(0x9227A8u), 0x00771A85);  // 00771A7F call [0x009227A8]
    c.esp = c.esp + 0x14u;  // 00771A85 add esp, 0x14
    goto loc_00771C7F;  // 00771A88 jmp 0x00771C7F
loc_00771A8D:
    if (c.ebp < R32(c.esp + 0x18u)) {  // 00771A91 jnb 0x00771A9C
        c.edx = R32(c.esp + 0x10u);  // 00771A93 mov edx, [esp+0x10]
        c.eax = c.edi + c.edx * 1;  // 00771A97 lea eax, [edi+edx*1]
        goto loc_00771AB1;  // 00771A9A jmp 0x00771AB1
    }
    c.eax = c.esi + 0x3u;  // 00771A9C lea eax, [esi+0x03]
    Push(c, c.eax);  // 00771A9F push eax
    Push(c, c.esi);  // 00771AA0 push esi
    c.ecx = c.esp + 0x18u;  // 00771AA1 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00771AAA);  // 00771AA5 call 0x00015A90
    c.ecx = R32(c.esp + 0x10u);  // 00771AAA mov ecx, [esp+0x10]
    c.eax = c.edi + c.ecx * 1;  // 00771AAE lea eax, [edi+ecx*1]
loc_00771AB1:
    c.edx = R32(c.eax);  // 00771AB1 mov edx, [eax]
    Push(c, c.ecx);  // 00771AB3 push ecx
    c.ecx = c.esp;  // 00771AB4 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00771AB6 mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 00771ABA mov [ecx], edx
    CallAt(c, 0x0018F890, 0x00771AC1);  // 00771ABC call 0x0018F890
    c.ecx = R32(c.eax);  // 00771AC1 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00771AC3 add esp, 0x04
    if (c.ecx != 0x3u) goto loc_00771BA0;  // 00771AC9 jnz 0x00771BA0
    c.eax = c.esp + 0x78u;  // 00771ACF lea eax, [esp+0x78]
    Push(c, 0x6745E59u);  // 00771AD3 push 0x6745E59
    Push(c, c.eax);  // 00771AD8 push eax
    CallAt(c, R32(0x922328u), 0x00771ADF);  // 00771AD9 call [0x00922328]
    c.ecx = R32(c.eax);  // 00771ADF mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 00771AE1 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x4u);  // 00771AE5 mov edx, [eax+0x04]
    W32(c.esp + 0x54u, c.edx);  // 00771AE8 mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 00771AEC mov eax, [eax+0x08]
    W32(c.esp + 0x58u, c.eax);  // 00771AEF mov [esp+0x58], eax
    c.eax = R32(c.esp + 0x20u);  // 00771AF3 mov eax, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 00771AF7 add esp, 0x08
    if (c.ebp < c.eax) {  // 00771AFC jnb 0x00771B07
        c.ecx = R32(c.esp + 0x10u);  // 00771AFE mov ecx, [esp+0x10]
        c.eax = c.edi + c.ecx * 1;  // 00771B02 lea eax, [edi+ecx*1]
        goto loc_00771B1B;  // 00771B05 jmp 0x00771B1B
    }
    c.edx = c.esi + 0x3u;  // 00771B07 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00771B0A push edx
    Push(c, c.esi);  // 00771B0B push esi
    c.ecx = c.esp + 0x18u;  // 00771B0C lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00771B15);  // 00771B10 call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 00771B15 mov eax, [esp+0x10]
    c.eax = c.eax + c.edi;  // 00771B19 add eax, edi
loc_00771B1B:
    c.eax = R32(c.eax);  // 00771B1B mov eax, [eax]
    Push(c, 0x0u);  // 00771B1D push 0x00
    Push(c, 0x0u);  // 00771B1F push 0x00
    Push(c, 0x3DCCCCCDu);  // 00771B21 push 0x3DCCCCCD
    c.ecx = c.esp + 0x54u;  // 00771B26 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 00771B2A push ecx
    Push(c, c.eax);  // 00771B2B push eax
    CallAt(c, R32(0x922794u), 0x00771B32);  // 00771B2C call [0x00922794]
    c.edx = c.esp + 0xA4u;  // 00771B32 lea edx, [esp+0xA4]
    Push(c, 0x6741A6Du);  // 00771B39 push 0x6741A6D
    Push(c, c.edx);  // 00771B3E push edx
    CallAt(c, R32(0x922328u), 0x00771B45);  // 00771B3F call [0x00922328]
    c.ecx = R32(c.eax);  // 00771B45 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 00771B47 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 00771B4B mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 00771B4E mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 00771B52 mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.eax);  // 00771B55 mov [esp+0x48], eax
    c.eax = R32(c.esp + 0x34u);  // 00771B59 mov eax, [esp+0x34]
    c.esp = c.esp + 0x1Cu;  // 00771B5D add esp, 0x1C
    if (c.ebp < c.eax) {  // 00771B62 jnb 0x00771B6D
        c.ecx = R32(c.esp + 0x10u);  // 00771B64 mov ecx, [esp+0x10]
        c.eax = c.edi + c.ecx * 1;  // 00771B68 lea eax, [edi+ecx*1]
        goto loc_00771B81;  // 00771B6B jmp 0x00771B81
    }
    c.edx = c.esi + 0x3u;  // 00771B6D lea edx, [esi+0x03]
    Push(c, c.edx);  // 00771B70 push edx
    Push(c, c.esi);  // 00771B71 push esi
    c.ecx = c.esp + 0x18u;  // 00771B72 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00771B7B);  // 00771B76 call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 00771B7B mov eax, [esp+0x10]
    c.eax = c.eax + c.edi;  // 00771B7F add eax, edi
loc_00771B81:
    c.eax = R32(c.eax);  // 00771B81 mov eax, [eax]
    Push(c, 0x0u);  // 00771B83 push 0x00
    Push(c, 0x0u);  // 00771B85 push 0x00
    Push(c, 0x3DCCCCCDu);  // 00771B87 push 0x3DCCCCCD
    c.ecx = c.esp + 0x30u;  // 00771B8C lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00771B90 push ecx
    Push(c, c.eax);  // 00771B91 push eax
    CallAt(c, R32(0x9227A8u), 0x00771B98);  // 00771B92 call [0x009227A8]
    c.esp = c.esp + 0x14u;  // 00771B98 add esp, 0x14
    goto loc_00771C7F;  // 00771B9B jmp 0x00771C7F
loc_00771BA0:
    if (c.ebp < R32(c.esp + 0x18u)) {  // 00771BA4 jnb 0x00771BAF
        c.edx = R32(c.esp + 0x10u);  // 00771BA6 mov edx, [esp+0x10]
        c.eax = c.edi + c.edx * 1;  // 00771BAA lea eax, [edi+edx*1]
        goto loc_00771BC4;  // 00771BAD jmp 0x00771BC4
    }
    c.eax = c.esi + 0x3u;  // 00771BAF lea eax, [esi+0x03]
    Push(c, c.eax);  // 00771BB2 push eax
    Push(c, c.esi);  // 00771BB3 push esi
    c.ecx = c.esp + 0x18u;  // 00771BB4 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00771BBD);  // 00771BB8 call 0x00015A90
    c.ecx = R32(c.esp + 0x10u);  // 00771BBD mov ecx, [esp+0x10]
    c.eax = c.edi + c.ecx * 1;  // 00771BC1 lea eax, [edi+ecx*1]
loc_00771BC4:
    c.edx = R32(c.eax);  // 00771BC4 mov edx, [eax]
    Push(c, c.ecx);  // 00771BC6 push ecx
    c.ecx = c.esp;  // 00771BC7 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00771BC9 mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 00771BCD mov [ecx], edx
    CallAt(c, 0x0018F890, 0x00771BD4);  // 00771BCF call 0x0018F890
    c.ecx = R32(c.eax);  // 00771BD4 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00771BD6 add esp, 0x04
    if (c.ecx != 0x4u) goto loc_00771C7F;  // 00771BDC jnz 0x00771C7F
    if (c.ebp < R32(c.esp + 0x18u)) {  // 00771BE6 jnb 0x00771BF1
        c.eax = R32(c.esp + 0x10u);  // 00771BE8 mov eax, [esp+0x10]
        c.ebx = c.edi + c.eax * 1;  // 00771BEC lea ebx, [edi+eax*1]
        goto loc_00771C06;  // 00771BEF jmp 0x00771C06
    }
    c.ecx = c.esi + 0x3u;  // 00771BF1 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00771BF4 push ecx
    Push(c, c.esi);  // 00771BF5 push esi
    c.ecx = c.esp + 0x18u;  // 00771BF6 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00771BFF);  // 00771BFA call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00771BFF mov edx, [esp+0x10]
    c.ebx = c.edi + c.edx * 1;  // 00771C03 lea ebx, [edi+edx*1]
loc_00771C06:
    c.eax = 0x6045E59u;  // 00771C06 mov eax, 0x6045E59
    Push(c, c.eax);  // 00771C0B push eax
    c.eax = c.esp + 0xACu;  // 00771C0C lea eax, [esp+0xAC]
    Push(c, c.eax);  // 00771C13 push eax
    CallAt(c, 0x0011B390, 0x00771C19);  // 00771C14 call 0x0011B390
    c.ecx = R32(c.ebx);  // 00771C19 mov ecx, [ebx]
    Push(c, 0x0u);  // 00771C1B push 0x00
    Push(c, 0x0u);  // 00771C1D push 0x00
    Push(c, 0x3DCCCCCDu);  // 00771C1F push 0x3DCCCCCD
    Push(c, c.eax);  // 00771C24 push eax
    Push(c, c.ecx);  // 00771C25 push ecx
    CallAt(c, R32(0x922794u), 0x00771C2C);  // 00771C26 call [0x00922794]
    c.eax = R32(c.esp + 0x34u);  // 00771C2C mov eax, [esp+0x34]
    c.esp = c.esp + 0x1Cu;  // 00771C30 add esp, 0x1C
    ua = c.ebp; ub = c.eax;
    c.ebx = 0x6041A6Du;  // 00771C35 mov ebx, 0x6041A6D
    if (ua < ub) {  // 00771C3A jnb 0x00771C45
        c.ecx = R32(c.esp + 0x10u);  // 00771C3C mov ecx, [esp+0x10]
        c.ebp = c.edi + c.ecx * 1;  // 00771C40 lea ebp, [edi+ecx*1]
        goto loc_00771C5A;  // 00771C43 jmp 0x00771C5A
    }
    c.edx = c.esi + 0x3u;  // 00771C45 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00771C48 push edx
    Push(c, c.esi);  // 00771C49 push esi
    c.ecx = c.esp + 0x18u;  // 00771C4A lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00771C53);  // 00771C4E call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 00771C53 mov eax, [esp+0x10]
    c.ebp = c.edi + c.eax * 1;  // 00771C57 lea ebp, [edi+eax*1]
loc_00771C5A:
    c.ecx = c.esp + 0xC0u;  // 00771C5A lea ecx, [esp+0xC0]
    Push(c, c.ebx);  // 00771C61 push ebx
    Push(c, c.ecx);  // 00771C62 push ecx
    CallAt(c, 0x0011B390, 0x00771C68);  // 00771C63 call 0x0011B390
    c.ebp = R32(c.ebp);  // 00771C68 mov ebp, [ebp]
    Push(c, 0x0u);  // 00771C6B push 0x00
    Push(c, 0x0u);  // 00771C6D push 0x00
    Push(c, 0x3DCCCCCDu);  // 00771C6F push 0x3DCCCCCD
    Push(c, c.eax);  // 00771C74 push eax
    Push(c, c.ebp);  // 00771C75 push ebp
    CallAt(c, R32(0x9227A8u), 0x00771C7C);  // 00771C76 call [0x009227A8]
    c.esp = c.esp + 0x1Cu;  // 00771C7C add esp, 0x1C
loc_00771C7F:
    c.ebx = R32(c.esp + 0x20u);  // 00771C7F mov ebx, [esp+0x20]
    c.esi = c.esi + 1u;  // 00771C83 inc esi
    c.eax = 0u;  // 00771C84 xor eax, eax
    c.edi = c.edi + 0x4u;  // 00771C86 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00771C89 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ebx)) ? 1u : 0u);  // 00771C8E setl al
    if (c.eax != 0) goto loc_00771855;  // 00771C93 jnz 0x00771855
loc_00771C99:
    LoadSS(c, 0, R32(0x83EBF8u));  // 00771C99 movss xmm0, dword ptr [0x0083EBF8]
    Push(c, c.ecx);  // 00771CA1 push ecx
    W32(c.esp + 0x20u, c.esp);  // 00771CA2 mov [esp+0x20], esp
    c.eax = c.esp;  // 00771CA6 mov eax, esp
    Push(c, c.ecx);  // 00771CA8 push ecx
    c.ecx = c.esp;  // 00771CA9 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00771CAB mov [esp+0x24], esp
    Push(c, 0x820E94u);  // 00771CAF push 0x820E94
    W32(c.eax, c.xmm[0].u[0]);  // 00771CB4 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00771CBD);  // 00771CB8 call 0x0011EB50
    CallAt(c, 0x0076D940, 0x00771CC2);  // 00771CBD call 0x0076D940
    c.eax = R32(0x922078u);  // 00771CC2 mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 00771CC7 add esp, 0x08
    if (c.eax != 0) {  // 00771CCC jz 0x00771CD5
        c.eax = c.eax + 0x4u;  // 00771CCE add eax, 0x04
        c.ecx = c.eax;  // 00771CD1 mov ecx, eax
        goto loc_00771CD9;  // 00771CD3 jmp 0x00771CD9
    }
    c.eax = 0u;  // 00771CD5 xor eax, eax
    c.ecx = 0u;  // 00771CD7 xor ecx, ecx
loc_00771CD9:
    c.esi = R32(c.eax);  // 00771CD9 mov esi, [eax]
    c.edi = R32(c.ecx);  // 00771CDB mov edi, [ecx]
    Push(c, 0xCu);  // 00771CDD push 0x0C
    CallAt(c, R32(0x922928u), 0x00771CE5);  // 00771CDF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00771CE5 add esp, 0x04
    if (c.eax != 0) {  // 00771CEA jz 0x00771CFE
        W32(c.eax, 0x7F5BA0u);  // 00771CEC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7717B0u);  // 00771CF2 mov dword ptr [eax+0x04], 0x7717B0
        W32(c.eax + 0x8u, c.esi);  // 00771CF9 mov [eax+0x08], esi
        goto loc_00771D00;  // 00771CFC jmp 0x00771D00
    }
    c.eax = 0u;  // 00771CFE xor eax, eax
loc_00771D00:
    Push(c, c.eax);  // 00771D00 push eax
    Push(c, 0x281EA358u);  // 00771D01 push 0x281EA358
    Push(c, c.edi);  // 00771D06 push edi
    Push(c, c.esi);  // 00771D07 push esi
    Push(c, 0x0u);  // 00771D08 push 0x00
    Push(c, 0x0u);  // 00771D0A push 0x00
    Push(c, 0x0u);  // 00771D0C push 0x00
    CallAt(c, R32(0x922170u), 0x00771D14);  // 00771D0E call [0x00922170]
    c.eax = R32(c.esp + 0x2Cu);  // 00771D14 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x1Cu;  // 00771D18 add esp, 0x1C
    ua = c.eax;
    W32(c.esp + 0xD4u, 0xFFFFFFFFu);  // 00771D1D mov dword ptr [esp+0xD4], 0xFFFFFFFF
    if (ua != 0) {  // 00771D28 jz 0x00771D33
        Push(c, c.eax);  // 00771D2A push eax
        CallAt(c, 0x002F5E10, 0x00771D30);  // 00771D2B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00771D30 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xCCu);  // 00771D33 mov ecx, [esp+0xCC]
    c.edi = Pop(c);  // 00771D3A pop edi
    c.esi = Pop(c);  // 00771D3B pop esi
    c.ebp = Pop(c);  // 00771D3C pop ebp
    W32(c.fs_base, c.ecx);  // 00771D3D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00771D44 pop ebx
    c.esp = c.esp + 0xC8u;  // 00771D45 add esp, 0xC8
    return Ret(c);  // 00771D4B ret
}

// BroLvl_buchholz_SpawnAndFollowPath_WaitNotify_77D970 (0077D970): the texts finished spawning, _spawned, open_door, open_shutters, follow_path, follow_path_nowait; calls ScrField_h02d62a20_IsDefined, ScrField_h02d62a20, ScrWait_NotifyName, ScrField_262A34CE_BUCHHOLZ, ScrHandle_GetString2C18, ScrIface_Jump9E8, ScriptKeyTable_GetString, ScriptString_Assign, ScriptString_Release, ScrField_C80D9FF0_BUCHHOLZ, BroLvl_buchholz_HashMapFindRecord, ScriptString_ConcatText, ScriptString_Copy, Scr_AddThreadImport, ScrField_0F0525ED_BUCHHOLZ, ScrHandle_GetString2C28, ScriptString_Equals, ScrField_script_waittill, Scr_HashScriptString, Scr_StartThread_ent_hash_PROLOGUE, ScrHandle_GetString2B48, Scr_StartThread_ent_str_f_KASSPASS, HashMap_Index_BUCHHOLZ_13; the script interface's 0x922B88, 0x922B8C, 0x922518, 0x922520, 0x922214, 0x922C1C, 0x922D24, 0x922DF4, 0x9223A0, 0x922928, 0x922170; an SEH frame
void BroLvl_buchholz_SpawnAndFollowPath_WaitNotify_77D970(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0077D970 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0077D976 push 0xFFFFFFFF
    Push(c, 0x368E46u);  // 0077D978 push 0x368E46
    Push(c, c.eax);  // 0077D97D push eax
    W32(c.fs_base, c.esp);  // 0077D97E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0077D985 sub esp, 0x0C
    Push(c, c.ebx);  // 0077D988 push ebx
    c.ebx = R32(c.esp + 0x2Cu);  // 0077D989 mov ebx, [esp+0x2C]
    ua = (c.ebx & 0xFF); ub = 0x2u;
    Push(c, c.esi);  // 0077D990 push esi
    Push(c, c.edi);  // 0077D991 push edi
    c.edi = R32(c.esp + 0x30u);  // 0077D992 mov edi, [esp+0x30]
    if ((ua & ub) != 0) {  // 0077D996 jz 0x0077D9AB
        Push(c, c.edi);  // 0077D998 push edi
        CallAt(c, R32(0x922B88u), 0x0077D99F);  // 0077D999 call [0x00922B88]
        c.eax = c.eax + 1u;  // 0077D99F inc eax
        Push(c, c.eax);  // 0077D9A0 push eax
        Push(c, c.edi);  // 0077D9A1 push edi
        CallAt(c, R32(0x922B8Cu), 0x0077D9A8);  // 0077D9A2 call [0x00922B8C]
        c.esp = c.esp + 0xCu;  // 0077D9A8 add esp, 0x0C
    }
    Push(c, c.edi);  // 0077D9AB push edi
    CallAt(c, R32(0x922B88u), 0x0077D9B2);  // 0077D9AC call [0x00922B88]
    c.esp = c.esp + 0x4u;  // 0077D9B2 add esp, 0x04
    if (c.eax == 0) goto loc_0077DE4B;  // 0077D9B7 jz 0x0077DE4B
    if (((c.ebx & 0xFF) & 0x8u) != 0) goto loc_0077DA00;  // 0077D9C0 jnz 0x0077DA00
    Push(c, c.ecx);  // 0077D9C2 push ecx
    c.eax = c.esp;  // 0077D9C3 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0077D9C5 mov [esp+0x38], esp
    W32(c.eax, c.edi);  // 0077D9C9 mov [eax], edi
    c.eax = c.esp + 0x38u;  // 0077D9CB lea eax, [esp+0x38]
    Push(c, c.eax);  // 0077D9CF push eax
    CallAt(c, 0x00191380, 0x0077D9D5);  // 0077D9D0 call 0x00191380
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0077D9D5 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0077D9D7 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 0077D9DC jz 0x0077D9F5
        Push(c, c.ecx);  // 0077D9DE push ecx
        c.eax = c.esp;  // 0077D9DF mov eax, esp
        W32(c.esp + 0x38u, c.esp);  // 0077D9E1 mov [esp+0x38], esp
        W32(c.eax, c.edi);  // 0077D9E5 mov [eax], edi
        CallAt(c, 0x00191340, 0x0077D9EC);  // 0077D9E7 call 0x00191340
        c.ecx = R32(c.eax);  // 0077D9EC mov ecx, [eax]
        c.esp = c.esp + 0x4u;  // 0077D9EE add esp, 0x04
        if (c.ecx != 0) goto loc_0077DA00;  // 0077D9F3 jnz 0x0077DA00
    }
    Push(c, 0x0u);  // 0077D9F5 push 0x00
    Push(c, c.edi);  // 0077D9F7 push edi
    CallAt(c, R32(0x922518u), 0x0077D9FE);  // 0077D9F8 call [0x00922518]
    goto loc_0077DA09;  // 0077D9FE jmp 0x0077DA09
loc_0077DA00:
    Push(c, 0x0u);  // 0077DA00 push 0x00
    Push(c, c.edi);  // 0077DA02 push edi
    CallAt(c, R32(0x922520u), 0x0077DA09);  // 0077DA03 call [0x00922520]
loc_0077DA09:
    c.esi = c.eax;  // 0077DA09 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0077DA0B add esp, 0x08
    Push(c, c.esi);  // 0077DA0E push esi
    W32(c.esp + 0x38u, c.esi);  // 0077DA0F mov [esp+0x38], esi
    CallAt(c, R32(0x922214u), 0x0077DA19);  // 0077DA13 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0077DA19 add esp, 0x04
    if (c.eax == 0) goto loc_0077DE4B;  // 0077DA1E jz 0x0077DE4B
    Push(c, 0x7F6000u);  // 0077DA24 push 0x7F6000
    Push(c, c.ecx);  // 0077DA29 push ecx
    c.eax = c.esp;  // 0077DA2A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0077DA2C mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0077DA30 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0077DA37);  // 0077DA32 call 0x0011E750
    c.esp = c.esp + 0x4u;  // 0077DA37 add esp, 0x04
    c.eax = c.esp;  // 0077DA3A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0077DA3C mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0077DA40 mov [eax], esi
    CallAt(c, 0x00763400, 0x0077DA47);  // 0077DA42 call 0x00763400
    c.esp = c.esp + 0x4u;  // 0077DA47 add esp, 0x04
    c.ecx = c.esp + 0xCu;  // 0077DA4A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0077DA4E push ecx
    c.ecx = c.esp + 0x34u;  // 0077DA4F lea ecx, [esp+0x34]
    W32(c.eax, c.edi);  // 0077DA53 mov [eax], edi
    CallAt(c, 0x0011A030, 0x0077DA5A);  // 0077DA55 call 0x0011A030
    Push(c, c.eax);  // 0077DA5A push eax
    Push(c, c.esi);  // 0077DA5B push esi
    W32(c.esp + 0x28u, 0x0u);  // 0077DA5C mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011DB20, 0x0077DA69);  // 0077DA64 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0077DA69 add esp, 0x04
    if (c.eax == 0) {  // 0077DA6E jnz 0x0077DA75
        c.eax = 0x922E94u;  // 0077DA70 mov eax, 0x922E94
    }
    Push(c, 0xFE0595E6u);  // 0077DA75 push 0xFE0595E6
    c.ecx = c.eax;  // 0077DA7A mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0077DA81);  // 0077DA7C call 0x00458DA0
    c.ecx = c.eax;  // 0077DA81 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0077DA88);  // 0077DA83 call 0x0011D600
    c.edi = c.edi | 0xFFFFFFFFu;  // 0077DA88 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0xCu;  // 0077DA8B lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.edi);  // 0077DA8F mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x0077DA98);  // 0077DA93 call 0x0011D640
    Push(c, c.ecx);  // 0077DA98 push ecx
    c.eax = c.esp;  // 0077DA99 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0077DA9B mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0077DA9F mov [eax], esi
    CallAt(c, 0x00763940, 0x0077DAA6);  // 0077DAA1 call 0x00763940
    W32(c.eax, c.ebx);  // 0077DAA6 mov [eax], ebx
    c.ecx = R32(0x922078u);  // 0077DAA8 mov ecx, [0x00922078]
    c.esp = c.esp + 0x4u;  // 0077DAAE add esp, 0x04
    c.edx = c.esp + 0x2Cu;  // 0077DAB1 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0077DAB5 push edx
    c.ecx = c.ecx + 0x938u;  // 0077DAB6 add ecx, 0x938
    CallAt(c, 0x0078E420, 0x0077DAC1);  // 0077DABC call 0x0078E420
    W32(c.eax, R32(c.eax) + 1u);  // 0077DAC1 inc [eax]
    c.eax = c.esp + 0x10u;  // 0077DAC3 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0077DAC7 push eax
    c.ecx = c.esp + 0x34u;  // 0077DAC8 lea ecx, [esp+0x34]
    CallAt(c, 0x0011A030, 0x0077DAD1);  // 0077DACC call 0x0011A030
    Push(c, 0x814268u);  // 0077DAD1 push 0x814268
    Push(c, c.eax);  // 0077DAD6 push eax
    c.ecx = c.esp + 0x14u;  // 0077DAD7 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0077DADB push ecx
    W32(c.esp + 0x2Cu, 0x1u);  // 0077DADC mov dword ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011EEC0, 0x0077DAE9);  // 0077DAE4 call 0x0011EEC0
    c.esp = c.esp + 0x8u;  // 0077DAE9 add esp, 0x08
    c.ecx = c.esp;  // 0077DAEC mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0077DAEE mov [esp+0x18], esp
    Push(c, c.eax);  // 0077DAF2 push eax
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 0077DAF3 mov byte ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D5E0, 0x0077DAFD);  // 0077DAF8 call 0x0011D5E0
    Push(c, c.esi);  // 0077DAFD push esi
    CallAt(c, R32(0x922C1Cu), 0x0077DB04);  // 0077DAFE call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 0077DB04 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0077DB07 lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 0077DB0B mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D640, 0x0077DB15);  // 0077DB10 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0077DB15 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.edi);  // 0077DB19 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x0077DB22);  // 0077DB1D call 0x0011D640
    Push(c, 0x0u);  // 0077DB22 push 0x00
    Push(c, c.esi);  // 0077DB24 push esi
    CallAt(c, R32(0x922D24u), 0x0077DB2B);  // 0077DB25 call [0x00922D24]
    c.esp = c.esp + 0x8u;  // 0077DB2B add esp, 0x08
    if (((c.ebx & 0xFF) & 0x4u) != 0) {  // 0077DB31 jz 0x0077DB51
        Push(c, c.ecx);  // 0077DB33 push ecx
        c.eax = c.esp;  // 0077DB34 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0077DB36 mov [esp+0x18], esp
        Push(c, 0x761900u);  // 0077DB3A push 0x761900
        Push(c, 0x0u);  // 0077DB3F push 0x00
        Push(c, 0x0u);  // 0077DB41 push 0x00
        Push(c, 0x0u);  // 0077DB43 push 0x00
        Push(c, 0x0u);  // 0077DB45 push 0x00
        W32(c.eax, c.esi);  // 0077DB47 mov [eax], esi
        CallAt(c, 0x0011A910, 0x0077DB4E);  // 0077DB49 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0077DB4E add esp, 0x18
    }
    Push(c, c.ecx);  // 0077DB51 push ecx
    c.eax = c.esp;  // 0077DB52 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0077DB54 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0077DB58 mov [eax], esi
    CallAt(c, 0x007636D0, 0x0077DB5F);  // 0077DB5A call 0x007636D0
    c.esp = c.esp + 0x4u;  // 0077DB5F add esp, 0x04
    ua = (c.ebx & 0xFF); ub = 0x10u;
    W8(c.eax, uint8_t(0x0u));  // 0077DB65 mov byte ptr [eax], 0x00
    if ((ua & ub) != 0) {  // 0077DB68 jz 0x0077DB7E
        Push(c, c.ecx);  // 0077DB6A push ecx
        c.eax = c.esp;  // 0077DB6B mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0077DB6D mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 0077DB71 mov [eax], esi
        CallAt(c, 0x007636D0, 0x0077DB78);  // 0077DB73 call 0x007636D0
        c.esp = c.esp + 0x4u;  // 0077DB78 add esp, 0x04
        W8(c.eax, uint8_t(0x1u));  // 0077DB7B mov byte ptr [eax], 0x01
    }
    if (((c.ebx & 0xFF) & 0x20u) != 0) {  // 0077DB81 jz 0x0077DB9F
        Push(c, 0x3F800000u);  // 0077DB83 push 0x3F800000
        Push(c, c.esi);  // 0077DB88 push esi
        CallAt(c, R32(0x922DF4u), 0x0077DB8F);  // 0077DB89 call [0x00922DF4]
        Push(c, 0x0u);  // 0077DB8F push 0x00
        Push(c, 0x1u);  // 0077DB91 push 0x01
        Push(c, 0x1u);  // 0077DB93 push 0x01
        Push(c, c.esi);  // 0077DB95 push esi
        CallAt(c, R32(0x9223A0u), 0x0077DB9C);  // 0077DB96 call [0x009223A0]
        c.esp = c.esp + 0x18u;  // 0077DB9C add esp, 0x18
    }
    c.edx = c.esp + 0x10u;  // 0077DB9F lea edx, [esp+0x10]
    Push(c, c.edx);  // 0077DBA3 push edx
    c.ecx = c.esp + 0x38u;  // 0077DBA4 lea ecx, [esp+0x38]
    CallAt(c, 0x0011A0D0, 0x0077DBAD);  // 0077DBA8 call 0x0011A0D0
    Push(c, 0x8215F4u);  // 0077DBAD push 0x8215F4
    Push(c, c.eax);  // 0077DBB2 push eax
    W32(c.esp + 0x28u, 0x3u);  // 0077DBB3 mov dword ptr [esp+0x28], 0x03
    CallAt(c, 0x0011D7C0, 0x0077DBC0);  // 0077DBBB call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0077DBC0 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0077DBC3 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0077DBC7 mov bl, al
    W32(c.esp + 0x20u, c.edi);  // 0077DBC9 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x0077DBD2);  // 0077DBCD call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0077DBD4 jz 0x0077DC1A
        Push(c, c.ecx);  // 0077DBD6 push ecx
        c.eax = c.esp;  // 0077DBD7 mov eax, esp
        W32(c.esp + 0x38u, c.esp);  // 0077DBD9 mov [esp+0x38], esp
        W32(c.eax, c.esi);  // 0077DBDD mov [eax], esi
        CallAt(c, 0x0018F2A0, 0x0077DBE4);  // 0077DBDF call 0x0018F2A0
        c.esp = c.esp + 0x4u;  // 0077DBE4 add esp, 0x04
        Push(c, c.eax);  // 0077DBE7 push eax
        c.ecx = c.esp + 0x38u;  // 0077DBE8 lea ecx, [esp+0x38]
        CallAt(c, 0x0011D5E0, 0x0077DBF1);  // 0077DBEC call 0x0011D5E0
        c.eax = c.esp + 0x34u;  // 0077DBF1 lea eax, [esp+0x34]
        Push(c, c.eax);  // 0077DBF5 push eax
        c.ecx = c.esp + 0x18u;  // 0077DBF6 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0077DBFA push ecx
        W32(c.esp + 0x28u, 0x4u);  // 0077DBFB mov dword ptr [esp+0x28], 0x04
        CallAt(c, 0x0011D8B0, 0x0077DC08);  // 0077DC03 call 0x0011D8B0
        c.esp = c.esp + 0x8u;  // 0077DC08 add esp, 0x08
        Push(c, c.eax);  // 0077DC0B push eax
        Push(c, c.ecx);  // 0077DC0C push ecx
        W32(c.esp + 0x18u, c.esp);  // 0077DC0D mov [esp+0x18], esp
        c.eax = c.esp;  // 0077DC11 mov eax, esp
        Push(c, 0x76F940u);  // 0077DC13 push 0x76F940
        goto loc_0077DC93;  // 0077DC18 jmp 0x0077DC93
    }
    c.edx = c.esp + 0x10u;  // 0077DC1A lea edx, [esp+0x10]
    Push(c, c.edx);  // 0077DC1E push edx
    c.ecx = c.esp + 0x38u;  // 0077DC1F lea ecx, [esp+0x38]
    CallAt(c, 0x0011A0D0, 0x0077DC28);  // 0077DC23 call 0x0011A0D0
    Push(c, 0x8215E4u);  // 0077DC28 push 0x8215E4
    Push(c, c.eax);  // 0077DC2D push eax
    W32(c.esp + 0x28u, 0x5u);  // 0077DC2E mov dword ptr [esp+0x28], 0x05
    CallAt(c, 0x0011D7C0, 0x0077DC3B);  // 0077DC36 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0077DC3B add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0077DC3E lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0077DC42 mov bl, al
    W32(c.esp + 0x20u, c.edi);  // 0077DC44 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x0077DC4D);  // 0077DC48 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0077DCAE;  // 0077DC4F jz 0x0077DCAE
    Push(c, c.ecx);  // 0077DC51 push ecx
    c.eax = c.esp;  // 0077DC52 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0077DC54 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 0077DC58 mov [eax], esi
    CallAt(c, 0x0018F2A0, 0x0077DC5F);  // 0077DC5A call 0x0018F2A0
    c.esp = c.esp + 0x4u;  // 0077DC5F add esp, 0x04
    Push(c, c.eax);  // 0077DC62 push eax
    c.ecx = c.esp + 0x38u;  // 0077DC63 lea ecx, [esp+0x38]
    CallAt(c, 0x0011D5E0, 0x0077DC6C);  // 0077DC67 call 0x0011D5E0
    c.eax = c.esp + 0x34u;  // 0077DC6C lea eax, [esp+0x34]
    Push(c, c.eax);  // 0077DC70 push eax
    c.ecx = c.esp + 0x18u;  // 0077DC71 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0077DC75 push ecx
    W32(c.esp + 0x28u, 0x6u);  // 0077DC76 mov dword ptr [esp+0x28], 0x06
    CallAt(c, 0x0011D8B0, 0x0077DC83);  // 0077DC7E call 0x0011D8B0
    c.esp = c.esp + 0x8u;  // 0077DC83 add esp, 0x08
    Push(c, c.eax);  // 0077DC86 push eax
    Push(c, c.ecx);  // 0077DC87 push ecx
    W32(c.esp + 0x18u, c.esp);  // 0077DC88 mov [esp+0x18], esp
    c.eax = c.esp;  // 0077DC8C mov eax, esp
    Push(c, 0x76FC90u);  // 0077DC8E push 0x76FC90
loc_0077DC93:
    Push(c, 0x0u);  // 0077DC93 push 0x00
    Push(c, 0x0u);  // 0077DC95 push 0x00
    Push(c, 0x0u);  // 0077DC97 push 0x00
    Push(c, 0x0u);  // 0077DC99 push 0x00
    W32(c.eax, c.esi);  // 0077DC9B mov [eax], esi
    CallAt(c, 0x0045ADF0, 0x0077DCA2);  // 0077DC9D call 0x0045ADF0
    c.esp = c.esp + 0x1Cu;  // 0077DCA2 add esp, 0x1C
    c.ecx = c.esp + 0x34u;  // 0077DCA5 lea ecx, [esp+0x34]
    goto loc_0077DD78;  // 0077DCA9 jmp 0x0077DD78
loc_0077DCAE:
    c.edx = c.esp + 0x10u;  // 0077DCAE lea edx, [esp+0x10]
    Push(c, c.edx);  // 0077DCB2 push edx
    c.ecx = c.esp + 0x38u;  // 0077DCB3 lea ecx, [esp+0x38]
    CallAt(c, 0x0011A0D0, 0x0077DCBC);  // 0077DCB7 call 0x0011A0D0
    Push(c, 0x8215D8u);  // 0077DCBC push 0x8215D8
    Push(c, c.eax);  // 0077DCC1 push eax
    W32(c.esp + 0x28u, 0x7u);  // 0077DCC2 mov dword ptr [esp+0x28], 0x07
    CallAt(c, 0x0011D7C0, 0x0077DCCF);  // 0077DCCA call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0077DCCF add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0077DCD2 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0077DCD6 mov bl, al
    W32(c.esp + 0x20u, c.edi);  // 0077DCD8 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x0077DCE1);  // 0077DCDC call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ecx = c.esp + 0x34u;  // 0077DCE3 lea ecx, [esp+0x34]
    if (ua != 0) {  // 0077DCE7 jz 0x0077DD02
        c.eax = c.esp + 0x10u;  // 0077DCE9 lea eax, [esp+0x10]
        Push(c, c.eax);  // 0077DCED push eax
        CallAt(c, 0x00119E50, 0x0077DCF3);  // 0077DCEE call 0x00119E50
        W32(c.esp + 0x20u, 0x8u);  // 0077DCF3 mov dword ptr [esp+0x20], 0x08
        W8(c.esp + 0x34u, uint8_t(0x1u));  // 0077DCFB mov byte ptr [esp+0x34], 0x01
        goto loc_0077DD50;  // 0077DD00 jmp 0x0077DD50
    }
    c.edx = c.esp + 0x10u;  // 0077DD02 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0077DD06 push edx
    CallAt(c, 0x0011A0D0, 0x0077DD0C);  // 0077DD07 call 0x0011A0D0
    Push(c, 0x8215C4u);  // 0077DD0C push 0x8215C4
    Push(c, c.eax);  // 0077DD11 push eax
    W32(c.esp + 0x28u, 0x9u);  // 0077DD12 mov dword ptr [esp+0x28], 0x09
    CallAt(c, 0x0011D7C0, 0x0077DD1F);  // 0077DD1A call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0077DD1F add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0077DD22 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0077DD26 mov bl, al
    W32(c.esp + 0x20u, c.edi);  // 0077DD28 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x0077DD31);  // 0077DD2C call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0077DD81;  // 0077DD33 jz 0x0077DD81
    c.eax = c.esp + 0x10u;  // 0077DD35 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0077DD39 push eax
    c.ecx = c.esp + 0x38u;  // 0077DD3A lea ecx, [esp+0x38]
    CallAt(c, 0x00119E50, 0x0077DD43);  // 0077DD3E call 0x00119E50
    W32(c.esp + 0x20u, 0xAu);  // 0077DD43 mov dword ptr [esp+0x20], 0x0A
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 0077DD4B mov byte ptr [esp+0x34], 0x00
loc_0077DD50:
    c.ecx = c.esp + 0x34u;  // 0077DD50 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0077DD54 push ecx
    Push(c, c.eax);  // 0077DD55 push eax
    Push(c, c.ecx);  // 0077DD56 push ecx
    c.eax = c.esp;  // 0077DD57 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0077DD59 mov [esp+0x20], esp
    Push(c, 0x76AF00u);  // 0077DD5D push 0x76AF00
    Push(c, 0x0u);  // 0077DD62 push 0x00
    Push(c, 0x0u);  // 0077DD64 push 0x00
    Push(c, 0x0u);  // 0077DD66 push 0x00
    Push(c, 0x0u);  // 0077DD68 push 0x00
    W32(c.eax, c.esi);  // 0077DD6A mov [eax], esi
    CallAt(c, 0x0052CDC0, 0x0077DD71);  // 0077DD6C call 0x0052CDC0
    c.esp = c.esp + 0x20u;  // 0077DD71 add esp, 0x20
    c.ecx = c.esp + 0x10u;  // 0077DD74 lea ecx, [esp+0x10]
loc_0077DD78:
    W32(c.esp + 0x20u, c.edi);  // 0077DD78 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x0077DD81);  // 0077DD7C call 0x0011D640
loc_0077DD81:
    c.ecx = R32(0x922078u);  // 0077DD81 mov ecx, [0x00922078]
    c.edx = c.esp + 0x34u;  // 0077DD87 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0077DD8B push edx
    c.eax = c.esp + 0x30u;  // 0077DD8C lea eax, [esp+0x30]
    Push(c, c.eax);  // 0077DD90 push eax
    c.ecx = c.ecx + 0x938u;  // 0077DD91 add ecx, 0x938
    W32(c.esp + 0x3Cu, 0xF909E6E7u);  // 0077DD97 mov dword ptr [esp+0x3C], 0xF909E6E7
    CallAt(c, 0x0078E420, 0x0077DDA4);  // 0077DD9F call 0x0078E420
    c.ecx = c.eax;  // 0077DDA4 mov ecx, eax
    c.ecx = c.ecx + 0xCu;  // 0077DDA6 add ecx, 0x0C
    CallAt(c, 0x0078D300, 0x0077DDAE);  // 0077DDA9 call 0x0078D300
    c.eax = R32(c.eax);  // 0077DDAE mov eax, [eax]
    if (c.eax != 0) {  // 0077DDB2 jz 0x0077DDC2
        Push(c, c.ecx);  // 0077DDB4 push ecx
        c.ecx = c.esp;  // 0077DDB5 mov ecx, esp
        W32(c.esp + 0x38u, c.esp);  // 0077DDB7 mov [esp+0x38], esp
        W32(c.ecx, c.esi);  // 0077DDBB mov [ecx], esi
        CallAt(c, c.eax, 0x0077DDBF);  // 0077DDBD call eax
        c.esp = c.esp + 0x4u;  // 0077DDBF add esp, 0x04
    }
    Push(c, 0xCu);  // 0077DDC2 push 0x0C
    CallAt(c, R32(0x922928u), 0x0077DDCA);  // 0077DDC4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0077DDCA add esp, 0x04
    if (c.eax != 0) {  // 0077DDCF jz 0x0077DDE3
        W32(c.eax, 0x7F5BA0u);  // 0077DDD1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x77AE20u);  // 0077DDD7 mov dword ptr [eax+0x04], 0x77AE20
        W32(c.eax + 0x8u, c.esi);  // 0077DDDE mov [eax+0x08], esi
        goto loc_0077DDE5;  // 0077DDE1 jmp 0x0077DDE5
    }
    c.eax = 0u;  // 0077DDE3 xor eax, eax
loc_0077DDE5:
    Push(c, c.eax);  // 0077DDE5 push eax
    Push(c, 0x32304Cu);  // 0077DDE6 push 0x32304C
    Push(c, c.esi);  // 0077DDEB push esi
    Push(c, c.esi);  // 0077DDEC push esi
    Push(c, 0x0u);  // 0077DDED push 0x00
    Push(c, 0x0u);  // 0077DDEF push 0x00
    Push(c, 0x0u);  // 0077DDF1 push 0x00
    CallAt(c, R32(0x922170u), 0x0077DDF9);  // 0077DDF3 call [0x00922170]
    Push(c, 0xCu);  // 0077DDF9 push 0x0C
    CallAt(c, R32(0x922928u), 0x0077DE01);  // 0077DDFB call [0x00922928]
    c.esp = c.esp + 0x20u;  // 0077DE01 add esp, 0x20
    if (c.eax != 0) {  // 0077DE06 jz 0x0077DE1A
        W32(c.eax, 0x7F5BA0u);  // 0077DE08 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x77D2D0u);  // 0077DE0E mov dword ptr [eax+0x04], 0x77D2D0
        W32(c.eax + 0x8u, c.esi);  // 0077DE15 mov [eax+0x08], esi
        goto loc_0077DE1C;  // 0077DE18 jmp 0x0077DE1C
    }
    c.eax = 0u;  // 0077DE1A xor eax, eax
loc_0077DE1C:
    Push(c, c.eax);  // 0077DE1C push eax
    Push(c, 0x6730AE8u);  // 0077DE1D push 0x6730AE8
    Push(c, c.esi);  // 0077DE22 push esi
    Push(c, c.esi);  // 0077DE23 push esi
    Push(c, 0x0u);  // 0077DE24 push 0x00
    Push(c, 0x0u);  // 0077DE26 push 0x00
    Push(c, 0x0u);  // 0077DE28 push 0x00
    CallAt(c, R32(0x922170u), 0x0077DE30);  // 0077DE2A call [0x00922170]
    c.eax = R32(c.esp + 0x44u);  // 0077DE30 mov eax, [esp+0x44]
    c.esp = c.esp + 0x1Cu;  // 0077DE34 add esp, 0x1C
    W32(c.eax, c.esi);  // 0077DE37 mov [eax], esi
    c.ecx = R32(c.esp + 0x18u);  // 0077DE39 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 0077DE3D mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0077DE44 pop edi
    c.esi = Pop(c);  // 0077DE45 pop esi
    c.ebx = Pop(c);  // 0077DE46 pop ebx
    c.esp = c.esp + 0x18u;  // 0077DE47 add esp, 0x18
    return Ret(c);  // 0077DE4A ret
loc_0077DE4B:
    c.ecx = R32(0x922E84u);  // 0077DE4B mov ecx, [0x00922E84]
    c.eax = R32(c.esp + 0x28u);  // 0077DE51 mov eax, [esp+0x28]
    c.edi = Pop(c);  // 0077DE55 pop edi
    W32(c.eax, c.ecx);  // 0077DE56 mov [eax], ecx
    c.ecx = R32(c.esp + 0x14u);  // 0077DE58 mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 0077DE5C pop esi
    W32(c.fs_base, c.ecx);  // 0077DE5D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0077DE64 pop ebx
    c.esp = c.esp + 0x18u;  // 0077DE65 add esp, 0x18
    return Ret(c);  // 0077DE68 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0076C770) { decomp::BroLvl_buchholz_Ev4TankPushCars_WaitOnObjectLoop_76C770(ctx); }
DECOMP_FUNC(0076DDC0) { decomp::BroLvl_buchholz_SoldierKickDoor_RunOn_76DDC0(ctx); }
DECOMP_FUNC(007717B0) { decomp::BroLvl_buchholz_Ev3HouseChunks_WaitOnObjectLoop_7717B0(ctx); }
DECOMP_FUNC(0077D970) { decomp::BroLvl_buchholz_SpawnAndFollowPath_WaitNotify_77D970(ctx); }
