// script / LIBEATOR mission section, agent 1 round 84: libeator level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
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

// BroLvl_liberator_WaitLoop_59D6E0 (0059D6E0): a piece of FUN_0059d0e0 (+0x600); the texts lib_plane_explode_sec_b, Bomber_Die_3, Bomber_Die_2, Bomber_Die_1, lib_plane_explode_sec_a, lib_plane_explode_a, lib_plane_explode_b, smk_trail_fighter_pushed_a_lc, fire_trail_fighter_pushed_a_lc, Bomber_Explode; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptString_FromText, ScriptString_Release, Scr_Wait, Scr_WaitTill, Scr_StartThread_ent_i_f_LIBEATOR, Scr_WaitFrames, ScriptKeyTable_SetArray, DynArray_Resize; the script interface's 0x9221A4, 0x92250C, 0x922928, 0x92216C, 0x9221DC, 0x92222C, 0x922B20, 0x922794, 0x922BA0, 0x922290, 0x92228C, 0x9227A8, 0x922230, 0x922214, 0x9221F4, 0x9228DC, 0x922540; a loop; an SEH frame
void BroLvl_liberator_WaitLoop_59D6E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 0059D6E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0059D6E6 push 0xFFFFFFFF
    Push(c, 0x34D15Du);  // 0059D6E8 push 0x34D15D
    Push(c, c.eax);  // 0059D6ED push eax
    W32(c.fs_base, c.esp);  // 0059D6EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xA0u;  // 0059D6F5 sub esp, 0xA0
    Push(c, c.ebx);  // 0059D6FB push ebx
    Push(c, c.ebp);  // 0059D6FC push ebp
    Push(c, c.esi);  // 0059D6FD push esi
    c.esi = R32(c.esp + 0xC0u);  // 0059D6FE mov esi, [esp+0xC0]
    Push(c, c.edi);  // 0059D705 push edi
    Push(c, c.esi);  // 0059D706 push esi
    CallAt(c, 0x0011DB20, 0x0059D70C);  // 0059D707 call 0x0011DB20
    c.edi = c.eax;  // 0059D70C mov edi, eax
    c.esp = c.esp + 0x4u;  // 0059D70E add esp, 0x04
    if (c.edi == 0) {  // 0059D713 jnz 0x0059D71A
        c.edi = 0x922E94u;  // 0059D715 mov edi, 0x922E94
    }
    Push(c, 0xE6F61FF2u);  // 0059D71A push 0xE6F61FF2
    c.ecx = c.edi;  // 0059D71F mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0059D726);  // 0059D721 call 0x0011DB70
    if (c.eax == 0) {  // 0059D728 jnz 0x0059D744
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0059D72A mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x50u, uint8_t((c.eax & 0xFF)));  // 0059D72F mov byte ptr [esp+0x50], al
        c.ecx = R32(c.esp + 0x50u);  // 0059D733 mov ecx, [esp+0x50]
        Push(c, c.ecx);  // 0059D737 push ecx
        Push(c, 0xE6F61FF2u);  // 0059D738 push 0xE6F61FF2
        c.ecx = c.edi;  // 0059D73D mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0059D744);  // 0059D73F call 0x0011EA10
    }
    Push(c, 0x1D084530u);  // 0059D744 push 0x1D084530
    Push(c, c.esi);  // 0059D749 push esi
    W8(c.eax, uint8_t(0x1u));  // 0059D74A mov byte ptr [eax], 0x01
    CallAt(c, R32(0x9221A4u), 0x0059D753);  // 0059D74D call [0x009221A4]
    Push(c, c.esi);  // 0059D753 push esi
    CallAt(c, R32(0x92250Cu), 0x0059D75A);  // 0059D754 call [0x0092250C]
    Push(c, c.esi);  // 0059D75A push esi
    CallAt(c, 0x0011DB20, 0x0059D760);  // 0059D75B call 0x0011DB20
    c.edi = c.eax;  // 0059D760 mov edi, eax
    c.esp = c.esp + 0x10u;  // 0059D762 add esp, 0x10
    if (c.edi == 0) {  // 0059D767 jnz 0x0059D76E
        c.edi = 0x922E94u;  // 0059D769 mov edi, 0x922E94
    }
    Push(c, 0x49AA371Au);  // 0059D76E push 0x49AA371A
    c.ecx = c.edi;  // 0059D773 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0059D77A);  // 0059D775 call 0x0011DB70
    if (c.eax == 0) {  // 0059D77C jnz 0x0059D78B
        Push(c, c.eax);  // 0059D77E push eax
        Push(c, 0x49AA371Au);  // 0059D77F push 0x49AA371A
        c.ecx = c.edi;  // 0059D784 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0059D78B);  // 0059D786 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0059D78B mov eax, [eax]
    if (c.eax != R32(0x921E68u)) goto loc_0059D7DD;  // 0059D793 jnz 0x0059D7DD
    c.eax = R32(0x921E54u);  // 0059D795 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 0059D79C jz 0x0059D7A3
        c.eax = c.eax + 0x4u;  // 0059D79E add eax, 0x04
        goto loc_0059D7A5;  // 0059D7A1 jmp 0x0059D7A5
    }
    c.eax = 0u;  // 0059D7A3 xor eax, eax
loc_0059D7A5:
    c.edi = R32(c.eax);  // 0059D7A5 mov edi, [eax]
    Push(c, 0xCu);  // 0059D7A7 push 0x0C
    CallAt(c, R32(0x922928u), 0x0059D7AF);  // 0059D7A9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0059D7AF add esp, 0x04
    if (c.eax != 0) {  // 0059D7B4 jz 0x0059D7C8
        W32(c.eax, 0x7F5BA0u);  // 0059D7B6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x568930u);  // 0059D7BC mov dword ptr [eax+0x04], 0x568930
        W32(c.eax + 0x8u, c.edi);  // 0059D7C3 mov [eax+0x08], edi
        goto loc_0059D7CA;  // 0059D7C6 jmp 0x0059D7CA
    }
    c.eax = 0u;  // 0059D7C8 xor eax, eax
loc_0059D7CA:
    Push(c, 0x0u);  // 0059D7CA push 0x00
    Push(c, c.eax);  // 0059D7CC push eax
    Push(c, c.edi);  // 0059D7CD push edi
    Push(c, 0x0u);  // 0059D7CE push 0x00
    Push(c, 0x0u);  // 0059D7D0 push 0x00
    Push(c, 0x0u);  // 0059D7D2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0059D7DA);  // 0059D7D4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0059D7DA add esp, 0x18
loc_0059D7DD:
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0xC8u)));  // 0059D7DD mov bl, byte ptr [esp+0xC8]
    if ((c.ebx & 0xFF) == 0) goto loc_0059D880;  // 0059D7E6 jz 0x0059D880
    c.eax = R32(0x921E54u);  // 0059D7EC mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xD34u)));  // 0059D7F1 mov cl, byte ptr [eax+0xD34]
    if ((c.ecx & 0xFF) != 0) goto loc_0059D880;  // 0059D7F9 jnz 0x0059D880
    c.edi = R32(c.eax + 0x4u);  // 0059D7FF mov edi, [eax+0x04]
    Push(c, 0xCu);  // 0059D802 push 0x0C
    CallAt(c, R32(0x922928u), 0x0059D80A);  // 0059D804 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0059D80A add esp, 0x04
    if (c.eax != 0) {  // 0059D80F jz 0x0059D823
        W32(c.eax, 0x7F5BA0u);  // 0059D811 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x599D60u);  // 0059D817 mov dword ptr [eax+0x04], 0x599D60
        W32(c.eax + 0x8u, c.edi);  // 0059D81E mov [eax+0x08], edi
        goto loc_0059D825;  // 0059D821 jmp 0x0059D825
    }
    c.eax = 0u;  // 0059D823 xor eax, eax
loc_0059D825:
    Push(c, 0x0u);  // 0059D825 push 0x00
    Push(c, c.eax);  // 0059D827 push eax
    Push(c, c.edi);  // 0059D828 push edi
    Push(c, 0x0u);  // 0059D829 push 0x00
    Push(c, 0x0u);  // 0059D82B push 0x00
    Push(c, 0x0u);  // 0059D82D push 0x00
    CallAt(c, R32(0x92216Cu), 0x0059D835);  // 0059D82F call [0x0092216C]
    c.eax = R32(0x921E54u);  // 0059D835 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 0059D83A add esp, 0x18
    if (c.eax != 0) {  // 0059D83F jz 0x0059D846
        c.eax = c.eax + 0x4u;  // 0059D841 add eax, 0x04
        goto loc_0059D848;  // 0059D844 jmp 0x0059D848
    }
    c.eax = 0u;  // 0059D846 xor eax, eax
loc_0059D848:
    c.edi = R32(c.eax);  // 0059D848 mov edi, [eax]
    Push(c, 0xCu);  // 0059D84A push 0x0C
    CallAt(c, R32(0x922928u), 0x0059D852);  // 0059D84C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0059D852 add esp, 0x04
    if (c.eax != 0) {  // 0059D857 jz 0x0059D86B
        W32(c.eax, 0x7F5BA0u);  // 0059D859 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x574EA0u);  // 0059D85F mov dword ptr [eax+0x04], 0x574EA0
        W32(c.eax + 0x8u, c.edi);  // 0059D866 mov [eax+0x08], edi
        goto loc_0059D86D;  // 0059D869 jmp 0x0059D86D
    }
    c.eax = 0u;  // 0059D86B xor eax, eax
loc_0059D86D:
    Push(c, 0x0u);  // 0059D86D push 0x00
    Push(c, c.eax);  // 0059D86F push eax
    Push(c, c.edi);  // 0059D870 push edi
    Push(c, 0x0u);  // 0059D871 push 0x00
    Push(c, 0x0u);  // 0059D873 push 0x00
    Push(c, 0x0u);  // 0059D875 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0059D87D);  // 0059D877 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0059D87D add esp, 0x18
loc_0059D880:
    Push(c, 0x80618Cu);  // 0059D880 push 0x80618C
    c.ecx = c.esp + 0x24u;  // 0059D885 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0059D88E);  // 0059D889 call 0x0011EB50
    Push(c, 0x0u);  // 0059D88E push 0x00
    Push(c, 0x0u);  // 0059D890 push 0x00
    Push(c, 0x0u);  // 0059D892 push 0x00
    c.edx = c.esp + 0x2Cu;  // 0059D894 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0059D898 push edx
    Push(c, c.esi);  // 0059D899 push esi
    W32(c.esp + 0xCCu, 0x0u);  // 0059D89A mov dword ptr [esp+0xCC], 0x00
    CallAt(c, R32(0x9221DCu), 0x0059D8AB);  // 0059D8A5 call [0x009221DC]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0059D8AB or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0059D8AE add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 0059D8B1 lea ecx, [esp+0x20]
    W32(c.esp + 0xB8u, c.edi);  // 0059D8B5 mov [esp+0xB8], edi
    CallAt(c, 0x0011D640, 0x0059D8C1);  // 0059D8BC call 0x0011D640
    c.eax = R32(0x922EC0u);  // 0059D8C1 mov eax, [0x00922EC0]
    Push(c, 0x3u);  // 0059D8C6 push 0x03
    W32(c.esp + 0x24u, c.eax);  // 0059D8C8 mov [esp+0x24], eax
    CallAt(c, R32(0x92222Cu), 0x0059D8D2);  // 0059D8CC call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0059D8D2 add esp, 0x04
    c.eax = c.eax + 1u;  // 0059D8D5 inc eax
    c.eax = c.eax - 1u;  // 0059D8D6 dec eax
    if (c.eax != 0) {  // 0059D8D7 jz 0x0059D945
        c.eax = c.eax - 1u;  // 0059D8D9 dec eax
        if (c.eax != 0) {  // 0059D8DA jz 0x0059D914
            c.eax = c.eax - 1u;  // 0059D8DC dec eax
            if (c.eax != 0) goto loc_0059D987;  // 0059D8DD jnz 0x0059D987
            Push(c, 0x805D6Cu);  // 0059D8E3 push 0x805D6C
            c.ecx = c.esp + 0x48u;  // 0059D8E8 lea ecx, [esp+0x48]
            CallAt(c, 0x0011EB50, 0x0059D8F1);  // 0059D8EC call 0x0011EB50
            Push(c, 0x0u);  // 0059D8F1 push 0x00
            Push(c, 0x0u);  // 0059D8F3 push 0x00
            Push(c, 0x0u);  // 0059D8F5 push 0x00
            c.ecx = c.esp + 0x50u;  // 0059D8F7 lea ecx, [esp+0x50]
            Push(c, c.ecx);  // 0059D8FB push ecx
            Push(c, c.esi);  // 0059D8FC push esi
            W32(c.esp + 0xCCu, 0x3u);  // 0059D8FD mov dword ptr [esp+0xCC], 0x03
            CallAt(c, R32(0x9221DCu), 0x0059D90E);  // 0059D908 call [0x009221DC]
            c.ecx = c.esp + 0x58u;  // 0059D90E lea ecx, [esp+0x58]
            goto loc_0059D974;  // 0059D912 jmp 0x0059D974
        }
        Push(c, 0x805D5Cu);  // 0059D914 push 0x805D5C
        c.ecx = c.esp + 0x34u;  // 0059D919 lea ecx, [esp+0x34]
        CallAt(c, 0x0011EB50, 0x0059D922);  // 0059D91D call 0x0011EB50
        Push(c, 0x0u);  // 0059D922 push 0x00
        Push(c, 0x0u);  // 0059D924 push 0x00
        Push(c, 0x0u);  // 0059D926 push 0x00
        c.edx = c.esp + 0x3Cu;  // 0059D928 lea edx, [esp+0x3C]
        Push(c, c.edx);  // 0059D92C push edx
        Push(c, c.esi);  // 0059D92D push esi
        W32(c.esp + 0xCCu, 0x2u);  // 0059D92E mov dword ptr [esp+0xCC], 0x02
        CallAt(c, R32(0x9221DCu), 0x0059D93F);  // 0059D939 call [0x009221DC]
        c.ecx = c.esp + 0x44u;  // 0059D93F lea ecx, [esp+0x44]
        goto loc_0059D974;  // 0059D943 jmp 0x0059D974
    }
    Push(c, 0x805D4Cu);  // 0059D945 push 0x805D4C
    c.ecx = c.esp + 0x38u;  // 0059D94A lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x0059D953);  // 0059D94E call 0x0011EB50
    Push(c, 0x0u);  // 0059D953 push 0x00
    Push(c, 0x0u);  // 0059D955 push 0x00
    Push(c, 0x0u);  // 0059D957 push 0x00
    c.eax = c.esp + 0x40u;  // 0059D959 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0059D95D push eax
    Push(c, c.esi);  // 0059D95E push esi
    W32(c.esp + 0xCCu, 0x1u);  // 0059D95F mov dword ptr [esp+0xCC], 0x01
    CallAt(c, R32(0x9221DCu), 0x0059D970);  // 0059D96A call [0x009221DC]
    c.ecx = c.esp + 0x48u;  // 0059D970 lea ecx, [esp+0x48]
loc_0059D974:
    c.esp = c.esp + 0x14u;  // 0059D974 add esp, 0x14
    W32(c.esp + 0xB8u, c.edi);  // 0059D977 mov [esp+0xB8], edi
    W32(c.esp + 0x20u, c.eax);  // 0059D97E mov [esp+0x20], eax
    CallAt(c, 0x0011D640, 0x0059D987);  // 0059D982 call 0x0011D640
loc_0059D987:
    if ((c.ebx & 0xFF) != 0x1u) goto loc_0059DA54;  // 0059D98A jnz 0x0059DA54
    c.ecx = c.esp + 0x70u;  // 0059D990 lea ecx, [esp+0x70]
    Push(c, c.esi);  // 0059D994 push esi
    Push(c, c.ecx);  // 0059D995 push ecx
    CallAt(c, R32(0x922B20u), 0x0059D99C);  // 0059D996 call [0x00922B20]
    c.edx = R32(c.eax);  // 0059D99C mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0059D99E mov ecx, [eax+0x04]
    Push(c, 0x0u);  // 0059D9A1 push 0x00
    W32(c.esp + 0x30u, c.edx);  // 0059D9A3 mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x8u);  // 0059D9A7 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 0059D9AA movss xmm2, dword ptr [esp+0x30]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(0x7F7BFCu);  // 0059D9B0 subss xmm2, [0x007F7BFC]
    Push(c, 0x409CCCCDu);  // 0059D9B8 push 0x409CCCCD
    Push(c, 0x40A00000u);  // 0059D9BD push 0x40A00000
    c.eax = c.esp + 0x4Cu;  // 0059D9C2 lea eax, [esp+0x4C]
    W32(c.esp + 0x3Cu, c.ecx);  // 0059D9C6 mov [esp+0x3C], ecx
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 0059D9CA movss xmm1, dword ptr [esp+0x3C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x807644u);  // 0059D9D0 subss xmm1, [0x00807644]
    W32(c.esp + 0x40u, c.edx);  // 0059D9D8 mov [esp+0x40], edx
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 0059D9DC movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EDB0u);  // 0059D9E2 subss xmm0, [0x0083EDB0]
    Push(c, c.eax);  // 0059D9EA push eax
    Push(c, c.esi);  // 0059D9EB push esi
    W32(c.esp + 0x54u, c.xmm[2].u[0]);  // 0059D9EC movss [esp+0x54], xmm2
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 0059D9F2 movss [esp+0x58], xmm1
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0059D9F8 movss [esp+0x5C], xmm0
    CallAt(c, R32(0x922794u), 0x0059DA04);  // 0059D9FE call [0x00922794]
    c.eax = R32(0x921E54u);  // 0059DA04 mov eax, [0x00921E54]
    c.esp = c.esp + 0x1Cu;  // 0059DA09 add esp, 0x1C
    if (c.eax != 0) {  // 0059DA0E jz 0x0059DA15
        c.eax = c.eax + 0x4u;  // 0059DA10 add eax, 0x04
        goto loc_0059DA17;  // 0059DA13 jmp 0x0059DA17
    }
    c.eax = 0u;  // 0059DA15 xor eax, eax
loc_0059DA17:
    c.edi = R32(c.eax);  // 0059DA17 mov edi, [eax]
    Push(c, 0xCu);  // 0059DA19 push 0x0C
    CallAt(c, R32(0x922928u), 0x0059DA21);  // 0059DA1B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0059DA21 add esp, 0x04
    if (c.eax != 0) {  // 0059DA26 jz 0x0059DA3A
        W32(c.eax, 0x7F5BA0u);  // 0059DA28 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x599DD0u);  // 0059DA2E mov dword ptr [eax+0x04], 0x599DD0
        W32(c.eax + 0x8u, c.edi);  // 0059DA35 mov [eax+0x08], edi
        goto loc_0059DA3C;  // 0059DA38 jmp 0x0059DA3C
    }
    c.eax = 0u;  // 0059DA3A xor eax, eax
loc_0059DA3C:
    Push(c, 0x0u);  // 0059DA3C push 0x00
    Push(c, c.eax);  // 0059DA3E push eax
    Push(c, c.edi);  // 0059DA3F push edi
    Push(c, 0x0u);  // 0059DA40 push 0x00
    Push(c, 0x0u);  // 0059DA42 push 0x00
    Push(c, 0x0u);  // 0059DA44 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0059DA4C);  // 0059DA46 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0059DA4C add esp, 0x18
    goto loc_0059DAF7;  // 0059DA4F jmp 0x0059DAF7
loc_0059DA54:
    Push(c, 0xBB9u);  // 0059DA54 push 0xBB9
    CallAt(c, R32(0x92222Cu), 0x0059DA5F);  // 0059DA59 call [0x0092222C]
    c.ecx = 0xFFFFF448u;  // 0059DA5F mov ecx, 0xFFFFF448
    c.ecx = c.ecx - c.eax;  // 0059DA64 sub ecx, eax
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0059DA66 cvtsi2ss xmm0, ecx
    Push(c, 0x1389u);  // 0059DA6A push 0x1389
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0059DA6F movss [esp+0x68], xmm0
    CallAt(c, R32(0x92222Cu), 0x0059DA7B);  // 0059DA75 call [0x0092222C]
    c.ecx = 0xFFFFEC78u;  // 0059DA7B mov ecx, 0xFFFFEC78
    c.ecx = c.ecx - c.eax;  // 0059DA80 sub ecx, eax
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0059DA82 cvtsi2ss xmm0, ecx
    c.ecx = c.esp + 0x78u;  // 0059DA86 lea ecx, [esp+0x78]
    Push(c, c.esi);  // 0059DA8A push esi
    Push(c, c.ecx);  // 0059DA8B push ecx
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0059DA8C movss [esp+0x60], xmm0
    CallAt(c, R32(0x922B20u), 0x0059DA98);  // 0059DA92 call [0x00922B20]
    c.edx = R32(c.eax);  // 0059DA98 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0059DA9A mov ecx, [eax+0x04]
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 0059DA9D movss xmm0, dword ptr [esp+0x60]
    Push(c, 0x0u);  // 0059DAA3 push 0x00
    W32(c.esp + 0x38u, c.edx);  // 0059DAA5 mov [esp+0x38], edx
    c.edx = R32(c.eax + 0x8u);  // 0059DAA9 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x38u));  // 0059DAAC movss xmm2, dword ptr [esp+0x38]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x74u));  // 0059DAB2 addss xmm2, [esp+0x74]
    Push(c, 0x409CCCCDu);  // 0059DAB8 push 0x409CCCCD
    Push(c, 0x40A00000u);  // 0059DABD push 0x40A00000
    c.eax = c.esp + 0x54u;  // 0059DAC2 lea eax, [esp+0x54]
    Push(c, c.eax);  // 0059DAC6 push eax
    W32(c.esp + 0x48u, c.ecx);  // 0059DAC7 mov [esp+0x48], ecx
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 0059DACB movss xmm1, dword ptr [esp+0x48]
    W32(c.esp + 0x4Cu, c.edx);  // 0059DAD1 mov [esp+0x4C], edx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x4Cu));  // 0059DAD5 addss xmm0, [esp+0x4C]
    Push(c, c.esi);  // 0059DADB push esi
    W32(c.esp + 0x5Cu, c.xmm[2].u[0]);  // 0059DADC movss [esp+0x5C], xmm2
    W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 0059DAE2 movss [esp+0x60], xmm1
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0059DAE8 movss [esp+0x64], xmm0
    CallAt(c, R32(0x922794u), 0x0059DAF4);  // 0059DAEE call [0x00922794]
    c.esp = c.esp + 0x24u;  // 0059DAF4 add esp, 0x24
loc_0059DAF7:
    Push(c, 0x3D4CCCCDu);  // 0059DAF7 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x0059DB01);  // 0059DAFC call 0x0011E4F0
    c.eax = R32(0x922EC0u);  // 0059DB01 mov eax, [0x00922EC0]
    LoadSS(c, 0, R32(0x922EACu));  // 0059DB06 movss xmm0, dword ptr [0x00922EAC]
    Push(c, 0x3u);  // 0059DB0E push 0x03
    c.ebx = c.eax;  // 0059DB10 mov ebx, eax
    c.ebp = c.eax;  // 0059DB12 mov ebp, eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0059DB14 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0059DB1A movss [esp+0x3C], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0059DB20 movss [esp+0x54], xmm0
    CallAt(c, R32(0x92222Cu), 0x0059DB2C);  // 0059DB26 call [0x0092222C]
    Push(c, 0x2u);  // 0059DB2C push 0x02
    W32(c.esp + 0x88u, c.eax);  // 0059DB2E mov [esp+0x88], eax
    CallAt(c, R32(0x92222Cu), 0x0059DB3B);  // 0059DB35 call [0x0092222C]
    Push(c, c.esi);  // 0059DB3B push esi
    W32(c.esp + 0x20u, c.eax);  // 0059DB3C mov [esp+0x20], eax
    CallAt(c, 0x0011DB20, 0x0059DB45);  // 0059DB40 call 0x0011DB20
    c.edi = c.eax;  // 0059DB45 mov edi, eax
    c.esp = c.esp + 0x10u;  // 0059DB47 add esp, 0x10
    if (c.edi == 0) {  // 0059DB4C jnz 0x0059DB53
        c.edi = 0x922E94u;  // 0059DB4E mov edi, 0x922E94
    }
    Push(c, 0x36B205u);  // 0059DB53 push 0x36B205
    c.ecx = c.edi;  // 0059DB58 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0059DB5F);  // 0059DB5A call 0x0011DB70
    if (c.eax == 0) {  // 0059DB61 jnz 0x0059DB70
        Push(c, c.eax);  // 0059DB63 push eax
        Push(c, 0x36B205u);  // 0059DB64 push 0x36B205
        c.ecx = c.edi;  // 0059DB69 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0059DB70);  // 0059DB6B call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 0059DB70 mov ecx, [eax]
    Push(c, c.esi);  // 0059DB72 push esi
    W32(c.esp + 0x48u, c.ecx);  // 0059DB73 mov [esp+0x48], ecx
    CallAt(c, 0x0011DB20, 0x0059DB7C);  // 0059DB77 call 0x0011DB20
    c.edi = c.eax;  // 0059DB7C mov edi, eax
    c.esp = c.esp + 0x4u;  // 0059DB7E add esp, 0x04
    if (c.edi == 0) {  // 0059DB83 jnz 0x0059DB8A
        c.edi = 0x922E94u;  // 0059DB85 mov edi, 0x922E94
    }
    Push(c, 0x3B894Cu);  // 0059DB8A push 0x3B894C
    c.ecx = c.edi;  // 0059DB8F mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0059DB96);  // 0059DB91 call 0x0011DB70
    if (c.eax == 0) {  // 0059DB98 jnz 0x0059DBA7
        Push(c, c.eax);  // 0059DB9A push eax
        Push(c, 0x3B894Cu);  // 0059DB9B push 0x3B894C
        c.ecx = c.edi;  // 0059DBA0 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0059DBA7);  // 0059DBA2 call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 0059DBA7 mov edx, [eax]
    Push(c, c.esi);  // 0059DBA9 push esi
    W32(c.esp + 0x4Cu, c.edx);  // 0059DBAA mov [esp+0x4C], edx
    CallAt(c, 0x0011DB20, 0x0059DBB3);  // 0059DBAE call 0x0011DB20
    c.edi = c.eax;  // 0059DBB3 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0059DBB5 add esp, 0x04
    if (c.edi == 0) {  // 0059DBBA jnz 0x0059DBC1
        c.edi = 0x922E94u;  // 0059DBBC mov edi, 0x922E94
    }
    Push(c, 0x6FA29A7u);  // 0059DBC1 push 0x6FA29A7
    c.ecx = c.edi;  // 0059DBC6 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0059DBCD);  // 0059DBC8 call 0x0011DB70
    if (c.eax == 0) {  // 0059DBCF jnz 0x0059DBDE
        Push(c, c.eax);  // 0059DBD1 push eax
        Push(c, 0x6FA29A7u);  // 0059DBD2 push 0x6FA29A7
        c.ecx = c.edi;  // 0059DBD7 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0059DBDE);  // 0059DBD9 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0059DBDE mov eax, [eax]
    Push(c, c.esi);  // 0059DBE0 push esi
    W32(c.esp + 0x64u, c.eax);  // 0059DBE1 mov [esp+0x64], eax
    CallAt(c, 0x0011DB20, 0x0059DBEA);  // 0059DBE5 call 0x0011DB20
    c.edi = c.eax;  // 0059DBEA mov edi, eax
    c.esp = c.esp + 0x4u;  // 0059DBEC add esp, 0x04
    if (c.edi == 0) {  // 0059DBF1 jnz 0x0059DBF8
        c.edi = 0x922E94u;  // 0059DBF3 mov edi, 0x922E94
    }
    Push(c, 0x71A29A7u);  // 0059DBF8 push 0x71A29A7
    c.ecx = c.edi;  // 0059DBFD mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0059DC04);  // 0059DBFF call 0x0011DB70
    if (c.eax == 0) {  // 0059DC06 jnz 0x0059DC15
        Push(c, c.eax);  // 0059DC08 push eax
        Push(c, 0x71A29A7u);  // 0059DC09 push 0x71A29A7
        c.ecx = c.edi;  // 0059DC0E mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0059DC15);  // 0059DC10 call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 0059DC15 mov ecx, [eax]
    c.edx = c.esp + 0x70u;  // 0059DC17 lea edx, [esp+0x70]
    Push(c, c.esi);  // 0059DC1B push esi
    Push(c, c.edx);  // 0059DC1C push edx
    W32(c.esp + 0x58u, c.ecx);  // 0059DC1D mov [esp+0x58], ecx
    CallAt(c, R32(0x922BA0u), 0x0059DC27);  // 0059DC21 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0059DC27 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0059DC29 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x2Cu, c.ecx);  // 0059DC31 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0059DC35 mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 0059DC38 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 0059DC3C mov eax, [eax+0x08]
    c.ecx = c.esp + 0x2Cu;  // 0059DC3F lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0059DC43 push ecx
    c.edx = c.esp + 0x44u;  // 0059DC44 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0059DC48 push edx
    W32(c.esp + 0x3Cu, c.eax);  // 0059DC49 mov [esp+0x3C], eax
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0059DC4D movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0059DC53 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0059DC59 movss [esp+0x50], xmm0
    CallAt(c, R32(0x922290u), 0x0059DC65);  // 0059DC5F call [0x00922290]
    c.eax = R32(c.esp + 0x48u);  // 0059DC65 mov eax, [esp+0x48]
    c.ecx = R32(c.esp + 0x4Cu);  // 0059DC69 mov ecx, [esp+0x4C]
    c.edx = R32(c.esp + 0x50u);  // 0059DC6D mov edx, [esp+0x50]
    W32(c.esp + 0x74u, c.eax);  // 0059DC71 mov [esp+0x74], eax
    c.eax = c.esp + 0x80u;  // 0059DC75 lea eax, [esp+0x80]
    Push(c, c.esi);  // 0059DC7C push esi
    Push(c, c.eax);  // 0059DC7D push eax
    W32(c.esp + 0x80u, c.ecx);  // 0059DC7E mov [esp+0x80], ecx
    W32(c.esp + 0x84u, c.edx);  // 0059DC85 mov [esp+0x84], edx
    CallAt(c, R32(0x922BA0u), 0x0059DC92);  // 0059DC8C call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0059DC92 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0059DC94 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x50u, c.ecx);  // 0059DC9C mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x4u);  // 0059DCA0 mov edx, [eax+0x04]
    W32(c.esp + 0x54u, c.edx);  // 0059DCA3 mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 0059DCA7 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x50u;  // 0059DCAA lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0059DCAE push ecx
    c.edx = c.esp + 0x40u;  // 0059DCAF lea edx, [esp+0x40]
    Push(c, c.edx);  // 0059DCB3 push edx
    W32(c.esp + 0x60u, c.eax);  // 0059DCB4 mov [esp+0x60], eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0059DCB8 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0059DCBE movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0059DCC4 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x92228Cu), 0x0059DCD0);  // 0059DCCA call [0x0092228C]
    c.eax = R32(c.esp + 0x44u);  // 0059DCD0 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0059DCD4 mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 0059DCD8 mov edx, [esp+0x4C]
    W32(c.esp + 0x58u, c.eax);  // 0059DCDC mov [esp+0x58], eax
    c.eax = c.esp + 0x90u;  // 0059DCE0 lea eax, [esp+0x90]
    Push(c, c.esi);  // 0059DCE7 push esi
    Push(c, c.eax);  // 0059DCE8 push eax
    W32(c.esp + 0x64u, c.ecx);  // 0059DCE9 mov [esp+0x64], ecx
    W32(c.esp + 0x68u, c.edx);  // 0059DCED mov [esp+0x68], edx
    CallAt(c, R32(0x922B20u), 0x0059DCF7);  // 0059DCF1 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0059DCF7 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0059DCF9 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x7Cu, c.ecx);  // 0059DD01 mov [esp+0x7C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0059DD05 mov edx, [eax+0x04]
    W32(c.esp + 0x80u, c.edx);  // 0059DD08 mov [esp+0x80], edx
    c.eax = R32(c.eax + 0x8u);  // 0059DD0F mov eax, [eax+0x08]
    W32(c.esp + 0x84u, c.eax);  // 0059DD12 mov [esp+0x84], eax
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xF0u)));  // 0059DD19 mov al, byte ptr [esp+0xF0]
    c.esp = c.esp + 0x28u;  // 0059DD20 add esp, 0x28
    ua = (c.eax & 0xFF); ub = 0x1u;
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0059DD25 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0059DD2B movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0059DD31 movss [esp+0x1C], xmm0
    if (ua == ub) {  // 0059DD37 jnz 0x0059DD42
        c.eax = 0x1u;  // 0059DD39 mov eax, 0x01
        c.ecx = 0u;  // 0059DD3E xor ecx, ecx
        goto loc_0059DD4A;  // 0059DD40 jmp 0x0059DD4A
    }
    c.eax = R32(c.esp + 0x7Cu);  // 0059DD42 mov eax, [esp+0x7C]
    c.ecx = R32(c.esp + 0x10u);  // 0059DD46 mov ecx, [esp+0x10]
loc_0059DD4A:
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 0059DD4A sub eax, 0x00
    if (ua != ub) {  // 0059DD4D jz 0x0059DE06
        c.eax = c.eax - 1u;  // 0059DD53 dec eax
        if (c.eax != 0) {  // 0059DD54 jz 0x0059DDB6
            c.eax = c.eax - 1u;  // 0059DD56 dec eax
            if (c.eax != 0) goto loc_0059DE49;  // 0059DD57 jnz 0x0059DE49
            c.eax = c.ecx;  // 0059DD5D mov eax, ecx
            ua = c.eax; ub = 0x0u;
            c.eax = c.eax - 0x0u;  // 0059DD5F sub eax, 0x00
            if (ua != ub) {  // 0059DD62 jz 0x0059DD93
                c.eax = c.eax - 1u;  // 0059DD64 dec eax
                if (c.eax != 0) goto loc_0059DE49;  // 0059DD65 jnz 0x0059DE49
                Push(c, 0x14u);  // 0059DD6B push 0x14
                CallAt(c, R32(0x92222Cu), 0x0059DD73);  // 0059DD6D call [0x0092222C]
                c.ebx = c.eax;  // 0059DD73 mov ebx, eax
                Push(c, 0x32u);  // 0059DD75 push 0x32
                c.ebx = c.ebx + 0x46u;  // 0059DD77 add ebx, 0x46
                CallAt(c, R32(0x92222Cu), 0x0059DD80);  // 0059DD7A call [0x0092222C]
                c.eax = c.eax + 0x78u;  // 0059DD80 add eax, 0x78
                c.esp = c.esp + 0x8u;  // 0059DD83 add esp, 0x08
                c.xmm[0].f[0] = float(int32_t(c.eax));  // 0059DD86 cvtsi2ss xmm0, eax
                c.eax = 0u - c.eax;  // 0059DD8A neg eax
                c.ebp = c.eax;  // 0059DD8C mov ebp, eax
                goto loc_0059DE1C;  // 0059DD8E jmp 0x0059DE1C
            }
            Push(c, 0x14u);  // 0059DD93 push 0x14
            CallAt(c, R32(0x92222Cu), 0x0059DD9B);  // 0059DD95 call [0x0092222C]
            c.ebx = c.eax;  // 0059DD9B mov ebx, eax
            Push(c, 0x32u);  // 0059DD9D push 0x32
            c.ebx = c.ebx + 0x46u;  // 0059DD9F add ebx, 0x46
            CallAt(c, R32(0x92222Cu), 0x0059DDA8);  // 0059DDA2 call [0x0092222C]
            c.ebp = c.eax;  // 0059DDA8 mov ebp, eax
            c.esp = c.esp + 0x8u;  // 0059DDAA add esp, 0x08
            c.ebp = c.ebp + 0x78u;  // 0059DDAD add ebp, 0x78
            c.xmm[0].f[0] = float(int32_t(c.ebp));  // 0059DDB0 cvtsi2ss xmm0, ebp
            goto loc_0059DE1C;  // 0059DDB4 jmp 0x0059DE1C
        }
        c.eax = c.ecx;  // 0059DDB6 mov eax, ecx
        ua = c.eax; ub = 0x0u;
        c.eax = c.eax - 0x0u;  // 0059DDB8 sub eax, 0x00
        if (ua != ub) {  // 0059DDBB jz 0x0059DDE6
            c.eax = c.eax - 1u;  // 0059DDBD dec eax
            if (c.eax != 0) goto loc_0059DE49;  // 0059DDBE jnz 0x0059DE49
            Push(c, 0x32u);  // 0059DDC4 push 0x32
            c.ebx = 0u;  // 0059DDC6 xor ebx, ebx
            CallAt(c, R32(0x92222Cu), 0x0059DDCE);  // 0059DDC8 call [0x0092222C]
            c.eax = c.eax + 0x78u;  // 0059DDCE add eax, 0x78
            c.xmm[0].f[0] = float(int32_t(c.eax));  // 0059DDD1 cvtsi2ss xmm0, eax
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x8074B8u));  // 0059DDD5 mulss xmm0, [0x008074B8]
            c.esp = c.esp + 0x4u;  // 0059DDDD add esp, 0x04
            c.eax = 0u - c.eax;  // 0059DDE0 neg eax
            c.ebp = c.eax;  // 0059DDE2 mov ebp, eax
            goto loc_0059DE24;  // 0059DDE4 jmp 0x0059DE24
        }
        Push(c, 0x32u);  // 0059DDE6 push 0x32
        c.ebx = 0u;  // 0059DDE8 xor ebx, ebx
        CallAt(c, R32(0x92222Cu), 0x0059DDF0);  // 0059DDEA call [0x0092222C]
        c.ebp = c.eax;  // 0059DDF0 mov ebp, eax
        c.esp = c.esp + 0x4u;  // 0059DDF2 add esp, 0x04
        c.ebp = c.ebp + 0x78u;  // 0059DDF5 add ebp, 0x78
        c.xmm[0].f[0] = float(int32_t(c.ebp));  // 0059DDF8 cvtsi2ss xmm0, ebp
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x8074B8u));  // 0059DDFC mulss xmm0, [0x008074B8]
        goto loc_0059DE24;  // 0059DE04 jmp 0x0059DE24
    }
    Push(c, 0x14u);  // 0059DE06 push 0x14
    CallAt(c, R32(0x92222Cu), 0x0059DE0E);  // 0059DE08 call [0x0092222C]
    c.ebx = c.eax;  // 0059DE0E mov ebx, eax
    c.ebx = c.ebx + 0x46u;  // 0059DE10 add ebx, 0x46
    c.esp = c.esp + 0x4u;  // 0059DE13 add esp, 0x04
    c.ebp = 0u;  // 0059DE16 xor ebp, ebp
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 0059DE18 cvtsi2ss xmm0, ebx
loc_0059DE1C:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE98u));  // 0059DE1C mulss xmm0, [0x0083EE98]
loc_0059DE24:
    c.xmm[1] = c.xmm[0];  // 0059DE24 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EC24u));  // 0059DE27 mulss xmm1, [0x0083EC24]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0059DE2F movss [esp+0x30], xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 0059DE35 mulss xmm0, [0x0083EB24]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 0059DE3D movss [esp+0x34], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0059DE43 movss [esp+0x4C], xmm0
loc_0059DE49:
    c.ecx = c.esp + 0x98u;  // 0059DE49 lea ecx, [esp+0x98]
    Push(c, c.esi);  // 0059DE50 push esi
    Push(c, c.ecx);  // 0059DE51 push ecx
    CallAt(c, R32(0x922BA0u), 0x0059DE58);  // 0059DE52 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0059DE58 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0059DE5A mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 0059DE5D mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x8u);  // 0059DE61 mov edx, [eax+0x08]
    c.eax = c.esp + 0xACu;  // 0059DE64 lea eax, [esp+0xAC]
    W32(c.esp + 0x34u, c.edx);  // 0059DE6B mov [esp+0x34], edx
    c.xmm[0].f[0] = float(int32_t(c.ebp));  // 0059DE6F cvtsi2ss xmm0, ebp
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x34u));  // 0059DE73 addss xmm0, [esp+0x34]
    Push(c, c.esi);  // 0059DE79 push esi
    Push(c, c.eax);  // 0059DE7A push eax
    W32(c.esp + 0x38u, c.ecx);  // 0059DE7B mov [esp+0x38], ecx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0059DE7F movss [esp+0x20], xmm0
    CallAt(c, R32(0x922BA0u), 0x0059DE8B);  // 0059DE85 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0059DE8B mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0059DE8D mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0059DE90 mov eax, [eax+0x08]
    W32(c.esp + 0x90u, c.ecx);  // 0059DE93 mov [esp+0x90], ecx
    c.ecx = c.esp + 0x9Cu;  // 0059DE9A lea ecx, [esp+0x9C]
    Push(c, c.esi);  // 0059DEA1 push esi
    Push(c, c.ecx);  // 0059DEA2 push ecx
    W32(c.esp + 0x9Cu, c.edx);  // 0059DEA3 mov [esp+0x9C], edx
    W32(c.esp + 0xA0u, c.eax);  // 0059DEAA mov [esp+0xA0], eax
    CallAt(c, R32(0x922BA0u), 0x0059DEB7);  // 0059DEB1 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0059DEB7 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0059DEB9 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 0059DEBC mov [esp+0x3C], edx
    c.edx = R32(c.eax + 0x8u);  // 0059DEC0 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x64u);  // 0059DEC3 mov eax, [esp+0x64]
    Push(c, c.eax);  // 0059DEC7 push eax
    W32(c.esp + 0x44u, c.ecx);  // 0059DEC8 mov [esp+0x44], ecx
    c.ecx = R32(c.esp + 0x50u);  // 0059DECC mov ecx, [esp+0x50]
    Push(c, c.ecx);  // 0059DED0 push ecx
    W32(c.esp + 0x4Cu, c.edx);  // 0059DED1 mov [esp+0x4C], edx
    c.edx = R32(c.esp + 0x50u);  // 0059DED5 mov edx, [esp+0x50]
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 0059DED9 cvtsi2ss xmm0, ebx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x44u));  // 0059DEDD addss xmm0, [esp+0x44]
    Push(c, c.edx);  // 0059DEE3 push edx
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0059DEE4 movss [esp+0x94], xmm0
    LoadSS(c, 0, R32(c.esp + 0xA8u));  // 0059DEED movss xmm0, dword ptr [esp+0xA8]
    c.eax = c.esp + 0x94u;  // 0059DEF6 lea eax, [esp+0x94]
    Push(c, c.eax);  // 0059DEFD push eax
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 0059DEFE movss [esp+0x9C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 0059DF07 movss xmm0, dword ptr [esp+0x38]
    Push(c, c.esi);  // 0059DF0D push esi
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 0059DF0E movss [esp+0xA4], xmm0
    CallAt(c, R32(0x9227A8u), 0x0059DF1D);  // 0059DF17 call [0x009227A8]
    Push(c, 0x5u);  // 0059DF1D push 0x05
    CallAt(c, R32(0x92222Cu), 0x0059DF25);  // 0059DF1F call [0x0092222C]
    c.edi = c.eax;  // 0059DF25 mov edi, eax
    c.edi = c.edi + 0x5u;  // 0059DF27 add edi, 0x05
    c.eax = 0u;  // 0059DF2A xor eax, eax
    c.esp = c.esp + 0x30u;  // 0059DF2C add esp, 0x30
    SetLow8(c.ebx, 0u);  // 0059DF2F xor bl, bl
    c.ebp = 0u;  // 0059DF31 xor ebp, ebp
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 0059DF35 setnle al
    if (c.eax == 0) goto loc_0059E019;  // 0059DF3A jz 0x0059E019
loc_0059DF40:
    if ((c.ebx & 0xFF) != 0) goto loc_0059E009;  // 0059DF42 jnz 0x0059E009
    Push(c, 0x3ECCCCCDu);  // 0059DF48 push 0x3ECCCCCD
    CallAt(c, R32(0x922230u), 0x0059DF53);  // 0059DF4D call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83ECA0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0059DF53 fadd [0x0083ECA0]
    FstpF(c, c.esp);  // 0059DF59 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x0059DF61);  // 0059DF5C call 0x0011E4F0
    Push(c, 0x3F800000u);  // 0059DF61 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x0059DF6C);  // 0059DF66 call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 0059DF6C fld [0x0083EB24]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0059DF72 fxch st1
    c.esp = c.esp + 0x8u;  // 0059DF74 add esp, 0x08
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0059DF77 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0059DF79 fstp st0
    if (da >= db) {  // 0059DF7B jb 0x0059DFAE
        Push(c, 0x806228u);  // 0059DF7D push 0x806228
        c.ecx = c.esp + 0x34u;  // 0059DF82 lea ecx, [esp+0x34]
        CallAt(c, 0x0011EB50, 0x0059DF8B);  // 0059DF86 call 0x0011EB50
        Push(c, 0x0u);  // 0059DF8B push 0x00
        Push(c, 0x0u);  // 0059DF8D push 0x00
        Push(c, 0x0u);  // 0059DF8F push 0x00
        c.ecx = c.esp + 0x3Cu;  // 0059DF91 lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 0059DF95 push ecx
        Push(c, c.esi);  // 0059DF96 push esi
        W32(c.esp + 0xCCu, 0x4u);  // 0059DF97 mov dword ptr [esp+0xCC], 0x04
        CallAt(c, R32(0x9221DCu), 0x0059DFA8);  // 0059DFA2 call [0x009221DC]
        c.ecx = c.esp + 0x44u;  // 0059DFA8 lea ecx, [esp+0x44]
        goto loc_0059DFDD;  // 0059DFAC jmp 0x0059DFDD
    }
    Push(c, 0x80618Cu);  // 0059DFAE push 0x80618C
    c.ecx = c.esp + 0x38u;  // 0059DFB3 lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x0059DFBC);  // 0059DFB7 call 0x0011EB50
    Push(c, 0x0u);  // 0059DFBC push 0x00
    Push(c, 0x0u);  // 0059DFBE push 0x00
    Push(c, 0x0u);  // 0059DFC0 push 0x00
    c.edx = c.esp + 0x40u;  // 0059DFC2 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0059DFC6 push edx
    Push(c, c.esi);  // 0059DFC7 push esi
    W32(c.esp + 0xCCu, 0x5u);  // 0059DFC8 mov dword ptr [esp+0xCC], 0x05
    CallAt(c, R32(0x9221DCu), 0x0059DFD9);  // 0059DFD3 call [0x009221DC]
    c.ecx = c.esp + 0x48u;  // 0059DFD9 lea ecx, [esp+0x48]
loc_0059DFDD:
    c.esp = c.esp + 0x14u;  // 0059DFDD add esp, 0x14
    W32(c.esp + 0xB8u, 0xFFFFFFFFu);  // 0059DFE0 mov dword ptr [esp+0xB8], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0059DFF0);  // 0059DFEB call 0x0011D640
    Push(c, 0x3u);  // 0059DFF0 push 0x03
    SetLow8(c.ebx, 0x1u);  // 0059DFF2 mov bl, 0x01
    CallAt(c, R32(0x92222Cu), 0x0059DFFA);  // 0059DFF4 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0059DFFA add esp, 0x04
    if (c.eax != 0x1u) {  // 0059E000 jz 0x0059E007
        if (c.eax != 0x2u) goto loc_0059E009;  // 0059E005 jnz 0x0059E009
    }
    SetLow8(c.ebx, 0u);  // 0059E007 xor bl, bl
loc_0059E009:
    c.ebp = c.ebp + 1u;  // 0059E009 inc ebp
    c.eax = 0u;  // 0059E00A xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) < int32_t(c.edi)) ? 1u : 0u);  // 0059E00E setl al
    if (c.eax != 0) goto loc_0059DF40;  // 0059E013 jnz 0x0059DF40
loc_0059E019:
    c.eax = 0x2A63B2D6u;  // 0059E019 mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 0059E01E push eax
    Push(c, c.ecx);  // 0059E01F push ecx
    c.eax = c.esp;  // 0059E020 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0059E022 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0059E026 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0059E02D);  // 0059E028 call 0x0011E570
    Push(c, c.esi);  // 0059E02D push esi
    CallAt(c, R32(0x922214u), 0x0059E034);  // 0059E02E call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0059E034 add esp, 0x0C
    if (c.eax == 0) goto loc_0059E0AF;  // 0059E039 jz 0x0059E0AF
    Push(c, c.esi);  // 0059E03B push esi
    CallAt(c, 0x0011DB20, 0x0059E041);  // 0059E03C call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0059E041 add esp, 0x04
    if (c.eax == 0) goto loc_0059E0AF;  // 0059E046 jz 0x0059E0AF
    Push(c, 0x3768B8u);  // 0059E048 push 0x3768B8
    c.ecx = c.eax;  // 0059E04D mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0059E054);  // 0059E04F call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0059E056 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0059E05C jz 0x0059E062
        c.eax = R32(c.eax);  // 0059E05E mov eax, [eax]
        goto loc_0059E064;  // 0059E060 jmp 0x0059E064
    }
    c.eax = c.ecx;  // 0059E062 mov eax, ecx
loc_0059E064:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0059E066 setnz al
    if ((c.eax & 0xFF) == 0) goto loc_0059E0AF;  // 0059E06B jz 0x0059E0AF
    Push(c, c.esi);  // 0059E06D push esi
    CallAt(c, 0x0011DB20, 0x0059E073);  // 0059E06E call 0x0011DB20
    c.edi = c.eax;  // 0059E073 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0059E075 add esp, 0x04
    if (c.edi == 0) {  // 0059E07A jnz 0x0059E081
        c.edi = 0x922E94u;  // 0059E07C mov edi, 0x922E94
    }
    Push(c, 0x3768B8u);  // 0059E081 push 0x3768B8
    c.ecx = c.edi;  // 0059E086 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0059E08D);  // 0059E088 call 0x0011DB70
    if (c.eax == 0) {  // 0059E08F jnz 0x0059E0A3
        c.eax = R32(0x922EC0u);  // 0059E091 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0059E096 push eax
        Push(c, 0x3768B8u);  // 0059E097 push 0x3768B8
        c.ecx = c.edi;  // 0059E09C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0059E0A3);  // 0059E09E call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0059E0A3 mov eax, [eax]
    Push(c, c.eax);  // 0059E0A5 push eax
    CallAt(c, R32(0x9221F4u), 0x0059E0AC);  // 0059E0A6 call [0x009221F4]
    c.esp = c.esp + 0x4u;  // 0059E0AC add esp, 0x04
loc_0059E0AF:
    Push(c, 0x3F800000u);  // 0059E0AF push 0x3F800000
    CallAt(c, R32(0x922230u), 0x0059E0BA);  // 0059E0B4 call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 0059E0BA fld [0x0083EB24]
    c.esp = c.esp + 0x4u;  // 0059E0C0 add esp, 0x04
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0059E0C3 fxch st1
    Push(c, c.ecx);  // 0059E0C5 push ecx
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0059E0C6 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0059E0C8 fstp st0
    W32(c.esp + 0x14u, c.esp);  // 0059E0CA mov [esp+0x14], esp
    c.ecx = c.esp;  // 0059E0CE mov ecx, esp
    if (da >= db) {  // 0059E0D0 jb 0x0059E0F9
        Push(c, 0x805920u);  // 0059E0D2 push 0x805920
        CallAt(c, 0x0011EB50, 0x0059E0DC);  // 0059E0D7 call 0x0011EB50
        c.edi = R32(c.esp + 0x48u);  // 0059E0DC mov edi, [esp+0x48]
        Push(c, c.ecx);  // 0059E0E0 push ecx
        c.eax = c.esp;  // 0059E0E1 mov eax, esp
        W32(c.eax, c.edi);  // 0059E0E3 mov [eax], edi
        c.eax = c.esp + 0x18u;  // 0059E0E5 lea eax, [esp+0x18]
        W32(c.esp + 0x18u, c.esp);  // 0059E0E9 mov [esp+0x18], esp
        Push(c, c.eax);  // 0059E0ED push eax
        CallAt(c, 0x0056F060, 0x0059E0F3);  // 0059E0EE call 0x0056F060
        c.ebp = R32(c.esp + 0x54u);  // 0059E0F3 mov ebp, [esp+0x54]
        goto loc_0059E11E;  // 0059E0F7 jmp 0x0059E11E
    }
    Push(c, 0x80590Cu);  // 0059E0F9 push 0x80590C
    CallAt(c, 0x0011EB50, 0x0059E103);  // 0059E0FE call 0x0011EB50
    c.ebp = R32(c.esp + 0x4Cu);  // 0059E103 mov ebp, [esp+0x4C]
    Push(c, c.ecx);  // 0059E107 push ecx
    c.eax = c.esp;  // 0059E108 mov eax, esp
    c.ecx = c.esp + 0x18u;  // 0059E10A lea ecx, [esp+0x18]
    W32(c.esp + 0x18u, c.esp);  // 0059E10E mov [esp+0x18], esp
    Push(c, c.ecx);  // 0059E112 push ecx
    W32(c.eax, c.ebp);  // 0059E113 mov [eax], ebp
    CallAt(c, 0x0056F060, 0x0059E11A);  // 0059E115 call 0x0056F060
    c.edi = R32(c.esp + 0x50u);  // 0059E11A mov edi, [esp+0x50]
loc_0059E11E:
    c.esp = c.esp + 0xCu;  // 0059E11E add esp, 0x0C
    Push(c, c.edi);  // 0059E121 push edi
    CallAt(c, R32(0x922214u), 0x0059E128);  // 0059E122 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0059E128 add esp, 0x04
    if (c.eax == 0) goto loc_0059E161;  // 0059E12D jz 0x0059E161
    Push(c, c.edi);  // 0059E12F push edi
    CallAt(c, 0x0011DB20, 0x0059E135);  // 0059E130 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0059E135 add esp, 0x04
    if (c.eax == 0) goto loc_0059E161;  // 0059E13A jz 0x0059E161
    Push(c, 0x3768B8u);  // 0059E13C push 0x3768B8
    c.ecx = c.eax;  // 0059E141 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0059E148);  // 0059E143 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0059E14A mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0059E150 jz 0x0059E156
        c.eax = R32(c.eax);  // 0059E152 mov eax, [eax]
        goto loc_0059E158;  // 0059E154 jmp 0x0059E158
    }
    c.eax = c.ecx;  // 0059E156 mov eax, ecx
loc_0059E158:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0059E15A setnz al
    if ((c.eax & 0xFF) != 0) goto loc_0059E1C4;  // 0059E15F jnz 0x0059E1C4
loc_0059E161:
    Push(c, c.ecx);  // 0059E161 push ecx
    c.ecx = c.esp;  // 0059E162 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0059E164 mov [esp+0x14], esp
    Push(c, 0x80575Cu);  // 0059E168 push 0x80575C
    CallAt(c, 0x0011EB50, 0x0059E172);  // 0059E16D call 0x0011EB50
    Push(c, c.ecx);  // 0059E172 push ecx
    c.eax = c.esp;  // 0059E173 mov eax, esp
    c.edx = c.esp + 0x84u;  // 0059E175 lea edx, [esp+0x84]
    W32(c.esp + 0x18u, c.esp);  // 0059E17C mov [esp+0x18], esp
    Push(c, c.edx);  // 0059E180 push edx
    W32(c.eax, c.edi);  // 0059E181 mov [eax], edi
    CallAt(c, 0x0056F060, 0x0059E188);  // 0059E183 call 0x0056F060
    Push(c, c.edi);  // 0059E188 push edi
    c.ebx = c.eax;  // 0059E189 mov ebx, eax
    CallAt(c, 0x0011DB20, 0x0059E190);  // 0059E18B call 0x0011DB20
    c.edi = c.eax;  // 0059E190 mov edi, eax
    c.esp = c.esp + 0x10u;  // 0059E192 add esp, 0x10
    if (c.edi == 0) {  // 0059E197 jnz 0x0059E19E
        c.edi = 0x922E94u;  // 0059E199 mov edi, 0x922E94
    }
    Push(c, 0x3768B8u);  // 0059E19E push 0x3768B8
    c.ecx = c.edi;  // 0059E1A3 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0059E1AA);  // 0059E1A5 call 0x0011DB70
    if (c.eax == 0) {  // 0059E1AC jnz 0x0059E1C0
        c.eax = R32(0x922EC0u);  // 0059E1AE mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0059E1B3 push eax
        Push(c, 0x3768B8u);  // 0059E1B4 push 0x3768B8
        c.ecx = c.edi;  // 0059E1B9 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0059E1C0);  // 0059E1BB call 0x0011EA10
    }
    c.ecx = R32(c.ebx);  // 0059E1C0 mov ecx, [ebx]
    W32(c.eax, c.ecx);  // 0059E1C2 mov [eax], ecx
loc_0059E1C4:
    Push(c, c.ebp);  // 0059E1C4 push ebp
    CallAt(c, R32(0x922214u), 0x0059E1CB);  // 0059E1C5 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0059E1CB add esp, 0x04
    if (c.eax == 0) goto loc_0059E204;  // 0059E1D0 jz 0x0059E204
    Push(c, c.ebp);  // 0059E1D2 push ebp
    CallAt(c, 0x0011DB20, 0x0059E1D8);  // 0059E1D3 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0059E1D8 add esp, 0x04
    if (c.eax == 0) goto loc_0059E204;  // 0059E1DD jz 0x0059E204
    Push(c, 0x3768B8u);  // 0059E1DF push 0x3768B8
    c.ecx = c.eax;  // 0059E1E4 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0059E1EB);  // 0059E1E6 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0059E1ED mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0059E1F3 jz 0x0059E1F9
        c.eax = R32(c.eax);  // 0059E1F5 mov eax, [eax]
        goto loc_0059E1FB;  // 0059E1F7 jmp 0x0059E1FB
    }
    c.eax = c.ecx;  // 0059E1F9 mov eax, ecx
loc_0059E1FB:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0059E1FD setnz al
    if ((c.eax & 0xFF) != 0) goto loc_0059E267;  // 0059E202 jnz 0x0059E267
loc_0059E204:
    Push(c, c.ecx);  // 0059E204 push ecx
    c.ecx = c.esp;  // 0059E205 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0059E207 mov [esp+0x14], esp
    Push(c, 0x8061C8u);  // 0059E20B push 0x8061C8
    CallAt(c, 0x0011EB50, 0x0059E215);  // 0059E210 call 0x0011EB50
    Push(c, c.ecx);  // 0059E215 push ecx
    c.eax = c.esp;  // 0059E216 mov eax, esp
    c.edx = c.esp + 0x84u;  // 0059E218 lea edx, [esp+0x84]
    W32(c.esp + 0x18u, c.esp);  // 0059E21F mov [esp+0x18], esp
    Push(c, c.edx);  // 0059E223 push edx
    W32(c.eax, c.ebp);  // 0059E224 mov [eax], ebp
    CallAt(c, 0x0056F060, 0x0059E22B);  // 0059E226 call 0x0056F060
    Push(c, c.ebp);  // 0059E22B push ebp
    c.ebx = c.eax;  // 0059E22C mov ebx, eax
    CallAt(c, 0x0011DB20, 0x0059E233);  // 0059E22E call 0x0011DB20
    c.edi = c.eax;  // 0059E233 mov edi, eax
    c.esp = c.esp + 0x10u;  // 0059E235 add esp, 0x10
    if (c.edi == 0) {  // 0059E23A jnz 0x0059E241
        c.edi = 0x922E94u;  // 0059E23C mov edi, 0x922E94
    }
    Push(c, 0x3768B8u);  // 0059E241 push 0x3768B8
    c.ecx = c.edi;  // 0059E246 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0059E24D);  // 0059E248 call 0x0011DB70
    if (c.eax == 0) {  // 0059E24F jnz 0x0059E263
        c.eax = R32(0x922EC0u);  // 0059E251 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0059E256 push eax
        Push(c, 0x3768B8u);  // 0059E257 push 0x3768B8
        c.ecx = c.edi;  // 0059E25C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0059E263);  // 0059E25E call 0x0011EA10
    }
    c.ecx = R32(c.ebx);  // 0059E263 mov ecx, [ebx]
    W32(c.eax, c.ecx);  // 0059E265 mov [eax], ecx
loc_0059E267:
    c.edx = R32(c.esp + 0x20u);  // 0059E267 mov edx, [esp+0x20]
    Push(c, c.edx);  // 0059E26B push edx
    CallAt(c, R32(0x9221F4u), 0x0059E272);  // 0059E26C call [0x009221F4]
    c.ecx = c.esp;  // 0059E272 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0059E274 mov [esp+0x14], esp
    Push(c, 0x805D7Cu);  // 0059E278 push 0x805D7C
    CallAt(c, 0x0011EB50, 0x0059E282);  // 0059E27D call 0x0011EB50
    Push(c, c.ecx);  // 0059E282 push ecx
    c.eax = c.esp;  // 0059E283 mov eax, esp
    W32(c.eax, c.esi);  // 0059E285 mov [eax], esi
    c.eax = c.esp + 0x18u;  // 0059E287 lea eax, [esp+0x18]
    W32(c.esp + 0x18u, c.esp);  // 0059E28B mov [esp+0x18], esp
    Push(c, c.eax);  // 0059E28F push eax
    CallAt(c, 0x0056F060, 0x0059E295);  // 0059E290 call 0x0056F060
    c.edi = R32(c.esp + 0x50u);  // 0059E295 mov edi, [esp+0x50]
    c.ecx = c.esp + 0x98u;  // 0059E299 lea ecx, [esp+0x98]
    Push(c, c.edi);  // 0059E2A0 push edi
    Push(c, c.ecx);  // 0059E2A1 push ecx
    CallAt(c, R32(0x922B20u), 0x0059E2A8);  // 0059E2A2 call [0x00922B20]
    c.edx = R32(c.eax);  // 0059E2A8 mov edx, [eax]
    W32(c.esp + 0x68u, c.edx);  // 0059E2AA mov [esp+0x68], edx
    c.ecx = R32(c.eax + 0x4u);  // 0059E2AE mov ecx, [eax+0x04]
    W32(c.esp + 0x6Cu, c.ecx);  // 0059E2B1 mov [esp+0x6C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0059E2B5 mov edx, [eax+0x08]
    Push(c, 0x43FA0000u);  // 0059E2B8 push 0x43FA0000
    W32(c.esp + 0x74u, c.edx);  // 0059E2BD mov [esp+0x74], edx
    CallAt(c, R32(0x922230u), 0x0059E2C7);  // 0059E2C1 call [0x00922230]
    LoadSS(c, 0, R32(c.esp + 0x84u));  // 0059E2C7 movss xmm0, dword ptr [esp+0x84]
    LoadSS(c, 1, R32(c.esp + 0x80u));  // 0059E2D0 movss xmm1, dword ptr [esp+0x80]
    FstpF(c, c.esp + 0x38u);  // 0059E2D9 fstp [esp+0x38]
    x87_push(c, double(F(c.esp + 0x7Cu)));  // 0059E2DD fld [esp+0x7C]
    LoadSS(c, 2, R32(c.esp + 0x38u));  // 0059E2E1 movss xmm2, dword ptr [esp+0x38]
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0059E2E7 fmul [esp+0x38]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0059E2EB mulss xmm0, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0059E2EF mulss xmm1, xmm2
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0059E2F3 movss [esp+0x40], xmm1
    c.ecx = R32(c.esp + 0x40u);  // 0059E2F9 mov ecx, [esp+0x40]
    FstpF(c, c.esp + 0x3Cu);  // 0059E2FD fstp [esp+0x3C]
    c.eax = R32(c.esp + 0x3Cu);  // 0059E301 mov eax, [esp+0x3C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0059E305 movss [esp+0x44], xmm0
    c.edx = R32(c.esp + 0x44u);  // 0059E30B mov edx, [esp+0x44]
    Push(c, 0x43FA0000u);  // 0059E30F push 0x43FA0000
    W32(c.esp + 0x30u, c.eax);  // 0059E314 mov [esp+0x30], eax
    W32(c.esp + 0x34u, c.ecx);  // 0059E318 mov [esp+0x34], ecx
    W32(c.esp + 0x38u, c.edx);  // 0059E31C mov [esp+0x38], edx
    CallAt(c, R32(0x922230u), 0x0059E326);  // 0059E320 call [0x00922230]
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 0059E326 movss xmm0, dword ptr [esp+0x5C]
    LoadSS(c, 1, R32(c.esp + 0x58u));  // 0059E32C movss xmm1, dword ptr [esp+0x58]
    LoadSS(c, 2, R32(c.esp + 0x54u));  // 0059E332 movss xmm2, dword ptr [esp+0x54]
    { uint32_t ea = (uint32_t)(0x7F6180u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0059E338 fsubr [0x007F6180]
    Push(c, 0x3E8u);  // 0059E33E push 0x3E8
    FstpF(c, c.esp + 0x30u);  // 0059E343 fstp [esp+0x30]
    LoadSS(c, 3, R32(c.esp + 0x30u));  // 0059E347 movss xmm3, dword ptr [esp+0x30]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0059E34D mulss xmm1, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0059E351 mulss xmm2, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0059E355 mulss xmm0, xmm3
    LoadSS(c, 3, R32(c.esp + 0x34u));  // 0059E359 movss xmm3, dword ptr [esp+0x34]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0059E35F addss xmm3, xmm2
    LoadSS(c, 2, R32(c.esp + 0x38u));  // 0059E363 movss xmm2, dword ptr [esp+0x38]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0059E369 addss xmm2, xmm1
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 0059E36D movss xmm1, dword ptr [esp+0x3C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0059E373 addss xmm1, xmm0
    W32(c.esp + 0x34u, c.xmm[3].u[0]);  // 0059E377 movss [esp+0x34], xmm3
    W32(c.esp + 0x38u, c.xmm[2].u[0]);  // 0059E37D movss [esp+0x38], xmm2
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 0059E383 movss [esp+0x3C], xmm1
    CallAt(c, R32(0x92222Cu), 0x0059E38F);  // 0059E389 call [0x0092222C]
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 0059E38F movss xmm1, dword ptr [esp+0x34]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 0059E395 movss [esp+0x34], xmm1
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 0059E39B movss xmm1, dword ptr [esp+0x38]
    c.ecx = 0x1F4u;  // 0059E3A1 mov ecx, 0x1F4
    c.ecx = c.ecx - c.eax;  // 0059E3A6 sub ecx, eax
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 0059E3A8 movss [esp+0x38], xmm1
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 0059E3AE movss xmm1, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0059E3B4 cvtsi2ss xmm0, ecx
    c.ebx = 0u;  // 0059E3B8 xor ebx, ebx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0059E3BA addss xmm1, xmm0
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 0059E3BE movss [esp+0x3C], xmm1
    Push(c, c.ebx);  // 0059E3C4 push ebx
    Push(c, 0x3F800000u);  // 0059E3C5 push 0x3F800000
    c.edx = c.esp + 0x3Cu;  // 0059E3CA lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0059E3CE push edx
    c.eax = c.esp + 0x80u;  // 0059E3CF lea eax, [esp+0x80]
    Push(c, c.eax);  // 0059E3D6 push eax
    Push(c, c.edi);  // 0059E3D7 push edi
    CallAt(c, R32(0x9228DCu), 0x0059E3DE);  // 0059E3D8 call [0x009228DC]
    Push(c, c.ebx);  // 0059E3DE push ebx
    CallAt(c, 0x0011E540, 0x0059E3E4);  // 0059E3DF call 0x0011E540
    c.edi = R32(c.esp + 0x98u);  // 0059E3E4 mov edi, [esp+0x98]
    c.ecx = c.esp + 0xC4u;  // 0059E3EB lea ecx, [esp+0xC4]
    Push(c, c.edi);  // 0059E3F2 push edi
    Push(c, c.ecx);  // 0059E3F3 push ecx
    CallAt(c, R32(0x922B20u), 0x0059E3FA);  // 0059E3F4 call [0x00922B20]
    c.edx = R32(c.eax);  // 0059E3FA mov edx, [eax]
    W32(c.esp + 0x94u, c.edx);  // 0059E3FC mov [esp+0x94], edx
    c.ecx = R32(c.eax + 0x4u);  // 0059E403 mov ecx, [eax+0x04]
    W32(c.esp + 0x98u, c.ecx);  // 0059E406 mov [esp+0x98], ecx
    c.edx = R32(c.eax + 0x8u);  // 0059E40D mov edx, [eax+0x08]
    c.esp = c.esp + 0x40u;  // 0059E410 add esp, 0x40
    Push(c, 0x43FA0000u);  // 0059E413 push 0x43FA0000
    W32(c.esp + 0x60u, c.edx);  // 0059E418 mov [esp+0x60], edx
    CallAt(c, R32(0x922230u), 0x0059E422);  // 0059E41C call [0x00922230]
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 0059E422 movss xmm0, dword ptr [esp+0x70]
    LoadSS(c, 1, R32(c.esp + 0x6Cu));  // 0059E428 movss xmm1, dword ptr [esp+0x6C]
    FstpF(c, c.esp + 0x24u);  // 0059E42E fstp [esp+0x24]
    x87_push(c, double(F(c.esp + 0x24u)));  // 0059E432 fld [esp+0x24]
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 0059E436 movss xmm2, dword ptr [esp+0x24]
    { uint32_t ea = (uint32_t)(c.esp + 0x68u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0059E43C fmul [esp+0x68]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0059E440 mulss xmm0, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0059E444 mulss xmm1, xmm2
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0059E448 movss [esp+0x2C], xmm1
    c.ecx = R32(c.esp + 0x2Cu);  // 0059E44E mov ecx, [esp+0x2C]
    FstpF(c, c.esp + 0x28u);  // 0059E452 fstp [esp+0x28]
    c.eax = R32(c.esp + 0x28u);  // 0059E456 mov eax, [esp+0x28]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0059E45A movss [esp+0x30], xmm0
    c.edx = R32(c.esp + 0x30u);  // 0059E460 mov edx, [esp+0x30]
    Push(c, 0xC3FA0000u);  // 0059E464 push 0xC3FA0000
    W32(c.esp + 0x1Cu, c.eax);  // 0059E469 mov [esp+0x1C], eax
    W32(c.esp + 0x20u, c.ecx);  // 0059E46D mov [esp+0x20], ecx
    W32(c.esp + 0x24u, c.edx);  // 0059E471 mov [esp+0x24], edx
    CallAt(c, R32(0x922230u), 0x0059E47B);  // 0059E475 call [0x00922230]
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 0059E47B movss xmm1, dword ptr [esp+0x48]
    LoadSS(c, 2, R32(c.esp + 0x44u));  // 0059E481 movss xmm2, dword ptr [esp+0x44]
    LoadSS(c, 3, R32(c.esp + 0x1Cu));  // 0059E487 movss xmm3, dword ptr [esp+0x1C]
    FstpF(c, c.esp + 0x18u);  // 0059E48D fstp [esp+0x18]
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0059E491 movss xmm0, dword ptr [esp+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0059E497 mulss xmm1, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0059E49B mulss xmm2, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x40u));  // 0059E49F mulss xmm0, [esp+0x40]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0059E4A5 addss xmm3, xmm0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0059E4A9 movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0059E4AF addss xmm0, xmm2
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0059E4B3 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0059E4B9 movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0059E4BF addss xmm0, xmm1
    Push(c, 0x3E8u);  // 0059E4C3 push 0x3E8
    W32(c.esp + 0x20u, c.xmm[3].u[0]);  // 0059E4C8 movss [esp+0x20], xmm3
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0059E4CE movss [esp+0x28], xmm0
    CallAt(c, R32(0x92222Cu), 0x0059E4DA);  // 0059E4D4 call [0x0092222C]
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 0059E4DA movss xmm1, dword ptr [esp+0x20]
    Push(c, c.ebx);  // 0059E4E0 push ebx
    Push(c, 0x3F800000u);  // 0059E4E1 push 0x3F800000
    c.ecx = 0x1F4u;  // 0059E4E6 mov ecx, 0x1F4
    c.ecx = c.ecx - c.eax;  // 0059E4EB sub ecx, eax
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0059E4ED movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0059E4F3 movss xmm1, dword ptr [esp+0x2C]
    c.edx = c.esp + 0x28u;  // 0059E4F9 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0059E4FD push edx
    c.eax = c.esp + 0x6Cu;  // 0059E4FE lea eax, [esp+0x6C]
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0059E502 movss [esp+0x30], xmm1
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 0059E508 movss xmm1, dword ptr [esp+0x34]
    Push(c, c.eax);  // 0059E50E push eax
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0059E50F cvtsi2ss xmm0, ecx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0059E513 addss xmm1, xmm0
    Push(c, c.edi);  // 0059E517 push edi
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 0059E518 movss [esp+0x3C], xmm1
    CallAt(c, R32(0x9228DCu), 0x0059E524);  // 0059E51E call [0x009228DC]
    Push(c, c.ebx);  // 0059E524 push ebx
    CallAt(c, 0x0011E540, 0x0059E52A);  // 0059E525 call 0x0011E540
    c.edi = R32(c.esp + 0x74u);  // 0059E52A mov edi, [esp+0x74]
    c.ecx = c.esp + 0xB0u;  // 0059E52E lea ecx, [esp+0xB0]
    Push(c, c.edi);  // 0059E535 push edi
    Push(c, c.ecx);  // 0059E536 push ecx
    CallAt(c, R32(0x922B20u), 0x0059E53D);  // 0059E537 call [0x00922B20]
    c.edx = R32(c.eax);  // 0059E53D mov edx, [eax]
    W32(c.esp + 0x80u, c.edx);  // 0059E53F mov [esp+0x80], edx
    c.ecx = R32(c.eax + 0x4u);  // 0059E546 mov ecx, [eax+0x04]
    W32(c.esp + 0x84u, c.ecx);  // 0059E549 mov [esp+0x84], ecx
    c.edx = R32(c.eax + 0x8u);  // 0059E550 mov edx, [eax+0x08]
    Push(c, 0x43FA0000u);  // 0059E553 push 0x43FA0000
    W32(c.esp + 0x8Cu, c.edx);  // 0059E558 mov [esp+0x8C], edx
    CallAt(c, R32(0x922230u), 0x0059E565);  // 0059E55F call [0x00922230]
    LoadSS(c, 0, R32(c.esp + 0x9Cu));  // 0059E565 movss xmm0, dword ptr [esp+0x9C]
    LoadSS(c, 1, R32(c.esp + 0x98u));  // 0059E56E movss xmm1, dword ptr [esp+0x98]
    FstpF(c, c.esp + 0x50u);  // 0059E577 fstp [esp+0x50]
    x87_push(c, double(F(c.esp + 0x50u)));  // 0059E57B fld [esp+0x50]
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 0059E57F movss xmm2, dword ptr [esp+0x50]
    { uint32_t ea = (uint32_t)(c.esp + 0x94u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0059E585 fmul [esp+0x94]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0059E58C mulss xmm0, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0059E590 mulss xmm1, xmm2
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 0059E594 movss [esp+0x58], xmm1
    c.ecx = R32(c.esp + 0x58u);  // 0059E59A mov ecx, [esp+0x58]
    FstpF(c, c.esp + 0x54u);  // 0059E59E fstp [esp+0x54]
    c.eax = R32(c.esp + 0x54u);  // 0059E5A2 mov eax, [esp+0x54]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0059E5A6 movss [esp+0x5C], xmm0
    c.edx = R32(c.esp + 0x5Cu);  // 0059E5AC mov edx, [esp+0x5C]
    Push(c, 0x43FA0000u);  // 0059E5B0 push 0x43FA0000
    W32(c.esp + 0x48u, c.eax);  // 0059E5B5 mov [esp+0x48], eax
    W32(c.esp + 0x4Cu, c.ecx);  // 0059E5B9 mov [esp+0x4C], ecx
    W32(c.esp + 0x50u, c.edx);  // 0059E5BD mov [esp+0x50], edx
    CallAt(c, R32(0x922230u), 0x0059E5C7);  // 0059E5C1 call [0x00922230]
    LoadSS(c, 1, R32(c.esp + 0x74u));  // 0059E5C7 movss xmm1, dword ptr [esp+0x74]
    LoadSS(c, 2, R32(c.esp + 0x70u));  // 0059E5CD movss xmm2, dword ptr [esp+0x70]
    LoadSS(c, 3, R32(c.esp + 0x48u));  // 0059E5D3 movss xmm3, dword ptr [esp+0x48]
    FstpF(c, c.esp + 0x44u);  // 0059E5D9 fstp [esp+0x44]
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0059E5DD movss xmm0, dword ptr [esp+0x44]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0059E5E3 mulss xmm1, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0059E5E7 mulss xmm2, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x6Cu));  // 0059E5EB mulss xmm0, [esp+0x6C]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0059E5F1 addss xmm3, xmm0
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 0059E5F5 movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0059E5FB addss xmm0, xmm2
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0059E5FF movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 0059E605 movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0059E60B addss xmm0, xmm1
    Push(c, 0x3E8u);  // 0059E60F push 0x3E8
    W32(c.esp + 0x4Cu, c.xmm[3].u[0]);  // 0059E614 movss [esp+0x4C], xmm3
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0059E61A movss [esp+0x54], xmm0
    CallAt(c, R32(0x92222Cu), 0x0059E626);  // 0059E620 call [0x0092222C]
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 0059E626 movss xmm1, dword ptr [esp+0x4C]
    Push(c, c.ebx);  // 0059E62C push ebx
    Push(c, 0x3F800000u);  // 0059E62D push 0x3F800000
    c.ecx = 0x1F4u;  // 0059E632 mov ecx, 0x1F4
    c.ecx = c.ecx - c.eax;  // 0059E637 sub ecx, eax
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 0059E639 movss [esp+0x54], xmm1
    LoadSS(c, 1, R32(c.esp + 0x58u));  // 0059E63F movss xmm1, dword ptr [esp+0x58]
    c.edx = c.esp + 0x54u;  // 0059E645 lea edx, [esp+0x54]
    Push(c, c.edx);  // 0059E649 push edx
    c.eax = c.esp + 0x98u;  // 0059E64A lea eax, [esp+0x98]
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 0059E651 movss [esp+0x5C], xmm1
    LoadSS(c, 1, R32(c.esp + 0x60u));  // 0059E657 movss xmm1, dword ptr [esp+0x60]
    Push(c, c.eax);  // 0059E65D push eax
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0059E65E cvtsi2ss xmm0, ecx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0059E662 addss xmm1, xmm0
    Push(c, c.edi);  // 0059E666 push edi
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 0059E667 movss [esp+0x68], xmm1
    CallAt(c, R32(0x9228DCu), 0x0059E673);  // 0059E66D call [0x009228DC]
    c.esp = c.esp + 0x4Cu;  // 0059E673 add esp, 0x4C
    Push(c, c.ebx);  // 0059E676 push ebx
    CallAt(c, 0x0011E540, 0x0059E67C);  // 0059E677 call 0x0011E540
    c.edi = R32(c.esp + 0x4Cu);  // 0059E67C mov edi, [esp+0x4C]
    c.ecx = c.esp + 0x90u;  // 0059E680 lea ecx, [esp+0x90]
    Push(c, c.edi);  // 0059E687 push edi
    Push(c, c.ecx);  // 0059E688 push ecx
    CallAt(c, R32(0x922B20u), 0x0059E68F);  // 0059E689 call [0x00922B20]
    c.edx = R32(c.eax);  // 0059E68F mov edx, [eax]
    W32(c.esp + 0x60u, c.edx);  // 0059E691 mov [esp+0x60], edx
    c.ecx = R32(c.eax + 0x4u);  // 0059E695 mov ecx, [eax+0x04]
    W32(c.esp + 0x64u, c.ecx);  // 0059E698 mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x8u);  // 0059E69C mov edx, [eax+0x08]
    Push(c, 0xC3FA0000u);  // 0059E69F push 0xC3FA0000
    W32(c.esp + 0x6Cu, c.edx);  // 0059E6A4 mov [esp+0x6C], edx
    CallAt(c, R32(0x922230u), 0x0059E6AE);  // 0059E6A8 call [0x00922230]
    LoadSS(c, 0, R32(c.esp + 0x7Cu));  // 0059E6AE movss xmm0, dword ptr [esp+0x7C]
    LoadSS(c, 1, R32(c.esp + 0x78u));  // 0059E6B4 movss xmm1, dword ptr [esp+0x78]
    FstpF(c, c.esp + 0x30u);  // 0059E6BA fstp [esp+0x30]
    x87_push(c, double(F(c.esp + 0x30u)));  // 0059E6BE fld [esp+0x30]
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 0059E6C2 movss xmm2, dword ptr [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x74u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0059E6C8 fmul [esp+0x74]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0059E6CC mulss xmm0, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0059E6D0 mulss xmm1, xmm2
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 0059E6D4 movss [esp+0x38], xmm1
    c.ecx = R32(c.esp + 0x38u);  // 0059E6DA mov ecx, [esp+0x38]
    FstpF(c, c.esp + 0x34u);  // 0059E6DE fstp [esp+0x34]
    c.eax = R32(c.esp + 0x34u);  // 0059E6E2 mov eax, [esp+0x34]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0059E6E6 movss [esp+0x3C], xmm0
    c.edx = R32(c.esp + 0x3Cu);  // 0059E6EC mov edx, [esp+0x3C]
    Push(c, 0x43FA0000u);  // 0059E6F0 push 0x43FA0000
    W32(c.esp + 0x28u, c.eax);  // 0059E6F5 mov [esp+0x28], eax
    W32(c.esp + 0x2Cu, c.ecx);  // 0059E6F9 mov [esp+0x2C], ecx
    W32(c.esp + 0x30u, c.edx);  // 0059E6FD mov [esp+0x30], edx
    CallAt(c, R32(0x922230u), 0x0059E707);  // 0059E701 call [0x00922230]
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 0059E707 movss xmm1, dword ptr [esp+0x54]
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 0059E70D movss xmm2, dword ptr [esp+0x50]
    LoadSS(c, 3, R32(c.esp + 0x28u));  // 0059E713 movss xmm3, dword ptr [esp+0x28]
    { uint32_t ea = (uint32_t)(0x7F6180u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0059E719 fsubr [0x007F6180]
    Push(c, 0x1F4u);  // 0059E71F push 0x1F4
    FstpF(c, c.esp + 0x28u);  // 0059E724 fstp [esp+0x28]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0059E728 movss xmm0, dword ptr [esp+0x28]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0059E72E mulss xmm1, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0059E732 mulss xmm2, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x50u));  // 0059E736 mulss xmm0, [esp+0x50]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0059E73C addss xmm3, xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0059E740 movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0059E746 addss xmm0, xmm2
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0059E74A movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0059E750 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0059E756 addss xmm0, xmm1
    W32(c.esp + 0x2Cu, c.xmm[3].u[0]);  // 0059E75A movss [esp+0x2C], xmm3
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0059E760 movss [esp+0x34], xmm0
    CallAt(c, R32(0x92222Cu), 0x0059E76C);  // 0059E766 call [0x0092222C]
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0059E76C movss xmm1, dword ptr [esp+0x2C]
    Push(c, c.ebx);  // 0059E772 push ebx
    Push(c, 0x3F800000u);  // 0059E773 push 0x3F800000
    c.ecx = 0xFAu;  // 0059E778 mov ecx, 0xFA
    c.ecx = c.ecx - c.eax;  // 0059E77D sub ecx, eax
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 0059E77F movss [esp+0x34], xmm1
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 0059E785 movss xmm1, dword ptr [esp+0x38]
    c.edx = c.esp + 0x34u;  // 0059E78B lea edx, [esp+0x34]
    Push(c, c.edx);  // 0059E78F push edx
    c.eax = c.esp + 0x78u;  // 0059E790 lea eax, [esp+0x78]
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 0059E794 movss [esp+0x3C], xmm1
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 0059E79A movss xmm1, dword ptr [esp+0x40]
    Push(c, c.eax);  // 0059E7A0 push eax
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0059E7A1 cvtsi2ss xmm0, ecx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0059E7A5 addss xmm1, xmm0
    Push(c, c.edi);  // 0059E7A9 push edi
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0059E7AA movss [esp+0x48], xmm1
    CallAt(c, R32(0x9228DCu), 0x0059E7B6);  // 0059E7B0 call [0x009228DC]
    c.esp = c.esp + 0x2Cu;  // 0059E7B6 add esp, 0x2C
    c.ebp = 0u;  // 0059E7B9 xor ebp, ebp
    goto loc_0059E7C0;  // 0059E7BB jmp 0x0059E7C0
loc_0059E7C0:
    Push(c, c.esi);  // 0059E7C0 push esi
    CallAt(c, 0x0011DB20, 0x0059E7C6);  // 0059E7C1 call 0x0011DB20
    c.edi = c.eax;  // 0059E7C6 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0059E7C8 add esp, 0x04
    if (c.edi == c.ebx) {  // 0059E7CD jnz 0x0059E7D4
        c.edi = 0x922E94u;  // 0059E7CF mov edi, 0x922E94
    }
    Push(c, 0x626BBA27u);  // 0059E7D4 push 0x626BBA27
    c.ecx = c.edi;  // 0059E7D9 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0059E7E0);  // 0059E7DB call 0x0011DB70
    if (c.eax == c.ebx) {  // 0059E7E2 jnz 0x0059E817
        W32(c.esp + 0x70u, c.ebx);  // 0059E7E4 mov [esp+0x70], ebx
        W32(c.esp + 0x74u, c.ebx);  // 0059E7E8 mov [esp+0x74], ebx
        W32(c.esp + 0x78u, c.ebx);  // 0059E7EC mov [esp+0x78], ebx
        c.ecx = c.esp + 0x70u;  // 0059E7F0 lea ecx, [esp+0x70]
        Push(c, c.ecx);  // 0059E7F4 push ecx
        Push(c, 0x626BBA27u);  // 0059E7F5 push 0x626BBA27
        c.ecx = c.edi;  // 0059E7FA mov ecx, edi
        W32(c.esp + 0xC0u, 0x6u);  // 0059E7FC mov dword ptr [esp+0xC0], 0x06
        CallAt(c, 0x0045CC80, 0x0059E80C);  // 0059E807 call 0x0045CC80
        W32(c.esp + 0xB8u, 0xFFFFFFFFu);  // 0059E80C mov dword ptr [esp+0xB8], 0xFFFFFFFF
    }
    c.eax = R32(c.eax);  // 0059E817 mov eax, [eax]
    c.eax = R32(c.eax + 0x8u);  // 0059E819 mov eax, [eax+0x08]
    c.edx = 0u;  // 0059E81C xor edx, edx
    SetLow8(c.edx, (int32_t(c.ebp) < int32_t(c.eax)) ? 1u : 0u);  // 0059E820 setl dl
    Push(c, c.esi);  // 0059E823 push esi
    c.eax = c.edx;  // 0059E824 mov eax, edx
    if (c.eax != c.ebx) {  // 0059E828 jz 0x0059E8D5
        CallAt(c, 0x0011DB20, 0x0059E833);  // 0059E82E call 0x0011DB20
        c.edi = c.eax;  // 0059E833 mov edi, eax
        c.esp = c.esp + 0x4u;  // 0059E835 add esp, 0x04
        if (c.edi == c.ebx) {  // 0059E83A jnz 0x0059E841
            c.edi = 0x922E94u;  // 0059E83C mov edi, 0x922E94
        }
        Push(c, 0x626BBA27u);  // 0059E841 push 0x626BBA27
        c.ecx = c.edi;  // 0059E846 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x0059E84D);  // 0059E848 call 0x0011DB70
        if (c.eax == c.ebx) {  // 0059E84F jnz 0x0059E890
            W32(c.esp + 0x80u, c.ebx);  // 0059E851 mov [esp+0x80], ebx
            W32(c.esp + 0x84u, c.ebx);  // 0059E858 mov [esp+0x84], ebx
            W32(c.esp + 0x88u, c.ebx);  // 0059E85F mov [esp+0x88], ebx
            c.eax = c.esp + 0x80u;  // 0059E866 lea eax, [esp+0x80]
            Push(c, c.eax);  // 0059E86D push eax
            Push(c, 0x626BBA27u);  // 0059E86E push 0x626BBA27
            c.ecx = c.edi;  // 0059E873 mov ecx, edi
            W32(c.esp + 0xC0u, 0x7u);  // 0059E875 mov dword ptr [esp+0xC0], 0x07
            CallAt(c, 0x0045CC80, 0x0059E885);  // 0059E880 call 0x0045CC80
            W32(c.esp + 0xB8u, 0xFFFFFFFFu);  // 0059E885 mov dword ptr [esp+0xB8], 0xFFFFFFFF
        }
        c.edi = R32(c.eax);  // 0059E890 mov edi, [eax]
        if (c.ebp < R32(c.edi + 0x8u)) {  // 0059E895 jnb 0x0059E8AE
            c.ecx = R32(c.edi);  // 0059E897 mov ecx, [edi]
            c.eax = c.ecx + c.ebp * 4;  // 0059E899 lea eax, [ecx+ebp*4]
            c.ecx = R32(c.eax);  // 0059E89C mov ecx, [eax]
            Push(c, c.ecx);  // 0059E89E push ecx
            CallAt(c, R32(0x922540u), 0x0059E8A5);  // 0059E89F call [0x00922540]
            c.esp = c.esp + 0x4u;  // 0059E8A5 add esp, 0x04
            c.ebp = c.ebp + 1u;  // 0059E8A8 inc ebp
            goto loc_0059E7C0;  // 0059E8A9 jmp 0x0059E7C0
        }
        c.eax = c.ebp + 0x1u;  // 0059E8AE lea eax, [ebp+0x01]
        c.edx = c.eax + 0x3u;  // 0059E8B1 lea edx, [eax+0x03]
        Push(c, c.edx);  // 0059E8B4 push edx
        Push(c, c.eax);  // 0059E8B5 push eax
        c.ecx = c.edi;  // 0059E8B6 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0059E8BD);  // 0059E8B8 call 0x00015A90
        c.eax = R32(c.edi);  // 0059E8BD mov eax, [edi]
        c.ecx = R32(c.eax + c.ebp * 4);  // 0059E8BF mov ecx, [eax+ebp*4]
        c.eax = c.eax + c.ebp * 4;  // 0059E8C2 lea eax, [eax+ebp*4]
        Push(c, c.ecx);  // 0059E8C5 push ecx
        CallAt(c, R32(0x922540u), 0x0059E8CC);  // 0059E8C6 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 0059E8CC add esp, 0x04
        c.ebp = c.ebp + 1u;  // 0059E8CF inc ebp
        goto loc_0059E7C0;  // 0059E8D0 jmp 0x0059E7C0
    }
    CallAt(c, 0x0011DB20, 0x0059E8DA);  // 0059E8D5 call 0x0011DB20
    c.edi = c.eax;  // 0059E8DA mov edi, eax
    c.esp = c.esp + 0x4u;  // 0059E8DC add esp, 0x04
    if (c.edi == c.ebx) {  // 0059E8E1 jnz 0x0059E8E8
        c.edi = 0x922E94u;  // 0059E8E3 mov edi, 0x922E94
    }
    Push(c, 0xB4730057u);  // 0059E8E8 push 0xB4730057
    c.ecx = c.edi;  // 0059E8ED mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0059E8F4);  // 0059E8EF call 0x0011DB70
    if (c.eax == c.ebx) {  // 0059E8F6 jnz 0x0059E905
        Push(c, c.ebx);  // 0059E8F8 push ebx
        Push(c, 0xB4730057u);  // 0059E8F9 push 0xB4730057
        c.ecx = c.edi;  // 0059E8FE mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0059E905);  // 0059E900 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0059E905 mov eax, [eax]
    Push(c, c.eax);  // 0059E907 push eax
    CallAt(c, R32(0x922540u), 0x0059E90E);  // 0059E908 call [0x00922540]
    Push(c, c.esi);  // 0059E90E push esi
    CallAt(c, R32(0x922540u), 0x0059E915);  // 0059E90F call [0x00922540]
    c.edx = R32(c.esp + 0x50u);  // 0059E915 mov edx, [esp+0x50]
    c.esp = c.esp + 0x8u;  // 0059E919 add esp, 0x08
    c.eax = 0x80CECB27u;  // 0059E91C mov eax, 0x80CECB27
    Push(c, c.eax);  // 0059E921 push eax
    Push(c, c.ecx);  // 0059E922 push ecx
    c.eax = c.esp;  // 0059E923 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0059E925 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0059E929 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0059E930);  // 0059E92B call 0x0011E570
    Push(c, c.esi);  // 0059E930 push esi
    CallAt(c, R32(0x922214u), 0x0059E937);  // 0059E931 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0059E937 add esp, 0x0C
    if (c.eax == 0) goto loc_0059E9B2;  // 0059E93C jz 0x0059E9B2
    Push(c, c.esi);  // 0059E93E push esi
    CallAt(c, 0x0011DB20, 0x0059E944);  // 0059E93F call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0059E944 add esp, 0x04
    if (c.eax == c.ebx) goto loc_0059E9B2;  // 0059E949 jz 0x0059E9B2
    Push(c, 0x3768B8u);  // 0059E94B push 0x3768B8
    c.ecx = c.eax;  // 0059E950 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0059E957);  // 0059E952 call 0x0011DB70
    ua = c.eax; ub = c.ebx;
    c.ecx = R32(0x922EC0u);  // 0059E959 mov ecx, [0x00922EC0]
    if (ua != ub) {  // 0059E95F jz 0x0059E965
        c.eax = R32(c.eax);  // 0059E961 mov eax, [eax]
        goto loc_0059E967;  // 0059E963 jmp 0x0059E967
    }
    c.eax = c.ecx;  // 0059E965 mov eax, ecx
loc_0059E967:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0059E969 setnz al
    if ((c.eax & 0xFF) == 0) goto loc_0059E9B2;  // 0059E96E jz 0x0059E9B2
    Push(c, c.esi);  // 0059E970 push esi
    CallAt(c, 0x0011DB20, 0x0059E976);  // 0059E971 call 0x0011DB20
    c.esi = c.eax;  // 0059E976 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0059E978 add esp, 0x04
    if (c.esi == c.ebx) {  // 0059E97D jnz 0x0059E984
        c.esi = 0x922E94u;  // 0059E97F mov esi, 0x922E94
    }
    Push(c, 0x3768B8u);  // 0059E984 push 0x3768B8
    c.ecx = c.esi;  // 0059E989 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0059E990);  // 0059E98B call 0x0011DB70
    if (c.eax == c.ebx) {  // 0059E992 jnz 0x0059E9A6
        c.eax = R32(0x922EC0u);  // 0059E994 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0059E999 push eax
        Push(c, 0x3768B8u);  // 0059E99A push 0x3768B8
        c.ecx = c.esi;  // 0059E99F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0059E9A6);  // 0059E9A1 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0059E9A6 mov eax, [eax]
    Push(c, c.eax);  // 0059E9A8 push eax
    CallAt(c, R32(0x9221F4u), 0x0059E9AF);  // 0059E9A9 call [0x009221F4]
    c.esp = c.esp + 0x4u;  // 0059E9AF add esp, 0x04
loc_0059E9B2:
    c.esi = R32(c.esp + 0x44u);  // 0059E9B2 mov esi, [esp+0x44]
    Push(c, c.esi);  // 0059E9B6 push esi
    CallAt(c, R32(0x922214u), 0x0059E9BD);  // 0059E9B7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0059E9BD add esp, 0x04
    if (c.eax == 0) goto loc_0059EA38;  // 0059E9C2 jz 0x0059EA38
    Push(c, c.esi);  // 0059E9C4 push esi
    CallAt(c, 0x0011DB20, 0x0059E9CA);  // 0059E9C5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0059E9CA add esp, 0x04
    if (c.eax == c.ebx) goto loc_0059EA38;  // 0059E9CF jz 0x0059EA38
    Push(c, 0x3768B8u);  // 0059E9D1 push 0x3768B8
    c.ecx = c.eax;  // 0059E9D6 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0059E9DD);  // 0059E9D8 call 0x0011DB70
    ua = c.eax; ub = c.ebx;
    c.ecx = R32(0x922EC0u);  // 0059E9DF mov ecx, [0x00922EC0]
    if (ua != ub) {  // 0059E9E5 jz 0x0059E9EB
        c.eax = R32(c.eax);  // 0059E9E7 mov eax, [eax]
        goto loc_0059E9ED;  // 0059E9E9 jmp 0x0059E9ED
    }
    c.eax = c.ecx;  // 0059E9EB mov eax, ecx
loc_0059E9ED:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0059E9EF setnz al
    if ((c.eax & 0xFF) == 0) goto loc_0059EA38;  // 0059E9F4 jz 0x0059EA38
    Push(c, c.esi);  // 0059E9F6 push esi
    CallAt(c, 0x0011DB20, 0x0059E9FC);  // 0059E9F7 call 0x0011DB20
    c.esi = c.eax;  // 0059E9FC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0059E9FE add esp, 0x04
    if (c.esi == c.ebx) {  // 0059EA03 jnz 0x0059EA0A
        c.esi = 0x922E94u;  // 0059EA05 mov esi, 0x922E94
    }
    Push(c, 0x3768B8u);  // 0059EA0A push 0x3768B8
    c.ecx = c.esi;  // 0059EA0F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0059EA16);  // 0059EA11 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0059EA18 jnz 0x0059EA2C
        c.eax = R32(0x922EC0u);  // 0059EA1A mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0059EA1F push eax
        Push(c, 0x3768B8u);  // 0059EA20 push 0x3768B8
        c.ecx = c.esi;  // 0059EA25 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0059EA2C);  // 0059EA27 call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 0059EA2C mov ecx, [eax]
    Push(c, c.ecx);  // 0059EA2E push ecx
    CallAt(c, R32(0x9221F4u), 0x0059EA35);  // 0059EA2F call [0x009221F4]
    c.esp = c.esp + 0x4u;  // 0059EA35 add esp, 0x04
loc_0059EA38:
    c.ebp = R32(c.esp + 0x60u);  // 0059EA38 mov ebp, [esp+0x60]
    Push(c, c.ebp);  // 0059EA3C push ebp
    CallAt(c, R32(0x922214u), 0x0059EA43);  // 0059EA3D call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0059EA43 add esp, 0x04
    if (c.eax == 0) goto loc_0059EABE;  // 0059EA48 jz 0x0059EABE
    Push(c, c.ebp);  // 0059EA4A push ebp
    CallAt(c, 0x0011DB20, 0x0059EA50);  // 0059EA4B call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0059EA50 add esp, 0x04
    if (c.eax == c.ebx) goto loc_0059EABE;  // 0059EA55 jz 0x0059EABE
    Push(c, 0x3768B8u);  // 0059EA57 push 0x3768B8
    c.ecx = c.eax;  // 0059EA5C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0059EA63);  // 0059EA5E call 0x0011DB70
    ua = c.eax; ub = c.ebx;
    c.ecx = R32(0x922EC0u);  // 0059EA65 mov ecx, [0x00922EC0]
    if (ua != ub) {  // 0059EA6B jz 0x0059EA71
        c.eax = R32(c.eax);  // 0059EA6D mov eax, [eax]
        goto loc_0059EA73;  // 0059EA6F jmp 0x0059EA73
    }
    c.eax = c.ecx;  // 0059EA71 mov eax, ecx
loc_0059EA73:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0059EA75 setnz al
    if ((c.eax & 0xFF) == 0) goto loc_0059EABE;  // 0059EA7A jz 0x0059EABE
    Push(c, c.ebp);  // 0059EA7C push ebp
    CallAt(c, 0x0011DB20, 0x0059EA82);  // 0059EA7D call 0x0011DB20
    c.esi = c.eax;  // 0059EA82 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0059EA84 add esp, 0x04
    if (c.esi == c.ebx) {  // 0059EA89 jnz 0x0059EA90
        c.esi = 0x922E94u;  // 0059EA8B mov esi, 0x922E94
    }
    Push(c, 0x3768B8u);  // 0059EA90 push 0x3768B8
    c.ecx = c.esi;  // 0059EA95 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0059EA9C);  // 0059EA97 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0059EA9E jnz 0x0059EAB2
        c.eax = R32(0x922EC0u);  // 0059EAA0 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0059EAA5 push eax
        Push(c, 0x3768B8u);  // 0059EAA6 push 0x3768B8
        c.ecx = c.esi;  // 0059EAAB mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0059EAB2);  // 0059EAAD call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 0059EAB2 mov edx, [eax]
    Push(c, c.edx);  // 0059EAB4 push edx
    CallAt(c, R32(0x9221F4u), 0x0059EABB);  // 0059EAB5 call [0x009221F4]
    c.esp = c.esp + 0x4u;  // 0059EABB add esp, 0x04
loc_0059EABE:
    c.edi = R32(c.esp + 0x50u);  // 0059EABE mov edi, [esp+0x50]
    Push(c, c.edi);  // 0059EAC2 push edi
    CallAt(c, R32(0x922214u), 0x0059EAC9);  // 0059EAC3 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0059EAC9 add esp, 0x04
    if (c.eax == 0) goto loc_0059EB44;  // 0059EACE jz 0x0059EB44
    Push(c, c.edi);  // 0059EAD0 push edi
    CallAt(c, 0x0011DB20, 0x0059EAD6);  // 0059EAD1 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0059EAD6 add esp, 0x04
    if (c.eax == c.ebx) goto loc_0059EB44;  // 0059EADB jz 0x0059EB44
    Push(c, 0x3768B8u);  // 0059EADD push 0x3768B8
    c.ecx = c.eax;  // 0059EAE2 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0059EAE9);  // 0059EAE4 call 0x0011DB70
    ua = c.eax; ub = c.ebx;
    c.ecx = R32(0x922EC0u);  // 0059EAEB mov ecx, [0x00922EC0]
    if (ua != ub) {  // 0059EAF1 jz 0x0059EAF7
        c.eax = R32(c.eax);  // 0059EAF3 mov eax, [eax]
        goto loc_0059EAF9;  // 0059EAF5 jmp 0x0059EAF9
    }
    c.eax = c.ecx;  // 0059EAF7 mov eax, ecx
loc_0059EAF9:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0059EAFB setnz al
    if ((c.eax & 0xFF) == 0) goto loc_0059EB44;  // 0059EB00 jz 0x0059EB44
    Push(c, c.edi);  // 0059EB02 push edi
    CallAt(c, 0x0011DB20, 0x0059EB08);  // 0059EB03 call 0x0011DB20
    c.esi = c.eax;  // 0059EB08 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0059EB0A add esp, 0x04
    if (c.esi == c.ebx) {  // 0059EB0F jnz 0x0059EB16
        c.esi = 0x922E94u;  // 0059EB11 mov esi, 0x922E94
    }
    Push(c, 0x3768B8u);  // 0059EB16 push 0x3768B8
    c.ecx = c.esi;  // 0059EB1B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0059EB22);  // 0059EB1D call 0x0011DB70
    if (c.eax == c.ebx) {  // 0059EB24 jnz 0x0059EB38
        c.eax = R32(0x922EC0u);  // 0059EB26 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0059EB2B push eax
        Push(c, 0x3768B8u);  // 0059EB2C push 0x3768B8
        c.ecx = c.esi;  // 0059EB31 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0059EB38);  // 0059EB33 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0059EB38 mov eax, [eax]
    Push(c, c.eax);  // 0059EB3A push eax
    CallAt(c, R32(0x9221F4u), 0x0059EB41);  // 0059EB3B call [0x009221F4]
    c.esp = c.esp + 0x4u;  // 0059EB41 add esp, 0x04
loc_0059EB44:
    c.esi = R32(c.esp + 0x48u);  // 0059EB44 mov esi, [esp+0x48]
    Push(c, c.esi);  // 0059EB48 push esi
    CallAt(c, R32(0x922214u), 0x0059EB4F);  // 0059EB49 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0059EB4F add esp, 0x04
    if (c.eax == 0) goto loc_0059EBD6;  // 0059EB54 jz 0x0059EBD6
    Push(c, c.esi);  // 0059EB5A push esi
    CallAt(c, 0x0011DB20, 0x0059EB60);  // 0059EB5B call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0059EB60 add esp, 0x04
    if (c.eax == c.ebx) goto loc_0059EBD6;  // 0059EB65 jz 0x0059EBD6
    Push(c, 0x3768B8u);  // 0059EB67 push 0x3768B8
    c.ecx = c.eax;  // 0059EB6C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0059EB73);  // 0059EB6E call 0x0011DB70
    ua = c.eax; ub = c.ebx;
    c.ecx = R32(0x922EC0u);  // 0059EB75 mov ecx, [0x00922EC0]
    if (ua != ub) {  // 0059EB7B jz 0x0059EB81
        c.eax = R32(c.eax);  // 0059EB7D mov eax, [eax]
        goto loc_0059EB83;  // 0059EB7F jmp 0x0059EB83
    }
    c.eax = c.ecx;  // 0059EB81 mov eax, ecx
loc_0059EB83:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0059EB85 setnz al
    if ((c.eax & 0xFF) == 0) goto loc_0059EBD6;  // 0059EB8A jz 0x0059EBD6
    c.ecx = R32(c.esp + 0x48u);  // 0059EB8C mov ecx, [esp+0x48]
    Push(c, c.ecx);  // 0059EB90 push ecx
    CallAt(c, 0x0011DB20, 0x0059EB96);  // 0059EB91 call 0x0011DB20
    c.esi = c.eax;  // 0059EB96 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0059EB98 add esp, 0x04
    if (c.esi == c.ebx) {  // 0059EB9D jnz 0x0059EBA4
        c.esi = 0x922E94u;  // 0059EB9F mov esi, 0x922E94
    }
    Push(c, 0x3768B8u);  // 0059EBA4 push 0x3768B8
    c.ecx = c.esi;  // 0059EBA9 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0059EBB0);  // 0059EBAB call 0x0011DB70
    if (c.eax == c.ebx) {  // 0059EBB2 jnz 0x0059EBC6
        c.eax = R32(0x922EC0u);  // 0059EBB4 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0059EBB9 push eax
        Push(c, 0x3768B8u);  // 0059EBBA push 0x3768B8
        c.ecx = c.esi;  // 0059EBBF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0059EBC6);  // 0059EBC1 call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 0059EBC6 mov edx, [eax]
    Push(c, c.edx);  // 0059EBC8 push edx
    CallAt(c, R32(0x9221F4u), 0x0059EBCF);  // 0059EBC9 call [0x009221F4]
    c.esi = R32(c.esp + 0x4Cu);  // 0059EBCF mov esi, [esp+0x4C]
    c.esp = c.esp + 0x4u;  // 0059EBD3 add esp, 0x04
loc_0059EBD6:
    c.eax = R32(c.esp + 0x44u);  // 0059EBD6 mov eax, [esp+0x44]
    Push(c, c.eax);  // 0059EBDA push eax
    CallAt(c, R32(0x922540u), 0x0059EBE1);  // 0059EBDB call [0x00922540]
    Push(c, c.ebp);  // 0059EBE1 push ebp
    CallAt(c, R32(0x922540u), 0x0059EBE8);  // 0059EBE2 call [0x00922540]
    Push(c, c.edi);  // 0059EBE8 push edi
    CallAt(c, R32(0x922540u), 0x0059EBEF);  // 0059EBE9 call [0x00922540]
    Push(c, c.esi);  // 0059EBEF push esi
    CallAt(c, R32(0x922540u), 0x0059EBF6);  // 0059EBF0 call [0x00922540]
    c.ecx = R32(c.esp + 0xC0u);  // 0059EBF6 mov ecx, [esp+0xC0]
    c.esp = c.esp + 0x10u;  // 0059EBFD add esp, 0x10
    c.edi = Pop(c);  // 0059EC00 pop edi
    c.esi = Pop(c);  // 0059EC01 pop esi
    c.ebp = Pop(c);  // 0059EC02 pop ebp
    W32(c.fs_base, c.ecx);  // 0059EC03 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0059EC0A pop ebx
    c.esp = c.esp + 0xACu;  // 0059EC0B add esp, 0xAC
    return Ret(c);  // 0059EC11 ret
}

// BroLvl_liberator_SetupBomberParts_WaitNotifyLoop_5A3F09 (005A3F09): a piece of BroLvl_liberator_SetupBomberParts (+0x1599); the texts script_origin, bt_use, HINT_NONE, trigger_bt_use, bt_fake, bt_damaged, tag_ballturret, bt_turret, tag_hatch, bt_hatch, tg_use, tg_fake, tag_tailturret, tt_hi, dt_turret, tag_dorsalturret, ct_use, ct_fake, tag_chinturret, ct_hi, bs_use, bombsight, tag_bombsite, bombsight_ads, bomb, tag_bomb_, v_b-24_bomb_right2.XMP, v_b-24_bomb_left2.XMP, target_lnose, target_rnose, target_lwing, target_rwing, target_lbombbay, target_rbombbay, target_lwaist, target_rwaist, target_ltail, target_rtail, item_health_medium, health_medium.xmp, trigger_crouch, trigger_stand, pilot, copilot, radio, navigator, dorsal, tail, finished spawning, libpilot, libcopilot, libradioop, libnavigator, libdorsalgunner, libtailgunner, LT Elliot, LT Roberts, LT Van Buren, LT Schreibner, CPL Dunne, CPL Johnson, tag_pilot, tag_coPilot, tag_radioOp, tag_navigator, tag_dorsalGunner, elliot, Dunne, Roberts, Johnson, Van, Squadron Commander, 'B' Flight Bomber #2, 'B' Flight Bomber #3, Schreibner, 500000, r_zfar, 120, g_speed, bg_viewheight_standing, bombbay_wind; calls DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, DynArray_Resize4_PROLOGUE, ScriptString_FromText, ScriptString_Release, ScrHandle_GetString2B28, ScriptString_Assign, ScriptString_FromRep, ScriptString_Copy, Scr_Alloc, ScriptKeyTable_GetString, ScrBuffer_AppendInt, ScrString_AppendInt, ScriptKeyTable_SetString, ScrField_h226a4d8b_LIBEATOR_56BC50, Scr_GetArgStrings, ScrWait_NotifyName, ScrField_h226a4d8b_LIBEATOR, ScriptKeyTable_SetVector, ScrField_deathanim, ScriptString_SetText, ScrField_h226a4d8b_LIBEATOR_56B5D0; the script interface's 0x922B94, 0x922C34, 0x92255C, 0x9222F0, 0x9221C4, 0x9225C0, 0x922568, 0x9225B4, 0x922928, 0x92216C, 0x92261C, 0x922B24, 0x922BA4, 0x9225A0, 0x922B20, 0x922BA0, 0x922620, 0x9224F8, 0x9224FC, 0x922668, 0x922584, 0x922660, 0x92265C, 0x922664, 0x922410, 0x922548, 0x9224F4, 0x922B8C, 0x922214, 0x922C44, 0x922D2C, 0x9226F8, 0x9221A4, 0x92235C, 0x922360, 0x922A08, 0x922A10, 0x9222E4, 0x9222E8; a loop
void BroLvl_liberator_SetupBomberParts_WaitNotifyLoop_5A3F09(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 005A3F09 lea esp, [esp]
loc_005A3F10:
    c.ebx = R32(0x921E54u);  // 005A3F10 mov ebx, [0x00921E54]
    c.eax = R32(c.ebx + 0xDBCu);  // 005A3F16 mov eax, [ebx+0xDBC]
    c.ebx = c.ebx + 0xDB4u;  // 005A3F1C add ebx, 0xDB4
    c.edx = c.esi - 0x1u;  // 005A3F22 lea edx, [esi-0x01]
    if (c.edx >= c.eax) {  // 005A3F27 jb 0x005A3F35
        c.eax = c.esi + 0x3u;  // 005A3F29 lea eax, [esi+0x03]
        Push(c, c.eax);  // 005A3F2C push eax
        Push(c, c.esi);  // 005A3F2D push esi
        c.ecx = c.ebx;  // 005A3F2E mov ecx, ebx
        CallAt(c, 0x00015A90, 0x005A3F35);  // 005A3F30 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 005A3F35 mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 005A3F37 add eax, edi
    c.eax = R32(c.eax);  // 005A3F39 mov eax, [eax]
    Push(c, c.eax);  // 005A3F3B push eax
    W32(c.esp + 0x49Cu, c.eax);  // 005A3F3C mov [esp+0x49C], eax
    CallAt(c, 0x0011DB20, 0x005A3F48);  // 005A3F43 call 0x0011DB20
    c.ebx = c.eax;  // 005A3F48 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 005A3F4A add esp, 0x04
    if (c.ebx == 0) {  // 005A3F4F jnz 0x005A3F56
        c.ebx = 0x922E94u;  // 005A3F51 mov ebx, 0x922E94
    }
    Push(c, 0x9EAB50E1u);  // 005A3F56 push 0x9EAB50E1
    c.ecx = c.ebx;  // 005A3F5B mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x005A3F62);  // 005A3F5D call 0x0011DB70
    if (c.eax == 0) {  // 005A3F64 jnz 0x005A3F7F
        c.eax = R32(0x922EC0u);  // 005A3F66 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005A3F6B push eax
        Push(c, 0x9EAB50E1u);  // 005A3F6C push 0x9EAB50E1
        c.ecx = c.ebx;  // 005A3F71 mov ecx, ebx
        W32(c.esp + 0x4D0u, c.eax);  // 005A3F73 mov [esp+0x4D0], eax
        CallAt(c, 0x0011EA10, 0x005A3F7F);  // 005A3F7A call 0x0011EA10
    }
    c.ecx = c.esi - 0x1u;  // 005A3F7F lea ecx, [esi-0x01]
    W32(c.eax, c.ecx);  // 005A3F82 mov [eax], ecx
    c.ebp = R32(0x921E54u);  // 005A3F84 mov ebp, [0x00921E54]
    c.eax = R32(c.ebp + 0xDBCu);  // 005A3F8A mov eax, [ebp+0xDBC]
    c.ebp = c.ebp + 0xDB4u;  // 005A3F90 add ebp, 0xDB4
    if (c.ecx >= c.eax) {  // 005A3F98 jb 0x005A3FA6
        c.ecx = c.esi + 0x3u;  // 005A3F9A lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 005A3F9D push ecx
        Push(c, c.esi);  // 005A3F9E push esi
        c.ecx = c.ebp;  // 005A3F9F mov ecx, ebp
        CallAt(c, 0x00015A90, 0x005A3FA6);  // 005A3FA1 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 005A3FA6 mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 005A3FA9 add eax, edi
    c.eax = R32(c.eax);  // 005A3FAB mov eax, [eax]
    Push(c, c.eax);  // 005A3FAD push eax
    W32(c.esp + 0x4A4u, c.eax);  // 005A3FAE mov [esp+0x4A4], eax
    CallAt(c, 0x0011DB20, 0x005A3FBA);  // 005A3FB5 call 0x0011DB20
    c.ebx = c.eax;  // 005A3FBA mov ebx, eax
    c.esp = c.esp + 0x4u;  // 005A3FBC add esp, 0x04
    if (c.ebx == 0) {  // 005A3FC1 jnz 0x005A3FC8
        c.ebx = 0x922E94u;  // 005A3FC3 mov ebx, 0x922E94
    }
    Push(c, 0xC51BB6D1u);  // 005A3FC8 push 0xC51BB6D1
    c.ecx = c.ebx;  // 005A3FCD mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x005A3FD4);  // 005A3FCF call 0x0011DB70
    if (c.eax == 0) {  // 005A3FD6 jnz 0x005A3FF1
        c.eax = R32(0x922EC0u);  // 005A3FD8 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005A3FDD push eax
        Push(c, 0xC51BB6D1u);  // 005A3FDE push 0xC51BB6D1
        c.ecx = c.ebx;  // 005A3FE3 mov ecx, ebx
        W32(c.esp + 0x4ACu, c.eax);  // 005A3FE5 mov [esp+0x4AC], eax
        CallAt(c, 0x0011EA10, 0x005A3FF1);  // 005A3FEC call 0x0011EA10
    }
    c.ecx = c.esi - 0x1u;  // 005A3FF1 lea ecx, [esi-0x01]
    W32(c.eax, c.ecx);  // 005A3FF4 mov [eax], ecx
    c.ebp = R32(0x921E54u);  // 005A3FF6 mov ebp, [0x00921E54]
    c.eax = R32(c.ebp + 0xDBCu);  // 005A3FFC mov eax, [ebp+0xDBC]
    c.ebp = c.ebp + 0xDB4u;  // 005A4002 add ebp, 0xDB4
    if (c.ecx >= c.eax) {  // 005A400A jb 0x005A4018
        c.edx = c.esi + 0x3u;  // 005A400C lea edx, [esi+0x03]
        Push(c, c.edx);  // 005A400F push edx
        Push(c, c.esi);  // 005A4010 push esi
        c.ecx = c.ebp;  // 005A4011 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x005A4018);  // 005A4013 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 005A4018 mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 005A401B add eax, edi
    c.eax = R32(c.eax);  // 005A401D mov eax, [eax]
    Push(c, 0xBDEA0u);  // 005A401F push 0xBDEA0
    Push(c, c.eax);  // 005A4024 push eax
    CallAt(c, R32(0x922B94u), 0x005A402B);  // 005A4025 call [0x00922B94]
    c.ebp = R32(0x921E54u);  // 005A402B mov ebp, [0x00921E54]
    c.eax = R32(c.ebp + 0xBC8u);  // 005A4031 mov eax, [ebp+0xBC8]
    c.ebp = c.ebp + 0xBC0u;  // 005A4037 add ebp, 0xBC0
    c.ecx = c.esi - 0x1u;  // 005A403D lea ecx, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 005A4040 add esp, 0x08
    if (c.ecx >= c.eax) {  // 005A4045 jb 0x005A4053
        c.edx = c.esi + 0x3u;  // 005A4047 lea edx, [esi+0x03]
        Push(c, c.edx);  // 005A404A push edx
        Push(c, c.esi);  // 005A404B push esi
        c.ecx = c.ebp;  // 005A404C mov ecx, ebp
        CallAt(c, 0x0045CAD0, 0x005A4053);  // 005A404E call 0x0045CAD0
    }
    c.ebx = R32(0x921E54u);  // 005A4053 mov ebx, [0x00921E54]
    c.ebp = R32(c.ebp);  // 005A4059 mov ebp, [ebp]
    c.ecx = R32(c.ebx + 0xDBCu);  // 005A405C mov ecx, [ebx+0xDBC]
    c.ebx = c.ebx + 0xDB4u;  // 005A4062 add ebx, 0xDB4
    c.eax = c.esi - 0x1u;  // 005A4068 lea eax, [esi-0x01]
    c.ebp = c.ebp + c.edi;  // 005A406B add ebp, edi
    if (c.eax < c.ecx) {  // 005A406F jnb 0x005A4077
        c.eax = R32(c.ebx);  // 005A4071 mov eax, [ebx]
        c.eax = c.eax + c.edi;  // 005A4073 add eax, edi
        goto loc_005A4089;  // 005A4075 jmp 0x005A4089
    }
    c.ecx = c.esi + 0x3u;  // 005A4077 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005A407A push ecx
    Push(c, c.esi);  // 005A407B push esi
    c.ecx = c.ebx;  // 005A407C mov ecx, ebx
    CallAt(c, 0x00015A90, 0x005A4083);  // 005A407E call 0x00015A90
    c.eax = R32(c.ebx);  // 005A4083 mov eax, [ebx]
    c.ecx = c.edi;  // 005A4085 mov ecx, edi
    c.eax = c.eax + c.ecx;  // 005A4087 add eax, ecx
loc_005A4089:
    c.edx = R32(c.ebp);  // 005A4089 mov edx, [ebp]
    c.eax = R32(c.eax);  // 005A408C mov eax, [eax]
    Push(c, c.edx);  // 005A408E push edx
    Push(c, c.eax);  // 005A408F push eax
    CallAt(c, R32(0x922C34u), 0x005A4096);  // 005A4090 call [0x00922C34]
    c.ebp = R32(0x921E54u);  // 005A4096 mov ebp, [0x00921E54]
    c.eax = R32(c.ebp + 0xBC8u);  // 005A409C mov eax, [ebp+0xBC8]
    c.ebp = c.ebp + 0xBC0u;  // 005A40A2 add ebp, 0xBC0
    c.ecx = c.esi - 0x1u;  // 005A40A8 lea ecx, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 005A40AB add esp, 0x08
    if (c.ecx >= c.eax) {  // 005A40B0 jb 0x005A40BE
        c.edx = c.esi + 0x3u;  // 005A40B2 lea edx, [esi+0x03]
        Push(c, c.edx);  // 005A40B5 push edx
        Push(c, c.esi);  // 005A40B6 push esi
        c.ecx = c.ebp;  // 005A40B7 mov ecx, ebp
        CallAt(c, 0x0045CAD0, 0x005A40BE);  // 005A40B9 call 0x0045CAD0
    }
    c.ebx = R32(c.ebp);  // 005A40BE mov ebx, [ebp]
    c.ebp = R32(0x921E54u);  // 005A40C1 mov ebp, [0x00921E54]
    c.ecx = R32(c.ebp + 0xDBCu);  // 005A40C7 mov ecx, [ebp+0xDBC]
    c.ebp = c.ebp + 0xDB4u;  // 005A40CD add ebp, 0xDB4
    c.eax = c.esi - 0x1u;  // 005A40D3 lea eax, [esi-0x01]
    c.ebx = c.ebx + c.edi;  // 005A40D6 add ebx, edi
    if (c.eax < c.ecx) {  // 005A40DA jnb 0x005A40E3
        c.eax = R32(c.ebp);  // 005A40DC mov eax, [ebp]
        c.eax = c.eax + c.edi;  // 005A40DF add eax, edi
        goto loc_005A40F6;  // 005A40E1 jmp 0x005A40F6
    }
    c.ecx = c.esi + 0x3u;  // 005A40E3 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005A40E6 push ecx
    Push(c, c.esi);  // 005A40E7 push esi
    c.ecx = c.ebp;  // 005A40E8 mov ecx, ebp
    CallAt(c, 0x00015A90, 0x005A40EF);  // 005A40EA call 0x00015A90
    c.eax = R32(c.ebp);  // 005A40EF mov eax, [ebp]
    c.ecx = c.edi;  // 005A40F2 mov ecx, edi
    c.eax = c.eax + c.ecx;  // 005A40F4 add eax, ecx
loc_005A40F6:
    c.eax = R32(c.eax);  // 005A40F6 mov eax, [eax]
    Push(c, c.eax);  // 005A40F8 push eax
    W32(c.esp + 0x4B0u, c.eax);  // 005A40F9 mov [esp+0x4B0], eax
    CallAt(c, 0x0011DB20, 0x005A4105);  // 005A4100 call 0x0011DB20
    c.ebp = c.eax;  // 005A4105 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 005A4107 add esp, 0x04
    if (c.ebp == 0) {  // 005A410C jnz 0x005A4113
        c.ebp = 0x922E94u;  // 005A410E mov ebp, 0x922E94
    }
    Push(c, 0x96613D9Eu);  // 005A4113 push 0x96613D9E
    c.ecx = c.ebp;  // 005A4118 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x005A411F);  // 005A411A call 0x0011DB70
    if (c.eax == 0) {  // 005A4121 jnz 0x005A4149
        LoadSS(c, 0, R32(0x922EACu));  // 005A4123 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005A412B movss [esp+0x14], xmm0
        c.eax = R32(c.esp + 0x14u);  // 005A4131 mov eax, [esp+0x14]
        Push(c, c.eax);  // 005A4135 push eax
        Push(c, 0x96613D9Eu);  // 005A4136 push 0x96613D9E
        c.ecx = c.ebp;  // 005A413B mov ecx, ebp
        W32(c.esp + 0x4BCu, c.eax);  // 005A413D mov [esp+0x4BC], eax
        CallAt(c, 0x0011EA10, 0x005A4149);  // 005A4144 call 0x0011EA10
    }
    c.xmm[0].f[0] = float(int32_t(R32(c.ebx)));  // 005A4149 cvtsi2ss xmm0, [ebx]
    W32(c.eax, c.xmm[0].u[0]);  // 005A414D movss [eax], xmm0
    c.ebp = R32(0x921E54u);  // 005A4151 mov ebp, [0x00921E54]
    c.eax = R32(c.ebp + 0xDBCu);  // 005A4157 mov eax, [ebp+0xDBC]
    c.ebp = c.ebp + 0xDB4u;  // 005A415D add ebp, 0xDB4
    c.edx = c.esi - 0x1u;  // 005A4163 lea edx, [esi-0x01]
    if (c.edx >= c.eax) {  // 005A4168 jb 0x005A4176
        c.eax = c.esi + 0x3u;  // 005A416A lea eax, [esi+0x03]
        Push(c, c.eax);  // 005A416D push eax
        Push(c, c.esi);  // 005A416E push esi
        c.ecx = c.ebp;  // 005A416F mov ecx, ebp
        CallAt(c, 0x00015A90, 0x005A4176);  // 005A4171 call 0x00015A90
    }
    c.ebp = R32(c.ebp);  // 005A4176 mov ebp, [ebp]
    c.ebp = c.ebp + c.edi;  // 005A4179 add ebp, edi
    c.ebp = R32(c.ebp);  // 005A417B mov ebp, [ebp]
    Push(c, c.ebp);  // 005A417E push ebp
    W32(c.esp + 0x4C0u, c.ebp);  // 005A417F mov [esp+0x4C0], ebp
    CallAt(c, 0x0011DB20, 0x005A418B);  // 005A4186 call 0x0011DB20
    c.ebx = c.eax;  // 005A418B mov ebx, eax
    c.esp = c.esp + 0x4u;  // 005A418D add esp, 0x04
    if (c.ebx == 0) {  // 005A4192 jnz 0x005A4199
        c.ebx = 0x922E94u;  // 005A4194 mov ebx, 0x922E94
    }
    Push(c, 0x890B89DEu);  // 005A4199 push 0x890B89DE
    c.ecx = c.ebx;  // 005A419E mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x005A41A5);  // 005A41A0 call 0x0011DB70
    if (c.eax == 0) {  // 005A41A7 jnz 0x005A41C2
        c.eax = R32(0x922EC0u);  // 005A41A9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005A41AE push eax
        Push(c, 0x890B89DEu);  // 005A41AF push 0x890B89DE
        c.ecx = c.ebx;  // 005A41B4 mov ecx, ebx
        W32(c.esp + 0x4CCu, c.eax);  // 005A41B6 mov [esp+0x4CC], eax
        CallAt(c, 0x0011EA10, 0x005A41C2);  // 005A41BD call 0x0011EA10
    }
    W32(c.eax, 0x0u);  // 005A41C2 mov dword ptr [eax], 0x00
    c.ebp = R32(0x921E54u);  // 005A41C8 mov ebp, [0x00921E54]
    c.eax = R32(c.ebp + 0xDBCu);  // 005A41CE mov eax, [ebp+0xDBC]
    c.ebp = c.ebp + 0xDB4u;  // 005A41D4 add ebp, 0xDB4
    c.ecx = c.esi - 0x1u;  // 005A41DA lea ecx, [esi-0x01]
    if (c.ecx >= c.eax) {  // 005A41DF jb 0x005A41ED
        c.edx = c.esi + 0x3u;  // 005A41E1 lea edx, [esi+0x03]
        Push(c, c.edx);  // 005A41E4 push edx
        Push(c, c.esi);  // 005A41E5 push esi
        c.ecx = c.ebp;  // 005A41E6 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x005A41ED);  // 005A41E8 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 005A41ED mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 005A41F0 add eax, edi
    c.eax = R32(c.eax);  // 005A41F2 mov eax, [eax]
    Push(c, 0x1u);  // 005A41F4 push 0x01
    Push(c, c.eax);  // 005A41F6 push eax
    CallAt(c, R32(0x92255Cu), 0x005A41FD);  // 005A41F7 call [0x0092255C]
    c.esp = c.esp + 0x8u;  // 005A41FD add esp, 0x08
    c.edi = c.edi + 0x4u;  // 005A4200 add edi, 0x04
    c.esi = c.esi + 1u;  // 005A4203 inc esi
    c.ecx = 0u;  // 005A4204 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 005A4206 lea eax, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0xBu)) ? 1u : 0u);  // 005A420C setl cl
    c.eax = c.ecx;  // 005A420F mov eax, ecx
    if (c.eax != 0) goto loc_005A3F10;  // 005A4213 jnz 0x005A3F10
    Push(c, 0x83AB88u);  // 005A4219 push 0x83AB88
    c.ecx = c.esp + 0x324u;  // 005A421E lea ecx, [esp+0x324]
    CallAt(c, 0x0011EB50, 0x005A422A);  // 005A4225 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005A422A xorps xmm0, xmm0
    Push(c, 0x0u);  // 005A422D push 0x00
    c.edx = c.esp + 0x424u;  // 005A422F lea edx, [esp+0x424]
    Push(c, c.edx);  // 005A4236 push edx
    Push(c, c.eax);  // 005A4237 push eax
    W32(c.esp + 0x564u, 0x22u);  // 005A4238 mov dword ptr [esp+0x564], 0x22
    W32(c.esp + 0x42Cu, c.xmm[0].u[0]);  // 005A4243 movss [esp+0x42C], xmm0
    W32(c.esp + 0x430u, c.xmm[0].u[0]);  // 005A424C movss [esp+0x430], xmm0
    W32(c.esp + 0x434u, c.xmm[0].u[0]);  // 005A4255 movss [esp+0x434], xmm0
    CallAt(c, R32(0x9222F0u), 0x005A4264);  // 005A425E call [0x009222F0]
    c.ecx = R32(0x921E54u);  // 005A4264 mov ecx, [0x00921E54]
    W32(c.ecx + 0xA20u, c.eax);  // 005A426A mov [ecx+0xA20], eax
    c.edi = c.edi | 0xFFFFFFFFu;  // 005A4270 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 005A4273 add esp, 0x0C
    c.ecx = c.esp + 0x320u;  // 005A4276 lea ecx, [esp+0x320]
    W32(c.esp + 0x558u, c.edi);  // 005A427D mov [esp+0x558], edi
    CallAt(c, 0x0011D640, 0x005A4289);  // 005A4284 call 0x0011D640
    c.esi = R32(0x921E54u);  // 005A4289 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xBD4u);  // 005A428F mov eax, [esi+0xBD4]
    c.esi = c.esi + 0xBCCu;  // 005A4295 add esi, 0xBCC
    if (int32_t(c.eax) == 0) {  // 005A429D jnbe 0x005A42AA
        Push(c, 0x4u);  // 005A429F push 0x04
        Push(c, 0x1u);  // 005A42A1 push 0x01
        c.ecx = c.esi;  // 005A42A3 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005A42AA);  // 005A42A5 call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 005A42AA mov esi, [esi]
    W32(c.esi, 0x0u);  // 005A42AC mov dword ptr [esi], 0x00
    c.esi = R32(0x921E54u);  // 005A42B2 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xBD4u);  // 005A42B8 mov eax, [esi+0xBD4]
    c.esi = c.esi + 0xBCCu;  // 005A42BE add esi, 0xBCC
    if (c.eax <= 0x1u) {  // 005A42C7 jnbe 0x005A42D4
        Push(c, 0x5u);  // 005A42C9 push 0x05
        Push(c, 0x2u);  // 005A42CB push 0x02
        c.ecx = c.esi;  // 005A42CD mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005A42D4);  // 005A42CF call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 005A42D4 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 005A42D6 add eax, 0x04
    W32(c.eax, 0x1u);  // 005A42D9 mov dword ptr [eax], 0x01
    c.esi = R32(0x921E54u);  // 005A42DF mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xBD4u);  // 005A42E5 mov eax, [esi+0xBD4]
    c.esi = c.esi + 0xBCCu;  // 005A42EB add esi, 0xBCC
    c.ebp = 0x2u;  // 005A42F1 mov ebp, 0x02
    if (c.eax <= c.ebp) {  // 005A42F8 jnbe 0x005A4305
        Push(c, 0x6u);  // 005A42FA push 0x06
        Push(c, 0x3u);  // 005A42FC push 0x03
        c.ecx = c.esi;  // 005A42FE mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005A4305);  // 005A4300 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 005A4305 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 005A4307 add eax, 0x08
    W32(c.eax, c.ebp);  // 005A430A mov [eax], ebp
    c.esi = R32(0x921E54u);  // 005A430C mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xBD4u);  // 005A4312 mov eax, [esi+0xBD4]
    c.esi = c.esi + 0xBCCu;  // 005A4318 add esi, 0xBCC
    c.ebx = 0x3u;  // 005A431E mov ebx, 0x03
    if (c.eax <= c.ebx) {  // 005A4325 jnbe 0x005A4332
        Push(c, 0x7u);  // 005A4327 push 0x07
        Push(c, 0x4u);  // 005A4329 push 0x04
        c.ecx = c.esi;  // 005A432B mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005A4332);  // 005A432D call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 005A4332 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 005A4334 add eax, 0x0C
    W32(c.eax, c.ebx);  // 005A4337 mov [eax], ebx
    c.esi = R32(0x921E54u);  // 005A4339 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xBD4u);  // 005A433F mov eax, [esi+0xBD4]
    c.esi = c.esi + 0xBCCu;  // 005A4345 add esi, 0xBCC
    if (c.eax <= 0x4u) {  // 005A434E jnbe 0x005A435B
        Push(c, 0x8u);  // 005A4350 push 0x08
        Push(c, 0x5u);  // 005A4352 push 0x05
        c.ecx = c.esi;  // 005A4354 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005A435B);  // 005A4356 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 005A435B mov eax, [esi]
    c.eax = c.eax + 0x10u;  // 005A435D add eax, 0x10
    W32(c.eax, 0x6u);  // 005A4360 mov dword ptr [eax], 0x06
    c.esi = R32(0x921E54u);  // 005A4366 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xBD4u);  // 005A436C mov eax, [esi+0xBD4]
    c.esi = c.esi + 0xBCCu;  // 005A4372 add esi, 0xBCC
    if (c.eax <= 0x5u) {  // 005A437B jnbe 0x005A4388
        Push(c, 0x9u);  // 005A437D push 0x09
        Push(c, 0x6u);  // 005A437F push 0x06
        c.ecx = c.esi;  // 005A4381 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005A4388);  // 005A4383 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 005A4388 mov eax, [esi]
    c.eax = c.eax + 0x14u;  // 005A438A add eax, 0x14
    W32(c.eax, 0x7u);  // 005A438D mov dword ptr [eax], 0x07
    c.esi = R32(0x921E54u);  // 005A4393 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xBD4u);  // 005A4399 mov eax, [esi+0xBD4]
    c.esi = c.esi + 0xBCCu;  // 005A439F add esi, 0xBCC
    if (c.eax <= 0x6u) {  // 005A43A8 jnbe 0x005A43B5
        Push(c, 0xAu);  // 005A43AA push 0x0A
        Push(c, 0x7u);  // 005A43AC push 0x07
        c.ecx = c.esi;  // 005A43AE mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005A43B5);  // 005A43B0 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 005A43B5 mov eax, [esi]
    c.eax = c.eax + 0x18u;  // 005A43B7 add eax, 0x18
    W32(c.eax, 0x4u);  // 005A43BA mov dword ptr [eax], 0x04
    c.esi = R32(0x921E54u);  // 005A43C0 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xBD4u);  // 005A43C6 mov eax, [esi+0xBD4]
    c.esi = c.esi + 0xBCCu;  // 005A43CC add esi, 0xBCC
    if (c.eax <= 0x7u) {  // 005A43D5 jnbe 0x005A43E2
        Push(c, 0xBu);  // 005A43D7 push 0x0B
        Push(c, 0x8u);  // 005A43D9 push 0x08
        c.ecx = c.esi;  // 005A43DB mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005A43E2);  // 005A43DD call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 005A43E2 mov eax, [esi]
    c.eax = c.eax + 0x1Cu;  // 005A43E4 add eax, 0x1C
    W32(c.eax, 0x5u);  // 005A43E7 mov dword ptr [eax], 0x05
    c.esi = R32(0x921E54u);  // 005A43ED mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xBD4u);  // 005A43F3 mov eax, [esi+0xBD4]
    c.esi = c.esi + 0xBCCu;  // 005A43F9 add esi, 0xBCC
    if (c.eax <= 0x8u) {  // 005A4402 jnbe 0x005A440F
        Push(c, 0xCu);  // 005A4404 push 0x0C
        Push(c, 0x9u);  // 005A4406 push 0x09
        c.ecx = c.esi;  // 005A4408 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005A440F);  // 005A440A call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 005A440F mov eax, [esi]
    c.eax = c.eax + 0x20u;  // 005A4411 add eax, 0x20
    W32(c.eax, 0x8u);  // 005A4414 mov dword ptr [eax], 0x08
    c.esi = R32(0x921E54u);  // 005A441A mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xBD4u);  // 005A4420 mov eax, [esi+0xBD4]
    c.esi = c.esi + 0xBCCu;  // 005A4426 add esi, 0xBCC
    if (c.eax <= 0x9u) {  // 005A442F jnbe 0x005A443C
        Push(c, 0xDu);  // 005A4431 push 0x0D
        Push(c, 0xAu);  // 005A4433 push 0x0A
        c.ecx = c.esi;  // 005A4435 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005A443C);  // 005A4437 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 005A443C mov eax, [esi]
    c.eax = c.eax + 0x24u;  // 005A443E add eax, 0x24
    W32(c.eax, 0x9u);  // 005A4441 mov dword ptr [eax], 0x09
    c.esi = R32(0x921E54u);  // 005A4447 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x90Cu);  // 005A444D mov eax, [esi+0x90C]
    c.esi = c.esi + 0x904u;  // 005A4453 add esi, 0x904
    if (int32_t(c.eax) == 0) {  // 005A445B jnbe 0x005A4468
        Push(c, 0x4u);  // 005A445D push 0x04
        Push(c, 0x1u);  // 005A445F push 0x01
        c.ecx = c.esi;  // 005A4461 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005A4468);  // 005A4463 call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 005A4468 mov esi, [esi]
    W32(c.esi, 0x0u);  // 005A446A mov dword ptr [esi], 0x00
    c.esi = R32(0x921E54u);  // 005A4470 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x90Cu);  // 005A4476 mov eax, [esi+0x90C]
    c.esi = c.esi + 0x904u;  // 005A447C add esi, 0x904
    if (c.eax <= 0x1u) {  // 005A4485 jnbe 0x005A4491
        Push(c, 0x5u);  // 005A4487 push 0x05
        Push(c, c.ebp);  // 005A4489 push ebp
        c.ecx = c.esi;  // 005A448A mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005A4491);  // 005A448C call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 005A4491 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 005A4493 add eax, 0x04
    W32(c.eax, 0x1u);  // 005A4496 mov dword ptr [eax], 0x01
    c.esi = R32(0x921E54u);  // 005A449C mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x90Cu);  // 005A44A2 mov eax, [esi+0x90C]
    c.esi = c.esi + 0x904u;  // 005A44A8 add esi, 0x904
    if (c.eax <= c.ebp) {  // 005A44B0 jnbe 0x005A44BC
        Push(c, 0x6u);  // 005A44B2 push 0x06
        Push(c, c.ebx);  // 005A44B4 push ebx
        c.ecx = c.esi;  // 005A44B5 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005A44BC);  // 005A44B7 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 005A44BC mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 005A44BE add eax, 0x08
    W32(c.eax, c.ebp);  // 005A44C1 mov [eax], ebp
    c.esi = R32(0x921E54u);  // 005A44C3 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x90Cu);  // 005A44C9 mov eax, [esi+0x90C]
    c.esi = c.esi + 0x904u;  // 005A44CF add esi, 0x904
    if (c.eax <= c.ebx) {  // 005A44D7 jnbe 0x005A44E4
        Push(c, 0x7u);  // 005A44D9 push 0x07
        Push(c, 0x4u);  // 005A44DB push 0x04
        c.ecx = c.esi;  // 005A44DD mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005A44E4);  // 005A44DF call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 005A44E4 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 005A44E6 add eax, 0x0C
    W32(c.eax, c.ebx);  // 005A44E9 mov [eax], ebx
    c.esi = R32(0x921E54u);  // 005A44EB mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x90Cu);  // 005A44F1 mov eax, [esi+0x90C]
    c.esi = c.esi + 0x904u;  // 005A44F7 add esi, 0x904
    if (c.eax <= 0x4u) {  // 005A4500 jnbe 0x005A450D
        Push(c, 0x8u);  // 005A4502 push 0x08
        Push(c, 0x5u);  // 005A4504 push 0x05
        c.ecx = c.esi;  // 005A4506 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005A450D);  // 005A4508 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 005A450D mov eax, [esi]
    c.eax = c.eax + 0x10u;  // 005A450F add eax, 0x10
    W32(c.eax, 0x4u);  // 005A4512 mov dword ptr [eax], 0x04
    c.esi = R32(0x921E54u);  // 005A4518 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x90Cu);  // 005A451E mov eax, [esi+0x90C]
    c.esi = c.esi + 0x904u;  // 005A4524 add esi, 0x904
    if (c.eax <= 0x5u) {  // 005A452D jnbe 0x005A453A
        Push(c, 0x9u);  // 005A452F push 0x09
        Push(c, 0x6u);  // 005A4531 push 0x06
        c.ecx = c.esi;  // 005A4533 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005A453A);  // 005A4535 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 005A453A mov eax, [esi]
    c.eax = c.eax + 0x14u;  // 005A453C add eax, 0x14
    Push(c, 0x807ACCu);  // 005A453F push 0x807ACC
    c.ecx = c.esp + 0xA8u;  // 005A4544 lea ecx, [esp+0xA8]
    W32(c.eax, 0x5u);  // 005A454B mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x005A4556);  // 005A4551 call 0x0011EB50
    Push(c, 0x0u);  // 005A4556 push 0x00
    Push(c, 0x0u);  // 005A4558 push 0x00
    Push(c, 0x0u);  // 005A455A push 0x00
    c.edx = c.esp + 0xB0u;  // 005A455C lea edx, [esp+0xB0]
    Push(c, 0xD786B4Cu);  // 005A4563 push 0xD786B4C
    Push(c, c.edx);  // 005A4568 push edx
    W32(c.esp + 0x56Cu, 0x23u);  // 005A4569 mov dword ptr [esp+0x56C], 0x23
    CallAt(c, R32(0x9221C4u), 0x005A457A);  // 005A4574 call [0x009221C4]
    c.ecx = R32(0x921E54u);  // 005A457A mov ecx, [0x00921E54]
    W32(c.ecx + 0xA40u, c.eax);  // 005A4580 mov [ecx+0xA40], eax
    c.esp = c.esp + 0x14u;  // 005A4586 add esp, 0x14
    c.ecx = c.esp + 0xA4u;  // 005A4589 lea ecx, [esp+0xA4]
    W32(c.esp + 0x558u, c.edi);  // 005A4590 mov [esp+0x558], edi
    CallAt(c, 0x0011D640, 0x005A459C);  // 005A4597 call 0x0011D640
    c.edx = R32(0x921E54u);  // 005A459C mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xA40u);  // 005A45A2 mov eax, [edx+0xA40]
    Push(c, 0x2B53C51Bu);  // 005A45A8 push 0x2B53C51B
    Push(c, c.eax);  // 005A45AD push eax
    CallAt(c, R32(0x9225C0u), 0x005A45B4);  // 005A45AE call [0x009225C0]
    c.eax = R32(0x921E54u);  // 005A45B4 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA40u);  // 005A45B9 mov eax, [eax+0xA40]
    Push(c, c.eax);  // 005A45BF push eax
    CallAt(c, R32(0x922568u), 0x005A45C6);  // 005A45C0 call [0x00922568]
    c.esp = c.esp + 0xCu;  // 005A45C6 add esp, 0x0C
    Push(c, 0x83B134u);  // 005A45C9 push 0x83B134
    c.ecx = c.esp + 0x1A8u;  // 005A45CE lea ecx, [esp+0x1A8]
    CallAt(c, 0x0011EB50, 0x005A45DA);  // 005A45D5 call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 005A45DA mov ecx, [0x00921E54]
    c.edx = c.esp + 0x1A4u;  // 005A45E0 lea edx, [esp+0x1A4]
    W32(c.esp + 0x558u, 0x24u);  // 005A45E7 mov dword ptr [esp+0x558], 0x24
    c.eax = R32(c.ecx + 0xA40u);  // 005A45F2 mov eax, [ecx+0xA40]
    Push(c, c.edx);  // 005A45F8 push edx
    Push(c, c.eax);  // 005A45F9 push eax
    CallAt(c, R32(0x9225B4u), 0x005A4600);  // 005A45FA call [0x009225B4]
    c.esp = c.esp + 0x8u;  // 005A4600 add esp, 0x08
    c.ecx = c.esp + 0x1A4u;  // 005A4603 lea ecx, [esp+0x1A4]
    W32(c.esp + 0x558u, c.edi);  // 005A460A mov [esp+0x558], edi
    CallAt(c, 0x0011D640, 0x005A4616);  // 005A4611 call 0x0011D640
    Push(c, 0x807ABCu);  // 005A4616 push 0x807ABC
    c.ecx = c.esp + 0xB0u;  // 005A461B lea ecx, [esp+0xB0]
    CallAt(c, 0x0011EB50, 0x005A4627);  // 005A4622 call 0x0011EB50
    Push(c, 0x0u);  // 005A4627 push 0x00
    Push(c, 0x0u);  // 005A4629 push 0x00
    Push(c, 0x0u);  // 005A462B push 0x00
    c.eax = c.esp + 0xB8u;  // 005A462D lea eax, [esp+0xB8]
    Push(c, 0xD786B4Cu);  // 005A4634 push 0xD786B4C
    Push(c, c.eax);  // 005A4639 push eax
    W32(c.esp + 0x56Cu, 0x25u);  // 005A463A mov dword ptr [esp+0x56C], 0x25
    CallAt(c, R32(0x9221C4u), 0x005A464B);  // 005A4645 call [0x009221C4]
    c.ecx = R32(0x921E54u);  // 005A464B mov ecx, [0x00921E54]
    W32(c.ecx + 0x8D8u, c.eax);  // 005A4651 mov [ecx+0x8D8], eax
    c.esp = c.esp + 0x14u;  // 005A4657 add esp, 0x14
    c.ecx = c.esp + 0xACu;  // 005A465A lea ecx, [esp+0xAC]
    W32(c.esp + 0x558u, c.edi);  // 005A4661 mov [esp+0x558], edi
    CallAt(c, 0x0011D640, 0x005A466D);  // 005A4668 call 0x0011D640
    c.edx = R32(0x921E54u);  // 005A466D mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0x8D8u);  // 005A4673 mov eax, [edx+0x8D8]
    Push(c, 0xCu);  // 005A4679 push 0x0C
    W32(c.esp + 0x160u, c.eax);  // 005A467B mov [esp+0x160], eax
    CallAt(c, R32(0x922928u), 0x005A4688);  // 005A4682 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A4688 add esp, 0x04
    if (c.eax != 0) {  // 005A468D jz 0x005A46AE
        W32(c.eax, 0x7F48D4u);  // 005A468F mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A4695 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x589DE0u);  // 005A469B mov dword ptr [eax+0x04], 0x589DE0
        c.ecx = R32(c.esp + 0x15Cu);  // 005A46A2 mov ecx, [esp+0x15C]
        W32(c.eax + 0x8u, c.ecx);  // 005A46A9 mov [eax+0x08], ecx
        goto loc_005A46B0;  // 005A46AC jmp 0x005A46B0
    }
    c.eax = 0u;  // 005A46AE xor eax, eax
loc_005A46B0:
    c.edx = R32(c.esp + 0x15Cu);  // 005A46B0 mov edx, [esp+0x15C]
    Push(c, 0x0u);  // 005A46B7 push 0x00
    Push(c, c.eax);  // 005A46B9 push eax
    Push(c, c.edx);  // 005A46BA push edx
    Push(c, 0x0u);  // 005A46BB push 0x00
    Push(c, 0x0u);  // 005A46BD push 0x00
    Push(c, 0x0u);  // 005A46BF push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A46C7);  // 005A46C1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005A46C7 add esp, 0x18
    Push(c, 0x807AB4u);  // 005A46CA push 0x807AB4
    c.ecx = c.esp + 0x3D8u;  // 005A46CF lea ecx, [esp+0x3D8]
    CallAt(c, 0x0011EB50, 0x005A46DB);  // 005A46D6 call 0x0011EB50
    Push(c, 0x0u);  // 005A46DB push 0x00
    Push(c, 0x0u);  // 005A46DD push 0x00
    Push(c, 0x0u);  // 005A46DF push 0x00
    Push(c, 0xD786B4Cu);  // 005A46E1 push 0xD786B4C
    Push(c, c.eax);  // 005A46E6 push eax
    W32(c.esp + 0x56Cu, 0x26u);  // 005A46E7 mov dword ptr [esp+0x56C], 0x26
    CallAt(c, R32(0x9221C4u), 0x005A46F8);  // 005A46F2 call [0x009221C4]
    c.ecx = R32(0x921E54u);  // 005A46F8 mov ecx, [0x00921E54]
    W32(c.ecx + 0xBDCu, c.eax);  // 005A46FE mov [ecx+0xBDC], eax
    c.esp = c.esp + 0x14u;  // 005A4704 add esp, 0x14
    c.ecx = c.esp + 0x3D4u;  // 005A4707 lea ecx, [esp+0x3D4]
    W32(c.esp + 0x558u, c.edi);  // 005A470E mov [esp+0x558], edi
    CallAt(c, 0x0011D640, 0x005A471A);  // 005A4715 call 0x0011D640
    Push(c, 0x807AA8u);  // 005A471A push 0x807AA8
    c.ecx = c.esp + 0x344u;  // 005A471F lea ecx, [esp+0x344]
    CallAt(c, 0x0011EB50, 0x005A472B);  // 005A4726 call 0x0011EB50
    Push(c, 0x0u);  // 005A472B push 0x00
    Push(c, 0x0u);  // 005A472D push 0x00
    Push(c, 0x0u);  // 005A472F push 0x00
    Push(c, 0xD786B4Cu);  // 005A4731 push 0xD786B4C
    c.ebx = 0x27u;  // 005A4736 mov ebx, 0x27
    Push(c, c.eax);  // 005A473B push eax
    W32(c.esp + 0x56Cu, c.ebx);  // 005A473C mov [esp+0x56C], ebx
    CallAt(c, R32(0x9221C4u), 0x005A4749);  // 005A4743 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005A4749 add esp, 0x14
    c.edx = c.esp + 0x3F4u;  // 005A474C lea edx, [esp+0x3F4]
    Push(c, c.edx);  // 005A4753 push edx
    c.ecx = c.esp + 0x334u;  // 005A4754 lea ecx, [esp+0x334]
    W32(c.esp + 0x334u, c.eax);  // 005A475B mov [esp+0x334], eax
    CallAt(c, 0x00119DE0, 0x005A4767);  // 005A4762 call 0x00119DE0
    c.ecx = R32(0x921E54u);  // 005A4767 mov ecx, [0x00921E54]
    Push(c, c.eax);  // 005A476D push eax
    c.ecx = c.ecx + 0xD80u;  // 005A476E add ecx, 0xD80
    W8(c.esp + 0x55Cu, uint8_t(0x28u));  // 005A4774 mov byte ptr [esp+0x55C], 0x28
    CallAt(c, 0x0011D600, 0x005A4781);  // 005A477C call 0x0011D600
    c.ecx = c.esp + 0x3F4u;  // 005A4781 lea ecx, [esp+0x3F4]
    W8(c.esp + 0x558u, uint8_t((c.ebx & 0xFF)));  // 005A4788 mov byte ptr [esp+0x558], bl
    CallAt(c, 0x0011D640, 0x005A4794);  // 005A478F call 0x0011D640
    c.ecx = c.esp + 0x340u;  // 005A4794 lea ecx, [esp+0x340]
    W32(c.esp + 0x558u, c.edi);  // 005A479B mov [esp+0x558], edi
    CallAt(c, 0x0011D640, 0x005A47A7);  // 005A47A2 call 0x0011D640
    Push(c, 0x807A98u);  // 005A47A7 push 0x807A98
    c.ecx = c.esp + 0xB8u;  // 005A47AC lea ecx, [esp+0xB8]
    CallAt(c, 0x0011EB50, 0x005A47B8);  // 005A47B3 call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005A47B8 mov esi, [0x00921E54]
    c.esi = c.esi + 0xDB4u;  // 005A47BE add esi, 0xDB4
    W32(c.esp + 0x558u, 0x29u);  // 005A47C4 mov dword ptr [esp+0x558], 0x29
    if (R32(c.esi + 0x8u) <= 0xCu) {  // 005A47D3 jnbe 0x005A47E0
        Push(c, 0x10u);  // 005A47D5 push 0x10
        Push(c, 0xDu);  // 005A47D7 push 0x0D
        c.ecx = c.esi;  // 005A47D9 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A47E0);  // 005A47DB call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A47E0 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A47E2 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0xB4u;  // 005A47EA lea eax, [esp+0xB4]
    Push(c, c.eax);  // 005A47F1 push eax
    c.ecx = c.esp + 0x1B4u;  // 005A47F2 lea ecx, [esp+0x1B4]
    c.esi = c.esi + 0x30u;  // 005A47F9 add esi, 0x30
    W32(c.esp + 0x1B4u, c.xmm[0].u[0]);  // 005A47FC movss [esp+0x1B4], xmm0
    W32(c.esp + 0x1B8u, c.xmm[0].u[0]);  // 005A4805 movss [esp+0x1B8], xmm0
    W32(c.esp + 0x1BCu, c.xmm[0].u[0]);  // 005A480E movss [esp+0x1BC], xmm0
    c.esi = R32(c.esi);  // 005A4817 mov esi, [esi]
    Push(c, c.ecx);  // 005A4819 push ecx
    Push(c, c.esi);  // 005A481A push esi
    CallAt(c, R32(0x92261Cu), 0x005A4821);  // 005A481B call [0x0092261C]
    c.esp = c.esp + 0xCu;  // 005A4821 add esp, 0x0C
    c.ecx = c.esp + 0xB4u;  // 005A4824 lea ecx, [esp+0xB4]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A482B mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A483B);  // 005A4836 call 0x0011D640
    c.edi = R32(c.esp + 0x1B0u);  // 005A483B mov edi, [esp+0x1B0]
    c.ebp = R32(c.esp + 0x1B4u);  // 005A4842 mov ebp, [esp+0x1B4]
    c.ebx = R32(c.esp + 0x1B8u);  // 005A4849 mov ebx, [esp+0x1B8]
    c.eax = R32(0x921E54u);  // 005A4850 mov eax, [0x00921E54]
    c.esp = c.esp - 0xCu;  // 005A4855 sub esp, 0x0C
    c.edx = c.esp;  // 005A4858 mov edx, esp
    W32(c.edx, c.edi);  // 005A485A mov [edx], edi
    W32(c.edx + 0x4u, c.ebp);  // 005A485C mov [edx+0x04], ebp
    W32(c.edx + 0x8u, c.ebx);  // 005A485F mov [edx+0x08], ebx
    c.ecx = R32(c.eax + 0xBDCu);  // 005A4862 mov ecx, [eax+0xBDC]
    Push(c, c.ecx);  // 005A4868 push ecx
    CallAt(c, R32(0x922B24u), 0x005A486F);  // 005A4869 call [0x00922B24]
    LoadSS(c, 0, R32(0x83EB64u));  // 005A486F movss xmm0, dword ptr [0x0083EB64]
    W32(c.esp + 0x324u, c.xmm[0].u[0]);  // 005A4877 movss [esp+0x324], xmm0
    LoadSS(c, 0, R32(0x83EB60u));  // 005A4880 movss xmm0, dword ptr [0x0083EB60]
    c.eax = R32(c.esp + 0x324u);  // 005A4888 mov eax, [esp+0x324]
    c.esp = c.esp + 0x4u;  // 005A488F add esp, 0x04
    W32(c.esp + 0x324u, c.xmm[0].u[0]);  // 005A4892 movss [esp+0x324], xmm0
    c.xmm[0] = X86Xmm{};  // 005A489B xorps xmm0, xmm0
    c.ecx = R32(c.esp + 0x324u);  // 005A489E mov ecx, [esp+0x324]
    c.edx = c.esp;  // 005A48A5 mov edx, esp
    W32(c.edx, c.eax);  // 005A48A7 mov [edx], eax
    W32(c.esp + 0x328u, c.xmm[0].u[0]);  // 005A48A9 movss [esp+0x328], xmm0
    c.eax = R32(c.esp + 0x328u);  // 005A48B2 mov eax, [esp+0x328]
    W32(c.edx + 0x4u, c.ecx);  // 005A48B9 mov [edx+0x04], ecx
    c.ecx = R32(0x921E54u);  // 005A48BC mov ecx, [0x00921E54]
    W32(c.edx + 0x8u, c.eax);  // 005A48C2 mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0xBDCu);  // 005A48C5 mov edx, [ecx+0xBDC]
    Push(c, c.edx);  // 005A48CB push edx
    CallAt(c, R32(0x922BA4u), 0x005A48D2);  // 005A48CC call [0x00922BA4]
    c.ecx = R32(0x921E54u);  // 005A48D2 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x10u;  // 005A48D8 add esp, 0x10
    c.eax = c.esp + 0x350u;  // 005A48DB lea eax, [esp+0x350]
    Push(c, c.eax);  // 005A48E2 push eax
    c.ecx = c.ecx + 0xBDCu;  // 005A48E3 add ecx, 0xBDC
    CallAt(c, 0x00119DE0, 0x005A48EE);  // 005A48E9 call 0x00119DE0
    c.ecx = R32(0x921E54u);  // 005A48EE mov ecx, [0x00921E54]
    Push(c, c.eax);  // 005A48F4 push eax
    W32(c.esp + 0x55Cu, 0x2Au);  // 005A48F5 mov dword ptr [esp+0x55C], 0x2A
    c.eax = R32(c.ecx + 0xBDCu);  // 005A4900 mov eax, [ecx+0xBDC]
    Push(c, c.eax);  // 005A4906 push eax
    W32(c.esp + 0x4D4u, c.eax);  // 005A4907 mov [esp+0x4D4], eax
    CallAt(c, 0x0011DB20, 0x005A4913);  // 005A490E call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A4913 add esp, 0x04
    ua = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 005A4918 mov [esp+0x18], eax
    if (ua == 0) {  // 005A491C jnz 0x005A4926
        W32(c.esp + 0x18u, 0x922E94u);  // 005A491E mov dword ptr [esp+0x18], 0x922E94
    }
    c.ecx = R32(c.esp + 0x18u);  // 005A4926 mov ecx, [esp+0x18]
    Push(c, 0xCE67DD8u);  // 005A492A push 0xCE67DD8
    CallAt(c, 0x0011DB70, 0x005A4934);  // 005A492F call 0x0011DB70
    c.esi = c.eax;  // 005A4934 mov esi, eax
    if (c.esi == 0) {  // 005A4938 jnz 0x005A4996
        Push(c, c.eax);  // 005A493A push eax
        c.ecx = c.esp + 0x3E4u;  // 005A493B lea ecx, [esp+0x3E4]
        CallAt(c, 0x0011D5D0, 0x005A4947);  // 005A4942 call 0x0011D5D0
        c.edx = c.esp + 0x1B0u;  // 005A4947 lea edx, [esp+0x1B0]
        W32(c.esp + 0x14u, c.edx);  // 005A494E mov [esp+0x14], edx
        Push(c, c.eax);  // 005A4952 push eax
        c.ecx = c.edx;  // 005A4953 mov ecx, edx
        W8(c.esp + 0x560u, uint8_t(0x2Cu));  // 005A4955 mov byte ptr [esp+0x560], 0x2C
        CallAt(c, 0x0011D5E0, 0x005A4962);  // 005A495D call 0x0011D5E0
        c.eax = R32(c.esp + 0x1B0u);  // 005A4962 mov eax, [esp+0x1B0]
        c.ecx = R32(c.esp + 0x18u);  // 005A4969 mov ecx, [esp+0x18]
        Push(c, c.eax);  // 005A496D push eax
        Push(c, 0xCE67DD8u);  // 005A496E push 0xCE67DD8
        W8(c.esp + 0x564u, uint8_t(0x2Bu));  // 005A4973 mov byte ptr [esp+0x564], 0x2B
        CallAt(c, 0x0011EA10, 0x005A4980);  // 005A497B call 0x0011EA10
        c.ecx = c.esp + 0x3E0u;  // 005A4980 lea ecx, [esp+0x3E0]
        c.esi = c.eax;  // 005A4987 mov esi, eax
        W8(c.esp + 0x55Cu, uint8_t(0x2Au));  // 005A4989 mov byte ptr [esp+0x55C], 0x2A
        CallAt(c, 0x0011D640, 0x005A4996);  // 005A4991 call 0x0011D640
    }
    c.ecx = c.esi;  // 005A4996 mov ecx, esi
    CallAt(c, 0x0011D600, 0x005A499D);  // 005A4998 call 0x0011D600
    c.esi = c.esi | 0xFFFFFFFFu;  // 005A499D or esi, 0xFFFFFFFF
    c.ecx = c.esp + 0x350u;  // 005A49A0 lea ecx, [esp+0x350]
    W32(c.esp + 0x558u, c.esi);  // 005A49A7 mov [esp+0x558], esi
    CallAt(c, 0x0011D640, 0x005A49B3);  // 005A49AE call 0x0011D640
    Push(c, 0x807A8Cu);  // 005A49B3 push 0x807A8C
    c.ecx = c.esp + 0x2C8u;  // 005A49B8 lea ecx, [esp+0x2C8]
    CallAt(c, 0x0011EB50, 0x005A49C4);  // 005A49BF call 0x0011EB50
    Push(c, 0x0u);  // 005A49C4 push 0x00
    Push(c, 0x0u);  // 005A49C6 push 0x00
    Push(c, 0x0u);  // 005A49C8 push 0x00
    Push(c, 0xD786B4Cu);  // 005A49CA push 0xD786B4C
    Push(c, c.eax);  // 005A49CF push eax
    W32(c.esp + 0x56Cu, 0x2Eu);  // 005A49D0 mov dword ptr [esp+0x56C], 0x2E
    CallAt(c, R32(0x9221C4u), 0x005A49E1);  // 005A49DB call [0x009221C4]
    c.ecx = R32(0x921E54u);  // 005A49E1 mov ecx, [0x00921E54]
    W32(c.ecx + 0x8E8u, c.eax);  // 005A49E7 mov [ecx+0x8E8], eax
    c.esp = c.esp + 0x14u;  // 005A49ED add esp, 0x14
    c.ecx = c.esp + 0x2C4u;  // 005A49F0 lea ecx, [esp+0x2C4]
    W32(c.esp + 0x558u, c.esi);  // 005A49F7 mov [esp+0x558], esi
    CallAt(c, 0x0011D640, 0x005A4A03);  // 005A49FE call 0x0011D640
    c.eax = R32(0x921E54u);  // 005A4A03 mov eax, [0x00921E54]
    c.esp = c.esp - 0xCu;  // 005A4A08 sub esp, 0x0C
    c.edx = c.esp;  // 005A4A0B mov edx, esp
    W32(c.edx, c.edi);  // 005A4A0D mov [edx], edi
    W32(c.edx + 0x4u, c.ebp);  // 005A4A0F mov [edx+0x04], ebp
    W32(c.edx + 0x8u, c.ebx);  // 005A4A12 mov [edx+0x08], ebx
    c.ecx = R32(c.eax + 0x8E8u);  // 005A4A15 mov ecx, [eax+0x8E8]
    Push(c, c.ecx);  // 005A4A1B push ecx
    CallAt(c, R32(0x922B24u), 0x005A4A22);  // 005A4A1C call [0x00922B24]
    c.xmm[0] = X86Xmm{};  // 005A4A22 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB60u));  // 005A4A25 movss xmm1, dword ptr [0x0083EB60]
    W32(c.esp + 0x334u, c.xmm[0].u[0]);  // 005A4A2D movss [esp+0x334], xmm0
    c.eax = R32(c.esp + 0x334u);  // 005A4A36 mov eax, [esp+0x334]
    c.esp = c.esp + 0x4u;  // 005A4A3D add esp, 0x04
    W32(c.esp + 0x334u, c.xmm[1].u[0]);  // 005A4A40 movss [esp+0x334], xmm1
    c.ecx = R32(c.esp + 0x334u);  // 005A4A49 mov ecx, [esp+0x334]
    c.edx = c.esp;  // 005A4A50 mov edx, esp
    W32(c.edx, c.eax);  // 005A4A52 mov [edx], eax
    W32(c.esp + 0x338u, c.xmm[0].u[0]);  // 005A4A54 movss [esp+0x338], xmm0
    c.eax = R32(c.esp + 0x338u);  // 005A4A5D mov eax, [esp+0x338]
    W32(c.edx + 0x4u, c.ecx);  // 005A4A64 mov [edx+0x04], ecx
    c.ecx = R32(0x921E54u);  // 005A4A67 mov ecx, [0x00921E54]
    W32(c.edx + 0x8u, c.eax);  // 005A4A6D mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0x8E8u);  // 005A4A70 mov edx, [ecx+0x8E8]
    Push(c, c.edx);  // 005A4A76 push edx
    CallAt(c, R32(0x922BA4u), 0x005A4A7D);  // 005A4A77 call [0x00922BA4]
    c.eax = R32(0x921E54u);  // 005A4A7D mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0x8E8u);  // 005A4A82 mov eax, [eax+0x8E8]
    Push(c, c.eax);  // 005A4A88 push eax
    CallAt(c, R32(0x9225A0u), 0x005A4A8F);  // 005A4A89 call [0x009225A0]
    c.ecx = R32(0x921E54u);  // 005A4A8F mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0x8E8u);  // 005A4A95 mov eax, [ecx+0x8E8]
    Push(c, c.eax);  // 005A4A9B push eax
    CallAt(c, R32(0x922568u), 0x005A4AA2);  // 005A4A9C call [0x00922568]
    c.edx = R32(0x921E54u);  // 005A4AA2 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xBDCu);  // 005A4AA8 mov eax, [edx+0xBDC]
    Push(c, c.eax);  // 005A4AAE push eax
    c.ecx = c.esp + 0x50Cu;  // 005A4AAF lea ecx, [esp+0x50C]
    Push(c, c.ecx);  // 005A4AB6 push ecx
    CallAt(c, R32(0x922B20u), 0x005A4ABD);  // 005A4AB7 call [0x00922B20]
    c.edx = R32(0x921E54u);  // 005A4ABD mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xBDCu);  // 005A4AC3 mov eax, [edx+0xBDC]
    Push(c, c.eax);  // 005A4AC9 push eax
    c.ecx = c.esp + 0x52Cu;  // 005A4ACA lea ecx, [esp+0x52C]
    Push(c, c.ecx);  // 005A4AD1 push ecx
    CallAt(c, R32(0x922BA0u), 0x005A4AD8);  // 005A4AD2 call [0x00922BA0]
    c.esp = c.esp + 0x28u;  // 005A4AD8 add esp, 0x28
    Push(c, 0x8007C4u);  // 005A4ADB push 0x8007C4
    c.ecx = c.esp + 0xC0u;  // 005A4AE0 lea ecx, [esp+0xC0]
    CallAt(c, 0x0011EB50, 0x005A4AEC);  // 005A4AE7 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 005A4AEC movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(0x921E54u);  // 005A4AF4 mov edx, [0x00921E54]
    W32(c.esp + 0x558u, 0x2Fu);  // 005A4AFA mov dword ptr [esp+0x558], 0x2F
    W32(c.esp + 0x1D4u, c.xmm[0].u[0]);  // 005A4B05 movss [esp+0x1D4], xmm0
    W32(c.esp + 0x1D8u, c.xmm[0].u[0]);  // 005A4B0E movss [esp+0x1D8], xmm0
    W32(c.esp + 0x1DCu, c.xmm[0].u[0]);  // 005A4B17 movss [esp+0x1DC], xmm0
    c.eax = R32(c.edx + 0xBDCu);  // 005A4B20 mov eax, [edx+0xBDC]
    c.ecx = c.esp + 0xBCu;  // 005A4B26 lea ecx, [esp+0xBC]
    Push(c, c.ecx);  // 005A4B2D push ecx
    c.edx = c.esp + 0x1D8u;  // 005A4B2E lea edx, [esp+0x1D8]
    Push(c, c.edx);  // 005A4B35 push edx
    Push(c, c.eax);  // 005A4B36 push eax
    CallAt(c, R32(0x92261Cu), 0x005A4B3D);  // 005A4B37 call [0x0092261C]
    c.esp = c.esp + 0xCu;  // 005A4B3D add esp, 0x0C
    c.ecx = c.esp + 0xBCu;  // 005A4B40 lea ecx, [esp+0xBC]
    W32(c.esp + 0x558u, c.esi);  // 005A4B47 mov [esp+0x558], esi
    CallAt(c, 0x0011D640, 0x005A4B53);  // 005A4B4E call 0x0011D640
    Push(c, 0x8007C4u);  // 005A4B53 push 0x8007C4
    c.ecx = c.esp + 0x18Cu;  // 005A4B58 lea ecx, [esp+0x18C]
    CallAt(c, 0x0011EB50, 0x005A4B64);  // 005A4B5F call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 005A4B64 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(0x921E54u);  // 005A4B6C mov eax, [0x00921E54]
    c.ecx = c.esp + 0x188u;  // 005A4B71 lea ecx, [esp+0x188]
    Push(c, c.ecx);  // 005A4B78 push ecx
    c.edx = c.esp + 0x250u;  // 005A4B79 lea edx, [esp+0x250]
    W32(c.esp + 0x55Cu, 0x30u);  // 005A4B80 mov dword ptr [esp+0x55C], 0x30
    W32(c.esp + 0x250u, c.xmm[0].u[0]);  // 005A4B8B movss [esp+0x250], xmm0
    W32(c.esp + 0x254u, c.xmm[0].u[0]);  // 005A4B94 movss [esp+0x254], xmm0
    W32(c.esp + 0x258u, c.xmm[0].u[0]);  // 005A4B9D movss [esp+0x258], xmm0
    c.eax = R32(c.eax + 0xBDCu);  // 005A4BA6 mov eax, [eax+0xBDC]
    Push(c, c.edx);  // 005A4BAC push edx
    Push(c, c.eax);  // 005A4BAD push eax
    CallAt(c, R32(0x922620u), 0x005A4BB4);  // 005A4BAE call [0x00922620]
    c.esp = c.esp + 0xCu;  // 005A4BB4 add esp, 0x0C
    c.ecx = c.esp + 0x188u;  // 005A4BB7 lea ecx, [esp+0x188]
    W32(c.esp + 0x558u, c.esi);  // 005A4BBE mov [esp+0x558], esi
    CallAt(c, 0x0011D640, 0x005A4BCA);  // 005A4BC5 call 0x0011D640
    Push(c, 0x807A80u);  // 005A4BCA push 0x807A80
    c.ecx = c.esp + 0x2CCu;  // 005A4BCF lea ecx, [esp+0x2CC]
    CallAt(c, 0x0011EB50, 0x005A4BDB);  // 005A4BD6 call 0x0011EB50
    Push(c, 0x0u);  // 005A4BDB push 0x00
    Push(c, 0x0u);  // 005A4BDD push 0x00
    Push(c, 0x0u);  // 005A4BDF push 0x00
    Push(c, 0xD786B4Cu);  // 005A4BE1 push 0xD786B4C
    Push(c, c.eax);  // 005A4BE6 push eax
    W32(c.esp + 0x56Cu, 0x31u);  // 005A4BE7 mov dword ptr [esp+0x56C], 0x31
    CallAt(c, R32(0x9221C4u), 0x005A4BF8);  // 005A4BF2 call [0x009221C4]
    c.ecx = R32(0x921E54u);  // 005A4BF8 mov ecx, [0x00921E54]
    W32(c.ecx + 0xDE4u, c.eax);  // 005A4BFE mov [ecx+0xDE4], eax
    c.esp = c.esp + 0x14u;  // 005A4C04 add esp, 0x14
    c.ecx = c.esp + 0x2C8u;  // 005A4C07 lea ecx, [esp+0x2C8]
    W32(c.esp + 0x558u, c.esi);  // 005A4C0E mov [esp+0x558], esi
    CallAt(c, 0x0011D640, 0x005A4C1A);  // 005A4C15 call 0x0011D640
    c.eax = R32(c.esp + 0x1D4u);  // 005A4C1A mov eax, [esp+0x1D4]
    c.ecx = R32(c.esp + 0x1D8u);  // 005A4C21 mov ecx, [esp+0x1D8]
    c.esp = c.esp - 0xCu;  // 005A4C28 sub esp, 0x0C
    c.edx = c.esp;  // 005A4C2B mov edx, esp
    W32(c.edx, c.eax);  // 005A4C2D mov [edx], eax
    c.eax = R32(c.esp + 0x1E8u);  // 005A4C2F mov eax, [esp+0x1E8]
    W32(c.edx + 0x4u, c.ecx);  // 005A4C36 mov [edx+0x04], ecx
    c.ecx = R32(0x921E54u);  // 005A4C39 mov ecx, [0x00921E54]
    W32(c.edx + 0x8u, c.eax);  // 005A4C3F mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0xDE4u);  // 005A4C42 mov edx, [ecx+0xDE4]
    Push(c, c.edx);  // 005A4C48 push edx
    CallAt(c, R32(0x922B24u), 0x005A4C4F);  // 005A4C49 call [0x00922B24]
    c.ecx = R32(c.esp + 0x25Cu);  // 005A4C4F mov ecx, [esp+0x25C]
    c.edx = R32(c.esp + 0x260u);  // 005A4C56 mov edx, [esp+0x260]
    c.esp = c.esp + 0x4u;  // 005A4C5D add esp, 0x04
    c.eax = c.esp;  // 005A4C60 mov eax, esp
    W32(c.eax, c.ecx);  // 005A4C62 mov [eax], ecx
    c.ecx = R32(c.esp + 0x260u);  // 005A4C64 mov ecx, [esp+0x260]
    W32(c.eax + 0x4u, c.edx);  // 005A4C6B mov [eax+0x04], edx
    c.edx = R32(0x921E54u);  // 005A4C6E mov edx, [0x00921E54]
    W32(c.eax + 0x8u, c.ecx);  // 005A4C74 mov [eax+0x08], ecx
    c.eax = R32(c.edx + 0xDE4u);  // 005A4C77 mov eax, [edx+0xDE4]
    Push(c, c.eax);  // 005A4C7D push eax
    CallAt(c, R32(0x922BA4u), 0x005A4C84);  // 005A4C7E call [0x00922BA4]
    c.ecx = R32(0x921E54u);  // 005A4C84 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xDE4u);  // 005A4C8A mov edx, [ecx+0xDE4]
    Push(c, c.edx);  // 005A4C90 push edx
    c.eax = c.esp + 0x54Cu;  // 005A4C91 lea eax, [esp+0x54C]
    Push(c, c.eax);  // 005A4C98 push eax
    CallAt(c, R32(0x922BA0u), 0x005A4C9F);  // 005A4C99 call [0x00922BA0]
    c.edi = R32(c.eax);  // 005A4C9F mov edi, [eax]
    c.ebp = R32(c.eax + 0x4u);  // 005A4CA1 mov ebp, [eax+0x04]
    c.ebx = R32(c.eax + 0x8u);  // 005A4CA4 mov ebx, [eax+0x08]
    c.ecx = R32(0x921E54u);  // 005A4CA7 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xDE4u);  // 005A4CAD mov eax, [ecx+0xDE4]
    Push(c, c.eax);  // 005A4CB3 push eax
    W32(c.esp + 0x4F4u, c.eax);  // 005A4CB4 mov [esp+0x4F4], eax
    CallAt(c, 0x0011DB20, 0x005A4CC0);  // 005A4CBB call 0x0011DB20
    c.esi = c.eax;  // 005A4CC0 mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 005A4CC2 add esp, 0x1C
    if (c.esi == 0) {  // 005A4CC7 jnz 0x005A4CCE
        c.esi = 0x922E94u;  // 005A4CC9 mov esi, 0x922E94
    }
    Push(c, 0xD8F389A7u);  // 005A4CCE push 0xD8F389A7
    c.ecx = c.esi;  // 005A4CD3 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005A4CDA);  // 005A4CD5 call 0x0011DB70
    if (c.eax != 0) goto loc_005A4D41;  // 005A4CDC jnz 0x005A4D41
    LoadSS(c, 0, R32(0x922EB8u));  // 005A4CDE movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x4u);  // 005A4CE6 push 0x04
    Push(c, 0xCu);  // 005A4CE8 push 0x0C
    W32(c.esp + 0x33Cu, c.xmm[0].u[0]);  // 005A4CEA movss [esp+0x33C], xmm0
    W32(c.esp + 0x340u, c.xmm[0].u[0]);  // 005A4CF3 movss [esp+0x340], xmm0
    W32(c.esp + 0x344u, c.xmm[0].u[0]);  // 005A4CFC movss [esp+0x344], xmm0
    CallAt(c, 0x002FB3D0, 0x005A4D0A);  // 005A4D05 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 005A4D0A add esp, 0x08
    if (c.eax != 0) {  // 005A4D0F jz 0x005A4D32
        c.ecx = R32(c.esp + 0x334u);  // 005A4D11 mov ecx, [esp+0x334]
        c.edx = c.eax;  // 005A4D18 mov edx, eax
        W32(c.edx, c.ecx);  // 005A4D1A mov [edx], ecx
        c.ecx = R32(c.esp + 0x338u);  // 005A4D1C mov ecx, [esp+0x338]
        W32(c.edx + 0x4u, c.ecx);  // 005A4D23 mov [edx+0x04], ecx
        c.ecx = R32(c.esp + 0x33Cu);  // 005A4D26 mov ecx, [esp+0x33C]
        W32(c.edx + 0x8u, c.ecx);  // 005A4D2D mov [edx+0x08], ecx
        goto loc_005A4D34;  // 005A4D30 jmp 0x005A4D34
    }
    c.eax = 0u;  // 005A4D32 xor eax, eax
loc_005A4D34:
    Push(c, c.eax);  // 005A4D34 push eax
    Push(c, 0xD8F389A7u);  // 005A4D35 push 0xD8F389A7
    c.ecx = c.esi;  // 005A4D3A mov ecx, esi
    CallAt(c, 0x0011EA10, 0x005A4D41);  // 005A4D3C call 0x0011EA10
loc_005A4D41:
    c.edx = R32(c.eax);  // 005A4D41 mov edx, [eax]
    W32(c.edx, c.edi);  // 005A4D43 mov [edx], edi
    W32(c.edx + 0x4u, c.ebp);  // 005A4D45 mov [edx+0x04], ebp
    Push(c, 0x8007C4u);  // 005A4D48 push 0x8007C4
    c.ecx = c.esp + 0xC8u;  // 005A4D4D lea ecx, [esp+0xC8]
    W32(c.edx + 0x8u, c.ebx);  // 005A4D54 mov [edx+0x08], ebx
    CallAt(c, 0x0011EB50, 0x005A4D5C);  // 005A4D57 call 0x0011EB50
    c.eax = R32(0x921E54u);  // 005A4D5C mov eax, [0x00921E54]
    W32(c.esp + 0x558u, 0x32u);  // 005A4D61 mov dword ptr [esp+0x558], 0x32
    c.ecx = R32(c.eax + 0xBDCu);  // 005A4D6C mov ecx, [eax+0xBDC]
    c.eax = R32(c.eax + 0xDE4u);  // 005A4D72 mov eax, [eax+0xDE4]
    c.edx = c.esp + 0xC4u;  // 005A4D78 lea edx, [esp+0xC4]
    Push(c, c.edx);  // 005A4D7F push edx
    Push(c, c.ecx);  // 005A4D80 push ecx
    Push(c, c.eax);  // 005A4D81 push eax
    CallAt(c, R32(0x9224F8u), 0x005A4D88);  // 005A4D82 call [0x009224F8]
    c.esp = c.esp + 0xCu;  // 005A4D88 add esp, 0x0C
    c.ecx = c.esp + 0xC4u;  // 005A4D8B lea ecx, [esp+0xC4]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A4D92 mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A4DA2);  // 005A4D9D call 0x0011D640
    c.eax = R32(0x921E54u);  // 005A4DA2 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 005A4DA7 mov ecx, [eax+0xA20]
    c.eax = R32(c.eax + 0xBDCu);  // 005A4DAD mov eax, [eax+0xBDC]
    Push(c, c.ecx);  // 005A4DB3 push ecx
    Push(c, c.eax);  // 005A4DB4 push eax
    CallAt(c, R32(0x9224FCu), 0x005A4DBB);  // 005A4DB5 call [0x009224FC]
    c.eax = R32(0x921E54u);  // 005A4DBB mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 005A4DC0 mov ecx, [eax+0xA20]
    c.eax = R32(c.eax + 0x8E8u);  // 005A4DC6 mov eax, [eax+0x8E8]
    Push(c, c.ecx);  // 005A4DCC push ecx
    Push(c, c.eax);  // 005A4DCD push eax
    CallAt(c, R32(0x9224FCu), 0x005A4DD4);  // 005A4DCE call [0x009224FC]
    c.eax = R32(0x921E54u);  // 005A4DD4 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x8E8u);  // 005A4DD9 mov ecx, [eax+0x8E8]
    Push(c, c.ecx);  // 005A4DDF push ecx
    c.edx = c.esp + 0x534u;  // 005A4DE0 lea edx, [esp+0x534]
    Push(c, c.edx);  // 005A4DE7 push edx
    CallAt(c, R32(0x922B20u), 0x005A4DEE);  // 005A4DE8 call [0x00922B20]
    c.esi = R32(0x921E54u);  // 005A4DEE mov esi, [0x00921E54]
    c.edi = R32(c.eax);  // 005A4DF4 mov edi, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 005A4DF6 mov ebx, [eax+0x04]
    c.ebp = R32(c.eax + 0x8u);  // 005A4DF9 mov ebp, [eax+0x08]
    c.eax = R32(c.esi + 0xDBCu);  // 005A4DFC mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 005A4E02 add esi, 0xDB4
    c.esp = c.esp + 0x18u;  // 005A4E08 add esp, 0x18
    if (c.eax <= 0xBu) {  // 005A4E0E jnbe 0x005A4E1B
        Push(c, 0xFu);  // 005A4E10 push 0x0F
        Push(c, 0xCu);  // 005A4E12 push 0x0C
        c.ecx = c.esi;  // 005A4E14 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A4E1B);  // 005A4E16 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A4E1B mov esi, [esi]
    c.esp = c.esp - 0xCu;  // 005A4E1D sub esp, 0x0C
    c.eax = c.esp;  // 005A4E20 mov eax, esp
    W32(c.eax, c.edi);  // 005A4E22 mov [eax], edi
    W32(c.eax + 0x4u, c.ebx);  // 005A4E24 mov [eax+0x04], ebx
    c.esi = c.esi + 0x2Cu;  // 005A4E27 add esi, 0x2C
    W32(c.eax + 0x8u, c.ebp);  // 005A4E2A mov [eax+0x08], ebp
    c.ecx = R32(c.esi);  // 005A4E2D mov ecx, [esi]
    Push(c, c.ecx);  // 005A4E2F push ecx
    CallAt(c, R32(0x922B24u), 0x005A4E36);  // 005A4E30 call [0x00922B24]
    c.esi = R32(0x921E54u);  // 005A4E36 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 005A4E3C mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 005A4E42 add esi, 0xDB4
    c.esp = c.esp + 0x10u;  // 005A4E48 add esp, 0x10
    if (c.eax <= 0xBu) {  // 005A4E4E jnbe 0x005A4E5B
        Push(c, 0xFu);  // 005A4E50 push 0x0F
        Push(c, 0xCu);  // 005A4E52 push 0x0C
        c.ecx = c.esi;  // 005A4E54 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A4E5B);  // 005A4E56 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A4E5B mov eax, [esi]
    c.edx = R32(0x921E54u);  // 005A4E5D mov edx, [0x00921E54]
    c.ecx = R32(c.edx + 0xA20u);  // 005A4E63 mov ecx, [edx+0xA20]
    c.eax = c.eax + 0x2Cu;  // 005A4E69 add eax, 0x2C
    c.eax = R32(c.eax);  // 005A4E6C mov eax, [eax]
    Push(c, c.ecx);  // 005A4E6E push ecx
    Push(c, c.eax);  // 005A4E6F push eax
    CallAt(c, R32(0x9224FCu), 0x005A4E76);  // 005A4E70 call [0x009224FC]
    c.eax = R32(0x921E54u);  // 005A4E76 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x8E8u);  // 005A4E7B mov ecx, [eax+0x8E8]
    Push(c, 0xCu);  // 005A4E81 push 0x0C
    W32(c.esp + 0x174u, c.ecx);  // 005A4E83 mov [esp+0x174], ecx
    CallAt(c, R32(0x922928u), 0x005A4E90);  // 005A4E8A call [0x00922928]
    c.esp = c.esp + 0xCu;  // 005A4E90 add esp, 0x0C
    if (c.eax != 0) {  // 005A4E95 jz 0x005A4EB6
        W32(c.eax, 0x7F48D4u);  // 005A4E97 mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A4E9D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5821B0u);  // 005A4EA3 mov dword ptr [eax+0x04], 0x5821B0
        c.edx = R32(c.esp + 0x168u);  // 005A4EAA mov edx, [esp+0x168]
        W32(c.eax + 0x8u, c.edx);  // 005A4EB1 mov [eax+0x08], edx
        goto loc_005A4EB8;  // 005A4EB4 jmp 0x005A4EB8
    }
    c.eax = 0u;  // 005A4EB6 xor eax, eax
loc_005A4EB8:
    Push(c, 0x0u);  // 005A4EB8 push 0x00
    Push(c, c.eax);  // 005A4EBA push eax
    c.eax = R32(c.esp + 0x170u);  // 005A4EBB mov eax, [esp+0x170]
    Push(c, c.eax);  // 005A4EC2 push eax
    Push(c, 0x0u);  // 005A4EC3 push 0x00
    Push(c, 0x0u);  // 005A4EC5 push 0x00
    Push(c, 0x0u);  // 005A4EC7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A4ECF);  // 005A4EC9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005A4ECF add esp, 0x18
    Push(c, 0x807A78u);  // 005A4ED2 push 0x807A78
    c.ecx = c.esp + 0xD0u;  // 005A4ED7 lea ecx, [esp+0xD0]
    CallAt(c, 0x0011EB50, 0x005A4EE3);  // 005A4EDE call 0x0011EB50
    Push(c, 0x0u);  // 005A4EE3 push 0x00
    Push(c, 0x0u);  // 005A4EE5 push 0x00
    Push(c, 0x0u);  // 005A4EE7 push 0x00
    c.ecx = c.esp + 0xD8u;  // 005A4EE9 lea ecx, [esp+0xD8]
    Push(c, 0xD786B4Cu);  // 005A4EF0 push 0xD786B4C
    Push(c, c.ecx);  // 005A4EF5 push ecx
    W32(c.esp + 0x56Cu, 0x33u);  // 005A4EF6 mov dword ptr [esp+0x56C], 0x33
    CallAt(c, R32(0x9221C4u), 0x005A4F07);  // 005A4F01 call [0x009221C4]
    c.edx = R32(0x921E54u);  // 005A4F07 mov edx, [0x00921E54]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 005A4F0D or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005A4F10 add esp, 0x14
    c.ecx = c.esp + 0xCCu;  // 005A4F13 lea ecx, [esp+0xCC]
    W32(c.edx + 0xA6Cu, c.eax);  // 005A4F1A mov [edx+0xA6C], eax
    W32(c.esp + 0x558u, c.ebx);  // 005A4F20 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A4F2C);  // 005A4F27 call 0x0011D640
    c.eax = R32(0x921E54u);  // 005A4F2C mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA6Cu);  // 005A4F31 mov eax, [eax+0xA6C]
    Push(c, 0x14C2CC04u);  // 005A4F37 push 0x14C2CC04
    Push(c, c.eax);  // 005A4F3C push eax
    CallAt(c, R32(0x9225C0u), 0x005A4F43);  // 005A4F3D call [0x009225C0]
    c.esp = c.esp + 0x8u;  // 005A4F43 add esp, 0x08
    Push(c, 0x83B134u);  // 005A4F46 push 0x83B134
    c.ecx = c.esp + 0x1ACu;  // 005A4F4B lea ecx, [esp+0x1AC]
    CallAt(c, 0x0011EB50, 0x005A4F57);  // 005A4F52 call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 005A4F57 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x1A8u;  // 005A4F5D lea edx, [esp+0x1A8]
    W32(c.esp + 0x558u, 0x34u);  // 005A4F64 mov dword ptr [esp+0x558], 0x34
    c.eax = R32(c.ecx + 0xA6Cu);  // 005A4F6F mov eax, [ecx+0xA6C]
    Push(c, c.edx);  // 005A4F75 push edx
    Push(c, c.eax);  // 005A4F76 push eax
    CallAt(c, R32(0x9225B4u), 0x005A4F7D);  // 005A4F77 call [0x009225B4]
    c.esp = c.esp + 0x8u;  // 005A4F7D add esp, 0x08
    c.ecx = c.esp + 0x1A8u;  // 005A4F80 lea ecx, [esp+0x1A8]
    W32(c.esp + 0x558u, c.ebx);  // 005A4F87 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A4F93);  // 005A4F8E call 0x0011D640
    c.eax = R32(0x921E54u);  // 005A4F93 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA6Cu);  // 005A4F98 mov eax, [eax+0xA6C]
    Push(c, c.eax);  // 005A4F9E push eax
    CallAt(c, R32(0x922568u), 0x005A4FA5);  // 005A4F9F call [0x00922568]
    c.esp = c.esp + 0x4u;  // 005A4FA5 add esp, 0x04
    Push(c, 0x807A70u);  // 005A4FA8 push 0x807A70
    c.ecx = c.esp + 0x2D0u;  // 005A4FAD lea ecx, [esp+0x2D0]
    CallAt(c, 0x0011EB50, 0x005A4FB9);  // 005A4FB4 call 0x0011EB50
    Push(c, 0x0u);  // 005A4FB9 push 0x00
    Push(c, 0x0u);  // 005A4FBB push 0x00
    Push(c, 0x0u);  // 005A4FBD push 0x00
    Push(c, 0xD786B4Cu);  // 005A4FBF push 0xD786B4C
    Push(c, c.eax);  // 005A4FC4 push eax
    W32(c.esp + 0x56Cu, 0x35u);  // 005A4FC5 mov dword ptr [esp+0x56C], 0x35
    CallAt(c, R32(0x9221C4u), 0x005A4FD6);  // 005A4FD0 call [0x009221C4]
    c.ecx = R32(0x921E54u);  // 005A4FD6 mov ecx, [0x00921E54]
    W32(c.ecx + 0xAA4u, c.eax);  // 005A4FDC mov [ecx+0xAA4], eax
    c.esp = c.esp + 0x14u;  // 005A4FE2 add esp, 0x14
    c.ecx = c.esp + 0x2CCu;  // 005A4FE5 lea ecx, [esp+0x2CC]
    W32(c.esp + 0x558u, c.ebx);  // 005A4FEC mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A4FF8);  // 005A4FF3 call 0x0011D640
    Push(c, 0x807A60u);  // 005A4FF8 push 0x807A60
    c.ecx = c.esp + 0xD8u;  // 005A4FFD lea ecx, [esp+0xD8]
    CallAt(c, 0x0011EB50, 0x005A5009);  // 005A5004 call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005A5009 mov esi, [0x00921E54]
    c.esi = c.esi + 0xDB4u;  // 005A500F add esi, 0xDB4
    W32(c.esp + 0x558u, 0x36u);  // 005A5015 mov dword ptr [esp+0x558], 0x36
    if (R32(c.esi + 0x8u) <= 0xCu) {  // 005A5024 jnbe 0x005A5031
        Push(c, 0x10u);  // 005A5026 push 0x10
        Push(c, 0xDu);  // 005A5028 push 0x0D
        c.ecx = c.esi;  // 005A502A mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A5031);  // 005A502C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A5031 mov eax, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A5033 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0xD4u;  // 005A503B lea edx, [esp+0xD4]
    Push(c, c.edx);  // 005A5042 push edx
    c.eax = c.eax + 0x30u;  // 005A5043 add eax, 0x30
    c.ecx = c.esp + 0x1F0u;  // 005A5046 lea ecx, [esp+0x1F0]
    W32(c.esp + 0x1F0u, c.xmm[0].u[0]);  // 005A504D movss [esp+0x1F0], xmm0
    W32(c.esp + 0x1F4u, c.xmm[0].u[0]);  // 005A5056 movss [esp+0x1F4], xmm0
    W32(c.esp + 0x1F8u, c.xmm[0].u[0]);  // 005A505F movss [esp+0x1F8], xmm0
    c.eax = R32(c.eax);  // 005A5068 mov eax, [eax]
    Push(c, c.ecx);  // 005A506A push ecx
    Push(c, c.eax);  // 005A506B push eax
    CallAt(c, R32(0x92261Cu), 0x005A5072);  // 005A506C call [0x0092261C]
    c.esp = c.esp + 0xCu;  // 005A5072 add esp, 0x0C
    c.ecx = c.esp + 0xD4u;  // 005A5075 lea ecx, [esp+0xD4]
    W32(c.esp + 0x558u, c.ebx);  // 005A507C mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A5088);  // 005A5083 call 0x0011D640
    c.esi = R32(c.esp + 0x1ECu);  // 005A5088 mov esi, [esp+0x1EC]
    c.edi = R32(c.esp + 0x1F0u);  // 005A508F mov edi, [esp+0x1F0]
    c.ebp = R32(c.esp + 0x1F4u);  // 005A5096 mov ebp, [esp+0x1F4]
    c.eax = R32(0x921E54u);  // 005A509D mov eax, [0x00921E54]
    c.esp = c.esp - 0xCu;  // 005A50A2 sub esp, 0x0C
    c.edx = c.esp;  // 005A50A5 mov edx, esp
    W32(c.edx, c.esi);  // 005A50A7 mov [edx], esi
    W32(c.edx + 0x4u, c.edi);  // 005A50A9 mov [edx+0x04], edi
    W32(c.edx + 0x8u, c.ebp);  // 005A50AC mov [edx+0x08], ebp
    c.ecx = R32(c.eax + 0xAA4u);  // 005A50AF mov ecx, [eax+0xAA4]
    Push(c, c.ecx);  // 005A50B5 push ecx
    CallAt(c, R32(0x922B24u), 0x005A50BC);  // 005A50B6 call [0x00922B24]
    c.xmm[0] = X86Xmm{};  // 005A50BC xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB60u));  // 005A50BF movss xmm1, dword ptr [0x0083EB60]
    W32(c.esp + 0x354u, c.xmm[0].u[0]);  // 005A50C7 movss [esp+0x354], xmm0
    c.eax = R32(c.esp + 0x354u);  // 005A50D0 mov eax, [esp+0x354]
    c.esp = c.esp + 0x4u;  // 005A50D7 add esp, 0x04
    W32(c.esp + 0x354u, c.xmm[1].u[0]);  // 005A50DA movss [esp+0x354], xmm1
    c.ecx = R32(c.esp + 0x354u);  // 005A50E3 mov ecx, [esp+0x354]
    c.edx = c.esp;  // 005A50EA mov edx, esp
    W32(c.edx, c.eax);  // 005A50EC mov [edx], eax
    W32(c.esp + 0x358u, c.xmm[0].u[0]);  // 005A50EE movss [esp+0x358], xmm0
    c.eax = R32(c.esp + 0x358u);  // 005A50F7 mov eax, [esp+0x358]
    W32(c.edx + 0x4u, c.ecx);  // 005A50FE mov [edx+0x04], ecx
    c.ecx = R32(0x921E54u);  // 005A5101 mov ecx, [0x00921E54]
    W32(c.edx + 0x8u, c.eax);  // 005A5107 mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0xAA4u);  // 005A510A mov edx, [ecx+0xAA4]
    Push(c, c.edx);  // 005A5110 push edx
    CallAt(c, R32(0x922BA4u), 0x005A5117);  // 005A5111 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 005A5117 add esp, 0x10
    Push(c, 0x807A58u);  // 005A511A push 0x807A58
    c.ecx = c.esp + 0x2D8u;  // 005A511F lea ecx, [esp+0x2D8]
    CallAt(c, 0x0011EB50, 0x005A512B);  // 005A5126 call 0x0011EB50
    Push(c, 0x0u);  // 005A512B push 0x00
    Push(c, 0x0u);  // 005A512D push 0x00
    Push(c, 0x0u);  // 005A512F push 0x00
    Push(c, 0xD786B4Cu);  // 005A5131 push 0xD786B4C
    Push(c, c.eax);  // 005A5136 push eax
    W32(c.esp + 0x56Cu, 0x37u);  // 005A5137 mov dword ptr [esp+0x56C], 0x37
    CallAt(c, R32(0x9221C4u), 0x005A5148);  // 005A5142 call [0x009221C4]
    c.ecx = R32(0x921E54u);  // 005A5148 mov ecx, [0x00921E54]
    W32(c.ecx + 0xBA4u, c.eax);  // 005A514E mov [ecx+0xBA4], eax
    c.esp = c.esp + 0x14u;  // 005A5154 add esp, 0x14
    c.ecx = c.esp + 0x2D4u;  // 005A5157 lea ecx, [esp+0x2D4]
    W32(c.esp + 0x558u, c.ebx);  // 005A515E mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A516A);  // 005A5165 call 0x0011D640
    c.eax = R32(0x921E54u);  // 005A516A mov eax, [0x00921E54]
    c.esp = c.esp - 0xCu;  // 005A516F sub esp, 0x0C
    c.edx = c.esp;  // 005A5172 mov edx, esp
    W32(c.edx, c.esi);  // 005A5174 mov [edx], esi
    W32(c.edx + 0x4u, c.edi);  // 005A5176 mov [edx+0x04], edi
    W32(c.edx + 0x8u, c.ebp);  // 005A5179 mov [edx+0x08], ebp
    c.ecx = R32(c.eax + 0xBA4u);  // 005A517C mov ecx, [eax+0xBA4]
    Push(c, c.ecx);  // 005A5182 push ecx
    CallAt(c, R32(0x922B24u), 0x005A5189);  // 005A5183 call [0x00922B24]
    c.xmm[0] = X86Xmm{};  // 005A5189 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB60u));  // 005A518C movss xmm1, dword ptr [0x0083EB60]
    c.esp = c.esp + 0x4u;  // 005A5194 add esp, 0x04
    W32(c.esp + 0x360u, c.xmm[0].u[0]);  // 005A5197 movss [esp+0x360], xmm0
    c.eax = R32(c.esp + 0x360u);  // 005A51A0 mov eax, [esp+0x360]
    W32(c.esp + 0x364u, c.xmm[1].u[0]);  // 005A51A7 movss [esp+0x364], xmm1
    W32(c.esp + 0x368u, c.xmm[0].u[0]);  // 005A51B0 movss [esp+0x368], xmm0
    c.edx = c.esp;  // 005A51B9 mov edx, esp
    c.ecx = R32(c.esp + 0x364u);  // 005A51BB mov ecx, [esp+0x364]
    W32(c.edx, c.eax);  // 005A51C2 mov [edx], eax
    c.eax = R32(c.esp + 0x368u);  // 005A51C4 mov eax, [esp+0x368]
    W32(c.edx + 0x4u, c.ecx);  // 005A51CB mov [edx+0x04], ecx
    c.ecx = R32(0x921E54u);  // 005A51CE mov ecx, [0x00921E54]
    W32(c.edx + 0x8u, c.eax);  // 005A51D4 mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0xBA4u);  // 005A51D7 mov edx, [ecx+0xBA4]
    Push(c, c.edx);  // 005A51DD push edx
    CallAt(c, R32(0x922BA4u), 0x005A51E4);  // 005A51DE call [0x00922BA4]
    c.eax = R32(0x921E54u);  // 005A51E4 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xBA4u);  // 005A51E9 mov eax, [eax+0xBA4]
    Push(c, 0x41C80000u);  // 005A51EF push 0x41C80000
    Push(c, c.eax);  // 005A51F4 push eax
    CallAt(c, R32(0x922668u), 0x005A51FB);  // 005A51F5 call [0x00922668]
    c.ecx = R32(0x921E54u);  // 005A51FB mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xBA4u);  // 005A5201 mov eax, [ecx+0xBA4]
    Push(c, c.eax);  // 005A5207 push eax
    CallAt(c, R32(0x9225A0u), 0x005A520E);  // 005A5208 call [0x009225A0]
    c.esp = c.esp + 0x1Cu;  // 005A520E add esp, 0x1C
    Push(c, 0x83B134u);  // 005A5211 push 0x83B134
    c.ecx = c.esp + 0x2E0u;  // 005A5216 lea ecx, [esp+0x2E0]
    CallAt(c, 0x0011EB50, 0x005A5222);  // 005A521D call 0x0011EB50
    c.edx = R32(0x921E54u);  // 005A5222 mov edx, [0x00921E54]
    W32(c.esp + 0x558u, 0x38u);  // 005A5228 mov dword ptr [esp+0x558], 0x38
    c.ecx = R32(c.edx + 0xBA4u);  // 005A5233 mov ecx, [edx+0xBA4]
    Push(c, c.eax);  // 005A5239 push eax
    Push(c, c.ecx);  // 005A523A push ecx
    CallAt(c, R32(0x9225B4u), 0x005A5241);  // 005A523B call [0x009225B4]
    c.esp = c.esp + 0x8u;  // 005A5241 add esp, 0x08
    c.ecx = c.esp + 0x2DCu;  // 005A5244 lea ecx, [esp+0x2DC]
    W32(c.esp + 0x558u, c.ebx);  // 005A524B mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A5257);  // 005A5252 call 0x0011D640
    c.eax = R32(0x921E54u);  // 005A5257 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xBA4u);  // 005A525C mov eax, [eax+0xBA4]
    Push(c, c.eax);  // 005A5262 push eax
    CallAt(c, R32(0x922568u), 0x005A5269);  // 005A5263 call [0x00922568]
    c.eax = R32(0x921E54u);  // 005A5269 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 005A526E mov ecx, [eax+0xA20]
    c.eax = R32(c.eax + 0xAA4u);  // 005A5274 mov eax, [eax+0xAA4]
    Push(c, c.ecx);  // 005A527A push ecx
    Push(c, c.eax);  // 005A527B push eax
    CallAt(c, R32(0x9224FCu), 0x005A5282);  // 005A527C call [0x009224FC]
    c.eax = R32(0x921E54u);  // 005A5282 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 005A5287 mov ecx, [eax+0xA20]
    c.eax = R32(c.eax + 0xBA4u);  // 005A528D mov eax, [eax+0xBA4]
    Push(c, c.ecx);  // 005A5293 push ecx
    Push(c, c.eax);  // 005A5294 push eax
    CallAt(c, R32(0x9224FCu), 0x005A529B);  // 005A5295 call [0x009224FC]
    c.esp = c.esp + 0x14u;  // 005A529B add esp, 0x14
    Push(c, 0x807A4Cu);  // 005A529E push 0x807A4C
    c.ecx = c.esp + 0x2E8u;  // 005A52A3 lea ecx, [esp+0x2E8]
    CallAt(c, 0x0011EB50, 0x005A52AF);  // 005A52AA call 0x0011EB50
    Push(c, 0x0u);  // 005A52AF push 0x00
    Push(c, 0x0u);  // 005A52B1 push 0x00
    Push(c, 0x0u);  // 005A52B3 push 0x00
    Push(c, 0xD786B4Cu);  // 005A52B5 push 0xD786B4C
    Push(c, c.eax);  // 005A52BA push eax
    W32(c.esp + 0x56Cu, 0x39u);  // 005A52BB mov dword ptr [esp+0x56C], 0x39
    CallAt(c, R32(0x9221C4u), 0x005A52CC);  // 005A52C6 call [0x009221C4]
    c.ecx = R32(0x921E54u);  // 005A52CC mov ecx, [0x00921E54]
    W32(c.ecx + 0x8ACu, c.eax);  // 005A52D2 mov [ecx+0x8AC], eax
    c.esp = c.esp + 0x14u;  // 005A52D8 add esp, 0x14
    c.ecx = c.esp + 0x2E4u;  // 005A52DB lea ecx, [esp+0x2E4]
    W32(c.esp + 0x558u, c.ebx);  // 005A52E2 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A52EE);  // 005A52E9 call 0x0011D640
    Push(c, 0x807A38u);  // 005A52EE push 0x807A38
    c.ecx = c.esp + 0x174u;  // 005A52F3 lea ecx, [esp+0x174]
    CallAt(c, 0x0011EB50, 0x005A52FF);  // 005A52FA call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005A52FF mov esi, [0x00921E54]
    c.esi = c.esi + 0xDB4u;  // 005A5305 add esi, 0xDB4
    W32(c.esp + 0x558u, 0x3Au);  // 005A530B mov dword ptr [esp+0x558], 0x3A
    if (R32(c.esi + 0x8u) <= 0xCu) {  // 005A531A jnbe 0x005A5327
        Push(c, 0x10u);  // 005A531C push 0x10
        Push(c, 0xDu);  // 005A531E push 0x0D
        c.ecx = c.esi;  // 005A5320 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A5327);  // 005A5322 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A5327 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A5329 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x170u;  // 005A5331 lea edx, [esp+0x170]
    Push(c, c.edx);  // 005A5338 push edx
    c.eax = c.esp + 0x2B0u;  // 005A5339 lea eax, [esp+0x2B0]
    c.esi = c.esi + 0x30u;  // 005A5340 add esi, 0x30
    W32(c.esp + 0x2B0u, c.xmm[0].u[0]);  // 005A5343 movss [esp+0x2B0], xmm0
    W32(c.esp + 0x2B4u, c.xmm[0].u[0]);  // 005A534C movss [esp+0x2B4], xmm0
    W32(c.esp + 0x2B8u, c.xmm[0].u[0]);  // 005A5355 movss [esp+0x2B8], xmm0
    c.esi = R32(c.esi);  // 005A535E mov esi, [esi]
    Push(c, c.eax);  // 005A5360 push eax
    Push(c, c.esi);  // 005A5361 push esi
    CallAt(c, R32(0x92261Cu), 0x005A5368);  // 005A5362 call [0x0092261C]
    c.esp = c.esp + 0xCu;  // 005A5368 add esp, 0x0C
    c.ecx = c.esp + 0x170u;  // 005A536B lea ecx, [esp+0x170]
    W32(c.esp + 0x558u, c.ebx);  // 005A5372 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A537E);  // 005A5379 call 0x0011D640
    c.edx = R32(c.esp + 0x2ACu);  // 005A537E mov edx, [esp+0x2AC]
    c.eax = R32(c.esp + 0x2B0u);  // 005A5385 mov eax, [esp+0x2B0]
    c.esp = c.esp - 0xCu;  // 005A538C sub esp, 0x0C
    c.ecx = c.esp;  // 005A538F mov ecx, esp
    W32(c.ecx, c.edx);  // 005A5391 mov [ecx], edx
    c.edx = R32(c.esp + 0x2C0u);  // 005A5393 mov edx, [esp+0x2C0]
    W32(c.ecx + 0x4u, c.eax);  // 005A539A mov [ecx+0x04], eax
    c.eax = R32(0x921E54u);  // 005A539D mov eax, [0x00921E54]
    W32(c.ecx + 0x8u, c.edx);  // 005A53A2 mov [ecx+0x08], edx
    c.ecx = R32(c.eax + 0x8ACu);  // 005A53A5 mov ecx, [eax+0x8AC]
    Push(c, c.ecx);  // 005A53AB push ecx
    CallAt(c, R32(0x922B24u), 0x005A53B2);  // 005A53AC call [0x00922B24]
    c.edx = R32(0x921E54u);  // 005A53B2 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0x8ACu);  // 005A53B8 mov eax, [edx+0x8AC]
    Push(c, 0x78DA62F2u);  // 005A53BE push 0x78DA62F2
    Push(c, c.eax);  // 005A53C3 push eax
    CallAt(c, R32(0x922584u), 0x005A53CA);  // 005A53C4 call [0x00922584]
    c.eax = R32(0x921E54u);  // 005A53CA mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 005A53CF mov ecx, [eax+0xA20]
    c.eax = R32(c.eax + 0x8ACu);  // 005A53D5 mov eax, [eax+0x8AC]
    Push(c, c.ecx);  // 005A53DB push ecx
    Push(c, c.eax);  // 005A53DC push eax
    CallAt(c, R32(0x9224FCu), 0x005A53E3);  // 005A53DD call [0x009224FC]
    c.eax = R32(0x921E54u);  // 005A53E3 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0x8ACu);  // 005A53E8 mov eax, [eax+0x8AC]
    Push(c, c.eax);  // 005A53EE push eax
    CallAt(c, R32(0x9225A0u), 0x005A53F5);  // 005A53EF call [0x009225A0]
    c.esp = c.esp + 0x24u;  // 005A53F5 add esp, 0x24
    Push(c, 0x83B134u);  // 005A53F8 push 0x83B134
    c.ecx = c.esp + 0x2F0u;  // 005A53FD lea ecx, [esp+0x2F0]
    CallAt(c, 0x0011EB50, 0x005A5409);  // 005A5404 call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 005A5409 mov ecx, [0x00921E54]
    W32(c.esp + 0x558u, 0x3Bu);  // 005A540F mov dword ptr [esp+0x558], 0x3B
    c.ecx = R32(c.ecx + 0x8ACu);  // 005A541A mov ecx, [ecx+0x8AC]
    Push(c, c.eax);  // 005A5420 push eax
    Push(c, c.ecx);  // 005A5421 push ecx
    CallAt(c, R32(0x9225B4u), 0x005A5428);  // 005A5422 call [0x009225B4]
    c.esp = c.esp + 0x8u;  // 005A5428 add esp, 0x08
    c.ecx = c.esp + 0x2ECu;  // 005A542B lea ecx, [esp+0x2EC]
    W32(c.esp + 0x558u, c.ebx);  // 005A5432 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A543E);  // 005A5439 call 0x0011D640
    c.eax = R32(0x921E54u);  // 005A543E mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005A5445 jz 0x005A544C
        c.eax = c.eax + 0x4u;  // 005A5447 add eax, 0x04
        goto loc_005A544E;  // 005A544A jmp 0x005A544E
    }
    c.eax = 0u;  // 005A544C xor eax, eax
loc_005A544E:
    c.edx = R32(c.eax);  // 005A544E mov edx, [eax]
    Push(c, 0xCu);  // 005A5450 push 0x0C
    W32(c.esp + 0xE0u, c.edx);  // 005A5452 mov [esp+0xE0], edx
    CallAt(c, R32(0x922928u), 0x005A545F);  // 005A5459 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A545F add esp, 0x04
    if (c.eax != 0) {  // 005A5464 jz 0x005A5485
        W32(c.eax, 0x7F48D4u);  // 005A5466 mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A546C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x574160u);  // 005A5472 mov dword ptr [eax+0x04], 0x574160
        c.ecx = R32(c.esp + 0xDCu);  // 005A5479 mov ecx, [esp+0xDC]
        W32(c.eax + 0x8u, c.ecx);  // 005A5480 mov [eax+0x08], ecx
        goto loc_005A5487;  // 005A5483 jmp 0x005A5487
    }
    c.eax = 0u;  // 005A5485 xor eax, eax
loc_005A5487:
    c.edx = R32(c.esp + 0xDCu);  // 005A5487 mov edx, [esp+0xDC]
    Push(c, 0x0u);  // 005A548E push 0x00
    Push(c, c.eax);  // 005A5490 push eax
    Push(c, c.edx);  // 005A5491 push edx
    Push(c, 0x0u);  // 005A5492 push 0x00
    Push(c, 0x0u);  // 005A5494 push 0x00
    Push(c, 0x0u);  // 005A5496 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A549E);  // 005A5498 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005A549E mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0x8ACu);  // 005A54A3 mov eax, [eax+0x8AC]
    Push(c, c.eax);  // 005A54A9 push eax
    W32(c.esp + 0x4C4u, c.eax);  // 005A54AA mov [esp+0x4C4], eax
    CallAt(c, 0x0011DB20, 0x005A54B6);  // 005A54B1 call 0x0011DB20
    c.esi = c.eax;  // 005A54B6 mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 005A54B8 add esp, 0x1C
    if (c.esi == 0) {  // 005A54BD jnz 0x005A54C4
        c.esi = 0x922E94u;  // 005A54BF mov esi, 0x922E94
    }
    Push(c, 0x4D751CE9u);  // 005A54C4 push 0x4D751CE9
    c.ecx = c.esi;  // 005A54C9 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005A54D0);  // 005A54CB call 0x0011DB70
    if (c.eax == 0) {  // 005A54D2 jnz 0x005A54ED
        c.eax = R32(0x922EC0u);  // 005A54D4 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005A54D9 push eax
        Push(c, 0x4D751CE9u);  // 005A54DA push 0x4D751CE9
        c.ecx = c.esi;  // 005A54DF mov ecx, esi
        W32(c.esp + 0x4F0u, c.eax);  // 005A54E1 mov [esp+0x4F0], eax
        CallAt(c, 0x0011EA10, 0x005A54ED);  // 005A54E8 call 0x0011EA10
    }
    W32(c.eax, 0x1u);  // 005A54ED mov dword ptr [eax], 0x01
    c.ecx = R32(0x921E54u);  // 005A54F3 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0x8ACu);  // 005A54F9 mov edx, [ecx+0x8AC]
    Push(c, 0xCu);  // 005A54FF push 0x0C
    W32(c.esp + 0x194u, c.edx);  // 005A5501 mov [esp+0x194], edx
    CallAt(c, R32(0x922928u), 0x005A550E);  // 005A5508 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A550E add esp, 0x04
    if (c.eax != 0) {  // 005A5513 jz 0x005A5534
        W32(c.eax, 0x7F48D4u);  // 005A5515 mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A551B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x58EBE0u);  // 005A5521 mov dword ptr [eax+0x04], 0x58EBE0
        c.ecx = R32(c.esp + 0x190u);  // 005A5528 mov ecx, [esp+0x190]
        W32(c.eax + 0x8u, c.ecx);  // 005A552F mov [eax+0x08], ecx
        goto loc_005A5536;  // 005A5532 jmp 0x005A5536
    }
    c.eax = 0u;  // 005A5534 xor eax, eax
loc_005A5536:
    c.edx = R32(c.esp + 0x190u);  // 005A5536 mov edx, [esp+0x190]
    Push(c, 0x0u);  // 005A553D push 0x00
    Push(c, c.eax);  // 005A553F push eax
    Push(c, c.edx);  // 005A5540 push edx
    Push(c, 0x0u);  // 005A5541 push 0x00
    Push(c, 0x0u);  // 005A5543 push 0x00
    Push(c, 0x0u);  // 005A5545 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A554D);  // 005A5547 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005A554D add esp, 0x18
    Push(c, 0x807A30u);  // 005A5550 push 0x807A30
    c.ecx = c.esp + 0xE8u;  // 005A5555 lea ecx, [esp+0xE8]
    CallAt(c, 0x0011EB50, 0x005A5561);  // 005A555C call 0x0011EB50
    Push(c, 0x0u);  // 005A5561 push 0x00
    Push(c, 0x0u);  // 005A5563 push 0x00
    Push(c, 0x0u);  // 005A5565 push 0x00
    c.eax = c.esp + 0xF0u;  // 005A5567 lea eax, [esp+0xF0]
    Push(c, 0xD786B4Cu);  // 005A556E push 0xD786B4C
    Push(c, c.eax);  // 005A5573 push eax
    W32(c.esp + 0x56Cu, 0x3Cu);  // 005A5574 mov dword ptr [esp+0x56C], 0x3C
    CallAt(c, R32(0x9221C4u), 0x005A5585);  // 005A557F call [0x009221C4]
    c.ecx = R32(0x921E54u);  // 005A5585 mov ecx, [0x00921E54]
    W32(c.ecx + 0xA64u, c.eax);  // 005A558B mov [ecx+0xA64], eax
    c.esp = c.esp + 0x14u;  // 005A5591 add esp, 0x14
    c.ecx = c.esp + 0xE4u;  // 005A5594 lea ecx, [esp+0xE4]
    W32(c.esp + 0x558u, c.ebx);  // 005A559B mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A55A7);  // 005A55A2 call 0x0011D640
    c.edx = R32(0x921E54u);  // 005A55A7 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xA64u);  // 005A55AD mov eax, [edx+0xA64]
    Push(c, 0x69E7CC00u);  // 005A55B3 push 0x69E7CC00
    Push(c, c.eax);  // 005A55B8 push eax
    CallAt(c, R32(0x9225C0u), 0x005A55BF);  // 005A55B9 call [0x009225C0]
    c.esp = c.esp + 0x8u;  // 005A55BF add esp, 0x08
    Push(c, 0x807A28u);  // 005A55C2 push 0x807A28
    c.ecx = c.esp + 0x2F8u;  // 005A55C7 lea ecx, [esp+0x2F8]
    CallAt(c, 0x0011EB50, 0x005A55D3);  // 005A55CE call 0x0011EB50
    Push(c, 0x0u);  // 005A55D3 push 0x00
    Push(c, 0x0u);  // 005A55D5 push 0x00
    Push(c, 0x0u);  // 005A55D7 push 0x00
    Push(c, 0xD786B4Cu);  // 005A55D9 push 0xD786B4C
    Push(c, c.eax);  // 005A55DE push eax
    W32(c.esp + 0x56Cu, 0x3Du);  // 005A55DF mov dword ptr [esp+0x56C], 0x3D
    CallAt(c, R32(0x9221C4u), 0x005A55F0);  // 005A55EA call [0x009221C4]
    c.ecx = R32(0x921E54u);  // 005A55F0 mov ecx, [0x00921E54]
    W32(c.ecx + 0xA7Cu, c.eax);  // 005A55F6 mov [ecx+0xA7C], eax
    c.esp = c.esp + 0x14u;  // 005A55FC add esp, 0x14
    c.ecx = c.esp + 0x2F4u;  // 005A55FF lea ecx, [esp+0x2F4]
    W32(c.esp + 0x558u, c.ebx);  // 005A5606 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A5612);  // 005A560D call 0x0011D640
    Push(c, 0x807A18u);  // 005A5612 push 0x807A18
    c.ecx = c.esp + 0x17Cu;  // 005A5617 lea ecx, [esp+0x17C]
    CallAt(c, 0x0011EB50, 0x005A5623);  // 005A561E call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005A5623 mov esi, [0x00921E54]
    c.esi = c.esi + 0xDB4u;  // 005A5629 add esi, 0xDB4
    W32(c.esp + 0x558u, 0x3Eu);  // 005A562F mov dword ptr [esp+0x558], 0x3E
    if (R32(c.esi + 0x8u) <= 0xCu) {  // 005A563E jnbe 0x005A564B
        Push(c, 0x10u);  // 005A5640 push 0x10
        Push(c, 0xDu);  // 005A5642 push 0x0D
        c.ecx = c.esi;  // 005A5644 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A564B);  // 005A5646 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A564B mov eax, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A564D movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x178u;  // 005A5655 lea edx, [esp+0x178]
    Push(c, c.edx);  // 005A565C push edx
    c.eax = c.eax + 0x30u;  // 005A565D add eax, 0x30
    c.ecx = c.esp + 0x208u;  // 005A5660 lea ecx, [esp+0x208]
    W32(c.esp + 0x208u, c.xmm[0].u[0]);  // 005A5667 movss [esp+0x208], xmm0
    W32(c.esp + 0x20Cu, c.xmm[0].u[0]);  // 005A5670 movss [esp+0x20C], xmm0
    W32(c.esp + 0x210u, c.xmm[0].u[0]);  // 005A5679 movss [esp+0x210], xmm0
    c.eax = R32(c.eax);  // 005A5682 mov eax, [eax]
    Push(c, c.ecx);  // 005A5684 push ecx
    Push(c, c.eax);  // 005A5685 push eax
    CallAt(c, R32(0x92261Cu), 0x005A568C);  // 005A5686 call [0x0092261C]
    c.esp = c.esp + 0xCu;  // 005A568C add esp, 0x0C
    c.ecx = c.esp + 0x178u;  // 005A568F lea ecx, [esp+0x178]
    W32(c.esp + 0x558u, c.ebx);  // 005A5696 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A56A2);  // 005A569D call 0x0011D640
    c.esi = R32(c.esp + 0x204u);  // 005A56A2 mov esi, [esp+0x204]
    c.edi = R32(c.esp + 0x208u);  // 005A56A9 mov edi, [esp+0x208]
    c.ebp = R32(c.esp + 0x20Cu);  // 005A56B0 mov ebp, [esp+0x20C]
    c.eax = R32(0x921E54u);  // 005A56B7 mov eax, [0x00921E54]
    c.esp = c.esp - 0xCu;  // 005A56BC sub esp, 0x0C
    c.edx = c.esp;  // 005A56BF mov edx, esp
    W32(c.edx, c.esi);  // 005A56C1 mov [edx], esi
    W32(c.edx + 0x4u, c.edi);  // 005A56C3 mov [edx+0x04], edi
    W32(c.edx + 0x8u, c.ebp);  // 005A56C6 mov [edx+0x08], ebp
    c.ecx = R32(c.eax + 0xA7Cu);  // 005A56C9 mov ecx, [eax+0xA7C]
    Push(c, c.ecx);  // 005A56CF push ecx
    CallAt(c, R32(0x922B24u), 0x005A56D6);  // 005A56D0 call [0x00922B24]
    c.xmm[0] = X86Xmm{};  // 005A56D6 xorps xmm0, xmm0
    W32(c.esp + 0x374u, c.xmm[0].u[0]);  // 005A56D9 movss [esp+0x374], xmm0
    c.eax = R32(c.esp + 0x374u);  // 005A56E2 mov eax, [esp+0x374]
    c.esp = c.esp + 0x4u;  // 005A56E9 add esp, 0x04
    W32(c.esp + 0x374u, c.xmm[0].u[0]);  // 005A56EC movss [esp+0x374], xmm0
    c.ecx = R32(c.esp + 0x374u);  // 005A56F5 mov ecx, [esp+0x374]
    c.edx = c.esp;  // 005A56FC mov edx, esp
    W32(c.edx, c.eax);  // 005A56FE mov [edx], eax
    W32(c.esp + 0x378u, c.xmm[0].u[0]);  // 005A5700 movss [esp+0x378], xmm0
    c.eax = R32(c.esp + 0x378u);  // 005A5709 mov eax, [esp+0x378]
    W32(c.edx + 0x4u, c.ecx);  // 005A5710 mov [edx+0x04], ecx
    c.ecx = R32(0x921E54u);  // 005A5713 mov ecx, [0x00921E54]
    W32(c.edx + 0x8u, c.eax);  // 005A5719 mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0xA7Cu);  // 005A571C mov edx, [ecx+0xA7C]
    Push(c, c.edx);  // 005A5722 push edx
    CallAt(c, R32(0x922BA4u), 0x005A5729);  // 005A5723 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 005A5729 add esp, 0x10
    Push(c, 0x807A10u);  // 005A572C push 0x807A10
    c.ecx = c.esp + 0x300u;  // 005A5731 lea ecx, [esp+0x300]
    CallAt(c, 0x0011EB50, 0x005A573D);  // 005A5738 call 0x0011EB50
    Push(c, 0x0u);  // 005A573D push 0x00
    Push(c, 0x0u);  // 005A573F push 0x00
    Push(c, 0x0u);  // 005A5741 push 0x00
    Push(c, 0xD786B4Cu);  // 005A5743 push 0xD786B4C
    Push(c, c.eax);  // 005A5748 push eax
    W32(c.esp + 0x56Cu, 0x3Fu);  // 005A5749 mov dword ptr [esp+0x56C], 0x3F
    CallAt(c, R32(0x9221C4u), 0x005A575A);  // 005A5754 call [0x009221C4]
    c.ecx = R32(0x921E54u);  // 005A575A mov ecx, [0x00921E54]
    W32(c.ecx + 0xD7Cu, c.eax);  // 005A5760 mov [ecx+0xD7C], eax
    c.esp = c.esp + 0x14u;  // 005A5766 add esp, 0x14
    c.ecx = c.esp + 0x2FCu;  // 005A5769 lea ecx, [esp+0x2FC]
    W32(c.esp + 0x558u, c.ebx);  // 005A5770 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A577C);  // 005A5777 call 0x0011D640
    c.eax = R32(0x921E54u);  // 005A577C mov eax, [0x00921E54]
    c.esp = c.esp - 0xCu;  // 005A5781 sub esp, 0x0C
    c.edx = c.esp;  // 005A5784 mov edx, esp
    W32(c.edx, c.esi);  // 005A5786 mov [edx], esi
    W32(c.edx + 0x4u, c.edi);  // 005A5788 mov [edx+0x04], edi
    W32(c.edx + 0x8u, c.ebp);  // 005A578B mov [edx+0x08], ebp
    c.ecx = R32(c.eax + 0xD7Cu);  // 005A578E mov ecx, [eax+0xD7C]
    Push(c, c.ecx);  // 005A5794 push ecx
    CallAt(c, R32(0x922B24u), 0x005A579B);  // 005A5795 call [0x00922B24]
    c.xmm[0] = X86Xmm{};  // 005A579B xorps xmm0, xmm0
    c.esp = c.esp + 0x4u;  // 005A579E add esp, 0x04
    W32(c.esp + 0x380u, c.xmm[0].u[0]);  // 005A57A1 movss [esp+0x380], xmm0
    c.eax = R32(c.esp + 0x380u);  // 005A57AA mov eax, [esp+0x380]
    c.edx = c.esp;  // 005A57B1 mov edx, esp
    W32(c.esp + 0x384u, c.xmm[0].u[0]);  // 005A57B3 movss [esp+0x384], xmm0
    c.ecx = R32(c.esp + 0x384u);  // 005A57BC mov ecx, [esp+0x384]
    W32(c.esp + 0x388u, c.xmm[0].u[0]);  // 005A57C3 movss [esp+0x388], xmm0
    W32(c.edx, c.eax);  // 005A57CC mov [edx], eax
    c.eax = R32(c.esp + 0x388u);  // 005A57CE mov eax, [esp+0x388]
    W32(c.edx + 0x4u, c.ecx);  // 005A57D5 mov [edx+0x04], ecx
    c.ecx = R32(0x921E54u);  // 005A57D8 mov ecx, [0x00921E54]
    W32(c.edx + 0x8u, c.eax);  // 005A57DE mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0xD7Cu);  // 005A57E1 mov edx, [ecx+0xD7C]
    Push(c, c.edx);  // 005A57E7 push edx
    CallAt(c, R32(0x922BA4u), 0x005A57EE);  // 005A57E8 call [0x00922BA4]
    c.eax = R32(0x921E54u);  // 005A57EE mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xD7Cu);  // 005A57F3 mov eax, [eax+0xD7C]
    Push(c, c.eax);  // 005A57F9 push eax
    CallAt(c, R32(0x9225A0u), 0x005A5800);  // 005A57FA call [0x009225A0]
    c.esp = c.esp + 0x14u;  // 005A5800 add esp, 0x14
    Push(c, 0x83B134u);  // 005A5803 push 0x83B134
    c.ecx = c.esp + 0x308u;  // 005A5808 lea ecx, [esp+0x308]
    CallAt(c, 0x0011EB50, 0x005A5814);  // 005A580F call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 005A5814 mov ecx, [0x00921E54]
    W32(c.esp + 0x558u, 0x40u);  // 005A581A mov dword ptr [esp+0x558], 0x40
    c.ecx = R32(c.ecx + 0xD7Cu);  // 005A5825 mov ecx, [ecx+0xD7C]
    Push(c, c.eax);  // 005A582B push eax
    Push(c, c.ecx);  // 005A582C push ecx
    CallAt(c, R32(0x9225B4u), 0x005A5833);  // 005A582D call [0x009225B4]
    c.esp = c.esp + 0x8u;  // 005A5833 add esp, 0x08
    c.ecx = c.esp + 0x304u;  // 005A5836 lea ecx, [esp+0x304]
    W32(c.esp + 0x558u, c.ebx);  // 005A583D mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A5849);  // 005A5844 call 0x0011D640
    c.edx = R32(0x921E54u);  // 005A5849 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xD7Cu);  // 005A584F mov eax, [edx+0xD7C]
    Push(c, c.eax);  // 005A5855 push eax
    CallAt(c, R32(0x922568u), 0x005A585C);  // 005A5856 call [0x00922568]
    c.eax = R32(0x921E54u);  // 005A585C mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xD7Cu);  // 005A5861 mov eax, [eax+0xD7C]
    Push(c, 0x42DC0000u);  // 005A5867 push 0x42DC0000
    Push(c, c.eax);  // 005A586C push eax
    CallAt(c, R32(0x922660u), 0x005A5873);  // 005A586D call [0x00922660]
    c.ecx = R32(0x921E54u);  // 005A5873 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xD7Cu);  // 005A5879 mov eax, [ecx+0xD7C]
    Push(c, 0x42DC0000u);  // 005A587F push 0x42DC0000
    Push(c, c.eax);  // 005A5884 push eax
    CallAt(c, R32(0x92265Cu), 0x005A588B);  // 005A5885 call [0x0092265C]
    c.edx = R32(0x921E54u);  // 005A588B mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xD7Cu);  // 005A5891 mov eax, [edx+0xD7C]
    Push(c, 0x42340000u);  // 005A5897 push 0x42340000
    Push(c, c.eax);  // 005A589C push eax
    CallAt(c, R32(0x922664u), 0x005A58A3);  // 005A589D call [0x00922664]
    c.eax = R32(0x921E54u);  // 005A58A3 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xD7Cu);  // 005A58A8 mov eax, [eax+0xD7C]
    Push(c, 0x41C80000u);  // 005A58AE push 0x41C80000
    Push(c, c.eax);  // 005A58B3 push eax
    CallAt(c, R32(0x922668u), 0x005A58BA);  // 005A58B4 call [0x00922668]
    c.eax = R32(0x921E54u);  // 005A58BA mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 005A58BF mov ecx, [eax+0xA20]
    c.eax = R32(c.eax + 0xA7Cu);  // 005A58C5 mov eax, [eax+0xA7C]
    Push(c, c.ecx);  // 005A58CB push ecx
    Push(c, c.eax);  // 005A58CC push eax
    CallAt(c, R32(0x9224FCu), 0x005A58D3);  // 005A58CD call [0x009224FC]
    c.eax = R32(0x921E54u);  // 005A58D3 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 005A58D8 mov ecx, [eax+0xA20]
    c.eax = R32(c.eax + 0xD7Cu);  // 005A58DE mov eax, [eax+0xD7C]
    Push(c, c.ecx);  // 005A58E4 push ecx
    Push(c, c.eax);  // 005A58E5 push eax
    CallAt(c, R32(0x9224FCu), 0x005A58EC);  // 005A58E6 call [0x009224FC]
    c.esp = c.esp + 0x34u;  // 005A58EC add esp, 0x34
    Push(c, 0x807A08u);  // 005A58EF push 0x807A08
    c.ecx = c.esp + 0x310u;  // 005A58F4 lea ecx, [esp+0x310]
    CallAt(c, 0x0011EB50, 0x005A5900);  // 005A58FB call 0x0011EB50
    Push(c, 0x0u);  // 005A5900 push 0x00
    Push(c, 0x0u);  // 005A5902 push 0x00
    Push(c, 0x0u);  // 005A5904 push 0x00
    Push(c, 0xD786B4Cu);  // 005A5906 push 0xD786B4C
    Push(c, c.eax);  // 005A590B push eax
    W32(c.esp + 0x56Cu, 0x41u);  // 005A590C mov dword ptr [esp+0x56C], 0x41
    CallAt(c, R32(0x9221C4u), 0x005A591D);  // 005A5917 call [0x009221C4]
    c.ecx = R32(0x921E54u);  // 005A591D mov ecx, [0x00921E54]
    W32(c.ecx + 0xCD8u, c.eax);  // 005A5923 mov [ecx+0xCD8], eax
    c.esp = c.esp + 0x14u;  // 005A5929 add esp, 0x14
    c.ecx = c.esp + 0x30Cu;  // 005A592C lea ecx, [esp+0x30C]
    W32(c.esp + 0x558u, c.ebx);  // 005A5933 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A593F);  // 005A593A call 0x0011D640
    c.edx = R32(0x921E54u);  // 005A593F mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xCD8u);  // 005A5945 mov eax, [edx+0xCD8]
    Push(c, 0x7EC2CC05u);  // 005A594B push 0x7EC2CC05
    Push(c, c.eax);  // 005A5950 push eax
    CallAt(c, R32(0x9225C0u), 0x005A5957);  // 005A5951 call [0x009225C0]
    c.eax = R32(0x921E54u);  // 005A5957 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xCD8u);  // 005A595C mov eax, [eax+0xCD8]
    Push(c, c.eax);  // 005A5962 push eax
    CallAt(c, R32(0x922568u), 0x005A5969);  // 005A5963 call [0x00922568]
    c.esp = c.esp + 0xCu;  // 005A5969 add esp, 0x0C
    Push(c, 0x83B134u);  // 005A596C push 0x83B134
    c.ecx = c.esp + 0xF0u;  // 005A5971 lea ecx, [esp+0xF0]
    CallAt(c, 0x0011EB50, 0x005A597D);  // 005A5978 call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 005A597D mov ecx, [0x00921E54]
    c.edx = c.esp + 0xECu;  // 005A5983 lea edx, [esp+0xEC]
    W32(c.esp + 0x558u, 0x42u);  // 005A598A mov dword ptr [esp+0x558], 0x42
    c.eax = R32(c.ecx + 0xCD8u);  // 005A5995 mov eax, [ecx+0xCD8]
    Push(c, c.edx);  // 005A599B push edx
    Push(c, c.eax);  // 005A599C push eax
    CallAt(c, R32(0x9225B4u), 0x005A59A3);  // 005A599D call [0x009225B4]
    c.esp = c.esp + 0x8u;  // 005A59A3 add esp, 0x08
    c.ecx = c.esp + 0xECu;  // 005A59A6 lea ecx, [esp+0xEC]
    W32(c.esp + 0x558u, c.ebx);  // 005A59AD mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A59B9);  // 005A59B4 call 0x0011D640
    Push(c, 0x8079FCu);  // 005A59B9 push 0x8079FC
    c.ecx = c.esp + 0x1A4u;  // 005A59BE lea ecx, [esp+0x1A4]
    CallAt(c, 0x0011EB50, 0x005A59CA);  // 005A59C5 call 0x0011EB50
    Push(c, 0x0u);  // 005A59CA push 0x00
    Push(c, 0x0u);  // 005A59CC push 0x00
    Push(c, 0x0u);  // 005A59CE push 0x00
    c.eax = c.esp + 0x1ACu;  // 005A59D0 lea eax, [esp+0x1AC]
    Push(c, 0xD786B4Cu);  // 005A59D7 push 0xD786B4C
    Push(c, c.eax);  // 005A59DC push eax
    W32(c.esp + 0x56Cu, 0x43u);  // 005A59DD mov dword ptr [esp+0x56C], 0x43
    CallAt(c, R32(0x9221C4u), 0x005A59EE);  // 005A59E8 call [0x009221C4]
    c.ecx = R32(0x921E54u);  // 005A59EE mov ecx, [0x00921E54]
    W32(c.ecx + 0xCD4u, c.eax);  // 005A59F4 mov [ecx+0xCD4], eax
    c.esp = c.esp + 0x14u;  // 005A59FA add esp, 0x14
    c.ecx = c.esp + 0x1A0u;  // 005A59FD lea ecx, [esp+0x1A0]
    W32(c.esp + 0x558u, c.ebx);  // 005A5A04 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A5A10);  // 005A5A0B call 0x0011D640
    Push(c, 0x8079ECu);  // 005A5A10 push 0x8079EC
    c.ecx = c.esp + 0x3ECu;  // 005A5A15 lea ecx, [esp+0x3EC]
    CallAt(c, 0x0011EB50, 0x005A5A21);  // 005A5A1C call 0x0011EB50
    c.edi = c.eax;  // 005A5A21 mov edi, eax
    c.esi = R32(0x921E54u);  // 005A5A23 mov esi, [0x00921E54]
    c.esi = c.esi + 0xDB4u;  // 005A5A29 add esi, 0xDB4
    W32(c.esp + 0x558u, 0x44u);  // 005A5A2F mov dword ptr [esp+0x558], 0x44
    if (R32(c.esi + 0x8u) <= 0xCu) {  // 005A5A3E jnbe 0x005A5A4B
        Push(c, 0x10u);  // 005A5A40 push 0x10
        Push(c, 0xDu);  // 005A5A42 push 0x0D
        c.ecx = c.esi;  // 005A5A44 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A5A4B);  // 005A5A46 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A5A4B mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A5A4D movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edi);  // 005A5A55 push edi
    c.edx = c.esp + 0x268u;  // 005A5A56 lea edx, [esp+0x268]
    c.esi = c.esi + 0x30u;  // 005A5A5D add esi, 0x30
    W32(c.esp + 0x268u, c.xmm[0].u[0]);  // 005A5A60 movss [esp+0x268], xmm0
    W32(c.esp + 0x26Cu, c.xmm[0].u[0]);  // 005A5A69 movss [esp+0x26C], xmm0
    W32(c.esp + 0x270u, c.xmm[0].u[0]);  // 005A5A72 movss [esp+0x270], xmm0
    c.esi = R32(c.esi);  // 005A5A7B mov esi, [esi]
    Push(c, c.edx);  // 005A5A7D push edx
    Push(c, c.esi);  // 005A5A7E push esi
    CallAt(c, R32(0x92261Cu), 0x005A5A85);  // 005A5A7F call [0x0092261C]
    c.ecx = R32(c.esp + 0x270u);  // 005A5A85 mov ecx, [esp+0x270]
    c.edx = R32(c.esp + 0x274u);  // 005A5A8C mov edx, [esp+0x274]
    c.eax = c.esp;  // 005A5A93 mov eax, esp
    W32(c.eax, c.ecx);  // 005A5A95 mov [eax], ecx
    c.ecx = R32(c.esp + 0x278u);  // 005A5A97 mov ecx, [esp+0x278]
    W32(c.eax + 0x4u, c.edx);  // 005A5A9E mov [eax+0x04], edx
    c.edx = R32(0x921E54u);  // 005A5AA1 mov edx, [0x00921E54]
    W32(c.eax + 0x8u, c.ecx);  // 005A5AA7 mov [eax+0x08], ecx
    c.eax = R32(c.edx + 0xCD4u);  // 005A5AAA mov eax, [edx+0xCD4]
    Push(c, c.eax);  // 005A5AB0 push eax
    CallAt(c, R32(0x922B24u), 0x005A5AB7);  // 005A5AB1 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 005A5AB7 add esp, 0x10
    c.ecx = c.esp + 0x3E8u;  // 005A5ABA lea ecx, [esp+0x3E8]
    W32(c.esp + 0x558u, c.ebx);  // 005A5AC1 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A5ACD);  // 005A5AC8 call 0x0011D640
    c.ecx = R32(0x921E54u);  // 005A5ACD mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xCD4u);  // 005A5AD3 mov eax, [ecx+0xCD4]
    Push(c, c.eax);  // 005A5AD9 push eax
    CallAt(c, R32(0x9225A0u), 0x005A5AE0);  // 005A5ADA call [0x009225A0]
    c.eax = R32(0x921E54u);  // 005A5AE0 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 005A5AE5 mov ecx, [eax+0xA20]
    c.eax = R32(c.eax + 0xCD4u);  // 005A5AEB mov eax, [eax+0xCD4]
    Push(c, c.ecx);  // 005A5AF1 push ecx
    Push(c, c.eax);  // 005A5AF2 push eax
    CallAt(c, R32(0x9224FCu), 0x005A5AF9);  // 005A5AF3 call [0x009224FC]
    c.ecx = R32(0x921E54u);  // 005A5AF9 mov ecx, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 005A5AFF add esp, 0x0C
    c.edx = c.esp + 0x3B0u;  // 005A5B02 lea edx, [esp+0x3B0]
    Push(c, c.edx);  // 005A5B09 push edx
    c.ecx = c.ecx + 0xCD4u;  // 005A5B0A add ecx, 0xCD4
    CallAt(c, 0x00119DE0, 0x005A5B15);  // 005A5B10 call 0x00119DE0
    Push(c, c.eax);  // 005A5B15 push eax
    c.eax = R32(0x921E54u);  // 005A5B16 mov eax, [0x00921E54]
    W32(c.esp + 0x55Cu, 0x45u);  // 005A5B1B mov dword ptr [esp+0x55C], 0x45
    c.eax = R32(c.eax + 0xCD4u);  // 005A5B26 mov eax, [eax+0xCD4]
    Push(c, c.eax);  // 005A5B2C push eax
    W32(c.esp + 0x4B8u, c.eax);  // 005A5B2D mov [esp+0x4B8], eax
    CallAt(c, 0x0011DB20, 0x005A5B39);  // 005A5B34 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A5B39 add esp, 0x04
    if (c.eax == 0) {  // 005A5B3E jnz 0x005A5B45
        c.eax = 0x922E94u;  // 005A5B40 mov eax, 0x922E94
    }
    Push(c, 0xCE67DD8u);  // 005A5B45 push 0xCE67DD8
    c.ecx = c.eax;  // 005A5B4A mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A5B51);  // 005A5B4C call 0x00458DA0
    c.ecx = c.eax;  // 005A5B51 mov ecx, eax
    CallAt(c, 0x0011D600, 0x005A5B58);  // 005A5B53 call 0x0011D600
    c.ecx = c.esp + 0x3B0u;  // 005A5B58 lea ecx, [esp+0x3B0]
    W32(c.esp + 0x558u, c.ebx);  // 005A5B5F mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A5B6B);  // 005A5B66 call 0x0011D640
    c.ecx = R32(0x921E54u);  // 005A5B6B mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xCD4u);  // 005A5B71 mov eax, [ecx+0xCD4]
    Push(c, 0x42A00000u);  // 005A5B77 push 0x42A00000
    Push(c, c.eax);  // 005A5B7C push eax
    CallAt(c, R32(0x922660u), 0x005A5B83);  // 005A5B7D call [0x00922660]
    c.edx = R32(0x921E54u);  // 005A5B83 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xCD4u);  // 005A5B89 mov eax, [edx+0xCD4]
    Push(c, 0x42A00000u);  // 005A5B8F push 0x42A00000
    Push(c, c.eax);  // 005A5B94 push eax
    CallAt(c, R32(0x92265Cu), 0x005A5B9B);  // 005A5B95 call [0x0092265C]
    c.eax = R32(0x921E54u);  // 005A5B9B mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xCD4u);  // 005A5BA0 mov eax, [eax+0xCD4]
    Push(c, 0xC1200000u);  // 005A5BA6 push 0xC1200000
    Push(c, c.eax);  // 005A5BAB push eax
    CallAt(c, R32(0x922664u), 0x005A5BB2);  // 005A5BAC call [0x00922664]
    c.ecx = R32(0x921E54u);  // 005A5BB2 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xCD4u);  // 005A5BB8 mov eax, [ecx+0xCD4]
    Push(c, 0x42F00000u);  // 005A5BBE push 0x42F00000
    Push(c, c.eax);  // 005A5BC3 push eax
    CallAt(c, R32(0x922668u), 0x005A5BCA);  // 005A5BC4 call [0x00922668]
    c.esp = c.esp + 0x20u;  // 005A5BCA add esp, 0x20
    Push(c, 0x8079DCu);  // 005A5BCD push 0x8079DC
    c.ecx = c.esp + 0xF8u;  // 005A5BD2 lea ecx, [esp+0xF8]
    CallAt(c, 0x0011EB50, 0x005A5BDE);  // 005A5BD9 call 0x0011EB50
    Push(c, 0x0u);  // 005A5BDE push 0x00
    Push(c, 0x0u);  // 005A5BE0 push 0x00
    Push(c, 0x0u);  // 005A5BE2 push 0x00
    c.edx = c.esp + 0x100u;  // 005A5BE4 lea edx, [esp+0x100]
    Push(c, 0xD786B4Cu);  // 005A5BEB push 0xD786B4C
    Push(c, c.edx);  // 005A5BF0 push edx
    W32(c.esp + 0x56Cu, 0x46u);  // 005A5BF1 mov dword ptr [esp+0x56C], 0x46
    CallAt(c, R32(0x9221C4u), 0x005A5C02);  // 005A5BFC call [0x009221C4]
    c.ecx = R32(0x921E54u);  // 005A5C02 mov ecx, [0x00921E54]
    W32(c.ecx + 0xBA0u, c.eax);  // 005A5C08 mov [ecx+0xBA0], eax
    c.esp = c.esp + 0x14u;  // 005A5C0E add esp, 0x14
    c.ecx = c.esp + 0xF4u;  // 005A5C11 lea ecx, [esp+0xF4]
    W32(c.esp + 0x558u, c.ebx);  // 005A5C18 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A5C24);  // 005A5C1F call 0x0011D640
    Push(c, 0x8079ECu);  // 005A5C24 push 0x8079EC
    c.ecx = c.esp + 0x3F4u;  // 005A5C29 lea ecx, [esp+0x3F4]
    CallAt(c, 0x0011EB50, 0x005A5C35);  // 005A5C30 call 0x0011EB50
    c.edi = c.eax;  // 005A5C35 mov edi, eax
    c.esi = R32(0x921E54u);  // 005A5C37 mov esi, [0x00921E54]
    c.esi = c.esi + 0xDB4u;  // 005A5C3D add esi, 0xDB4
    W32(c.esp + 0x558u, 0x47u);  // 005A5C43 mov dword ptr [esp+0x558], 0x47
    if (R32(c.esi + 0x8u) <= 0xCu) {  // 005A5C52 jnbe 0x005A5C5F
        Push(c, 0x10u);  // 005A5C54 push 0x10
        Push(c, 0xDu);  // 005A5C56 push 0x0D
        c.ecx = c.esi;  // 005A5C58 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A5C5F);  // 005A5C5A call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A5C5F mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A5C61 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edi);  // 005A5C69 push edi
    c.edx = c.esp + 0x220u;  // 005A5C6A lea edx, [esp+0x220]
    c.esi = c.esi + 0x30u;  // 005A5C71 add esi, 0x30
    W32(c.esp + 0x220u, c.xmm[0].u[0]);  // 005A5C74 movss [esp+0x220], xmm0
    W32(c.esp + 0x224u, c.xmm[0].u[0]);  // 005A5C7D movss [esp+0x224], xmm0
    W32(c.esp + 0x228u, c.xmm[0].u[0]);  // 005A5C86 movss [esp+0x228], xmm0
    c.esi = R32(c.esi);  // 005A5C8F mov esi, [esi]
    Push(c, c.edx);  // 005A5C91 push edx
    Push(c, c.esi);  // 005A5C92 push esi
    CallAt(c, R32(0x92261Cu), 0x005A5C99);  // 005A5C93 call [0x0092261C]
    c.ecx = R32(c.esp + 0x228u);  // 005A5C99 mov ecx, [esp+0x228]
    c.edx = R32(c.esp + 0x22Cu);  // 005A5CA0 mov edx, [esp+0x22C]
    c.eax = c.esp;  // 005A5CA7 mov eax, esp
    W32(c.eax, c.ecx);  // 005A5CA9 mov [eax], ecx
    c.ecx = R32(c.esp + 0x230u);  // 005A5CAB mov ecx, [esp+0x230]
    W32(c.eax + 0x4u, c.edx);  // 005A5CB2 mov [eax+0x04], edx
    c.edx = R32(0x921E54u);  // 005A5CB5 mov edx, [0x00921E54]
    W32(c.eax + 0x8u, c.ecx);  // 005A5CBB mov [eax+0x08], ecx
    c.eax = R32(c.edx + 0xBA0u);  // 005A5CBE mov eax, [edx+0xBA0]
    Push(c, c.eax);  // 005A5CC4 push eax
    CallAt(c, R32(0x922B24u), 0x005A5CCB);  // 005A5CC5 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 005A5CCB add esp, 0x10
    c.ecx = c.esp + 0x3F0u;  // 005A5CCE lea ecx, [esp+0x3F0]
    W32(c.esp + 0x558u, c.ebx);  // 005A5CD5 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A5CE1);  // 005A5CDC call 0x0011D640
    c.ecx = R32(0x921E54u);  // 005A5CE1 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xBA0u);  // 005A5CE7 mov eax, [ecx+0xBA0]
    Push(c, c.eax);  // 005A5CED push eax
    CallAt(c, R32(0x9225A0u), 0x005A5CF4);  // 005A5CEE call [0x009225A0]
    c.eax = R32(0x921E54u);  // 005A5CF4 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 005A5CF9 mov ecx, [eax+0xA20]
    c.eax = R32(c.eax + 0xCD4u);  // 005A5CFF mov eax, [eax+0xCD4]
    Push(c, c.ecx);  // 005A5D05 push ecx
    Push(c, c.eax);  // 005A5D06 push eax
    CallAt(c, R32(0x9224FCu), 0x005A5D0D);  // 005A5D07 call [0x009224FC]
    c.edx = R32(0x921E54u);  // 005A5D0D mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xBA0u);  // 005A5D13 mov eax, [edx+0xBA0]
    Push(c, c.eax);  // 005A5D19 push eax
    CallAt(c, R32(0x922568u), 0x005A5D20);  // 005A5D1A call [0x00922568]
    Push(c, 0x40400000u);  // 005A5D20 push 0x40400000
    CallAt(c, R32(0x922410u), 0x005A5D2B);  // 005A5D25 call [0x00922410]
    c.eax = R32(0x921E54u);  // 005A5D2B mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0x8FCu);  // 005A5D30 mov eax, [eax+0x8FC]
    c.ecx = 0u;  // 005A5D36 xor ecx, ecx
    c.esp = c.esp + 0x14u;  // 005A5D38 add esp, 0x14
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005A5D3D setnle cl
    c.eax = c.ecx;  // 005A5D40 mov eax, ecx
    if (c.eax == 0) goto loc_005A61DD;  // 005A5D44 jz 0x005A61DD
    c.esi = 0x1u;  // 005A5D4A mov esi, 0x01
    c.edi = 0u;  // 005A5D4F xor edi, edi
loc_005A5D51:
    Push(c, 0x8079D4u);  // 005A5D51 push 0x8079D4
    c.ecx = c.esp + 0x1Cu;  // 005A5D56 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005A5D5F);  // 005A5D5A call 0x0011EB50
    c.edx = c.esi - 0x1u;  // 005A5D5F lea edx, [esi-0x01]
    Push(c, c.edx);  // 005A5D62 push edx
    c.ecx = c.esp + 0x1Cu;  // 005A5D63 lea ecx, [esp+0x1C]
    W32(c.esp + 0x55Cu, 0x48u);  // 005A5D67 mov dword ptr [esp+0x55C], 0x48
    CallAt(c, 0x0011EC30, 0x005A5D77);  // 005A5D72 call 0x0011EC30
    Push(c, c.esi);  // 005A5D77 push esi
    c.eax = c.esp + 0x19Cu;  // 005A5D78 lea eax, [esp+0x19C]
    Push(c, 0x8079C8u);  // 005A5D7F push 0x8079C8
    Push(c, c.eax);  // 005A5D84 push eax
    CallAt(c, 0x0011A7D0, 0x005A5D8A);  // 005A5D85 call 0x0011A7D0
    Push(c, 0x0u);  // 005A5D8A push 0x00
    Push(c, 0x0u);  // 005A5D8C push 0x00
    Push(c, 0x0u);  // 005A5D8E push 0x00
    c.ecx = c.esp + 0x30u;  // 005A5D90 lea ecx, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 005A5D94 push 0xD786B4C
    Push(c, c.ecx);  // 005A5D99 push ecx
    W8(c.esp + 0x578u, uint8_t(0x49u));  // 005A5D9A mov byte ptr [esp+0x578], 0x49
    CallAt(c, R32(0x9221C4u), 0x005A5DA8);  // 005A5DA2 call [0x009221C4]
    c.ebp = R32(0x921E54u);  // 005A5DA8 mov ebp, [0x00921E54]
    c.ebp = c.ebp + 0xAC0u;  // 005A5DAE add ebp, 0xAC0
    W32(c.esp + 0x34u, c.eax);  // 005A5DB4 mov [esp+0x34], eax
    c.eax = R32(c.ebp + 0x8u);  // 005A5DB8 mov eax, [ebp+0x08]
    c.edx = c.esi - 0x1u;  // 005A5DBB lea edx, [esi-0x01]
    c.esp = c.esp + 0x20u;  // 005A5DBE add esp, 0x20
    if (c.edx >= c.eax) {  // 005A5DC3 jb 0x005A5DD1
        c.eax = c.esi + 0x3u;  // 005A5DC5 lea eax, [esi+0x03]
        Push(c, c.eax);  // 005A5DC8 push eax
        Push(c, c.esi);  // 005A5DC9 push esi
        c.ecx = c.ebp;  // 005A5DCA mov ecx, ebp
        CallAt(c, 0x00015A90, 0x005A5DD1);  // 005A5DCC call 0x00015A90
    }
    c.ebp = R32(c.ebp);  // 005A5DD1 mov ebp, [ebp]
    c.ecx = R32(c.esp + 0x14u);  // 005A5DD4 mov ecx, [esp+0x14]
    c.ebp = c.ebp + c.edi;  // 005A5DD8 add ebp, edi
    W32(c.ebp, c.ecx);  // 005A5DDA mov [ebp], ecx
    c.ebp = R32(0x921E54u);  // 005A5DDD mov ebp, [0x00921E54]
    c.eax = R32(c.ebp + 0xDBCu);  // 005A5DE3 mov eax, [ebp+0xDBC]
    c.ebp = c.ebp + 0xDB4u;  // 005A5DE9 add ebp, 0xDB4
    if (c.eax <= 0xCu) {  // 005A5DF2 jnbe 0x005A5DFF
        Push(c, 0x10u);  // 005A5DF4 push 0x10
        Push(c, 0xDu);  // 005A5DF6 push 0x0D
        c.ecx = c.ebp;  // 005A5DF8 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x005A5DFF);  // 005A5DFA call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 005A5DFF mov eax, [ebp]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A5E02 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x198u;  // 005A5E0A lea edx, [esp+0x198]
    Push(c, c.edx);  // 005A5E11 push edx
    c.eax = c.eax + 0x30u;  // 005A5E12 add eax, 0x30
    c.ecx = c.esp + 0x298u;  // 005A5E15 lea ecx, [esp+0x298]
    W32(c.esp + 0x298u, c.xmm[0].u[0]);  // 005A5E1C movss [esp+0x298], xmm0
    W32(c.esp + 0x29Cu, c.xmm[0].u[0]);  // 005A5E25 movss [esp+0x29C], xmm0
    W32(c.esp + 0x2A0u, c.xmm[0].u[0]);  // 005A5E2E movss [esp+0x2A0], xmm0
    c.eax = R32(c.eax);  // 005A5E37 mov eax, [eax]
    Push(c, c.ecx);  // 005A5E39 push ecx
    Push(c, c.eax);  // 005A5E3A push eax
    CallAt(c, R32(0x92261Cu), 0x005A5E41);  // 005A5E3B call [0x0092261C]
    c.eax = R32(c.esp + 0x2A8u);  // 005A5E41 mov eax, [esp+0x2A8]
    c.ebp = R32(0x921E54u);  // 005A5E48 mov ebp, [0x00921E54]
    c.edx = R32(c.esp + 0x2A4u);  // 005A5E4E mov edx, [esp+0x2A4]
    c.ebx = R32(c.esp + 0x2A0u);  // 005A5E55 mov ebx, [esp+0x2A0]
    c.ebp = c.ebp + 0xAC0u;  // 005A5E5C add ebp, 0xAC0
    W32(c.esp + 0x490u, c.edx);  // 005A5E62 mov [esp+0x490], edx
    W32(c.esp + 0x494u, c.eax);  // 005A5E69 mov [esp+0x494], eax
    c.eax = R32(c.ebp + 0x8u);  // 005A5E70 mov eax, [ebp+0x08]
    c.ecx = c.esi - 0x1u;  // 005A5E73 lea ecx, [esi-0x01]
    c.esp = c.esp + 0xCu;  // 005A5E76 add esp, 0x0C
    if (c.ecx < c.eax) {  // 005A5E7B jnb 0x005A5E84
        c.ebp = R32(c.ebp);  // 005A5E7D mov ebp, [ebp]
        c.ebp = c.ebp + c.edi;  // 005A5E80 add ebp, edi
        goto loc_005A5E97;  // 005A5E82 jmp 0x005A5E97
    }
    c.edx = c.esi + 0x3u;  // 005A5E84 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005A5E87 push edx
    Push(c, c.esi);  // 005A5E88 push esi
    c.ecx = c.ebp;  // 005A5E89 mov ecx, ebp
    CallAt(c, 0x00015A90, 0x005A5E90);  // 005A5E8B call 0x00015A90
    c.ebp = R32(c.ebp);  // 005A5E90 mov ebp, [ebp]
    c.eax = c.edi;  // 005A5E93 mov eax, edi
    c.ebp = c.ebp + c.eax;  // 005A5E95 add ebp, eax
loc_005A5E97:
    c.ecx = R32(c.esp + 0x484u);  // 005A5E97 mov ecx, [esp+0x484]
    c.edx = R32(c.esp + 0x488u);  // 005A5E9E mov edx, [esp+0x488]
    c.esp = c.esp - 0xCu;  // 005A5EA5 sub esp, 0x0C
    c.eax = c.esp;  // 005A5EA8 mov eax, esp
    W32(c.eax, c.ebx);  // 005A5EAA mov [eax], ebx
    W32(c.eax + 0x4u, c.ecx);  // 005A5EAC mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.edx);  // 005A5EAF mov [eax+0x08], edx
    c.eax = R32(c.ebp);  // 005A5EB2 mov eax, [ebp]
    Push(c, c.eax);  // 005A5EB5 push eax
    CallAt(c, R32(0x922B24u), 0x005A5EBC);  // 005A5EB6 call [0x00922B24]
    c.ebp = R32(0x921E54u);  // 005A5EBC mov ebp, [0x00921E54]
    c.eax = R32(c.ebp + 0xAC8u);  // 005A5EC2 mov eax, [ebp+0xAC8]
    c.ebp = c.ebp + 0xAC0u;  // 005A5EC8 add ebp, 0xAC0
    c.ecx = c.esi - 0x1u;  // 005A5ECE lea ecx, [esi-0x01]
    c.esp = c.esp + 0x10u;  // 005A5ED1 add esp, 0x10
    if (c.ecx >= c.eax) {  // 005A5ED6 jb 0x005A5EE4
        c.edx = c.esi + 0x3u;  // 005A5ED8 lea edx, [esi+0x03]
        Push(c, c.edx);  // 005A5EDB push edx
        Push(c, c.esi);  // 005A5EDC push esi
        c.ecx = c.ebp;  // 005A5EDD mov ecx, ebp
        CallAt(c, 0x00015A90, 0x005A5EE4);  // 005A5EDF call 0x00015A90
    }
    c.ebp = R32(c.ebp);  // 005A5EE4 mov ebp, [ebp]
    c.eax = R32(c.ebp + c.edi * 1);  // 005A5EE7 mov eax, [ebp+edi*1]
    c.ebp = c.ebp + c.edi;  // 005A5EEB add ebp, edi
    Push(c, 0x186A0u);  // 005A5EED push 0x186A0
    Push(c, c.eax);  // 005A5EF2 push eax
    CallAt(c, R32(0x922B94u), 0x005A5EF9);  // 005A5EF3 call [0x00922B94]
    c.ebp = R32(0x921E54u);  // 005A5EF9 mov ebp, [0x00921E54]
    c.eax = R32(c.ebp + 0xAC8u);  // 005A5EFF mov eax, [ebp+0xAC8]
    c.ebp = c.ebp + 0xAC0u;  // 005A5F05 add ebp, 0xAC0
    c.ecx = c.esi - 0x1u;  // 005A5F0B lea ecx, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 005A5F0E add esp, 0x08
    if (c.ecx >= c.eax) {  // 005A5F13 jb 0x005A5F21
        c.edx = c.esi + 0x3u;  // 005A5F15 lea edx, [esi+0x03]
        Push(c, c.edx);  // 005A5F18 push edx
        Push(c, c.esi);  // 005A5F19 push esi
        c.ecx = c.ebp;  // 005A5F1A mov ecx, ebp
        CallAt(c, 0x00015A90, 0x005A5F21);  // 005A5F1C call 0x00015A90
    }
    c.ecx = R32(c.ebp);  // 005A5F21 mov ecx, [ebp]
    c.eax = c.esp + 0x3C0u;  // 005A5F24 lea eax, [esp+0x3C0]
    c.ecx = c.ecx + c.edi;  // 005A5F2B add ecx, edi
    Push(c, c.eax);  // 005A5F2D push eax
    CallAt(c, 0x00119DE0, 0x005A5F33);  // 005A5F2E call 0x00119DE0
    W32(c.esp + 0x14u, c.eax);  // 005A5F33 mov [esp+0x14], eax
    c.ebp = R32(0x921E54u);  // 005A5F37 mov ebp, [0x00921E54]
    c.ebp = c.ebp + 0xAC0u;  // 005A5F3D add ebp, 0xAC0
    W8(c.esp + 0x558u, uint8_t(0x4Au));  // 005A5F43 mov byte ptr [esp+0x558], 0x4A
    c.eax = R32(c.ebp + 0x8u);  // 005A5F4B mov eax, [ebp+0x08]
    c.ecx = c.esi - 0x1u;  // 005A5F4E lea ecx, [esi-0x01]
    if (c.ecx >= c.eax) {  // 005A5F53 jb 0x005A5F61
        c.edx = c.esi + 0x3u;  // 005A5F55 lea edx, [esi+0x03]
        Push(c, c.edx);  // 005A5F58 push edx
        Push(c, c.esi);  // 005A5F59 push esi
        c.ecx = c.ebp;  // 005A5F5A mov ecx, ebp
        CallAt(c, 0x00015A90, 0x005A5F61);  // 005A5F5C call 0x00015A90
    }
    c.ebp = R32(c.ebp);  // 005A5F61 mov ebp, [ebp]
    c.eax = R32(c.ebp + c.edi * 1);  // 005A5F64 mov eax, [ebp+edi*1]
    c.ebp = c.ebp + c.edi;  // 005A5F68 add ebp, edi
    Push(c, c.eax);  // 005A5F6A push eax
    CallAt(c, 0x0011DB20, 0x005A5F70);  // 005A5F6B call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A5F70 add esp, 0x04
    if (c.eax == 0) {  // 005A5F75 jnz 0x005A5F7C
        c.eax = 0x922E94u;  // 005A5F77 mov eax, 0x922E94
    }
    c.ecx = R32(c.esp + 0x14u);  // 005A5F7C mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 005A5F80 push ecx
    Push(c, 0xCE67DD8u);  // 005A5F81 push 0xCE67DD8
    c.ecx = c.eax;  // 005A5F86 mov ecx, eax
    CallAt(c, 0x00458D40, 0x005A5F8D);  // 005A5F88 call 0x00458D40
    c.ecx = c.esp + 0x3C0u;  // 005A5F8D lea ecx, [esp+0x3C0]
    W8(c.esp + 0x558u, uint8_t(0x49u));  // 005A5F94 mov byte ptr [esp+0x558], 0x49
    CallAt(c, 0x0011D640, 0x005A5FA1);  // 005A5F9C call 0x0011D640
    c.eax = c.esi - 0x1u;  // 005A5FA1 lea eax, [esi-0x01]
    if (c.eax == 0x1u) goto loc_005A601E;  // 005A5FA7 jz 0x005A601E
    if (c.eax == 0x3u) goto loc_005A601E;  // 005A5FAC jz 0x005A601E
    if (c.eax == 0x5u) goto loc_005A601E;  // 005A5FB1 jz 0x005A601E
    if (c.eax == 0x7u) goto loc_005A601E;  // 005A5FB6 jz 0x005A601E
    if (c.eax == 0x9u) goto loc_005A601E;  // 005A5FBB jz 0x005A601E
    if (c.eax == 0xBu) goto loc_005A601E;  // 005A5FC0 jz 0x005A601E
    Push(c, 0x8079B0u);  // 005A5FC2 push 0x8079B0
    c.ecx = c.esp + 0x184u;  // 005A5FC7 lea ecx, [esp+0x184]
    CallAt(c, 0x0011EB50, 0x005A5FD3);  // 005A5FCE call 0x0011EB50
    c.ebp = R32(0x921E54u);  // 005A5FD3 mov ebp, [0x00921E54]
    c.ebp = c.ebp + 0xAC0u;  // 005A5FD9 add ebp, 0xAC0
    W8(c.esp + 0x558u, uint8_t(0x4Cu));  // 005A5FDF mov byte ptr [esp+0x558], 0x4C
    c.eax = R32(c.ebp + 0x8u);  // 005A5FE7 mov eax, [ebp+0x08]
    c.edx = c.esi - 0x1u;  // 005A5FEA lea edx, [esi-0x01]
    if (c.edx >= c.eax) {  // 005A5FEF jb 0x005A5FFD
        c.eax = c.esi + 0x3u;  // 005A5FF1 lea eax, [esi+0x03]
        Push(c, c.eax);  // 005A5FF4 push eax
        Push(c, c.esi);  // 005A5FF5 push esi
        c.ecx = c.ebp;  // 005A5FF6 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x005A5FFD);  // 005A5FF8 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 005A5FFD mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 005A6000 add eax, edi
    c.eax = R32(c.eax);  // 005A6002 mov eax, [eax]
    Push(c, 0x0u);  // 005A6004 push 0x00
    c.ecx = c.esp + 0x184u;  // 005A6006 lea ecx, [esp+0x184]
    Push(c, c.ecx);  // 005A600D push ecx
    Push(c, c.eax);  // 005A600E push eax
    CallAt(c, R32(0x922548u), 0x005A6015);  // 005A600F call [0x00922548]
    c.ecx = c.esp + 0x18Cu;  // 005A6015 lea ecx, [esp+0x18C]
    goto loc_005A6078;  // 005A601C jmp 0x005A6078
loc_005A601E:
    Push(c, 0x807998u);  // 005A601E push 0x807998
    c.ecx = c.esp + 0x100u;  // 005A6023 lea ecx, [esp+0x100]
    CallAt(c, 0x0011EB50, 0x005A602F);  // 005A602A call 0x0011EB50
    c.ebp = R32(0x921E54u);  // 005A602F mov ebp, [0x00921E54]
    c.ebp = c.ebp + 0xAC0u;  // 005A6035 add ebp, 0xAC0
    W8(c.esp + 0x558u, uint8_t(0x4Bu));  // 005A603B mov byte ptr [esp+0x558], 0x4B
    c.eax = R32(c.ebp + 0x8u);  // 005A6043 mov eax, [ebp+0x08]
    c.edx = c.esi - 0x1u;  // 005A6046 lea edx, [esi-0x01]
    if (c.edx >= c.eax) {  // 005A604B jb 0x005A6059
        c.eax = c.esi + 0x3u;  // 005A604D lea eax, [esi+0x03]
        Push(c, c.eax);  // 005A6050 push eax
        Push(c, c.esi);  // 005A6051 push esi
        c.ecx = c.ebp;  // 005A6052 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x005A6059);  // 005A6054 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 005A6059 mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 005A605C add eax, edi
    c.eax = R32(c.eax);  // 005A605E mov eax, [eax]
    Push(c, 0x0u);  // 005A6060 push 0x00
    c.ecx = c.esp + 0x100u;  // 005A6062 lea ecx, [esp+0x100]
    Push(c, c.ecx);  // 005A6069 push ecx
    Push(c, c.eax);  // 005A606A push eax
    CallAt(c, R32(0x922548u), 0x005A6071);  // 005A606B call [0x00922548]
    c.ecx = c.esp + 0x108u;  // 005A6071 lea ecx, [esp+0x108]
loc_005A6078:
    c.esp = c.esp + 0xCu;  // 005A6078 add esp, 0x0C
    W8(c.esp + 0x558u, uint8_t(0x49u));  // 005A607B mov byte ptr [esp+0x558], 0x49
    CallAt(c, 0x0011D640, 0x005A6088);  // 005A6083 call 0x0011D640
    Push(c, 0x82DFEBu);  // 005A6088 push 0x82DFEB
    c.ecx = c.esp + 0x3FCu;  // 005A608D lea ecx, [esp+0x3FC]
    CallAt(c, 0x0011EB50, 0x005A6099);  // 005A6094 call 0x0011EB50
    W32(c.esp + 0x14u, c.eax);  // 005A6099 mov [esp+0x14], eax
    c.ebp = R32(0x921E54u);  // 005A609D mov ebp, [0x00921E54]
    c.xmm[0] = X86Xmm{};  // 005A60A3 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB60u));  // 005A60A6 movss xmm1, dword ptr [0x0083EB60]
    c.ebp = c.ebp + 0xAC0u;  // 005A60AE add ebp, 0xAC0
    W8(c.esp + 0x558u, uint8_t(0x4Du));  // 005A60B4 mov byte ptr [esp+0x558], 0x4D
    W32(c.esp + 0x438u, c.xmm[0].u[0]);  // 005A60BC movss [esp+0x438], xmm0
    W32(c.esp + 0x43Cu, c.xmm[1].u[0]);  // 005A60C5 movss [esp+0x43C], xmm1
    W32(c.esp + 0x440u, c.xmm[0].u[0]);  // 005A60CE movss [esp+0x440], xmm0
    c.eax = R32(c.ebp + 0x8u);  // 005A60D7 mov eax, [ebp+0x08]
    c.edx = c.esi - 0x1u;  // 005A60DA lea edx, [esi-0x01]
    if (c.edx >= c.eax) {  // 005A60DF jb 0x005A60ED
        c.eax = c.esi + 0x3u;  // 005A60E1 lea eax, [esi+0x03]
        Push(c, c.eax);  // 005A60E4 push eax
        Push(c, c.esi);  // 005A60E5 push esi
        c.ecx = c.ebp;  // 005A60E6 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x005A60ED);  // 005A60E8 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 005A60ED mov eax, [ebp]
    c.ecx = R32(c.eax + c.edi * 1);  // 005A60F0 mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 005A60F3 add eax, edi
    Push(c, c.ecx);  // 005A60F5 push ecx
    c.edx = c.esp + 0x500u;  // 005A60F6 lea edx, [esp+0x500]
    Push(c, c.edx);  // 005A60FD push edx
    CallAt(c, R32(0x922B20u), 0x005A6104);  // 005A60FE call [0x00922B20]
    c.ecx = R32(c.eax);  // 005A6104 mov ecx, [eax]
    c.ebp = R32(0x921E54u);  // 005A6106 mov ebp, [0x00921E54]
    W32(c.esp + 0x470u, c.ecx);  // 005A610C mov [esp+0x470], ecx
    c.edx = R32(c.eax + 0x4u);  // 005A6113 mov edx, [eax+0x04]
    W32(c.esp + 0x474u, c.edx);  // 005A6116 mov [esp+0x474], edx
    c.eax = R32(c.eax + 0x8u);  // 005A611D mov eax, [eax+0x08]
    c.ebp = c.ebp + 0xAC0u;  // 005A6120 add ebp, 0xAC0
    W32(c.esp + 0x478u, c.eax);  // 005A6126 mov [esp+0x478], eax
    c.eax = R32(c.ebp + 0x8u);  // 005A612D mov eax, [ebp+0x08]
    c.ecx = c.esi - 0x1u;  // 005A6130 lea ecx, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 005A6133 add esp, 0x08
    if (c.ecx >= c.eax) {  // 005A6138 jb 0x005A6146
        c.edx = c.esi + 0x3u;  // 005A613A lea edx, [esi+0x03]
        Push(c, c.edx);  // 005A613D push edx
        Push(c, c.esi);  // 005A613E push esi
        c.ecx = c.ebp;  // 005A613F mov ecx, ebp
        CallAt(c, 0x00015A90, 0x005A6146);  // 005A6141 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 005A6146 mov eax, [ebp]
    c.ecx = R32(0x921E54u);  // 005A6149 mov ecx, [0x00921E54]
    c.ecx = R32(c.ecx + 0xA20u);  // 005A614F mov ecx, [ecx+0xA20]
    Push(c, 0x0u);  // 005A6155 push 0x00
    c.edx = c.esp + 0x43Cu;  // 005A6157 lea edx, [esp+0x43C]
    Push(c, c.edx);  // 005A615E push edx
    c.edx = c.esp + 0x470u;  // 005A615F lea edx, [esp+0x470]
    Push(c, c.edx);  // 005A6166 push edx
    c.edx = R32(c.esp + 0x20u);  // 005A6167 mov edx, [esp+0x20]
    Push(c, c.edx);  // 005A616B push edx
    c.eax = c.eax + c.edi;  // 005A616C add eax, edi
    c.eax = R32(c.eax);  // 005A616E mov eax, [eax]
    Push(c, c.ecx);  // 005A6170 push ecx
    Push(c, c.eax);  // 005A6171 push eax
    CallAt(c, R32(0x9224F4u), 0x005A6178);  // 005A6172 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 005A6178 add esp, 0x18
    c.ecx = c.esp + 0x3F8u;  // 005A617B lea ecx, [esp+0x3F8]
    W8(c.esp + 0x558u, uint8_t(0x49u));  // 005A6182 mov byte ptr [esp+0x558], 0x49
    CallAt(c, 0x0011D640, 0x005A618F);  // 005A618A call 0x0011D640
    c.ecx = c.esp + 0x198u;  // 005A618F lea ecx, [esp+0x198]
    W8(c.esp + 0x558u, uint8_t(0x48u));  // 005A6196 mov byte ptr [esp+0x558], 0x48
    CallAt(c, 0x0011D640, 0x005A61A3);  // 005A619E call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005A61A3 lea ecx, [esp+0x18]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A61A7 mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A61B7);  // 005A61B2 call 0x0011D640
    c.eax = R32(0x921E54u);  // 005A61B7 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0x8FCu);  // 005A61BC mov eax, [eax+0x8FC]
    c.edi = c.edi + 0x4u;  // 005A61C2 add edi, 0x04
    c.esi = c.esi + 1u;  // 005A61C5 inc esi
    c.edx = 0u;  // 005A61C6 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 005A61C8 lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 005A61CD setl dl
    c.eax = c.edx;  // 005A61D0 mov eax, edx
    if (c.eax != 0) goto loc_005A5D51;  // 005A61D4 jnz 0x005A5D51
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 005A61DA or ebx, 0xFFFFFFFF
loc_005A61DD:
    Push(c, 0x807988u);  // 005A61DD push 0x807988
    c.ecx = c.esp + 0x108u;  // 005A61E2 lea ecx, [esp+0x108]
    CallAt(c, 0x0011EB50, 0x005A61EE);  // 005A61E9 call 0x0011EB50
    Push(c, 0x0u);  // 005A61EE push 0x00
    Push(c, 0x0u);  // 005A61F0 push 0x00
    Push(c, 0x0u);  // 005A61F2 push 0x00
    c.eax = c.esp + 0x110u;  // 005A61F4 lea eax, [esp+0x110]
    Push(c, 0xD786B4Cu);  // 005A61FB push 0xD786B4C
    Push(c, c.eax);  // 005A6200 push eax
    W32(c.esp + 0x56Cu, 0x4Eu);  // 005A6201 mov dword ptr [esp+0x56C], 0x4E
    CallAt(c, R32(0x9221C4u), 0x005A6212);  // 005A620C call [0x009221C4]
    c.esi = R32(0x921E54u);  // 005A6212 mov esi, [0x00921E54]
    c.esi = c.esi + 0x964u;  // 005A6218 add esi, 0x964
    c.edi = c.eax;  // 005A621E mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005A6220 mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 005A6223 add esp, 0x14
    if (int32_t(c.eax) == 0) {  // 005A6228 jnbe 0x005A6235
        Push(c, 0x4u);  // 005A622A push 0x04
        Push(c, 0x1u);  // 005A622C push 0x01
        c.ecx = c.esi;  // 005A622E mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A6235);  // 005A6230 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A6235 mov esi, [esi]
    W32(c.esi, c.edi);  // 005A6237 mov [esi], edi
    c.ecx = c.esp + 0x104u;  // 005A6239 lea ecx, [esp+0x104]
    W32(c.esp + 0x558u, c.ebx);  // 005A6240 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A624C);  // 005A6247 call 0x0011D640
    Push(c, 0x807978u);  // 005A624C push 0x807978
    c.ecx = c.esp + 0x164u;  // 005A6251 lea ecx, [esp+0x164]
    CallAt(c, 0x0011EB50, 0x005A625D);  // 005A6258 call 0x0011EB50
    Push(c, 0x0u);  // 005A625D push 0x00
    Push(c, 0x0u);  // 005A625F push 0x00
    Push(c, 0x0u);  // 005A6261 push 0x00
    c.ecx = c.esp + 0x16Cu;  // 005A6263 lea ecx, [esp+0x16C]
    Push(c, 0xD786B4Cu);  // 005A626A push 0xD786B4C
    Push(c, c.ecx);  // 005A626F push ecx
    W32(c.esp + 0x56Cu, 0x4Fu);  // 005A6270 mov dword ptr [esp+0x56C], 0x4F
    CallAt(c, R32(0x9221C4u), 0x005A6281);  // 005A627B call [0x009221C4]
    c.esi = R32(0x921E54u);  // 005A6281 mov esi, [0x00921E54]
    c.esi = c.esi + 0x964u;  // 005A6287 add esi, 0x964
    c.edi = c.eax;  // 005A628D mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005A628F mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 005A6292 add esp, 0x14
    if (c.eax <= 0x1u) {  // 005A6298 jnbe 0x005A62A5
        Push(c, 0x5u);  // 005A629A push 0x05
        Push(c, 0x2u);  // 005A629C push 0x02
        c.ecx = c.esi;  // 005A629E mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A62A5);  // 005A62A0 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A62A5 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 005A62A7 add eax, 0x04
    W32(c.eax, c.edi);  // 005A62AA mov [eax], edi
    c.ecx = c.esp + 0x160u;  // 005A62AC lea ecx, [esp+0x160]
    W32(c.esp + 0x558u, c.ebx);  // 005A62B3 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A62BF);  // 005A62BA call 0x0011D640
    Push(c, 0x807968u);  // 005A62BF push 0x807968
    c.ecx = c.esp + 0x110u;  // 005A62C4 lea ecx, [esp+0x110]
    CallAt(c, 0x0011EB50, 0x005A62D0);  // 005A62CB call 0x0011EB50
    Push(c, 0x0u);  // 005A62D0 push 0x00
    Push(c, 0x0u);  // 005A62D2 push 0x00
    Push(c, 0x0u);  // 005A62D4 push 0x00
    c.edx = c.esp + 0x118u;  // 005A62D6 lea edx, [esp+0x118]
    Push(c, 0xD786B4Cu);  // 005A62DD push 0xD786B4C
    Push(c, c.edx);  // 005A62E2 push edx
    W32(c.esp + 0x56Cu, 0x50u);  // 005A62E3 mov dword ptr [esp+0x56C], 0x50
    CallAt(c, R32(0x9221C4u), 0x005A62F4);  // 005A62EE call [0x009221C4]
    c.esi = R32(0x921E54u);  // 005A62F4 mov esi, [0x00921E54]
    c.esi = c.esi + 0x964u;  // 005A62FA add esi, 0x964
    c.edi = c.eax;  // 005A6300 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005A6302 mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 005A6305 add esp, 0x14
    if (c.eax <= 0x2u) {  // 005A630B jnbe 0x005A6318
        Push(c, 0x6u);  // 005A630D push 0x06
        Push(c, 0x3u);  // 005A630F push 0x03
        c.ecx = c.esi;  // 005A6311 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A6318);  // 005A6313 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A6318 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 005A631A add eax, 0x08
    W32(c.eax, c.edi);  // 005A631D mov [eax], edi
    c.ecx = c.esp + 0x10Cu;  // 005A631F lea ecx, [esp+0x10C]
    W32(c.esp + 0x558u, c.ebx);  // 005A6326 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A6332);  // 005A632D call 0x0011D640
    Push(c, 0x807958u);  // 005A6332 push 0x807958
    c.ecx = c.esp + 0x20u;  // 005A6337 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005A6340);  // 005A633B call 0x0011EB50
    Push(c, 0x0u);  // 005A6340 push 0x00
    Push(c, 0x0u);  // 005A6342 push 0x00
    Push(c, 0x0u);  // 005A6344 push 0x00
    c.eax = c.esp + 0x28u;  // 005A6346 lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 005A634A push 0xD786B4C
    Push(c, c.eax);  // 005A634F push eax
    W32(c.esp + 0x56Cu, 0x51u);  // 005A6350 mov dword ptr [esp+0x56C], 0x51
    CallAt(c, R32(0x9221C4u), 0x005A6361);  // 005A635B call [0x009221C4]
    c.esi = R32(0x921E54u);  // 005A6361 mov esi, [0x00921E54]
    c.esi = c.esi + 0x964u;  // 005A6367 add esi, 0x964
    c.edi = c.eax;  // 005A636D mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005A636F mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 005A6372 add esp, 0x14
    if (c.eax <= 0x3u) {  // 005A6378 jnbe 0x005A6385
        Push(c, 0x7u);  // 005A637A push 0x07
        Push(c, 0x4u);  // 005A637C push 0x04
        c.ecx = c.esi;  // 005A637E mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A6385);  // 005A6380 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A6385 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 005A6387 add eax, 0x0C
    W32(c.eax, c.edi);  // 005A638A mov [eax], edi
    c.ecx = c.esp + 0x1Cu;  // 005A638C lea ecx, [esp+0x1C]
    W32(c.esp + 0x558u, c.ebx);  // 005A6390 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A639C);  // 005A6397 call 0x0011D640
    Push(c, 0x807948u);  // 005A639C push 0x807948
    c.ecx = c.esp + 0x118u;  // 005A63A1 lea ecx, [esp+0x118]
    CallAt(c, 0x0011EB50, 0x005A63AD);  // 005A63A8 call 0x0011EB50
    Push(c, 0x0u);  // 005A63AD push 0x00
    Push(c, 0x0u);  // 005A63AF push 0x00
    Push(c, 0x0u);  // 005A63B1 push 0x00
    c.ecx = c.esp + 0x120u;  // 005A63B3 lea ecx, [esp+0x120]
    Push(c, 0xD786B4Cu);  // 005A63BA push 0xD786B4C
    Push(c, c.ecx);  // 005A63BF push ecx
    W32(c.esp + 0x56Cu, 0x52u);  // 005A63C0 mov dword ptr [esp+0x56C], 0x52
    CallAt(c, R32(0x9221C4u), 0x005A63D1);  // 005A63CB call [0x009221C4]
    c.esi = R32(0x921E54u);  // 005A63D1 mov esi, [0x00921E54]
    c.esi = c.esi + 0x964u;  // 005A63D7 add esi, 0x964
    c.edi = c.eax;  // 005A63DD mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005A63DF mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 005A63E2 add esp, 0x14
    if (c.eax <= 0x4u) {  // 005A63E8 jnbe 0x005A63F5
        Push(c, 0x8u);  // 005A63EA push 0x08
        Push(c, 0x5u);  // 005A63EC push 0x05
        c.ecx = c.esi;  // 005A63EE mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A63F5);  // 005A63F0 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A63F5 mov eax, [esi]
    c.eax = c.eax + 0x10u;  // 005A63F7 add eax, 0x10
    W32(c.eax, c.edi);  // 005A63FA mov [eax], edi
    c.ecx = c.esp + 0x114u;  // 005A63FC lea ecx, [esp+0x114]
    W32(c.esp + 0x558u, c.ebx);  // 005A6403 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A640F);  // 005A640A call 0x0011D640
    Push(c, 0x807938u);  // 005A640F push 0x807938
    c.ecx = c.esp + 0x24u;  // 005A6414 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x005A641D);  // 005A6418 call 0x0011EB50
    Push(c, 0x0u);  // 005A641D push 0x00
    Push(c, 0x0u);  // 005A641F push 0x00
    Push(c, 0x0u);  // 005A6421 push 0x00
    c.edx = c.esp + 0x2Cu;  // 005A6423 lea edx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 005A6427 push 0xD786B4C
    Push(c, c.edx);  // 005A642C push edx
    W32(c.esp + 0x56Cu, 0x53u);  // 005A642D mov dword ptr [esp+0x56C], 0x53
    CallAt(c, R32(0x9221C4u), 0x005A643E);  // 005A6438 call [0x009221C4]
    c.esi = R32(0x921E54u);  // 005A643E mov esi, [0x00921E54]
    c.esi = c.esi + 0x964u;  // 005A6444 add esi, 0x964
    c.edi = c.eax;  // 005A644A mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005A644C mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 005A644F add esp, 0x14
    if (c.eax <= 0x5u) {  // 005A6455 jnbe 0x005A6462
        Push(c, 0x9u);  // 005A6457 push 0x09
        Push(c, 0x6u);  // 005A6459 push 0x06
        c.ecx = c.esi;  // 005A645B mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A6462);  // 005A645D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A6462 mov eax, [esi]
    c.eax = c.eax + 0x14u;  // 005A6464 add eax, 0x14
    W32(c.eax, c.edi);  // 005A6467 mov [eax], edi
    c.ecx = c.esp + 0x20u;  // 005A6469 lea ecx, [esp+0x20]
    W32(c.esp + 0x558u, c.ebx);  // 005A646D mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A6479);  // 005A6474 call 0x0011D640
    Push(c, 0x807928u);  // 005A6479 push 0x807928
    c.ecx = c.esp + 0x2Cu;  // 005A647E lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x005A6487);  // 005A6482 call 0x0011EB50
    Push(c, 0x0u);  // 005A6487 push 0x00
    Push(c, 0x0u);  // 005A6489 push 0x00
    Push(c, 0x0u);  // 005A648B push 0x00
    c.eax = c.esp + 0x34u;  // 005A648D lea eax, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 005A6491 push 0xD786B4C
    Push(c, c.eax);  // 005A6496 push eax
    W32(c.esp + 0x56Cu, 0x54u);  // 005A6497 mov dword ptr [esp+0x56C], 0x54
    CallAt(c, R32(0x9221C4u), 0x005A64A8);  // 005A64A2 call [0x009221C4]
    c.esi = R32(0x921E54u);  // 005A64A8 mov esi, [0x00921E54]
    c.esi = c.esi + 0x964u;  // 005A64AE add esi, 0x964
    c.edi = c.eax;  // 005A64B4 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005A64B6 mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 005A64B9 add esp, 0x14
    if (c.eax <= 0x6u) {  // 005A64BF jnbe 0x005A64CC
        Push(c, 0xAu);  // 005A64C1 push 0x0A
        Push(c, 0x7u);  // 005A64C3 push 0x07
        c.ecx = c.esi;  // 005A64C5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A64CC);  // 005A64C7 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A64CC mov eax, [esi]
    c.eax = c.eax + 0x18u;  // 005A64CE add eax, 0x18
    W32(c.eax, c.edi);  // 005A64D1 mov [eax], edi
    c.ecx = c.esp + 0x28u;  // 005A64D3 lea ecx, [esp+0x28]
    W32(c.esp + 0x558u, c.ebx);  // 005A64D7 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A64E3);  // 005A64DE call 0x0011D640
    Push(c, 0x807918u);  // 005A64E3 push 0x807918
    c.ecx = c.esp + 0x34u;  // 005A64E8 lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x005A64F1);  // 005A64EC call 0x0011EB50
    Push(c, 0x0u);  // 005A64F1 push 0x00
    Push(c, 0x0u);  // 005A64F3 push 0x00
    Push(c, 0x0u);  // 005A64F5 push 0x00
    c.ecx = c.esp + 0x3Cu;  // 005A64F7 lea ecx, [esp+0x3C]
    Push(c, 0xD786B4Cu);  // 005A64FB push 0xD786B4C
    Push(c, c.ecx);  // 005A6500 push ecx
    W32(c.esp + 0x56Cu, 0x55u);  // 005A6501 mov dword ptr [esp+0x56C], 0x55
    CallAt(c, R32(0x9221C4u), 0x005A6512);  // 005A650C call [0x009221C4]
    c.esi = R32(0x921E54u);  // 005A6512 mov esi, [0x00921E54]
    c.esi = c.esi + 0x964u;  // 005A6518 add esi, 0x964
    c.edi = c.eax;  // 005A651E mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005A6520 mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 005A6523 add esp, 0x14
    if (c.eax <= 0x7u) {  // 005A6529 jnbe 0x005A6536
        Push(c, 0xBu);  // 005A652B push 0x0B
        Push(c, 0x8u);  // 005A652D push 0x08
        c.ecx = c.esi;  // 005A652F mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A6536);  // 005A6531 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A6536 mov eax, [esi]
    c.eax = c.eax + 0x1Cu;  // 005A6538 add eax, 0x1C
    W32(c.eax, c.edi);  // 005A653B mov [eax], edi
    c.ecx = c.esp + 0x30u;  // 005A653D lea ecx, [esp+0x30]
    W32(c.esp + 0x558u, c.ebx);  // 005A6541 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A654D);  // 005A6548 call 0x0011D640
    Push(c, 0x807908u);  // 005A654D push 0x807908
    c.ecx = c.esp + 0x3Cu;  // 005A6552 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x005A655B);  // 005A6556 call 0x0011EB50
    Push(c, 0x0u);  // 005A655B push 0x00
    Push(c, 0x0u);  // 005A655D push 0x00
    Push(c, 0x0u);  // 005A655F push 0x00
    c.edx = c.esp + 0x44u;  // 005A6561 lea edx, [esp+0x44]
    Push(c, 0xD786B4Cu);  // 005A6565 push 0xD786B4C
    Push(c, c.edx);  // 005A656A push edx
    W32(c.esp + 0x56Cu, 0x56u);  // 005A656B mov dword ptr [esp+0x56C], 0x56
    CallAt(c, R32(0x9221C4u), 0x005A657C);  // 005A6576 call [0x009221C4]
    c.esi = R32(0x921E54u);  // 005A657C mov esi, [0x00921E54]
    c.esi = c.esi + 0x964u;  // 005A6582 add esi, 0x964
    c.edi = c.eax;  // 005A6588 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005A658A mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 005A658D add esp, 0x14
    if (c.eax <= 0x8u) {  // 005A6593 jnbe 0x005A65A0
        Push(c, 0xCu);  // 005A6595 push 0x0C
        Push(c, 0x9u);  // 005A6597 push 0x09
        c.ecx = c.esi;  // 005A6599 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A65A0);  // 005A659B call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A65A0 mov eax, [esi]
    c.eax = c.eax + 0x20u;  // 005A65A2 add eax, 0x20
    W32(c.eax, c.edi);  // 005A65A5 mov [eax], edi
    c.ecx = c.esp + 0x38u;  // 005A65A7 lea ecx, [esp+0x38]
    W32(c.esp + 0x558u, c.ebx);  // 005A65AB mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A65B7);  // 005A65B2 call 0x0011D640
    Push(c, 0x8078F8u);  // 005A65B7 push 0x8078F8
    c.ecx = c.esp + 0x44u;  // 005A65BC lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x005A65C5);  // 005A65C0 call 0x0011EB50
    Push(c, 0x0u);  // 005A65C5 push 0x00
    Push(c, 0x0u);  // 005A65C7 push 0x00
    Push(c, 0x0u);  // 005A65C9 push 0x00
    c.eax = c.esp + 0x4Cu;  // 005A65CB lea eax, [esp+0x4C]
    Push(c, 0xD786B4Cu);  // 005A65CF push 0xD786B4C
    Push(c, c.eax);  // 005A65D4 push eax
    W32(c.esp + 0x56Cu, 0x57u);  // 005A65D5 mov dword ptr [esp+0x56C], 0x57
    CallAt(c, R32(0x9221C4u), 0x005A65E6);  // 005A65E0 call [0x009221C4]
    c.esi = R32(0x921E54u);  // 005A65E6 mov esi, [0x00921E54]
    c.esi = c.esi + 0x964u;  // 005A65EC add esi, 0x964
    c.edi = c.eax;  // 005A65F2 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005A65F4 mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 005A65F7 add esp, 0x14
    if (c.eax <= 0x9u) {  // 005A65FD jnbe 0x005A660A
        Push(c, 0xDu);  // 005A65FF push 0x0D
        Push(c, 0xAu);  // 005A6601 push 0x0A
        c.ecx = c.esi;  // 005A6603 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A660A);  // 005A6605 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A660A mov eax, [esi]
    c.eax = c.eax + 0x24u;  // 005A660C add eax, 0x24
    W32(c.eax, c.edi);  // 005A660F mov [eax], edi
    c.ecx = c.esp + 0x40u;  // 005A6611 lea ecx, [esp+0x40]
    W32(c.esp + 0x558u, c.ebx);  // 005A6615 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A6621);  // 005A661C call 0x0011D640
    c.eax = R32(0x921E54u);  // 005A6621 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x96Cu);  // 005A6626 mov ecx, [eax+0x96C]
    c.edx = 0u;  // 005A662C xor edx, edx
    c.esi = 0u;  // 005A662E xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 005A6632 setnle dl
    c.ecx = c.edx;  // 005A6635 mov ecx, edx
    if (c.ecx == 0) goto loc_005A66A3;  // 005A6639 jz 0x005A66A3
    goto loc_005A6640;  // 005A663B jmp 0x005A6640
loc_005A6640:
    c.ecx = R32(c.eax + 0x96Cu);  // 005A6640 mov ecx, [eax+0x96C]
    ua = c.esi; ub = c.ecx;
    c.edi = c.eax + 0x964u;  // 005A6648 lea edi, [eax+0x964]
    c.edx = c.esi * 4;  // 005A664E lea edx, [esi*4]
    c.ebp = c.edx;  // 005A6655 mov ebp, edx
    if (ua < ub) {  // 005A6657 jnb 0x005A665F
        c.ecx = R32(c.edi);  // 005A6659 mov ecx, [edi]
        c.ecx = c.ecx + c.edx;  // 005A665B add ecx, edx
        goto loc_005A6677;  // 005A665D jmp 0x005A6677
    }
    c.eax = c.esi + 0x1u;  // 005A665F lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005A6662 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005A6665 push ecx
    Push(c, c.eax);  // 005A6666 push eax
    c.ecx = c.edi;  // 005A6667 mov ecx, edi
    CallAt(c, 0x00015A90, 0x005A666E);  // 005A6669 call 0x00015A90
    c.ecx = R32(c.edi);  // 005A666E mov ecx, [edi]
    c.eax = R32(0x921E54u);  // 005A6670 mov eax, [0x00921E54]
    c.ecx = c.ecx + c.ebp;  // 005A6675 add ecx, ebp
loc_005A6677:
    c.eax = R32(c.eax + 0xA20u);  // 005A6677 mov eax, [eax+0xA20]
    c.ecx = R32(c.ecx);  // 005A667D mov ecx, [ecx]
    Push(c, c.eax);  // 005A667F push eax
    Push(c, c.ecx);  // 005A6680 push ecx
    CallAt(c, R32(0x9224FCu), 0x005A6687);  // 005A6681 call [0x009224FC]
    c.eax = R32(0x921E54u);  // 005A6687 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x96Cu);  // 005A668C mov ecx, [eax+0x96C]
    c.esp = c.esp + 0x8u;  // 005A6692 add esp, 0x08
    c.edx = 0u;  // 005A6695 xor edx, edx
    c.esi = c.esi + 1u;  // 005A6697 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005A669A setl dl
    c.ecx = c.edx;  // 005A669D mov ecx, edx
    if (c.ecx != 0) goto loc_005A6640;  // 005A66A1 jnz 0x005A6640
loc_005A66A3:
    c.ecx = R32(c.eax + 0xDBCu);  // 005A66A3 mov ecx, [eax+0xDBC]
    c.edx = 0u;  // 005A66A9 xor edx, edx
    c.esi = 0u;  // 005A66AB xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 005A66AF setnle dl
    c.ecx = c.edx;  // 005A66B2 mov ecx, edx
    if (c.ecx == 0) goto loc_005A68C4;  // 005A66B6 jz 0x005A68C4
    c.ebp = 0x5925B0u;  // 005A66BC mov ebp, 0x5925B0
loc_005A66C1:
    if (c.esi == 0xAu) {  // 005A66C4 jnz 0x005A67EF
        LoadSS(c, 0, R32(0x83EE38u));  // 005A66CA movss xmm0, dword ptr [0x0083EE38]
        W32(c.esp + 0x394u, c.xmm[0].u[0]);  // 005A66D2 movss [esp+0x394], xmm0
        c.xmm[0] = X86Xmm{};  // 005A66DB xorps xmm0, xmm0
        W32(c.esp + 0x398u, c.xmm[0].u[0]);  // 005A66DE movss [esp+0x398], xmm0
        LoadSS(c, 0, R32(0x83ED10u));  // 005A66E7 movss xmm0, dword ptr [0x0083ED10]
        c.edi = c.eax + 0xDB4u;  // 005A66EF lea edi, [eax+0xDB4]
        W32(c.esp + 0x39Cu, c.xmm[0].u[0]);  // 005A66F5 movss [esp+0x39C], xmm0
        if (R32(c.edi + 0x8u) <= c.esi) {  // 005A6701 jnbe 0x005A670E
            Push(c, 0xEu);  // 005A6703 push 0x0E
            Push(c, 0xBu);  // 005A6705 push 0x0B
            c.ecx = c.edi;  // 005A6707 mov ecx, edi
            CallAt(c, 0x00015A90, 0x005A670E);  // 005A6709 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 005A670E mov eax, [edi]
        c.eax = c.eax + 0x28u;  // 005A6710 add eax, 0x28
        c.eax = R32(c.eax);  // 005A6713 mov eax, [eax]
        Push(c, c.eax);  // 005A6715 push eax
        c.ecx = c.esp + 0x518u;  // 005A6716 lea ecx, [esp+0x518]
        Push(c, c.ecx);  // 005A671D push ecx
        CallAt(c, R32(0x922B20u), 0x005A6724);  // 005A671E call [0x00922B20]
        c.edx = R32(c.eax);  // 005A6724 mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 005A6726 mov ecx, [eax+0x04]
        c.edi = R32(0x921E54u);  // 005A6729 mov edi, [0x00921E54]
        W32(c.esp + 0x38Cu, c.edx);  // 005A672F mov [esp+0x38C], edx
        c.edx = R32(c.eax + 0x8u);  // 005A6736 mov edx, [eax+0x08]
        LoadSS(c, 2, R32(c.esp + 0x38Cu));  // 005A6739 movss xmm2, dword ptr [esp+0x38C]
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x39Cu));  // 005A6742 addss xmm2, [esp+0x39C]
        W32(c.esp + 0x390u, c.ecx);  // 005A674B mov [esp+0x390], ecx
        LoadSS(c, 1, R32(c.esp + 0x390u));  // 005A6752 movss xmm1, dword ptr [esp+0x390]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x3A0u));  // 005A675B addss xmm1, [esp+0x3A0]
        W32(c.esp + 0x394u, c.edx);  // 005A6764 mov [esp+0x394], edx
        LoadSS(c, 0, R32(c.esp + 0x394u));  // 005A676B movss xmm0, dword ptr [esp+0x394]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3A4u));  // 005A6774 addss xmm0, [esp+0x3A4]
        c.edi = c.edi + 0xDB4u;  // 005A677D add edi, 0xDB4
        W32(c.esp + 0x3ACu, c.xmm[2].u[0]);  // 005A6783 movss [esp+0x3AC], xmm2
        W32(c.esp + 0x3B0u, c.xmm[1].u[0]);  // 005A678C movss [esp+0x3B0], xmm1
        W32(c.esp + 0x3B4u, c.xmm[0].u[0]);  // 005A6795 movss [esp+0x3B4], xmm0
        c.eax = R32(c.edi + 0x8u);  // 005A679E mov eax, [edi+0x08]
        c.esp = c.esp + 0x8u;  // 005A67A1 add esp, 0x08
        if (c.esi >= c.eax) {  // 005A67A6 jb 0x005A67B7
            c.ecx = c.esi + 0x4u;  // 005A67A8 lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 005A67AB push ecx
            c.edx = c.esi + 0x1u;  // 005A67AC lea edx, [esi+0x01]
            Push(c, c.edx);  // 005A67AF push edx
            c.ecx = c.edi;  // 005A67B0 mov ecx, edi
            CallAt(c, 0x00015A90, 0x005A67B7);  // 005A67B2 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 005A67B7 mov eax, [edi]
        c.edx = R32(c.esp + 0x3A4u);  // 005A67B9 mov edx, [esp+0x3A4]
        c.esp = c.esp - 0xCu;  // 005A67C0 sub esp, 0x0C
        c.ecx = c.esp;  // 005A67C3 mov ecx, esp
        W32(c.ecx, c.edx);  // 005A67C5 mov [ecx], edx
        c.edx = R32(c.esp + 0x3B4u);  // 005A67C7 mov edx, [esp+0x3B4]
        W32(c.ecx + 0x4u, c.edx);  // 005A67CE mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x3B8u);  // 005A67D1 mov edx, [esp+0x3B8]
        c.eax = c.eax + c.esi * 4;  // 005A67D8 lea eax, [eax+esi*4]
        W32(c.ecx + 0x8u, c.edx);  // 005A67DB mov [ecx+0x08], edx
        c.eax = R32(c.eax);  // 005A67DE mov eax, [eax]
        Push(c, c.eax);  // 005A67E0 push eax
        CallAt(c, R32(0x922B24u), 0x005A67E7);  // 005A67E1 call [0x00922B24]
        c.eax = R32(0x921E54u);  // 005A67E7 mov eax, [0x00921E54]
        c.esp = c.esp + 0x10u;  // 005A67EC add esp, 0x10
    }
    c.ecx = R32(c.eax + 0xDBCu);  // 005A67EF mov ecx, [eax+0xDBC]
    ua = c.esi; ub = c.ecx;
    c.edi = c.eax + 0xDB4u;  // 005A67F7 lea edi, [eax+0xDB4]
    if (ua >= ub) {  // 005A67FD jb 0x005A6813
        c.edx = c.esi + 0x4u;  // 005A67FF lea edx, [esi+0x04]
        Push(c, c.edx);  // 005A6802 push edx
        c.eax = c.esi + 0x1u;  // 005A6803 lea eax, [esi+0x01]
        Push(c, c.eax);  // 005A6806 push eax
        c.ecx = c.edi;  // 005A6807 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A680E);  // 005A6809 call 0x00015A90
        c.eax = R32(0x921E54u);  // 005A680E mov eax, [0x00921E54]
    }
    c.ecx = R32(c.edi);  // 005A6813 mov ecx, [edi]
    c.eax = R32(c.eax + 0xA20u);  // 005A6815 mov eax, [eax+0xA20]
    c.ecx = c.ecx + c.esi * 4;  // 005A681B lea ecx, [ecx+esi*4]
    c.ecx = R32(c.ecx);  // 005A681E mov ecx, [ecx]
    Push(c, c.eax);  // 005A6820 push eax
    Push(c, c.ecx);  // 005A6821 push ecx
    CallAt(c, R32(0x9224FCu), 0x005A6828);  // 005A6822 call [0x009224FC]
    c.eax = 0u;  // 005A6828 xor eax, eax
    c.esp = c.esp + 0x8u;  // 005A682A add esp, 0x08
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0xAu)) ? 1u : 0u);  // 005A6830 setl al
    if (c.eax == 0) goto loc_005A68A7;  // 005A6835 jz 0x005A68A7
    c.edi = R32(0x921E54u);  // 005A6837 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xDBCu);  // 005A683D mov eax, [edi+0xDBC]
    c.edi = c.edi + 0xDB4u;  // 005A6843 add edi, 0xDB4
    if (c.esi >= c.eax) {  // 005A684B jb 0x005A685C
        c.eax = c.esi + 0x4u;  // 005A684D lea eax, [esi+0x04]
        Push(c, c.eax);  // 005A6850 push eax
        c.ecx = c.esi + 0x1u;  // 005A6851 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 005A6854 push ecx
        c.ecx = c.edi;  // 005A6855 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A685C);  // 005A6857 call 0x00015A90
    }
    c.edx = R32(c.edi);  // 005A685C mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005A685E lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 005A6861 mov eax, [eax]
    Push(c, 0xCu);  // 005A6863 push 0x0C
    W32(c.esp + 0x4Cu, c.eax);  // 005A6865 mov [esp+0x4C], eax
    CallAt(c, R32(0x922928u), 0x005A686F);  // 005A6869 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A686F add esp, 0x04
    if (c.eax != 0) {  // 005A6874 jz 0x005A688E
        W32(c.eax, 0x7F48D4u);  // 005A6876 mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A687C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 005A6882 mov [eax+0x04], ebp
        c.ecx = R32(c.esp + 0x48u);  // 005A6885 mov ecx, [esp+0x48]
        W32(c.eax + 0x8u, c.ecx);  // 005A6889 mov [eax+0x08], ecx
        goto loc_005A6890;  // 005A688C jmp 0x005A6890
    }
    c.eax = 0u;  // 005A688E xor eax, eax
loc_005A6890:
    c.edx = R32(c.esp + 0x48u);  // 005A6890 mov edx, [esp+0x48]
    Push(c, 0x0u);  // 005A6894 push 0x00
    Push(c, c.eax);  // 005A6896 push eax
    Push(c, c.edx);  // 005A6897 push edx
    Push(c, 0x0u);  // 005A6898 push 0x00
    Push(c, 0x0u);  // 005A689A push 0x00
    Push(c, 0x0u);  // 005A689C push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A68A4);  // 005A689E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005A68A4 add esp, 0x18
loc_005A68A7:
    c.eax = R32(0x921E54u);  // 005A68A7 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xDBCu);  // 005A68AC mov ecx, [eax+0xDBC]
    c.edx = 0u;  // 005A68B2 xor edx, edx
    c.esi = c.esi + 1u;  // 005A68B4 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005A68B7 setl dl
    c.ecx = c.edx;  // 005A68BA mov ecx, edx
    if (c.ecx != 0) goto loc_005A66C1;  // 005A68BE jnz 0x005A66C1
loc_005A68C4:
    c.eax = R32(c.eax + 0xA20u);  // 005A68C4 mov eax, [eax+0xA20]
    Push(c, c.eax);  // 005A68CA push eax
    c.ecx = c.esp + 0x530u;  // 005A68CB lea ecx, [esp+0x530]
    Push(c, c.ecx);  // 005A68D2 push ecx
    CallAt(c, R32(0x922B20u), 0x005A68D9);  // 005A68D3 call [0x00922B20]
    c.edx = R32(0x921E54u);  // 005A68D9 mov edx, [0x00921E54]
    c.esi = R32(c.eax);  // 005A68DF mov esi, [eax]
    c.edi = R32(c.eax + 0x4u);  // 005A68E1 mov edi, [eax+0x04]
    c.ebp = R32(c.eax + 0x8u);  // 005A68E4 mov ebp, [eax+0x08]
    c.esp = c.esp + 0x4u;  // 005A68E7 add esp, 0x04
    W32(c.esp + 0x14u, c.esp);  // 005A68EA mov [esp+0x14], esp
    c.ecx = R32(c.edx + 0xA20u);  // 005A68EE mov ecx, [edx+0xA20]
    c.eax = c.esp;  // 005A68F4 mov eax, esp
    W32(c.eax, c.ecx);  // 005A68F6 mov [eax], ecx
    CallAt(c, 0x0056BC50, 0x005A68FD);  // 005A68F8 call 0x0056BC50
    c.esp = c.esp + 0x4u;  // 005A68FD add esp, 0x04
    W32(c.eax, c.esi);  // 005A6900 mov [eax], esi
    W32(c.eax + 0x4u, c.edi);  // 005A6902 mov [eax+0x04], edi
    Push(c, 0x8372E4u);  // 005A6905 push 0x8372E4
    c.ecx = c.esp + 0x54u;  // 005A690A lea ecx, [esp+0x54]
    W32(c.eax + 0x8u, c.ebp);  // 005A690E mov [eax+0x08], ebp
    CallAt(c, 0x0011EB50, 0x005A6916);  // 005A6911 call 0x0011EB50
    LoadSS(c, 0, R32(0x8078F4u));  // 005A6916 movss xmm0, dword ptr [0x008078F4]
    W32(c.esp + 0x408u, c.xmm[0].u[0]);  // 005A691E movss [esp+0x408], xmm0
    LoadSS(c, 0, R32(0x83F180u));  // 005A6927 movss xmm0, dword ptr [0x0083F180]
    Push(c, 0x0u);  // 005A692F push 0x00
    c.edx = c.esp + 0x40Cu;  // 005A6931 lea edx, [esp+0x40C]
    Push(c, c.edx);  // 005A6938 push edx
    c.eax = c.esp + 0x58u;  // 005A6939 lea eax, [esp+0x58]
    W32(c.esp + 0x414u, c.xmm[0].u[0]);  // 005A693D movss [esp+0x414], xmm0
    LoadSS(c, 0, R32(0x83ECCCu));  // 005A6946 movss xmm0, dword ptr [0x0083ECCC]
    Push(c, c.eax);  // 005A694E push eax
    W32(c.esp + 0x564u, 0x58u);  // 005A694F mov dword ptr [esp+0x564], 0x58
    W32(c.esp + 0x41Cu, c.xmm[0].u[0]);  // 005A695A movss [esp+0x41C], xmm0
    CallAt(c, R32(0x9222F0u), 0x005A6969);  // 005A6963 call [0x009222F0]
    c.ecx = R32(0x921E54u);  // 005A6969 mov ecx, [0x00921E54]
    W32(c.ecx + 0x890u, c.eax);  // 005A696F mov [ecx+0x890], eax
    c.esp = c.esp + 0xCu;  // 005A6975 add esp, 0x0C
    c.ecx = c.esp + 0x50u;  // 005A6978 lea ecx, [esp+0x50]
    W32(c.esp + 0x558u, c.ebx);  // 005A697C mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A6988);  // 005A6983 call 0x0011D640
    Push(c, 0x8372E4u);  // 005A6988 push 0x8372E4
    c.ecx = c.esp + 0x5Cu;  // 005A698D lea ecx, [esp+0x5C]
    CallAt(c, 0x0011EB50, 0x005A6996);  // 005A6991 call 0x0011EB50
    LoadSS(c, 0, R32(0x8078F4u));  // 005A6996 movss xmm0, dword ptr [0x008078F4]
    W32(c.esp + 0x414u, c.xmm[0].u[0]);  // 005A699E movss [esp+0x414], xmm0
    LoadSS(c, 0, R32(0x83F180u));  // 005A69A7 movss xmm0, dword ptr [0x0083F180]
    Push(c, 0x0u);  // 005A69AF push 0x00
    c.edx = c.esp + 0x418u;  // 005A69B1 lea edx, [esp+0x418]
    Push(c, c.edx);  // 005A69B8 push edx
    c.eax = c.esp + 0x60u;  // 005A69B9 lea eax, [esp+0x60]
    W32(c.esp + 0x420u, c.xmm[0].u[0]);  // 005A69BD movss [esp+0x420], xmm0
    LoadSS(c, 0, R32(0x7BD0C8u));  // 005A69C6 movss xmm0, dword ptr [0x007BD0C8]
    Push(c, c.eax);  // 005A69CE push eax
    W32(c.esp + 0x564u, 0x59u);  // 005A69CF mov dword ptr [esp+0x564], 0x59
    W32(c.esp + 0x428u, c.xmm[0].u[0]);  // 005A69DA movss [esp+0x428], xmm0
    CallAt(c, R32(0x9222F0u), 0x005A69E9);  // 005A69E3 call [0x009222F0]
    c.ecx = R32(0x921E54u);  // 005A69E9 mov ecx, [0x00921E54]
    W32(c.ecx + 0xA30u, c.eax);  // 005A69EF mov [ecx+0xA30], eax
    c.esp = c.esp + 0xCu;  // 005A69F5 add esp, 0x0C
    c.ecx = c.esp + 0x58u;  // 005A69F8 lea ecx, [esp+0x58]
    W32(c.esp + 0x558u, c.ebx);  // 005A69FC mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A6A08);  // 005A6A03 call 0x0011D640
    LoadSS(c, 0, R32(0x83EFCCu));  // 005A6A08 movss xmm0, dword ptr [0x0083EFCC]
    W32(c.esp + 0x3B4u, c.xmm[0].u[0]);  // 005A6A10 movss [esp+0x3B4], xmm0
    LoadSS(c, 0, R32(0x83EB60u));  // 005A6A19 movss xmm0, dword ptr [0x0083EB60]
    c.eax = R32(c.esp + 0x3B4u);  // 005A6A21 mov eax, [esp+0x3B4]
    c.esp = c.esp - 0xCu;  // 005A6A28 sub esp, 0x0C
    c.edx = c.esp;  // 005A6A2B mov edx, esp
    W32(c.edx, c.eax);  // 005A6A2D mov [edx], eax
    W32(c.esp + 0x3C4u, c.xmm[0].u[0]);  // 005A6A2F movss [esp+0x3C4], xmm0
    c.ecx = R32(c.esp + 0x3C4u);  // 005A6A38 mov ecx, [esp+0x3C4]
    W32(c.esp + 0x3C8u, c.xmm[0].u[0]);  // 005A6A3F movss [esp+0x3C8], xmm0
    c.eax = R32(c.esp + 0x3C8u);  // 005A6A48 mov eax, [esp+0x3C8]
    W32(c.edx + 0x4u, c.ecx);  // 005A6A4F mov [edx+0x04], ecx
    c.ecx = R32(0x921E54u);  // 005A6A52 mov ecx, [0x00921E54]
    W32(c.edx + 0x8u, c.eax);  // 005A6A58 mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0x890u);  // 005A6A5B mov edx, [ecx+0x890]
    Push(c, c.edx);  // 005A6A61 push edx
    CallAt(c, R32(0x922BA4u), 0x005A6A68);  // 005A6A62 call [0x00922BA4]
    LoadSS(c, 0, R32(0x83EFCCu));  // 005A6A68 movss xmm0, dword ptr [0x0083EFCC]
    W32(c.esp + 0x3D4u, c.xmm[0].u[0]);  // 005A6A70 movss [esp+0x3D4], xmm0
    LoadSS(c, 0, R32(0x83EB60u));  // 005A6A79 movss xmm0, dword ptr [0x0083EB60]
    c.ecx = R32(c.esp + 0x3D4u);  // 005A6A81 mov ecx, [esp+0x3D4]
    c.esp = c.esp + 0x4u;  // 005A6A88 add esp, 0x04
    W32(c.esp + 0x3D4u, c.xmm[0].u[0]);  // 005A6A8B movss [esp+0x3D4], xmm0
    c.edx = R32(c.esp + 0x3D4u);  // 005A6A94 mov edx, [esp+0x3D4]
    c.eax = c.esp;  // 005A6A9B mov eax, esp
    W32(c.eax, c.ecx);  // 005A6A9D mov [eax], ecx
    W32(c.esp + 0x3D8u, c.xmm[0].u[0]);  // 005A6A9F movss [esp+0x3D8], xmm0
    c.ecx = R32(c.esp + 0x3D8u);  // 005A6AA8 mov ecx, [esp+0x3D8]
    W32(c.eax + 0x4u, c.edx);  // 005A6AAF mov [eax+0x04], edx
    c.edx = R32(0x921E54u);  // 005A6AB2 mov edx, [0x00921E54]
    W32(c.eax + 0x8u, c.ecx);  // 005A6AB8 mov [eax+0x08], ecx
    c.eax = R32(c.edx + 0xA30u);  // 005A6ABB mov eax, [edx+0xA30]
    Push(c, c.eax);  // 005A6AC1 push eax
    CallAt(c, R32(0x922BA4u), 0x005A6AC8);  // 005A6AC2 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 005A6AC8 add esp, 0x10
    Push(c, 0x8078E0u);  // 005A6ACB push 0x8078E0
    c.ecx = c.esp + 0x64u;  // 005A6AD0 lea ecx, [esp+0x64]
    CallAt(c, 0x0011EB50, 0x005A6AD9);  // 005A6AD4 call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 005A6AD9 mov ecx, [0x00921E54]
    Push(c, 0x0u);  // 005A6ADF push 0x00
    c.edx = c.esp + 0x64u;  // 005A6AE1 lea edx, [esp+0x64]
    W32(c.esp + 0x55Cu, 0x5Au);  // 005A6AE5 mov dword ptr [esp+0x55C], 0x5A
    c.eax = R32(c.ecx + 0x890u);  // 005A6AF0 mov eax, [ecx+0x890]
    Push(c, c.edx);  // 005A6AF6 push edx
    Push(c, c.eax);  // 005A6AF7 push eax
    CallAt(c, R32(0x922548u), 0x005A6AFE);  // 005A6AF8 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005A6AFE add esp, 0x0C
    c.ecx = c.esp + 0x60u;  // 005A6B01 lea ecx, [esp+0x60]
    W32(c.esp + 0x558u, c.ebx);  // 005A6B05 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A6B11);  // 005A6B0C call 0x0011D640
    Push(c, 0x8078E0u);  // 005A6B11 push 0x8078E0
    c.ecx = c.esp + 0x6Cu;  // 005A6B16 lea ecx, [esp+0x6C]
    CallAt(c, 0x0011EB50, 0x005A6B1F);  // 005A6B1A call 0x0011EB50
    c.eax = R32(0x921E54u);  // 005A6B1F mov eax, [0x00921E54]
    Push(c, 0x0u);  // 005A6B24 push 0x00
    c.ecx = c.esp + 0x6Cu;  // 005A6B26 lea ecx, [esp+0x6C]
    W32(c.esp + 0x55Cu, 0x5Bu);  // 005A6B2A mov dword ptr [esp+0x55C], 0x5B
    c.eax = R32(c.eax + 0xA30u);  // 005A6B35 mov eax, [eax+0xA30]
    Push(c, c.ecx);  // 005A6B3B push ecx
    Push(c, c.eax);  // 005A6B3C push eax
    CallAt(c, R32(0x922548u), 0x005A6B43);  // 005A6B3D call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005A6B43 add esp, 0x0C
    c.ecx = c.esp + 0x68u;  // 005A6B46 lea ecx, [esp+0x68]
    W32(c.esp + 0x558u, c.ebx);  // 005A6B4A mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A6B56);  // 005A6B51 call 0x0011D640
    c.edx = R32(0x921E54u);  // 005A6B56 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0x890u);  // 005A6B5C mov eax, [edx+0x890]
    Push(c, 0x258u);  // 005A6B62 push 0x258
    Push(c, c.eax);  // 005A6B67 push eax
    CallAt(c, R32(0x922B8Cu), 0x005A6B6E);  // 005A6B68 call [0x00922B8C]
    c.ecx = R32(0x921E54u);  // 005A6B6E mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xA30u);  // 005A6B74 mov edx, [ecx+0xA30]
    Push(c, 0x258u);  // 005A6B7A push 0x258
    Push(c, c.edx);  // 005A6B7F push edx
    CallAt(c, R32(0x922B8Cu), 0x005A6B86);  // 005A6B80 call [0x00922B8C]
    c.eax = R32(0x921E54u);  // 005A6B86 mov eax, [0x00921E54]
    c.esp = c.esp + 0x10u;  // 005A6B8B add esp, 0x10
    if (c.eax != 0) {  // 005A6B90 jz 0x005A6B97
        c.eax = c.eax + 0x4u;  // 005A6B92 add eax, 0x04
        goto loc_005A6B99;  // 005A6B95 jmp 0x005A6B99
    }
    c.eax = 0u;  // 005A6B97 xor eax, eax
loc_005A6B99:
    c.eax = R32(c.eax);  // 005A6B99 mov eax, [eax]
    Push(c, 0xCu);  // 005A6B9B push 0x0C
    W32(c.esp + 0x74u, c.eax);  // 005A6B9D mov [esp+0x74], eax
    CallAt(c, R32(0x922928u), 0x005A6BA7);  // 005A6BA1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A6BA7 add esp, 0x04
    if (c.eax != 0) {  // 005A6BAC jz 0x005A6BCA
        W32(c.eax, 0x7F48D4u);  // 005A6BAE mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A6BB4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5744F0u);  // 005A6BBA mov dword ptr [eax+0x04], 0x5744F0
        c.ecx = R32(c.esp + 0x70u);  // 005A6BC1 mov ecx, [esp+0x70]
        W32(c.eax + 0x8u, c.ecx);  // 005A6BC5 mov [eax+0x08], ecx
        goto loc_005A6BCC;  // 005A6BC8 jmp 0x005A6BCC
    }
    c.eax = 0u;  // 005A6BCA xor eax, eax
loc_005A6BCC:
    c.edx = R32(c.esp + 0x70u);  // 005A6BCC mov edx, [esp+0x70]
    Push(c, 0x0u);  // 005A6BD0 push 0x00
    Push(c, c.eax);  // 005A6BD2 push eax
    Push(c, c.edx);  // 005A6BD3 push edx
    Push(c, 0x0u);  // 005A6BD4 push 0x00
    Push(c, 0x0u);  // 005A6BD6 push 0x00
    Push(c, 0x0u);  // 005A6BD8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A6BE0);  // 005A6BDA call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005A6BE0 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x890u);  // 005A6BE5 mov ecx, [eax+0x890]
    Push(c, c.ecx);  // 005A6BEB push ecx
    CallAt(c, R32(0x922214u), 0x005A6BF2);  // 005A6BEC call [0x00922214]
    c.esp = c.esp + 0x1Cu;  // 005A6BF2 add esp, 0x1C
    if (c.eax != 0) {  // 005A6BF7 jz 0x005A6C15
        c.eax = R32(0x921E54u);  // 005A6BF9 mov eax, [0x00921E54]
        c.ecx = R32(c.eax + 0xA20u);  // 005A6BFE mov ecx, [eax+0xA20]
        c.eax = R32(c.eax + 0x890u);  // 005A6C04 mov eax, [eax+0x890]
        Push(c, c.ecx);  // 005A6C0A push ecx
        Push(c, c.eax);  // 005A6C0B push eax
        CallAt(c, R32(0x9224FCu), 0x005A6C12);  // 005A6C0C call [0x009224FC]
        c.esp = c.esp + 0x8u;  // 005A6C12 add esp, 0x08
    }
    c.edx = R32(0x921E54u);  // 005A6C15 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xA30u);  // 005A6C1B mov eax, [edx+0xA30]
    Push(c, c.eax);  // 005A6C21 push eax
    CallAt(c, R32(0x922214u), 0x005A6C28);  // 005A6C22 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 005A6C28 add esp, 0x04
    if (c.eax != 0) {  // 005A6C2D jz 0x005A6C4B
        c.eax = R32(0x921E54u);  // 005A6C2F mov eax, [0x00921E54]
        c.ecx = R32(c.eax + 0xA20u);  // 005A6C34 mov ecx, [eax+0xA20]
        c.eax = R32(c.eax + 0xA30u);  // 005A6C3A mov eax, [eax+0xA30]
        Push(c, c.ecx);  // 005A6C40 push ecx
        Push(c, c.eax);  // 005A6C41 push eax
        CallAt(c, R32(0x9224FCu), 0x005A6C48);  // 005A6C42 call [0x009224FC]
        c.esp = c.esp + 0x8u;  // 005A6C48 add esp, 0x08
    }
    Push(c, 0x8078D0u);  // 005A6C4B push 0x8078D0
    c.ecx = c.esp + 0x7Cu;  // 005A6C50 lea ecx, [esp+0x7C]
    CallAt(c, 0x0011EB50, 0x005A6C59);  // 005A6C54 call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 005A6C59 mov ecx, [0x00921E54]
    Push(c, 0x0u);  // 005A6C5F push 0x00
    c.ecx = c.ecx + 0xAB4u;  // 005A6C61 add ecx, 0xAB4
    Push(c, c.ecx);  // 005A6C67 push ecx
    c.eax = 0x2D36ED4Eu;  // 005A6C68 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005A6C6D push eax
    c.edx = c.esp + 0x84u;  // 005A6C6E lea edx, [esp+0x84]
    Push(c, c.edx);  // 005A6C75 push edx
    W32(c.esp + 0x568u, 0x5Cu);  // 005A6C76 mov dword ptr [esp+0x568], 0x5C
    CallAt(c, 0x0011F5D0, 0x005A6C86);  // 005A6C81 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005A6C86 add esp, 0x10
    c.ecx = c.esp + 0x78u;  // 005A6C89 lea ecx, [esp+0x78]
    W32(c.esp + 0x558u, c.ebx);  // 005A6C8D mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A6C99);  // 005A6C94 call 0x0011D640
    c.eax = R32(0x921E54u);  // 005A6C99 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xABCu);  // 005A6C9E mov ecx, [eax+0xABC]
    c.edx = 0u;  // 005A6CA4 xor edx, edx
    c.esi = 0u;  // 005A6CA6 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 005A6CAA setnle dl
    c.ecx = c.edx;  // 005A6CAD mov ecx, edx
    if (c.ecx == 0) goto loc_005A6D5D;  // 005A6CB1 jz 0x005A6D5D
    goto loc_005A6CC0;  // 005A6CB7 jmp 0x005A6CC0
loc_005A6CC0:
    c.edi = c.eax + 0xAB4u;  // 005A6CC0 lea edi, [eax+0xAB4]
    ua = c.esi; ub = R32(c.edi + 0x8u);
    c.ecx = c.esi * 4;  // 005A6CC9 lea ecx, [esi*4]
    c.ebp = c.ecx;  // 005A6CD0 mov ebp, ecx
    if (ua < ub) {  // 005A6CD2 jnb 0x005A6CDA
        c.eax = R32(c.edi);  // 005A6CD4 mov eax, [edi]
        c.eax = c.eax + c.ecx;  // 005A6CD6 add eax, ecx
        goto loc_005A6CED;  // 005A6CD8 jmp 0x005A6CED
    }
    c.eax = c.esi + 0x1u;  // 005A6CDA lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005A6CDD lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005A6CE0 push ecx
    Push(c, c.eax);  // 005A6CE1 push eax
    c.ecx = c.edi;  // 005A6CE2 mov ecx, edi
    CallAt(c, 0x00015A90, 0x005A6CE9);  // 005A6CE4 call 0x00015A90
    c.eax = R32(c.edi);  // 005A6CE9 mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 005A6CEB add eax, ebp
loc_005A6CED:
    c.edx = R32(c.eax);  // 005A6CED mov edx, [eax]
    Push(c, 0xCu);  // 005A6CEF push 0x0C
    W32(c.esp + 0x84u, c.edx);  // 005A6CF1 mov [esp+0x84], edx
    CallAt(c, R32(0x922928u), 0x005A6CFE);  // 005A6CF8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A6CFE add esp, 0x04
    if (c.eax != 0) {  // 005A6D03 jz 0x005A6D24
        W32(c.eax, 0x7F48D4u);  // 005A6D05 mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A6D0B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x575220u);  // 005A6D11 mov dword ptr [eax+0x04], 0x575220
        c.ecx = R32(c.esp + 0x80u);  // 005A6D18 mov ecx, [esp+0x80]
        W32(c.eax + 0x8u, c.ecx);  // 005A6D1F mov [eax+0x08], ecx
        goto loc_005A6D26;  // 005A6D22 jmp 0x005A6D26
    }
    c.eax = 0u;  // 005A6D24 xor eax, eax
loc_005A6D26:
    c.edx = R32(c.esp + 0x80u);  // 005A6D26 mov edx, [esp+0x80]
    Push(c, 0x0u);  // 005A6D2D push 0x00
    Push(c, c.eax);  // 005A6D2F push eax
    Push(c, c.edx);  // 005A6D30 push edx
    Push(c, 0x0u);  // 005A6D31 push 0x00
    Push(c, 0x0u);  // 005A6D33 push 0x00
    Push(c, 0x0u);  // 005A6D35 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A6D3D);  // 005A6D37 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005A6D3D mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xABCu);  // 005A6D42 mov ecx, [eax+0xABC]
    c.esp = c.esp + 0x18u;  // 005A6D48 add esp, 0x18
    c.edx = 0u;  // 005A6D4B xor edx, edx
    c.esi = c.esi + 1u;  // 005A6D4D inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005A6D50 setl dl
    c.ecx = c.edx;  // 005A6D53 mov ecx, edx
    if (c.ecx != 0) goto loc_005A6CC0;  // 005A6D57 jnz 0x005A6CC0
loc_005A6D5D:
    Push(c, 0x8078C0u);  // 005A6D5D push 0x8078C0
    c.ecx = c.esp + 0x8Cu;  // 005A6D62 lea ecx, [esp+0x8C]
    CallAt(c, 0x0011EB50, 0x005A6D6E);  // 005A6D69 call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 005A6D6E mov ecx, [0x00921E54]
    Push(c, 0x0u);  // 005A6D74 push 0x00
    c.ecx = c.ecx + 0xB5Cu;  // 005A6D76 add ecx, 0xB5C
    Push(c, c.ecx);  // 005A6D7C push ecx
    c.eax = 0x2D36ED4Eu;  // 005A6D7D mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005A6D82 push eax
    c.edx = c.esp + 0x94u;  // 005A6D83 lea edx, [esp+0x94]
    Push(c, c.edx);  // 005A6D8A push edx
    W32(c.esp + 0x568u, 0x5Du);  // 005A6D8B mov dword ptr [esp+0x568], 0x5D
    CallAt(c, 0x0011F5D0, 0x005A6D9B);  // 005A6D96 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005A6D9B add esp, 0x10
    c.ecx = c.esp + 0x88u;  // 005A6D9E lea ecx, [esp+0x88]
    W32(c.esp + 0x558u, c.ebx);  // 005A6DA5 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A6DB1);  // 005A6DAC call 0x0011D640
    c.eax = R32(0x921E54u);  // 005A6DB1 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xB64u);  // 005A6DB6 mov ecx, [eax+0xB64]
    c.edx = 0u;  // 005A6DBC xor edx, edx
    c.esi = 0u;  // 005A6DBE xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 005A6DC2 setnle dl
    c.ecx = c.edx;  // 005A6DC5 mov ecx, edx
    if (c.ecx == 0) goto loc_005A6E79;  // 005A6DC9 jz 0x005A6E79
    c.ebx = 0x5753D0u;  // 005A6DCF mov ebx, 0x5753D0
    goto loc_005A6DE0;  // 005A6DD4 jmp 0x005A6DE0
loc_005A6DE0:
    c.edi = c.eax + 0xB5Cu;  // 005A6DE0 lea edi, [eax+0xB5C]
    ua = c.esi; ub = R32(c.edi + 0x8u);
    c.ecx = c.esi * 4;  // 005A6DE9 lea ecx, [esi*4]
    c.ebp = c.ecx;  // 005A6DF0 mov ebp, ecx
    if (ua < ub) {  // 005A6DF2 jnb 0x005A6DFA
        c.eax = R32(c.edi);  // 005A6DF4 mov eax, [edi]
        c.eax = c.eax + c.ecx;  // 005A6DF6 add eax, ecx
        goto loc_005A6E0D;  // 005A6DF8 jmp 0x005A6E0D
    }
    c.eax = c.esi + 0x1u;  // 005A6DFA lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005A6DFD lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005A6E00 push ecx
    Push(c, c.eax);  // 005A6E01 push eax
    c.ecx = c.edi;  // 005A6E02 mov ecx, edi
    CallAt(c, 0x00015A90, 0x005A6E09);  // 005A6E04 call 0x00015A90
    c.eax = R32(c.edi);  // 005A6E09 mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 005A6E0B add eax, ebp
loc_005A6E0D:
    c.edx = R32(c.eax);  // 005A6E0D mov edx, [eax]
    Push(c, 0xCu);  // 005A6E0F push 0x0C
    W32(c.esp + 0x94u, c.edx);  // 005A6E11 mov [esp+0x94], edx
    CallAt(c, R32(0x922928u), 0x005A6E1E);  // 005A6E18 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A6E1E add esp, 0x04
    if (c.eax != 0) {  // 005A6E23 jz 0x005A6E40
        W32(c.eax, 0x7F48D4u);  // 005A6E25 mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A6E2B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 005A6E31 mov [eax+0x04], ebx
        c.ecx = R32(c.esp + 0x90u);  // 005A6E34 mov ecx, [esp+0x90]
        W32(c.eax + 0x8u, c.ecx);  // 005A6E3B mov [eax+0x08], ecx
        goto loc_005A6E42;  // 005A6E3E jmp 0x005A6E42
    }
    c.eax = 0u;  // 005A6E40 xor eax, eax
loc_005A6E42:
    c.edx = R32(c.esp + 0x90u);  // 005A6E42 mov edx, [esp+0x90]
    Push(c, 0x0u);  // 005A6E49 push 0x00
    Push(c, c.eax);  // 005A6E4B push eax
    Push(c, c.edx);  // 005A6E4C push edx
    Push(c, 0x0u);  // 005A6E4D push 0x00
    Push(c, 0x0u);  // 005A6E4F push 0x00
    Push(c, 0x0u);  // 005A6E51 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A6E59);  // 005A6E53 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005A6E59 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xB64u);  // 005A6E5E mov ecx, [eax+0xB64]
    c.esp = c.esp + 0x18u;  // 005A6E64 add esp, 0x18
    c.edx = 0u;  // 005A6E67 xor edx, edx
    c.esi = c.esi + 1u;  // 005A6E69 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005A6E6C setl dl
    c.ecx = c.edx;  // 005A6E6F mov ecx, edx
    if (c.ecx != 0) goto loc_005A6DE0;  // 005A6E73 jnz 0x005A6DE0
loc_005A6E79:
    Push(c, 0x8078B8u);  // 005A6E79 push 0x8078B8
    c.ecx = c.esp + 0x314u;  // 005A6E7E lea ecx, [esp+0x314]
    CallAt(c, 0x0011EB50, 0x005A6E8A);  // 005A6E85 call 0x0011EB50
    Push(c, 0x0u);  // 005A6E8A push 0x00
    Push(c, 0x0u);  // 005A6E8C push 0x00
    Push(c, 0x0u);  // 005A6E8E push 0x00
    Push(c, 0xD786B4Cu);  // 005A6E90 push 0xD786B4C
    Push(c, c.eax);  // 005A6E95 push eax
    W32(c.esp + 0x56Cu, 0x5Eu);  // 005A6E96 mov dword ptr [esp+0x56C], 0x5E
    CallAt(c, R32(0x9221C4u), 0x005A6EA7);  // 005A6EA1 call [0x009221C4]
    c.esi = R32(0x921E54u);  // 005A6EA7 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A6EAD add esi, 0xCFC
    c.edi = c.eax;  // 005A6EB3 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005A6EB5 mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 005A6EB8 add esp, 0x14
    ua = c.eax;
    c.ebp = 0x4u;  // 005A6EBD mov ebp, 0x04
    if (int32_t(ua) == 0) {  // 005A6EC2 jnbe 0x005A6ECE
        Push(c, c.ebp);  // 005A6EC4 push ebp
        Push(c, 0x1u);  // 005A6EC5 push 0x01
        c.ecx = c.esi;  // 005A6EC7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A6ECE);  // 005A6EC9 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A6ECE mov esi, [esi]
    W32(c.esi, c.edi);  // 005A6ED0 mov [esi], edi
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 005A6ED2 or ebx, 0xFFFFFFFF
    c.ecx = c.esp + 0x310u;  // 005A6ED5 lea ecx, [esp+0x310]
    W32(c.esp + 0x558u, c.ebx);  // 005A6EDC mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A6EE8);  // 005A6EE3 call 0x0011D640
    Push(c, 0x8078B0u);  // 005A6EE8 push 0x8078B0
    c.ecx = c.esp + 0x364u;  // 005A6EED lea ecx, [esp+0x364]
    CallAt(c, 0x0011EB50, 0x005A6EF9);  // 005A6EF4 call 0x0011EB50
    Push(c, 0x0u);  // 005A6EF9 push 0x00
    Push(c, 0x0u);  // 005A6EFB push 0x00
    Push(c, 0x0u);  // 005A6EFD push 0x00
    Push(c, 0xD786B4Cu);  // 005A6EFF push 0xD786B4C
    Push(c, c.eax);  // 005A6F04 push eax
    W32(c.esp + 0x56Cu, 0x5Fu);  // 005A6F05 mov dword ptr [esp+0x56C], 0x5F
    CallAt(c, R32(0x9221C4u), 0x005A6F16);  // 005A6F10 call [0x009221C4]
    c.esi = R32(0x921E54u);  // 005A6F16 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A6F1C add esi, 0xCFC
    c.edi = c.eax;  // 005A6F22 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005A6F24 mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 005A6F27 add esp, 0x14
    if (c.eax <= 0x1u) {  // 005A6F2D jnbe 0x005A6F3A
        Push(c, 0x5u);  // 005A6F2F push 0x05
        Push(c, 0x2u);  // 005A6F31 push 0x02
        c.ecx = c.esi;  // 005A6F33 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A6F3A);  // 005A6F35 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A6F3A mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 005A6F3C add eax, ebp
    W32(c.eax, c.edi);  // 005A6F3E mov [eax], edi
    c.ecx = c.esp + 0x360u;  // 005A6F40 lea ecx, [esp+0x360]
    W32(c.esp + 0x558u, c.ebx);  // 005A6F47 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A6F53);  // 005A6F4E call 0x0011D640
    Push(c, 0x8078A8u);  // 005A6F53 push 0x8078A8
    c.ecx = c.esp + 0x2D4u;  // 005A6F58 lea ecx, [esp+0x2D4]
    CallAt(c, 0x0011EB50, 0x005A6F64);  // 005A6F5F call 0x0011EB50
    Push(c, 0x0u);  // 005A6F64 push 0x00
    Push(c, 0x0u);  // 005A6F66 push 0x00
    Push(c, 0x0u);  // 005A6F68 push 0x00
    Push(c, 0xD786B4Cu);  // 005A6F6A push 0xD786B4C
    Push(c, c.eax);  // 005A6F6F push eax
    W32(c.esp + 0x56Cu, 0x60u);  // 005A6F70 mov dword ptr [esp+0x56C], 0x60
    CallAt(c, R32(0x9221C4u), 0x005A6F81);  // 005A6F7B call [0x009221C4]
    c.esi = R32(0x921E54u);  // 005A6F81 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A6F87 add esi, 0xCFC
    c.edi = c.eax;  // 005A6F8D mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005A6F8F mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 005A6F92 add esp, 0x14
    if (c.eax <= 0x2u) {  // 005A6F98 jnbe 0x005A6FA5
        Push(c, 0x6u);  // 005A6F9A push 0x06
        Push(c, 0x3u);  // 005A6F9C push 0x03
        c.ecx = c.esi;  // 005A6F9E mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A6FA5);  // 005A6FA0 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A6FA5 mov esi, [esi]
    c.esi = c.esi + 0x8u;  // 005A6FA7 add esi, 0x08
    W32(c.esi, c.edi);  // 005A6FAA mov [esi], edi
    c.ecx = c.esp + 0x2D0u;  // 005A6FAC lea ecx, [esp+0x2D0]
    W32(c.esp + 0x558u, c.ebx);  // 005A6FB3 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A6FBF);  // 005A6FBA call 0x0011D640
    Push(c, 0x80789Cu);  // 005A6FBF push 0x80789C
    c.ecx = c.esp + 0x3E8u;  // 005A6FC4 lea ecx, [esp+0x3E8]
    CallAt(c, 0x0011EB50, 0x005A6FD0);  // 005A6FCB call 0x0011EB50
    Push(c, 0x0u);  // 005A6FD0 push 0x00
    Push(c, 0x0u);  // 005A6FD2 push 0x00
    Push(c, 0x0u);  // 005A6FD4 push 0x00
    Push(c, 0xD786B4Cu);  // 005A6FD6 push 0xD786B4C
    Push(c, c.eax);  // 005A6FDB push eax
    W32(c.esp + 0x56Cu, 0x61u);  // 005A6FDC mov dword ptr [esp+0x56C], 0x61
    CallAt(c, R32(0x9221C4u), 0x005A6FED);  // 005A6FE7 call [0x009221C4]
    c.esi = R32(0x921E54u);  // 005A6FED mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A6FF3 add esi, 0xCFC
    c.edi = c.eax;  // 005A6FF9 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005A6FFB mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 005A6FFE add esp, 0x14
    if (c.eax <= 0x3u) {  // 005A7004 jnbe 0x005A7010
        Push(c, 0x7u);  // 005A7006 push 0x07
        Push(c, c.ebp);  // 005A7008 push ebp
        c.ecx = c.esi;  // 005A7009 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7010);  // 005A700B call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A7010 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 005A7012 add eax, 0x0C
    W32(c.eax, c.edi);  // 005A7015 mov [eax], edi
    c.ecx = c.esp + 0x3E4u;  // 005A7017 lea ecx, [esp+0x3E4]
    W32(c.esp + 0x558u, c.ebx);  // 005A701E mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A702A);  // 005A7025 call 0x0011D640
    Push(c, 0x807894u);  // 005A702A push 0x807894
    c.ecx = c.esp + 0x2DCu;  // 005A702F lea ecx, [esp+0x2DC]
    CallAt(c, 0x0011EB50, 0x005A703B);  // 005A7036 call 0x0011EB50
    Push(c, 0x0u);  // 005A703B push 0x00
    Push(c, 0x0u);  // 005A703D push 0x00
    Push(c, 0x0u);  // 005A703F push 0x00
    Push(c, 0xD786B4Cu);  // 005A7041 push 0xD786B4C
    Push(c, c.eax);  // 005A7046 push eax
    W32(c.esp + 0x56Cu, 0x62u);  // 005A7047 mov dword ptr [esp+0x56C], 0x62
    CallAt(c, R32(0x9221C4u), 0x005A7058);  // 005A7052 call [0x009221C4]
    c.esi = R32(0x921E54u);  // 005A7058 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A705E add esi, 0xCFC
    c.edi = c.eax;  // 005A7064 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005A7066 mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 005A7069 add esp, 0x14
    if (c.eax <= c.ebp) {  // 005A706E jnbe 0x005A707B
        Push(c, 0x8u);  // 005A7070 push 0x08
        Push(c, 0x5u);  // 005A7072 push 0x05
        c.ecx = c.esi;  // 005A7074 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A707B);  // 005A7076 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A707B mov eax, [esi]
    c.eax = c.eax + 0x10u;  // 005A707D add eax, 0x10
    W32(c.eax, c.edi);  // 005A7080 mov [eax], edi
    c.ecx = c.esp + 0x2D8u;  // 005A7082 lea ecx, [esp+0x2D8]
    W32(c.esp + 0x558u, c.ebx);  // 005A7089 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A7095);  // 005A7090 call 0x0011D640
    Push(c, 0x80746Cu);  // 005A7095 push 0x80746C
    c.ecx = c.esp + 0x374u;  // 005A709A lea ecx, [esp+0x374]
    CallAt(c, 0x0011EB50, 0x005A70A6);  // 005A70A1 call 0x0011EB50
    Push(c, 0x0u);  // 005A70A6 push 0x00
    Push(c, 0x0u);  // 005A70A8 push 0x00
    Push(c, 0x0u);  // 005A70AA push 0x00
    Push(c, 0xD786B4Cu);  // 005A70AC push 0xD786B4C
    Push(c, c.eax);  // 005A70B1 push eax
    W32(c.esp + 0x56Cu, 0x63u);  // 005A70B2 mov dword ptr [esp+0x56C], 0x63
    CallAt(c, R32(0x9221C4u), 0x005A70C3);  // 005A70BD call [0x009221C4]
    c.esi = R32(0x921E54u);  // 005A70C3 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A70C9 add esi, 0xCFC
    c.edi = c.eax;  // 005A70CF mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005A70D1 mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 005A70D4 add esp, 0x14
    if (c.eax <= 0x5u) {  // 005A70DA jnbe 0x005A70E7
        Push(c, 0x9u);  // 005A70DC push 0x09
        Push(c, 0x6u);  // 005A70DE push 0x06
        c.ecx = c.esi;  // 005A70E0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A70E7);  // 005A70E2 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A70E7 mov esi, [esi]
    c.esi = c.esi + 0x14u;  // 005A70E9 add esi, 0x14
    W32(c.esi, c.edi);  // 005A70EC mov [esi], edi
    c.ecx = c.esp + 0x370u;  // 005A70EE lea ecx, [esp+0x370]
    W32(c.esp + 0x558u, c.ebx);  // 005A70F5 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A7101);  // 005A70FC call 0x0011D640
    c.esi = R32(0x921E54u);  // 005A7101 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A7107 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A710D add esi, 0xCFC
    if (int32_t(c.eax) == 0) {  // 005A7115 jnbe 0x005A7121
        Push(c, c.ebp);  // 005A7117 push ebp
        Push(c, 0x1u);  // 005A7118 push 0x01
        c.ecx = c.esi;  // 005A711A mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7121);  // 005A711C call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A7121 mov esi, [esi]
    Push(c, 0x7F6000u);  // 005A7123 push 0x7F6000
    Push(c, c.ecx);  // 005A7128 push ecx
    W32(c.esp + 0x18u, c.esp);  // 005A7129 mov [esp+0x18], esp
    c.ecx = R32(c.esi);  // 005A712D mov ecx, [esi]
    c.eax = c.esp;  // 005A712F mov eax, esp
    W32(c.eax, c.ecx);  // 005A7131 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x005A7138);  // 005A7133 call 0x0011E750
    c.esi = R32(0x921E54u);  // 005A7138 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A713E mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A7144 add esi, 0xCFC
    c.esp = c.esp + 0x8u;  // 005A714A add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 005A714F jnbe 0x005A715B
        Push(c, c.ebp);  // 005A7151 push ebp
        Push(c, 0x1u);  // 005A7152 push 0x01
        c.ecx = c.esi;  // 005A7154 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A715B);  // 005A7156 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A715B mov esi, [esi]
    c.edx = R32(c.esi);  // 005A715D mov edx, [esi]
    Push(c, 0x5F5E0FFu);  // 005A715F push 0x5F5E0FF
    Push(c, c.edx);  // 005A7164 push edx
    CallAt(c, R32(0x922B94u), 0x005A716B);  // 005A7165 call [0x00922B94]
    c.esi = R32(0x921E54u);  // 005A716B mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A7171 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A7177 add esi, 0xCFC
    c.esp = c.esp + 0x8u;  // 005A717D add esp, 0x08
    if (c.eax <= 0x1u) {  // 005A7183 jnbe 0x005A7190
        Push(c, 0x5u);  // 005A7185 push 0x05
        Push(c, 0x2u);  // 005A7187 push 0x02
        c.ecx = c.esi;  // 005A7189 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7190);  // 005A718B call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A7190 mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 005A7192 add eax, ebp
    c.eax = R32(c.eax);  // 005A7194 mov eax, [eax]
    Push(c, 0x5F5E0FFu);  // 005A7196 push 0x5F5E0FF
    Push(c, c.eax);  // 005A719B push eax
    CallAt(c, R32(0x922B94u), 0x005A71A2);  // 005A719C call [0x00922B94]
    c.esi = R32(0x921E54u);  // 005A71A2 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A71A8 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A71AE add esi, 0xCFC
    c.esp = c.esp + 0x8u;  // 005A71B4 add esp, 0x08
    ua = c.eax; ub = 0x2u;
    c.edi = 0x3u;  // 005A71BA mov edi, 0x03
    if (ua <= ub) {  // 005A71BF jnbe 0x005A71CB
        Push(c, 0x6u);  // 005A71C1 push 0x06
        Push(c, c.edi);  // 005A71C3 push edi
        c.ecx = c.esi;  // 005A71C4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A71CB);  // 005A71C6 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A71CB mov eax, [esi]
    c.ecx = R32(c.eax + 0x8u);  // 005A71CD mov ecx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 005A71D0 add eax, 0x08
    Push(c, 0xFAu);  // 005A71D3 push 0xFA
    Push(c, c.ecx);  // 005A71D8 push ecx
    CallAt(c, R32(0x922B94u), 0x005A71DF);  // 005A71D9 call [0x00922B94]
    c.esi = R32(0x921E54u);  // 005A71DF mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A71E5 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A71EB add esi, 0xCFC
    c.esp = c.esp + 0x8u;  // 005A71F1 add esp, 0x08
    if (c.eax <= c.edi) {  // 005A71F6 jnbe 0x005A7202
        Push(c, 0x7u);  // 005A71F8 push 0x07
        Push(c, c.ebp);  // 005A71FA push ebp
        c.ecx = c.esi;  // 005A71FB mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7202);  // 005A71FD call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A7202 mov eax, [esi]
    c.edx = R32(c.eax + 0xCu);  // 005A7204 mov edx, [eax+0x0C]
    c.eax = c.eax + 0xCu;  // 005A7207 add eax, 0x0C
    Push(c, 0x5F5E0FFu);  // 005A720A push 0x5F5E0FF
    Push(c, c.edx);  // 005A720F push edx
    CallAt(c, R32(0x922B94u), 0x005A7216);  // 005A7210 call [0x00922B94]
    c.esi = R32(0x921E54u);  // 005A7216 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A721C mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A7222 add esi, 0xCFC
    c.esp = c.esp + 0x8u;  // 005A7228 add esp, 0x08
    if (c.eax <= c.ebp) {  // 005A722D jnbe 0x005A723A
        Push(c, 0x8u);  // 005A722F push 0x08
        Push(c, 0x5u);  // 005A7231 push 0x05
        c.ecx = c.esi;  // 005A7233 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A723A);  // 005A7235 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A723A mov eax, [esi]
    c.eax = c.eax + 0x10u;  // 005A723C add eax, 0x10
    c.eax = R32(c.eax);  // 005A723F mov eax, [eax]
    Push(c, 0x5F5E0FFu);  // 005A7241 push 0x5F5E0FF
    Push(c, c.eax);  // 005A7246 push eax
    CallAt(c, R32(0x922B94u), 0x005A724D);  // 005A7247 call [0x00922B94]
    c.esi = R32(0x921E54u);  // 005A724D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A7253 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A7259 add esi, 0xCFC
    c.esp = c.esp + 0x8u;  // 005A725F add esp, 0x08
    if (c.eax <= 0x5u) {  // 005A7265 jnbe 0x005A7272
        Push(c, 0x9u);  // 005A7267 push 0x09
        Push(c, 0x6u);  // 005A7269 push 0x06
        c.ecx = c.esi;  // 005A726B mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7272);  // 005A726D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A7272 mov eax, [esi]
    c.ecx = R32(c.eax + 0x14u);  // 005A7274 mov ecx, [eax+0x14]
    c.eax = c.eax + 0x14u;  // 005A7277 add eax, 0x14
    Push(c, 0xFAu);  // 005A727A push 0xFA
    Push(c, c.ecx);  // 005A727F push ecx
    CallAt(c, R32(0x922B94u), 0x005A7286);  // 005A7280 call [0x00922B94]
    c.esi = R32(0x921E54u);  // 005A7286 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A728C mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A7292 add esi, 0xCFC
    c.esp = c.esp + 0x8u;  // 005A7298 add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 005A729D jnbe 0x005A72A9
        Push(c, c.ebp);  // 005A729F push ebp
        Push(c, 0x1u);  // 005A72A0 push 0x01
        c.ecx = c.esi;  // 005A72A2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A72A9);  // 005A72A4 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A72A9 mov esi, [esi]
    c.eax = R32(c.esi);  // 005A72AB mov eax, [esi]
    Push(c, 0x0u);  // 005A72AD push 0x00
    Push(c, c.eax);  // 005A72AF push eax
    CallAt(c, R32(0x92255Cu), 0x005A72B6);  // 005A72B0 call [0x0092255C]
    c.esi = R32(0x921E54u);  // 005A72B6 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A72BC mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A72C2 add esi, 0xCFC
    c.esp = c.esp + 0x8u;  // 005A72C8 add esp, 0x08
    if (c.eax <= 0x1u) {  // 005A72CE jnbe 0x005A72DB
        Push(c, 0x5u);  // 005A72D0 push 0x05
        Push(c, 0x2u);  // 005A72D2 push 0x02
        c.ecx = c.esi;  // 005A72D4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A72DB);  // 005A72D6 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A72DB mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 005A72DD add eax, ebp
    c.eax = R32(c.eax);  // 005A72DF mov eax, [eax]
    Push(c, 0x0u);  // 005A72E1 push 0x00
    Push(c, c.eax);  // 005A72E3 push eax
    CallAt(c, R32(0x92255Cu), 0x005A72EA);  // 005A72E4 call [0x0092255C]
    c.esi = R32(0x921E54u);  // 005A72EA mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A72F0 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A72F6 add esi, 0xCFC
    c.esp = c.esp + 0x8u;  // 005A72FC add esp, 0x08
    if (c.eax <= c.edi) {  // 005A7301 jnbe 0x005A730D
        Push(c, 0x7u);  // 005A7303 push 0x07
        Push(c, c.ebp);  // 005A7305 push ebp
        c.ecx = c.esi;  // 005A7306 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A730D);  // 005A7308 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A730D mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 005A730F add eax, 0x0C
    c.eax = R32(c.eax);  // 005A7312 mov eax, [eax]
    Push(c, 0x0u);  // 005A7314 push 0x00
    Push(c, c.eax);  // 005A7316 push eax
    CallAt(c, R32(0x92255Cu), 0x005A731D);  // 005A7317 call [0x0092255C]
    c.esi = R32(0x921E54u);  // 005A731D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A7323 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A7329 add esi, 0xCFC
    c.esp = c.esp + 0x8u;  // 005A732F add esp, 0x08
    if (c.eax <= c.ebp) {  // 005A7334 jnbe 0x005A7341
        Push(c, 0x8u);  // 005A7336 push 0x08
        Push(c, 0x5u);  // 005A7338 push 0x05
        c.ecx = c.esi;  // 005A733A mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7341);  // 005A733C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A7341 mov eax, [esi]
    c.eax = c.eax + 0x10u;  // 005A7343 add eax, 0x10
    c.eax = R32(c.eax);  // 005A7346 mov eax, [eax]
    Push(c, 0x0u);  // 005A7348 push 0x00
    Push(c, c.eax);  // 005A734A push eax
    CallAt(c, R32(0x92255Cu), 0x005A7351);  // 005A734B call [0x0092255C]
    c.esp = c.esp + 0x8u;  // 005A7351 add esp, 0x08
    Push(c, 0x807888u);  // 005A7354 push 0x807888
    c.ecx = c.esp + 0x9Cu;  // 005A7359 lea ecx, [esp+0x9C]
    CallAt(c, 0x0011EB50, 0x005A7365);  // 005A7360 call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005A7365 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A736B add esi, 0xCFC
    W32(c.esp + 0x558u, 0x64u);  // 005A7371 mov dword ptr [esp+0x558], 0x64
    c.eax = R32(c.esi + 0x8u);  // 005A737C mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 005A7381 jnbe 0x005A738D
        Push(c, c.ebp);  // 005A7383 push ebp
        Push(c, 0x1u);  // 005A7384 push 0x01
        c.ecx = c.esi;  // 005A7386 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A738D);  // 005A7388 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A738D mov esi, [esi]
    Push(c, c.ecx);  // 005A738F push ecx
    c.edx = c.esp + 0x9Cu;  // 005A7390 lea edx, [esp+0x9C]
    c.ecx = c.esp;  // 005A7397 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005A7399 mov [esp+0x14], esp
    Push(c, c.edx);  // 005A739D push edx
    CallAt(c, 0x0011D5E0, 0x005A73A3);  // 005A739E call 0x0011D5E0
    c.eax = R32(c.esi);  // 005A73A3 mov eax, [esi]
    Push(c, c.eax);  // 005A73A5 push eax
    CallAt(c, R32(0x922C44u), 0x005A73AC);  // 005A73A6 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005A73AC add esp, 0x08
    c.ecx = c.esp + 0x98u;  // 005A73AF lea ecx, [esp+0x98]
    W32(c.esp + 0x558u, c.ebx);  // 005A73B6 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A73C2);  // 005A73BD call 0x0011D640
    Push(c, 0x80787Cu);  // 005A73C2 push 0x80787C
    c.ecx = c.esp + 0xA4u;  // 005A73C7 lea ecx, [esp+0xA4]
    CallAt(c, 0x0011EB50, 0x005A73D3);  // 005A73CE call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005A73D3 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A73D9 add esi, 0xCFC
    W32(c.esp + 0x558u, 0x65u);  // 005A73DF mov dword ptr [esp+0x558], 0x65
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 005A73EE jnbe 0x005A73FB
        Push(c, 0x5u);  // 005A73F0 push 0x05
        Push(c, 0x2u);  // 005A73F2 push 0x02
        c.ecx = c.esi;  // 005A73F4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A73FB);  // 005A73F6 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A73FB mov esi, [esi]
    Push(c, c.ecx);  // 005A73FD push ecx
    c.edx = c.esp + 0xA4u;  // 005A73FE lea edx, [esp+0xA4]
    c.ecx = c.esp;  // 005A7405 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005A7407 mov [esp+0x14], esp
    Push(c, c.edx);  // 005A740B push edx
    c.esi = c.esi + c.ebp;  // 005A740C add esi, ebp
    CallAt(c, 0x0011D5E0, 0x005A7413);  // 005A740E call 0x0011D5E0
    c.eax = R32(c.esi);  // 005A7413 mov eax, [esi]
    Push(c, c.eax);  // 005A7415 push eax
    CallAt(c, R32(0x922C44u), 0x005A741C);  // 005A7416 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005A741C add esp, 0x08
    c.ecx = c.esp + 0xA0u;  // 005A741F lea ecx, [esp+0xA0]
    W32(c.esp + 0x558u, c.ebx);  // 005A7426 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A7432);  // 005A742D call 0x0011D640
    Push(c, 0x807870u);  // 005A7432 push 0x807870
    c.ecx = c.esp + 0xACu;  // 005A7437 lea ecx, [esp+0xAC]
    CallAt(c, 0x0011EB50, 0x005A7443);  // 005A743E call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005A7443 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A7449 add esi, 0xCFC
    W32(c.esp + 0x558u, 0x66u);  // 005A744F mov dword ptr [esp+0x558], 0x66
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 005A745E jnbe 0x005A746A
        Push(c, 0x6u);  // 005A7460 push 0x06
        Push(c, c.edi);  // 005A7462 push edi
        c.ecx = c.esi;  // 005A7463 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A746A);  // 005A7465 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A746A mov esi, [esi]
    Push(c, c.ecx);  // 005A746C push ecx
    c.edx = c.esp + 0xACu;  // 005A746D lea edx, [esp+0xAC]
    c.ecx = c.esp;  // 005A7474 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005A7476 mov [esp+0x14], esp
    Push(c, c.edx);  // 005A747A push edx
    c.esi = c.esi + 0x8u;  // 005A747B add esi, 0x08
    CallAt(c, 0x0011D5E0, 0x005A7483);  // 005A747E call 0x0011D5E0
    c.eax = R32(c.esi);  // 005A7483 mov eax, [esi]
    Push(c, c.eax);  // 005A7485 push eax
    CallAt(c, R32(0x922C44u), 0x005A748C);  // 005A7486 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005A748C add esp, 0x08
    c.ecx = c.esp + 0xA8u;  // 005A748F lea ecx, [esp+0xA8]
    W32(c.esp + 0x558u, c.ebx);  // 005A7496 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A74A2);  // 005A749D call 0x0011D640
    Push(c, 0x807860u);  // 005A74A2 push 0x807860
    c.ecx = c.esp + 0xB4u;  // 005A74A7 lea ecx, [esp+0xB4]
    CallAt(c, 0x0011EB50, 0x005A74B3);  // 005A74AE call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005A74B3 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A74B9 add esi, 0xCFC
    W32(c.esp + 0x558u, 0x67u);  // 005A74BF mov dword ptr [esp+0x558], 0x67
    if (R32(c.esi + 0x8u) <= c.edi) {  // 005A74CD jnbe 0x005A74D9
        Push(c, 0x7u);  // 005A74CF push 0x07
        Push(c, c.ebp);  // 005A74D1 push ebp
        c.ecx = c.esi;  // 005A74D2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A74D9);  // 005A74D4 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A74D9 mov esi, [esi]
    Push(c, c.ecx);  // 005A74DB push ecx
    c.edx = c.esp + 0xB4u;  // 005A74DC lea edx, [esp+0xB4]
    c.ecx = c.esp;  // 005A74E3 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005A74E5 mov [esp+0x14], esp
    Push(c, c.edx);  // 005A74E9 push edx
    c.esi = c.esi + 0xCu;  // 005A74EA add esi, 0x0C
    CallAt(c, 0x0011D5E0, 0x005A74F2);  // 005A74ED call 0x0011D5E0
    c.eax = R32(c.esi);  // 005A74F2 mov eax, [esi]
    Push(c, c.eax);  // 005A74F4 push eax
    CallAt(c, R32(0x922C44u), 0x005A74FB);  // 005A74F5 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005A74FB add esp, 0x08
    c.ecx = c.esp + 0xB0u;  // 005A74FE lea ecx, [esp+0xB0]
    W32(c.esp + 0x558u, c.ebx);  // 005A7505 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A7511);  // 005A750C call 0x0011D640
    Push(c, 0x807850u);  // 005A7511 push 0x807850
    c.ecx = c.esp + 0xBCu;  // 005A7516 lea ecx, [esp+0xBC]
    CallAt(c, 0x0011EB50, 0x005A7522);  // 005A751D call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005A7522 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A7528 add esi, 0xCFC
    W32(c.esp + 0x558u, 0x68u);  // 005A752E mov dword ptr [esp+0x558], 0x68
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 005A753C jnbe 0x005A7549
        Push(c, 0x8u);  // 005A753E push 0x08
        Push(c, 0x5u);  // 005A7540 push 0x05
        c.ecx = c.esi;  // 005A7542 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7549);  // 005A7544 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A7549 mov esi, [esi]
    Push(c, c.ecx);  // 005A754B push ecx
    c.edx = c.esp + 0xBCu;  // 005A754C lea edx, [esp+0xBC]
    c.ecx = c.esp;  // 005A7553 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005A7555 mov [esp+0x14], esp
    Push(c, c.edx);  // 005A7559 push edx
    c.esi = c.esi + 0x10u;  // 005A755A add esi, 0x10
    CallAt(c, 0x0011D5E0, 0x005A7562);  // 005A755D call 0x0011D5E0
    c.eax = R32(c.esi);  // 005A7562 mov eax, [esi]
    Push(c, c.eax);  // 005A7564 push eax
    CallAt(c, R32(0x922C44u), 0x005A756B);  // 005A7565 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005A756B add esp, 0x08
    c.ecx = c.esp + 0xB8u;  // 005A756E lea ecx, [esp+0xB8]
    W32(c.esp + 0x558u, c.ebx);  // 005A7575 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A7581);  // 005A757C call 0x0011D640
    Push(c, 0x807840u);  // 005A7581 push 0x807840
    c.ecx = c.esp + 0xC4u;  // 005A7586 lea ecx, [esp+0xC4]
    CallAt(c, 0x0011EB50, 0x005A7592);  // 005A758D call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005A7592 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A7598 add esi, 0xCFC
    W32(c.esp + 0x558u, 0x69u);  // 005A759E mov dword ptr [esp+0x558], 0x69
    if (R32(c.esi + 0x8u) <= 0x5u) {  // 005A75AD jnbe 0x005A75BA
        Push(c, 0x9u);  // 005A75AF push 0x09
        Push(c, 0x6u);  // 005A75B1 push 0x06
        c.ecx = c.esi;  // 005A75B3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A75BA);  // 005A75B5 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A75BA mov esi, [esi]
    Push(c, c.ecx);  // 005A75BC push ecx
    c.edx = c.esp + 0xC4u;  // 005A75BD lea edx, [esp+0xC4]
    c.ecx = c.esp;  // 005A75C4 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005A75C6 mov [esp+0x14], esp
    Push(c, c.edx);  // 005A75CA push edx
    c.esi = c.esi + 0x14u;  // 005A75CB add esi, 0x14
    CallAt(c, 0x0011D5E0, 0x005A75D3);  // 005A75CE call 0x0011D5E0
    c.eax = R32(c.esi);  // 005A75D3 mov eax, [esi]
    Push(c, c.eax);  // 005A75D5 push eax
    CallAt(c, R32(0x922C44u), 0x005A75DC);  // 005A75D6 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005A75DC add esp, 0x08
    c.ecx = c.esp + 0xC0u;  // 005A75DF lea ecx, [esp+0xC0]
    W32(c.esp + 0x558u, c.ebx);  // 005A75E6 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A75F2);  // 005A75ED call 0x0011D640
    Push(c, 0x807834u);  // 005A75F2 push 0x807834
    c.ecx = c.esp + 0xCCu;  // 005A75F7 lea ecx, [esp+0xCC]
    CallAt(c, 0x0011EB50, 0x005A7603);  // 005A75FE call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005A7603 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A7609 add esi, 0xCFC
    W32(c.esp + 0x558u, 0x6Au);  // 005A760F mov dword ptr [esp+0x558], 0x6A
    c.eax = R32(c.esi + 0x8u);  // 005A761A mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 005A761F jnbe 0x005A762B
        Push(c, c.ebp);  // 005A7621 push ebp
        Push(c, 0x1u);  // 005A7622 push 0x01
        c.ecx = c.esi;  // 005A7624 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A762B);  // 005A7626 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A762B mov esi, [esi]
    Push(c, c.ecx);  // 005A762D push ecx
    c.edx = c.esp + 0xCCu;  // 005A762E lea edx, [esp+0xCC]
    c.ecx = c.esp;  // 005A7635 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005A7637 mov [esp+0x14], esp
    Push(c, c.edx);  // 005A763B push edx
    CallAt(c, 0x0011D5E0, 0x005A7641);  // 005A763C call 0x0011D5E0
    c.eax = R32(c.esi);  // 005A7641 mov eax, [esi]
    Push(c, c.eax);  // 005A7643 push eax
    CallAt(c, R32(0x922D2Cu), 0x005A764A);  // 005A7644 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 005A764A add esp, 0x08
    c.ecx = c.esp + 0xC8u;  // 005A764D lea ecx, [esp+0xC8]
    W32(c.esp + 0x558u, c.ebx);  // 005A7654 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A7660);  // 005A765B call 0x0011D640
    Push(c, 0x807828u);  // 005A7660 push 0x807828
    c.ecx = c.esp + 0xD4u;  // 005A7665 lea ecx, [esp+0xD4]
    CallAt(c, 0x0011EB50, 0x005A7671);  // 005A766C call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005A7671 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A7677 add esi, 0xCFC
    W32(c.esp + 0x558u, 0x6Bu);  // 005A767D mov dword ptr [esp+0x558], 0x6B
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 005A768C jnbe 0x005A7699
        Push(c, 0x5u);  // 005A768E push 0x05
        Push(c, 0x2u);  // 005A7690 push 0x02
        c.ecx = c.esi;  // 005A7692 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7699);  // 005A7694 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A7699 mov esi, [esi]
    Push(c, c.ecx);  // 005A769B push ecx
    c.edx = c.esp + 0xD4u;  // 005A769C lea edx, [esp+0xD4]
    c.ecx = c.esp;  // 005A76A3 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005A76A5 mov [esp+0x14], esp
    Push(c, c.edx);  // 005A76A9 push edx
    c.esi = c.esi + c.ebp;  // 005A76AA add esi, ebp
    CallAt(c, 0x0011D5E0, 0x005A76B1);  // 005A76AC call 0x0011D5E0
    c.eax = R32(c.esi);  // 005A76B1 mov eax, [esi]
    Push(c, c.eax);  // 005A76B3 push eax
    CallAt(c, R32(0x922D2Cu), 0x005A76BA);  // 005A76B4 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 005A76BA add esp, 0x08
    c.ecx = c.esp + 0xD0u;  // 005A76BD lea ecx, [esp+0xD0]
    W32(c.esp + 0x558u, c.ebx);  // 005A76C4 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A76D0);  // 005A76CB call 0x0011D640
    Push(c, 0x807818u);  // 005A76D0 push 0x807818
    c.ecx = c.esp + 0xDCu;  // 005A76D5 lea ecx, [esp+0xDC]
    CallAt(c, 0x0011EB50, 0x005A76E1);  // 005A76DC call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005A76E1 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A76E7 add esi, 0xCFC
    W32(c.esp + 0x558u, 0x6Cu);  // 005A76ED mov dword ptr [esp+0x558], 0x6C
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 005A76FC jnbe 0x005A7708
        Push(c, 0x6u);  // 005A76FE push 0x06
        Push(c, c.edi);  // 005A7700 push edi
        c.ecx = c.esi;  // 005A7701 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7708);  // 005A7703 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A7708 mov esi, [esi]
    Push(c, c.ecx);  // 005A770A push ecx
    c.edx = c.esp + 0xDCu;  // 005A770B lea edx, [esp+0xDC]
    c.ecx = c.esp;  // 005A7712 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005A7714 mov [esp+0x14], esp
    Push(c, c.edx);  // 005A7718 push edx
    c.esi = c.esi + 0x8u;  // 005A7719 add esi, 0x08
    CallAt(c, 0x0011D5E0, 0x005A7721);  // 005A771C call 0x0011D5E0
    c.eax = R32(c.esi);  // 005A7721 mov eax, [esi]
    Push(c, c.eax);  // 005A7723 push eax
    CallAt(c, R32(0x922D2Cu), 0x005A772A);  // 005A7724 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 005A772A add esp, 0x08
    c.ecx = c.esp + 0xD8u;  // 005A772D lea ecx, [esp+0xD8]
    W32(c.esp + 0x558u, c.ebx);  // 005A7734 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A7740);  // 005A773B call 0x0011D640
    Push(c, 0x807808u);  // 005A7740 push 0x807808
    c.ecx = c.esp + 0xE4u;  // 005A7745 lea ecx, [esp+0xE4]
    CallAt(c, 0x0011EB50, 0x005A7751);  // 005A774C call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005A7751 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A7757 add esi, 0xCFC
    W32(c.esp + 0x558u, 0x6Du);  // 005A775D mov dword ptr [esp+0x558], 0x6D
    if (R32(c.esi + 0x8u) <= c.edi) {  // 005A776B jnbe 0x005A7777
        Push(c, 0x7u);  // 005A776D push 0x07
        Push(c, c.ebp);  // 005A776F push ebp
        c.ecx = c.esi;  // 005A7770 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7777);  // 005A7772 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A7777 mov esi, [esi]
    Push(c, c.ecx);  // 005A7779 push ecx
    c.edx = c.esp + 0xE4u;  // 005A777A lea edx, [esp+0xE4]
    c.ecx = c.esp;  // 005A7781 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005A7783 mov [esp+0x14], esp
    Push(c, c.edx);  // 005A7787 push edx
    c.esi = c.esi + 0xCu;  // 005A7788 add esi, 0x0C
    CallAt(c, 0x0011D5E0, 0x005A7790);  // 005A778B call 0x0011D5E0
    c.eax = R32(c.esi);  // 005A7790 mov eax, [esi]
    Push(c, c.eax);  // 005A7792 push eax
    CallAt(c, R32(0x922D2Cu), 0x005A7799);  // 005A7793 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 005A7799 add esp, 0x08
    c.ecx = c.esp + 0xE0u;  // 005A779C lea ecx, [esp+0xE0]
    W32(c.esp + 0x558u, c.ebx);  // 005A77A3 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A77AF);  // 005A77AA call 0x0011D640
    Push(c, 0x8077FCu);  // 005A77AF push 0x8077FC
    c.ecx = c.esp + 0xECu;  // 005A77B4 lea ecx, [esp+0xEC]
    CallAt(c, 0x0011EB50, 0x005A77C0);  // 005A77BB call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005A77C0 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A77C6 add esi, 0xCFC
    W32(c.esp + 0x558u, 0x6Eu);  // 005A77CC mov dword ptr [esp+0x558], 0x6E
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 005A77DA jnbe 0x005A77E7
        Push(c, 0x8u);  // 005A77DC push 0x08
        Push(c, 0x5u);  // 005A77DE push 0x05
        c.ecx = c.esi;  // 005A77E0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A77E7);  // 005A77E2 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A77E7 mov esi, [esi]
    Push(c, c.ecx);  // 005A77E9 push ecx
    c.edx = c.esp + 0xECu;  // 005A77EA lea edx, [esp+0xEC]
    c.ecx = c.esp;  // 005A77F1 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005A77F3 mov [esp+0x14], esp
    Push(c, c.edx);  // 005A77F7 push edx
    c.esi = c.esi + 0x10u;  // 005A77F8 add esi, 0x10
    CallAt(c, 0x0011D5E0, 0x005A7800);  // 005A77FB call 0x0011D5E0
    c.eax = R32(c.esi);  // 005A7800 mov eax, [esi]
    Push(c, c.eax);  // 005A7802 push eax
    CallAt(c, R32(0x922D2Cu), 0x005A7809);  // 005A7803 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 005A7809 add esp, 0x08
    c.ecx = c.esp + 0xE8u;  // 005A780C lea ecx, [esp+0xE8]
    W32(c.esp + 0x558u, c.ebx);  // 005A7813 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A781F);  // 005A781A call 0x0011D640
    Push(c, 0x8077F0u);  // 005A781F push 0x8077F0
    c.ecx = c.esp + 0xF4u;  // 005A7824 lea ecx, [esp+0xF4]
    CallAt(c, 0x0011EB50, 0x005A7830);  // 005A782B call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005A7830 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A7836 add esi, 0xCFC
    W32(c.esp + 0x558u, 0x6Fu);  // 005A783C mov dword ptr [esp+0x558], 0x6F
    if (R32(c.esi + 0x8u) <= 0x5u) {  // 005A784B jnbe 0x005A7858
        Push(c, 0x9u);  // 005A784D push 0x09
        Push(c, 0x6u);  // 005A784F push 0x06
        c.ecx = c.esi;  // 005A7851 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7858);  // 005A7853 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A7858 mov esi, [esi]
    Push(c, c.ecx);  // 005A785A push ecx
    c.edx = c.esp + 0xF4u;  // 005A785B lea edx, [esp+0xF4]
    c.ecx = c.esp;  // 005A7862 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005A7864 mov [esp+0x14], esp
    Push(c, c.edx);  // 005A7868 push edx
    c.esi = c.esi + 0x14u;  // 005A7869 add esi, 0x14
    CallAt(c, 0x0011D5E0, 0x005A7871);  // 005A786C call 0x0011D5E0
    c.eax = R32(c.esi);  // 005A7871 mov eax, [esi]
    Push(c, c.eax);  // 005A7873 push eax
    CallAt(c, R32(0x922D2Cu), 0x005A787A);  // 005A7874 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 005A787A add esp, 0x08
    c.ecx = c.esp + 0xF0u;  // 005A787D lea ecx, [esp+0xF0]
    W32(c.esp + 0x558u, c.ebx);  // 005A7884 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A7890);  // 005A788B call 0x0011D640
    Push(c, 0x8077E4u);  // 005A7890 push 0x8077E4
    c.ecx = c.esp + 0x2E4u;  // 005A7895 lea ecx, [esp+0x2E4]
    CallAt(c, 0x0011EB50, 0x005A78A1);  // 005A789C call 0x0011EB50
    c.edi = c.eax;  // 005A78A1 mov edi, eax
    c.esi = R32(0x921E54u);  // 005A78A3 mov esi, [0x00921E54]
    c.esi = c.esi + 0xDB4u;  // 005A78A9 add esi, 0xDB4
    W32(c.esp + 0x558u, 0x70u);  // 005A78AF mov dword ptr [esp+0x558], 0x70
    if (R32(c.esi + 0x8u) <= 0xCu) {  // 005A78BE jnbe 0x005A78CB
        Push(c, 0x10u);  // 005A78C0 push 0x10
        Push(c, 0xDu);  // 005A78C2 push 0x0D
        c.ecx = c.esi;  // 005A78C4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A78CB);  // 005A78C6 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A78CB mov eax, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A78CD movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.eax + 0x30u;  // 005A78D5 add eax, 0x30
    Push(c, c.edi);  // 005A78D8 push edi
    c.ecx = c.esp + 0x238u;  // 005A78D9 lea ecx, [esp+0x238]
    W32(c.esp + 0x238u, c.xmm[0].u[0]);  // 005A78E0 movss [esp+0x238], xmm0
    W32(c.esp + 0x23Cu, c.xmm[0].u[0]);  // 005A78E9 movss [esp+0x23C], xmm0
    W32(c.esp + 0x240u, c.xmm[0].u[0]);  // 005A78F2 movss [esp+0x240], xmm0
    c.eax = R32(c.eax);  // 005A78FB mov eax, [eax]
    Push(c, c.ecx);  // 005A78FD push ecx
    Push(c, c.eax);  // 005A78FE push eax
    CallAt(c, R32(0x92261Cu), 0x005A7905);  // 005A78FF call [0x0092261C]
    c.esi = R32(0x921E54u);  // 005A7905 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A790B mov eax, [esi+0xD04]
    c.edi = R32(c.esp + 0x240u);  // 005A7911 mov edi, [esp+0x240]
    c.ebp = R32(c.esp + 0x244u);  // 005A7918 mov ebp, [esp+0x244]
    c.ebx = R32(c.esp + 0x248u);  // 005A791F mov ebx, [esp+0x248]
    c.esi = c.esi + 0xCFCu;  // 005A7926 add esi, 0xCFC
    c.esp = c.esp + 0xCu;  // 005A792C add esp, 0x0C
    if (int32_t(c.eax) == 0) {  // 005A7931 jnbe 0x005A793E
        Push(c, 0x4u);  // 005A7933 push 0x04
        Push(c, 0x1u);  // 005A7935 push 0x01
        c.ecx = c.esi;  // 005A7937 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A793E);  // 005A7939 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A793E mov esi, [esi]
    Push(c, c.ecx);  // 005A7940 push ecx
    W32(c.esp + 0x14u, c.esp);  // 005A7941 mov [esp+0x14], esp
    c.edx = R32(c.esi);  // 005A7945 mov edx, [esi]
    c.eax = c.esp;  // 005A7947 mov eax, esp
    W32(c.eax, c.edx);  // 005A7949 mov [eax], edx
    CallAt(c, 0x0056ADA0, 0x005A7950);  // 005A794B call 0x0056ADA0
    W32(c.eax, c.edi);  // 005A7950 mov [eax], edi
    W32(c.eax + 0x4u, c.ebp);  // 005A7952 mov [eax+0x04], ebp
    W32(c.eax + 0x8u, c.ebx);  // 005A7955 mov [eax+0x08], ebx
    c.esp = c.esp + 0x4u;  // 005A7958 add esp, 0x04
    c.ecx = c.esp + 0x2E0u;  // 005A795B lea ecx, [esp+0x2E0]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A7962 mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A7972);  // 005A796D call 0x0011D640
    Push(c, 0x8077E4u);  // 005A7972 push 0x8077E4
    c.ecx = c.esp + 0x3D4u;  // 005A7977 lea ecx, [esp+0x3D4]
    CallAt(c, 0x0011EB50, 0x005A7983);  // 005A797E call 0x0011EB50
    c.edi = c.eax;  // 005A7983 mov edi, eax
    c.esi = R32(0x921E54u);  // 005A7985 mov esi, [0x00921E54]
    c.esi = c.esi + 0xDB4u;  // 005A798B add esi, 0xDB4
    W32(c.esp + 0x558u, 0x71u);  // 005A7991 mov dword ptr [esp+0x558], 0x71
    if (R32(c.esi + 0x8u) <= 0xCu) {  // 005A79A0 jnbe 0x005A79AD
        Push(c, 0x10u);  // 005A79A2 push 0x10
        Push(c, 0xDu);  // 005A79A4 push 0x0D
        c.ecx = c.esi;  // 005A79A6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A79AD);  // 005A79A8 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A79AD mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A79AF movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edi);  // 005A79B7 push edi
    c.eax = c.esp + 0x1C0u;  // 005A79B8 lea eax, [esp+0x1C0]
    c.esi = c.esi + 0x30u;  // 005A79BF add esi, 0x30
    W32(c.esp + 0x1C0u, c.xmm[0].u[0]);  // 005A79C2 movss [esp+0x1C0], xmm0
    W32(c.esp + 0x1C4u, c.xmm[0].u[0]);  // 005A79CB movss [esp+0x1C4], xmm0
    W32(c.esp + 0x1C8u, c.xmm[0].u[0]);  // 005A79D4 movss [esp+0x1C8], xmm0
    c.esi = R32(c.esi);  // 005A79DD mov esi, [esi]
    Push(c, c.eax);  // 005A79DF push eax
    Push(c, c.esi);  // 005A79E0 push esi
    CallAt(c, R32(0x922620u), 0x005A79E7);  // 005A79E1 call [0x00922620]
    c.esi = R32(0x921E54u);  // 005A79E7 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A79ED mov eax, [esi+0xD04]
    c.edi = R32(c.esp + 0x1C8u);  // 005A79F3 mov edi, [esp+0x1C8]
    c.ebp = R32(c.esp + 0x1CCu);  // 005A79FA mov ebp, [esp+0x1CC]
    c.ebx = R32(c.esp + 0x1D0u);  // 005A7A01 mov ebx, [esp+0x1D0]
    c.esi = c.esi + 0xCFCu;  // 005A7A08 add esi, 0xCFC
    c.esp = c.esp + 0xCu;  // 005A7A0E add esp, 0x0C
    if (int32_t(c.eax) == 0) {  // 005A7A13 jnbe 0x005A7A20
        Push(c, 0x4u);  // 005A7A15 push 0x04
        Push(c, 0x1u);  // 005A7A17 push 0x01
        c.ecx = c.esi;  // 005A7A19 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7A20);  // 005A7A1B call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A7A20 mov esi, [esi]
    Push(c, c.ecx);  // 005A7A22 push ecx
    W32(c.esp + 0x14u, c.esp);  // 005A7A23 mov [esp+0x14], esp
    c.ecx = R32(c.esi);  // 005A7A27 mov ecx, [esi]
    c.eax = c.esp;  // 005A7A29 mov eax, esp
    W32(c.eax, c.ecx);  // 005A7A2B mov [eax], ecx
    CallAt(c, 0x0056AF50, 0x005A7A32);  // 005A7A2D call 0x0056AF50
    W32(c.eax, c.edi);  // 005A7A32 mov [eax], edi
    W32(c.eax + 0x4u, c.ebp);  // 005A7A34 mov [eax+0x04], ebp
    W32(c.eax + 0x8u, c.ebx);  // 005A7A37 mov [eax+0x08], ebx
    c.esp = c.esp + 0x4u;  // 005A7A3A add esp, 0x04
    c.ecx = c.esp + 0x3D0u;  // 005A7A3D lea ecx, [esp+0x3D0]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A7A44 mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A7A54);  // 005A7A4F call 0x0011D640
    Push(c, 0x8077D8u);  // 005A7A54 push 0x8077D8
    c.ecx = c.esp + 0x2ECu;  // 005A7A59 lea ecx, [esp+0x2EC]
    CallAt(c, 0x0011EB50, 0x005A7A65);  // 005A7A60 call 0x0011EB50
    c.edi = c.eax;  // 005A7A65 mov edi, eax
    c.esi = R32(0x921E54u);  // 005A7A67 mov esi, [0x00921E54]
    c.esi = c.esi + 0xDB4u;  // 005A7A6D add esi, 0xDB4
    W32(c.esp + 0x558u, 0x72u);  // 005A7A73 mov dword ptr [esp+0x558], 0x72
    if (R32(c.esi + 0x8u) <= 0xCu) {  // 005A7A82 jnbe 0x005A7A8F
        Push(c, 0x10u);  // 005A7A84 push 0x10
        Push(c, 0xDu);  // 005A7A86 push 0x0D
        c.ecx = c.esi;  // 005A7A88 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7A8F);  // 005A7A8A call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A7A8F mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A7A91 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edi);  // 005A7A99 push edi
    c.edx = c.esp + 0x1CCu;  // 005A7A9A lea edx, [esp+0x1CC]
    c.esi = c.esi + 0x30u;  // 005A7AA1 add esi, 0x30
    W32(c.esp + 0x1CCu, c.xmm[0].u[0]);  // 005A7AA4 movss [esp+0x1CC], xmm0
    W32(c.esp + 0x1D0u, c.xmm[0].u[0]);  // 005A7AAD movss [esp+0x1D0], xmm0
    W32(c.esp + 0x1D4u, c.xmm[0].u[0]);  // 005A7AB6 movss [esp+0x1D4], xmm0
    c.esi = R32(c.esi);  // 005A7ABF mov esi, [esi]
    Push(c, c.edx);  // 005A7AC1 push edx
    Push(c, c.esi);  // 005A7AC2 push esi
    CallAt(c, R32(0x92261Cu), 0x005A7AC9);  // 005A7AC3 call [0x0092261C]
    c.esi = R32(0x921E54u);  // 005A7AC9 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A7ACF mov eax, [esi+0xD04]
    c.edi = R32(c.esp + 0x1D4u);  // 005A7AD5 mov edi, [esp+0x1D4]
    c.ebx = R32(c.esp + 0x1D8u);  // 005A7ADC mov ebx, [esp+0x1D8]
    c.ebp = R32(c.esp + 0x1DCu);  // 005A7AE3 mov ebp, [esp+0x1DC]
    c.esi = c.esi + 0xCFCu;  // 005A7AEA add esi, 0xCFC
    c.esp = c.esp + 0xCu;  // 005A7AF0 add esp, 0x0C
    if (c.eax <= 0x1u) {  // 005A7AF6 jnbe 0x005A7B03
        Push(c, 0x5u);  // 005A7AF8 push 0x05
        Push(c, 0x2u);  // 005A7AFA push 0x02
        c.ecx = c.esi;  // 005A7AFC mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7B03);  // 005A7AFE call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A7B03 mov eax, [esi]
    Push(c, c.ecx);  // 005A7B05 push ecx
    c.eax = c.eax + 0x4u;  // 005A7B06 add eax, 0x04
    W32(c.esp + 0x14u, c.esp);  // 005A7B09 mov [esp+0x14], esp
    c.eax = R32(c.eax);  // 005A7B0D mov eax, [eax]
    c.ecx = c.esp;  // 005A7B0F mov ecx, esp
    W32(c.ecx, c.eax);  // 005A7B11 mov [ecx], eax
    CallAt(c, 0x0056ADA0, 0x005A7B18);  // 005A7B13 call 0x0056ADA0
    W32(c.eax, c.edi);  // 005A7B18 mov [eax], edi
    W32(c.eax + 0x4u, c.ebx);  // 005A7B1A mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ebp);  // 005A7B1D mov [eax+0x08], ebp
    c.esp = c.esp + 0x4u;  // 005A7B20 add esp, 0x04
    c.ecx = c.esp + 0x2E8u;  // 005A7B23 lea ecx, [esp+0x2E8]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A7B2A mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A7B3A);  // 005A7B35 call 0x0011D640
    Push(c, 0x8077D8u);  // 005A7B3A push 0x8077D8
    c.ecx = c.esp + 0x384u;  // 005A7B3F lea ecx, [esp+0x384]
    CallAt(c, 0x0011EB50, 0x005A7B4B);  // 005A7B46 call 0x0011EB50
    c.edi = c.eax;  // 005A7B4B mov edi, eax
    c.esi = R32(0x921E54u);  // 005A7B4D mov esi, [0x00921E54]
    c.esi = c.esi + 0xDB4u;  // 005A7B53 add esi, 0xDB4
    W32(c.esp + 0x558u, 0x73u);  // 005A7B59 mov dword ptr [esp+0x558], 0x73
    if (R32(c.esi + 0x8u) <= 0xCu) {  // 005A7B68 jnbe 0x005A7B75
        Push(c, 0x10u);  // 005A7B6A push 0x10
        Push(c, 0xDu);  // 005A7B6C push 0x0D
        c.ecx = c.esi;  // 005A7B6E mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7B75);  // 005A7B70 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A7B75 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A7B77 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edi);  // 005A7B7F push edi
    c.ecx = c.esp + 0x1E4u;  // 005A7B80 lea ecx, [esp+0x1E4]
    c.esi = c.esi + 0x30u;  // 005A7B87 add esi, 0x30
    W32(c.esp + 0x1E4u, c.xmm[0].u[0]);  // 005A7B8A movss [esp+0x1E4], xmm0
    W32(c.esp + 0x1E8u, c.xmm[0].u[0]);  // 005A7B93 movss [esp+0x1E8], xmm0
    W32(c.esp + 0x1ECu, c.xmm[0].u[0]);  // 005A7B9C movss [esp+0x1EC], xmm0
    c.esi = R32(c.esi);  // 005A7BA5 mov esi, [esi]
    Push(c, c.ecx);  // 005A7BA7 push ecx
    Push(c, c.esi);  // 005A7BA8 push esi
    CallAt(c, R32(0x922620u), 0x005A7BAF);  // 005A7BA9 call [0x00922620]
    c.esi = R32(0x921E54u);  // 005A7BAF mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A7BB5 mov eax, [esi+0xD04]
    c.edi = R32(c.esp + 0x1ECu);  // 005A7BBB mov edi, [esp+0x1EC]
    c.ebp = R32(c.esp + 0x1F0u);  // 005A7BC2 mov ebp, [esp+0x1F0]
    c.ebx = R32(c.esp + 0x1F4u);  // 005A7BC9 mov ebx, [esp+0x1F4]
    c.esi = c.esi + 0xCFCu;  // 005A7BD0 add esi, 0xCFC
    c.esp = c.esp + 0xCu;  // 005A7BD6 add esp, 0x0C
    if (c.eax <= 0x1u) {  // 005A7BDC jnbe 0x005A7BE9
        Push(c, 0x5u);  // 005A7BDE push 0x05
        Push(c, 0x2u);  // 005A7BE0 push 0x02
        c.ecx = c.esi;  // 005A7BE2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7BE9);  // 005A7BE4 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A7BE9 mov eax, [esi]
    Push(c, c.ecx);  // 005A7BEB push ecx
    c.eax = c.eax + 0x4u;  // 005A7BEC add eax, 0x04
    W32(c.esp + 0x14u, c.esp);  // 005A7BEF mov [esp+0x14], esp
    c.edx = R32(c.eax);  // 005A7BF3 mov edx, [eax]
    c.ecx = c.esp;  // 005A7BF5 mov ecx, esp
    W32(c.ecx, c.edx);  // 005A7BF7 mov [ecx], edx
    CallAt(c, 0x0056AF50, 0x005A7BFE);  // 005A7BF9 call 0x0056AF50
    W32(c.eax, c.edi);  // 005A7BFE mov [eax], edi
    W32(c.eax + 0x4u, c.ebp);  // 005A7C00 mov [eax+0x04], ebp
    W32(c.eax + 0x8u, c.ebx);  // 005A7C03 mov [eax+0x08], ebx
    c.esp = c.esp + 0x4u;  // 005A7C06 add esp, 0x04
    c.ecx = c.esp + 0x380u;  // 005A7C09 lea ecx, [esp+0x380]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A7C10 mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A7C20);  // 005A7C1B call 0x0011D640
    Push(c, 0x8077CCu);  // 005A7C20 push 0x8077CC
    c.ecx = c.esp + 0x2F4u;  // 005A7C25 lea ecx, [esp+0x2F4]
    CallAt(c, 0x0011EB50, 0x005A7C31);  // 005A7C2C call 0x0011EB50
    c.edi = c.eax;  // 005A7C31 mov edi, eax
    c.esi = R32(0x921E54u);  // 005A7C33 mov esi, [0x00921E54]
    c.esi = c.esi + 0xDB4u;  // 005A7C39 add esi, 0xDB4
    W32(c.esp + 0x558u, 0x74u);  // 005A7C3F mov dword ptr [esp+0x558], 0x74
    if (R32(c.esi + 0x8u) <= 0xCu) {  // 005A7C4E jnbe 0x005A7C5B
        Push(c, 0x10u);  // 005A7C50 push 0x10
        Push(c, 0xDu);  // 005A7C52 push 0x0D
        c.ecx = c.esi;  // 005A7C54 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7C5B);  // 005A7C56 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A7C5B mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A7C5D movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edi);  // 005A7C65 push edi
    c.eax = c.esp + 0x1FCu;  // 005A7C66 lea eax, [esp+0x1FC]
    c.esi = c.esi + 0x30u;  // 005A7C6D add esi, 0x30
    W32(c.esp + 0x1FCu, c.xmm[0].u[0]);  // 005A7C70 movss [esp+0x1FC], xmm0
    W32(c.esp + 0x200u, c.xmm[0].u[0]);  // 005A7C79 movss [esp+0x200], xmm0
    W32(c.esp + 0x204u, c.xmm[0].u[0]);  // 005A7C82 movss [esp+0x204], xmm0
    c.esi = R32(c.esi);  // 005A7C8B mov esi, [esi]
    Push(c, c.eax);  // 005A7C8D push eax
    Push(c, c.esi);  // 005A7C8E push esi
    CallAt(c, R32(0x92261Cu), 0x005A7C95);  // 005A7C8F call [0x0092261C]
    c.esi = R32(0x921E54u);  // 005A7C95 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A7C9B mov eax, [esi+0xD04]
    c.edi = R32(c.esp + 0x204u);  // 005A7CA1 mov edi, [esp+0x204]
    c.ebx = R32(c.esp + 0x208u);  // 005A7CA8 mov ebx, [esp+0x208]
    c.ebp = R32(c.esp + 0x20Cu);  // 005A7CAF mov ebp, [esp+0x20C]
    c.esi = c.esi + 0xCFCu;  // 005A7CB6 add esi, 0xCFC
    c.esp = c.esp + 0xCu;  // 005A7CBC add esp, 0x0C
    if (c.eax <= 0x2u) {  // 005A7CC2 jnbe 0x005A7CCF
        Push(c, 0x6u);  // 005A7CC4 push 0x06
        Push(c, 0x3u);  // 005A7CC6 push 0x03
        c.ecx = c.esi;  // 005A7CC8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7CCF);  // 005A7CCA call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A7CCF mov eax, [esi]
    Push(c, c.ecx);  // 005A7CD1 push ecx
    c.eax = c.eax + 0x8u;  // 005A7CD2 add eax, 0x08
    W32(c.esp + 0x14u, c.esp);  // 005A7CD5 mov [esp+0x14], esp
    c.edx = R32(c.eax);  // 005A7CD9 mov edx, [eax]
    c.ecx = c.esp;  // 005A7CDB mov ecx, esp
    W32(c.ecx, c.edx);  // 005A7CDD mov [ecx], edx
    CallAt(c, 0x0056ADA0, 0x005A7CE4);  // 005A7CDF call 0x0056ADA0
    W32(c.eax, c.edi);  // 005A7CE4 mov [eax], edi
    W32(c.eax + 0x4u, c.ebx);  // 005A7CE6 mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ebp);  // 005A7CE9 mov [eax+0x08], ebp
    c.esp = c.esp + 0x4u;  // 005A7CEC add esp, 0x04
    c.ecx = c.esp + 0x2F0u;  // 005A7CEF lea ecx, [esp+0x2F0]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A7CF6 mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A7D06);  // 005A7D01 call 0x0011D640
    Push(c, 0x8077CCu);  // 005A7D06 push 0x8077CC
    c.ecx = c.esp + 0x3DCu;  // 005A7D0B lea ecx, [esp+0x3DC]
    CallAt(c, 0x0011EB50, 0x005A7D17);  // 005A7D12 call 0x0011EB50
    c.edi = c.eax;  // 005A7D17 mov edi, eax
    c.esi = R32(0x921E54u);  // 005A7D19 mov esi, [0x00921E54]
    c.esi = c.esi + 0xDB4u;  // 005A7D1F add esi, 0xDB4
    W32(c.esp + 0x558u, 0x75u);  // 005A7D25 mov dword ptr [esp+0x558], 0x75
    if (R32(c.esi + 0x8u) <= 0xCu) {  // 005A7D34 jnbe 0x005A7D41
        Push(c, 0x10u);  // 005A7D36 push 0x10
        Push(c, 0xDu);  // 005A7D38 push 0x0D
        c.ecx = c.esi;  // 005A7D3A mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7D41);  // 005A7D3C call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A7D41 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A7D43 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edi);  // 005A7D4B push edi
    c.eax = c.esp + 0x214u;  // 005A7D4C lea eax, [esp+0x214]
    c.esi = c.esi + 0x30u;  // 005A7D53 add esi, 0x30
    W32(c.esp + 0x214u, c.xmm[0].u[0]);  // 005A7D56 movss [esp+0x214], xmm0
    W32(c.esp + 0x218u, c.xmm[0].u[0]);  // 005A7D5F movss [esp+0x218], xmm0
    W32(c.esp + 0x21Cu, c.xmm[0].u[0]);  // 005A7D68 movss [esp+0x21C], xmm0
    c.esi = R32(c.esi);  // 005A7D71 mov esi, [esi]
    Push(c, c.eax);  // 005A7D73 push eax
    Push(c, c.esi);  // 005A7D74 push esi
    CallAt(c, R32(0x922620u), 0x005A7D7B);  // 005A7D75 call [0x00922620]
    c.esi = R32(0x921E54u);  // 005A7D7B mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A7D81 mov eax, [esi+0xD04]
    c.edi = R32(c.esp + 0x21Cu);  // 005A7D87 mov edi, [esp+0x21C]
    c.ebx = R32(c.esp + 0x220u);  // 005A7D8E mov ebx, [esp+0x220]
    c.ebp = R32(c.esp + 0x224u);  // 005A7D95 mov ebp, [esp+0x224]
    c.esi = c.esi + 0xCFCu;  // 005A7D9C add esi, 0xCFC
    c.esp = c.esp + 0xCu;  // 005A7DA2 add esp, 0x0C
    if (c.eax <= 0x2u) {  // 005A7DA8 jnbe 0x005A7DB5
        Push(c, 0x6u);  // 005A7DAA push 0x06
        Push(c, 0x3u);  // 005A7DAC push 0x03
        c.ecx = c.esi;  // 005A7DAE mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7DB5);  // 005A7DB0 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A7DB5 mov eax, [esi]
    Push(c, c.ecx);  // 005A7DB7 push ecx
    c.eax = c.eax + 0x8u;  // 005A7DB8 add eax, 0x08
    W32(c.esp + 0x14u, c.esp);  // 005A7DBB mov [esp+0x14], esp
    c.edx = R32(c.eax);  // 005A7DBF mov edx, [eax]
    c.ecx = c.esp;  // 005A7DC1 mov ecx, esp
    W32(c.ecx, c.edx);  // 005A7DC3 mov [ecx], edx
    CallAt(c, 0x0056AF50, 0x005A7DCA);  // 005A7DC5 call 0x0056AF50
    W32(c.eax, c.edi);  // 005A7DCA mov [eax], edi
    W32(c.eax + 0x4u, c.ebx);  // 005A7DCC mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ebp);  // 005A7DCF mov [eax+0x08], ebp
    c.esp = c.esp + 0x4u;  // 005A7DD2 add esp, 0x04
    c.ecx = c.esp + 0x3D8u;  // 005A7DD5 lea ecx, [esp+0x3D8]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A7DDC mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A7DEC);  // 005A7DE7 call 0x0011D640
    Push(c, 0x8077BCu);  // 005A7DEC push 0x8077BC
    c.ecx = c.esp + 0x2FCu;  // 005A7DF1 lea ecx, [esp+0x2FC]
    CallAt(c, 0x0011EB50, 0x005A7DFD);  // 005A7DF8 call 0x0011EB50
    c.edi = c.eax;  // 005A7DFD mov edi, eax
    c.esi = R32(0x921E54u);  // 005A7DFF mov esi, [0x00921E54]
    c.esi = c.esi + 0xDB4u;  // 005A7E05 add esi, 0xDB4
    W32(c.esp + 0x558u, 0x76u);  // 005A7E0B mov dword ptr [esp+0x558], 0x76
    if (R32(c.esi + 0x8u) <= 0xCu) {  // 005A7E1A jnbe 0x005A7E27
        Push(c, 0x10u);  // 005A7E1C push 0x10
        Push(c, 0xDu);  // 005A7E1E push 0x0D
        c.ecx = c.esi;  // 005A7E20 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7E27);  // 005A7E22 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A7E27 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A7E29 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edi);  // 005A7E31 push edi
    c.eax = c.esp + 0x22Cu;  // 005A7E32 lea eax, [esp+0x22C]
    c.esi = c.esi + 0x30u;  // 005A7E39 add esi, 0x30
    W32(c.esp + 0x22Cu, c.xmm[0].u[0]);  // 005A7E3C movss [esp+0x22C], xmm0
    W32(c.esp + 0x230u, c.xmm[0].u[0]);  // 005A7E45 movss [esp+0x230], xmm0
    W32(c.esp + 0x234u, c.xmm[0].u[0]);  // 005A7E4E movss [esp+0x234], xmm0
    c.esi = R32(c.esi);  // 005A7E57 mov esi, [esi]
    Push(c, c.eax);  // 005A7E59 push eax
    Push(c, c.esi);  // 005A7E5A push esi
    CallAt(c, R32(0x92261Cu), 0x005A7E61);  // 005A7E5B call [0x0092261C]
    c.esi = R32(0x921E54u);  // 005A7E61 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A7E67 mov eax, [esi+0xD04]
    c.edi = R32(c.esp + 0x234u);  // 005A7E6D mov edi, [esp+0x234]
    c.ebx = R32(c.esp + 0x238u);  // 005A7E74 mov ebx, [esp+0x238]
    c.ebp = R32(c.esp + 0x23Cu);  // 005A7E7B mov ebp, [esp+0x23C]
    c.esi = c.esi + 0xCFCu;  // 005A7E82 add esi, 0xCFC
    c.esp = c.esp + 0xCu;  // 005A7E88 add esp, 0x0C
    if (c.eax <= 0x3u) {  // 005A7E8E jnbe 0x005A7E9B
        Push(c, 0x7u);  // 005A7E90 push 0x07
        Push(c, 0x4u);  // 005A7E92 push 0x04
        c.ecx = c.esi;  // 005A7E94 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7E9B);  // 005A7E96 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A7E9B mov eax, [esi]
    Push(c, c.ecx);  // 005A7E9D push ecx
    c.eax = c.eax + 0xCu;  // 005A7E9E add eax, 0x0C
    W32(c.esp + 0x14u, c.esp);  // 005A7EA1 mov [esp+0x14], esp
    c.edx = R32(c.eax);  // 005A7EA5 mov edx, [eax]
    c.ecx = c.esp;  // 005A7EA7 mov ecx, esp
    W32(c.ecx, c.edx);  // 005A7EA9 mov [ecx], edx
    CallAt(c, 0x0056ADA0, 0x005A7EB0);  // 005A7EAB call 0x0056ADA0
    W32(c.eax, c.edi);  // 005A7EB0 mov [eax], edi
    W32(c.eax + 0x4u, c.ebx);  // 005A7EB2 mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ebp);  // 005A7EB5 mov [eax+0x08], ebp
    c.esp = c.esp + 0x4u;  // 005A7EB8 add esp, 0x04
    c.ecx = c.esp + 0x2F8u;  // 005A7EBB lea ecx, [esp+0x2F8]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A7EC2 mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A7ED2);  // 005A7ECD call 0x0011D640
    Push(c, 0x8077BCu);  // 005A7ED2 push 0x8077BC
    c.ecx = c.esp + 0x394u;  // 005A7ED7 lea ecx, [esp+0x394]
    CallAt(c, 0x0011EB50, 0x005A7EE3);  // 005A7EDE call 0x0011EB50
    c.edi = c.eax;  // 005A7EE3 mov edi, eax
    c.esi = R32(0x921E54u);  // 005A7EE5 mov esi, [0x00921E54]
    c.esi = c.esi + 0xDB4u;  // 005A7EEB add esi, 0xDB4
    W32(c.esp + 0x558u, 0x77u);  // 005A7EF1 mov dword ptr [esp+0x558], 0x77
    if (R32(c.esi + 0x8u) <= 0xCu) {  // 005A7F00 jnbe 0x005A7F0D
        Push(c, 0x10u);  // 005A7F02 push 0x10
        Push(c, 0xDu);  // 005A7F04 push 0x0D
        c.ecx = c.esi;  // 005A7F06 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7F0D);  // 005A7F08 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A7F0D mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A7F0F movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edi);  // 005A7F17 push edi
    c.eax = c.esp + 0x244u;  // 005A7F18 lea eax, [esp+0x244]
    c.esi = c.esi + 0x30u;  // 005A7F1F add esi, 0x30
    W32(c.esp + 0x244u, c.xmm[0].u[0]);  // 005A7F22 movss [esp+0x244], xmm0
    W32(c.esp + 0x248u, c.xmm[0].u[0]);  // 005A7F2B movss [esp+0x248], xmm0
    W32(c.esp + 0x24Cu, c.xmm[0].u[0]);  // 005A7F34 movss [esp+0x24C], xmm0
    c.esi = R32(c.esi);  // 005A7F3D mov esi, [esi]
    Push(c, c.eax);  // 005A7F3F push eax
    Push(c, c.esi);  // 005A7F40 push esi
    CallAt(c, R32(0x922620u), 0x005A7F47);  // 005A7F41 call [0x00922620]
    c.esi = R32(0x921E54u);  // 005A7F47 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A7F4D mov eax, [esi+0xD04]
    c.edi = R32(c.esp + 0x24Cu);  // 005A7F53 mov edi, [esp+0x24C]
    c.ebp = R32(c.esp + 0x250u);  // 005A7F5A mov ebp, [esp+0x250]
    c.ebx = R32(c.esp + 0x254u);  // 005A7F61 mov ebx, [esp+0x254]
    c.esi = c.esi + 0xCFCu;  // 005A7F68 add esi, 0xCFC
    c.esp = c.esp + 0xCu;  // 005A7F6E add esp, 0x0C
    if (c.eax <= 0x3u) {  // 005A7F74 jnbe 0x005A7F81
        Push(c, 0x7u);  // 005A7F76 push 0x07
        Push(c, 0x4u);  // 005A7F78 push 0x04
        c.ecx = c.esi;  // 005A7F7A mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7F81);  // 005A7F7C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A7F81 mov eax, [esi]
    Push(c, c.ecx);  // 005A7F83 push ecx
    c.eax = c.eax + 0xCu;  // 005A7F84 add eax, 0x0C
    W32(c.esp + 0x14u, c.esp);  // 005A7F87 mov [esp+0x14], esp
    c.edx = R32(c.eax);  // 005A7F8B mov edx, [eax]
    c.ecx = c.esp;  // 005A7F8D mov ecx, esp
    W32(c.ecx, c.edx);  // 005A7F8F mov [ecx], edx
    CallAt(c, 0x0056AF50, 0x005A7F96);  // 005A7F91 call 0x0056AF50
    W32(c.eax, c.edi);  // 005A7F96 mov [eax], edi
    W32(c.eax + 0x4u, c.ebp);  // 005A7F98 mov [eax+0x04], ebp
    W32(c.eax + 0x8u, c.ebx);  // 005A7F9B mov [eax+0x08], ebx
    c.esp = c.esp + 0x4u;  // 005A7F9E add esp, 0x04
    c.ecx = c.esp + 0x390u;  // 005A7FA1 lea ecx, [esp+0x390]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A7FA8 mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A7FB8);  // 005A7FB3 call 0x0011D640
    Push(c, 0x807A38u);  // 005A7FB8 push 0x807A38
    c.ecx = c.esp + 0x304u;  // 005A7FBD lea ecx, [esp+0x304]
    CallAt(c, 0x0011EB50, 0x005A7FC9);  // 005A7FC4 call 0x0011EB50
    c.edi = c.eax;  // 005A7FC9 mov edi, eax
    c.esi = R32(0x921E54u);  // 005A7FCB mov esi, [0x00921E54]
    c.esi = c.esi + 0xDB4u;  // 005A7FD1 add esi, 0xDB4
    W32(c.esp + 0x558u, 0x78u);  // 005A7FD7 mov dword ptr [esp+0x558], 0x78
    if (R32(c.esi + 0x8u) <= 0xCu) {  // 005A7FE6 jnbe 0x005A7FF3
        Push(c, 0x10u);  // 005A7FE8 push 0x10
        Push(c, 0xDu);  // 005A7FEA push 0x0D
        c.ecx = c.esi;  // 005A7FEC mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7FF3);  // 005A7FEE call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A7FF3 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A7FF5 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edi);  // 005A7FFD push edi
    c.eax = c.esp + 0x25Cu;  // 005A7FFE lea eax, [esp+0x25C]
    c.esi = c.esi + 0x30u;  // 005A8005 add esi, 0x30
    W32(c.esp + 0x25Cu, c.xmm[0].u[0]);  // 005A8008 movss [esp+0x25C], xmm0
    W32(c.esp + 0x260u, c.xmm[0].u[0]);  // 005A8011 movss [esp+0x260], xmm0
    W32(c.esp + 0x264u, c.xmm[0].u[0]);  // 005A801A movss [esp+0x264], xmm0
    c.esi = R32(c.esi);  // 005A8023 mov esi, [esi]
    Push(c, c.eax);  // 005A8025 push eax
    Push(c, c.esi);  // 005A8026 push esi
    CallAt(c, R32(0x92261Cu), 0x005A802D);  // 005A8027 call [0x0092261C]
    c.esi = R32(0x921E54u);  // 005A802D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8033 mov eax, [esi+0xD04]
    c.edi = R32(c.esp + 0x264u);  // 005A8039 mov edi, [esp+0x264]
    c.ebx = R32(c.esp + 0x268u);  // 005A8040 mov ebx, [esp+0x268]
    c.ebp = R32(c.esp + 0x26Cu);  // 005A8047 mov ebp, [esp+0x26C]
    c.esi = c.esi + 0xCFCu;  // 005A804E add esi, 0xCFC
    c.esp = c.esp + 0xCu;  // 005A8054 add esp, 0x0C
    if (c.eax <= 0x4u) {  // 005A805A jnbe 0x005A8067
        Push(c, 0x8u);  // 005A805C push 0x08
        Push(c, 0x5u);  // 005A805E push 0x05
        c.ecx = c.esi;  // 005A8060 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8067);  // 005A8062 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8067 mov eax, [esi]
    Push(c, c.ecx);  // 005A8069 push ecx
    c.eax = c.eax + 0x10u;  // 005A806A add eax, 0x10
    W32(c.esp + 0x14u, c.esp);  // 005A806D mov [esp+0x14], esp
    c.edx = R32(c.eax);  // 005A8071 mov edx, [eax]
    c.ecx = c.esp;  // 005A8073 mov ecx, esp
    W32(c.ecx, c.edx);  // 005A8075 mov [ecx], edx
    CallAt(c, 0x0056ADA0, 0x005A807C);  // 005A8077 call 0x0056ADA0
    W32(c.eax, c.edi);  // 005A807C mov [eax], edi
    W32(c.eax + 0x4u, c.ebx);  // 005A807E mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ebp);  // 005A8081 mov [eax+0x08], ebp
    c.esp = c.esp + 0x4u;  // 005A8084 add esp, 0x04
    c.ecx = c.esp + 0x300u;  // 005A8087 lea ecx, [esp+0x300]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A808E mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A809E);  // 005A8099 call 0x0011D640
    Push(c, 0x807A38u);  // 005A809E push 0x807A38
    c.ecx = c.esp + 0x3E4u;  // 005A80A3 lea ecx, [esp+0x3E4]
    CallAt(c, 0x0011EB50, 0x005A80AF);  // 005A80AA call 0x0011EB50
    c.edi = c.eax;  // 005A80AF mov edi, eax
    c.esi = R32(0x921E54u);  // 005A80B1 mov esi, [0x00921E54]
    c.esi = c.esi + 0xDB4u;  // 005A80B7 add esi, 0xDB4
    W32(c.esp + 0x558u, 0x79u);  // 005A80BD mov dword ptr [esp+0x558], 0x79
    if (R32(c.esi + 0x8u) <= 0xCu) {  // 005A80CC jnbe 0x005A80D9
        Push(c, 0x10u);  // 005A80CE push 0x10
        Push(c, 0xDu);  // 005A80D0 push 0x0D
        c.ecx = c.esi;  // 005A80D2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A80D9);  // 005A80D4 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A80D9 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A80DB movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edi);  // 005A80E3 push edi
    c.eax = c.esp + 0x274u;  // 005A80E4 lea eax, [esp+0x274]
    c.esi = c.esi + 0x30u;  // 005A80EB add esi, 0x30
    W32(c.esp + 0x274u, c.xmm[0].u[0]);  // 005A80EE movss [esp+0x274], xmm0
    W32(c.esp + 0x278u, c.xmm[0].u[0]);  // 005A80F7 movss [esp+0x278], xmm0
    W32(c.esp + 0x27Cu, c.xmm[0].u[0]);  // 005A8100 movss [esp+0x27C], xmm0
    c.esi = R32(c.esi);  // 005A8109 mov esi, [esi]
    Push(c, c.eax);  // 005A810B push eax
    Push(c, c.esi);  // 005A810C push esi
    CallAt(c, R32(0x922620u), 0x005A8113);  // 005A810D call [0x00922620]
    c.esi = R32(0x921E54u);  // 005A8113 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8119 mov eax, [esi+0xD04]
    c.edi = R32(c.esp + 0x27Cu);  // 005A811F mov edi, [esp+0x27C]
    c.ebx = R32(c.esp + 0x280u);  // 005A8126 mov ebx, [esp+0x280]
    c.ebp = R32(c.esp + 0x284u);  // 005A812D mov ebp, [esp+0x284]
    c.esi = c.esi + 0xCFCu;  // 005A8134 add esi, 0xCFC
    c.esp = c.esp + 0xCu;  // 005A813A add esp, 0x0C
    if (c.eax <= 0x4u) {  // 005A8140 jnbe 0x005A814D
        Push(c, 0x8u);  // 005A8142 push 0x08
        Push(c, 0x5u);  // 005A8144 push 0x05
        c.ecx = c.esi;  // 005A8146 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A814D);  // 005A8148 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A814D mov eax, [esi]
    Push(c, c.ecx);  // 005A814F push ecx
    c.eax = c.eax + 0x10u;  // 005A8150 add eax, 0x10
    W32(c.esp + 0x14u, c.esp);  // 005A8153 mov [esp+0x14], esp
    c.edx = R32(c.eax);  // 005A8157 mov edx, [eax]
    c.ecx = c.esp;  // 005A8159 mov ecx, esp
    W32(c.ecx, c.edx);  // 005A815B mov [ecx], edx
    CallAt(c, 0x0056AF50, 0x005A8162);  // 005A815D call 0x0056AF50
    W32(c.eax, c.edi);  // 005A8162 mov [eax], edi
    W32(c.eax + 0x4u, c.ebx);  // 005A8164 mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ebp);  // 005A8167 mov [eax+0x08], ebp
    c.esp = c.esp + 0x4u;  // 005A816A add esp, 0x04
    c.ecx = c.esp + 0x3E0u;  // 005A816D lea ecx, [esp+0x3E0]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A8174 mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A8184);  // 005A817F call 0x0011D640
    Push(c, 0x807A60u);  // 005A8184 push 0x807A60
    c.ecx = c.esp + 0x30Cu;  // 005A8189 lea ecx, [esp+0x30C]
    CallAt(c, 0x0011EB50, 0x005A8195);  // 005A8190 call 0x0011EB50
    c.edi = c.eax;  // 005A8195 mov edi, eax
    c.esi = R32(0x921E54u);  // 005A8197 mov esi, [0x00921E54]
    c.esi = c.esi + 0xDB4u;  // 005A819D add esi, 0xDB4
    W32(c.esp + 0x558u, 0x7Au);  // 005A81A3 mov dword ptr [esp+0x558], 0x7A
    if (R32(c.esi + 0x8u) <= 0xCu) {  // 005A81B2 jnbe 0x005A81BF
        Push(c, 0x10u);  // 005A81B4 push 0x10
        Push(c, 0xDu);  // 005A81B6 push 0x0D
        c.ecx = c.esi;  // 005A81B8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A81BF);  // 005A81BA call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A81BF mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A81C1 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edi);  // 005A81C9 push edi
    c.eax = c.esp + 0x28Cu;  // 005A81CA lea eax, [esp+0x28C]
    c.esi = c.esi + 0x30u;  // 005A81D1 add esi, 0x30
    W32(c.esp + 0x28Cu, c.xmm[0].u[0]);  // 005A81D4 movss [esp+0x28C], xmm0
    W32(c.esp + 0x290u, c.xmm[0].u[0]);  // 005A81DD movss [esp+0x290], xmm0
    W32(c.esp + 0x294u, c.xmm[0].u[0]);  // 005A81E6 movss [esp+0x294], xmm0
    c.esi = R32(c.esi);  // 005A81EF mov esi, [esi]
    Push(c, c.eax);  // 005A81F1 push eax
    Push(c, c.esi);  // 005A81F2 push esi
    CallAt(c, R32(0x92261Cu), 0x005A81F9);  // 005A81F3 call [0x0092261C]
    c.esi = R32(0x921E54u);  // 005A81F9 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A81FF mov eax, [esi+0xD04]
    c.edi = R32(c.esp + 0x294u);  // 005A8205 mov edi, [esp+0x294]
    c.ebx = R32(c.esp + 0x298u);  // 005A820C mov ebx, [esp+0x298]
    c.ebp = R32(c.esp + 0x29Cu);  // 005A8213 mov ebp, [esp+0x29C]
    c.esi = c.esi + 0xCFCu;  // 005A821A add esi, 0xCFC
    c.esp = c.esp + 0xCu;  // 005A8220 add esp, 0x0C
    if (c.eax <= 0x5u) {  // 005A8226 jnbe 0x005A8233
        Push(c, 0x9u);  // 005A8228 push 0x09
        Push(c, 0x6u);  // 005A822A push 0x06
        c.ecx = c.esi;  // 005A822C mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8233);  // 005A822E call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8233 mov eax, [esi]
    Push(c, c.ecx);  // 005A8235 push ecx
    c.eax = c.eax + 0x14u;  // 005A8236 add eax, 0x14
    W32(c.esp + 0x14u, c.esp);  // 005A8239 mov [esp+0x14], esp
    c.edx = R32(c.eax);  // 005A823D mov edx, [eax]
    c.ecx = c.esp;  // 005A823F mov ecx, esp
    W32(c.ecx, c.edx);  // 005A8241 mov [ecx], edx
    CallAt(c, 0x0056ADA0, 0x005A8248);  // 005A8243 call 0x0056ADA0
    W32(c.eax, c.edi);  // 005A8248 mov [eax], edi
    W32(c.eax + 0x4u, c.ebx);  // 005A824A mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ebp);  // 005A824D mov [eax+0x08], ebp
    c.esp = c.esp + 0x4u;  // 005A8250 add esp, 0x04
    c.ecx = c.esp + 0x308u;  // 005A8253 lea ecx, [esp+0x308]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A825A mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A826A);  // 005A8265 call 0x0011D640
    Push(c, 0x807A60u);  // 005A826A push 0x807A60
    c.ecx = c.esp + 0x3A4u;  // 005A826F lea ecx, [esp+0x3A4]
    CallAt(c, 0x0011EB50, 0x005A827B);  // 005A8276 call 0x0011EB50
    c.edi = c.eax;  // 005A827B mov edi, eax
    c.esi = R32(0x921E54u);  // 005A827D mov esi, [0x00921E54]
    c.esi = c.esi + 0xDB4u;  // 005A8283 add esi, 0xDB4
    W32(c.esp + 0x558u, 0x7Bu);  // 005A8289 mov dword ptr [esp+0x558], 0x7B
    if (R32(c.esi + 0x8u) <= 0xCu) {  // 005A8298 jnbe 0x005A82A5
        Push(c, 0x10u);  // 005A829A push 0x10
        Push(c, 0xDu);  // 005A829C push 0x0D
        c.ecx = c.esi;  // 005A829E mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A82A5);  // 005A82A0 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A82A5 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A82A7 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edi);  // 005A82AF push edi
    c.eax = c.esp + 0x2A4u;  // 005A82B0 lea eax, [esp+0x2A4]
    c.esi = c.esi + 0x30u;  // 005A82B7 add esi, 0x30
    W32(c.esp + 0x2A4u, c.xmm[0].u[0]);  // 005A82BA movss [esp+0x2A4], xmm0
    W32(c.esp + 0x2A8u, c.xmm[0].u[0]);  // 005A82C3 movss [esp+0x2A8], xmm0
    W32(c.esp + 0x2ACu, c.xmm[0].u[0]);  // 005A82CC movss [esp+0x2AC], xmm0
    c.esi = R32(c.esi);  // 005A82D5 mov esi, [esi]
    Push(c, c.eax);  // 005A82D7 push eax
    Push(c, c.esi);  // 005A82D8 push esi
    CallAt(c, R32(0x922620u), 0x005A82DF);  // 005A82D9 call [0x00922620]
    c.esi = R32(0x921E54u);  // 005A82DF mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A82E5 mov eax, [esi+0xD04]
    c.edi = R32(c.esp + 0x2ACu);  // 005A82EB mov edi, [esp+0x2AC]
    c.ebx = R32(c.esp + 0x2B0u);  // 005A82F2 mov ebx, [esp+0x2B0]
    c.ebp = R32(c.esp + 0x2B4u);  // 005A82F9 mov ebp, [esp+0x2B4]
    c.esi = c.esi + 0xCFCu;  // 005A8300 add esi, 0xCFC
    c.esp = c.esp + 0xCu;  // 005A8306 add esp, 0x0C
    if (c.eax <= 0x5u) {  // 005A830C jnbe 0x005A8319
        Push(c, 0x9u);  // 005A830E push 0x09
        Push(c, 0x6u);  // 005A8310 push 0x06
        c.ecx = c.esi;  // 005A8312 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8319);  // 005A8314 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8319 mov eax, [esi]
    Push(c, c.ecx);  // 005A831B push ecx
    c.eax = c.eax + 0x14u;  // 005A831C add eax, 0x14
    W32(c.esp + 0x14u, c.esp);  // 005A831F mov [esp+0x14], esp
    c.edx = R32(c.eax);  // 005A8323 mov edx, [eax]
    c.ecx = c.esp;  // 005A8325 mov ecx, esp
    W32(c.ecx, c.edx);  // 005A8327 mov [ecx], edx
    CallAt(c, 0x0056AF50, 0x005A832E);  // 005A8329 call 0x0056AF50
    W32(c.eax, c.edi);  // 005A832E mov [eax], edi
    W32(c.eax + 0x4u, c.ebx);  // 005A8330 mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ebp);  // 005A8333 mov [eax+0x08], ebp
    c.esp = c.esp + 0x4u;  // 005A8336 add esp, 0x04
    c.ecx = c.esp + 0x3A0u;  // 005A8339 lea ecx, [esp+0x3A0]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A8340 mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A8350);  // 005A834B call 0x0011D640
    c.esi = 0x1u;  // 005A8350 mov esi, 0x01
    c.edi = 0u;  // 005A8355 xor edi, edi
    goto loc_005A8360;  // 005A8357 jmp 0x005A8360
loc_005A8360:
    c.ebp = R32(0x921E54u);  // 005A8360 mov ebp, [0x00921E54]
    c.ecx = R32(c.ebp + 0xD04u);  // 005A8366 mov ecx, [ebp+0xD04]
    c.ebp = c.ebp + 0xCFCu;  // 005A836C add ebp, 0xCFC
    c.eax = c.esi - 0x1u;  // 005A8372 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 005A8377 jb 0x005A8385
        c.ecx = c.esi + 0x3u;  // 005A8379 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 005A837C push ecx
        Push(c, c.esi);  // 005A837D push esi
        c.ecx = c.ebp;  // 005A837E mov ecx, ebp
        CallAt(c, 0x00015A90, 0x005A8385);  // 005A8380 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 005A8385 mov eax, [ebp]
    c.edx = R32(c.eax + c.edi * 1);  // 005A8388 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 005A838B add eax, edi
    Push(c, c.edx);  // 005A838D push edx
    CallAt(c, 0x0011DB20, 0x005A8393);  // 005A838E call 0x0011DB20
    c.ebp = c.eax;  // 005A8393 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 005A8395 add esp, 0x04
    if (c.ebp == 0) {  // 005A839A jnz 0x005A83A1
        c.ebp = 0x922E94u;  // 005A839C mov ebp, 0x922E94
    }
    Push(c, 0x226A09BFu);  // 005A83A1 push 0x226A09BF
    c.ecx = c.ebp;  // 005A83A6 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x005A83AD);  // 005A83A8 call 0x0011DB70
    if (c.eax == 0) {  // 005A83AF jnz 0x005A83E8
        LoadSS(c, 0, R32(0x922EB8u));  // 005A83B1 movss xmm0, dword ptr [0x00922EB8]
        c.eax = c.esp + 0x42Cu;  // 005A83B9 lea eax, [esp+0x42C]
        Push(c, c.eax);  // 005A83C0 push eax
        Push(c, 0x226A09BFu);  // 005A83C1 push 0x226A09BF
        c.ecx = c.ebp;  // 005A83C6 mov ecx, ebp
        W32(c.esp + 0x434u, c.xmm[0].u[0]);  // 005A83C8 movss [esp+0x434], xmm0
        W32(c.esp + 0x438u, c.xmm[0].u[0]);  // 005A83D1 movss [esp+0x438], xmm0
        W32(c.esp + 0x43Cu, c.xmm[0].u[0]);  // 005A83DA movss [esp+0x43C], xmm0
        CallAt(c, 0x005B41B0, 0x005A83E8);  // 005A83E3 call 0x005B41B0
    }
    c.ecx = R32(c.eax);  // 005A83E8 mov ecx, [eax]
    c.ebp = R32(0x921E54u);  // 005A83EA mov ebp, [0x00921E54]
    c.ebp = c.ebp + 0xCFCu;  // 005A83F0 add ebp, 0xCFC
    W32(c.esp + 0x14u, c.ecx);  // 005A83F6 mov [esp+0x14], ecx
    c.eax = R32(c.ebp + 0x8u);  // 005A83FA mov eax, [ebp+0x08]
    c.edx = c.esi - 0x1u;  // 005A83FD lea edx, [esi-0x01]
    if (c.edx >= c.eax) {  // 005A8402 jb 0x005A8410
        c.eax = c.esi + 0x3u;  // 005A8404 lea eax, [esi+0x03]
        Push(c, c.eax);  // 005A8407 push eax
        Push(c, c.esi);  // 005A8408 push esi
        c.ecx = c.ebp;  // 005A8409 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x005A8410);  // 005A840B call 0x00015A90
    }
    c.ebp = R32(c.ebp);  // 005A8410 mov ebp, [ebp]
    c.ecx = R32(c.ebp + c.edi * 1);  // 005A8413 mov ecx, [ebp+edi*1]
    c.ebp = c.ebp + c.edi;  // 005A8417 add ebp, edi
    Push(c, c.ecx);  // 005A8419 push ecx
    CallAt(c, 0x0011DB20, 0x005A841F);  // 005A841A call 0x0011DB20
    c.ebp = c.eax;  // 005A841F mov ebp, eax
    c.esp = c.esp + 0x4u;  // 005A8421 add esp, 0x04
    if (c.ebp == 0) {  // 005A8426 jnz 0x005A842D
        c.ebp = 0x922E94u;  // 005A8428 mov ebp, 0x922E94
    }
    Push(c, 0x226A4D8Bu);  // 005A842D push 0x226A4D8B
    c.ecx = c.ebp;  // 005A8432 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x005A8439);  // 005A8434 call 0x0011DB70
    if (c.eax == 0) {  // 005A843B jnz 0x005A8474
        LoadSS(c, 0, R32(0x922EB8u));  // 005A843D movss xmm0, dword ptr [0x00922EB8]
        c.edx = c.esp + 0x444u;  // 005A8445 lea edx, [esp+0x444]
        Push(c, c.edx);  // 005A844C push edx
        Push(c, 0x226A4D8Bu);  // 005A844D push 0x226A4D8B
        c.ecx = c.ebp;  // 005A8452 mov ecx, ebp
        W32(c.esp + 0x44Cu, c.xmm[0].u[0]);  // 005A8454 movss [esp+0x44C], xmm0
        W32(c.esp + 0x450u, c.xmm[0].u[0]);  // 005A845D movss [esp+0x450], xmm0
        W32(c.esp + 0x454u, c.xmm[0].u[0]);  // 005A8466 movss [esp+0x454], xmm0
        CallAt(c, 0x005B41B0, 0x005A8474);  // 005A846F call 0x005B41B0
    }
    c.ebp = R32(0x921E54u);  // 005A8474 mov ebp, [0x00921E54]
    c.ebx = R32(c.eax);  // 005A847A mov ebx, [eax]
    c.ecx = R32(c.ebp + 0xD04u);  // 005A847C mov ecx, [ebp+0xD04]
    c.ebp = c.ebp + 0xCFCu;  // 005A8482 add ebp, 0xCFC
    c.eax = c.esi - 0x1u;  // 005A8488 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 005A848D jnb 0x005A8496
        c.eax = R32(c.ebp);  // 005A848F mov eax, [ebp]
        c.eax = c.eax + c.edi;  // 005A8492 add eax, edi
        goto loc_005A84A9;  // 005A8494 jmp 0x005A84A9
    }
    c.ecx = c.esi + 0x3u;  // 005A8496 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005A8499 push ecx
    Push(c, c.esi);  // 005A849A push esi
    c.ecx = c.ebp;  // 005A849B mov ecx, ebp
    CallAt(c, 0x00015A90, 0x005A84A2);  // 005A849D call 0x00015A90
    c.eax = R32(c.ebp);  // 005A84A2 mov eax, [ebp]
    c.ecx = c.edi;  // 005A84A5 mov ecx, edi
    c.eax = c.eax + c.ecx;  // 005A84A7 add eax, ecx
loc_005A84A9:
    c.edx = R32(c.esp + 0x14u);  // 005A84A9 mov edx, [esp+0x14]
    c.eax = R32(c.eax);  // 005A84AD mov eax, [eax]
    Push(c, 0x1u);  // 005A84AF push 0x01
    Push(c, c.edx);  // 005A84B1 push edx
    Push(c, c.ebx);  // 005A84B2 push ebx
    Push(c, c.eax);  // 005A84B3 push eax
    CallAt(c, R32(0x9226F8u), 0x005A84BA);  // 005A84B4 call [0x009226F8]
    c.esp = c.esp + 0x10u;  // 005A84BA add esp, 0x10
    c.edi = c.edi + 0x4u;  // 005A84BD add edi, 0x04
    c.esi = c.esi + 1u;  // 005A84C0 inc esi
    c.ecx = 0u;  // 005A84C1 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 005A84C3 lea eax, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x6u)) ? 1u : 0u);  // 005A84C9 setl cl
    c.eax = c.ecx;  // 005A84CC mov eax, ecx
    if (c.eax != 0) goto loc_005A8360;  // 005A84D0 jnz 0x005A8360
    c.esi = 0u;  // 005A84D6 xor esi, esi
    goto loc_005A84E0;  // 005A84D8 jmp 0x005A84E0
loc_005A84E0:
    c.edi = R32(0x921E54u);  // 005A84E0 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xD04u);  // 005A84E6 mov eax, [edi+0xD04]
    c.edi = c.edi + 0xCFCu;  // 005A84EC add edi, 0xCFC
    ua = c.esi; ub = c.eax;
    c.ecx = c.esi * 4;  // 005A84F4 lea ecx, [esi*4]
    c.ebx = c.ecx;  // 005A84FB mov ebx, ecx
    if (ua < ub) {  // 005A84FD jnb 0x005A8505
        c.eax = R32(c.edi);  // 005A84FF mov eax, [edi]
        c.eax = c.eax + c.ecx;  // 005A8501 add eax, ecx
        goto loc_005A8518;  // 005A8503 jmp 0x005A8518
    }
    c.eax = c.esi + 0x1u;  // 005A8505 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 005A8508 lea edx, [eax+0x03]
    Push(c, c.edx);  // 005A850B push edx
    Push(c, c.eax);  // 005A850C push eax
    c.ecx = c.edi;  // 005A850D mov ecx, edi
    CallAt(c, 0x00015A90, 0x005A8514);  // 005A850F call 0x00015A90
    c.eax = R32(c.edi);  // 005A8514 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 005A8516 add eax, ebx
loc_005A8518:
    c.ecx = R32(0x921E54u);  // 005A8518 mov ecx, [0x00921E54]
    c.ecx = R32(c.ecx + 0xA20u);  // 005A851E mov ecx, [ecx+0xA20]
    c.eax = R32(c.eax);  // 005A8524 mov eax, [eax]
    Push(c, c.ecx);  // 005A8526 push ecx
    Push(c, c.eax);  // 005A8527 push eax
    CallAt(c, R32(0x9224FCu), 0x005A852E);  // 005A8528 call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 005A852E add esp, 0x08
    c.esi = c.esi + 1u;  // 005A8531 inc esi
    c.eax = 0u;  // 005A8532 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x6u)) ? 1u : 0u);  // 005A8537 setl al
    if (c.eax != 0) goto loc_005A84E0;  // 005A853C jnz 0x005A84E0
    Push(c, 0x8077A8u);  // 005A853E push 0x8077A8
    c.ecx = c.esp + 0x104u;  // 005A8543 lea ecx, [esp+0x104]
    CallAt(c, 0x0011EB50, 0x005A854F);  // 005A854A call 0x0011EB50
    Push(c, 0x8077A8u);  // 005A854F push 0x8077A8
    c.ecx = c.esp + 0xFCu;  // 005A8554 lea ecx, [esp+0xFC]
    W32(c.esp + 0x55Cu, 0x7Cu);  // 005A855B mov dword ptr [esp+0x55C], 0x7C
    CallAt(c, 0x0011EB50, 0x005A856B);  // 005A8566 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 005A856B movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(0x921E54u);  // 005A8573 mov edx, [0x00921E54]
    W8(c.esp + 0x558u, uint8_t(0x7Du));  // 005A8579 mov byte ptr [esp+0x558], 0x7D
    W32(c.esp + 0x2B8u, c.xmm[0].u[0]);  // 005A8581 movss [esp+0x2B8], xmm0
    W32(c.esp + 0x2BCu, c.xmm[0].u[0]);  // 005A858A movss [esp+0x2BC], xmm0
    W32(c.esp + 0x2C0u, c.xmm[0].u[0]);  // 005A8593 movss [esp+0x2C0], xmm0
    c.eax = R32(c.edx + 0x8ACu);  // 005A859C mov eax, [edx+0x8AC]
    c.ecx = c.esp + 0x100u;  // 005A85A2 lea ecx, [esp+0x100]
    Push(c, c.ecx);  // 005A85A9 push ecx
    c.edx = c.esp + 0x2BCu;  // 005A85AA lea edx, [esp+0x2BC]
    Push(c, c.edx);  // 005A85B1 push edx
    Push(c, c.eax);  // 005A85B2 push eax
    CallAt(c, R32(0x922620u), 0x005A85B9);  // 005A85B3 call [0x00922620]
    c.ecx = R32(c.esp + 0x2C8u);  // 005A85B9 mov ecx, [esp+0x2C8]
    c.eax = R32(c.esp + 0x2C4u);  // 005A85C0 mov eax, [esp+0x2C4]
    c.edx = R32(c.esp + 0x2CCu);  // 005A85C7 mov edx, [esp+0x2CC]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A85CE movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x46Cu, c.ecx);  // 005A85D6 mov [esp+0x46C], ecx
    W32(c.esp + 0x468u, c.eax);  // 005A85DD mov [esp+0x468], eax
    c.eax = R32(0x921E54u);  // 005A85E4 mov eax, [0x00921E54]
    W32(c.esp + 0x470u, c.edx);  // 005A85E9 mov [esp+0x470], edx
    c.ecx = c.esp + 0x104u;  // 005A85F0 lea ecx, [esp+0x104]
    Push(c, c.ecx);  // 005A85F7 push ecx
    c.edx = c.esp + 0x28Cu;  // 005A85F8 lea edx, [esp+0x28C]
    W32(c.esp + 0x28Cu, c.xmm[0].u[0]);  // 005A85FF movss [esp+0x28C], xmm0
    W32(c.esp + 0x290u, c.xmm[0].u[0]);  // 005A8608 movss [esp+0x290], xmm0
    W32(c.esp + 0x294u, c.xmm[0].u[0]);  // 005A8611 movss [esp+0x294], xmm0
    c.eax = R32(c.eax + 0x8ACu);  // 005A861A mov eax, [eax+0x8AC]
    Push(c, c.edx);  // 005A8620 push edx
    Push(c, c.eax);  // 005A8621 push eax
    CallAt(c, R32(0x92261Cu), 0x005A8628);  // 005A8622 call [0x0092261C]
    c.eax = R32(c.esp + 0x294u);  // 005A8628 mov eax, [esp+0x294]
    c.esi = R32(0x921E54u);  // 005A862F mov esi, [0x00921E54]
    c.ecx = R32(c.esp + 0x298u);  // 005A8635 mov ecx, [esp+0x298]
    c.edx = R32(c.esp + 0x29Cu);  // 005A863C mov edx, [esp+0x29C]
    c.esi = c.esi + 0xCFCu;  // 005A8643 add esi, 0xCFC
    W32(c.esp + 0x48Cu, c.eax);  // 005A8649 mov [esp+0x48C], eax
    W32(c.esp + 0x490u, c.ecx);  // 005A8650 mov [esp+0x490], ecx
    W32(c.esp + 0x494u, c.edx);  // 005A8657 mov [esp+0x494], edx
    c.eax = R32(c.esi + 0x8u);  // 005A865E mov eax, [esi+0x08]
    c.ebp = 0x4u;  // 005A8661 mov ebp, 0x04
    c.esp = c.esp + 0x18u;  // 005A8666 add esp, 0x18
    ua = c.eax; ub = c.ebp;
    c.ebx = 0x5u;  // 005A866B mov ebx, 0x05
    if (ua <= ub) {  // 005A8670 jnbe 0x005A867C
        Push(c, 0x8u);  // 005A8672 push 0x08
        Push(c, c.ebx);  // 005A8674 push ebx
        c.ecx = c.esi;  // 005A8675 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A867C);  // 005A8677 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A867C mov eax, [esi]
    Push(c, 0x1u);  // 005A867E push 0x01
    c.ecx = c.esp + 0x460u;  // 005A8680 lea ecx, [esp+0x460]
    Push(c, c.ecx);  // 005A8687 push ecx
    c.eax = c.eax + 0x10u;  // 005A8688 add eax, 0x10
    c.eax = R32(c.eax);  // 005A868B mov eax, [eax]
    c.edx = c.esp + 0x47Cu;  // 005A868D lea edx, [esp+0x47C]
    Push(c, c.edx);  // 005A8694 push edx
    Push(c, c.eax);  // 005A8695 push eax
    CallAt(c, R32(0x9226F8u), 0x005A869C);  // 005A8696 call [0x009226F8]
    c.esp = c.esp + 0x10u;  // 005A869C add esp, 0x10
    c.ecx = c.esp + 0xF8u;  // 005A869F lea ecx, [esp+0xF8]
    W8(c.esp + 0x558u, uint8_t(0x7Cu));  // 005A86A6 mov byte ptr [esp+0x558], 0x7C
    CallAt(c, 0x0011D640, 0x005A86B3);  // 005A86AE call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 005A86B3 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x100u;  // 005A86B6 lea ecx, [esp+0x100]
    W32(c.esp + 0x558u, c.edi);  // 005A86BD mov [esp+0x558], edi
    CallAt(c, 0x0011D640, 0x005A86C9);  // 005A86C4 call 0x0011D640
    Push(c, 0x8077A8u);  // 005A86C9 push 0x8077A8
    c.ecx = c.esp + 0x10Cu;  // 005A86CE lea ecx, [esp+0x10C]
    CallAt(c, 0x0011EB50, 0x005A86DA);  // 005A86D5 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005A86DA xorps xmm0, xmm0
    c.esi = R32(0x921E54u);  // 005A86DD mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A86E3 add esi, 0xCFC
    W32(c.esp + 0x558u, 0x7Eu);  // 005A86E9 mov dword ptr [esp+0x558], 0x7E
    W32(c.esp + 0x48Cu, c.xmm[0].u[0]);  // 005A86F4 movss [esp+0x48C], xmm0
    W32(c.esp + 0x490u, c.xmm[0].u[0]);  // 005A86FD movss [esp+0x490], xmm0
    W32(c.esp + 0x494u, c.xmm[0].u[0]);  // 005A8706 movss [esp+0x494], xmm0
    W32(c.esp + 0x3FCu, c.xmm[0].u[0]);  // 005A870F movss [esp+0x3FC], xmm0
    W32(c.esp + 0x400u, c.xmm[0].u[0]);  // 005A8718 movss [esp+0x400], xmm0
    W32(c.esp + 0x404u, c.xmm[0].u[0]);  // 005A8721 movss [esp+0x404], xmm0
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 005A872D jnbe 0x005A8739
        Push(c, 0x8u);  // 005A872F push 0x08
        Push(c, c.ebx);  // 005A8731 push ebx
        c.ecx = c.esi;  // 005A8732 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8739);  // 005A8734 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8739 mov eax, [esi]
    c.ecx = R32(0x921E54u);  // 005A873B mov ecx, [0x00921E54]
    c.ecx = R32(c.ecx + 0x8ACu);  // 005A8741 mov ecx, [ecx+0x8AC]
    Push(c, 0x1u);  // 005A8747 push 0x01
    c.edx = c.esp + 0x490u;  // 005A8749 lea edx, [esp+0x490]
    Push(c, c.edx);  // 005A8750 push edx
    c.edx = c.esp + 0x404u;  // 005A8751 lea edx, [esp+0x404]
    Push(c, c.edx);  // 005A8758 push edx
    c.edx = c.esp + 0x114u;  // 005A8759 lea edx, [esp+0x114]
    Push(c, c.edx);  // 005A8760 push edx
    c.eax = c.eax + 0x10u;  // 005A8761 add eax, 0x10
    c.eax = R32(c.eax);  // 005A8764 mov eax, [eax]
    Push(c, c.ecx);  // 005A8766 push ecx
    Push(c, c.eax);  // 005A8767 push eax
    CallAt(c, R32(0x9224F4u), 0x005A876E);  // 005A8768 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 005A876E add esp, 0x18
    c.ecx = c.esp + 0x108u;  // 005A8771 lea ecx, [esp+0x108]
    W32(c.esp + 0x558u, c.edi);  // 005A8778 mov [esp+0x558], edi
    CallAt(c, 0x0011D640, 0x005A8784);  // 005A877F call 0x0011D640
    c.esi = R32(0x921E54u);  // 005A8784 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A878A mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8790 add esi, 0xCFC
    c.edi = 0x2u;  // 005A8796 mov edi, 0x02
    if (c.eax <= c.edi) {  // 005A879D jnbe 0x005A87AA
        Push(c, 0x6u);  // 005A879F push 0x06
        Push(c, 0x3u);  // 005A87A1 push 0x03
        c.ecx = c.esi;  // 005A87A3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A87AA);  // 005A87A5 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A87AA mov esi, [esi]
    Push(c, c.ecx);  // 005A87AC push ecx
    c.esi = c.esi + 0x8u;  // 005A87AD add esi, 0x08
    W32(c.esp + 0x14u, c.esp);  // 005A87B0 mov [esp+0x14], esp
    c.ecx = R32(c.esi);  // 005A87B4 mov ecx, [esi]
    c.eax = c.esp;  // 005A87B6 mov eax, esp
    W32(c.eax, c.ecx);  // 005A87B8 mov [eax], ecx
    CallAt(c, 0x001A3ED0, 0x005A87BF);  // 005A87BA call 0x001A3ED0
    c.edx = R32(0x8C9188u);  // 005A87BF mov edx, [0x008C9188]
    W32(c.eax, c.edx);  // 005A87C5 mov [eax], edx
    c.esi = R32(0x921E54u);  // 005A87C7 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A87CD mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A87D3 add esi, 0xCFC
    c.esp = c.esp + 0x4u;  // 005A87D9 add esp, 0x04
    if (c.eax <= c.ebx) {  // 005A87DE jnbe 0x005A87EB
        Push(c, 0x9u);  // 005A87E0 push 0x09
        Push(c, 0x6u);  // 005A87E2 push 0x06
        c.ecx = c.esi;  // 005A87E4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A87EB);  // 005A87E6 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A87EB mov eax, [esi]
    Push(c, c.ecx);  // 005A87ED push ecx
    c.eax = c.eax + 0x14u;  // 005A87EE add eax, 0x14
    W32(c.esp + 0x14u, c.esp);  // 005A87F1 mov [esp+0x14], esp
    c.eax = R32(c.eax);  // 005A87F5 mov eax, [eax]
    c.ecx = c.esp;  // 005A87F7 mov ecx, esp
    W32(c.ecx, c.eax);  // 005A87F9 mov [ecx], eax
    CallAt(c, 0x001A3ED0, 0x005A8800);  // 005A87FB call 0x001A3ED0
    c.ecx = R32(0x8C9194u);  // 005A8800 mov ecx, [0x008C9194]
    W32(c.eax, c.ecx);  // 005A8806 mov [eax], ecx
    c.esi = R32(0x921E54u);  // 005A8808 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A880E mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8814 add esi, 0xCFC
    c.esp = c.esp + 0x4u;  // 005A881A add esp, 0x04
    if (int32_t(c.eax) == 0) {  // 005A881F jnbe 0x005A882B
        Push(c, c.ebp);  // 005A8821 push ebp
        Push(c, 0x1u);  // 005A8822 push 0x01
        c.ecx = c.esi;  // 005A8824 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A882B);  // 005A8826 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A882B mov esi, [esi]
    c.edx = R32(c.esi);  // 005A882D mov edx, [esi]
    Push(c, 0xCu);  // 005A882F push 0x0C
    W32(c.esp + 0x114u, c.edx);  // 005A8831 mov [esp+0x114], edx
    CallAt(c, R32(0x922928u), 0x005A883E);  // 005A8838 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A883E add esp, 0x04
    if (c.eax != 0) {  // 005A8843 jz 0x005A8864
        W32(c.eax, 0x7F48D4u);  // 005A8845 mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A884B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5673C0u);  // 005A8851 mov dword ptr [eax+0x04], 0x5673C0
        c.ecx = R32(c.esp + 0x110u);  // 005A8858 mov ecx, [esp+0x110]
        W32(c.eax + 0x8u, c.ecx);  // 005A885F mov [eax+0x08], ecx
        goto loc_005A8866;  // 005A8862 jmp 0x005A8866
    }
    c.eax = 0u;  // 005A8864 xor eax, eax
loc_005A8866:
    c.edx = R32(c.esp + 0x110u);  // 005A8866 mov edx, [esp+0x110]
    Push(c, 0x0u);  // 005A886D push 0x00
    Push(c, c.eax);  // 005A886F push eax
    Push(c, c.edx);  // 005A8870 push edx
    Push(c, 0x0u);  // 005A8871 push 0x00
    Push(c, 0x0u);  // 005A8873 push 0x00
    Push(c, 0x0u);  // 005A8875 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A887D);  // 005A8877 call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005A887D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8883 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8889 add esi, 0xCFC
    c.esp = c.esp + 0x18u;  // 005A888F add esp, 0x18
    if (c.eax <= 0x1u) {  // 005A8895 jnbe 0x005A88A0
        Push(c, c.ebx);  // 005A8897 push ebx
        Push(c, c.edi);  // 005A8898 push edi
        c.ecx = c.esi;  // 005A8899 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A88A0);  // 005A889B call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A88A0 mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 005A88A2 add eax, ebp
    c.eax = R32(c.eax);  // 005A88A4 mov eax, [eax]
    Push(c, 0xCu);  // 005A88A6 push 0x0C
    W32(c.esp + 0x11Cu, c.eax);  // 005A88A8 mov [esp+0x11C], eax
    CallAt(c, R32(0x922928u), 0x005A88B5);  // 005A88AF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A88B5 add esp, 0x04
    if (c.eax != 0) {  // 005A88BA jz 0x005A88DB
        W32(c.eax, 0x7F48D4u);  // 005A88BC mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A88C2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56A370u);  // 005A88C8 mov dword ptr [eax+0x04], 0x56A370
        c.ecx = R32(c.esp + 0x118u);  // 005A88CF mov ecx, [esp+0x118]
        W32(c.eax + 0x8u, c.ecx);  // 005A88D6 mov [eax+0x08], ecx
        goto loc_005A88DD;  // 005A88D9 jmp 0x005A88DD
    }
    c.eax = 0u;  // 005A88DB xor eax, eax
loc_005A88DD:
    c.edx = R32(c.esp + 0x118u);  // 005A88DD mov edx, [esp+0x118]
    Push(c, 0x0u);  // 005A88E4 push 0x00
    Push(c, c.eax);  // 005A88E6 push eax
    Push(c, c.edx);  // 005A88E7 push edx
    Push(c, 0x0u);  // 005A88E8 push 0x00
    Push(c, 0x0u);  // 005A88EA push 0x00
    Push(c, 0x0u);  // 005A88EC push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A88F4);  // 005A88EE call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005A88F4 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A88FA mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8900 add esi, 0xCFC
    c.esp = c.esp + 0x18u;  // 005A8906 add esp, 0x18
    if (c.eax <= c.edi) {  // 005A890B jnbe 0x005A8918
        Push(c, 0x6u);  // 005A890D push 0x06
        Push(c, 0x3u);  // 005A890F push 0x03
        c.ecx = c.esi;  // 005A8911 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8918);  // 005A8913 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8918 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 005A891A add eax, 0x08
    c.eax = R32(c.eax);  // 005A891D mov eax, [eax]
    Push(c, 0xCu);  // 005A891F push 0x0C
    W32(c.esp + 0x124u, c.eax);  // 005A8921 mov [esp+0x124], eax
    CallAt(c, R32(0x922928u), 0x005A892E);  // 005A8928 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A892E add esp, 0x04
    if (c.eax != 0) {  // 005A8933 jz 0x005A8954
        W32(c.eax, 0x7F48D4u);  // 005A8935 mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A893B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x57E9D0u);  // 005A8941 mov dword ptr [eax+0x04], 0x57E9D0
        c.ecx = R32(c.esp + 0x120u);  // 005A8948 mov ecx, [esp+0x120]
        W32(c.eax + 0x8u, c.ecx);  // 005A894F mov [eax+0x08], ecx
        goto loc_005A8956;  // 005A8952 jmp 0x005A8956
    }
    c.eax = 0u;  // 005A8954 xor eax, eax
loc_005A8956:
    c.edx = R32(c.esp + 0x120u);  // 005A8956 mov edx, [esp+0x120]
    Push(c, 0x0u);  // 005A895D push 0x00
    Push(c, c.eax);  // 005A895F push eax
    Push(c, c.edx);  // 005A8960 push edx
    Push(c, 0x0u);  // 005A8961 push 0x00
    Push(c, 0x0u);  // 005A8963 push 0x00
    Push(c, 0x0u);  // 005A8965 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A896D);  // 005A8967 call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005A896D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8973 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8979 add esi, 0xCFC
    c.esp = c.esp + 0x18u;  // 005A897F add esp, 0x18
    if (c.eax <= 0x3u) {  // 005A8985 jnbe 0x005A8991
        Push(c, 0x7u);  // 005A8987 push 0x07
        Push(c, c.ebp);  // 005A8989 push ebp
        c.ecx = c.esi;  // 005A898A mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8991);  // 005A898C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8991 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 005A8993 add eax, 0x0C
    c.eax = R32(c.eax);  // 005A8996 mov eax, [eax]
    Push(c, 0xCu);  // 005A8998 push 0x0C
    W32(c.esp + 0x12Cu, c.eax);  // 005A899A mov [esp+0x12C], eax
    CallAt(c, R32(0x922928u), 0x005A89A7);  // 005A89A1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A89A7 add esp, 0x04
    if (c.eax != 0) {  // 005A89AC jz 0x005A89CD
        W32(c.eax, 0x7F48D4u);  // 005A89AE mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A89B4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56A470u);  // 005A89BA mov dword ptr [eax+0x04], 0x56A470
        c.ecx = R32(c.esp + 0x128u);  // 005A89C1 mov ecx, [esp+0x128]
        W32(c.eax + 0x8u, c.ecx);  // 005A89C8 mov [eax+0x08], ecx
        goto loc_005A89CF;  // 005A89CB jmp 0x005A89CF
    }
    c.eax = 0u;  // 005A89CD xor eax, eax
loc_005A89CF:
    c.edx = R32(c.esp + 0x128u);  // 005A89CF mov edx, [esp+0x128]
    Push(c, 0x0u);  // 005A89D6 push 0x00
    Push(c, c.eax);  // 005A89D8 push eax
    Push(c, c.edx);  // 005A89D9 push edx
    Push(c, 0x0u);  // 005A89DA push 0x00
    Push(c, 0x0u);  // 005A89DC push 0x00
    Push(c, 0x0u);  // 005A89DE push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A89E6);  // 005A89E0 call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005A89E6 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A89EC mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A89F2 add esi, 0xCFC
    c.esp = c.esp + 0x18u;  // 005A89F8 add esp, 0x18
    if (c.eax <= c.ebp) {  // 005A89FD jnbe 0x005A8A09
        Push(c, 0x8u);  // 005A89FF push 0x08
        Push(c, c.ebx);  // 005A8A01 push ebx
        c.ecx = c.esi;  // 005A8A02 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8A09);  // 005A8A04 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8A09 mov eax, [esi]
    c.eax = c.eax + 0x10u;  // 005A8A0B add eax, 0x10
    c.eax = R32(c.eax);  // 005A8A0E mov eax, [eax]
    Push(c, 0xCu);  // 005A8A10 push 0x0C
    W32(c.esp + 0x134u, c.eax);  // 005A8A12 mov [esp+0x134], eax
    CallAt(c, R32(0x922928u), 0x005A8A1F);  // 005A8A19 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A8A1F add esp, 0x04
    if (c.eax != 0) {  // 005A8A24 jz 0x005A8A45
        W32(c.eax, 0x7F48D4u);  // 005A8A26 mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A8A2C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56A5D0u);  // 005A8A32 mov dword ptr [eax+0x04], 0x56A5D0
        c.ecx = R32(c.esp + 0x130u);  // 005A8A39 mov ecx, [esp+0x130]
        W32(c.eax + 0x8u, c.ecx);  // 005A8A40 mov [eax+0x08], ecx
        goto loc_005A8A47;  // 005A8A43 jmp 0x005A8A47
    }
    c.eax = 0u;  // 005A8A45 xor eax, eax
loc_005A8A47:
    c.edx = R32(c.esp + 0x130u);  // 005A8A47 mov edx, [esp+0x130]
    Push(c, 0x0u);  // 005A8A4E push 0x00
    Push(c, c.eax);  // 005A8A50 push eax
    Push(c, c.edx);  // 005A8A51 push edx
    Push(c, 0x0u);  // 005A8A52 push 0x00
    Push(c, 0x0u);  // 005A8A54 push 0x00
    Push(c, 0x0u);  // 005A8A56 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A8A5E);  // 005A8A58 call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005A8A5E mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8A64 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8A6A add esi, 0xCFC
    c.esp = c.esp + 0x18u;  // 005A8A70 add esp, 0x18
    if (c.eax <= c.ebx) {  // 005A8A75 jnbe 0x005A8A82
        Push(c, 0x9u);  // 005A8A77 push 0x09
        Push(c, 0x6u);  // 005A8A79 push 0x06
        c.ecx = c.esi;  // 005A8A7B mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8A82);  // 005A8A7D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8A82 mov eax, [esi]
    c.eax = c.eax + 0x14u;  // 005A8A84 add eax, 0x14
    c.eax = R32(c.eax);  // 005A8A87 mov eax, [eax]
    Push(c, 0xCu);  // 005A8A89 push 0x0C
    W32(c.esp + 0x13Cu, c.eax);  // 005A8A8B mov [esp+0x13C], eax
    CallAt(c, R32(0x922928u), 0x005A8A98);  // 005A8A92 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A8A98 add esp, 0x04
    if (c.eax != 0) {  // 005A8A9D jz 0x005A8ABE
        W32(c.eax, 0x7F48D4u);  // 005A8A9F mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A8AA5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56A510u);  // 005A8AAB mov dword ptr [eax+0x04], 0x56A510
        c.ecx = R32(c.esp + 0x138u);  // 005A8AB2 mov ecx, [esp+0x138]
        W32(c.eax + 0x8u, c.ecx);  // 005A8AB9 mov [eax+0x08], ecx
        goto loc_005A8AC0;  // 005A8ABC jmp 0x005A8AC0
    }
    c.eax = 0u;  // 005A8ABE xor eax, eax
loc_005A8AC0:
    c.edx = R32(c.esp + 0x138u);  // 005A8AC0 mov edx, [esp+0x138]
    Push(c, 0x0u);  // 005A8AC7 push 0x00
    Push(c, c.eax);  // 005A8AC9 push eax
    Push(c, c.edx);  // 005A8ACA push edx
    Push(c, 0x0u);  // 005A8ACB push 0x00
    Push(c, 0x0u);  // 005A8ACD push 0x00
    Push(c, 0x0u);  // 005A8ACF push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A8AD7);  // 005A8AD1 call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005A8AD7 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8ADD mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8AE3 add esi, 0xCFC
    c.esp = c.esp + 0x18u;  // 005A8AE9 add esp, 0x18
    if (c.eax <= c.ebx) {  // 005A8AEE jnbe 0x005A8AFB
        Push(c, 0x9u);  // 005A8AF0 push 0x09
        Push(c, 0x6u);  // 005A8AF2 push 0x06
        c.ecx = c.esi;  // 005A8AF4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8AFB);  // 005A8AF6 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8AFB mov eax, [esi]
    c.eax = c.eax + 0x14u;  // 005A8AFD add eax, 0x14
    c.eax = R32(c.eax);  // 005A8B00 mov eax, [eax]
    Push(c, 0xCu);  // 005A8B02 push 0x0C
    W32(c.esp + 0x144u, c.eax);  // 005A8B04 mov [esp+0x144], eax
    CallAt(c, R32(0x922928u), 0x005A8B11);  // 005A8B0B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A8B11 add esp, 0x04
    if (c.eax != 0) {  // 005A8B16 jz 0x005A8B37
        W32(c.eax, 0x7F48D4u);  // 005A8B18 mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A8B1E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x59D4F0u);  // 005A8B24 mov dword ptr [eax+0x04], 0x59D4F0
        c.ecx = R32(c.esp + 0x140u);  // 005A8B2B mov ecx, [esp+0x140]
        W32(c.eax + 0x8u, c.ecx);  // 005A8B32 mov [eax+0x08], ecx
        goto loc_005A8B39;  // 005A8B35 jmp 0x005A8B39
    }
    c.eax = 0u;  // 005A8B37 xor eax, eax
loc_005A8B39:
    c.edx = R32(c.esp + 0x140u);  // 005A8B39 mov edx, [esp+0x140]
    Push(c, 0x0u);  // 005A8B40 push 0x00
    Push(c, c.eax);  // 005A8B42 push eax
    Push(c, c.edx);  // 005A8B43 push edx
    Push(c, 0x0u);  // 005A8B44 push 0x00
    Push(c, 0x0u);  // 005A8B46 push 0x00
    Push(c, 0x0u);  // 005A8B48 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A8B50);  // 005A8B4A call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005A8B50 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8B56 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8B5C add esi, 0xCFC
    c.esp = c.esp + 0x18u;  // 005A8B62 add esp, 0x18
    if (int32_t(c.eax) == 0) {  // 005A8B67 jnbe 0x005A8B73
        Push(c, c.ebp);  // 005A8B69 push ebp
        Push(c, 0x1u);  // 005A8B6A push 0x01
        c.ecx = c.esi;  // 005A8B6C mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8B73);  // 005A8B6E call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A8B73 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A8B79 mov eax, [edi+0xC9C]
    c.esi = R32(c.esi);  // 005A8B7F mov esi, [esi]
    c.edi = c.edi + 0xC94u;  // 005A8B81 add edi, 0xC94
    if (int32_t(c.eax) == 0) {  // 005A8B89 jnbe 0x005A8B95
        Push(c, c.ebp);  // 005A8B8B push ebp
        Push(c, 0x1u);  // 005A8B8C push 0x01
        c.ecx = c.edi;  // 005A8B8E mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A8B95);  // 005A8B90 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8B95 mov eax, [esi]
    c.edi = R32(c.edi);  // 005A8B97 mov edi, [edi]
    W32(c.edi, c.eax);  // 005A8B99 mov [edi], eax
    c.esi = R32(0x921E54u);  // 005A8B9B mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A8BA1 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A8BA7 add esi, 0xC94
    if (int32_t(c.eax) == 0) {  // 005A8BAF jnbe 0x005A8BBB
        Push(c, c.ebp);  // 005A8BB1 push ebp
        Push(c, 0x1u);  // 005A8BB2 push 0x01
        c.ecx = c.esi;  // 005A8BB4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8BBB);  // 005A8BB6 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A8BBB mov esi, [esi]
    c.esi = R32(c.esi);  // 005A8BBD mov esi, [esi]
    Push(c, 0x8077A0u);  // 005A8BBF push 0x8077A0
    Push(c, c.esi);  // 005A8BC4 push esi
    W32(c.esp + 0x4E8u, c.esi);  // 005A8BC5 mov [esp+0x4E8], esi
    CallAt(c, 0x0011DB20, 0x005A8BD1);  // 005A8BCC call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A8BD1 add esp, 0x04
    if (c.eax == 0) {  // 005A8BD6 jnz 0x005A8BDD
        c.eax = 0x922E94u;  // 005A8BD8 mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A8BDD push 0xCD4EFD7
    c.ecx = c.eax;  // 005A8BE2 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A8BE9);  // 005A8BE4 call 0x00458DA0
    c.ecx = c.eax;  // 005A8BE9 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A8BF0);  // 005A8BEB call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A8BF0 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8BF6 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8BFC add esi, 0xCFC
    if (c.eax <= c.ebp) {  // 005A8C04 jnbe 0x005A8C10
        Push(c, 0x8u);  // 005A8C06 push 0x08
        Push(c, c.ebx);  // 005A8C08 push ebx
        c.ecx = c.esi;  // 005A8C09 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8C10);  // 005A8C0B call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A8C10 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005A8C16 mov esi, [esi]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A8C18 mov eax, [edi+0xC9C]
    c.edi = c.edi + 0xC94u;  // 005A8C1E add edi, 0xC94
    c.esi = c.esi + 0x10u;  // 005A8C24 add esi, 0x10
    if (c.eax <= 0x1u) {  // 005A8C2A jnbe 0x005A8C36
        Push(c, c.ebx);  // 005A8C2C push ebx
        Push(c, 0x2u);  // 005A8C2D push 0x02
        c.ecx = c.edi;  // 005A8C2F mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A8C36);  // 005A8C31 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A8C36 mov eax, [edi]
    c.ecx = R32(c.esi);  // 005A8C38 mov ecx, [esi]
    c.eax = c.eax + c.ebp;  // 005A8C3A add eax, ebp
    W32(c.eax, c.ecx);  // 005A8C3C mov [eax], ecx
    c.esi = R32(0x921E54u);  // 005A8C3E mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A8C44 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A8C4A add esi, 0xC94
    if (c.eax <= 0x1u) {  // 005A8C53 jnbe 0x005A8C5F
        Push(c, c.ebx);  // 005A8C55 push ebx
        Push(c, 0x2u);  // 005A8C56 push 0x02
        c.ecx = c.esi;  // 005A8C58 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8C5F);  // 005A8C5A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8C5F mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 005A8C61 add eax, ebp
    c.eax = R32(c.eax);  // 005A8C63 mov eax, [eax]
    Push(c, 0x807798u);  // 005A8C65 push 0x807798
    Push(c, c.eax);  // 005A8C6A push eax
    W32(c.esp + 0x4C0u, c.eax);  // 005A8C6B mov [esp+0x4C0], eax
    CallAt(c, 0x0011DB20, 0x005A8C77);  // 005A8C72 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A8C77 add esp, 0x04
    if (c.eax == 0) {  // 005A8C7C jnz 0x005A8C83
        c.eax = 0x922E94u;  // 005A8C7E mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A8C83 push 0xCD4EFD7
    c.ecx = c.eax;  // 005A8C88 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A8C8F);  // 005A8C8A call 0x00458DA0
    c.ecx = c.eax;  // 005A8C8F mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A8C96);  // 005A8C91 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A8C96 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8C9C mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8CA2 add esi, 0xCFC
    if (c.eax <= 0x1u) {  // 005A8CAB jnbe 0x005A8CB7
        Push(c, c.ebx);  // 005A8CAD push ebx
        Push(c, 0x2u);  // 005A8CAE push 0x02
        c.ecx = c.esi;  // 005A8CB0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8CB7);  // 005A8CB2 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A8CB7 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005A8CBD mov esi, [esi]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A8CBF mov eax, [edi+0xC9C]
    c.edi = c.edi + 0xC94u;  // 005A8CC5 add edi, 0xC94
    c.esi = c.esi + c.ebp;  // 005A8CCB add esi, ebp
    if (c.eax <= 0x2u) {  // 005A8CD0 jnbe 0x005A8CDD
        Push(c, 0x6u);  // 005A8CD2 push 0x06
        Push(c, 0x3u);  // 005A8CD4 push 0x03
        c.ecx = c.edi;  // 005A8CD6 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A8CDD);  // 005A8CD8 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A8CDD mov eax, [edi]
    c.edx = R32(c.esi);  // 005A8CDF mov edx, [esi]
    c.eax = c.eax + 0x8u;  // 005A8CE1 add eax, 0x08
    W32(c.eax, c.edx);  // 005A8CE4 mov [eax], edx
    c.esi = R32(0x921E54u);  // 005A8CE6 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A8CEC mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A8CF2 add esi, 0xC94
    if (c.eax <= 0x2u) {  // 005A8CFB jnbe 0x005A8D08
        Push(c, 0x6u);  // 005A8CFD push 0x06
        Push(c, 0x3u);  // 005A8CFF push 0x03
        c.ecx = c.esi;  // 005A8D01 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8D08);  // 005A8D03 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8D08 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 005A8D0A add eax, 0x08
    c.eax = R32(c.eax);  // 005A8D0D mov eax, [eax]
    Push(c, 0x807790u);  // 005A8D0F push 0x807790
    Push(c, c.eax);  // 005A8D14 push eax
    W32(c.esp + 0x4DCu, c.eax);  // 005A8D15 mov [esp+0x4DC], eax
    CallAt(c, 0x0011DB20, 0x005A8D21);  // 005A8D1C call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A8D21 add esp, 0x04
    if (c.eax == 0) {  // 005A8D26 jnz 0x005A8D2D
        c.eax = 0x922E94u;  // 005A8D28 mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A8D2D push 0xCD4EFD7
    c.ecx = c.eax;  // 005A8D32 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A8D39);  // 005A8D34 call 0x00458DA0
    c.ecx = c.eax;  // 005A8D39 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A8D40);  // 005A8D3B call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A8D40 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8D46 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8D4C add esi, 0xCFC
    if (c.eax <= c.ebx) {  // 005A8D54 jnbe 0x005A8D61
        Push(c, 0x9u);  // 005A8D56 push 0x09
        Push(c, 0x6u);  // 005A8D58 push 0x06
        c.ecx = c.esi;  // 005A8D5A mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8D61);  // 005A8D5C call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A8D61 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005A8D67 mov esi, [esi]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A8D69 mov eax, [edi+0xC9C]
    c.edi = c.edi + 0xC94u;  // 005A8D6F add edi, 0xC94
    c.esi = c.esi + 0x14u;  // 005A8D75 add esi, 0x14
    if (c.eax <= 0x3u) {  // 005A8D7B jnbe 0x005A8D87
        Push(c, 0x7u);  // 005A8D7D push 0x07
        Push(c, c.ebp);  // 005A8D7F push ebp
        c.ecx = c.edi;  // 005A8D80 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A8D87);  // 005A8D82 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A8D87 mov eax, [edi]
    c.ecx = R32(c.esi);  // 005A8D89 mov ecx, [esi]
    c.eax = c.eax + 0xCu;  // 005A8D8B add eax, 0x0C
    W32(c.eax, c.ecx);  // 005A8D8E mov [eax], ecx
    c.esi = R32(0x921E54u);  // 005A8D90 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A8D96 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A8D9C add esi, 0xC94
    if (c.eax <= 0x3u) {  // 005A8DA5 jnbe 0x005A8DB1
        Push(c, 0x7u);  // 005A8DA7 push 0x07
        Push(c, c.ebp);  // 005A8DA9 push ebp
        c.ecx = c.esi;  // 005A8DAA mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8DB1);  // 005A8DAC call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8DB1 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 005A8DB3 add eax, 0x0C
    c.eax = R32(c.eax);  // 005A8DB6 mov eax, [eax]
    Push(c, 0x807788u);  // 005A8DB8 push 0x807788
    Push(c, c.eax);  // 005A8DBD push eax
    W32(c.esp + 0x4C8u, c.eax);  // 005A8DBE mov [esp+0x4C8], eax
    CallAt(c, 0x0011DB20, 0x005A8DCA);  // 005A8DC5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A8DCA add esp, 0x04
    if (c.eax == 0) {  // 005A8DCF jnz 0x005A8DD6
        c.eax = 0x922E94u;  // 005A8DD1 mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A8DD6 push 0xCD4EFD7
    c.ecx = c.eax;  // 005A8DDB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A8DE2);  // 005A8DDD call 0x00458DA0
    c.ecx = c.eax;  // 005A8DE2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A8DE9);  // 005A8DE4 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A8DE9 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8DEF mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8DF5 add esi, 0xCFC
    if (c.eax <= 0x2u) {  // 005A8DFE jnbe 0x005A8E0B
        Push(c, 0x6u);  // 005A8E00 push 0x06
        Push(c, 0x3u);  // 005A8E02 push 0x03
        c.ecx = c.esi;  // 005A8E04 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8E0B);  // 005A8E06 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A8E0B mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005A8E11 mov esi, [esi]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A8E13 mov eax, [edi+0xC9C]
    c.edi = c.edi + 0xC94u;  // 005A8E19 add edi, 0xC94
    c.esi = c.esi + 0x8u;  // 005A8E1F add esi, 0x08
    if (c.eax <= c.ebp) {  // 005A8E24 jnbe 0x005A8E30
        Push(c, 0x8u);  // 005A8E26 push 0x08
        Push(c, c.ebx);  // 005A8E28 push ebx
        c.ecx = c.edi;  // 005A8E29 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A8E30);  // 005A8E2B call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A8E30 mov eax, [edi]
    c.edx = R32(c.esi);  // 005A8E32 mov edx, [esi]
    c.eax = c.eax + 0x10u;  // 005A8E34 add eax, 0x10
    W32(c.eax, c.edx);  // 005A8E37 mov [eax], edx
    c.esi = R32(0x921E54u);  // 005A8E39 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A8E3F mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A8E45 add esi, 0xC94
    if (c.eax <= c.ebp) {  // 005A8E4D jnbe 0x005A8E59
        Push(c, 0x8u);  // 005A8E4F push 0x08
        Push(c, c.ebx);  // 005A8E51 push ebx
        c.ecx = c.esi;  // 005A8E52 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8E59);  // 005A8E54 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8E59 mov eax, [esi]
    c.eax = c.eax + 0x10u;  // 005A8E5B add eax, 0x10
    c.eax = R32(c.eax);  // 005A8E5E mov eax, [eax]
    Push(c, 0x807784u);  // 005A8E60 push 0x807784
    Push(c, c.eax);  // 005A8E65 push eax
    W32(c.esp + 0x4E4u, c.eax);  // 005A8E66 mov [esp+0x4E4], eax
    CallAt(c, 0x0011DB20, 0x005A8E72);  // 005A8E6D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A8E72 add esp, 0x04
    if (c.eax == 0) {  // 005A8E77 jnz 0x005A8E7E
        c.eax = 0x922E94u;  // 005A8E79 mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A8E7E push 0xCD4EFD7
    c.ecx = c.eax;  // 005A8E83 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A8E8A);  // 005A8E85 call 0x00458DA0
    c.ecx = c.eax;  // 005A8E8A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A8E91);  // 005A8E8C call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A8E91 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005A8E97 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005A8E9D add esi, 0xAE0
    if (int32_t(c.eax) == 0) {  // 005A8EA5 jnbe 0x005A8EB1
        Push(c, c.ebp);  // 005A8EA7 push ebp
        Push(c, 0x1u);  // 005A8EA8 push 0x01
        c.ecx = c.esi;  // 005A8EAA mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8EB1);  // 005A8EAC call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A8EB1 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A8EB7 mov eax, [edi+0xC9C]
    c.esi = R32(c.esi);  // 005A8EBD mov esi, [esi]
    c.edi = c.edi + 0xC94u;  // 005A8EBF add edi, 0xC94
    if (c.eax <= c.ebx) {  // 005A8EC7 jnbe 0x005A8ED4
        Push(c, 0x9u);  // 005A8EC9 push 0x09
        Push(c, 0x6u);  // 005A8ECB push 0x06
        c.ecx = c.edi;  // 005A8ECD mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A8ED4);  // 005A8ECF call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A8ED4 mov eax, [edi]
    c.ecx = R32(c.esi);  // 005A8ED6 mov ecx, [esi]
    c.eax = c.eax + 0x14u;  // 005A8ED8 add eax, 0x14
    W32(c.eax, c.ecx);  // 005A8EDB mov [eax], ecx
    c.esi = R32(0x921E54u);  // 005A8EDD mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A8EE3 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A8EE9 add esi, 0xC94
    if (c.eax <= c.ebx) {  // 005A8EF1 jnbe 0x005A8EFE
        Push(c, 0x9u);  // 005A8EF3 push 0x09
        Push(c, 0x6u);  // 005A8EF5 push 0x06
        c.ecx = c.esi;  // 005A8EF7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8EFE);  // 005A8EF9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8EFE mov eax, [esi]
    c.eax = c.eax + 0x14u;  // 005A8F00 add eax, 0x14
    c.eax = R32(c.eax);  // 005A8F03 mov eax, [eax]
    Push(c, 0x807770u);  // 005A8F05 push 0x807770
    Push(c, c.eax);  // 005A8F0A push eax
    W32(c.esp + 0x4ECu, c.eax);  // 005A8F0B mov [esp+0x4EC], eax
    CallAt(c, 0x0011DB20, 0x005A8F17);  // 005A8F12 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A8F17 add esp, 0x04
    if (c.eax == 0) {  // 005A8F1C jnz 0x005A8F23
        c.eax = 0x922E94u;  // 005A8F1E mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A8F23 push 0xCD4EFD7
    c.ecx = c.eax;  // 005A8F28 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A8F2F);  // 005A8F2A call 0x00458DA0
    c.ecx = c.eax;  // 005A8F2F mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A8F36);  // 005A8F31 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A8F36 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005A8F3C mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005A8F42 add esi, 0xAE0
    if (c.eax <= 0x3u) {  // 005A8F4B jnbe 0x005A8F57
        Push(c, 0x7u);  // 005A8F4D push 0x07
        Push(c, c.ebp);  // 005A8F4F push ebp
        c.ecx = c.esi;  // 005A8F50 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8F57);  // 005A8F52 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A8F57 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005A8F5D mov esi, [esi]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A8F5F mov eax, [edi+0xC9C]
    c.edi = c.edi + 0xC94u;  // 005A8F65 add edi, 0xC94
    c.esi = c.esi + 0xCu;  // 005A8F6B add esi, 0x0C
    if (c.eax <= 0x6u) {  // 005A8F71 jnbe 0x005A8F7E
        Push(c, 0xAu);  // 005A8F73 push 0x0A
        Push(c, 0x7u);  // 005A8F75 push 0x07
        c.ecx = c.edi;  // 005A8F77 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A8F7E);  // 005A8F79 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A8F7E mov eax, [edi]
    c.edx = R32(c.esi);  // 005A8F80 mov edx, [esi]
    c.eax = c.eax + 0x18u;  // 005A8F82 add eax, 0x18
    W32(c.eax, c.edx);  // 005A8F85 mov [eax], edx
    c.esi = R32(0x921E54u);  // 005A8F87 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A8F8D mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A8F93 add esi, 0xC94
    if (c.eax <= 0x6u) {  // 005A8F9C jnbe 0x005A8FA9
        Push(c, 0xAu);  // 005A8F9E push 0x0A
        Push(c, 0x7u);  // 005A8FA0 push 0x07
        c.ecx = c.esi;  // 005A8FA2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8FA9);  // 005A8FA4 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8FA9 mov eax, [esi]
    c.eax = c.eax + 0x18u;  // 005A8FAB add eax, 0x18
    c.eax = R32(c.eax);  // 005A8FAE mov eax, [eax]
    Push(c, 0x807758u);  // 005A8FB0 push 0x807758
    Push(c, c.eax);  // 005A8FB5 push eax
    W32(c.esp + 0x4D8u, c.eax);  // 005A8FB6 mov [esp+0x4D8], eax
    CallAt(c, 0x0011DB20, 0x005A8FC2);  // 005A8FBD call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A8FC2 add esp, 0x04
    if (c.eax == 0) {  // 005A8FC7 jnz 0x005A8FCE
        c.eax = 0x922E94u;  // 005A8FC9 mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A8FCE push 0xCD4EFD7
    c.ecx = c.eax;  // 005A8FD3 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A8FDA);  // 005A8FD5 call 0x00458DA0
    c.ecx = c.eax;  // 005A8FDA mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A8FE1);  // 005A8FDC call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A8FE1 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005A8FE7 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005A8FED add esi, 0xAE0
    if (c.eax <= c.ebp) {  // 005A8FF5 jnbe 0x005A9001
        Push(c, 0x8u);  // 005A8FF7 push 0x08
        Push(c, c.ebx);  // 005A8FF9 push ebx
        c.ecx = c.esi;  // 005A8FFA mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A9001);  // 005A8FFC call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A9001 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005A9007 mov esi, [esi]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A9009 mov eax, [edi+0xC9C]
    c.edi = c.edi + 0xC94u;  // 005A900F add edi, 0xC94
    c.ebx = 0x7u;  // 005A9015 mov ebx, 0x07
    c.esi = c.esi + 0x10u;  // 005A901A add esi, 0x10
    if (c.eax <= c.ebx) {  // 005A901F jnbe 0x005A902C
        Push(c, 0xBu);  // 005A9021 push 0x0B
        Push(c, 0x8u);  // 005A9023 push 0x08
        c.ecx = c.edi;  // 005A9025 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A902C);  // 005A9027 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A902C mov eax, [edi]
    c.ecx = R32(c.esi);  // 005A902E mov ecx, [esi]
    c.eax = c.eax + 0x1Cu;  // 005A9030 add eax, 0x1C
    W32(c.eax, c.ecx);  // 005A9033 mov [eax], ecx
    c.esi = R32(0x921E54u);  // 005A9035 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A903B mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A9041 add esi, 0xC94
    if (c.eax <= c.ebx) {  // 005A9049 jnbe 0x005A9056
        Push(c, 0xBu);  // 005A904B push 0x0B
        Push(c, 0x8u);  // 005A904D push 0x08
        c.ecx = c.esi;  // 005A904F mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A9056);  // 005A9051 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A9056 mov eax, [esi]
    c.eax = c.eax + 0x1Cu;  // 005A9058 add eax, 0x1C
    c.eax = R32(c.eax);  // 005A905B mov eax, [eax]
    Push(c, 0x807740u);  // 005A905D push 0x807740
    Push(c, c.eax);  // 005A9062 push eax
    W32(c.esp + 0x4F4u, c.eax);  // 005A9063 mov [esp+0x4F4], eax
    CallAt(c, 0x0011DB20, 0x005A906F);  // 005A906A call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A906F add esp, 0x04
    if (c.eax == 0) {  // 005A9074 jnz 0x005A907B
        c.eax = 0x922E94u;  // 005A9076 mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A907B push 0xCD4EFD7
    c.ecx = c.eax;  // 005A9080 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A9087);  // 005A9082 call 0x00458DA0
    c.ecx = c.eax;  // 005A9087 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A908E);  // 005A9089 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A908E mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A9094 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A909A add esi, 0xCFC
    if (c.eax <= 0x3u) {  // 005A90A3 jnbe 0x005A90AE
        Push(c, c.ebx);  // 005A90A5 push ebx
        Push(c, c.ebp);  // 005A90A6 push ebp
        c.ecx = c.esi;  // 005A90A7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A90AE);  // 005A90A9 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A90AE mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005A90B4 mov esi, [esi]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A90B6 mov eax, [edi+0xC9C]
    c.edi = c.edi + 0xC94u;  // 005A90BC add edi, 0xC94
    c.ebx = 0x8u;  // 005A90C2 mov ebx, 0x08
    c.esi = c.esi + 0xCu;  // 005A90C7 add esi, 0x0C
    if (c.eax <= c.ebx) {  // 005A90CC jnbe 0x005A90D9
        Push(c, 0xCu);  // 005A90CE push 0x0C
        Push(c, 0x9u);  // 005A90D0 push 0x09
        c.ecx = c.edi;  // 005A90D2 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A90D9);  // 005A90D4 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A90D9 mov eax, [edi]
    c.edx = R32(c.esi);  // 005A90DB mov edx, [esi]
    c.eax = c.eax + 0x20u;  // 005A90DD add eax, 0x20
    W32(c.eax, c.edx);  // 005A90E0 mov [eax], edx
    c.esi = R32(0x921E54u);  // 005A90E2 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A90E8 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A90EE add esi, 0xC94
    if (c.eax <= c.ebx) {  // 005A90F6 jnbe 0x005A9103
        Push(c, 0xCu);  // 005A90F8 push 0x0C
        Push(c, 0x9u);  // 005A90FA push 0x09
        c.ecx = c.esi;  // 005A90FC mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A9103);  // 005A90FE call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A9103 mov eax, [esi]
    c.eax = c.eax + 0x20u;  // 005A9105 add eax, 0x20
    c.eax = R32(c.eax);  // 005A9108 mov eax, [eax]
    Push(c, 0x807734u);  // 005A910A push 0x807734
    Push(c, c.eax);  // 005A910F push eax
    W32(c.esp + 0x4A4u, c.eax);  // 005A9110 mov [esp+0x4A4], eax
    CallAt(c, 0x0011DB20, 0x005A911C);  // 005A9117 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A911C add esp, 0x04
    if (c.eax == 0) {  // 005A9121 jnz 0x005A9128
        c.eax = 0x922E94u;  // 005A9123 mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A9128 push 0xCD4EFD7
    c.ecx = c.eax;  // 005A912D mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A9134);  // 005A912F call 0x00458DA0
    c.ecx = c.eax;  // 005A9134 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A913B);  // 005A9136 call 0x0011DD20
    c.eax = R32(0x921E54u);  // 005A913B mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 005A9140 mov ecx, [eax+0xA20]
    Push(c, c.ecx);  // 005A9146 push ecx
    c.edx = c.esp + 0x548u;  // 005A9147 lea edx, [esp+0x548]
    Push(c, c.edx);  // 005A914E push edx
    CallAt(c, R32(0x922B20u), 0x005A9155);  // 005A914F call [0x00922B20]
    c.ecx = R32(0x921E54u);  // 005A9155 mov ecx, [0x00921E54]
    c.esi = R32(c.eax);  // 005A915B mov esi, [eax]
    c.edi = R32(c.eax + 0x4u);  // 005A915D mov edi, [eax+0x04]
    c.ebx = R32(c.eax + 0x8u);  // 005A9160 mov ebx, [eax+0x08]
    c.esp = c.esp + 0x4u;  // 005A9163 add esp, 0x04
    W32(c.esp + 0x14u, c.esp);  // 005A9166 mov [esp+0x14], esp
    c.edx = R32(c.ecx + 0xA20u);  // 005A916A mov edx, [ecx+0xA20]
    c.eax = c.esp;  // 005A9170 mov eax, esp
    W32(c.eax, c.edx);  // 005A9172 mov [eax], edx
    CallAt(c, 0x0056B5D0, 0x005A9179);  // 005A9174 call 0x0056B5D0
    W32(c.eax, c.esi);  // 005A9179 mov [eax], esi
    W32(c.eax + 0x4u, c.edi);  // 005A917B mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.ebx);  // 005A917E mov [eax+0x08], ebx
    c.eax = R32(0x921E54u);  // 005A9181 mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005A9186 add esp, 0x04
    if (c.eax != 0) {  // 005A918B jz 0x005A9192
        c.eax = c.eax + 0x4u;  // 005A918D add eax, 0x04
        goto loc_005A9194;  // 005A9190 jmp 0x005A9194
    }
    c.eax = 0u;  // 005A9192 xor eax, eax
loc_005A9194:
    c.eax = R32(c.eax);  // 005A9194 mov eax, [eax]
    Push(c, 0x27469FBCu);  // 005A9196 push 0x27469FBC
    Push(c, c.eax);  // 005A919B push eax
    CallAt(c, R32(0x9221A4u), 0x005A91A2);  // 005A919C call [0x009221A4]
    Push(c, 0x1u);  // 005A91A2 push 0x01
    Push(c, 0x3F000000u);  // 005A91A4 push 0x3F000000
    CallAt(c, R32(0x92235Cu), 0x005A91AF);  // 005A91A9 call [0x0092235C]
    Push(c, 0x2u);  // 005A91AF push 0x02
    CallAt(c, R32(0x922360u), 0x005A91B7);  // 005A91B1 call [0x00922360]
    Push(c, 0x49127C00u);  // 005A91B7 push 0x49127C00
    Push(c, 0x49100B00u);  // 005A91BC push 0x49100B00
    CallAt(c, R32(0x922A08u), 0x005A91C7);  // 005A91C1 call [0x00922A08]
    Push(c, 0x3F800000u);  // 005A91C7 push 0x3F800000
    Push(c, 0x0u);  // 005A91CC push 0x00
    Push(c, 0x0u);  // 005A91CE push 0x00
    CallAt(c, R32(0x922A10u), 0x005A91D6);  // 005A91D0 call [0x00922A10]
    Push(c, 0x80772Cu);  // 005A91D6 push 0x80772C
    Push(c, 0x83C34Cu);  // 005A91DB push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x005A91E6);  // 005A91E0 call [0x009222E4]
    Push(c, 0x807728u);  // 005A91E6 push 0x807728
    Push(c, 0x83B60Cu);  // 005A91EB push 0x83B60C
    CallAt(c, R32(0x9222E4u), 0x005A91F6);  // 005A91F0 call [0x009222E4]
    Push(c, 0x40u);  // 005A91F6 push 0x40
    Push(c, 0x8392B8u);  // 005A91F8 push 0x8392B8
    CallAt(c, R32(0x9222E8u), 0x005A9203);  // 005A91FD call [0x009222E8]
    c.esp = c.esp + 0x40u;  // 005A9203 add esp, 0x40
    Push(c, 0x807718u);  // 005A9206 push 0x807718
    c.ecx = c.esp + 0x14Cu;  // 005A920B lea ecx, [esp+0x14C]
    CallAt(c, 0x0011EB50, 0x005A9217);  // 005A9212 call 0x0011EB50
    Push(c, 0x0u);  // 005A9217 push 0x00
    Push(c, 0x0u);  // 005A9219 push 0x00
    Push(c, 0x0u);  // 005A921B push 0x00
    c.eax = c.esp + 0x154u;  // 005A921D lea eax, [esp+0x154]
    Push(c, 0xD786B4Cu);  // 005A9224 push 0xD786B4C
    Push(c, c.eax);  // 005A9229 push eax
    W32(c.esp + 0x56Cu, 0x7Fu);  // 005A922A mov dword ptr [esp+0x56C], 0x7F
    CallAt(c, R32(0x9221C4u), 0x005A923B);  // 005A9235 call [0x009221C4]
    c.ecx = R32(0x921E54u);  // 005A923B mov ecx, [0x00921E54]
    W32(c.ecx + 0xA18u, c.eax);  // 005A9241 mov [ecx+0xA18], eax
    c.esp = c.esp + 0x14u;  // 005A9247 add esp, 0x14
    c.ecx = c.esp + 0x148u;  // 005A924A lea ecx, [esp+0x148]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A9251 mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A9261);  // 005A925C call 0x0011D640
    c.eax = R32(0x921E54u);  // 005A9261 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 005A9266 mov ecx, [eax+0xA20]
    c.edx = R32(c.eax + 0xA18u);  // 005A926C mov edx, [eax+0xA18]
    Push(c, c.ecx);  // 005A9272 push ecx
    Push(c, c.edx);  // 005A9273 push edx
    CallAt(c, R32(0x9224FCu), 0x005A927A);  // 005A9274 call [0x009224FC]
    c.ecx = R32(c.esp + 0x558u);  // 005A927A mov ecx, [esp+0x558]
    c.esp = c.esp + 0x8u;  // 005A9281 add esp, 0x08
    c.edi = Pop(c);  // 005A9284 pop edi
    c.esi = Pop(c);  // 005A9285 pop esi
    c.ebp = Pop(c);  // 005A9286 pop ebp
    W32(c.fs_base, c.ecx);  // 005A9287 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005A928E pop ebx
    c.esp = c.esp + 0x54Cu;  // 005A928F add esp, 0x54C
    return Ret(c);  // 005A9295 ret
}

// BroLvl_liberator_SetupBomberParts_WaitNotifyLoop_5A6DD6 (005A6DD6): a piece of BroLvl_liberator_SetupBomberParts (+0x4466); the texts pilot, copilot, radio, navigator, dorsal, tail, finished spawning, libpilot, libcopilot, libradioop, libnavigator, libdorsalgunner, libtailgunner, LT Elliot, LT Roberts, LT Van Buren, LT Schreibner, CPL Dunne, CPL Johnson, tag_pilot, tag_coPilot, tag_radioOp, tag_navigator, tag_dorsalturret, tag_tailturret, tag_dorsalGunner, elliot, Dunne, Roberts, Johnson, Van, Squadron Commander, 'B' Flight Bomber #2, 'B' Flight Bomber #3, Schreibner, 500000, r_zfar, 120, g_speed, bg_viewheight_standing, bombbay_wind; calls DynArray_Resize, ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, ScriptString_Copy, ScrField_h226a4d8b_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetVector, ScrField_deathanim, ScriptKeyTable_GetString, ScriptString_SetText, ScrField_h226a4d8b_LIBEATOR_56B5D0; the script interface's 0x922928, 0x92216C, 0x9221C4, 0x922B94, 0x92255C, 0x922C44, 0x922D2C, 0x92261C, 0x922620, 0x9226F8, 0x9224FC, 0x9224F4, 0x922B20, 0x9221A4, 0x92235C, 0x922360, 0x922A08, 0x922A10, 0x9222E4, 0x9222E8; a loop
void BroLvl_liberator_SetupBomberParts_WaitNotifyLoop_5A6DD6(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 005A6DD6 lea esp, [esp]
    c.ecx = c.ecx;  // 005A6DDD lea ecx, [ecx]
loc_005A6DE0:
    c.edi = c.eax + 0xB5Cu;  // 005A6DE0 lea edi, [eax+0xB5C]
    ua = c.esi; ub = R32(c.edi + 0x8u);
    c.ecx = c.esi * 4;  // 005A6DE9 lea ecx, [esi*4]
    c.ebp = c.ecx;  // 005A6DF0 mov ebp, ecx
    if (ua < ub) {  // 005A6DF2 jnb 0x005A6DFA
        c.eax = R32(c.edi);  // 005A6DF4 mov eax, [edi]
        c.eax = c.eax + c.ecx;  // 005A6DF6 add eax, ecx
        goto loc_005A6E0D;  // 005A6DF8 jmp 0x005A6E0D
    }
    c.eax = c.esi + 0x1u;  // 005A6DFA lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005A6DFD lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005A6E00 push ecx
    Push(c, c.eax);  // 005A6E01 push eax
    c.ecx = c.edi;  // 005A6E02 mov ecx, edi
    CallAt(c, 0x00015A90, 0x005A6E09);  // 005A6E04 call 0x00015A90
    c.eax = R32(c.edi);  // 005A6E09 mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 005A6E0B add eax, ebp
loc_005A6E0D:
    c.edx = R32(c.eax);  // 005A6E0D mov edx, [eax]
    Push(c, 0xCu);  // 005A6E0F push 0x0C
    W32(c.esp + 0x94u, c.edx);  // 005A6E11 mov [esp+0x94], edx
    CallAt(c, R32(0x922928u), 0x005A6E1E);  // 005A6E18 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A6E1E add esp, 0x04
    if (c.eax != 0) {  // 005A6E23 jz 0x005A6E40
        W32(c.eax, 0x7F48D4u);  // 005A6E25 mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A6E2B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 005A6E31 mov [eax+0x04], ebx
        c.ecx = R32(c.esp + 0x90u);  // 005A6E34 mov ecx, [esp+0x90]
        W32(c.eax + 0x8u, c.ecx);  // 005A6E3B mov [eax+0x08], ecx
        goto loc_005A6E42;  // 005A6E3E jmp 0x005A6E42
    }
    c.eax = 0u;  // 005A6E40 xor eax, eax
loc_005A6E42:
    c.edx = R32(c.esp + 0x90u);  // 005A6E42 mov edx, [esp+0x90]
    Push(c, 0x0u);  // 005A6E49 push 0x00
    Push(c, c.eax);  // 005A6E4B push eax
    Push(c, c.edx);  // 005A6E4C push edx
    Push(c, 0x0u);  // 005A6E4D push 0x00
    Push(c, 0x0u);  // 005A6E4F push 0x00
    Push(c, 0x0u);  // 005A6E51 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A6E59);  // 005A6E53 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005A6E59 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xB64u);  // 005A6E5E mov ecx, [eax+0xB64]
    c.esp = c.esp + 0x18u;  // 005A6E64 add esp, 0x18
    c.edx = 0u;  // 005A6E67 xor edx, edx
    c.esi = c.esi + 1u;  // 005A6E69 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005A6E6C setl dl
    c.ecx = c.edx;  // 005A6E6F mov ecx, edx
    if (c.ecx != 0) goto loc_005A6DE0;  // 005A6E73 jnz 0x005A6DE0
    Push(c, 0x8078B8u);  // 005A6E79 push 0x8078B8
    c.ecx = c.esp + 0x314u;  // 005A6E7E lea ecx, [esp+0x314]
    CallAt(c, 0x0011EB50, 0x005A6E8A);  // 005A6E85 call 0x0011EB50
    Push(c, 0x0u);  // 005A6E8A push 0x00
    Push(c, 0x0u);  // 005A6E8C push 0x00
    Push(c, 0x0u);  // 005A6E8E push 0x00
    Push(c, 0xD786B4Cu);  // 005A6E90 push 0xD786B4C
    Push(c, c.eax);  // 005A6E95 push eax
    W32(c.esp + 0x56Cu, 0x5Eu);  // 005A6E96 mov dword ptr [esp+0x56C], 0x5E
    CallAt(c, R32(0x9221C4u), 0x005A6EA7);  // 005A6EA1 call [0x009221C4]
    c.esi = R32(0x921E54u);  // 005A6EA7 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A6EAD add esi, 0xCFC
    c.edi = c.eax;  // 005A6EB3 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005A6EB5 mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 005A6EB8 add esp, 0x14
    ua = c.eax;
    c.ebp = 0x4u;  // 005A6EBD mov ebp, 0x04
    if (int32_t(ua) == 0) {  // 005A6EC2 jnbe 0x005A6ECE
        Push(c, c.ebp);  // 005A6EC4 push ebp
        Push(c, 0x1u);  // 005A6EC5 push 0x01
        c.ecx = c.esi;  // 005A6EC7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A6ECE);  // 005A6EC9 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A6ECE mov esi, [esi]
    W32(c.esi, c.edi);  // 005A6ED0 mov [esi], edi
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 005A6ED2 or ebx, 0xFFFFFFFF
    c.ecx = c.esp + 0x310u;  // 005A6ED5 lea ecx, [esp+0x310]
    W32(c.esp + 0x558u, c.ebx);  // 005A6EDC mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A6EE8);  // 005A6EE3 call 0x0011D640
    Push(c, 0x8078B0u);  // 005A6EE8 push 0x8078B0
    c.ecx = c.esp + 0x364u;  // 005A6EED lea ecx, [esp+0x364]
    CallAt(c, 0x0011EB50, 0x005A6EF9);  // 005A6EF4 call 0x0011EB50
    Push(c, 0x0u);  // 005A6EF9 push 0x00
    Push(c, 0x0u);  // 005A6EFB push 0x00
    Push(c, 0x0u);  // 005A6EFD push 0x00
    Push(c, 0xD786B4Cu);  // 005A6EFF push 0xD786B4C
    Push(c, c.eax);  // 005A6F04 push eax
    W32(c.esp + 0x56Cu, 0x5Fu);  // 005A6F05 mov dword ptr [esp+0x56C], 0x5F
    CallAt(c, R32(0x9221C4u), 0x005A6F16);  // 005A6F10 call [0x009221C4]
    c.esi = R32(0x921E54u);  // 005A6F16 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A6F1C add esi, 0xCFC
    c.edi = c.eax;  // 005A6F22 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005A6F24 mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 005A6F27 add esp, 0x14
    if (c.eax <= 0x1u) {  // 005A6F2D jnbe 0x005A6F3A
        Push(c, 0x5u);  // 005A6F2F push 0x05
        Push(c, 0x2u);  // 005A6F31 push 0x02
        c.ecx = c.esi;  // 005A6F33 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A6F3A);  // 005A6F35 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A6F3A mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 005A6F3C add eax, ebp
    W32(c.eax, c.edi);  // 005A6F3E mov [eax], edi
    c.ecx = c.esp + 0x360u;  // 005A6F40 lea ecx, [esp+0x360]
    W32(c.esp + 0x558u, c.ebx);  // 005A6F47 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A6F53);  // 005A6F4E call 0x0011D640
    Push(c, 0x8078A8u);  // 005A6F53 push 0x8078A8
    c.ecx = c.esp + 0x2D4u;  // 005A6F58 lea ecx, [esp+0x2D4]
    CallAt(c, 0x0011EB50, 0x005A6F64);  // 005A6F5F call 0x0011EB50
    Push(c, 0x0u);  // 005A6F64 push 0x00
    Push(c, 0x0u);  // 005A6F66 push 0x00
    Push(c, 0x0u);  // 005A6F68 push 0x00
    Push(c, 0xD786B4Cu);  // 005A6F6A push 0xD786B4C
    Push(c, c.eax);  // 005A6F6F push eax
    W32(c.esp + 0x56Cu, 0x60u);  // 005A6F70 mov dword ptr [esp+0x56C], 0x60
    CallAt(c, R32(0x9221C4u), 0x005A6F81);  // 005A6F7B call [0x009221C4]
    c.esi = R32(0x921E54u);  // 005A6F81 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A6F87 add esi, 0xCFC
    c.edi = c.eax;  // 005A6F8D mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005A6F8F mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 005A6F92 add esp, 0x14
    if (c.eax <= 0x2u) {  // 005A6F98 jnbe 0x005A6FA5
        Push(c, 0x6u);  // 005A6F9A push 0x06
        Push(c, 0x3u);  // 005A6F9C push 0x03
        c.ecx = c.esi;  // 005A6F9E mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A6FA5);  // 005A6FA0 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A6FA5 mov esi, [esi]
    c.esi = c.esi + 0x8u;  // 005A6FA7 add esi, 0x08
    W32(c.esi, c.edi);  // 005A6FAA mov [esi], edi
    c.ecx = c.esp + 0x2D0u;  // 005A6FAC lea ecx, [esp+0x2D0]
    W32(c.esp + 0x558u, c.ebx);  // 005A6FB3 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A6FBF);  // 005A6FBA call 0x0011D640
    Push(c, 0x80789Cu);  // 005A6FBF push 0x80789C
    c.ecx = c.esp + 0x3E8u;  // 005A6FC4 lea ecx, [esp+0x3E8]
    CallAt(c, 0x0011EB50, 0x005A6FD0);  // 005A6FCB call 0x0011EB50
    Push(c, 0x0u);  // 005A6FD0 push 0x00
    Push(c, 0x0u);  // 005A6FD2 push 0x00
    Push(c, 0x0u);  // 005A6FD4 push 0x00
    Push(c, 0xD786B4Cu);  // 005A6FD6 push 0xD786B4C
    Push(c, c.eax);  // 005A6FDB push eax
    W32(c.esp + 0x56Cu, 0x61u);  // 005A6FDC mov dword ptr [esp+0x56C], 0x61
    CallAt(c, R32(0x9221C4u), 0x005A6FED);  // 005A6FE7 call [0x009221C4]
    c.esi = R32(0x921E54u);  // 005A6FED mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A6FF3 add esi, 0xCFC
    c.edi = c.eax;  // 005A6FF9 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005A6FFB mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 005A6FFE add esp, 0x14
    if (c.eax <= 0x3u) {  // 005A7004 jnbe 0x005A7010
        Push(c, 0x7u);  // 005A7006 push 0x07
        Push(c, c.ebp);  // 005A7008 push ebp
        c.ecx = c.esi;  // 005A7009 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7010);  // 005A700B call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A7010 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 005A7012 add eax, 0x0C
    W32(c.eax, c.edi);  // 005A7015 mov [eax], edi
    c.ecx = c.esp + 0x3E4u;  // 005A7017 lea ecx, [esp+0x3E4]
    W32(c.esp + 0x558u, c.ebx);  // 005A701E mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A702A);  // 005A7025 call 0x0011D640
    Push(c, 0x807894u);  // 005A702A push 0x807894
    c.ecx = c.esp + 0x2DCu;  // 005A702F lea ecx, [esp+0x2DC]
    CallAt(c, 0x0011EB50, 0x005A703B);  // 005A7036 call 0x0011EB50
    Push(c, 0x0u);  // 005A703B push 0x00
    Push(c, 0x0u);  // 005A703D push 0x00
    Push(c, 0x0u);  // 005A703F push 0x00
    Push(c, 0xD786B4Cu);  // 005A7041 push 0xD786B4C
    Push(c, c.eax);  // 005A7046 push eax
    W32(c.esp + 0x56Cu, 0x62u);  // 005A7047 mov dword ptr [esp+0x56C], 0x62
    CallAt(c, R32(0x9221C4u), 0x005A7058);  // 005A7052 call [0x009221C4]
    c.esi = R32(0x921E54u);  // 005A7058 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A705E add esi, 0xCFC
    c.edi = c.eax;  // 005A7064 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005A7066 mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 005A7069 add esp, 0x14
    if (c.eax <= c.ebp) {  // 005A706E jnbe 0x005A707B
        Push(c, 0x8u);  // 005A7070 push 0x08
        Push(c, 0x5u);  // 005A7072 push 0x05
        c.ecx = c.esi;  // 005A7074 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A707B);  // 005A7076 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A707B mov eax, [esi]
    c.eax = c.eax + 0x10u;  // 005A707D add eax, 0x10
    W32(c.eax, c.edi);  // 005A7080 mov [eax], edi
    c.ecx = c.esp + 0x2D8u;  // 005A7082 lea ecx, [esp+0x2D8]
    W32(c.esp + 0x558u, c.ebx);  // 005A7089 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A7095);  // 005A7090 call 0x0011D640
    Push(c, 0x80746Cu);  // 005A7095 push 0x80746C
    c.ecx = c.esp + 0x374u;  // 005A709A lea ecx, [esp+0x374]
    CallAt(c, 0x0011EB50, 0x005A70A6);  // 005A70A1 call 0x0011EB50
    Push(c, 0x0u);  // 005A70A6 push 0x00
    Push(c, 0x0u);  // 005A70A8 push 0x00
    Push(c, 0x0u);  // 005A70AA push 0x00
    Push(c, 0xD786B4Cu);  // 005A70AC push 0xD786B4C
    Push(c, c.eax);  // 005A70B1 push eax
    W32(c.esp + 0x56Cu, 0x63u);  // 005A70B2 mov dword ptr [esp+0x56C], 0x63
    CallAt(c, R32(0x9221C4u), 0x005A70C3);  // 005A70BD call [0x009221C4]
    c.esi = R32(0x921E54u);  // 005A70C3 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A70C9 add esi, 0xCFC
    c.edi = c.eax;  // 005A70CF mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005A70D1 mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 005A70D4 add esp, 0x14
    if (c.eax <= 0x5u) {  // 005A70DA jnbe 0x005A70E7
        Push(c, 0x9u);  // 005A70DC push 0x09
        Push(c, 0x6u);  // 005A70DE push 0x06
        c.ecx = c.esi;  // 005A70E0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A70E7);  // 005A70E2 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A70E7 mov esi, [esi]
    c.esi = c.esi + 0x14u;  // 005A70E9 add esi, 0x14
    W32(c.esi, c.edi);  // 005A70EC mov [esi], edi
    c.ecx = c.esp + 0x370u;  // 005A70EE lea ecx, [esp+0x370]
    W32(c.esp + 0x558u, c.ebx);  // 005A70F5 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A7101);  // 005A70FC call 0x0011D640
    c.esi = R32(0x921E54u);  // 005A7101 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A7107 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A710D add esi, 0xCFC
    if (int32_t(c.eax) == 0) {  // 005A7115 jnbe 0x005A7121
        Push(c, c.ebp);  // 005A7117 push ebp
        Push(c, 0x1u);  // 005A7118 push 0x01
        c.ecx = c.esi;  // 005A711A mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7121);  // 005A711C call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A7121 mov esi, [esi]
    Push(c, 0x7F6000u);  // 005A7123 push 0x7F6000
    Push(c, c.ecx);  // 005A7128 push ecx
    W32(c.esp + 0x18u, c.esp);  // 005A7129 mov [esp+0x18], esp
    c.ecx = R32(c.esi);  // 005A712D mov ecx, [esi]
    c.eax = c.esp;  // 005A712F mov eax, esp
    W32(c.eax, c.ecx);  // 005A7131 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x005A7138);  // 005A7133 call 0x0011E750
    c.esi = R32(0x921E54u);  // 005A7138 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A713E mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A7144 add esi, 0xCFC
    c.esp = c.esp + 0x8u;  // 005A714A add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 005A714F jnbe 0x005A715B
        Push(c, c.ebp);  // 005A7151 push ebp
        Push(c, 0x1u);  // 005A7152 push 0x01
        c.ecx = c.esi;  // 005A7154 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A715B);  // 005A7156 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A715B mov esi, [esi]
    c.edx = R32(c.esi);  // 005A715D mov edx, [esi]
    Push(c, 0x5F5E0FFu);  // 005A715F push 0x5F5E0FF
    Push(c, c.edx);  // 005A7164 push edx
    CallAt(c, R32(0x922B94u), 0x005A716B);  // 005A7165 call [0x00922B94]
    c.esi = R32(0x921E54u);  // 005A716B mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A7171 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A7177 add esi, 0xCFC
    c.esp = c.esp + 0x8u;  // 005A717D add esp, 0x08
    if (c.eax <= 0x1u) {  // 005A7183 jnbe 0x005A7190
        Push(c, 0x5u);  // 005A7185 push 0x05
        Push(c, 0x2u);  // 005A7187 push 0x02
        c.ecx = c.esi;  // 005A7189 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7190);  // 005A718B call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A7190 mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 005A7192 add eax, ebp
    c.eax = R32(c.eax);  // 005A7194 mov eax, [eax]
    Push(c, 0x5F5E0FFu);  // 005A7196 push 0x5F5E0FF
    Push(c, c.eax);  // 005A719B push eax
    CallAt(c, R32(0x922B94u), 0x005A71A2);  // 005A719C call [0x00922B94]
    c.esi = R32(0x921E54u);  // 005A71A2 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A71A8 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A71AE add esi, 0xCFC
    c.esp = c.esp + 0x8u;  // 005A71B4 add esp, 0x08
    ua = c.eax; ub = 0x2u;
    c.edi = 0x3u;  // 005A71BA mov edi, 0x03
    if (ua <= ub) {  // 005A71BF jnbe 0x005A71CB
        Push(c, 0x6u);  // 005A71C1 push 0x06
        Push(c, c.edi);  // 005A71C3 push edi
        c.ecx = c.esi;  // 005A71C4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A71CB);  // 005A71C6 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A71CB mov eax, [esi]
    c.ecx = R32(c.eax + 0x8u);  // 005A71CD mov ecx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 005A71D0 add eax, 0x08
    Push(c, 0xFAu);  // 005A71D3 push 0xFA
    Push(c, c.ecx);  // 005A71D8 push ecx
    CallAt(c, R32(0x922B94u), 0x005A71DF);  // 005A71D9 call [0x00922B94]
    c.esi = R32(0x921E54u);  // 005A71DF mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A71E5 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A71EB add esi, 0xCFC
    c.esp = c.esp + 0x8u;  // 005A71F1 add esp, 0x08
    if (c.eax <= c.edi) {  // 005A71F6 jnbe 0x005A7202
        Push(c, 0x7u);  // 005A71F8 push 0x07
        Push(c, c.ebp);  // 005A71FA push ebp
        c.ecx = c.esi;  // 005A71FB mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7202);  // 005A71FD call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A7202 mov eax, [esi]
    c.edx = R32(c.eax + 0xCu);  // 005A7204 mov edx, [eax+0x0C]
    c.eax = c.eax + 0xCu;  // 005A7207 add eax, 0x0C
    Push(c, 0x5F5E0FFu);  // 005A720A push 0x5F5E0FF
    Push(c, c.edx);  // 005A720F push edx
    CallAt(c, R32(0x922B94u), 0x005A7216);  // 005A7210 call [0x00922B94]
    c.esi = R32(0x921E54u);  // 005A7216 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A721C mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A7222 add esi, 0xCFC
    c.esp = c.esp + 0x8u;  // 005A7228 add esp, 0x08
    if (c.eax <= c.ebp) {  // 005A722D jnbe 0x005A723A
        Push(c, 0x8u);  // 005A722F push 0x08
        Push(c, 0x5u);  // 005A7231 push 0x05
        c.ecx = c.esi;  // 005A7233 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A723A);  // 005A7235 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A723A mov eax, [esi]
    c.eax = c.eax + 0x10u;  // 005A723C add eax, 0x10
    c.eax = R32(c.eax);  // 005A723F mov eax, [eax]
    Push(c, 0x5F5E0FFu);  // 005A7241 push 0x5F5E0FF
    Push(c, c.eax);  // 005A7246 push eax
    CallAt(c, R32(0x922B94u), 0x005A724D);  // 005A7247 call [0x00922B94]
    c.esi = R32(0x921E54u);  // 005A724D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A7253 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A7259 add esi, 0xCFC
    c.esp = c.esp + 0x8u;  // 005A725F add esp, 0x08
    if (c.eax <= 0x5u) {  // 005A7265 jnbe 0x005A7272
        Push(c, 0x9u);  // 005A7267 push 0x09
        Push(c, 0x6u);  // 005A7269 push 0x06
        c.ecx = c.esi;  // 005A726B mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7272);  // 005A726D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A7272 mov eax, [esi]
    c.ecx = R32(c.eax + 0x14u);  // 005A7274 mov ecx, [eax+0x14]
    c.eax = c.eax + 0x14u;  // 005A7277 add eax, 0x14
    Push(c, 0xFAu);  // 005A727A push 0xFA
    Push(c, c.ecx);  // 005A727F push ecx
    CallAt(c, R32(0x922B94u), 0x005A7286);  // 005A7280 call [0x00922B94]
    c.esi = R32(0x921E54u);  // 005A7286 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A728C mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A7292 add esi, 0xCFC
    c.esp = c.esp + 0x8u;  // 005A7298 add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 005A729D jnbe 0x005A72A9
        Push(c, c.ebp);  // 005A729F push ebp
        Push(c, 0x1u);  // 005A72A0 push 0x01
        c.ecx = c.esi;  // 005A72A2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A72A9);  // 005A72A4 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A72A9 mov esi, [esi]
    c.eax = R32(c.esi);  // 005A72AB mov eax, [esi]
    Push(c, 0x0u);  // 005A72AD push 0x00
    Push(c, c.eax);  // 005A72AF push eax
    CallAt(c, R32(0x92255Cu), 0x005A72B6);  // 005A72B0 call [0x0092255C]
    c.esi = R32(0x921E54u);  // 005A72B6 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A72BC mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A72C2 add esi, 0xCFC
    c.esp = c.esp + 0x8u;  // 005A72C8 add esp, 0x08
    if (c.eax <= 0x1u) {  // 005A72CE jnbe 0x005A72DB
        Push(c, 0x5u);  // 005A72D0 push 0x05
        Push(c, 0x2u);  // 005A72D2 push 0x02
        c.ecx = c.esi;  // 005A72D4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A72DB);  // 005A72D6 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A72DB mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 005A72DD add eax, ebp
    c.eax = R32(c.eax);  // 005A72DF mov eax, [eax]
    Push(c, 0x0u);  // 005A72E1 push 0x00
    Push(c, c.eax);  // 005A72E3 push eax
    CallAt(c, R32(0x92255Cu), 0x005A72EA);  // 005A72E4 call [0x0092255C]
    c.esi = R32(0x921E54u);  // 005A72EA mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A72F0 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A72F6 add esi, 0xCFC
    c.esp = c.esp + 0x8u;  // 005A72FC add esp, 0x08
    if (c.eax <= c.edi) {  // 005A7301 jnbe 0x005A730D
        Push(c, 0x7u);  // 005A7303 push 0x07
        Push(c, c.ebp);  // 005A7305 push ebp
        c.ecx = c.esi;  // 005A7306 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A730D);  // 005A7308 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A730D mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 005A730F add eax, 0x0C
    c.eax = R32(c.eax);  // 005A7312 mov eax, [eax]
    Push(c, 0x0u);  // 005A7314 push 0x00
    Push(c, c.eax);  // 005A7316 push eax
    CallAt(c, R32(0x92255Cu), 0x005A731D);  // 005A7317 call [0x0092255C]
    c.esi = R32(0x921E54u);  // 005A731D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A7323 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A7329 add esi, 0xCFC
    c.esp = c.esp + 0x8u;  // 005A732F add esp, 0x08
    if (c.eax <= c.ebp) {  // 005A7334 jnbe 0x005A7341
        Push(c, 0x8u);  // 005A7336 push 0x08
        Push(c, 0x5u);  // 005A7338 push 0x05
        c.ecx = c.esi;  // 005A733A mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7341);  // 005A733C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A7341 mov eax, [esi]
    c.eax = c.eax + 0x10u;  // 005A7343 add eax, 0x10
    c.eax = R32(c.eax);  // 005A7346 mov eax, [eax]
    Push(c, 0x0u);  // 005A7348 push 0x00
    Push(c, c.eax);  // 005A734A push eax
    CallAt(c, R32(0x92255Cu), 0x005A7351);  // 005A734B call [0x0092255C]
    c.esp = c.esp + 0x8u;  // 005A7351 add esp, 0x08
    Push(c, 0x807888u);  // 005A7354 push 0x807888
    c.ecx = c.esp + 0x9Cu;  // 005A7359 lea ecx, [esp+0x9C]
    CallAt(c, 0x0011EB50, 0x005A7365);  // 005A7360 call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005A7365 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A736B add esi, 0xCFC
    W32(c.esp + 0x558u, 0x64u);  // 005A7371 mov dword ptr [esp+0x558], 0x64
    c.eax = R32(c.esi + 0x8u);  // 005A737C mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 005A7381 jnbe 0x005A738D
        Push(c, c.ebp);  // 005A7383 push ebp
        Push(c, 0x1u);  // 005A7384 push 0x01
        c.ecx = c.esi;  // 005A7386 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A738D);  // 005A7388 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A738D mov esi, [esi]
    Push(c, c.ecx);  // 005A738F push ecx
    c.edx = c.esp + 0x9Cu;  // 005A7390 lea edx, [esp+0x9C]
    c.ecx = c.esp;  // 005A7397 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005A7399 mov [esp+0x14], esp
    Push(c, c.edx);  // 005A739D push edx
    CallAt(c, 0x0011D5E0, 0x005A73A3);  // 005A739E call 0x0011D5E0
    c.eax = R32(c.esi);  // 005A73A3 mov eax, [esi]
    Push(c, c.eax);  // 005A73A5 push eax
    CallAt(c, R32(0x922C44u), 0x005A73AC);  // 005A73A6 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005A73AC add esp, 0x08
    c.ecx = c.esp + 0x98u;  // 005A73AF lea ecx, [esp+0x98]
    W32(c.esp + 0x558u, c.ebx);  // 005A73B6 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A73C2);  // 005A73BD call 0x0011D640
    Push(c, 0x80787Cu);  // 005A73C2 push 0x80787C
    c.ecx = c.esp + 0xA4u;  // 005A73C7 lea ecx, [esp+0xA4]
    CallAt(c, 0x0011EB50, 0x005A73D3);  // 005A73CE call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005A73D3 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A73D9 add esi, 0xCFC
    W32(c.esp + 0x558u, 0x65u);  // 005A73DF mov dword ptr [esp+0x558], 0x65
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 005A73EE jnbe 0x005A73FB
        Push(c, 0x5u);  // 005A73F0 push 0x05
        Push(c, 0x2u);  // 005A73F2 push 0x02
        c.ecx = c.esi;  // 005A73F4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A73FB);  // 005A73F6 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A73FB mov esi, [esi]
    Push(c, c.ecx);  // 005A73FD push ecx
    c.edx = c.esp + 0xA4u;  // 005A73FE lea edx, [esp+0xA4]
    c.ecx = c.esp;  // 005A7405 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005A7407 mov [esp+0x14], esp
    Push(c, c.edx);  // 005A740B push edx
    c.esi = c.esi + c.ebp;  // 005A740C add esi, ebp
    CallAt(c, 0x0011D5E0, 0x005A7413);  // 005A740E call 0x0011D5E0
    c.eax = R32(c.esi);  // 005A7413 mov eax, [esi]
    Push(c, c.eax);  // 005A7415 push eax
    CallAt(c, R32(0x922C44u), 0x005A741C);  // 005A7416 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005A741C add esp, 0x08
    c.ecx = c.esp + 0xA0u;  // 005A741F lea ecx, [esp+0xA0]
    W32(c.esp + 0x558u, c.ebx);  // 005A7426 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A7432);  // 005A742D call 0x0011D640
    Push(c, 0x807870u);  // 005A7432 push 0x807870
    c.ecx = c.esp + 0xACu;  // 005A7437 lea ecx, [esp+0xAC]
    CallAt(c, 0x0011EB50, 0x005A7443);  // 005A743E call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005A7443 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A7449 add esi, 0xCFC
    W32(c.esp + 0x558u, 0x66u);  // 005A744F mov dword ptr [esp+0x558], 0x66
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 005A745E jnbe 0x005A746A
        Push(c, 0x6u);  // 005A7460 push 0x06
        Push(c, c.edi);  // 005A7462 push edi
        c.ecx = c.esi;  // 005A7463 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A746A);  // 005A7465 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A746A mov esi, [esi]
    Push(c, c.ecx);  // 005A746C push ecx
    c.edx = c.esp + 0xACu;  // 005A746D lea edx, [esp+0xAC]
    c.ecx = c.esp;  // 005A7474 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005A7476 mov [esp+0x14], esp
    Push(c, c.edx);  // 005A747A push edx
    c.esi = c.esi + 0x8u;  // 005A747B add esi, 0x08
    CallAt(c, 0x0011D5E0, 0x005A7483);  // 005A747E call 0x0011D5E0
    c.eax = R32(c.esi);  // 005A7483 mov eax, [esi]
    Push(c, c.eax);  // 005A7485 push eax
    CallAt(c, R32(0x922C44u), 0x005A748C);  // 005A7486 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005A748C add esp, 0x08
    c.ecx = c.esp + 0xA8u;  // 005A748F lea ecx, [esp+0xA8]
    W32(c.esp + 0x558u, c.ebx);  // 005A7496 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A74A2);  // 005A749D call 0x0011D640
    Push(c, 0x807860u);  // 005A74A2 push 0x807860
    c.ecx = c.esp + 0xB4u;  // 005A74A7 lea ecx, [esp+0xB4]
    CallAt(c, 0x0011EB50, 0x005A74B3);  // 005A74AE call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005A74B3 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A74B9 add esi, 0xCFC
    W32(c.esp + 0x558u, 0x67u);  // 005A74BF mov dword ptr [esp+0x558], 0x67
    if (R32(c.esi + 0x8u) <= c.edi) {  // 005A74CD jnbe 0x005A74D9
        Push(c, 0x7u);  // 005A74CF push 0x07
        Push(c, c.ebp);  // 005A74D1 push ebp
        c.ecx = c.esi;  // 005A74D2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A74D9);  // 005A74D4 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A74D9 mov esi, [esi]
    Push(c, c.ecx);  // 005A74DB push ecx
    c.edx = c.esp + 0xB4u;  // 005A74DC lea edx, [esp+0xB4]
    c.ecx = c.esp;  // 005A74E3 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005A74E5 mov [esp+0x14], esp
    Push(c, c.edx);  // 005A74E9 push edx
    c.esi = c.esi + 0xCu;  // 005A74EA add esi, 0x0C
    CallAt(c, 0x0011D5E0, 0x005A74F2);  // 005A74ED call 0x0011D5E0
    c.eax = R32(c.esi);  // 005A74F2 mov eax, [esi]
    Push(c, c.eax);  // 005A74F4 push eax
    CallAt(c, R32(0x922C44u), 0x005A74FB);  // 005A74F5 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005A74FB add esp, 0x08
    c.ecx = c.esp + 0xB0u;  // 005A74FE lea ecx, [esp+0xB0]
    W32(c.esp + 0x558u, c.ebx);  // 005A7505 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A7511);  // 005A750C call 0x0011D640
    Push(c, 0x807850u);  // 005A7511 push 0x807850
    c.ecx = c.esp + 0xBCu;  // 005A7516 lea ecx, [esp+0xBC]
    CallAt(c, 0x0011EB50, 0x005A7522);  // 005A751D call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005A7522 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A7528 add esi, 0xCFC
    W32(c.esp + 0x558u, 0x68u);  // 005A752E mov dword ptr [esp+0x558], 0x68
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 005A753C jnbe 0x005A7549
        Push(c, 0x8u);  // 005A753E push 0x08
        Push(c, 0x5u);  // 005A7540 push 0x05
        c.ecx = c.esi;  // 005A7542 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7549);  // 005A7544 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A7549 mov esi, [esi]
    Push(c, c.ecx);  // 005A754B push ecx
    c.edx = c.esp + 0xBCu;  // 005A754C lea edx, [esp+0xBC]
    c.ecx = c.esp;  // 005A7553 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005A7555 mov [esp+0x14], esp
    Push(c, c.edx);  // 005A7559 push edx
    c.esi = c.esi + 0x10u;  // 005A755A add esi, 0x10
    CallAt(c, 0x0011D5E0, 0x005A7562);  // 005A755D call 0x0011D5E0
    c.eax = R32(c.esi);  // 005A7562 mov eax, [esi]
    Push(c, c.eax);  // 005A7564 push eax
    CallAt(c, R32(0x922C44u), 0x005A756B);  // 005A7565 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005A756B add esp, 0x08
    c.ecx = c.esp + 0xB8u;  // 005A756E lea ecx, [esp+0xB8]
    W32(c.esp + 0x558u, c.ebx);  // 005A7575 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A7581);  // 005A757C call 0x0011D640
    Push(c, 0x807840u);  // 005A7581 push 0x807840
    c.ecx = c.esp + 0xC4u;  // 005A7586 lea ecx, [esp+0xC4]
    CallAt(c, 0x0011EB50, 0x005A7592);  // 005A758D call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005A7592 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A7598 add esi, 0xCFC
    W32(c.esp + 0x558u, 0x69u);  // 005A759E mov dword ptr [esp+0x558], 0x69
    if (R32(c.esi + 0x8u) <= 0x5u) {  // 005A75AD jnbe 0x005A75BA
        Push(c, 0x9u);  // 005A75AF push 0x09
        Push(c, 0x6u);  // 005A75B1 push 0x06
        c.ecx = c.esi;  // 005A75B3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A75BA);  // 005A75B5 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A75BA mov esi, [esi]
    Push(c, c.ecx);  // 005A75BC push ecx
    c.edx = c.esp + 0xC4u;  // 005A75BD lea edx, [esp+0xC4]
    c.ecx = c.esp;  // 005A75C4 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005A75C6 mov [esp+0x14], esp
    Push(c, c.edx);  // 005A75CA push edx
    c.esi = c.esi + 0x14u;  // 005A75CB add esi, 0x14
    CallAt(c, 0x0011D5E0, 0x005A75D3);  // 005A75CE call 0x0011D5E0
    c.eax = R32(c.esi);  // 005A75D3 mov eax, [esi]
    Push(c, c.eax);  // 005A75D5 push eax
    CallAt(c, R32(0x922C44u), 0x005A75DC);  // 005A75D6 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005A75DC add esp, 0x08
    c.ecx = c.esp + 0xC0u;  // 005A75DF lea ecx, [esp+0xC0]
    W32(c.esp + 0x558u, c.ebx);  // 005A75E6 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A75F2);  // 005A75ED call 0x0011D640
    Push(c, 0x807834u);  // 005A75F2 push 0x807834
    c.ecx = c.esp + 0xCCu;  // 005A75F7 lea ecx, [esp+0xCC]
    CallAt(c, 0x0011EB50, 0x005A7603);  // 005A75FE call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005A7603 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A7609 add esi, 0xCFC
    W32(c.esp + 0x558u, 0x6Au);  // 005A760F mov dword ptr [esp+0x558], 0x6A
    c.eax = R32(c.esi + 0x8u);  // 005A761A mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 005A761F jnbe 0x005A762B
        Push(c, c.ebp);  // 005A7621 push ebp
        Push(c, 0x1u);  // 005A7622 push 0x01
        c.ecx = c.esi;  // 005A7624 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A762B);  // 005A7626 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A762B mov esi, [esi]
    Push(c, c.ecx);  // 005A762D push ecx
    c.edx = c.esp + 0xCCu;  // 005A762E lea edx, [esp+0xCC]
    c.ecx = c.esp;  // 005A7635 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005A7637 mov [esp+0x14], esp
    Push(c, c.edx);  // 005A763B push edx
    CallAt(c, 0x0011D5E0, 0x005A7641);  // 005A763C call 0x0011D5E0
    c.eax = R32(c.esi);  // 005A7641 mov eax, [esi]
    Push(c, c.eax);  // 005A7643 push eax
    CallAt(c, R32(0x922D2Cu), 0x005A764A);  // 005A7644 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 005A764A add esp, 0x08
    c.ecx = c.esp + 0xC8u;  // 005A764D lea ecx, [esp+0xC8]
    W32(c.esp + 0x558u, c.ebx);  // 005A7654 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A7660);  // 005A765B call 0x0011D640
    Push(c, 0x807828u);  // 005A7660 push 0x807828
    c.ecx = c.esp + 0xD4u;  // 005A7665 lea ecx, [esp+0xD4]
    CallAt(c, 0x0011EB50, 0x005A7671);  // 005A766C call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005A7671 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A7677 add esi, 0xCFC
    W32(c.esp + 0x558u, 0x6Bu);  // 005A767D mov dword ptr [esp+0x558], 0x6B
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 005A768C jnbe 0x005A7699
        Push(c, 0x5u);  // 005A768E push 0x05
        Push(c, 0x2u);  // 005A7690 push 0x02
        c.ecx = c.esi;  // 005A7692 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7699);  // 005A7694 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A7699 mov esi, [esi]
    Push(c, c.ecx);  // 005A769B push ecx
    c.edx = c.esp + 0xD4u;  // 005A769C lea edx, [esp+0xD4]
    c.ecx = c.esp;  // 005A76A3 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005A76A5 mov [esp+0x14], esp
    Push(c, c.edx);  // 005A76A9 push edx
    c.esi = c.esi + c.ebp;  // 005A76AA add esi, ebp
    CallAt(c, 0x0011D5E0, 0x005A76B1);  // 005A76AC call 0x0011D5E0
    c.eax = R32(c.esi);  // 005A76B1 mov eax, [esi]
    Push(c, c.eax);  // 005A76B3 push eax
    CallAt(c, R32(0x922D2Cu), 0x005A76BA);  // 005A76B4 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 005A76BA add esp, 0x08
    c.ecx = c.esp + 0xD0u;  // 005A76BD lea ecx, [esp+0xD0]
    W32(c.esp + 0x558u, c.ebx);  // 005A76C4 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A76D0);  // 005A76CB call 0x0011D640
    Push(c, 0x807818u);  // 005A76D0 push 0x807818
    c.ecx = c.esp + 0xDCu;  // 005A76D5 lea ecx, [esp+0xDC]
    CallAt(c, 0x0011EB50, 0x005A76E1);  // 005A76DC call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005A76E1 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A76E7 add esi, 0xCFC
    W32(c.esp + 0x558u, 0x6Cu);  // 005A76ED mov dword ptr [esp+0x558], 0x6C
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 005A76FC jnbe 0x005A7708
        Push(c, 0x6u);  // 005A76FE push 0x06
        Push(c, c.edi);  // 005A7700 push edi
        c.ecx = c.esi;  // 005A7701 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7708);  // 005A7703 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A7708 mov esi, [esi]
    Push(c, c.ecx);  // 005A770A push ecx
    c.edx = c.esp + 0xDCu;  // 005A770B lea edx, [esp+0xDC]
    c.ecx = c.esp;  // 005A7712 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005A7714 mov [esp+0x14], esp
    Push(c, c.edx);  // 005A7718 push edx
    c.esi = c.esi + 0x8u;  // 005A7719 add esi, 0x08
    CallAt(c, 0x0011D5E0, 0x005A7721);  // 005A771C call 0x0011D5E0
    c.eax = R32(c.esi);  // 005A7721 mov eax, [esi]
    Push(c, c.eax);  // 005A7723 push eax
    CallAt(c, R32(0x922D2Cu), 0x005A772A);  // 005A7724 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 005A772A add esp, 0x08
    c.ecx = c.esp + 0xD8u;  // 005A772D lea ecx, [esp+0xD8]
    W32(c.esp + 0x558u, c.ebx);  // 005A7734 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A7740);  // 005A773B call 0x0011D640
    Push(c, 0x807808u);  // 005A7740 push 0x807808
    c.ecx = c.esp + 0xE4u;  // 005A7745 lea ecx, [esp+0xE4]
    CallAt(c, 0x0011EB50, 0x005A7751);  // 005A774C call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005A7751 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A7757 add esi, 0xCFC
    W32(c.esp + 0x558u, 0x6Du);  // 005A775D mov dword ptr [esp+0x558], 0x6D
    if (R32(c.esi + 0x8u) <= c.edi) {  // 005A776B jnbe 0x005A7777
        Push(c, 0x7u);  // 005A776D push 0x07
        Push(c, c.ebp);  // 005A776F push ebp
        c.ecx = c.esi;  // 005A7770 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7777);  // 005A7772 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A7777 mov esi, [esi]
    Push(c, c.ecx);  // 005A7779 push ecx
    c.edx = c.esp + 0xE4u;  // 005A777A lea edx, [esp+0xE4]
    c.ecx = c.esp;  // 005A7781 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005A7783 mov [esp+0x14], esp
    Push(c, c.edx);  // 005A7787 push edx
    c.esi = c.esi + 0xCu;  // 005A7788 add esi, 0x0C
    CallAt(c, 0x0011D5E0, 0x005A7790);  // 005A778B call 0x0011D5E0
    c.eax = R32(c.esi);  // 005A7790 mov eax, [esi]
    Push(c, c.eax);  // 005A7792 push eax
    CallAt(c, R32(0x922D2Cu), 0x005A7799);  // 005A7793 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 005A7799 add esp, 0x08
    c.ecx = c.esp + 0xE0u;  // 005A779C lea ecx, [esp+0xE0]
    W32(c.esp + 0x558u, c.ebx);  // 005A77A3 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A77AF);  // 005A77AA call 0x0011D640
    Push(c, 0x8077FCu);  // 005A77AF push 0x8077FC
    c.ecx = c.esp + 0xECu;  // 005A77B4 lea ecx, [esp+0xEC]
    CallAt(c, 0x0011EB50, 0x005A77C0);  // 005A77BB call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005A77C0 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A77C6 add esi, 0xCFC
    W32(c.esp + 0x558u, 0x6Eu);  // 005A77CC mov dword ptr [esp+0x558], 0x6E
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 005A77DA jnbe 0x005A77E7
        Push(c, 0x8u);  // 005A77DC push 0x08
        Push(c, 0x5u);  // 005A77DE push 0x05
        c.ecx = c.esi;  // 005A77E0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A77E7);  // 005A77E2 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A77E7 mov esi, [esi]
    Push(c, c.ecx);  // 005A77E9 push ecx
    c.edx = c.esp + 0xECu;  // 005A77EA lea edx, [esp+0xEC]
    c.ecx = c.esp;  // 005A77F1 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005A77F3 mov [esp+0x14], esp
    Push(c, c.edx);  // 005A77F7 push edx
    c.esi = c.esi + 0x10u;  // 005A77F8 add esi, 0x10
    CallAt(c, 0x0011D5E0, 0x005A7800);  // 005A77FB call 0x0011D5E0
    c.eax = R32(c.esi);  // 005A7800 mov eax, [esi]
    Push(c, c.eax);  // 005A7802 push eax
    CallAt(c, R32(0x922D2Cu), 0x005A7809);  // 005A7803 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 005A7809 add esp, 0x08
    c.ecx = c.esp + 0xE8u;  // 005A780C lea ecx, [esp+0xE8]
    W32(c.esp + 0x558u, c.ebx);  // 005A7813 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A781F);  // 005A781A call 0x0011D640
    Push(c, 0x8077F0u);  // 005A781F push 0x8077F0
    c.ecx = c.esp + 0xF4u;  // 005A7824 lea ecx, [esp+0xF4]
    CallAt(c, 0x0011EB50, 0x005A7830);  // 005A782B call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005A7830 mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A7836 add esi, 0xCFC
    W32(c.esp + 0x558u, 0x6Fu);  // 005A783C mov dword ptr [esp+0x558], 0x6F
    if (R32(c.esi + 0x8u) <= 0x5u) {  // 005A784B jnbe 0x005A7858
        Push(c, 0x9u);  // 005A784D push 0x09
        Push(c, 0x6u);  // 005A784F push 0x06
        c.ecx = c.esi;  // 005A7851 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7858);  // 005A7853 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A7858 mov esi, [esi]
    Push(c, c.ecx);  // 005A785A push ecx
    c.edx = c.esp + 0xF4u;  // 005A785B lea edx, [esp+0xF4]
    c.ecx = c.esp;  // 005A7862 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005A7864 mov [esp+0x14], esp
    Push(c, c.edx);  // 005A7868 push edx
    c.esi = c.esi + 0x14u;  // 005A7869 add esi, 0x14
    CallAt(c, 0x0011D5E0, 0x005A7871);  // 005A786C call 0x0011D5E0
    c.eax = R32(c.esi);  // 005A7871 mov eax, [esi]
    Push(c, c.eax);  // 005A7873 push eax
    CallAt(c, R32(0x922D2Cu), 0x005A787A);  // 005A7874 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 005A787A add esp, 0x08
    c.ecx = c.esp + 0xF0u;  // 005A787D lea ecx, [esp+0xF0]
    W32(c.esp + 0x558u, c.ebx);  // 005A7884 mov [esp+0x558], ebx
    CallAt(c, 0x0011D640, 0x005A7890);  // 005A788B call 0x0011D640
    Push(c, 0x8077E4u);  // 005A7890 push 0x8077E4
    c.ecx = c.esp + 0x2E4u;  // 005A7895 lea ecx, [esp+0x2E4]
    CallAt(c, 0x0011EB50, 0x005A78A1);  // 005A789C call 0x0011EB50
    c.edi = c.eax;  // 005A78A1 mov edi, eax
    c.esi = R32(0x921E54u);  // 005A78A3 mov esi, [0x00921E54]
    c.esi = c.esi + 0xDB4u;  // 005A78A9 add esi, 0xDB4
    W32(c.esp + 0x558u, 0x70u);  // 005A78AF mov dword ptr [esp+0x558], 0x70
    if (R32(c.esi + 0x8u) <= 0xCu) {  // 005A78BE jnbe 0x005A78CB
        Push(c, 0x10u);  // 005A78C0 push 0x10
        Push(c, 0xDu);  // 005A78C2 push 0x0D
        c.ecx = c.esi;  // 005A78C4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A78CB);  // 005A78C6 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A78CB mov eax, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A78CD movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.eax + 0x30u;  // 005A78D5 add eax, 0x30
    Push(c, c.edi);  // 005A78D8 push edi
    c.ecx = c.esp + 0x238u;  // 005A78D9 lea ecx, [esp+0x238]
    W32(c.esp + 0x238u, c.xmm[0].u[0]);  // 005A78E0 movss [esp+0x238], xmm0
    W32(c.esp + 0x23Cu, c.xmm[0].u[0]);  // 005A78E9 movss [esp+0x23C], xmm0
    W32(c.esp + 0x240u, c.xmm[0].u[0]);  // 005A78F2 movss [esp+0x240], xmm0
    c.eax = R32(c.eax);  // 005A78FB mov eax, [eax]
    Push(c, c.ecx);  // 005A78FD push ecx
    Push(c, c.eax);  // 005A78FE push eax
    CallAt(c, R32(0x92261Cu), 0x005A7905);  // 005A78FF call [0x0092261C]
    c.esi = R32(0x921E54u);  // 005A7905 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A790B mov eax, [esi+0xD04]
    c.edi = R32(c.esp + 0x240u);  // 005A7911 mov edi, [esp+0x240]
    c.ebp = R32(c.esp + 0x244u);  // 005A7918 mov ebp, [esp+0x244]
    c.ebx = R32(c.esp + 0x248u);  // 005A791F mov ebx, [esp+0x248]
    c.esi = c.esi + 0xCFCu;  // 005A7926 add esi, 0xCFC
    c.esp = c.esp + 0xCu;  // 005A792C add esp, 0x0C
    if (int32_t(c.eax) == 0) {  // 005A7931 jnbe 0x005A793E
        Push(c, 0x4u);  // 005A7933 push 0x04
        Push(c, 0x1u);  // 005A7935 push 0x01
        c.ecx = c.esi;  // 005A7937 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A793E);  // 005A7939 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A793E mov esi, [esi]
    Push(c, c.ecx);  // 005A7940 push ecx
    W32(c.esp + 0x14u, c.esp);  // 005A7941 mov [esp+0x14], esp
    c.edx = R32(c.esi);  // 005A7945 mov edx, [esi]
    c.eax = c.esp;  // 005A7947 mov eax, esp
    W32(c.eax, c.edx);  // 005A7949 mov [eax], edx
    CallAt(c, 0x0056ADA0, 0x005A7950);  // 005A794B call 0x0056ADA0
    W32(c.eax, c.edi);  // 005A7950 mov [eax], edi
    W32(c.eax + 0x4u, c.ebp);  // 005A7952 mov [eax+0x04], ebp
    W32(c.eax + 0x8u, c.ebx);  // 005A7955 mov [eax+0x08], ebx
    c.esp = c.esp + 0x4u;  // 005A7958 add esp, 0x04
    c.ecx = c.esp + 0x2E0u;  // 005A795B lea ecx, [esp+0x2E0]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A7962 mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A7972);  // 005A796D call 0x0011D640
    Push(c, 0x8077E4u);  // 005A7972 push 0x8077E4
    c.ecx = c.esp + 0x3D4u;  // 005A7977 lea ecx, [esp+0x3D4]
    CallAt(c, 0x0011EB50, 0x005A7983);  // 005A797E call 0x0011EB50
    c.edi = c.eax;  // 005A7983 mov edi, eax
    c.esi = R32(0x921E54u);  // 005A7985 mov esi, [0x00921E54]
    c.esi = c.esi + 0xDB4u;  // 005A798B add esi, 0xDB4
    W32(c.esp + 0x558u, 0x71u);  // 005A7991 mov dword ptr [esp+0x558], 0x71
    if (R32(c.esi + 0x8u) <= 0xCu) {  // 005A79A0 jnbe 0x005A79AD
        Push(c, 0x10u);  // 005A79A2 push 0x10
        Push(c, 0xDu);  // 005A79A4 push 0x0D
        c.ecx = c.esi;  // 005A79A6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A79AD);  // 005A79A8 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A79AD mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A79AF movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edi);  // 005A79B7 push edi
    c.eax = c.esp + 0x1C0u;  // 005A79B8 lea eax, [esp+0x1C0]
    c.esi = c.esi + 0x30u;  // 005A79BF add esi, 0x30
    W32(c.esp + 0x1C0u, c.xmm[0].u[0]);  // 005A79C2 movss [esp+0x1C0], xmm0
    W32(c.esp + 0x1C4u, c.xmm[0].u[0]);  // 005A79CB movss [esp+0x1C4], xmm0
    W32(c.esp + 0x1C8u, c.xmm[0].u[0]);  // 005A79D4 movss [esp+0x1C8], xmm0
    c.esi = R32(c.esi);  // 005A79DD mov esi, [esi]
    Push(c, c.eax);  // 005A79DF push eax
    Push(c, c.esi);  // 005A79E0 push esi
    CallAt(c, R32(0x922620u), 0x005A79E7);  // 005A79E1 call [0x00922620]
    c.esi = R32(0x921E54u);  // 005A79E7 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A79ED mov eax, [esi+0xD04]
    c.edi = R32(c.esp + 0x1C8u);  // 005A79F3 mov edi, [esp+0x1C8]
    c.ebp = R32(c.esp + 0x1CCu);  // 005A79FA mov ebp, [esp+0x1CC]
    c.ebx = R32(c.esp + 0x1D0u);  // 005A7A01 mov ebx, [esp+0x1D0]
    c.esi = c.esi + 0xCFCu;  // 005A7A08 add esi, 0xCFC
    c.esp = c.esp + 0xCu;  // 005A7A0E add esp, 0x0C
    if (int32_t(c.eax) == 0) {  // 005A7A13 jnbe 0x005A7A20
        Push(c, 0x4u);  // 005A7A15 push 0x04
        Push(c, 0x1u);  // 005A7A17 push 0x01
        c.ecx = c.esi;  // 005A7A19 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7A20);  // 005A7A1B call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A7A20 mov esi, [esi]
    Push(c, c.ecx);  // 005A7A22 push ecx
    W32(c.esp + 0x14u, c.esp);  // 005A7A23 mov [esp+0x14], esp
    c.ecx = R32(c.esi);  // 005A7A27 mov ecx, [esi]
    c.eax = c.esp;  // 005A7A29 mov eax, esp
    W32(c.eax, c.ecx);  // 005A7A2B mov [eax], ecx
    CallAt(c, 0x0056AF50, 0x005A7A32);  // 005A7A2D call 0x0056AF50
    W32(c.eax, c.edi);  // 005A7A32 mov [eax], edi
    W32(c.eax + 0x4u, c.ebp);  // 005A7A34 mov [eax+0x04], ebp
    W32(c.eax + 0x8u, c.ebx);  // 005A7A37 mov [eax+0x08], ebx
    c.esp = c.esp + 0x4u;  // 005A7A3A add esp, 0x04
    c.ecx = c.esp + 0x3D0u;  // 005A7A3D lea ecx, [esp+0x3D0]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A7A44 mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A7A54);  // 005A7A4F call 0x0011D640
    Push(c, 0x8077D8u);  // 005A7A54 push 0x8077D8
    c.ecx = c.esp + 0x2ECu;  // 005A7A59 lea ecx, [esp+0x2EC]
    CallAt(c, 0x0011EB50, 0x005A7A65);  // 005A7A60 call 0x0011EB50
    c.edi = c.eax;  // 005A7A65 mov edi, eax
    c.esi = R32(0x921E54u);  // 005A7A67 mov esi, [0x00921E54]
    c.esi = c.esi + 0xDB4u;  // 005A7A6D add esi, 0xDB4
    W32(c.esp + 0x558u, 0x72u);  // 005A7A73 mov dword ptr [esp+0x558], 0x72
    if (R32(c.esi + 0x8u) <= 0xCu) {  // 005A7A82 jnbe 0x005A7A8F
        Push(c, 0x10u);  // 005A7A84 push 0x10
        Push(c, 0xDu);  // 005A7A86 push 0x0D
        c.ecx = c.esi;  // 005A7A88 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7A8F);  // 005A7A8A call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A7A8F mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A7A91 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edi);  // 005A7A99 push edi
    c.edx = c.esp + 0x1CCu;  // 005A7A9A lea edx, [esp+0x1CC]
    c.esi = c.esi + 0x30u;  // 005A7AA1 add esi, 0x30
    W32(c.esp + 0x1CCu, c.xmm[0].u[0]);  // 005A7AA4 movss [esp+0x1CC], xmm0
    W32(c.esp + 0x1D0u, c.xmm[0].u[0]);  // 005A7AAD movss [esp+0x1D0], xmm0
    W32(c.esp + 0x1D4u, c.xmm[0].u[0]);  // 005A7AB6 movss [esp+0x1D4], xmm0
    c.esi = R32(c.esi);  // 005A7ABF mov esi, [esi]
    Push(c, c.edx);  // 005A7AC1 push edx
    Push(c, c.esi);  // 005A7AC2 push esi
    CallAt(c, R32(0x92261Cu), 0x005A7AC9);  // 005A7AC3 call [0x0092261C]
    c.esi = R32(0x921E54u);  // 005A7AC9 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A7ACF mov eax, [esi+0xD04]
    c.edi = R32(c.esp + 0x1D4u);  // 005A7AD5 mov edi, [esp+0x1D4]
    c.ebx = R32(c.esp + 0x1D8u);  // 005A7ADC mov ebx, [esp+0x1D8]
    c.ebp = R32(c.esp + 0x1DCu);  // 005A7AE3 mov ebp, [esp+0x1DC]
    c.esi = c.esi + 0xCFCu;  // 005A7AEA add esi, 0xCFC
    c.esp = c.esp + 0xCu;  // 005A7AF0 add esp, 0x0C
    if (c.eax <= 0x1u) {  // 005A7AF6 jnbe 0x005A7B03
        Push(c, 0x5u);  // 005A7AF8 push 0x05
        Push(c, 0x2u);  // 005A7AFA push 0x02
        c.ecx = c.esi;  // 005A7AFC mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7B03);  // 005A7AFE call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A7B03 mov eax, [esi]
    Push(c, c.ecx);  // 005A7B05 push ecx
    c.eax = c.eax + 0x4u;  // 005A7B06 add eax, 0x04
    W32(c.esp + 0x14u, c.esp);  // 005A7B09 mov [esp+0x14], esp
    c.eax = R32(c.eax);  // 005A7B0D mov eax, [eax]
    c.ecx = c.esp;  // 005A7B0F mov ecx, esp
    W32(c.ecx, c.eax);  // 005A7B11 mov [ecx], eax
    CallAt(c, 0x0056ADA0, 0x005A7B18);  // 005A7B13 call 0x0056ADA0
    W32(c.eax, c.edi);  // 005A7B18 mov [eax], edi
    W32(c.eax + 0x4u, c.ebx);  // 005A7B1A mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ebp);  // 005A7B1D mov [eax+0x08], ebp
    c.esp = c.esp + 0x4u;  // 005A7B20 add esp, 0x04
    c.ecx = c.esp + 0x2E8u;  // 005A7B23 lea ecx, [esp+0x2E8]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A7B2A mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A7B3A);  // 005A7B35 call 0x0011D640
    Push(c, 0x8077D8u);  // 005A7B3A push 0x8077D8
    c.ecx = c.esp + 0x384u;  // 005A7B3F lea ecx, [esp+0x384]
    CallAt(c, 0x0011EB50, 0x005A7B4B);  // 005A7B46 call 0x0011EB50
    c.edi = c.eax;  // 005A7B4B mov edi, eax
    c.esi = R32(0x921E54u);  // 005A7B4D mov esi, [0x00921E54]
    c.esi = c.esi + 0xDB4u;  // 005A7B53 add esi, 0xDB4
    W32(c.esp + 0x558u, 0x73u);  // 005A7B59 mov dword ptr [esp+0x558], 0x73
    if (R32(c.esi + 0x8u) <= 0xCu) {  // 005A7B68 jnbe 0x005A7B75
        Push(c, 0x10u);  // 005A7B6A push 0x10
        Push(c, 0xDu);  // 005A7B6C push 0x0D
        c.ecx = c.esi;  // 005A7B6E mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7B75);  // 005A7B70 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A7B75 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A7B77 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edi);  // 005A7B7F push edi
    c.ecx = c.esp + 0x1E4u;  // 005A7B80 lea ecx, [esp+0x1E4]
    c.esi = c.esi + 0x30u;  // 005A7B87 add esi, 0x30
    W32(c.esp + 0x1E4u, c.xmm[0].u[0]);  // 005A7B8A movss [esp+0x1E4], xmm0
    W32(c.esp + 0x1E8u, c.xmm[0].u[0]);  // 005A7B93 movss [esp+0x1E8], xmm0
    W32(c.esp + 0x1ECu, c.xmm[0].u[0]);  // 005A7B9C movss [esp+0x1EC], xmm0
    c.esi = R32(c.esi);  // 005A7BA5 mov esi, [esi]
    Push(c, c.ecx);  // 005A7BA7 push ecx
    Push(c, c.esi);  // 005A7BA8 push esi
    CallAt(c, R32(0x922620u), 0x005A7BAF);  // 005A7BA9 call [0x00922620]
    c.esi = R32(0x921E54u);  // 005A7BAF mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A7BB5 mov eax, [esi+0xD04]
    c.edi = R32(c.esp + 0x1ECu);  // 005A7BBB mov edi, [esp+0x1EC]
    c.ebp = R32(c.esp + 0x1F0u);  // 005A7BC2 mov ebp, [esp+0x1F0]
    c.ebx = R32(c.esp + 0x1F4u);  // 005A7BC9 mov ebx, [esp+0x1F4]
    c.esi = c.esi + 0xCFCu;  // 005A7BD0 add esi, 0xCFC
    c.esp = c.esp + 0xCu;  // 005A7BD6 add esp, 0x0C
    if (c.eax <= 0x1u) {  // 005A7BDC jnbe 0x005A7BE9
        Push(c, 0x5u);  // 005A7BDE push 0x05
        Push(c, 0x2u);  // 005A7BE0 push 0x02
        c.ecx = c.esi;  // 005A7BE2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7BE9);  // 005A7BE4 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A7BE9 mov eax, [esi]
    Push(c, c.ecx);  // 005A7BEB push ecx
    c.eax = c.eax + 0x4u;  // 005A7BEC add eax, 0x04
    W32(c.esp + 0x14u, c.esp);  // 005A7BEF mov [esp+0x14], esp
    c.edx = R32(c.eax);  // 005A7BF3 mov edx, [eax]
    c.ecx = c.esp;  // 005A7BF5 mov ecx, esp
    W32(c.ecx, c.edx);  // 005A7BF7 mov [ecx], edx
    CallAt(c, 0x0056AF50, 0x005A7BFE);  // 005A7BF9 call 0x0056AF50
    W32(c.eax, c.edi);  // 005A7BFE mov [eax], edi
    W32(c.eax + 0x4u, c.ebp);  // 005A7C00 mov [eax+0x04], ebp
    W32(c.eax + 0x8u, c.ebx);  // 005A7C03 mov [eax+0x08], ebx
    c.esp = c.esp + 0x4u;  // 005A7C06 add esp, 0x04
    c.ecx = c.esp + 0x380u;  // 005A7C09 lea ecx, [esp+0x380]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A7C10 mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A7C20);  // 005A7C1B call 0x0011D640
    Push(c, 0x8077CCu);  // 005A7C20 push 0x8077CC
    c.ecx = c.esp + 0x2F4u;  // 005A7C25 lea ecx, [esp+0x2F4]
    CallAt(c, 0x0011EB50, 0x005A7C31);  // 005A7C2C call 0x0011EB50
    c.edi = c.eax;  // 005A7C31 mov edi, eax
    c.esi = R32(0x921E54u);  // 005A7C33 mov esi, [0x00921E54]
    c.esi = c.esi + 0xDB4u;  // 005A7C39 add esi, 0xDB4
    W32(c.esp + 0x558u, 0x74u);  // 005A7C3F mov dword ptr [esp+0x558], 0x74
    if (R32(c.esi + 0x8u) <= 0xCu) {  // 005A7C4E jnbe 0x005A7C5B
        Push(c, 0x10u);  // 005A7C50 push 0x10
        Push(c, 0xDu);  // 005A7C52 push 0x0D
        c.ecx = c.esi;  // 005A7C54 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7C5B);  // 005A7C56 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A7C5B mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A7C5D movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edi);  // 005A7C65 push edi
    c.eax = c.esp + 0x1FCu;  // 005A7C66 lea eax, [esp+0x1FC]
    c.esi = c.esi + 0x30u;  // 005A7C6D add esi, 0x30
    W32(c.esp + 0x1FCu, c.xmm[0].u[0]);  // 005A7C70 movss [esp+0x1FC], xmm0
    W32(c.esp + 0x200u, c.xmm[0].u[0]);  // 005A7C79 movss [esp+0x200], xmm0
    W32(c.esp + 0x204u, c.xmm[0].u[0]);  // 005A7C82 movss [esp+0x204], xmm0
    c.esi = R32(c.esi);  // 005A7C8B mov esi, [esi]
    Push(c, c.eax);  // 005A7C8D push eax
    Push(c, c.esi);  // 005A7C8E push esi
    CallAt(c, R32(0x92261Cu), 0x005A7C95);  // 005A7C8F call [0x0092261C]
    c.esi = R32(0x921E54u);  // 005A7C95 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A7C9B mov eax, [esi+0xD04]
    c.edi = R32(c.esp + 0x204u);  // 005A7CA1 mov edi, [esp+0x204]
    c.ebx = R32(c.esp + 0x208u);  // 005A7CA8 mov ebx, [esp+0x208]
    c.ebp = R32(c.esp + 0x20Cu);  // 005A7CAF mov ebp, [esp+0x20C]
    c.esi = c.esi + 0xCFCu;  // 005A7CB6 add esi, 0xCFC
    c.esp = c.esp + 0xCu;  // 005A7CBC add esp, 0x0C
    if (c.eax <= 0x2u) {  // 005A7CC2 jnbe 0x005A7CCF
        Push(c, 0x6u);  // 005A7CC4 push 0x06
        Push(c, 0x3u);  // 005A7CC6 push 0x03
        c.ecx = c.esi;  // 005A7CC8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7CCF);  // 005A7CCA call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A7CCF mov eax, [esi]
    Push(c, c.ecx);  // 005A7CD1 push ecx
    c.eax = c.eax + 0x8u;  // 005A7CD2 add eax, 0x08
    W32(c.esp + 0x14u, c.esp);  // 005A7CD5 mov [esp+0x14], esp
    c.edx = R32(c.eax);  // 005A7CD9 mov edx, [eax]
    c.ecx = c.esp;  // 005A7CDB mov ecx, esp
    W32(c.ecx, c.edx);  // 005A7CDD mov [ecx], edx
    CallAt(c, 0x0056ADA0, 0x005A7CE4);  // 005A7CDF call 0x0056ADA0
    W32(c.eax, c.edi);  // 005A7CE4 mov [eax], edi
    W32(c.eax + 0x4u, c.ebx);  // 005A7CE6 mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ebp);  // 005A7CE9 mov [eax+0x08], ebp
    c.esp = c.esp + 0x4u;  // 005A7CEC add esp, 0x04
    c.ecx = c.esp + 0x2F0u;  // 005A7CEF lea ecx, [esp+0x2F0]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A7CF6 mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A7D06);  // 005A7D01 call 0x0011D640
    Push(c, 0x8077CCu);  // 005A7D06 push 0x8077CC
    c.ecx = c.esp + 0x3DCu;  // 005A7D0B lea ecx, [esp+0x3DC]
    CallAt(c, 0x0011EB50, 0x005A7D17);  // 005A7D12 call 0x0011EB50
    c.edi = c.eax;  // 005A7D17 mov edi, eax
    c.esi = R32(0x921E54u);  // 005A7D19 mov esi, [0x00921E54]
    c.esi = c.esi + 0xDB4u;  // 005A7D1F add esi, 0xDB4
    W32(c.esp + 0x558u, 0x75u);  // 005A7D25 mov dword ptr [esp+0x558], 0x75
    if (R32(c.esi + 0x8u) <= 0xCu) {  // 005A7D34 jnbe 0x005A7D41
        Push(c, 0x10u);  // 005A7D36 push 0x10
        Push(c, 0xDu);  // 005A7D38 push 0x0D
        c.ecx = c.esi;  // 005A7D3A mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7D41);  // 005A7D3C call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A7D41 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A7D43 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edi);  // 005A7D4B push edi
    c.eax = c.esp + 0x214u;  // 005A7D4C lea eax, [esp+0x214]
    c.esi = c.esi + 0x30u;  // 005A7D53 add esi, 0x30
    W32(c.esp + 0x214u, c.xmm[0].u[0]);  // 005A7D56 movss [esp+0x214], xmm0
    W32(c.esp + 0x218u, c.xmm[0].u[0]);  // 005A7D5F movss [esp+0x218], xmm0
    W32(c.esp + 0x21Cu, c.xmm[0].u[0]);  // 005A7D68 movss [esp+0x21C], xmm0
    c.esi = R32(c.esi);  // 005A7D71 mov esi, [esi]
    Push(c, c.eax);  // 005A7D73 push eax
    Push(c, c.esi);  // 005A7D74 push esi
    CallAt(c, R32(0x922620u), 0x005A7D7B);  // 005A7D75 call [0x00922620]
    c.esi = R32(0x921E54u);  // 005A7D7B mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A7D81 mov eax, [esi+0xD04]
    c.edi = R32(c.esp + 0x21Cu);  // 005A7D87 mov edi, [esp+0x21C]
    c.ebx = R32(c.esp + 0x220u);  // 005A7D8E mov ebx, [esp+0x220]
    c.ebp = R32(c.esp + 0x224u);  // 005A7D95 mov ebp, [esp+0x224]
    c.esi = c.esi + 0xCFCu;  // 005A7D9C add esi, 0xCFC
    c.esp = c.esp + 0xCu;  // 005A7DA2 add esp, 0x0C
    if (c.eax <= 0x2u) {  // 005A7DA8 jnbe 0x005A7DB5
        Push(c, 0x6u);  // 005A7DAA push 0x06
        Push(c, 0x3u);  // 005A7DAC push 0x03
        c.ecx = c.esi;  // 005A7DAE mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7DB5);  // 005A7DB0 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A7DB5 mov eax, [esi]
    Push(c, c.ecx);  // 005A7DB7 push ecx
    c.eax = c.eax + 0x8u;  // 005A7DB8 add eax, 0x08
    W32(c.esp + 0x14u, c.esp);  // 005A7DBB mov [esp+0x14], esp
    c.edx = R32(c.eax);  // 005A7DBF mov edx, [eax]
    c.ecx = c.esp;  // 005A7DC1 mov ecx, esp
    W32(c.ecx, c.edx);  // 005A7DC3 mov [ecx], edx
    CallAt(c, 0x0056AF50, 0x005A7DCA);  // 005A7DC5 call 0x0056AF50
    W32(c.eax, c.edi);  // 005A7DCA mov [eax], edi
    W32(c.eax + 0x4u, c.ebx);  // 005A7DCC mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ebp);  // 005A7DCF mov [eax+0x08], ebp
    c.esp = c.esp + 0x4u;  // 005A7DD2 add esp, 0x04
    c.ecx = c.esp + 0x3D8u;  // 005A7DD5 lea ecx, [esp+0x3D8]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A7DDC mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A7DEC);  // 005A7DE7 call 0x0011D640
    Push(c, 0x8077BCu);  // 005A7DEC push 0x8077BC
    c.ecx = c.esp + 0x2FCu;  // 005A7DF1 lea ecx, [esp+0x2FC]
    CallAt(c, 0x0011EB50, 0x005A7DFD);  // 005A7DF8 call 0x0011EB50
    c.edi = c.eax;  // 005A7DFD mov edi, eax
    c.esi = R32(0x921E54u);  // 005A7DFF mov esi, [0x00921E54]
    c.esi = c.esi + 0xDB4u;  // 005A7E05 add esi, 0xDB4
    W32(c.esp + 0x558u, 0x76u);  // 005A7E0B mov dword ptr [esp+0x558], 0x76
    if (R32(c.esi + 0x8u) <= 0xCu) {  // 005A7E1A jnbe 0x005A7E27
        Push(c, 0x10u);  // 005A7E1C push 0x10
        Push(c, 0xDu);  // 005A7E1E push 0x0D
        c.ecx = c.esi;  // 005A7E20 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7E27);  // 005A7E22 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A7E27 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A7E29 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edi);  // 005A7E31 push edi
    c.eax = c.esp + 0x22Cu;  // 005A7E32 lea eax, [esp+0x22C]
    c.esi = c.esi + 0x30u;  // 005A7E39 add esi, 0x30
    W32(c.esp + 0x22Cu, c.xmm[0].u[0]);  // 005A7E3C movss [esp+0x22C], xmm0
    W32(c.esp + 0x230u, c.xmm[0].u[0]);  // 005A7E45 movss [esp+0x230], xmm0
    W32(c.esp + 0x234u, c.xmm[0].u[0]);  // 005A7E4E movss [esp+0x234], xmm0
    c.esi = R32(c.esi);  // 005A7E57 mov esi, [esi]
    Push(c, c.eax);  // 005A7E59 push eax
    Push(c, c.esi);  // 005A7E5A push esi
    CallAt(c, R32(0x92261Cu), 0x005A7E61);  // 005A7E5B call [0x0092261C]
    c.esi = R32(0x921E54u);  // 005A7E61 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A7E67 mov eax, [esi+0xD04]
    c.edi = R32(c.esp + 0x234u);  // 005A7E6D mov edi, [esp+0x234]
    c.ebx = R32(c.esp + 0x238u);  // 005A7E74 mov ebx, [esp+0x238]
    c.ebp = R32(c.esp + 0x23Cu);  // 005A7E7B mov ebp, [esp+0x23C]
    c.esi = c.esi + 0xCFCu;  // 005A7E82 add esi, 0xCFC
    c.esp = c.esp + 0xCu;  // 005A7E88 add esp, 0x0C
    if (c.eax <= 0x3u) {  // 005A7E8E jnbe 0x005A7E9B
        Push(c, 0x7u);  // 005A7E90 push 0x07
        Push(c, 0x4u);  // 005A7E92 push 0x04
        c.ecx = c.esi;  // 005A7E94 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7E9B);  // 005A7E96 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A7E9B mov eax, [esi]
    Push(c, c.ecx);  // 005A7E9D push ecx
    c.eax = c.eax + 0xCu;  // 005A7E9E add eax, 0x0C
    W32(c.esp + 0x14u, c.esp);  // 005A7EA1 mov [esp+0x14], esp
    c.edx = R32(c.eax);  // 005A7EA5 mov edx, [eax]
    c.ecx = c.esp;  // 005A7EA7 mov ecx, esp
    W32(c.ecx, c.edx);  // 005A7EA9 mov [ecx], edx
    CallAt(c, 0x0056ADA0, 0x005A7EB0);  // 005A7EAB call 0x0056ADA0
    W32(c.eax, c.edi);  // 005A7EB0 mov [eax], edi
    W32(c.eax + 0x4u, c.ebx);  // 005A7EB2 mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ebp);  // 005A7EB5 mov [eax+0x08], ebp
    c.esp = c.esp + 0x4u;  // 005A7EB8 add esp, 0x04
    c.ecx = c.esp + 0x2F8u;  // 005A7EBB lea ecx, [esp+0x2F8]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A7EC2 mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A7ED2);  // 005A7ECD call 0x0011D640
    Push(c, 0x8077BCu);  // 005A7ED2 push 0x8077BC
    c.ecx = c.esp + 0x394u;  // 005A7ED7 lea ecx, [esp+0x394]
    CallAt(c, 0x0011EB50, 0x005A7EE3);  // 005A7EDE call 0x0011EB50
    c.edi = c.eax;  // 005A7EE3 mov edi, eax
    c.esi = R32(0x921E54u);  // 005A7EE5 mov esi, [0x00921E54]
    c.esi = c.esi + 0xDB4u;  // 005A7EEB add esi, 0xDB4
    W32(c.esp + 0x558u, 0x77u);  // 005A7EF1 mov dword ptr [esp+0x558], 0x77
    if (R32(c.esi + 0x8u) <= 0xCu) {  // 005A7F00 jnbe 0x005A7F0D
        Push(c, 0x10u);  // 005A7F02 push 0x10
        Push(c, 0xDu);  // 005A7F04 push 0x0D
        c.ecx = c.esi;  // 005A7F06 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7F0D);  // 005A7F08 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A7F0D mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A7F0F movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edi);  // 005A7F17 push edi
    c.eax = c.esp + 0x244u;  // 005A7F18 lea eax, [esp+0x244]
    c.esi = c.esi + 0x30u;  // 005A7F1F add esi, 0x30
    W32(c.esp + 0x244u, c.xmm[0].u[0]);  // 005A7F22 movss [esp+0x244], xmm0
    W32(c.esp + 0x248u, c.xmm[0].u[0]);  // 005A7F2B movss [esp+0x248], xmm0
    W32(c.esp + 0x24Cu, c.xmm[0].u[0]);  // 005A7F34 movss [esp+0x24C], xmm0
    c.esi = R32(c.esi);  // 005A7F3D mov esi, [esi]
    Push(c, c.eax);  // 005A7F3F push eax
    Push(c, c.esi);  // 005A7F40 push esi
    CallAt(c, R32(0x922620u), 0x005A7F47);  // 005A7F41 call [0x00922620]
    c.esi = R32(0x921E54u);  // 005A7F47 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A7F4D mov eax, [esi+0xD04]
    c.edi = R32(c.esp + 0x24Cu);  // 005A7F53 mov edi, [esp+0x24C]
    c.ebp = R32(c.esp + 0x250u);  // 005A7F5A mov ebp, [esp+0x250]
    c.ebx = R32(c.esp + 0x254u);  // 005A7F61 mov ebx, [esp+0x254]
    c.esi = c.esi + 0xCFCu;  // 005A7F68 add esi, 0xCFC
    c.esp = c.esp + 0xCu;  // 005A7F6E add esp, 0x0C
    if (c.eax <= 0x3u) {  // 005A7F74 jnbe 0x005A7F81
        Push(c, 0x7u);  // 005A7F76 push 0x07
        Push(c, 0x4u);  // 005A7F78 push 0x04
        c.ecx = c.esi;  // 005A7F7A mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7F81);  // 005A7F7C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A7F81 mov eax, [esi]
    Push(c, c.ecx);  // 005A7F83 push ecx
    c.eax = c.eax + 0xCu;  // 005A7F84 add eax, 0x0C
    W32(c.esp + 0x14u, c.esp);  // 005A7F87 mov [esp+0x14], esp
    c.edx = R32(c.eax);  // 005A7F8B mov edx, [eax]
    c.ecx = c.esp;  // 005A7F8D mov ecx, esp
    W32(c.ecx, c.edx);  // 005A7F8F mov [ecx], edx
    CallAt(c, 0x0056AF50, 0x005A7F96);  // 005A7F91 call 0x0056AF50
    W32(c.eax, c.edi);  // 005A7F96 mov [eax], edi
    W32(c.eax + 0x4u, c.ebp);  // 005A7F98 mov [eax+0x04], ebp
    W32(c.eax + 0x8u, c.ebx);  // 005A7F9B mov [eax+0x08], ebx
    c.esp = c.esp + 0x4u;  // 005A7F9E add esp, 0x04
    c.ecx = c.esp + 0x390u;  // 005A7FA1 lea ecx, [esp+0x390]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A7FA8 mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A7FB8);  // 005A7FB3 call 0x0011D640
    Push(c, 0x807A38u);  // 005A7FB8 push 0x807A38
    c.ecx = c.esp + 0x304u;  // 005A7FBD lea ecx, [esp+0x304]
    CallAt(c, 0x0011EB50, 0x005A7FC9);  // 005A7FC4 call 0x0011EB50
    c.edi = c.eax;  // 005A7FC9 mov edi, eax
    c.esi = R32(0x921E54u);  // 005A7FCB mov esi, [0x00921E54]
    c.esi = c.esi + 0xDB4u;  // 005A7FD1 add esi, 0xDB4
    W32(c.esp + 0x558u, 0x78u);  // 005A7FD7 mov dword ptr [esp+0x558], 0x78
    if (R32(c.esi + 0x8u) <= 0xCu) {  // 005A7FE6 jnbe 0x005A7FF3
        Push(c, 0x10u);  // 005A7FE8 push 0x10
        Push(c, 0xDu);  // 005A7FEA push 0x0D
        c.ecx = c.esi;  // 005A7FEC mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A7FF3);  // 005A7FEE call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A7FF3 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A7FF5 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edi);  // 005A7FFD push edi
    c.eax = c.esp + 0x25Cu;  // 005A7FFE lea eax, [esp+0x25C]
    c.esi = c.esi + 0x30u;  // 005A8005 add esi, 0x30
    W32(c.esp + 0x25Cu, c.xmm[0].u[0]);  // 005A8008 movss [esp+0x25C], xmm0
    W32(c.esp + 0x260u, c.xmm[0].u[0]);  // 005A8011 movss [esp+0x260], xmm0
    W32(c.esp + 0x264u, c.xmm[0].u[0]);  // 005A801A movss [esp+0x264], xmm0
    c.esi = R32(c.esi);  // 005A8023 mov esi, [esi]
    Push(c, c.eax);  // 005A8025 push eax
    Push(c, c.esi);  // 005A8026 push esi
    CallAt(c, R32(0x92261Cu), 0x005A802D);  // 005A8027 call [0x0092261C]
    c.esi = R32(0x921E54u);  // 005A802D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8033 mov eax, [esi+0xD04]
    c.edi = R32(c.esp + 0x264u);  // 005A8039 mov edi, [esp+0x264]
    c.ebx = R32(c.esp + 0x268u);  // 005A8040 mov ebx, [esp+0x268]
    c.ebp = R32(c.esp + 0x26Cu);  // 005A8047 mov ebp, [esp+0x26C]
    c.esi = c.esi + 0xCFCu;  // 005A804E add esi, 0xCFC
    c.esp = c.esp + 0xCu;  // 005A8054 add esp, 0x0C
    if (c.eax <= 0x4u) {  // 005A805A jnbe 0x005A8067
        Push(c, 0x8u);  // 005A805C push 0x08
        Push(c, 0x5u);  // 005A805E push 0x05
        c.ecx = c.esi;  // 005A8060 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8067);  // 005A8062 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8067 mov eax, [esi]
    Push(c, c.ecx);  // 005A8069 push ecx
    c.eax = c.eax + 0x10u;  // 005A806A add eax, 0x10
    W32(c.esp + 0x14u, c.esp);  // 005A806D mov [esp+0x14], esp
    c.edx = R32(c.eax);  // 005A8071 mov edx, [eax]
    c.ecx = c.esp;  // 005A8073 mov ecx, esp
    W32(c.ecx, c.edx);  // 005A8075 mov [ecx], edx
    CallAt(c, 0x0056ADA0, 0x005A807C);  // 005A8077 call 0x0056ADA0
    W32(c.eax, c.edi);  // 005A807C mov [eax], edi
    W32(c.eax + 0x4u, c.ebx);  // 005A807E mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ebp);  // 005A8081 mov [eax+0x08], ebp
    c.esp = c.esp + 0x4u;  // 005A8084 add esp, 0x04
    c.ecx = c.esp + 0x300u;  // 005A8087 lea ecx, [esp+0x300]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A808E mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A809E);  // 005A8099 call 0x0011D640
    Push(c, 0x807A38u);  // 005A809E push 0x807A38
    c.ecx = c.esp + 0x3E4u;  // 005A80A3 lea ecx, [esp+0x3E4]
    CallAt(c, 0x0011EB50, 0x005A80AF);  // 005A80AA call 0x0011EB50
    c.edi = c.eax;  // 005A80AF mov edi, eax
    c.esi = R32(0x921E54u);  // 005A80B1 mov esi, [0x00921E54]
    c.esi = c.esi + 0xDB4u;  // 005A80B7 add esi, 0xDB4
    W32(c.esp + 0x558u, 0x79u);  // 005A80BD mov dword ptr [esp+0x558], 0x79
    if (R32(c.esi + 0x8u) <= 0xCu) {  // 005A80CC jnbe 0x005A80D9
        Push(c, 0x10u);  // 005A80CE push 0x10
        Push(c, 0xDu);  // 005A80D0 push 0x0D
        c.ecx = c.esi;  // 005A80D2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A80D9);  // 005A80D4 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A80D9 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A80DB movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edi);  // 005A80E3 push edi
    c.eax = c.esp + 0x274u;  // 005A80E4 lea eax, [esp+0x274]
    c.esi = c.esi + 0x30u;  // 005A80EB add esi, 0x30
    W32(c.esp + 0x274u, c.xmm[0].u[0]);  // 005A80EE movss [esp+0x274], xmm0
    W32(c.esp + 0x278u, c.xmm[0].u[0]);  // 005A80F7 movss [esp+0x278], xmm0
    W32(c.esp + 0x27Cu, c.xmm[0].u[0]);  // 005A8100 movss [esp+0x27C], xmm0
    c.esi = R32(c.esi);  // 005A8109 mov esi, [esi]
    Push(c, c.eax);  // 005A810B push eax
    Push(c, c.esi);  // 005A810C push esi
    CallAt(c, R32(0x922620u), 0x005A8113);  // 005A810D call [0x00922620]
    c.esi = R32(0x921E54u);  // 005A8113 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8119 mov eax, [esi+0xD04]
    c.edi = R32(c.esp + 0x27Cu);  // 005A811F mov edi, [esp+0x27C]
    c.ebx = R32(c.esp + 0x280u);  // 005A8126 mov ebx, [esp+0x280]
    c.ebp = R32(c.esp + 0x284u);  // 005A812D mov ebp, [esp+0x284]
    c.esi = c.esi + 0xCFCu;  // 005A8134 add esi, 0xCFC
    c.esp = c.esp + 0xCu;  // 005A813A add esp, 0x0C
    if (c.eax <= 0x4u) {  // 005A8140 jnbe 0x005A814D
        Push(c, 0x8u);  // 005A8142 push 0x08
        Push(c, 0x5u);  // 005A8144 push 0x05
        c.ecx = c.esi;  // 005A8146 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A814D);  // 005A8148 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A814D mov eax, [esi]
    Push(c, c.ecx);  // 005A814F push ecx
    c.eax = c.eax + 0x10u;  // 005A8150 add eax, 0x10
    W32(c.esp + 0x14u, c.esp);  // 005A8153 mov [esp+0x14], esp
    c.edx = R32(c.eax);  // 005A8157 mov edx, [eax]
    c.ecx = c.esp;  // 005A8159 mov ecx, esp
    W32(c.ecx, c.edx);  // 005A815B mov [ecx], edx
    CallAt(c, 0x0056AF50, 0x005A8162);  // 005A815D call 0x0056AF50
    W32(c.eax, c.edi);  // 005A8162 mov [eax], edi
    W32(c.eax + 0x4u, c.ebx);  // 005A8164 mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ebp);  // 005A8167 mov [eax+0x08], ebp
    c.esp = c.esp + 0x4u;  // 005A816A add esp, 0x04
    c.ecx = c.esp + 0x3E0u;  // 005A816D lea ecx, [esp+0x3E0]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A8174 mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A8184);  // 005A817F call 0x0011D640
    Push(c, 0x807A60u);  // 005A8184 push 0x807A60
    c.ecx = c.esp + 0x30Cu;  // 005A8189 lea ecx, [esp+0x30C]
    CallAt(c, 0x0011EB50, 0x005A8195);  // 005A8190 call 0x0011EB50
    c.edi = c.eax;  // 005A8195 mov edi, eax
    c.esi = R32(0x921E54u);  // 005A8197 mov esi, [0x00921E54]
    c.esi = c.esi + 0xDB4u;  // 005A819D add esi, 0xDB4
    W32(c.esp + 0x558u, 0x7Au);  // 005A81A3 mov dword ptr [esp+0x558], 0x7A
    if (R32(c.esi + 0x8u) <= 0xCu) {  // 005A81B2 jnbe 0x005A81BF
        Push(c, 0x10u);  // 005A81B4 push 0x10
        Push(c, 0xDu);  // 005A81B6 push 0x0D
        c.ecx = c.esi;  // 005A81B8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A81BF);  // 005A81BA call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A81BF mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A81C1 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edi);  // 005A81C9 push edi
    c.eax = c.esp + 0x28Cu;  // 005A81CA lea eax, [esp+0x28C]
    c.esi = c.esi + 0x30u;  // 005A81D1 add esi, 0x30
    W32(c.esp + 0x28Cu, c.xmm[0].u[0]);  // 005A81D4 movss [esp+0x28C], xmm0
    W32(c.esp + 0x290u, c.xmm[0].u[0]);  // 005A81DD movss [esp+0x290], xmm0
    W32(c.esp + 0x294u, c.xmm[0].u[0]);  // 005A81E6 movss [esp+0x294], xmm0
    c.esi = R32(c.esi);  // 005A81EF mov esi, [esi]
    Push(c, c.eax);  // 005A81F1 push eax
    Push(c, c.esi);  // 005A81F2 push esi
    CallAt(c, R32(0x92261Cu), 0x005A81F9);  // 005A81F3 call [0x0092261C]
    c.esi = R32(0x921E54u);  // 005A81F9 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A81FF mov eax, [esi+0xD04]
    c.edi = R32(c.esp + 0x294u);  // 005A8205 mov edi, [esp+0x294]
    c.ebx = R32(c.esp + 0x298u);  // 005A820C mov ebx, [esp+0x298]
    c.ebp = R32(c.esp + 0x29Cu);  // 005A8213 mov ebp, [esp+0x29C]
    c.esi = c.esi + 0xCFCu;  // 005A821A add esi, 0xCFC
    c.esp = c.esp + 0xCu;  // 005A8220 add esp, 0x0C
    if (c.eax <= 0x5u) {  // 005A8226 jnbe 0x005A8233
        Push(c, 0x9u);  // 005A8228 push 0x09
        Push(c, 0x6u);  // 005A822A push 0x06
        c.ecx = c.esi;  // 005A822C mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8233);  // 005A822E call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8233 mov eax, [esi]
    Push(c, c.ecx);  // 005A8235 push ecx
    c.eax = c.eax + 0x14u;  // 005A8236 add eax, 0x14
    W32(c.esp + 0x14u, c.esp);  // 005A8239 mov [esp+0x14], esp
    c.edx = R32(c.eax);  // 005A823D mov edx, [eax]
    c.ecx = c.esp;  // 005A823F mov ecx, esp
    W32(c.ecx, c.edx);  // 005A8241 mov [ecx], edx
    CallAt(c, 0x0056ADA0, 0x005A8248);  // 005A8243 call 0x0056ADA0
    W32(c.eax, c.edi);  // 005A8248 mov [eax], edi
    W32(c.eax + 0x4u, c.ebx);  // 005A824A mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ebp);  // 005A824D mov [eax+0x08], ebp
    c.esp = c.esp + 0x4u;  // 005A8250 add esp, 0x04
    c.ecx = c.esp + 0x308u;  // 005A8253 lea ecx, [esp+0x308]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A825A mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A826A);  // 005A8265 call 0x0011D640
    Push(c, 0x807A60u);  // 005A826A push 0x807A60
    c.ecx = c.esp + 0x3A4u;  // 005A826F lea ecx, [esp+0x3A4]
    CallAt(c, 0x0011EB50, 0x005A827B);  // 005A8276 call 0x0011EB50
    c.edi = c.eax;  // 005A827B mov edi, eax
    c.esi = R32(0x921E54u);  // 005A827D mov esi, [0x00921E54]
    c.esi = c.esi + 0xDB4u;  // 005A8283 add esi, 0xDB4
    W32(c.esp + 0x558u, 0x7Bu);  // 005A8289 mov dword ptr [esp+0x558], 0x7B
    if (R32(c.esi + 0x8u) <= 0xCu) {  // 005A8298 jnbe 0x005A82A5
        Push(c, 0x10u);  // 005A829A push 0x10
        Push(c, 0xDu);  // 005A829C push 0x0D
        c.ecx = c.esi;  // 005A829E mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A82A5);  // 005A82A0 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A82A5 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A82A7 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edi);  // 005A82AF push edi
    c.eax = c.esp + 0x2A4u;  // 005A82B0 lea eax, [esp+0x2A4]
    c.esi = c.esi + 0x30u;  // 005A82B7 add esi, 0x30
    W32(c.esp + 0x2A4u, c.xmm[0].u[0]);  // 005A82BA movss [esp+0x2A4], xmm0
    W32(c.esp + 0x2A8u, c.xmm[0].u[0]);  // 005A82C3 movss [esp+0x2A8], xmm0
    W32(c.esp + 0x2ACu, c.xmm[0].u[0]);  // 005A82CC movss [esp+0x2AC], xmm0
    c.esi = R32(c.esi);  // 005A82D5 mov esi, [esi]
    Push(c, c.eax);  // 005A82D7 push eax
    Push(c, c.esi);  // 005A82D8 push esi
    CallAt(c, R32(0x922620u), 0x005A82DF);  // 005A82D9 call [0x00922620]
    c.esi = R32(0x921E54u);  // 005A82DF mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A82E5 mov eax, [esi+0xD04]
    c.edi = R32(c.esp + 0x2ACu);  // 005A82EB mov edi, [esp+0x2AC]
    c.ebx = R32(c.esp + 0x2B0u);  // 005A82F2 mov ebx, [esp+0x2B0]
    c.ebp = R32(c.esp + 0x2B4u);  // 005A82F9 mov ebp, [esp+0x2B4]
    c.esi = c.esi + 0xCFCu;  // 005A8300 add esi, 0xCFC
    c.esp = c.esp + 0xCu;  // 005A8306 add esp, 0x0C
    if (c.eax <= 0x5u) {  // 005A830C jnbe 0x005A8319
        Push(c, 0x9u);  // 005A830E push 0x09
        Push(c, 0x6u);  // 005A8310 push 0x06
        c.ecx = c.esi;  // 005A8312 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8319);  // 005A8314 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8319 mov eax, [esi]
    Push(c, c.ecx);  // 005A831B push ecx
    c.eax = c.eax + 0x14u;  // 005A831C add eax, 0x14
    W32(c.esp + 0x14u, c.esp);  // 005A831F mov [esp+0x14], esp
    c.edx = R32(c.eax);  // 005A8323 mov edx, [eax]
    c.ecx = c.esp;  // 005A8325 mov ecx, esp
    W32(c.ecx, c.edx);  // 005A8327 mov [ecx], edx
    CallAt(c, 0x0056AF50, 0x005A832E);  // 005A8329 call 0x0056AF50
    W32(c.eax, c.edi);  // 005A832E mov [eax], edi
    W32(c.eax + 0x4u, c.ebx);  // 005A8330 mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ebp);  // 005A8333 mov [eax+0x08], ebp
    c.esp = c.esp + 0x4u;  // 005A8336 add esp, 0x04
    c.ecx = c.esp + 0x3A0u;  // 005A8339 lea ecx, [esp+0x3A0]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A8340 mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A8350);  // 005A834B call 0x0011D640
    c.esi = 0x1u;  // 005A8350 mov esi, 0x01
    c.edi = 0u;  // 005A8355 xor edi, edi
    goto loc_005A8360;  // 005A8357 jmp 0x005A8360
loc_005A8360:
    c.ebp = R32(0x921E54u);  // 005A8360 mov ebp, [0x00921E54]
    c.ecx = R32(c.ebp + 0xD04u);  // 005A8366 mov ecx, [ebp+0xD04]
    c.ebp = c.ebp + 0xCFCu;  // 005A836C add ebp, 0xCFC
    c.eax = c.esi - 0x1u;  // 005A8372 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 005A8377 jb 0x005A8385
        c.ecx = c.esi + 0x3u;  // 005A8379 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 005A837C push ecx
        Push(c, c.esi);  // 005A837D push esi
        c.ecx = c.ebp;  // 005A837E mov ecx, ebp
        CallAt(c, 0x00015A90, 0x005A8385);  // 005A8380 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 005A8385 mov eax, [ebp]
    c.edx = R32(c.eax + c.edi * 1);  // 005A8388 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 005A838B add eax, edi
    Push(c, c.edx);  // 005A838D push edx
    CallAt(c, 0x0011DB20, 0x005A8393);  // 005A838E call 0x0011DB20
    c.ebp = c.eax;  // 005A8393 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 005A8395 add esp, 0x04
    if (c.ebp == 0) {  // 005A839A jnz 0x005A83A1
        c.ebp = 0x922E94u;  // 005A839C mov ebp, 0x922E94
    }
    Push(c, 0x226A09BFu);  // 005A83A1 push 0x226A09BF
    c.ecx = c.ebp;  // 005A83A6 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x005A83AD);  // 005A83A8 call 0x0011DB70
    if (c.eax == 0) {  // 005A83AF jnz 0x005A83E8
        LoadSS(c, 0, R32(0x922EB8u));  // 005A83B1 movss xmm0, dword ptr [0x00922EB8]
        c.eax = c.esp + 0x42Cu;  // 005A83B9 lea eax, [esp+0x42C]
        Push(c, c.eax);  // 005A83C0 push eax
        Push(c, 0x226A09BFu);  // 005A83C1 push 0x226A09BF
        c.ecx = c.ebp;  // 005A83C6 mov ecx, ebp
        W32(c.esp + 0x434u, c.xmm[0].u[0]);  // 005A83C8 movss [esp+0x434], xmm0
        W32(c.esp + 0x438u, c.xmm[0].u[0]);  // 005A83D1 movss [esp+0x438], xmm0
        W32(c.esp + 0x43Cu, c.xmm[0].u[0]);  // 005A83DA movss [esp+0x43C], xmm0
        CallAt(c, 0x005B41B0, 0x005A83E8);  // 005A83E3 call 0x005B41B0
    }
    c.ecx = R32(c.eax);  // 005A83E8 mov ecx, [eax]
    c.ebp = R32(0x921E54u);  // 005A83EA mov ebp, [0x00921E54]
    c.ebp = c.ebp + 0xCFCu;  // 005A83F0 add ebp, 0xCFC
    W32(c.esp + 0x14u, c.ecx);  // 005A83F6 mov [esp+0x14], ecx
    c.eax = R32(c.ebp + 0x8u);  // 005A83FA mov eax, [ebp+0x08]
    c.edx = c.esi - 0x1u;  // 005A83FD lea edx, [esi-0x01]
    if (c.edx >= c.eax) {  // 005A8402 jb 0x005A8410
        c.eax = c.esi + 0x3u;  // 005A8404 lea eax, [esi+0x03]
        Push(c, c.eax);  // 005A8407 push eax
        Push(c, c.esi);  // 005A8408 push esi
        c.ecx = c.ebp;  // 005A8409 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x005A8410);  // 005A840B call 0x00015A90
    }
    c.ebp = R32(c.ebp);  // 005A8410 mov ebp, [ebp]
    c.ecx = R32(c.ebp + c.edi * 1);  // 005A8413 mov ecx, [ebp+edi*1]
    c.ebp = c.ebp + c.edi;  // 005A8417 add ebp, edi
    Push(c, c.ecx);  // 005A8419 push ecx
    CallAt(c, 0x0011DB20, 0x005A841F);  // 005A841A call 0x0011DB20
    c.ebp = c.eax;  // 005A841F mov ebp, eax
    c.esp = c.esp + 0x4u;  // 005A8421 add esp, 0x04
    if (c.ebp == 0) {  // 005A8426 jnz 0x005A842D
        c.ebp = 0x922E94u;  // 005A8428 mov ebp, 0x922E94
    }
    Push(c, 0x226A4D8Bu);  // 005A842D push 0x226A4D8B
    c.ecx = c.ebp;  // 005A8432 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x005A8439);  // 005A8434 call 0x0011DB70
    if (c.eax == 0) {  // 005A843B jnz 0x005A8474
        LoadSS(c, 0, R32(0x922EB8u));  // 005A843D movss xmm0, dword ptr [0x00922EB8]
        c.edx = c.esp + 0x444u;  // 005A8445 lea edx, [esp+0x444]
        Push(c, c.edx);  // 005A844C push edx
        Push(c, 0x226A4D8Bu);  // 005A844D push 0x226A4D8B
        c.ecx = c.ebp;  // 005A8452 mov ecx, ebp
        W32(c.esp + 0x44Cu, c.xmm[0].u[0]);  // 005A8454 movss [esp+0x44C], xmm0
        W32(c.esp + 0x450u, c.xmm[0].u[0]);  // 005A845D movss [esp+0x450], xmm0
        W32(c.esp + 0x454u, c.xmm[0].u[0]);  // 005A8466 movss [esp+0x454], xmm0
        CallAt(c, 0x005B41B0, 0x005A8474);  // 005A846F call 0x005B41B0
    }
    c.ebp = R32(0x921E54u);  // 005A8474 mov ebp, [0x00921E54]
    c.ebx = R32(c.eax);  // 005A847A mov ebx, [eax]
    c.ecx = R32(c.ebp + 0xD04u);  // 005A847C mov ecx, [ebp+0xD04]
    c.ebp = c.ebp + 0xCFCu;  // 005A8482 add ebp, 0xCFC
    c.eax = c.esi - 0x1u;  // 005A8488 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 005A848D jnb 0x005A8496
        c.eax = R32(c.ebp);  // 005A848F mov eax, [ebp]
        c.eax = c.eax + c.edi;  // 005A8492 add eax, edi
        goto loc_005A84A9;  // 005A8494 jmp 0x005A84A9
    }
    c.ecx = c.esi + 0x3u;  // 005A8496 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005A8499 push ecx
    Push(c, c.esi);  // 005A849A push esi
    c.ecx = c.ebp;  // 005A849B mov ecx, ebp
    CallAt(c, 0x00015A90, 0x005A84A2);  // 005A849D call 0x00015A90
    c.eax = R32(c.ebp);  // 005A84A2 mov eax, [ebp]
    c.ecx = c.edi;  // 005A84A5 mov ecx, edi
    c.eax = c.eax + c.ecx;  // 005A84A7 add eax, ecx
loc_005A84A9:
    c.edx = R32(c.esp + 0x14u);  // 005A84A9 mov edx, [esp+0x14]
    c.eax = R32(c.eax);  // 005A84AD mov eax, [eax]
    Push(c, 0x1u);  // 005A84AF push 0x01
    Push(c, c.edx);  // 005A84B1 push edx
    Push(c, c.ebx);  // 005A84B2 push ebx
    Push(c, c.eax);  // 005A84B3 push eax
    CallAt(c, R32(0x9226F8u), 0x005A84BA);  // 005A84B4 call [0x009226F8]
    c.esp = c.esp + 0x10u;  // 005A84BA add esp, 0x10
    c.edi = c.edi + 0x4u;  // 005A84BD add edi, 0x04
    c.esi = c.esi + 1u;  // 005A84C0 inc esi
    c.ecx = 0u;  // 005A84C1 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 005A84C3 lea eax, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x6u)) ? 1u : 0u);  // 005A84C9 setl cl
    c.eax = c.ecx;  // 005A84CC mov eax, ecx
    if (c.eax != 0) goto loc_005A8360;  // 005A84D0 jnz 0x005A8360
    c.esi = 0u;  // 005A84D6 xor esi, esi
    goto loc_005A84E0;  // 005A84D8 jmp 0x005A84E0
loc_005A84E0:
    c.edi = R32(0x921E54u);  // 005A84E0 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xD04u);  // 005A84E6 mov eax, [edi+0xD04]
    c.edi = c.edi + 0xCFCu;  // 005A84EC add edi, 0xCFC
    ua = c.esi; ub = c.eax;
    c.ecx = c.esi * 4;  // 005A84F4 lea ecx, [esi*4]
    c.ebx = c.ecx;  // 005A84FB mov ebx, ecx
    if (ua < ub) {  // 005A84FD jnb 0x005A8505
        c.eax = R32(c.edi);  // 005A84FF mov eax, [edi]
        c.eax = c.eax + c.ecx;  // 005A8501 add eax, ecx
        goto loc_005A8518;  // 005A8503 jmp 0x005A8518
    }
    c.eax = c.esi + 0x1u;  // 005A8505 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 005A8508 lea edx, [eax+0x03]
    Push(c, c.edx);  // 005A850B push edx
    Push(c, c.eax);  // 005A850C push eax
    c.ecx = c.edi;  // 005A850D mov ecx, edi
    CallAt(c, 0x00015A90, 0x005A8514);  // 005A850F call 0x00015A90
    c.eax = R32(c.edi);  // 005A8514 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 005A8516 add eax, ebx
loc_005A8518:
    c.ecx = R32(0x921E54u);  // 005A8518 mov ecx, [0x00921E54]
    c.ecx = R32(c.ecx + 0xA20u);  // 005A851E mov ecx, [ecx+0xA20]
    c.eax = R32(c.eax);  // 005A8524 mov eax, [eax]
    Push(c, c.ecx);  // 005A8526 push ecx
    Push(c, c.eax);  // 005A8527 push eax
    CallAt(c, R32(0x9224FCu), 0x005A852E);  // 005A8528 call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 005A852E add esp, 0x08
    c.esi = c.esi + 1u;  // 005A8531 inc esi
    c.eax = 0u;  // 005A8532 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x6u)) ? 1u : 0u);  // 005A8537 setl al
    if (c.eax != 0) goto loc_005A84E0;  // 005A853C jnz 0x005A84E0
    Push(c, 0x8077A8u);  // 005A853E push 0x8077A8
    c.ecx = c.esp + 0x104u;  // 005A8543 lea ecx, [esp+0x104]
    CallAt(c, 0x0011EB50, 0x005A854F);  // 005A854A call 0x0011EB50
    Push(c, 0x8077A8u);  // 005A854F push 0x8077A8
    c.ecx = c.esp + 0xFCu;  // 005A8554 lea ecx, [esp+0xFC]
    W32(c.esp + 0x55Cu, 0x7Cu);  // 005A855B mov dword ptr [esp+0x55C], 0x7C
    CallAt(c, 0x0011EB50, 0x005A856B);  // 005A8566 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 005A856B movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(0x921E54u);  // 005A8573 mov edx, [0x00921E54]
    W8(c.esp + 0x558u, uint8_t(0x7Du));  // 005A8579 mov byte ptr [esp+0x558], 0x7D
    W32(c.esp + 0x2B8u, c.xmm[0].u[0]);  // 005A8581 movss [esp+0x2B8], xmm0
    W32(c.esp + 0x2BCu, c.xmm[0].u[0]);  // 005A858A movss [esp+0x2BC], xmm0
    W32(c.esp + 0x2C0u, c.xmm[0].u[0]);  // 005A8593 movss [esp+0x2C0], xmm0
    c.eax = R32(c.edx + 0x8ACu);  // 005A859C mov eax, [edx+0x8AC]
    c.ecx = c.esp + 0x100u;  // 005A85A2 lea ecx, [esp+0x100]
    Push(c, c.ecx);  // 005A85A9 push ecx
    c.edx = c.esp + 0x2BCu;  // 005A85AA lea edx, [esp+0x2BC]
    Push(c, c.edx);  // 005A85B1 push edx
    Push(c, c.eax);  // 005A85B2 push eax
    CallAt(c, R32(0x922620u), 0x005A85B9);  // 005A85B3 call [0x00922620]
    c.ecx = R32(c.esp + 0x2C8u);  // 005A85B9 mov ecx, [esp+0x2C8]
    c.eax = R32(c.esp + 0x2C4u);  // 005A85C0 mov eax, [esp+0x2C4]
    c.edx = R32(c.esp + 0x2CCu);  // 005A85C7 mov edx, [esp+0x2CC]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A85CE movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x46Cu, c.ecx);  // 005A85D6 mov [esp+0x46C], ecx
    W32(c.esp + 0x468u, c.eax);  // 005A85DD mov [esp+0x468], eax
    c.eax = R32(0x921E54u);  // 005A85E4 mov eax, [0x00921E54]
    W32(c.esp + 0x470u, c.edx);  // 005A85E9 mov [esp+0x470], edx
    c.ecx = c.esp + 0x104u;  // 005A85F0 lea ecx, [esp+0x104]
    Push(c, c.ecx);  // 005A85F7 push ecx
    c.edx = c.esp + 0x28Cu;  // 005A85F8 lea edx, [esp+0x28C]
    W32(c.esp + 0x28Cu, c.xmm[0].u[0]);  // 005A85FF movss [esp+0x28C], xmm0
    W32(c.esp + 0x290u, c.xmm[0].u[0]);  // 005A8608 movss [esp+0x290], xmm0
    W32(c.esp + 0x294u, c.xmm[0].u[0]);  // 005A8611 movss [esp+0x294], xmm0
    c.eax = R32(c.eax + 0x8ACu);  // 005A861A mov eax, [eax+0x8AC]
    Push(c, c.edx);  // 005A8620 push edx
    Push(c, c.eax);  // 005A8621 push eax
    CallAt(c, R32(0x92261Cu), 0x005A8628);  // 005A8622 call [0x0092261C]
    c.eax = R32(c.esp + 0x294u);  // 005A8628 mov eax, [esp+0x294]
    c.esi = R32(0x921E54u);  // 005A862F mov esi, [0x00921E54]
    c.ecx = R32(c.esp + 0x298u);  // 005A8635 mov ecx, [esp+0x298]
    c.edx = R32(c.esp + 0x29Cu);  // 005A863C mov edx, [esp+0x29C]
    c.esi = c.esi + 0xCFCu;  // 005A8643 add esi, 0xCFC
    W32(c.esp + 0x48Cu, c.eax);  // 005A8649 mov [esp+0x48C], eax
    W32(c.esp + 0x490u, c.ecx);  // 005A8650 mov [esp+0x490], ecx
    W32(c.esp + 0x494u, c.edx);  // 005A8657 mov [esp+0x494], edx
    c.eax = R32(c.esi + 0x8u);  // 005A865E mov eax, [esi+0x08]
    c.ebp = 0x4u;  // 005A8661 mov ebp, 0x04
    c.esp = c.esp + 0x18u;  // 005A8666 add esp, 0x18
    ua = c.eax; ub = c.ebp;
    c.ebx = 0x5u;  // 005A866B mov ebx, 0x05
    if (ua <= ub) {  // 005A8670 jnbe 0x005A867C
        Push(c, 0x8u);  // 005A8672 push 0x08
        Push(c, c.ebx);  // 005A8674 push ebx
        c.ecx = c.esi;  // 005A8675 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A867C);  // 005A8677 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A867C mov eax, [esi]
    Push(c, 0x1u);  // 005A867E push 0x01
    c.ecx = c.esp + 0x460u;  // 005A8680 lea ecx, [esp+0x460]
    Push(c, c.ecx);  // 005A8687 push ecx
    c.eax = c.eax + 0x10u;  // 005A8688 add eax, 0x10
    c.eax = R32(c.eax);  // 005A868B mov eax, [eax]
    c.edx = c.esp + 0x47Cu;  // 005A868D lea edx, [esp+0x47C]
    Push(c, c.edx);  // 005A8694 push edx
    Push(c, c.eax);  // 005A8695 push eax
    CallAt(c, R32(0x9226F8u), 0x005A869C);  // 005A8696 call [0x009226F8]
    c.esp = c.esp + 0x10u;  // 005A869C add esp, 0x10
    c.ecx = c.esp + 0xF8u;  // 005A869F lea ecx, [esp+0xF8]
    W8(c.esp + 0x558u, uint8_t(0x7Cu));  // 005A86A6 mov byte ptr [esp+0x558], 0x7C
    CallAt(c, 0x0011D640, 0x005A86B3);  // 005A86AE call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 005A86B3 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x100u;  // 005A86B6 lea ecx, [esp+0x100]
    W32(c.esp + 0x558u, c.edi);  // 005A86BD mov [esp+0x558], edi
    CallAt(c, 0x0011D640, 0x005A86C9);  // 005A86C4 call 0x0011D640
    Push(c, 0x8077A8u);  // 005A86C9 push 0x8077A8
    c.ecx = c.esp + 0x10Cu;  // 005A86CE lea ecx, [esp+0x10C]
    CallAt(c, 0x0011EB50, 0x005A86DA);  // 005A86D5 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005A86DA xorps xmm0, xmm0
    c.esi = R32(0x921E54u);  // 005A86DD mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A86E3 add esi, 0xCFC
    W32(c.esp + 0x558u, 0x7Eu);  // 005A86E9 mov dword ptr [esp+0x558], 0x7E
    W32(c.esp + 0x48Cu, c.xmm[0].u[0]);  // 005A86F4 movss [esp+0x48C], xmm0
    W32(c.esp + 0x490u, c.xmm[0].u[0]);  // 005A86FD movss [esp+0x490], xmm0
    W32(c.esp + 0x494u, c.xmm[0].u[0]);  // 005A8706 movss [esp+0x494], xmm0
    W32(c.esp + 0x3FCu, c.xmm[0].u[0]);  // 005A870F movss [esp+0x3FC], xmm0
    W32(c.esp + 0x400u, c.xmm[0].u[0]);  // 005A8718 movss [esp+0x400], xmm0
    W32(c.esp + 0x404u, c.xmm[0].u[0]);  // 005A8721 movss [esp+0x404], xmm0
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 005A872D jnbe 0x005A8739
        Push(c, 0x8u);  // 005A872F push 0x08
        Push(c, c.ebx);  // 005A8731 push ebx
        c.ecx = c.esi;  // 005A8732 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8739);  // 005A8734 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8739 mov eax, [esi]
    c.ecx = R32(0x921E54u);  // 005A873B mov ecx, [0x00921E54]
    c.ecx = R32(c.ecx + 0x8ACu);  // 005A8741 mov ecx, [ecx+0x8AC]
    Push(c, 0x1u);  // 005A8747 push 0x01
    c.edx = c.esp + 0x490u;  // 005A8749 lea edx, [esp+0x490]
    Push(c, c.edx);  // 005A8750 push edx
    c.edx = c.esp + 0x404u;  // 005A8751 lea edx, [esp+0x404]
    Push(c, c.edx);  // 005A8758 push edx
    c.edx = c.esp + 0x114u;  // 005A8759 lea edx, [esp+0x114]
    Push(c, c.edx);  // 005A8760 push edx
    c.eax = c.eax + 0x10u;  // 005A8761 add eax, 0x10
    c.eax = R32(c.eax);  // 005A8764 mov eax, [eax]
    Push(c, c.ecx);  // 005A8766 push ecx
    Push(c, c.eax);  // 005A8767 push eax
    CallAt(c, R32(0x9224F4u), 0x005A876E);  // 005A8768 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 005A876E add esp, 0x18
    c.ecx = c.esp + 0x108u;  // 005A8771 lea ecx, [esp+0x108]
    W32(c.esp + 0x558u, c.edi);  // 005A8778 mov [esp+0x558], edi
    CallAt(c, 0x0011D640, 0x005A8784);  // 005A877F call 0x0011D640
    c.esi = R32(0x921E54u);  // 005A8784 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A878A mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8790 add esi, 0xCFC
    c.edi = 0x2u;  // 005A8796 mov edi, 0x02
    if (c.eax <= c.edi) {  // 005A879D jnbe 0x005A87AA
        Push(c, 0x6u);  // 005A879F push 0x06
        Push(c, 0x3u);  // 005A87A1 push 0x03
        c.ecx = c.esi;  // 005A87A3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A87AA);  // 005A87A5 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A87AA mov esi, [esi]
    Push(c, c.ecx);  // 005A87AC push ecx
    c.esi = c.esi + 0x8u;  // 005A87AD add esi, 0x08
    W32(c.esp + 0x14u, c.esp);  // 005A87B0 mov [esp+0x14], esp
    c.ecx = R32(c.esi);  // 005A87B4 mov ecx, [esi]
    c.eax = c.esp;  // 005A87B6 mov eax, esp
    W32(c.eax, c.ecx);  // 005A87B8 mov [eax], ecx
    CallAt(c, 0x001A3ED0, 0x005A87BF);  // 005A87BA call 0x001A3ED0
    c.edx = R32(0x8C9188u);  // 005A87BF mov edx, [0x008C9188]
    W32(c.eax, c.edx);  // 005A87C5 mov [eax], edx
    c.esi = R32(0x921E54u);  // 005A87C7 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A87CD mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A87D3 add esi, 0xCFC
    c.esp = c.esp + 0x4u;  // 005A87D9 add esp, 0x04
    if (c.eax <= c.ebx) {  // 005A87DE jnbe 0x005A87EB
        Push(c, 0x9u);  // 005A87E0 push 0x09
        Push(c, 0x6u);  // 005A87E2 push 0x06
        c.ecx = c.esi;  // 005A87E4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A87EB);  // 005A87E6 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A87EB mov eax, [esi]
    Push(c, c.ecx);  // 005A87ED push ecx
    c.eax = c.eax + 0x14u;  // 005A87EE add eax, 0x14
    W32(c.esp + 0x14u, c.esp);  // 005A87F1 mov [esp+0x14], esp
    c.eax = R32(c.eax);  // 005A87F5 mov eax, [eax]
    c.ecx = c.esp;  // 005A87F7 mov ecx, esp
    W32(c.ecx, c.eax);  // 005A87F9 mov [ecx], eax
    CallAt(c, 0x001A3ED0, 0x005A8800);  // 005A87FB call 0x001A3ED0
    c.ecx = R32(0x8C9194u);  // 005A8800 mov ecx, [0x008C9194]
    W32(c.eax, c.ecx);  // 005A8806 mov [eax], ecx
    c.esi = R32(0x921E54u);  // 005A8808 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A880E mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8814 add esi, 0xCFC
    c.esp = c.esp + 0x4u;  // 005A881A add esp, 0x04
    if (int32_t(c.eax) == 0) {  // 005A881F jnbe 0x005A882B
        Push(c, c.ebp);  // 005A8821 push ebp
        Push(c, 0x1u);  // 005A8822 push 0x01
        c.ecx = c.esi;  // 005A8824 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A882B);  // 005A8826 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A882B mov esi, [esi]
    c.edx = R32(c.esi);  // 005A882D mov edx, [esi]
    Push(c, 0xCu);  // 005A882F push 0x0C
    W32(c.esp + 0x114u, c.edx);  // 005A8831 mov [esp+0x114], edx
    CallAt(c, R32(0x922928u), 0x005A883E);  // 005A8838 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A883E add esp, 0x04
    if (c.eax != 0) {  // 005A8843 jz 0x005A8864
        W32(c.eax, 0x7F48D4u);  // 005A8845 mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A884B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5673C0u);  // 005A8851 mov dword ptr [eax+0x04], 0x5673C0
        c.ecx = R32(c.esp + 0x110u);  // 005A8858 mov ecx, [esp+0x110]
        W32(c.eax + 0x8u, c.ecx);  // 005A885F mov [eax+0x08], ecx
        goto loc_005A8866;  // 005A8862 jmp 0x005A8866
    }
    c.eax = 0u;  // 005A8864 xor eax, eax
loc_005A8866:
    c.edx = R32(c.esp + 0x110u);  // 005A8866 mov edx, [esp+0x110]
    Push(c, 0x0u);  // 005A886D push 0x00
    Push(c, c.eax);  // 005A886F push eax
    Push(c, c.edx);  // 005A8870 push edx
    Push(c, 0x0u);  // 005A8871 push 0x00
    Push(c, 0x0u);  // 005A8873 push 0x00
    Push(c, 0x0u);  // 005A8875 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A887D);  // 005A8877 call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005A887D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8883 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8889 add esi, 0xCFC
    c.esp = c.esp + 0x18u;  // 005A888F add esp, 0x18
    if (c.eax <= 0x1u) {  // 005A8895 jnbe 0x005A88A0
        Push(c, c.ebx);  // 005A8897 push ebx
        Push(c, c.edi);  // 005A8898 push edi
        c.ecx = c.esi;  // 005A8899 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A88A0);  // 005A889B call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A88A0 mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 005A88A2 add eax, ebp
    c.eax = R32(c.eax);  // 005A88A4 mov eax, [eax]
    Push(c, 0xCu);  // 005A88A6 push 0x0C
    W32(c.esp + 0x11Cu, c.eax);  // 005A88A8 mov [esp+0x11C], eax
    CallAt(c, R32(0x922928u), 0x005A88B5);  // 005A88AF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A88B5 add esp, 0x04
    if (c.eax != 0) {  // 005A88BA jz 0x005A88DB
        W32(c.eax, 0x7F48D4u);  // 005A88BC mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A88C2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56A370u);  // 005A88C8 mov dword ptr [eax+0x04], 0x56A370
        c.ecx = R32(c.esp + 0x118u);  // 005A88CF mov ecx, [esp+0x118]
        W32(c.eax + 0x8u, c.ecx);  // 005A88D6 mov [eax+0x08], ecx
        goto loc_005A88DD;  // 005A88D9 jmp 0x005A88DD
    }
    c.eax = 0u;  // 005A88DB xor eax, eax
loc_005A88DD:
    c.edx = R32(c.esp + 0x118u);  // 005A88DD mov edx, [esp+0x118]
    Push(c, 0x0u);  // 005A88E4 push 0x00
    Push(c, c.eax);  // 005A88E6 push eax
    Push(c, c.edx);  // 005A88E7 push edx
    Push(c, 0x0u);  // 005A88E8 push 0x00
    Push(c, 0x0u);  // 005A88EA push 0x00
    Push(c, 0x0u);  // 005A88EC push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A88F4);  // 005A88EE call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005A88F4 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A88FA mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8900 add esi, 0xCFC
    c.esp = c.esp + 0x18u;  // 005A8906 add esp, 0x18
    if (c.eax <= c.edi) {  // 005A890B jnbe 0x005A8918
        Push(c, 0x6u);  // 005A890D push 0x06
        Push(c, 0x3u);  // 005A890F push 0x03
        c.ecx = c.esi;  // 005A8911 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8918);  // 005A8913 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8918 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 005A891A add eax, 0x08
    c.eax = R32(c.eax);  // 005A891D mov eax, [eax]
    Push(c, 0xCu);  // 005A891F push 0x0C
    W32(c.esp + 0x124u, c.eax);  // 005A8921 mov [esp+0x124], eax
    CallAt(c, R32(0x922928u), 0x005A892E);  // 005A8928 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A892E add esp, 0x04
    if (c.eax != 0) {  // 005A8933 jz 0x005A8954
        W32(c.eax, 0x7F48D4u);  // 005A8935 mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A893B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x57E9D0u);  // 005A8941 mov dword ptr [eax+0x04], 0x57E9D0
        c.ecx = R32(c.esp + 0x120u);  // 005A8948 mov ecx, [esp+0x120]
        W32(c.eax + 0x8u, c.ecx);  // 005A894F mov [eax+0x08], ecx
        goto loc_005A8956;  // 005A8952 jmp 0x005A8956
    }
    c.eax = 0u;  // 005A8954 xor eax, eax
loc_005A8956:
    c.edx = R32(c.esp + 0x120u);  // 005A8956 mov edx, [esp+0x120]
    Push(c, 0x0u);  // 005A895D push 0x00
    Push(c, c.eax);  // 005A895F push eax
    Push(c, c.edx);  // 005A8960 push edx
    Push(c, 0x0u);  // 005A8961 push 0x00
    Push(c, 0x0u);  // 005A8963 push 0x00
    Push(c, 0x0u);  // 005A8965 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A896D);  // 005A8967 call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005A896D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8973 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8979 add esi, 0xCFC
    c.esp = c.esp + 0x18u;  // 005A897F add esp, 0x18
    if (c.eax <= 0x3u) {  // 005A8985 jnbe 0x005A8991
        Push(c, 0x7u);  // 005A8987 push 0x07
        Push(c, c.ebp);  // 005A8989 push ebp
        c.ecx = c.esi;  // 005A898A mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8991);  // 005A898C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8991 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 005A8993 add eax, 0x0C
    c.eax = R32(c.eax);  // 005A8996 mov eax, [eax]
    Push(c, 0xCu);  // 005A8998 push 0x0C
    W32(c.esp + 0x12Cu, c.eax);  // 005A899A mov [esp+0x12C], eax
    CallAt(c, R32(0x922928u), 0x005A89A7);  // 005A89A1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A89A7 add esp, 0x04
    if (c.eax != 0) {  // 005A89AC jz 0x005A89CD
        W32(c.eax, 0x7F48D4u);  // 005A89AE mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A89B4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56A470u);  // 005A89BA mov dword ptr [eax+0x04], 0x56A470
        c.ecx = R32(c.esp + 0x128u);  // 005A89C1 mov ecx, [esp+0x128]
        W32(c.eax + 0x8u, c.ecx);  // 005A89C8 mov [eax+0x08], ecx
        goto loc_005A89CF;  // 005A89CB jmp 0x005A89CF
    }
    c.eax = 0u;  // 005A89CD xor eax, eax
loc_005A89CF:
    c.edx = R32(c.esp + 0x128u);  // 005A89CF mov edx, [esp+0x128]
    Push(c, 0x0u);  // 005A89D6 push 0x00
    Push(c, c.eax);  // 005A89D8 push eax
    Push(c, c.edx);  // 005A89D9 push edx
    Push(c, 0x0u);  // 005A89DA push 0x00
    Push(c, 0x0u);  // 005A89DC push 0x00
    Push(c, 0x0u);  // 005A89DE push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A89E6);  // 005A89E0 call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005A89E6 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A89EC mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A89F2 add esi, 0xCFC
    c.esp = c.esp + 0x18u;  // 005A89F8 add esp, 0x18
    if (c.eax <= c.ebp) {  // 005A89FD jnbe 0x005A8A09
        Push(c, 0x8u);  // 005A89FF push 0x08
        Push(c, c.ebx);  // 005A8A01 push ebx
        c.ecx = c.esi;  // 005A8A02 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8A09);  // 005A8A04 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8A09 mov eax, [esi]
    c.eax = c.eax + 0x10u;  // 005A8A0B add eax, 0x10
    c.eax = R32(c.eax);  // 005A8A0E mov eax, [eax]
    Push(c, 0xCu);  // 005A8A10 push 0x0C
    W32(c.esp + 0x134u, c.eax);  // 005A8A12 mov [esp+0x134], eax
    CallAt(c, R32(0x922928u), 0x005A8A1F);  // 005A8A19 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A8A1F add esp, 0x04
    if (c.eax != 0) {  // 005A8A24 jz 0x005A8A45
        W32(c.eax, 0x7F48D4u);  // 005A8A26 mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A8A2C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56A5D0u);  // 005A8A32 mov dword ptr [eax+0x04], 0x56A5D0
        c.ecx = R32(c.esp + 0x130u);  // 005A8A39 mov ecx, [esp+0x130]
        W32(c.eax + 0x8u, c.ecx);  // 005A8A40 mov [eax+0x08], ecx
        goto loc_005A8A47;  // 005A8A43 jmp 0x005A8A47
    }
    c.eax = 0u;  // 005A8A45 xor eax, eax
loc_005A8A47:
    c.edx = R32(c.esp + 0x130u);  // 005A8A47 mov edx, [esp+0x130]
    Push(c, 0x0u);  // 005A8A4E push 0x00
    Push(c, c.eax);  // 005A8A50 push eax
    Push(c, c.edx);  // 005A8A51 push edx
    Push(c, 0x0u);  // 005A8A52 push 0x00
    Push(c, 0x0u);  // 005A8A54 push 0x00
    Push(c, 0x0u);  // 005A8A56 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A8A5E);  // 005A8A58 call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005A8A5E mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8A64 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8A6A add esi, 0xCFC
    c.esp = c.esp + 0x18u;  // 005A8A70 add esp, 0x18
    if (c.eax <= c.ebx) {  // 005A8A75 jnbe 0x005A8A82
        Push(c, 0x9u);  // 005A8A77 push 0x09
        Push(c, 0x6u);  // 005A8A79 push 0x06
        c.ecx = c.esi;  // 005A8A7B mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8A82);  // 005A8A7D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8A82 mov eax, [esi]
    c.eax = c.eax + 0x14u;  // 005A8A84 add eax, 0x14
    c.eax = R32(c.eax);  // 005A8A87 mov eax, [eax]
    Push(c, 0xCu);  // 005A8A89 push 0x0C
    W32(c.esp + 0x13Cu, c.eax);  // 005A8A8B mov [esp+0x13C], eax
    CallAt(c, R32(0x922928u), 0x005A8A98);  // 005A8A92 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A8A98 add esp, 0x04
    if (c.eax != 0) {  // 005A8A9D jz 0x005A8ABE
        W32(c.eax, 0x7F48D4u);  // 005A8A9F mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A8AA5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56A510u);  // 005A8AAB mov dword ptr [eax+0x04], 0x56A510
        c.ecx = R32(c.esp + 0x138u);  // 005A8AB2 mov ecx, [esp+0x138]
        W32(c.eax + 0x8u, c.ecx);  // 005A8AB9 mov [eax+0x08], ecx
        goto loc_005A8AC0;  // 005A8ABC jmp 0x005A8AC0
    }
    c.eax = 0u;  // 005A8ABE xor eax, eax
loc_005A8AC0:
    c.edx = R32(c.esp + 0x138u);  // 005A8AC0 mov edx, [esp+0x138]
    Push(c, 0x0u);  // 005A8AC7 push 0x00
    Push(c, c.eax);  // 005A8AC9 push eax
    Push(c, c.edx);  // 005A8ACA push edx
    Push(c, 0x0u);  // 005A8ACB push 0x00
    Push(c, 0x0u);  // 005A8ACD push 0x00
    Push(c, 0x0u);  // 005A8ACF push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A8AD7);  // 005A8AD1 call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005A8AD7 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8ADD mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8AE3 add esi, 0xCFC
    c.esp = c.esp + 0x18u;  // 005A8AE9 add esp, 0x18
    if (c.eax <= c.ebx) {  // 005A8AEE jnbe 0x005A8AFB
        Push(c, 0x9u);  // 005A8AF0 push 0x09
        Push(c, 0x6u);  // 005A8AF2 push 0x06
        c.ecx = c.esi;  // 005A8AF4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8AFB);  // 005A8AF6 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8AFB mov eax, [esi]
    c.eax = c.eax + 0x14u;  // 005A8AFD add eax, 0x14
    c.eax = R32(c.eax);  // 005A8B00 mov eax, [eax]
    Push(c, 0xCu);  // 005A8B02 push 0x0C
    W32(c.esp + 0x144u, c.eax);  // 005A8B04 mov [esp+0x144], eax
    CallAt(c, R32(0x922928u), 0x005A8B11);  // 005A8B0B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A8B11 add esp, 0x04
    if (c.eax != 0) {  // 005A8B16 jz 0x005A8B37
        W32(c.eax, 0x7F48D4u);  // 005A8B18 mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A8B1E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x59D4F0u);  // 005A8B24 mov dword ptr [eax+0x04], 0x59D4F0
        c.ecx = R32(c.esp + 0x140u);  // 005A8B2B mov ecx, [esp+0x140]
        W32(c.eax + 0x8u, c.ecx);  // 005A8B32 mov [eax+0x08], ecx
        goto loc_005A8B39;  // 005A8B35 jmp 0x005A8B39
    }
    c.eax = 0u;  // 005A8B37 xor eax, eax
loc_005A8B39:
    c.edx = R32(c.esp + 0x140u);  // 005A8B39 mov edx, [esp+0x140]
    Push(c, 0x0u);  // 005A8B40 push 0x00
    Push(c, c.eax);  // 005A8B42 push eax
    Push(c, c.edx);  // 005A8B43 push edx
    Push(c, 0x0u);  // 005A8B44 push 0x00
    Push(c, 0x0u);  // 005A8B46 push 0x00
    Push(c, 0x0u);  // 005A8B48 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A8B50);  // 005A8B4A call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005A8B50 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8B56 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8B5C add esi, 0xCFC
    c.esp = c.esp + 0x18u;  // 005A8B62 add esp, 0x18
    if (int32_t(c.eax) == 0) {  // 005A8B67 jnbe 0x005A8B73
        Push(c, c.ebp);  // 005A8B69 push ebp
        Push(c, 0x1u);  // 005A8B6A push 0x01
        c.ecx = c.esi;  // 005A8B6C mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8B73);  // 005A8B6E call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A8B73 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A8B79 mov eax, [edi+0xC9C]
    c.esi = R32(c.esi);  // 005A8B7F mov esi, [esi]
    c.edi = c.edi + 0xC94u;  // 005A8B81 add edi, 0xC94
    if (int32_t(c.eax) == 0) {  // 005A8B89 jnbe 0x005A8B95
        Push(c, c.ebp);  // 005A8B8B push ebp
        Push(c, 0x1u);  // 005A8B8C push 0x01
        c.ecx = c.edi;  // 005A8B8E mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A8B95);  // 005A8B90 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8B95 mov eax, [esi]
    c.edi = R32(c.edi);  // 005A8B97 mov edi, [edi]
    W32(c.edi, c.eax);  // 005A8B99 mov [edi], eax
    c.esi = R32(0x921E54u);  // 005A8B9B mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A8BA1 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A8BA7 add esi, 0xC94
    if (int32_t(c.eax) == 0) {  // 005A8BAF jnbe 0x005A8BBB
        Push(c, c.ebp);  // 005A8BB1 push ebp
        Push(c, 0x1u);  // 005A8BB2 push 0x01
        c.ecx = c.esi;  // 005A8BB4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8BBB);  // 005A8BB6 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A8BBB mov esi, [esi]
    c.esi = R32(c.esi);  // 005A8BBD mov esi, [esi]
    Push(c, 0x8077A0u);  // 005A8BBF push 0x8077A0
    Push(c, c.esi);  // 005A8BC4 push esi
    W32(c.esp + 0x4E8u, c.esi);  // 005A8BC5 mov [esp+0x4E8], esi
    CallAt(c, 0x0011DB20, 0x005A8BD1);  // 005A8BCC call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A8BD1 add esp, 0x04
    if (c.eax == 0) {  // 005A8BD6 jnz 0x005A8BDD
        c.eax = 0x922E94u;  // 005A8BD8 mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A8BDD push 0xCD4EFD7
    c.ecx = c.eax;  // 005A8BE2 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A8BE9);  // 005A8BE4 call 0x00458DA0
    c.ecx = c.eax;  // 005A8BE9 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A8BF0);  // 005A8BEB call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A8BF0 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8BF6 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8BFC add esi, 0xCFC
    if (c.eax <= c.ebp) {  // 005A8C04 jnbe 0x005A8C10
        Push(c, 0x8u);  // 005A8C06 push 0x08
        Push(c, c.ebx);  // 005A8C08 push ebx
        c.ecx = c.esi;  // 005A8C09 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8C10);  // 005A8C0B call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A8C10 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005A8C16 mov esi, [esi]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A8C18 mov eax, [edi+0xC9C]
    c.edi = c.edi + 0xC94u;  // 005A8C1E add edi, 0xC94
    c.esi = c.esi + 0x10u;  // 005A8C24 add esi, 0x10
    if (c.eax <= 0x1u) {  // 005A8C2A jnbe 0x005A8C36
        Push(c, c.ebx);  // 005A8C2C push ebx
        Push(c, 0x2u);  // 005A8C2D push 0x02
        c.ecx = c.edi;  // 005A8C2F mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A8C36);  // 005A8C31 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A8C36 mov eax, [edi]
    c.ecx = R32(c.esi);  // 005A8C38 mov ecx, [esi]
    c.eax = c.eax + c.ebp;  // 005A8C3A add eax, ebp
    W32(c.eax, c.ecx);  // 005A8C3C mov [eax], ecx
    c.esi = R32(0x921E54u);  // 005A8C3E mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A8C44 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A8C4A add esi, 0xC94
    if (c.eax <= 0x1u) {  // 005A8C53 jnbe 0x005A8C5F
        Push(c, c.ebx);  // 005A8C55 push ebx
        Push(c, 0x2u);  // 005A8C56 push 0x02
        c.ecx = c.esi;  // 005A8C58 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8C5F);  // 005A8C5A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8C5F mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 005A8C61 add eax, ebp
    c.eax = R32(c.eax);  // 005A8C63 mov eax, [eax]
    Push(c, 0x807798u);  // 005A8C65 push 0x807798
    Push(c, c.eax);  // 005A8C6A push eax
    W32(c.esp + 0x4C0u, c.eax);  // 005A8C6B mov [esp+0x4C0], eax
    CallAt(c, 0x0011DB20, 0x005A8C77);  // 005A8C72 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A8C77 add esp, 0x04
    if (c.eax == 0) {  // 005A8C7C jnz 0x005A8C83
        c.eax = 0x922E94u;  // 005A8C7E mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A8C83 push 0xCD4EFD7
    c.ecx = c.eax;  // 005A8C88 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A8C8F);  // 005A8C8A call 0x00458DA0
    c.ecx = c.eax;  // 005A8C8F mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A8C96);  // 005A8C91 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A8C96 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8C9C mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8CA2 add esi, 0xCFC
    if (c.eax <= 0x1u) {  // 005A8CAB jnbe 0x005A8CB7
        Push(c, c.ebx);  // 005A8CAD push ebx
        Push(c, 0x2u);  // 005A8CAE push 0x02
        c.ecx = c.esi;  // 005A8CB0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8CB7);  // 005A8CB2 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A8CB7 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005A8CBD mov esi, [esi]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A8CBF mov eax, [edi+0xC9C]
    c.edi = c.edi + 0xC94u;  // 005A8CC5 add edi, 0xC94
    c.esi = c.esi + c.ebp;  // 005A8CCB add esi, ebp
    if (c.eax <= 0x2u) {  // 005A8CD0 jnbe 0x005A8CDD
        Push(c, 0x6u);  // 005A8CD2 push 0x06
        Push(c, 0x3u);  // 005A8CD4 push 0x03
        c.ecx = c.edi;  // 005A8CD6 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A8CDD);  // 005A8CD8 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A8CDD mov eax, [edi]
    c.edx = R32(c.esi);  // 005A8CDF mov edx, [esi]
    c.eax = c.eax + 0x8u;  // 005A8CE1 add eax, 0x08
    W32(c.eax, c.edx);  // 005A8CE4 mov [eax], edx
    c.esi = R32(0x921E54u);  // 005A8CE6 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A8CEC mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A8CF2 add esi, 0xC94
    if (c.eax <= 0x2u) {  // 005A8CFB jnbe 0x005A8D08
        Push(c, 0x6u);  // 005A8CFD push 0x06
        Push(c, 0x3u);  // 005A8CFF push 0x03
        c.ecx = c.esi;  // 005A8D01 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8D08);  // 005A8D03 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8D08 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 005A8D0A add eax, 0x08
    c.eax = R32(c.eax);  // 005A8D0D mov eax, [eax]
    Push(c, 0x807790u);  // 005A8D0F push 0x807790
    Push(c, c.eax);  // 005A8D14 push eax
    W32(c.esp + 0x4DCu, c.eax);  // 005A8D15 mov [esp+0x4DC], eax
    CallAt(c, 0x0011DB20, 0x005A8D21);  // 005A8D1C call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A8D21 add esp, 0x04
    if (c.eax == 0) {  // 005A8D26 jnz 0x005A8D2D
        c.eax = 0x922E94u;  // 005A8D28 mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A8D2D push 0xCD4EFD7
    c.ecx = c.eax;  // 005A8D32 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A8D39);  // 005A8D34 call 0x00458DA0
    c.ecx = c.eax;  // 005A8D39 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A8D40);  // 005A8D3B call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A8D40 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8D46 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8D4C add esi, 0xCFC
    if (c.eax <= c.ebx) {  // 005A8D54 jnbe 0x005A8D61
        Push(c, 0x9u);  // 005A8D56 push 0x09
        Push(c, 0x6u);  // 005A8D58 push 0x06
        c.ecx = c.esi;  // 005A8D5A mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8D61);  // 005A8D5C call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A8D61 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005A8D67 mov esi, [esi]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A8D69 mov eax, [edi+0xC9C]
    c.edi = c.edi + 0xC94u;  // 005A8D6F add edi, 0xC94
    c.esi = c.esi + 0x14u;  // 005A8D75 add esi, 0x14
    if (c.eax <= 0x3u) {  // 005A8D7B jnbe 0x005A8D87
        Push(c, 0x7u);  // 005A8D7D push 0x07
        Push(c, c.ebp);  // 005A8D7F push ebp
        c.ecx = c.edi;  // 005A8D80 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A8D87);  // 005A8D82 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A8D87 mov eax, [edi]
    c.ecx = R32(c.esi);  // 005A8D89 mov ecx, [esi]
    c.eax = c.eax + 0xCu;  // 005A8D8B add eax, 0x0C
    W32(c.eax, c.ecx);  // 005A8D8E mov [eax], ecx
    c.esi = R32(0x921E54u);  // 005A8D90 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A8D96 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A8D9C add esi, 0xC94
    if (c.eax <= 0x3u) {  // 005A8DA5 jnbe 0x005A8DB1
        Push(c, 0x7u);  // 005A8DA7 push 0x07
        Push(c, c.ebp);  // 005A8DA9 push ebp
        c.ecx = c.esi;  // 005A8DAA mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8DB1);  // 005A8DAC call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8DB1 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 005A8DB3 add eax, 0x0C
    c.eax = R32(c.eax);  // 005A8DB6 mov eax, [eax]
    Push(c, 0x807788u);  // 005A8DB8 push 0x807788
    Push(c, c.eax);  // 005A8DBD push eax
    W32(c.esp + 0x4C8u, c.eax);  // 005A8DBE mov [esp+0x4C8], eax
    CallAt(c, 0x0011DB20, 0x005A8DCA);  // 005A8DC5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A8DCA add esp, 0x04
    if (c.eax == 0) {  // 005A8DCF jnz 0x005A8DD6
        c.eax = 0x922E94u;  // 005A8DD1 mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A8DD6 push 0xCD4EFD7
    c.ecx = c.eax;  // 005A8DDB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A8DE2);  // 005A8DDD call 0x00458DA0
    c.ecx = c.eax;  // 005A8DE2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A8DE9);  // 005A8DE4 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A8DE9 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8DEF mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8DF5 add esi, 0xCFC
    if (c.eax <= 0x2u) {  // 005A8DFE jnbe 0x005A8E0B
        Push(c, 0x6u);  // 005A8E00 push 0x06
        Push(c, 0x3u);  // 005A8E02 push 0x03
        c.ecx = c.esi;  // 005A8E04 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8E0B);  // 005A8E06 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A8E0B mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005A8E11 mov esi, [esi]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A8E13 mov eax, [edi+0xC9C]
    c.edi = c.edi + 0xC94u;  // 005A8E19 add edi, 0xC94
    c.esi = c.esi + 0x8u;  // 005A8E1F add esi, 0x08
    if (c.eax <= c.ebp) {  // 005A8E24 jnbe 0x005A8E30
        Push(c, 0x8u);  // 005A8E26 push 0x08
        Push(c, c.ebx);  // 005A8E28 push ebx
        c.ecx = c.edi;  // 005A8E29 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A8E30);  // 005A8E2B call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A8E30 mov eax, [edi]
    c.edx = R32(c.esi);  // 005A8E32 mov edx, [esi]
    c.eax = c.eax + 0x10u;  // 005A8E34 add eax, 0x10
    W32(c.eax, c.edx);  // 005A8E37 mov [eax], edx
    c.esi = R32(0x921E54u);  // 005A8E39 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A8E3F mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A8E45 add esi, 0xC94
    if (c.eax <= c.ebp) {  // 005A8E4D jnbe 0x005A8E59
        Push(c, 0x8u);  // 005A8E4F push 0x08
        Push(c, c.ebx);  // 005A8E51 push ebx
        c.ecx = c.esi;  // 005A8E52 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8E59);  // 005A8E54 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8E59 mov eax, [esi]
    c.eax = c.eax + 0x10u;  // 005A8E5B add eax, 0x10
    c.eax = R32(c.eax);  // 005A8E5E mov eax, [eax]
    Push(c, 0x807784u);  // 005A8E60 push 0x807784
    Push(c, c.eax);  // 005A8E65 push eax
    W32(c.esp + 0x4E4u, c.eax);  // 005A8E66 mov [esp+0x4E4], eax
    CallAt(c, 0x0011DB20, 0x005A8E72);  // 005A8E6D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A8E72 add esp, 0x04
    if (c.eax == 0) {  // 005A8E77 jnz 0x005A8E7E
        c.eax = 0x922E94u;  // 005A8E79 mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A8E7E push 0xCD4EFD7
    c.ecx = c.eax;  // 005A8E83 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A8E8A);  // 005A8E85 call 0x00458DA0
    c.ecx = c.eax;  // 005A8E8A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A8E91);  // 005A8E8C call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A8E91 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005A8E97 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005A8E9D add esi, 0xAE0
    if (int32_t(c.eax) == 0) {  // 005A8EA5 jnbe 0x005A8EB1
        Push(c, c.ebp);  // 005A8EA7 push ebp
        Push(c, 0x1u);  // 005A8EA8 push 0x01
        c.ecx = c.esi;  // 005A8EAA mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8EB1);  // 005A8EAC call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A8EB1 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A8EB7 mov eax, [edi+0xC9C]
    c.esi = R32(c.esi);  // 005A8EBD mov esi, [esi]
    c.edi = c.edi + 0xC94u;  // 005A8EBF add edi, 0xC94
    if (c.eax <= c.ebx) {  // 005A8EC7 jnbe 0x005A8ED4
        Push(c, 0x9u);  // 005A8EC9 push 0x09
        Push(c, 0x6u);  // 005A8ECB push 0x06
        c.ecx = c.edi;  // 005A8ECD mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A8ED4);  // 005A8ECF call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A8ED4 mov eax, [edi]
    c.ecx = R32(c.esi);  // 005A8ED6 mov ecx, [esi]
    c.eax = c.eax + 0x14u;  // 005A8ED8 add eax, 0x14
    W32(c.eax, c.ecx);  // 005A8EDB mov [eax], ecx
    c.esi = R32(0x921E54u);  // 005A8EDD mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A8EE3 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A8EE9 add esi, 0xC94
    if (c.eax <= c.ebx) {  // 005A8EF1 jnbe 0x005A8EFE
        Push(c, 0x9u);  // 005A8EF3 push 0x09
        Push(c, 0x6u);  // 005A8EF5 push 0x06
        c.ecx = c.esi;  // 005A8EF7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8EFE);  // 005A8EF9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8EFE mov eax, [esi]
    c.eax = c.eax + 0x14u;  // 005A8F00 add eax, 0x14
    c.eax = R32(c.eax);  // 005A8F03 mov eax, [eax]
    Push(c, 0x807770u);  // 005A8F05 push 0x807770
    Push(c, c.eax);  // 005A8F0A push eax
    W32(c.esp + 0x4ECu, c.eax);  // 005A8F0B mov [esp+0x4EC], eax
    CallAt(c, 0x0011DB20, 0x005A8F17);  // 005A8F12 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A8F17 add esp, 0x04
    if (c.eax == 0) {  // 005A8F1C jnz 0x005A8F23
        c.eax = 0x922E94u;  // 005A8F1E mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A8F23 push 0xCD4EFD7
    c.ecx = c.eax;  // 005A8F28 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A8F2F);  // 005A8F2A call 0x00458DA0
    c.ecx = c.eax;  // 005A8F2F mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A8F36);  // 005A8F31 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A8F36 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005A8F3C mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005A8F42 add esi, 0xAE0
    if (c.eax <= 0x3u) {  // 005A8F4B jnbe 0x005A8F57
        Push(c, 0x7u);  // 005A8F4D push 0x07
        Push(c, c.ebp);  // 005A8F4F push ebp
        c.ecx = c.esi;  // 005A8F50 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8F57);  // 005A8F52 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A8F57 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005A8F5D mov esi, [esi]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A8F5F mov eax, [edi+0xC9C]
    c.edi = c.edi + 0xC94u;  // 005A8F65 add edi, 0xC94
    c.esi = c.esi + 0xCu;  // 005A8F6B add esi, 0x0C
    if (c.eax <= 0x6u) {  // 005A8F71 jnbe 0x005A8F7E
        Push(c, 0xAu);  // 005A8F73 push 0x0A
        Push(c, 0x7u);  // 005A8F75 push 0x07
        c.ecx = c.edi;  // 005A8F77 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A8F7E);  // 005A8F79 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A8F7E mov eax, [edi]
    c.edx = R32(c.esi);  // 005A8F80 mov edx, [esi]
    c.eax = c.eax + 0x18u;  // 005A8F82 add eax, 0x18
    W32(c.eax, c.edx);  // 005A8F85 mov [eax], edx
    c.esi = R32(0x921E54u);  // 005A8F87 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A8F8D mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A8F93 add esi, 0xC94
    if (c.eax <= 0x6u) {  // 005A8F9C jnbe 0x005A8FA9
        Push(c, 0xAu);  // 005A8F9E push 0x0A
        Push(c, 0x7u);  // 005A8FA0 push 0x07
        c.ecx = c.esi;  // 005A8FA2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8FA9);  // 005A8FA4 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8FA9 mov eax, [esi]
    c.eax = c.eax + 0x18u;  // 005A8FAB add eax, 0x18
    c.eax = R32(c.eax);  // 005A8FAE mov eax, [eax]
    Push(c, 0x807758u);  // 005A8FB0 push 0x807758
    Push(c, c.eax);  // 005A8FB5 push eax
    W32(c.esp + 0x4D8u, c.eax);  // 005A8FB6 mov [esp+0x4D8], eax
    CallAt(c, 0x0011DB20, 0x005A8FC2);  // 005A8FBD call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A8FC2 add esp, 0x04
    if (c.eax == 0) {  // 005A8FC7 jnz 0x005A8FCE
        c.eax = 0x922E94u;  // 005A8FC9 mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A8FCE push 0xCD4EFD7
    c.ecx = c.eax;  // 005A8FD3 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A8FDA);  // 005A8FD5 call 0x00458DA0
    c.ecx = c.eax;  // 005A8FDA mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A8FE1);  // 005A8FDC call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A8FE1 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005A8FE7 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005A8FED add esi, 0xAE0
    if (c.eax <= c.ebp) {  // 005A8FF5 jnbe 0x005A9001
        Push(c, 0x8u);  // 005A8FF7 push 0x08
        Push(c, c.ebx);  // 005A8FF9 push ebx
        c.ecx = c.esi;  // 005A8FFA mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A9001);  // 005A8FFC call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A9001 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005A9007 mov esi, [esi]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A9009 mov eax, [edi+0xC9C]
    c.edi = c.edi + 0xC94u;  // 005A900F add edi, 0xC94
    c.ebx = 0x7u;  // 005A9015 mov ebx, 0x07
    c.esi = c.esi + 0x10u;  // 005A901A add esi, 0x10
    if (c.eax <= c.ebx) {  // 005A901F jnbe 0x005A902C
        Push(c, 0xBu);  // 005A9021 push 0x0B
        Push(c, 0x8u);  // 005A9023 push 0x08
        c.ecx = c.edi;  // 005A9025 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A902C);  // 005A9027 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A902C mov eax, [edi]
    c.ecx = R32(c.esi);  // 005A902E mov ecx, [esi]
    c.eax = c.eax + 0x1Cu;  // 005A9030 add eax, 0x1C
    W32(c.eax, c.ecx);  // 005A9033 mov [eax], ecx
    c.esi = R32(0x921E54u);  // 005A9035 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A903B mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A9041 add esi, 0xC94
    if (c.eax <= c.ebx) {  // 005A9049 jnbe 0x005A9056
        Push(c, 0xBu);  // 005A904B push 0x0B
        Push(c, 0x8u);  // 005A904D push 0x08
        c.ecx = c.esi;  // 005A904F mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A9056);  // 005A9051 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A9056 mov eax, [esi]
    c.eax = c.eax + 0x1Cu;  // 005A9058 add eax, 0x1C
    c.eax = R32(c.eax);  // 005A905B mov eax, [eax]
    Push(c, 0x807740u);  // 005A905D push 0x807740
    Push(c, c.eax);  // 005A9062 push eax
    W32(c.esp + 0x4F4u, c.eax);  // 005A9063 mov [esp+0x4F4], eax
    CallAt(c, 0x0011DB20, 0x005A906F);  // 005A906A call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A906F add esp, 0x04
    if (c.eax == 0) {  // 005A9074 jnz 0x005A907B
        c.eax = 0x922E94u;  // 005A9076 mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A907B push 0xCD4EFD7
    c.ecx = c.eax;  // 005A9080 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A9087);  // 005A9082 call 0x00458DA0
    c.ecx = c.eax;  // 005A9087 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A908E);  // 005A9089 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A908E mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A9094 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A909A add esi, 0xCFC
    if (c.eax <= 0x3u) {  // 005A90A3 jnbe 0x005A90AE
        Push(c, c.ebx);  // 005A90A5 push ebx
        Push(c, c.ebp);  // 005A90A6 push ebp
        c.ecx = c.esi;  // 005A90A7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A90AE);  // 005A90A9 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A90AE mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005A90B4 mov esi, [esi]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A90B6 mov eax, [edi+0xC9C]
    c.edi = c.edi + 0xC94u;  // 005A90BC add edi, 0xC94
    c.ebx = 0x8u;  // 005A90C2 mov ebx, 0x08
    c.esi = c.esi + 0xCu;  // 005A90C7 add esi, 0x0C
    if (c.eax <= c.ebx) {  // 005A90CC jnbe 0x005A90D9
        Push(c, 0xCu);  // 005A90CE push 0x0C
        Push(c, 0x9u);  // 005A90D0 push 0x09
        c.ecx = c.edi;  // 005A90D2 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A90D9);  // 005A90D4 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A90D9 mov eax, [edi]
    c.edx = R32(c.esi);  // 005A90DB mov edx, [esi]
    c.eax = c.eax + 0x20u;  // 005A90DD add eax, 0x20
    W32(c.eax, c.edx);  // 005A90E0 mov [eax], edx
    c.esi = R32(0x921E54u);  // 005A90E2 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A90E8 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A90EE add esi, 0xC94
    if (c.eax <= c.ebx) {  // 005A90F6 jnbe 0x005A9103
        Push(c, 0xCu);  // 005A90F8 push 0x0C
        Push(c, 0x9u);  // 005A90FA push 0x09
        c.ecx = c.esi;  // 005A90FC mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A9103);  // 005A90FE call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A9103 mov eax, [esi]
    c.eax = c.eax + 0x20u;  // 005A9105 add eax, 0x20
    c.eax = R32(c.eax);  // 005A9108 mov eax, [eax]
    Push(c, 0x807734u);  // 005A910A push 0x807734
    Push(c, c.eax);  // 005A910F push eax
    W32(c.esp + 0x4A4u, c.eax);  // 005A9110 mov [esp+0x4A4], eax
    CallAt(c, 0x0011DB20, 0x005A911C);  // 005A9117 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A911C add esp, 0x04
    if (c.eax == 0) {  // 005A9121 jnz 0x005A9128
        c.eax = 0x922E94u;  // 005A9123 mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A9128 push 0xCD4EFD7
    c.ecx = c.eax;  // 005A912D mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A9134);  // 005A912F call 0x00458DA0
    c.ecx = c.eax;  // 005A9134 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A913B);  // 005A9136 call 0x0011DD20
    c.eax = R32(0x921E54u);  // 005A913B mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 005A9140 mov ecx, [eax+0xA20]
    Push(c, c.ecx);  // 005A9146 push ecx
    c.edx = c.esp + 0x548u;  // 005A9147 lea edx, [esp+0x548]
    Push(c, c.edx);  // 005A914E push edx
    CallAt(c, R32(0x922B20u), 0x005A9155);  // 005A914F call [0x00922B20]
    c.ecx = R32(0x921E54u);  // 005A9155 mov ecx, [0x00921E54]
    c.esi = R32(c.eax);  // 005A915B mov esi, [eax]
    c.edi = R32(c.eax + 0x4u);  // 005A915D mov edi, [eax+0x04]
    c.ebx = R32(c.eax + 0x8u);  // 005A9160 mov ebx, [eax+0x08]
    c.esp = c.esp + 0x4u;  // 005A9163 add esp, 0x04
    W32(c.esp + 0x14u, c.esp);  // 005A9166 mov [esp+0x14], esp
    c.edx = R32(c.ecx + 0xA20u);  // 005A916A mov edx, [ecx+0xA20]
    c.eax = c.esp;  // 005A9170 mov eax, esp
    W32(c.eax, c.edx);  // 005A9172 mov [eax], edx
    CallAt(c, 0x0056B5D0, 0x005A9179);  // 005A9174 call 0x0056B5D0
    W32(c.eax, c.esi);  // 005A9179 mov [eax], esi
    W32(c.eax + 0x4u, c.edi);  // 005A917B mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.ebx);  // 005A917E mov [eax+0x08], ebx
    c.eax = R32(0x921E54u);  // 005A9181 mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005A9186 add esp, 0x04
    if (c.eax != 0) {  // 005A918B jz 0x005A9192
        c.eax = c.eax + 0x4u;  // 005A918D add eax, 0x04
        goto loc_005A9194;  // 005A9190 jmp 0x005A9194
    }
    c.eax = 0u;  // 005A9192 xor eax, eax
loc_005A9194:
    c.eax = R32(c.eax);  // 005A9194 mov eax, [eax]
    Push(c, 0x27469FBCu);  // 005A9196 push 0x27469FBC
    Push(c, c.eax);  // 005A919B push eax
    CallAt(c, R32(0x9221A4u), 0x005A91A2);  // 005A919C call [0x009221A4]
    Push(c, 0x1u);  // 005A91A2 push 0x01
    Push(c, 0x3F000000u);  // 005A91A4 push 0x3F000000
    CallAt(c, R32(0x92235Cu), 0x005A91AF);  // 005A91A9 call [0x0092235C]
    Push(c, 0x2u);  // 005A91AF push 0x02
    CallAt(c, R32(0x922360u), 0x005A91B7);  // 005A91B1 call [0x00922360]
    Push(c, 0x49127C00u);  // 005A91B7 push 0x49127C00
    Push(c, 0x49100B00u);  // 005A91BC push 0x49100B00
    CallAt(c, R32(0x922A08u), 0x005A91C7);  // 005A91C1 call [0x00922A08]
    Push(c, 0x3F800000u);  // 005A91C7 push 0x3F800000
    Push(c, 0x0u);  // 005A91CC push 0x00
    Push(c, 0x0u);  // 005A91CE push 0x00
    CallAt(c, R32(0x922A10u), 0x005A91D6);  // 005A91D0 call [0x00922A10]
    Push(c, 0x80772Cu);  // 005A91D6 push 0x80772C
    Push(c, 0x83C34Cu);  // 005A91DB push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x005A91E6);  // 005A91E0 call [0x009222E4]
    Push(c, 0x807728u);  // 005A91E6 push 0x807728
    Push(c, 0x83B60Cu);  // 005A91EB push 0x83B60C
    CallAt(c, R32(0x9222E4u), 0x005A91F6);  // 005A91F0 call [0x009222E4]
    Push(c, 0x40u);  // 005A91F6 push 0x40
    Push(c, 0x8392B8u);  // 005A91F8 push 0x8392B8
    CallAt(c, R32(0x9222E8u), 0x005A9203);  // 005A91FD call [0x009222E8]
    c.esp = c.esp + 0x40u;  // 005A9203 add esp, 0x40
    Push(c, 0x807718u);  // 005A9206 push 0x807718
    c.ecx = c.esp + 0x14Cu;  // 005A920B lea ecx, [esp+0x14C]
    CallAt(c, 0x0011EB50, 0x005A9217);  // 005A9212 call 0x0011EB50
    Push(c, 0x0u);  // 005A9217 push 0x00
    Push(c, 0x0u);  // 005A9219 push 0x00
    Push(c, 0x0u);  // 005A921B push 0x00
    c.eax = c.esp + 0x154u;  // 005A921D lea eax, [esp+0x154]
    Push(c, 0xD786B4Cu);  // 005A9224 push 0xD786B4C
    Push(c, c.eax);  // 005A9229 push eax
    W32(c.esp + 0x56Cu, 0x7Fu);  // 005A922A mov dword ptr [esp+0x56C], 0x7F
    CallAt(c, R32(0x9221C4u), 0x005A923B);  // 005A9235 call [0x009221C4]
    c.ecx = R32(0x921E54u);  // 005A923B mov ecx, [0x00921E54]
    W32(c.ecx + 0xA18u, c.eax);  // 005A9241 mov [ecx+0xA18], eax
    c.esp = c.esp + 0x14u;  // 005A9247 add esp, 0x14
    c.ecx = c.esp + 0x148u;  // 005A924A lea ecx, [esp+0x148]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A9251 mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A9261);  // 005A925C call 0x0011D640
    c.eax = R32(0x921E54u);  // 005A9261 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 005A9266 mov ecx, [eax+0xA20]
    c.edx = R32(c.eax + 0xA18u);  // 005A926C mov edx, [eax+0xA18]
    Push(c, c.ecx);  // 005A9272 push ecx
    Push(c, c.edx);  // 005A9273 push edx
    CallAt(c, R32(0x9224FCu), 0x005A927A);  // 005A9274 call [0x009224FC]
    c.ecx = R32(c.esp + 0x558u);  // 005A927A mov ecx, [esp+0x558]
    c.esp = c.esp + 0x8u;  // 005A9281 add esp, 0x08
    c.edi = Pop(c);  // 005A9284 pop edi
    c.esi = Pop(c);  // 005A9285 pop esi
    c.ebp = Pop(c);  // 005A9286 pop ebp
    W32(c.fs_base, c.ecx);  // 005A9287 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005A928E pop ebx
    c.esp = c.esp + 0x54Cu;  // 005A928F add esp, 0x54C
    return Ret(c);  // 005A9295 ret
}

// BroLvl_liberator_WaitLoop_5ABEC0 (005ABEC0): the texts _hi_, _lo_, direction_, targetname, enemy, ^1ERROR -- MAXIMUM NUMBER OF FIGHTERS SPAWNED; calls ScriptString_FromRep, DynArray_Resize4_PROLOGUE, ScriptString_SetText, ScrString_AppendInt, ScriptString_Concat, ScrString_CopyAppendInt, ScriptString_Assign, ScriptString_Release, ScriptString_FromText, DynArray_ReserveIntNeg1_PROLOGUE, ScriptString_Copy, BroLvl_liberator_DirectionNodeArrays, BroLvl_liberator_SpawnConvoyPlanes, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_StartThread_ent_str_f_f_LIBEATOR, Scr_Wait, DynArray_Resize, BroLvl_liberator_PlayDialogArray; the script interface's 0x92222C, 0x922230, 0x9221D0, 0x922928, 0x92216C, 0x9221A4, 0x92214C; a loop; an SEH frame
void BroLvl_liberator_WaitLoop_5ABEC0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 005ABEC0 push 0xFFFFFFFF
    Push(c, 0x34DC0Cu);  // 005ABEC2 push 0x34DC0C
    c.eax = R32(c.fs_base);  // 005ABEC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005ABECD push eax
    W32(c.fs_base, c.esp);  // 005ABECE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x90u;  // 005ABED5 sub esp, 0x90
    c.eax = R32(0x922EC0u);  // 005ABEDB mov eax, [0x00922EC0]
    Push(c, c.ebx);  // 005ABEE0 push ebx
    Push(c, c.ebp);  // 005ABEE1 push ebp
    Push(c, c.esi);  // 005ABEE2 push esi
    Push(c, c.edi);  // 005ABEE3 push edi
    c.ebx = c.eax;  // 005ABEE4 mov ebx, eax
    c.ebp = 0u;  // 005ABEE6 xor ebp, ebp
    Push(c, c.ebp);  // 005ABEE8 push ebp
    c.ecx = c.esp + 0x14u;  // 005ABEE9 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.eax);  // 005ABEED mov [esp+0x24], eax
    W32(c.esp + 0x30u, c.eax);  // 005ABEF1 mov [esp+0x30], eax
    W32(c.esp + 0x1Cu, c.ebx);  // 005ABEF5 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.eax);  // 005ABEF9 mov [esp+0x20], eax
    W32(c.esp + 0x64u, c.eax);  // 005ABEFD mov [esp+0x64], eax
    CallAt(c, 0x0011D5D0, 0x005ABF06);  // 005ABF01 call 0x0011D5D0
    Push(c, c.ebp);  // 005ABF06 push ebp
    c.ecx = c.esp + 0x38u;  // 005ABF07 lea ecx, [esp+0x38]
    W32(c.esp + 0xACu, c.ebp);  // 005ABF0B mov [esp+0xAC], ebp
    CallAt(c, 0x0011D5D0, 0x005ABF17);  // 005ABF12 call 0x0011D5D0
    Push(c, c.ebp);  // 005ABF17 push ebp
    c.ecx = c.esp + 0x3Cu;  // 005ABF18 lea ecx, [esp+0x3C]
    W8(c.esp + 0xACu, uint8_t(0x1u));  // 005ABF1C mov byte ptr [esp+0xAC], 0x01
    CallAt(c, 0x0011D5D0, 0x005ABF29);  // 005ABF24 call 0x0011D5D0
    c.eax = c.eax | 0xFFFFFFFFu;  // 005ABF29 or eax, 0xFFFFFFFF
    W32(c.esp + 0x24u, c.eax);  // 005ABF2C mov [esp+0x24], eax
    W32(c.esp + 0x14u, c.eax);  // 005ABF30 mov [esp+0x14], eax
    c.eax = R32(0x921E54u);  // 005ABF34 mov eax, [0x00921E54]
    W32(c.eax + 0x9C8u, 0x1u);  // 005ABF39 mov dword ptr [eax+0x9C8], 0x01
    c.esi = R32(0x921E54u);  // 005ABF43 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x9C8u);  // 005ABF49 mov eax, [esi+0x9C8]
    c.ecx = 0u;  // 005ABF4F xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 005ABF53 setnle cl
    W8(c.esp + 0xA8u, uint8_t(0x2u));  // 005ABF56 mov byte ptr [esp+0xA8], 0x02
    if (c.ecx == c.ebp) goto loc_005ACD48;  // 005ABF60 jz 0x005ACD48
loc_005ABF66:
    c.ecx = 0u;  // 005ABF66 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x7u)) ? 1u : 0u);  // 005ABF6B setl cl
    c.eax = c.ecx;  // 005ABF6E mov eax, ecx
    if (c.eax == c.ebp) goto loc_005ACD48;  // 005ABF72 jz 0x005ACD48
    c.eax = R32(c.esi + 0x98Cu);  // 005ABF78 mov eax, [esi+0x98C]
    c.ecx = 0u;  // 005ABF7E xor ecx, ecx
    c.edx = 0u;  // 005ABF80 xor edx, edx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x4u)) ? 1u : 0u);  // 005ABF85 setnle cl
    if (c.ecx == c.ebp) goto loc_005ABF9F;  // 005ABF8A jz 0x005ABF9F
    c.ecx = 0u;  // 005ABF8C xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0xAu)) ? 1u : 0u);  // 005ABF91 setl cl
    if (c.ecx == c.ebp) goto loc_005ABF9F;  // 005ABF96 jz 0x005ABF9F
    c.edx = 0x1u;  // 005ABF98 mov edx, 0x01
    goto loc_005ABFF0;  // 005ABF9D jmp 0x005ABFF0
loc_005ABF9F:
    c.ecx = 0u;  // 005ABF9F xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x9u)) ? 1u : 0u);  // 005ABFA4 setnle cl
    if (c.ecx == c.ebp) goto loc_005ABFBE;  // 005ABFA9 jz 0x005ABFBE
    c.ecx = 0u;  // 005ABFAB xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0xFu)) ? 1u : 0u);  // 005ABFB0 setl cl
    if (c.ecx == c.ebp) goto loc_005ABFBE;  // 005ABFB5 jz 0x005ABFBE
    c.edx = 0x2u;  // 005ABFB7 mov edx, 0x02
    goto loc_005ABFF0;  // 005ABFBC jmp 0x005ABFF0
loc_005ABFBE:
    c.ecx = 0u;  // 005ABFBE xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0xEu)) ? 1u : 0u);  // 005ABFC3 setnle cl
    if (c.ecx == c.ebp) goto loc_005ABFDD;  // 005ABFC8 jz 0x005ABFDD
    c.ecx = 0u;  // 005ABFCA xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x14u)) ? 1u : 0u);  // 005ABFCF setl cl
    if (c.ecx == c.ebp) goto loc_005ABFDD;  // 005ABFD4 jz 0x005ABFDD
    c.edx = 0x3u;  // 005ABFD6 mov edx, 0x03
    goto loc_005ABFF0;  // 005ABFDB jmp 0x005ABFF0
loc_005ABFDD:
    c.ecx = 0u;  // 005ABFDD xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x13u)) ? 1u : 0u);  // 005ABFE2 setnle cl
    c.eax = c.ecx;  // 005ABFE5 mov eax, ecx
    if (c.eax == c.ebp) goto loc_005ABFF0;  // 005ABFE9 jz 0x005ABFF0
    c.edx = 0x4u;  // 005ABFEB mov edx, 0x04
loc_005ABFF0:
    switch (R32(c.edx * 4 + 0x5ACE24u)) {  // 005ABFF0 jmp [edx*4+0x5ACE24]
    case 0x5ABFF7u: goto loc_005ABFF7;
    case 0x5AC024u: goto loc_005AC024;
    case 0x5AC058u: goto loc_005AC058;
    case 0x5AC08Fu: goto loc_005AC08F;
    case 0x5AC0B7u: goto loc_005AC0B7;
    case 0x5ACDD2u: goto loc_005ACDD2;
    case 0x5AC100u: goto loc_005AC100;
    case 0x5AC10Bu: goto loc_005AC10B;
    case 0x5AC12Au: goto loc_005AC12A;
    case 0x5AC146u: goto loc_005AC146;
    case 0x5AC15Eu: goto loc_005AC15E;
    case 0x5AC18Au: goto loc_005AC18A;
    case 0x5AC264u: goto loc_005AC264;
    case 0x5AC26Cu: goto loc_005AC26C;
    case 0x5AC277u: goto loc_005AC277;
    case 0x5AC282u: goto loc_005AC282;
    case 0x5AC2F3u: goto loc_005AC2F3;
    case 0x5AC345u: goto loc_005AC345;
    case 0x5AC367u: goto loc_005AC367;
    case 0x5AC329u: goto loc_005AC329;
    case 0x5AC36Bu: goto loc_005AC36B;
    default: return Jump(c, R32(c.edx * 4 + 0x5ACE24u));
    }
loc_005ABFF7:
    Push(c, 0x5u);  // 005ABFF7 push 0x05
    CallAt(c, R32(0x92222Cu), 0x005ABFFF);  // 005ABFF9 call [0x0092222C]
    c.edx = R32(0x921E54u);  // 005ABFFF mov edx, [0x00921E54]
    LoadSS(c, 0, R32(0x83ECA0u));  // 005AC005 movss xmm0, dword ptr [0x0083ECA0]
    c.esp = c.esp + 0x4u;  // 005AC00D add esp, 0x04
    c.eax = c.eax + 0x2u;  // 005AC010 add eax, 0x02
    W32(c.esp + 0x20u, c.eax);  // 005AC013 mov [esp+0x20], eax
    W32(c.edx + 0xBB0u, c.xmm[0].u[0]);  // 005AC017 movss [edx+0xBB0], xmm0
    goto loc_005AC0DC;  // 005AC01F jmp 0x005AC0DC
loc_005AC024:
    Push(c, 0x4u);  // 005AC024 push 0x04
    CallAt(c, R32(0x92222Cu), 0x005AC02C);  // 005AC026 call [0x0092222C]
    LoadSS(c, 0, R32(0x83ECA0u));  // 005AC02C movss xmm0, dword ptr [0x0083ECA0]
    c.esp = c.esp + 0x4u;  // 005AC034 add esp, 0x04
    c.eax = c.eax + 0x2u;  // 005AC037 add eax, 0x02
    W32(c.esp + 0x20u, c.eax);  // 005AC03A mov [esp+0x20], eax
    c.eax = R32(0x921E54u);  // 005AC03E mov eax, [0x00921E54]
    W32(c.esp + 0x2Cu, 0x2u);  // 005AC043 mov dword ptr [esp+0x2C], 0x02
    W32(c.eax + 0xBB0u, c.xmm[0].u[0]);  // 005AC04B movss [eax+0xBB0], xmm0
    goto loc_005AC0E4;  // 005AC053 jmp 0x005AC0E4
loc_005AC058:
    Push(c, 0x3u);  // 005AC058 push 0x03
    CallAt(c, R32(0x92222Cu), 0x005AC060);  // 005AC05A call [0x0092222C]
    c.eax = c.eax + 0x2u;  // 005AC060 add eax, 0x02
    Push(c, 0x2u);  // 005AC063 push 0x02
    W32(c.esp + 0x28u, c.eax);  // 005AC065 mov [esp+0x28], eax
    CallAt(c, R32(0x92222Cu), 0x005AC06F);  // 005AC069 call [0x0092222C]
    c.ecx = R32(0x921E54u);  // 005AC06F mov ecx, [0x00921E54]
    LoadSS(c, 0, R32(0x7C6490u));  // 005AC075 movss xmm0, dword ptr [0x007C6490]
    c.esp = c.esp + 0x8u;  // 005AC07D add esp, 0x08
    c.eax = c.eax + 1u;  // 005AC080 inc eax
    W32(c.esp + 0x2Cu, c.eax);  // 005AC081 mov [esp+0x2C], eax
    W32(c.ecx + 0xBB0u, c.xmm[0].u[0]);  // 005AC085 movss [ecx+0xBB0], xmm0
    goto loc_005AC0E4;  // 005AC08D jmp 0x005AC0E4
loc_005AC08F:
    Push(c, 0x3u);  // 005AC08F push 0x03
    CallAt(c, R32(0x92222Cu), 0x005AC097);  // 005AC091 call [0x0092222C]
    c.edx = R32(0x921E54u);  // 005AC097 mov edx, [0x00921E54]
    LoadSS(c, 0, R32(0x83EC44u));  // 005AC09D movss xmm0, dword ptr [0x0083EC44]
    c.esp = c.esp + 0x4u;  // 005AC0A5 add esp, 0x04
    c.eax = c.eax + 1u;  // 005AC0A8 inc eax
    W32(c.esp + 0x20u, c.eax);  // 005AC0A9 mov [esp+0x20], eax
    W32(c.edx + 0xBB0u, c.xmm[0].u[0]);  // 005AC0AD movss [edx+0xBB0], xmm0
    goto loc_005AC0DC;  // 005AC0B5 jmp 0x005AC0DC
loc_005AC0B7:
    Push(c, 0x2u);  // 005AC0B7 push 0x02
    CallAt(c, R32(0x92222Cu), 0x005AC0BF);  // 005AC0B9 call [0x0092222C]
    LoadSS(c, 0, R32(0x83EB24u));  // 005AC0BF movss xmm0, dword ptr [0x0083EB24]
    c.esp = c.esp + 0x4u;  // 005AC0C7 add esp, 0x04
    c.eax = c.eax + 1u;  // 005AC0CA inc eax
    W32(c.esp + 0x20u, c.eax);  // 005AC0CB mov [esp+0x20], eax
    c.eax = R32(0x921E54u);  // 005AC0CF mov eax, [0x00921E54]
    W32(c.eax + 0xBB0u, c.xmm[0].u[0]);  // 005AC0D4 movss [eax+0xBB0], xmm0
loc_005AC0DC:
    W32(c.esp + 0x2Cu, 0x1u);  // 005AC0DC mov dword ptr [esp+0x2C], 0x01
loc_005AC0E4:
    c.ecx = R32(0x921E54u);  // 005AC0E4 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0x9C8u);  // 005AC0EA mov eax, [ecx+0x9C8]
    if (c.eax > 0x6u) goto loc_005AC1B8;  // 005AC0F3 jnbe 0x005AC1B8
    switch (R32(c.eax * 4 + 0x5ACE38u)) {  // 005AC0F9 jmp [eax*4+0x5ACE38]
    case 0x5ACDD2u: goto loc_005ACDD2;
    case 0x5AC100u: goto loc_005AC100;
    case 0x5AC10Bu: goto loc_005AC10B;
    case 0x5AC12Au: goto loc_005AC12A;
    case 0x5AC146u: goto loc_005AC146;
    case 0x5AC15Eu: goto loc_005AC15E;
    case 0x5AC18Au: goto loc_005AC18A;
    default: return Jump(c, R32(c.eax * 4 + 0x5ACE38u));
    }
loc_005AC100:
    W32(c.esp + 0x1Cu, c.ebp);  // 005AC100 mov [esp+0x1C], ebp
    c.ebx = 0u;  // 005AC104 xor ebx, ebx
    goto loc_005AC1B4;  // 005AC106 jmp 0x005AC1B4
loc_005AC10B:
    LoadSS(c, 0, R32(0x83EC24u));  // 005AC10B movss xmm0, dword ptr [0x0083EC24]
    W32(c.esp + 0x1Cu, 0x1u);  // 005AC113 mov dword ptr [esp+0x1C], 0x01
    c.ebx = 0u;  // 005AC11B xor ebx, ebx
    W32(c.ecx + 0xBB0u, c.xmm[0].u[0]);  // 005AC11D movss [ecx+0xBB0], xmm0
    goto loc_005AC1B4;  // 005AC125 jmp 0x005AC1B4
loc_005AC12A:
    LoadSS(c, 0, R32(0x83F064u));  // 005AC12A movss xmm0, dword ptr [0x0083F064]
    W32(c.esp + 0x1Cu, 0x2u);  // 005AC132 mov dword ptr [esp+0x1C], 0x02
    c.ebx = 0u;  // 005AC13A xor ebx, ebx
    W32(c.ecx + 0xBB0u, c.xmm[0].u[0]);  // 005AC13C movss [ecx+0xBB0], xmm0
    goto loc_005AC1B4;  // 005AC144 jmp 0x005AC1B4
loc_005AC146:
    LoadSS(c, 0, R32(0x83F034u));  // 005AC146 movss xmm0, dword ptr [0x0083F034]
    W32(c.esp + 0x1Cu, c.ebp);  // 005AC14E mov [esp+0x1C], ebp
    c.ebx = 0u;  // 005AC152 xor ebx, ebx
    W32(c.ecx + 0xBB0u, c.xmm[0].u[0]);  // 005AC154 movss [ecx+0xBB0], xmm0
    goto loc_005AC1B4;  // 005AC15C jmp 0x005AC1B4
loc_005AC15E:
    Push(c, 0x3u);  // 005AC15E push 0x03
    W32(c.esp + 0x20u, c.ebp);  // 005AC160 mov [esp+0x20], ebp
    CallAt(c, R32(0x92222Cu), 0x005AC16A);  // 005AC164 call [0x0092222C]
    c.ecx = R32(0x921E54u);  // 005AC16A mov ecx, [0x00921E54]
    LoadSS(c, 0, R32(0x7E4404u));  // 005AC170 movss xmm0, dword ptr [0x007E4404]
    c.ebx = c.eax;  // 005AC178 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 005AC17A add esp, 0x04
    c.ebx = c.ebx + 0x3u;  // 005AC17D add ebx, 0x03
    W32(c.ecx + 0xBB0u, c.xmm[0].u[0]);  // 005AC180 movss [ecx+0xBB0], xmm0
    goto loc_005AC1B4;  // 005AC188 jmp 0x005AC1B4
loc_005AC18A:
    Push(c, 0x2u);  // 005AC18A push 0x02
    W32(c.esp + 0x20u, c.ebp);  // 005AC18C mov [esp+0x20], ebp
    CallAt(c, R32(0x92222Cu), 0x005AC196);  // 005AC190 call [0x0092222C]
    c.edx = R32(0x921E54u);  // 005AC196 mov edx, [0x00921E54]
    LoadSS(c, 0, R32(0x83F08Cu));  // 005AC19C movss xmm0, dword ptr [0x0083F08C]
    c.ebx = c.eax;  // 005AC1A4 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 005AC1A6 add esp, 0x04
    c.ebx = c.ebx + 0x2u;  // 005AC1A9 add ebx, 0x02
    W32(c.edx + 0xBB0u, c.xmm[0].u[0]);  // 005AC1AC movss [edx+0xBB0], xmm0
loc_005AC1B4:
    W32(c.esp + 0x18u, c.ebx);  // 005AC1B4 mov [esp+0x18], ebx
loc_005AC1B8:
    c.eax = R32(0x921E54u);  // 005AC1B8 mov eax, [0x00921E54]
    W32(c.eax + 0x900u, c.ebx);  // 005AC1BD mov [eax+0x900], ebx
    W32(c.esp + 0x30u, c.ebp);  // 005AC1C3 mov [esp+0x30], ebp
    goto loc_005AC1D0;  // 005AC1C7 jmp 0x005AC1D0
loc_005AC1D0:
    c.edi = R32(0x921E54u);  // 005AC1D0 mov edi, [0x00921E54]
    c.esi = R32(c.edi + 0x9C8u);  // 005AC1D6 mov esi, [edi+0x9C8]
    c.eax = R32(c.edi + 0x918u);  // 005AC1DC mov eax, [edi+0x918]
    c.edi = c.edi + 0x910u;  // 005AC1E2 add edi, 0x910
    if (c.esi >= c.eax) {  // 005AC1EA jb 0x005AC1FB
        c.edx = c.esi + 0x4u;  // 005AC1EC lea edx, [esi+0x04]
        Push(c, c.edx);  // 005AC1EF push edx
        c.eax = c.esi + 0x1u;  // 005AC1F0 lea eax, [esi+0x01]
        Push(c, c.eax);  // 005AC1F3 push eax
        c.ecx = c.edi;  // 005AC1F4 mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x005AC1FB);  // 005AC1F6 call 0x0045CAD0
    }
    c.ecx = R32(c.edi);  // 005AC1FB mov ecx, [edi]
    c.eax = c.ecx + c.esi * 4;  // 005AC1FD lea eax, [ecx+esi*4]
    c.eax = R32(c.eax);  // 005AC200 mov eax, [eax]
    c.esi = R32(c.esp + 0x30u);  // 005AC202 mov esi, [esp+0x30]
    c.edx = 0u;  // 005AC206 xor edx, edx
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005AC20A setl dl
    c.eax = c.edx;  // 005AC20D mov eax, edx
    if (c.eax == c.ebp) goto loc_005ACB7E;  // 005AC211 jz 0x005ACB7E
    c.edx = R32(c.esp + 0x2Cu);  // 005AC217 mov edx, [esp+0x2C]
    c.eax = 0u;  // 005AC21B xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 005AC21F setnle al
    W32(c.esp + 0x3Cu, c.ebp);  // 005AC222 mov [esp+0x3C], ebp
    if (c.eax == c.ebp) goto loc_005ACB09;  // 005AC228 jz 0x005ACB09
    c.ecx = R32(c.esp + 0x20u);  // 005AC22E mov ecx, [esp+0x20]
    c.eax = 0u;  // 005AC232 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 005AC236 setnle al
    W32(c.esp + 0x78u, c.eax);  // 005AC239 mov [esp+0x78], eax
    c.ecx = c.ecx;  // 005AC23D lea ecx, [ecx]
loc_005AC240:
    c.esi = R32(c.esp + 0x24u);  // 005AC240 mov esi, [esp+0x24]
    if (c.esi != 0xFFFFFFFFu) goto loc_005AC28D;  // 005AC247 jnz 0x005AC28D
    Push(c, 0x4u);  // 005AC249 push 0x04
    CallAt(c, R32(0x92222Cu), 0x005AC251);  // 005AC24B call [0x0092222C]
    c.edi = 0x3u;  // 005AC251 mov edi, 0x03
    c.esp = c.esp + 0x4u;  // 005AC256 add esp, 0x04
    if (c.eax > c.edi) goto loc_005AC292;  // 005AC25B jnbe 0x005AC292
    switch (R32(c.eax * 4 + 0x5ACE54u)) {  // 005AC25D jmp [eax*4+0x5ACE54]
    case 0x5AC264u: goto loc_005AC264;
    case 0x5AC26Cu: goto loc_005AC26C;
    case 0x5AC277u: goto loc_005AC277;
    case 0x5AC282u: goto loc_005AC282;
    case 0x5AC2F3u: goto loc_005AC2F3;
    case 0x5AC345u: goto loc_005AC345;
    case 0x5AC367u: goto loc_005AC367;
    case 0x5AC329u: goto loc_005AC329;
    case 0x5AC36Bu: goto loc_005AC36B;
    default: return Jump(c, R32(c.eax * 4 + 0x5ACE54u));
    }
loc_005AC264:
    c.esi = c.edi;  // 005AC264 mov esi, edi
    W32(c.esp + 0x24u, c.esi);  // 005AC266 mov [esp+0x24], esi
    goto loc_005AC292;  // 005AC26A jmp 0x005AC292
loc_005AC26C:
    c.esi = 0x6u;  // 005AC26C mov esi, 0x06
    W32(c.esp + 0x24u, c.esi);  // 005AC271 mov [esp+0x24], esi
    goto loc_005AC292;  // 005AC275 jmp 0x005AC292
loc_005AC277:
    c.esi = 0x9u;  // 005AC277 mov esi, 0x09
    W32(c.esp + 0x24u, c.esi);  // 005AC27C mov [esp+0x24], esi
    goto loc_005AC292;  // 005AC280 jmp 0x005AC292
loc_005AC282:
    c.esi = 0xCu;  // 005AC282 mov esi, 0x0C
    W32(c.esp + 0x24u, c.esi);  // 005AC287 mov [esp+0x24], esi
    goto loc_005AC292;  // 005AC28B jmp 0x005AC292
loc_005AC28D:
    c.edi = 0x3u;  // 005AC28D mov edi, 0x03
loc_005AC292:
    if (R32(c.esp + 0x14u) != 0xFFFFFFFFu) goto loc_005AC36B;  // 005AC297 jnz 0x005AC36B
    c.eax = R32(c.esp + 0x1Cu);  // 005AC29D mov eax, [esp+0x1C]
    if (c.eax == 0) {  // 005AC2A3 jnz 0x005AC2CF
        Push(c, 0x3F800000u);  // 005AC2A5 push 0x3F800000
        CallAt(c, R32(0x922230u), 0x005AC2B0);  // 005AC2AA call [0x00922230]
        x87_push(c, double(F(0x83EB24u)));  // 005AC2B0 fld [0x0083EB24]
        { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 005AC2B6 fxch st1
        c.esp = c.esp + 0x4u;  // 005AC2B8 add esp, 0x04
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005AC2BB fcomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005AC2BD fstp st0
        c.eax = 0x1u;  // 005AC2BF mov eax, 0x01
        if (!(da >= db)) {  // 005AC2C4 jnb 0x005AC2CB
            c.eax = 0x2u;  // 005AC2C6 mov eax, 0x02
        }
        W32(c.esp + 0x1Cu, c.eax);  // 005AC2CB mov [esp+0x1C], eax
    }
    c.eax = c.eax - 1u;  // 005AC2CF dec eax
    if (c.eax == 0) goto loc_005AC2FD;  // 005AC2D0 jz 0x005AC2FD
    c.eax = c.eax - 1u;  // 005AC2D2 dec eax
    if (c.eax != 0) goto loc_005AC36B;  // 005AC2D3 jnz 0x005AC36B
    c.eax = c.esi - 0x3u;  // 005AC2D9 lea eax, [esi-0x03]
    if (c.eax > 0x9u) goto loc_005AC36B;  // 005AC2DF jnbe 0x005AC36B
    c.ecx = uint32_t(R8(c.eax + 0x5ACE78u));  // 005AC2E5 movzx ecx, byte ptr [eax+0x5ACE78]
    switch (R32(c.ecx * 4 + 0x5ACE64u)) {  // 005AC2EC jmp [ecx*4+0x5ACE64]
    case 0x5AC2F3u: goto loc_005AC2F3;
    case 0x5AC345u: goto loc_005AC345;
    case 0x5AC367u: goto loc_005AC367;
    case 0x5AC329u: goto loc_005AC329;
    case 0x5AC36Bu: goto loc_005AC36B;
    default: return Jump(c, R32(c.ecx * 4 + 0x5ACE64u));
    }
loc_005AC2F3:
    W32(c.esp + 0x14u, 0x9u);  // 005AC2F3 mov dword ptr [esp+0x14], 0x09
    goto loc_005AC36B;  // 005AC2FB jmp 0x005AC36B
loc_005AC2FD:
    c.eax = c.esi - 0x3u;  // 005AC2FD lea eax, [esi-0x03]
    c.esi = 0x9u;  // 005AC300 mov esi, 0x09
    if (c.eax > c.esi) goto loc_005AC36B;  // 005AC307 jnbe 0x005AC36B
    c.edx = uint32_t(R8(c.eax + 0x5ACE94u));  // 005AC309 movzx edx, byte ptr [eax+0x5ACE94]
    switch (R32(c.edx * 4 + 0x5ACE84u)) {  // 005AC310 jmp [edx*4+0x5ACE84]
    case 0x5AC317u: goto loc_005AC317;
    case 0x5AC34Fu: goto loc_005AC34F;
    case 0x5AC333u: goto loc_005AC333;
    case 0x5AC36Bu: goto loc_005AC36B;
    default: return Jump(c, R32(c.edx * 4 + 0x5ACE84u));
    }
loc_005AC317:
    Push(c, 0x2u);  // 005AC317 push 0x02
    CallAt(c, R32(0x92222Cu), 0x005AC31F);  // 005AC319 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 005AC31F add esp, 0x04
    c.eax = c.eax + 1u;  // 005AC322 inc eax
    c.eax = c.eax - 1u;  // 005AC323 dec eax
    if (c.eax == 0) goto loc_005AC345;  // 005AC324 jz 0x005AC345
    c.eax = c.eax - 1u;  // 005AC326 dec eax
    if (c.eax != 0) goto loc_005AC36B;  // 005AC327 jnz 0x005AC36B
loc_005AC329:
    W32(c.esp + 0x14u, 0x6u);  // 005AC329 mov dword ptr [esp+0x14], 0x06
    goto loc_005AC36B;  // 005AC331 jmp 0x005AC36B
loc_005AC333:
    Push(c, 0x2u);  // 005AC333 push 0x02
    CallAt(c, R32(0x92222Cu), 0x005AC33B);  // 005AC335 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 005AC33B add esp, 0x04
    c.eax = c.eax + 1u;  // 005AC33E inc eax
    c.eax = c.eax - 1u;  // 005AC33F dec eax
    if (c.eax == 0) goto loc_005AC329;  // 005AC340 jz 0x005AC329
    c.eax = c.eax - 1u;  // 005AC342 dec eax
    if (c.eax != 0) goto loc_005AC36B;  // 005AC343 jnz 0x005AC36B
loc_005AC345:
    W32(c.esp + 0x14u, 0xCu);  // 005AC345 mov dword ptr [esp+0x14], 0x0C
    goto loc_005AC36B;  // 005AC34D jmp 0x005AC36B
loc_005AC34F:
    Push(c, 0x2u);  // 005AC34F push 0x02
    CallAt(c, R32(0x92222Cu), 0x005AC357);  // 005AC351 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 005AC357 add esp, 0x04
    c.eax = c.eax + 1u;  // 005AC35A inc eax
    c.eax = c.eax - 1u;  // 005AC35B dec eax
    if (c.eax == 0) goto loc_005AC367;  // 005AC35C jz 0x005AC367
    c.eax = c.eax - 1u;  // 005AC35E dec eax
    if (c.eax != 0) goto loc_005AC36B;  // 005AC35F jnz 0x005AC36B
    W32(c.esp + 0x14u, c.esi);  // 005AC361 mov [esp+0x14], esi
    goto loc_005AC36B;  // 005AC365 jmp 0x005AC36B
loc_005AC367:
    W32(c.esp + 0x14u, c.edi);  // 005AC367 mov [esp+0x14], edi
loc_005AC36B:
    c.eax = R32(c.esp + 0x78u);  // 005AC36B mov eax, [esp+0x78]
    ua = c.eax;
    W32(c.esp + 0x44u, 0x0u);  // 005AC371 mov dword ptr [esp+0x44], 0x00
    if (ua == 0) goto loc_005ACABD;  // 005AC379 jz 0x005ACABD
loc_005AC380:
    c.esi = R32(0x921E54u);  // 005AC380 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x870u);  // 005AC386 mov eax, [esi+0x870]
    c.ecx = R32(c.esi + 0xAB0u);  // 005AC38C mov ecx, [esi+0xAB0]
    c.edx = 0u;  // 005AC392 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.eax)) ? 1u : 0u);  // 005AC396 setnle dl
    c.eax = c.edx;  // 005AC399 mov eax, edx
    if (c.eax != 0) goto loc_005ACD72;  // 005AC39D jnz 0x005ACD72
    c.edi = c.ecx;  // 005AC3A3 mov edi, ecx
    c.edi = c.edi + 1u;  // 005AC3A5 inc edi
    W32(c.esi + 0xAB0u, c.edi);  // 005AC3A6 mov [esi+0xAB0], edi
    c.eax = R32(0x921E54u);  // 005AC3AC mov eax, [0x00921E54]
    W32(c.eax + 0x8DCu, R32(c.eax + 0x8DCu) + 1u);  // 005AC3B1 inc [eax+0x8DC]
    c.eax = R32(0x921E54u);  // 005AC3B7 mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xA28u)));  // 005AC3BC mov cl, byte ptr [eax+0xA28]
    if ((c.ecx & 0xFF) == 0) {  // 005AC3C4 jnz 0x005AC3D3
        c.ebp = R32(c.esp + 0x24u);  // 005AC3C6 mov ebp, [esp+0x24]
        W8(c.eax + 0xA28u, uint8_t(0x1u));  // 005AC3CA mov byte ptr [eax+0xA28], 0x01
        goto loc_005AC3DE;  // 005AC3D1 jmp 0x005AC3DE
    }
    c.ebp = R32(c.esp + 0x14u);  // 005AC3D3 mov ebp, [esp+0x14]
    W8(c.eax + 0xA28u, uint8_t(0x0u));  // 005AC3D7 mov byte ptr [eax+0xA28], 0x00
loc_005AC3DE:
    Push(c, 0x3F800000u);  // 005AC3DE push 0x3F800000
    W32(c.esp + 0x4Cu, c.ebp);  // 005AC3E3 mov [esp+0x4C], ebp
    CallAt(c, R32(0x922230u), 0x005AC3ED);  // 005AC3E7 call [0x00922230]
    x87_push(c, double(F(0x83EDC8u)));  // 005AC3ED fld [0x0083EDC8]
    c.esp = c.esp + 0x4u;  // 005AC3F3 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005AC3F6 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005AC3F8 fstp st0
    if (da > db) {  // 005AC3FA jbe 0x005AC403
        c.eax = 0x1u;  // 005AC3FC mov eax, 0x01
        goto loc_005AC405;  // 005AC401 jmp 0x005AC405
    }
    c.eax = 0u;  // 005AC403 xor eax, eax
loc_005AC405:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005AC405 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 005AC410 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.ecx = c.esp + 0x10u;  // 005AC414 lea ecx, [esp+0x10]
    if (EvenParity(ua & ub)) {  // 005AC418 jnp 0x005AC421
        Push(c, 0x80836Cu);  // 005AC41A push 0x80836C
        goto loc_005AC426;  // 005AC41F jmp 0x005AC426
    }
    Push(c, 0x808364u);  // 005AC421 push 0x808364
loc_005AC426:
    CallAt(c, 0x0011DD20, 0x005AC42B);  // 005AC426 call 0x0011DD20
    c.esi = R32(c.esp + 0x60u);  // 005AC42B mov esi, [esp+0x60]
    if (c.esi != 0) {  // 005AC431 jz 0x005AC438
        if (c.esi != 0x2u) goto loc_005AC44B;  // 005AC436 jnz 0x005AC44B
    }
    if (c.ebp != 0x3u) goto loc_005AC44B;  // 005AC43B jnz 0x005AC44B
    Push(c, 0x80836Cu);  // 005AC43D push 0x80836C
    c.ecx = c.esp + 0x14u;  // 005AC442 lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x005AC44B);  // 005AC446 call 0x0011DD20
loc_005AC44B:
    if (c.esi == 0x4u) {  // 005AC44E jnz 0x005AC457
        if (c.ebp != 0x3u) goto loc_005AC45C;  // 005AC453 jnz 0x005AC45C
        goto loc_005AC4C2;  // 005AC455 jmp 0x005AC4C2
    }
    if (c.esi != 0x3u) goto loc_005AC46F;  // 005AC45A jnz 0x005AC46F
loc_005AC45C:
    if (c.ebp != 0x6u) goto loc_005AC46F;  // 005AC45F jnz 0x005AC46F
    Push(c, 0x80836Cu);  // 005AC461 push 0x80836C
    c.ecx = c.esp + 0x14u;  // 005AC466 lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x005AC46F);  // 005AC46A call 0x0011DD20
loc_005AC46F:
    if (c.esi == 0x1u) {  // 005AC472 jnz 0x005AC47B
        if (c.ebp != 0x6u) goto loc_005AC47F;  // 005AC477 jnz 0x005AC47F
        goto loc_005AC4C2;  // 005AC479 jmp 0x005AC4C2
    }
    if (c.esi != 0) goto loc_005AC492;  // 005AC47D jnz 0x005AC492
loc_005AC47F:
    if (c.ebp != 0x9u) goto loc_005AC492;  // 005AC482 jnz 0x005AC492
    Push(c, 0x80836Cu);  // 005AC484 push 0x80836C
    c.ecx = c.esp + 0x14u;  // 005AC489 lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x005AC492);  // 005AC48D call 0x0011DD20
loc_005AC492:
    if (c.esi == 0x3u) {  // 005AC495 jnz 0x005AC49C
        ua = c.ebp; ub = 0x9u;  // 005AC497 cmp ebp, 0x09
        goto loc_005AC4C0;  // 005AC49A jmp 0x005AC4C0
    }
    if (c.esi != 0) {  // 005AC49E jz 0x005AC4A5
        if (c.esi != 0x1u) goto loc_005AC4B8;  // 005AC4A3 jnz 0x005AC4B8
    }
    if (c.ebp != 0xCu) goto loc_005AC4B8;  // 005AC4A8 jnz 0x005AC4B8
    Push(c, 0x80836Cu);  // 005AC4AA push 0x80836C
    c.ecx = c.esp + 0x14u;  // 005AC4AF lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x005AC4B8);  // 005AC4B3 call 0x0011DD20
loc_005AC4B8:
    if (c.esi != 0x2u) goto loc_005AC4D0;  // 005AC4BB jnz 0x005AC4D0
    ua = c.ebp; ub = 0xCu;  // 005AC4BD cmp ebp, 0x0C
loc_005AC4C0:
    if (ua != ub) goto loc_005AC4D0;  // 005AC4C0 jnz 0x005AC4D0
loc_005AC4C2:
    c.ecx = c.esp + 0x10u;  // 005AC4C2 lea ecx, [esp+0x10]
    Push(c, 0x808364u);  // 005AC4C6 push 0x808364
    CallAt(c, 0x0011DD20, 0x005AC4D0);  // 005AC4CB call 0x0011DD20
loc_005AC4D0:
    Push(c, 0xAu);  // 005AC4D0 push 0x0A
    CallAt(c, R32(0x92222Cu), 0x005AC4D8);  // 005AC4D2 call [0x0092222C]
    c.ebx = c.eax;  // 005AC4D8 mov ebx, eax
    Push(c, c.ebp);  // 005AC4DA push ebp
    c.eax = c.esp + 0x90u;  // 005AC4DB lea eax, [esp+0x90]
    Push(c, 0x8055C4u);  // 005AC4E2 push 0x8055C4
    Push(c, c.eax);  // 005AC4E7 push eax
    c.ebx = c.ebx + 1u;  // 005AC4E8 inc ebx
    CallAt(c, 0x0011A7D0, 0x005AC4EE);  // 005AC4E9 call 0x0011A7D0
    c.ecx = c.esp + 0x20u;  // 005AC4EE lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005AC4F2 push ecx
    Push(c, c.eax);  // 005AC4F3 push eax
    c.edx = c.esp + 0xACu;  // 005AC4F4 lea edx, [esp+0xAC]
    Push(c, c.edx);  // 005AC4FB push edx
    W8(c.esp + 0xC4u, uint8_t(0x4u));  // 005AC4FC mov byte ptr [esp+0xC4], 0x04
    CallAt(c, 0x0011E340, 0x005AC509);  // 005AC504 call 0x0011E340
    Push(c, c.ebx);  // 005AC509 push ebx
    Push(c, c.eax);  // 005AC50A push eax
    c.eax = c.esp + 0xA8u;  // 005AC50B lea eax, [esp+0xA8]
    Push(c, c.eax);  // 005AC512 push eax
    W8(c.esp + 0xD0u, uint8_t(0x5u));  // 005AC513 mov byte ptr [esp+0xD0], 0x05
    CallAt(c, 0x0011B1C0, 0x005AC520);  // 005AC51B call 0x0011B1C0
    c.esp = c.esp + 0x28u;  // 005AC520 add esp, 0x28
    Push(c, c.eax);  // 005AC523 push eax
    c.ecx = c.esp + 0x38u;  // 005AC524 lea ecx, [esp+0x38]
    W8(c.esp + 0xACu, uint8_t(0x6u));  // 005AC528 mov byte ptr [esp+0xAC], 0x06
    CallAt(c, 0x0011D600, 0x005AC535);  // 005AC530 call 0x0011D600
    c.ecx = c.esp + 0x84u;  // 005AC535 lea ecx, [esp+0x84]
    W8(c.esp + 0xA8u, uint8_t(0x5u));  // 005AC53C mov byte ptr [esp+0xA8], 0x05
    CallAt(c, 0x0011D640, 0x005AC549);  // 005AC544 call 0x0011D640
    c.ecx = c.esp + 0x94u;  // 005AC549 lea ecx, [esp+0x94]
    W8(c.esp + 0xA8u, uint8_t(0x4u));  // 005AC550 mov byte ptr [esp+0xA8], 0x04
    CallAt(c, 0x0011D640, 0x005AC55D);  // 005AC558 call 0x0011D640
    c.ecx = c.esp + 0x88u;  // 005AC55D lea ecx, [esp+0x88]
    W8(c.esp + 0xA8u, uint8_t(0x2u));  // 005AC564 mov byte ptr [esp+0xA8], 0x02
    CallAt(c, 0x0011D640, 0x005AC571);  // 005AC56C call 0x0011D640
    Push(c, 0x82DDA8u);  // 005AC571 push 0x82DDA8
    c.ecx = c.esp + 0x68u;  // 005AC576 lea ecx, [esp+0x68]
    CallAt(c, 0x0011EB50, 0x005AC57F);  // 005AC57A call 0x0011EB50
    Push(c, 0x0u);  // 005AC57F push 0x00
    Push(c, 0x0u);  // 005AC581 push 0x00
    c.ecx = c.esp + 0x6Cu;  // 005AC583 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 005AC587 push ecx
    c.edx = c.esp + 0x40u;  // 005AC588 lea edx, [esp+0x40]
    Push(c, c.edx);  // 005AC58C push edx
    W8(c.esp + 0xB8u, uint8_t(0x7u));  // 005AC58D mov byte ptr [esp+0xB8], 0x07
    CallAt(c, R32(0x9221D0u), 0x005AC59B);  // 005AC595 call [0x009221D0]
    c.esi = c.eax;  // 005AC59B mov esi, eax
    c.esp = c.esp + 0x10u;  // 005AC59D add esp, 0x10
    c.ecx = c.esp + 0x64u;  // 005AC5A0 lea ecx, [esp+0x64]
    W32(c.esp + 0x5Cu, c.esi);  // 005AC5A4 mov [esp+0x5C], esi
    W8(c.esp + 0xA8u, uint8_t(0x2u));  // 005AC5A8 mov byte ptr [esp+0xA8], 0x02
    CallAt(c, 0x0011D640, 0x005AC5B5);  // 005AC5B0 call 0x0011D640
    c.eax = R32(0x921E54u);  // 005AC5B5 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xC88u);  // 005AC5BA mov ecx, [eax+0xC88]
    if (c.ecx == 0) goto loc_005AC638;  // 005AC5C2 jz 0x005AC638
    c.ecx = R32(c.eax + 0xC8Cu);  // 005AC5C4 mov ecx, [eax+0xC8C]
    if (c.ecx == 0) goto loc_005AC638;  // 005AC5CC jz 0x005AC638
    c.ecx = R32(c.eax + 0xC8Cu);  // 005AC5CE mov ecx, [eax+0xC8C]
    ua = c.ecx;
    c.edi = c.eax + 0xC84u;  // 005AC5D6 lea edi, [eax+0xC84]
    if (int32_t(ua) == 0) {  // 005AC5DC jnbe 0x005AC5EE
        Push(c, 0x4u);  // 005AC5DE push 0x04
        Push(c, 0x1u);  // 005AC5E0 push 0x01
        c.ecx = c.edi;  // 005AC5E2 mov ecx, edi
        CallAt(c, 0x0045C4A0, 0x005AC5E9);  // 005AC5E4 call 0x0045C4A0
        c.eax = R32(0x921E54u);  // 005AC5E9 mov eax, [0x00921E54]
    }
    c.edi = R32(c.edi);  // 005AC5EE mov edi, [edi]
    if (R32(c.edi) == 0xFFFFFFFFu) goto loc_005AC638;  // 005AC5F3 jz 0x005AC638
    if (c.eax != 0) {  // 005AC5F7 jz 0x005AC5FE
        c.edi = c.eax + 0x4u;  // 005AC5F9 lea edi, [eax+0x04]
        goto loc_005AC600;  // 005AC5FC jmp 0x005AC600
    }
    c.edi = 0u;  // 005AC5FE xor edi, edi
loc_005AC600:
    Push(c, c.ecx);  // 005AC600 push ecx
    c.eax = c.esp + 0x14u;  // 005AC601 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 005AC605 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005AC607 mov [esp+0x2C], esp
    Push(c, c.eax);  // 005AC60B push eax
    CallAt(c, 0x0011D5E0, 0x005AC611);  // 005AC60C call 0x0011D5E0
    Push(c, c.ebp);  // 005AC611 push ebp
    Push(c, c.esi);  // 005AC612 push esi
    Push(c, c.ecx);  // 005AC613 push ecx
    c.ecx = R32(c.edi);  // 005AC614 mov ecx, [edi]
    c.eax = c.esp;  // 005AC616 mov eax, esp
    c.edx = c.esp + 0x7Cu;  // 005AC618 lea edx, [esp+0x7C]
    W32(c.esp + 0x38u, c.esp);  // 005AC61C mov [esp+0x38], esp
    Push(c, c.edx);  // 005AC620 push edx
    W32(c.eax, c.ecx);  // 005AC621 mov [eax], ecx
    CallAt(c, 0x005832B0, 0x005AC628);  // 005AC623 call 0x005832B0
    c.esi = R32(c.esp + 0x80u);  // 005AC628 mov esi, [esp+0x80]
    c.esp = c.esp + 0x14u;  // 005AC62F add esp, 0x14
    W32(c.esp + 0x5Cu, c.esi);  // 005AC632 mov [esp+0x5C], esi
    goto loc_005AC654;  // 005AC636 jmp 0x005AC654
loc_005AC638:
    c.edi = c.eax + 0xC84u;  // 005AC638 lea edi, [eax+0xC84]
    c.eax = R32(c.edi + 0x8u);  // 005AC63E mov eax, [edi+0x08]
    if (int32_t(c.eax) == 0) {  // 005AC643 jnbe 0x005AC650
        Push(c, 0x4u);  // 005AC645 push 0x04
        Push(c, 0x1u);  // 005AC647 push 0x01
        c.ecx = c.edi;  // 005AC649 mov ecx, edi
        CallAt(c, 0x0045C4A0, 0x005AC650);  // 005AC64B call 0x0045C4A0
    }
    c.edi = R32(c.edi);  // 005AC650 mov edi, [edi]
    W32(c.edi, c.esi);  // 005AC652 mov [edi], esi
loc_005AC654:
    c.edi = R32(0x921E54u);  // 005AC654 mov edi, [0x00921E54]
    if (c.edi != 0) {  // 005AC65C jz 0x005AC663
        c.edi = c.edi + 0x4u;  // 005AC65E add edi, 0x04
        goto loc_005AC665;  // 005AC661 jmp 0x005AC665
    }
    c.edi = 0u;  // 005AC663 xor edi, edi
loc_005AC665:
    Push(c, c.ecx);  // 005AC665 push ecx
    c.ecx = c.esp;  // 005AC666 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005AC668 mov [esp+0x2C], esp
    Push(c, 0x82DCBCu);  // 005AC66C push 0x82DCBC
    CallAt(c, 0x0011EB50, 0x005AC676);  // 005AC671 call 0x0011EB50
    Push(c, c.ecx);  // 005AC676 push ecx
    c.eax = c.esp;  // 005AC677 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005AC679 mov [esp+0x30], esp
    W8(c.eax, uint8_t(0x0u));  // 005AC67D mov byte ptr [eax], 0x00
    Push(c, c.esi);  // 005AC680 push esi
    Push(c, c.ecx);  // 005AC681 push ecx
    c.eax = c.esp;  // 005AC682 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 005AC684 mov [esp+0x38], esp
    Push(c, c.ecx);  // 005AC688 push ecx
    W32(c.eax, 0x1u);  // 005AC689 mov dword ptr [eax], 0x01
    c.ecx = R32(c.edi);  // 005AC68F mov ecx, [edi]
    c.eax = c.esp;  // 005AC691 mov eax, esp
    c.edx = c.esp + 0xB0u;  // 005AC693 lea edx, [esp+0xB0]
    W32(c.esp + 0x3Cu, c.esp);  // 005AC69A mov [esp+0x3C], esp
    Push(c, c.edx);  // 005AC69E push edx
    W32(c.eax, c.ecx);  // 005AC69F mov [eax], ecx
    CallAt(c, 0x005A06C0, 0x005AC6A6);  // 005AC6A1 call 0x005A06C0
    c.edi = R32(c.eax);  // 005AC6A6 mov edi, [eax]
    Push(c, c.ebp);  // 005AC6A8 push ebp
    c.eax = c.esp + 0x9Cu;  // 005AC6A9 lea eax, [esp+0x9C]
    Push(c, 0x82D6E4u);  // 005AC6B0 push 0x82D6E4
    Push(c, c.eax);  // 005AC6B5 push eax
    W32(c.esp + 0x4Cu, c.edi);  // 005AC6B6 mov [esp+0x4C], edi
    CallAt(c, 0x0011A7D0, 0x005AC6BF);  // 005AC6BA call 0x0011A7D0
    c.ecx = c.esp + 0x34u;  // 005AC6BF lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005AC6C3 push ecx
    Push(c, c.eax);  // 005AC6C4 push eax
    c.edx = c.esp + 0xC4u;  // 005AC6C5 lea edx, [esp+0xC4]
    Push(c, c.edx);  // 005AC6CC push edx
    W8(c.esp + 0xD8u, uint8_t(0x8u));  // 005AC6CD mov byte ptr [esp+0xD8], 0x08
    CallAt(c, 0x0011E340, 0x005AC6DA);  // 005AC6D5 call 0x0011E340
    Push(c, c.ebx);  // 005AC6DA push ebx
    Push(c, c.eax);  // 005AC6DB push eax
    c.eax = c.esp + 0x90u;  // 005AC6DC lea eax, [esp+0x90]
    Push(c, c.eax);  // 005AC6E3 push eax
    W8(c.esp + 0xE4u, uint8_t(0x9u));  // 005AC6E4 mov byte ptr [esp+0xE4], 0x09
    CallAt(c, 0x0011B1C0, 0x005AC6F1);  // 005AC6EC call 0x0011B1C0
    c.esp = c.esp + 0x3Cu;  // 005AC6F1 add esp, 0x3C
    c.ecx = c.esp + 0x98u;  // 005AC6F4 lea ecx, [esp+0x98]
    W8(c.esp + 0xA8u, uint8_t(0xCu));  // 005AC6FB mov byte ptr [esp+0xA8], 0x0C
    CallAt(c, 0x0011D640, 0x005AC708);  // 005AC703 call 0x0011D640
    c.ecx = c.esp + 0x80u;  // 005AC708 lea ecx, [esp+0x80]
    W8(c.esp + 0xA8u, uint8_t(0xBu));  // 005AC70F mov byte ptr [esp+0xA8], 0x0B
    CallAt(c, 0x0011D640, 0x005AC71C);  // 005AC717 call 0x0011D640
    c.ecx = c.esp + 0x58u;  // 005AC71C lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 005AC720 push ecx
    Push(c, c.edi);  // 005AC721 push edi
    CallAt(c, 0x0011DB20, 0x005AC727);  // 005AC722 call 0x0011DB20
    c.esi = c.eax;  // 005AC727 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AC729 add esp, 0x04
    if (c.esi == 0) {  // 005AC72E jnz 0x005AC735
        c.esi = 0x922E94u;  // 005AC730 mov esi, 0x922E94
    }
    Push(c, 0x6229C1E2u);  // 005AC735 push 0x6229C1E2
    c.ecx = c.esi;  // 005AC73A mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AC741);  // 005AC73C call 0x0011DB70
    c.ebp = c.eax;  // 005AC741 mov ebp, eax
    if (c.ebp == 0) {  // 005AC745 jnz 0x005AC79B
        Push(c, c.eax);  // 005AC747 push eax
        c.ecx = c.esp + 0x98u;  // 005AC748 lea ecx, [esp+0x98]
        CallAt(c, 0x0011D5D0, 0x005AC754);  // 005AC74F call 0x0011D5D0
        c.edx = c.esp + 0x6Cu;  // 005AC754 lea edx, [esp+0x6C]
        W32(c.esp + 0x58u, c.edx);  // 005AC758 mov [esp+0x58], edx
        Push(c, c.eax);  // 005AC75C push eax
        c.ecx = c.edx;  // 005AC75D mov ecx, edx
        W8(c.esp + 0xB0u, uint8_t(0xEu));  // 005AC75F mov byte ptr [esp+0xB0], 0x0E
        CallAt(c, 0x0011D5E0, 0x005AC76C);  // 005AC767 call 0x0011D5E0
        c.eax = R32(c.esp + 0x6Cu);  // 005AC76C mov eax, [esp+0x6C]
        Push(c, c.eax);  // 005AC770 push eax
        Push(c, 0x6229C1E2u);  // 005AC771 push 0x6229C1E2
        c.ecx = c.esi;  // 005AC776 mov ecx, esi
        W8(c.esp + 0xB4u, uint8_t(0xDu));  // 005AC778 mov byte ptr [esp+0xB4], 0x0D
        CallAt(c, 0x0011EA10, 0x005AC785);  // 005AC780 call 0x0011EA10
        c.ecx = c.esp + 0x94u;  // 005AC785 lea ecx, [esp+0x94]
        c.ebp = c.eax;  // 005AC78C mov ebp, eax
        W8(c.esp + 0xACu, uint8_t(0xBu));  // 005AC78E mov byte ptr [esp+0xAC], 0x0B
        CallAt(c, 0x0011D640, 0x005AC79B);  // 005AC796 call 0x0011D640
    }
    c.ecx = c.ebp;  // 005AC79B mov ecx, ebp
    CallAt(c, 0x0011D600, 0x005AC7A2);  // 005AC79D call 0x0011D600
    Push(c, c.edi);  // 005AC7A2 push edi
    CallAt(c, 0x0011DB20, 0x005AC7A8);  // 005AC7A3 call 0x0011DB20
    c.esi = c.eax;  // 005AC7A8 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AC7AA add esp, 0x04
    if (c.esi == 0) {  // 005AC7AF jnz 0x005AC7B6
        c.esi = 0x922E94u;  // 005AC7B1 mov esi, 0x922E94
    }
    Push(c, 0x7095844u);  // 005AC7B6 push 0x7095844
    c.ecx = c.esi;  // 005AC7BB mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AC7C2);  // 005AC7BD call 0x0011DB70
    if (c.eax == 0) {  // 005AC7C4 jnz 0x005AC7D8
        c.eax = R32(0x922EC0u);  // 005AC7C6 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AC7CB push eax
        Push(c, 0x7095844u);  // 005AC7CC push 0x7095844
        c.ecx = c.esi;  // 005AC7D1 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AC7D8);  // 005AC7D3 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x44u);  // 005AC7D8 mov ecx, [esp+0x44]
    Push(c, c.edi);  // 005AC7DC push edi
    W32(c.eax, c.ecx);  // 005AC7DD mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x005AC7E4);  // 005AC7DF call 0x0011DB20
    c.esi = c.eax;  // 005AC7E4 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AC7E6 add esp, 0x04
    if (c.esi == 0) {  // 005AC7EB jnz 0x005AC7F2
        c.esi = 0x922E94u;  // 005AC7ED mov esi, 0x922E94
    }
    Push(c, 0x648B2D0u);  // 005AC7F2 push 0x648B2D0
    c.ecx = c.esi;  // 005AC7F7 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AC7FE);  // 005AC7F9 call 0x0011DB70
    if (c.eax == 0) {  // 005AC800 jnz 0x005AC814
        c.eax = R32(0x922EC0u);  // 005AC802 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AC807 push eax
        Push(c, 0x648B2D0u);  // 005AC808 push 0x648B2D0
        c.ecx = c.esi;  // 005AC80D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AC814);  // 005AC80F call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x3Cu);  // 005AC814 mov edx, [esp+0x3C]
    Push(c, c.edi);  // 005AC818 push edi
    W32(c.eax, c.edx);  // 005AC819 mov [eax], edx
    CallAt(c, 0x0011DB20, 0x005AC820);  // 005AC81B call 0x0011DB20
    c.esi = c.eax;  // 005AC820 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AC822 add esp, 0x04
    if (c.esi == 0) {  // 005AC827 jnz 0x005AC82E
        c.esi = 0x922E94u;  // 005AC829 mov esi, 0x922E94
    }
    Push(c, 0xEEB54044u);  // 005AC82E push 0xEEB54044
    c.ecx = c.esi;  // 005AC833 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AC83A);  // 005AC835 call 0x0011DB70
    if (c.eax == 0) {  // 005AC83C jnz 0x005AC850
        c.eax = R32(0x922EC0u);  // 005AC83E mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AC843 push eax
        Push(c, 0xEEB54044u);  // 005AC844 push 0xEEB54044
        c.ecx = c.esi;  // 005AC849 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AC850);  // 005AC84B call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x48u);  // 005AC850 mov ecx, [esp+0x48]
    Push(c, c.edi);  // 005AC854 push edi
    W32(c.eax, c.ecx);  // 005AC855 mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x005AC85C);  // 005AC857 call 0x0011DB20
    c.esi = c.eax;  // 005AC85C mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AC85E add esp, 0x04
    if (c.esi == 0) {  // 005AC863 jnz 0x005AC86A
        c.esi = 0x922E94u;  // 005AC865 mov esi, 0x922E94
    }
    Push(c, 0x6425D7EEu);  // 005AC86A push 0x6425D7EE
    c.ecx = c.esi;  // 005AC86F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AC876);  // 005AC871 call 0x0011DB70
    if (c.eax == 0) {  // 005AC878 jnz 0x005AC88C
        c.eax = R32(0x922EC0u);  // 005AC87A mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AC87F push eax
        Push(c, 0x6425D7EEu);  // 005AC880 push 0x6425D7EE
        c.ecx = c.esi;  // 005AC885 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AC88C);  // 005AC887 call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x60u);  // 005AC88C mov edx, [esp+0x60]
    W32(c.eax, c.edx);  // 005AC890 mov [eax], edx
    c.eax = c.esp + 0x38u;  // 005AC892 lea eax, [esp+0x38]
    Push(c, c.eax);  // 005AC896 push eax
    Push(c, c.edi);  // 005AC897 push edi
    CallAt(c, 0x0011DB20, 0x005AC89D);  // 005AC898 call 0x0011DB20
    c.esi = c.eax;  // 005AC89D mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AC89F add esp, 0x04
    if (c.esi == 0) {  // 005AC8A4 jnz 0x005AC8AB
        c.esi = 0x922E94u;  // 005AC8A6 mov esi, 0x922E94
    }
    Push(c, 0x27B39948u);  // 005AC8AB push 0x27B39948
    c.ecx = c.esi;  // 005AC8B0 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AC8B7);  // 005AC8B2 call 0x0011DB70
    c.ebp = c.eax;  // 005AC8B7 mov ebp, eax
    if (c.ebp == 0) {  // 005AC8BB jnz 0x005AC909
        Push(c, c.eax);  // 005AC8BD push eax
        c.ecx = c.esp + 0x78u;  // 005AC8BE lea ecx, [esp+0x78]
        CallAt(c, 0x0011D5D0, 0x005AC8C7);  // 005AC8C2 call 0x0011D5D0
        c.ecx = c.esp + 0x50u;  // 005AC8C7 lea ecx, [esp+0x50]
        W32(c.esp + 0x58u, c.ecx);  // 005AC8CB mov [esp+0x58], ecx
        Push(c, c.eax);  // 005AC8CF push eax
        W8(c.esp + 0xB0u, uint8_t(0x11u));  // 005AC8D0 mov byte ptr [esp+0xB0], 0x11
        CallAt(c, 0x0011D5E0, 0x005AC8DD);  // 005AC8D8 call 0x0011D5E0
        c.edx = R32(c.esp + 0x50u);  // 005AC8DD mov edx, [esp+0x50]
        Push(c, c.edx);  // 005AC8E1 push edx
        Push(c, 0x27B39948u);  // 005AC8E2 push 0x27B39948
        c.ecx = c.esi;  // 005AC8E7 mov ecx, esi
        W8(c.esp + 0xB4u, uint8_t(0x10u));  // 005AC8E9 mov byte ptr [esp+0xB4], 0x10
        CallAt(c, 0x0011EA10, 0x005AC8F6);  // 005AC8F1 call 0x0011EA10
        c.ecx = c.esp + 0x74u;  // 005AC8F6 lea ecx, [esp+0x74]
        c.ebp = c.eax;  // 005AC8FA mov ebp, eax
        W8(c.esp + 0xACu, uint8_t(0xBu));  // 005AC8FC mov byte ptr [esp+0xAC], 0x0B
        CallAt(c, 0x0011D640, 0x005AC909);  // 005AC904 call 0x0011D640
    }
    c.ecx = c.ebp;  // 005AC909 mov ecx, ebp
    CallAt(c, 0x0011D600, 0x005AC910);  // 005AC90B call 0x0011D600
    Push(c, c.edi);  // 005AC910 push edi
    CallAt(c, 0x0011DB20, 0x005AC916);  // 005AC911 call 0x0011DB20
    c.esi = c.eax;  // 005AC916 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AC918 add esp, 0x04
    if (c.esi == 0) {  // 005AC91D jnz 0x005AC924
        c.esi = 0x922E94u;  // 005AC91F mov esi, 0x922E94
    }
    Push(c, 0xC44u);  // 005AC924 push 0xC44
    c.ecx = c.esi;  // 005AC929 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AC930);  // 005AC92B call 0x0011DB70
    if (c.eax == 0) {  // 005AC932 jnz 0x005AC946
        c.eax = R32(0x922EC0u);  // 005AC934 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AC939 push eax
        Push(c, 0xC44u);  // 005AC93A push 0xC44
        c.ecx = c.esi;  // 005AC93F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AC946);  // 005AC941 call 0x0011EA10
    }
    c.esi = R32(c.esp + 0x48u);  // 005AC946 mov esi, [esp+0x48]
    Push(c, 0xCu);  // 005AC94A push 0x0C
    W32(c.eax, c.esi);  // 005AC94C mov [eax], esi
    CallAt(c, R32(0x922928u), 0x005AC954);  // 005AC94E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005AC954 add esp, 0x04
    if (c.eax != 0) {  // 005AC959 jz 0x005AC96D
        W32(c.eax, 0x7F5BA0u);  // 005AC95B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x57CC20u);  // 005AC961 mov dword ptr [eax+0x04], 0x57CC20
        W32(c.eax + 0x8u, c.edi);  // 005AC968 mov [eax+0x08], edi
        goto loc_005AC96F;  // 005AC96B jmp 0x005AC96F
    }
    c.eax = 0u;  // 005AC96D xor eax, eax
loc_005AC96F:
    Push(c, 0x0u);  // 005AC96F push 0x00
    Push(c, c.eax);  // 005AC971 push eax
    Push(c, c.edi);  // 005AC972 push edi
    Push(c, 0x0u);  // 005AC973 push 0x00
    Push(c, 0x0u);  // 005AC975 push 0x00
    Push(c, 0x0u);  // 005AC977 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AC97F);  // 005AC979 call [0x0092216C]
    c.edx = R32(c.esp + 0x30u);  // 005AC97F mov edx, [esp+0x30]
    c.eax = 0u;  // 005AC983 xor eax, eax
    c.esp = c.esp + 0x18u;  // 005AC985 add esp, 0x18
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 005AC98A setnle al
    if (c.eax == 0) goto loc_005ACA75;  // 005AC98F jz 0x005ACA75
    Push(c, 0x3F800000u);  // 005AC995 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005AC9A0);  // 005AC99A call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 005AC9A0 fld [0x0083EB24]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 005AC9A6 fxch st1
    c.esp = c.esp + 0x4u;  // 005AC9A8 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005AC9AB fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005AC9AD fstp st0
    if (!(da >= db)) goto loc_005ACA75;  // 005AC9AF jb 0x005ACA75
    Push(c, c.esi);  // 005AC9B5 push esi
    c.eax = c.esp + 0x80u;  // 005AC9B6 lea eax, [esp+0x80]
    Push(c, 0x82D6E4u);  // 005AC9BD push 0x82D6E4
    Push(c, c.eax);  // 005AC9C2 push eax
    CallAt(c, 0x0011A7D0, 0x005AC9C8);  // 005AC9C3 call 0x0011A7D0
    c.ecx = c.esp + 0x1Cu;  // 005AC9C8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005AC9CC push ecx
    Push(c, c.eax);  // 005AC9CD push eax
    c.edx = c.esp + 0x88u;  // 005AC9CE lea edx, [esp+0x88]
    Push(c, c.edx);  // 005AC9D5 push edx
    W8(c.esp + 0xC0u, uint8_t(0x13u));  // 005AC9D6 mov byte ptr [esp+0xC0], 0x13
    CallAt(c, 0x0011E340, 0x005AC9E3);  // 005AC9DE call 0x0011E340
    Push(c, c.ebx);  // 005AC9E3 push ebx
    Push(c, c.eax);  // 005AC9E4 push eax
    c.eax = c.esp + 0x70u;  // 005AC9E5 lea eax, [esp+0x70]
    Push(c, c.eax);  // 005AC9E9 push eax
    W8(c.esp + 0xCCu, uint8_t(0x14u));  // 005AC9EA mov byte ptr [esp+0xCC], 0x14
    CallAt(c, 0x0011B1C0, 0x005AC9F7);  // 005AC9F2 call 0x0011B1C0
    c.esp = c.esp + 0x24u;  // 005AC9F7 add esp, 0x24
    c.ecx = c.esp + 0x74u;  // 005AC9FA lea ecx, [esp+0x74]
    W8(c.esp + 0xA8u, uint8_t(0x17u));  // 005AC9FE mov byte ptr [esp+0xA8], 0x17
    CallAt(c, 0x0011D640, 0x005ACA0B);  // 005ACA06 call 0x0011D640
    c.ecx = c.esp + 0x7Cu;  // 005ACA0B lea ecx, [esp+0x7C]
    W8(c.esp + 0xA8u, uint8_t(0x16u));  // 005ACA0F mov byte ptr [esp+0xA8], 0x16
    CallAt(c, 0x0011D640, 0x005ACA1C);  // 005ACA17 call 0x0011D640
    c.eax = R32(0x921E54u);  // 005ACA1C mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005ACA23 jz 0x005ACA2A
        c.ecx = c.eax + 0x4u;  // 005ACA25 lea ecx, [eax+0x04]
        goto loc_005ACA2C;  // 005ACA28 jmp 0x005ACA2C
    }
    c.ecx = 0u;  // 005ACA2A xor ecx, ecx
loc_005ACA2C:
    c.edx = c.esp + 0x28u;  // 005ACA2C lea edx, [esp+0x28]
    Push(c, c.edx);  // 005ACA30 push edx
    c.eax = c.esp + 0x54u;  // 005ACA31 lea eax, [esp+0x54]
    Push(c, c.eax);  // 005ACA35 push eax
    c.edx = c.esp + 0x64u;  // 005ACA36 lea edx, [esp+0x64]
    Push(c, c.edx);  // 005ACA3A push edx
    Push(c, c.ecx);  // 005ACA3B push ecx
    c.ecx = R32(c.ecx);  // 005ACA3C mov ecx, [ecx]
    c.eax = c.esp;  // 005ACA3E mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 005ACA40 mov [esp+0x64], esp
    Push(c, 0x5AAA80u);  // 005ACA44 push 0x5AAA80
    Push(c, 0x0u);  // 005ACA49 push 0x00
    Push(c, 0x0u);  // 005ACA4B push 0x00
    Push(c, 0x0u);  // 005ACA4D push 0x00
    Push(c, 0x0u);  // 005ACA4F push 0x00
    W32(c.eax, c.ecx);  // 005ACA51 mov [eax], ecx
    CallAt(c, 0x005B4690, 0x005ACA58);  // 005ACA53 call 0x005B4690
    c.eax = R32(c.esp + 0x3Cu);  // 005ACA58 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x24u;  // 005ACA5C add esp, 0x24
    c.eax = c.eax - 1u;  // 005ACA5F dec eax
    c.ecx = c.esp + 0x50u;  // 005ACA60 lea ecx, [esp+0x50]
    W32(c.esp + 0x18u, c.eax);  // 005ACA64 mov [esp+0x18], eax
    W8(c.esp + 0xA8u, uint8_t(0xBu));  // 005ACA68 mov byte ptr [esp+0xA8], 0x0B
    CallAt(c, 0x0011D640, 0x005ACA75);  // 005ACA70 call 0x0011D640
loc_005ACA75:
    Push(c, 0x3F000000u);  // 005ACA75 push 0x3F000000
    CallAt(c, R32(0x922230u), 0x005ACA80);  // 005ACA7A call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EDC8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005ACA80 fadd [0x0083EDC8]
    FstpF(c, c.esp + 0x44u);  // 005ACA86 fstp [esp+0x44]
    c.edx = R32(c.esp + 0x44u);  // 005ACA8A mov edx, [esp+0x44]
    Push(c, c.edx);  // 005ACA8E push edx
    CallAt(c, 0x0011E4F0, 0x005ACA94);  // 005ACA8F call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 005ACA94 add esp, 0x08
    c.ecx = c.esp + 0x58u;  // 005ACA97 lea ecx, [esp+0x58]
    W8(c.esp + 0xA8u, uint8_t(0x2u));  // 005ACA9B mov byte ptr [esp+0xA8], 0x02
    CallAt(c, 0x0011D640, 0x005ACAA8);  // 005ACAA3 call 0x0011D640
    c.eax = R32(c.esp + 0x44u);  // 005ACAA8 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x20u);  // 005ACAAC mov ecx, [esp+0x20]
    c.eax = c.eax + 1u;  // 005ACAB0 inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x44u, c.eax);  // 005ACAB3 mov [esp+0x44], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_005AC380;  // 005ACAB7 jl 0x005AC380
loc_005ACABD:
    c.ecx = R32(0x921E54u);  // 005ACABD mov ecx, [0x00921E54]
    Push(c, 0x0u);  // 005ACAC3 push 0x00
    Push(c, 0x0u);  // 005ACAC5 push 0x00
    c.ecx = c.ecx + 0xC84u;  // 005ACAC7 add ecx, 0xC84
    CallAt(c, 0x0045C4A0, 0x005ACAD2);  // 005ACACD call 0x0045C4A0
    Push(c, 0x40000000u);  // 005ACAD2 push 0x40000000
    CallAt(c, R32(0x922230u), 0x005ACADD);  // 005ACAD7 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005ACADD fadd [0x0083EBA8]
    FstpF(c, c.esp + 0x44u);  // 005ACAE3 fstp [esp+0x44]
    c.eax = R32(c.esp + 0x44u);  // 005ACAE7 mov eax, [esp+0x44]
    Push(c, c.eax);  // 005ACAEB push eax
    CallAt(c, 0x0011E4F0, 0x005ACAF1);  // 005ACAEC call 0x0011E4F0
    c.eax = R32(c.esp + 0x44u);  // 005ACAF1 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x34u);  // 005ACAF5 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 005ACAF9 add esp, 0x08
    c.eax = c.eax + 1u;  // 005ACAFC inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x3Cu, c.eax);  // 005ACAFF mov [esp+0x3C], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_005AC240;  // 005ACB03 jl 0x005AC240
loc_005ACB09:
    c.edi = R32(0x921E54u);  // 005ACB09 mov edi, [0x00921E54]
    LoadSS(c, 0, R32(c.edi + 0xBB8u));  // 005ACB0F movss xmm0, dword ptr [edi+0xBB8]
    c.esi = R32(c.edi + 0x9C8u);  // 005ACB17 mov esi, [edi+0x9C8]
    c.eax = R32(c.edi + 0x918u);  // 005ACB1D mov eax, [edi+0x918]
    c.edi = c.edi + 0x910u;  // 005ACB23 add edi, 0x910
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 005ACB2B movss [esp+0x8C], xmm0
    if (ua >= ub) {  // 005ACB34 jb 0x005ACB4E
        c.edx = c.esi + 0x4u;  // 005ACB36 lea edx, [esi+0x04]
        Push(c, c.edx);  // 005ACB39 push edx
        c.eax = c.esi + 0x1u;  // 005ACB3A lea eax, [esi+0x01]
        Push(c, c.eax);  // 005ACB3D push eax
        c.ecx = c.edi;  // 005ACB3E mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x005ACB45);  // 005ACB40 call 0x0045CAD0
        LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 005ACB45 movss xmm0, dword ptr [esp+0x8C]
    }
    c.ecx = R32(c.edi);  // 005ACB4E mov ecx, [edi]
    c.xmm[1].f[0] = float(int32_t(R32(c.ecx + c.esi * 4)));  // 005ACB50 cvtsi2ss xmm1, [ecx+esi*4]
    c.eax = c.ecx + c.esi * 4;  // 005ACB55 lea eax, [ecx+esi*4]
    Push(c, c.ecx);  // 005ACB58 push ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 005ACB59 divss xmm0, xmm1
    W32(c.esp, c.xmm[0].u[0]);  // 005ACB5D movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x005ACB67);  // 005ACB62 call 0x0011E4F0
    c.eax = R32(c.esp + 0x34u);  // 005ACB67 mov eax, [esp+0x34]
    c.ebx = R32(c.esp + 0x1Cu);  // 005ACB6B mov ebx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 005ACB6F add esp, 0x04
    c.eax = c.eax + 1u;  // 005ACB72 inc eax
    W32(c.esp + 0x30u, c.eax);  // 005ACB73 mov [esp+0x30], eax
    c.ebp = 0u;  // 005ACB77 xor ebp, ebp
    goto loc_005AC1D0;  // 005ACB79 jmp 0x005AC1D0
loc_005ACB7E:
    c.eax = c.eax | 0xFFFFFFFFu;  // 005ACB7E or eax, 0xFFFFFFFF
    W32(c.esp + 0x24u, c.eax);  // 005ACB81 mov [esp+0x24], eax
    W32(c.esp + 0x14u, c.eax);  // 005ACB85 mov [esp+0x14], eax
    c.eax = R32(0x921E54u);  // 005ACB89 mov eax, [0x00921E54]
    if (c.eax != c.ebp) {  // 005ACB90 jz 0x005ACB97
        c.eax = c.eax + 0x4u;  // 005ACB92 add eax, 0x04
        goto loc_005ACB99;  // 005ACB95 jmp 0x005ACB99
    }
    c.eax = 0u;  // 005ACB97 xor eax, eax
loc_005ACB99:
    c.eax = R32(c.eax);  // 005ACB99 mov eax, [eax]
    Push(c, 0x37D9ECu);  // 005ACB9B push 0x37D9EC
    Push(c, c.eax);  // 005ACBA0 push eax
    CallAt(c, R32(0x9221A4u), 0x005ACBA7);  // 005ACBA1 call [0x009221A4]
    c.eax = R32(0x921E54u);  // 005ACBA7 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x9C8u);  // 005ACBAC mov ecx, [eax+0x9C8]
    c.esp = c.esp + 0x8u;  // 005ACBB2 add esp, 0x08
    if (c.ecx != 0x2u) goto loc_005ACBF4;  // 005ACBB8 jnz 0x005ACBF4
    c.esi = R32(c.eax + 0x4u);  // 005ACBBA mov esi, [eax+0x04]
    Push(c, 0xCu);  // 005ACBBD push 0x0C
    CallAt(c, R32(0x922928u), 0x005ACBC5);  // 005ACBBF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005ACBC5 add esp, 0x04
    if (c.eax != c.ebp) {  // 005ACBCA jz 0x005ACBDE
        W32(c.eax, 0x7F5BA0u);  // 005ACBCC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x567B20u);  // 005ACBD2 mov dword ptr [eax+0x04], 0x567B20
        W32(c.eax + 0x8u, c.esi);  // 005ACBD9 mov [eax+0x08], esi
        goto loc_005ACBE0;  // 005ACBDC jmp 0x005ACBE0
    }
    c.eax = 0u;  // 005ACBDE xor eax, eax
loc_005ACBE0:
    Push(c, c.ebp);  // 005ACBE0 push ebp
    Push(c, c.eax);  // 005ACBE1 push eax
    Push(c, c.esi);  // 005ACBE2 push esi
    Push(c, c.ebp);  // 005ACBE3 push ebp
    Push(c, c.ebp);  // 005ACBE4 push ebp
    Push(c, c.ebp);  // 005ACBE5 push ebp
    CallAt(c, R32(0x92216Cu), 0x005ACBEC);  // 005ACBE6 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005ACBEC mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005ACBF1 add esp, 0x18
loc_005ACBF4:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8F8u)));  // 005ACBF4 mov cl, byte ptr [eax+0x8F8]
    if ((c.ecx & 0xFF) == 0) {  // 005ACBFC jnz 0x005ACCEE
        W32(c.eax + 0x9C8u, R32(c.eax + 0x9C8u) + 1u);  // 005ACC02 inc [eax+0x9C8]
        c.ecx = R32(0x921E54u);  // 005ACC08 mov ecx, [0x00921E54]
        c.eax = R32(c.ecx + 0x9C8u);  // 005ACC0E mov eax, [ecx+0x9C8]
        if (c.eax == 0x3u) {  // 005ACC17 jnz 0x005ACCC8
            Push(c, 0x40E00000u);  // 005ACC1D push 0x40E00000
            CallAt(c, 0x0011E4F0, 0x005ACC27);  // 005ACC22 call 0x0011E4F0
            c.esi = R32(0x921E54u);  // 005ACC27 mov esi, [0x00921E54]
            c.eax = R32(c.esi + 0xC9Cu);  // 005ACC2D mov eax, [esi+0xC9C]
            c.esi = c.esi + 0xC94u;  // 005ACC33 add esi, 0xC94
            c.esp = c.esp + 0x4u;  // 005ACC39 add esp, 0x04
            ua = c.eax; ub = 0x3u;
            c.edi = 0x12u;  // 005ACC3F mov edi, 0x12
            c.ebx = 0x4u;  // 005ACC44 mov ebx, 0x04
            if (ua <= ub) {  // 005ACC49 jnbe 0x005ACC55
                Push(c, 0x7u);  // 005ACC4B push 0x07
                Push(c, c.ebx);  // 005ACC4D push ebx
                c.ecx = c.esi;  // 005ACC4E mov ecx, esi
                CallAt(c, 0x00015A90, 0x005ACC55);  // 005ACC50 call 0x00015A90
            }
            c.eax = R32(c.esi);  // 005ACC55 mov eax, [esi]
            Push(c, c.ecx);  // 005ACC57 push ecx
            c.ecx = c.esp;  // 005ACC58 mov ecx, esp
            Push(c, c.edi);  // 005ACC5A push edi
            c.eax = c.eax + 0xCu;  // 005ACC5B add eax, 0x0C
            c.eax = R32(c.eax);  // 005ACC5E mov eax, [eax]
            Push(c, c.ebx);  // 005ACC60 push ebx
            W8(c.ecx, uint8_t(0x1u));  // 005ACC61 mov byte ptr [ecx], 0x01
            Push(c, c.ecx);  // 005ACC64 push ecx
            c.ecx = c.esp;  // 005ACC65 mov ecx, esp
            W32(c.ecx, c.eax);  // 005ACC67 mov [ecx], eax
            CallAt(c, 0x00593690, 0x005ACC6E);  // 005ACC69 call 0x00593690
            Push(c, 0x40000000u);  // 005ACC6E push 0x40000000
            CallAt(c, 0x0011E4F0, 0x005ACC78);  // 005ACC73 call 0x0011E4F0
            c.esi = R32(0x921E54u);  // 005ACC78 mov esi, [0x00921E54]
            c.eax = R32(c.esi + 0xC9Cu);  // 005ACC7E mov eax, [esi+0xC9C]
            c.esi = c.esi + 0xC94u;  // 005ACC84 add esi, 0xC94
            c.esp = c.esp + 0x14u;  // 005ACC8A add esp, 0x14
            ua = c.eax; ub = 0x3u;
            c.edi = 0x14u;  // 005ACC90 mov edi, 0x14
            c.ebx = 0x4u;  // 005ACC95 mov ebx, 0x04
            if (ua <= ub) {  // 005ACC9A jnbe 0x005ACCA6
                Push(c, 0x7u);  // 005ACC9C push 0x07
                Push(c, c.ebx);  // 005ACC9E push ebx
                c.ecx = c.esi;  // 005ACC9F mov ecx, esi
                CallAt(c, 0x00015A90, 0x005ACCA6);  // 005ACCA1 call 0x00015A90
            }
            c.esi = R32(c.esi);  // 005ACCA6 mov esi, [esi]
            Push(c, c.ecx);  // 005ACCA8 push ecx
            c.eax = c.esp;  // 005ACCA9 mov eax, esp
            Push(c, c.edi);  // 005ACCAB push edi
            c.esi = c.esi + 0xCu;  // 005ACCAC add esi, 0x0C
            c.esi = R32(c.esi);  // 005ACCAF mov esi, [esi]
            Push(c, c.ebx);  // 005ACCB1 push ebx
            W8(c.eax, uint8_t(0x1u));  // 005ACCB2 mov byte ptr [eax], 0x01
            Push(c, c.ecx);  // 005ACCB5 push ecx
            c.eax = c.esp;  // 005ACCB6 mov eax, esp
            W32(c.eax, c.esi);  // 005ACCB8 mov [eax], esi
            CallAt(c, 0x00593690, 0x005ACCBF);  // 005ACCBA call 0x00593690
            c.ebx = R32(c.esp + 0x28u);  // 005ACCBF mov ebx, [esp+0x28]
            c.esp = c.esp + 0x10u;  // 005ACCC3 add esp, 0x10
            goto loc_005ACD2D;  // 005ACCC6 jmp 0x005ACD2D
        }
        if (c.eax != 0x4u) goto loc_005ACD2D;  // 005ACCCB jnz 0x005ACD2D
        c.eax = R32(c.ecx + 0x4u);  // 005ACCCD mov eax, [ecx+0x04]
        Push(c, 0xACF0744u);  // 005ACCD0 push 0xACF0744
        Push(c, c.eax);  // 005ACCD5 push eax
        CallAt(c, R32(0x9221A4u), 0x005ACCDC);  // 005ACCD6 call [0x009221A4]
        c.edx = R32(0x921E54u);  // 005ACCDC mov edx, [0x00921E54]
        c.esp = c.esp + 0x8u;  // 005ACCE2 add esp, 0x08
        W8(c.edx + 0x8F8u, uint8_t(0x1u));  // 005ACCE5 mov byte ptr [edx+0x8F8], 0x01
        goto loc_005ACD2D;  // 005ACCEC jmp 0x005ACD2D
    }
    c.esi = R32(c.eax + 0x4u);  // 005ACCEE mov esi, [eax+0x04]
    Push(c, 0xCu);  // 005ACCF1 push 0x0C
    CallAt(c, R32(0x922928u), 0x005ACCF9);  // 005ACCF3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005ACCF9 add esp, 0x04
    if (c.eax != c.ebp) {  // 005ACCFE jz 0x005ACD12
        W32(c.eax, 0x7F5BA0u);  // 005ACD00 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5AB1A0u);  // 005ACD06 mov dword ptr [eax+0x04], 0x5AB1A0
        W32(c.eax + 0x8u, c.esi);  // 005ACD0D mov [eax+0x08], esi
        goto loc_005ACD14;  // 005ACD10 jmp 0x005ACD14
    }
    c.eax = 0u;  // 005ACD12 xor eax, eax
loc_005ACD14:
    Push(c, c.ebp);  // 005ACD14 push ebp
    Push(c, c.eax);  // 005ACD15 push eax
    Push(c, c.esi);  // 005ACD16 push esi
    Push(c, c.ebp);  // 005ACD17 push ebp
    Push(c, c.ebp);  // 005ACD18 push ebp
    Push(c, c.ebp);  // 005ACD19 push ebp
    CallAt(c, R32(0x92216Cu), 0x005ACD20);  // 005ACD1A call [0x0092216C]
    Push(c, 0x42700000u);  // 005ACD20 push 0x42700000
    CallAt(c, 0x0011E4F0, 0x005ACD2A);  // 005ACD25 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 005ACD2A add esp, 0x1C
loc_005ACD2D:
    c.esi = R32(0x921E54u);  // 005ACD2D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x9C8u);  // 005ACD33 mov eax, [esi+0x9C8]
    c.ecx = 0u;  // 005ACD39 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 005ACD3D setnle cl
    if (c.ecx != c.ebp) goto loc_005ABF66;  // 005ACD42 jnz 0x005ABF66
loc_005ACD48:
    c.eax = R32(c.esi + 0x4u);  // 005ACD48 mov eax, [esi+0x04]
    Push(c, 0x4A16EA34u);  // 005ACD4B push 0x4A16EA34
    Push(c, c.eax);  // 005ACD50 push eax
    CallAt(c, R32(0x9221A4u), 0x005ACD57);  // 005ACD51 call [0x009221A4]
    Push(c, 0x41200000u);  // 005ACD57 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x005ACD61);  // 005ACD5C call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 005ACD61 mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 005ACD66 add esp, 0x0C
    if (c.eax == c.ebp) goto loc_005ACDBF;  // 005ACD6B jz 0x005ACDBF
    c.eax = c.eax + 0x4u;  // 005ACD6D add eax, 0x04
    goto loc_005ACDC1;  // 005ACD70 jmp 0x005ACDC1
loc_005ACD72:
    Push(c, 0x0u);  // 005ACD72 push 0x00
    c.ecx = c.esp + 0x34u;  // 005ACD74 lea ecx, [esp+0x34]
    CallAt(c, 0x0011D5D0, 0x005ACD7D);  // 005ACD78 call 0x0011D5D0
    Push(c, 0x808334u);  // 005ACD7D push 0x808334
    c.ecx = c.esp + 0x34u;  // 005ACD82 lea ecx, [esp+0x34]
    W8(c.esp + 0xACu, uint8_t(0x3u));  // 005ACD86 mov byte ptr [esp+0xAC], 0x03
    CallAt(c, 0x0011DD20, 0x005ACD93);  // 005ACD8E call 0x0011DD20
    c.eax = R32(c.esp + 0x30u);  // 005ACD93 mov eax, [esp+0x30]
    if (c.eax != 0) {  // 005ACD99 jz 0x005ACDA0
        c.eax = c.eax + 0x6u;  // 005ACD9B add eax, 0x06
        goto loc_005ACDA2;  // 005ACD9E jmp 0x005ACDA2
    }
    c.eax = 0u;  // 005ACDA0 xor eax, eax
loc_005ACDA2:
    Push(c, c.eax);  // 005ACDA2 push eax
    CallAt(c, R32(0x92214Cu), 0x005ACDA9);  // 005ACDA3 call [0x0092214C]
    c.esp = c.esp + 0x4u;  // 005ACDA9 add esp, 0x04
    c.ecx = c.esp + 0x30u;  // 005ACDAC lea ecx, [esp+0x30]
    W8(c.esp + 0xA8u, uint8_t(0x2u));  // 005ACDB0 mov byte ptr [esp+0xA8], 0x02
    CallAt(c, 0x0011D640, 0x005ACDBD);  // 005ACDB8 call 0x0011D640
    goto loc_005ACDD2;  // 005ACDBD jmp 0x005ACDD2
loc_005ACDBF:
    c.eax = 0u;  // 005ACDBF xor eax, eax
loc_005ACDC1:
    c.eax = R32(c.eax);  // 005ACDC1 mov eax, [eax]
    Push(c, 0x9C977C12u);  // 005ACDC3 push 0x9C977C12
    Push(c, c.eax);  // 005ACDC8 push eax
    CallAt(c, R32(0x9221A4u), 0x005ACDCF);  // 005ACDC9 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 005ACDCF add esp, 0x08
loc_005ACDD2:
    c.ecx = c.esp + 0x38u;  // 005ACDD2 lea ecx, [esp+0x38]
    W8(c.esp + 0xA8u, uint8_t(0x1u));  // 005ACDD6 mov byte ptr [esp+0xA8], 0x01
    CallAt(c, 0x0011D640, 0x005ACDE3);  // 005ACDDE call 0x0011D640
    c.ecx = c.esp + 0x34u;  // 005ACDE3 lea ecx, [esp+0x34]
    W8(c.esp + 0xA8u, uint8_t(0x0u));  // 005ACDE7 mov byte ptr [esp+0xA8], 0x00
    CallAt(c, 0x0011D640, 0x005ACDF4);  // 005ACDEF call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005ACDF4 lea ecx, [esp+0x10]
    W32(c.esp + 0xA8u, 0xFFFFFFFFu);  // 005ACDF8 mov dword ptr [esp+0xA8], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005ACE08);  // 005ACE03 call 0x0011D640
    c.ecx = R32(c.esp + 0xA0u);  // 005ACE08 mov ecx, [esp+0xA0]
    c.edi = Pop(c);  // 005ACE0F pop edi
    c.esi = Pop(c);  // 005ACE10 pop esi
    c.ebp = Pop(c);  // 005ACE11 pop ebp
    W32(c.fs_base, c.ecx);  // 005ACE12 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005ACE19 pop ebx
    c.esp = c.esp + 0x9Cu;  // 005ACE1A add esp, 0x9C
    return Ret(c);  // 005ACE20 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0059D6E0) { decomp::BroLvl_liberator_WaitLoop_59D6E0(ctx); }
DECOMP_FUNC(005A3F09) { decomp::BroLvl_liberator_SetupBomberParts_WaitNotifyLoop_5A3F09(ctx); }
DECOMP_FUNC(005A6DD6) { decomp::BroLvl_liberator_SetupBomberParts_WaitNotifyLoop_5A6DD6(ctx); }
DECOMP_FUNC(005ABEC0) { decomp::BroLvl_liberator_WaitLoop_5ABEC0(ctx); }
