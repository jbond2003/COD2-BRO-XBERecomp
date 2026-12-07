// Small system functions: collision pools and trace settings, physics resets, the sound system, the file system and
// its requests, the save device, and the script VM's import calls and string helpers (its result setters, which
// suspend the script thread, are left to the recompiled code).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (ifs and loops where it jumps).
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// CM_SetQueryOrigin2D: the two words of the argument kept at 0x90a850 (the collision query's 2D point)
void CM_SetQueryOrigin2D(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000B2FF0 mov eax, [esp+0x04]
    c.ecx = R32(c.eax);  // 000B2FF4 mov ecx, [eax]
    W32(0x90A850u, c.ecx);  // 000B2FF6 mov [0x0090A850], ecx
    c.edx = R32(c.eax + 0x4u);  // 000B2FFC mov edx, [eax+0x04]
    W32(0x90A854u, c.edx);  // 000B2FFF mov [0x0090A854], edx
    return Ret(c);  // 000B3005 ret
}

// CM_Box12_Clear: twelve words at ecx cleared
void CM_Box12_Clear(X86Context& c) {
    c.eax = c.ecx;  // 000B4000 mov eax, ecx
    c.ecx = 0u;  // 000B4002 xor ecx, ecx
    W32(c.eax, c.ecx);  // 000B4004 mov [eax], ecx
    W32(c.eax + 0x4u, c.ecx);  // 000B4006 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.ecx);  // 000B4009 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.ecx);  // 000B400C mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.ecx);  // 000B400F mov [eax+0x10], ecx
    W32(c.eax + 0x14u, c.ecx);  // 000B4012 mov [eax+0x14], ecx
    W32(c.eax + 0x18u, c.ecx);  // 000B4015 mov [eax+0x18], ecx
    W32(c.eax + 0x1Cu, c.ecx);  // 000B4018 mov [eax+0x1C], ecx
    W32(c.eax + 0x20u, c.ecx);  // 000B401B mov [eax+0x20], ecx
    W32(c.eax + 0x24u, c.ecx);  // 000B401E mov [eax+0x24], ecx
    W32(c.eax + 0x28u, c.ecx);  // 000B4021 mov [eax+0x28], ecx
    W32(c.eax + 0x2Cu, c.ecx);  // 000B4024 mov [eax+0x2C], ecx
    return Ret(c);  // 000B4027 ret
}

// CM_SetTraceStart: the trace settings (0x90a87c): two words and a float of the arguments kept at +0x14..+0x1c
void CM_SetTraceStart(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B4070 mov eax, [0x0090A87C]
    c.ecx = R32(c.esp + 0x4u);  // 000B4075 mov ecx, [esp+0x04]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 000B4079 movss xmm0, dword ptr [esp+0x0C]
    W32(c.eax + 0x14u, c.ecx);  // 000B407F mov [eax+0x14], ecx
    c.edx = R32(0x90A87Cu);  // 000B4082 mov edx, [0x0090A87C]
    c.eax = R32(c.esp + 0x8u);  // 000B4088 mov eax, [esp+0x08]
    W32(c.edx + 0x18u, c.eax);  // 000B408C mov [edx+0x18], eax
    c.ecx = R32(0x90A87Cu);  // 000B408F mov ecx, [0x0090A87C]
    W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 000B4095 movss [ecx+0x1C], xmm0
    return Ret(c);  // 000B409A ret
}

// CM_SetTraceEnd: the trace settings (0x90a87c): two words and a float of the arguments kept at +0x20..+0x28
void CM_SetTraceEnd(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B40D0 mov eax, [0x0090A87C]
    c.ecx = R32(c.esp + 0x4u);  // 000B40D5 mov ecx, [esp+0x04]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 000B40D9 movss xmm0, dword ptr [esp+0x0C]
    W32(c.eax + 0x20u, c.ecx);  // 000B40DF mov [eax+0x20], ecx
    c.edx = R32(0x90A87Cu);  // 000B40E2 mov edx, [0x0090A87C]
    c.eax = R32(c.esp + 0x8u);  // 000B40E8 mov eax, [esp+0x08]
    W32(c.edx + 0x24u, c.eax);  // 000B40EC mov [edx+0x24], eax
    c.ecx = R32(0x90A87Cu);  // 000B40EF mov ecx, [0x0090A87C]
    W32(c.ecx + 0x28u, c.xmm[0].u[0]);  // 000B40F5 movss [ecx+0x28], xmm0
    return Ret(c);  // 000B40FA ret
}

// CM_TraceThunk: the trace settings (0x90a87c) and the argument passed on to 0xbe640
void CM_TraceThunk(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000B4170 mov eax, [esp+0x04]
    c.ecx = R32(0x90A87Cu);  // 000B4174 mov ecx, [0x0090A87C]
    Push(c, c.eax);  // 000B417A push eax
    CallAt(c, 0x000BE640, 0x000B4180);  // 000B417B call 0x000BE640
    return Ret(c);  // 000B4180 ret
}

// CM_Pool1C0_Reset: a pool of 0x1c0-byte entries reset: every index and entry address put back in order, none in use
void CM_Pool1C0_Reset(X86Context& c) {
    c.edx = R32(c.ecx + 0xCu);  // 000B57A0 mov edx, [ecx+0x0C]
    c.eax = 0u;  // 000B57A3 xor eax, eax
    // test edx, edx
    if (int32_t(c.edx) > 0) {  // 000B57A7 jle 0x000B57D0
        Push(c, c.ebx);  // 000B57A9 push ebx
        c.edx = 0u;  // 000B57AA xor edx, edx
        Push(c, c.edi);  // 000B57AC push edi
        // lea ecx, [ecx]: no change
        do {
            c.edi = R32(c.ecx + 0x8u);  // 000B57B0 mov edi, [ecx+0x08]
            W32(c.edi + c.eax * 4, c.eax);  // 000B57B3 mov [edi+eax*4], eax
            c.edi = R32(c.ecx);  // 000B57B6 mov edi, [ecx]
            c.ebx = R32(c.ecx + 0x4u);  // 000B57B8 mov ebx, [ecx+0x04]
            c.edi = c.edi + c.edx;  // 000B57BB add edi, edx
            W32(c.ebx + c.eax * 4, c.edi);  // 000B57BD mov [ebx+eax*4], edi
            c.edi = R32(c.ecx + 0xCu);  // 000B57C0 mov edi, [ecx+0x0C]
            c.eax = c.eax + 1u;  // 000B57C3 inc eax
            c.edx = c.edx + 0x1C0u;  // 000B57C4 add edx, 0x1C0
            // cmp eax, edi
        } while (int32_t(c.eax) < int32_t(c.edi));  // 000B57CC jl 0x000B57B0
        c.edi = Pop(c);  // 000B57CE pop edi
        c.ebx = Pop(c);  // 000B57CF pop ebx
    }
    W32(c.ecx + 0x10u, 0x0u);  // 000B57D0 mov dword ptr [ecx+0x10], 0x00
    return Ret(c);  // 000B57D7 ret
}

// CM_Pool170_Reset: a pool of 0x170-byte entries reset: every index and entry address put back in order, none in use
void CM_Pool170_Reset(X86Context& c) {
    c.edx = R32(c.ecx + 0xCu);  // 000B57E0 mov edx, [ecx+0x0C]
    c.eax = 0u;  // 000B57E3 xor eax, eax
    // test edx, edx
    if (int32_t(c.edx) > 0) {  // 000B57E7 jle 0x000B5810
        Push(c, c.ebx);  // 000B57E9 push ebx
        c.edx = 0u;  // 000B57EA xor edx, edx
        Push(c, c.edi);  // 000B57EC push edi
        // lea ecx, [ecx]: no change
        do {
            c.edi = R32(c.ecx + 0x8u);  // 000B57F0 mov edi, [ecx+0x08]
            W32(c.edi + c.eax * 4, c.eax);  // 000B57F3 mov [edi+eax*4], eax
            c.edi = R32(c.ecx);  // 000B57F6 mov edi, [ecx]
            c.ebx = R32(c.ecx + 0x4u);  // 000B57F8 mov ebx, [ecx+0x04]
            c.edi = c.edi + c.edx;  // 000B57FB add edi, edx
            W32(c.ebx + c.eax * 4, c.edi);  // 000B57FD mov [ebx+eax*4], edi
            c.edi = R32(c.ecx + 0xCu);  // 000B5800 mov edi, [ecx+0x0C]
            c.eax = c.eax + 1u;  // 000B5803 inc eax
            c.edx = c.edx + 0x170u;  // 000B5804 add edx, 0x170
            // cmp eax, edi
        } while (int32_t(c.eax) < int32_t(c.edi));  // 000B580C jl 0x000B57F0
        c.edi = Pop(c);  // 000B580E pop edi
        c.ebx = Pop(c);  // 000B580F pop ebx
    }
    W32(c.ecx + 0x10u, 0x0u);  // 000B5810 mov dword ptr [ecx+0x10], 0x00
    return Ret(c);  // 000B5817 ret
}

