// script / MONS1 mission section, agent 1 round 67: mons1 functions whose code is the same, instruction for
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

// AeThreadFunctor5_ent_i_str_b_ent_MONS1_Ctor (0073A750): calls ScriptString_Copy; an SEH frame; ret 0x18 (the same code as AeThreadFunctor5_ent_i_str_b_ent_KASSRINE_Ctor, 0x005650A0, of KASSRINE)
void AeThreadFunctor5_ent_i_str_b_ent_MONS1_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073A750 push 0xFFFFFFFF
    Push(c, 0x365378u);  // 0073A752 push 0x365378
    c.eax = R32(c.fs_base);  // 0073A757 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073A75D push eax
    W32(c.fs_base, c.esp);  // 0073A75E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073A765 push ecx
    Push(c, c.esi);  // 0073A766 push esi
    c.esi = c.ecx;  // 0073A767 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0073A769 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0073A76D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073A771 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0073A775 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0073A778 mov eax, [esp+0x20]
    W32(c.esi, 0x81A414u);  // 0073A77C mov dword ptr [esi], 0x81A414
    c.edx = R32(c.ecx);  // 0073A782 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 0073A784 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 0073A787 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 0073A789 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 0073A78D mov [esi+0x0C], ecx
    Push(c, c.edx);  // 0073A790 push edx
    c.ecx = c.esi + 0x10u;  // 0073A791 lea ecx, [esi+0x10]
    W32(c.esp + 0x14u, 0x0u);  // 0073A794 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x0073A7A1);  // 0073A79C call 0x0011D5E0
    c.eax = R32(c.esp + 0x28u);  // 0073A7A1 mov eax, [esp+0x28]
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0073A7A5 mov cl, byte ptr [eax]
    c.edx = R32(c.esp + 0x2Cu);  // 0073A7A7 mov edx, [esp+0x2C]
    W8(c.esi + 0x14u, uint8_t((c.ecx & 0xFF)));  // 0073A7AB mov byte ptr [esi+0x14], cl
    c.eax = R32(c.edx);  // 0073A7AE mov eax, [edx]
    c.ecx = R32(c.esp + 0x8u);  // 0073A7B0 mov ecx, [esp+0x08]
    W32(c.esi + 0x18u, c.eax);  // 0073A7B4 mov [esi+0x18], eax
    c.eax = c.esi;  // 0073A7B7 mov eax, esi
    c.esi = Pop(c);  // 0073A7B9 pop esi
    W32(c.fs_base, c.ecx);  // 0073A7BA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0073A7C1 add esp, 0x10
    return Ret(c, 0x18);  // 0073A7C4 ret 0x18
}

// Scr_StartThread_ent_arrent_hash_vec_vec_MONS1 (0073AFD0): calls AeThreadFunctor5_ent_arrent_hash_vec_vec_KASSRINE_Ctor; the script interface's 0x922928, 0x92216C; an SEH frame (the same code as Scr_StartThread_ent_arrent_hash_vec_vec_KASSRINE, 0x00565C10, of KASSRINE)
void Scr_StartThread_ent_arrent_hash_vec_vec_MONS1(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0073AFD0 push 0xFFFFFFFF
    Push(c, 0x36531Bu);  // 0073AFD2 push 0x36531B
    c.eax = R32(c.fs_base);  // 0073AFD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073AFDD push eax
    W32(c.fs_base, c.esp);  // 0073AFDE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073AFE5 push ecx
    Push(c, 0x34u);  // 0073AFE6 push 0x34
    CallAt(c, R32(0x922928u), 0x0073AFEE);  // 0073AFE8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0073AFEE add esp, 0x04
    W32(c.esp, c.eax);  // 0073AFF1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0073AFF6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0073AFFE jz 0x0073B027
        c.ecx = R32(c.esp + 0x38u);  // 0073B000 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x34u);  // 0073B004 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0073B008 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 0073B009 mov ecx, [esp+0x34]
        Push(c, c.edx);  // 0073B00D push edx
        c.edx = R32(c.esp + 0x34u);  // 0073B00E mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0073B012 push ecx
        Push(c, c.edx);  // 0073B013 push edx
        c.edx = R32(c.esp + 0x34u);  // 0073B014 mov edx, [esp+0x34]
        c.ecx = c.esp + 0x38u;  // 0073B018 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 0073B01C push ecx
        Push(c, c.edx);  // 0073B01D push edx
        c.ecx = c.eax;  // 0073B01E mov ecx, eax
        CallAt(c, 0x0073A4E0, 0x0073B025);  // 0073B020 call 0x0073A4E0
        goto loc_0073B029;  // 0073B025 jmp 0x0073B029
    }
    c.eax = 0u;  // 0073B027 xor eax, eax
loc_0073B029:
    c.ecx = R32(c.esp + 0x14u);  // 0073B029 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0073B02D mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0073B031 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0073B032 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0073B036 push eax
    c.eax = R32(c.esp + 0x28u);  // 0073B037 mov eax, [esp+0x28]
    Push(c, c.edx);  // 0073B03B push edx
    c.edx = R32(c.esp + 0x24u);  // 0073B03C mov edx, [esp+0x24]
    Push(c, c.eax);  // 0073B040 push eax
    Push(c, c.ecx);  // 0073B041 push ecx
    Push(c, c.edx);  // 0073B042 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0073B043 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0073B051);  // 0073B04B call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073B051 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0073B055 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0073B05C add esp, 0x28
    return Ret(c);  // 0073B05F ret
}

// AeThreadFunctor4_ent_str_f_str_MONS1_Dtor (0073B660): no calls: works on its arguments and the words they point to; in an SEH frame, its script strings released (the same code as AeThreadFunctor4_ent_str_f_str_PIANLUPO_Dtor, 0x00660860, of PIANLUPO) (the same code as AeThreadFunctor4_ent_str_f_str_MONS1_Dtor, 0x0073B660, of MONS1) (the same code as AeThreadFunctor4_ent_str_f_str_MONS1_Dtor, 0x0073B660, of MONS1)
void AeThreadFunctor4_ent_str_f_str_MONS1_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073B660 push 0xFFFFFFFF
    Push(c, 0x365243u);  // 0073B662 push 0x365243
    c.eax = R32(c.fs_base);  // 0073B667 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073B66D push eax
    W32(c.fs_base, c.esp);  // 0073B66E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073B675 push ecx
    Push(c, c.esi);  // 0073B676 push esi
    c.esi = c.ecx;  // 0073B677 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0073B679 mov [esp+0x04], esi
    c.ecx = c.esi + 0x14u;  // 0073B67D lea ecx, [esi+0x14]
    W32(c.esp + 0x10u, 0x1u);  // 0073B680 mov dword ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x0073B68D);  // 0073B688 call 0x0011D640
    c.ecx = c.esi + 0xCu;  // 0073B68D lea ecx, [esi+0x0C]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0073B690 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0073B69A);  // 0073B695 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0073B69A mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0073B69E mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0073B6A4 pop esi
    W32(c.fs_base, c.ecx);  // 0073B6A5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0073B6AC add esp, 0x10
    return Ret(c);  // 0073B6AF ret
}

// AeThreadFunctor4_ent_arrvec_TracerSweepAttributes_hash_MONS1_Ctor (0073B7C0): calls Vec3Vector_Assign_PROLOGUE; in an SEH frame, its script strings released (ret 0x14) (the same code as AeThreadFunctor4_ent_arrvec_TracerSweepAttributes_hash_PIANLUPO_Ctor, 0x00660AB0, of PIANLUPO) (the same code as AeThreadFunctor4_ent_arrvec_TracerSweepAttributes_hash_MONS1_Ctor, 0x0073B7C0, of MONS1) (the same code as AeThreadFunctor4_ent_arrvec_TracerSweepAttributes_hash_MONS1_Ctor, 0x0073B7C0, of MONS1)
void AeThreadFunctor4_ent_arrvec_TracerSweepAttributes_hash_MONS1_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073B7C0 push 0xFFFFFFFF
    Push(c, 0x365378u);  // 0073B7C2 push 0x365378
    c.eax = R32(c.fs_base);  // 0073B7C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073B7CD push eax
    W32(c.fs_base, c.esp);  // 0073B7CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073B7D5 push ecx
    Push(c, c.esi);  // 0073B7D6 push esi
    c.esi = c.ecx;  // 0073B7D7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0073B7D9 mov [esp+0x04], esi
    c.ecx = R32(c.esp + 0x18u);  // 0073B7DD mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 0073B7E1 mov edx, [esp+0x1C]
    W32(c.esi + 0x4u, c.ecx);  // 0073B7E5 mov [esi+0x04], ecx
    W32(c.esi, 0x81ACB8u);  // 0073B7E8 mov dword ptr [esi], 0x81ACB8
    c.ecx = R32(c.edx);  // 0073B7EE mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 0073B7F0 mov edx, [esp+0x20]
    W32(c.esi + 0x8u, c.ecx);  // 0073B7F4 mov [esi+0x08], ecx
    c.eax = 0u;  // 0073B7F7 xor eax, eax
    c.ecx = c.esi + 0xCu;  // 0073B7F9 lea ecx, [esi+0x0C]
    Push(c, c.edx);  // 0073B7FC push edx
    W32(c.esp + 0x14u, c.eax);  // 0073B7FD mov [esp+0x14], eax
    W32(c.ecx, c.eax);  // 0073B801 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0073B803 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0073B806 mov [ecx+0x08], eax
    CallAt(c, 0x0045C410, 0x0073B80E);  // 0073B809 call 0x0045C410
    c.ecx = R32(c.esp + 0x24u);  // 0073B80E mov ecx, [esp+0x24]
    c.edx = R32(c.ecx);  // 0073B812 mov edx, [ecx]
    c.eax = c.esi + 0x18u;  // 0073B814 lea eax, [esi+0x18]
    W32(c.eax, c.edx);  // 0073B817 mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 0073B819 mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 0073B81C mov [eax+0x04], edx
    c.edx = R32(c.ecx + 0x8u);  // 0073B81F mov edx, [ecx+0x08]
    W32(c.eax + 0x8u, c.edx);  // 0073B822 mov [eax+0x08], edx
    c.edx = R32(c.ecx + 0xCu);  // 0073B825 mov edx, [ecx+0x0C]
    W32(c.eax + 0xCu, c.edx);  // 0073B828 mov [eax+0x0C], edx
    c.edx = R32(c.ecx + 0x10u);  // 0073B82B mov edx, [ecx+0x10]
    W32(c.eax + 0x10u, c.edx);  // 0073B82E mov [eax+0x10], edx
    c.ecx = R32(c.ecx + 0x14u);  // 0073B831 mov ecx, [ecx+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0073B834 mov edx, [esp+0x28]
    W32(c.eax + 0x14u, c.ecx);  // 0073B838 mov [eax+0x14], ecx
    c.eax = R32(c.edx);  // 0073B83B mov eax, [edx]
    c.ecx = R32(c.esp + 0x8u);  // 0073B83D mov ecx, [esp+0x08]
    W32(c.esi + 0x30u, c.eax);  // 0073B841 mov [esi+0x30], eax
    c.eax = c.esi;  // 0073B844 mov eax, esi
    c.esi = Pop(c);  // 0073B846 pop esi
    W32(c.fs_base, c.ecx);  // 0073B847 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0073B84E add esp, 0x10
    return Ret(c, 0x14);  // 0073B851 ret 0x14
}

// AeThreadFunctor4_ent_arrvec_TracerSweepAttributes_hash_Invoke_MONS1 (0073B860): calls Vec3Vector_Assign_PROLOGUE, a call through [esi+0x04] (the same code as AeThreadFunctor4_ent_arrvec_TracerSweepAttributes_hash_Invoke_PIANLUPO, 0x00660B50, of PIANLUPO) (the same code as AeThreadFunctor4_ent_arrvec_TracerSweepAttributes_hash_Invoke_MONS1, 0x0073B860, of MONS1) (the same code as AeThreadFunctor4_ent_arrvec_TracerSweepAttributes_hash_Invoke_MONS1, 0x0073B860, of MONS1)
void AeThreadFunctor4_ent_arrvec_TracerSweepAttributes_hash_Invoke_MONS1(X86Context& c) {
    Push(c, c.ecx);  // 0073B860 push ecx
    Push(c, c.esi);  // 0073B861 push esi
    c.esi = c.ecx;  // 0073B862 mov esi, ecx
    c.eax = R32(c.esi + 0x30u);  // 0073B864 mov eax, [esi+0x30]
    Push(c, c.eax);  // 0073B867 push eax
    c.esp = c.esp - 0x18u;  // 0073B868 sub esp, 0x18
    c.ecx = c.esi + 0x18u;  // 0073B86B lea ecx, [esi+0x18]
    c.eax = R32(c.ecx);  // 0073B86E mov eax, [ecx]
    c.edx = c.esp;  // 0073B870 mov edx, esp
    W32(c.edx, c.eax);  // 0073B872 mov [edx], eax
    c.eax = R32(c.ecx + 0x4u);  // 0073B874 mov eax, [ecx+0x04]
    W32(c.edx + 0x4u, c.eax);  // 0073B877 mov [edx+0x04], eax
    c.eax = R32(c.ecx + 0x8u);  // 0073B87A mov eax, [ecx+0x08]
    W32(c.edx + 0x8u, c.eax);  // 0073B87D mov [edx+0x08], eax
    c.eax = R32(c.ecx + 0xCu);  // 0073B880 mov eax, [ecx+0x0C]
    W32(c.edx + 0xCu, c.eax);  // 0073B883 mov [edx+0x0C], eax
    c.eax = R32(c.ecx + 0x10u);  // 0073B886 mov eax, [ecx+0x10]
    c.ecx = R32(c.ecx + 0x14u);  // 0073B889 mov ecx, [ecx+0x14]
    W32(c.edx + 0x10u, c.eax);  // 0073B88C mov [edx+0x10], eax
    c.esp = c.esp - 0xCu;  // 0073B88F sub esp, 0x0C
    W32(c.edx + 0x14u, c.ecx);  // 0073B892 mov [edx+0x14], ecx
    c.ecx = c.esp;  // 0073B895 mov ecx, esp
    c.eax = 0u;  // 0073B897 xor eax, eax
    c.edx = c.esi + 0xCu;  // 0073B899 lea edx, [esi+0x0C]
    W32(c.esp + 0x2Cu, c.esp);  // 0073B89C mov [esp+0x2C], esp
    Push(c, c.edx);  // 0073B8A0 push edx
    W32(c.ecx, c.eax);  // 0073B8A1 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0073B8A3 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0073B8A6 mov [ecx+0x08], eax
    CallAt(c, 0x0045C410, 0x0073B8AE);  // 0073B8A9 call 0x0045C410
    Push(c, c.ecx);  // 0073B8AE push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0073B8AF mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0073B8B2 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0073B8B4 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 0073B8B8 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0073B8BD);  // 0073B8BA call [esi+0x04]
    c.esp = c.esp + 0x2Cu;  // 0073B8BD add esp, 0x2C
    c.esi = Pop(c);  // 0073B8C0 pop esi
    c.ecx = Pop(c);  // 0073B8C1 pop ecx
    return Ret(c);  // 0073B8C2 ret
}

// Scr_StartThread_ent_arrvec_TracerSweepAttributes_hash_MONS1 (0073B8D0): calls the script interface's ScrIface_Alloc, AeThreadFunctor4_ent_arrvec_TracerSweepAttributes_hash_PIANLUPO_Ctor, the script interface's Scr_CreateThread; in an SEH frame, its script strings released (the same code as Scr_StartThread_ent_arrvec_TracerSweepAttributes_hash_PIANLUPO, 0x00660BC0, of PIANLUPO) (the same code as Scr_StartThread_ent_arrvec_TracerSweepAttributes_hash_MONS1, 0x0073B8D0, of MONS1) (the same code as Scr_StartThread_ent_arrvec_TracerSweepAttributes_hash_MONS1, 0x0073B8D0, of MONS1)
void Scr_StartThread_ent_arrvec_TracerSweepAttributes_hash_MONS1(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0073B8D0 push 0xFFFFFFFF
    Push(c, 0x36531Bu);  // 0073B8D2 push 0x36531B
    c.eax = R32(c.fs_base);  // 0073B8D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073B8DD push eax
    W32(c.fs_base, c.esp);  // 0073B8DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073B8E5 push ecx
    Push(c, 0x34u);  // 0073B8E6 push 0x34
    CallAt(c, R32(0x922928u), 0x0073B8EE);  // 0073B8E8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0073B8EE add esp, 0x04
    W32(c.esp, c.eax);  // 0073B8F1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0073B8F6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0073B8FE jz 0x0073B922
        c.ecx = R32(c.esp + 0x34u);  // 0073B900 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 0073B904 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 0073B908 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0073B909 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 0073B90D push edx
        Push(c, c.ecx);  // 0073B90E push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0073B90F mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 0073B913 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0073B917 push edx
        Push(c, c.ecx);  // 0073B918 push ecx
        c.ecx = c.eax;  // 0073B919 mov ecx, eax
        CallAt(c, 0x0073B7C0, 0x0073B920);  // 0073B91B call 0x0073B7C0
        goto loc_0073B924;  // 0073B920 jmp 0x0073B924
    }
    c.eax = 0u;  // 0073B922 xor eax, eax
loc_0073B924:
    c.edx = R32(c.esp + 0x14u);  // 0073B924 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0073B928 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0073B92C push edx
    c.edx = R32(c.esp + 0x20u);  // 0073B92D mov edx, [esp+0x20]
    Push(c, c.eax);  // 0073B931 push eax
    c.eax = R32(c.esp + 0x30u);  // 0073B932 mov eax, [esp+0x30]
    Push(c, c.eax);  // 0073B936 push eax
    c.eax = R32(c.esp + 0x24u);  // 0073B937 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0073B93B push ecx
    Push(c, c.edx);  // 0073B93C push edx
    Push(c, c.eax);  // 0073B93D push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0073B93E mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0073B94C);  // 0073B946 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073B94C mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0073B950 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0073B957 add esp, 0x28
    return Ret(c);  // 0073B95A ret
}

// LevelScript_mons1_ModuleEntry (00739560): the level module's entry: the engine's interface table (the second argument) called to register it, the script interface slots (0x922140) and the object callbacks set (Scr_SetObjectCallbacks), the level's functions stored in the table and the anim names (anim_main_*) registered (the same code as LevelScript_prologue_ModuleEntry, 0x004588D0, of PROLOGUE)
void LevelScript_mons1_ModuleEntry(X86Context& c) {
    Push(c, c.esi);  // 00739560 push esi
    c.esi = R32(c.esp + 0xCu);  // 00739561 mov esi, [esp+0x0C]
    CallAt(c, R32(c.esi + 0x90u), 0x0073956B);  // 00739565 call [esi+0x90]
    c.eax = R32(c.esp + 0x8u);  // 0073956B mov eax, [esp+0x08]
    Push(c, 0x9Cu);  // 0073956F push 0x9C
    W32(c.eax, 0x922140u);  // 00739574 mov dword ptr [eax], 0x922140
    Push(c, 0xD1Cu);  // 0073957A push 0xD1C
    W8(0x922164u, uint8_t(0x0u));  // 0073957F mov byte ptr [0x00922164], 0x00
    CallAt(c, R32(c.esi), 0x00739588);  // 00739586 call [esi]
    Push(c, c.esi);  // 00739588 push esi
    W32(0x922E70u, 0x700930u);  // 00739589 mov dword ptr [0x00922E70], 0x700930
    CallAt(c, 0x0011F180, 0x00739598);  // 00739593 call 0x0011F180
    Push(c, c.esi);  // 00739598 push esi
    CallAt(c, 0x00721CB0, 0x0073959E);  // 00739599 call 0x00721CB0
    Push(c, 0x1DCCA0u);  // 0073959E push 0x1DCCA0
    Push(c, 0x83A884u);  // 007395A3 push 0x83A884
    W32(c.esi + 0x74u, 0x6D9CC0u);  // 007395A8 mov dword ptr [esi+0x74], 0x6D9CC0
    W32(c.esi + 0x58u, 0x6DA140u);  // 007395AF mov dword ptr [esi+0x58], 0x6DA140
    W32(c.esi + 0x5Cu, 0x6D9E90u);  // 007395B6 mov dword ptr [esi+0x5C], 0x6D9E90
    W32(c.esi + 0x60u, 0x6DA050u);  // 007395BD mov dword ptr [esi+0x60], 0x6DA050
    W32(c.esi + 0x54u, 0x6D9EA0u);  // 007395C4 mov dword ptr [esi+0x54], 0x6D9EA0
    W32(c.esi + 0x68u, 0x6DA170u);  // 007395CB mov dword ptr [esi+0x68], 0x6DA170
    W32(c.esi + 0x64u, 0x6DA180u);  // 007395D2 mov dword ptr [esi+0x64], 0x6DA180
    W32(c.esi + 0x6Cu, 0x6DA190u);  // 007395D9 mov dword ptr [esi+0x6C], 0x6DA190
    W32(c.esi + 0x70u, 0x6D9E80u);  // 007395E0 mov dword ptr [esi+0x70], 0x6D9E80
    W32(c.esi + 0x88u, 0x6DA1E0u);  // 007395E7 mov dword ptr [esi+0x88], 0x6DA1E0
    W32(c.esi + 0x8Cu, 0x7245A0u);  // 007395F1 mov dword ptr [esi+0x8C], 0x7245A0
    W32(c.esi + 0x84u, 0x1ACC10u);  // 007395FB mov dword ptr [esi+0x84], 0x1ACC10
    W32(c.esi + 0x80u, 0x700420u);  // 00739605 mov dword ptr [esi+0x80], 0x700420
    CallAt(c, R32(c.esi + 0x94u), 0x00739615);  // 0073960F call [esi+0x94]
    Push(c, 0x1DD850u);  // 00739615 push 0x1DD850
    Push(c, 0x83A870u);  // 0073961A push 0x83A870
    CallAt(c, R32(c.esi + 0x94u), 0x00739625);  // 0073961F call [esi+0x94]
    Push(c, 0x1DCCD0u);  // 00739625 push 0x1DCCD0
    Push(c, 0x83A850u);  // 0073962A push 0x83A850
    CallAt(c, R32(c.esi + 0x94u), 0x00739635);  // 0073962F call [esi+0x94]
    Push(c, 0x1DE940u);  // 00739635 push 0x1DE940
    Push(c, 0x83A834u);  // 0073963A push 0x83A834
    CallAt(c, R32(c.esi + 0x94u), 0x00739645);  // 0073963F call [esi+0x94]
    Push(c, 0x1D96D0u);  // 00739645 push 0x1D96D0
    Push(c, 0x83A818u);  // 0073964A push 0x83A818
    CallAt(c, R32(c.esi + 0x94u), 0x00739655);  // 0073964F call [esi+0x94]
    Push(c, 0x1DCCF0u);  // 00739655 push 0x1DCCF0
    Push(c, 0x83A800u);  // 0073965A push 0x83A800
    CallAt(c, R32(c.esi + 0x94u), 0x00739665);  // 0073965F call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 00739665 add esp, 0x40
    Push(c, 0x1DD870u);  // 00739668 push 0x1DD870
    Push(c, 0x83A7E8u);  // 0073966D push 0x83A7E8
    CallAt(c, R32(c.esi + 0x94u), 0x00739678);  // 00739672 call [esi+0x94]
    Push(c, 0x1DE960u);  // 00739678 push 0x1DE960
    Push(c, 0x83A7D0u);  // 0073967D push 0x83A7D0
    CallAt(c, R32(c.esi + 0x94u), 0x00739688);  // 00739682 call [esi+0x94]
    Push(c, 0x1DD890u);  // 00739688 push 0x1DD890
    Push(c, 0x83A7B8u);  // 0073968D push 0x83A7B8
    CallAt(c, R32(c.esi + 0x94u), 0x00739698);  // 00739692 call [esi+0x94]
    Push(c, 0x1DD8B0u);  // 00739698 push 0x1DD8B0
    Push(c, 0x83A7A0u);  // 0073969D push 0x83A7A0
    CallAt(c, R32(c.esi + 0x94u), 0x007396A8);  // 007396A2 call [esi+0x94]
    Push(c, 0x1D96F0u);  // 007396A8 push 0x1D96F0
    Push(c, 0x83A784u);  // 007396AD push 0x83A784
    CallAt(c, R32(c.esi + 0x94u), 0x007396B8);  // 007396B2 call [esi+0x94]
    Push(c, 0x1D9710u);  // 007396B8 push 0x1D9710
    Push(c, 0x83A768u);  // 007396BD push 0x83A768
    CallAt(c, R32(c.esi + 0x94u), 0x007396C8);  // 007396C2 call [esi+0x94]
    Push(c, 0x1D9730u);  // 007396C8 push 0x1D9730
    Push(c, 0x83A758u);  // 007396CD push 0x83A758
    CallAt(c, R32(c.esi + 0x94u), 0x007396D8);  // 007396D2 call [esi+0x94]
    Push(c, 0x1C79E0u);  // 007396D8 push 0x1C79E0
    Push(c, 0x83A738u);  // 007396DD push 0x83A738
    CallAt(c, R32(c.esi + 0x94u), 0x007396E8);  // 007396E2 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 007396E8 add esp, 0x40
    Push(c, 0x1CDB10u);  // 007396EB push 0x1CDB10
    Push(c, 0x83A728u);  // 007396F0 push 0x83A728
    CallAt(c, R32(c.esi + 0x94u), 0x007396FB);  // 007396F5 call [esi+0x94]
    Push(c, 0x1E3DA0u);  // 007396FB push 0x1E3DA0
    Push(c, 0x83A714u);  // 00739700 push 0x83A714
    CallAt(c, R32(c.esi + 0x94u), 0x0073970B);  // 00739705 call [esi+0x94]
    Push(c, 0x1E3C60u);  // 0073970B push 0x1E3C60
    Push(c, 0x83A704u);  // 00739710 push 0x83A704
    CallAt(c, R32(c.esi + 0x94u), 0x0073971B);  // 00739715 call [esi+0x94]
    Push(c, 0x1DCD10u);  // 0073971B push 0x1DCD10
    Push(c, 0x83A6F4u);  // 00739720 push 0x83A6F4
    CallAt(c, R32(c.esi + 0x94u), 0x0073972B);  // 00739725 call [esi+0x94]
    Push(c, 0x1CDB30u);  // 0073972B push 0x1CDB30
    Push(c, 0x83A6E0u);  // 00739730 push 0x83A6E0
    CallAt(c, R32(c.esi + 0x94u), 0x0073973B);  // 00739735 call [esi+0x94]
    Push(c, 0x1C25F0u);  // 0073973B push 0x1C25F0
    Push(c, 0x83A6C8u);  // 00739740 push 0x83A6C8
    CallAt(c, R32(c.esi + 0x94u), 0x0073974B);  // 00739745 call [esi+0x94]
    Push(c, 0x1ACAC0u);  // 0073974B push 0x1ACAC0
    Push(c, 0x83A6ACu);  // 00739750 push 0x83A6AC
    CallAt(c, R32(c.esi + 0x94u), 0x0073975B);  // 00739755 call [esi+0x94]
    Push(c, 0x1C7A00u);  // 0073975B push 0x1C7A00
    Push(c, 0x83A69Cu);  // 00739760 push 0x83A69C
    CallAt(c, R32(c.esi + 0x94u), 0x0073976B);  // 00739765 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 0073976B add esp, 0x40
    Push(c, 0x1C7A40u);  // 0073976E push 0x1C7A40
    Push(c, 0x7F8C78u);  // 00739773 push 0x7F8C78
    CallAt(c, R32(c.esi + 0x94u), 0x0073977E);  // 00739778 call [esi+0x94]
    Push(c, 0x1C7A70u);  // 0073977E push 0x1C7A70
    Push(c, 0x7F8C6Cu);  // 00739783 push 0x7F8C6C
    CallAt(c, R32(c.esi + 0x94u), 0x0073978E);  // 00739788 call [esi+0x94]
    Push(c, 0x1C2610u);  // 0073978E push 0x1C2610
    Push(c, 0x7F8C5Cu);  // 00739793 push 0x7F8C5C
    CallAt(c, R32(c.esi + 0x94u), 0x0073979E);  // 00739798 call [esi+0x94]
    Push(c, 0x1C2640u);  // 0073979E push 0x1C2640
    Push(c, 0x7F8C4Cu);  // 007397A3 push 0x7F8C4C
    CallAt(c, R32(c.esi + 0x94u), 0x007397AE);  // 007397A8 call [esi+0x94]
    Push(c, 0x1C7AA0u);  // 007397AE push 0x1C7AA0
    Push(c, 0x7F8C3Cu);  // 007397B3 push 0x7F8C3C
    CallAt(c, R32(c.esi + 0x94u), 0x007397BE);  // 007397B8 call [esi+0x94]
    Push(c, 0x1836A0u);  // 007397BE push 0x1836A0
    Push(c, 0x83A5F0u);  // 007397C3 push 0x83A5F0
    CallAt(c, R32(c.esi + 0x94u), 0x007397CE);  // 007397C8 call [esi+0x94]
    Push(c, 0x1836C0u);  // 007397CE push 0x1836C0
    Push(c, 0x83A5C0u);  // 007397D3 push 0x83A5C0
    CallAt(c, R32(c.esi + 0x94u), 0x007397DE);  // 007397D8 call [esi+0x94]
    Push(c, 0x1836E0u);  // 007397DE push 0x1836E0
    Push(c, 0x83A4FCu);  // 007397E3 push 0x83A4FC
    CallAt(c, R32(c.esi + 0x94u), 0x007397EE);  // 007397E8 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 007397EE add esp, 0x40
    Push(c, 0x1B8D80u);  // 007397F1 push 0x1B8D80
    Push(c, 0x7F8C30u);  // 007397F6 push 0x7F8C30
    CallAt(c, R32(c.esi + 0x94u), 0x00739801);  // 007397FB call [esi+0x94]
    Push(c, 0x1B8D60u);  // 00739801 push 0x1B8D60
    Push(c, 0x7F8C24u);  // 00739806 push 0x7F8C24
    CallAt(c, R32(c.esi + 0x94u), 0x00739811);  // 0073980B call [esi+0x94]
    Push(c, 0x1B8C80u);  // 00739811 push 0x1B8C80
    Push(c, 0x7F8C18u);  // 00739816 push 0x7F8C18
    CallAt(c, R32(c.esi + 0x94u), 0x00739821);  // 0073981B call [esi+0x94]
    Push(c, 0x1B8CA0u);  // 00739821 push 0x1B8CA0
    Push(c, 0x7F8C08u);  // 00739826 push 0x7F8C08
    CallAt(c, R32(c.esi + 0x94u), 0x00739831);  // 0073982B call [esi+0x94]
    Push(c, 0x1B8D00u);  // 00739831 push 0x1B8D00
    Push(c, 0x7F8BFCu);  // 00739836 push 0x7F8BFC
    CallAt(c, R32(c.esi + 0x94u), 0x00739841);  // 0073983B call [esi+0x94]
    Push(c, 0x1B8D00u);  // 00739841 push 0x1B8D00
    Push(c, 0x7F8BECu);  // 00739846 push 0x7F8BEC
    CallAt(c, R32(c.esi + 0x94u), 0x00739851);  // 0073984B call [esi+0x94]
    Push(c, 0x1B8D20u);  // 00739851 push 0x1B8D20
    Push(c, 0x7F8BDCu);  // 00739856 push 0x7F8BDC
    CallAt(c, R32(c.esi + 0x94u), 0x00739861);  // 0073985B call [esi+0x94]
    Push(c, 0x1B8D40u);  // 00739861 push 0x1B8D40
    Push(c, 0x7F8BC8u);  // 00739866 push 0x7F8BC8
    CallAt(c, R32(c.esi + 0x94u), 0x00739871);  // 0073986B call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 00739871 add esp, 0x40
    Push(c, 0x1B8E00u);  // 00739874 push 0x1B8E00
    Push(c, 0x7F8BBCu);  // 00739879 push 0x7F8BBC
    CallAt(c, R32(c.esi + 0x94u), 0x00739884);  // 0073987E call [esi+0x94]
    Push(c, 0x1B8C60u);  // 00739884 push 0x1B8C60
    Push(c, 0x7F8BACu);  // 00739889 push 0x7F8BAC
    CallAt(c, R32(c.esi + 0x94u), 0x00739894);  // 0073988E call [esi+0x94]
    Push(c, 0x1B8E80u);  // 00739894 push 0x1B8E80
    Push(c, 0x7F8BA0u);  // 00739899 push 0x7F8BA0
    CallAt(c, R32(c.esi + 0x94u), 0x007398A4);  // 0073989E call [esi+0x94]
    Push(c, 0x1B8CC0u);  // 007398A4 push 0x1B8CC0
    Push(c, 0x7F8B90u);  // 007398A9 push 0x7F8B90
    CallAt(c, R32(c.esi + 0x94u), 0x007398B4);  // 007398AE call [esi+0x94]
    Push(c, 0x1B8CE0u);  // 007398B4 push 0x1B8CE0
    Push(c, 0x7F8B80u);  // 007398B9 push 0x7F8B80
    CallAt(c, R32(c.esi + 0x94u), 0x007398C4);  // 007398BE call [esi+0x94]
    Push(c, 0x1B8DC0u);  // 007398C4 push 0x1B8DC0
    Push(c, 0x7F8B74u);  // 007398C9 push 0x7F8B74
    CallAt(c, R32(c.esi + 0x94u), 0x007398D4);  // 007398CE call [esi+0x94]
    Push(c, 0x1B8DE0u);  // 007398D4 push 0x1B8DE0
    Push(c, 0x7F8B68u);  // 007398D9 push 0x7F8B68
    CallAt(c, R32(c.esi + 0x94u), 0x007398E4);  // 007398DE call [esi+0x94]
    Push(c, 0x1B8E60u);  // 007398E4 push 0x1B8E60
    Push(c, 0x7F8B5Cu);  // 007398E9 push 0x7F8B5C
    CallAt(c, R32(c.esi + 0x94u), 0x007398F4);  // 007398EE call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 007398F4 add esp, 0x40
    Push(c, 0x1B8E20u);  // 007398F7 push 0x1B8E20
    Push(c, 0x7F8B54u);  // 007398FC push 0x7F8B54
    CallAt(c, R32(c.esi + 0x94u), 0x00739907);  // 00739901 call [esi+0x94]
    Push(c, 0x1B8DA0u);  // 00739907 push 0x1B8DA0
    Push(c, 0x7F8B44u);  // 0073990C push 0x7F8B44
    CallAt(c, R32(c.esi + 0x94u), 0x00739917);  // 00739911 call [esi+0x94]
    Push(c, 0x1B8E40u);  // 00739917 push 0x1B8E40
    Push(c, 0x7F8B38u);  // 0073991C push 0x7F8B38
    CallAt(c, R32(c.esi + 0x94u), 0x00739927);  // 00739921 call [esi+0x94]
    Push(c, 0x1B8EA0u);  // 00739927 push 0x1B8EA0
    Push(c, 0x7F8B2Cu);  // 0073992C push 0x7F8B2C
    CallAt(c, R32(c.esi + 0x94u), 0x00739937);  // 00739931 call [esi+0x94]
    c.esp = c.esp + 0x20u;  // 00739937 add esp, 0x20
    c.eax = 0x739420u;  // 0073993A mov eax, 0x739420
    c.esi = Pop(c);  // 0073993F pop esi
    return Ret(c);  // 00739940 ret
}

// AeThreadFunctor4_ent_ent_i_str_MONS1_Ctor (00739A70): calls ScriptString_Copy; an SEH frame; ret 0x14 (the same code as AeThreadFunctor4_ent_ent_i_str_KASSPASS_Ctor, 0x0052BD90, of KASSPASS)
void AeThreadFunctor4_ent_ent_i_str_MONS1_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00739A70 push 0xFFFFFFFF
    Push(c, 0x365378u);  // 00739A72 push 0x365378
    c.eax = R32(c.fs_base);  // 00739A77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00739A7D push eax
    W32(c.fs_base, c.esp);  // 00739A7E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00739A85 push ecx
    Push(c, c.esi);  // 00739A86 push esi
    c.esi = c.ecx;  // 00739A87 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00739A89 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 00739A8D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00739A91 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 00739A95 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 00739A98 mov eax, [esp+0x20]
    W32(c.esi, 0x81A354u);  // 00739A9C mov dword ptr [esi], 0x81A354
    c.edx = R32(c.ecx);  // 00739AA2 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 00739AA4 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 00739AA7 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 00739AA9 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 00739AAD mov [esi+0x0C], ecx
    c.ecx = R32(c.esp + 0x28u);  // 00739AB0 mov ecx, [esp+0x28]
    c.eax = R32(c.edx);  // 00739AB4 mov eax, [edx]
    Push(c, c.ecx);  // 00739AB6 push ecx
    c.ecx = c.esi + 0x14u;  // 00739AB7 lea ecx, [esi+0x14]
    W32(c.esp + 0x14u, 0x0u);  // 00739ABA mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x10u, c.eax);  // 00739AC2 mov [esi+0x10], eax
    CallAt(c, 0x0011D5E0, 0x00739ACA);  // 00739AC5 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 00739ACA mov ecx, [esp+0x08]
    c.eax = c.esi;  // 00739ACE mov eax, esi
    c.esi = Pop(c);  // 00739AD0 pop esi
    W32(c.fs_base, c.ecx);  // 00739AD1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00739AD8 add esp, 0x10
    return Ret(c, 0x14);  // 00739ADB ret 0x14
}

// AeThreadFunctor4_ent_ent_i_str_MONS1_Ctor_73A0B0 (0073A0B0): calls ScriptString_Copy; an SEH frame; ret 0x14 (the same code as AeThreadFunctor4_ent_ent_i_str_KASSPASS_Ctor, 0x0052BD90, of KASSPASS)
void AeThreadFunctor4_ent_ent_i_str_MONS1_Ctor_73A0B0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073A0B0 push 0xFFFFFFFF
    Push(c, 0x365378u);  // 0073A0B2 push 0x365378
    c.eax = R32(c.fs_base);  // 0073A0B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073A0BD push eax
    W32(c.fs_base, c.esp);  // 0073A0BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073A0C5 push ecx
    Push(c, c.esi);  // 0073A0C6 push esi
    c.esi = c.ecx;  // 0073A0C7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0073A0C9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0073A0CD mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073A0D1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0073A0D5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0073A0D8 mov eax, [esp+0x20]
    W32(c.esi, 0x81A39Cu);  // 0073A0DC mov dword ptr [esi], 0x81A39C
    c.edx = R32(c.ecx);  // 0073A0E2 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 0073A0E4 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 0073A0E7 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 0073A0E9 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 0073A0ED mov [esi+0x0C], ecx
    c.ecx = R32(c.esp + 0x28u);  // 0073A0F0 mov ecx, [esp+0x28]
    c.eax = R32(c.edx);  // 0073A0F4 mov eax, [edx]
    Push(c, c.ecx);  // 0073A0F6 push ecx
    c.ecx = c.esi + 0x14u;  // 0073A0F7 lea ecx, [esi+0x14]
    W32(c.esp + 0x14u, 0x0u);  // 0073A0FA mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x10u, c.eax);  // 0073A102 mov [esi+0x10], eax
    CallAt(c, 0x0011D5E0, 0x0073A10A);  // 0073A105 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 0073A10A mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0073A10E mov eax, esi
    c.esi = Pop(c);  // 0073A110 pop esi
    W32(c.fs_base, c.ecx);  // 0073A111 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0073A118 add esp, 0x10
    return Ret(c, 0x14);  // 0073A11B ret 0x14
}

