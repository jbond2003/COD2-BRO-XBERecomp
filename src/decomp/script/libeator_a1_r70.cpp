// script / LIBEATOR mission section, agent 1 round 70: libeator level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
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

// BroLvl_liberator_FighterFireTrail (0056F680): the texts tag_tankspawn, script_origin, tag_engine, fire_trail_fighter_pushed_b_lc; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, BroLvl_libeator_EntFlag98D2A901, ScrField_98D2A901_LIBEATOR, BroLvl_libeator_EntFlag58D2A901, ScrField_58D2A901_LIBEATOR, BroLvl_libeator_EntFlag18D2A901, ScrField_18D2A901_LIBEATOR, ScrField_D8D2AA25_LIBEATOR, ScriptString_FromText, ScrIface_GetVec3_61C, ScriptString_Release, Scr_CallImport222F0, ScrString_AppendInt, ScrVec_Call22B20, Scr_StartThread_ent_i_f_LIBEATOR, ScrField_06ED1731_LIBEATOR, ScrField_06ED1732_LIBEATOR, ScrField_06ED1733_LIBEATOR, ScrField_003768B8_LIBEATOR, Scr_StartThread_ent_ent_ent_PROLOGUE; the script interface's 0x922230, 0x92222C, 0x922BA0, 0x922BA4, 0x9224FC, 0x9221A4; an SEH frame
void BroLvl_liberator_FighterFireTrail(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 0056F680 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0056F686 push 0xFFFFFFFF
    Push(c, 0x34C3B8u);  // 0056F688 push 0x34C3B8
    Push(c, c.eax);  // 0056F68D push eax
    W32(c.fs_base, c.esp);  // 0056F68E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x74u;  // 0056F695 sub esp, 0x74
    Push(c, c.ebx);  // 0056F698 push ebx
    Push(c, c.ebp);  // 0056F699 push ebp
    Push(c, c.esi);  // 0056F69A push esi
    Push(c, c.edi);  // 0056F69B push edi
    c.edi = R32(c.esp + 0x94u);  // 0056F69C mov edi, [esp+0x94]
    Push(c, c.edi);  // 0056F6A3 push edi
    CallAt(c, 0x0011DB20, 0x0056F6A9);  // 0056F6A4 call 0x0011DB20
    c.esi = c.eax;  // 0056F6A9 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056F6AB add esp, 0x04
    if (c.esi == 0) {  // 0056F6B0 jnz 0x0056F6B7
        c.esi = 0x922E94u;  // 0056F6B2 mov esi, 0x922E94
    }
    Push(c, 0xC51BB6D1u);  // 0056F6B7 push 0xC51BB6D1
    c.ecx = c.esi;  // 0056F6BC mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056F6C3);  // 0056F6BE call 0x0011DB70
    if (c.eax == 0) {  // 0056F6C5 jnz 0x0056F6D9
        c.eax = R32(0x922EC0u);  // 0056F6C7 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0056F6CC push eax
        Push(c, 0xC51BB6D1u);  // 0056F6CD push 0xC51BB6D1
        c.ecx = c.esi;  // 0056F6D2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056F6D9);  // 0056F6D4 call 0x0011EA10
    }
    c.ebx = R32(c.eax);  // 0056F6D9 mov ebx, [eax]
    Push(c, c.ecx);  // 0056F6DB push ecx
    c.eax = c.esp;  // 0056F6DC mov eax, esp
    c.esi = c.esp + 0x17u;  // 0056F6DE lea esi, [esp+0x17]
    W32(c.esp + 0x38u, c.esp);  // 0056F6E2 mov [esp+0x38], esp
    W32(c.eax, c.edi);  // 0056F6E6 mov [eax], edi
    CallAt(c, 0x0056B9E0, 0x0056F6ED);  // 0056F6E8 call 0x0056B9E0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0056F6ED mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0056F6EF add esp, 0x04
    if ((c.ecx & 0xFF) == 0) {  // 0056F6F4 jnz 0x0056F70A
        Push(c, c.ecx);  // 0056F6F6 push ecx
        c.eax = c.esp;  // 0056F6F7 mov eax, esp
        W32(c.esp + 0x38u, c.esp);  // 0056F6F9 mov [esp+0x38], esp
        W32(c.eax, c.edi);  // 0056F6FD mov [eax], edi
        CallAt(c, 0x0056B990, 0x0056F704);  // 0056F6FF call 0x0056B990
        c.esp = c.esp + 0x4u;  // 0056F704 add esp, 0x04
        W8(c.eax, uint8_t(0x0u));  // 0056F707 mov byte ptr [eax], 0x00
    }
    Push(c, c.ecx);  // 0056F70A push ecx
    c.eax = c.esp;  // 0056F70B mov eax, esp
    c.esi = c.esp + 0x17u;  // 0056F70D lea esi, [esp+0x17]
    W32(c.esp + 0x38u, c.esp);  // 0056F711 mov [esp+0x38], esp
    W32(c.eax, c.edi);  // 0056F715 mov [eax], edi
    CallAt(c, 0x0056B0B0, 0x0056F71C);  // 0056F717 call 0x0056B0B0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0056F71C mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0056F71E add esp, 0x04
    if ((c.ecx & 0xFF) == 0) {  // 0056F723 jnz 0x0056F739
        Push(c, c.ecx);  // 0056F725 push ecx
        c.eax = c.esp;  // 0056F726 mov eax, esp
        W32(c.esp + 0x38u, c.esp);  // 0056F728 mov [esp+0x38], esp
        W32(c.eax, c.edi);  // 0056F72C mov [eax], edi
        CallAt(c, 0x0056B060, 0x0056F733);  // 0056F72E call 0x0056B060
        c.esp = c.esp + 0x4u;  // 0056F733 add esp, 0x04
        W8(c.eax, uint8_t(0x0u));  // 0056F736 mov byte ptr [eax], 0x00
    }
    Push(c, c.ecx);  // 0056F739 push ecx
    c.eax = c.esp;  // 0056F73A mov eax, esp
    c.esi = c.esp + 0x17u;  // 0056F73C lea esi, [esp+0x17]
    W32(c.esp + 0x38u, c.esp);  // 0056F740 mov [esp+0x38], esp
    W32(c.eax, c.edi);  // 0056F744 mov [eax], edi
    CallAt(c, 0x0056B470, 0x0056F74B);  // 0056F746 call 0x0056B470
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0056F74B mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0056F74D add esp, 0x04
    if ((c.ecx & 0xFF) == 0) {  // 0056F752 jnz 0x0056F768
        Push(c, c.ecx);  // 0056F754 push ecx
        c.eax = c.esp;  // 0056F755 mov eax, esp
        W32(c.esp + 0x38u, c.esp);  // 0056F757 mov [esp+0x38], esp
        W32(c.eax, c.edi);  // 0056F75B mov [eax], edi
        CallAt(c, 0x0056B420, 0x0056F762);  // 0056F75D call 0x0056B420
        c.esp = c.esp + 0x4u;  // 0056F762 add esp, 0x04
        W8(c.eax, uint8_t(0x0u));  // 0056F765 mov byte ptr [eax], 0x00
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 0056F768 movss xmm0, dword ptr [0x00922EB8]
    c.esi = 0u;  // 0056F770 xor esi, esi
    Push(c, c.edi);  // 0056F772 push edi
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 0056F773 mov byte ptr [esp+0x20], 0x00
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 0056F778 mov byte ptr [esp+0x24], 0x00
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 0056F77D mov byte ptr [esp+0x28], 0x00
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0056F782 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0056F788 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0056F78E movss [esp+0x54], xmm0
    W32(c.esp + 0x18u, c.esi);  // 0056F794 mov [esp+0x18], esi
    CallAt(c, 0x0011DB20, 0x0056F79D);  // 0056F798 call 0x0011DB20
    c.ebp = c.eax;  // 0056F79D mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0056F79F add esp, 0x04
    if (c.ebp == 0) {  // 0056F7A4 jnz 0x0056F7AB
        c.ebp = 0x922E94u;  // 0056F7A6 mov ebp, 0x922E94
    }
    Push(c, 0xA6289AC2u);  // 0056F7AB push 0xA6289AC2
    c.ecx = c.ebp;  // 0056F7B0 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0056F7B7);  // 0056F7B2 call 0x0011DB70
    if (c.eax == 0) {  // 0056F7B9 jnz 0x0056F7C8
        Push(c, c.eax);  // 0056F7BB push eax
        Push(c, 0xA6289AC2u);  // 0056F7BC push 0xA6289AC2
        c.ecx = c.ebp;  // 0056F7C1 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0056F7C8);  // 0056F7C3 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0056F7C8 mov eax, [eax]
    Push(c, c.eax);  // 0056F7CA push eax
    CallAt(c, 0x0011DB20, 0x0056F7D0);  // 0056F7CB call 0x0011DB20
    c.ebp = c.eax;  // 0056F7D0 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0056F7D2 add esp, 0x04
    if (c.ebp == 0) {  // 0056F7D7 jnz 0x0056F7DE
        c.ebp = 0x922E94u;  // 0056F7D9 mov ebp, 0x922E94
    }
    Push(c, 0x7827B39Eu);  // 0056F7DE push 0x7827B39E
    c.ecx = c.ebp;  // 0056F7E3 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0056F7EA);  // 0056F7E5 call 0x0011DB70
    if (c.eax == 0) {  // 0056F7EC jnz 0x0056F808
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0056F7EE mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x18u, uint8_t((c.eax & 0xFF)));  // 0056F7F3 mov byte ptr [esp+0x18], al
        c.ecx = R32(c.esp + 0x18u);  // 0056F7F7 mov ecx, [esp+0x18]
        Push(c, c.ecx);  // 0056F7FB push ecx
        Push(c, 0x7827B39Eu);  // 0056F7FC push 0x7827B39E
        c.ecx = c.ebp;  // 0056F801 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0056F808);  // 0056F803 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_0056FC78;  // 0056F80B jnz 0x0056FC78
    Push(c, 0x3F800000u);  // 0056F811 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x0056F81C);  // 0056F816 call [0x00922230]
    x87_push(c, double(F(0x83EC24u)));  // 0056F81C fld [0x0083EC24]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0056F822 fxch st1
    c.esp = c.esp + 0x4u;  // 0056F824 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0056F827 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0056F829 fstp st0
    if (da >= db) goto loc_0056FC78;  // 0056F82B jnb 0x0056FC78
    if (c.ebx > 0x3u) goto loc_0056FB0B;  // 0056F834 jnbe 0x0056FB0B
    switch (R32(c.ebx * 4 + 0x56FC94u)) {  // 0056F83A jmp [ebx*4+0x56FC94]
    case 0x56F841u: goto loc_0056F841;
    case 0x56F90Eu: goto loc_0056F90E;
    case 0x56FA58u: goto loc_0056FA58;
    default: return Jump(c, R32(c.ebx * 4 + 0x56FC94u));
    }
loc_0056F841:
    Push(c, c.ecx);  // 0056F841 push ecx
    c.eax = c.esp;  // 0056F842 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0056F844 mov [esp+0x38], esp
    W32(c.eax, c.edi);  // 0056F848 mov [eax], edi
    CallAt(c, 0x0056B7B0, 0x0056F84F);  // 0056F84A call 0x0056B7B0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0056F84F mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0056F851 add esp, 0x04
    if ((c.ecx & 0xFF) == 0x1u) goto loc_0056FC78;  // 0056F857 jz 0x0056FC78
    Push(c, c.ecx);  // 0056F85D push ecx
    c.eax = c.esp;  // 0056F85E mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0056F860 mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 0056F864 mov [eax], edi
    CallAt(c, 0x0056B7B0, 0x0056F86B);  // 0056F866 call 0x0056B7B0
    c.esp = c.esp + 0x4u;  // 0056F86B add esp, 0x04
    Push(c, 0x80577Cu);  // 0056F86E push 0x80577C
    c.ecx = c.esp + 0x1Cu;  // 0056F873 lea ecx, [esp+0x1C]
    W8(c.eax, uint8_t(0x1u));  // 0056F877 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0056F87F);  // 0056F87A call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 0056F87F lea edx, [esp+0x18]
    Push(c, c.edx);  // 0056F883 push edx
    c.eax = c.esp + 0x98u;  // 0056F884 lea eax, [esp+0x98]
    Push(c, c.eax);  // 0056F88B push eax
    c.ecx = c.esp + 0x68u;  // 0056F88C lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 0056F890 push ecx
    W32(c.esp + 0x98u, 0x0u);  // 0056F891 mov dword ptr [esp+0x98], 0x00
    CallAt(c, 0x0011A4A0, 0x0056F8A1);  // 0056F89C call 0x0011A4A0
    c.edx = R32(c.eax);  // 0056F8A1 mov edx, [eax]
    W32(c.esp + 0x54u, c.edx);  // 0056F8A3 mov [esp+0x54], edx
    c.ecx = R32(c.eax + 0x4u);  // 0056F8A7 mov ecx, [eax+0x04]
    W32(c.esp + 0x58u, c.ecx);  // 0056F8AA mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x8u);  // 0056F8AE mov edx, [eax+0x08]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0056F8B1 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 0056F8B4 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 0056F8B7 lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.edx);  // 0056F8BB mov [esp+0x50], edx
    W32(c.esp + 0x8Cu, c.ebp);  // 0056F8BF mov [esp+0x8C], ebp
    CallAt(c, 0x0011D640, 0x0056F8CB);  // 0056F8C6 call 0x0011D640
    Push(c, 0x83AB88u);  // 0056F8CB push 0x83AB88
    c.ecx = c.esp + 0x2Cu;  // 0056F8D0 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0056F8D9);  // 0056F8D4 call 0x0011EB50
    Push(c, 0x0u);  // 0056F8D9 push 0x00
    c.ecx = c.esp + 0x4Cu;  // 0056F8DB lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0056F8DF push ecx
    Push(c, c.eax);  // 0056F8E0 push eax
    c.edx = c.esp + 0x44u;  // 0056F8E1 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0056F8E5 push edx
    W32(c.esp + 0x9Cu, 0x1u);  // 0056F8E6 mov dword ptr [esp+0x9C], 0x01
    CallAt(c, 0x0011A390, 0x0056F8F6);  // 0056F8F1 call 0x0011A390
    c.esp = c.esp + 0x10u;  // 0056F8F6 add esp, 0x10
    c.ecx = c.esp + 0x28u;  // 0056F8F9 lea ecx, [esp+0x28]
    W32(c.esp + 0x8Cu, c.ebp);  // 0056F8FD mov [esp+0x8C], ebp
    CallAt(c, 0x0011D640, 0x0056F909);  // 0056F904 call 0x0011D640
    goto loc_0056FC78;  // 0056F909 jmp 0x0056FC78
loc_0056F90E:
    Push(c, 0x3u);  // 0056F90E push 0x03
    CallAt(c, R32(0x92222Cu), 0x0056F916);  // 0056F910 call [0x0092222C]
    c.esi = c.eax;  // 0056F916 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056F918 add esp, 0x04
    c.esi = c.esi + 1u;  // 0056F91B inc esi
    c.eax = c.esi;  // 0056F91C mov eax, esi
    c.eax = c.eax - 1u;  // 0056F91E dec eax
    if (c.eax != 0) {  // 0056F91F jz 0x0056F98D
        c.eax = c.eax - 1u;  // 0056F921 dec eax
        if (c.eax != 0) {  // 0056F922 jz 0x0056F95C
            c.eax = c.eax - 1u;  // 0056F924 dec eax
            if (c.eax != 0) goto loc_0056F9C2;  // 0056F925 jnz 0x0056F9C2
            Push(c, c.ecx);  // 0056F92B push ecx
            c.eax = c.esp;  // 0056F92C mov eax, esp
            W32(c.esp + 0x18u, c.esp);  // 0056F92E mov [esp+0x18], esp
            W32(c.eax, c.edi);  // 0056F932 mov [eax], edi
            CallAt(c, 0x0056B420, 0x0056F939);  // 0056F934 call 0x0056B420
            SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0056F939 mov cl, byte ptr [eax]
            c.esp = c.esp + 0x4u;  // 0056F93B add esp, 0x04
            if ((c.ecx & 0xFF) == 0x1u) goto loc_0056FC78;  // 0056F941 jz 0x0056FC78
            Push(c, c.ecx);  // 0056F947 push ecx
            c.eax = c.esp;  // 0056F948 mov eax, esp
            W32(c.esp + 0x18u, c.esp);  // 0056F94A mov [esp+0x18], esp
            W32(c.eax, c.edi);  // 0056F94E mov [eax], edi
            CallAt(c, 0x0056B420, 0x0056F955);  // 0056F950 call 0x0056B420
            W8(c.esp + 0x28u, uint8_t(0x1u));  // 0056F955 mov byte ptr [esp+0x28], 0x01
            goto loc_0056F9BC;  // 0056F95A jmp 0x0056F9BC
        }
        Push(c, c.ecx);  // 0056F95C push ecx
        c.eax = c.esp;  // 0056F95D mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0056F95F mov [esp+0x18], esp
        W32(c.eax, c.edi);  // 0056F963 mov [eax], edi
        CallAt(c, 0x0056B060, 0x0056F96A);  // 0056F965 call 0x0056B060
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0056F96A mov cl, byte ptr [eax]
        c.esp = c.esp + 0x4u;  // 0056F96C add esp, 0x04
        if ((c.ecx & 0xFF) == 0x1u) goto loc_0056FC78;  // 0056F972 jz 0x0056FC78
        Push(c, c.ecx);  // 0056F978 push ecx
        c.eax = c.esp;  // 0056F979 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0056F97B mov [esp+0x18], esp
        W32(c.eax, c.edi);  // 0056F97F mov [eax], edi
        CallAt(c, 0x0056B060, 0x0056F986);  // 0056F981 call 0x0056B060
        W8(c.esp + 0x24u, uint8_t(0x1u));  // 0056F986 mov byte ptr [esp+0x24], 0x01
        goto loc_0056F9BC;  // 0056F98B jmp 0x0056F9BC
    }
    Push(c, c.ecx);  // 0056F98D push ecx
    c.eax = c.esp;  // 0056F98E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0056F990 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 0056F994 mov [eax], edi
    CallAt(c, 0x0056B990, 0x0056F99B);  // 0056F996 call 0x0056B990
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0056F99B mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0056F99D add esp, 0x04
    if ((c.ecx & 0xFF) == 0x1u) goto loc_0056FC78;  // 0056F9A3 jz 0x0056FC78
    Push(c, c.ecx);  // 0056F9A9 push ecx
    c.eax = c.esp;  // 0056F9AA mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0056F9AC mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 0056F9B0 mov [eax], edi
    CallAt(c, 0x0056B990, 0x0056F9B7);  // 0056F9B2 call 0x0056B990
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 0056F9B7 mov byte ptr [esp+0x20], 0x01
loc_0056F9BC:
    c.esp = c.esp + 0x4u;  // 0056F9BC add esp, 0x04
    W8(c.eax, uint8_t(0x1u));  // 0056F9BF mov byte ptr [eax], 0x01
loc_0056F9C2:
    Push(c, c.esi);  // 0056F9C2 push esi
    c.eax = c.esp + 0x30u;  // 0056F9C3 lea eax, [esp+0x30]
    Push(c, 0x7FCF20u);  // 0056F9C7 push 0x7FCF20
    Push(c, c.eax);  // 0056F9CC push eax
    CallAt(c, 0x0011A7D0, 0x0056F9D2);  // 0056F9CD call 0x0011A7D0
    Push(c, c.eax);  // 0056F9D2 push eax
    c.ecx = c.esp + 0xA4u;  // 0056F9D3 lea ecx, [esp+0xA4]
    Push(c, c.ecx);  // 0056F9DA push ecx
    c.edx = c.esp + 0x80u;  // 0056F9DB lea edx, [esp+0x80]
    Push(c, c.edx);  // 0056F9E2 push edx
    W32(c.esp + 0xA4u, 0x2u);  // 0056F9E3 mov dword ptr [esp+0xA4], 0x02
    CallAt(c, 0x0011A4A0, 0x0056F9F3);  // 0056F9EE call 0x0011A4A0
    c.ecx = R32(c.eax);  // 0056F9F3 mov ecx, [eax]
    W32(c.esp + 0x60u, c.ecx);  // 0056F9F5 mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x4u);  // 0056F9F9 mov edx, [eax+0x04]
    W32(c.esp + 0x64u, c.edx);  // 0056F9FC mov [esp+0x64], edx
    c.eax = R32(c.eax + 0x8u);  // 0056FA00 mov eax, [eax+0x08]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0056FA03 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x18u;  // 0056FA06 add esp, 0x18
    c.ecx = c.esp + 0x2Cu;  // 0056FA09 lea ecx, [esp+0x2C]
    W32(c.esp + 0x50u, c.eax);  // 0056FA0D mov [esp+0x50], eax
    W32(c.esp + 0x8Cu, c.ebp);  // 0056FA11 mov [esp+0x8C], ebp
    CallAt(c, 0x0011D640, 0x0056FA1D);  // 0056FA18 call 0x0011D640
    Push(c, 0x83AB88u);  // 0056FA1D push 0x83AB88
    c.ecx = c.esp + 0x34u;  // 0056FA22 lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x0056FA2B);  // 0056FA26 call 0x0011EB50
    Push(c, 0x0u);  // 0056FA2B push 0x00
    c.ecx = c.esp + 0x4Cu;  // 0056FA2D lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0056FA31 push ecx
    Push(c, c.eax);  // 0056FA32 push eax
    c.edx = c.esp + 0x48u;  // 0056FA33 lea edx, [esp+0x48]
    Push(c, c.edx);  // 0056FA37 push edx
    W32(c.esp + 0x9Cu, 0x3u);  // 0056FA38 mov dword ptr [esp+0x9C], 0x03
    CallAt(c, 0x0011A390, 0x0056FA48);  // 0056FA43 call 0x0011A390
    W32(c.esp + 0x9Cu, c.ebp);  // 0056FA48 mov [esp+0x9C], ebp
    c.ecx = c.esp + 0x40u;  // 0056FA4F lea ecx, [esp+0x40]
    goto loc_0056FAFD;  // 0056FA53 jmp 0x0056FAFD
loc_0056FA58:
    Push(c, c.ecx);  // 0056FA58 push ecx
    c.eax = c.esp;  // 0056FA59 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0056FA5B mov [esp+0x40], esp
    W32(c.eax, c.edi);  // 0056FA5F mov [eax], edi
    CallAt(c, 0x0056B7B0, 0x0056FA66);  // 0056FA61 call 0x0056B7B0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0056FA66 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0056FA68 add esp, 0x04
    if ((c.ecx & 0xFF) == 0x1u) goto loc_0056FC78;  // 0056FA6E jz 0x0056FC78
    Push(c, c.ecx);  // 0056FA74 push ecx
    c.eax = c.esp;  // 0056FA75 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0056FA77 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 0056FA7B mov [eax], edi
    CallAt(c, 0x0056B7B0, 0x0056FA82);  // 0056FA7D call 0x0056B7B0
    c.esp = c.esp + 0x4u;  // 0056FA82 add esp, 0x04
    Push(c, 0x83AB88u);  // 0056FA85 push 0x83AB88
    c.ecx = c.esp + 0x38u;  // 0056FA8A lea ecx, [esp+0x38]
    W8(c.eax, uint8_t(0x1u));  // 0056FA8E mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0056FA96);  // 0056FA91 call 0x0011EB50
    c.esi = c.eax;  // 0056FA96 mov esi, eax
    c.eax = c.esp + 0x78u;  // 0056FA98 lea eax, [esp+0x78]
    Push(c, c.eax);  // 0056FA9C push eax
    c.ecx = c.esp + 0x98u;  // 0056FA9D lea ecx, [esp+0x98]
    W32(c.esp + 0x90u, 0x4u);  // 0056FAA4 mov dword ptr [esp+0x90], 0x04
    CallAt(c, 0x00119DA0, 0x0056FAB4);  // 0056FAAF call 0x00119DA0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0056FAB4 movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 0056FAB9 movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 2, R32(c.eax));  // 0056FABE movss xmm2, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB3Cu);  // 0056FAC2 subss xmm0, [0x0083EB3C]
    Push(c, 0x0u);  // 0056FACA push 0x00
    c.ecx = c.esp + 0x58u;  // 0056FACC lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0056FAD0 push ecx
    c.edx = c.esp + 0x48u;  // 0056FAD1 lea edx, [esp+0x48]
    Push(c, c.esi);  // 0056FAD5 push esi
    Push(c, c.edx);  // 0056FAD6 push edx
    W32(c.esp + 0x64u, c.xmm[2].u[0]);  // 0056FAD7 movss [esp+0x64], xmm2
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 0056FADD movss [esp+0x68], xmm1
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0056FAE3 movss [esp+0x6C], xmm0
    CallAt(c, 0x0011A390, 0x0056FAEE);  // 0056FAE9 call 0x0011A390
    W32(c.esp + 0x9Cu, 0xFFFFFFFFu);  // 0056FAEE mov dword ptr [esp+0x9C], 0xFFFFFFFF
    c.ecx = c.esp + 0x44u;  // 0056FAF9 lea ecx, [esp+0x44]
loc_0056FAFD:
    c.esi = R32(c.eax);  // 0056FAFD mov esi, [eax]
    c.esp = c.esp + 0x10u;  // 0056FAFF add esp, 0x10
    W32(c.esp + 0x14u, c.esi);  // 0056FB02 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0056FB0B);  // 0056FB06 call 0x0011D640
loc_0056FB0B:
    c.eax = c.esp + 0x78u;  // 0056FB0B lea eax, [esp+0x78]
    Push(c, c.edi);  // 0056FB0F push edi
    Push(c, c.eax);  // 0056FB10 push eax
    CallAt(c, R32(0x922BA0u), 0x0056FB17);  // 0056FB11 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0056FB17 mov edx, [eax]
    Push(c, c.ecx);  // 0056FB19 push ecx
    c.ecx = c.esp;  // 0056FB1A mov ecx, esp
    W32(c.ecx, c.edx);  // 0056FB1C mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0056FB1E mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056FB21 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0056FB24 mov [ecx+0x04], edx
    Push(c, c.esi);  // 0056FB27 push esi
    W32(c.ecx + 0x8u, c.eax);  // 0056FB28 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0056FB31);  // 0056FB2B call [0x00922BA4]
    Push(c, c.edi);  // 0056FB31 push edi
    Push(c, c.esi);  // 0056FB32 push esi
    CallAt(c, R32(0x9224FCu), 0x0056FB39);  // 0056FB33 call [0x009224FC]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x34u)));  // 0056FB39 mov al, byte ptr [esp+0x34]
    c.esp = c.esp + 0x18u;  // 0056FB3D add esp, 0x18
    ua = (c.eax & 0xFF);
    Push(c, c.ecx);  // 0056FB42 push ecx
    W32(c.esp + 0x44u, c.esp);  // 0056FB43 mov [esp+0x44], esp
    c.ecx = c.esp;  // 0056FB47 mov ecx, esp
    Push(c, 0x80578Cu);  // 0056FB49 push 0x80578C
    if (ua != 0) {  // 0056FB4E jz 0x0056FB83
        CallAt(c, 0x0011EB50, 0x0056FB55);  // 0056FB50 call 0x0011EB50
        Push(c, c.ecx);  // 0056FB55 push ecx
        c.eax = c.esp;  // 0056FB56 mov eax, esp
        c.ecx = c.esp + 0x44u;  // 0056FB58 lea ecx, [esp+0x44]
        W32(c.esp + 0x48u, c.esp);  // 0056FB5C mov [esp+0x48], esp
        Push(c, c.ecx);  // 0056FB60 push ecx
        W32(c.eax, c.esi);  // 0056FB61 mov [eax], esi
        CallAt(c, 0x0056F060, 0x0056FB68);  // 0056FB63 call 0x0056F060
        c.esp = c.esp + 0x8u;  // 0056FB68 add esp, 0x08
        c.esi = c.eax;  // 0056FB6B mov esi, eax
        c.eax = c.esp;  // 0056FB6D mov eax, esp
        W32(c.esp + 0x44u, c.esp);  // 0056FB6F mov [esp+0x44], esp
        W32(c.eax, c.edi);  // 0056FB73 mov [eax], edi
        CallAt(c, 0x0056A980, 0x0056FB7A);  // 0056FB75 call 0x0056A980
        c.edx = R32(c.esi);  // 0056FB7A mov edx, [esi]
        W32(c.eax, c.edx);  // 0056FB7C mov [eax], edx
        goto loc_0056FC19;  // 0056FB7E jmp 0x0056FC19
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x28u)));  // 0056FB83 mov al, byte ptr [esp+0x28]
    if ((c.eax & 0xFF) != 0) {  // 0056FB89 jz 0x0056FBB7
        CallAt(c, 0x0011EB50, 0x0056FB90);  // 0056FB8B call 0x0011EB50
        Push(c, c.ecx);  // 0056FB90 push ecx
        c.eax = c.esp;  // 0056FB91 mov eax, esp
        W32(c.eax, c.esi);  // 0056FB93 mov [eax], esi
        c.eax = c.esp + 0x44u;  // 0056FB95 lea eax, [esp+0x44]
        W32(c.esp + 0x48u, c.esp);  // 0056FB99 mov [esp+0x48], esp
        Push(c, c.eax);  // 0056FB9D push eax
        CallAt(c, 0x0056F060, 0x0056FBA3);  // 0056FB9E call 0x0056F060
        c.esp = c.esp + 0x8u;  // 0056FBA3 add esp, 0x08
        c.esi = c.eax;  // 0056FBA6 mov esi, eax
        c.eax = c.esp;  // 0056FBA8 mov eax, esp
        W32(c.esp + 0x44u, c.esp);  // 0056FBAA mov [esp+0x44], esp
        W32(c.eax, c.edi);  // 0056FBAE mov [eax], edi
        CallAt(c, 0x0056AA70, 0x0056FBB5);  // 0056FBB0 call 0x0056AA70
        goto loc_0056FC15;  // 0056FBB5 jmp 0x0056FC15
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x2Cu)));  // 0056FBB7 mov al, byte ptr [esp+0x2C]
    if ((c.eax & 0xFF) != 0) {  // 0056FBBD jz 0x0056FBEB
        CallAt(c, 0x0011EB50, 0x0056FBC4);  // 0056FBBF call 0x0011EB50
        Push(c, c.ecx);  // 0056FBC4 push ecx
        c.eax = c.esp;  // 0056FBC5 mov eax, esp
        c.edx = c.esp + 0x44u;  // 0056FBC7 lea edx, [esp+0x44]
        W32(c.esp + 0x48u, c.esp);  // 0056FBCB mov [esp+0x48], esp
        Push(c, c.edx);  // 0056FBCF push edx
        W32(c.eax, c.esi);  // 0056FBD0 mov [eax], esi
        CallAt(c, 0x0056F060, 0x0056FBD7);  // 0056FBD2 call 0x0056F060
        c.esp = c.esp + 0x8u;  // 0056FBD7 add esp, 0x08
        c.esi = c.eax;  // 0056FBDA mov esi, eax
        c.eax = c.esp;  // 0056FBDC mov eax, esp
        W32(c.esp + 0x44u, c.esp);  // 0056FBDE mov [esp+0x44], esp
        W32(c.eax, c.edi);  // 0056FBE2 mov [eax], edi
        CallAt(c, 0x0056B110, 0x0056FBE9);  // 0056FBE4 call 0x0056B110
        goto loc_0056FC15;  // 0056FBE9 jmp 0x0056FC15
    }
    CallAt(c, 0x0011EB50, 0x0056FBF0);  // 0056FBEB call 0x0011EB50
    Push(c, c.ecx);  // 0056FBF0 push ecx
    c.eax = c.esp;  // 0056FBF1 mov eax, esp
    c.edx = c.esp + 0x4Cu;  // 0056FBF3 lea edx, [esp+0x4C]
    W32(c.esp + 0x48u, c.esp);  // 0056FBF7 mov [esp+0x48], esp
    Push(c, c.edx);  // 0056FBFB push edx
    W32(c.eax, c.esi);  // 0056FBFC mov [eax], esi
    CallAt(c, 0x0056F060, 0x0056FC03);  // 0056FBFE call 0x0056F060
    c.esp = c.esp + 0x8u;  // 0056FC03 add esp, 0x08
    c.esi = c.eax;  // 0056FC06 mov esi, eax
    c.eax = c.esp;  // 0056FC08 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0056FC0A mov [esp+0x44], esp
    W32(c.eax, c.edi);  // 0056FC0E mov [eax], edi
    CallAt(c, 0x0056AE00, 0x0056FC15);  // 0056FC10 call 0x0056AE00
