// script / ORAN mission section, agent 2 round 34: oran level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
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

// BroLvl_oran_EndOn_Client_GetVelocity (00466960): calls the script interface's Scr_EndOn, the script interface's Client_GetVelocity, the script interface's Player_Call24EBF0, Scr_WaitFrames
void BroLvl_oran_EndOn_Client_GetVelocity(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x18u;  // 00466960 sub esp, 0x18
    c.eax = R32(0x921D04u);  // 00466963 mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x7F8u);  // 00466968 mov eax, [eax+0x7F8]
    Push(c, 0xD811B462u);  // 0046696E push 0xD811B462
    Push(c, c.eax);  // 00466973 push eax
    CallAt(c, R32(0x922188u), 0x0046697A);  // 00466974 call [0x00922188]
    LoadSS(c, 0, R32(0x922EB8u));  // 0046697A movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x8u;  // 00466982 add esp, 0x08
    W32(c.esp, c.xmm[0].u[0]);  // 00466985 movss [esp], xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0046698A movss [esp+0x04], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00466990 movss [esp+0x08], xmm0
    goto loc_004669A0;  // 00466996 jmp 0x004669A0
loc_004669A0:
    c.ecx = R32(0x921D04u);  // 004669A0 mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x7F8u);  // 004669A6 mov eax, [ecx+0x7F8]
    Push(c, c.eax);  // 004669AC push eax
    c.edx = c.esp + 0x10u;  // 004669AD lea edx, [esp+0x10]
    Push(c, c.edx);  // 004669B1 push edx
    CallAt(c, R32(0x922800u), 0x004669B8);  // 004669B2 call [0x00922800]
    c.ecx = R32(c.eax);  // 004669B8 mov ecx, [eax]
    LoadSS(c, 0, R32(0x83F184u));  // 004669BA movss xmm0, dword ptr [0x0083F184]
    W32(c.esp + 0x8u, c.ecx);  // 004669C2 mov [esp+0x08], ecx
    c.edx = R32(c.eax + 0x4u);  // 004669C6 mov edx, [eax+0x04]
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 004669C9 movss xmm1, dword ptr [esp+0x08]
    W32(c.esp + 0xCu, c.edx);  // 004669CF mov [esp+0x0C], edx
    c.eax = R32(c.eax + 0x8u);  // 004669D3 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 004669D6 add esp, 0x08
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x8u, c.eax);  // 004669DC mov [esp+0x08], eax
    if (fa > fb) {  // 004669E0 jbe 0x00466A01
        c.edx = R32(0x921D04u);  // 004669E2 mov edx, [0x00921D04]
        c.ecx = c.esp;  // 004669E8 lea ecx, [esp]
        W32(c.esp, c.xmm[0].u[0]);  // 004669EB movss [esp], xmm0
        c.eax = R32(c.edx + 0x7F8u);  // 004669F0 mov eax, [edx+0x7F8]
        Push(c, c.ecx);  // 004669F6 push ecx
        Push(c, c.eax);  // 004669F7 push eax
        CallAt(c, R32(0x9227FCu), 0x004669FE);  // 004669F8 call [0x009227FC]
        c.esp = c.esp + 0x8u;  // 004669FE add esp, 0x08
    }
    Push(c, 0x0u);  // 00466A01 push 0x00
    CallAt(c, 0x0011E540, 0x00466A08);  // 00466A03 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00466A08 add esp, 0x04
    goto loc_004669A0;  // 00466A0B jmp 0x004669A0
}

// BroLvl_oran_EndOn_WaitTill_46AF50 (0046AF50): calls the script interface's Scr_EndOn, Scr_WaitTill, the script interface's Scr_QueueNotify, a tail jump to the script interface's Scr_QueueNotify (notify hashes 0x784C6CF1, 0xB33EB49B, 0x79D3F0F1)
void BroLvl_oran_EndOn_WaitTill_46AF50(X86Context& c) {
    Push(c, c.ecx);  // 0046AF50 push ecx
    c.eax = R32(0x921D04u);  // 0046AF51 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 0046AF58 jz 0x0046AF5F
        c.eax = c.eax + 0x4u;  // 0046AF5A add eax, 0x04
        goto loc_0046AF61;  // 0046AF5D jmp 0x0046AF61
    }
    c.eax = 0u;  // 0046AF5F xor eax, eax
loc_0046AF61:
    c.eax = R32(c.eax);  // 0046AF61 mov eax, [eax]
    Push(c, 0x784C6CF1u);  // 0046AF63 push 0x784C6CF1
    Push(c, c.eax);  // 0046AF68 push eax
    CallAt(c, R32(0x922188u), 0x0046AF6F);  // 0046AF69 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0046AF6F add esp, 0x08
    c.eax = 0xE2A210CFu;  // 0046AF72 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0046AF77 push eax
    Push(c, c.ecx);  // 0046AF78 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 0046AF79 mov ecx, [esp+0x14]
    c.eax = c.esp;  // 0046AF7D mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0046AF7F mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 0046AF83 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0046AF8A);  // 0046AF85 call 0x0011E570
    c.eax = R32(0x921D04u);  // 0046AF8A mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0046AF8F add esp, 0x08
    if (c.eax != 0) {  // 0046AF94 jz 0x0046AF9B
        c.eax = c.eax + 0x4u;  // 0046AF96 add eax, 0x04
        goto loc_0046AF9D;  // 0046AF99 jmp 0x0046AF9D
    }
    c.eax = 0u;  // 0046AF9B xor eax, eax
loc_0046AF9D:
    c.edx = R32(c.eax);  // 0046AF9D mov edx, [eax]
    Push(c, 0xB33EB49Bu);  // 0046AF9F push 0xB33EB49B
    Push(c, c.edx);  // 0046AFA4 push edx
    CallAt(c, R32(0x9221A4u), 0x0046AFAB);  // 0046AFA5 call [0x009221A4]
    c.eax = R32(0x921D04u);  // 0046AFAB mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0046AFB0 add esp, 0x08
    if (c.eax != 0) {  // 0046AFB5 jz 0x0046AFBC
        c.eax = c.eax + 0x4u;  // 0046AFB7 add eax, 0x04
        goto loc_0046AFBE;  // 0046AFBA jmp 0x0046AFBE
    }
    c.eax = 0u;  // 0046AFBC xor eax, eax
loc_0046AFBE:
    c.esp = c.esp + 0x4u;  // 0046AFBE add esp, 0x04
    W32(c.esp + 0x8u, 0x79D3F0F1u);  // 0046AFC1 mov dword ptr [esp+0x08], 0x79D3F0F1
    c.eax = R32(c.eax);  // 0046AFC9 mov eax, [eax]
    W32(c.esp + 0x4u, c.eax);  // 0046AFCB mov [esp+0x04], eax
    return Jump(c, R32(0x9221A4u));  // 0046AFCF jmp [0x009221A4]
}