// AeThreadFunctor4_ent_ent_i_str_Invoke_MONS1 (0073A120): calls ScriptString_Copy (the same code as AeThreadFunctor4_ent_ent_i_str_Invoke, 0x0052BE00, of KASSPASS)
void AeThreadFunctor4_ent_ent_i_str_Invoke_MONS1(X86Context& c) {
    Push(c, c.ecx);  // 0073A120 push ecx
    Push(c, c.esi);  // 0073A121 push esi
    c.esi = c.ecx;  // 0073A122 mov esi, ecx
    Push(c, c.ecx);  // 0073A124 push ecx
    c.eax = c.esi + 0x14u;  // 0073A125 lea eax, [esi+0x14]
    c.ecx = c.esp;  // 0073A128 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0073A12A mov [esp+0x08], esp
    Push(c, c.eax);  // 0073A12E push eax
    CallAt(c, 0x0011D5E0, 0x0073A134);  // 0073A12F call 0x0011D5E0
    c.ecx = R32(c.esi + 0x10u);  // 0073A134 mov ecx, [esi+0x10]
    c.edx = R32(c.esi + 0xCu);  // 0073A137 mov edx, [esi+0x0C]
    Push(c, c.ecx);  // 0073A13A push ecx
    Push(c, c.ecx);  // 0073A13B push ecx
    c.eax = c.esp;  // 0073A13C mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0073A13E mov [esp+0x10], esp
    Push(c, c.ecx);  // 0073A142 push ecx
    W32(c.eax, c.edx);  // 0073A143 mov [eax], edx
    c.ecx = R32(c.esi + 0x8u);  // 0073A145 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0073A148 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0073A14A mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0073A14E mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0073A153);  // 0073A150 call [esi+0x04]
    c.esp = c.esp + 0x10u;  // 0073A153 add esp, 0x10
    c.esi = Pop(c);  // 0073A156 pop esi
    c.ecx = Pop(c);  // 0073A157 pop ecx
    return Ret(c);  // 0073A158 ret
}

// AeThreadFunctor4_ent_str_f_str_MONS1_Ctor (0073A3E0): no calls: works on its arguments and the words they point to; in an SEH frame, its script strings released (ret 0x14) (the same code as AeThreadFunctor4_ent_str_f_str_PIANLUPO_Ctor, 0x0065FE50, of PIANLUPO) (the same code as AeThreadFunctor4_ent_str_f_str_MONS1_Ctor, 0x0073A3E0, of MONS1) (the same code as AeThreadFunctor4_ent_str_f_str_MONS1_Ctor, 0x0073A3E0, of MONS1)
void AeThreadFunctor4_ent_str_f_str_MONS1_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073A3E0 push 0xFFFFFFFF
    Push(c, 0x365243u);  // 0073A3E2 push 0x365243
    c.eax = R32(c.fs_base);  // 0073A3E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073A3ED push eax
    W32(c.fs_base, c.esp);  // 0073A3EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073A3F5 push ecx
    Push(c, c.esi);  // 0073A3F6 push esi
    c.esi = c.ecx;  // 0073A3F7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0073A3F9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0073A3FD mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073A401 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0073A405 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0073A408 mov eax, [esp+0x20]
    W32(c.esi, 0x81A3E4u);  // 0073A40C mov dword ptr [esi], 0x81A3E4
    c.edx = R32(c.ecx);  // 0073A412 mov edx, [ecx]
    Push(c, c.eax);  // 0073A414 push eax
    c.ecx = c.esi + 0xCu;  // 0073A415 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 0073A418 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 0073A420 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x0073A428);  // 0073A423 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 0073A428 mov ecx, [esp+0x24]
    c.edx = R32(c.ecx);  // 0073A42C mov edx, [ecx]
    c.eax = R32(c.esp + 0x28u);  // 0073A42E mov eax, [esp+0x28]
    Push(c, c.eax);  // 0073A432 push eax
    c.ecx = c.esi + 0x14u;  // 0073A433 lea ecx, [esi+0x14]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0073A436 mov byte ptr [esp+0x14], 0x01
    W32(c.esi + 0x10u, c.edx);  // 0073A43B mov [esi+0x10], edx
    CallAt(c, 0x0011D5E0, 0x0073A443);  // 0073A43E call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 0073A443 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0073A447 mov eax, esi
    c.esi = Pop(c);  // 0073A449 pop esi
    W32(c.fs_base, c.ecx);  // 0073A44A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0073A451 add esp, 0x10
    return Ret(c, 0x14);  // 0073A454 ret 0x14
}

// BroLvl_mons1_FlakGunCrew_Threads (007063E0): a piece of BroLvl_tunisia_FlakGunCrew (+0x280); the crew threads of BroLvl_tunisia_FlakGunCrew; calls ScrField_5E241A2A_IsDefined_TUNISIA, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Scr_StartThread_ent_ent_hash_PROLOGUE; a loop (the same code as BroLvl_tunisia_FlakGunCrew_Threads, 0x004DC320, of TUNISIA)
void BroLvl_mons1_FlakGunCrew_Threads(X86Context& c) {
    Push(c, c.ecx);  // 007063E0 push ecx
    Push(c, c.ebx);  // 007063E1 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 007063E2 mov ebx, [esp+0x0C]
    Push(c, c.esi);  // 007063E6 push esi
    Push(c, c.edi);  // 007063E7 push edi
    Push(c, c.ecx);  // 007063E8 push ecx
    c.eax = c.esp;  // 007063E9 mov eax, esp
    c.esi = c.esp + 0x13u;  // 007063EB lea esi, [esp+0x13]
    W32(c.eax, c.ebx);  // 007063EF mov [eax], ebx
    CallAt(c, 0x006F3220, 0x007063F6);  // 007063F1 call 0x006F3220
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 007063F6 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 007063F8 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_0070649F;  // 007063FD jz 0x0070649F
    c.esi = 0u;  // 00706403 xor esi, esi
loc_00706405:
    Push(c, c.ebx);  // 00706405 push ebx
    CallAt(c, 0x0011DB20, 0x0070640B);  // 00706406 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0070640B add esp, 0x04
    if (c.eax == 0) {  // 00706410 jnz 0x00706417
        c.eax = 0x922E94u;  // 00706412 mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 00706417 push 0x5E241A2A
    c.ecx = c.eax;  // 0070641C mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00706423);  // 0070641E call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 00706423 mov eax, [eax+0x08]
    c.ecx = 0u;  // 00706426 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 0070642A setl cl
    c.eax = c.ecx;  // 0070642D mov eax, ecx
    if (c.eax == 0) goto loc_0070649F;  // 00706431 jz 0x0070649F
    c.edx = c.esp + 0x18u;  // 00706433 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00706437 push edx
    c.eax = c.esp + 0x18u;  // 00706438 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070643C push eax
    Push(c, c.ebx);  // 0070643D push ebx
    CallAt(c, 0x0011DB20, 0x00706443);  // 0070643E call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00706443 add esp, 0x04
    if (c.eax == 0) {  // 00706448 jnz 0x0070644F
        c.eax = 0x922E94u;  // 0070644A mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 0070644F push 0x5E241A2A
    c.ecx = c.eax;  // 00706454 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0070645B);  // 00706456 call 0x0045CD50
    c.edi = c.eax;  // 0070645B mov edi, eax
    if (c.esi < R32(c.edi + 0x8u)) {  // 00706460 jnb 0x00706469
        c.ecx = R32(c.edi);  // 00706462 mov ecx, [edi]
        c.eax = c.ecx + c.esi * 4;  // 00706464 lea eax, [ecx+esi*4]
        goto loc_0070647D;  // 00706467 jmp 0x0070647D
    }
    c.eax = c.esi + 0x1u;  // 00706469 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 0070646C lea edx, [eax+0x03]
    Push(c, c.edx);  // 0070646F push edx
    Push(c, c.eax);  // 00706470 push eax
    c.ecx = c.edi;  // 00706471 mov ecx, edi
    CallAt(c, 0x00015A90, 0x00706478);  // 00706473 call 0x00015A90
    c.eax = R32(c.edi);  // 00706478 mov eax, [edi]
    c.eax = c.eax + c.esi * 4;  // 0070647A lea eax, [eax+esi*4]
loc_0070647D:
    c.edx = R32(c.eax);  // 0070647D mov edx, [eax]
    Push(c, c.ecx);  // 0070647F push ecx
    c.ecx = c.esp;  // 00706480 mov ecx, esp
    Push(c, 0x702F50u);  // 00706482 push 0x702F50
    Push(c, 0x0u);  // 00706487 push 0x00
    Push(c, 0x0u);  // 00706489 push 0x00
    Push(c, 0x0u);  // 0070648B push 0x00
    Push(c, 0x0u);  // 0070648D push 0x00
    W32(c.ecx, c.edx);  // 0070648F mov [ecx], edx
    CallAt(c, 0x0045A9D0, 0x00706496);  // 00706491 call 0x0045A9D0
    c.esp = c.esp + 0x20u;  // 00706496 add esp, 0x20
    c.esi = c.esi + 1u;  // 00706499 inc esi
    goto loc_00706405;  // 0070649A jmp 0x00706405
loc_0070649F:
    c.edi = Pop(c);  // 0070649F pop edi
    c.esi = Pop(c);  // 007064A0 pop esi
    c.ebx = Pop(c);  // 007064A1 pop ebx
    c.ecx = Pop(c);  // 007064A2 pop ecx
    return Ret(c);  // 007064A3 ret
}

// BroLvl_mons1_Event3MgHideTrigger (007072D0): the event3_mg_hidetrigger entities read (Scr_GetArgStrings) and a thread started on each (0x922928, 0x92216C) (the same code as BroLvl_prologue_Event3MgHideTrigger, 0x0042D1A0, of PROLOGUE)
void BroLvl_mons1_Event3MgHideTrigger(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 007072D0 push 0xFFFFFFFF
    Push(c, 0x362842u);  // 007072D2 push 0x362842
    c.eax = R32(c.fs_base);  // 007072D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007072DD push eax
    W32(c.fs_base, c.esp);  // 007072DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 007072E5 sub esp, 0x10
    Push(c, c.ebx);  // 007072E8 push ebx
    c.ebx = 0u;  // 007072E9 xor ebx, ebx
    Push(c, c.esi);  // 007072EB push esi
    W32(c.esp + 0xCu, c.ebx);  // 007072EC mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 007072F0 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 007072F4 mov [esp+0x14], ebx
    Push(c, 0x8128DCu);  // 007072F8 push 0x8128DC
    c.ecx = c.esp + 0xCu;  // 007072FD lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 00707301 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x0070730A);  // 00707305 call 0x0011EB50
    Push(c, c.ebx);  // 0070730A push ebx
    c.ecx = c.esp + 0x10u;  // 0070730B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070730F push ecx
    c.eax = 0xD786B4Cu;  // 00707310 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00707315 push eax
    c.edx = c.esp + 0x14u;  // 00707316 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0070731A push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0070731B mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x00707325);  // 00707320 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00707325 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00707328 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0070732C mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x00707335);  // 00707330 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00707335 mov ecx, [esp+0x14]
    c.eax = 0u;  // 00707339 xor eax, eax
    c.esi = 0u;  // 0070733B xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0070733F setnle al
    if (c.eax == c.ebx) goto loc_007073B1;  // 00707344 jz 0x007073B1
    Push(c, c.edi);  // 00707346 push edi
loc_00707347:
    if (c.esi < c.ecx) {  // 00707349 jnb 0x00707354
        c.eax = R32(c.esp + 0x10u);  // 0070734B mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 0070734F lea eax, [eax+esi*4]
        goto loc_0070736C;  // 00707352 jmp 0x0070736C
    }
    c.eax = c.esi + 0x1u;  // 00707354 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00707357 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0070735A push ecx
    Push(c, c.eax);  // 0070735B push eax
    c.ecx = c.esp + 0x18u;  // 0070735C lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00707365);  // 00707360 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00707365 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 00707369 lea eax, [edx+esi*4]
loc_0070736C:
    c.edi = R32(c.eax);  // 0070736C mov edi, [eax]
    Push(c, 0xCu);  // 0070736E push 0x0C
    CallAt(c, R32(0x922928u), 0x00707376);  // 00707370 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00707376 add esp, 0x04
    if (c.eax != c.ebx) {  // 0070737B jz 0x0070738F
        W32(c.eax, 0x7F5BA0u);  // 0070737D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7064B0u);  // 00707383 mov dword ptr [eax+0x04], 0x7064B0
        W32(c.eax + 0x8u, c.edi);  // 0070738A mov [eax+0x08], edi
        goto loc_00707391;  // 0070738D jmp 0x00707391
    }
    c.eax = 0u;  // 0070738F xor eax, eax
loc_00707391:
    Push(c, c.ebx);  // 00707391 push ebx
    Push(c, c.eax);  // 00707392 push eax
    Push(c, c.edi);  // 00707393 push edi
    Push(c, c.ebx);  // 00707394 push ebx
    Push(c, c.ebx);  // 00707395 push ebx
    Push(c, c.ebx);  // 00707396 push ebx
    CallAt(c, R32(0x92216Cu), 0x0070739D);  // 00707397 call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 0070739D mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 007073A1 add esp, 0x18
    c.esi = c.esi + 1u;  // 007073A4 inc esi
    c.eax = 0u;  // 007073A5 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 007073A9 setl al
    if (c.eax != c.ebx) goto loc_00707347;  // 007073AE jnz 0x00707347
    c.edi = Pop(c);  // 007073B0 pop edi
loc_007073B1:
    c.eax = R32(c.esp + 0xCu);  // 007073B1 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 007073B5 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 007073B8 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 007073C0 pop ebx
    if (ua != ub) {  // 007073C1 jz 0x007073CC
        Push(c, c.eax);  // 007073C3 push eax
        CallAt(c, 0x002F5E10, 0x007073C9);  // 007073C4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007073C9 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 007073CC mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 007073D0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 007073D7 add esp, 0x1C
    return Ret(c);  // 007073DA ret
}

// BroLvl_kasserine_RegisterKey709A30_MONS1 (00709A30): keys of the level's map found or inserted; calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2 (the same code as BroLvl_kasserine_RegisterKey551380, 0x00551380, of KASSRINE)
void BroLvl_kasserine_RegisterKey709A30_MONS1(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00709A30 sub esp, 0x10
    c.ecx = R32(0x921FDCu);  // 00709A33 mov ecx, [0x00921FDC]
    Push(c, c.esi);  // 00709A39 push esi
    Push(c, c.edi);  // 00709A3A push edi
    c.eax = c.esp + 0x8u;  // 00709A3B lea eax, [esp+0x08]
    c.edi = 0x13C262B5u;  // 00709A3F mov edi, 0x13C262B5
    Push(c, c.eax);  // 00709A44 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00709A45 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 00709A4B mov [esp+0x14], edi
    W32(c.esp + 0xCu, 0x13C6249Eu);  // 00709A4F mov dword ptr [esp+0x0C], 0x13C6249E
    CallAt(c, 0x004641E0, 0x00709A5C);  // 00709A57 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00709A5C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00709A60 push ecx
    c.esi = c.eax;  // 00709A61 mov esi, eax
    c.edx = c.esp + 0xCu;  // 00709A63 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00709A67 push edx
    c.ecx = c.esi;  // 00709A68 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00709A6F);  // 00709A6A call 0x0045E6D0
    c.eax = R32(c.esp + 0x8u);  // 00709A6F mov eax, [esp+0x08]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00709A76 jnz 0x00709A97
        c.eax = c.esp + 0x10u;  // 00709A78 lea eax, [esp+0x10]
        Push(c, c.eax);  // 00709A7C push eax
        c.ecx = c.esp + 0xCu;  // 00709A7D lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 00709A81 push ecx
        c.ecx = c.esi;  // 00709A82 mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 00709A84 mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, 0x0u);  // 00709A88 mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x00709A95);  // 00709A90 call 0x004608A0
        c.eax = R32(c.eax);  // 00709A95 mov eax, [eax]
    }
    c.edx = R32(0x8CBD44u);  // 00709A97 mov edx, [0x008CBD44]
    W32(c.eax + 0xCu, c.edx);  // 00709A9D mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 00709AA0 mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x10u;  // 00709AA6 lea eax, [esp+0x10]
    c.edi = 0x13C3D9C2u;  // 00709AAA mov edi, 0x13C3D9C2
    Push(c, c.eax);  // 00709AAF push eax
    c.ecx = c.ecx + 0x19Cu;  // 00709AB0 add ecx, 0x19C
    W32(c.esp + 0xCu, c.edi);  // 00709AB6 mov [esp+0x0C], edi
    W32(c.esp + 0x14u, 0x13C6249Eu);  // 00709ABA mov dword ptr [esp+0x14], 0x13C6249E
    CallAt(c, 0x004641E0, 0x00709AC7);  // 00709AC2 call 0x004641E0
    c.ecx = c.esp + 0x8u;  // 00709AC7 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00709ACB push ecx
    c.esi = c.eax;  // 00709ACC mov esi, eax
    c.edx = c.esp + 0x14u;  // 00709ACE lea edx, [esp+0x14]
    Push(c, c.edx);  // 00709AD2 push edx
    c.ecx = c.esi;  // 00709AD3 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00709ADA);  // 00709AD5 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 00709ADA mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00709AE1 jnz 0x00709B02
        c.eax = c.esp + 0x10u;  // 00709AE3 lea eax, [esp+0x10]
        Push(c, c.eax);  // 00709AE7 push eax
        c.ecx = c.esp + 0xCu;  // 00709AE8 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 00709AEC push ecx
        c.ecx = c.esi;  // 00709AED mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 00709AEF mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, 0x0u);  // 00709AF3 mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x00709B00);  // 00709AFB call 0x004608A0
        c.eax = R32(c.eax);  // 00709B00 mov eax, [eax]
    }
    c.edx = R32(0x8CBD38u);  // 00709B02 mov edx, [0x008CBD38]
    W32(c.eax + 0xCu, c.edx);  // 00709B08 mov [eax+0x0C], edx
    c.ecx = R32(0x921FDCu);  // 00709B0B mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x10u;  // 00709B11 lea eax, [esp+0x10]
    c.edi = 0xA4717EACu;  // 00709B15 mov edi, 0xA4717EAC
    Push(c, c.eax);  // 00709B1A push eax
    c.ecx = c.ecx + 0x19Cu;  // 00709B1B add ecx, 0x19C
    W32(c.esp + 0xCu, c.edi);  // 00709B21 mov [esp+0x0C], edi
    W32(c.esp + 0x14u, 0x13C6249Eu);  // 00709B25 mov dword ptr [esp+0x14], 0x13C6249E
    CallAt(c, 0x004641E0, 0x00709B32);  // 00709B2D call 0x004641E0
    c.ecx = c.esp + 0x8u;  // 00709B32 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00709B36 push ecx
    c.esi = c.eax;  // 00709B37 mov esi, eax
    c.edx = c.esp + 0x14u;  // 00709B39 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00709B3D push edx
    c.ecx = c.esi;  // 00709B3E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00709B45);  // 00709B40 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 00709B45 mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00709B4C jnz 0x00709B7C
        c.eax = c.esp + 0x10u;  // 00709B4E lea eax, [esp+0x10]
        Push(c, c.eax);  // 00709B52 push eax
        c.ecx = c.esp + 0xCu;  // 00709B53 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 00709B57 push ecx
        c.ecx = c.esi;  // 00709B58 mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 00709B5A mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, 0x0u);  // 00709B5E mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x00709B6B);  // 00709B66 call 0x004608A0
        c.eax = R32(c.eax);  // 00709B6B mov eax, [eax]
        c.edx = R32(0x8CBD98u);  // 00709B6D mov edx, [0x008CBD98]
        c.edi = Pop(c);  // 00709B73 pop edi
        W32(c.eax + 0xCu, c.edx);  // 00709B74 mov [eax+0x0C], edx
        c.esi = Pop(c);  // 00709B77 pop esi
        c.esp = c.esp + 0x10u;  // 00709B78 add esp, 0x10
        return Ret(c);  // 00709B7B ret
    }
    c.ecx = R32(0x8CBD98u);  // 00709B7C mov ecx, [0x008CBD98]
    c.edi = Pop(c);  // 00709B82 pop edi
    W32(c.eax + 0xCu, c.ecx);  // 00709B83 mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 00709B86 pop esi
    c.esp = c.esp + 0x10u;  // 00709B87 add esp, 0x10
    return Ret(c);  // 00709B8A ret
}

// BroLvl_mons1_RegisterKey709B90 (00709B90): one key of the level's map (HashMap_Index_PROLOGUE_4641E0) found or inserted (HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2) (the same code as BroLvl_oran_RegisterKey496290, 0x00496290, of ORAN)
void BroLvl_mons1_RegisterKey709B90(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00709B90 sub esp, 0x10
    c.ecx = R32(0x921FDCu);  // 00709B93 mov ecx, [0x00921FDC]
    Push(c, c.esi);  // 00709B99 push esi
    c.eax = c.esp + 0x4u;  // 00709B9A lea eax, [esp+0x04]
    Push(c, c.eax);  // 00709B9E push eax
    c.ecx = c.ecx + 0x19Cu;  // 00709B9F add ecx, 0x19C
    W32(c.esp + 0x10u, 0x5E5A79B1u);  // 00709BA5 mov dword ptr [esp+0x10], 0x5E5A79B1
    W32(c.esp + 0x8u, 0xC51654C0u);  // 00709BAD mov dword ptr [esp+0x08], 0xC51654C0
    CallAt(c, 0x004641E0, 0x00709BBA);  // 00709BB5 call 0x004641E0
    c.ecx = c.esp + 0xCu;  // 00709BBA lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00709BBE push ecx
    c.esi = c.eax;  // 00709BBF mov esi, eax
    c.edx = c.esp + 0x8u;  // 00709BC1 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00709BC5 push edx
    c.ecx = c.esi;  // 00709BC6 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00709BCD);  // 00709BC8 call 0x0045E6D0
    c.eax = R32(c.esp + 0x4u);  // 00709BCD mov eax, [esp+0x04]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00709BD4 jnz 0x00709C07
        c.eax = c.esp + 0xCu;  // 00709BD6 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 00709BDA push eax
        c.ecx = c.esp + 0x8u;  // 00709BDB lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00709BDF push ecx
        c.ecx = c.esi;  // 00709BE0 mov ecx, esi
        W32(c.esp + 0x14u, 0x5E5A79B1u);  // 00709BE2 mov dword ptr [esp+0x14], 0x5E5A79B1
        W32(c.esp + 0x18u, 0x0u);  // 00709BEA mov dword ptr [esp+0x18], 0x00
        CallAt(c, 0x004608A0, 0x00709BF7);  // 00709BF2 call 0x004608A0
        c.eax = R32(c.eax);  // 00709BF7 mov eax, [eax]
        c.edx = R32(0x8CBDA4u);  // 00709BF9 mov edx, [0x008CBDA4]
        W32(c.eax + 0xCu, c.edx);  // 00709BFF mov [eax+0x0C], edx
        c.esi = Pop(c);  // 00709C02 pop esi
        c.esp = c.esp + 0x10u;  // 00709C03 add esp, 0x10
        return Ret(c);  // 00709C06 ret
    }
    c.ecx = R32(0x8CBDA4u);  // 00709C07 mov ecx, [0x008CBDA4]
    W32(c.eax + 0xCu, c.ecx);  // 00709C0D mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 00709C10 pop esi
    c.esp = c.esp + 0x10u;  // 00709C11 add esp, 0x10
    return Ret(c);  // 00709C14 ret
}

// BroLvl_mons1_RegisterQuad50Anims (0070D310): calls StringMap_Index_PROLOGUE_461120 ("piano_lupo_quad50"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2 (the same code as BroLvl_pianlupo_RegisterQuad50Anims, 0x006530D0, of PIANLUPO) (the same code as BroLvl_pianlupo_RegisterQuad50Anims, 0x0070D310, of PIANLUPO) (the same code as BroLvl_pianlupo_RegisterQuad50Anims, 0x00653180, of PIANLUPO)
void BroLvl_mons1_RegisterQuad50Anims(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 0070D310 sub esp, 0x10
    c.ecx = R32(0x921FDCu);  // 0070D313 mov ecx, [0x00921FDC]
    Push(c, c.esi);  // 0070D319 push esi
    Push(c, 0x81A2B8u);  // 0070D31A push 0x81A2B8
    c.eax = c.esp + 0x8u;  // 0070D31F lea eax, [esp+0x08]
    c.esi = 0x3B4D72A5u;  // 0070D323 mov esi, 0x3B4D72A5
    Push(c, c.eax);  // 0070D328 push eax
    c.ecx = c.ecx + 0x238u;  // 0070D329 add ecx, 0x238
    W32(c.esp + 0xCu, c.esi);  // 0070D32F mov [esp+0x0C], esi
    CallAt(c, 0x00461120, 0x0070D338);  // 0070D333 call 0x00461120
    c.ecx = c.eax;  // 0070D338 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0070D33F);  // 0070D33A call 0x0011DD20
    c.ecx = c.esp + 0x4u;  // 0070D33F lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0070D343 push ecx
    c.ecx = R32(0x921FDCu);  // 0070D344 mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x19Cu;  // 0070D34A add ecx, 0x19C
    W32(c.esp + 0x10u, 0xFB19B1D4u);  // 0070D350 mov dword ptr [esp+0x10], 0xFB19B1D4
    W32(c.esp + 0x8u, c.esi);  // 0070D358 mov [esp+0x08], esi
    CallAt(c, 0x004641E0, 0x0070D361);  // 0070D35C call 0x004641E0
    c.esi = c.eax;  // 0070D361 mov esi, eax
    c.edx = c.esp + 0xCu;  // 0070D363 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0070D367 push edx
    c.eax = c.esp + 0x8u;  // 0070D368 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0070D36C push eax
    c.ecx = c.esi;  // 0070D36D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070D374);  // 0070D36F call 0x0045E6D0
    c.eax = R32(c.esp + 0x4u);  // 0070D374 mov eax, [esp+0x04]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070D37B jnz 0x0070D3AE
        c.ecx = c.esp + 0xCu;  // 0070D37D lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0070D381 push ecx
        c.edx = c.esp + 0x8u;  // 0070D382 lea edx, [esp+0x08]
        Push(c, c.edx);  // 0070D386 push edx
        c.ecx = c.esi;  // 0070D387 mov ecx, esi
        W32(c.esp + 0x14u, 0xFB19B1D4u);  // 0070D389 mov dword ptr [esp+0x14], 0xFB19B1D4
        W32(c.esp + 0x18u, 0x0u);  // 0070D391 mov dword ptr [esp+0x18], 0x00
        CallAt(c, 0x004608A0, 0x0070D39E);  // 0070D399 call 0x004608A0
        c.eax = R32(c.eax);  // 0070D39E mov eax, [eax]
        c.ecx = R32(0x8CBFCCu);  // 0070D3A0 mov ecx, [0x008CBFCC]
        W32(c.eax + 0xCu, c.ecx);  // 0070D3A6 mov [eax+0x0C], ecx
        c.esi = Pop(c);  // 0070D3A9 pop esi
        c.esp = c.esp + 0x10u;  // 0070D3AA add esp, 0x10
        return Ret(c);  // 0070D3AD ret
    }
    c.edx = R32(0x8CBFCCu);  // 0070D3AE mov edx, [0x008CBFCC]
    W32(c.eax + 0xCu, c.edx);  // 0070D3B4 mov [eax+0x0C], edx
    c.esi = Pop(c);  // 0070D3B7 pop esi
    c.esp = c.esp + 0x10u;  // 0070D3B8 add esp, 0x10
    return Ret(c);  // 0070D3BB ret
}

// BroLvl_mons1_RegisterQuad50Anims_70D3C0 (0070D3C0): calls StringMap_Index_PROLOGUE_461120 ("piano_lupo_quad50"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2 (the same code as BroLvl_pianlupo_RegisterQuad50Anims, 0x006530D0, of PIANLUPO) (the same code as BroLvl_pianlupo_RegisterQuad50Anims, 0x0070D3C0, of PIANLUPO) (the same code as BroLvl_pianlupo_RegisterQuad50Anims, 0x00653180, of PIANLUPO)
void BroLvl_mons1_RegisterQuad50Anims_70D3C0(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 0070D3C0 sub esp, 0x10
    c.ecx = R32(0x921FDCu);  // 0070D3C3 mov ecx, [0x00921FDC]
    Push(c, c.esi);  // 0070D3C9 push esi
    Push(c, 0x81A2B8u);  // 0070D3CA push 0x81A2B8
    c.eax = c.esp + 0x8u;  // 0070D3CF lea eax, [esp+0x08]
    c.esi = 0x6BA33D77u;  // 0070D3D3 mov esi, 0x6BA33D77
    Push(c, c.eax);  // 0070D3D8 push eax
    c.ecx = c.ecx + 0x238u;  // 0070D3D9 add ecx, 0x238
    W32(c.esp + 0xCu, c.esi);  // 0070D3DF mov [esp+0x0C], esi
    CallAt(c, 0x00461120, 0x0070D3E8);  // 0070D3E3 call 0x00461120
    c.ecx = c.eax;  // 0070D3E8 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0070D3EF);  // 0070D3EA call 0x0011DD20
    c.ecx = c.esp + 0x4u;  // 0070D3EF lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0070D3F3 push ecx
    c.ecx = R32(0x921FDCu);  // 0070D3F4 mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x19Cu;  // 0070D3FA add ecx, 0x19C
    W32(c.esp + 0x10u, 0xD2FB844Eu);  // 0070D400 mov dword ptr [esp+0x10], 0xD2FB844E
    W32(c.esp + 0x8u, c.esi);  // 0070D408 mov [esp+0x08], esi
    CallAt(c, 0x004641E0, 0x0070D411);  // 0070D40C call 0x004641E0
    c.esi = c.eax;  // 0070D411 mov esi, eax
    c.edx = c.esp + 0xCu;  // 0070D413 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0070D417 push edx
    c.eax = c.esp + 0x8u;  // 0070D418 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0070D41C push eax
    c.ecx = c.esi;  // 0070D41D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070D424);  // 0070D41F call 0x0045E6D0
    c.eax = R32(c.esp + 0x4u);  // 0070D424 mov eax, [esp+0x04]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070D42B jnz 0x0070D45E
        c.ecx = c.esp + 0xCu;  // 0070D42D lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0070D431 push ecx
        c.edx = c.esp + 0x8u;  // 0070D432 lea edx, [esp+0x08]
        Push(c, c.edx);  // 0070D436 push edx
        c.ecx = c.esi;  // 0070D437 mov ecx, esi
        W32(c.esp + 0x14u, 0xD2FB844Eu);  // 0070D439 mov dword ptr [esp+0x14], 0xD2FB844E
        W32(c.esp + 0x18u, 0x0u);  // 0070D441 mov dword ptr [esp+0x18], 0x00
        CallAt(c, 0x004608A0, 0x0070D44E);  // 0070D449 call 0x004608A0
        c.eax = R32(c.eax);  // 0070D44E mov eax, [eax]
        c.ecx = R32(0x8CBFD8u);  // 0070D450 mov ecx, [0x008CBFD8]
        W32(c.eax + 0xCu, c.ecx);  // 0070D456 mov [eax+0x0C], ecx
        c.esi = Pop(c);  // 0070D459 pop esi
        c.esp = c.esp + 0x10u;  // 0070D45A add esp, 0x10
        return Ret(c);  // 0070D45D ret
    }
    c.edx = R32(0x8CBFD8u);  // 0070D45E mov edx, [0x008CBFD8]
    W32(c.eax + 0xCu, c.edx);  // 0070D464 mov [eax+0x0C], edx
    c.esi = Pop(c);  // 0070D467 pop esi
    c.esp = c.esp + 0x10u;  // 0070D468 add esp, 0x10
    return Ret(c);  // 0070D46B ret
}

// BroLvl_mons1_RegisterWillyjeepAnims (0070D470): calls StringMap_Index_PROLOGUE_461120 ("piano_lupo_willyjeep"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2 (the same code as BroLvl_pianlupo_RegisterWillyjeepAnims, 0x00652180, of PIANLUPO) (the same code as BroLvl_pianlupo_RegisterWillyjeepAnims, 0x0070D470, of PIANLUPO) (the same code as BroLvl_pianlupo_RegisterWillyjeepAnims, 0x00652900, of PIANLUPO)
void BroLvl_mons1_RegisterWillyjeepAnims(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 0070D470 sub esp, 0x10
    c.ecx = R32(0x921FDCu);  // 0070D473 mov ecx, [0x00921FDC]
    Push(c, c.ebx);  // 0070D479 push ebx
    Push(c, c.ebp);  // 0070D47A push ebp
    Push(c, c.esi);  // 0070D47B push esi
    Push(c, c.edi);  // 0070D47C push edi
    Push(c, 0x81A294u);  // 0070D47D push 0x81A294
    c.eax = c.esp + 0x14u;  // 0070D482 lea eax, [esp+0x14]
    c.edi = 0x2507DC9Du;  // 0070D486 mov edi, 0x2507DC9D
    Push(c, c.eax);  // 0070D48B push eax
    c.ecx = c.ecx + 0x238u;  // 0070D48C add ecx, 0x238
    W32(c.esp + 0x18u, c.edi);  // 0070D492 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x0070D49B);  // 0070D496 call 0x00461120
    c.ecx = c.eax;  // 0070D49B mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0070D4A2);  // 0070D49D call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 0070D4A2 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0070D4A6 push ecx
    c.ecx = R32(0x921FDCu);  // 0070D4A7 mov ecx, [0x00921FDC]
    c.ebx = 0x9A0CC000u;  // 0070D4AD mov ebx, 0x9A0CC000
    c.ecx = c.ecx + 0x19Cu;  // 0070D4B2 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 0070D4B8 mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 0070D4BC mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x0070D4C5);  // 0070D4C0 call 0x004641E0
    c.esi = c.eax;  // 0070D4C5 mov esi, eax
    c.edx = c.esp + 0x18u;  // 0070D4C7 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0070D4CB push edx
    c.eax = c.esp + 0x14u;  // 0070D4CC lea eax, [esp+0x14]
    Push(c, c.eax);  // 0070D4D0 push eax
    c.ecx = c.esi;  // 0070D4D1 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070D4D8);  // 0070D4D3 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 0070D4D8 mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 0070D4DC mov ecx, [esi+0x08]
    c.ebp = 0u;  // 0070D4DF xor ebp, ebp
    if (c.eax == c.ecx) {  // 0070D4E3 jnz 0x0070D500
        c.ecx = c.esp + 0x18u;  // 0070D4E5 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0070D4E9 push ecx
        c.edx = c.esp + 0x14u;  // 0070D4EA lea edx, [esp+0x14]
        Push(c, c.edx);  // 0070D4EE push edx
        c.ecx = c.esi;  // 0070D4EF mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070D4F1 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070D4F5 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070D4FE);  // 0070D4F9 call 0x004608A0
        c.eax = R32(c.eax);  // 0070D4FE mov eax, [eax]
    }
    c.ecx = R32(0x8CB93Cu);  // 0070D500 mov ecx, [0x008CB93C]
    W32(c.eax + 0xCu, c.ecx);  // 0070D506 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070D509 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070D50F lea edx, [esp+0x18]
    c.ebx = 0x6B7414A2u;  // 0070D513 mov ebx, 0x6B7414A2
    Push(c, c.edx);  // 0070D518 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070D519 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070D51F mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070D523 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070D52C);  // 0070D527 call 0x004641E0
    c.esi = c.eax;  // 0070D52C mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070D52E lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070D532 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070D533 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070D537 push ecx
    c.ecx = c.esi;  // 0070D538 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070D53F);  // 0070D53A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070D53F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070D546 jnz 0x0070D563
        c.edx = c.esp + 0x18u;  // 0070D548 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070D54C push edx
        c.eax = c.esp + 0x14u;  // 0070D54D lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070D551 push eax
        c.ecx = c.esi;  // 0070D552 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070D554 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070D558 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070D561);  // 0070D55C call 0x004608A0
        c.eax = R32(c.eax);  // 0070D561 mov eax, [eax]
    }
    c.ecx = R32(0x8CB954u);  // 0070D563 mov ecx, [0x008CB954]
    W32(c.eax + 0xCu, c.ecx);  // 0070D569 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070D56C mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070D572 lea edx, [esp+0x18]
    c.ebx = 0x41980071u;  // 0070D576 mov ebx, 0x41980071
    Push(c, c.edx);  // 0070D57B push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070D57C add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070D582 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070D586 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070D58F);  // 0070D58A call 0x004641E0
    c.esi = c.eax;  // 0070D58F mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070D591 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070D595 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070D596 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070D59A push ecx
    c.ecx = c.esi;  // 0070D59B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070D5A2);  // 0070D59D call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070D5A2 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070D5A9 jnz 0x0070D5C6
        c.edx = c.esp + 0x18u;  // 0070D5AB lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070D5AF push edx
        c.eax = c.esp + 0x14u;  // 0070D5B0 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070D5B4 push eax
        c.ecx = c.esi;  // 0070D5B5 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070D5B7 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070D5BB mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070D5C4);  // 0070D5BF call 0x004608A0
        c.eax = R32(c.eax);  // 0070D5C4 mov eax, [eax]
    }
    c.ecx = R32(0x8CB948u);  // 0070D5C6 mov ecx, [0x008CB948]
    W32(c.eax + 0xCu, c.ecx);  // 0070D5CC mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070D5CF mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070D5D5 lea edx, [esp+0x18]
    c.ebx = 0x6E82942Fu;  // 0070D5D9 mov ebx, 0x6E82942F
    Push(c, c.edx);  // 0070D5DE push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070D5DF add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0070D5E5 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0070D5E9 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0070D5F2);  // 0070D5ED call 0x004641E0
    c.esi = c.eax;  // 0070D5F2 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0070D5F4 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070D5F8 push eax
    c.ecx = c.esp + 0x1Cu;  // 0070D5F9 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070D5FD push ecx
    c.ecx = c.esi;  // 0070D5FE mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070D605);  // 0070D600 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0070D605 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070D60C jnz 0x0070D63A
        c.edx = c.esp + 0x18u;  // 0070D60E lea edx, [esp+0x18]
        Push(c, c.edx);  // 0070D612 push edx
        c.eax = c.esp + 0x14u;  // 0070D613 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0070D617 push eax
        c.ecx = c.esi;  // 0070D618 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0070D61A mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0070D61E mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0070D627);  // 0070D622 call 0x004608A0
        c.eax = R32(c.eax);  // 0070D627 mov eax, [eax]
        c.ecx = R32(0x8CB960u);  // 0070D629 mov ecx, [0x008CB960]
        c.edi = Pop(c);  // 0070D62F pop edi
        c.esi = Pop(c);  // 0070D630 pop esi
        c.ebp = Pop(c);  // 0070D631 pop ebp
        W32(c.eax + 0xCu, c.ecx);  // 0070D632 mov [eax+0x0C], ecx
        c.ebx = Pop(c);  // 0070D635 pop ebx
        c.esp = c.esp + 0x10u;  // 0070D636 add esp, 0x10
        return Ret(c);  // 0070D639 ret
    }
    c.edx = R32(0x8CB960u);  // 0070D63A mov edx, [0x008CB960]
    c.edi = Pop(c);  // 0070D640 pop edi
    c.esi = Pop(c);  // 0070D641 pop esi
    c.ebp = Pop(c);  // 0070D642 pop ebp
    W32(c.eax + 0xCu, c.edx);  // 0070D643 mov [eax+0x0C], edx
    c.ebx = Pop(c);  // 0070D646 pop ebx
    c.esp = c.esp + 0x10u;  // 0070D647 add esp, 0x10
    return Ret(c);  // 0070D64A ret
}

