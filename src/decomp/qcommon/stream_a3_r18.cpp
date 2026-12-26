// qcommon / stream, agent 3 round 18: small functions (0x28BCF0, 0x28BF10, 0x28D0C0, 0x28E110, 0x290300, 0x292E20,
// 0x292E40, 0x29ADD0, 0x2B8990, 0x2C5DA0).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// Stream_CallLerp (0028BCF0): (eax the object; the fraction; ret 4) its +0x35C called with the blended fraction
void Stream_CallLerp(X86Context& c) {
    c.eax = R32(c.eax + 0x35Cu);  // 0028BCF0 mov eax, [eax+0x35C]
    if (c.eax != 0) {  // 0028BCF8 jz 0x0028BD24
        LoadSS(c, 0, R32(0x8D9D3Cu));  // 0028BCFA movss xmm0, dword ptr [0x008D9D3C]
        LoadSS(c, 2, R32(0x83EB20u));  // 0028BD02 movss xmm2, dword ptr [0x0083EB20]
        c.xmm[1] = c.xmm[0];  // 0028BD0A movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x4u));  // 0028BD0D mulss xmm1, [esp+0x04]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 0028BD13 subss xmm2, xmm0
        Push(c, c.ecx);  // 0028BD17 push ecx
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0028BD18 addss xmm1, xmm2
        W32(c.esp, c.xmm[1].u[0]);  // 0028BD1C movss [esp], xmm1
        CallAt(c, c.eax, 0x0028BD23);  // 0028BD21 call eax
        c.ecx = Pop(c);  // 0028BD23 pop ecx
    }
    return Ret(c, 0x4);  // 0028BD24 ret 0x04
}

// Stream_ForEachSensor (0028BF10): each object of the list at 0x9719FC has its +4 method called
void Stream_ForEachSensor(X86Context& c) {
    Push(c, c.esi);  // 0028BF10 push esi
    Push(c, c.edi);  // 0028BF11 push edi
    c.edi = R32(0x9719F8u);  // 0028BF12 mov edi, [0x009719F8]
    c.esi = 0x9719FCu;  // 0028BF18 mov esi, 0x9719FC
    c.edi = c.edi * 4 + 0x9719FCu;  // 0028BF1D lea edi, [edi*4+0x9719FC]
    if (c.edi == c.esi) goto loc_0028BF37;  // 0028BF26 jz 0x0028BF37
loc_0028BF28:
    c.ecx = R32(c.esi);  // 0028BF28 mov ecx, [esi]
    c.eax = R32(c.ecx);  // 0028BF2A mov eax, [ecx]
    Push(c, c.ebx);  // 0028BF2C push ebx
    CallAt(c, R32(c.eax + 0x4u), 0x0028BF30);  // 0028BF2D call [eax+0x04]
    c.esi = c.esi + 0x4u;  // 0028BF30 add esi, 0x04
    if (c.esi != c.edi) goto loc_0028BF28;  // 0028BF35 jnz 0x0028BF28
loc_0028BF37:
    c.edi = Pop(c);  // 0028BF37 pop edi
    c.esi = Pop(c);  // 0028BF38 pop esi
    return Ret(c);  // 0028BF39 ret
}

// Stream_DestroyCurrent (0028D0C0): the object at 0x95F630 destroyed and cleared
void Stream_DestroyCurrent(X86Context& c) {
    c.ecx = R32(0x95F630u);  // 0028D0C0 mov ecx, [0x0095F630]
    if (c.ecx != 0) {  // 0028D0C8 jz 0x0028D0D0
        c.eax = R32(c.ecx);  // 0028D0CA mov eax, [ecx]
        Push(c, 0x1u);  // 0028D0CC push 0x01
        CallAt(c, R32(c.eax), 0x0028D0D0);  // 0028D0CE call [eax]
    }
    W32(0x95F630u, 0x0u);  // 0028D0D0 mov dword ptr [0x0095F630], 0x00
    return Ret(c);  // 0028D0DA ret
}

