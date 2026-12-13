// renderer / shaders, agent 1 round 19: the shader modules' small functions (each shader's reference factory and
// placement constructor, its pass setup, a few deleting destructors, the ocean's constant getters, the culling
// tests and the shared shader assembly), drafted by tools/decomp/draft.py and reviewed line by line against the
// game's listing (each line keeps the instruction it comes from): the same registers, pushes and return addresses
// as the game. Named from the shader names their modules use.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// cdGunSight_NewRef (00047F00): (the target, ret 4) the cdGunSight shader's 8-byte reference (Mem_AlignedAlloc) with the vtable 0x7B441C and the target at +4; returns it
void cdGunSight_NewRef(X86Context& c) {
    Push(c, 0x0u);  // 00047F00 push 0x00
    Push(c, 0x4u);  // 00047F02 push 0x04
    Push(c, 0x8u);  // 00047F04 push 0x08
    CallAt(c, 0x00093950, 0x00047F0B);  // 00047F06 call 0x00093950
    c.esp = c.esp + 0xCu;  // 00047F0B add esp, 0x0C
    if (c.eax != 0) {  // 00047F10 jz 0x00047F22
        c.ecx = R32(c.esp + 0x4u);  // 00047F12 mov ecx, [esp+0x04]
        W32(c.eax, 0x7B441Cu);  // 00047F16 mov dword ptr [eax], 0x7B441C
        W32(c.eax + 0x4u, c.ecx);  // 00047F1C mov [eax+0x04], ecx
        return Ret(c, 0x4);  // 00047F1F ret 0x04
    }
    c.edx = R32(c.esp + 0x4u);  // 00047F22 mov edx, [esp+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00047F26 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 00047F29 ret 0x04
}

// cdGun_NewRef (00048660): (the target, ret 4) the cdGun shader's 8-byte reference (Mem_AlignedAlloc) with the vtable 0x7B46F4 and the target at +4; returns it
void cdGun_NewRef(X86Context& c) {
    Push(c, 0x0u);  // 00048660 push 0x00
    Push(c, 0x4u);  // 00048662 push 0x04
    Push(c, 0x8u);  // 00048664 push 0x08
    CallAt(c, 0x00093950, 0x0004866B);  // 00048666 call 0x00093950
    c.esp = c.esp + 0xCu;  // 0004866B add esp, 0x0C
    if (c.eax != 0) {  // 00048670 jz 0x00048682
        c.ecx = R32(c.esp + 0x4u);  // 00048672 mov ecx, [esp+0x04]
        W32(c.eax, 0x7B46F4u);  // 00048676 mov dword ptr [eax], 0x7B46F4
        W32(c.eax + 0x4u, c.ecx);  // 0004867C mov [eax+0x04], ecx
        return Ret(c, 0x4);  // 0004867F ret 0x04
    }
    c.edx = R32(c.esp + 0x4u);  // 00048682 mov edx, [esp+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00048686 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 00048689 ret 0x04
}

// cdGlass_NewRef (00049250): (the target, ret 4) the cdGlass shader's 8-byte reference (Mem_AlignedAlloc) with the vtable 0x7B49C4 and the target at +4; returns it
void cdGlass_NewRef(X86Context& c) {
    Push(c, 0x0u);  // 00049250 push 0x00
    Push(c, 0x4u);  // 00049252 push 0x04
    Push(c, 0x8u);  // 00049254 push 0x08
    CallAt(c, 0x00093950, 0x0004925B);  // 00049256 call 0x00093950
    c.esp = c.esp + 0xCu;  // 0004925B add esp, 0x0C
    if (c.eax != 0) {  // 00049260 jz 0x00049272
        c.ecx = R32(c.esp + 0x4u);  // 00049262 mov ecx, [esp+0x04]
        W32(c.eax, 0x7B49C4u);  // 00049266 mov dword ptr [eax], 0x7B49C4
        W32(c.eax + 0x4u, c.ecx);  // 0004926C mov [eax+0x04], ecx
        return Ret(c, 0x4);  // 0004926F ret 0x04
    }
    c.edx = R32(c.esp + 0x4u);  // 00049272 mov edx, [esp+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00049276 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 00049279 ret 0x04
}

// cdSimpleAlpha_NewRef (0004A9C0): (the target, ret 4) the cdSimpleAlpha shader's 8-byte reference (Mem_AlignedAlloc) with the vtable 0x7B4CAC and the target at +4; returns it
void cdSimpleAlpha_NewRef(X86Context& c) {
    Push(c, 0x0u);  // 0004A9C0 push 0x00
    Push(c, 0x4u);  // 0004A9C2 push 0x04
    Push(c, 0x8u);  // 0004A9C4 push 0x08
    CallAt(c, 0x00093950, 0x0004A9CB);  // 0004A9C6 call 0x00093950
    c.esp = c.esp + 0xCu;  // 0004A9CB add esp, 0x0C
    if (c.eax != 0) {  // 0004A9D0 jz 0x0004A9E2
        c.ecx = R32(c.esp + 0x4u);  // 0004A9D2 mov ecx, [esp+0x04]
        W32(c.eax, 0x7B4CACu);  // 0004A9D6 mov dword ptr [eax], 0x7B4CAC
        W32(c.eax + 0x4u, c.ecx);  // 0004A9DC mov [eax+0x04], ecx
        return Ret(c, 0x4);  // 0004A9DF ret 0x04
    }
    c.edx = R32(c.esp + 0x4u);  // 0004A9E2 mov edx, [esp+0x04]
    W32(c.eax + 0x4u, c.edx);  // 0004A9E6 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 0004A9E9 ret 0x04
}

// cdPropeller_NewRef (0004B140): (the target, ret 4) the cdPropeller shader's 8-byte reference (Mem_AlignedAlloc) with the vtable 0x7B4F88 and the target at +4; returns it
void cdPropeller_NewRef(X86Context& c) {
    Push(c, 0x0u);  // 0004B140 push 0x00
    Push(c, 0x4u);  // 0004B142 push 0x04
    Push(c, 0x8u);  // 0004B144 push 0x08
    CallAt(c, 0x00093950, 0x0004B14B);  // 0004B146 call 0x00093950
    c.esp = c.esp + 0xCu;  // 0004B14B add esp, 0x0C
    if (c.eax != 0) {  // 0004B150 jz 0x0004B162
        c.ecx = R32(c.esp + 0x4u);  // 0004B152 mov ecx, [esp+0x04]
        W32(c.eax, 0x7B4F88u);  // 0004B156 mov dword ptr [eax], 0x7B4F88
        W32(c.eax + 0x4u, c.ecx);  // 0004B15C mov [eax+0x04], ecx
        return Ret(c, 0x4);  // 0004B15F ret 0x04
    }
    c.edx = R32(c.esp + 0x4u);  // 0004B162 mov edx, [esp+0x04]
    W32(c.eax + 0x4u, c.edx);  // 0004B166 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 0004B169 ret 0x04
}