// BroLvl_mons1_RegisterHalftrackGunnerAnims (0070D650): the oran_halftrack_gunner anim set stored and its keys registered; the texts oran_halftrack_gunner; calls StringMap_Index_PROLOGUE_461120, ScriptString_SetText, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2 (the same code as BroLvl_tunisia_RegisterHalftrackGunnerAnims, 0x004E4DD0, of TUNISIA)
void BroLvl_mons1_RegisterHalftrackGunnerAnims(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 0070D650 sub esp, 0x10
    c.ecx = R32(0x921FDCu);  // 0070D653 mov ecx, [0x00921FDC]
    Push(c, c.ebx);  // 0070D659 push ebx
    Push(c, c.esi);  // 0070D65A push esi
    Push(c, c.edi);  // 0070D65B push edi
    Push(c, 0x81A2A8u);  // 0070D65C push 0x81A2A8
    c.eax = c.esp + 0x10u;  // 0070D661 lea eax, [esp+0x10]
    c.edi = 0x94F79A28u;  // 0070D665 mov edi, 0x94F79A28
    Push(c, c.eax);  // 0070D66A push eax
    c.ecx = c.ecx + 0x238u;  // 0070D66B add ecx, 0x238
    W32(c.esp + 0x14u, c.edi);  // 0070D671 mov [esp+0x14], edi
    CallAt(c, 0x00461120, 0x0070D67A);  // 0070D675 call 0x00461120
    c.ecx = c.eax;  // 0070D67A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0070D681);  // 0070D67C call 0x0011DD20
    c.ecx = c.esp + 0xCu;  // 0070D681 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0070D685 push ecx
    c.ecx = R32(0x921FDCu);  // 0070D686 mov ecx, [0x00921FDC]
    c.ebx = 0x995DD736u;  // 0070D68C mov ebx, 0x995DD736
    c.ecx = c.ecx + 0x19Cu;  // 0070D691 add ecx, 0x19C
    W32(c.esp + 0x18u, c.ebx);  // 0070D697 mov [esp+0x18], ebx
    W32(c.esp + 0x10u, c.edi);  // 0070D69B mov [esp+0x10], edi
    CallAt(c, 0x004641E0, 0x0070D6A4);  // 0070D69F call 0x004641E0
    c.esi = c.eax;  // 0070D6A4 mov esi, eax
    c.edx = c.esp + 0x14u;  // 0070D6A6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0070D6AA push edx
    c.eax = c.esp + 0x10u;  // 0070D6AB lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070D6AF push eax
    c.ecx = c.esi;  // 0070D6B0 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070D6B7);  // 0070D6B2 call 0x0045E6D0
    c.eax = R32(c.esp + 0xCu);  // 0070D6B7 mov eax, [esp+0x0C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070D6BE jnz 0x0070D6DF
        c.ecx = c.esp + 0x14u;  // 0070D6C0 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070D6C4 push ecx
        c.edx = c.esp + 0x10u;  // 0070D6C5 lea edx, [esp+0x10]
        Push(c, c.edx);  // 0070D6C9 push edx
        c.ecx = c.esi;  // 0070D6CA mov ecx, esi
        W32(c.esp + 0x1Cu, c.ebx);  // 0070D6CC mov [esp+0x1C], ebx
        W32(c.esp + 0x20u, 0x0u);  // 0070D6D0 mov dword ptr [esp+0x20], 0x00
        CallAt(c, 0x004608A0, 0x0070D6DD);  // 0070D6D8 call 0x004608A0
        c.eax = R32(c.eax);  // 0070D6DD mov eax, [eax]
    }
    c.ecx = R32(0x8CBFB4u);  // 0070D6DF mov ecx, [0x008CBFB4]
    W32(c.eax + 0xCu, c.ecx);  // 0070D6E5 mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070D6E8 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x14u;  // 0070D6EE lea edx, [esp+0x14]
    c.ebx = 0x995DD735u;  // 0070D6F2 mov ebx, 0x995DD735
    Push(c, c.edx);  // 0070D6F7 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070D6F8 add ecx, 0x19C
    W32(c.esp + 0x10u, c.ebx);  // 0070D6FE mov [esp+0x10], ebx
    W32(c.esp + 0x18u, c.edi);  // 0070D702 mov [esp+0x18], edi
    CallAt(c, 0x004641E0, 0x0070D70B);  // 0070D706 call 0x004641E0
    c.esi = c.eax;  // 0070D70B mov esi, eax
    c.eax = c.esp + 0xCu;  // 0070D70D lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0070D711 push eax
    c.ecx = c.esp + 0x18u;  // 0070D712 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0070D716 push ecx
    c.ecx = c.esi;  // 0070D717 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070D71E);  // 0070D719 call 0x0045E6D0
    c.eax = R32(c.esp + 0x14u);  // 0070D71E mov eax, [esp+0x14]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070D725 jnz 0x0070D746
        c.edx = c.esp + 0x14u;  // 0070D727 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0070D72B push edx
        c.eax = c.esp + 0x10u;  // 0070D72C lea eax, [esp+0x10]
        Push(c, c.eax);  // 0070D730 push eax
        c.ecx = c.esi;  // 0070D731 mov ecx, esi
        W32(c.esp + 0x1Cu, c.ebx);  // 0070D733 mov [esp+0x1C], ebx
        W32(c.esp + 0x20u, 0x0u);  // 0070D737 mov dword ptr [esp+0x20], 0x00
        CallAt(c, 0x004608A0, 0x0070D744);  // 0070D73F call 0x004608A0
        c.eax = R32(c.eax);  // 0070D744 mov eax, [eax]
    }
    c.ecx = R32(0x8CBFC0u);  // 0070D746 mov ecx, [0x008CBFC0]
    W32(c.eax + 0xCu, c.ecx);  // 0070D74C mov [eax+0x0C], ecx
    c.ecx = R32(0x921FDCu);  // 0070D74F mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x14u;  // 0070D755 lea edx, [esp+0x14]
    c.ebx = 0x46F56557u;  // 0070D759 mov ebx, 0x46F56557
    Push(c, c.edx);  // 0070D75E push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070D75F add ecx, 0x19C
    W32(c.esp + 0x10u, c.ebx);  // 0070D765 mov [esp+0x10], ebx
    W32(c.esp + 0x18u, c.edi);  // 0070D769 mov [esp+0x18], edi
    CallAt(c, 0x004641E0, 0x0070D772);  // 0070D76D call 0x004641E0
    c.esi = c.eax;  // 0070D772 mov esi, eax
    c.eax = c.esp + 0xCu;  // 0070D774 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0070D778 push eax
    c.ecx = c.esp + 0x18u;  // 0070D779 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0070D77D push ecx
    c.ecx = c.esi;  // 0070D77E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070D785);  // 0070D780 call 0x0045E6D0
    c.eax = R32(c.esp + 0x14u);  // 0070D785 mov eax, [esp+0x14]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070D78C jnz 0x0070D7BD
        c.edx = c.esp + 0x14u;  // 0070D78E lea edx, [esp+0x14]
        Push(c, c.edx);  // 0070D792 push edx
        c.eax = c.esp + 0x10u;  // 0070D793 lea eax, [esp+0x10]
        Push(c, c.eax);  // 0070D797 push eax
        c.ecx = c.esi;  // 0070D798 mov ecx, esi
        W32(c.esp + 0x1Cu, c.ebx);  // 0070D79A mov [esp+0x1C], ebx
        W32(c.esp + 0x20u, 0x0u);  // 0070D79E mov dword ptr [esp+0x20], 0x00
        CallAt(c, 0x004608A0, 0x0070D7AB);  // 0070D7A6 call 0x004608A0
        c.eax = R32(c.eax);  // 0070D7AB mov eax, [eax]
        c.ecx = R32(0x8CBFA8u);  // 0070D7AD mov ecx, [0x008CBFA8]
        c.edi = Pop(c);  // 0070D7B3 pop edi
        c.esi = Pop(c);  // 0070D7B4 pop esi
        W32(c.eax + 0xCu, c.ecx);  // 0070D7B5 mov [eax+0x0C], ecx
        c.ebx = Pop(c);  // 0070D7B8 pop ebx
        c.esp = c.esp + 0x10u;  // 0070D7B9 add esp, 0x10
        return Ret(c);  // 0070D7BC ret
    }
    c.edx = R32(0x8CBFA8u);  // 0070D7BD mov edx, [0x008CBFA8]
    c.edi = Pop(c);  // 0070D7C3 pop edi
    c.esi = Pop(c);  // 0070D7C4 pop esi
    W32(c.eax + 0xCu, c.edx);  // 0070D7C5 mov [eax+0x0C], edx
    c.ebx = Pop(c);  // 0070D7C8 pop ebx
    c.esp = c.esp + 0x10u;  // 0070D7C9 add esp, 0x10
    return Ret(c);  // 0070D7CC ret
}

// BroLvl_mons1_RegisterDroneIntroAnims (006FAB20): calls StringMap_Index_PROLOGUE_461120 ("mons1_drone_intro") (the same code as BroLvl_mons1_RegisterDroneIntroAnims, 0x006FAAF0, of MONS1) (the same code as BroLvl_mons1_RegisterDroneIntroAnims, 0x006FAB20, of MONS1) (the same code as BroLvl_mons1_RegisterDroneIntroAnims, 0x006FAB20, of MONS1)
void BroLvl_mons1_RegisterDroneIntroAnims(X86Context& c) {
    Push(c, c.ecx);  // 006FAB20 push ecx
    c.ecx = R32(0x921FDCu);  // 006FAB21 mov ecx, [0x00921FDC]
    Push(c, 0x81BBACu);  // 006FAB27 push 0x81BBAC
    c.eax = c.esp + 0x4u;  // 006FAB2C lea eax, [esp+0x04]
    Push(c, c.eax);  // 006FAB30 push eax
    c.ecx = c.ecx + 0x238u;  // 006FAB31 add ecx, 0x238
    W32(c.esp + 0x8u, 0x2827C24Au);  // 006FAB37 mov dword ptr [esp+0x08], 0x2827C24A
    CallAt(c, 0x00461120, 0x006FAB44);  // 006FAB3F call 0x00461120
    c.ecx = c.eax;  // 006FAB44 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006FAB4B);  // 006FAB46 call 0x0011DD20
    c.ecx = Pop(c);  // 006FAB4B pop ecx
    return Ret(c);  // 006FAB4C ret
}

// BroLvl_mons1_ReleaseStringArgs2 (006D2D70): (two script strings by value among its arguments) does nothing but release them (0x11D640), in an SEH frame (the same code as BroLvl_omaheach_ReleaseStringArgs2, 0x00692500, of OMAHEACH) (the same code as BroLvl_mons1_ReleaseStringArgs2, 0x006D2D70, of MONS1) (the same code as BroLvl_mons1_ReleaseStringArgs2, 0x006D2D70, of MONS1)
void BroLvl_mons1_ReleaseStringArgs2(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006D2D70 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006D2D76 push 0xFFFFFFFF
    Push(c, 0x35F778u);  // 006D2D78 push 0x35F778
    Push(c, c.eax);  // 006D2D7D push eax
    W32(c.fs_base, c.esp);  // 006D2D7E mov fs:[0x00000000], esp
    c.ecx = c.esp + 0x38u;  // 006D2D85 lea ecx, [esp+0x38]
    W32(c.esp + 0x8u, 0x0u);  // 006D2D89 mov dword ptr [esp+0x08], 0x00
    CallAt(c, 0x0011D640, 0x006D2D96);  // 006D2D91 call 0x0011D640
    c.ecx = c.esp + 0x3Cu;  // 006D2D96 lea ecx, [esp+0x3C]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 006D2D9A mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D2DA7);  // 006D2DA2 call 0x0011D640
    c.ecx = R32(c.esp);  // 006D2DA7 mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 006D2DAA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 006D2DB1 add esp, 0x0C
    return Ret(c);  // 006D2DB4 ret
}

// BroLvl_mons1_RotateChurchDoor (006D4F00): calls the script interface's GScr_GetEntArray ("church_door"), the script interface's Ent_RotateYaw; in an SEH frame, its script strings released (the same code as BroLvl_troina_RotateChurchDoor, 0x00668780, of TROINA) (the same code as BroLvl_mons1_RotateChurchDoor, 0x006D4F00, of MONS1) (the same code as BroLvl_mons1_RotateChurchDoor, 0x006D4F00, of MONS1)
void BroLvl_mons1_RotateChurchDoor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D4F00 push 0xFFFFFFFF
    Push(c, 0x35FA0Fu);  // 006D4F02 push 0x35FA0F
    c.eax = R32(c.fs_base);  // 006D4F07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D4F0D push eax
    W32(c.fs_base, c.esp);  // 006D4F0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D4F15 push ecx
    Push(c, c.esi);  // 006D4F16 push esi
    Push(c, 0x819D40u);  // 006D4F17 push 0x819D40
    c.ecx = c.esp + 0x8u;  // 006D4F1C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006D4F25);  // 006D4F20 call 0x0011EB50
    Push(c, 0x0u);  // 006D4F25 push 0x00
    Push(c, 0x0u);  // 006D4F27 push 0x00
    Push(c, 0x0u);  // 006D4F29 push 0x00
    c.eax = c.esp + 0x10u;  // 006D4F2B lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 006D4F2F push 0xD786B4C
    Push(c, c.eax);  // 006D4F34 push eax
    W32(c.esp + 0x24u, 0x0u);  // 006D4F35 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x006D4F43);  // 006D4F3D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006D4F43 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 006D4F46 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 006D4F4A mov esi, eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006D4F4C mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D4F59);  // 006D4F54 call 0x0011D640
    Push(c, 0x0u);  // 006D4F59 push 0x00
    Push(c, 0x0u);  // 006D4F5B push 0x00
    Push(c, 0x3E800000u);  // 006D4F5D push 0x3E800000
    Push(c, 0xC2B40000u);  // 006D4F62 push 0xC2B40000
    Push(c, c.esi);  // 006D4F67 push esi
    CallAt(c, R32(0x9227B0u), 0x006D4F6E);  // 006D4F68 call [0x009227B0]
    c.ecx = R32(c.esp + 0x1Cu);  // 006D4F6E mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x14u;  // 006D4F72 add esp, 0x14
    c.esi = Pop(c);  // 006D4F75 pop esi
    W32(c.fs_base, c.ecx);  // 006D4F76 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006D4F7D add esp, 0x10
    return Ret(c);  // 006D4F80 ret
}

// BroLvl_mons1_SetGoalNodeByTargetname (006D6580): calls the script interface's GScr_GetNode ("targetname"), the script interface's GScr_SetGoalNode; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_SetGoalNodeByTargetname, 0x006088A0, of PIANLUPO) (the same code as BroLvl_omaheach_SetGoalNodeByTargetname, 0x006D6580, of OMAHEACH) (the same code as BroLvl_omaheach_SetGoalNodeByTargetname, 0x00692D20, of OMAHEACH)
void BroLvl_mons1_SetGoalNodeByTargetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006D6580 push 0xFFFFFFFF
    Push(c, 0x35FBC5u);  // 006D6582 push 0x35FBC5
    c.eax = R32(c.fs_base);  // 006D6587 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D658D push eax
    W32(c.fs_base, c.esp);  // 006D658E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006D6595 sub esp, 0x08
    Push(c, 0x82DDA8u);  // 006D6598 push 0x82DDA8
    c.ecx = c.esp + 0x4u;  // 006D659D lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0x0u);  // 006D65A1 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011EB50, 0x006D65AE);  // 006D65A9 call 0x0011EB50
    Push(c, 0x0u);  // 006D65AE push 0x00
    Push(c, 0x0u);  // 006D65B0 push 0x00
    c.eax = c.esp + 0x8u;  // 006D65B2 lea eax, [esp+0x08]
    Push(c, c.eax);  // 006D65B6 push eax
    c.ecx = c.esp + 0x24u;  // 006D65B7 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006D65BB push ecx
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 006D65BC mov byte ptr [esp+0x20], 0x01
    CallAt(c, R32(0x9221CCu), 0x006D65C7);  // 006D65C1 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006D65C7 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.eax);  // 006D65CD mov [esp+0x04], eax
    if (ua == ub) {  // 006D65D1 jnz 0x006D65DB
        W32(c.esp + 0x4u, 0x0u);  // 006D65D3 mov dword ptr [esp+0x04], 0x00
    }
    c.ecx = c.esp;  // 006D65DB lea ecx, [esp]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 006D65DE mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x006D65E8);  // 006D65E3 call 0x0011D640
    c.eax = R32(0x921FFCu);  // 006D65E8 mov eax, [0x00921FFC]
    c.edx = c.esp + 0x4u;  // 006D65ED lea edx, [esp+0x04]
    Push(c, c.edx);  // 006D65F1 push edx
    Push(c, c.eax);  // 006D65F2 push eax
    CallAt(c, R32(0x922618u), 0x006D65F9);  // 006D65F3 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 006D65F9 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 006D65FC lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006D6600 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D660D);  // 006D6608 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 006D660D mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 006D6611 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 006D6618 add esp, 0x14
    return Ret(c);  // 006D661B ret
}

// BroLvl_mons1_MoveFriendlyChainTrigger (006D6620): calls BroScr_MoveFriendlyChainTrigger; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_MoveFriendlyChainTrigger, 0x00608940, of PIANLUPO) (the same code as BroLvl_pianlupo_MoveFriendlyChainTrigger, 0x006D6620, of PIANLUPO) (the same code as BroLvl_pianlupo_MoveFriendlyChainTrigger, 0x006089A0, of PIANLUPO)
void BroLvl_mons1_MoveFriendlyChainTrigger(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D6620 push 0xFFFFFFFF
    Push(c, 0x35FBD7u);  // 006D6622 push 0x35FBD7
    c.eax = R32(c.fs_base);  // 006D6627 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D662D push eax
    W32(c.fs_base, c.esp);  // 006D662E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D6635 push ecx
    Push(c, c.ecx);  // 006D6636 push ecx
    c.eax = c.esp + 0x18u;  // 006D6637 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 006D663B mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 006D663D mov [esp+0x04], esp
    Push(c, c.eax);  // 006D6641 push eax
    W32(c.esp + 0x14u, 0x0u);  // 006D6642 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x006D664F);  // 006D664A call 0x0011D5E0
    CallAt(c, 0x001A7B70, 0x006D6654);  // 006D664F call 0x001A7B70
    c.esp = c.esp + 0x4u;  // 006D6654 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 006D6657 lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006D665B mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D6668);  // 006D6663 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 006D6668 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006D666C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006D6673 add esp, 0x10
    return Ret(c);  // 006D6676 ret
}

// BroLvl_mons1_MoveFriendlyChainTrigger_6D6680 (006D6680): calls BroScr_MoveFriendlyChainTrigger; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_MoveFriendlyChainTrigger, 0x00608940, of PIANLUPO) (the same code as BroLvl_pianlupo_MoveFriendlyChainTrigger, 0x006D6680, of PIANLUPO) (the same code as BroLvl_pianlupo_MoveFriendlyChainTrigger, 0x006089A0, of PIANLUPO)
void BroLvl_mons1_MoveFriendlyChainTrigger_6D6680(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D6680 push 0xFFFFFFFF
    Push(c, 0x35FBE9u);  // 006D6682 push 0x35FBE9
    c.eax = R32(c.fs_base);  // 006D6687 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D668D push eax
    W32(c.fs_base, c.esp);  // 006D668E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D6695 push ecx
    Push(c, c.ecx);  // 006D6696 push ecx
    c.eax = c.esp + 0x18u;  // 006D6697 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 006D669B mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 006D669D mov [esp+0x04], esp
    Push(c, c.eax);  // 006D66A1 push eax
    W32(c.esp + 0x14u, 0x0u);  // 006D66A2 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x006D66AF);  // 006D66AA call 0x0011D5E0
    CallAt(c, 0x001A7A00, 0x006D66B4);  // 006D66AF call 0x001A7A00
    c.esp = c.esp + 0x4u;  // 006D66B4 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 006D66B7 lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006D66BB mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D66C8);  // 006D66C3 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 006D66C8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006D66CC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006D66D3 add esp, 0x10
    return Ret(c);  // 006D66D6 ret
}

// BroLvl_mons1_ActorSetFloat82cFromInt (006D6820): calls the script interface's ScrActor_SetFloat_82c (the same code as BroLvl_pianlupo_ActorSetFloat82cFromInt, 0x00608A40, of PIANLUPO) (the same code as BroLvl_mons1_ActorSetFloat82cFromInt, 0x006D6820, of MONS1) (the same code as BroLvl_mons1_ActorSetFloat82cFromInt, 0x006D6820, of MONS1)
void BroLvl_mons1_ActorSetFloat82cFromInt(X86Context& c) {
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0xCu)));  // 006D6820 cvtsi2ss xmm0, [esp+0x0C]
    c.eax = R32(c.esp + 0x8u);  // 006D6826 mov eax, [esp+0x08]
    Push(c, c.ecx);  // 006D682A push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 006D682B movss [esp], xmm0
    Push(c, c.eax);  // 006D6830 push eax
    CallAt(c, R32(0x922C8Cu), 0x006D6837);  // 006D6831 call [0x00922C8C]
    c.esp = c.esp + 0x8u;  // 006D6837 add esp, 0x08
    return Ret(c);  // 006D683A ret
}

// BroLvl_mons1_RandomlyNegateInt (006D6B60): (out*, value) *out = -value or value, by the script interface's Scr_RandomInt(1) (the same code as BroLvl_pianlupo_RandomlyNegateInt, 0x00608BA0, of PIANLUPO) (the same code as BroLvl_mons1_RandomlyNegateInt, 0x006D6B60, of MONS1) (the same code as BroLvl_mons1_RandomlyNegateInt, 0x006D6B60, of MONS1)
void BroLvl_mons1_RandomlyNegateInt(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x1u);  // 006D6B60 push 0x01
    CallAt(c, R32(0x92222Cu), 0x006D6B68);  // 006D6B62 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 006D6B68 add esp, 0x04
    ua = c.eax; ub = 0x1u;
    c.eax = R32(c.esp + 0x4u);  // 006D6B6E mov eax, [esp+0x04]
    if (int32_t(ua) < int32_t(ub)) {  // 006D6B72 jnl 0x006D6B7D
        c.ecx = R32(c.esp + 0x8u);  // 006D6B74 mov ecx, [esp+0x08]
        c.ecx = 0u - c.ecx;  // 006D6B78 neg ecx
        W32(c.eax, c.ecx);  // 006D6B7A mov [eax], ecx
        return Ret(c);  // 006D6B7C ret
    }
    c.edx = R32(c.esp + 0x8u);  // 006D6B7D mov edx, [esp+0x08]
    W32(c.eax, c.edx);  // 006D6B81 mov [eax], edx
    return Ret(c);  // 006D6B83 ret
}

// BroLvl_mons1_RandomlyNegateFloat (006D6B90): (out*, value) *out = -value or value, by the script interface's Scr_RandomFloat(1.0) against the float at 0x83EB24 (the same code as BroLvl_pianlupo_RandomlyNegateFloat, 0x00608BD0, of PIANLUPO) (the same code as BroLvl_mons1_RandomlyNegateFloat, 0x006D6B90, of MONS1) (the same code as BroLvl_mons1_RandomlyNegateFloat, 0x006D6B90, of MONS1)
void BroLvl_mons1_RandomlyNegateFloat(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0x3F800000u);  // 006D6B90 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x006D6B9B);  // 006D6B95 call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 006D6B9B fld [0x0083EB24]
    c.eax = R32(c.esp + 0x8u);  // 006D6BA1 mov eax, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 006D6BA5 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 006D6BA8 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006D6BAA fstp st0
    if (da > db) {  // 006D6BAC jbe 0x006D6BBC
        c.xmm[0] = X86Xmm{};  // 006D6BAE xorps xmm0, xmm0
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x8u);  // 006D6BB1 subss xmm0, [esp+0x08]
        W32(c.eax, c.xmm[0].u[0]);  // 006D6BB7 movss [eax], xmm0
        return Ret(c);  // 006D6BBB ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 006D6BBC mov ecx, [esp+0x08]
    W32(c.eax, c.ecx);  // 006D6BC0 mov [eax], ecx
    return Ret(c);  // 006D6BC2 ret
}

// BroLvl_mons1_RunWithOneEntryArray (006F2FF0): a one-entry array made (DynArray_Resize) holding the argument, copied (PtrVector_Assign_PROLOGUE_45C270) and passed to Array_SetFlag1, then freed; in an SEH frame (the same code as BroLvl_oran_RunWithOneEntryArray, 0x00473870, of ORAN)
void BroLvl_mons1_RunWithOneEntryArray(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006F2FF0 push 0xFFFFFFFF
    Push(c, 0x3616E2u);  // 006F2FF2 push 0x3616E2
    c.eax = R32(c.fs_base);  // 006F2FF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F2FFD push eax
    W32(c.fs_base, c.esp);  // 006F2FFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006F3005 sub esp, 0x0C
    Push(c, c.esi);  // 006F3008 push esi
    c.esi = 0u;  // 006F3009 xor esi, esi
    Push(c, c.edi);  // 006F300B push edi
    W32(c.esp + 0x8u, c.esi);  // 006F300C mov [esp+0x08], esi
    W32(c.esp + 0xCu, c.esi);  // 006F3010 mov [esp+0x0C], esi
    W32(c.esp + 0x10u, c.esi);  // 006F3014 mov [esp+0x10], esi
    Push(c, 0x4u);  // 006F3018 push 0x04
    Push(c, 0x1u);  // 006F301A push 0x01
    c.ecx = c.esp + 0x10u;  // 006F301C lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.esi);  // 006F3020 mov [esp+0x24], esi
    CallAt(c, 0x00015A90, 0x006F3029);  // 006F3024 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 006F3029 mov eax, [esp+0x24]
    c.edi = R32(c.esp + 0x8u);  // 006F302D mov edi, [esp+0x08]
    c.esp = c.esp - 0xCu;  // 006F3031 sub esp, 0x0C
    c.ecx = c.esp;  // 006F3034 mov ecx, esp
    W32(c.edi, c.eax);  // 006F3036 mov [edi], eax
    c.edx = c.esp + 0x14u;  // 006F3038 lea edx, [esp+0x14]
    W32(c.esp + 0x30u, c.esp);  // 006F303C mov [esp+0x30], esp
    Push(c, c.edx);  // 006F3040 push edx
    W32(c.ecx, c.esi);  // 006F3041 mov [ecx], esi
    W32(c.ecx + 0x4u, c.esi);  // 006F3043 mov [ecx+0x04], esi
    W32(c.ecx + 0x8u, c.esi);  // 006F3046 mov [ecx+0x08], esi
    CallAt(c, 0x0045C270, 0x006F304E);  // 006F3049 call 0x0045C270
    CallAt(c, 0x00135590, 0x006F3053);  // 006F304E call 0x00135590
    Push(c, c.edi);  // 006F3053 push edi
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 006F3054 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x002F5E10, 0x006F3061);  // 006F305C call 0x002F5E10
    c.ecx = R32(c.esp + 0x24u);  // 006F3061 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 006F3065 add esp, 0x10
    c.edi = Pop(c);  // 006F3068 pop edi
    W32(c.fs_base, c.ecx);  // 006F3069 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006F3070 pop esi
    c.esp = c.esp + 0x18u;  // 006F3071 add esp, 0x18
    return Ret(c);  // 006F3074 ret
}

// BroLvl_mons1_RunWithOneEntryArray_6F3080 (006F3080): a one-entry array made (DynArray_Resize) holding the argument, copied (PtrVector_Assign_PROLOGUE_45C270) and passed to Array_SetFlag1, then freed; in an SEH frame (the same code as BroLvl_oran_RunWithOneEntryArray, 0x00473870, of ORAN)
void BroLvl_mons1_RunWithOneEntryArray_6F3080(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006F3080 push 0xFFFFFFFF
    Push(c, 0x3616F4u);  // 006F3082 push 0x3616F4
    c.eax = R32(c.fs_base);  // 006F3087 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F308D push eax
    W32(c.fs_base, c.esp);  // 006F308E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006F3095 sub esp, 0x0C
    Push(c, c.esi);  // 006F3098 push esi
    c.esi = 0u;  // 006F3099 xor esi, esi
    Push(c, c.edi);  // 006F309B push edi
    W32(c.esp + 0x8u, c.esi);  // 006F309C mov [esp+0x08], esi
    W32(c.esp + 0xCu, c.esi);  // 006F30A0 mov [esp+0x0C], esi
    W32(c.esp + 0x10u, c.esi);  // 006F30A4 mov [esp+0x10], esi
    Push(c, 0x4u);  // 006F30A8 push 0x04
    Push(c, 0x1u);  // 006F30AA push 0x01
    c.ecx = c.esp + 0x10u;  // 006F30AC lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.esi);  // 006F30B0 mov [esp+0x24], esi
    CallAt(c, 0x00015A90, 0x006F30B9);  // 006F30B4 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 006F30B9 mov eax, [esp+0x24]
    c.edi = R32(c.esp + 0x8u);  // 006F30BD mov edi, [esp+0x08]
    c.esp = c.esp - 0xCu;  // 006F30C1 sub esp, 0x0C
    c.ecx = c.esp;  // 006F30C4 mov ecx, esp
    W32(c.edi, c.eax);  // 006F30C6 mov [edi], eax
    c.edx = c.esp + 0x14u;  // 006F30C8 lea edx, [esp+0x14]
    W32(c.esp + 0x30u, c.esp);  // 006F30CC mov [esp+0x30], esp
    Push(c, c.edx);  // 006F30D0 push edx
    W32(c.ecx, c.esi);  // 006F30D1 mov [ecx], esi
    W32(c.ecx + 0x4u, c.esi);  // 006F30D3 mov [ecx+0x04], esi
    W32(c.ecx + 0x8u, c.esi);  // 006F30D6 mov [ecx+0x08], esi
    CallAt(c, 0x0045C270, 0x006F30DE);  // 006F30D9 call 0x0045C270
    CallAt(c, 0x001354F0, 0x006F30E3);  // 006F30DE call 0x001354F0
    Push(c, c.edi);  // 006F30E3 push edi
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 006F30E4 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x002F5E10, 0x006F30F1);  // 006F30EC call 0x002F5E10
    c.ecx = R32(c.esp + 0x24u);  // 006F30F1 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 006F30F5 add esp, 0x10
    c.edi = Pop(c);  // 006F30F8 pop edi
    W32(c.fs_base, c.ecx);  // 006F30F9 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006F3100 pop esi
    c.esp = c.esp + 0x18u;  // 006F3101 add esp, 0x18
    return Ret(c);  // 006F3104 ret
}

// BroLvl_mons1_FakeTarget (006F3BC0): the texts fake_target, script_origin; calls ScrField_2E267BEB_IsDefined_TUNISIA, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrHandle_GetString2C28, ScrField_2E267BEB_TUNISIA, ScriptString_Equals, ScriptString_Release, ScrObj_GetString_B18, ScriptKeyTable_GetArray, PtrArray_RemoveValue, ScrField_IsSet_484FD687, ScrVec_Call22B20, ScrField_Default_484FD687; the script interface's 0x922210, 0x922268; a loop; an SEH frame (the same code as BroLvl_tunisia_FakeTarget, 0x004CB260, of TUNISIA)
void BroLvl_mons1_FakeTarget(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 006F3BC0 push 0xFFFFFFFF
    Push(c, 0x3617C9u);  // 006F3BC2 push 0x3617C9
    c.eax = R32(c.fs_base);  // 006F3BC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F3BCD push eax
    W32(c.fs_base, c.esp);  // 006F3BCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 006F3BD5 sub esp, 0x2C
    Push(c, c.ebx);  // 006F3BD8 push ebx
    Push(c, c.esi);  // 006F3BD9 push esi
    Push(c, c.edi);  // 006F3BDA push edi
    W32(c.esp + 0x10u, 0x0u);  // 006F3BDB mov dword ptr [esp+0x10], 0x00
    c.edi = R32(c.esp + 0x4Cu);  // 006F3BE3 mov edi, [esp+0x4C]
    Push(c, c.ecx);  // 006F3BE7 push ecx
    c.eax = c.esp;  // 006F3BE8 mov eax, esp
    c.esi = c.esp + 0x13u;  // 006F3BEA lea esi, [esp+0x13]
    W32(c.esp + 0x1Cu, c.esp);  // 006F3BEE mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 006F3BF2 mov [eax], edi
    CallAt(c, 0x006E04F0, 0x006F3BF9);  // 006F3BF4 call 0x006E04F0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006F3BF9 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 006F3BFB add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_006F3D9F;  // 006F3C00 jz 0x006F3D9F
    c.eax = c.esp + 0x18u;  // 006F3C06 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006F3C0A push eax
    Push(c, c.edi);  // 006F3C0B push edi
    CallAt(c, 0x0011DB20, 0x006F3C11);  // 006F3C0C call 0x0011DB20
    c.esi = c.eax;  // 006F3C11 mov esi, eax
    c.esp = c.esp + 0x4u;  // 006F3C13 add esp, 0x04
    if (c.esi == 0) {  // 006F3C18 jnz 0x006F3C1F
        c.esi = 0x922E94u;  // 006F3C1A mov esi, 0x922E94
    }
    Push(c, 0x2E267BEBu);  // 006F3C1F push 0x2E267BEB
    c.ecx = c.esi;  // 006F3C24 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006F3C2B);  // 006F3C26 call 0x0011DB70
    if (c.eax == 0) {  // 006F3C2D jnz 0x006F3C3C
        Push(c, c.eax);  // 006F3C2F push eax
        Push(c, 0x2E267BEBu);  // 006F3C30 push 0x2E267BEB
        c.ecx = c.esi;  // 006F3C35 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006F3C3C);  // 006F3C37 call 0x0011EA10
    }
    c.ecx = c.eax;  // 006F3C3C mov ecx, eax
    CallAt(c, 0x0011A0D0, 0x006F3C43);  // 006F3C3E call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ebx = 0x1u;  // 006F3C46 mov ebx, 0x01
    W32(c.esp + 0x40u, 0x0u);  // 006F3C4B mov dword ptr [esp+0x40], 0x00
    W32(c.esp + 0x10u, c.ebx);  // 006F3C53 mov [esp+0x10], ebx
    if (ua != ub) {  // 006F3C57 jz 0x006F3C9A
        c.ecx = c.esp + 0x14u;  // 006F3C59 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 006F3C5D push ecx
        Push(c, c.ecx);  // 006F3C5E push ecx
        c.eax = c.esp;  // 006F3C5F mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 006F3C61 mov [esp+0x24], esp
        W32(c.eax, c.edi);  // 006F3C65 mov [eax], edi
        CallAt(c, 0x006E04A0, 0x006F3C6C);  // 006F3C67 call 0x006E04A0
        c.esp = c.esp + 0x4u;  // 006F3C6C add esp, 0x04
        c.ecx = c.eax;  // 006F3C6F mov ecx, eax
        CallAt(c, 0x0011A0D0, 0x006F3C76);  // 006F3C71 call 0x0011A0D0
        W32(c.esp + 0x40u, c.ebx);  // 006F3C76 mov [esp+0x40], ebx
        Push(c, 0x7F7958u);  // 006F3C7A push 0x7F7958
        c.ebx = 0x3u;  // 006F3C7F mov ebx, 0x03
        Push(c, c.eax);  // 006F3C84 push eax
        W32(c.esp + 0x18u, c.ebx);  // 006F3C85 mov [esp+0x18], ebx
        CallAt(c, 0x0011D7C0, 0x006F3C8E);  // 006F3C89 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 006F3C8E add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0xFu, uint8_t(0x1u));  // 006F3C93 mov byte ptr [esp+0x0F], 0x01
        if (ua != 0) goto loc_006F3C9F;  // 006F3C98 jnz 0x006F3C9F
    }
    W8(c.esp + 0xFu, uint8_t(0x0u));  // 006F3C9A mov byte ptr [esp+0x0F], 0x00
loc_006F3C9F:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x40u, 0x0u);  // 006F3CA2 mov dword ptr [esp+0x40], 0x00
    if ((ua & ub) != 0) {  // 006F3CAA jz 0x006F3CBC
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 006F3CAC and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x14u;  // 006F3CAF lea ecx, [esp+0x14]
        W32(c.esp + 0x10u, c.ebx);  // 006F3CB3 mov [esp+0x10], ebx
        CallAt(c, 0x0011D640, 0x006F3CBC);  // 006F3CB7 call 0x0011D640
    }
    c.esi = c.esi | 0xFFFFFFFFu;  // 006F3CBC or esi, 0xFFFFFFFF
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x40u, c.esi);  // 006F3CC2 mov [esp+0x40], esi
    if ((ua & ub) != 0) {  // 006F3CC6 jz 0x006F3CD4
        c.ecx = c.esp + 0x18u;  // 006F3CC8 lea ecx, [esp+0x18]
        c.ebx = c.ebx & 0xFFFFFFFEu;  // 006F3CCC and ebx, 0xFFFFFFFE
        CallAt(c, 0x0011D640, 0x006F3CD4);  // 006F3CCF call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 006F3CD4 mov al, byte ptr [esp+0x0F]
    if ((c.eax & 0xFF) != 0) goto loc_006F3E2D;  // 006F3CDA jnz 0x006F3E2D
    c.edx = c.esp + 0x18u;  // 006F3CE0 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006F3CE4 push edx
    Push(c, c.ecx);  // 006F3CE5 push ecx
    c.eax = c.esp;  // 006F3CE6 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006F3CE8 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 006F3CEC mov [eax], edi
    CallAt(c, 0x006E04A0, 0x006F3CF3);  // 006F3CEE call 0x006E04A0
    c.esp = c.esp + 0x4u;  // 006F3CF3 add esp, 0x04
    c.ecx = c.eax;  // 006F3CF6 mov ecx, eax
    CallAt(c, 0x00119D00, 0x006F3CFD);  // 006F3CF8 call 0x00119D00
    Push(c, 0x83AB88u);  // 006F3CFD push 0x83AB88
    c.ebx = c.ebx | 0x4u;  // 006F3D02 or ebx, 0x04
    Push(c, c.eax);  // 006F3D05 push eax
    W32(c.esp + 0x48u, 0x2u);  // 006F3D06 mov dword ptr [esp+0x48], 0x02
    W32(c.esp + 0x18u, c.ebx);  // 006F3D0E mov [esp+0x18], ebx
    CallAt(c, 0x0011D7C0, 0x006F3D17);  // 006F3D12 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006F3D17 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 006F3D1C jnz 0x006F3D41
        Push(c, c.ecx);  // 006F3D1E push ecx
        c.eax = c.esp;  // 006F3D1F mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 006F3D21 mov [esp+0x20], esp
        W32(c.eax, c.edi);  // 006F3D25 mov [eax], edi
        CallAt(c, 0x006E04A0, 0x006F3D2C);  // 006F3D27 call 0x006E04A0
        c.eax = R32(c.eax);  // 006F3D2C mov eax, [eax]
        Push(c, c.eax);  // 006F3D2E push eax
        CallAt(c, R32(0x922210u), 0x006F3D35);  // 006F3D2F call [0x00922210]
        c.esp = c.esp + 0x8u;  // 006F3D35 add esp, 0x08
        ua = c.eax;
        W8(c.esp + 0xFu, uint8_t(0x1u));  // 006F3D3A mov byte ptr [esp+0x0F], 0x01
        if (ua == 0) goto loc_006F3D46;  // 006F3D3F jz 0x006F3D46
    }
    W8(c.esp + 0xFu, uint8_t(0x0u));  // 006F3D41 mov byte ptr [esp+0x0F], 0x00