// Stream_FindEntryName (0028E110): (ecx the list, edi the index) the entry's name, else 0x838350
void Stream_FindEntryName(X86Context& c) {
    Push(c, c.esi);  // 0028E110 push esi
    c.esi = R32(c.ecx + c.edi * 4 + 0x38u);  // 0028E111 mov esi, [ecx+edi*4+0x38]
    if (c.esi != 0) goto loc_0028E150;  // 0028E117 jnz 0x0028E150
    c.eax = R32(c.ecx + 0x368u);  // 0028E119 mov eax, [ecx+0x368]
    if (c.eax != 0) {  // 0028E121 jz 0x0028E127
        c.esi = R32(c.eax);  // 0028E123 mov esi, [eax]
        goto loc_0028E129;  // 0028E125 jmp 0x0028E129
    }
    c.esi = 0u;  // 0028E127 xor esi, esi
loc_0028E129:
    c.ecx = c.ecx + 0x36Cu;  // 0028E129 add ecx, 0x36C
    if (c.eax == c.ecx) goto loc_0028E149;  // 0028E131 jz 0x0028E149
    if (c.esi == 0) goto loc_0028E149;  // 0028E135 jz 0x0028E149
loc_0028E137:
    if (R32(c.eax + 0x74u) == c.edi) {  // 0028E13A jnz 0x0028E141
        CallAt(c, 0x00042460, 0x0028E141);  // 0028E13C call 0x00042460
    }
    c.eax = c.esi;  // 0028E141 mov eax, esi
    c.esi = R32(c.esi);  // 0028E143 mov esi, [esi]
    if (c.esi != 0) goto loc_0028E137;  // 0028E147 jnz 0x0028E137
loc_0028E149:
    c.eax = 0x838350u;  // 0028E149 mov eax, 0x838350
    c.esi = Pop(c);  // 0028E14E pop esi
    return Ret(c);  // 0028E14F ret
loc_0028E150:
    c.eax = R32(c.esi + 0x78u);  // 0028E150 mov eax, [esi+0x78]
    if (c.eax == 0) {  // 0028E155 jnz 0x0028E169
        c.eax = R32(c.esi + 0x74u);  // 0028E157 mov eax, [esi+0x74]
        c.ecx = R32(0x95F638u);  // 0028E15A mov ecx, [0x0095F638]
        Push(c, c.eax);  // 0028E160 push eax
        CallAt(c, 0x0028E550, 0x0028E166);  // 0028E161 call 0x0028E550
        W32(c.esi + 0x78u, c.eax);  // 0028E166 mov [esi+0x78], eax
    }
    c.ecx = R32(c.esi + 0x78u);  // 0028E169 mov ecx, [esi+0x78]
    c.eax = R32(c.ecx + 0x4u);  // 0028E16C mov eax, [ecx+0x04]
    c.esi = Pop(c);  // 0028E16F pop esi
    return Ret(c);  // 0028E170 ret
}

// Stream_FindMatch (00290300): part of a search loop (0x25010)
void Stream_FindMatch(X86Context& c) {
loc_00290300:
    c.eax = R32(c.esp + c.esi * 4 + 0x10u);  // 00290300 mov eax, [esp+esi*4+0x10]
    if (c.eax == 0xFFFFFFFFu) goto loc_00290326;  // 00290307 jz 0x00290326
    c.edx = R32(c.esp + 0x94u);  // 00290309 mov edx, [esp+0x94]
    c.edi = R32(c.edx + c.eax * 4 + 0x5Cu);  // 00290310 mov edi, [edx+eax*4+0x5C]
    if (c.edi == 0) goto loc_00290326;  // 00290316 jz 0x00290326
    c.ecx = R32(c.ebx);  // 00290318 mov ecx, [ebx]
    c.eax = c.ebx + 0x4u;  // 0029031A lea eax, [ebx+0x04]
    CallAt(c, 0x00025010, 0x00290322);  // 0029031D call 0x00025010
    if (c.eax != 0) goto loc_00290339;  // 00290324 jnz 0x00290339
loc_00290326:
    c.esi = c.esi + 1u;  // 00290326 inc esi
    if (int32_t(c.esi) < int32_t(c.ebp)) goto loc_00290300;  // 00290329 jl 0x00290300
    c.edi = Pop(c);  // 0029032B pop edi
    c.esi = Pop(c);  // 0029032C pop esi
    c.eax = 0u;  // 0029032D xor eax, eax
    c.ebp = Pop(c);  // 0029032F pop ebp
    c.esp = c.esp + 0x84u;  // 00290330 add esp, 0x84
    return Ret(c, 0x10);  // 00290336 ret 0x10
loc_00290339:
    c.eax = R32(c.eax);  // 00290339 mov eax, [eax]
    c.edi = Pop(c);  // 0029033B pop edi
    c.esi = Pop(c);  // 0029033C pop esi
    c.ebp = Pop(c);  // 0029033D pop ebp
    c.esp = c.esp + 0x84u;  // 0029033E add esp, 0x84
    return Ret(c, 0x10);  // 00290344 ret 0x10
}