// cdDecal_NewRef (0004B900): (the target, ret 4) the cdDecal shader's 8-byte reference (Mem_AlignedAlloc) with the vtable 0x7B5254 and the target at +4; returns it
void cdDecal_NewRef(X86Context& c) {
    Push(c, 0x0u);  // 0004B900 push 0x00
    Push(c, 0x4u);  // 0004B902 push 0x04
    Push(c, 0x8u);  // 0004B904 push 0x08
    CallAt(c, 0x00093950, 0x0004B90B);  // 0004B906 call 0x00093950
    c.esp = c.esp + 0xCu;  // 0004B90B add esp, 0x0C
    if (c.eax != 0) {  // 0004B910 jz 0x0004B922
        c.ecx = R32(c.esp + 0x4u);  // 0004B912 mov ecx, [esp+0x04]
        W32(c.eax, 0x7B5254u);  // 0004B916 mov dword ptr [eax], 0x7B5254
        W32(c.eax + 0x4u, c.ecx);  // 0004B91C mov [eax+0x04], ecx
        return Ret(c, 0x4);  // 0004B91F ret 0x04
    }
    c.edx = R32(c.esp + 0x4u);  // 0004B922 mov edx, [esp+0x04]
    W32(c.eax + 0x4u, c.edx);  // 0004B926 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 0004B929 ret 0x04
}

// cdChar_NewRef (0004C040): (the target, ret 4) the cdChar shader's 8-byte reference (Mem_AlignedAlloc) with the vtable 0x7B551C and the target at +4; returns it
void cdChar_NewRef(X86Context& c) {
    Push(c, 0x0u);  // 0004C040 push 0x00
    Push(c, 0x4u);  // 0004C042 push 0x04
    Push(c, 0x8u);  // 0004C044 push 0x08
    CallAt(c, 0x00093950, 0x0004C04B);  // 0004C046 call 0x00093950
    c.esp = c.esp + 0xCu;  // 0004C04B add esp, 0x0C
    if (c.eax != 0) {  // 0004C050 jz 0x0004C062
        c.ecx = R32(c.esp + 0x4u);  // 0004C052 mov ecx, [esp+0x04]
        W32(c.eax, 0x7B551Cu);  // 0004C056 mov dword ptr [eax], 0x7B551C
        W32(c.eax + 0x4u, c.ecx);  // 0004C05C mov [eax+0x04], ecx
        return Ret(c, 0x4);  // 0004C05F ret 0x04
    }
    c.edx = R32(c.esp + 0x4u);  // 0004C062 mov edx, [esp+0x04]
    W32(c.eax + 0x4u, c.edx);  // 0004C066 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 0004C069 ret 0x04
}

// cdPrelit_NewRef (0004C7B0): (the target, ret 4) the cdPrelit shader's 8-byte reference (Mem_AlignedAlloc) with the vtable 0x7B57F8 and the target at +4; returns it
void cdPrelit_NewRef(X86Context& c) {
    Push(c, 0x0u);  // 0004C7B0 push 0x00
    Push(c, 0x4u);  // 0004C7B2 push 0x04
    Push(c, 0x8u);  // 0004C7B4 push 0x08
    CallAt(c, 0x00093950, 0x0004C7BB);  // 0004C7B6 call 0x00093950
    c.esp = c.esp + 0xCu;  // 0004C7BB add esp, 0x0C
    if (c.eax != 0) {  // 0004C7C0 jz 0x0004C7D2
        c.ecx = R32(c.esp + 0x4u);  // 0004C7C2 mov ecx, [esp+0x04]
        W32(c.eax, 0x7B57F8u);  // 0004C7C6 mov dword ptr [eax], 0x7B57F8
        W32(c.eax + 0x4u, c.ecx);  // 0004C7CC mov [eax+0x04], ecx
        return Ret(c, 0x4);  // 0004C7CF ret 0x04
    }
    c.edx = R32(c.esp + 0x4u);  // 0004C7D2 mov edx, [esp+0x04]
    W32(c.eax + 0x4u, c.edx);  // 0004C7D6 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 0004C7D9 ret 0x04
}

// cdAirplaneMetal_NewRef (0004D140): (the target, ret 4) the cdAirplaneMetal shader's 8-byte reference (Mem_AlignedAlloc) with the vtable 0x7B5ACC and the target at +4; returns it
void cdAirplaneMetal_NewRef(X86Context& c) {
    Push(c, 0x0u);  // 0004D140 push 0x00
    Push(c, 0x4u);  // 0004D142 push 0x04
    Push(c, 0x8u);  // 0004D144 push 0x08
    CallAt(c, 0x00093950, 0x0004D14B);  // 0004D146 call 0x00093950
    c.esp = c.esp + 0xCu;  // 0004D14B add esp, 0x0C
    if (c.eax != 0) {  // 0004D150 jz 0x0004D162
        c.ecx = R32(c.esp + 0x4u);  // 0004D152 mov ecx, [esp+0x04]
        W32(c.eax, 0x7B5ACCu);  // 0004D156 mov dword ptr [eax], 0x7B5ACC
        W32(c.eax + 0x4u, c.ecx);  // 0004D15C mov [eax+0x04], ecx
        return Ret(c, 0x4);  // 0004D15F ret 0x04
    }
    c.edx = R32(c.esp + 0x4u);  // 0004D162 mov edx, [esp+0x04]
    W32(c.eax + 0x4u, c.edx);  // 0004D166 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 0004D169 ret 0x04
}

// cdSimpleUVAnim_NewRef (0004D940): (the target, ret 4) the cdSimpleUVAnim shader's 8-byte reference (Mem_AlignedAlloc) with the vtable 0x7B5DAC and the target at +4; returns it
void cdSimpleUVAnim_NewRef(X86Context& c) {
    Push(c, 0x0u);  // 0004D940 push 0x00
    Push(c, 0x4u);  // 0004D942 push 0x04
    Push(c, 0x8u);  // 0004D944 push 0x08
    CallAt(c, 0x00093950, 0x0004D94B);  // 0004D946 call 0x00093950
    c.esp = c.esp + 0xCu;  // 0004D94B add esp, 0x0C
    if (c.eax != 0) {  // 0004D950 jz 0x0004D962
        c.ecx = R32(c.esp + 0x4u);  // 0004D952 mov ecx, [esp+0x04]
        W32(c.eax, 0x7B5DACu);  // 0004D956 mov dword ptr [eax], 0x7B5DAC
        W32(c.eax + 0x4u, c.ecx);  // 0004D95C mov [eax+0x04], ecx
        return Ret(c, 0x4);  // 0004D95F ret 0x04
    }
    c.edx = R32(c.esp + 0x4u);  // 0004D962 mov edx, [esp+0x04]
    W32(c.eax + 0x4u, c.edx);  // 0004D966 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 0004D969 ret 0x04
}