// BroLvl_oran_EndOn_WaitTill_46AFE0 (0046AFE0): calls the script interface's Scr_EndOn, Scr_WaitTill, the script interface's Scr_QueueNotify, a tail jump to the script interface's Scr_QueueNotify (notify hashes 0x79D3F0F1, 0xB33EB49B, 0x784C6CF1) (the same code as BroLvl_oran_EndOn_WaitTill_46AF50, 0x0046AF50, of ORAN)
void BroLvl_oran_EndOn_WaitTill_46AFE0(X86Context& c) {
    Push(c, c.ecx);  // 0046AFE0 push ecx
    c.eax = R32(0x921D04u);  // 0046AFE1 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 0046AFE8 jz 0x0046AFEF
        c.eax = c.eax + 0x4u;  // 0046AFEA add eax, 0x04
        goto loc_0046AFF1;  // 0046AFED jmp 0x0046AFF1
    }
    c.eax = 0u;  // 0046AFEF xor eax, eax
loc_0046AFF1:
    c.eax = R32(c.eax);  // 0046AFF1 mov eax, [eax]
    Push(c, 0x79D3F0F1u);  // 0046AFF3 push 0x79D3F0F1
    Push(c, c.eax);  // 0046AFF8 push eax
    CallAt(c, R32(0x922188u), 0x0046AFFF);  // 0046AFF9 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0046AFFF add esp, 0x08
    c.eax = 0xE2A210CFu;  // 0046B002 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0046B007 push eax
    Push(c, c.ecx);  // 0046B008 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 0046B009 mov ecx, [esp+0x14]
    c.eax = c.esp;  // 0046B00D mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0046B00F mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 0046B013 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0046B01A);  // 0046B015 call 0x0011E570
    c.eax = R32(0x921D04u);  // 0046B01A mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0046B01F add esp, 0x08
    if (c.eax != 0) {  // 0046B024 jz 0x0046B02B
        c.eax = c.eax + 0x4u;  // 0046B026 add eax, 0x04
        goto loc_0046B02D;  // 0046B029 jmp 0x0046B02D
    }
    c.eax = 0u;  // 0046B02B xor eax, eax
loc_0046B02D:
    c.edx = R32(c.eax);  // 0046B02D mov edx, [eax]
    Push(c, 0xB33EB49Bu);  // 0046B02F push 0xB33EB49B
    Push(c, c.edx);  // 0046B034 push edx
    CallAt(c, R32(0x9221A4u), 0x0046B03B);  // 0046B035 call [0x009221A4]
    c.eax = R32(0x921D04u);  // 0046B03B mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0046B040 add esp, 0x08
    if (c.eax != 0) {  // 0046B045 jz 0x0046B04C
        c.eax = c.eax + 0x4u;  // 0046B047 add eax, 0x04
        goto loc_0046B04E;  // 0046B04A jmp 0x0046B04E
    }
    c.eax = 0u;  // 0046B04C xor eax, eax
loc_0046B04E:
    c.esp = c.esp + 0x4u;  // 0046B04E add esp, 0x04
    W32(c.esp + 0x8u, 0x784C6CF1u);  // 0046B051 mov dword ptr [esp+0x08], 0x784C6CF1
    c.eax = R32(c.eax);  // 0046B059 mov eax, [eax]
    W32(c.esp + 0x4u, c.eax);  // 0046B05B mov [esp+0x04], eax
    return Jump(c, R32(0x9221A4u));  // 0046B05F jmp [0x009221A4]
}

// BroLvl_oran_EndOn_Client_GetVelocity_46CFE0 (0046CFE0): calls the script interface's Scr_EndOn, the script interface's Client_GetVelocity, the script interface's Player_Call24EBF0, Scr_WaitFrames
void BroLvl_oran_EndOn_Client_GetVelocity_46CFE0(X86Context& c) {
    float fa = 0, fb = 0;
    c.eax = R32(0x921D04u);  // 0046CFE0 mov eax, [0x00921D04]
    c.esp = c.esp - 0x18u;  // 0046CFE5 sub esp, 0x18
    if (c.eax != 0) {  // 0046CFEA jz 0x0046CFF1
        c.eax = c.eax + 0x4u;  // 0046CFEC add eax, 0x04
        goto loc_0046CFF3;  // 0046CFEF jmp 0x0046CFF3
    }
    c.eax = 0u;  // 0046CFF1 xor eax, eax
loc_0046CFF3:
    c.eax = R32(c.eax);  // 0046CFF3 mov eax, [eax]
    Push(c, 0x9A0D43E2u);  // 0046CFF5 push 0x9A0D43E2
    Push(c, c.eax);  // 0046CFFA push eax
    CallAt(c, R32(0x922188u), 0x0046D001);  // 0046CFFB call [0x00922188]
    LoadSS(c, 0, R32(0x922EB8u));  // 0046D001 movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x8u;  // 0046D009 add esp, 0x08
    W32(c.esp, c.xmm[0].u[0]);  // 0046D00C movss [esp], xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0046D011 movss [esp+0x04], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0046D017 movss [esp+0x08], xmm0
    c.ecx = c.ecx;  // 0046D01D lea ecx, [ecx]
loc_0046D020:
    c.eax = R32(0x921D04u);  // 0046D020 mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x7F8u);  // 0046D025 mov eax, [eax+0x7F8]
    Push(c, c.eax);  // 0046D02B push eax
    c.ecx = c.esp + 0x10u;  // 0046D02C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0046D030 push ecx
    CallAt(c, R32(0x922800u), 0x0046D037);  // 0046D031 call [0x00922800]
    c.edx = R32(c.eax);  // 0046D037 mov edx, [eax]
    LoadSS(c, 0, R32(0x83EB5Cu));  // 0046D039 movss xmm0, dword ptr [0x0083EB5C]
    W32(c.esp + 0x8u, c.edx);  // 0046D041 mov [esp+0x08], edx
    c.ecx = R32(c.eax + 0x4u);  // 0046D045 mov ecx, [eax+0x04]
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 0046D048 movss xmm1, dword ptr [esp+0x08]
    W32(c.esp + 0xCu, c.ecx);  // 0046D04E mov [esp+0x0C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0046D052 mov edx, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0046D055 add esp, 0x08
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x8u, c.edx);  // 0046D05B mov [esp+0x08], edx
    if (fa > fb) {  // 0046D05F jbe 0x0046D080
        c.ecx = R32(0x921D04u);  // 0046D061 mov ecx, [0x00921D04]
        c.eax = c.esp;  // 0046D067 lea eax, [esp]
        W32(c.esp, c.xmm[0].u[0]);  // 0046D06A movss [esp], xmm0
        c.edx = R32(c.ecx + 0x7F8u);  // 0046D06F mov edx, [ecx+0x7F8]
        Push(c, c.eax);  // 0046D075 push eax
        Push(c, c.edx);  // 0046D076 push edx
        CallAt(c, R32(0x9227FCu), 0x0046D07D);  // 0046D077 call [0x009227FC]
        c.esp = c.esp + 0x8u;  // 0046D07D add esp, 0x08
    }
    Push(c, 0x0u);  // 0046D080 push 0x00
    CallAt(c, 0x0011E540, 0x0046D087);  // 0046D082 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0046D087 add esp, 0x04
    goto loc_0046D020;  // 0046D08A jmp 0x0046D020
}