// Stream_Flush (00292E20): (esi the stream) 0x292C20 run until +0x14 is set
void Stream_Flush(X86Context& c) {
    W8(c.esi + 0x14u, uint8_t(0x0u));  // 00292E20 mov byte ptr [esi+0x14], 0x00
    W8(c.esi + 0x360u, uint8_t(0x0u));  // 00292E24 mov byte ptr [esi+0x360], 0x00
    goto loc_00292E30;  // 00292E2B jmp 0x00292E30
loc_00292E30:
    c.eax = c.esi;  // 00292E30 mov eax, esi
    CallAt(c, 0x00292C20, 0x00292E37);  // 00292E32 call 0x00292C20
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x14u)));  // 00292E37 mov al, byte ptr [esi+0x14]
    if ((c.eax & 0xFF) == 0) goto loc_00292E30;  // 00292E3C jz 0x00292E30
    return Ret(c);  // 00292E3E ret
}

// Stream_FlushSync (00292E40): (eax the stream) 0x28CA90, then 0x292C20 until +0x14 is set
void Stream_FlushSync(X86Context& c) {
    Push(c, c.esi);  // 00292E40 push esi
    c.esi = c.eax;  // 00292E41 mov esi, eax
    Push(c, 0x1u);  // 00292E43 push 0x01
    CallAt(c, 0x0028CA90, 0x00292E4A);  // 00292E45 call 0x0028CA90
    W8(c.esi + 0x14u, uint8_t(0x0u));  // 00292E4A mov byte ptr [esi+0x14], 0x00
    c.edi = c.edi;  // 00292E4E mov edi, edi
loc_00292E50:
    c.eax = c.esi;  // 00292E50 mov eax, esi
    CallAt(c, 0x00292C20, 0x00292E57);  // 00292E52 call 0x00292C20
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x14u)));  // 00292E57 mov al, byte ptr [esi+0x14]
    if ((c.eax & 0xFF) == 0) goto loc_00292E50;  // 00292E5C jz 0x00292E50
    c.esi = Pop(c);  // 00292E5E pop esi
    return Ret(c);  // 00292E5F ret
}

// Stream_OpenByName (0029ADD0): (edx the name) the stream opened
void Stream_OpenByName(X86Context& c) {
    Push(c, c.ecx);  // 0029ADD0 push ecx
    c.eax = c.edx;  // 0029ADD1 mov eax, edx
    Push(c, c.esi);  // 0029ADD3 push esi
    W8(c.esp + 0x4u, uint8_t(0x0u));  // 0029ADD4 mov byte ptr [esp+0x04], 0x00
    c.esi = c.eax + 0x1u;  // 0029ADD9 lea esi, [eax+0x01]
    c.esp = c.esp;  // 0029ADDC lea esp, [esp]
loc_0029ADE0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0029ADE0 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0029ADE2 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0029ADE0;  // 0029ADE5 jnz 0x0029ADE0
    c.ecx = R32(c.esp + 0x4u);  // 0029ADE7 mov ecx, [esp+0x04]
    Push(c, c.ecx);  // 0029ADEB push ecx
    c.esp = c.esp - 0xCu;  // 0029ADEC sub esp, 0x0C
    c.ecx = c.esp;  // 0029ADEF mov ecx, esp
    W32(c.ecx, c.edx);  // 0029ADF1 mov [ecx], edx
    c.edx = R32(c.esp + 0x24u);  // 0029ADF3 mov edx, [esp+0x24]
    c.eax = c.eax - c.esi;  // 0029ADF7 sub eax, esi
    W32(c.ecx + 0x4u, c.eax);  // 0029ADF9 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.edx);  // 0029ADFC mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x1Cu);  // 0029ADFF mov ecx, [esp+0x1C]
    c.edx = R32(c.esp + 0x20u);  // 0029AE03 mov edx, [esp+0x20]
    c.eax = c.esp + 0x24u;  // 0029AE07 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0029AE0B push eax
    Push(c, c.ecx);  // 0029AE0C push ecx
    CallAt(c, 0x00024820, 0x0029AE12);  // 0029AE0D call 0x00024820
    c.esi = Pop(c);  // 0029AE12 pop esi
    c.ecx = Pop(c);  // 0029AE13 pop ecx
    return Ret(c, 0xC);  // 0029AE14 ret 0x0C
}