// cdSimplePrelit_NewRef (0004E030): (the target, ret 4) the cdSimplePrelit shader's 8-byte reference (Mem_AlignedAlloc) with the vtable 0x7B608C and the target at +4; returns it
void cdSimplePrelit_NewRef(X86Context& c) {
    Push(c, 0x0u);  // 0004E030 push 0x00
    Push(c, 0x4u);  // 0004E032 push 0x04
    Push(c, 0x8u);  // 0004E034 push 0x08
    CallAt(c, 0x00093950, 0x0004E03B);  // 0004E036 call 0x00093950
    c.esp = c.esp + 0xCu;  // 0004E03B add esp, 0x0C
    if (c.eax != 0) {  // 0004E040 jz 0x0004E052
        c.ecx = R32(c.esp + 0x4u);  // 0004E042 mov ecx, [esp+0x04]
        W32(c.eax, 0x7B608Cu);  // 0004E046 mov dword ptr [eax], 0x7B608C
        W32(c.eax + 0x4u, c.ecx);  // 0004E04C mov [eax+0x04], ecx
        return Ret(c, 0x4);  // 0004E04F ret 0x04
    }
    c.edx = R32(c.esp + 0x4u);  // 0004E052 mov edx, [esp+0x04]
    W32(c.eax + 0x4u, c.edx);  // 0004E056 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 0004E059 ret 0x04
}

// cdSimple_NewRef (0004E790): (the target, ret 4) the cdSimple shader's 8-byte reference (Mem_AlignedAlloc) with the vtable 0x7B6368 and the target at +4; returns it
void cdSimple_NewRef(X86Context& c) {
    Push(c, 0x0u);  // 0004E790 push 0x00
    Push(c, 0x4u);  // 0004E792 push 0x04
    Push(c, 0x8u);  // 0004E794 push 0x08
    CallAt(c, 0x00093950, 0x0004E79B);  // 0004E796 call 0x00093950
    c.esp = c.esp + 0xCu;  // 0004E79B add esp, 0x0C
    if (c.eax != 0) {  // 0004E7A0 jz 0x0004E7B2
        c.ecx = R32(c.esp + 0x4u);  // 0004E7A2 mov ecx, [esp+0x04]
        W32(c.eax, 0x7B6368u);  // 0004E7A6 mov dword ptr [eax], 0x7B6368
        W32(c.eax + 0x4u, c.ecx);  // 0004E7AC mov [eax+0x04], ecx
        return Ret(c, 0x4);  // 0004E7AF ret 0x04
    }
    c.edx = R32(c.esp + 0x4u);  // 0004E7B2 mov edx, [esp+0x04]
    W32(c.eax + 0x4u, c.edx);  // 0004E7B6 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 0004E7B9 ret 0x04
}

// cdRiver_NewRef (0004EBE0): (the target, ret 4) the cdRiver shader's 8-byte reference (Mem_AlignedAlloc) with the vtable 0x7B6690 and the target at +4; returns it
void cdRiver_NewRef(X86Context& c) {
    Push(c, 0x0u);  // 0004EBE0 push 0x00
    Push(c, 0x4u);  // 0004EBE2 push 0x04
    Push(c, 0x8u);  // 0004EBE4 push 0x08
    CallAt(c, 0x00093950, 0x0004EBEB);  // 0004EBE6 call 0x00093950
    c.esp = c.esp + 0xCu;  // 0004EBEB add esp, 0x0C
    if (c.eax != 0) {  // 0004EBF0 jz 0x0004EC02
        c.ecx = R32(c.esp + 0x4u);  // 0004EBF2 mov ecx, [esp+0x04]
        W32(c.eax, 0x7B6690u);  // 0004EBF6 mov dword ptr [eax], 0x7B6690
        W32(c.eax + 0x4u, c.ecx);  // 0004EBFC mov [eax+0x04], ecx
        return Ret(c, 0x4);  // 0004EBFF ret 0x04
    }
    c.edx = R32(c.esp + 0x4u);  // 0004EC02 mov edx, [esp+0x04]
    W32(c.eax + 0x4u, c.edx);  // 0004EC06 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 0004EC09 ret 0x04
}

// cdOcean_NewRef (00050DB0): (the target, ret 4) the cdOcean shader's 8-byte reference (Mem_AlignedAlloc) with the vtable 0x7B6930 and the target at +4; returns it
void cdOcean_NewRef(X86Context& c) {
    Push(c, 0x0u);  // 00050DB0 push 0x00
    Push(c, 0x4u);  // 00050DB2 push 0x04
    Push(c, 0x8u);  // 00050DB4 push 0x08
    CallAt(c, 0x00093950, 0x00050DBB);  // 00050DB6 call 0x00093950
    c.esp = c.esp + 0xCu;  // 00050DBB add esp, 0x0C
    if (c.eax != 0) {  // 00050DC0 jz 0x00050DD2
        c.ecx = R32(c.esp + 0x4u);  // 00050DC2 mov ecx, [esp+0x04]
        W32(c.eax, 0x7B6930u);  // 00050DC6 mov dword ptr [eax], 0x7B6930
        W32(c.eax + 0x4u, c.ecx);  // 00050DCC mov [eax+0x04], ecx
        return Ret(c, 0x4);  // 00050DCF ret 0x04
    }
    c.edx = R32(c.esp + 0x4u);  // 00050DD2 mov edx, [esp+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00050DD6 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 00050DD9 ret 0x04
}

// cdWater_NewRef (000515D0): (the target, ret 4) the cdWater shader's 8-byte reference (Mem_AlignedAlloc) with the vtable 0x7B6C04 and the target at +4; returns it
void cdWater_NewRef(X86Context& c) {
    Push(c, 0x0u);  // 000515D0 push 0x00
    Push(c, 0x4u);  // 000515D2 push 0x04
    Push(c, 0x8u);  // 000515D4 push 0x08
    CallAt(c, 0x00093950, 0x000515DB);  // 000515D6 call 0x00093950
    c.esp = c.esp + 0xCu;  // 000515DB add esp, 0x0C
    if (c.eax != 0) {  // 000515E0 jz 0x000515F2
        c.ecx = R32(c.esp + 0x4u);  // 000515E2 mov ecx, [esp+0x04]
        W32(c.eax, 0x7B6C04u);  // 000515E6 mov dword ptr [eax], 0x7B6C04
        W32(c.eax + 0x4u, c.ecx);  // 000515EC mov [eax+0x04], ecx
        return Ret(c, 0x4);  // 000515EF ret 0x04
    }
    c.edx = R32(c.esp + 0x4u);  // 000515F2 mov edx, [esp+0x04]
    W32(c.eax + 0x4u, c.edx);  // 000515F6 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 000515F9 ret 0x04
}

