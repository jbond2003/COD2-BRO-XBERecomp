// script / TUNISIA mission section, agent 2 round 43: tunisia level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_tunisia_HalftrackCrew (004C7710): calls the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("halftrack_spawner"), BroScr_HalftrackSpawnGuys, BroScr_DeleteRiders ("tag_gunner"), BroScr_DeleteRiders ("tag_driver"), the script interface's GScr_GetEntArray ("halftrackguy_1"), DynArray_Resize, the script interface's GScr_GetEntArray ("halftrackguy_2"), DynArray_Resize, the script interface's GScr_GetEntArray ("halftrackguy_3"), DynArray_Resize, the script interface's GScr_GetEntArray ("halftrackguy_4"), DynArray_Resize, the script interface's GScr_GetEntArray ("halftrackguy_5"), DynArray_Resize (2 times), the script interface's ScrSentient_SetFloat_18, the script interface's GScr_GetNode ("targetname", "dkramer_42"), the script interface's GScr_GetNode ("targetname", "dkramer_40"), the script interface's GScr_GetNode ("targetname", "crossroads_building3"), the script interface's GScr_GetNode ("targetname", "crossroads_building4"), the script interface's GScr_GetNode ("targetname", "crossroads_building5"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0x128FB533, 0x41200000); threads of BroLvl_tunisia_CrossroadsIntGoal; in an SEH frame, its script strings released
void BroLvl_tunisia_HalftrackCrew(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004C7710 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004C7716 push 0xFFFFFFFF
    Push(c, 0x34484Fu);  // 004C7718 push 0x34484F
    Push(c, c.eax);  // 004C771D push eax
    c.eax = R32(0x921D6Cu);  // 004C771E mov eax, [0x00921D6C]
    W32(c.fs_base, c.esp);  // 004C7723 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 004C772A sub esp, 0x18
    ua = c.eax;
    Push(c, c.ebx);  // 004C772F push ebx
    Push(c, c.ebp);  // 004C7730 push ebp
    Push(c, c.esi);  // 004C7731 push esi
    Push(c, c.edi);  // 004C7732 push edi
    if (ua != 0) {  // 004C7733 jz 0x004C773A
        c.eax = c.eax + 0x4u;  // 004C7735 add eax, 0x04
        goto loc_004C773C;  // 004C7738 jmp 0x004C773C
    }
    c.eax = 0u;  // 004C773A xor eax, eax
loc_004C773C:
    c.eax = R32(c.eax);  // 004C773C mov eax, [eax]
    Push(c, 0x128FB533u);  // 004C773E push 0x128FB533
    Push(c, c.eax);  // 004C7743 push eax
    CallAt(c, R32(0x9221A4u), 0x004C774A);  // 004C7744 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004C774A add esp, 0x08
    Push(c, 0x7FE858u);  // 004C774D push 0x7FE858
    c.ecx = c.esp + 0x14u;  // 004C7752 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C775B);  // 004C7756 call 0x0011EB50
    Push(c, 0x0u);  // 004C775B push 0x00
    Push(c, 0x0u);  // 004C775D push 0x00
    Push(c, 0x0u);  // 004C775F push 0x00
    c.eax = c.esp + 0x1Cu;  // 004C7761 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004C7765 push 0xD786B4C
    Push(c, c.eax);  // 004C776A push eax
    W32(c.esp + 0x44u, 0x0u);  // 004C776B mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x9221C4u), 0x004C7779);  // 004C7773 call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 004C7779 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004C777C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004C777F lea ecx, [esp+0x10]
    c.esi = c.eax;  // 004C7783 mov esi, eax
    W32(c.esp + 0x30u, c.ebp);  // 004C7785 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x004C778E);  // 004C7789 call 0x0011D640
    Push(c, c.ecx);  // 004C778E push ecx
    c.eax = c.esp;  // 004C778F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004C7791 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004C7795 mov [eax], esi
    c.esi = R32(c.esp + 0x3Cu);  // 004C7797 mov esi, [esp+0x3C]
    Push(c, c.ecx);  // 004C779B push ecx
    c.eax = c.esp;  // 004C779C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004C779E mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004C77A2 mov [eax], esi
    CallAt(c, 0x0016F920, 0x004C77A9);  // 004C77A4 call 0x0016F920
    c.esp = c.esp + 0x4u;  // 004C77A9 add esp, 0x04
    c.ecx = c.esp;  // 004C77AC mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004C77AE mov [esp+0x3C], esp
    Push(c, 0x7FA47Cu);  // 004C77B2 push 0x7FA47C
    CallAt(c, 0x0011EB50, 0x004C77BC);  // 004C77B7 call 0x0011EB50
    Push(c, c.ecx);  // 004C77BC push ecx
    c.eax = c.esp;  // 004C77BD mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 004C77BF mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 004C77C3 mov [eax], esi
    CallAt(c, 0x00149B90, 0x004C77CA);  // 004C77C5 call 0x00149B90
    c.esp = c.esp + 0x4u;  // 004C77CA add esp, 0x04
    c.ecx = c.esp;  // 004C77CD mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004C77CF mov [esp+0x3C], esp
    Push(c, 0x7F5C28u);  // 004C77D3 push 0x7F5C28
    CallAt(c, 0x0011EB50, 0x004C77DD);  // 004C77D8 call 0x0011EB50
    Push(c, c.ecx);  // 004C77DD push ecx
    c.eax = c.esp;  // 004C77DE mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 004C77E0 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 004C77E4 mov [eax], esi
    CallAt(c, 0x00149B90, 0x004C77EB);  // 004C77E6 call 0x00149B90
    c.esp = c.esp + 0x8u;  // 004C77EB add esp, 0x08
    Push(c, 0x7FE848u);  // 004C77EE push 0x7FE848
    c.ecx = c.esp + 0x3Cu;  // 004C77F3 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x004C77FC);  // 004C77F7 call 0x0011EB50
    Push(c, 0x0u);  // 004C77FC push 0x00
    Push(c, 0x0u);  // 004C77FE push 0x00
    Push(c, 0x0u);  // 004C7800 push 0x00
    c.ecx = c.esp + 0x44u;  // 004C7802 lea ecx, [esp+0x44]
    Push(c, 0xD786B4Cu);  // 004C7806 push 0xD786B4C
    c.ebx = 0x1u;  // 004C780B mov ebx, 0x01
    Push(c, c.ecx);  // 004C7810 push ecx
    W32(c.esp + 0x44u, c.ebx);  // 004C7811 mov [esp+0x44], ebx
    CallAt(c, R32(0x9221C4u), 0x004C781B);  // 004C7815 call [0x009221C4]
    c.esi = R32(0x921D6Cu);  // 004C781B mov esi, [0x00921D6C]
    c.esi = c.esi + 0x85Cu;  // 004C7821 add esi, 0x85C
    c.edi = c.eax;  // 004C7827 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 004C7829 mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 004C782C add esp, 0x14
    if (int32_t(c.eax) == 0) {  // 004C7831 jnbe 0x004C783D
        Push(c, 0x4u);  // 004C7833 push 0x04
        Push(c, c.ebx);  // 004C7835 push ebx
        c.ecx = c.esi;  // 004C7836 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C783D);  // 004C7838 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004C783D mov esi, [esi]
    c.ecx = c.esp + 0x38u;  // 004C783F lea ecx, [esp+0x38]
    W32(c.esi, c.edi);  // 004C7843 mov [esi], edi
    W32(c.esp + 0x30u, c.ebp);  // 004C7845 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x004C784E);  // 004C7849 call 0x0011D640
    Push(c, 0x7FE838u);  // 004C784E push 0x7FE838
    c.ecx = c.esp + 0x3Cu;  // 004C7853 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x004C785C);  // 004C7857 call 0x0011EB50
    Push(c, 0x0u);  // 004C785C push 0x00
    Push(c, 0x0u);  // 004C785E push 0x00
    Push(c, 0x0u);  // 004C7860 push 0x00
    c.edx = c.esp + 0x44u;  // 004C7862 lea edx, [esp+0x44]
    Push(c, 0xD786B4Cu);  // 004C7866 push 0xD786B4C
    Push(c, c.edx);  // 004C786B push edx
    W32(c.esp + 0x44u, 0x2u);  // 004C786C mov dword ptr [esp+0x44], 0x02
    CallAt(c, R32(0x9221C4u), 0x004C787A);  // 004C7874 call [0x009221C4]
    c.esi = R32(0x921D6Cu);  // 004C787A mov esi, [0x00921D6C]
    c.esi = c.esi + 0x85Cu;  // 004C7880 add esi, 0x85C
    c.edi = c.eax;  // 004C7886 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 004C7888 mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 004C788B add esp, 0x14
    if (c.eax <= c.ebx) {  // 004C7890 jnbe 0x004C789D
        Push(c, 0x5u);  // 004C7892 push 0x05
        Push(c, 0x2u);  // 004C7894 push 0x02
        c.ecx = c.esi;  // 004C7896 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C789D);  // 004C7898 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C789D mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004C789F add eax, 0x04
    c.ecx = c.esp + 0x38u;  // 004C78A2 lea ecx, [esp+0x38]
    W32(c.eax, c.edi);  // 004C78A6 mov [eax], edi
    W32(c.esp + 0x30u, c.ebp);  // 004C78A8 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x004C78B1);  // 004C78AC call 0x0011D640
    Push(c, 0x7FE828u);  // 004C78B1 push 0x7FE828
    c.ecx = c.esp + 0x3Cu;  // 004C78B6 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x004C78BF);  // 004C78BA call 0x0011EB50
    Push(c, 0x0u);  // 004C78BF push 0x00
    Push(c, 0x0u);  // 004C78C1 push 0x00
    Push(c, 0x0u);  // 004C78C3 push 0x00
    c.eax = c.esp + 0x44u;  // 004C78C5 lea eax, [esp+0x44]
    Push(c, 0xD786B4Cu);  // 004C78C9 push 0xD786B4C
    c.ebx = 0x3u;  // 004C78CE mov ebx, 0x03
    Push(c, c.eax);  // 004C78D3 push eax
    W32(c.esp + 0x44u, c.ebx);  // 004C78D4 mov [esp+0x44], ebx
    CallAt(c, R32(0x9221C4u), 0x004C78DE);  // 004C78D8 call [0x009221C4]
    c.esi = R32(0x921D6Cu);  // 004C78DE mov esi, [0x00921D6C]
    c.esi = c.esi + 0x85Cu;  // 004C78E4 add esi, 0x85C
    c.edi = c.eax;  // 004C78EA mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 004C78EC mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 004C78EF add esp, 0x14
    if (c.eax <= 0x2u) {  // 004C78F5 jnbe 0x004C7901
        Push(c, 0x6u);  // 004C78F7 push 0x06
        Push(c, c.ebx);  // 004C78F9 push ebx
        c.ecx = c.esi;  // 004C78FA mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C7901);  // 004C78FC call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C7901 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004C7903 add eax, 0x08
    c.ecx = c.esp + 0x38u;  // 004C7906 lea ecx, [esp+0x38]
    W32(c.eax, c.edi);  // 004C790A mov [eax], edi
    W32(c.esp + 0x30u, c.ebp);  // 004C790C mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x004C7915);  // 004C7910 call 0x0011D640
    Push(c, 0x7FE818u);  // 004C7915 push 0x7FE818
    c.ecx = c.esp + 0x3Cu;  // 004C791A lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x004C7923);  // 004C791E call 0x0011EB50
    Push(c, 0x0u);  // 004C7923 push 0x00
    Push(c, 0x0u);  // 004C7925 push 0x00
    Push(c, 0x0u);  // 004C7927 push 0x00
    c.ecx = c.esp + 0x44u;  // 004C7929 lea ecx, [esp+0x44]
    Push(c, 0xD786B4Cu);  // 004C792D push 0xD786B4C
    Push(c, c.ecx);  // 004C7932 push ecx
    W32(c.esp + 0x44u, 0x4u);  // 004C7933 mov dword ptr [esp+0x44], 0x04
    CallAt(c, R32(0x9221C4u), 0x004C7941);  // 004C793B call [0x009221C4]
    c.esi = R32(0x921D6Cu);  // 004C7941 mov esi, [0x00921D6C]
    c.esi = c.esi + 0x85Cu;  // 004C7947 add esi, 0x85C
    c.edi = c.eax;  // 004C794D mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 004C794F mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 004C7952 add esp, 0x14
    if (c.eax <= c.ebx) {  // 004C7957 jnbe 0x004C7964
        Push(c, 0x7u);  // 004C7959 push 0x07
        Push(c, 0x4u);  // 004C795B push 0x04
        c.ecx = c.esi;  // 004C795D mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C7964);  // 004C795F call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004C7964 mov esi, [esi]
    c.esi = c.esi + 0xCu;  // 004C7966 add esi, 0x0C
    c.ecx = c.esp + 0x38u;  // 004C7969 lea ecx, [esp+0x38]
    W32(c.esi, c.edi);  // 004C796D mov [esi], edi
    W32(c.esp + 0x30u, c.ebp);  // 004C796F mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x004C7978);  // 004C7973 call 0x0011D640
    Push(c, 0x7FE808u);  // 004C7978 push 0x7FE808
    c.ecx = c.esp + 0x3Cu;  // 004C797D lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x004C7986);  // 004C7981 call 0x0011EB50
    c.ebx = 0u;  // 004C7986 xor ebx, ebx
    Push(c, c.ebx);  // 004C7988 push ebx
    Push(c, c.ebx);  // 004C7989 push ebx
    Push(c, c.ebx);  // 004C798A push ebx
    c.edx = c.esp + 0x44u;  // 004C798B lea edx, [esp+0x44]
    Push(c, 0xD786B4Cu);  // 004C798F push 0xD786B4C
    Push(c, c.edx);  // 004C7994 push edx
    W32(c.esp + 0x44u, 0x5u);  // 004C7995 mov dword ptr [esp+0x44], 0x05
    CallAt(c, R32(0x9221C4u), 0x004C79A3);  // 004C799D call [0x009221C4]
    c.esi = R32(0x921D6Cu);  // 004C79A3 mov esi, [0x00921D6C]
    c.esi = c.esi + 0x85Cu;  // 004C79A9 add esi, 0x85C
    c.edi = c.eax;  // 004C79AF mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 004C79B1 mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 004C79B4 add esp, 0x14
    if (c.eax <= 0x4u) {  // 004C79BA jnbe 0x004C79C7
        Push(c, 0x8u);  // 004C79BC push 0x08
        Push(c, 0x5u);  // 004C79BE push 0x05
        c.ecx = c.esi;  // 004C79C0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C79C7);  // 004C79C2 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004C79C7 mov esi, [esi]
    c.esi = c.esi + 0x10u;  // 004C79C9 add esi, 0x10
    c.ecx = c.esp + 0x38u;  // 004C79CC lea ecx, [esp+0x38]
    W32(c.esi, c.edi);  // 004C79D0 mov [esi], edi
    W32(c.esp + 0x30u, c.ebp);  // 004C79D2 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x004C79DB);  // 004C79D6 call 0x0011D640
    c.ecx = R32(0x921D6Cu);  // 004C79DB mov ecx, [0x00921D6C]
    c.eax = R32(c.ecx + 0x864u);  // 004C79E1 mov eax, [ecx+0x864]
    c.edx = 0u;  // 004C79E7 xor edx, edx
    c.esi = 0u;  // 004C79E9 xor esi, esi
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 004C79ED setnle dl
    c.eax = c.edx;  // 004C79F0 mov eax, edx
    if (c.eax == c.ebx) goto loc_004C7A56;  // 004C79F4 jz 0x004C7A56
    goto loc_004C7A00;  // 004C79F6 jmp 0x004C7A00
loc_004C7A00:
    c.eax = R32(c.ecx + 0x864u);  // 004C7A00 mov eax, [ecx+0x864]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x85Cu;  // 004C7A08 lea edi, [ecx+0x85C]
    if (ua < ub) {  // 004C7A0E jnb 0x004C7A17
        c.eax = R32(c.edi);  // 004C7A10 mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 004C7A12 lea eax, [eax+esi*4]
        goto loc_004C7A2B;  // 004C7A15 jmp 0x004C7A2B
    }
    c.eax = c.esi + 0x1u;  // 004C7A17 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C7A1A lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C7A1D push ecx
    Push(c, c.eax);  // 004C7A1E push eax
    c.ecx = c.edi;  // 004C7A1F mov ecx, edi
    CallAt(c, 0x00015A90, 0x004C7A26);  // 004C7A21 call 0x00015A90
    c.edx = R32(c.edi);  // 004C7A26 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 004C7A28 lea eax, [edx+esi*4]
loc_004C7A2B:
    c.eax = R32(c.eax);  // 004C7A2B mov eax, [eax]
    Push(c, 0x41200000u);  // 004C7A2D push 0x41200000
    Push(c, c.eax);  // 004C7A32 push eax
    CallAt(c, R32(0x922DF4u), 0x004C7A39);  // 004C7A33 call [0x00922DF4]
    c.ecx = R32(0x921D6Cu);  // 004C7A39 mov ecx, [0x00921D6C]
    c.eax = R32(c.ecx + 0x864u);  // 004C7A3F mov eax, [ecx+0x864]
    c.esp = c.esp + 0x8u;  // 004C7A45 add esp, 0x08
    c.edx = 0u;  // 004C7A48 xor edx, edx
    c.esi = c.esi + 1u;  // 004C7A4A inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 004C7A4D setl dl
    c.eax = c.edx;  // 004C7A50 mov eax, edx
    if (c.eax != c.ebx) goto loc_004C7A00;  // 004C7A54 jnz 0x004C7A00
loc_004C7A56:
    Push(c, 0x82DDA8u);  // 004C7A56 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004C7A5B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C7A64);  // 004C7A5F call 0x0011EB50
    Push(c, 0x7FE7FCu);  // 004C7A64 push 0x7FE7FC
    c.ecx = c.esp + 0x3Cu;  // 004C7A69 lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, 0x6u);  // 004C7A6D mov dword ptr [esp+0x34], 0x06
    CallAt(c, 0x0011EB50, 0x004C7A7A);  // 004C7A75 call 0x0011EB50
    Push(c, c.ebx);  // 004C7A7A push ebx
    Push(c, c.ebx);  // 004C7A7B push ebx
    c.eax = c.esp + 0x18u;  // 004C7A7C lea eax, [esp+0x18]
    Push(c, c.eax);  // 004C7A80 push eax
    c.ecx = c.esp + 0x44u;  // 004C7A81 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 004C7A85 push ecx
    W8(c.esp + 0x40u, uint8_t(0x7u));  // 004C7A86 mov byte ptr [esp+0x40], 0x07
    CallAt(c, R32(0x9221CCu), 0x004C7A91);  // 004C7A8B call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004C7A91 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x14u, c.eax);  // 004C7A96 mov [esp+0x14], eax
    if (ua == ub) {  // 004C7A9A jnz 0x004C7AA0
        W32(c.esp + 0x14u, c.ebx);  // 004C7A9C mov [esp+0x14], ebx
    }
    c.ecx = c.esp + 0x38u;  // 004C7AA0 lea ecx, [esp+0x38]
    W8(c.esp + 0x30u, uint8_t(0x6u));  // 004C7AA4 mov byte ptr [esp+0x30], 0x06
    CallAt(c, 0x0011D640, 0x004C7AAE);  // 004C7AA9 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004C7AAE lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 004C7AB2 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x004C7ABB);  // 004C7AB6 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004C7ABB push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004C7AC0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C7AC9);  // 004C7AC4 call 0x0011EB50
    Push(c, 0x7FE7F0u);  // 004C7AC9 push 0x7FE7F0
    c.ecx = c.esp + 0x3Cu;  // 004C7ACE lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, 0x8u);  // 004C7AD2 mov dword ptr [esp+0x34], 0x08
    CallAt(c, 0x0011EB50, 0x004C7ADF);  // 004C7ADA call 0x0011EB50
    Push(c, c.ebx);  // 004C7ADF push ebx
    Push(c, c.ebx);  // 004C7AE0 push ebx
    c.edx = c.esp + 0x18u;  // 004C7AE1 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004C7AE5 push edx
    c.eax = c.esp + 0x44u;  // 004C7AE6 lea eax, [esp+0x44]
    Push(c, c.eax);  // 004C7AEA push eax
    W8(c.esp + 0x40u, uint8_t(0x9u));  // 004C7AEB mov byte ptr [esp+0x40], 0x09
    CallAt(c, R32(0x9221CCu), 0x004C7AF6);  // 004C7AF0 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004C7AF6 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 004C7AFB mov [esp+0x18], eax
    if (ua == ub) {  // 004C7AFF jnz 0x004C7B05
        W32(c.esp + 0x18u, c.ebx);  // 004C7B01 mov [esp+0x18], ebx
    }
    c.ecx = c.esp + 0x38u;  // 004C7B05 lea ecx, [esp+0x38]
    W8(c.esp + 0x30u, uint8_t(0x8u));  // 004C7B09 mov byte ptr [esp+0x30], 0x08
    CallAt(c, 0x0011D640, 0x004C7B13);  // 004C7B0E call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004C7B13 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 004C7B17 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x004C7B20);  // 004C7B1B call 0x0011D640
    Push(c, 0x82DDA8u);  // 004C7B20 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004C7B25 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C7B2E);  // 004C7B29 call 0x0011EB50
    c.ebx = 0xAu;  // 004C7B2E mov ebx, 0x0A
    Push(c, 0x7FE7D8u);  // 004C7B33 push 0x7FE7D8
    c.ecx = c.esp + 0x3Cu;  // 004C7B38 lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, c.ebx);  // 004C7B3C mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x004C7B45);  // 004C7B40 call 0x0011EB50
    c.edi = 0u;  // 004C7B45 xor edi, edi
    Push(c, c.edi);  // 004C7B47 push edi
    Push(c, c.edi);  // 004C7B48 push edi
    c.ecx = c.esp + 0x18u;  // 004C7B49 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004C7B4D push ecx
    c.edx = c.esp + 0x44u;  // 004C7B4E lea edx, [esp+0x44]
    Push(c, c.edx);  // 004C7B52 push edx
    W8(c.esp + 0x40u, uint8_t(0xBu));  // 004C7B53 mov byte ptr [esp+0x40], 0x0B
    CallAt(c, R32(0x9221CCu), 0x004C7B5E);  // 004C7B58 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004C7B5E add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x1Cu, c.eax);  // 004C7B63 mov [esp+0x1C], eax
    if (ua == ub) {  // 004C7B67 jnz 0x004C7B6D
        W32(c.esp + 0x1Cu, c.edi);  // 004C7B69 mov [esp+0x1C], edi
    }
    c.ecx = c.esp + 0x38u;  // 004C7B6D lea ecx, [esp+0x38]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 004C7B71 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x004C7B7A);  // 004C7B75 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004C7B7A lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 004C7B7E mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x004C7B87);  // 004C7B82 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004C7B87 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004C7B8C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C7B95);  // 004C7B90 call 0x0011EB50
    Push(c, 0x7FE7C0u);  // 004C7B95 push 0x7FE7C0
    c.ecx = c.esp + 0x3Cu;  // 004C7B9A lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, 0xCu);  // 004C7B9E mov dword ptr [esp+0x34], 0x0C
    CallAt(c, 0x0011EB50, 0x004C7BAB);  // 004C7BA6 call 0x0011EB50
    Push(c, c.edi);  // 004C7BAB push edi
    Push(c, c.edi);  // 004C7BAC push edi
    c.eax = c.esp + 0x18u;  // 004C7BAD lea eax, [esp+0x18]
    Push(c, c.eax);  // 004C7BB1 push eax
    c.ecx = c.esp + 0x44u;  // 004C7BB2 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 004C7BB6 push ecx
    W8(c.esp + 0x40u, uint8_t(0xDu));  // 004C7BB7 mov byte ptr [esp+0x40], 0x0D
    CallAt(c, R32(0x9221CCu), 0x004C7BC2);  // 004C7BBC call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004C7BC2 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x20u, c.eax);  // 004C7BC7 mov [esp+0x20], eax
    if (ua == ub) {  // 004C7BCB jnz 0x004C7BD1
        W32(c.esp + 0x20u, c.edi);  // 004C7BCD mov [esp+0x20], edi
    }
    c.ecx = c.esp + 0x38u;  // 004C7BD1 lea ecx, [esp+0x38]
    W8(c.esp + 0x30u, uint8_t(0xCu));  // 004C7BD5 mov byte ptr [esp+0x30], 0x0C
    CallAt(c, 0x0011D640, 0x004C7BDF);  // 004C7BDA call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004C7BDF lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 004C7BE3 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x004C7BEC);  // 004C7BE7 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004C7BEC push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004C7BF1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C7BFA);  // 004C7BF5 call 0x0011EB50
    c.ebx = 0xEu;  // 004C7BFA mov ebx, 0x0E
    Push(c, 0x7FE7A8u);  // 004C7BFF push 0x7FE7A8
    c.ecx = c.esp + 0x3Cu;  // 004C7C04 lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, c.ebx);  // 004C7C08 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x004C7C11);  // 004C7C0C call 0x0011EB50
    Push(c, c.edi);  // 004C7C11 push edi
    Push(c, c.edi);  // 004C7C12 push edi
    c.edx = c.esp + 0x18u;  // 004C7C13 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004C7C17 push edx
    c.eax = c.esp + 0x44u;  // 004C7C18 lea eax, [esp+0x44]
    Push(c, c.eax);  // 004C7C1C push eax
    W8(c.esp + 0x40u, uint8_t(0xFu));  // 004C7C1D mov byte ptr [esp+0x40], 0x0F
    CallAt(c, R32(0x9221CCu), 0x004C7C28);  // 004C7C22 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004C7C28 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x24u, c.eax);  // 004C7C2D mov [esp+0x24], eax
    if (ua == ub) {  // 004C7C31 jnz 0x004C7C37
        W32(c.esp + 0x24u, c.edi);  // 004C7C33 mov [esp+0x24], edi
    }
    c.ecx = c.esp + 0x38u;  // 004C7C37 lea ecx, [esp+0x38]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 004C7C3B mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x004C7C44);  // 004C7C3F call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004C7C44 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 004C7C48 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x004C7C51);  // 004C7C4C call 0x0011D640
    c.esi = R32(0x921D6Cu);  // 004C7C51 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x864u);  // 004C7C57 mov eax, [esi+0x864]
    c.esi = c.esi + 0x85Cu;  // 004C7C5D add esi, 0x85C
    if (c.eax <= c.edi) {  // 004C7C65 jnbe 0x004C7C72
        Push(c, 0x4u);  // 004C7C67 push 0x04
        Push(c, 0x1u);  // 004C7C69 push 0x01
        c.ecx = c.esi;  // 004C7C6B mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C7C72);  // 004C7C6D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004C7C72 mov esi, [esi]
    c.edx = R32(c.esi);  // 004C7C74 mov edx, [esi]
    c.ecx = c.esp + 0x14u;  // 004C7C76 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004C7C7A push ecx
    Push(c, c.edx);  // 004C7C7B push edx
    CallAt(c, R32(0x922688u), 0x004C7C82);  // 004C7C7C call [0x00922688]
    c.esi = R32(0x921D6Cu);  // 004C7C82 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x864u);  // 004C7C88 mov eax, [esi+0x864]
    c.esi = c.esi + 0x85Cu;  // 004C7C8E add esi, 0x85C
    c.esp = c.esp + 0x8u;  // 004C7C94 add esp, 0x08
    if (c.eax <= 0x1u) {  // 004C7C9A jnbe 0x004C7CA7
        Push(c, 0x5u);  // 004C7C9C push 0x05
        Push(c, 0x2u);  // 004C7C9E push 0x02
        c.ecx = c.esi;  // 004C7CA0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C7CA7);  // 004C7CA2 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C7CA7 mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 004C7CA9 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 004C7CAC add eax, 0x04
    c.ecx = c.esp + 0x18u;  // 004C7CAF lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004C7CB3 push ecx
    Push(c, c.edx);  // 004C7CB4 push edx
    CallAt(c, R32(0x922688u), 0x004C7CBB);  // 004C7CB5 call [0x00922688]
    c.esi = R32(0x921D6Cu);  // 004C7CBB mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x864u);  // 004C7CC1 mov eax, [esi+0x864]
    c.esi = c.esi + 0x85Cu;  // 004C7CC7 add esi, 0x85C
    c.esp = c.esp + 0x8u;  // 004C7CCD add esp, 0x08
    if (c.eax <= 0x2u) {  // 004C7CD3 jnbe 0x004C7CE0
        Push(c, 0x6u);  // 004C7CD5 push 0x06
        Push(c, 0x3u);  // 004C7CD7 push 0x03
        c.ecx = c.esi;  // 004C7CD9 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C7CE0);  // 004C7CDB call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C7CE0 mov eax, [esi]
    c.edx = R32(c.eax + 0x8u);  // 004C7CE2 mov edx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 004C7CE5 add eax, 0x08
    c.ecx = c.esp + 0x1Cu;  // 004C7CE8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004C7CEC push ecx
    Push(c, c.edx);  // 004C7CED push edx
    CallAt(c, R32(0x922688u), 0x004C7CF4);  // 004C7CEE call [0x00922688]
    c.esi = R32(0x921D6Cu);  // 004C7CF4 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x864u);  // 004C7CFA mov eax, [esi+0x864]
    c.esi = c.esi + 0x85Cu;  // 004C7D00 add esi, 0x85C
    c.esp = c.esp + 0x8u;  // 004C7D06 add esp, 0x08
    if (c.eax <= 0x3u) {  // 004C7D0C jnbe 0x004C7D19
        Push(c, 0x7u);  // 004C7D0E push 0x07
        Push(c, 0x4u);  // 004C7D10 push 0x04
        c.ecx = c.esi;  // 004C7D12 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C7D19);  // 004C7D14 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C7D19 mov eax, [esi]
    c.edx = R32(c.eax + 0xCu);  // 004C7D1B mov edx, [eax+0x0C]
    c.eax = c.eax + 0xCu;  // 004C7D1E add eax, 0x0C
    c.ecx = c.esp + 0x20u;  // 004C7D21 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004C7D25 push ecx
    Push(c, c.edx);  // 004C7D26 push edx
    CallAt(c, R32(0x922688u), 0x004C7D2D);  // 004C7D27 call [0x00922688]
    c.esi = R32(0x921D6Cu);  // 004C7D2D mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x864u);  // 004C7D33 mov eax, [esi+0x864]
    c.esi = c.esi + 0x85Cu;  // 004C7D39 add esi, 0x85C
    c.esp = c.esp + 0x8u;  // 004C7D3F add esp, 0x08
    if (c.eax <= 0x4u) {  // 004C7D45 jnbe 0x004C7D52
        Push(c, 0x8u);  // 004C7D47 push 0x08
        Push(c, 0x5u);  // 004C7D49 push 0x05
        c.ecx = c.esi;  // 004C7D4B mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C7D52);  // 004C7D4D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C7D52 mov eax, [esi]
    c.edx = R32(c.eax + 0x10u);  // 004C7D54 mov edx, [eax+0x10]
    c.eax = c.eax + 0x10u;  // 004C7D57 add eax, 0x10
    c.ecx = c.esp + 0x24u;  // 004C7D5A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004C7D5E push ecx
    Push(c, c.edx);  // 004C7D5F push edx
    CallAt(c, R32(0x922688u), 0x004C7D66);  // 004C7D60 call [0x00922688]
    c.eax = R32(0x921D6Cu);  // 004C7D66 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004C7D6B add esp, 0x08
    if (c.eax != c.edi) {  // 004C7D70 jz 0x004C7D77
        c.eax = c.eax + 0x4u;  // 004C7D72 add eax, 0x04
        goto loc_004C7D79;  // 004C7D75 jmp 0x004C7D79
    }
    c.eax = 0u;  // 004C7D77 xor eax, eax
loc_004C7D79:
    c.esi = R32(c.eax);  // 004C7D79 mov esi, [eax]
    Push(c, 0xCu);  // 004C7D7B push 0x0C
    CallAt(c, R32(0x922928u), 0x004C7D83);  // 004C7D7D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004C7D83 add esp, 0x04
    if (c.eax != c.edi) {  // 004C7D88 jz 0x004C7D9C
        W32(c.eax, 0x7F5BA0u);  // 004C7D8A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4BFE40u);  // 004C7D90 mov dword ptr [eax+0x04], 0x4BFE40
        W32(c.eax + 0x8u, c.esi);  // 004C7D97 mov [eax+0x08], esi
        goto loc_004C7D9E;  // 004C7D9A jmp 0x004C7D9E
    }
    c.eax = 0u;  // 004C7D9C xor eax, eax
loc_004C7D9E:
    Push(c, c.edi);  // 004C7D9E push edi
    Push(c, c.eax);  // 004C7D9F push eax
    Push(c, c.esi);  // 004C7DA0 push esi
    Push(c, c.edi);  // 004C7DA1 push edi
    Push(c, c.edi);  // 004C7DA2 push edi
    Push(c, c.edi);  // 004C7DA3 push edi
    CallAt(c, R32(0x92216Cu), 0x004C7DAA);  // 004C7DA4 call [0x0092216C]
    c.ecx = R32(c.esp + 0x40u);  // 004C7DAA mov ecx, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 004C7DAE add esp, 0x18
    c.edi = Pop(c);  // 004C7DB1 pop edi
    c.esi = Pop(c);  // 004C7DB2 pop esi
    c.ebp = Pop(c);  // 004C7DB3 pop ebp
    W32(c.fs_base, c.ecx);  // 004C7DB4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C7DBB pop ebx
    c.esp = c.esp + 0x24u;  // 004C7DBC add esp, 0x24
    return Ret(c);  // 004C7DBF ret
}

// BroLvl_tunisia_Event8Planes (004CA580): calls Scr_StartThread_ent_str_f_f_TUNISIA_4E95F0 ("dkramer_114", "event8_plane_start1"), Scr_StartThread_ent_str_f_f_TUNISIA_4E95F0 ("dkramer_148", "dkramer_147"), Scr_StartThread_ent_str_f_f_TUNISIA_4E95F0 ("dkramer_124", "event8_plane_start2"), Scr_StartThread_ent_str_f_f_TUNISIA_4E95F0 ("dkramer_136", "event8_plane_start3"), Scr_StartThread_ent_str_f_f_TUNISIA_4E95F0 ("dkramer_142", "dkramer_141"), Scr_StartThread_ent_str_f_f_TUNISIA_4E95F0 ("dkramer_148", "dkramer_147", "ffF@dkramer_141"), Scr_StartThread_ent_str_f_f_TUNISIA_4E95F0 ("dkramer_114", "event8_plane_start1", "33S@ffF@dkramer_141"), the script interface's GScr_GetEntArray ("depotboom"), DynArray_Resize, Scr_StartThread_ent_ptrvec_ORAN (4 times), the script interface's GScr_PlaySound ("P38_Wing1"), Scr_Wait, the script interface's GScr_PlaySound ("P38_Wing2"), Scr_Wait, the script interface's GScr_PlaySound ("P38_Wing3"), Scr_Wait, the script interface's GScr_GetCurrentZoneId, the script interface's ScrHudElem_Set_04, the script interface's ScrHudElem_Set_08, the script interface's ScrHudElem_SetFloat_6c, the script interface's GScr_HudSetShader ("black"), the script interface's ScrHudElem_SetAlpha, the script interface's GScr_HudFadeOverTime, the script interface's ScrHudElem_SetAlpha, Scr_Wait, the script interface's Level_EndMission ("kasserine_pass"), Scr_Free; sets to 1 the byte +0x5C of an object it holds (the level object for a notify); threads of BroLvl_tunisia_Event8P38Flyby, BroLvl_tunisia_Event8Truck1Death, BroLvl_tunisia_Event8CarDeath, BroLvl_tunisia_Event8Truck2Death, BroLvl_tunisia_Event8Truck3Death; in an SEH frame, its script strings released
void BroLvl_tunisia_Event8Planes(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004CA580 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004CA586 push 0xFFFFFFFF
    Push(c, 0x344B31u);  // 004CA588 push 0x344B31
    Push(c, c.eax);  // 004CA58D push eax
    c.eax = R32(0x921D6Cu);  // 004CA58E mov eax, [0x00921D6C]
    W32(c.fs_base, c.esp);  // 004CA593 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 004CA59A sub esp, 0x24
    ua = c.eax;
    Push(c, c.ebx);  // 004CA59F push ebx
    Push(c, c.esi);  // 004CA5A0 push esi
    Push(c, c.edi);  // 004CA5A1 push edi
    if (ua != 0) {  // 004CA5A2 jz 0x004CA5A9
        c.edi = c.eax + 0x4u;  // 004CA5A4 lea edi, [eax+0x04]
        goto loc_004CA5AB;  // 004CA5A7 jmp 0x004CA5AB
    }
    c.edi = 0u;  // 004CA5A9 xor edi, edi
loc_004CA5AB:
    Push(c, 0x7FEA78u);  // 004CA5AB push 0x7FEA78
    c.ecx = c.esp + 0x20u;  // 004CA5B0 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004CA5B9);  // 004CA5B4 call 0x0011EB50
    c.esi = c.eax;  // 004CA5B9 mov esi, eax
    Push(c, 0x7FEA64u);  // 004CA5BB push 0x7FEA64
    c.ecx = c.esp + 0x1Cu;  // 004CA5C0 lea ecx, [esp+0x1C]
    W32(c.esp + 0x3Cu, 0x0u);  // 004CA5C4 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011EB50, 0x004CA5D1);  // 004CA5CC call 0x0011EB50
    c.edx = R32(c.edi);  // 004CA5D1 mov edx, [edi]
    LoadSS(c, 0, R32(0x83EB24u));  // 004CA5D3 movss xmm0, dword ptr [0x0083EB24]
    c.ecx = c.esp + 0x14u;  // 004CA5DB lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004CA5DF push ecx
    Push(c, c.esi);  // 004CA5E0 push esi
    Push(c, c.eax);  // 004CA5E1 push eax
    Push(c, c.ecx);  // 004CA5E2 push ecx
    c.eax = c.esp;  // 004CA5E3 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004CA5E5 mov [esp+0x30], esp
    Push(c, 0x4BE520u);  // 004CA5E9 push 0x4BE520
    Push(c, 0x0u);  // 004CA5EE push 0x00
    Push(c, 0x0u);  // 004CA5F0 push 0x00
    Push(c, 0x0u);  // 004CA5F2 push 0x00
    Push(c, 0x0u);  // 004CA5F4 push 0x00
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 004CA5F6 mov byte ptr [esp+0x5C], 0x01
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004CA5FB movss [esp+0x38], xmm0
    W32(c.eax, c.edx);  // 004CA601 mov [eax], edx
    CallAt(c, 0x004E95F0, 0x004CA608);  // 004CA603 call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 004CA608 add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 004CA60B lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 004CA60F mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x004CA619);  // 004CA614 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004CA619 lea ecx, [esp+0x1C]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 004CA61D mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004CA62A);  // 004CA625 call 0x0011D640
    c.eax = R32(0x921D6Cu);  // 004CA62A mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004CA631 jz 0x004CA638
        c.edi = c.eax + 0x4u;  // 004CA633 lea edi, [eax+0x04]
        goto loc_004CA63A;  // 004CA636 jmp 0x004CA63A
    }
    c.edi = 0u;  // 004CA638 xor edi, edi
loc_004CA63A:
    Push(c, 0x7FEA58u);  // 004CA63A push 0x7FEA58
    c.ecx = c.esp + 0x18u;  // 004CA63F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004CA648);  // 004CA643 call 0x0011EB50
    c.esi = c.eax;  // 004CA648 mov esi, eax
    c.ebx = 0x2u;  // 004CA64A mov ebx, 0x02
    Push(c, 0x7FEA4Cu);  // 004CA64F push 0x7FEA4C
    c.ecx = c.esp + 0x1Cu;  // 004CA654 lea ecx, [esp+0x1C]
    W32(c.esp + 0x3Cu, c.ebx);  // 004CA658 mov [esp+0x3C], ebx
    CallAt(c, 0x0011EB50, 0x004CA661);  // 004CA65C call 0x0011EB50
    c.edx = R32(c.edi);  // 004CA661 mov edx, [edi]
    LoadSS(c, 0, R32(0x83EC18u));  // 004CA663 movss xmm0, dword ptr [0x0083EC18]
    c.ecx = c.esp + 0x1Cu;  // 004CA66B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004CA66F push ecx
    Push(c, c.esi);  // 004CA670 push esi
    Push(c, c.eax);  // 004CA671 push eax
    Push(c, c.ecx);  // 004CA672 push ecx
    c.eax = c.esp;  // 004CA673 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004CA675 mov [esp+0x30], esp
    Push(c, 0x4BE520u);  // 004CA679 push 0x4BE520
    Push(c, 0x0u);  // 004CA67E push 0x00
    Push(c, 0x0u);  // 004CA680 push 0x00
    Push(c, 0x0u);  // 004CA682 push 0x00
    Push(c, 0x0u);  // 004CA684 push 0x00
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 004CA686 mov byte ptr [esp+0x5C], 0x03
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004CA68B movss [esp+0x40], xmm0
    W32(c.eax, c.edx);  // 004CA691 mov [eax], edx
    CallAt(c, 0x004E95F0, 0x004CA698);  // 004CA693 call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 004CA698 add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 004CA69B lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 004CA69F mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x004CA6A8);  // 004CA6A3 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004CA6A8 lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 004CA6AC mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004CA6B9);  // 004CA6B4 call 0x0011D640
    c.eax = R32(0x921D6Cu);  // 004CA6B9 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004CA6C0 jz 0x004CA6C7
        c.edi = c.eax + 0x4u;  // 004CA6C2 lea edi, [eax+0x04]
        goto loc_004CA6C9;  // 004CA6C5 jmp 0x004CA6C9
    }
    c.edi = 0u;  // 004CA6C7 xor edi, edi
loc_004CA6C9:
    Push(c, 0x7FEA40u);  // 004CA6C9 push 0x7FEA40
    c.ecx = c.esp + 0x18u;  // 004CA6CE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004CA6D7);  // 004CA6D2 call 0x0011EB50
    c.esi = c.eax;  // 004CA6D7 mov esi, eax
    c.ebx = 0x4u;  // 004CA6D9 mov ebx, 0x04
    Push(c, 0x7FEA2Cu);  // 004CA6DE push 0x7FEA2C
    c.ecx = c.esp + 0x1Cu;  // 004CA6E3 lea ecx, [esp+0x1C]
    W32(c.esp + 0x3Cu, c.ebx);  // 004CA6E7 mov [esp+0x3C], ebx
    CallAt(c, 0x0011EB50, 0x004CA6F0);  // 004CA6EB call 0x0011EB50
    c.edx = R32(c.edi);  // 004CA6F0 mov edx, [edi]
    LoadSS(c, 0, R32(0x83F0E8u));  // 004CA6F2 movss xmm0, dword ptr [0x0083F0E8]
    c.ecx = c.esp + 0x1Cu;  // 004CA6FA lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004CA6FE push ecx
    Push(c, c.esi);  // 004CA6FF push esi
    Push(c, c.eax);  // 004CA700 push eax
    Push(c, c.ecx);  // 004CA701 push ecx
    c.eax = c.esp;  // 004CA702 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004CA704 mov [esp+0x30], esp
    Push(c, 0x4BE520u);  // 004CA708 push 0x4BE520
    Push(c, 0x0u);  // 004CA70D push 0x00
    Push(c, 0x0u);  // 004CA70F push 0x00
    Push(c, 0x0u);  // 004CA711 push 0x00
    Push(c, 0x0u);  // 004CA713 push 0x00
    W8(c.esp + 0x5Cu, uint8_t(0x5u));  // 004CA715 mov byte ptr [esp+0x5C], 0x05
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004CA71A movss [esp+0x40], xmm0
    W32(c.eax, c.edx);  // 004CA720 mov [eax], edx
    CallAt(c, 0x004E95F0, 0x004CA727);  // 004CA722 call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 004CA727 add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 004CA72A lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 004CA72E mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x004CA737);  // 004CA732 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004CA737 lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 004CA73B mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004CA748);  // 004CA743 call 0x0011D640
    c.eax = R32(0x921D6Cu);  // 004CA748 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004CA74F jz 0x004CA756
        c.edi = c.eax + 0x4u;  // 004CA751 lea edi, [eax+0x04]
        goto loc_004CA758;  // 004CA754 jmp 0x004CA758
    }
    c.edi = 0u;  // 004CA756 xor edi, edi
loc_004CA758:
    Push(c, 0x7FEA20u);  // 004CA758 push 0x7FEA20
    c.ecx = c.esp + 0x18u;  // 004CA75D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004CA766);  // 004CA761 call 0x0011EB50
    c.esi = c.eax;  // 004CA766 mov esi, eax
    c.ebx = 0x6u;  // 004CA768 mov ebx, 0x06
    Push(c, 0x7FEA0Cu);  // 004CA76D push 0x7FEA0C
    c.ecx = c.esp + 0x1Cu;  // 004CA772 lea ecx, [esp+0x1C]
    W32(c.esp + 0x3Cu, c.ebx);  // 004CA776 mov [esp+0x3C], ebx
    CallAt(c, 0x0011EB50, 0x004CA77F);  // 004CA77A call 0x0011EB50
    c.edx = R32(c.edi);  // 004CA77F mov edx, [edi]
    LoadSS(c, 0, R32(0x83EAF8u));  // 004CA781 movss xmm0, dword ptr [0x0083EAF8]
    c.ecx = c.esp + 0x1Cu;  // 004CA789 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004CA78D push ecx
    Push(c, c.esi);  // 004CA78E push esi
    Push(c, c.eax);  // 004CA78F push eax
    Push(c, c.ecx);  // 004CA790 push ecx
    c.eax = c.esp;  // 004CA791 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004CA793 mov [esp+0x30], esp
    Push(c, 0x4BE520u);  // 004CA797 push 0x4BE520
    Push(c, 0x0u);  // 004CA79C push 0x00
    Push(c, 0x0u);  // 004CA79E push 0x00
    Push(c, 0x0u);  // 004CA7A0 push 0x00
    Push(c, 0x0u);  // 004CA7A2 push 0x00
    W8(c.esp + 0x5Cu, uint8_t(0x7u));  // 004CA7A4 mov byte ptr [esp+0x5C], 0x07
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004CA7A9 movss [esp+0x40], xmm0
    W32(c.eax, c.edx);  // 004CA7AF mov [eax], edx
    CallAt(c, 0x004E95F0, 0x004CA7B6);  // 004CA7B1 call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 004CA7B6 add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 004CA7B9 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 004CA7BD mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x004CA7C6);  // 004CA7C1 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004CA7C6 lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 004CA7CA mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004CA7D7);  // 004CA7D2 call 0x0011D640
    c.eax = R32(0x921D6Cu);  // 004CA7D7 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004CA7DE jz 0x004CA7E5
        c.edi = c.eax + 0x4u;  // 004CA7E0 lea edi, [eax+0x04]
        goto loc_004CA7E7;  // 004CA7E3 jmp 0x004CA7E7
    }
    c.edi = 0u;  // 004CA7E5 xor edi, edi
loc_004CA7E7:
    Push(c, 0x7FEA00u);  // 004CA7E7 push 0x7FEA00
    c.ecx = c.esp + 0x18u;  // 004CA7EC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004CA7F5);  // 004CA7F0 call 0x0011EB50
    c.esi = c.eax;  // 004CA7F5 mov esi, eax
    c.ebx = 0x8u;  // 004CA7F7 mov ebx, 0x08
    Push(c, 0x7FE9F4u);  // 004CA7FC push 0x7FE9F4
    c.ecx = c.esp + 0x1Cu;  // 004CA801 lea ecx, [esp+0x1C]
    W32(c.esp + 0x3Cu, c.ebx);  // 004CA805 mov [esp+0x3C], ebx
    CallAt(c, 0x0011EB50, 0x004CA80E);  // 004CA809 call 0x0011EB50
    c.edx = R32(c.edi);  // 004CA80E mov edx, [edi]
    LoadSS(c, 0, R32(0x83EC9Cu));  // 004CA810 movss xmm0, dword ptr [0x0083EC9C]
    c.ecx = c.esp + 0x1Cu;  // 004CA818 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004CA81C push ecx
    Push(c, c.esi);  // 004CA81D push esi
    Push(c, c.eax);  // 004CA81E push eax
    Push(c, c.ecx);  // 004CA81F push ecx
    c.eax = c.esp;  // 004CA820 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004CA822 mov [esp+0x30], esp
    Push(c, 0x4BE520u);  // 004CA826 push 0x4BE520
    Push(c, 0x0u);  // 004CA82B push 0x00
    Push(c, 0x0u);  // 004CA82D push 0x00
    Push(c, 0x0u);  // 004CA82F push 0x00
    Push(c, 0x0u);  // 004CA831 push 0x00
    W8(c.esp + 0x5Cu, uint8_t(0x9u));  // 004CA833 mov byte ptr [esp+0x5C], 0x09
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004CA838 movss [esp+0x40], xmm0
    W32(c.eax, c.edx);  // 004CA83E mov [eax], edx
    CallAt(c, 0x004E95F0, 0x004CA845);  // 004CA840 call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 004CA845 add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 004CA848 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 004CA84C mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x004CA855);  // 004CA850 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004CA855 lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 004CA859 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004CA866);  // 004CA861 call 0x0011D640
    c.eax = R32(0x921D6Cu);  // 004CA866 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004CA86D jz 0x004CA874
        c.edi = c.eax + 0x4u;  // 004CA86F lea edi, [eax+0x04]
        goto loc_004CA876;  // 004CA872 jmp 0x004CA876
    }
    c.edi = 0u;  // 004CA874 xor edi, edi
loc_004CA876:
    Push(c, 0x7FEA58u);  // 004CA876 push 0x7FEA58
    c.ecx = c.esp + 0x18u;  // 004CA87B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004CA884);  // 004CA87F call 0x0011EB50
    c.esi = c.eax;  // 004CA884 mov esi, eax
    c.ebx = 0xAu;  // 004CA886 mov ebx, 0x0A
    Push(c, 0x7FEA4Cu);  // 004CA88B push 0x7FEA4C
    c.ecx = c.esp + 0x1Cu;  // 004CA890 lea ecx, [esp+0x1C]
    W32(c.esp + 0x3Cu, c.ebx);  // 004CA894 mov [esp+0x3C], ebx
    CallAt(c, 0x0011EB50, 0x004CA89D);  // 004CA898 call 0x0011EB50
    c.edx = R32(c.edi);  // 004CA89D mov edx, [edi]
    LoadSS(c, 0, R32(0x7FE9F0u));  // 004CA89F movss xmm0, dword ptr [0x007FE9F0]
    c.ecx = c.esp + 0x1Cu;  // 004CA8A7 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004CA8AB push ecx
    Push(c, c.esi);  // 004CA8AC push esi
    Push(c, c.eax);  // 004CA8AD push eax
    Push(c, c.ecx);  // 004CA8AE push ecx
    c.eax = c.esp;  // 004CA8AF mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004CA8B1 mov [esp+0x30], esp
    Push(c, 0x4BE520u);  // 004CA8B5 push 0x4BE520
    Push(c, 0x0u);  // 004CA8BA push 0x00
    Push(c, 0x0u);  // 004CA8BC push 0x00
    Push(c, 0x0u);  // 004CA8BE push 0x00
    Push(c, 0x0u);  // 004CA8C0 push 0x00
    W8(c.esp + 0x5Cu, uint8_t(0xBu));  // 004CA8C2 mov byte ptr [esp+0x5C], 0x0B
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004CA8C7 movss [esp+0x40], xmm0
    W32(c.eax, c.edx);  // 004CA8CD mov [eax], edx
    CallAt(c, 0x004E95F0, 0x004CA8D4);  // 004CA8CF call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 004CA8D4 add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 004CA8D7 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 004CA8DB mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x004CA8E4);  // 004CA8DF call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004CA8E4 lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 004CA8E8 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004CA8F5);  // 004CA8F0 call 0x0011D640
    c.edi = R32(0x921D6Cu);  // 004CA8F5 mov edi, [0x00921D6C]
    if (c.edi != 0) {  // 004CA8FD jz 0x004CA904
        c.edi = c.edi + 0x4u;  // 004CA8FF add edi, 0x04
        goto loc_004CA906;  // 004CA902 jmp 0x004CA906
    }
    c.edi = 0u;  // 004CA904 xor edi, edi
loc_004CA906:
    Push(c, 0x7FEA78u);  // 004CA906 push 0x7FEA78
    c.ecx = c.esp + 0x18u;  // 004CA90B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004CA914);  // 004CA90F call 0x0011EB50
    c.esi = c.eax;  // 004CA914 mov esi, eax
    c.ebx = 0xCu;  // 004CA916 mov ebx, 0x0C
    Push(c, 0x7FEA64u);  // 004CA91B push 0x7FEA64
    c.ecx = c.esp + 0x1Cu;  // 004CA920 lea ecx, [esp+0x1C]
    W32(c.esp + 0x3Cu, c.ebx);  // 004CA924 mov [esp+0x3C], ebx
    CallAt(c, 0x0011EB50, 0x004CA92D);  // 004CA928 call 0x0011EB50
    c.edx = R32(c.edi);  // 004CA92D mov edx, [edi]
    LoadSS(c, 0, R32(0x7FE9ECu));  // 004CA92F movss xmm0, dword ptr [0x007FE9EC]
    c.ecx = c.esp + 0x1Cu;  // 004CA937 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004CA93B push ecx
    Push(c, c.esi);  // 004CA93C push esi
    Push(c, c.eax);  // 004CA93D push eax
    Push(c, c.ecx);  // 004CA93E push ecx
    c.eax = c.esp;  // 004CA93F mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004CA941 mov [esp+0x30], esp
    Push(c, 0x4BE520u);  // 004CA945 push 0x4BE520
    Push(c, 0x0u);  // 004CA94A push 0x00
    Push(c, 0x0u);  // 004CA94C push 0x00
    Push(c, 0x0u);  // 004CA94E push 0x00
    Push(c, 0x0u);  // 004CA950 push 0x00
    W8(c.esp + 0x5Cu, uint8_t(0xDu));  // 004CA952 mov byte ptr [esp+0x5C], 0x0D
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004CA957 movss [esp+0x40], xmm0
    W32(c.eax, c.edx);  // 004CA95D mov [eax], edx
    CallAt(c, 0x004E95F0, 0x004CA964);  // 004CA95F call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 004CA964 add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 004CA967 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 004CA96B mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x004CA974);  // 004CA96F call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004CA974 lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 004CA978 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004CA985);  // 004CA980 call 0x0011D640
    c.ebx = 0u;  // 004CA985 xor ebx, ebx
    W32(c.esp + 0x24u, c.ebx);  // 004CA987 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 004CA98B mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 004CA98F mov [esp+0x2C], ebx
    W32(c.esp + 0x38u, 0xEu);  // 004CA993 mov dword ptr [esp+0x38], 0x0E
    c.esi = 0x1u;  // 004CA99B mov esi, 0x01
loc_004CA9A0:
    Push(c, c.esi);  // 004CA9A0 push esi
    c.eax = c.esp + 0x20u;  // 004CA9A1 lea eax, [esp+0x20]
    Push(c, 0x7FE9E0u);  // 004CA9A5 push 0x7FE9E0
    Push(c, c.eax);  // 004CA9AA push eax
    CallAt(c, 0x0011A7D0, 0x004CA9B0);  // 004CA9AB call 0x0011A7D0
    Push(c, 0x0u);  // 004CA9B0 push 0x00
    Push(c, 0x0u);  // 004CA9B2 push 0x00
    Push(c, 0x0u);  // 004CA9B4 push 0x00
    Push(c, 0xD786B4Cu);  // 004CA9B6 push 0xD786B4C
    Push(c, c.eax);  // 004CA9BB push eax
    W8(c.esp + 0x58u, uint8_t(0xFu));  // 004CA9BC mov byte ptr [esp+0x58], 0x0F
    CallAt(c, R32(0x9221C4u), 0x004CA9C7);  // 004CA9C1 call [0x009221C4]
    c.edi = c.eax;  // 004CA9C7 mov edi, eax
    c.eax = R32(c.esp + 0x4Cu);  // 004CA9C9 mov eax, [esp+0x4C]
    c.esp = c.esp + 0x20u;  // 004CA9CD add esp, 0x20
    if (c.esi >= c.eax) {  // 004CA9D2 jb 0x004CA9E9
        c.ecx = c.esi + 0x4u;  // 004CA9D4 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 004CA9D7 push ecx
        c.edx = c.esi + 0x1u;  // 004CA9D8 lea edx, [esi+0x01]
        Push(c, c.edx);  // 004CA9DB push edx
        c.ecx = c.esp + 0x2Cu;  // 004CA9DC lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x004CA9E5);  // 004CA9E0 call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 004CA9E5 mov ebx, [esp+0x24]
    }
    c.ecx = c.esp + 0x1Cu;  // 004CA9E9 lea ecx, [esp+0x1C]
    W32(c.ebx + c.esi * 4, c.edi);  // 004CA9ED mov [ebx+esi*4], edi
    W8(c.esp + 0x38u, uint8_t(0xEu));  // 004CA9F0 mov byte ptr [esp+0x38], 0x0E
    CallAt(c, 0x0011D640, 0x004CA9FA);  // 004CA9F5 call 0x0011D640
    c.esi = c.esi + 1u;  // 004CA9FA inc esi
    c.eax = 0u;  // 004CA9FB xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0xDu)) ? 1u : 0u);  // 004CAA00 setl al
    if (c.eax != 0) goto loc_004CA9A0;  // 004CAA05 jnz 0x004CA9A0
    c.eax = R32(0x921D6Cu);  // 004CAA07 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004CAA0E jz 0x004CAA15
        c.ecx = c.eax + 0x4u;  // 004CAA10 lea ecx, [eax+0x04]
        goto loc_004CAA17;  // 004CAA13 jmp 0x004CAA17
    }
    c.ecx = 0u;  // 004CAA15 xor ecx, ecx
loc_004CAA17:
    c.eax = c.esp + 0x24u;  // 004CAA17 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004CAA1B push eax
    Push(c, c.ecx);  // 004CAA1C push ecx
    c.ecx = R32(c.ecx);  // 004CAA1D mov ecx, [ecx]
    c.eax = c.esp;  // 004CAA1F mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004CAA21 mov [esp+0x28], esp
    Push(c, 0x4C48D0u);  // 004CAA25 push 0x4C48D0
    Push(c, 0x0u);  // 004CAA2A push 0x00
    Push(c, 0x0u);  // 004CAA2C push 0x00
    Push(c, 0x0u);  // 004CAA2E push 0x00
    Push(c, 0x0u);  // 004CAA30 push 0x00
    W32(c.eax, c.ecx);  // 004CAA32 mov [eax], ecx
    CallAt(c, 0x004B1850, 0x004CAA39);  // 004CAA34 call 0x004B1850
    c.eax = R32(0x921D6Cu);  // 004CAA39 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x1Cu;  // 004CAA3E add esp, 0x1C
    if (c.eax != 0) {  // 004CAA43 jz 0x004CAA4A
        c.ecx = c.eax + 0x4u;  // 004CAA45 lea ecx, [eax+0x04]
        goto loc_004CAA4C;  // 004CAA48 jmp 0x004CAA4C
    }
    c.ecx = 0u;  // 004CAA4A xor ecx, ecx
loc_004CAA4C:
    c.edx = c.esp + 0x24u;  // 004CAA4C lea edx, [esp+0x24]
    Push(c, c.edx);  // 004CAA50 push edx
    Push(c, c.ecx);  // 004CAA51 push ecx
    c.ecx = R32(c.ecx);  // 004CAA52 mov ecx, [ecx]
    c.eax = c.esp;  // 004CAA54 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004CAA56 mov [esp+0x28], esp
    Push(c, 0x4C4B50u);  // 004CAA5A push 0x4C4B50
    Push(c, 0x0u);  // 004CAA5F push 0x00
    Push(c, 0x0u);  // 004CAA61 push 0x00
    Push(c, 0x0u);  // 004CAA63 push 0x00
    Push(c, 0x0u);  // 004CAA65 push 0x00
    W32(c.eax, c.ecx);  // 004CAA67 mov [eax], ecx
    CallAt(c, 0x004B1850, 0x004CAA6E);  // 004CAA69 call 0x004B1850
    c.eax = R32(0x921D6Cu);  // 004CAA6E mov eax, [0x00921D6C]
    c.esp = c.esp + 0x1Cu;  // 004CAA73 add esp, 0x1C
    if (c.eax != 0) {  // 004CAA78 jz 0x004CAA7F
        c.ecx = c.eax + 0x4u;  // 004CAA7A lea ecx, [eax+0x04]
        goto loc_004CAA81;  // 004CAA7D jmp 0x004CAA81
    }
    c.ecx = 0u;  // 004CAA7F xor ecx, ecx
loc_004CAA81:
    c.edx = c.esp + 0x24u;  // 004CAA81 lea edx, [esp+0x24]
    Push(c, c.edx);  // 004CAA85 push edx
    Push(c, c.ecx);  // 004CAA86 push ecx
    c.ecx = R32(c.ecx);  // 004CAA87 mov ecx, [ecx]
    c.eax = c.esp;  // 004CAA89 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004CAA8B mov [esp+0x28], esp
    Push(c, 0x4C4D70u);  // 004CAA8F push 0x4C4D70
    Push(c, 0x0u);  // 004CAA94 push 0x00
    Push(c, 0x0u);  // 004CAA96 push 0x00
    Push(c, 0x0u);  // 004CAA98 push 0x00
    Push(c, 0x0u);  // 004CAA9A push 0x00
    W32(c.eax, c.ecx);  // 004CAA9C mov [eax], ecx
    CallAt(c, 0x004B1850, 0x004CAAA3);  // 004CAA9E call 0x004B1850
    c.eax = R32(0x921D6Cu);  // 004CAAA3 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x1Cu;  // 004CAAA8 add esp, 0x1C
    if (c.eax != 0) {  // 004CAAAD jz 0x004CAAB4
        c.ecx = c.eax + 0x4u;  // 004CAAAF lea ecx, [eax+0x04]
        goto loc_004CAAB6;  // 004CAAB2 jmp 0x004CAAB6
    }
    c.ecx = 0u;  // 004CAAB4 xor ecx, ecx
loc_004CAAB6:
    c.edx = c.esp + 0x24u;  // 004CAAB6 lea edx, [esp+0x24]
    Push(c, c.edx);  // 004CAABA push edx
    Push(c, c.ecx);  // 004CAABB push ecx
    c.ecx = R32(c.ecx);  // 004CAABC mov ecx, [ecx]
    c.eax = c.esp;  // 004CAABE mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004CAAC0 mov [esp+0x28], esp
    Push(c, 0x4C50F0u);  // 004CAAC4 push 0x4C50F0
    Push(c, 0x0u);  // 004CAAC9 push 0x00
    Push(c, 0x0u);  // 004CAACB push 0x00
    Push(c, 0x0u);  // 004CAACD push 0x00
    Push(c, 0x0u);  // 004CAACF push 0x00
    W32(c.eax, c.ecx);  // 004CAAD1 mov [eax], ecx
    CallAt(c, 0x004B1850, 0x004CAAD8);  // 004CAAD3 call 0x004B1850
    c.esp = c.esp + 0x1Cu;  // 004CAAD8 add esp, 0x1C
    Push(c, 0x7FE9D4u);  // 004CAADB push 0x7FE9D4
    c.ecx = c.esp + 0x14u;  // 004CAAE0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004CAAE9);  // 004CAAE4 call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004CAAE9 mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004CAAEE push 0x00
    Push(c, 0x0u);  // 004CAAF0 push 0x00
    Push(c, 0x0u);  // 004CAAF2 push 0x00
    c.edx = c.esp + 0x1Cu;  // 004CAAF4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004CAAF8 push edx
    Push(c, c.eax);  // 004CAAF9 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x10u));  // 004CAAFA mov byte ptr [esp+0x4C], 0x10
    CallAt(c, R32(0x9221DCu), 0x004CAB05);  // 004CAAFF call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004CAB05 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004CAB08 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0xEu));  // 004CAB0C mov byte ptr [esp+0x38], 0x0E
    CallAt(c, 0x0011D640, 0x004CAB16);  // 004CAB11 call 0x0011D640
    Push(c, 0x3F99999Au);  // 004CAB16 push 0x3F99999A
    CallAt(c, 0x0011E4F0, 0x004CAB20);  // 004CAB1B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004CAB20 add esp, 0x04
    Push(c, 0x7FE9C8u);  // 004CAB23 push 0x7FE9C8
    c.ecx = c.esp + 0x14u;  // 004CAB28 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004CAB31);  // 004CAB2C call 0x0011EB50
    c.edx = R32(0x921D88u);  // 004CAB31 mov edx, [0x00921D88]
    Push(c, 0x0u);  // 004CAB37 push 0x00
    Push(c, 0x0u);  // 004CAB39 push 0x00
    Push(c, 0x0u);  // 004CAB3B push 0x00
    c.ecx = c.esp + 0x1Cu;  // 004CAB3D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004CAB41 push ecx
    Push(c, c.edx);  // 004CAB42 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x11u));  // 004CAB43 mov byte ptr [esp+0x4C], 0x11
    CallAt(c, R32(0x9221DCu), 0x004CAB4E);  // 004CAB48 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004CAB4E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004CAB51 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0xEu));  // 004CAB55 mov byte ptr [esp+0x38], 0x0E
    CallAt(c, 0x0011D640, 0x004CAB5F);  // 004CAB5A call 0x0011D640
    Push(c, 0x3F8CCCCDu);  // 004CAB5F push 0x3F8CCCCD
    CallAt(c, 0x0011E4F0, 0x004CAB69);  // 004CAB64 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004CAB69 add esp, 0x04
    Push(c, 0x7FE9BCu);  // 004CAB6C push 0x7FE9BC
    c.ecx = c.esp + 0x14u;  // 004CAB71 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004CAB7A);  // 004CAB75 call 0x0011EB50
    c.ecx = R32(0x921D88u);  // 004CAB7A mov ecx, [0x00921D88]
    Push(c, 0x0u);  // 004CAB80 push 0x00
    Push(c, 0x0u);  // 004CAB82 push 0x00
    Push(c, 0x0u);  // 004CAB84 push 0x00
    c.eax = c.esp + 0x1Cu;  // 004CAB86 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004CAB8A push eax
    Push(c, c.ecx);  // 004CAB8B push ecx
    W8(c.esp + 0x4Cu, uint8_t(0x12u));  // 004CAB8C mov byte ptr [esp+0x4C], 0x12
    CallAt(c, R32(0x9221DCu), 0x004CAB97);  // 004CAB91 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004CAB97 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004CAB9A lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0xEu));  // 004CAB9E mov byte ptr [esp+0x38], 0x0E
    CallAt(c, 0x0011D640, 0x004CABA8);  // 004CABA3 call 0x0011D640
    c.edx = R32(0x921D6Cu);  // 004CABA8 mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x924u);  // 004CABAE mov eax, [edx+0x924]
    c.ecx = 0u;  // 004CABB4 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x7u)) ? 1u : 0u);  // 004CABB9 setl cl
    c.eax = c.ecx;  // 004CABBC mov eax, ecx
    if (c.eax == 0) goto loc_004CABE9;  // 004CABC0 jz 0x004CABE9
loc_004CABC2:
    Push(c, 0x40400000u);  // 004CABC2 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x004CABCC);  // 004CABC7 call 0x0011E4F0
    c.edx = R32(0x921D6Cu);  // 004CABCC mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x924u);  // 004CABD2 mov eax, [edx+0x924]
    c.ecx = 0u;  // 004CABD8 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 004CABDA add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x7u)) ? 1u : 0u);  // 004CABE0 setl cl
    c.eax = c.ecx;  // 004CABE3 mov eax, ecx
    if (c.eax != 0) goto loc_004CABC2;  // 004CABE7 jnz 0x004CABC2
loc_004CABE9:
    c.edx = c.esp + 0x20u;  // 004CABE9 lea edx, [esp+0x20]
    c.esi = c.esi | 0xFFFFFFFFu;  // 004CABED or esi, 0xFFFFFFFF
    Push(c, c.edx);  // 004CABF0 push edx
    W32(c.esp + 0x10u, c.esi);  // 004CABF1 mov [esp+0x10], esi
    CallAt(c, R32(0x92248Cu), 0x004CABFB);  // 004CABF5 call [0x0092248C]
    c.eax = R32(c.eax);  // 004CABFB mov eax, [eax]
    Push(c, 0x0u);  // 004CABFD push 0x00
    Push(c, c.eax);  // 004CABFF push eax
    W32(c.esp + 0x18u, c.eax);  // 004CAC00 mov [esp+0x18], eax
    CallAt(c, R32(0x922A48u), 0x004CAC0A);  // 004CAC04 call [0x00922A48]
    c.eax = R32(c.esp + 0x18u);  // 004CAC0A mov eax, [esp+0x18]
    Push(c, 0x0u);  // 004CAC0E push 0x00
    Push(c, c.eax);  // 004CAC10 push eax
    CallAt(c, R32(0x922A50u), 0x004CAC17);  // 004CAC11 call [0x00922A50]
    c.ecx = R32(c.esp + 0x20u);  // 004CAC17 mov ecx, [esp+0x20]
    Push(c, 0x0u);  // 004CAC1B push 0x00
    Push(c, c.ecx);  // 004CAC1D push ecx
    CallAt(c, R32(0x922A68u), 0x004CAC24);  // 004CAC1E call [0x00922A68]
    c.esp = c.esp + 0x1Cu;  // 004CAC24 add esp, 0x1C
    Push(c, 0x7F51F8u);  // 004CAC27 push 0x7F51F8
    c.ecx = c.esp + 0x14u;  // 004CAC2C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004CAC35);  // 004CAC30 call 0x0011EB50
    Push(c, 0x1E0u);  // 004CAC35 push 0x1E0
    Push(c, 0x280u);  // 004CAC3A push 0x280
    c.edx = c.esp + 0x18u;  // 004CAC3F lea edx, [esp+0x18]
    Push(c, c.edx);  // 004CAC43 push edx
    c.eax = c.esp + 0x18u;  // 004CAC44 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004CAC48 push eax
    W8(c.esp + 0x48u, uint8_t(0x13u));  // 004CAC49 mov byte ptr [esp+0x48], 0x13
    CallAt(c, R32(0x9228ECu), 0x004CAC54);  // 004CAC4E call [0x009228EC]
    c.esp = c.esp + 0x10u;  // 004CAC54 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004CAC57 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0xEu));  // 004CAC5B mov byte ptr [esp+0x38], 0x0E
    CallAt(c, 0x0011D640, 0x004CAC65);  // 004CAC60 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 004CAC65 mov ecx, [esp+0x0C]
    Push(c, 0x0u);  // 004CAC69 push 0x00
    Push(c, c.ecx);  // 004CAC6B push ecx
    CallAt(c, R32(0x922A78u), 0x004CAC72);  // 004CAC6C call [0x00922A78]
    c.edx = c.esp + 0x14u;  // 004CAC72 lea edx, [esp+0x14]
    Push(c, 0x40000000u);  // 004CAC76 push 0x40000000
    Push(c, c.edx);  // 004CAC7B push edx
    CallAt(c, R32(0x92290Cu), 0x004CAC82);  // 004CAC7C call [0x0092290C]
    c.eax = R32(c.esp + 0x1Cu);  // 004CAC82 mov eax, [esp+0x1C]
    Push(c, 0xFFu);  // 004CAC86 push 0xFF
    Push(c, c.eax);  // 004CAC8B push eax
    CallAt(c, R32(0x922A78u), 0x004CAC92);  // 004CAC8C call [0x00922A78]
    Push(c, 0x40000000u);  // 004CAC92 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x004CAC9C);  // 004CAC97 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 004CAC9C add esp, 0x1C
    Push(c, 0x82BC48u);  // 004CAC9F push 0x82BC48
    c.ecx = c.esp + 0x14u;  // 004CACA4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004CACAD);  // 004CACA8 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 004CACAD lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004CACB1 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x14u));  // 004CACB2 mov byte ptr [esp+0x3C], 0x14
    CallAt(c, R32(0x922434u), 0x004CACBD);  // 004CACB7 call [0x00922434]
    c.esp = c.esp + 0x4u;  // 004CACBD add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 004CACC0 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0xEu));  // 004CACC4 mov byte ptr [esp+0x38], 0x0E
    CallAt(c, 0x0011D640, 0x004CACCE);  // 004CACC9 call 0x0011D640
    ua = c.ebx;
    W32(c.esp + 0x38u, c.esi);  // 004CACD0 mov [esp+0x38], esi
    if (ua != 0) {  // 004CACD4 jz 0x004CACDF
        Push(c, c.ebx);  // 004CACD6 push ebx
        CallAt(c, 0x002F5E10, 0x004CACDC);  // 004CACD7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004CACDC add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 004CACDF mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 004CACE3 pop edi
    c.esi = Pop(c);  // 004CACE4 pop esi
    W32(c.fs_base, c.ecx);  // 004CACE5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004CACEC pop ebx
    c.esp = c.esp + 0x30u;  // 004CACED add esp, 0x30
    return Ret(c);  // 004CACF0 ret
}

// BroLvl_tunisia_SetupTanks (004CB970): calls the script interface's GScr_GetCvarInt ("notank"), the script interface's GScr_SetHudMode, the script interface's GScr_GetEntArray ("m13_crossroads_1"), DynArray_Resize, the script interface's GScr_GetEntArray ("m13_crossroads_2"), DynArray_Resize, the script interface's GameApi_SetFloat897954, the script interface's GameApi_SetFloat897958, the script interface's GameApi_SetFloat89795C, the script interface's GameApi_SetGlobal897960, BroLvl_tunisia_DuststormFx ("artillery_dirt"), Nop_00123660, Scr_GetEntArray ("friendly"), the script interface's GScr_GetEntArray ("friendlytank_1"), the script interface's GScr_GetEntArray ("temptank"), the script interface's GScr_GetEntArray ("tempwagon"), the script interface's GScr_GetEntArray ("temptank2"), the script interface's GScr_GetEntArray ("tempwagon2"), the script interface's GScr_Delete (4 times), DynArray_Resize, ScrField_h35ee66af, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, ScrField_Default_DE065107, DynArray_Resize, the script interface's ScrEnt_SetHealth, DynArray_Resize, ScrField_ha22fa6ba, DynArray_Resize, ScrField_Default_C904BB71, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_tunisia_OnRampNoteworthy, BroLvl_tunisia_Wait_MusicPlay; threads of BroScr_TankInit_8; in an SEH frame, its script strings released
void BroLvl_tunisia_SetupTanks(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004CB970 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004CB976 push 0xFFFFFFFF
    Push(c, 0x344BFCu);  // 004CB978 push 0x344BFC
    Push(c, c.eax);  // 004CB97D push eax
    W32(c.fs_base, c.esp);  // 004CB97E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004CB985 sub esp, 0x08
    Push(c, c.ebx);  // 004CB988 push ebx
    Push(c, c.ebp);  // 004CB989 push ebp
    Push(c, c.esi);  // 004CB98A push esi
    Push(c, c.edi);  // 004CB98B push edi
    Push(c, 0x7FEAF8u);  // 004CB98C push 0x7FEAF8
    CallAt(c, R32(0x9222DCu), 0x004CB997);  // 004CB991 call [0x009222DC]
    c.esp = c.esp + 0x4u;  // 004CB997 add esp, 0x04
    if (c.eax != 0x1u) {  // 004CB99D jz 0x004CB9AA
        Push(c, 0x3u);  // 004CB99F push 0x03
        CallAt(c, R32(0x922360u), 0x004CB9A7);  // 004CB9A1 call [0x00922360]
        c.esp = c.esp + 0x4u;  // 004CB9A7 add esp, 0x04
    }
    c.eax = R32(0x921D6Cu);  // 004CB9AA mov eax, [0x00921D6C]
    W32(c.eax + 0x89Cu, 0xFu);  // 004CB9AF mov dword ptr [eax+0x89C], 0x0F
    c.ecx = R32(0x921D6Cu);  // 004CB9B9 mov ecx, [0x00921D6C]
    c.ebx = 0u;  // 004CB9BF xor ebx, ebx
    W32(c.ecx + 0x918u, c.ebx);  // 004CB9C1 mov [ecx+0x918], ebx
    c.edx = R32(0x921D6Cu);  // 004CB9C7 mov edx, [0x00921D6C]
    W32(c.edx + 0x92Cu, 0xAu);  // 004CB9CD mov dword ptr [edx+0x92C], 0x0A
    c.eax = R32(0x921D6Cu);  // 004CB9D7 mov eax, [0x00921D6C]
    Push(c, 0x7FEAE4u);  // 004CB9DC push 0x7FEAE4
    c.ecx = c.esp + 0x14u;  // 004CB9E1 lea ecx, [esp+0x14]
    W32(c.eax + 0x908u, c.ebx);  // 004CB9E5 mov [eax+0x908], ebx
    CallAt(c, 0x0011EB50, 0x004CB9F0);  // 004CB9EB call 0x0011EB50
    Push(c, c.ebx);  // 004CB9F0 push ebx
    Push(c, c.ebx);  // 004CB9F1 push ebx
    Push(c, c.ebx);  // 004CB9F2 push ebx
    c.ecx = c.esp + 0x1Cu;  // 004CB9F3 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004CB9F7 push 0xD786B4C
    Push(c, c.ecx);  // 004CB9FC push ecx
    W32(c.esp + 0x34u, c.ebx);  // 004CB9FD mov [esp+0x34], ebx
    CallAt(c, R32(0x9221C4u), 0x004CBA07);  // 004CBA01 call [0x009221C4]
    c.esi = R32(0x921D6Cu);  // 004CBA07 mov esi, [0x00921D6C]
    c.esi = c.esi + 0x8C8u;  // 004CBA0D add esi, 0x8C8
    c.edi = c.eax;  // 004CBA13 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 004CBA15 mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 004CBA18 add esp, 0x14
    if (c.eax <= c.ebx) {  // 004CBA1D jnbe 0x004CBA2A
        Push(c, 0x4u);  // 004CBA1F push 0x04
        Push(c, 0x1u);  // 004CBA21 push 0x01
        c.ecx = c.esi;  // 004CBA23 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004CBA2A);  // 004CBA25 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004CBA2A mov esi, [esi]
    W32(c.esi, c.edi);  // 004CBA2C mov [esi], edi
    c.esi = c.esi | 0xFFFFFFFFu;  // 004CBA2E or esi, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 004CBA31 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.esi);  // 004CBA35 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x004CBA3E);  // 004CBA39 call 0x0011D640
    Push(c, 0x7FEAD0u);  // 004CBA3E push 0x7FEAD0
    c.ecx = c.esp + 0x14u;  // 004CBA43 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004CBA4C);  // 004CBA47 call 0x0011EB50
    Push(c, c.ebx);  // 004CBA4C push ebx
    Push(c, c.ebx);  // 004CBA4D push ebx
    Push(c, c.ebx);  // 004CBA4E push ebx
    c.edx = c.esp + 0x1Cu;  // 004CBA4F lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004CBA53 push 0xD786B4C
    Push(c, c.edx);  // 004CBA58 push edx
    W32(c.esp + 0x34u, 0x1u);  // 004CBA59 mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221C4u), 0x004CBA67);  // 004CBA61 call [0x009221C4]
    c.ebp = R32(0x921D6Cu);  // 004CBA67 mov ebp, [0x00921D6C]
    c.ebp = c.ebp + 0x8C8u;  // 004CBA6D add ebp, 0x8C8
    c.edi = c.eax;  // 004CBA73 mov edi, eax
    c.eax = R32(c.ebp + 0x8u);  // 004CBA75 mov eax, [ebp+0x08]
    c.esp = c.esp + 0x14u;  // 004CBA78 add esp, 0x14
    if (c.eax <= 0x1u) {  // 004CBA7E jnbe 0x004CBA8B
        Push(c, 0x5u);  // 004CBA80 push 0x05
        Push(c, 0x2u);  // 004CBA82 push 0x02
        c.ecx = c.ebp;  // 004CBA84 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004CBA8B);  // 004CBA86 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004CBA8B mov eax, [ebp]
    c.eax = c.eax + 0x4u;  // 004CBA8E add eax, 0x04
    c.ecx = c.esp + 0x10u;  // 004CBA91 lea ecx, [esp+0x10]
    W32(c.eax, c.edi);  // 004CBA95 mov [eax], edi
    W32(c.esp + 0x20u, c.esi);  // 004CBA97 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x004CBAA0);  // 004CBA9B call 0x0011D640
    c.eax = R32(0x921D6Cu);  // 004CBAA0 mov eax, [0x00921D6C]
    W8(c.eax + 0x848u, uint8_t(0x0u));  // 004CBAA5 mov byte ptr [eax+0x848], 0x00
    c.ecx = R32(0x921D6Cu);  // 004CBAAC mov ecx, [0x00921D6C]
    W8(c.ecx + 0x888u, uint8_t(0x0u));  // 004CBAB2 mov byte ptr [ecx+0x888], 0x00
    c.edx = R32(0x921D6Cu);  // 004CBAB9 mov edx, [0x00921D6C]
    W32(c.edx + 0x8B4u, c.ebx);  // 004CBABF mov [edx+0x8B4], ebx
    c.eax = R32(0x921D6Cu);  // 004CBAC5 mov eax, [0x00921D6C]
    W32(c.eax + 0x8ACu, c.ebx);  // 004CBACA mov [eax+0x8AC], ebx
    c.ecx = R32(0x921D6Cu);  // 004CBAD0 mov ecx, [0x00921D6C]
    W32(c.ecx + 0x884u, c.ebx);  // 004CBAD6 mov [ecx+0x884], ebx
    c.edx = R32(0x921D6Cu);  // 004CBADC mov edx, [0x00921D6C]
    W32(c.edx + 0x8FCu, c.ebx);  // 004CBAE2 mov [edx+0x8FC], ebx
    c.eax = R32(0x921D6Cu);  // 004CBAE8 mov eax, [0x00921D6C]
    W32(c.eax + 0x868u, c.ebx);  // 004CBAED mov [eax+0x868], ebx
    c.ecx = R32(0x921D6Cu);  // 004CBAF3 mov ecx, [0x00921D6C]
    W32(c.ecx + 0x8F8u, c.ebx);  // 004CBAF9 mov [ecx+0x8F8], ebx
    c.edx = R32(0x921D6Cu);  // 004CBAFF mov edx, [0x00921D6C]
    Push(c, 0x3F933333u);  // 004CBB05 push 0x3F933333
    W32(c.edx + 0x924u, c.ebx);  // 004CBB0A mov [edx+0x924], ebx
    CallAt(c, R32(0x922A14u), 0x004CBB16);  // 004CBB10 call [0x00922A14]
    Push(c, 0x3F8CCCCDu);  // 004CBB16 push 0x3F8CCCCD
    CallAt(c, R32(0x922A18u), 0x004CBB21);  // 004CBB1B call [0x00922A18]
    Push(c, 0x3F800000u);  // 004CBB21 push 0x3F800000
    CallAt(c, R32(0x922A1Cu), 0x004CBB2C);  // 004CBB26 call [0x00922A1C]
    Push(c, 0x4u);  // 004CBB2C push 0x04
    CallAt(c, R32(0x922A20u), 0x004CBB34);  // 004CBB2E call [0x00922A20]
    c.ecx = R32(0x921D6Cu);  // 004CBB34 mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x10u;  // 004CBB3A add esp, 0x10
    Push(c, 0x7F7C7Cu);  // 004CBB3D push 0x7F7C7C
    c.ecx = c.ecx + 0x264u;  // 004CBB42 add ecx, 0x264
    CallAt(c, 0x0011DD20, 0x004CBB4D);  // 004CBB48 call 0x0011DD20
    CallAt(c, 0x004B4790, 0x004CBB52);  // 004CBB4D call 0x004B4790
    CallAt(c, 0x00123660, 0x004CBB57);  // 004CBB52 call 0x00123660
    Push(c, 0x82DCD8u);  // 004CBB57 push 0x82DCD8
    c.ecx = c.esp + 0x14u;  // 004CBB5C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004CBB65);  // 004CBB60 call 0x0011EB50
    c.ecx = R32(0x921D6Cu);  // 004CBB65 mov ecx, [0x00921D6C]
    Push(c, c.ebx);  // 004CBB6B push ebx
    c.ecx = c.ecx + 0x90Cu;  // 004CBB6C add ecx, 0x90C
    Push(c, c.ecx);  // 004CBB72 push ecx
    c.eax = 0x2D36ED4Eu;  // 004CBB73 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 004CBB78 push eax
    c.edx = c.esp + 0x1Cu;  // 004CBB79 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004CBB7D push edx
    W32(c.esp + 0x30u, 0x2u);  // 004CBB7E mov dword ptr [esp+0x30], 0x02
    CallAt(c, 0x0011F5D0, 0x004CBB8B);  // 004CBB86 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004CBB8B add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004CBB8E lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.esi);  // 004CBB92 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x004CBB9B);  // 004CBB96 call 0x0011D640
    Push(c, 0x7FEAC0u);  // 004CBB9B push 0x7FEAC0
    c.ecx = c.esp + 0x14u;  // 004CBBA0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004CBBA9);  // 004CBBA4 call 0x0011EB50
    Push(c, c.ebx);  // 004CBBA9 push ebx
    Push(c, c.ebx);  // 004CBBAA push ebx
    Push(c, c.ebx);  // 004CBBAB push ebx
    c.eax = c.esp + 0x1Cu;  // 004CBBAC lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004CBBB0 push 0xD786B4C
    Push(c, c.eax);  // 004CBBB5 push eax
    W32(c.esp + 0x34u, 0x3u);  // 004CBBB6 mov dword ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9221C4u), 0x004CBBC4);  // 004CBBBE call [0x009221C4]
    c.ecx = R32(0x921D6Cu);  // 004CBBC4 mov ecx, [0x00921D6C]
    W32(c.ecx + 0x858u, c.eax);  // 004CBBCA mov [ecx+0x858], eax
    c.esp = c.esp + 0x14u;  // 004CBBD0 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004CBBD3 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.esi);  // 004CBBD7 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x004CBBE0);  // 004CBBDB call 0x0011D640
    Push(c, 0x7FEAB4u);  // 004CBBE0 push 0x7FEAB4
    c.ecx = c.esp + 0x14u;  // 004CBBE5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004CBBEE);  // 004CBBE9 call 0x0011EB50
    W32(c.esp + 0x20u, 0x4u);  // 004CBBEE mov dword ptr [esp+0x20], 0x04
    Push(c, 0x1u);  // 004CBBF6 push 0x01
    Push(c, c.ebx);  // 004CBBF8 push ebx
    Push(c, c.ebx);  // 004CBBF9 push ebx
    c.edx = c.esp + 0x1Cu;  // 004CBBFA lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004CBBFE push 0xD786B4C
    Push(c, c.edx);  // 004CBC03 push edx
    CallAt(c, R32(0x9221C4u), 0x004CBC0A);  // 004CBC04 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004CBC0A add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004CBC0D lea ecx, [esp+0x10]
    c.edi = c.eax;  // 004CBC11 mov edi, eax
    W32(c.esp + 0x20u, c.esi);  // 004CBC13 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x004CBC1C);  // 004CBC17 call 0x0011D640
    Push(c, 0x7FEAA8u);  // 004CBC1C push 0x7FEAA8
    c.ecx = c.esp + 0x14u;  // 004CBC21 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004CBC2A);  // 004CBC25 call 0x0011EB50
    Push(c, 0x1u);  // 004CBC2A push 0x01
    Push(c, c.ebx);  // 004CBC2C push ebx
    Push(c, c.ebx);  // 004CBC2D push ebx
    c.eax = c.esp + 0x1Cu;  // 004CBC2E lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004CBC32 push 0xD786B4C
    Push(c, c.eax);  // 004CBC37 push eax
    W32(c.esp + 0x34u, 0x5u);  // 004CBC38 mov dword ptr [esp+0x34], 0x05
    CallAt(c, R32(0x9221C4u), 0x004CBC46);  // 004CBC40 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004CBC46 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004CBC49 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 004CBC4D mov ebp, eax
    W32(c.esp + 0x20u, c.esi);  // 004CBC4F mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x004CBC58);  // 004CBC53 call 0x0011D640
    Push(c, 0x7FEA9Cu);  // 004CBC58 push 0x7FEA9C
    c.ecx = c.esp + 0x14u;  // 004CBC5D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004CBC66);  // 004CBC61 call 0x0011EB50
    Push(c, 0x1u);  // 004CBC66 push 0x01
    Push(c, c.ebx);  // 004CBC68 push ebx
    Push(c, c.ebx);  // 004CBC69 push ebx
    c.ecx = c.esp + 0x1Cu;  // 004CBC6A lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004CBC6E push 0xD786B4C
    Push(c, c.ecx);  // 004CBC73 push ecx
    W32(c.esp + 0x34u, 0x6u);  // 004CBC74 mov dword ptr [esp+0x34], 0x06
    CallAt(c, R32(0x9221C4u), 0x004CBC82);  // 004CBC7C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004CBC82 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004CBC85 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 004CBC89 mov ebx, eax
    W32(c.esp + 0x20u, c.esi);  // 004CBC8B mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x004CBC94);  // 004CBC8F call 0x0011D640
    Push(c, 0x7FEA90u);  // 004CBC94 push 0x7FEA90
    c.ecx = c.esp + 0x14u;  // 004CBC99 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004CBCA2);  // 004CBC9D call 0x0011EB50
    Push(c, 0x1u);  // 004CBCA2 push 0x01
    Push(c, 0x0u);  // 004CBCA4 push 0x00
    Push(c, 0x0u);  // 004CBCA6 push 0x00
    c.edx = c.esp + 0x1Cu;  // 004CBCA8 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004CBCAC push 0xD786B4C
    Push(c, c.edx);  // 004CBCB1 push edx
    W32(c.esp + 0x34u, 0x7u);  // 004CBCB2 mov dword ptr [esp+0x34], 0x07
    CallAt(c, R32(0x9221C4u), 0x004CBCC0);  // 004CBCBA call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004CBCC0 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004CBCC3 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 004CBCC7 mov [esp+0x14], eax
    W32(c.esp + 0x20u, c.esi);  // 004CBCCB mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x004CBCD4);  // 004CBCCF call 0x0011D640
    Push(c, c.edi);  // 004CBCD4 push edi
    CallAt(c, R32(0x922540u), 0x004CBCDB);  // 004CBCD5 call [0x00922540]
    Push(c, c.ebp);  // 004CBCDB push ebp
    CallAt(c, R32(0x922540u), 0x004CBCE2);  // 004CBCDC call [0x00922540]
    Push(c, c.ebx);  // 004CBCE2 push ebx
    CallAt(c, R32(0x922540u), 0x004CBCE9);  // 004CBCE3 call [0x00922540]
    c.eax = R32(c.esp + 0x20u);  // 004CBCE9 mov eax, [esp+0x20]
    Push(c, c.eax);  // 004CBCED push eax
    CallAt(c, R32(0x922540u), 0x004CBCF4);  // 004CBCEE call [0x00922540]
    c.eax = R32(0x921D6Cu);  // 004CBCF4 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x914u);  // 004CBCF9 mov ecx, [eax+0x914]
    c.esp = c.esp + 0x10u;  // 004CBCFF add esp, 0x10
    if (int32_t(c.ecx) <= 0) goto loc_004CBFFC;  // 004CBD04 jle 0x004CBFFC
    c.ebx = 0u;  // 004CBD0A xor ebx, ebx
    c.esi = 0x1u;  // 004CBD0C mov esi, 0x01
loc_004CBD11:
    c.edi = c.eax + 0x90Cu;  // 004CBD11 lea edi, [eax+0x90C]
    c.eax = R32(c.edi + 0x8u);  // 004CBD17 mov eax, [edi+0x08]
    c.ebp = c.esi - 0x1u;  // 004CBD1A lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 004CBD1F jb 0x004CBD2D
        c.ecx = c.esi + 0x3u;  // 004CBD21 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 004CBD24 push ecx
        Push(c, c.esi);  // 004CBD25 push esi
        c.ecx = c.edi;  // 004CBD26 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CBD2D);  // 004CBD28 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CBD2D mov eax, [edi]
    c.edx = R32(c.eax + c.ebx * 1);  // 004CBD2F mov edx, [eax+ebx*1]
    Push(c, c.ecx);  // 004CBD32 push ecx
    c.eax = c.eax + c.ebx;  // 004CBD33 add eax, ebx
    c.ecx = c.esp;  // 004CBD35 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004CBD37 mov [esp+0x14], esp
    W32(c.ecx, c.edx);  // 004CBD3B mov [ecx], edx
    CallAt(c, 0x0012A9E0, 0x004CBD42);  // 004CBD3D call 0x0012A9E0
    LoadSS(c, 0, R32(0x83EB58u));  // 004CBD42 movss xmm0, dword ptr [0x0083EB58]
    W32(c.eax, c.xmm[0].u[0]);  // 004CBD4A movss [eax], xmm0
    c.edi = R32(0x921D6Cu);  // 004CBD4E mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x914u);  // 004CBD54 mov eax, [edi+0x914]
    c.edi = c.edi + 0x90Cu;  // 004CBD5A add edi, 0x90C
    c.esp = c.esp + 0x4u;  // 004CBD60 add esp, 0x04
    if (c.ebp >= c.eax) {  // 004CBD65 jb 0x004CBD73
        c.eax = c.esi + 0x3u;  // 004CBD67 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004CBD6A push eax
        Push(c, c.esi);  // 004CBD6B push esi
        c.ecx = c.edi;  // 004CBD6C mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CBD73);  // 004CBD6E call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CBD73 mov eax, [edi]
    c.edi = R32(c.eax + c.ebx * 1);  // 004CBD75 mov edi, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004CBD78 add eax, ebx
    Push(c, 0xCu);  // 004CBD7A push 0x0C
    CallAt(c, R32(0x922928u), 0x004CBD82);  // 004CBD7C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004CBD82 add esp, 0x04
    if (c.eax != 0) {  // 004CBD87 jz 0x004CBD9B
        W32(c.eax, 0x7F5BA0u);  // 004CBD89 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x167BD0u);  // 004CBD8F mov dword ptr [eax+0x04], 0x167BD0
        W32(c.eax + 0x8u, c.edi);  // 004CBD96 mov [eax+0x08], edi
        goto loc_004CBD9D;  // 004CBD99 jmp 0x004CBD9D
    }
    c.eax = 0u;  // 004CBD9B xor eax, eax
loc_004CBD9D:
    Push(c, 0x0u);  // 004CBD9D push 0x00
    Push(c, c.eax);  // 004CBD9F push eax
    Push(c, c.edi);  // 004CBDA0 push edi
    Push(c, 0x0u);  // 004CBDA1 push 0x00
    Push(c, 0x0u);  // 004CBDA3 push 0x00
    Push(c, 0x0u);  // 004CBDA5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004CBDAD);  // 004CBDA7 call [0x0092216C]
    c.edi = R32(0x921D6Cu);  // 004CBDAD mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x914u);  // 004CBDB3 mov eax, [edi+0x914]
    c.edi = c.edi + 0x90Cu;  // 004CBDB9 add edi, 0x90C
    c.esp = c.esp + 0x18u;  // 004CBDBF add esp, 0x18
    if (c.ebp >= c.eax) {  // 004CBDC4 jb 0x004CBDD2
        c.ecx = c.esi + 0x3u;  // 004CBDC6 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 004CBDC9 push ecx
        Push(c, c.esi);  // 004CBDCA push esi
        c.ecx = c.edi;  // 004CBDCB mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CBDD2);  // 004CBDCD call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CBDD2 mov eax, [edi]
    c.edi = R32(c.eax + c.ebx * 1);  // 004CBDD4 mov edi, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004CBDD7 add eax, ebx
    Push(c, 0xCu);  // 004CBDD9 push 0x0C
    CallAt(c, R32(0x922928u), 0x004CBDE1);  // 004CBDDB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004CBDE1 add esp, 0x04
    if (c.eax != 0) {  // 004CBDE6 jz 0x004CBDFA
        W32(c.eax, 0x7F5BA0u);  // 004CBDE8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CB7C0u);  // 004CBDEE mov dword ptr [eax+0x04], 0x4CB7C0
        W32(c.eax + 0x8u, c.edi);  // 004CBDF5 mov [eax+0x08], edi
        goto loc_004CBDFC;  // 004CBDF8 jmp 0x004CBDFC
    }
    c.eax = 0u;  // 004CBDFA xor eax, eax
loc_004CBDFC:
    Push(c, 0x0u);  // 004CBDFC push 0x00
    Push(c, c.eax);  // 004CBDFE push eax
    Push(c, c.edi);  // 004CBDFF push edi
    Push(c, 0x0u);  // 004CBE00 push 0x00
    Push(c, 0x0u);  // 004CBE02 push 0x00
    Push(c, 0x0u);  // 004CBE04 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004CBE0C);  // 004CBE06 call [0x0092216C]
    c.edi = R32(0x921D6Cu);  // 004CBE0C mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x914u);  // 004CBE12 mov eax, [edi+0x914]
    c.edi = c.edi + 0x90Cu;  // 004CBE18 add edi, 0x90C
    c.esp = c.esp + 0x18u;  // 004CBE1E add esp, 0x18
    if (c.ebp >= c.eax) {  // 004CBE23 jb 0x004CBE31
        c.edx = c.esi + 0x3u;  // 004CBE25 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004CBE28 push edx
        Push(c, c.esi);  // 004CBE29 push esi
        c.ecx = c.edi;  // 004CBE2A mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CBE31);  // 004CBE2C call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CBE31 mov eax, [edi]
    Push(c, c.ecx);  // 004CBE33 push ecx
    c.eax = c.eax + c.ebx;  // 004CBE34 add eax, ebx
    c.eax = R32(c.eax);  // 004CBE36 mov eax, [eax]
    c.ecx = c.esp;  // 004CBE38 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004CBE3A mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 004CBE3E mov [ecx], eax
    CallAt(c, 0x00129890, 0x004CBE45);  // 004CBE40 call 0x00129890
    W32(c.eax, 0x1u);  // 004CBE45 mov dword ptr [eax], 0x01
    c.edi = R32(0x921D6Cu);  // 004CBE4B mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x914u);  // 004CBE51 mov eax, [edi+0x914]
    c.edi = c.edi + 0x90Cu;  // 004CBE57 add edi, 0x90C
    c.esp = c.esp + 0x4u;  // 004CBE5D add esp, 0x04
    if (c.ebp >= c.eax) {  // 004CBE62 jb 0x004CBE70
        c.ecx = c.esi + 0x3u;  // 004CBE64 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 004CBE67 push ecx
        Push(c, c.esi);  // 004CBE68 push esi
        c.ecx = c.edi;  // 004CBE69 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CBE70);  // 004CBE6B call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CBE70 mov eax, [edi]
    c.edx = R32(c.eax + c.ebx * 1);  // 004CBE72 mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004CBE75 add eax, ebx
    Push(c, 0x1388u);  // 004CBE77 push 0x1388
    Push(c, c.edx);  // 004CBE7C push edx
    CallAt(c, R32(0x922B94u), 0x004CBE83);  // 004CBE7D call [0x00922B94]
    c.edi = R32(0x921D6Cu);  // 004CBE83 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x914u);  // 004CBE89 mov eax, [edi+0x914]
    c.edi = c.edi + 0x90Cu;  // 004CBE8F add edi, 0x90C
    c.esp = c.esp + 0x8u;  // 004CBE95 add esp, 0x08
    if (c.ebp >= c.eax) {  // 004CBE9A jb 0x004CBEA8
        c.eax = c.esi + 0x3u;  // 004CBE9C lea eax, [esi+0x03]
        Push(c, c.eax);  // 004CBE9F push eax
        Push(c, c.esi);  // 004CBEA0 push esi
        c.ecx = c.edi;  // 004CBEA1 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CBEA8);  // 004CBEA3 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CBEA8 mov eax, [edi]
    c.edx = R32(c.eax + c.ebx * 1);  // 004CBEAA mov edx, [eax+ebx*1]
    Push(c, c.ecx);  // 004CBEAD push ecx
    c.eax = c.eax + c.ebx;  // 004CBEAE add eax, ebx
    c.ecx = c.esp;  // 004CBEB0 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004CBEB2 mov [esp+0x14], esp
    W32(c.ecx, c.edx);  // 004CBEB6 mov [ecx], edx
    CallAt(c, 0x00129ED0, 0x004CBEBD);  // 004CBEB8 call 0x00129ED0
    LoadSS(c, 0, R32(0x7FEA8Cu));  // 004CBEBD movss xmm0, dword ptr [0x007FEA8C]
    W32(c.eax, c.xmm[0].u[0]);  // 004CBEC5 movss [eax], xmm0
    c.edi = R32(0x921D6Cu);  // 004CBEC9 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x914u);  // 004CBECF mov eax, [edi+0x914]
    c.edi = c.edi + 0x90Cu;  // 004CBED5 add edi, 0x90C
    c.esp = c.esp + 0x4u;  // 004CBEDB add esp, 0x04
    if (c.ebp >= c.eax) {  // 004CBEE0 jb 0x004CBEEE
        c.eax = c.esi + 0x3u;  // 004CBEE2 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004CBEE5 push eax
        Push(c, c.esi);  // 004CBEE6 push esi
        c.ecx = c.edi;  // 004CBEE7 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CBEEE);  // 004CBEE9 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CBEEE mov eax, [edi]
    c.edx = R32(c.eax + c.ebx * 1);  // 004CBEF0 mov edx, [eax+ebx*1]
    Push(c, c.ecx);  // 004CBEF3 push ecx
    c.eax = c.eax + c.ebx;  // 004CBEF4 add eax, ebx
    c.ecx = c.esp;  // 004CBEF6 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004CBEF8 mov [esp+0x14], esp
    W32(c.ecx, c.edx);  // 004CBEFC mov [ecx], edx
    CallAt(c, 0x0012E4D0, 0x004CBF03);  // 004CBEFE call 0x0012E4D0
    W32(c.eax, 0x1u);  // 004CBF03 mov dword ptr [eax], 0x01
    c.edi = R32(0x921D6Cu);  // 004CBF09 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x914u);  // 004CBF0F mov eax, [edi+0x914]
    c.edi = c.edi + 0x90Cu;  // 004CBF15 add edi, 0x90C
    c.esp = c.esp + 0x4u;  // 004CBF1B add esp, 0x04
    if (c.ebp >= c.eax) {  // 004CBF20 jb 0x004CBF2E
        c.eax = c.esi + 0x3u;  // 004CBF22 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004CBF25 push eax
        Push(c, c.esi);  // 004CBF26 push esi
        c.ecx = c.edi;  // 004CBF27 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CBF2E);  // 004CBF29 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CBF2E mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 004CBF30 add eax, ebx
    c.eax = R32(c.eax);  // 004CBF32 mov eax, [eax]
    Push(c, c.eax);  // 004CBF34 push eax
    CallAt(c, 0x0011DB20, 0x004CBF3A);  // 004CBF35 call 0x0011DB20
    c.edi = c.eax;  // 004CBF3A mov edi, eax
    c.esp = c.esp + 0x4u;  // 004CBF3C add esp, 0x04
    if (c.edi == 0) {  // 004CBF41 jnz 0x004CBF48
        c.edi = 0x922E94u;  // 004CBF43 mov edi, 0x922E94
    }
    Push(c, 0xEFB05F93u);  // 004CBF48 push 0xEFB05F93
    c.ecx = c.edi;  // 004CBF4D mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004CBF54);  // 004CBF4F call 0x0011DB70
    if (c.eax == 0) {  // 004CBF56 jnz 0x004CBF77
        LoadSS(c, 0, R32(0x922EACu));  // 004CBF58 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004CBF60 movss [esp+0x14], xmm0
        c.ecx = R32(c.esp + 0x14u);  // 004CBF66 mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 004CBF6A push ecx
        Push(c, 0xEFB05F93u);  // 004CBF6B push 0xEFB05F93
        c.ecx = c.edi;  // 004CBF70 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x004CBF77);  // 004CBF72 call 0x0011EA10
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 004CBF77 movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax, c.xmm[0].u[0]);  // 004CBF7F movss [eax], xmm0
    c.edi = R32(0x921D6Cu);  // 004CBF83 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x914u);  // 004CBF89 mov eax, [edi+0x914]
    c.edi = c.edi + 0x90Cu;  // 004CBF8F add edi, 0x90C
    if (c.ebp >= c.eax) {  // 004CBF97 jb 0x004CBFA5
        c.edx = c.esi + 0x3u;  // 004CBF99 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004CBF9C push edx
        Push(c, c.esi);  // 004CBF9D push esi
        c.ecx = c.edi;  // 004CBF9E mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CBFA5);  // 004CBFA0 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CBFA5 mov eax, [edi]
    c.edi = R32(c.eax + c.ebx * 1);  // 004CBFA7 mov edi, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004CBFAA add eax, ebx
    Push(c, 0xCu);  // 004CBFAC push 0x0C
    CallAt(c, R32(0x922928u), 0x004CBFB4);  // 004CBFAE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004CBFB4 add esp, 0x04
    if (c.eax != 0) {  // 004CBFB9 jz 0x004CBFCD
        W32(c.eax, 0x7F5BA0u);  // 004CBFBB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4C94E0u);  // 004CBFC1 mov dword ptr [eax+0x04], 0x4C94E0
        W32(c.eax + 0x8u, c.edi);  // 004CBFC8 mov [eax+0x08], edi
        goto loc_004CBFCF;  // 004CBFCB jmp 0x004CBFCF
    }
    c.eax = 0u;  // 004CBFCD xor eax, eax
loc_004CBFCF:
    Push(c, 0x0u);  // 004CBFCF push 0x00
    Push(c, c.eax);  // 004CBFD1 push eax
    Push(c, c.edi);  // 004CBFD2 push edi
    Push(c, 0x0u);  // 004CBFD3 push 0x00
    Push(c, 0x0u);  // 004CBFD5 push 0x00
    Push(c, 0x0u);  // 004CBFD7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004CBFDF);  // 004CBFD9 call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004CBFDF mov eax, [0x00921D6C]
    c.edx = R32(c.eax + 0x914u);  // 004CBFE4 mov edx, [eax+0x914]
    c.esp = c.esp + 0x18u;  // 004CBFEA add esp, 0x18
    c.esi = c.esi + 1u;  // 004CBFED inc esi
    c.ecx = c.esi - 0x1u;  // 004CBFEE lea ecx, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 004CBFF1 add ebx, 0x04
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_004CBD11;  // 004CBFF6 jl 0x004CBD11
loc_004CBFFC:
    CallAt(c, 0x004C6550, 0x004CC001);  // 004CBFFC call 0x004C6550
    c.eax = R32(0x921D6Cu);  // 004CC001 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004CC008 jz 0x004CC00F
        c.eax = c.eax + 0x4u;  // 004CC00A add eax, 0x04
        goto loc_004CC011;  // 004CC00D jmp 0x004CC011
    }
    c.eax = 0u;  // 004CC00F xor eax, eax
loc_004CC011:
    c.edx = R32(c.eax);  // 004CC011 mov edx, [eax]
    Push(c, c.ecx);  // 004CC013 push ecx
    c.ecx = c.esp;  // 004CC014 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004CC016 mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 004CC01A mov [ecx], edx
    CallAt(c, 0x004B43B0, 0x004CC021);  // 004CC01C call 0x004B43B0
    c.ecx = R32(c.esp + 0x1Cu);  // 004CC021 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 004CC025 add esp, 0x04
    c.edi = Pop(c);  // 004CC028 pop edi
    c.esi = Pop(c);  // 004CC029 pop esi
    c.ebp = Pop(c);  // 004CC02A pop ebp
    W32(c.fs_base, c.ecx);  // 004CC02B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004CC032 pop ebx
    c.esp = c.esp + 0x14u;  // 004CC033 add esp, 0x14
    return Ret(c);  // 004CC036 ret
}

// BroLvl_tunisia_Event7Panzers (004D2C20): calls BroLvl_tunisia_SpawnPanzerIV ("event7_panzer1", "event7_panzer1_node"), DynArray_Resize, BroLvl_tunisia_SpawnPanzerIV ("event7_panzer2", "event7_panzer2_node"), DynArray_Resize, the script interface's GScr_GetVehicleNode ("targetname", "event7_panzer1_node"), DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetVehicleNode ("targetname", "event7_panzer2_node"), DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, ScrField_script_accuracy, DynArray_Resize, ScrField_Default_9A652FCD, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, Scr_HashName ("tunisia_utility::CommendPlayer"), the script interface's GScr_SetEntVar, DynArray_Resize, the script interface's GScr_Vehicle_StartPath, DynArray_Resize, the script interface's GScr_Vehicle_StartPath, PtrVector_Assign_PROLOGUE_45C270, BroLvl_tunisia_SpawnArray, DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, ScrField_script_accuracy, DynArray_Resize, ScrField_script_accuracy, Scr_Wait; threads of BroLvl_tunisia_Event2FriendlyStart, BroLvl_tunisia_TurretThink; in an SEH frame, its script strings released
void BroLvl_tunisia_Event7Panzers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004D2C20 push 0xFFFFFFFF
    Push(c, 0x3451C2u);  // 004D2C22 push 0x3451C2
    c.eax = R32(c.fs_base);  // 004D2C27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004D2C2D push eax
    W32(c.fs_base, c.esp);  // 004D2C2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004D2C35 sub esp, 0x10
    Push(c, c.ebx);  // 004D2C38 push ebx
    Push(c, c.ebp);  // 004D2C39 push ebp
    Push(c, c.esi);  // 004D2C3A push esi
    Push(c, c.edi);  // 004D2C3B push edi
    Push(c, c.ecx);  // 004D2C3C push ecx
    W32(c.esp + 0x18u, c.esp);  // 004D2C3D mov [esp+0x18], esp
    c.eax = c.esp;  // 004D2C41 mov eax, esp
    Push(c, c.ecx);  // 004D2C43 push ecx
    c.ecx = c.esp;  // 004D2C44 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D2C46 mov [esp+0x1C], esp
    Push(c, 0x7FEF30u);  // 004D2C4A push 0x7FEF30
    W32(c.eax, 0x87u);  // 004D2C4F mov dword ptr [eax], 0x87
    CallAt(c, 0x0011EB50, 0x004D2C5A);  // 004D2C55 call 0x0011EB50
    Push(c, c.ecx);  // 004D2C5A push ecx
    c.ecx = c.esp;  // 004D2C5B mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D2C5D mov [esp+0x1C], esp
    Push(c, 0x7FEF1Cu);  // 004D2C61 push 0x7FEF1C
    W32(c.esp + 0x38u, 0x0u);  // 004D2C66 mov dword ptr [esp+0x38], 0x00
    CallAt(c, 0x0011EB50, 0x004D2C73);  // 004D2C6E call 0x0011EB50
    c.eax = c.esp + 0x24u;  // 004D2C73 lea eax, [esp+0x24]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 004D2C77 or ebx, 0xFFFFFFFF
    Push(c, c.eax);  // 004D2C7A push eax
    W32(c.esp + 0x38u, c.ebx);  // 004D2C7B mov [esp+0x38], ebx
    CallAt(c, 0x004C4730, 0x004D2C84);  // 004D2C7F call 0x004C4730
    c.esi = R32(0x921D6Cu);  // 004D2C84 mov esi, [0x00921D6C]
    c.esi = c.esi + 0x934u;  // 004D2C8A add esi, 0x934
    c.edi = c.eax;  // 004D2C90 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 004D2C92 mov eax, [esi+0x08]
    c.esp = c.esp + 0x10u;  // 004D2C95 add esp, 0x10
    if (int32_t(c.eax) == 0) {  // 004D2C9A jnbe 0x004D2CA7
        Push(c, 0x4u);  // 004D2C9C push 0x04
        Push(c, 0x1u);  // 004D2C9E push 0x01
        c.ecx = c.esi;  // 004D2CA0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D2CA7);  // 004D2CA2 call 0x00015A90
    }
    c.ecx = R32(c.edi);  // 004D2CA7 mov ecx, [edi]
    c.esi = R32(c.esi);  // 004D2CA9 mov esi, [esi]
    Push(c, c.ecx);  // 004D2CAB push ecx
    W32(c.esi, c.ecx);  // 004D2CAC mov [esi], ecx
    W32(c.esp + 0x1Cu, c.esp);  // 004D2CAE mov [esp+0x1C], esp
    c.eax = c.esp;  // 004D2CB2 mov eax, esp
    Push(c, c.ecx);  // 004D2CB4 push ecx
    c.ecx = c.esp;  // 004D2CB5 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004D2CB7 mov [esp+0x20], esp
    Push(c, 0x7FEF0Cu);  // 004D2CBB push 0x7FEF0C
    W32(c.eax, 0x2Du);  // 004D2CC0 mov dword ptr [eax], 0x2D
    CallAt(c, 0x0011EB50, 0x004D2CCB);  // 004D2CC6 call 0x0011EB50
    Push(c, c.ecx);  // 004D2CCB push ecx
    c.ecx = c.esp;  // 004D2CCC mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004D2CCE mov [esp+0x20], esp
    c.ebp = 0x1u;  // 004D2CD2 mov ebp, 0x01
    Push(c, 0x7FEEF8u);  // 004D2CD7 push 0x7FEEF8
    W32(c.esp + 0x38u, c.ebp);  // 004D2CDC mov [esp+0x38], ebp
    CallAt(c, 0x0011EB50, 0x004D2CE5);  // 004D2CE0 call 0x0011EB50
    c.edx = c.esp + 0x1Cu;  // 004D2CE5 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004D2CE9 push edx
    W32(c.esp + 0x38u, c.ebx);  // 004D2CEA mov [esp+0x38], ebx
    CallAt(c, 0x004C4730, 0x004D2CF3);  // 004D2CEE call 0x004C4730
    c.esi = R32(0x921D6Cu);  // 004D2CF3 mov esi, [0x00921D6C]
    c.esi = c.esi + 0x934u;  // 004D2CF9 add esi, 0x934
    c.edi = c.eax;  // 004D2CFF mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 004D2D01 mov eax, [esi+0x08]
    c.esp = c.esp + 0x10u;  // 004D2D04 add esp, 0x10
    if (c.eax <= c.ebp) {  // 004D2D09 jnbe 0x004D2D16
        Push(c, 0x5u);  // 004D2D0B push 0x05
        Push(c, 0x2u);  // 004D2D0D push 0x02
        c.ecx = c.esi;  // 004D2D0F mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D2D16);  // 004D2D11 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D2D16 mov esi, [esi]
    c.eax = R32(c.edi);  // 004D2D18 mov eax, [edi]
    c.esi = c.esi + 0x4u;  // 004D2D1A add esi, 0x04
    Push(c, 0x82DDA8u);  // 004D2D1D push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004D2D22 lea ecx, [esp+0x18]
    W32(c.esi, c.eax);  // 004D2D26 mov [esi], eax
    CallAt(c, 0x0011EB50, 0x004D2D2D);  // 004D2D28 call 0x0011EB50
    Push(c, 0x7FEF1Cu);  // 004D2D2D push 0x7FEF1C
    c.ecx = c.esp + 0x14u;  // 004D2D32 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, 0x2u);  // 004D2D36 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011EB50, 0x004D2D43);  // 004D2D3E call 0x0011EB50
    Push(c, 0x0u);  // 004D2D43 push 0x00
    Push(c, 0x0u);  // 004D2D45 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 004D2D47 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004D2D4B push ecx
    c.edx = c.esp + 0x1Cu;  // 004D2D4C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004D2D50 push edx
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 004D2D51 mov byte ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9221D0u), 0x004D2D5C);  // 004D2D56 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D2D5C add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004D2D5F lea ecx, [esp+0x10]
    c.edi = c.eax;  // 004D2D63 mov edi, eax
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 004D2D65 mov byte ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D640, 0x004D2D6F);  // 004D2D6A call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004D2D6F lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.ebx);  // 004D2D73 mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x004D2D7C);  // 004D2D77 call 0x0011D640
    c.esi = R32(0x921D6Cu);  // 004D2D7C mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x93Cu);  // 004D2D82 mov eax, [esi+0x93C]
    c.esi = c.esi + 0x934u;  // 004D2D88 add esi, 0x934
    if (int32_t(c.eax) == 0) {  // 004D2D90 jnbe 0x004D2D9C
        Push(c, 0x4u);  // 004D2D92 push 0x04
        Push(c, c.ebp);  // 004D2D94 push ebp
        c.ecx = c.esi;  // 004D2D95 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D2D9C);  // 004D2D97 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D2D9C mov esi, [esi]
    c.esi = R32(c.esi);  // 004D2D9E mov esi, [esi]
    Push(c, 0x10u);  // 004D2DA0 push 0x10
    CallAt(c, R32(0x922928u), 0x004D2DA8);  // 004D2DA2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D2DA8 add esp, 0x04
    ua = c.eax;
    c.ebp = 0x4C6200u;  // 004D2DAD mov ebp, 0x4C6200
    if (ua != 0) {  // 004D2DB2 jz 0x004D2DC5
        W32(c.eax, 0x7F8F1Cu);  // 004D2DB4 mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, c.ebp);  // 004D2DBA mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 004D2DBD mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 004D2DC0 mov [eax+0x0C], edi
        goto loc_004D2DC7;  // 004D2DC3 jmp 0x004D2DC7
    }
    c.eax = 0u;  // 004D2DC5 xor eax, eax
loc_004D2DC7:
    Push(c, 0x0u);  // 004D2DC7 push 0x00
    Push(c, c.eax);  // 004D2DC9 push eax
    Push(c, c.esi);  // 004D2DCA push esi
    Push(c, 0x0u);  // 004D2DCB push 0x00
    Push(c, 0x0u);  // 004D2DCD push 0x00
    Push(c, 0x0u);  // 004D2DCF push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D2DD7);  // 004D2DD1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004D2DD7 add esp, 0x18
    Push(c, 0x82DDA8u);  // 004D2DDA push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004D2DDF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004D2DE8);  // 004D2DE3 call 0x0011EB50
    Push(c, 0x7FEEF8u);  // 004D2DE8 push 0x7FEEF8
    c.ecx = c.esp + 0x18u;  // 004D2DED lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, 0x4u);  // 004D2DF1 mov dword ptr [esp+0x2C], 0x04
    CallAt(c, 0x0011EB50, 0x004D2DFE);  // 004D2DF9 call 0x0011EB50
    Push(c, 0x0u);  // 004D2DFE push 0x00
    Push(c, 0x0u);  // 004D2E00 push 0x00
    c.eax = c.esp + 0x18u;  // 004D2E02 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004D2E06 push eax
    c.ecx = c.esp + 0x20u;  // 004D2E07 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004D2E0B push ecx
    W8(c.esp + 0x38u, uint8_t(0x5u));  // 004D2E0C mov byte ptr [esp+0x38], 0x05
    CallAt(c, R32(0x9221D0u), 0x004D2E17);  // 004D2E11 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D2E17 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004D2E1A lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004D2E1E mov edi, eax
    W8(c.esp + 0x28u, uint8_t(0x4u));  // 004D2E20 mov byte ptr [esp+0x28], 0x04
    CallAt(c, 0x0011D640, 0x004D2E2A);  // 004D2E25 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004D2E2A lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebx);  // 004D2E2E mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x004D2E37);  // 004D2E32 call 0x0011D640
    c.esi = R32(0x921D6Cu);  // 004D2E37 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x93Cu);  // 004D2E3D mov eax, [esi+0x93C]
    c.esi = c.esi + 0x934u;  // 004D2E43 add esi, 0x934
    c.ebx = 0x1u;  // 004D2E49 mov ebx, 0x01
    if (c.eax <= c.ebx) {  // 004D2E50 jnbe 0x004D2E5D
        Push(c, 0x5u);  // 004D2E52 push 0x05
        Push(c, 0x2u);  // 004D2E54 push 0x02
        c.ecx = c.esi;  // 004D2E56 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D2E5D);  // 004D2E58 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D2E5D mov esi, [esi]
    c.esi = c.esi + 0x4u;  // 004D2E5F add esi, 0x04
    c.esi = R32(c.esi);  // 004D2E62 mov esi, [esi]
    Push(c, 0x10u);  // 004D2E64 push 0x10
    CallAt(c, R32(0x922928u), 0x004D2E6C);  // 004D2E66 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D2E6C add esp, 0x04
    if (c.eax != 0) {  // 004D2E71 jz 0x004D2E84
        W32(c.eax, 0x7F8F1Cu);  // 004D2E73 mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, c.ebp);  // 004D2E79 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 004D2E7C mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 004D2E7F mov [eax+0x0C], edi
        goto loc_004D2E86;  // 004D2E82 jmp 0x004D2E86
    }
    c.eax = 0u;  // 004D2E84 xor eax, eax
loc_004D2E86:
    Push(c, 0x0u);  // 004D2E86 push 0x00
    Push(c, c.eax);  // 004D2E88 push eax
    Push(c, c.esi);  // 004D2E89 push esi
    Push(c, 0x0u);  // 004D2E8A push 0x00
    Push(c, 0x0u);  // 004D2E8C push 0x00
    Push(c, 0x0u);  // 004D2E8E push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D2E96);  // 004D2E90 call [0x0092216C]
    Push(c, 0x3DCCCCCDu);  // 004D2E96 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004D2EA0);  // 004D2E9B call 0x0011E4F0
    c.edx = R32(0x921D6Cu);  // 004D2EA0 mov edx, [0x00921D6C]
    W32(c.edx + 0x8B4u, c.ebx);  // 004D2EA6 mov [edx+0x8B4], ebx
    c.edi = R32(0x921D6Cu);  // 004D2EAC mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x93Cu);  // 004D2EB2 mov eax, [edi+0x93C]
    c.ecx = 0u;  // 004D2EB8 xor ecx, ecx
    c.esp = c.esp + 0x1Cu;  // 004D2EBA add esp, 0x1C
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 004D2EBF setnle cl
    c.eax = c.ecx;  // 004D2EC2 mov eax, ecx
    if (c.eax == 0) goto loc_004D3102;  // 004D2EC6 jz 0x004D3102
    c.ebp = 0u;  // 004D2ECC xor ebp, ebp
    c.esi = 0x1u;  // 004D2ECE mov esi, 0x01
    goto loc_004D2EE0;  // 004D2ED3 jmp 0x004D2EE0
loc_004D2EE0:
    c.eax = R32(c.edi + 0x93Cu);  // 004D2EE0 mov eax, [edi+0x93C]
    c.edi = c.edi + 0x934u;  // 004D2EE6 add edi, 0x934
    c.ebx = c.esi - 0x1u;  // 004D2EEC lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 004D2EF1 jb 0x004D2EFF
        c.edx = c.esi + 0x3u;  // 004D2EF3 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004D2EF6 push edx
        Push(c, c.esi);  // 004D2EF7 push esi
        c.ecx = c.edi;  // 004D2EF8 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D2EFF);  // 004D2EFA call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D2EFF mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 004D2F01 add eax, ebp
    c.eax = R32(c.eax);  // 004D2F03 mov eax, [eax]
    Push(c, c.eax);  // 004D2F05 push eax
    CallAt(c, R32(0x922214u), 0x004D2F0C);  // 004D2F06 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004D2F0C add esp, 0x04
    if (c.eax == 0) goto loc_004D30DE;  // 004D2F11 jz 0x004D30DE
    c.edi = R32(0x921D6Cu);  // 004D2F17 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x93Cu);  // 004D2F1D mov eax, [edi+0x93C]
    c.edi = c.edi + 0x934u;  // 004D2F23 add edi, 0x934
    if (c.ebx >= c.eax) {  // 004D2F2B jb 0x004D2F39
        c.ecx = c.esi + 0x3u;  // 004D2F2D lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 004D2F30 push ecx
        Push(c, c.esi);  // 004D2F31 push esi
        c.ecx = c.edi;  // 004D2F32 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D2F39);  // 004D2F34 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D2F39 mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 004D2F3B add eax, ebp
    c.eax = R32(c.eax);  // 004D2F3D mov eax, [eax]
    Push(c, c.eax);  // 004D2F3F push eax
    CallAt(c, R32(0x922210u), 0x004D2F46);  // 004D2F40 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004D2F46 add esp, 0x04
    if (c.eax == 0) goto loc_004D30DE;  // 004D2F4B jz 0x004D30DE
    c.edi = R32(0x921D6Cu);  // 004D2F51 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x93Cu);  // 004D2F57 mov eax, [edi+0x93C]
    c.edi = c.edi + 0x934u;  // 004D2F5D add edi, 0x934
    if (c.ebx >= c.eax) {  // 004D2F65 jb 0x004D2F73
        c.edx = c.esi + 0x3u;  // 004D2F67 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004D2F6A push edx
        Push(c, c.esi);  // 004D2F6B push esi
        c.ecx = c.edi;  // 004D2F6C mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D2F73);  // 004D2F6E call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D2F73 mov eax, [edi]
    c.edi = R32(c.eax + c.ebp * 1);  // 004D2F75 mov edi, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 004D2F78 add eax, ebp
    Push(c, 0xCu);  // 004D2F7A push 0x0C
    CallAt(c, R32(0x922928u), 0x004D2F82);  // 004D2F7C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D2F82 add esp, 0x04
    if (c.eax != 0) {  // 004D2F87 jz 0x004D2F9B
        W32(c.eax, 0x7F5BA0u);  // 004D2F89 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CED00u);  // 004D2F8F mov dword ptr [eax+0x04], 0x4CED00
        W32(c.eax + 0x8u, c.edi);  // 004D2F96 mov [eax+0x08], edi
        goto loc_004D2F9D;  // 004D2F99 jmp 0x004D2F9D
    }
    c.eax = 0u;  // 004D2F9B xor eax, eax
loc_004D2F9D:
    Push(c, 0x0u);  // 004D2F9D push 0x00
    Push(c, c.eax);  // 004D2F9F push eax
    Push(c, c.edi);  // 004D2FA0 push edi
    Push(c, 0x0u);  // 004D2FA1 push 0x00
    Push(c, 0x0u);  // 004D2FA3 push 0x00
    Push(c, 0x0u);  // 004D2FA5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D2FAD);  // 004D2FA7 call [0x0092216C]
    c.edi = R32(0x921D6Cu);  // 004D2FAD mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x93Cu);  // 004D2FB3 mov eax, [edi+0x93C]
    c.edi = c.edi + 0x934u;  // 004D2FB9 add edi, 0x934
    c.esp = c.esp + 0x18u;  // 004D2FBF add esp, 0x18
    if (c.ebx >= c.eax) {  // 004D2FC4 jb 0x004D2FD2
        c.eax = c.esi + 0x3u;  // 004D2FC6 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D2FC9 push eax
        Push(c, c.esi);  // 004D2FCA push esi
        c.ecx = c.edi;  // 004D2FCB mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D2FD2);  // 004D2FCD call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D2FD2 mov eax, [edi]
    c.edx = R32(c.eax + c.ebp * 1);  // 004D2FD4 mov edx, [eax+ebp*1]
    Push(c, c.ecx);  // 004D2FD7 push ecx
    c.eax = c.eax + c.ebp;  // 004D2FD8 add eax, ebp
    c.ecx = c.esp;  // 004D2FDA mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D2FDC mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 004D2FE0 mov [ecx], edx
    CallAt(c, 0x00192770, 0x004D2FE7);  // 004D2FE2 call 0x00192770
    LoadSS(c, 0, R32(0x83EB9Cu));  // 004D2FE7 movss xmm0, dword ptr [0x0083EB9C]
    W32(c.eax, c.xmm[0].u[0]);  // 004D2FEF movss [eax], xmm0
    c.edi = R32(0x921D6Cu);  // 004D2FF3 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x93Cu);  // 004D2FF9 mov eax, [edi+0x93C]
    c.edi = c.edi + 0x934u;  // 004D2FFF add edi, 0x934
    c.esp = c.esp + 0x4u;  // 004D3005 add esp, 0x04
    if (c.ebx >= c.eax) {  // 004D300A jb 0x004D3018
        c.eax = c.esi + 0x3u;  // 004D300C lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D300F push eax
        Push(c, c.esi);  // 004D3010 push esi
        c.ecx = c.edi;  // 004D3011 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D3018);  // 004D3013 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D3018 mov eax, [edi]
    c.edx = R32(c.eax + c.ebp * 1);  // 004D301A mov edx, [eax+ebp*1]
    Push(c, c.ecx);  // 004D301D push ecx
    c.eax = c.eax + c.ebp;  // 004D301E add eax, ebp
    c.ecx = c.esp;  // 004D3020 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D3022 mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 004D3026 mov [ecx], edx
    CallAt(c, 0x001297F0, 0x004D302D);  // 004D3028 call 0x001297F0
    W32(c.eax, 0x1u);  // 004D302D mov dword ptr [eax], 0x01
    c.edi = R32(0x921D6Cu);  // 004D3033 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x93Cu);  // 004D3039 mov eax, [edi+0x93C]
    c.edi = c.edi + 0x934u;  // 004D303F add edi, 0x934
    c.esp = c.esp + 0x4u;  // 004D3045 add esp, 0x04
    if (c.ebx >= c.eax) {  // 004D304A jb 0x004D3058
        c.eax = c.esi + 0x3u;  // 004D304C lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D304F push eax
        Push(c, c.esi);  // 004D3050 push esi
        c.ecx = c.edi;  // 004D3051 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D3058);  // 004D3053 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D3058 mov eax, [edi]
    c.edi = R32(c.eax + c.ebp * 1);  // 004D305A mov edi, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 004D305D add eax, ebp
    Push(c, 0xCu);  // 004D305F push 0x0C
    CallAt(c, R32(0x922928u), 0x004D3067);  // 004D3061 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D3067 add esp, 0x04
    if (c.eax != 0) {  // 004D306C jz 0x004D3080
        W32(c.eax, 0x7F5BA0u);  // 004D306E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CEFF0u);  // 004D3074 mov dword ptr [eax+0x04], 0x4CEFF0
        W32(c.eax + 0x8u, c.edi);  // 004D307B mov [eax+0x08], edi
        goto loc_004D3082;  // 004D307E jmp 0x004D3082
    }
    c.eax = 0u;  // 004D3080 xor eax, eax
loc_004D3082:
    Push(c, 0x0u);  // 004D3082 push 0x00
    Push(c, c.eax);  // 004D3084 push eax
    Push(c, c.edi);  // 004D3085 push edi
    Push(c, 0x0u);  // 004D3086 push 0x00
    Push(c, 0x0u);  // 004D3088 push 0x00
    Push(c, 0x0u);  // 004D308A push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D3092);  // 004D308C call [0x0092216C]
    c.edi = R32(0x921D6Cu);  // 004D3092 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x93Cu);  // 004D3098 mov eax, [edi+0x93C]
    c.edi = c.edi + 0x934u;  // 004D309E add edi, 0x934
    c.esp = c.esp + 0x18u;  // 004D30A4 add esp, 0x18
    if (c.ebx >= c.eax) {  // 004D30A9 jb 0x004D30B7
        c.ecx = c.esi + 0x3u;  // 004D30AB lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 004D30AE push ecx
        Push(c, c.esi);  // 004D30AF push esi
        c.ecx = c.edi;  // 004D30B0 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D30B7);  // 004D30B2 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 004D30B7 mov edi, [edi]
    c.edx = c.esp + 0x14u;  // 004D30B9 lea edx, [esp+0x14]
    Push(c, 0x7FD610u);  // 004D30BD push 0x7FD610
    Push(c, c.edx);  // 004D30C2 push edx
    c.edi = c.edi + c.ebp;  // 004D30C3 add edi, ebp
    CallAt(c, 0x0011D890, 0x004D30CA);  // 004D30C5 call 0x0011D890
    c.eax = R32(c.eax);  // 004D30CA mov eax, [eax]
    c.edi = R32(c.edi);  // 004D30CC mov edi, [edi]
    Push(c, c.eax);  // 004D30CE push eax
    Push(c, 0x6730AE8u);  // 004D30CF push 0x6730AE8
    Push(c, c.edi);  // 004D30D4 push edi
    CallAt(c, R32(0x9221BCu), 0x004D30DB);  // 004D30D5 call [0x009221BC]
    c.esp = c.esp + 0x14u;  // 004D30DB add esp, 0x14
loc_004D30DE:
    c.edi = R32(0x921D6Cu);  // 004D30DE mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x93Cu);  // 004D30E4 mov eax, [edi+0x93C]
    c.esi = c.esi + 1u;  // 004D30EA inc esi
    c.edx = 0u;  // 004D30EB xor edx, edx
    c.ebp = c.ebp + 0x4u;  // 004D30ED add ebp, 0x04
    c.ecx = c.esi - 0x1u;  // 004D30F0 lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 004D30F5 setl dl
    c.eax = c.edx;  // 004D30F8 mov eax, edx
    if (c.eax != 0) goto loc_004D2EE0;  // 004D30FC jnz 0x004D2EE0
loc_004D3102:
    c.eax = R32(c.edi + 0x93Cu);  // 004D3102 mov eax, [edi+0x93C]
    c.esi = c.edi + 0x934u;  // 004D3108 lea esi, [edi+0x934]
    c.edi = 0u;  // 004D310E xor edi, edi
    if (c.eax <= c.edi) {  // 004D3112 jnbe 0x004D311F
        Push(c, 0x4u);  // 004D3114 push 0x04
        Push(c, 0x1u);  // 004D3116 push 0x01
        c.ecx = c.esi;  // 004D3118 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D311F);  // 004D311A call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D311F mov esi, [esi]
    c.esi = R32(c.esi);  // 004D3121 mov esi, [esi]
    Push(c, c.esi);  // 004D3123 push esi
    CallAt(c, R32(0x922880u), 0x004D312A);  // 004D3124 call [0x00922880]
    c.esi = R32(0x921D6Cu);  // 004D312A mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x93Cu);  // 004D3130 mov eax, [esi+0x93C]
    c.esi = c.esi + 0x934u;  // 004D3136 add esi, 0x934
    c.esp = c.esp + 0x4u;  // 004D313C add esp, 0x04
    if (c.eax <= 0x1u) {  // 004D3142 jnbe 0x004D314F
        Push(c, 0x5u);  // 004D3144 push 0x05
        Push(c, 0x2u);  // 004D3146 push 0x02
        c.ecx = c.esi;  // 004D3148 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D314F);  // 004D314A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D314F mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004D3151 add eax, 0x04
    c.eax = R32(c.eax);  // 004D3154 mov eax, [eax]
    Push(c, c.eax);  // 004D3156 push eax
    CallAt(c, R32(0x922880u), 0x004D315D);  // 004D3157 call [0x00922880]
    c.esp = c.esp + 0x4u;  // 004D315D add esp, 0x04
loc_004D3160:
    c.eax = R32(0x921D6Cu);  // 004D3160 mov eax, [0x00921D6C]
    c.esp = c.esp - 0xCu;  // 004D3165 sub esp, 0x0C
    c.ecx = c.esp;  // 004D3168 mov ecx, esp
    c.eax = c.eax + 0x934u;  // 004D316A add eax, 0x934
    W32(c.esp + 0x24u, c.esp);  // 004D316F mov [esp+0x24], esp
    Push(c, c.eax);  // 004D3173 push eax
    W32(c.ecx, c.edi);  // 004D3174 mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 004D3176 mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 004D3179 mov [ecx+0x08], edi
    CallAt(c, 0x0045C270, 0x004D3181);  // 004D317C call 0x0045C270
    c.eax = c.esp + 0x28u;  // 004D3181 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004D3185 push eax
    CallAt(c, 0x004C6750, 0x004D318B);  // 004D3186 call 0x004C6750
    c.eax = R32(c.eax);  // 004D318B mov eax, [eax]
    c.ecx = 0u;  // 004D318D xor ecx, ecx
    c.esp = c.esp + 0x10u;  // 004D318F add esp, 0x10
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 004D3194 setnle cl
    c.eax = c.ecx;  // 004D3197 mov eax, ecx
    if (c.eax == c.edi) goto loc_004D32F4;  // 004D319B jz 0x004D32F4
    c.eax = R32(0x921D6Cu);  // 004D31A1 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x93Cu);  // 004D31A6 mov ecx, [eax+0x93C]
    c.edx = 0u;  // 004D31AC xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 004D31B0 setnle dl
    c.ecx = c.edx;  // 004D31B3 mov ecx, edx
    if (c.ecx == c.edi) goto loc_004D32E0;  // 004D31B7 jz 0x004D32E0
    c.esi = 0x1u;  // 004D31BD mov esi, 0x01
loc_004D31C2:
    c.ebp = c.eax + 0x934u;  // 004D31C2 lea ebp, [eax+0x934]
    c.eax = R32(c.ebp + 0x8u);  // 004D31C8 mov eax, [ebp+0x08]
    c.ebx = c.esi - 0x1u;  // 004D31CB lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 004D31D0 jb 0x004D31DE
        c.eax = c.esi + 0x3u;  // 004D31D2 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D31D5 push eax
        Push(c, c.esi);  // 004D31D6 push esi
        c.ecx = c.ebp;  // 004D31D7 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004D31DE);  // 004D31D9 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004D31DE mov eax, [ebp]
    c.ecx = R32(c.eax + c.edi * 1);  // 004D31E1 mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004D31E4 add eax, edi
    Push(c, c.ecx);  // 004D31E6 push ecx
    CallAt(c, R32(0x922214u), 0x004D31ED);  // 004D31E7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004D31ED add esp, 0x04
    if (c.eax == 0) goto loc_004D32C6;  // 004D31F2 jz 0x004D32C6
    c.ebp = R32(0x921D6Cu);  // 004D31F8 mov ebp, [0x00921D6C]
    c.eax = R32(c.ebp + 0x93Cu);  // 004D31FE mov eax, [ebp+0x93C]
    c.ebp = c.ebp + 0x934u;  // 004D3204 add ebp, 0x934
    if (c.ebx >= c.eax) {  // 004D320C jb 0x004D321A
        c.edx = c.esi + 0x3u;  // 004D320E lea edx, [esi+0x03]
        Push(c, c.edx);  // 004D3211 push edx
        Push(c, c.esi);  // 004D3212 push esi
        c.ecx = c.ebp;  // 004D3213 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004D321A);  // 004D3215 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004D321A mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 004D321D add eax, edi
    c.eax = R32(c.eax);  // 004D321F mov eax, [eax]
    Push(c, c.eax);  // 004D3221 push eax
    CallAt(c, R32(0x922210u), 0x004D3228);  // 004D3222 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004D3228 add esp, 0x04
    if (c.eax == 0) goto loc_004D32C6;  // 004D322D jz 0x004D32C6
    c.ebp = R32(0x921D6Cu);  // 004D3233 mov ebp, [0x00921D6C]
    c.eax = R32(c.ebp + 0x93Cu);  // 004D3239 mov eax, [ebp+0x93C]
    c.ebp = c.ebp + 0x934u;  // 004D323F add ebp, 0x934
    if (c.ebx >= c.eax) {  // 004D3247 jb 0x004D3255
        c.eax = c.esi + 0x3u;  // 004D3249 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D324C push eax
        Push(c, c.esi);  // 004D324D push esi
        c.ecx = c.ebp;  // 004D324E mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004D3255);  // 004D3250 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004D3255 mov eax, [ebp]
    c.edx = R32(c.eax + c.edi * 1);  // 004D3258 mov edx, [eax+edi*1]
    Push(c, c.ecx);  // 004D325B push ecx
    c.eax = c.eax + c.edi;  // 004D325C add eax, edi
    c.ecx = c.esp;  // 004D325E mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D3260 mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 004D3264 mov [ecx], edx
    CallAt(c, 0x00192770, 0x004D326B);  // 004D3266 call 0x00192770
    c.eax = R32(c.eax);  // 004D326B mov eax, [eax]
    c.ebp = R32(0x921D6Cu);  // 004D326D mov ebp, [0x00921D6C]
    c.ebp = c.ebp + 0x934u;  // 004D3273 add ebp, 0x934
    W32(c.esp + 0x18u, c.eax);  // 004D3279 mov [esp+0x18], eax
    c.eax = R32(c.ebp + 0x8u);  // 004D327D mov eax, [ebp+0x08]
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 004D3280 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB58u));  // 004D3286 mulss xmm0, [0x0083EB58]
    c.esp = c.esp + 0x4u;  // 004D328E add esp, 0x04
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004D3293 movss [esp+0x10], xmm0
    if (ua >= ub) {  // 004D3299 jb 0x004D32A7
        c.ecx = c.esi + 0x3u;  // 004D329B lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 004D329E push ecx
        Push(c, c.esi);  // 004D329F push esi
        c.ecx = c.ebp;  // 004D32A0 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004D32A7);  // 004D32A2 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004D32A7 mov eax, [ebp]
    c.edx = R32(c.eax + c.edi * 1);  // 004D32AA mov edx, [eax+edi*1]
    Push(c, c.ecx);  // 004D32AD push ecx
    c.eax = c.eax + c.edi;  // 004D32AE add eax, edi
    c.ecx = c.esp;  // 004D32B0 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D32B2 mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 004D32B6 mov [ecx], edx
    CallAt(c, 0x00192770, 0x004D32BD);  // 004D32B8 call 0x00192770
    c.ecx = R32(c.esp + 0x14u);  // 004D32BD mov ecx, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 004D32C1 add esp, 0x04
    W32(c.eax, c.ecx);  // 004D32C4 mov [eax], ecx
loc_004D32C6:
    c.eax = R32(0x921D6Cu);  // 004D32C6 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x93Cu);  // 004D32CB mov ecx, [eax+0x93C]
    c.esi = c.esi + 1u;  // 004D32D1 inc esi
    c.edx = c.esi - 0x1u;  // 004D32D2 lea edx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 004D32D5 add edi, 0x04
    if (int32_t(c.edx) < int32_t(c.ecx)) goto loc_004D31C2;  // 004D32DA jl 0x004D31C2
loc_004D32E0:
    Push(c, 0x40400000u);  // 004D32E0 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x004D32EA);  // 004D32E5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004D32EA add esp, 0x04
    c.edi = 0u;  // 004D32ED xor edi, edi
    goto loc_004D3160;  // 004D32EF jmp 0x004D3160
loc_004D32F4:
    c.ecx = R32(c.esp + 0x20u);  // 004D32F4 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 004D32F8 pop edi
    c.esi = Pop(c);  // 004D32F9 pop esi
    c.ebp = Pop(c);  // 004D32FA pop ebp
    W32(c.fs_base, c.ecx);  // 004D32FB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004D3302 pop ebx
    c.esp = c.esp + 0x1Cu;  // 004D3303 add esp, 0x1C
    return Ret(c);  // 004D3306 ret
}

// BroLvl_tunisia_CrossroadsHalftrack (004D67F0): calls DynArray_Resize ("targetname"), ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetVehicleNode, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, the script interface's GScr_Vehicle_AttachPath, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Mission_Call141890, the script interface's Scr_QueueNotify, Scr_WaitTill, the script interface's GScr_PlayerSetInt_58c, Scr_WaitTill, Mission_Call141890, the script interface's GScr_PlayerSetInt_58c, DynArray_Resize, the script interface's GScr_Vehicle_StartPath, the script interface's GScr_GetEntArray ("halftrack_crossroads"), the script interface's GScr_Vehicle_StartPath, Scr_WaitTill, BroLvl_tunisia_HalftrackCrew, the script interface's GScr_GetEntArray ("crossroads_start"), BroLvl_tunisia_CallOnArray9228CC, BroScr_TriggerOn, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, Scr_WaitTill, the script interface's Scr_QueueNotify, BroLvl_tunisia_Wait_4BF9B0, the script interface's Scr_QueueNotify, BroLvl_tunisia_SpawnWithAccuracy, BroLvl_tunisia_CrossroadsDkramerGuys_WaitLoop_4BFAD0, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0xFD2768EA, 0xF973542E, 0xEB28455B, 0x4BEBC305, 0xE0FB87F5); sets to 1 the byte +0x34 of an object it holds (the level object for a notify); threads of BroLvl_tunisia_CrossroadsDefenders; in an SEH frame, its script strings released
void BroLvl_tunisia_CrossroadsHalftrack(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004D67F0 push 0xFFFFFFFF
    Push(c, 0x3453F3u);  // 004D67F2 push 0x3453F3
    c.eax = R32(c.fs_base);  // 004D67F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004D67FD push eax
    W32(c.fs_base, c.esp);  // 004D67FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004D6805 sub esp, 0x0C
    c.ecx = R32(0x921D6Cu);  // 004D6808 mov ecx, [0x00921D6C]
    Push(c, c.ebx);  // 004D680E push ebx
    Push(c, c.ebp);  // 004D680F push ebp
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 004D6810 or ebp, 0xFFFFFFFF
    c.edx = 0u;  // 004D6813 xor edx, edx
    W32(c.esp + 0x8u, c.ebp);  // 004D6815 mov [esp+0x08], ebp
    c.eax = R32(c.ecx + 0x914u);  // 004D6819 mov eax, [ecx+0x914]
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 004D6821 setnle dl
    Push(c, c.esi);  // 004D6824 push esi
    Push(c, c.edi);  // 004D6825 push edi
    c.eax = c.edx;  // 004D6826 mov eax, edx
    if (c.eax == 0) goto loc_004D69E8;  // 004D682A jz 0x004D69E8
    c.ebp = 0u;  // 004D6830 xor ebp, ebp
    c.esi = 0x1u;  // 004D6832 mov esi, 0x01
    goto loc_004D6840;  // 004D6837 jmp 0x004D6840
loc_004D6840:
    Push(c, 0x82DDA8u);  // 004D6840 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004D6845 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004D684E);  // 004D6849 call 0x0011EB50
    c.edi = R32(0x921D6Cu);  // 004D684E mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x914u);  // 004D6854 mov eax, [edi+0x914]
    c.edi = c.edi + 0x90Cu;  // 004D685A add edi, 0x90C
    c.ebx = c.esi - 0x1u;  // 004D6860 lea ebx, [esi-0x01]
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x24u, 0x0u);  // 004D6865 mov dword ptr [esp+0x24], 0x00
    if (ua >= ub) {  // 004D686D jb 0x004D687B
        c.eax = c.esi + 0x3u;  // 004D686F lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D6872 push eax
        Push(c, c.esi);  // 004D6873 push esi
        c.ecx = c.edi;  // 004D6874 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D687B);  // 004D6876 call 0x00015A90
    }
    c.ecx = R32(c.edi);  // 004D687B mov ecx, [edi]
    c.edx = c.esp + 0x18u;  // 004D687D lea edx, [esp+0x18]
    c.ecx = c.ecx + c.ebp;  // 004D6881 add ecx, ebp
    Push(c, c.edx);  // 004D6883 push edx
    CallAt(c, 0x00119E50, 0x004D6889);  // 004D6884 call 0x00119E50
    Push(c, 0x0u);  // 004D6889 push 0x00
    Push(c, 0x0u);  // 004D688B push 0x00
    c.ecx = c.esp + 0x1Cu;  // 004D688D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004D6891 push ecx
    Push(c, c.eax);  // 004D6892 push eax
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 004D6893 mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221D0u), 0x004D689E);  // 004D6898 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D689E add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 004D68A1 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 004D68A5 mov [esp+0x10], eax
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 004D68A9 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x004D68B3);  // 004D68AE call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004D68B3 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004D68B7 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004D68C4);  // 004D68BF call 0x0011D640
    c.edi = R32(0x921D6Cu);  // 004D68C4 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x914u);  // 004D68CA mov eax, [edi+0x914]
    c.edi = c.edi + 0x90Cu;  // 004D68D0 add edi, 0x90C
    if (c.ebx >= c.eax) {  // 004D68D8 jb 0x004D68E6
        c.edx = c.esi + 0x3u;  // 004D68DA lea edx, [esi+0x03]
        Push(c, c.edx);  // 004D68DD push edx
        Push(c, c.esi);  // 004D68DE push esi
        c.ecx = c.edi;  // 004D68DF mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D68E6);  // 004D68E1 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 004D68E6 mov edi, [edi]
    c.edi = c.edi + c.ebp;  // 004D68E8 add edi, ebp
    c.edi = R32(c.edi);  // 004D68EA mov edi, [edi]
    Push(c, c.edi);  // 004D68EC push edi
    CallAt(c, 0x0011DB20, 0x004D68F2);  // 004D68ED call 0x0011DB20
    c.edi = c.eax;  // 004D68F2 mov edi, eax
    c.esp = c.esp + 0x4u;  // 004D68F4 add esp, 0x04
    if (c.edi == 0) {  // 004D68F9 jnz 0x004D6900
        c.edi = 0x922E94u;  // 004D68FB mov edi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 004D6900 push 0xFD2768EA
    c.ecx = c.edi;  // 004D6905 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004D690C);  // 004D6907 call 0x0011DB70
    if (c.eax == 0) {  // 004D690E jnz 0x004D691E
        Push(c, 0xFFFFFFFFu);  // 004D6910 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 004D6912 push 0xFD2768EA
        c.ecx = c.edi;  // 004D6917 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x004D691E);  // 004D6919 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x10u);  // 004D691E mov ecx, [esp+0x10]
    W32(c.eax, c.ecx);  // 004D6922 mov [eax], ecx
    c.edi = R32(0x921D6Cu);  // 004D6924 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x914u);  // 004D692A mov eax, [edi+0x914]
    c.edi = c.edi + 0x90Cu;  // 004D6930 add edi, 0x90C
    if (c.ebx >= c.eax) {  // 004D6938 jb 0x004D6946
        c.edx = c.esi + 0x3u;  // 004D693A lea edx, [esi+0x03]
        Push(c, c.edx);  // 004D693D push edx
        Push(c, c.esi);  // 004D693E push esi
        c.ecx = c.edi;  // 004D693F mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D6946);  // 004D6941 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D6946 mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 004D6948 add eax, ebp
    c.eax = R32(c.eax);  // 004D694A mov eax, [eax]
    c.ecx = c.esp + 0x10u;  // 004D694C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004D6950 push ecx
    Push(c, c.eax);  // 004D6951 push eax
    CallAt(c, R32(0x92287Cu), 0x004D6958);  // 004D6952 call [0x0092287C]
    c.edi = R32(0x921D6Cu);  // 004D6958 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x914u);  // 004D695E mov eax, [edi+0x914]
    c.edi = c.edi + 0x90Cu;  // 004D6964 add edi, 0x90C
    c.esp = c.esp + 0x8u;  // 004D696A add esp, 0x08
    if (c.ebx >= c.eax) {  // 004D696F jb 0x004D697D
        c.edx = c.esi + 0x3u;  // 004D6971 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004D6974 push edx
        Push(c, c.esi);  // 004D6975 push esi
        c.ecx = c.edi;  // 004D6976 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D697D);  // 004D6978 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D697D mov eax, [edi]
    c.edi = R32(c.eax + c.ebp * 1);  // 004D697F mov edi, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 004D6982 add eax, ebp
    Push(c, 0x10u);  // 004D6984 push 0x10
    CallAt(c, R32(0x922928u), 0x004D698C);  // 004D6986 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D698C add esp, 0x04
    if (c.eax != 0) {  // 004D6991 jz 0x004D69AC
        W32(c.eax, 0x7F8F1Cu);  // 004D6993 mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, 0x4D61B0u);  // 004D6999 mov dword ptr [eax+0x04], 0x4D61B0
        W32(c.eax + 0x8u, c.edi);  // 004D69A0 mov [eax+0x08], edi
        c.ecx = R32(c.esp + 0x10u);  // 004D69A3 mov ecx, [esp+0x10]
        W32(c.eax + 0xCu, c.ecx);  // 004D69A7 mov [eax+0x0C], ecx
        goto loc_004D69AE;  // 004D69AA jmp 0x004D69AE
    }
    c.eax = 0u;  // 004D69AC xor eax, eax
loc_004D69AE:
    Push(c, 0x0u);  // 004D69AE push 0x00
    Push(c, c.eax);  // 004D69B0 push eax
    Push(c, c.edi);  // 004D69B1 push edi
    Push(c, 0x0u);  // 004D69B2 push 0x00
    Push(c, 0x0u);  // 004D69B4 push 0x00
    Push(c, 0x0u);  // 004D69B6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D69BE);  // 004D69B8 call [0x0092216C]
    c.ecx = R32(0x921D6Cu);  // 004D69BE mov ecx, [0x00921D6C]
    c.eax = R32(c.ecx + 0x914u);  // 004D69C4 mov eax, [ecx+0x914]
    c.esp = c.esp + 0x18u;  // 004D69CA add esp, 0x18
    c.esi = c.esi + 1u;  // 004D69CD inc esi
    c.ebx = 0u;  // 004D69CE xor ebx, ebx
    c.ebp = c.ebp + 0x4u;  // 004D69D0 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 004D69D3 lea edx, [esi-0x01]
    SetLow8(c.ebx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 004D69D8 setl bl
    c.eax = c.ebx;  // 004D69DB mov eax, ebx
    if (c.eax != 0) goto loc_004D6840;  // 004D69DF jnz 0x004D6840
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 004D69E5 or ebp, 0xFFFFFFFF
loc_004D69E8:
    c.xmm[0] = X86Xmm{};  // 004D69E8 xorps xmm0, xmm0
    c.ecx = c.ecx + 0x4u;  // 004D69EB add ecx, 0x04
    Push(c, c.ecx);  // 004D69EE push ecx
    c.eax = c.esp;  // 004D69EF mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 004D69F1 mov byte ptr [eax], 0x01
    W32(c.esp + 0x1Cu, c.esp);  // 004D69F4 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 004D69F8 push ecx
    c.eax = c.esp;  // 004D69F9 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004D69FB mov [esp+0x20], esp
    Push(c, c.ecx);  // 004D69FF push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 004D6A00 movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 004D6A04 mov ecx, [ecx]
    c.eax = c.esp;  // 004D6A06 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004D6A08 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 004D6A0C mov [eax], ecx
    CallAt(c, 0x00148CE0, 0x004D6A13);  // 004D6A0E call 0x00148CE0
    c.eax = R32(0x921D6Cu);  // 004D6A13 mov eax, [0x00921D6C]
    c.esp = c.esp + 0xCu;  // 004D6A18 add esp, 0x0C
    if (c.eax != 0) {  // 004D6A1D jz 0x004D6A24
        c.eax = c.eax + 0x4u;  // 004D6A1F add eax, 0x04
        goto loc_004D6A26;  // 004D6A22 jmp 0x004D6A26
    }
    c.eax = 0u;  // 004D6A24 xor eax, eax
loc_004D6A26:
    c.eax = R32(c.eax);  // 004D6A26 mov eax, [eax]
    Push(c, 0xF973542Eu);  // 004D6A28 push 0xF973542E
    Push(c, c.eax);  // 004D6A2D push eax
    CallAt(c, R32(0x9221A4u), 0x004D6A34);  // 004D6A2E call [0x009221A4]
    c.eax = R32(0x921D6Cu);  // 004D6A34 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004D6A39 add esp, 0x08
    if (c.eax != 0) {  // 004D6A3E jz 0x004D6A45
        c.ecx = c.eax + 0x4u;  // 004D6A40 lea ecx, [eax+0x04]
        goto loc_004D6A47;  // 004D6A43 jmp 0x004D6A47
    }
    c.ecx = 0u;  // 004D6A45 xor ecx, ecx
loc_004D6A47:
    c.edx = R32(c.ecx);  // 004D6A47 mov edx, [ecx]
    c.eax = 0xD06E3679u;  // 004D6A49 mov eax, 0xD06E3679
    Push(c, c.eax);  // 004D6A4E push eax
    Push(c, c.ecx);  // 004D6A4F push ecx
    c.eax = c.esp;  // 004D6A50 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004D6A52 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 004D6A56 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004D6A5D);  // 004D6A58 call 0x0011E570
    c.eax = R32(0x921D88u);  // 004D6A5D mov eax, [0x00921D88]
    Push(c, 0x1u);  // 004D6A62 push 0x01
    Push(c, c.eax);  // 004D6A64 push eax
    CallAt(c, R32(0x922844u), 0x004D6A6B);  // 004D6A65 call [0x00922844]
    c.eax = R32(0x921D6Cu);  // 004D6A6B mov eax, [0x00921D6C]
    c.esp = c.esp + 0x10u;  // 004D6A70 add esp, 0x10
    if (c.eax != 0) {  // 004D6A75 jz 0x004D6A7C
        c.ecx = c.eax + 0x4u;  // 004D6A77 lea ecx, [eax+0x04]
        goto loc_004D6A7E;  // 004D6A7A jmp 0x004D6A7E
    }
    c.ecx = 0u;  // 004D6A7C xor ecx, ecx
loc_004D6A7E:
    c.eax = 0x5831570Du;  // 004D6A7E mov eax, 0x5831570D
    Push(c, c.eax);  // 004D6A83 push eax
    Push(c, c.ecx);  // 004D6A84 push ecx
    c.ecx = R32(c.ecx);  // 004D6A85 mov ecx, [ecx]
    c.eax = c.esp;  // 004D6A87 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004D6A89 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 004D6A8D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004D6A94);  // 004D6A8F call 0x0011E570
    c.eax = R32(0x921D6Cu);  // 004D6A94 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004D6A99 add esp, 0x08
    if (c.eax != 0) {  // 004D6A9E jz 0x004D6AA5
        c.ecx = c.eax + 0x4u;  // 004D6AA0 lea ecx, [eax+0x04]
        goto loc_004D6AA7;  // 004D6AA3 jmp 0x004D6AA7
    }
    c.ecx = 0u;  // 004D6AA5 xor ecx, ecx
loc_004D6AA7:
    LoadSS(c, 0, R32(0x83EB20u));  // 004D6AA7 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ecx);  // 004D6AAF push ecx
    c.eax = c.esp;  // 004D6AB0 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 004D6AB2 mov byte ptr [eax], 0x00
    W32(c.esp + 0x1Cu, c.esp);  // 004D6AB5 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 004D6AB9 push ecx
    c.eax = c.esp;  // 004D6ABA mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004D6ABC mov [esp+0x20], esp
    W32(c.eax, c.xmm[0].u[0]);  // 004D6AC0 movss [eax], xmm0
    c.edx = R32(c.ecx);  // 004D6AC4 mov edx, [ecx]
    Push(c, c.ecx);  // 004D6AC6 push ecx
    c.eax = c.esp;  // 004D6AC7 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004D6AC9 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 004D6ACD mov [eax], edx
    CallAt(c, 0x00148CE0, 0x004D6AD4);  // 004D6ACF call 0x00148CE0
    c.eax = R32(0x921D88u);  // 004D6AD4 mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004D6AD9 push 0x00
    Push(c, c.eax);  // 004D6ADB push eax
    CallAt(c, R32(0x922844u), 0x004D6AE2);  // 004D6ADC call [0x00922844]
    c.eax = R32(0x921D6Cu);  // 004D6AE2 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x914u);  // 004D6AE7 mov ecx, [eax+0x914]
    c.edx = 0u;  // 004D6AED xor edx, edx
    c.esp = c.esp + 0x14u;  // 004D6AEF add esp, 0x14
    c.esi = 0u;  // 004D6AF2 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 004D6AF6 setnle dl
    c.ecx = c.edx;  // 004D6AF9 mov ecx, edx
    if (c.ecx == 0) goto loc_004D6B4B;  // 004D6AFD jz 0x004D6B4B
loc_004D6B00:
    c.edi = c.eax + 0x90Cu;  // 004D6B00 lea edi, [eax+0x90C]
    if (c.esi < R32(c.edi + 0x8u)) {  // 004D6B09 jnb 0x004D6B12
        c.eax = R32(c.edi);  // 004D6B0B mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 004D6B0D lea eax, [eax+esi*4]
        goto loc_004D6B26;  // 004D6B10 jmp 0x004D6B26
    }
    c.eax = c.esi + 0x1u;  // 004D6B12 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004D6B15 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004D6B18 push ecx
    Push(c, c.eax);  // 004D6B19 push eax
    c.ecx = c.edi;  // 004D6B1A mov ecx, edi
    CallAt(c, 0x00015A90, 0x004D6B21);  // 004D6B1C call 0x00015A90
    c.edx = R32(c.edi);  // 004D6B21 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 004D6B23 lea eax, [edx+esi*4]
loc_004D6B26:
    c.eax = R32(c.eax);  // 004D6B26 mov eax, [eax]
    Push(c, c.eax);  // 004D6B28 push eax
    CallAt(c, R32(0x922880u), 0x004D6B2F);  // 004D6B29 call [0x00922880]
    c.eax = R32(0x921D6Cu);  // 004D6B2F mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x914u);  // 004D6B34 mov ecx, [eax+0x914]
    c.esp = c.esp + 0x4u;  // 004D6B3A add esp, 0x04
    c.edx = 0u;  // 004D6B3D xor edx, edx
    c.esi = c.esi + 1u;  // 004D6B3F inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004D6B42 setl dl
    c.ecx = c.edx;  // 004D6B45 mov ecx, edx
    if (c.ecx != 0) goto loc_004D6B00;  // 004D6B49 jnz 0x004D6B00
loc_004D6B4B:
    Push(c, 0x7FE000u);  // 004D6B4B push 0x7FE000
    c.ecx = c.esp + 0x18u;  // 004D6B50 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004D6B59);  // 004D6B54 call 0x0011EB50
    Push(c, 0x0u);  // 004D6B59 push 0x00
    Push(c, 0x0u);  // 004D6B5B push 0x00
    Push(c, 0x0u);  // 004D6B5D push 0x00
    c.eax = c.esp + 0x20u;  // 004D6B5F lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004D6B63 push 0xD786B4C
    Push(c, c.eax);  // 004D6B68 push eax
    W32(c.esp + 0x38u, 0x2u);  // 004D6B69 mov dword ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221C4u), 0x004D6B77);  // 004D6B71 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004D6B77 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004D6B7A lea ecx, [esp+0x14]
    c.esi = c.eax;  // 004D6B7E mov esi, eax
    W32(c.esp + 0x24u, c.ebp);  // 004D6B80 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x004D6B89);  // 004D6B84 call 0x0011D640
    Push(c, c.esi);  // 004D6B89 push esi
    CallAt(c, R32(0x922880u), 0x004D6B90);  // 004D6B8A call [0x00922880]
    c.esp = c.esp + 0x4u;  // 004D6B90 add esp, 0x04
    c.eax = 0x485DE552u;  // 004D6B93 mov eax, 0x485DE552
    Push(c, c.eax);  // 004D6B98 push eax
    Push(c, c.ecx);  // 004D6B99 push ecx
    c.eax = c.esp;  // 004D6B9A mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004D6B9C mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 004D6BA0 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004D6BA7);  // 004D6BA2 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 004D6BA7 add esp, 0x04
    c.eax = c.esp;  // 004D6BAA mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D6BAC mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004D6BB0 mov [eax], esi
    CallAt(c, 0x004C7710, 0x004D6BB7);  // 004D6BB2 call 0x004C7710
    c.esp = c.esp + 0x4u;  // 004D6BB7 add esp, 0x04
    Push(c, 0x7FE794u);  // 004D6BBA push 0x7FE794
    c.ecx = c.esp + 0x18u;  // 004D6BBF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004D6BC8);  // 004D6BC3 call 0x0011EB50
    Push(c, 0x0u);  // 004D6BC8 push 0x00
    Push(c, 0x0u);  // 004D6BCA push 0x00
    Push(c, 0x0u);  // 004D6BCC push 0x00
    c.ecx = c.esp + 0x20u;  // 004D6BCE lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004D6BD2 push 0xD786B4C
    Push(c, c.ecx);  // 004D6BD7 push ecx
    W32(c.esp + 0x38u, 0x3u);  // 004D6BD8 mov dword ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9221C4u), 0x004D6BE6);  // 004D6BE0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004D6BE6 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004D6BE9 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004D6BED mov edi, eax
    W32(c.esp + 0x24u, c.ebp);  // 004D6BEF mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x004D6BF8);  // 004D6BF3 call 0x0011D640
    Push(c, c.ecx);  // 004D6BF8 push ecx
    c.eax = c.esp;  // 004D6BF9 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D6BFB mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004D6BFF mov [eax], esi
    CallAt(c, 0x004BF900, 0x004D6C06);  // 004D6C01 call 0x004BF900
    c.eax = c.esp;  // 004D6C06 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D6C08 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 004D6C0C mov [eax], edi
    CallAt(c, 0x0019B940, 0x004D6C13);  // 004D6C0E call 0x0019B940
    c.esp = c.esp + 0x4u;  // 004D6C13 add esp, 0x04
    c.eax = 0xE2A210CFu;  // 004D6C16 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004D6C1B push eax
    Push(c, c.ecx);  // 004D6C1C push ecx
    c.eax = c.esp;  // 004D6C1D mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004D6C1F mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 004D6C23 mov [eax], edi
    CallAt(c, 0x0011E570, 0x004D6C2A);  // 004D6C25 call 0x0011E570
    c.eax = R32(0x921D6Cu);  // 004D6C2A mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004D6C2F add esp, 0x08
    if (c.eax != 0) {  // 004D6C34 jz 0x004D6C3B
        c.eax = c.eax + 0x4u;  // 004D6C36 add eax, 0x04
        goto loc_004D6C3D;  // 004D6C39 jmp 0x004D6C3D
    }
    c.eax = 0u;  // 004D6C3B xor eax, eax
loc_004D6C3D:
    c.edi = R32(c.eax);  // 004D6C3D mov edi, [eax]
    Push(c, 0xCu);  // 004D6C3F push 0x0C
    CallAt(c, R32(0x922928u), 0x004D6C47);  // 004D6C41 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D6C47 add esp, 0x04
    if (c.eax != 0) {  // 004D6C4C jz 0x004D6C60
        W32(c.eax, 0x7F5BA0u);  // 004D6C4E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4C7DF0u);  // 004D6C54 mov dword ptr [eax+0x04], 0x4C7DF0
        W32(c.eax + 0x8u, c.edi);  // 004D6C5B mov [eax+0x08], edi
        goto loc_004D6C62;  // 004D6C5E jmp 0x004D6C62
    }
    c.eax = 0u;  // 004D6C60 xor eax, eax
loc_004D6C62:
    Push(c, 0x0u);  // 004D6C62 push 0x00
    Push(c, c.eax);  // 004D6C64 push eax
    Push(c, c.edi);  // 004D6C65 push edi
    Push(c, 0x0u);  // 004D6C66 push 0x00
    Push(c, 0x0u);  // 004D6C68 push 0x00
    Push(c, 0x0u);  // 004D6C6A push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D6C72);  // 004D6C6C call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004D6C72 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004D6C77 add esp, 0x18
    if (c.eax != 0) {  // 004D6C7C jz 0x004D6C83
        c.eax = c.eax + 0x4u;  // 004D6C7E add eax, 0x04
        goto loc_004D6C85;  // 004D6C81 jmp 0x004D6C85
    }
    c.eax = 0u;  // 004D6C83 xor eax, eax
loc_004D6C85:
    c.eax = R32(c.eax);  // 004D6C85 mov eax, [eax]
    Push(c, 0xEB28455Bu);  // 004D6C87 push 0xEB28455B
    Push(c, c.eax);  // 004D6C8C push eax
    CallAt(c, R32(0x9221A4u), 0x004D6C93);  // 004D6C8D call [0x009221A4]
    c.edx = R32(0x921D88u);  // 004D6C93 mov edx, [0x00921D88]
    c.esp = c.esp + 0x8u;  // 004D6C99 add esp, 0x08
    c.eax = 0xB215E12Fu;  // 004D6C9C mov eax, 0xB215E12F
    Push(c, c.eax);  // 004D6CA1 push eax
    Push(c, c.ecx);  // 004D6CA2 push ecx
    c.eax = c.esp;  // 004D6CA3 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004D6CA5 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 004D6CA9 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004D6CB0);  // 004D6CAB call 0x0011E570
    c.eax = R32(0x921D6Cu);  // 004D6CB0 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004D6CB5 add esp, 0x08
    if (c.eax != 0) {  // 004D6CBA jz 0x004D6CC1
        c.eax = c.eax + 0x4u;  // 004D6CBC add eax, 0x04
        goto loc_004D6CC3;  // 004D6CBF jmp 0x004D6CC3
    }
    c.eax = 0u;  // 004D6CC1 xor eax, eax
loc_004D6CC3:
    c.eax = R32(c.eax);  // 004D6CC3 mov eax, [eax]
    Push(c, 0x4BEBC305u);  // 004D6CC5 push 0x4BEBC305
    Push(c, c.eax);  // 004D6CCA push eax
    CallAt(c, R32(0x9221A4u), 0x004D6CD1);  // 004D6CCB call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 004D6CD1 add esp, 0x04
    c.eax = c.esp;  // 004D6CD4 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D6CD6 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004D6CDA mov [eax], esi
    CallAt(c, 0x004BF9B0, 0x004D6CE1);  // 004D6CDC call 0x004BF9B0
    c.eax = R32(0x921D6Cu);  // 004D6CE1 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x4u;  // 004D6CE6 add esp, 0x04
    if (c.eax != 0) {  // 004D6CEB jz 0x004D6CF2
        c.eax = c.eax + 0x4u;  // 004D6CED add eax, 0x04
        goto loc_004D6CF4;  // 004D6CF0 jmp 0x004D6CF4
    }
    c.eax = 0u;  // 004D6CF2 xor eax, eax
loc_004D6CF4:
    c.ecx = R32(c.eax);  // 004D6CF4 mov ecx, [eax]
    Push(c, 0xE0FB87F5u);  // 004D6CF6 push 0xE0FB87F5
    Push(c, c.ecx);  // 004D6CFB push ecx
    CallAt(c, R32(0x9221A4u), 0x004D6D02);  // 004D6CFC call [0x009221A4]
    c.eax = R32(0x921D6Cu);  // 004D6D02 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004D6D07 add esp, 0x08
    if (c.eax != 0) {  // 004D6D0C jz 0x004D6D13
        c.ecx = c.eax + 0x4u;  // 004D6D0E lea ecx, [eax+0x04]
        goto loc_004D6D15;  // 004D6D11 jmp 0x004D6D15
    }
    c.ecx = 0u;  // 004D6D13 xor ecx, ecx
loc_004D6D15:
    c.edx = R32(c.ecx);  // 004D6D15 mov edx, [ecx]
    Push(c, c.ecx);  // 004D6D17 push ecx
    c.eax = c.esp;  // 004D6D18 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D6D1A mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 004D6D1E mov [eax], edx
    CallAt(c, 0x004CFBE0, 0x004D6D25);  // 004D6D20 call 0x004CFBE0
    c.eax = R32(0x921D6Cu);  // 004D6D25 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x4u;  // 004D6D2A add esp, 0x04
    if (c.eax != 0) {  // 004D6D2F jz 0x004D6D36
        c.ecx = c.eax + 0x4u;  // 004D6D31 lea ecx, [eax+0x04]
        goto loc_004D6D38;  // 004D6D34 jmp 0x004D6D38
    }
    c.ecx = 0u;  // 004D6D36 xor ecx, ecx
loc_004D6D38:
    Push(c, c.ecx);  // 004D6D38 push ecx
    c.ecx = R32(c.ecx);  // 004D6D39 mov ecx, [ecx]
    c.eax = c.esp;  // 004D6D3B mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D6D3D mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 004D6D41 mov [eax], ecx
    CallAt(c, 0x004BFAD0, 0x004D6D48);  // 004D6D43 call 0x004BFAD0
    c.eax = R32(0x921D6Cu);  // 004D6D48 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x4u;  // 004D6D4D add esp, 0x04
    if (c.eax != 0) {  // 004D6D52 jz 0x004D6D59
        c.eax = c.eax + 0x4u;  // 004D6D54 add eax, 0x04
        goto loc_004D6D5B;  // 004D6D57 jmp 0x004D6D5B
    }
    c.eax = 0u;  // 004D6D59 xor eax, eax
loc_004D6D5B:
    c.esi = R32(c.eax);  // 004D6D5B mov esi, [eax]
    Push(c, 0xCu);  // 004D6D5D push 0x0C
    CallAt(c, R32(0x922928u), 0x004D6D65);  // 004D6D5F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D6D65 add esp, 0x04
    if (c.eax != 0) {  // 004D6D6A jz 0x004D6D7E
        W32(c.eax, 0x7F5BA0u);  // 004D6D6C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CFE20u);  // 004D6D72 mov dword ptr [eax+0x04], 0x4CFE20
        W32(c.eax + 0x8u, c.esi);  // 004D6D79 mov [eax+0x08], esi
        goto loc_004D6D80;  // 004D6D7C jmp 0x004D6D80
    }
    c.eax = 0u;  // 004D6D7E xor eax, eax
loc_004D6D80:
    Push(c, 0x0u);  // 004D6D80 push 0x00
    Push(c, c.eax);  // 004D6D82 push eax
    Push(c, c.esi);  // 004D6D83 push esi
    Push(c, 0x0u);  // 004D6D84 push 0x00
    Push(c, 0x0u);  // 004D6D86 push 0x00
    Push(c, 0x0u);  // 004D6D88 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D6D90);  // 004D6D8A call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 004D6D90 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 004D6D94 add esp, 0x18
    c.edi = Pop(c);  // 004D6D97 pop edi
    c.esi = Pop(c);  // 004D6D98 pop esi
    c.ebp = Pop(c);  // 004D6D99 pop ebp
    W32(c.fs_base, c.ecx);  // 004D6D9A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004D6DA1 pop ebx
    c.esp = c.esp + 0x18u;  // 004D6DA2 add esp, 0x18
    return Ret(c);  // 004D6DA5 ret
}

// BroLvl_tunisia_DynArray_Resize_ScrEnt_GetTarget_targetname (004D6839): calls DynArray_Resize ("targetname"), ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetVehicleNode, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, the script interface's GScr_Vehicle_AttachPath, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Mission_Call141890, the script interface's Scr_QueueNotify, Scr_WaitTill, the script interface's GScr_PlayerSetInt_58c, Scr_WaitTill, Mission_Call141890, the script interface's GScr_PlayerSetInt_58c, DynArray_Resize, the script interface's GScr_Vehicle_StartPath, the script interface's GScr_GetEntArray ("halftrack_crossroads"), the script interface's GScr_Vehicle_StartPath, Scr_WaitTill, BroLvl_tunisia_HalftrackCrew, the script interface's GScr_GetEntArray ("crossroads_start"), BroLvl_tunisia_CallOnArray9228CC, BroScr_TriggerOn, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, Scr_WaitTill, the script interface's Scr_QueueNotify, BroLvl_tunisia_Wait_4BF9B0, the script interface's Scr_QueueNotify, BroLvl_tunisia_SpawnWithAccuracy, BroLvl_tunisia_CrossroadsDkramerGuys_WaitLoop_4BFAD0, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0xFD2768EA, 0xF973542E, 0xEB28455B, 0x4BEBC305, 0xE0FB87F5); sets to 1 the byte +0x34 of an object it holds (the level object for a notify); threads of BroLvl_tunisia_CrossroadsDefenders; in an SEH frame, its script strings released
void BroLvl_tunisia_DynArray_Resize_ScrEnt_GetTarget_targetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 004D6839 lea esp, [esp]
loc_004D6840:
    Push(c, 0x82DDA8u);  // 004D6840 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004D6845 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004D684E);  // 004D6849 call 0x0011EB50
    c.edi = R32(0x921D6Cu);  // 004D684E mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x914u);  // 004D6854 mov eax, [edi+0x914]
    c.edi = c.edi + 0x90Cu;  // 004D685A add edi, 0x90C
    c.ebx = c.esi - 0x1u;  // 004D6860 lea ebx, [esi-0x01]
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x24u, 0x0u);  // 004D6865 mov dword ptr [esp+0x24], 0x00
    if (ua >= ub) {  // 004D686D jb 0x004D687B
        c.eax = c.esi + 0x3u;  // 004D686F lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D6872 push eax
        Push(c, c.esi);  // 004D6873 push esi
        c.ecx = c.edi;  // 004D6874 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D687B);  // 004D6876 call 0x00015A90
    }
    c.ecx = R32(c.edi);  // 004D687B mov ecx, [edi]
    c.edx = c.esp + 0x18u;  // 004D687D lea edx, [esp+0x18]
    c.ecx = c.ecx + c.ebp;  // 004D6881 add ecx, ebp
    Push(c, c.edx);  // 004D6883 push edx
    CallAt(c, 0x00119E50, 0x004D6889);  // 004D6884 call 0x00119E50
    Push(c, 0x0u);  // 004D6889 push 0x00
    Push(c, 0x0u);  // 004D688B push 0x00
    c.ecx = c.esp + 0x1Cu;  // 004D688D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004D6891 push ecx
    Push(c, c.eax);  // 004D6892 push eax
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 004D6893 mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221D0u), 0x004D689E);  // 004D6898 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D689E add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 004D68A1 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 004D68A5 mov [esp+0x10], eax
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 004D68A9 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x004D68B3);  // 004D68AE call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004D68B3 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004D68B7 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004D68C4);  // 004D68BF call 0x0011D640
    c.edi = R32(0x921D6Cu);  // 004D68C4 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x914u);  // 004D68CA mov eax, [edi+0x914]
    c.edi = c.edi + 0x90Cu;  // 004D68D0 add edi, 0x90C
    if (c.ebx >= c.eax) {  // 004D68D8 jb 0x004D68E6
        c.edx = c.esi + 0x3u;  // 004D68DA lea edx, [esi+0x03]
        Push(c, c.edx);  // 004D68DD push edx
        Push(c, c.esi);  // 004D68DE push esi
        c.ecx = c.edi;  // 004D68DF mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D68E6);  // 004D68E1 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 004D68E6 mov edi, [edi]
    c.edi = c.edi + c.ebp;  // 004D68E8 add edi, ebp
    c.edi = R32(c.edi);  // 004D68EA mov edi, [edi]
    Push(c, c.edi);  // 004D68EC push edi
    CallAt(c, 0x0011DB20, 0x004D68F2);  // 004D68ED call 0x0011DB20
    c.edi = c.eax;  // 004D68F2 mov edi, eax
    c.esp = c.esp + 0x4u;  // 004D68F4 add esp, 0x04
    if (c.edi == 0) {  // 004D68F9 jnz 0x004D6900
        c.edi = 0x922E94u;  // 004D68FB mov edi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 004D6900 push 0xFD2768EA
    c.ecx = c.edi;  // 004D6905 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004D690C);  // 004D6907 call 0x0011DB70
    if (c.eax == 0) {  // 004D690E jnz 0x004D691E
        Push(c, 0xFFFFFFFFu);  // 004D6910 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 004D6912 push 0xFD2768EA
        c.ecx = c.edi;  // 004D6917 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x004D691E);  // 004D6919 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x10u);  // 004D691E mov ecx, [esp+0x10]
    W32(c.eax, c.ecx);  // 004D6922 mov [eax], ecx
    c.edi = R32(0x921D6Cu);  // 004D6924 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x914u);  // 004D692A mov eax, [edi+0x914]
    c.edi = c.edi + 0x90Cu;  // 004D6930 add edi, 0x90C
    if (c.ebx >= c.eax) {  // 004D6938 jb 0x004D6946
        c.edx = c.esi + 0x3u;  // 004D693A lea edx, [esi+0x03]
        Push(c, c.edx);  // 004D693D push edx
        Push(c, c.esi);  // 004D693E push esi
        c.ecx = c.edi;  // 004D693F mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D6946);  // 004D6941 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D6946 mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 004D6948 add eax, ebp
    c.eax = R32(c.eax);  // 004D694A mov eax, [eax]
    c.ecx = c.esp + 0x10u;  // 004D694C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004D6950 push ecx
    Push(c, c.eax);  // 004D6951 push eax
    CallAt(c, R32(0x92287Cu), 0x004D6958);  // 004D6952 call [0x0092287C]
    c.edi = R32(0x921D6Cu);  // 004D6958 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x914u);  // 004D695E mov eax, [edi+0x914]
    c.edi = c.edi + 0x90Cu;  // 004D6964 add edi, 0x90C
    c.esp = c.esp + 0x8u;  // 004D696A add esp, 0x08
    if (c.ebx >= c.eax) {  // 004D696F jb 0x004D697D
        c.edx = c.esi + 0x3u;  // 004D6971 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004D6974 push edx
        Push(c, c.esi);  // 004D6975 push esi
        c.ecx = c.edi;  // 004D6976 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D697D);  // 004D6978 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D697D mov eax, [edi]
    c.edi = R32(c.eax + c.ebp * 1);  // 004D697F mov edi, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 004D6982 add eax, ebp
    Push(c, 0x10u);  // 004D6984 push 0x10
    CallAt(c, R32(0x922928u), 0x004D698C);  // 004D6986 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D698C add esp, 0x04
    if (c.eax != 0) {  // 004D6991 jz 0x004D69AC
        W32(c.eax, 0x7F8F1Cu);  // 004D6993 mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, 0x4D61B0u);  // 004D6999 mov dword ptr [eax+0x04], 0x4D61B0
        W32(c.eax + 0x8u, c.edi);  // 004D69A0 mov [eax+0x08], edi
        c.ecx = R32(c.esp + 0x10u);  // 004D69A3 mov ecx, [esp+0x10]
        W32(c.eax + 0xCu, c.ecx);  // 004D69A7 mov [eax+0x0C], ecx
        goto loc_004D69AE;  // 004D69AA jmp 0x004D69AE
    }
    c.eax = 0u;  // 004D69AC xor eax, eax
loc_004D69AE:
    Push(c, 0x0u);  // 004D69AE push 0x00
    Push(c, c.eax);  // 004D69B0 push eax
    Push(c, c.edi);  // 004D69B1 push edi
    Push(c, 0x0u);  // 004D69B2 push 0x00
    Push(c, 0x0u);  // 004D69B4 push 0x00
    Push(c, 0x0u);  // 004D69B6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D69BE);  // 004D69B8 call [0x0092216C]
    c.ecx = R32(0x921D6Cu);  // 004D69BE mov ecx, [0x00921D6C]
    c.eax = R32(c.ecx + 0x914u);  // 004D69C4 mov eax, [ecx+0x914]
    c.esp = c.esp + 0x18u;  // 004D69CA add esp, 0x18
    c.esi = c.esi + 1u;  // 004D69CD inc esi
    c.ebx = 0u;  // 004D69CE xor ebx, ebx
    c.ebp = c.ebp + 0x4u;  // 004D69D0 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 004D69D3 lea edx, [esi-0x01]
    SetLow8(c.ebx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 004D69D8 setl bl
    c.eax = c.ebx;  // 004D69DB mov eax, ebx
    if (c.eax != 0) goto loc_004D6840;  // 004D69DF jnz 0x004D6840
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 004D69E5 or ebp, 0xFFFFFFFF
    c.xmm[0] = X86Xmm{};  // 004D69E8 xorps xmm0, xmm0
    c.ecx = c.ecx + 0x4u;  // 004D69EB add ecx, 0x04
    Push(c, c.ecx);  // 004D69EE push ecx
    c.eax = c.esp;  // 004D69EF mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 004D69F1 mov byte ptr [eax], 0x01
    W32(c.esp + 0x1Cu, c.esp);  // 004D69F4 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 004D69F8 push ecx
    c.eax = c.esp;  // 004D69F9 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004D69FB mov [esp+0x20], esp
    Push(c, c.ecx);  // 004D69FF push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 004D6A00 movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 004D6A04 mov ecx, [ecx]
    c.eax = c.esp;  // 004D6A06 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004D6A08 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 004D6A0C mov [eax], ecx
    CallAt(c, 0x00148CE0, 0x004D6A13);  // 004D6A0E call 0x00148CE0
    c.eax = R32(0x921D6Cu);  // 004D6A13 mov eax, [0x00921D6C]
    c.esp = c.esp + 0xCu;  // 004D6A18 add esp, 0x0C
    if (c.eax != 0) {  // 004D6A1D jz 0x004D6A24
        c.eax = c.eax + 0x4u;  // 004D6A1F add eax, 0x04
        goto loc_004D6A26;  // 004D6A22 jmp 0x004D6A26
    }
    c.eax = 0u;  // 004D6A24 xor eax, eax
loc_004D6A26:
    c.eax = R32(c.eax);  // 004D6A26 mov eax, [eax]
    Push(c, 0xF973542Eu);  // 004D6A28 push 0xF973542E
    Push(c, c.eax);  // 004D6A2D push eax
    CallAt(c, R32(0x9221A4u), 0x004D6A34);  // 004D6A2E call [0x009221A4]
    c.eax = R32(0x921D6Cu);  // 004D6A34 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004D6A39 add esp, 0x08
    if (c.eax != 0) {  // 004D6A3E jz 0x004D6A45
        c.ecx = c.eax + 0x4u;  // 004D6A40 lea ecx, [eax+0x04]
        goto loc_004D6A47;  // 004D6A43 jmp 0x004D6A47
    }
    c.ecx = 0u;  // 004D6A45 xor ecx, ecx
loc_004D6A47:
    c.edx = R32(c.ecx);  // 004D6A47 mov edx, [ecx]
    c.eax = 0xD06E3679u;  // 004D6A49 mov eax, 0xD06E3679
    Push(c, c.eax);  // 004D6A4E push eax
    Push(c, c.ecx);  // 004D6A4F push ecx
    c.eax = c.esp;  // 004D6A50 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004D6A52 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 004D6A56 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004D6A5D);  // 004D6A58 call 0x0011E570
    c.eax = R32(0x921D88u);  // 004D6A5D mov eax, [0x00921D88]
    Push(c, 0x1u);  // 004D6A62 push 0x01
    Push(c, c.eax);  // 004D6A64 push eax
    CallAt(c, R32(0x922844u), 0x004D6A6B);  // 004D6A65 call [0x00922844]
    c.eax = R32(0x921D6Cu);  // 004D6A6B mov eax, [0x00921D6C]
    c.esp = c.esp + 0x10u;  // 004D6A70 add esp, 0x10
    if (c.eax != 0) {  // 004D6A75 jz 0x004D6A7C
        c.ecx = c.eax + 0x4u;  // 004D6A77 lea ecx, [eax+0x04]
        goto loc_004D6A7E;  // 004D6A7A jmp 0x004D6A7E
    }
    c.ecx = 0u;  // 004D6A7C xor ecx, ecx
loc_004D6A7E:
    c.eax = 0x5831570Du;  // 004D6A7E mov eax, 0x5831570D
    Push(c, c.eax);  // 004D6A83 push eax
    Push(c, c.ecx);  // 004D6A84 push ecx
    c.ecx = R32(c.ecx);  // 004D6A85 mov ecx, [ecx]
    c.eax = c.esp;  // 004D6A87 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004D6A89 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 004D6A8D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004D6A94);  // 004D6A8F call 0x0011E570
    c.eax = R32(0x921D6Cu);  // 004D6A94 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004D6A99 add esp, 0x08
    if (c.eax != 0) {  // 004D6A9E jz 0x004D6AA5
        c.ecx = c.eax + 0x4u;  // 004D6AA0 lea ecx, [eax+0x04]
        goto loc_004D6AA7;  // 004D6AA3 jmp 0x004D6AA7
    }
    c.ecx = 0u;  // 004D6AA5 xor ecx, ecx
loc_004D6AA7:
    LoadSS(c, 0, R32(0x83EB20u));  // 004D6AA7 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ecx);  // 004D6AAF push ecx
    c.eax = c.esp;  // 004D6AB0 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 004D6AB2 mov byte ptr [eax], 0x00
    W32(c.esp + 0x1Cu, c.esp);  // 004D6AB5 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 004D6AB9 push ecx
    c.eax = c.esp;  // 004D6ABA mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004D6ABC mov [esp+0x20], esp
    W32(c.eax, c.xmm[0].u[0]);  // 004D6AC0 movss [eax], xmm0
    c.edx = R32(c.ecx);  // 004D6AC4 mov edx, [ecx]
    Push(c, c.ecx);  // 004D6AC6 push ecx
    c.eax = c.esp;  // 004D6AC7 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004D6AC9 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 004D6ACD mov [eax], edx
    CallAt(c, 0x00148CE0, 0x004D6AD4);  // 004D6ACF call 0x00148CE0
    c.eax = R32(0x921D88u);  // 004D6AD4 mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004D6AD9 push 0x00
    Push(c, c.eax);  // 004D6ADB push eax
    CallAt(c, R32(0x922844u), 0x004D6AE2);  // 004D6ADC call [0x00922844]
    c.eax = R32(0x921D6Cu);  // 004D6AE2 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x914u);  // 004D6AE7 mov ecx, [eax+0x914]
    c.edx = 0u;  // 004D6AED xor edx, edx
    c.esp = c.esp + 0x14u;  // 004D6AEF add esp, 0x14
    c.esi = 0u;  // 004D6AF2 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 004D6AF6 setnle dl
    c.ecx = c.edx;  // 004D6AF9 mov ecx, edx
    if (c.ecx == 0) goto loc_004D6B4B;  // 004D6AFD jz 0x004D6B4B
loc_004D6B00:
    c.edi = c.eax + 0x90Cu;  // 004D6B00 lea edi, [eax+0x90C]
    if (c.esi < R32(c.edi + 0x8u)) {  // 004D6B09 jnb 0x004D6B12
        c.eax = R32(c.edi);  // 004D6B0B mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 004D6B0D lea eax, [eax+esi*4]
        goto loc_004D6B26;  // 004D6B10 jmp 0x004D6B26
    }
    c.eax = c.esi + 0x1u;  // 004D6B12 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004D6B15 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004D6B18 push ecx
    Push(c, c.eax);  // 004D6B19 push eax
    c.ecx = c.edi;  // 004D6B1A mov ecx, edi
    CallAt(c, 0x00015A90, 0x004D6B21);  // 004D6B1C call 0x00015A90
    c.edx = R32(c.edi);  // 004D6B21 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 004D6B23 lea eax, [edx+esi*4]
loc_004D6B26:
    c.eax = R32(c.eax);  // 004D6B26 mov eax, [eax]
    Push(c, c.eax);  // 004D6B28 push eax
    CallAt(c, R32(0x922880u), 0x004D6B2F);  // 004D6B29 call [0x00922880]
    c.eax = R32(0x921D6Cu);  // 004D6B2F mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x914u);  // 004D6B34 mov ecx, [eax+0x914]
    c.esp = c.esp + 0x4u;  // 004D6B3A add esp, 0x04
    c.edx = 0u;  // 004D6B3D xor edx, edx
    c.esi = c.esi + 1u;  // 004D6B3F inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004D6B42 setl dl
    c.ecx = c.edx;  // 004D6B45 mov ecx, edx
    if (c.ecx != 0) goto loc_004D6B00;  // 004D6B49 jnz 0x004D6B00
loc_004D6B4B:
    Push(c, 0x7FE000u);  // 004D6B4B push 0x7FE000
    c.ecx = c.esp + 0x18u;  // 004D6B50 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004D6B59);  // 004D6B54 call 0x0011EB50
    Push(c, 0x0u);  // 004D6B59 push 0x00
    Push(c, 0x0u);  // 004D6B5B push 0x00
    Push(c, 0x0u);  // 004D6B5D push 0x00
    c.eax = c.esp + 0x20u;  // 004D6B5F lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004D6B63 push 0xD786B4C
    Push(c, c.eax);  // 004D6B68 push eax
    W32(c.esp + 0x38u, 0x2u);  // 004D6B69 mov dword ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221C4u), 0x004D6B77);  // 004D6B71 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004D6B77 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004D6B7A lea ecx, [esp+0x14]
    c.esi = c.eax;  // 004D6B7E mov esi, eax
    W32(c.esp + 0x24u, c.ebp);  // 004D6B80 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x004D6B89);  // 004D6B84 call 0x0011D640
    Push(c, c.esi);  // 004D6B89 push esi
    CallAt(c, R32(0x922880u), 0x004D6B90);  // 004D6B8A call [0x00922880]
    c.esp = c.esp + 0x4u;  // 004D6B90 add esp, 0x04
    c.eax = 0x485DE552u;  // 004D6B93 mov eax, 0x485DE552
    Push(c, c.eax);  // 004D6B98 push eax
    Push(c, c.ecx);  // 004D6B99 push ecx
    c.eax = c.esp;  // 004D6B9A mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004D6B9C mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 004D6BA0 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004D6BA7);  // 004D6BA2 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 004D6BA7 add esp, 0x04
    c.eax = c.esp;  // 004D6BAA mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D6BAC mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004D6BB0 mov [eax], esi
    CallAt(c, 0x004C7710, 0x004D6BB7);  // 004D6BB2 call 0x004C7710
    c.esp = c.esp + 0x4u;  // 004D6BB7 add esp, 0x04
    Push(c, 0x7FE794u);  // 004D6BBA push 0x7FE794
    c.ecx = c.esp + 0x18u;  // 004D6BBF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004D6BC8);  // 004D6BC3 call 0x0011EB50
    Push(c, 0x0u);  // 004D6BC8 push 0x00
    Push(c, 0x0u);  // 004D6BCA push 0x00
    Push(c, 0x0u);  // 004D6BCC push 0x00
    c.ecx = c.esp + 0x20u;  // 004D6BCE lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004D6BD2 push 0xD786B4C
    Push(c, c.ecx);  // 004D6BD7 push ecx
    W32(c.esp + 0x38u, 0x3u);  // 004D6BD8 mov dword ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9221C4u), 0x004D6BE6);  // 004D6BE0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004D6BE6 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004D6BE9 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004D6BED mov edi, eax
    W32(c.esp + 0x24u, c.ebp);  // 004D6BEF mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x004D6BF8);  // 004D6BF3 call 0x0011D640
    Push(c, c.ecx);  // 004D6BF8 push ecx
    c.eax = c.esp;  // 004D6BF9 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D6BFB mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004D6BFF mov [eax], esi
    CallAt(c, 0x004BF900, 0x004D6C06);  // 004D6C01 call 0x004BF900
    c.eax = c.esp;  // 004D6C06 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D6C08 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 004D6C0C mov [eax], edi
    CallAt(c, 0x0019B940, 0x004D6C13);  // 004D6C0E call 0x0019B940
    c.esp = c.esp + 0x4u;  // 004D6C13 add esp, 0x04
    c.eax = 0xE2A210CFu;  // 004D6C16 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004D6C1B push eax
    Push(c, c.ecx);  // 004D6C1C push ecx
    c.eax = c.esp;  // 004D6C1D mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004D6C1F mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 004D6C23 mov [eax], edi
    CallAt(c, 0x0011E570, 0x004D6C2A);  // 004D6C25 call 0x0011E570
    c.eax = R32(0x921D6Cu);  // 004D6C2A mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004D6C2F add esp, 0x08
    if (c.eax != 0) {  // 004D6C34 jz 0x004D6C3B
        c.eax = c.eax + 0x4u;  // 004D6C36 add eax, 0x04
        goto loc_004D6C3D;  // 004D6C39 jmp 0x004D6C3D
    }
    c.eax = 0u;  // 004D6C3B xor eax, eax
loc_004D6C3D:
    c.edi = R32(c.eax);  // 004D6C3D mov edi, [eax]
    Push(c, 0xCu);  // 004D6C3F push 0x0C
    CallAt(c, R32(0x922928u), 0x004D6C47);  // 004D6C41 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D6C47 add esp, 0x04
    if (c.eax != 0) {  // 004D6C4C jz 0x004D6C60
        W32(c.eax, 0x7F5BA0u);  // 004D6C4E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4C7DF0u);  // 004D6C54 mov dword ptr [eax+0x04], 0x4C7DF0
        W32(c.eax + 0x8u, c.edi);  // 004D6C5B mov [eax+0x08], edi
        goto loc_004D6C62;  // 004D6C5E jmp 0x004D6C62
    }
    c.eax = 0u;  // 004D6C60 xor eax, eax
loc_004D6C62:
    Push(c, 0x0u);  // 004D6C62 push 0x00
    Push(c, c.eax);  // 004D6C64 push eax
    Push(c, c.edi);  // 004D6C65 push edi
    Push(c, 0x0u);  // 004D6C66 push 0x00
    Push(c, 0x0u);  // 004D6C68 push 0x00
    Push(c, 0x0u);  // 004D6C6A push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D6C72);  // 004D6C6C call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004D6C72 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004D6C77 add esp, 0x18
    if (c.eax != 0) {  // 004D6C7C jz 0x004D6C83
        c.eax = c.eax + 0x4u;  // 004D6C7E add eax, 0x04
        goto loc_004D6C85;  // 004D6C81 jmp 0x004D6C85
    }
    c.eax = 0u;  // 004D6C83 xor eax, eax
loc_004D6C85:
    c.eax = R32(c.eax);  // 004D6C85 mov eax, [eax]
    Push(c, 0xEB28455Bu);  // 004D6C87 push 0xEB28455B
    Push(c, c.eax);  // 004D6C8C push eax
    CallAt(c, R32(0x9221A4u), 0x004D6C93);  // 004D6C8D call [0x009221A4]
    c.edx = R32(0x921D88u);  // 004D6C93 mov edx, [0x00921D88]
    c.esp = c.esp + 0x8u;  // 004D6C99 add esp, 0x08
    c.eax = 0xB215E12Fu;  // 004D6C9C mov eax, 0xB215E12F
    Push(c, c.eax);  // 004D6CA1 push eax
    Push(c, c.ecx);  // 004D6CA2 push ecx
    c.eax = c.esp;  // 004D6CA3 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004D6CA5 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 004D6CA9 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004D6CB0);  // 004D6CAB call 0x0011E570
    c.eax = R32(0x921D6Cu);  // 004D6CB0 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004D6CB5 add esp, 0x08
    if (c.eax != 0) {  // 004D6CBA jz 0x004D6CC1
        c.eax = c.eax + 0x4u;  // 004D6CBC add eax, 0x04
        goto loc_004D6CC3;  // 004D6CBF jmp 0x004D6CC3
    }
    c.eax = 0u;  // 004D6CC1 xor eax, eax
loc_004D6CC3:
    c.eax = R32(c.eax);  // 004D6CC3 mov eax, [eax]
    Push(c, 0x4BEBC305u);  // 004D6CC5 push 0x4BEBC305
    Push(c, c.eax);  // 004D6CCA push eax
    CallAt(c, R32(0x9221A4u), 0x004D6CD1);  // 004D6CCB call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 004D6CD1 add esp, 0x04
    c.eax = c.esp;  // 004D6CD4 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D6CD6 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004D6CDA mov [eax], esi
    CallAt(c, 0x004BF9B0, 0x004D6CE1);  // 004D6CDC call 0x004BF9B0
    c.eax = R32(0x921D6Cu);  // 004D6CE1 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x4u;  // 004D6CE6 add esp, 0x04
    if (c.eax != 0) {  // 004D6CEB jz 0x004D6CF2
        c.eax = c.eax + 0x4u;  // 004D6CED add eax, 0x04
        goto loc_004D6CF4;  // 004D6CF0 jmp 0x004D6CF4
    }
    c.eax = 0u;  // 004D6CF2 xor eax, eax
loc_004D6CF4:
    c.ecx = R32(c.eax);  // 004D6CF4 mov ecx, [eax]
    Push(c, 0xE0FB87F5u);  // 004D6CF6 push 0xE0FB87F5
    Push(c, c.ecx);  // 004D6CFB push ecx
    CallAt(c, R32(0x9221A4u), 0x004D6D02);  // 004D6CFC call [0x009221A4]
    c.eax = R32(0x921D6Cu);  // 004D6D02 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004D6D07 add esp, 0x08
    if (c.eax != 0) {  // 004D6D0C jz 0x004D6D13
        c.ecx = c.eax + 0x4u;  // 004D6D0E lea ecx, [eax+0x04]
        goto loc_004D6D15;  // 004D6D11 jmp 0x004D6D15
    }
    c.ecx = 0u;  // 004D6D13 xor ecx, ecx
loc_004D6D15:
    c.edx = R32(c.ecx);  // 004D6D15 mov edx, [ecx]
    Push(c, c.ecx);  // 004D6D17 push ecx
    c.eax = c.esp;  // 004D6D18 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D6D1A mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 004D6D1E mov [eax], edx
    CallAt(c, 0x004CFBE0, 0x004D6D25);  // 004D6D20 call 0x004CFBE0
    c.eax = R32(0x921D6Cu);  // 004D6D25 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x4u;  // 004D6D2A add esp, 0x04
    if (c.eax != 0) {  // 004D6D2F jz 0x004D6D36
        c.ecx = c.eax + 0x4u;  // 004D6D31 lea ecx, [eax+0x04]
        goto loc_004D6D38;  // 004D6D34 jmp 0x004D6D38
    }
    c.ecx = 0u;  // 004D6D36 xor ecx, ecx
loc_004D6D38:
    Push(c, c.ecx);  // 004D6D38 push ecx
    c.ecx = R32(c.ecx);  // 004D6D39 mov ecx, [ecx]
    c.eax = c.esp;  // 004D6D3B mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D6D3D mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 004D6D41 mov [eax], ecx
    CallAt(c, 0x004BFAD0, 0x004D6D48);  // 004D6D43 call 0x004BFAD0
    c.eax = R32(0x921D6Cu);  // 004D6D48 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x4u;  // 004D6D4D add esp, 0x04
    if (c.eax != 0) {  // 004D6D52 jz 0x004D6D59
        c.eax = c.eax + 0x4u;  // 004D6D54 add eax, 0x04
        goto loc_004D6D5B;  // 004D6D57 jmp 0x004D6D5B
    }
    c.eax = 0u;  // 004D6D59 xor eax, eax
loc_004D6D5B:
    c.esi = R32(c.eax);  // 004D6D5B mov esi, [eax]
    Push(c, 0xCu);  // 004D6D5D push 0x0C
    CallAt(c, R32(0x922928u), 0x004D6D65);  // 004D6D5F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D6D65 add esp, 0x04
    if (c.eax != 0) {  // 004D6D6A jz 0x004D6D7E
        W32(c.eax, 0x7F5BA0u);  // 004D6D6C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CFE20u);  // 004D6D72 mov dword ptr [eax+0x04], 0x4CFE20
        W32(c.eax + 0x8u, c.esi);  // 004D6D79 mov [eax+0x08], esi
        goto loc_004D6D80;  // 004D6D7C jmp 0x004D6D80
    }
    c.eax = 0u;  // 004D6D7E xor eax, eax
loc_004D6D80:
    Push(c, 0x0u);  // 004D6D80 push 0x00
    Push(c, c.eax);  // 004D6D82 push eax
    Push(c, c.esi);  // 004D6D83 push esi
    Push(c, 0x0u);  // 004D6D84 push 0x00
    Push(c, 0x0u);  // 004D6D86 push 0x00
    Push(c, 0x0u);  // 004D6D88 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D6D90);  // 004D6D8A call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 004D6D90 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 004D6D94 add esp, 0x18
    c.edi = Pop(c);  // 004D6D97 pop edi
    c.esi = Pop(c);  // 004D6D98 pop esi
    c.ebp = Pop(c);  // 004D6D99 pop ebp
    W32(c.fs_base, c.ecx);  // 004D6D9A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004D6DA1 pop ebx
    c.esp = c.esp + 0x18u;  // 004D6DA2 add esp, 0x18
    return Ret(c);  // 004D6DA5 ret
}

// BroLvl_tunisia_Event6Vehicles (004E75A0): calls the script interface's GScr_GetEntArray ("event6_shreck_spawner"), the script interface's GScr_ForceSpawn, the script interface's GScr_GetEntArray ("event6_driver_spawner"), the script interface's GScr_ForceSpawn, the script interface's GScr_GetEntArray ("event6_tanker_spawner"), the script interface's GScr_ForceSpawn, the script interface's GScr_GetVehicleNode ("targetname", "event6_tank1_start"), the script interface's GScr_GetVehicleNode ("targetname", "event6_carstart"), ScrCall_ScrEnt_SetHealth (3 times), ScrObj_SetString_C1C ("event6") (3 times), ScrObj_SetHandle_D94 (3 times), ScrObj_GetVec3_AF0 ("m1340", "event6_tank1", "v_m13"), ScrIface_Call2FC, ScrObj_SetString_C1C ("event6_inactive"), the script interface's GScr_Vehicle_AttachPath, BroLvl_tunisia_InitEntKeyFD2768EA, ScrField_script_accuracy, ScrCall_ScrEnt_SetHealth, Scr_StartThreadFunctor1 (2 times), Scr_StartThread_ent_ent_ent_PROLOGUE, Scr_StartThreadFunctor1 (3 times), Scr_StartThread_ent_i_PROLOGUE, BroLvl_tunisia_CallSlot9224A0, ScrObj_GetVec3_AF0 ("kubelwagen", "event6_car", "v_kubelwagen_desert"), ScrIface_Call2FC, BroLvl_tunisia_ThreadOnDefault70C2E5BB, the script interface's GScr_Vehicle_AttachPath, BroLvl_tunisia_InitEntKeyFD2768EA, ScrCall_ScrEnt_SetHealth, ScrCall_ScrEnt_SetScriptNoteworthy ("event6_crashtestdummy"), Scr_StartThread_ent_ent_PROLOGUE, BroLvl_tunisia_WaitTill_4BED20 ("targetname", "event6_cover02"), ScrCall_ScrEnt_SetHealth; threads of BroScr_VehicleInit_PanzerIV_2, BroLvl_tunisia_Event6TankDriver, BroLvl_tunisia_Event6Extras, BroLvl_tunisia_Event6Vierling; in an SEH frame, its script strings released
void BroLvl_tunisia_Event6Vehicles(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004E75A0 push 0xFFFFFFFF
    Push(c, 0x345C02u);  // 004E75A2 push 0x345C02
    c.eax = R32(c.fs_base);  // 004E75A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004E75AD push eax
    W32(c.fs_base, c.esp);  // 004E75AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 004E75B5 sub esp, 0x3C
    Push(c, c.ebx);  // 004E75B8 push ebx
    Push(c, c.ebp);  // 004E75B9 push ebp
    Push(c, c.esi);  // 004E75BA push esi
    Push(c, c.edi);  // 004E75BB push edi
    Push(c, 0x7FF7A8u);  // 004E75BC push 0x7FF7A8
    c.ecx = c.esp + 0x1Cu;  // 004E75C1 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004E75CA);  // 004E75C5 call 0x0011EB50
    c.ebx = 0u;  // 004E75CA xor ebx, ebx
    Push(c, c.ebx);  // 004E75CC push ebx
    Push(c, c.ebx);  // 004E75CD push ebx
    Push(c, c.ebx);  // 004E75CE push ebx
    c.eax = c.esp + 0x24u;  // 004E75CF lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004E75D3 push 0xD786B4C
    Push(c, c.eax);  // 004E75D8 push eax
    W32(c.esp + 0x68u, c.ebx);  // 004E75D9 mov [esp+0x68], ebx
    CallAt(c, R32(0x9221C4u), 0x004E75E3);  // 004E75DD call [0x009221C4]
    Push(c, c.ebx);  // 004E75E3 push ebx
    Push(c, c.eax);  // 004E75E4 push eax
    CallAt(c, R32(0x922520u), 0x004E75EB);  // 004E75E5 call [0x00922520]
    c.ebp = c.eax;  // 004E75EB mov ebp, eax
    c.edi = c.edi | 0xFFFFFFFFu;  // 004E75ED or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x1Cu;  // 004E75F0 add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 004E75F3 lea ecx, [esp+0x18]
    W32(c.esp + 0x20u, c.ebp);  // 004E75F7 mov [esp+0x20], ebp
    W32(c.esp + 0x54u, c.edi);  // 004E75FB mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x004E7604);  // 004E75FF call 0x0011D640
    Push(c, 0x7FF790u);  // 004E7604 push 0x7FF790
    c.ecx = c.esp + 0x1Cu;  // 004E7609 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004E7612);  // 004E760D call 0x0011EB50
    Push(c, c.ebx);  // 004E7612 push ebx
    Push(c, c.ebx);  // 004E7613 push ebx
    Push(c, c.ebx);  // 004E7614 push ebx
    c.ecx = c.esp + 0x24u;  // 004E7615 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004E7619 push 0xD786B4C
    Push(c, c.ecx);  // 004E761E push ecx
    W32(c.esp + 0x68u, 0x1u);  // 004E761F mov dword ptr [esp+0x68], 0x01
    CallAt(c, R32(0x9221C4u), 0x004E762D);  // 004E7627 call [0x009221C4]
    Push(c, c.ebx);  // 004E762D push ebx
    Push(c, c.eax);  // 004E762E push eax
    CallAt(c, R32(0x922520u), 0x004E7635);  // 004E762F call [0x00922520]
    c.esi = c.eax;  // 004E7635 mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 004E7637 add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 004E763A lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.esi);  // 004E763E mov [esp+0x14], esi
    W32(c.esp + 0x54u, c.edi);  // 004E7642 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x004E764B);  // 004E7646 call 0x0011D640
    Push(c, 0x7FF778u);  // 004E764B push 0x7FF778
    c.ecx = c.esp + 0x2Cu;  // 004E7650 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x004E7659);  // 004E7654 call 0x0011EB50
    Push(c, c.ebx);  // 004E7659 push ebx
    Push(c, c.ebx);  // 004E765A push ebx
    Push(c, c.ebx);  // 004E765B push ebx
    c.edx = c.esp + 0x34u;  // 004E765C lea edx, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 004E7660 push 0xD786B4C
    Push(c, c.edx);  // 004E7665 push edx
    W32(c.esp + 0x68u, 0x2u);  // 004E7666 mov dword ptr [esp+0x68], 0x02
    CallAt(c, R32(0x9221C4u), 0x004E7674);  // 004E766E call [0x009221C4]
    Push(c, c.ebx);  // 004E7674 push ebx
    Push(c, c.eax);  // 004E7675 push eax
    CallAt(c, R32(0x922520u), 0x004E767C);  // 004E7676 call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 004E767C add esp, 0x1C
    c.ecx = c.esp + 0x28u;  // 004E767F lea ecx, [esp+0x28]
    W32(c.esp + 0x18u, c.eax);  // 004E7683 mov [esp+0x18], eax
    W32(c.esp + 0x54u, c.edi);  // 004E7687 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x004E7690);  // 004E768B call 0x0011D640
    Push(c, c.ebp);  // 004E7690 push ebp
    CallAt(c, R32(0x922214u), 0x004E7697);  // 004E7691 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004E7697 add esp, 0x04
    if (c.eax == 0) goto loc_004E7CD2;  // 004E769C jz 0x004E7CD2
    Push(c, c.esi);  // 004E76A2 push esi
    CallAt(c, R32(0x922214u), 0x004E76A9);  // 004E76A3 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004E76A9 add esp, 0x04
    if (c.eax == 0) goto loc_004E7CD2;  // 004E76AE jz 0x004E7CD2
    c.eax = R32(c.esp + 0x18u);  // 004E76B4 mov eax, [esp+0x18]
    Push(c, c.eax);  // 004E76B8 push eax
    CallAt(c, R32(0x922214u), 0x004E76BF);  // 004E76B9 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004E76BF add esp, 0x04
    if (c.eax == 0) goto loc_004E7CD2;  // 004E76C4 jz 0x004E7CD2
    Push(c, 0x82DDA8u);  // 004E76CA push 0x82DDA8
    c.ecx = c.esp + 0x30u;  // 004E76CF lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x004E76D8);  // 004E76D3 call 0x0011EB50
    Push(c, 0x7FF764u);  // 004E76D8 push 0x7FF764
    c.ecx = c.esp + 0x2Cu;  // 004E76DD lea ecx, [esp+0x2C]
    W32(c.esp + 0x58u, 0x3u);  // 004E76E1 mov dword ptr [esp+0x58], 0x03
    CallAt(c, 0x0011EB50, 0x004E76EE);  // 004E76E9 call 0x0011EB50
    Push(c, c.ebx);  // 004E76EE push ebx
    Push(c, c.ebx);  // 004E76EF push ebx
    c.ecx = c.esp + 0x34u;  // 004E76F0 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004E76F4 push ecx
    c.edx = c.esp + 0x34u;  // 004E76F5 lea edx, [esp+0x34]
    Push(c, c.edx);  // 004E76F9 push edx
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 004E76FA mov byte ptr [esp+0x64], 0x04
    CallAt(c, R32(0x9221D0u), 0x004E7705);  // 004E76FF call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004E7705 add esp, 0x10
    c.ecx = c.esp + 0x28u;  // 004E7708 lea ecx, [esp+0x28]
    W32(c.esp + 0x1Cu, c.eax);  // 004E770C mov [esp+0x1C], eax
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 004E7710 mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011D640, 0x004E771A);  // 004E7715 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 004E771A lea ecx, [esp+0x2C]
    W32(c.esp + 0x54u, c.edi);  // 004E771E mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x004E7727);  // 004E7722 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004E7727 push 0x82DDA8
    c.ecx = c.esp + 0x2Cu;  // 004E772C lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x004E7735);  // 004E7730 call 0x0011EB50
    Push(c, 0x7FF754u);  // 004E7735 push 0x7FF754
    c.ecx = c.esp + 0x30u;  // 004E773A lea ecx, [esp+0x30]
    W32(c.esp + 0x58u, 0x5u);  // 004E773E mov dword ptr [esp+0x58], 0x05
    CallAt(c, 0x0011EB50, 0x004E774B);  // 004E7746 call 0x0011EB50
    Push(c, c.ebx);  // 004E774B push ebx
    Push(c, c.ebx);  // 004E774C push ebx
    c.eax = c.esp + 0x30u;  // 004E774D lea eax, [esp+0x30]
    Push(c, c.eax);  // 004E7751 push eax
    c.ecx = c.esp + 0x38u;  // 004E7752 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004E7756 push ecx
    W8(c.esp + 0x64u, uint8_t(0x6u));  // 004E7757 mov byte ptr [esp+0x64], 0x06
    CallAt(c, R32(0x9221D0u), 0x004E7762);  // 004E775C call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004E7762 add esp, 0x10
    c.ecx = c.esp + 0x2Cu;  // 004E7765 lea ecx, [esp+0x2C]
    W32(c.esp + 0x24u, c.eax);  // 004E7769 mov [esp+0x24], eax
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 004E776D mov byte ptr [esp+0x54], 0x05
    CallAt(c, 0x0011D640, 0x004E7777);  // 004E7772 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 004E7777 lea ecx, [esp+0x28]
    W32(c.esp + 0x54u, c.edi);  // 004E777B mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x004E7784);  // 004E777F call 0x0011D640
    if (R32(c.esp + 0x1Cu) == c.edi) goto loc_004E7CD2;  // 004E7788 jz 0x004E7CD2
    if (R32(c.esp + 0x24u) == c.edi) goto loc_004E7CD2;  // 004E7792 jz 0x004E7CD2
    c.edx = c.esp + 0x30u;  // 004E7798 lea edx, [esp+0x30]
    c.esi = 0xF4240u;  // 004E779C mov esi, 0xF4240
    Push(c, c.edx);  // 004E77A1 push edx
    c.ecx = c.esp + 0x24u;  // 004E77A2 lea ecx, [esp+0x24]
    W32(c.esp + 0x34u, c.esi);  // 004E77A6 mov [esp+0x34], esi
    CallAt(c, 0x00119F80, 0x004E77AF);  // 004E77AA call 0x00119F80
    c.eax = c.esp + 0x30u;  // 004E77AF lea eax, [esp+0x30]
    Push(c, c.eax);  // 004E77B3 push eax
    c.ecx = c.esp + 0x18u;  // 004E77B4 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.esi);  // 004E77B8 mov [esp+0x34], esi
    CallAt(c, 0x00119F80, 0x004E77C1);  // 004E77BC call 0x00119F80
    c.ecx = c.esp + 0x30u;  // 004E77C1 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 004E77C5 push ecx
    c.ecx = c.esp + 0x1Cu;  // 004E77C6 lea ecx, [esp+0x1C]
    W32(c.esp + 0x34u, c.esi);  // 004E77CA mov [esp+0x34], esi
    CallAt(c, 0x00119F80, 0x004E77D3);  // 004E77CE call 0x00119F80
    Push(c, 0x7FCF40u);  // 004E77D3 push 0x7FCF40
    c.ecx = c.esp + 0x30u;  // 004E77D8 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x004E77E1);  // 004E77DC call 0x0011EB50
    c.edx = c.esp + 0x2Cu;  // 004E77E1 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004E77E5 push edx
    c.ecx = c.esp + 0x24u;  // 004E77E6 lea ecx, [esp+0x24]
    W32(c.esp + 0x58u, 0x7u);  // 004E77EA mov dword ptr [esp+0x58], 0x07
    CallAt(c, 0x0011B2A0, 0x004E77F7);  // 004E77F2 call 0x0011B2A0
    c.ecx = c.esp + 0x2Cu;  // 004E77F7 lea ecx, [esp+0x2C]
    W32(c.esp + 0x54u, c.edi);  // 004E77FB mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x004E7804);  // 004E77FF call 0x0011D640
    Push(c, 0x7FCF40u);  // 004E7804 push 0x7FCF40
    c.ecx = c.esp + 0x30u;  // 004E7809 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x004E7812);  // 004E780D call 0x0011EB50
    c.eax = c.esp + 0x2Cu;  // 004E7812 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004E7816 push eax
    c.ecx = c.esp + 0x18u;  // 004E7817 lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, 0x8u);  // 004E781B mov dword ptr [esp+0x58], 0x08
    CallAt(c, 0x0011B2A0, 0x004E7828);  // 004E7823 call 0x0011B2A0
    c.ecx = c.esp + 0x2Cu;  // 004E7828 lea ecx, [esp+0x2C]
    W32(c.esp + 0x54u, c.edi);  // 004E782C mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x004E7835);  // 004E7830 call 0x0011D640
    Push(c, 0x7FCF40u);  // 004E7835 push 0x7FCF40
    c.ecx = c.esp + 0x30u;  // 004E783A lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x004E7843);  // 004E783E call 0x0011EB50
    c.ecx = c.esp + 0x2Cu;  // 004E7843 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004E7847 push ecx
    c.ecx = c.esp + 0x1Cu;  // 004E7848 lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, 0x9u);  // 004E784C mov dword ptr [esp+0x58], 0x09
    CallAt(c, 0x0011B2A0, 0x004E7859);  // 004E7854 call 0x0011B2A0
    c.ecx = c.esp + 0x2Cu;  // 004E7859 lea ecx, [esp+0x2C]
    W32(c.esp + 0x54u, c.edi);  // 004E785D mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x004E7866);  // 004E7861 call 0x0011D640
    c.edx = c.esp + 0x30u;  // 004E7866 lea edx, [esp+0x30]
    Push(c, c.edx);  // 004E786A push edx
    c.ecx = c.esp + 0x24u;  // 004E786B lea ecx, [esp+0x24]
    W32(c.esp + 0x34u, c.ebx);  // 004E786F mov [esp+0x34], ebx
    CallAt(c, 0x0011B810, 0x004E7878);  // 004E7873 call 0x0011B810
    c.eax = c.esp + 0x30u;  // 004E7878 lea eax, [esp+0x30]
    Push(c, c.eax);  // 004E787C push eax
    c.ecx = c.esp + 0x18u;  // 004E787D lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 004E7881 mov [esp+0x34], ebx
    CallAt(c, 0x0011B810, 0x004E788A);  // 004E7885 call 0x0011B810
    c.ecx = c.esp + 0x30u;  // 004E788A lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 004E788E push ecx
    c.ecx = c.esp + 0x1Cu;  // 004E788F lea ecx, [esp+0x1C]
    W32(c.esp + 0x34u, c.ebx);  // 004E7893 mov [esp+0x34], ebx
    CallAt(c, 0x0011B810, 0x004E789C);  // 004E7897 call 0x0011B810
    Push(c, 0x7FECD8u);  // 004E789C push 0x7FECD8
    c.ecx = c.esp + 0x34u;  // 004E78A1 lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x004E78AA);  // 004E78A5 call 0x0011EB50
    Push(c, 0x7FF744u);  // 004E78AA push 0x7FF744
    c.ecx = c.esp + 0x2Cu;  // 004E78AF lea ecx, [esp+0x2C]
    W32(c.esp + 0x58u, 0xAu);  // 004E78B3 mov dword ptr [esp+0x58], 0x0A
    CallAt(c, 0x0011EB50, 0x004E78C0);  // 004E78BB call 0x0011EB50
    Push(c, 0x7FECC0u);  // 004E78C0 push 0x7FECC0
    c.ecx = c.esp + 0x30u;  // 004E78C5 lea ecx, [esp+0x30]
    W8(c.esp + 0x58u, uint8_t(0xBu));  // 004E78C9 mov byte ptr [esp+0x58], 0x0B
    CallAt(c, 0x0011EB50, 0x004E78D3);  // 004E78CE call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 004E78D3 xorps xmm0, xmm0
    Push(c, c.ebx);  // 004E78D6 push ebx
    c.edx = c.esp + 0x38u;  // 004E78D7 lea edx, [esp+0x38]
    Push(c, c.edx);  // 004E78DB push edx
    c.eax = c.esp + 0x48u;  // 004E78DC lea eax, [esp+0x48]
    Push(c, c.eax);  // 004E78E0 push eax
    c.ecx = c.esp + 0x28u;  // 004E78E1 lea ecx, [esp+0x28]
    W8(c.esp + 0x60u, uint8_t(0xCu));  // 004E78E5 mov byte ptr [esp+0x60], 0x0C
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004E78EA movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004E78F0 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004E78F6 movss [esp+0x48], xmm0
    CallAt(c, 0x00119C50, 0x004E7901);  // 004E78FC call 0x00119C50
    Push(c, c.eax);  // 004E7901 push eax
    c.ecx = c.esp + 0x3Cu;  // 004E7902 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 004E7906 push ecx
    c.edx = c.esp + 0x38u;  // 004E7907 lea edx, [esp+0x38]
    Push(c, c.edx);  // 004E790B push edx
    c.eax = c.esp + 0x40u;  // 004E790C lea eax, [esp+0x40]
    Push(c, c.eax);  // 004E7910 push eax
    c.ecx = c.esp + 0x38u;  // 004E7911 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004E7915 push ecx
    CallAt(c, 0x0011A360, 0x004E791B);  // 004E7916 call 0x0011A360
    c.esp = c.esp + 0x1Cu;  // 004E791B add esp, 0x1C
    c.ecx = c.esp + 0x2Cu;  // 004E791E lea ecx, [esp+0x2C]
    W8(c.esp + 0x54u, uint8_t(0xBu));  // 004E7922 mov byte ptr [esp+0x54], 0x0B
    CallAt(c, 0x0011D640, 0x004E792C);  // 004E7927 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 004E792C lea ecx, [esp+0x28]
    W8(c.esp + 0x54u, uint8_t(0xAu));  // 004E7930 mov byte ptr [esp+0x54], 0x0A
    CallAt(c, 0x0011D640, 0x004E793A);  // 004E7935 call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 004E793A lea ecx, [esp+0x30]
    W32(c.esp + 0x54u, c.edi);  // 004E793E mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x004E7947);  // 004E7942 call 0x0011D640
    Push(c, 0x7FF734u);  // 004E7947 push 0x7FF734
    c.ecx = c.esp + 0x34u;  // 004E794C lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x004E7955);  // 004E7950 call 0x0011EB50
    c.edx = c.esp + 0x30u;  // 004E7955 lea edx, [esp+0x30]
    Push(c, c.edx);  // 004E7959 push edx
    c.ecx = c.esp + 0x24u;  // 004E795A lea ecx, [esp+0x24]
    W32(c.esp + 0x58u, 0xDu);  // 004E795E mov dword ptr [esp+0x58], 0x0D
    CallAt(c, 0x0011B2A0, 0x004E796B);  // 004E7966 call 0x0011B2A0
    c.ecx = c.esp + 0x30u;  // 004E796B lea ecx, [esp+0x30]
    W32(c.esp + 0x54u, c.edi);  // 004E796F mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x004E7978);  // 004E7973 call 0x0011D640
    c.esi = R32(c.esp + 0x20u);  // 004E7978 mov esi, [esp+0x20]
    c.eax = c.esp + 0x1Cu;  // 004E797C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004E7980 push eax
    Push(c, c.esi);  // 004E7981 push esi
    CallAt(c, R32(0x92287Cu), 0x004E7988);  // 004E7982 call [0x0092287C]
    c.esp = c.esp + 0x4u;  // 004E7988 add esp, 0x04
    c.eax = c.esp;  // 004E798B mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004E798D mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 004E7991 mov [eax], esi
    CallAt(c, 0x004BAD00, 0x004E7998);  // 004E7993 call 0x004BAD00
    c.ecx = R32(c.esp + 0x20u);  // 004E7998 mov ecx, [esp+0x20]
    W32(c.eax, c.ecx);  // 004E799C mov [eax], ecx
    c.eax = c.esp;  // 004E799E mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004E79A0 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 004E79A4 mov [eax], esi
    CallAt(c, 0x00192770, 0x004E79AB);  // 004E79A6 call 0x00192770
    LoadSS(c, 0, R32(0x83ECE8u));  // 004E79AB movss xmm0, dword ptr [0x0083ECE8]
    c.esp = c.esp + 0x4u;  // 004E79B3 add esp, 0x04
    c.edx = c.esp + 0x30u;  // 004E79B6 lea edx, [esp+0x30]
    Push(c, c.edx);  // 004E79BA push edx
    c.ecx = c.esp + 0x24u;  // 004E79BB lea ecx, [esp+0x24]
    W32(c.eax, c.xmm[0].u[0]);  // 004E79BF movss [eax], xmm0
    W32(c.esp + 0x34u, 0x3E8u);  // 004E79C3 mov dword ptr [esp+0x34], 0x3E8
    CallAt(c, 0x00119F80, 0x004E79D0);  // 004E79CB call 0x00119F80
    Push(c, c.ecx);  // 004E79D0 push ecx
    c.eax = c.esp;  // 004E79D1 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004E79D3 mov [esp+0x34], esp
    Push(c, 0x166B70u);  // 004E79D7 push 0x166B70
    Push(c, c.ebx);  // 004E79DC push ebx
    Push(c, c.ebx);  // 004E79DD push ebx
    Push(c, c.ebx);  // 004E79DE push ebx
    Push(c, c.ebx);  // 004E79DF push ebx
    W32(c.eax, c.esi);  // 004E79E0 mov [eax], esi
    CallAt(c, 0x0011A910, 0x004E79E7);  // 004E79E2 call 0x0011A910
    c.eax = R32(0x921D6Cu);  // 004E79E7 mov eax, [0x00921D6C]
    W32(c.eax + 0x8C0u, c.ebx);  // 004E79EC mov [eax+0x8C0], ebx
    c.esp = c.esp + 0x14u;  // 004E79F2 add esp, 0x14
    c.eax = c.esp;  // 004E79F5 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004E79F7 mov [esp+0x34], esp
    Push(c, 0x4C38C0u);  // 004E79FB push 0x4C38C0
    Push(c, c.ebx);  // 004E7A00 push ebx
    Push(c, c.ebx);  // 004E7A01 push ebx
    Push(c, c.ebx);  // 004E7A02 push ebx
    Push(c, c.ebx);  // 004E7A03 push ebx
    W32(c.eax, c.ebp);  // 004E7A04 mov [eax], ebp
    CallAt(c, 0x0011A910, 0x004E7A0B);  // 004E7A06 call 0x0011A910
    c.eax = R32(0x921D6Cu);  // 004E7A0B mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004E7A10 add esp, 0x18
    if (c.eax != c.ebx) {  // 004E7A15 jz 0x004E7A1C
        c.ecx = c.eax + 0x4u;  // 004E7A17 lea ecx, [eax+0x04]
        goto loc_004E7A1E;  // 004E7A1A jmp 0x004E7A1E
    }
    c.ecx = 0u;  // 004E7A1C xor ecx, ecx
loc_004E7A1E:
    c.edx = c.esp + 0x20u;  // 004E7A1E lea edx, [esp+0x20]
    Push(c, c.edx);  // 004E7A22 push edx
    c.eax = c.esp + 0x1Cu;  // 004E7A23 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004E7A27 push eax
    Push(c, c.ecx);  // 004E7A28 push ecx
    c.ecx = R32(c.ecx);  // 004E7A29 mov ecx, [ecx]
    c.eax = c.esp;  // 004E7A2B mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004E7A2D mov [esp+0x3C], esp
    Push(c, 0x4D4540u);  // 004E7A31 push 0x4D4540
    Push(c, c.ebx);  // 004E7A36 push ebx
    Push(c, c.ebx);  // 004E7A37 push ebx
    Push(c, c.ebx);  // 004E7A38 push ebx
    Push(c, c.ebx);  // 004E7A39 push ebx
    W32(c.eax, c.ecx);  // 004E7A3A mov [eax], ecx
    CallAt(c, 0x0045A620, 0x004E7A41);  // 004E7A3C call 0x0045A620
    c.esp = c.esp + 0x1Cu;  // 004E7A41 add esp, 0x1C
    c.eax = c.esp;  // 004E7A44 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004E7A46 mov [esp+0x34], esp
    Push(c, 0x4D20D0u);  // 004E7A4A push 0x4D20D0
    Push(c, c.ebx);  // 004E7A4F push ebx
    Push(c, c.ebx);  // 004E7A50 push ebx
    Push(c, c.ebx);  // 004E7A51 push ebx
    Push(c, c.ebx);  // 004E7A52 push ebx
    W32(c.eax, c.esi);  // 004E7A53 mov [eax], esi
    CallAt(c, 0x0011A910, 0x004E7A5A);  // 004E7A55 call 0x0011A910
    c.eax = R32(0x921D6Cu);  // 004E7A5A mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004E7A5F add esp, 0x18
    if (c.eax != c.ebx) {  // 004E7A64 jz 0x004E7A6B
        c.ecx = c.eax + 0x4u;  // 004E7A66 lea ecx, [eax+0x04]
        goto loc_004E7A6D;  // 004E7A69 jmp 0x004E7A6D
    }
    c.ecx = 0u;  // 004E7A6B xor ecx, ecx
loc_004E7A6D:
    c.edx = R32(c.ecx);  // 004E7A6D mov edx, [ecx]
    Push(c, c.ecx);  // 004E7A6F push ecx
    c.eax = c.esp;  // 004E7A70 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004E7A72 mov [esp+0x34], esp
    Push(c, 0x4C3270u);  // 004E7A76 push 0x4C3270
    Push(c, c.ebx);  // 004E7A7B push ebx
    Push(c, c.ebx);  // 004E7A7C push ebx
    Push(c, c.ebx);  // 004E7A7D push ebx
    Push(c, c.ebx);  // 004E7A7E push ebx
    W32(c.eax, c.edx);  // 004E7A7F mov [eax], edx
    CallAt(c, 0x0011A910, 0x004E7A86);  // 004E7A81 call 0x0011A910
    c.eax = R32(0x921D6Cu);  // 004E7A86 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004E7A8B add esp, 0x18
    if (c.eax != c.ebx) {  // 004E7A90 jz 0x004E7A97
        c.ecx = c.eax + 0x4u;  // 004E7A92 lea ecx, [eax+0x04]
        goto loc_004E7A99;  // 004E7A95 jmp 0x004E7A99
    }
    c.ecx = 0u;  // 004E7A97 xor ecx, ecx
loc_004E7A99:
    Push(c, c.ecx);  // 004E7A99 push ecx
    c.ecx = R32(c.ecx);  // 004E7A9A mov ecx, [ecx]
    c.eax = c.esp;  // 004E7A9C mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004E7A9E mov [esp+0x34], esp
    Push(c, 0x4BE1A0u);  // 004E7AA2 push 0x4BE1A0
    Push(c, c.ebx);  // 004E7AA7 push ebx
    Push(c, c.ebx);  // 004E7AA8 push ebx
    Push(c, c.ebx);  // 004E7AA9 push ebx
    Push(c, c.ebx);  // 004E7AAA push ebx
    W32(c.eax, c.ecx);  // 004E7AAB mov [eax], ecx
    CallAt(c, 0x0011A910, 0x004E7AB2);  // 004E7AAD call 0x0011A910
    c.eax = R32(0x921D6Cu);  // 004E7AB2 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004E7AB7 add esp, 0x18
    if (c.eax != c.ebx) {  // 004E7ABC jz 0x004E7AC3
        c.ecx = c.eax + 0x4u;  // 004E7ABE lea ecx, [eax+0x04]
        goto loc_004E7AC5;  // 004E7AC1 jmp 0x004E7AC5
    }
    c.ecx = 0u;  // 004E7AC3 xor ecx, ecx
loc_004E7AC5:
    c.edx = c.esp + 0x30u;  // 004E7AC5 lea edx, [esp+0x30]
    Push(c, c.edx);  // 004E7AC9 push edx
    Push(c, c.ecx);  // 004E7ACA push ecx
    c.ecx = R32(c.ecx);  // 004E7ACB mov ecx, [ecx]
    c.eax = c.esp;  // 004E7ACD mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004E7ACF mov [esp+0x34], esp
    Push(c, 0x4B8C70u);  // 004E7AD3 push 0x4B8C70
    Push(c, c.ebx);  // 004E7AD8 push ebx
    Push(c, c.ebx);  // 004E7AD9 push ebx
    Push(c, c.ebx);  // 004E7ADA push ebx
    Push(c, c.ebx);  // 004E7ADB push ebx
    W32(c.esp + 0x4Cu, 0x2328u);  // 004E7ADC mov dword ptr [esp+0x4C], 0x2328
    W32(c.eax, c.ecx);  // 004E7AE4 mov [eax], ecx
    CallAt(c, 0x0045A680, 0x004E7AEB);  // 004E7AE6 call 0x0045A680
    c.edx = c.esp + 0x2Fu;  // 004E7AEB lea edx, [esp+0x2F]
    Push(c, c.edx);  // 004E7AEF push edx
    CallAt(c, 0x004B7190, 0x004E7AF5);  // 004E7AF0 call 0x004B7190
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004E7AF5 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x20u;  // 004E7AF7 add esp, 0x20
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) {  // 004E7AFC jz 0x004E7C6C
        Push(c, 0x7FF728u);  // 004E7B02 push 0x7FF728
        c.ecx = c.esp + 0x2Cu;  // 004E7B07 lea ecx, [esp+0x2C]
        CallAt(c, 0x0011EB50, 0x004E7B10);  // 004E7B0B call 0x0011EB50
        Push(c, 0x7FF71Cu);  // 004E7B10 push 0x7FF71C
        c.ecx = c.esp + 0x30u;  // 004E7B15 lea ecx, [esp+0x30]
        W32(c.esp + 0x58u, 0xEu);  // 004E7B19 mov dword ptr [esp+0x58], 0x0E
        CallAt(c, 0x0011EB50, 0x004E7B26);  // 004E7B21 call 0x0011EB50
        Push(c, 0x7FF708u);  // 004E7B26 push 0x7FF708
        c.ecx = c.esp + 0x34u;  // 004E7B2B lea ecx, [esp+0x34]
        W8(c.esp + 0x58u, uint8_t(0xFu));  // 004E7B2F mov byte ptr [esp+0x58], 0x0F
        CallAt(c, 0x0011EB50, 0x004E7B39);  // 004E7B34 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 004E7B39 xorps xmm0, xmm0
        c.eax = R32(0x921D6Cu);  // 004E7B3C mov eax, [0x00921D6C]
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004E7B41 movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004E7B47 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004E7B4D movss [esp+0x3C], xmm0
        c.ecx = R32(c.eax + 0x8B8u);  // 004E7B53 mov ecx, [eax+0x8B8]
        Push(c, c.ecx);  // 004E7B59 push ecx
        c.edx = c.esp + 0x38u;  // 004E7B5A lea edx, [esp+0x38]
        Push(c, c.edx);  // 004E7B5E push edx
        c.eax = c.esp + 0x48u;  // 004E7B5F lea eax, [esp+0x48]
        Push(c, c.eax);  // 004E7B63 push eax
        c.ecx = c.esp + 0x30u;  // 004E7B64 lea ecx, [esp+0x30]
        W8(c.esp + 0x60u, uint8_t(0x10u));  // 004E7B68 mov byte ptr [esp+0x60], 0x10
        CallAt(c, 0x00119C50, 0x004E7B72);  // 004E7B6D call 0x00119C50
        Push(c, c.eax);  // 004E7B72 push eax
        c.ecx = c.esp + 0x34u;  // 004E7B73 lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 004E7B77 push ecx
        c.edx = c.esp + 0x3Cu;  // 004E7B78 lea edx, [esp+0x3C]
        Push(c, c.edx);  // 004E7B7C push edx
        c.eax = c.esp + 0x44u;  // 004E7B7D lea eax, [esp+0x44]
        Push(c, c.eax);  // 004E7B81 push eax
        c.ecx = c.esp + 0x38u;  // 004E7B82 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 004E7B86 push ecx
        CallAt(c, 0x0011A360, 0x004E7B8C);  // 004E7B87 call 0x0011A360
        c.esp = c.esp + 0x1Cu;  // 004E7B8C add esp, 0x1C
        c.ecx = c.esp + 0x30u;  // 004E7B8F lea ecx, [esp+0x30]
        W8(c.esp + 0x54u, uint8_t(0xFu));  // 004E7B93 mov byte ptr [esp+0x54], 0x0F
        CallAt(c, 0x0011D640, 0x004E7B9D);  // 004E7B98 call 0x0011D640
        c.ecx = c.esp + 0x2Cu;  // 004E7B9D lea ecx, [esp+0x2C]
        W8(c.esp + 0x54u, uint8_t(0xEu));  // 004E7BA1 mov byte ptr [esp+0x54], 0x0E
        CallAt(c, 0x0011D640, 0x004E7BAB);  // 004E7BA6 call 0x0011D640
        c.ecx = c.esp + 0x28u;  // 004E7BAB lea ecx, [esp+0x28]
        W32(c.esp + 0x54u, c.edi);  // 004E7BAF mov [esp+0x54], edi
        CallAt(c, 0x0011D640, 0x004E7BB8);  // 004E7BB3 call 0x0011D640
        c.esi = R32(c.esp + 0x20u);  // 004E7BB8 mov esi, [esp+0x20]
        Push(c, c.ecx);  // 004E7BBC push ecx
        c.eax = c.esp;  // 004E7BBD mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 004E7BBF mov [esp+0x34], esp
        W32(c.eax, c.esi);  // 004E7BC3 mov [eax], esi
        CallAt(c, 0x004C9490, 0x004E7BCA);  // 004E7BC5 call 0x004C9490
        c.edx = c.esp + 0x28u;  // 004E7BCA lea edx, [esp+0x28]
        Push(c, c.edx);  // 004E7BCE push edx
        Push(c, c.esi);  // 004E7BCF push esi
        CallAt(c, R32(0x92287Cu), 0x004E7BD6);  // 004E7BD0 call [0x0092287C]
        c.esp = c.esp + 0x8u;  // 004E7BD6 add esp, 0x08
        c.eax = c.esp;  // 004E7BD9 mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 004E7BDB mov [esp+0x34], esp
        W32(c.eax, c.esi);  // 004E7BDF mov [eax], esi
        CallAt(c, 0x004BAD00, 0x004E7BE6);  // 004E7BE1 call 0x004BAD00
        c.ecx = R32(c.esp + 0x28u);  // 004E7BE6 mov ecx, [esp+0x28]
        c.esp = c.esp + 0x4u;  // 004E7BEA add esp, 0x04
        c.edx = c.esp + 0x30u;  // 004E7BED lea edx, [esp+0x30]
        W32(c.eax, c.ecx);  // 004E7BF1 mov [eax], ecx
        Push(c, c.edx);  // 004E7BF3 push edx
        c.ecx = c.esp + 0x24u;  // 004E7BF4 lea ecx, [esp+0x24]
        W32(c.esp + 0x34u, 0x1F4u);  // 004E7BF8 mov dword ptr [esp+0x34], 0x1F4
        CallAt(c, 0x00119F80, 0x004E7C05);  // 004E7C00 call 0x00119F80
        Push(c, 0x7FF6F0u);  // 004E7C05 push 0x7FF6F0
        c.ecx = c.esp + 0x34u;  // 004E7C0A lea ecx, [esp+0x34]
        CallAt(c, 0x0011EB50, 0x004E7C13);  // 004E7C0E call 0x0011EB50
        c.eax = c.esp + 0x30u;  // 004E7C13 lea eax, [esp+0x30]
        Push(c, c.eax);  // 004E7C17 push eax
        c.ecx = c.esp + 0x24u;  // 004E7C18 lea ecx, [esp+0x24]
        W32(c.esp + 0x58u, 0x11u);  // 004E7C1C mov dword ptr [esp+0x58], 0x11
        CallAt(c, 0x0011A0A0, 0x004E7C29);  // 004E7C24 call 0x0011A0A0
        W32(c.esp + 0x54u, c.edi);  // 004E7C29 mov [esp+0x54], edi
        c.ecx = c.esp + 0x30u;  // 004E7C2D lea ecx, [esp+0x30]
        CallAt(c, 0x0011D640, 0x004E7C36);  // 004E7C31 call 0x0011D640
        c.edx = R32(c.esp + 0x14u);  // 004E7C36 mov edx, [esp+0x14]
        c.ecx = c.esp + 0x20u;  // 004E7C3A lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 004E7C3E push ecx
        Push(c, c.ecx);  // 004E7C3F push ecx
        c.eax = c.esp;  // 004E7C40 mov eax, esp
        W32(c.esp + 0x38u, c.esp);  // 004E7C42 mov [esp+0x38], esp
        Push(c, 0x4E6D40u);  // 004E7C46 push 0x4E6D40
        Push(c, c.ebx);  // 004E7C4B push ebx
        Push(c, c.ebx);  // 004E7C4C push ebx
        Push(c, c.ebx);  // 004E7C4D push ebx
        Push(c, c.ebx);  // 004E7C4E push ebx
        W32(c.eax, c.edx);  // 004E7C4F mov [eax], edx
        CallAt(c, 0x0045A6D0, 0x004E7C56);  // 004E7C51 call 0x0045A6D0
        c.esp = c.esp + 0x1Cu;  // 004E7C56 add esp, 0x1C
        c.ecx = R32(c.esp + 0x4Cu);  // 004E7C59 mov ecx, [esp+0x4C]
        W32(c.fs_base, c.ecx);  // 004E7C5D mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 004E7C64 pop edi
        c.esi = Pop(c);  // 004E7C65 pop esi
        c.ebp = Pop(c);  // 004E7C66 pop ebp
        c.ebx = Pop(c);  // 004E7C67 pop ebx
        c.esp = c.esp + 0x48u;  // 004E7C68 add esp, 0x48
        return Ret(c);  // 004E7C6B ret
    }
    Push(c, c.ecx);  // 004E7C6C push ecx
    W32(c.esp + 0x34u, c.esp);  // 004E7C6D mov [esp+0x34], esp
    c.eax = c.esp;  // 004E7C71 mov eax, esp
    Push(c, c.ecx);  // 004E7C73 push ecx
    c.ecx = c.esp;  // 004E7C74 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 004E7C76 mov [esp+0x38], esp
    Push(c, 0x82DDA8u);  // 004E7C7A push 0x82DDA8
    W32(c.eax, 0xAu);  // 004E7C7F mov dword ptr [eax], 0x0A
    CallAt(c, 0x0011EB50, 0x004E7C8A);  // 004E7C85 call 0x0011EB50
    Push(c, c.ecx);  // 004E7C8A push ecx
    c.ecx = c.esp;  // 004E7C8B mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 004E7C8D mov [esp+0x38], esp
    Push(c, 0x7FF6CCu);  // 004E7C91 push 0x7FF6CC
    W32(c.esp + 0x64u, 0x12u);  // 004E7C96 mov dword ptr [esp+0x64], 0x12
    CallAt(c, 0x0011EB50, 0x004E7CA3);  // 004E7C9E call 0x0011EB50
    Push(c, c.ecx);  // 004E7CA3 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 004E7CA4 mov ecx, [esp+0x24]
    c.eax = c.esp;  // 004E7CA8 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 004E7CAA mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 004E7CAE mov [eax], ecx
    W32(c.esp + 0x64u, c.edi);  // 004E7CB0 mov [esp+0x64], edi
    CallAt(c, 0x004BED20, 0x004E7CB9);  // 004E7CB4 call 0x004BED20
    c.esp = c.esp + 0x10u;  // 004E7CB9 add esp, 0x10
    c.edx = c.esp + 0x30u;  // 004E7CBC lea edx, [esp+0x30]
    Push(c, c.edx);  // 004E7CC0 push edx
    c.ecx = c.esp + 0x18u;  // 004E7CC1 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, 0x64u);  // 004E7CC5 mov dword ptr [esp+0x34], 0x64
    CallAt(c, 0x00119F80, 0x004E7CD2);  // 004E7CCD call 0x00119F80
loc_004E7CD2:
    c.ecx = R32(c.esp + 0x4Cu);  // 004E7CD2 mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 004E7CD6 pop edi
    c.esi = Pop(c);  // 004E7CD7 pop esi
    c.ebp = Pop(c);  // 004E7CD8 pop ebp
    W32(c.fs_base, c.ecx);  // 004E7CD9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004E7CE0 pop ebx
    c.esp = c.esp + 0x48u;  // 004E7CE1 add esp, 0x48
    return Ret(c);  // 004E7CE4 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004C7710) { decomp::BroLvl_tunisia_HalftrackCrew(ctx); }
DECOMP_FUNC(004CA580) { decomp::BroLvl_tunisia_Event8Planes(ctx); }
DECOMP_FUNC(004CB970) { decomp::BroLvl_tunisia_SetupTanks(ctx); }
DECOMP_FUNC(004D2C20) { decomp::BroLvl_tunisia_Event7Panzers(ctx); }
DECOMP_FUNC(004D67F0) { decomp::BroLvl_tunisia_CrossroadsHalftrack(ctx); }
DECOMP_FUNC(004D6839) { decomp::BroLvl_tunisia_DynArray_Resize_ScrEnt_GetTarget_targetname(ctx); }
DECOMP_FUNC(004E75A0) { decomp::BroLvl_tunisia_Event6Vehicles(ctx); }