// Stream_FindTypeName (002B8990): (edi the name, ebx the out) the index of the matching type name in 0x8D4CA8
void Stream_FindTypeName(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 002B8990 push esi
    c.esi = 0u;  // 002B8991 xor esi, esi
loc_002B8993:
    ua = c.edi;
    c.eax = R32(c.esi * 8 + 0x8D4CA8u);  // 002B8995 mov eax, [esi*8+0x8D4CA8]
    if (ua == 0) goto loc_002B89B5;  // 002B899C jz 0x002B89B5
    if (c.eax == 0) goto loc_002B89B5;  // 002B89A0 jz 0x002B89B5
    Push(c, 0x1869Fu);  // 002B89A2 push 0x1869F
    Push(c, c.eax);  // 002B89A7 push eax
    Push(c, c.edi);  // 002B89A8 push edi
    CallAt(c, 0x000441C0, 0x002B89AE);  // 002B89A9 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 002B89AE add esp, 0x0C
    if (c.eax == 0) goto loc_002B89C5;  // 002B89B3 jz 0x002B89C5
loc_002B89B5:
    c.esi = c.esi + 1u;  // 002B89B5 inc esi
    if (int32_t(c.esi) < int32_t(0xEu)) goto loc_002B8993;  // 002B89B9 jl 0x002B8993
    W32(c.ebx, 0x0u);  // 002B89BB mov dword ptr [ebx], 0x00
    c.eax = 0u;  // 002B89C1 xor eax, eax
    c.esi = Pop(c);  // 002B89C3 pop esi
    return Ret(c);  // 002B89C4 ret
loc_002B89C5:
    W32(c.ebx, c.esi);  // 002B89C5 mov [ebx], esi
    c.eax = 0x1u;  // 002B89C7 mov eax, 0x01
    c.esi = Pop(c);  // 002B89CC pop esi
    return Ret(c);  // 002B89CD ret
}