// cdWorldBlend_NewRef (00052830): (the target, ret 4) the cdWorldBlend shader's 8-byte reference (Mem_AlignedAlloc) with the vtable 0x7B6EDC and the target at +4; returns it
void cdWorldBlend_NewRef(X86Context& c) {
    Push(c, 0x0u);  // 00052830 push 0x00
    Push(c, 0x4u);  // 00052832 push 0x04
    Push(c, 0x8u);  // 00052834 push 0x08
    CallAt(c, 0x00093950, 0x0005283B);  // 00052836 call 0x00093950
    c.esp = c.esp + 0xCu;  // 0005283B add esp, 0x0C
    if (c.eax != 0) {  // 00052840 jz 0x00052852
        c.ecx = R32(c.esp + 0x4u);  // 00052842 mov ecx, [esp+0x04]
        W32(c.eax, 0x7B6EDCu);  // 00052846 mov dword ptr [eax], 0x7B6EDC
        W32(c.eax + 0x4u, c.ecx);  // 0005284C mov [eax+0x04], ecx
        return Ret(c, 0x4);  // 0005284F ret 0x04
    }
    c.edx = R32(c.esp + 0x4u);  // 00052852 mov edx, [esp+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00052856 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 00052859 ret 0x04
}

// cdWorldVertexLit_NewRef (00052F00): (the target, ret 4) the cdWorldVertexLit shader's 8-byte reference (Mem_AlignedAlloc) with the vtable 0x7B71D0 and the target at +4; returns it
void cdWorldVertexLit_NewRef(X86Context& c) {
    Push(c, 0x0u);  // 00052F00 push 0x00
    Push(c, 0x4u);  // 00052F02 push 0x04
    Push(c, 0x8u);  // 00052F04 push 0x08
    CallAt(c, 0x00093950, 0x00052F0B);  // 00052F06 call 0x00093950
    c.esp = c.esp + 0xCu;  // 00052F0B add esp, 0x0C
    if (c.eax != 0) {  // 00052F10 jz 0x00052F22
        c.ecx = R32(c.esp + 0x4u);  // 00052F12 mov ecx, [esp+0x04]
        W32(c.eax, 0x7B71D0u);  // 00052F16 mov dword ptr [eax], 0x7B71D0
        W32(c.eax + 0x4u, c.ecx);  // 00052F1C mov [eax+0x04], ecx
        return Ret(c, 0x4);  // 00052F1F ret 0x04
    }
    c.edx = R32(c.esp + 0x4u);  // 00052F22 mov edx, [esp+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00052F26 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 00052F29 ret 0x04
}

// cdWorld_NewRef (00054080): (the target, ret 4) the cdWorld shader's 8-byte reference (Mem_AlignedAlloc) with the vtable 0x7B74A4 and the target at +4; returns it
void cdWorld_NewRef(X86Context& c) {
    Push(c, 0x0u);  // 00054080 push 0x00
    Push(c, 0x4u);  // 00054082 push 0x04
    Push(c, 0x8u);  // 00054084 push 0x08
    CallAt(c, 0x00093950, 0x0005408B);  // 00054086 call 0x00093950
    c.esp = c.esp + 0xCu;  // 0005408B add esp, 0x0C
    if (c.eax != 0) {  // 00054090 jz 0x000540A2
        c.ecx = R32(c.esp + 0x4u);  // 00054092 mov ecx, [esp+0x04]
        W32(c.eax, 0x7B74A4u);  // 00054096 mov dword ptr [eax], 0x7B74A4
        W32(c.eax + 0x4u, c.ecx);  // 0005409C mov [eax+0x04], ecx
        return Ret(c, 0x4);  // 0005409F ret 0x04
    }
    c.edx = R32(c.esp + 0x4u);  // 000540A2 mov edx, [esp+0x04]
    W32(c.eax + 0x4u, c.edx);  // 000540A6 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 000540A9 ret 0x04
}

// ShaderPCUV_InitPass (00047990): (ecx the pass; the material, ret 4) +0x18 cleared, the material at +0x1C and the ShaderPCUV shader (0x901ED4) at +4; returns the pass
void ShaderPCUV_InitPass(X86Context& c) {
    c.eax = c.ecx;  // 00047990 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 00047992 mov ecx, [esp+0x04]
    W32(c.eax + 0x18u, 0x0u);  // 00047996 mov dword ptr [eax+0x18], 0x00
    W32(c.eax + 0x1Cu, c.ecx);  // 0004799D mov [eax+0x1C], ecx
    c.edx = R32(0x901ED4u);  // 000479A0 mov edx, [0x00901ED4]
    W32(c.eax + 0x4u, c.edx);  // 000479A6 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 000479A9 ret 0x04
}

// cdGunSight_InitPass (000481A0): (ecx the pass; the material, ret 4) +0x18 cleared, the material at +0x1C and the cdGunSight shader (0x901EDC) at +4; returns the pass
void cdGunSight_InitPass(X86Context& c) {
    c.eax = c.ecx;  // 000481A0 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 000481A2 mov ecx, [esp+0x04]
    W32(c.eax + 0x18u, 0x0u);  // 000481A6 mov dword ptr [eax+0x18], 0x00
    W32(c.eax + 0x1Cu, c.ecx);  // 000481AD mov [eax+0x1C], ecx
    c.edx = R32(0x901EDCu);  // 000481B0 mov edx, [0x00901EDC]
    W32(c.eax + 0x4u, c.edx);  // 000481B6 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 000481B9 ret 0x04
}

// cdGlass_InitPass (00049B50): (ecx the pass; the material, ret 4) +0x18 cleared, the material at +0x1C and the cdGlass shader (0x901EEC) at +4; returns the pass
void cdGlass_InitPass(X86Context& c) {
    c.eax = c.ecx;  // 00049B50 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 00049B52 mov ecx, [esp+0x04]
    W32(c.eax + 0x18u, 0x0u);  // 00049B56 mov dword ptr [eax+0x18], 0x00
    W32(c.eax + 0x1Cu, c.ecx);  // 00049B5D mov [eax+0x1C], ecx
    c.edx = R32(0x901EECu);  // 00049B60 mov edx, [0x00901EEC]
    W32(c.eax + 0x4u, c.edx);  // 00049B66 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 00049B69 ret 0x04
}

