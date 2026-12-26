// script / ORAN mission section, agent 1 round 70: oran level script functions (one per code shape; the functions of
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

// BroLvl_oran_StukaBreakApart (0047B610): the texts script_model, v_stuka_nose_d1, v_stuka_wingL_d1, v_stuka_wingr_d1, v_stuka_tail_d1, plane_explode_a_effect, plane_hit; calls ScriptString_FromText, ScriptString_Release, ScrField_bomb_count, ScrField_bomb, DynArray_Resize, BroLvl_oran_StukaFireTrail; the script interface's 0x922B20, 0x9222F0, 0x922BA0, 0x922BA4, 0x922548, 0x922560, 0x922928, 0x92216C, 0x9224FC, 0x9221DC, 0x922568, 0x922290, 0x92222C, 0x922230, 0x922B38, 0x922238, 0x92250C; an SEH frame
void BroLvl_oran_StukaBreakApart(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0047B610 push 0xFFFFFFFF
    Push(c, 0x34076Eu);  // 0047B612 push 0x34076E
    c.eax = R32(c.fs_base);  // 0047B617 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047B61D push eax
    W32(c.fs_base, c.esp);  // 0047B61E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 0047B625 sub esp, 0x40
    Push(c, c.ebx);  // 0047B628 push ebx
    Push(c, c.ebp);  // 0047B629 push ebp
    Push(c, c.esi);  // 0047B62A push esi
    Push(c, c.edi);  // 0047B62B push edi
    Push(c, 0x83AB98u);  // 0047B62C push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0047B631 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047B63A);  // 0047B635 call 0x0011EB50
    c.esi = R32(c.esp + 0x60u);  // 0047B63A mov esi, [esp+0x60]
    c.eax = c.esp + 0x20u;  // 0047B63E lea eax, [esp+0x20]
    Push(c, c.esi);  // 0047B642 push esi
    Push(c, c.eax);  // 0047B643 push eax
    W32(c.esp + 0x60u, 0x0u);  // 0047B644 mov dword ptr [esp+0x60], 0x00
    CallAt(c, R32(0x922B20u), 0x0047B652);  // 0047B64C call [0x00922B20]
    c.ecx = R32(c.eax);  // 0047B652 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 0047B654 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 0047B658 mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 0047B65B mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 0047B65F mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0047B662 push 0x00
    c.ecx = c.esp + 0x38u;  // 0047B664 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0047B668 push ecx
    c.edx = c.esp + 0x20u;  // 0047B669 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0047B66D push edx
    W32(c.esp + 0x48u, c.eax);  // 0047B66E mov [esp+0x48], eax
    CallAt(c, R32(0x9222F0u), 0x0047B678);  // 0047B672 call [0x009222F0]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0047B678 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0047B67B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0047B67E lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0047B682 mov edi, eax
    W32(c.esp + 0x58u, c.ebp);  // 0047B684 mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x0047B68D);  // 0047B688 call 0x0011D640
    Push(c, 0x83AB98u);  // 0047B68D push 0x83AB98
    c.ecx = c.esp + 0x64u;  // 0047B692 lea ecx, [esp+0x64]
    CallAt(c, 0x0011EB50, 0x0047B69B);  // 0047B696 call 0x0011EB50
    c.eax = c.esp + 0x20u;  // 0047B69B lea eax, [esp+0x20]
    Push(c, c.esi);  // 0047B69F push esi
    Push(c, c.eax);  // 0047B6A0 push eax
    W32(c.esp + 0x60u, 0x1u);  // 0047B6A1 mov dword ptr [esp+0x60], 0x01
    CallAt(c, R32(0x922B20u), 0x0047B6AF);  // 0047B6A9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0047B6AF mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 0047B6B1 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 0047B6B5 mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 0047B6B8 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 0047B6BC mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0047B6BF push 0x00
    c.ecx = c.esp + 0x38u;  // 0047B6C1 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0047B6C5 push ecx
    c.edx = c.esp + 0x70u;  // 0047B6C6 lea edx, [esp+0x70]
    Push(c, c.edx);  // 0047B6CA push edx
    W32(c.esp + 0x48u, c.eax);  // 0047B6CB mov [esp+0x48], eax
    CallAt(c, R32(0x9222F0u), 0x0047B6D5);  // 0047B6CF call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0047B6D5 add esp, 0x14
    c.ecx = c.esp + 0x60u;  // 0047B6D8 lea ecx, [esp+0x60]
    c.ebx = c.eax;  // 0047B6DC mov ebx, eax
    W32(c.esp + 0x58u, c.ebp);  // 0047B6DE mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x0047B6E7);  // 0047B6E2 call 0x0011D640
    Push(c, 0x83AB98u);  // 0047B6E7 push 0x83AB98
    c.ecx = c.esp + 0x64u;  // 0047B6EC lea ecx, [esp+0x64]
    CallAt(c, 0x0011EB50, 0x0047B6F5);  // 0047B6F0 call 0x0011EB50
    c.eax = c.esp + 0x20u;  // 0047B6F5 lea eax, [esp+0x20]
    Push(c, c.esi);  // 0047B6F9 push esi
    Push(c, c.eax);  // 0047B6FA push eax
    W32(c.esp + 0x60u, 0x2u);  // 0047B6FB mov dword ptr [esp+0x60], 0x02
    CallAt(c, R32(0x922B20u), 0x0047B709);  // 0047B703 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0047B709 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 0047B70B mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 0047B70F mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 0047B712 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 0047B716 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0047B719 push 0x00
    c.ecx = c.esp + 0x38u;  // 0047B71B lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0047B71F push ecx
    c.edx = c.esp + 0x70u;  // 0047B720 lea edx, [esp+0x70]
    Push(c, c.edx);  // 0047B724 push edx
    W32(c.esp + 0x48u, c.eax);  // 0047B725 mov [esp+0x48], eax
    CallAt(c, R32(0x9222F0u), 0x0047B72F);  // 0047B729 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0047B72F add esp, 0x14
    c.ebp = c.eax;  // 0047B732 mov ebp, eax
    c.ecx = c.esp + 0x60u;  // 0047B734 lea ecx, [esp+0x60]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 0047B738 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047B745);  // 0047B740 call 0x0011D640
    Push(c, 0x83AB98u);  // 0047B745 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0047B74A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047B753);  // 0047B74E call 0x0011EB50
    c.eax = c.esp + 0x20u;  // 0047B753 lea eax, [esp+0x20]
    Push(c, c.esi);  // 0047B757 push esi
    Push(c, c.eax);  // 0047B758 push eax
    W32(c.esp + 0x60u, 0x3u);  // 0047B759 mov dword ptr [esp+0x60], 0x03
    CallAt(c, R32(0x922B20u), 0x0047B767);  // 0047B761 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0047B767 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 0047B769 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 0047B76D mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 0047B770 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 0047B774 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0047B777 push 0x00
    c.ecx = c.esp + 0x38u;  // 0047B779 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0047B77D push ecx
    c.edx = c.esp + 0x20u;  // 0047B77E lea edx, [esp+0x20]
    Push(c, c.edx);  // 0047B782 push edx
    W32(c.esp + 0x48u, c.eax);  // 0047B783 mov [esp+0x48], eax
    CallAt(c, R32(0x9222F0u), 0x0047B78D);  // 0047B787 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0047B78D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0047B790 lea ecx, [esp+0x10]
    W32(c.esp + 0x60u, c.eax);  // 0047B794 mov [esp+0x60], eax
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 0047B798 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047B7A5);  // 0047B7A0 call 0x0011D640
    c.eax = c.esp + 0x2Cu;  // 0047B7A5 lea eax, [esp+0x2C]
    Push(c, c.esi);  // 0047B7A9 push esi
    Push(c, c.eax);  // 0047B7AA push eax
    CallAt(c, R32(0x922BA0u), 0x0047B7B1);  // 0047B7AB call [0x00922BA0]
    c.edx = R32(c.eax);  // 0047B7B1 mov edx, [eax]
    Push(c, c.ecx);  // 0047B7B3 push ecx
    c.ecx = c.esp;  // 0047B7B4 mov ecx, esp
    W32(c.ecx, c.edx);  // 0047B7B6 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0047B7B8 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0047B7BB mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0047B7BE mov [ecx+0x04], edx
    Push(c, c.edi);  // 0047B7C1 push edi
    W32(c.ecx + 0x8u, c.eax);  // 0047B7C2 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0047B7CB);  // 0047B7C5 call [0x00922BA4]
    c.ecx = c.esp + 0x3Cu;  // 0047B7CB lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 0047B7CF push esi
    Push(c, c.ecx);  // 0047B7D0 push ecx
    CallAt(c, R32(0x922BA0u), 0x0047B7D7);  // 0047B7D1 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0047B7D7 mov ecx, [eax]
    c.esp = c.esp + 0xCu;  // 0047B7D9 add esp, 0x0C
    c.edx = c.esp;  // 0047B7DC mov edx, esp
    W32(c.edx, c.ecx);  // 0047B7DE mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0047B7E0 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0047B7E3 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 0047B7E6 mov [edx+0x04], ecx
    Push(c, c.ebx);  // 0047B7E9 push ebx
    W32(c.edx + 0x8u, c.eax);  // 0047B7EA mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0047B7F3);  // 0047B7ED call [0x00922BA4]
    c.ecx = c.esp + 0x3Cu;  // 0047B7F3 lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 0047B7F7 push esi
    Push(c, c.ecx);  // 0047B7F8 push ecx
    CallAt(c, R32(0x922BA0u), 0x0047B7FF);  // 0047B7F9 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0047B7FF mov ecx, [eax]
    c.esp = c.esp + 0xCu;  // 0047B801 add esp, 0x0C
    c.edx = c.esp;  // 0047B804 mov edx, esp
    W32(c.edx, c.ecx);  // 0047B806 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0047B808 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0047B80B mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 0047B80E mov [edx+0x04], ecx
    Push(c, c.ebp);  // 0047B811 push ebp
    W32(c.edx + 0x8u, c.eax);  // 0047B812 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0047B81B);  // 0047B815 call [0x00922BA4]
    c.ecx = c.esp + 0x3Cu;  // 0047B81B lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 0047B81F push esi
    Push(c, c.ecx);  // 0047B820 push ecx
    CallAt(c, R32(0x922BA0u), 0x0047B827);  // 0047B821 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0047B827 mov ecx, [eax]
    c.esp = c.esp + 0xCu;  // 0047B829 add esp, 0x0C
    c.edx = c.esp;  // 0047B82C mov edx, esp
    W32(c.edx, c.ecx);  // 0047B82E mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0047B830 mov ecx, [eax+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 0047B833 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x6Cu);  // 0047B836 mov ecx, [esp+0x6C]
    c.eax = R32(c.eax + 0x8u);  // 0047B83A mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0047B83D push ecx
    W32(c.edx + 0x8u, c.eax);  // 0047B83E mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0047B847);  // 0047B841 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0047B847 add esp, 0x10
    Push(c, 0x7FA360u);  // 0047B84A push 0x7FA360
    c.ecx = c.esp + 0x14u;  // 0047B84F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047B858);  // 0047B853 call 0x0011EB50
    Push(c, 0x0u);  // 0047B858 push 0x00
    c.edx = c.esp + 0x14u;  // 0047B85A lea edx, [esp+0x14]
    Push(c, c.edx);  // 0047B85E push edx
    Push(c, c.edi);  // 0047B85F push edi
    W32(c.esp + 0x64u, 0x4u);  // 0047B860 mov dword ptr [esp+0x64], 0x04
    CallAt(c, R32(0x922548u), 0x0047B86E);  // 0047B868 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0047B86E add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0047B871 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 0047B875 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047B882);  // 0047B87D call 0x0011D640
    Push(c, 0x7FA34Cu);  // 0047B882 push 0x7FA34C
    c.ecx = c.esp + 0x14u;  // 0047B887 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047B890);  // 0047B88B call 0x0011EB50
    Push(c, 0x0u);  // 0047B890 push 0x00
    c.eax = c.esp + 0x14u;  // 0047B892 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0047B896 push eax
    Push(c, c.ebx);  // 0047B897 push ebx
    W32(c.esp + 0x64u, 0x5u);  // 0047B898 mov dword ptr [esp+0x64], 0x05
    CallAt(c, R32(0x922548u), 0x0047B8A6);  // 0047B8A0 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0047B8A6 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0047B8A9 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 0047B8AD mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047B8BA);  // 0047B8B5 call 0x0011D640
    Push(c, 0x7FA338u);  // 0047B8BA push 0x7FA338
    c.ecx = c.esp + 0x14u;  // 0047B8BF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047B8C8);  // 0047B8C3 call 0x0011EB50
    Push(c, 0x0u);  // 0047B8C8 push 0x00
    c.ecx = c.esp + 0x14u;  // 0047B8CA lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0047B8CE push ecx
    Push(c, c.ebp);  // 0047B8CF push ebp
    W32(c.esp + 0x64u, 0x6u);  // 0047B8D0 mov dword ptr [esp+0x64], 0x06
    CallAt(c, R32(0x922548u), 0x0047B8DE);  // 0047B8D8 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0047B8DE add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0047B8E1 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 0047B8E5 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047B8F2);  // 0047B8ED call 0x0011D640
    Push(c, 0x7FA328u);  // 0047B8F2 push 0x7FA328
    c.ecx = c.esp + 0x14u;  // 0047B8F7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047B900);  // 0047B8FB call 0x0011EB50
    c.eax = R32(c.esp + 0x60u);  // 0047B900 mov eax, [esp+0x60]
    Push(c, 0x0u);  // 0047B904 push 0x00
    c.edx = c.esp + 0x14u;  // 0047B906 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0047B90A push edx
    Push(c, c.eax);  // 0047B90B push eax
    W32(c.esp + 0x64u, 0x7u);  // 0047B90C mov dword ptr [esp+0x64], 0x07
    CallAt(c, R32(0x922548u), 0x0047B91A);  // 0047B914 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0047B91A add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0047B91D lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 0047B921 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047B92E);  // 0047B929 call 0x0011D640
    Push(c, 0x1u);  // 0047B92E push 0x01
    Push(c, c.edi);  // 0047B930 push edi
    CallAt(c, R32(0x922560u), 0x0047B937);  // 0047B931 call [0x00922560]
    Push(c, 0x1u);  // 0047B937 push 0x01
    Push(c, c.ebx);  // 0047B939 push ebx
    CallAt(c, R32(0x922560u), 0x0047B940);  // 0047B93A call [0x00922560]
    Push(c, 0x1u);  // 0047B940 push 0x01
    Push(c, c.ebx);  // 0047B942 push ebx
    CallAt(c, R32(0x922560u), 0x0047B949);  // 0047B943 call [0x00922560]
    Push(c, 0x1u);  // 0047B949 push 0x01
    Push(c, c.ebp);  // 0047B94B push ebp
    CallAt(c, R32(0x922560u), 0x0047B952);  // 0047B94C call [0x00922560]
    Push(c, 0xCu);  // 0047B952 push 0x0C
    CallAt(c, R32(0x922928u), 0x0047B95A);  // 0047B954 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 0047B95A add esp, 0x24
    if (c.eax != 0) {  // 0047B95F jz 0x0047B973
        W32(c.eax, 0x7F5BA0u);  // 0047B961 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4671E0u);  // 0047B967 mov dword ptr [eax+0x04], 0x4671E0
        W32(c.eax + 0x8u, c.edi);  // 0047B96E mov [eax+0x08], edi
        goto loc_0047B975;  // 0047B971 jmp 0x0047B975
    }
    c.eax = 0u;  // 0047B973 xor eax, eax
loc_0047B975:
    Push(c, 0x0u);  // 0047B975 push 0x00
    Push(c, c.eax);  // 0047B977 push eax
    Push(c, c.edi);  // 0047B978 push edi
    Push(c, 0x0u);  // 0047B979 push 0x00
    Push(c, 0x0u);  // 0047B97B push 0x00
    Push(c, 0x0u);  // 0047B97D push 0x00
    CallAt(c, R32(0x92216Cu), 0x0047B985);  // 0047B97F call [0x0092216C]
    Push(c, 0xCu);  // 0047B985 push 0x0C
    CallAt(c, R32(0x922928u), 0x0047B98D);  // 0047B987 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0047B98D add esp, 0x1C
    if (c.eax != 0) {  // 0047B992 jz 0x0047B9A6
        W32(c.eax, 0x7F5BA0u);  // 0047B994 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4671E0u);  // 0047B99A mov dword ptr [eax+0x04], 0x4671E0
        W32(c.eax + 0x8u, c.ebx);  // 0047B9A1 mov [eax+0x08], ebx
        goto loc_0047B9A8;  // 0047B9A4 jmp 0x0047B9A8
    }
    c.eax = 0u;  // 0047B9A6 xor eax, eax
loc_0047B9A8:
    Push(c, 0x0u);  // 0047B9A8 push 0x00
    Push(c, c.eax);  // 0047B9AA push eax
    Push(c, c.ebx);  // 0047B9AB push ebx
    Push(c, 0x0u);  // 0047B9AC push 0x00
    Push(c, 0x0u);  // 0047B9AE push 0x00
    Push(c, 0x0u);  // 0047B9B0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0047B9B8);  // 0047B9B2 call [0x0092216C]
    Push(c, 0xCu);  // 0047B9B8 push 0x0C
    CallAt(c, R32(0x922928u), 0x0047B9C0);  // 0047B9BA call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0047B9C0 add esp, 0x1C
    if (c.eax != 0) {  // 0047B9C5 jz 0x0047B9D9
        W32(c.eax, 0x7F5BA0u);  // 0047B9C7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4671E0u);  // 0047B9CD mov dword ptr [eax+0x04], 0x4671E0
        W32(c.eax + 0x8u, c.ebp);  // 0047B9D4 mov [eax+0x08], ebp
        goto loc_0047B9DB;  // 0047B9D7 jmp 0x0047B9DB
    }
    c.eax = 0u;  // 0047B9D9 xor eax, eax
loc_0047B9DB:
    Push(c, 0x0u);  // 0047B9DB push 0x00
    Push(c, c.eax);  // 0047B9DD push eax
    Push(c, c.ebp);  // 0047B9DE push ebp
    Push(c, 0x0u);  // 0047B9DF push 0x00
    Push(c, 0x0u);  // 0047B9E1 push 0x00
    Push(c, 0x0u);  // 0047B9E3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0047B9EB);  // 0047B9E5 call [0x0092216C]
    Push(c, 0xCu);  // 0047B9EB push 0x0C
    CallAt(c, R32(0x922928u), 0x0047B9F3);  // 0047B9ED call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0047B9F3 add esp, 0x1C
    if (c.eax != 0) {  // 0047B9F8 jz 0x0047BA10
        c.ecx = R32(c.esp + 0x60u);  // 0047B9FA mov ecx, [esp+0x60]
        W32(c.eax, 0x7F5BA0u);  // 0047B9FE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4671E0u);  // 0047BA04 mov dword ptr [eax+0x04], 0x4671E0
        W32(c.eax + 0x8u, c.ecx);  // 0047BA0B mov [eax+0x08], ecx
        goto loc_0047BA12;  // 0047BA0E jmp 0x0047BA12
    }
    c.eax = 0u;  // 0047BA10 xor eax, eax
loc_0047BA12:
    c.edx = R32(c.esp + 0x60u);  // 0047BA12 mov edx, [esp+0x60]
    Push(c, 0x0u);  // 0047BA16 push 0x00
    Push(c, c.eax);  // 0047BA18 push eax
    Push(c, c.edx);  // 0047BA19 push edx
    Push(c, 0x0u);  // 0047BA1A push 0x00
    Push(c, 0x0u);  // 0047BA1C push 0x00
    Push(c, 0x0u);  // 0047BA1E push 0x00
    CallAt(c, R32(0x92216Cu), 0x0047BA26);  // 0047BA20 call [0x0092216C]
    Push(c, c.edi);  // 0047BA26 push edi
    Push(c, c.ebx);  // 0047BA27 push ebx
    CallAt(c, R32(0x9224FCu), 0x0047BA2E);  // 0047BA28 call [0x009224FC]
    Push(c, c.edi);  // 0047BA2E push edi
    Push(c, c.ebp);  // 0047BA2F push ebp
    CallAt(c, R32(0x9224FCu), 0x0047BA36);  // 0047BA30 call [0x009224FC]
    c.eax = R32(c.esp + 0x88u);  // 0047BA36 mov eax, [esp+0x88]
    Push(c, c.edi);  // 0047BA3D push edi
    Push(c, c.eax);  // 0047BA3E push eax
    CallAt(c, R32(0x9224FCu), 0x0047BA45);  // 0047BA3F call [0x009224FC]
    c.esp = c.esp + 0x30u;  // 0047BA45 add esp, 0x30
    Push(c, 0x7F6A48u);  // 0047BA48 push 0x7F6A48
    c.ecx = c.esp + 0x14u;  // 0047BA4D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047BA56);  // 0047BA51 call 0x0011EB50
    Push(c, 0x0u);  // 0047BA56 push 0x00
    Push(c, 0x0u);  // 0047BA58 push 0x00
    Push(c, 0x0u);  // 0047BA5A push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0047BA5C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0047BA60 push ecx
    Push(c, c.edi);  // 0047BA61 push edi
    W32(c.esp + 0x6Cu, 0x8u);  // 0047BA62 mov dword ptr [esp+0x6C], 0x08
    CallAt(c, R32(0x9221DCu), 0x0047BA70);  // 0047BA6A call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0047BA70 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0047BA73 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 0047BA77 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047BA84);  // 0047BA7F call 0x0011D640
    Push(c, 0x7FA2F8u);  // 0047BA84 push 0x7FA2F8
    c.ecx = c.esp + 0x14u;  // 0047BA89 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047BA92);  // 0047BA8D call 0x0011EB50
    Push(c, 0x0u);  // 0047BA92 push 0x00
    Push(c, 0x0u);  // 0047BA94 push 0x00
    Push(c, 0x0u);  // 0047BA96 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0047BA98 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0047BA9C push edx
    Push(c, c.edi);  // 0047BA9D push edi
    W32(c.esp + 0x6Cu, 0x9u);  // 0047BA9E mov dword ptr [esp+0x6C], 0x09
    CallAt(c, R32(0x9221DCu), 0x0047BAAC);  // 0047BAA6 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0047BAAC add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0047BAAF lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 0047BAB3 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047BAC0);  // 0047BABB call 0x0011D640
    Push(c, 0x0u);  // 0047BAC0 push 0x00
    Push(c, c.esi);  // 0047BAC2 push esi
    CallAt(c, R32(0x922560u), 0x0047BAC9);  // 0047BAC3 call [0x00922560]
    c.esp = c.esp + 0x4u;  // 0047BAC9 add esp, 0x04
    c.eax = c.esp;  // 0047BACC mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0047BACE mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0047BAD2 mov [eax], esi
    CallAt(c, 0x0012BE10, 0x0047BAD9);  // 0047BAD4 call 0x0012BE10
    c.eax = R32(c.eax);  // 0047BAD9 mov eax, [eax]
    c.ecx = 0u;  // 0047BADB xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0047BADD add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0047BAE2 setnle cl
    c.eax = c.ecx;  // 0047BAE5 mov eax, ecx
    if (c.eax == 0) goto loc_0047BB61;  // 0047BAE9 jz 0x0047BB61
    Push(c, c.ecx);  // 0047BAEB push ecx
    c.eax = c.esp;  // 0047BAEC mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0047BAEE mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0047BAF2 mov [eax], esi
    CallAt(c, 0x001469C0, 0x0047BAF9);  // 0047BAF4 call 0x001469C0
    c.ecx = R32(c.eax + 0x8u);  // 0047BAF9 mov ecx, [eax+0x08]
    c.esp = c.esp + 0x4u;  // 0047BAFC add esp, 0x04
    ua = c.ecx;
    W32(c.esp + 0x10u, c.eax);  // 0047BB01 mov [esp+0x10], eax
    if (int32_t(ua) != 0) {  // 0047BB05 jbe 0x0047BB0B
        c.eax = R32(c.eax);  // 0047BB07 mov eax, [eax]
        goto loc_0047BB1C;  // 0047BB09 jmp 0x0047BB1C
    }
    Push(c, 0x4u);  // 0047BB0B push 0x04
    Push(c, 0x1u);  // 0047BB0D push 0x01
    c.ecx = c.eax;  // 0047BB0F mov ecx, eax
    CallAt(c, 0x00015A90, 0x0047BB16);  // 0047BB11 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 0047BB16 mov edx, [esp+0x10]
    c.eax = R32(c.edx);  // 0047BB1A mov eax, [edx]
loc_0047BB1C:
    c.eax = R32(c.eax);  // 0047BB1C mov eax, [eax]
    Push(c, c.eax);  // 0047BB1E push eax
    CallAt(c, R32(0x922568u), 0x0047BB25);  // 0047BB1F call [0x00922568]
    c.eax = c.esp;  // 0047BB25 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0047BB27 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0047BB2B mov [eax], esi
    CallAt(c, 0x001469C0, 0x0047BB32);  // 0047BB2D call 0x001469C0
    c.ecx = R32(c.eax + 0x8u);  // 0047BB32 mov ecx, [eax+0x08]
    c.esp = c.esp + 0x4u;  // 0047BB35 add esp, 0x04
    ua = c.ecx; ub = 0x1u;
    W32(c.esp + 0x10u, c.eax);  // 0047BB3B mov [esp+0x10], eax
    if (ua <= ub) {  // 0047BB3F jnbe 0x0047BB50
        Push(c, 0x5u);  // 0047BB41 push 0x05
        Push(c, 0x2u);  // 0047BB43 push 0x02
        c.ecx = c.eax;  // 0047BB45 mov ecx, eax
        CallAt(c, 0x00015A90, 0x0047BB4C);  // 0047BB47 call 0x00015A90
        c.eax = R32(c.esp + 0x10u);  // 0047BB4C mov eax, [esp+0x10]
    }
    c.eax = R32(c.eax);  // 0047BB50 mov eax, [eax]
    c.eax = c.eax + 0x4u;  // 0047BB52 add eax, 0x04
    c.eax = R32(c.eax);  // 0047BB55 mov eax, [eax]
    Push(c, c.eax);  // 0047BB57 push eax
    CallAt(c, R32(0x922568u), 0x0047BB5E);  // 0047BB58 call [0x00922568]
    c.esp = c.esp + 0x4u;  // 0047BB5E add esp, 0x04