// CM_Pool30_Reset: a pool of 0x30-byte entries reset: the back pointer (+0x2c) of each entry in use cleared, then every index and entry address put back in order, none in use
void CM_Pool30_Reset(X86Context& c) {
    c.eax = R32(c.ecx + 0x10u);  // 000B5820 mov eax, [ecx+0x10]
    c.edx = 0u;  // 000B5823 xor edx, edx
    // test eax, eax
    if (int32_t(c.eax) > 0) {  // 000B5827 jle 0x000B584B
        // lea esp, [esp]: no change
        do {
            c.eax = R32(c.ecx + 0x4u);  // 000B5830 mov eax, [ecx+0x04]
            c.eax = R32(c.eax + c.edx * 4);  // 000B5833 mov eax, [eax+edx*4]
            c.eax = R32(c.eax + 0x2Cu);  // 000B5836 mov eax, [eax+0x2C]
            // test eax, eax
            if (c.eax != 0) {  // 000B583B jz 0x000B5843
                W32(c.eax, 0x0u);  // 000B583D mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.ecx + 0x10u);  // 000B5843 mov eax, [ecx+0x10]
            c.edx = c.edx + 1u;  // 000B5846 inc edx
            // cmp edx, eax
        } while (int32_t(c.edx) < int32_t(c.eax));  // 000B5849 jl 0x000B5830
    }
    c.edx = R32(c.ecx + 0xCu);  // 000B584B mov edx, [ecx+0x0C]
    c.eax = 0u;  // 000B584E xor eax, eax
    // test edx, edx
    if (int32_t(c.edx) > 0) {  // 000B5852 jle 0x000B5875
        Push(c, c.ebx);  // 000B5854 push ebx
        c.edx = 0u;  // 000B5855 xor edx, edx
        Push(c, c.edi);  // 000B5857 push edi
        do {
            c.edi = R32(c.ecx + 0x8u);  // 000B5858 mov edi, [ecx+0x08]
            W32(c.edi + c.eax * 4, c.eax);  // 000B585B mov [edi+eax*4], eax
            c.edi = R32(c.ecx);  // 000B585E mov edi, [ecx]
            c.ebx = R32(c.ecx + 0x4u);  // 000B5860 mov ebx, [ecx+0x04]
            c.edi = c.edi + c.edx;  // 000B5863 add edi, edx
            W32(c.ebx + c.eax * 4, c.edi);  // 000B5865 mov [ebx+eax*4], edi
            c.edi = R32(c.ecx + 0xCu);  // 000B5868 mov edi, [ecx+0x0C]
            c.eax = c.eax + 1u;  // 000B586B inc eax
            c.edx = c.edx + 0x30u;  // 000B586C add edx, 0x30
            // cmp eax, edi
        } while (int32_t(c.eax) < int32_t(c.edi));  // 000B5871 jl 0x000B5858
        c.edi = Pop(c);  // 000B5873 pop edi
        c.ebx = Pop(c);  // 000B5874 pop ebx
    }
    W32(c.ecx + 0x10u, 0x0u);  // 000B5875 mov dword ptr [ecx+0x10], 0x00
    return Ret(c);  // 000B587C ret
}

// CM_Pool50_Reset: a pool of 0x50-byte entries reset: every index and entry address put back in order, none in use
void CM_Pool50_Reset(X86Context& c) {
    c.edx = R32(c.ecx + 0xCu);  // 000B5880 mov edx, [ecx+0x0C]
    c.eax = 0u;  // 000B5883 xor eax, eax
    // test edx, edx
    if (int32_t(c.edx) > 0) {  // 000B5887 jle 0x000B58AD
        Push(c, c.ebx);  // 000B5889 push ebx
        c.edx = 0u;  // 000B588A xor edx, edx
        Push(c, c.edi);  // 000B588C push edi
        // lea ecx, [ecx]: no change
        do {
            c.edi = R32(c.ecx + 0x8u);  // 000B5890 mov edi, [ecx+0x08]
            W32(c.edi + c.eax * 4, c.eax);  // 000B5893 mov [edi+eax*4], eax
            c.edi = R32(c.ecx);  // 000B5896 mov edi, [ecx]
            c.ebx = R32(c.ecx + 0x4u);  // 000B5898 mov ebx, [ecx+0x04]
            c.edi = c.edi + c.edx;  // 000B589B add edi, edx
            W32(c.ebx + c.eax * 4, c.edi);  // 000B589D mov [ebx+eax*4], edi
            c.edi = R32(c.ecx + 0xCu);  // 000B58A0 mov edi, [ecx+0x0C]
            c.eax = c.eax + 1u;  // 000B58A3 inc eax
            c.edx = c.edx + 0x50u;  // 000B58A4 add edx, 0x50
            // cmp eax, edi
        } while (int32_t(c.eax) < int32_t(c.edi));  // 000B58A9 jl 0x000B5890
        c.edi = Pop(c);  // 000B58AB pop edi
        c.ebx = Pop(c);  // 000B58AC pop ebx
    }
    W32(c.ecx + 0x10u, 0x0u);  // 000B58AD mov dword ptr [ecx+0x10], 0x00
    return Ret(c);  // 000B58B4 ret
}

// CM_Pool60_Reset: a pool of 0x60-byte entries reset: every index and entry address put back in order, none in use
void CM_Pool60_Reset(X86Context& c) {
    c.edx = R32(c.ecx + 0xCu);  // 000B5900 mov edx, [ecx+0x0C]
    c.eax = 0u;  // 000B5903 xor eax, eax
    // test edx, edx
    if (int32_t(c.edx) > 0) {  // 000B5907 jle 0x000B592D
        Push(c, c.ebx);  // 000B5909 push ebx
        c.edx = 0u;  // 000B590A xor edx, edx
        Push(c, c.edi);  // 000B590C push edi
        // lea ecx, [ecx]: no change
        do {
            c.edi = R32(c.ecx + 0x8u);  // 000B5910 mov edi, [ecx+0x08]
            W32(c.edi + c.eax * 4, c.eax);  // 000B5913 mov [edi+eax*4], eax
            c.edi = R32(c.ecx);  // 000B5916 mov edi, [ecx]
            c.ebx = R32(c.ecx + 0x4u);  // 000B5918 mov ebx, [ecx+0x04]
            c.edi = c.edi + c.edx;  // 000B591B add edi, edx
            W32(c.ebx + c.eax * 4, c.edi);  // 000B591D mov [ebx+eax*4], edi
            c.edi = R32(c.ecx + 0xCu);  // 000B5920 mov edi, [ecx+0x0C]
            c.eax = c.eax + 1u;  // 000B5923 inc eax
            c.edx = c.edx + 0x60u;  // 000B5924 add edx, 0x60
            // cmp eax, edi
        } while (int32_t(c.eax) < int32_t(c.edi));  // 000B5929 jl 0x000B5910
        c.edi = Pop(c);  // 000B592B pop edi
        c.ebx = Pop(c);  // 000B592C pop ebx
    }
    W32(c.ecx + 0x10u, 0x0u);  // 000B592D mov dword ptr [ecx+0x10], 0x00
    return Ret(c);  // 000B5934 ret
}

// CM_Pool10_Reset: a pool of 0x10-byte entries reset: every index and entry address put back in order, none in use
void CM_Pool10_Reset(X86Context& c) {
    c.edx = R32(c.ecx + 0xCu);  // 000B5940 mov edx, [ecx+0x0C]
    c.eax = 0u;  // 000B5943 xor eax, eax
    // test edx, edx
    if (int32_t(c.edx) > 0) {  // 000B5947 jle 0x000B596D
        Push(c, c.ebx);  // 000B5949 push ebx
        c.edx = 0u;  // 000B594A xor edx, edx
        Push(c, c.edi);  // 000B594C push edi
        // lea ecx, [ecx]: no change
        do {
            c.edi = R32(c.ecx + 0x8u);  // 000B5950 mov edi, [ecx+0x08]
            W32(c.edi + c.eax * 4, c.eax);  // 000B5953 mov [edi+eax*4], eax
            c.edi = R32(c.ecx);  // 000B5956 mov edi, [ecx]
            c.ebx = R32(c.ecx + 0x4u);  // 000B5958 mov ebx, [ecx+0x04]
            c.edi = c.edi + c.edx;  // 000B595B add edi, edx
            W32(c.ebx + c.eax * 4, c.edi);  // 000B595D mov [ebx+eax*4], edi
            c.edi = R32(c.ecx + 0xCu);  // 000B5960 mov edi, [ecx+0x0C]
            c.eax = c.eax + 1u;  // 000B5963 inc eax
            c.edx = c.edx + 0x10u;  // 000B5964 add edx, 0x10
            // cmp eax, edi
        } while (int32_t(c.eax) < int32_t(c.edi));  // 000B5969 jl 0x000B5950
        c.edi = Pop(c);  // 000B596B pop edi
        c.ebx = Pop(c);  // 000B596C pop ebx
    }
    W32(c.ecx + 0x10u, 0x0u);  // 000B596D mov dword ptr [ecx+0x10], 0x00
    return Ret(c);  // 000B5974 ret
}

// CM_Pool1B0_Reset: a pool of 0x1b0-byte entries reset: every index and entry address put back in order, none in use
void CM_Pool1B0_Reset(X86Context& c) {
    c.edx = R32(c.ecx + 0xCu);  // 000B61B0 mov edx, [ecx+0x0C]
    c.eax = 0u;  // 000B61B3 xor eax, eax
    // test edx, edx
    if (int32_t(c.edx) > 0) {  // 000B61B7 jle 0x000B61E0
        Push(c, c.ebx);  // 000B61B9 push ebx
        c.edx = 0u;  // 000B61BA xor edx, edx
        Push(c, c.edi);  // 000B61BC push edi
        // lea ecx, [ecx]: no change
        do {
            c.edi = R32(c.ecx + 0x8u);  // 000B61C0 mov edi, [ecx+0x08]
            W32(c.edi + c.eax * 4, c.eax);  // 000B61C3 mov [edi+eax*4], eax
            c.edi = R32(c.ecx);  // 000B61C6 mov edi, [ecx]
            c.ebx = R32(c.ecx + 0x4u);  // 000B61C8 mov ebx, [ecx+0x04]
            c.edi = c.edi + c.edx;  // 000B61CB add edi, edx
            W32(c.ebx + c.eax * 4, c.edi);  // 000B61CD mov [ebx+eax*4], edi
            c.edi = R32(c.ecx + 0xCu);  // 000B61D0 mov edi, [ecx+0x0C]
            c.eax = c.eax + 1u;  // 000B61D3 inc eax
            c.edx = c.edx + 0x1B0u;  // 000B61D4 add edx, 0x1B0
            // cmp eax, edi
        } while (int32_t(c.eax) < int32_t(c.edi));  // 000B61DC jl 0x000B61C0
        c.edi = Pop(c);  // 000B61DE pop edi
        c.ebx = Pop(c);  // 000B61DF pop ebx
    }
    W32(c.ecx + 0x10u, 0x0u);  // 000B61E0 mov dword ptr [ecx+0x10], 0x00
    return Ret(c);  // 000B61E7 ret
}

// PhysBody_Reset: a physics body (ecx) reset: its base reset (0x1c140), two vectors set from 0x7cde20, flag bit 0x10 set and its counters cleared
void PhysBody_Reset(X86Context& c) {
    Push(c, c.esi);  // 000BC0E0 push esi
    c.esi = c.ecx;  // 000BC0E1 mov esi, ecx
    Push(c, c.esi);  // 000BC0E3 push esi
    W32(c.esi + 0x144u, 0x0u);  // 000BC0E4 mov dword ptr [esi+0x144], 0x00
    CallAt(c, 0x0001C140, 0x000BC0F3);  // 000BC0EE call 0x0001C140
    c.ecx = R32(0x7CDE20u);  // 000BC0F3 mov ecx, [0x007CDE20]
    c.eax = c.esi + 0xD0u;  // 000BC0F9 lea eax, [esi+0xD0]
    W32(c.eax, c.ecx);  // 000BC0FF mov [eax], ecx
    c.edx = R32(0x7CDE24u);  // 000BC101 mov edx, [0x007CDE24]
    W32(c.eax + 0x4u, c.edx);  // 000BC107 mov [eax+0x04], edx
    c.ecx = R32(0x7CDE28u);  // 000BC10A mov ecx, [0x007CDE28]
    W32(c.eax + 0x8u, c.ecx);  // 000BC110 mov [eax+0x08], ecx
    c.edx = R32(0x7CDE2Cu);  // 000BC113 mov edx, [0x007CDE2C]
    W32(c.eax + 0xCu, c.edx);  // 000BC119 mov [eax+0x0C], edx
    c.ecx = R32(0x7CDE20u);  // 000BC11C mov ecx, [0x007CDE20]
    c.eax = c.esi + 0xE0u;  // 000BC122 lea eax, [esi+0xE0]
    W32(c.eax, c.ecx);  // 000BC128 mov [eax], ecx
    c.edx = R32(0x7CDE24u);  // 000BC12A mov edx, [0x007CDE24]
    W32(c.eax + 0x4u, c.edx);  // 000BC130 mov [eax+0x04], edx
    c.ecx = R32(0x7CDE28u);  // 000BC133 mov ecx, [0x007CDE28]
    W32(c.eax + 0x8u, c.ecx);  // 000BC139 mov [eax+0x08], ecx
    c.edx = R32(0x7CDE2Cu);  // 000BC13C mov edx, [0x007CDE2C]
    W32(c.eax + 0xCu, c.edx);  // 000BC142 mov [eax+0x0C], edx
    c.eax = R32(c.esi + 0x144u);  // 000BC145 mov eax, [esi+0x144]
    c.eax = c.eax | 0x10u;  // 000BC14B or eax, 0x10
    c.esp = c.esp + 0x4u;  // 000BC14E add esp, 0x04
    W32(c.esi + 0x150u, 0x0u);  // 000BC151 mov dword ptr [esi+0x150], 0x00
    W32(c.esi + 0x154u, 0x0u);  // 000BC15B mov dword ptr [esi+0x154], 0x00
    W32(c.esi + 0x144u, c.eax);  // 000BC165 mov [esi+0x144], eax
    c.esi = Pop(c);  // 000BC16B pop esi
    return Ret(c);  // 000BC16C ret
}

// CM_Pool1C0_Init: a pool of N 0x1c0-byte entries carved out of the arena (second argument; none when it does not fit) and reset (ret 8)
void CM_Pool1C0_Init(X86Context& c) {
    Push(c, c.esi);  // 000C0360 push esi
    c.esi = R32(c.esp + 0x8u);  // 000C0361 mov esi, [esp+0x08]
    // test esi, esi
    if (int32_t(c.esi) > 0) {  // 000C0367 jle 0x000C03AF
        c.eax = c.esi;  // 000C0369 mov eax, esi
        Push(c, c.ebx);  // 000C036B push ebx
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0x1C8u));  // 000C036C imul eax, eax, 0x1C8
        Push(c, c.edi);  // 000C0372 push edi
        c.edi = R32(c.esp + 0x14u);  // 000C0373 mov edi, [esp+0x14]
        W32(c.ecx + 0xCu, c.esi);  // 000C0377 mov [ecx+0x0C], esi
        c.edx = R32(c.edi + 0x8u);  // 000C037A mov edx, [edi+0x08]
        c.ebx = R32(c.edi + 0x4u);  // 000C037D mov ebx, [edi+0x04]
        c.edx = c.edx + 0xFu;  // 000C0380 add edx, 0x0F
        c.edx = c.edx & 0xFFFFFFF0u;  // 000C0383 and edx, 0xFFFFFFF0
        c.eax = c.eax + c.edx;  // 000C0386 add eax, edx
        // cmp eax, ebx
        if (c.eax <= c.ebx) {  // 000C038A jnbe 0x000C0391
            W32(c.edi + 0x8u, c.eax);  // 000C038C mov [edi+0x08], eax
        } else {
            c.edx = 0u;  // 000C0391 xor edx, edx
        }
        c.eax = c.esi;  // 000C0393 mov eax, esi
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0x1C0u));  // 000C0395 imul eax, eax, 0x1C0
        c.eax = c.eax + c.edx;  // 000C039B add eax, edx
        W32(c.ecx, c.edx);  // 000C039D mov [ecx], edx
        c.edx = c.eax + c.esi * 4;  // 000C039F lea edx, [eax+esi*4]
        W32(c.ecx + 0x4u, c.eax);  // 000C03A2 mov [ecx+0x04], eax
        W32(c.ecx + 0x8u, c.edx);  // 000C03A5 mov [ecx+0x08], edx
        CallAt(c, 0x000B57A0, 0x000C03AD);  // 000C03A8 call 0x000B57A0
        c.edi = Pop(c);  // 000C03AD pop edi
        c.ebx = Pop(c);  // 000C03AE pop ebx
    }
    c.esi = Pop(c);  // 000C03AF pop esi
    return Ret(c, 0x8);  // 000C03B0 ret 0x08
}

// CM_Pool170_Init: a pool of N 0x170-byte entries carved out of the arena and reset (ret 8)
void CM_Pool170_Init(X86Context& c) {
    Push(c, c.esi);  // 000C03C0 push esi
    c.esi = R32(c.esp + 0x8u);  // 000C03C1 mov esi, [esp+0x08]
    // test esi, esi
    if (int32_t(c.esi) > 0) {  // 000C03C7 jle 0x000C040F
        c.eax = c.esi;  // 000C03C9 mov eax, esi
        Push(c, c.ebx);  // 000C03CB push ebx
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0x178u));  // 000C03CC imul eax, eax, 0x178
        Push(c, c.edi);  // 000C03D2 push edi
        c.edi = R32(c.esp + 0x14u);  // 000C03D3 mov edi, [esp+0x14]
        W32(c.ecx + 0xCu, c.esi);  // 000C03D7 mov [ecx+0x0C], esi
        c.edx = R32(c.edi + 0x8u);  // 000C03DA mov edx, [edi+0x08]
        c.ebx = R32(c.edi + 0x4u);  // 000C03DD mov ebx, [edi+0x04]
        c.edx = c.edx + 0xFu;  // 000C03E0 add edx, 0x0F
        c.edx = c.edx & 0xFFFFFFF0u;  // 000C03E3 and edx, 0xFFFFFFF0
        c.eax = c.eax + c.edx;  // 000C03E6 add eax, edx
        // cmp eax, ebx
        if (c.eax <= c.ebx) {  // 000C03EA jnbe 0x000C03F1
            W32(c.edi + 0x8u, c.eax);  // 000C03EC mov [edi+0x08], eax
        } else {
            c.edx = 0u;  // 000C03F1 xor edx, edx
        }
        c.eax = c.esi;  // 000C03F3 mov eax, esi
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0x170u));  // 000C03F5 imul eax, eax, 0x170
        c.eax = c.eax + c.edx;  // 000C03FB add eax, edx
        W32(c.ecx, c.edx);  // 000C03FD mov [ecx], edx
        c.edx = c.eax + c.esi * 4;  // 000C03FF lea edx, [eax+esi*4]
        W32(c.ecx + 0x4u, c.eax);  // 000C0402 mov [ecx+0x04], eax
        W32(c.ecx + 0x8u, c.edx);  // 000C0405 mov [ecx+0x08], edx
        CallAt(c, 0x000B57E0, 0x000C040D);  // 000C0408 call 0x000B57E0
        c.edi = Pop(c);  // 000C040D pop edi
        c.ebx = Pop(c);  // 000C040E pop ebx
    }
    c.esi = Pop(c);  // 000C040F pop esi
    return Ret(c, 0x8);  // 000C0410 ret 0x08
}

// CM_PoolF0_Init: a pool of N 0xf0-byte entries carved out of the arena and reset (ret 8)
void CM_PoolF0_Init(X86Context& c) {
    Push(c, c.esi);  // 000C0420 push esi
    c.esi = R32(c.esp + 0x8u);  // 000C0421 mov esi, [esp+0x08]
    // test esi, esi
    if (int32_t(c.esi) > 0) {  // 000C0427 jle 0x000C046F
        c.eax = c.esi;  // 000C0429 mov eax, esi
        Push(c, c.ebx);  // 000C042B push ebx
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0xF8u));  // 000C042C imul eax, eax, 0xF8
        Push(c, c.edi);  // 000C0432 push edi
        c.edi = R32(c.esp + 0x14u);  // 000C0433 mov edi, [esp+0x14]
        W32(c.ecx + 0xCu, c.esi);  // 000C0437 mov [ecx+0x0C], esi
        c.edx = R32(c.edi + 0x8u);  // 000C043A mov edx, [edi+0x08]
        c.ebx = R32(c.edi + 0x4u);  // 000C043D mov ebx, [edi+0x04]
        c.edx = c.edx + 0xFu;  // 000C0440 add edx, 0x0F
        c.edx = c.edx & 0xFFFFFFF0u;  // 000C0443 and edx, 0xFFFFFFF0
        c.eax = c.eax + c.edx;  // 000C0446 add eax, edx
        // cmp eax, ebx
        if (c.eax <= c.ebx) {  // 000C044A jnbe 0x000C0451
            W32(c.edi + 0x8u, c.eax);  // 000C044C mov [edi+0x08], eax
        } else {
            c.edx = 0u;  // 000C0451 xor edx, edx
        }
        c.eax = c.esi;  // 000C0453 mov eax, esi
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0xF0u));  // 000C0455 imul eax, eax, 0xF0
        c.eax = c.eax + c.edx;  // 000C045B add eax, edx
        W32(c.ecx, c.edx);  // 000C045D mov [ecx], edx
        c.edx = c.eax + c.esi * 4;  // 000C045F lea edx, [eax+esi*4]
        W32(c.ecx + 0x4u, c.eax);  // 000C0462 mov [ecx+0x04], eax
        W32(c.ecx + 0x8u, c.edx);  // 000C0465 mov [ecx+0x08], edx
        CallAt(c, 0x000B58C0, 0x000C046D);  // 000C0468 call 0x000B58C0
        c.edi = Pop(c);  // 000C046D pop edi
        c.ebx = Pop(c);  // 000C046E pop ebx
    }
    c.esi = Pop(c);  // 000C046F pop esi
    return Ret(c, 0x8);  // 000C0470 ret 0x08
}

// CM_PoolE0_Init: a pool of N 0xe0-byte entries carved out of the arena and reset (ret 8)
void CM_PoolE0_Init(X86Context& c) {
    Push(c, c.esi);  // 000C0480 push esi
    c.esi = R32(c.esp + 0x8u);  // 000C0481 mov esi, [esp+0x08]
    // test esi, esi
    if (int32_t(c.esi) > 0) {  // 000C0487 jle 0x000C04CF
        c.eax = c.esi;  // 000C0489 mov eax, esi
        Push(c, c.ebx);  // 000C048B push ebx
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0xE8u));  // 000C048C imul eax, eax, 0xE8
        Push(c, c.edi);  // 000C0492 push edi
        c.edi = R32(c.esp + 0x14u);  // 000C0493 mov edi, [esp+0x14]
        W32(c.ecx + 0xCu, c.esi);  // 000C0497 mov [ecx+0x0C], esi
        c.edx = R32(c.edi + 0x8u);  // 000C049A mov edx, [edi+0x08]
        c.ebx = R32(c.edi + 0x4u);  // 000C049D mov ebx, [edi+0x04]
        c.edx = c.edx + 0xFu;  // 000C04A0 add edx, 0x0F
        c.edx = c.edx & 0xFFFFFFF0u;  // 000C04A3 and edx, 0xFFFFFFF0
        c.eax = c.eax + c.edx;  // 000C04A6 add eax, edx
        // cmp eax, ebx
        if (c.eax <= c.ebx) {  // 000C04AA jnbe 0x000C04B1
            W32(c.edi + 0x8u, c.eax);  // 000C04AC mov [edi+0x08], eax
        } else {
            c.edx = 0u;  // 000C04B1 xor edx, edx
        }
        c.eax = c.esi;  // 000C04B3 mov eax, esi
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0xE0u));  // 000C04B5 imul eax, eax, 0xE0
        c.eax = c.eax + c.edx;  // 000C04BB add eax, edx
        W32(c.ecx, c.edx);  // 000C04BD mov [ecx], edx
        c.edx = c.eax + c.esi * 4;  // 000C04BF lea edx, [eax+esi*4]
        W32(c.ecx + 0x4u, c.eax);  // 000C04C2 mov [ecx+0x04], eax
        W32(c.ecx + 0x8u, c.edx);  // 000C04C5 mov [ecx+0x08], edx
        CallAt(c, 0x000B5980, 0x000C04CD);  // 000C04C8 call 0x000B5980
        c.edi = Pop(c);  // 000C04CD pop edi
        c.ebx = Pop(c);  // 000C04CE pop ebx
    }
    c.esi = Pop(c);  // 000C04CF pop esi
    return Ret(c, 0x8);  // 000C04D0 ret 0x08
}