// cdSimpleAlpha_InitPass (0004AC60): (ecx the pass; the material, ret 4) +0x18 cleared, the material at +0x1C and the cdSimpleAlpha shader (0x901EF4) at +4; returns the pass
void cdSimpleAlpha_InitPass(X86Context& c) {
    c.eax = c.ecx;  // 0004AC60 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 0004AC62 mov ecx, [esp+0x04]
    W32(c.eax + 0x18u, 0x0u);  // 0004AC66 mov dword ptr [eax+0x18], 0x00
    W32(c.eax + 0x1Cu, c.ecx);  // 0004AC6D mov [eax+0x1C], ecx
    c.edx = R32(0x901EF4u);  // 0004AC70 mov edx, [0x00901EF4]
    W32(c.eax + 0x4u, c.edx);  // 0004AC76 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 0004AC79 ret 0x04
}

// cdPropeller_InitPass (0004B3E0): (ecx the pass; the material, ret 4) +0x18 cleared, the material at +0x1C and the cdPropeller shader (0x901EFC) at +4; returns the pass
void cdPropeller_InitPass(X86Context& c) {
    c.eax = c.ecx;  // 0004B3E0 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 0004B3E2 mov ecx, [esp+0x04]
    W32(c.eax + 0x18u, 0x0u);  // 0004B3E6 mov dword ptr [eax+0x18], 0x00
    W32(c.eax + 0x1Cu, c.ecx);  // 0004B3ED mov [eax+0x1C], ecx
    c.edx = R32(0x901EFCu);  // 0004B3F0 mov edx, [0x00901EFC]
    W32(c.eax + 0x4u, c.edx);  // 0004B3F6 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 0004B3F9 ret 0x04
}

// cdAirplaneMetal_InitPass (0004D480): (ecx the pass; the material, ret 4) +0x18 cleared, the material at +0x1C and the cdAirplaneMetal shader (0x901F20) at +4; returns the pass
void cdAirplaneMetal_InitPass(X86Context& c) {
    c.eax = c.ecx;  // 0004D480 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 0004D482 mov ecx, [esp+0x04]
    W32(c.eax + 0x18u, 0x0u);  // 0004D486 mov dword ptr [eax+0x18], 0x00
    W32(c.eax + 0x1Cu, c.ecx);  // 0004D48D mov [eax+0x1C], ecx
    c.edx = R32(0x901F20u);  // 0004D490 mov edx, [0x00901F20]
    W32(c.eax + 0x4u, c.edx);  // 0004D496 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 0004D499 ret 0x04
}

// cdSimpleUVAnim_InitPass (0004DBE0): (ecx the pass; the material, ret 4) +0x18 cleared, the material at +0x1C and the cdSimpleUVAnim shader (0x901F28) at +4; returns the pass
void cdSimpleUVAnim_InitPass(X86Context& c) {
    c.eax = c.ecx;  // 0004DBE0 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 0004DBE2 mov ecx, [esp+0x04]
    W32(c.eax + 0x18u, 0x0u);  // 0004DBE6 mov dword ptr [eax+0x18], 0x00
    W32(c.eax + 0x1Cu, c.ecx);  // 0004DBED mov [eax+0x1C], ecx
    c.edx = R32(0x901F28u);  // 0004DBF0 mov edx, [0x00901F28]
    W32(c.eax + 0x4u, c.edx);  // 0004DBF6 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 0004DBF9 ret 0x04
}

// cdSimplePrelit_InitPass (0004E2D0): (ecx the pass; the material, ret 4) +0x18 cleared, the material at +0x1C and the cdSimplePrelit shader (0x901F30) at +4; returns the pass
void cdSimplePrelit_InitPass(X86Context& c) {
    c.eax = c.ecx;  // 0004E2D0 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 0004E2D2 mov ecx, [esp+0x04]
    W32(c.eax + 0x18u, 0x0u);  // 0004E2D6 mov dword ptr [eax+0x18], 0x00
    W32(c.eax + 0x1Cu, c.ecx);  // 0004E2DD mov [eax+0x1C], ecx
    c.edx = R32(0x901F30u);  // 0004E2E0 mov edx, [0x00901F30]
    W32(c.eax + 0x4u, c.edx);  // 0004E2E6 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 0004E2E9 ret 0x04
}

// cdWorldBlend_InitPass (00052AD0): (ecx the pass; the material, ret 4) +0x18 cleared, the material at +0x1C and the cdWorldBlend shader (0x901F5C) at +4; returns the pass
void cdWorldBlend_InitPass(X86Context& c) {
    c.eax = c.ecx;  // 00052AD0 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 00052AD2 mov ecx, [esp+0x04]
    W32(c.eax + 0x18u, 0x0u);  // 00052AD6 mov dword ptr [eax+0x18], 0x00
    W32(c.eax + 0x1Cu, c.ecx);  // 00052ADD mov [eax+0x1C], ecx
    c.edx = R32(0x901F5Cu);  // 00052AE0 mov edx, [0x00901F5C]
    W32(c.eax + 0x4u, c.edx);  // 00052AE6 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 00052AE9 ret 0x04
}

// cdGunRef_Construct (00048580): (the memory) the cdGun reference's vtable (0x7B46F4) written when the memory is not 0; returns it
void cdGunRef_Construct(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00048580 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 00048586 jz 0x0004858E
        W32(c.eax, 0x7B46F4u);  // 00048588 mov dword ptr [eax], 0x7B46F4
    }
    return Ret(c);  // 0004858E ret
}

// cdPrelitRef_Construct (0004C680): (the memory) the cdPrelit reference's vtable (0x7B57F8) written when the memory is not 0; returns it
void cdPrelitRef_Construct(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0004C680 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 0004C686 jz 0x0004C68E
        W32(c.eax, 0x7B57F8u);  // 0004C688 mov dword ptr [eax], 0x7B57F8
    }
    return Ret(c);  // 0004C68E ret
}

// cdAirplaneMetalRef_Construct (0004CBB0): (the memory) the cdAirplaneMetal reference's vtable (0x7B5ACC) written when the memory is not 0; returns it
void cdAirplaneMetalRef_Construct(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0004CBB0 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 0004CBB6 jz 0x0004CBBE
        W32(c.eax, 0x7B5ACCu);  // 0004CBB8 mov dword ptr [eax], 0x7B5ACC
    }
    return Ret(c);  // 0004CBBE ret
}

// cdOceanRef_Construct (000508A0): (the memory) the cdOcean reference's vtable (0x7B6930) written when the memory is not 0; returns it
void cdOceanRef_Construct(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000508A0 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 000508A6 jz 0x000508AE
        W32(c.eax, 0x7B6930u);  // 000508A8 mov dword ptr [eax], 0x7B6930
    }
    return Ret(c);  // 000508AE ret
}

// cdWaterRef_Construct (000514B0): (the memory) the cdWater reference's vtable (0x7B6C04) written when the memory is not 0; returns it
void cdWaterRef_Construct(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000514B0 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 000514B6 jz 0x000514BE
        W32(c.eax, 0x7B6C04u);  // 000514B8 mov dword ptr [eax], 0x7B6C04
    }
    return Ret(c);  // 000514BE ret
}