loc_0047BB61:
    c.ecx = c.esp + 0x38u;  // 0047BB61 lea ecx, [esp+0x38]
    Push(c, c.esi);  // 0047BB65 push esi
    Push(c, c.ecx);  // 0047BB66 push ecx
    CallAt(c, R32(0x922BA0u), 0x0047BB6D);  // 0047BB67 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0047BB6D mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0047BB6F movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x34u, c.edx);  // 0047BB77 mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 0047BB7B mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 0047BB7E mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 0047BB82 mov edx, [eax+0x08]
    c.eax = c.esp + 0x34u;  // 0047BB85 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0047BB89 push eax
    c.ecx = c.esp + 0x2Cu;  // 0047BB8A lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0047BB8E push ecx
    W32(c.esp + 0x44u, c.edx);  // 0047BB8F mov [esp+0x44], edx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0047BB93 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0047BB99 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0047BB9F movss [esp+0x38], xmm0
    CallAt(c, R32(0x922290u), 0x0047BBAB);  // 0047BBA5 call [0x00922290]
    Push(c, 0x64u);  // 0047BBAB push 0x64
    CallAt(c, R32(0x92222Cu), 0x0047BBB3);  // 0047BBAD call [0x0092222C]
    Push(c, 0x64u);  // 0047BBB3 push 0x64
    W32(c.esp + 0x30u, c.eax);  // 0047BBB5 mov [esp+0x30], eax
    CallAt(c, R32(0x92222Cu), 0x0047BBBF);  // 0047BBB9 call [0x0092222C]
    Push(c, 0x64u);  // 0047BBBF push 0x64
    W32(c.esp + 0x38u, c.eax);  // 0047BBC1 mov [esp+0x38], eax
    CallAt(c, R32(0x92222Cu), 0x0047BBCB);  // 0047BBC5 call [0x0092222C]
    Push(c, 0x41F00000u);  // 0047BBCB push 0x41F00000
    CallAt(c, R32(0x922230u), 0x0047BBD6);  // 0047BBD0 call [0x00922230]
    FstpF(c, c.esp + 0x34u);  // 0047BBD6 fstp [esp+0x34]
    Push(c, 0x41200000u);  // 0047BBDA push 0x41200000
    CallAt(c, R32(0x922230u), 0x0047BBE5);  // 0047BBDF call [0x00922230]
    FstpF(c, c.esp + 0x34u);  // 0047BBE5 fstp [esp+0x34]
    Push(c, 0x43340000u);  // 0047BBE9 push 0x43340000
    CallAt(c, R32(0x922230u), 0x0047BBF4);  // 0047BBEE call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0047BBF4 fsub [0x0083EB64]
    x87_push(c, double(F(c.esp + 0x38u)));  // 0047BBFA fld [esp+0x38]
    Push(c, c.esi);  // 0047BBFE push esi
    { uint32_t ea = (uint32_t)(0x83ECE8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0047BBFF fadd [0x0083ECE8]
    FstpF(c, c.esp + 0x58u);  // 0047BC05 fstp [esp+0x58]
    x87_push(c, double(F(c.esp + 0x40u)));  // 0047BC09 fld [esp+0x40]
    { uint32_t ea = (uint32_t)(0x83EF10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0047BC0D fsub [0x0083EF10]
    FstpF(c, c.esp + 0x5Cu);  // 0047BC13 fstp [esp+0x5C]
    FstpF(c, c.esp + 0x60u);  // 0047BC17 fstp [esp+0x60]
    CallAt(c, R32(0x922B38u), 0x0047BC21);  // 0047BC1B call [0x00922B38]
    Push(c, 0x40A00000u);  // 0047BC21 push 0x40A00000
    FstpF(c, c.esp + 0x40u);  // 0047BC26 fstp [esp+0x40]
    Push(c, 0x3DCCCCCDu);  // 0047BC2A push 0x3DCCCCCD
    CallAt(c, R32(0x922238u), 0x0047BC35);  // 0047BC2F call [0x00922238]
    c.edx = c.esp + 0x6Cu;  // 0047BC35 lea edx, [esp+0x6C]
    Push(c, c.esi);  // 0047BC39 push esi
    FstpF(c, c.esp + 0x4Cu);  // 0047BC3A fstp [esp+0x4C]
    Push(c, c.edx);  // 0047BC3E push edx
    CallAt(c, R32(0x922BA0u), 0x0047BC45);  // 0047BC3F call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0047BC45 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0047BC47 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0047BC4A mov eax, [eax+0x08]
    W32(c.esp + 0x5Cu, c.ecx);  // 0047BC4D mov [esp+0x5C], ecx
    LoadSS(c, 2, R32(c.esp + 0x5Cu));  // 0047BC51 movss xmm2, dword ptr [esp+0x5C]
    W32(c.esp + 0x60u, c.edx);  // 0047BC57 mov [esp+0x60], edx
    c.edx = R32(c.esp + 0x68u);  // 0047BC5B mov edx, [esp+0x68]
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 0047BC5F movss xmm0, dword ptr [esp+0x60]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x50u);  // 0047BC65 subss xmm0, [esp+0x50]
    c.esp = c.esp + 0x30u;  // 0047BC6B add esp, 0x30
    W32(c.esp + 0x34u, c.eax);  // 0047BC6E mov [esp+0x34], eax
    c.eax = R32(c.esp + 0x3Cu);  // 0047BC72 mov eax, [esp+0x3C]
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 0047BC76 movss xmm1, dword ptr [esp+0x34]
    c.ecx = c.esp;  // 0047BC7C mov ecx, esp
    W32(c.ecx, c.edx);  // 0047BC7E mov [ecx], edx
    c.edx = R32(c.esp + 0x40u);  // 0047BC80 mov edx, [esp+0x40]
    W32(c.ecx + 0x4u, c.eax);  // 0047BC84 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x1Cu);  // 0047BC87 mov eax, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 0047BC8B movss [esp+0x2C], xmm2
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0047BC91 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 0047BC97 movss [esp+0x34], xmm1
    W32(c.ecx + 0x8u, c.edx);  // 0047BC9D mov [ecx+0x08], edx
    Push(c, c.eax);  // 0047BCA0 push eax
    c.edx = R32(c.esp + 0x30u);  // 0047BCA1 mov edx, [esp+0x30]
    c.eax = R32(c.esp + 0x34u);  // 0047BCA5 mov eax, [esp+0x34]
    c.esp = c.esp - 0xCu;  // 0047BCA9 sub esp, 0x0C
    c.ecx = c.esp;  // 0047BCAC mov ecx, esp
    W32(c.ecx, c.edx);  // 0047BCAE mov [ecx], edx
    c.edx = R32(c.esp + 0x44u);  // 0047BCB0 mov edx, [esp+0x44]
    W32(c.ecx + 0x4u, c.eax);  // 0047BCB4 mov [ecx+0x04], eax
    Push(c, c.ecx);  // 0047BCB7 push ecx
    c.eax = c.esp;  // 0047BCB8 mov eax, esp
    W32(c.ecx + 0x8u, c.edx);  // 0047BCBA mov [ecx+0x08], edx
    W32(c.esp + 0x34u, c.esp);  // 0047BCBD mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 0047BCC1 mov [eax], edi
    CallAt(c, 0x004670D0, 0x0047BCC8);  // 0047BCC3 call 0x004670D0
    c.edx = R32(c.esp + 0x38u);  // 0047BCC8 mov edx, [esp+0x38]
    c.eax = 0u;  // 0047BCCC xor eax, eax
    c.esp = c.esp + 0x20u;  // 0047BCCE add esp, 0x20
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(0x1Eu)) ? 1u : 0u);  // 0047BCD4 setnle al
    if (c.eax != 0) {  // 0047BCD9 jz 0x0047BDEC
        Push(c, c.ebx);  // 0047BCDF push ebx
        CallAt(c, R32(0x92250Cu), 0x0047BCE6);  // 0047BCE0 call [0x0092250C]
        Push(c, 0x43340000u);  // 0047BCE6 push 0x43340000
        CallAt(c, R32(0x922230u), 0x0047BCF1);  // 0047BCEB call [0x00922230]
        FstpF(c, c.esp + 0x1Cu);  // 0047BCF1 fstp [esp+0x1C]
        Push(c, 0x42200000u);  // 0047BCF5 push 0x42200000
        CallAt(c, R32(0x922230u), 0x0047BD00);  // 0047BCFA call [0x00922230]
        FstpF(c, c.esp + 0x24u);  // 0047BD00 fstp [esp+0x24]
        Push(c, 0x43340000u);  // 0047BD04 push 0x43340000
        CallAt(c, R32(0x922230u), 0x0047BD0F);  // 0047BD09 call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83EB64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0047BD0F fsub [0x0083EB64]
        x87_push(c, double(F(c.esp + 0x28u)));  // 0047BD15 fld [esp+0x28]
        Push(c, c.esi);  // 0047BD19 push esi
        { uint32_t ea = (uint32_t)(0x83EB5Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0047BD1A fsub [0x0083EB5C]
        FstpF(c, c.esp + 0x34u);  // 0047BD20 fstp [esp+0x34]
        x87_push(c, double(F(c.esp + 0x28u)));  // 0047BD24 fld [esp+0x28]
        { uint32_t ea = (uint32_t)(0x83EB64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0047BD28 fsub [0x0083EB64]
        FstpF(c, c.esp + 0x38u);  // 0047BD2E fstp [esp+0x38]
        FstpF(c, c.esp + 0x3Cu);  // 0047BD32 fstp [esp+0x3C]
        CallAt(c, R32(0x922B38u), 0x0047BD3C);  // 0047BD36 call [0x00922B38]
        { uint32_t ea = (uint32_t)(0x83EC18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0047BD3C fmul [0x0083EC18]
        Push(c, 0x41A00000u);  // 0047BD42 push 0x41A00000
        Push(c, 0x40A00000u);  // 0047BD47 push 0x40A00000
        FstpF(c, c.esp + 0x30u);  // 0047BD4C fstp [esp+0x30]
        CallAt(c, R32(0x922238u), 0x0047BD56);  // 0047BD50 call [0x00922238]
        c.eax = c.esp + 0x54u;  // 0047BD56 lea eax, [esp+0x54]
        Push(c, c.esi);  // 0047BD5A push esi
        FstpF(c, c.esp + 0x38u);  // 0047BD5B fstp [esp+0x38]
        Push(c, c.eax);  // 0047BD5F push eax
        CallAt(c, R32(0x922BA0u), 0x0047BD66);  // 0047BD60 call [0x00922BA0]
        c.ecx = R32(c.eax);  // 0047BD66 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 0047BD68 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0047BD6B mov eax, [eax+0x08]
        W32(c.esp + 0x50u, c.ecx);  // 0047BD6E mov [esp+0x50], ecx
        LoadSS(c, 2, R32(c.esp + 0x50u));  // 0047BD72 movss xmm2, dword ptr [esp+0x50]
        W32(c.esp + 0x54u, c.edx);  // 0047BD78 mov [esp+0x54], edx
        c.edx = R32(c.esp + 0x44u);  // 0047BD7C mov edx, [esp+0x44]
        LoadSS(c, 0, R32(c.esp + 0x54u));  // 0047BD80 movss xmm0, dword ptr [esp+0x54]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 0047BD86 addss xmm0, [esp+0x3C]
        W32(c.esp + 0x58u, c.eax);  // 0047BD8C mov [esp+0x58], eax
        c.eax = R32(c.esp + 0x48u);  // 0047BD90 mov eax, [esp+0x48]
        LoadSS(c, 1, R32(c.esp + 0x58u));  // 0047BD94 movss xmm1, dword ptr [esp+0x58]
        c.esp = c.esp + 0x18u;  // 0047BD9A add esp, 0x18
        c.ecx = c.esp;  // 0047BD9D mov ecx, esp
        W32(c.ecx, c.edx);  // 0047BD9F mov [ecx], edx
        c.edx = R32(c.esp + 0x34u);  // 0047BDA1 mov edx, [esp+0x34]
        W32(c.ecx + 0x4u, c.eax);  // 0047BDA5 mov [ecx+0x04], eax
        c.eax = R32(c.esp + 0x20u);  // 0047BDA8 mov eax, [esp+0x20]
        Push(c, c.eax);  // 0047BDAC push eax
        W32(c.ecx + 0x8u, c.edx);  // 0047BDAD mov [ecx+0x08], edx
        c.esp = c.esp - 0xCu;  // 0047BDB0 sub esp, 0x0C
        W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 0047BDB3 movss [esp+0x48], xmm2
        c.edx = R32(c.esp + 0x48u);  // 0047BDB9 mov edx, [esp+0x48]
        c.ecx = c.esp;  // 0047BDBD mov ecx, esp
        W32(c.ecx, c.edx);  // 0047BDBF mov [ecx], edx
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0047BDC1 movss [esp+0x4C], xmm0
        c.eax = R32(c.esp + 0x4Cu);  // 0047BDC7 mov eax, [esp+0x4C]
        W32(c.ecx + 0x4u, c.eax);  // 0047BDCB mov [ecx+0x04], eax
        Push(c, c.ecx);  // 0047BDCE push ecx
        W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 0047BDCF movss [esp+0x54], xmm1
        c.edx = R32(c.esp + 0x54u);  // 0047BDD5 mov edx, [esp+0x54]
        c.eax = c.esp;  // 0047BDD9 mov eax, esp
        W32(c.ecx + 0x8u, c.edx);  // 0047BDDB mov [ecx+0x08], edx
        W32(c.esp + 0x38u, c.esp);  // 0047BDDE mov [esp+0x38], esp
        W32(c.eax, c.ebx);  // 0047BDE2 mov [eax], ebx
        CallAt(c, 0x004670D0, 0x0047BDE9);  // 0047BDE4 call 0x004670D0
        c.esp = c.esp + 0x20u;  // 0047BDE9 add esp, 0x20
    }
    c.edi = R32(c.esp + 0x1Cu);  // 0047BDEC mov edi, [esp+0x1C]
    c.eax = 0u;  // 0047BDF0 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(0x1Eu)) ? 1u : 0u);  // 0047BDF5 setnle al
    if (c.eax != 0) {  // 0047BDFA jz 0x0047BF0D
        Push(c, c.ebp);  // 0047BE00 push ebp
        CallAt(c, R32(0x92250Cu), 0x0047BE07);  // 0047BE01 call [0x0092250C]
        Push(c, 0x43340000u);  // 0047BE07 push 0x43340000
        CallAt(c, R32(0x922230u), 0x0047BE12);  // 0047BE0C call [0x00922230]
        FstpF(c, c.esp + 0x20u);  // 0047BE12 fstp [esp+0x20]
        Push(c, 0x42200000u);  // 0047BE16 push 0x42200000
        CallAt(c, R32(0x922230u), 0x0047BE21);  // 0047BE1B call [0x00922230]
        FstpF(c, c.esp + 0x28u);  // 0047BE21 fstp [esp+0x28]
        Push(c, 0x43340000u);  // 0047BE25 push 0x43340000
        CallAt(c, R32(0x922230u), 0x0047BE30);  // 0047BE2A call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83EB64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0047BE30 fsub [0x0083EB64]
        x87_push(c, double(F(c.esp + 0x2Cu)));  // 0047BE36 fld [esp+0x2C]
        Push(c, c.esi);  // 0047BE3A push esi
        { uint32_t ea = (uint32_t)(0x83EB5Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0047BE3B fadd [0x0083EB5C]
        FstpF(c, c.esp + 0x34u);  // 0047BE41 fstp [esp+0x34]
        x87_push(c, double(F(c.esp + 0x2Cu)));  // 0047BE45 fld [esp+0x2C]
        { uint32_t ea = (uint32_t)(0x83EB64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0047BE49 fsub [0x0083EB64]
        FstpF(c, c.esp + 0x38u);  // 0047BE4F fstp [esp+0x38]
        FstpF(c, c.esp + 0x3Cu);  // 0047BE53 fstp [esp+0x3C]
        CallAt(c, R32(0x922B38u), 0x0047BE5D);  // 0047BE57 call [0x00922B38]
        { uint32_t ea = (uint32_t)(0x83EC18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0047BE5D fmul [0x0083EC18]
        Push(c, 0x41A00000u);  // 0047BE63 push 0x41A00000
        Push(c, 0x40A00000u);  // 0047BE68 push 0x40A00000
        FstpF(c, c.esp + 0x34u);  // 0047BE6D fstp [esp+0x34]
        CallAt(c, R32(0x922238u), 0x0047BE77);  // 0047BE71 call [0x00922238]
        c.eax = c.esp + 0x54u;  // 0047BE77 lea eax, [esp+0x54]
        Push(c, c.esi);  // 0047BE7B push esi
        FstpF(c, c.esp + 0x3Cu);  // 0047BE7C fstp [esp+0x3C]
        Push(c, c.eax);  // 0047BE80 push eax
        CallAt(c, R32(0x922BA0u), 0x0047BE87);  // 0047BE81 call [0x00922BA0]
        c.ecx = R32(c.eax);  // 0047BE87 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 0047BE89 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0047BE8C mov eax, [eax+0x08]
        W32(c.esp + 0x50u, c.ecx);  // 0047BE8F mov [esp+0x50], ecx
        LoadSS(c, 2, R32(c.esp + 0x50u));  // 0047BE93 movss xmm2, dword ptr [esp+0x50]
        W32(c.esp + 0x54u, c.edx);  // 0047BE99 mov [esp+0x54], edx
        c.edx = R32(c.esp + 0x44u);  // 0047BE9D mov edx, [esp+0x44]
        LoadSS(c, 0, R32(c.esp + 0x54u));  // 0047BEA1 movss xmm0, dword ptr [esp+0x54]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);  // 0047BEA7 subss xmm0, [esp+0x40]
        W32(c.esp + 0x58u, c.eax);  // 0047BEAD mov [esp+0x58], eax
        c.eax = R32(c.esp + 0x48u);  // 0047BEB1 mov eax, [esp+0x48]
        LoadSS(c, 1, R32(c.esp + 0x58u));  // 0047BEB5 movss xmm1, dword ptr [esp+0x58]
        c.esp = c.esp + 0x18u;  // 0047BEBB add esp, 0x18
        c.ecx = c.esp;  // 0047BEBE mov ecx, esp
        W32(c.ecx, c.edx);  // 0047BEC0 mov [ecx], edx
        c.edx = R32(c.esp + 0x34u);  // 0047BEC2 mov edx, [esp+0x34]
        W32(c.ecx + 0x4u, c.eax);  // 0047BEC6 mov [ecx+0x04], eax
        c.eax = R32(c.esp + 0x24u);  // 0047BEC9 mov eax, [esp+0x24]
        Push(c, c.eax);  // 0047BECD push eax
        W32(c.ecx + 0x8u, c.edx);  // 0047BECE mov [ecx+0x08], edx
        c.esp = c.esp - 0xCu;  // 0047BED1 sub esp, 0x0C
        W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 0047BED4 movss [esp+0x48], xmm2
        c.edx = R32(c.esp + 0x48u);  // 0047BEDA mov edx, [esp+0x48]
        c.ecx = c.esp;  // 0047BEDE mov ecx, esp
        W32(c.ecx, c.edx);  // 0047BEE0 mov [ecx], edx
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0047BEE2 movss [esp+0x4C], xmm0
        c.eax = R32(c.esp + 0x4Cu);  // 0047BEE8 mov eax, [esp+0x4C]
        W32(c.ecx + 0x4u, c.eax);  // 0047BEEC mov [ecx+0x04], eax
        Push(c, c.ecx);  // 0047BEEF push ecx
        W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 0047BEF0 movss [esp+0x54], xmm1
        c.edx = R32(c.esp + 0x54u);  // 0047BEF6 mov edx, [esp+0x54]
        c.eax = c.esp;  // 0047BEFA mov eax, esp
        W32(c.ecx + 0x8u, c.edx);  // 0047BEFC mov [ecx+0x08], edx
        W32(c.esp + 0x3Cu, c.esp);  // 0047BEFF mov [esp+0x3C], esp
        W32(c.eax, c.ebp);  // 0047BF03 mov [eax], ebp
        CallAt(c, 0x004670D0, 0x0047BF0A);  // 0047BF05 call 0x004670D0
        c.esp = c.esp + 0x20u;  // 0047BF0A add esp, 0x20
    }
    c.eax = 0u;  // 0047BF0D xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(0x32u)) ? 1u : 0u);  // 0047BF12 setnle al
    if (c.eax != 0) {  // 0047BF17 jz 0x0047C031
        c.edi = R32(c.esp + 0x60u);  // 0047BF1D mov edi, [esp+0x60]
        Push(c, c.edi);  // 0047BF21 push edi
        CallAt(c, R32(0x92250Cu), 0x0047BF28);  // 0047BF22 call [0x0092250C]
        Push(c, 0x41F00000u);  // 0047BF28 push 0x41F00000
        CallAt(c, R32(0x922230u), 0x0047BF33);  // 0047BF2D call [0x00922230]
        FstpF(c, c.esp + 0x24u);  // 0047BF33 fstp [esp+0x24]
        Push(c, 0x41200000u);  // 0047BF37 push 0x41200000
        CallAt(c, R32(0x922230u), 0x0047BF42);  // 0047BF3C call [0x00922230]
        FstpF(c, c.esp + 0x6Cu);  // 0047BF42 fstp [esp+0x6C]
        Push(c, 0x43340000u);  // 0047BF46 push 0x43340000
        CallAt(c, R32(0x922230u), 0x0047BF51);  // 0047BF4B call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83EB64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0047BF51 fsub [0x0083EB64]
        x87_push(c, double(F(c.esp + 0x70u)));  // 0047BF57 fld [esp+0x70]
        Push(c, c.esi);  // 0047BF5B push esi
        { uint32_t ea = (uint32_t)(0x83ECE8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0047BF5C fadd [0x0083ECE8]
        FstpF(c, c.esp + 0x34u);  // 0047BF62 fstp [esp+0x34]
        x87_push(c, double(F(c.esp + 0x30u)));  // 0047BF66 fld [esp+0x30]
        { uint32_t ea = (uint32_t)(0x83EF10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0047BF6A fsub [0x0083EF10]
        FstpF(c, c.esp + 0x38u);  // 0047BF70 fstp [esp+0x38]
        FstpF(c, c.esp + 0x3Cu);  // 0047BF74 fstp [esp+0x3C]
        CallAt(c, R32(0x922B38u), 0x0047BF7E);  // 0047BF78 call [0x00922B38]
        Push(c, 0x40A00000u);  // 0047BF7E push 0x40A00000
        FstpF(c, c.esp + 0x34u);  // 0047BF83 fstp [esp+0x34]
        Push(c, 0x3DCCCCCDu);  // 0047BF87 push 0x3DCCCCCD
        CallAt(c, R32(0x922238u), 0x0047BF92);  // 0047BF8C call [0x00922238]
        c.eax = c.esp + 0x60u;  // 0047BF92 lea eax, [esp+0x60]
        Push(c, c.esi);  // 0047BF96 push esi
        FstpF(c, c.esp + 0x80u);  // 0047BF97 fstp [esp+0x80]
        Push(c, c.eax);  // 0047BF9E push eax
        CallAt(c, R32(0x922BA0u), 0x0047BFA5);  // 0047BF9F call [0x00922BA0]
        c.ecx = R32(c.eax);  // 0047BFA5 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 0047BFA7 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0047BFAA mov eax, [eax+0x08]
        W32(c.esp + 0x50u, c.ecx);  // 0047BFAD mov [esp+0x50], ecx
        LoadSS(c, 2, R32(c.esp + 0x50u));  // 0047BFB1 movss xmm2, dword ptr [esp+0x50]
        W32(c.esp + 0x54u, c.edx);  // 0047BFB7 mov [esp+0x54], edx
        c.edx = R32(c.esp + 0x44u);  // 0047BFBB mov edx, [esp+0x44]
        LoadSS(c, 0, R32(c.esp + 0x54u));  // 0047BFBF movss xmm0, dword ptr [esp+0x54]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x84u);  // 0047BFC5 subss xmm0, [esp+0x84]
        W32(c.esp + 0x58u, c.eax);  // 0047BFCE mov [esp+0x58], eax
        c.eax = R32(c.esp + 0x48u);  // 0047BFD2 mov eax, [esp+0x48]
        LoadSS(c, 1, R32(c.esp + 0x58u));  // 0047BFD6 movss xmm1, dword ptr [esp+0x58]
        c.esp = c.esp + 0x18u;  // 0047BFDC add esp, 0x18
        c.ecx = c.esp;  // 0047BFDF mov ecx, esp
        W32(c.ecx, c.edx);  // 0047BFE1 mov [ecx], edx
        c.edx = R32(c.esp + 0x34u);  // 0047BFE3 mov edx, [esp+0x34]
        W32(c.ecx + 0x4u, c.eax);  // 0047BFE7 mov [ecx+0x04], eax
        c.eax = R32(c.esp + 0x28u);  // 0047BFEA mov eax, [esp+0x28]
        Push(c, c.eax);  // 0047BFEE push eax
        W32(c.ecx + 0x8u, c.edx);  // 0047BFEF mov [ecx+0x08], edx
        c.esp = c.esp - 0xCu;  // 0047BFF2 sub esp, 0x0C
        W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 0047BFF5 movss [esp+0x48], xmm2
        c.edx = R32(c.esp + 0x48u);  // 0047BFFB mov edx, [esp+0x48]
        c.ecx = c.esp;  // 0047BFFF mov ecx, esp
        W32(c.ecx, c.edx);  // 0047C001 mov [ecx], edx
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0047C003 movss [esp+0x4C], xmm0
        c.eax = R32(c.esp + 0x4Cu);  // 0047C009 mov eax, [esp+0x4C]
        W32(c.ecx + 0x4u, c.eax);  // 0047C00D mov [ecx+0x04], eax
        Push(c, c.ecx);  // 0047C010 push ecx
        W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 0047C011 movss [esp+0x54], xmm1
        c.edx = R32(c.esp + 0x54u);  // 0047C017 mov edx, [esp+0x54]
        c.eax = c.esp;  // 0047C01B mov eax, esp
        W32(c.ecx + 0x8u, c.edx);  // 0047C01D mov [ecx+0x08], edx
        W32(c.esp + 0x80u, c.esp);  // 0047C020 mov [esp+0x80], esp
        W32(c.eax, c.edi);  // 0047C027 mov [eax], edi
        CallAt(c, 0x004670D0, 0x0047C02E);  // 0047C029 call 0x004670D0
        c.esp = c.esp + 0x20u;  // 0047C02E add esp, 0x20
    }
    c.ecx = R32(c.esp + 0x50u);  // 0047C031 mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 0047C035 pop edi
    c.esi = Pop(c);  // 0047C036 pop esi
    c.ebp = Pop(c);  // 0047C037 pop ebp
    W32(c.fs_base, c.ecx);  // 0047C038 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0047C03F pop ebx
    c.esp = c.esp + 0x4Cu;  // 0047C040 add esp, 0x4C
    return Ret(c);  // 0047C043 ret
}

// BroLvl_oran_FlakEntriesThreadsTail (0048BC55): a piece of FUN_0048bbb0 (+0xA5); calls BroLvl_oran_ReserveEntries24, Scr_Free, Vector24_At_ORAN, DynArray_ReserveIntNeg1_PROLOGUE, BroLvl_oran_StartThread489870_Default, ScrField_1E04C0EB_ORAN, ScrField_16257847_ORAN, ScrField_19C98AF3_ORAN, ScrString_AppendInt, ScrIface_Jump9E8, ScriptKeyTable_GetString, ScriptString_Assign, ScriptString_Release, Scr_AddThreadImport, DynArray_Resize, BroLvl_prologue_DynArray_At_Resize, ScrField_C4DEF844_ORAN, ScrIface_Call238, BroLvl_prologue_DynArrayIntNeg1_At, BroLvl_oran_StartThread489870, BroLvl_oran_GetEntKeyD5C6FAD0; the script interface's 0x922214, 0x922210, 0x922928, 0x92216C, 0x922238; a loop
void BroLvl_oran_FlakEntriesThreadsTail(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 0048BC55 lea esp, [esp]
    c.esp = c.esp;  // 0048BC5C lea esp, [esp]
loc_0048BC60:
    c.eax = R32(c.ecx + 0x8A8u);  // 0048BC60 mov eax, [ecx+0x8A8]
    ua = c.edi; ub = c.eax;
    c.ebx = c.ecx + 0x8A0u;  // 0048BC68 lea ebx, [ecx+0x8A0]
    if (ua >= ub) {  // 0048BC6E jb 0x0048BC82
        c.eax = c.esi + 0x3u;  // 0048BC70 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0048BC73 push eax
        Push(c, c.esi);  // 0048BC74 push esi
        c.ecx = c.ebx;  // 0048BC75 mov ecx, ebx
        CallAt(c, 0x004B1AD0, 0x0048BC7C);  // 0048BC77 call 0x004B1AD0
        c.ecx = R32(0x921D04u);  // 0048BC7C mov ecx, [0x00921D04]
    }
    c.eax = R32(c.ebx);  // 0048BC82 mov eax, [ebx]
    c.edx = R32(0x8C6240u);  // 0048BC84 mov edx, [0x008C6240]
    c.ebx = R32(c.esp + 0x10u);  // 0048BC8A mov ebx, [esp+0x10]
    c.eax = c.eax + c.ebp;  // 0048BC8E add eax, ebp
    c.eax = R32(c.eax + 0x10u);  // 0048BC90 mov eax, [eax+0x10]
    c.eax = c.eax + c.edx;  // 0048BC93 add eax, edx
    c.edx = 0u;  // 0048BC95 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ebx) < int32_t(c.eax)) ? 1u : 0u);  // 0048BC99 setl dl
    c.eax = c.edx;  // 0048BC9C mov eax, edx
    if (c.eax == 0) {  // 0048BCA0 jnz 0x0048BD64
        c.eax = R32(c.ecx + 0x8A8u);  // 0048BCA6 mov eax, [ecx+0x8A8]
        ua = c.edi; ub = c.eax;
        c.ebx = c.ecx + 0x8A0u;  // 0048BCAE lea ebx, [ecx+0x8A0]
        if (ua >= ub) {  // 0048BCB4 jb 0x0048BCC8
            c.eax = c.esi + 0x3u;  // 0048BCB6 lea eax, [esi+0x03]
            Push(c, c.eax);  // 0048BCB9 push eax
            Push(c, c.esi);  // 0048BCBA push esi
            c.ecx = c.ebx;  // 0048BCBB mov ecx, ebx
            CallAt(c, 0x004B1AD0, 0x0048BCC2);  // 0048BCBD call 0x004B1AD0
            c.ecx = R32(0x921D04u);  // 0048BCC2 mov ecx, [0x00921D04]
        }
        c.eax = R32(c.ebx);  // 0048BCC8 mov eax, [ebx]
        SetLow8(c.edx, uint32_t(R8(c.esp + 0x44u)));  // 0048BCCA mov dl, byte ptr [esp+0x44]
        SetLow8(c.ebx, uint32_t(R8(c.eax + c.ebp * 1 + 0xCu)));  // 0048BCCE mov bl, byte ptr [eax+ebp*1+0x0C]
        c.eax = c.eax + c.ebp;  // 0048BCD2 add eax, ebp
        if ((c.ebx & 0xFF) != (c.edx & 0xFF)) {  // 0048BCD6 jz 0x0048BD1E
            c.eax = R32(c.ecx + 0x8A8u);  // 0048BCD8 mov eax, [ecx+0x8A8]
            ua = c.edi; ub = c.eax;
            c.ebx = c.ecx + 0x8A0u;  // 0048BCE0 lea ebx, [ecx+0x8A0]
            if (ua >= ub) {  // 0048BCE6 jb 0x0048BCFA
                c.eax = c.esi + 0x3u;  // 0048BCE8 lea eax, [esi+0x03]
                Push(c, c.eax);  // 0048BCEB push eax
                Push(c, c.esi);  // 0048BCEC push esi
                c.ecx = c.ebx;  // 0048BCED mov ecx, ebx
                CallAt(c, 0x004B1AD0, 0x0048BCF4);  // 0048BCEF call 0x004B1AD0
                c.ecx = R32(0x921D04u);  // 0048BCF4 mov ecx, [0x00921D04]
            }
            c.eax = R32(c.ebx);  // 0048BCFA mov eax, [ebx]
            c.edx = R32(0x8C6244u);  // 0048BCFC mov edx, [0x008C6244]
            c.ebx = R32(c.esp + 0x10u);  // 0048BD02 mov ebx, [esp+0x10]
            c.eax = c.eax + c.ebp;  // 0048BD06 add eax, ebp
            c.eax = R32(c.eax + 0x10u);  // 0048BD08 mov eax, [eax+0x10]
            c.eax = c.eax + c.edx;  // 0048BD0B add eax, edx
            c.edx = 0u;  // 0048BD0D xor edx, edx
            SetLow8(c.edx, (int32_t(c.ebx) < int32_t(c.eax)) ? 1u : 0u);  // 0048BD11 setl dl
            c.eax = c.edx;  // 0048BD14 mov eax, edx
            if (c.eax != 0) goto loc_0048BDB5;  // 0048BD18 jnz 0x0048BDB5
        }
        c.eax = R32(c.ecx + 0x8A8u);  // 0048BD1E mov eax, [ecx+0x8A8]
        ua = c.edi; ub = c.eax;
        c.ebx = c.ecx + 0x8A0u;  // 0048BD26 lea ebx, [ecx+0x8A0]
        if (ua >= ub) {  // 0048BD2C jb 0x0048BD40
            c.eax = c.esi + 0x3u;  // 0048BD2E lea eax, [esi+0x03]
            Push(c, c.eax);  // 0048BD31 push eax
            Push(c, c.esi);  // 0048BD32 push esi
            c.ecx = c.ebx;  // 0048BD33 mov ecx, ebx
            CallAt(c, 0x004B1AD0, 0x0048BD3A);  // 0048BD35 call 0x004B1AD0
            c.ecx = R32(0x921D04u);  // 0048BD3A mov ecx, [0x00921D04]
        }
        c.eax = R32(c.ebx);  // 0048BD40 mov eax, [ebx]
        c.edx = R32(0x8C6248u);  // 0048BD42 mov edx, [0x008C6248]
        c.ebx = R32(c.esp + 0x10u);  // 0048BD48 mov ebx, [esp+0x10]
        c.eax = c.eax + c.ebp;  // 0048BD4C add eax, ebp
        c.eax = R32(c.eax + 0x10u);  // 0048BD4E mov eax, [eax+0x10]
        c.eax = c.eax + c.edx;  // 0048BD51 add eax, edx
        c.edx = 0u;  // 0048BD53 xor edx, edx
        SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 0048BD57 setl dl
        c.eax = c.edx;  // 0048BD5A mov eax, edx
        if (c.eax != 0) goto loc_0048C189;  // 0048BD5E jnz 0x0048C189
    }
    c.eax = R32(c.ecx + 0x8A8u);  // 0048BD64 mov eax, [ecx+0x8A8]
    c.edi = c.edi + 1u;  // 0048BD6A inc edi
    c.edx = 0u;  // 0048BD6B xor edx, edx
    c.esi = c.esi + 1u;  // 0048BD6D inc esi
    c.ebp = c.ebp + 0x18u;  // 0048BD6E add ebp, 0x18
    SetLow8(c.edx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 0048BD73 setl dl
    c.eax = c.edx;  // 0048BD76 mov eax, edx
    if (c.eax != 0) goto loc_0048BC60;  // 0048BD7A jnz 0x0048BC60
    c.eax = R32(c.esp + 0x34u);  // 0048BD80 mov eax, [esp+0x34]
    ua = c.eax; ub = 0u;  // 0048BD84 test eax, eax
    c.esi = R32(c.esp + 0x2Cu);  // 0048BD86 mov esi, [esp+0x2C]
    W8(c.esi, uint8_t(0x0u));  // 0048BD8A mov byte ptr [esi], 0x00
loc_0048BD8D:
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0048BD8D mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua == ub) goto loc_0048BDA0;  // 0048BD95 jz 0x0048BDA0 (the zero flag of the test or cmp before each way in)
    Push(c, c.eax);  // 0048BD97 push eax
    CallAt(c, 0x002F5E10, 0x0048BD9D);  // 0048BD98 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0048BD9D add esp, 0x04
loc_0048BDA0:
    c.ecx = R32(c.esp + 0x1Cu);  // 0048BDA0 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 0048BDA4 pop edi
    c.eax = c.esi;  // 0048BDA5 mov eax, esi
    c.esi = Pop(c);  // 0048BDA7 pop esi
    c.ebp = Pop(c);  // 0048BDA8 pop ebp
    W32(c.fs_base, c.ecx);  // 0048BDA9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0048BDB0 pop ebx
    c.esp = c.esp + 0x18u;  // 0048BDB1 add esp, 0x18
    return Ret(c);  // 0048BDB4 ret
loc_0048BDB5:
    Push(c, c.edi);  // 0048BDB5 push edi
    c.ecx = c.ecx + 0x8A0u;  // 0048BDB6 add ecx, 0x8A0
    CallAt(c, 0x004B1CF0, 0x0048BDC1);  // 0048BDBC call 0x004B1CF0
    c.esi = c.eax;  // 0048BDC1 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0048BDC3 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0048BDC8 jnbe 0x0048BDD5
        Push(c, 0x4u);  // 0048BDCA push 0x04
        Push(c, 0x1u);  // 0048BDCC push 0x01
        c.ecx = c.esi;  // 0048BDCE mov ecx, esi
        CallAt(c, 0x0045C4A0, 0x0048BDD5);  // 0048BDD0 call 0x0045C4A0
    }
    c.eax = R32(c.esi);  // 0048BDD5 mov eax, [esi]
    c.eax = R32(c.eax);  // 0048BDD7 mov eax, [eax]
    c.ebx = R32(c.esp + 0x30u);  // 0048BDD9 mov ebx, [esp+0x30]
    Push(c, c.eax);  // 0048BDDD push eax
    Push(c, c.ecx);  // 0048BDDE push ecx
    c.eax = c.esp;  // 0048BDDF mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048BDE1 mov [esp+0x1C], esp
    W32(c.eax, c.ebx);  // 0048BDE5 mov [eax], ebx
    CallAt(c, 0x0048AD20, 0x0048BDEC);  // 0048BDE7 call 0x0048AD20
    c.esp = c.esp + 0x4u;  // 0048BDEC add esp, 0x04
    c.eax = c.esp;  // 0048BDEF mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0048BDF1 mov [esp+0x34], esp
    W32(c.eax, c.ebx);  // 0048BDF5 mov [eax], ebx
    CallAt(c, 0x00470010, 0x0048BDFC);  // 0048BDF7 call 0x00470010
    c.ecx = R32(0x921D04u);  // 0048BDFC mov ecx, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 0048BE02 add esp, 0x04
    Push(c, c.edi);  // 0048BE05 push edi
    c.ecx = c.ecx + 0x8A0u;  // 0048BE06 add ecx, 0x8A0
    c.esi = c.eax;  // 0048BE0C mov esi, eax
    CallAt(c, 0x004B1CF0, 0x0048BE13);  // 0048BE0E call 0x004B1CF0
    c.ecx = R32(c.eax + 0x14u);  // 0048BE13 mov ecx, [eax+0x14]
    Push(c, c.ecx);  // 0048BE16 push ecx
    c.eax = c.esp;  // 0048BE17 mov eax, esp
    W32(c.esi, c.ecx);  // 0048BE19 mov [esi], ecx
    W32(c.esp + 0x34u, c.esp);  // 0048BE1B mov [esp+0x34], esp
    W32(c.eax, c.ebx);  // 0048BE1F mov [eax], ebx
    CallAt(c, 0x00470610, 0x0048BE26);  // 0048BE21 call 0x00470610
    W8(c.eax, uint8_t(0x1u));  // 0048BE26 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 0048BE29 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0048BE2B mov [esp+0x34], esp
    W32(c.eax, c.ebx);  // 0048BE2F mov [eax], ebx
    CallAt(c, 0x004702E0, 0x0048BE36);  // 0048BE31 call 0x004702E0
    Push(c, c.edi);  // 0048BE36 push edi
    c.edx = c.esp + 0x38u;  // 0048BE37 lea edx, [esp+0x38]
    Push(c, 0x7FAC8Cu);  // 0048BE3B push 0x7FAC8C
    Push(c, c.edx);  // 0048BE40 push edx
    W8(c.eax, uint8_t(0x1u));  // 0048BE41 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011A7D0, 0x0048BE49);  // 0048BE44 call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 0048BE49 add esp, 0x10
    Push(c, c.eax);  // 0048BE4C push eax
    Push(c, c.ebx);  // 0048BE4D push ebx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0048BE4E mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011DB20, 0x0048BE58);  // 0048BE53 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0048BE58 add esp, 0x04
    if (c.eax == 0) {  // 0048BE5D jnz 0x0048BE64
        c.eax = 0x922E94u;  // 0048BE5F mov eax, 0x922E94
    }
    Push(c, 0xD5C6FAD0u);  // 0048BE64 push 0xD5C6FAD0
    c.ecx = c.eax;  // 0048BE69 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0048BE70);  // 0048BE6B call 0x00458DA0
    c.ecx = c.eax;  // 0048BE70 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0048BE77);  // 0048BE72 call 0x0011D600
    c.ecx = c.esp + 0x30u;  // 0048BE77 lea ecx, [esp+0x30]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 0048BE7B mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x0048BE85);  // 0048BE80 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x44u)));  // 0048BE85 mov al, byte ptr [esp+0x44]
    if ((c.eax & 0xFF) == uint32_t(R8(0x921D18u))) {  // 0048BE8F jnz 0x0048BEAF
        Push(c, c.ecx);  // 0048BE91 push ecx
        c.eax = c.esp;  // 0048BE92 mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 0048BE94 mov [esp+0x34], esp
        Push(c, 0x46BAA0u);  // 0048BE98 push 0x46BAA0
        Push(c, 0x0u);  // 0048BE9D push 0x00
        Push(c, 0x0u);  // 0048BE9F push 0x00
        Push(c, 0x0u);  // 0048BEA1 push 0x00
        Push(c, 0x0u);  // 0048BEA3 push 0x00
        W32(c.eax, c.ebx);  // 0048BEA5 mov [eax], ebx
        CallAt(c, 0x0011A910, 0x0048BEAC);  // 0048BEA7 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0048BEAC add esp, 0x18
    }
    c.ecx = R32(0x921D04u);  // 0048BEAF mov ecx, [0x00921D04]
    Push(c, c.edi);  // 0048BEB5 push edi
    c.ecx = c.ecx + 0x8A0u;  // 0048BEB6 add ecx, 0x8A0
    CallAt(c, 0x004B1CF0, 0x0048BEC1);  // 0048BEBC call 0x004B1CF0
    W32(c.eax + 0x14u, c.ebx);  // 0048BEC1 mov [eax+0x14], ebx
    c.ecx = R32(0x921D04u);  // 0048BEC4 mov ecx, [0x00921D04]
    Push(c, c.edi);  // 0048BECA push edi
    c.ecx = c.ecx + 0x8A0u;  // 0048BECB add ecx, 0x8A0
    CallAt(c, 0x004B1CF0, 0x0048BED6);  // 0048BED1 call 0x004B1CF0
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x44u)));  // 0048BED6 mov cl, byte ptr [esp+0x44]
    W8(c.eax + 0xCu, uint8_t((c.ecx & 0xFF)));  // 0048BEDA mov byte ptr [eax+0x0C], cl
    c.ecx = R32(0x921D04u);  // 0048BEDD mov ecx, [0x00921D04]
    c.edx = R32(0x8C6244u);  // 0048BEE3 mov edx, [0x008C6244]
    c.eax = R32(c.esp + 0x10u);  // 0048BEE9 mov eax, [esp+0x10]
    Push(c, c.edi);  // 0048BEED push edi
    c.ecx = c.ecx + 0x8A0u;  // 0048BEEE add ecx, 0x8A0
    c.esi = c.eax + c.edx * 2;  // 0048BEF4 lea esi, [eax+edx*2]
    CallAt(c, 0x004B1CF0, 0x0048BEFC);  // 0048BEF7 call 0x004B1CF0
    c.edx = R32(c.esp + 0x3Cu);  // 0048BEFC mov edx, [esp+0x3C]
    W32(c.eax + 0x10u, c.esi);  // 0048BF00 mov [eax+0x10], esi
    c.esi = R32(c.esp + 0x40u);  // 0048BF03 mov esi, [esp+0x40]
    c.esi = c.esi + 1u;  // 0048BF07 inc esi
    c.eax = 0u;  // 0048BF08 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0048BF0C setl al
    if (c.eax == 0) goto loc_0048C177;  // 0048BF11 jz 0x0048C177
    c.ecx = c.esi + 0x1u;  // 0048BF17 lea ecx, [esi+0x01]
    W32(c.esp + 0x30u, c.ecx);  // 0048BF1A mov [esp+0x30], ecx
    c.edi = c.edi;  // 0048BF1E mov edi, edi
loc_0048BF20:
    if (c.esi >= R32(c.esp + 0x3Cu)) {  // 0048BF24 jb 0x0048BF38
        c.eax = R32(c.esp + 0x30u);  // 0048BF26 mov eax, [esp+0x30]
        c.ecx = c.eax + 0x3u;  // 0048BF2A lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0048BF2D push ecx
        Push(c, c.eax);  // 0048BF2E push eax
        c.ecx = c.esp + 0x3Cu;  // 0048BF2F lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0048BF38);  // 0048BF33 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x34u);  // 0048BF38 mov edx, [esp+0x34]
    c.eax = R32(c.edx + c.esi * 4);  // 0048BF3C mov eax, [edx+esi*4]
    c.ebp = c.edx + c.esi * 4;  // 0048BF3F lea ebp, [edx+esi*4]
    Push(c, c.eax);  // 0048BF42 push eax
    CallAt(c, R32(0x922214u), 0x0048BF49);  // 0048BF43 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0048BF49 add esp, 0x04
    if (c.eax == 0) goto loc_0048BFC6;  // 0048BF4E jz 0x0048BFC6
    if (c.esi >= R32(c.esp + 0x3Cu)) {  // 0048BF54 jb 0x0048BF6F
        c.eax = R32(c.esp + 0x30u);  // 0048BF56 mov eax, [esp+0x30]
        c.ecx = c.eax + 0x3u;  // 0048BF5A lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0048BF5D push ecx
        Push(c, c.eax);  // 0048BF5E push eax
        c.ecx = c.esp + 0x3Cu;  // 0048BF5F lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0048BF68);  // 0048BF63 call 0x00015A90
        c.edx = R32(c.esp + 0x34u);  // 0048BF68 mov edx, [esp+0x34]
        c.ebp = c.edx + c.esi * 4;  // 0048BF6C lea ebp, [edx+esi*4]
    }
    c.ebp = R32(c.ebp);  // 0048BF6F mov ebp, [ebp]
    Push(c, c.ebp);  // 0048BF72 push ebp
    CallAt(c, R32(0x922210u), 0x0048BF79);  // 0048BF73 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0048BF79 add esp, 0x04
    if (c.eax == 0) goto loc_0048BFC6;  // 0048BF7E jz 0x0048BFC6
    Push(c, c.esi);  // 0048BF80 push esi
    c.ecx = c.esp + 0x38u;  // 0048BF81 lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048BF8A);  // 0048BF85 call 0x0045CB70
    c.eax = R32(c.eax);  // 0048BF8A mov eax, [eax]
    Push(c, c.ecx);  // 0048BF8C push ecx
    c.ecx = c.esp;  // 0048BF8D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0048BF8F mov [esp+0x18], esp
    W32(c.ecx, c.eax);  // 0048BF93 mov [ecx], eax
    CallAt(c, 0x004702E0, 0x0048BF9A);  // 0048BF95 call 0x004702E0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0048BF9A mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0048BF9C add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_0048BFC6;  // 0048BFA1 jnz 0x0048BFC6
    Push(c, c.esi);  // 0048BFA3 push esi
    c.ecx = c.esp + 0x38u;  // 0048BFA4 lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048BFAD);  // 0048BFA8 call 0x0045CB70
    c.edx = R32(c.eax);  // 0048BFAD mov edx, [eax]
    Push(c, c.ecx);  // 0048BFAF push ecx
    c.ecx = c.esp;  // 0048BFB0 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0048BFB2 mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 0048BFB6 mov [ecx], edx
    CallAt(c, 0x00470660, 0x0048BFBD);  // 0048BFB8 call 0x00470660
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0048BFBD mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0048BFBF add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0048BFF5;  // 0048BFC4 jz 0x0048BFF5
loc_0048BFC6:
    c.ebp = R32(c.esp + 0x30u);  // 0048BFC6 mov ebp, [esp+0x30]
    c.edx = R32(c.esp + 0x3Cu);  // 0048BFCA mov edx, [esp+0x3C]
    c.esi = c.esi + 1u;  // 0048BFCE inc esi
    c.ebp = c.ebp + 1u;  // 0048BFCF inc ebp
    c.eax = 0u;  // 0048BFD0 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0048BFD4 setl al
    W32(c.esp + 0x30u, c.ebp);  // 0048BFD7 mov [esp+0x30], ebp
    if (c.eax != 0) goto loc_0048BF20;  // 0048BFDD jnz 0x0048BF20
    c.esi = R32(c.esp + 0x2Cu);  // 0048BFE3 mov esi, [esp+0x2C]
    c.eax = R32(c.esp + 0x34u);  // 0048BFE7 mov eax, [esp+0x34]
    W8(c.esi, uint8_t(0x1u));  // 0048BFEB mov byte ptr [esi], 0x01
    ua = c.eax; ub = 0u;  // 0048BFEE test eax, eax
    goto loc_0048BD8D;  // 0048BFF0 jmp 0x0048BD8D
loc_0048BFF5:
    c.eax = R32(0x8C6254u);  // 0048BFF5 mov eax, [0x008C6254]
    c.ecx = R32(0x8C6250u);  // 0048BFFA mov ecx, [0x008C6250]
    Push(c, c.eax);  // 0048C000 push eax
    Push(c, c.ecx);  // 0048C001 push ecx
    CallAt(c, 0x0011A5D0, 0x0048C007);  // 0048C002 call 0x0011A5D0
    c.esp = c.esp + 0x4u;  // 0048C007 add esp, 0x04
    c.eax = c.esp;  // 0048C00A mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0048C00C mov [esp+0x34], esp
    FstpF(c, c.eax);  // 0048C010 fstp [eax]
    c.ecx = R32(0x921D04u);  // 0048C012 mov ecx, [0x00921D04]
    Push(c, 0x1u);  // 0048C018 push 0x01
    Push(c, c.edi);  // 0048C01A push edi
    c.ecx = c.ecx + 0x8A0u;  // 0048C01B add ecx, 0x8A0
    CallAt(c, 0x004B1CF0, 0x0048C026);  // 0048C021 call 0x004B1CF0
    c.ecx = c.eax;  // 0048C026 mov ecx, eax
    CallAt(c, 0x0045CEE0, 0x0048C02D);  // 0048C028 call 0x0045CEE0
    c.edx = R32(c.eax);  // 0048C02D mov edx, [eax]
    Push(c, c.edx);  // 0048C02F push edx
    Push(c, c.esi);  // 0048C030 push esi
    c.ecx = c.esp + 0x40u;  // 0048C031 lea ecx, [esp+0x40]
    CallAt(c, 0x0045CB70, 0x0048C03A);  // 0048C035 call 0x0045CB70
    c.eax = R32(c.eax);  // 0048C03A mov eax, [eax]
    Push(c, c.ecx);  // 0048C03C push ecx
    c.ecx = c.esp;  // 0048C03D mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0048C03F mov [esp+0x3C], esp
    W32(c.ecx, c.eax);  // 0048C043 mov [ecx], eax
    CallAt(c, 0x0048AAE0, 0x0048C04A);  // 0048C045 call 0x0048AAE0
    c.esp = c.esp + 0xCu;  // 0048C04A add esp, 0x0C
    Push(c, c.esi);  // 0048C04D push esi
    c.ecx = c.esp + 0x38u;  // 0048C04E lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048C057);  // 0048C052 call 0x0045CB70
    c.edx = R32(c.eax);  // 0048C057 mov edx, [eax]
    Push(c, c.ecx);  // 0048C059 push ecx
    c.ecx = c.esp;  // 0048C05A mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0048C05C mov [esp+0x34], esp
    W32(c.ecx, c.edx);  // 0048C060 mov [ecx], edx
    CallAt(c, 0x00470610, 0x0048C067);  // 0048C062 call 0x00470610
    c.esp = c.esp + 0x4u;  // 0048C067 add esp, 0x04
    Push(c, c.esi);  // 0048C06A push esi
    c.ecx = c.esp + 0x38u;  // 0048C06B lea ecx, [esp+0x38]
    W8(c.eax, uint8_t(0x1u));  // 0048C06F mov byte ptr [eax], 0x01
    CallAt(c, 0x0045CB70, 0x0048C077);  // 0048C072 call 0x0045CB70
    c.eax = R32(c.eax);  // 0048C077 mov eax, [eax]
    Push(c, c.ecx);  // 0048C079 push ecx
    c.ecx = c.esp;  // 0048C07A mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0048C07C mov [esp+0x34], esp
    W32(c.ecx, c.eax);  // 0048C080 mov [ecx], eax
    CallAt(c, 0x004702E0, 0x0048C087);  // 0048C082 call 0x004702E0
    Push(c, c.edi);  // 0048C087 push edi
    c.ecx = c.esp + 0x38u;  // 0048C088 lea ecx, [esp+0x38]
    Push(c, 0x7FAC8Cu);  // 0048C08C push 0x7FAC8C
    Push(c, c.ecx);  // 0048C091 push ecx
    W8(c.eax, uint8_t(0x1u));  // 0048C092 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011A7D0, 0x0048C09A);  // 0048C095 call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 0048C09A add esp, 0x10
    Push(c, c.eax);  // 0048C09D push eax
    Push(c, c.esi);  // 0048C09E push esi
    c.ecx = c.esp + 0x3Cu;  // 0048C09F lea ecx, [esp+0x3C]
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 0048C0A3 mov byte ptr [esp+0x2C], 0x02
    CallAt(c, 0x0045CB70, 0x0048C0AD);  // 0048C0A8 call 0x0045CB70
    c.edx = R32(c.eax);  // 0048C0AD mov edx, [eax]
    Push(c, c.ecx);  // 0048C0AF push ecx
    c.ecx = c.esp;  // 0048C0B0 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048C0B2 mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 0048C0B6 mov [ecx], edx
    CallAt(c, 0x0046FFE0, 0x0048C0BD);  // 0048C0B8 call 0x0046FFE0
    c.esp = c.esp + 0x4u;  // 0048C0BD add esp, 0x04
    c.ecx = c.eax;  // 0048C0C0 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0048C0C7);  // 0048C0C2 call 0x0011D600
    c.ecx = c.esp + 0x30u;  // 0048C0C7 lea ecx, [esp+0x30]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 0048C0CB mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x0048C0D5);  // 0048C0D0 call 0x0011D640
    Push(c, c.ecx);  // 0048C0D5 push ecx
    c.eax = c.esp;  // 0048C0D6 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0048C0D8 mov [esp+0x34], esp
    W32(c.eax, c.ebx);  // 0048C0DC mov [eax], ebx
    CallAt(c, 0x00470010, 0x0048C0E3);  // 0048C0DE call 0x00470010
    c.esp = c.esp + 0x4u;  // 0048C0E3 add esp, 0x04
    c.ebp = c.eax;  // 0048C0E6 mov ebp, eax
    Push(c, c.esi);  // 0048C0E8 push esi
    c.ecx = c.esp + 0x38u;  // 0048C0E9 lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048C0F2);  // 0048C0ED call 0x0045CB70
    c.eax = R32(c.eax);  // 0048C0F2 mov eax, [eax]
    Push(c, c.ecx);  // 0048C0F4 push ecx
    c.ecx = c.esp;  // 0048C0F5 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0048C0F7 mov [esp+0x34], esp
    W32(c.ecx, c.eax);  // 0048C0FB mov [ecx], eax
    CallAt(c, 0x00470010, 0x0048C102);  // 0048C0FD call 0x00470010
    c.ecx = R32(c.ebp);  // 0048C102 mov ecx, [ebp]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x48u)));  // 0048C105 mov dl, byte ptr [esp+0x48]
    W32(c.eax, c.ecx);  // 0048C109 mov [eax], ecx
    SetLow8(c.eax, uint32_t(R8(0x921D18u)));  // 0048C10B mov al, byte ptr [0x00921D18]
    c.esp = c.esp + 0x4u;  // 0048C110 add esp, 0x04
    if ((c.edx & 0xFF) == (c.eax & 0xFF)) {  // 0048C115 jnz 0x0048C135
        Push(c, c.ecx);  // 0048C117 push ecx
        c.eax = c.esp;  // 0048C118 mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 0048C11A mov [esp+0x34], esp
        Push(c, 0x46BAA0u);  // 0048C11E push 0x46BAA0
        Push(c, 0x0u);  // 0048C123 push 0x00
        Push(c, 0x0u);  // 0048C125 push 0x00
        Push(c, 0x0u);  // 0048C127 push 0x00
        Push(c, 0x0u);  // 0048C129 push 0x00
        W32(c.eax, c.ebx);  // 0048C12B mov [eax], ebx
        CallAt(c, 0x0011A910, 0x0048C132);  // 0048C12D call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0048C132 add esp, 0x18
    }
    Push(c, c.esi);  // 0048C135 push esi
    c.ecx = c.esp + 0x38u;  // 0048C136 lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048C13F);  // 0048C13A call 0x0045CB70
    c.ecx = R32(0x921D04u);  // 0048C13F mov ecx, [0x00921D04]
    c.esi = R32(c.eax);  // 0048C145 mov esi, [eax]
    Push(c, c.edi);  // 0048C147 push edi
    c.ecx = c.ecx + 0x8A0u;  // 0048C148 add ecx, 0x8A0
    CallAt(c, 0x004B1CF0, 0x0048C153);  // 0048C14E call 0x004B1CF0
    c.ecx = R32(c.esp + 0x10u);  // 0048C153 mov ecx, [esp+0x10]
    W32(c.eax + 0x14u, c.esi);  // 0048C157 mov [eax+0x14], esi
    c.eax = R32(0x8C6244u);  // 0048C15A mov eax, [0x008C6244]
    c.esi = c.ecx + c.eax * 2;  // 0048C15F lea esi, [ecx+eax*2]
    c.ecx = R32(0x921D04u);  // 0048C162 mov ecx, [0x00921D04]
    Push(c, c.edi);  // 0048C168 push edi
    c.ecx = c.ecx + 0x8A0u;  // 0048C169 add ecx, 0x8A0
    CallAt(c, 0x004B1CF0, 0x0048C174);  // 0048C16F call 0x004B1CF0
    W32(c.eax + 0x10u, c.esi);  // 0048C174 mov [eax+0x10], esi
loc_0048C177:
    c.esi = R32(c.esp + 0x2Cu);  // 0048C177 mov esi, [esp+0x2C]
    c.eax = R32(c.esp + 0x34u);  // 0048C17B mov eax, [esp+0x34]
    W8(c.esi, uint8_t(0x1u));  // 0048C17F mov byte ptr [esi], 0x01
    ua = c.eax; ub = 0u;  // 0048C182 test eax, eax
    goto loc_0048BD8D;  // 0048C184 jmp 0x0048BD8D
loc_0048C189:
    c.eax = R32(c.ecx + 0x8A8u);  // 0048C189 mov eax, [ecx+0x8A8]
    ua = c.edi; ub = c.eax;
    c.esi = c.ecx + 0x8A0u;  // 0048C191 lea esi, [ecx+0x8A0]
    if (ua >= ub) {  // 0048C197 jb 0x0048C1A8
        c.edx = c.edi + 0x4u;  // 0048C199 lea edx, [edi+0x04]
        Push(c, c.edx);  // 0048C19C push edx
        c.eax = c.edi + 0x1u;  // 0048C19D lea eax, [edi+0x01]
        Push(c, c.eax);  // 0048C1A0 push eax
        c.ecx = c.esi;  // 0048C1A1 mov ecx, esi
        CallAt(c, 0x004B1AD0, 0x0048C1A8);  // 0048C1A3 call 0x004B1AD0
    }
    c.esi = R32(c.esi);  // 0048C1A8 mov esi, [esi]
    c.ebp = c.edi + c.edi * 2;  // 0048C1AA lea ebp, [edi+edi*2]
    c.ebp = c.ebp << 3u;  // 0048C1AD shl ebp, 0x03
    c.eax = R32(c.esi + c.ebp * 1 + 0x8u);  // 0048C1B0 mov eax, [esi+ebp*1+0x08]
    c.esi = c.esi + c.ebp;  // 0048C1B4 add esi, ebp
    if (int32_t(c.eax) == 0) {  // 0048C1B8 jnbe 0x0048C1C5
        Push(c, 0x4u);  // 0048C1BA push 0x04
        Push(c, 0x1u);  // 0048C1BC push 0x01
        c.ecx = c.esi;  // 0048C1BE mov ecx, esi
        CallAt(c, 0x0045C4A0, 0x0048C1C5);  // 0048C1C0 call 0x0045C4A0
    }
    c.esi = R32(c.esi);  // 0048C1C5 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EACu));  // 0048C1C7 movss xmm0, dword ptr [0x00922EAC]
    c.ebx = R32(c.esi);  // 0048C1CF mov ebx, [esi]
    Push(c, 0x14u);  // 0048C1D1 push 0x14
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0048C1D3 movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x0048C1DF);  // 0048C1D9 call [0x00922928]
    c.esi = R32(c.esp + 0x34u);  // 0048C1DF mov esi, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 0048C1E3 add esp, 0x04
    if (c.eax != 0) {  // 0048C1E8 jz 0x0048C206
        c.ecx = R32(c.esp + 0x14u);  // 0048C1EA mov ecx, [esp+0x14]
        W32(c.eax, 0x7F8FE8u);  // 0048C1EE mov dword ptr [eax], 0x7F8FE8
        W32(c.eax + 0x4u, 0x489870u);  // 0048C1F4 mov dword ptr [eax+0x04], 0x489870
        W32(c.eax + 0x8u, c.esi);  // 0048C1FB mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 0048C1FE mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.ecx);  // 0048C201 mov [eax+0x10], ecx
        goto loc_0048C208;  // 0048C204 jmp 0x0048C208
    }
    c.eax = 0u;  // 0048C206 xor eax, eax
loc_0048C208:
    Push(c, 0x0u);  // 0048C208 push 0x00
    Push(c, c.eax);  // 0048C20A push eax
    Push(c, c.esi);  // 0048C20B push esi
    Push(c, 0x0u);  // 0048C20C push 0x00
    Push(c, 0x0u);  // 0048C20E push 0x00
    Push(c, 0x0u);  // 0048C210 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0048C218);  // 0048C212 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0048C218 add esp, 0x14
    c.eax = c.esp;  // 0048C21B mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0048C21D mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0048C221 mov [eax], esi
    CallAt(c, 0x004702E0, 0x0048C228);  // 0048C223 call 0x004702E0
    Push(c, c.edi);  // 0048C228 push edi
    c.edx = c.esp + 0x1Cu;  // 0048C229 lea edx, [esp+0x1C]
    Push(c, 0x7FAC8Cu);  // 0048C22D push 0x7FAC8C
    Push(c, c.edx);  // 0048C232 push edx
    W8(c.eax, uint8_t(0x1u));  // 0048C233 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011A7D0, 0x0048C23B);  // 0048C236 call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 0048C23B add esp, 0x10
    Push(c, c.eax);  // 0048C23E push eax
    Push(c, c.esi);  // 0048C23F push esi
    W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 0048C240 mov byte ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011DB20, 0x0048C24A);  // 0048C245 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0048C24A add esp, 0x04
    if (c.eax == 0) {  // 0048C24F jnz 0x0048C256
        c.eax = 0x922E94u;  // 0048C251 mov eax, 0x922E94
    }
    Push(c, 0xD5C6FAD0u);  // 0048C256 push 0xD5C6FAD0
    c.ecx = c.eax;  // 0048C25B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0048C262);  // 0048C25D call 0x00458DA0
    c.ecx = c.eax;  // 0048C262 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0048C269);  // 0048C264 call 0x0011D600
    c.ecx = c.esp + 0x14u;  // 0048C269 lea ecx, [esp+0x14]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 0048C26D mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x0048C277);  // 0048C272 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x44u)));  // 0048C277 mov al, byte ptr [esp+0x44]
    if ((c.eax & 0xFF) == uint32_t(R8(0x921D18u))) {  // 0048C281 jnz 0x0048C2A1
        Push(c, c.ecx);  // 0048C283 push ecx
        c.eax = c.esp;  // 0048C284 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0048C286 mov [esp+0x18], esp
        Push(c, 0x46BAA0u);  // 0048C28A push 0x46BAA0
        Push(c, 0x0u);  // 0048C28F push 0x00
        Push(c, 0x0u);  // 0048C291 push 0x00
        Push(c, 0x0u);  // 0048C293 push 0x00
        Push(c, 0x0u);  // 0048C295 push 0x00
        W32(c.eax, c.esi);  // 0048C297 mov [eax], esi
        CallAt(c, 0x0011A910, 0x0048C29E);  // 0048C299 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0048C29E add esp, 0x18
    }
    c.ebx = R32(0x921D04u);  // 0048C2A1 mov ebx, [0x00921D04]
    c.eax = R32(c.ebx + 0x8A8u);  // 0048C2A7 mov eax, [ebx+0x8A8]
    c.ebx = c.ebx + 0x8A0u;  // 0048C2AD add ebx, 0x8A0
    if (c.edi >= c.eax) {  // 0048C2B5 jb 0x0048C2C6
        c.ecx = c.edi + 0x4u;  // 0048C2B7 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 0048C2BA push ecx
        c.edx = c.edi + 0x1u;  // 0048C2BB lea edx, [edi+0x01]
        Push(c, c.edx);  // 0048C2BE push edx
        c.ecx = c.ebx;  // 0048C2BF mov ecx, ebx
        CallAt(c, 0x004B1AD0, 0x0048C2C6);  // 0048C2C1 call 0x004B1AD0
    }
    c.eax = R32(c.ebx);  // 0048C2C6 mov eax, [ebx]
    c.eax = c.eax + c.ebp;  // 0048C2C8 add eax, ebp
    W32(c.eax + 0x14u, c.esi);  // 0048C2CA mov [eax+0x14], esi
    c.esi = R32(0x921D04u);  // 0048C2CD mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8A8u);  // 0048C2D3 mov eax, [esi+0x8A8]
    c.esi = c.esi + 0x8A0u;  // 0048C2D9 add esi, 0x8A0
    if (c.edi >= c.eax) {  // 0048C2E1 jb 0x0048C2F2
        c.eax = c.edi + 0x4u;  // 0048C2E3 lea eax, [edi+0x04]
        Push(c, c.eax);  // 0048C2E6 push eax
        c.ecx = c.edi + 0x1u;  // 0048C2E7 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 0048C2EA push ecx
        c.ecx = c.esi;  // 0048C2EB mov ecx, esi
        CallAt(c, 0x004B1AD0, 0x0048C2F2);  // 0048C2ED call 0x004B1AD0
    }
    c.eax = R32(c.esi);  // 0048C2F2 mov eax, [esi]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x44u)));  // 0048C2F4 mov dl, byte ptr [esp+0x44]
    c.eax = c.eax + c.ebp;  // 0048C2F8 add eax, ebp
    W8(c.eax + 0xCu, uint8_t((c.edx & 0xFF)));  // 0048C2FA mov byte ptr [eax+0x0C], dl
    c.esi = R32(0x921D04u);  // 0048C2FD mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8A8u);  // 0048C303 mov eax, [esi+0x8A8]
    c.esi = c.esi + 0x8A0u;  // 0048C309 add esi, 0x8A0
    if (c.edi >= c.eax) {  // 0048C311 jb 0x0048C322
        c.eax = c.edi + 0x4u;  // 0048C313 lea eax, [edi+0x04]
        Push(c, c.eax);  // 0048C316 push eax
        c.ecx = c.edi + 0x1u;  // 0048C317 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 0048C31A push ecx
        c.ecx = c.esi;  // 0048C31B mov ecx, esi
        CallAt(c, 0x004B1AD0, 0x0048C322);  // 0048C31D call 0x004B1AD0
    }
    c.eax = R32(c.esi);  // 0048C322 mov eax, [esi]
    c.edx = R32(c.esp + 0x10u);  // 0048C324 mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0x40u);  // 0048C328 mov esi, [esp+0x40]
    c.eax = c.eax + c.ebp;  // 0048C32C add eax, ebp
    W32(c.eax + 0x10u, c.edx);  // 0048C32E mov [eax+0x10], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0048C331 mov edx, [esp+0x3C]
    c.esi = c.esi + 1u;  // 0048C335 inc esi
    c.eax = 0u;  // 0048C336 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0048C33A setl al
    if (c.eax == 0) goto loc_0048C556;  // 0048C33F jz 0x0048C556
    c.ebx = c.esi + 0x1u;  // 0048C345 lea ebx, [esi+0x01]
loc_0048C348:
    if (c.esi < R32(c.esp + 0x3Cu)) {  // 0048C34C jnb 0x0048C357
        c.eax = R32(c.esp + 0x34u);  // 0048C34E mov eax, [esp+0x34]
        c.ebp = c.eax + c.esi * 4;  // 0048C352 lea ebp, [eax+esi*4]
        goto loc_0048C36C;  // 0048C355 jmp 0x0048C36C
    }
    c.ecx = c.ebx + 0x3u;  // 0048C357 lea ecx, [ebx+0x03]
    Push(c, c.ecx);  // 0048C35A push ecx
    Push(c, c.ebx);  // 0048C35B push ebx
    c.ecx = c.esp + 0x3Cu;  // 0048C35C lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x0048C365);  // 0048C360 call 0x00015A90
    c.edx = R32(c.esp + 0x34u);  // 0048C365 mov edx, [esp+0x34]
    c.ebp = c.edx + c.esi * 4;  // 0048C369 lea ebp, [edx+esi*4]
loc_0048C36C:
    c.eax = R32(c.ebp);  // 0048C36C mov eax, [ebp]
    Push(c, c.eax);  // 0048C36F push eax
    CallAt(c, R32(0x922214u), 0x0048C376);  // 0048C370 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0048C376 add esp, 0x04
    if (c.eax == 0) goto loc_0048C405;  // 0048C37B jz 0x0048C405
    if (c.esi >= R32(c.esp + 0x3Cu)) {  // 0048C385 jb 0x0048C39C
        c.ecx = c.ebx + 0x3u;  // 0048C387 lea ecx, [ebx+0x03]
        Push(c, c.ecx);  // 0048C38A push ecx
        Push(c, c.ebx);  // 0048C38B push ebx
        c.ecx = c.esp + 0x3Cu;  // 0048C38C lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0048C395);  // 0048C390 call 0x00015A90
        c.edx = R32(c.esp + 0x34u);  // 0048C395 mov edx, [esp+0x34]
        c.ebp = c.edx + c.esi * 4;  // 0048C399 lea ebp, [edx+esi*4]
    }
    c.eax = R32(c.ebp);  // 0048C39C mov eax, [ebp]
    Push(c, c.eax);  // 0048C39F push eax
    CallAt(c, R32(0x922210u), 0x0048C3A6);  // 0048C3A0 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0048C3A6 add esp, 0x04
    if (c.eax == 0) goto loc_0048C405;  // 0048C3AB jz 0x0048C405
    if (c.esi >= R32(c.esp + 0x3Cu)) {  // 0048C3B1 jb 0x0048C3C8
        c.eax = c.ebx + 0x3u;  // 0048C3B3 lea eax, [ebx+0x03]
        Push(c, c.eax);  // 0048C3B6 push eax
        Push(c, c.ebx);  // 0048C3B7 push ebx
        c.ecx = c.esp + 0x3Cu;  // 0048C3B8 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0048C3C1);  // 0048C3BC call 0x00015A90
        c.ecx = R32(c.esp + 0x34u);  // 0048C3C1 mov ecx, [esp+0x34]
        c.ebp = c.ecx + c.esi * 4;  // 0048C3C5 lea ebp, [ecx+esi*4]
    }
    c.edx = R32(c.ebp);  // 0048C3C8 mov edx, [ebp]
    Push(c, c.ecx);  // 0048C3CB push ecx
    c.eax = c.esp;  // 0048C3CC mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0048C3CE mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0048C3D2 mov [eax], edx
    CallAt(c, 0x004702E0, 0x0048C3D9);  // 0048C3D4 call 0x004702E0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0048C3D9 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0048C3DB add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_0048C405;  // 0048C3E0 jnz 0x0048C405
    Push(c, c.esi);  // 0048C3E2 push esi
    c.ecx = c.esp + 0x38u;  // 0048C3E3 lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048C3EC);  // 0048C3E7 call 0x0045CB70
    c.eax = R32(c.eax);  // 0048C3EC mov eax, [eax]
    Push(c, c.ecx);  // 0048C3EE push ecx
    c.ecx = c.esp;  // 0048C3EF mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0048C3F1 mov [esp+0x18], esp
    W32(c.ecx, c.eax);  // 0048C3F5 mov [ecx], eax
    CallAt(c, 0x00470660, 0x0048C3FC);  // 0048C3F7 call 0x00470660
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0048C3FC mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0048C3FE add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0048C42C;  // 0048C403 jz 0x0048C42C
loc_0048C405:
    c.edx = R32(c.esp + 0x3Cu);  // 0048C405 mov edx, [esp+0x3C]
    c.esi = c.esi + 1u;  // 0048C409 inc esi
    c.eax = 0u;  // 0048C40A xor eax, eax
    c.ebx = c.ebx + 1u;  // 0048C40C inc ebx
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0048C40F setl al
    if (c.eax != 0) goto loc_0048C348;  // 0048C414 jnz 0x0048C348
    c.esi = R32(c.esp + 0x2Cu);  // 0048C41A mov esi, [esp+0x2C]
    c.eax = R32(c.esp + 0x34u);  // 0048C41E mov eax, [esp+0x34]
    W8(c.esi, uint8_t(0x1u));  // 0048C422 mov byte ptr [esi], 0x01
    ua = c.eax; ub = 0u;  // 0048C425 test eax, eax
    goto loc_0048BD8D;  // 0048C427 jmp 0x0048BD8D
loc_0048C42C:
    c.ecx = R32(0x8C6254u);  // 0048C42C mov ecx, [0x008C6254]
    c.edx = R32(0x8C6250u);  // 0048C432 mov edx, [0x008C6250]
    Push(c, c.ecx);  // 0048C438 push ecx
    Push(c, c.edx);  // 0048C439 push edx
    CallAt(c, R32(0x922238u), 0x0048C440);  // 0048C43A call [0x00922238]
    c.esp = c.esp + 0x4u;  // 0048C440 add esp, 0x04
    c.eax = c.esp;  // 0048C443 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0048C445 mov [esp+0x18], esp
    FstpF(c, c.eax);  // 0048C449 fstp [eax]
    c.ecx = R32(0x921D04u);  // 0048C44B mov ecx, [0x00921D04]
    Push(c, 0x1u);  // 0048C451 push 0x01
    Push(c, c.edi);  // 0048C453 push edi
    c.ecx = c.ecx + 0x8A0u;  // 0048C454 add ecx, 0x8A0
    CallAt(c, 0x004B1CF0, 0x0048C45F);  // 0048C45A call 0x004B1CF0
    c.ecx = c.eax;  // 0048C45F mov ecx, eax
    CallAt(c, 0x0045CEE0, 0x0048C466);  // 0048C461 call 0x0045CEE0
    c.eax = R32(c.eax);  // 0048C466 mov eax, [eax]
    Push(c, c.eax);  // 0048C468 push eax
    Push(c, c.esi);  // 0048C469 push esi
    c.ecx = c.esp + 0x40u;  // 0048C46A lea ecx, [esp+0x40]
    CallAt(c, 0x0045CB70, 0x0048C473);  // 0048C46E call 0x0045CB70
    c.edx = R32(c.eax);  // 0048C473 mov edx, [eax]
    Push(c, c.ecx);  // 0048C475 push ecx
    c.ecx = c.esp;  // 0048C476 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0048C478 mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 0048C47C mov [ecx], edx
    CallAt(c, 0x0048AAE0, 0x0048C483);  // 0048C47E call 0x0048AAE0
    c.esp = c.esp + 0xCu;  // 0048C483 add esp, 0x0C
    Push(c, c.esi);  // 0048C486 push esi
    c.ecx = c.esp + 0x38u;  // 0048C487 lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048C490);  // 0048C48B call 0x0045CB70
    c.eax = R32(c.eax);  // 0048C490 mov eax, [eax]
    Push(c, c.ecx);  // 0048C492 push ecx
    c.ecx = c.esp;  // 0048C493 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0048C495 mov [esp+0x18], esp
    W32(c.ecx, c.eax);  // 0048C499 mov [ecx], eax
    CallAt(c, 0x004702E0, 0x0048C4A0);  // 0048C49B call 0x004702E0
    Push(c, c.edi);  // 0048C4A0 push edi
    c.ecx = c.esp + 0x1Cu;  // 0048C4A1 lea ecx, [esp+0x1C]
    Push(c, 0x7FAC8Cu);  // 0048C4A5 push 0x7FAC8C
    Push(c, c.ecx);  // 0048C4AA push ecx
    W8(c.eax, uint8_t(0x1u));  // 0048C4AB mov byte ptr [eax], 0x01
    CallAt(c, 0x0011A7D0, 0x0048C4B3);  // 0048C4AE call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 0048C4B3 add esp, 0x10
    Push(c, c.eax);  // 0048C4B6 push eax
    Push(c, c.esi);  // 0048C4B7 push esi
    c.ecx = c.esp + 0x3Cu;  // 0048C4B8 lea ecx, [esp+0x3C]
    W8(c.esp + 0x2Cu, uint8_t(0x4u));  // 0048C4BC mov byte ptr [esp+0x2C], 0x04
    CallAt(c, 0x0045CB70, 0x0048C4C6);  // 0048C4C1 call 0x0045CB70
    c.edx = R32(c.eax);  // 0048C4C6 mov edx, [eax]
    Push(c, c.ecx);  // 0048C4C8 push ecx
    c.ecx = c.esp;  // 0048C4C9 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0048C4CB mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 0048C4CF mov [ecx], edx
    CallAt(c, 0x0046FFE0, 0x0048C4D6);  // 0048C4D1 call 0x0046FFE0
    c.esp = c.esp + 0x4u;  // 0048C4D6 add esp, 0x04
    c.ecx = c.eax;  // 0048C4D9 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0048C4E0);  // 0048C4DB call 0x0011D600
    c.ecx = c.esp + 0x14u;  // 0048C4E0 lea ecx, [esp+0x14]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 0048C4E4 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x0048C4EE);  // 0048C4E9 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x44u)));  // 0048C4EE mov al, byte ptr [esp+0x44]
    if ((c.eax & 0xFF) == uint32_t(R8(0x921D18u))) {  // 0048C4F8 jnz 0x0048C51C
        Push(c, c.ecx);  // 0048C4FA push ecx
        c.ecx = R32(c.esp + 0x34u);  // 0048C4FB mov ecx, [esp+0x34]
        c.eax = c.esp;  // 0048C4FF mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0048C501 mov [esp+0x1C], esp
        Push(c, 0x46BAA0u);  // 0048C505 push 0x46BAA0
        Push(c, 0x0u);  // 0048C50A push 0x00
        Push(c, 0x0u);  // 0048C50C push 0x00
        Push(c, 0x0u);  // 0048C50E push 0x00
        Push(c, 0x0u);  // 0048C510 push 0x00
        W32(c.eax, c.ecx);  // 0048C512 mov [eax], ecx
        CallAt(c, 0x0011A910, 0x0048C519);  // 0048C514 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0048C519 add esp, 0x18
    }
    Push(c, c.esi);  // 0048C51C push esi
    c.ecx = c.esp + 0x38u;  // 0048C51D lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048C526);  // 0048C521 call 0x0045CB70
    c.ecx = R32(0x921D04u);  // 0048C526 mov ecx, [0x00921D04]
    c.esi = R32(c.eax);  // 0048C52C mov esi, [eax]
    Push(c, c.edi);  // 0048C52E push edi
    c.ecx = c.ecx + 0x8A0u;  // 0048C52F add ecx, 0x8A0
    CallAt(c, 0x004B1CF0, 0x0048C53A);  // 0048C535 call 0x004B1CF0
    W32(c.eax + 0x14u, c.esi);  // 0048C53A mov [eax+0x14], esi
    c.ecx = R32(0x921D04u);  // 0048C53D mov ecx, [0x00921D04]
    Push(c, c.edi);  // 0048C543 push edi
    c.ecx = c.ecx + 0x8A0u;  // 0048C544 add ecx, 0x8A0
    CallAt(c, 0x004B1CF0, 0x0048C54F);  // 0048C54A call 0x004B1CF0
    c.edx = R32(c.esp + 0x10u);  // 0048C54F mov edx, [esp+0x10]
    W32(c.eax + 0x10u, c.edx);  // 0048C553 mov [eax+0x10], edx
loc_0048C556:
    c.esi = R32(c.esp + 0x2Cu);  // 0048C556 mov esi, [esp+0x2C]
    c.eax = R32(c.esp + 0x34u);  // 0048C55A mov eax, [esp+0x34]
    W8(c.esi, uint8_t(0x1u));  // 0048C55E mov byte ptr [esi], 0x01
    ua = c.eax; ub = 0u;  // 0048C561 test eax, eax
    goto loc_0048BD8D;  // 0048C563 jmp 0x0048BD8D
}

// BroLvl_oran_FlakEntriesThreads (0048C570): calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, BroLvl_oran_ReserveEntries24, Scr_Free, Vector24_At_ORAN, DynArray_ReserveIntNeg1_PROLOGUE, BroLvl_oran_StartThread489870_Default, ScrField_1E04C0EB_ORAN, ScrField_16257847_ORAN, ScrField_19C98AF3_ORAN, ScrString_AppendInt, ScriptKeyTable_GetString, ScriptString_Assign, ScriptString_Release, Scr_AddThreadImport, DynArray_Resize, BroLvl_prologue_DynArray_At_Resize, ScrField_C4DEF844_ORAN, ScrIface_Call238, BroLvl_prologue_DynArrayIntNeg1_At, BroLvl_oran_StartThread489870, BroLvl_oran_GetEntKeyD5C6FAD0; the script interface's 0x9223C4, 0x922214, 0x922210, 0x922928, 0x92216C, 0x922238; a loop; an SEH frame
void BroLvl_oran_FlakEntriesThreads(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0048C570 push 0xFFFFFFFF
    Push(c, 0x341541u);  // 0048C572 push 0x341541
    c.eax = R32(c.fs_base);  // 0048C577 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048C57D push eax
    W32(c.fs_base, c.esp);  // 0048C57E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0048C585 sub esp, 0x0C
    Push(c, c.ebx);  // 0048C588 push ebx
    Push(c, c.ebp);  // 0048C589 push ebp
    Push(c, c.esi);  // 0048C58A push esi
    Push(c, c.edi);  // 0048C58B push edi
    c.ebp = 0u;  // 0048C58C xor ebp, ebp
    W32(c.esp + 0x24u, c.ebp);  // 0048C58E mov [esp+0x24], ebp
    CallAt(c, R32(0x9223C4u), 0x0048C598);  // 0048C592 call [0x009223C4]
    W32(c.esp + 0x10u, c.eax);  // 0048C598 mov [esp+0x10], eax
    c.eax = R32(c.esp + 0x30u);  // 0048C59C mov eax, [esp+0x30]
    Push(c, c.eax);  // 0048C5A0 push eax
    CallAt(c, 0x0011DB20, 0x0048C5A6);  // 0048C5A1 call 0x0011DB20
    c.esi = c.eax;  // 0048C5A6 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0048C5A8 add esp, 0x04
    if (c.esi == c.ebp) {  // 0048C5AD jnz 0x0048C5B4
        c.esi = 0x922E94u;  // 0048C5AF mov esi, 0x922E94
    }
    Push(c, 0x19C98AF3u);  // 0048C5B4 push 0x19C98AF3
    c.ecx = c.esi;  // 0048C5B9 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0048C5C0);  // 0048C5BB call 0x0011DB70
    if (c.eax == c.ebp) {  // 0048C5C2 jnz 0x0048C5DF
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0048C5C4 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.ecx & 0xFF)));  // 0048C5CA mov byte ptr [esp+0x14], cl
        c.edx = R32(c.esp + 0x14u);  // 0048C5CE mov edx, [esp+0x14]
        Push(c, c.edx);  // 0048C5D2 push edx
        Push(c, 0x19C98AF3u);  // 0048C5D3 push 0x19C98AF3
        c.ecx = c.esi;  // 0048C5D8 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0048C5DF);  // 0048C5DA call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x1u) {  // 0048C5E2 jnz 0x0048C5EF
        c.eax = R32(c.esp + 0x34u);  // 0048C5E4 mov eax, [esp+0x34]
    ua = c.eax; ub = c.ebp;  // 0048C5E8 cmp eax, ebp
        goto loc_0048C746;  // 0048C5EA jmp 0x0048C746
    }
    c.ecx = R32(0x921D04u);  // 0048C5EF mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x97Cu);  // 0048C5F5 mov eax, [ecx+0x97C]
    c.edx = 0u;  // 0048C5FB xor edx, edx
    c.edi = 0u;  // 0048C5FD xor edi, edi
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 0048C601 setnle dl
    c.eax = c.edx;  // 0048C604 mov eax, edx
    if (c.eax == c.ebp) goto loc_0048C740;  // 0048C608 jz 0x0048C740
    c.esi = 0x1u;  // 0048C60E mov esi, 0x01
    goto loc_0048C620;  // 0048C613 jmp 0x0048C620
loc_0048C620:
    c.eax = R32(c.ecx + 0x97Cu);  // 0048C620 mov eax, [ecx+0x97C]
    ua = c.edi; ub = c.eax;
    c.ebx = c.ecx + 0x974u;  // 0048C628 lea ebx, [ecx+0x974]
    if (ua >= ub) {  // 0048C62E jb 0x0048C642
        c.eax = c.esi + 0x3u;  // 0048C630 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0048C633 push eax
        Push(c, c.esi);  // 0048C634 push esi
        c.ecx = c.ebx;  // 0048C635 mov ecx, ebx
        CallAt(c, 0x004B1AD0, 0x0048C63C);  // 0048C637 call 0x004B1AD0
        c.ecx = R32(0x921D04u);  // 0048C63C mov ecx, [0x00921D04]
    }
    c.eax = R32(c.ebx);  // 0048C642 mov eax, [ebx]
    c.edx = R32(0x8C6240u);  // 0048C644 mov edx, [0x008C6240]
    c.ebx = R32(c.esp + 0x10u);  // 0048C64A mov ebx, [esp+0x10]
    c.eax = c.eax + c.ebp;  // 0048C64E add eax, ebp
    c.eax = R32(c.eax + 0x10u);  // 0048C650 mov eax, [eax+0x10]
    c.eax = c.eax + c.edx;  // 0048C653 add eax, edx
    c.edx = 0u;  // 0048C655 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ebx) < int32_t(c.eax)) ? 1u : 0u);  // 0048C659 setl dl
    c.eax = c.edx;  // 0048C65C mov eax, edx
    if (c.eax == 0) {  // 0048C660 jnz 0x0048C724
        c.eax = R32(c.ecx + 0x97Cu);  // 0048C666 mov eax, [ecx+0x97C]
        ua = c.edi; ub = c.eax;
        c.ebx = c.ecx + 0x974u;  // 0048C66E lea ebx, [ecx+0x974]
        if (ua >= ub) {  // 0048C674 jb 0x0048C688
            c.eax = c.esi + 0x3u;  // 0048C676 lea eax, [esi+0x03]
            Push(c, c.eax);  // 0048C679 push eax
            Push(c, c.esi);  // 0048C67A push esi
            c.ecx = c.ebx;  // 0048C67B mov ecx, ebx
            CallAt(c, 0x004B1AD0, 0x0048C682);  // 0048C67D call 0x004B1AD0
            c.ecx = R32(0x921D04u);  // 0048C682 mov ecx, [0x00921D04]
        }
        c.eax = R32(c.ebx);  // 0048C688 mov eax, [ebx]
        SetLow8(c.edx, uint32_t(R8(c.esp + 0x44u)));  // 0048C68A mov dl, byte ptr [esp+0x44]
        SetLow8(c.ebx, uint32_t(R8(c.eax + c.ebp * 1 + 0xCu)));  // 0048C68E mov bl, byte ptr [eax+ebp*1+0x0C]
        c.eax = c.eax + c.ebp;  // 0048C692 add eax, ebp
        if ((c.ebx & 0xFF) != (c.edx & 0xFF)) {  // 0048C696 jz 0x0048C6DE
            c.eax = R32(c.ecx + 0x97Cu);  // 0048C698 mov eax, [ecx+0x97C]
            ua = c.edi; ub = c.eax;
            c.ebx = c.ecx + 0x974u;  // 0048C6A0 lea ebx, [ecx+0x974]
            if (ua >= ub) {  // 0048C6A6 jb 0x0048C6BA
                c.eax = c.esi + 0x3u;  // 0048C6A8 lea eax, [esi+0x03]
                Push(c, c.eax);  // 0048C6AB push eax
                Push(c, c.esi);  // 0048C6AC push esi
                c.ecx = c.ebx;  // 0048C6AD mov ecx, ebx
                CallAt(c, 0x004B1AD0, 0x0048C6B4);  // 0048C6AF call 0x004B1AD0
                c.ecx = R32(0x921D04u);  // 0048C6B4 mov ecx, [0x00921D04]
            }
            c.eax = R32(c.ebx);  // 0048C6BA mov eax, [ebx]
            c.edx = R32(0x8C6244u);  // 0048C6BC mov edx, [0x008C6244]
            c.ebx = R32(c.esp + 0x10u);  // 0048C6C2 mov ebx, [esp+0x10]
            c.eax = c.eax + c.ebp;  // 0048C6C6 add eax, ebp
            c.eax = R32(c.eax + 0x10u);  // 0048C6C8 mov eax, [eax+0x10]
            c.eax = c.eax + c.edx;  // 0048C6CB add eax, edx
            c.edx = 0u;  // 0048C6CD xor edx, edx
            SetLow8(c.edx, (int32_t(c.ebx) < int32_t(c.eax)) ? 1u : 0u);  // 0048C6D1 setl dl
            c.eax = c.edx;  // 0048C6D4 mov eax, edx
            if (c.eax != 0) goto loc_0048C775;  // 0048C6D8 jnz 0x0048C775
        }
        c.eax = R32(c.ecx + 0x97Cu);  // 0048C6DE mov eax, [ecx+0x97C]
        ua = c.edi; ub = c.eax;
        c.ebx = c.ecx + 0x974u;  // 0048C6E6 lea ebx, [ecx+0x974]
        if (ua >= ub) {  // 0048C6EC jb 0x0048C700
            c.eax = c.esi + 0x3u;  // 0048C6EE lea eax, [esi+0x03]
            Push(c, c.eax);  // 0048C6F1 push eax
            Push(c, c.esi);  // 0048C6F2 push esi
            c.ecx = c.ebx;  // 0048C6F3 mov ecx, ebx
            CallAt(c, 0x004B1AD0, 0x0048C6FA);  // 0048C6F5 call 0x004B1AD0
            c.ecx = R32(0x921D04u);  // 0048C6FA mov ecx, [0x00921D04]
        }
        c.eax = R32(c.ebx);  // 0048C700 mov eax, [ebx]
        c.edx = R32(0x8C6248u);  // 0048C702 mov edx, [0x008C6248]
        c.ebx = R32(c.esp + 0x10u);  // 0048C708 mov ebx, [esp+0x10]
        c.eax = c.eax + c.ebp;  // 0048C70C add eax, ebp
        c.eax = R32(c.eax + 0x10u);  // 0048C70E mov eax, [eax+0x10]
        c.eax = c.eax + c.edx;  // 0048C711 add eax, edx
        c.edx = 0u;  // 0048C713 xor edx, edx
        SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 0048C717 setl dl
        c.eax = c.edx;  // 0048C71A mov eax, edx
        if (c.eax != 0) goto loc_0048CB49;  // 0048C71E jnz 0x0048CB49
    }
    c.eax = R32(c.ecx + 0x97Cu);  // 0048C724 mov eax, [ecx+0x97C]
    c.edi = c.edi + 1u;  // 0048C72A inc edi
    c.edx = 0u;  // 0048C72B xor edx, edx
    c.esi = c.esi + 1u;  // 0048C72D inc esi
    c.ebp = c.ebp + 0x18u;  // 0048C72E add ebp, 0x18
    SetLow8(c.edx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 0048C733 setl dl
    c.eax = c.edx;  // 0048C736 mov eax, edx
    if (c.eax != 0) goto loc_0048C620;  // 0048C73A jnz 0x0048C620
loc_0048C740:
    c.eax = R32(c.esp + 0x34u);  // 0048C740 mov eax, [esp+0x34]
    ua = c.eax; ub = 0u;  // 0048C744 test eax, eax
loc_0048C746:
    c.esi = R32(c.esp + 0x2Cu);  // 0048C746 mov esi, [esp+0x2C]
    W8(c.esi, uint8_t(0x0u));  // 0048C74A mov byte ptr [esi], 0x00
loc_0048C74D:
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0048C74D mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua == ub) goto loc_0048C760;  // 0048C755 jz 0x0048C760 (the zero flag of the test or cmp before each way in)
    Push(c, c.eax);  // 0048C757 push eax
    CallAt(c, 0x002F5E10, 0x0048C75D);  // 0048C758 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0048C75D add esp, 0x04
loc_0048C760:
    c.ecx = R32(c.esp + 0x1Cu);  // 0048C760 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 0048C764 pop edi
    c.eax = c.esi;  // 0048C765 mov eax, esi
    c.esi = Pop(c);  // 0048C767 pop esi
    c.ebp = Pop(c);  // 0048C768 pop ebp
    W32(c.fs_base, c.ecx);  // 0048C769 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0048C770 pop ebx
    c.esp = c.esp + 0x18u;  // 0048C771 add esp, 0x18
    return Ret(c);  // 0048C774 ret
loc_0048C775:
    Push(c, c.edi);  // 0048C775 push edi
    c.ecx = c.ecx + 0x974u;  // 0048C776 add ecx, 0x974
    CallAt(c, 0x004B1CF0, 0x0048C781);  // 0048C77C call 0x004B1CF0
    c.esi = c.eax;  // 0048C781 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0048C783 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0048C788 jnbe 0x0048C795
        Push(c, 0x4u);  // 0048C78A push 0x04
        Push(c, 0x1u);  // 0048C78C push 0x01
        c.ecx = c.esi;  // 0048C78E mov ecx, esi
        CallAt(c, 0x0045C4A0, 0x0048C795);  // 0048C790 call 0x0045C4A0
    }
    c.eax = R32(c.esi);  // 0048C795 mov eax, [esi]
    c.eax = R32(c.eax);  // 0048C797 mov eax, [eax]
    c.ebx = R32(c.esp + 0x30u);  // 0048C799 mov ebx, [esp+0x30]
    Push(c, c.eax);  // 0048C79D push eax
    Push(c, c.ecx);  // 0048C79E push ecx
    c.eax = c.esp;  // 0048C79F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048C7A1 mov [esp+0x1C], esp
    W32(c.eax, c.ebx);  // 0048C7A5 mov [eax], ebx
    CallAt(c, 0x0048AD20, 0x0048C7AC);  // 0048C7A7 call 0x0048AD20
    c.esp = c.esp + 0x4u;  // 0048C7AC add esp, 0x04
    c.eax = c.esp;  // 0048C7AF mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0048C7B1 mov [esp+0x34], esp
    W32(c.eax, c.ebx);  // 0048C7B5 mov [eax], ebx
    CallAt(c, 0x00470010, 0x0048C7BC);  // 0048C7B7 call 0x00470010
    c.ecx = R32(0x921D04u);  // 0048C7BC mov ecx, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 0048C7C2 add esp, 0x04
    Push(c, c.edi);  // 0048C7C5 push edi
    c.ecx = c.ecx + 0x974u;  // 0048C7C6 add ecx, 0x974
    c.esi = c.eax;  // 0048C7CC mov esi, eax
    CallAt(c, 0x004B1CF0, 0x0048C7D3);  // 0048C7CE call 0x004B1CF0
    c.ecx = R32(c.eax + 0x14u);  // 0048C7D3 mov ecx, [eax+0x14]
    Push(c, c.ecx);  // 0048C7D6 push ecx
    c.eax = c.esp;  // 0048C7D7 mov eax, esp
    W32(c.esi, c.ecx);  // 0048C7D9 mov [esi], ecx
    W32(c.esp + 0x34u, c.esp);  // 0048C7DB mov [esp+0x34], esp
    W32(c.eax, c.ebx);  // 0048C7DF mov [eax], ebx
    CallAt(c, 0x00470610, 0x0048C7E6);  // 0048C7E1 call 0x00470610
    W8(c.eax, uint8_t(0x1u));  // 0048C7E6 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 0048C7E9 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0048C7EB mov [esp+0x34], esp
    W32(c.eax, c.ebx);  // 0048C7EF mov [eax], ebx
    CallAt(c, 0x004702E0, 0x0048C7F6);  // 0048C7F1 call 0x004702E0
    Push(c, c.edi);  // 0048C7F6 push edi
    c.edx = c.esp + 0x38u;  // 0048C7F7 lea edx, [esp+0x38]
    Push(c, 0x7FAC90u);  // 0048C7FB push 0x7FAC90
    Push(c, c.edx);  // 0048C800 push edx
    W8(c.eax, uint8_t(0x1u));  // 0048C801 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011A7D0, 0x0048C809);  // 0048C804 call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 0048C809 add esp, 0x10
    Push(c, c.eax);  // 0048C80C push eax
    Push(c, c.ebx);  // 0048C80D push ebx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0048C80E mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011DB20, 0x0048C818);  // 0048C813 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0048C818 add esp, 0x04
    if (c.eax == 0) {  // 0048C81D jnz 0x0048C824
        c.eax = 0x922E94u;  // 0048C81F mov eax, 0x922E94
    }
    Push(c, 0xD5C6FAD0u);  // 0048C824 push 0xD5C6FAD0
    c.ecx = c.eax;  // 0048C829 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0048C830);  // 0048C82B call 0x00458DA0
    c.ecx = c.eax;  // 0048C830 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0048C837);  // 0048C832 call 0x0011D600
    c.ecx = c.esp + 0x30u;  // 0048C837 lea ecx, [esp+0x30]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 0048C83B mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x0048C845);  // 0048C840 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x44u)));  // 0048C845 mov al, byte ptr [esp+0x44]
    if ((c.eax & 0xFF) == uint32_t(R8(0x921D18u))) {  // 0048C84F jnz 0x0048C86F
        Push(c, c.ecx);  // 0048C851 push ecx
        c.eax = c.esp;  // 0048C852 mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 0048C854 mov [esp+0x34], esp
        Push(c, 0x46BAA0u);  // 0048C858 push 0x46BAA0
        Push(c, 0x0u);  // 0048C85D push 0x00
        Push(c, 0x0u);  // 0048C85F push 0x00
        Push(c, 0x0u);  // 0048C861 push 0x00
        Push(c, 0x0u);  // 0048C863 push 0x00
        W32(c.eax, c.ebx);  // 0048C865 mov [eax], ebx
        CallAt(c, 0x0011A910, 0x0048C86C);  // 0048C867 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0048C86C add esp, 0x18
    }
    c.ecx = R32(0x921D04u);  // 0048C86F mov ecx, [0x00921D04]
    Push(c, c.edi);  // 0048C875 push edi
    c.ecx = c.ecx + 0x974u;  // 0048C876 add ecx, 0x974
    CallAt(c, 0x004B1CF0, 0x0048C881);  // 0048C87C call 0x004B1CF0
    W32(c.eax + 0x14u, c.ebx);  // 0048C881 mov [eax+0x14], ebx
    c.ecx = R32(0x921D04u);  // 0048C884 mov ecx, [0x00921D04]
    Push(c, c.edi);  // 0048C88A push edi
    c.ecx = c.ecx + 0x974u;  // 0048C88B add ecx, 0x974
    CallAt(c, 0x004B1CF0, 0x0048C896);  // 0048C891 call 0x004B1CF0
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x44u)));  // 0048C896 mov cl, byte ptr [esp+0x44]
    W8(c.eax + 0xCu, uint8_t((c.ecx & 0xFF)));  // 0048C89A mov byte ptr [eax+0x0C], cl
    c.ecx = R32(0x921D04u);  // 0048C89D mov ecx, [0x00921D04]
    c.edx = R32(0x8C6244u);  // 0048C8A3 mov edx, [0x008C6244]
    c.eax = R32(c.esp + 0x10u);  // 0048C8A9 mov eax, [esp+0x10]
    Push(c, c.edi);  // 0048C8AD push edi
    c.ecx = c.ecx + 0x974u;  // 0048C8AE add ecx, 0x974
    c.esi = c.eax + c.edx * 2;  // 0048C8B4 lea esi, [eax+edx*2]
    CallAt(c, 0x004B1CF0, 0x0048C8BC);  // 0048C8B7 call 0x004B1CF0
    c.edx = R32(c.esp + 0x3Cu);  // 0048C8BC mov edx, [esp+0x3C]
    W32(c.eax + 0x10u, c.esi);  // 0048C8C0 mov [eax+0x10], esi
    c.esi = R32(c.esp + 0x40u);  // 0048C8C3 mov esi, [esp+0x40]
    c.esi = c.esi + 1u;  // 0048C8C7 inc esi
    c.eax = 0u;  // 0048C8C8 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0048C8CC setl al
    if (c.eax == 0) goto loc_0048CB37;  // 0048C8D1 jz 0x0048CB37
    c.ecx = c.esi + 0x1u;  // 0048C8D7 lea ecx, [esi+0x01]
    W32(c.esp + 0x30u, c.ecx);  // 0048C8DA mov [esp+0x30], ecx
    c.edi = c.edi;  // 0048C8DE mov edi, edi
loc_0048C8E0:
    if (c.esi >= R32(c.esp + 0x3Cu)) {  // 0048C8E4 jb 0x0048C8F8
        c.eax = R32(c.esp + 0x30u);  // 0048C8E6 mov eax, [esp+0x30]
        c.ecx = c.eax + 0x3u;  // 0048C8EA lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0048C8ED push ecx
        Push(c, c.eax);  // 0048C8EE push eax
        c.ecx = c.esp + 0x3Cu;  // 0048C8EF lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0048C8F8);  // 0048C8F3 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x34u);  // 0048C8F8 mov edx, [esp+0x34]
    c.eax = R32(c.edx + c.esi * 4);  // 0048C8FC mov eax, [edx+esi*4]
    c.ebp = c.edx + c.esi * 4;  // 0048C8FF lea ebp, [edx+esi*4]
    Push(c, c.eax);  // 0048C902 push eax
    CallAt(c, R32(0x922214u), 0x0048C909);  // 0048C903 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0048C909 add esp, 0x04
    if (c.eax == 0) goto loc_0048C986;  // 0048C90E jz 0x0048C986
    if (c.esi >= R32(c.esp + 0x3Cu)) {  // 0048C914 jb 0x0048C92F
        c.eax = R32(c.esp + 0x30u);  // 0048C916 mov eax, [esp+0x30]
        c.ecx = c.eax + 0x3u;  // 0048C91A lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0048C91D push ecx
        Push(c, c.eax);  // 0048C91E push eax
        c.ecx = c.esp + 0x3Cu;  // 0048C91F lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0048C928);  // 0048C923 call 0x00015A90
        c.edx = R32(c.esp + 0x34u);  // 0048C928 mov edx, [esp+0x34]
        c.ebp = c.edx + c.esi * 4;  // 0048C92C lea ebp, [edx+esi*4]
    }
    c.ebp = R32(c.ebp);  // 0048C92F mov ebp, [ebp]
    Push(c, c.ebp);  // 0048C932 push ebp
    CallAt(c, R32(0x922210u), 0x0048C939);  // 0048C933 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0048C939 add esp, 0x04
    if (c.eax == 0) goto loc_0048C986;  // 0048C93E jz 0x0048C986
    Push(c, c.esi);  // 0048C940 push esi
    c.ecx = c.esp + 0x38u;  // 0048C941 lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048C94A);  // 0048C945 call 0x0045CB70
    c.eax = R32(c.eax);  // 0048C94A mov eax, [eax]
    Push(c, c.ecx);  // 0048C94C push ecx
    c.ecx = c.esp;  // 0048C94D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0048C94F mov [esp+0x18], esp
    W32(c.ecx, c.eax);  // 0048C953 mov [ecx], eax
    CallAt(c, 0x004702E0, 0x0048C95A);  // 0048C955 call 0x004702E0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0048C95A mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0048C95C add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_0048C986;  // 0048C961 jnz 0x0048C986
    Push(c, c.esi);  // 0048C963 push esi
    c.ecx = c.esp + 0x38u;  // 0048C964 lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048C96D);  // 0048C968 call 0x0045CB70
    c.edx = R32(c.eax);  // 0048C96D mov edx, [eax]
    Push(c, c.ecx);  // 0048C96F push ecx
    c.ecx = c.esp;  // 0048C970 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0048C972 mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 0048C976 mov [ecx], edx
    CallAt(c, 0x00470660, 0x0048C97D);  // 0048C978 call 0x00470660
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0048C97D mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0048C97F add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0048C9B5;  // 0048C984 jz 0x0048C9B5
loc_0048C986:
    c.ebp = R32(c.esp + 0x30u);  // 0048C986 mov ebp, [esp+0x30]
    c.edx = R32(c.esp + 0x3Cu);  // 0048C98A mov edx, [esp+0x3C]
    c.esi = c.esi + 1u;  // 0048C98E inc esi
    c.ebp = c.ebp + 1u;  // 0048C98F inc ebp
    c.eax = 0u;  // 0048C990 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0048C994 setl al
    W32(c.esp + 0x30u, c.ebp);  // 0048C997 mov [esp+0x30], ebp
    if (c.eax != 0) goto loc_0048C8E0;  // 0048C99D jnz 0x0048C8E0
    c.esi = R32(c.esp + 0x2Cu);  // 0048C9A3 mov esi, [esp+0x2C]
    c.eax = R32(c.esp + 0x34u);  // 0048C9A7 mov eax, [esp+0x34]
    W8(c.esi, uint8_t(0x1u));  // 0048C9AB mov byte ptr [esi], 0x01
    ua = c.eax; ub = 0u;  // 0048C9AE test eax, eax
    goto loc_0048C74D;  // 0048C9B0 jmp 0x0048C74D
loc_0048C9B5:
    c.eax = R32(0x8C6254u);  // 0048C9B5 mov eax, [0x008C6254]
    c.ecx = R32(0x8C6250u);  // 0048C9BA mov ecx, [0x008C6250]
    Push(c, c.eax);  // 0048C9C0 push eax
    Push(c, c.ecx);  // 0048C9C1 push ecx
    CallAt(c, 0x0011A5D0, 0x0048C9C7);  // 0048C9C2 call 0x0011A5D0
    c.esp = c.esp + 0x4u;  // 0048C9C7 add esp, 0x04
    c.eax = c.esp;  // 0048C9CA mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0048C9CC mov [esp+0x34], esp
    FstpF(c, c.eax);  // 0048C9D0 fstp [eax]
    c.ecx = R32(0x921D04u);  // 0048C9D2 mov ecx, [0x00921D04]
    Push(c, 0x1u);  // 0048C9D8 push 0x01
    Push(c, c.edi);  // 0048C9DA push edi
    c.ecx = c.ecx + 0x974u;  // 0048C9DB add ecx, 0x974
    CallAt(c, 0x004B1CF0, 0x0048C9E6);  // 0048C9E1 call 0x004B1CF0
    c.ecx = c.eax;  // 0048C9E6 mov ecx, eax
    CallAt(c, 0x0045CEE0, 0x0048C9ED);  // 0048C9E8 call 0x0045CEE0
    c.edx = R32(c.eax);  // 0048C9ED mov edx, [eax]
    Push(c, c.edx);  // 0048C9EF push edx
    Push(c, c.esi);  // 0048C9F0 push esi
    c.ecx = c.esp + 0x40u;  // 0048C9F1 lea ecx, [esp+0x40]
    CallAt(c, 0x0045CB70, 0x0048C9FA);  // 0048C9F5 call 0x0045CB70
    c.eax = R32(c.eax);  // 0048C9FA mov eax, [eax]
    Push(c, c.ecx);  // 0048C9FC push ecx
    c.ecx = c.esp;  // 0048C9FD mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0048C9FF mov [esp+0x3C], esp
    W32(c.ecx, c.eax);  // 0048CA03 mov [ecx], eax
    CallAt(c, 0x0048AAE0, 0x0048CA0A);  // 0048CA05 call 0x0048AAE0
    c.esp = c.esp + 0xCu;  // 0048CA0A add esp, 0x0C
    Push(c, c.esi);  // 0048CA0D push esi
    c.ecx = c.esp + 0x38u;  // 0048CA0E lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048CA17);  // 0048CA12 call 0x0045CB70
    c.edx = R32(c.eax);  // 0048CA17 mov edx, [eax]
    Push(c, c.ecx);  // 0048CA19 push ecx
    c.ecx = c.esp;  // 0048CA1A mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0048CA1C mov [esp+0x34], esp
    W32(c.ecx, c.edx);  // 0048CA20 mov [ecx], edx
    CallAt(c, 0x00470610, 0x0048CA27);  // 0048CA22 call 0x00470610
    c.esp = c.esp + 0x4u;  // 0048CA27 add esp, 0x04
    Push(c, c.esi);  // 0048CA2A push esi
    c.ecx = c.esp + 0x38u;  // 0048CA2B lea ecx, [esp+0x38]
    W8(c.eax, uint8_t(0x1u));  // 0048CA2F mov byte ptr [eax], 0x01
    CallAt(c, 0x0045CB70, 0x0048CA37);  // 0048CA32 call 0x0045CB70
    c.eax = R32(c.eax);  // 0048CA37 mov eax, [eax]
    Push(c, c.ecx);  // 0048CA39 push ecx
    c.ecx = c.esp;  // 0048CA3A mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0048CA3C mov [esp+0x34], esp
    W32(c.ecx, c.eax);  // 0048CA40 mov [ecx], eax
    CallAt(c, 0x004702E0, 0x0048CA47);  // 0048CA42 call 0x004702E0
    Push(c, c.edi);  // 0048CA47 push edi
    c.ecx = c.esp + 0x38u;  // 0048CA48 lea ecx, [esp+0x38]
    Push(c, 0x7FAC90u);  // 0048CA4C push 0x7FAC90
    Push(c, c.ecx);  // 0048CA51 push ecx
    W8(c.eax, uint8_t(0x1u));  // 0048CA52 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011A7D0, 0x0048CA5A);  // 0048CA55 call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 0048CA5A add esp, 0x10
    Push(c, c.eax);  // 0048CA5D push eax
    Push(c, c.esi);  // 0048CA5E push esi
    c.ecx = c.esp + 0x3Cu;  // 0048CA5F lea ecx, [esp+0x3C]
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 0048CA63 mov byte ptr [esp+0x2C], 0x02
    CallAt(c, 0x0045CB70, 0x0048CA6D);  // 0048CA68 call 0x0045CB70
    c.edx = R32(c.eax);  // 0048CA6D mov edx, [eax]
    Push(c, c.ecx);  // 0048CA6F push ecx
    c.ecx = c.esp;  // 0048CA70 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048CA72 mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 0048CA76 mov [ecx], edx
    CallAt(c, 0x0046FFE0, 0x0048CA7D);  // 0048CA78 call 0x0046FFE0
    c.esp = c.esp + 0x4u;  // 0048CA7D add esp, 0x04
    c.ecx = c.eax;  // 0048CA80 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0048CA87);  // 0048CA82 call 0x0011D600
    c.ecx = c.esp + 0x30u;  // 0048CA87 lea ecx, [esp+0x30]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 0048CA8B mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x0048CA95);  // 0048CA90 call 0x0011D640
    Push(c, c.ecx);  // 0048CA95 push ecx
    c.eax = c.esp;  // 0048CA96 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0048CA98 mov [esp+0x34], esp
    W32(c.eax, c.ebx);  // 0048CA9C mov [eax], ebx
    CallAt(c, 0x00470010, 0x0048CAA3);  // 0048CA9E call 0x00470010
    c.esp = c.esp + 0x4u;  // 0048CAA3 add esp, 0x04
    c.ebp = c.eax;  // 0048CAA6 mov ebp, eax
    Push(c, c.esi);  // 0048CAA8 push esi
    c.ecx = c.esp + 0x38u;  // 0048CAA9 lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048CAB2);  // 0048CAAD call 0x0045CB70
    c.eax = R32(c.eax);  // 0048CAB2 mov eax, [eax]
    Push(c, c.ecx);  // 0048CAB4 push ecx
    c.ecx = c.esp;  // 0048CAB5 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0048CAB7 mov [esp+0x34], esp
    W32(c.ecx, c.eax);  // 0048CABB mov [ecx], eax
    CallAt(c, 0x00470010, 0x0048CAC2);  // 0048CABD call 0x00470010
    c.ecx = R32(c.ebp);  // 0048CAC2 mov ecx, [ebp]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x48u)));  // 0048CAC5 mov dl, byte ptr [esp+0x48]
    W32(c.eax, c.ecx);  // 0048CAC9 mov [eax], ecx
    SetLow8(c.eax, uint32_t(R8(0x921D18u)));  // 0048CACB mov al, byte ptr [0x00921D18]
    c.esp = c.esp + 0x4u;  // 0048CAD0 add esp, 0x04
    if ((c.edx & 0xFF) == (c.eax & 0xFF)) {  // 0048CAD5 jnz 0x0048CAF5
        Push(c, c.ecx);  // 0048CAD7 push ecx
        c.eax = c.esp;  // 0048CAD8 mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 0048CADA mov [esp+0x34], esp
        Push(c, 0x46BAA0u);  // 0048CADE push 0x46BAA0
        Push(c, 0x0u);  // 0048CAE3 push 0x00
        Push(c, 0x0u);  // 0048CAE5 push 0x00
        Push(c, 0x0u);  // 0048CAE7 push 0x00
        Push(c, 0x0u);  // 0048CAE9 push 0x00
        W32(c.eax, c.ebx);  // 0048CAEB mov [eax], ebx
        CallAt(c, 0x0011A910, 0x0048CAF2);  // 0048CAED call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0048CAF2 add esp, 0x18
    }
    Push(c, c.esi);  // 0048CAF5 push esi
    c.ecx = c.esp + 0x38u;  // 0048CAF6 lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048CAFF);  // 0048CAFA call 0x0045CB70
    c.ecx = R32(0x921D04u);  // 0048CAFF mov ecx, [0x00921D04]
    c.esi = R32(c.eax);  // 0048CB05 mov esi, [eax]
    Push(c, c.edi);  // 0048CB07 push edi
    c.ecx = c.ecx + 0x974u;  // 0048CB08 add ecx, 0x974
    CallAt(c, 0x004B1CF0, 0x0048CB13);  // 0048CB0E call 0x004B1CF0
    c.ecx = R32(c.esp + 0x10u);  // 0048CB13 mov ecx, [esp+0x10]
    W32(c.eax + 0x14u, c.esi);  // 0048CB17 mov [eax+0x14], esi
    c.eax = R32(0x8C6244u);  // 0048CB1A mov eax, [0x008C6244]
    c.esi = c.ecx + c.eax * 2;  // 0048CB1F lea esi, [ecx+eax*2]
    c.ecx = R32(0x921D04u);  // 0048CB22 mov ecx, [0x00921D04]
    Push(c, c.edi);  // 0048CB28 push edi
    c.ecx = c.ecx + 0x974u;  // 0048CB29 add ecx, 0x974
    CallAt(c, 0x004B1CF0, 0x0048CB34);  // 0048CB2F call 0x004B1CF0
    W32(c.eax + 0x10u, c.esi);  // 0048CB34 mov [eax+0x10], esi
loc_0048CB37:
    c.esi = R32(c.esp + 0x2Cu);  // 0048CB37 mov esi, [esp+0x2C]
    c.eax = R32(c.esp + 0x34u);  // 0048CB3B mov eax, [esp+0x34]
    W8(c.esi, uint8_t(0x1u));  // 0048CB3F mov byte ptr [esi], 0x01
    ua = c.eax; ub = 0u;  // 0048CB42 test eax, eax
    goto loc_0048C74D;  // 0048CB44 jmp 0x0048C74D
loc_0048CB49:
    c.eax = R32(c.ecx + 0x97Cu);  // 0048CB49 mov eax, [ecx+0x97C]
    ua = c.edi; ub = c.eax;
    c.esi = c.ecx + 0x974u;  // 0048CB51 lea esi, [ecx+0x974]
    if (ua >= ub) {  // 0048CB57 jb 0x0048CB68
        c.edx = c.edi + 0x4u;  // 0048CB59 lea edx, [edi+0x04]
        Push(c, c.edx);  // 0048CB5C push edx
        c.eax = c.edi + 0x1u;  // 0048CB5D lea eax, [edi+0x01]
        Push(c, c.eax);  // 0048CB60 push eax
        c.ecx = c.esi;  // 0048CB61 mov ecx, esi
        CallAt(c, 0x004B1AD0, 0x0048CB68);  // 0048CB63 call 0x004B1AD0
    }
    c.esi = R32(c.esi);  // 0048CB68 mov esi, [esi]
    c.ebp = c.edi + c.edi * 2;  // 0048CB6A lea ebp, [edi+edi*2]
    c.ebp = c.ebp << 3u;  // 0048CB6D shl ebp, 0x03
    c.eax = R32(c.esi + c.ebp * 1 + 0x8u);  // 0048CB70 mov eax, [esi+ebp*1+0x08]
    c.esi = c.esi + c.ebp;  // 0048CB74 add esi, ebp
    if (int32_t(c.eax) == 0) {  // 0048CB78 jnbe 0x0048CB85
        Push(c, 0x4u);  // 0048CB7A push 0x04
        Push(c, 0x1u);  // 0048CB7C push 0x01
        c.ecx = c.esi;  // 0048CB7E mov ecx, esi
        CallAt(c, 0x0045C4A0, 0x0048CB85);  // 0048CB80 call 0x0045C4A0
    }
    c.esi = R32(c.esi);  // 0048CB85 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EACu));  // 0048CB87 movss xmm0, dword ptr [0x00922EAC]
    c.ebx = R32(c.esi);  // 0048CB8F mov ebx, [esi]
    Push(c, 0x14u);  // 0048CB91 push 0x14
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0048CB93 movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x0048CB9F);  // 0048CB99 call [0x00922928]
    c.esi = R32(c.esp + 0x34u);  // 0048CB9F mov esi, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 0048CBA3 add esp, 0x04
    if (c.eax != 0) {  // 0048CBA8 jz 0x0048CBC6
        c.ecx = R32(c.esp + 0x14u);  // 0048CBAA mov ecx, [esp+0x14]
        W32(c.eax, 0x7F8FE8u);  // 0048CBAE mov dword ptr [eax], 0x7F8FE8
        W32(c.eax + 0x4u, 0x489870u);  // 0048CBB4 mov dword ptr [eax+0x04], 0x489870
        W32(c.eax + 0x8u, c.esi);  // 0048CBBB mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 0048CBBE mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.ecx);  // 0048CBC1 mov [eax+0x10], ecx
        goto loc_0048CBC8;  // 0048CBC4 jmp 0x0048CBC8
    }
    c.eax = 0u;  // 0048CBC6 xor eax, eax
loc_0048CBC8:
    Push(c, 0x0u);  // 0048CBC8 push 0x00
    Push(c, c.eax);  // 0048CBCA push eax
    Push(c, c.esi);  // 0048CBCB push esi
    Push(c, 0x0u);  // 0048CBCC push 0x00
    Push(c, 0x0u);  // 0048CBCE push 0x00
    Push(c, 0x0u);  // 0048CBD0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0048CBD8);  // 0048CBD2 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0048CBD8 add esp, 0x14
    c.eax = c.esp;  // 0048CBDB mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0048CBDD mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0048CBE1 mov [eax], esi
    CallAt(c, 0x004702E0, 0x0048CBE8);  // 0048CBE3 call 0x004702E0
    Push(c, c.edi);  // 0048CBE8 push edi
    c.edx = c.esp + 0x1Cu;  // 0048CBE9 lea edx, [esp+0x1C]
    Push(c, 0x7FAC90u);  // 0048CBED push 0x7FAC90
    Push(c, c.edx);  // 0048CBF2 push edx
    W8(c.eax, uint8_t(0x1u));  // 0048CBF3 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011A7D0, 0x0048CBFB);  // 0048CBF6 call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 0048CBFB add esp, 0x10
    Push(c, c.eax);  // 0048CBFE push eax
    Push(c, c.esi);  // 0048CBFF push esi
    W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 0048CC00 mov byte ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011DB20, 0x0048CC0A);  // 0048CC05 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0048CC0A add esp, 0x04
    if (c.eax == 0) {  // 0048CC0F jnz 0x0048CC16
        c.eax = 0x922E94u;  // 0048CC11 mov eax, 0x922E94
    }
    Push(c, 0xD5C6FAD0u);  // 0048CC16 push 0xD5C6FAD0
    c.ecx = c.eax;  // 0048CC1B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0048CC22);  // 0048CC1D call 0x00458DA0
    c.ecx = c.eax;  // 0048CC22 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0048CC29);  // 0048CC24 call 0x0011D600
    c.ecx = c.esp + 0x14u;  // 0048CC29 lea ecx, [esp+0x14]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 0048CC2D mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x0048CC37);  // 0048CC32 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x44u)));  // 0048CC37 mov al, byte ptr [esp+0x44]
    if ((c.eax & 0xFF) == uint32_t(R8(0x921D18u))) {  // 0048CC41 jnz 0x0048CC61
        Push(c, c.ecx);  // 0048CC43 push ecx
        c.eax = c.esp;  // 0048CC44 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0048CC46 mov [esp+0x18], esp
        Push(c, 0x46BAA0u);  // 0048CC4A push 0x46BAA0
        Push(c, 0x0u);  // 0048CC4F push 0x00
        Push(c, 0x0u);  // 0048CC51 push 0x00
        Push(c, 0x0u);  // 0048CC53 push 0x00
        Push(c, 0x0u);  // 0048CC55 push 0x00
        W32(c.eax, c.esi);  // 0048CC57 mov [eax], esi
        CallAt(c, 0x0011A910, 0x0048CC5E);  // 0048CC59 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0048CC5E add esp, 0x18
    }
    c.ebx = R32(0x921D04u);  // 0048CC61 mov ebx, [0x00921D04]
    c.eax = R32(c.ebx + 0x97Cu);  // 0048CC67 mov eax, [ebx+0x97C]
    c.ebx = c.ebx + 0x974u;  // 0048CC6D add ebx, 0x974
    if (c.edi >= c.eax) {  // 0048CC75 jb 0x0048CC86
        c.ecx = c.edi + 0x4u;  // 0048CC77 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 0048CC7A push ecx
        c.edx = c.edi + 0x1u;  // 0048CC7B lea edx, [edi+0x01]
        Push(c, c.edx);  // 0048CC7E push edx
        c.ecx = c.ebx;  // 0048CC7F mov ecx, ebx
        CallAt(c, 0x004B1AD0, 0x0048CC86);  // 0048CC81 call 0x004B1AD0
    }
    c.eax = R32(c.ebx);  // 0048CC86 mov eax, [ebx]
    c.eax = c.eax + c.ebp;  // 0048CC88 add eax, ebp
    W32(c.eax + 0x14u, c.esi);  // 0048CC8A mov [eax+0x14], esi
    c.esi = R32(0x921D04u);  // 0048CC8D mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x97Cu);  // 0048CC93 mov eax, [esi+0x97C]
    c.esi = c.esi + 0x974u;  // 0048CC99 add esi, 0x974
    if (c.edi >= c.eax) {  // 0048CCA1 jb 0x0048CCB2
        c.eax = c.edi + 0x4u;  // 0048CCA3 lea eax, [edi+0x04]
        Push(c, c.eax);  // 0048CCA6 push eax
        c.ecx = c.edi + 0x1u;  // 0048CCA7 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 0048CCAA push ecx
        c.ecx = c.esi;  // 0048CCAB mov ecx, esi
        CallAt(c, 0x004B1AD0, 0x0048CCB2);  // 0048CCAD call 0x004B1AD0
    }
    c.eax = R32(c.esi);  // 0048CCB2 mov eax, [esi]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x44u)));  // 0048CCB4 mov dl, byte ptr [esp+0x44]
    c.eax = c.eax + c.ebp;  // 0048CCB8 add eax, ebp
    W8(c.eax + 0xCu, uint8_t((c.edx & 0xFF)));  // 0048CCBA mov byte ptr [eax+0x0C], dl
    c.esi = R32(0x921D04u);  // 0048CCBD mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x97Cu);  // 0048CCC3 mov eax, [esi+0x97C]
    c.esi = c.esi + 0x974u;  // 0048CCC9 add esi, 0x974
    if (c.edi >= c.eax) {  // 0048CCD1 jb 0x0048CCE2
        c.eax = c.edi + 0x4u;  // 0048CCD3 lea eax, [edi+0x04]
        Push(c, c.eax);  // 0048CCD6 push eax
        c.ecx = c.edi + 0x1u;  // 0048CCD7 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 0048CCDA push ecx
        c.ecx = c.esi;  // 0048CCDB mov ecx, esi
        CallAt(c, 0x004B1AD0, 0x0048CCE2);  // 0048CCDD call 0x004B1AD0
    }
    c.eax = R32(c.esi);  // 0048CCE2 mov eax, [esi]
    c.edx = R32(c.esp + 0x10u);  // 0048CCE4 mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0x40u);  // 0048CCE8 mov esi, [esp+0x40]
    c.eax = c.eax + c.ebp;  // 0048CCEC add eax, ebp
    W32(c.eax + 0x10u, c.edx);  // 0048CCEE mov [eax+0x10], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0048CCF1 mov edx, [esp+0x3C]
    c.esi = c.esi + 1u;  // 0048CCF5 inc esi
    c.eax = 0u;  // 0048CCF6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0048CCFA setl al
    if (c.eax == 0) goto loc_0048CF16;  // 0048CCFF jz 0x0048CF16
    c.ebx = c.esi + 0x1u;  // 0048CD05 lea ebx, [esi+0x01]
loc_0048CD08:
    if (c.esi < R32(c.esp + 0x3Cu)) {  // 0048CD0C jnb 0x0048CD17
        c.eax = R32(c.esp + 0x34u);  // 0048CD0E mov eax, [esp+0x34]
        c.ebp = c.eax + c.esi * 4;  // 0048CD12 lea ebp, [eax+esi*4]
        goto loc_0048CD2C;  // 0048CD15 jmp 0x0048CD2C
    }
    c.ecx = c.ebx + 0x3u;  // 0048CD17 lea ecx, [ebx+0x03]
    Push(c, c.ecx);  // 0048CD1A push ecx
    Push(c, c.ebx);  // 0048CD1B push ebx
    c.ecx = c.esp + 0x3Cu;  // 0048CD1C lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x0048CD25);  // 0048CD20 call 0x00015A90
    c.edx = R32(c.esp + 0x34u);  // 0048CD25 mov edx, [esp+0x34]
    c.ebp = c.edx + c.esi * 4;  // 0048CD29 lea ebp, [edx+esi*4]
loc_0048CD2C:
    c.eax = R32(c.ebp);  // 0048CD2C mov eax, [ebp]
    Push(c, c.eax);  // 0048CD2F push eax
    CallAt(c, R32(0x922214u), 0x0048CD36);  // 0048CD30 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0048CD36 add esp, 0x04
    if (c.eax == 0) goto loc_0048CDC5;  // 0048CD3B jz 0x0048CDC5
    if (c.esi >= R32(c.esp + 0x3Cu)) {  // 0048CD45 jb 0x0048CD5C
        c.ecx = c.ebx + 0x3u;  // 0048CD47 lea ecx, [ebx+0x03]
        Push(c, c.ecx);  // 0048CD4A push ecx
        Push(c, c.ebx);  // 0048CD4B push ebx
        c.ecx = c.esp + 0x3Cu;  // 0048CD4C lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0048CD55);  // 0048CD50 call 0x00015A90
        c.edx = R32(c.esp + 0x34u);  // 0048CD55 mov edx, [esp+0x34]
        c.ebp = c.edx + c.esi * 4;  // 0048CD59 lea ebp, [edx+esi*4]
    }
    c.eax = R32(c.ebp);  // 0048CD5C mov eax, [ebp]
    Push(c, c.eax);  // 0048CD5F push eax
    CallAt(c, R32(0x922210u), 0x0048CD66);  // 0048CD60 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0048CD66 add esp, 0x04
    if (c.eax == 0) goto loc_0048CDC5;  // 0048CD6B jz 0x0048CDC5
    if (c.esi >= R32(c.esp + 0x3Cu)) {  // 0048CD71 jb 0x0048CD88
        c.eax = c.ebx + 0x3u;  // 0048CD73 lea eax, [ebx+0x03]
        Push(c, c.eax);  // 0048CD76 push eax
        Push(c, c.ebx);  // 0048CD77 push ebx
        c.ecx = c.esp + 0x3Cu;  // 0048CD78 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0048CD81);  // 0048CD7C call 0x00015A90
        c.ecx = R32(c.esp + 0x34u);  // 0048CD81 mov ecx, [esp+0x34]
        c.ebp = c.ecx + c.esi * 4;  // 0048CD85 lea ebp, [ecx+esi*4]
    }
    c.edx = R32(c.ebp);  // 0048CD88 mov edx, [ebp]
    Push(c, c.ecx);  // 0048CD8B push ecx
    c.eax = c.esp;  // 0048CD8C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0048CD8E mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0048CD92 mov [eax], edx
    CallAt(c, 0x004702E0, 0x0048CD99);  // 0048CD94 call 0x004702E0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0048CD99 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0048CD9B add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_0048CDC5;  // 0048CDA0 jnz 0x0048CDC5
    Push(c, c.esi);  // 0048CDA2 push esi
    c.ecx = c.esp + 0x38u;  // 0048CDA3 lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048CDAC);  // 0048CDA7 call 0x0045CB70
    c.eax = R32(c.eax);  // 0048CDAC mov eax, [eax]
    Push(c, c.ecx);  // 0048CDAE push ecx
    c.ecx = c.esp;  // 0048CDAF mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0048CDB1 mov [esp+0x18], esp
    W32(c.ecx, c.eax);  // 0048CDB5 mov [ecx], eax
    CallAt(c, 0x00470660, 0x0048CDBC);  // 0048CDB7 call 0x00470660
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0048CDBC mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0048CDBE add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0048CDEC;  // 0048CDC3 jz 0x0048CDEC
loc_0048CDC5:
    c.edx = R32(c.esp + 0x3Cu);  // 0048CDC5 mov edx, [esp+0x3C]
    c.esi = c.esi + 1u;  // 0048CDC9 inc esi
    c.eax = 0u;  // 0048CDCA xor eax, eax
    c.ebx = c.ebx + 1u;  // 0048CDCC inc ebx
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0048CDCF setl al
    if (c.eax != 0) goto loc_0048CD08;  // 0048CDD4 jnz 0x0048CD08
    c.esi = R32(c.esp + 0x2Cu);  // 0048CDDA mov esi, [esp+0x2C]
    c.eax = R32(c.esp + 0x34u);  // 0048CDDE mov eax, [esp+0x34]
    W8(c.esi, uint8_t(0x1u));  // 0048CDE2 mov byte ptr [esi], 0x01
    ua = c.eax; ub = 0u;  // 0048CDE5 test eax, eax
    goto loc_0048C74D;  // 0048CDE7 jmp 0x0048C74D
loc_0048CDEC:
    c.ecx = R32(0x8C6254u);  // 0048CDEC mov ecx, [0x008C6254]
    c.edx = R32(0x8C6250u);  // 0048CDF2 mov edx, [0x008C6250]
    Push(c, c.ecx);  // 0048CDF8 push ecx
    Push(c, c.edx);  // 0048CDF9 push edx
    CallAt(c, R32(0x922238u), 0x0048CE00);  // 0048CDFA call [0x00922238]
    c.esp = c.esp + 0x4u;  // 0048CE00 add esp, 0x04
    c.eax = c.esp;  // 0048CE03 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0048CE05 mov [esp+0x18], esp
    FstpF(c, c.eax);  // 0048CE09 fstp [eax]
    c.ecx = R32(0x921D04u);  // 0048CE0B mov ecx, [0x00921D04]
    Push(c, 0x1u);  // 0048CE11 push 0x01
    Push(c, c.edi);  // 0048CE13 push edi
    c.ecx = c.ecx + 0x974u;  // 0048CE14 add ecx, 0x974
    CallAt(c, 0x004B1CF0, 0x0048CE1F);  // 0048CE1A call 0x004B1CF0
    c.ecx = c.eax;  // 0048CE1F mov ecx, eax
    CallAt(c, 0x0045CEE0, 0x0048CE26);  // 0048CE21 call 0x0045CEE0
    c.eax = R32(c.eax);  // 0048CE26 mov eax, [eax]
    Push(c, c.eax);  // 0048CE28 push eax
    Push(c, c.esi);  // 0048CE29 push esi
    c.ecx = c.esp + 0x40u;  // 0048CE2A lea ecx, [esp+0x40]
    CallAt(c, 0x0045CB70, 0x0048CE33);  // 0048CE2E call 0x0045CB70
    c.edx = R32(c.eax);  // 0048CE33 mov edx, [eax]
    Push(c, c.ecx);  // 0048CE35 push ecx
    c.ecx = c.esp;  // 0048CE36 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0048CE38 mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 0048CE3C mov [ecx], edx
    CallAt(c, 0x0048AAE0, 0x0048CE43);  // 0048CE3E call 0x0048AAE0
    c.esp = c.esp + 0xCu;  // 0048CE43 add esp, 0x0C
    Push(c, c.esi);  // 0048CE46 push esi
    c.ecx = c.esp + 0x38u;  // 0048CE47 lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048CE50);  // 0048CE4B call 0x0045CB70
    c.eax = R32(c.eax);  // 0048CE50 mov eax, [eax]
    Push(c, c.ecx);  // 0048CE52 push ecx
    c.ecx = c.esp;  // 0048CE53 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0048CE55 mov [esp+0x18], esp
    W32(c.ecx, c.eax);  // 0048CE59 mov [ecx], eax
    CallAt(c, 0x004702E0, 0x0048CE60);  // 0048CE5B call 0x004702E0
    Push(c, c.edi);  // 0048CE60 push edi
    c.ecx = c.esp + 0x1Cu;  // 0048CE61 lea ecx, [esp+0x1C]
    Push(c, 0x7FAC90u);  // 0048CE65 push 0x7FAC90
    Push(c, c.ecx);  // 0048CE6A push ecx
    W8(c.eax, uint8_t(0x1u));  // 0048CE6B mov byte ptr [eax], 0x01
    CallAt(c, 0x0011A7D0, 0x0048CE73);  // 0048CE6E call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 0048CE73 add esp, 0x10
    Push(c, c.eax);  // 0048CE76 push eax
    Push(c, c.esi);  // 0048CE77 push esi
    c.ecx = c.esp + 0x3Cu;  // 0048CE78 lea ecx, [esp+0x3C]
    W8(c.esp + 0x2Cu, uint8_t(0x4u));  // 0048CE7C mov byte ptr [esp+0x2C], 0x04
    CallAt(c, 0x0045CB70, 0x0048CE86);  // 0048CE81 call 0x0045CB70
    c.edx = R32(c.eax);  // 0048CE86 mov edx, [eax]
    Push(c, c.ecx);  // 0048CE88 push ecx
    c.ecx = c.esp;  // 0048CE89 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0048CE8B mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 0048CE8F mov [ecx], edx
    CallAt(c, 0x0046FFE0, 0x0048CE96);  // 0048CE91 call 0x0046FFE0
    c.esp = c.esp + 0x4u;  // 0048CE96 add esp, 0x04
    c.ecx = c.eax;  // 0048CE99 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0048CEA0);  // 0048CE9B call 0x0011D600
    c.ecx = c.esp + 0x14u;  // 0048CEA0 lea ecx, [esp+0x14]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 0048CEA4 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x0048CEAE);  // 0048CEA9 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x44u)));  // 0048CEAE mov al, byte ptr [esp+0x44]
    if ((c.eax & 0xFF) == uint32_t(R8(0x921D18u))) {  // 0048CEB8 jnz 0x0048CEDC
        Push(c, c.ecx);  // 0048CEBA push ecx
        c.ecx = R32(c.esp + 0x34u);  // 0048CEBB mov ecx, [esp+0x34]
        c.eax = c.esp;  // 0048CEBF mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0048CEC1 mov [esp+0x1C], esp
        Push(c, 0x46BAA0u);  // 0048CEC5 push 0x46BAA0
        Push(c, 0x0u);  // 0048CECA push 0x00
        Push(c, 0x0u);  // 0048CECC push 0x00
        Push(c, 0x0u);  // 0048CECE push 0x00
        Push(c, 0x0u);  // 0048CED0 push 0x00
        W32(c.eax, c.ecx);  // 0048CED2 mov [eax], ecx
        CallAt(c, 0x0011A910, 0x0048CED9);  // 0048CED4 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0048CED9 add esp, 0x18
    }
    Push(c, c.esi);  // 0048CEDC push esi
    c.ecx = c.esp + 0x38u;  // 0048CEDD lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048CEE6);  // 0048CEE1 call 0x0045CB70
    c.ecx = R32(0x921D04u);  // 0048CEE6 mov ecx, [0x00921D04]
    c.esi = R32(c.eax);  // 0048CEEC mov esi, [eax]
    Push(c, c.edi);  // 0048CEEE push edi
    c.ecx = c.ecx + 0x974u;  // 0048CEEF add ecx, 0x974
    CallAt(c, 0x004B1CF0, 0x0048CEFA);  // 0048CEF5 call 0x004B1CF0
    W32(c.eax + 0x14u, c.esi);  // 0048CEFA mov [eax+0x14], esi
    c.ecx = R32(0x921D04u);  // 0048CEFD mov ecx, [0x00921D04]
    Push(c, c.edi);  // 0048CF03 push edi
    c.ecx = c.ecx + 0x974u;  // 0048CF04 add ecx, 0x974
    CallAt(c, 0x004B1CF0, 0x0048CF0F);  // 0048CF0A call 0x004B1CF0
    c.edx = R32(c.esp + 0x10u);  // 0048CF0F mov edx, [esp+0x10]
    W32(c.eax + 0x10u, c.edx);  // 0048CF13 mov [eax+0x10], edx
loc_0048CF16:
    c.esi = R32(c.esp + 0x2Cu);  // 0048CF16 mov esi, [esp+0x2C]
    c.eax = R32(c.esp + 0x34u);  // 0048CF1A mov eax, [esp+0x34]
    W8(c.esi, uint8_t(0x1u));  // 0048CF1E mov byte ptr [esi], 0x01
    ua = c.eax; ub = 0u;  // 0048CF21 test eax, eax
    goto loc_0048C74D;  // 0048CF23 jmp 0x0048C74D
}

// BroLvl_oran_InitHalftrackPassengerTable (00498890): fills the level object's hash map (hash to value), oran_halftrack_passenger1; the texts oran_halftrack_passenger1; calls StringMap_Index_PROLOGUE_461120, ScriptString_SetText, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE
void BroLvl_oran_InitHalftrackPassengerTable(X86Context& c) {
    Push(c, c.ebp);  // 00498890 push ebp
    c.ebp = c.esp;  // 00498891 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 00498893 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 00498896 sub esp, 0x10
    c.ecx = R32(0x921D04u);  // 00498899 mov ecx, [0x00921D04]
    Push(c, c.ebx);  // 0049889F push ebx
    Push(c, c.ebp);  // 004988A0 push ebp
    Push(c, c.esi);  // 004988A1 push esi
    Push(c, c.edi);  // 004988A2 push edi
    Push(c, 0x7F8ECCu);  // 004988A3 push 0x7F8ECC
    c.eax = c.esp + 0x14u;  // 004988A8 lea eax, [esp+0x14]
    c.edi = 0xDF2344ADu;  // 004988AC mov edi, 0xDF2344AD
    Push(c, c.eax);  // 004988B1 push eax
    c.ecx = c.ecx + 0x238u;  // 004988B2 add ecx, 0x238
    W32(c.esp + 0x18u, c.edi);  // 004988B8 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x004988C1);  // 004988BC call 0x00461120
    c.ecx = c.eax;  // 004988C1 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004988C8);  // 004988C3 call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 004988C8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004988CC push ecx
    c.ecx = R32(0x921D04u);  // 004988CD mov ecx, [0x00921D04]
    c.ebx = 0x8AA69263u;  // 004988D3 mov ebx, 0x8AA69263
    c.ecx = c.ecx + 0x19Cu;  // 004988D8 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 004988DE mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 004988E2 mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x004988EB);  // 004988E6 call 0x004641E0
    c.esi = c.eax;  // 004988EB mov esi, eax
    c.edx = c.esp + 0x18u;  // 004988ED lea edx, [esp+0x18]
    Push(c, c.edx);  // 004988F1 push edx
    c.eax = c.esp + 0x14u;  // 004988F2 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004988F6 push eax
    c.ecx = c.esi;  // 004988F7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004988FE);  // 004988F9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 004988FE mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 00498902 mov ecx, [esi+0x08]
    c.ebp = 0u;  // 00498905 xor ebp, ebp
    if (c.eax == c.ecx) {  // 00498909 jnz 0x00498926
        c.ecx = c.esp + 0x18u;  // 0049890B lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0049890F push ecx
        c.edx = c.esp + 0x14u;  // 00498910 lea edx, [esp+0x14]
        Push(c, c.edx);  // 00498914 push edx
        c.ecx = c.esi;  // 00498915 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00498917 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049891B mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00498924);  // 0049891F call 0x004608A0
        c.eax = R32(c.eax);  // 00498924 mov eax, [eax]
    }
    c.ecx = R32(0x8C6B2Cu);  // 00498926 mov ecx, [0x008C6B2C]
    W32(c.eax + 0xCu, c.ecx);  // 0049892C mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049892F mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00498935 lea edx, [esp+0x18]
    c.ebx = 0x140AAA8Fu;  // 00498939 mov ebx, 0x140AAA8F
    Push(c, c.edx);  // 0049893E push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049893F add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00498945 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00498949 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00498952);  // 0049894D call 0x004641E0
    c.esi = c.eax;  // 00498952 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00498954 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00498958 push eax
    c.ecx = c.esp + 0x1Cu;  // 00498959 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049895D push ecx
    c.ecx = c.esi;  // 0049895E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00498965);  // 00498960 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00498965 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049896C jnz 0x00498989
        c.edx = c.esp + 0x18u;  // 0049896E lea edx, [esp+0x18]
        Push(c, c.edx);  // 00498972 push edx
        c.eax = c.esp + 0x14u;  // 00498973 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00498977 push eax
        c.ecx = c.esi;  // 00498978 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049897A mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049897E mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00498987);  // 00498982 call 0x004608A0
        c.eax = R32(c.eax);  // 00498987 mov eax, [eax]
    }
    c.ecx = R32(0x8C6B44u);  // 00498989 mov ecx, [0x008C6B44]
    W32(c.eax + 0xCu, c.ecx);  // 0049898F mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00498992 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00498998 lea edx, [esp+0x18]
    c.ebx = 0x3453EC23u;  // 0049899C mov ebx, 0x3453EC23
    Push(c, c.edx);  // 004989A1 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004989A2 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004989A8 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004989AC mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004989B5);  // 004989B0 call 0x004641E0
    c.esi = c.eax;  // 004989B5 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004989B7 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004989BB push eax
    c.ecx = c.esp + 0x1Cu;  // 004989BC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004989C0 push ecx
    c.ecx = c.esi;  // 004989C1 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004989C8);  // 004989C3 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004989C8 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004989CF jnz 0x004989EC
        c.edx = c.esp + 0x18u;  // 004989D1 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004989D5 push edx
        c.eax = c.esp + 0x14u;  // 004989D6 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004989DA push eax
        c.ecx = c.esi;  // 004989DB mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004989DD mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004989E1 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004989EA);  // 004989E5 call 0x004608A0
        c.eax = R32(c.eax);  // 004989EA mov eax, [eax]
    }
    c.ecx = R32(0x8C6B38u);  // 004989EC mov ecx, [0x008C6B38]
    W32(c.eax + 0xCu, c.ecx);  // 004989F2 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 004989F5 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 004989FB lea edx, [esp+0x18]
    c.ebx = 0x8BD5B2F2u;  // 004989FF mov ebx, 0x8BD5B2F2
    Push(c, c.edx);  // 00498A04 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00498A05 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00498A0B mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00498A0F mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00498A18);  // 00498A13 call 0x004641E0
    c.esi = c.eax;  // 00498A18 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00498A1A lea eax, [esp+0x10]
    Push(c, c.eax);  // 00498A1E push eax
    c.ecx = c.esp + 0x1Cu;  // 00498A1F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00498A23 push ecx
    c.ecx = c.esi;  // 00498A24 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00498A2B);  // 00498A26 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00498A2B mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00498A32 jnz 0x00498A4F
        c.edx = c.esp + 0x18u;  // 00498A34 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00498A38 push edx
        c.eax = c.esp + 0x14u;  // 00498A39 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00498A3D push eax
        c.ecx = c.esi;  // 00498A3E mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00498A40 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00498A44 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00498A4D);  // 00498A48 call 0x004608A0
        c.eax = R32(c.eax);  // 00498A4D mov eax, [eax]
    }
    c.ecx = R32(0x8C6B74u);  // 00498A4F mov ecx, [0x008C6B74]
    W32(c.eax + 0xCu, c.ecx);  // 00498A55 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00498A58 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00498A5E lea edx, [esp+0x18]
    c.ebx = 0x345EAC56u;  // 00498A62 mov ebx, 0x345EAC56
    Push(c, c.edx);  // 00498A67 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00498A68 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00498A6E mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00498A72 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00498A7B);  // 00498A76 call 0x004641E0
    c.esi = c.eax;  // 00498A7B mov esi, eax
    c.eax = c.esp + 0x10u;  // 00498A7D lea eax, [esp+0x10]
    Push(c, c.eax);  // 00498A81 push eax
    c.ecx = c.esp + 0x1Cu;  // 00498A82 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00498A86 push ecx
    c.ecx = c.esi;  // 00498A87 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00498A8E);  // 00498A89 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00498A8E mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00498A95 jnz 0x00498AB2
        c.edx = c.esp + 0x18u;  // 00498A97 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00498A9B push edx
        c.eax = c.esp + 0x14u;  // 00498A9C lea eax, [esp+0x14]
        Push(c, c.eax);  // 00498AA0 push eax
        c.ecx = c.esi;  // 00498AA1 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00498AA3 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00498AA7 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00498AB0);  // 00498AAB call 0x004608A0
        c.eax = R32(c.eax);  // 00498AB0 mov eax, [eax]
    }
    c.ecx = R32(0x8C6B80u);  // 00498AB2 mov ecx, [0x008C6B80]
    W32(c.eax + 0xCu, c.ecx);  // 00498AB8 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00498ABB mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00498AC1 lea edx, [esp+0x18]
    c.ebx = 0x8BA57D6Au;  // 00498AC5 mov ebx, 0x8BA57D6A
    Push(c, c.edx);  // 00498ACA push edx
    c.ecx = c.ecx + 0x19Cu;  // 00498ACB add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00498AD1 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00498AD5 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00498ADE);  // 00498AD9 call 0x004641E0
    c.esi = c.eax;  // 00498ADE mov esi, eax
    c.eax = c.esp + 0x10u;  // 00498AE0 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00498AE4 push eax
    c.ecx = c.esp + 0x1Cu;  // 00498AE5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00498AE9 push ecx
    c.ecx = c.esi;  // 00498AEA mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00498AF1);  // 00498AEC call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00498AF1 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00498AF8 jnz 0x00498B15
        c.edx = c.esp + 0x18u;  // 00498AFA lea edx, [esp+0x18]
        Push(c, c.edx);  // 00498AFE push edx
        c.eax = c.esp + 0x14u;  // 00498AFF lea eax, [esp+0x14]
        Push(c, c.eax);  // 00498B03 push eax
        c.ecx = c.esi;  // 00498B04 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00498B06 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00498B0A mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00498B13);  // 00498B0E call 0x004608A0
        c.eax = R32(c.eax);  // 00498B13 mov eax, [eax]
    }
    c.ecx = R32(0x8C6BA4u);  // 00498B15 mov ecx, [0x008C6BA4]
    W32(c.eax + 0xCu, c.ecx);  // 00498B1B mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00498B1E mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00498B24 lea edx, [esp+0x18]
    c.ebx = 0x95F5A760u;  // 00498B28 mov ebx, 0x95F5A760
    Push(c, c.edx);  // 00498B2D push edx
    c.ecx = c.ecx + 0x19Cu;  // 00498B2E add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00498B34 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00498B38 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00498B41);  // 00498B3C call 0x004641E0
    c.esi = c.eax;  // 00498B41 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00498B43 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00498B47 push eax
    c.ecx = c.esp + 0x1Cu;  // 00498B48 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00498B4C push ecx
    c.ecx = c.esi;  // 00498B4D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00498B54);  // 00498B4F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00498B54 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00498B5B jnz 0x00498B78
        c.edx = c.esp + 0x18u;  // 00498B5D lea edx, [esp+0x18]
        Push(c, c.edx);  // 00498B61 push edx
        c.eax = c.esp + 0x14u;  // 00498B62 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00498B66 push eax
        c.ecx = c.esi;  // 00498B67 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00498B69 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00498B6D mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00498B76);  // 00498B71 call 0x004608A0
        c.eax = R32(c.eax);  // 00498B76 mov eax, [eax]
    }
    c.ecx = R32(0x8C6BB0u);  // 00498B78 mov ecx, [0x008C6BB0]
    W32(c.eax + 0xCu, c.ecx);  // 00498B7E mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00498B81 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00498B87 lea edx, [esp+0x18]
    c.ebx = 0xBEB4F706u;  // 00498B8B mov ebx, 0xBEB4F706
    Push(c, c.edx);  // 00498B90 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00498B91 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00498B97 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00498B9B mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00498BA4);  // 00498B9F call 0x004641E0
    c.esi = c.eax;  // 00498BA4 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00498BA6 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00498BAA push eax
    c.ecx = c.esp + 0x1Cu;  // 00498BAB lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00498BAF push ecx
    c.ecx = c.esi;  // 00498BB0 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00498BB7);  // 00498BB2 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00498BB7 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00498BBE jnz 0x00498BDB
        c.edx = c.esp + 0x18u;  // 00498BC0 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00498BC4 push edx
        c.eax = c.esp + 0x14u;  // 00498BC5 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00498BC9 push eax
        c.ecx = c.esi;  // 00498BCA mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00498BCC mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00498BD0 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00498BD9);  // 00498BD4 call 0x004608A0
        c.eax = R32(c.eax);  // 00498BD9 mov eax, [eax]
    }
    c.ecx = R32(0x8C6BBCu);  // 00498BDB mov ecx, [0x008C6BBC]
    W32(c.eax + 0xCu, c.ecx);  // 00498BE1 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00498BE4 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00498BEA lea edx, [esp+0x18]
    c.ebx = 0x8BA57D74u;  // 00498BEE mov ebx, 0x8BA57D74
    Push(c, c.edx);  // 00498BF3 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00498BF4 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00498BFA mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00498BFE mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00498C07);  // 00498C02 call 0x004641E0
    c.esi = c.eax;  // 00498C07 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00498C09 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00498C0D push eax
    c.ecx = c.esp + 0x1Cu;  // 00498C0E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00498C12 push ecx
    c.ecx = c.esi;  // 00498C13 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00498C1A);  // 00498C15 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00498C1A mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00498C21 jnz 0x00498C3E
        c.edx = c.esp + 0x18u;  // 00498C23 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00498C27 push edx
        c.eax = c.esp + 0x14u;  // 00498C28 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00498C2C push eax
        c.ecx = c.esi;  // 00498C2D mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00498C2F mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00498C33 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00498C3C);  // 00498C37 call 0x004608A0
        c.eax = R32(c.eax);  // 00498C3C mov eax, [eax]
    }
    c.ecx = R32(0x8C6BC8u);  // 00498C3E mov ecx, [0x008C6BC8]
    W32(c.eax + 0xCu, c.ecx);  // 00498C44 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00498C47 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00498C4D lea edx, [esp+0x18]
    c.ebx = 0x95F5DF60u;  // 00498C51 mov ebx, 0x95F5DF60
    Push(c, c.edx);  // 00498C56 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00498C57 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00498C5D mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00498C61 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00498C6A);  // 00498C65 call 0x004641E0
    c.esi = c.eax;  // 00498C6A mov esi, eax
    c.eax = c.esp + 0x10u;  // 00498C6C lea eax, [esp+0x10]
    Push(c, c.eax);  // 00498C70 push eax
    c.ecx = c.esp + 0x1Cu;  // 00498C71 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00498C75 push ecx
    c.ecx = c.esi;  // 00498C76 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00498C7D);  // 00498C78 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00498C7D mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00498C84 jnz 0x00498CA1
        c.edx = c.esp + 0x18u;  // 00498C86 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00498C8A push edx
        c.eax = c.esp + 0x14u;  // 00498C8B lea eax, [esp+0x14]
        Push(c, c.eax);  // 00498C8F push eax
        c.ecx = c.esi;  // 00498C90 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00498C92 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00498C96 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00498C9F);  // 00498C9A call 0x004608A0
        c.eax = R32(c.eax);  // 00498C9F mov eax, [eax]
    }
    c.ecx = R32(0x8C6BD4u);  // 00498CA1 mov ecx, [0x008C6BD4]
    W32(c.eax + 0xCu, c.ecx);  // 00498CA7 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00498CAA mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00498CB0 lea edx, [esp+0x18]
    c.ebx = 0xBEBBF706u;  // 00498CB4 mov ebx, 0xBEBBF706
    Push(c, c.edx);  // 00498CB9 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00498CBA add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00498CC0 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00498CC4 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00498CCD);  // 00498CC8 call 0x004641E0
    c.esi = c.eax;  // 00498CCD mov esi, eax
    c.eax = c.esp + 0x10u;  // 00498CCF lea eax, [esp+0x10]
    Push(c, c.eax);  // 00498CD3 push eax
    c.ecx = c.esp + 0x1Cu;  // 00498CD4 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00498CD8 push ecx
    c.ecx = c.esi;  // 00498CD9 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00498CE0);  // 00498CDB call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00498CE0 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00498CE7 jnz 0x00498D04
        c.edx = c.esp + 0x18u;  // 00498CE9 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00498CED push edx
        c.eax = c.esp + 0x14u;  // 00498CEE lea eax, [esp+0x14]
        Push(c, c.eax);  // 00498CF2 push eax
        c.ecx = c.esi;  // 00498CF3 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00498CF5 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00498CF9 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00498D02);  // 00498CFD call 0x004608A0
        c.eax = R32(c.eax);  // 00498D02 mov eax, [eax]
    }
    c.ecx = R32(0x8C6BE0u);  // 00498D04 mov ecx, [0x008C6BE0]
    W32(c.eax + 0xCu, c.ecx);  // 00498D0A mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00498D0D mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00498D13 lea edx, [esp+0x18]
    c.ebx = 0x8AF9A2F2u;  // 00498D17 mov ebx, 0x8AF9A2F2
    Push(c, c.edx);  // 00498D1C push edx
    c.ecx = c.ecx + 0x19Cu;  // 00498D1D add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00498D23 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00498D27 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00498D30);  // 00498D2B call 0x004641E0
    c.esi = c.eax;  // 00498D30 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00498D32 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00498D36 push eax
    c.ecx = c.esp + 0x1Cu;  // 00498D37 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00498D3B push ecx
    c.ecx = c.esi;  // 00498D3C mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00498D43);  // 00498D3E call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00498D43 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00498D4A jnz 0x00498D67
        c.edx = c.esp + 0x18u;  // 00498D4C lea edx, [esp+0x18]
        Push(c, c.edx);  // 00498D50 push edx
        c.eax = c.esp + 0x14u;  // 00498D51 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00498D55 push eax
        c.ecx = c.esi;  // 00498D56 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00498D58 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00498D5C mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00498D65);  // 00498D60 call 0x004608A0
        c.eax = R32(c.eax);  // 00498D65 mov eax, [eax]
    }
    c.ecx = R32(0x8C6B50u);  // 00498D67 mov ecx, [0x008C6B50]
    W32(c.eax + 0xCu, c.ecx);  // 00498D6D mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00498D70 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00498D76 lea edx, [esp+0x18]
    c.ebx = 0xE0D0EEA0u;  // 00498D7A mov ebx, 0xE0D0EEA0
    Push(c, c.edx);  // 00498D7F push edx
    c.ecx = c.ecx + 0x19Cu;  // 00498D80 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00498D86 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00498D8A mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00498D93);  // 00498D8E call 0x004641E0
    c.esi = c.eax;  // 00498D93 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00498D95 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00498D99 push eax
    c.ecx = c.esp + 0x1Cu;  // 00498D9A lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00498D9E push ecx
    c.ecx = c.esi;  // 00498D9F mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00498DA6);  // 00498DA1 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00498DA6 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00498DAD jnz 0x00498DCA
        c.edx = c.esp + 0x18u;  // 00498DAF lea edx, [esp+0x18]
        Push(c, c.edx);  // 00498DB3 push edx
        c.eax = c.esp + 0x14u;  // 00498DB4 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00498DB8 push eax
        c.ecx = c.esi;  // 00498DB9 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00498DBB mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00498DBF mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00498DC8);  // 00498DC3 call 0x004608A0
        c.eax = R32(c.eax);  // 00498DC8 mov eax, [eax]
    }
    c.ecx = R32(0x8C6B20u);  // 00498DCA mov ecx, [0x008C6B20]
    W32(c.eax + 0xCu, c.ecx);  // 00498DD0 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00498DD3 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00498DD9 lea edx, [esp+0x18]
    c.ebx = 0x8A8B7C57u;  // 00498DDD mov ebx, 0x8A8B7C57
    Push(c, c.edx);  // 00498DE2 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00498DE3 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00498DE9 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00498DED mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00498DF6);  // 00498DF1 call 0x004641E0
    c.esi = c.eax;  // 00498DF6 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00498DF8 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00498DFC push eax
    c.ecx = c.esp + 0x1Cu;  // 00498DFD lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00498E01 push ecx
    c.ecx = c.esi;  // 00498E02 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00498E09);  // 00498E04 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00498E09 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00498E10 jnz 0x00498E2D
        c.edx = c.esp + 0x18u;  // 00498E12 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00498E16 push edx
        c.eax = c.esp + 0x14u;  // 00498E17 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00498E1B push eax
        c.ecx = c.esi;  // 00498E1C mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00498E1E mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00498E22 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00498E2B);  // 00498E26 call 0x004608A0
        c.eax = R32(c.eax);  // 00498E2B mov eax, [eax]
    }
    c.ecx = R32(0x8C6B5Cu);  // 00498E2D mov ecx, [0x008C6B5C]
    W32(c.eax + 0xCu, c.ecx);  // 00498E33 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00498E36 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00498E3C lea edx, [esp+0x18]
    c.ebx = 0x8A8B7C54u;  // 00498E40 mov ebx, 0x8A8B7C54
    Push(c, c.edx);  // 00498E45 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00498E46 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00498E4C mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00498E50 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00498E59);  // 00498E54 call 0x004641E0
    c.esi = c.eax;  // 00498E59 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00498E5B lea eax, [esp+0x10]
    Push(c, c.eax);  // 00498E5F push eax
    c.ecx = c.esp + 0x1Cu;  // 00498E60 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00498E64 push ecx
    c.ecx = c.esi;  // 00498E65 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00498E6C);  // 00498E67 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00498E6C mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00498E73 jnz 0x00498E90
        c.edx = c.esp + 0x18u;  // 00498E75 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00498E79 push edx
        c.eax = c.esp + 0x14u;  // 00498E7A lea eax, [esp+0x14]
        Push(c, c.eax);  // 00498E7E push eax
        c.ecx = c.esi;  // 00498E7F mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00498E81 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00498E85 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00498E8E);  // 00498E89 call 0x004608A0
        c.eax = R32(c.eax);  // 00498E8E mov eax, [eax]
    }
    c.ecx = R32(0x8C6B68u);  // 00498E90 mov ecx, [0x008C6B68]
    W32(c.eax + 0xCu, c.ecx);  // 00498E96 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00498E99 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00498E9F lea edx, [esp+0x18]
    c.ebx = 0x7ABF9074u;  // 00498EA3 mov ebx, 0x7ABF9074
    Push(c, c.edx);  // 00498EA8 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00498EA9 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00498EAF mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00498EB3 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00498EBC);  // 00498EB7 call 0x004641E0
    c.esi = c.eax;  // 00498EBC mov esi, eax
    c.eax = c.esp + 0x10u;  // 00498EBE lea eax, [esp+0x10]
    Push(c, c.eax);  // 00498EC2 push eax
    c.ecx = c.esp + 0x1Cu;  // 00498EC3 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00498EC7 push ecx
    c.ecx = c.esi;  // 00498EC8 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00498ECF);  // 00498ECA call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00498ECF mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00498ED6 jnz 0x00498EF3
        c.edx = c.esp + 0x18u;  // 00498ED8 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00498EDC push edx
        c.eax = c.esp + 0x14u;  // 00498EDD lea eax, [esp+0x14]
        Push(c, c.eax);  // 00498EE1 push eax
        c.ecx = c.esi;  // 00498EE2 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00498EE4 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00498EE8 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00498EF1);  // 00498EEC call 0x004608A0
        c.eax = R32(c.eax);  // 00498EF1 mov eax, [eax]
    }
    c.ecx = R32(0x8C6B8Cu);  // 00498EF3 mov ecx, [0x008C6B8C]
    W32(c.eax + 0xCu, c.ecx);  // 00498EF9 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00498EFC mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00498F02 lea edx, [esp+0x18]
    c.ebx = 0xED32CEB0u;  // 00498F06 mov ebx, 0xED32CEB0
    Push(c, c.edx);  // 00498F0B push edx
    c.ecx = c.ecx + 0x19Cu;  // 00498F0C add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00498F12 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00498F16 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00498F1F);  // 00498F1A call 0x004641E0
    c.esi = c.eax;  // 00498F1F mov esi, eax
    c.eax = c.esp + 0x10u;  // 00498F21 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00498F25 push eax
    c.ecx = c.esp + 0x1Cu;  // 00498F26 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00498F2A push ecx
    c.ecx = c.esi;  // 00498F2B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00498F32);  // 00498F2D call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00498F32 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00498F39 jnz 0x00498F67
        c.edx = c.esp + 0x18u;  // 00498F3B lea edx, [esp+0x18]
        Push(c, c.edx);  // 00498F3F push edx
        c.eax = c.esp + 0x14u;  // 00498F40 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00498F44 push eax
        c.ecx = c.esi;  // 00498F45 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00498F47 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00498F4B mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00498F54);  // 00498F4F call 0x004608A0
        c.eax = R32(c.eax);  // 00498F54 mov eax, [eax]
        c.ecx = R32(0x8C6B98u);  // 00498F56 mov ecx, [0x008C6B98]
        W32(c.eax + 0xCu, c.ecx);  // 00498F5C mov [eax+0x0C], ecx
        c.edi = Pop(c);  // 00498F5F pop edi
        c.esi = Pop(c);  // 00498F60 pop esi
        c.ebp = Pop(c);  // 00498F61 pop ebp
        c.ebx = Pop(c);  // 00498F62 pop ebx
        c.esp = c.ebp;  // 00498F63 mov esp, ebp
        c.ebp = Pop(c);  // 00498F65 pop ebp
        return Ret(c);  // 00498F66 ret
    }
    c.edx = R32(0x8C6B98u);  // 00498F67 mov edx, [0x008C6B98]
    c.edi = Pop(c);  // 00498F6D pop edi
    W32(c.eax + 0xCu, c.edx);  // 00498F6E mov [eax+0x0C], edx
    c.esi = Pop(c);  // 00498F71 pop esi
    c.ebp = Pop(c);  // 00498F72 pop ebp
    c.ebx = Pop(c);  // 00498F73 pop ebx
    c.esp = c.ebp;  // 00498F74 mov esp, ebp
    c.ebp = Pop(c);  // 00498F76 pop ebp
    return Ret(c);  // 00498F77 ret
}