// CM_PoolD0_Init: a pool of N 0xd0-byte entries carved out of the arena and reset (ret 8)
void CM_PoolD0_Init(X86Context& c) {
    Push(c, c.esi);  // 000C04E0 push esi
    c.esi = R32(c.esp + 0x8u);  // 000C04E1 mov esi, [esp+0x08]
    // test esi, esi
    if (int32_t(c.esi) > 0) {  // 000C04E7 jle 0x000C052F
        c.eax = c.esi;  // 000C04E9 mov eax, esi
        Push(c, c.ebx);  // 000C04EB push ebx
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0xD8u));  // 000C04EC imul eax, eax, 0xD8
        Push(c, c.edi);  // 000C04F2 push edi
        c.edi = R32(c.esp + 0x14u);  // 000C04F3 mov edi, [esp+0x14]
        W32(c.ecx + 0xCu, c.esi);  // 000C04F7 mov [ecx+0x0C], esi
        c.edx = R32(c.edi + 0x8u);  // 000C04FA mov edx, [edi+0x08]
        c.ebx = R32(c.edi + 0x4u);  // 000C04FD mov ebx, [edi+0x04]
        c.edx = c.edx + 0xFu;  // 000C0500 add edx, 0x0F
        c.edx = c.edx & 0xFFFFFFF0u;  // 000C0503 and edx, 0xFFFFFFF0
        c.eax = c.eax + c.edx;  // 000C0506 add eax, edx
        // cmp eax, ebx
        if (c.eax <= c.ebx) {  // 000C050A jnbe 0x000C0511
            W32(c.edi + 0x8u, c.eax);  // 000C050C mov [edi+0x08], eax
        } else {
            c.edx = 0u;  // 000C0511 xor edx, edx
        }
        c.eax = c.esi;  // 000C0513 mov eax, esi
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0xD0u));  // 000C0515 imul eax, eax, 0xD0
        c.eax = c.eax + c.edx;  // 000C051B add eax, edx
        W32(c.ecx, c.edx);  // 000C051D mov [ecx], edx
        c.edx = c.eax + c.esi * 4;  // 000C051F lea edx, [eax+esi*4]
        W32(c.ecx + 0x4u, c.eax);  // 000C0522 mov [ecx+0x04], eax
        W32(c.ecx + 0x8u, c.edx);  // 000C0525 mov [ecx+0x08], edx
        CallAt(c, 0x000B59C0, 0x000C052D);  // 000C0528 call 0x000B59C0
        c.edi = Pop(c);  // 000C052D pop edi
        c.ebx = Pop(c);  // 000C052E pop ebx
    }
    c.esi = Pop(c);  // 000C052F pop esi
    return Ret(c, 0x8);  // 000C0530 ret 0x08
}

// CM_Pool1B0_Init: a pool of N 0x1b0-byte entries carved out of the arena and reset (ret 8)
void CM_Pool1B0_Init(X86Context& c) {
    Push(c, c.esi);  // 000C29E0 push esi
    c.esi = R32(c.esp + 0x8u);  // 000C29E1 mov esi, [esp+0x08]
    // test esi, esi
    if (int32_t(c.esi) > 0) {  // 000C29E7 jle 0x000C2A2F
        c.eax = c.esi;  // 000C29E9 mov eax, esi
        Push(c, c.ebx);  // 000C29EB push ebx
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0x1B8u));  // 000C29EC imul eax, eax, 0x1B8
        Push(c, c.edi);  // 000C29F2 push edi
        c.edi = R32(c.esp + 0x14u);  // 000C29F3 mov edi, [esp+0x14]
        W32(c.ecx + 0xCu, c.esi);  // 000C29F7 mov [ecx+0x0C], esi
        c.edx = R32(c.edi + 0x8u);  // 000C29FA mov edx, [edi+0x08]
        c.ebx = R32(c.edi + 0x4u);  // 000C29FD mov ebx, [edi+0x04]
        c.edx = c.edx + 0xFu;  // 000C2A00 add edx, 0x0F
        c.edx = c.edx & 0xFFFFFFF0u;  // 000C2A03 and edx, 0xFFFFFFF0
        c.eax = c.eax + c.edx;  // 000C2A06 add eax, edx
        // cmp eax, ebx
        if (c.eax <= c.ebx) {  // 000C2A0A jnbe 0x000C2A11
            W32(c.edi + 0x8u, c.eax);  // 000C2A0C mov [edi+0x08], eax
        } else {
            c.edx = 0u;  // 000C2A11 xor edx, edx
        }
        c.eax = c.esi;  // 000C2A13 mov eax, esi
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0x1B0u));  // 000C2A15 imul eax, eax, 0x1B0
        c.eax = c.eax + c.edx;  // 000C2A1B add eax, edx
        W32(c.ecx, c.edx);  // 000C2A1D mov [ecx], edx
        c.edx = c.eax + c.esi * 4;  // 000C2A1F lea edx, [eax+esi*4]
        W32(c.ecx + 0x4u, c.eax);  // 000C2A22 mov [ecx+0x04], eax
        W32(c.ecx + 0x8u, c.edx);  // 000C2A25 mov [ecx+0x08], edx
        CallAt(c, 0x000B61B0, 0x000C2A2D);  // 000C2A28 call 0x000B61B0
        c.edi = Pop(c);  // 000C2A2D pop edi
        c.ebx = Pop(c);  // 000C2A2E pop ebx
    }
    c.esi = Pop(c);  // 000C2A2F pop esi
    return Ret(c, 0x8);  // 000C2A30 ret 0x08
}

// SndSource_AddRef: the sound source of the handle (pool 0x90a8b4, 0xf8 bytes each) has its count (+0xf4) raised while it is not negative
void SndSource_AddRef(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C5270 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C5274 push eax
    Push(c, 0x90A8B4u);  // 000C5275 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C527F);  // 000C527A call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C527F add esp, 0x08
    // cmp eax, 0xFFFFFFFF
    if (c.eax != 0xFFFFFFFFu) {  // 000C5285 jz 0x000C52AB
        c.edx = R32(0x90A8E0u);  // 000C5287 mov edx, [0x0090A8E0]
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0xF8u));  // 000C528D imul eax, eax, 0xF8
        c.eax = c.eax + c.edx;  // 000C5293 add eax, edx
        // test eax, eax
        if (c.eax == 0) {  // 000C5297 jz 0x000C52AB
            return Ret(c);  // 000C52AB ret
        }
        c.ecx = R32(c.eax + 0xF4u);  // 000C5299 mov ecx, [eax+0xF4]
        // cmp ecx, 0x01
        if (int32_t(c.ecx) >= int32_t(0x1u)) {  // 000C52A2 jnl 0x000C52AB
            return Ret(c);  // 000C52AB ret
        }
        c.ecx = c.ecx + 1u;  // 000C52A4 inc ecx
        W32(c.eax + 0xF4u, c.ecx);  // 000C52A5 mov [eax+0xF4], ecx
    }
    return Ret(c);  // 000C52AB ret
}

// SndStream_ReadPacket: the next packet of a sound stream read: its file range worked out and the read queued
void SndStream_ReadPacket(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    flags_a = c.esp; c.esp = c.esp - 0x18u;  // 000C7220 sub esp, 0x18
    c.eax = 0u;  // 000C7223 xor eax, eax
    W32(c.esp + 0x4u, c.eax);  // 000C7225 mov [esp+0x04], eax
    Push(c, c.ebx);  // 000C7229 push ebx
    W32(c.esp + 0xCu, c.eax);  // 000C722A mov [esp+0x0C], eax
    W32(c.esp + 0x10u, c.eax);  // 000C722E mov [esp+0x10], eax
    Push(c, c.ebp);  // 000C7232 push ebp
    W32(c.esp + 0x18u, c.eax);  // 000C7233 mov [esp+0x18], eax
    Push(c, c.esi);  // 000C7237 push esi
    c.esi = c.ecx;  // 000C7238 mov esi, ecx
    c.ebx = R32(c.esi + 0x34u);  // 000C723A mov ebx, [esi+0x34]
    W32(c.esp + 0x20u, c.eax);  // 000C723D mov [esp+0x20], eax
    c.eax = R32(c.esi + 0x60u);  // 000C7241 mov eax, [esi+0x60]
    Push(c, c.edi);  // 000C7244 push edi
    c.edi = R32(c.esp + 0x2Cu);  // 000C7245 mov edi, [esp+0x2C]
    c.ecx = c.eax;  // 000C7249 mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(c.edi));  // 000C724B imul ecx, edi
    c.ecx = c.ecx + c.ebx;  // 000C724E add ecx, ebx
    W32(c.esp + 0x10u, c.ecx);  // 000C7250 mov [esp+0x10], ecx
    c.ecx = c.eax;  // 000C7254 mov ecx, eax
    c.eax = R32(c.esi + 0x58u);  // 000C7256 mov eax, [esi+0x58]
    flags_a = c.eax; flags_b = c.ecx;  // 000C7259 cmp eax, ecx
    W32(c.esp + 0x14u, c.ecx);  // 000C725B mov [esp+0x14], ecx
    if (flags_a < flags_b) {  // 000C725F jnb 0x000C7277
        c.edx = c.edi + c.edi * 2;  // 000C7261 lea edx, [edi+edi*2]
        W32(c.esi + c.edx * 4 + 0x40u, c.eax);  // 000C7264 mov [esi+edx*4+0x40], eax
        c.eax = c.eax + 0xFFFu;  // 000C7268 add eax, 0xFFF
        c.eax = c.eax >> 0xCu;  // 000C726D shr eax, 0x0C
        c.eax = c.eax << 0xCu;  // 000C7270 shl eax, 0x0C
        W32(c.esp + 0x14u, c.eax);  // 000C7273 mov [esp+0x14], eax
    }
    c.eax = c.edi + c.edi * 2;  // 000C7277 lea eax, [edi+edi*2]
    c.ebx = c.esi + c.eax * 4;  // 000C727A lea ebx, [esi+eax*4]
    c.ecx = c.edi + c.edi * 2 + 0xFu;  // 000C727D lea ecx, [edi+edi*2+0x0F]
    c.eax = c.esi + c.ecx * 4;  // 000C7281 lea eax, [esi+ecx*4]
    c.ecx = c.esp + 0x10u;  // 000C7284 lea ecx, [esp+0x10]
    W32(c.eax, 0x0u);  // 000C7288 mov dword ptr [eax], 0x00
    Push(c, c.ecx);  // 000C728E push ecx
    W32(c.esp + 0x30u, c.eax);  // 000C728F mov [esp+0x30], eax
    c.eax = R32(c.esi + 0x2Cu);  // 000C7293 mov eax, [esi+0x2C]
    c.ebp = c.ebx + 0x38u;  // 000C7296 lea ebp, [ebx+0x38]
    Push(c, 0x0u);  // 000C7299 push 0x00
    W32(c.esp + 0x24u, c.ebp);  // 000C729B mov [esp+0x24], ebp
    c.edx = R32(c.eax);  // 000C729F mov edx, [eax]
    Push(c, c.eax);  // 000C72A1 push eax
    CallAt(c, R32(c.edx + 0x10u), 0x000C72A5);  // 000C72A2 call [edx+0x10]
    c.edx = R32(c.ebx + 0x40u);  // 000C72A5 mov edx, [ebx+0x40]
    W32(c.esi + 0x58u, R32(c.esi + 0x58u) - c.edx);  // 000C72A8 sub [esi+0x58], edx
    if (int32_t(R32(c.esi + 0x58u)) == 0) {  // 000C72AB jnz 0x000C72BC
        W32(c.esi + 0x5Cu, c.edi);  // 000C72AD mov [esi+0x5C], edi
        c.edi = Pop(c);  // 000C72B0 pop edi
        c.esi = Pop(c);  // 000C72B1 pop esi
        c.ebp = Pop(c);  // 000C72B2 pop ebp
        c.eax = 0u;  // 000C72B3 xor eax, eax
        c.ebx = Pop(c);  // 000C72B5 pop ebx
        c.esp = c.esp + 0x18u;  // 000C72B6 add esp, 0x18
        return Ret(c, 0x4);  // 000C72B9 ret 0x04
    }
    // test eax, eax
    if (int32_t(c.eax) < 0) {  // 000C72BE jnl 0x000C72DE
        // cmp eax, 0x8000000A
        if (c.eax == 0x8000000Au) {  // 000C72C5 jz 0x000C72DE
            c.edi = Pop(c);  // 000C72DE pop edi
            c.esi = Pop(c);  // 000C72DF pop esi
            c.ebp = Pop(c);  // 000C72E0 pop ebp
            c.eax = 0u;  // 000C72E1 xor eax, eax
            c.ebx = Pop(c);  // 000C72E3 pop ebx
            c.esp = c.esp + 0x18u;  // 000C72E4 add esp, 0x18
            return Ret(c, 0x4);  // 000C72E7 ret 0x04
        }
        c.eax = R32(c.esp + 0x2Cu);  // 000C72C7 mov eax, [esp+0x2C]
        W32(c.eax, 0x1u);  // 000C72CB mov dword ptr [eax], 0x01
        W32(c.ebp, 0x0u);  // 000C72D1 mov dword ptr [ebp], 0x00
        c.ecx = R32(c.esi + 0x60u);  // 000C72D8 mov ecx, [esi+0x60]
        W32(c.ebx + 0x40u, c.ecx);  // 000C72DB mov [ebx+0x40], ecx
    }
    c.edi = Pop(c);  // 000C72DE pop edi
    c.esi = Pop(c);  // 000C72DF pop esi
    c.ebp = Pop(c);  // 000C72E0 pop ebp
    c.eax = 0u;  // 000C72E1 xor eax, eax
    c.ebx = Pop(c);  // 000C72E3 pop ebx
    c.esp = c.esp + 0x18u;  // 000C72E4 add esp, 0x18
    return Ret(c, 0x4);  // 000C72E7 ret 0x04
}

// File_UnlockMutex: the file system's mutex released when the file system is threaded
void File_UnlockMutex(X86Context& c) {
    // cmp dword ptr [0x008BFD80], 0x01
    if (R32(0x8BFD80u) == 0x1u) {  // 000C9237 jnz 0x000C9244
        c.eax = R32(0x920784u);  // 000C9239 mov eax, [0x00920784]
        Push(c, c.eax);  // 000C923E push eax
        CallAt(c, 0x001E85F5, 0x000C9244);  // 000C923F call 0x001E85F5
    }
    return Ret(c);  // 000C9244 ret
}