// Stream_FreeEntryFiles (002C5DA0): (ecx the table; the index) the entry's files freed
void Stream_FreeEntryFiles(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002C5DA0 push ebp
    Push(c, c.esi);  // 002C5DA1 push esi
    c.esi = R32(c.esp + 0xCu);  // 002C5DA2 mov esi, [esp+0x0C]
    c.ebp = c.ecx;  // 002C5DA6 mov ebp, ecx
    c.eax = R32(c.ebp + c.esi * 4 + 0x4u);  // 002C5DA8 mov eax, [ebp+esi*4+0x04]
    if (c.eax == 0) goto loc_002C5E28;  // 002C5DAE jz 0x002C5E28
    Push(c, c.ebx);  // 002C5DB0 push ebx
    Push(c, c.edi);  // 002C5DB1 push edi
    Push(c, c.esi);  // 002C5DB2 push esi
    Push(c, c.ebp);  // 002C5DB3 push ebp
    CallAt(c, 0x002C0310, 0x002C5DB9);  // 002C5DB4 call 0x002C0310
    c.edi = R32(c.ebp + c.esi * 4 + 0x4u);  // 002C5DB9 mov edi, [ebp+esi*4+0x04]
    c.eax = R32(c.edi + 0x30u);  // 002C5DBD mov eax, [edi+0x30]
    c.ebx = 0u;  // 002C5DC0 xor ebx, ebx
    if (int32_t(c.eax) == 0) goto loc_002C5DF4;  // 002C5DC4 jbe 0x002C5DF4
loc_002C5DC6:
    ua = c.ebx; ub = R32(c.edi + 0x30u);
    c.eax = c.ebx;  // 002C5DC9 mov eax, ebx
    if (ua >= ub) {  // 002C5DCB jb 0x002C5DCF
        c.eax = 0u;  // 002C5DCD xor eax, eax
    }
    c.ecx = R32(c.edi + 0x34u);  // 002C5DCF mov ecx, [edi+0x34]
    c.esi = R32(0x95F5B4u);  // 002C5DD2 mov esi, [0x0095F5B4]
    c.eax = c.eax + c.eax * 2;  // 002C5DD8 lea eax, [eax+eax*2]
    c.eax = c.eax << 5u;  // 002C5DDB shl eax, 0x05
    c.edx = R32(c.eax + c.ecx * 1 + 0x50u);  // 002C5DDE mov edx, [eax+ecx*1+0x50]
    Push(c, c.edx);  // 002C5DE2 push edx
    CallAt(c, 0x0029B620, 0x002C5DE8);  // 002C5DE3 call 0x0029B620
    c.eax = R32(c.edi + 0x30u);  // 002C5DE8 mov eax, [edi+0x30]
    c.ebx = c.ebx + 1u;  // 002C5DEB inc ebx
    if (c.ebx < c.eax) goto loc_002C5DC6;  // 002C5DEE jb 0x002C5DC6
    c.esi = R32(c.esp + 0x14u);  // 002C5DF0 mov esi, [esp+0x14]
loc_002C5DF4:
    c.ecx = R32(c.edi + 0x38u);  // 002C5DF4 mov ecx, [edi+0x38]
    c.eax = 0u;  // 002C5DF7 xor eax, eax
    if (c.ecx != c.eax) {  // 002C5DFB jz 0x002C5E03
        W32(c.ebp + 0x190u, c.eax);  // 002C5DFD mov [ebp+0x190], eax
    }
    ua = R32(c.edi + 0x40u); ub = c.eax;
    c.edi = Pop(c);  // 002C5E06 pop edi
    c.ebx = Pop(c);  // 002C5E07 pop ebx
    if (ua != ub) {  // 002C5E08 jz 0x002C5E10
        W32(c.ebp + 0x194u, c.eax);  // 002C5E0A mov [ebp+0x194], eax
    }
    Push(c, c.esi);  // 002C5E10 push esi
    W32(c.ebp + c.esi * 4 + 0x4u, c.eax);  // 002C5E11 mov [ebp+esi*4+0x04], eax
    CallAt(c, 0x00236D30, 0x002C5E1A);  // 002C5E15 call 0x00236D30
    Push(c, 0x935664u);  // 002C5E1A push 0x935664
    Push(c, c.esi);  // 002C5E1F push esi
    CallAt(c, 0x002AB010, 0x002C5E25);  // 002C5E20 call 0x002AB010
    c.esp = c.esp + 0xCu;  // 002C5E25 add esp, 0x0C
loc_002C5E28:
    c.esi = Pop(c);  // 002C5E28 pop esi
    c.ebp = Pop(c);  // 002C5E29 pop ebp
    return Ret(c, 0x4);  // 002C5E2A ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0028BCF0) { decomp::Stream_CallLerp(ctx); }
DECOMP_FUNC(0028BF10) { decomp::Stream_ForEachSensor(ctx); }
DECOMP_FUNC(0028D0C0) { decomp::Stream_DestroyCurrent(ctx); }
DECOMP_FUNC(0028E110) { decomp::Stream_FindEntryName(ctx); }
DECOMP_FUNC(00290300) { decomp::Stream_FindMatch(ctx); }
DECOMP_FUNC(00292E20) { decomp::Stream_Flush(ctx); }
DECOMP_FUNC(00292E40) { decomp::Stream_FlushSync(ctx); }
DECOMP_FUNC(0029ADD0) { decomp::Stream_OpenByName(ctx); }
DECOMP_FUNC(002B8990) { decomp::Stream_FindTypeName(ctx); }
DECOMP_FUNC(002C5DA0) { decomp::Stream_FreeEntryFiles(ctx); }