loc_006F3D46:
    ua = (c.ebx & 0xFF); ub = 0x4u;
    W32(c.esp + 0x40u, c.esi);  // 006F3D49 mov [esp+0x40], esi
    if ((ua & ub) != 0) {  // 006F3D4D jz 0x006F3D58
        c.ecx = c.esp + 0x18u;  // 006F3D4F lea ecx, [esp+0x18]
        CallAt(c, 0x0011D640, 0x006F3D58);  // 006F3D53 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 006F3D58 mov al, byte ptr [esp+0x0F]
    Push(c, c.ecx);  // 006F3D5C push ecx
    ua = (c.eax & 0xFF);
    c.eax = c.esp;  // 006F3D5F mov eax, esp
    W32(c.eax, c.edi);  // 006F3D61 mov [eax], edi
    if (ua == 0) goto loc_006F3DB8;  // 006F3D63 jz 0x006F3DB8
    W32(c.esp + 0x50u, c.esp);  // 006F3D65 mov [esp+0x50], esp
    CallAt(c, 0x006E04A0, 0x006F3D6E);  // 006F3D69 call 0x006E04A0
    c.eax = R32(c.eax);  // 006F3D6E mov eax, [eax]
    c.ecx = c.esp;  // 006F3D70 mov ecx, esp
    W32(c.esp + 0x50u, c.esp);  // 006F3D72 mov [esp+0x50], esp
    Push(c, c.edi);  // 006F3D76 push edi
    W32(c.ecx, c.eax);  // 006F3D77 mov [ecx], eax
    CallAt(c, 0x0011DB20, 0x006F3D7E);  // 006F3D79 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F3D7E add esp, 0x04
    if (c.eax == 0) {  // 006F3D83 jnz 0x006F3D8A
        c.eax = 0x922E94u;  // 006F3D85 mov eax, 0x922E94
    }
    Push(c, 0xC5121AEEu);  // 006F3D8A push 0xC5121AEE
    c.ecx = c.eax;  // 006F3D8F mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F3D96);  // 006F3D91 call 0x0045CD50
    Push(c, c.eax);  // 006F3D96 push eax
    CallAt(c, 0x0019BA60, 0x006F3D9C);  // 006F3D97 call 0x0019BA60
    c.esp = c.esp + 0x8u;  // 006F3D9C add esp, 0x08
loc_006F3D9F:
    c.eax = R32(c.esp + 0x48u);  // 006F3D9F mov eax, [esp+0x48]
    W8(c.eax, uint8_t(0x0u));  // 006F3DA3 mov byte ptr [eax], 0x00
    c.ecx = R32(c.esp + 0x38u);  // 006F3DA6 mov ecx, [esp+0x38]
    W32(c.fs_base, c.ecx);  // 006F3DAA mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 006F3DB1 pop edi
    c.esi = Pop(c);  // 006F3DB2 pop esi
    c.ebx = Pop(c);  // 006F3DB3 pop ebx
    c.esp = c.esp + 0x38u;  // 006F3DB4 add esp, 0x38
    return Ret(c);  // 006F3DB7 ret
loc_006F3DB8:
    c.ecx = c.esp + 0x13u;  // 006F3DB8 lea ecx, [esp+0x13]
    W32(c.esp + 0x20u, c.esp);  // 006F3DBC mov [esp+0x20], esp
    Push(c, c.ecx);  // 006F3DC0 push ecx
    CallAt(c, 0x0012AB00, 0x006F3DC6);  // 006F3DC1 call 0x0012AB00
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006F3DC6 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 006F3DC8 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_006F3E2D;  // 006F3DCD jz 0x006F3E2D
    c.edx = c.esp + 0x20u;  // 006F3DCF lea edx, [esp+0x20]
    Push(c, c.edx);  // 006F3DD3 push edx
    Push(c, c.ecx);  // 006F3DD4 push ecx
    c.eax = c.esp;  // 006F3DD5 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006F3DD7 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 006F3DDB mov [eax], edi
    CallAt(c, 0x006E04A0, 0x006F3DE2);  // 006F3DDD call 0x006E04A0
    c.esi = c.eax;  // 006F3DE2 mov esi, eax
    c.esp = c.esp + 0x4u;  // 006F3DE4 add esp, 0x04
    c.eax = c.esp + 0x30u;  // 006F3DE7 lea eax, [esp+0x30]
    Push(c, c.eax);  // 006F3DEB push eax
    c.ecx = c.esp + 0x54u;  // 006F3DEC lea ecx, [esp+0x54]
    CallAt(c, 0x00119DA0, 0x006F3DF5);  // 006F3DF0 call 0x00119DA0
    c.ecx = c.esi;  // 006F3DF5 mov ecx, esi
    c.ebx = c.eax;  // 006F3DF7 mov ebx, eax
    CallAt(c, 0x00119DA0, 0x006F3DFE);  // 006F3DF9 call 0x00119DA0
    Push(c, c.ebx);  // 006F3DFE push ebx
    Push(c, c.eax);  // 006F3DFF push eax
    CallAt(c, R32(0x922268u), 0x006F3E06);  // 006F3E00 call [0x00922268]
    c.esp = c.esp + 0x4u;  // 006F3E06 add esp, 0x04
    c.eax = c.esp;  // 006F3E09 mov eax, esp
    FstpF(c, c.esp + 0x50u);  // 006F3E0B fstp [esp+0x50]
    W32(c.esp + 0x20u, c.esp);  // 006F3E0F mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 006F3E13 mov [eax], edi
    CallAt(c, 0x0012AAC0, 0x006F3E1A);  // 006F3E15 call 0x0012AAC0
    { uint32_t ea = (uint32_t)(c.eax); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 006F3E1A fild [eax]
    x87_push(c, double(F(c.esp + 0x50u)));  // 006F3E1C fld [esp+0x50]
    c.esp = c.esp + 0x4u;  // 006F3E20 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 006F3E23 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006F3E25 fstp st0
    if (da >= db) goto loc_006F3D9F;  // 006F3E27 jnb 0x006F3D9F
loc_006F3E2D:
    c.eax = R32(c.esp + 0x48u);  // 006F3E2D mov eax, [esp+0x48]
    c.ecx = R32(c.esp + 0x38u);  // 006F3E31 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 006F3E35 pop edi
    c.esi = Pop(c);  // 006F3E36 pop esi
    W8(c.eax, uint8_t(0x1u));  // 006F3E37 mov byte ptr [eax], 0x01
    W32(c.fs_base, c.ecx);  // 006F3E3A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F3E41 pop ebx
    c.esp = c.esp + 0x38u;  // 006F3E42 add esp, 0x38
    return Ret(c);  // 006F3E45 ret
}

// LevelScript_mons1_AnimHandles_mons1_drone (006D99B0): (key in ecx, out* in eax, value in edx) the gela_drone anim handle table (the same code as LevelScript_gela_AnimHandles_gela_drone, 0x005BBD10, of GELA)
void LevelScript_mons1_AnimHandles_mons1_drone(X86Context& c) {
    if (c.eax <= 0x97001151u) {  // 006D99B5 jnbe 0x006D9B48
        if (c.eax != 0x97001151u) {  // 006D99BB jz 0x006D9B2E
            if (c.eax <= 0x420EDEFEu) {  // 006D99C6 jnbe 0x006D9A9E
                if (c.eax != 0x420EDEFEu) {  // 006D99CC jz 0x006D9A83
                    if (c.eax <= 0x33DAA1C7u) {  // 006D99D7 jnbe 0x006D9A3C
                        if (c.eax != 0x33DAA1C7u) {  // 006D99D9 jz 0x006D9A22
                            if (c.eax != 0x38B194u) {  // 006D99E0 jz 0x006D9A07
                                if (c.eax != 0x81E2CFu) goto loc_006D9C71;  // 006D99E7 jnz 0x006D9C71
                                if (c.ecx != 0) {  // 006D99EF jz 0x006D99FE
                                    c.eax = R32(0x8CC170u);  // 006D99F1 mov eax, [0x008CC170]
                                    W32(c.ecx, c.eax);  // 006D99F6 mov [ecx], eax
                                    c.eax = R32(0x8CC170u);  // 006D99F8 mov eax, [0x008CC170]
                                    return Ret(c);  // 006D99FD ret
                                }
                                W32(0x8CC170u, c.edx);  // 006D99FE mov [0x008CC170], edx
                                c.eax = c.edx;  // 006D9A04 mov eax, edx
                                return Ret(c);  // 006D9A06 ret
                            }
                            if (c.ecx != 0) {  // 006D9A09 jz 0x006D9A19
                                c.edx = R32(0x8CC128u);  // 006D9A0B mov edx, [0x008CC128]
                                W32(c.ecx, c.edx);  // 006D9A11 mov [ecx], edx
                                c.eax = R32(0x8CC128u);  // 006D9A13 mov eax, [0x008CC128]
                                return Ret(c);  // 006D9A18 ret
                            }
                            W32(0x8CC128u, c.edx);  // 006D9A19 mov [0x008CC128], edx
                            c.eax = c.edx;  // 006D9A1F mov eax, edx
                            return Ret(c);  // 006D9A21 ret
                        }
                        if (c.ecx != 0) {  // 006D9A24 jz 0x006D9A33
                            c.eax = R32(0x8CC164u);  // 006D9A26 mov eax, [0x008CC164]
                            W32(c.ecx, c.eax);  // 006D9A2B mov [ecx], eax
                            c.eax = R32(0x8CC164u);  // 006D9A2D mov eax, [0x008CC164]
                            return Ret(c);  // 006D9A32 ret
                        }
                        W32(0x8CC164u, c.edx);  // 006D9A33 mov [0x008CC164], edx
                        c.eax = c.edx;  // 006D9A39 mov eax, edx
                        return Ret(c);  // 006D9A3B ret
                    }
                    if (c.eax != 0x36C8F2CEu) {  // 006D9A41 jz 0x006D9A69
                        if (c.eax != 0x4090643Cu) goto loc_006D9C71;  // 006D9A48 jnz 0x006D9C71
                        if (c.ecx != 0) {  // 006D9A50 jz 0x006D9A60
                            c.edx = R32(0x8CC17Cu);  // 006D9A52 mov edx, [0x008CC17C]
                            W32(c.ecx, c.edx);  // 006D9A58 mov [ecx], edx
                            c.eax = R32(0x8CC17Cu);  // 006D9A5A mov eax, [0x008CC17C]
                            return Ret(c);  // 006D9A5F ret
                        }
                        W32(0x8CC17Cu, c.edx);  // 006D9A60 mov [0x008CC17C], edx
                        c.eax = c.edx;  // 006D9A66 mov eax, edx
                        return Ret(c);  // 006D9A68 ret
                    }
                    if (c.ecx != 0) {  // 006D9A6B jz 0x006D9A7A
                        c.eax = R32(0x8CC1ACu);  // 006D9A6D mov eax, [0x008CC1AC]
                        W32(c.ecx, c.eax);  // 006D9A72 mov [ecx], eax
                        c.eax = R32(0x8CC1ACu);  // 006D9A74 mov eax, [0x008CC1AC]
                        return Ret(c);  // 006D9A79 ret
                    }
                    W32(0x8CC1ACu, c.edx);  // 006D9A7A mov [0x008CC1AC], edx
                    c.eax = c.edx;  // 006D9A80 mov eax, edx
                    return Ret(c);  // 006D9A82 ret
                }
                if (c.ecx != 0) {  // 006D9A85 jz 0x006D9A95
                    c.edx = R32(0x8CC188u);  // 006D9A87 mov edx, [0x008CC188]
                    W32(c.ecx, c.edx);  // 006D9A8D mov [ecx], edx
                    c.eax = R32(0x8CC188u);  // 006D9A8F mov eax, [0x008CC188]
                    return Ret(c);  // 006D9A94 ret
                }
                W32(0x8CC188u, c.edx);  // 006D9A95 mov [0x008CC188], edx
                c.eax = c.edx;  // 006D9A9B mov eax, edx
                return Ret(c);  // 006D9A9D ret
            }
            if (c.eax <= 0x5CD65CDCu) {  // 006D9AA3 jnbe 0x006D9B08
                if (c.eax != 0x5CD65CDCu) {  // 006D9AA5 jz 0x006D9AEE
                    if (c.eax != 0x4AD60E9Eu) {  // 006D9AAC jz 0x006D9AD3
                        if (c.eax != 0x5256B1B5u) goto loc_006D9C71;  // 006D9AB3 jnz 0x006D9C71
                        if (c.ecx != 0) {  // 006D9ABB jz 0x006D9ACA
                            c.eax = R32(0x8CC20Cu);  // 006D9ABD mov eax, [0x008CC20C]
                            W32(c.ecx, c.eax);  // 006D9AC2 mov [ecx], eax
                            c.eax = R32(0x8CC20Cu);  // 006D9AC4 mov eax, [0x008CC20C]
                            return Ret(c);  // 006D9AC9 ret
                        }
                        W32(0x8CC20Cu, c.edx);  // 006D9ACA mov [0x008CC20C], edx
                        c.eax = c.edx;  // 006D9AD0 mov eax, edx
                        return Ret(c);  // 006D9AD2 ret
                    }
                    if (c.ecx != 0) {  // 006D9AD5 jz 0x006D9AE5
                        c.edx = R32(0x8CC200u);  // 006D9AD7 mov edx, [0x008CC200]
                        W32(c.ecx, c.edx);  // 006D9ADD mov [ecx], edx
                        c.eax = R32(0x8CC200u);  // 006D9ADF mov eax, [0x008CC200]
                        return Ret(c);  // 006D9AE4 ret
                    }
                    W32(0x8CC200u, c.edx);  // 006D9AE5 mov [0x008CC200], edx
                    c.eax = c.edx;  // 006D9AEB mov eax, edx
                    return Ret(c);  // 006D9AED ret
                }
                if (c.ecx != 0) {  // 006D9AF0 jz 0x006D9AFF
                    c.eax = R32(0x8CC140u);  // 006D9AF2 mov eax, [0x008CC140]
                    W32(c.ecx, c.eax);  // 006D9AF7 mov [ecx], eax
                    c.eax = R32(0x8CC140u);  // 006D9AF9 mov eax, [0x008CC140]
                    return Ret(c);  // 006D9AFE ret
                }
                W32(0x8CC140u, c.edx);  // 006D9AFF mov [0x008CC140], edx
                c.eax = c.edx;  // 006D9B05 mov eax, edx
                return Ret(c);  // 006D9B07 ret
            }
            if (c.eax != 0x97001150u) goto loc_006D9C71;  // 006D9B0D jnz 0x006D9C71
            if (c.ecx != 0) {  // 006D9B15 jz 0x006D9B25
                c.edx = R32(0x8CC14Cu);  // 006D9B17 mov edx, [0x008CC14C]
                W32(c.ecx, c.edx);  // 006D9B1D mov [ecx], edx
                c.eax = R32(0x8CC14Cu);  // 006D9B1F mov eax, [0x008CC14C]
                return Ret(c);  // 006D9B24 ret
            }
            W32(0x8CC14Cu, c.edx);  // 006D9B25 mov [0x008CC14C], edx
            c.eax = c.edx;  // 006D9B2B mov eax, edx
            return Ret(c);  // 006D9B2D ret
        }
        if (c.ecx != 0) {  // 006D9B30 jz 0x006D9B3F
            c.eax = R32(0x8CC158u);  // 006D9B32 mov eax, [0x008CC158]
            W32(c.ecx, c.eax);  // 006D9B37 mov [ecx], eax
            c.eax = R32(0x8CC158u);  // 006D9B39 mov eax, [0x008CC158]
            return Ret(c);  // 006D9B3E ret
        }
        W32(0x8CC158u, c.edx);  // 006D9B3F mov [0x008CC158], edx
        c.eax = c.edx;  // 006D9B45 mov eax, edx
        return Ret(c);  // 006D9B47 ret
    }
    if (c.eax <= 0xC74CF216u) {  // 006D9B4D jnbe 0x006D9C04
        if (c.eax != 0xC74CF216u) {  // 006D9B53 jz 0x006D9BE9
            if (c.eax <= 0xAF036B6Du) {  // 006D9B5E jnbe 0x006D9BC4
                if (c.eax != 0xAF036B6Du) {  // 006D9B60 jz 0x006D9BA9
                    if (c.eax != 0x97001153u) {  // 006D9B67 jz 0x006D9B8F
                        if (c.eax != 0xAD9F9B55u) goto loc_006D9C71;  // 006D9B6E jnz 0x006D9C71
                        if (c.ecx != 0) {  // 006D9B76 jz 0x006D9B86
                            c.edx = R32(0x8CC1B8u);  // 006D9B78 mov edx, [0x008CC1B8]
                            W32(c.ecx, c.edx);  // 006D9B7E mov [ecx], edx
                            c.eax = R32(0x8CC1B8u);  // 006D9B80 mov eax, [0x008CC1B8]
                            return Ret(c);  // 006D9B85 ret
                        }
                        W32(0x8CC1B8u, c.edx);  // 006D9B86 mov [0x008CC1B8], edx
                        c.eax = c.edx;  // 006D9B8C mov eax, edx
                        return Ret(c);  // 006D9B8E ret
                    }
                    if (c.ecx != 0) {  // 006D9B91 jz 0x006D9BA0
                        c.eax = R32(0x8CC134u);  // 006D9B93 mov eax, [0x008CC134]
                        W32(c.ecx, c.eax);  // 006D9B98 mov [ecx], eax
                        c.eax = R32(0x8CC134u);  // 006D9B9A mov eax, [0x008CC134]
                        return Ret(c);  // 006D9B9F ret
                    }
                    W32(0x8CC134u, c.edx);  // 006D9BA0 mov [0x008CC134], edx
                    c.eax = c.edx;  // 006D9BA6 mov eax, edx
                    return Ret(c);  // 006D9BA8 ret
                }
                if (c.ecx != 0) {  // 006D9BAB jz 0x006D9BBB
                    c.edx = R32(0x8CC1A0u);  // 006D9BAD mov edx, [0x008CC1A0]
                    W32(c.ecx, c.edx);  // 006D9BB3 mov [ecx], edx
                    c.eax = R32(0x8CC1A0u);  // 006D9BB5 mov eax, [0x008CC1A0]
                    return Ret(c);  // 006D9BBA ret
                }
                W32(0x8CC1A0u, c.edx);  // 006D9BBB mov [0x008CC1A0], edx
                c.eax = c.edx;  // 006D9BC1 mov eax, edx
                return Ret(c);  // 006D9BC3 ret
            }
            if (c.eax != 0xC74CF208u) goto loc_006D9C71;  // 006D9BC9 jnz 0x006D9C71
            if (c.ecx != 0) {  // 006D9BD1 jz 0x006D9BE0
                c.eax = R32(0x8CC1D0u);  // 006D9BD3 mov eax, [0x008CC1D0]
                W32(c.ecx, c.eax);  // 006D9BD8 mov [ecx], eax
                c.eax = R32(0x8CC1D0u);  // 006D9BDA mov eax, [0x008CC1D0]
                return Ret(c);  // 006D9BDF ret
            }
            W32(0x8CC1D0u, c.edx);  // 006D9BE0 mov [0x008CC1D0], edx
            c.eax = c.edx;  // 006D9BE6 mov eax, edx
            return Ret(c);  // 006D9BE8 ret
        }
        if (c.ecx != 0) {  // 006D9BEB jz 0x006D9BFB
            c.edx = R32(0x8CC1C4u);  // 006D9BED mov edx, [0x008CC1C4]
            W32(c.ecx, c.edx);  // 006D9BF3 mov [ecx], edx
            c.eax = R32(0x8CC1C4u);  // 006D9BF5 mov eax, [0x008CC1C4]
            return Ret(c);  // 006D9BFA ret
        }
        W32(0x8CC1C4u, c.edx);  // 006D9BFB mov [0x008CC1C4], edx
        c.eax = c.edx;  // 006D9C01 mov eax, edx
        return Ret(c);  // 006D9C03 ret
    }
    if (c.eax <= 0xC74E7216u) {  // 006D9C09 jnbe 0x006D9C6A
        if (c.eax != 0xC74E7216u) {  // 006D9C0B jz 0x006D9C50
            if (c.eax != 0xC74DE608u) {  // 006D9C12 jz 0x006D9C35
                if (c.eax != 0xC74E7208u) goto loc_006D9C71;  // 006D9C19 jnz 0x006D9C71
                if (c.ecx != 0) {  // 006D9C1D jz 0x006D9C2C
                    c.eax = R32(0x8CC1F4u);  // 006D9C1F mov eax, [0x008CC1F4]
                    W32(c.ecx, c.eax);  // 006D9C24 mov [ecx], eax
                    c.eax = R32(0x8CC1F4u);  // 006D9C26 mov eax, [0x008CC1F4]
                    return Ret(c);  // 006D9C2B ret
                }
                W32(0x8CC1F4u, c.edx);  // 006D9C2C mov [0x008CC1F4], edx
                c.eax = c.edx;  // 006D9C32 mov eax, edx
                return Ret(c);  // 006D9C34 ret
            }
            if (c.ecx != 0) {  // 006D9C37 jz 0x006D9C47
                c.edx = R32(0x8CC1DCu);  // 006D9C39 mov edx, [0x008CC1DC]
                W32(c.ecx, c.edx);  // 006D9C3F mov [ecx], edx
                c.eax = R32(0x8CC1DCu);  // 006D9C41 mov eax, [0x008CC1DC]
                return Ret(c);  // 006D9C46 ret
            }
            W32(0x8CC1DCu, c.edx);  // 006D9C47 mov [0x008CC1DC], edx
            c.eax = c.edx;  // 006D9C4D mov eax, edx
            return Ret(c);  // 006D9C4F ret
        }
        if (c.ecx != 0) {  // 006D9C52 jz 0x006D9C61
            c.eax = R32(0x8CC1E8u);  // 006D9C54 mov eax, [0x008CC1E8]
            W32(c.ecx, c.eax);  // 006D9C59 mov [ecx], eax
            c.eax = R32(0x8CC1E8u);  // 006D9C5B mov eax, [0x008CC1E8]
            return Ret(c);  // 006D9C60 ret
        }
        W32(0x8CC1E8u, c.edx);  // 006D9C61 mov [0x008CC1E8], edx
        c.eax = c.edx;  // 006D9C67 mov eax, edx
        return Ret(c);  // 006D9C69 ret
    }
    if (c.eax == 0xDCC1CE43u) goto loc_006D9C74;  // 006D9C6F jz 0x006D9C74
loc_006D9C71:
    c.eax = 0u;  // 006D9C71 xor eax, eax
    return Ret(c);  // 006D9C73 ret
loc_006D9C74:
    if (c.ecx != 0) {  // 006D9C76 jz 0x006D9C86
        c.edx = R32(0x8CC194u);  // 006D9C78 mov edx, [0x008CC194]
        W32(c.ecx, c.edx);  // 006D9C7E mov [ecx], edx
        c.eax = R32(0x8CC194u);  // 006D9C80 mov eax, [0x008CC194]
        return Ret(c);  // 006D9C85 ret
    }
    W32(0x8CC194u, c.edx);  // 006D9C86 mov [0x008CC194], edx
    c.eax = c.edx;  // 006D9C8C mov eax, edx
    return Ret(c);  // 006D9C8E ret
}

// LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_MONS1_6D9C90 (006D9C90): (key in ecx, out* in eax, value in edx) the howitzer_m2a1 anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1, 0x004ED000, of KASSPASS)
void LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_MONS1_6D9C90(X86Context& c) {
    if (c.ecx != 0x3BD74874u) {  // 006D9C96 jz 0x006D9C9B
        c.eax = 0u;  // 006D9C98 xor eax, eax
        return Ret(c);  // 006D9C9A ret
    }
    if (c.eax != 0) {  // 006D9C9D jz 0x006D9CAD
        c.ecx = R32(0x8CC218u);  // 006D9C9F mov ecx, [0x008CC218]
        W32(c.eax, c.ecx);  // 006D9CA5 mov [eax], ecx
        c.eax = R32(0x8CC218u);  // 006D9CA7 mov eax, [0x008CC218]
        return Ret(c);  // 006D9CAC ret
    }
    W32(0x8CC218u, c.edx);  // 006D9CAD mov [0x008CC218], edx
    c.eax = c.edx;  // 006D9CB3 mov eax, edx
    return Ret(c);  // 006D9CB5 ret
}

// BroLvl_mons1_AnimCallByNames (006DA190): (a, b) both names hashed (Scr_HashName) and passed with 0 to BroLvl_prologue_AnimCallByType; the result made a mask (-1 when it is not 0) and anded with the first hash (the same code as BroLvl_prologue_AnimCallByNames, 0x0041BA00, of PROLOGUE)
void BroLvl_mons1_AnimCallByNames(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 006DA190 sub esp, 0x08
    c.eax = R32(c.esp + 0xCu);  // 006DA193 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 006DA197 push esi
    Push(c, c.eax);  // 006DA198 push eax
    c.ecx = c.esp + 0xCu;  // 006DA199 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006DA19D push ecx
    W32(c.esp + 0xCu, 0x0u);  // 006DA19E mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D890, 0x006DA1AB);  // 006DA1A6 call 0x0011D890
    c.edx = R32(c.esp + 0x1Cu);  // 006DA1AB mov edx, [esp+0x1C]
    c.esi = R32(c.eax);  // 006DA1AF mov esi, [eax]
    Push(c, c.edx);  // 006DA1B1 push edx
    c.eax = c.esp + 0x14u;  // 006DA1B2 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006DA1B6 push eax
    CallAt(c, 0x0011D890, 0x006DA1BC);  // 006DA1B7 call 0x0011D890
    c.eax = R32(c.eax);  // 006DA1BC mov eax, [eax]
    Push(c, 0x0u);  // 006DA1BE push 0x00
    c.ecx = c.esp + 0x18u;  // 006DA1C0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006DA1C4 push ecx
    Push(c, c.eax);  // 006DA1C5 push eax
    Push(c, c.esi);  // 006DA1C6 push esi
    CallAt(c, 0x006D9CD0, 0x006DA1CC);  // 006DA1C7 call 0x006D9CD0
    c.ecx = R32(c.esp + 0x24u);  // 006DA1CC mov ecx, [esp+0x24]
    c.esp = c.esp + 0x20u;  // 006DA1D0 add esp, 0x20
    c.eax = 0u - c.eax;  // 006DA1D3 neg eax
    c.eax = c.eax != 0 ? 0xFFFFFFFFu : 0u;  // 006DA1D5 sbb eax, eax (the carry of the neg: the value was not 0)
    c.eax = c.eax & c.ecx;  // 006DA1D7 and eax, ecx
    c.esi = Pop(c);  // 006DA1D9 pop esi
    c.esp = c.esp + 0x8u;  // 006DA1DA add esp, 0x08
    return Ret(c);  // 006DA1DD ret
}

// BroLvl_mons1_AttachM1ToRightHand (006DA7A0): calls the script interface's GScr_IsSentient, BroScr_PutGunInHand, the script interface's GScr_Attach ("xmodel/worldmodel_m1", "tag_weapon_right"); in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_AttachM1ToRightHand, 0x00606FF0, of PIANLUPO) (the same code as BroLvl_mons1_AttachM1ToRightHand, 0x006DA7A0, of MONS1) (the same code as BroLvl_mons1_AttachM1ToRightHand, 0x006DA7A0, of MONS1)
void BroLvl_mons1_AttachM1ToRightHand(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006DA7A0 push 0xFFFFFFFF
    Push(c, 0x35FDFCu);  // 006DA7A2 push 0x35FDFC
    c.eax = R32(c.fs_base);  // 006DA7A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DA7AD push eax
    W32(c.fs_base, c.esp);  // 006DA7AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006DA7B5 sub esp, 0x08
    Push(c, c.esi);  // 006DA7B8 push esi
    Push(c, 0x0u);  // 006DA7B9 push 0x00
    c.ecx = c.esp + 0x8u;  // 006DA7BB lea ecx, [esp+0x08]
    CallAt(c, 0x0011D5D0, 0x006DA7C4);  // 006DA7BF call 0x0011D5D0
    c.esi = R32(c.esp + 0x1Cu);  // 006DA7C4 mov esi, [esp+0x1C]
    Push(c, c.esi);  // 006DA7C8 push esi
    W32(c.esp + 0x18u, 0x0u);  // 006DA7C9 mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x922220u), 0x006DA7D7);  // 006DA7D1 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 006DA7D7 add esp, 0x04
    if (c.eax != 0) {  // 006DA7DC jz 0x006DA7F7
        c.eax = 0x36B1A5u;  // 006DA7DE mov eax, 0x36B1A5
        Push(c, c.eax);  // 006DA7E3 push eax
        Push(c, c.ecx);  // 006DA7E4 push ecx
        c.eax = c.esp;  // 006DA7E5 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 006DA7E7 mov [esp+0x10], esp
        W32(c.eax, c.esi);  // 006DA7EB mov [eax], esi
        CallAt(c, 0x001AD3F0, 0x006DA7F2);  // 006DA7ED call 0x001AD3F0
        c.esp = c.esp + 0x8u;  // 006DA7F2 add esp, 0x08
        goto loc_006DA83A;  // 006DA7F5 jmp 0x006DA83A
    }
    Push(c, 0x80E304u);  // 006DA7F7 push 0x80E304
    c.ecx = c.esp + 0x8u;  // 006DA7FC lea ecx, [esp+0x08]
    CallAt(c, 0x0011DD20, 0x006DA805);  // 006DA800 call 0x0011DD20
    Push(c, 0x831E14u);  // 006DA805 push 0x831E14
    c.ecx = c.esp + 0xCu;  // 006DA80A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006DA813);  // 006DA80E call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 006DA813 lea eax, [esp+0x08]
    Push(c, c.eax);  // 006DA817 push eax
    c.ecx = c.esp + 0x8u;  // 006DA818 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006DA81C push ecx
    Push(c, c.esi);  // 006DA81D push esi
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 006DA81E mov byte ptr [esp+0x20], 0x01
    CallAt(c, R32(0x9224D8u), 0x006DA829);  // 006DA823 call [0x009224D8]
    c.esp = c.esp + 0xCu;  // 006DA829 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 006DA82C lea ecx, [esp+0x08]
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 006DA830 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x006DA83A);  // 006DA835 call 0x0011D640
loc_006DA83A:
    c.ecx = c.esp + 0x4u;  // 006DA83A lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006DA83E mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DA84B);  // 006DA846 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 006DA84B mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 006DA84F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006DA856 pop esi
    c.esp = c.esp + 0x14u;  // 006DA857 add esp, 0x14
    return Ret(c);  // 006DA85A ret
}

// BroLvl_mons1_DetachM1FromRightHand (006DA860): calls the script interface's GScr_IsSentient, BroScr_PutGunInHand, the script interface's GScr_DetachEx ("xmodel/worldmodel_m1", "tag_weapon_right"); in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_DetachM1FromRightHand, 0x006070B0, of PIANLUPO) (the same code as BroLvl_mons1_DetachM1FromRightHand, 0x006DA860, of MONS1) (the same code as BroLvl_mons1_DetachM1FromRightHand, 0x006DA860, of MONS1)
void BroLvl_mons1_DetachM1FromRightHand(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006DA860 push 0xFFFFFFFF
    Push(c, 0x35FE16u);  // 006DA862 push 0x35FE16
    c.eax = R32(c.fs_base);  // 006DA867 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DA86D push eax
    W32(c.fs_base, c.esp);  // 006DA86E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006DA875 sub esp, 0x08
    Push(c, c.esi);  // 006DA878 push esi
    Push(c, 0x0u);  // 006DA879 push 0x00
    c.ecx = c.esp + 0x8u;  // 006DA87B lea ecx, [esp+0x08]
    CallAt(c, 0x0011D5D0, 0x006DA884);  // 006DA87F call 0x0011D5D0
    c.esi = R32(c.esp + 0x1Cu);  // 006DA884 mov esi, [esp+0x1C]
    Push(c, c.esi);  // 006DA888 push esi
    W32(c.esp + 0x18u, 0x0u);  // 006DA889 mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x922220u), 0x006DA897);  // 006DA891 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 006DA897 add esp, 0x04
    if (c.eax != 0) {  // 006DA89C jz 0x006DA8B7
        c.eax = 0x7151174u;  // 006DA89E mov eax, 0x7151174
        Push(c, c.eax);  // 006DA8A3 push eax
        Push(c, c.ecx);  // 006DA8A4 push ecx
        c.eax = c.esp;  // 006DA8A5 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 006DA8A7 mov [esp+0x10], esp
        W32(c.eax, c.esi);  // 006DA8AB mov [eax], esi
        CallAt(c, 0x001AD3F0, 0x006DA8B2);  // 006DA8AD call 0x001AD3F0
        c.esp = c.esp + 0x8u;  // 006DA8B2 add esp, 0x08
        goto loc_006DA8FC;  // 006DA8B5 jmp 0x006DA8FC
    }
    Push(c, 0x80E304u);  // 006DA8B7 push 0x80E304
    c.ecx = c.esp + 0x8u;  // 006DA8BC lea ecx, [esp+0x08]
    CallAt(c, 0x0011DD20, 0x006DA8C5);  // 006DA8C0 call 0x0011DD20
    Push(c, 0x831E14u);  // 006DA8C5 push 0x831E14
    c.ecx = c.esp + 0xCu;  // 006DA8CA lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006DA8D3);  // 006DA8CE call 0x0011EB50
    Push(c, 0x0u);  // 006DA8D3 push 0x00
    c.eax = c.esp + 0xCu;  // 006DA8D5 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006DA8D9 push eax
    c.ecx = c.esp + 0xCu;  // 006DA8DA lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006DA8DE push ecx
    Push(c, c.esi);  // 006DA8DF push esi
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 006DA8E0 mov byte ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9224D0u), 0x006DA8EB);  // 006DA8E5 call [0x009224D0]
    c.esp = c.esp + 0x10u;  // 006DA8EB add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006DA8EE lea ecx, [esp+0x08]
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 006DA8F2 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x006DA8FC);  // 006DA8F7 call 0x0011D640
loc_006DA8FC:
    c.ecx = c.esp + 0x4u;  // 006DA8FC lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006DA900 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DA90D);  // 006DA908 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 006DA90D mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 006DA911 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006DA918 pop esi
    c.esp = c.esp + 0x14u;  // 006DA919 add esp, 0x14
    return Ret(c);  // 006DA91C ret
}

// BroLvl_mons1_MuzzleFlashShot (006DB030): random checks (0x922188), the fx at tag_flash (0x92261C) and a shot from the tag's position (0x922B20, 0x922414, 0x922268); the texts tag_flash; calls ScriptString_FromText, ScriptString_Release, ScriptString_FromRep; the script interface's 0x922188, 0x92261C, 0x922B20, 0x922414, 0x922268; an SEH frame (the same code as BroLvl_tunisia_MuzzleFlashShot, 0x004B69F0, of TUNISIA)
void BroLvl_mons1_MuzzleFlashShot(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 006DB030 push 0xFFFFFFFF
    Push(c, 0x35FEACu);  // 006DB032 push 0x35FEAC
    c.eax = R32(c.fs_base);  // 006DB037 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DB03D push eax
    W32(c.fs_base, c.esp);  // 006DB03E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 006DB045 sub esp, 0x60
    Push(c, c.ebx);  // 006DB048 push ebx
    Push(c, c.esi);  // 006DB049 push esi
    Push(c, c.edi);  // 006DB04A push edi
    c.esi = R32(c.esp + 0x80u);  // 006DB04B mov esi, [esp+0x80]
    Push(c, 0x6730AE8u);  // 006DB052 push 0x6730AE8
    c.ebx = 0u;  // 006DB057 xor ebx, ebx
    Push(c, c.esi);  // 006DB059 push esi
    W32(c.esp + 0x7Cu, c.ebx);  // 006DB05A mov [esp+0x7C], ebx
    CallAt(c, R32(0x922188u), 0x006DB064);  // 006DB05E call [0x00922188]
    Push(c, 0xA79D83C5u);  // 006DB064 push 0xA79D83C5
    Push(c, c.esi);  // 006DB069 push esi
    CallAt(c, R32(0x922188u), 0x006DB070);  // 006DB06A call [0x00922188]
    LoadSS(c, 0, R32(0x922EB8u));  // 006DB070 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x98u);  // 006DB078 mov eax, [esp+0x98]
    c.esp = c.esp + 0x10u;  // 006DB07F add esp, 0x10
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006DB084 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006DB08A movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006DB090 movss [esp+0x20], xmm0
    if (ua != ub) {  // 006DB096 jz 0x006DB0DB
        c.eax = c.esp + 0x88u;  // 006DB098 lea eax, [esp+0x88]
        Push(c, c.eax);  // 006DB09F push eax
        c.ecx = c.esp + 0x28u;  // 006DB0A0 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 006DB0A4 push ecx
        Push(c, c.esi);  // 006DB0A5 push esi
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006DB0A6 movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006DB0AC movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006DB0B2 movss [esp+0x38], xmm0
        CallAt(c, R32(0x92261Cu), 0x006DB0BE);  // 006DB0B8 call [0x0092261C]
        c.edx = R32(c.esp + 0x30u);  // 006DB0BE mov edx, [esp+0x30]
        c.eax = R32(c.esp + 0x34u);  // 006DB0C2 mov eax, [esp+0x34]
        c.ecx = R32(c.esp + 0x38u);  // 006DB0C6 mov ecx, [esp+0x38]
        c.esp = c.esp + 0xCu;  // 006DB0CA add esp, 0x0C
        W32(c.esp + 0x18u, c.edx);  // 006DB0CD mov [esp+0x18], edx
        W32(c.esp + 0x1Cu, c.eax);  // 006DB0D1 mov [esp+0x1C], eax
        W32(c.esp + 0x20u, c.ecx);  // 006DB0D5 mov [esp+0x20], ecx
        goto loc_006DB14D;  // 006DB0D9 jmp 0x006DB14D
    }
    Push(c, 0x838A28u);  // 006DB0DB push 0x838A28
    c.ecx = c.esp + 0x84u;  // 006DB0E0 lea ecx, [esp+0x84]
    CallAt(c, 0x0011EB50, 0x006DB0EC);  // 006DB0E7 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 006DB0EC movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x80u;  // 006DB0F4 lea edx, [esp+0x80]
    Push(c, c.edx);  // 006DB0FB push edx
    c.eax = c.esp + 0x28u;  // 006DB0FC lea eax, [esp+0x28]
    Push(c, c.eax);  // 006DB100 push eax
    Push(c, c.esi);  // 006DB101 push esi
    W8(c.esp + 0x80u, uint8_t(0x1u));  // 006DB102 mov byte ptr [esp+0x80], 0x01
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006DB10A movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006DB110 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006DB116 movss [esp+0x38], xmm0
    CallAt(c, R32(0x92261Cu), 0x006DB122);  // 006DB11C call [0x0092261C]
    c.ecx = R32(c.esp + 0x30u);  // 006DB122 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 006DB126 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 006DB12A mov eax, [esp+0x38]
    W32(c.esp + 0x24u, c.ecx);  // 006DB12E mov [esp+0x24], ecx
    c.esp = c.esp + 0xCu;  // 006DB132 add esp, 0x0C
    c.ecx = c.esp + 0x80u;  // 006DB135 lea ecx, [esp+0x80]
    W32(c.esp + 0x1Cu, c.edx);  // 006DB13C mov [esp+0x1C], edx
    W32(c.esp + 0x20u, c.eax);  // 006DB140 mov [esp+0x20], eax
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 006DB144 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x006DB14D);  // 006DB148 call 0x0011D640
loc_006DB14D:
    LoadSS(c, 0, R32(0x922EB8u));  // 006DB14D movss xmm0, dword ptr [0x00922EB8]
    LoadSS(c, 1, R32(c.esp + 0x8Cu));  // 006DB155 movss xmm1, dword ptr [esp+0x8C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006DB161 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006DB165 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006DB16B movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006DB171 movss [esp+0x14], xmm0
    if (EvenParity(ua & ub)) goto loc_006DB1A1;  // 006DB177 jp 0x006DB1A1
    LoadSS(c, 1, R32(c.esp + 0x90u));  // 006DB179 movss xmm1, dword ptr [esp+0x90]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006DB185 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006DB1A1;  // 006DB189 jp 0x006DB1A1
    LoadSS(c, 1, R32(c.esp + 0x94u));  // 006DB18B movss xmm1, dword ptr [esp+0x94]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006DB197 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006DB233;  // 006DB19B jnp 0x006DB233