// cdWorldVertexLitRef_Construct (00052E40): (the memory) the cdWorldVertexLit reference's vtable (0x7B71D0) written when the memory is not 0; returns it
void cdWorldVertexLitRef_Construct(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00052E40 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 00052E46 jz 0x00052E4E
        W32(c.eax, 0x7B71D0u);  // 00052E48 mov dword ptr [eax], 0x7B71D0
    }
    return Ret(c);  // 00052E4E ret
}

// EmptyStub_44ED0 (00044ED0): returns at once (a shader module's empty entry)
void EmptyStub_44ED0(X86Context& c) {
    return Ret(c);  // 00044ED0 ret
}

// EmptyStub_4EF80 (0004EF80): returns at once (a shader module's empty entry)
void EmptyStub_4EF80(X86Context& c) {
    return Ret(c);  // 0004EF80 ret
}

// nglAssembleSharedShaders (00045740): the three shared pixel shaders (0x901E70, 0x901E74, 0x901E78) and one vertex shader (0x901E84, with the declaration 0x8979A0) assembled from their texts (nglAssemblePixelShader, nglAssembleVertexShader)
void nglAssembleSharedShaders(X86Context& c) {
    Push(c, 0x7B38C8u);  // 00045740 push 0x7B38C8
    Push(c, 0x901E70u);  // 00045745 push 0x901E70
    CallAt(c, 0x00076120, 0x0004574F);  // 0004574A call 0x00076120
    Push(c, 0x7B37B0u);  // 0004574F push 0x7B37B0
    Push(c, 0x901E74u);  // 00045754 push 0x901E74
    CallAt(c, 0x00076120, 0x0004575E);  // 00045759 call 0x00076120
    Push(c, 0x7B3760u);  // 0004575E push 0x7B3760
    Push(c, 0x901E78u);  // 00045763 push 0x901E78
    CallAt(c, 0x00076120, 0x0004576D);  // 00045768 call 0x00076120
    Push(c, 0x7B3710u);  // 0004576D push 0x7B3710
    Push(c, 0x1u);  // 00045772 push 0x01
    Push(c, 0x901E84u);  // 00045774 push 0x901E84
    Push(c, 0x8979A0u);  // 00045779 push 0x8979A0
    CallAt(c, 0x00076220, 0x00045783);  // 0004577E call 0x00076220
    c.esp = c.esp + 0x28u;  // 00045783 add esp, 0x28
    return Ret(c);  // 00045786 ret
}

// ShaderPCUV_DeletingDtor (00047630): (ecx the object; flags, ret 4) the vtable set to 0x7B4154 and, with bit 0 of flags, the object freed (Z_Free); returns it
void ShaderPCUV_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 00047635 push esi
    c.esi = c.ecx;  // 00047636 mov esi, ecx
    W32(c.esi, 0x7B4154u);  // 00047638 mov dword ptr [esi], 0x7B4154
    if ((ua & ub) != 0) {  // 0004763E jz 0x00047649
        Push(c, c.esi);  // 00047640 push esi
        CallAt(c, 0x000428D0, 0x00047646);  // 00047641 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00047646 add esp, 0x04
    }
    c.eax = c.esi;  // 00047649 mov eax, esi
    c.esi = Pop(c);  // 0004764B pop esi
    return Ret(c, 0x4);  // 0004764C ret 0x04
}

// ShaderPCUVPass_DeletingDtor (00047690): (ecx the object; flags, ret 4) the vtable set to 0x7B4160 and, with bit 0 of flags, the object freed (Z_Free); returns it
void ShaderPCUVPass_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 00047695 push esi
    c.esi = c.ecx;  // 00047696 mov esi, ecx
    W32(c.esi, 0x7B4160u);  // 00047698 mov dword ptr [esi], 0x7B4160
    if ((ua & ub) != 0) {  // 0004769E jz 0x000476A9
        Push(c, c.esi);  // 000476A0 push esi
        CallAt(c, 0x000428D0, 0x000476A6);  // 000476A1 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 000476A6 add esp, 0x04
    }
    c.eax = c.esi;  // 000476A9 mov eax, esi
    c.esi = Pop(c);  // 000476AB pop esi
    return Ret(c, 0x4);  // 000476AC ret 0x04
}

// cdWorldBlendLight_DeletingDtor (00052810): (ecx the object; flags, ret 4) the vtable set to 0x832668 and, with bit 0 of flags, the object freed (Z_Free); returns it
void cdWorldBlendLight_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 00052815 push esi
    c.esi = c.ecx;  // 00052816 mov esi, ecx
    W32(c.esi, 0x832668u);  // 00052818 mov dword ptr [esi], 0x832668
    if ((ua & ub) != 0) {  // 0005281E jz 0x00052829
        Push(c, c.esi);  // 00052820 push esi
        CallAt(c, 0x000428D0, 0x00052826);  // 00052821 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00052826 add esp, 0x04
    }
    c.eax = c.esi;  // 00052829 mov eax, esi
    c.esi = Pop(c);  // 0005282B pop esi
    return Ret(c, 0x4);  // 0005282C ret 0x04
}

// cdGunSightCallback_Invoke (00047DB0): (ecx the callback) jumps to the function stored at +8
void cdGunSightCallback_Invoke(X86Context& c) {
    return Jump(c, R32(c.ecx + 0x8u));  // 00047DB0 jmp [ecx+0x08]
}

// nglShaderRef_Free (000491E0): (ecx the reference) freed (Mem_AlignedFree); the shader references' shared vtable entry
void nglShaderRef_Free(X86Context& c) {
    Push(c, c.ecx);  // 000491E0 push ecx
    CallAt(c, 0x000939B0, 0x000491E6);  // 000491E1 call 0x000939B0
    c.ecx = Pop(c);  // 000491E6 pop ecx
    return Ret(c);  // 000491E7 ret
}

// cdRiver_InitPass (0004EEB0): (ecx the pass; the material, ret 4) +0x1C..+0x30 and +0x38 cleared, the material at +0x20 and the cdRiver shader (0x901F40) at +4; +0x3C cleared too when the pass count (+0x10) is below 2; returns the pass
void cdRiver_InitPass(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);  // 0004EEB0 mov edx, [esp+0x04]
    c.eax = c.ecx;  // 0004EEB4 mov eax, ecx
    c.ecx = 0u;  // 0004EEB6 xor ecx, ecx
    W32(c.eax + 0x1Cu, c.ecx);  // 0004EEB8 mov [eax+0x1C], ecx
    W32(c.eax + 0x24u, c.ecx);  // 0004EEBB mov [eax+0x24], ecx
    W32(c.eax + 0x2Cu, c.ecx);  // 0004EEBE mov [eax+0x2C], ecx
    W32(c.eax + 0x20u, c.edx);  // 0004EEC1 mov [eax+0x20], edx
    c.edx = R32(0x901F40u);  // 0004EEC4 mov edx, [0x00901F40]
    W32(c.eax + 0x28u, c.ecx);  // 0004EECA mov [eax+0x28], ecx
    W32(c.eax + 0x30u, c.ecx);  // 0004EECD mov [eax+0x30], ecx
    W32(c.eax + 0x4u, c.edx);  // 0004EED0 mov [eax+0x04], edx
    ua = R32(c.eax + 0x10u); ub = 0x2u;
    W32(c.eax + 0x38u, c.ecx);  // 0004EED7 mov [eax+0x38], ecx
    if (int32_t(ua) < int32_t(ub)) {  // 0004EEDA jnl 0x0004EEDF
        W32(c.eax + 0x3Cu, c.ecx);  // 0004EEDC mov [eax+0x3C], ecx
    }
    return Ret(c, 0x4);  // 0004EEDF ret 0x04
}