// File_SetConfig: the file system's settings copied from the argument (when given) and passed on to every open device
void File_SetConfig(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C9880 mov eax, [esp+0x04]
    // test eax, eax
    if (c.eax != 0) {  // 000C9886 jz 0x000C98B3
        c.ecx = R32(c.eax);  // 000C9888 mov ecx, [eax]
        W32(0x8BFD70u, c.ecx);  // 000C988A mov [0x008BFD70], ecx
        c.edx = R32(c.eax + 0x4u);  // 000C9890 mov edx, [eax+0x04]
        W32(0x8BFD74u, c.edx);  // 000C9893 mov [0x008BFD74], edx
        c.ecx = R32(c.eax + 0x8u);  // 000C9899 mov ecx, [eax+0x08]
        W32(0x8BFD78u, c.ecx);  // 000C989C mov [0x008BFD78], ecx
        c.edx = R32(c.eax + 0xCu);  // 000C98A2 mov edx, [eax+0x0C]
        W32(0x8BFD7Cu, c.edx);  // 000C98A5 mov [0x008BFD7C], edx
        c.eax = R32(c.eax + 0x10u);  // 000C98AB mov eax, [eax+0x10]
        W32(0x8BFD80u, c.eax);  // 000C98AE mov [0x008BFD80], eax
    }
    c.eax = R32(0x8BFE7Cu);  // 000C98B3 mov eax, [0x008BFE7C]
    Push(c, c.esi);  // 000C98B8 push esi
    c.esi = 0u;  // 000C98B9 xor esi, esi
    // test eax, eax
    if (int32_t(c.eax) > 0) {  // 000C98BD jle 0x000C9906
        c.eax = R32(0x8BFE80u);  // 000C98BF mov eax, [0x008BFE80]
        do {
            c.ecx = R32(0x8BFD7Cu);  // 000C98C4 mov ecx, [0x008BFD7C]
            // cmp ecx, 0xFFFFFFFF
            if (c.ecx != 0xFFFFFFFFu) {  // 000C98CD jz 0x000C98DC
                c.edx = R32(c.eax + c.esi * 4);  // 000C98CF mov edx, [eax+esi*4]
                c.eax = R32(c.edx + 0x4u);  // 000C98D2 mov eax, [edx+0x04]
                W32(c.eax, c.ecx);  // 000C98D5 mov [eax], ecx
                c.eax = R32(0x8BFE80u);  // 000C98D7 mov eax, [0x008BFE80]
            }
            c.ecx = R32(c.eax + c.esi * 4);  // 000C98DC mov ecx, [eax+esi*4]
            c.edx = R32(c.ecx + 0x4u);  // 000C98DF mov edx, [ecx+0x04]
            c.ecx = R32(c.edx + 0x4u);  // 000C98E2 mov ecx, [edx+0x04]
            // test ecx, ecx
            if (c.ecx != 0) {  // 000C98E7 jz 0x000C98FB
                c.eax = R32(c.eax + c.esi * 4);  // 000C98E9 mov eax, [eax+esi*4]
                c.ecx = R32(c.eax + 0x4u);  // 000C98EC mov ecx, [eax+0x04]
                Push(c, c.eax);  // 000C98EF push eax
                CallAt(c, R32(c.ecx + 0x4u), 0x000C98F3);  // 000C98F0 call [ecx+0x04]
                c.eax = R32(0x8BFE80u);  // 000C98F3 mov eax, [0x008BFE80]
                c.esp = c.esp + 0x4u;  // 000C98F8 add esp, 0x04
            }
            c.ecx = R32(0x8BFE7Cu);  // 000C98FB mov ecx, [0x008BFE7C]
            c.esi = c.esi + 1u;  // 000C9901 inc esi
            // cmp esi, ecx
        } while (int32_t(c.esi) < int32_t(c.ecx));  // 000C9904 jl 0x000C98C4
    }
    c.esi = 0u;  // 000C9906 xor esi, esi
    CallAt(c, 0x000C9530, 0x000C990D);  // 000C9908 call 0x000C9530
    c.esi = Pop(c);  // 000C990D pop esi
    return Ret(c);  // 000C990E ret
}

// File_OpenRead: a file opened to read (0xc9aa0 with mode 1, no flags)
void File_OpenRead(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 000C9D40 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 000C9D44 mov ecx, [esp+0x04]
    Push(c, 0x0u);  // 000C9D48 push 0x00
    Push(c, 0x1u);  // 000C9D4A push 0x01
    Push(c, c.eax);  // 000C9D4C push eax
    Push(c, c.ecx);  // 000C9D4D push ecx
    CallAt(c, 0x000C9AA0, 0x000C9D53);  // 000C9D4E call 0x000C9AA0
    c.esp = c.esp + 0x10u;  // 000C9D53 add esp, 0x10
    return Ret(c);  // 000C9D56 ret
}

// File_OpenReadEx: a file opened to read with flags (0xc9aa0 with mode 1)
void File_OpenReadEx(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 000C9D60 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 000C9D64 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 000C9D68 mov edx, [esp+0x04]
    Push(c, c.eax);  // 000C9D6C push eax
    Push(c, 0x1u);  // 000C9D6D push 0x01
    Push(c, c.ecx);  // 000C9D6F push ecx
    Push(c, c.edx);  // 000C9D70 push edx
    CallAt(c, 0x000C9AA0, 0x000C9D76);  // 000C9D71 call 0x000C9AA0
    c.esp = c.esp + 0x10u;  // 000C9D76 add esp, 0x10
    return Ret(c);  // 000C9D79 ret
}

// File_GetRequestProgress: a request's size and the bytes read so far written to the argument (returned); the argument as it was for a bad handle
void File_GetRequestProgress(X86Context& c) {
    uint32_t flags_a = 0;
    c.eax = R32(c.esp + 0x4u);  // 000C9EA0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C9EA4 push eax
    Push(c, 0x920798u);  // 000C9EA5 push 0x920798
    CallAt(c, 0x000CB440, 0x000C9EAF);  // 000C9EAA call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C9EAF add esp, 0x08
    // cmp eax, 0xFFFFFFFF
    if (c.eax != 0xFFFFFFFFu) {  // 000C9EB5 jz 0x000C9EE7
        c.ecx = R32(0x920810u);  // 000C9EB7 mov ecx, [0x00920810]
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0x44u));  // 000C9EBD imul eax, eax, 0x44
        c.eax = c.eax + c.ecx; flags_a = c.eax;  // 000C9EC0 add eax, ecx
        Push(c, c.esi);  // 000C9EC2 push esi
        c.esi = c.eax;  // 000C9EC3 mov esi, eax
        if (flags_a != 0) {  // 000C9EC5 jz 0x000C9EE1
            c.ecx = R32(c.esi + 0x34u);  // 000C9EC7 mov ecx, [esi+0x34]
            Push(c, c.edi);  // 000C9ECA push edi
            c.edi = R32(c.esp + 0x10u);  // 000C9ECB mov edi, [esp+0x10]
            W32(c.edi, c.ecx);  // 000C9ECF mov [edi], ecx
            CallAt(c, 0x000CB200, 0x000C9ED6);  // 000C9ED1 call 0x000CB200
            flags_a = c.eax; c.eax = c.eax - R32(c.esi + 0x18u);  // 000C9ED6 sub eax, [esi+0x18]
            W32(c.edi + 0x4u, c.eax);  // 000C9ED9 mov [edi+0x04], eax
            c.eax = c.edi;  // 000C9EDC mov eax, edi
            c.edi = Pop(c);  // 000C9EDE pop edi
            c.esi = Pop(c);  // 000C9EDF pop esi
            return Ret(c);  // 000C9EE0 ret
        }
        c.eax = R32(c.esp + 0xCu);  // 000C9EE1 mov eax, [esp+0x0C]
        c.esi = Pop(c);  // 000C9EE5 pop esi
        return Ret(c);  // 000C9EE6 ret
    }
    c.eax = R32(c.esp + 0x8u);  // 000C9EE7 mov eax, [esp+0x08]
    return Ret(c);  // 000C9EEB ret
}

// File_AbortRequestsForFile: every queued request of the file aborted (0xca0e0)
void File_AbortRequestsForFile(X86Context& c) {
    Push(c, c.esi);  // 000CAC20 push esi
    Push(c, 0x920798u);  // 000CAC21 push 0x920798
    CallAt(c, 0x000CB5E0, 0x000CAC2B);  // 000CAC26 call 0x000CB5E0
    c.esi = c.eax;  // 000CAC2B mov esi, eax
    c.esp = c.esp + 0x4u;  // 000CAC2D add esp, 0x04
    // cmp esi, 0xFFFFFFFF
    if (c.esi != 0xFFFFFFFFu) {  // 000CAC33 jz 0x000CAC8E
        Push(c, c.ebx);  // 000CAC35 push ebx
        Push(c, c.ebp);  // 000CAC36 push ebp
        c.ebp = R32(c.esp + 0x10u);  // 000CAC37 mov ebp, [esp+0x10]
        Push(c, c.edi);  // 000CAC3B push edi
        // lea esp, [esp]: no change
        do {
            Push(c, c.esi);  // 000CAC40 push esi
            Push(c, 0x920798u);  // 000CAC41 push 0x920798
            c.ebx = c.esi;  // 000CAC46 mov ebx, esi
            CallAt(c, 0x000CB440, 0x000CAC4D);  // 000CAC48 call 0x000CB440
            c.esp = c.esp + 0x8u;  // 000CAC4D add esp, 0x08
            // cmp eax, 0xFFFFFFFF
            if (c.eax != 0xFFFFFFFFu) {  // 000CAC53 jz 0x000CAC64
                c.ecx = R32(0x920810u);  // 000CAC55 mov ecx, [0x00920810]
                c.eax = uint32_t(int32_t(c.eax) * int32_t(0x44u));  // 000CAC5B imul eax, eax, 0x44
                c.eax = c.eax + c.ecx;  // 000CAC5E add eax, ecx
                c.edi = c.eax;  // 000CAC60 mov edi, eax
            } else {
                c.edi = 0u;  // 000CAC64 xor edi, edi
            }
            Push(c, c.esi);  // 000CAC66 push esi
            Push(c, 0x920798u);  // 000CAC67 push 0x920798
            CallAt(c, 0x000CB600, 0x000CAC71);  // 000CAC6C call 0x000CB600
            c.esi = c.eax;  // 000CAC71 mov esi, eax
            c.eax = R32(c.edi + 0xCu);  // 000CAC73 mov eax, [edi+0x0C]
            c.esp = c.esp + 0x8u;  // 000CAC76 add esp, 0x08
            // cmp eax, ebp
            if (c.eax == c.ebp) {  // 000CAC7B jnz 0x000CAC86
                Push(c, c.ebx);  // 000CAC7D push ebx
                CallAt(c, 0x000CA0E0, 0x000CAC83);  // 000CAC7E call 0x000CA0E0
                c.esp = c.esp + 0x4u;  // 000CAC83 add esp, 0x04
            }
            // cmp esi, 0xFFFFFFFF
        } while (c.esi != 0xFFFFFFFFu);  // 000CAC89 jnz 0x000CAC40
        c.edi = Pop(c);  // 000CAC8B pop edi
        c.ebp = Pop(c);  // 000CAC8C pop ebp
        c.ebx = Pop(c);  // 000CAC8D pop ebx
    }
    c.esi = Pop(c);  // 000CAC8E pop esi
    return Ret(c);  // 000CAC8F ret
}

// File_InitSystem: the file system's pools made (requests, files, devices) and its device opened
void File_InitSystem(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    Push(c, c.esi);  // 000CAD40 push esi
    c.esi = R32(c.esp + 0x8u);  // 000CAD41 mov esi, [esp+0x08]
    // test esi, esi
    if (c.esi != 0) {  // 000CAD47 jz 0x000CAE09
        CallAt(c, 0x000C9530, 0x000CAD52);  // 000CAD4D call 0x000C9530
        c.eax = R32(0x8BFD78u);  // 000CAD52 mov eax, [0x008BFD78]
        c.ecx = R32(0x920810u);  // 000CAD57 mov ecx, [0x00920810]
        Push(c, 0x44u);  // 000CAD5D push 0x44
        Push(c, c.eax);  // 000CAD5F push eax
        c.ecx = c.ecx + 0x38u;  // 000CAD60 add ecx, 0x38
        Push(c, c.ecx);  // 000CAD63 push ecx
        Push(c, 0x920798u);  // 000CAD64 push 0x920798
        CallAt(c, 0x000CB390, 0x000CAD6E);  // 000CAD69 call 0x000CB390
        c.edx = R32(0x8BFD74u);  // 000CAD6E mov edx, [0x008BFD74]
        c.eax = R32(0x92081Cu);  // 000CAD74 mov eax, [0x0092081C]
        Push(c, 0x10u);  // 000CAD79 push 0x10
        Push(c, c.edx);  // 000CAD7B push edx
        Push(c, c.eax);  // 000CAD7C push eax
        Push(c, 0x9207C0u);  // 000CAD7D push 0x9207C0
        CallAt(c, 0x000CB390, 0x000CAD87);  // 000CAD82 call 0x000CB390
        c.ecx = R32(0x8BFD70u);  // 000CAD87 mov ecx, [0x008BFD70]
        c.edx = R32(0x920820u);  // 000CAD8D mov edx, [0x00920820]
        Push(c, 0x24u);  // 000CAD93 push 0x24
        Push(c, c.ecx);  // 000CAD95 push ecx
        c.edx = c.edx + 0x14u;  // 000CAD96 add edx, 0x14
        Push(c, c.edx);  // 000CAD99 push edx
        Push(c, 0x9207E8u);  // 000CAD9A push 0x9207E8
        CallAt(c, 0x000CB390, 0x000CADA4);  // 000CAD9F call 0x000CB390
        Push(c, 0x9207C0u);  // 000CADA4 push 0x9207C0
        CallAt(c, 0x000CB510, 0x000CADAE);  // 000CADA9 call 0x000CB510
        c.esi = c.eax;  // 000CADAE mov esi, eax
        Push(c, 0x2u);  // 000CADB0 push 0x02
        Push(c, c.esi);  // 000CADB2 push esi
        CallAt(c, 0x000C9980, 0x000CADB8);  // 000CADB3 call 0x000C9980
        c.eax = R32(0x8BFD80u);  // 000CADB8 mov eax, [0x008BFD80]
        c.esp = c.esp + 0x3Cu;  // 000CADBD add esp, 0x3C
        flags_a = c.eax; flags_b = 0x1u;  // 000CADC0 cmp eax, 0x01
        W32(0x8BFD6Cu, c.esi);  // 000CADC3 mov [0x008BFD6C], esi
        if (flags_a != flags_b) {  // 000CADC9 jnz 0x000CAE09
            c.esi = Pop(c);  // 000CAE09 pop esi
            return Ret(c);  // 000CAE0A ret
        }
        Push(c, 0x0u);  // 000CADCB push 0x00
        Push(c, 0x0u);  // 000CADCD push 0x00
        Push(c, 0x0u);  // 000CADCF push 0x00
        CallAt(c, 0x001E859D, 0x000CADD6);  // 000CADD1 call 0x001E859D
        Push(c, 0x0u);  // 000CADD6 push 0x00
        Push(c, 0x0u);  // 000CADD8 push 0x00
        Push(c, 0x0u);  // 000CADDA push 0x00
        Push(c, 0x0u);  // 000CADDC push 0x00
        W32(0x920784u, c.eax);  // 000CADDE mov [0x00920784], eax
        CallAt(c, 0x001E851C, 0x000CADE8);  // 000CADE3 call 0x001E851C
        Push(c, 0x0u);  // 000CADE8 push 0x00
        Push(c, 0x0u);  // 000CADEA push 0x00
        Push(c, 0x0u);  // 000CADEC push 0x00
        Push(c, 0xCA620u);  // 000CADEE push 0xCA620
        Push(c, 0x2000u);  // 000CADF3 push 0x2000
        Push(c, 0x0u);  // 000CADF8 push 0x00
        W32(0x920788u, c.eax);  // 000CADFA mov [0x00920788], eax
        CallAt(c, 0x001E7896, 0x000CAE04);  // 000CADFF call 0x001E7896
        W32(0x920780u, c.eax);  // 000CAE04 mov [0x00920780], eax
    }
    c.esi = Pop(c);  // 000CAE09 pop esi
    return Ret(c);  // 000CAE0A ret
}

// File_Exists: true when the file opens (it is closed again)
void File_Exists(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 000CAE10 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 000CAE14 mov ecx, [esp+0x04]
    Push(c, c.esi);  // 000CAE18 push esi
    Push(c, c.eax);  // 000CAE19 push eax
    Push(c, c.ecx);  // 000CAE1A push ecx
    CallAt(c, 0x000C9D40, 0x000CAE20);  // 000CAE1B call 0x000C9D40
    c.esi = c.eax;  // 000CAE20 mov esi, eax
    Push(c, c.esi);  // 000CAE22 push esi
    CallAt(c, 0x000CAC90, 0x000CAE28);  // 000CAE23 call 0x000CAC90
    c.esp = c.esp + 0xCu;  // 000CAE28 add esp, 0x0C
    c.eax = 0u;  // 000CAE2B xor eax, eax
    // cmp esi, 0xFFFFFFFF
    SetLow8(c.eax, (c.esi != 0xFFFFFFFFu) ? 1u : 0u);  // 000CAE30 setnz al
    c.esi = Pop(c);  // 000CAE33 pop esi
    return Ret(c);  // 000CAE34 ret
}