// BroLvl_oran_EndOn_IsAlive (0046D360): calls the script interface's Scr_EndOn, the script interface's GScr_IsAlive, Scr_WaitFrames, the script interface's GScr_IsAlive, the script interface's Scr_QueueNotify (2 times)
void BroLvl_oran_EndOn_IsAlive(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921D04u);  // 0046D360 mov eax, [0x00921D04]
    ua = c.eax;
    Push(c, c.esi);  // 0046D367 push esi
    Push(c, c.edi);  // 0046D368 push edi
    if (ua != 0) {  // 0046D369 jz 0x0046D370
        c.eax = c.eax + 0x4u;  // 0046D36B add eax, 0x04
        goto loc_0046D372;  // 0046D36E jmp 0x0046D372
    }
    c.eax = 0u;  // 0046D370 xor eax, eax
loc_0046D372:
    c.edi = R32(c.esp + 0x14u);  // 0046D372 mov edi, [esp+0x14]
    c.eax = R32(c.eax);  // 0046D376 mov eax, [eax]
    Push(c, c.edi);  // 0046D378 push edi
    Push(c, c.eax);  // 0046D379 push eax
    CallAt(c, R32(0x922188u), 0x0046D380);  // 0046D37A call [0x00922188]
    c.esi = R32(c.esp + 0x18u);  // 0046D380 mov esi, [esp+0x18]
    Push(c, c.esi);  // 0046D384 push esi
    CallAt(c, R32(0x922210u), 0x0046D38B);  // 0046D385 call [0x00922210]
    c.esp = c.esp + 0xCu;  // 0046D38B add esp, 0x0C
    if (c.eax == 0) goto loc_0046D3A7;  // 0046D390 jz 0x0046D3A7
loc_0046D392:
    Push(c, 0x0u);  // 0046D392 push 0x00
    CallAt(c, 0x0011E540, 0x0046D399);  // 0046D394 call 0x0011E540
    Push(c, c.esi);  // 0046D399 push esi
    CallAt(c, R32(0x922210u), 0x0046D3A0);  // 0046D39A call [0x00922210]
    c.esp = c.esp + 0x8u;  // 0046D3A0 add esp, 0x08
    if (c.eax != 0) goto loc_0046D392;  // 0046D3A5 jnz 0x0046D392
loc_0046D3A7:
    c.eax = R32(0x921D04u);  // 0046D3A7 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 0046D3AE jz 0x0046D3C3
        c.eax = c.eax + 0x4u;  // 0046D3B0 add eax, 0x04
        c.eax = R32(c.eax);  // 0046D3B3 mov eax, [eax]
        Push(c, c.edi);  // 0046D3B5 push edi
        Push(c, c.eax);  // 0046D3B6 push eax
        CallAt(c, R32(0x9221A4u), 0x0046D3BD);  // 0046D3B7 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 0046D3BD add esp, 0x08
        c.edi = Pop(c);  // 0046D3C0 pop edi
        c.esi = Pop(c);  // 0046D3C1 pop esi
        return Ret(c);  // 0046D3C2 ret
    }
    c.eax = 0u;  // 0046D3C3 xor eax, eax
    c.eax = R32(c.eax);  // 0046D3C5 mov eax, [eax]
    Push(c, c.edi);  // 0046D3C7 push edi
    Push(c, c.eax);  // 0046D3C8 push eax
    CallAt(c, R32(0x9221A4u), 0x0046D3CF);  // 0046D3C9 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0046D3CF add esp, 0x08
    c.edi = Pop(c);  // 0046D3D2 pop edi
    c.esi = Pop(c);  // 0046D3D3 pop esi
    return Ret(c);  // 0046D3D4 ret
}

// BroLvl_oran_WaitTill_PlaySound_plane_explode_ground_a (0046D640): calls Scr_WaitTill, the script interface's GScr_PlaySound ("plane_explode_ground_a"); in an SEH frame, its script strings released
void BroLvl_oran_WaitTill_PlaySound_plane_explode_ground_a(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0046D640 push 0xFFFFFFFF
    Push(c, 0x33F7A7u);  // 0046D642 push 0x33F7A7
    c.eax = R32(c.fs_base);  // 0046D647 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046D64D push eax
    W32(c.fs_base, c.esp);  // 0046D64E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0046D655 push ecx
    Push(c, c.esi);  // 0046D656 push esi
    c.esi = R32(c.esp + 0x18u);  // 0046D657 mov esi, [esp+0x18]
    c.eax = 0x485DE552u;  // 0046D65B mov eax, 0x485DE552
    Push(c, c.eax);  // 0046D660 push eax
    Push(c, c.ecx);  // 0046D661 push ecx
    c.eax = c.esp;  // 0046D662 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0046D664 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 0046D668 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0046D66F);  // 0046D66A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0046D66F add esp, 0x08
    Push(c, 0x7F5DF4u);  // 0046D672 push 0x7F5DF4
    c.ecx = c.esp + 0x1Cu;  // 0046D677 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0046D680);  // 0046D67B call 0x0011EB50
    Push(c, 0x0u);  // 0046D680 push 0x00
    Push(c, 0x0u);  // 0046D682 push 0x00
    Push(c, 0x0u);  // 0046D684 push 0x00
    c.eax = c.esp + 0x24u;  // 0046D686 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0046D68A push eax
    Push(c, c.esi);  // 0046D68B push esi
    W32(c.esp + 0x24u, 0x0u);  // 0046D68C mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221DCu), 0x0046D69A);  // 0046D694 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0046D69A add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0046D69D lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0046D6A1 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046D6AE);  // 0046D6A9 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0046D6AE mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0046D6B2 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0046D6B9 pop esi
    c.esp = c.esp + 0x10u;  // 0046D6BA add esp, 0x10
    return Ret(c);  // 0046D6BD ret
}

// BroLvl_oran_EndOn_WaitTill (0046E7E0): calls the script interface's Scr_EndOn (2 times), Scr_WaitTill, the script interface's Ent_StopScriptedAnim, the script interface's Scr_QueueNotify (notify hash 0xA338A980); sets to 1 the byte +0x854 of an object it holds (the level object for a notify)
void BroLvl_oran_EndOn_WaitTill(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921D04u);  // 0046E7E0 mov eax, [0x00921D04]
    ua = c.eax;
    Push(c, c.esi);  // 0046E7E7 push esi
    if (ua != 0) {  // 0046E7E8 jz 0x0046E7EF
        c.eax = c.eax + 0x4u;  // 0046E7EA add eax, 0x04
        goto loc_0046E7F1;  // 0046E7ED jmp 0x0046E7F1
    }
    c.eax = 0u;  // 0046E7EF xor eax, eax