// cdRiver_ConstructPass (0004E7F0): (ecx the pass; the material, ret 4) cdRiver_InitPass (esi the pass); returns the pass
void cdRiver_ConstructPass(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0004E7F0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0004E7F4 push esi
    Push(c, c.eax);  // 0004E7F5 push eax
    c.esi = c.ecx;  // 0004E7F6 mov esi, ecx
    CallAt(c, 0x0004EEB0, 0x0004E7FD);  // 0004E7F8 call 0x0004EEB0
    c.eax = c.esi;  // 0004E7FD mov eax, esi
    c.esi = Pop(c);  // 0004E7FF pop esi
    return Ret(c, 0x4);  // 0004E800 ret 0x04
}

// cdOcean_InitPass (00051050): (ecx the pass; the material, ret 4) +0x18, +0x20 and +0x24 cleared, the material at +0x1C and the cdOcean shader (0x901F48) at +4; returns the pass
void cdOcean_InitPass(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 00051050 mov edx, [esp+0x04]
    c.eax = c.ecx;  // 00051054 mov eax, ecx
    c.ecx = 0u;  // 00051056 xor ecx, ecx
    W32(c.eax + 0x18u, c.ecx);  // 00051058 mov [eax+0x18], ecx
    W32(c.eax + 0x1Cu, c.edx);  // 0005105B mov [eax+0x1C], edx
    W32(c.eax + 0x20u, c.ecx);  // 0005105E mov [eax+0x20], ecx
    W32(c.eax + 0x24u, c.ecx);  // 00051061 mov [eax+0x24], ecx
    c.ecx = R32(0x901F48u);  // 00051064 mov ecx, [0x00901F48]
    W32(c.eax + 0x4u, c.ecx);  // 0005106A mov [eax+0x04], ecx
    return Ret(c, 0x4);  // 0005106D ret 0x04
}

// cdOcean_GetWaveSet (0004E930): eax 0x9020C4 (the ocean's wave set)
void cdOcean_GetWaveSet(X86Context& c) {
    c.eax = 0x9020C4u;  // 0004E930 mov eax, 0x9020C4
    return Ret(c);  // 0004E935 ret
}

// cdOcean_GetParam902118 (0004F240): eax 0x902118 (an ocean parameter block)
void cdOcean_GetParam902118(X86Context& c) {
    c.eax = 0x902118u;  // 0004F240 mov eax, 0x902118
    return Ret(c);  // 0004F245 ret
}

// cdOcean_GetParam902114 (0004F250): eax 0x902114 (an ocean parameter block)
void cdOcean_GetParam902114(X86Context& c) {
    c.eax = 0x902114u;  // 0004F250 mov eax, 0x902114
    return Ret(c);  // 0004F255 ret
}

// cdOcean_GetWaveEntry (0004F260): (a, b, c, ret 0xC) the address of the word ((a * 2 + b) * 2 + c) of the table 0x9020F4
void cdOcean_GetWaveEntry(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0004F260 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 0004F264 mov ecx, [esp+0x04]
    c.edx = c.eax + c.ecx * 2;  // 0004F268 lea edx, [eax+ecx*2]
    c.eax = R32(c.esp + 0xCu);  // 0004F26B mov eax, [esp+0x0C]
    c.eax = c.eax + c.edx * 2;  // 0004F26F lea eax, [eax+edx*2]
    c.eax = c.eax * 4 + 0x9020F4u;  // 0004F272 lea eax, [eax*4+0x9020F4]
    return Ret(c, 0xC);  // 0004F279 ret 0x0C
}

// cdOcean_GetConstA6 (0004F280): eax -0x5A (a constant of the ocean's vtable)
void cdOcean_GetConstA6(X86Context& c) {
    c.eax = 0xFFFFFFA6u;  // 0004F280 mov eax, 0xFFFFFFA6
    return Ret(c);  // 0004F285 ret
}

// cdOcean_GetConstA8 (0004F290): eax -0x58 (a constant of the ocean's vtable)
void cdOcean_GetConstA8(X86Context& c) {
    c.eax = 0xFFFFFFA8u;  // 0004F290 mov eax, 0xFFFFFFA8
    return Ret(c);  // 0004F295 ret
}

// cdOceanVertexList_NewIter (00050D50): (ecx the list; out, ret 4) an iterator record on the stack (the vtable 0x7B6944, the list, index 0) cloned through that vtable's +4 (cdOceanVertexIter_Clone, called from 0x7B6948); the clone written to out; returns out
void cdOceanVertexList_NewIter(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00050D50 sub esp, 0x0C
    W32(c.esp + 0x4u, c.ecx);  // 00050D53 mov [esp+0x04], ecx
    c.ecx = c.esp;  // 00050D57 lea ecx, [esp]
    W32(c.esp + 0x8u, 0x0u);  // 00050D5A mov dword ptr [esp+0x08], 0x00
    W32(c.esp, 0x7B6944u);  // 00050D62 mov dword ptr [esp], 0x7B6944
    CallAt(c, R32(0x7B6948u), 0x00050D6F);  // 00050D69 call [0x007B6948]
    c.ecx = R32(c.esp + 0x10u);  // 00050D6F mov ecx, [esp+0x10]
    W32(c.ecx, c.eax);  // 00050D73 mov [ecx], eax
    c.eax = c.ecx;  // 00050D75 mov eax, ecx
    c.esp = c.esp + 0xCu;  // 00050D77 add esp, 0x0C
    return Ret(c, 0x4);  // 00050D7A ret 0x04
}