// File_QueueRequestEx: a read request built on the stack (file, offset, size, buffer, callback) and queued (0xc9f70)
void File_QueueRequestEx(X86Context& c) {
    c.esp = c.esp - 0x28u;  // 000CAE70 sub esp, 0x28
    c.edx = R32(c.esp + 0x30u);  // 000CAE73 mov edx, [esp+0x30]
    c.ecx = R32(c.esp + 0x2Cu);  // 000CAE77 mov ecx, [esp+0x2C]
    W32(c.esp + 0x14u, c.edx);  // 000CAE7B mov [esp+0x14], edx
    c.edx = R32(c.esp + 0x38u);  // 000CAE7F mov edx, [esp+0x38]
    W32(c.esp, c.ecx);  // 000CAE83 mov [esp], ecx
    c.ecx = R32(c.esp + 0x34u);  // 000CAE86 mov ecx, [esp+0x34]
    c.eax = 0u;  // 000CAE8A xor eax, eax
    W32(c.esp + 0x1Cu, c.edx);  // 000CAE8C mov [esp+0x1C], edx
    W32(c.esp + 0x18u, c.ecx);  // 000CAE90 mov [esp+0x18], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 000CAE94 mov ecx, [esp+0x3C]
    c.edx = c.esp;  // 000CAE98 lea edx, [esp]
    Push(c, c.edx);  // 000CAE9B push edx
    W32(c.esp + 0x10u, c.eax);  // 000CAE9C mov [esp+0x10], eax
    W32(c.esp + 0x8u, c.eax);  // 000CAEA0 mov [esp+0x08], eax
    W32(c.esp + 0x14u, 0x2u);  // 000CAEA4 mov dword ptr [esp+0x14], 0x02
    W32(c.esp + 0x24u, c.eax);  // 000CAEAC mov [esp+0x24], eax
    W32(c.esp + 0xCu, c.ecx);  // 000CAEB0 mov [esp+0x0C], ecx
    W32(c.esp + 0x28u, c.eax);  // 000CAEB4 mov [esp+0x28], eax
    CallAt(c, 0x000C9F70, 0x000CAEBD);  // 000CAEB8 call 0x000C9F70
    c.esp = c.esp + 0x2Cu;  // 000CAEBD add esp, 0x2C
    return Ret(c);  // 000CAEC0 ret
}

// File_QueueRequest: a read request without a callback built on the stack and queued (0xc9f70)
void File_QueueRequest(X86Context& c) {
    c.esp = c.esp - 0x28u;  // 000CAED0 sub esp, 0x28
    c.ecx = R32(c.esp + 0x2Cu);  // 000CAED3 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 000CAED7 mov edx, [esp+0x30]
    c.eax = 0u;  // 000CAEDB xor eax, eax
    W32(c.esp + 0xCu, c.eax);  // 000CAEDD mov [esp+0x0C], eax
    W32(c.esp + 0x4u, c.eax);  // 000CAEE1 mov [esp+0x04], eax
    W32(c.esp + 0x20u, c.eax);  // 000CAEE5 mov [esp+0x20], eax
    W32(c.esp + 0x8u, c.eax);  // 000CAEE9 mov [esp+0x08], eax
    W32(c.esp + 0x24u, c.eax);  // 000CAEED mov [esp+0x24], eax
    W32(c.esp, c.ecx);  // 000CAEF1 mov [esp], ecx
    c.ecx = R32(c.esp + 0x34u);  // 000CAEF4 mov ecx, [esp+0x34]
    W32(c.esp + 0x14u, c.edx);  // 000CAEF8 mov [esp+0x14], edx
    c.edx = R32(c.esp + 0x38u);  // 000CAEFC mov edx, [esp+0x38]
    c.eax = c.esp;  // 000CAF00 lea eax, [esp]
    Push(c, c.eax);  // 000CAF03 push eax
    W32(c.esp + 0x14u, 0x2u);  // 000CAF04 mov dword ptr [esp+0x14], 0x02
    W32(c.esp + 0x1Cu, c.ecx);  // 000CAF0C mov [esp+0x1C], ecx
    W32(c.esp + 0x20u, c.edx);  // 000CAF10 mov [esp+0x20], edx
    CallAt(c, 0x000C9F70, 0x000CAF19);  // 000CAF14 call 0x000C9F70
    c.esp = c.esp + 0x2Cu;  // 000CAF19 add esp, 0x2C
    return Ret(c);  // 000CAF1C ret
}

// File_OpenDevice: an Xbox file opened with the access and sharing of the mode bits, seeked when asked
void File_OpenDevice(X86Context& c) {
    Push(c, c.ebx);  // 000CBA40 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 000CBA41 mov ebx, [esp+0x10]
    Push(c, c.esi);  // 000CBA45 push esi
    c.eax = c.ebx;  // 000CBA46 mov eax, ebx
    c.eax = c.eax << 0x1Cu;  // 000CBA48 shl eax, 0x1C
    c.eax = ~c.eax;  // 000CBA4B not eax
    c.eax = c.eax & 0x20000000u;  // 000CBA4D and eax, 0x20000000
    Push(c, 0x0u);  // 000CBA52 push 0x00
    c.ecx = c.ebx;  // 000CBA54 mov ecx, ebx
    c.ecx = c.ecx >> 0x2u;  // 000CBA56 shr ecx, 0x02
    c.eax = c.eax | 0x40000000u;  // 000CBA59 or eax, 0x40000000
    Push(c, c.eax);  // 000CBA5E push eax
    c.ecx = ~c.ecx;  // 000CBA5F not ecx
    c.ecx = c.ecx & 0x1u;  // 000CBA61 and ecx, 0x01
    c.ecx = c.ecx | 0x2u;  // 000CBA64 or ecx, 0x02
    Push(c, c.ecx);  // 000CBA67 push ecx
    c.eax = c.ebx;  // 000CBA68 mov eax, ebx
    c.eax = c.eax & 0x2u;  // 000CBA6A and eax, 0x02
    Push(c, 0x0u);  // 000CBA6D push 0x00
    c.ecx = c.ebx * 4;  // 000CBA6F lea ecx, [ebx*4]
    c.edx = c.ebx;  // 000CBA76 mov edx, ebx
    c.edx = c.edx & 0x3u;  // 000CBA78 and edx, 0x03
    Push(c, c.edx);  // 000CBA7B push edx
    c.edx = R32(c.esp + 0x24u);  // 000CBA7C mov edx, [esp+0x24]
    c.eax = c.eax | c.ecx;  // 000CBA80 or eax, ecx
    c.eax = c.eax << 0x1Du;  // 000CBA82 shl eax, 0x1D
    Push(c, c.eax);  // 000CBA85 push eax
    Push(c, c.edx);  // 000CBA86 push edx
    CallAt(c, 0x001E7D56, 0x000CBA8C);  // 000CBA87 call 0x001E7D56
    c.esi = c.eax;  // 000CBA8C mov esi, eax
    // cmp esi, 0xFFFFFFFF
    if (c.esi != 0xFFFFFFFFu) {  // 000CBA91 jz 0x000CBAC5
        // test bl, 0x04
        if (int8_t(((c.ebx & 0xFF) & 0x4u)) != 0) {  // 000CBA96 jz 0x000CBABA
            c.eax = R32(c.esp + 0x18u);  // 000CBA98 mov eax, [esp+0x18]
            c.ecx = 0u;  // 000CBA9C xor ecx, ecx
            Push(c, c.ecx);  // 000CBA9E push ecx
            Push(c, c.ecx);  // 000CBA9F push ecx
            Push(c, c.ecx);  // 000CBAA0 push ecx
            Push(c, c.eax);  // 000CBAA1 push eax
            Push(c, c.esi);  // 000CBAA2 push esi
            CallAt(c, 0x001E826B, 0x000CBAA8);  // 000CBAA3 call 0x001E826B
            Push(c, c.esi);  // 000CBAA8 push esi
            CallAt(c, 0x001E80ED, 0x000CBAAE);  // 000CBAA9 call 0x001E80ED
            Push(c, 0x0u);  // 000CBAAE push 0x00
            Push(c, 0x0u);  // 000CBAB0 push 0x00
            Push(c, 0x0u);  // 000CBAB2 push 0x00
            Push(c, c.esi);  // 000CBAB4 push esi
            CallAt(c, 0x001E8171, 0x000CBABA);  // 000CBAB5 call 0x001E8171
        }
        c.eax = R32(c.esp + 0xCu);  // 000CBABA mov eax, [esp+0x0C]
        W32(c.eax, c.esi);  // 000CBABE mov [eax], esi
        c.esi = Pop(c);  // 000CBAC0 pop esi
        c.eax = 0u;  // 000CBAC1 xor eax, eax
        c.ebx = Pop(c);  // 000CBAC3 pop ebx
        return Ret(c);  // 000CBAC4 ret
    }
    CallAt(c, 0x001E7C84, 0x000CBACA);  // 000CBAC5 call 0x001E7C84
    c.esi = Pop(c);  // 000CBACA pop esi
    c.eax = 0x1u;  // 000CBACB mov eax, 0x01
    c.ebx = Pop(c);  // 000CBAD0 pop ebx
    return Ret(c);  // 000CBAD1 ret
}

// File_GetSize: the file's size (low and high words) written to the argument; 0 returned
void File_GetSize(X86Context& c) {
    Push(c, c.esi);  // 000CBB00 push esi
    c.esi = R32(c.esp + 0x8u);  // 000CBB01 mov esi, [esp+0x08]
    c.eax = R32(c.esi);  // 000CBB05 mov eax, [esi]
    Push(c, c.edi);  // 000CBB07 push edi
    Push(c, 0x0u);  // 000CBB08 push 0x00
    Push(c, c.eax);  // 000CBB0A push eax
    CallAt(c, 0x001E84E1, 0x000CBB10);  // 000CBB0B call 0x001E84E1
    c.edi = R32(c.esp + 0x10u);  // 000CBB10 mov edi, [esp+0x10]
    W32(c.edi + 0x4u, c.eax);  // 000CBB14 mov [edi+0x04], eax
    c.esi = R32(c.esi);  // 000CBB17 mov esi, [esi]
    Push(c, c.esi);  // 000CBB19 push esi
    CallAt(c, 0x001E843A, 0x000CBB1F);  // 000CBB1A call 0x001E843A
    W32(c.edi, c.eax);  // 000CBB1F mov [edi], eax
    c.edi = Pop(c);  // 000CBB21 pop edi
    c.eax = 0u;  // 000CBB22 xor eax, eax
    c.esi = Pop(c);  // 000CBB24 pop esi
    return Ret(c);  // 000CBB25 ret
}

// File_SetResult: the handle and the value 4 written to the two out arguments; 0 returned
void File_SetResult(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 000CBB30 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 000CBB34 mov ecx, [esp+0x04]
    c.edx = R32(c.esp + 0xCu);  // 000CBB38 mov edx, [esp+0x0C]
    W32(c.eax, c.ecx);  // 000CBB3C mov [eax], ecx
    W32(c.edx, 0x4u);  // 000CBB3E mov dword ptr [edx], 0x04
    c.eax = 0u;  // 000CBB44 xor eax, eax
    return Ret(c);  // 000CBB46 ret
}

// File_ReadAsync: an overlapped read or write of the file started with the completion routine 0xcbb50; true when it failed
void File_ReadAsync(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    c.eax = R32(c.esp + 0x4u);  // 000CBB70 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x10u);  // 000CBB74 mov ecx, [esp+0x10]
    Push(c, 0xCBB50u);  // 000CBB78 push 0xCBB50
    W32(0x920844u, c.eax);  // 000CBB7D mov [0x00920844], eax
    flags_a = R32(c.esp + 0x10u); flags_b = 0x1u;  // 000CBB82 cmp dword ptr [esp+0x10], 0x01
    W32(0x920838u, c.ecx);  // 000CBB87 mov [0x00920838], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 000CBB8D mov ecx, [esp+0x1C]
    Push(c, 0x920830u);  // 000CBB91 push 0x920830
    W32(0x92083Cu, 0x0u);  // 000CBB96 mov dword ptr [0x0092083C], 0x00
    Push(c, c.ecx);  // 000CBBA0 push ecx
    if (flags_a == flags_b) {  // 000CBBA1 jnz 0x000CBBBE
        c.edx = R32(c.esp + 0x14u);  // 000CBBA3 mov edx, [esp+0x14]
        c.eax = R32(c.edx);  // 000CBBA7 mov eax, [edx]
        c.edx = R32(c.esp + 0x20u);  // 000CBBA9 mov edx, [esp+0x20]
        Push(c, c.edx);  // 000CBBAD push edx
        Push(c, c.eax);  // 000CBBAE push eax
        CallAt(c, 0x001E83E9, 0x000CBBB4);  // 000CBBAF call 0x001E83E9
        c.ecx = 0u;  // 000CBBB4 xor ecx, ecx
        // test eax, eax
        SetLow8(c.ecx, (c.eax == 0) ? 1u : 0u);  // 000CBBB8 setz cl
        c.eax = c.ecx;  // 000CBBBB mov eax, ecx
        return Ret(c);  // 000CBBBD ret
    }
    c.edx = R32(c.esp + 0x20u);  // 000CBBBE mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x14u);  // 000CBBC2 mov eax, [esp+0x14]
    c.eax = R32(c.eax);  // 000CBBC6 mov eax, [eax]
    Push(c, c.edx);  // 000CBBC8 push edx
    Push(c, c.eax);  // 000CBBC9 push eax
    CallAt(c, 0x001E8398, 0x000CBBCF);  // 000CBBCA call 0x001E8398
    c.ecx = 0u;  // 000CBBCF xor ecx, ecx
    // test eax, eax
    SetLow8(c.ecx, (c.eax == 0) ? 1u : 0u);  // 000CBBD3 setz cl
    c.eax = c.ecx;  // 000CBBD6 mov eax, ecx
    return Ret(c);  // 000CBBD8 ret
}

// File_Sleep: an alertable sleep of 0 (0x1e8659); 0 returned
void File_Sleep(X86Context& c) {
    Push(c, 0x1u);  // 000CBC00 push 0x01
    Push(c, 0x0u);  // 000CBC02 push 0x00
    CallAt(c, 0x001E8659, 0x000CBC09);  // 000CBC04 call 0x001E8659
    c.eax = 0u;  // 000CBC09 xor eax, eax
    return Ret(c);  // 000CBC0B ret
}

// Save_CloseFileHandles: the save's two open handles closed and cleared
void Save_CloseFileHandles(X86Context& c) {
    uint32_t flags_a = 0;
    c.eax = R32(0x920EACu);  // 000D12C0 mov eax, [0x00920EAC]
    flags_a = c.eax;  // 000D12C5 test eax, eax
    W32(0x920EB0u, 0x0u);  // 000D12C7 mov dword ptr [0x00920EB0], 0x00
    if (flags_a != 0) {  // 000D12D1 jz 0x000D12E3
        Push(c, c.eax);  // 000D12D3 push eax
        CallAt(c, 0x001E7B0B, 0x000D12D9);  // 000D12D4 call 0x001E7B0B
        W32(0x920EACu, 0x0u);  // 000D12D9 mov dword ptr [0x00920EAC], 0x00
    }
    c.eax = R32(0x920DA0u);  // 000D12E3 mov eax, [0x00920DA0]
    // test eax, eax
    if (c.eax != 0) {  // 000D12EA jz 0x000D12FC
        Push(c, c.eax);  // 000D12EC push eax
        CallAt(c, 0x001E7B0B, 0x000D12F2);  // 000D12ED call 0x001E7B0B
        W32(0x920DA0u, 0x0u);  // 000D12F2 mov dword ptr [0x00920DA0], 0x00
    }
    return Ret(c);  // 000D12FC ret
}

// Save_CloseDevice: the save's handles closed and its device state cleared
void Save_CloseDevice(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    c.eax = R32(0x920EACu);  // 000D1300 mov eax, [0x00920EAC]
    Push(c, c.ebx);  // 000D1305 push ebx
    c.ebx = 0u;  // 000D1306 xor ebx, ebx
    flags_a = c.eax; flags_b = c.ebx;  // 000D1308 cmp eax, ebx
    W32(0x920EB0u, c.ebx);  // 000D130A mov [0x00920EB0], ebx
    if (flags_a != flags_b) {  // 000D1310 jz 0x000D131E
        Push(c, c.eax);  // 000D1312 push eax
        CallAt(c, 0x001E7B0B, 0x000D1318);  // 000D1313 call 0x001E7B0B
        W32(0x920EACu, c.ebx);  // 000D1318 mov [0x00920EAC], ebx
    }
    c.eax = R32(0x920DA0u);  // 000D131E mov eax, [0x00920DA0]
    // cmp eax, ebx
    if (c.eax != c.ebx) {  // 000D1325 jz 0x000D132D
        Push(c, c.eax);  // 000D1327 push eax
        CallAt(c, 0x001E7B0B, 0x000D132D);  // 000D1328 call 0x001E7B0B
    }
    W8(0x920DA8u, uint8_t((c.ebx & 0xFF)));  // 000D132D mov [0x00920DA8], bl
    W32(0x920DA0u, c.ebx);  // 000D1333 mov [0x00920DA0], ebx
    W32(0x920D90u, c.ebx);  // 000D1339 mov [0x00920D90], ebx
    W32(0x920D94u, c.ebx);  // 000D133F mov [0x00920D94], ebx
    W32(0x920D98u, c.ebx);  // 000D1345 mov [0x00920D98], ebx
    W32(0x920D9Cu, c.ebx);  // 000D134B mov [0x00920D9C], ebx
    W8(0x8C02D8u, uint8_t((c.ebx & 0xFF)));  // 000D1351 mov [0x008C02D8], bl
    W8(0x8C02D4u, uint8_t(0x3Fu));  // 000D1357 mov byte ptr [0x008C02D4], 0x3F
    c.ebx = Pop(c);  // 000D135E pop ebx
    return Ret(c);  // 000D135F ret
}