loc_0046E7F1:
    c.eax = R32(c.eax);  // 0046E7F1 mov eax, [eax]
    Push(c, 0xA338A980u);  // 0046E7F3 push 0xA338A980
    Push(c, c.eax);  // 0046E7F8 push eax
    CallAt(c, R32(0x922188u), 0x0046E7FF);  // 0046E7F9 call [0x00922188]
    c.esi = R32(c.esp + 0x10u);  // 0046E7FF mov esi, [esp+0x10]
    Push(c, 0x6730AE8u);  // 0046E803 push 0x6730AE8
    Push(c, c.esi);  // 0046E808 push esi
    CallAt(c, R32(0x922188u), 0x0046E80F);  // 0046E809 call [0x00922188]
    c.esp = c.esp + 0x10u;  // 0046E80F add esp, 0x10
    c.eax = 0xCE270885u;  // 0046E812 mov eax, 0xCE270885
    Push(c, c.eax);  // 0046E817 push eax
    Push(c, c.ecx);  // 0046E818 push ecx
    c.eax = c.esp;  // 0046E819 mov eax, esp
    W32(c.eax, c.esi);  // 0046E81B mov [eax], esi
    CallAt(c, 0x0011E570, 0x0046E822);  // 0046E81D call 0x0011E570
    Push(c, c.esi);  // 0046E822 push esi
    CallAt(c, R32(0x9224C8u), 0x0046E829);  // 0046E823 call [0x009224C8]
    c.eax = R32(0x921D04u);  // 0046E829 mov eax, [0x00921D04]
    W8(c.eax + 0x854u, uint8_t(0x1u));  // 0046E82E mov byte ptr [eax+0x854], 0x01
    c.ecx = R32(0x921D04u);  // 0046E835 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x4u);  // 0046E83B mov edx, [ecx+0x04]
    Push(c, 0xA338A980u);  // 0046E83E push 0xA338A980
    Push(c, c.edx);  // 0046E843 push edx
    CallAt(c, R32(0x9221A4u), 0x0046E84A);  // 0046E844 call [0x009221A4]
    c.esp = c.esp + 0x14u;  // 0046E84A add esp, 0x14
    c.esi = Pop(c);  // 0046E84D pop esi
    return Ret(c);  // 0046E84E ret
}

// BroLvl_oran_Vehicle_AttachPath_Vehicle_StartPath (004724C0): calls the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, BroLvl_oran_SetFieldB8826C68ByKind, Scr_WaitTill, the script interface's Scr_QueueNotify (2 times) (notify hash 0x404A19AE)
void BroLvl_oran_Vehicle_AttachPath_Vehicle_StartPath(X86Context& c) {
    Push(c, c.esi);  // 004724C0 push esi
    c.esi = R32(c.esp + 0x8u);  // 004724C1 mov esi, [esp+0x08]
    c.eax = c.esp + 0xCu;  // 004724C5 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004724C9 push eax
    Push(c, c.esi);  // 004724CA push esi
    CallAt(c, R32(0x92287Cu), 0x004724D1);  // 004724CB call [0x0092287C]
    Push(c, c.esi);  // 004724D1 push esi
    CallAt(c, R32(0x922880u), 0x004724D8);  // 004724D2 call [0x00922880]
    c.esp = c.esp + 0xCu;  // 004724D8 add esp, 0x0C
    c.eax = 0x6279A34u;  // 004724DB mov eax, 0x6279A34
    Push(c, c.eax);  // 004724E0 push eax
    Push(c, c.ecx);  // 004724E1 push ecx
    c.eax = c.esp;  // 004724E2 mov eax, esp
    W32(c.eax, c.esi);  // 004724E4 mov [eax], esi
    CallAt(c, 0x0046EAB0, 0x004724EB);  // 004724E6 call 0x0046EAB0
    c.esp = c.esp + 0x8u;  // 004724EB add esp, 0x08
    c.eax = 0x485DE552u;  // 004724EE mov eax, 0x485DE552
    Push(c, c.eax);  // 004724F3 push eax
    Push(c, c.ecx);  // 004724F4 push ecx
    c.eax = c.esp;  // 004724F5 mov eax, esp
    W32(c.eax, c.esi);  // 004724F7 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004724FE);  // 004724F9 call 0x0011E570
    c.eax = R32(0x921D04u);  // 004724FE mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 00472503 add esp, 0x08
    if (c.eax != 0) {  // 00472508 jz 0x00472521
        c.ecx = R32(c.eax + 0x4u);  // 0047250A mov ecx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 0047250D add eax, 0x04
        Push(c, 0x404A19AEu);  // 00472510 push 0x404A19AE
        Push(c, c.ecx);  // 00472515 push ecx
        CallAt(c, R32(0x9221A4u), 0x0047251C);  // 00472516 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 0047251C add esp, 0x08
        c.esi = Pop(c);  // 0047251F pop esi
        return Ret(c);  // 00472520 ret
    }
    c.eax = 0u;  // 00472521 xor eax, eax
    c.ecx = R32(c.eax);  // 00472523 mov ecx, [eax]
    Push(c, 0x404A19AEu);  // 00472525 push 0x404A19AE
    Push(c, c.ecx);  // 0047252A push ecx
    CallAt(c, R32(0x9221A4u), 0x00472531);  // 0047252B call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00472531 add esp, 0x08
    c.esi = Pop(c);  // 00472534 pop esi
    return Ret(c);  // 00472535 ret
}

// BroLvl_oran_SpawnSquadMember_473990 (00473990): calls BroLvl_oran_SpawnSquadMember; in an SEH frame, its script strings released
void BroLvl_oran_SpawnSquadMember_473990(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00473990 push 0xFFFFFFFF
    Push(c, 0x33FF40u);  // 00473992 push 0x33FF40
    c.eax = R32(c.fs_base);  // 00473997 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047399D push eax
    W32(c.fs_base, c.esp);  // 0047399E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004739A5 push ecx
    Push(c, c.esi);  // 004739A6 push esi
    c.ecx = R32(0x922EC4u);  // 004739A7 mov ecx, [0x00922EC4]
    c.edx = R32(0x922EC8u);  // 004739AD mov edx, [0x00922EC8]
    c.esp = c.esp - 0xCu;  // 004739B3 sub esp, 0x0C
    c.eax = c.esp;  // 004739B6 mov eax, esp
    W32(c.eax, c.ecx);  // 004739B8 mov [eax], ecx
    c.ecx = R32(0x922ECCu);  // 004739BA mov ecx, [0x00922ECC]
    Push(c, c.ecx);  // 004739C0 push ecx
    W32(c.eax + 0x4u, c.edx);  // 004739C1 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 004739C4 mov [eax+0x08], ecx
    W32(c.esp + 0x14u, c.esp);  // 004739C7 mov [esp+0x14], esp
    c.eax = c.esp;  // 004739CB mov eax, esp
    Push(c, c.ecx);  // 004739CD push ecx
    c.edx = c.esp + 0x30u;  // 004739CE lea edx, [esp+0x30]
    c.ecx = c.esp;  // 004739D2 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004739D4 mov [esp+0x18], esp
    Push(c, c.edx);  // 004739D8 push edx
    W32(c.esp + 0x28u, 0x0u);  // 004739D9 mov dword ptr [esp+0x28], 0x00
    W8(c.eax, uint8_t(0x0u));  // 004739E1 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011D5E0, 0x004739E9);  // 004739E4 call 0x0011D5E0
    c.esi = R32(c.esp + 0x2Cu);  // 004739E9 mov esi, [esp+0x2C]
    Push(c, c.esi);  // 004739ED push esi
    CallAt(c, 0x004706B0, 0x004739F3);  // 004739EE call 0x004706B0
    c.esp = c.esp + 0x18u;  // 004739F3 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 004739F6 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004739FA mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00473A07);  // 00473A02 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00473A07 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 00473A0B mov eax, esi
    W32(c.fs_base, c.ecx);  // 00473A0D mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00473A14 pop esi
    c.esp = c.esp + 0x10u;  // 00473A15 add esp, 0x10
    return Ret(c);  // 00473A18 ret
}