// BroLvl_oran_InitHalftrackPassengerTable_499BE0 (00499BE0): fills the level object's hash map (hash to value), oran_halftrack_passenger1; the texts oran_halftrack_passenger1; calls StringMap_Index_PROLOGUE_461120, ScriptString_SetText, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE (the same code as BroLvl_oran_InitHalftrackPassengerTable, 0x00498890, of ORAN)
void BroLvl_oran_InitHalftrackPassengerTable_499BE0(X86Context& c) {
    Push(c, c.ebp);  // 00499BE0 push ebp
    c.ebp = c.esp;  // 00499BE1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 00499BE3 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 00499BE6 sub esp, 0x10
    c.ecx = R32(0x921D04u);  // 00499BE9 mov ecx, [0x00921D04]
    Push(c, c.ebx);  // 00499BEF push ebx
    Push(c, c.ebp);  // 00499BF0 push ebp
    Push(c, c.esi);  // 00499BF1 push esi
    Push(c, c.edi);  // 00499BF2 push edi
    Push(c, 0x7F8E78u);  // 00499BF3 push 0x7F8E78
    c.eax = c.esp + 0x14u;  // 00499BF8 lea eax, [esp+0x14]
    c.edi = 0xDF2344A8u;  // 00499BFC mov edi, 0xDF2344A8
    Push(c, c.eax);  // 00499C01 push eax
    c.ecx = c.ecx + 0x238u;  // 00499C02 add ecx, 0x238
    W32(c.esp + 0x18u, c.edi);  // 00499C08 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x00499C11);  // 00499C0C call 0x00461120
    c.ecx = c.eax;  // 00499C11 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00499C18);  // 00499C13 call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 00499C18 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00499C1C push ecx
    c.ecx = R32(0x921D04u);  // 00499C1D mov ecx, [0x00921D04]
    c.ebx = 0x8AA69263u;  // 00499C23 mov ebx, 0x8AA69263
    c.ecx = c.ecx + 0x19Cu;  // 00499C28 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 00499C2E mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 00499C32 mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x00499C3B);  // 00499C36 call 0x004641E0
    c.esi = c.eax;  // 00499C3B mov esi, eax
    c.edx = c.esp + 0x18u;  // 00499C3D lea edx, [esp+0x18]
    Push(c, c.edx);  // 00499C41 push edx
    c.eax = c.esp + 0x14u;  // 00499C42 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00499C46 push eax
    c.ecx = c.esi;  // 00499C47 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00499C4E);  // 00499C49 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 00499C4E mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 00499C52 mov ecx, [esi+0x08]
    c.ebp = 0u;  // 00499C55 xor ebp, ebp
    if (c.eax == c.ecx) {  // 00499C59 jnz 0x00499C76
        c.ecx = c.esp + 0x18u;  // 00499C5B lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00499C5F push ecx
        c.edx = c.esp + 0x14u;  // 00499C60 lea edx, [esp+0x14]
        Push(c, c.edx);  // 00499C64 push edx
        c.ecx = c.esi;  // 00499C65 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00499C67 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00499C6B mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00499C74);  // 00499C6F call 0x004608A0
        c.eax = R32(c.eax);  // 00499C74 mov eax, [eax]
    }
    c.ecx = R32(0x8C6364u);  // 00499C76 mov ecx, [0x008C6364]
    W32(c.eax + 0xCu, c.ecx);  // 00499C7C mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00499C7F mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00499C85 lea edx, [esp+0x18]
    c.ebx = 0x140AAA8Fu;  // 00499C89 mov ebx, 0x140AAA8F
    Push(c, c.edx);  // 00499C8E push edx
    c.ecx = c.ecx + 0x19Cu;  // 00499C8F add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00499C95 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00499C99 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00499CA2);  // 00499C9D call 0x004641E0
    c.esi = c.eax;  // 00499CA2 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00499CA4 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00499CA8 push eax
    c.ecx = c.esp + 0x1Cu;  // 00499CA9 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00499CAD push ecx
    c.ecx = c.esi;  // 00499CAE mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00499CB5);  // 00499CB0 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00499CB5 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00499CBC jnz 0x00499CD9
        c.edx = c.esp + 0x18u;  // 00499CBE lea edx, [esp+0x18]
        Push(c, c.edx);  // 00499CC2 push edx
        c.eax = c.esp + 0x14u;  // 00499CC3 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00499CC7 push eax
        c.ecx = c.esi;  // 00499CC8 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00499CCA mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00499CCE mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00499CD7);  // 00499CD2 call 0x004608A0
        c.eax = R32(c.eax);  // 00499CD7 mov eax, [eax]
    }
    c.ecx = R32(0x8C637Cu);  // 00499CD9 mov ecx, [0x008C637C]
    W32(c.eax + 0xCu, c.ecx);  // 00499CDF mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00499CE2 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00499CE8 lea edx, [esp+0x18]
    c.ebx = 0x3453EC23u;  // 00499CEC mov ebx, 0x3453EC23
    Push(c, c.edx);  // 00499CF1 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00499CF2 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00499CF8 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00499CFC mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00499D05);  // 00499D00 call 0x004641E0
    c.esi = c.eax;  // 00499D05 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00499D07 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00499D0B push eax
    c.ecx = c.esp + 0x1Cu;  // 00499D0C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00499D10 push ecx
    c.ecx = c.esi;  // 00499D11 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00499D18);  // 00499D13 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00499D18 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00499D1F jnz 0x00499D3C
        c.edx = c.esp + 0x18u;  // 00499D21 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00499D25 push edx
        c.eax = c.esp + 0x14u;  // 00499D26 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00499D2A push eax
        c.ecx = c.esi;  // 00499D2B mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00499D2D mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00499D31 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00499D3A);  // 00499D35 call 0x004608A0
        c.eax = R32(c.eax);  // 00499D3A mov eax, [eax]
    }
    c.ecx = R32(0x8C6370u);  // 00499D3C mov ecx, [0x008C6370]
    W32(c.eax + 0xCu, c.ecx);  // 00499D42 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00499D45 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00499D4B lea edx, [esp+0x18]
    c.ebx = 0x8BD5B2F2u;  // 00499D4F mov ebx, 0x8BD5B2F2
    Push(c, c.edx);  // 00499D54 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00499D55 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00499D5B mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00499D5F mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00499D68);  // 00499D63 call 0x004641E0
    c.esi = c.eax;  // 00499D68 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00499D6A lea eax, [esp+0x10]
    Push(c, c.eax);  // 00499D6E push eax
    c.ecx = c.esp + 0x1Cu;  // 00499D6F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00499D73 push ecx
    c.ecx = c.esi;  // 00499D74 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00499D7B);  // 00499D76 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00499D7B mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00499D82 jnz 0x00499D9F
        c.edx = c.esp + 0x18u;  // 00499D84 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00499D88 push edx
        c.eax = c.esp + 0x14u;  // 00499D89 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00499D8D push eax
        c.ecx = c.esi;  // 00499D8E mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00499D90 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00499D94 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00499D9D);  // 00499D98 call 0x004608A0
        c.eax = R32(c.eax);  // 00499D9D mov eax, [eax]
    }
    c.ecx = R32(0x8C63ACu);  // 00499D9F mov ecx, [0x008C63AC]
    W32(c.eax + 0xCu, c.ecx);  // 00499DA5 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00499DA8 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00499DAE lea edx, [esp+0x18]
    c.ebx = 0x345EAC56u;  // 00499DB2 mov ebx, 0x345EAC56
    Push(c, c.edx);  // 00499DB7 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00499DB8 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00499DBE mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00499DC2 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00499DCB);  // 00499DC6 call 0x004641E0
    c.esi = c.eax;  // 00499DCB mov esi, eax
    c.eax = c.esp + 0x10u;  // 00499DCD lea eax, [esp+0x10]
    Push(c, c.eax);  // 00499DD1 push eax
    c.ecx = c.esp + 0x1Cu;  // 00499DD2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00499DD6 push ecx
    c.ecx = c.esi;  // 00499DD7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00499DDE);  // 00499DD9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00499DDE mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00499DE5 jnz 0x00499E02
        c.edx = c.esp + 0x18u;  // 00499DE7 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00499DEB push edx
        c.eax = c.esp + 0x14u;  // 00499DEC lea eax, [esp+0x14]
        Push(c, c.eax);  // 00499DF0 push eax
        c.ecx = c.esi;  // 00499DF1 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00499DF3 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00499DF7 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00499E00);  // 00499DFB call 0x004608A0
        c.eax = R32(c.eax);  // 00499E00 mov eax, [eax]
    }
    c.ecx = R32(0x8C63B8u);  // 00499E02 mov ecx, [0x008C63B8]
    W32(c.eax + 0xCu, c.ecx);  // 00499E08 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00499E0B mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00499E11 lea edx, [esp+0x18]
    c.ebx = 0x8BA57D6Au;  // 00499E15 mov ebx, 0x8BA57D6A
    Push(c, c.edx);  // 00499E1A push edx
    c.ecx = c.ecx + 0x19Cu;  // 00499E1B add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00499E21 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00499E25 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00499E2E);  // 00499E29 call 0x004641E0
    c.esi = c.eax;  // 00499E2E mov esi, eax
    c.eax = c.esp + 0x10u;  // 00499E30 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00499E34 push eax
    c.ecx = c.esp + 0x1Cu;  // 00499E35 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00499E39 push ecx
    c.ecx = c.esi;  // 00499E3A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00499E41);  // 00499E3C call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00499E41 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00499E48 jnz 0x00499E65
        c.edx = c.esp + 0x18u;  // 00499E4A lea edx, [esp+0x18]
        Push(c, c.edx);  // 00499E4E push edx
        c.eax = c.esp + 0x14u;  // 00499E4F lea eax, [esp+0x14]
        Push(c, c.eax);  // 00499E53 push eax
        c.ecx = c.esi;  // 00499E54 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00499E56 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00499E5A mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00499E63);  // 00499E5E call 0x004608A0
        c.eax = R32(c.eax);  // 00499E63 mov eax, [eax]
    }
    c.ecx = R32(0x8C63DCu);  // 00499E65 mov ecx, [0x008C63DC]
    W32(c.eax + 0xCu, c.ecx);  // 00499E6B mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00499E6E mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00499E74 lea edx, [esp+0x18]
    c.ebx = 0x95F5A760u;  // 00499E78 mov ebx, 0x95F5A760
    Push(c, c.edx);  // 00499E7D push edx
    c.ecx = c.ecx + 0x19Cu;  // 00499E7E add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00499E84 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00499E88 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00499E91);  // 00499E8C call 0x004641E0
    c.esi = c.eax;  // 00499E91 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00499E93 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00499E97 push eax
    c.ecx = c.esp + 0x1Cu;  // 00499E98 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00499E9C push ecx
    c.ecx = c.esi;  // 00499E9D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00499EA4);  // 00499E9F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00499EA4 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00499EAB jnz 0x00499EC8
        c.edx = c.esp + 0x18u;  // 00499EAD lea edx, [esp+0x18]
        Push(c, c.edx);  // 00499EB1 push edx
        c.eax = c.esp + 0x14u;  // 00499EB2 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00499EB6 push eax
        c.ecx = c.esi;  // 00499EB7 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00499EB9 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00499EBD mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00499EC6);  // 00499EC1 call 0x004608A0
        c.eax = R32(c.eax);  // 00499EC6 mov eax, [eax]
    }
    c.ecx = R32(0x8C63E8u);  // 00499EC8 mov ecx, [0x008C63E8]
    W32(c.eax + 0xCu, c.ecx);  // 00499ECE mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00499ED1 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00499ED7 lea edx, [esp+0x18]
    c.ebx = 0xBEB4F706u;  // 00499EDB mov ebx, 0xBEB4F706
    Push(c, c.edx);  // 00499EE0 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00499EE1 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00499EE7 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00499EEB mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00499EF4);  // 00499EEF call 0x004641E0
    c.esi = c.eax;  // 00499EF4 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00499EF6 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00499EFA push eax
    c.ecx = c.esp + 0x1Cu;  // 00499EFB lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00499EFF push ecx
    c.ecx = c.esi;  // 00499F00 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00499F07);  // 00499F02 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00499F07 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00499F0E jnz 0x00499F2B
        c.edx = c.esp + 0x18u;  // 00499F10 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00499F14 push edx
        c.eax = c.esp + 0x14u;  // 00499F15 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00499F19 push eax
        c.ecx = c.esi;  // 00499F1A mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00499F1C mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00499F20 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00499F29);  // 00499F24 call 0x004608A0
        c.eax = R32(c.eax);  // 00499F29 mov eax, [eax]
    }
    c.ecx = R32(0x8C63F4u);  // 00499F2B mov ecx, [0x008C63F4]
    W32(c.eax + 0xCu, c.ecx);  // 00499F31 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00499F34 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00499F3A lea edx, [esp+0x18]
    c.ebx = 0x8BA57D74u;  // 00499F3E mov ebx, 0x8BA57D74
    Push(c, c.edx);  // 00499F43 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00499F44 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00499F4A mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00499F4E mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00499F57);  // 00499F52 call 0x004641E0
    c.esi = c.eax;  // 00499F57 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00499F59 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00499F5D push eax
    c.ecx = c.esp + 0x1Cu;  // 00499F5E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00499F62 push ecx
    c.ecx = c.esi;  // 00499F63 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00499F6A);  // 00499F65 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00499F6A mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00499F71 jnz 0x00499F8E
        c.edx = c.esp + 0x18u;  // 00499F73 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00499F77 push edx
        c.eax = c.esp + 0x14u;  // 00499F78 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00499F7C push eax
        c.ecx = c.esi;  // 00499F7D mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00499F7F mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00499F83 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00499F8C);  // 00499F87 call 0x004608A0
        c.eax = R32(c.eax);  // 00499F8C mov eax, [eax]
    }
    c.ecx = R32(0x8C6400u);  // 00499F8E mov ecx, [0x008C6400]
    W32(c.eax + 0xCu, c.ecx);  // 00499F94 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00499F97 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00499F9D lea edx, [esp+0x18]
    c.ebx = 0x95F5DF60u;  // 00499FA1 mov ebx, 0x95F5DF60
    Push(c, c.edx);  // 00499FA6 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00499FA7 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00499FAD mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00499FB1 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00499FBA);  // 00499FB5 call 0x004641E0
    c.esi = c.eax;  // 00499FBA mov esi, eax
    c.eax = c.esp + 0x10u;  // 00499FBC lea eax, [esp+0x10]
    Push(c, c.eax);  // 00499FC0 push eax
    c.ecx = c.esp + 0x1Cu;  // 00499FC1 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00499FC5 push ecx
    c.ecx = c.esi;  // 00499FC6 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00499FCD);  // 00499FC8 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00499FCD mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00499FD4 jnz 0x00499FF1
        c.edx = c.esp + 0x18u;  // 00499FD6 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00499FDA push edx
        c.eax = c.esp + 0x14u;  // 00499FDB lea eax, [esp+0x14]
        Push(c, c.eax);  // 00499FDF push eax
        c.ecx = c.esi;  // 00499FE0 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00499FE2 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00499FE6 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00499FEF);  // 00499FEA call 0x004608A0
        c.eax = R32(c.eax);  // 00499FEF mov eax, [eax]
    }
    c.ecx = R32(0x8C640Cu);  // 00499FF1 mov ecx, [0x008C640C]
    W32(c.eax + 0xCu, c.ecx);  // 00499FF7 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00499FFA mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049A000 lea edx, [esp+0x18]
    c.ebx = 0xBEBBF706u;  // 0049A004 mov ebx, 0xBEBBF706
    Push(c, c.edx);  // 0049A009 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049A00A add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049A010 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049A014 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049A01D);  // 0049A018 call 0x004641E0
    c.esi = c.eax;  // 0049A01D mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049A01F lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049A023 push eax
    c.ecx = c.esp + 0x1Cu;  // 0049A024 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049A028 push ecx
    c.ecx = c.esi;  // 0049A029 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049A030);  // 0049A02B call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049A030 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049A037 jnz 0x0049A054
        c.edx = c.esp + 0x18u;  // 0049A039 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049A03D push edx
        c.eax = c.esp + 0x14u;  // 0049A03E lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049A042 push eax
        c.ecx = c.esi;  // 0049A043 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049A045 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049A049 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049A052);  // 0049A04D call 0x004608A0
        c.eax = R32(c.eax);  // 0049A052 mov eax, [eax]
    }
    c.ecx = R32(0x8C6418u);  // 0049A054 mov ecx, [0x008C6418]
    W32(c.eax + 0xCu, c.ecx);  // 0049A05A mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049A05D mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049A063 lea edx, [esp+0x18]
    c.ebx = 0x8AF9A2F2u;  // 0049A067 mov ebx, 0x8AF9A2F2
    Push(c, c.edx);  // 0049A06C push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049A06D add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049A073 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049A077 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049A080);  // 0049A07B call 0x004641E0
    c.esi = c.eax;  // 0049A080 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049A082 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049A086 push eax
    c.ecx = c.esp + 0x1Cu;  // 0049A087 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049A08B push ecx
    c.ecx = c.esi;  // 0049A08C mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049A093);  // 0049A08E call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049A093 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049A09A jnz 0x0049A0B7
        c.edx = c.esp + 0x18u;  // 0049A09C lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049A0A0 push edx
        c.eax = c.esp + 0x14u;  // 0049A0A1 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049A0A5 push eax
        c.ecx = c.esi;  // 0049A0A6 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049A0A8 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049A0AC mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049A0B5);  // 0049A0B0 call 0x004608A0
        c.eax = R32(c.eax);  // 0049A0B5 mov eax, [eax]
    }
    c.ecx = R32(0x8C6388u);  // 0049A0B7 mov ecx, [0x008C6388]
    W32(c.eax + 0xCu, c.ecx);  // 0049A0BD mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049A0C0 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049A0C6 lea edx, [esp+0x18]
    c.ebx = 0xE0D0EEA0u;  // 0049A0CA mov ebx, 0xE0D0EEA0
    Push(c, c.edx);  // 0049A0CF push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049A0D0 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049A0D6 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049A0DA mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049A0E3);  // 0049A0DE call 0x004641E0
    c.esi = c.eax;  // 0049A0E3 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049A0E5 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049A0E9 push eax
    c.ecx = c.esp + 0x1Cu;  // 0049A0EA lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049A0EE push ecx
    c.ecx = c.esi;  // 0049A0EF mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049A0F6);  // 0049A0F1 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049A0F6 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049A0FD jnz 0x0049A11A
        c.edx = c.esp + 0x18u;  // 0049A0FF lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049A103 push edx
        c.eax = c.esp + 0x14u;  // 0049A104 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049A108 push eax
        c.ecx = c.esi;  // 0049A109 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049A10B mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049A10F mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049A118);  // 0049A113 call 0x004608A0
        c.eax = R32(c.eax);  // 0049A118 mov eax, [eax]
    }
    c.ecx = R32(0x8C6358u);  // 0049A11A mov ecx, [0x008C6358]
    W32(c.eax + 0xCu, c.ecx);  // 0049A120 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049A123 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049A129 lea edx, [esp+0x18]
    c.ebx = 0x8A8B7C57u;  // 0049A12D mov ebx, 0x8A8B7C57
    Push(c, c.edx);  // 0049A132 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049A133 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049A139 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049A13D mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049A146);  // 0049A141 call 0x004641E0
    c.esi = c.eax;  // 0049A146 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049A148 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049A14C push eax
    c.ecx = c.esp + 0x1Cu;  // 0049A14D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049A151 push ecx
    c.ecx = c.esi;  // 0049A152 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049A159);  // 0049A154 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049A159 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049A160 jnz 0x0049A17D
        c.edx = c.esp + 0x18u;  // 0049A162 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049A166 push edx
        c.eax = c.esp + 0x14u;  // 0049A167 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049A16B push eax
        c.ecx = c.esi;  // 0049A16C mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049A16E mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049A172 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049A17B);  // 0049A176 call 0x004608A0
        c.eax = R32(c.eax);  // 0049A17B mov eax, [eax]
    }
    c.ecx = R32(0x8C6394u);  // 0049A17D mov ecx, [0x008C6394]
    W32(c.eax + 0xCu, c.ecx);  // 0049A183 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049A186 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049A18C lea edx, [esp+0x18]
    c.ebx = 0x8A8B7C54u;  // 0049A190 mov ebx, 0x8A8B7C54
    Push(c, c.edx);  // 0049A195 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049A196 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049A19C mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049A1A0 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049A1A9);  // 0049A1A4 call 0x004641E0
    c.esi = c.eax;  // 0049A1A9 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049A1AB lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049A1AF push eax
    c.ecx = c.esp + 0x1Cu;  // 0049A1B0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049A1B4 push ecx
    c.ecx = c.esi;  // 0049A1B5 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049A1BC);  // 0049A1B7 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049A1BC mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049A1C3 jnz 0x0049A1E0
        c.edx = c.esp + 0x18u;  // 0049A1C5 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049A1C9 push edx
        c.eax = c.esp + 0x14u;  // 0049A1CA lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049A1CE push eax
        c.ecx = c.esi;  // 0049A1CF mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049A1D1 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049A1D5 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049A1DE);  // 0049A1D9 call 0x004608A0
        c.eax = R32(c.eax);  // 0049A1DE mov eax, [eax]
    }
    c.ecx = R32(0x8C63A0u);  // 0049A1E0 mov ecx, [0x008C63A0]
    W32(c.eax + 0xCu, c.ecx);  // 0049A1E6 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049A1E9 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049A1EF lea edx, [esp+0x18]
    c.ebx = 0x7ABF9074u;  // 0049A1F3 mov ebx, 0x7ABF9074
    Push(c, c.edx);  // 0049A1F8 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049A1F9 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049A1FF mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049A203 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049A20C);  // 0049A207 call 0x004641E0
    c.esi = c.eax;  // 0049A20C mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049A20E lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049A212 push eax
    c.ecx = c.esp + 0x1Cu;  // 0049A213 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049A217 push ecx
    c.ecx = c.esi;  // 0049A218 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049A21F);  // 0049A21A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049A21F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049A226 jnz 0x0049A243
        c.edx = c.esp + 0x18u;  // 0049A228 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049A22C push edx
        c.eax = c.esp + 0x14u;  // 0049A22D lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049A231 push eax
        c.ecx = c.esi;  // 0049A232 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049A234 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049A238 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049A241);  // 0049A23C call 0x004608A0
        c.eax = R32(c.eax);  // 0049A241 mov eax, [eax]
    }
    c.ecx = R32(0x8C63C4u);  // 0049A243 mov ecx, [0x008C63C4]
    W32(c.eax + 0xCu, c.ecx);  // 0049A249 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049A24C mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049A252 lea edx, [esp+0x18]
    c.ebx = 0xED32CEB0u;  // 0049A256 mov ebx, 0xED32CEB0
    Push(c, c.edx);  // 0049A25B push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049A25C add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049A262 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049A266 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049A26F);  // 0049A26A call 0x004641E0
    c.esi = c.eax;  // 0049A26F mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049A271 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049A275 push eax
    c.ecx = c.esp + 0x1Cu;  // 0049A276 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049A27A push ecx
    c.ecx = c.esi;  // 0049A27B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049A282);  // 0049A27D call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049A282 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049A289 jnz 0x0049A2B7
        c.edx = c.esp + 0x18u;  // 0049A28B lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049A28F push edx
        c.eax = c.esp + 0x14u;  // 0049A290 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049A294 push eax
        c.ecx = c.esi;  // 0049A295 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049A297 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049A29B mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049A2A4);  // 0049A29F call 0x004608A0
        c.eax = R32(c.eax);  // 0049A2A4 mov eax, [eax]
        c.ecx = R32(0x8C63D0u);  // 0049A2A6 mov ecx, [0x008C63D0]
        W32(c.eax + 0xCu, c.ecx);  // 0049A2AC mov [eax+0x0C], ecx
        c.edi = Pop(c);  // 0049A2AF pop edi
        c.esi = Pop(c);  // 0049A2B0 pop esi
        c.ebp = Pop(c);  // 0049A2B1 pop ebp
        c.ebx = Pop(c);  // 0049A2B2 pop ebx
        c.esp = c.ebp;  // 0049A2B3 mov esp, ebp
        c.ebp = Pop(c);  // 0049A2B5 pop ebp
        return Ret(c);  // 0049A2B6 ret
    }
    c.edx = R32(0x8C63D0u);  // 0049A2B7 mov edx, [0x008C63D0]
    c.edi = Pop(c);  // 0049A2BD pop edi
    W32(c.eax + 0xCu, c.edx);  // 0049A2BE mov [eax+0x0C], edx
    c.esi = Pop(c);  // 0049A2C1 pop esi
    c.ebp = Pop(c);  // 0049A2C2 pop ebp
    c.ebx = Pop(c);  // 0049A2C3 pop ebx
    c.esp = c.ebp;  // 0049A2C4 mov esp, ebp
    c.ebp = Pop(c);  // 0049A2C6 pop ebp
    return Ret(c);  // 0049A2C7 ret
}