// Save_GetFileTime: the file time of a save (third argument) converted and copied out
void Save_GetFileTime(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 000D1500 mov eax, [esp+0x10]
    c.esp = c.esp - 0x14u;  // 000D1504 sub esp, 0x14
    // test eax, eax
    if (c.eax != 0) {  // 000D1509 jz 0x000D1511
        W32(c.eax, 0x14u);  // 000D150B mov dword ptr [eax], 0x14
    }
    Push(c, c.esi);  // 000D1511 push esi
    c.esi = R32(c.esp + 0x24u);  // 000D1512 mov esi, [esp+0x24]
    // test esi, esi
    if (c.esi != 0) {  // 000D1518 jz 0x000D1562
        Push(c, c.edi);  // 000D151A push edi
        Push(c, 0x0u);  // 000D151B push 0x00
        CallAt(c, 0x001E8AC7, 0x000D1522);  // 000D151D call 0x001E8AC7
        c.ecx = R32(c.esp + 0x20u);  // 000D1522 mov ecx, [esp+0x20]
        c.edi = c.eax;  // 000D1526 mov edi, eax
        c.eax = R32(c.esp + 0x24u);  // 000D1528 mov eax, [esp+0x24]
        Push(c, c.eax);  // 000D152C push eax
        Push(c, c.ecx);  // 000D152D push ecx
        Push(c, c.edi);  // 000D152E push edi
        CallAt(c, 0x001E8ADB, 0x000D1534);  // 000D152F call 0x001E8ADB
        c.edx = c.esp + 0x8u;  // 000D1534 lea edx, [esp+0x08]
        Push(c, c.edx);  // 000D1538 push edx
        Push(c, c.edi);  // 000D1539 push edi
        CallAt(c, 0x001E8B29, 0x000D153F);  // 000D153A call 0x001E8B29
        c.eax = R32(c.esp + 0x8u);  // 000D153F mov eax, [esp+0x08]
        c.ecx = R32(c.esp + 0xCu);  // 000D1543 mov ecx, [esp+0x0C]
        c.edx = R32(c.esp + 0x10u);  // 000D1547 mov edx, [esp+0x10]
        W32(c.esi, c.eax);  // 000D154B mov [esi], eax
        c.eax = R32(c.esp + 0x14u);  // 000D154D mov eax, [esp+0x14]
        W32(c.esi + 0x4u, c.ecx);  // 000D1551 mov [esi+0x04], ecx
        c.ecx = R32(c.esp + 0x18u);  // 000D1554 mov ecx, [esp+0x18]
        W32(c.esi + 0x8u, c.edx);  // 000D1558 mov [esi+0x08], edx
        W32(c.esi + 0xCu, c.eax);  // 000D155B mov [esi+0x0C], eax
        W32(c.esi + 0x10u, c.ecx);  // 000D155E mov [esi+0x10], ecx
        c.edi = Pop(c);  // 000D1561 pop edi
    }
    c.esi = Pop(c);  // 000D1562 pop esi
    c.esp = c.esp + 0x14u;  // 000D1563 add esp, 0x14
    return Ret(c);  // 000D1566 ret
}

// Save_MountDevice: the memory unit mounted; 0, -1, -0x11 or -3 by the result
void Save_MountDevice(X86Context& c) {
    c.esp = c.esp - 0x80u;  // 000D17B0 sub esp, 0x80
    c.ecx = R32(c.esp + 0x84u);  // 000D17B6 mov ecx, [esp+0x84]
    Push(c, 0x3Fu);  // 000D17BD push 0x3F
    c.eax = c.esp + 0x4u;  // 000D17BF lea eax, [esp+0x04]
    Push(c, c.eax);  // 000D17C3 push eax
    Push(c, 0xFFFFFFFFu);  // 000D17C4 push 0xFFFFFFFF
    Push(c, c.ecx);  // 000D17C6 push ecx
    Push(c, 0x0u);  // 000D17C7 push 0x00
    Push(c, 0x0u);  // 000D17C9 push 0x00
    W16(c.esp + 0x18u, uint16_t(0x0u));  // 000D17CB mov word ptr [esp+0x18], 0x00
    CallAt(c, 0x001E96A4, 0x000D17D7);  // 000D17D2 call 0x001E96A4
    SetLow8(c.edx, uint32_t(R8(0x8C02D4u)));  // 000D17D7 mov dl, [0x008C02D4]
    Push(c, 0x103u);  // 000D17DD push 0x103
    Push(c, 0x920DA8u);  // 000D17E2 push 0x920DA8
    Push(c, 0x0u);  // 000D17E7 push 0x00
    Push(c, 0x4u);  // 000D17E9 push 0x04
    c.eax = c.esp + 0x10u;  // 000D17EB lea eax, [esp+0x10]
    Push(c, c.eax);  // 000D17EF push eax
    Push(c, 0x8C02D8u);  // 000D17F0 push 0x8C02D8
    W8(0x8C02D8u, uint8_t((c.edx & 0xFF)));  // 000D17F5 mov [0x008C02D8], dl
    CallAt(c, 0x001E8FBC, 0x000D1800);  // 000D17FB call 0x001E8FBC
    // cmp eax, 0x70
    if (int32_t(c.eax) <= int32_t(0x70u)) {  // 000D1803 jnle 0x000D1831
        if (c.eax != 0x70u) {  // 000D1805 jz 0x000D1825
            // test eax, eax
            if (c.eax != 0) {  // 000D1809 jz 0x000D181C
                // cmp eax, 0x55
                if (c.eax != 0x55u) {  // 000D180E jnz 0x000D1838
                    c.eax = c.eax | 0xFFFFFFFFu;  // 000D1838 or eax, 0xFFFFFFFF
                    c.esp = c.esp + 0x80u;  // 000D183B add esp, 0x80
                    return Ret(c);  // 000D1841 ret
                }
                c.eax = 0xFFFFFFEFu;  // 000D1810 mov eax, 0xFFFFFFEF
                c.esp = c.esp + 0x80u;  // 000D1815 add esp, 0x80
                return Ret(c);  // 000D181B ret
            }
            c.eax = 0u;  // 000D181C xor eax, eax
            c.esp = c.esp + 0x80u;  // 000D181E add esp, 0x80
            return Ret(c);  // 000D1824 ret
        }
        c.eax = 0xFFFFFFFDu;  // 000D1825 mov eax, 0xFFFFFFFD
        c.esp = c.esp + 0x80u;  // 000D182A add esp, 0x80
        return Ret(c);  // 000D1830 ret
    }
    // cmp eax, 0x48F
    if (c.eax != 0x48Fu) {  // 000D1836 jz 0x000D1842
        c.eax = c.eax | 0xFFFFFFFFu;  // 000D1838 or eax, 0xFFFFFFFF
        c.esp = c.esp + 0x80u;  // 000D183B add esp, 0x80
        return Ret(c);  // 000D1841 ret
    }
    c.eax = 0xFFFFFFF6u;  // 000D1842 mov eax, 0xFFFFFFF6
    c.esp = c.esp + 0x80u;  // 000D1847 add esp, 0x80
    return Ret(c);  // 000D184D ret
}

// Save_OpenDevice: the save device opened: its handles made, the device mounted, and the handles closed again on failure
void Save_OpenDevice(X86Context& c) {
    uint32_t flags_a = 0;
    Push(c, c.esi);  // 000D2140 push esi
    c.esi = 0u;  // 000D2141 xor esi, esi
    Push(c, c.esi);  // 000D2143 push esi
    Push(c, c.esi);  // 000D2144 push esi
    Push(c, 0x1u);  // 000D2145 push 0x01
    Push(c, c.esi);  // 000D2147 push esi
    W32(0x920EB0u, 0xD1F90u);  // 000D2148 mov dword ptr [0x00920EB0], 0xD1F90
    W32(0x920DA0u, c.esi);  // 000D2152 mov [0x00920DA0], esi
    W32(0x920D90u, c.esi);  // 000D2158 mov [0x00920D90], esi
    W32(0x920D94u, c.esi);  // 000D215E mov [0x00920D94], esi
    W32(0x920D98u, c.esi);  // 000D2164 mov [0x00920D98], esi
    W32(0x920D9Cu, c.esi);  // 000D216A mov [0x00920D9C], esi
    CallAt(c, 0x001E851C, 0x000D2175);  // 000D2170 call 0x001E851C
    Push(c, 0x920D90u);  // 000D2175 push 0x920D90
    W32(0x920DA0u, c.eax);  // 000D217A mov [0x00920DA0], eax
    SetLow8(c.eax, uint32_t(R8(0x8C02D4u)));  // 000D217F mov al, [0x008C02D4]
    Push(c, c.esi);  // 000D2184 push esi
    Push(c, 0x8C02D8u);  // 000D2185 push 0x8C02D8
    W8(0x8C02D8u, uint8_t((c.eax & 0xFF)));  // 000D218A mov [0x008C02D8], al
    CallAt(c, 0x001E9D67, 0x000D2194);  // 000D218F call 0x001E9D67
    Push(c, c.eax);  // 000D2194 push eax
    CallAt(c, 0x000D0CF0, 0x000D219A);  // 000D2195 call 0x000D0CF0
    c.ecx = R32(0x920EACu);  // 000D219A mov ecx, [0x00920EAC]
    Push(c, c.eax);  // 000D21A0 push eax
    Push(c, c.ecx);  // 000D21A1 push ecx
    CallAt(c, 0x001E7F2A, 0x000D21A7);  // 000D21A2 call 0x001E7F2A
    flags_a = c.eax;  // 000D21A7 test eax, eax
    c.esi = Pop(c);  // 000D21A9 pop esi
    if (flags_a == 0) {  // 000D21AA jnz 0x000D21BB
        CallAt(c, 0x001E7C84, 0x000D21B1);  // 000D21AC call 0x001E7C84
        // cmp eax, 0x26
        if (c.eax != 0x26u) {  // 000D21B4 jnz 0x000D21BB
            c.eax = 0u;  // 000D21BB xor eax, eax
            return Ret(c);  // 000D21BD ret
        }
        CallAt(c, 0x000D12C0, 0x000D21BB);  // 000D21B6 call 0x000D12C0
    }
    c.eax = 0u;  // 000D21BB xor eax, eax
    return Ret(c);  // 000D21BD ret
}

// Audio_GetCurrentBuffer: the entry of the current index (+0x204) of the table at +0x1e0, or 0 when there is none
void Audio_GetCurrentBuffer(X86Context& c) {
    c.eax = R32(c.ecx + 0x204u);  // 000D3710 mov eax, [ecx+0x204]
    // test eax, eax
    if (c.eax == 0) {  // 000D3718 jnz 0x000D371B
        return Ret(c);  // 000D371A ret
    }
    c.eax = R32(c.ecx + c.eax * 4 + 0x1E0u);  // 000D371B mov eax, [ecx+eax*4+0x1E0]
    return Ret(c);  // 000D3722 ret
}

// DSound_CreateObject: a DirectSound object allocated (0x910 bytes, 0xddA60), constructed and counted; E_OUTOFMEMORY when the allocation fails (ret 8)
void DSound_CreateObject(X86Context& c) {
    Push(c, 0x800Cu);  // 000DCE20 push 0x800C
    Push(c, 0x910u);  // 000DCE25 push 0x910
    CallAt(c, 0x000DDA60, 0x000DCE2F);  // 000DCE2A call 0x000DDA60
    // test eax, eax
    if (c.eax != 0) {  // 000DCE31 jz 0x000DCE3C
        c.ecx = c.eax;  // 000DCE33 mov ecx, eax
        CallAt(c, 0x000DC801, 0x000DCE3A);  // 000DCE35 call 0x000DC801
    } else {
        c.eax = 0u;  // 000DCE3C xor eax, eax
    }
    // test eax, eax
    if (c.eax == 0) {  // 000DCE40 jnz 0x000DCE49
        c.eax = 0x8007000Eu;  // 000DCE42 mov eax, 0x8007000E
    } else {
        c.ecx = R32(c.esp + 0x4u);  // 000DCE49 mov ecx, [esp+0x04]
        W32(c.eax + 0x8F4u, c.ecx);  // 000DCE4D mov [eax+0x8F4], ecx
        c.ecx = R32(c.esp + 0x8u);  // 000DCE53 mov ecx, [esp+0x08]
        W32(c.ecx, c.eax);  // 000DCE57 mov [ecx], eax
        W32(c.eax + 0x8F8u, R32(c.eax + 0x8F8u) + 1u);  // 000DCE59 inc [eax+0x8F8]
        c.eax = 0u;  // 000DCE5F xor eax, eax
    }
    return Ret(c, 0x8);  // 000DCE61 ret 0x08
}

// DSound_ResetVoices: the voice table's four entries reset (0xdcff8)
void DSound_ResetVoices(X86Context& c) {
    Push(c, c.ecx);  // 000DD1F0 push ecx
    Push(c, c.esi);  // 000DD1F1 push esi
    Push(c, c.edi);  // 000DD1F2 push edi
    c.edi = c.ecx;  // 000DD1F3 mov edi, ecx
    c.esi = 0u;  // 000DD1F5 xor esi, esi
    do {
        Push(c, 0x1u);  // 000DD1F7 push 0x01
        c.eax = c.esp + 0xCu;  // 000DD1F9 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 000DD1FD push eax
        Push(c, c.esi);  // 000DD1FE push esi
        c.ecx = c.edi;  // 000DD1FF mov ecx, edi
        W8(c.edi + c.esi * 1 + 0x58u, uint8_t(0x0u));  // 000DD201 mov byte ptr [edi+esi*1+0x58], 0x00
        W8(c.edi + c.esi * 1 + 0x5Cu, uint8_t(0xFFu));  // 000DD206 mov byte ptr [edi+esi*1+0x5C], 0xFF
        CallAt(c, 0x000DCFF8, 0x000DD210);  // 000DD20B call 0x000DCFF8
        c.esi = c.esi + 1u;  // 000DD210 inc esi
        // cmp esi, 0x04
    } while (c.esi < 0x4u);  // 000DD214 jb 0x000DD1F7
    c.edi = Pop(c);  // 000DD216 pop edi
    c.esi = Pop(c);  // 000DD217 pop esi
    c.ecx = Pop(c);  // 000DD218 pop ecx
    return Ret(c);  // 000DD219 ret
}

// DSound_Alloc: memory allocated with the tag 0x618e0000 or'ed into the flags (ret 8)
void DSound_Alloc(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 000DDA60 mov eax, [esp+0x08]
    c.eax = c.eax | 0x618E0000u;  // 000DDA64 or eax, 0x618E0000
    Push(c, c.eax);  // 000DDA69 push eax
    Push(c, R32(c.esp + 0x8u));  // 000DDA6A push [esp+0x08]
    CallAt(c, 0x001EA11F, 0x000DDA73);  // 000DDA6E call 0x001EA11F
    return Ret(c, 0x8);  // 000DDA73 ret 0x08
}

// ScrVec_Call22B20: a vector got from the script import at 0x922b20 and copied to the argument (ret 4)
void ScrVec_Call22B20(X86Context& c) {
    c.eax = R32(c.ecx);  // 00119DA0 mov eax, [ecx]
    c.esp = c.esp - 0xCu;  // 00119DA2 sub esp, 0x0C
    Push(c, c.esi);  // 00119DA5 push esi
    Push(c, c.eax);  // 00119DA6 push eax
    c.ecx = c.esp + 0x8u;  // 00119DA7 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00119DAB push ecx
    CallAt(c, R32(0x922B20u), 0x00119DB2);  // 00119DAC call [0x00922B20]
    c.esi = R32(c.eax);  // 00119DB2 mov esi, [eax]
    c.ecx = R32(c.esp + 0x1Cu);  // 00119DB4 mov ecx, [esp+0x1C]
    c.edx = c.ecx;  // 00119DB8 mov edx, ecx
    W32(c.edx, c.esi);  // 00119DBA mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 00119DBC mov esi, [eax+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00119DBF mov [edx+0x04], esi
    c.eax = R32(c.eax + 0x8u);  // 00119DC2 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 00119DC5 add esp, 0x08
    W32(c.edx + 0x8u, c.eax);  // 00119DC8 mov [edx+0x08], eax
    c.eax = c.ecx;  // 00119DCB mov eax, ecx
    c.esi = Pop(c);  // 00119DCD pop esi
    c.esp = c.esp + 0xCu;  // 00119DCE add esp, 0x0C
    return Ret(c, 0x4);  // 00119DD1 ret 0x04
}