// BroLvl_oran_SpawnSquadMember (00473A20): calls BroLvl_oran_SpawnSquadMember; in an SEH frame, its script strings released
void BroLvl_oran_SpawnSquadMember(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00473A20 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00473A26 push 0xFFFFFFFF
    Push(c, 0x33FF52u);  // 00473A28 push 0x33FF52
    Push(c, c.eax);  // 00473A2D push eax
    W32(c.fs_base, c.esp);  // 00473A2E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00473A35 push esi
    c.ecx = R32(0x922EC4u);  // 00473A36 mov ecx, [0x00922EC4]
    c.edx = R32(0x922EC8u);  // 00473A3C mov edx, [0x00922EC8]
    c.esp = c.esp - 0xCu;  // 00473A42 sub esp, 0x0C
    c.eax = c.esp;  // 00473A45 mov eax, esp
    W32(c.eax, c.ecx);  // 00473A47 mov [eax], ecx
    c.ecx = R32(0x922ECCu);  // 00473A49 mov ecx, [0x00922ECC]
    W32(c.eax + 0x4u, c.edx);  // 00473A4F mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x28u);  // 00473A52 mov edx, [esp+0x28]
    Push(c, c.edx);  // 00473A56 push edx
    Push(c, c.ecx);  // 00473A57 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00473A58 mov [eax+0x08], ecx
    c.eax = c.esp + 0x2Cu;  // 00473A5B lea eax, [esp+0x2C]
    c.ecx = c.esp;  // 00473A5F mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00473A61 mov [esp+0x30], esp
    Push(c, c.eax);  // 00473A65 push eax
    W32(c.esp + 0x24u, 0x0u);  // 00473A66 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5E0, 0x00473A73);  // 00473A6E call 0x0011D5E0
    c.esi = R32(c.esp + 0x28u);  // 00473A73 mov esi, [esp+0x28]
    Push(c, c.esi);  // 00473A77 push esi
    CallAt(c, 0x004706B0, 0x00473A7D);  // 00473A78 call 0x004706B0
    c.esp = c.esp + 0x18u;  // 00473A7D add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 00473A80 lea ecx, [esp+0x18]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00473A84 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00473A91);  // 00473A8C call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00473A91 mov ecx, [esp+0x04]
    c.eax = c.esi;  // 00473A95 mov eax, esi
    W32(c.fs_base, c.ecx);  // 00473A97 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00473A9E pop esi
    c.esp = c.esp + 0xCu;  // 00473A9F add esp, 0x0C
    return Ret(c);  // 00473AA2 ret
}

// BroLvl_oran_Wait_HudSetTextByHash (00474790): calls Scr_Wait, the script interface's GScr_HudSetTextByHash; in an SEH frame, its script strings released
void BroLvl_oran_Wait_HudSetTextByHash(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 00474790 push 0xFFFFFFFF
    Push(c, 0x34003Eu);  // 00474792 push 0x34003E
    c.eax = R32(c.fs_base);  // 00474797 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047479D push eax
    W32(c.fs_base, c.esp);  // 0047479E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004747A5 sub esp, 0x0C
    c.eax = 0u;  // 004747A8 xor eax, eax
    Push(c, c.esi);  // 004747AA push esi
    W32(c.esp + 0x4u, c.eax);  // 004747AB mov [esp+0x04], eax
    W32(c.esp + 0x8u, c.eax);  // 004747AF mov [esp+0x08], eax
    W32(c.esp + 0xCu, c.eax);  // 004747B3 mov [esp+0x0C], eax
    c.ecx = R32(c.esp + 0x28u);  // 004747B7 mov ecx, [esp+0x28]
    c.esi = R32(0x922EB4u);  // 004747BB mov esi, [0x00922EB4]
    W32(c.esp + 0x28u, c.ecx);  // 004747C1 mov [esp+0x28], ecx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 004747C5 movss xmm0, dword ptr [esp+0x28]
    fa = c.xmm[0].f[0]; fb = F(0x922EACu);
    W32(c.esp + 0x18u, c.eax);  // 004747D2 mov [esp+0x18], eax
    SetHigh8(c.eax, LahfOf(fa, fb));  // 004747D6 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 004747DA jnp 0x004747E5
        Push(c, c.ecx);  // 004747DC push ecx
        CallAt(c, 0x0011E4F0, 0x004747E2);  // 004747DD call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 004747E2 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 004747E5 mov eax, [esp+0x24]
    if (c.eax == 0x7A507EB8u) {  // 004747EE jnz 0x004747F7
        c.esi = 0x77C16D86u;  // 004747F0 mov esi, 0x77C16D86
        goto loc_00474811;  // 004747F5 jmp 0x00474811
    }
    if (c.eax == 0x82D1B891u) {  // 004747FC jnz 0x00474805
        c.esi = 0x72BD3008u;  // 004747FE mov esi, 0x72BD3008
        goto loc_00474811;  // 00474803 jmp 0x00474811
    }
    if (c.eax != 0xA1498081u) goto loc_00474811;  // 0047480A jnz 0x00474811
    c.esi = 0x686FC588u;  // 0047480C mov esi, 0x686FC588
loc_00474811:
    Push(c, c.esi);  // 00474811 push esi
    CallAt(c, R32(0x922364u), 0x00474818);  // 00474812 call [0x00922364]
    c.ecx = R32(c.esp + 0x14u);  // 00474818 mov ecx, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 0047481C add esp, 0x04
    c.esi = Pop(c);  // 0047481F pop esi
    W32(c.fs_base, c.ecx);  // 00474820 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 00474827 add esp, 0x18
    return Ret(c);  // 0047482A ret
}

// BroLvl_oran_EndOn_QueueNotify_event4_hanger1_stair_guy (00478550): calls the script interface's Scr_EndOn, 0x474830 ("event4_hanger1_stair_guy"), the script interface's Scr_QueueNotify (2 times) (notify hash 0xF2D8ACE7)
void BroLvl_oran_EndOn_QueueNotify_event4_hanger1_stair_guy(X86Context& c) {
    Push(c, c.ecx);  // 00478550 push ecx
    c.eax = R32(0x921D04u);  // 00478551 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 00478558 jz 0x0047855F
        c.eax = c.eax + 0x4u;  // 0047855A add eax, 0x04
        goto loc_00478561;  // 0047855D jmp 0x00478561
    }
    c.eax = 0u;  // 0047855F xor eax, eax