loc_006DB1A1:
    c.edi = R32(c.esp + 0x84u);  // 006DB1A1 mov edi, [esp+0x84]
    c.ecx = c.esp + 0x3Cu;  // 006DB1A8 lea ecx, [esp+0x3C]
    Push(c, c.edi);  // 006DB1AC push edi
    Push(c, c.ecx);  // 006DB1AD push ecx
    CallAt(c, R32(0x922B20u), 0x006DB1B4);  // 006DB1AE call [0x00922B20]
    c.edx = R32(c.eax);  // 006DB1B4 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006DB1B6 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 006DB1B9 mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x8u);  // 006DB1BD mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 006DB1C0 movss xmm2, dword ptr [esp+0x2C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x94u));  // 006DB1C6 addss xmm2, [esp+0x94]
    W32(c.esp + 0x30u, c.ecx);  // 006DB1CF mov [esp+0x30], ecx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 006DB1D3 movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x98u));  // 006DB1D9 addss xmm1, [esp+0x98]
    W32(c.esp + 0x34u, c.edx);  // 006DB1E2 mov [esp+0x34], edx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 006DB1E6 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x9Cu));  // 006DB1EC addss xmm0, [esp+0x9C]
    W32(c.esp + 0x94u, c.xmm[2].u[0]);  // 006DB1F5 movss [esp+0x94], xmm2
    c.eax = R32(c.esp + 0x94u);  // 006DB1FE mov eax, [esp+0x94]
    W32(c.esp + 0x98u, c.xmm[1].u[0]);  // 006DB205 movss [esp+0x98], xmm1
    c.ecx = R32(c.esp + 0x98u);  // 006DB20E mov ecx, [esp+0x98]
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 006DB215 movss [esp+0x9C], xmm0
    c.edx = R32(c.esp + 0x9Cu);  // 006DB21E mov edx, [esp+0x9C]
    W32(c.esp + 0x14u, c.eax);  // 006DB225 mov [esp+0x14], eax
    W32(c.esp + 0x18u, c.ecx);  // 006DB229 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 006DB22D mov [esp+0x1C], edx
    goto loc_006DB25D;  // 006DB231 jmp 0x006DB25D
loc_006DB233:
    c.edi = R32(c.esp + 0x84u);  // 006DB233 mov edi, [esp+0x84]
    c.eax = c.esp + 0x8Cu;  // 006DB23A lea eax, [esp+0x8C]
    Push(c, c.edi);  // 006DB241 push edi
    Push(c, c.eax);  // 006DB242 push eax
    CallAt(c, R32(0x922B20u), 0x006DB249);  // 006DB243 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006DB249 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 006DB24B mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 006DB24F mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 006DB252 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 006DB256 mov eax, [eax+0x08]
    W32(c.esp + 0x1Cu, c.eax);  // 006DB259 mov [esp+0x1C], eax
loc_006DB25D:
    LoadSS(c, 0, R32(0x922EB8u));  // 006DB25D movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x8u;  // 006DB265 add esp, 0x08
    Push(c, c.ebx);  // 006DB268 push ebx
    c.ecx = c.esp + 0x6Cu;  // 006DB269 lea ecx, [esp+0x6C]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006DB26D movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006DB273 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 006DB279 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.ebx);  // 006DB27F mov [esp+0x5C], ebx
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 006DB283 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 006DB289 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 006DB28F movss [esp+0x68], xmm0
    CallAt(c, 0x0011D5D0, 0x006DB29A);  // 006DB295 call 0x0011D5D0
    Push(c, c.esi);  // 006DB29A push esi
    Push(c, c.ebx);  // 006DB29B push ebx
    c.ecx = c.esp + 0x14u;  // 006DB29C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006DB2A0 push ecx
    c.edx = c.esp + 0x24u;  // 006DB2A1 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006DB2A5 push edx
    c.eax = c.esp + 0x58u;  // 006DB2A6 lea eax, [esp+0x58]
    Push(c, c.eax);  // 006DB2AA push eax
    W8(c.esp + 0x88u, uint8_t(0x2u));  // 006DB2AB mov byte ptr [esp+0x88], 0x02
    CallAt(c, R32(0x922414u), 0x006DB2B9);  // 006DB2B3 call [0x00922414]
    c.ecx = R32(c.esp + 0x60u);  // 006DB2B9 mov ecx, [esp+0x60]
    c.edx = R32(c.esp + 0x64u);  // 006DB2BD mov edx, [esp+0x64]
    c.eax = R32(c.esp + 0x68u);  // 006DB2C1 mov eax, [esp+0x68]
    W32(c.esp + 0x44u, c.ecx);  // 006DB2C5 mov [esp+0x44], ecx
    c.ecx = c.esp + 0x50u;  // 006DB2C9 lea ecx, [esp+0x50]
    Push(c, c.edi);  // 006DB2CD push edi
    Push(c, c.ecx);  // 006DB2CE push ecx
    W32(c.esp + 0x50u, c.edx);  // 006DB2CF mov [esp+0x50], edx
    W32(c.esp + 0x54u, c.eax);  // 006DB2D3 mov [esp+0x54], eax
    CallAt(c, R32(0x922B20u), 0x006DB2DD);  // 006DB2D7 call [0x00922B20]
    c.edx = R32(c.eax);  // 006DB2DD mov edx, [eax]
    W32(c.esp + 0xA8u, c.edx);  // 006DB2DF mov [esp+0xA8], edx
    c.ecx = R32(c.eax + 0x4u);  // 006DB2E6 mov ecx, [eax+0x04]
    W32(c.esp + 0xACu, c.ecx);  // 006DB2E9 mov [esp+0xAC], ecx
    c.edx = R32(c.eax + 0x8u);  // 006DB2F0 mov edx, [eax+0x08]
    c.eax = c.esp + 0xA8u;  // 006DB2F3 lea eax, [esp+0xA8]
    Push(c, c.eax);  // 006DB2FA push eax
    c.ecx = c.esp + 0x50u;  // 006DB2FB lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 006DB2FF push ecx
    W32(c.esp + 0xB8u, c.edx);  // 006DB300 mov [esp+0xB8], edx
    CallAt(c, R32(0x922268u), 0x006DB30D);  // 006DB307 call [0x00922268]
    x87_push(c, double(F(0x83EBF0u)));  // 006DB30D fld [0x0083EBF0]
    c.esi = R32(c.esp + 0xA0u);  // 006DB313 mov esi, [esp+0xA0]
    c.esp = c.esp + 0x24u;  // 006DB31A add esp, 0x24
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 006DB31D fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006DB31F fstp st0
    c.ecx = c.esp + 0x68u;  // 006DB321 lea ecx, [esp+0x68]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 006DB325 mov byte ptr [esp+0x74], bl
    if (da > db) {  // 006DB329 jbe 0x006DB330
        W8(c.esi, uint8_t(0x1u));  // 006DB32B mov byte ptr [esi], 0x01
        goto loc_006DB332;  // 006DB32E jmp 0x006DB332
    }
    W8(c.esi, uint8_t((c.ebx & 0xFF)));  // 006DB330 mov byte ptr [esi], bl
loc_006DB332:
    CallAt(c, 0x0011D640, 0x006DB337);  // 006DB332 call 0x0011D640
    c.ecx = c.esp + 0x88u;  // 006DB337 lea ecx, [esp+0x88]
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 006DB33E mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DB34B);  // 006DB346 call 0x0011D640
    c.ecx = R32(c.esp + 0x6Cu);  // 006DB34B mov ecx, [esp+0x6C]
    c.edi = Pop(c);  // 006DB34F pop edi
    c.eax = c.esi;  // 006DB350 mov eax, esi
    c.esi = Pop(c);  // 006DB352 pop esi
    W32(c.fs_base, c.ecx);  // 006DB353 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006DB35A pop ebx
    c.esp = c.esp + 0x6Cu;  // 006DB35B add esp, 0x6C
    return Ret(c);  // 006DB35E ret
}

// BroLvl_mons1_CallSlot922414 (006DEF50): a string made and 0x922414 called with it; calls ScriptString_FromRep, ScriptString_Release; the script interface's 0x922414; an SEH frame (the same code as BroLvl_kasspass_CallSlot922414, 0x004F2C10, of KASSPASS)
void BroLvl_mons1_CallSlot922414(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006DEF50 push 0xFFFFFFFF
    Push(c, 0x3602E3u);  // 006DEF52 push 0x3602E3
    c.eax = R32(c.fs_base);  // 006DEF57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DEF5D push eax
    W32(c.fs_base, c.esp);  // 006DEF5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 006DEF65 sub esp, 0x30
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 006DEF68 movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EEACu));  // 006DEF6E addss xmm0, [0x0083EEAC]
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 006DEF76 movss xmm1, dword ptr [esp+0x44]
    LoadSS(c, 2, R32(c.esp + 0x48u));  // 006DEF7C movss xmm2, dword ptr [esp+0x48]
    Push(c, c.esi);  // 006DEF82 push esi
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006DEF83 movss [esp+0x50], xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBECu);  // 006DEF89 subss xmm0, [0x0083EBEC]
    Push(c, c.edi);  // 006DEF91 push edi
    c.esi = 0u;  // 006DEF92 xor esi, esi
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006DEF94 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 006DEF9A movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 006DEFA2 push esi
    c.ecx = c.esp + 0x38u;  // 006DEFA3 lea ecx, [esp+0x38]
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 006DEFA7 movss [esp+0x50], xmm1
    W32(c.esp + 0x54u, c.xmm[2].u[0]);  // 006DEFAD movss [esp+0x54], xmm2
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 006DEFB3 movss [esp+0x0C], xmm1
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 006DEFB9 movss [esp+0x10], xmm2
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006DEFBF movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006DEFC5 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006DEFCB movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.esi);  // 006DEFD1 mov [esp+0x28], esi
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006DEFD5 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006DEFDB movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006DEFE1 movss [esp+0x34], xmm0
    CallAt(c, 0x0011D5D0, 0x006DEFEC);  // 006DEFE7 call 0x0011D5D0
    c.eax = R32(0x922E84u);  // 006DEFEC mov eax, [0x00922E84]
    Push(c, c.eax);  // 006DEFF1 push eax
    Push(c, c.esi);  // 006DEFF2 push esi
    c.ecx = c.esp + 0x10u;  // 006DEFF3 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006DEFF7 push ecx
    c.edx = c.esp + 0x58u;  // 006DEFF8 lea edx, [esp+0x58]
    Push(c, c.edx);  // 006DEFFC push edx
    c.eax = c.esp + 0x24u;  // 006DEFFD lea eax, [esp+0x24]
    Push(c, c.eax);  // 006DF001 push eax
    W32(c.esp + 0x54u, c.esi);  // 006DF002 mov [esp+0x54], esi
    CallAt(c, R32(0x922414u), 0x006DF00C);  // 006DF006 call [0x00922414]
    c.eax = R32(c.esp + 0x2Cu);  // 006DF00C mov eax, [esp+0x2C]
    c.esi = R32(c.esp + 0x5Cu);  // 006DF010 mov esi, [esp+0x5C]
    c.ecx = R32(c.esp + 0x30u);  // 006DF014 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 006DF018 mov edx, [esp+0x34]
    c.edi = c.esi;  // 006DF01C mov edi, esi
    W32(c.edi, c.eax);  // 006DF01E mov [edi], eax
    W32(c.edi + 0x4u, c.ecx);  // 006DF020 mov [edi+0x04], ecx
    W32(c.esp + 0x64u, c.ecx);  // 006DF023 mov [esp+0x64], ecx
    c.esp = c.esp + 0x14u;  // 006DF027 add esp, 0x14
    c.ecx = c.esp + 0x34u;  // 006DF02A lea ecx, [esp+0x34]
    W32(c.esp + 0x4Cu, c.eax);  // 006DF02E mov [esp+0x4C], eax
    W32(c.esp + 0x54u, c.edx);  // 006DF032 mov [esp+0x54], edx
    W32(c.edi + 0x8u, c.edx);  // 006DF036 mov [edi+0x08], edx
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 006DF039 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DF046);  // 006DF041 call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 006DF046 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 006DF04A pop edi
    c.eax = c.esi;  // 006DF04B mov eax, esi
    c.esi = Pop(c);  // 006DF04D pop esi
    W32(c.fs_base, c.ecx);  // 006DF04E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x3Cu;  // 006DF055 add esp, 0x3C
    return Ret(c);  // 006DF058 ret
}

// ScrField_fire_sound_IsDefined_MONS1 (006DFA30): calls ScrIface_Jump9E8, ScriptKeyTable_GetStringCopy, ScriptString_Release; the script interface's 0x922214 (the same code as ScrField_fire_sound_IsDefined_KASSPASS, 0x004F31B0, of KASSPASS)
void ScrField_fire_sound_IsDefined_MONS1(X86Context& c) {
    Push(c, c.ecx);  // 006DFA30 push ecx
    Push(c, c.edi);  // 006DFA31 push edi
    c.edi = R32(c.esp + 0xCu);  // 006DFA32 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 006DFA36 push edi
    CallAt(c, R32(0x922214u), 0x006DFA3D);  // 006DFA37 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006DFA3D add esp, 0x04
    if (c.eax != 0) {  // 006DFA42 jz 0x006DFA51
        Push(c, c.edi);  // 006DFA44 push edi
        CallAt(c, 0x0011DB20, 0x006DFA4A);  // 006DFA45 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006DFA4A add esp, 0x04
        if (c.eax != 0) goto loc_006DFA59;  // 006DFA4F jnz 0x006DFA59
    }
    W8(c.esi, uint8_t(0x0u));  // 006DFA51 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 006DFA54 mov eax, esi
    c.edi = Pop(c);  // 006DFA56 pop edi
    c.ecx = Pop(c);  // 006DFA57 pop ecx
    return Ret(c);  // 006DFA58 ret
loc_006DFA59:
    Push(c, 0x8DC89B75u);  // 006DFA59 push 0x8DC89B75
    c.ecx = c.esp + 0x8u;  // 006DFA5E lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006DFA62 push ecx
    c.ecx = c.eax;  // 006DFA63 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x006DFA6A);  // 006DFA65 call 0x0052BD10
    SetLow8(c.edx, (R32(c.eax) != 0x0u) ? 1u : 0u);  // 006DFA6D setnz dl
    c.ecx = c.esp + 0x4u;  // 006DFA70 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 006DFA74 mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x006DFA7B);  // 006DFA76 call 0x0011D640
    c.eax = c.esi;  // 006DFA7B mov eax, esi
    c.edi = Pop(c);  // 006DFA7D pop edi
    c.ecx = Pop(c);  // 006DFA7E pop ecx
    return Ret(c);  // 006DFA7F ret
}