// ScrVec_Call22B94: the script import at 0x922b94 called with the two words; the argument returned (ret 4)
void ScrVec_Call22B94(X86Context& c) {
    c.ecx = R32(c.ecx);  // 00119F80 mov ecx, [ecx]
    Push(c, c.esi);  // 00119F82 push esi
    c.esi = R32(c.esp + 0x8u);  // 00119F83 mov esi, [esp+0x08]
    c.eax = R32(c.esi);  // 00119F87 mov eax, [esi]
    Push(c, c.eax);  // 00119F89 push eax
    Push(c, c.ecx);  // 00119F8A push ecx
    CallAt(c, R32(0x922B94u), 0x00119F91);  // 00119F8B call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 00119F91 add esp, 0x08
    c.eax = c.esi;  // 00119F94 mov eax, esi
    c.esi = Pop(c);  // 00119F96 pop esi
    return Ret(c, 0x4);  // 00119F97 ret 0x04
}

// ScrVec_Call22BA0: a vector got from the script import at 0x922ba0 and copied to the argument (ret 4)
void ScrVec_Call22BA0(X86Context& c) {
    c.eax = R32(c.ecx);  // 00119FF0 mov eax, [ecx]
    c.esp = c.esp - 0xCu;  // 00119FF2 sub esp, 0x0C
    Push(c, c.esi);  // 00119FF5 push esi
    Push(c, c.eax);  // 00119FF6 push eax
    c.ecx = c.esp + 0x8u;  // 00119FF7 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00119FFB push ecx
    CallAt(c, R32(0x922BA0u), 0x0011A002);  // 00119FFC call [0x00922BA0]
    c.esi = R32(c.eax);  // 0011A002 mov esi, [eax]
    c.ecx = R32(c.esp + 0x1Cu);  // 0011A004 mov ecx, [esp+0x1C]
    c.edx = c.ecx;  // 0011A008 mov edx, ecx
    W32(c.edx, c.esi);  // 0011A00A mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 0011A00C mov esi, [eax+0x04]
    W32(c.edx + 0x4u, c.esi);  // 0011A00F mov [edx+0x04], esi
    c.eax = R32(c.eax + 0x8u);  // 0011A012 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0011A015 add esp, 0x08
    W32(c.edx + 0x8u, c.eax);  // 0011A018 mov [edx+0x08], eax
    c.eax = c.ecx;  // 0011A01B mov eax, ecx
    c.esi = Pop(c);  // 0011A01D pop esi
    c.esp = c.esp + 0xCu;  // 0011A01E add esp, 0x0C
    return Ret(c, 0x4);  // 0011A021 ret 0x04
}

// ScrString_PassToImport: a copy of the script string (argument) passed with the object to the script import at 0x922c2c (ret 4)
void ScrString_PassToImport(X86Context& c) {
    Push(c, c.ecx);  // 0011A0A0 push ecx
    Push(c, c.esi);  // 0011A0A1 push esi
    Push(c, c.edi);  // 0011A0A2 push edi
    c.edi = R32(c.esp + 0x10u);  // 0011A0A3 mov edi, [esp+0x10]
    Push(c, c.ecx);  // 0011A0A7 push ecx
    c.esi = c.ecx;  // 0011A0A8 mov esi, ecx
    c.ecx = c.esp;  // 0011A0AA mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0011A0AC mov [esp+0x0C], esp
    Push(c, c.edi);  // 0011A0B0 push edi
    CallAt(c, 0x0011D5E0, 0x0011A0B6);  // 0011A0B1 call 0x0011D5E0
    c.eax = R32(c.esi);  // 0011A0B6 mov eax, [esi]
    Push(c, c.eax);  // 0011A0B8 push eax
    CallAt(c, R32(0x922C2Cu), 0x0011A0BF);  // 0011A0B9 call [0x00922C2C]
    c.esp = c.esp + 0x8u;  // 0011A0BF add esp, 0x08
    c.eax = c.edi;  // 0011A0C2 mov eax, edi
    c.edi = Pop(c);  // 0011A0C4 pop edi
    c.esi = Pop(c);  // 0011A0C5 pop esi
    c.ecx = Pop(c);  // 0011A0C6 pop ecx
    return Ret(c, 0x4);  // 0011A0C7 ret 0x04
}

// Scr_CallImport221C4: the script import at 0x9221c4 called with three arguments, its result stored in the first
void Scr_CallImport221C4(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 0011A2E0 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 0011A2E4 mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 0011A2E8 mov edx, [esp+0x08]
    Push(c, c.eax);  // 0011A2EC push eax
    Push(c, 0x0u);  // 0011A2ED push 0x00
    Push(c, 0x0u);  // 0011A2EF push 0x00
    Push(c, c.ecx);  // 0011A2F1 push ecx
    Push(c, c.edx);  // 0011A2F2 push edx
    CallAt(c, R32(0x9221C4u), 0x0011A2F9);  // 0011A2F3 call [0x009221C4]
    c.ecx = R32(c.esp + 0x18u);  // 0011A2F9 mov ecx, [esp+0x18]
    W32(c.ecx, c.eax);  // 0011A2FD mov [ecx], eax
    c.esp = c.esp + 0x14u;  // 0011A2FF add esp, 0x14
    c.eax = c.ecx;  // 0011A302 mov eax, ecx
    return Ret(c);  // 0011A304 ret
}

// Scr_CallImport222F0: the script import at 0x9222f0 called with three arguments, its result stored in the first
void Scr_CallImport222F0(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 0011A390 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 0011A394 mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 0011A398 mov edx, [esp+0x08]
    Push(c, c.eax);  // 0011A39C push eax
    Push(c, c.ecx);  // 0011A39D push ecx
    Push(c, c.edx);  // 0011A39E push edx
    CallAt(c, R32(0x9222F0u), 0x0011A3A5);  // 0011A39F call [0x009222F0]
    c.ecx = R32(c.esp + 0x10u);  // 0011A3A5 mov ecx, [esp+0x10]
    W32(c.ecx, c.eax);  // 0011A3A9 mov [ecx], eax
    c.esp = c.esp + 0xCu;  // 0011A3AB add esp, 0x0C
    c.eax = c.ecx;  // 0011A3AE mov eax, ecx
    return Ret(c);  // 0011A3B0 ret
}

// Scr_CallImport221DC: the script import at 0x9221dc called with the object's word and the argument
void Scr_CallImport221DC(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 0011A3C0 mov ecx, [esp+0x08]
    c.eax = R32(c.esp + 0x4u);  // 0011A3C4 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 0011A3C8 mov eax, [eax]
    Push(c, 0x0u);  // 0011A3CA push 0x00
    Push(c, 0x0u);  // 0011A3CC push 0x00
    Push(c, 0x0u);  // 0011A3CE push 0x00
    Push(c, c.ecx);  // 0011A3D0 push ecx
    Push(c, c.eax);  // 0011A3D1 push eax
    CallAt(c, R32(0x9221DCu), 0x0011A3D8);  // 0011A3D2 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0011A3D8 add esp, 0x14
    return Ret(c);  // 0011A3DB ret
}

// Scr_GetVectorImport: a vector (from 0x922eb8 filled) got from the script import at 0x922290 and copied to the first argument
void Scr_GetVectorImport(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0011A660 sub esp, 0x0C
    c.eax = R32(c.esp + 0x14u);  // 0011A663 mov eax, [esp+0x14]
    LoadSS(c, 0, R32(0x922EB8u));  // 0011A667 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0011A66F push eax
    c.ecx = c.esp + 0x4u;  // 0011A670 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0011A674 push ecx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0011A675 movss [esp+0x08], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0011A67B movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0011A681 movss [esp+0x10], xmm0
    CallAt(c, R32(0x922290u), 0x0011A68D);  // 0011A687 call [0x00922290]
    c.eax = R32(c.esp + 0x18u);  // 0011A68D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x8u);  // 0011A691 mov ecx, [esp+0x08]
    c.edx = c.eax;  // 0011A695 mov edx, eax
    W32(c.edx, c.ecx);  // 0011A697 mov [edx], ecx
    c.ecx = R32(c.esp + 0xCu);  // 0011A699 mov ecx, [esp+0x0C]
    W32(c.edx + 0x4u, c.ecx);  // 0011A69D mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x10u);  // 0011A6A0 mov ecx, [esp+0x10]
    W32(c.edx + 0x8u, c.ecx);  // 0011A6A4 mov [edx+0x08], ecx
    c.esp = c.esp + 0x14u;  // 0011A6A7 add esp, 0x14
    return Ret(c);  // 0011A6AA ret
}

// Scr_AddThreadImport: a script thread object (vtable 0x7f5ba0) made and passed to the script import at 0x92216c
void Scr_AddThreadImport(X86Context& c) {
    Push(c, 0xCu);  // 0011A910 push 0x0C
    CallAt(c, R32(0x922928u), 0x0011A918);  // 0011A912 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0011A918 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0011A91C add esp, 0x04
    // test eax, eax
    if (c.eax != 0) {  // 0011A921 jz 0x0011A935
        c.edx = R32(c.esp + 0x14u);  // 0011A923 mov edx, [esp+0x14]
        W32(c.eax, 0x7F5BA0u);  // 0011A927 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edx);  // 0011A92D mov [eax+0x04], edx
        W32(c.eax + 0x8u, c.ecx);  // 0011A930 mov [eax+0x08], ecx
    } else {
        c.eax = 0u;  // 0011A935 xor eax, eax
    }
    c.edx = R32(c.esp + 0x4u);  // 0011A937 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0011A93B push edx
    c.edx = R32(c.esp + 0xCu);  // 0011A93C mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0011A940 push eax
    c.eax = R32(c.esp + 0x18u);  // 0011A941 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0011A945 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0011A946 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0011A94A push eax
    Push(c, c.ecx);  // 0011A94B push ecx
    Push(c, c.edx);  // 0011A94C push edx
    CallAt(c, R32(0x92216Cu), 0x0011A953);  // 0011A94D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0011A953 add esp, 0x18
    return Ret(c);  // 0011A956 ret
}

// Scr_ObjectDeletingDtor_B130: an object destroyed (0x11b130) and freed (0x2f5e10) when bit 0 of the argument is set (ret 4)
void Scr_ObjectDeletingDtor_B130(X86Context& c) {
    Push(c, c.esi);  // 0011B110 push esi
    c.esi = c.ecx;  // 0011B111 mov esi, ecx
    CallAt(c, 0x0011B130, 0x0011B118);  // 0011B113 call 0x0011B130
    // test byte ptr [esp+0x08], 0x01
    if (int8_t((uint32_t(R8(c.esp + 0x8u)) & 0x1u)) != 0) {  // 0011B11D jz 0x0011B128
        Push(c, c.esi);  // 0011B11F push esi
        CallAt(c, 0x002F5E10, 0x0011B125);  // 0011B120 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011B125 add esp, 0x04
    }
    c.eax = c.esi;  // 0011B128 mov eax, esi
    c.esi = Pop(c);  // 0011B12A pop esi
    return Ret(c, 0x4);  // 0011B12B ret 0x04
}

// Scr_ObjectDeletingDtor_CCA0: an object destroyed (0x11cca0) and freed (0x2f5e10) when bit 0 of the argument is set (ret 4)
void Scr_ObjectDeletingDtor_CCA0(X86Context& c) {
    Push(c, c.esi);  // 0011CDD0 push esi
    c.esi = c.ecx;  // 0011CDD1 mov esi, ecx
    CallAt(c, 0x0011CCA0, 0x0011CDD8);  // 0011CDD3 call 0x0011CCA0
    // test byte ptr [esp+0x08], 0x01
    if (int8_t((uint32_t(R8(c.esp + 0x8u)) & 0x1u)) != 0) {  // 0011CDDD jz 0x0011CDE8
        Push(c, c.esi);  // 0011CDDF push esi
        CallAt(c, 0x002F5E10, 0x0011CDE5);  // 0011CDE0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011CDE5 add esp, 0x04
    }
    c.eax = c.esi;  // 0011CDE8 mov eax, esi
    c.esi = Pop(c);  // 0011CDEA pop esi
    return Ret(c, 0x4);  // 0011CDEB ret 0x04
}

// Scr_EndOnThunk: the address of the first argument and the second passed on to 0x11d7c0
void Scr_EndOnThunk(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0011DAC0 mov eax, [esp+0x08]
    Push(c, c.eax);  // 0011DAC4 push eax
    c.ecx = c.esp + 0x8u;  // 0011DAC5 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0011DAC9 push ecx
    CallAt(c, 0x0011D7C0, 0x0011DACF);  // 0011DACA call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0011DACF add esp, 0x08
    return Ret(c);  // 0011DAD2 ret
}

// ScrString_FromInt: a script string made from a number printed with the format 0x8325b8 (ret 4)
void ScrString_FromInt(X86Context& c) {
    uint32_t flags_a = 0;
    c.eax = R32(c.esp + 0x4u);  // 0011DED0 mov eax, [esp+0x04]
    flags_a = c.esp; c.esp = c.esp - 0x10u;  // 0011DED4 sub esp, 0x10
    Push(c, c.esi);  // 0011DED7 push esi
    Push(c, c.eax);  // 0011DED8 push eax
    c.esi = c.ecx;  // 0011DED9 mov esi, ecx
    c.ecx = c.esp + 0x8u;  // 0011DEDB lea ecx, [esp+0x08]
    Push(c, 0x8325B8u);  // 0011DEDF push 0x8325B8
    Push(c, c.ecx);  // 0011DEE4 push ecx
    CallAt(c, R32(0x922158u), 0x0011DEEB);  // 0011DEE5 call [0x00922158]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x10u)));  // 0011DEEB mov dl, [esp+0x10]
    c.esp = c.esp + 0xCu;  // 0011DEEF add esp, 0x0C
    c.ecx = 0u;  // 0011DEF2 xor ecx, ecx
    flags_a = (c.edx & 0xFF);  // 0011DEF4 test dl, dl
    c.eax = c.esp + 0x4u;  // 0011DEF6 lea eax, [esp+0x04]
    if (flags_a != 0) {  // 0011DEFA jz 0x0011DF09
        // lea esp, [esp]: no change
        do {
            SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 0011DF00 mov dl, [eax+0x01]
            c.eax = c.eax + 1u;  // 0011DF03 inc eax
            c.ecx = c.ecx + 1u;  // 0011DF04 inc ecx
            // test dl, dl
        } while (int8_t(((c.edx & 0xFF) & (c.edx & 0xFF))) != 0);  // 0011DF07 jnz 0x0011DF00
    }
    Push(c, 0x0u);  // 0011DF09 push 0x00
    Push(c, c.ecx);  // 0011DF0B push ecx
    c.edx = c.esp + 0xCu;  // 0011DF0C lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0011DF10 push edx
    CallAt(c, 0x0011DCD0, 0x0011DF16);  // 0011DF11 call 0x0011DCD0
    W32(c.esi, c.eax);  // 0011DF16 mov [esi], eax
    c.esp = c.esp + 0xCu;  // 0011DF18 add esp, 0x0C
    c.eax = c.esi;  // 0011DF1B mov eax, esi
    c.esi = Pop(c);  // 0011DF1D pop esi
    c.esp = c.esp + 0x10u;  // 0011DF1E add esp, 0x10
    return Ret(c, 0x4);  // 0011DF21 ret 0x04
}

// ScrString_AssignInt: a number printed with the format 0x8325b8 and assigned to the string (0x11dd20) (ret 4)
void ScrString_AssignInt(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0011E0F0 mov eax, [esp+0x04]
    c.esp = c.esp - 0x10u;  // 0011E0F4 sub esp, 0x10
    Push(c, c.esi);  // 0011E0F7 push esi
    Push(c, c.eax);  // 0011E0F8 push eax
    c.esi = c.ecx;  // 0011E0F9 mov esi, ecx
    c.ecx = c.esp + 0x8u;  // 0011E0FB lea ecx, [esp+0x08]
    Push(c, 0x8325B8u);  // 0011E0FF push 0x8325B8
    Push(c, c.ecx);  // 0011E104 push ecx
    CallAt(c, R32(0x922158u), 0x0011E10B);  // 0011E105 call [0x00922158]
    c.esp = c.esp + 0xCu;  // 0011E10B add esp, 0x0C
    c.edx = c.esp + 0x4u;  // 0011E10E lea edx, [esp+0x04]
    Push(c, c.edx);  // 0011E112 push edx
    c.ecx = c.esi;  // 0011E113 mov ecx, esi
    CallAt(c, 0x0011DD20, 0x0011E11A);  // 0011E115 call 0x0011DD20
    c.eax = c.esi;  // 0011E11A mov eax, esi
    c.esi = Pop(c);  // 0011E11C pop esi
    c.esp = c.esp + 0x10u;  // 0011E11D add esp, 0x10
    return Ret(c, 0x4);  // 0011E120 ret 0x04
}