loc_00478561:
    c.eax = R32(c.eax);  // 00478561 mov eax, [eax]
    Push(c, 0xF2D8ACE7u);  // 00478563 push 0xF2D8ACE7
    Push(c, c.eax);  // 00478568 push eax
    CallAt(c, R32(0x922188u), 0x0047856F);  // 00478569 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0047856F add esp, 0x08
    c.eax = 0xD786B4Cu;  // 00478572 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00478577 push eax
    Push(c, c.ecx);  // 00478578 push ecx
    c.ecx = c.esp;  // 00478579 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0047857B mov [esp+0x08], esp
    Push(c, 0x7F9EBCu);  // 0047857F push 0x7F9EBC
    CallAt(c, 0x0011EB50, 0x00478589);  // 00478584 call 0x0011EB50
    CallAt(c, 0x00474830, 0x0047858E);  // 00478589 call 0x00474830
    c.eax = R32(0x921D04u);  // 0047858E mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 00478593 add esp, 0x08
    if (c.eax != 0) {  // 00478598 jz 0x004785AF
        c.eax = c.eax + 0x4u;  // 0047859A add eax, 0x04
        c.eax = R32(c.eax);  // 0047859D mov eax, [eax]
        Push(c, 0xF2D8ACE7u);  // 0047859F push 0xF2D8ACE7
        Push(c, c.eax);  // 004785A4 push eax
        CallAt(c, R32(0x9221A4u), 0x004785AB);  // 004785A5 call [0x009221A4]
        c.esp = c.esp + 0xCu;  // 004785AB add esp, 0x0C
        return Ret(c);  // 004785AE ret
    }
    c.eax = 0u;  // 004785AF xor eax, eax
    c.eax = R32(c.eax);  // 004785B1 mov eax, [eax]
    Push(c, 0xF2D8ACE7u);  // 004785B3 push 0xF2D8ACE7
    Push(c, c.eax);  // 004785B8 push eax
    CallAt(c, R32(0x9221A4u), 0x004785BF);  // 004785B9 call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 004785BF add esp, 0x0C
    return Ret(c);  // 004785C2 ret
}

// BroLvl_oran_hawkins (0047D0F0): calls 0x473990 ("hawkins"), 0x473990 ("bloomfield"), 0x473990 ("kelly"), 0x473990 ("denley")
void BroLvl_oran_hawkins(X86Context& c) {
    Push(c, c.ecx);  // 0047D0F0 push ecx
    Push(c, c.ecx);  // 0047D0F1 push ecx
    c.ecx = c.esp;  // 0047D0F2 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0047D0F4 mov [esp+0x04], esp
    Push(c, 0x7F96D8u);  // 0047D0F8 push 0x7F96D8
    CallAt(c, 0x0011EB50, 0x0047D102);  // 0047D0FD call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 0047D102 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0047D106 push eax
    CallAt(c, 0x00473990, 0x0047D10C);  // 0047D107 call 0x00473990
    c.esp = c.esp + 0x4u;  // 0047D10C add esp, 0x04
    c.ecx = c.esp;  // 0047D10F mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0047D111 mov [esp+0x04], esp
    Push(c, 0x7F602Cu);  // 0047D115 push 0x7F602C
    CallAt(c, 0x0011EB50, 0x0047D11F);  // 0047D11A call 0x0011EB50
    c.ecx = c.esp + 0x4u;  // 0047D11F lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0047D123 push ecx
    CallAt(c, 0x00473990, 0x0047D129);  // 0047D124 call 0x00473990
    c.esp = c.esp + 0x4u;  // 0047D129 add esp, 0x04
    c.ecx = c.esp;  // 0047D12C mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0047D12E mov [esp+0x04], esp
    Push(c, 0x7F6024u);  // 0047D132 push 0x7F6024
    CallAt(c, 0x0011EB50, 0x0047D13C);  // 0047D137 call 0x0011EB50
    c.edx = c.esp + 0x4u;  // 0047D13C lea edx, [esp+0x04]
    Push(c, c.edx);  // 0047D140 push edx
    CallAt(c, 0x00473990, 0x0047D146);  // 0047D141 call 0x00473990
    c.esp = c.esp + 0x4u;  // 0047D146 add esp, 0x04
    c.ecx = c.esp;  // 0047D149 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0047D14B mov [esp+0x04], esp
    Push(c, 0x7F96C0u);  // 0047D14F push 0x7F96C0
    CallAt(c, 0x0011EB50, 0x0047D159);  // 0047D154 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 0047D159 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0047D15D push eax
    CallAt(c, 0x00473990, 0x0047D163);  // 0047D15E call 0x00473990
    c.esp = c.esp + 0xCu;  // 0047D163 add esp, 0x0C
    return Ret(c);  // 0047D166 ret
}

// BroLvl_oran_StartThread_ent_ent_ent_ORAN_WaitTill (0048DA90): calls Scr_StartThread_ent_ent_ent_ORAN, Scr_WaitTill, BroScr_DeleteUndroppedBombs, the script interface's GScr_Delete
void BroLvl_oran_StartThread_ent_ent_ent_ORAN_WaitTill(X86Context& c) {
    Push(c, c.ecx);  // 0048DA90 push ecx
    c.eax = R32(c.esp + 0xCu);  // 0048DA91 mov eax, [esp+0x0C]
    LoadSS(c, 0, R32(0x922EACu));  // 0048DA95 movss xmm0, dword ptr [0x00922EAC]
    Push(c, c.esi);  // 0048DA9D push esi
    c.esi = R32(c.esp + 0xCu);  // 0048DA9E mov esi, [esp+0x0C]
    c.ecx = c.esp + 0x4u;  // 0048DAA2 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0048DAA6 push ecx
    c.edx = c.esp + 0x14u;  // 0048DAA7 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0048DAAB push edx
    Push(c, c.ecx);  // 0048DAAC push ecx
    W32(c.esp + 0x1Cu, c.eax);  // 0048DAAD mov [esp+0x1C], eax
    c.eax = c.esp;  // 0048DAB1 mov eax, esp
    Push(c, 0x489870u);  // 0048DAB3 push 0x489870
    Push(c, 0x0u);  // 0048DAB8 push 0x00
    Push(c, 0x0u);  // 0048DABA push 0x00
    Push(c, 0x0u);  // 0048DABC push 0x00
    Push(c, 0x0u);  // 0048DABE push 0x00
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0048DAC0 movss [esp+0x24], xmm0
    W32(c.eax, c.esi);  // 0048DAC6 mov [eax], esi
    CallAt(c, 0x004B0D60, 0x0048DACD);  // 0048DAC8 call 0x004B0D60
    c.esp = c.esp + 0x20u;  // 0048DACD add esp, 0x20
    c.eax = 0x710AFFEFu;  // 0048DAD0 mov eax, 0x710AFFEF
    Push(c, c.eax);  // 0048DAD5 push eax
    Push(c, c.ecx);  // 0048DAD6 push ecx
    c.eax = c.esp;  // 0048DAD7 mov eax, esp
    W32(c.eax, c.esi);  // 0048DAD9 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0048DAE0);  // 0048DADB call 0x0011E570
    c.esp = c.esp + 0x4u;  // 0048DAE0 add esp, 0x04
    c.eax = c.esp;  // 0048DAE3 mov eax, esp
    W32(c.eax, c.esi);  // 0048DAE5 mov [eax], esi
    CallAt(c, 0x0014B780, 0x0048DAEC);  // 0048DAE7 call 0x0014B780
    Push(c, c.esi);  // 0048DAEC push esi
    CallAt(c, R32(0x922540u), 0x0048DAF3);  // 0048DAED call [0x00922540]
    c.esp = c.esp + 0x8u;  // 0048DAF3 add esp, 0x08
    c.esi = Pop(c);  // 0048DAF6 pop esi
    c.ecx = Pop(c);  // 0048DAF7 pop ecx
    return Ret(c);  // 0048DAF8 ret
}