// BroLvl_oran_InitHalftrackPassengerTable_49A2D0 (0049A2D0): fills the level object's hash map (hash to value), oran_halftrack_passenger1; the texts oran_halftrack_passenger1; calls StringMap_Index_PROLOGUE_461120, ScriptString_SetText, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE (the same code as BroLvl_oran_InitHalftrackPassengerTable, 0x00498890, of ORAN)
void BroLvl_oran_InitHalftrackPassengerTable_49A2D0(X86Context& c) {
    Push(c, c.ebp);  // 0049A2D0 push ebp
    c.ebp = c.esp;  // 0049A2D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0049A2D3 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 0049A2D6 sub esp, 0x10
    c.ecx = R32(0x921D04u);  // 0049A2D9 mov ecx, [0x00921D04]
    Push(c, c.ebx);  // 0049A2DF push ebx
    Push(c, c.ebp);  // 0049A2E0 push ebp
    Push(c, c.esi);  // 0049A2E1 push esi
    Push(c, c.edi);  // 0049A2E2 push edi
    Push(c, 0x7F8E5Cu);  // 0049A2E3 push 0x7F8E5C
    c.eax = c.esp + 0x14u;  // 0049A2E8 lea eax, [esp+0x14]
    c.edi = 0xDF2344A9u;  // 0049A2EC mov edi, 0xDF2344A9
    Push(c, c.eax);  // 0049A2F1 push eax
    c.ecx = c.ecx + 0x238u;  // 0049A2F2 add ecx, 0x238
    W32(c.esp + 0x18u, c.edi);  // 0049A2F8 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x0049A301);  // 0049A2FC call 0x00461120
    c.ecx = c.eax;  // 0049A301 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0049A308);  // 0049A303 call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 0049A308 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0049A30C push ecx
    c.ecx = R32(0x921D04u);  // 0049A30D mov ecx, [0x00921D04]
    c.ebx = 0x8AA69263u;  // 0049A313 mov ebx, 0x8AA69263
    c.ecx = c.ecx + 0x19Cu;  // 0049A318 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 0049A31E mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 0049A322 mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x0049A32B);  // 0049A326 call 0x004641E0
    c.esi = c.eax;  // 0049A32B mov esi, eax
    c.edx = c.esp + 0x18u;  // 0049A32D lea edx, [esp+0x18]
    Push(c, c.edx);  // 0049A331 push edx
    c.eax = c.esp + 0x14u;  // 0049A332 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0049A336 push eax
    c.ecx = c.esi;  // 0049A337 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049A33E);  // 0049A339 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 0049A33E mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 0049A342 mov ecx, [esi+0x08]
    c.ebp = 0u;  // 0049A345 xor ebp, ebp
    if (c.eax == c.ecx) {  // 0049A349 jnz 0x0049A366
        c.ecx = c.esp + 0x18u;  // 0049A34B lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0049A34F push ecx
        c.edx = c.esp + 0x14u;  // 0049A350 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0049A354 push edx
        c.ecx = c.esi;  // 0049A355 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049A357 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049A35B mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049A364);  // 0049A35F call 0x004608A0
        c.eax = R32(c.eax);  // 0049A364 mov eax, [eax]
    }
    c.ecx = R32(0x8C6430u);  // 0049A366 mov ecx, [0x008C6430]
    W32(c.eax + 0xCu, c.ecx);  // 0049A36C mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049A36F mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049A375 lea edx, [esp+0x18]
    c.ebx = 0x140AAA8Fu;  // 0049A379 mov ebx, 0x140AAA8F
    Push(c, c.edx);  // 0049A37E push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049A37F add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049A385 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049A389 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049A392);  // 0049A38D call 0x004641E0
    c.esi = c.eax;  // 0049A392 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049A394 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049A398 push eax
    c.ecx = c.esp + 0x1Cu;  // 0049A399 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049A39D push ecx
    c.ecx = c.esi;  // 0049A39E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049A3A5);  // 0049A3A0 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049A3A5 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049A3AC jnz 0x0049A3C9
        c.edx = c.esp + 0x18u;  // 0049A3AE lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049A3B2 push edx
        c.eax = c.esp + 0x14u;  // 0049A3B3 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049A3B7 push eax
        c.ecx = c.esi;  // 0049A3B8 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049A3BA mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049A3BE mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049A3C7);  // 0049A3C2 call 0x004608A0
        c.eax = R32(c.eax);  // 0049A3C7 mov eax, [eax]
    }
    c.ecx = R32(0x8C6448u);  // 0049A3C9 mov ecx, [0x008C6448]
    W32(c.eax + 0xCu, c.ecx);  // 0049A3CF mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049A3D2 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049A3D8 lea edx, [esp+0x18]
    c.ebx = 0x3453EC23u;  // 0049A3DC mov ebx, 0x3453EC23
    Push(c, c.edx);  // 0049A3E1 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049A3E2 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049A3E8 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049A3EC mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049A3F5);  // 0049A3F0 call 0x004641E0
    c.esi = c.eax;  // 0049A3F5 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049A3F7 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049A3FB push eax
    c.ecx = c.esp + 0x1Cu;  // 0049A3FC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049A400 push ecx
    c.ecx = c.esi;  // 0049A401 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049A408);  // 0049A403 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049A408 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049A40F jnz 0x0049A42C
        c.edx = c.esp + 0x18u;  // 0049A411 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049A415 push edx
        c.eax = c.esp + 0x14u;  // 0049A416 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049A41A push eax
        c.ecx = c.esi;  // 0049A41B mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049A41D mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049A421 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049A42A);  // 0049A425 call 0x004608A0
        c.eax = R32(c.eax);  // 0049A42A mov eax, [eax]
    }
    c.ecx = R32(0x8C643Cu);  // 0049A42C mov ecx, [0x008C643C]
    W32(c.eax + 0xCu, c.ecx);  // 0049A432 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049A435 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049A43B lea edx, [esp+0x18]
    c.ebx = 0x8BD5B2F2u;  // 0049A43F mov ebx, 0x8BD5B2F2
    Push(c, c.edx);  // 0049A444 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049A445 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049A44B mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049A44F mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049A458);  // 0049A453 call 0x004641E0
    c.esi = c.eax;  // 0049A458 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049A45A lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049A45E push eax
    c.ecx = c.esp + 0x1Cu;  // 0049A45F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049A463 push ecx
    c.ecx = c.esi;  // 0049A464 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049A46B);  // 0049A466 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049A46B mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049A472 jnz 0x0049A48F
        c.edx = c.esp + 0x18u;  // 0049A474 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049A478 push edx
        c.eax = c.esp + 0x14u;  // 0049A479 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049A47D push eax
        c.ecx = c.esi;  // 0049A47E mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049A480 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049A484 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049A48D);  // 0049A488 call 0x004608A0
        c.eax = R32(c.eax);  // 0049A48D mov eax, [eax]
    }
    c.ecx = R32(0x8C6478u);  // 0049A48F mov ecx, [0x008C6478]
    W32(c.eax + 0xCu, c.ecx);  // 0049A495 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049A498 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049A49E lea edx, [esp+0x18]
    c.ebx = 0x345EAC56u;  // 0049A4A2 mov ebx, 0x345EAC56
    Push(c, c.edx);  // 0049A4A7 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049A4A8 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049A4AE mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049A4B2 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049A4BB);  // 0049A4B6 call 0x004641E0
    c.esi = c.eax;  // 0049A4BB mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049A4BD lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049A4C1 push eax
    c.ecx = c.esp + 0x1Cu;  // 0049A4C2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049A4C6 push ecx
    c.ecx = c.esi;  // 0049A4C7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049A4CE);  // 0049A4C9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049A4CE mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049A4D5 jnz 0x0049A4F2
        c.edx = c.esp + 0x18u;  // 0049A4D7 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049A4DB push edx
        c.eax = c.esp + 0x14u;  // 0049A4DC lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049A4E0 push eax
        c.ecx = c.esi;  // 0049A4E1 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049A4E3 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049A4E7 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049A4F0);  // 0049A4EB call 0x004608A0
        c.eax = R32(c.eax);  // 0049A4F0 mov eax, [eax]
    }
    c.ecx = R32(0x8C6484u);  // 0049A4F2 mov ecx, [0x008C6484]
    W32(c.eax + 0xCu, c.ecx);  // 0049A4F8 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049A4FB mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049A501 lea edx, [esp+0x18]
    c.ebx = 0x8BA57D6Au;  // 0049A505 mov ebx, 0x8BA57D6A
    Push(c, c.edx);  // 0049A50A push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049A50B add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049A511 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049A515 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049A51E);  // 0049A519 call 0x004641E0
    c.esi = c.eax;  // 0049A51E mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049A520 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049A524 push eax
    c.ecx = c.esp + 0x1Cu;  // 0049A525 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049A529 push ecx
    c.ecx = c.esi;  // 0049A52A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049A531);  // 0049A52C call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049A531 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049A538 jnz 0x0049A555
        c.edx = c.esp + 0x18u;  // 0049A53A lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049A53E push edx
        c.eax = c.esp + 0x14u;  // 0049A53F lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049A543 push eax
        c.ecx = c.esi;  // 0049A544 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049A546 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049A54A mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049A553);  // 0049A54E call 0x004608A0
        c.eax = R32(c.eax);  // 0049A553 mov eax, [eax]
    }
    c.ecx = R32(0x8C64A8u);  // 0049A555 mov ecx, [0x008C64A8]
    W32(c.eax + 0xCu, c.ecx);  // 0049A55B mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049A55E mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049A564 lea edx, [esp+0x18]
    c.ebx = 0x95F5A760u;  // 0049A568 mov ebx, 0x95F5A760
    Push(c, c.edx);  // 0049A56D push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049A56E add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049A574 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049A578 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049A581);  // 0049A57C call 0x004641E0
    c.esi = c.eax;  // 0049A581 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049A583 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049A587 push eax
    c.ecx = c.esp + 0x1Cu;  // 0049A588 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049A58C push ecx
    c.ecx = c.esi;  // 0049A58D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049A594);  // 0049A58F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049A594 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049A59B jnz 0x0049A5B8
        c.edx = c.esp + 0x18u;  // 0049A59D lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049A5A1 push edx
        c.eax = c.esp + 0x14u;  // 0049A5A2 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049A5A6 push eax
        c.ecx = c.esi;  // 0049A5A7 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049A5A9 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049A5AD mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049A5B6);  // 0049A5B1 call 0x004608A0
        c.eax = R32(c.eax);  // 0049A5B6 mov eax, [eax]
    }
    c.ecx = R32(0x8C64B4u);  // 0049A5B8 mov ecx, [0x008C64B4]
    W32(c.eax + 0xCu, c.ecx);  // 0049A5BE mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049A5C1 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049A5C7 lea edx, [esp+0x18]
    c.ebx = 0xBEB4F706u;  // 0049A5CB mov ebx, 0xBEB4F706
    Push(c, c.edx);  // 0049A5D0 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049A5D1 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049A5D7 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049A5DB mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049A5E4);  // 0049A5DF call 0x004641E0
    c.esi = c.eax;  // 0049A5E4 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049A5E6 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049A5EA push eax
    c.ecx = c.esp + 0x1Cu;  // 0049A5EB lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049A5EF push ecx
    c.ecx = c.esi;  // 0049A5F0 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049A5F7);  // 0049A5F2 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049A5F7 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049A5FE jnz 0x0049A61B
        c.edx = c.esp + 0x18u;  // 0049A600 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049A604 push edx
        c.eax = c.esp + 0x14u;  // 0049A605 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049A609 push eax
        c.ecx = c.esi;  // 0049A60A mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049A60C mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049A610 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049A619);  // 0049A614 call 0x004608A0
        c.eax = R32(c.eax);  // 0049A619 mov eax, [eax]
    }
    c.ecx = R32(0x8C64C0u);  // 0049A61B mov ecx, [0x008C64C0]
    W32(c.eax + 0xCu, c.ecx);  // 0049A621 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049A624 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049A62A lea edx, [esp+0x18]
    c.ebx = 0x8BA57D74u;  // 0049A62E mov ebx, 0x8BA57D74
    Push(c, c.edx);  // 0049A633 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049A634 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049A63A mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049A63E mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049A647);  // 0049A642 call 0x004641E0
    c.esi = c.eax;  // 0049A647 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049A649 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049A64D push eax
    c.ecx = c.esp + 0x1Cu;  // 0049A64E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049A652 push ecx
    c.ecx = c.esi;  // 0049A653 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049A65A);  // 0049A655 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049A65A mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049A661 jnz 0x0049A67E
        c.edx = c.esp + 0x18u;  // 0049A663 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049A667 push edx
        c.eax = c.esp + 0x14u;  // 0049A668 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049A66C push eax
        c.ecx = c.esi;  // 0049A66D mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049A66F mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049A673 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049A67C);  // 0049A677 call 0x004608A0
        c.eax = R32(c.eax);  // 0049A67C mov eax, [eax]
    }
    c.ecx = R32(0x8C64CCu);  // 0049A67E mov ecx, [0x008C64CC]
    W32(c.eax + 0xCu, c.ecx);  // 0049A684 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049A687 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049A68D lea edx, [esp+0x18]
    c.ebx = 0x95F5DF60u;  // 0049A691 mov ebx, 0x95F5DF60
    Push(c, c.edx);  // 0049A696 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049A697 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049A69D mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049A6A1 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049A6AA);  // 0049A6A5 call 0x004641E0
    c.esi = c.eax;  // 0049A6AA mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049A6AC lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049A6B0 push eax
    c.ecx = c.esp + 0x1Cu;  // 0049A6B1 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049A6B5 push ecx
    c.ecx = c.esi;  // 0049A6B6 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049A6BD);  // 0049A6B8 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049A6BD mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049A6C4 jnz 0x0049A6E1
        c.edx = c.esp + 0x18u;  // 0049A6C6 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049A6CA push edx
        c.eax = c.esp + 0x14u;  // 0049A6CB lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049A6CF push eax
        c.ecx = c.esi;  // 0049A6D0 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049A6D2 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049A6D6 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049A6DF);  // 0049A6DA call 0x004608A0
        c.eax = R32(c.eax);  // 0049A6DF mov eax, [eax]
    }
    c.ecx = R32(0x8C64D8u);  // 0049A6E1 mov ecx, [0x008C64D8]
    W32(c.eax + 0xCu, c.ecx);  // 0049A6E7 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049A6EA mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049A6F0 lea edx, [esp+0x18]
    c.ebx = 0xBEBBF706u;  // 0049A6F4 mov ebx, 0xBEBBF706
    Push(c, c.edx);  // 0049A6F9 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049A6FA add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049A700 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049A704 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049A70D);  // 0049A708 call 0x004641E0
    c.esi = c.eax;  // 0049A70D mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049A70F lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049A713 push eax
    c.ecx = c.esp + 0x1Cu;  // 0049A714 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049A718 push ecx
    c.ecx = c.esi;  // 0049A719 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049A720);  // 0049A71B call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049A720 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049A727 jnz 0x0049A744
        c.edx = c.esp + 0x18u;  // 0049A729 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049A72D push edx
        c.eax = c.esp + 0x14u;  // 0049A72E lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049A732 push eax
        c.ecx = c.esi;  // 0049A733 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049A735 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049A739 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049A742);  // 0049A73D call 0x004608A0
        c.eax = R32(c.eax);  // 0049A742 mov eax, [eax]
    }
    c.ecx = R32(0x8C64E4u);  // 0049A744 mov ecx, [0x008C64E4]
    W32(c.eax + 0xCu, c.ecx);  // 0049A74A mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049A74D mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049A753 lea edx, [esp+0x18]
    c.ebx = 0x8AF9A2F2u;  // 0049A757 mov ebx, 0x8AF9A2F2
    Push(c, c.edx);  // 0049A75C push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049A75D add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049A763 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049A767 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049A770);  // 0049A76B call 0x004641E0
    c.esi = c.eax;  // 0049A770 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049A772 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049A776 push eax
    c.ecx = c.esp + 0x1Cu;  // 0049A777 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049A77B push ecx
    c.ecx = c.esi;  // 0049A77C mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049A783);  // 0049A77E call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049A783 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049A78A jnz 0x0049A7A7
        c.edx = c.esp + 0x18u;  // 0049A78C lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049A790 push edx
        c.eax = c.esp + 0x14u;  // 0049A791 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049A795 push eax
        c.ecx = c.esi;  // 0049A796 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049A798 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049A79C mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049A7A5);  // 0049A7A0 call 0x004608A0
        c.eax = R32(c.eax);  // 0049A7A5 mov eax, [eax]
    }
    c.ecx = R32(0x8C6454u);  // 0049A7A7 mov ecx, [0x008C6454]
    W32(c.eax + 0xCu, c.ecx);  // 0049A7AD mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049A7B0 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049A7B6 lea edx, [esp+0x18]
    c.ebx = 0xE0D0EEA0u;  // 0049A7BA mov ebx, 0xE0D0EEA0
    Push(c, c.edx);  // 0049A7BF push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049A7C0 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049A7C6 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049A7CA mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049A7D3);  // 0049A7CE call 0x004641E0
    c.esi = c.eax;  // 0049A7D3 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049A7D5 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049A7D9 push eax
    c.ecx = c.esp + 0x1Cu;  // 0049A7DA lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049A7DE push ecx
    c.ecx = c.esi;  // 0049A7DF mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049A7E6);  // 0049A7E1 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049A7E6 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049A7ED jnz 0x0049A80A
        c.edx = c.esp + 0x18u;  // 0049A7EF lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049A7F3 push edx
        c.eax = c.esp + 0x14u;  // 0049A7F4 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049A7F8 push eax
        c.ecx = c.esi;  // 0049A7F9 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049A7FB mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049A7FF mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049A808);  // 0049A803 call 0x004608A0
        c.eax = R32(c.eax);  // 0049A808 mov eax, [eax]
    }
    c.ecx = R32(0x8C6424u);  // 0049A80A mov ecx, [0x008C6424]
    W32(c.eax + 0xCu, c.ecx);  // 0049A810 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049A813 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049A819 lea edx, [esp+0x18]
    c.ebx = 0x8A8B7C57u;  // 0049A81D mov ebx, 0x8A8B7C57
    Push(c, c.edx);  // 0049A822 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049A823 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049A829 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049A82D mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049A836);  // 0049A831 call 0x004641E0
    c.esi = c.eax;  // 0049A836 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049A838 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049A83C push eax
    c.ecx = c.esp + 0x1Cu;  // 0049A83D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049A841 push ecx
    c.ecx = c.esi;  // 0049A842 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049A849);  // 0049A844 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049A849 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049A850 jnz 0x0049A86D
        c.edx = c.esp + 0x18u;  // 0049A852 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049A856 push edx
        c.eax = c.esp + 0x14u;  // 0049A857 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049A85B push eax
        c.ecx = c.esi;  // 0049A85C mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049A85E mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049A862 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049A86B);  // 0049A866 call 0x004608A0
        c.eax = R32(c.eax);  // 0049A86B mov eax, [eax]
    }
    c.ecx = R32(0x8C6460u);  // 0049A86D mov ecx, [0x008C6460]
    W32(c.eax + 0xCu, c.ecx);  // 0049A873 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049A876 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049A87C lea edx, [esp+0x18]
    c.ebx = 0x8A8B7C54u;  // 0049A880 mov ebx, 0x8A8B7C54
    Push(c, c.edx);  // 0049A885 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049A886 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049A88C mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049A890 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049A899);  // 0049A894 call 0x004641E0
    c.esi = c.eax;  // 0049A899 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049A89B lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049A89F push eax
    c.ecx = c.esp + 0x1Cu;  // 0049A8A0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049A8A4 push ecx
    c.ecx = c.esi;  // 0049A8A5 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049A8AC);  // 0049A8A7 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049A8AC mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049A8B3 jnz 0x0049A8D0
        c.edx = c.esp + 0x18u;  // 0049A8B5 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049A8B9 push edx
        c.eax = c.esp + 0x14u;  // 0049A8BA lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049A8BE push eax
        c.ecx = c.esi;  // 0049A8BF mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049A8C1 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049A8C5 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049A8CE);  // 0049A8C9 call 0x004608A0
        c.eax = R32(c.eax);  // 0049A8CE mov eax, [eax]
    }
    c.ecx = R32(0x8C646Cu);  // 0049A8D0 mov ecx, [0x008C646C]
    W32(c.eax + 0xCu, c.ecx);  // 0049A8D6 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049A8D9 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049A8DF lea edx, [esp+0x18]
    c.ebx = 0x7ABF9074u;  // 0049A8E3 mov ebx, 0x7ABF9074
    Push(c, c.edx);  // 0049A8E8 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049A8E9 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049A8EF mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049A8F3 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049A8FC);  // 0049A8F7 call 0x004641E0
    c.esi = c.eax;  // 0049A8FC mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049A8FE lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049A902 push eax
    c.ecx = c.esp + 0x1Cu;  // 0049A903 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049A907 push ecx
    c.ecx = c.esi;  // 0049A908 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049A90F);  // 0049A90A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049A90F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049A916 jnz 0x0049A933
        c.edx = c.esp + 0x18u;  // 0049A918 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049A91C push edx
        c.eax = c.esp + 0x14u;  // 0049A91D lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049A921 push eax
        c.ecx = c.esi;  // 0049A922 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049A924 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049A928 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049A931);  // 0049A92C call 0x004608A0
        c.eax = R32(c.eax);  // 0049A931 mov eax, [eax]
    }
    c.ecx = R32(0x8C6490u);  // 0049A933 mov ecx, [0x008C6490]
    W32(c.eax + 0xCu, c.ecx);  // 0049A939 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049A93C mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049A942 lea edx, [esp+0x18]
    c.ebx = 0xED32CEB0u;  // 0049A946 mov ebx, 0xED32CEB0
    Push(c, c.edx);  // 0049A94B push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049A94C add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049A952 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049A956 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049A95F);  // 0049A95A call 0x004641E0
    c.esi = c.eax;  // 0049A95F mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049A961 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049A965 push eax
    c.ecx = c.esp + 0x1Cu;  // 0049A966 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049A96A push ecx
    c.ecx = c.esi;  // 0049A96B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049A972);  // 0049A96D call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049A972 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049A979 jnz 0x0049A9A7
        c.edx = c.esp + 0x18u;  // 0049A97B lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049A97F push edx
        c.eax = c.esp + 0x14u;  // 0049A980 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049A984 push eax
        c.ecx = c.esi;  // 0049A985 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049A987 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049A98B mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049A994);  // 0049A98F call 0x004608A0
        c.eax = R32(c.eax);  // 0049A994 mov eax, [eax]
        c.ecx = R32(0x8C649Cu);  // 0049A996 mov ecx, [0x008C649C]
        W32(c.eax + 0xCu, c.ecx);  // 0049A99C mov [eax+0x0C], ecx
        c.edi = Pop(c);  // 0049A99F pop edi
        c.esi = Pop(c);  // 0049A9A0 pop esi
        c.ebp = Pop(c);  // 0049A9A1 pop ebp
        c.ebx = Pop(c);  // 0049A9A2 pop ebx
        c.esp = c.ebp;  // 0049A9A3 mov esp, ebp
        c.ebp = Pop(c);  // 0049A9A5 pop ebp
        return Ret(c);  // 0049A9A6 ret
    }
    c.edx = R32(0x8C649Cu);  // 0049A9A7 mov edx, [0x008C649C]
    c.edi = Pop(c);  // 0049A9AD pop edi
    W32(c.eax + 0xCu, c.edx);  // 0049A9AE mov [eax+0x0C], edx
    c.esi = Pop(c);  // 0049A9B1 pop esi
    c.ebp = Pop(c);  // 0049A9B2 pop ebp
    c.ebx = Pop(c);  // 0049A9B3 pop ebx
    c.esp = c.ebp;  // 0049A9B4 mov esp, ebp
    c.ebp = Pop(c);  // 0049A9B6 pop ebp
    return Ret(c);  // 0049A9B7 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0047B610) { decomp::BroLvl_oran_StukaBreakApart(ctx); }
DECOMP_FUNC(0048BC55) { decomp::BroLvl_oran_FlakEntriesThreadsTail(ctx); }
DECOMP_FUNC(0048C570) { decomp::BroLvl_oran_FlakEntriesThreads(ctx); }
DECOMP_FUNC(00498890) { decomp::BroLvl_oran_InitHalftrackPassengerTable(ctx); }
DECOMP_FUNC(00499BE0) { decomp::BroLvl_oran_InitHalftrackPassengerTable_499BE0(ctx); }
DECOMP_FUNC(0049A2D0) { decomp::BroLvl_oran_InitHalftrackPassengerTable_49A2D0(ctx); }