// cdWater_SphereCulled (00051950): (ecx the scene; the sphere) 0 when the sphere is inside the view (nglSphereInFrustum), else -1
void cdWater_SphereCulled(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00051950 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00051954 push eax
    Push(c, c.ecx);  // 00051955 push ecx
    CallAt(c, 0x00029200, 0x0005195B);  // 00051956 call 0x00029200
    c.esp = c.esp + 0x8u;  // 0005195B add esp, 0x08
    {
        const bool cf = (c.eax & 0xFF) != 0;  // neg sets the carry when al was not 0
        SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 0005195E neg al
        c.eax = cf ? 0xFFFFFFFFu : 0u;  // 00051960 sbb eax, eax
    }
    c.eax = 0u - c.eax;  // 00051962 neg eax
    c.eax = c.eax - 1u;  // 00051964 dec eax
    return Ret(c);  // 00051965 ret
}

// cdWorldVertexLit_SphereCulled (00053280): (ecx the scene; the sphere) 0 when the sphere is inside the view (nglSphereInFrustum), else -1
void cdWorldVertexLit_SphereCulled(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00053280 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00053284 push eax
    Push(c, c.ecx);  // 00053285 push ecx
    CallAt(c, 0x00029200, 0x0005328B);  // 00053286 call 0x00029200
    c.esp = c.esp + 0x8u;  // 0005328B add esp, 0x08
    {
        const bool cf = (c.eax & 0xFF) != 0;  // neg sets the carry when al was not 0
        SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 0005328E neg al
        c.eax = cf ? 0xFFFFFFFFu : 0u;  // 00053290 sbb eax, eax
    }
    c.eax = 0u - c.eax;  // 00053292 neg eax
    c.eax = c.eax - 1u;  // 00053294 dec eax
    return Ret(c);  // 00053295 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00047F00) { decomp::cdGunSight_NewRef(ctx); }
DECOMP_FUNC(00048660) { decomp::cdGun_NewRef(ctx); }
DECOMP_FUNC(00049250) { decomp::cdGlass_NewRef(ctx); }
DECOMP_FUNC(0004A9C0) { decomp::cdSimpleAlpha_NewRef(ctx); }
DECOMP_FUNC(0004B140) { decomp::cdPropeller_NewRef(ctx); }
DECOMP_FUNC(0004B900) { decomp::cdDecal_NewRef(ctx); }
DECOMP_FUNC(0004C040) { decomp::cdChar_NewRef(ctx); }
DECOMP_FUNC(0004C7B0) { decomp::cdPrelit_NewRef(ctx); }
DECOMP_FUNC(0004D140) { decomp::cdAirplaneMetal_NewRef(ctx); }
DECOMP_FUNC(0004D940) { decomp::cdSimpleUVAnim_NewRef(ctx); }
DECOMP_FUNC(0004E030) { decomp::cdSimplePrelit_NewRef(ctx); }
DECOMP_FUNC(0004E790) { decomp::cdSimple_NewRef(ctx); }
DECOMP_FUNC(0004EBE0) { decomp::cdRiver_NewRef(ctx); }
DECOMP_FUNC(00050DB0) { decomp::cdOcean_NewRef(ctx); }
DECOMP_FUNC(000515D0) { decomp::cdWater_NewRef(ctx); }
DECOMP_FUNC(00052830) { decomp::cdWorldBlend_NewRef(ctx); }
DECOMP_FUNC(00052F00) { decomp::cdWorldVertexLit_NewRef(ctx); }
DECOMP_FUNC(00054080) { decomp::cdWorld_NewRef(ctx); }
DECOMP_FUNC(00047990) { decomp::ShaderPCUV_InitPass(ctx); }
DECOMP_FUNC(000481A0) { decomp::cdGunSight_InitPass(ctx); }
DECOMP_FUNC(00049B50) { decomp::cdGlass_InitPass(ctx); }
DECOMP_FUNC(0004AC60) { decomp::cdSimpleAlpha_InitPass(ctx); }
DECOMP_FUNC(0004B3E0) { decomp::cdPropeller_InitPass(ctx); }
DECOMP_FUNC(0004D480) { decomp::cdAirplaneMetal_InitPass(ctx); }
DECOMP_FUNC(0004DBE0) { decomp::cdSimpleUVAnim_InitPass(ctx); }
DECOMP_FUNC(0004E2D0) { decomp::cdSimplePrelit_InitPass(ctx); }
DECOMP_FUNC(00052AD0) { decomp::cdWorldBlend_InitPass(ctx); }
DECOMP_FUNC(00048580) { decomp::cdGunRef_Construct(ctx); }
DECOMP_FUNC(0004C680) { decomp::cdPrelitRef_Construct(ctx); }
DECOMP_FUNC(0004CBB0) { decomp::cdAirplaneMetalRef_Construct(ctx); }
DECOMP_FUNC(000508A0) { decomp::cdOceanRef_Construct(ctx); }
DECOMP_FUNC(000514B0) { decomp::cdWaterRef_Construct(ctx); }
DECOMP_FUNC(00052E40) { decomp::cdWorldVertexLitRef_Construct(ctx); }
DECOMP_FUNC(00044ED0) { decomp::EmptyStub_44ED0(ctx); }
DECOMP_FUNC(0004EF80) { decomp::EmptyStub_4EF80(ctx); }
DECOMP_FUNC(00045740) { decomp::nglAssembleSharedShaders(ctx); }
DECOMP_FUNC(00047630) { decomp::ShaderPCUV_DeletingDtor(ctx); }
DECOMP_FUNC(00047690) { decomp::ShaderPCUVPass_DeletingDtor(ctx); }
DECOMP_FUNC(00052810) { decomp::cdWorldBlendLight_DeletingDtor(ctx); }
DECOMP_FUNC(00047DB0) { decomp::cdGunSightCallback_Invoke(ctx); }
DECOMP_FUNC(000491E0) { decomp::nglShaderRef_Free(ctx); }
DECOMP_FUNC(0004EEB0) { decomp::cdRiver_InitPass(ctx); }
DECOMP_FUNC(0004E7F0) { decomp::cdRiver_ConstructPass(ctx); }
DECOMP_FUNC(00051050) { decomp::cdOcean_InitPass(ctx); }
DECOMP_FUNC(0004E930) { decomp::cdOcean_GetWaveSet(ctx); }
DECOMP_FUNC(0004F240) { decomp::cdOcean_GetParam902118(ctx); }
DECOMP_FUNC(0004F250) { decomp::cdOcean_GetParam902114(ctx); }
DECOMP_FUNC(0004F260) { decomp::cdOcean_GetWaveEntry(ctx); }
DECOMP_FUNC(0004F280) { decomp::cdOcean_GetConstA6(ctx); }
DECOMP_FUNC(0004F290) { decomp::cdOcean_GetConstA8(ctx); }
DECOMP_FUNC(00050D50) { decomp::cdOceanVertexList_NewIter(ctx); }
DECOMP_FUNC(00051950) { decomp::cdWater_SphereCulled(ctx); }
DECOMP_FUNC(00053280) { decomp::cdWorldVertexLit_SphereCulled(ctx); }