// BroLvl_mons1_SetKeyField_BEE60 (006DFA80): a piece of FUN_004bed20 (+0x140); a key table field of the entity set (ScriptKeyTable_Find, KeyTable_Set); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as BroLvl_tunisia_SetKeyField_BEE60, 0x004BEE60, of TUNISIA)
void BroLvl_mons1_SetKeyField_BEE60(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006DFA80 mov eax, [esp+0x04]
    Push(c, c.esi);  // 006DFA84 push esi
    Push(c, c.eax);  // 006DFA85 push eax
    CallAt(c, 0x0011DB20, 0x006DFA8B);  // 006DFA86 call 0x0011DB20
    c.esi = c.eax;  // 006DFA8B mov esi, eax
    c.esp = c.esp + 0x4u;  // 006DFA8D add esp, 0x04
    if (c.esi == 0) {  // 006DFA92 jnz 0x006DFA99
        c.esi = 0x922E94u;  // 006DFA94 mov esi, 0x922E94
    }
    Push(c, 0xC17829FBu);  // 006DFA99 push 0xC17829FB
    c.ecx = c.esi;  // 006DFA9E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006DFAA5);  // 006DFAA0 call 0x0011DB70
    if (c.eax == 0) {  // 006DFAA7 jnz 0x006DFAB6
        Push(c, c.eax);  // 006DFAA9 push eax
        Push(c, 0xC17829FBu);  // 006DFAAA push 0xC17829FB
        c.ecx = c.esi;  // 006DFAAF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006DFAB6);  // 006DFAB1 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006DFAB6 pop esi
    return Ret(c);  // 006DFAB7 ret
}

// ScrField_hc17829fb_IsDefined_MONS1 (006DFAC0): calls ScrIface_Jump9E8, ScriptKeyTable_Find (the same code as ScrField_hc17829fb_IsDefined_PIANLUPO, 0x00612390, of PIANLUPO) (the same code as ScrField_hc17829fb_IsDefined_MONS1, 0x006DFAC0, of MONS1) (the same code as ScrField_hc17829fb_IsDefined_MONS1, 0x006DFAC0, of MONS1)
void ScrField_hc17829fb_IsDefined_MONS1(X86Context& c) {
    Push(c, c.edi);  // 006DFAC0 push edi
    c.edi = R32(c.esp + 0x8u);  // 006DFAC1 mov edi, [esp+0x08]
    Push(c, c.edi);  // 006DFAC5 push edi
    CallAt(c, R32(0x922214u), 0x006DFACC);  // 006DFAC6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006DFACC add esp, 0x04
    if (c.eax != 0) {  // 006DFAD1 jz 0x006DFAE0
        Push(c, c.edi);  // 006DFAD3 push edi
        CallAt(c, 0x0011DB20, 0x006DFAD9);  // 006DFAD4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006DFAD9 add esp, 0x04
        if (c.eax != 0) goto loc_006DFAE7;  // 006DFADE jnz 0x006DFAE7
    }
    W8(c.esi, uint8_t(0x0u));  // 006DFAE0 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 006DFAE3 mov eax, esi
    c.edi = Pop(c);  // 006DFAE5 pop edi
    return Ret(c);  // 006DFAE6 ret
loc_006DFAE7:
    Push(c, 0xC17829FBu);  // 006DFAE7 push 0xC17829FB
    c.ecx = c.eax;  // 006DFAEC mov ecx, eax
    CallAt(c, 0x0011DB70, 0x006DFAF3);  // 006DFAEE call 0x0011DB70
    if (c.eax != 0) {  // 006DFAF5 jz 0x006DFB07
        c.eax = R32(c.eax);  // 006DFAF7 mov eax, [eax]
        SetLow8(c.eax, (c.eax != 0xFEFEFEFEu) ? 1u : 0u);  // 006DFAFE setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 006DFB01 mov byte ptr [esi], al
        c.eax = c.esi;  // 006DFB03 mov eax, esi
        c.edi = Pop(c);  // 006DFB05 pop edi
        return Ret(c);  // 006DFB06 ret
    }
    c.eax = 0u;  // 006DFB07 xor eax, eax
    SetLow8(c.eax, (c.eax != 0xFEFEFEFEu) ? 1u : 0u);  // 006DFB0E setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 006DFB11 mov byte ptr [esi], al
    c.eax = c.esi;  // 006DFB13 mov eax, esi
    c.edi = Pop(c);  // 006DFB15 pop edi
    return Ret(c);  // 006DFB16 ret
}

// BroLvl_mons1_SetKeyField_BEE60_6DFB20 (006DFB20): a piece of FUN_004bed20 (+0x140); a key table field of the entity set (ScriptKeyTable_Find, KeyTable_Set); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as BroLvl_tunisia_SetKeyField_BEE60, 0x004BEE60, of TUNISIA)
void BroLvl_mons1_SetKeyField_BEE60_6DFB20(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006DFB20 mov eax, [esp+0x04]
    Push(c, c.esi);  // 006DFB24 push esi
    Push(c, c.eax);  // 006DFB25 push eax
    CallAt(c, 0x0011DB20, 0x006DFB2B);  // 006DFB26 call 0x0011DB20
    c.esi = c.eax;  // 006DFB2B mov esi, eax
    c.esp = c.esp + 0x4u;  // 006DFB2D add esp, 0x04
    if (c.esi == 0) {  // 006DFB32 jnz 0x006DFB39
        c.esi = 0x922E94u;  // 006DFB34 mov esi, 0x922E94
    }
    Push(c, 0x5EA40E0Eu);  // 006DFB39 push 0x5EA40E0E
    c.ecx = c.esi;  // 006DFB3E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006DFB45);  // 006DFB40 call 0x0011DB70
    if (c.eax == 0) {  // 006DFB47 jnz 0x006DFB56
        Push(c, c.eax);  // 006DFB49 push eax
        Push(c, 0x5EA40E0Eu);  // 006DFB4A push 0x5EA40E0E
        c.ecx = c.esi;  // 006DFB4F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006DFB56);  // 006DFB51 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006DFB56 pop esi
    return Ret(c);  // 006DFB57 ret
}

// BroLvl_mons1_SetKeyField_BEE60_6DFCE0 (006DFCE0): a piece of FUN_004bed20 (+0x140); a key table field of the entity set (ScriptKeyTable_Find, KeyTable_Set); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as BroLvl_tunisia_SetKeyField_BEE60, 0x004BEE60, of TUNISIA)
void BroLvl_mons1_SetKeyField_BEE60_6DFCE0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006DFCE0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 006DFCE4 push esi
    Push(c, c.eax);  // 006DFCE5 push eax
    CallAt(c, 0x0011DB20, 0x006DFCEB);  // 006DFCE6 call 0x0011DB20
    c.esi = c.eax;  // 006DFCEB mov esi, eax
    c.esp = c.esp + 0x4u;  // 006DFCED add esp, 0x04
    if (c.esi == 0) {  // 006DFCF2 jnz 0x006DFCF9
        c.esi = 0x922E94u;  // 006DFCF4 mov esi, 0x922E94
    }
    Push(c, 0x5C91D92Fu);  // 006DFCF9 push 0x5C91D92F
    c.ecx = c.esi;  // 006DFCFE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006DFD05);  // 006DFD00 call 0x0011DB70
    if (c.eax == 0) {  // 006DFD07 jnz 0x006DFD16
        Push(c, c.eax);  // 006DFD09 push eax
        Push(c, 0x5C91D92Fu);  // 006DFD0A push 0x5C91D92F
        c.ecx = c.esi;  // 006DFD0F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006DFD16);  // 006DFD11 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006DFD16 pop esi
    return Ret(c);  // 006DFD17 ret
}

// ScrField_hc17829fb_IsDefined_MONS1_6DFD20 (006DFD20): calls ScrIface_Jump9E8, ScriptKeyTable_Find (the same code as ScrField_hc17829fb_IsDefined_PIANLUPO, 0x00612390, of PIANLUPO) (the same code as ScrField_hc17829fb_IsDefined_MONS1, 0x006DFD20, of MONS1) (the same code as ScrField_hc17829fb_IsDefined_MONS1, 0x006DFAC0, of MONS1)
void ScrField_hc17829fb_IsDefined_MONS1_6DFD20(X86Context& c) {
    Push(c, c.edi);  // 006DFD20 push edi
    c.edi = R32(c.esp + 0x8u);  // 006DFD21 mov edi, [esp+0x08]
    Push(c, c.edi);  // 006DFD25 push edi
    CallAt(c, R32(0x922214u), 0x006DFD2C);  // 006DFD26 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006DFD2C add esp, 0x04
    if (c.eax != 0) {  // 006DFD31 jz 0x006DFD40
        Push(c, c.edi);  // 006DFD33 push edi
        CallAt(c, 0x0011DB20, 0x006DFD39);  // 006DFD34 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006DFD39 add esp, 0x04
        if (c.eax != 0) goto loc_006DFD47;  // 006DFD3E jnz 0x006DFD47
    }
    W8(c.esi, uint8_t(0x0u));  // 006DFD40 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 006DFD43 mov eax, esi
    c.edi = Pop(c);  // 006DFD45 pop edi
    return Ret(c);  // 006DFD46 ret
loc_006DFD47:
    Push(c, 0x5C91D92Fu);  // 006DFD47 push 0x5C91D92F
    c.ecx = c.eax;  // 006DFD4C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x006DFD53);  // 006DFD4E call 0x0011DB70
    if (c.eax != 0) {  // 006DFD55 jz 0x006DFD67
        c.eax = R32(c.eax);  // 006DFD57 mov eax, [eax]
        SetLow8(c.eax, (c.eax != 0xFEFEFEFEu) ? 1u : 0u);  // 006DFD5E setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 006DFD61 mov byte ptr [esi], al
        c.eax = c.esi;  // 006DFD63 mov eax, esi
        c.edi = Pop(c);  // 006DFD65 pop edi
        return Ret(c);  // 006DFD66 ret
    }
    c.eax = 0u;  // 006DFD67 xor eax, eax
    SetLow8(c.eax, (c.eax != 0xFEFEFEFEu) ? 1u : 0u);  // 006DFD6E setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 006DFD71 mov byte ptr [esi], al
    c.eax = c.esi;  // 006DFD73 mov eax, esi
    c.edi = Pop(c);  // 006DFD75 pop edi
    return Ret(c);  // 006DFD76 ret
}

// ScrField_hefb05f93_MONS1 (006DFD80): the entity's key table field 0x5F27F1A7 set; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as ScrField_hefb05f93_TUNISIA, 0x004BABD0, of TUNISIA)
void ScrField_hefb05f93_MONS1(X86Context& c) {
    Push(c, c.ecx);  // 006DFD80 push ecx
    c.eax = R32(c.esp + 0x8u);  // 006DFD81 mov eax, [esp+0x08]
    Push(c, c.esi);  // 006DFD85 push esi
    Push(c, c.eax);  // 006DFD86 push eax
    CallAt(c, 0x0011DB20, 0x006DFD8C);  // 006DFD87 call 0x0011DB20
    c.esi = c.eax;  // 006DFD8C mov esi, eax
    c.esp = c.esp + 0x4u;  // 006DFD8E add esp, 0x04
    if (c.esi == 0) {  // 006DFD93 jnz 0x006DFD9A
        c.esi = 0x922E94u;  // 006DFD95 mov esi, 0x922E94
    }
    Push(c, 0x5F27F1A7u);  // 006DFD9A push 0x5F27F1A7
    c.ecx = c.esi;  // 006DFD9F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006DFDA6);  // 006DFDA1 call 0x0011DB70
    if (c.eax == 0) {  // 006DFDA8 jnz 0x006DFDC9
        LoadSS(c, 0, R32(0x922EACu));  // 006DFDAA movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 006DFDB2 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 006DFDB8 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 006DFDBC push ecx
        Push(c, 0x5F27F1A7u);  // 006DFDBD push 0x5F27F1A7
        c.ecx = c.esi;  // 006DFDC2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006DFDC9);  // 006DFDC4 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006DFDC9 pop esi
    c.ecx = Pop(c);  // 006DFDCA pop ecx
    return Ret(c);  // 006DFDCB ret
}

// ScrField_fire_sound_IsDefined_MONS1_6DFF00 (006DFF00): calls ScrIface_Jump9E8, ScriptKeyTable_GetStringCopy, ScriptString_Release; the script interface's 0x922214 (the same code as ScrField_fire_sound_IsDefined_KASSPASS, 0x004F31B0, of KASSPASS)
void ScrField_fire_sound_IsDefined_MONS1_6DFF00(X86Context& c) {
    Push(c, c.ecx);  // 006DFF00 push ecx
    Push(c, c.edi);  // 006DFF01 push edi
    c.edi = R32(c.esp + 0xCu);  // 006DFF02 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 006DFF06 push edi
    CallAt(c, R32(0x922214u), 0x006DFF0D);  // 006DFF07 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006DFF0D add esp, 0x04
    if (c.eax != 0) {  // 006DFF12 jz 0x006DFF21
        Push(c, c.edi);  // 006DFF14 push edi
        CallAt(c, 0x0011DB20, 0x006DFF1A);  // 006DFF15 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006DFF1A add esp, 0x04
        if (c.eax != 0) goto loc_006DFF29;  // 006DFF1F jnz 0x006DFF29
    }
    W8(c.esi, uint8_t(0x0u));  // 006DFF21 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 006DFF24 mov eax, esi
    c.edi = Pop(c);  // 006DFF26 pop edi
    c.ecx = Pop(c);  // 006DFF27 pop ecx
    return Ret(c);  // 006DFF28 ret
loc_006DFF29:
    Push(c, 0xB8847B26u);  // 006DFF29 push 0xB8847B26
    c.ecx = c.esp + 0x8u;  // 006DFF2E lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006DFF32 push ecx
    c.ecx = c.eax;  // 006DFF33 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x006DFF3A);  // 006DFF35 call 0x0052BD10
    SetLow8(c.edx, (R32(c.eax) != 0x0u) ? 1u : 0u);  // 006DFF3D setnz dl
    c.ecx = c.esp + 0x4u;  // 006DFF40 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 006DFF44 mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x006DFF4B);  // 006DFF46 call 0x0011D640
    c.eax = c.esi;  // 006DFF4B mov eax, esi
    c.edi = Pop(c);  // 006DFF4D pop edi
    c.ecx = Pop(c);  // 006DFF4E pop ecx
    return Ret(c);  // 006DFF4F ret
}

// BroLvl_mons1_SetKeyField_BEE60_6DFF50 (006DFF50): a piece of FUN_004bed20 (+0x140); a key table field of the entity set (ScriptKeyTable_Find, KeyTable_Set); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as BroLvl_tunisia_SetKeyField_BEE60, 0x004BEE60, of TUNISIA)
void BroLvl_mons1_SetKeyField_BEE60_6DFF50(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006DFF50 mov eax, [esp+0x04]
    Push(c, c.esi);  // 006DFF54 push esi
    Push(c, c.eax);  // 006DFF55 push eax
    CallAt(c, 0x0011DB20, 0x006DFF5B);  // 006DFF56 call 0x0011DB20
    c.esi = c.eax;  // 006DFF5B mov esi, eax
    c.esp = c.esp + 0x4u;  // 006DFF5D add esp, 0x04
    if (c.esi == 0) {  // 006DFF62 jnz 0x006DFF69
        c.esi = 0x922E94u;  // 006DFF64 mov esi, 0x922E94
    }
    Push(c, 0x4FCF92F3u);  // 006DFF69 push 0x4FCF92F3
    c.ecx = c.esi;  // 006DFF6E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006DFF75);  // 006DFF70 call 0x0011DB70
    if (c.eax == 0) {  // 006DFF77 jnz 0x006DFF86
        Push(c, c.eax);  // 006DFF79 push eax
        Push(c, 0x4FCF92F3u);  // 006DFF7A push 0x4FCF92F3
        c.ecx = c.esi;  // 006DFF7F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006DFF86);  // 006DFF81 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006DFF86 pop esi
    return Ret(c);  // 006DFF87 ret
}

// ScrField_hefb05f93_MONS1_6E01B0 (006E01B0): the entity's key table field 0x79C08CA6 set; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as ScrField_hefb05f93_TUNISIA, 0x004BABD0, of TUNISIA)
void ScrField_hefb05f93_MONS1_6E01B0(X86Context& c) {
    Push(c, c.ecx);  // 006E01B0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 006E01B1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 006E01B5 push esi
    Push(c, c.eax);  // 006E01B6 push eax
    CallAt(c, 0x0011DB20, 0x006E01BC);  // 006E01B7 call 0x0011DB20
    c.esi = c.eax;  // 006E01BC mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E01BE add esp, 0x04
    if (c.esi == 0) {  // 006E01C3 jnz 0x006E01CA
        c.esi = 0x922E94u;  // 006E01C5 mov esi, 0x922E94
    }
    Push(c, 0x79C08CA6u);  // 006E01CA push 0x79C08CA6
    c.ecx = c.esi;  // 006E01CF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E01D6);  // 006E01D1 call 0x0011DB70
    if (c.eax == 0) {  // 006E01D8 jnz 0x006E01F9
        LoadSS(c, 0, R32(0x922EACu));  // 006E01DA movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 006E01E2 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 006E01E8 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 006E01EC push ecx
        Push(c, 0x79C08CA6u);  // 006E01ED push 0x79C08CA6
        c.ecx = c.esi;  // 006E01F2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006E01F9);  // 006E01F4 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006E01F9 pop esi
    c.ecx = Pop(c);  // 006E01FA pop ecx
    return Ret(c);  // 006E01FB ret
}

// BroLvl_mons1_SetKeyField_BEE60_6E0200 (006E0200): a piece of FUN_004bed20 (+0x140); a key table field of the entity set (ScriptKeyTable_Find, KeyTable_Set); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as BroLvl_tunisia_SetKeyField_BEE60, 0x004BEE60, of TUNISIA)
void BroLvl_mons1_SetKeyField_BEE60_6E0200(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006E0200 mov eax, [esp+0x04]
    Push(c, c.esi);  // 006E0204 push esi
    Push(c, c.eax);  // 006E0205 push eax
    CallAt(c, 0x0011DB20, 0x006E020B);  // 006E0206 call 0x0011DB20
    c.esi = c.eax;  // 006E020B mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E020D add esp, 0x04
    if (c.esi == 0) {  // 006E0212 jnz 0x006E0219
        c.esi = 0x922E94u;  // 006E0214 mov esi, 0x922E94
    }
    Push(c, 0xB8B83CDCu);  // 006E0219 push 0xB8B83CDC
    c.ecx = c.esi;  // 006E021E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E0225);  // 006E0220 call 0x0011DB70
    if (c.eax == 0) {  // 006E0227 jnz 0x006E0236
        Push(c, c.eax);  // 006E0229 push eax
        Push(c, 0xB8B83CDCu);  // 006E022A push 0xB8B83CDC
        c.ecx = c.esi;  // 006E022F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006E0236);  // 006E0231 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006E0236 pop esi
    return Ret(c);  // 006E0237 ret
}

// ScrField_hefb05f93_MONS1_6E0280 (006E0280): the entity's key table field 0x9EA0B5F9 set; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as ScrField_hefb05f93_TUNISIA, 0x004BABD0, of TUNISIA)
void ScrField_hefb05f93_MONS1_6E0280(X86Context& c) {
    Push(c, c.ecx);  // 006E0280 push ecx
    c.eax = R32(c.esp + 0x8u);  // 006E0281 mov eax, [esp+0x08]
    Push(c, c.esi);  // 006E0285 push esi
    Push(c, c.eax);  // 006E0286 push eax
    CallAt(c, 0x0011DB20, 0x006E028C);  // 006E0287 call 0x0011DB20
    c.esi = c.eax;  // 006E028C mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E028E add esp, 0x04
    if (c.esi == 0) {  // 006E0293 jnz 0x006E029A
        c.esi = 0x922E94u;  // 006E0295 mov esi, 0x922E94
    }
    Push(c, 0x9EA0B5F9u);  // 006E029A push 0x9EA0B5F9
    c.ecx = c.esi;  // 006E029F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E02A6);  // 006E02A1 call 0x0011DB70
    if (c.eax == 0) {  // 006E02A8 jnz 0x006E02C9
        LoadSS(c, 0, R32(0x922EACu));  // 006E02AA movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 006E02B2 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 006E02B8 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 006E02BC push ecx
        Push(c, 0x9EA0B5F9u);  // 006E02BD push 0x9EA0B5F9
        c.ecx = c.esi;  // 006E02C2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006E02C9);  // 006E02C4 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006E02C9 pop esi
    c.ecx = Pop(c);  // 006E02CA pop ecx
    return Ret(c);  // 006E02CB ret
}

// BroLvl_mons1_SetKeyField_BEE60_6E0460 (006E0460): a piece of FUN_004bed20 (+0x140); a key table field of the entity set (ScriptKeyTable_Find, KeyTable_Set); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as BroLvl_tunisia_SetKeyField_BEE60, 0x004BEE60, of TUNISIA)
void BroLvl_mons1_SetKeyField_BEE60_6E0460(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006E0460 mov eax, [esp+0x04]
    Push(c, c.esi);  // 006E0464 push esi
    Push(c, c.eax);  // 006E0465 push eax
    CallAt(c, 0x0011DB20, 0x006E046B);  // 006E0466 call 0x0011DB20
    c.esi = c.eax;  // 006E046B mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E046D add esp, 0x04
    if (c.esi == 0) {  // 006E0472 jnz 0x006E0479
        c.esi = 0x922E94u;  // 006E0474 mov esi, 0x922E94
    }
    Push(c, 0xA587F48Au);  // 006E0479 push 0xA587F48A
    c.ecx = c.esi;  // 006E047E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E0485);  // 006E0480 call 0x0011DB70
    if (c.eax == 0) {  // 006E0487 jnz 0x006E0496
        Push(c, c.eax);  // 006E0489 push eax
        Push(c, 0xA587F48Au);  // 006E048A push 0xA587F48A
        c.ecx = c.esi;  // 006E048F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006E0496);  // 006E0491 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006E0496 pop esi
    return Ret(c);  // 006E0497 ret
}

// ScrField_fire_sound_IsDefined_MONS1_6E0580 (006E0580): calls ScrIface_Jump9E8, ScriptKeyTable_GetStringCopy, ScriptString_Release; the script interface's 0x922214 (the same code as ScrField_fire_sound_IsDefined_KASSPASS, 0x004F31B0, of KASSPASS)
void ScrField_fire_sound_IsDefined_MONS1_6E0580(X86Context& c) {
    Push(c, c.ecx);  // 006E0580 push ecx
    Push(c, c.edi);  // 006E0581 push edi
    c.edi = R32(c.esp + 0xCu);  // 006E0582 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 006E0586 push edi
    CallAt(c, R32(0x922214u), 0x006E058D);  // 006E0587 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E058D add esp, 0x04
    if (c.eax != 0) {  // 006E0592 jz 0x006E05A1
        Push(c, c.edi);  // 006E0594 push edi
        CallAt(c, 0x0011DB20, 0x006E059A);  // 006E0595 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006E059A add esp, 0x04
        if (c.eax != 0) goto loc_006E05A9;  // 006E059F jnz 0x006E05A9
    }
    W8(c.esi, uint8_t(0x0u));  // 006E05A1 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 006E05A4 mov eax, esi
    c.edi = Pop(c);  // 006E05A6 pop edi
    c.ecx = Pop(c);  // 006E05A7 pop ecx
    return Ret(c);  // 006E05A8 ret
loc_006E05A9:
    Push(c, 0x4CDB7271u);  // 006E05A9 push 0x4CDB7271
    c.ecx = c.esp + 0x8u;  // 006E05AE lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006E05B2 push ecx
    c.ecx = c.eax;  // 006E05B3 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x006E05BA);  // 006E05B5 call 0x0052BD10
    SetLow8(c.edx, (R32(c.eax) != 0x0u) ? 1u : 0u);  // 006E05BD setnz dl
    c.ecx = c.esp + 0x4u;  // 006E05C0 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 006E05C4 mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x006E05CB);  // 006E05C6 call 0x0011D640
    c.eax = c.esi;  // 006E05CB mov eax, esi
    c.edi = Pop(c);  // 006E05CD pop edi
    c.ecx = Pop(c);  // 006E05CE pop ecx
    return Ret(c);  // 006E05CF ret
}

// ScrField_fire_sound_IsDefined_MONS1_6E0870 (006E0870): calls ScrIface_Jump9E8, ScriptKeyTable_GetStringCopy, ScriptString_Release; the script interface's 0x922214 (the same code as ScrField_fire_sound_IsDefined_KASSPASS, 0x004F31B0, of KASSPASS)
void ScrField_fire_sound_IsDefined_MONS1_6E0870(X86Context& c) {
    Push(c, c.ecx);  // 006E0870 push ecx
    Push(c, c.edi);  // 006E0871 push edi
    c.edi = R32(c.esp + 0xCu);  // 006E0872 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 006E0876 push edi
    CallAt(c, R32(0x922214u), 0x006E087D);  // 006E0877 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E087D add esp, 0x04
    if (c.eax != 0) {  // 006E0882 jz 0x006E0891
        Push(c, c.edi);  // 006E0884 push edi
        CallAt(c, 0x0011DB20, 0x006E088A);  // 006E0885 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006E088A add esp, 0x04
        if (c.eax != 0) goto loc_006E0899;  // 006E088F jnz 0x006E0899
    }
    W8(c.esi, uint8_t(0x0u));  // 006E0891 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 006E0894 mov eax, esi
    c.edi = Pop(c);  // 006E0896 pop edi
    c.ecx = Pop(c);  // 006E0897 pop ecx
    return Ret(c);  // 006E0898 ret
loc_006E0899:
    Push(c, 0x9FCB880Fu);  // 006E0899 push 0x9FCB880F
    c.ecx = c.esp + 0x8u;  // 006E089E lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006E08A2 push ecx
    c.ecx = c.eax;  // 006E08A3 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x006E08AA);  // 006E08A5 call 0x0052BD10
    SetLow8(c.edx, (R32(c.eax) != 0x0u) ? 1u : 0u);  // 006E08AD setnz dl
    c.ecx = c.esp + 0x4u;  // 006E08B0 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 006E08B4 mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x006E08BB);  // 006E08B6 call 0x0011D640
    c.eax = c.esi;  // 006E08BB mov eax, esi
    c.edi = Pop(c);  // 006E08BD pop edi
    c.ecx = Pop(c);  // 006E08BE pop ecx
    return Ret(c);  // 006E08BF ret
}

// ScrField_hefb05f93_MONS1_6E0910 (006E0910): the entity's key table field 0x20D326C6 set; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as ScrField_hefb05f93_TUNISIA, 0x004BABD0, of TUNISIA)
void ScrField_hefb05f93_MONS1_6E0910(X86Context& c) {
    Push(c, c.ecx);  // 006E0910 push ecx
    c.eax = R32(c.esp + 0x8u);  // 006E0911 mov eax, [esp+0x08]
    Push(c, c.esi);  // 006E0915 push esi
    Push(c, c.eax);  // 006E0916 push eax
    CallAt(c, 0x0011DB20, 0x006E091C);  // 006E0917 call 0x0011DB20
    c.esi = c.eax;  // 006E091C mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E091E add esp, 0x04
    if (c.esi == 0) {  // 006E0923 jnz 0x006E092A
        c.esi = 0x922E94u;  // 006E0925 mov esi, 0x922E94
    }
    Push(c, 0x20D326C6u);  // 006E092A push 0x20D326C6
    c.ecx = c.esi;  // 006E092F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E0936);  // 006E0931 call 0x0011DB70
    if (c.eax == 0) {  // 006E0938 jnz 0x006E0959
        LoadSS(c, 0, R32(0x922EACu));  // 006E093A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 006E0942 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 006E0948 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 006E094C push ecx
        Push(c, 0x20D326C6u);  // 006E094D push 0x20D326C6
        c.ecx = c.esi;  // 006E0952 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006E0959);  // 006E0954 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006E0959 pop esi
    c.ecx = Pop(c);  // 006E095A pop ecx
    return Ret(c);  // 006E095B ret
}

// BroLvl_mons1_SetKeyFieldAndNotify (006E2E50): a key table field set, 0x9221A4 and 0x9228D0 called; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set; the script interface's 0x9221A4, 0x9228D0 (the same code as BroLvl_tunisia_SetKeyFieldAndNotify, 0x004BE820, of TUNISIA)
void BroLvl_mons1_SetKeyFieldAndNotify(X86Context& c) {
    Push(c, c.esi);  // 006E2E50 push esi
    c.esi = R32(c.esp + 0x8u);  // 006E2E51 mov esi, [esp+0x08]
    Push(c, 0xA79D83C5u);  // 006E2E55 push 0xA79D83C5
    Push(c, c.esi);  // 006E2E5A push esi
    CallAt(c, R32(0x9221A4u), 0x006E2E61);  // 006E2E5B call [0x009221A4]
    Push(c, c.esi);  // 006E2E61 push esi
    CallAt(c, R32(0x9228D0u), 0x006E2E68);  // 006E2E62 call [0x009228D0]
    Push(c, c.esi);  // 006E2E68 push esi
    CallAt(c, 0x0011DB20, 0x006E2E6E);  // 006E2E69 call 0x0011DB20
    c.esi = c.eax;  // 006E2E6E mov esi, eax
    c.esp = c.esp + 0x10u;  // 006E2E70 add esp, 0x10
    if (c.esi == 0) {  // 006E2E75 jnz 0x006E2E7C
        c.esi = 0x922E94u;  // 006E2E77 mov esi, 0x922E94
    }
    Push(c, 0xED4F70C4u);  // 006E2E7C push 0xED4F70C4
    c.ecx = c.esi;  // 006E2E81 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E2E88);  // 006E2E83 call 0x0011DB70
    if (c.eax == 0) {  // 006E2E8A jnz 0x006E2EA6
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 006E2E8C mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x8u, uint8_t((c.eax & 0xFF)));  // 006E2E91 mov byte ptr [esp+0x08], al
        c.ecx = R32(c.esp + 0x8u);  // 006E2E95 mov ecx, [esp+0x08]
        Push(c, c.ecx);  // 006E2E99 push ecx
        Push(c, 0xED4F70C4u);  // 006E2E9A push 0xED4F70C4
        c.ecx = c.esi;  // 006E2E9F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006E2EA6);  // 006E2EA1 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x1u));  // 006E2EA6 mov byte ptr [eax], 0x01
    c.esi = Pop(c);  // 006E2EA9 pop esi
    return Ret(c);  // 006E2EAA ret
}

// BroLvl_mons1_SetKeyField_BEE60_6E5AF0 (006E5AF0): a piece of FUN_004bed20 (+0x140); a key table field of the entity set (ScriptKeyTable_Find, KeyTable_Set); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as BroLvl_tunisia_SetKeyField_BEE60, 0x004BEE60, of TUNISIA)
void BroLvl_mons1_SetKeyField_BEE60_6E5AF0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006E5AF0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 006E5AF4 push esi
    Push(c, c.eax);  // 006E5AF5 push eax
    CallAt(c, 0x0011DB20, 0x006E5AFB);  // 006E5AF6 call 0x0011DB20
    c.esi = c.eax;  // 006E5AFB mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E5AFD add esp, 0x04
    if (c.esi == 0) {  // 006E5B02 jnz 0x006E5B09
        c.esi = 0x922E94u;  // 006E5B04 mov esi, 0x922E94
    }
    Push(c, 0x9AF3E4C4u);  // 006E5B09 push 0x9AF3E4C4
    c.ecx = c.esi;  // 006E5B0E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E5B15);  // 006E5B10 call 0x0011DB70
    if (c.eax == 0) {  // 006E5B17 jnz 0x006E5B26
        Push(c, c.eax);  // 006E5B19 push eax
        Push(c, 0x9AF3E4C4u);  // 006E5B1A push 0x9AF3E4C4
        c.ecx = c.esi;  // 006E5B1F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006E5B26);  // 006E5B21 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006E5B26 pop esi
    return Ret(c);  // 006E5B27 ret
}

// BroLvl_mons1_SetKeyField_BEE60_6E5B30 (006E5B30): a piece of FUN_004bed20 (+0x140); a key table field of the entity set (ScriptKeyTable_Find, KeyTable_Set); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as BroLvl_tunisia_SetKeyField_BEE60, 0x004BEE60, of TUNISIA)
void BroLvl_mons1_SetKeyField_BEE60_6E5B30(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006E5B30 mov eax, [esp+0x04]
    Push(c, c.esi);  // 006E5B34 push esi
    Push(c, c.eax);  // 006E5B35 push eax
    CallAt(c, 0x0011DB20, 0x006E5B3B);  // 006E5B36 call 0x0011DB20
    c.esi = c.eax;  // 006E5B3B mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E5B3D add esp, 0x04
    if (c.esi == 0) {  // 006E5B42 jnz 0x006E5B49
        c.esi = 0x922E94u;  // 006E5B44 mov esi, 0x922E94
    }
    Push(c, 0xB7C14635u);  // 006E5B49 push 0xB7C14635
    c.ecx = c.esi;  // 006E5B4E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E5B55);  // 006E5B50 call 0x0011DB70
    if (c.eax == 0) {  // 006E5B57 jnz 0x006E5B66
        Push(c, c.eax);  // 006E5B59 push eax
        Push(c, 0xB7C14635u);  // 006E5B5A push 0xB7C14635
        c.ecx = c.esi;  // 006E5B5F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006E5B66);  // 006E5B61 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006E5B66 pop esi
    return Ret(c);  // 006E5B67 ret
}

// BroLvl_mons1_RegisterQuad50Anims_70EED0 (0070EED0): calls StringMap_Index_PROLOGUE_461120 ("piano_lupo_quad50"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2 (the same code as BroLvl_pianlupo_RegisterQuad50Anims, 0x006530D0, of PIANLUPO) (the same code as BroLvl_pianlupo_RegisterQuad50Anims, 0x0070EED0, of PIANLUPO) (the same code as BroLvl_pianlupo_RegisterQuad50Anims, 0x00653180, of PIANLUPO)
void BroLvl_mons1_RegisterQuad50Anims_70EED0(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 0070EED0 sub esp, 0x10
    c.ecx = R32(0x921FDCu);  // 0070EED3 mov ecx, [0x00921FDC]
    Push(c, c.esi);  // 0070EED9 push esi
    Push(c, 0x8134B8u);  // 0070EEDA push 0x8134B8
    c.eax = c.esp + 0x8u;  // 0070EEDF lea eax, [esp+0x08]
    c.esi = 0x5E2412D7u;  // 0070EEE3 mov esi, 0x5E2412D7
    Push(c, c.eax);  // 0070EEE8 push eax
    c.ecx = c.ecx + 0x238u;  // 0070EEE9 add ecx, 0x238
    W32(c.esp + 0xCu, c.esi);  // 0070EEEF mov [esp+0x0C], esi
    CallAt(c, 0x00461120, 0x0070EEF8);  // 0070EEF3 call 0x00461120
    c.ecx = c.eax;  // 0070EEF8 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0070EEFF);  // 0070EEFA call 0x0011DD20
    c.ecx = c.esp + 0x4u;  // 0070EEFF lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0070EF03 push ecx
    c.ecx = R32(0x921FDCu);  // 0070EF04 mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x19Cu;  // 0070EF0A add ecx, 0x19C
    W32(c.esp + 0x10u, 0x32AA25u);  // 0070EF10 mov dword ptr [esp+0x10], 0x32AA25
    W32(c.esp + 0x8u, c.esi);  // 0070EF18 mov [esp+0x08], esi
    CallAt(c, 0x004641E0, 0x0070EF21);  // 0070EF1C call 0x004641E0
    c.esi = c.eax;  // 0070EF21 mov esi, eax
    c.edx = c.esp + 0xCu;  // 0070EF23 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0070EF27 push edx
    c.eax = c.esp + 0x8u;  // 0070EF28 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0070EF2C push eax
    c.ecx = c.esi;  // 0070EF2D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070EF34);  // 0070EF2F call 0x0045E6D0
    c.eax = R32(c.esp + 0x4u);  // 0070EF34 mov eax, [esp+0x04]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070EF3B jnz 0x0070EF6E
        c.ecx = c.esp + 0xCu;  // 0070EF3D lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0070EF41 push ecx
        c.edx = c.esp + 0x8u;  // 0070EF42 lea edx, [esp+0x08]
        Push(c, c.edx);  // 0070EF46 push edx
        c.ecx = c.esi;  // 0070EF47 mov ecx, esi
        W32(c.esp + 0x14u, 0x32AA25u);  // 0070EF49 mov dword ptr [esp+0x14], 0x32AA25
        W32(c.esp + 0x18u, 0x0u);  // 0070EF51 mov dword ptr [esp+0x18], 0x00
        CallAt(c, 0x004608A0, 0x0070EF5E);  // 0070EF59 call 0x004608A0
        c.eax = R32(c.eax);  // 0070EF5E mov eax, [eax]
        c.ecx = R32(0x8CC218u);  // 0070EF60 mov ecx, [0x008CC218]
        W32(c.eax + 0xCu, c.ecx);  // 0070EF66 mov [eax+0x0C], ecx
        c.esi = Pop(c);  // 0070EF69 pop esi
        c.esp = c.esp + 0x10u;  // 0070EF6A add esp, 0x10
        return Ret(c);  // 0070EF6D ret
    }
    c.edx = R32(0x8CC218u);  // 0070EF6E mov edx, [0x008CC218]
    W32(c.eax + 0xCu, c.edx);  // 0070EF74 mov [eax+0x0C], edx
    c.esi = Pop(c);  // 0070EF77 pop esi
    c.esp = c.esp + 0x10u;  // 0070EF78 add esp, 0x10
    return Ret(c);  // 0070EF7B ret
}

// BroLvl_mons1_RegisterQuad50Anims_70EF80 (0070EF80): calls StringMap_Index_PROLOGUE_461120 ("piano_lupo_quad50"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2 (the same code as BroLvl_pianlupo_RegisterQuad50Anims, 0x006530D0, of PIANLUPO) (the same code as BroLvl_pianlupo_RegisterQuad50Anims, 0x0070EF80, of PIANLUPO) (the same code as BroLvl_pianlupo_RegisterQuad50Anims, 0x00653180, of PIANLUPO)
void BroLvl_mons1_RegisterQuad50Anims_70EF80(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 0070EF80 sub esp, 0x10
    c.ecx = R32(0x921FDCu);  // 0070EF83 mov ecx, [0x00921FDC]
    Push(c, c.esi);  // 0070EF89 push esi
    Push(c, 0x81A270u);  // 0070EF8A push 0x81A270
    c.eax = c.esp + 0x8u;  // 0070EF8F lea eax, [esp+0x08]
    c.esi = 0x74645E4u;  // 0070EF93 mov esi, 0x74645E4
    Push(c, c.eax);  // 0070EF98 push eax
    c.ecx = c.ecx + 0x238u;  // 0070EF99 add ecx, 0x238
    W32(c.esp + 0xCu, c.esi);  // 0070EF9F mov [esp+0x0C], esi
    CallAt(c, 0x00461120, 0x0070EFA8);  // 0070EFA3 call 0x00461120
    c.ecx = c.eax;  // 0070EFA8 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0070EFAF);  // 0070EFAA call 0x0011DD20
    c.ecx = c.esp + 0x4u;  // 0070EFAF lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0070EFB3 push ecx
    c.ecx = R32(0x921FDCu);  // 0070EFB4 mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x19Cu;  // 0070EFBA add ecx, 0x19C
    W32(c.esp + 0x10u, 0xD05D7824u);  // 0070EFC0 mov dword ptr [esp+0x10], 0xD05D7824
    W32(c.esp + 0x8u, c.esi);  // 0070EFC8 mov [esp+0x08], esi
    CallAt(c, 0x004641E0, 0x0070EFD1);  // 0070EFCC call 0x004641E0
    c.esi = c.eax;  // 0070EFD1 mov esi, eax
    c.edx = c.esp + 0xCu;  // 0070EFD3 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0070EFD7 push edx
    c.eax = c.esp + 0x8u;  // 0070EFD8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0070EFDC push eax
    c.ecx = c.esi;  // 0070EFDD mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070EFE4);  // 0070EFDF call 0x0045E6D0
    c.eax = R32(c.esp + 0x4u);  // 0070EFE4 mov eax, [esp+0x04]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070EFEB jnz 0x0070F01E
        c.ecx = c.esp + 0xCu;  // 0070EFED lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0070EFF1 push ecx
        c.edx = c.esp + 0x8u;  // 0070EFF2 lea edx, [esp+0x08]
        Push(c, c.edx);  // 0070EFF6 push edx
        c.ecx = c.esi;  // 0070EFF7 mov ecx, esi
        W32(c.esp + 0x14u, 0xD05D7824u);  // 0070EFF9 mov dword ptr [esp+0x14], 0xD05D7824
        W32(c.esp + 0x18u, 0x0u);  // 0070F001 mov dword ptr [esp+0x18], 0x00
        CallAt(c, 0x004608A0, 0x0070F00E);  // 0070F009 call 0x004608A0
        c.eax = R32(c.eax);  // 0070F00E mov eax, [eax]
        c.ecx = R32(0x8CB714u);  // 0070F010 mov ecx, [0x008CB714]
        W32(c.eax + 0xCu, c.ecx);  // 0070F016 mov [eax+0x0C], ecx
        c.esi = Pop(c);  // 0070F019 pop esi
        c.esp = c.esp + 0x10u;  // 0070F01A add esp, 0x10
        return Ret(c);  // 0070F01D ret
    }
    c.edx = R32(0x8CB714u);  // 0070F01E mov edx, [0x008CB714]
    W32(c.eax + 0xCu, c.edx);  // 0070F024 mov [eax+0x0C], edx
    c.esi = Pop(c);  // 0070F027 pop esi
    c.esp = c.esp + 0x10u;  // 0070F028 add esp, 0x10
    return Ret(c);  // 0070F02B ret
}

// BroLvl_mons1_AliveSetGoalEntityLoop (006ECEF0): calls DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's GScr_SetGoalEntity (the same code as BroLvl_pianlupo_AliveSetGoalEntityLoop, 0x00626310, of PIANLUPO) (the same code as BroLvl_mons1_AliveSetGoalEntityLoop, 0x006ECEF0, of MONS1) (the same code as BroLvl_mons1_AliveSetGoalEntityLoop, 0x006ECEF0, of MONS1)
void BroLvl_mons1_AliveSetGoalEntityLoop(X86Context& c) {
    Push(c, c.esi);  // 006ECEF0 push esi
    c.esi = R32(c.esp + 0x8u);  // 006ECEF1 mov esi, [esp+0x08]
    c.eax = R32(c.esi + 0x8u);  // 006ECEF5 mov eax, [esi+0x08]
    if (int32_t(c.eax) <= 0) goto loc_006ECF64;  // 006ECEFA jle 0x006ECF64
    Push(c, c.ebx);  // 006ECEFC push ebx
    Push(c, c.ebp);  // 006ECEFD push ebp
    Push(c, c.edi);  // 006ECEFE push edi
    c.ebx = 0u;  // 006ECEFF xor ebx, ebx
    c.edi = 0x1u;  // 006ECF01 mov edi, 0x01
loc_006ECF06:
    c.ebp = c.edi - 0x1u;  // 006ECF06 lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 006ECF0B jb 0x006ECF19
        c.eax = c.edi + 0x3u;  // 006ECF0D lea eax, [edi+0x03]
        Push(c, c.eax);  // 006ECF10 push eax
        Push(c, c.edi);  // 006ECF11 push edi
        c.ecx = c.esi;  // 006ECF12 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006ECF19);  // 006ECF14 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006ECF19 mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 006ECF1B add eax, ebx
    c.eax = R32(c.eax);  // 006ECF1D mov eax, [eax]
    Push(c, c.eax);  // 006ECF1F push eax
    CallAt(c, R32(0x922210u), 0x006ECF26);  // 006ECF20 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006ECF26 add esp, 0x04
    if (c.eax != 0) {  // 006ECF2B jz 0x006ECF53
        if (c.ebp >= R32(c.esi + 0x8u)) {  // 006ECF30 jb 0x006ECF3E
            c.ecx = c.edi + 0x3u;  // 006ECF32 lea ecx, [edi+0x03]
            Push(c, c.ecx);  // 006ECF35 push ecx
            Push(c, c.edi);  // 006ECF36 push edi
            c.ecx = c.esi;  // 006ECF37 mov ecx, esi
            CallAt(c, 0x00015A90, 0x006ECF3E);  // 006ECF39 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 006ECF3E mov eax, [esi]
        c.edx = R32(c.esp + 0x18u);  // 006ECF40 mov edx, [esp+0x18]
        c.eax = c.eax + c.ebx;  // 006ECF44 add eax, ebx
        c.eax = R32(c.eax);  // 006ECF46 mov eax, [eax]
        Push(c, c.edx);  // 006ECF48 push edx
        Push(c, c.eax);  // 006ECF49 push eax
        CallAt(c, R32(0x92268Cu), 0x006ECF50);  // 006ECF4A call [0x0092268C]
        c.esp = c.esp + 0x8u;  // 006ECF50 add esp, 0x08
    }
    c.eax = R32(c.esi + 0x8u);  // 006ECF53 mov eax, [esi+0x08]
    c.edi = c.edi + 1u;  // 006ECF56 inc edi
    c.ecx = c.edi - 0x1u;  // 006ECF57 lea ecx, [edi-0x01]
    c.ebx = c.ebx + 0x4u;  // 006ECF5A add ebx, 0x04
    if (int32_t(c.ecx) < int32_t(c.eax)) goto loc_006ECF06;  // 006ECF5F jl 0x006ECF06
    c.edi = Pop(c);  // 006ECF61 pop edi
    c.ebp = Pop(c);  // 006ECF62 pop ebp
    c.ebx = Pop(c);  // 006ECF63 pop ebx
loc_006ECF64:
    c.esi = Pop(c);  // 006ECF64 pop esi
    return Ret(c);  // 006ECF65 ret
}

// BroLvl_kasserine_StartThreadsLoop_MONS1 (006ECF70): a piece of FUN_0053b780 (+0xE0); a thread for each entity of an array; calls DynArray_Resize, Scr_Free; the script interface's 0x922928, 0x92216C; a loop; an SEH frame (the same code as BroLvl_kasserine_StartThreadsLoop, 0x0053B860, of KASSRINE)
void BroLvl_kasserine_StartThreadsLoop_MONS1(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006ECF70 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006ECF76 push 0xFFFFFFFF
    Push(c, 0x360FF3u);  // 006ECF78 push 0x360FF3
    Push(c, c.eax);  // 006ECF7D push eax
    W32(c.fs_base, c.esp);  // 006ECF7E mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 006ECF85 push ebx
    Push(c, c.ebp);  // 006ECF86 push ebp
    Push(c, c.esi);  // 006ECF87 push esi
    Push(c, c.edi);  // 006ECF88 push edi
    c.ebx = R32(c.esp + 0x2Cu);  // 006ECF89 mov ebx, [esp+0x2C]
    c.ebp = R32(c.esp + 0x24u);  // 006ECF8D mov ebp, [esp+0x24]
    c.esi = 0u;  // 006ECF91 xor esi, esi
    c.eax = 0u;  // 006ECF93 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(c.esi)) ? 1u : 0u);  // 006ECF97 setnle al
    W32(c.esp + 0x18u, c.esi);  // 006ECF9A mov [esp+0x18], esi
    if (c.eax == c.esi) goto loc_006ED005;  // 006ECFA0 jz 0x006ED005
loc_006ECFA2:
    if (c.esi >= c.ebx) {  // 006ECFA4 jb 0x006ECFBF
        c.eax = c.esi + 0x1u;  // 006ECFA6 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 006ECFA9 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 006ECFAC push ecx
        Push(c, c.eax);  // 006ECFAD push eax
        c.ecx = c.esp + 0x2Cu;  // 006ECFAE lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x006ECFB7);  // 006ECFB2 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 006ECFB7 mov ebp, [esp+0x24]
        c.ebx = R32(c.esp + 0x2Cu);  // 006ECFBB mov ebx, [esp+0x2C]
    }
    c.edi = R32(c.ebp + c.esi * 4);  // 006ECFBF mov edi, [ebp+esi*4]
    Push(c, 0xCu);  // 006ECFC3 push 0x0C
    CallAt(c, R32(0x922928u), 0x006ECFCB);  // 006ECFC5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006ECFCB add esp, 0x04
    if (c.eax != 0) {  // 006ECFD0 jz 0x006ECFE4
        W32(c.eax, 0x7F5BA0u);  // 006ECFD2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D66E0u);  // 006ECFD8 mov dword ptr [eax+0x04], 0x6D66E0
        W32(c.eax + 0x8u, c.edi);  // 006ECFDF mov [eax+0x08], edi
        goto loc_006ECFE6;  // 006ECFE2 jmp 0x006ECFE6
    }
    c.eax = 0u;  // 006ECFE4 xor eax, eax
loc_006ECFE6:
    Push(c, 0x0u);  // 006ECFE6 push 0x00
    Push(c, c.eax);  // 006ECFE8 push eax
    Push(c, c.edi);  // 006ECFE9 push edi
    Push(c, 0x0u);  // 006ECFEA push 0x00
    Push(c, 0x0u);  // 006ECFEC push 0x00
    Push(c, 0x0u);  // 006ECFEE push 0x00
    CallAt(c, R32(0x92216Cu), 0x006ECFF6);  // 006ECFF0 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006ECFF6 add esp, 0x18
    c.esi = c.esi + 1u;  // 006ECFF9 inc esi
    c.eax = 0u;  // 006ECFFA xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebx)) ? 1u : 0u);  // 006ECFFE setl al
    if (c.eax != 0) goto loc_006ECFA2;  // 006ED003 jnz 0x006ECFA2
loc_006ED005:
    ua = c.ebp;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006ED007 mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 006ED00F jz 0x006ED01A
        Push(c, c.ebp);  // 006ED011 push ebp
        CallAt(c, 0x002F5E10, 0x006ED017);  // 006ED012 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006ED017 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 006ED01A mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 006ED01E pop edi
    c.esi = Pop(c);  // 006ED01F pop esi
    c.ebp = Pop(c);  // 006ED020 pop ebp
    W32(c.fs_base, c.ecx);  // 006ED021 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006ED028 pop ebx
    c.esp = c.esp + 0xCu;  // 006ED029 add esp, 0x0C
    return Ret(c);  // 006ED02C ret
}

// BroLvl_mons1_ActorSetFloat82cLoop (006EDC30): calls DynArray_Resize, the script interface's ScrActor_SetFloat_82c, Scr_Free; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_ActorSetFloat82cLoop, 0x006266A0, of PIANLUPO) (the same code as BroLvl_mons1_ActorSetFloat82cLoop, 0x006EDC30, of MONS1) (the same code as BroLvl_mons1_ActorSetFloat82cLoop, 0x006EDC30, of MONS1)
void BroLvl_mons1_ActorSetFloat82cLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006EDC30 push 0xFFFFFFFF
    Push(c, 0x3610A1u);  // 006EDC32 push 0x3610A1
    c.eax = R32(c.fs_base);  // 006EDC37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006EDC3D push eax
    W32(c.fs_base, c.esp);  // 006EDC3E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006EDC45 push ecx
    Push(c, c.ebx);  // 006EDC46 push ebx
    Push(c, c.esi);  // 006EDC47 push esi
    Push(c, c.edi);  // 006EDC48 push edi
    c.edi = R32(c.esp + 0x2Cu);  // 006EDC49 mov edi, [esp+0x2C]
    c.esi = 0u;  // 006EDC4D xor esi, esi
    ua = c.edi; ub = c.esi;
    W32(c.esp + 0x18u, c.esi);  // 006EDC51 mov [esp+0x18], esi
    if (int32_t(ua) <= int32_t(ub)) goto loc_006EDCB1;  // 006EDC55 jle 0x006EDCB1
    c.eax = 0u;  // 006EDC57 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.esi)) ? 1u : 0u);  // 006EDC5B setnle al
    if (c.eax == c.esi) goto loc_006EDCB1;  // 006EDC60 jz 0x006EDCB1
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x30u)));  // 006EDC62 cvtsi2ss xmm0, [esp+0x30]
    c.ebx = R32(c.esp + 0x24u);  // 006EDC68 mov ebx, [esp+0x24]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006EDC6C movss [esp+0x0C], xmm0
    Push(c, c.ebp);  // 006EDC72 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 006EDC73 mov ebp, [esp+0x10]
loc_006EDC77:
    if (c.esi >= c.edi) {  // 006EDC79 jb 0x006EDC94
        c.eax = c.esi + 0x1u;  // 006EDC7B lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 006EDC7E lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 006EDC81 push ecx
        Push(c, c.eax);  // 006EDC82 push eax
        c.ecx = c.esp + 0x30u;  // 006EDC83 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x006EDC8C);  // 006EDC87 call 0x00015A90
        c.ebx = R32(c.esp + 0x28u);  // 006EDC8C mov ebx, [esp+0x28]
        c.edi = R32(c.esp + 0x30u);  // 006EDC90 mov edi, [esp+0x30]
    }
    c.edx = R32(c.ebx + c.esi * 4);  // 006EDC94 mov edx, [ebx+esi*4]
    Push(c, c.ebp);  // 006EDC97 push ebp
    Push(c, c.edx);  // 006EDC98 push edx
    CallAt(c, R32(0x922C8Cu), 0x006EDC9F);  // 006EDC99 call [0x00922C8C]
    c.esp = c.esp + 0x8u;  // 006EDC9F add esp, 0x08
    c.esi = c.esi + 1u;  // 006EDCA2 inc esi
    c.eax = 0u;  // 006EDCA3 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 006EDCA7 setl al
    if (c.eax != 0) goto loc_006EDC77;  // 006EDCAC jnz 0x006EDC77
    c.ebp = Pop(c);  // 006EDCAE pop ebp
    goto loc_006EDCB5;  // 006EDCAF jmp 0x006EDCB5
loc_006EDCB1:
    c.ebx = R32(c.esp + 0x24u);  // 006EDCB1 mov ebx, [esp+0x24]
loc_006EDCB5:
    ua = c.ebx;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006EDCB7 mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 006EDCBF jz 0x006EDCCA
        Push(c, c.ebx);  // 006EDCC1 push ebx
        CallAt(c, 0x002F5E10, 0x006EDCC7);  // 006EDCC2 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EDCC7 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 006EDCCA mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 006EDCCE pop edi
    c.esi = Pop(c);  // 006EDCCF pop esi
    c.ebx = Pop(c);  // 006EDCD0 pop ebx
    W32(c.fs_base, c.ecx);  // 006EDCD1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006EDCD8 add esp, 0x10
    return Ret(c);  // 006EDCDB ret
}

// BroLvl_mons1_CopyEntArrays (006EE210): calls DynArray_Resize (2 times), PtrVector_Assign_PROLOGUE_45C270, Scr_Free (2 times); in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_CopyEntArrays, 0x00626B90, of PIANLUPO) (the same code as BroLvl_mons1_CopyEntArrays, 0x006EE210, of MONS1) (the same code as BroLvl_mons1_CopyEntArrays, 0x006EE210, of MONS1)
void BroLvl_mons1_CopyEntArrays(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006EE210 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006EE216 push 0xFFFFFFFF
    Push(c, 0x361115u);  // 006EE218 push 0x361115
    Push(c, c.eax);  // 006EE21D push eax
    W32(c.fs_base, c.esp);  // 006EE21E mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 006EE225 push ebx
    Push(c, c.ebp);  // 006EE226 push ebp
    Push(c, c.esi);  // 006EE227 push esi
    Push(c, c.edi);  // 006EE228 push edi
    c.eax = R32(c.esp + 0x24u);  // 006EE229 mov eax, [esp+0x24]
    ua = c.eax;
    W32(c.esp + 0x18u, 0x1u);  // 006EE22F mov dword ptr [esp+0x18], 0x01
    if (ua == 0) goto loc_006EE2BE;  // 006EE237 jz 0x006EE2BE
    c.eax = R32(c.esp + 0x30u);  // 006EE23D mov eax, [esp+0x30]
    if (c.eax == 0) goto loc_006EE2BE;  // 006EE243 jz 0x006EE2BE
    c.ebp = R32(c.esp + 0x34u);  // 006EE245 mov ebp, [esp+0x34]
    c.eax = 0u;  // 006EE249 xor eax, eax
    c.esi = 0u;  // 006EE24B xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebp) > 0) ? 1u : 0u);  // 006EE24F setnle al
    if (c.eax == 0) goto loc_006EE2A0;  // 006EE254 jz 0x006EE2A0
loc_006EE256:
    if (c.esi >= c.ebp) {  // 006EE258 jb 0x006EE26F
        c.eax = c.esi + 0x1u;  // 006EE25A lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 006EE25D lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 006EE260 push ecx
        Push(c, c.eax);  // 006EE261 push eax
        c.ecx = c.esp + 0x34u;  // 006EE262 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x006EE26B);  // 006EE266 call 0x00015A90
        c.ebp = R32(c.esp + 0x34u);  // 006EE26B mov ebp, [esp+0x34]
    }
    c.eax = R32(c.esp + 0x28u);  // 006EE26F mov eax, [esp+0x28]
    c.edx = c.eax + 0x4u;  // 006EE273 lea edx, [eax+0x04]
    c.edi = c.eax;  // 006EE276 mov edi, eax
    Push(c, c.edx);  // 006EE278 push edx
    c.eax = c.eax + 1u;  // 006EE279 inc eax
    Push(c, c.eax);  // 006EE27A push eax
    c.ecx = c.esp + 0x28u;  // 006EE27B lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006EE284);  // 006EE27F call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 006EE284 mov eax, [esp+0x2C]
    c.ecx = R32(c.eax + c.esi * 4);  // 006EE288 mov ecx, [eax+esi*4]
    c.ebx = R32(c.esp + 0x20u);  // 006EE28B mov ebx, [esp+0x20]
    c.esi = c.esi + 1u;  // 006EE28F inc esi
    c.eax = 0u;  // 006EE290 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebp)) ? 1u : 0u);  // 006EE294 setl al
    W32(c.ebx + c.edi * 4, c.ecx);  // 006EE297 mov [ebx+edi*4], ecx
    if (c.eax != 0) goto loc_006EE256;  // 006EE29C jnz 0x006EE256
    goto loc_006EE2A4;  // 006EE29E jmp 0x006EE2A4
loc_006EE2A0:
    c.ebx = R32(c.esp + 0x20u);  // 006EE2A0 mov ebx, [esp+0x20]
loc_006EE2A4:
    c.ecx = R32(c.esp + 0x38u);  // 006EE2A4 mov ecx, [esp+0x38]
    c.edx = c.esp + 0x20u;  // 006EE2A8 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006EE2AC push edx
    CallAt(c, 0x0045C270, 0x006EE2B2);  // 006EE2AD call 0x0045C270
    ua = c.ebx;
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 006EE2B4 mov byte ptr [esp+0x18], 0x00
    if (ua == 0) goto loc_006EE2D4;  // 006EE2B9 jz 0x006EE2D4
    Push(c, c.ebx);  // 006EE2BB push ebx
    goto loc_006EE2CC;  // 006EE2BC jmp 0x006EE2CC
loc_006EE2BE:
    c.eax = R32(c.esp + 0x20u);  // 006EE2BE mov eax, [esp+0x20]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 006EE2C4 mov byte ptr [esp+0x18], 0x00
    if (ua == 0) goto loc_006EE2D4;  // 006EE2C9 jz 0x006EE2D4
    Push(c, c.eax);  // 006EE2CB push eax
loc_006EE2CC:
    CallAt(c, 0x002F5E10, 0x006EE2D1);  // 006EE2CC call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 006EE2D1 add esp, 0x04
loc_006EE2D4:
    c.eax = R32(c.esp + 0x2Cu);  // 006EE2D4 mov eax, [esp+0x2C]
    ua = c.eax;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006EE2DA mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 006EE2E2 jz 0x006EE2ED
        Push(c, c.eax);  // 006EE2E4 push eax
        CallAt(c, 0x002F5E10, 0x006EE2EA);  // 006EE2E5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EE2EA add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 006EE2ED mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 006EE2F1 pop edi
    c.esi = Pop(c);  // 006EE2F2 pop esi
    c.ebp = Pop(c);  // 006EE2F3 pop ebp
    W32(c.fs_base, c.ecx);  // 006EE2F4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006EE2FB pop ebx
    c.esp = c.esp + 0xCu;  // 006EE2FC add esp, 0x0C
    return Ret(c);  // 006EE2FF ret
}

// BroLvl_mons1_CheckAxisAgainstPlayer (006EE300): the axis team's entities (0x9223D0 on "axis") each compared with the player (0x921FFC): their positions (0x922B20), 0x922284 and the angles of 0x922BA0 against float limits; in an SEH frame (the same code as BroLvl_prologue_CheckAxisAgainstPlayer, 0x00431230, of PROLOGUE)
void BroLvl_mons1_CheckAxisAgainstPlayer(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 006EE300 push 0xFFFFFFFF
    Push(c, 0x361135u);  // 006EE302 push 0x361135
    c.eax = R32(c.fs_base);  // 006EE307 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006EE30D push eax
    W32(c.fs_base, c.esp);  // 006EE30E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x98u;  // 006EE315 sub esp, 0x98
    Push(c, c.ebx);  // 006EE31B push ebx
    c.ebx = 0u;  // 006EE31C xor ebx, ebx
    Push(c, c.esi);  // 006EE31E push esi
    W32(c.esp + 0xCu, c.ebx);  // 006EE31F mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 006EE323 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 006EE327 mov [esp+0x14], ebx
    Push(c, 0x83208Cu);  // 006EE32B push 0x83208C
    c.ecx = c.esp + 0xCu;  // 006EE330 lea ecx, [esp+0x0C]
    W32(c.esp + 0xACu, c.ebx);  // 006EE334 mov [esp+0xAC], ebx
    CallAt(c, 0x0011EB50, 0x006EE340);  // 006EE33B call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 006EE340 lea eax, [esp+0x08]
    Push(c, c.eax);  // 006EE344 push eax
    c.ecx = c.esp + 0x10u;  // 006EE345 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006EE349 push ecx
    W8(c.esp + 0xB0u, uint8_t(0x1u));  // 006EE34A mov byte ptr [esp+0xB0], 0x01
    CallAt(c, R32(0x9223D0u), 0x006EE358);  // 006EE352 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 006EE358 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 006EE35B lea ecx, [esp+0x08]
    W8(c.esp + 0xA8u, uint8_t((c.ebx & 0xFF)));  // 006EE35F mov byte ptr [esp+0xA8], bl
    CallAt(c, 0x0011D640, 0x006EE36B);  // 006EE366 call 0x0011D640
    c.edx = R32(c.esp + 0x14u);  // 006EE36B mov edx, [esp+0x14]
    c.eax = 0u;  // 006EE36F xor eax, eax
    c.esi = 0u;  // 006EE371 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 006EE375 setnle al
    if (c.eax == c.ebx) goto loc_006EE53B;  // 006EE37A jz 0x006EE53B
loc_006EE380:
    c.edx = R32(0x921FFCu);  // 006EE380 mov edx, [0x00921FFC]
    Push(c, c.edx);  // 006EE386 push edx
    c.eax = c.esp + 0x74u;  // 006EE387 lea eax, [esp+0x74]
    Push(c, c.eax);  // 006EE38B push eax
    CallAt(c, R32(0x922B20u), 0x006EE392);  // 006EE38C call [0x00922B20]
    c.ecx = R32(c.eax);  // 006EE392 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006EE394 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006EE397 mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.eax);  // 006EE39A mov [esp+0x44], eax
    c.eax = R32(c.esp + 0x1Cu);  // 006EE39E mov eax, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 006EE3A2 add esp, 0x08
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x34u, c.ecx);  // 006EE3A7 mov [esp+0x34], ecx
    W32(c.esp + 0x38u, c.edx);  // 006EE3AB mov [esp+0x38], edx
    if (ua < ub) {  // 006EE3AF jnb 0x006EE3BA
        c.ecx = R32(c.esp + 0xCu);  // 006EE3B1 mov ecx, [esp+0x0C]
        c.eax = c.ecx + c.esi * 4;  // 006EE3B5 lea eax, [ecx+esi*4]
        goto loc_006EE3D2;  // 006EE3B8 jmp 0x006EE3D2
    }
    c.eax = c.esi + 0x1u;  // 006EE3BA lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 006EE3BD lea edx, [eax+0x03]
    Push(c, c.edx);  // 006EE3C0 push edx
    Push(c, c.eax);  // 006EE3C1 push eax
    c.ecx = c.esp + 0x14u;  // 006EE3C2 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x006EE3CB);  // 006EE3C6 call 0x00015A90
    c.eax = R32(c.esp + 0xCu);  // 006EE3CB mov eax, [esp+0x0C]
    c.eax = c.eax + c.esi * 4;  // 006EE3CF lea eax, [eax+esi*4]
loc_006EE3D2:
    c.ecx = R32(c.eax);  // 006EE3D2 mov ecx, [eax]
    Push(c, c.ecx);  // 006EE3D4 push ecx
    c.edx = c.esp + 0x8Cu;  // 006EE3D5 lea edx, [esp+0x8C]
    Push(c, c.edx);  // 006EE3DC push edx
    CallAt(c, R32(0x922B20u), 0x006EE3E3);  // 006EE3DD call [0x00922B20]
    c.ecx = R32(c.eax);  // 006EE3E3 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006EE3E5 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006EE3E8 mov eax, [eax+0x08]
    W32(c.esp + 0x2Cu, c.ecx);  // 006EE3EB mov [esp+0x2C], ecx
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 006EE3EF movss xmm2, dword ptr [esp+0x2C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x3Cu);  // 006EE3F5 subss xmm2, [esp+0x3C]
    W32(c.esp + 0x30u, c.edx);  // 006EE3FB mov [esp+0x30], edx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 006EE3FF movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x40u);  // 006EE405 subss xmm1, [esp+0x40]
    W32(c.esp + 0x34u, c.eax);  // 006EE40B mov [esp+0x34], eax
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 006EE40F movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x44u);  // 006EE415 subss xmm0, [esp+0x44]
    c.ecx = c.esp + 0x48u;  // 006EE41B lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 006EE41F push ecx
    c.edx = c.esp + 0x24u;  // 006EE420 lea edx, [esp+0x24]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006EE424 movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 006EE42A movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 006EE432 push edx
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 006EE433 movss [esp+0x50], xmm2
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 006EE439 movss [esp+0x54], xmm1
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006EE43F movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006EE445 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006EE44B movss [esp+0x30], xmm0
    CallAt(c, R32(0x922284u), 0x006EE457);  // 006EE451 call [0x00922284]
    c.eax = R32(c.esp + 0x28u);  // 006EE457 mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x2Cu);  // 006EE45B mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 006EE45F mov edx, [esp+0x30]
    W32(c.esp + 0x74u, c.eax);  // 006EE463 mov [esp+0x74], eax
    c.eax = R32(0x921FFCu);  // 006EE467 mov eax, [0x00921FFC]
    W32(c.esp + 0x78u, c.ecx);  // 006EE46C mov [esp+0x78], ecx
    Push(c, c.eax);  // 006EE470 push eax
    c.ecx = c.esp + 0x90u;  // 006EE471 lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 006EE478 push ecx
    W32(c.esp + 0x84u, c.edx);  // 006EE479 mov [esp+0x84], edx
    CallAt(c, R32(0x922BA0u), 0x006EE486);  // 006EE480 call [0x00922BA0]
    c.edx = R32(c.eax);  // 006EE486 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006EE488 mov ecx, [eax+0x04]
    W32(c.esp + 0x74u, c.ecx);  // 006EE48B mov [esp+0x74], ecx
    LoadSS(c, 0, R32(c.esp + 0x74u));  // 006EE48F movss xmm0, dword ptr [esp+0x74]
    W32(c.esp + 0x70u, c.edx);  // 006EE495 mov [esp+0x70], edx
    c.edx = R32(c.eax + 0x8u);  // 006EE499 mov edx, [eax+0x08]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006EE49C movss [esp+0x20], xmm0
    c.eax = R32(c.esp + 0x20u);  // 006EE4A2 mov eax, [esp+0x20]
    c.xmm[0] = X86Xmm{};  // 006EE4A6 xorps xmm0, xmm0
    c.esp = c.esp + 0x18u;  // 006EE4A9 add esp, 0x18
    W32(c.esp + 0x30u, c.eax);  // 006EE4AC mov [esp+0x30], eax
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x30u);
    W32(c.esp + 0x60u, c.edx);  // 006EE4B5 mov [esp+0x60], edx
    if (fa > fb) {  // 006EE4B9 jbe 0x006EE4C2
        c.eax = 0x1u;  // 006EE4BB mov eax, 0x01
        goto loc_006EE4C4;  // 006EE4C0 jmp 0x006EE4C4
    }
    c.eax = 0u;  // 006EE4C2 xor eax, eax
loc_006EE4C4:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006EE4C4 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006EE4CB lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006EE4CF jnp 0x006EE511
        c.ecx = R32(0x921FFCu);  // 006EE4D1 mov ecx, [0x00921FFC]
        Push(c, c.ecx);  // 006EE4D7 push ecx
        c.edx = c.esp + 0x98u;  // 006EE4D8 lea edx, [esp+0x98]
        Push(c, c.edx);  // 006EE4DF push edx
        CallAt(c, R32(0x922BA0u), 0x006EE4E6);  // 006EE4E0 call [0x00922BA0]
        c.edx = R32(c.eax + 0x4u);  // 006EE4E6 mov edx, [eax+0x04]
        c.ecx = R32(c.eax);  // 006EE4E9 mov ecx, [eax]
        c.eax = R32(c.eax + 0x8u);  // 006EE4EB mov eax, [eax+0x08]
        W32(c.esp + 0x58u, c.edx);  // 006EE4EE mov [esp+0x58], edx
        LoadSS(c, 0, R32(c.esp + 0x58u));  // 006EE4F2 movss xmm0, dword ptr [esp+0x58]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBCCu));  // 006EE4F8 addss xmm0, [0x0083EBCC]
        c.esp = c.esp + 0x8u;  // 006EE500 add esp, 0x08
        W32(c.esp + 0x4Cu, c.ecx);  // 006EE503 mov [esp+0x4C], ecx
        W32(c.esp + 0x54u, c.eax);  // 006EE507 mov [esp+0x54], eax
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 006EE50B movss [esp+0x08], xmm0
    }
    x87_push(c, double(F(c.esp + 0x68u)));  // 006EE511 fld [esp+0x68]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006EE515 fsub [esp+0x08]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 006EE519 fabs
    x87_push(c, double(F(0x83ECE8u)));  // 006EE51B fld [0x0083ECE8]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 006EE521 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006EE523 fstp st0
    if (da > db) goto loc_006EE579;  // 006EE525 jnbe 0x006EE579
    c.edx = R32(c.esp + 0x14u);  // 006EE527 mov edx, [esp+0x14]
    c.esi = c.esi + 1u;  // 006EE52B inc esi
    c.eax = 0u;  // 006EE52C xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 006EE530 setl al
    if (c.eax != c.ebx) goto loc_006EE380;  // 006EE535 jnz 0x006EE380
loc_006EE53B:
    c.esi = R32(c.esp + 0xB0u);  // 006EE53B mov esi, [esp+0xB0]
    c.eax = R32(c.esp + 0xCu);  // 006EE542 mov eax, [esp+0x0C]
    W32(c.esi, c.ebx);  // 006EE546 mov [esi], ebx
loc_006EE548:
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0xA8u, 0xFFFFFFFFu);  // 006EE54A mov dword ptr [esp+0xA8], 0xFFFFFFFF
    if (ua != ub) {  // 006EE555 jz 0x006EE560
        Push(c, c.eax);  // 006EE557 push eax
        CallAt(c, 0x002F5E10, 0x006EE55D);  // 006EE558 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EE55D add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xA0u);  // 006EE560 mov ecx, [esp+0xA0]
    c.eax = c.esi;  // 006EE567 mov eax, esi
    c.esi = Pop(c);  // 006EE569 pop esi
    c.ebx = Pop(c);  // 006EE56A pop ebx
    W32(c.fs_base, c.ecx);  // 006EE56B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xA4u;  // 006EE572 add esp, 0xA4
    return Ret(c);  // 006EE578 ret
loc_006EE579:
    if (c.esi >= R32(c.esp + 0x14u)) {  // 006EE57D jb 0x006EE590
        c.ecx = c.esi + 0x4u;  // 006EE57F lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 006EE582 push ecx
        c.edx = c.esi + 0x1u;  // 006EE583 lea edx, [esi+0x01]
        Push(c, c.edx);  // 006EE586 push edx
        c.ecx = c.esp + 0x14u;  // 006EE587 lea ecx, [esp+0x14]
        CallAt(c, 0x00015A90, 0x006EE590);  // 006EE58B call 0x00015A90
    }
    c.eax = R32(c.esp + 0xCu);  // 006EE590 mov eax, [esp+0x0C]
    c.ecx = c.eax + c.esi * 4;  // 006EE594 lea ecx, [eax+esi*4]
    c.ecx = R32(c.ecx);  // 006EE597 mov ecx, [ecx]
    c.esi = R32(c.esp + 0xB0u);  // 006EE599 mov esi, [esp+0xB0]
    W32(c.esi, c.ecx);  // 006EE5A0 mov [esi], ecx
    goto loc_006EE548;  // 006EE5A2 jmp 0x006EE548
}

// BroLvl_mons1_DeleteGarbage (006EEE10): the entities named "garbage" read (Scr_GetArgStrings) and each deleted (0x922540), then the array freed (the same code as BroLvl_oran_DeleteGarbage, 0x00472CA0, of ORAN)
void BroLvl_mons1_DeleteGarbage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006EEE10 push 0xFFFFFFFF
    Push(c, 0x361233u);  // 006EEE12 push 0x361233
    c.eax = R32(c.fs_base);  // 006EEE17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006EEE1D push eax
    W32(c.fs_base, c.esp);  // 006EEE1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 006EEE25 sub esp, 0x10
    Push(c, c.ebx);  // 006EEE28 push ebx
    c.ebx = 0u;  // 006EEE29 xor ebx, ebx
    Push(c, c.esi);  // 006EEE2B push esi
    W32(c.esp + 0xCu, c.ebx);  // 006EEE2C mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 006EEE30 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 006EEE34 mov [esp+0x14], ebx
    Push(c, 0x81AD04u);  // 006EEE38 push 0x81AD04
    c.ecx = c.esp + 0xCu;  // 006EEE3D lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 006EEE41 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x006EEE4A);  // 006EEE45 call 0x0011EB50
    Push(c, c.ebx);  // 006EEE4A push ebx
    c.ecx = c.esp + 0x10u;  // 006EEE4B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006EEE4F push ecx
    c.eax = 0x2D36ED4Eu;  // 006EEE50 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006EEE55 push eax
    c.edx = c.esp + 0x14u;  // 006EEE56 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006EEE5A push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 006EEE5B mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x006EEE65);  // 006EEE60 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006EEE65 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006EEE68 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006EEE6C mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x006EEE75);  // 006EEE70 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 006EEE75 mov ecx, [esp+0x14]
    c.eax = 0u;  // 006EEE79 xor eax, eax
    c.esi = 0u;  // 006EEE7B xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006EEE7F setnle al
    if (c.eax == c.ebx) goto loc_006EEEC7;  // 006EEE84 jz 0x006EEEC7
loc_006EEE86:
    if (c.esi < c.ecx) {  // 006EEE88 jnb 0x006EEE93
        c.eax = R32(c.esp + 0xCu);  // 006EEE8A mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 006EEE8E lea eax, [eax+esi*4]
        goto loc_006EEEAB;  // 006EEE91 jmp 0x006EEEAB
    }
    c.eax = c.esi + 0x1u;  // 006EEE93 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006EEE96 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006EEE99 push ecx
    Push(c, c.eax);  // 006EEE9A push eax
    c.ecx = c.esp + 0x14u;  // 006EEE9B lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x006EEEA4);  // 006EEE9F call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 006EEEA4 mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 006EEEA8 lea eax, [edx+esi*4]
loc_006EEEAB:
    c.eax = R32(c.eax);  // 006EEEAB mov eax, [eax]
    Push(c, c.eax);  // 006EEEAD push eax
    CallAt(c, R32(0x922540u), 0x006EEEB4);  // 006EEEAE call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 006EEEB4 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 006EEEB8 add esp, 0x04
    c.esi = c.esi + 1u;  // 006EEEBB inc esi
    c.eax = 0u;  // 006EEEBC xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006EEEC0 setl al
    if (c.eax != c.ebx) goto loc_006EEE86;  // 006EEEC5 jnz 0x006EEE86
loc_006EEEC7:
    c.eax = R32(c.esp + 0xCu);  // 006EEEC7 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 006EEECB pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006EEECE mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 006EEED6 pop ebx
    if (ua != ub) {  // 006EEED7 jz 0x006EEEE2
        Push(c, c.eax);  // 006EEED9 push eax
        CallAt(c, 0x002F5E10, 0x006EEEDF);  // 006EEEDA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EEEDF add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 006EEEE2 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 006EEEE6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 006EEEED add esp, 0x1C
    return Ret(c);  // 006EEEF0 ret
}

// BroLvl_mons1_DeleteGarbage_6EEF00 (006EEF00): the entities named "garbage" read (Scr_GetArgStrings) and each deleted (0x922540), then the array freed (the same code as BroLvl_oran_DeleteGarbage, 0x00472CA0, of ORAN)
void BroLvl_mons1_DeleteGarbage_6EEF00(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006EEF00 push 0xFFFFFFFF
    Push(c, 0x36124Du);  // 006EEF02 push 0x36124D
    c.eax = R32(c.fs_base);  // 006EEF07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006EEF0D push eax
    W32(c.fs_base, c.esp);  // 006EEF0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 006EEF15 sub esp, 0x10
    Push(c, c.ebx);  // 006EEF18 push ebx
    c.ebx = 0u;  // 006EEF19 xor ebx, ebx
    Push(c, c.esi);  // 006EEF1B push esi
    W32(c.esp + 0xCu, c.ebx);  // 006EEF1C mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 006EEF20 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 006EEF24 mov [esp+0x14], ebx
    Push(c, 0x81ADCCu);  // 006EEF28 push 0x81ADCC
    c.ecx = c.esp + 0xCu;  // 006EEF2D lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 006EEF31 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x006EEF3A);  // 006EEF35 call 0x0011EB50
    Push(c, c.ebx);  // 006EEF3A push ebx
    c.ecx = c.esp + 0x10u;  // 006EEF3B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006EEF3F push ecx
    c.eax = 0x2D36ED4Eu;  // 006EEF40 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006EEF45 push eax
    c.edx = c.esp + 0x14u;  // 006EEF46 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006EEF4A push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 006EEF4B mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x006EEF55);  // 006EEF50 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006EEF55 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006EEF58 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006EEF5C mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x006EEF65);  // 006EEF60 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 006EEF65 mov ecx, [esp+0x14]
    c.eax = 0u;  // 006EEF69 xor eax, eax
    c.esi = 0u;  // 006EEF6B xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006EEF6F setnle al
    if (c.eax == c.ebx) goto loc_006EEFB7;  // 006EEF74 jz 0x006EEFB7
loc_006EEF76:
    if (c.esi < c.ecx) {  // 006EEF78 jnb 0x006EEF83
        c.eax = R32(c.esp + 0xCu);  // 006EEF7A mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 006EEF7E lea eax, [eax+esi*4]
        goto loc_006EEF9B;  // 006EEF81 jmp 0x006EEF9B
    }
    c.eax = c.esi + 0x1u;  // 006EEF83 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006EEF86 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006EEF89 push ecx
    Push(c, c.eax);  // 006EEF8A push eax
    c.ecx = c.esp + 0x14u;  // 006EEF8B lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x006EEF94);  // 006EEF8F call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 006EEF94 mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 006EEF98 lea eax, [edx+esi*4]
loc_006EEF9B:
    c.eax = R32(c.eax);  // 006EEF9B mov eax, [eax]
    Push(c, c.eax);  // 006EEF9D push eax
    CallAt(c, R32(0x922540u), 0x006EEFA4);  // 006EEF9E call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 006EEFA4 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 006EEFA8 add esp, 0x04
    c.esi = c.esi + 1u;  // 006EEFAB inc esi
    c.eax = 0u;  // 006EEFAC xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006EEFB0 setl al
    if (c.eax != c.ebx) goto loc_006EEF76;  // 006EEFB5 jnz 0x006EEF76
loc_006EEFB7:
    c.eax = R32(c.esp + 0xCu);  // 006EEFB7 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 006EEFBB pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006EEFBE mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 006EEFC6 pop ebx
    if (ua != ub) {  // 006EEFC7 jz 0x006EEFD2
        Push(c, c.eax);  // 006EEFC9 push eax
        CallAt(c, 0x002F5E10, 0x006EEFCF);  // 006EEFCA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EEFCF add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 006EEFD2 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 006EEFD6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 006EEFDD add esp, 0x1C
    return Ret(c);  // 006EEFE0 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0073A750) { decomp::AeThreadFunctor5_ent_i_str_b_ent_MONS1_Ctor(ctx); }
DECOMP_FUNC(0073AFD0) { decomp::Scr_StartThread_ent_arrent_hash_vec_vec_MONS1(ctx); }
DECOMP_FUNC(0073B660) { decomp::AeThreadFunctor4_ent_str_f_str_MONS1_Dtor(ctx); }
DECOMP_FUNC(0073B7C0) { decomp::AeThreadFunctor4_ent_arrvec_TracerSweepAttributes_hash_MONS1_Ctor(ctx); }
DECOMP_FUNC(0073B860) { decomp::AeThreadFunctor4_ent_arrvec_TracerSweepAttributes_hash_Invoke_MONS1(ctx); }
DECOMP_FUNC(0073B8D0) { decomp::Scr_StartThread_ent_arrvec_TracerSweepAttributes_hash_MONS1(ctx); }
DECOMP_FUNC(00739560) { decomp::LevelScript_mons1_ModuleEntry(ctx); }
DECOMP_FUNC(00739A70) { decomp::AeThreadFunctor4_ent_ent_i_str_MONS1_Ctor(ctx); }
DECOMP_FUNC(0073A0B0) { decomp::AeThreadFunctor4_ent_ent_i_str_MONS1_Ctor_73A0B0(ctx); }
DECOMP_FUNC(0073A120) { decomp::AeThreadFunctor4_ent_ent_i_str_Invoke_MONS1(ctx); }
DECOMP_FUNC(0073A3E0) { decomp::AeThreadFunctor4_ent_str_f_str_MONS1_Ctor(ctx); }
DECOMP_FUNC(007063E0) { decomp::BroLvl_mons1_FlakGunCrew_Threads(ctx); }
DECOMP_FUNC(007072D0) { decomp::BroLvl_mons1_Event3MgHideTrigger(ctx); }
DECOMP_FUNC(00709A30) { decomp::BroLvl_kasserine_RegisterKey709A30_MONS1(ctx); }
DECOMP_FUNC(00709B90) { decomp::BroLvl_mons1_RegisterKey709B90(ctx); }
DECOMP_FUNC(0070D310) { decomp::BroLvl_mons1_RegisterQuad50Anims(ctx); }
DECOMP_FUNC(0070D3C0) { decomp::BroLvl_mons1_RegisterQuad50Anims_70D3C0(ctx); }
DECOMP_FUNC(0070D470) { decomp::BroLvl_mons1_RegisterWillyjeepAnims(ctx); }
DECOMP_FUNC(0070D650) { decomp::BroLvl_mons1_RegisterHalftrackGunnerAnims(ctx); }
DECOMP_FUNC(006FAB20) { decomp::BroLvl_mons1_RegisterDroneIntroAnims(ctx); }
DECOMP_FUNC(006D2D70) { decomp::BroLvl_mons1_ReleaseStringArgs2(ctx); }
DECOMP_FUNC(006D4F00) { decomp::BroLvl_mons1_RotateChurchDoor(ctx); }
DECOMP_FUNC(006D6580) { decomp::BroLvl_mons1_SetGoalNodeByTargetname(ctx); }
DECOMP_FUNC(006D6620) { decomp::BroLvl_mons1_MoveFriendlyChainTrigger(ctx); }
DECOMP_FUNC(006D6680) { decomp::BroLvl_mons1_MoveFriendlyChainTrigger_6D6680(ctx); }
DECOMP_FUNC(006D6820) { decomp::BroLvl_mons1_ActorSetFloat82cFromInt(ctx); }
DECOMP_FUNC(006D6B60) { decomp::BroLvl_mons1_RandomlyNegateInt(ctx); }
DECOMP_FUNC(006D6B90) { decomp::BroLvl_mons1_RandomlyNegateFloat(ctx); }
DECOMP_FUNC(006F2FF0) { decomp::BroLvl_mons1_RunWithOneEntryArray(ctx); }
DECOMP_FUNC(006F3080) { decomp::BroLvl_mons1_RunWithOneEntryArray_6F3080(ctx); }
DECOMP_FUNC(006F3BC0) { decomp::BroLvl_mons1_FakeTarget(ctx); }
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_MONS1 (006D79E0): (key in ecx, out* in eax, value in edx) the howitzer_m2a1 anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1, 0x004ED000, of KASSPASS)
static void LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_MONS1(X86Context& c) {
    if (c.ecx != 0xB27AA5A2u) {  // 006D79E6 jz 0x006D79EB
        c.eax = 0u;  // 006D79E8 xor eax, eax
        return Ret(c);  // 006D79EA ret
    }
    if (c.eax != 0) {  // 006D79ED jz 0x006D79FD
        c.ecx = R32(0x8CB708u);  // 006D79EF mov ecx, [0x008CB708]
        W32(c.eax, c.ecx);  // 006D79F5 mov [eax], ecx
        c.eax = R32(0x8CB708u);  // 006D79F7 mov eax, [0x008CB708]
        return Ret(c);  // 006D79FC ret
    }
    W32(0x8CB708u, c.edx);  // 006D79FD mov [0x008CB708], edx
    c.eax = c.edx;  // 006D7A03 mov eax, edx
    return Ret(c);  // 006D7A05 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(006D79E0) { decomp::exact::LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_MONS1(ctx); }
namespace decomp::exact {
// LevelScript_kasserine_pass_AnimHandles_mons1_e9_drones (006D7B70): (key in ecx, out* in eax, value in edx) the kasspass_e9_drones anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_kasspass_e9_drones, 0x004ECDC0, of KASSPASS)
static void LevelScript_kasserine_pass_AnimHandles_mons1_e9_drones(X86Context& c) {
    if (c.ecx <= 0x95E17D35u) {  // 006D7B76 jnbe 0x006D7C56
        if (c.ecx != 0x95E17D35u) {  // 006D7B7C jz 0x006D7C3B
            if (c.ecx <= 0x30ABD3EDu) {  // 006D7B88 jnbe 0x006D7BF1
                if (c.ecx != 0x30ABD3EDu) {  // 006D7B8A jz 0x006D7BD6
                    if (c.ecx != 0x38B194u) {  // 006D7B92 jz 0x006D7BBB
                        if (c.ecx != 0x2F3544BFu) goto loc_006D7CC9;  // 006D7B9A jnz 0x006D7CC9
                        if (c.eax != 0) {  // 006D7BA2 jz 0x006D7BB2
                            c.ecx = R32(0x8CB780u);  // 006D7BA4 mov ecx, [0x008CB780]
                            W32(c.eax, c.ecx);  // 006D7BAA mov [eax], ecx
                            c.eax = R32(0x8CB780u);  // 006D7BAC mov eax, [0x008CB780]
                            return Ret(c);  // 006D7BB1 ret
                        }
                        W32(0x8CB780u, c.edx);  // 006D7BB2 mov [0x008CB780], edx
                        c.eax = c.edx;  // 006D7BB8 mov eax, edx
                        return Ret(c);  // 006D7BBA ret
                    }
                    if (c.eax != 0) {  // 006D7BBD jz 0x006D7BCD
                        c.edx = R32(0x8CB7C8u);  // 006D7BBF mov edx, [0x008CB7C8]
                        W32(c.eax, c.edx);  // 006D7BC5 mov [eax], edx
                        c.eax = R32(0x8CB7C8u);  // 006D7BC7 mov eax, [0x008CB7C8]
                        return Ret(c);  // 006D7BCC ret
                    }
                    W32(0x8CB7C8u, c.edx);  // 006D7BCD mov [0x008CB7C8], edx
                    c.eax = c.edx;  // 006D7BD3 mov eax, edx
                    return Ret(c);  // 006D7BD5 ret
                }
                if (c.eax != 0) {  // 006D7BD8 jz 0x006D7BE8
                    c.ecx = R32(0x8CB798u);  // 006D7BDA mov ecx, [0x008CB798]
                    W32(c.eax, c.ecx);  // 006D7BE0 mov [eax], ecx
                    c.eax = R32(0x8CB798u);  // 006D7BE2 mov eax, [0x008CB798]
                    return Ret(c);  // 006D7BE7 ret
                }
                W32(0x8CB798u, c.edx);  // 006D7BE8 mov [0x008CB798], edx
                c.eax = c.edx;  // 006D7BEE mov eax, edx
                return Ret(c);  // 006D7BF0 ret
            }
            if (c.ecx != 0x7DE0D586u) {  // 006D7BF7 jz 0x006D7C20
                if (c.ecx != 0x95E17D34u) goto loc_006D7CC9;  // 006D7BFF jnz 0x006D7CC9
                if (c.eax != 0) {  // 006D7C07 jz 0x006D7C17
                    c.edx = R32(0x8CB7ECu);  // 006D7C09 mov edx, [0x008CB7EC]
                    W32(c.eax, c.edx);  // 006D7C0F mov [eax], edx
                    c.eax = R32(0x8CB7ECu);  // 006D7C11 mov eax, [0x008CB7EC]
                    return Ret(c);  // 006D7C16 ret
                }
                W32(0x8CB7ECu, c.edx);  // 006D7C17 mov [0x008CB7EC], edx
                c.eax = c.edx;  // 006D7C1D mov eax, edx
                return Ret(c);  // 006D7C1F ret
            }
            if (c.eax != 0) {  // 006D7C22 jz 0x006D7C32
                c.ecx = R32(0x8CB7BCu);  // 006D7C24 mov ecx, [0x008CB7BC]
                W32(c.eax, c.ecx);  // 006D7C2A mov [eax], ecx
                c.eax = R32(0x8CB7BCu);  // 006D7C2C mov eax, [0x008CB7BC]
                return Ret(c);  // 006D7C31 ret
            }
            W32(0x8CB7BCu, c.edx);  // 006D7C32 mov [0x008CB7BC], edx
            c.eax = c.edx;  // 006D7C38 mov eax, edx
            return Ret(c);  // 006D7C3A ret
        }
        if (c.eax != 0) {  // 006D7C3D jz 0x006D7C4D
            c.edx = R32(0x8CB7E0u);  // 006D7C3F mov edx, [0x008CB7E0]
            W32(c.eax, c.edx);  // 006D7C45 mov [eax], edx
            c.eax = R32(0x8CB7E0u);  // 006D7C47 mov eax, [0x008CB7E0]
            return Ret(c);  // 006D7C4C ret
        }
        W32(0x8CB7E0u, c.edx);  // 006D7C4D mov [0x008CB7E0], edx
        c.eax = c.edx;  // 006D7C53 mov eax, edx
        return Ret(c);  // 006D7C55 ret
    }
    if (c.ecx <= 0x995DD736u) {  // 006D7C5C jnbe 0x006D7CC1
        if (c.ecx != 0x995DD736u) {  // 006D7C5E jz 0x006D7CA6
            if (c.ecx != 0x95E17D36u) {  // 006D7C66 jz 0x006D7C8B
                if (c.ecx != 0x995DD735u) goto loc_006D7CC9;  // 006D7C6E jnz 0x006D7CC9
                if (c.eax != 0) {  // 006D7C72 jz 0x006D7C82
                    c.ecx = R32(0x8CB7B0u);  // 006D7C74 mov ecx, [0x008CB7B0]
                    W32(c.eax, c.ecx);  // 006D7C7A mov [eax], ecx
                    c.eax = R32(0x8CB7B0u);  // 006D7C7C mov eax, [0x008CB7B0]
                    return Ret(c);  // 006D7C81 ret
                }
                W32(0x8CB7B0u, c.edx);  // 006D7C82 mov [0x008CB7B0], edx
                c.eax = c.edx;  // 006D7C88 mov eax, edx
                return Ret(c);  // 006D7C8A ret
            }
            if (c.eax != 0) {  // 006D7C8D jz 0x006D7C9D
                c.edx = R32(0x8CB7D4u);  // 006D7C8F mov edx, [0x008CB7D4]
                W32(c.eax, c.edx);  // 006D7C95 mov [eax], edx
                c.eax = R32(0x8CB7D4u);  // 006D7C97 mov eax, [0x008CB7D4]
                return Ret(c);  // 006D7C9C ret
            }
            W32(0x8CB7D4u, c.edx);  // 006D7C9D mov [0x008CB7D4], edx
            c.eax = c.edx;  // 006D7CA3 mov eax, edx
            return Ret(c);  // 006D7CA5 ret
        }
        if (c.eax != 0) {  // 006D7CA8 jz 0x006D7CB8
            c.ecx = R32(0x8CB7A4u);  // 006D7CAA mov ecx, [0x008CB7A4]
            W32(c.eax, c.ecx);  // 006D7CB0 mov [eax], ecx
            c.eax = R32(0x8CB7A4u);  // 006D7CB2 mov eax, [0x008CB7A4]
            return Ret(c);  // 006D7CB7 ret
        }
        W32(0x8CB7A4u, c.edx);  // 006D7CB8 mov [0x008CB7A4], edx
        c.eax = c.edx;  // 006D7CBE mov eax, edx
        return Ret(c);  // 006D7CC0 ret
    }
    if (c.ecx == 0xDF3DBDCBu) goto loc_006D7CCC;  // 006D7CC7 jz 0x006D7CCC
loc_006D7CC9:
    c.eax = 0u;  // 006D7CC9 xor eax, eax
    return Ret(c);  // 006D7CCB ret
loc_006D7CCC:
    if (c.eax != 0) {  // 006D7CCE jz 0x006D7CDE
        c.edx = R32(0x8CB78Cu);  // 006D7CD0 mov edx, [0x008CB78C]
        W32(c.eax, c.edx);  // 006D7CD6 mov [eax], edx
        c.eax = R32(0x8CB78Cu);  // 006D7CD8 mov eax, [0x008CB78C]
        return Ret(c);  // 006D7CDD ret
    }
    W32(0x8CB78Cu, c.edx);  // 006D7CDE mov [0x008CB78C], edx
    c.eax = c.edx;  // 006D7CE4 mov eax, edx
    return Ret(c);  // 006D7CE6 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(006D7B70) { decomp::exact::LevelScript_kasserine_pass_AnimHandles_mons1_e9_drones(ctx); }
namespace decomp::exact {
// LevelScript_mons1_AnimHandles_oran_halftrack_gunner (006D7CF0): (key in ecx, out* in eax, value in edx) the oran_halftrack_gunner anim handle table of tunisia (the same code as LevelScript_tunisia_AnimHandles_oran_halftrack_gunner, 0x004B94D0, of TUNISIA)
static void LevelScript_mons1_AnimHandles_oran_halftrack_gunner(X86Context& c) {
    if (c.ecx != 0x38B194u) {  // 006D7CF6 jz 0x006D7D41
        if (c.ecx != 0x83C921C6u) {  // 006D7CFE jz 0x006D7D26
            if (c.ecx != 0x99CFB72Au) {  // 006D7D06 jz 0x006D7D0B
                c.eax = 0u;  // 006D7D08 xor eax, eax
                return Ret(c);  // 006D7D0A ret
            }
            if (c.eax != 0) {  // 006D7D0D jz 0x006D7D1D
                c.ecx = R32(0x8CB7F8u);  // 006D7D0F mov ecx, [0x008CB7F8]
                W32(c.eax, c.ecx);  // 006D7D15 mov [eax], ecx
                c.eax = R32(0x8CB7F8u);  // 006D7D17 mov eax, [0x008CB7F8]
                return Ret(c);  // 006D7D1C ret
            }
            W32(0x8CB7F8u, c.edx);  // 006D7D1D mov [0x008CB7F8], edx
            c.eax = c.edx;  // 006D7D23 mov eax, edx
            return Ret(c);  // 006D7D25 ret
        }
        if (c.eax != 0) {  // 006D7D28 jz 0x006D7D38
            c.edx = R32(0x8CB804u);  // 006D7D2A mov edx, [0x008CB804]
            W32(c.eax, c.edx);  // 006D7D30 mov [eax], edx
            c.eax = R32(0x8CB804u);  // 006D7D32 mov eax, [0x008CB804]
            return Ret(c);  // 006D7D37 ret
        }
        W32(0x8CB804u, c.edx);  // 006D7D38 mov [0x008CB804], edx
        c.eax = c.edx;  // 006D7D3E mov eax, edx
        return Ret(c);  // 006D7D40 ret
    }
    if (c.eax != 0) {  // 006D7D43 jz 0x006D7D53
        c.ecx = R32(0x8CB810u);  // 006D7D45 mov ecx, [0x008CB810]
        W32(c.eax, c.ecx);  // 006D7D4B mov [eax], ecx
        c.eax = R32(0x8CB810u);  // 006D7D4D mov eax, [0x008CB810]
        return Ret(c);  // 006D7D52 ret
    }
    W32(0x8CB810u, c.edx);  // 006D7D53 mov [0x008CB810], edx
    c.eax = c.edx;  // 006D7D59 mov eax, edx
    return Ret(c);  // 006D7D5B ret
}
}  // namespace decomp::exact
DECOMP_FUNC(006D7CF0) { decomp::exact::LevelScript_mons1_AnimHandles_oran_halftrack_gunner(ctx); }
namespace decomp::exact {
// LevelScript_kasserine_pass_AnimHandles_mons1_wounded (006D8190): (key in ecx, out* in eax, value in edx) the kasspass_wounded anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_kasspass_wounded, 0x004ED200, of KASSPASS)
static void LevelScript_kasserine_pass_AnimHandles_mons1_wounded(X86Context& c) {
    if (c.eax <= 0xDA922118u) {  // 006D8195 jnbe 0x006D824B
        if (c.eax != 0xDA922118u) {  // 006D819B jz 0x006D8231
            if (c.eax <= 0x3F0B12B7u) {  // 006D81A6 jnbe 0x006D820B
                if (c.eax != 0x3F0B12B7u) {  // 006D81A8 jz 0x006D81F1
                    if (c.eax != 0x38B194u) {  // 006D81AF jz 0x006D81D6
                        if (c.eax != 0x3EE87EEFu) goto loc_006D82B9;  // 006D81B6 jnz 0x006D82B9
                        if (c.ecx != 0) {  // 006D81BE jz 0x006D81CD
                            c.eax = R32(0x8CB9B4u);  // 006D81C0 mov eax, [0x008CB9B4]
                            W32(c.ecx, c.eax);  // 006D81C5 mov [ecx], eax
                            c.eax = R32(0x8CB9B4u);  // 006D81C7 mov eax, [0x008CB9B4]
                            return Ret(c);  // 006D81CC ret
                        }
                        W32(0x8CB9B4u, c.edx);  // 006D81CD mov [0x008CB9B4], edx
                        c.eax = c.edx;  // 006D81D3 mov eax, edx
                        return Ret(c);  // 006D81D5 ret
                    }
                    if (c.ecx != 0) {  // 006D81D8 jz 0x006D81E8
                        c.edx = R32(0x8CB978u);  // 006D81DA mov edx, [0x008CB978]
                        W32(c.ecx, c.edx);  // 006D81E0 mov [ecx], edx
                        c.eax = R32(0x8CB978u);  // 006D81E2 mov eax, [0x008CB978]
                        return Ret(c);  // 006D81E7 ret
                    }
                    W32(0x8CB978u, c.edx);  // 006D81E8 mov [0x008CB978], edx
                    c.eax = c.edx;  // 006D81EE mov eax, edx
                    return Ret(c);  // 006D81F0 ret
                }
                if (c.ecx != 0) {  // 006D81F3 jz 0x006D8202
                    c.eax = R32(0x8CB984u);  // 006D81F5 mov eax, [0x008CB984]
                    W32(c.ecx, c.eax);  // 006D81FA mov [ecx], eax
                    c.eax = R32(0x8CB984u);  // 006D81FC mov eax, [0x008CB984]
                    return Ret(c);  // 006D8201 ret
                }
                W32(0x8CB984u, c.edx);  // 006D8202 mov [0x008CB984], edx
                c.eax = c.edx;  // 006D8208 mov eax, edx
                return Ret(c);  // 006D820A ret
            }
            if (c.eax != 0x4F02C410u) goto loc_006D82B9;  // 006D8210 jnz 0x006D82B9
            if (c.ecx != 0) {  // 006D8218 jz 0x006D8228
                c.edx = R32(0x8CB9C0u);  // 006D821A mov edx, [0x008CB9C0]
                W32(c.ecx, c.edx);  // 006D8220 mov [ecx], edx
                c.eax = R32(0x8CB9C0u);  // 006D8222 mov eax, [0x008CB9C0]
                return Ret(c);  // 006D8227 ret
            }
            W32(0x8CB9C0u, c.edx);  // 006D8228 mov [0x008CB9C0], edx
            c.eax = c.edx;  // 006D822E mov eax, edx
            return Ret(c);  // 006D8230 ret
        }
        if (c.ecx != 0) {  // 006D8233 jz 0x006D8242
            c.eax = R32(0x8CB9CCu);  // 006D8235 mov eax, [0x008CB9CC]
            W32(c.ecx, c.eax);  // 006D823A mov [ecx], eax
            c.eax = R32(0x8CB9CCu);  // 006D823C mov eax, [0x008CB9CC]
            return Ret(c);  // 006D8241 ret
        }
        W32(0x8CB9CCu, c.edx);  // 006D8242 mov [0x008CB9CC], edx
        c.eax = c.edx;  // 006D8248 mov eax, edx
        return Ret(c);  // 006D824A ret
    }
    if (c.eax <= 0xE2620C80u) {  // 006D8250 jnbe 0x006D82B2
        if (c.eax != 0xE2620C80u) {  // 006D8252 jz 0x006D8297
            if (c.eax != 0xDD2FCD5Eu) {  // 006D8259 jz 0x006D827D
                if (c.eax != 0xDDC47653u) goto loc_006D82B9;  // 006D8260 jnz 0x006D82B9
                if (c.ecx != 0) {  // 006D8264 jz 0x006D8274
                    c.edx = R32(0x8CB99Cu);  // 006D8266 mov edx, [0x008CB99C]
                    W32(c.ecx, c.edx);  // 006D826C mov [ecx], edx
                    c.eax = R32(0x8CB99Cu);  // 006D826E mov eax, [0x008CB99C]
                    return Ret(c);  // 006D8273 ret
                }
                W32(0x8CB99Cu, c.edx);  // 006D8274 mov [0x008CB99C], edx
                c.eax = c.edx;  // 006D827A mov eax, edx
                return Ret(c);  // 006D827C ret
            }
            if (c.ecx != 0) {  // 006D827F jz 0x006D828E
                c.eax = R32(0x8CB9A8u);  // 006D8281 mov eax, [0x008CB9A8]
                W32(c.ecx, c.eax);  // 006D8286 mov [ecx], eax
                c.eax = R32(0x8CB9A8u);  // 006D8288 mov eax, [0x008CB9A8]
                return Ret(c);  // 006D828D ret
            }
            W32(0x8CB9A8u, c.edx);  // 006D828E mov [0x008CB9A8], edx
            c.eax = c.edx;  // 006D8294 mov eax, edx
            return Ret(c);  // 006D8296 ret
        }
        if (c.ecx != 0) {  // 006D8299 jz 0x006D82A9
            c.edx = R32(0x8CB990u);  // 006D829B mov edx, [0x008CB990]
            W32(c.ecx, c.edx);  // 006D82A1 mov [ecx], edx
            c.eax = R32(0x8CB990u);  // 006D82A3 mov eax, [0x008CB990]
            return Ret(c);  // 006D82A8 ret
        }
        W32(0x8CB990u, c.edx);  // 006D82A9 mov [0x008CB990], edx
        c.eax = c.edx;  // 006D82AF mov eax, edx
        return Ret(c);  // 006D82B1 ret
    }
    if (c.eax == 0xED298B73u) goto loc_006D82BC;  // 006D82B7 jz 0x006D82BC
loc_006D82B9:
    c.eax = 0u;  // 006D82B9 xor eax, eax
    return Ret(c);  // 006D82BB ret
loc_006D82BC:
    if (c.ecx != 0) {  // 006D82BE jz 0x006D82CD
        c.eax = R32(0x8CB96Cu);  // 006D82C0 mov eax, [0x008CB96C]
        W32(c.ecx, c.eax);  // 006D82C5 mov [ecx], eax
        c.eax = R32(0x8CB96Cu);  // 006D82C7 mov eax, [0x008CB96C]
        return Ret(c);  // 006D82CC ret
    }
    W32(0x8CB96Cu, c.edx);  // 006D82CD mov [0x008CB96C], edx
    c.eax = c.edx;  // 006D82D3 mov eax, edx
    return Ret(c);  // 006D82D5 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(006D8190) { decomp::exact::LevelScript_kasserine_pass_AnimHandles_mons1_wounded(ctx); }
namespace decomp::exact {
// LevelScript_liberator_AnimHandles_generic_human_MONS1 (006D8FE0): (key in ecx, out* in eax, value in edx) the generic_human anim handle table of liberator (the same code as LevelScript_liberator_AnimHandles_generic_human, 0x00567620, of LIBEATOR)
static void LevelScript_liberator_AnimHandles_generic_human_MONS1(X86Context& c) {
    if (c.ecx <= 0xB258C6F9u) {  // 006D8FE6 jnbe 0x006D913D
        if (c.ecx != 0xB258C6F9u) {  // 006D8FEC jz 0x006D9122
            if (c.ecx <= 0x3821817Du) {  // 006D8FF8 jnbe 0x006D90B5
                if (c.ecx != 0x3821817Du) {  // 006D8FFE jz 0x006D909A
                    if (c.ecx <= 0x2F3544BFu) {  // 006D900A jnbe 0x006D9073
                        if (c.ecx != 0x2F3544BFu) {  // 006D900C jz 0x006D9058
                            if (c.ecx != 0x38B194u) {  // 006D9014 jz 0x006D903D
                                if (c.ecx != 0x189124F2u) goto loc_006D91EB;  // 006D901C jnz 0x006D91EB
                                if (c.eax != 0) {  // 006D9024 jz 0x006D9034
                                    c.ecx = R32(0x8CBE88u);  // 006D9026 mov ecx, [0x008CBE88]
                                    W32(c.eax, c.ecx);  // 006D902C mov [eax], ecx
                                    c.eax = R32(0x8CBE88u);  // 006D902E mov eax, [0x008CBE88]
                                    return Ret(c);  // 006D9033 ret
                                }
                                W32(0x8CBE88u, c.edx);  // 006D9034 mov [0x008CBE88], edx
                                c.eax = c.edx;  // 006D903A mov eax, edx
                                return Ret(c);  // 006D903C ret
                            }
                            if (c.eax != 0) {  // 006D903F jz 0x006D904F
                                c.edx = R32(0x8CBEC4u);  // 006D9041 mov edx, [0x008CBEC4]
                                W32(c.eax, c.edx);  // 006D9047 mov [eax], edx
                                c.eax = R32(0x8CBEC4u);  // 006D9049 mov eax, [0x008CBEC4]
                                return Ret(c);  // 006D904E ret
                            }
                            W32(0x8CBEC4u, c.edx);  // 006D904F mov [0x008CBEC4], edx
                            c.eax = c.edx;  // 006D9055 mov eax, edx
                            return Ret(c);  // 006D9057 ret
                        }
                        if (c.eax != 0) {  // 006D905A jz 0x006D906A
                            c.ecx = R32(0x8CBE10u);  // 006D905C mov ecx, [0x008CBE10]
                            W32(c.eax, c.ecx);  // 006D9062 mov [eax], ecx
                            c.eax = R32(0x8CBE10u);  // 006D9064 mov eax, [0x008CBE10]
                            return Ret(c);  // 006D9069 ret
                        }
                        W32(0x8CBE10u, c.edx);  // 006D906A mov [0x008CBE10], edx
                        c.eax = c.edx;  // 006D9070 mov eax, edx
                        return Ret(c);  // 006D9072 ret
                    }
                    if (c.ecx != 0x37F34A02u) goto loc_006D91EB;  // 006D9079 jnz 0x006D91EB
                    if (c.eax != 0) {  // 006D9081 jz 0x006D9091
                        c.edx = R32(0x8CBE70u);  // 006D9083 mov edx, [0x008CBE70]
                        W32(c.eax, c.edx);  // 006D9089 mov [eax], edx
                        c.eax = R32(0x8CBE70u);  // 006D908B mov eax, [0x008CBE70]
                        return Ret(c);  // 006D9090 ret
                    }
                    W32(0x8CBE70u, c.edx);  // 006D9091 mov [0x008CBE70], edx
                    c.eax = c.edx;  // 006D9097 mov eax, edx
                    return Ret(c);  // 006D9099 ret
                }
                if (c.eax != 0) {  // 006D909C jz 0x006D90AC
                    c.ecx = R32(0x8CBE7Cu);  // 006D909E mov ecx, [0x008CBE7C]
                    W32(c.eax, c.ecx);  // 006D90A4 mov [eax], ecx
                    c.eax = R32(0x8CBE7Cu);  // 006D90A6 mov eax, [0x008CBE7C]
                    return Ret(c);  // 006D90AB ret
                }
                W32(0x8CBE7Cu, c.edx);  // 006D90AC mov [0x008CBE7C], edx
                c.eax = c.edx;  // 006D90B2 mov eax, edx
                return Ret(c);  // 006D90B4 ret
            }
            if (c.ecx != 0x6F485E11u) {  // 006D90BB jz 0x006D9107
                if (c.ecx != 0x7DE0D586u) {  // 006D90C3 jz 0x006D90EC
                    if (c.ecx != 0xA93D9EF3u) goto loc_006D91EB;  // 006D90CB jnz 0x006D91EB
                    if (c.eax != 0) {  // 006D90D3 jz 0x006D90E3
                        c.edx = R32(0x8CBE4Cu);  // 006D90D5 mov edx, [0x008CBE4C]
                        W32(c.eax, c.edx);  // 006D90DB mov [eax], edx
                        c.eax = R32(0x8CBE4Cu);  // 006D90DD mov eax, [0x008CBE4C]
                        return Ret(c);  // 006D90E2 ret
                    }
                    W32(0x8CBE4Cu, c.edx);  // 006D90E3 mov [0x008CBE4C], edx
                    c.eax = c.edx;  // 006D90E9 mov eax, edx
                    return Ret(c);  // 006D90EB ret
                }
                if (c.eax != 0) {  // 006D90EE jz 0x006D90FE
                    c.ecx = R32(0x8CBEB8u);  // 006D90F0 mov ecx, [0x008CBEB8]
                    W32(c.eax, c.ecx);  // 006D90F6 mov [eax], ecx
                    c.eax = R32(0x8CBEB8u);  // 006D90F8 mov eax, [0x008CBEB8]
                    return Ret(c);  // 006D90FD ret
                }
                W32(0x8CBEB8u, c.edx);  // 006D90FE mov [0x008CBEB8], edx
                c.eax = c.edx;  // 006D9104 mov eax, edx
                return Ret(c);  // 006D9106 ret
            }
            if (c.eax != 0) {  // 006D9109 jz 0x006D9119
                c.edx = R32(0x8CBEACu);  // 006D910B mov edx, [0x008CBEAC]
                W32(c.eax, c.edx);  // 006D9111 mov [eax], edx
                c.eax = R32(0x8CBEACu);  // 006D9113 mov eax, [0x008CBEAC]
                return Ret(c);  // 006D9118 ret
            }
            W32(0x8CBEACu, c.edx);  // 006D9119 mov [0x008CBEAC], edx
            c.eax = c.edx;  // 006D911F mov eax, edx
            return Ret(c);  // 006D9121 ret
        }
        if (c.eax != 0) {  // 006D9124 jz 0x006D9134
            c.ecx = R32(0x8CBE58u);  // 006D9126 mov ecx, [0x008CBE58]
            W32(c.eax, c.ecx);  // 006D912C mov [eax], ecx
            c.eax = R32(0x8CBE58u);  // 006D912E mov eax, [0x008CBE58]
            return Ret(c);  // 006D9133 ret
        }
        W32(0x8CBE58u, c.edx);  // 006D9134 mov [0x008CBE58], edx
        c.eax = c.edx;  // 006D913A mov eax, edx
        return Ret(c);  // 006D913C ret
    }
    if (c.ecx <= 0xDF3DBDCBu) {  // 006D9143 jnbe 0x006D91D3
        if (c.ecx != 0xDF3DBDCBu) {  // 006D9149 jz 0x006D91B8
            if (c.ecx != 0xB57F62F1u) {  // 006D9151 jz 0x006D919D
                if (c.ecx != 0xC5686EA8u) {  // 006D9159 jz 0x006D9182
                    if (c.ecx != 0xDC49456Eu) goto loc_006D91EB;  // 006D9161 jnz 0x006D91EB
                    if (c.eax != 0) {  // 006D9169 jz 0x006D9179
                        c.edx = R32(0x8CBEA0u);  // 006D916B mov edx, [0x008CBEA0]
                        W32(c.eax, c.edx);  // 006D9171 mov [eax], edx
                        c.eax = R32(0x8CBEA0u);  // 006D9173 mov eax, [0x008CBEA0]
                        return Ret(c);  // 006D9178 ret
                    }
                    W32(0x8CBEA0u, c.edx);  // 006D9179 mov [0x008CBEA0], edx
                    c.eax = c.edx;  // 006D917F mov eax, edx
                    return Ret(c);  // 006D9181 ret
                }
                if (c.eax != 0) {  // 006D9184 jz 0x006D9194
                    c.ecx = R32(0x8CBE94u);  // 006D9186 mov ecx, [0x008CBE94]
                    W32(c.eax, c.ecx);  // 006D918C mov [eax], ecx
                    c.eax = R32(0x8CBE94u);  // 006D918E mov eax, [0x008CBE94]
                    return Ret(c);  // 006D9193 ret
                }
                W32(0x8CBE94u, c.edx);  // 006D9194 mov [0x008CBE94], edx
                c.eax = c.edx;  // 006D919A mov eax, edx
                return Ret(c);  // 006D919C ret
            }
            if (c.eax != 0) {  // 006D919F jz 0x006D91AF
                c.edx = R32(0x8CBE64u);  // 006D91A1 mov edx, [0x008CBE64]
                W32(c.eax, c.edx);  // 006D91A7 mov [eax], edx
                c.eax = R32(0x8CBE64u);  // 006D91A9 mov eax, [0x008CBE64]
                return Ret(c);  // 006D91AE ret
            }
            W32(0x8CBE64u, c.edx);  // 006D91AF mov [0x008CBE64], edx
            c.eax = c.edx;  // 006D91B5 mov eax, edx
            return Ret(c);  // 006D91B7 ret
        }
        if (c.eax != 0) {  // 006D91BA jz 0x006D91CA
            c.ecx = R32(0x8CBE1Cu);  // 006D91BC mov ecx, [0x008CBE1C]
            W32(c.eax, c.ecx);  // 006D91C2 mov [eax], ecx
            c.eax = R32(0x8CBE1Cu);  // 006D91C4 mov eax, [0x008CBE1C]
            return Ret(c);  // 006D91C9 ret
        }
        W32(0x8CBE1Cu, c.edx);  // 006D91CA mov [0x008CBE1C], edx
        c.eax = c.edx;  // 006D91D0 mov eax, edx
        return Ret(c);  // 006D91D2 ret
    }
    if (c.ecx == 0xF2951618u) goto loc_006D9224;  // 006D91D9 jz 0x006D9224
    if (c.ecx == 0xF295161Bu) goto loc_006D9209;  // 006D91E1 jz 0x006D9209
    if (c.ecx == 0xFBC50A8Cu) goto loc_006D91EE;  // 006D91E9 jz 0x006D91EE
loc_006D91EB:
    c.eax = 0u;  // 006D91EB xor eax, eax
    return Ret(c);  // 006D91ED ret
loc_006D91EE:
    if (c.eax != 0) {  // 006D91F0 jz 0x006D9200
        c.edx = R32(0x8CBE28u);  // 006D91F2 mov edx, [0x008CBE28]
        W32(c.eax, c.edx);  // 006D91F8 mov [eax], edx
        c.eax = R32(0x8CBE28u);  // 006D91FA mov eax, [0x008CBE28]
        return Ret(c);  // 006D91FF ret
    }
    W32(0x8CBE28u, c.edx);  // 006D9200 mov [0x008CBE28], edx
    c.eax = c.edx;  // 006D9206 mov eax, edx
    return Ret(c);  // 006D9208 ret
loc_006D9209:
    if (c.eax != 0) {  // 006D920B jz 0x006D921B
        c.ecx = R32(0x8CBE34u);  // 006D920D mov ecx, [0x008CBE34]
        W32(c.eax, c.ecx);  // 006D9213 mov [eax], ecx
        c.eax = R32(0x8CBE34u);  // 006D9215 mov eax, [0x008CBE34]
        return Ret(c);  // 006D921A ret
    }
    W32(0x8CBE34u, c.edx);  // 006D921B mov [0x008CBE34], edx
    c.eax = c.edx;  // 006D9221 mov eax, edx
    return Ret(c);  // 006D9223 ret
loc_006D9224:
    if (c.eax != 0) {  // 006D9226 jz 0x006D9236
        c.edx = R32(0x8CBE40u);  // 006D9228 mov edx, [0x008CBE40]
        W32(c.eax, c.edx);  // 006D922E mov [eax], edx
        c.eax = R32(0x8CBE40u);  // 006D9230 mov eax, [0x008CBE40]
        return Ret(c);  // 006D9235 ret
    }
    W32(0x8CBE40u, c.edx);  // 006D9236 mov [0x008CBE40], edx
    c.eax = c.edx;  // 006D923C mov eax, edx
    return Ret(c);  // 006D923E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(006D8FE0) { decomp::exact::LevelScript_liberator_AnimHandles_generic_human_MONS1(ctx); }
namespace decomp::exact {
// LevelScript_kasserine_AnimHandles_kasserine_drones_MONS1 (006D9240): (key in ecx, out* in eax, value in edx) the kasserine_drones anim handle table (the same code as LevelScript_kasserine_AnimHandles_kasserine_drones, 0x00536CA0, of KASSRINE)
static void LevelScript_kasserine_AnimHandles_kasserine_drones_MONS1(X86Context& c) {
    if (c.eax <= 0x7D47EEA4u) {  // 006D9245 jnbe 0x006D93B7
        if (c.eax != 0x7D47EEA4u) {  // 006D924B jz 0x006D939C
            if (c.eax <= 0x671D0A9Bu) {  // 006D9256 jnbe 0x006D930C
                if (c.eax != 0x671D0A9Bu) {  // 006D925C jz 0x006D92F2
                    if (c.eax <= 0x671D0A98u) {  // 006D9267 jnbe 0x006D92CC
                        if (c.eax != 0x671D0A98u) {  // 006D9269 jz 0x006D92B2
                            if (c.eax != 0x28CD8C53u) {  // 006D9270 jz 0x006D9297
                                if (c.eax != 0x2F3544BFu) goto loc_006D9483;  // 006D9277 jnz 0x006D9483
                                if (c.ecx != 0) {  // 006D927F jz 0x006D928E
                                    c.eax = R32(0x8CBEF4u);  // 006D9281 mov eax, [0x008CBEF4]
                                    W32(c.ecx, c.eax);  // 006D9286 mov [ecx], eax
                                    c.eax = R32(0x8CBEF4u);  // 006D9288 mov eax, [0x008CBEF4]
                                    return Ret(c);  // 006D928D ret
                                }
                                W32(0x8CBEF4u, c.edx);  // 006D928E mov [0x008CBEF4], edx
                                c.eax = c.edx;  // 006D9294 mov eax, edx
                                return Ret(c);  // 006D9296 ret
                            }
                            if (c.ecx != 0) {  // 006D9299 jz 0x006D92A9
                                c.edx = R32(0x8CBF3Cu);  // 006D929B mov edx, [0x008CBF3C]
                                W32(c.ecx, c.edx);  // 006D92A1 mov [ecx], edx
                                c.eax = R32(0x8CBF3Cu);  // 006D92A3 mov eax, [0x008CBF3C]
                                return Ret(c);  // 006D92A8 ret
                            }
                            W32(0x8CBF3Cu, c.edx);  // 006D92A9 mov [0x008CBF3C], edx
                            c.eax = c.edx;  // 006D92AF mov eax, edx
                            return Ret(c);  // 006D92B1 ret
                        }
                        if (c.ecx != 0) {  // 006D92B4 jz 0x006D92C3
                            c.eax = R32(0x8CBF24u);  // 006D92B6 mov eax, [0x008CBF24]
                            W32(c.ecx, c.eax);  // 006D92BB mov [ecx], eax
                            c.eax = R32(0x8CBF24u);  // 006D92BD mov eax, [0x008CBF24]
                            return Ret(c);  // 006D92C2 ret
                        }
                        W32(0x8CBF24u, c.edx);  // 006D92C3 mov [0x008CBF24], edx
                        c.eax = c.edx;  // 006D92C9 mov eax, edx
                        return Ret(c);  // 006D92CB ret
                    }
                    if (c.eax != 0x671D0A99u) goto loc_006D9483;  // 006D92D1 jnz 0x006D9483
                    if (c.ecx != 0) {  // 006D92D9 jz 0x006D92E9
                        c.edx = R32(0x8CBF30u);  // 006D92DB mov edx, [0x008CBF30]
                        W32(c.ecx, c.edx);  // 006D92E1 mov [ecx], edx
                        c.eax = R32(0x8CBF30u);  // 006D92E3 mov eax, [0x008CBF30]
                        return Ret(c);  // 006D92E8 ret
                    }
                    W32(0x8CBF30u, c.edx);  // 006D92E9 mov [0x008CBF30], edx
                    c.eax = c.edx;  // 006D92EF mov eax, edx
                    return Ret(c);  // 006D92F1 ret
                }
                if (c.ecx != 0) {  // 006D92F4 jz 0x006D9303
                    c.eax = R32(0x8CBF18u);  // 006D92F6 mov eax, [0x008CBF18]
                    W32(c.ecx, c.eax);  // 006D92FB mov [ecx], eax
                    c.eax = R32(0x8CBF18u);  // 006D92FD mov eax, [0x008CBF18]
                    return Ret(c);  // 006D9302 ret
                }
                W32(0x8CBF18u, c.edx);  // 006D9303 mov [0x008CBF18], edx
                c.eax = c.edx;  // 006D9309 mov eax, edx
                return Ret(c);  // 006D930B ret
            }
            if (c.eax <= 0x7D372122u) {  // 006D9311 jnbe 0x006D9377
                if (c.eax != 0x7D372122u) {  // 006D9313 jz 0x006D935C
                    if (c.eax != 0x75967325u) {  // 006D931A jz 0x006D9342
                        if (c.eax != 0x7C3F6E78u) goto loc_006D9483;  // 006D9321 jnz 0x006D9483
                        if (c.ecx != 0) {  // 006D9329 jz 0x006D9339
                            c.edx = R32(0x8CBF0Cu);  // 006D932B mov edx, [0x008CBF0C]
                            W32(c.ecx, c.edx);  // 006D9331 mov [ecx], edx
                            c.eax = R32(0x8CBF0Cu);  // 006D9333 mov eax, [0x008CBF0C]
                            return Ret(c);  // 006D9338 ret
                        }
                        W32(0x8CBF0Cu, c.edx);  // 006D9339 mov [0x008CBF0C], edx
                        c.eax = c.edx;  // 006D933F mov eax, edx
                        return Ret(c);  // 006D9341 ret
                    }
                    if (c.ecx != 0) {  // 006D9344 jz 0x006D9353
                        c.eax = R32(0x8CBEE8u);  // 006D9346 mov eax, [0x008CBEE8]
                        W32(c.ecx, c.eax);  // 006D934B mov [ecx], eax
                        c.eax = R32(0x8CBEE8u);  // 006D934D mov eax, [0x008CBEE8]
                        return Ret(c);  // 006D9352 ret
                    }
                    W32(0x8CBEE8u, c.edx);  // 006D9353 mov [0x008CBEE8], edx
                    c.eax = c.edx;  // 006D9359 mov eax, edx
                    return Ret(c);  // 006D935B ret
                }
                if (c.ecx != 0) {  // 006D935E jz 0x006D936E
                    c.edx = R32(0x8CBF78u);  // 006D9360 mov edx, [0x008CBF78]
                    W32(c.ecx, c.edx);  // 006D9366 mov [ecx], edx
                    c.eax = R32(0x8CBF78u);  // 006D9368 mov eax, [0x008CBF78]
                    return Ret(c);  // 006D936D ret
                }
                W32(0x8CBF78u, c.edx);  // 006D936E mov [0x008CBF78], edx
                c.eax = c.edx;  // 006D9374 mov eax, edx
                return Ret(c);  // 006D9376 ret
            }
            if (c.eax != 0x7D37213Cu) goto loc_006D9483;  // 006D937C jnz 0x006D9483
            if (c.ecx != 0) {  // 006D9384 jz 0x006D9393
                c.eax = R32(0x8CBF54u);  // 006D9386 mov eax, [0x008CBF54]
                W32(c.ecx, c.eax);  // 006D938B mov [ecx], eax
                c.eax = R32(0x8CBF54u);  // 006D938D mov eax, [0x008CBF54]
                return Ret(c);  // 006D9392 ret
            }
            W32(0x8CBF54u, c.edx);  // 006D9393 mov [0x008CBF54], edx
            c.eax = c.edx;  // 006D9399 mov eax, edx
            return Ret(c);  // 006D939B ret
        }
        if (c.ecx != 0) {  // 006D939E jz 0x006D93AE
            c.edx = R32(0x8CBF48u);  // 006D93A0 mov edx, [0x008CBF48]
            W32(c.ecx, c.edx);  // 006D93A6 mov [ecx], edx
            c.eax = R32(0x8CBF48u);  // 006D93A8 mov eax, [0x008CBF48]
            return Ret(c);  // 006D93AD ret
        }
        W32(0x8CBF48u, c.edx);  // 006D93AE mov [0x008CBF48], edx
        c.eax = c.edx;  // 006D93B4 mov eax, edx
        return Ret(c);  // 006D93B6 ret
    }
    if (c.eax <= 0xB57F62F1u) {  // 006D93BC jnbe 0x006D946E
        if (c.eax != 0xB57F62F1u) {  // 006D93C2 jz 0x006D9454
            if (c.eax <= 0x90908C4Fu) {  // 006D93CD jnbe 0x006D9432
                if (c.eax != 0x90908C4Fu) {  // 006D93CF jz 0x006D9418
                    if (c.eax != 0x83E2EB2Fu) {  // 006D93D6 jz 0x006D93FD
                        if (c.eax != 0x8BACB341u) goto loc_006D9483;  // 006D93DD jnz 0x006D9483
                        if (c.ecx != 0) {  // 006D93E5 jz 0x006D93F4
                            c.eax = R32(0x8CBEDCu);  // 006D93E7 mov eax, [0x008CBEDC]
                            W32(c.ecx, c.eax);  // 006D93EC mov [ecx], eax
                            c.eax = R32(0x8CBEDCu);  // 006D93EE mov eax, [0x008CBEDC]
                            return Ret(c);  // 006D93F3 ret
                        }
                        W32(0x8CBEDCu, c.edx);  // 006D93F4 mov [0x008CBEDC], edx
                        c.eax = c.edx;  // 006D93FA mov eax, edx
                        return Ret(c);  // 006D93FC ret
                    }
                    if (c.ecx != 0) {  // 006D93FF jz 0x006D940F
                        c.edx = R32(0x8CBED0u);  // 006D9401 mov edx, [0x008CBED0]
                        W32(c.ecx, c.edx);  // 006D9407 mov [ecx], edx
                        c.eax = R32(0x8CBED0u);  // 006D9409 mov eax, [0x008CBED0]
                        return Ret(c);  // 006D940E ret
                    }
                    W32(0x8CBED0u, c.edx);  // 006D940F mov [0x008CBED0], edx
                    c.eax = c.edx;  // 006D9415 mov eax, edx
                    return Ret(c);  // 006D9417 ret
                }
                if (c.ecx != 0) {  // 006D941A jz 0x006D9429
                    c.eax = R32(0x8CBF90u);  // 006D941C mov eax, [0x008CBF90]
                    W32(c.ecx, c.eax);  // 006D9421 mov [ecx], eax
                    c.eax = R32(0x8CBF90u);  // 006D9423 mov eax, [0x008CBF90]
                    return Ret(c);  // 006D9428 ret
                }
                W32(0x8CBF90u, c.edx);  // 006D9429 mov [0x008CBF90], edx
                c.eax = c.edx;  // 006D942F mov eax, edx
                return Ret(c);  // 006D9431 ret
            }
            if (c.eax != 0x909F8C4Fu) goto loc_006D9483;  // 006D9437 jnz 0x006D9483
            if (c.ecx != 0) {  // 006D943B jz 0x006D944B
                c.edx = R32(0x8CBF6Cu);  // 006D943D mov edx, [0x008CBF6C]
                W32(c.ecx, c.edx);  // 006D9443 mov [ecx], edx
                c.eax = R32(0x8CBF6Cu);  // 006D9445 mov eax, [0x008CBF6C]
                return Ret(c);  // 006D944A ret
            }
            W32(0x8CBF6Cu, c.edx);  // 006D944B mov [0x008CBF6C], edx
            c.eax = c.edx;  // 006D9451 mov eax, edx
            return Ret(c);  // 006D9453 ret
        }
        if (c.ecx != 0) {  // 006D9456 jz 0x006D9465
            c.eax = R32(0x8CBF9Cu);  // 006D9458 mov eax, [0x008CBF9C]
            W32(c.ecx, c.eax);  // 006D945D mov [ecx], eax
            c.eax = R32(0x8CBF9Cu);  // 006D945F mov eax, [0x008CBF9C]
            return Ret(c);  // 006D9464 ret
        }
        W32(0x8CBF9Cu, c.edx);  // 006D9465 mov [0x008CBF9C], edx
        c.eax = c.edx;  // 006D946B mov eax, edx
        return Ret(c);  // 006D946D ret
    }
    if (c.eax == 0xC4C2DE13u) goto loc_006D94BB;  // 006D9473 jz 0x006D94BB
    if (c.eax == 0xDC8484BAu) goto loc_006D94A1;  // 006D947A jz 0x006D94A1
    if (c.eax == 0xDC84FCBAu) goto loc_006D9486;  // 006D9481 jz 0x006D9486
loc_006D9483:
    c.eax = 0u;  // 006D9483 xor eax, eax
    return Ret(c);  // 006D9485 ret
loc_006D9486:
    if (c.ecx != 0) {  // 006D9488 jz 0x006D9498
        c.edx = R32(0x8CBF60u);  // 006D948A mov edx, [0x008CBF60]
        W32(c.ecx, c.edx);  // 006D9490 mov [ecx], edx
        c.eax = R32(0x8CBF60u);  // 006D9492 mov eax, [0x008CBF60]
        return Ret(c);  // 006D9497 ret
    }
    W32(0x8CBF60u, c.edx);  // 006D9498 mov [0x008CBF60], edx
    c.eax = c.edx;  // 006D949E mov eax, edx
    return Ret(c);  // 006D94A0 ret
loc_006D94A1:
    if (c.ecx != 0) {  // 006D94A3 jz 0x006D94B2
        c.eax = R32(0x8CBF84u);  // 006D94A5 mov eax, [0x008CBF84]
        W32(c.ecx, c.eax);  // 006D94AA mov [ecx], eax
        c.eax = R32(0x8CBF84u);  // 006D94AC mov eax, [0x008CBF84]
        return Ret(c);  // 006D94B1 ret
    }
    W32(0x8CBF84u, c.edx);  // 006D94B2 mov [0x008CBF84], edx
    c.eax = c.edx;  // 006D94B8 mov eax, edx
    return Ret(c);  // 006D94BA ret
loc_006D94BB:
    if (c.ecx != 0) {  // 006D94BD jz 0x006D94CD
        c.edx = R32(0x8CBF00u);  // 006D94BF mov edx, [0x008CBF00]
        W32(c.ecx, c.edx);  // 006D94C5 mov [ecx], edx
        c.eax = R32(0x8CBF00u);  // 006D94C7 mov eax, [0x008CBF00]
        return Ret(c);  // 006D94CC ret
    }
    W32(0x8CBF00u, c.edx);  // 006D94CD mov [0x008CBF00], edx
    c.eax = c.edx;  // 006D94D3 mov eax, edx
    return Ret(c);  // 006D94D5 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(006D9240) { decomp::exact::LevelScript_kasserine_AnimHandles_kasserine_drones_MONS1(ctx); }
namespace decomp::exact {
// LevelScript_mons1_AnimHandles_oran_halftrack_gunner_6D94E0 (006D94E0): (key in ecx, out* in eax, value in edx) the oran_halftrack_gunner anim handle table of tunisia (the same code as LevelScript_tunisia_AnimHandles_oran_halftrack_gunner, 0x004B94D0, of TUNISIA)
static void LevelScript_mons1_AnimHandles_oran_halftrack_gunner_6D94E0(X86Context& c) {
    if (c.ecx != 0x46F56557u) {  // 006D94E6 jz 0x006D9531
        if (c.ecx != 0x995DD735u) {  // 006D94EE jz 0x006D9516
            if (c.ecx != 0x995DD736u) {  // 006D94F6 jz 0x006D94FB
                c.eax = 0u;  // 006D94F8 xor eax, eax
                return Ret(c);  // 006D94FA ret
            }
            if (c.eax != 0) {  // 006D94FD jz 0x006D950D
                c.ecx = R32(0x8CBFB4u);  // 006D94FF mov ecx, [0x008CBFB4]
                W32(c.eax, c.ecx);  // 006D9505 mov [eax], ecx
                c.eax = R32(0x8CBFB4u);  // 006D9507 mov eax, [0x008CBFB4]
                return Ret(c);  // 006D950C ret
            }
            W32(0x8CBFB4u, c.edx);  // 006D950D mov [0x008CBFB4], edx
            c.eax = c.edx;  // 006D9513 mov eax, edx
            return Ret(c);  // 006D9515 ret
        }
        if (c.eax != 0) {  // 006D9518 jz 0x006D9528
            c.edx = R32(0x8CBFC0u);  // 006D951A mov edx, [0x008CBFC0]
            W32(c.eax, c.edx);  // 006D9520 mov [eax], edx
            c.eax = R32(0x8CBFC0u);  // 006D9522 mov eax, [0x008CBFC0]
            return Ret(c);  // 006D9527 ret
        }
        W32(0x8CBFC0u, c.edx);  // 006D9528 mov [0x008CBFC0], edx
        c.eax = c.edx;  // 006D952E mov eax, edx
        return Ret(c);  // 006D9530 ret
    }
    if (c.eax != 0) {  // 006D9533 jz 0x006D9543
        c.ecx = R32(0x8CBFA8u);  // 006D9535 mov ecx, [0x008CBFA8]
        W32(c.eax, c.ecx);  // 006D953B mov [eax], ecx
        c.eax = R32(0x8CBFA8u);  // 006D953D mov eax, [0x008CBFA8]
        return Ret(c);  // 006D9542 ret
    }
    W32(0x8CBFA8u, c.edx);  // 006D9543 mov [0x008CBFA8], edx
    c.eax = c.edx;  // 006D9549 mov eax, edx
    return Ret(c);  // 006D954B ret
}
}  // namespace decomp::exact
DECOMP_FUNC(006D94E0) { decomp::exact::LevelScript_mons1_AnimHandles_oran_halftrack_gunner_6D94E0(ctx); }
namespace decomp::exact {
// LevelScript_kasserine_pass_AnimHandles_mons1_truck_loaders (006D9550): (key in ecx, out* in eax, value in edx) the kasspass_truck_loaders anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_kasspass_truck_loaders, 0x004EC150, of KASSPASS)
static void LevelScript_kasserine_pass_AnimHandles_mons1_truck_loaders(X86Context& c) {
    if (c.ecx != 0xD2FB844Eu) {  // 006D9556 jz 0x006D957E
        if (c.ecx != 0xFB19B1D4u) {  // 006D955E jz 0x006D9563
            c.eax = 0u;  // 006D9560 xor eax, eax
            return Ret(c);  // 006D9562 ret
        }
        if (c.eax != 0) {  // 006D9565 jz 0x006D9575
            c.ecx = R32(0x8CBFCCu);  // 006D9567 mov ecx, [0x008CBFCC]
            W32(c.eax, c.ecx);  // 006D956D mov [eax], ecx
            c.eax = R32(0x8CBFCCu);  // 006D956F mov eax, [0x008CBFCC]
            return Ret(c);  // 006D9574 ret
        }
        W32(0x8CBFCCu, c.edx);  // 006D9575 mov [0x008CBFCC], edx
        c.eax = c.edx;  // 006D957B mov eax, edx
        return Ret(c);  // 006D957D ret
    }
    if (c.eax != 0) {  // 006D9580 jz 0x006D9590
        c.edx = R32(0x8CBFD8u);  // 006D9582 mov edx, [0x008CBFD8]
        W32(c.eax, c.edx);  // 006D9588 mov [eax], edx
        c.eax = R32(0x8CBFD8u);  // 006D958A mov eax, [0x008CBFD8]
        return Ret(c);  // 006D958F ret
    }
    W32(0x8CBFD8u, c.edx);  // 006D9590 mov [0x008CBFD8], edx
    c.eax = c.edx;  // 006D9596 mov eax, edx
    return Ret(c);  // 006D9598 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(006D9550) { decomp::exact::LevelScript_kasserine_pass_AnimHandles_mons1_truck_loaders(ctx); }
DECOMP_FUNC(006D99B0) { decomp::LevelScript_mons1_AnimHandles_mons1_drone(ctx); }
DECOMP_FUNC(006D9C90) { decomp::LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_MONS1_6D9C90(ctx); }
DECOMP_FUNC(006DA190) { decomp::BroLvl_mons1_AnimCallByNames(ctx); }
DECOMP_FUNC(006DA7A0) { decomp::BroLvl_mons1_AttachM1ToRightHand(ctx); }
DECOMP_FUNC(006DA860) { decomp::BroLvl_mons1_DetachM1FromRightHand(ctx); }
DECOMP_FUNC(006DB030) { decomp::BroLvl_mons1_MuzzleFlashShot(ctx); }
DECOMP_FUNC(006DEF50) { decomp::BroLvl_mons1_CallSlot922414(ctx); }
DECOMP_FUNC(006DFA30) { decomp::ScrField_fire_sound_IsDefined_MONS1(ctx); }
DECOMP_FUNC(006DFA80) { decomp::BroLvl_mons1_SetKeyField_BEE60(ctx); }
DECOMP_FUNC(006DFAC0) { decomp::ScrField_hc17829fb_IsDefined_MONS1(ctx); }
DECOMP_FUNC(006DFB20) { decomp::BroLvl_mons1_SetKeyField_BEE60_6DFB20(ctx); }
DECOMP_FUNC(006DFCE0) { decomp::BroLvl_mons1_SetKeyField_BEE60_6DFCE0(ctx); }
DECOMP_FUNC(006DFD20) { decomp::ScrField_hc17829fb_IsDefined_MONS1_6DFD20(ctx); }
DECOMP_FUNC(006DFD80) { decomp::ScrField_hefb05f93_MONS1(ctx); }
DECOMP_FUNC(006DFF00) { decomp::ScrField_fire_sound_IsDefined_MONS1_6DFF00(ctx); }
DECOMP_FUNC(006DFF50) { decomp::BroLvl_mons1_SetKeyField_BEE60_6DFF50(ctx); }
DECOMP_FUNC(006E01B0) { decomp::ScrField_hefb05f93_MONS1_6E01B0(ctx); }
DECOMP_FUNC(006E0200) { decomp::BroLvl_mons1_SetKeyField_BEE60_6E0200(ctx); }
DECOMP_FUNC(006E0280) { decomp::ScrField_hefb05f93_MONS1_6E0280(ctx); }
DECOMP_FUNC(006E0460) { decomp::BroLvl_mons1_SetKeyField_BEE60_6E0460(ctx); }
DECOMP_FUNC(006E0580) { decomp::ScrField_fire_sound_IsDefined_MONS1_6E0580(ctx); }
DECOMP_FUNC(006E0870) { decomp::ScrField_fire_sound_IsDefined_MONS1_6E0870(ctx); }
DECOMP_FUNC(006E0910) { decomp::ScrField_hefb05f93_MONS1_6E0910(ctx); }
DECOMP_FUNC(006E2E50) { decomp::BroLvl_mons1_SetKeyFieldAndNotify(ctx); }
DECOMP_FUNC(006E5AF0) { decomp::BroLvl_mons1_SetKeyField_BEE60_6E5AF0(ctx); }
DECOMP_FUNC(006E5B30) { decomp::BroLvl_mons1_SetKeyField_BEE60_6E5B30(ctx); }
DECOMP_FUNC(0070EED0) { decomp::BroLvl_mons1_RegisterQuad50Anims_70EED0(ctx); }
DECOMP_FUNC(0070EF80) { decomp::BroLvl_mons1_RegisterQuad50Anims_70EF80(ctx); }
DECOMP_FUNC(006ECEF0) { decomp::BroLvl_mons1_AliveSetGoalEntityLoop(ctx); }
DECOMP_FUNC(006ECF70) { decomp::BroLvl_kasserine_StartThreadsLoop_MONS1(ctx); }
DECOMP_FUNC(006EDC30) { decomp::BroLvl_mons1_ActorSetFloat82cLoop(ctx); }
DECOMP_FUNC(006EE210) { decomp::BroLvl_mons1_CopyEntArrays(ctx); }
DECOMP_FUNC(006EE300) { decomp::BroLvl_mons1_CheckAxisAgainstPlayer(ctx); }
DECOMP_FUNC(006EEE10) { decomp::BroLvl_mons1_DeleteGarbage(ctx); }
DECOMP_FUNC(006EEF00) { decomp::BroLvl_mons1_DeleteGarbage_6EEF00(ctx); }