// Scr_CallThread_ent_hash_ORAN (004B08E0): calls the script interface's ScrIface_Alloc, the script interface's Scr_BeginThread, the script interface's Scr_InThread, Scr_WaitFrames
void Scr_CallThread_ent_hash_ORAN(X86Context& c) {
    Push(c, 0x10u);  // 004B08E0 push 0x10
    CallAt(c, R32(0x922928u), 0x004B08E8);  // 004B08E2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 004B08E8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 004B08EC add esp, 0x04
    if (c.eax != 0) {  // 004B08F1 jz 0x004B090E
        c.edx = R32(c.esp + 0x14u);  // 004B08F3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 004B08F7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 004B08FA mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4B00u);  // 004B08FE mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x8u, c.ecx);  // 004B0904 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 004B0907 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 004B0909 mov [eax+0x0C], edx
        goto loc_004B0910;  // 004B090C jmp 0x004B0910
    }
    c.eax = 0u;  // 004B090E xor eax, eax
loc_004B0910:
    c.edx = R32(c.esp + 0x4u);  // 004B0910 mov edx, [esp+0x04]
    Push(c, c.esi);  // 004B0914 push esi
    Push(c, c.edx);  // 004B0915 push edx
    c.edx = R32(c.esp + 0x10u);  // 004B0916 mov edx, [esp+0x10]
    Push(c, c.eax);  // 004B091A push eax
    c.eax = R32(c.esp + 0x1Cu);  // 004B091B mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 004B091F push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 004B0920 mov ecx, [esp+0x1C]
    Push(c, c.eax);  // 004B0924 push eax
    Push(c, c.ecx);  // 004B0925 push ecx
    Push(c, c.edx);  // 004B0926 push edx
    CallAt(c, R32(0x922168u), 0x004B092D);  // 004B0927 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 004B092D add esp, 0x18
    c.esi = c.eax;  // 004B0930 mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x004B0938);  // 004B0932 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 004B093A jz 0x004B0946
        Push(c, 0x0u);  // 004B093C push 0x00
        CallAt(c, 0x0011E540, 0x004B0943);  // 004B093E call 0x0011E540
        c.esp = c.esp + 0x4u;  // 004B0943 add esp, 0x04
    }
    c.eax = c.esi;  // 004B0946 mov eax, esi
    c.esi = Pop(c);  // 004B0948 pop esi
    return Ret(c);  // 004B0949 ret
}

// Scr_CallThread_ent_hash_ORAN_4B09E0 (004B09E0): calls the script interface's ScrIface_Alloc, the script interface's Scr_BeginThread, the script interface's Scr_InThread, Scr_WaitFrames (the same code as Scr_CallThread_ent_hash_ORAN, 0x004B08E0, of ORAN)
void Scr_CallThread_ent_hash_ORAN_4B09E0(X86Context& c) {
    Push(c, 0x10u);  // 004B09E0 push 0x10
    CallAt(c, R32(0x922928u), 0x004B09E8);  // 004B09E2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 004B09E8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 004B09EC add esp, 0x04
    if (c.eax != 0) {  // 004B09F1 jz 0x004B0A0E
        c.edx = R32(c.esp + 0x14u);  // 004B09F3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 004B09F7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 004B09FA mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4A28u);  // 004B09FE mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x8u, c.ecx);  // 004B0A04 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 004B0A07 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 004B0A09 mov [eax+0x0C], edx
        goto loc_004B0A10;  // 004B0A0C jmp 0x004B0A10
    }
    c.eax = 0u;  // 004B0A0E xor eax, eax
loc_004B0A10:
    c.edx = R32(c.esp + 0x4u);  // 004B0A10 mov edx, [esp+0x04]
    Push(c, c.esi);  // 004B0A14 push esi
    Push(c, c.edx);  // 004B0A15 push edx
    c.edx = R32(c.esp + 0x10u);  // 004B0A16 mov edx, [esp+0x10]
    Push(c, c.eax);  // 004B0A1A push eax
    c.eax = R32(c.esp + 0x1Cu);  // 004B0A1B mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 004B0A1F push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 004B0A20 mov ecx, [esp+0x1C]
    Push(c, c.eax);  // 004B0A24 push eax
    Push(c, c.ecx);  // 004B0A25 push ecx
    Push(c, c.edx);  // 004B0A26 push edx
    CallAt(c, R32(0x922168u), 0x004B0A2D);  // 004B0A27 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 004B0A2D add esp, 0x18
    c.esi = c.eax;  // 004B0A30 mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x004B0A38);  // 004B0A32 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 004B0A3A jz 0x004B0A46
        Push(c, 0x0u);  // 004B0A3C push 0x00
        CallAt(c, 0x0011E540, 0x004B0A43);  // 004B0A3E call 0x0011E540
        c.esp = c.esp + 0x4u;  // 004B0A43 add esp, 0x04
    }
    c.eax = c.esi;  // 004B0A46 mov eax, esi
    c.esi = Pop(c);  // 004B0A48 pop esi
    return Ret(c);  // 004B0A49 ret
}