// ScrBuffer_AppendChar: one character appended to the buffer (0x11e1c0) (ret 4)
void ScrBuffer_AppendChar(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 0011EB90 mov al, [esp+0x04]
    Push(c, c.esi);  // 0011EB94 push esi
    c.esi = c.ecx;  // 0011EB95 mov esi, ecx
    Push(c, 0x1u);  // 0011EB97 push 0x01
    c.ecx = c.esp + 0xCu;  // 0011EB99 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011EB9D push ecx
    c.ecx = c.esi;  // 0011EB9E mov ecx, esi
    W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 0011EBA0 mov [esp+0x10], al
    W8(c.esp + 0x11u, uint8_t(0x0u));  // 0011EBA4 mov byte ptr [esp+0x11], 0x00
    CallAt(c, 0x0011E1C0, 0x0011EBAE);  // 0011EBA9 call 0x0011E1C0
    c.eax = c.esi;  // 0011EBAE mov eax, esi
    c.esi = Pop(c);  // 0011EBB0 pop esi
    return Ret(c, 0x4);  // 0011EBB1 ret 0x04
}

// ScrBuffer_AppendString: a counted string appended to the buffer (0x11e1c0), nothing for none (ret 4)
void ScrBuffer_AppendString(X86Context& c) {
    uint32_t flags_a = 0;
    c.eax = R32(c.esp + 0x4u);  // 0011EBF0 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 0011EBF4 mov eax, [eax]
    flags_a = c.eax;  // 0011EBF6 test eax, eax
    Push(c, c.esi);  // 0011EBF8 push esi
    c.esi = c.ecx;  // 0011EBF9 mov esi, ecx
    if (flags_a != 0) {  // 0011EBFB jz 0x0011EC03
        c.ecx = uint32_t(R16(c.eax + 0x2u));  // 0011EBFD movzx ecx, word ptr [eax+0x02]
    } else {
        c.ecx = 0u;  // 0011EC03 xor ecx, ecx
    }
    // test eax, eax
    if (c.eax != 0) {  // 0011EC07 jz 0x0011EC1B
        Push(c, c.ecx);  // 0011EC09 push ecx
        c.eax = c.eax + 0x6u;  // 0011EC0A add eax, 0x06
        Push(c, c.eax);  // 0011EC0D push eax
        c.ecx = c.esi;  // 0011EC0E mov ecx, esi
        CallAt(c, 0x0011E1C0, 0x0011EC15);  // 0011EC10 call 0x0011E1C0
        c.eax = c.esi;  // 0011EC15 mov eax, esi
        c.esi = Pop(c);  // 0011EC17 pop esi
        return Ret(c, 0x4);  // 0011EC18 ret 0x04
    }
    Push(c, c.ecx);  // 0011EC1B push ecx
    c.eax = 0u;  // 0011EC1C xor eax, eax
    Push(c, c.eax);  // 0011EC1E push eax
    c.ecx = c.esi;  // 0011EC1F mov ecx, esi
    CallAt(c, 0x0011E1C0, 0x0011EC26);  // 0011EC21 call 0x0011E1C0
    c.eax = c.esi;  // 0011EC26 mov eax, esi
    c.esi = Pop(c);  // 0011EC28 pop esi
    return Ret(c, 0x4);  // 0011EC29 ret 0x04
}

// ScrBuffer_AppendInt: a number printed with the format 0x8325b8 and appended to the buffer (0x11e1c0) (ret 4)
void ScrBuffer_AppendInt(X86Context& c) {
    uint32_t flags_a = 0;
    c.eax = R32(c.esp + 0x4u);  // 0011EC30 mov eax, [esp+0x04]
    flags_a = c.esp; c.esp = c.esp - 0x10u;  // 0011EC34 sub esp, 0x10
    Push(c, c.esi);  // 0011EC37 push esi
    Push(c, c.eax);  // 0011EC38 push eax
    c.esi = c.ecx;  // 0011EC39 mov esi, ecx
    c.ecx = c.esp + 0x8u;  // 0011EC3B lea ecx, [esp+0x08]
    Push(c, 0x8325B8u);  // 0011EC3F push 0x8325B8
    Push(c, c.ecx);  // 0011EC44 push ecx
    CallAt(c, R32(0x922158u), 0x0011EC4B);  // 0011EC45 call [0x00922158]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x10u)));  // 0011EC4B mov dl, [esp+0x10]
    c.esp = c.esp + 0xCu;  // 0011EC4F add esp, 0x0C
    c.ecx = 0u;  // 0011EC52 xor ecx, ecx
    flags_a = (c.edx & 0xFF);  // 0011EC54 test dl, dl
    c.eax = c.esp + 0x4u;  // 0011EC56 lea eax, [esp+0x04]
    if (flags_a != 0) {  // 0011EC5A jz 0x0011EC69
        // lea esp, [esp]: no change
        do {
            SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 0011EC60 mov dl, [eax+0x01]
            c.eax = c.eax + 1u;  // 0011EC63 inc eax
            c.ecx = c.ecx + 1u;  // 0011EC64 inc ecx
            // test dl, dl
        } while (int8_t(((c.edx & 0xFF) & (c.edx & 0xFF))) != 0);  // 0011EC67 jnz 0x0011EC60
    }
    Push(c, c.ecx);  // 0011EC69 push ecx
    c.edx = c.esp + 0x8u;  // 0011EC6A lea edx, [esp+0x08]
    Push(c, c.edx);  // 0011EC6E push edx
    c.ecx = c.esi;  // 0011EC6F mov ecx, esi
    CallAt(c, 0x0011E1C0, 0x0011EC76);  // 0011EC71 call 0x0011E1C0
    c.eax = c.esi;  // 0011EC76 mov eax, esi
    c.esi = Pop(c);  // 0011EC78 pop esi
    c.esp = c.esp + 0x10u;  // 0011EC79 add esp, 0x10
    return Ret(c, 0x4);  // 0011EC7C ret 0x04
}

// Scr_DeleteObject: an object destroyed (0x11e910) and freed, when there is one
void Scr_DeleteObject(X86Context& c) {
    Push(c, c.esi);  // 0011F160 push esi
    c.esi = R32(c.esp + 0x8u);  // 0011F161 mov esi, [esp+0x08]
    // test esi, esi
    if (c.esi != 0) {  // 0011F167 jz 0x0011F179
        c.ecx = c.esi;  // 0011F169 mov ecx, esi
        CallAt(c, 0x0011E910, 0x0011F170);  // 0011F16B call 0x0011E910
        Push(c, c.esi);  // 0011F170 push esi
        CallAt(c, 0x002F5E10, 0x0011F176);  // 0011F171 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011F176 add esp, 0x04
    }
    c.esi = Pop(c);  // 0011F179 pop esi
    return Ret(c);  // 0011F17A ret
}

// Scr_SetObjectCallbacks: four callbacks (0x11f060, 0x11f160, 0x11e800, 0x11f100) put in the table of the argument
void Scr_SetObjectCallbacks(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0011F180 mov eax, [esp+0x04]
    W32(c.eax + 0x4u, 0x11F060u);  // 0011F184 mov dword ptr [eax+0x04], 0x11F060
    W32(c.eax + 0x8u, 0x11F160u);  // 0011F18B mov dword ptr [eax+0x08], 0x11F160
    W32(c.eax + 0xCu, 0x11E800u);  // 0011F192 mov dword ptr [eax+0x0C], 0x11E800
    W32(c.eax + 0x10u, 0x11F100u);  // 0011F199 mov dword ptr [eax+0x10], 0x11F100
    return Ret(c);  // 0011F1A0 ret
}

// Scr_GetArgStrings: the script's arguments read (0x9221c4) and each added to the string list
void Scr_GetArgStrings(X86Context& c) {
    c.eax = 0x1004u;  // 0011F5D0 mov eax, 0x1004
    CallAt(c, 0x001F0FB0, 0x0011F5DA);  // 0011F5D5 call 0x001F0FB0
    Push(c, c.ebx);  // 0011F5DA push ebx
    Push(c, c.esi);  // 0011F5DB push esi
    Push(c, c.edi);  // 0011F5DC push edi
    c.edi = R32(c.esp + 0x101Cu);  // 0011F5DD mov edi, [esp+0x101C]
    Push(c, 0x0u);  // 0011F5E4 push 0x00
    Push(c, 0x0u);  // 0011F5E6 push 0x00
    c.ecx = c.edi;  // 0011F5E8 mov ecx, edi
    CallAt(c, 0x00015A90, 0x0011F5EF);  // 0011F5EA call 0x00015A90
    c.eax = R32(c.esp + 0x1020u);  // 0011F5EF mov eax, [esp+0x1020]
    c.edx = R32(c.esp + 0x1018u);  // 0011F5F6 mov edx, [esp+0x1018]
    Push(c, c.eax);  // 0011F5FD push eax
    c.eax = R32(c.esp + 0x1018u);  // 0011F5FE mov eax, [esp+0x1018]
    Push(c, 0x400u);  // 0011F605 push 0x400
    c.ecx = c.esp + 0x18u;  // 0011F60A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0011F60E push ecx
    Push(c, c.edx);  // 0011F60F push edx
    Push(c, c.eax);  // 0011F610 push eax
    CallAt(c, R32(0x9221C4u), 0x0011F617);  // 0011F611 call [0x009221C4]
    c.ecx = R32(c.edi + 0x8u);  // 0011F617 mov ecx, [edi+0x08]
    c.ebx = c.eax;  // 0011F61A mov ebx, eax
    c.ecx = c.ecx + c.ebx;  // 0011F61C add ecx, ebx
    c.esp = c.esp + 0x14u;  // 0011F61E add esp, 0x14
    Push(c, c.ecx);  // 0011F621 push ecx
    c.ecx = c.edi;  // 0011F622 mov ecx, edi
    CallAt(c, 0x00015A10, 0x0011F629);  // 0011F624 call 0x00015A10
    c.esi = 0u;  // 0011F629 xor esi, esi
    // test ebx, ebx
    if (int32_t(c.ebx) > 0) {  // 0011F62D jle 0x0011F649
        // nop
        do {
            c.edx = R32(c.esp + c.esi * 4 + 0x10u);  // 0011F630 mov edx, [esp+esi*4+0x10]
            c.eax = c.esp + 0xCu;  // 0011F634 lea eax, [esp+0x0C]
            Push(c, c.eax);  // 0011F638 push eax
            c.ecx = c.edi;  // 0011F639 mov ecx, edi
            W32(c.esp + 0x10u, c.edx);  // 0011F63B mov [esp+0x10], edx
            CallAt(c, 0x00015B50, 0x0011F644);  // 0011F63F call 0x00015B50
            c.esi = c.esi + 1u;  // 0011F644 inc esi
            // cmp esi, ebx
        } while (int32_t(c.esi) < int32_t(c.ebx));  // 0011F647 jl 0x0011F630
    }
    c.edi = Pop(c);  // 0011F649 pop edi
    c.esi = Pop(c);  // 0011F64A pop esi
    c.ebx = Pop(c);  // 0011F64B pop ebx
    c.esp = c.esp + 0x1004u;  // 0011F64C add esp, 0x1004
    return Ret(c);  // 0011F652 ret
}

}  // namespace
}  // namespace decomp

using namespace decomp;

DECOMP_FUNC(000B2FF0) { CM_SetQueryOrigin2D(ctx); }
DECOMP_FUNC(000B4000) { CM_Box12_Clear(ctx); }
DECOMP_FUNC(000B4070) { CM_SetTraceStart(ctx); }
DECOMP_FUNC(000B40D0) { CM_SetTraceEnd(ctx); }
DECOMP_FUNC(000B4170) { CM_TraceThunk(ctx); }
DECOMP_FUNC(000B57A0) { CM_Pool1C0_Reset(ctx); }
DECOMP_FUNC(000B57E0) { CM_Pool170_Reset(ctx); }
DECOMP_FUNC(000B5820) { CM_Pool30_Reset(ctx); }
DECOMP_FUNC(000B5880) { CM_Pool50_Reset(ctx); }
DECOMP_FUNC(000B5900) { CM_Pool60_Reset(ctx); }
DECOMP_FUNC(000B5940) { CM_Pool10_Reset(ctx); }
DECOMP_FUNC(000B61B0) { CM_Pool1B0_Reset(ctx); }
DECOMP_FUNC(000BC0E0) { PhysBody_Reset(ctx); }
DECOMP_FUNC(000C0360) { CM_Pool1C0_Init(ctx); }
DECOMP_FUNC(000C03C0) { CM_Pool170_Init(ctx); }
DECOMP_FUNC(000C0420) { CM_PoolF0_Init(ctx); }
DECOMP_FUNC(000C0480) { CM_PoolE0_Init(ctx); }
DECOMP_FUNC(000C04E0) { CM_PoolD0_Init(ctx); }
DECOMP_FUNC(000C29E0) { CM_Pool1B0_Init(ctx); }
DECOMP_FUNC(000C5270) { SndSource_AddRef(ctx); }
DECOMP_FUNC(000C7220) { SndStream_ReadPacket(ctx); }
DECOMP_FUNC(000C9230) { File_UnlockMutex(ctx); }
DECOMP_FUNC(000C9880) { File_SetConfig(ctx); }
DECOMP_FUNC(000C9D40) { File_OpenRead(ctx); }
DECOMP_FUNC(000C9D60) { File_OpenReadEx(ctx); }
DECOMP_FUNC(000C9EA0) { File_GetRequestProgress(ctx); }
DECOMP_FUNC(000CAC20) { File_AbortRequestsForFile(ctx); }
DECOMP_FUNC(000CAD40) { File_InitSystem(ctx); }
DECOMP_FUNC(000CAE10) { File_Exists(ctx); }
DECOMP_FUNC(000CAE70) { File_QueueRequestEx(ctx); }
DECOMP_FUNC(000CAED0) { File_QueueRequest(ctx); }
DECOMP_FUNC(000CBA40) { File_OpenDevice(ctx); }
DECOMP_FUNC(000CBB00) { File_GetSize(ctx); }
DECOMP_FUNC(000CBB30) { File_SetResult(ctx); }
DECOMP_FUNC(000CBB70) { File_ReadAsync(ctx); }
DECOMP_FUNC(000CBC00) { File_Sleep(ctx); }
DECOMP_FUNC(000D12C0) { Save_CloseFileHandles(ctx); }
DECOMP_FUNC(000D1300) { Save_CloseDevice(ctx); }
DECOMP_FUNC(000D1500) { Save_GetFileTime(ctx); }
DECOMP_FUNC(000D17B0) { Save_MountDevice(ctx); }
DECOMP_FUNC(000D2140) { Save_OpenDevice(ctx); }
DECOMP_FUNC(000D3710) { Audio_GetCurrentBuffer(ctx); }
DECOMP_FUNC(000DCE20) { DSound_CreateObject(ctx); }
DECOMP_FUNC(000DD1F0) { DSound_ResetVoices(ctx); }
DECOMP_FUNC(000DDA60) { DSound_Alloc(ctx); }
DECOMP_FUNC(00119DA0) { ScrVec_Call22B20(ctx); }
DECOMP_FUNC(00119F80) { ScrVec_Call22B94(ctx); }
DECOMP_FUNC(00119FF0) { ScrVec_Call22BA0(ctx); }
DECOMP_FUNC(0011A0A0) { ScrString_PassToImport(ctx); }
DECOMP_FUNC(0011A2E0) { Scr_CallImport221C4(ctx); }
DECOMP_FUNC(0011A390) { Scr_CallImport222F0(ctx); }
DECOMP_FUNC(0011A3C0) { Scr_CallImport221DC(ctx); }
DECOMP_FUNC(0011A660) { Scr_GetVectorImport(ctx); }
DECOMP_FUNC(0011A910) { Scr_AddThreadImport(ctx); }
DECOMP_FUNC(0011B110) { Scr_ObjectDeletingDtor_B130(ctx); }
DECOMP_FUNC(0011CDD0) { Scr_ObjectDeletingDtor_CCA0(ctx); }
DECOMP_FUNC(0011DAC0) { Scr_EndOnThunk(ctx); }
DECOMP_FUNC(0011DED0) { ScrString_FromInt(ctx); }
DECOMP_FUNC(0011E0F0) { ScrString_AssignInt(ctx); }
DECOMP_FUNC(0011EB90) { ScrBuffer_AppendChar(ctx); }
DECOMP_FUNC(0011EBF0) { ScrBuffer_AppendString(ctx); }
DECOMP_FUNC(0011EC30) { ScrBuffer_AppendInt(ctx); }
DECOMP_FUNC(0011F160) { Scr_DeleteObject(ctx); }
DECOMP_FUNC(0011F180) { Scr_SetObjectCallbacks(ctx); }
DECOMP_FUNC(0011F5D0) { Scr_GetArgStrings(ctx); }