loc_0056FC15:
    c.ecx = R32(c.esi);  // 0056FC15 mov ecx, [esi]
    W32(c.eax, c.ecx);  // 0056FC17 mov [eax], ecx
loc_0056FC19:
    c.eax = R32(0x921E54u);  // 0056FC19 mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 0056FC1E add esp, 0x04
    if (c.eax != 0) {  // 0056FC23 jz 0x0056FC2A
        c.ecx = c.eax + 0x4u;  // 0056FC25 lea ecx, [eax+0x04]
        goto loc_0056FC2C;  // 0056FC28 jmp 0x0056FC2C
    }
    c.ecx = 0u;  // 0056FC2A xor ecx, ecx
loc_0056FC2C:
    c.edx = c.esp + 0x14u;  // 0056FC2C lea edx, [esp+0x14]
    Push(c, c.edx);  // 0056FC30 push edx
    c.eax = c.esp + 0x98u;  // 0056FC31 lea eax, [esp+0x98]
    Push(c, c.eax);  // 0056FC38 push eax
    Push(c, c.ecx);  // 0056FC39 push ecx
    c.ecx = R32(c.ecx);  // 0056FC3A mov ecx, [ecx]
    c.eax = c.esp;  // 0056FC3C mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0056FC3E mov [esp+0x4C], esp
    Push(c, 0x56EC50u);  // 0056FC42 push 0x56EC50
    Push(c, 0x0u);  // 0056FC47 push 0x00
    Push(c, 0x0u);  // 0056FC49 push 0x00
    Push(c, 0x0u);  // 0056FC4B push 0x00
    Push(c, 0x0u);  // 0056FC4D push 0x00
    W32(c.eax, c.ecx);  // 0056FC4F mov [eax], ecx
    CallAt(c, 0x0045A620, 0x0056FC56);  // 0056FC51 call 0x0045A620
    c.esp = c.esp + 0x1Cu;  // 0056FC56 add esp, 0x1C
    c.eax = c.esp;  // 0056FC59 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0056FC5B mov [esp+0x44], esp
    W32(c.eax, c.edi);  // 0056FC5F mov [eax], edi
    CallAt(c, 0x0056B7B0, 0x0056FC66);  // 0056FC61 call 0x0056B7B0
    Push(c, 0xD8D2AA25u);  // 0056FC66 push 0xD8D2AA25
    Push(c, c.edi);  // 0056FC6B push edi
    W8(c.eax, uint8_t(0x1u));  // 0056FC6C mov byte ptr [eax], 0x01
    CallAt(c, R32(0x9221A4u), 0x0056FC75);  // 0056FC6F call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 0056FC75 add esp, 0x0C
loc_0056FC78:
    c.ecx = R32(c.esp + 0x84u);  // 0056FC78 mov ecx, [esp+0x84]
    c.edi = Pop(c);  // 0056FC7F pop edi
    c.esi = Pop(c);  // 0056FC80 pop esi
    c.ebp = Pop(c);  // 0056FC81 pop ebp
    W32(c.fs_base, c.ecx);  // 0056FC82 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0056FC89 pop ebx
    c.esp = c.esp + 0x80u;  // 0056FC8A add esp, 0x80
    return Ret(c);  // 0056FC90 ret
}