// Scr_CallThread_ent_hash_ORAN_4B0BD0 (004B0BD0): calls the script interface's ScrIface_Alloc, the script interface's Scr_BeginThread, the script interface's Scr_InThread, Scr_WaitFrames (the same code as Scr_CallThread_ent_hash_ORAN, 0x004B08E0, of ORAN)
void Scr_CallThread_ent_hash_ORAN_4B0BD0(X86Context& c) {
    Push(c, 0x10u);  // 004B0BD0 push 0x10
    CallAt(c, R32(0x922928u), 0x004B0BD8);  // 004B0BD2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 004B0BD8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 004B0BDC add esp, 0x04
    if (c.eax != 0) {  // 004B0BE1 jz 0x004B0BFE
        c.edx = R32(c.esp + 0x14u);  // 004B0BE3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 004B0BE7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 004B0BEA mov edx, [esp+0x1C]
        W32(c.eax, 0x7F8F1Cu);  // 004B0BEE mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x8u, c.ecx);  // 004B0BF4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 004B0BF7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 004B0BF9 mov [eax+0x0C], edx
        goto loc_004B0C00;  // 004B0BFC jmp 0x004B0C00
    }
    c.eax = 0u;  // 004B0BFE xor eax, eax
loc_004B0C00:
    c.edx = R32(c.esp + 0x4u);  // 004B0C00 mov edx, [esp+0x04]
    Push(c, c.esi);  // 004B0C04 push esi
    Push(c, c.edx);  // 004B0C05 push edx
    c.edx = R32(c.esp + 0x10u);  // 004B0C06 mov edx, [esp+0x10]
    Push(c, c.eax);  // 004B0C0A push eax
    c.eax = R32(c.esp + 0x1Cu);  // 004B0C0B mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 004B0C0F push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 004B0C10 mov ecx, [esp+0x1C]
    Push(c, c.eax);  // 004B0C14 push eax
    Push(c, c.ecx);  // 004B0C15 push ecx
    Push(c, c.edx);  // 004B0C16 push edx
    CallAt(c, R32(0x922168u), 0x004B0C1D);  // 004B0C17 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 004B0C1D add esp, 0x18
    c.esi = c.eax;  // 004B0C20 mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x004B0C28);  // 004B0C22 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 004B0C2A jz 0x004B0C36
        Push(c, 0x0u);  // 004B0C2C push 0x00
        CallAt(c, 0x0011E540, 0x004B0C33);  // 004B0C2E call 0x0011E540
        c.esp = c.esp + 0x4u;  // 004B0C33 add esp, 0x04
    }
    c.eax = c.esi;  // 004B0C36 mov eax, esi
    c.esi = Pop(c);  // 004B0C38 pop esi
    return Ret(c);  // 004B0C39 ret
}

// Scr_WaitTillOutputEnt_ORAN (004B1590): calls Scr_WaitTill, the script interface's GScr_EntHasNotifyListener; in an SEH frame, its script strings released
void Scr_WaitTillOutputEnt_ORAN(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B1590 push 0xFFFFFFFF
    Push(c, 0x343208u);  // 004B1592 push 0x343208
    c.eax = R32(c.fs_base);  // 004B1597 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B159D push eax
    W32(c.fs_base, c.esp);  // 004B159E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004B15A5 sub esp, 0x10
    Push(c, c.ebx);  // 004B15A8 push ebx
    c.ebx = R32(c.esp + 0x2Cu);  // 004B15A9 mov ebx, [esp+0x2C]
    c.eax = R32(c.ebx);  // 004B15AD mov eax, [ebx]
    Push(c, c.esi);  // 004B15AF push esi
    Push(c, c.edi);  // 004B15B0 push edi
    W32(c.esp + 0xCu, 0x7F964Cu);  // 004B15B1 mov dword ptr [esp+0x0C], 0x7F964C
    W32(c.esp + 0x18u, c.eax);  // 004B15B9 mov [esp+0x18], eax
    c.esi = R32(c.esp + 0x30u);  // 004B15BD mov esi, [esp+0x30]
    c.edi = R32(c.esp + 0x2Cu);  // 004B15C1 mov edi, [esp+0x2C]
    Push(c, c.esi);  // 004B15C5 push esi
    Push(c, c.ecx);  // 004B15C6 push ecx
    c.eax = c.esp;  // 004B15C7 mov eax, esp
    W32(c.esp + 0x2Cu, 0x0u);  // 004B15C9 mov dword ptr [esp+0x2C], 0x00
    W32(c.esp + 0x3Cu, c.esp);  // 004B15D1 mov [esp+0x3C], esp
    W32(c.eax, c.edi);  // 004B15D5 mov [eax], edi
    CallAt(c, 0x0011E570, 0x004B15DC);  // 004B15D7 call 0x0011E570
    c.ecx = c.esp + 0x14u;  // 004B15DC lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004B15E0 push ecx
    Push(c, c.esi);  // 004B15E1 push esi
    Push(c, c.edi);  // 004B15E2 push edi
    CallAt(c, R32(0x9221B8u), 0x004B15E9);  // 004B15E3 call [0x009221B8]
    c.esp = c.esp + 0x14u;  // 004B15E9 add esp, 0x14
    if ((c.eax & 0xFF) != 0) {  // 004B15EE jz 0x004B15F6
        c.edx = R32(c.esp + 0x18u);  // 004B15F0 mov edx, [esp+0x18]
        W32(c.ebx, c.edx);  // 004B15F4 mov [ebx], edx
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 004B15F6 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 004B15FA pop edi
    c.esi = Pop(c);  // 004B15FB pop esi
    W32(c.fs_base, c.ecx);  // 004B15FC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004B1603 pop ebx
    c.esp = c.esp + 0x1Cu;  // 004B1604 add esp, 0x1C
    return Ret(c);  // 004B1607 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00466960) { decomp::BroLvl_oran_EndOn_Client_GetVelocity(ctx); }
DECOMP_FUNC(0046AF50) { decomp::BroLvl_oran_EndOn_WaitTill_46AF50(ctx); }
DECOMP_FUNC(0046AFE0) { decomp::BroLvl_oran_EndOn_WaitTill_46AFE0(ctx); }
DECOMP_FUNC(0046CFE0) { decomp::BroLvl_oran_EndOn_Client_GetVelocity_46CFE0(ctx); }
DECOMP_FUNC(0046D360) { decomp::BroLvl_oran_EndOn_IsAlive(ctx); }
DECOMP_FUNC(0046D640) { decomp::BroLvl_oran_WaitTill_PlaySound_plane_explode_ground_a(ctx); }
DECOMP_FUNC(0046E7E0) { decomp::BroLvl_oran_EndOn_WaitTill(ctx); }
DECOMP_FUNC(004724C0) { decomp::BroLvl_oran_Vehicle_AttachPath_Vehicle_StartPath(ctx); }
DECOMP_FUNC(00473990) { decomp::BroLvl_oran_SpawnSquadMember_473990(ctx); }
DECOMP_FUNC(00473A20) { decomp::BroLvl_oran_SpawnSquadMember(ctx); }
DECOMP_FUNC(00474790) { decomp::BroLvl_oran_Wait_HudSetTextByHash(ctx); }
DECOMP_FUNC(00478550) { decomp::BroLvl_oran_EndOn_QueueNotify_event4_hanger1_stair_guy(ctx); }
DECOMP_FUNC(0047D0F0) { decomp::BroLvl_oran_hawkins(ctx); }
DECOMP_FUNC(0048DA90) { decomp::BroLvl_oran_StartThread_ent_ent_ent_ORAN_WaitTill(ctx); }
DECOMP_FUNC(004B08E0) { decomp::Scr_CallThread_ent_hash_ORAN(ctx); }
DECOMP_FUNC(004B09E0) { decomp::Scr_CallThread_ent_hash_ORAN_4B09E0(ctx); }
DECOMP_FUNC(004B0BD0) { decomp::Scr_CallThread_ent_hash_ORAN_4B0BD0(ctx); }
DECOMP_FUNC(004B1590) { decomp::Scr_WaitTillOutputEnt_ORAN(ctx); }