// BroLvl_liberator_CreateFw190WingTurrets (005715F0): the texts tag_gunLeft, ^3TAG_GUNLEFT WAS NOT FOUND!, ^1TURRET CREATE ABORTED, fw190_wing_turret, misc_turret, _leftturret, tag_gunRight, ^3TAG_GUNRIGHT WAS NOT FOUND!, _rightturret, tag_gun20mm, ^3TAG_GUN20MM WAS NOT FOUND!, ^1NOSE TURRET CREATE ABORTED, fw190_20mm_turret, _20mmturret, enemy; calls ScriptString_FromText, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptString_Release, ScrCall_SendGameMessageBoldCStr_LIBEATOR, ScrHandle_GetString2B50, ScriptString_ConcatText, ScriptString_Copy, ScrField_Default_EF6522F9, ScrField_Default_EEAD8089; the script interface's 0x92261C, 0x922B20, 0x922BA0, 0x922304, 0x922584, 0x922548, 0x9224F8, 0x922B54, 0x9224FC, 0x922C1C; an SEH frame
void BroLvl_liberator_CreateFw190WingTurrets(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005715F0 push 0xFFFFFFFF
    Push(c, 0x34C54Eu);  // 005715F2 push 0x34C54E
    c.eax = R32(c.fs_base);  // 005715F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005715FD push eax
    W32(c.fs_base, c.esp);  // 005715FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00571605 sub esp, 0x38
    LoadSS(c, 0, R32(0x922EB8u));  // 00571608 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ebx);  // 00571610 push ebx
    Push(c, c.ebp);  // 00571611 push ebp
    Push(c, c.esi);  // 00571612 push esi
    Push(c, c.edi);  // 00571613 push edi
    Push(c, 0x8057D4u);  // 00571614 push 0x8057D4
    c.ecx = c.esp + 0x14u;  // 00571619 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0057161D movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00571623 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00571629 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0057162F movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00571635 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0057163B movss [esp+0x3C], xmm0
    CallAt(c, 0x0011EB50, 0x00571646);  // 00571641 call 0x0011EB50
    c.esi = R32(c.esp + 0x58u);  // 00571646 mov esi, [esp+0x58]
    Push(c, c.esi);  // 0057164A push esi
    W32(c.esp + 0x54u, 0x0u);  // 0057164B mov dword ptr [esp+0x54], 0x00
    CallAt(c, 0x0011DB20, 0x00571658);  // 00571653 call 0x0011DB20
    c.edi = c.eax;  // 00571658 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0057165A add esp, 0x04
    if (c.edi == 0) {  // 0057165F jnz 0x00571666
        c.edi = 0x922E94u;  // 00571661 mov edi, 0x922E94
    }
    Push(c, 0x6FA29A7u);  // 00571666 push 0x6FA29A7
    c.ecx = c.edi;  // 0057166B mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00571672);  // 0057166D call 0x0011DB70
    if (c.eax == 0) {  // 00571674 jnz 0x00571683
        Push(c, c.eax);  // 00571676 push eax
        Push(c, 0x6FA29A7u);  // 00571677 push 0x6FA29A7
        c.ecx = c.edi;  // 0057167C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00571683);  // 0057167E call 0x0011EA10
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 00571683 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.eax);  // 0057168B mov eax, [eax]
    c.ecx = c.esp + 0x10u;  // 0057168D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00571691 push ecx
    c.edx = c.esp + 0x40u;  // 00571692 lea edx, [esp+0x40]
    Push(c, c.edx);  // 00571696 push edx
    Push(c, c.eax);  // 00571697 push eax
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00571698 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0057169E movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005716A4 movss [esp+0x50], xmm0
    CallAt(c, R32(0x92261Cu), 0x005716B0);  // 005716AA call [0x0092261C]
    c.ecx = R32(c.esp + 0x4Cu);  // 005716B0 mov ecx, [esp+0x4C]
    c.eax = R32(c.esp + 0x48u);  // 005716B4 mov eax, [esp+0x48]
    c.edx = R32(c.esp + 0x50u);  // 005716B8 mov edx, [esp+0x50]
    W32(c.esp + 0x34u, c.ecx);  // 005716BC mov [esp+0x34], ecx
    c.esp = c.esp + 0xCu;  // 005716C0 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 005716C3 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.eax);  // 005716C7 mov [esp+0x24], eax
    W32(c.esp + 0x2Cu, c.edx);  // 005716CB mov [esp+0x2C], edx
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 005716CF mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005716DC);  // 005716D7 call 0x0011D640
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 005716DC movss xmm1, dword ptr [esp+0x24]
    LoadSS(c, 0, R32(0x922EB8u));  // 005716E2 movss xmm0, dword ptr [0x00922EB8]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 005716ED lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057177F;  // 005716F1 jp 0x0057177F
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 005716F7 movss xmm1, dword ptr [esp+0x28]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00571700 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057177F;  // 00571704 jp 0x0057177F
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 00571706 movss xmm1, dword ptr [esp+0x2C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0057170F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057177F;  // 00571713 jp 0x0057177F
    Push(c, c.esi);  // 00571715 push esi
    CallAt(c, 0x0011DB20, 0x0057171B);  // 00571716 call 0x0011DB20
    c.edi = c.eax;  // 0057171B mov edi, eax
    c.esp = c.esp + 0x4u;  // 0057171D add esp, 0x04
    if (c.edi == 0) {  // 00571722 jnz 0x00571729
        c.edi = 0x922E94u;  // 00571724 mov edi, 0x922E94
    }
    Push(c, 0x6FA29A7u);  // 00571729 push 0x6FA29A7
    c.ecx = c.edi;  // 0057172E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00571735);  // 00571730 call 0x0011DB70
    if (c.eax == 0) {  // 00571737 jnz 0x00571746
        Push(c, c.eax);  // 00571739 push eax
        Push(c, 0x6FA29A7u);  // 0057173A push 0x6FA29A7
        c.ecx = c.edi;  // 0057173F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00571746);  // 00571741 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00571746 mov eax, [eax]
    Push(c, c.eax);  // 00571748 push eax
    c.ecx = c.esp + 0x40u;  // 00571749 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0057174D push ecx
    CallAt(c, R32(0x922B20u), 0x00571754);  // 0057174E call [0x00922B20]
    c.edx = R32(c.eax);  // 00571754 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 00571756 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0057175A mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 0057175D mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 00571761 mov edx, [eax+0x08]
    Push(c, 0x805864u);  // 00571764 push 0x805864
    W32(c.esp + 0x38u, c.edx);  // 00571769 mov [esp+0x38], edx
    CallAt(c, 0x005B45B0, 0x00571772);  // 0057176D call 0x005B45B0
    Push(c, 0x80584Cu);  // 00571772 push 0x80584C
    CallAt(c, 0x005B45B0, 0x0057177C);  // 00571777 call 0x005B45B0
    c.esp = c.esp + 0x10u;  // 0057177C add esp, 0x10
loc_0057177F:
    c.eax = c.esp + 0x3Cu;  // 0057177F lea eax, [esp+0x3C]
    Push(c, c.esi);  // 00571783 push esi
    Push(c, c.eax);  // 00571784 push eax
    CallAt(c, R32(0x922BA0u), 0x0057178B);  // 00571785 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0057178B mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0057178D mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 00571791 mov edx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 00571794 add esp, 0x08
    W32(c.esp + 0x34u, c.edx);  // 00571797 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 0057179B mov eax, [eax+0x08]
    Push(c, 0x8058F8u);  // 0057179E push 0x8058F8
    c.ecx = c.esp + 0x14u;  // 005717A3 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.eax);  // 005717A7 mov [esp+0x3C], eax
    CallAt(c, 0x0011EB50, 0x005717B0);  // 005717AB call 0x0011EB50
    c.ebx = 0x1u;  // 005717B0 mov ebx, 0x01
    Push(c, 0x839E8Cu);  // 005717B5 push 0x839E8C
    c.ecx = c.esp + 0x1Cu;  // 005717BA lea ecx, [esp+0x1C]
    W32(c.esp + 0x54u, c.ebx);  // 005717BE mov [esp+0x54], ebx
    CallAt(c, 0x0011EB50, 0x005717C7);  // 005717C2 call 0x0011EB50
    Push(c, 0x0u);  // 005717C7 push 0x00
    c.ecx = c.esp + 0x34u;  // 005717C9 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005717CD push ecx
    c.edx = c.esp + 0x18u;  // 005717CE lea edx, [esp+0x18]
    Push(c, c.edx);  // 005717D2 push edx
    c.ecx = c.esp + 0x30u;  // 005717D3 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 005717D7 push ecx
    Push(c, c.eax);  // 005717D8 push eax
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 005717D9 mov byte ptr [esp+0x64], 0x02
    CallAt(c, R32(0x922304u), 0x005717E4);  // 005717DE call [0x00922304]
    c.ebp = c.eax;  // 005717E4 mov ebp, eax
    c.esp = c.esp + 0x14u;  // 005717E6 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 005717E9 lea ecx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.ebp);  // 005717ED mov [esp+0x1C], ebp
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 005717F1 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x005717FA);  // 005717F5 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005717FA lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 005717FE mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0057180B);  // 00571806 call 0x0011D640
    Push(c, 0x78DA62F2u);  // 0057180B push 0x78DA62F2
    Push(c, c.ebp);  // 00571810 push ebp
    CallAt(c, R32(0x922584u), 0x00571817);  // 00571811 call [0x00922584]
    c.eax = R32(0x921E54u);  // 00571817 mov eax, [0x00921E54]
    c.eax = c.eax + 0x88Cu;  // 0057181C add eax, 0x88C
    Push(c, 0x0u);  // 00571821 push 0x00
    Push(c, c.eax);  // 00571823 push eax
    Push(c, c.ebp);  // 00571824 push ebp
    CallAt(c, R32(0x922548u), 0x0057182B);  // 00571825 call [0x00922548]
    c.esp = c.esp + 0x14u;  // 0057182B add esp, 0x14
    Push(c, 0x8057D4u);  // 0057182E push 0x8057D4
    c.ecx = c.esp + 0x14u;  // 00571833 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0057183C);  // 00571837 call 0x0011EB50
    Push(c, c.esi);  // 0057183C push esi
    W32(c.esp + 0x54u, 0x3u);  // 0057183D mov dword ptr [esp+0x54], 0x03
    CallAt(c, 0x0011DB20, 0x0057184A);  // 00571845 call 0x0011DB20
    c.edi = c.eax;  // 0057184A mov edi, eax
    c.esp = c.esp + 0x4u;  // 0057184C add esp, 0x04
    if (c.edi == 0) {  // 00571851 jnz 0x00571858
        c.edi = 0x922E94u;  // 00571853 mov edi, 0x922E94
    }
    Push(c, 0x6FA29A7u);  // 00571858 push 0x6FA29A7
    c.ecx = c.edi;  // 0057185D mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00571864);  // 0057185F call 0x0011DB70
    if (c.eax == 0) {  // 00571866 jnz 0x00571875
        Push(c, c.eax);  // 00571868 push eax
        Push(c, 0x6FA29A7u);  // 00571869 push 0x6FA29A7
        c.ecx = c.edi;  // 0057186E mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00571875);  // 00571870 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00571875 mov eax, [eax]
    c.edx = c.esp + 0x10u;  // 00571877 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0057187B push edx
    Push(c, c.eax);  // 0057187C push eax
    Push(c, c.ebp);  // 0057187D push ebp
    CallAt(c, R32(0x9224F8u), 0x00571884);  // 0057187E call [0x009224F8]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00571884 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 00571887 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0057188A lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.edi);  // 0057188E mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x00571897);  // 00571892 call 0x0011D640
    c.eax = c.esp + 0x10u;  // 00571897 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0057189B push eax
    c.ecx = c.esp + 0x5Cu;  // 0057189C lea ecx, [esp+0x5C]
    CallAt(c, 0x00119EF0, 0x005718A5);  // 005718A0 call 0x00119EF0
    Push(c, 0x80582Cu);  // 005718A5 push 0x80582C
    Push(c, c.eax);  // 005718AA push eax
    c.ecx = c.esp + 0x20u;  // 005718AB lea ecx, [esp+0x20]
    c.ebx = 0x4u;  // 005718AF mov ebx, 0x04
    Push(c, c.ecx);  // 005718B4 push ecx
    W32(c.esp + 0x5Cu, c.ebx);  // 005718B5 mov [esp+0x5C], ebx
    CallAt(c, 0x0011EEC0, 0x005718BE);  // 005718B9 call 0x0011EEC0
    c.esp = c.esp + 0x8u;  // 005718BE add esp, 0x08
    c.ecx = c.esp;  // 005718C1 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005718C3 mov [esp+0x24], esp
    Push(c, c.eax);  // 005718C7 push eax
    W8(c.esp + 0x58u, uint8_t(0x5u));  // 005718C8 mov byte ptr [esp+0x58], 0x05
    CallAt(c, 0x0011D5E0, 0x005718D2);  // 005718CD call 0x0011D5E0
    Push(c, c.ebp);  // 005718D2 push ebp
    CallAt(c, R32(0x922B54u), 0x005718D9);  // 005718D3 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 005718D9 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 005718DC lea ecx, [esp+0x18]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 005718E0 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x005718E9);  // 005718E4 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005718E9 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.edi);  // 005718ED mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x005718F6);  // 005718F1 call 0x0011D640
    Push(c, c.ecx);  // 005718F6 push ecx
    c.eax = c.esp;  // 005718F7 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005718F9 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 005718FD mov [eax], esi
    CallAt(c, 0x0012E160, 0x00571904);  // 005718FF call 0x0012E160
    c.esp = c.esp + 0x4u;  // 00571904 add esp, 0x04
    Push(c, 0x8057C4u);  // 00571907 push 0x8057C4
    c.ecx = c.esp + 0x14u;  // 0057190C lea ecx, [esp+0x14]
    W32(c.eax, c.ebp);  // 00571910 mov [eax], ebp
    CallAt(c, 0x0011EB50, 0x00571917);  // 00571912 call 0x0011EB50
    Push(c, c.esi);  // 00571917 push esi
    W32(c.esp + 0x54u, 0x6u);  // 00571918 mov dword ptr [esp+0x54], 0x06
    CallAt(c, 0x0011DB20, 0x00571925);  // 00571920 call 0x0011DB20
    c.edi = c.eax;  // 00571925 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00571927 add esp, 0x04
    if (c.edi == 0) {  // 0057192C jnz 0x00571933
        c.edi = 0x922E94u;  // 0057192E mov edi, 0x922E94
    }
    Push(c, 0x71A29A7u);  // 00571933 push 0x71A29A7
    c.ecx = c.edi;  // 00571938 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0057193F);  // 0057193A call 0x0011DB70
    if (c.eax == 0) {  // 00571941 jnz 0x00571950
        Push(c, c.eax);  // 00571943 push eax
        Push(c, 0x71A29A7u);  // 00571944 push 0x71A29A7
        c.ecx = c.edi;  // 00571949 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00571950);  // 0057194B call 0x0011EA10
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 00571950 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.eax);  // 00571958 mov eax, [eax]
    c.edx = c.esp + 0x10u;  // 0057195A lea edx, [esp+0x10]
    Push(c, c.edx);  // 0057195E push edx
    c.ecx = c.esp + 0x40u;  // 0057195F lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00571963 push ecx
    Push(c, c.eax);  // 00571964 push eax
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00571965 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0057196B movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00571971 movss [esp+0x50], xmm0
    CallAt(c, R32(0x92261Cu), 0x0057197D);  // 00571977 call [0x0092261C]
    c.ecx = R32(c.esp + 0x50u);  // 0057197D mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x48u);  // 00571981 mov edx, [esp+0x48]
    c.eax = R32(c.esp + 0x4Cu);  // 00571985 mov eax, [esp+0x4C]
    W32(c.esp + 0x38u, c.ecx);  // 00571989 mov [esp+0x38], ecx
    c.esp = c.esp + 0xCu;  // 0057198D add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00571990 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.edx);  // 00571994 mov [esp+0x24], edx
    W32(c.esp + 0x28u, c.eax);  // 00571998 mov [esp+0x28], eax
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 0057199C mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005719A9);  // 005719A4 call 0x0011D640
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 005719A9 movss xmm1, dword ptr [esp+0x24]
    LoadSS(c, 0, R32(0x922EB8u));  // 005719AF movss xmm0, dword ptr [0x00922EB8]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 005719BA lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00571A4C;  // 005719BE jp 0x00571A4C
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 005719C4 movss xmm1, dword ptr [esp+0x28]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 005719CD lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00571A4C;  // 005719D1 jp 0x00571A4C
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 005719D3 movss xmm1, dword ptr [esp+0x2C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 005719DC lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00571A4C;  // 005719E0 jp 0x00571A4C
    Push(c, c.esi);  // 005719E2 push esi
    CallAt(c, 0x0011DB20, 0x005719E8);  // 005719E3 call 0x0011DB20
    c.edi = c.eax;  // 005719E8 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005719EA add esp, 0x04
    if (c.edi == 0) {  // 005719EF jnz 0x005719F6
        c.edi = 0x922E94u;  // 005719F1 mov edi, 0x922E94
    }
    Push(c, 0x71A29A7u);  // 005719F6 push 0x71A29A7
    c.ecx = c.edi;  // 005719FB mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00571A02);  // 005719FD call 0x0011DB70
    if (c.eax == 0) {  // 00571A04 jnz 0x00571A13
        Push(c, c.eax);  // 00571A06 push eax
        Push(c, 0x71A29A7u);  // 00571A07 push 0x71A29A7
        c.ecx = c.edi;  // 00571A0C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00571A13);  // 00571A0E call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 00571A13 mov edx, [eax]
    Push(c, c.edx);  // 00571A15 push edx
    c.eax = c.esp + 0x40u;  // 00571A16 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00571A1A push eax
    CallAt(c, R32(0x922B20u), 0x00571A21);  // 00571A1B call [0x00922B20]
    c.ecx = R32(c.eax);  // 00571A21 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 00571A23 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00571A27 mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 00571A2A mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 00571A2E mov eax, [eax+0x08]
    Push(c, 0x80580Cu);  // 00571A31 push 0x80580C
    W32(c.esp + 0x38u, c.eax);  // 00571A36 mov [esp+0x38], eax
    CallAt(c, 0x005B45B0, 0x00571A3F);  // 00571A3A call 0x005B45B0
    Push(c, 0x80584Cu);  // 00571A3F push 0x80584C
    CallAt(c, 0x005B45B0, 0x00571A49);  // 00571A44 call 0x005B45B0
    c.esp = c.esp + 0x10u;  // 00571A49 add esp, 0x10
loc_00571A4C:
    Push(c, c.esi);  // 00571A4C push esi
    CallAt(c, 0x0011DB20, 0x00571A52);  // 00571A4D call 0x0011DB20
    c.edi = c.eax;  // 00571A52 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00571A54 add esp, 0x04
    if (c.edi == 0) {  // 00571A59 jnz 0x00571A60
        c.edi = 0x922E94u;  // 00571A5B mov edi, 0x922E94
    }
    Push(c, 0x71A29A7u);  // 00571A60 push 0x71A29A7
    c.ecx = c.edi;  // 00571A65 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00571A6C);  // 00571A67 call 0x0011DB70
    if (c.eax == 0) {  // 00571A6E jnz 0x00571A7D
        Push(c, c.eax);  // 00571A70 push eax
        Push(c, 0x71A29A7u);  // 00571A71 push 0x71A29A7
        c.ecx = c.edi;  // 00571A76 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00571A7D);  // 00571A78 call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 00571A7D mov ecx, [eax]
    Push(c, c.ecx);  // 00571A7F push ecx
    c.edx = c.esp + 0x40u;  // 00571A80 lea edx, [esp+0x40]
    Push(c, c.edx);  // 00571A84 push edx
    CallAt(c, R32(0x922BA0u), 0x00571A8B);  // 00571A85 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00571A8B mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 00571A8D mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 00571A91 mov edx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 00571A94 add esp, 0x08
    W32(c.esp + 0x34u, c.edx);  // 00571A97 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 00571A9B mov eax, [eax+0x08]
    Push(c, 0x8058F8u);  // 00571A9E push 0x8058F8
    c.ecx = c.esp + 0x14u;  // 00571AA3 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.eax);  // 00571AA7 mov [esp+0x3C], eax
    CallAt(c, 0x0011EB50, 0x00571AB0);  // 00571AAB call 0x0011EB50
    c.ebx = 0x7u;  // 00571AB0 mov ebx, 0x07
    Push(c, 0x839E8Cu);  // 00571AB5 push 0x839E8C
    c.ecx = c.esp + 0x1Cu;  // 00571ABA lea ecx, [esp+0x1C]
    W32(c.esp + 0x54u, c.ebx);  // 00571ABE mov [esp+0x54], ebx
    CallAt(c, 0x0011EB50, 0x00571AC7);  // 00571AC2 call 0x0011EB50
    Push(c, 0x0u);  // 00571AC7 push 0x00
    c.ecx = c.esp + 0x34u;  // 00571AC9 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00571ACD push ecx
    c.edx = c.esp + 0x18u;  // 00571ACE lea edx, [esp+0x18]
    Push(c, c.edx);  // 00571AD2 push edx
    c.ecx = c.esp + 0x30u;  // 00571AD3 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00571AD7 push ecx
    Push(c, c.eax);  // 00571AD8 push eax
    W8(c.esp + 0x64u, uint8_t(0x8u));  // 00571AD9 mov byte ptr [esp+0x64], 0x08
    CallAt(c, R32(0x922304u), 0x00571AE4);  // 00571ADE call [0x00922304]
    c.esp = c.esp + 0x14u;  // 00571AE4 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00571AE7 lea ecx, [esp+0x18]
    c.edi = c.eax;  // 00571AEB mov edi, eax
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00571AED mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00571AF6);  // 00571AF1 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00571AF6 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 00571AFA mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00571B07);  // 00571B02 call 0x0011D640
    Push(c, 0x78DA62F2u);  // 00571B07 push 0x78DA62F2
    Push(c, c.edi);  // 00571B0C push edi
    CallAt(c, R32(0x922584u), 0x00571B13);  // 00571B0D call [0x00922584]
    c.eax = R32(0x921E54u);  // 00571B13 mov eax, [0x00921E54]
    c.eax = c.eax + 0x88Cu;  // 00571B18 add eax, 0x88C
    Push(c, 0x0u);  // 00571B1D push 0x00
    Push(c, c.eax);  // 00571B1F push eax
    Push(c, c.edi);  // 00571B20 push edi
    CallAt(c, R32(0x922548u), 0x00571B27);  // 00571B21 call [0x00922548]
    Push(c, c.esi);  // 00571B27 push esi
    Push(c, c.edi);  // 00571B28 push edi
    CallAt(c, R32(0x9224FCu), 0x00571B2F);  // 00571B29 call [0x009224FC]
    c.esp = c.esp + 0x1Cu;  // 00571B2F add esp, 0x1C
    c.edx = c.esp + 0x10u;  // 00571B32 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00571B36 push edx
    c.ecx = c.esp + 0x5Cu;  // 00571B37 lea ecx, [esp+0x5C]
    CallAt(c, 0x00119EF0, 0x00571B40);  // 00571B3B call 0x00119EF0
    Push(c, 0x8057E0u);  // 00571B40 push 0x8057E0
    Push(c, c.eax);  // 00571B45 push eax
    c.eax = c.esp + 0x20u;  // 00571B46 lea eax, [esp+0x20]
    c.ebx = 0x9u;  // 00571B4A mov ebx, 0x09
    Push(c, c.eax);  // 00571B4F push eax
    W32(c.esp + 0x5Cu, c.ebx);  // 00571B50 mov [esp+0x5C], ebx
    CallAt(c, 0x0011EEC0, 0x00571B59);  // 00571B54 call 0x0011EEC0
    c.esp = c.esp + 0x8u;  // 00571B59 add esp, 0x08
    c.ecx = c.esp;  // 00571B5C mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00571B5E mov [esp+0x24], esp
    Push(c, c.eax);  // 00571B62 push eax
    W8(c.esp + 0x58u, uint8_t(0xAu));  // 00571B63 mov byte ptr [esp+0x58], 0x0A
    CallAt(c, 0x0011D5E0, 0x00571B6D);  // 00571B68 call 0x0011D5E0
    Push(c, c.edi);  // 00571B6D push edi
    CallAt(c, R32(0x922B54u), 0x00571B74);  // 00571B6E call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00571B74 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00571B77 lea ecx, [esp+0x18]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00571B7B mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00571B84);  // 00571B7F call 0x0011D640
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00571B84 or ebx, 0xFFFFFFFF
    W32(c.esp + 0x50u, c.ebx);  // 00571B87 mov [esp+0x50], ebx
    c.ecx = c.esp + 0x10u;  // 00571B8B lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x00571B94);  // 00571B8F call 0x0011D640
    Push(c, c.ecx);  // 00571B94 push ecx
    c.eax = c.esp;  // 00571B95 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00571B97 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00571B9B mov [eax], esi
    CallAt(c, 0x0012ED10, 0x00571BA2);  // 00571B9D call 0x0012ED10
    c.esp = c.esp + 0x4u;  // 00571BA2 add esp, 0x04
    Push(c, 0x8058ECu);  // 00571BA5 push 0x8058EC
    c.ecx = c.esp + 0x14u;  // 00571BAA lea ecx, [esp+0x14]
    W32(c.eax, c.edi);  // 00571BAE mov [eax], edi
    CallAt(c, 0x0011EB50, 0x00571BB5);  // 00571BB0 call 0x0011EB50
    Push(c, c.esi);  // 00571BB5 push esi
    W32(c.esp + 0x54u, 0xBu);  // 00571BB6 mov dword ptr [esp+0x54], 0x0B
    CallAt(c, 0x0011DB20, 0x00571BC3);  // 00571BBE call 0x0011DB20
    c.ebp = c.eax;  // 00571BC3 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 00571BC5 add esp, 0x04
    if (c.ebp == 0) {  // 00571BCA jnz 0x00571BD1
        c.ebp = 0x922E94u;  // 00571BCC mov ebp, 0x922E94
    }
    Push(c, 0x36B205u);  // 00571BD1 push 0x36B205
    c.ecx = c.ebp;  // 00571BD6 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x00571BDD);  // 00571BD8 call 0x0011DB70
    if (c.eax == 0) {  // 00571BDF jnz 0x00571BEE
        Push(c, c.eax);  // 00571BE1 push eax
        Push(c, 0x36B205u);  // 00571BE2 push 0x36B205
        c.ecx = c.ebp;  // 00571BE7 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x00571BEE);  // 00571BE9 call 0x0011EA10
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 00571BEE movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.eax);  // 00571BF6 mov eax, [eax]
    c.ecx = c.esp + 0x10u;  // 00571BF8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00571BFC push ecx
    c.edx = c.esp + 0x40u;  // 00571BFD lea edx, [esp+0x40]
    Push(c, c.edx);  // 00571C01 push edx
    Push(c, c.eax);  // 00571C02 push eax
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00571C03 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00571C09 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00571C0F movss [esp+0x50], xmm0
    CallAt(c, R32(0x92261Cu), 0x00571C1B);  // 00571C15 call [0x0092261C]
    c.ecx = R32(c.esp + 0x4Cu);  // 00571C1B mov ecx, [esp+0x4C]
    c.eax = R32(c.esp + 0x48u);  // 00571C1F mov eax, [esp+0x48]
    c.edx = R32(c.esp + 0x50u);  // 00571C23 mov edx, [esp+0x50]
    W32(c.esp + 0x34u, c.ecx);  // 00571C27 mov [esp+0x34], ecx
    c.esp = c.esp + 0xCu;  // 00571C2B add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00571C2E lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.eax);  // 00571C32 mov [esp+0x24], eax
    W32(c.esp + 0x2Cu, c.edx);  // 00571C36 mov [esp+0x2C], edx
    W32(c.esp + 0x50u, c.ebx);  // 00571C3A mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x00571C43);  // 00571C3E call 0x0011D640
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 00571C43 movss xmm1, dword ptr [esp+0x24]
    LoadSS(c, 0, R32(0x922EB8u));  // 00571C49 movss xmm0, dword ptr [0x00922EB8]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00571C54 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00571CE6;  // 00571C58 jp 0x00571CE6
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 00571C5E movss xmm1, dword ptr [esp+0x28]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00571C67 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00571CE6;  // 00571C6B jp 0x00571CE6
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 00571C6D movss xmm1, dword ptr [esp+0x2C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00571C76 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00571CE6;  // 00571C7A jp 0x00571CE6
    Push(c, c.esi);  // 00571C7C push esi
    CallAt(c, 0x0011DB20, 0x00571C82);  // 00571C7D call 0x0011DB20
    c.ebp = c.eax;  // 00571C82 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 00571C84 add esp, 0x04
    if (c.ebp == 0) {  // 00571C89 jnz 0x00571C90
        c.ebp = 0x922E94u;  // 00571C8B mov ebp, 0x922E94
    }
    Push(c, 0x6FA29A7u);  // 00571C90 push 0x6FA29A7
    c.ecx = c.ebp;  // 00571C95 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x00571C9C);  // 00571C97 call 0x0011DB70
    if (c.eax == 0) {  // 00571C9E jnz 0x00571CAD
        Push(c, c.eax);  // 00571CA0 push eax
        Push(c, 0x6FA29A7u);  // 00571CA1 push 0x6FA29A7
        c.ecx = c.ebp;  // 00571CA6 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x00571CAD);  // 00571CA8 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00571CAD mov eax, [eax]
    Push(c, c.eax);  // 00571CAF push eax
    c.ecx = c.esp + 0x40u;  // 00571CB0 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00571CB4 push ecx
    CallAt(c, R32(0x922B20u), 0x00571CBB);  // 00571CB5 call [0x00922B20]
    c.edx = R32(c.eax);  // 00571CBB mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 00571CBD mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00571CC1 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 00571CC4 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 00571CC8 mov edx, [eax+0x08]
    Push(c, 0x8058CCu);  // 00571CCB push 0x8058CC
    W32(c.esp + 0x38u, c.edx);  // 00571CD0 mov [esp+0x38], edx
    CallAt(c, 0x005B45B0, 0x00571CD9);  // 00571CD4 call 0x005B45B0
    Push(c, 0x8058ACu);  // 00571CD9 push 0x8058AC
    CallAt(c, 0x005B45B0, 0x00571CE3);  // 00571CDE call 0x005B45B0
    c.esp = c.esp + 0x10u;  // 00571CE3 add esp, 0x10
loc_00571CE6:
    c.eax = c.esp + 0x3Cu;  // 00571CE6 lea eax, [esp+0x3C]
    Push(c, c.esi);  // 00571CEA push esi
    Push(c, c.eax);  // 00571CEB push eax
    CallAt(c, R32(0x922BA0u), 0x00571CF2);  // 00571CEC call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00571CF2 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 00571CF4 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 00571CF8 mov edx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 00571CFB add esp, 0x08
    W32(c.esp + 0x34u, c.edx);  // 00571CFE mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 00571D02 mov eax, [eax+0x08]
    Push(c, 0x805898u);  // 00571D05 push 0x805898
    c.ecx = c.esp + 0x14u;  // 00571D0A lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.eax);  // 00571D0E mov [esp+0x3C], eax
    CallAt(c, 0x0011EB50, 0x00571D17);  // 00571D12 call 0x0011EB50
    c.ebx = 0xCu;  // 00571D17 mov ebx, 0x0C
    Push(c, 0x839E8Cu);  // 00571D1C push 0x839E8C
    c.ecx = c.esp + 0x1Cu;  // 00571D21 lea ecx, [esp+0x1C]
    W32(c.esp + 0x54u, c.ebx);  // 00571D25 mov [esp+0x54], ebx
    CallAt(c, 0x0011EB50, 0x00571D2E);  // 00571D29 call 0x0011EB50
    Push(c, 0x0u);  // 00571D2E push 0x00
    c.ecx = c.esp + 0x34u;  // 00571D30 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00571D34 push ecx
    c.edx = c.esp + 0x18u;  // 00571D35 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00571D39 push edx
    c.ecx = c.esp + 0x30u;  // 00571D3A lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00571D3E push ecx
    Push(c, c.eax);  // 00571D3F push eax
    W8(c.esp + 0x64u, uint8_t(0xDu));  // 00571D40 mov byte ptr [esp+0x64], 0x0D
    CallAt(c, R32(0x922304u), 0x00571D4B);  // 00571D45 call [0x00922304]
    c.esp = c.esp + 0x14u;  // 00571D4B add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00571D4E lea ecx, [esp+0x18]
    c.ebp = c.eax;  // 00571D52 mov ebp, eax
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00571D54 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00571D5D);  // 00571D58 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00571D5D lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 00571D61 mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00571D6E);  // 00571D69 call 0x0011D640
    Push(c, 0x78DA62F2u);  // 00571D6E push 0x78DA62F2
    Push(c, c.ebp);  // 00571D73 push ebp
    CallAt(c, R32(0x922584u), 0x00571D7A);  // 00571D74 call [0x00922584]
    c.eax = R32(0x921E54u);  // 00571D7A mov eax, [0x00921E54]
    c.eax = c.eax + 0x88Cu;  // 00571D7F add eax, 0x88C
    Push(c, 0x0u);  // 00571D84 push 0x00
    Push(c, c.eax);  // 00571D86 push eax
    Push(c, c.ebp);  // 00571D87 push ebp
    CallAt(c, R32(0x922548u), 0x00571D8E);  // 00571D88 call [0x00922548]
    c.esp = c.esp + 0x14u;  // 00571D8E add esp, 0x14
    Push(c, 0x8058ECu);  // 00571D91 push 0x8058EC
    c.ecx = c.esp + 0x14u;  // 00571D96 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00571D9F);  // 00571D9A call 0x0011EB50
    Push(c, c.esi);  // 00571D9F push esi
    W32(c.esp + 0x54u, 0xEu);  // 00571DA0 mov dword ptr [esp+0x54], 0x0E
    CallAt(c, 0x0011DB20, 0x00571DAD);  // 00571DA8 call 0x0011DB20
    c.ebx = c.eax;  // 00571DAD mov ebx, eax
    c.esp = c.esp + 0x4u;  // 00571DAF add esp, 0x04
    if (c.ebx == 0) {  // 00571DB4 jnz 0x00571DBB
        c.ebx = 0x922E94u;  // 00571DB6 mov ebx, 0x922E94
    }
    Push(c, 0x36B205u);  // 00571DBB push 0x36B205
    c.ecx = c.ebx;  // 00571DC0 mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x00571DC7);  // 00571DC2 call 0x0011DB70
    if (c.eax == 0) {  // 00571DC9 jnz 0x00571DD8
        Push(c, c.eax);  // 00571DCB push eax
        Push(c, 0x36B205u);  // 00571DCC push 0x36B205
        c.ecx = c.ebx;  // 00571DD1 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x00571DD8);  // 00571DD3 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00571DD8 mov eax, [eax]
    c.edx = c.esp + 0x10u;  // 00571DDA lea edx, [esp+0x10]
    Push(c, c.edx);  // 00571DDE push edx
    Push(c, c.eax);  // 00571DDF push eax
    Push(c, c.ebp);  // 00571DE0 push ebp
    CallAt(c, R32(0x9224F8u), 0x00571DE7);  // 00571DE1 call [0x009224F8]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00571DE7 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 00571DEA add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00571DED lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.ebx);  // 00571DF1 mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x00571DFA);  // 00571DF5 call 0x0011D640
    c.eax = c.esp + 0x10u;  // 00571DFA lea eax, [esp+0x10]
    Push(c, c.eax);  // 00571DFE push eax
    c.ecx = c.esp + 0x5Cu;  // 00571DFF lea ecx, [esp+0x5C]
    CallAt(c, 0x00119EF0, 0x00571E08);  // 00571E03 call 0x00119EF0
    Push(c, 0x80588Cu);  // 00571E08 push 0x80588C
    Push(c, c.eax);  // 00571E0D push eax
    c.ecx = c.esp + 0x20u;  // 00571E0E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00571E12 push ecx
    W32(c.esp + 0x5Cu, 0xFu);  // 00571E13 mov dword ptr [esp+0x5C], 0x0F
    CallAt(c, 0x0011EEC0, 0x00571E20);  // 00571E1B call 0x0011EEC0
    c.esp = c.esp + 0x8u;  // 00571E20 add esp, 0x08
    c.ecx = c.esp;  // 00571E23 mov ecx, esp
    W32(c.esp + 0x5Cu, c.esp);  // 00571E25 mov [esp+0x5C], esp
    Push(c, c.eax);  // 00571E29 push eax
    W8(c.esp + 0x58u, uint8_t(0x10u));  // 00571E2A mov byte ptr [esp+0x58], 0x10
    CallAt(c, 0x0011D5E0, 0x00571E34);  // 00571E2F call 0x0011D5E0
    Push(c, c.ebp);  // 00571E34 push ebp
    CallAt(c, R32(0x922B54u), 0x00571E3B);  // 00571E35 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00571E3B add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00571E3E lea ecx, [esp+0x18]
    W8(c.esp + 0x50u, uint8_t(0xFu));  // 00571E42 mov byte ptr [esp+0x50], 0x0F
    CallAt(c, 0x0011D640, 0x00571E4C);  // 00571E47 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00571E4C lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.ebx);  // 00571E50 mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x00571E59);  // 00571E54 call 0x0011D640
    Push(c, c.esi);  // 00571E59 push esi
    CallAt(c, 0x0011DB20, 0x00571E5F);  // 00571E5A call 0x0011DB20
    c.esi = c.eax;  // 00571E5F mov esi, eax
    c.esp = c.esp + 0x4u;  // 00571E61 add esp, 0x04
    if (c.esi == 0) {  // 00571E66 jnz 0x00571E6D
        c.esi = 0x922E94u;  // 00571E68 mov esi, 0x922E94
    }
    Push(c, 0xAF656855u);  // 00571E6D push 0xAF656855
    c.ecx = c.esi;  // 00571E72 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00571E79);  // 00571E74 call 0x0011DB70
    if (c.eax == 0) {  // 00571E7B jnz 0x00571E8A
        Push(c, c.eax);  // 00571E7D push eax
        Push(c, 0xAF656855u);  // 00571E7E push 0xAF656855
        c.ecx = c.esi;  // 00571E83 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00571E8A);  // 00571E85 call 0x0011EA10
    }
    Push(c, 0x82DCBCu);  // 00571E8A push 0x82DCBC
    c.ecx = c.esp + 0x5Cu;  // 00571E8F lea ecx, [esp+0x5C]
    W32(c.eax, c.ebp);  // 00571E93 mov [eax], ebp
    CallAt(c, 0x0011EB50, 0x00571E9A);  // 00571E95 call 0x0011EB50
    Push(c, c.ecx);  // 00571E9A push ecx
    c.edx = c.esp + 0x5Cu;  // 00571E9B lea edx, [esp+0x5C]
    c.ecx = c.esp;  // 00571E9F mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00571EA1 mov [esp+0x24], esp
    Push(c, c.edx);  // 00571EA5 push edx
    W32(c.esp + 0x58u, 0x11u);  // 00571EA6 mov dword ptr [esp+0x58], 0x11
    CallAt(c, 0x0011D5E0, 0x00571EB3);  // 00571EAE call 0x0011D5E0
    c.eax = R32(c.esp + 0x20u);  // 00571EB3 mov eax, [esp+0x20]
    Push(c, c.eax);  // 00571EB7 push eax
    CallAt(c, R32(0x922C1Cu), 0x00571EBE);  // 00571EB8 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 00571EBE add esp, 0x08
    c.ecx = c.esp + 0x58u;  // 00571EC1 lea ecx, [esp+0x58]
    W32(c.esp + 0x50u, c.ebx);  // 00571EC5 mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x00571ECE);  // 00571EC9 call 0x0011D640
    Push(c, 0x82DCBCu);  // 00571ECE push 0x82DCBC
    c.ecx = c.esp + 0x5Cu;  // 00571ED3 lea ecx, [esp+0x5C]
    CallAt(c, 0x0011EB50, 0x00571EDC);  // 00571ED7 call 0x0011EB50
    Push(c, c.ecx);  // 00571EDC push ecx
    c.edx = c.esp + 0x5Cu;  // 00571EDD lea edx, [esp+0x5C]
    c.ecx = c.esp;  // 00571EE1 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00571EE3 mov [esp+0x24], esp
    Push(c, c.edx);  // 00571EE7 push edx
    W32(c.esp + 0x58u, 0x12u);  // 00571EE8 mov dword ptr [esp+0x58], 0x12
    CallAt(c, 0x0011D5E0, 0x00571EF5);  // 00571EF0 call 0x0011D5E0
    Push(c, c.edi);  // 00571EF5 push edi
    CallAt(c, R32(0x922C1Cu), 0x00571EFC);  // 00571EF6 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 00571EFC add esp, 0x08
    c.ecx = c.esp + 0x58u;  // 00571EFF lea ecx, [esp+0x58]
    W32(c.esp + 0x50u, c.ebx);  // 00571F03 mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x00571F0C);  // 00571F07 call 0x0011D640
    Push(c, 0x82DCBCu);  // 00571F0C push 0x82DCBC
    c.ecx = c.esp + 0x18u;  // 00571F11 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00571F1A);  // 00571F15 call 0x0011EB50
    Push(c, c.ecx);  // 00571F1A push ecx
    c.eax = c.esp + 0x18u;  // 00571F1B lea eax, [esp+0x18]
    c.ecx = c.esp;  // 00571F1F mov ecx, esp
    W32(c.esp + 0x5Cu, c.esp);  // 00571F21 mov [esp+0x5C], esp
    Push(c, c.eax);  // 00571F25 push eax
    W32(c.esp + 0x58u, 0x13u);  // 00571F26 mov dword ptr [esp+0x58], 0x13
    CallAt(c, 0x0011D5E0, 0x00571F33);  // 00571F2E call 0x0011D5E0
    Push(c, c.ebp);  // 00571F33 push ebp
    CallAt(c, R32(0x922C1Cu), 0x00571F3A);  // 00571F34 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 00571F3A add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00571F3D lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.ebx);  // 00571F41 mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x00571F4A);  // 00571F45 call 0x0011D640
    c.ecx = R32(c.esp + 0x48u);  // 00571F4A mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 00571F4E pop edi
    c.esi = Pop(c);  // 00571F4F pop esi
    c.ebp = Pop(c);  // 00571F50 pop ebp
    W32(c.fs_base, c.ecx);  // 00571F51 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00571F58 pop ebx
    c.esp = c.esp + 0x44u;  // 00571F59 add esp, 0x44
    return Ret(c);  // 00571F5C ret
}

// BroLvl_liberator_SpawnScriptModels (00582B70): the texts script_model; calls ScriptString_FromText, DynArray_Resize4_PROLOGUE, DynArray_Resize, ScriptString_Release, DynArray_ReserveString_PROLOGUE, ScriptString_Copy, ScrIface_Jump9E8, KeyTable_Set; the script interface's 0x9222F0, 0x922548, 0x922B54, 0x922B94, 0x922BA4, 0x922928, 0x92216C, 0x9221A4; a loop; an SEH frame
void BroLvl_liberator_SpawnScriptModels(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00582B70 push 0xFFFFFFFF
    Push(c, 0x34CB02u);  // 00582B72 push 0x34CB02
    c.eax = R32(c.fs_base);  // 00582B77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00582B7D push eax
    W32(c.fs_base, c.esp);  // 00582B7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 00582B85 sub esp, 0x2C
    c.ecx = R32(0x921E54u);  // 00582B88 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xC30u);  // 00582B8E mov eax, [ecx+0xC30]
    Push(c, c.ebx);  // 00582B94 push ebx
    Push(c, c.ebp);  // 00582B95 push ebp
    c.edx = 0u;  // 00582B96 xor edx, edx
    Push(c, c.esi);  // 00582B98 push esi
    c.esi = 0u;  // 00582B99 xor esi, esi
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00582B9D setnle dl
    W32(c.esp + 0x1Cu, c.eax);  // 00582BA0 mov [esp+0x1C], eax
    Push(c, c.edi);  // 00582BA4 push edi
    c.eax = c.edx;  // 00582BA5 mov eax, edx
    if (c.eax == 0) goto loc_00583187;  // 00582BA9 jz 0x00583187
    c.xmm[0] = X86Xmm{};  // 00582BAF xorps xmm0, xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00582BB2 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00582BB8 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00582BBE movss [esp+0x2C], xmm0
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 00582BC4 mov byte ptr [esp+0x1C], 0x00
    c.esp = c.esp;  // 00582BC9 lea esp, [esp]
loc_00582BD0:
    Push(c, 0x83AB98u);  // 00582BD0 push 0x83AB98
    c.ecx = c.esp + 0x1Cu;  // 00582BD5 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00582BDE);  // 00582BD9 call 0x0011EB50
    W32(c.esp + 0x14u, c.eax);  // 00582BDE mov [esp+0x14], eax
    c.ebp = R32(0x921E54u);  // 00582BE2 mov ebp, [0x00921E54]
    c.eax = R32(c.ebp + 0xDE0u);  // 00582BE8 mov eax, [ebp+0xDE0]
    c.ebp = c.ebp + 0xDD8u;  // 00582BEE add ebp, 0xDD8
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x44u, 0x0u);  // 00582BF6 mov dword ptr [esp+0x44], 0x00
    if (ua >= ub) {  // 00582BFE jb 0x00582C0F
        c.eax = c.esi + 0x4u;  // 00582C00 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00582C03 push eax
        c.ecx = c.esi + 0x1u;  // 00582C04 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00582C07 push ecx
        c.ecx = c.ebp;  // 00582C08 mov ecx, ebp
        CallAt(c, 0x0045CAD0, 0x00582C0F);  // 00582C0A call 0x0045CAD0
    }
    c.ebx = R32(c.ebp);  // 00582C0F mov ebx, [ebp]
    c.ebp = R32(0x921E54u);  // 00582C12 mov ebp, [0x00921E54]
    c.eax = R32(c.ebp + 0xAF4u);  // 00582C18 mov eax, [ebp+0xAF4]
    c.ebp = c.ebp + 0xAECu;  // 00582C1E add ebp, 0xAEC
    c.edi = c.esi * 4;  // 00582C24 lea edi, [esi*4]
    c.ebx = c.ebx + c.edi;  // 00582C2B add ebx, edi
    if (c.esi >= c.eax) {  // 00582C2F jb 0x00582C40
        c.edx = c.esi + 0x4u;  // 00582C31 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00582C34 push edx
        c.eax = c.esi + 0x1u;  // 00582C35 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00582C38 push eax
        c.ecx = c.ebp;  // 00582C39 mov ecx, ebp
        CallAt(c, 0x0045CAD0, 0x00582C40);  // 00582C3B call 0x0045CAD0
    }
    c.ecx = R32(0x921E54u);  // 00582C40 mov ecx, [0x00921E54]
    c.ebp = R32(c.ebp);  // 00582C46 mov ebp, [ebp]
    c.eax = R32(c.ecx + 0x8F4u);  // 00582C49 mov eax, [ecx+0x8F4]
    c.ecx = c.ecx + 0x8ECu;  // 00582C4F add ecx, 0x8EC
    c.ebp = c.ebp + c.edi;  // 00582C55 add ebp, edi
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x10u, c.ecx);  // 00582C59 mov [esp+0x10], ecx
    if (ua >= ub) {  // 00582C5D jb 0x00582C70
        c.edx = c.esi + 0x4u;  // 00582C5F lea edx, [esi+0x04]
        Push(c, c.edx);  // 00582C62 push edx
        c.eax = c.esi + 0x1u;  // 00582C63 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00582C66 push eax
        CallAt(c, 0x0045CAD0, 0x00582C6C);  // 00582C67 call 0x0045CAD0
        c.ecx = R32(c.esp + 0x10u);  // 00582C6C mov ecx, [esp+0x10]
    }
    c.eax = R32(c.ecx);  // 00582C70 mov eax, [ecx]
    c.xmm[2].f[0] = float(int32_t(R32(c.eax + c.edi * 1)));  // 00582C72 cvtsi2ss xmm2, [eax+edi*1]
    c.xmm[0].f[0] = float(int32_t(R32(c.ebx)));  // 00582C77 cvtsi2ss xmm0, [ebx]
    c.xmm[1].f[0] = float(int32_t(R32(c.ebp)));  // 00582C7B cvtsi2ss xmm1, [ebp]
    c.eax = c.eax + c.edi;  // 00582C80 add eax, edi
    c.eax = R32(c.esp + 0x14u);  // 00582C82 mov eax, [esp+0x14]
    Push(c, 0x0u);  // 00582C86 push 0x00
    c.edx = c.esp + 0x34u;  // 00582C88 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00582C8C push edx
    Push(c, c.eax);  // 00582C8D push eax
    W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 00582C8E movss [esp+0x3C], xmm2
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 00582C94 movss [esp+0x40], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00582C9A movss [esp+0x44], xmm0
    CallAt(c, R32(0x9222F0u), 0x00582CA6);  // 00582CA0 call [0x009222F0]
    c.ebp = R32(0x921E54u);  // 00582CA6 mov ebp, [0x00921E54]
    c.ebp = c.ebp + 0xAF8u;  // 00582CAC add ebp, 0xAF8
    c.ebx = c.eax;  // 00582CB2 mov ebx, eax
    c.eax = R32(c.ebp + 0x8u);  // 00582CB4 mov eax, [ebp+0x08]
    c.esp = c.esp + 0xCu;  // 00582CB7 add esp, 0x0C
    if (c.esi >= c.eax) {  // 00582CBC jb 0x00582CCD
        c.ecx = c.esi + 0x4u;  // 00582CBE lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00582CC1 push ecx
        c.edx = c.esi + 0x1u;  // 00582CC2 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00582CC5 push edx
        c.ecx = c.ebp;  // 00582CC6 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x00582CCD);  // 00582CC8 call 0x00015A90
    }
    c.ebp = R32(c.ebp);  // 00582CCD mov ebp, [ebp]
    c.ebp = c.ebp + c.edi;  // 00582CD0 add ebp, edi
    c.ecx = c.esp + 0x18u;  // 00582CD2 lea ecx, [esp+0x18]
    W32(c.ebp, c.ebx);  // 00582CD6 mov [ebp], ebx
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00582CD9 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00582CE6);  // 00582CE1 call 0x0011D640
    c.ebx = R32(0x921E54u);  // 00582CE6 mov ebx, [0x00921E54]
    c.eax = R32(c.ebx + 0xC3Cu);  // 00582CEC mov eax, [ebx+0xC3C]
    c.ebx = c.ebx + 0xC34u;  // 00582CF2 add ebx, 0xC34
    if (c.esi >= c.eax) {  // 00582CFA jb 0x00582D0B
        c.eax = c.esi + 0x4u;  // 00582CFC lea eax, [esi+0x04]
        Push(c, c.eax);  // 00582CFF push eax
        c.ecx = c.esi + 0x1u;  // 00582D00 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00582D03 push ecx
        c.ecx = c.ebx;  // 00582D04 mov ecx, ebx
        CallAt(c, 0x0045C2E0, 0x00582D0B);  // 00582D06 call 0x0045C2E0
    }
    c.ebp = R32(0x921E54u);  // 00582D0B mov ebp, [0x00921E54]
    c.ebx = R32(c.ebx);  // 00582D11 mov ebx, [ebx]
    c.eax = R32(c.ebp + 0xB00u);  // 00582D13 mov eax, [ebp+0xB00]
    c.ebp = c.ebp + 0xAF8u;  // 00582D19 add ebp, 0xAF8
    c.ebx = c.ebx + c.edi;  // 00582D1F add ebx, edi
    if (c.esi >= c.eax) {  // 00582D23 jb 0x00582D34
        c.edx = c.esi + 0x4u;  // 00582D25 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00582D28 push edx
        c.eax = c.esi + 0x1u;  // 00582D29 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00582D2C push eax
        c.ecx = c.ebp;  // 00582D2D mov ecx, ebp
        CallAt(c, 0x00015A90, 0x00582D34);  // 00582D2F call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 00582D34 mov eax, [ebp]
    c.ecx = R32(c.eax + c.edi * 1);  // 00582D37 mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 00582D3A add eax, edi
    Push(c, 0x0u);  // 00582D3C push 0x00
    Push(c, c.ebx);  // 00582D3E push ebx
    Push(c, c.ecx);  // 00582D3F push ecx
    CallAt(c, R32(0x922548u), 0x00582D46);  // 00582D40 call [0x00922548]
    c.ebx = R32(0x921E54u);  // 00582D46 mov ebx, [0x00921E54]
    c.eax = R32(c.ebx + 0xC30u);  // 00582D4C mov eax, [ebx+0xC30]
    c.ebx = c.ebx + 0xC28u;  // 00582D52 add ebx, 0xC28
    c.esp = c.esp + 0xCu;  // 00582D58 add esp, 0x0C
    if (c.esi >= c.eax) {  // 00582D5D jb 0x00582D6E
        c.edx = c.esi + 0x4u;  // 00582D5F lea edx, [esi+0x04]
        Push(c, c.edx);  // 00582D62 push edx
        c.eax = c.esi + 0x1u;  // 00582D63 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00582D66 push eax
        c.ecx = c.ebx;  // 00582D67 mov ecx, ebx
        CallAt(c, 0x0045C2E0, 0x00582D6E);  // 00582D69 call 0x0045C2E0
    }
    c.ebp = R32(0x921E54u);  // 00582D6E mov ebp, [0x00921E54]
    c.ebx = R32(c.ebx);  // 00582D74 mov ebx, [ebx]
    c.eax = R32(c.ebp + 0xB00u);  // 00582D76 mov eax, [ebp+0xB00]
    c.ebp = c.ebp + 0xAF8u;  // 00582D7C add ebp, 0xAF8
    c.ebx = c.ebx + c.edi;  // 00582D82 add ebx, edi
    if (c.esi >= c.eax) {  // 00582D86 jb 0x00582D97
        c.ecx = c.esi + 0x4u;  // 00582D88 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00582D8B push ecx
        c.edx = c.esi + 0x1u;  // 00582D8C lea edx, [esi+0x01]
        Push(c, c.edx);  // 00582D8F push edx
        c.ecx = c.ebp;  // 00582D90 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x00582D97);  // 00582D92 call 0x00015A90
    }
    c.ebp = R32(c.ebp);  // 00582D97 mov ebp, [ebp]
    Push(c, c.ecx);  // 00582D9A push ecx
    c.ecx = c.esp;  // 00582D9B mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00582D9D mov [esp+0x18], esp
    Push(c, c.ebx);  // 00582DA1 push ebx
    c.ebp = c.ebp + c.edi;  // 00582DA2 add ebp, edi
    CallAt(c, 0x0011D5E0, 0x00582DA9);  // 00582DA4 call 0x0011D5E0
    c.eax = R32(c.ebp);  // 00582DA9 mov eax, [ebp]
    Push(c, c.eax);  // 00582DAC push eax
    CallAt(c, R32(0x922B54u), 0x00582DB3);  // 00582DAD call [0x00922B54]
    c.ebx = R32(0x921E54u);  // 00582DB3 mov ebx, [0x00921E54]
    c.eax = R32(c.ebx + 0xB00u);  // 00582DB9 mov eax, [ebx+0xB00]
    c.ebx = c.ebx + 0xAF8u;  // 00582DBF add ebx, 0xAF8
    c.esp = c.esp + 0x8u;  // 00582DC5 add esp, 0x08
    if (c.esi >= c.eax) {  // 00582DCA jb 0x00582DDB
        c.ecx = c.esi + 0x4u;  // 00582DCC lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00582DCF push ecx
        c.edx = c.esi + 0x1u;  // 00582DD0 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00582DD3 push edx
        c.ecx = c.ebx;  // 00582DD4 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00582DDB);  // 00582DD6 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00582DDB mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 00582DDD add eax, edi
    c.eax = R32(c.eax);  // 00582DDF mov eax, [eax]
    Push(c, c.eax);  // 00582DE1 push eax
    CallAt(c, 0x0011DB20, 0x00582DE7);  // 00582DE2 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00582DE7 add esp, 0x04
    if (c.eax == 0) {  // 00582DEC jnz 0x00582DF3
        c.eax = 0x922E94u;  // 00582DEE mov eax, 0x922E94
    }
    Push(c, c.esi);  // 00582DF3 push esi
    Push(c, 0xC51BB6D1u);  // 00582DF4 push 0xC51BB6D1
    c.ecx = c.eax;  // 00582DF9 mov ecx, eax
    CallAt(c, 0x0011EA10, 0x00582E00);  // 00582DFB call 0x0011EA10
    c.ebx = R32(0x921E54u);  // 00582E00 mov ebx, [0x00921E54]
    c.eax = R32(c.ebx + 0xB00u);  // 00582E06 mov eax, [ebx+0xB00]
    c.ebx = c.ebx + 0xAF8u;  // 00582E0C add ebx, 0xAF8
    if (c.esi >= c.eax) {  // 00582E14 jb 0x00582E25
        c.ecx = c.esi + 0x4u;  // 00582E16 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00582E19 push ecx
        c.edx = c.esi + 0x1u;  // 00582E1A lea edx, [esi+0x01]
        Push(c, c.edx);  // 00582E1D push edx
        c.ecx = c.ebx;  // 00582E1E mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00582E25);  // 00582E20 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00582E25 mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 00582E27 add eax, edi
    c.eax = R32(c.eax);  // 00582E29 mov eax, [eax]
    Push(c, 0xF41D0u);  // 00582E2B push 0xF41D0
    Push(c, c.eax);  // 00582E30 push eax
    CallAt(c, R32(0x922B94u), 0x00582E37);  // 00582E31 call [0x00922B94]
    c.ebx = R32(0x921E54u);  // 00582E37 mov ebx, [0x00921E54]
    c.eax = R32(c.ebx + 0xB00u);  // 00582E3D mov eax, [ebx+0xB00]
    c.ebx = c.ebx + 0xAF8u;  // 00582E43 add ebx, 0xAF8
    c.esp = c.esp + 0x8u;  // 00582E49 add esp, 0x08
    if (c.esi >= c.eax) {  // 00582E4E jb 0x00582E5F
        c.ecx = c.esi + 0x4u;  // 00582E50 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00582E53 push ecx
        c.edx = c.esi + 0x1u;  // 00582E54 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00582E57 push edx
        c.ecx = c.ebx;  // 00582E58 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00582E5F);  // 00582E5A call 0x00015A90
    }
    c.edx = R32(c.esp + 0x24u);  // 00582E5F mov edx, [esp+0x24]
    c.eax = R32(c.ebx);  // 00582E63 mov eax, [ebx]
    c.esp = c.esp - 0xCu;  // 00582E65 sub esp, 0x0C
    c.ecx = c.esp;  // 00582E68 mov ecx, esp
    W32(c.ecx, c.edx);  // 00582E6A mov [ecx], edx
    c.edx = R32(c.esp + 0x34u);  // 00582E6C mov edx, [esp+0x34]
    c.eax = c.eax + c.edi;  // 00582E70 add eax, edi
    c.eax = R32(c.eax);  // 00582E72 mov eax, [eax]
    W32(c.ecx + 0x4u, c.edx);  // 00582E74 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x38u);  // 00582E77 mov edx, [esp+0x38]
    Push(c, c.eax);  // 00582E7B push eax
    W32(c.ecx + 0x8u, c.edx);  // 00582E7C mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x00582E85);  // 00582E7F call [0x00922BA4]
    c.ebx = R32(0x921E54u);  // 00582E85 mov ebx, [0x00921E54]
    c.eax = R32(c.ebx + 0xB00u);  // 00582E8B mov eax, [ebx+0xB00]
    c.ebx = c.ebx + 0xAF8u;  // 00582E91 add ebx, 0xAF8
    c.esp = c.esp + 0x10u;  // 00582E97 add esp, 0x10
    if (c.esi >= c.eax) {  // 00582E9C jb 0x00582EAD
        c.ecx = c.esi + 0x4u;  // 00582E9E lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00582EA1 push ecx
        c.edx = c.esi + 0x1u;  // 00582EA2 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00582EA5 push edx
        c.ecx = c.ebx;  // 00582EA6 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00582EAD);  // 00582EA8 call 0x00015A90
    }
    c.ebx = R32(c.ebx);  // 00582EAD mov ebx, [ebx]
    c.eax = R32(c.ebx + c.edi * 1);  // 00582EAF mov eax, [ebx+edi*1]
    c.ebx = c.ebx + c.edi;  // 00582EB2 add ebx, edi
    Push(c, c.eax);  // 00582EB4 push eax
    CallAt(c, 0x0011DB20, 0x00582EBA);  // 00582EB5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00582EBA add esp, 0x04
    if (c.eax == 0) {  // 00582EBF jnz 0x00582EC6
        c.eax = 0x922E94u;  // 00582EC1 mov eax, 0x922E94
    }
    Push(c, 0x0u);  // 00582EC6 push 0x00
    Push(c, 0x35AAF3u);  // 00582EC8 push 0x35AAF3
    c.ecx = c.eax;  // 00582ECD mov ecx, eax
    CallAt(c, 0x0011EA10, 0x00582ED4);  // 00582ECF call 0x0011EA10
    c.ebx = R32(0x921E54u);  // 00582ED4 mov ebx, [0x00921E54]
    c.eax = R32(c.ebx + 0xB00u);  // 00582EDA mov eax, [ebx+0xB00]
    c.ebx = c.ebx + 0xAF8u;  // 00582EE0 add ebx, 0xAF8
    if (c.esi >= c.eax) {  // 00582EE8 jb 0x00582EF9
        c.ecx = c.esi + 0x4u;  // 00582EEA lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00582EED push ecx
        c.edx = c.esi + 0x1u;  // 00582EEE lea edx, [esi+0x01]
        Push(c, c.edx);  // 00582EF1 push edx
        c.ecx = c.ebx;  // 00582EF2 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00582EF9);  // 00582EF4 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00582EF9 mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 00582EFB add eax, edi
    c.eax = R32(c.eax);  // 00582EFD mov eax, [eax]
    Push(c, c.eax);  // 00582EFF push eax
    CallAt(c, 0x0011DB20, 0x00582F05);  // 00582F00 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00582F05 add esp, 0x04
    if (c.eax == 0) {  // 00582F0A jnz 0x00582F11
        c.eax = 0x922E94u;  // 00582F0C mov eax, 0x922E94
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 00582F11 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00582F15 push ecx
    Push(c, 0xE62840C4u);  // 00582F16 push 0xE62840C4
    c.ecx = c.eax;  // 00582F1B mov ecx, eax
    CallAt(c, 0x0011EA10, 0x00582F22);  // 00582F1D call 0x0011EA10
    if (c.esi != 0) goto loc_00582F81;  // 00582F24 jnz 0x00582F81
    c.ebx = R32(0x921E54u);  // 00582F26 mov ebx, [0x00921E54]
    c.eax = R32(c.ebx + 0xB00u);  // 00582F2C mov eax, [ebx+0xB00]
    c.ebx = c.ebx + 0xAF8u;  // 00582F32 add ebx, 0xAF8
    if (int32_t(c.eax) == 0) {  // 00582F3A jnbe 0x00582F47
        Push(c, 0x4u);  // 00582F3C push 0x04
        Push(c, 0x1u);  // 00582F3E push 0x01
        c.ecx = c.ebx;  // 00582F40 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00582F47);  // 00582F42 call 0x00015A90
    }
    c.ebx = R32(c.ebx);  // 00582F47 mov ebx, [ebx]
    c.ebx = R32(c.ebx);  // 00582F49 mov ebx, [ebx]
    Push(c, 0xCu);  // 00582F4B push 0x0C
    CallAt(c, R32(0x922928u), 0x00582F53);  // 00582F4D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00582F53 add esp, 0x04
    if (c.eax != 0) {  // 00582F58 jz 0x00582F6C
        W32(c.eax, 0x7F5BA0u);  // 00582F5A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5776D0u);  // 00582F60 mov dword ptr [eax+0x04], 0x5776D0
        W32(c.eax + 0x8u, c.ebx);  // 00582F67 mov [eax+0x08], ebx
        goto loc_00582F6E;  // 00582F6A jmp 0x00582F6E
    }
    c.eax = 0u;  // 00582F6C xor eax, eax
loc_00582F6E:
    Push(c, 0x0u);  // 00582F6E push 0x00
    Push(c, c.eax);  // 00582F70 push eax
    Push(c, c.ebx);  // 00582F71 push ebx
    Push(c, 0x0u);  // 00582F72 push 0x00
    Push(c, 0x0u);  // 00582F74 push 0x00
    Push(c, 0x0u);  // 00582F76 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00582F7E);  // 00582F78 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00582F7E add esp, 0x18
loc_00582F81:
    c.eax = R32(0x921E54u);  // 00582F81 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00582F88 jz 0x00582F8F
        c.ebp = c.eax + 0x4u;  // 00582F8A lea ebp, [eax+0x04]
        goto loc_00582F91;  // 00582F8D jmp 0x00582F91
    }
    c.ebp = 0u;  // 00582F8F xor ebp, ebp
loc_00582F91:
    c.ebx = c.eax + 0xAF8u;  // 00582F91 lea ebx, [eax+0xAF8]
    if (c.esi >= R32(c.ebx + 0x8u)) {  // 00582F9A jb 0x00582FAB
        c.edx = c.esi + 0x4u;  // 00582F9C lea edx, [esi+0x04]
        Push(c, c.edx);  // 00582F9F push edx
        c.eax = c.esi + 0x1u;  // 00582FA0 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00582FA3 push eax
        c.ecx = c.ebx;  // 00582FA4 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00582FAB);  // 00582FA6 call 0x00015A90
    }
    c.ebx = R32(c.ebx);  // 00582FAB mov ebx, [ebx]
    c.ebp = R32(c.ebp);  // 00582FAD mov ebp, [ebp]
    Push(c, 0x10u);  // 00582FB0 push 0x10
    c.ebx = c.ebx + c.edi;  // 00582FB2 add ebx, edi
    CallAt(c, R32(0x922928u), 0x00582FBA);  // 00582FB4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00582FBA add esp, 0x04
    if (c.eax != 0) {  // 00582FBF jz 0x00582FD8
        W32(c.eax, 0x7F4A28u);  // 00582FC1 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x56CD50u);  // 00582FC7 mov dword ptr [eax+0x04], 0x56CD50
        W32(c.eax + 0x8u, c.ebp);  // 00582FCE mov [eax+0x08], ebp
        c.ecx = R32(c.ebx);  // 00582FD1 mov ecx, [ebx]
        W32(c.eax + 0xCu, c.ecx);  // 00582FD3 mov [eax+0x0C], ecx
        goto loc_00582FDA;  // 00582FD6 jmp 0x00582FDA
    }
    c.eax = 0u;  // 00582FD8 xor eax, eax
loc_00582FDA:
    Push(c, 0x0u);  // 00582FDA push 0x00
    Push(c, c.eax);  // 00582FDC push eax
    Push(c, c.ebp);  // 00582FDD push ebp
    Push(c, 0x0u);  // 00582FDE push 0x00
    Push(c, 0x0u);  // 00582FE0 push 0x00
    Push(c, 0x0u);  // 00582FE2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00582FEA);  // 00582FE4 call [0x0092216C]
    c.ebx = R32(0x921E54u);  // 00582FEA mov ebx, [0x00921E54]
    c.eax = R32(c.ebx + 0xB00u);  // 00582FF0 mov eax, [ebx+0xB00]
    c.ebx = c.ebx + 0xAF8u;  // 00582FF6 add ebx, 0xAF8
    c.esp = c.esp + 0x18u;  // 00582FFC add esp, 0x18
    if (c.esi >= c.eax) {  // 00583001 jb 0x00583012
        c.edx = c.esi + 0x4u;  // 00583003 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00583006 push edx
        c.eax = c.esi + 0x1u;  // 00583007 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0058300A push eax
        c.ecx = c.ebx;  // 0058300B mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00583012);  // 0058300D call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00583012 mov eax, [ebx]
    c.ebx = R32(c.eax + c.edi * 1);  // 00583014 mov ebx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 00583017 add eax, edi
    Push(c, 0xCu);  // 00583019 push 0x0C
    CallAt(c, R32(0x922928u), 0x00583021);  // 0058301B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00583021 add esp, 0x04
    if (c.eax != 0) {  // 00583026 jz 0x0058303A
        W32(c.eax, 0x7F5BA0u);  // 00583028 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56CEA0u);  // 0058302E mov dword ptr [eax+0x04], 0x56CEA0
        W32(c.eax + 0x8u, c.ebx);  // 00583035 mov [eax+0x08], ebx
        goto loc_0058303C;  // 00583038 jmp 0x0058303C
    }
    c.eax = 0u;  // 0058303A xor eax, eax
loc_0058303C:
    Push(c, 0x0u);  // 0058303C push 0x00
    Push(c, c.eax);  // 0058303E push eax
    Push(c, c.ebx);  // 0058303F push ebx
    Push(c, 0x0u);  // 00583040 push 0x00
    Push(c, 0x0u);  // 00583042 push 0x00
    Push(c, 0x0u);  // 00583044 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0058304C);  // 00583046 call [0x0092216C]
    c.ebx = R32(0x921E54u);  // 0058304C mov ebx, [0x00921E54]
    c.eax = R32(c.ebx + 0xB00u);  // 00583052 mov eax, [ebx+0xB00]
    c.ebx = c.ebx + 0xAF8u;  // 00583058 add ebx, 0xAF8
    c.esp = c.esp + 0x18u;  // 0058305E add esp, 0x18
    if (c.esi >= c.eax) {  // 00583063 jb 0x00583074
        c.ecx = c.esi + 0x4u;  // 00583065 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00583068 push ecx
        c.edx = c.esi + 0x1u;  // 00583069 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0058306C push edx
        c.ecx = c.ebx;  // 0058306D mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00583074);  // 0058306F call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00583074 mov eax, [ebx]
    c.ebx = R32(c.eax + c.edi * 1);  // 00583076 mov ebx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 00583079 add eax, edi
    Push(c, 0xCu);  // 0058307B push 0x0C
    CallAt(c, R32(0x922928u), 0x00583083);  // 0058307D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00583083 add esp, 0x04
    if (c.eax != 0) {  // 00583088 jz 0x0058309C
        W32(c.eax, 0x7F5BA0u);  // 0058308A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56D290u);  // 00583090 mov dword ptr [eax+0x04], 0x56D290
        W32(c.eax + 0x8u, c.ebx);  // 00583097 mov [eax+0x08], ebx
        goto loc_0058309E;  // 0058309A jmp 0x0058309E
    }
    c.eax = 0u;  // 0058309C xor eax, eax
loc_0058309E:
    Push(c, 0x0u);  // 0058309E push 0x00
    Push(c, c.eax);  // 005830A0 push eax
    Push(c, c.ebx);  // 005830A1 push ebx
    Push(c, 0x0u);  // 005830A2 push 0x00
    Push(c, 0x0u);  // 005830A4 push 0x00
    Push(c, 0x0u);  // 005830A6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005830AE);  // 005830A8 call [0x0092216C]
    c.ebx = R32(0x921E54u);  // 005830AE mov ebx, [0x00921E54]
    c.eax = R32(c.ebx + 0xB00u);  // 005830B4 mov eax, [ebx+0xB00]
    c.ebx = c.ebx + 0xAF8u;  // 005830BA add ebx, 0xAF8
    c.esp = c.esp + 0x18u;  // 005830C0 add esp, 0x18
    if (c.esi >= c.eax) {  // 005830C5 jb 0x005830D6
        c.eax = c.esi + 0x4u;  // 005830C7 lea eax, [esi+0x04]
        Push(c, c.eax);  // 005830CA push eax
        c.ecx = c.esi + 0x1u;  // 005830CB lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 005830CE push ecx
        c.ecx = c.ebx;  // 005830CF mov ecx, ebx
        CallAt(c, 0x00015A90, 0x005830D6);  // 005830D1 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 005830D6 mov eax, [ebx]
    c.ebx = R32(c.eax + c.edi * 1);  // 005830D8 mov ebx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 005830DB add eax, edi
    Push(c, 0xCu);  // 005830DD push 0x0C
    CallAt(c, R32(0x922928u), 0x005830E5);  // 005830DF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005830E5 add esp, 0x04
    if (c.eax != 0) {  // 005830EA jz 0x005830FE
        W32(c.eax, 0x7F5BA0u);  // 005830EC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56D790u);  // 005830F2 mov dword ptr [eax+0x04], 0x56D790
        W32(c.eax + 0x8u, c.ebx);  // 005830F9 mov [eax+0x08], ebx
        goto loc_00583100;  // 005830FC jmp 0x00583100
    }
    c.eax = 0u;  // 005830FE xor eax, eax
loc_00583100:
    Push(c, 0x0u);  // 00583100 push 0x00
    Push(c, c.eax);  // 00583102 push eax
    Push(c, c.ebx);  // 00583103 push ebx
    Push(c, 0x0u);  // 00583104 push 0x00
    Push(c, 0x0u);  // 00583106 push 0x00
    Push(c, 0x0u);  // 00583108 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00583110);  // 0058310A call [0x0092216C]
    c.ebx = R32(0x921E54u);  // 00583110 mov ebx, [0x00921E54]
    c.eax = R32(c.ebx + 0xB00u);  // 00583116 mov eax, [ebx+0xB00]
    c.ebx = c.ebx + 0xAF8u;  // 0058311C add ebx, 0xAF8
    c.esp = c.esp + 0x18u;  // 00583122 add esp, 0x18
    if (c.esi >= c.eax) {  // 00583127 jb 0x00583138
        c.edx = c.esi + 0x4u;  // 00583129 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0058312C push edx
        c.eax = c.esi + 0x1u;  // 0058312D lea eax, [esi+0x01]
        Push(c, c.eax);  // 00583130 push eax
        c.ecx = c.ebx;  // 00583131 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00583138);  // 00583133 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00583138 mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 0058313A add eax, edi
    c.edi = R32(c.eax);  // 0058313C mov edi, [eax]
    Push(c, 0xCu);  // 0058313E push 0x0C
    CallAt(c, R32(0x922928u), 0x00583146);  // 00583140 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00583146 add esp, 0x04
    if (c.eax != 0) {  // 0058314B jz 0x0058315F
        W32(c.eax, 0x7F5BA0u);  // 0058314D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56DC70u);  // 00583153 mov dword ptr [eax+0x04], 0x56DC70
        W32(c.eax + 0x8u, c.edi);  // 0058315A mov [eax+0x08], edi
        goto loc_00583161;  // 0058315D jmp 0x00583161
    }
    c.eax = 0u;  // 0058315F xor eax, eax
loc_00583161:
    Push(c, 0x0u);  // 00583161 push 0x00
    Push(c, c.eax);  // 00583163 push eax
    Push(c, c.edi);  // 00583164 push edi
    Push(c, 0x0u);  // 00583165 push 0x00
    Push(c, 0x0u);  // 00583167 push 0x00
    Push(c, 0x0u);  // 00583169 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00583171);  // 0058316B call [0x0092216C]
    c.eax = R32(c.esp + 0x38u);  // 00583171 mov eax, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 00583175 add esp, 0x18
    c.esi = c.esi + 1u;  // 00583178 inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_00582BD0;  // 0058317B jl 0x00582BD0
    c.ecx = R32(0x921E54u);  // 00583181 mov ecx, [0x00921E54]
loc_00583187:
    if (c.ecx != 0) {  // 00583189 jz 0x00583190
        c.eax = c.ecx + 0x4u;  // 0058318B lea eax, [ecx+0x04]
        goto loc_00583192;  // 0058318E jmp 0x00583192
    }
    c.eax = 0u;  // 00583190 xor eax, eax
loc_00583192:
    c.ecx = R32(c.eax);  // 00583192 mov ecx, [eax]
    Push(c, 0xE0FFAFE0u);  // 00583194 push 0xE0FFAFE0
    Push(c, c.ecx);  // 00583199 push ecx
    CallAt(c, R32(0x9221A4u), 0x005831A0);  // 0058319A call [0x009221A4]
    c.ecx = R32(c.esp + 0x44u);  // 005831A0 mov ecx, [esp+0x44]
    c.esp = c.esp + 0x8u;  // 005831A4 add esp, 0x08
    c.edi = Pop(c);  // 005831A7 pop edi
    c.esi = Pop(c);  // 005831A8 pop esi
    c.ebp = Pop(c);  // 005831A9 pop ebp
    W32(c.fs_base, c.ecx);  // 005831AA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005831B1 pop ebx
    c.esp = c.esp + 0x38u;  // 005831B2 add esp, 0x38
    return Ret(c);  // 005831B5 ret
}

// BroLvl_liberator_ReadStringArgs (00588E70): reads the script string arguments into an array; calls ScrValue_GetString267C, DynArray_ReserveString_PROLOGUE, ScriptString_Assign, ScriptString_Release, DynArray_Resize; the script interface's 0x922928, 0x92216C; an SEH frame
void BroLvl_liberator_ReadStringArgs(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00588E70 push 0xFFFFFFFF
    Push(c, 0x34CD91u);  // 00588E72 push 0x34CD91
    c.eax = R32(c.fs_base);  // 00588E77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00588E7D push eax
    W32(c.fs_base, c.esp);  // 00588E7E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00588E85 push ecx
    c.eax = R32(0x921E54u);  // 00588E86 mov eax, [0x00921E54]
    Push(c, c.ebx);  // 00588E8B push ebx
    Push(c, c.esi);  // 00588E8C push esi
    Push(c, c.edi);  // 00588E8D push edi
    c.ecx = c.esp + 0xCu;  // 00588E8E lea ecx, [esp+0x0C]
    Push(c, 0x244BA5CCu);  // 00588E92 push 0x244BA5CC
    c.ebx = 0u;  // 00588E97 xor ebx, ebx
    Push(c, c.ecx);  // 00588E99 push ecx
    W32(c.eax + 0xBD8u, c.ebx);  // 00588E9A mov [eax+0xBD8], ebx
    CallAt(c, 0x0011A560, 0x00588EA5);  // 00588EA0 call 0x0011A560
    c.esp = c.esp + 0x8u;  // 00588EA5 add esp, 0x08
    c.edi = c.eax;  // 00588EA8 mov edi, eax
    c.esi = R32(0x921E54u);  // 00588EAA mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x880u);  // 00588EB0 mov eax, [esi+0x880]
    c.esi = c.esi + 0x878u;  // 00588EB6 add esi, 0x878
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x18u, c.ebx);  // 00588EBE mov [esp+0x18], ebx
    if (ua <= ub) {  // 00588EC2 jnbe 0x00588ECF
        Push(c, 0x4u);  // 00588EC4 push 0x04
        Push(c, 0x1u);  // 00588EC6 push 0x01
        c.ecx = c.esi;  // 00588EC8 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00588ECF);  // 00588ECA call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 00588ECF mov ecx, [esi]
    Push(c, c.edi);  // 00588ED1 push edi
    CallAt(c, 0x0011D600, 0x00588ED7);  // 00588ED2 call 0x0011D600
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00588ED7 or ebx, 0xFFFFFFFF
    c.ecx = c.esp + 0xCu;  // 00588EDA lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.ebx);  // 00588EDE mov [esp+0x18], ebx
    CallAt(c, 0x0011D640, 0x00588EE7);  // 00588EE2 call 0x0011D640
    c.edx = c.esp + 0xCu;  // 00588EE7 lea edx, [esp+0x0C]
    Push(c, 0x244BA5CDu);  // 00588EEB push 0x244BA5CD
    Push(c, c.edx);  // 00588EF0 push edx
    CallAt(c, 0x0011A560, 0x00588EF6);  // 00588EF1 call 0x0011A560
    c.esp = c.esp + 0x8u;  // 00588EF6 add esp, 0x08
    c.edi = c.eax;  // 00588EF9 mov edi, eax
    c.esi = R32(0x921E54u);  // 00588EFB mov esi, [0x00921E54]
    c.ecx = R32(c.esi + 0x880u);  // 00588F01 mov ecx, [esi+0x880]
    c.esi = c.esi + 0x878u;  // 00588F07 add esi, 0x878
    c.eax = 0x1u;  // 00588F0D mov eax, 0x01
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 00588F14 mov [esp+0x18], eax
    if (ua <= ub) {  // 00588F18 jnbe 0x00588F25
        Push(c, 0x5u);  // 00588F1A push 0x05
        Push(c, 0x2u);  // 00588F1C push 0x02
        c.ecx = c.esi;  // 00588F1E mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00588F25);  // 00588F20 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 00588F25 mov ecx, [esi]
    c.ecx = c.ecx + 0x4u;  // 00588F27 add ecx, 0x04
    Push(c, c.edi);  // 00588F2A push edi
    CallAt(c, 0x0011D600, 0x00588F30);  // 00588F2B call 0x0011D600
    c.ecx = c.esp + 0xCu;  // 00588F30 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.ebx);  // 00588F34 mov [esp+0x18], ebx
    CallAt(c, 0x0011D640, 0x00588F3D);  // 00588F38 call 0x0011D640
    c.eax = c.esp + 0xCu;  // 00588F3D lea eax, [esp+0x0C]
    Push(c, 0x244BA5CEu);  // 00588F41 push 0x244BA5CE
    Push(c, c.eax);  // 00588F46 push eax
    CallAt(c, 0x0011A560, 0x00588F4C);  // 00588F47 call 0x0011A560
    c.esp = c.esp + 0x8u;  // 00588F4C add esp, 0x08
    c.edi = c.eax;  // 00588F4F mov edi, eax
    c.esi = R32(0x921E54u);  // 00588F51 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x880u);  // 00588F57 mov eax, [esi+0x880]
    c.esi = c.esi + 0x878u;  // 00588F5D add esi, 0x878
    ua = c.eax; ub = 0x2u;
    W32(c.esp + 0x18u, 0x2u);  // 00588F66 mov dword ptr [esp+0x18], 0x02
    if (ua <= ub) {  // 00588F6E jnbe 0x00588F7B
        Push(c, 0x6u);  // 00588F70 push 0x06
        Push(c, 0x3u);  // 00588F72 push 0x03
        c.ecx = c.esi;  // 00588F74 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00588F7B);  // 00588F76 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 00588F7B mov ecx, [esi]
    c.ecx = c.ecx + 0x8u;  // 00588F7D add ecx, 0x08
    Push(c, c.edi);  // 00588F80 push edi
    CallAt(c, 0x0011D600, 0x00588F86);  // 00588F81 call 0x0011D600
    c.ecx = c.esp + 0xCu;  // 00588F86 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.ebx);  // 00588F8A mov [esp+0x18], ebx
    CallAt(c, 0x0011D640, 0x00588F93);  // 00588F8E call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00588F93 lea ecx, [esp+0x0C]
    Push(c, 0x244BA5CFu);  // 00588F97 push 0x244BA5CF
    Push(c, c.ecx);  // 00588F9C push ecx
    CallAt(c, 0x0011A560, 0x00588FA2);  // 00588F9D call 0x0011A560
    c.esp = c.esp + 0x8u;  // 00588FA2 add esp, 0x08
    c.edi = c.eax;  // 00588FA5 mov edi, eax
    c.esi = R32(0x921E54u);  // 00588FA7 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x880u);  // 00588FAD mov eax, [esi+0x880]
    c.esi = c.esi + 0x878u;  // 00588FB3 add esi, 0x878
    ua = c.eax; ub = 0x3u;
    W32(c.esp + 0x18u, 0x3u);  // 00588FBC mov dword ptr [esp+0x18], 0x03
    if (ua <= ub) {  // 00588FC4 jnbe 0x00588FD1
        Push(c, 0x7u);  // 00588FC6 push 0x07
        Push(c, 0x4u);  // 00588FC8 push 0x04
        c.ecx = c.esi;  // 00588FCA mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00588FD1);  // 00588FCC call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 00588FD1 mov ecx, [esi]
    c.ecx = c.ecx + 0xCu;  // 00588FD3 add ecx, 0x0C
    Push(c, c.edi);  // 00588FD6 push edi
    CallAt(c, 0x0011D600, 0x00588FDC);  // 00588FD7 call 0x0011D600
    c.ecx = c.esp + 0xCu;  // 00588FDC lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.ebx);  // 00588FE0 mov [esp+0x18], ebx
    CallAt(c, 0x0011D640, 0x00588FE9);  // 00588FE4 call 0x0011D640
    c.edx = c.esp + 0xCu;  // 00588FE9 lea edx, [esp+0x0C]
    Push(c, 0x244BA5C8u);  // 00588FED push 0x244BA5C8
    Push(c, c.edx);  // 00588FF2 push edx
    CallAt(c, 0x0011A560, 0x00588FF8);  // 00588FF3 call 0x0011A560
    c.esp = c.esp + 0x8u;  // 00588FF8 add esp, 0x08
    c.edi = c.eax;  // 00588FFB mov edi, eax
    c.esi = R32(0x921E54u);  // 00588FFD mov esi, [0x00921E54]
    c.ecx = R32(c.esi + 0x880u);  // 00589003 mov ecx, [esi+0x880]
    c.esi = c.esi + 0x878u;  // 00589009 add esi, 0x878
    c.eax = 0x4u;  // 0058900F mov eax, 0x04
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 00589016 mov [esp+0x18], eax
    if (ua <= ub) {  // 0058901A jnbe 0x00589027
        Push(c, 0x8u);  // 0058901C push 0x08
        Push(c, 0x5u);  // 0058901E push 0x05
        c.ecx = c.esi;  // 00589020 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00589027);  // 00589022 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 00589027 mov ecx, [esi]
    c.ecx = c.ecx + 0x10u;  // 00589029 add ecx, 0x10
    Push(c, c.edi);  // 0058902C push edi
    CallAt(c, 0x0011D600, 0x00589032);  // 0058902D call 0x0011D600
    c.ecx = c.esp + 0xCu;  // 00589032 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.ebx);  // 00589036 mov [esp+0x18], ebx
    CallAt(c, 0x0011D640, 0x0058903F);  // 0058903A call 0x0011D640
    c.eax = c.esp + 0xCu;  // 0058903F lea eax, [esp+0x0C]
    Push(c, 0x244BA5C9u);  // 00589043 push 0x244BA5C9
    Push(c, c.eax);  // 00589048 push eax
    CallAt(c, 0x0011A560, 0x0058904E);  // 00589049 call 0x0011A560
    c.esp = c.esp + 0x8u;  // 0058904E add esp, 0x08
    c.edi = c.eax;  // 00589051 mov edi, eax
    c.esi = R32(0x921E54u);  // 00589053 mov esi, [0x00921E54]
    c.ecx = R32(c.esi + 0x880u);  // 00589059 mov ecx, [esi+0x880]
    c.esi = c.esi + 0x878u;  // 0058905F add esi, 0x878
    c.eax = 0x5u;  // 00589065 mov eax, 0x05
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 0058906C mov [esp+0x18], eax
    if (ua <= ub) {  // 00589070 jnbe 0x0058907D
        Push(c, 0x9u);  // 00589072 push 0x09
        Push(c, 0x6u);  // 00589074 push 0x06
        c.ecx = c.esi;  // 00589076 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0058907D);  // 00589078 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0058907D mov ecx, [esi]
    c.ecx = c.ecx + 0x14u;  // 0058907F add ecx, 0x14
    Push(c, c.edi);  // 00589082 push edi
    CallAt(c, 0x0011D600, 0x00589088);  // 00589083 call 0x0011D600
    c.ecx = c.esp + 0xCu;  // 00589088 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.ebx);  // 0058908C mov [esp+0x18], ebx
    CallAt(c, 0x0011D640, 0x00589095);  // 00589090 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00589095 lea ecx, [esp+0x0C]
    Push(c, 0x244BA5CAu);  // 00589099 push 0x244BA5CA
    Push(c, c.ecx);  // 0058909E push ecx
    CallAt(c, 0x0011A560, 0x005890A4);  // 0058909F call 0x0011A560
    c.esp = c.esp + 0x8u;  // 005890A4 add esp, 0x08
    c.edi = c.eax;  // 005890A7 mov edi, eax
    c.esi = R32(0x921E54u);  // 005890A9 mov esi, [0x00921E54]
    c.ecx = R32(c.esi + 0x880u);  // 005890AF mov ecx, [esi+0x880]
    c.esi = c.esi + 0x878u;  // 005890B5 add esi, 0x878
    c.eax = 0x6u;  // 005890BB mov eax, 0x06
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 005890C2 mov [esp+0x18], eax
    if (ua <= ub) {  // 005890C6 jnbe 0x005890D3
        Push(c, 0xAu);  // 005890C8 push 0x0A
        Push(c, 0x7u);  // 005890CA push 0x07
        c.ecx = c.esi;  // 005890CC mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005890D3);  // 005890CE call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 005890D3 mov ecx, [esi]
    c.ecx = c.ecx + 0x18u;  // 005890D5 add ecx, 0x18
    Push(c, c.edi);  // 005890D8 push edi
    CallAt(c, 0x0011D600, 0x005890DE);  // 005890D9 call 0x0011D600
    c.ecx = c.esp + 0xCu;  // 005890DE lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.ebx);  // 005890E2 mov [esp+0x18], ebx
    CallAt(c, 0x0011D640, 0x005890EB);  // 005890E6 call 0x0011D640
    c.edx = c.esp + 0xCu;  // 005890EB lea edx, [esp+0x0C]
    Push(c, 0x244BA5CBu);  // 005890EF push 0x244BA5CB
    Push(c, c.edx);  // 005890F4 push edx
    CallAt(c, 0x0011A560, 0x005890FA);  // 005890F5 call 0x0011A560
    c.esp = c.esp + 0x8u;  // 005890FA add esp, 0x08
    c.edi = c.eax;  // 005890FD mov edi, eax
    c.esi = R32(0x921E54u);  // 005890FF mov esi, [0x00921E54]
    c.ecx = R32(c.esi + 0x880u);  // 00589105 mov ecx, [esi+0x880]
    c.esi = c.esi + 0x878u;  // 0058910B add esi, 0x878
    c.eax = 0x7u;  // 00589111 mov eax, 0x07
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 00589118 mov [esp+0x18], eax
    if (ua <= ub) {  // 0058911C jnbe 0x00589129
        Push(c, 0xBu);  // 0058911E push 0x0B
        Push(c, 0x8u);  // 00589120 push 0x08
        c.ecx = c.esi;  // 00589122 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00589129);  // 00589124 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 00589129 mov ecx, [esi]
    c.ecx = c.ecx + 0x1Cu;  // 0058912B add ecx, 0x1C
    Push(c, c.edi);  // 0058912E push edi
    CallAt(c, 0x0011D600, 0x00589134);  // 0058912F call 0x0011D600
    c.ecx = c.esp + 0xCu;  // 00589134 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.ebx);  // 00589138 mov [esp+0x18], ebx
    CallAt(c, 0x0011D640, 0x00589141);  // 0058913C call 0x0011D640
    c.eax = c.esp + 0xCu;  // 00589141 lea eax, [esp+0x0C]
    Push(c, 0x244BA5C4u);  // 00589145 push 0x244BA5C4
    Push(c, c.eax);  // 0058914A push eax
    CallAt(c, 0x0011A560, 0x00589150);  // 0058914B call 0x0011A560
    c.esp = c.esp + 0x8u;  // 00589150 add esp, 0x08
    c.edi = c.eax;  // 00589153 mov edi, eax
    c.esi = R32(0x921E54u);  // 00589155 mov esi, [0x00921E54]
    c.ecx = R32(c.esi + 0x880u);  // 0058915B mov ecx, [esi+0x880]
    c.esi = c.esi + 0x878u;  // 00589161 add esi, 0x878
    c.eax = 0x8u;  // 00589167 mov eax, 0x08
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 0058916E mov [esp+0x18], eax
    if (ua <= ub) {  // 00589172 jnbe 0x0058917F
        Push(c, 0xCu);  // 00589174 push 0x0C
        Push(c, 0x9u);  // 00589176 push 0x09
        c.ecx = c.esi;  // 00589178 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0058917F);  // 0058917A call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0058917F mov ecx, [esi]
    c.ecx = c.ecx + 0x20u;  // 00589181 add ecx, 0x20
    Push(c, c.edi);  // 00589184 push edi
    CallAt(c, 0x0011D600, 0x0058918A);  // 00589185 call 0x0011D600
    c.ecx = c.esp + 0xCu;  // 0058918A lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.ebx);  // 0058918E mov [esp+0x18], ebx
    CallAt(c, 0x0011D640, 0x00589197);  // 00589192 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00589197 lea ecx, [esp+0x0C]
    Push(c, 0x244BA5C5u);  // 0058919B push 0x244BA5C5
    Push(c, c.ecx);  // 005891A0 push ecx
    CallAt(c, 0x0011A560, 0x005891A6);  // 005891A1 call 0x0011A560
    c.esp = c.esp + 0x8u;  // 005891A6 add esp, 0x08
    c.edi = c.eax;  // 005891A9 mov edi, eax
    c.esi = R32(0x921E54u);  // 005891AB mov esi, [0x00921E54]
    c.ecx = R32(c.esi + 0x880u);  // 005891B1 mov ecx, [esi+0x880]
    c.esi = c.esi + 0x878u;  // 005891B7 add esi, 0x878
    c.eax = 0x9u;  // 005891BD mov eax, 0x09
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 005891C4 mov [esp+0x18], eax
    if (ua <= ub) {  // 005891C8 jnbe 0x005891D5
        Push(c, 0xDu);  // 005891CA push 0x0D
        Push(c, 0xAu);  // 005891CC push 0x0A
        c.ecx = c.esi;  // 005891CE mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005891D5);  // 005891D0 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 005891D5 mov ecx, [esi]
    c.ecx = c.ecx + 0x24u;  // 005891D7 add ecx, 0x24
    Push(c, c.edi);  // 005891DA push edi
    CallAt(c, 0x0011D600, 0x005891E0);  // 005891DB call 0x0011D600
    c.ecx = c.esp + 0xCu;  // 005891E0 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.ebx);  // 005891E4 mov [esp+0x18], ebx
    CallAt(c, 0x0011D640, 0x005891ED);  // 005891E8 call 0x0011D640
    c.edx = c.esp + 0xCu;  // 005891ED lea edx, [esp+0x0C]
    Push(c, 0x8974B994u);  // 005891F1 push 0x8974B994
    Push(c, c.edx);  // 005891F6 push edx
    CallAt(c, 0x0011A560, 0x005891FC);  // 005891F7 call 0x0011A560
    c.esp = c.esp + 0x8u;  // 005891FC add esp, 0x08
    c.edi = c.eax;  // 005891FF mov edi, eax
    c.esi = R32(0x921E54u);  // 00589201 mov esi, [0x00921E54]
    c.ecx = R32(c.esi + 0x880u);  // 00589207 mov ecx, [esi+0x880]
    c.esi = c.esi + 0x878u;  // 0058920D add esi, 0x878
    c.eax = 0xAu;  // 00589213 mov eax, 0x0A
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 0058921A mov [esp+0x18], eax
    if (ua <= ub) {  // 0058921E jnbe 0x0058922B
        Push(c, 0xEu);  // 00589220 push 0x0E
        Push(c, 0xBu);  // 00589222 push 0x0B
        c.ecx = c.esi;  // 00589224 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0058922B);  // 00589226 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0058922B mov ecx, [esi]
    c.ecx = c.ecx + 0x28u;  // 0058922D add ecx, 0x28
    Push(c, c.edi);  // 00589230 push edi
    CallAt(c, 0x0011D600, 0x00589236);  // 00589231 call 0x0011D600
    c.ecx = c.esp + 0xCu;  // 00589236 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.ebx);  // 0058923A mov [esp+0x18], ebx
    CallAt(c, 0x0011D640, 0x00589243);  // 0058923E call 0x0011D640
    c.eax = c.esp + 0xCu;  // 00589243 lea eax, [esp+0x0C]
    Push(c, 0x8974B995u);  // 00589247 push 0x8974B995
    Push(c, c.eax);  // 0058924C push eax
    CallAt(c, 0x0011A560, 0x00589252);  // 0058924D call 0x0011A560
    c.esp = c.esp + 0x8u;  // 00589252 add esp, 0x08
    c.edi = c.eax;  // 00589255 mov edi, eax
    c.esi = R32(0x921E54u);  // 00589257 mov esi, [0x00921E54]
    c.ecx = R32(c.esi + 0x880u);  // 0058925D mov ecx, [esi+0x880]
    c.esi = c.esi + 0x878u;  // 00589263 add esi, 0x878
    c.eax = 0xBu;  // 00589269 mov eax, 0x0B
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 00589270 mov [esp+0x18], eax
    if (ua <= ub) {  // 00589274 jnbe 0x00589281
        Push(c, 0xFu);  // 00589276 push 0x0F
        Push(c, 0xCu);  // 00589278 push 0x0C
        c.ecx = c.esi;  // 0058927A mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00589281);  // 0058927C call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 00589281 mov ecx, [esi]
    c.ecx = c.ecx + 0x2Cu;  // 00589283 add ecx, 0x2C
    Push(c, c.edi);  // 00589286 push edi
    CallAt(c, 0x0011D600, 0x0058928C);  // 00589287 call 0x0011D600
    c.ecx = c.esp + 0xCu;  // 0058928C lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.ebx);  // 00589290 mov [esp+0x18], ebx
    CallAt(c, 0x0011D640, 0x00589299);  // 00589294 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00589299 lea ecx, [esp+0x0C]
    Push(c, 0x8974B996u);  // 0058929D push 0x8974B996
    Push(c, c.ecx);  // 005892A2 push ecx
    CallAt(c, 0x0011A560, 0x005892A8);  // 005892A3 call 0x0011A560
    c.esp = c.esp + 0x8u;  // 005892A8 add esp, 0x08
    c.edi = c.eax;  // 005892AB mov edi, eax
    c.esi = R32(0x921E54u);  // 005892AD mov esi, [0x00921E54]
    c.ecx = R32(c.esi + 0x880u);  // 005892B3 mov ecx, [esi+0x880]
    c.esi = c.esi + 0x878u;  // 005892B9 add esi, 0x878
    c.eax = 0xCu;  // 005892BF mov eax, 0x0C
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 005892C6 mov [esp+0x18], eax
    if (ua <= ub) {  // 005892CA jnbe 0x005892D7
        Push(c, 0x10u);  // 005892CC push 0x10
        Push(c, 0xDu);  // 005892CE push 0x0D
        c.ecx = c.esi;  // 005892D0 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005892D7);  // 005892D2 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 005892D7 mov ecx, [esi]
    c.ecx = c.ecx + 0x30u;  // 005892D9 add ecx, 0x30
    Push(c, c.edi);  // 005892DC push edi
    CallAt(c, 0x0011D600, 0x005892E2);  // 005892DD call 0x0011D600
    c.ecx = c.esp + 0xCu;  // 005892E2 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.ebx);  // 005892E6 mov [esp+0x18], ebx
    CallAt(c, 0x0011D640, 0x005892EF);  // 005892EA call 0x0011D640
    c.edx = c.esp + 0xCu;  // 005892EF lea edx, [esp+0x0C]
    Push(c, 0x8974B997u);  // 005892F3 push 0x8974B997
    Push(c, c.edx);  // 005892F8 push edx
    CallAt(c, 0x0011A560, 0x005892FE);  // 005892F9 call 0x0011A560
    c.esp = c.esp + 0x8u;  // 005892FE add esp, 0x08
    c.edi = c.eax;  // 00589301 mov edi, eax
    c.esi = R32(0x921E54u);  // 00589303 mov esi, [0x00921E54]
    c.ecx = R32(c.esi + 0x880u);  // 00589309 mov ecx, [esi+0x880]
    c.esi = c.esi + 0x878u;  // 0058930F add esi, 0x878
    c.eax = 0xDu;  // 00589315 mov eax, 0x0D
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 0058931C mov [esp+0x18], eax
    if (ua <= ub) {  // 00589320 jnbe 0x0058932D
        Push(c, 0x11u);  // 00589322 push 0x11
        Push(c, 0xEu);  // 00589324 push 0x0E
        c.ecx = c.esi;  // 00589326 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0058932D);  // 00589328 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0058932D mov ecx, [esi]
    c.ecx = c.ecx + 0x34u;  // 0058932F add ecx, 0x34
    Push(c, c.edi);  // 00589332 push edi
    CallAt(c, 0x0011D600, 0x00589338);  // 00589333 call 0x0011D600
    c.ecx = c.esp + 0xCu;  // 00589338 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.ebx);  // 0058933C mov [esp+0x18], ebx
    CallAt(c, 0x0011D640, 0x00589345);  // 00589340 call 0x0011D640
    c.esi = R32(0x921E54u);  // 00589345 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x848u);  // 0058934B mov eax, [esi+0x848]
    c.esi = c.esi + 0x840u;  // 00589351 add esi, 0x840
    if (int32_t(c.eax) == 0) {  // 00589359 jnbe 0x00589366
        Push(c, 0x4u);  // 0058935B push 0x04
        Push(c, 0x1u);  // 0058935D push 0x01
        c.ecx = c.esi;  // 0058935F mov ecx, esi
        CallAt(c, 0x00015A90, 0x00589366);  // 00589361 call 0x00015A90
    }
    c.eax = R32(0x921E54u);  // 00589366 mov eax, [0x00921E54]
    c.esi = R32(c.esi);  // 0058936B mov esi, [esi]
    c.ecx = R32(c.eax + 0xD7Cu);  // 0058936D mov ecx, [eax+0xD7C]
    W32(c.esi, c.ecx);  // 00589373 mov [esi], ecx
    c.esi = R32(0x921E54u);  // 00589375 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x848u);  // 0058937B mov eax, [esi+0x848]
    c.esi = c.esi + 0x840u;  // 00589381 add esi, 0x840
    if (c.eax <= 0x1u) {  // 0058938A jnbe 0x00589397
        Push(c, 0x5u);  // 0058938C push 0x05
        Push(c, 0x2u);  // 0058938E push 0x02
        c.ecx = c.esi;  // 00589390 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00589397);  // 00589392 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00589397 mov eax, [esi]
    c.edx = R32(0x921E54u);  // 00589399 mov edx, [0x00921E54]
    c.ecx = R32(c.edx + 0x8E8u);  // 0058939F mov ecx, [edx+0x8E8]
    c.eax = c.eax + 0x4u;  // 005893A5 add eax, 0x04
    W32(c.eax, c.ecx);  // 005893A8 mov [eax], ecx
    c.esi = R32(0x921E54u);  // 005893AA mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x848u);  // 005893B0 mov eax, [esi+0x848]
    c.esi = c.esi + 0x840u;  // 005893B6 add esi, 0x840
    if (c.eax <= 0x2u) {  // 005893BF jnbe 0x005893CC
        Push(c, 0x6u);  // 005893C1 push 0x06
        Push(c, 0x3u);  // 005893C3 push 0x03
        c.ecx = c.esi;  // 005893C5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005893CC);  // 005893C7 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005893CC mov eax, [esi]
    c.edx = R32(0x921E54u);  // 005893CE mov edx, [0x00921E54]
    c.ecx = R32(c.edx + 0x8E8u);  // 005893D4 mov ecx, [edx+0x8E8]
    c.eax = c.eax + 0x8u;  // 005893DA add eax, 0x08
    W32(c.eax, c.ecx);  // 005893DD mov [eax], ecx
    c.esi = R32(0x921E54u);  // 005893DF mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x848u);  // 005893E5 mov eax, [esi+0x848]
    c.esi = c.esi + 0x840u;  // 005893EB add esi, 0x840
    if (c.eax <= 0x3u) {  // 005893F4 jnbe 0x00589401
        Push(c, 0x7u);  // 005893F6 push 0x07
        Push(c, 0x4u);  // 005893F8 push 0x04
        c.ecx = c.esi;  // 005893FA mov ecx, esi
        CallAt(c, 0x00015A90, 0x00589401);  // 005893FC call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00589401 mov eax, [esi]
    c.edx = R32(0x921E54u);  // 00589403 mov edx, [0x00921E54]
    c.ecx = R32(c.edx + 0xCD4u);  // 00589409 mov ecx, [edx+0xCD4]
    c.eax = c.eax + 0xCu;  // 0058940F add eax, 0x0C
    W32(c.eax, c.ecx);  // 00589412 mov [eax], ecx
    c.esi = R32(0x921E54u);  // 00589414 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x848u);  // 0058941A mov eax, [esi+0x848]
    c.esi = c.esi + 0x840u;  // 00589420 add esi, 0x840
    if (c.eax <= 0x4u) {  // 00589429 jnbe 0x00589436
        Push(c, 0x8u);  // 0058942B push 0x08
        Push(c, 0x5u);  // 0058942D push 0x05
        c.ecx = c.esi;  // 0058942F mov ecx, esi
        CallAt(c, 0x00015A90, 0x00589436);  // 00589431 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00589436 mov eax, [esi]
    c.edx = R32(0x921E54u);  // 00589438 mov edx, [0x00921E54]
    c.ecx = R32(c.edx + 0xCD4u);  // 0058943E mov ecx, [edx+0xCD4]
    c.eax = c.eax + 0x10u;  // 00589444 add eax, 0x10
    W32(c.eax, c.ecx);  // 00589447 mov [eax], ecx
    c.esi = R32(0x921E54u);  // 00589449 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x848u);  // 0058944F mov eax, [esi+0x848]
    c.esi = c.esi + 0x840u;  // 00589455 add esi, 0x840
    if (c.eax <= 0x5u) {  // 0058945E jnbe 0x0058946B
        Push(c, 0x9u);  // 00589460 push 0x09
        Push(c, 0x6u);  // 00589462 push 0x06
        c.ecx = c.esi;  // 00589464 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0058946B);  // 00589466 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0058946B mov eax, [esi]
    c.edx = R32(0x921E54u);  // 0058946D mov edx, [0x00921E54]
    c.ecx = R32(c.edx + 0xD7Cu);  // 00589473 mov ecx, [edx+0xD7C]
    c.eax = c.eax + 0x14u;  // 00589479 add eax, 0x14
    W32(c.eax, c.ecx);  // 0058947C mov [eax], ecx
    c.esi = R32(0x921E54u);  // 0058947E mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x848u);  // 00589484 mov eax, [esi+0x848]
    c.esi = c.esi + 0x840u;  // 0058948A add esi, 0x840
    if (c.eax <= 0x6u) {  // 00589493 jnbe 0x005894A0
        Push(c, 0xAu);  // 00589495 push 0x0A
        Push(c, 0x7u);  // 00589497 push 0x07
        c.ecx = c.esi;  // 00589499 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005894A0);  // 0058949B call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005894A0 mov eax, [esi]
    c.edx = R32(0x921E54u);  // 005894A2 mov edx, [0x00921E54]
    c.ecx = R32(c.edx + 0xD7Cu);  // 005894A8 mov ecx, [edx+0xD7C]
    c.eax = c.eax + 0x18u;  // 005894AE add eax, 0x18
    W32(c.eax, c.ecx);  // 005894B1 mov [eax], ecx
    c.esi = R32(0x921E54u);  // 005894B3 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x848u);  // 005894B9 mov eax, [esi+0x848]
    c.esi = c.esi + 0x840u;  // 005894BF add esi, 0x840
    if (c.eax <= 0x7u) {  // 005894C8 jnbe 0x005894D5
        Push(c, 0xBu);  // 005894CA push 0x0B
        Push(c, 0x8u);  // 005894CC push 0x08
        c.ecx = c.esi;  // 005894CE mov ecx, esi
        CallAt(c, 0x00015A90, 0x005894D5);  // 005894D0 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005894D5 mov eax, [esi]
    c.edx = R32(0x921E54u);  // 005894D7 mov edx, [0x00921E54]
    c.ecx = R32(c.edx + 0xD7Cu);  // 005894DD mov ecx, [edx+0xD7C]
    c.eax = c.eax + 0x1Cu;  // 005894E3 add eax, 0x1C
    W32(c.eax, c.ecx);  // 005894E6 mov [eax], ecx
    c.esi = R32(0x921E54u);  // 005894E8 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x848u);  // 005894EE mov eax, [esi+0x848]
    c.esi = c.esi + 0x840u;  // 005894F4 add esi, 0x840
    if (c.eax <= 0x8u) {  // 005894FD jnbe 0x0058950A
        Push(c, 0xCu);  // 005894FF push 0x0C
        Push(c, 0x9u);  // 00589501 push 0x09
        c.ecx = c.esi;  // 00589503 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0058950A);  // 00589505 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0058950A mov eax, [esi]
    c.edx = R32(0x921E54u);  // 0058950C mov edx, [0x00921E54]
    c.ecx = R32(c.edx + 0xBA4u);  // 00589512 mov ecx, [edx+0xBA4]
    c.eax = c.eax + 0x20u;  // 00589518 add eax, 0x20
    W32(c.eax, c.ecx);  // 0058951B mov [eax], ecx
    c.esi = R32(0x921E54u);  // 0058951D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x848u);  // 00589523 mov eax, [esi+0x848]
    c.esi = c.esi + 0x840u;  // 00589529 add esi, 0x840
    if (c.eax <= 0x9u) {  // 00589532 jnbe 0x0058953F
        Push(c, 0xDu);  // 00589534 push 0x0D
        Push(c, 0xAu);  // 00589536 push 0x0A
        c.ecx = c.esi;  // 00589538 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0058953F);  // 0058953A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0058953F mov eax, [esi]
    c.edx = R32(0x921E54u);  // 00589541 mov edx, [0x00921E54]
    c.ecx = R32(c.edx + 0xBA4u);  // 00589547 mov ecx, [edx+0xBA4]
    c.eax = c.eax + 0x24u;  // 0058954D add eax, 0x24
    W32(c.eax, c.ecx);  // 00589550 mov [eax], ecx
    c.esi = R32(0x921E54u);  // 00589552 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x848u);  // 00589558 mov eax, [esi+0x848]
    c.esi = c.esi + 0x840u;  // 0058955E add esi, 0x840
    if (c.eax <= 0xAu) {  // 00589567 jnbe 0x00589574
        Push(c, 0xEu);  // 00589569 push 0x0E
        Push(c, 0xBu);  // 0058956B push 0x0B
        c.ecx = c.esi;  // 0058956D mov ecx, esi
        CallAt(c, 0x00015A90, 0x00589574);  // 0058956F call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00589574 mov eax, [esi]
    c.edx = R32(0x921E54u);  // 00589576 mov edx, [0x00921E54]
    c.ecx = R32(c.edx + 0xD7Cu);  // 0058957C mov ecx, [edx+0xD7C]
    c.eax = c.eax + 0x28u;  // 00589582 add eax, 0x28
    W32(c.eax, c.ecx);  // 00589585 mov [eax], ecx
    c.esi = R32(0x921E54u);  // 00589587 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x848u);  // 0058958D mov eax, [esi+0x848]
    c.esi = c.esi + 0x840u;  // 00589593 add esi, 0x840
    if (c.eax <= 0xBu) {  // 0058959C jnbe 0x005895A9
        Push(c, 0xFu);  // 0058959E push 0x0F
        Push(c, 0xCu);  // 005895A0 push 0x0C
        c.ecx = c.esi;  // 005895A2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005895A9);  // 005895A4 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005895A9 mov eax, [esi]
    c.edx = R32(0x921E54u);  // 005895AB mov edx, [0x00921E54]
    c.ecx = R32(c.edx + 0xD7Cu);  // 005895B1 mov ecx, [edx+0xD7C]
    c.eax = c.eax + 0x2Cu;  // 005895B7 add eax, 0x2C
    W32(c.eax, c.ecx);  // 005895BA mov [eax], ecx
    c.esi = R32(0x921E54u);  // 005895BC mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x848u);  // 005895C2 mov eax, [esi+0x848]
    c.esi = c.esi + 0x840u;  // 005895C8 add esi, 0x840
    if (c.eax <= 0xCu) {  // 005895D1 jnbe 0x005895DE
        Push(c, 0x10u);  // 005895D3 push 0x10
        Push(c, 0xDu);  // 005895D5 push 0x0D
        c.ecx = c.esi;  // 005895D7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005895DE);  // 005895D9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005895DE mov eax, [esi]
    c.edx = R32(0x921E54u);  // 005895E0 mov edx, [0x00921E54]
    c.ecx = R32(c.edx + 0xCD4u);  // 005895E6 mov ecx, [edx+0xCD4]
    c.eax = c.eax + 0x30u;  // 005895EC add eax, 0x30
    W32(c.eax, c.ecx);  // 005895EF mov [eax], ecx
    c.esi = R32(0x921E54u);  // 005895F1 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x848u);  // 005895F7 mov eax, [esi+0x848]
    c.esi = c.esi + 0x840u;  // 005895FD add esi, 0x840
    if (c.eax <= 0xDu) {  // 00589606 jnbe 0x00589613
        Push(c, 0x11u);  // 00589608 push 0x11
        Push(c, 0xEu);  // 0058960A push 0x0E
        c.ecx = c.esi;  // 0058960C mov ecx, esi
        CallAt(c, 0x00015A90, 0x00589613);  // 0058960E call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00589613 mov eax, [esi]
    c.edx = R32(0x921E54u);  // 00589615 mov edx, [0x00921E54]
    c.ecx = R32(c.edx + 0xCD4u);  // 0058961B mov ecx, [edx+0xCD4]
    c.eax = c.eax + 0x34u;  // 00589621 add eax, 0x34
    W32(c.eax, c.ecx);  // 00589624 mov [eax], ecx
    c.eax = R32(0x921E54u);  // 00589626 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 0058962D jz 0x00589634
        c.eax = c.eax + 0x4u;  // 0058962F add eax, 0x04
        goto loc_00589636;  // 00589632 jmp 0x00589636
    }
    c.eax = 0u;  // 00589634 xor eax, eax
loc_00589636:
    c.esi = R32(c.eax);  // 00589636 mov esi, [eax]
    Push(c, 0xCu);  // 00589638 push 0x0C
    CallAt(c, R32(0x922928u), 0x00589640);  // 0058963A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00589640 add esp, 0x04
    if (c.eax != 0) {  // 00589645 jz 0x00589659
        W32(c.eax, 0x7F5BA0u);  // 00589647 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x57D290u);  // 0058964D mov dword ptr [eax+0x04], 0x57D290
        W32(c.eax + 0x8u, c.esi);  // 00589654 mov [eax+0x08], esi
        goto loc_0058965B;  // 00589657 jmp 0x0058965B
    }
    c.eax = 0u;  // 00589659 xor eax, eax
loc_0058965B:
    Push(c, 0x0u);  // 0058965B push 0x00
    Push(c, c.eax);  // 0058965D push eax
    Push(c, c.esi);  // 0058965E push esi
    Push(c, 0x0u);  // 0058965F push 0x00
    Push(c, 0x0u);  // 00589661 push 0x00
    Push(c, 0x0u);  // 00589663 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0058966B);  // 00589665 call [0x0092216C]
    c.ecx = R32(c.esp + 0x28u);  // 0058966B mov ecx, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 0058966F add esp, 0x18
    c.edi = Pop(c);  // 00589672 pop edi
    c.esi = Pop(c);  // 00589673 pop esi
    c.ebx = Pop(c);  // 00589674 pop ebx
    W32(c.fs_base, c.ecx);  // 00589675 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0058967C add esp, 0x10
    return Ret(c);  // 0058967F ret
}

// BroLvl_liberator_WindDamageSounds (00589680): a piece of FUN_00588e70 (+0x810); calls DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, BroLvl_liberator_PlayWindDamageSounds, ScrField_890B89DE_LIBEATOR, Scr_StartThread_ent_i_PROLOGUE; the script interface's 0x922188, 0x9221A4
void BroLvl_liberator_WindDamageSounds(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00589680 push ecx
    c.eax = R32(0x921E54u);  // 00589681 mov eax, [0x00921E54]
    ua = c.eax;
    Push(c, c.ebx);  // 00589688 push ebx
    Push(c, c.esi);  // 00589689 push esi
    Push(c, c.edi);  // 0058968A push edi
    if (ua != 0) {  // 0058968B jz 0x00589692
        c.eax = c.eax + 0x4u;  // 0058968D add eax, 0x04
        goto loc_00589694;  // 00589690 jmp 0x00589694
    }
    c.eax = 0u;  // 00589692 xor eax, eax
loc_00589694:
    c.eax = R32(c.eax);  // 00589694 mov eax, [eax]
    Push(c, 0x7D1E69EDu);  // 00589696 push 0x7D1E69ED
    Push(c, c.eax);  // 0058969B push eax
    CallAt(c, R32(0x922188u), 0x005896A2);  // 0058969C call [0x00922188]
    c.esi = R32(0x921E54u);  // 005896A2 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 005896A8 mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 005896AE add esi, 0xDB4
    c.esp = c.esp + 0x8u;  // 005896B4 add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 005896B9 jnbe 0x005896C6
        Push(c, 0x4u);  // 005896BB push 0x04
        Push(c, 0x1u);  // 005896BD push 0x01
        c.ecx = c.esi;  // 005896BF mov ecx, esi
        CallAt(c, 0x00015A90, 0x005896C6);  // 005896C1 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005896C6 mov esi, [esi]
    c.esi = R32(c.esi);  // 005896C8 mov esi, [esi]
    Push(c, c.esi);  // 005896CA push esi
    CallAt(c, 0x0011DB20, 0x005896D0);  // 005896CB call 0x0011DB20
    c.esi = c.eax;  // 005896D0 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005896D2 add esp, 0x04
    if (c.esi == 0) {  // 005896D7 jnz 0x005896DE
        c.esi = 0x922E94u;  // 005896D9 mov esi, 0x922E94
    }
    Push(c, 0x890B89DEu);  // 005896DE push 0x890B89DE
    c.ecx = c.esi;  // 005896E3 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005896EA);  // 005896E5 call 0x0011DB70
    if (c.eax == 0) {  // 005896EC jnz 0x00589700
        c.eax = R32(0x922EC0u);  // 005896EE mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005896F3 push eax
        Push(c, 0x890B89DEu);  // 005896F4 push 0x890B89DE
        c.ecx = c.esi;  // 005896F9 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00589700);  // 005896FB call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00589700 mov eax, [eax]
    c.ecx = 0u;  // 00589702 xor ecx, ecx
    c.ebx = 0x2u;  // 00589704 mov ebx, 0x02
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0058970B setnle cl
    c.eax = c.ecx;  // 0058970E mov eax, ecx
    if (c.eax == 0) goto loc_005897AD;  // 00589712 jz 0x005897AD
    c.esi = R32(0x921E54u);  // 00589718 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 0058971E mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 00589724 add esi, 0xDB4
    if (c.eax <= 0x1u) {  // 0058972D jnbe 0x00589739
        Push(c, 0x5u);  // 0058972F push 0x05
        Push(c, c.ebx);  // 00589731 push ebx
        c.ecx = c.esi;  // 00589732 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00589739);  // 00589734 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00589739 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 0058973B add eax, 0x04
    c.eax = R32(c.eax);  // 0058973E mov eax, [eax]
    Push(c, c.eax);  // 00589740 push eax
    CallAt(c, 0x0011DB20, 0x00589746);  // 00589741 call 0x0011DB20
    c.esi = c.eax;  // 00589746 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00589748 add esp, 0x04
    if (c.esi == 0) {  // 0058974D jnz 0x00589754
        c.esi = 0x922E94u;  // 0058974F mov esi, 0x922E94
    }
    Push(c, 0x890B89DEu);  // 00589754 push 0x890B89DE
    c.ecx = c.esi;  // 00589759 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00589760);  // 0058975B call 0x0011DB70
    if (c.eax == 0) {  // 00589762 jnz 0x00589776
        c.eax = R32(0x922EC0u);  // 00589764 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00589769 push eax
        Push(c, 0x890B89DEu);  // 0058976A push 0x890B89DE
        c.ecx = c.esi;  // 0058976F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00589776);  // 00589771 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00589776 mov eax, [eax]
    c.edx = 0u;  // 00589778 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0058977C setnle dl
    c.eax = c.edx;  // 0058977F mov eax, edx
    if (c.eax == 0) goto loc_005897AD;  // 00589783 jz 0x005897AD
    c.eax = R32(0x921E54u);  // 00589785 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 0058978C jz 0x00589793
        c.ecx = c.eax + 0x4u;  // 0058978E lea ecx, [eax+0x04]
        goto loc_00589795;  // 00589791 jmp 0x00589795
    }
    c.ecx = 0u;  // 00589793 xor ecx, ecx
loc_00589795:
    Push(c, c.ecx);  // 00589795 push ecx
    c.eax = c.esp;  // 00589796 mov eax, esp
    W32(c.eax, 0x0u);  // 00589798 mov dword ptr [eax], 0x00
    Push(c, c.ecx);  // 0058979E push ecx
    c.ecx = R32(c.ecx);  // 0058979F mov ecx, [ecx]
    c.eax = c.esp;  // 005897A1 mov eax, esp
    W32(c.eax, c.ecx);  // 005897A3 mov [eax], ecx
    CallAt(c, 0x00581D50, 0x005897AA);  // 005897A5 call 0x00581D50
    c.esp = c.esp + 0x8u;  // 005897AA add esp, 0x08
loc_005897AD:
    c.esi = R32(0x921E54u);  // 005897AD mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 005897B3 mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 005897B9 add esi, 0xDB4
    if (c.eax <= 0x6u) {  // 005897C2 jnbe 0x005897CF
        Push(c, 0xAu);  // 005897C4 push 0x0A
        Push(c, 0x7u);  // 005897C6 push 0x07
        c.ecx = c.esi;  // 005897C8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005897CF);  // 005897CA call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005897CF mov eax, [esi]
    c.eax = c.eax + 0x18u;  // 005897D1 add eax, 0x18
    c.eax = R32(c.eax);  // 005897D4 mov eax, [eax]
    Push(c, c.eax);  // 005897D6 push eax
    CallAt(c, 0x0011DB20, 0x005897DC);  // 005897D7 call 0x0011DB20
    c.esi = c.eax;  // 005897DC mov esi, eax
    c.esp = c.esp + 0x4u;  // 005897DE add esp, 0x04
    if (c.esi == 0) {  // 005897E3 jnz 0x005897EA
        c.esi = 0x922E94u;  // 005897E5 mov esi, 0x922E94
    }
    Push(c, 0x890B89DEu);  // 005897EA push 0x890B89DE
    c.ecx = c.esi;  // 005897EF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005897F6);  // 005897F1 call 0x0011DB70
    if (c.eax == 0) {  // 005897F8 jnz 0x0058980C
        c.eax = R32(0x922EC0u);  // 005897FA mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005897FF push eax
        Push(c, 0x890B89DEu);  // 00589800 push 0x890B89DE
        c.ecx = c.esi;  // 00589805 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0058980C);  // 00589807 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0058980C mov eax, [eax]
    c.edx = 0u;  // 0058980E xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00589812 setnle dl
    c.eax = c.edx;  // 00589815 mov eax, edx
    if (c.eax == 0) goto loc_005898B5;  // 00589819 jz 0x005898B5
    c.esi = R32(0x921E54u);  // 0058981F mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 00589825 mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 0058982B add esi, 0xDB4
    if (c.eax <= 0x7u) {  // 00589834 jnbe 0x00589841
        Push(c, 0xBu);  // 00589836 push 0x0B
        Push(c, 0x8u);  // 00589838 push 0x08
        c.ecx = c.esi;  // 0058983A mov ecx, esi
        CallAt(c, 0x00015A90, 0x00589841);  // 0058983C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00589841 mov eax, [esi]
    c.eax = c.eax + 0x1Cu;  // 00589843 add eax, 0x1C
    c.eax = R32(c.eax);  // 00589846 mov eax, [eax]
    Push(c, c.eax);  // 00589848 push eax
    CallAt(c, 0x0011DB20, 0x0058984E);  // 00589849 call 0x0011DB20
    c.esi = c.eax;  // 0058984E mov esi, eax
    c.esp = c.esp + 0x4u;  // 00589850 add esp, 0x04
    if (c.esi == 0) {  // 00589855 jnz 0x0058985C
        c.esi = 0x922E94u;  // 00589857 mov esi, 0x922E94
    }
    Push(c, 0x890B89DEu);  // 0058985C push 0x890B89DE
    c.ecx = c.esi;  // 00589861 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00589868);  // 00589863 call 0x0011DB70
    if (c.eax == 0) {  // 0058986A jnz 0x0058987E
        c.eax = R32(0x922EC0u);  // 0058986C mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00589871 push eax
        Push(c, 0x890B89DEu);  // 00589872 push 0x890B89DE
        c.ecx = c.esi;  // 00589877 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0058987E);  // 00589879 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0058987E mov eax, [eax]
    c.ecx = 0u;  // 00589880 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00589884 setnle cl
    c.eax = c.ecx;  // 00589887 mov eax, ecx
    if (c.eax == 0) goto loc_005898B5;  // 0058988B jz 0x005898B5
    c.eax = R32(0x921E54u);  // 0058988D mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00589894 jz 0x0058989B
        c.ecx = c.eax + 0x4u;  // 00589896 lea ecx, [eax+0x04]
        goto loc_0058989D;  // 00589899 jmp 0x0058989D
    }
    c.ecx = 0u;  // 0058989B xor ecx, ecx
loc_0058989D:
    Push(c, c.ecx);  // 0058989D push ecx
    c.eax = c.esp;  // 0058989E mov eax, esp
    W32(c.eax, 0x1u);  // 005898A0 mov dword ptr [eax], 0x01
    c.edx = R32(c.ecx);  // 005898A6 mov edx, [ecx]
    Push(c, c.ecx);  // 005898A8 push ecx
    c.eax = c.esp;  // 005898A9 mov eax, esp
    W32(c.eax, c.edx);  // 005898AB mov [eax], edx
    CallAt(c, 0x00581D50, 0x005898B2);  // 005898AD call 0x00581D50
    c.esp = c.esp + 0x8u;  // 005898B2 add esp, 0x08
loc_005898B5:
    c.esi = R32(0x921E54u);  // 005898B5 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 005898BB mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 005898C1 add esi, 0xDB4
    if (c.eax <= 0x8u) {  // 005898CA jnbe 0x005898D7
        Push(c, 0xCu);  // 005898CC push 0x0C
        Push(c, 0x9u);  // 005898CE push 0x09
        c.ecx = c.esi;  // 005898D0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005898D7);  // 005898D2 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005898D7 mov eax, [esi]
    c.eax = c.eax + 0x20u;  // 005898D9 add eax, 0x20
    c.eax = R32(c.eax);  // 005898DC mov eax, [eax]
    Push(c, c.eax);  // 005898DE push eax
    CallAt(c, 0x0011DB20, 0x005898E4);  // 005898DF call 0x0011DB20
    c.esi = c.eax;  // 005898E4 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005898E6 add esp, 0x04
    if (c.esi == 0) {  // 005898EB jnz 0x005898F2
        c.esi = 0x922E94u;  // 005898ED mov esi, 0x922E94
    }
    Push(c, 0x890B89DEu);  // 005898F2 push 0x890B89DE
    c.ecx = c.esi;  // 005898F7 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005898FE);  // 005898F9 call 0x0011DB70
    if (c.eax == 0) {  // 00589900 jnz 0x00589914
        c.eax = R32(0x922EC0u);  // 00589902 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00589907 push eax
        Push(c, 0x890B89DEu);  // 00589908 push 0x890B89DE
        c.ecx = c.esi;  // 0058990D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00589914);  // 0058990F call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00589914 mov eax, [eax]
    c.ecx = 0u;  // 00589916 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0058991A setnle cl
    c.eax = c.ecx;  // 0058991D mov eax, ecx
    if (c.eax == 0) goto loc_005899B9;  // 00589921 jz 0x005899B9
    c.esi = R32(0x921E54u);  // 00589927 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 0058992D mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 00589933 add esi, 0xDB4
    if (c.eax <= 0x9u) {  // 0058993C jnbe 0x00589949
        Push(c, 0xDu);  // 0058993E push 0x0D
        Push(c, 0xAu);  // 00589940 push 0x0A
        c.ecx = c.esi;  // 00589942 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00589949);  // 00589944 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00589949 mov eax, [esi]
    c.eax = c.eax + 0x24u;  // 0058994B add eax, 0x24
    c.eax = R32(c.eax);  // 0058994E mov eax, [eax]
    Push(c, c.eax);  // 00589950 push eax
    CallAt(c, 0x0011DB20, 0x00589956);  // 00589951 call 0x0011DB20
    c.esi = c.eax;  // 00589956 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00589958 add esp, 0x04
    if (c.esi == 0) {  // 0058995D jnz 0x00589964
        c.esi = 0x922E94u;  // 0058995F mov esi, 0x922E94
    }
    Push(c, 0x890B89DEu);  // 00589964 push 0x890B89DE
    c.ecx = c.esi;  // 00589969 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00589970);  // 0058996B call 0x0011DB70
    if (c.eax == 0) {  // 00589972 jnz 0x00589986
        c.eax = R32(0x922EC0u);  // 00589974 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00589979 push eax
        Push(c, 0x890B89DEu);  // 0058997A push 0x890B89DE
        c.ecx = c.esi;  // 0058997F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00589986);  // 00589981 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00589986 mov eax, [eax]
    c.edx = 0u;  // 00589988 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0058998C setnle dl
    c.eax = c.edx;  // 0058998F mov eax, edx
    if (c.eax == 0) goto loc_005899B9;  // 00589993 jz 0x005899B9
    c.eax = R32(0x921E54u);  // 00589995 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 0058999C jz 0x005899A3
        c.ecx = c.eax + 0x4u;  // 0058999E lea ecx, [eax+0x04]
        goto loc_005899A5;  // 005899A1 jmp 0x005899A5
    }
    c.ecx = 0u;  // 005899A3 xor ecx, ecx
loc_005899A5:
    Push(c, c.ecx);  // 005899A5 push ecx
    c.eax = c.esp;  // 005899A6 mov eax, esp
    W32(c.eax, c.ebx);  // 005899A8 mov [eax], ebx
    Push(c, c.ecx);  // 005899AA push ecx
    c.ecx = R32(c.ecx);  // 005899AB mov ecx, [ecx]
    c.eax = c.esp;  // 005899AD mov eax, esp
    W32(c.eax, c.ecx);  // 005899AF mov [eax], ecx
    CallAt(c, 0x00581D50, 0x005899B6);  // 005899B1 call 0x00581D50
    c.esp = c.esp + 0x8u;  // 005899B6 add esp, 0x08
loc_005899B9:
    c.esi = R32(0x921E54u);  // 005899B9 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 005899BF mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 005899C5 add esi, 0xDB4
    ua = c.eax; ub = c.ebx;
    c.edi = 0x3u;  // 005899CD mov edi, 0x03
    if (ua <= ub) {  // 005899D2 jnbe 0x005899DE
        Push(c, 0x6u);  // 005899D4 push 0x06
        Push(c, c.edi);  // 005899D6 push edi
        c.ecx = c.esi;  // 005899D7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005899DE);  // 005899D9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005899DE mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 005899E0 add eax, 0x08
    c.eax = R32(c.eax);  // 005899E3 mov eax, [eax]
    Push(c, c.eax);  // 005899E5 push eax
    CallAt(c, 0x0011DB20, 0x005899EB);  // 005899E6 call 0x0011DB20
    c.esi = c.eax;  // 005899EB mov esi, eax
    c.esp = c.esp + 0x4u;  // 005899ED add esp, 0x04
    if (c.esi == 0) {  // 005899F2 jnz 0x005899F9
        c.esi = 0x922E94u;  // 005899F4 mov esi, 0x922E94
    }
    Push(c, 0x890B89DEu);  // 005899F9 push 0x890B89DE
    c.ecx = c.esi;  // 005899FE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00589A05);  // 00589A00 call 0x0011DB70
    if (c.eax == 0) {  // 00589A07 jnz 0x00589A1B
        c.eax = R32(0x922EC0u);  // 00589A09 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00589A0E push eax
        Push(c, 0x890B89DEu);  // 00589A0F push 0x890B89DE
        c.ecx = c.esi;  // 00589A14 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00589A1B);  // 00589A16 call 0x0011EA10
    }
    if (R32(c.eax) != 0x4u) goto loc_00589ABB;  // 00589A1E jnz 0x00589ABB
    c.esi = R32(0x921E54u);  // 00589A24 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 00589A2A mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 00589A30 add esi, 0xDB4
    if (c.eax <= c.edi) {  // 00589A38 jnbe 0x00589A45
        Push(c, 0x7u);  // 00589A3A push 0x07
        Push(c, 0x4u);  // 00589A3C push 0x04
        c.ecx = c.esi;  // 00589A3E mov ecx, esi
        CallAt(c, 0x00015A90, 0x00589A45);  // 00589A40 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00589A45 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 00589A47 add eax, 0x0C
    c.eax = R32(c.eax);  // 00589A4A mov eax, [eax]
    Push(c, c.eax);  // 00589A4C push eax
    CallAt(c, 0x0011DB20, 0x00589A52);  // 00589A4D call 0x0011DB20
    c.esi = c.eax;  // 00589A52 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00589A54 add esp, 0x04
    if (c.esi == 0) {  // 00589A59 jnz 0x00589A60
        c.esi = 0x922E94u;  // 00589A5B mov esi, 0x922E94
    }
    Push(c, 0x890B89DEu);  // 00589A60 push 0x890B89DE
    c.ecx = c.esi;  // 00589A65 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00589A6C);  // 00589A67 call 0x0011DB70
    if (c.eax == 0) {  // 00589A6E jnz 0x00589A82
        c.eax = R32(0x922EC0u);  // 00589A70 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00589A75 push eax
        Push(c, 0x890B89DEu);  // 00589A76 push 0x890B89DE
        c.ecx = c.esi;  // 00589A7B mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00589A82);  // 00589A7D call 0x0011EA10
    }
    if (R32(c.eax) != 0x4u) goto loc_00589ABB;  // 00589A85 jnz 0x00589ABB
    c.eax = R32(0x921E54u);  // 00589A87 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00589A8E jz 0x00589AA6
        c.eax = c.eax + 0x4u;  // 00589A90 add eax, 0x04
        c.eax = R32(c.eax);  // 00589A93 mov eax, [eax]
        Push(c, 0xA00E4A02u);  // 00589A95 push 0xA00E4A02
        Push(c, c.eax);  // 00589A9A push eax
        CallAt(c, R32(0x9221A4u), 0x00589AA1);  // 00589A9B call [0x009221A4]
        goto loc_00589BC6;  // 00589AA1 jmp 0x00589BC6
    }
    c.eax = 0u;  // 00589AA6 xor eax, eax
    c.eax = R32(c.eax);  // 00589AA8 mov eax, [eax]
    Push(c, 0xA00E4A02u);  // 00589AAA push 0xA00E4A02
    Push(c, c.eax);  // 00589AAF push eax
    CallAt(c, R32(0x9221A4u), 0x00589AB6);  // 00589AB0 call [0x009221A4]
    goto loc_00589BC6;  // 00589AB6 jmp 0x00589BC6
loc_00589ABB:
    c.eax = R32(0x921E54u);  // 00589ABB mov eax, [0x00921E54]
    if (R32(c.eax + 0xB24u) == 0x6u) goto loc_00589BA1;  // 00589AC7 jz 0x00589BA1
    c.esi = c.eax + 0xDB4u;  // 00589ACD lea esi, [eax+0xDB4]
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 00589AD6 jnbe 0x00589AE2
        Push(c, 0x6u);  // 00589AD8 push 0x06
        Push(c, c.edi);  // 00589ADA push edi
        c.ecx = c.esi;  // 00589ADB mov ecx, esi
        CallAt(c, 0x00015A90, 0x00589AE2);  // 00589ADD call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00589AE2 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 00589AE4 add eax, 0x08
    c.eax = R32(c.eax);  // 00589AE7 mov eax, [eax]
    Push(c, c.eax);  // 00589AE9 push eax
    CallAt(c, 0x0011DB20, 0x00589AEF);  // 00589AEA call 0x0011DB20
    c.esi = c.eax;  // 00589AEF mov esi, eax
    c.esp = c.esp + 0x4u;  // 00589AF1 add esp, 0x04
    if (c.esi == 0) {  // 00589AF6 jnz 0x00589AFD
        c.esi = 0x922E94u;  // 00589AF8 mov esi, 0x922E94
    }
    Push(c, 0x890B89DEu);  // 00589AFD push 0x890B89DE
    c.ecx = c.esi;  // 00589B02 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00589B09);  // 00589B04 call 0x0011DB70
    if (c.eax == 0) {  // 00589B0B jnz 0x00589B1F
        c.eax = R32(0x922EC0u);  // 00589B0D mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00589B12 push eax
        Push(c, 0x890B89DEu);  // 00589B13 push 0x890B89DE
        c.ecx = c.esi;  // 00589B18 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00589B1F);  // 00589B1A call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00589B1F mov eax, [eax]
    c.edx = 0u;  // 00589B21 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00589B25 setnle dl
    c.eax = c.edx;  // 00589B28 mov eax, edx
    if (c.eax != 0) {  // 00589B2C jz 0x00589B72
        c.esi = R32(0x921E54u);  // 00589B2E mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xDBCu);  // 00589B34 mov eax, [esi+0xDBC]
        c.esi = c.esi + 0xDB4u;  // 00589B3A add esi, 0xDB4
        if (c.eax <= c.edi) {  // 00589B42 jnbe 0x00589B4F
            Push(c, 0x7u);  // 00589B44 push 0x07
            Push(c, 0x4u);  // 00589B46 push 0x04
            c.ecx = c.esi;  // 00589B48 mov ecx, esi
            CallAt(c, 0x00015A90, 0x00589B4F);  // 00589B4A call 0x00015A90
        }
        c.eax = R32(c.esi);  // 00589B4F mov eax, [esi]
        c.eax = c.eax + 0xCu;  // 00589B51 add eax, 0x0C
        c.eax = R32(c.eax);  // 00589B54 mov eax, [eax]
        Push(c, c.ecx);  // 00589B56 push ecx
        c.ecx = c.esp;  // 00589B57 mov ecx, esp
        W32(c.ecx, c.eax);  // 00589B59 mov [ecx], eax
        CallAt(c, 0x0056BAF0, 0x00589B60);  // 00589B5B call 0x0056BAF0
        c.eax = R32(c.eax);  // 00589B60 mov eax, [eax]
        c.ecx = 0u;  // 00589B62 xor ecx, ecx
        c.esp = c.esp + 0x4u;  // 00589B64 add esp, 0x04
        SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00589B69 setnle cl
        c.eax = c.ecx;  // 00589B6C mov eax, ecx
        if (c.eax != 0) goto loc_00589B9C;  // 00589B70 jnz 0x00589B9C
    }
    c.eax = R32(0x921E54u);  // 00589B72 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xB24u);  // 00589B77 mov ecx, [eax+0xB24]
    c.edx = 0u;  // 00589B7D xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(0x7u)) ? 1u : 0u);  // 00589B82 setnle dl
    c.ecx = c.edx;  // 00589B85 mov ecx, edx
    if (c.ecx == 0) goto loc_00589BCE;  // 00589B89 jz 0x00589BCE
    c.eax = R32(c.eax + 0x4u);  // 00589B8B mov eax, [eax+0x04]
    Push(c, 0xA00E4A02u);  // 00589B8E push 0xA00E4A02
    Push(c, c.eax);  // 00589B93 push eax
    CallAt(c, R32(0x9221A4u), 0x00589B9A);  // 00589B94 call [0x009221A4]
    goto loc_00589BC6;  // 00589B9A jmp 0x00589BC6
loc_00589B9C:
    c.eax = R32(0x921E54u);  // 00589B9C mov eax, [0x00921E54]
loc_00589BA1:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xBBCu)));  // 00589BA1 mov cl, byte ptr [eax+0xBBC]
    if ((c.ecx & 0xFF) != 0) goto loc_00589BCE;  // 00589BA9 jnz 0x00589BCE
    c.eax = R32(c.eax + 0x4u);  // 00589BAB mov eax, [eax+0x04]
    Push(c, 0x272139B5u);  // 00589BAE push 0x272139B5
    Push(c, c.eax);  // 00589BB3 push eax
    CallAt(c, R32(0x9221A4u), 0x00589BBA);  // 00589BB4 call [0x009221A4]
    c.eax = R32(0x921E54u);  // 00589BBA mov eax, [0x00921E54]
    W8(c.eax + 0xBBCu, uint8_t(0x1u));  // 00589BBF mov byte ptr [eax+0xBBC], 0x01
loc_00589BC6:
    c.eax = R32(0x921E54u);  // 00589BC6 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00589BCB add esp, 0x08
loc_00589BCE:
    c.eax = R32(c.eax + 0xB24u);  // 00589BCE mov eax, [eax+0xB24]
    c.ecx = 0u;  // 00589BD4 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x6u)) ? 1u : 0u);  // 00589BD9 setnle cl
    if (c.ecx != 0) {  // 00589BDE jz 0x00589C1D
        c.edx = R32(0x921E68u);  // 00589BE0 mov edx, [0x00921E68]
        c.ecx = c.esp + 0xCu;  // 00589BE6 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 00589BEA push ecx
        Push(c, c.ecx);  // 00589BEB push ecx
        c.eax = c.esp;  // 00589BEC mov eax, esp
        Push(c, 0x576B30u);  // 00589BEE push 0x576B30
        Push(c, 0x0u);  // 00589BF3 push 0x00
        Push(c, 0x0u);  // 00589BF5 push 0x00
        Push(c, 0x0u);  // 00589BF7 push 0x00
        Push(c, 0x0u);  // 00589BF9 push 0x00
        W32(c.esp + 0x28u, 0x4u);  // 00589BFB mov dword ptr [esp+0x28], 0x04
        W32(c.eax, c.edx);  // 00589C03 mov [eax], edx
        CallAt(c, 0x0045A680, 0x00589C0A);  // 00589C05 call 0x0045A680
        c.eax = R32(0x921E54u);  // 00589C0A mov eax, [0x00921E54]
        W32(c.eax + 0x9F8u, c.edi);  // 00589C0F mov [eax+0x9F8], edi
        c.esp = c.esp + 0x1Cu;  // 00589C15 add esp, 0x1C
        c.edi = Pop(c);  // 00589C18 pop edi
        c.esi = Pop(c);  // 00589C19 pop esi
        c.ebx = Pop(c);  // 00589C1A pop ebx
        c.ecx = Pop(c);  // 00589C1B pop ecx
        return Ret(c);  // 00589C1C ret
    }
    c.ecx = 0u;  // 00589C1D xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x4u)) ? 1u : 0u);  // 00589C22 setnle cl
    if (c.ecx != 0) {  // 00589C27 jz 0x00589C62
        c.edx = R32(0x921E68u);  // 00589C29 mov edx, [0x00921E68]
        c.ecx = c.esp + 0xCu;  // 00589C2F lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 00589C33 push ecx
        Push(c, c.ecx);  // 00589C34 push ecx
        c.eax = c.esp;  // 00589C35 mov eax, esp
        Push(c, 0x576B30u);  // 00589C37 push 0x576B30
        Push(c, 0x0u);  // 00589C3C push 0x00
        Push(c, 0x0u);  // 00589C3E push 0x00
        Push(c, 0x0u);  // 00589C40 push 0x00
        Push(c, 0x0u);  // 00589C42 push 0x00
        W32(c.esp + 0x28u, c.edi);  // 00589C44 mov [esp+0x28], edi
        W32(c.eax, c.edx);  // 00589C48 mov [eax], edx
        CallAt(c, 0x0045A680, 0x00589C4F);  // 00589C4A call 0x0045A680
        c.eax = R32(0x921E54u);  // 00589C4F mov eax, [0x00921E54]
        W32(c.eax + 0x9F8u, c.ebx);  // 00589C54 mov [eax+0x9F8], ebx
        c.esp = c.esp + 0x1Cu;  // 00589C5A add esp, 0x1C
        c.edi = Pop(c);  // 00589C5D pop edi
        c.esi = Pop(c);  // 00589C5E pop esi
        c.ebx = Pop(c);  // 00589C5F pop ebx
        c.ecx = Pop(c);  // 00589C60 pop ecx
        return Ret(c);  // 00589C61 ret
    }
    c.ecx = 0u;  // 00589C62 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00589C66 setnle cl
    c.eax = c.ecx;  // 00589C69 mov eax, ecx
    if (c.eax != 0) {  // 00589C6D jz 0x00589CA8
        c.edx = c.esp + 0xCu;  // 00589C6F lea edx, [esp+0x0C]
        Push(c, c.edx);  // 00589C73 push edx
        Push(c, c.ecx);  // 00589C74 push ecx
        c.ecx = R32(0x921E68u);  // 00589C75 mov ecx, [0x00921E68]
        c.eax = c.esp;  // 00589C7B mov eax, esp
        Push(c, 0x576B30u);  // 00589C7D push 0x576B30
        Push(c, 0x0u);  // 00589C82 push 0x00
        Push(c, 0x0u);  // 00589C84 push 0x00
        Push(c, 0x0u);  // 00589C86 push 0x00
        Push(c, 0x0u);  // 00589C88 push 0x00
        W32(c.esp + 0x28u, c.ebx);  // 00589C8A mov [esp+0x28], ebx
        W32(c.eax, c.ecx);  // 00589C8E mov [eax], ecx
        CallAt(c, 0x0045A680, 0x00589C95);  // 00589C90 call 0x0045A680
        c.edx = R32(0x921E54u);  // 00589C95 mov edx, [0x00921E54]
        W32(c.edx + 0x9F8u, 0x1u);  // 00589C9B mov dword ptr [edx+0x9F8], 0x01
        c.esp = c.esp + 0x1Cu;  // 00589CA5 add esp, 0x1C
    }
    c.edi = Pop(c);  // 00589CA8 pop edi
    c.esi = Pop(c);  // 00589CA9 pop esi
    c.ebx = Pop(c);  // 00589CAA pop ebx
    c.ecx = Pop(c);  // 00589CAB pop ecx
    return Ret(c);  // 00589CAC ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0056F680) { decomp::BroLvl_liberator_FighterFireTrail(ctx); }
DECOMP_FUNC(005715F0) { decomp::BroLvl_liberator_CreateFw190WingTurrets(ctx); }
DECOMP_FUNC(00582B70) { decomp::BroLvl_liberator_SpawnScriptModels(ctx); }
DECOMP_FUNC(00588E70) { decomp::BroLvl_liberator_ReadStringArgs(ctx); }
DECOMP_FUNC(00589680) { decomp::BroLvl_liberator_WindDamageSounds(ctx); }
